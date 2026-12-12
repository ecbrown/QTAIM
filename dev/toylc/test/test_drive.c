/*
 * test_drive.c -- the periodic drive: null test, continuity (with the static current's own divergence as the source),
 * derivatives in space and time, charge conservation, time reversal and periodicity, exact uniform deformations, the
 * exact flow map of j / J0 against direct integration, material against zero-flux surfaces, moving critical points,
 * and where the velocity j / J0 is singular.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "check.h"
#include "quad.h"
#include "states.h"
#include "toylc.h"

static const double pts[5][3] = {{0.41, 0.33, -0.52}, {1.12, -0.21, 0.74}, {-0.63, 0.87, 0.38}, {-1.4, -0.9, 1.7},
                                 {0.05, -0.1, 0.2}};

static void add_modes(toylc_params *p)
{
    p->n_drive = 3;
    p->drive[0] = (toylc_drive){TOYLC_DRIVE_SHIFT, {0.1, 0.0, 0.1}, 1.2, {0.5, -0.3, 0.8}, {0}, 0.35, 0.9, 0.2};
    p->drive[1] = (toylc_drive){TOYLC_DRIVE_STRAIN, {-0.2, 0.3, 0.0}, 1.6, {0}, {0.8, -0.3, 0.2, 0.25, -0.1, 0.15}, 0.4,
                                1.7, -0.5};
    p->drive[2] = (toylc_drive){TOYLC_DRIVE_TWIST, {0.0, -0.2, 0.2}, 1.4, {0.3, 0.9, -0.4}, {0}, 0.5, 2.3, 1.1};
}

static void test_null(void)
{
    toylc_params p, q;
    toylc_preset("gatea-gauss-tilted", &p);
    q = p;
    add_modes(&q);
    for (int m = 0; m < 3; ++m) q.drive[m].amp = 0.0;
    toylc_state s, t;
    toylc_build(&p, &s);
    toylc_build(&q, &t);
    toylc_set_time(&t, 1.7);
    int diff = 0;
    for (int k = 0; k < 5; ++k) {
        toylc_point a, b;
        toylc_eval(&s, pts[k], 3, &a);
        toylc_eval(&t, pts[k], 3, &b);
        diff += a.J0 != b.J0;
        for (int i = 0; i < 3; ++i) diff += (a.g[i] != b.g[i]) + (a.j[i] != b.j[i]) + (b.jc[i] != 0.0) + (b.gt[i] != 0.0);
        for (int i = 0; i < 9; ++i) diff += (a.Dj[i] != b.Dj[i]) + (b.Djc[i] != 0.0);
        for (int i = 0; i < 6; ++i) diff += (a.H[i] != b.H[i]) + (b.Ht[i] != 0.0);
        for (int i = 0; i < 10; ++i) diff += a.T[i] != b.T[i];
        diff += b.J0t != 0.0;
    }
    check_true("zero amplitude: the static state bit for bit, and no time dependence", diff == 0);
}

/* toylc_eval takes the static state one order higher (for d/dt): the shared values still agree bit for bit */
static void test_orders(void)
{
    toylc_params p;
    state_gauss_contracted(&p);
    p.b[1] = 0.25;
    add_modes(&p);
    toylc_state s;
    toylc_build(&p, &s);
    toylc_set_time(&s, 0.41);
    int diff = 0;
    static const int ij[6][3] = {{2, 0, 0}, {0, 2, 0}, {0, 0, 2}, {1, 1, 0}, {1, 0, 1}, {0, 1, 1}};
    static const int ijk[10][3] = {{3, 0, 0}, {0, 3, 0}, {0, 0, 3}, {2, 1, 0}, {2, 0, 1}, {1, 2, 0}, {0, 2, 1}, {1, 0, 2},
                                   {0, 1, 2}, {1, 1, 1}};
    for (int k = 0; k < 5; ++k) {
        toylc_point a, b;
        toylc_jet_out o;
        toylc_eval(&s, pts[k], 3, &a);
        toylc_eval(&s, pts[k], 1, &b);
        toylc_eval_jet(&s, pts[k], 3, &o);
        diff += (a.J0 != o.J0[0]) + (a.J0 != b.J0) + (a.J0t != b.J0t) + (a.dJ0 != o.dJ0[0]);
        for (int i = 0; i < 3; ++i) {
            diff += (a.g[i] != o.J0[1 + i]) + (a.g[i] != b.g[i]) + (a.j[i] != o.j[i][0]) + (a.jc[i] != b.jc[i]) +
                    (a.gt[i] != b.gt[i]);
            for (int m = 0; m < 3; ++m) diff += a.Dj[3 * i + m] != o.j[i][1 + m];
        }
        for (int i = 0; i < 6; ++i) diff += a.H[i] != o.J0[toylc_deriv_index(ij[i][0], ij[i][1], ij[i][2])];
        for (int i = 0; i < 10; ++i) diff += a.T[i] != o.J0[toylc_deriv_index(ijk[i][0], ijk[i][1], ijk[i][2])];
    }
    check_true("driven: toylc_eval (orders 1, 3) and toylc_eval_jet agree bit for bit", diff == 0);
}

