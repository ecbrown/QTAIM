/*
 * test_delta.c -- toylc_build_delta: any dial designated as the perturbation. dJ0 against the difference of two states,
 * against the gate A split, and free of cancellation at tiny couplings; the normalisation of the change.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "check.h"
#include "states.h"
#include "toylc.h"

static const double pts[4][3] = {{0.41, 0.33, -0.52}, {1.12, -0.21, 0.74}, {-0.63, 0.87, 0.38}, {-1.4, -0.9, 1.7}};

/*
 * The delta state against two states built apart: J0 against the full one, dJ0 and its derivatives against
 * J0(full) - J0(base) (couplings large enough for that difference to keep its digits), and j likewise.
 */
static void compare(const char *name, const toylc_params *full, const toylc_params *base, int numeric, double limit)
{
    toylc_state f, b, d;
    double est;
    int sf = toylc_build(full, &f), sb = toylc_build(base, &b), sd = toylc_build_delta(full, base, &d);
    if (sf == TOYLC_ENORM && numeric) sf = toylc_normalize_numeric(&f, 28, &est);
    if (sb == TOYLC_ENORM && numeric) sb = toylc_normalize_numeric(&b, 28, &est);
    printf("%s: N(full) %.15f, N(base) %.15f, dN of the delta state %.15e (quadrature estimate %.1e)\n", name,
           f.N0 + f.dN, b.N0 + b.dN, d.dN, d.norm_estimate);
    check_true("builds succeed", sf == TOYLC_OK && sb == TOYLC_OK && sd == TOYLC_OK);
    double nf = f.N0 + f.dN, nb = b.N0 + b.dN;
    check_le("dN of the delta state vs N(full) - N(base)", fabs(d.dN - (nf - nb)) / nf, 2e-14);
    double eJ = 0.0, ed = 0.0, ej = 0.0;
    for (int q = 0; q < 4; ++q) {
        toylc_jet_out x, y, z;
        toylc_eval_jet(&f, pts[q], 3, &x);
        toylc_eval_jet(&b, pts[q], 3, &y);
        toylc_eval_jet(&d, pts[q], 3, &z);
        double sc = 0.0, sdj = 0.0, sj = 0.0;
        for (int k = 0; k < 20; ++k) {
            sc = fmax(sc, fabs(x.J0[k]));
            sdj = fmax(sdj, fabs(x.J0[k] - y.J0[k]));
            for (int a = 0; a < 3; ++a) sj = fmax(sj, fabs(x.j[a][k]) + 1e-3 * fabs(x.J0[k]));
        }
        for (int k = 0; k < 20; ++k) {
            eJ = fmax(eJ, fabs(z.J0[k] - x.J0[k]) / sc);
            ed = fmax(ed, fabs(z.dJ0[k] - (x.J0[k] - y.J0[k])) / (sdj + 1e-3 * sc));
            for (int a = 0; a < 3; ++a) {
                ej = fmax(ej, fabs(z.j[a][k] - x.j[a][k]) / sj);
                ej = fmax(ej, fabs(z.dj[a][k] - (x.j[a][k] - y.j[a][k])) / sj);
            }
        }
    }
    check_le("J0 of the delta state vs the full state, to order 3", eJ, limit);
    check_le("dJ0 vs J0(full) - J0(base), to order 3", ed, limit);
    check_le("j and dj likewise", ej, limit);
}

static void test_hf(void)
{
    toylc_params p, p0;
    toylc_preset("gatea-gauss-tilted", &p);
    p0 = p;
    p0.hf_eps[0] = p0.hf_eps[1] = 0.0;
    toylc_state a, d;
    toylc_build(&p, &a);
    toylc_build_delta(&p, &p0, &d);
    printf("hyperfine dial: the delta state against the gate A split\n");
    check_le("normalisation of the change: quadrature vs closed form (relative to dN)", fabs(d.dN / a.dN - 1.0), 1e-12);
    double e = 0.0;
    for (int q = 0; q < 4; ++q) {
        toylc_point x, y;
        toylc_eval(&a, pts[q], 3, &x);
        toylc_eval(&d, pts[q], 3, &y);
        e = fmax(e, fabs(x.dJ0 / y.dJ0 - 1.0));
        e = fmax(e, fabs(x.dH[3] - y.dH[3]) / (fabs(x.dH[3]) + fabs(x.dJ0)));
        e = fmax(e, fabs(x.dT[9] - y.dT[9]) / (fabs(x.dT[9]) + fabs(x.dJ0)));
    }
    check_le("dJ0 and derivatives agree at the physical dial (relative to the change)", e, 1e-12);
}

