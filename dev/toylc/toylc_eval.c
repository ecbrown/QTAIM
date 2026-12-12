/*
 * toylc_eval.c -- pointwise evaluation by Taylor jets. psi_L is built to order K + 1, pi psi_L and J0 to order K,
 * K <= 6. The perturbation primitives are carried apart so that their effect on J0 and j is formed without
 * cancellation. Every jet operation works to the order asked for and no further.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>

#include "toylc_internal.h"

typedef struct { tjc c[2]; } spinj;

static void spinj_zero(spinj *a, int n)
{
    tjc_zero(&a->c[0], n);
    tjc_zero(&a->c[1], n);
}

int toylc_prim_jet(const toylc_prim *p, const double r[3], int n, tjc *f)
{
    static const double zero3[3] = {0.0, 0.0, 0.0}, zero6[6] = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    const double *M = p->M;
    double d[3] = {r[0] - p->X[0], r[1] - p->X[1], r[2] - p->X[2]};
    double Md[3] = {M[0] * d[0] + M[3] * d[1] + M[4] * d[2], M[3] * d[0] + M[1] * d[1] + M[5] * d[2],
                    M[4] * d[0] + M[5] * d[1] + M[2] * d[2]};
    double dMd = d[0] * Md[0] + d[1] * Md[1] + d[2] * Md[2];
    double q[6] = {-M[0], -M[1], -M[2], -2.0 * M[3], -2.0 * M[4], -2.0 * M[5]};
    double vrd = p->vr[0] * d[0] + p->vr[1] * d[1] + p->vr[2] * d[2];
    double vid = p->vi[0] * d[0] + p->vi[1] * d[1] + p->vi[2] * d[2];
    int cusp = 0;
    if (p->kind == TOYLC_GAUSS) {
        double pr[3] = {-2.0 * Md[0] + p->vr[0], -2.0 * Md[1] + p->vr[1], -2.0 * Md[2] + p->vr[2]};
        tjc_expq(f, -dMd + vrd + p->g0r, vid + p->g0i, pr, p->vi, q, zero6, n);
    } else {
        /* s = |d + h|^2 + a^2, root = sqrt(s); the exponent is -zeta root plus the polynomial part */
        double s0 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + p->a * p->a;
        tj s, root, e, ex;
        const int m = n < 2 ? 2 : n; /* the quadratic terms are written below whatever the order */
        tj_zero(&s, m);
        s.c[0] = s0;
        for (int k = 0; k < 3; ++k) s.c[1 + k] = 2.0 * d[k];
        s.c[4] = s.c[7] = s.c[9] = 1.0;
        if (s0 > 0.0) {
            tj_sqrtj(&root, &s, n);
        } else {
            tj_zero(&root, n);
            cusp = 1;
        }
        tj_zero(&e, m);
        e.c[0] = -dMd + vrd + p->g0r;
        for (int k = 0; k < 3; ++k) e.c[1 + k] = -2.0 * Md[k] + p->vr[k];
        e.c[4] = q[0]; e.c[7] = q[1]; e.c[9] = q[2];
        e.c[5] = q[3]; e.c[6] = q[4]; e.c[8] = q[5];
        tj_axpy(&e, -p->zeta, &root, n);
        tj_expj(&ex, &e, n);
        tjc phase;
        tjc_expq(&phase, 0.0, vid + p->g0i, zero3, p->vi, zero6, zero6, n);
        tjc_rmul(f, &ex, &phase, n);
    }
    if (p->deg == 0) {
        double cr = p->Pr[0], ci = p->Pi[0];
        if (!(cr == 1.0 && ci == 0.0)) {
            tjc t;
            tjc_copy(&t, f, n);
            tjc_zero(f, n);
            tjc_axpy(f, cr, ci, &t, n);
        }
    } else {
        static const double bin[4][4] = {{1, 0, 0, 0}, {1, 1, 0, 0}, {1, 2, 1, 0}, {1, 3, 3, 1}};
        tjc P, t;
        tjc_copy(&t, f, n);
        tjc_zero(&P, n);
        for (int k = 0; k < tj_ncoef[p->deg]; ++k) {
            if (p->Pr[k] == 0.0 && p->Pi[k] == 0.0) continue;
            const signed char *b = tj_exp[k];
            for (int i = 0; i <= b[0]; ++i)
                for (int j = 0; j <= b[1]; ++j)
                    for (int l = 0; l <= b[2]; ++l) {
                        int deg = i + j + l, jl = j + l;
                        if (deg > n) continue;
                        int idx = deg * (deg + 1) * (deg + 2) / 6 + jl * (jl + 1) / 2 + l;
                        double w = bin[b[0]][i] * bin[b[1]][j] * bin[b[2]][l];
                        for (int u = i; u < b[0]; ++u) w *= d[0];
                        for (int u = j; u < b[1]; ++u) w *= d[1];
                        for (int u = l; u < b[2]; ++u) w *= d[2];
                        P.re[idx] += w * p->Pr[k];
                        P.im[idx] += w * p->Pi[k];
                    }
        }
        tjc_mul(f, &P, &t, n);
    }
    return cusp;
}

