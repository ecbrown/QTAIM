/*
 * toylc_norm.c -- closed-form normalisation  N = int |psi_L|^2 + |psi_S|^2.
 * Gaussians (any quadratic form, complex linear exponent, polynomial prefactor, linear vector potential): a pair
 * product is a polynomial times a Gaussian with complex mean, whose moments follow from the recursion
 * E[y_i y^m] = mu_i E[y^m] + sum_j S_ij m_j E[y^(m - e_j)].
 * Point-nucleus 1s Slaters without field: the two-centre overlap and kinetic integrals for equal inverse lengths
 * (any lengths on one centre).
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <string.h>

#include "toylc.h"
#include "toylc_jet.h"

#define PD 8
#define PN 165 /* monomials in three variables to degree 8 */
#define TL_PI 3.14159265358979323846

typedef struct { double re, im; } cx;
typedef struct { cx v[PN]; } poly;

static cx cmk(double a, double b) { cx z = {a, b}; return z; }
static cx cadd(cx a, cx b) { return cmk(a.re + b.re, a.im + b.im); }
static cx cmul(cx a, cx b) { return cmk(a.re * b.re - a.im * b.im, a.re * b.im + a.im * b.re); }
static cx cconj(cx a) { return cmk(a.re, -a.im); }
static cx cscale(double w, cx a) { return cmk(w * a.re, w * a.im); }
static cx cexpz(cx a) { double e = exp(a.re); return cmk(e * cos(a.im), e * sin(a.im)); }

/* exponents of monomial k, generated in order of total degree */
static void mono_table(int e[PN][3])
{
    int n = 0;
    for (int d = 0; d <= PD; ++d)
        for (int a = d; a >= 0; --a)
            for (int c = 0; c <= d - a; ++c) {
                e[n][0] = a; e[n][1] = d - a - c; e[n][2] = c;
                ++n;
            }
}
static int pidx(int a, int b, int c)
{
    int n = a + b + c, k = b + c;
    return n * (n + 1) * (n + 2) / 6 + k * (k + 1) / 2 + c;
}

static void poly_zero(poly *p) { memset(p, 0, sizeof *p); }
static void poly_axpy(poly *y, cx w, const poly *x)
{
    for (int k = 0; k < PN; ++k) y->v[k] = cadd(y->v[k], cmul(w, x->v[k]));
}
static void poly_mul(poly *out, const poly *a, const poly *b, int e[PN][3])
{
    poly_zero(out);
    for (int i = 0; i < PN; ++i) {
        if (a->v[i].re == 0.0 && a->v[i].im == 0.0) continue;
        for (int j = 0; j < PN; ++j) {
            if (b->v[j].re == 0.0 && b->v[j].im == 0.0) continue;
            if (e[i][0] + e[j][0] + e[i][1] + e[j][1] + e[i][2] + e[j][2] > PD) continue;
            int k = pidx(e[i][0] + e[j][0], e[i][1] + e[j][1], e[i][2] + e[j][2]);
            out->v[k] = cadd(out->v[k], cmul(a->v[i], b->v[j]));
        }
    }
}
static void poly_deriv(poly *out, const poly *a, int dir, int e[PN][3])
{
    poly_zero(out);
    for (int k = 0; k < PN; ++k) {
        if (e[k][dir] == 0) continue;
        int t[3] = {e[k][0], e[k][1], e[k][2]};
        --t[dir];
        int m = pidx(t[0], t[1], t[2]);
        out->v[m] = cadd(out->v[m], cscale(e[k][dir], a->v[k]));
    }
}
/* P(y + s) for the primitive's prefactor (degree <= 3), s = shift */
static void poly_prefactor(poly *out, const toylc_prim *p, const double shift[3])
{
    static const double bin[4][4] = {{1, 0, 0, 0}, {1, 1, 0, 0}, {1, 2, 1, 0}, {1, 3, 3, 1}};
    poly_zero(out);
    for (int k = 0; k < tj_ncoef[p->deg]; ++k) {
        cx c = cmk(p->Pr[k], p->Pi[k]);
        if (c.re == 0.0 && c.im == 0.0) continue;
        const signed char *b = tj_exp[k];
        for (int i = 0; i <= b[0]; ++i)
            for (int j = 0; j <= b[1]; ++j)
                for (int l = 0; l <= b[2]; ++l) {
                    double w = bin[b[0]][i] * bin[b[1]][j] * bin[b[2]][l] * pow(shift[0], b[0] - i) *
                               pow(shift[1], b[1] - j) * pow(shift[2], b[2] - l);
                    int m = pidx(i, j, l);
                    out->v[m] = cadd(out->v[m], cscale(w, c));
                }
    }
}
static void poly_linear(poly *out, cx c0, const cx c[3])
{
    poly_zero(out);
    out->v[0] = c0;
    out->v[pidx(1, 0, 0)] = c[0];
    out->v[pidx(0, 1, 0)] = c[1];
    out->v[pidx(0, 0, 1)] = c[2];
}
/* U_i with pi (P e^E) = U e^E, in y = r - mu: U_i = -i d_i P + P (a_i - i d_i E) */
static void poly_pi(poly U[3], const toylc_prim *p, const poly *P, const double mu[3], const toylc_vecpot *vp,
                    int e[PN][3])
{
    static const int q[3][3] = {{0, 3, 4}, {3, 1, 5}, {4, 5, 2}};
    for (int i = 0; i < 3; ++i) {
        double Md = 0.0, am = vp->a0[i];
        for (int j = 0; j < 3; ++j) {
            Md += p->M[q[i][j]] * (mu[j] - p->X[j]);
            am += vp->A[3 * i + j] * mu[j];
        }
        /* d_i E = -2 (M (y + mu - X))_i + v_i */
        cx c0 = cmk(am + p->vi[i], -(-2.0 * Md + p->vr[i])), c[3];
        for (int j = 0; j < 3; ++j) c[j] = cmk(vp->A[3 * i + j], 2.0 * p->M[q[i][j]]);
        poly lin, dP, prod;
        poly_linear(&lin, c0, c);
        poly_mul(&prod, P, &lin, e);
        poly_deriv(&dP, P, i, e);
        poly_axpy(&prod, cmk(0.0, -1.0), &dP);
        U[i] = prod;
    }
}