/* dJ0 / lambda must settle to the first-order response as lambda falls, with no loss of digits */
static void tiny(const char *name, const toylc_params *unit, const toylc_params *base,
                 void (*scale)(toylc_params *, const toylc_params *, double))
{
    static const double lam[3] = {1e-6, 1e-9, 1e-12};
    double v[3][5], n[3];
    for (int m = 0; m < 3; ++m) {
        toylc_params p;
        scale(&p, unit, lam[m]);
        toylc_state d;
        toylc_build_delta(&p, base, &d);
        n[m] = d.dN / lam[m];
        for (int q = 0; q < 4; ++q) {
            toylc_point x;
            toylc_eval(&d, pts[q], 1, &x);
            v[m][q] = x.dJ0 / lam[m];
        }
        v[m][4] = n[m];
    }
    double e = 0.0, size = 0.0;
    for (int q = 0; q < 4; ++q) size = fmax(size, fabs(v[0][q]));
    for (int q = 0; q < 4; ++q) e = fmax(e, fabs(v[2][q] - v[1][q]) / size);
    char what[128];
    snprintf(what, sizeof what, "%s: dJ0/lambda at lambda = 1e-12 equals that at 1e-9 (relative)", name);
    check_le(what, e, 1e-7);
    snprintf(what, sizeof what, "%s: dN/lambda likewise", name);
    check_le(what, fabs(n[2] - n[1]) / (fabs(n[0]) + size), 1e-7);
}

static void scale_e(toylc_params *p, const toylc_params *unit, double lam)
{
    *p = *unit;
    for (int k = 0; k < 3; ++k) p->E[k] *= lam;
}
static void scale_b(toylc_params *p, const toylc_params *unit, double lam)
{
    *p = *unit;
    for (int k = 0; k < 3; ++k) p->b[k] *= lam;
}