/* u = exp(g) - 1 for a complex jet g, without cancellation: expm1 of the value, and the series of exp(h) - 1 in the
 * rest h = g - g(0) */
static void jet_expm1(tjc *u, const tjc *g, int n)
{
    tjc h, acc, t;
    tjc_copy(&h, g, n);
    h.re[0] = h.im[0] = 0.0;
    tjc_zero(&acc, n);
    acc.re[0] = 1.0;
    for (int m = n; m >= 2; --m) {
        tjc_mul(&t, &h, &acc, n);
        tjc_zero(&acc, n);
        acc.re[0] = 1.0;
        tjc_axpy(&acc, 1.0 / m, 0.0, &t, n);
    }
    tjc_mul(&t, &h, &acc, n); /* exp(h) - 1 */
    double a = g->re[0], b = g->im[0], ea = exp(a), sb = sin(0.5 * b);
    tjc_zero(u, n);
    tjc_axpy(u, ea * cos(b), ea * sin(b), &t, n);
    u->re[0] += expm1(a) * cos(b) - 2.0 * sb * sb;
    u->im[0] += ea * sin(b);
}

/* exp(change of the exponent) - 1 of a primitive the perturbation changes */
static void prim_delta_jet(const toylc_prim *p, const double r[3], int n, tjc *u, int *cusp_full)
{
    const double *M = p->dM;
    double d[3] = {r[0] - p->X[0], r[1] - p->X[1], r[2] - p->X[2]};
    double Md[3] = {M[0] * d[0] + M[3] * d[1] + M[4] * d[2], M[3] * d[0] + M[1] * d[1] + M[5] * d[2],
                    M[4] * d[0] + M[5] * d[1] + M[2] * d[2]};
    const int m = n < 2 ? 2 : n;
    tjc g;
    tjc_zero(&g, m);
    g.re[0] = -(d[0] * Md[0] + d[1] * Md[1] + d[2] * Md[2]) + p->dvr[0] * d[0] + p->dvr[1] * d[1] + p->dvr[2] * d[2] +
              p->dg0r;
    g.im[0] = p->dvi[0] * d[0] + p->dvi[1] * d[1] + p->dvi[2] * d[2] + p->dg0i;
    for (int k = 0; k < 3; ++k) {
        g.re[1 + k] = -2.0 * Md[k] + p->dvr[k];
        g.im[1 + k] = p->dvi[k];
    }
    g.re[4] = -M[0]; g.re[7] = -M[1]; g.re[9] = -M[2];
    g.re[5] = -2.0 * M[3]; g.re[6] = -2.0 * M[4]; g.re[8] = -2.0 * M[5];
    if (p->kind == TOYLC_SLATER && (p->da2 != 0.0 || p->dzeta != 0.0)) {
        /* -(zeta + dzeta) root_full + zeta root = -zeta (root_full - root) - dzeta root_full,
         * root_full - root = da2 / (root_full + root) */
        double d2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
        double a2_full = p->a * p->a + p->da2;
        if (a2_full < 0.0) a2_full = 0.0;
        double s0 = d2 + p->a * p->a, full_s0 = d2 + a2_full;
        *cusp_full = !(full_s0 > 0.0);
        tj s, root, full, sum, inv;
        tj_zero(&s, m);
        for (int k = 0; k < 3; ++k) s.c[1 + k] = 2.0 * d[k];
        s.c[4] = s.c[7] = s.c[9] = 1.0;
        if (s0 > 0.0 && full_s0 > 0.0) {
            s.c[0] = s0;
            tj_sqrtj(&root, &s, n);
            s.c[0] = full_s0;
            tj_sqrtj(&full, &s, n);
            tj_copy(&sum, &root, n);
            tj_axpy(&sum, 1.0, &full, n);
            tj_powr(&inv, &sum, -1.0, n);
            for (int k = 0; k < tj_ncoef[n]; ++k) g.re[k] -= p->zeta * p->da2 * inv.c[k] + p->dzeta * full.c[k];
        } else if (full_s0 > 0.0) {
            s.c[0] = full_s0;
            tj_sqrtj(&full, &s, n);
            for (int k = 0; k < tj_ncoef[n]; ++k) g.re[k] -= (p->zeta + p->dzeta) * full.c[k];
        } else if (s0 > 0.0) {
            s.c[0] = s0;
            tj_sqrtj(&root, &s, n);
            for (int k = 0; k < tj_ncoef[n]; ++k) g.re[k] += p->zeta * root.c[k];
        }
    }
    jet_expm1(u, &g, n);
}

