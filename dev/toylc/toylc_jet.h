/*
 * toylc_jet.h -- truncated Taylor series in three variables (total degree <= TJ_DEG = 7), real and complex.
 * A jet holds the coefficients of f(r0 + h) = sum_k c[k] h^tj_exp[k]; sums and products of jets are exact to
 * rounding, so the derivatives built from them are analytic derivatives, not finite differences.
 * Every operation takes the order n it works to and reads and writes only the tj_ncoef[n] coefficients up to it, so a
 * low order costs no more for the higher ones the types can hold. Coefficients above the order are undefined.
 * Every operation is pure; the tables are constant.
 * SPDX-License-Identifier: MIT
 */
#ifndef TOYLC_JET_H
#define TOYLC_JET_H

#include <math.h>
#include <string.h>

#include "toylc_jet_tables.h"

typedef struct { double c[TJ_MAX]; } tj;
typedef struct { double re[TJ_MAX], im[TJ_MAX]; } tjc;

static inline void tj_zero(tj *a, int n) { memset(a->c, 0, (size_t)tj_ncoef[n] * sizeof(double)); }
static inline void tjc_zero(tjc *a, int n)
{
    memset(a->re, 0, (size_t)tj_ncoef[n] * sizeof(double));
    memset(a->im, 0, (size_t)tj_ncoef[n] * sizeof(double));
}
static inline void tj_copy(tj *a, const tj *b, int n) { memcpy(a->c, b->c, (size_t)tj_ncoef[n] * sizeof(double)); }
static inline void tjc_copy(tjc *a, const tjc *b, int n)
{
    memcpy(a->re, b->re, (size_t)tj_ncoef[n] * sizeof(double));
    memcpy(a->im, b->im, (size_t)tj_ncoef[n] * sizeof(double));
}
static inline void tj_const(tj *a, double v, int n)
{
    tj_zero(a, n);
    a->c[0] = v;
}

/* y += w x */
static inline void tj_axpy(tj *y, double w, const tj *x, int n)
{
    for (int k = 0; k < tj_ncoef[n]; ++k) y->c[k] += w * x->c[k];
}
/* y += (wr + i wi) x, complex */
static inline void tjc_axpy(tjc *y, double wr, double wi, const tjc *x, int n)
{
    for (int k = 0; k < tj_ncoef[n]; ++k) {
        y->re[k] += wr * x->re[k] - wi * x->im[k];
        y->im[k] += wr * x->im[k] + wi * x->re[k];
    }
}

/* c += w a b to order n, for two raw coefficient arrays (c must not alias a or b) */
static inline void tj_rmla(double *c, double w, const double *a, const double *b, int n)
{
    for (int k = 0; k < tj_ncoef[n]; ++k) {
        double s = 0.0;
        for (int p = tj_pstart[k]; p < tj_pstart[k + 1]; ++p) s += a[tj_pa[p]] * b[tj_pb[p]];
        c[k] += w * s;
    }
}
static inline void tj_mla(tj *c, double w, const tj *a, const tj *b, int n) { tj_rmla(c->c, w, a->c, b->c, n); }
static inline void tj_mul(tj *c, const tj *a, const tj *b, int n)
{
    tj_zero(c, n);
    tj_mla(c, 1.0, a, b, n);
}
static inline void tjc_mul(tjc *c, const tjc *a, const tjc *b, int n)
{
    tjc_zero(c, n);
    tj_rmla(c->re, 1.0, a->re, b->re, n);
    tj_rmla(c->re, -1.0, a->im, b->im, n);
    tj_rmla(c->im, 1.0, a->re, b->im, n);
    tj_rmla(c->im, 1.0, a->im, b->re, n);
}
/* real jet times complex jet */
static inline void tjc_rmul(tjc *c, const tj *a, const tjc *b, int n)
{
    tjc_zero(c, n);
    tj_rmla(c->re, 1.0, a->c, b->re, n);
    tj_rmla(c->im, 1.0, a->c, b->im, n);
}
/* c += w (ar br + ai bi), the real part of conj(a) b */
static inline void tj_mla_redot(tj *c, double w, const tjc *a, const tjc *b, int n)
{
    tj_rmla(c->c, w, a->re, b->re, n);
    tj_rmla(c->c, w, a->im, b->im, n);
}
/* c += w (ar bi - ai br), the imaginary part of conj(a) b */
static inline void tj_mla_imdot(tj *c, double w, const tjc *a, const tjc *b, int n)
{
    tj_rmla(c->c, w, a->re, b->im, n);
    tj_rmla(c->c, -w, a->im, b->re, n);
}

