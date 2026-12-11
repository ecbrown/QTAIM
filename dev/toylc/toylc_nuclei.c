/*
 * toylc_nuclei.c -- quantum nuclei: the joint density of the electron and the internuclear vector is a sum of
 * Gaussians in u = (x, xi) times quadratics, so each marginal along a linear map y = L u + l0 is closed form.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <string.h>

#include "toylc_internal.h"

#define QN_PI 3.14159265358979323846

static const int sym6[3][3] = {{0, 3, 4}, {3, 1, 5}, {4, 5, 2}};

static double inv_fourth_root_4(double k, double mu)
{
    if (isinf(k) || isinf(mu)) return 0.0;
    if (!(k > 0.0) || !(mu > 0.0)) return NAN;
    double p = 4.0 * k * mu;
    if (p > 1e-290 && isfinite(p)) return pow(p, -0.25);
    return 1.0 / (1.41421356237309504880 * sqrt(sqrt(k)) * sqrt(sqrt(mu)));
}

void toylc_nuclear_widths(const toylc_nuclear *nuc, double *s_par, double *s_perp)
{
    double a = nuc->mass[0], b = nuc->mass[1], mu;
    if (!(a > 0.0) || !(b > 0.0)) {
        mu = NAN;
    } else if (isinf(a)) {
        mu = b;
    } else if (isinf(b)) {
        mu = a;
    } else {
        double ab = a * b, s = a + b;
        if (ab > 1e-290 && isfinite(ab) && isfinite(s)) {
            mu = ab / s;
        } else {
            double hi = fmax(a, b), lo = fmin(a, b);
            mu = lo / (1.0 + lo / hi);
        }
    }
    *s_par = inv_fourth_root_4(nuc->k_par, mu);
    *s_perp = inv_fourth_root_4(nuc->k_perp, mu);
}

int32_t toylc_conditional(const toylc_params *p, const double R[3], toylc_state *s)
{
    toylc_params q = *p;
    for (int k = 0; k < 3; ++k) {
        double mid = 0.5 * (p->X[0][k] + p->X[1][k]);
        q.X[0][k] = mid - 0.5 * R[k];
        q.X[1][k] = mid + 0.5 * R[k];
    }
    return toylc_build(&q, s);
}

/* one primitive as a Gaussian in u: exp(-u^T Q u + b^T u + c), grad_x of its logarithm G u + w, spinor C */
typedef struct {
    double Q[36], b[6], c;
    double G[18], w[3];
    double Cr[2], Ci[2];
} qprim;

static void make_qprim(const toylc_params *p, const toylc_prim *f, const double R0[3], const double T[9], qprim *o)
{
    double sg = f->center ? 1.0 : -1.0, M[9], A[18], d0[3], h[3], MA[18], Md[3] = {0, 0, 0};
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) M[3 * i + j] = f->M[sym6[i][j]];
    /* x - sg R / 2 = A u - d0 with R = R0 + T xi */
    for (int i = 0; i < 3; ++i) {
        d0[i] = 0.5 * sg * R0[i];
        for (int j = 0; j < 6; ++j) A[6 * i + j] = j < 3 ? (i == j) : -0.5 * sg * T[3 * i + j - 3];
        /* the transfer of weight between the nuclei moves with R: its exponent is h . R */
        h[i] = -0.5 * sg * p->e_transfer * p->E[i];
    }
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) Md[i] += M[3 * i + j] * d0[j];
        for (int j = 0; j < 6; ++j) {
            MA[6 * i + j] = 0.0;
            for (int k = 0; k < 3; ++k) MA[6 * i + j] += M[3 * i + k] * A[6 * k + j];
            o->G[6 * i + j] = -2.0 * MA[6 * i + j];
        }
        o->w[i] = 2.0 * Md[i] + f->vr[i];
    }
    /* g0r holds h . R0, the transfer at the preset's R; its variation h . T xi goes into b below */
    o->c = f->g0r;
    for (int i = 0; i < 3; ++i) o->c -= d0[i] * Md[i] + f->vr[i] * d0[i];
    for (int j = 0; j < 6; ++j) {
        o->b[j] = 0.0;
        for (int i = 0; i < 3; ++i) o->b[j] += A[6 * i + j] * (2.0 * Md[i] + f->vr[i]);
        for (int k = 0; k < 6; ++k) {
            o->Q[6 * j + k] = 0.0;
            for (int i = 0; i < 3; ++i) o->Q[6 * j + k] += A[6 * i + j] * MA[6 * i + k];
        }
    }
    for (int j = 0; j < 3; ++j)
        for (int i = 0; i < 3; ++i) o->b[3 + j] += T[3 * i + j] * h[i];
    for (int a = 0; a < 2; ++a) {
        o->Cr[a] = f->Cr[a] * f->Pr[0] - f->Ci[a] * f->Pi[0];
        o->Ci[a] = f->Cr[a] * f->Pi[0] + f->Ci[a] * f->Pr[0];
    }
}

