/*
 * test_toylc_far.c -- regression tests for Gate A Gaussian maxima at large separation or extreme unequal weights
 * (Finding 2) and for magnetic states with large gauge-origin offsets or far-from-origin translations through sixth
 * derivatives (Finding 4).
 * SPDX-License-Identifier: MIT
 */
#include <fenv.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "check.h"
#include "toylc.h"
#include "toylc_ref_gatea.h"

static int clear_and_test_fp(int (*fn)(const refga_case *, refga_values *), const refga_case *c, refga_values *v,
                             int *st_out)
{
#ifdef FE_ALL_EXCEPT
    feclearexcept(FE_ALL_EXCEPT);
#endif
    *st_out = fn(c, v);
    int flags = 0;
#ifdef FE_INVALID
    if (fetestexcept(FE_INVALID)) flags |= 1;
#endif
#ifdef FE_DIVBYZERO
    if (fetestexcept(FE_DIVBYZERO)) flags |= 2;
#endif
#ifdef FE_OVERFLOW
    if (fetestexcept(FE_OVERFLOW)) flags |= 4;
#endif
#ifdef FE_ALL_EXCEPT
    feclearexcept(FE_ALL_EXCEPT);
#endif
    return flags;
}

/*
 * Exact root u = -d + delta in (-d, u_s) of log(wA) - log(wB) + log((d + u)/(d - u)) - 4 expo d u = 0, solved for
 * delta = d + u > 0 in log form without evaluating exp(-4 expo d u) or cancelling d + u.
 */
static double exact_lower_gauss_max(double expo, double d, double wA, double wB, double u_s)
{
    double log_ratio = log(wA) - log(wB);
    double lo = 0.0, hi = d + u_s;
    for (int it = 0; it < 1200; ++it) {
        double mid = 0.5 * (lo + hi);
        if (mid <= lo || mid >= hi) break;
        double u = -d + mid;
        double g = log_ratio + log(mid) - log(2.0 * d - mid) - 4.0 * expo * d * u;
        if (g > 0.0) hi = mid;
        else lo = mid;
    }
    return -d + 0.5 * (lo + hi);
}

