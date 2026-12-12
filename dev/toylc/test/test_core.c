/*
 * test_core.c -- jets, analytic derivatives against finite differences, the evaluator against the naive formulas,
 * exact identities of the four-component density, closed-form normalisation against quadrature.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"
#include "fd.h"
#include "quad.h"
#include "states.h"
#include "toylc_jet.h"

static void test_tables(void)
{
    printf("jet tables\n");
    int bad = 0, np = 0;
    for (int k = 0; k < TJ_MAX; ++k) {
        int d = tj_exp[k][0] + tj_exp[k][1] + tj_exp[k][2];
        bad += d > TJ_DEG;
        bad += toylc_deriv_index(tj_exp[k][0], tj_exp[k][1], tj_exp[k][2]) != k;
        for (int n = 0; n <= TJ_DEG; ++n) bad += (d <= n) != (k < tj_ncoef[n]);
        for (int j = 0; j < k; ++j) bad += !memcmp(tj_exp[j], tj_exp[k], 3);
        for (int i = 0; i < 3; ++i) {
            int u = tj_up[k][i], v = tj_dn[k][i];
            bad += (d < TJ_DEG) != (u >= 0);
            bad += (tj_exp[k][i] > 0) != (v >= 0);
            if (u >= 0) bad += tj_exp[u][i] != tj_exp[k][i] + 1;
            if (v >= 0) bad += tj_exp[v][i] != tj_exp[k][i] - 1;
        }
        int found = 0;
        for (int p = tj_pstart[k]; p < tj_pstart[k + 1]; ++p) {
            for (int a = 0; a < 3; ++a) bad += tj_exp[tj_pa[p]][a] + tj_exp[tj_pb[p]][a] != tj_exp[k][a];
            for (int q = tj_pstart[k]; q < p; ++q) bad += tj_pa[q] == tj_pa[p];
            ++found;
        }
        /* as many pairs as there are ways to split each exponent */
        bad += found != (tj_exp[k][0] + 1) * (tj_exp[k][1] + 1) * (tj_exp[k][2] + 1);
        np += found;
    }
    check_true("tables agree with their definition (120 monomials to degree 7, 1716 products)",
               bad == 0 && np == 1716 && TJ_NPAIR == 1716 && TJ_MAX == 120 && TOYLC_NDERIV == tj_ncoef[TOYLC_MAX_ORDER]);
}

static void test_perturbation_split(void)
{
    printf("perturbation split\n");
    toylc_params p, p0;
    state_gauss_contracted(&p);
    p0 = p;
    p0.hf_eps[0] = p0.hf_eps[1] = 0.0;
    toylc_state s, s0;
    toylc_build(&p, &s);
    toylc_build(&p0, &s0);
    double e = 0, ej = 0;
    for (int q = 0; q < 5; ++q) {
        toylc_point a, b;
        toylc_eval(&s, fd_points[q], 2, &a);
        toylc_eval(&s0, fd_points[q], 2, &b);
        e = fmax(e, fabs(a.dJ0 - (a.J0 - b.J0)) / (fabs(a.dJ0) + 1e-3 * a.J0));
        e = fmax(e, fabs(a.dH[3] - (a.H[3] - b.H[3])) / (fabs(a.dH[3]) + 1e-3 * a.J0));
        ej = fmax(ej, fabs(a.dj[1] - (a.j[1] - b.j[1])) / (fabs(a.dj[1]) + 1e-3 * a.J0));
    }
    check_le("dJ0 and its Hessian equal the difference of two states (dial 0.02)", e, 1e-11);
    check_le("dj equals the difference of two states", ej, 1e-11);
}