/* analytic time and space derivatives against differences, and the continuity identity */
static void test_state(const char *name, const toylc_params *p, int expect_source)
{
    toylc_state s;
    int st = toylc_build(p, &s);
    printf("%s (build status %d)\n", name, st);
    double cont = 0.0, contc = 0.0, src = 0.0, et = 0.0, egt = 0.0, eH = 0.0, ex = 0.0, ej = 0.0, e46 = 0.0;
    const double t = 0.77, h = 1e-4, off[4] = {-2.0, -1.0, 1.0, 2.0};
    for (int k = 0; k < 5; ++k) {
        toylc_set_time(&s, t);
        toylc_point c, ft[4], fx[3][4];
        toylc_eval(&s, pts[k], 3, &c);
        double sc = fabs(c.J0t) + fabs(c.divj) + fabs(c.source) + 1e-3 * c.J0;
        cont = fmax(cont, fabs(c.J0t + c.divj - c.source) / sc);
        contc = fmax(contc, fabs(c.J0t + c.Djc[0] + c.Djc[4] + c.Djc[8]) / sc);
        src = fmax(src, fabs(c.source) / c.J0);
        for (int m = 0; m < 4; ++m) {
            toylc_state u = s;
            toylc_set_time(&u, t + off[m] * h);
            toylc_eval(&u, pts[k], 2, &ft[m]);
        }
#define DT(a) ((ft[0].a - 8.0 * ft[1].a + 8.0 * ft[2].a - ft[3].a) / (12.0 * h))
        et = fmax(et, fabs(DT(J0) - c.J0t) / (fabs(c.J0t) + c.J0));
        for (int i = 0; i < 3; ++i) egt = fmax(egt, fabs(DT(g[i]) - c.gt[i]) / (fabs(c.gt[i]) + c.J0));
        for (int i = 0; i < 6; ++i) eH = fmax(eH, fabs(DT(H[i]) - c.Ht[i]) / (fabs(c.Ht[i]) + c.J0));
#undef DT
        for (int i = 0; i < 3; ++i)
            for (int m = 0; m < 4; ++m) {
                double q[3] = {pts[k][0], pts[k][1], pts[k][2]};
                q[i] += off[m] * 1e-3;
                toylc_eval(&s, q, 3, &fx[i][m]);
            }
#define DX(i, a) ((fx[i][0].a - 8.0 * fx[i][1].a + 8.0 * fx[i][2].a - fx[i][3].a) / (12.0 * 1e-3))
        double g = fabs(c.g[0]) + fabs(c.g[1]) + fabs(c.g[2]) + c.J0;
        for (int i = 0; i < 3; ++i) {
            ex = fmax(ex, fabs(DX(i, J0) - c.g[i]) / g);
            for (int n = 0; n < 3; ++n) ex = fmax(ex, fabs(DX(i, g[n]) - toylc_h(c.H, n, i)) / g);
            static const int ij[6][2] = {{0, 0}, {1, 1}, {2, 2}, {0, 1}, {0, 2}, {1, 2}};
            for (int n = 0; n < 6; ++n) ex = fmax(ex, fabs(DX(i, H[n]) - toylc_t(c.T, ij[n][0], ij[n][1], i)) / g);
            for (int n = 0; n < 3; ++n) {
                ej = fmax(ej, fabs(DX(i, j[n]) - c.Dj[3 * n + i]) / g);
                ej = fmax(ej, fabs(DX(i, jc[n]) - c.Djc[3 * n + i]) / g);
                egt = fmax(egt, fabs(DX(i, J0t) - c.gt[i]) / (fabs(c.gt[i]) + c.J0));
            }
        }
#undef DX
        /* orders 4 to 6 against differences of the order below */
        for (int n = 4; n <= 6; ++n) {
            toylc_jet_out a, b[3][4];
            toylc_eval_jet(&s, pts[k], n, &a);
            for (int i = 0; i < 3; ++i)
                for (int m = 0; m < 4; ++m) {
                    double q[3] = {pts[k][0], pts[k][1], pts[k][2]};
                    q[i] += off[m] * 8e-4;
                    toylc_eval_jet(&s, q, n - 1, &b[i][m]);
                }
            double scale = fabs(a.J0[0]);
            for (int v = n * (n + 1) * (n + 2) / 6; v < (n + 1) * (n + 2) * (n + 3) / 6; ++v) scale = fmax(scale, fabs(a.J0[v]));
            for (int lx = 0; lx <= n; ++lx)
                for (int ly = 0; ly <= n - lx; ++ly) {
                    int e[3] = {lx, ly, n - lx - ly};
                    for (int i = 0; i < 3; ++i) {
                        if (!e[i]) continue;
                        --e[i];
                        int low = toylc_deriv_index(e[0], e[1], e[2]);
                        ++e[i];
                        double fd = (b[i][0].J0[low] - 8.0 * b[i][1].J0[low] + 8.0 * b[i][2].J0[low] - b[i][3].J0[low]) / (12.0 * 8e-4);
                        e46 = fmax(e46, fabs(fd - a.J0[toylc_deriv_index(e[0], e[1], e[2])]) / scale);
                    }
                }
        }
    }
    printf("  largest continuity source |q| / J0 = %.3e\n", src);
    check_le("continuity d J0/dt + div j = source, analytically (relative)", cont, 1e-13);
    check_le("machinery test: d J0/dt + div jc = 0 (relative)", contc, 1e-13);
    check_true(expect_source ? "the source is the static current's divergence: not zero here" : "no source: continuity exact",
               expect_source ? src > 1e-4 : src < 1e-14);
    check_le("d J0/dt vs differences in time", et, 1e-9);
    check_le("grad and Hessian of d J0/dt vs differences", fmax(egt, eH), 1e-8);
    check_le("grad J0, Hessian, third derivatives vs differences", ex, 2e-8);
    check_le("grad j and grad jc vs differences", ej, 2e-8);
    check_le("orders 4 to 6 vs differences of the order below", e46, 3e-8);
}

typedef struct { toylc_state s; } sctx;
static void fun_J(void *vc, const double r[3], double u, double sd, double *v)
{
    (void)u;
    (void)sd;
    toylc_point pt;
    toylc_eval(&((sctx *)vc)->s, r, 0, &pt);
    v[0] = pt.J0;
}

static void test_charge(void)
{
    toylc_params p;
    toylc_preset("base-gauss", &p);
    p.c = 3.0;
    add_modes(&p);
    sctx c;
    toylc_build(&p, &c.s);
    qframe f;
    qframe_make(&f, p.X[0], p.X[1]);
    double worst = 0.0;
    for (int m = 0; m < 4; ++m) {
        toylc_set_time(&c.s, 0.4 + 1.3 * m);
        double out;
        quad_cyl(&f, -10.0, 10.0, 20, 10.0, 10, 24, 20, fun_J, &c, 1, &out);
        worst = fmax(worst, fabs(out - 1.0));
    }
    check_le("the drive conserves charge: |int J0(t) - 1| at four times", worst, 1e-12);
}

static void test_symmetries(void)
{
    toylc_params p, q;
    state_gauss_contracted(&p);
    p.b[0] = 0.3; p.b[2] = -0.2;
    add_modes(&p);
    for (int m = 0; m < 3; ++m) p.drive[m].phase = 0.0;
    p.drive[1].omega = p.drive[2].omega = p.drive[0].omega;
    q = p;
    q.chi_re[0] = -p.chi_re[1]; q.chi_im[0] = p.chi_im[1];
    q.chi_re[1] = p.chi_re[0]; q.chi_im[1] = -p.chi_im[0];
    for (int n = 0; n < 2; ++n) q.w_im[n] = -p.w_im[n];
    for (int k = 0; k < 3; ++k) q.b[k] = -p.b[k];
    toylc_state s, t, u;
    toylc_build(&p, &s);
    toylc_build(&q, &t);
    toylc_set_time(&s, 0.63);
    toylc_set_time(&t, -0.63);
    u = s;
    toylc_set_time(&u, 0.63 + 2.0 * QPI / p.drive[0].omega);
    double e = 0.0, ej = 0.0, per = 0.0;
    for (int k = 0; k < 5; ++k) {
        toylc_point a, b, c;
        toylc_eval(&s, pts[k], 1, &a);
        toylc_eval(&t, pts[k], 1, &b);
        toylc_eval(&u, pts[k], 1, &c);
        e = fmax(e, fabs(a.J0 - b.J0) / a.J0);
        for (int i = 0; i < 3; ++i) ej = fmax(ej, fabs(a.j[i] + b.j[i]) / (fabs(a.j[0]) + fabs(a.j[1]) + fabs(a.j[2])));
        per = fmax(per, fabs(a.J0 - c.J0) / a.J0);
    }
    check_le("time reversal (t, spin, b, conjugation): J0 unchanged", e, 1e-14);
    check_le("time reversal: j reversed", ej, 1e-13);
    check_le("one period later: the same density", per, 1e-13);
}

