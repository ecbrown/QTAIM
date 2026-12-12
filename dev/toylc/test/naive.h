/*
 * naive.h -- the model's formulas written out a second time, without jets: psi_L from the primitive list, pi psi_L by
 * fourth-order central differences, and the current in its Gordon form  Re psi^+ pi psi + curl(psi^+ sigma psi) / 2.
 * The reference for the evaluator's values.
 * SPDX-License-Identifier: MIT
 */
#ifndef TOYLC_NAIVE_H
#define TOYLC_NAIVE_H

#include <math.h>

#include "toylc.h"

typedef struct { double re[2], im[2]; } npsi;

static inline npsi naive_psi(const toylc_state *s, const double r[3])
{
    static const int ex[20][3] = {{0, 0, 0}, {1, 0, 0}, {0, 1, 0}, {0, 0, 1}, {2, 0, 0}, {1, 1, 0}, {1, 0, 1}, {0, 2, 0},
                                  {0, 1, 1}, {0, 0, 2}, {3, 0, 0}, {2, 1, 0}, {2, 0, 1}, {1, 2, 0}, {1, 1, 1}, {1, 0, 2},
                                  {0, 3, 0}, {0, 2, 1}, {0, 1, 2}, {0, 0, 3}};
    npsi o = {{0, 0}, {0, 0}};
    for (int i = 0; i < s->n_prim; ++i) {
        const toylc_prim *p = &s->prim[i];
        double d[3] = {r[0] - p->X[0], r[1] - p->X[1], r[2] - p->X[2]};
        double er = -(p->M[0] * d[0] * d[0] + p->M[1] * d[1] * d[1] + p->M[2] * d[2] * d[2] +
                      2.0 * (p->M[3] * d[0] * d[1] + p->M[4] * d[0] * d[2] + p->M[5] * d[1] * d[2])) +
                    p->vr[0] * d[0] + p->vr[1] * d[1] + p->vr[2] * d[2] + p->g0r;
        if (p->kind == TOYLC_SLATER) er -= p->zeta * sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + p->a * p->a);
        double ei = p->vi[0] * d[0] + p->vi[1] * d[1] + p->vi[2] * d[2] + p->g0i;
        double Pr = 0.0, Pi = 0.0;
        int nk = p->deg == 0 ? 1 : (p->deg == 1 ? 4 : (p->deg == 2 ? 10 : 20));
        for (int k = 0; k < nk; ++k) {
            double m = pow(d[0], ex[k][0]) * pow(d[1], ex[k][1]) * pow(d[2], ex[k][2]);
            Pr += p->Pr[k] * m;
            Pi += p->Pi[k] * m;
        }
        double fr = exp(er) * (Pr * cos(ei) - Pi * sin(ei)), fi = exp(er) * (Pr * sin(ei) + Pi * cos(ei));
        for (int a = 0; a < 2; ++a) {
            o.re[a] += p->Cr[a] * fr - p->Ci[a] * fi;
            o.im[a] += p->Cr[a] * fi + p->Ci[a] * fr;
        }
    }
    return o;
}

typedef struct { double J0, rho, j[3]; } nval;

static inline void naive_spin(const npsi *u, double s[3])
{
    s[0] = 2.0 * (u->re[0] * u->re[1] + u->im[0] * u->im[1]);
    s[1] = 2.0 * (u->re[0] * u->im[1] - u->im[0] * u->re[1]);
    s[2] = u->re[0] * u->re[0] + u->im[0] * u->im[0] - u->re[1] * u->re[1] - u->im[1] * u->im[1];
}

static inline nval naive_eval(const toylc_state *s, const double r[3], double h)
{
    npsi u = naive_psi(s, r), d[3];
    double ds[3][3], a[3];
    for (int k = 0; k < 3; ++k) {
        double rr[3] = {r[0], r[1], r[2]};
        npsi f[4];
        double sp[4][3];
        const double off[4] = {-2.0, -1.0, 1.0, 2.0};
        for (int m = 0; m < 4; ++m) {
            rr[k] = r[k] + off[m] * h;
            f[m] = naive_psi(s, rr);
            naive_spin(&f[m], sp[m]);
        }
        for (int al = 0; al < 2; ++al) {
            d[k].re[al] = (f[0].re[al] - 8.0 * f[1].re[al] + 8.0 * f[2].re[al] - f[3].re[al]) / (12.0 * h);
            d[k].im[al] = (f[0].im[al] - 8.0 * f[1].im[al] + 8.0 * f[2].im[al] - f[3].im[al]) / (12.0 * h);
        }
        for (int c = 0; c < 3; ++c) ds[k][c] = (sp[0][c] - 8.0 * sp[1][c] + 8.0 * sp[2][c] - sp[3][c]) / (12.0 * h);
        a[k] = s->vp.a0[k] + s->vp.A[3 * k] * r[0] + s->vp.A[3 * k + 1] * r[1] + s->vp.A[3 * k + 2] * r[2];
    }
    npsi w[3]; /* pi_k psi */
    for (int k = 0; k < 3; ++k)
        for (int al = 0; al < 2; ++al) {
            w[k].re[al] = d[k].im[al] + a[k] * u.re[al];
            w[k].im[al] = -d[k].re[al] + a[k] * u.im[al];
        }
    /* sigma . pi psi */
    double S1r = w[2].re[0] + w[0].re[1] + w[1].im[1], S1i = w[2].im[0] + w[0].im[1] - w[1].re[1];
    double S2r = w[0].re[0] - w[1].im[0] - w[2].re[1], S2i = w[0].im[0] + w[1].re[0] - w[2].im[1];
    nval o;
    double N = s->N0 + s->dN;
    o.rho = (u.re[0] * u.re[0] + u.im[0] * u.im[0] + u.re[1] * u.re[1] + u.im[1] * u.im[1]) / N;
    o.J0 = o.rho + s->kappa * (S1r * S1r + S1i * S1i + S2r * S2r + S2i * S2i) / N;
    double curl[3] = {ds[1][2] - ds[2][1], ds[2][0] - ds[0][2], ds[0][1] - ds[1][0]};
    for (int k = 0; k < 3; ++k) {
        double para = 0.0;
        for (int al = 0; al < 2; ++al) para += u.re[al] * w[k].re[al] + u.im[al] * w[k].im[al];
        o.j[k] = (para + 0.5 * curl[k]) / N;
    }
    return o;
}

#endif