static void test_limit_c(void)
{
    printf("speed of light\n");
    toylc_params p;
    toylc_preset("gatea-gauss-tilted", &p);
    const double r[3] = {0.4, 0.1, -0.3};
    double c[4] = {TOYLC_C_LIGHT, 10.0 * TOYLC_C_LIGHT, 100.0 * TOYLC_C_LIGHT, HUGE_VAL}, J[4], j[4][3], N[4];
    for (int i = 0; i < 4; ++i) {
        toylc_state s;
        toylc_point pt;
        p.c = c[i];
        toylc_build(&p, &s);
        toylc_eval(&s, r, 1, &pt);
        J[i] = pt.J0;
        N[i] = s.N0 + s.dN;
        memcpy(j[i], pt.j, sizeof j[i]);
    }
    check_le("J0(c) - J0(inf) scales as c^-2: |ratio(137, 1370) / 100 - 1|", fabs((J[0] - J[3]) / (J[1] - J[3]) / 100.0 - 1.0), 1e-3);
    check_le("the same between 1370 and 13700 (rounding grows)", fabs((J[1] - J[3]) / (J[2] - J[3]) / 100.0 - 1.0), 1e-2);
    double e = 0, size = 0;
    for (int k = 0; k < 3; ++k) {
        e = fmax(e, fabs(j[0][k] * N[0] - j[3][k] * N[3]));
        size = fmax(size, fabs(j[3][k]) * N[3]);
    }
    check_le("N j does not depend on c (Gordon identity under kinetic balance)", e / size, 1e-13);
    check_true("c = HUGE_VAL leaves no small component", J[3] < J[0] + 1.0 && N[3] < N[0]);
}

static void fun_J0(void *ctx, const double r[3], double u, double s, double *v)
{
    (void)u;
    (void)s;
    toylc_point pt;
    toylc_eval((const toylc_state *)ctx, r, 0, &pt);
    v[0] = pt.J0;
    v[1] = pt.dJ0;
}

static void test_norm(void)
{
    printf("closed-form normalisation against quadrature (int J0 = 1, int dJ0 = 0)\n");
    toylc_params p;
    toylc_state s;
    qframe f;
    double out[2];
    toylc_preset("gatea-gauss-tilted", &p);
    toylc_build(&p, &s);
    qframe_make(&f, p.X[0], p.X[1]);
    quad_cyl(&f, -8.0, 8.0, 10, 8.0, 5, 4, 20, fun_J0, &s, 2, out);
    check_le("Gaussian pair at physical c: |int J0 - 1|", fabs(out[0] - 1.0), 2e-14);
    check_le("Gaussian pair: |int dJ0| / dial", fabs(out[1] / p.hf_eps[0]), 1e-12);
    state_gauss_contracted(&p);
    toylc_build(&p, &s);
    qframe_make(&f, p.X[0], p.X[1]);
    quad_cyl(&f, -10.0, 10.0, 16, 10.0, 10, 12, 20, fun_J0, &s, 2, out);
    check_le("contracted Gaussians, small c, complex weights, tilted spin: |int J0 - 1|", fabs(out[0] - 1.0), 1e-12);
    check_le("the same: |int dJ0| / dial", fabs(out[1] / p.hf_eps[0]), 1e-10);
    state_slater_spin(&p, 0.0, HUGE_VAL);
    p.X[0][0] = 0.0;
    toylc_build(&p, &s);
    check_true("point-nucleus Slaters without field have a closed form", s.norm_flags == TOYLC_NORM_EXACT);
    qframe_make(&f, p.X[0], p.X[1]);
    quad_spheroidal(&f, -1.0, 1.0, 2, 28.0, 8, 4, 24, fun_J0, &s, 2, out);
    check_le("point-nucleus Slaters, c = inf: |int J0 - 1|", fabs(out[0] - 1.0), 2e-14);
    check_le("the same: |int dJ0| / dial", fabs(out[1] / p.hf_eps[0]), 1e-12);
    state_slater_spin(&p, 0.0, 3.0);
    p.X[0][0] = 0.0;
    toylc_build(&p, &s);
    qframe_make(&f, p.X[0], p.X[1]);
    quad_spheroidal(&f, -1.0, 1.0, 2, 28.0, 8, 16, 24, fun_J0, &s, 2, out);
    check_le("point-nucleus Slaters at c = 3 (kinetic integrals): |int J0 - 1|", fabs(out[0] - 1.0), 1e-12);
    state_slater_spin(&p, 0.2, 3.0);
    check_true("smoothed Slaters report that there is no closed form", toylc_build(&p, &s) == TOYLC_ENORM);
}