/* uniform deformations: J0 and j in closed form from the static state */
static void test_uniform(void)
{
    toylc_params p;
    state_gauss_contracted(&p);
    toylc_state base;
    toylc_build(&p, &base);
    const double t = 0.9;
    double e = 0.0;
    for (int kind = 0; kind < 3; ++kind) {
        toylc_params q = p;
        q.n_drive = 1;
        toylc_drive *d = &q.drive[0];
        if (kind == 0) *d = (toylc_drive){TOYLC_DRIVE_SHIFT, {0}, HUGE_VAL, {0.3, -0.5, 0.2}, {0}, 0.7, 1.3, 0.1};
        if (kind == 1)
            *d = (toylc_drive){TOYLC_DRIVE_STRAIN, {0.2, 0.1, -0.1}, HUGE_VAL, {0}, {0.5, -0.4, 0.3, 0.2, 0.1, -0.15},
                               0.6, 1.1, 0.3};
        if (kind == 2) *d = (toylc_drive){TOYLC_DRIVE_ROTATE, {0.1, -0.2, 0.3}, 1.0, {0.0, 0.0, 1.0}, {0}, 0.0, 0.8, 0.2};
        toylc_state s;
        toylc_build(&q, &s);
        toylc_set_time(&s, t);
        for (int k = 0; k < 5; ++k) {
            const double *r = pts[k];
            double A[9] = {1, 0, 0, 0, 1, 0, 0, 0, 1}, X[3], Xt[3];
            double arg = d->omega * t + d->phase, ep = d->amp * cos(arg), dep = -d->amp * d->omega * sin(arg);
            if (kind == 0) {
                for (int i = 0; i < 3; ++i) {
                    X[i] = r[i] - ep * d->u[i];
                    Xt[i] = -dep * d->u[i];
                }
            } else if (kind == 1) {
                static const int m[3][3] = {{0, 3, 4}, {3, 1, 5}, {4, 5, 2}};
                for (int i = 0; i < 3; ++i) {
                    X[i] = r[i];
                    Xt[i] = 0.0;
                    for (int n = 0; n < 3; ++n) {
                        A[3 * i + n] -= ep * d->S[m[i][n]];
                        X[i] -= ep * d->S[m[i][n]] * (r[n] - d->center[n]);
                        Xt[i] -= dep * d->S[m[i][n]] * (r[n] - d->center[n]);
                    }
                }
            } else {
                double th = -arg, c = cos(th), sn = sin(th), x = r[0] - d->center[0], y = r[1] - d->center[1];
                X[0] = d->center[0] + c * x - sn * y;
                X[1] = d->center[1] + sn * x + c * y;
                X[2] = r[2];
                Xt[0] = -d->omega * (-sn * x - c * y);
                Xt[1] = -d->omega * (c * x - sn * y);
                Xt[2] = 0.0;
                double R[9] = {c, -sn, 0, sn, c, 0, 0, 0, 1};
                memcpy(A, R, sizeof A);
            }
            double det = A[0] * (A[4] * A[8] - A[5] * A[7]) - A[1] * (A[3] * A[8] - A[5] * A[6]) + A[2] * (A[3] * A[7] - A[4] * A[6]);
            double adj[9] = {A[4] * A[8] - A[5] * A[7], A[2] * A[7] - A[1] * A[8], A[1] * A[5] - A[2] * A[4],
                             A[5] * A[6] - A[3] * A[8], A[0] * A[8] - A[2] * A[6], A[2] * A[3] - A[0] * A[5],
                             A[3] * A[7] - A[4] * A[6], A[1] * A[6] - A[0] * A[7], A[0] * A[4] - A[1] * A[3]};
            toylc_point a, b;
            toylc_eval(&s, r, 0, &a);
            toylc_eval(&base, X, 0, &b);
            e = fmax(e, fabs(a.J0 - b.J0 * det) / a.J0);
            for (int i = 0; i < 3; ++i) {
                double j = 0.0, jc = 0.0;
                for (int n = 0; n < 3; ++n) {
                    j += adj[3 * i + n] * (b.j[n] - b.J0 * Xt[n]);
                    jc -= adj[3 * i + n] * b.J0 * Xt[n];
                }
                e = fmax(e, fabs(a.j[i] - j) / (a.J0 + fabs(a.j[i])));
                e = fmax(e, fabs(a.jc[i] - jc) / (a.J0 + fabs(a.jc[i])));
            }
        }
    }
    check_le("uniform shift, strain and rotation: J0, j, jc in closed form from the static state", e, 1e-13);
}

static void velocity(const toylc_state *s, const double r[3], double t, double u[3])
{
    toylc_state q = *s;
    toylc_set_time(&q, t);
    toylc_point p;
    toylc_eval(&q, r, 0, &p);
    for (int i = 0; i < 3; ++i) u[i] = p.j[i] / p.J0;
}
static void rk4(const toylc_state *s, double r[3], double t0, double t1, int n)
{
    double h = (t1 - t0) / n;
    for (int m = 0; m < n; ++m) {
        double t = t0 + m * h, k1[3], k2[3], k3[3], k4[3], q[3];
        velocity(s, r, t, k1);
        for (int i = 0; i < 3; ++i) q[i] = r[i] + 0.5 * h * k1[i];
        velocity(s, q, t + 0.5 * h, k2);
        for (int i = 0; i < 3; ++i) q[i] = r[i] + 0.5 * h * k2[i];
        velocity(s, q, t + 0.5 * h, k3);
        for (int i = 0; i < 3; ++i) q[i] = r[i] + h * k3[i];
        velocity(s, q, t + h, k4);
        for (int i = 0; i < 3; ++i) r[i] += h / 6.0 * (k1[i] + 2.0 * k2[i] + 2.0 * k3[i] + k4[i]);
    }
}

static double density(const toylc_state *s, const double r[3], double t)
{
    toylc_state q = *s;
    toylc_set_time(&q, t);
    toylc_point p;
    toylc_eval(&q, r, 0, &p);
    return p.J0;
}
static double det3(const double A[9])
{
    return A[0] * (A[4] * A[8] - A[5] * A[7]) - A[1] * (A[3] * A[8] - A[5] * A[6]) + A[2] * (A[3] * A[7] - A[4] * A[6]);
}

/* a test of the machinery: the flow of jc / J0 is the deformation, here with complex weights in a magnetic field; and
 * the flow of j / J0 is the static one carried by it */
