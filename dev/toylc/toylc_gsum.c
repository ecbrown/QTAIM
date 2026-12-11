/*
 * toylc_gsum.c -- a positively weighted sum of spherical Gaussians with dyadic rational parameters: the model class
 * GModel of the Lean certificate statements (sum_a w_a exp(-alpha_a |x - A_a|^2), positive rational w and alpha; see
 * TOY_LC.md). Evaluation by jets; critical points by damped Newton from fixed seeds, found numerically and not
 * certified here.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <string.h>

#include "toylc_internal.h"

int32_t toylc_gsum_preset(const char *name, toylc_gsum *g)
{
    memset(g, 0, sizeof *g);
    if (strcmp(name, "tetra") != 0) return TOYLC_EINVAL;
    /* four centres, not coplanar, unequal weights and exponents: no symmetry; every parameter a dyadic rational */
    static const double w[4] = {1.0, 0.875, 1.125, 0.75}, al[4] = {1.25, 1.5, 1.375, 1.625};
    static const double A[4][3] = {{0.0, 0.0, 0.0}, {2.25, 0.125, -0.0625}, {1.0625, 1.9375, 0.1875}, {1.1875, 0.6875, 1.8125}};
    g->n = 4;
    memcpy(g->w, w, sizeof w);
    memcpy(g->alpha, al, sizeof al);
    memcpy(g->A, A, sizeof A);
    return TOYLC_OK;
}

static int valid(const toylc_gsum *g)
{
    if (g->n < 1 || g->n > TOYLC_MAX_GSUM) return 0;
    for (int a = 0; a < g->n; ++a)
        if (!(g->w[a] > 0.0) || !(g->alpha[a] > 0.0) || !isfinite(g->w[a]) || !isfinite(g->alpha[a]) ||
            !isfinite(g->A[a][0]) || !isfinite(g->A[a][1]) || !isfinite(g->A[a][2]))
            return 0;
    return 1;
}

