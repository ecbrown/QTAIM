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
#define QTAIM_BOUNDARY_TOL 3e-9 /* lateral error of one ascent step that places a surface crossing, bohr */
#define QTAIM_BRACKET_TOL  3e-7 /* lateral error for ascents that only propose a bracket */
#define QTAIM_PROBE_TOL    1.2e-4 /* the same, for the samples along a ray (owners at a change are confirmed) */
#define QTAIM_L_SLACK      20.0   /* converged holds int (K - G) to this many times the tolerance of its radial rule */
#define QTAIM_ASCENT_STEPS 6000   /* unit-speed steps before an ascent is continued by qtaim_ascent_stiff */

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

/* the listed attractor nearest to x, and its distance where d_out is given; of equal distances the first */
static int32_t qtaim_nearest_attractor(const qtaim_basin_field *fd, const double x[3], double *d_out)
{
    int32_t best = 0;
    double d_best = 1e300;
    for (int32_t a = 0; a < fd->n_attr; ++a) {
        double dx = x[0] - fd->attr_xyz[3 * a + 0];
        double dy = x[1] - fd->attr_xyz[3 * a + 1];
        double dz = x[2] - fd->attr_xyz[3 * a + 2];
        double d2 = dx * dx + dy * dy + dz * dz;
        if (d2 < d_best) { d_best = d2; best = a; }
    }
    if (d_out) *d_out = sqrt(d_best);
    return best;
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

#define QTAIM_STIFF_STEPS      3000
#define QTAIM_RESUME_GRADIENT  0.02 /* |grad ln rho| from which a stiff path goes back to the unit-speed rule */
#define QTAIM_ASCENT_LEGS      4
#define QTAIM_STIFF_TOL        3e-7 /* bohr: the finest lateral tolerance of a step of qtaim_ascent_stiff */

/* Finishes an ascent that the unit-speed rule cannot: beside a nearly degenerate pair of critical points the density
 * is flat along one axis by many orders of magnitude, ln rho no longer rises by more than its rounding in a step that
 * the rule would accept, and the path creeps or stops. Here dx/ds = grad ln rho is advanced by exponential steps of
 * the linearized field, which are exact in a stiff linear region, and checked against two half steps. unresolved_out
 * is set when the ascent still ends nowhere that can be named: it converged on a maximum that is no listed attractor,
 * or ran out of steps. A maximum of density 1e-8 or more further than QTAIM_UNLISTED from every attractor goes to the
 * listed attractor nearest to the start pt_in, as for an ascent that the unit-speed rule left there. A point of
 * vanishing gradient that is not a maximum lies on an interatomic surface and has no owner; the nearest attractor is
 * returned for it. With may_resume the path is handed back (-1) once it has left the flat region, where the unit-speed
 * rule is much cheaper. captured_out, when given, is set where the path enters a capture ball. The lateral tolerance of
 * a step is lat_tol, but not below QTAIM_STIFF_TOL, the value at which the routine was written and tested: where the
 * density is flat for a bohr or more (|grad ln rho| below 1e-3 on the path of pitchfork_3e-6_x10 in
 * tests/test_basin_exact.c) its steps are limited by the tolerance, and at 3e-9 the path needs more than
 * QTAIM_STIFF_STEPS of them and is reported unresolved. */
static int32_t qtaim_ascent_stiff(const qtaim_basin_field *fd, const double pt_in[3], double cur[3], double lat_tol,
                                  int may_resume, double *scratch, double *gmin_out, int *unresolved_out,
                                  int *captured_out)
{
    double ln = 0.0, g[3], len = 1e-3, g0 = -1.0;
    if (lat_tol < QTAIM_STIFF_TOL) lat_tol = QTAIM_STIFF_TOL;
    fd->log_density(fd->user, cur, scratch, &ln, g);
    for (int step = 0; step < QTAIM_STIFF_STEPS; ++step) {
        double d1;
        int32_t a = qtaim_nearest_attractor(fd, cur, &d1);
        if (d1 < fd->attr_cap[a]) {
            if (captured_out) *captured_out = 1;
            return a;
        }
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
            if (concave && ln >= log(qtaim_unlisted_rho(fd))) {
                if (unresolved_out) *unresolved_out = 1;
                if (d1 > QTAIM_UNLISTED) return qtaim_nearest_attractor(fd, pt_in, NULL);
            }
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
            double dq = cand[q] - (cur[q] + full[q]);
            err += dq * dq;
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

/* An ascent from start that stopped at cur, d from the nearest attractor. If it stopped on a maximum of density 1e-8
 * or more that the list lacks (further than QTAIM_UNLISTED from every attractor), start goes to the listed attractor
 * nearest to start: the basin of such a maximum is shared among the listed attractors by distance from them, on
 * every call path. The attractor nearest to the stopping point would be decided by rounding where that maximum is
 * equally far from two of them, as midway between the nuclei of Li2. *unlisted_out, when given, is then set. Any
 * other stop is carried on by qtaim_ascent_stiff from cur, whose owner is returned, or -1 where the path is to go on
 * with the unit-speed rule (may_resume). */
static int32_t qtaim_ascent_stopped(const qtaim_basin_field *fd, const double start[3], double cur[3], double d,
                                    double lat_tol, int may_resume, double *scratch, double *gmin_out,
                                    int *unlisted_out, int *captured_out)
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
            return qtaim_nearest_attractor(fd, start, NULL);
        }
    }
    return qtaim_ascent_stiff(fd, start, cur, lat_tol, may_resume, scratch, gmin_out, unlisted_out, captured_out);
}

/* Adaptive 3rd-order Bogacki-Shampine RK23 (FSAL) steepest-ascent basin owner
 * with embedded 2nd-order curvature/lateral error control, Pin(4,4) mirror guards,
 * and scale-proportional vacuum tail acceleration. An ascent that the unit-speed rule cannot finish within
 * QTAIM_ASCENT_STEPS steps, or that it stops short of every attractor, is carried on by qtaim_ascent_stiff. */