static void test_convective(void)
{
    toylc_params p;
    state_gauss_contracted(&p);
    p.b[0] = 0.3;
    p.b[2] = -0.2;
    add_modes(&p);
    toylc_state s;
    toylc_build(&p, &s);
    const double r0s[3][3] = {{0.5, 0.2, -0.4}, {-0.3, 0.8, 0.9}, {1.1, -0.6, 0.1}};
    double e = 0.0, ejac = 0.0, mass = 0.0, back = 0.0, moved = 0.0, carried = 0.0;
    for (int k = 0; k < 3; ++k) {
        const double t0 = 0.2, t1 = 2.1;
        double r1[3], F[9], r[3] = {r0s[k][0], r0s[k][1], r0s[k][2]};
        int st = toylc_convective_flow_map(&s, r0s[k], t0, t1, r1, F);
        const int n = 800;
        double h = (t1 - t0) / n;
        for (int m = 0; m < n; ++m) {
            double kk[4][3], q[3];
            static const double c[4] = {0.0, 0.5, 0.5, 1.0};
            for (int l = 0; l < 4; ++l) {
                for (int i = 0; i < 3; ++i) q[i] = r[i] + (l ? c[l] * h * kk[l - 1][i] : 0.0);
                toylc_state u = s;
                toylc_set_time(&u, t0 + (m + c[l]) * h);
                toylc_point pt;
                toylc_eval(&u, q, 0, &pt);
                for (int i = 0; i < 3; ++i) kk[l][i] = pt.jc[i] / pt.J0;
            }
            for (int i = 0; i < 3; ++i) r[i] += h / 6.0 * (kk[0][i] + 2.0 * kk[1][i] + 2.0 * kk[2][i] + kk[3][i]);
        }
        e = fmax(e, st == TOYLC_OK ? fabs(r[0] - r1[0]) + fabs(r[1] - r1[1]) + fabs(r[2] - r1[2]) : 1.0);
        moved = fmax(moved, fabs(r1[0] - r0s[k][0]) + fabs(r1[1] - r0s[k][1]) + fabs(r1[2] - r0s[k][2]));
        for (int i = 0; i < 3; ++i) {
            double a[3], b[3], q[3] = {r0s[k][0], r0s[k][1], r0s[k][2]};
            q[i] += 1e-5;
            toylc_convective_flow_map(&s, q, t0, t1, a, NULL);
            q[i] -= 2e-5;
            toylc_convective_flow_map(&s, q, t0, t1, b, NULL);
            for (int m = 0; m < 3; ++m) ejac = fmax(ejac, fabs((a[m] - b[m]) / 2e-5 - F[3 * m + i]));
        }
        mass = fmax(mass, fabs(density(&s, r1, t1) * det3(F) / density(&s, r0s[k], t0) - 1.0));
        /* the full velocity j / J0 of the driven state against the static velocity's flow, carried by the drive */
        toylc_state still = s;
        still.n_drive = 0;
        double a[3] = {r0s[k][0], r0s[k][1], r0s[k][2]}, Y[3];
        toylc_deform(&s, r0s[k], t0, Y, NULL, NULL);
        rk4(&s, a, t0, t1, 1600);
        rk4(&still, Y, t0, t1, 1600);
        double b[3];
        toylc_undeform(&s, Y, t1, b);
        carried = fmax(carried, fabs(a[0] - b[0]) + fabs(a[1] - b[1]) + fabs(a[2] - b[2]));
        double X[3], r2[3];
        toylc_deform(&s, r0s[k], t0, X, NULL, NULL);
        toylc_undeform(&s, X, t0, r2);
        back = fmax(back, fabs(r2[0] - r0s[k][0]) + fabs(r2[1] - r0s[k][1]) + fabs(r2[2] - r0s[k][2]));
    }
    printf("  convective paths move up to %.2f bohr\n", moved);
    check_le("the inverse deformation: X_t^-1(X_t(r)) = r", back, 1e-14);
    check_le("machinery test: the flow map of jc / J0 vs direct integration", e, 1e-8);
    check_le("its Jacobian vs differences", ejac, 1e-7);
    check_le("it carries the density: J0(r1, t1) det F = J0(r0, t0)", mass, 1e-13);
    check_le("the flow of j / J0 is the static velocity's flow carried by the drive", carried, 1e-8);
}

/* doubling every frequency and halving the time is exact in binary arithmetic */
static void test_scaling(void)
{
    toylc_params p, q;
    state_gauss_contracted(&p);
    add_modes(&p);
    q = p;
    for (int m = 0; m < 3; ++m) q.drive[m].omega *= 2.0;
    toylc_state s, t;
    toylc_build(&p, &s);
    toylc_build(&q, &t);
    toylc_set_time(&s, 0.9);
    toylc_set_time(&t, 0.45);
    int diff = 0;
    for (int k = 0; k < 5; ++k) {
        toylc_point a, b;
        toylc_eval(&s, pts[k], 2, &a);
        toylc_eval(&t, pts[k], 2, &b);
        diff += (a.J0 != b.J0) + (2.0 * a.J0t != b.J0t);
        for (int i = 0; i < 3; ++i) diff += (2.0 * a.jc[i] != b.jc[i]) + (2.0 * a.gt[i] != b.gt[i]);
    }
    check_true("twice every frequency at half the time: same J0, twice d J0/dt and jc, bit for bit", diff == 0);
}

/* spatial inversion: nuclei, fields E, drive centres and shifts reverse; b, spin and rotation axes do not */
static void test_parity(void)
{
    toylc_params p, q;
    state_gauss_contracted(&p);
    p.E[0] = 0.03;
    p.E[2] = -0.05;
    p.e_polar = 0.5;
    p.e_transfer = 0.7;
    p.b[0] = 0.2;
    p.b[1] = -0.3;
    p.b_origin[0] = 0.4;
    add_modes(&p);
    q = p;
    for (int k = 0; k < 3; ++k) {
        q.X[0][k] = -p.X[0][k];
        q.X[1][k] = -p.X[1][k];
        q.E[k] = -p.E[k];
        q.b_origin[k] = -p.b_origin[k];
        for (int m = 0; m < 3; ++m) q.drive[m].center[k] = -p.drive[m].center[k];
        q.drive[0].u[k] = -p.drive[0].u[k]; /* mode 0 is the shift */
    }
    toylc_state s, t;
    int st = toylc_build(&p, &s) | toylc_build(&q, &t);
    toylc_set_time(&s, 0.8);
    toylc_set_time(&t, 0.8);
    double e = st == TOYLC_OK ? 0.0 : 1.0;
    for (int k = 0; k < 5; ++k) {
        double r[3] = {-pts[k][0], -pts[k][1], -pts[k][2]};
        toylc_point a, b;
        toylc_eval(&s, pts[k], 1, &a);
        toylc_eval(&t, r, 1, &b);
        e = fmax(e, fabs(a.J0 - b.J0) / a.J0 + fabs(a.J0t - b.J0t) / a.J0);
        for (int i = 0; i < 3; ++i) e = fmax(e, (fabs(a.j[i] + b.j[i]) + fabs(a.jc[i] + b.jc[i]) + fabs(a.g[i] + b.g[i])) / a.J0);
    }
    check_le("parity: J0 and d J0/dt even, j, jc and grad J0 odd", e, 1e-13);
}