static void test_slater_cusp_deltas(void)
{
    printf("Slater point-nucleus perturbations at the nuclei\n");
    toylc_params base, full;
    toylc_state d, f, b;
    double est;
    /* 1. base.smooth = 0, full.smooth > 0 at c = inf and finite c */
    toylc_preset("base-slater", &base);
    base.smooth[1] = 0.2;
    full = base;
    full.smooth[0] = 0.2;
    int sd = toylc_build_delta(&full, &base, &d);
    int sf = toylc_build(&full, &f), sb = toylc_build(&base, &b);
    if (sf == TOYLC_ENORM) sf = toylc_normalize_numeric(&f, 28, &est);
    if (sb == TOYLC_ENORM) sb = toylc_normalize_numeric(&b, 28, &est);
    toylc_point dp, fp, bp;
    toylc_jet_out dj, fj;
    int e0 = toylc_eval(&d, base.X[0], 0, &dp), je0 = toylc_eval_jet(&d, base.X[0], 0, &dj);
    toylc_eval(&f, base.X[0], 0, &fp);
    toylc_eval(&b, base.X[0], 0, &bp);
    int ec = 1;
    for (int ord = 1; ord <= 3; ++ord) ec &= toylc_eval(&d, base.X[0], ord, &dp) == TOYLC_ECUSP;
    for (int ord = 1; ord <= 6; ++ord) ec &= toylc_eval_jet(&d, base.X[0], ord, &fj) == TOYLC_ECUSP;
    toylc_eval(&d, base.X[0], 0, &dp);
    check_true("base.smooth = 0, full.smooth > 0, c = inf: order 0 OK and finite, orders >= 1 TOYLC_ECUSP",
               sd == TOYLC_OK && sf == TOYLC_OK && sb == TOYLC_OK && e0 == TOYLC_OK && je0 == TOYLC_OK &&
                   isfinite(dp.J0) && isfinite(dp.dJ0) && isfinite(dj.J0[0]) && isfinite(dj.dJ0[0]) && ec);
    check_le("  order 0 J0 and dJ0 at X[0] match full and full - base",
             fabs(dp.J0 - fp.J0) / fp.J0 + fabs(dp.dJ0 - (fp.J0 - bp.J0)) / fabs(fp.J0 - bp.J0), 1e-12);
    int x1_ok = toylc_eval(&d, base.X[1], 3, &dp) == TOYLC_OK && isfinite(dp.J0) && isfinite(dp.dJ0) && isfinite(dp.T[0]);
    check_true("  at the smoothed nucleus X[1], order 3 returns TOYLC_OK", x1_ok);
    base.c = full.c = TOYLC_C_LIGHT;
    sd = toylc_build_delta(&full, &base, &d);
    ec = sd == TOYLC_OK;
    for (int ord = 0; ord <= 3; ++ord) ec &= toylc_eval(&d, base.X[0], ord, &dp) == TOYLC_ECUSP;
    for (int ord = 0; ord <= 6; ++ord) ec &= toylc_eval_jet(&d, base.X[0], ord, &dj) == TOYLC_ECUSP;
    check_true("base.smooth = 0, full.smooth > 0, finite c: all orders at X[0] return TOYLC_ECUSP", ec);

    /* 2. dzeta != 0 on a point nucleus at c = inf */
    toylc_preset("base-slater", &base);
    full = base;
    full.rad[0][0].expo = 1.25;
    sd = toylc_build_delta(&full, &base, &d);
    sf = toylc_build(&full, &f);
    if (sf == TOYLC_ENORM) sf = toylc_normalize_numeric(&f, 28, &est);
    sb = toylc_build(&base, &b);
    e0 = toylc_eval(&d, base.X[0], 0, &dp);
    je0 = toylc_eval_jet(&d, base.X[0], 0, &dj);
    toylc_eval(&f, base.X[0], 0, &fp);
    toylc_eval(&b, base.X[0], 0, &bp);
    ec = toylc_eval(&d, base.X[0], 1, &dp) == TOYLC_ECUSP && toylc_eval_jet(&d, base.X[0], 1, &fj) == TOYLC_ECUSP;
    toylc_eval(&d, base.X[0], 0, &dp);
    check_true("dzeta != 0 on point nucleus, c = inf: order 0 OK and finite, order >= 1 TOYLC_ECUSP",
               sd == TOYLC_OK && sf == TOYLC_OK && sb == TOYLC_OK && e0 == TOYLC_OK && je0 == TOYLC_OK &&
                   isfinite(dp.J0) && isfinite(dp.dJ0) && isfinite(dj.J0[0]) && isfinite(dj.dJ0[0]) && ec);
    check_le("  dzeta != 0 order 0 J0 and dJ0 at X[0] match full and full - base",
             fabs(dp.J0 - fp.J0) / fp.J0 + fabs(dp.dJ0 - (fp.J0 - bp.J0)) / fabs(fp.J0 - bp.J0), 1e-12);

    /* 3. base.smooth > 0, full.smooth = 0 at finite c and c = inf */
    toylc_preset("base-slater", &base);
    base.c = TOYLC_C_LIGHT;
    base.smooth[0] = base.smooth[1] = 0.2;
    full = base;
    full.smooth[0] = 0.0;
    sd = toylc_build_delta(&full, &base, &d);
    ec = sd == TOYLC_OK;
    for (int ord = 0; ord <= 3; ++ord) ec &= toylc_eval(&d, base.X[0], ord, &dp) == TOYLC_ECUSP;
    for (int ord = 0; ord <= 6; ++ord) ec &= toylc_eval_jet(&d, base.X[0], ord, &dj) == TOYLC_ECUSP;
    check_true("base.smooth > 0, full.smooth = 0, finite c: orders 0..3 and 0..6 return TOYLC_ECUSP", ec);
    base.c = full.c = HUGE_VAL;
    sd = toylc_build_delta(&full, &base, &d);
    sf = toylc_build(&full, &f);
    if (sf == TOYLC_ENORM) sf = toylc_normalize_numeric(&f, 28, &est);
    sb = toylc_build(&base, &b);
    if (sb == TOYLC_ENORM) sb = toylc_normalize_numeric(&b, 28, &est);
    e0 = toylc_eval(&d, base.X[0], 0, &dp);
    je0 = toylc_eval_jet(&d, base.X[0], 0, &dj);
    toylc_eval(&f, base.X[0], 0, &fp);
    toylc_eval(&b, base.X[0], 0, &bp);
    ec = 1;
    for (int ord = 1; ord <= 3; ++ord) ec &= toylc_eval(&d, base.X[0], ord, &dp) == TOYLC_ECUSP;
    for (int ord = 1; ord <= 6; ++ord) ec &= toylc_eval_jet(&d, base.X[0], ord, &fj) == TOYLC_ECUSP;
    toylc_eval(&d, base.X[0], 0, &dp);
    check_true("base.smooth > 0, full.smooth = 0, c = inf: order 0 OK and finite, orders >= 1 TOYLC_ECUSP",
               sd == TOYLC_OK && sf == TOYLC_OK && sb == TOYLC_OK && e0 == TOYLC_OK && je0 == TOYLC_OK &&
                   isfinite(dp.J0) && isfinite(dp.dJ0) && ec);
    check_le("  order 0 J0 and dJ0 at X[0] match full and full - base",
             fabs(dp.J0 - fp.J0) / fp.J0 + fabs(dp.dJ0 - (fp.J0 - bp.J0)) / fabs(fp.J0 - bp.J0), 1e-12);

    /* 4. 0 < full.a < 1e-8 * base.a where a^2 + da2 rounds negative */
    toylc_preset("base-slater", &base);
    base.smooth[0] = 1.0 - ldexp(1.0, -35);
    base.smooth[1] = 0.2;
    full = base;
    full.smooth[0] = ldexp(1.0, -34) - 3.0 * ldexp(1.0, -55);
    sd = toylc_build_delta(&full, &base, &d);
    toylc_prim pf;
    toylc_prim_full(&d.prim[0], &pf);
    double near_x[3] = {base.X[0][0] + 1e-10, base.X[0][1], base.X[0][2]};
    int no_nan = sd == TOYLC_OK && isfinite(pf.a) && pf.a >= 0.0;
    for (int ord = 0; ord <= 3; ++ord) {
        int s1 = toylc_eval(&d, base.X[0], ord, &dp);
        if (s1 == TOYLC_OK) no_nan &= isfinite(dp.J0) && isfinite(dp.dJ0);
        else no_nan &= s1 == TOYLC_ECUSP;
        int s2 = toylc_eval(&d, near_x, ord, &dp);
        no_nan &= s2 == TOYLC_OK && isfinite(dp.J0) && isfinite(dp.dJ0);
    }
    for (int ord = 0; ord <= 6; ++ord) {
        int s1 = toylc_eval_jet(&d, base.X[0], ord, &dj);
        if (s1 == TOYLC_OK) no_nan &= isfinite(dj.J0[0]) && isfinite(dj.dJ0[0]);
        else no_nan &= s1 == TOYLC_ECUSP;
        int s2 = toylc_eval_jet(&d, near_x, ord, &dj);
        no_nan &= s2 == TOYLC_OK && isfinite(dj.J0[0]) && isfinite(dj.dJ0[0]);
    }
    check_true("0 < full.a < 1e-8 * base.a (negative a^2 + da2 rounding): prim_full finite and no OK with NaN", no_nan);
}