/* the vector potential a to order n; returns 0 when it vanishes identically */
/* a += one nonlinear source's potential, to order n */
static void add_source_jet(const toylc_source *q, const double r[3], int n, tj a[3])
{
    tj d[3], s2, w, w3;
    for (int i = 0; i < 3; ++i) {
        tj_const(&d[i], r[i] - q->X[i], n);
        if (n >= 1) d[i].c[1 + i] = 1.0;
    }
    tj_zero(&s2, n);
    for (int i = 0; i < 3; ++i) tj_mla(&s2, 1.0, &d[i], &d[i], n);
    s2.c[0] += q->s0 * q->s0;
    tj_powr(&w, &s2, -0.5, n);
    tj_powr(&w3, &s2, -1.5, n);
    tj vd, vdw;
    tj_zero(&vd, n);
    for (int i = 0; i < 3; ++i) tj_axpy(&vd, q->v[i], &d[i], n);
    tj_mul(&vdw, &vd, &w3, n);
    for (int i = 0; i < 3; ++i) {
        if (q->kind == TOYLC_SOURCE_DIPOLE) {
            int j = (i + 1) % 3, k = (i + 2) % 3;
            tj cr;
            tj_zero(&cr, n);
            tj_axpy(&cr, q->v[j], &d[k], n);
            tj_axpy(&cr, -q->v[k], &d[j], n);
            tj_mla(&a[i], 1.0, &cr, &w3, n);
        } else if (q->kind == TOYLC_SOURCE_GAUNT) {
            tj_axpy(&a[i], q->v[i], &w, n);
        } else {
            tj_axpy(&a[i], 0.5 * q->v[i], &w, n);
            tj_axpy(&a[i], 0.5 * q->v[i] * q->s0 * q->s0, &w3, n);
            tj_mla(&a[i], 0.5, &vdw, &d[i], n);
        }
    }
}

static int vecpot_jet(const toylc_vecpot *vp, const toylc_source *src, int ns, const double r[3], int n, tj a[3])
{
    int any = ns > 0;
    for (int i = 0; i < 3; ++i) {
        tj_zero(&a[i], n < 1 ? 1 : n);
        a[i].c[0] = vp->a0[i] + vp->A[3 * i] * r[0] + vp->A[3 * i + 1] * r[1] + vp->A[3 * i + 2] * r[2];
        for (int j = 0; j < 3; ++j) a[i].c[1 + j] = vp->A[3 * i + j];
        any |= vp->a0[i] != 0.0 || vp->A[3 * i] != 0.0 || vp->A[3 * i + 1] != 0.0 || vp->A[3 * i + 2] != 0.0;
    }
    for (int k = 0; k < ns; ++k) add_source_jet(&src[k], r, n < 1 ? 1 : n, a);
    return any;
}

/* S = sigma . (-i grad) psi to order n from psi to order n + 1 */
static void sigma_p(spinj *S, const spinj *psi, int n)
{
    tjc d;
    spinj_zero(S, n);
    tjc_deriv(&d, &psi->c[0], 2, n + 1); tjc_axpy(&S->c[0], 0.0, -1.0, &d, n); /* -i dz psi1 */
    tjc_deriv(&d, &psi->c[1], 0, n + 1); tjc_axpy(&S->c[0], 0.0, -1.0, &d, n); /* -i dx psi2 */
    tjc_deriv(&d, &psi->c[1], 1, n + 1); tjc_axpy(&S->c[0], -1.0, 0.0, &d, n); /* -dy psi2 */
    tjc_deriv(&d, &psi->c[0], 0, n + 1); tjc_axpy(&S->c[1], 0.0, -1.0, &d, n); /* -i dx psi1 */
    tjc_deriv(&d, &psi->c[0], 1, n + 1); tjc_axpy(&S->c[1], 1.0, 0.0, &d, n);  /* dy psi1 */
    tjc_deriv(&d, &psi->c[1], 2, n + 1); tjc_axpy(&S->c[1], 0.0, 1.0, &d, n);  /* i dz psi2 */
}

