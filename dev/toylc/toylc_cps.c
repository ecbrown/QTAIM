/*
 * toylc_cps.c -- critical points of the selector J0, found numerically: damped Newton from fixed seeds. Nothing here
 * is certified and completeness is not claimed.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <string.h>

#include "toylc_internal.h"

#define CP_RTOL 1e-8 /* an eigenvalue below this fraction of the largest counts as zero */

void toylc_eig3(const double A[9], double w[3], double V[9])
{
    double M[9];
    memcpy(M, A, sizeof M);
    memset(V, 0, 9 * sizeof *V);
    V[0] = V[4] = V[8] = 1.0;
    for (int sweep = 0; sweep < 60; ++sweep) {
        double off = fabs(M[1]) + fabs(M[2]) + fabs(M[5]);
        double dia = fabs(M[0]) + fabs(M[4]) + fabs(M[8]);
        if (off <= 1e-18 * dia || off == 0.0) break;
        static const int pr[3][2] = {{0, 1}, {0, 2}, {1, 2}};
        for (int s = 0; s < 3; ++s) {
            int p = pr[s][0], q = pr[s][1];
            double apq = M[3 * p + q];
            if (apq == 0.0) continue;
            double th = (M[3 * q + q] - M[3 * p + p]) / (2.0 * apq);
            double t = (th >= 0 ? 1.0 : -1.0) / (fabs(th) + sqrt(th * th + 1.0));
            double c = 1.0 / sqrt(t * t + 1.0), sn = t * c;
            for (int k = 0; k < 3; ++k) {
                double a = M[3 * k + p], b = M[3 * k + q];
                M[3 * k + p] = c * a - sn * b;
                M[3 * k + q] = sn * a + c * b;
            }
            for (int k = 0; k < 3; ++k) {
                double a = M[3 * p + k], b = M[3 * q + k];
                M[3 * p + k] = c * a - sn * b;
                M[3 * q + k] = sn * a + c * b;
            }
            for (int k = 0; k < 3; ++k) {
                double a = V[3 * k + p], b = V[3 * k + q];
                V[3 * k + p] = c * a - sn * b;
                V[3 * k + q] = sn * a + c * b;
            }
        }
    }
    for (int i = 0; i < 3; ++i) w[i] = M[4 * i];
    for (int i = 0; i < 2; ++i)
        for (int j = i + 1; j < 3; ++j)
            if (w[j] < w[i]) {
                double t = w[i]; w[i] = w[j]; w[j] = t;
                for (int k = 0; k < 3; ++k) {
                    t = V[3 * k + i]; V[3 * k + i] = V[3 * k + j]; V[3 * k + j] = t;
                }
            }
}

static void full_h(const double H[6], double M[9])
{
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) M[3 * i + j] = toylc_h(H, i, j);
}

static void classify(const toylc_point *pt, const double x[3], toylc_cp *cp)
{
    double M[9], V[9];
    memset(cp, 0, sizeof *cp);
    memcpy(cp->x, x, sizeof cp->x);
    cp->J0 = pt->J0;
    cp->nucleus = -1;
    full_h(pt->H, M);
    toylc_eig3(M, cp->eig, V);
    double big = fmax(fabs(cp->eig[0]), fabs(cp->eig[2]));
    for (int k = 0; k < 3; ++k) {
        if (fabs(cp->eig[k]) > CP_RTOL * big) {
            ++cp->rank;
            cp->signature += cp->eig[k] > 0 ? 1 : -1;
        }
    }
    if (cp->rank < 3) cp->flags |= TOYLC_CP_DEGENERATE;
    if (cp->J0 < TOYLC_CP_FLOOR) cp->flags |= TOYLC_CP_BELOW_FLOOR;
}

int32_t toylc_newton(const toylc_state *s, const double seed[3], toylc_cp *cp)
{
    double x[3] = {seed[0], seed[1], seed[2]};
    toylc_point pt;
    for (int it = 0; it < 100; ++it) {
        if (toylc_eval(s, x, 2, &pt) != TOYLC_OK || !(pt.J0 > 1e-30)) return TOYLC_EINVAL;
        double M[9], w[3], V[9], d[3] = {0.0, 0.0, 0.0};
        full_h(pt.H, M);
        toylc_eig3(M, w, V);
        double big = fmax(fabs(w[0]), fabs(w[2]));
        if (!(big > 0.0)) return TOYLC_EINVAL;
        for (int k = 0; k < 3; ++k) {
            if (fabs(w[k]) <= 1e-12 * big) continue;
            double vg = V[k] * pt.g[0] + V[3 + k] * pt.g[1] + V[6 + k] * pt.g[2];
            for (int i = 0; i < 3; ++i) d[i] -= V[3 * i + k] * vg / w[k];
        }
        double len = sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        if (len > 0.25) {
            for (int i = 0; i < 3; ++i) d[i] *= 0.25 / len;
        }
        for (int i = 0; i < 3; ++i) x[i] += d[i];
        double far = fabs(x[0] - seed[0]) + fabs(x[1] - seed[1]) + fabs(x[2] - seed[2]);
        if (!(far < 30.0)) return TOYLC_EINVAL;
        if (len < 1e-11) {
            if (toylc_eval(s, x, 2, &pt) != TOYLC_OK) return TOYLC_EINVAL;
            double g = sqrt(pt.g[0] * pt.g[0] + pt.g[1] * pt.g[1] + pt.g[2] * pt.g[2]);
            if (!(g <= 1e-8 * pt.J0)) return TOYLC_EINVAL;
            classify(&pt, x, cp);
            return TOYLC_OK;
        }
    }
    return TOYLC_EINVAL;
}