/* to first order in the amplitude the drive displaces the density: d J0 / d amp = -cos(arg) div(J0_s xi) */
static void test_first_order(void)
{
    toylc_params p;
    state_gauss_contracted(&p);
    toylc_state base;
    toylc_build(&p, &base);
    const double t = 0.35, a = 1e-5;
    double worst = 0.0;
    for (int kind = TOYLC_DRIVE_SHIFT; kind <= TOYLC_DRIVE_TWIST; ++kind) {
        toylc_params q = p;
        add_modes(&q);
        q.drive[0] = q.drive[kind - 1];
        q.n_drive = 1;
        const toylc_drive *d = &q.drive[0];
        double cs = cos(d->omega * t + d->phase), w2 = d->width * d->width;
        double un = sqrt(d->u[0] * d->u[0] + d->u[1] * d->u[1] + d->u[2] * d->u[2]);
        for (int k = 0; k < 5; ++k) {
            double J[2];
            for (int m = 0; m < 2; ++m) {
                toylc_params w = q;
                w.drive[0].amp = m ? a : -a;
                toylc_state s;
                toylc_build(&w, &s);
                J[m] = density(&s, pts[k], t);
            }
            toylc_point b;
            toylc_eval(&base, pts[k], 1, &b);
            double x[3], r2 = 0.0, xi[3], div;
            for (int i = 0; i < 3; ++i) {
                x[i] = pts[k][i] - d->center[i];
                r2 += x[i] * x[i];
            }
            double g = exp(-r2 / w2), gg[3] = {-2.0 * x[0] * g / w2, -2.0 * x[1] * g / w2, -2.0 * x[2] * g / w2};
            static const int mm[3][3] = {{0, 3, 4}, {3, 1, 5}, {4, 5, 2}};
            if (kind == TOYLC_DRIVE_SHIFT) {
                for (int i = 0; i < 3; ++i) xi[i] = g * d->u[i];
                div = d->u[0] * gg[0] + d->u[1] * gg[1] + d->u[2] * gg[2];
            } else if (kind == TOYLC_DRIVE_STRAIN) {
                div = g * (d->S[0] + d->S[1] + d->S[2]);
                for (int i = 0; i < 3; ++i) {
                    double h = d->S[mm[i][0]] * x[0] + d->S[mm[i][1]] * x[1] + d->S[mm[i][2]] * x[2];
                    xi[i] = g * h;
                    div += h * gg[i];
                }
            } else {
                for (int i = 0; i < 3; ++i) {
                    int j = (i + 1) % 3, l = (i + 2) % 3;
                    xi[i] = g * (d->u[j] * x[l] - d->u[l] * x[j]) / un;
                }
                div = 0.0;
            }
            double want = -cs * (xi[0] * b.g[0] + xi[1] * b.g[1] + xi[2] * b.g[2] + b.J0 * div);
            worst = fmax(worst, fabs((J[1] - J[0]) / (2.0 * a) - want) / b.J0);
        }
    }
    check_le("small amplitude: d J0 / d amp = -div(J0 xi) for shift, strain and twist", worst, 1e-9);
}

static void test_twist_volume(void)
{
    toylc_params p;
    state_gauss_contracted(&p);
    add_modes(&p);
    p.drive[0] = p.drive[2];
    p.n_drive = 1;
    toylc_state s;
    toylc_build(&p, &s);
    double e = 0.0;
    for (int k = 0; k < 40; ++k) {
        double r[3] = {1.7 * sin(2.3 * k), 1.3 * cos(1.1 * k + 0.4), 0.05 * k - 1.0}, X[3], DX[9];
        toylc_deform(&s, r, 0.13 * k, X, DX, NULL);
        e = fmax(e, fabs(det3(DX) - 1.0));
    }
    check_le("the twist preserves volume: det dX/dr = 1", e, 1e-14);
}

/* a designated change (here a static field) carried by the drive: dJ0 and dj equal the difference of two states */
static void test_driven_delta(void)
{
    toylc_params base, full;
    state_gauss_contracted(&base);
    add_modes(&base);
    full = base;
    full.E[0] = 0.04;
    full.E[1] = -0.02;
    full.e_polar = 0.6;
    full.e_transfer = 0.8;
    toylc_state d, f, b;
    int st = toylc_build_delta(&full, &base, &d) | toylc_build(&full, &f) | toylc_build(&base, &b);
    toylc_set_norm(&d, 1.0, 0.0);
    toylc_set_norm(&f, 1.0, 0.0);
    toylc_set_norm(&b, 1.0, 0.0);
    toylc_set_time(&d, 0.52);
    toylc_set_time(&f, 0.52);
    toylc_set_time(&b, 0.52);
    double e = st == TOYLC_OK ? 0.0 : 1.0, size = 0.0;
    for (int k = 0; k < 5; ++k) {
        toylc_point x, y, z;
        toylc_eval(&d, pts[k], 1, &x);
        toylc_eval(&f, pts[k], 1, &y);
        toylc_eval(&b, pts[k], 1, &z);
        e = fmax(e, fabs(x.dJ0 - (y.J0 - z.J0)) / z.J0 + fabs(x.J0 - y.J0) / z.J0);
        size = fmax(size, fabs(x.dJ0) / z.J0);
        for (int i = 0; i < 3; ++i) {
            e = fmax(e, fabs(x.dj[i] - (y.j[i] - z.j[i])) / z.J0);
            e = fmax(e, fabs(x.dg[i] - (y.g[i] - z.g[i])) / z.J0);
        }
    }
    printf("  the field changes J0 by up to %.3f of itself\n", size);
    check_le("a designated change under the drive vs two driven states", e, 1e-13);
}

/*
 * Cusps of point nuclei in a driven state move with the density, and stop being maxima where the deformation's
 * determinant varies faster than the cusp falls: the finder's decision against sampled one-sided slopes.
 */