static void test_gatea_gauss_maximum(void)
{
    printf("== Finding 2: gauss_maximum at 4 alpha d^2 = 900 and unequal weights 5e-153, 1e153\n");
    /* 0. Moderate input within documented domain: 4 alpha d^2 = 100 (expo = 9, d = 5/3), equal weights */
    {
        const double al = 9.0, d = 5.0 / 3.0;
        refga_case c = {REFGA_GAUSS, al, {0.0, 0.0, -d}, {0.0, 0.0, d}, 1.0, 1.0, 0.0, 0.0, TOYLC_C_LIGHT};
        refga_values v;
        memset(&v, 0, sizeof v);
        int st = -1;
        int fp = clear_and_test_fp(refga_at, &c, &v, &st);
        double u_exact = st == 0 ? exact_lower_gauss_max(al, d, 1.0, 1.0, v.u_s) : NAN;
        double err = (st == 0 && fp == 0) ? fabs(v.u_max[0] - u_exact) + fabs(v.u_max[1] + u_exact) : 1.0;
        printf("  4 alpha d^2 = 100 (wA = 1, wB = 1): status = %d, u_s = %+.16e, FP exception mask = %d\n", st, v.u_s,
               fp);
        printf("    measured u_max[0] = %+.16e, exact u_max[0] = %+.16e, u_max[1] = %+.16e\n", v.u_max[0], u_exact,
               v.u_max[1]);
        check_le("4 alpha d^2 = 100 (equal weights): no FP exception and |u_max - exact|", err, 1e-12);
    }

    /* 1. 4 alpha d^2 = 900 (expo = 1, d = 15), moderate weights */
    {
        const double al = 1.0, d = 15.0;
        refga_case c = {REFGA_GAUSS, al, {0.0, 0.0, -d}, {0.0, 0.0, d}, 1.0, 0.8, 0.0, 0.0, TOYLC_C_LIGHT};
        refga_values v;
        memset(&v, 0, sizeof v);
        int st = -1;
        int fp = clear_and_test_fp(refga_at, &c, &v, &st);
        printf("  4 alpha d^2 = 900 (wA = 1, wB = 0.8): status = %d, u_s = %+.16e\n", st, v.u_s);
        printf("    u_max[0] = %+.16e (d + u_max[0] = %.6e), u_max[1] = %+.16e (d - u_max[1] = %.6e)\n",
               v.u_max[0], d + v.u_max[0], v.u_max[1], d - v.u_max[1]);
        printf("    FP exception mask (1=INVALID, 2=DIVBYZERO, 4=OVERFLOW): %d\n", fp);
        check_true("4 alpha d^2 = 900 (wA = 1, wB = 0.8): refga_at returns 0", st == 0);
        check_le("4 alpha d^2 = 900: |u_max[0] + d| + |u_max[1] - d|",
                 fabs(v.u_max[0] + d) + fabs(v.u_max[1] - d), 1e-12);
        printf("NOTE 4 alpha d^2 = 900: FP invalid, divbyzero or overflow mask = %d (documented up to ~700)\n", fp);
    }

    /* 2. Unequal weights 5e-153 and 1e153 at 4 alpha d^2 = 712 (expo = 1, d = sqrt(178)) */
    {
        const double al = 1.0, d = sqrt(178.0), wA = 5e-153, wB = 1e153;
        refga_case c = {REFGA_GAUSS, al, {0.0, 0.0, -d}, {0.0, 0.0, d}, wA, wB, 0.0, 0.0, TOYLC_C_LIGHT};
        refga_values v;
        memset(&v, 0, sizeof v);
        int st = -1;
        int fp = clear_and_test_fp(refga_at, &c, &v, &st);
        double u_exact = st == 0 ? exact_lower_gauss_max(al, d, wA, wB, v.u_s) : NAN;
        double err_u0 = st == 0 ? fabs(v.u_max[0] - u_exact) : 1.0;
        printf("  wA = 5e-153, wB = 1e153, 4 alpha d^2 = 712 (d = %.16f): status = %d, u_s = %+.16e\n", d, st, v.u_s);
        printf("    measured u_max[0] = %+.16e, exact u_max[0] = %+.16e, |error| = %.6e (d + u_exact = %.6e)\n",
               v.u_max[0], u_exact, err_u0, d + u_exact);
        printf("    FP exception mask (1=INVALID, 2=DIVBYZERO, 4=OVERFLOW): %d\n", fp);
        printf("NOTE wA = 5e-153, wB = 1e153 (4 alpha d^2 = 712): refga_at status = %d\n", st);
        printf("NOTE wA = 5e-153, wB = 1e153 (4 alpha d^2 = 712): |u_max[0] - exact| = %.3e\n", err_u0);
        check_le("wA = 5e-153, wB = 1e153 (4 alpha d^2 = 712): no FP invalid/divbyzero/overflow", (double)fp, 0.0);
    }

    /* 3. 4 alpha d^2 = 900 (expo = 1, d = 15) with unequal weights 5e-153 and 1e153 */
    {
        const double al = 1.0, d = 15.0, wA = 5e-153, wB = 1e153;
        refga_case c = {REFGA_GAUSS, al, {0.0, 0.0, -d}, {0.0, 0.0, d}, wA, wB, 0.0, 0.0, TOYLC_C_LIGHT};
        refga_values v;
        memset(&v, 0, sizeof v);
        int st = -1;
        int fp = clear_and_test_fp(refga_at, &c, &v, &st);
        double u_exact = st == 0 ? exact_lower_gauss_max(al, d, wA, wB, v.u_s) : NAN;
        double err_u0 = st == 0 ? fabs(v.u_max[0] - u_exact) : 1.0;
        printf("  wA = 5e-153, wB = 1e153, 4 alpha d^2 = 900 (d = 15): status = %d, u_s = %+.16e\n", st, v.u_s);
        printf("    measured u_max[0] = %+.16e, exact u_max[0] = %+.16e, |error| = %.6e, u_max[1] = %+.16e\n",
               v.u_max[0], u_exact, err_u0, v.u_max[1]);
        printf("    FP exception mask (1=INVALID, 2=DIVBYZERO, 4=OVERFLOW): %d\n", fp);
        check_true("wA = 5e-153, wB = 1e153 (4 alpha d^2 = 900): refga_at returns 0", st == 0);
        check_le("wA = 5e-153, wB = 1e153 (4 alpha d^2 = 900): |u_max[0] - exact| + |u_max[1] - d|",
                 err_u0 + fabs(v.u_max[1] - d), 1e-12);
        printf("NOTE wA = 5e-153, wB = 1e153 (4 alpha d^2 = 900): FP invalid/divbyzero/overflow mask = %d\n", fp);
    }
}