/* the quadrature normalisation of the toy against closed forms and against the test's own quadrature */
static void test_norm_numeric(void)
{
    printf("normalisation by quadrature\n");
    static const char *const names[3] = {"gatea-slater", "gatea-gauss-tilted", "e-gauss"};
    for (int m = 0; m < 3; ++m) {
        toylc_params p;
        toylc_state s;
        double est;
        toylc_preset(names[m], &p);
        toylc_build(&p, &s);
        double N0 = s.N0, dN = s.dN;
        int st = toylc_normalize_numeric(&s, 24, &est);
        char what[96];
        snprintf(what, sizeof what, "%s: quadrature N0 vs closed form (estimate %.1e)", names[m], est);
        check_le(what, st == TOYLC_OK ? fabs(s.N0 / N0 - 1.0) : 1.0, 1e-12);
        if (dN != 0.0) {
            snprintf(what, sizeof what, "%s: quadrature dN vs closed form (relative to dN)", names[m]);
            check_le(what, fabs(s.dN / dN - 1.0), 1e-11);
        }
    }
    toylc_params p;
    toylc_state s;
    double est, out[2];
    toylc_preset("e-slater", &p);
    check_true("e-slater reports no closed form", toylc_build(&p, &s) == TOYLC_ENORM);
    check_true("quadrature normalisation of e-slater", toylc_normalize_numeric(&s, 24, &est) == TOYLC_OK);
    printf("  e-slater: N0 = %.15f, estimate %.1e\n", s.N0, est);
    qframe f;
    qframe_make(&f, p.X[0], p.X[1]);
    quad_spheroidal(&f, -1.0, 1.0, 3, 34.0, 10, 20, 24, fun_J0, &s, 2, out);
    check_le("e-slater: |int J0 - 1| by the test's quadrature", fabs(out[0] - 1.0), 1e-12);
    state_slater_spin(&p, 0.2, 3.0);
    toylc_build(&p, &s);
    check_true("quadrature normalisation of smoothed Slaters with a dial", toylc_normalize_numeric(&s, 28, &est) == TOYLC_OK);
    printf("  smoothed Slaters, c = 3: N0 = %.15f, dN = %.15e, estimate %.1e\n", s.N0, s.dN, est);
    qframe_make(&f, p.X[0], p.X[1]);
    quad_spheroidal(&f, -1.0, 1.0, 4, 34.0, 14, 16, 28, fun_J0, &s, 2, out);
    check_le("smoothed Slaters: |int J0 - 1| by the test's quadrature", fabs(out[0] - 1.0), 1e-10);
    check_le("smoothed Slaters: |int dJ0| / dial", fabs(out[1] / p.hf_eps[0]), 1e-8);
}

/* a molecule far from the origin: its closed-form normalisation is that of the molecule near it */
static void test_norm_far(void)
{
    printf("closed-form normalisation far from the origin\n");
    static const char *const names[4] = {"gatea-gauss-tilted", "gatea-gauss-offset", "e-gauss", "b-gauss"};
    static const double T[3][3] = {{30.0, -15.0, 9.0}, {100.0, -50.0, 30.0}, {1000.0, -500.0, 300.0}};
    for (int m = 0; m < 4; ++m) {
        toylc_params p;
        static toylc_state s, t;
        toylc_preset(names[m], &p);
        toylc_build(&p, &s);
        double worst = 0.0;
        for (int k = 0; k < 3; ++k) {
            toylc_params q = p;
            /* with London orbitals the same state, moved with its gauge origin, needs w -> w exp(i a(X) . T) */
            for (int n = 0; n < 2; ++n) {
                double d[3] = {p.X[n][0] - p.b_origin[0], p.X[n][1] - p.b_origin[1], p.X[n][2] - p.b_origin[2]};
                double th = 0.5 * ((p.b[1] * d[2] - p.b[2] * d[1]) * T[k][0] + (p.b[2] * d[0] - p.b[0] * d[2]) * T[k][1] +
                                   (p.b[0] * d[1] - p.b[1] * d[0]) * T[k][2]);
                q.w_re[n] = p.w_re[n] * cos(th) - p.w_im[n] * sin(th);
                q.w_im[n] = p.w_re[n] * sin(th) + p.w_im[n] * cos(th);
            }
            for (int i = 0; i < 3; ++i) {
                q.X[0][i] += T[k][i];
                q.X[1][i] += T[k][i];
                q.b_origin[i] += T[k][i];
            }
            int st = toylc_build(&q, &t);
            worst = fmax(worst, st == TOYLC_OK ? fabs((t.N0 + t.dN) / (s.N0 + s.dN) - 1.0) : 1.0);
        }
        char what[96];
        snprintf(what, sizeof what, "%s moved 30, 100 and 1000 bohr: |N / N(near) - 1|", names[m]);
        check_le(what, worst, 5e-14);
    }
}

