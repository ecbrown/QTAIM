/*
 * test_dials.c -- the small dials, each with its null test and an exact value or identity.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "check.h"
#include "quad.h"
#include "toylc.h"

#define PI 3.14159265358979323846

/* K_n(x) = int_0^inf exp(-x cosh t) cosh(n t) dt by the trapezoidal rule (double exponential decay) */
static double bessel_k(int n, double x)
{
    const double h = 1.0 / 32.0;
    double s = 0.5 * exp(-x);
    for (int k = 1; k < 4000; ++k) {
        double t = k * h, e = x * cosh(t);
        if (e > 745.0) break;
        s += exp(-e) * cosh(n * t);
    }
    return s * h;
}

/* one smoothed Slater at the origin, c = inf */
static void one_slater(toylc_params *p, double zeta, double a)
{
    toylc_params_default(p);
    p->c = HUGE_VAL;
    p->n_rad[1] = 0;
    p->X[0][2] = 0.0;
    p->rad[0][0] = (toylc_radial){TOYLC_SLATER, zeta, 1.0};
    p->smooth[0] = a;
}

static double norm_of(const toylc_params *p, int *status)
{
    toylc_state s;
    int st = toylc_build(p, &s);
    if (st == TOYLC_ENORM) {
        double est;
        st = toylc_normalize_numeric(&s, 32, &est);
    }
    *status = st;
    return s.N0 + s.dN;
}

static void test_finite_size(void)
{
    printf("\n== finite nuclear size: the smoothing length of a Slater function\n");
    double zeta = 1.0, e = 0.0, v0 = 0.0, g0 = 0.0;
    int bad = 0;
    const double a[3] = {0.5, 0.05, 1.0};
    for (int k = 0; k < 3; ++k) {
        toylc_params p;
        one_slater(&p, zeta, a[k]);
        int st;
        double N = norm_of(&p, &st);
        bad |= st != TOYLC_OK;
        double x = 2.0 * zeta * a[k], k2 = bessel_k(2, x);
        double want = 4.0 * PI * a[k] * a[k] * k2 / (2.0 * zeta);
        e = fmax(e, fabs(N / want - 1.0));
        toylc_state s;
        toylc_build(&p, &s);
        toylc_set_norm(&s, N, 0.0);
        toylc_point pt;
        double r[3] = {0.0, 0.0, 0.0};
        int se = toylc_eval(&s, r, 1, &pt);
        v0 = fmax(v0, se == TOYLC_OK ? fabs(pt.J0 / (exp(-2.0 * zeta * a[k]) / N) - 1.0) : 1.0);
        g0 = fmax(g0, fabs(pt.g[0]) + fabs(pt.g[1]) + fabs(pt.g[2]));
    }
    check_true("smoothed states normalise", !bad);
    check_le("normalisation = 4 pi a^2 K_2(2 zeta a) / (2 zeta) (a = 0.05, 0.5, 1)", e, 1e-12);
    check_le("J0 at the nucleus = exp(-2 zeta a) / N", v0, 1e-13);
    check_le("and its gradient there vanishes", g0, 1e-13);
    /* scaling at zeta = 1: the series of K_2 gives (N(a) - N(0)) / (-pi a^2) = 1 + a^2 (ln a + gamma - 3/4) + ... */
    double d[2], series = 0.0;
    const double small[2] = {1e-2, 1e-3};
    for (int k = 0; k < 2; ++k) {
        toylc_params p;
        one_slater(&p, zeta, small[k]);
        int st;
        double a2 = small[k] * small[k];
        d[k] = (norm_of(&p, &st) - PI) / (-PI * a2);
        if (k) series = fabs(d[k] - 1.0 - a2 * (log(small[k]) + 0.57721566490153286 - 0.75));
    }
    printf("  (N(a) - N(0)) / (-pi a^2) at a = 1e-2, 1e-3: %.8f %.8f\n", d[0], d[1]);
    check_le("scaling: N(a) - N(0) = -pi a^2 (1 + a^2 (ln a + gamma - 3/4)) at a = 1e-3", series, 1e-8);
    /* Gaussians have no cusp: the length changes nothing */
    toylc_params p, q;
    toylc_preset("gatea-gauss-tilted", &p);
    q = p;
    q.smooth[0] = 0.3;
    q.smooth[1] = 0.1;
    toylc_state s, t;
    toylc_build(&p, &s);
    toylc_build(&q, &t);
    double r[3] = {0.3, -0.2, 0.7};
    toylc_point x, y;
    toylc_eval(&s, r, 3, &x);
    toylc_eval(&t, r, 3, &y);
    check_true("null: Gaussian functions are unchanged, bit for bit",
               x.J0 == y.J0 && x.g[1] == y.g[1] && x.T[9] == y.T[9] && x.dJ0 == y.dJ0);
}

/* one Gaussian at the origin */
static void one_gauss(toylc_params *p, double alpha, double c)
{
    toylc_params_default(p);
    p->c = c;
    p->n_rad[1] = 0;
    p->X[0][2] = 0.0;
    p->rad[0][0] = (toylc_radial){TOYLC_GAUSS, alpha, 1.0};
}

