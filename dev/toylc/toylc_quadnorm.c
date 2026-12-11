/*
 * toylc_quadnorm.c -- normalisation by quadrature, for states without a closed form (Slaters with field tilts,
 * phases or smoothing). Prolate spheroidal coordinates xi = (r_A + r_B) / R, eta = (r_A - r_B) / R about the nuclei,
 * Gauss-Legendre on panels graded toward them, equally spaced azimuths, compensated summation. The perturbation's part
 * is integrated by itself, so dN carries no cancellation.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <stdlib.h>

#include "toylc_internal.h"

#define QN_PI 3.14159265358979323846
#define QN_MAXPANEL 64
#define QN_NPHI 16

static void gl_rule(int n, double *x, double *w)
{
    for (int i = 0; i < n; ++i) {
        double z = cos(QN_PI * (i + 0.75) / (n + 0.5)), dp = 1.0;
        for (int it = 0; it < 100; ++it) {
            double p0 = 1.0, p1 = 0.0;
            for (int k = 1; k <= n; ++k) {
                double p2 = p1;
                p1 = p0;
                p0 = ((2.0 * k - 1.0) * z * p1 - (k - 1.0) * p2) / k;
            }
            dp = n * (z * p0 - p1) / (z * z - 1.0);
            double dz = p0 / dp;
            z -= dz;
            if (fabs(dz) < 1e-16) break;
        }
        x[i] = z;
        w[i] = 2.0 / ((1.0 - z * z) * dp * dp);
    }
}

/* breakpoints from 0 to L: the first panel t0 wide, each next one 2.5 times wider, none wider than cap */
static int breakpoints(double L, double t0, double cap, double *b)
{
    int n = 0;
    double x = 0.0, h = t0 < cap ? t0 : cap;
    b[0] = 0.0;
    while (x < L && n < QN_MAXPANEL - 1) {
        double next = x + h;
        if (next > L - 0.25 * h || n == QN_MAXPANEL - 2) next = L;
        b[++n] = next;
        x = next;
        h = 2.5 * h < cap ? 2.5 * h : cap;
    }
    return n; /* panels */
}

typedef struct { double s, c; } sum_t;
static void sum_add(sum_t *a, double v)
{
    double t = a->s + v;
    a->c += fabs(a->s) >= fabs(v) ? (a->s - t) + v : (v - t) + a->s;
    a->s = t;
}

static void integrate(const toylc_state *u, double R, const double mid[3], const double e[3], const double p[3],
                      const double q[3], int order, int nx, const double *bx, int ne, const double *be, double out[2])
{
    double gx[40], gw[40];
    gl_rule(order, gx, gw);
    sum_t base = {0, 0}, pert = {0, 0};
    double d = 0.5 * R;
    for (int ix = 0; ix < nx; ++ix)
        for (int i = 0; i < order; ++i) {
            double tau = 0.5 * (bx[ix] + bx[ix + 1]) + 0.5 * (bx[ix + 1] - bx[ix]) * gx[i], xi = 1.0 + tau;
            double wx = 0.5 * (bx[ix + 1] - bx[ix]) * gw[i];
            /* eta = +-(1 - t), panels graded toward both ends */
            for (int side = -1; side <= 1; side += 2)
                for (int ie = 0; ie < ne; ++ie)
                    for (int j = 0; j < order; ++j) {
                        double t = 0.5 * (be[ie] + be[ie + 1]) + 0.5 * (be[ie + 1] - be[ie]) * gx[j];
                        double eta = side * (1.0 - t), we = 0.5 * (be[ie + 1] - be[ie]) * gw[j];
                        double z = d * xi * eta, rho = d * sqrt(tau * (tau + 2.0) * t * (2.0 - t));
                        double w = wx * we * d * d * d * (tau + t) * (2.0 + tau - t) * 2.0 * QN_PI / QN_NPHI;
                        for (int k = 0; k < QN_NPHI; ++k) {
                            double phi = 2.0 * QN_PI * (k + 0.3) / QN_NPHI, r[3];
                            for (int m = 0; m < 3; ++m) r[m] = mid[m] + z * e[m] + rho * (cos(phi) * p[m] + sin(phi) * q[m]);
                            toylc_point pt;
                            if (toylc_eval(u, r, 0, &pt) != TOYLC_OK) {
                                out[0] = out[1] = NAN;
                                return;
                            }
                            sum_add(&base, w * (pt.J0 - pt.dJ0));
                            sum_add(&pert, w * pt.dJ0);
                        }
                    }
        }
    out[0] = base.s + base.c;
    out[1] = pert.s + pert.c;
}