/* smoothed nuclei, sharp ones included: a maximum at each, one bond point between them */
static void test_smoothed_cps(void)
{
    printf("critical points with smoothed nuclei\n");
    static const double sm[6][2] = {{1e-4, 1e-4}, {1e-2, 1e-2}, {0.05, 0.08}, {0.02, 0.3}, {0.3, 0.3}, {0.05, 0.0}};
    for (int m = 0; m < 6; ++m)
        for (int inf = 0; inf <= 1; ++inf) {
            toylc_params p;
            static toylc_state s;
            toylc_preset("gatea-slater", &p);
            p.rad[0][0] = p.rad[1][0] = (toylc_radial){TOYLC_SLATER, 1.2, 1.0};
            p.smooth[0] = sm[m][0];
            p.smooth[1] = sm[m][1];
            p.w_re[1] = 0.8;
            p.c = inf ? HUGE_VAL : TOYLC_C_LIGHT;
            p.hf_eps[0] = p.hf_eps[1] = 0.0;
            if (toylc_build(&p, &s) != TOYLC_OK) toylc_set_norm(&s, 1.0, 0.0);
            toylc_cp cp[16];
            int32_t n = toylc_find_cps(&s, 0, NULL, cp, 16), c[4];
            int ph = toylc_poincare_hopf(cp, n, c);
            double far = 0.0;
            for (int q = 0; q < 2; ++q) {
                double near = 1e9;
                for (int32_t k = 0; k < n; ++k)
                    if (cp[k].signature == -3) near = fmin(near, fabs(cp[k].x[2] - p.X[q][2]));
                far = fmax(far, near);
            }
            char what[128];
            snprintf(what, sizeof what, "smoothing %g and %g, c %s: 2 maxima, 1 bond point, within 0.1 of the nuclei",
                     sm[m][0], sm[m][1], inf ? "inf" : "light");
            check_true(what, ph == 1 && c[0] == 2 && c[1] == 1 && n == 3 && far < 0.1);
        }
}

/* every dial of the model at once */
static void every_dial(toylc_params *p)
{
    toylc_preset("gatea-gauss-offset", p);
    p->E[0] = 0.02; p->E[1] = -0.01; p->E[2] = 0.03; p->e_polar = 1.0; p->e_transfer = 0.5;
    const double b[3] = {0.05, -0.03, 0.08}, rot[3] = {0.01, 0.02, -0.01};
    memcpy(p->b, b, sizeof p->b); p->b_dia = 1.0; memcpy(p->rot, rot, sizeof p->rot);
    p->quad[0] = 0.04; p->quad[1] = -0.02; p->quad_axis[0][0] = 1.0; p->quad_axis[0][2] = 1.0; p->quad_axis[1][1] = 1.0;
    p->dip[0] = 0.03; p->dip_moment[0][0] = 0.6; p->dip_moment[0][2] = 0.8;
    p->nl2 = 0.3; p->nl3 = 0.2; p->mo_spin = 0.4; p->mo_phase = 0.3;
    p->hf_moment[0][2] = TOYLC_MU_PROTON; p->vp_smooth = 0.1;
    p->v_nuc[0][0] = 0.05; p->v_nuc[1][1] = -0.03; p->gaunt = 1.0; p->breit = 1.0; p->etf = 1.0;
}

/*
 * With every dial on, J0 has critical points in its tail, far below the floor: two cage and ring pairs and a maximum
 * with its bond point, 4.3 to 5.7 bohr out. Positions and J0 (N = 1) of all nine points were refined in quadruple
 * precision by an independent evaluator of J0; the degree of grad J0 / |grad J0| on spheres of radius 4 to 10 bohr
 * agrees with them. The seeds reach some of the tail points and not others.
 */