static double det3(const double K[9])
{
    return K[0] * (K[4] * K[8] - K[5] * K[7]) - K[1] * (K[3] * K[8] - K[5] * K[6]) + K[2] * (K[3] * K[7] - K[4] * K[6]);
}
static void inv3(const double K[9], double det, double I[9])
{
    I[0] = (K[4] * K[8] - K[5] * K[7]) / det; I[1] = (K[2] * K[7] - K[1] * K[8]) / det; I[2] = (K[1] * K[5] - K[2] * K[4]) / det;
    I[3] = (K[5] * K[6] - K[3] * K[8]) / det; I[4] = (K[0] * K[8] - K[2] * K[6]) / det; I[5] = (K[2] * K[3] - K[0] * K[5]) / det;
    I[6] = (K[3] * K[7] - K[4] * K[6]) / det; I[7] = (K[1] * K[6] - K[0] * K[7]) / det; I[8] = (K[0] * K[4] - K[1] * K[3]) / det;
}

/* spin factors of a pair: o = C_p^+ C_q and s[k] = C_p^+ sigma_k C_q */
static void spin_pair(const toylc_prim *p, const toylc_prim *q, cx *o, cx s[3])
{
    cx a0 = cmk(p->Cr[0], -p->Ci[0]), a1 = cmk(p->Cr[1], -p->Ci[1]);
    cx b0 = cmk(q->Cr[0], q->Ci[0]), b1 = cmk(q->Cr[1], q->Ci[1]);
    *o = cadd(cmul(a0, b0), cmul(a1, b1));
    s[0] = cadd(cmul(a0, b1), cmul(a1, b0));
    s[1] = cmul(cmk(0.0, 1.0), cadd(cmul(a1, b0), cscale(-1.0, cmul(a0, b1))));
    s[2] = cadd(cmul(a0, b0), cscale(-1.0, cmul(a1, b1)));
}