/* S += sigma . a psi to order n */
static void sigma_a_add(spinj *S, const tj a[3], const spinj *psi, int n)
{
    const tjc *u = &psi->c[0], *v = &psi->c[1];
    tjc *S1 = &S->c[0], *S2 = &S->c[1];
    tj_rmla(S1->re, 1.0, a[2].c, u->re, n); tj_rmla(S1->im, 1.0, a[2].c, u->im, n);
    tj_rmla(S1->re, 1.0, a[0].c, v->re, n); tj_rmla(S1->im, 1.0, a[0].c, v->im, n);
    tj_rmla(S1->re, 1.0, a[1].c, v->im, n); tj_rmla(S1->im, -1.0, a[1].c, v->re, n);
    tj_rmla(S2->re, 1.0, a[0].c, u->re, n); tj_rmla(S2->im, 1.0, a[0].c, u->im, n);
    tj_rmla(S2->re, -1.0, a[1].c, u->im, n); tj_rmla(S2->im, 1.0, a[1].c, u->re, n);
    tj_rmla(S2->re, -1.0, a[2].c, v->re, n); tj_rmla(S2->im, -1.0, a[2].c, v->im, n);
}

static void spinj_dot(tj *c, double w, const spinj *a, const spinj *b, int n) /* c += w Re a^+ b */
{
    tj_mla_redot(c, w, &a->c[0], &b->c[0], n);
    tj_mla_redot(c, w, &a->c[1], &b->c[1], n);
}
/* j[k] += w Re a^+ sigma_k b */
static void spinj_sigma(tj j[3], double w, const spinj *a, const spinj *b, int n)
{
    tj_mla_redot(&j[0], w, &a->c[0], &b->c[1], n);
    tj_mla_redot(&j[0], w, &a->c[1], &b->c[0], n);
    tj_mla_imdot(&j[1], w, &a->c[0], &b->c[1], n);
    tj_mla_imdot(&j[1], -w, &a->c[1], &b->c[0], n);
    tj_mla_redot(&j[2], w, &a->c[0], &b->c[0], n);
    tj_mla_redot(&j[2], -w, &a->c[1], &b->c[1], n);
}

typedef struct {
    tj J0, dJ0, j[3], dj[3];
    tj J0t, jc[3]; /* time derivative and convective current: zero for static states */
    double source; /* continuity source */
    double rhoL, lapL, GL, KL;
    int cusp_base, cusp_full;
} static_jets;