static void test_cp_floor(void)
{
    printf("critical points below the floor\n");
    static const double ref[9][4] = {{0.2006966137, -0.0247230914, 0.4887231200, 3.154213507956e-01},
                                     {-0.2356191558, -0.8473283100, -0.3665839517, 1.043344585117e+00},
                                     {0.3946719116, 0.4045073323, 0.8908976462, 3.836784460655e-01},
                                     {3.6374423344, -0.8769927488, -2.1054879554, 2.053065981072e-20},
                                     {3.7297939287, -0.7087838121, -2.1062782376, 4.452489871783e-20},
                                     {-4.0728194046, -0.8646240665, 1.3568068542, 8.298853030385e-21},
                                     {-4.2016137843, -0.7438893494, 1.3437646631, 1.316779724367e-19},
                                     {0.4259335900, 5.5635290782, 0.9555529087, 1.683114390535e-26},
                                     {0.3727384564, 5.4654114788, 0.8762678926, 2.798517846362e-28}};
    toylc_params p;
    static toylc_state s;
    every_dial(&p);
    check_true("every dial at once has no closed-form norm (N = 1)", toylc_build(&p, &s) == TOYLC_ENORM);
    static toylc_cp nine[9];
    double off = 0.0, rel = 0.0;
    int bad = 0;
    for (int k = 0; k < 9; ++k) {
        if (toylc_newton(&s, ref[k], &nine[k]) != TOYLC_OK) {
            ++bad;
            continue;
        }
        for (int i = 0; i < 3; ++i) off = fmax(off, fabs(nine[k].x[i] - ref[k][i]));
        rel = fmax(rel, fabs(nine[k].J0 / ref[k][3] - 1.0));
        bad += ((nine[k].flags & TOYLC_CP_BELOW_FLOOR) != 0) != (ref[k][3] < TOYLC_CP_FLOOR);
    }
    check_true("Newton from the nine points converges, and marks the six below the floor", bad == 0);
    check_le("their positions against the quadruple precision ones", off, 1e-9);
    check_le("their J0 against the quadruple precision ones (13 digits given)", rel, 1e-11);
    int32_t c[4], ca[4], below = -1;
    int ph = toylc_poincare_hopf(nine, 9, c), pha = toylc_poincare_hopf_above(nine, 9, ca, &below);
    check_true("all nine: (n, b, r, c) = (3, 2, 2, 2), sum 1",
               ph == 1 && c[0] == 3 && c[1] == 2 && c[2] == 2 && c[3] == 2);
    check_true("at or above the floor: (2, 1, 0, 0), sum 1, six below",
               pha == 1 && ca[0] == 2 && ca[1] == 1 && ca[2] == 0 && ca[3] == 0 && below == 6);

    static double seeds[3 * 4000];
    for (int k = 0; k < 4000; ++k) { /* a quasi-random cloud in a box of 20 bohr */
        seeds[3 * k] = 20.0 * (fmod(0.5 + 0.8191725133961645 * k, 1.0) - 0.5);
        seeds[3 * k + 1] = 20.0 * (fmod(0.5 + 0.6710436067037893 * k, 1.0) - 0.5);
        seeds[3 * k + 2] = 20.0 * (fmod(0.5 + 0.5497004779019703 * k, 1.0) - 0.5);
    }
    for (int m = 0; m < 2; ++m) {
        static toylc_cp cp[64];
        int32_t n = toylc_find_cps(&s, m ? 4000 : 0, m ? seeds : NULL, cp, 64);
        pha = toylc_poincare_hopf_above(cp, n, ca, &below);
        printf("  %s: %d points, %d below the floor, sum %d above it, %d over all\n",
               m ? "4000 further seeds" : "built-in seeds", (int)n, (int)below, pha, (int)toylc_poincare_hopf(cp, n, NULL));
        check_true(m ? "with further seeds: the same sum above the floor, tail points marked"
                     : "built-in seeds: 2 maxima and 1 bond point above the floor, tail points marked",
                   pha == 1 && ca[0] == 2 && ca[1] == 1 && n - below == 3 && below >= 1);
    }

    /* a stretched pair's bond point falls below the floor too: listed, marked */
    for (int m = 0; m < 2; ++m) {
        toylc_preset("base-slater", &p);
        p.X[0][2] = m ? -12.5 : -10.0;
        p.X[1][2] = m ? 12.5 : 10.0;
        p.X[0][0] = p.X[0][1] = p.X[1][0] = p.X[1][1] = 0.0;
        toylc_build(&p, &s);
        toylc_cp cp[16];
        int32_t n = toylc_find_cps(&s, 0, NULL, cp, 16);
        ph = toylc_poincare_hopf(cp, n, NULL);
        pha = toylc_poincare_hopf_above(cp, n, ca, &below);
        check_true(m ? "1s Slaters 25 bohr apart: the bond point listed and marked, sum 2 above the floor, 1 over all"
                     : "1s Slaters 20 bohr apart: the bond point above the floor, sum 1",
                   n == 3 && ph == 1 && (m ? below == 1 && pha == 2 : below == 0 && pha == 1));
    }
}

