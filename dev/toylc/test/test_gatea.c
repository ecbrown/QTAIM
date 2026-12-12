/*
 * test_gatea.c -- the gate A dial against its exact reference, and the three demonstrations carried out with the
 * tests' own quadratures: (i) difference of two full integrations, with the surface found from the toy's own bond
 * critical point; (ii) fixed-region integral of dJ0 plus the surface-shift integral; (iii) the coupling scaled by
 * powers of ten. This shows that the toy and the reference can carry gate A; it is not a test of any integrator.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "check.h"
#include "quad.h"
#include "toylc.h"
#include "toylc_ref_gatea.h"
#include <float.h>

static const char *const obs_name[3] = {"N", "M (int J0 u)", "Q (int J0 s^2)"};

static void to_case(const toylc_params *p, refga_case *c)
{
    c->family = p->rad[0][0].kind == TOYLC_GAUSS ? REFGA_GAUSS : REFGA_SLATER;
    c->expo = p->rad[0][0].expo;
    memcpy(c->XA, p->X[0], sizeof c->XA);
    memcpy(c->XB, p->X[1], sizeof c->XB);
    c->wA = p->w_re[0] * p->rad[0][0].coef;
    c->wB = p->w_re[1] * p->rad[1][0].coef;
    c->epsA = p->hf_eps[0];
    c->epsB = p->hf_eps[1];
    c->c = p->c;
}

typedef struct { const toylc_state *s; int delta; } qctx;
static void fun_obs(void *vc, const double r[3], double u, double s, double *v)
{
    const qctx *c = (const qctx *)vc;
    toylc_point pt;
    toylc_eval(c->s, r, 0, &pt);
    double J = c->delta ? pt.dJ0 : pt.J0;
    v[0] = J;
    v[1] = J * u;
    v[2] = J * s * s;
}

/* integrals over basin atom of a surface at surf (Gaussian: plane u = surf; Slater: eta = surf) */
static void basin(const toylc_state *st, const qframe *f, int family, int atom, double surf, int delta, int order,
                  double out[3])
{
    qctx c = {st, delta};
    if (family == REFGA_GAUSS) {
        double lo = atom ? surf : -8.0, hi = atom ? 8.0 : surf;
        quad_cyl(f, lo, hi, 9, 8.0, 6, 3, order, fun_obs, &c, 3, out);
    } else {
        double lo = atom ? surf : -1.0, hi = atom ? 1.0 : surf;
        quad_spheroidal(f, lo, hi, 2, 28.0, 9, 3, order, fun_obs, &c, 3, out);
    }
}

/* the surface parameter from the toy's own bond critical point; also checks the critical set */
static double toy_surface(const toylc_state *s, const qframe *f, int family, double umax[2], int verbose)
{
    toylc_cp cp[32];
    int n = toylc_find_cps(s, 0, NULL, cp, 32), counts[4];
    int ph = toylc_poincare_hopf(cp, n, counts);
    double surf = NAN;
    int nb = 0;
    for (int k = 0; k < n; ++k) {
        double u = 0.0, rA = 0.0, rB = 0.0;
        for (int i = 0; i < 3; ++i) {
            u += (cp[k].x[i] - f->mid[i]) * f->e[i];
            rA += pow(cp[k].x[i] - s->X[0][i], 2);
            rB += pow(cp[k].x[i] - s->X[1][i], 2);
        }
        if (cp[k].signature == -1) {
            surf = family == REFGA_GAUSS ? u : (sqrt(rA) - sqrt(rB)) / f->R;
            ++nb;
        }
        if (cp[k].signature == -3 && umax) umax[u > 0] = u;
    }
    if (verbose) {
        printf("  toy critical set: n %d b %d r %d c %d, Poincare-Hopf %d\n", counts[0], counts[1], counts[2], counts[3], ph);
        check_true("two maxima, one bond point, Poincare-Hopf sum 1", n == 3 && counts[0] == 2 && nb == 1 && ph == 1);
    }
    return surf;
}

