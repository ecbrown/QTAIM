/*
 * test_jets.c -- derivatives of orders 4, 5 and 6: against central differences of the order below, against a closed
 * form from Hermite polynomials, agreement with toylc_eval, and the perturbation split.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "check.h"
#include "naive.h"
#include "states.h"
#include "toylc.h"

static void exps(int k, int e[3])
{
    int n = 0;
    e[0] = e[1] = e[2] = 0;
    for (int d = 0; d <= TOYLC_MAX_ORDER; ++d)
        for (int a = d; a >= 0; --a)
            for (int c = 0; c <= d - a; ++c, ++n)
                if (n == k) {
                    e[0] = a; e[1] = d - a - c; e[2] = c;
                    return;
                }
}
static int first(int n) { return n * (n + 1) * (n + 2) / 6; } /* index of the first component of order n */

static double tensor_scale(const double *v, int n)
{
    double s = 0.0;
    for (int k = first(n); k < first(n + 1); ++k) s = fmax(s, fabs(v[k]));
    return s;
}

/* order n against fourth-order central differences of order n - 1, along every direction it contains */
static void fd_order(const toylc_state *s, const double r[3], int n, double *errJ, double *errd, double *errj)
{
    const double h = 8e-4, off[4] = {-2.0, -1.0, 1.0, 2.0};
    toylc_jet_out c, f[3][4];
    toylc_eval_jet(s, r, n, &c);
    for (int i = 0; i < 3; ++i)
        for (int m = 0; m < 4; ++m) {
            double q[3] = {r[0], r[1], r[2]};
            q[i] += off[m] * h;
            toylc_eval_jet(s, q, n - 1, &f[i][m]);
        }
    double sJ = tensor_scale(c.J0, n) + fabs(c.J0[0]), sd = tensor_scale(c.dJ0, n) + fabs(c.dJ0[0]);
    double sj = tensor_scale(c.j[0], n) + tensor_scale(c.j[1], n) + tensor_scale(c.j[2], n) + 1e-3 * fabs(c.J0[0]);
    for (int k = first(n); k < first(n + 1); ++k) {
        int e[3];
        exps(k, e);
        for (int i = 0; i < 3; ++i) {
            if (!e[i]) continue;
            --e[i];
            int l = toylc_deriv_index(e[0], e[1], e[2]);
            ++e[i];
#define FD(a) ((f[i][0].a[l] - 8.0 * f[i][1].a[l] + 8.0 * f[i][2].a[l] - f[i][3].a[l]) / (12.0 * h))
            *errJ = fmax(*errJ, fabs(FD(J0) - c.J0[k]) / sJ);
            if (sd > 0.0) *errd = fmax(*errd, fabs(FD(dJ0) - c.dJ0[k]) / sd);
            for (int a = 0; a < 3; ++a) *errj = fmax(*errj, fabs(FD(j[a]) - c.j[a][k]) / sj);
#undef FD
        }
    }
}

static const double pts[4][3] = {{0.41, 0.33, -0.52}, {1.12, -0.21, 0.74}, {-0.63, 0.87, 0.38}, {-1.4, -0.9, 1.7}};

static void test_fd(const char *name, const toylc_params *p)
{
    toylc_state s;
    toylc_build(p, &s);
    printf("%s\n", name);
    for (int n = 4; n <= 6; ++n) {
        double eJ = 0.0, ed = 0.0, ej = 0.0;
        for (int q = 0; q < 4; ++q) fd_order(&s, pts[q], n, &eJ, &ed, &ej);
        char what[96];
        snprintf(what, sizeof what, "order %d of J0 vs differences of order %d", n, n - 1);
        check_le(what, eJ, 2e-8);
        snprintf(what, sizeof what, "order %d of dJ0 vs differences", n);
        check_le(what, ed, 2e-8);
        snprintf(what, sizeof what, "order %d of j vs differences", n);
        check_le(what, ej, 2e-8);
    }
}