/* restricted kinetic balance on point nuclei: J0 depends on the direction of approach at a nucleus; smoothing cures it */
static void test_point_nucleus_rkb(void)
{
    printf("point nuclei under kinetic balance\n");
    double jump[2];
    for (int k = 0; k < 2; ++k) {
        toylc_params p;
        toylc_state s;
        toylc_preset("base-slater", &p);
        p.c = TOYLC_C_LIGHT;
        p.smooth[0] = p.smooth[1] = k ? 1e-3 : 0.0;
        toylc_build(&p, &s);
        if (k) toylc_set_norm(&s, 1.0, 0.0);
        double a[3] = {0.0, 0.0, -1.0 - 1e-9}, b[3] = {0.0, 0.0, -1.0 + 1e-9};
        toylc_point pa, pb;
        toylc_eval(&s, a, 0, &pa);
        toylc_eval(&s, b, 0, &pb);
        jump[k] = fabs(pa.J0 - pb.J0) / pa.J0;
    }
    printf("  relative jump of J0 across a point nucleus at c = 137: %.3e; with smoothing 1e-3: %.3e\n", jump[0], jump[1]);
    check_true("J0 jumps by order c^-2 at a point nucleus", jump[0] > 1e-6 && jump[0] < 1e-3);
    check_true("with a smoothed nucleus the step across 2e-9 bohr is far smaller", jump[1] < 1e-3 * jump[0]);
}