static double norm_total(const toylc_params *p)
{
    toylc_state s;
    return toylc_build(p, &s) == TOYLC_OK ? s.N0 + s.dN : NAN;
}

/* dJ0 of the dial in full designated against base, summed over the six points +-r e_k, times N / N0: where the
 * first-order terms cancel, this is exactly second order */
static double octahedron_change(const toylc_params *full, const toylc_params *base, double r)
{
    toylc_state s;
    if (toylc_build_delta(full, base, &s) != TOYLC_OK) return NAN;
    double sum = 0.0;
    for (int k = 0; k < 3; ++k)
        for (int sg = -1; sg <= 1; sg += 2) {
            double x[3] = {0.0, 0.0, 0.0};
            x[k] = sg * r;
            toylc_point pt;
            toylc_eval(&s, x, 0, &pt);
            sum += pt.dJ0;
        }
    return sum * (s.N0 + s.dN) / s.N0;
}

typedef struct { const toylc_state *s; } dctx;
static void fun_qzz(void *vc, const double r[3], double u, double sd, double *v)
{
    (void)u;
    (void)sd;
    toylc_point pt;
    toylc_eval(((dctx *)vc)->s, r, 0, &pt);
    v[0] = pt.dJ0 * (3.0 * r[2] * r[2] - r[0] * r[0] - r[1] * r[1] - r[2] * r[2]);
}

static void test_quadrupole(void)
{
    printf("\n== nuclear quadrupole: (1 + q (3 (n . d)^2 - d^2)) on a nucleus' functions\n");
    toylc_params p, q;
    toylc_preset("gatea-gauss-tilted", &p);
    q = p;
    q.quad_axis[0][0] = q.quad_axis[1][1] = 1.0;
    toylc_state s, t;
    toylc_build(&p, &s);
    toylc_build(&q, &t);
    check_true("null: zero strength adds nothing", s.n_prim == t.n_prim && memcmp(s.prim, t.prim, sizeof s.prim) == 0 && s.N0 == t.N0);
    const double alpha = 0.8, sg2 = 1.0 / (4.0 * alpha), cs[2] = {HUGE_VAL, 3.0};
    double norm = 0.0, ratio = 0.0;
    for (int m = 0; m < 2; ++m) {
        toylc_params base;
        one_gauss(&base, alpha, cs[m]);
        if (m == 0) {
            toylc_params full = base;
            full.quad[0] = 0.1;
            full.quad_axis[0][0] = full.quad_axis[0][1] = full.quad_axis[0][2] = 1.0;
            norm = fabs((norm_total(&full) / norm_total(&base) - 1.0) / (12.0 * sg2 * sg2 * 0.01) - 1.0);
        }
        /* three orthogonal axes cancel at first order */
        double s_eps[2];
        for (int k = 0; k < 2; ++k) {
            double eps = k ? 1e-4 : 1e-3;
            s_eps[k] = 0.0;
            for (int a = 0; a < 3; ++a) {
                toylc_params full = base;
                full.quad[0] = eps;
                full.quad_axis[0][a] = 1.0;
                s_eps[k] += octahedron_change(&full, &base, 0.9);
            }
        }
        ratio = fmax(ratio, fabs(s_eps[0] / s_eps[1] / 100.0 - 1.0));
    }
    check_le("norm change is second order: N / N0 - 1 = 12 sigma^4 q^2 (closed form)", norm, 1e-12);
    check_le("three orthogonal axes cancel at first order (c = inf and c = 3): |S(1e-3) / S(1e-4) / 100 - 1|", ratio, 1e-9);
    /* first order: the density's quadrupole <3 z^2 - r^2> changes by 24 sigma^4 q for the axis along z */
    toylc_params base, full;
    one_gauss(&base, alpha, HUGE_VAL);
    full = base;
    full.quad[0] = 1e-7;
    full.quad_axis[0][2] = 1.0;
    toylc_state d;
    toylc_build_delta(&full, &base, &d);
    qframe f;
    double A[3] = {0, 0, -1}, B[3] = {0, 0, 1}, out;
    qframe_make(&f, A, B);
    dctx c = {&d};
    quad_cyl(&f, -7.0, 7.0, 10, 6.0, 6, 4, 20, fun_qzz, &c, 1, &out);
    check_le("first order: d <3 z^2 - r^2> = 24 sigma^4 q", fabs(out / (24.0 * sg2 * sg2 * 1e-7) - 1.0), 1e-6);
}

