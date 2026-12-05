/*
 * qtaim_basin.c -- integration over one atomic basin of a real density seen through callbacks
 * (qtaim_basin_field in qtaim_internal.h): the steepest-ascent partition, the in-basin segments of rays, the
 * adaptive radial rule and the adaptive rule over the directions.
 * SPDX-License-Identifier: MIT
 */
#include "qtaim_internal.h"

#define QTAIM_RAY_FAR      1e4
#define QTAIM_RAY_EMPTY    1e-10 /* beyond every centre, a ray without IQA ends once rho and rho r^2 are below */
#define QTAIM_RAY_EMPTY_R2 1e-9
#define QTAIM_UNLISTED     0.5   /* bohr: a maximum further than this from every attractor is not in the list */
#define QTAIM_UNLISTED_RHO 1e-8  /* and counts from this density on (the tail maximum of LiF, 4e-6, holds 5e-4 e) */
#define QTAIM_RAY_SHEET    4e-7  /* electrons per steradian that a sheet left unresolved may hold */
#define QTAIM_RAY_FEATURE  1e-3  /* rho r^2 below which a crossing does not shape the angular integrand */
#define QTAIM_BOUNDARY_TOL 3e-7 /* lateral error of one ascent step that places a surface crossing, bohr */
#define QTAIM_PROBE_TOL    1.2e-4 /* the same, for probes and brackets wider than 0.02 bohr */
#define QTAIM_L_SLACK      20.0   /* converged holds int (K - G) to this many times the tolerance of its radial rule */
#define QTAIM_ASCENT_STEPS 1200   /* unit-speed steps before an ascent is continued by qtaim_ascent_stiff */

/* The unit of length of the field, bohr. The lengths in this file are in that unit; the thresholds on densities are
 * tied back to atomic units here, so that a field in a smaller unit than the bohr never gets looser ones. */
static double qtaim_unit(const qtaim_basin_field *fd)
{
    return fd->unit > 0.0 ? fd->unit : 1.0;
}

static double qtaim_unlisted_rho(const qtaim_basin_field *fd)
{
    double u = qtaim_unit(fd);
    return u < 1.0 ? QTAIM_UNLISTED_RHO * u * u * u : QTAIM_UNLISTED_RHO;
}

static inline int qtaim_crossed_any_mirror(const qtaim_basin_field *fd, const double pt_in[3], const double cand[3])
{
    for (int32_t im = 0; im < fd->n_mirror; ++im) {
        const double *nm = &fd->mirror_normals[3 * im];
        double s0 = (pt_in[0] - fd->mirror_point[0]) * nm[0]
                  + (pt_in[1] - fd->mirror_point[1]) * nm[1]
                  + (pt_in[2] - fd->mirror_point[2]) * nm[2];
        if (fabs(s0) > 1e-13) {
            double sc = (cand[0] - fd->mirror_point[0]) * nm[0]
                      + (cand[1] - fd->mirror_point[1]) * nm[1]
                      + (cand[2] - fd->mirror_point[2]) * nm[2];
            if (s0 * sc <= 0.0) return 1;
        }
    }
    return 0;
}

/* lowers *gmin to the smallest length on the straight segment between the gradients of two successive points */
static void qtaim_gradient_minimum(const double a[3], const double b[3], double *gmin)
{
    double d[3] = {b[0] - a[0], b[1] - a[1], b[2] - a[2]};
    double dd = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
    double t = dd > 0.0 ? -(a[0] * d[0] + a[1] * d[1] + a[2] * d[2]) / dd : 0.0;
    t = t < 0.0 ? 0.0 : (t > 1.0 ? 1.0 : t);
    double c[3] = {a[0] + t * d[0], a[1] + t * d[1], a[2] + t * d[2]};
    double n = sqrt(c[0] * c[0] + c[1] * c[1] + c[2] * c[2]);
    if (n < *gmin) *gmin = n;
}

/* distance of the farthest attractor or centre from the origin of the rays */
static double qtaim_basin_reach(const qtaim_basin_field *fd)
{
    double reach = 0.0;
    for (int32_t k = 0; k < fd->n_attr + fd->n_center; ++k) {
        const double *c = k < fd->n_attr ? &fd->attr_xyz[3 * k] : &fd->center_xyz[3 * (k - fd->n_attr)];
        double dx = c[0] - fd->origin[0], dy = c[1] - fd->origin[1], dz = c[2] - fd->origin[2];
        double d = sqrt(dx * dx + dy * dy + dz * dz);
        if (d > reach) reach = d;
    }
    return reach;
}

static int32_t qtaim_nearest_attractor(const qtaim_basin_field *fd, const double x[3], double *d_out)
{
    double best = 1e300;
    int32_t a_best = 0;
    for (int32_t a = 0; a < fd->n_attr; ++a) {
        double dx = x[0] - fd->attr_xyz[3 * a], dy = x[1] - fd->attr_xyz[3 * a + 1];
        double dz = x[2] - fd->attr_xyz[3 * a + 2], d = sqrt(dx * dx + dy * dy + dz * dz);
        if (d < best) { best = d; a_best = a; }
    }
    if (d_out) *d_out = best;
    return a_best;
}

/* the Hessian of ln rho by central differences of its gradient, decomposed */
static void qtaim_log_hessian(const qtaim_basin_field *fd, const double x[3], double *scratch, double lam[3],
                              double V[9])
{
    double H[9], e = 1e-6;
    for (int k = 0; k < 3; ++k) {
        double xp[3] = {x[0], x[1], x[2]}, xm[3] = {x[0], x[1], x[2]}, gp[3], gm[3], v;
        xp[k] += e;
        xm[k] -= e;
        fd->log_density(fd->user, xp, scratch, &v, gp);
        fd->log_density(fd->user, xm, scratch, &v, gm);
        for (int q = 0; q < 3; ++q) H[3 * q + k] = (gp[q] - gm[q]) / (xp[k] - xm[k]);
    }
    qtaim_jacobi_sym(3, H, lam, V);
}

/* c[i]: the gradient along eigenvector i. e[i]: how far along it dx/ds = g + H (x - x0) has gone after the time tau.
 * Returns the squared length. */
static double qtaim_exponential_parts(const double c[3], const double lam[3], double tau, double e[3])
{
    double s = 0.0;
    for (int i = 0; i < 3; ++i) {
        double z = lam[i] * tau;
        if (z > 500.0) z = 500.0;
        e[i] = c[i] * (fabs(z) < 1e-12 ? tau : expm1(z) / lam[i]);
        s += e[i] * e[i];
    }
    return s;
}

static void qtaim_eigen_parts(const double g[3], const double V[9], double c[3])
{
    for (int i = 0; i < 3; ++i) c[i] = V[i] * g[0] + V[3 + i] * g[1] + V[6 + i] * g[2];
}

static void qtaim_eigen_vector(const double V[9], const double e[3], double d[3])
{
    for (int q = 0; q < 3; ++q) d[q] = V[3 * q] * e[0] + V[3 * q + 1] * e[1] + V[3 * q + 2] * e[2];
}

/* the time at which the displacement reaches the length len, at most 1e30; e: the displacement at that time */
static double qtaim_exponential_time(const double c[3], const double lam[3], double len, double e[3])
{
    if (qtaim_exponential_parts(c, lam, 1e30, e) <= len * len) return 1e30;
    double lo = -92.0, hi = 69.0; /* ln tau */
    for (int it = 0; it < 24; ++it) {
        double mid = 0.5 * (lo + hi);
        if (qtaim_exponential_parts(c, lam, exp(mid), e) > len * len) hi = mid; else lo = mid;
    }
    double tau = exp(lo);
    qtaim_exponential_parts(c, lam, tau, e);
    return tau;
}

#define QTAIM_STIFF_STEPS    3000
#define QTAIM_RESUME_GRADIENT 0.02 /* |grad ln rho| from which a stiff path goes back to the unit-speed rule */
#define QTAIM_ASCENT_LEGS    4

/* Finishes an ascent that the unit-speed rule cannot: beside a nearly degenerate pair of critical points the density
 * is flat along one axis by many orders of magnitude, ln rho no longer rises by more than its rounding in a step that
 * the rule would accept, and the path creeps or stops. Here dx/ds = grad ln rho is advanced by exponential steps of
 * the linearized field, which are exact in a stiff linear region, and checked against two half steps. unresolved_out
 * is set when the ascent still ends nowhere that can be named: it converged on a maximum that is no listed attractor,
 * or ran out of steps. A point of vanishing gradient that is not a maximum lies on an interatomic surface and has no
 * owner; the nearest attractor is returned for it. With may_resume the path is handed back (-1) once it has left the
 * flat region, where the unit-speed rule is much cheaper. */