/* Cholesky factor of a symmetric positive definite n x n matrix, n <= 6; -1 if it is not */
static int cholesky(int n, const double *A, double *L)
{
    for (int i = 0; i < n; ++i)
        for (int j = 0; j <= i; ++j) {
            double s = A[n * i + j];
            for (int k = 0; k < j; ++k) s -= L[n * i + k] * L[n * j + k];
            if (i == j) {
                if (!(s > 1e-14 * fabs(A[n * i + i]))) return -1;
                L[n * i + i] = sqrt(s);
            } else {
                L[n * i + j] = s / L[n * j + j];
            }
        }
    return 0;
}
/* x with (L L^T) x = b */
static void chol_solve(int n, const double *L, const double *b, double *x)
{
    for (int i = 0; i < n; ++i) {
        double s = b[i];
        for (int k = 0; k < i; ++k) s -= L[n * i + k] * x[k];
        x[i] = s / L[n * i + i];
    }
    for (int i = n - 1; i >= 0; --i) {
        double s = x[i];
        for (int k = i + 1; k < n; ++k) s -= L[n * k + i] * x[k];
        x[i] = s / L[n * i + i];
    }
}

/* the pair (i, j) of the joint density: its Gaussian in u and its polynomial constants */
typedef struct {
    double mu[6], C[36], logW;
    double n[2], s[3][2];
} qjoint;

static int make_joint(const qprim *a, const qprim *b, qjoint *o)
{
    double Q[36], L[36], bv[6], logdet = 0.0, x[6];
    for (int j = 0; j < 6; ++j) {
        bv[j] = a->b[j] + b->b[j];
        for (int k = 0; k < 6; ++k) Q[6 * j + k] = a->Q[6 * j + k] + b->Q[6 * j + k] + (j == k && j >= 3 ? 0.5 : 0.0);
    }
    if (cholesky(6, Q, L)) return -1;
    chol_solve(6, L, bv, x);
    for (int j = 0; j < 6; ++j) {
        o->mu[j] = 0.5 * x[j];
        logdet += 2.0 * log(L[7 * j]);
    }
    for (int k = 0; k < 6; ++k) {
        double e[6] = {0, 0, 0, 0, 0, 0}, col[6];
        e[k] = 0.5;
        chol_solve(6, L, e, col);
        for (int j = 0; j < 6; ++j) o->C[6 * j + k] = col[j];
    }
    double bm = 0.0;
    for (int j = 0; j < 6; ++j) bm += bv[j] * o->mu[j];
    /* int G(xi) f_a f_b dx dxi with G the standard normal density */
    o->logW = 3.0 * log(QN_PI) - 1.5 * log(2.0 * QN_PI) - 0.5 * logdet + 0.5 * bm + a->c + b->c;
    /* C_a^+ C_b and C_a^+ sigma C_b */
    double pr[2][2], pi[2][2];
    for (int u = 0; u < 2; ++u)
        for (int v = 0; v < 2; ++v) {
            pr[u][v] = a->Cr[u] * b->Cr[v] + a->Ci[u] * b->Ci[v];
            pi[u][v] = a->Cr[u] * b->Ci[v] - a->Ci[u] * b->Cr[v];
        }
    o->n[0] = pr[0][0] + pr[1][1];
    o->n[1] = pi[0][0] + pi[1][1];
    o->s[0][0] = pr[0][1] + pr[1][0];
    o->s[0][1] = pi[0][1] + pi[1][0];
    o->s[1][0] = pi[0][1] - pi[1][0]; /* -i p01 + i p10 */
    o->s[1][1] = pr[1][0] - pr[0][1];
    o->s[2][0] = pr[0][0] - pr[1][1];
    o->s[2][1] = pi[0][0] - pi[1][1];
    return 0;
}