static void test_range_and_cp_guards(void)
{
    printf("floating-point range and critical-point guards\n");
    toylc_params p, q;
    static toylc_state s, t;
    toylc_preset("base-gauss", &p);
    p.c = 1e-200;
    int c1 = toylc_build(&p, &s);
    toylc_preset("e-slater", &p);
    p.c = 1e-200;
    int c2 = toylc_build(&p, &s);
    toylc_preset("base-gauss", &p);
    p.rad[0][0].expo = p.rad[1][0].expo = 1e-300;
    int c3 = toylc_build(&p, &s);
    check_true("overflowing kappa (c = 1e-200) and N0 (expo = 1e-300) return TOYLC_EINVAL",
               c1 == TOYLC_EINVAL && c2 == TOYLC_EINVAL && c3 == TOYLC_EINVAL);

    /* scale-safe quadrupole axes */
    toylc_preset("base-gauss", &p);
    p.quad[0] = 0.05;
    p.quad[1] = -0.03;
    p.quad_axis[0][0] = 1.0;
    p.quad_axis[1][0] = p.quad_axis[1][1] = p.quad_axis[1][2] = 1.0;
    q = p;
    q.quad_axis[0][0] = 1e-200;
    q.quad_axis[1][0] = q.quad_axis[1][1] = q.quad_axis[1][2] = 1e200;
    int sq1 = toylc_build(&p, &s), sq2 = toylc_build(&q, &t);
    toylc_point pa, pb;
    toylc_eval(&s, fd_points[0], 1, &pa);
    toylc_eval(&t, fd_points[0], 1, &pb);
    check_le("quad_axis at 1e-200 and 1e200 matches unit axis",
             (sq1 == TOYLC_OK && sq2 == TOYLC_OK) ? fabs(pa.J0 - pb.J0) / pa.J0 : 1.0, 1e-14);

    /* tiny magnetic field b whose square underflows keeps linear vector potential and London terms */
    toylc_preset("base-gauss", &p);
    p.b[2] = 1e-200;
    int sb1 = toylc_build(&p, &s);
    toylc_preset("base-slater", &q);
    q.b[2] = 1e-200;
    q.b_dia = -1.0;
    int sb2 = toylc_build(&q, &t);
    check_true("tiny b = 1e-200 keeps linear vp.A and rejects negative Slater b_dia",
               sb1 == TOYLC_OK && s.vp.A[1] == -0.5e-200 && s.vp.A[3] == 0.5e-200 && sb2 == TOYLC_EINVAL);

    /* tiny positive smooth and vp_smooth in quadrature normalisation at order 12 */
    toylc_preset("base-slater", &p);
    toylc_build(&p, &s);
    q = p;
    q.smooth[0] = 1e-30;
    toylc_build(&q, &t);
    double est = 0.0;
    int sn1 = toylc_normalize_numeric(&t, 12, &est);
    check_le("smooth = 1e-30 at quadrature order 12 matches point-nucleus N0",
             sn1 == TOYLC_OK ? fabs(t.N0 / s.N0 - 1.0) : 1.0, 1e-12);

    toylc_preset("base-gauss", &p);
    p.v_nuc[0][2] = 0.05;
    p.gaunt = 1.0;
    p.vp_smooth = 1e-30;
    toylc_build(&p, &s);
    t = s;
    double est12 = 0.0, est28 = 0.0;
    int sv12 = toylc_normalize_numeric(&s, 12, &est12);
    int sv28 = toylc_normalize_numeric(&t, 28, &est28);
    double vp_rel = (sv12 == TOYLC_OK && sv28 == TOYLC_OK) ? fabs(s.N0 / t.N0 - 1.0) : 1.0;
    p.vp_smooth = 1e-200;
    int sv_sub = toylc_build(&p, &t);
    check_le("vp_smooth = 1e-30 (Gaunt) at order 12 matches order 28, and 1e-200 is refused",
             sv_sub == TOYLC_EINVAL ? vp_rel : 1.0, 1e-11);

    /* cusps at c = HUGE_VAL with J0 <= 1e-30 omitted; n_extra < 0 guarded; -0.0 cusp deduplicated */
    toylc_preset("base-slater", &p);
    p.X[0][2] = -50.0;
    p.X[1][2] = 50.0;
    p.w_re[0] = 1e-18;
    p.w_re[1] = 1.0;
    toylc_build(&p, &s);
    toylc_cp cp[16];
    int32_t ncp = toylc_find_cps(&s, 0, NULL, cp, 16);
    int has_tiny_cusp = 0;
    for (int32_t k = 0; k < ncp; ++k) has_tiny_cusp |= (cp[k].flags & TOYLC_CP_CUSP) && cp[k].nucleus == 0;
    check_true("cusp at c = inf with J0 <= 1e-30 is not listed", ncp >= 1 && !has_tiny_cusp);
    check_true("toylc_find_cps guards n_extra < 0", toylc_find_cps(&s, -3, NULL, cp, 16) == 0);

    toylc_preset("base-slater", &p);
    p.X[0][0] = 0.0;
    p.X[0][1] = 0.0;
    p.X[0][2] = 0.0;
    p.X[1][0] = -0.0;
    p.X[1][1] = 0.0;
    p.X[1][2] = 0.0;
    toylc_build(&p, &s);
    ncp = toylc_find_cps(&s, 0, NULL, cp, 16);
    int ncusps = 0;
    for (int32_t k = 0; k < ncp; ++k) ncusps += (cp[k].flags & TOYLC_CP_CUSP) != 0;
    check_true("-0.0 and +0.0 Slater centres share one cusp critical point",
               signbit(p.X[1][0]) != signbit(p.X[0][0]) && ncusps == 1);
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    test_tables();
    toylc_params p;
    toylc_preset("gatea-gauss-tilted", &p);
    p.hf_eps[0] = -0.01; /* large enough for differences of dJ0 */
    check_params("Gaussian pair, tilted axis, physical c", &p);
    toylc_preset("gatea-slater", &p);
    p.hf_eps[0] = -0.01;
    check_params("point-nucleus Slater pair, c = inf", &p);
    state_slater_spin(&p, 0.3, TOYLC_C_LIGHT);
    check_params("smoothed Slaters, tilted spin, complex weights, physical c", &p);
    state_slater_spin(&p, 0.0, 4.0);
    check_params("point-nucleus Slaters, tilted spin, c = 4", &p);
    state_gauss_contracted(&p);
    check_params("contracted Gaussians, c = 3", &p);
    state_gauss_contracted(&p);
    p.E[0] = 0.05; p.E[1] = -0.04; p.E[2] = 0.08;
    p.e_polar = 1.3;
    p.e_transfer = 0.7;
    check_params("contracted Gaussians, c = 3, electric field", &p);
    state_slater_spin(&p, 0.0, 3.0);
    p.E[0] = 0.05; p.E[1] = -0.04; p.E[2] = 0.08;
    p.e_polar = 1.3;
    p.e_transfer = 0.7;
    check_params("point-nucleus Slaters, c = 3, electric field", &p);
    test_perturbation_split();
    test_limit_c();
    test_norm();
    test_norm_numeric();
    test_norm_far();
    test_point_nucleus_rkb();
    test_smoothed_cps();
    test_cp_floor();
    test_range_and_cp_guards();
    return check_report("test_core");
}