static int gauss_integral(double kappa, const toylc_vecpot *vp, const toylc_prim *p, const toylc_prim *q, double *out,
                          int e[PN][3])
{
    static const int qi[3][3] = {{0, 3, 4}, {3, 1, 5}, {4, 5, 2}};
    double K[9], wr[3], wi[3];
    cx k0 = cmk(0.0, 0.0);
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) K[3 * i + j] = p->M[qi[i][j]] + q->M[qi[i][j]];
    for (int i = 0; i < 3; ++i) {
        double Mp = 0.0, Mq = 0.0;
        for (int j = 0; j < 3; ++j) {
            Mp += p->M[qi[i][j]] * p->X[j];
            Mq += q->M[qi[i][j]] * q->X[j];
        }
        wr[i] = 2.0 * (Mp + Mq) + p->vr[i] + q->vr[i];
        wi[i] = -p->vi[i] + q->vi[i];
        k0.re += -p->X[i] * Mp - q->X[i] * Mq - p->vr[i] * p->X[i] - q->vr[i] * q->X[i];
        k0.im += p->vi[i] * p->X[i] - q->vi[i] * q->X[i];
    }
    k0.re += p->g0r + q->g0r;
    k0.im += -p->g0i + q->g0i;
    double det = det3(K);
    if (!(K[0] > 0.0) || !(K[0] * K[4] - K[1] * K[3] > 0.0) || !(det > 0.0)) return TOYLC_EINVAL;
    double I[9], mu[3], wIw = 0.0, muKmu = 0.0;
    inv3(K, det, I);
    for (int i = 0; i < 3; ++i) mu[i] = 0.5 * (I[3 * i] * wr[0] + I[3 * i + 1] * wr[1] + I[3 * i + 2] * wr[2]);
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) {
            wIw += wi[i] * I[3 * i + j] * wi[j];
            muKmu += mu[i] * K[3 * i + j] * mu[j];
        }
    cx k1 = k0;
    for (int i = 0; i < 3; ++i) {
        k1.re += wr[i] * mu[i];
        k1.im += wi[i] * mu[i];
    }
    k1.re += -muKmu - 0.25 * wIw;
    cx value = cscale(sqrt(TL_PI * TL_PI * TL_PI / det), cexpz(k1));
    /* moments of y = r - mu: complex mean i K^-1 wi / 2, covariance K^-1 / 2 */
    cx mean[3], mom[PN];
    for (int i = 0; i < 3; ++i) mean[i] = cmk(0.0, 0.5 * (I[3 * i] * wi[0] + I[3 * i + 1] * wi[1] + I[3 * i + 2] * wi[2]));
    mom[0] = cmk(1.0, 0.0);
    for (int k = 1; k < PN; ++k) {
        int i = e[k][0] > 0 ? 0 : (e[k][1] > 0 ? 1 : 2);
        int m[3] = {e[k][0], e[k][1], e[k][2]};
        --m[i];
        cx s = cmul(mean[i], mom[pidx(m[0], m[1], m[2])]);
        for (int j = 0; j < 3; ++j) {
            if (m[j] == 0) continue;
            int l[3] = {m[0], m[1], m[2]};
            --l[j];
            s = cadd(s, cscale(0.5 * I[3 * i + j] * m[j], mom[pidx(l[0], l[1], l[2])]));
        }
        mom[k] = s;
    }
    double sp[3] = {mu[0] - p->X[0], mu[1] - p->X[1], mu[2] - p->X[2]};
    double sq[3] = {mu[0] - q->X[0], mu[1] - q->X[1], mu[2] - q->X[2]};
    poly Pp, Pq, Pc, prod;
    poly_prefactor(&Pp, p, sp);
    poly_prefactor(&Pq, q, sq);
    cx ov, sv[3];
    spin_pair(p, q, &ov, sv);
    poly_zero(&Pc);
    for (int k = 0; k < PN; ++k) Pc.v[k] = cconj(Pp.v[k]);
    poly_mul(&prod, &Pc, &Pq, e);
    cx L = cmk(0.0, 0.0);
    for (int k = 0; k < PN; ++k) L = cadd(L, cmul(prod.v[k], mom[k]));
    cx total = cmul(ov, L);
    if (kappa != 0.0) {
        poly Up[3], Uq[3];
        poly_pi(Up, p, &Pp, mu, vp, e);
        poly_pi(Uq, q, &Pq, mu, vp, e);
        cx S = cmk(0.0, 0.0);
        for (int i = 0; i < 3; ++i) {
            poly Uc;
            poly_zero(&Uc);
            for (int k = 0; k < PN; ++k) Uc.v[k] = cconj(Up[i].v[k]);
            for (int j = 0; j < 3; ++j) {
                /* sigma_i sigma_j = delta_ij + i eps_ijk sigma_k */
                cx coef = cmk(0.0, 0.0);
                if (i == j) coef = ov;
                else {
                    int k = 3 - i - j;
                    double sign = ((j - i + 3) % 3 == 1) ? 1.0 : -1.0;
                    coef = cmul(cmk(0.0, sign), sv[k]);
                }
                poly_mul(&prod, &Uc, &Uq[j], e);
                cx m = cmk(0.0, 0.0);
                for (int k = 0; k < PN; ++k) m = cadd(m, cmul(prod.v[k], mom[k]));
                S = cadd(S, cmul(coef, m));
            }
        }
        total = cadd(total, cscale(kappa, S));
    }
    *out = cmul(value, total).re;
    return TOYLC_OK;
}

/*
 * The pair integrated about a point near its centres: O, their midpoint rounded to multiples of 8 bohr. The constant of
 * the Gaussian product is otherwise a difference of terms growing as the square of the distance from the origin (3 of
 * 16 digits lost at 30 bohr). The primitives' exponents are about their own centres, so only the centres and the vector
 * potential move. Pairs near the origin have O = 0 and the same arithmetic as without this.
 */