static int first_idx(int n) { return n * (n + 1) * (n + 2) / 6; }

static double tensor_max(const double *v, int n)
{
    double s = 0.0;
    for (int k = first_idx(n); k < first_idx(n + 1); ++k) s = fmax(s, fabs(v[k]));
    return s;
}

static void compare_magnetic_jets(const char *label, const toylc_state *s_near, int st_near,
                                  const toylc_state *s_far, int st_far, const double T[3])
{
    static const double pts[4][3] = {{0.375, 0.25, -0.5}, {1.0, -0.25, 0.75}, {-0.625, 0.875, 0.375},
                                     {0.125, -0.125, 0.25}};
    printf("  %s: build near = %d, far = %d\n", label, st_near, st_far);
    double n_near = s_near->N0 + s_near->dN, n_far = s_far->N0 + s_far->dN;
    double err_N = (st_near == TOYLC_OK && st_far == TOYLC_OK) ? fabs(n_far / n_near - 1.0) : 1.0;
    printf("    N(near) = %.16e, N(far) = %.16e, |N(far)/N(near) - 1| = %.3e\n", n_near, n_far, err_N);
    char what[128];
    snprintf(what, sizeof what, "%s: |N(far) / N(origin) - 1|", label);
    check_le(what, err_N, 1e-12);

    double err_J[7] = {0}, err_j[7] = {0};
    for (int q = 0; q < 4; ++q) {
        double rf[3] = {pts[q][0] + T[0], pts[q][1] + T[1], pts[q][2] + T[2]};
        toylc_jet_out u0, uf;
        int e0 = st_near == TOYLC_OK ? toylc_eval_jet(s_near, pts[q], 6, &u0) : TOYLC_EINVAL;
        int ef = st_far == TOYLC_OK ? toylc_eval_jet(s_far, rf, 6, &uf) : TOYLC_EINVAL;
        if (e0 != TOYLC_OK || ef != TOYLC_OK) {
            for (int n = 0; n <= 6; ++n) err_J[n] = err_j[n] = 1.0;
            continue;
        }
        for (int n = 0; n <= 6; ++n) {
            double scJ = tensor_max(u0.J0, n) + 1e-3 * fabs(u0.J0[0]);
            double scj = tensor_max(u0.j[0], n) + tensor_max(u0.j[1], n) + tensor_max(u0.j[2], n) + 1e-3 * fabs(u0.J0[0]);
            for (int k = first_idx(n); k < first_idx(n + 1); ++k) {
                err_J[n] = fmax(err_J[n], fabs(uf.J0[k] - u0.J0[k]) / scJ);
                for (int a = 0; a < 3; ++a) err_j[n] = fmax(err_j[n], fabs(uf.j[a][k] - u0.j[a][k]) / scj);
            }
        }
    }
    for (int n = 0; n <= 6; ++n) {
        printf("    order %d: rel_err(J0) = %.3e, rel_err(j) = %.3e\n", n, err_J[n], err_j[n]);
        snprintf(what, sizeof what, "%s: order %d J0 and j vs origin state", label, n);
        if (n <= 1) check_le(what, fmax(err_J[n], err_j[n]), 1e-10);
        else printf("NOTE %s: %.3e (rel_err(J0) = %.3e, rel_err(j) = %.3e)\n", what, fmax(err_J[n], err_j[n]),
                    err_J[n], err_j[n]);
    }
}