QTAIM_INTERNAL int32_t qtaim_basin_owner(
    const qtaim_basin_field *fd,
    const double pt_in[3],
    double lat_tol,
    double *scratch,
    double *gmin_out, /* may be NULL: the smallest |grad ln rho| met on the way */
    int *unlisted_out,
    int *captured_out)
{
    const double *att_xyz = fd->attr_xyz, *att_cap = fd->attr_cap;
    if (gmin_out) *gmin_out = 1e30;
    if (captured_out) *captured_out = 0;
    if (fd->n_attr <= 1 && qtaim_basin_reach(fd) == 0.0) {
        if (captured_out) *captured_out = 1;
        return 0;
    }
    double cur[3] = {pt_in[0], pt_in[1], pt_in[2]};
    double rho_cur = 0.0, g1[3] = {0.0}; /* ln(rho), grad(rho)/rho */
    fd->log_density(fd->user, cur, scratch, &rho_cur, g1);

    if (gmin_out) *gmin_out = sqrt(g1[0] * g1[0] + g1[1] * g1[1] + g1[2] * g1[2]);

    /* the legs of the unit-speed rule, between which qtaim_ascent_stiff carries the path through flat regions */
    for (int leg = 0;; ++leg) {
        /* Start cautiously near probed IAS points; grow smoothly in straight funnels */
        double h = 0.035;
        double d_stop = 1e30; /* distance from the nearest attractor where the unit-speed rule stopped */
        int stopped = 0;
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
            if (d1 < att_cap[min_a]) {
                if (captured_out) *captured_out = 1;
                return min_a;
            }

            double gn1 = sqrt(g1[0] * g1[0] + g1[1] * g1[1] + g1[2] * g1[2]);
            if (gn1 < 1e-14) {
                d_stop = d1;
                stopped = 1;
                break;
            }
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
                /* The fallback Euler half-step is the already evaluated second stage. */
                if (sl <= 2e-4 && ln_p2 > rho_cur && !qtaim_crossed_any_mirror(fd, pt_in, p2)) {
                    memcpy(cur, p2, sizeof(cur));
                    rho_cur = ln_p2;
                    if (gmin_out) qtaim_gradient_minimum(g1, g2, gmin_out);
                    memcpy(g1, g2, sizeof(g1));
                    h = 0.5 * sl;
                    accepted = 1;
                    break;
                }
                sl *= 0.5;
                h = sl;
            }
            if (!accepted) {
                d_stop = d1;
                stopped = 1;
                break;
            }
        }
        /* the steps ran out */
        if (!stopped) (void)qtaim_nearest_attractor(fd, cur, &d_stop);
        int32_t owner = qtaim_ascent_stopped(fd, pt_in, cur, d_stop, lat_tol, leg + 1 < QTAIM_ASCENT_LEGS, scratch,
                                             gmin_out, unlisted_out, captured_out);
        if (owner >= 0) return owner;
        fd->log_density(fd->user, cur, scratch, &rho_cur, g1);
    }
}

/* ---- capture radii ---- */
#define QTAIM_CAPTURE_MIN   1e-5
#define QTAIM_CAPTURE_REACH 6.0 /* bohr: attractors towards which a ball is also sampled */
#define QTAIM_CAPTURE_TOL   3e-7 /* lateral ascent tolerance for checking a capture ball, bohr */