/* d = d a / d x_dir, to order n - 1 from a to order n >= 1 (d must not alias a) */
static inline void tj_rderiv(double *d, const double *a, int dir, int n)
{
    for (int k = 0; k < tj_ncoef[n - 1]; ++k) d[k] = (tj_exp[k][dir] + 1) * a[tj_up[k][dir]];
}
static inline void tj_deriv(tj *d, const tj *a, int dir, int n) { tj_rderiv(d->c, a->c, dir, n); }
static inline void tjc_deriv(tjc *d, const tjc *a, int dir, int n)
{
    tj_rderiv(d->re, a->re, dir, n);
    tj_rderiv(d->im, a->im, dir, n);
}

/* c = f(s) to order n, where f[m] = f^(m)(s0) / m! at s0 = s->c[0], m = 0 .. n */
static inline void tj_compose(tj *c, const tj *s, const double *f, int n)
{
    tj g, t;
    tj_copy(&g, s, n);
    g.c[0] = 0.0;
    tj_const(c, f[n], n);
    for (int m = n - 1; m >= 0; --m) {
        tj_mul(&t, c, &g, n);
        tj_copy(c, &t, n);
        c->c[0] += f[m];
    }
}
/* c = s^q for s0 > 0 */
static inline void tj_powr(tj *c, const tj *s, double q, int n)
{
    double f[TJ_DEG + 1], s0 = s->c[0];
    f[0] = pow(s0, q);
    for (int m = 1; m <= n; ++m) f[m] = f[m - 1] * (q - (m - 1)) / (m * s0);
    tj_compose(c, s, f, n);
}
static inline void tj_sqrtj(tj *c, const tj *s, int n)
{
    double f[TJ_DEG + 1], s0 = s->c[0];
    f[0] = sqrt(s0);
    for (int m = 1; m <= n; ++m) f[m] = f[m - 1] * (0.5 - (m - 1)) / (m * s0);
    tj_compose(c, s, f, n);
}
static inline void tj_expj(tj *c, const tj *s, int n)
{
    double f[TJ_DEG + 1];
    f[0] = exp(s->c[0]);
    for (int m = 1; m <= n; ++m) f[m] = f[m - 1] / m;
    tj_compose(c, s, f, n);
}

/*
 * f = exp(P), P(h) = p0 + p . h + sum_{i <= j} q_ij h_i h_j with complex coefficients; q in the order
 * xx yy zz xy xz yz. From d f / d h_i = (d P / d h_i) f, coefficient by coefficient.
 */
static inline void tjc_expq(tjc *f, double p0r, double p0i, const double pr[3], const double pi[3],
                            const double qr[6], const double qi[6], int n)
{
    static const int qidx[3][3] = {{0, 3, 4}, {3, 1, 5}, {4, 5, 2}};
    double e = exp(p0r);
    f->re[0] = e * cos(p0i);
    f->im[0] = e * sin(p0i);
    for (int k = 1; k < tj_ncoef[n]; ++k) {
        int i = tj_exp[k][0] > 0 ? 0 : (tj_exp[k][1] > 0 ? 1 : 2);
        int m = tj_dn[k][i];
        double sr = pr[i] * f->re[m] - pi[i] * f->im[m];
        double si = pr[i] * f->im[m] + pi[i] * f->re[m];
        for (int j = 0; j < 3; ++j) {
            int l = tj_dn[m][j];
            if (l < 0) continue;
            double w = (i == j) ? 2.0 : 1.0;
            double a = w * qr[qidx[i][j]], b = w * qi[qidx[i][j]];
            sr += a * f->re[l] - b * f->im[l];
            si += a * f->im[l] + b * f->re[l];
        }
        f->re[k] = sr / tj_exp[k][i];
        f->im[k] = si / tj_exp[k][i];
    }
}

#endif