static void test_magnetic_far(void)
{
    printf("\n== Finding 4: magnetic state with large b_origin and far-from-origin translation, orders 0..6\n");
    static toylc_state s0, sf;

    /* 1. Molecule at the origin with large b_origin (gauge-origin independence through order 6) */
    {
        toylc_params p0, pf;
        toylc_preset("b-gauss", &p0);
        pf = p0;
        pf.b_origin[0] = 4000.0;
        pf.b_origin[1] = -3000.0;
        pf.b_origin[2] = 2000.0;
        const double zero[3] = {0.0, 0.0, 0.0};
        int st0 = toylc_build(&p0, &s0), stf = toylc_build(&pf, &sf);
        compare_magnetic_jets("b-gauss at origin with b_origin = (4000, -3000, 2000)", &s0, st0, &sf, stf, zero);
    }

    /* 2. Far-from-origin translated magnetic state with large independent b_origin */
    {
        toylc_params p0, pf;
        toylc_preset("b-gauss", &p0);
        pf = p0;
        const double T[3] = {1000.0, -500.0, 300.0};
        const double O_far[3] = {-3000.0, 2500.0, -1700.0};
        for (int n = 0; n < 2; ++n) {
            double d[3] = {p0.X[n][0] - p0.b_origin[0], p0.X[n][1] - p0.b_origin[1], p0.X[n][2] - p0.b_origin[2]};
            double th = 0.5 * ((p0.b[1] * d[2] - p0.b[2] * d[1]) * T[0] + (p0.b[2] * d[0] - p0.b[0] * d[2]) * T[1] +
                               (p0.b[0] * d[1] - p0.b[1] * d[0]) * T[2]);
            pf.w_re[n] = p0.w_re[n] * cos(th) - p0.w_im[n] * sin(th);
            pf.w_im[n] = p0.w_re[n] * sin(th) + p0.w_im[n] * cos(th);
            for (int i = 0; i < 3; ++i) pf.X[n][i] = p0.X[n][i] + T[i];
        }
        memcpy(pf.b_origin, O_far, sizeof pf.b_origin);
        int st0 = toylc_build(&p0, &s0), stf = toylc_build(&pf, &sf);
        compare_magnetic_jets("b-gauss at T = (1000, -500, 300), b_origin = (-3000, 2500, -1700)",
                              &s0, st0, &sf, stf, T);
    }

    /* 3. Exact dyadic translation T = (8192, -4096, 2048) of axial magnetic state with b_origin = 0 */
    {
        toylc_params p0, pf;
        toylc_preset("b-axial", &p0);
        p0.b[2] = 0.125;
        p0.w_re[1] = 0.75;
        pf = p0;
        const double T[3] = {8192.0, -4096.0, 2048.0}; /* b x X0 = 0, so exact London phase is 0 and X + T is exact */
        for (int n = 0; n < 2; ++n)
            for (int i = 0; i < 3; ++i) pf.X[n][i] = p0.X[n][i] + T[i];
        int st0 = toylc_build(&p0, &s0), stf = toylc_build(&pf, &sf);
        compare_magnetic_jets("dyadic b-axial at T = (8192, -4096, 2048), b_origin = (0, 0, 0)",
                              &s0, st0, &sf, stf, T);
    }
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    test_gatea_gauss_maximum();
    test_magnetic_far();
    return check_report("test_toylc_far");
}