static void test_driven_cusps(void)
{
    const double strain[2] = {0.1, 0.42};
    int agree = 1, kept = 0, lost = 0;
    double place = 0.0;
    for (int m = 0; m < 2; ++m) {
        toylc_params p;
        toylc_preset("gatea-slater", &p);
        p.n_drive = 1;
        p.drive[0] = (toylc_drive){TOYLC_DRIVE_STRAIN, {p.X[0][0] + 0.2, p.X[0][1], p.X[0][2]}, 0.4, {0},
                                   {1.0, 1.0, 1.0, 0.0, 0.0, 0.0}, strain[m], 1.0, 0.0};
        toylc_state s;
        int st = toylc_build(&p, &s);
        if (st != TOYLC_OK && st != TOYLC_ENORM) agree = 0;
        /* the built-in seeds are coarse (they miss a ring point of the strongly strained state): add a fine grid */
        static double seeds[3 * 729];
        for (int k = 0; k < 729; ++k) {
            seeds[3 * k] = p.drive[0].center[0] + 0.2 * (k % 9 - 4) + 0.003;
            seeds[3 * k + 1] = p.drive[0].center[1] + 0.2 * (k / 9 % 9 - 4) + 0.007;
            seeds[3 * k + 2] = p.drive[0].center[2] + 0.2 * (k / 81 - 4) + 0.005;
        }
        toylc_cp cp[32];
        int n = toylc_find_cps(&s, 729, seeds, cp, 32);
        int32_t counts[4];
        int ph = toylc_poincare_hopf(cp, n, counts);
        for (int a = 0; a < 2; ++a) {
            double r[3], X[3];
            toylc_undeform(&s, p.X[a], 0.0, r);
            toylc_deform(&s, r, 0.0, X, NULL, NULL);
            place = fmax(place, fabs(X[0] - p.X[a][0]) + fabs(X[1] - p.X[a][1]) + fabs(X[2] - p.X[a][2]));
            double at = density(&s, r, 0.0), up = -HUGE_VAL;
            for (int k = 0; k < 4000; ++k) { /* a Fibonacci sphere */
                double z = 1.0 - (2.0 * k + 1.0) / 4000.0, phi = 2.399963229728653 * k, h = 1e-7;
                double q[3] = {r[0] + h * sqrt(1.0 - z * z) * cos(phi), r[1] + h * sqrt(1.0 - z * z) * sin(phi), r[2] + h * z};
                up = fmax(up, (density(&s, q, 0.0) - at) / (h * at));
            }
            int found = 0;
            for (int k = 0; k < n; ++k)
                if ((cp[k].flags & TOYLC_CP_CUSP) && fabs(cp[k].x[0] - r[0]) + fabs(cp[k].x[1] - r[1]) + fabs(cp[k].x[2] - r[2]) < 1e-12)
                    found = 1;
            printf("  strain %.2f, nucleus %d: largest one-sided slope %+.3f / bohr, reported as a maximum: %s\n",
                   strain[m], a, up, found ? "yes" : "no");
            if (fabs(up) < 0.05 || found != (up < 0.0)) agree = 0;
            kept += found;
            lost += !found;
        }
        printf("  strain %.2f: %d critical points, (n, b, r, c) = (%d, %d, %d, %d), n - b + r - c = %d\n", strain[m], n,
               counts[0], counts[1], counts[2], counts[3], ph);
        if (ph != 1 || counts[0] != 2) agree = 0;
    }
    check_le("the moved nuclei: X_t of the cusp position is the nucleus", place, 1e-14);
    check_true("driven cusps are maxima exactly where the sampled slopes say so", agree && kept && lost);
}

/* with commensurate modes (frequencies 1, 3, 5) the first- and third-order responses average out over a cycle:
 * <J0> - J0_s is second order, with a fourth-order remainder */
static void test_cycle(void)
{
    toylc_params p;
    state_gauss_contracted(&p);
    toylc_state base;
    toylc_build(&p, &base);
    double ratio = 0.0;
    for (int k = 0; k < 3; ++k) {
        double d[2];
        for (int m = 0; m < 2; ++m) {
            toylc_params q = p;
            add_modes(&q);
            for (int n = 0; n < 3; ++n) {
                q.drive[n].omega = 2.0 * n + 1.0; /* all odd: third order averages out too */
                q.drive[n].amp *= m ? 1e-4 : 1e-3;
            }
            toylc_state s;
            toylc_build(&q, &s);
            double sum = 0.0;
            for (int t = 0; t < 32; ++t) sum += density(&s, pts[k], 2.0 * QPI * t / 32.0);
            d[m] = sum / 32.0 - density(&base, pts[k], 0.0);
        }
        ratio = fmax(ratio, fabs(d[0] / d[1] / 100.0 - 1.0));
    }
    check_le("cycle average: <J0> - J0_s is second order, |ratio(1e-3, 1e-4) / 100 - 1|", ratio, 1e-4);
}

static void test_flow_map(void)
{
    toylc_params p;
    toylc_preset("drive-axial", &p);
    toylc_state s;
    toylc_build(&p, &s);
    check_true("drive-axial is an axial state", s.axial);
    const double r0s[4][3] = {{0.5, 0.2, -0.4}, {-0.3, 0.8, 0.9}, {1.1, -0.6, 0.1}, {0.15, 0.05, -1.2}};
    double e = 0.0, ejac = 0.0, group = 0.0, rot = 0.0, mass = 0.0;
    for (int k = 0; k < 4; ++k) {
        double r1[3], F[9], r[3] = {r0s[k][0], r0s[k][1], r0s[k][2]};
        const double t0 = 0.2, t1 = 3.4;
        int st = toylc_flow_map(&s, r0s[k], t0, t1, r1, F);
        rk4(&s, r, t0, t1, 1600);
        double d = fabs(r[0] - r1[0]) + fabs(r[1] - r1[1]) + fabs(r[2] - r1[2]);
        e = fmax(e, st == TOYLC_OK ? d : 1.0);
        rot = fmax(rot, fabs(r1[0] - r0s[k][0]) + fabs(r1[1] - r0s[k][1]));
        for (int i = 0; i < 3; ++i) {
            double a[3], b[3], q[3] = {r0s[k][0], r0s[k][1], r0s[k][2]};
            q[i] += 1e-5;
            toylc_flow_map(&s, q, t0, t1, a, NULL);
            q[i] -= 2e-5;
            toylc_flow_map(&s, q, t0, t1, b, NULL);
            for (int n = 0; n < 3; ++n) ejac = fmax(ejac, fabs((a[n] - b[n]) / 2e-5 - F[3 * n + i]));
        }
        mass = fmax(mass, fabs(density(&s, r1, t1) * det3(F) / density(&s, r0s[k], t0) - 1.0));
        double mid[3], end[3];
        toylc_flow_map(&s, r0s[k], t0, 1.5, mid, NULL);
        toylc_flow_map(&s, mid, 1.5, t1, end, NULL);
        group = fmax(group, fabs(end[0] - r1[0]) + fabs(end[1] - r1[1]) + fabs(end[2] - r1[2]));
    }
    printf("  paths move up to %.2f bohr across the axis; RK4 with 1600 steps\n", rot);
    check_le("flow map of j / J0 vs direct integration", e, 1e-8);
    check_le("its Jacobian vs differences", ejac, 1e-7);
    check_le("flow maps compose", group, 1e-13);
    check_le("and carry the density: J0(r1, t1) det F = J0(r0, t0)", mass, 1e-13);
    double Y[3] = {0.0, 0.0, 0.35}, r0[3], r1[3], F[9], r[3];
    toylc_undeform(&s, Y, 0.2, r0);
    int st = toylc_flow_map(&s, r0, 0.2, 1.2, r1, F);
    memcpy(r, r0, sizeof r);
    rk4(&s, r, 0.2, 1.2, 600);
    check_le("a path through the axis of the static state", st == TOYLC_OK ? fabs(r[0] - r1[0]) + fabs(r[1] - r1[1]) + fabs(r[2] - r1[2]) : 1.0, 1e-8);
    toylc_preset("drive-gauss", &p);
    toylc_build(&p, &s);
    check_true("a tilted state has no exact flow map", toylc_flow_map(&s, r0, 0.0, 1.0, r1, NULL) == TOYLC_ENOREF);
}