static int32_t qtaim_ascent_stiff(const qtaim_basin_field *fd, const double pt_in[3], double cur[3], double lat_tol,
                                  int may_resume, double *scratch, double *gmin_out, int *unresolved_out)
{
    double ln = 0.0, g[3], len = 1e-3, g0 = -1.0;
    fd->log_density(fd->user, cur, scratch, &ln, g);
    for (int step = 0; step < QTAIM_STIFF_STEPS; ++step) {
        double d1;
        int32_t a = qtaim_nearest_attractor(fd, cur, &d1);
        if (d1 < fd->attr_cap[a]) return a;
        double gn = sqrt(g[0] * g[0] + g[1] * g[1] + g[2] * g[2]);
        if (g0 < 0.0) g0 = gn;
        if (may_resume && step >= 8 && gn > QTAIM_RESUME_GRADIENT && gn > 10.0 * g0) return -1;
        double lam[3], V[9], full[3];
        qtaim_log_hessian(fd, cur, scratch, lam, V);
        int concave = lam[0] < 0.0 && lam[1] < 0.0 && lam[2] < 0.0;
        double h_max = d1 > 4.0 ? 0.18 * d1 : (0.35 * d1 < 0.22 ? 0.35 * d1 : 0.22);
        if (len > h_max) len = h_max;
        double c[3], e[3];
        qtaim_eigen_parts(g, V, c);
        double tau = qtaim_exponential_time(c, lam, len, e);
        qtaim_eigen_vector(V, e, full);
        double moved = sqrt(full[0] * full[0] + full[1] * full[1] + full[2] * full[2]);
        if (gn < 2e-15 || (concave && tau >= 1e30 && moved < 1e-11)) {
            /* at a critical point */
            if (concave && ln >= log(qtaim_unlisted_rho(fd)) && unresolved_out) *unresolved_out = 1;
            return a;
        }
        /* two halves, the second with the gradient at the midpoint and the same Hessian */
        double half[3], mid[3], gm[3], lnm, second[3];
        double t2 = tau >= 1e30 ? tau : 0.5 * tau;
        qtaim_exponential_parts(c, lam, t2, e);
        qtaim_eigen_vector(V, e, half);
        for (int q = 0; q < 3; ++q) mid[q] = cur[q] + half[q];
        fd->log_density(fd->user, mid, scratch, &lnm, gm);
        qtaim_eigen_parts(gm, V, c);
        qtaim_exponential_parts(c, lam, t2, e);
        qtaim_eigen_vector(V, e, second);
        double cand[3], err = 0.0;
        for (int q = 0; q < 3; ++q) {
            cand[q] = mid[q] + second[q];
            double e = cand[q] - (cur[q] + full[q]);
            err += e * e;
        }
        err = sqrt(err);
        double tol = 0.02 * moved < lat_tol ? 0.02 * moved : lat_tol;
        if (tol < 1e-12) tol = 1e-12;
        double lnc, gc[3];
        fd->log_density(fd->user, cand, scratch, &lnc, gc);
        if (err <= tol && lnc >= ln - 1e-14 * (1.0 + fabs(ln)) && !qtaim_crossed_any_mirror(fd, pt_in, cand)) {
            for (int q = 0; q < 3; ++q) cur[q] = cand[q];
            ln = lnc;
            if (gmin_out) qtaim_gradient_minimum(g, gc, gmin_out);
            for (int q = 0; q < 3; ++q) g[q] = gc[q];
            len *= err < 0.1 * tol ? 3.0 : 1.3;
        } else {
            len = 0.4 * (moved < len ? moved : len);
            if (len < 1e-13) break;
        }
    }
    if (unresolved_out) *unresolved_out = 1;
    return qtaim_nearest_attractor(fd, cur, NULL);
}

/* the owner of an ascent that the unit-speed rule left at cur, d from the nearest attractor: flags a maximum that the
 * list lacks, and otherwise follows the path on */
static int32_t qtaim_ascent_stopped(const qtaim_basin_field *fd, const double pt_in[3], double cur[3], int32_t nearest,
                                    double d, double lat_tol, int may_resume, double *scratch, double *gmin_out,
                                    int *unlisted_out)
{
    if (d > QTAIM_UNLISTED) {
        double top, g[3];
        fd->log_density(fd->user, cur, scratch, &top, g);
        int maximum = top >= log(qtaim_unlisted_rho(fd));
        for (int k = 0; k < 6 && maximum; ++k) {
            double x[3] = {cur[0], cur[1], cur[2]}, v;
            x[k / 2] += (k % 2) ? 0.05 : -0.05;
            fd->log_density(fd->user, x, scratch, &v, g);
            maximum = v < top;
        }
        if (maximum) {
            if (unlisted_out) *unlisted_out = 1;
            return nearest;
        }
    }
    return qtaim_ascent_stiff(fd, pt_in, cur, lat_tol, may_resume, scratch, gmin_out, unlisted_out);
}

/* Adaptive 3rd-order Bogacki-Shampine RK23 (FSAL) steepest-ascent basin owner
 * with embedded 2nd-order curvature/lateral error control, Pin(4,4) mirror guards,
 * and scale-proportional vacuum tail acceleration. */
QTAIM_INTERNAL int32_t qtaim_basin_owner(
    const qtaim_basin_field *fd,
    const double pt_in[3],
    double lat_tol,
    double *scratch,
    double *gmin_out, /* may be NULL: the smallest |grad ln rho| met on the way */
    int *unlisted_out)
{
    const double *att_xyz = fd->attr_xyz, *att_cap = fd->attr_cap;
    if (gmin_out) *gmin_out = 1e30;
    if (fd->n_attr <= 1 && qtaim_basin_reach(fd) == 0.0) return 0;
    double cur[3] = {pt_in[0], pt_in[1], pt_in[2]};
    double rho_cur = 0.0, g1[3] = {0.0}; /* ln(rho), grad(rho)/rho */
    fd->log_density(fd->user, cur, scratch, &rho_cur, g1);

    if (gmin_out) *gmin_out = sqrt(g1[0] * g1[0] + g1[1] * g1[1] + g1[2] * g1[2]);

    /* legs of the unit-speed rule, between which qtaim_ascent_stiff carries the path through flat regions */
    for (int leg = 0;; ++leg) {
        /* Start cautiously near probed IAS points; grow smoothly in straight funnels */
        double h = 0.035;
        for (int step = 0; step < QTAIM_ASCENT_STEPS; ++step) {
            double d1 = 1e30;
            int32_t min_a = 0;
            for (int32_t a = 0; a < fd->n_attr; ++a) {
                double dx = cur[0] - att_xyz[3 * a + 0];
                double dy = cur[1] - att_xyz[3 * a + 1];
                double dz = cur[2] - att_xyz[3 * a + 2];
                double d = sqrt(dx * dx + dy * dy + dz * dz);
                if (d < d1) { d1 = d; min_a = a; }
            }
            if (d1 < att_cap[min_a]) return min_a;

            double gn1 = sqrt(g1[0] * g1[0] + g1[1] * g1[1] + g1[2] * g1[2]);
            if (gn1 < 1e-14) break;
            double k1[3] = {g1[0] / gn1, g1[1] / gn1, g1[2] / gn1};

            double h_max = (d1 > 4.0)
                ? 0.18 * d1
                : ((0.35 * d1 < 0.22) ? (0.35 * d1) : 0.22);
            double step_tol = (d1 > 4.0) ? (lat_tol * 0.25 * d1) : lat_tol;
            double sl = (h < h_max) ? h : h_max;

            int accepted = 0;
            for (int bt = 0; bt < 24; ++bt) {
                double p2[3] = {cur[0] + 0.5 * sl * k1[0], cur[1] + 0.5 * sl * k1[1], cur[2] + 0.5 * sl * k1[2]};
                if (qtaim_crossed_any_mirror(fd, pt_in, p2) && sl > 1e-6) {
                    sl *= 0.45; h = sl; continue;
                }
                double g2[3] = {0.0};
                double ln_p2;
                fd->log_density(fd->user, p2, scratch, &ln_p2, g2);
                double gn2 = sqrt(g2[0] * g2[0] + g2[1] * g2[1] + g2[2] * g2[2]);
                if ((gn2 < 1e-14 || (g2[0] * k1[0] + g2[1] * k1[1] + g2[2] * k1[2]) < 0.25 * gn2) && sl > 1e-4) {
                    sl *= 0.45; h = sl; continue;
                }
                double k2[3] = {
                    (gn2 > 1e-14) ? (g2[0] / gn2) : k1[0],
                    (gn2 > 1e-14) ? (g2[1] / gn2) : k1[1],
                    (gn2 > 1e-14) ? (g2[2] / gn2) : k1[2]
                };

                double p3[3] = {cur[0] + 0.75 * sl * k2[0], cur[1] + 0.75 * sl * k2[1], cur[2] + 0.75 * sl * k2[2]};
                if (qtaim_crossed_any_mirror(fd, pt_in, p3) && sl > 1e-6) {
                    sl *= 0.45; h = sl; continue;
                }
                double g3[3] = {0.0};
                double ln_p3;
                fd->log_density(fd->user, p3, scratch, &ln_p3, g3);
                double gn3 = sqrt(g3[0] * g3[0] + g3[1] * g3[1] + g3[2] * g3[2]);
                double k3[3] = {
                    (gn3 > 1e-14) ? (g3[0] / gn3) : k2[0],
                    (gn3 > 1e-14) ? (g3[1] / gn3) : k2[1],
                    (gn3 > 1e-14) ? (g3[2] / gn3) : k2[2]
                };

                double dx = (2.0 * k1[0] + 3.0 * k2[0] + 4.0 * k3[0]) / 9.0;
                double dy = (2.0 * k1[1] + 3.0 * k2[1] + 4.0 * k3[1]) / 9.0;
                double dz = (2.0 * k1[2] + 3.0 * k2[2] + 4.0 * k3[2]) / 9.0;
                double cand[3] = {cur[0] + sl * dx, cur[1] + sl * dy, cur[2] + sl * dz};
                if (qtaim_crossed_any_mirror(fd, pt_in, cand)) {
                    sl *= 0.45; h = sl; continue;
                }

                double rho_cand = 0.0, g4[3] = {0.0};
                fd->log_density(fd->user, cand, scratch, &rho_cand, g4);
                double gn4 = sqrt(g4[0] * g4[0] + g4[1] * g4[1] + g4[2] * g4[2]);
                double k4[3] = {
                    (gn4 > 1e-14) ? (g4[0] / gn4) : k3[0],
                    (gn4 > 1e-14) ? (g4[1] / gn4) : k3[1],
                    (gn4 > 1e-14) ? (g4[2] / gn4) : k3[2]
                };

                double ex = sl * (-5.0 * k1[0] + 6.0 * k2[0] + 8.0 * k3[0] - 9.0 * k4[0]) / 72.0;
                double ey = sl * (-5.0 * k1[1] + 6.0 * k2[1] + 8.0 * k3[1] - 9.0 * k4[1]) / 72.0;
                double ez = sl * (-5.0 * k1[2] + 6.0 * k2[2] + 8.0 * k3[2] - 9.0 * k4[2]) / 72.0;
                double err = sqrt(ex * ex + ey * ey + ez * ez);

                double g_proj = g4[0] * dx + g4[1] * dy + g4[2] * dz;
                int mono_ok = rho_cand > rho_cur; /* rho_cur, rho_cand are ln(rho) */
                if (mono_ok && g_proj >= 0.0 && (err <= step_tol || sl <= 1e-4)) {
                    cur[0] = cand[0]; cur[1] = cand[1]; cur[2] = cand[2];
                    rho_cur = rho_cand;
                    if (gmin_out) qtaim_gradient_minimum(g1, g4, gmin_out);
                    g1[0] = g4[0]; g1[1] = g4[1]; g1[2] = g4[2];
                    if (err < 1e-12) {
                        h = (sl * 2.2 < h_max) ? (sl * 2.2) : h_max;
                    } else {
                        double fac = 0.88 * cbrt(step_tol / err);
                        if (fac < 0.8) fac = 0.8;
                        if (fac > 2.2) fac = 2.2;
                        h = (sl * fac < h_max) ? (sl * fac) : h_max;
                    }
                    accepted = 1;
                    break;
                }
                if (err > step_tol && sl > 1e-4) {
                    double fac = 0.85 * cbrt(step_tol / err);
                    if (fac < 0.25) fac = 0.25;
                    if (fac > 0.70) fac = 0.70;
                    sl *= fac;
                    h = sl;
                    continue;
                }
                if (sl <= 2e-4) {
                    double ce[3] = {cur[0] + 0.5 * sl * k1[0], cur[1] + 0.5 * sl * k1[1], cur[2] + 0.5 * sl * k1[2]};
                    if (!qtaim_crossed_any_mirror(fd, pt_in, ce)) {
                        double rce = 0.0, gce[3] = {0.0};
                        fd->log_density(fd->user, ce, scratch, &rce, gce);
                        if (rce > rho_cur) {
                            cur[0] = ce[0]; cur[1] = ce[1]; cur[2] = ce[2];
                            rho_cur = rce;
                            if (gmin_out) qtaim_gradient_minimum(g1, gce, gmin_out);
                            g1[0] = gce[0]; g1[1] = gce[1]; g1[2] = gce[2];
                            h = 0.5 * sl;
                            accepted = 1;
                            break;
                        }
                    }
                }
                sl *= 0.5;
                h = sl;
            }
            if (!accepted) break;
        }

        double d_last;
        int32_t a_last = qtaim_nearest_attractor(fd, cur, &d_last);
        int32_t owner = qtaim_ascent_stopped(fd, pt_in, cur, a_last, d_last, lat_tol, leg + 1 < QTAIM_ASCENT_LEGS,
                                             scratch, gmin_out, unlisted_out);
        if (owner >= 0) return owner;
        fd->log_density(fd->user, cur, scratch, &rho_cur, g1);
    }
}