static void test_spin_dipolar(void)
{
    printf("\n== spin-dipolar hyperfine: (1 + k sum sigma_k (3 d_k (m . d) - m_k d^2)) on a nucleus' functions\n");
    const double alpha = 0.7, sg2 = 1.0 / (4.0 * alpha);
    toylc_params base, full;
    one_gauss(&base, alpha, HUGE_VAL);
    full = base;
    full.dip[0] = 0.1;
    full.dip_moment[0][2] = 1.0;
    double norm = fabs((norm_total(&full) / norm_total(&base) - 1.0) / (30.0 * sg2 * sg2 * 0.01) - 1.0);
    check_le("norm change is second order: N / N0 - 1 = 30 sigma^4 k^2 (closed form, spin along the moment)", norm, 1e-12);
    double s[2];
    for (int k = 0; k < 2; ++k) {
        full.dip[0] = k ? 1e-4 : 1e-3;
        full.dip_moment[0][0] = 0.4;
        full.dip_moment[0][1] = -0.7;
        s[k] = octahedron_change(&full, &base, 1.1);
    }
    check_le("its angular average vanishes at first order (octahedron): |S(1e-3) / S(1e-4) / 100 - 1|", fabs(s[0] / s[1] / 100.0 - 1.0), 1e-9);
    /* time reversal (spin and moment reversed) and parity about the nucleus */
    toylc_params p, t;
    toylc_preset("base-gauss", &p);
    p.c = 5.0;
    p.chi_re[0] = 0.8; p.chi_im[0] = 0.1; p.chi_re[1] = -0.35; p.chi_im[1] = 0.47;
    p.dip[0] = 0.05; p.dip[1] = -0.03;
    p.dip_moment[0][0] = 0.3; p.dip_moment[0][2] = 0.9; p.dip_moment[1][1] = -1.0;
    p.quad[1] = 0.04; p.quad_axis[1][0] = 1.0; p.quad_axis[1][2] = 2.0;
    t = p;
    t.chi_re[0] = -p.chi_re[1]; t.chi_im[0] = p.chi_im[1];
    t.chi_re[1] = p.chi_re[0]; t.chi_im[1] = -p.chi_im[0];
    for (int n = 0; n < 2; ++n)
        for (int k = 0; k < 3; ++k) t.dip_moment[n][k] = -p.dip_moment[n][k];
    toylc_params q = p;
    for (int n = 0; n < 2; ++n)
        for (int k = 0; k < 3; ++k) q.X[n][k] = -p.X[n][k];
    toylc_state a, b, c;
    int st = toylc_build(&p, &a) | toylc_build(&t, &b) | toylc_build(&q, &c);
    double tim = st ? 1.0 : 0.0, par = tim, jrev = 0.0, size = 0.0;
    const double pts[3][3] = {{0.3, -0.2, 0.5}, {-0.8, 0.4, -1.1}, {0.6, 0.9, 1.4}};
    for (int k = 0; k < 3; ++k) {
        toylc_point x, y, z;
        double m[3] = {-pts[k][0], -pts[k][1], -pts[k][2]};
        toylc_eval(&a, pts[k], 1, &x);
        toylc_eval(&b, pts[k], 1, &y);
        toylc_eval(&c, m, 1, &z);
        tim = fmax(tim, fabs(x.J0 / y.J0 - 1.0));
        par = fmax(par, fabs(x.J0 / z.J0 - 1.0));
        for (int i = 0; i < 3; ++i) {
            jrev = fmax(jrev, fabs(x.j[i] + y.j[i]));
            size = fmax(size, fabs(x.j[i]));
        }
    }
    check_le("time reversal (spin and moments reversed): J0 unchanged (with the quadrupole)", tim, 1e-13);
    check_le("and j reversed (relative)", jrev / size, 1e-13);
    check_le("parity: J0 mirrored", par, 1e-13);
    /* designated as the perturbation: dJ0 against the difference of two states */
    toylc_params off = p;
    off.dip[0] = off.dip[1] = off.quad[1] = 0.0;
    toylc_state d, e, f;
    st = toylc_build_delta(&p, &off, &d) | toylc_build(&p, &e) | toylc_build(&off, &f);
    toylc_set_norm(&d, 1.0, 0.0);
    toylc_set_norm(&e, 1.0, 0.0);
    toylc_set_norm(&f, 1.0, 0.0);
    double dd = st ? 1.0 : 0.0;
    for (int k = 0; k < 3; ++k) {
        toylc_point x, y, z;
        toylc_eval(&d, pts[k], 1, &x);
        toylc_eval(&e, pts[k], 1, &y);
        toylc_eval(&f, pts[k], 1, &z);
        dd = fmax(dd, fabs(x.dJ0 - (y.J0 - z.J0)) / z.J0 + fabs(x.dg[1] - (y.g[1] - z.g[1])) / z.J0);
    }
    check_le("designated as the perturbation: dJ0 and its gradient vs two states", dd, 1e-13);
}

typedef struct { const toylc_state *s; int k; } kctx;
static void fun_dipole(void *vc, const double r[3], double u, double sd, double *v)
{
    (void)u;
    (void)sd;
    toylc_point pt;
    toylc_eval(((kctx *)vc)->s, r, 0, &pt);
    for (int i = 0; i < 3; ++i) v[i] = pt.J0 * r[i];
}
static void dipole_of(const toylc_params *p, double out[3])
{
    toylc_state s;
    toylc_build(p, &s);
    qframe f;
    double A[3] = {0, 0, -1}, B[3] = {0, 0, 1};
    qframe_make(&f, A, B);
    kctx c = {&s, 0};
    quad_cyl(&f, -7.0, 7.0, 10, 6.5, 6, 12, 20, fun_dipole, &c, 3, out);
}