static void eval_static(const toylc_state *s, const double r[3], int K, static_jets *o)
{
    int np = K + 1;
    spinj psiB, psiP, SB, SP;
    spinj_zero(&psiB, np);
    spinj_zero(&psiP, np);
    int hasP = 0;
    o->cusp_base = o->cusp_full = 0;
    for (int32_t i = 0; i < s->n_prim; ++i) {
        const toylc_prim *p = &s->prim[i];
        tjc f;
        int cb = toylc_prim_jet(p, r, np, &f);
        if (p->pert) o->cusp_full |= cb;
        else o->cusp_base |= cb;
        spinj *t = p->pert ? &psiP : &psiB;
        hasP |= p->pert;
        for (int al = 0; al < 2; ++al)
            if (p->Cr[al] != 0.0 || p->Ci[al] != 0.0) tjc_axpy(&t->c[al], p->Cr[al], p->Ci[al], &f, np);
        if (p->has_delta) {
            /* changed primitive minus base: (C + dC) f (exp(dE) - 1) + dC f */
            tjc u, fu;
            int cf = cb;
            prim_delta_jet(p, r, np, &u, &cf);
            o->cusp_full |= cf;
            tjc_mul(&fu, &f, &u, np);
            for (int al = 0; al < 2; ++al) {
                tjc_axpy(&psiP.c[al], p->Cr[al] + p->dCr[al], p->Ci[al] + p->dCi[al], &fu, np);
                tjc_axpy(&psiP.c[al], p->dCr[al], p->dCi[al], &f, np);
            }
            hasP = 1;
        } else if (!p->pert) {
            o->cusp_full |= cb;
        }
    }
    /* a: without the perturbation, ad: the perturbation's part, at = a + ad */
    tj a[3], ad[3], at[3];
    int hasA = vecpot_jet(&s->vp, s->src, s->n_src, r, K, a);
    int hasAd = vecpot_jet(&s->vpd, s->srcd, s->n_srcd, r, K, ad);
    for (int k = 0; k < 3; ++k) {
        tj_copy(&at[k], &a[k], K < 1 ? 1 : K);
        tj_axpy(&at[k], 1.0, &ad[k], K < 1 ? 1 : K);
    }
    sigma_p(&SB, &psiB, K);
    if (hasA) sigma_a_add(&SB, a, &psiB, K);
    int pertS = hasP || hasAd; /* S of the perturbation: sigma (p + at) psiP + sigma ad psiB */
    if (pertS) {
        sigma_p(&SP, &psiP, K);
        if (hasA || hasAd) sigma_a_add(&SP, at, &psiP, K);
        if (hasAd) sigma_a_add(&SP, ad, &psiB, K);
    }
    double dk = s->kappa_delta;
    if (!pertS && dk != 0.0) spinj_zero(&SP, K);
    tj nB, nd, jB[3], jd[3];
    tj_zero(&nB, K);
    tj_zero(&nd, K);
    for (int k = 0; k < 3; ++k) {
        tj_zero(&jB[k], K);
        tj_zero(&jd[k], K);
    }
    spinj_dot(&nB, 1.0, &psiB, &psiB, K);
    spinj_dot(&nB, s->kappa, &SB, &SB, K);
    spinj_sigma(jB, 1.0, &psiB, &SB, K);
    if (pertS) {
        spinj_dot(&nd, 2.0, &psiB, &psiP, K);
        spinj_dot(&nd, 1.0, &psiP, &psiP, K);
        spinj_dot(&nd, 2.0 * (s->kappa + dk), &SB, &SP, K);
        spinj_dot(&nd, s->kappa + dk, &SP, &SP, K);
        spinj_sigma(jd, 1.0, &psiB, &SP, K);
        spinj_sigma(jd, 1.0, &psiP, &SB, K);
        spinj_sigma(jd, 1.0, &psiP, &SP, K);
    }
    if (dk != 0.0) spinj_dot(&nd, dk, &SB, &SB, K);
    double N0 = s->N0, N = s->N0 + s->dN;
    tj_zero(&o->J0, K);
    tj_zero(&o->dJ0, K);
    tj_axpy(&o->J0, 1.0 / N, &nB, K);
    tj_axpy(&o->J0, 1.0 / N, &nd, K);
    tj_axpy(&o->dJ0, 1.0 / N, &nd, K);
    tj_axpy(&o->dJ0, -s->dN / (N0 * N), &nB, K);
    for (int k = 0; k < 3; ++k) {
        tj_zero(&o->j[k], K);
        tj_zero(&o->dj[k], K);
        tj_axpy(&o->j[k], 1.0 / N, &jB[k], K);
        tj_axpy(&o->j[k], 1.0 / N, &jd[k], K);
        tj_axpy(&o->dj[k], 1.0 / N, &jd[k], K);
        tj_axpy(&o->dj[k], -s->dN / (N0 * N), &jB[k], K);
    }
    /* large component: density and gauge-covariant kinetic densities */
    int nl = np < 2 ? np : 2;
    spinj psi;
    spinj_zero(&psi, nl);
    for (int al = 0; al < 2; ++al) {
        tjc_axpy(&psi.c[al], 1.0, 0.0, &psiB.c[al], nl);
        tjc_axpy(&psi.c[al], 1.0, 0.0, &psiP.c[al], nl);
    }
    tj rl;
    tj_zero(&rl, nl);
    spinj_dot(&rl, 1.0, &psi, &psi, nl);
    o->rhoL = rl.c[0] / N;
    o->lapL = nl >= 2 ? 2.0 * (rl.c[4] + rl.c[7] + rl.c[9]) / N : NAN;
    double G = 0.0, Kd = 0.0, diva = at[0].c[1] + at[1].c[2] + at[2].c[3];
    double a2 = at[0].c[0] * at[0].c[0] + at[1].c[0] * at[1].c[0] + at[2].c[0] * at[2].c[0];
    for (int al = 0; al < 2; ++al) {
        const tjc *u = &psi.c[al];
        double pr = u->re[0], pi = u->im[0];
        for (int k = 0; k < 3; ++k) {
            /* pi_k psi = -i d_k psi + a_k psi */
            double wr = u->im[1 + k] + at[k].c[0] * pr, wi = -u->re[1 + k] + at[k].c[0] * pi;
            G += wr * wr + wi * wi;
        }
        if (nl >= 2) {
            /* pi^2 psi = -lap psi - 2 i a . grad psi - i (div a) psi + |a|^2 psi */
            double lr = 2.0 * (u->re[4] + u->re[7] + u->re[9]), li = 2.0 * (u->im[4] + u->im[7] + u->im[9]);
            double gr = 0.0, gi = 0.0;
            for (int k = 0; k < 3; ++k) {
                gr += at[k].c[0] * u->re[1 + k];
                gi += at[k].c[0] * u->im[1 + k];
            }
            double qr = -lr + 2.0 * gi + diva * pi + a2 * pr, qi = -li - 2.0 * gr - diva * pr + a2 * pi;
            Kd += pr * qr + pi * qi;
        }
    }
    o->GL = 0.5 * G / N;
    o->KL = nl >= 2 ? 0.5 * Kd / N : NAN;
}

/* out = sum_{|b| <= n, |b| <= Pn - |e_dir|} coef mono[b]: P(D) (dir < 0) or its derivative dP / dD_dir (D) */
static void compose_poly(tj *out, const tj *P, int Pn, const tj *mono, int n, int dir)
{
    tj_zero(out, n);
    int top = dir < 0 ? Pn : Pn - 1;
    if (top > n) top = n;
    for (int k = 0; k < tj_ncoef[top]; ++k) {
        double w = dir < 0 ? P->c[k] : (tj_exp[k][dir] + 1) * P->c[tj_up[k][dir]];
        tj_axpy(out, w, &mono[k], n);
    }
}