/* one s Gaussian centre: J0 N = exp(-2 a d^2) (1 + 4 kappa a^2 d^2), differentiated with Hermite polynomials */
static void test_hermite(double c)
{
    toylc_params p;
    toylc_state s;
    toylc_params_default(&p);
    p.c = c;
    p.n_rad[1] = 0;
    p.X[0][0] = 0.2; p.X[0][1] = -0.1; p.X[0][2] = 0.3;
    p.rad[0][0].expo = 0.9;
    p.chi_re[0] = 0.6; p.chi_im[1] = 0.8;
    toylc_build(&p, &s);
    const double a = 0.9, kappa = isinf(c) ? 0.0 : 0.25 / (c * c);
    double worst = 0.0;
    for (int q = 0; q < 4; ++q) {
        toylc_jet_out o;
        toylc_eval_jet(&s, pts[q], 6, &o);
        double E[3][7], X2[3][7], d[3];
        for (int i = 0; i < 3; ++i) {
            d[i] = pts[q][i] - p.X[0][i];
            double t = sqrt(2.0 * a) * d[i], H[7];
            H[0] = 1.0;
            H[1] = 2.0 * t;
            for (int m = 1; m < 6; ++m) H[m + 1] = 2.0 * t * H[m] - 2.0 * m * H[m - 1];
            for (int m = 0; m < 7; ++m) E[i][m] = pow(-sqrt(2.0 * a), m) * H[m] * exp(-2.0 * a * d[i] * d[i]);
            for (int m = 0; m < 7; ++m)
                X2[i][m] = d[i] * d[i] * E[i][m] + (m >= 1 ? 2.0 * m * d[i] * E[i][m - 1] : 0.0) +
                           (m >= 2 ? m * (m - 1.0) * E[i][m - 2] : 0.0);
        }
        for (int n = 0; n <= 6; ++n) {
            double err = 0.0, sc = 0.0;
            for (int k = first(n); k < first(n + 1); ++k) {
                int e[3];
                exps(k, e);
                double v = E[0][e[0]] * E[1][e[1]] * E[2][e[2]] +
                           4.0 * kappa * a * a * (X2[0][e[0]] * E[1][e[1]] * E[2][e[2]] +
                                                  E[0][e[0]] * X2[1][e[1]] * E[2][e[2]] +
                                                  E[0][e[0]] * E[1][e[1]] * X2[2][e[2]]);
                v /= s.N0;
                err = fmax(err, fabs(o.J0[k] - v));
                sc = fmax(sc, fabs(v));
            }
            worst = fmax(worst, err / sc);
        }
    }
    char what[96];
    snprintf(what, sizeof what, "one Gaussian centre, c = %.0f: orders 0 to 6 vs Hermite closed form", c);
    check_le(what, worst, 1e-13);
}

static void test_agreement(const toylc_params *p, const char *name)
{
    toylc_state s;
    toylc_build(p, &s);
    int differ = 0;
    for (int q = 0; q < 4; ++q) {
        toylc_point c;
        toylc_jet_out j3, j4, j6;
        toylc_eval(&s, pts[q], 3, &c);
        toylc_eval_jet(&s, pts[q], 3, &j3);
        toylc_eval_jet(&s, pts[q], 4, &j4);
        toylc_eval_jet(&s, pts[q], 6, &j6);
        differ += j3.J0[0] != c.J0 || j3.dJ0[0] != c.dJ0;
        for (int i = 0; i < 3; ++i) differ += j3.J0[1 + i] != c.g[i] || j3.j[i][0] != c.j[i];
        for (int m = 0; m < 3; ++m)
            for (int n = 0; n < 3; ++n) {
                int e[3] = {0, 0, 0};
                ++e[m]; ++e[n];
                differ += j3.J0[toylc_deriv_index(e[0], e[1], e[2])] != toylc_h(c.H, m, n);
                differ += j3.j[m][1 + n] != c.Dj[3 * m + n];
                for (int l = 0; l < 3; ++l) {
                    int f[3] = {0, 0, 0};
                    ++f[m]; ++f[n]; ++f[l];
                    differ += j3.J0[toylc_deriv_index(f[0], f[1], f[2])] != toylc_t(c.T, m, n, l);
                }
            }
        differ += memcmp(j4.J0, j6.J0, (size_t)first(5) * sizeof(double)) != 0;
        differ += memcmp(j3.J0, j4.J0, (size_t)first(4) * sizeof(double)) != 0;
        differ += memcmp(j4.j[2], j6.j[2], (size_t)first(5) * sizeof(double)) != 0;
    }
    char what[96];
    snprintf(what, sizeof what, "%s: orders agree bit for bit among themselves and with toylc_eval", name);
    check_true(what, differ == 0);
}