/*
 * A monotone ascent of J0 from x: Newton steps where the Hessian is negative definite, gradient steps otherwise, each
 * halved until J0 rises. It stops where a step shorter than 1e-9 bohr, or no step, raises J0.
 */
static int32_t ascend(const toylc_state *s, double x[3])
{
    toylc_point pt, next;
    if (toylc_eval(s, x, 2, &pt) != TOYLC_OK || !(pt.J0 > 1e-30)) return TOYLC_EINVAL;
    double h = 0.25; /* the length of a gradient step */
    for (int it = 0; it < 200; ++it) {
        double M[9], w[3], V[9], d[3] = {0.0, 0.0, 0.0};
        full_h(pt.H, M);
        toylc_eig3(M, w, V);
        int newton = w[2] < 0.0;
        if (newton) {
            for (int k = 0; k < 3; ++k) {
                double vg = V[k] * pt.g[0] + V[3 + k] * pt.g[1] + V[6 + k] * pt.g[2];
                for (int i = 0; i < 3; ++i) d[i] -= V[3 * i + k] * vg / w[k];
            }
        } else {
            double g = sqrt(pt.g[0] * pt.g[0] + pt.g[1] * pt.g[1] + pt.g[2] * pt.g[2]);
            if (!(g > 0.0)) return TOYLC_OK;
            for (int i = 0; i < 3; ++i) d[i] = h * pt.g[i] / g;
        }
        double len = sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]), t = len > 0.25 ? 0.25 / len : 1.0;
        int rose = 0;
        for (; t * len >= 1e-9; t *= 0.5) {
            double y[3] = {x[0] + t * d[0], x[1] + t * d[1], x[2] + t * d[2]};
            if (toylc_eval(s, y, 2, &next) == TOYLC_OK && next.J0 > pt.J0) {
                memcpy(x, y, sizeof y);
                pt = next;
                rose = 1;
                break;
            }
        }
        if (!rose) return TOYLC_OK;
        if (!newton) h = fmin(0.25, 2.0 * t * len);
    }
    return TOYLC_OK;
}

/* point-nucleus Slater centres */
static int cusp_centres(const toylc_state *s, double X[][3], int max)
{
    int n = 0;
    for (int32_t i = 0; i < s->n_prim; ++i) {
        toylc_prim full; /* with the perturbation's change applied */
        toylc_prim_full(&s->prim[i], &full);
        const toylc_prim *p = &full;
        if (p->kind != TOYLC_SLATER || p->a != 0.0) continue;
        int seen = 0;
        for (int k = 0; k < n; ++k)
            if (toylc_same_doubles(X[k], p->X, 3)) seen = 1;
        if (!seen && n < max) memcpy(X[n++], p->X, sizeof p->X);
    }
    return n;
}

/*
 * Where the static point X sits in a driven state at its time (r), and w = (dX/dr)^-T grad ln det dX/dr there: near r
 * the density is the static one at X(r) times det dX/dr, which adds |psi|^2 w to the smooth gradient in X. For static
 * states r = X and w = 0.
 */