/*
 * A driven state: the static state at X0 = X_t(r), composed with the deformation's jets, J0 = J0_s(X) det DX and
 * j = adj(DX) j_s(X) + jc, with the convective current jc = -adj(DX) J0_s(X) dX/dt, so that d J0/dt + div jc = 0 and
 * div (j - jc) = det DX (div j_s)(X) = source. With need_t (K <= 3), d J0/dt and jc to order K.
 */
static void eval_driven(const toylc_state *s, const double r[3], int K, int need_t, static_jets *o)
{
    tj Y[3], Yt[3];
    toylc_drive_jets(s, r, s->t, K + 1, Y, Yt);
    const double Y0[3] = {Y[0].c[0], Y[1].c[0], Y[2].c[0]};
    int Ks = K + need_t; /* the time derivative needs one static order more */
    static_jets st;
    eval_static(s, Y0, Ks, &st);
    /* monomials of D = X - X0 as jets */
    tj D[3], mono[TOYLC_NDERIV];
    for (int i = 0; i < 3; ++i) {
        tj_copy(&D[i], &Y[i], K);
        D[i].c[0] = 0.0;
    }
    tj_const(&mono[0], 1.0, K);
    for (int k = 1; k < tj_ncoef[K]; ++k) {
        int i = tj_exp[k][0] > 0 ? 0 : (tj_exp[k][1] > 0 ? 1 : 2);
        tj_mul(&mono[k], &mono[tj_dn[k][i]], &D[i], K);
    }
    /* DX, its time derivative, adjugate and determinant to order K */
    tj A[9], At[9], adj[9], det, dett;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) {
            tj_deriv(&A[3 * i + j], &Y[i], j, K + 1);
            tj_deriv(&At[3 * i + j], &Yt[i], j, K + 1);
        }
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) {
            /* cofactor of A_ji */
            int a = (j + 1) % 3, b = (j + 2) % 3, c = (i + 1) % 3, d = (i + 2) % 3;
            tj_zero(&adj[3 * i + j], K);
            tj_mla(&adj[3 * i + j], 1.0, &A[3 * a + c], &A[3 * b + d], K);
            tj_mla(&adj[3 * i + j], -1.0, &A[3 * a + d], &A[3 * b + c], K);
        }
    tj_zero(&det, K);
    tj_zero(&dett, K);
    for (int k = 0; k < 3; ++k) tj_mla(&det, 1.0, &A[k], &adj[3 * k], K);
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) tj_mla(&dett, 1.0, &adj[3 * j + i], &At[3 * i + j], K);
    /* densities */
    tj P, dP, jP[3];
    compose_poly(&P, &st.J0, Ks, mono, K, -1);
    compose_poly(&dP, &st.dJ0, Ks, mono, K, -1);
    tj_zero(&o->J0, K);
    tj_mla(&o->J0, 1.0, &P, &det, K);
    tj_zero(&o->dJ0, K);
    tj_mla(&o->dJ0, 1.0, &dP, &det, K);
    for (int pass = 0; pass < 2; ++pass) {
        const tj *js = pass ? st.dj : st.j;
        const tj *J = pass ? &dP : &P;
        tj *out = pass ? o->dj : o->j;
        for (int k = 0; k < 3; ++k) {
            compose_poly(&jP[k], &js[k], Ks, mono, K, -1);
            tj_mla(&jP[k], -1.0, J, &Yt[k], K);
        }
        for (int i = 0; i < 3; ++i) {
            tj_zero(&out[i], K);
            for (int k = 0; k < 3; ++k) tj_mla(&out[i], 1.0, &adj[3 * i + k], &jP[k], K);
        }
    }
    tj_zero(&o->J0t, K);
    for (int k = 0; k < 3; ++k) tj_zero(&o->jc[k], K);
    if (need_t) {
        tj Pt, Q;
        tj_zero(&Pt, K);
        for (int i = 0; i < 3; ++i) {
            compose_poly(&Q, &st.J0, Ks, mono, K, i);
            tj_mla(&Pt, 1.0, &Q, &Yt[i], K);
        }
        tj_mla(&o->J0t, 1.0, &Pt, &det, K);
        tj_mla(&o->J0t, 1.0, &P, &dett, K);
        for (int k = 0; k < 3; ++k) {
            tj_zero(&jP[k], K);
            tj_mla(&jP[k], -1.0, &P, &Yt[k], K);
        }
        for (int i = 0; i < 3; ++i)
            for (int k = 0; k < 3; ++k) tj_mla(&o->jc[i], 1.0, &adj[3 * i + k], &jP[k], K);
    }
    o->source = Ks >= 1 ? det.c[0] * (st.j[0].c[1] + st.j[1].c[2] + st.j[2].c[3]) : NAN;
    o->rhoL = st.rhoL * det.c[0]; /* the large component transported as a half density */
    o->lapL = o->GL = o->KL = NAN;
    o->cusp_base = st.cusp_base;
    o->cusp_full = st.cusp_full;
}