static void test_nonlinear_magneto(void)
{
    printf("\n== nonlinear electric and magneto-optic multipliers\n");
    toylc_params p, q;
    toylc_preset("b-gauss", &p);
    q = p;
    q.nl2 = 0.3;
    q.nl3 = -0.2;
    q.mo_spin = 0.5;
    q.mo_phase = 0.4;
    toylc_state s, t;
    toylc_build(&p, &s);
    toylc_build(&q, &t);
    check_true("null: without an electric field nothing is added", s.n_prim == t.n_prim && memcmp(s.prim, t.prim, sizeof s.prim) == 0);
    const double alpha = 0.9, E[3] = {0.3, -0.2, 0.5};
    double e2 = E[0] * E[0] + E[1] * E[1] + E[2] * E[2];
    toylc_params one;
    one_gauss(&one, alpha, HUGE_VAL);
    memcpy(one.E, E, sizeof one.E);
    /* quadratic: parity keeps the density even, so no dipole at any strength; cubic: a dipole at first order */
    toylc_params n2 = one, n3 = one;
    n2.nl2 = 0.4;
    n3.nl3 = 1e-6;
    double d2[3], d3[3];
    dipole_of(&n2, d2);
    dipole_of(&n3, d3);
    double even = fabs(d2[0]) + fabs(d2[1]) + fabs(d2[2]), cube = 0.0;
    for (int i = 0; i < 3; ++i) cube = fmax(cube, fabs(d3[i] / (0.375 * e2 * E[i] * 1e-6 / (alpha * alpha)) - 1.0));
    check_le("(E . d)^2 leaves the dipole zero", even, 1e-13);
    check_le("(E . d)^3: dipole = (3/8) nl3 |E|^2 E / alpha^2 at first order", cube, 1e-5);
    /* magneto-optic spin term, spin along b: (1 + g |b| (E . d))^2 exactly at c = inf */
    toylc_params m = one;
    m.b[0] = 0.2;
    m.b[1] = -0.4;
    m.b[2] = 0.6;
    double bn = sqrt(0.2 * 0.2 + 0.4 * 0.4 + 0.6 * 0.6);
    /* spin along b: chi = (cos(th/2), e^(i ph) sin(th/2)) */
    double th = acos(m.b[2] / bn), ph = atan2(m.b[1], m.b[0]);
    m.chi_re[0] = cos(0.5 * th);
    m.chi_re[1] = sin(0.5 * th) * cos(ph);
    m.chi_im[1] = sin(0.5 * th) * sin(ph);
    m.mo_spin = 0.7;
    toylc_state ms, m0;
    toylc_build(&m, &ms);
    toylc_params nomo = m;
    nomo.mo_spin = 0.0;
    toylc_build(&nomo, &m0);
    double spin = 0.0;
    const double pts[3][3] = {{0.3, -0.2, 0.5}, {-0.8, 0.4, -0.3}, {0.6, 0.9, 0.4}};
    for (int k = 0; k < 3; ++k) {
        toylc_point x, y;
        toylc_eval(&ms, pts[k], 0, &x);
        toylc_eval(&m0, pts[k], 0, &y);
        double Ed = E[0] * pts[k][0] + E[1] * pts[k][1] + E[2] * pts[k][2], f = 1.0 + 0.7 * bn * Ed;
        spin = fmax(spin, fabs(x.J0 * (ms.N0 + ms.dN) / (y.J0 * (m0.N0 + m0.dN)) / (f * f) - 1.0));
    }
    check_le("(E . d)(b . sigma), spin along b: the density times (1 + g |b| E . d)^2", spin, 1e-13);
    /* the phase term: with the spin along E x b, u . n - a . n = g |E x b| / (1 + g^2 (E x b . d)^2), n = unit E x b */
    double w[3] = {E[1] * m.b[2] - E[2] * m.b[1], E[2] * m.b[0] - E[0] * m.b[2], E[0] * m.b[1] - E[1] * m.b[0]};
    double wn = sqrt(w[0] * w[0] + w[1] * w[1] + w[2] * w[2]);
    toylc_params ph2 = m;
    ph2.mo_spin = 0.0;
    ph2.mo_phase = 0.8;
    th = acos(w[2] / wn);
    ph = atan2(w[1], w[0]);
    ph2.chi_re[0] = cos(0.5 * th);
    ph2.chi_re[1] = sin(0.5 * th) * cos(ph);
    ph2.chi_im[1] = sin(0.5 * th) * sin(ph);
    toylc_state hs;
    toylc_build(&ph2, &hs);
    double cur = 0.0, first[2] = {0.0, 0.0};
    for (int k = 0; k < 3; ++k) {
        const double *r = pts[k];
        toylc_point x;
        toylc_eval(&hs, r, 0, &x);
        double a[3] = {0.5 * (m.b[1] * r[2] - m.b[2] * r[1]), 0.5 * (m.b[2] * r[0] - m.b[0] * r[2]),
                       0.5 * (m.b[0] * r[1] - m.b[1] * r[0])};
        double un = 0.0, an = 0.0, wd = 0.0;
        for (int i = 0; i < 3; ++i) {
            un += x.j[i] / x.J0 * w[i] / wn;
            an += a[i] * w[i] / wn;
            wd += w[i] * r[i];
        }
        cur = fmax(cur, fabs((un - an) / (0.8 * wn / (1.0 + 0.64 * wd * wd)) - 1.0));
    }
    check_le("i (E x b) . d, spin along n = unit E x b: (u - a) . n = g |E x b| / (1 + g^2 (E x b . d)^2)", cur, 1e-12);
    for (int k = 0; k < 2; ++k) {
        toylc_params h = ph2;
        h.mo_phase = k ? 1e-4 : 1e-3;
        toylc_params z = ph2;
        z.mo_phase = 0.0;
        toylc_state d;
        toylc_build_delta(&h, &z, &d);
        toylc_point x;
        toylc_eval(&d, pts[0], 0, &x);
        first[k] = x.dJ0 * (d.N0 + d.dN) / d.N0;
    }
    /* |1 + i g w . d|^2 = 1 + g^2 (w . d)^2, and N changes at order g^2 too */
    check_le("its density change is second order: |S(1e-3) / S(1e-4) / 100 - 1|, S = dJ0 N / N0",
             fabs(first[0] / first[1] / 100.0 - 1.0), 1e-9);
    /* parity and time reversal with everything on */
    toylc_preset("b-gauss", &p);
    p.c = 4.0;
    p.chi_re[0] = 0.8; p.chi_im[0] = 0.1; p.chi_re[1] = -0.35; p.chi_im[1] = 0.47;
    memcpy(p.E, E, sizeof p.E);
    p.nl2 = 0.2; p.nl3 = 0.1; p.mo_spin = 0.3; p.mo_phase = -0.25;
    toylc_params tr = p, pa = p;
    tr.chi_re[0] = -p.chi_re[1]; tr.chi_im[0] = p.chi_im[1];
    tr.chi_re[1] = p.chi_re[0]; tr.chi_im[1] = -p.chi_im[0];
    for (int i = 0; i < 3; ++i) {
        tr.b[i] = -p.b[i];
        pa.X[0][i] = -p.X[0][i];
        pa.X[1][i] = -p.X[1][i];
        pa.E[i] = -p.E[i];
        pa.b_origin[i] = -p.b_origin[i];
    }
    toylc_state a, b2, c;
    int st = toylc_build(&p, &a) | toylc_build(&tr, &b2) | toylc_build(&pa, &c);
    double tim = st ? 1.0 : 0.0, par = tim, jr = 0.0, size = 0.0;
    for (int k = 0; k < 3; ++k) {
        double mr[3] = {-pts[k][0], -pts[k][1], -pts[k][2]};
        toylc_point x, y, z;
        toylc_eval(&a, pts[k], 0, &x);
        toylc_eval(&b2, pts[k], 0, &y);
        toylc_eval(&c, mr, 0, &z);
        tim = fmax(tim, fabs(x.J0 / y.J0 - 1.0));
        par = fmax(par, fabs(x.J0 / z.J0 - 1.0));
        for (int i = 0; i < 3; ++i) {
            jr = fmax(jr, fabs(x.j[i] + y.j[i]));
            size = fmax(size, fabs(x.j[i]));
        }
    }
    check_le("time reversal: J0 unchanged", tim, 1e-13);
    check_le("and j reversed (relative)", jr / size, 1e-13);
    check_le("parity: J0 mirrored", par, 1e-13);
}