/* ---- capture radii ---- */
#define QTAIM_CAPTURE_MIN   1e-5
#define QTAIM_CAPTURE_REACH 6.0 /* bohr: attractors towards which a ball is also sampled */

static int qtaim_capture_sample(const qtaim_basin_field *fd, const double *cap, double *tmp, int32_t a, double r,
                                const double u[3], double *scratch)
{
    qtaim_basin_field f = *fd;
    memcpy(tmp, cap, (size_t)fd->n_attr * sizeof(double));
    tmp[a] = 0.125 * r;
    f.attr_cap = tmp;
    const double *c = &fd->attr_xyz[3 * a];
    double x[3] = {c[0] + r * u[0], c[1] + r * u[1], c[2] + r * u[2]};
    return qtaim_basin_owner(&f, x, QTAIM_BOUNDARY_TOL, scratch, NULL, NULL) == a;
}

/* axes: the eigenvectors of the Hessian of ln rho at the maximum. Critical points born from it lie along the softest
 * of them. */
static int qtaim_capture_ball(const qtaim_basin_field *fd, const double *cap, double *tmp, int32_t a, double r,
                              const double axes[9], double *scratch)
{
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            for (int k = -1; k <= 1; ++k) {
                if (!i && !j && !k) continue;
                double n = sqrt((double)(i * i + j * j + k * k)), u[3] = {i / n, j / n, k / n};
                if (!qtaim_capture_sample(fd, cap, tmp, a, r, u, scratch)) return 0;
            }
        }
    }
    for (int k = 0; k < 6; ++k) {
        double s = (k % 2) ? -1.0 : 1.0, v[3] = {s * axes[k / 2], s * axes[3 + k / 2], s * axes[6 + k / 2]};
        if (!qtaim_capture_sample(fd, cap, tmp, a, r, v, scratch)) return 0;
    }
    for (int32_t b = 0; b < fd->n_attr; ++b) {
        if (b == a) continue;
        double u[3], d2 = 0.0;
        for (int q = 0; q < 3; ++q) {
            u[q] = fd->attr_xyz[3 * b + q] - fd->attr_xyz[3 * a + q];
            d2 += u[q] * u[q];
        }
        if (!(d2 > 0.0) || d2 > QTAIM_CAPTURE_REACH * QTAIM_CAPTURE_REACH) continue;
        for (int sign = 0; sign < 2; ++sign) {
            double s = (sign ? -1.0 : 1.0) / sqrt(d2), v[3] = {s * u[0], s * u[1], s * u[2]};
            if (!qtaim_capture_sample(fd, cap, tmp, a, r, v, scratch)) return 0;
        }
    }
    return 1;
}

/* A listed attractor has to be a maximum: Newton iteration on grad ln rho from it must stay where the Hessian is
 * negative definite and come to rest within half the capture radius. top receives the maximum (the listed point
 * where there is none) and axes the eigenvectors of the Hessian there. */
static int qtaim_listed_maximum(const qtaim_basin_field *fd, int32_t a, double radius, double *scratch, double top[3],
                                double axes[9])
{
    const double *p = &fd->attr_xyz[3 * a];
    double x[3] = {p[0], p[1], p[2]}, lam[3];
    int found = 0;
    for (int it = 0; it < 40 && !found; ++it) {
        double ln, g[3], c[3], e[3], step[3];
        fd->log_density(fd->user, x, scratch, &ln, g);
        qtaim_log_hessian(fd, x, scratch, lam, axes);
        if (!(lam[0] < 0.0 && lam[1] < 0.0 && lam[2] < 0.0)) break;
        qtaim_eigen_parts(g, axes, c);
        for (int i = 0; i < 3; ++i) e[i] = -c[i] / lam[i];
        qtaim_eigen_vector(axes, e, step);
        double len = sqrt(step[0] * step[0] + step[1] * step[1] + step[2] * step[2]), d2 = 0.0;
        for (int q = 0; q < 3; ++q) {
            x[q] += step[q];
            d2 += (x[q] - p[q]) * (x[q] - p[q]);
        }
        if (!(d2 <= radius * radius)) break; /* leaves the ball (or is not a number) */
        found = len <= 1e-6 * radius;
    }
    for (int q = 0; q < 3; ++q) top[q] = found ? x[q] : p[q];
    if (!found) qtaim_log_hessian(fd, p, scratch, lam, axes);
    return found;
}

QTAIM_INTERNAL int32_t qtaim_basin_fit_capture(const qtaim_basin_field *fd, double *cap)
{
    double *scratch = (double *)malloc((size_t)fd->n_scratch * sizeof(double));
    double *tmp = (double *)malloc((size_t)fd->n_attr * sizeof(double));
    double *top = (double *)malloc(3u * (size_t)fd->n_attr * sizeof(double));
    if (!scratch || !tmp || !top) {
        free(scratch);
        free(tmp);
        free(top);
        return QTAIM_ERR_NOMEM;
    }
    int32_t bad = 0;
    for (int32_t a = 0; a < fd->n_attr; ++a) {
        double r = cap[a], axes[9];
        int maximum = qtaim_listed_maximum(fd, a, 0.5 * r, scratch, &top[3 * a], axes);
        for (int32_t b = 0; b < a && maximum; ++b) { /* two entries for one maximum would split its basin at random */
            double d2 = 0.0;
            for (int q = 0; q < 3; ++q) d2 += (top[3 * a + q] - top[3 * b + q]) * (top[3 * a + q] - top[3 * b + q]);
            if (d2 < 1e-12) maximum = 0;
        }
        if (fd->n_attr <= 1) { /* nothing to separate it from */
            if (!maximum) ++bad;
            continue;
        }
        int ok = qtaim_capture_ball(fd, cap, tmp, a, r, axes, scratch), reduced = 0;
        while (!ok && 0.25 * r >= QTAIM_CAPTURE_MIN) {
            r *= 0.25;
            reduced = 1;
            ok = qtaim_capture_ball(fd, cap, tmp, a, r, axes, scratch);
        }
        if (!ok || !maximum) ++bad;
        if (reduced) cap[a] = 0.25 * r;
    }
    free(scratch);
    free(tmp);
    free(top);
    return bad;
}

/* ---- another unit of length ---- */
struct qtaim_basin_view {
    qtaim_basin_field        f;  /* what the integrator sees */
    const qtaim_basin_field *in; /* the field in bohr */
    double                   unit;
    double                   mirror_point[3];
    double                   data[]; /* attractors, radii, centres */
};

static void qtaim_view_log_density(const void *user, const double x[3], double *scratch, double *ln_rho, double g[3])
{
    const qtaim_basin_view *v = (const qtaim_basin_view *)user;
    double y[3] = {v->unit * x[0], v->unit * x[1], v->unit * x[2]};
    v->in->log_density(v->in->user, y, scratch, ln_rho, g);
    *ln_rho += 3.0 * log(v->unit);
    for (int q = 0; q < 3; ++q) g[q] *= v->unit;
}

static double qtaim_view_density(const void *user, const double x[3], double *scratch)
{
    const qtaim_basin_view *v = (const qtaim_basin_view *)user;
    double y[3] = {v->unit * x[0], v->unit * x[1], v->unit * x[2]};
    return v->unit * v->unit * v->unit * v->in->density(v->in->user, y, scratch);
}