/* the image of the static surface moves with the flow (material) but is not zero-flux unless the deformation is
 * uniform */
static void test_surfaces(void)
{
    double zf[2], mat[2];
    for (int m = 0; m < 2; ++m) {
        toylc_params p;
        toylc_preset("drive-axial", &p);
        p.n_drive = 1;
        if (m == 0) p.drive[0] = (toylc_drive){TOYLC_DRIVE_STRAIN, {0.0, 0.0, 0.1}, HUGE_VAL, {0}, {0.1, 0.1, 0.5, 0, 0, 0}, 0.6, 1.0, 0.4};
        else p.drive[0] = (toylc_drive){TOYLC_DRIVE_SHIFT, {0.3, 0.2, 0.1}, 1.0, {0.0, 0.4, 0.9}, {0}, 0.5, 1.0, 0.4};
        toylc_state s;
        toylc_build(&p, &s);
        /* the static interatomic surface: for this equal-exponent pair the plane z = zs through the static bond point */
        toylc_state st = s;
        st.n_drive = 0;
        toylc_cp cp[32];
        int n = toylc_find_cps(&st, 0, NULL, cp, 32);
        double zs = NAN;
        for (int k = 0; k < n; ++k)
            if (cp[k].signature == -1) zs = cp[k].x[2];
        toylc_set_time(&s, 0.8);
        zf[m] = mat[m] = 0.0;
        for (int k = 0; k < 6; ++k) {
            double Y[3] = {0.3 * cos(k), 0.5 * sin(2.0 * k) + 0.2, zs}, r[3], X[3], DX[9], Xt[3];
            toylc_undeform(&s, Y, 0.8, r);
            toylc_deform(&s, r, 0.8, X, DX, Xt);
            double nn[3] = {DX[6], DX[7], DX[8]}; /* gradient of X_z(r) */
            double len = sqrt(nn[0] * nn[0] + nn[1] * nn[1] + nn[2] * nn[2]);
            toylc_point q;
            toylc_eval(&s, r, 1, &q);
            /* surface velocity along the normal from the level set X_z(r, t) = zs: n . v = -X_z,t / |grad X_z| */
            double vn = -Xt[2] / len, jn = (nn[0] * q.j[0] + nn[1] * q.j[1] + nn[2] * q.j[2]) / len;
            double g = sqrt(q.g[0] * q.g[0] + q.g[1] * q.g[1] + q.g[2] * q.g[2]);
            zf[m] = fmax(zf[m], fabs(nn[0] * q.g[0] + nn[1] * q.g[1] + nn[2] * q.g[2]) / (len * g));
            mat[m] = fmax(mat[m], fabs(jn - q.J0 * vn) / (q.J0 * (fabs(vn) + 1.0)));
        }
    }
    check_le("uniform axial strain: the image of the static plane is zero-flux for J0(t)", zf[0], 1e-14);
    check_le("and material: no flux of j relative to it", mat[0], 1e-14);
    check_le("localised shift: the image of the static plane is still material", mat[1], 1e-14);
    printf("  localised shift: |n . grad J0| / |grad J0| on the material surface up to %.3f\n", zf[1]);
    check_true("but no longer zero-flux: Lagrangian and instantaneous surfaces part", zf[1] > 1e-2);
}

/* a bond point of the driven density moves with -H^-1 d/dt grad J0 */
static void test_moving_cp(void)
{
    toylc_params p;
    toylc_preset("drive-gauss", &p);
    toylc_state s;
    toylc_build(&p, &s);
    toylc_cp c, a, b;
    double seed[3] = {0.1, -0.2, 0.3}, t = 0.6, h = 1e-4;
    toylc_set_time(&s, t);
    int st = toylc_newton(&s, seed, &c);
    toylc_state u = s;
    toylc_set_time(&u, t + h);
    st |= toylc_newton(&u, c.x, &a);
    toylc_set_time(&u, t - h);
    st |= toylc_newton(&u, c.x, &b);
    toylc_point q;
    toylc_eval(&s, c.x, 2, &q);
    double H[9], w[3], V[9], v[3] = {0, 0, 0}, err = 0.0, speed = 0.0;
    for (int i = 0; i < 3; ++i)
        for (int k = 0; k < 3; ++k) H[3 * i + k] = toylc_h(q.H, i, k);
    toylc_eig3(H, w, V);
    for (int m = 0; m < 3; ++m) {
        double vg = V[m] * q.gt[0] + V[3 + m] * q.gt[1] + V[6 + m] * q.gt[2];
        for (int i = 0; i < 3; ++i) v[i] -= V[3 * i + m] * vg / w[m];
    }
    for (int i = 0; i < 3; ++i) {
        err = fmax(err, fabs((a.x[i] - b.x[i]) / (2.0 * h) - v[i]));
        speed = fmax(speed, fabs(v[i]));
    }
    printf("  bond point speed %.3f bohr per unit time\n", speed);
    check_true("the bond point is found at three times", st == TOYLC_OK && c.signature == -1);
    check_le("its velocity is -H^-1 d grad J0/dt", err, 1e-6);
}

/*
 * Nodes. u = j / J0 can only be singular where J0 vanishes. At finite c, |j| <= c J0 exactly, so |u| <= c wherever
 * J0 > 0. For antibonding weights psi_L vanishes on the midplane: at c = inf |u| diverges there like 1 / distance
 * when the spin lies in the plane, and stays bounded for a spin along the axis; at physical c it peaks at c.
 */
static void test_nodes(void)
{
    double ratio[2], peak = 0.0, bound = 0.0;
    for (int m = 0; m < 2; ++m) {
        toylc_params p;
        toylc_params_default(&p);
        p.c = HUGE_VAL;
        p.w_re[1] = -1.0;
        if (m == 0) { p.chi_re[0] = p.chi_re[1] = 1.0; } /* spin along x, in the nodal plane */
        toylc_state s;
        toylc_build(&p, &s);
        double u[2];
        for (int k = 0; k < 2; ++k) {
            double r[3] = {0.4, 0.3, k ? 1e-5 : 1e-3}, v[3];
            velocity(&s, r, 0.0, v);
            u[k] = sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
        }
        ratio[m] = u[1] / u[0];
        if (m == 0) {
            toylc_params q = p;
            q.c = TOYLC_C_LIGHT;
            toylc_state t;
            toylc_build(&q, &t);
            for (int k = 0; k <= 4000; ++k) {
                double d = 1e-6 * pow(1e5, k / 4000.0), r[3] = {0.4, 0.3, d}, v[3];
                velocity(&t, r, 0.0, v);
                peak = fmax(peak, sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]) / TOYLC_C_LIGHT);
            }
        }
    }
    toylc_params p;
    state_gauss_contracted(&p);
    p.w_re[1] = -p.w_re[1];
    p.b[0] = 0.4;
    toylc_state s;
    toylc_build(&p, &s);
    for (int k = 0; k < 400; ++k) {
        double r[3] = {sin(7.1 * k) * 1.5, cos(3.3 * k), 0.02 * sin(1.9 * k) * k / 40.0}, v[3];
        velocity(&s, r, 0.0, v);
        bound = fmax(bound, sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]) / p.c);
    }
    printf("  |u| at 1e-5 / at 1e-3 from the node: spin in the plane %.2f, along the axis %.4f; peak |u| / c = %.6f\n",
           ratio[0], ratio[1], peak);
    check_le("spin in the nodal plane, c = inf: |u| grows as 1 / distance", fabs(ratio[0] / 100.0 - 1.0), 1e-3);
    check_le("spin along the axis, c = inf: |u| stays bounded", fabs(ratio[1] - 1.0), 1e-3);
    check_le("physical c: the peak next to the node is c", fabs(peak - 1.0), 1e-4);
    check_le("|j| <= c J0 at finite c (largest |u| / c on random points)", bound, 1.0 + 1e-12);
}