static const double vpts[3][3] = {{0.3, -0.2, 0.5}, {-0.8, 0.4, -1.1}, {0.6, 0.9, 1.4}};

/* the largest difference of J0, grad J0, its Hessian and j between two states, over J0 */
static double apart(const toylc_state *a, const toylc_state *b)
{
    double e = 0.0;
    for (int k = 0; k < 3; ++k) {
        toylc_point x, y;
        toylc_eval(a, vpts[k], 2, &x);
        toylc_eval(b, vpts[k], 2, &y);
        e = fmax(e, fabs(x.J0 - y.J0) / y.J0);
        for (int i = 0; i < 3; ++i) e = fmax(e, (fabs(x.g[i] - y.g[i]) + fabs(x.j[i] - y.j[i])) / y.J0);
        for (int i = 0; i < 6; ++i) e = fmax(e, fabs(x.H[i] - y.H[i]) / y.J0);
    }
    return e;
}

/* time reversal and parity of a state with moving nuclei, moments, rotation and fields */
static void parity_time(const toylc_params *p, const char *what)
{
    toylc_params t = *p, q = *p;
    t.chi_re[0] = -p->chi_re[1]; t.chi_im[0] = p->chi_im[1];
    t.chi_re[1] = p->chi_re[0]; t.chi_im[1] = -p->chi_im[0];
    for (int n = 0; n < 2; ++n) {
        t.w_im[n] = -p->w_im[n];
        for (int i = 0; i < 3; ++i) {
            t.hf_moment[n][i] = -p->hf_moment[n][i];
            t.v_nuc[n][i] = -p->v_nuc[n][i];
            q.X[n][i] = -p->X[n][i];
            q.v_nuc[n][i] = -p->v_nuc[n][i];
        }
    }
    for (int i = 0; i < 3; ++i) {
        t.rot[i] = -p->rot[i];
        t.b[i] = -p->b[i];
        q.b_origin[i] = -p->b_origin[i];
        q.rot_origin[i] = -p->rot_origin[i];
    }
    toylc_state a, b, c;
    toylc_build(p, &a);
    toylc_build(&t, &b);
    toylc_build(&q, &c);
    toylc_set_norm(&a, 1.0, 0.0);
    toylc_set_norm(&b, 1.0, 0.0);
    toylc_set_norm(&c, 1.0, 0.0);
    double tim = 0.0, par = 0.0, jr = 0.0, size = 0.0;
    for (int k = 0; k < 3; ++k) {
        double m[3] = {-vpts[k][0], -vpts[k][1], -vpts[k][2]};
        toylc_point x, y, z;
        toylc_eval(&a, vpts[k], 0, &x);
        toylc_eval(&b, vpts[k], 0, &y);
        toylc_eval(&c, m, 0, &z);
        tim = fmax(tim, fabs(x.J0 / y.J0 - 1.0));
        par = fmax(par, fabs(x.J0 / z.J0 - 1.0));
        for (int i = 0; i < 3; ++i) {
            jr = fmax(jr, fabs(x.j[i] + y.j[i]) + fabs(x.j[i] + z.j[i]));
            size = fmax(size, fabs(x.j[i]));
        }
    }
    char line[128];
    snprintf(line, sizeof line, "%s: time reversal and parity keep J0", what);
    check_le(line, fmax(tim, par), 1e-13);
    snprintf(line, sizeof line, "%s: and reverse j", what);
    check_le(line, jr / size, 1e-12);
}