static void zero_flux(const toylc_state *s, const qframe *f, const refga_case *rc, const refga_values *v)
{
    double worst = 0.0, level = 0.0;
    for (int i = 0; i < 5; ++i)
        for (int k = 0; k < 4; ++k) {
            double r[3], n[3], phi = 0.7 + 1.9 * k;
            if (rc->family == REFGA_GAUSS) {
                static const double ss[5] = {0.15, 0.6, 1.1, 1.9, 3.2};
                qframe_point(f, v->u_s, ss[i], phi, r);
                memcpy(n, f->e, sizeof n);
            } else {
                static const double xx[5] = {1.02, 1.3, 2.0, 3.5, 7.0};
                double d = 0.5 * f->R, eta = v->u_s / d, xi = xx[i];
                qframe_point(f, d * xi * eta, d * sqrt((xi * xi - 1.0) * (1.0 - eta * eta)), phi, r);
                double rA = 0.0, rB = 0.0;
                for (int m = 0; m < 3; ++m) {
                    rA += pow(r[m] - rc->XA[m], 2);
                    rB += pow(r[m] - rc->XB[m], 2);
                }
                double nn = 0.0;
                for (int m = 0; m < 3; ++m) {
                    n[m] = (r[m] - rc->XA[m]) / sqrt(rA) - (r[m] - rc->XB[m]) / sqrt(rB);
                    nn += n[m] * n[m];
                }
                for (int m = 0; m < 3; ++m) n[m] /= sqrt(nn);
            }
            toylc_point pt;
            toylc_eval(s, r, 1, &pt);
            double gn = n[0] * pt.g[0] + n[1] * pt.g[1] + n[2] * pt.g[2];
            double g = sqrt(pt.g[0] * pt.g[0] + pt.g[1] * pt.g[1] + pt.g[2] * pt.g[2]);
            worst = fmax(worst, fabs(gn) / g);
            level = fmax(level, fabs(refga_level(rc, r)));
        }
    check_le("zero flux of grad J0 on the reference surface, |n . g| / |g|", worst, 2e-13);
    check_le("the sample points lie on the reference surface", level, 1e-13);
}

/* the surface-shift integral over the unperturbed surface: int J0(0) (w) dn dA for w = 1, u, s^2 */
static void surface_term(const toylc_state *s0, const toylc_state *s, const qframe *f, const refga_case *rc,
                         double surf0, int from_toy, double out[3], double *transport, double *spread, double *dn_toy)
{
    qrule g;
    qrule_make(&g, 24);
    qsum acc[3] = {{0, 0}};
    double d = 0.5 * f->R, worst = 0.0, lo = 1e300, hi = -1e300;
    int gaussian = rc->family == REFGA_GAUSS, panels = 9;
    for (int ip = 0; ip < panels; ++ip)
        for (int i = 0; i < g.n; ++i) {
            double a, b, w, r[3], u, sd, measure;
            if (gaussian) { /* the plane, in s */
                a = 8.0 * ip / panels;
                b = 8.0 * (ip + 1.0) / panels;
                sd = 0.5 * (a + b) + 0.5 * (b - a) * g.x[i];
                w = 0.5 * (b - a) * g.w[i];
                u = surf0;
                measure = 2.0 * QPI * sd;
            } else { /* the hyperboloid, in xi */
                a = 28.0 * ((double)ip / panels) * ((double)ip / panels);
                b = 28.0 * ((ip + 1.0) / panels) * ((ip + 1.0) / panels);
                double xi = 1.0 + 0.5 * (a + b) + 0.5 * (b - a) * g.x[i];
                w = 0.5 * (b - a) * g.w[i];
                u = d * xi * surf0;
                sd = d * sqrt((xi * xi - 1.0) * (1.0 - surf0 * surf0));
                /* dA = d^2 sqrt((xi^2 - eta^2)(1 - eta^2)) dxi dphi */
                measure = 2.0 * QPI * d * d * sqrt((xi * xi - surf0 * surf0) * (1.0 - surf0 * surf0));
            }
            qframe_point(f, u, sd, 0.9, r);
            toylc_point p0, p1;
            toylc_eval(s0, r, 2, &p0);
            toylc_eval(s, r, 1, &p1);
            double dn = refga_normal_shift(rc, r);
            if (gaussian) { /* on a plane the linearised zero flux condition is local: H_nn dn = -d_n dJ0 */
                double Hnn = 0.0, gn = 0.0;
                for (int m = 0; m < 3; ++m) {
                    gn += f->e[m] * p1.dg[m];
                    for (int n = 0; n < 3; ++n) Hnn += f->e[m] * toylc_h(p0.H, m, n) * f->e[n];
                }
                double mine = -gn / Hnn;
                lo = fmin(lo, mine);
                hi = fmax(hi, mine);
                if (from_toy) dn = mine;
            } else { /* curved surface: H_nn dn - grad J0 . grad_s dn + d_n dJ0 = 0 */
                double rA = 0.0, rB = 0.0;
                for (int m = 0; m < 3; ++m) {
                    rA += pow(r[m] - rc->XA[m], 2);
                    rB += pow(r[m] - rc->XB[m], 2);
                }
                rA = sqrt(rA);
                rB = sqrt(rB);
                double xi = (rA + rB) / f->R;
                if (xi > 1.01 && xi < 5.0) {
                    double h = 1e-5, rp[3], rm[3], t[3], tn = 0.0, n[3], nn = 0.0;
                    qframe_point(f, d * (xi + h) * surf0, d * sqrt(((xi + h) * (xi + h) - 1.0) * (1.0 - surf0 * surf0)), 0.9, rp);
                    qframe_point(f, d * (xi - h) * surf0, d * sqrt(((xi - h) * (xi - h) - 1.0) * (1.0 - surf0 * surf0)), 0.9, rm);
                    for (int m = 0; m < 3; ++m) {
                        t[m] = rp[m] - rm[m];
                        tn += t[m] * t[m];
                        n[m] = (r[m] - rc->XA[m]) / rA - (r[m] - rc->XB[m]) / rB;
                        nn += n[m] * n[m];
                    }
                    tn = sqrt(tn);
                    double slope = (refga_normal_shift(rc, rp) - refga_normal_shift(rc, rm)) / tn; /* d dn / d arc */
                    double Hnn = 0.0, gt = 0.0, gn = 0.0;
                    for (int m = 0; m < 3; ++m) {
                        t[m] /= tn;
                        n[m] /= sqrt(nn);
                    }
                    for (int m = 0; m < 3; ++m) {
                        gn += n[m] * p1.dg[m];
                        gt += t[m] * p0.g[m];
                        for (int k = 0; k < 3; ++k) Hnn += n[m] * toylc_h(p0.H, m, k) * n[k];
                    }
                    double res = Hnn * dn - gt * slope + gn;
                    worst = fmax(worst, fabs(res) / (fabs(gn) + fabs(Hnn * dn)));
                }
            }
            double v = p0.J0 * dn * measure * w;
            qadd(&acc[0], v);
            qadd(&acc[1], v * u);
            qadd(&acc[2], v * sd * sd);
        }
    for (int k = 0; k < 3; ++k) out[k] = qval(&acc[k]);
    *transport = worst;
    *spread = gaussian ? (hi - lo) / fabs(hi) : 0.0;
    *dn_toy = 0.5 * (hi + lo);
}