static void test_error_unchanged(void)
{
    printf("state unchanged on mid-build and delta-build errors\n");
    toylc_params p, base, full;
    toylc_state s, orig;
    toylc_preset("gatea-gauss", &p);
    check_true("seed state builds", toylc_build(&p, &s) == TOYLC_OK);
    orig = s;

    /* toylc_build_delta: coincident nuclei fail at quadrature after matching primitives and sources */
    toylc_params_default(&base);
    base.X[0][2] = 0.0;
    base.X[1][2] = 0.0;
    full = base;
    full.E[2] = 0.05;
    full.e_polar = 1.0;
    int st1 = toylc_build_delta(&full, &base, &s);
    int keep1 = memcmp(&s, &orig, sizeof s) == 0;

    /* toylc_build_delta: switching off a distortion primitive or nuclear source */
    toylc_preset("base-gauss", &base);
    full = base;
    base.quad[0] = 0.1;
    base.quad_axis[0][2] = 1.0;
    int st2 = toylc_build_delta(&full, &base, &s);
    int keep2 = memcmp(&s, &orig, sizeof s) == 0;

    toylc_preset("base-gauss", &base);
    base.hf_moment[0][2] = 1.0;
    base.vp_smooth = 0.2;
    full = base;
    full.hf_moment[0][2] = 0.0;
    int st3 = toylc_build_delta(&full, &base, &s);
    int keep3 = memcmp(&s, &orig, sizeof s) == 0;
    check_true("toylc_build_delta leaves *s unchanged on post-mutation errors",
               st1 == TOYLC_EINVAL && keep1 && st2 == TOYLC_EINVAL && keep2 && st3 == TOYLC_EINVAL && keep3);

    /* toylc_build: mid-build errors (over-tilted Slater, vp_smooth = 0 source, negative Slater b_dia) */
    toylc_preset("base-slater", &p);
    p.E[2] = 1.0;
    p.e_polar = 0.95;
    int b1 = toylc_build(&p, &s);
    int kb1 = memcmp(&s, &orig, sizeof s) == 0;

    toylc_preset("base-gauss", &p);
    p.hf_moment[0][2] = 1.0;
    p.vp_smooth = 0.0;
    int b2 = toylc_build(&p, &s);
    int kb2 = memcmp(&s, &orig, sizeof s) == 0;

    toylc_preset("base-slater", &p);
    p.b[2] = 0.2;
    p.b_dia = -1.0;
    int b3 = toylc_build(&p, &s);
    int kb3 = memcmp(&s, &orig, sizeof s) == 0;
    check_true("toylc_build leaves *s unchanged on mid-build errors",
               b1 == TOYLC_EINVAL && kb1 && b2 == TOYLC_EINVAL && kb2 && b3 == TOYLC_EINVAL && kb3);
}