static void test_rotation(void)
{
    printf("\n== rotation of the molecule\n");
    toylc_params p, rot, mag, both;
    toylc_preset("gatea-gauss-tilted", &p);
    p.c = 20.0;
    p.w_im[1] = 0.3;
    const double W[3] = {0.02, -0.05, 0.03}, O[3] = {0.4, -0.1, 0.2};
    rot = p;
    memcpy(rot.rot, W, sizeof W);
    memcpy(rot.rot_origin, O, sizeof O);
    mag = p;
    for (int i = 0; i < 3; ++i) mag.b[i] = -2.0 * W[i];
    memcpy(mag.b_origin, O, sizeof O);
    both = rot;
    for (int i = 0; i < 3; ++i) both.b[i] = 2.0 * W[i];
    memcpy(both.b_origin, O, sizeof O);
    toylc_state s, r, m, bm;
    int st = toylc_build(&p, &s) | toylc_build(&rot, &r) | toylc_build(&mag, &m) | toylc_build(&both, &bm);
    check_true("states build", st == TOYLC_OK);
    check_true("rotation = the magnetic dial with b = -2 rot, bit for bit", apart(&r, &m) == 0.0 && r.N0 == m.N0);
    check_true("Larmor: a field b = 2 rot cancels the rotation, bit for bit", apart(&bm, &s) == 0.0 && bm.N0 == s.N0);
    toylc_params one;
    one_gauss(&one, 0.8, HUGE_VAL);
    one.X[0][0] = 0.3;
    one.X[0][2] = -0.2;
    toylc_params oner = one;
    memcpy(oner.rot, W, sizeof W);
    memcpy(oner.rot_origin, O, sizeof O);
    toylc_state a, b;
    toylc_build(&one, &a);
    toylc_build(&oner, &b);
    double dens = 0.0, cur = 0.0;
    for (int k = 0; k < 3; ++k) {
        toylc_point x, y;
        toylc_eval(&a, vpts[k], 0, &x);
        toylc_eval(&b, vpts[k], 0, &y);
        dens = fmax(dens, fabs(y.J0 / x.J0 - 1.0));
        double d[3] = {vpts[k][0] - one.X[0][0], vpts[k][1] - one.X[0][1], vpts[k][2] - one.X[0][2]};
        for (int i = 0; i < 3; ++i) {
            int j = (i + 1) % 3, l = (i + 2) % 3;
            cur = fmax(cur, fabs(y.j[i] - x.j[i] + (W[j] * d[l] - W[l] * d[j]) * x.J0) / x.J0);
        }
    }
    check_le("one function, c = inf: J0 unchanged by rotation", dens, 1e-14);
    check_le("and its current in the rotating frame gains -rot x (r - X) J0", cur, 1e-14);
    parity_time(&rot, "rotation");
}