static void demonstrate(const char *name)
{
    toylc_params p, p0;
    toylc_preset(name, &p);
    p0 = p;
    p0.hf_eps[0] = p0.hf_eps[1] = 0.0;
    toylc_state s, s0;
    printf("\n== %s\n", name);
    check_true("closed-form normalisation", toylc_build(&p, &s) == TOYLC_OK && toylc_build(&p0, &s0) == TOYLC_OK);
    refga_case rc;
    to_case(&p, &rc);
    refga_values v, v0;
    refga_change d;
    refga_case rc0 = rc;
    rc0.epsA = rc0.epsB = 0.0;
    check_true("reference accepts the case", !refga_at(&rc, &v) && !refga_at(&rc0, &v0) && !refga_change_of(&rc, &d));
    qframe f;
    qframe_make(&f, p.X[0], p.X[1]);
    printf("  dial eps_A = %.15e, eps_B = %.15e\n", p.hf_eps[0], p.hf_eps[1]);
    printf("  surface on the axis: u_s = %.15e (shift %.15e)\n", v.u_s, d.du_s);
    for (int k = 0; k < 3; ++k)
        printf("  %-15s A %.16f  change %+.15e = fixed %+.15e + shift %+.15e\n", obs_name[k], v.obs[k][0], d.d[k][0],
               d.fixed[k][0], d.shift[k][0]);
    printf("  closure N_A + N_B - 1 = %.2e; d N_A + d N_B = %.2e\n", v.obs[0][0] + v.obs[0][1] - 1.0, d.d[0][0] + d.d[0][1]);
    check_le("reference closure |N_A + N_B - 1|", fabs(v.obs[0][0] + v.obs[0][1] - 1.0), 5e-15);
    check_le("reference change closure |dN_A + dN_B| / |dN_A|", fabs(d.d[0][0] + d.d[0][1]) / fabs(d.d[0][0]), 1e-13);

    double umax[2] = {NAN, NAN};
    double surf = toy_surface(&s, &f, rc.family, umax, 1);
    double ref_surf = rc.family == REFGA_GAUSS ? v.u_s : v.u_s / (0.5 * f.R);
    check_le("bond point of the toy vs reference surface", fabs(surf - ref_surf), 2e-14);
    check_le("maxima of the toy vs reference", fabs(umax[0] - v.u_max[0]) + fabs(umax[1] - v.u_max[1]), 1e-13);
    zero_flux(&s, &f, &rc, &v);

    /* populations and moments of both atoms by quadrature of the toy */
    double err = 0.0, est = 0.0;
    for (int atom = 0; atom < 2; ++atom) {
        double q[3], qc[3];
        basin(&s, &f, rc.family, atom, ref_surf, 0, 24, q);
        basin(&s, &f, rc.family, atom, ref_surf, 0, 20, qc);
        for (int k = 0; k < 3; ++k) {
            err = fmax(err, fabs(q[k] - v.obs[k][atom]));
            est = fmax(est, fabs(q[k] - qc[k]));
        }
    }
    printf("  basin integrals: largest difference toy quadrature - reference %.2e (two quadrature orders differ by %.2e)\n", err, est);
    check_le("N, M, Q of both atoms: toy quadrature vs reference", err, 3e-14);

    /* (i) difference of two full integrations, each with the surface from the toy's own bond point */
    printf("  (i) difference of two full integrations\n");
    double surf0 = toy_surface(&s0, &f, rc.family, NULL, 0);
    for (int atom = 0; atom < 2; ++atom) {
        double q[3], q0[3], qc[3], q0c[3];
        basin(&s, &f, rc.family, atom, surf, 0, 24, q);
        basin(&s0, &f, rc.family, atom, surf0, 0, 24, q0);
        basin(&s, &f, rc.family, atom, surf, 0, 20, qc);
        basin(&s0, &f, rc.family, atom, surf0, 0, 20, q0c);
        for (int k = 0; k < 3; ++k) {
            double dq = q[k] - q0[k], dqc = qc[k] - q0c[k];
            char what[96];
            snprintf(what, sizeof what, "atom %c %s: relative error of the change", atom ? 'B' : 'A', obs_name[k]);
            check_le(what, fabs(dq - d.d[k][atom]) / fabs(d.d[k][atom]), 1e-6);
            printf("       change %+.12e, two orders differ by %.1e of it\n", dq, fabs(dq - dqc) / fabs(d.d[k][atom]));
        }
    }
    /* (ii) fixed region plus surface shift */
    printf("  (ii) integral of dJ0 over the unperturbed basin plus the surface-shift integral\n");
    double ref_surf0 = rc.family == REFGA_GAUSS ? v0.u_s : v0.u_s / (0.5 * f.R);
    double st[3], transport, spread, dn_toy;
    surface_term(&s0, &s, &f, &rc, ref_surf0, 1, st, &transport, &spread, &dn_toy);
    if (rc.family == REFGA_GAUSS) {
        check_le("surface displacement from the toy's -d_n dJ0 / H_nn is uniform (relative spread)", spread, 1e-6);
        check_le("and equals the reference's first-order displacement (relative)", fabs(dn_toy / d.lin_du_s - 1.0), 1e-6);
    } else {
        check_le("reference displacement satisfies H_nn dn - g . grad_s dn + d_n dJ0 = 0 with toy derivatives", transport, 1e-6);
    }
    for (int atom = 0; atom < 2; ++atom) {
        double fx[3];
        basin(&s, &f, rc.family, atom, ref_surf0, 1, 24, fx);
        for (int k = 0; k < 3; ++k) {
            double shift = atom ? -st[k] : st[k], total = fx[k] + shift;
            char what[96];
            snprintf(what, sizeof what, "atom %c %s: fixed + shift vs exact change (relative)", atom ? 'B' : 'A', obs_name[k]);
            check_le(what, fabs(total - d.d[k][atom]) / fabs(d.d[k][atom]), 1e-6);
            printf("       fixed %+.12e (rel. err %.1e), shift %+.12e (minus the first-order shift: %.1e of the change)\n",
                   fx[k], fabs(fx[k] - d.fixed[k][atom]) / fabs(d.fixed[k][atom]), shift,
                   fabs(shift - d.lin_shift[k][atom]) / fabs(d.d[k][atom]));
        }
    }
    /* (iii) the coupling scaled by powers of ten: N, M and Q of both atoms */
    printf("  (iii) coupling scaled by 10^k, changes of N, M, Q of both atoms from full integrations (shown: N_A)\n");
    printf("       %-8s %-24s %-24s %-10s %-14s %s\n", "factor", "toy quadrature", "reference", "worst of 6",
           "worst slope-1", "N_A d/factor/linear - 1");
    double prev[2][3] = {{0}}, worst = 0.0, worst_slope = 0.0;
    double q00[2][3];
    for (int atom = 0; atom < 2; ++atom) basin(&s0, &f, rc.family, atom, surf0, 0, 24, q00[atom]);
    for (int k = 0; k <= 5; ++k) {
        double fac = pow(10.0, k);
        toylc_params pk = p;
        pk.hf_eps[0] *= fac;
        pk.hf_eps[1] *= fac;
        toylc_state sk;
        toylc_build(&pk, &sk);
        refga_case rk = rc;
        rk.epsA = pk.hf_eps[0];
        rk.epsB = pk.hf_eps[1];
        refga_change dk;
        refga_change_of(&rk, &dk);
        double surfk = toy_surface(&sk, &f, rc.family, NULL, 0), rel = 0.0, bend = 0.0, shown = 0.0;
        for (int atom = 0; atom < 2; ++atom) {
            double q[3];
            basin(&sk, &f, rc.family, atom, surfk, 0, 24, q);
            for (int m = 0; m < 3; ++m) {
                double dq = q[m] - q00[atom][m];
                rel = fmax(rel, fabs(dq - dk.d[m][atom]) / fabs(dk.d[m][atom]));
                if (k) bend = fmax(bend, fabs(log10(fabs(dq / prev[atom][m])) - 1.0));
                if (atom == 0 && m == 0) shown = dq;
                prev[atom][m] = dq;
            }
        }
        printf("       1e%-6d %+.16e  %+.16e  %.1e    %.3e      %+.3e\n", k, shown, dk.d[0][0], rel, k ? bend : 0.0,
               dk.d[0][0] / fac / d.lin[0][0] - 1.0);
        worst = fmax(worst, rel);
        if (k) worst_slope = fmax(worst_slope, bend / (fac * fabs(p.hf_eps[0])));
    }
    printf("  (iii) worst relative error %.1e; |slope - 1| up to %.2f factor |eps|\n", worst, worst_slope);
    check_le("every factor, N, M, Q of both atoms: relative error of the change", worst, 1e-6);
    check_le("slope - 1 is second order: |slope - 1| / (factor |eps|), all six", worst_slope, 10.0);
}