/* T_ab = (G_a C G_b^T) */
static void between(const double Ga[18], const double C[36], const double Gb[18], double T[9])
{
    double GC[18];
    for (int i = 0; i < 3; ++i)
        for (int k = 0; k < 6; ++k) {
            GC[6 * i + k] = 0.0;
            for (int m = 0; m < 6; ++m) GC[6 * i + k] += Ga[6 * i + m] * C[6 * m + k];
        }
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) {
            T[3 * i + j] = 0.0;
            for (int k = 0; k < 6; ++k) T[3 * i + j] += GC[6 * i + k] * Gb[6 * j + k];
        }
}

/* E[poly] over u for the pair: Re[n (1 + kappa g_a . g_b) + i kappa s . (g_a x g_b)] */
static double mean_poly(const qprim *a, const qprim *b, const qjoint *q, double kappa)
{
    double ga[3], gb[3], T[9];
    for (int i = 0; i < 3; ++i) {
        ga[i] = a->w[i];
        gb[i] = b->w[i];
        for (int k = 0; k < 6; ++k) {
            ga[i] += a->G[6 * i + k] * q->mu[k];
            gb[i] += b->G[6 * i + k] * q->mu[k];
        }
    }
    between(a->G, q->C, b->G, T);
    double v = q->n[0] * (1.0 + kappa * (ga[0] * gb[0] + ga[1] * gb[1] + ga[2] * gb[2] + T[0] + T[4] + T[8]));
    for (int i = 0; i < 3; ++i) {
        int j = (i + 1) % 3, k = (i + 2) % 3;
        v -= kappa * q->s[i][1] * (ga[j] * gb[k] - ga[k] * gb[j] + T[3 * j + k] - T[3 * k + j]);
    }
    return v;
}