/* a nucleus' vector potential written apart: a at r */
static void own_a(const toylc_params *p, const double r[3], double a[3], double *diva)
{
    a[0] = a[1] = a[2] = 0.0;
    *diva = 0.0;
    double c2 = p->c * p->c;
    for (int n = 0; n < 2; ++n) {
        double d[3] = {r[0] - p->X[n][0], r[1] - p->X[n][1], r[2] - p->X[n][2]};
        double s = sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + p->vp_smooth * p->vp_smooth), s3 = s * s * s;
        const double *m = p->hf_moment[n], *V = p->v_nuc[n];
        double Vd = V[0] * d[0] + V[1] * d[1] + V[2] * d[2], k = 1.0 / (2.0 * TOYLC_M_PROTON * c2);
        for (int i = 0; i < 3; ++i) {
            int j = (i + 1) % 3, l = (i + 2) % 3;
            a[i] += k * (m[j] * d[l] - m[l] * d[j]) / s3;
            a[i] += p->gaunt / c2 * V[i] / s;
            a[i] += p->breit / (2.0 * c2) * (V[i] * (1.0 / s + p->vp_smooth * p->vp_smooth / s3) + Vd * d[i] / s3);
        }
        *diva += -p->gaunt / c2 * Vd / s3; /* the dipole and Breit parts are solenoidal */
    }
}

/* N j - N0 j0 = a |psi_L|^2, and the divergences differ by a . grad |psi_L|^2 + (div a) |psi_L|^2 */
static double potential_identity(const toylc_params *p, const toylc_params *off, double *divergence)
{
    toylc_state w, z, l;
    toylc_build(p, &w);
    toylc_build(off, &z);
    toylc_params inf = *off;
    inf.c = HUGE_VAL;
    toylc_build(&inf, &l);
    toylc_set_norm(&w, 1.0, 0.0);
    toylc_set_norm(&z, 1.0, 0.0);
    toylc_set_norm(&l, 1.0, 0.0);
    double e = 0.0;
    *divergence = 0.0;
    for (int k = 0; k < 3; ++k) {
        toylc_point x, y, q;
        toylc_eval(&w, vpts[k], 1, &x);
        toylc_eval(&z, vpts[k], 1, &y);
        toylc_eval(&l, vpts[k], 1, &q);
        double a[3], diva, an = 0.0, ag = 0.0;
        own_a(p, vpts[k], a, &diva);
        for (int i = 0; i < 3; ++i) {
            e = fmax(e, fabs(x.j[i] - y.j[i] - a[i] * q.J0) / (fabs(a[0]) + fabs(a[1]) + fabs(a[2])) / q.J0);
            ag += a[i] * q.g[i];
            an += fabs(a[i] * q.g[i]);
        }
        *divergence = fmax(*divergence, fabs(x.divj - y.divj - ag - diva * q.J0) / (an + fabs(diva) * q.J0));
    }
    return e;
}

typedef struct { const toylc_state *s; } ictx;
static void fun_one(void *vc, const double r[3], double u, double sd, double *v)
{
    (void)u;
    (void)sd;
    toylc_point pt;
    toylc_eval(((ictx *)vc)->s, r, 0, &pt);
    v[0] = pt.J0;
}