static void test_neg_zero(void)
{
    printf("signed zeros in toylc_build_delta\n");
    toylc_params base, full;
    toylc_preset("base-gauss", &base);
    base.X[0][0] = 0.0;
    base.X[0][1] = 0.0;
    base.E[0] = 0.0;
    base.E[2] = 0.05;
    base.nl2 = 0.2;
    base.hf_moment[0][2] = 1.0;
    base.vp_smooth = 0.2;
    full = base;
    full.X[0][0] = -0.0;
    full.X[1][1] = -0.0;
    full.E[0] = -0.0;
    full.hf_moment[0][2] = 2.0;
    toylc_state d;
    check_true("-0.0 and +0.0 coordinates and prefactors match in toylc_build_delta",
               signbit(full.X[0][0]) != signbit(base.X[0][0]) && toylc_build_delta(&full, &base, &d) == TOYLC_OK);
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    toylc_params p, q;
    test_hf();
    /* electric field on Gaussians (closed-form states) */
    toylc_preset("e-gauss", &p);
    q = p;
    q.E[0] = q.E[1] = q.E[2] = 0.0;
    compare("electric field, Gaussian pair", &p, &q, 0, 1e-13);
    /* electric field on the contracted pair with the hyperfine dial in the base */
    state_gauss_contracted(&p);
    p.E[0] = 0.05; p.E[1] = -0.04; p.E[2] = 0.08;
    p.e_polar = 1.3;
    p.e_transfer = 0.7;
    q = p;
    q.E[0] = q.E[1] = q.E[2] = 0.0;
    compare("electric field on contracted Gaussians with the hyperfine dial in the base", &p, &q, 0, 1e-12);
    /* magnetic field, large, with spin: London phases, diamagnetic contraction, vector potential */
    state_gauss_contracted(&p);
    p.b[0] = 0.3; p.b[1] = -0.4; p.b[2] = 0.5;
    p.b_origin[0] = 0.2;
    p.b_dia = 1.0;
    q = p;
    q.b[0] = q.b[1] = q.b[2] = 0.0;
    compare("magnetic field on contracted Gaussians, c = 3", &p, &q, 0, 1e-12);
    /* the speed of light as the perturbation (the Dirac term): from c = inf to c = 3 */
    state_gauss_contracted(&p);
    q = p;
    q.c = HUGE_VAL;
    compare("small component as the perturbation", &p, &q, 0, 1e-12);
    /* finite nuclear size as the perturbation: Slater smoothing from 0.1 to 0.3, c = 3 */
    state_slater_spin(&p, 0.3, 3.0);
    q = p;
    q.smooth[0] = q.smooth[1] = 0.1;
    compare("finite nuclear size on smoothed Slaters (normalised by quadrature)", &p, &q, 1, 1e-12);
    /* both fields at once */
    toylc_preset("e-gauss", &p);
    p.b[1] = 0.2;
    p.b_dia = 1.0;
    q = p;
    q.E[0] = q.E[1] = q.E[2] = q.b[1] = 0.0;
    compare("electric and magnetic fields together", &p, &q, 0, 1e-13);
    /* no cancellation at tiny couplings */
    printf("tiny couplings\n");
    toylc_preset("e-gauss", &p);
    q = p;
    q.E[0] = q.E[1] = q.E[2] = 0.0;
    tiny("electric field", &p, &q, scale_e);
    state_gauss_contracted(&p);
    p.b[0] = 0.3; p.b[1] = -0.4; p.b[2] = 0.5;
    p.b_dia = 1.0;
    q = p;
    q.b[0] = q.b[1] = q.b[2] = 0.0;
    tiny("magnetic field, spin-polarised", &p, &q, scale_b);
    test_slater_cusp_deltas();
    test_error_unchanged();
    test_neg_zero();
    return check_report("test_delta");
}