static int qtaim_capture_sample(const qtaim_basin_field *fd, const double *cap, double *tmp, int32_t a, double r,
                                const double u[3], double *scratch)
{
    qtaim_basin_field f = *fd;
    memcpy(tmp, cap, (size_t)fd->n_attr * sizeof(double));
    tmp[a] = 0.125 * r;
    f.attr_cap = tmp;
    const double *c = &fd->attr_xyz[3 * a];
    double x[3] = {c[0] + r * u[0], c[1] + r * u[1], c[2] + r * u[2]};
    /* an ascent that ends on a maximum the list lacks does not end on the ball's attractor, whoever it is given to */
    int unlisted = 0;
    int32_t owner = qtaim_basin_owner(&f, x, QTAIM_CAPTURE_TOL, scratch, NULL, &unlisted, NULL);
    return owner == a && !unlisted;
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

/* Dormand-Prince 5(4) proposes a basin owner when only the endpoint is used.
 * The final derivative becomes the first derivative of the next accepted step.
 * Return -1 if the trace never reaches a capture ball. */
static int32_t qtaim_basin_owner_dp(const qtaim_basin_field *fd, const double start[3], double lat_tol,
                                    double *scratch)
{
    static const double stages[6][6] = {
        {1.0 / 5.0},
        {3.0 / 40.0, 9.0 / 40.0},
        {44.0 / 45.0, -56.0 / 15.0, 32.0 / 9.0},
        {19372.0 / 6561.0, -25360.0 / 2187.0, 64448.0 / 6561.0, -212.0 / 729.0},
        {9017.0 / 3168.0, -355.0 / 33.0, 46732.0 / 5247.0, 49.0 / 176.0, -5103.0 / 18656.0},
        {35.0 / 384.0, 0.0, 500.0 / 1113.0, 125.0 / 192.0, -2187.0 / 6784.0, 11.0 / 84.0}
    };
    static const double difference[7] = {
        71.0 / 57600.0, 0.0, -71.0 / 16695.0, 71.0 / 1920.0, -17253.0 / 339200.0, 22.0 / 525.0, -1.0 / 40.0
    };
    double cur[3] = {start[0], start[1], start[2]};
    double h = 0.035, rho, grad[3];
    fd->log_density(fd->user, cur, scratch, &rho, grad);
    double grad_norm = sqrt(grad[0] * grad[0] + grad[1] * grad[1] + grad[2] * grad[2]);
    if (!(grad_norm > 1e-14) || !isfinite(grad_norm) || !isfinite(rho)) return -1;
    double k[7][3];
    for (int q = 0; q < 3; ++q) k[0][q] = grad[q] / grad_norm;

    for (int step = 0; step < 1000; ++step) {
        int32_t nearest = qtaim_nearest_attractor(fd, cur, NULL);
        const double *center = &fd->attr_xyz[3 * nearest];
        double dx = cur[0] - center[0], dy = cur[1] - center[1], dz = cur[2] - center[2];
        double distance = sqrt(dx * dx + dy * dy + dz * dz);
        if (distance < fd->attr_cap[nearest]) return nearest;
        double step_maximum = distance > 4.0 ? 0.18 * distance : fmin(0.35 * distance, 0.22);
        double tolerance = distance > 4.0 ? lat_tol * 0.25 * distance : lat_tol;
        h = fmin(h, step_maximum);
        int accepted = 0;
        for (int retry = 0; retry < 24 && h > 1e-7; ++retry) {
            double point[3], trial_rho = rho;
            int invalid = 0;
            for (int j = 1; j < 7; ++j) {
                for (int q = 0; q < 3; ++q) {
                    double direction = 0.0;
                    for (int i = 0; i < j; ++i) direction += stages[j - 1][i] * k[i][q];
                    point[q] = cur[q] + h * direction;
                }
                if (qtaim_crossed_any_mirror(fd, start, point)) { invalid = 1; break; }
                fd->log_density(fd->user, point, scratch, &trial_rho, grad);
                grad_norm = sqrt(grad[0] * grad[0] + grad[1] * grad[1] + grad[2] * grad[2]);
                if (!(grad_norm > 1e-14) || !isfinite(grad_norm) || !isfinite(trial_rho)) { invalid = 1; break; }
                for (int q = 0; q < 3; ++q) k[j][q] = grad[q] / grad_norm;
                double alignment = k[j][0] * k[0][0] + k[j][1] * k[0][1] + k[j][2] * k[0][2];
                if (alignment < 0.25) { invalid = 1; break; }
            }
            if (invalid || !(trial_rho > rho)) { h *= 0.45; continue; }

            double error_squared = 0.0;
            for (int q = 0; q < 3; ++q) {
                double error = 0.0;
                for (int i = 0; i < 7; ++i) error += difference[i] * k[i][q];
                error_squared += error * error;
            }
            double error = h * sqrt(error_squared);
            double factor = error > 0.0 ? 0.88 * pow(tolerance / error, 0.2) : 2.2;
            if (error > tolerance) { h *= fmax(0.25, fmin(0.70, factor)); continue; }
            for (int q = 0; q < 3; ++q) {
                cur[q] = point[q];
                k[0][q] = k[6][q];
            }
            rho = trial_rho;
            h *= fmax(0.8, fmin(2.2, factor));
            accepted = 1;
            break;
        }
        if (!accepted) return -1;
    }
    return -1;
}

/* ---- counters (1.12.0): off unless a test or a measurement turns them on; plain integers for a serial context ---- */
static int     qtaim_stats_flag = 0;
static int64_t qtaim_stats_value[QTAIM_STAT_COUNT];

QTAIM_INTERNAL void qtaim_basin_stats_enable(int on) { qtaim_stats_flag = on; }
QTAIM_INTERNAL int  qtaim_basin_stats_on(void)
{
    /* the other accessors are for the tests; naming them here keeps the amalgamation, which makes them static, from
     * reporting them as unused */
    (void)qtaim_basin_stats_enable;
    (void)qtaim_basin_stats_reset;
    (void)qtaim_basin_stats_get;
    return qtaim_stats_flag;
}
QTAIM_INTERNAL void qtaim_basin_stats_reset(void) { memset(qtaim_stats_value, 0, sizeof(qtaim_stats_value)); }
QTAIM_INTERNAL void qtaim_basin_stats_add(int which, int64_t n)
{
    if (qtaim_stats_flag && which >= 0 && which < QTAIM_STAT_COUNT) qtaim_stats_value[which] += n;
}
QTAIM_INTERNAL int64_t qtaim_basin_stats_get(int which)
{
    return which >= 0 && which < QTAIM_STAT_COUNT ? qtaim_stats_value[which] : 0;
}

/* ---- another unit of length ---- */
struct qtaim_basin_view {
    qtaim_basin_field        f;  /* what the integrator sees */
    struct qtaim_basin_view *guide_view; /* the guide of the field in the same unit (NULL without one) */
    const qtaim_basin_field *in; /* the field in bohr */
    double                   unit;
    double                   mirror_point[3];
    double                  *data; /* attractors, radii, centers: in the same allocation, after the structure */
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
    v->guide_view = NULL;
    if (fd->guide) {
        /* the guide is in the same unit of length as its field: its own view */
        v->guide_view = qtaim_basin_view_create(fd->guide, unit);
        if (!v->guide_view) { free(v); return NULL; }
        v->f.guide = &v->guide_view->f;
    }
    v->data = (double *)(v + 1);
    double *attr = v->data, *cap = attr + 3 * na, *center = cap + na;
    for (size_t k = 0; k < 3 * na; ++k) attr[k] = fd->attr_xyz[k] / unit;
    for (size_t k = 0; k < na; ++k) cap[k] = fd->attr_cap[k] / unit;
    for (size_t k = 0; k < 3 * nc; ++k) center[k] = fd->center_xyz[k] / unit;
    v->f.user = v;
    v->f.log_density = qtaim_view_log_density;
    v->f.density = qtaim_view_density;
    v->f.sample = qtaim_view_sample;
    v->f.attr_xyz = attr;
    v->f.attr_cap = cap;
    v->f.center_xyz = nc ? center : NULL;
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
    if (v) qtaim_basin_view_destroy(v->guide_view);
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
 * down until the owner changes or the minimum is seen to stay away from zero.
 *
 * Samples are ascended at QTAIM_PROBE_TOL, which can put a point close to a surface into the wrong basin. Every
 * sample on either side of a change of owner is therefore ascended again at QTAIM_BOUNDARY_TOL, and so is every
 * point placed by bisection; an owner that changes on confirmation reopens the intervals on both of its sides. A
 * crossing is recorded only between two such confirmed points (a coarse owner kept as the end of a bracket once moved
 * a crossing of a ray of ethane by 2.2e-3 bohr). */
#define QTAIM_RAY_NPROBE 512
#define QTAIM_RAY_NLIST  (4 * QTAIM_RAY_NPROBE) /* the probes of the scan and those placed between them */
#define QTAIM_RAY_NCROSS (2 * QTAIM_RAY_NSEG)
#define QTAIM_RAY_DIP    0.7 /* minima of |grad ln rho| below this are followed */

typedef struct qtaim_probe {
    double  r;
    double  g;     /* smallest |grad ln rho| on the ascent from r */
    int32_t owner;
    int32_t fine;  /* the ascent ran at QTAIM_BOUNDARY_TOL (qtaim_ascent_stiff, where used, at QTAIM_STIFF_TOL) */
    int     captured; /* terminal capture, rather than the fallback owner */
} qtaim_probe;

typedef struct qtaim_ray_hint {
    double theta;
    qtaim_crossing crossing;
} qtaim_ray_hint;

typedef struct qtaim_ray_scan {
    const qtaim_basin_field *fd;
    const double    *dir;
    double          *scratch;
    int              overflow;
    int              unlisted; /* some ascent ended on a maximum that is not in the list */
    int              n;        /* probes in p, in order of r */
    qtaim_probe      p[QTAIM_RAY_NLIST];
} qtaim_ray_scan;

static qtaim_probe qtaim_ray_probe(qtaim_ray_scan *s, double r, double lat_tol)
{
    const double *ctr = s->fd->origin;
    double pt[3] = {ctr[0] + r * s->dir[0], ctr[1] + r * s->dir[1], ctr[2] + r * s->dir[2]};
    qtaim_probe p;
    p.r = r;
    qtaim_basin_stats_add(QTAIM_STAT_PROBES, 1);
    p.owner = qtaim_basin_owner(s->fd, pt, lat_tol, s->scratch, &p.g, &s->unlisted, &p.captured);
    p.fine = lat_tol <= QTAIM_BOUNDARY_TOL;
    return p;
}

/* puts q into the list in order of r; 0 when the list is full */
static int qtaim_ray_insert(qtaim_ray_scan *s, qtaim_probe q)
{
    if (s->n >= QTAIM_RAY_NLIST) {
        s->overflow = 1;
        return 0;
    }
    int i = s->n;
    while (i > 0 && s->p[i - 1].r > q.r) {
        s->p[i] = s->p[i - 1];
        --i;
    }
    s->p[i] = q;
    ++s->n;
    return 1;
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

static double qtaim_ray_bracket_width(double radius)
{
    return 2e-8 * (1.0 + radius * radius / 16.0);
}

/* The two previous crossings predict the intersection with a local line
 * in polar coordinates. With no usable history, use the attractor bisector. */
static double qtaim_ray_predict(const qtaim_ray_scan *s, double theta, const qtaim_ray_hint hint[2],
                                int32_t neighbor, double *pad)
{
    double dt = theta - hint[0].theta, span = hint[0].theta - hint[1].theta;
    if (hint[0].crossing.r > 0.0 && hint[1].crossing.r > 0.0 &&
        hint[0].crossing.neighbor == neighbor && hint[1].crossing.neighbor == neighbor &&
        fabs(dt) < 0.15 && fabs(span) > 1e-6 && fabs(span) < 0.15) {
        double inv_r = (sin(span + dt) / hint[0].crossing.r - sin(dt) / hint[1].crossing.r) / sin(span);
        if (!(inv_r > 0.0)) return 0.0;
        double radius = 1.0 / inv_r;
        *pad = fmin(*pad, fmax(8.0 * qtaim_ray_bracket_width(radius), 0.5 * radius * fabs(dt * (dt + span))));
        return radius;
    }
    const double *other = &s->fd->attr_xyz[3 * neighbor];
    double d2 = 0.0, projected = 0.0;
    for (int k = 0; k < 3; ++k) {
        double d = other[k] - s->fd->origin[k];
        d2 += d * d;
        projected += d * s->dir[k];
    }
    return projected > 0.0 ? 0.5 * d2 / projected : 0.0;
}

/* A change in either direction or a third owner contributes evidence to
 * the general crossing search. Same-owner endpoints leave it as it was. */
static int qtaim_ray_check_bracket(qtaim_ray_scan *s, qtaim_probe lo, qtaim_probe hi, double a, double b,
                                  int require_capture)
{
    qtaim_probe left = a == lo.r ? lo : qtaim_ray_probe(s, a, QTAIM_BOUNDARY_TOL);
    qtaim_probe right = b == hi.r ? hi : qtaim_ray_probe(s, b, QTAIM_BOUNDARY_TOL);
    if (require_capture && (!left.captured || !right.captured)) return 0;
    if (left.owner == right.owner && (left.owner == lo.owner || left.owner == hi.owner)) return 0;
    if (a > lo.r) qtaim_ray_insert(s, left);
    if (b < hi.r) qtaim_ray_insert(s, right);
    return 1;
}

static int qtaim_ray_only_change(const qtaim_ray_scan *s)
{
    int change = -1;
    for (int i = 0; i + 1 < s->n; ++i) {
        if (s->p[i].owner == s->p[i + 1].owner) continue;
        if (change >= 0) return -1;
        change = i;
    }
    return change;
}

/* Try a tighter bracket on a ray with one observed exit. Keep all existing
 * probes, including those placed by the transverse-gradient and dip
 * searches. The prediction and the looser ascents only propose radii. */
static void qtaim_ray_narrow(qtaim_ray_scan *s, double theta, const qtaim_ray_hint hint[2])
{
    int change = qtaim_ray_only_change(s);
    if (change < 0 || s->n > QTAIM_RAY_NLIST - 2 || s->unlisted) return;
    qtaim_probe lo = s->p[change], hi = s->p[change + 1];
    int32_t neighbor = hi.owner;
    if (lo.owner != s->fd->target || neighbor < 0 || neighbor >= s->fd->n_attr) return;

    double width = hi.r - lo.r, pad = 0.04 * width;
    double radius = qtaim_ray_predict(s, theta, hint, neighbor, &pad);
    if (pad > qtaim_ray_bracket_width(lo.r) && lo.r < radius - pad && radius + pad < hi.r &&
        qtaim_ray_check_bracket(s, lo, hi, radius - pad, radius + pad, 0)) return;

    double a = lo.r, b = hi.r, scout_width = 1000.0 * qtaim_ray_bracket_width(lo.r);
    if (width <= 16.0 * scout_width || s->unlisted) return;
    /* Do the early bisections with a looser ascent, then recheck both
     * sides of an expanded bracket at the final tolerance. */
    while (b - a > scout_width) {
        double mid = 0.5 * (a + b);
        qtaim_probe p = qtaim_ray_probe(s, mid, QTAIM_BRACKET_TOL);
        if (p.owner == lo.owner) a = mid;
        else if (p.owner == hi.owner) b = mid;
        else {
            p = qtaim_ray_probe(s, mid, QTAIM_BOUNDARY_TOL);
            if (p.owner != lo.owner && p.owner != hi.owner) qtaim_ray_insert(s, p);
            return;
        }
    }
    qtaim_ray_check_bracket(s, lo, hi, fmax(lo.r, a - scout_width), fmin(hi.r, b + scout_width), 0);
}

/* The guide (1.12.0): an optional cheap approximation of the density (the multipole approximate density). The interval (lo, hi) holds one
 * change of owner. The bisection runs on the guide with the same midpoints that the exact bisection would use, down to
 * a width at which the guide is trusted; the exact density then checks the two ends of that interval with the fine
 * ascent, and only if they are lo's owner and hi's owner are they entered as probes, so that the exact bisection goes
 * on inside the interval as it would have gone on without a guide. A guide that is wrong near the surface fails the
 * check and costs those ascents and nothing else: no probe is entered and nothing of the ray changes. The widths are
 * tried from the finest, the first that holds is used; one step to the neighboring interval of the same width is
 * allowed when the check shows the surface just outside. */
#define QTAIM_GUIDE_WIDTH0 5e-4 /* bohr, scaled with the bracket width at the radius: the finest interval tried */
#define QTAIM_GUIDE_TRIES  3    /* widths tried: x1, x8, x64 */
static int qtaim_ray_guide_bracket(qtaim_ray_scan *s, qtaim_probe lo, qtaim_probe hi)
{
    const qtaim_basin_field *g = s->fd->guide;
    if (!g || s->unlisted || s->n > QTAIM_RAY_NLIST - 2) return 0;
    const double scale = 1.0 + lo.r * lo.r / 16.0;
    double ia[80], ib[80];
    int depth = 0;
    double a = lo.r, b = hi.r;
    double stop = QTAIM_GUIDE_WIDTH0 * scale;
    ia[0] = a; ib[0] = b;
    /* the guide's bisection, kept at every level */
    while (b - a > stop && depth < 78) {
        double mid = 0.5 * (a + b), x[3];
        for (int q = 0; q < 3; ++q) x[q] = s->fd->origin[q] + mid * s->dir[q];
        int unlisted = 0, captured = 0;
        int32_t owner = qtaim_basin_owner(g, x, QTAIM_BOUNDARY_TOL, s->scratch, NULL, &unlisted, &captured);
        if (!captured || unlisted) return 0;
        if (owner == lo.owner) a = mid;
        else if (owner == hi.owner) b = mid;
        else return 0;
        ++depth;
        ia[depth] = a; ib[depth] = b;
    }
    if (depth == 0) return 0;
    int tried = 0;
    for (int t = 0, d = depth; t < QTAIM_GUIDE_TRIES && d >= 1; ++t, d -= 3) {
        double c = ia[d], e = ib[d], w = e - c;
        if (8.0 * w > hi.r - lo.r) break; /* too little would be saved */
        qtaim_probe lp = c == lo.r ? lo : qtaim_ray_probe(s, c, QTAIM_BOUNDARY_TOL), rp = hi;
        int have_rp = 0;
        ++tried;
        if (lp.captured && lp.owner == hi.owner && c - w >= lo.r) { /* the surface lies left of this interval */
            rp = lp; have_rp = 1;
            e = c; c = c - w;
            lp = c == lo.r ? lo : qtaim_ray_probe(s, c, QTAIM_BOUNDARY_TOL);
        }
        if (!lp.captured || lp.owner != lo.owner) continue;
        if (!have_rp) {
            rp = e == hi.r ? hi : qtaim_ray_probe(s, e, QTAIM_BOUNDARY_TOL);
            if (rp.captured && rp.owner == lo.owner && e + w <= hi.r) { /* the surface lies right of it */
                lp = rp; c = e; e = e + w;
                rp = e == hi.r ? hi : qtaim_ray_probe(s, e, QTAIM_BOUNDARY_TOL);
            }
        }
        if (!rp.captured || rp.owner != hi.owner) continue;
        if (c > lo.r) qtaim_ray_insert(s, lp);
        if (e < hi.r) qtaim_ray_insert(s, rp);
        qtaim_basin_stats_add(QTAIM_STAT_GUIDE_TRIALS, 1);
        qtaim_basin_stats_add(QTAIM_STAT_GUIDE_HITS, 1);
        return 1;
    }
    if (tried) qtaim_basin_stats_add(QTAIM_STAT_GUIDE_TRIALS, 1);
    return 0;
}

/* Use the higher-order trace only to propose a bracket. Verify the endpoints
 * with the original fine ascent before changing the ray's probe list. */
static int qtaim_ray_dp_bracket(qtaim_ray_scan *s, qtaim_probe lo, qtaim_probe hi)
{
    if (s->n > QTAIM_RAY_NLIST - 2 || hi.r - lo.r < 8.0 * qtaim_ray_bracket_width(lo.r)) return 0;
    double a = lo.r, b = hi.r;
    for (int step = 0; step < 32 && b - a > qtaim_ray_bracket_width(a); ++step) {
        double mid = 0.5 * (a + b), x[3];
        for (int q = 0; q < 3; ++q) x[q] = s->fd->origin[q] + mid * s->dir[q];
        int32_t owner = qtaim_basin_owner_dp(s->fd, x, QTAIM_BOUNDARY_TOL, s->scratch);
        if (owner == lo.owner) a = mid;
        else if (owner == hi.owner) b = mid;
        else if (owner < 0) break;
        else {
            qtaim_probe third = qtaim_ray_probe(s, mid, QTAIM_BOUNDARY_TOL);
            if (third.captured && third.owner != lo.owner && third.owner != hi.owner) return qtaim_ray_insert(s, third);
            return 0;
        }
    }
    /* Avoid repeating expensive checks for an unhelpful proposal. */
    if (8.0 * (b - a) > hi.r - lo.r) return 0;
    return qtaim_ray_check_bracket(s, lo, hi, a, b, 1);
}

/* Every change of owner between neighbouring probes of the list is bisected, at QTAIM_BOUNDARY_TOL, down to the
 * width at which a crossing is placed (between two foreign owners only until a hidden sheet of our basin could hold
 * no more than QTAIM_RAY_SHEET). A coarse ascent close to a surface can end in the wrong basin, so both probes of a
 * change are first confirmed at QTAIM_BOUNDARY_TOL. A probe whose owner changes on confirmation makes both of its
 * intervals candidates again; the passes repeat until every change is bracketed by confirmed probes at its width. */
static void qtaim_ray_settle(qtaim_ray_scan *s, double theta, const qtaim_ray_hint hint[2])
{
    int32_t target = s->fd->target;
    int narrowed = 0, bisected = 0, trial_done = 0, guide_done = 0;
    while (!s->overflow) {
        int changed = 0;
        for (int i = 0; i + 1 < s->n; ++i) {
            if (s->p[i].owner == s->p[i + 1].owner) continue;
            for (int k = i; k <= i + 1; ++k) {
                if (s->p[k].fine) continue;
                s->p[k] = qtaim_ray_probe(s, s->p[k].r, QTAIM_BOUNDARY_TOL);
                changed = 1;
            }
        }
        if (changed) continue;
        /* The first midpoint remains an independent check of the change. */
        if (hint && bisected && !narrowed) {
            qtaim_ray_narrow(s, theta, hint);
            narrowed = 1;
        }
        for (int i = 0; i + 1 < s->n && !s->overflow; ++i) {
            qtaim_probe lo = s->p[i], hi = s->p[i + 1];
            if (lo.owner == hi.owner) continue;
            double w = hi.r - lo.r, mid = 0.5 * (lo.r + hi.r);
            if (w <= qtaim_ray_bracket_width(lo.r)) continue;
            if (lo.owner != target && hi.owner != target &&
                qtaim_ray_density_max(s, lo.r, mid, hi.r) * w <= QTAIM_RAY_SHEET) {
                continue;
            }
            if (bisected && !guide_done && s->fd->guide && !s->unlisted && (lo.owner == target || hi.owner == target)) {
                guide_done = 1;
                if (qtaim_ray_only_change(s) == i && qtaim_ray_guide_bracket(s, lo, hi)) {
                    changed = 1;
                    break;
                }
            }
            if (bisected && !trial_done && !s->unlisted && (lo.owner == target || hi.owner == target)) {
                trial_done = 1;
                if (qtaim_ray_only_change(s) == i && qtaim_ray_dp_bracket(s, lo, hi)) {
                    changed = 1;
                    break;
                }
            }
            if (!qtaim_ray_insert(s, qtaim_ray_probe(s, mid, QTAIM_BOUNDARY_TOL))) break;
            changed = 1;
            bisected = 1;
            ++i; /* the new probe's own intervals wait for the next pass */
        }
        if (!changed) break;
    }
}

/* a, m, b share one owner and m has the smallest g: closes in on the minimum until the owner changes. Every probe
 * joins the list; an apparent change is confirmed at QTAIM_BOUNDARY_TOL before the search stops on it. */
static void qtaim_ray_dip(qtaim_ray_scan *s, qtaim_probe a, qtaim_probe m, qtaim_probe b)
{
    for (int it = 0; it < 40 && !s->overflow; ++it) {
        double fall = a.g - m.g > b.g - m.g ? a.g - m.g : b.g - m.g;
        if (m.g > 2.0 * fall) return; /* it stays away from zero */
        if (qtaim_ray_density_max(s, a.r, m.r, b.r) * (b.r - a.r) <= QTAIM_RAY_SHEET) return;
        int right = b.r - m.r > m.r - a.r;
        double r = right ? m.r + 0.381966011250105 * (b.r - m.r) : m.r - 0.381966011250105 * (m.r - a.r);
        qtaim_probe x = qtaim_ray_probe(s, r, b.r - a.r > 0.02 ? QTAIM_PROBE_TOL : QTAIM_BOUNDARY_TOL);
        if (x.owner != m.owner && !x.fine) x = qtaim_ray_probe(s, r, QTAIM_BOUNDARY_TOL);
        if (!qtaim_ray_insert(s, x)) return;
        if (x.owner != m.owner) return; /* the change is settled with the others */
        if (x.g < m.g) {
            if (right) a = m; else b = m;
            m = x;
        } else {
            if (right) b = x; else a = x;
        }
    }
}

/* A ray nearly tangent to a gradient-flow surface can enter and leave a
 * different basin between two probes. Look for a turning gradient in the
 * meridian through a competing attractor, including when an azimuthal
 * gradient masks its reversal in three dimensions. The sign test supplies
 * candidate radii; ascent determines each owner. */
static double qtaim_ray_transverse_gradient(const qtaim_ray_scan *s, double r, double transverse[3])
{
    double x[3], grad[3], log_rho;
    for (int k = 0; k < 3; ++k) x[k] = s->fd->origin[k] + r * s->dir[k];
    s->fd->log_density(s->fd->user, x, s->scratch, &log_rho, grad);
    double along = grad[0]*s->dir[0] + grad[1]*s->dir[1] + grad[2]*s->dir[2];
    double norm2 = 0.0, transverse2 = 0.0;
    for (int k = 0; k < 3; ++k) {
        transverse[k] = grad[k] - along * s->dir[k];
        norm2 += grad[k] * grad[k];
        transverse2 += transverse[k] * transverse[k];
    }
    if (transverse2 <= 64.0 * DBL_EPSILON * DBL_EPSILON * norm2) {
        memset(transverse, 0, 3 * sizeof(double));
    }
    return exp(log_rho) * r * r;
}

static double qtaim_transverse_projection(const double a[3], const double b[3])
{
    return a[0]*b[0] + a[1]*b[1] + a[2]*b[2];
}

/* Transverse direction toward the nearest competing attractor off the ray. */
static void qtaim_ray_meridian(const qtaim_ray_scan *s, double axis[3])
{
    double nearest2 = DBL_MAX;
    memset(axis, 0, 3 * sizeof(double));
    for (int32_t j = 0; j < s->fd->n_attr; ++j) {
        if (j == s->fd->target) continue;
        double v[3];
        for (int k = 0; k < 3; ++k) v[k] = s->fd->attr_xyz[3*j+k] - s->fd->origin[k];
        double distance2 = qtaim_transverse_projection(v, v);
        if (distance2 >= nearest2) continue;
        double along = qtaim_transverse_projection(v, s->dir);
        for (int k = 0; k < 3; ++k) v[k] -= along * s->dir[k];
        double length2 = qtaim_transverse_projection(v, v);
        if (length2 <= 64.0 * DBL_EPSILON * DBL_EPSILON * distance2) continue;
        nearest2 = distance2;
        double length = sqrt(length2);
        for (int k = 0; k < 3; ++k) axis[k] = v[k] / length;
    }
}

static void qtaim_ray_turn_probe(qtaim_ray_scan *s, double a, double b, const double ga[3],
                                 const double gb[3], const double meridian[3])
{
    if (s->overflow) return;
    const double *axis = meridian;
    double va = qtaim_transverse_projection(ga, axis), vb = qtaim_transverse_projection(gb, axis);
    if (va * vb >= 0.0) {
        axis = ga;
        va = qtaim_transverse_projection(ga, ga);
        if (qtaim_transverse_projection(gb, ga) >= 0.0) return;
    }
    while (b - a > qtaim_ray_bracket_width(a)) {
        double m = 0.5 * (a + b), gm[3];
        qtaim_ray_transverse_gradient(s, m, gm);
        if (va * qtaim_transverse_projection(axis, gm) > 0.0) a = m;
        else b = m;
    }
    qtaim_ray_insert(s, qtaim_ray_probe(s, 0.5 * (a + b), QTAIM_BOUNDARY_TOL));
}

static void qtaim_ray_turns(qtaim_ray_scan *s, const qtaim_probe *scan, int n)
{
    if (s->fd->n_attr < 2) return;
    double ga[3], gm[3], gb[3], meridian[3];
    qtaim_ray_meridian(s, meridian);
    double fa = qtaim_ray_transverse_gradient(s, scan[0].r, ga);
    for (int i = 1; i < n && !s->overflow; ++i) {
        double a = scan[i-1].r, b = scan[i].r, m = 0.5 * (a + b);
        double fm = qtaim_ray_transverse_gradient(s, m, gm);
        double fb = qtaim_ray_transverse_gradient(s, b, gb);
        if (fmax(fa, fmax(fm, fb)) * (b - a) > QTAIM_RAY_SHEET) {
            /* Two reversals within one coarse interval can give its ends the
             * same transverse direction. Test each half of the interval. */
            qtaim_ray_turn_probe(s, a, m, ga, gm, meridian);
            qtaim_ray_turn_probe(s, m, b, gm, gb, meridian);
        }
        fa = fb;
        memcpy(ga, gb, sizeof(ga));
    }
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
            double du = c[q] - fd->origin[q], v = du - r * dir[q];
            far2 += du * du;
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
 * number of segments, or -1 when the probe list cannot be allocated (the ray is then not traced at all). */
static int qtaim_ray_segments(const qtaim_basin_field *fd, const double dir[3], int32_t to_infinity, double *scratch,
                              double theta, const qtaim_ray_hint hint[2], double *seg, qtaim_crossing *cross,
                              int *n_cross, int *overflow, int *unresolved)
{
    seg[0] = 0.0;
    seg[1] = -1.0;
    *overflow = 0;
    *unresolved = 0;
    *n_cross = 0;
    double reach = qtaim_basin_reach(fd);
    if (fd->n_attr <= 1 && reach == 0.0) return 1; /* one centre: all of space */
    qtaim_ray_scan *s = (qtaim_ray_scan *)malloc(sizeof(qtaim_ray_scan));
    if (!s) return -1;
    s->fd = fd; s->dir = dir; s->scratch = scratch; s->overflow = 0; s->unlisted = 0;
    double cap = fd->attr_cap[fd->target];
    double u = qtaim_unit(fd), u_small = u < 1.0 ? u : 1.0;
    double r_far = 100.0 * reach > QTAIM_RAY_FAR / u_small ? 100.0 * reach
                                                          : QTAIM_RAY_FAR / u_small; /* "far" is a windows.h macro */
    double beyond = 4.0 / u_small, thin = u_small * u_small * u_small;
    s->p[0].r = (0.5 * cap < 0.04) ? (0.5 * cap) : 0.04;
    s->p[0].owner = fd->target;
    s->p[0].g = 1e30;
    s->p[0].fine = 1;
    s->p[0].captured = 0;
    s->n = 1;
    int ended = 0;
    double r = 0.12;
    while (!ended && s->n < QTAIM_RAY_NPROBE) {
        if (r >= r_far) {
            r = r_far;
            ended = 1;
        }
        s->p[s->n++] = qtaim_ray_probe(s, r, QTAIM_PROBE_TOL);
        /* without the field energy only the density matters: past every centre, where it only falls, an empty
         * tail ends the ray */
        if (!to_infinity && r > beyond && r > reach + beyond) {
            double f = qtaim_ray_density(s, r);
            if (f < QTAIM_RAY_EMPTY * thin * r * r && f < QTAIM_RAY_EMPTY_R2 * u_small) ended = 1;
        }
        r += qtaim_ray_step(fd, dir, r);
    }
    int n_scan = s->n;
    double r_last = s->p[n_scan - 1].r;
    /* the scan as it was probed: dips are looked for in it while probes join the list */
    qtaim_probe *scan = (qtaim_probe *)malloc((size_t)n_scan * sizeof(qtaim_probe));
    if (!scan) {
        free(s);
        return -1;
    }
    memcpy(scan, s->p, (size_t)n_scan * sizeof(qtaim_probe));
    qtaim_ray_turns(s, scan, n_scan);
    for (int i = 1; i + 1 < n_scan && !s->overflow; ++i) {
        const qtaim_probe *a = &scan[i - 1], *m = &scan[i], *b = &scan[i + 1];
        if (a->owner == m->owner && b->owner == m->owner && m->g < QTAIM_RAY_DIP && m->g <= a->g && m->g < b->g) {
            qtaim_ray_dip(s, *a, *m, *b);
        }
    }
    free(scan);
    qtaim_ray_settle(s, theta, hint);
    int nc = 0, ov = s->overflow;
    for (int i = 0; i + 1 < s->n; ++i) {
        const qtaim_probe *a = &s->p[i], *b = &s->p[i + 1];
        if ((a->owner == fd->target) == (b->owner == fd->target)) continue;
        if (nc < QTAIM_RAY_NCROSS) {
            cross[nc].r = 0.5 * (a->r + b->r);
            cross[nc].neighbor = a->owner == fd->target ? b->owner : a->owner;
            ++nc;
        } else {
            ov = 1;
        }
    }
    *unresolved = s->unlisted || !ended;
    free(s);
    *n_cross = nc;
    int n = 0;
    for (int k = 0; k < nc; k += 2) {
        seg[2 * n] = k ? cross[k - 1].r : 0.0;
        seg[2 * n + 1] = cross[k].r;
        ++n;
    }
    /* an even number of crossings leaves the ray inside beyond the last one */
    if (nc % 2 == 0) {
        if (n < QTAIM_RAY_NSEG) {
            seg[2 * n] = nc ? cross[nc - 1].r : 0.0;
            seg[2 * n + 1] = (to_infinity && ended) ? -1.0 : r_last;
            ++n;
        } else {
            ov = 1;
        }
    }
    *overflow = ov;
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
    int             nomem; /* the ray could not be traced: an allocation failed */
    uint64_t        sig; /* which interatomic surfaces the ray meets, and in what order */
    qtaim_crossing  single_crossing; /* radius zero when there is no usable crossing */
} qtaim_ray_out;

/* integrate 0: only the signature, for rays that serve to place a change of surfaces */
static void qtaim_ray_eval(const qtaim_basin_field *fd, const qtaim_ray_tol *tol, const double dir[3], int integrate,
                           double *scratch, double theta, const qtaim_ray_hint hint[2], qtaim_ray_out *out)
{
    double seg[2 * QTAIM_RAY_NSEG + 2];
    qtaim_crossing cross[2 * QTAIM_RAY_NSEG];
    int n_cross = 0, overflow = 0, unresolved = 0;
    int ns = qtaim_ray_segments(fd, dir, fd->compute_iqa, scratch, theta, hint, seg, cross, &n_cross, &overflow,
                                 &unresolved);
    memset(out, 0, sizeof(*out));
    if (ns < 0) { /* no ray at all: the caller returns QTAIM_ERR_NOMEM */
        out->nomem = 1;
        out->unresolved = 1;
        return;
    }
    out->unresolved = unresolved || overflow;
    if (!out->unresolved && n_cross == 1) out->single_crossing = cross[0];
    for (int k = 0; integrate && k < ns; ++k) {
        qtaim_ray_radial(fd, tol, dir, seg[2 * k], seg[2 * k + 1], scratch, &out->a);
    }
    out->a.n_unconverged += overflow;
    /* crossings of negligible density do not shape the integrand */
    uint64_t sig = 1;
    double feature = QTAIM_RAY_FEATURE * (qtaim_unit(fd) < 1.0 ? qtaim_unit(fd) : 1.0);
    for (int k = 0; k < n_cross; ++k) {
        double r = cross[k].r;
        double pt[3] = {fd->origin[0] + r * dir[0], fd->origin[1] + r * dir[1], fd->origin[2] + r * dir[2]};
        if (fd->density(fd->user, pt, scratch) * r * r < feature) continue;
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
    qtaim_ray_eval(fd, &tol, dir, 1, scratch, 0.0, NULL, &o);
    *out = o.a;
    free(scratch);
    return o.nomem ? QTAIM_ERR_NOMEM : QTAIM_OK;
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
#define QTAIM_BREAK_TOL    1e-6 /* placement of a change of surfaces, radians */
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
    qtaim_ray_hint  hint[2]; /* private to this meridian, in evaluation order */
    qtaim_ray_accum val;
    double          err_N, err_L, err_E; /* of the rule along the meridian */
    int64_t         n_rays;
    int64_t         n_unresolved; /* rays, placing rays included, whose segments cannot be vouched for */
    int32_t         nomem;        /* some ray of the meridian could not be traced */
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
    qtaim_ray_eval(c->fd, &c->ray_tol, d, integrate, scratch, theta, ln->hint, out);
    ln->hint[1] = ln->hint[0];
    ln->hint[0] = (qtaim_ray_hint){theta, out->single_crossing};
    ln->n_rays += 1;
    ln->n_unresolved += out->unresolved;
    ln->nomem |= out->nomem;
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
        int met = eN <= c->line_N && !over_L && (!c->fd->compute_iqa || eE <= c->line_E);
        if (met || w < 0 || np >= QTAIM_LINE_NPANEL) break;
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
#ifdef _OPENMP
    qtaim_int       n_lines;
    qtaim_int       next_line;
    int             use_work_queue;
#endif
} qtaim_line_job;

static void qtaim_line_worker(qtaim_int begin, qtaim_int end, int32_t tid, void *arg)
{
    (void)tid;
    qtaim_line_job *lj = (qtaim_line_job *)arg;
    double *scratch = (double *)malloc((size_t)lj->c->fd->n_scratch * sizeof(double));
    qtaim_tpanel *pan = (qtaim_tpanel *)malloc(QTAIM_LINE_NPANEL * sizeof(qtaim_tpanel));
    if (scratch && pan) {
#ifdef _OPENMP
        if (lj->use_work_queue) end = lj->n_lines;
#endif
        for (qtaim_int i = begin; ; ++i) {
#ifdef _OPENMP
            /* Meridians refine independently and can have very different costs. */
            if (lj->use_work_queue) {
/* a named critical section, not atomic capture: the OpenMP 2.0 of MSVC has no atomic capture */
#pragma omp critical(qtaim_line_queue)
                { i = lj->next_line; ++lj->next_line; }
            }
#endif
            if (i >= end) break;
            qtaim_line_integrate(lj->c, &lj->lines[i], scratch, pan);
            lj->lines[i].status = lj->lines[i].nomem ? QTAIM_ERR_NOMEM : QTAIM_OK;
        }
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
    qtaim_line_job lj = {.c = c, .lines = lines};
    qtaim_int ranges = nl;
#ifdef _OPENMP
    lj.n_lines = nl;
    lj.use_work_queue = qtaim_ctx_backend(ctx) == QTAIM_EXEC_OPENMP;
    if (lj.use_work_queue && ranges > qtaim_ctx_num_threads(ctx)) {
        ranges = qtaim_ctx_num_threads(ctx);
    }
#endif
    qtaim_parallel_for(ctx, ranges, qtaim_line_worker, &lj);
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