static void test_vector_potentials(void)
{
    printf("\n== hyperfine vector potential and recoil of moving nuclei\n");
    toylc_params base;
    toylc_preset("gatea-gauss-tilted", &base);
    base.hf_eps[0] = 0.0;
    base.c = 5.0;
    base.w_im[1] = 0.4;
    base.chi_re[0] = 0.8; base.chi_im[0] = 0.1; base.chi_re[1] = -0.35; base.chi_im[1] = 0.47;
    base.vp_smooth = 0.2;
    toylc_params zero = base;
    zero.gaunt = 1.0;
    zero.breit = 1.0;
    zero.etf = 1.0;
    toylc_state s, t;
    toylc_build(&base, &s);
    toylc_build(&zero, &t);
    check_true("null: nuclei at rest without moments add nothing, bit for bit", t.n_src == 0 && apart(&s, &t) == 0.0);
    toylc_params inf = base;
    inf.c = HUGE_VAL;
    inf.hf_moment[0][2] = 2.0;
    toylc_build(&inf, &t);
    check_true("null: the potentials vanish at c = infinity", t.n_src == 0);
    const char *names[3] = {"hyperfine", "Gaunt", "Breit"};
    for (int m = 0; m < 3; ++m) {
        toylc_params p = base;
        if (m == 0) {
            p.hf_moment[0][0] = 1.0; p.hf_moment[0][1] = -2.0; p.hf_moment[0][2] = 0.5; p.hf_moment[1][2] = 0.86;
            p.hf_moment[0][0] *= 500.0; p.hf_moment[0][1] *= 500.0; p.hf_moment[0][2] *= 500.0; p.hf_moment[1][2] *= 500.0;
        } else {
            p.v_nuc[0][0] = 0.4; p.v_nuc[0][2] = -0.3; p.v_nuc[1][1] = 0.5;
            if (m == 1) p.gaunt = 1.0;
            else p.breit = 1.0;
        }
        double divergence, e = potential_identity(&p, &base, &divergence);
        char line[128];
        snprintf(line, sizeof line, "%s: the current N j gains a |psi_L|^2, with a written apart", names[m]);
        check_le(line, e, 1e-12);
        snprintf(line, sizeof line, "%s: and its divergence a . grad |psi_L|^2 + (div a) |psi_L|^2", names[m]);
        check_le(line, divergence, 1e-12);
    }
    /* the hyperfine density change is of order c^-4 */
    double d[2];
    for (int k = 0; k < 2; ++k) {
        toylc_params p = base, off = base;
        p.c = off.c = k ? 200.0 : 20.0;
        p.hf_moment[0][0] = 1.0;
        p.hf_moment[0][1] = 2.0;
        toylc_state w, z;
        toylc_build(&p, &w);
        toylc_build(&off, &z);
        toylc_build_delta(&p, &off, &w);
        toylc_point x;
        toylc_eval(&w, vpts[0], 0, &x);
        d[k] = x.dJ0 * (w.N0 + w.dN) / w.N0;
    }
    check_le("hyperfine density change scales as c^-4: |ratio(20, 200) / 1e4 - 1|", fabs(d[0] / d[1] / 1e4 - 1.0), 1e-2);
    /* translation factor: a common velocity at c = infinity is an exact Galilean boost */
    toylc_params g;
    toylc_preset("gatea-gauss-tilted", &g);
    g.c = HUGE_VAL;
    g.w_im[1] = 0.4;
    toylc_params gm = g;
    const double V[3] = {0.07, -0.11, 0.05};
    memcpy(gm.v_nuc[0], V, sizeof V);
    memcpy(gm.v_nuc[1], V, sizeof V);
    gm.etf = 1.0;
    toylc_state a, b;
    toylc_build(&g, &a);
    toylc_build(&gm, &b);
    double dens = 0.0, boost = 0.0;
    for (int k = 0; k < 3; ++k) {
        toylc_point x, y;
        toylc_eval(&a, vpts[k], 0, &x);
        toylc_eval(&b, vpts[k], 0, &y);
        dens = fmax(dens, fabs(y.J0 / x.J0 - 1.0));
        for (int i = 0; i < 3; ++i) boost = fmax(boost, fabs(y.j[i] - x.j[i] - V[i] * x.J0) / x.J0);
    }
    check_le("translation factor, common velocity: J0 unchanged", dens, 1e-14);
    check_le("and j gains V J0", boost, 1e-14);
    /* everything together, with a quadrature norm: charge 1, parity, time reversal, designated perturbation */
    toylc_params all = base;
    all.hf_moment[0][0] = 300.0; all.hf_moment[1][2] = -200.0;
    all.v_nuc[0][0] = 0.2; all.v_nuc[1][1] = -0.15; all.v_nuc[1][2] = 0.1;
    all.gaunt = 1.0; all.breit = 0.5; all.etf = 1.0;
    all.rot[0] = 0.01; all.rot[2] = -0.03;
    all.rot_origin[1] = 0.2;
    all.b[1] = 0.05;
    toylc_state q;
    int st = toylc_build(&all, &q);
    double est = 0.0;
    if (st == TOYLC_ENORM) st = toylc_normalize_numeric(&q, 28, &est);
    qframe fr;
    qframe_make(&fr, all.X[0], all.X[1]);
    ictx c = {&q};
    double out;
    quad_spheroidal(&fr, -1.0, 1.0, 6, 14.0, 14, 24, 20, fun_one, &c, 1, &out);
    check_le("everything on, quadrature norm: |int J0 - 1| by the tests' quadrature", st == TOYLC_OK ? fabs(out - 1.0) : 1.0, 1e-11);
    parity_time(&all, "all potentials");
    toylc_state dd, f0, f1;
    st = toylc_build_delta(&all, &base, &dd);
    toylc_build(&all, &f1);
    toylc_build(&base, &f0);
    toylc_set_norm(&dd, 1.0, 0.0);
    toylc_set_norm(&f1, 1.0, 0.0);
    toylc_set_norm(&f0, 1.0, 0.0);
    double del = st == TOYLC_OK ? 0.0 : 1.0;
    for (int k = 0; k < 3; ++k) {
        toylc_point x, y, z;
        toylc_eval(&dd, vpts[k], 1, &x);
        toylc_eval(&f1, vpts[k], 1, &y);
        toylc_eval(&f0, vpts[k], 1, &z);
        del = fmax(del, fabs(x.dJ0 - (y.J0 - z.J0)) / z.J0 + fabs(x.dg[0] - (y.g[0] - z.g[0])) / z.J0 +
                            fabs(x.dj[1] - (y.j[1] - z.j[1])) / z.J0);
    }
    check_le("all of them designated as the perturbation: dJ0, dg, dj vs two states", del, 1e-12);
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    test_finite_size();
    test_quadrupole();
    test_spin_dipolar();
    test_nonlinear_magneto();
    test_rotation();
    test_vector_potentials();
    return check_report("test_dials");
}