static void test_split(void)
{
    toylc_params p, p0;
    state_gauss_contracted(&p);
    p0 = p;
    p0.hf_eps[0] = p0.hf_eps[1] = 0.0;
    toylc_state s, s0;
    toylc_build(&p, &s);
    toylc_build(&p0, &s0);
    double e = 0.0;
    for (int q = 0; q < 4; ++q) {
        toylc_jet_out a, b;
        toylc_eval_jet(&s, pts[q], 6, &a);
        toylc_eval_jet(&s0, pts[q], 6, &b);
        for (int n = 4; n <= 6; ++n)
            for (int k = first(n); k < first(n + 1); ++k)
                e = fmax(e, fabs(a.dJ0[k] - (a.J0[k] - b.J0[k])) / (tensor_scale(a.dJ0, n) + 1e-3 * tensor_scale(a.J0, n)));
    }
    check_le("orders 4 to 6 of dJ0 equal the difference of two states", e, 1e-11);
}

/*
 * Gauge phases: the evaluator takes complex linear exponents and a linear vector potential. London phases
 * exp(-i a(X) . r) with a(r) = b x (r - O) / 2 are set by hand here (the field dial is not yet one of the dials);
 * J0, j and all their derivatives must not depend on the gauge origin O.
 */
static void london(toylc_state *s, const double b[3], const double O[3])
{
    for (int i = 0; i < 3; ++i) {
        int j = (i + 1) % 3, k = (i + 2) % 3;
        s->vp.A[3 * i + i] = 0.0;
        s->vp.A[3 * i + j] = -0.5 * b[k];
        s->vp.A[3 * i + k] = 0.5 * b[j];
    }
    for (int i = 0; i < 3; ++i) s->vp.a0[i] = -(s->vp.A[3 * i] * O[0] + s->vp.A[3 * i + 1] * O[1] + s->vp.A[3 * i + 2] * O[2]);
    for (int32_t n = 0; n < s->n_prim; ++n) {
        toylc_prim *p = &s->prim[n];
        double a[3];
        for (int i = 0; i < 3; ++i) a[i] = s->vp.a0[i] + s->vp.A[3 * i] * p->X[0] + s->vp.A[3 * i + 1] * p->X[1] + s->vp.A[3 * i + 2] * p->X[2];
        for (int i = 0; i < 3; ++i) p->vi[i] -= a[i];
        p->g0i -= a[0] * p->X[0] + a[1] * p->X[1] + a[2] * p->X[2];
    }
}