int32_t toylc_quadrature(const toylc_state *s, int32_t order, double out[2], double *estimate)
{
    if (order < 12 || order > 40) return TOYLC_EINVAL;
    double e[3], mid[3], R2 = 0.0;
    for (int k = 0; k < 3; ++k) {
        e[k] = s->X[1][k] - s->X[0][k];
        double sum = s->X[0][k] + s->X[1][k];
        mid[k] = isfinite(sum) ? 0.5 * sum : 0.5 * s->X[0][k] + 0.5 * s->X[1][k];
        R2 += e[k] * e[k];
    }
    double R = (R2 > 1e-290 && isfinite(R2)) ? sqrt(R2) : hypot(hypot(e[0], e[1]), e[2]);
    if (!(R > 0.0) || !isfinite(R)) return TOYLC_EINVAL;
    for (int k = 0; k < 3; ++k) e[k] /= R;
    double p[3] = {0.0, 0.0, 0.0};
    p[fabs(e[0]) < 0.6 ? 0 : 1] = 1.0;
    double dp = p[0] * e[0] + p[1] * e[1] + p[2] * e[2], np = 0.0;
    for (int k = 0; k < 3; ++k) {
        p[k] -= dp * e[k];
        np += p[k] * p[k];
    }
    for (int k = 0; k < 3; ++k) p[k] /= sqrt(np);
    double q[3] = {e[1] * p[2] - e[2] * p[1], e[2] * p[0] - e[0] * p[2], e[0] * p[1] - e[1] * p[0]};
    /* lengths: how far the density reaches, how wide a panel may be, how fine the grading at the nuclei must be */
    double reach = 0.0, wide = HUGE_VAL, fine = HUGE_VAL;
    for (int32_t i = 0; i < 2 * s->n_prim; ++i) {
        /* each primitive, and its perturbed form where the perturbation changes it */
        const toylc_prim *base = &s->prim[i / 2];
        if (i % 2 && !base->has_delta) continue;
        toylc_prim changed;
        if (i % 2) toylc_prim_full(base, &changed);
        const toylc_prim *f = i % 2 ? &changed : base;
        double off2 = 0.0, v2 = 0.0;
        for (int k = 0; k < 3; ++k) {
            off2 += (f->X[k] - mid[k]) * (f->X[k] - mid[k]);
            v2 += f->vr[k] * f->vr[k];
        }
        double off = (off2 > 1e-290 && isfinite(off2))
                         ? sqrt(off2)
                         : hypot(hypot(f->X[0] - mid[0], f->X[1] - mid[1]), f->X[2] - mid[2]);
        double v = (v2 > 1e-290 && isfinite(v2)) ? sqrt(v2) : hypot(hypot(f->vr[0], f->vr[1]), f->vr[2]);
        if (!isfinite(off) || !isfinite(v)) return TOYLC_EINVAL;
        double far, w, h;
        if (f->kind == TOYLC_GAUSS) {
            double A[9] = {f->M[0], f->M[3], f->M[4], f->M[3], f->M[1], f->M[5], f->M[4], f->M[5], f->M[2]}, ev[3], V[9];
            toylc_eig3(A, ev, V);
            if (!(ev[0] > 0.0)) return TOYLC_EINVAL;
            far = off + v / (2.0 * ev[0]) + sqrt(40.0 / ev[0]);
            w = 3.0 / sqrt(ev[2]);
            h = 1.0 / sqrt(ev[2]);
        } else {
            double z = f->zeta - v;
            if (!(z > 0.0)) return TOYLC_EINVAL;
            far = off + 40.0 / z;
            w = 6.0 / f->zeta;
            h = f->a > 0.0 ? f->a : 1.0 / f->zeta;
        }
        if (far > reach) reach = far;
        if (!f->pert && w < wide) wide = w;
        if (h < fine) fine = h;
    }
    for (int32_t i = 0; i < s->n_src + s->n_srcd; ++i) {
        const toylc_source *v = i < s->n_src ? &s->src[i] : &s->srcd[i - s->n_src];
        if (v->s0 < fine) fine = v->s0;
    }
    if (!(wide < HUGE_VAL)) wide = 1.0;
    double tmax = 2.0 * reach / R, cap = 2.0 * wide / R, t0 = 2.0 * fine / R;
    if (!(tmax > 0.0) || !isfinite(tmax) || !(cap > 0.0) || !isfinite(cap) || isnan(t0)) return TOYLC_EINVAL;
    double cap_e = cap < 0.5 ? cap : 0.5;
    if (t0 > 0.5) t0 = 0.5;
    if (t0 < 1e-7 * cap_e) t0 = 1e-7 * cap_e;
    double bx[QN_MAXPANEL], be[QN_MAXPANEL];
    int nx = breakpoints(tmax, t0, cap, bx);
    int ne = breakpoints(1.0, t0, cap_e, be);
    toylc_state *u = malloc(sizeof *u); /* too large for the stack of a small thread */
    if (!u) return TOYLC_ENOMEM;
    *u = *s;
    u->N0 = 1.0;
    u->dN = 0.0;
    u->n_drive = 0; /* the drive moves the density and conserves its integrals */
    double b[2];
    integrate(u, R, mid, e, p, q, order, nx, bx, ne, be, out);
    integrate(u, R, mid, e, p, q, order - 4, nx, bx, ne, be, b);
    free(u);
    if (!(out[0] > 0.0) || !isfinite(out[0]) || !isfinite(out[1]) || !isfinite(b[0]) || !isfinite(b[1]))
        return TOYLC_EINVAL;
    double est = (fabs(out[0] - b[0]) + fabs(out[1] - b[1])) / out[0];
    if (!isfinite(est)) return TOYLC_EINVAL;
    if (estimate) *estimate = est;
    return TOYLC_OK;
}

int32_t toylc_normalize_numeric(toylc_state *s, int32_t order, double *estimate)
{
    double a[2], est = 0.0;
    int32_t st = toylc_quadrature(s, order, a, &est);
    if (st != TOYLC_OK) return st;
    if (!(a[0] + a[1] > 0.0) || !isfinite(a[0] + a[1])) return TOYLC_EINVAL;
    s->N0 = a[0];
    s->dN = a[1];
    s->norm_flags = TOYLC_NORM_QUADRATURE;
    s->norm_estimate = est;
    if (estimate) *estimate = est;
    return TOYLC_OK;
}