static void eval_state(const toylc_state *s, const double r[3], int K, int need_t, static_jets *o)
{
    if (s->n_drive > 0) {
        eval_driven(s, r, K, need_t, o);
        return;
    }
    eval_static(s, r, K, o);
    tj_zero(&o->J0t, K);
    for (int k = 0; k < 3; ++k) tj_zero(&o->jc[k], K);
    o->source = K >= 1 ? o->j[0].c[1] + o->j[1].c[2] + o->j[2].c[3] : NAN;
}

int32_t toylc_eval(const toylc_state *s, const double r[3], int32_t order, toylc_point *pt)
{
    static const int ih[6] = {4, 7, 9, 5, 6, 8}, it[10] = {10, 16, 19, 11, 12, 13, 17, 15, 18, 14};
    static const double fh[6] = {2, 2, 2, 1, 1, 1}, ft[10] = {6, 6, 6, 2, 2, 2, 2, 2, 2, 1};
    if (order < 0 || order > 3 || !isfinite(r[0]) || !isfinite(r[1]) || !isfinite(r[2])) return TOYLC_EINVAL;
    static_jets o;
    eval_state(s, r, order, 1, &o);
    pt->order = order;
    pt->J0t = o.J0t.c[0];
    for (int k = 0; k < 3; ++k) pt->gt[k] = order >= 1 ? o.J0t.c[1 + k] : NAN;
    for (int k = 0; k < 6; ++k) pt->Ht[k] = order >= 2 ? fh[k] * o.J0t.c[ih[k]] : NAN;
    pt->source = o.source;
    for (int k = 0; k < 3; ++k) {
        pt->jc[k] = o.jc[k].c[0];
        for (int m = 0; m < 3; ++m) pt->Djc[3 * k + m] = order >= 1 ? o.jc[k].c[1 + m] : NAN;
    }
    pt->J0 = o.J0.c[0];
    pt->dJ0 = o.dJ0.c[0];
    for (int k = 0; k < 3; ++k) {
        pt->g[k] = order >= 1 ? o.J0.c[1 + k] : NAN;
        pt->dg[k] = order >= 1 ? o.dJ0.c[1 + k] : NAN;
        pt->j[k] = o.j[k].c[0];
        pt->dj[k] = o.dj[k].c[0];
        for (int m = 0; m < 3; ++m) {
            pt->Dj[3 * k + m] = order >= 1 ? o.j[k].c[1 + m] : NAN;
            pt->dDj[3 * k + m] = order >= 1 ? o.dj[k].c[1 + m] : NAN;
        }
    }
    pt->divj = pt->Dj[0] + pt->Dj[4] + pt->Dj[8];
    for (int k = 0; k < 6; ++k) {
        pt->H[k] = order >= 2 ? fh[k] * o.J0.c[ih[k]] : NAN;
        pt->dH[k] = order >= 2 ? fh[k] * o.dJ0.c[ih[k]] : NAN;
    }
    for (int k = 0; k < 10; ++k) {
        pt->T[k] = order >= 3 ? ft[k] * o.J0.c[it[k]] : NAN;
        pt->dT[k] = order >= 3 ? ft[k] * o.dJ0.c[it[k]] : NAN;
    }
    pt->rhoL = o.rhoL;
    pt->lapL = o.lapL;
    pt->GL = o.GL;
    pt->KL = o.KL;
    if (o.cusp_base || o.cusp_full) {
        /* on a point nucleus psi_L has no derivative: only the nonrelativistic values survive */
        int bad_full = o.cusp_full && s->kappa + s->kappa_delta != 0.0;
        int bad_base = o.cusp_base && s->kappa != 0.0;
        for (int k = 0; k < 3; ++k) {
            pt->g[k] = pt->dg[k] = pt->j[k] = pt->dj[k] = NAN;
            for (int m = 0; m < 3; ++m) pt->Dj[3 * k + m] = pt->dDj[3 * k + m] = NAN;
        }
        for (int k = 0; k < 6; ++k) pt->H[k] = pt->dH[k] = NAN;
        for (int k = 0; k < 10; ++k) pt->T[k] = pt->dT[k] = NAN;
        pt->divj = pt->lapL = pt->GL = pt->KL = pt->J0t = pt->source = NAN;
        for (int k = 0; k < 3; ++k) pt->gt[k] = NAN;
        for (int k = 0; k < 6; ++k) pt->Ht[k] = NAN;
        for (int k = 0; k < 9; ++k) pt->Djc[k] = NAN;
        if (bad_full) pt->J0 = pt->dJ0 = pt->jc[0] = pt->jc[1] = pt->jc[2] = NAN;
        else if (bad_base) pt->dJ0 = NAN;
        if (order != 0 || bad_full || bad_base) return TOYLC_ECUSP;
        if (!isfinite(pt->J0) || !isfinite(pt->dJ0) || !isfinite(pt->rhoL) || !isfinite(pt->jc[0]) ||
            !isfinite(pt->jc[1]) || !isfinite(pt->jc[2]))
            return TOYLC_EINVAL;
        return TOYLC_OK;
    }
    /* a result that is not a finite number (NaN, or an overflow) is an error; the fields that are NaN by design are not
     * asked */
    int bad = !isfinite(pt->J0) || !isfinite(pt->dJ0) || !isfinite(pt->rhoL) || !isfinite(pt->J0t) ||
              (s->n_drive == 0 && !isfinite(pt->GL)) || (s->n_drive > 0 && !isfinite(pt->source));
    for (int k = 0; k < 3; ++k) bad |= !isfinite(pt->j[k]) || !isfinite(pt->dj[k]) || !isfinite(pt->jc[k]);
    if (order >= 1) {
        bad |= !isfinite(pt->divj) || !isfinite(pt->source) ||
               (s->n_drive == 0 && (!isfinite(pt->lapL) || !isfinite(pt->KL)));
        for (int k = 0; k < 3; ++k) bad |= !isfinite(pt->g[k]) || !isfinite(pt->dg[k]) || !isfinite(pt->gt[k]);
        for (int k = 0; k < 9; ++k) bad |= !isfinite(pt->Dj[k]) || !isfinite(pt->dDj[k]) || !isfinite(pt->Djc[k]);
    }
    if (order >= 2)
        for (int k = 0; k < 6; ++k) bad |= !isfinite(pt->H[k]) || !isfinite(pt->dH[k]) || !isfinite(pt->Ht[k]);
    if (order >= 3)
        for (int k = 0; k < 10; ++k) bad |= !isfinite(pt->T[k]) || !isfinite(pt->dT[k]);
    return bad ? TOYLC_EINVAL : TOYLC_OK;
}