static int gauss_pair(const toylc_state *st, const toylc_prim *p, const toylc_prim *q, double *out, int e[PN][3])
{
    double O[3];
    for (int i = 0; i < 3; ++i) O[i] = 8.0 * nearbyint(0.0625 * (p->X[i] + q->X[i]));
    if (O[0] == 0.0 && O[1] == 0.0 && O[2] == 0.0) return gauss_integral(st->kappa, &st->vp, p, q, out, e);
    toylc_prim a = *p, b = *q;
    toylc_vecpot vp = st->vp;
    for (int i = 0; i < 3; ++i) {
        a.X[i] -= O[i];
        b.X[i] -= O[i];
        vp.a0[i] += vp.A[3 * i] * O[0] + vp.A[3 * i + 1] * O[1] + vp.A[3 * i + 2] * O[2];
    }
    return gauss_integral(st->kappa, &vp, &a, &b, out, e);
}

static int slater_pair(const toylc_state *st, const toylc_prim *p, const toylc_prim *q, double *out)
{
    const toylc_prim *f[2] = {p, q};
    for (int n = 0; n < 2; ++n) {
        const toylc_prim *g = f[n];
        if (g->deg != 0 || g->a != 0.0) return TOYLC_ENORM;
        for (int k = 0; k < 6; ++k)
            if (g->M[k] != 0.0) return TOYLC_ENORM;
        for (int k = 0; k < 3; ++k)
            if (g->vr[k] != 0.0 || g->vi[k] != 0.0) return TOYLC_ENORM;
    }
    for (int k = 0; k < 3; ++k)
        if (st->vp.a0[k] != 0.0) return TOYLC_ENORM;
    for (int k = 0; k < 9; ++k)
        if (st->vp.A[k] != 0.0) return TOYLC_ENORM;
    double dx = p->X[0] - q->X[0], dy = p->X[1] - q->X[1], dz = p->X[2] - q->X[2];
    double R = sqrt(dx * dx + dy * dy + dz * dz), S, T; /* int AB and int grad A . grad B */
    double z1 = p->zeta, z2 = q->zeta;
    if (R == 0.0) {
        S = 8.0 * TL_PI / pow(z1 + z2, 3);
        T = z1 * z2 * S;
    } else {
        if (z1 != z2) return TOYLC_ENORM;
        double w = z1 * R, pre = TL_PI / (z1 * z1 * z1) * exp(-w);
        S = pre * (1.0 + w + w * w / 3.0);
        T = z1 * z1 * pre * (1.0 + w - w * w / 3.0);
    }
    cx ov, sv[3];
    spin_pair(p, q, &ov, sv); /* the spin cross term integrates to zero for two radial functions */
    cx cp = cmul(cconj(cmk(p->Pr[0], p->Pi[0])), cmk(q->Pr[0], q->Pi[0]));
    cx ph = cexpz(cmk(p->g0r + q->g0r, -p->g0i + q->g0i));
    *out = cmul(cmul(cp, ph), ov).re * (S + st->kappa * T);
    return TOYLC_OK;
}

int32_t toylc_norm_closed(const toylc_state *s, double *N0, double *dN)
{
    /* a designated perturbation carries its change apart: its normalisation is taken by quadrature */
    int changed = s->kappa_delta != 0.0;
    for (int k = 0; k < 3; ++k) changed |= s->vpd.a0[k] != 0.0;
    for (int k = 0; k < 9; ++k) changed |= s->vpd.A[k] != 0.0;
    for (int32_t i = 0; i < s->n_prim; ++i) changed |= s->prim[i].has_delta;
    if (changed || s->n_src > 0 || s->n_srcd > 0) return TOYLC_ENORM;
    int e[PN][3];
    mono_table(e);
    double base = 0.0, pert = 0.0;
    for (int32_t i = 0; i < s->n_prim; ++i) {
        for (int32_t j = 0; j < s->n_prim; ++j) {
            const toylc_prim *p = &s->prim[i], *q = &s->prim[j];
            double v;
            int st;
            if (p->kind == TOYLC_GAUSS && q->kind == TOYLC_GAUSS) st = gauss_pair(s, p, q, &v, e);
            else if (p->kind == TOYLC_SLATER && q->kind == TOYLC_SLATER) st = slater_pair(s, p, q, &v);
            else st = TOYLC_ENORM;
            if (st != TOYLC_OK) return st;
            if (p->pert || q->pert) pert += v;
            else base += v;
        }
    }
    *N0 = base;
    *dN = pert;
    return TOYLC_OK;
}