/*
 * The references at the edges of their families, against closed forms of their own: maxima next to the bifurcation
 * (series of atanh(x)/x - 1 = t), refusals there, Slaters at large zeta R (one-centre values), the tests' quadrature.
 */
static void reference_limits(void)
{
    printf("\n== the reference at its limits, and the tests' quadrature rule\n");
    double worst = 0.0;
    for (int n = 2; n <= 48; n += n < 8 ? 3 : 8) {
        qrule g;
        qrule_make(&g, n);
        for (int m = 0; m < 2 * n; ++m) {
            qsum s = {0, 0};
            for (int i = 0; i < n; ++i) qadd(&s, g.w[i] * pow(g.x[i], m));
            worst = fmax(worst, fabs(qval(&s) - (m % 2 ? 0.0 : 2.0 / (m + 1))));
        }
    }
    check_le("the tests' Gauss-Legendre rules integrate x^m exactly, m < 2 n, n to 45", worst, 1e-14);

    refga_values v;
    double umax = 0.0;
    int refused = 1, accepted = 1;
    const double ts[4] = {2e-3, 1e-4, 1e-11, 1e-15};
    for (int k = 0; k < 4; ++k) {
        double d = sqrt(0.5 * (1.0 + ts[k]));
        refga_case c = {REFGA_GAUSS, 1.0, {0.0, 0.0, -d}, {0.0, 0.0, d}, 1.0, 1.0, 0.0, 0.0, TOYLC_C_LIGHT};
        int st = refga_at(&c, &v);
        if (k == 0) {
            long double t = 2.0L * (long double)d * d - 1.0L, y = 3.0L * t;
            for (int it = 0; it < 50; ++it) {
                long double f = -t, df = 0.0L, p = 1.0L;
                for (int j = 1; j <= 20; ++j) {
                    df += j * p / (2 * j + 1);
                    p *= y;
                    f += p / (2 * j + 1);
                }
                y -= f / df;
            }
            double u = d * (double)sqrtl(y);
            accepted = st == 0;
            if (accepted) umax = fmax(fabs(v.u_max[1] / u - 1.0), fabs(v.u_max[0] / -u - 1.0));
        } else {
            refused &= st != 0;
        }
    }
    check_true("accepted at 2 alpha d^2 - 1 = 2e-3", accepted);
    check_le("  with maxima right (relative, against the series)", umax, 1e-12);
    check_true("refused at 1e-4, 1e-11 and 1e-15", refused);
    /* unequal weights next to where the surface and a maximum merge: |ln(wA / wB)| below 4 alpha d u - 2 atanh(u / d) */
    double u = sqrt(0.5), bound = 4.0 * u - 2.0 * atanh(u);
    const double below[3] = {1e-2, 1e-12, -1e-6};
    int st[3];
    for (int k = 0; k < 3; ++k) {
        refga_case c = {REFGA_GAUSS, 1.0, {0.0, 0.0, -1.0}, {0.0, 0.0, 1.0}, exp(bound * (1.0 - below[k])), 1.0, 0.0, 0.0, TOYLC_C_LIGHT};
        st[k] = refga_at(&c, &v);
    }
    check_true("unequal weights: accepted 1 % inside the bound, refused 1e-12 inside and 1e-6 beyond", !st[0] && st[1] && st[2]);

    /* Gaussians far apart, 4 alpha d^2 = 900, 40000 and 5000: exp(4 alpha d^2) is outside the double range, and each
     * atom is its own function: N = (pi / 2 alpha)^(3/2) (1 + 3 alpha / 4 c^2) per unit weight squared */
    const double far_a[3] = {1.0, 1.0, 50.0}, far_d[3] = {15.0, 100.0, 5.0};
    double fnorm = 0.0, fmaxima = 0.0, fsurf = 0.0;
    int fok = 1;
    for (int k = 0; k < 3; ++k) {
        double al = far_a[k], d = far_d[k], wa = 1.0, wb = 0.8;
        refga_case c = {REFGA_GAUSS, al, {0.0, 0.0, -d}, {0.0, 0.0, d}, wa, wb, 0.0, 0.0, TOYLC_C_LIGHT};
        if (refga_at(&c, &v)) {
            fok = 0;
            continue;
        }
        double one = pow(QPI / (2.0 * al), 1.5) * (1.0 + 0.75 * al / (TOYLC_C_LIGHT * TOYLC_C_LIGHT));
        fnorm = fmax(fnorm, fabs(v.norm / (one * (wa * wa + wb * wb)) - 1.0));
        fnorm = fmax(fnorm, fabs(v.obs[REFGA_N][0] - wa * wa / (wa * wa + wb * wb)));
        fmaxima = fmax(fmaxima, fabs(v.u_max[0] / -d - 1.0) + fabs(v.u_max[1] / d - 1.0));
        double L = log(wa / wb);
        fsurf = fmax(fsurf, fabs(L + 2.0 * atanh(v.u_s / d) - 4.0 * al * d * v.u_s) / fabs(L));
    }
    check_true("Gaussians far apart are accepted", fok);
    check_le("  normalisation and population against one-centre values", fnorm, 1e-13);
    check_le("  maxima on the nuclei", fmaxima, 1e-15);
    check_le("  and the surface root", fsurf, 1e-13);

    /* Slaters far apart: the overlap is exponentially small and each atom is its own function */
    double norm = 0.0, split = 0.0, moments = 0.0;
    const double zr[3] = {150.0, 300.0, 599.0}, wA = 1.0, wB = 0.8;
    for (int k = 0; k < 3; ++k) {
        double R = zr[k];
        refga_case c = {REFGA_SLATER, 1.0, {0.0, 0.0, -0.5 * R}, {0.0, 0.0, 0.5 * R}, wA, wB, 1e-6, 0.0, HUGE_VAL};
        refga_change d;
        if (refga_at(&c, &v) || refga_change_of(&c, &d)) {
            norm = 1.0;
            continue;
        }
        double a = wA * (1.0 + 1e-6), want = QPI * (a * a + wB * wB) + 2.0 * a * wB * QPI * exp(-R) * (1.0 + R + R * R / 3.0);
        norm = fmax(norm, fabs(v.norm / want - 1.0));
        double NA = a * a / (a * a + wB * wB);
        split = fmax(split, fabs(v.obs[REFGA_N][0] - NA) + fabs(v.obs[REFGA_N][0] + v.obs[REFGA_N][1] - 1.0));
        moments = fmax(moments, fabs(v.obs[REFGA_M][0] / (NA * -0.5 * R) - 1.0) + fabs(v.obs[REFGA_Q][0] / (2.0 * NA) - 1.0));
        /* N_A's change, formed without cancellation, against the one-centre expression */
        double e = 1e-6, dN = wA * wA * wB * wB * e * (2.0 + e) / ((a * a + wB * wB) * (wA * wA + wB * wB));
        split = fmax(split, fabs(d.d[REFGA_N][0] / dN - 1.0));
    }
    check_le("zeta R = 150, 300, 599: normalisation against the closed overlap", norm, 1e-13);
    check_le("  basin populations and their change against one-centre values", split, 1e-12);
    check_le("  M and Q against one-centre moments (M = -N R / 2, Q = 2 N)", moments, 1e-12);
    refga_case far = {REFGA_SLATER, 1.0, {0.0, 0.0, -300.5}, {0.0, 0.0, 300.5}, 1.0, 1.0, 0.0, 0.0, HUGE_VAL};
    check_true("zeta R = 601 refused", refga_at(&far, &v) != 0);

    /* a swept or surface part below the normal double range is reported, not passed off as digits */
    const double at[5] = {1300.0, 1400.0, 5000.0, 599.0, 5000.0}, dial[5] = {1e-6, 1e-6, 1e-6, 1e-60, 0.0};
    const int want[5] = {0, REFGA_BELOW_RANGE, REFGA_BELOW_RANGE, REFGA_BELOW_RANGE, 0};
    int status = 1;
    double fixed = 0.0, swept = 0.0;
    for (int k = 0; k < 5; ++k) {
        /* 4 alpha d^2 = at[k] for Gaussians; zeta R = at[k] for the Slaters with the tiny dial */
        int slater = k == 3;
        double d = slater ? 0.5 * at[k] : sqrt(0.25 * at[k]), e = dial[k];
        refga_case c = {slater ? REFGA_SLATER : REFGA_GAUSS, 1.0, {0.0, 0.0, -d}, {0.0, 0.0, d}, 1.0, 0.8, e, 0.0,
                        slater ? HUGE_VAL : TOYLC_C_LIGHT};
        refga_change ch;
        status &= refga_change_of(&c, &ch) == want[k];
        double a = 1.0 + e, dN = 0.64 * e * (2.0 + e) / ((a * a + 0.64) * 1.64);
        if (e != 0.0) fixed = fmax(fixed, fabs(ch.d[REFGA_N][0] / dN - 1.0));
        if (k == 0) swept = fabs(ch.shift[REFGA_N][0] / ch.lin_shift[REFGA_N][0] - 1.0) + (fabs(ch.shift[REFGA_N][0]) < DBL_MIN);
        if (e == 0.0) status &= ch.shift[REFGA_N][0] == 0.0 && ch.lin_shift[REFGA_N][0] == 0.0;
    }
    check_true("swept parts: given at 4 alpha d^2 = 1300; below range at 1400, 5000 and a 1e-60 dial; none without one",
               status);
    check_le("  N_A's change against the one-centre expression in all of them", fixed, 1e-12);
    check_le("  and at 1300 the swept part against its first order", swept, 1e-4);
}