static void qtaim_view_sample(const void *user, const double x[3], double *scratch, double out4[4])
{
    const qtaim_basin_view *v = (const qtaim_basin_view *)user;
    double y[3] = {v->unit * x[0], v->unit * x[1], v->unit * x[2]};
    v->in->sample(v->in->user, y, scratch, out4);
    for (int q = 0; q < 4; ++q) out4[q] *= v->unit * v->unit * v->unit;
}

QTAIM_INTERNAL qtaim_basin_view *qtaim_basin_view_create(const qtaim_basin_field *fd, double unit)
{
    size_t na = (size_t)fd->n_attr, nc = (size_t)fd->n_center;
    qtaim_basin_view *v = (qtaim_basin_view *)malloc(sizeof(*v) + (4 * na + 3 * nc) * sizeof(double));
    if (!v) return NULL;
    v->in = fd;
    v->unit = unit;
    v->f = *fd;
    double *attr = v->data, *cap = attr + 3 * na, *centre = cap + na;
    for (size_t k = 0; k < 3 * na; ++k) attr[k] = fd->attr_xyz[k] / unit;
    for (size_t k = 0; k < na; ++k) cap[k] = fd->attr_cap[k] / unit;
    for (size_t k = 0; k < 3 * nc; ++k) centre[k] = fd->center_xyz[k] / unit;
    v->f.user = v;
    v->f.log_density = qtaim_view_log_density;
    v->f.density = qtaim_view_density;
    v->f.sample = qtaim_view_sample;
    v->f.attr_xyz = attr;
    v->f.attr_cap = cap;
    v->f.center_xyz = nc ? centre : NULL;
    v->f.origin_Z = fd->origin_Z * unit;
    for (int q = 0; q < 3; ++q) v->f.origin[q] = fd->origin[q] / unit;
    if (fd->n_mirror > 0) {
        for (int q = 0; q < 3; ++q) v->mirror_point[q] = fd->mirror_point[q] / unit;
        v->f.mirror_point = v->mirror_point;
    }
    v->f.unit = unit;
    return v;
}

QTAIM_INTERNAL void qtaim_basin_view_destroy(qtaim_basin_view *v)
{
    free(v);
}

QTAIM_INTERNAL const qtaim_basin_field *qtaim_basin_view_field(const qtaim_basin_view *v)
{
    return &v->f;
}

/* ---- all segments of one ray that lie in the basin ----
 * Ownership is probed outwards: 0.3 bohr steps to 8 bohr, then steps of 30 percent of r, shortened to 30 percent
 * of the distance to any centre more than 6 bohr from the origin (at least 0.3 bohr). With IQA probing goes on to
 * QTAIM_RAY_FAR, and a ray still inside there is inside to infinity: that far out the steepest-ascent partition
 * depends on the direction only. Without IQA probing ends past every centre once the density is negligible, and a
 * ray still inside ends there: nothing is claimed beyond the last point whose owner is known. */
/* The segment finder of one ray: the crossings of the ray's own basin.
 *
 * Ownership is sampled along the ray and every change between two samples is bisected. Two things hide between
 * samples. A sheet of our basin can separate two foreign basins that meet no interatomic surface of their own:
 * intervals between two different foreign owners are therefore bisected too, until a hidden sheet could hold no
 * more than QTAIM_RAY_SHEET electrons per steradian. And a ray can dip through a surface and back between two
 * samples with one owner: each ascent reports the smallest |grad ln rho| it met, which falls to zero on an
 * interatomic surface (its ascent ends at a critical point), so a local minimum of it along the ray is followed
 * down until the owner changes or the minimum is seen to stay away from zero. */
#define QTAIM_RAY_NPROBE 512
#define QTAIM_RAY_NCROSS (2 * QTAIM_RAY_NSEG)
#define QTAIM_RAY_DIP    0.7 /* minima of |grad ln rho| below this are followed */

typedef struct qtaim_probe {
    double  r;
    double  g;     /* smallest |grad ln rho| on the ascent from r */
    int32_t owner;
} qtaim_probe;

typedef struct qtaim_ray_scan {
    const qtaim_basin_field *fd;
    const double    *dir;
    double          *scratch;
    int              n_cross;
    int              overflow;
    int              unlisted; /* some ascent ended on a maximum that is not in the list */
    qtaim_crossing   cross[QTAIM_RAY_NCROSS]; /* where the ray enters or leaves our basin, unordered */
} qtaim_ray_scan;

static qtaim_probe qtaim_ray_probe(qtaim_ray_scan *s, double r, double lat_tol)
{
    const double *ctr = s->fd->origin;
    double pt[3] = {ctr[0] + r * s->dir[0], ctr[1] + r * s->dir[1], ctr[2] + r * s->dir[2]};
    qtaim_probe p;
    p.r = r;
    p.owner = qtaim_basin_owner(s->fd, pt, lat_tol, s->scratch, &p.g, &s->unlisted);
    return p;
}

/* rho r^2: electrons per steradian and bohr */
static double qtaim_ray_density(const qtaim_ray_scan *s, double r)
{
    const double *ctr = s->fd->origin;
    double pt[3] = {ctr[0] + r * s->dir[0], ctr[1] + r * s->dir[1], ctr[2] + r * s->dir[2]};
    return s->fd->density(s->fd->user, pt, s->scratch) * r * r;
}

static double qtaim_ray_density_max(const qtaim_ray_scan *s, double a, double m, double b)
{
    double fa = qtaim_ray_density(s, a), fm = qtaim_ray_density(s, m), fb = qtaim_ray_density(s, b);
    double f = fa > fm ? fa : fm;
    return f > fb ? f : fb;
}

/* all crossings between two probes with different owners; a third owner found in between splits the interval */
static void qtaim_ray_resolve(qtaim_ray_scan *s, qtaim_probe lo, qtaim_probe hi, int depth)
{
    while (lo.owner != hi.owner && !s->overflow) {
        double w = hi.r - lo.r, mid = 0.5 * (lo.r + hi.r);
        int own = lo.owner == s->fd->target || hi.owner == s->fd->target;
        int done = depth >= 48 || w <= 2e-6 * (1.0 + lo.r * lo.r / 16.0);
        if (!own && !done) done = qtaim_ray_density_max(s, lo.r, mid, hi.r) * w <= QTAIM_RAY_SHEET;
        if (done) {
            if ((lo.owner == s->fd->target) != (hi.owner == s->fd->target)) {
                if (s->n_cross < QTAIM_RAY_NCROSS) {
                    s->cross[s->n_cross].r = mid;
                    s->cross[s->n_cross].neighbor = lo.owner == s->fd->target ? hi.owner : lo.owner;
                    ++s->n_cross;
                } else {
                    s->overflow = 1;
                }
            }
            return;
        }
        qtaim_probe m = qtaim_ray_probe(s, mid, w > 0.02 ? QTAIM_PROBE_TOL : QTAIM_BOUNDARY_TOL);
        ++depth;
        qtaim_ray_resolve(s, lo, m, depth);
        lo = m;
    }
}

/* a, m, b share one owner and m has the smallest g: closes in on the minimum until the owner changes */
static void qtaim_ray_dip(qtaim_ray_scan *s, qtaim_probe a, qtaim_probe m, qtaim_probe b)
{
    for (int it = 0; it < 40 && !s->overflow; ++it) {
        double fall = a.g - m.g > b.g - m.g ? a.g - m.g : b.g - m.g;
        if (m.g > 2.0 * fall) return; /* it stays away from zero */
        if (qtaim_ray_density_max(s, a.r, m.r, b.r) * (b.r - a.r) <= QTAIM_RAY_SHEET) return;
        int right = b.r - m.r > m.r - a.r;
        double r = right ? m.r + 0.381966011250105 * (b.r - m.r) : m.r - 0.381966011250105 * (m.r - a.r);
        qtaim_probe x = qtaim_ray_probe(s, r, b.r - a.r > 0.02 ? QTAIM_PROBE_TOL : QTAIM_BOUNDARY_TOL);
        if (x.owner != m.owner) {
            qtaim_ray_resolve(s, right ? m : a, x, 0);
            qtaim_ray_resolve(s, x, right ? b : m, 0);
            return;
        }
        if (x.g < m.g) {
            if (right) a = m; else b = m;
            m = x;
        } else {
            if (right) b = x; else a = x;
        }
    }
}

static int qtaim_crossing_cmp(const void *a, const void *b)
{
    double x = ((const qtaim_crossing *)a)->r, y = ((const qtaim_crossing *)b)->r;
    return x < y ? -1 : (x > y ? 1 : 0);
}

/* the step to the probe after the one at r */
static double qtaim_ray_step(const qtaim_basin_field *fd, const double dir[3], double r)
{
    if (r < 0.3) return 0.3 - r;
    /* in a unit below the bohr the steps are also never longer than they would be in bohr */
    double u = qtaim_unit(fd), coarsest = 1e300;
    if (u < 1.0) {
        double rb = r * u;
        coarsest = (rb < 8.0 ? 0.3 : 0.3 * rb) / u;
    }
    if (r < 8.0) return 0.3 < coarsest ? 0.3 : coarsest;
    double h = 0.3 * r < coarsest ? 0.3 * r : coarsest;
    for (int32_t k = 0; k < fd->n_attr + fd->n_center; ++k) {
        const double *c = k < fd->n_attr ? &fd->attr_xyz[3 * k] : &fd->center_xyz[3 * (k - fd->n_attr)];
        double far2 = 0.0, near2 = 0.0;
        for (int q = 0; q < 3; ++q) {
            double u = c[q] - fd->origin[q], v = u - r * dir[q];
            far2 += u * u;
            near2 += v * v;
        }
        if (far2 > 36.0) {
            double hc = 0.3 * sqrt(near2);
            if (hc < 0.3) hc = 0.3;
            if (hc < h) h = hc;
        }
    }
    return h;
}

/* seg[2 k], seg[2 k + 1]: start and end of segment k; an end < 0 means infinity. cross receives the crossings in
 * order of increasing radius. unresolved is set when the segments cannot be vouched for: an ascent ended on a
 * maximum missing from the list, or the probes ran out before the ray had left every centre behind. Returns the
 * number of segments. */