/* the marginal of the pair along y = L u + l0; -1 if y is not spread in three dimensions (a point or a sheet) */
static int marginal(const qprim *a, const qprim *b, const qjoint *q, const double L[18], const double l0[3],
                    double weight, toylc_qpair *o)
{
    double LC[18], S[9], F[9], P[9], K[18], Sc[36];
    for (int i = 0; i < 3; ++i) {
        o->m[i] = l0[i];
        for (int k = 0; k < 6; ++k) {
            o->m[i] += L[6 * i + k] * q->mu[k];
            LC[6 * i + k] = 0.0;
            for (int m = 0; m < 6; ++m) LC[6 * i + k] += L[6 * i + m] * q->C[6 * m + k];
        }
    }
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) {
            S[3 * i + j] = 0.0;
            for (int k = 0; k < 6; ++k) S[3 * i + j] += LC[6 * i + k] * L[6 * j + k];
        }
    if (cholesky(3, S, F)) return -1;
    for (int k = 0; k < 3; ++k) {
        double e[3] = {0, 0, 0}, col[3];
        e[k] = 1.0;
        chol_solve(3, F, e, col);
        for (int i = 0; i < 3; ++i) P[3 * i + k] = col[i];
    }
    /* K = C L^T S^-1 and the covariance of u given y, C - K L C */
    for (int m = 0; m < 6; ++m)
        for (int i = 0; i < 3; ++i) {
            K[3 * m + i] = 0.0;
            for (int j = 0; j < 3; ++j) K[3 * m + i] += LC[6 * j + m] * P[3 * j + i];
        }
    for (int m = 0; m < 6; ++m)
        for (int k = 0; k < 6; ++k) {
            Sc[6 * m + k] = q->C[6 * m + k];
            for (int i = 0; i < 3; ++i) Sc[6 * m + k] -= K[3 * m + i] * LC[6 * i + k];
        }
    for (int i = 0; i < 3; ++i) {
        o->ai[i] = a->w[i];
        o->aj[i] = b->w[i];
        for (int k = 0; k < 6; ++k) {
            o->ai[i] += a->G[6 * i + k] * q->mu[k];
            o->aj[i] += b->G[6 * i + k] * q->mu[k];
        }
        for (int j = 0; j < 3; ++j) {
            o->Ai[3 * i + j] = o->Aj[3 * i + j] = 0.0;
            for (int k = 0; k < 6; ++k) {
                o->Ai[3 * i + j] += a->G[6 * i + k] * K[3 * k + j];
                o->Aj[3 * i + j] += b->G[6 * i + k] * K[3 * k + j];
            }
        }
    }
    double T[9];
    between(a->G, Sc, b->G, T);
    o->tr = T[0] + T[4] + T[8];
    for (int i = 0; i < 3; ++i) {
        int j = (i + 1) % 3, k = (i + 2) % 3;
        o->eps[i] = T[3 * j + k] - T[3 * k + j];
    }
    for (int i = 0; i < 3; ++i)
        for (int j = i; j < 3; ++j) o->P[sym6[i][j]] = 0.5 * (P[3 * i + j] + P[3 * j + i]);
    double logdetS = 2.0 * (log(F[0]) + log(F[4]) + log(F[8]));
    o->scale = weight * exp(q->logW - 1.5 * log(2.0 * QN_PI) - 0.5 * logdetS);
    o->n[0] = q->n[0];
    o->n[1] = q->n[1];
    memcpy(o->s, q->s, sizeof o->s);
    return 0;
}