static void null_tests(void)
{
    printf("\n== null tests of the dial\n");
    toylc_params p, q;
    toylc_state s, t;
    const double up[3] = {0.0, 0.0, TOYLC_MU_PROTON};
    double spin[3];
    toylc_preset("base-gauss", &p);
    toylc_spin(&p, spin);
    printf("  contact response for an aligned proton moment: eps = %.12e\n", toylc_hf_eps(up, spin, TOYLC_C_LIGHT, TOYLC_HF_ETA));
    /* equal moments on both nuclei only rescale psi */
    p.hf_eps[0] = p.hf_eps[1] = toylc_hf_eps(up, spin, TOYLC_C_LIGHT, TOYLC_HF_ETA);
    toylc_build(&p, &s);
    double worst = 0.0;
    const double pts[4][3] = {{0.3, 0.2, -0.9}, {0.0, 0.0, 0.0}, {1.0, -0.5, 1.3}, {-0.7, 0.9, 2.0}};
    for (int k = 0; k < 4; ++k) {
        toylc_point a;
        toylc_eval(&s, pts[k], 1, &a);
        worst = fmax(worst, fabs(a.dJ0) / (a.J0 * fabs(p.hf_eps[0])));
    }
    check_le("equal moments on both nuclei change nothing: |dJ0| / (J0 eps)", worst, 1e-14);
    /* a spin normal to the moment: no contact response at all */
    p.chi_re[1] = 1.0; /* spin along x */
    toylc_spin(&p, spin);
    check_le("spin normal to the moment: eps is zero", fabs(toylc_hf_eps(up, spin, TOYLC_C_LIGHT, TOYLC_HF_ETA)), 0.0);
    /* time reversal: chi -> i sigma_y chi*, moments reversed */
    toylc_preset("gatea-gauss-tilted", &p);
    const double mA[3] = {0.4, -1.1, 2.0}, mB[3] = {-0.3, 0.2, 0.9};
    p.chi_re[0] = 0.8; p.chi_im[0] = 0.1; p.chi_re[1] = -0.35; p.chi_im[1] = 0.47;
    q = p;
    q.chi_re[0] = -p.chi_re[1]; q.chi_im[0] = p.chi_im[1];
    q.chi_re[1] = p.chi_re[0]; q.chi_im[1] = -p.chi_im[0];
    double sp[3], sq[3], rev[3];
    toylc_spin(&p, sp);
    toylc_spin(&q, sq);
    check_le("time reversal reverses the spin", fabs(sp[0] + sq[0]) + fabs(sp[1] + sq[1]) + fabs(sp[2] + sq[2]), 1e-15);
    p.hf_eps[0] = toylc_hf_eps(mA, sp, 20.0, 1.0);
    p.hf_eps[1] = toylc_hf_eps(mB, sp, 20.0, 1.0);
    for (int k = 0; k < 3; ++k) rev[k] = -mA[k];
    q.hf_eps[0] = toylc_hf_eps(rev, sq, 20.0, 1.0);
    for (int k = 0; k < 3; ++k) rev[k] = -mB[k];
    q.hf_eps[1] = toylc_hf_eps(rev, sq, 20.0, 1.0);
    toylc_build(&p, &s);
    toylc_build(&q, &t);
    double eJ = 0.0, ej = 0.0, size = 0.0;
    for (int k = 0; k < 4; ++k) {
        toylc_point a, b;
        toylc_eval(&s, pts[k], 1, &a);
        toylc_eval(&t, pts[k], 1, &b);
        eJ = fmax(eJ, fabs(a.J0 - b.J0) / a.J0 + fabs(a.dJ0 - b.dJ0) / (fabs(a.dJ0) + 1e-300));
        for (int m = 0; m < 3; ++m) {
            ej = fmax(ej, fabs(a.j[m] + b.j[m]));
            size = fmax(size, fabs(a.j[m]));
        }
    }
    check_le("time reversal keeps J0 and dJ0", eJ, 1e-13);
    check_le("time reversal reverses j (relative)", ej / size, 1e-14);
    check_true("and j is not zero (spin magnetisation current)", size > 1e-3);
    /* parity: the moments exchanged between the two equal nuclei mirror the density */
    toylc_preset("gatea-gauss-tilted", &p);
    p.hf_eps[0] = -0.03;
    p.hf_eps[1] = 0.01;
    q = p;
    q.hf_eps[0] = p.hf_eps[1];
    q.hf_eps[1] = p.hf_eps[0];
    toylc_build(&p, &s);
    toylc_build(&q, &t);
    double e = 0.0;
    for (int k = 0; k < 4; ++k) {
        double m[3];
        for (int i = 0; i < 3; ++i) m[i] = p.X[0][i] + p.X[1][i] - pts[k][i];
        toylc_point a, b;
        toylc_eval(&s, pts[k], 1, &a);
        toylc_eval(&t, m, 1, &b);
        e = fmax(e, fabs(a.J0 - b.J0) / a.J0 + fabs(a.dJ0 - b.dJ0) / fabs(a.dJ0));
    }
    check_le("exchanging the moments mirrors J0 and dJ0 through the midpoint", e, 1e-12);
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    demonstrate("gatea-gauss");
    demonstrate("gatea-gauss-tilted");
    demonstrate("gatea-slater");
    demonstrate("gatea-gauss-offset");
    demonstrate("gatea-slater-curved");
    null_tests();
    reference_limits();
    return check_report("test_gatea");
}