static int qtaim_ray_segments(const qtaim_basin_field *fd, const double dir[3], int32_t to_infinity, double *scratch,
                              double *seg, qtaim_crossing *cross, int *n_cross, int *overflow, int *unresolved)
{
    seg[0] = 0.0;
    seg[1] = -1.0;
    *overflow = 0;
    *unresolved = 0;
    *n_cross = 0;
    double reach = qtaim_basin_reach(fd);
    if (fd->n_attr <= 1 && reach == 0.0) return 1; /* one centre: all of space */
    qtaim_ray_scan s;
    s.fd = fd; s.dir = dir; s.scratch = scratch; s.n_cross = 0; s.overflow = 0; s.unlisted = 0;
    double cap = fd->attr_cap[fd->target];
    double u = qtaim_unit(fd);
    double r_far = 100.0 * reach > QTAIM_RAY_FAR / (u < 1.0 ? u : 1.0) ? 100.0 * reach
                                                              : QTAIM_RAY_FAR / (u < 1.0 ? u : 1.0); /* "far" is a windows.h macro */
    double beyond = u < 1.0 ? 4.0 / u : 4.0, thin = u < 1.0 ? u * u * u : 1.0;
    qtaim_probe p[QTAIM_RAY_NPROBE];
    p[0].r = (0.5 * cap < 0.04) ? (0.5 * cap) : 0.04;
    p[0].owner = fd->target;
    p[0].g = 1e30;
    int np = 1, ended = 0;
    double r = 0.12;
    while (!ended && np < QTAIM_RAY_NPROBE) {
        if (r >= r_far) {
            r = r_far;
            ended = 1;
        }
        p[np++] = qtaim_ray_probe(&s, r, QTAIM_PROBE_TOL);
        /* without the field energy only the density matters: past every centre, where it only falls, an empty
         * tail ends the ray */
        if (!to_infinity && r > beyond && r > reach + beyond) {
            double f = qtaim_ray_density(&s, r);
            if (f < QTAIM_RAY_EMPTY * thin * r * r && f < QTAIM_RAY_EMPTY_R2 * (u < 1.0 ? u : 1.0)) ended = 1;
        }
        r += qtaim_ray_step(fd, dir, r);
    }
    double r_last = p[np - 1].r;
    for (int i = 1; i < np; ++i) {
        qtaim_ray_resolve(&s, p[i - 1], p[i], 0);
        if (i + 1 < np && p[i - 1].owner == p[i].owner && p[i + 1].owner == p[i].owner && p[i].g < QTAIM_RAY_DIP &&
            p[i].g <= p[i - 1].g && p[i].g < p[i + 1].g) {
            qtaim_ray_dip(&s, p[i - 1], p[i], p[i + 1]);
        }
    }
    qsort(s.cross, (size_t)s.n_cross, sizeof(qtaim_crossing), qtaim_crossing_cmp);
    *overflow = s.overflow;
    *unresolved = s.unlisted || !ended;
    memcpy(cross, s.cross, (size_t)s.n_cross * sizeof(qtaim_crossing));
    *n_cross = s.n_cross;
    int n = 0;
    for (int k = 0; k < s.n_cross; k += 2) {
        seg[2 * n] = k ? s.cross[k - 1].r : 0.0;
        seg[2 * n + 1] = s.cross[k].r;
        ++n;
    }
    /* an even number of crossings leaves the ray inside beyond the last one */
    if (s.n_cross % 2 == 0) {
        if (n < QTAIM_RAY_NSEG) {
            seg[2 * n] = s.n_cross ? s.cross[s.n_cross - 1].r : 0.0;
            seg[2 * n + 1] = (to_infinity && ended) ? -1.0 : r_last;
            ++n;
        } else {
            *overflow = 1;
        }
    }
    return n;
}

/* ---- composite adaptive radial quadrature of one ray (Gauss-Kronrod 7/15) ----
 * Panels: logarithmic in r from QTAIM_RAY_RMIN to 2/Z (the nuclear core, break points scaled by 1/Z), linear
 * above (logarithmic again beyond 7 bohr), and for an unbounded segment a last panel r = r0 + s v/(1 - v) with
 * s = max(2, r0), which maps the algebraic r^-4 tail of the IQA field energy onto a smooth integrand. A panel is
 * bisected until the Kronrod and Gauss values of the population, of the Lagrangian int (K - G) and, with IQA, of
 * G + V_IQA agree to its share of the tolerance. */
#define QTAIM_RAY_RMIN  1e-8
#define QTAIM_RAY_DEPTH 14

typedef struct qtaim_rpanel {
    double  a, b;
    double  r0;       /* offset of the unbounded map */
    int32_t kind;     /* 0: variable ln r, 1: r, 2: unbounded */
    int32_t depth;
} qtaim_rpanel;

static void qtaim_ray_panel(const qtaim_basin_field *fd, const double *dir, const qtaim_rpanel *pn, double *scratch,
                            qtaim_ray_accum *k_out, double *dN, double *dL, double *dV)
{
    static const double xk[8] = {0.991455371120812639206854697526329, 0.949107912342758524526189684047851,
                                 0.864864423359769072789712788640926, 0.741531185599394439863864773280788,
                                 0.586087235467691130294144845693013, 0.405845151377397166906606412076961,
                                 0.207784955007898467600689403773245, 0.000000000000000000000000000000000};
    static const double wk[8] = {0.022935322010529224963732008058970, 0.063092092629978553290700663189204,
                                 0.104790010322250183839876322541518, 0.140653259715525918745189590510238,
                                 0.169004726639267902826583426598550, 0.190350578064785409913256402421014,
                                 0.204432940075298892414161999234649, 0.209482141084727828012999174891714};
    static const double wg[4] = {0.129484966168869693270611432679082, 0.279705391489276667901467771423780,
                                 0.381830050505118944950369775488975, 0.417959183673469387755102040816327};
    qtaim_ray_accum acc;
    memset(&acc, 0, sizeof(acc));
    double gN = 0.0, gL = 0.0, gE = 0.0, mid = 0.5 * (pn->a + pn->b), half = 0.5 * (pn->b - pn->a);
    double u = qtaim_unit(fd), vol_floor = 0.001 * u * u * u;
    for (int i = 0; i < 15; ++i) {
        int m = i < 8 ? i : 14 - i;
        double v = mid + (i < 8 ? -half : half) * xk[m];
        double rv, drdv;
        if (pn->kind == 0) {
            rv = exp(v);
            drdv = rv;
        } else if (pn->kind == 1) {
            rv = v;
            drdv = 1.0;
        } else {
            double om = 1.0 - v;
            double sc = pn->r0 > 2.0 ? pn->r0 : 2.0;
            rv = pn->r0 + sc * v / om;
            drdv = sc / (om * om);
        }
        if (!(rv < 1e12)) continue;
        double pt[3] = {fd->origin[0] + rv * dir[0], fd->origin[1] + rv * dir[1], fd->origin[2] + rv * dir[2]};
        double jac = half * drdv * rv * rv;
        double w = wk[m] * jac;
        double val[4]; /* rho, G, K, V_IQA */
        fd->sample(fd->user, pt, scratch, val);
        double rho_v = val[0], g_v = val[1], k_v = val[2], u_iqa = val[3];
        acc.N += w * rho_v;
        acc.dip[0] -= w * (rv * dir[0]) * rho_v;
        acc.dip[1] -= w * (rv * dir[1]) * rho_v;
        acc.dip[2] -= w * (rv * dir[2]) * rho_v;
        if (rho_v >= vol_floor) acc.vol += w;
        acc.G += w * g_v;
        acc.K += w * k_v;
        acc.V_IQA += w * u_iqa;
        if (m % 2 == 1) { /* the embedded 7-point Gauss rule */
            double q = wg[m / 2] * jac;
            gN += q * rho_v;
            gL += q * (k_v - g_v);
            if (fd->compute_iqa) gE += q * (g_v + u_iqa);
        }
    }
    acc.n_points = 15;
    *dN = fabs(acc.N - gN);
    *dL = fabs((acc.K - acc.G) - gL);
    *dV = fd->compute_iqa ? fabs((acc.G + acc.V_IQA) - gE) : 0.0;
    *k_out = acc;
}

static void qtaim_ray_accum_add(qtaim_ray_accum *t, const qtaim_ray_accum *k, double w)
{
    t->N += w * k->N;
    for (int q = 0; q < 3; ++q) t->dip[q] += w * k->dip[q];
    t->vol += w * k->vol;
    t->G += w * k->G;
    t->K += w * k->K;
    t->V_IQA += w * k->V_IQA;
    t->err_N += fabs(w) * k->err_N;
    t->err_L += fabs(w) * k->err_L;
    t->err_V += fabs(w) * k->err_V;
    t->n_points += k->n_points;
    t->n_unconverged += k->n_unconverged;
}