int32_t toylc_gsum_eval(const toylc_gsum *g, const double r[3], int32_t order, double out[TOYLC_NDERIV])
{
    static const double fact[8] = {1, 1, 2, 6, 24, 120, 720, 5040};
    if (!valid(g) || order < 0 || order > TOYLC_MAX_ORDER || !isfinite(r[0]) || !isfinite(r[1]) || !isfinite(r[2]))
        return TOYLC_EINVAL;
    int n = order;
    tj total;
    tj_zero(&total, n);
    for (int a = 0; a < g->n; ++a) {
        double d[3] = {r[0] - g->A[a][0], r[1] - g->A[a][1], r[2] - g->A[a][2]}, al = g->alpha[a];
        tj e, f;
        tj_zero(&e, n);
        e.c[0] = -al * (d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        if (n >= 1)
            for (int i = 0; i < 3; ++i) e.c[1 + i] = -2.0 * al * d[i];
        if (n >= 2) e.c[4] = e.c[7] = e.c[9] = -al;
        tj_expj(&f, &e, n);
        tj_axpy(&total, g->w[a], &f, n);
    }
    for (int k = 0; k < tj_ncoef[n]; ++k) {
        out[k] = fact[tj_exp[k][0]] * fact[tj_exp[k][1]] * fact[tj_exp[k][2]] * total.c[k];
        if (!isfinite(out[k])) return TOYLC_EINVAL;
    }
    return TOYLC_OK;
}

/* gradient and Hessian from the jets (jet order of the derivatives: x y z, then xx xy xz yy yz zz) */
static int32_t grad_hess(const toylc_gsum *g, const double x[3], double *f, double gr[3], double H[9])
{
    double o[TOYLC_NDERIV];
    int32_t st = toylc_gsum_eval(g, x, 2, o);
    if (st != TOYLC_OK) return st;
    *f = o[0];
    for (int i = 0; i < 3; ++i) gr[i] = o[1 + i];
    H[0] = o[4];
    H[1] = H[3] = o[5];
    H[2] = H[6] = o[6];
    H[4] = o[7];
    H[5] = H[7] = o[8];
    H[8] = o[9];
    return TOYLC_OK;
}

int32_t toylc_gsum_newton(const toylc_gsum *g, const double seed[3], toylc_cp *cp)
{
    if (!valid(g) || !isfinite(seed[0]) || !isfinite(seed[1]) || !isfinite(seed[2])) return TOYLC_EINVAL;
    double x[3] = {seed[0], seed[1], seed[2]}, f, gr[3], H[9], w[3], V[9];
    for (int it = 0; it < 200; ++it) {
        if (grad_hess(g, x, &f, gr, H) != TOYLC_OK || !(f > 1e-12)) return TOYLC_EINVAL;
        toylc_eig3(H, w, V);
        double big = fmax(fabs(w[0]), fabs(w[2])), d[3] = {0.0, 0.0, 0.0};
        if (!(big > 0.0) || !isfinite(big)) return TOYLC_EINVAL;
        for (int k = 0; k < 3; ++k) {
            if (fabs(w[k]) <= 1e-12 * big) continue;
            double vg = V[k] * gr[0] + V[3 + k] * gr[1] + V[6 + k] * gr[2];
            for (int i = 0; i < 3; ++i) d[i] -= V[3 * i + k] * vg / w[k];
        }
        double len = sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        if (!isfinite(len)) return TOYLC_EINVAL;
        if (len > 0.2)
            for (int i = 0; i < 3; ++i) d[i] *= 0.2 / len;
        for (int i = 0; i < 3; ++i) x[i] += d[i];
        if (len < 1e-12) {
            if (grad_hess(g, x, &f, gr, H) != TOYLC_OK || !(f > 1e-12)) return TOYLC_EINVAL;
            if (!(sqrt(gr[0] * gr[0] + gr[1] * gr[1] + gr[2] * gr[2]) <= 1e-12 * f)) return TOYLC_EINVAL;
            memset(cp, 0, sizeof *cp);
            memcpy(cp->x, x, sizeof cp->x);
            cp->J0 = f;
            cp->nucleus = -1;
            toylc_eig3(H, cp->eig, V);
            big = fmax(fabs(cp->eig[0]), fabs(cp->eig[2]));
            for (int k = 0; k < 3; ++k)
                if (fabs(cp->eig[k]) > 1e-8 * big) {
                    ++cp->rank;
                    cp->signature += cp->eig[k] > 0 ? 1 : -1;
                }
            if (cp->rank < 3) cp->flags |= TOYLC_CP_DEGENERATE;
            if (cp->J0 < TOYLC_CP_FLOOR) cp->flags |= TOYLC_CP_BELOW_FLOOR;
            return TOYLC_OK;
        }
    }
    return TOYLC_EINVAL;
}

int32_t toylc_gsum_find_cps(const toylc_gsum *g, toylc_cp *cp, int32_t max_cp)
{
    if (!valid(g) || max_cp <= 0) return 0;
    int32_t n = 0;
    double lo[3], hi[3];
    for (int i = 0; i < 3; ++i) {
        lo[i] = hi[i] = g->A[0][i];
        for (int a = 1; a < g->n; ++a) {
            lo[i] = fmin(lo[i], g->A[a][i]);
            hi[i] = fmax(hi[i], g->A[a][i]);
        }
    }
    /* seeds: every centroid of one to four centres, then a grid over the box that holds them: every critical point of a
     * positive Gaussian sum lies in the convex hull of its centres */
    int m = g->n;
    const int ng = 9;
    for (int code = 0;; ++code) {
        double x[3] = {0.0, 0.0, 0.0};
        int combos = 1;
        for (int k = 0; k < 4; ++k) combos *= m + 1;
        if (code < combos) {
            int c = code, cnt = 0, last = -1, sorted = 1;
            for (int k = 0; k < 4; ++k, c /= m + 1) {
                int a = c % (m + 1) - 1;
                if (a < 0) continue;
                if (a <= last) sorted = 0;
                last = a;
                ++cnt;
                for (int i = 0; i < 3; ++i) x[i] += g->A[a][i];
            }
            if (!sorted || cnt == 0) continue;
            for (int i = 0; i < 3; ++i) x[i] /= cnt;
        } else if (code - combos < ng * ng * ng) {
            int q = code - combos;
            int idx[3] = {q % ng, (q / ng) % ng, q / (ng * ng)};
            for (int i = 0; i < 3; ++i) x[i] = lo[i] + (hi[i] - lo[i]) * (idx[i] + 0.37) / ng;
        } else {
            break;
        }
        toylc_cp c;
        if (toylc_gsum_newton(g, x, &c) != TOYLC_OK) continue;
        int seen = 0;
        for (int32_t k = 0; k < n; ++k)
            if (fabs(c.x[0] - cp[k].x[0]) + fabs(c.x[1] - cp[k].x[1]) + fabs(c.x[2] - cp[k].x[2]) < 1e-7) seen = 1;
        if (!seen && n < max_cp) cp[n++] = c;
    }
    return n;
}