static int32_t moved(const toylc_state *s, const double X[3], double r[3], double w[3])
{
    memcpy(r, X, 3 * sizeof *r);
    w[0] = w[1] = w[2] = 0.0;
    if (s->n_drive == 0) return TOYLC_OK;
    int32_t st = toylc_undeform(s, X, s->t, r);
    if (st != TOYLC_OK) return st;
    tj Y[3], Yt[3], A[9], det;
    toylc_drive_jets(s, r, s->t, 2, Y, Yt);
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) tj_deriv(&A[3 * i + j], &Y[i], j, 2);
    tj_zero(&det, 1);
    for (int k = 0; k < 3; ++k) {
        tj m;
        int a = (k + 1) % 3, b = (k + 2) % 3;
        tj_zero(&m, 1);
        tj_mla(&m, 1.0, &A[3 + a], &A[6 + b], 1);
        tj_mla(&m, -1.0, &A[3 + b], &A[6 + a], 1);
        tj_mla(&det, 1.0, &A[k], &m, 1);
    }
    /* solve (dX/dr)^T w = grad ln det */
    double T[9], b[3] = {det.c[1] / det.c[0], det.c[2] / det.c[0], det.c[3] / det.c[0]};
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) T[3 * i + j] = A[3 * j + i].c[0];
    double c[9] = {T[4] * T[8] - T[5] * T[7], T[2] * T[7] - T[1] * T[8], T[1] * T[5] - T[2] * T[4],
                   T[5] * T[6] - T[3] * T[8], T[0] * T[8] - T[2] * T[6], T[2] * T[3] - T[0] * T[5],
                   T[3] * T[7] - T[4] * T[6], T[1] * T[6] - T[0] * T[7], T[0] * T[4] - T[1] * T[3]};
    double dt = T[0] * c[0] + T[1] * c[3] + T[2] * c[6];
    for (int i = 0; i < 3; ++i) w[i] = (c[3 * i] * b[0] + c[3 * i + 1] * b[1] + c[3 * i + 2] * b[2]) / dt;
    return TOYLC_OK;
}

/*
 * Whether the cusp at the static point X is a maximum of the large-component density: along a unit vector u the
 * one-sided slope of |psi|^2 is 2 Re psi^+ (-sum_at_X zeta psi_p + u . grad_smooth psi), negative for every u when the
 * isotropic part outweighs the length of the smooth gradient (plus |psi|^2 w for a driven state). margin is that
 * difference over |psi|^2.
 */
static int cusp_is_maximum(const toylc_state *s, const double X[3], const double w[3], double *margin)
{
    double pr[2] = {0, 0}, pi[2] = {0, 0}, zr[2] = {0, 0}, zi[2] = {0, 0}, gr[3][2] = {{0}}, gi[3][2] = {{0}};
    for (int32_t i = 0; i < s->n_prim; ++i) {
        toylc_prim full; /* with the perturbation's change applied */
        toylc_prim_full(&s->prim[i], &full);
        const toylc_prim *p = &full;
        tjc f;
        int here = p->kind == TOYLC_SLATER && p->a == 0.0 && toylc_same_doubles(X, p->X, 3);
        toylc_prim_jet(p, X, 1, &f);
        for (int a = 0; a < 2; ++a) {
            double vr = p->Cr[a] * f.re[0] - p->Ci[a] * f.im[0], vi = p->Cr[a] * f.im[0] + p->Ci[a] * f.re[0];
            pr[a] += vr;
            pi[a] += vi;
            if (here) {
                zr[a] += p->zeta * vr;
                zi[a] += p->zeta * vi;
            }
            /* with the cusp term taken out (its jet is zero at its own centre) this is the smooth gradient */
            for (int k = 0; k < 3; ++k) {
                gr[k][a] += p->Cr[a] * f.re[1 + k] - p->Ci[a] * f.im[1 + k];
                gi[k][a] += p->Cr[a] * f.im[1 + k] + p->Ci[a] * f.re[1 + k];
            }
        }
    }
    double iso = 0.0, n2 = 0.0, g2 = 0.0;
    for (int a = 0; a < 2; ++a) {
        iso += 2.0 * (pr[a] * zr[a] + pi[a] * zi[a]);
        n2 += pr[a] * pr[a] + pi[a] * pi[a];
    }
    for (int k = 0; k < 3; ++k) {
        double d = n2 * w[k];
        for (int a = 0; a < 2; ++a) d += 2.0 * (pr[a] * gr[k][a] + pi[a] * gi[k][a]);
        g2 += d * d;
    }
    *margin = n2 > 0.0 ? (iso - sqrt(g2)) / n2 : 0.0;
    return n2 > 0.0 && iso > sqrt(g2);
}

static int32_t add_cp(toylc_cp *cp, int32_t n, int32_t max, const toylc_cp *c)
{
    for (int32_t k = 0; k < n; ++k) {
        double dx = c->x[0] - cp[k].x[0], dy = c->x[1] - cp[k].x[1], dz = c->x[2] - cp[k].x[2];
        if (dx * dx + dy * dy + dz * dz < 1e-12) return n;
    }
    if (n < max) cp[n++] = *c;
    return n;
}

static int near_cusp(const double x[3], double at[8][3], int nc)
{
    for (int k = 0; k < nc; ++k)
        if (fabs(x[0] - at[k][0]) + fabs(x[1] - at[k][1]) + fabs(x[2] - at[k][2]) < 1e-6) return 1;
    return 0;
}