/* adds the integrals over [r0, r1] of one ray to tot (r1 < 0: to infinity) */
static void qtaim_ray_radial(const qtaim_basin_field *fd, const qtaim_ray_tol *tol, const double *dir, double r0, double r1,
                             double *scratch, qtaim_ray_accum *tot)
{
    double Z = fd->origin_Z;
    if (!(Z > 1.0)) Z = 1.0;
    double r_end = r1 < 0.0 ? 1e300 : r1;
    qtaim_rpanel stack[16];
    int n0 = 0;
    const double brk[9] = {1e-3 / Z, 1e-2 / Z, 0.1 / Z, 0.5 / Z, 2.0 / Z, 8.0 / Z < 1.5 ? 8.0 / Z : 1.5, 1.5, 3.5, 7.0};
    double lo = r0 > QTAIM_RAY_RMIN ? r0 : QTAIM_RAY_RMIN;
    for (int i = 0; i < 9 && lo < r_end; ++i) {
        double hi = brk[i] > r_end ? r_end : brk[i];
        if (hi > lo) {
            qtaim_rpanel p = {lo, hi, 0.0, 1, 0};
            if (i < 5) { p.a = log(lo); p.b = log(hi); p.kind = 0; }
            stack[n0++] = p;
            lo = hi;
        }
    }
    if (lo < r_end) {
        if (r1 < 0.0) {
            qtaim_rpanel p = {0.0, 1.0, lo, 2, 0};
            stack[n0++] = p;
        } else {
            qtaim_rpanel p = {log(lo), log(r_end), 0.0, 0, 0};
            stack[n0++] = p;
        }
    }
    /* each initial panel gets an equal share of the per-steradian tolerance */
    double per = 1.0 / (4.0 * QTAIM_PI) / 8.0;
    double share_N = tol->N * per, share_L = tol->L * per, share_E = tol->E * per;
    for (int ip = 0; ip < n0; ++ip) {
        qtaim_rpanel work[QTAIM_RAY_DEPTH + 2];
        int sp = 0;
        work[sp++] = stack[ip];
        while (sp > 0) {
            qtaim_rpanel p = work[--sp];
            qtaim_ray_accum k;
            double dN, dL, dV;
            qtaim_ray_panel(fd, dir, &p, scratch, &k, &dN, &dL, &dV);
            double scale = ldexp(1.0, -p.depth);
            int good = dN <= share_N * scale && dL <= share_L * scale && dV <= share_E * scale;
            if (!good && p.depth < QTAIM_RAY_DEPTH) {
                tot->n_points += k.n_points;
                double c = 0.5 * (p.a + p.b);
                qtaim_rpanel right = p, left = p;
                right.a = c; left.b = c;
                right.depth = left.depth = p.depth + 1;
                work[sp++] = right;
                work[sp++] = left;
                continue;
            }
            k.err_N = dN;
            k.err_L = dL;
            k.err_V = dV;
            k.n_unconverged = good ? 0 : 1;
            qtaim_ray_accum_add(tot, &k, 1.0);
        }
    }
}


/* ---- one direction ---- */

typedef struct qtaim_ray_out {
    qtaim_ray_accum a;   /* per steradian, in-basin segments only */
    int             unresolved;
    uint64_t        sig; /* which interatomic surfaces the ray meets, and in what order */
} qtaim_ray_out;

/* integrate 0: only the signature, for rays that serve to place a change of surfaces */
static void qtaim_ray_eval(const qtaim_basin_field *fd, const qtaim_ray_tol *tol, const double dir[3], int integrate,
                           double *scratch, qtaim_ray_out *out)
{
    double seg[2 * QTAIM_RAY_NSEG + 2];
    qtaim_crossing cross[2 * QTAIM_RAY_NSEG];
    int n_cross = 0, overflow = 0, unresolved = 0;
    int ns = qtaim_ray_segments(fd, dir, fd->compute_iqa, scratch, seg, cross, &n_cross, &overflow, &unresolved);
    memset(out, 0, sizeof(*out));
    out->unresolved = unresolved || overflow;
    for (int k = 0; integrate && k < ns; ++k) {
        qtaim_ray_radial(fd, tol, dir, seg[2 * k], seg[2 * k + 1], scratch, &out->a);
    }
    out->a.n_unconverged += overflow;
    /* crossings of negligible density do not shape the integrand */
    uint64_t sig = 1;
    for (int k = 0; k < n_cross; ++k) {
        double r = cross[k].r;
        double pt[3] = {fd->origin[0] + r * dir[0], fd->origin[1] + r * dir[1], fd->origin[2] + r * dir[2]};
        if (fd->density(fd->user, pt, scratch) * r * r < QTAIM_RAY_FEATURE * (qtaim_unit(fd) < 1.0 ? qtaim_unit(fd) : 1.0)) {
            continue;
        }
        sig = sig * 1000003u + (uint64_t)(2 * cross[k].neighbor + (k & 1) + 1);
    }
    out->sig = sig;
}

int32_t qtaim_basin_ray(const qtaim_basin_field *fd, const qtaim_ray_tol *t, const double dir[3], qtaim_ray_accum *out)
{
    double *scratch = (double *)malloc((size_t)fd->n_scratch * sizeof(double));
    if (!scratch) return QTAIM_ERR_NOMEM;
    qtaim_ray_tol tol = {t->N, t->L, t->E};
    qtaim_ray_out o;
    qtaim_ray_eval(fd, &tol, dir, 1, scratch, &o);
    *out = o.a;
    free(scratch);
    return QTAIM_OK;
}

/* ---- adaptive iterated cubature over the directions ----
 * Directions are (theta, phi) about a pole towards a neighbouring attractor. The integrand is smooth except where
 * a ray grazes an interatomic surface: there a pair of crossings is born and the ray integral has a square-root
 * onset, along curves on the sphere that no fixed mesh follows. Each meridian is therefore integrated by itself:
 * a scan finds the polar angles where the set of surfaces met changes, bisection places them, and they become
 * panel ends, approached with a quadratic change of variable that removes the square root. Panels are then halved,
 * largest Gauss-Kronrod difference first (at a further change of surfaces if one lies inside). The integral over
 * phi of these meridian integrals is adaptive in the same way, one meridian per node; meridians run in parallel.
 * Every decision and sum follows a fixed order, so the result does not depend on the schedule. */
#define QTAIM_LINE_NSCAN   64
#define QTAIM_LINE_NBREAK  24
#define QTAIM_LINE_NPANEL  64
#define QTAIM_BREAK_TOL    2e-4 /* placement of a change of surfaces, radians */
#define QTAIM_THETA_END    1e-6

static const double qtaim_k15x[8] = {0.991455371120812639206854697526329, 0.949107912342758524526189684047851,
                                     0.864864423359769072789712788640926, 0.741531185599394439863864773280788,
                                     0.586087235467691130294144845693013, 0.405845151377397166906606412076961,
                                     0.207784955007898467600689403773245, 0.000000000000000000000000000000000};
static const double qtaim_k15w[8] = {0.022935322010529224963732008058970, 0.063092092629978553290700663189204,
                                     0.104790010322250183839876322541518, 0.140653259715525918745189590510238,
                                     0.169004726639267902826583426598550, 0.190350578064785409913256402421014,
                                     0.204432940075298892414161999234649, 0.209482141084727828012999174891714};
static const double qtaim_g7w[4] = {0.129484966168869693270611432679082, 0.279705391489276667901467771423780,
                                    0.381830050505118944950369775488975, 0.417959183673469387755102040816327};

/* node i of the 15-point Kronrod rule on [-1, 1] and the weight of the embedded Gauss rule (0 where it has none) */
static void qtaim_k15(int i, double *x, double *wk, double *wg)
{
    int m = i < 8 ? i : 14 - i;
    *x = i < 7 ? -qtaim_k15x[m] : qtaim_k15x[m];
    *wk = qtaim_k15w[m];
    *wg = (m % 2) ? qtaim_g7w[m / 2] : 0.0;
}

typedef struct qtaim_tpanel {
    double          a, b;
    int32_t         ba, bb; /* the end is a change of surfaces */
    qtaim_ray_accum val;    /* Kronrod value */
    double          err_N, err_L, err_E;
    int32_t         n_change;
    double          ch_t[2]; /* theta of the nodes around the first change inside */
    uint64_t        ch_sig;  /* signature at ch_t[0] */
} qtaim_tpanel;

typedef struct qtaim_line {
    double          phi;
    qtaim_ray_accum val;
    double          err_N, err_L, err_E; /* of the rule along the meridian */
    int64_t         n_rays;
    int64_t         n_unresolved; /* rays, placing rays included, whose segments cannot be vouched for */
    int32_t         status;
} qtaim_line;

typedef struct qtaim_cub {
    const qtaim_basin_field *fd;
    qtaim_ray_tol            ray_tol;
    double                   frame[3][3]; /* e1, e2, pole */
    double                   line_N, line_L, line_E; /* tolerance of one meridian */
    double                   tol_N, tol_L, tol_E;    /* tol_L: what int (K - G) is held to, QTAIM_L_SLACK t->L */
    int32_t                  n_scan;
} qtaim_cub;

static void qtaim_line_ray(const qtaim_cub *c, qtaim_line *ln, double theta, int integrate, double *scratch,
                           qtaim_ray_out *out)
{
    double st = sin(theta), ct = cos(theta), cp = cos(ln->phi), sp = sin(ln->phi), d[3];
    for (int q = 0; q < 3; ++q) d[q] = st * (cp * c->frame[0][q] + sp * c->frame[1][q]) + ct * c->frame[2][q];
    qtaim_ray_eval(c->fd, &c->ray_tol, d, integrate, scratch, out);
    ln->n_rays += 1;
    ln->n_unresolved += out->unresolved;
    ln->val.n_points += out->a.n_points;
}

/* the polar angles in (a, b) at which the signature changes */
static void qtaim_line_breaks(const qtaim_cub *c, qtaim_line *ln, double a, uint64_t sa, double b, uint64_t sb,
                              double *scratch, double *brk, int *n)
{
    while (sa != sb && *n < QTAIM_LINE_NBREAK) {
        if (b - a <= QTAIM_BREAK_TOL) {
            brk[(*n)++] = 0.5 * (a + b);
            return;
        }
        double m = 0.5 * (a + b);
        qtaim_ray_out o;
        qtaim_line_ray(c, ln, m, 0, scratch, &o);
        qtaim_line_breaks(c, ln, a, sa, m, o.sig, scratch, brk, n);
        a = m;
        sa = o.sig;
    }
    if (sa != sb && *n >= QTAIM_LINE_NBREAK) ln->n_unresolved += 1; /* changes left over: do not vouch for them */
}

/* t in [0, 1] to h in [0, 1], quadratically towards an end that is a change of surfaces: a square-root onset there
 * becomes smooth */
static double qtaim_end_map(double t, int at0, int at1, double *dh)
{
    if (at0 && at1) { *dh = 6.0 * t * (1.0 - t); return t * t * (3.0 - 2.0 * t); }
    if (at0) { *dh = 2.0 * t; return t * t; }
    if (at1) { *dh = 2.0 * (1.0 - t); return 1.0 - (1.0 - t) * (1.0 - t); }
    *dh = 1.0;
    return t;
}