static void test_drive_guards(void)
{
    toylc_params p, q;
    toylc_state s, t;
    /* scale-safe drive axis u at 1e-200 and 1e200 */
    toylc_preset("base-gauss", &p);
    p.n_drive = 2;
    p.drive[0] = (toylc_drive){TOYLC_DRIVE_TWIST, {0.0, 0.0, 0.0}, 1.5, {1.0, 0.0, 0.0}, {0}, 0.4, 1.1, 0.2};
    p.drive[1] = (toylc_drive){TOYLC_DRIVE_ROTATE, {0.1, -0.1, 0.0}, 1.0, {1.0, 1.0, 1.0}, {0}, 0.0, 0.7, 0.3};
    q = p;
    q.drive[0].u[0] = 1e-200;
    q.drive[1].u[0] = q.drive[1].u[1] = q.drive[1].u[2] = 1e200;
    int sb1 = toylc_build(&p, &s), sb2 = toylc_build(&q, &t);
    toylc_set_time(&s, 0.6);
    toylc_set_time(&t, 0.6);
    toylc_point pa, pb;
    toylc_eval(&s, pts[0], 1, &pa);
    toylc_eval(&t, pts[0], 1, &pb);
    toylc_params bad = p;
    bad.n_drive = 1;
    bad.drive[0] = (toylc_drive){TOYLC_DRIVE_SHIFT, {0}, 1.0, {1e-200, 0.0, 0.0}, {0}, 1e205, 1.0, 0.0};
    check_le("drive axis u at 1e-200 and 1e200 matches unit axis, and non-invertible subnormal shift refused",
             (sb1 == TOYLC_OK && sb2 == TOYLC_OK && toylc_build(&bad, &t) == TOYLC_EINVAL)
                 ? fabs(pa.J0 - pb.J0) / pa.J0
                 : 1.0,
             1e-14);

    /* toylc_undeform and flow maps reject NaN inputs */
    double r_out[3], F_out[9];
    const double nan_x[3] = {NAN, 0.0, 0.0}, ok_x[3] = {0.2, -0.1, 0.3};
    toylc_preset("base-gauss", &q);
    toylc_build(&q, &t);
    int un1 = toylc_undeform(&s, nan_x, 0.5, r_out) == TOYLC_EINVAL &&
              toylc_undeform(&s, ok_x, NAN, r_out) == TOYLC_EINVAL &&
              toylc_undeform(&t, nan_x, 0.5, r_out) == TOYLC_EINVAL &&
              toylc_undeform(&t, ok_x, NAN, r_out) == TOYLC_EINVAL;
    toylc_preset("drive-axial", &p);
    toylc_build(&p, &s);
    int fm_nan = toylc_flow_map(&s, nan_x, 0.0, 1.0, r_out, F_out) == TOYLC_EINVAL &&
                 toylc_flow_map(&s, ok_x, NAN, 1.0, r_out, F_out) == TOYLC_EINVAL &&
                 toylc_flow_map(&s, ok_x, 0.0, NAN, r_out, F_out) == TOYLC_EINVAL &&
                 toylc_convective_flow_map(&s, nan_x, 0.0, 1.0, r_out, F_out) == TOYLC_EINVAL;
    check_true("toylc_undeform and flow maps return TOYLC_EINVAL on NaN inputs", un1 && fm_nan);

    /* toylc_flow_map returns TOYLC_ENOREF on nodal points (J0 = 0) of axial antibonding states */
    toylc_params_default(&p);
    p.c = HUGE_VAL;
    p.w_re[1] = -1.0;
    p.b[2] = 0.1;
    toylc_build(&p, &s);
    const double node_off[3] = {0.4, 0.3, 0.0}, node_ax[3] = {0.0, 0.0, 0.0};
    check_true("toylc_flow_map returns TOYLC_ENOREF on off-axis and on-axis nodal points",
               s.axial && toylc_flow_map(&s, node_off, 0.0, 1.0, r_out, F_out) == TOYLC_ENOREF &&
                   toylc_flow_map(&s, node_ax, 0.0, 1.0, r_out, F_out) == TOYLC_ENOREF);

    /* zero-amplitude drive matches static at order 0 except pt.source */
    toylc_preset("gatea-gauss-tilted", &p);
    q = p;
    add_modes(&q);
    for (int m = 0; m < 3; ++m) q.drive[m].amp = 0.0;
    toylc_build(&p, &s);
    toylc_build(&q, &t);
    toylc_eval(&s, pts[0], 0, &pa);
    toylc_eval(&t, pts[0], 0, &pb);
    check_true("zero-amplitude drive at order 0 matches static J0/j while pt.source is finite vs NaN",
               pa.J0 == pb.J0 && pa.dJ0 == pb.dJ0 && pa.j[0] == pb.j[0] && isnan(pa.source) && isfinite(pb.source));
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    test_null();
    toylc_params p;
    toylc_preset("gatea-gauss-tilted", &p);
    p.hf_eps[0] = -0.02;
    add_modes(&p);
    test_state("real weights, no field: spin current only", &p, 0);
    state_gauss_contracted(&p);
    add_modes(&p);
    test_state("complex weights: the static current is not solenoidal", &p, 1);
    toylc_preset("b-gauss", &p);
    add_modes(&p);
    test_state("magnetic field across the axis (London orbitals)", &p, 1);
    state_slater_spin(&p, 0.3, TOYLC_C_LIGHT);
    for (int n = 0; n < 2; ++n) p.w_im[n] = 0.0;
    add_modes(&p);
    test_state("smoothed Slaters, real weights", &p, 0);
    test_charge();
    test_orders();
    test_symmetries();
    test_parity();
    test_scaling();
    test_cycle();
    test_uniform();
    test_first_order();
    test_twist_volume();
    test_convective();
    test_flow_map();
    test_driven_delta();
    test_driven_cusps();
    test_surfaces();
    test_moving_cp();
    test_nodes();
    test_drive_guards();
    return check_report("test_drive");
}