int32_t toylc_find_cps(const toylc_state *s, int32_t n_extra, const double *extra_xyz, toylc_cp *cp, int32_t max_cp)
{
    if (n_extra < 0 || max_cp <= 0 || (n_extra > 0 && !extra_xyz)) return 0;
    double cx[8][3];
    int nc = cusp_centres(s, cx, 8);
    int32_t n = 0;
    double at[8][3]; /* where the cusps are now */
    for (int k = 0; k < nc; ++k) {
        double margin, w[3];
        if (moved(s, cx[k], at[k], w) != TOYLC_OK || !cusp_is_maximum(s, cx[k], w, &margin)) continue;
        toylc_cp c;
        memset(&c, 0, sizeof c);
        memcpy(c.x, at[k], sizeof c.x);
        toylc_point pt;
        toylc_eval(s, at[k], 0, &pt);
        if (s->kappa + s->kappa_delta == 0.0 && !(pt.J0 > 1e-30)) continue;
        c.J0 = s->kappa + s->kappa_delta == 0.0 ? pt.J0 : NAN; /* at finite c J0 has no value on a point nucleus */
        c.signature = -3;
        c.rank = 3;
        c.flags = TOYLC_CP_CUSP;
        c.nucleus = toylc_same_doubles(cx[k], s->X[0], 3) ? 0 : 1;
        n = add_cp(cp, n, max_cp, &c);
    }
    double mid[3];
    for (int i = 0; i < 3; ++i) mid[i] = 0.5 * (s->X[0][i] + s->X[1][i]);
    const int64_t n_axis = 9, n_g = 5, n_builtin = 2 + n_axis + n_g * n_g * n_g;
    int64_t total = n_builtin + (int64_t)n_extra;
    for (int64_t q = 0; q < total; ++q) {
        double x[3];
        if (q < 2) {
            for (int i = 0; i < 3; ++i) x[i] = s->X[q][i] + 0.013 * (i + 1);
        } else if (q < 2 + n_axis) {
            double u = (double)(q - 1) / (double)(n_axis + 1);
            for (int i = 0; i < 3; ++i) x[i] = (1.0 - u) * s->X[0][i] + u * s->X[1][i];
        } else if (q < n_builtin) {
            int m = (int)(q - 2 - n_axis);
            int a = m % 5, b = (m / 5) % 5, c = m / 25;
            x[0] = mid[0] + 1.0 * (a - 2) + 0.071;
            x[1] = mid[1] + 1.0 * (b - 2) + 0.043;
            x[2] = mid[2] + 1.0 * (c - 2) + 0.029;
        } else {
            memcpy(x, extra_xyz + 3 * (q - n_builtin), sizeof x);
        }
        if (s->n_drive > 0 && q < 2 + n_axis) {
            /* the nuclear and axis seeds move with the density */
            double r[3];
            if (toylc_undeform(s, x, s->t, r) == TOYLC_OK) memcpy(x, r, sizeof x);
        }
        toylc_cp c;
        if (toylc_newton(s, x, &c) != TOYLC_OK) continue;
        if (!near_cusp(c.x, at, nc)) n = add_cp(cp, n, max_cp, &c);
    }
    /* At a sharply smoothed nucleus Newton converges only from within about the smoothing length of the maximum, and
     * every seed above can miss it. An ascent from each nucleus itself finds it; coming last, it changes nothing the
     * seeds above find. A point nucleus has no derivatives on its centre and is handled as a cusp. */
    for (int q = 0; q < 2; ++q) {
        double x[3], w[3];
        if (moved(s, s->X[q], x, w) != TOYLC_OK || ascend(s, x) != TOYLC_OK) continue;
        toylc_cp c;
        if (toylc_newton(s, x, &c) != TOYLC_OK) continue;
        if (!near_cusp(c.x, at, nc)) n = add_cp(cp, n, max_cp, &c);
    }
    return n;
}

/* n - b + r - c over the nondegenerate points that carry none of the flags in skip */
static int32_t euler_sum(const toylc_cp *cp, int32_t n, int32_t skip, int32_t counts[4])
{
    int32_t c[4] = {0, 0, 0, 0};
    for (int32_t k = 0; k < n; ++k) {
        if (cp[k].flags & (TOYLC_CP_DEGENERATE | skip)) continue;
        ++c[(cp[k].signature + 3) / 2];
    }
    if (counts) memcpy(counts, c, sizeof c);
    return c[0] - c[1] + c[2] - c[3];
}

int32_t toylc_poincare_hopf(const toylc_cp *cp, int32_t n, int32_t counts[4])
{
    return euler_sum(cp, n, 0, counts);
}

int32_t toylc_poincare_hopf_above(const toylc_cp *cp, int32_t n, int32_t counts[4], int32_t *n_below)
{
    if (n_below) {
        *n_below = 0;
        for (int32_t k = 0; k < n; ++k) *n_below += (cp[k].flags & TOYLC_CP_BELOW_FLOOR) != 0;
    }
    return euler_sum(cp, n, TOYLC_CP_BELOW_FLOOR, counts);
}