static void qtaim_line_panel(const qtaim_cub *c, qtaim_line *ln, qtaim_tpanel *p, double *scratch)
{
    qtaim_ray_accum k;
    double gN = 0.0, gL = 0.0, gE = 0.0, prev_t = 0.0;
    uint64_t prev_sig = 0;
    memset(&k, 0, sizeof(k));
    p->n_change = 0;
    for (int i = 0; i < 15; ++i) {
        double x, wk, wg;
        qtaim_k15(i, &x, &wk, &wg);
        double dh, h = qtaim_end_map(0.5 + 0.5 * x, p->ba, p->bb, &dh);
        double theta = p->a + (p->b - p->a) * h;
        double jac = 0.5 * (p->b - p->a) * dh * sin(theta);
        qtaim_ray_out o;
        qtaim_line_ray(c, ln, theta, 1, scratch, &o);
        o.a.n_points = 0;
        qtaim_ray_accum_add(&k, &o.a, wk * jac);
        gN += wg * jac * o.a.N;
        gL += wg * jac * (o.a.K - o.a.G);
        gE += wg * jac * (o.a.G + o.a.V_IQA);
        if (i > 0 && o.sig != prev_sig && p->n_change++ == 0) {
            p->ch_t[0] = prev_t;
            p->ch_t[1] = theta;
            p->ch_sig = prev_sig;
        }
        prev_sig = o.sig;
        prev_t = theta;
    }
    p->val = k;
    p->err_N = fabs(k.N - gN);
    p->err_L = fabs((k.K - k.G) - gL);
    p->err_E = c->fd->compute_iqa ? fabs((k.G + k.V_IQA) - gE) : 0.0;
}

static void qtaim_line_integrate(const qtaim_cub *c, qtaim_line *ln, double *scratch, qtaim_tpanel *pan)
{
    double brk[QTAIM_LINE_NBREAK];
    int nb = 0, ns = c->n_scan;
    qtaim_ray_out prev, now;
    double tp = QTAIM_THETA_END;
    memset(&ln->val, 0, sizeof(ln->val));
    ln->n_rays = 0;
    ln->n_unresolved = 0;
    qtaim_line_ray(c, ln, tp, 0, scratch, &prev);
    for (int i = 1; i <= ns; ++i) {
        double t = i == ns ? QTAIM_PI - QTAIM_THETA_END : QTAIM_PI * i / ns;
        qtaim_line_ray(c, ln, t, 0, scratch, &now);
        qtaim_line_breaks(c, ln, tp, prev.sig, t, now.sig, scratch, brk, &nb);
        tp = t;
        prev = now;
    }
    /* panel ends: the changes, and the thirds of the meridian where no change is near */
    double cut[QTAIM_LINE_NBREAK + 3];
    int isb[QTAIM_LINE_NBREAK + 3], nc = 0, j = 0;
    for (int k = 1; k <= 2; ++k) {
        double u = QTAIM_PI * k / 3.0;
        while (j < nb && brk[j] < u - 0.05) { cut[nc] = brk[j++]; isb[nc++] = 1; }
        if (!(j < nb && brk[j] <= u + 0.05) && !(nc > 0 && cut[nc - 1] > u - 0.05)) { cut[nc] = u; isb[nc++] = 0; }
    }
    while (j < nb) { cut[nc] = brk[j++]; isb[nc++] = 1; }
    cut[nc] = QTAIM_PI;
    isb[nc++] = 0;
    int np = 0, blo = 0;
    double lo = 0.0;
    for (int k = 0; k < nc; ++k) {
        qtaim_tpanel *p = &pan[np++];
        p->a = lo; p->b = cut[k]; p->ba = blo; p->bb = isb[k];
        qtaim_line_panel(c, ln, p, scratch);
        lo = cut[k];
        blo = isb[k];
    }
    for (;;) {
        double eN = 0.0, eL = 0.0, eE = 0.0, worst = 0.0;
        int w = -1;
        for (int k = 0; k < np; ++k) {
            eN += pan[k].err_N;
            eL += pan[k].err_L;
            eE += pan[k].err_E;
        }
        int over_L = eL > c->line_L; /* L joins the choice of panel only where it misses its own bound */
        for (int k = 0; k < np; ++k) {
            double sc = pan[k].err_N / c->line_N + (c->fd->compute_iqa ? pan[k].err_E / c->line_E : 0.0) +
                        (over_L ? pan[k].err_L / c->line_L : 0.0);
            if (pan[k].b - pan[k].a > 4.0 * QTAIM_BREAK_TOL && sc > worst) { worst = sc; w = k; }
        }
        if ((eN <= c->line_N && !over_L && (!c->fd->compute_iqa || eE <= c->line_E)) || w < 0 || np >= QTAIM_LINE_NPANEL) {
            break;
        }
        qtaim_tpanel p = pan[w];
        double m = 0.5 * (p.a + p.b);
        int at_change = 0;
        if (p.n_change) {
            /* a change that the scan stepped over: place it and end the halves on it */
            double inner[QTAIM_LINE_NBREAK];
            int ni = 0;
            qtaim_ray_out hi;
            qtaim_line_ray(c, ln, p.ch_t[1], 0, scratch, &hi);
            qtaim_line_breaks(c, ln, p.ch_t[0], p.ch_sig, p.ch_t[1], hi.sig, scratch, inner, &ni);
            if (ni && inner[0] - p.a > 4.0 * QTAIM_BREAK_TOL && p.b - inner[0] > 4.0 * QTAIM_BREAK_TOL) {
                m = inner[0];
                at_change = 1;
            }
        }
        qtaim_tpanel *left = &pan[w], *right = &pan[np++];
        left->a = p.a; left->b = m; left->ba = p.ba; left->bb = at_change;
        right->a = m; right->b = p.b; right->ba = at_change; right->bb = p.bb;
        qtaim_line_panel(c, ln, left, scratch);
        qtaim_line_panel(c, ln, right, scratch);
    }
    int64_t points = ln->val.n_points;
    memset(&ln->val, 0, sizeof(ln->val));
    ln->err_N = ln->err_L = ln->err_E = 0.0;
    for (int k = 0; k < np; ++k) {
        qtaim_ray_accum_add(&ln->val, &pan[k].val, 1.0);
        ln->err_N += pan[k].err_N;
        ln->err_L += pan[k].err_L;
        ln->err_E += pan[k].err_E;
    }
    ln->val.n_points = points;
}

typedef struct qtaim_line_job {
    const qtaim_cub *c;
    qtaim_line      *lines;
} qtaim_line_job;

static void qtaim_line_worker(qtaim_int begin, qtaim_int end, int32_t tid, void *arg)
{
    (void)tid;
    qtaim_line_job *lj = (qtaim_line_job *)arg;
    double *scratch = (double *)malloc((size_t)lj->c->fd->n_scratch * sizeof(double));
    qtaim_tpanel *pan = (qtaim_tpanel *)malloc(QTAIM_LINE_NPANEL * sizeof(qtaim_tpanel));
    for (qtaim_int i = begin; i < end; ++i) {
        if (!scratch || !pan) continue;
        qtaim_line_integrate(lj->c, &lj->lines[i], scratch, pan);
        lj->lines[i].status = QTAIM_OK;
    }
    free(scratch);
    free(pan);
}

typedef struct qtaim_rank {
    double  score;
    int32_t idx;
} qtaim_rank;

static int qtaim_rank_cmp(const void *a, const void *b)
{
    const qtaim_rank *x = (const qtaim_rank *)a, *y = (const qtaim_rank *)b;
    if (x->score != y->score) return x->score > y->score ? -1 : 1;
    return x->idx - y->idx;
}

typedef struct qtaim_pcell {
    double          a, b; /* phi */
    qtaim_ray_accum val;
    double          out_N, out_L, out_E; /* of the rule in phi */
    double          in_N, in_L, in_E;    /* of the meridians */
} qtaim_pcell;

static int32_t qtaim_pcells_evaluate(qtaim_ctx *ctx, const qtaim_cub *c, qtaim_pcell *cells, const int32_t *idx,
                                     int32_t n, int64_t *n_rays, int64_t *n_points, int64_t *n_unresolved)
{
    qtaim_int nl = (qtaim_int)n * 15;
    qtaim_line *lines = (qtaim_line *)calloc((size_t)nl, sizeof(qtaim_line));
    if (!lines) return QTAIM_ERR_NOMEM;
    for (int32_t k = 0; k < n; ++k) {
        const qtaim_pcell *q = &cells[idx[k]];
        for (int i = 0; i < 15; ++i) {
            double x, wk, wg;
            qtaim_k15(i, &x, &wk, &wg);
            lines[15 * k + i].phi = 0.5 * (q->a + q->b) + 0.5 * (q->b - q->a) * x;
            lines[15 * k + i].status = QTAIM_ERR_NOMEM;
        }
    }
    qtaim_line_job lj = {c, lines};
    qtaim_parallel_for(ctx, nl, qtaim_line_worker, &lj);
    int32_t status = QTAIM_OK;
    for (qtaim_int i = 0; i < nl; ++i) {
        if (lines[i].status != QTAIM_OK) status = lines[i].status;
    }
    for (int32_t k = 0; k < n && status == QTAIM_OK; ++k) {
        qtaim_pcell *q = &cells[idx[k]];
        double gN = 0.0, gL = 0.0, gE = 0.0, half = 0.5 * (q->b - q->a);
        memset(&q->val, 0, sizeof(q->val));
        q->in_N = q->in_L = q->in_E = 0.0;
        for (int i = 0; i < 15; ++i) {
            const qtaim_line *ln = &lines[15 * k + i];
            double x, wk, wg;
            qtaim_k15(i, &x, &wk, &wg);
            qtaim_ray_accum v = ln->val;
            *n_points += v.n_points;
            v.n_points = 0;
            qtaim_ray_accum_add(&q->val, &v, wk * half);
            gN += wg * half * ln->val.N;
            gL += wg * half * (ln->val.K - ln->val.G);
            gE += wg * half * (ln->val.G + ln->val.V_IQA);
            q->in_N += wk * half * ln->err_N;
            q->in_L += wk * half * ln->err_L;
            q->in_E += wk * half * ln->err_E;
            *n_rays += ln->n_rays;
            *n_unresolved += ln->n_unresolved;
        }
        q->out_N = fabs(q->val.N - gN);
        q->out_L = fabs((q->val.K - q->val.G) - gL);
        q->out_E = c->fd->compute_iqa ? fabs((q->val.G + q->val.V_IQA) - gE) : 0.0;
    }
    free(lines);
    return status;
}