static void test_gauge(void)
{
    printf("gauge phases (London phases set by hand)\n");
    toylc_params p;
    state_gauss_contracted(&p);
    toylc_state base, s, t;
    toylc_build(&p, &base);
    const double b[3] = {0.3, -0.5, 0.4}, O1[3] = {0.0, 0.0, 0.0}, O2[3] = {2.5, -1.7, 0.9};
    s = t = base;
    london(&s, b, O1);
    london(&t, b, O2);
    double worst = 0.0, jmax = 0.0, nv = 0.0;
    for (int q = 0; q < 4; ++q) {
        toylc_jet_out u, v;
        toylc_eval_jet(&s, pts[q], 6, &u);
        toylc_eval_jet(&t, pts[q], 6, &v);
        for (int n = 0; n <= 6; ++n) {
            double sc = tensor_scale(u.J0, n) + 1e-3 * u.J0[0], sj = 0.0;
            for (int a = 0; a < 3; ++a) sj += tensor_scale(u.j[a], n);
            sj += 1e-3 * u.J0[0];
            for (int k = first(n); k < first(n + 1); ++k) {
                worst = fmax(worst, fabs(u.J0[k] - v.J0[k]) / sc);
                for (int a = 0; a < 3; ++a) worst = fmax(worst, fabs(u.j[a][k] - v.j[a][k]) / sj);
            }
        }
        jmax = fmax(jmax, fabs(u.j[0][0]) + fabs(u.j[1][0]) + fabs(u.j[2][0]));
        nval nn = naive_eval(&s, pts[q], 2e-4);
        nv = fmax(nv, fabs(nn.J0 - u.J0[0]) / u.J0[0]);
        for (int a = 0; a < 3; ++a) nv = fmax(nv, fabs(nn.j[a] - u.j[a][0]) / (fabs(nn.j[0]) + fabs(nn.j[1]) + fabs(nn.j[2])));
    }
    check_le("J0, j and derivatives to order 6 do not depend on the gauge origin", worst, 1e-11);
    check_true("and the phases drive a current", jmax > 1e-3);
    check_le("J0 and j with phases vs the naive formulas", nv, 1e-8);
    for (int n = 4; n <= 6; ++n) {
        double eJ = 0.0, ed = 0.0, ej = 0.0;
        for (int q = 0; q < 4; ++q) fd_order(&s, pts[q], n, &eJ, &ed, &ej);
        char what[96];
        snprintf(what, sizeof what, "with phases: order %d of J0 and j vs differences of order %d", n, n - 1);
        check_le(what, fmax(eJ, ej), 2e-8);
    }
}

static void test_cusp(void)
{
    toylc_params p;
    toylc_state s;
    toylc_preset("gatea-slater", &p);
    toylc_build(&p, &s);
    toylc_jet_out o;
    double X[3] = {0.0, 0.0, -1.0};
    check_true("order 6 on a point nucleus returns TOYLC_ECUSP", toylc_eval_jet(&s, X, 6, &o) == TOYLC_ECUSP && isnan(o.J0[83]));
    check_true("order 0 there is the nonrelativistic value", toylc_eval_jet(&s, X, 0, &o) == TOYLC_OK && o.J0[0] > 0.0);
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    toylc_params p;
    toylc_preset("gatea-gauss-tilted", &p);
    p.hf_eps[0] = -0.01;
    test_fd("Gaussian pair, tilted axis, physical c, large dial", &p);
    test_agreement(&p, "Gaussian pair");
    state_gauss_contracted(&p);
    p.E[0] = 0.05; p.E[1] = -0.04; p.E[2] = 0.08;
    p.e_polar = 1.3;
    p.e_transfer = 0.7;
    test_fd("contracted Gaussians, c = 3, electric field, complex weights", &p);
    test_agreement(&p, "contracted Gaussians");
    state_slater_spin(&p, 0.3, TOYLC_C_LIGHT);
    test_fd("smoothed Slaters, tilted spin, physical c", &p);
    test_agreement(&p, "smoothed Slaters");
    state_slater_spin(&p, 0.0, 3.0);
    test_fd("point-nucleus Slaters, c = 3, away from the nuclei", &p);
    test_hermite(TOYLC_C_LIGHT);
    test_hermite(2.0);
    test_hermite(HUGE_VAL);
    test_split();
    test_gauge();
    test_cusp();
    return check_report("test_jets");
}