int32_t toylc_qfield_build(const toylc_params *p, const toylc_nuclear *nuc, int32_t field, toylc_qfield *f)
{
    memset(f, 0, sizeof *f);
    if (field < TOYLC_FIELD_ELECTRON_MID || field > TOYLC_FIELD_GAMMA_CM) return TOYLC_EINVAL;
    double Ma = nuc->mass[0], Mb = nuc->mass[1];
    if (!(Ma > 0.0) || !(Mb > 0.0) || !(nuc->k_par > 0.0) || !(nuc->k_perp > 0.0)) return TOYLC_EINVAL;
    if (p->n_drive != 0 || p->b[0] != 0.0 || p->b[1] != 0.0 || p->b[2] != 0.0) return TOYLC_EINVAL;
    for (int n = 0; n < 2; ++n)
        for (int k = 0; k < p->n_rad[n] && k < TOYLC_MAX_RADIAL; ++k)
            if (p->rad[n][k].kind != TOYLC_GAUSS) return TOYLC_EINVAL;
    toylc_state s;
    int32_t st = toylc_build(p, &s);
    if (st != TOYLC_OK) return st;
    if (s.n_prim > TOYLC_MAX_QPRIM || s.n_src > 0) return TOYLC_EINVAL;
    for (int32_t i = 0; i < s.n_prim; ++i)
        if (s.prim[i].g0i != 0.0 || s.prim[i].vi[0] != 0.0 || s.prim[i].vi[1] != 0.0 || s.prim[i].vi[2] != 0.0)
            return TOYLC_EINVAL; /* phases that move with R: not represented */
    for (int k = 0; k < 9; ++k)
        if (s.vp.A[k] != 0.0) return TOYLC_EINVAL;
    double R0[3], len2 = 0.0;
    for (int k = 0; k < 3; ++k) {
        R0[k] = p->X[1][k] - p->X[0][k];
        len2 += R0[k] * R0[k];
    }
    double len = (len2 > 1e-290 && isfinite(len2)) ? sqrt(len2) : hypot(hypot(R0[0], R0[1]), R0[2]);
    if (!(len > 0.0) || !isfinite(len)) return TOYLC_EINVAL;
    double sa, se, T[9];
    toylc_nuclear_widths(nuc, &sa, &se);
    if (!isfinite(sa) || !isfinite(se)) return TOYLC_EINVAL;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) {
            double uij = (len2 > 1e-290 && isfinite(len2)) ? R0[i] * R0[j] / (len * len) : (R0[i] / len) * (R0[j] / len);
            T[3 * i + j] = (i == j ? se : 0.0) + (sa - se) * uij;
        }
    /* the nuclei about their own centre of mass at -g2 R and g1 R; all three particles about the total one */
    int ia = isinf(Ma), ib = isinf(Mb);
    double g1, g2, kcm, me;
    if (ia && ib) {
        g1 = g2 = 0.5;
        kcm = 1.0;
        me = 0.0;
    } else if (ia || ib) {
        g1 = ia ? 1.0 : 0.0;
        g2 = ia ? 0.0 : 1.0;
        kcm = 1.0;
        me = 0.0;
    } else if (isfinite(Ma + Mb + 1.0)) {
        g1 = Ma / (Ma + Mb);
        g2 = Mb / (Ma + Mb);
        kcm = (Ma + Mb) / (Ma + Mb + 1.0);
        me = 1.0 / (Ma + Mb + 1.0);
    } else {
        double ha = 0.25 * Ma, hb = 0.25 * Mb, hs = ha + hb;
        g1 = ha / hs;
        g2 = hb / hs;
        me = 0.25 / (hs + 0.25);
        kcm = 1.0 - me;
    }
    f->field = field;
    f->kappa = s.kappa;
    qprim pr[TOYLC_MAX_QPRIM];
    for (int32_t i = 0; i < s.n_prim; ++i) {
        if (s.prim[i].deg != 0) return TOYLC_EINVAL;
        make_qprim(p, &s.prim[i], R0, T, &pr[i]);
    }
    /* the parts of the field: which particle, and its weight */
    int part[3], n_part = 0;
    if (field == TOYLC_FIELD_GAMMA_CM) {
        part[n_part] = TOYLC_FIELD_ELECTRON_CM;
        f->weight[n_part++] = 1.0;
        if (!ia) {
            part[n_part] = TOYLC_FIELD_NUCLEUS_A_CM;
            f->weight[n_part++] = 1.0 / Ma;
        }
        if (!ib) {
            part[n_part] = TOYLC_FIELD_NUCLEUS_B_CM;
            f->weight[n_part++] = 1.0 / Mb;
        }
    } else {
        part[n_part] = field;
        f->weight[n_part++] = 1.0;
    }
    f->n_part = n_part;
    double Z = 0.0;
    int32_t np = 0;
    for (int32_t i = 0; i < s.n_prim; ++i)
        for (int32_t j = i; j < s.n_prim; ++j, ++np) {
            qjoint q;
            if (make_joint(&pr[i], &pr[j], &q)) return TOYLC_EINVAL;
            double twice = i == j ? 1.0 : 2.0;
            Z += twice * exp(q.logW) * mean_poly(&pr[i], &pr[j], &q, s.kappa);
            for (int m = 0; m < n_part; ++m) {
                double L[18] = {0}, l0[3] = {0, 0, 0}, cx = 0.0, cr = 0.0;
                /* y = cx x + cr R */
                if (part[m] == TOYLC_FIELD_ELECTRON_MID) cx = 1.0;
                else if (part[m] == TOYLC_FIELD_ELECTRON_CM) {
                    cx = kcm;
                    cr = kcm * 0.5 * (g1 - g2);
                } else {
                    cx = -me;
                    cr = (part[m] == TOYLC_FIELD_NUCLEUS_A_CM ? -g2 : g1) - me * 0.5 * (g1 - g2);
                }
                for (int a = 0; a < 3; ++a) {
                    L[6 * a + a] = cx;
                    for (int b = 0; b < 3; ++b) L[6 * a + 3 + b] = cr * T[3 * a + b];
                    l0[a] = cr * R0[a];
                }
                if (marginal(&pr[i], &pr[j], &q, L, l0, twice, &f->pair[m][np])) return TOYLC_EINVAL;
            }
        }
    f->n_pair = np;
    if (!(Z > 0.0) || !isfinite(Z)) return TOYLC_EINVAL;
    f->Z = Z;
    for (int m = 0; m < n_part; ++m)
        for (int32_t k = 0; k < np; ++k) {
            f->pair[m][k].scale /= Z;
            if (!isfinite(f->pair[m][k].scale)) return TOYLC_EINVAL;
        }
    return TOYLC_OK;
}