/* pole towards the neighbouring attractor of largest weight / distance^4; the zero of phi towards the next one that
 * is off that axis. Surfaces then lie roughly around the pole. */
static void qtaim_basin_frame(const qtaim_basin_field *fd, double e[3][3])
{
    double best = 0.0, second = 0.0;
    int32_t b1 = -1;
    e[2][0] = 0.0; e[2][1] = 0.0; e[2][2] = 1.0;
    e[0][0] = 1.0; e[0][1] = 0.0; e[0][2] = 0.0;
    for (int pass = 0; pass < 2; ++pass) {
        for (int32_t b = 0; b < fd->n_attr; ++b) {
            if (b == fd->target || (pass && b == b1)) continue;
            double v[3], d2 = 0.0, par = 0.0, perp = 0.0;
            for (int q = 0; q < 3; ++q) {
                v[q] = fd->attr_xyz[3 * b + q] - fd->origin[q];
                d2 += v[q] * v[q];
                par += v[q] * e[2][q];
            }
            if (!(d2 > 1e-4)) continue;
            double score = (fd->attr_weight ? fd->attr_weight[b] : 1.0) / (d2 * d2);
            if (pass == 0) {
                if (score > best * (1.0 + 1e-8)) { best = score; b1 = b; }
                continue;
            }
            for (int q = 0; q < 3; ++q) { v[q] -= par * e[2][q]; perp += v[q] * v[q]; }
            if (perp > 1e-4 && score > second * (1.0 + 1e-8)) {
                second = score;
                for (int q = 0; q < 3; ++q) e[0][q] = v[q] / sqrt(perp);
            }
        }
        if (pass == 0 && b1 >= 0) {
            double l = 0.0;
            for (int q = 0; q < 3; ++q) {
                e[2][q] = fd->attr_xyz[3 * b1 + q] - fd->origin[q];
                l += e[2][q] * e[2][q];
            }
            for (int q = 0; q < 3; ++q) e[2][q] /= sqrt(l);
        }
    }
    if (second == 0.0) { /* no second direction: any unit vector across the pole */
        int ax = fabs(e[2][0]) < 0.9 ? 0 : 1;
        double l = 0.0;
        for (int q = 0; q < 3; ++q) {
            e[0][q] = (q == ax ? 1.0 : 0.0) - e[2][ax] * e[2][q];
            l += e[0][q] * e[0][q];
        }
        for (int q = 0; q < 3; ++q) e[0][q] /= sqrt(l);
    }
    e[1][0] = e[2][1] * e[0][2] - e[2][2] * e[0][1];
    e[1][1] = e[2][2] * e[0][0] - e[2][0] * e[0][2];
    e[1][2] = e[2][0] * e[0][1] - e[2][1] * e[0][0];
}

int32_t qtaim_basin_cubature(qtaim_ctx *ctx, const qtaim_basin_field *fd, const qtaim_ray_tol *t, int32_t n_scan,
                             int32_t n_sectors, int64_t max_rays, qtaim_ray_accum *total, qtaim_basin_report *rep)
{
    qtaim_cub c;
    memset(&c, 0, sizeof(c));
    c.fd = fd;
    c.ray_tol.N = t->N; c.ray_tol.L = t->L; c.ray_tol.E = t->E;
    c.tol_N = t->N;
    c.tol_E = t->E;
    c.line_N = t->N / (4.0 * QTAIM_PI); /* the meridians together then use at most half of the tolerance */
    c.line_E = t->E / (4.0 * QTAIM_PI);
    c.tol_L = QTAIM_L_SLACK * t->L;
    c.line_L = c.tol_L / (4.0 * QTAIM_PI);
    c.n_scan = n_scan < 8 ? 8 : (n_scan > QTAIM_LINE_NSCAN ? QTAIM_LINE_NSCAN : n_scan);
    qtaim_basin_frame(fd, c.frame);

    int32_t n0 = n_sectors < 2 ? 2 : (n_sectors > 64 ? 64 : n_sectors), n = n0, cap = 4 * n0 + 64;
    qtaim_pcell *cells = (qtaim_pcell *)calloc((size_t)cap, sizeof(qtaim_pcell));
    int32_t *idx = (int32_t *)malloc(2u * (size_t)cap * sizeof(int32_t));
    qtaim_rank *rank = (qtaim_rank *)malloc((size_t)cap * sizeof(qtaim_rank));
    int32_t status = (cells && idx && rank) ? QTAIM_OK : QTAIM_ERR_NOMEM;
    int64_t n_rays = 0, n_points = 0, n_unresolved = 0;
    if (status == QTAIM_OK) {
        for (int32_t k = 0; k < n; ++k) {
            cells[k].a = QTAIM_TWO_PI * k / n;
            cells[k].b = QTAIM_TWO_PI * (k + 1) / n;
            idx[k] = k;
        }
        status = qtaim_pcells_evaluate(ctx, &c, cells, idx, n, &n_rays, &n_points, &n_unresolved);
    }
    int converged = 0;
    while (status == QTAIM_OK) {
        double eN = 0.0, eL = 0.0, eE = 0.0, inN = 0.0, inL = 0.0, inE = 0.0;
        for (int32_t k = 0; k < n; ++k) {
            eN += cells[k].out_N;
            eL += cells[k].out_L;
            eE += cells[k].out_E;
            inN += cells[k].in_N;
            inL += cells[k].in_L;
            inE += cells[k].in_E;
        }
        int over_L = eL + inL > c.tol_L;
        converged = eN + inN <= c.tol_N && !over_L && (!fd->compute_iqa || eE + inE <= c.tol_E);
        if (converged) break;
        /* halving in phi cannot remove what the meridians leave */
        if (eN <= 0.25 * c.tol_N && (!over_L || eL <= 0.25 * c.tol_L) && (!fd->compute_iqa || eE <= 0.25 * c.tol_E)) {
            break;
        }
        double total_score = 0.0;
        int32_t nr = 0;
        for (int32_t k = 0; k < n; ++k) {
            double sc = cells[k].out_N / c.tol_N + (over_L ? cells[k].out_L / c.tol_L : 0.0) +
                        (fd->compute_iqa ? cells[k].out_E / c.tol_E : 0.0);
            if (sc > 0.0 && cells[k].b - cells[k].a > 1e-6) {
                rank[nr].score = sc;
                rank[nr].idx = k;
                total_score += sc;
                ++nr;
            }
        }
        qsort(rank, (size_t)nr, sizeof(qtaim_rank), qtaim_rank_cmp);
        int32_t take = 0;
        double acc = 0.0;
        while (take < nr && acc < 0.7 * total_score) acc += rank[take++].score;
        int64_t per_cell = n_rays / (int64_t)(2 * n - n0); /* cells evaluated so far */
        int64_t room = (max_rays - n_rays) / (2 * (per_cell > 0 ? per_cell : 1));
        if (take > room) take = room > 0 ? (int32_t)room : 0;
        if (take == 0) break;
        if (n + take > cap) {
            cap = 2 * (n + take);
            qtaim_pcell *c2 = (qtaim_pcell *)realloc(cells, (size_t)cap * sizeof(qtaim_pcell));
            if (c2) cells = c2;
            int32_t *i2 = (int32_t *)realloc(idx, 2u * (size_t)cap * sizeof(int32_t));
            if (i2) idx = i2;
            qtaim_rank *r2 = (qtaim_rank *)realloc(rank, (size_t)cap * sizeof(qtaim_rank));
            if (r2) rank = r2;
            if (!c2 || !i2 || !r2) { status = QTAIM_ERR_NOMEM; break; }
        }
        for (int32_t k = 0; k < take; ++k) {
            int32_t at = rank[k].idx;
            double a = cells[at].a, b = cells[at].b, mid = 0.5 * (a + b);
            cells[at].a = a; cells[at].b = mid;
            cells[n + k].a = mid; cells[n + k].b = b;
            idx[2 * k] = at;
            idx[2 * k + 1] = n + k;
        }
        n += take;
        status = qtaim_pcells_evaluate(ctx, &c, cells, idx, 2 * take, &n_rays, &n_points, &n_unresolved);
    }
    if (status == QTAIM_OK) {
        memset(total, 0, sizeof(*total));
        double ang_N = 0.0, ang_E = 0.0;
        for (int32_t k = 0; k < n; ++k) {
            qtaim_ray_accum_add(total, &cells[k].val, 1.0);
            ang_N += cells[k].out_N + cells[k].in_N;
            ang_E += cells[k].out_E + cells[k].in_E;
        }
        total->n_points = n_points;
        if (rep) {
            rep->radial_error_N = total->err_N;
            rep->radial_error_L = total->err_L;
            rep->radial_error_E = total->err_V;
            rep->angular_error_N = ang_N;
            rep->angular_error_E = ang_E;
            rep->n_rays = n_rays;
            rep->n_points = n_points;
            int64_t bad = total->n_unconverged + n_unresolved;
            rep->n_unconverged_panels = bad > INT32_MAX ? INT32_MAX : (int32_t)bad;
            /* the radial rule has to have met its tolerances too, panels accepted at the bisection limit and all */
            rep->converged = converged && n_unresolved == 0 && total->err_N <= t->N && total->err_L <= c.tol_L &&
                             (!fd->compute_iqa || total->err_V <= t->E);
        }
    }
    free(cells);
    free(idx);
    free(rank);
    return status;
}