int32_t toylc_eval_jet(const toylc_state *s, const double r[3], int32_t order, toylc_jet_out *out)
{
    static const double fact[8] = {1, 1, 2, 6, 24, 120, 720, 5040};
    if (order < 0 || order > TOYLC_MAX_ORDER || !isfinite(r[0]) || !isfinite(r[1]) || !isfinite(r[2]))
        return TOYLC_EINVAL;
    static_jets o;
    eval_state(s, r, order, 0, &o);
    out->order = order;
    for (int k = 0; k < tj_ncoef[order]; ++k) {
        double f = fact[tj_exp[k][0]] * fact[tj_exp[k][1]] * fact[tj_exp[k][2]];
        out->J0[k] = f * o.J0.c[k];
        out->dJ0[k] = f * o.dJ0.c[k];
        for (int i = 0; i < 3; ++i) {
            out->j[i][k] = f * o.j[i].c[k];
            out->dj[i][k] = f * o.dj[i].c[k];
        }
    }
    if (o.cusp_base || o.cusp_full) {
        int bad_full = o.cusp_full && s->kappa + s->kappa_delta != 0.0;
        int bad_base = o.cusp_base && s->kappa != 0.0;
        for (int k = bad_full ? 0 : 1; k < tj_ncoef[order]; ++k) out->J0[k] = NAN;
        for (int k = (bad_full || bad_base) ? 0 : 1; k < tj_ncoef[order]; ++k) out->dJ0[k] = NAN;
        for (int k = 0; k < tj_ncoef[order]; ++k)
            for (int i = 0; i < 3; ++i) out->j[i][k] = out->dj[i][k] = NAN;
        if (order != 0 || bad_full || bad_base) return TOYLC_ECUSP;
        return (!isfinite(out->J0[0]) || !isfinite(out->dJ0[0])) ? TOYLC_EINVAL : TOYLC_OK;
    }
    int bad = 0;
    for (int k = 0; k < tj_ncoef[order]; ++k) {
        bad |= !isfinite(out->J0[k]) || !isfinite(out->dJ0[k]);
        for (int i = 0; i < 3; ++i) bad |= !isfinite(out->j[i][k]) || !isfinite(out->dj[i][k]);
    }
    return bad ? TOYLC_EINVAL : TOYLC_OK;
}