int32_t toylc_qfield_eval(const toylc_qfield *f, const double y[3], int32_t order, double out[TOYLC_NDERIV])
{
    static const double fact[8] = {1, 1, 2, 6, 24, 120, 720, 5040};
    if (order < 0 || order > TOYLC_MAX_ORDER || !isfinite(y[0]) || !isfinite(y[1]) || !isfinite(y[2]))
        return TOYLC_EINVAL;
    int n = order;
    tj total;
    tj_zero(&total, n);
    for (int m = 0; m < f->n_part; ++m)
        for (int32_t k = 0; k < f->n_pair; ++k) {
            const toylc_qpair *q = &f->pair[m][k];
            double d[3] = {y[0] - q->m[0], y[1] - q->m[1], y[2] - q->m[2]}, Pd[3];
            for (int i = 0; i < 3; ++i) Pd[i] = q->P[sym6[i][0]] * d[0] + q->P[sym6[i][1]] * d[1] + q->P[sym6[i][2]] * d[2];
            tj e, g;
            tj_zero(&e, n);
            e.c[0] = -0.5 * (d[0] * Pd[0] + d[1] * Pd[1] + d[2] * Pd[2]);
            if (n >= 1)
                for (int i = 0; i < 3; ++i) e.c[1 + i] = -Pd[i];
            if (n >= 2) {
                static const int at[6] = {4, 7, 9, 5, 6, 8};
                for (int i = 0; i < 6; ++i) e.c[at[i]] = i < 3 ? -0.5 * q->P[i] : -q->P[i];
            }
            tj_expj(&g, &e, n);
            tj ai[3], aj[3], poly, dot, cross;
            for (int i = 0; i < 3; ++i) {
                tj_const(&ai[i], q->ai[i] + q->Ai[3 * i] * d[0] + q->Ai[3 * i + 1] * d[1] + q->Ai[3 * i + 2] * d[2], n);
                tj_const(&aj[i], q->aj[i] + q->Aj[3 * i] * d[0] + q->Aj[3 * i + 1] * d[1] + q->Aj[3 * i + 2] * d[2], n);
                if (n >= 1)
                    for (int j = 0; j < 3; ++j) {
                        ai[i].c[1 + j] = q->Ai[3 * i + j];
                        aj[i].c[1 + j] = q->Aj[3 * i + j];
                    }
            }
            tj_const(&dot, q->tr, n);
            for (int i = 0; i < 3; ++i) tj_mla(&dot, 1.0, &ai[i], &aj[i], n);
            tj_zero(&poly, n);
            tj_axpy(&poly, q->n[0] * f->kappa, &dot, n);
            poly.c[0] += q->n[0];
            for (int i = 0; i < 3; ++i) {
                int j = (i + 1) % 3, l = (i + 2) % 3;
                tj_const(&cross, q->eps[i], n);
                tj_mla(&cross, 1.0, &ai[j], &aj[l], n);
                tj_mla(&cross, -1.0, &ai[l], &aj[j], n);
                tj_axpy(&poly, -f->kappa * q->s[i][1], &cross, n);
            }
            tj_mla(&total, f->weight[m] * q->scale, &g, &poly, n);
        }
    for (int k = 0; k < tj_ncoef[n]; ++k) {
        out[k] = fact[tj_exp[k][0]] * fact[tj_exp[k][1]] * fact[tj_exp[k][2]] * total.c[k];
        if (!isfinite(out[k])) return TOYLC_EINVAL;
    }
    return TOYLC_OK;
}
