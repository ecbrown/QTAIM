/*
 * qtaim_multipole_approx_density.c - The multipole approximate density, and the critical-point search it seeds
 *
 * The multipole approximate density rho~ of a density rho is a sum over the centers A of the density's Becke-partitioned atomic pieces,
 * each expanded about its center in real solid harmonics up to lmax:
 *
 *     rho~(x) = sum_A sum_{l <= lmax} sum_m  g_{A,lm}(t) S_lm(x - R_A),     t = |x - R_A|^2,
 *
 * with S_lm = r^l Y_lm the orthonormal real solid harmonics. The radial functions are cubic splines in t on nodes
 * r_i = r_min q^i (and t = 0): g_{A,00} as exp of a spline of its logarithm, g_{A,lm} as a spline of the ratio
 * g_{A,lm} / g_{A,00}, with an exponential tail beyond the last node (the multipole approximate density is continuous there; its gradient and
 * Hessian are not in general, for the ratios stay at their last values). Everything is built from values of rho
 * (order 0) on atom-centered grids (a product Gauss-Legendre by trapezoid rule on each sphere), and evaluated, with its
 * first and second derivatives, in closed form. The multipole approximate density is cheap, and wrong by an amount that the search
 * estimates by sampling; no reported result ever comes from it. The search uses it only to propose starting points
 * (Newton on the exact density decides every point) and to say where the exact search can be skipped.
 *
 * SPDX-License-Identifier: MIT
 */

#include "QTAIM.h"
#include "qtaim_internal.h"

#define QTAIM_MAD_LMAX_MAX    8
#define QTAIM_MAD_EXPS        9     /* exponents 0..8 of a monomial */
#define QTAIM_MAD_NPOLY       (QTAIM_MAD_EXPS * QTAIM_MAD_EXPS * QTAIM_MAD_EXPS)
#define QTAIM_MAD_NMON_MAX    165   /* monomials of degree <= 8 */
#define QTAIM_MAD_BATCH       8     /* radial nodes sampled together */
#define QTAIM_MAD_MIN_RNODES  6     /* radial nodes kept at least (the node at t = 0 comes besides) */
#define QTAIM_MAD_MAX_RNODES  4000
#define QTAIM_MAD_F_MIN       1e-290 /* the profile is not followed below this spherical average */
#define QTAIM_MAD_STOP_BELOW  1e-12 /* ... nor below this multiple of the density floor */
#define QTAIM_MAD_RMIN_SOURCE 1e-3  /* innermost radius, bohr, when the exponents of the basis are not known */
#define QTAIM_MAD_RMIN_PER_SQRT_ALPHA 0.02 /* innermost radius = this / sqrt(2 alpha_max) of the center's primitives */
#define QTAIM_MAD_KAPPA_MIN   1e-3
#define QTAIM_MAD_RC_PER_L    0.01  /* below this radius per l, g_lm is not f_lm / r^l but its value at the first node past it */
#define QTAIM_MAD_RHO_FLOOR   1e-10
#define QTAIM_MAD_BOX_MARGIN  12.0

struct qtaim_multipole_approx_density {
    int32_t    n_atoms, lmax, nlm, nmon, nterm;
    double    *xyz;       /* [3 n_atoms] */
    int32_t   *n_node;    /* [n_atoms] nodes in t, t[0] = 0 */
    qtaim_int *t_off;     /* [n_atoms + 1] offsets into t */
    double    *t;         /* node abscissae t = r^2 */
    double    *coef;      /* [4 nlm t_off[n_atoms]]: atom A, channel lm, node i, then 4 spline coefficients */
    double    *kappa;     /* [n_atoms] decay rate in t beyond the last node */
    int32_t   *mon;       /* [3 nmon] exponents of the monomials */
    int32_t   *ptr;       /* [10 nlm + 1] CSR rows: S, Sx, Sy, Sz, Sxx, Sxy, Sxz, Syy, Syz, Szz of each lm */
    int32_t   *mi;        /* [nterm] */
    double    *cf;        /* [nterm] */
    int32_t    n_angular; /* points of the angular rule of the build */
};

/* ------------------------------------------------------------------------------------------------------------ *
 * Real solid harmonics as polynomials in x, y, z, with their first and second derivatives, as sparse rows         *
 * ------------------------------------------------------------------------------------------------------------ */

static inline int qtaim_mad_pidx(int a, int b, int c) { return (a * QTAIM_MAD_EXPS + b) * QTAIM_MAD_EXPS + c; }

static void qtaim_mad_poly_clear(double *p) { memset(p, 0, (size_t)QTAIM_MAD_NPOLY * sizeof(double)); }

/* out += s * in * x_axis */
static void qtaim_mad_poly_add_shift(double *out, double s, const double *in, int axis)
{
    for (int a = 0; a < QTAIM_MAD_EXPS; ++a) {
        for (int b = 0; b < QTAIM_MAD_EXPS; ++b) {
            for (int c = 0; c < QTAIM_MAD_EXPS; ++c) {
                double v = in[qtaim_mad_pidx(a, b, c)];
                if (v == 0.0) continue;
                int e[3] = {a, b, c};
                if (++e[axis] >= QTAIM_MAD_EXPS) continue; /* degree <= 8 is all that is asked for */
                out[qtaim_mad_pidx(e[0], e[1], e[2])] += s * v;
            }
        }
    }
}

/* out += s * in * (x^2 + y^2 + z^2) */
static void qtaim_mad_poly_add_r2(double *out, double s, const double *in)
{
    for (int a = 0; a < QTAIM_MAD_EXPS; ++a) {
        for (int b = 0; b < QTAIM_MAD_EXPS; ++b) {
            for (int c = 0; c < QTAIM_MAD_EXPS; ++c) {
                double v = in[qtaim_mad_pidx(a, b, c)];
                if (v == 0.0) continue;
                if (a + 2 < QTAIM_MAD_EXPS) out[qtaim_mad_pidx(a + 2, b, c)] += s * v;
                if (b + 2 < QTAIM_MAD_EXPS) out[qtaim_mad_pidx(a, b + 2, c)] += s * v;
                if (c + 2 < QTAIM_MAD_EXPS) out[qtaim_mad_pidx(a, b, c + 2)] += s * v;
            }
        }
    }
}

/* out = p * q (both of low degree) */
static void qtaim_mad_poly_mul(double *out, const double *p, const double *q)
{
    qtaim_mad_poly_clear(out);
    for (int a = 0; a < QTAIM_MAD_EXPS; ++a) {
        for (int b = 0; b < QTAIM_MAD_EXPS; ++b) {
            for (int c = 0; c < QTAIM_MAD_EXPS; ++c) {
                double v = p[qtaim_mad_pidx(a, b, c)];
                if (v == 0.0) continue;
                for (int d = 0; d + a < QTAIM_MAD_EXPS; ++d) {
                    for (int e = 0; e + b < QTAIM_MAD_EXPS; ++e) {
                        for (int f = 0; f + c < QTAIM_MAD_EXPS; ++f) {
                            double w = q[qtaim_mad_pidx(d, e, f)];
                            if (w != 0.0) out[qtaim_mad_pidx(a + d, b + e, c + f)] += v * w;
                        }
                    }
                }
            }
        }
    }
}

static void qtaim_mad_poly_deriv(double *out, const double *in, int axis)
{
    qtaim_mad_poly_clear(out);
    for (int a = 0; a < QTAIM_MAD_EXPS; ++a) {
        for (int b = 0; b < QTAIM_MAD_EXPS; ++b) {
            for (int c = 0; c < QTAIM_MAD_EXPS; ++c) {
                double v = in[qtaim_mad_pidx(a, b, c)];
                int e[3] = {a, b, c};
                if (v == 0.0 || e[axis] == 0) continue;
                double k = (double)e[axis];
                --e[axis];
                out[qtaim_mad_pidx(e[0], e[1], e[2])] += k * v;
            }
        }
    }
}

typedef struct qtaim_mad_rows {
    int32_t *mi;
    double  *cf;
    int32_t  n, cap;
    int      oom;
} qtaim_mad_rows;

static void qtaim_mad_rows_add(qtaim_mad_rows *r, int32_t m, double v)
{
    if (r->oom) return;
    if (r->n == r->cap) {
        int32_t cap = r->cap ? 2 * r->cap : 4096;
        int32_t *mi = (int32_t *)realloc(r->mi, (size_t)cap * sizeof(int32_t));
        if (!mi) { r->oom = 1; return; }
        r->mi = mi;
        double *cf = (double *)realloc(r->cf, (size_t)cap * sizeof(double));
        if (!cf) { r->oom = 1; return; }
        r->cf = cf;
        r->cap = cap;
    }
    r->mi[r->n] = m;
    r->cf[r->n] = v;
    ++r->n;
}

/* Tables of S_lm, l <= lmax: monomials, and CSR rows of the ten polynomials of each lm. S_lm has no Condon-Shortley
 * phase: S_{l,m} = N_lm Q_l^|m|(z, r^2) Re (x + i y)^|m| for m >= 0 and the Im part for m < 0, with
 * N_lm = sqrt((2l+1)/(4 pi) (l-|m|)!/(l+|m|)!) (times sqrt 2 for m /= 0) and Q_l^m = r^l P_l^m(cos t) / sin^m t. */
static int32_t qtaim_mad_tables(qtaim_multipole_approx_density *c, int32_t lmax)
{
    static const int pairs[6][2] = {{0, 0}, {0, 1}, {0, 2}, {1, 1}, {1, 2}, {2, 2}};
    const size_t np = QTAIM_MAD_NPOLY;
    const int32_t nmon = (lmax + 1) * (lmax + 2) * (lmax + 3) / 6;
    const int32_t nlm = (lmax + 1) * (lmax + 1);
    /* (x + i y)^m for m <= lmax, then 3 work polynomials for Q, the product, and S with its ten rows */
    double *pool = (double *)calloc((size_t)(2 * (lmax + 1) + 3 + 1 + 10) * np, sizeof(double));
    int32_t *midx = (int32_t *)malloc(np * sizeof(int32_t));
    c->mon = (int32_t *)malloc((size_t)(3 * nmon) * sizeof(int32_t));
    c->ptr = (int32_t *)malloc((size_t)(10 * nlm + 1) * sizeof(int32_t));
    if (!pool || !midx || !c->mon || !c->ptr) {
        free(pool);
        free(midx);
        return QTAIM_ERR_NOMEM;
    }
    int32_t k = 0;
    for (int d = 0; d <= lmax; ++d) {
        for (int a = d; a >= 0; --a) {
            for (int b = d - a; b >= 0; --b) {
                int cc = d - a - b;
                c->mon[3 * k] = a;
                c->mon[3 * k + 1] = b;
                c->mon[3 * k + 2] = cc;
                midx[qtaim_mad_pidx(a, b, cc)] = k++;
            }
        }
    }
    c->nmon = nmon;
    c->nlm = nlm;
    c->lmax = lmax;
    double *re = pool, *im = pool + (size_t)(lmax + 1) * np;
    double *qb[3] = {pool + (size_t)(2 * (lmax + 1)) * np, pool + (size_t)(2 * (lmax + 1) + 1) * np,
                     pool + (size_t)(2 * (lmax + 1) + 2) * np};
    double *prod = pool + (size_t)(2 * (lmax + 1) + 3) * np;
    double *dp = pool + (size_t)(2 * (lmax + 1) + 4) * np; /* S, Sx, Sy, Sz, Sxx, Sxy, Sxz, Syy, Syz, Szz */
    re[qtaim_mad_pidx(0, 0, 0)] = 1.0;
    for (int m = 1; m <= lmax; ++m) {
        double *rn = re + (size_t)m * np, *in = im + (size_t)m * np;
        const double *r0 = re + (size_t)(m - 1) * np, *i0 = im + (size_t)(m - 1) * np;
        qtaim_mad_poly_add_shift(rn, 1.0, r0, 0);
        qtaim_mad_poly_add_shift(rn, -1.0, i0, 1);
        qtaim_mad_poly_add_shift(in, 1.0, r0, 1);
        qtaim_mad_poly_add_shift(in, 1.0, i0, 0);
    }
    qtaim_mad_rows rows = {NULL, NULL, 0, 0, 0};
    int32_t row = 0;
    c->ptr[0] = 0;
    for (int l = 0; l <= lmax; ++l) {
        for (int m = -l; m <= l; ++m) {
            const int am = abs(m);
            /* Q_ll^am for ll = am .. l, each in the buffer (ll - am) mod 3 */
            double df = 1.0;
            for (int j = 1; j <= 2 * am - 1; j += 2) df *= (double)j;
            qtaim_mad_poly_clear(qb[0]);
            qb[0][qtaim_mad_pidx(0, 0, 0)] = df;
            if (l > am) {
                qtaim_mad_poly_clear(qb[1]);
                qtaim_mad_poly_add_shift(qb[1], (double)(2 * am + 1), qb[0], 2);
            }
            for (int ll = am + 2; ll <= l; ++ll) {
                double *o = qb[(ll - am) % 3], *b1 = qb[(ll - 1 - am) % 3], *a1 = qb[(ll - 2 - am) % 3];
                qtaim_mad_poly_clear(o);
                qtaim_mad_poly_add_shift(o, (double)(2 * ll - 1) / (double)(ll - am), b1, 2);
                qtaim_mad_poly_add_r2(o, -(double)(ll + am - 1) / (double)(ll - am), a1);
            }
            const double *ang = ((m >= 0) ? re : im) + (size_t)am * np;
            qtaim_mad_poly_mul(prod, qb[(l - am) % 3], ang);
            double fac = 1.0;
            for (int j = l - am + 1; j <= l + am; ++j) fac /= (double)j; /* (l - |m|)! / (l + |m|)! */
            const double nrm = sqrt((double)(2 * l + 1) / (4.0 * QTAIM_PI) * fac) * (m != 0 ? sqrt(2.0) : 1.0);
            for (size_t e = 0; e < np; ++e) dp[e] = nrm * prod[e];
            double *d1[3] = {dp + np, dp + 2 * np, dp + 3 * np};
            for (int ax = 0; ax < 3; ++ax) qtaim_mad_poly_deriv(d1[ax], dp, ax);
            for (int h = 0; h < 6; ++h) qtaim_mad_poly_deriv(dp + (size_t)(4 + h) * np, d1[pairs[h][0]], pairs[h][1]);
            for (int d = 0; d < 10; ++d) {
                const double *p = dp + (size_t)d * np;
                for (int a = 0; a < QTAIM_MAD_EXPS; ++a) {
                    for (int b = 0; b < QTAIM_MAD_EXPS; ++b) {
                        for (int cc = 0; cc < QTAIM_MAD_EXPS; ++cc) {
                            double v = p[qtaim_mad_pidx(a, b, cc)];
                            if (v != 0.0) qtaim_mad_rows_add(&rows, midx[qtaim_mad_pidx(a, b, cc)], v);
                        }
                    }
                }
                c->ptr[++row] = rows.n;
            }
        }
    }
    free(pool);
    free(midx);
    if (rows.oom) {
        free(rows.mi);
        free(rows.cf);
        return QTAIM_ERR_NOMEM;
    }
    c->mi = rows.mi;
    c->cf = rows.cf;
    c->nterm = rows.n;
    return QTAIM_OK;
}

/* ------------------------------------------------------------------------------------------------------------ *
 * Angular rule: Gauss-Legendre in cos(theta) by an equally spaced rule in phi. n_theta = lmax + 2 and n_phi =      *
 * 2 (lmax + 2) make it exact for every polynomial of degree 2 lmax + 3 on the sphere, so that the projection on    *
 * the harmonics of degree lmax is exact for a density that the harmonics of degree lmax + 3 describe. `shifted`    *
 * moves the phi grid by half a step: the validation points are not the quadrature points. Weights sum to 4 pi.    *
 * ------------------------------------------------------------------------------------------------------------ */

static int32_t qtaim_mad_angular_count(int32_t lmax) { return 2 * (lmax + 2) * (lmax + 2); }

static int32_t qtaim_mad_angular(int32_t lmax, int shifted, double *dir, double *w)
{
    const int nt = lmax + 2, np = 2 * (lmax + 2);
    double x[QTAIM_MAD_LMAX_MAX + 2], wt[QTAIM_MAD_LMAX_MAX + 2];
    qtaim_gauss_legendre(nt, x, wt);
    int32_t n = 0;
    for (int i = 0; i < nt; ++i) {
        const double st = sqrt(fmax(0.0, 1.0 - x[i] * x[i]));
        for (int j = 0; j < np; ++j) {
            const double ph = QTAIM_TWO_PI * ((double)j + (shifted ? 0.0 : 0.5)) / (double)np;
            dir[3 * n] = st * cos(ph);
            dir[3 * n + 1] = st * sin(ph);
            dir[3 * n + 2] = x[i];
            w[n] = wt[i] * QTAIM_TWO_PI / (double)np;
            ++n;
        }
    }
    return n;
}

/* ------------------------------------------------------------------------------------------------------------ *
 * Becke's partition of unity, with size adjustment from the Bragg-Slater radii (Becke, J. Chem. Phys. 88, 2547,    *
 * 1988; Slater, J. Chem. Phys. 41, 3199, 1964, with Becke's 0.35 Angstrom for hydrogen; the table is the one of    *
 * PySCF, pyscf/data/radii.py, indexed by the nuclear charge, 0 for a center without one). Only the ratios matter.  *
 * Any partition of unity gives a valid multipole approximate density; this one makes the pieces look like atoms.                          *
 * ------------------------------------------------------------------------------------------------------------ */

static const double qtaim_mad_bragg[131] = {
    2.00, 0.35, 1.40, 1.45, 1.05, 0.85, 0.70, 0.65, 0.60, 0.50,
    1.50, 1.80, 1.50, 1.25, 1.10, 1.00, 1.00, 1.00, 1.80, 2.20,
    1.80, 1.60, 1.40, 1.35, 1.40, 1.40, 1.40, 1.35, 1.35, 1.35,
    1.35, 1.30, 1.25, 1.15, 1.15, 1.15, 1.90, 2.35, 2.00, 1.80,
    1.55, 1.45, 1.45, 1.35, 1.30, 1.35, 1.40, 1.60, 1.55, 1.55,
    1.45, 1.45, 1.40, 1.40, 2.10, 2.60, 2.15, 1.95, 1.85, 1.85,
    1.85, 1.85, 1.85, 1.85, 1.80, 1.75, 1.75, 1.75, 1.75, 1.75,
    1.75, 1.75, 1.55, 1.45, 1.35, 1.35, 1.30, 1.35, 1.35, 1.35,
    1.50, 1.90, 1.80, 1.60, 1.90, 1.45, 2.10, 1.80, 2.15, 1.95,
    1.80, 1.80, 1.75, 1.75, 1.75, 1.75, 1.75, 1.75, 1.75, 1.75,
    1.75, 1.75, 1.75, 1.75, 1.75, 1.75, 1.75, 1.75, 1.75, 1.75,
    1.75, 1.75, 1.75, 1.75, 1.75, 1.75, 1.75, 1.75, 1.75, 1.75,
    1.75, 1.75, 1.75, 1.75, 1.75, 1.75, 1.75, 1.75, 1.75, 1.75,
    1.75};

typedef struct qtaim_mad_partition {
    int32_t       n;
    const double *xyz;
    double       *rab; /* [n n] distances between the centers */
    double       *aab; /* [n n] size-adjustment parameter of the pair, antisymmetric */
} qtaim_mad_partition;

static double qtaim_mad_bragg_radius(double z)
{
    if (!(z >= 0.0) || z > 130.5) return 1.75;
    const long k = lround(z); /* rounds half away from zero: 130.5 gives 131, one past the end of the table */
    if (k < 0 || k >= (long)(sizeof(qtaim_mad_bragg) / sizeof(qtaim_mad_bragg[0]))) return 1.75;
    return qtaim_mad_bragg[k];
}

static int32_t qtaim_mad_partition_init(qtaim_mad_partition *p, int32_t n, const double *xyz, const double *Z)
{
    p->n = n;
    p->xyz = xyz;
    p->rab = (double *)calloc((size_t)n * (size_t)n, sizeof(double));
    p->aab = (double *)calloc((size_t)n * (size_t)n, sizeof(double));
    if (!p->rab || !p->aab) {
        free(p->rab);
        free(p->aab);
        p->rab = p->aab = NULL;
        return QTAIM_ERR_NOMEM;
    }
    for (int32_t a = 0; a < n; ++a) {
        for (int32_t b = a + 1; b < n; ++b) {
            const double dx = xyz[3 * b] - xyz[3 * a], dy = xyz[3 * b + 1] - xyz[3 * a + 1];
            const double dz = xyz[3 * b + 2] - xyz[3 * a + 2];
            const double r = sqrt(dx * dx + dy * dy + dz * dz);
            if (!(r > 1e-8)) { /* the weights divide by the distance between centers */
                free(p->rab);
                free(p->aab);
                p->rab = p->aab = NULL;
                return QTAIM_ERR_RANGE;
            }
            p->rab[a * n + b] = p->rab[b * n + a] = r;
            double adj = 0.0;
            if (Z) {
                const double chi = qtaim_mad_bragg_radius(Z[a]) / qtaim_mad_bragg_radius(Z[b]);
                const double u = (chi - 1.0) / (chi + 1.0);
                adj = (chi != 1.0) ? u / (u * u - 1.0) : 0.0;
                adj = fmax(-0.5, fmin(0.5, adj));
            }
            p->aab[a * n + b] = adj;
            p->aab[b * n + a] = -adj;
        }
    }
    return QTAIM_OK;
}

static void qtaim_mad_partition_free(qtaim_mad_partition *p)
{
    free(p->rab);
    free(p->aab);
    p->rab = p->aab = NULL;
}

static inline double qtaim_mad_becke_f(double x) { return 1.5 * x - 0.5 * x * x * x; }

/* The weight of center a at x; work holds 2 n doubles */
static double qtaim_mad_weight(const qtaim_mad_partition *p, const double x[3], int32_t a, double *work)
{
    const int32_t n = p->n;
    if (n == 1) return 1.0;
    double *dist = work, *P = work + n;
    for (int32_t b = 0; b < n; ++b) {
        const double dx = x[0] - p->xyz[3 * b], dy = x[1] - p->xyz[3 * b + 1], dz = x[2] - p->xyz[3 * b + 2];
        dist[b] = sqrt(dx * dx + dy * dy + dz * dz);
        P[b] = 1.0;
    }
    for (int32_t i = 0; i < n; ++i) {
        for (int32_t j = i + 1; j < n; ++j) {
            const double mu = (dist[i] - dist[j]) / p->rab[i * n + j];
            const double nu = mu + p->aab[i * n + j] * (1.0 - mu * mu);
            const double s = 0.5 * (1.0 - qtaim_mad_becke_f(qtaim_mad_becke_f(qtaim_mad_becke_f(nu))));
            P[i] *= s;
            P[j] *= 1.0 - s;
        }
    }
    double sum = 0.0;
    for (int32_t b = 0; b < n; ++b) sum += P[b];
    return P[a] / sum;
}

/* ------------------------------------------------------------------------------------------------------------ *
 * Cubic spline with not-a-knot ends (the default of scipy's CubicSpline): value, linear, quadratic and cubic      *
 * coefficients in x - x_i for each interval, and the value alone at the last node. The slopes solve a              *
 * tridiagonal system by Gaussian elimination with row interchanges (the algorithm of LAPACK's dgtsv).              *
 * ------------------------------------------------------------------------------------------------------------ */

/* qtaim_spline1d_fit in src/QTAIM.c handles the cubic not-a-knot spline cleanly */
static int32_t qtaim_mad_spline(int n, const double *x, const double *y, double *c)
{
    return qtaim_spline1d_fit((int32_t)n, x, y, c);
}

/* ------------------------------------------------------------------------------------------------------------ *
 * Evaluation: value, gradient and Hessian in closed form                                                           *
 * ------------------------------------------------------------------------------------------------------------ */

static void qtaim_mad_eval_point_subset(const qtaim_multipole_approx_density *c, int32_t only_atom, const double xyz[3],
                                         int32_t order, double *rho, double g[3], double H[9])
{
    double r0 = 0.0, g0[3] = {0.0, 0.0, 0.0}, h0[9] = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    const int32_t L = c->lmax, nlm = c->nlm, nmon = c->nmon;
    const int32_t a_begin = (only_atom >= 0) ? only_atom : 0;
    const int32_t a_end   = (only_atom >= 0) ? (only_atom + 1) : c->n_atoms;
    for (int32_t A = a_begin; A < a_end; ++A) {
        const double *R = &c->xyz[3 * A];
        const double x[3] = {xyz[0] - R[0], xyz[1] - R[1], xyz[2] - R[2]};
        const double t = x[0] * x[0] + x[1] * x[1] + x[2] * x[2];
        const int32_t N = c->n_node[A];
        const double *tn = c->t + c->t_off[A];
        const double *cf = c->coef + 4 * (qtaim_int)nlm * c->t_off[A];
        double mon[QTAIM_MAD_NMON_MAX];
        if (L == 0) {
            mon[0] = 1.0;
        } else {
            double px[3][QTAIM_MAD_LMAX_MAX + 1];
            for (int q = 0; q < 3; ++q) {
                px[q][0] = 1.0;
                for (int j = 1; j <= L; ++j) px[q][j] = px[q][j - 1] * x[q];
            }
            for (int32_t k = 0; k < nmon; ++k) mon[k] = px[0][c->mon[3 * k]] * px[1][c->mon[3 * k + 1]] * px[2][c->mon[3 * k + 2]];
        }
        const int tail = (t >= tn[N - 1]);
        int32_t iv = N - 1;
        double dt = 0.0;
        if (!tail) {
            int32_t lo = 0, hi = N - 1;
            while (hi - lo > 1) {
                const int32_t mid = (lo + hi) >> 1;
                if (tn[mid] <= t) lo = mid; else hi = mid;
            }
            iv = lo;
            dt = t - tn[iv];
        }
        /* channel 0 is the spline of ln g_00; every other channel the spline of g_lm / g_00 */
        double s0, s1, s2;
        {
            const double *q = cf + 4 * (qtaim_int)iv;
            if (tail) {
                s0 = q[0] - c->kappa[A] * (t - tn[N - 1]);
                s1 = -c->kappa[A];
                s2 = 0.0;
            } else {
                s0 = q[0] + dt * (q[1] + dt * (q[2] + dt * q[3]));
                s1 = q[1] + dt * (2.0 * q[2] + dt * 3.0 * q[3]);
                s2 = 2.0 * q[2] + 6.0 * q[3] * dt;
            }
        }
        const double G0 = exp(s0), G1 = s1 * G0, G2 = (s2 + s1 * s1) * G0;
        for (int32_t lm = 0; lm < nlm; ++lm) {
            double gv, g1 = 0.0, g2 = 0.0;
            if (lm == 0) {
                gv = G0;
                g1 = G1;
                g2 = G2;
            } else {
                const double *q = cf + 4 * ((qtaim_int)lm * N + iv);
                double hv, h1 = 0.0, h2 = 0.0;
                if (tail) {
                    hv = q[0];
                } else {
                    hv = q[0] + dt * (q[1] + dt * (q[2] + dt * q[3]));
                    h1 = q[1] + dt * (2.0 * q[2] + dt * 3.0 * q[3]);
                    h2 = 2.0 * q[2] + 6.0 * q[3] * dt;
                }
                gv = hv * G0;
                g1 = h1 * G0 + hv * G1;
                g2 = h2 * G0 + 2.0 * h1 * G1 + hv * G2;
            }
            const int32_t *pp = &c->ptr[10 * lm];
            double S = 0.0;
            for (int32_t u = pp[0]; u < pp[1]; ++u) S += c->cf[u] * mon[c->mi[u]];
            r0 += gv * S;
            if (order < 1) continue;
            double Sd[3] = {0.0, 0.0, 0.0};
            for (int d = 0; d < 3; ++d) {
                for (int32_t u = pp[1 + d]; u < pp[2 + d]; ++u) Sd[d] += c->cf[u] * mon[c->mi[u]];
            }
            for (int d = 0; d < 3; ++d) g0[d] += 2.0 * x[d] * g1 * S + gv * Sd[d];
            if (order < 2) continue;
            double Sh[6] = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0}; /* xx xy xz yy yz zz */
            for (int d = 0; d < 6; ++d) {
                for (int32_t u = pp[4 + d]; u < pp[5 + d]; ++u) Sh[d] += c->cf[u] * mon[c->mi[u]];
            }
            const double Hs[9] = {Sh[0], Sh[1], Sh[2], Sh[1], Sh[3], Sh[4], Sh[2], Sh[4], Sh[5]};
            for (int i = 0; i < 3; ++i) {
                for (int j = 0; j < 3; ++j) {
                    double v = 4.0 * x[i] * x[j] * g2 * S + 2.0 * g1 * (x[i] * Sd[j] + x[j] * Sd[i]) + gv * Hs[3 * i + j];
                    if (i == j) v += 2.0 * g1 * S;
                    h0[3 * i + j] += v;
                }
            }
        }
    }
    *rho = r0;
    if (order >= 1 && g) memcpy(g, g0, sizeof(g0));
    if (order >= 2 && H) memcpy(H, h0, sizeof(h0));
}

static void qtaim_mad_eval_point(const qtaim_multipole_approx_density *c, const double xyz[3], int32_t order, double *rho,
                                  double g[3], double H[9])
{
    qtaim_mad_eval_point_subset(c, -1, xyz, order, rho, g, H);
}

/* The l = 0 part of the multipole approximate density, the spherical average of each center's share: positive, whatever lmax is */
static double qtaim_mad_eval_spherical(const qtaim_multipole_approx_density *c, const double xyz[3])
{
    double r0 = 0.0;
    const double s00 = c->cf[c->ptr[0]]; /* S_00 is a constant, the first term of the first row */
    for (int32_t A = 0; A < c->n_atoms; ++A) {
        const double *R = &c->xyz[3 * A];
        const double t = (xyz[0] - R[0]) * (xyz[0] - R[0]) + (xyz[1] - R[1]) * (xyz[1] - R[1]) + (xyz[2] - R[2]) * (xyz[2] - R[2]);
        const int32_t N = c->n_node[A];
        const double *tn = c->t + c->t_off[A];
        const double *q0 = c->coef + 4 * (qtaim_int)c->nlm * c->t_off[A]; /* channel 0 */
        double s0;
        if (t >= tn[N - 1]) {
            s0 = q0[4 * (qtaim_int)(N - 1)] - c->kappa[A] * (t - tn[N - 1]);
        } else {
            int32_t lo = 0, hi = N - 1;
            while (hi - lo > 1) {
                const int32_t mid = (lo + hi) >> 1;
                if (tn[mid] <= t) lo = mid; else hi = mid;
            }
            const double dt = t - tn[lo];
            const double *q = q0 + 4 * (qtaim_int)lo;
            s0 = q[0] + dt * (q[1] + dt * (q[2] + dt * q[3]));
        }
        r0 += exp(s0) * s00;
    }
    return r0;
}

void qtaim_multipole_approx_density_destroy(qtaim_multipole_approx_density *c)
{
    if (!c) return;
    free(c->xyz);
    free(c->n_node);
    free(c->t_off);
    free(c->t);
    free(c->coef);
    free(c->kappa);
    free(c->mon);
    free(c->ptr);
    free(c->mi);
    free(c->cf);
    free(c);
}

static int32_t qtaim_mad_eval_impl(const qtaim_multipole_approx_density *c, int32_t only_atom, qtaim_int n_pts,
                                    const double *xyz, int32_t deriv_order,
                                    double *rho_out, double *grad_out, double *hess_out)
{
    if (!c || n_pts < 0 || (n_pts > 0 && (!xyz || !rho_out)) || deriv_order < 0 || deriv_order > 2 ||
        (deriv_order >= 1 && n_pts > 0 && !grad_out) || (deriv_order >= 2 && n_pts > 0 && !hess_out)) {
        return QTAIM_ERR_ARG;
    }
    for (qtaim_int i = 0; i < n_pts; ++i) {
        if (!qtaim_all_finite(xyz + 3 * i, 3)) return QTAIM_ERR_ARG;
        qtaim_mad_eval_point_subset(
            c, only_atom, xyz + 3 * i, deriv_order, rho_out + i,
            deriv_order >= 1 ? grad_out + 3 * i : NULL,
            deriv_order >= 2 ? hess_out + 9 * i : NULL);
        /* a point so far out that its squared distance overflows has values that are not numbers */
        if (!isfinite(rho_out[i]) || (deriv_order >= 1 && !qtaim_all_finite(grad_out + 3 * i, 3)) ||
            (deriv_order >= 2 && !qtaim_all_finite(hess_out + 9 * i, 9))) {
            return QTAIM_ERR_RANGE;
        }
    }
    return QTAIM_OK;
}

int32_t qtaim_multipole_approx_density_eval_center(const qtaim_multipole_approx_density *c, int32_t center_idx, qtaim_int n_pts,
                                  const double *xyz, int32_t deriv_order,
                                  double *rho_out, double *grad_out, double *hess_out)
{
    if (!c || center_idx < 0 || center_idx >= c->n_atoms) return QTAIM_ERR_ARG;
    return qtaim_mad_eval_impl(c, center_idx, n_pts, xyz, deriv_order, rho_out, grad_out, hess_out);
}

int32_t qtaim_multipole_approx_density_eval(const qtaim_multipole_approx_density *c, qtaim_int n_pts, const double *xyz, int32_t deriv_order,
                           double *rho_out, double *grad_out, double *hess_out)
{
    return qtaim_mad_eval_impl(c, -1, n_pts, xyz, deriv_order, rho_out, grad_out, hess_out);
}

/* the multipole approximate density as the density source of the cheap search; the multipole approximate density must outlive every use */
static int32_t qtaim_mad_source_eval(void *user, const double xyz[3], int32_t deriv_order, double *scratch,
                                      double *rho, double grad[3], double hess[9])
{
    (void)scratch;
    qtaim_mad_eval_point((const qtaim_multipole_approx_density *)user, xyz, deriv_order, rho, grad, hess);
    return QTAIM_OK;
}

int32_t qtaim_multipole_approx_density_as_source(const qtaim_multipole_approx_density *c, qtaim_density_source *source_out)
{
    if (!c || !source_out) return QTAIM_ERR_ARG;
    memset(source_out, 0, sizeof(*source_out));
    source_out->eval = qtaim_mad_source_eval;
    source_out->user = (void *)c;
    source_out->n_scratch = 0;
    source_out->n_centers = c->n_atoms;
    source_out->center_xyz = c->xyz;
    return QTAIM_OK;
}

/* ------------------------------------------------------------------------------------------------------------ *
 * Build: sample rho (order 0) on atom-centered shells, project on the harmonics, fit the splines                    *
 * ------------------------------------------------------------------------------------------------------------ */

typedef struct qtaim_mad_job {
    const qtaim_density_source *src;
    const qtaim_mad_partition *part;
    int32_t        nlm, n_ang, n_max;
    const double  *dir, *wang, *Y; /* [3 n_ang], [n_ang], [n_ang nlm] */
    const double  *r;              /* [n_atoms n_max] node radii */
    const double  *xyz;
    const int32_t *item_atom;      /* work list of this batch */
    const int32_t *item_node;
    double        *f;              /* [n_atoms n_max nlm] */
    int32_t       *status;         /* per item: the status of the density callback (0 for none) */
    int64_t       *calls;          /* per item: the calls of the callback that were made */
    char          *oom;            /* per item: 1 when the worker could not allocate (not a failure of the callback) */
} qtaim_mad_job;

static void qtaim_mad_sample_worker(qtaim_int begin, qtaim_int end, int32_t tid, void *arg)
{
    (void)tid;
    const qtaim_mad_job *jb = (const qtaim_mad_job *)arg;
    const int32_t n = jb->part->n;
    /* every scratch of the density callback in this module comes from qtaim_cps_scratch_new: n_scratch doubles and,
     * after them, the call counter of the search, which the direct calls of the callback here leave alone */
    double *scratch = qtaim_cps_scratch_new(jb->src);
    double *work = (double *)malloc((size_t)(2 * n) * sizeof(double));
    double *val = (double *)malloc((size_t)jb->n_ang * sizeof(double));
    for (qtaim_int k = begin; k < end; ++k) {
        jb->calls[k] = 0;
        jb->oom[k] = 0;
        if (!scratch || !work || !val) {
            jb->status[k] = QTAIM_ERR_NOMEM;
            jb->oom[k] = 1; /* the library's own failure, whatever status a callback may return */
            continue;
        }
        const int32_t A = jb->item_atom[k], i = jb->item_node[k];
        const double rad = jb->r[(qtaim_int)A * jb->n_max + i];
        int32_t st = QTAIM_OK;
        for (int32_t j = 0; j < jb->n_ang && st == QTAIM_OK; ++j) {
            const double x[3] = {jb->xyz[3 * A] + rad * jb->dir[3 * j], jb->xyz[3 * A + 1] + rad * jb->dir[3 * j + 1],
                                 jb->xyz[3 * A + 2] + rad * jb->dir[3 * j + 2]};
            double rho = 0.0;
            ++jb->calls[k];
            st = jb->src->eval(jb->src->user, x, 0, scratch, &rho, NULL, NULL);
            if (st == QTAIM_OK && !isfinite(rho)) st = QTAIM_ERR_RANGE;
            if (st == QTAIM_OK) val[j] = qtaim_mad_weight(jb->part, x, A, work) * rho;
        }
        if (st != QTAIM_OK) {
            jb->status[k] = st;
            continue;
        }
        double *f = jb->f + ((qtaim_int)A * jb->n_max + i) * jb->nlm;
        for (int32_t lm = 0; lm < jb->nlm; ++lm) {
            double s = 0.0;
            for (int32_t j = 0; j < jb->n_ang; ++j) s += jb->wang[j] * val[j] * jb->Y[(qtaim_int)j * jb->nlm + lm];
            f[lm] = s;
        }
        jb->status[k] = QTAIM_OK;
    }
    free(scratch);
    free(work);
    free(val);
}

typedef struct qtaim_mad_spec {
    int32_t       lmax;
    double        ratio;     /* ratio of consecutive radial nodes */
    double        rho_floor;
    double        margin;
    const double *Z;         /* nuclear charges for the size adjustment of the partition, or NULL */
    const double *r_min;     /* [n_atoms] innermost radius, or NULL for QTAIM_MAD_RMIN_SOURCE */
} qtaim_mad_spec;

static double qtaim_mad_default_ratio(int32_t lmax) { return lmax == 0 ? 1.46 : (lmax <= 2 ? 1.33 : 1.21); }

/* Build the multipole approximate density in src. *n_eval receives the number of values of rho the build used; a failure of
 * the density callback gives its status in *src_status (else 0). */
static qtaim_multipole_approx_density *qtaim_mad_build(qtaim_ctx *ctx, const qtaim_density_source *src, const qtaim_mad_spec *sp,
                                       int64_t *n_eval, int32_t *src_status, int32_t *status)
{
    *status = QTAIM_OK;
    *src_status = 0;
    *n_eval = 0;
    const int32_t n_atoms = src->n_centers, lmax = sp->lmax;
    qtaim_multipole_approx_density *c = (qtaim_multipole_approx_density *)calloc(1, sizeof(qtaim_multipole_approx_density));
    qtaim_mad_partition part = {0, NULL, NULL, NULL};
    double *dir = NULL, *wang = NULL, *Y = NULL, *r = NULL, *f = NULL, *rho0 = NULL, *scratch0 = NULL;
    int32_t *nr = NULL, *item_atom = NULL, *item_node = NULL, *istat = NULL, *n_max_a = NULL;
    double *ratio_a = NULL, *rmax_a = NULL;
    int64_t *icalls = NULL;
    char *done = NULL, *ioom = NULL;
    int32_t rc = QTAIM_OK;
    if (!c) { *status = QTAIM_ERR_NOMEM; return NULL; }
    rc = qtaim_mad_tables(c, lmax);
    if (rc != QTAIM_OK) goto fail;
    c->n_atoms = n_atoms;
    c->xyz = (double *)malloc((size_t)(3 * n_atoms) * sizeof(double));
    c->n_node = (int32_t *)calloc((size_t)n_atoms, sizeof(int32_t));
    c->t_off = (qtaim_int *)calloc((size_t)n_atoms + 1, sizeof(qtaim_int));
    c->kappa = (double *)calloc((size_t)n_atoms, sizeof(double));
    if (!c->xyz || !c->n_node || !c->t_off || !c->kappa) { rc = QTAIM_ERR_NOMEM; goto fail; }
    memcpy(c->xyz, src->center_xyz, (size_t)(3 * n_atoms) * sizeof(double));
    rc = qtaim_mad_partition_init(&part, n_atoms, c->xyz, sp->Z);
    if (rc != QTAIM_OK) goto fail;

    const int32_t nlm = c->nlm;
    const int32_t n_ang = qtaim_mad_angular_count(lmax);
    c->n_angular = n_ang;
    dir = (double *)malloc((size_t)(3 * n_ang) * sizeof(double));
    wang = (double *)malloc((size_t)n_ang * sizeof(double));
    Y = (double *)malloc((size_t)n_ang * (size_t)nlm * sizeof(double));
    if (!dir || !wang || !Y) { rc = QTAIM_ERR_NOMEM; goto fail; }
    qtaim_mad_angular(lmax, 0, dir, wang);
    for (int32_t j = 0; j < n_ang; ++j) {
        double mon[QTAIM_MAD_NMON_MAX];
        for (int32_t k = 0; k < c->nmon; ++k) {
            mon[k] = pow(dir[3 * j], c->mon[3 * k]) * pow(dir[3 * j + 1], c->mon[3 * k + 1]) * pow(dir[3 * j + 2], c->mon[3 * k + 2]);
        }
        for (int32_t lm = 0; lm < nlm; ++lm) {
            double s = 0.0;
            for (int32_t u = c->ptr[10 * lm]; u < c->ptr[10 * lm + 1]; ++u) s += c->cf[u] * mon[c->mi[u]];
            Y[(qtaim_int)j * nlm + lm] = s;
        }
    }

    /* radii of the nodes of each center: r_i = r_min q^i, the last one on the nearest face of the search box at most */
    const double lq = log(sp->ratio);
    n_max_a = (int32_t *)calloc((size_t)n_atoms, sizeof(int32_t));
    ratio_a = (double *)calloc((size_t)n_atoms, sizeof(double));
    rmax_a = (double *)calloc((size_t)n_atoms, sizeof(double));
    rho0 = (double *)calloc((size_t)n_atoms, sizeof(double));
    nr = (int32_t *)calloc((size_t)n_atoms, sizeof(int32_t));
    done = (char *)calloc((size_t)n_atoms, 1);
    scratch0 = qtaim_cps_scratch_new(src);
    if (!n_max_a || !ratio_a || !rmax_a || !rho0 || !nr || !done || !scratch0) { rc = QTAIM_ERR_NOMEM; goto fail; }
    /* the density is not asked for beyond the search box: a sphere about a center reaches at most to the nearest face */
    double box_lo[3], box_hi[3];
    for (int i = 0; i < 3; ++i) {
        double lo = c->xyz[i], hi = c->xyz[i];
        for (int32_t A = 1; A < n_atoms; ++A) {
            lo = fmin(lo, c->xyz[3 * A + i]);
            hi = fmax(hi, c->xyz[3 * A + i]);
        }
        box_lo[i] = lo - sp->margin;
        box_hi[i] = hi + sp->margin;
    }
    int32_t n_max = 0;
    for (int32_t A = 0; A < n_atoms; ++A) {
        double rmax = 1e300;
        for (int i = 0; i < 3; ++i) rmax = fmin(rmax, fmin(c->xyz[3 * A + i] - box_lo[i], box_hi[i] - c->xyz[3 * A + i]));
        const double rmin = sp->r_min ? sp->r_min[A] : QTAIM_MAD_RMIN_SOURCE;
        /* a box that does not reach twice the innermost radius holds no shells to speak of */
        if (!(rmax >= 2.0 * rmin)) { rc = QTAIM_ERR_RANGE; goto fail; }
        double q = sp->ratio, nn = ceil(log(rmax / rmin) / lq) + 1.0;
        if (!(nn >= (double)QTAIM_MAD_MIN_RNODES)) { /* a small box: the least number of shells, at a finer ratio */
            nn = (double)QTAIM_MAD_MIN_RNODES;
            q = pow(rmax / rmin, 1.0 / (nn - 1.0));
        }
        if (nn > (double)QTAIM_MAD_MAX_RNODES) { rc = QTAIM_ERR_RANGE; goto fail; }
        n_max_a[A] = (int32_t)nn;
        ratio_a[A] = q;
        rmax_a[A] = rmax;
        if (n_max_a[A] > n_max) n_max = n_max_a[A];
    }
    r = (double *)malloc((size_t)n_atoms * (size_t)n_max * sizeof(double));
    f = (double *)calloc((size_t)n_atoms * (size_t)n_max * (size_t)nlm, sizeof(double));
    item_atom = (int32_t *)malloc((size_t)n_atoms * QTAIM_MAD_BATCH * sizeof(int32_t));
    item_node = (int32_t *)malloc((size_t)n_atoms * QTAIM_MAD_BATCH * sizeof(int32_t));
    istat = (int32_t *)malloc((size_t)n_atoms * QTAIM_MAD_BATCH * sizeof(int32_t));
    icalls = (int64_t *)malloc((size_t)n_atoms * QTAIM_MAD_BATCH * sizeof(int64_t));
    ioom = (char *)malloc((size_t)n_atoms * QTAIM_MAD_BATCH);
    if (!r || !f || !item_atom || !item_node || !istat || !icalls || !ioom) { rc = QTAIM_ERR_NOMEM; goto fail; }
    for (int32_t A = 0; A < n_atoms; ++A) {
        const double rmin = sp->r_min ? sp->r_min[A] : QTAIM_MAD_RMIN_SOURCE;
        for (int32_t i = 0; i < n_max; ++i) r[(qtaim_int)A * n_max + i] = rmin * pow(ratio_a[A], (double)i);
        double *last = &r[(qtaim_int)A * n_max + n_max_a[A] - 1];
        *last = fmin(*last, rmax_a[A]); /* the last shell lies on the face of the box at most, never beyond it */
    }

    /* the value of rho at each center */
    for (int32_t A = 0; A < n_atoms; ++A) {
        int32_t st = src->eval(src->user, &c->xyz[3 * A], 0, scratch0, &rho0[A], NULL, NULL);
        if (st == QTAIM_OK && !isfinite(rho0[A])) st = QTAIM_ERR_RANGE;
        ++*n_eval;
        if (st != QTAIM_OK) { *src_status = st; rc = (st > 0) ? QTAIM_ERR_ARG : st; goto fail; }
        /* the logarithm of the spherical part is splined, and the ratios of the other parts to it: a density that is
         * not positive at a center, a node of it, is not a multipole approximate density that this construction can hold */
        if (!(rho0[A] > 0.0)) { rc = QTAIM_ERR_RANGE; goto fail; }
    }

    qtaim_mad_job jb;
    memset(&jb, 0, sizeof(jb));
    jb.src = src; jb.part = &part; jb.nlm = nlm; jb.n_ang = n_ang; jb.n_max = n_max;
    jb.dir = dir; jb.wang = wang; jb.Y = Y; jb.r = r; jb.xyz = c->xyz;
    jb.item_atom = item_atom; jb.item_node = item_node; jb.f = f; jb.status = istat; jb.calls = icalls; jb.oom = ioom;
    const double f_stop = fmax(QTAIM_MAD_F_MIN, sp->rho_floor * QTAIM_MAD_STOP_BELOW);
    for (int32_t first = 0; first < n_max; first += QTAIM_MAD_BATCH) {
        qtaim_int ni = 0;
        for (int32_t A = 0; A < n_atoms; ++A) {
            if (done[A]) continue;
            for (int32_t i = first; i < first + QTAIM_MAD_BATCH && i < n_max_a[A]; ++i) {
                item_atom[ni] = A;
                item_node[ni] = i;
                ++ni;
            }
        }
        if (ni == 0) break;
        qtaim_parallel_for(ctx, ni, qtaim_mad_sample_worker, &jb);
        /* every call that was made, whether or not an item failed (the workers have all finished) */
        for (qtaim_int k = 0; k < ni; ++k) *n_eval += icalls[k];
        for (qtaim_int k = 0; k < ni; ++k) {
            if (ioom[k]) { rc = QTAIM_ERR_NOMEM; goto fail; }
            if (istat[k] != QTAIM_OK) {
                *src_status = istat[k];
                rc = (istat[k] > 0) ? QTAIM_ERR_ARG : istat[k];
                goto fail;
            }
        }
        for (int32_t A = 0; A < n_atoms; ++A) {
            if (done[A]) continue;
            for (int32_t i = first; i < first + QTAIM_MAD_BATCH && i < n_max_a[A] && !done[A]; ++i) {
                const double f00 = f[((qtaim_int)A * n_max + i) * nlm];
                if (i + 1 >= QTAIM_MAD_MIN_RNODES && f00 < f_stop) {
                    nr[A] = (f00 >= QTAIM_MAD_F_MIN) ? i + 1 : i;
                    done[A] = 1;
                } else if (i + 1 == n_max_a[A]) {
                    nr[A] = i + 1;
                    done[A] = 1;
                }
            }
        }
    }

    /* the splines of every atom */
    qtaim_int total = 0;
    for (int32_t A = 0; A < n_atoms; ++A) {
        if (nr[A] < 3) { rc = QTAIM_ERR_RANGE; goto fail; }
        c->n_node[A] = nr[A] + 1;
        c->t_off[A] = total;
        total += c->n_node[A];
    }
    c->t_off[n_atoms] = total;
    c->t = (double *)malloc((size_t)total * sizeof(double));
    c->coef = (double *)calloc((size_t)(4 * (qtaim_int)nlm * total), sizeof(double));
    if (!c->t || !c->coef) { rc = QTAIM_ERR_NOMEM; goto fail; }
    for (int32_t A = 0; A < n_atoms; ++A) {
        const int32_t N = c->n_node[A];
        double *tn = c->t + c->t_off[A];
        double *cf = c->coef + 4 * (qtaim_int)nlm * c->t_off[A];
        double *y = (double *)malloc((size_t)N * sizeof(double));
        double *g00 = (double *)malloc((size_t)N * sizeof(double));
        if (!y || !g00) { free(y); free(g00); rc = QTAIM_ERR_NOMEM; goto fail; }
        tn[0] = 0.0;
        for (int32_t i = 0; i < nr[A]; ++i) tn[i + 1] = r[(qtaim_int)A * n_max + i] * r[(qtaim_int)A * n_max + i];
        g00[0] = sqrt(4.0 * QTAIM_PI) * rho0[A];
        for (int32_t i = 0; i < nr[A]; ++i) g00[i + 1] = f[((qtaim_int)A * n_max + i) * nlm];
        for (int32_t k = 0; k < N; ++k) {
            if (!(g00[k] > QTAIM_MAD_F_MIN)) g00[k] = QTAIM_MAD_F_MIN;
            y[k] = log(g00[k]);
        }
        rc = qtaim_mad_spline(N, tn, y, cf);
        if (rc != QTAIM_OK) { free(y); free(g00); goto fail; }
        {
            const double dxl = tn[N - 1] - tn[N - 2];
            const double *q = cf + 4 * (N - 2);
            c->kappa[A] = fmax(-(q[1] + dxl * (2.0 * q[2] + dxl * 3.0 * q[3])), QTAIM_MAD_KAPPA_MIN);
        }
        for (int32_t lm = 1; lm < nlm; ++lm) {
            int32_t l = 0;
            while ((l + 1) * (l + 1) <= lm) ++l;
            const double rc_l = QTAIM_MAD_RC_PER_L * (double)l;
            double *gl = (double *)malloc((size_t)nr[A] * sizeof(double));
            if (!gl) { free(y); free(g00); rc = QTAIM_ERR_NOMEM; goto fail; }
            int32_t first_valid = -1;
            for (int32_t i = 0; i < nr[A]; ++i) {
                const double ri = r[(qtaim_int)A * n_max + i];
                gl[i] = f[((qtaim_int)A * n_max + i) * nlm + lm] / pow(ri, (double)l);
                if (first_valid < 0 && ri >= rc_l) first_valid = i;
            }
            if (first_valid < 0) first_valid = nr[A] - 1;
            for (int32_t i = 0; i < first_valid; ++i) gl[i] = gl[first_valid];
            for (int32_t i = 0; i < nr[A]; ++i) y[i + 1] = gl[i] / g00[i + 1];
            y[0] = y[1]; /* the ratio at the center is that at the first node: the density at the center is not divided by */
            free(gl);
            rc = qtaim_mad_spline(N, tn, y, cf + 4 * (qtaim_int)lm * N);
            if (rc != QTAIM_OK) { free(y); free(g00); goto fail; }
        }
        free(y);
        free(g00);
    }
    qtaim_mad_partition_free(&part);
    free(dir); free(wang); free(Y); free(r); free(f); free(rho0); free(scratch0);
    free(nr); free(item_atom); free(item_node); free(istat); free(n_max_a); free(done);
    free(icalls); free(ioom); free(ratio_a); free(rmax_a);
    return c;

fail:
    *status = rc;
    qtaim_mad_partition_free(&part);
    free(dir); free(wang); free(Y); free(r); free(f); free(rho0); free(scratch0);
    free(nr); free(item_atom); free(item_node); free(istat); free(n_max_a); free(done);
    free(icalls); free(ioom); free(ratio_a); free(rmax_a);
    qtaim_multipole_approx_density_destroy(c);
    return NULL;
}

/* ------------------------------------------------------------------------------------------------------------ *
 * Public builders                                                                                                  *
 * ------------------------------------------------------------------------------------------------------------ */

static int32_t qtaim_mad_spec_from_options(const qtaim_multipole_approx_density_options *o, qtaim_mad_spec *sp)
{
    memset(sp, 0, sizeof(*sp));
    sp->lmax = (o && o->lmax > 0) ? o->lmax : 0;
    if (sp->lmax > QTAIM_MAD_LMAX_MAX) return QTAIM_ERR_ARG;
    sp->ratio = (o && o->radial_ratio > 0.0) ? o->radial_ratio : qtaim_mad_default_ratio(sp->lmax);
    sp->rho_floor = (o && o->rho_floor > 0.0) ? o->rho_floor : QTAIM_MAD_RHO_FLOOR;
    sp->margin = (o && o->box_margin > 0.0) ? o->box_margin : QTAIM_MAD_BOX_MARGIN;
    if (!(sp->ratio > 1.0 && sp->ratio <= 4.0) || !isfinite(sp->rho_floor) || !isfinite(sp->margin)) return QTAIM_ERR_ARG;
    return QTAIM_OK;
}

static int32_t qtaim_mad_check_source(const qtaim_density_source *src)
{
    /* the arguments of the exact search, and a bound on the coordinates of the centers */
    const int32_t rc = qtaim_cps_check_source(src);
    if (rc != QTAIM_OK) return rc;
    for (qtaim_int i = 0; i < 3 * (qtaim_int)src->n_centers; ++i) {
        if (!(fabs(src->center_xyz[i]) <= QTAIM_COORD_MAX)) return QTAIM_ERR_ARG;
    }
    return QTAIM_OK;
}

qtaim_multipole_approx_density *qtaim_multipole_approx_density_build_source(qtaim_ctx *ctx, const qtaim_density_source *source,
                                          const qtaim_multipole_approx_density_options *options, int32_t *status_out)
{
    int32_t dummy = 0, src_status = 0;
    int64_t n_eval = 0;
    if (!status_out) status_out = &dummy;
    qtaim_mad_spec sp;
    int32_t rc = qtaim_mad_check_source(source);
    if (rc == QTAIM_OK) rc = qtaim_mad_spec_from_options(options, &sp);
    if (rc != QTAIM_OK) {
        *status_out = rc;
        return NULL;
    }
    return qtaim_mad_build(ctx, source, &sp, &n_eval, &src_status, status_out);
}

static int32_t qtaim_mad_wfn_eval(void *user, const double xyz[3], int32_t deriv_order, double *scratch, double *rho,
                                   double grad[3], double hess[9])
{
    qtaim_eval_density_point_buf((const qtaim_wfn *)user, xyz, deriv_order, scratch, rho, grad, hess, NULL, NULL, NULL);
    return QTAIM_OK;
}

/* the innermost radius of a center from the tightest primitive on it */
static void qtaim_mad_wfn_rmin(const qtaim_wfn *wfn, double *r_min)
{
    for (int32_t A = 0; A < wfn->n_atoms; ++A) {
        double amax = 0.0;
        const int32_t n_terms = wfn->ao_term_off[wfn->nao];
        for (int32_t k = 0; k < n_terms; ++k) {
            const qtaim_prim_term *p = &wfn->terms[k];
            if (fabs(p->center[0] - wfn->atom_xyz[3 * A]) < 1e-8 && fabs(p->center[1] - wfn->atom_xyz[3 * A + 1]) < 1e-8 &&
                fabs(p->center[2] - wfn->atom_xyz[3 * A + 2]) < 1e-8 && p->alpha > amax) {
                amax = p->alpha;
            }
        }
        r_min[A] = (amax > 0.0) ? QTAIM_MAD_RMIN_PER_SQRT_ALPHA / sqrt(2.0 * amax) : QTAIM_MAD_RMIN_SOURCE;
    }
}

qtaim_multipole_approx_density *qtaim_multipole_approx_density_build_wfn(qtaim_ctx *ctx, const qtaim_wfn *wfn, const qtaim_multipole_approx_density_options *options,
                                       int32_t *status_out)
{
    int32_t dummy = 0, src_status = 0;
    int64_t n_eval = 0;
    if (!status_out) status_out = &dummy;
    qtaim_mad_spec sp;
    int32_t rc = (wfn && wfn->n_atoms >= 1) ? qtaim_mad_spec_from_options(options, &sp) : QTAIM_ERR_ARG;
    if (rc != QTAIM_OK) {
        *status_out = rc;
        return NULL;
    }
    double *r_min = (double *)malloc((size_t)wfn->n_atoms * sizeof(double));
    if (!r_min) {
        *status_out = QTAIM_ERR_NOMEM;
        return NULL;
    }
    qtaim_mad_wfn_rmin(wfn, r_min);
    sp.Z = wfn->atomic_Z;
    sp.r_min = r_min;
    qtaim_density_source src;
    memset(&src, 0, sizeof(src));
    src.eval = qtaim_mad_wfn_eval;
    src.user = (void *)wfn;
    src.n_scratch = 10 * (qtaim_int)wfn->nao;
    src.n_centers = wfn->n_atoms;
    src.center_xyz = wfn->atom_xyz;
    qtaim_multipole_approx_density *c = qtaim_mad_build(ctx, &src, &sp, &n_eval, &src_status, status_out);
    free(r_min);
    return c;
}

/* ------------------------------------------------------------------------------------------------------------ *
 * The multipole-approximate-density-seeded search                                                                                        *
 * ------------------------------------------------------------------------------------------------------------ */

#define QTAIM_MAD_SCREEN      1e-4 /* seeds and box-face points where rho~ is below this multiple of the floor do not run */
#define QTAIM_MAD_ZONE_FACTOR 1.5  /* safety factor on the sampled length of the multipole approximate density's gradient error */
#define QTAIM_MAD_NBIN        360  /* decades of rho~, 1e-330 to 1e30: the length of the error is sampled per decade */
#define QTAIM_MAD_BIN0        330
#define QTAIM_MAD_MATCH_DIST  1e-3 /* a refined point and a point listed by the search are the same one within this (bohr) */
#define QTAIM_MAD_NEAR        0.5  /* a point found is a counterpart of a point of the multipole approximate density within this (bohr) */

/* Validation: the density and its gradient at points that the build did not use, on the shells between its nodes */
typedef struct qtaim_mad_valid {
    qtaim_int n;
    double   *x;    /* [3 n] */
    double   *rho;  /* exact density */
    double   *grad; /* [3 n] exact gradient */
    int32_t  *status;
    char     *oom;  /* 1 where the worker could not allocate: that point's density was not asked for */
    const qtaim_density_source *src;
} qtaim_mad_valid;

static void qtaim_mad_valid_worker(qtaim_int begin, qtaim_int end, int32_t tid, void *arg)
{
    (void)tid;
    qtaim_mad_valid *v = (qtaim_mad_valid *)arg;
    double *scratch = qtaim_cps_scratch_new(v->src);
    for (qtaim_int i = begin; i < end; ++i) {
        v->oom[i] = 0;
        if (!scratch) {
            v->status[i] = QTAIM_ERR_NOMEM;
            v->oom[i] = 1;
            continue;
        }
        double H[9];
        int32_t st = v->src->eval(v->src->user, &v->x[3 * i], 2, scratch, &v->rho[i], &v->grad[3 * i], H);
        if (st == QTAIM_OK && !(isfinite(v->rho[i]) && isfinite(v->grad[3 * i]) && isfinite(v->grad[3 * i + 1]) &&
                                isfinite(v->grad[3 * i + 2]))) {
            st = QTAIM_ERR_RANGE;
        }
        v->status[i] = st;
    }
    free(scratch);
}

static void qtaim_mad_valid_free(qtaim_mad_valid *v)
{
    free(v->x);
    free(v->rho);
    free(v->grad);
    free(v->status);
    free(v->oom);
    memset(v, 0, sizeof(*v));
}

/* One point at the geometric mean of every pair of neighboring nodes of every center, in each direction of the rule that
 * is shifted against the one of the build, along the six coordinate half-axes, and towards and away from each of the six
 * nearest other centers: the critical points of a molecule lie on its axes of symmetry and on the lines through its
 * centers (a maximum behind the end atom of a chain, the bond points between), which the shifted rule does not reach */
#define QTAIM_MAD_NEIGHBORS 6

static int32_t qtaim_mad_valid_points(const qtaim_multipole_approx_density *c, qtaim_mad_valid *v)
{
    const int32_t n_ang = c->n_angular, nat = c->n_atoms;
    const int32_t n_pair = (nat - 1 < QTAIM_MAD_NEIGHBORS) ? nat - 1 : QTAIM_MAD_NEIGHBORS;
    const int32_t n_dir = n_ang + 6 + 2 * n_pair;
    static const double axes[6][3] = {{1.0, 0.0, 0.0}, {-1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, -1.0, 0.0}, {0.0, 0.0, 1.0}, {0.0, 0.0, -1.0}};
    double *dir = (double *)malloc((size_t)(3 * n_dir) * sizeof(double));
    double *w = (double *)malloc((size_t)n_ang * sizeof(double));
    int32_t *nbr = (int32_t *)malloc((size_t)(n_pair + 1) * sizeof(int32_t)); /* not "near": a windows.h macro */
    double *nbr_d = (double *)malloc((size_t)(n_pair + 1) * sizeof(double));
    qtaim_int n = 0;
    for (int32_t A = 0; A < nat; ++A) n += (qtaim_int)(c->n_node[A] - 2) * n_dir;
    v->n = n;
    v->x = (double *)malloc((size_t)(3 * n) * sizeof(double));
    v->rho = (double *)malloc((size_t)n * sizeof(double));
    v->grad = (double *)malloc((size_t)(3 * n) * sizeof(double));
    v->status = (int32_t *)malloc((size_t)n * sizeof(int32_t));
    v->oom = (char *)calloc((size_t)n + 1, 1);
    if (!dir || !w || !nbr || !nbr_d || !v->x || !v->rho || !v->grad || !v->status || !v->oom) {
        free(dir);
        free(w);
        free(nbr);
        free(nbr_d);
        qtaim_mad_valid_free(v);
        return QTAIM_ERR_NOMEM;
    }
    qtaim_mad_angular(c->lmax, 1, dir, w);
    memcpy(dir + 3 * n_ang, axes, sizeof(axes));
    qtaim_int k = 0;
    for (int32_t A = 0; A < nat; ++A) {
        /* the nearest other centers, by distance and then by index */
        int32_t m = 0;
        for (int32_t B = 0; B < nat; ++B) {
            if (B == A) continue;
            const double d = sqrt((c->xyz[3 * B] - c->xyz[3 * A]) * (c->xyz[3 * B] - c->xyz[3 * A]) +
                                  (c->xyz[3 * B + 1] - c->xyz[3 * A + 1]) * (c->xyz[3 * B + 1] - c->xyz[3 * A + 1]) +
                                  (c->xyz[3 * B + 2] - c->xyz[3 * A + 2]) * (c->xyz[3 * B + 2] - c->xyz[3 * A + 2]));
            int32_t p = (m < n_pair) ? m : n_pair - 1;
            if (m == n_pair && d >= nbr_d[p]) continue;
            while (p > 0 && nbr_d[p - 1] > d) {
                nbr_d[p] = nbr_d[p - 1];
                nbr[p] = nbr[p - 1];
                --p;
            }
            nbr_d[p] = d;
            nbr[p] = B;
            if (m < n_pair) ++m;
        }
        for (int32_t q = 0; q < m; ++q) {
            const int32_t B = nbr[q];
            for (int i = 0; i < 3; ++i) {
                const double u = (c->xyz[3 * B + i] - c->xyz[3 * A + i]) / nbr_d[q];
                dir[3 * (n_ang + 6 + 2 * q) + i] = u;
                dir[3 * (n_ang + 6 + 2 * q + 1) + i] = -u;
            }
        }
        const double *tn = c->t + c->t_off[A];
        for (int32_t i = 1; i + 1 < c->n_node[A]; ++i) {
            const double r = pow(tn[i] * tn[i + 1], 0.25); /* sqrt(r_i r_{i+1}) with t = r^2 */
            for (int32_t j = 0; j < n_dir; ++j, ++k) {
                for (int q = 0; q < 3; ++q) v->x[3 * k + q] = c->xyz[3 * A + q] + r * dir[3 * j + q];
            }
        }
    }
    free(dir);
    free(w);
    free(nbr);
    free(nbr_d);
    return QTAIM_OK;
}

/* The danger zone: rho~ not far below the floor, and the multipole approximate density's gradient not larger than `length` times the
 * Frobenius norm of its Hessian (the length is a distance: where it holds, a zero of the gradient is within reach of
 * the multipole approximate density's own error) */
typedef struct qtaim_mad_zone {
    const qtaim_multipole_approx_density *c;
    double               rho_cut;               /* QTAIM_MAD_SCREEN times the floor */
    double               length[QTAIM_MAD_NBIN]; /* by decade of rho~: the zone length there */
} qtaim_mad_zone;

static int qtaim_mad_bin(double rho)
{
    const int b = (int)floor(log10(rho)) + QTAIM_MAD_BIN0;
    return b < 0 ? 0 : (b >= QTAIM_MAD_NBIN ? QTAIM_MAD_NBIN - 1 : b);
}

static int32_t qtaim_mad_zone_admit(void *user, const double x[3])
{
    const qtaim_mad_zone *z = (const qtaim_mad_zone *)user;
    double rho, g[3], H[9];
    qtaim_mad_eval_point(z->c, x, 2, &rho, g, H);
    /* The harmonics of degree 1 and up can take the multipole approximate density to zero or below where the density is small, so the
     * magnitude screen looks at the larger of the multipole approximate density and its spherical part; where the multipole approximate density itself is not
     * positive it says nothing about where a zero of the gradient is, and the seed runs */
    if (!(fmax(rho, qtaim_mad_eval_spherical(z->c, x)) >= z->rho_cut)) return 0;
    if (!(rho > 0.0)) return 1;
    double hn = 0.0;
    for (int i = 0; i < 9; ++i) hn += H[i] * H[i];
    return sqrt(g[0] * g[0] + g[1] * g[1] + g[2] * g[2]) <= z->length[qtaim_mad_bin(rho)] * sqrt(hn);
}

static int32_t qtaim_mad_zone_face(void *user, const double x[3])
{
    const qtaim_mad_zone *z = (const qtaim_mad_zone *)user;
    double rho;
    qtaim_mad_eval_point(z->c, x, 0, &rho, NULL, NULL);
    return fmax(rho, qtaim_mad_eval_spherical(z->c, x)) >= z->rho_cut;
}

typedef struct qtaim_mad_errors {
    double rho;                        /* sup |rho - rho~| */
    double grad;                       /* sup |grad rho - grad rho~| */
    double length;                     /* sup |grad rho - grad rho~| / ||hess rho~||_F */
    double by_bin[QTAIM_MAD_NBIN];    /* the same, by decade of rho~ */
} qtaim_mad_errors;

/* The errors on the validation sample, where rho or rho~ is not far below the floor */
static void qtaim_mad_error_stats(const qtaim_multipole_approx_density *c, const qtaim_mad_valid *v, double rho_cut, qtaim_mad_errors *e)
{
    memset(e, 0, sizeof(*e));
    for (qtaim_int i = 0; i < v->n; ++i) {
        double rho, g[3], H[9];
        qtaim_mad_eval_point(c, &v->x[3 * i], 2, &rho, g, H);
        if (!(fmax(rho, v->rho[i]) >= rho_cut)) continue;
        const double dg = sqrt((g[0] - v->grad[3 * i]) * (g[0] - v->grad[3 * i]) + (g[1] - v->grad[3 * i + 1]) * (g[1] - v->grad[3 * i + 1]) +
                               (g[2] - v->grad[3 * i + 2]) * (g[2] - v->grad[3 * i + 2]));
        double hn = 0.0;
        for (int q = 0; q < 9; ++q) hn += H[q] * H[q];
        e->rho = fmax(e->rho, fabs(rho - v->rho[i]));
        e->grad = fmax(e->grad, dg);
        if (hn > 0.0) {
            const double len = dg / sqrt(hn);
            e->length = fmax(e->length, len);
            if (rho > 0.0) {
                const int b = qtaim_mad_bin(rho);
                e->by_bin[b] = fmax(e->by_bin[b], len);
            }
        }
    }
}

/* The length by decade for the zone: the neighboring decades count, and a decade without sample takes the
 * nearest one that has one */
static void qtaim_mad_zone_lengths(const double *by_bin, double factor, double *length)
{
    for (int b = 0; b < QTAIM_MAD_NBIN; ++b) {
        double m = 0.0;
        int b_near = -1;
        for (int d = 0; d < QTAIM_MAD_NBIN && b_near < 0; ++d) {
            if (b - d >= 0 && by_bin[b - d] > 0.0) b_near = b - d;
            else if (b + d < QTAIM_MAD_NBIN && by_bin[b + d] > 0.0) b_near = b + d;
        }
        if (b_near >= 0) m = by_bin[b_near];
        for (int d = -1; d <= 1; ++d) {
            if (b + d >= 0 && b + d < QTAIM_MAD_NBIN) m = fmax(m, by_bin[b + d]);
        }
        length[b] = factor * m;
    }
}

/* ------------------------------------------------------------------------------------------------------------ *
 * Persistence pairs of the multipole approximate density's critical points                                                               *
 *                                                                                                                  *
 * The superlevel sets of rho~ grow as the level falls: a maximum is born, a bond point joins two maxima (the        *
 * younger, the lower, dies with it: a pair of dimension 0), a ring point closes a cage. Seen from below the cages  *
 * are born and a ring point joins two of them, or one and the outside (the same pairs of dimension 2). The bond    *
 * points that join nothing and the ring points that join nothing close and fill cycles (dimension 1): they are     *
 * counted, not paired. The ends of each bond point are found by following the steepest ascent from either side     *
 * along the eigenvector of its positive eigenvalue; those of a ring point by the steepest descent along its         *
 * negative one.                                                                                                    *
 * ------------------------------------------------------------------------------------------------------------ */

typedef struct qtaim_mad_pair {
    int32_t hi, lo;      /* candidates: the point of the higher value and the one of the lower */
    int32_t dim;         /* 0 or 2 */
    double  persistence;
} qtaim_mad_pair;

typedef struct qtaim_mad_graph {
    qtaim_mad_pair *pair;
    int32_t          n_pairs;
    int32_t          n_loop_bond, n_loop_ring;
    int              consistent; /* every path ended on a point of the list, and exactly one maximum is unpaired */
} qtaim_mad_graph;

/* The steepest ascent (sgn = +1) or descent (sgn = -1) of the multipole approximate density from x0 + d0 dir, in steps of at most hmax,
 * shortened near the stop points. It returns the index of the stop point within whose radius it comes, -2 when it goes
 * farther than rfar from every center or (for the descent) below rho_stop, and -1 when it stalls or runs out of steps */
static int32_t qtaim_mad_trace(const qtaim_multipole_approx_density *c, const double x0[3], const double dir[3], double sgn, double d0,
                                int32_t nstop, const double *stop_xyz, const double *stop_rad, double hmax,
                                int32_t max_steps, double rfar, double rho_stop)
{
    double x[3] = {x0[0] + d0 * dir[0], x0[1] + d0 * dir[1], x0[2] + d0 * dir[2]};
    for (int32_t it = 0; it < max_steps; ++it) {
        double dmin = 1e300;
        for (int32_t j = 0; j < nstop; ++j) {
            const double dd = sqrt((x[0] - stop_xyz[3 * j]) * (x[0] - stop_xyz[3 * j]) +
                                   (x[1] - stop_xyz[3 * j + 1]) * (x[1] - stop_xyz[3 * j + 1]) +
                                   (x[2] - stop_xyz[3 * j + 2]) * (x[2] - stop_xyz[3 * j + 2]));
            if (dd < stop_rad[j]) return j;
            dmin = fmin(dmin, dd);
        }
        double d_near = 1e300;
        for (int32_t a = 0; a < c->n_atoms; ++a) {
            const double dd = sqrt((x[0] - c->xyz[3 * a]) * (x[0] - c->xyz[3 * a]) + (x[1] - c->xyz[3 * a + 1]) * (x[1] - c->xyz[3 * a + 1]) +
                                   (x[2] - c->xyz[3 * a + 2]) * (x[2] - c->xyz[3 * a + 2]));
            d_near = fmin(d_near, dd);
        }
        if (d_near > rfar) return -2;
        double h = hmax;
        if (nstop > 0) h = fmin(h, 0.1 * dmin);
        h = fmax(h, 1e-7);
        double k[4][3], xt[3], rho, g[3];
        for (int s = 0; s < 4; ++s) {
            const double f = (s == 0) ? 0.0 : (s == 3 ? 1.0 : 0.5);
            for (int i = 0; i < 3; ++i) xt[i] = x[i] + (s == 0 ? 0.0 : f * h * k[s - 1][i]);
            qtaim_mad_eval_point(c, xt, 1, &rho, g, NULL);
            const double gn = sqrt(g[0] * g[0] + g[1] * g[1] + g[2] * g[2]);
            if (!(gn > 0.0) || !isfinite(gn)) return -1;
            if (s == 0 && sgn < 0.0 && rho < rho_stop) return -2;
            for (int i = 0; i < 3; ++i) k[s][i] = sgn * g[i] / gn;
        }
        for (int i = 0; i < 3; ++i) x[i] += h * (k[0][i] + 2.0 * k[1][i] + 2.0 * k[2][i] + k[3][i]) / 6.0;
    }
    return -1;
}

static int32_t qtaim_mad_uf_find(int32_t *parent, int32_t a)
{
    while (parent[a] != a) {
        parent[a] = parent[parent[a]];
        a = parent[a];
    }
    return a;
}

/* index order of candidates by value, descending (stable on the index) */
static int qtaim_mad_cmp_desc(const double *v, int32_t a, int32_t b)
{
    if (v[a] != v[b]) return v[a] > v[b] ? -1 : 1;
    return (a > b) - (a < b);
}

static void qtaim_mad_sort_idx(int32_t *idx, int32_t n, const double *v, int descending)
{
    /* insertion sort: the lists are short */
    for (int32_t i = 1; i < n; ++i) {
        const int32_t t = idx[i];
        int32_t j = i - 1;
        while (j >= 0 && (descending ? qtaim_mad_cmp_desc(v, idx[j], t) > 0 : qtaim_mad_cmp_desc(v, idx[j], t) < 0)) {
            idx[j + 1] = idx[j];
            --j;
        }
        idx[j + 1] = t;
    }
}

static void qtaim_mad_graph_free(qtaim_mad_graph *g)
{
    free(g->pair);
    memset(g, 0, sizeof(*g));
}

static int32_t qtaim_mad_graph_build_tree(
    const qtaim_multipole_approx_density *c, const qtaim_cp *cand, int32_t n, double rho_floor,
    qtaim_mad_graph *gr,
    int32_t **peak_cp_out, int32_t *n_peaks_out,
    int32_t **parent_peak_out, int32_t **saddle_cp_out, double **pers_out)
{
    memset(gr, 0, sizeof(*gr));
    gr->consistent = 1;
    if (peak_cp_out) *peak_cp_out = NULL;
    if (n_peaks_out) *n_peaks_out = 0;
    if (parent_peak_out) *parent_peak_out = NULL;
    if (saddle_cp_out) *saddle_cp_out = NULL;
    if (pers_out) *pers_out = NULL;
    if (n == 0) return QTAIM_OK;
    int32_t *kind[4], *ends = NULL, *parent = NULL;
    double *val = (double *)malloc((size_t)n * sizeof(double));
    double *xyz[4];
    int32_t cnt[4] = {0, 0, 0, 0};
    for (int t = 0; t < 4; ++t) {
        kind[t] = (int32_t *)malloc((size_t)n * sizeof(int32_t));
        xyz[t] = (double *)malloc((size_t)(3 * n) * sizeof(double));
    }
    ends = (int32_t *)malloc((size_t)(2 * n) * sizeof(int32_t));
    parent = (int32_t *)malloc((size_t)(n + 1) * sizeof(int32_t));
    gr->pair = (qtaim_mad_pair *)malloc((size_t)n * sizeof(qtaim_mad_pair));
    int ok = val && ends && parent && gr->pair;
    for (int t = 0; t < 4; ++t) ok = ok && kind[t] && xyz[t];
    if (!ok) {
        free(val); free(ends); free(parent);
        for (int t = 0; t < 4; ++t) { free(kind[t]); free(xyz[t]); }
        qtaim_mad_graph_free(gr);
        return QTAIM_ERR_NOMEM;
    }
    for (int32_t k = 0; k < n; ++k) {
        val[k] = cand[k].rho;
        if (cand[k].type >= 1 && cand[k].type <= 4) {
            const int t = cand[k].type - 1;
            kind[t][cnt[t]] = k;
            memcpy(&xyz[t][3 * cnt[t]], cand[k].xyz, 3 * sizeof(double));
            ++cnt[t];
        }
    }
    const int32_t nmax = cnt[0], nbcp = cnt[1], nring = cnt[2], ncage = cnt[3];
    int32_t *pk_parent = (int32_t *)malloc((size_t)(nmax > 0 ? nmax : 1) * sizeof(int32_t));
    int32_t *pk_saddle = (int32_t *)malloc((size_t)(nmax > 0 ? nmax : 1) * sizeof(int32_t));
    double  *pk_pers   = (double *)malloc((size_t)(nmax > 0 ? nmax : 1) * sizeof(double));
    double  *stop_rad  = (double *)malloc((size_t)(nmax + ncage + 1) * sizeof(double));
    if (!stop_rad || !pk_parent || !pk_saddle || !pk_pers) {
        free(pk_parent); free(pk_saddle); free(pk_pers); free(stop_rad);
        free(val); free(ends); free(parent);
        for (int t = 0; t < 4; ++t) { free(kind[t]); free(xyz[t]); }
        qtaim_mad_graph_free(gr);
        return QTAIM_ERR_NOMEM;
    }
    for (int32_t j = 0; j < nmax; ++j) {
        pk_parent[j] = -1;
        pk_saddle[j] = -1;
        pk_pers[j] = val[kind[0][j]];
    }
    /* the ends of the bond points: ascent along +-v3 */
    for (int32_t b = 0; b < nbcp; ++b) {
        double rho, g[3], H[9], e[3], V[9];
        qtaim_mad_eval_point(c, &xyz[1][3 * b], 2, &rho, g, H);
        qtaim_jacobi_sym(3, H, e, V);
        const double v[3] = {V[2], V[5], V[8]}; /* the eigenvector of the largest eigenvalue */
        for (int s = 0; s < 2; ++s) {
            double dmin = 1e300;
            for (int32_t j = 0; j < nmax; ++j) {
                const double d = sqrt(pow(xyz[0][3 * j] - xyz[1][3 * b], 2) + pow(xyz[0][3 * j + 1] - xyz[1][3 * b + 1], 2) +
                                      pow(xyz[0][3 * j + 2] - xyz[1][3 * b + 2], 2));
                stop_rad[j] = fmax(2e-3, 0.02 * d);
                dmin = fmin(dmin, d);
            }
            const double dir[3] = {(s ? -1.0 : 1.0) * v[0], (s ? -1.0 : 1.0) * v[1], (s ? -1.0 : 1.0) * v[2]};
            const int32_t r = qtaim_mad_trace(c, &xyz[1][3 * b], dir, 1.0, nmax ? fmin(2e-3, 0.2 * dmin) : 2e-3, nmax, xyz[0],
                                               stop_rad, 0.02, 20000, 1e300, -1e300);
            ends[2 * b + s] = r;
        }
    }
    /* superlevel sets: bond points by falling value; the younger of the two maxima dies */
    for (int32_t j = 0; j < nmax; ++j) parent[j] = j;
    int32_t *order = (int32_t *)malloc((size_t)(nbcp + nring + 1) * sizeof(int32_t));
    if (!order) {
        free(pk_parent); free(pk_saddle); free(pk_pers);
        free(stop_rad); free(val); free(ends); free(parent);
        for (int t = 0; t < 4; ++t) { free(kind[t]); free(xyz[t]); }
        qtaim_mad_graph_free(gr);
        return QTAIM_ERR_NOMEM;
    }
    double *bval = (double *)calloc((size_t)(nbcp + nring + 1), sizeof(double));
    if (!bval) {
        free(pk_parent); free(pk_saddle); free(pk_pers);
        free(order); free(stop_rad); free(val); free(ends); free(parent);
        for (int t = 0; t < 4; ++t) { free(kind[t]); free(xyz[t]); }
        qtaim_mad_graph_free(gr);
        return QTAIM_ERR_NOMEM;
    }
    for (int32_t b = 0; b < nbcp; ++b) { order[b] = b; bval[b] = val[kind[1][b]]; }
    qtaim_mad_sort_idx(order, nbcp, bval, 1);
    for (int32_t q = 0; q < nbcp; ++q) {
        const int32_t b = order[q];
        const int32_t a1 = ends[2 * b], a2 = ends[2 * b + 1];
        if (a1 < 0 || a2 < 0) { gr->consistent = 0; continue; }
        const int32_t r1 = qtaim_mad_uf_find(parent, a1), r2 = qtaim_mad_uf_find(parent, a2);
        if (r1 == r2) { ++gr->n_loop_bond; continue; }
        const int32_t el = (val[kind[0][r1]] >= val[kind[0][r2]]) ? r1 : r2, yo = (el == r1) ? r2 : r1;
        parent[yo] = el;
        pk_parent[yo] = el;
        pk_saddle[yo] = kind[1][b];
        pk_pers[yo] = val[kind[0][yo]] - val[kind[1][b]];
        qtaim_mad_pair *p = &gr->pair[gr->n_pairs++];
        p->hi = kind[0][yo];
        p->lo = kind[1][b];
        p->dim = 0;
        p->persistence = val[p->hi] - val[p->lo];
    }
    int32_t roots = 0;
    for (int32_t j = 0; j < nmax; ++j) roots += (qtaim_mad_uf_find(parent, j) == j);
    if (nmax > 0 && roots != 1) gr->consistent = 0;
    if (nmax == 0) gr->consistent = 0;

    /* sublevel sets: ring points by rising value; the younger (the higher) of the two cages dies, the outside never */
    const int32_t ext = ncage; /* the index of the outside among the cages */
    for (int32_t j = 0; j <= ncage; ++j) parent[j] = j;
    for (int32_t r = 0; r < nring; ++r) {
        double rho, g[3], H[9], e[3], V[9];
        qtaim_mad_eval_point(c, &xyz[2][3 * r], 2, &rho, g, H);
        qtaim_jacobi_sym(3, H, e, V);
        const double v[3] = {V[0], V[3], V[6]}; /* the eigenvector of the smallest (negative) eigenvalue */
        for (int s = 0; s < 2; ++s) {
            double dmin = 1e300;
            for (int32_t j = 0; j < ncage; ++j) {
                const double d = sqrt(pow(xyz[3][3 * j] - xyz[2][3 * r], 2) + pow(xyz[3][3 * j + 1] - xyz[2][3 * r + 1], 2) +
                                      pow(xyz[3][3 * j + 2] - xyz[2][3 * r + 2], 2));
                stop_rad[j] = fmax(2e-3, 0.02 * d);
                dmin = fmin(dmin, d);
            }
            const double dir[3] = {(s ? -1.0 : 1.0) * v[0], (s ? -1.0 : 1.0) * v[1], (s ? -1.0 : 1.0) * v[2]};
            const int32_t t = qtaim_mad_trace(c, &xyz[2][3 * r], dir, -1.0, ncage ? fmin(2e-3, 0.2 * dmin) : 2e-3, ncage,
                                               xyz[3], stop_rad, 0.05, 20000, 25.0, 1e-9 * rho);
            ends[2 * r + s] = (t == -2) ? ext : t;
        }
    }
    for (int32_t r = 0; r < nring; ++r) { order[r] = r; bval[r] = val[kind[2][r]]; }
    qtaim_mad_sort_idx(order, nring, bval, 0);
    for (int32_t q = 0; q < nring; ++q) {
        const int32_t r = order[q];
        const int32_t a1 = ends[2 * r], a2 = ends[2 * r + 1];
        if (a1 < 0 || a2 < 0) { gr->consistent = 0; continue; }
        const int32_t r1 = qtaim_mad_uf_find(parent, a1), r2 = qtaim_mad_uf_find(parent, a2);
        if (r1 == r2) { ++gr->n_loop_ring; continue; }
        /* the elder is the outside, else the lower cage */
        const int32_t yo = (r1 == ext) ? r2 : ((r2 == ext) ? r1 : (val[kind[3][r1]] <= val[kind[3][r2]] ? r2 : r1));
        const int32_t el = (yo == r1) ? r2 : r1;
        parent[yo] = el;
        qtaim_mad_pair *p = &gr->pair[gr->n_pairs++];
        p->hi = kind[2][r];
        p->lo = kind[3][yo];
        p->dim = 2;
        p->persistence = val[p->hi] - val[p->lo];
    }
    if (gr->n_loop_bond != gr->n_loop_ring) gr->consistent = 0;
    if (n_peaks_out) *n_peaks_out = nmax;
    if (peak_cp_out && nmax > 0) {
        *peak_cp_out = (int32_t *)malloc((size_t)nmax * sizeof(int32_t));
        if (*peak_cp_out) memcpy(*peak_cp_out, kind[0], (size_t)nmax * sizeof(int32_t));
    }
    if (parent_peak_out) { *parent_peak_out = pk_parent; pk_parent = NULL; }
    if (saddle_cp_out) { *saddle_cp_out = pk_saddle; pk_saddle = NULL; }
    if (pers_out) { *pers_out = pk_pers; pk_pers = NULL; }
    free(pk_parent); free(pk_saddle); free(pk_pers);
    free(bval); free(order); free(stop_rad); free(val); free(ends); free(parent);
    for (int t = 0; t < 4; ++t) { free(kind[t]); free(xyz[t]); }
    (void)rho_floor;
    return QTAIM_OK;
}

static int32_t qtaim_mad_graph_build(const qtaim_multipole_approx_density *c, const qtaim_cp *cand, int32_t n, double rho_floor,
                                      qtaim_mad_graph *gr)
{
    return qtaim_mad_graph_build_tree(c, cand, n, rho_floor, gr, NULL, NULL, NULL, NULL, NULL);
}

typedef struct qtaim_mad_refine_job {
    const qtaim_density_source *src;
    double                      rho_floor;
    const double               *lo, *hi;
    const double               *seed;  /* [3 n] */
    double                     *xyz;   /* [3 n] refined */
    int32_t                    *state; /* 1 converged, 0 not, -1 the density callback failed, QTAIM_MAD_REFINE_OOM */
    int64_t                    *n_eval;
    int32_t                    *src_status; /* the status that the callback returned, where it failed */
} qtaim_mad_refine_job;

#define QTAIM_MAD_REFINE_OOM (-2) /* the worker could not allocate: the library's own failure */

static void qtaim_mad_refine_worker(qtaim_int begin, qtaim_int end, int32_t tid, void *arg)
{
    (void)tid;
    qtaim_mad_refine_job *jb = (qtaim_mad_refine_job *)arg;
    double *scratch = qtaim_cps_scratch_new(jb->src);
    for (qtaim_int i = begin; i < end; ++i) {
        jb->n_eval[i] = 0;
        jb->src_status[i] = 0;
        if (!scratch) {
            jb->state[i] = QTAIM_MAD_REFINE_OOM;
            continue;
        }
        jb->state[i] = qtaim_cps_refine_point(jb->src, jb->rho_floor, jb->lo, jb->hi, &jb->seed[3 * i], scratch,
                                              &jb->xyz[3 * i], &jb->n_eval[i], &jb->src_status[i]);
    }
    free(scratch);
}

static int32_t qtaim_mad_source_failure(qtaim_cp_search_report *report, int32_t code)
{
    memset(report, 0, sizeof(*report));
    report->status_flags = QTAIM_CPS_SOURCE_FAILED;
    report->source_status = code;
    return (code < 0) ? code : QTAIM_ERR_ARG;
}

/* The search of the exact density alone, with its call count */
static int32_t qtaim_mad_exact_search(qtaim_ctx *ctx, const qtaim_density_source *src, const qtaim_wfn *wfn,
                                       const qtaim_cp_search_options *options, int32_t max_cps, qtaim_cp *cps_out,
                                       qtaim_cp_search_report *report, int64_t *n_eval)
{
    qtaim_cps_ext ext;
    memset(&ext, 0, sizeof(ext));
    int32_t rc = wfn ? qtaim_cps_search_wfn_ext(ctx, wfn, options, max_cps, cps_out, report, &ext)
                     : qtaim_cps_search_ext(ctx, src, options, max_cps, cps_out, report, &ext);
    *n_eval = ext.n_eval;
    return rc;
}

/* Which pairs exceed twice the error of the multipole approximate density in their own window. The window of a pair reaches from the
 * lowest density up to its higher critical value plus its persistence: where the multipole approximate density and the density are both
 * above the window their clipped values agree, so the cores do not enter. s_exact and s_cart are the density and the
 * multipole approximate density at the same ns points. */
static void qtaim_mad_guarantee(const qtaim_mad_graph *gr, const qtaim_cp *cand, const double *s_exact,
                                 const double *s_cart, qtaim_int ns, int32_t *flag, double *eps_out)
{
    for (int32_t i = 0; i < gr->n_pairs; ++i) {
        const qtaim_mad_pair *p = &gr->pair[i];
        const double cut = cand[p->hi].rho + p->persistence;
        double eps = 0.0;
        for (qtaim_int s = 0; s < ns; ++s) eps = fmax(eps, fabs(fmin(s_exact[s], cut) - fmin(s_cart[s], cut)));
        eps_out[i] = eps;
        flag[i] = (gr->consistent && p->persistence > 2.0 * eps);
    }
}

/* A critical point of the multipole approximate density has a counterpart among the points found when one of them has its type, lies within
 * QTAIM_MAD_NEAR of it (or of the point its refinement reached) and has a density within twice the window error of
 * the multipole approximate density's value there: the pair of the density that the stability theorem promises is made of two such points */
static int qtaim_mad_counterpart(const qtaim_cp *cp, const double *ref_xyz, int refined, const qtaim_cp *found,
                                  int32_t n_found, double eps)
{
    for (int32_t j = 0; j < n_found; ++j) {
        if (found[j].type != cp->type) continue;
        if (fabs(found[j].rho - cp->rho) > 2.0 * eps) continue;
        double d2 = 0.0, d2r = 1e300;
        for (int q = 0; q < 3; ++q) d2 += (found[j].xyz[q] - cp->xyz[q]) * (found[j].xyz[q] - cp->xyz[q]);
        if (refined) {
            d2r = 0.0;
            for (int q = 0; q < 3; ++q) d2r += (found[j].xyz[q] - ref_xyz[q]) * (found[j].xyz[q] - ref_xyz[q]);
        }
        if (d2 <= QTAIM_MAD_NEAR * QTAIM_MAD_NEAR || d2r <= QTAIM_MAD_NEAR * QTAIM_MAD_NEAR) return 1;
    }
    return 0;
}

static void qtaim_mad_search_free(void **p, int n)
{
    for (int i = 0; i < n; ++i) free(p[i]);
}

static int32_t qtaim_mad_search_with_approx(qtaim_ctx *ctx, const qtaim_density_source *source, const qtaim_wfn *wfn,
                                              const qtaim_multipole_approx_density *existing_c, const qtaim_cp_search_options *options,
                                              const qtaim_multipole_approx_density_options *copts, int32_t max_cps, qtaim_cp *cps_out,
                                              qtaim_cp_search_report *report, qtaim_multipole_approx_density_report *crep_out)
{
    qtaim_multipole_approx_density_report crep;
    memset(&crep, 0, sizeof(crep));
    int32_t rc = QTAIM_OK, result = QTAIM_OK;
    if (!report || max_cps < 0 || (max_cps > 0 && !cps_out)) return QTAIM_ERR_ARG;
    /* the arguments the exact search checks, checked once for both */
    if (wfn ? (wfn->n_atoms < 1) : (qtaim_mad_check_source(source) != QTAIM_OK)) return QTAIM_ERR_ARG;
    if (!copts && !existing_c) {
        rc = qtaim_mad_exact_search(ctx, source, wfn, options, max_cps, cps_out, report, &crep.n_eval_fallback);
        crep.n_eval_total = crep.n_eval_fallback;
        if (crep_out) *crep_out = crep;
        return rc;
    }
    /* the options of the search that the multipole approximate density shares: the floor and the box */
    const double rho_floor = (options && options->rho_floor > 0.0) ? options->rho_floor : QTAIM_MAD_RHO_FLOOR;
    const double margin = (options && options->box_margin > 0.0) ? options->box_margin : QTAIM_MAD_BOX_MARGIN;
    if (!isfinite(rho_floor) || !isfinite(margin)) return QTAIM_ERR_ARG;

    qtaim_mad_spec sp;
    memset(&sp, 0, sizeof(sp));
    if (!existing_c) {
        rc = qtaim_mad_spec_from_options(copts, &sp);
        if (rc != QTAIM_OK) return rc;
        sp.rho_floor = rho_floor;
        sp.margin = margin;
    }

    qtaim_density_source wsrc;
    const qtaim_density_source *src = source;
    double *r_min = NULL;
    if (wfn) {
        memset(&wsrc, 0, sizeof(wsrc));
        wsrc.eval = qtaim_mad_wfn_eval;
        wsrc.user = (void *)wfn;
        wsrc.n_scratch = 10 * (qtaim_int)wfn->nao;
        wsrc.n_centers = wfn->n_atoms;
        wsrc.center_xyz = wfn->atom_xyz;
        wsrc.n_mirror_planes = wfn->n_mirror_planes;
        wsrc.mirror_point = wfn->mirror_cbar;
        wsrc.mirror_normals = &wfn->mirror_normals[0][0];
        src = &wsrc;
        if (!existing_c) {
            r_min = (double *)malloc((size_t)wfn->n_atoms * sizeof(double));
            if (!r_min) return QTAIM_ERR_NOMEM;
            qtaim_mad_wfn_rmin(wfn, r_min);
            sp.Z = wfn->atomic_Z;
            sp.r_min = r_min;
        }
    }

    int64_t n_eval_build = 0;
    int32_t src_status = 0, bst = QTAIM_OK;
    int own_c = (existing_c == NULL);
    qtaim_multipole_approx_density *c = own_c ? qtaim_mad_build(ctx, src, &sp, &n_eval_build, &src_status, &bst)
                             : (qtaim_multipole_approx_density *)existing_c;
    free(r_min);
    if (!c) {
        crep.n_eval_build = n_eval_build;
        crep.n_eval_total = n_eval_build;
        if (src_status != 0) {
            if (crep_out) *crep_out = crep;
            return qtaim_mad_source_failure(report, src_status);
        }
        if (bst == QTAIM_ERR_NOMEM) return bst;
        crep.fallback = 1;
        crep.fallback_reason = QTAIM_MULTIPOLE_APPROX_DENSITY_FALLBACK_BUILD;
        rc = qtaim_mad_exact_search(ctx, source, wfn, options, max_cps, cps_out, report, &crep.n_eval_fallback);
        crep.n_eval_total = crep.n_eval_build + crep.n_eval_fallback;
        if (crep_out) *crep_out = crep;
        return rc;
    }
    crep.lmax = c->lmax;
    crep.n_eval_build = n_eval_build;

    double box_lo[3], box_hi[3];
    for (int i = 0; i < 3; ++i) {
        double lo = src->center_xyz[i], hi = src->center_xyz[i];
        for (int32_t a = 1; a < src->n_centers; ++a) {
            lo = fmin(lo, src->center_xyz[3 * a + i]);
            hi = fmax(hi, src->center_xyz[3 * a + i]);
        }
        box_lo[i] = lo - margin;
        box_hi[i] = hi + margin;
    }

    /* everything allocated below is released at the end */
    qtaim_mad_valid val;
    memset(&val, 0, sizeof(val));
    val.src = src;
    qtaim_cp *cand = NULL, *zcps = NULL;
    double *seed = NULL, *ref = NULL, *extra = NULL, *s_exact = NULL, *s_cart = NULL, *vcart = NULL, *geps = NULL;
    int32_t *rst = NULL, *rsrc = NULL, *gflag = NULL;
    int64_t *rev = NULL;
    qtaim_mad_zone *zone = NULL;
    qtaim_mad_graph gr;
    memset(&gr, 0, sizeof(gr));
    qtaim_cp_search_report crp, zrep;
    memset(&crp, 0, sizeof(crp));
    memset(&zrep, 0, sizeof(zrep));
    int32_t n_cand = 0, n_ref = 0, zcap = 0, cap = 256, n_zfound = 0;
    double rho_cut = QTAIM_MAD_SCREEN * rho_floor, cp_len = 0.0, cp_grad = 0.0, minp = 0.0;
    qtaim_mad_errors *err = NULL;
    qtaim_density_source csrc;

    /* 1. the error of the multipole approximate density, at points the build did not use */
    rc = qtaim_mad_valid_points(c, &val);
    if (rc != QTAIM_OK) goto cleanup;
    qtaim_parallel_for(ctx, val.n, qtaim_mad_valid_worker, &val);
    for (qtaim_int i = 0; i < val.n; ++i) crep.n_eval_validation += val.oom[i] ? 0 : 1; /* the calls that were made */
    for (qtaim_int i = 0; i < val.n; ++i) {
        if (val.oom[i]) {
            rc = QTAIM_ERR_NOMEM;
            goto cleanup;
        }
        if (val.status[i] != QTAIM_OK) {
            rc = qtaim_mad_source_failure(report, val.status[i]);
            goto cleanup;
        }
    }
    err = (qtaim_mad_errors *)malloc(sizeof(qtaim_mad_errors));
    zone = (qtaim_mad_zone *)malloc(sizeof(qtaim_mad_zone));
    vcart = (double *)malloc((size_t)(val.n + 1) * sizeof(double));
    if (!err || !zone || !vcart) {
        rc = QTAIM_ERR_NOMEM;
        goto cleanup;
    }
    qtaim_mad_error_stats(c, &val, rho_cut, err);
    for (qtaim_int i = 0; i < val.n; ++i) qtaim_mad_eval_point(c, &val.x[3 * i], 0, &vcart[i], NULL, NULL);
    crep.error_rho = err->rho;
    crep.error_grad = err->grad;
    crep.error_length = err->length;

    /* 2. the critical points of the multipole approximate density: the same search, on the multipole approximate density */
    qtaim_multipole_approx_density_as_source(c, &csrc);
    for (;;) {
        qtaim_cp *p = (qtaim_cp *)realloc(cand, (size_t)cap * sizeof(qtaim_cp));
        if (!p) { rc = QTAIM_ERR_NOMEM; goto cleanup; }
        cand = p;
        rc = qtaim_search_critical_points_source(ctx, &csrc, options, cap, cand, &crp);
        if (rc == QTAIM_ERR_RANGE && crp.n_found > cap) { cap = crp.n_found + 16; continue; }
        break;
    }
    if (rc == QTAIM_ERR_NOMEM) goto cleanup;
    /* a multipole approximate density that gives a value that is not finite has failed to be a multipole approximate density: that is no result of its search */
    if ((crp.status_flags & QTAIM_CPS_SOURCE_FAILED) || !(rc == QTAIM_OK || rc == QTAIM_ERR_CONVERGE || rc == QTAIM_ERR_RANGE)) {
        crep.fallback = 1;
        crep.fallback_reason = QTAIM_MULTIPOLE_APPROX_DENSITY_FALLBACK_BUILD;
        rc = QTAIM_OK;
        goto fallback;
    }
    n_cand = crp.n_written;
    crep.n_candidates = n_cand;

    /* 3. each candidate, refined on the density */
    seed = (double *)malloc((size_t)(3 * (n_cand + 1)) * sizeof(double));
    ref = (double *)malloc((size_t)(3 * (n_cand + 1)) * sizeof(double));
    rst = (int32_t *)malloc((size_t)(n_cand + 1) * sizeof(int32_t));
    rev = (int64_t *)malloc((size_t)(n_cand + 1) * sizeof(int64_t));
    rsrc = (int32_t *)malloc((size_t)(n_cand + 1) * sizeof(int32_t));
    if (!seed || !ref || !rst || !rev || !rsrc) { rc = QTAIM_ERR_NOMEM; goto cleanup; }
    for (int32_t k = 0; k < n_cand; ++k) memcpy(&seed[3 * k], cand[k].xyz, 3 * sizeof(double));
    {
        qtaim_mad_refine_job rj;
        rj.src = src; rj.rho_floor = rho_floor; rj.lo = box_lo; rj.hi = box_hi; rj.seed = seed; rj.xyz = ref;
        rj.state = rst; rj.n_eval = rev; rj.src_status = rsrc;
        qtaim_parallel_for(ctx, n_cand, qtaim_mad_refine_worker, &rj);
    }
    /* every call that was made, whether or not a candidate before it failed (the workers have all finished) */
    for (int32_t k = 0; k < n_cand; ++k) crep.n_eval_refine += rev[k];
    for (int32_t k = 0; k < n_cand; ++k) {
        if (rst[k] == QTAIM_MAD_REFINE_OOM) {
            rc = QTAIM_ERR_NOMEM;
            goto cleanup;
        }
        if (rst[k] < 0) {
            rc = qtaim_mad_source_failure(report, rsrc[k]);
            goto cleanup;
        }
        if (rst[k] == 1) ++n_ref;
    }
    crep.n_candidates_refined = n_ref;

    /* 4. the multipole approximate density's persistence pairs */
    rc = qtaim_mad_graph_build(c, cand, n_cand, rho_floor, &gr);
    if (rc != QTAIM_OK) goto cleanup;
    crep.n_pairs = gr.n_pairs;
    crep.n_loops = gr.n_loop_bond;
    crep.multipole_approx_consistent = (gr.consistent && crp.euler == 1 && crp.n_degenerate == 0 && gr.n_loop_bond == gr.n_loop_ring);
    gr.consistent = crep.multipole_approx_consistent;

    /* 5. the length of the danger zone, by decade of rho~: the error on the sample and at the refined points, where
     * the multipole approximate density's gradient is the error of the multipole approximate density's gradient */
    for (int32_t k = 0; k < n_cand; ++k) {
        if (rst[k] != 1) continue;
        double rho, g[3], H[9];
        qtaim_mad_eval_point(c, &ref[3 * k], 2, &rho, g, H);
        double hn = 0.0;
        for (int q = 0; q < 9; ++q) hn += H[q] * H[q];
        const double gn = sqrt(g[0] * g[0] + g[1] * g[1] + g[2] * g[2]);
        cp_grad = fmax(cp_grad, gn);
        if (hn > 0.0) {
            const double len = gn / sqrt(hn);
            cp_len = fmax(cp_len, len);
            if (rho > 0.0) err->by_bin[qtaim_mad_bin(rho)] = fmax(err->by_bin[qtaim_mad_bin(rho)], len);
        }
    }
    crep.max_point_gradient = cp_grad;
    zone->c = c;
    zone->rho_cut = rho_cut;
    qtaim_mad_zone_lengths(err->by_bin, QTAIM_MAD_ZONE_FACTOR, zone->length);
    crep.zone_length = QTAIM_MAD_ZONE_FACTOR * fmax(err->length, cp_len);

    /* 6. the search of the danger zone, with the refined points as extra seeds */
    {
        const int32_t n_user = src->n_extra_seeds;
        extra = (double *)malloc((size_t)(3 * (n_user + n_ref + 1)) * sizeof(double));
        if (!extra) { rc = QTAIM_ERR_NOMEM; goto cleanup; }
        if (n_user > 0) memcpy(extra, src->extra_seed_xyz, (size_t)(3 * n_user) * sizeof(double));
        int32_t m = 0;
        for (int32_t k = 0; k < n_cand; ++k) {
            if (rst[k] == 1) memcpy(&extra[3 * (n_user + m++)], &ref[3 * k], 3 * sizeof(double));
        }
        qtaim_density_source zsrc = *src;
        zsrc.n_extra_seeds = n_user + n_ref;
        zsrc.extra_seed_xyz = extra;
        zcap = (max_cps > 2 * n_cand + 64) ? max_cps : 2 * n_cand + 64;
        for (;;) {
            qtaim_cps_ext ext;
            memset(&ext, 0, sizeof(ext));
            ext.admit = qtaim_mad_zone_admit;
            ext.admit_user = zone;
            ext.screen_face = qtaim_mad_zone_face;
            ext.screen_user = zone;
            ext.stop_on_sum = 1; /* the fallback looks for the missing points; this attempt need not */
            qtaim_cp *p = (qtaim_cp *)realloc(zcps, (size_t)(zcap + 1) * sizeof(qtaim_cp));
            if (!p) { rc = QTAIM_ERR_NOMEM; goto cleanup; }
            zcps = p;
            rc = qtaim_cps_search_ext(ctx, &zsrc, options, zcap, zcps, &zrep, &ext);
            crep.n_eval_zone += ext.n_eval;
            crep.n_seeds_refused += ext.n_seed_refused;
            crep.n_face_points_refused += ext.n_face_refused;
            if (rc == QTAIM_ERR_RANGE && zrep.n_found > zcap) { zcap = zrep.n_found + 16; continue; }
            break;
        }
    }
    if (rc != QTAIM_OK && rc != QTAIM_ERR_RANGE && rc != QTAIM_ERR_CONVERGE) {
        /* an allocation or density failure: nothing to fall back on */
        *report = zrep;
        goto cleanup;
    }
    rc = QTAIM_OK;
    n_zfound = zrep.n_written;

    /* 7. which points came from the candidates, which from the zone search */
    for (int32_t j = 0; j < n_zfound; ++j) {
        int from_candidate = 0;
        for (int32_t k = 0; k < n_cand && !from_candidate; ++k) {
            if (rst[k] != 1) continue;
            const double dx = zcps[j].xyz[0] - ref[3 * k], dy = zcps[j].xyz[1] - ref[3 * k + 1];
            const double dz = zcps[j].xyz[2] - ref[3 * k + 2];
            from_candidate = (dx * dx + dy * dy + dz * dz < QTAIM_MAD_MATCH_DIST * QTAIM_MAD_MATCH_DIST);
        }
        if (!from_candidate) ++crep.n_zone_found;
    }

    /* 8. the guaranteed pairs: the error of the multipole approximate density on the validation sample and at the points found */
    if (gr.n_pairs > 0) {
        gflag = (int32_t *)malloc((size_t)gr.n_pairs * sizeof(int32_t));
        geps = (double *)malloc((size_t)gr.n_pairs * sizeof(double));
        s_exact = (double *)malloc((size_t)(val.n + n_zfound + 1) * sizeof(double));
        s_cart = (double *)malloc((size_t)(val.n + n_zfound + 1) * sizeof(double));
        if (!gflag || !geps || !s_exact || !s_cart) { rc = QTAIM_ERR_NOMEM; goto cleanup; }
        for (qtaim_int i = 0; i < val.n; ++i) { s_exact[i] = val.rho[i]; s_cart[i] = vcart[i]; }
        for (int32_t j = 0; j < n_zfound; ++j) {
            s_exact[val.n + j] = zcps[j].rho;
            qtaim_mad_eval_point(c, zcps[j].xyz, 0, &s_cart[val.n + j], NULL, NULL);
        }
        qtaim_mad_guarantee(&gr, cand, s_exact, s_cart, val.n + n_zfound, gflag, geps);
        for (int32_t i = 0; i < gr.n_pairs; ++i) {
            if (!gflag[i]) continue;
            ++crep.n_pairs_guaranteed;
            if (crep.n_pairs_guaranteed == 1 || gr.pair[i].persistence < minp) minp = gr.pair[i].persistence;
            const int32_t hi = gr.pair[i].hi, lo = gr.pair[i].lo;
            if (qtaim_mad_counterpart(&cand[hi], &ref[3 * hi], rst[hi] == 1, zcps, n_zfound, geps[i]) &&
                qtaim_mad_counterpart(&cand[lo], &ref[3 * lo], rst[lo] == 1, zcps, n_zfound, geps[i])) {
                ++crep.n_pairs_matched;
            }
        }
        crep.min_pair_persistence = minp;
    }

    /* 9. the checks, on every point found (the list is cut off at max_cps only afterwards) */
    if (zrep.euler != 1) {
        crep.fallback = 1;
        crep.fallback_reason = QTAIM_MULTIPOLE_APPROX_DENSITY_FALLBACK_SUM;
    } else if (crep.n_pairs_matched < crep.n_pairs_guaranteed) {
        crep.fallback = 1;
        crep.fallback_reason = QTAIM_MULTIPOLE_APPROX_DENSITY_FALLBACK_PAIR;
    }
    if (!crep.fallback) {
        /* the report of the exact search of the points returned: written for max_cps as that search writes it */
        zrep.n_written = (zrep.n_found < max_cps) ? zrep.n_found : max_cps;
        for (int32_t j = 0; j < zrep.n_written; ++j) cps_out[j] = zcps[j];
        if (zrep.n_written < zrep.n_found) zrep.status_flags |= QTAIM_CPS_TRUNCATED;
        *report = zrep;
        crep.used = 1;
        result = (zrep.status_flags & QTAIM_CPS_TRUNCATED) ? QTAIM_ERR_RANGE : QTAIM_OK;
        goto cleanup;
    }

fallback:
    result = qtaim_mad_exact_search(ctx, source, wfn, options, max_cps, cps_out, report, &crep.n_eval_fallback);
    crep.used = 0;
    crep.n_zone_found = 0;
    goto finish;

cleanup:
    if (rc != QTAIM_OK) result = rc;
finish:
    crep.n_eval_total = crep.n_eval_build + crep.n_eval_validation + crep.n_eval_refine + crep.n_eval_zone + crep.n_eval_fallback;
    {
        void *bufs[] = {cand, zcps, seed, ref, extra, s_exact, s_cart, vcart, geps, rst, rsrc, gflag, rev, zone, err};
        qtaim_mad_search_free(bufs, (int)(sizeof(bufs) / sizeof(bufs[0])));
    }
    qtaim_mad_valid_free(&val);
    qtaim_mad_graph_free(&gr);
    if (own_c) qtaim_multipole_approx_density_destroy(c);
    if (crep_out) *crep_out = crep;
    return result;
}

static int32_t qtaim_mad_search(qtaim_ctx *ctx, const qtaim_density_source *source, const qtaim_wfn *wfn,
                                 const qtaim_cp_search_options *options, const qtaim_multipole_approx_density_options *copts,
                                 int32_t max_cps, qtaim_cp *cps_out, qtaim_cp_search_report *report,
                                 qtaim_multipole_approx_density_report *crep_out)
{
    return qtaim_mad_search_with_approx(ctx, source, wfn, NULL, options, copts, max_cps, cps_out, report, crep_out);
}

QTAIM_INTERNAL int32_t qtaim_multipole_approx_density_search_guide(qtaim_ctx *ctx, const qtaim_density_source *source,
                                                  const qtaim_density_source *guide,
                                                  const qtaim_cp_search_options *options, int32_t max_cps,
                                                  qtaim_cp *cps_out, qtaim_cp_search_report *report)
{
    if (!source || !guide || guide->eval != qtaim_mad_source_eval || !guide->user) return QTAIM_ERR_UNSUPPORTED;
    const qtaim_multipole_approx_density *c = (const qtaim_multipole_approx_density *)guide->user;
    if (qtaim_mad_check_source(source) != QTAIM_OK || c->n_atoms != source->n_centers) return QTAIM_ERR_UNSUPPORTED;
    for (int32_t i = 0; i < 3 * c->n_atoms; ++i) {
        if (!(fabs(c->xyz[i] - source->center_xyz[i]) <= 1e-12)) return QTAIM_ERR_UNSUPPORTED;
    }
    return qtaim_mad_search_with_approx(ctx, source, NULL, c, options, NULL, max_cps, cps_out, report, NULL);
}

int32_t qtaim_search_critical_points_multipole_approx_density_source(qtaim_ctx *ctx, const qtaim_density_source *source,
                                                    const qtaim_cp_search_options *options,
                                                    const qtaim_multipole_approx_density_options *approx_options, int32_t max_cps,
                                                    qtaim_cp *cps_out, qtaim_cp_search_report *report,
                                                    qtaim_multipole_approx_density_report *approx_report)
{
    return qtaim_mad_search(ctx, source, NULL, options, approx_options, max_cps, cps_out, report, approx_report);
}

int32_t qtaim_search_critical_points_multipole_approx_density(qtaim_ctx *ctx, const qtaim_wfn *wfn, const qtaim_cp_search_options *options,
                                             const qtaim_multipole_approx_density_options *approx_options, int32_t max_cps,
                                             qtaim_cp *cps_out, qtaim_cp_search_report *report,
                                             qtaim_multipole_approx_density_report *approx_report)
{
    return qtaim_mad_search(ctx, NULL, wfn, options, approx_options, max_cps, cps_out, report, approx_report);
}

/* ------------------------------------------------------------------------------------------------------------ *
 * Persistence superbasins & multipole-multipole pair operator <Omega_A | Op | Omega_B>                              *
 * ------------------------------------------------------------------------------------------------------------ */

static int32_t qtaim_pers_ascend_to_peak(
    const qtaim_density_source *src, double *scratch,
    const double x0[3], const double dir[3], double d0,
    int32_t nmax, const double *pk_xyz, const double *stop_rad)
{
    double x[3] = {x0[0] + d0 * dir[0], x0[1] + d0 * dir[1], x0[2] + d0 * dir[2]};
    for (int step = 0; step < 20000; ++step) {
        double dmin = 1e300;
        for (int32_t j = 0; j < nmax; ++j) {
            double dx = pk_xyz[3 * j + 0] - x[0];
            double dy = pk_xyz[3 * j + 1] - x[1];
            double dz = pk_xyz[3 * j + 2] - x[2];
            double d = sqrt(dx * dx + dy * dy + dz * dz);
            if (d <= stop_rad[j]) return j;
            if (d < dmin) dmin = d;
        }
        double rho = 0.0, g[3] = {0.0, 0.0, 0.0};
        if (src->eval(src->user, x, 1, scratch, &rho, g, NULL) != QTAIM_OK) return -1;
        double gn = sqrt(g[0] * g[0] + g[1] * g[1] + g[2] * g[2]);
        if (!(gn > 0.0) || !isfinite(gn)) return -1;
        double h = (dmin >= 0.08) ? fmin(0.15, 0.12 * dmin) : fmax(1e-4, 0.25 * dmin);
        double xmid[3] = {
            x[0] + 0.5 * h * g[0] / gn,
            x[1] + 0.5 * h * g[1] / gn,
            x[2] + 0.5 * h * g[2] / gn
        };
        double r2 = 0.0, g2[3] = {0.0, 0.0, 0.0};
        if (src->eval(src->user, xmid, 1, scratch, &r2, g2, NULL) != QTAIM_OK) {
            x[0] += h * g[0] / gn; x[1] += h * g[1] / gn; x[2] += h * g[2] / gn;
            continue;
        }
        double gn2 = sqrt(g2[0] * g2[0] + g2[1] * g2[1] + g2[2] * g2[2]);
        if (gn2 > 0.0 && isfinite(gn2)) {
            x[0] += h * g2[0] / gn2; x[1] += h * g2[1] / gn2; x[2] += h * g2[2] / gn2;
        } else {
            x[0] += h * g[0] / gn; x[1] += h * g[1] / gn; x[2] += h * g[2] / gn;
        }
    }
    return -1;
}

typedef struct qtaim_pers_job {
    const qtaim_density_source *src;
    const qtaim_cp             *cps;
    const int32_t              *bcp_cp;
    const double               *pk_xyz;
    int32_t                     nmax;
    size_t                      n_scr;
    double                     *scratch;
    int32_t                    *ends;
    int32_t                    *bcp_ok;
} qtaim_pers_job;

static void qtaim_pers_worker(qtaim_int begin, qtaim_int end, int32_t tid, void *arg)
{
    const qtaim_pers_job *jb = (const qtaim_pers_job *)arg;
    double *scr = jb->scratch + (size_t)tid * jb->n_scr;
    double stop_rad_buf[1024];
    double *stop_rad = (jb->nmax <= 1024) ? stop_rad_buf : (double *)malloc((size_t)jb->nmax * sizeof(double));
    if (!stop_rad) return;
    for (qtaim_int b = begin; b < end; ++b) {
        const qtaim_cp *bc = &jb->cps[jb->bcp_cp[b]];
        double rho_b = 0.0, g_b[3] = {0.0, 0.0, 0.0}, H_b[9] = {0.0}, e[3], V[9];
        if (jb->src->eval(jb->src->user, bc->xyz, 2, scr, &rho_b, g_b, H_b) != QTAIM_OK) {
            jb->ends[2 * b] = jb->ends[2 * b + 1] = -1;
            jb->bcp_ok[b] = 0;
            continue;
        }
        qtaim_jacobi_sym(3, H_b, e, V);
        const double v[3] = {V[2], V[5], V[8]};
        double dmin = 1e300;
        for (int32_t j = 0; j < jb->nmax; ++j) {
            double dx = jb->pk_xyz[3 * j + 0] - bc->xyz[0];
            double dy = jb->pk_xyz[3 * j + 1] - bc->xyz[1];
            double dz = jb->pk_xyz[3 * j + 2] - bc->xyz[2];
            double d = sqrt(dx * dx + dy * dy + dz * dz);
            stop_rad[j] = fmax(2e-3, 0.02 * d);
            if (d < dmin) dmin = d;
        }
        double d0 = fmin(2e-3, 0.1 * dmin);
        jb->bcp_ok[b] = 1;
        for (int s = 0; s < 2; ++s) {
            const double dir[3] = {(s ? -1.0 : 1.0) * v[0], (s ? -1.0 : 1.0) * v[1], (s ? -1.0 : 1.0) * v[2]};
            jb->ends[2 * b + s] = qtaim_pers_ascend_to_peak(jb->src, scr, bc->xyz, dir, d0, jb->nmax, jb->pk_xyz, stop_rad);
        }
    }
    if (stop_rad != stop_rad_buf) free(stop_rad);
}

int32_t qtaim_persistence_superbasins(
    qtaim_ctx *ctx,
    const qtaim_density_source *source,
    const qtaim_multipole_approx_density *approx_density,
    const qtaim_multipole_approx_density_options *approx_options,
    const qtaim_cp_search_options *cp_options,
    int32_t n_cps,
    const qtaim_cp *cps,
    double persistence_tol,
    double atom_capture_bohr,
    int32_t max_peaks,
    qtaim_persistence_peak *peaks_out,
    qtaim_persistence_report *report_out)
{
    if (!report_out || max_peaks < 0 || (max_peaks > 0 && !peaks_out) ||
        !isfinite(persistence_tol) || persistence_tol < 0.0 ||
        !isfinite(atom_capture_bohr) || (n_cps < 0) || (n_cps > 0 && !cps) ||
        (!approx_density && qtaim_mad_check_source(source) != QTAIM_OK)) {
        return QTAIM_ERR_ARG;
    }
    memset(report_out, 0, sizeof(*report_out));
    report_out->persistence_tol = persistence_tol;
    report_out->atom_capture_bohr = atom_capture_bohr;

    int32_t rc = QTAIM_OK;
    qtaim_multipole_approx_density *own_c = NULL;
    const qtaim_multipole_approx_density *use_c = approx_density;
    if (!use_c && !source) return QTAIM_ERR_ARG;
    if (!use_c && ( !cps || n_cps == 0 )) {
        qtaim_multipole_approx_density_options def_co = {2, 0, 0.0, 0.0, 0.0};
        own_c = qtaim_multipole_approx_density_build_source(ctx, source, approx_options ? approx_options : &def_co, &rc);
        if (!own_c) return rc;
        use_c = own_c;
    }

    qtaim_density_source csrc;
    memset(&csrc, 0, sizeof(csrc));
    if (use_c) qtaim_multipole_approx_density_as_source(use_c, &csrc);
    const qtaim_density_source *trace_src = source ? source : &csrc;

    qtaim_cp *own_cps = NULL;
    const qtaim_cp *use_cps = cps;
    int32_t use_n_cps = n_cps;
    if (!use_cps || use_n_cps == 0) {
        int32_t cap_cp = trace_src->n_centers * 16 + 128;
        own_cps = (qtaim_cp *)malloc((size_t)cap_cp * sizeof(qtaim_cp));
        if (!own_cps) { if (own_c) qtaim_multipole_approx_density_destroy(own_c); return QTAIM_ERR_NOMEM; }
        qtaim_cp_search_report crep;
        memset(&crep, 0, sizeof(crep));
        if (source && use_c) {
            rc = qtaim_multipole_approx_density_search_guide(ctx, source, &csrc, cp_options, cap_cp, own_cps, &crep);
            if (rc == QTAIM_ERR_UNSUPPORTED) {
                rc = qtaim_search_critical_points_source(ctx, source, cp_options, cap_cp, own_cps, &crep);
            }
        } else {
            rc = qtaim_search_critical_points_source(ctx, trace_src, cp_options, cap_cp, own_cps, &crep);
        }
        if (rc != QTAIM_OK && rc != QTAIM_ERR_CONVERGE && rc != QTAIM_ERR_RANGE) {
            free(own_cps);
            if (own_c) qtaim_multipole_approx_density_destroy(own_c);
            return rc;
        }
        use_cps = own_cps;
        use_n_cps = crep.n_written;
    }

    int32_t nmax = 0, nbcp = 0;
    for (int32_t k = 0; k < use_n_cps; ++k) {
        if (use_cps[k].type == QTAIM_CP_ATTRACTOR) ++nmax;
        else if (use_cps[k].type == QTAIM_CP_BOND) ++nbcp;
    }
    report_out->n_peaks = nmax;
    if (nmax == 0) {
        free(own_cps); if (own_c) qtaim_multipole_approx_density_destroy(own_c);
        return QTAIM_OK;
    }

    int32_t *pk_cp = (int32_t *)malloc((size_t)nmax * sizeof(int32_t));
    int32_t *bcp_cp = (int32_t *)malloc((size_t)(nbcp > 0 ? nbcp : 1) * sizeof(int32_t));
    int32_t *pk_parent = (int32_t *)malloc((size_t)nmax * sizeof(int32_t));
    int32_t *pk_saddle = (int32_t *)malloc((size_t)nmax * sizeof(int32_t));
    int32_t *uf = (int32_t *)malloc((size_t)nmax * sizeof(int32_t));
    int32_t *order = (int32_t *)malloc((size_t)(nbcp > 0 ? nbcp : 1) * sizeof(int32_t));
    double *pk_pers = (double *)malloc((size_t)nmax * sizeof(double));
    double *pk_xyz = (double *)malloc((size_t)(3 * nmax) * sizeof(double));
    double *stop_rad = (double *)malloc((size_t)nmax * sizeof(double));
    double *bval = (double *)malloc((size_t)(nbcp > 0 ? nbcp : 1) * sizeof(double));
    int32_t *ends = (int32_t *)malloc((size_t)(2 * (nbcp > 0 ? nbcp : 1)) * sizeof(int32_t));
    double *scratch = (double *)malloc((size_t)(trace_src->n_scratch > 0 ? trace_src->n_scratch : 1) * sizeof(double));
    if (!pk_cp || !bcp_cp || !pk_parent || !pk_saddle || !uf || !order ||
        !pk_pers || !pk_xyz || !stop_rad || !bval || !ends || !scratch) {
        free(pk_cp); free(bcp_cp); free(pk_parent); free(pk_saddle); free(uf); free(order);
        free(pk_pers); free(pk_xyz); free(stop_rad); free(bval); free(ends); free(scratch);
        free(own_cps); if (own_c) qtaim_multipole_approx_density_destroy(own_c);
        return QTAIM_ERR_NOMEM;
    }

    int32_t ip = 0, ib = 0;
    for (int32_t k = 0; k < use_n_cps; ++k) {
        if (use_cps[k].type == QTAIM_CP_ATTRACTOR) {
            pk_cp[ip] = k;
            memcpy(&pk_xyz[3 * ip], use_cps[k].xyz, 3 * sizeof(double));
            pk_parent[ip] = -1;
            pk_saddle[ip] = -1;
            pk_pers[ip] = use_cps[k].rho;
            uf[ip] = ip;
            ++ip;
        } else if (use_cps[k].type == QTAIM_CP_BOND) {
            bcp_cp[ib] = k;
            order[ib] = ib;
            bval[ib] = use_cps[k].rho;
            ++ib;
        }
    }

    int consistent = 1;
    if (nbcp > 0) {
        const int32_t n_thr = (ctx && qtaim_ctx_num_threads(ctx) > 1) ? qtaim_ctx_num_threads(ctx) : 1;
        const size_t n_scr = (size_t)(trace_src->n_scratch > 0 ? trace_src->n_scratch : 1);
        double *par_scr = (double *)malloc((size_t)n_thr * n_scr * sizeof(double));
        int32_t *bcp_ok = (int32_t *)calloc((size_t)nbcp, sizeof(int32_t));
        if (!par_scr || !bcp_ok) {
            free(par_scr); free(bcp_ok);
            free(pk_cp); free(bcp_cp); free(pk_parent); free(pk_saddle); free(uf); free(order);
            free(pk_pers); free(pk_xyz); free(stop_rad); free(bval); free(ends); free(scratch);
            free(own_cps); if (own_c) qtaim_multipole_approx_density_destroy(own_c);
            return QTAIM_ERR_NOMEM;
        }
        qtaim_pers_job pjb = {trace_src, use_cps, bcp_cp, pk_xyz, nmax, n_scr, par_scr, ends, bcp_ok};
        qtaim_parallel_for(ctx, (qtaim_int)nbcp, qtaim_pers_worker, &pjb);
        for (int32_t b = 0; b < nbcp; ++b) {
            if (!bcp_ok[b]) consistent = 0;
        }
        free(bcp_ok);
        free(par_scr);
    }

    qtaim_mad_sort_idx(order, nbcp, bval, 1);
    int32_t loop_bonds = 0;
    for (int32_t q = 0; q < nbcp; ++q) {
        const int32_t b = order[q];
        const int32_t a1 = ends[2 * b], a2 = ends[2 * b + 1];
        if (a1 < 0 || a2 < 0) { consistent = 0; continue; }
        const int32_t r1 = qtaim_mad_uf_find(uf, a1), r2 = qtaim_mad_uf_find(uf, a2);
        if (r1 == r2) { ++loop_bonds; continue; }
        const int32_t el = (use_cps[pk_cp[r1]].rho >= use_cps[pk_cp[r2]].rho) ? r1 : r2;
        const int32_t yo = (el == r1) ? r2 : r1;
        uf[yo] = el;
        pk_parent[yo] = el;
        pk_saddle[yo] = bcp_cp[b];
        pk_pers[yo] = use_cps[pk_cp[yo]].rho - use_cps[bcp_cp[b]].rho;
    }
    int32_t roots = 0;
    for (int32_t j = 0; j < nmax; ++j) roots += (qtaim_mad_uf_find(uf, j) == j);
    if (roots != 1) consistent = 0;

    report_out->n_loop_bonds = loop_bonds;
    report_out->n_loop_rings = 0;
    report_out->graph_consistent = consistent;

    int32_t *nearest = (int32_t *)malloc((size_t)nmax * sizeof(int32_t));
    int32_t *keep = (int32_t *)calloc((size_t)nmax, sizeof(int32_t));
    double *ndist = (double *)malloc((size_t)nmax * sizeof(double));
    if (!nearest || !keep || !ndist) {
        free(nearest); free(keep); free(ndist);
        free(pk_cp); free(bcp_cp); free(pk_parent); free(pk_saddle); free(uf); free(order);
        free(pk_pers); free(pk_xyz); free(stop_rad); free(bval); free(ends); free(scratch);
        free(own_cps); if (own_c) qtaim_multipole_approx_density_destroy(own_c);
        return QTAIM_ERR_NOMEM;
    }
    const int32_t na = trace_src->n_centers;
    const double *axyz = trace_src->center_xyz;
    for (int32_t j = 0; j < nmax; ++j) {
        const double *px = use_cps[pk_cp[j]].xyz;
        double best = 1e300;
        int32_t ba = -1;
        for (int32_t a = 0; a < na; ++a) {
            double dx = px[0] - axyz[3 * a + 0], dy = px[1] - axyz[3 * a + 1], dz = px[2] - axyz[3 * a + 2];
            double d = sqrt(dx * dx + dy * dy + dz * dz);
            if (d < best) { best = d; ba = a; }
        }
        nearest[j] = ba;
        ndist[j] = best;
    }
    if (atom_capture_bohr > 0.0) {
        for (int32_t a = 0; a < na; ++a) {
            int32_t best_j = -1;
            double best_rho = -1.0;
            for (int32_t j = 0; j < nmax; ++j) {
                if (nearest[j] == a && ndist[j] <= atom_capture_bohr && use_cps[pk_cp[j]].rho > best_rho) {
                    best_rho = use_cps[pk_cp[j]].rho;
                    best_j = j;
                }
            }
            if (best_j >= 0) keep[best_j] = 1;
        }
    }
    for (int32_t j = 0; j < nmax; ++j) {
        if (pk_parent[j] < 0 || pk_pers[j] >= persistence_tol) keep[j] = 1;
    }
    int32_t n_sbmax = 0, n_fold = 0;
    for (int32_t j = 0; j < nmax; ++j) {
        int32_t m = j;
        for (int32_t step = 0; step < nmax && !keep[m] && pk_parent[m] >= 0; ++step) m = pk_parent[m];
        if (keep[j]) ++n_sbmax; else ++n_fold;
        if (j < max_peaks && peaks_out) {
            peaks_out[j].cp_index = pk_cp[j];
            peaks_out[j].parent_peak = pk_parent[j];
            peaks_out[j].saddle_cp_index = pk_saddle[j];
            peaks_out[j].superbasin_maximum_peak = m;
            peaks_out[j].nearest_atom = (ndist[j] <= (atom_capture_bohr > 0.0 ? atom_capture_bohr : 0.5)) ? nearest[j] : -1;
            peaks_out[j].is_superbasin_maximum = keep[j];
            memcpy(peaks_out[j].xyz, use_cps[pk_cp[j]].xyz, 3 * sizeof(double));
            peaks_out[j].rho = use_cps[pk_cp[j]].rho;
            peaks_out[j].persistence = pk_pers[j];
        }
    }
    report_out->n_superbasin_maxima = n_sbmax;
    report_out->n_folded_ripples = n_fold;

    free(nearest); free(keep); free(ndist);
    free(pk_cp); free(bcp_cp); free(pk_parent); free(pk_saddle); free(uf); free(order);
    free(pk_pers); free(pk_xyz); free(stop_rad); free(bval); free(ends); free(scratch);
    free(own_cps);
    if (own_c) qtaim_multipole_approx_density_destroy(own_c);
    return (nmax > max_peaks) ? QTAIM_ERR_RANGE : QTAIM_OK;
}

int32_t qtaim_persistence_superbasins_wfn(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    const qtaim_multipole_approx_density_options *approx_options,
    const qtaim_cp_search_options *cp_options,
    double persistence_tol,
    double atom_capture_bohr,
    int32_t max_peaks,
    qtaim_persistence_peak *peaks_out,
    qtaim_persistence_report *report_out)
{
    if (!wfn || wfn->n_atoms < 1) return QTAIM_ERR_ARG;
    qtaim_density_source src;
    memset(&src, 0, sizeof(src));
    src.eval = qtaim_mad_wfn_eval;
    src.user = (void *)wfn;
    src.n_scratch = 10 * (qtaim_int)(wfn->nao > 0 ? wfn->nao : 1);
    src.n_centers = wfn->n_atoms;
    src.center_xyz = wfn->atom_xyz;
    qtaim_multipole_approx_density *c = NULL;
    int32_t rc = QTAIM_OK;
    if (approx_options) {
        c = qtaim_multipole_approx_density_build_wfn(ctx, wfn, approx_options, &rc);
        if (!c) return rc;
    }
    rc = qtaim_persistence_superbasins(
        ctx, &src, c, NULL, cp_options, 0, NULL, persistence_tol, atom_capture_bohr,
        max_peaks, peaks_out, report_out);
    if (c) qtaim_multipole_approx_density_destroy(c);
    return rc;
}

/* Evaluate radial multipole approximate density coefficients g_{A,lm}(r^2) at scalar radius r */
static void qtaim_mad_eval_rad_lm(const qtaim_multipole_approx_density *c, int32_t A, double r, double *g_lm)
{
    const int32_t N = c->n_node[A], nlm = c->nlm;
    const double *tn = c->t + c->t_off[A];
    const double *cf = c->coef + 4 * (qtaim_int)nlm * c->t_off[A];
    const double t = r * r;
    const int tail = (t >= tn[N - 1]);
    int32_t iv = N - 1;
    double dt = 0.0;
    if (!tail) {
        int32_t lo = 0, hi = N - 1;
        while (hi - lo > 1) {
            int32_t mid = (lo + hi) >> 1;
            if (tn[mid] <= t) lo = mid; else hi = mid;
        }
        iv = lo;
        dt = t - tn[iv];
    }
    const double *q0 = cf + 4 * (qtaim_int)iv;
    const double s0 = tail ? (q0[0] - c->kappa[A] * (t - tn[N - 1]))
                           : (q0[0] + dt * (q0[1] + dt * (q0[2] + dt * q0[3])));
    const double G0 = exp(s0);
    g_lm[0] = G0;
    for (int32_t lm = 1; lm < nlm; ++lm) {
        const double *ql = cf + 4 * ((qtaim_int)lm * N + iv);
        const double hv = tail ? ql[0] : (ql[0] + dt * (ql[1] + dt * (ql[2] + dt * ql[3])));
        g_lm[lm] = hv * G0;
    }
}

typedef struct qtaim_mad_poisson_ctr {
    int32_t N;
    double  r_last;
    double *r_nodes; /* [N] */
    double *in_tab;  /* [nlm * N] */
    double *out_tab; /* [nlm * N] */
} qtaim_mad_poisson_ctr;

static void qtaim_mad_poisson_free(qtaim_mad_poisson_ctr *tabs, int32_t n_atoms)
{
    if (!tabs) return;
    for (int32_t A = 0; A < n_atoms; ++A) {
        free(tabs[A].r_nodes);
        free(tabs[A].in_tab);
        free(tabs[A].out_tab);
    }
    free(tabs);
}

static int32_t qtaim_mad_poisson_build(const qtaim_multipole_approx_density *c, qtaim_mad_poisson_ctr **tabs_out)
{
    const int32_t na = c->n_atoms, nlm = c->nlm;
    qtaim_mad_poisson_ctr *tabs = (qtaim_mad_poisson_ctr *)calloc((size_t)na, sizeof(*tabs));
    if (!tabs) return QTAIM_ERR_NOMEM;
    double xq[8], wq[8], *gl = (double *)malloc((size_t)nlm * sizeof(double));
    if (!gl) { free(tabs); return QTAIM_ERR_NOMEM; }
    qtaim_gauss_legendre(8, xq, wq);

    for (int32_t A = 0; A < na; ++A) {
        const int32_t N = c->n_node[A];
        const double *tn = c->t + c->t_off[A];
        tabs[A].N = N;
        tabs[A].r_nodes = (double *)malloc((size_t)N * sizeof(double));
        tabs[A].in_tab = (double *)calloc((size_t)(nlm * N), sizeof(double));
        tabs[A].out_tab = (double *)calloc((size_t)(nlm * N), sizeof(double));
        if (!tabs[A].r_nodes || !tabs[A].in_tab || !tabs[A].out_tab) {
            free(gl); qtaim_mad_poisson_free(tabs, na); return QTAIM_ERR_NOMEM;
        }
        for (int32_t i = 0; i < N; ++i) tabs[A].r_nodes[i] = sqrt(tn[i]);
        tabs[A].r_last = tabs[A].r_nodes[N - 1];
        for (int32_t i = 0; i < N - 1; ++i) {
            const double ra = tabs[A].r_nodes[i], rb = tabs[A].r_nodes[i + 1];
            const double mid = 0.5 * (ra + rb), half = 0.5 * (rb - ra);
            for (int32_t lm = 0; lm < nlm; ++lm) {
                tabs[A].in_tab[(size_t)lm * N + (i + 1)] = tabs[A].in_tab[(size_t)lm * N + i];
            }
            for (int q = 0; q < 8; ++q) {
                const double u = mid + half * xq[q];
                const double wt = half * wq[q];
                qtaim_mad_eval_rad_lm(c, A, u, gl);
                double upow = u * u;
                for (int32_t l = 0, lm = 0; l <= c->lmax; ++l) {
                    const int n_m = 2 * l + 1;
                    for (int m = 0; m < n_m; ++m, ++lm) {
                        tabs[A].in_tab[(size_t)lm * N + (i + 1)] += wt * upow * gl[lm];
                    }
                    upow *= u * u;
                }
            }
        }
        qtaim_mad_eval_rad_lm(c, A, tabs[A].r_last, gl);
        const double inv2k = 0.5 / c->kappa[A];
        for (int32_t lm = 0; lm < nlm; ++lm) {
            tabs[A].out_tab[(size_t)lm * N + (N - 1)] = gl[lm] * inv2k;
        }
        for (int32_t i = N - 2; i >= 0; --i) {
            const double ra = tabs[A].r_nodes[i], rb = tabs[A].r_nodes[i + 1];
            const double mid = 0.5 * (ra + rb), half = 0.5 * (rb - ra);
            for (int32_t lm = 0; lm < nlm; ++lm) {
                tabs[A].out_tab[(size_t)lm * N + i] = tabs[A].out_tab[(size_t)lm * N + (i + 1)];
            }
            for (int q = 0; q < 8; ++q) {
                const double u = mid + half * xq[q];
                const double wt = half * wq[q];
                qtaim_mad_eval_rad_lm(c, A, u, gl);
                for (int32_t lm = 0; lm < nlm; ++lm) {
                    tabs[A].out_tab[(size_t)lm * N + i] += wt * u * gl[lm];
                }
            }
        }
    }
    free(gl);
    *tabs_out = tabs;
    return QTAIM_OK;
}

static double qtaim_mad_poisson_eval_ctr(
    const qtaim_multipole_approx_density *c, const qtaim_mad_poisson_ctr *tab, int32_t A, const double xyz[3])
{
    static const double x4[4] = {-0.8611363115940526, -0.3399810435848563, 0.3399810435848563, 0.8611363115940526};
    static const double w4[4] = {0.3478548451374538, 0.6521451548625461, 0.6521451548625461, 0.3478548451374538};
    const double *R = c->xyz + 3 * A;
    const double x[3] = {xyz[0] - R[0], xyz[1] - R[1], xyz[2] - R[2]};
    const double r = sqrt(x[0] * x[0] + x[1] * x[1] + x[2] * x[2]);
    const int32_t N = tab->N, nlm = c->nlm;
    double in_v[81], out_v[81], gl[81];
    if (nlm > 81) return 0.0;

    if (r >= tab->r_last) {
        const double exp_tail = exp(-c->kappa[A] * (r * r - tab->r_last * tab->r_last));
        const double r_top = fmin(r, tab->r_last + 8.0 / sqrt(c->kappa[A]));
        const double mid = 0.5 * (tab->r_last + r_top), half = 0.5 * (r_top - tab->r_last);
        for (int32_t lm = 0; lm < nlm; ++lm) {
            in_v[lm] = tab->in_tab[(size_t)lm * N + (N - 1)];
            out_v[lm] = tab->out_tab[(size_t)lm * N + (N - 1)] * exp_tail;
        }
        if (half > 0.0) {
            for (int q = 0; q < 4; ++q) {
                const double u = mid + half * x4[q];
                const double wt = half * w4[q];
                qtaim_mad_eval_rad_lm(c, A, u, gl);
                double upow = u * u;
                for (int32_t l = 0, lm = 0; l <= c->lmax; ++l) {
                    const int n_m = 2 * l + 1;
                    for (int m = 0; m < n_m; ++m, ++lm) in_v[lm] += wt * upow * gl[lm];
                    upow *= u * u;
                }
            }
        }
    } else {
        int32_t lo = 0, hi = N - 1;
        while (hi - lo > 1) {
            int32_t mid = (lo + hi) >> 1;
            if (tab->r_nodes[mid] <= r) lo = mid; else hi = mid;
        }
        const double ra = tab->r_nodes[lo];
        const double mid = 0.5 * (ra + r), half = 0.5 * (r - ra);
        for (int32_t lm = 0; lm < nlm; ++lm) {
            in_v[lm] = tab->in_tab[(size_t)lm * N + lo];
            out_v[lm] = tab->out_tab[(size_t)lm * N + lo];
        }
        if (half > 0.0) {
            for (int q = 0; q < 4; ++q) {
                const double u = mid + half * x4[q];
                const double wt = half * w4[q];
                qtaim_mad_eval_rad_lm(c, A, u, gl);
                double upow = u * u;
                for (int32_t l = 0, lm = 0; l <= c->lmax; ++l) {
                    const int n_m = 2 * l + 1;
                    for (int m = 0; m < n_m; ++m, ++lm) {
                        in_v[lm] += wt * upow * gl[lm];
                        out_v[lm] -= wt * u * gl[lm];
                    }
                    upow *= u * u;
                }
            }
        }
    }

    if (r < 1e-14) {
        const double s00 = c->cf[c->ptr[0]];
        return 4.0 * QTAIM_PI * s00 * out_v[0];
    }
    double mon[QTAIM_MAD_NMON_MAX];
    if (c->lmax == 0) {
        mon[0] = 1.0;
    } else {
        double px[3][QTAIM_MAD_LMAX_MAX + 1];
        for (int d = 0; d < 3; ++d) {
            px[d][0] = 1.0;
            for (int j = 1; j <= c->lmax; ++j) px[d][j] = px[d][j - 1] * x[d];
        }
        for (int32_t k = 0; k < c->nmon; ++k) {
            mon[k] = px[0][c->mon[3 * k]] * px[1][c->mon[3 * k + 1]] * px[2][c->mon[3 * k + 2]];
        }
    }
    double pot = 0.0;
    double r2l1 = r;
    for (int32_t l = 0, lm = 0; l <= c->lmax; ++l) {
        const double pre = 4.0 * QTAIM_PI / (double)(2 * l + 1);
        const double inv_r2l1 = 1.0 / r2l1;
        const int n_m = 2 * l + 1;
        for (int m = 0; m < n_m; ++m, ++lm) {
            const int32_t *pp = &c->ptr[10 * lm];
            double S = 0.0;
            for (int32_t u = pp[0]; u < pp[1]; ++u) S += c->cf[u] * mon[c->mi[u]];
            pot += pre * S * (in_v[lm] * inv_r2l1 + out_v[lm]);
        }
        r2l1 *= r * r;
    }
    return pot;
}

typedef struct qtaim_sb_bucket {
    double  *xyz;
    double  *wts;
    int32_t *basin;
    size_t   len;
    size_t   cap;
    int      oom;
} qtaim_sb_bucket;

typedef struct qtaim_sb_collector {
    qtaim_sb_bucket *buckets;
    int32_t          n_threads;
    int32_t          max_basins;
} qtaim_sb_collector;

static int32_t qtaim_sb_sample_sink(
    int32_t basin_idx, int32_t atom_idx, int32_t tid, qtaim_int n_pts,
    const double *xyz_pts, const double *weights, void *user)
{
    (void)atom_idx;
    qtaim_sb_collector *col = (qtaim_sb_collector *)user;
    if (!col || tid < 0 || tid >= col->n_threads || n_pts < 0 ||
        basin_idx < 0 || basin_idx >= col->max_basins) {
        return QTAIM_ERR_ARG;
    }
    if (n_pts == 0) return QTAIM_OK;
    qtaim_sb_bucket *bk = &col->buckets[tid];
    if (bk->oom) return QTAIM_ERR_NOMEM;
    if (bk->len + (size_t)n_pts > bk->cap) {
        size_t ncap = bk->cap ? bk->cap * 2u : 4096u;
        while (ncap < bk->len + (size_t)n_pts) ncap *= 2u;
        double *nx = (double *)realloc(bk->xyz, ncap * 3u * sizeof(double));
        if (!nx) { bk->oom = 1; return QTAIM_ERR_NOMEM; }
        bk->xyz = nx;
        double *nw = (double *)realloc(bk->wts, ncap * sizeof(double));
        if (!nw) { bk->oom = 1; return QTAIM_ERR_NOMEM; }
        bk->wts = nw;
        int32_t *nb = (int32_t *)realloc(bk->basin, ncap * sizeof(int32_t));
        if (!nb) { bk->oom = 1; return QTAIM_ERR_NOMEM; }
        bk->basin = nb;
        bk->cap = ncap;
    }
    for (qtaim_int i = 0; i < n_pts; ++i) {
        size_t pos = bk->len++;
        bk->xyz[3u * pos + 0u] = xyz_pts[3 * i + 0];
        bk->xyz[3u * pos + 1u] = xyz_pts[3 * i + 1];
        bk->xyz[3u * pos + 2u] = xyz_pts[3 * i + 2];
        bk->wts[pos] = weights[i];
        bk->basin[pos] = basin_idx;
    }
    return QTAIM_OK;
}

static double qtaim_sb_pair_kernel(double r12, int32_t op_kind, double param)
{
    if (!(r12 > 1e-14)) return 0.0;
    if (op_kind == QTAIM_PAIR_OP_ERF_COULOMB && param > 0.0) {
        return erf(r12 / (2.0 * param)) / r12;
    }
    if (op_kind == QTAIM_PAIR_OP_YUKAWA && param >= 0.0) {
        return exp(-param * r12) / r12;
    }
    return 1.0 / r12;
}

typedef struct qtaim_sb_kdnode {
    size_t  begin;
    size_t  end;
    int32_t left;
    int32_t right;
    int32_t mono_cart;
    double  q_cart;
    double  q_ex;
    double  abs_q_cart;
    double  abs_q_ex;
    double  xc_cart[3];
    double  xc_ex[3];
    double  d_cart[3];
    double  d_ex[3];
    double  m_cart[6];
    double  m_ex[6];
    double  radius_cart;
    double  radius_ex;
} qtaim_sb_kdnode;

typedef struct qtaim_sb_cloud {
    size_t           n_pts;
    size_t           n_nodes;
    size_t           cap_nodes;
    double          *xyz;
    double          *wts;
    double          *rapprox;
    double          *rexact;
    qtaim_sb_kdnode *nodes;
} qtaim_sb_cloud;

static void qtaim_sb_cloud_free(qtaim_sb_cloud *cl)
{
    if (!cl) return;
    free(cl->xyz);
    free(cl->wts);
    free(cl->rapprox);
    free(cl->rexact);
    free(cl->nodes);
    memset(cl, 0, sizeof(*cl));
}

static void qtaim_sb_swap_pt(qtaim_sb_cloud *cl, int32_t compute_exact, size_t a, size_t b)
{
    if (a == b) return;
    for (size_t d = 0; d < 3u; ++d) {
        double tmp = cl->xyz[3u * a + d];
        cl->xyz[3u * a + d] = cl->xyz[3u * b + d];
        cl->xyz[3u * b + d] = tmp;
    }
    double wt = cl->wts[a];
    cl->wts[a] = cl->wts[b];
    cl->wts[b] = wt;
    double rc = cl->rapprox[a];
    cl->rapprox[a] = cl->rapprox[b];
    cl->rapprox[b] = rc;
    if (compute_exact && cl->rexact) {
        double re = cl->rexact[a];
        cl->rexact[a] = cl->rexact[b];
        cl->rexact[b] = re;
    }
}

static int32_t qtaim_sb_build_kd_rec(
    qtaim_sb_cloud *cl, int32_t compute_exact, size_t begin, size_t end, int32_t *node_out)
{
    if (cl->n_nodes >= cl->cap_nodes) return QTAIM_ERR_NOMEM;
    const int32_t idx = (int32_t)(cl->n_nodes++);
    qtaim_sb_kdnode *nd = &cl->nodes[idx];
    memset(nd, 0, sizeof(*nd));
    nd->begin = begin;
    nd->end = end;
    nd->left = -1;
    nd->right = -1;

    double bmin[3] = {cl->xyz[3u * begin + 0u], cl->xyz[3u * begin + 1u], cl->xyz[3u * begin + 2u]};
    double bmax[3] = {bmin[0], bmin[1], bmin[2]};
    double qc = 0.0, aqc = 0.0, qe = 0.0, aqe = 0.0;
    double xc[3] = {0.0, 0.0, 0.0}, xe[3] = {0.0, 0.0, 0.0}, xm[3] = {0.0, 0.0, 0.0};
    for (size_t i = begin; i < end; ++i) {
        const double *p = cl->xyz + 3u * i;
        for (int d = 0; d < 3; ++d) {
            if (p[d] < bmin[d]) bmin[d] = p[d];
            if (p[d] > bmax[d]) bmax[d] = p[d];
            xm[d] += p[d];
        }
        const double w1 = cl->wts[i] * cl->rapprox[i];
        const double aw1 = fabs(w1);
        qc += w1;
        aqc += aw1;
        for (int d = 0; d < 3; ++d) xc[d] += aw1 * p[d];
        if (compute_exact) {
            const double w2 = cl->wts[i] * cl->rexact[i];
            const double aw2 = fabs(w2);
            qe += w2;
            aqe += aw2;
            for (int d = 0; d < 3; ++d) xe[d] += aw2 * p[d];
        }
    }
    const double inv_n = 1.0 / (double)(end - begin);
    nd->q_cart = qc;
    nd->abs_q_cart = aqc;
    nd->mono_cart = (aqc <= 1.0001 * fabs(qc) + 1e-30);
    for (int d = 0; d < 3; ++d) {
        nd->xc_cart[d] = (aqc > 1e-30) ? (xc[d] / aqc) : (xm[d] * inv_n);
    }
    nd->q_ex = qe;
    nd->abs_q_ex = aqe;
    for (int d = 0; d < 3; ++d) {
        nd->xc_ex[d] = (compute_exact && aqe > 1e-30) ? (xe[d] / aqe) : (xm[d] * inv_n);
    }

    double rc2 = 0.0, re2 = 0.0;
    for (size_t i = begin; i < end; ++i) {
        const double *p = cl->xyz + 3u * i;
        const double w1 = cl->wts[i] * cl->rapprox[i];
        double dx = p[0] - nd->xc_cart[0], dy = p[1] - nd->xc_cart[1], dz = p[2] - nd->xc_cart[2];
        double d2 = dx * dx + dy * dy + dz * dz;
        if (d2 > rc2) rc2 = d2;
        nd->d_cart[0] += w1 * dx;
        nd->d_cart[1] += w1 * dy;
        nd->d_cart[2] += w1 * dz;
        nd->m_cart[0] += w1 * dx * dx;
        nd->m_cart[1] += w1 * dx * dy;
        nd->m_cart[2] += w1 * dx * dz;
        nd->m_cart[3] += w1 * dy * dy;
        nd->m_cart[4] += w1 * dy * dz;
        nd->m_cart[5] += w1 * dz * dz;
        if (compute_exact) {
            const double w2 = cl->wts[i] * cl->rexact[i];
            double ex = p[0] - nd->xc_ex[0], ey = p[1] - nd->xc_ex[1], ez = p[2] - nd->xc_ex[2];
            double e2 = ex * ex + ey * ey + ez * ez;
            if (e2 > re2) re2 = e2;
            nd->d_ex[0] += w2 * ex;
            nd->d_ex[1] += w2 * ey;
            nd->d_ex[2] += w2 * ez;
            nd->m_ex[0] += w2 * ex * ex;
            nd->m_ex[1] += w2 * ex * ey;
            nd->m_ex[2] += w2 * ex * ez;
            nd->m_ex[3] += w2 * ey * ey;
            nd->m_ex[4] += w2 * ey * ez;
            nd->m_ex[5] += w2 * ez * ez;
        }
    }
    nd->radius_cart = sqrt(rc2);
    nd->radius_ex = compute_exact ? sqrt(re2) : 0.0;

    int axis = 0;
    double span = bmax[0] - bmin[0];
    for (int d = 1; d < 3; ++d) {
        double s = bmax[d] - bmin[d];
        if (s > span) { span = s; axis = d; }
    }
    if ((end - begin) > 16u && span > 1e-12) {
        const size_t mid = begin + ((end - begin) >> 1);
        size_t lo = begin, hi = end;
        while (lo + 1u < hi) {
            const size_t p0 = lo, p1 = lo + ((hi - lo) >> 1), p2 = hi - 1u;
            const double v0 = cl->xyz[3u * p0 + (size_t)axis];
            const double v1 = cl->xyz[3u * p1 + (size_t)axis];
            const double v2 = cl->xyz[3u * p2 + (size_t)axis];
            double piv = v1;
            if ((v0 <= v1 && v1 <= v2) || (v2 <= v1 && v1 <= v0)) piv = v1;
            else if ((v1 <= v0 && v0 <= v2) || (v2 <= v0 && v0 <= v1)) piv = v0;
            else piv = v2;
            size_t lt = lo, i = lo, gt = hi;
            while (i < gt) {
                const double v = cl->xyz[3u * i + (size_t)axis];
                if (v < piv) { qtaim_sb_swap_pt(cl, compute_exact, lt++, i++); }
                else if (v > piv) { qtaim_sb_swap_pt(cl, compute_exact, i, --gt); }
                else { ++i; }
            }
            if (mid < lt) hi = lt;
            else if (mid >= gt) lo = gt;
            else break;
        }
        int32_t l_idx = -1, r_idx = -1;
        int32_t rc_rec = qtaim_sb_build_kd_rec(cl, compute_exact, begin, mid, &l_idx);
        if (rc_rec != QTAIM_OK) return rc_rec;
        rc_rec = qtaim_sb_build_kd_rec(cl, compute_exact, mid, end, &r_idx);
        if (rc_rec != QTAIM_OK) return rc_rec;
        cl->nodes[idx].left = l_idx;
        cl->nodes[idx].right = r_idx;
    }

    *node_out = idx;
    return QTAIM_OK;
}

static int32_t qtaim_sb_cloud_build_cells(qtaim_sb_cloud *cl, int32_t compute_exact)
{
    const size_t n = cl->n_pts;
    if (n == 0) { cl->n_nodes = 0; return QTAIM_OK; }
    const size_t n_leaves_est = (n + 7u) / 8u + 4u;
    cl->cap_nodes = 2u * n_leaves_est + 8u;
    cl->nodes = (qtaim_sb_kdnode *)malloc(cl->cap_nodes * sizeof(qtaim_sb_kdnode));
    if (!cl->nodes) return QTAIM_ERR_NOMEM;
    cl->n_nodes = 0;
    int32_t root = -1;
    return qtaim_sb_build_kd_rec(cl, compute_exact, 0, n, &root);
}

typedef struct qtaim_sb_pair_task {
    int32_t ia;
    int32_t ib;
    double  mult;
} qtaim_sb_pair_task;

typedef struct qtaim_sb_pair_job {
    int32_t                   same_sb;
    int32_t                   op_kind;
    double                    op_param;
    int32_t                   compute_exact;
    double                    theta;
    double                    prune_tol;
    const qtaim_sb_cloud     *ca;
    const qtaim_sb_cloud     *cb;
    const qtaim_sb_pair_task *tasks;
    double                   *task_cc;
    double                   *task_ex;
} qtaim_sb_pair_job;

static double qtaim_sb_eval_mac_term(
    int32_t op_kind, double op_param, double r12,
    double dx, double dy, double dz,
    double qa, const double *da, const double *ma,
    double qb, const double *db, const double *mb)
{
    const double inv_r2 = 1.0 / (r12 * r12);
    double K = 0.0, K1 = 0.0, K2 = 0.0;
    if (op_kind == QTAIM_PAIR_OP_ERF_COULOMB && op_param > 0.0) {
        const double a = 0.5 / op_param;
        const double u = a * r12;
        if (u < 1e-4) {
            const double pref = (2.0 / sqrt(QTAIM_PI)) * a;
            const double u2 = u * u;
            K = pref * (1.0 - u2 / 3.0 + u2 * u2 / 10.0);
            K1 = pref * (a * a) * (-2.0 / 3.0 + 0.4 * u2);
            K2 = pref * (a * a) * (0.8 * u2);
        } else {
            K = erf(u) / r12;
            const double G = (2.0 / sqrt(QTAIM_PI)) * a * exp(-u * u);
            K1 = (G - K) * inv_r2;
            K2 = (3.0 * K - (3.0 + 2.0 * u * u) * G) * inv_r2;
        }
    } else if (op_kind == QTAIM_PAIR_OP_YUKAWA && op_param >= 0.0) {
        const double mu_r = op_param * r12;
        K = exp(-mu_r) / r12;
        K1 = -(1.0 + mu_r) * inv_r2 * K;
        K2 = (3.0 + 3.0 * mu_r + mu_r * mu_r) * inv_r2 * K;
    } else {
        K = 1.0 / r12;
        K1 = -K * inv_r2;
        K2 = 3.0 * K * inv_r2;
    }

    const double rd = dx * (qb * da[0] - qa * db[0]) +
                      dy * (qb * da[1] - qa * db[1]) +
                      dz * (qb * da[2] - qa * db[2]);
    const double m[6] = {
        qb * ma[0] + qa * mb[0] - 2.0 * da[0] * db[0],
        qb * ma[1] + qa * mb[1] - da[0] * db[1] - da[1] * db[0],
        qb * ma[2] + qa * mb[2] - da[0] * db[2] - da[2] * db[0],
        qb * ma[3] + qa * mb[3] - 2.0 * da[1] * db[1],
        qb * ma[4] + qa * mb[4] - da[1] * db[2] - da[2] * db[1],
        qb * ma[5] + qa * mb[5] - 2.0 * da[2] * db[2]
    };
    const double tr = m[0] + m[3] + m[5];
    const double rt_m_r = (dx * dx * m[0] + dy * dy * m[3] + dz * dz * m[5] +
                           2.0 * (dx * dy * m[1] + dx * dz * m[2] + dy * dz * m[4])) * inv_r2;
    return qa * qb * K + K1 * rd + 0.5 * (K1 * tr + K2 * rt_m_r);
}

static int qtaim_sb_can_mac(
    const qtaim_sb_pair_job *jb, const qtaim_sb_kdnode *A, const qtaim_sb_kdnode *B,
    double *r12_c_out, double *r12_e_out)
{
    const double cdx = A->xc_cart[0] - B->xc_cart[0];
    const double cdy = A->xc_cart[1] - B->xc_cart[1];
    const double cdz = A->xc_cart[2] - B->xc_cart[2];
    const double r12_c = sqrt(cdx * cdx + cdy * cdy + cdz * cdz);
    if (!(r12_c > 1e-14)) return 0;
    const double r_sum = A->radius_cart + B->radius_cart;
    if (r_sum > jb->theta * r12_c) return 0;
    if (jb->op_kind == QTAIM_PAIR_OP_YUKAWA && jb->op_param > 0.0 && jb->op_param * r_sum > jb->theta) {
        return 0;
    }
    if (jb->compute_exact) {
        const double edx = A->xc_ex[0] - B->xc_ex[0];
        const double edy = A->xc_ex[1] - B->xc_ex[1];
        const double edz = A->xc_ex[2] - B->xc_ex[2];
        const double r12_e = sqrt(edx * edx + edy * edy + edz * edz);
        if (!(r12_e > 1e-14)) return 0;
        const double er_sum = A->radius_ex + B->radius_ex;
        if (er_sum > jb->theta * r12_e) return 0;
        if (jb->op_kind == QTAIM_PAIR_OP_YUKAWA && jb->op_param > 0.0 && jb->op_param * er_sum > jb->theta) {
            return 0;
        }
        *r12_e_out = r12_e;
    }
    *r12_c_out = r12_c;
    return 1;
}

static void qtaim_sb_eval_pair_rec(
    const qtaim_sb_pair_job *jb, int32_t ia, int32_t ib, double mult, int is_diag,
    double *acc_c, double *acc_e)
{
    const qtaim_sb_cloud *ca = jb->ca, *cb = jb->cb;
    const qtaim_sb_kdnode *A = &ca->nodes[ia];
    const qtaim_sb_kdnode *B = &cb->nodes[ib];
    if (A->begin >= A->end || B->begin >= B->end) return;
    if (A->abs_q_cart == 0.0 && (!jb->compute_exact || A->abs_q_ex == 0.0)) return;
    if (B->abs_q_cart == 0.0 && (!jb->compute_exact || B->abs_q_ex == 0.0)) return;

    if (is_diag) {
        if (A->left >= 0 && A->right >= 0) {
            qtaim_sb_eval_pair_rec(jb, A->left, A->left, 1.0, 1, acc_c, acc_e);
            qtaim_sb_eval_pair_rec(jb, A->right, A->right, 1.0, 1, acc_c, acc_e);
            qtaim_sb_eval_pair_rec(jb, A->left, A->right, 2.0, 0, acc_c, acc_e);
            return;
        }
        for (size_t i = A->begin; i < A->end; ++i) {
            const double wa = ca->wts[i] * ca->rapprox[i];
            const double wea = jb->compute_exact ? (ca->wts[i] * ca->rexact[i]) : 0.0;
            const double x1 = ca->xyz[3u * i + 0u], y1 = ca->xyz[3u * i + 1u], z1 = ca->xyz[3u * i + 2u];
            for (size_t j = i + 1u; j < A->end; ++j) {
                const double dx = x1 - ca->xyz[3u * j + 0u];
                const double dy = y1 - ca->xyz[3u * j + 1u];
                const double dz = z1 - ca->xyz[3u * j + 2u];
                const double r12 = sqrt(dx * dx + dy * dy + dz * dz);
                const double ker = qtaim_sb_pair_kernel(r12, jb->op_kind, jb->op_param);
                *acc_c += 2.0 * wa * ca->wts[j] * ca->rapprox[j] * ker;
                if (jb->compute_exact) *acc_e += 2.0 * wea * ca->wts[j] * ca->rexact[j] * ker;
            }
        }
        return;
    }

    if (jb->prune_tol > 0.0) {
        const double dx = A->xc_cart[0] - B->xc_cart[0];
        const double dy = A->xc_cart[1] - B->xc_cart[1];
        const double dz = A->xc_cart[2] - B->xc_cart[2];
        const double dmin = sqrt(dx * dx + dy * dy + dz * dz) - (A->radius_cart + B->radius_cart);
        if (dmin > 1e-4) {
            const double kmax = qtaim_sb_pair_kernel(dmin, jb->op_kind, jb->op_param);
            const double ub_c = mult * A->abs_q_cart * B->abs_q_cart * kmax;
            const double ub_e = jb->compute_exact ? (mult * A->abs_q_ex * B->abs_q_ex * kmax) : 0.0;
            if (ub_c < jb->prune_tol && ub_e < jb->prune_tol) return;
        }
    }

    double r12_c = 0.0, r12_e = 0.0;
    if (qtaim_sb_can_mac(jb, A, B, &r12_c, &r12_e)) {
        const double cdx = A->xc_cart[0] - B->xc_cart[0];
        const double cdy = A->xc_cart[1] - B->xc_cart[1];
        const double cdz = A->xc_cart[2] - B->xc_cart[2];
        *acc_c += mult * qtaim_sb_eval_mac_term(
            jb->op_kind, jb->op_param, r12_c, cdx, cdy, cdz,
            A->q_cart, A->d_cart, A->m_cart, B->q_cart, B->d_cart, B->m_cart);
        if (jb->compute_exact) {
            const double edx = A->xc_ex[0] - B->xc_ex[0];
            const double edy = A->xc_ex[1] - B->xc_ex[1];
            const double edz = A->xc_ex[2] - B->xc_ex[2];
            *acc_e += mult * qtaim_sb_eval_mac_term(
                jb->op_kind, jb->op_param, r12_e, edx, edy, edz,
                A->q_ex, A->d_ex, A->m_ex, B->q_ex, B->d_ex, B->m_ex);
        }
        return;
    }

    const int a_int = (A->left >= 0 && A->right >= 0);
    const int b_int = (B->left >= 0 && B->right >= 0);
    if (a_int || b_int) {
        const double ra = jb->compute_exact ? fmax(A->radius_cart, A->radius_ex) : A->radius_cart;
        const double rb = jb->compute_exact ? fmax(B->radius_cart, B->radius_ex) : B->radius_cart;
        if (a_int && (!b_int || ra >= rb)) {
            qtaim_sb_eval_pair_rec(jb, A->left, ib, mult, 0, acc_c, acc_e);
            qtaim_sb_eval_pair_rec(jb, A->right, ib, mult, 0, acc_c, acc_e);
        } else {
            qtaim_sb_eval_pair_rec(jb, ia, B->left, mult, 0, acc_c, acc_e);
            qtaim_sb_eval_pair_rec(jb, ia, B->right, mult, 0, acc_c, acc_e);
        }
        return;
    }

    for (size_t i = A->begin; i < A->end; ++i) {
        const double wa = ca->wts[i] * ca->rapprox[i];
        const double wea = jb->compute_exact ? (ca->wts[i] * ca->rexact[i]) : 0.0;
        const double x1 = ca->xyz[3u * i + 0u], y1 = ca->xyz[3u * i + 1u], z1 = ca->xyz[3u * i + 2u];
        for (size_t j = B->begin; j < B->end; ++j) {
            const double dx = x1 - cb->xyz[3u * j + 0u];
            const double dy = y1 - cb->xyz[3u * j + 1u];
            const double dz = z1 - cb->xyz[3u * j + 2u];
            const double r12 = sqrt(dx * dx + dy * dy + dz * dz);
            const double ker = qtaim_sb_pair_kernel(r12, jb->op_kind, jb->op_param);
            *acc_c += mult * wa * cb->wts[j] * cb->rapprox[j] * ker;
            if (jb->compute_exact) *acc_e += mult * wea * cb->wts[j] * cb->rexact[j] * ker;
        }
    }
}

static void qtaim_sb_pair_worker(qtaim_int begin, qtaim_int end, int32_t tid, void *arg)
{
    (void)tid;
    const qtaim_sb_pair_job *jb = (const qtaim_sb_pair_job *)arg;
    for (qtaim_int ii = begin; ii < end; ++ii) {
        const qtaim_sb_pair_task *t = &jb->tasks[ii];
        double ac = 0.0, ae = 0.0;
        const int is_diag = (jb->same_sb && t->ia == t->ib) ? 1 : 0;
        qtaim_sb_eval_pair_rec(jb, t->ia, t->ib, t->mult, is_diag, &ac, &ae);
        jb->task_cc[ii] = ac;
        if (jb->task_ex) jb->task_ex[ii] = ae;
    }
}

typedef struct qtaim_sb_poisson_job {
    const qtaim_multipole_approx_density          *c;
    const qtaim_mad_poisson_ctr *ptabs;
    const int32_t                *ctr_to_sb;
    const double                 *atom_xyz;
    int32_t                       n_atoms;
    int32_t                       target_sb;
    const qtaim_sb_cloud         *cloud;
    const int32_t                *node_ids;
    double                       *node_sums;
} qtaim_sb_poisson_job;

static double qtaim_sb_poisson_rec(const qtaim_sb_poisson_job *jb, int32_t nid)
{
    const qtaim_sb_cloud *cl = jb->cloud;
    const qtaim_sb_kdnode *nd = &cl->nodes[nid];
    if (nd->abs_q_cart == 0.0) return 0.0;
    double d_min = 1e300;
    for (int32_t A = 0; A < jb->n_atoms; ++A) {
        if (jb->ctr_to_sb[A] != jb->target_sb) continue;
        double dx = nd->xc_cart[0] - jb->atom_xyz[3 * A + 0];
        double dy = nd->xc_cart[1] - jb->atom_xyz[3 * A + 1];
        double dz = nd->xc_cart[2] - jb->atom_xyz[3 * A + 2];
        double d = sqrt(dx * dx + dy * dy + dz * dz);
        if (d < d_min) d_min = d;
    }
    if (nd->mono_cart && d_min > 1e-12 && nd->radius_cart <= 0.025 * d_min) {
        double v = 0.0;
        for (int32_t A = 0; A < jb->n_atoms; ++A) {
            if (jb->ctr_to_sb[A] == jb->target_sb) {
                v += qtaim_mad_poisson_eval_ctr(jb->c, &jb->ptabs[A], A, nd->xc_cart);
            }
        }
        return nd->q_cart * v;
    }
    if (nd->left >= 0 && nd->right >= 0) {
        return qtaim_sb_poisson_rec(jb, nd->left) + qtaim_sb_poisson_rec(jb, nd->right);
    }
    double loc = 0.0;
    for (size_t i = nd->begin; i < nd->end; ++i) {
        const double *xi = &cl->xyz[3u * i];
        double v = 0.0;
        for (int32_t A = 0; A < jb->n_atoms; ++A) {
            if (jb->ctr_to_sb[A] == jb->target_sb) {
                v += qtaim_mad_poisson_eval_ctr(jb->c, &jb->ptabs[A], A, xi);
            }
        }
        loc += cl->wts[i] * cl->rapprox[i] * v;
    }
    return loc;
}

static void qtaim_sb_poisson_worker(qtaim_int begin, qtaim_int end, int32_t tid, void *arg)
{
    (void)tid;
    const qtaim_sb_poisson_job *jb = (const qtaim_sb_poisson_job *)arg;
    for (qtaim_int i = begin; i < end; ++i) {
        jb->node_sums[i] = qtaim_sb_poisson_rec(jb, jb->node_ids[i]);
    }
}

static double qtaim_sb_eval_poisson_cloud(
    qtaim_ctx *ctx, const qtaim_multipole_approx_density *c, const qtaim_mad_poisson_ctr *ptabs,
    const int32_t *ctr_to_sb, const double *atom_xyz, int32_t n_atoms,
    int32_t target_sb, const qtaim_sb_cloud *cl)
{
    if (!cl || cl->n_nodes == 0) return 0.0;
    int32_t nodes[128];
    size_t n_n = 1u;
    nodes[0] = 0;
    for (int round = 0; round < 6 && n_n < 96u; ++round) {
        size_t cur = n_n;
        int any = 0;
        for (size_t k = 0; k < cur && n_n < 128u; ++k) {
            const qtaim_sb_kdnode *nd = &cl->nodes[nodes[k]];
            if (nd->left >= 0 && nd->right >= 0 && (nd->end - nd->begin) > 64u) {
                nodes[k] = nd->left;
                nodes[n_n++] = nd->right;
                any = 1;
            }
        }
        if (!any) break;
    }
    double sums[128];
    memset(sums, 0, sizeof(sums));
    qtaim_sb_poisson_job jb = {c, ptabs, ctr_to_sb, atom_xyz, n_atoms, target_sb, cl, nodes, sums};
    qtaim_parallel_for(ctx, (qtaim_int)n_n, qtaim_sb_poisson_worker, &jb);
    double tot = 0.0;
    for (size_t k = 0; k < n_n; ++k) tot += sums[k];
    return tot;
}

int32_t qtaim_superbasin_pair_operator(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    const qtaim_multipole_approx_density *approx_density,
    const qtaim_superbasin_op_options *options,
    int32_t max_pairs,
    qtaim_superbasin_op_pair *pairs_out,
    int32_t *n_superbasin_maxima_out,
    int32_t *n_pairs_out)
{
    if (!wfn || wfn->n_atoms < 1 || max_pairs < 0 || (max_pairs > 0 && !pairs_out)) return QTAIM_ERR_ARG;
    const int32_t op_kind = options ? options->op_kind : QTAIM_PAIR_OP_COULOMB;
    const double op_param = options ? options->op_param : 0.0;
    const double pers_tol = (options && options->persistence_tol > 0.0) ? options->persistence_tol : 1e-3;
    const double cap_bohr = options ? options->atom_capture_bohr : 0.35;
    const int32_t compute_exact = options ? options->compute_exact : 0;

    int32_t own_ctx = 0;
    qtaim_ctx *use_ctx = ctx;
    if (!use_ctx) {
        use_ctx = qtaim_ctx_create(qtaim_has_openmp() ? QTAIM_EXEC_OPENMP : QTAIM_EXEC_OSTHREAD, 0);
        if (!use_ctx) return QTAIM_ERR_NOMEM;
        own_ctx = 1;
    }

    int32_t rc = QTAIM_OK;
    qtaim_multipole_approx_density *own_c = NULL;
    const qtaim_multipole_approx_density *use_c = approx_density;
    if (!use_c) {
        qtaim_multipole_approx_density_options def_co = {2, 0, 0.0, 0.0, 0.0};
        own_c = qtaim_multipole_approx_density_build_wfn(use_ctx, wfn, (options && options->approx_options) ? options->approx_options : &def_co, &rc);
        if (!own_c) { if (own_ctx) qtaim_ctx_destroy(use_ctx); return rc; }
        use_c = own_c;
    }

    const int32_t cap_cp = wfn->n_atoms * 16 + 128;
    qtaim_cp *cps = (qtaim_cp *)malloc((size_t)cap_cp * sizeof(qtaim_cp));
    qtaim_persistence_peak *peaks = (qtaim_persistence_peak *)malloc((size_t)cap_cp * sizeof(qtaim_persistence_peak));
    qtaim_density_source wsrc;
    memset(&wsrc, 0, sizeof(wsrc));
    wsrc.eval = qtaim_mad_wfn_eval;
    wsrc.user = (void *)wfn;
    wsrc.n_scratch = 10 * (qtaim_int)(wfn->nao > 0 ? wfn->nao : 1);
    wsrc.n_centers = wfn->n_atoms;
    wsrc.center_xyz = wfn->atom_xyz;
    qtaim_density_source csrc;
    qtaim_multipole_approx_density_as_source(use_c, &csrc);

    if (!cps || !peaks) {
        free(cps); free(peaks);
        if (own_c) qtaim_multipole_approx_density_destroy(own_c);
        if (own_ctx) qtaim_ctx_destroy(use_ctx);
        return QTAIM_ERR_NOMEM;
    }

    qtaim_cp_search_report crep;
    memset(&crep, 0, sizeof(crep));
    rc = qtaim_multipole_approx_density_search_guide(
        use_ctx, &wsrc, &csrc, options ? options->cp_options : NULL, cap_cp, cps, &crep);
    if (rc == QTAIM_ERR_UNSUPPORTED) {
        rc = qtaim_search_critical_points(use_ctx, wfn, options ? options->cp_options : NULL, cap_cp, cps, &crep);
    }
    if (rc != QTAIM_OK && rc != QTAIM_ERR_CONVERGE && rc != QTAIM_ERR_RANGE) {
        free(cps); free(peaks);
        if (own_c) qtaim_multipole_approx_density_destroy(own_c);
        if (own_ctx) qtaim_ctx_destroy(use_ctx);
        return rc;
    }

    qtaim_persistence_report prep;
    rc = qtaim_persistence_superbasins(
        use_ctx, &wsrc, use_c, NULL, options ? options->cp_options : NULL,
        crep.n_written, cps, pers_tol, cap_bohr, cap_cp, peaks, &prep);
    if (rc != QTAIM_OK && rc != QTAIM_ERR_RANGE) {
        free(cps); free(peaks);
        if (own_c) qtaim_multipole_approx_density_destroy(own_c);
        if (own_ctx) qtaim_ctx_destroy(use_ctx);
        return rc;
    }
    if (prep.n_superbasin_maxima < 1) {
        free(cps); free(peaks);
        if (own_c) qtaim_multipole_approx_density_destroy(own_c);
        if (own_ctx) qtaim_ctx_destroy(use_ctx);
        return QTAIM_ERR_CONVERGE;
    }

    /* Compact superbasin maximum IDs 0..n_sbmax-1 */
    int32_t *pk_to_sb = (int32_t *)malloc((size_t)prep.n_peaks * sizeof(int32_t));
    int32_t *sbmax_idx  = (int32_t *)malloc((size_t)prep.n_peaks * sizeof(int32_t));
    if (!pk_to_sb || !sbmax_idx) {
        free(pk_to_sb); free(sbmax_idx); free(cps); free(peaks);
        if (own_c) qtaim_multipole_approx_density_destroy(own_c);
        if (own_ctx) qtaim_ctx_destroy(use_ctx);
        return QTAIM_ERR_NOMEM;
    }
    int32_t n_sb = 0;
    for (int32_t j = 0; j < prep.n_peaks; ++j) sbmax_idx[j] = peaks[j].is_superbasin_maximum ? n_sb++ : -1;
    for (int32_t j = 0; j < prep.n_peaks; ++j) pk_to_sb[j] = sbmax_idx[peaks[j].superbasin_maximum_peak];

    /* Sampled BK quadrature using multipole approximate density guide */
    qtaim_ctx *bk_ctx = qtaim_ctx_create(qtaim_ctx_backend(use_ctx), qtaim_ctx_num_threads(use_ctx));
    if (!bk_ctx) {
        free(pk_to_sb); free(sbmax_idx); free(cps); free(peaks);
        if (own_c) qtaim_multipole_approx_density_destroy(own_c);
        if (own_ctx) qtaim_ctx_destroy(use_ctx);
        return QTAIM_ERR_NOMEM;
    }
    bk_ctx->guide = csrc;
    bk_ctx->has_guide = 1;

    const int32_t max_basins = prep.n_peaks + wfn->n_atoms + 32;
    qtaim_basin_flow_result *basins = (qtaim_basin_flow_result *)calloc((size_t)max_basins, sizeof(*basins));
    qtaim_density_basins_report bk_rep;
    memset(&bk_rep, 0, sizeof(bk_rep));
    int32_t n_threads = qtaim_ctx_num_threads(bk_ctx);
    if (n_threads < 1) n_threads = 1;
    qtaim_sb_collector col = {NULL, n_threads, max_basins};
    col.buckets = (qtaim_sb_bucket *)calloc((size_t)n_threads, sizeof(qtaim_sb_bucket));
    if (!basins || !col.buckets) {
        free(col.buckets); free(basins); qtaim_ctx_destroy(bk_ctx);
        free(pk_to_sb); free(sbmax_idx); free(cps); free(peaks);
        if (own_c) qtaim_multipole_approx_density_destroy(own_c);
        if (own_ctx) qtaim_ctx_destroy(use_ctx);
        return QTAIM_ERR_NOMEM;
    }
    rc = qtaim_integrate_density_basins_flow_sampled(
        bk_ctx, &wsrc, options ? options->cp_options : NULL, options ? options->flow_options : NULL,
        max_basins, basins, &bk_rep, qtaim_sb_sample_sink, &col);
    qtaim_ctx_destroy(bk_ctx);

    const int32_t nb = bk_rep.n_basins;
    if ((rc != QTAIM_OK && rc != QTAIM_ERR_CONVERGE) || nb < 1 || nb > max_basins) {
        for (int32_t t = 0; t < n_threads; ++t) { free(col.buckets[t].xyz); free(col.buckets[t].wts); free(col.buckets[t].basin); }
        free(col.buckets); free(basins);
        free(pk_to_sb); free(sbmax_idx); free(cps); free(peaks);
        if (own_c) qtaim_multipole_approx_density_destroy(own_c);
        if (own_ctx) qtaim_ctx_destroy(use_ctx);
        return (rc == QTAIM_OK || rc == QTAIM_ERR_CONVERGE) ? QTAIM_ERR_CONVERGE : rc;
    }

    int32_t *basin_to_sb = (int32_t *)malloc((size_t)nb * sizeof(int32_t));
    size_t *sb_pos = (size_t *)calloc((size_t)n_sb, sizeof(size_t));
    double *sb_nelec = (double *)calloc((size_t)n_sb, sizeof(double));
    qtaim_sb_cloud *clouds = (qtaim_sb_cloud *)calloc((size_t)n_sb, sizeof(qtaim_sb_cloud));
    qtaim_mad_poisson_ctr *ptabs = NULL;
    int32_t *ctr_to_sb = (int32_t *)calloc((size_t)wfn->n_atoms, sizeof(int32_t));

    if (!basin_to_sb || !sb_pos || !sb_nelec || !clouds || !ctr_to_sb) {
        rc = QTAIM_ERR_NOMEM; goto cleanup_all;
    }
    for (int32_t b = 0; b < nb; ++b) {
        double bd = 1e300;
        int32_t bp = 0;
        for (int32_t j = 0; j < prep.n_peaks; ++j) {
            double dx = basins[b].attractor_xyz[0] - peaks[j].xyz[0];
            double dy = basins[b].attractor_xyz[1] - peaks[j].xyz[1];
            double dz = basins[b].attractor_xyz[2] - peaks[j].xyz[2];
            double d = dx * dx + dy * dy + dz * dz;
            if (d < bd) { bd = d; bp = j; }
        }
        basin_to_sb[b] = pk_to_sb[bp];
        sb_nelec[basin_to_sb[b]] += basins[b].N;
    }
    for (int32_t A = 0; A < wfn->n_atoms; ++A) {
        double bd = 1e300;
        int32_t bp = 0;
        for (int32_t j = 0; j < prep.n_peaks; ++j) {
            double dx = wfn->atom_xyz[3 * A + 0] - peaks[j].xyz[0];
            double dy = wfn->atom_xyz[3 * A + 1] - peaks[j].xyz[1];
            double dz = wfn->atom_xyz[3 * A + 2] - peaks[j].xyz[2];
            double d = dx * dx + dy * dy + dz * dz;
            if (d < bd) { bd = d; bp = j; }
        }
        ctr_to_sb[A] = pk_to_sb[bp];
    }

    for (int32_t t = 0; t < n_threads; ++t) {
        for (size_t i = 0; i < col.buckets[t].len; ++i) {
            int32_t b = col.buckets[t].basin[i];
            if (b >= 0 && b < nb) ++clouds[basin_to_sb[b]].n_pts;
        }
    }
    for (int32_t m = 0; m < n_sb; ++m) {
        size_t n = clouds[m].n_pts ? clouds[m].n_pts : 1u;
        clouds[m].xyz = (double *)malloc(n * 3u * sizeof(double));
        clouds[m].wts = (double *)malloc(n * sizeof(double));
        clouds[m].rapprox = (double *)malloc(n * sizeof(double));
        clouds[m].rexact = compute_exact ? (double *)malloc(n * sizeof(double)) : NULL;
        if (!clouds[m].xyz || !clouds[m].wts || !clouds[m].rapprox || (compute_exact && !clouds[m].rexact)) {
            rc = QTAIM_ERR_NOMEM; goto cleanup_all;
        }
    }
    for (int32_t t = 0; t < n_threads; ++t) {
        for (size_t i = 0; i < col.buckets[t].len; ++i) {
            int32_t b = col.buckets[t].basin[i];
            if (b < 0 || b >= nb) continue;
            int32_t m = basin_to_sb[b];
            size_t pos = sb_pos[m]++;
            clouds[m].xyz[3u * pos + 0u] = col.buckets[t].xyz[3u * i + 0u];
            clouds[m].xyz[3u * pos + 1u] = col.buckets[t].xyz[3u * i + 1u];
            clouds[m].xyz[3u * pos + 2u] = col.buckets[t].xyz[3u * i + 2u];
            clouds[m].wts[pos] = col.buckets[t].wts[i];
        }
    }
    for (int32_t m = 0; m < n_sb; ++m) {
        if (clouds[m].n_pts > 0) {
            rc = qtaim_multipole_approx_density_eval(use_c, (qtaim_int)clouds[m].n_pts, clouds[m].xyz, 0, clouds[m].rapprox, NULL, NULL);
            if (rc != QTAIM_OK) goto cleanup_all;
            if (compute_exact) {
                rc = qtaim_eval_density_batch(use_ctx, wfn, (qtaim_int)clouds[m].n_pts, clouds[m].xyz, 0, 0,
                                              clouds[m].rexact, NULL, NULL, NULL, NULL, NULL);
                if (rc != QTAIM_OK) goto cleanup_all;
            }
            rc = qtaim_sb_cloud_build_cells(&clouds[m], compute_exact);
            if (rc != QTAIM_OK) goto cleanup_all;
        }
    }

    if (op_kind == QTAIM_PAIR_OP_COULOMB) {
        rc = qtaim_mad_poisson_build(use_c, &ptabs);
        if (rc != QTAIM_OK) goto cleanup_all;
    }

    int32_t total_pairs = n_sb * (n_sb + 1) / 2;
    if (n_superbasin_maxima_out) *n_superbasin_maxima_out = n_sb;
    if (n_pairs_out) *n_pairs_out = total_pairs;

    int32_t pidx = 0;
    for (int32_t a = 0; a < n_sb; ++a) {
        for (int32_t b = a; b < n_sb; ++b, ++pidx) {
            if (pidx >= max_pairs || !pairs_out) continue;
            qtaim_superbasin_op_pair *pr = &pairs_out[pidx];
            memset(pr, 0, sizeof(*pr));
            pr->superbasin_maximum_a = a;
            pr->superbasin_maximum_b = b;
            pr->n_elec_a = sb_nelec[a];
            pr->n_elec_b = sb_nelec[b];
            pr->n_pts_a = (int64_t)clouds[a].n_pts;
            pr->n_pts_b = (int64_t)clouds[b].n_pts;

            double cp_val = 0.0;
            if (op_kind == QTAIM_PAIR_OP_COULOMB && ptabs) {
                double int_a = qtaim_sb_eval_poisson_cloud(
                    use_ctx, use_c, ptabs, ctr_to_sb, wfn->atom_xyz, wfn->n_atoms, b, &clouds[a]);
                if (a == b) {
                    cp_val = int_a;
                } else {
                    double int_b = qtaim_sb_eval_poisson_cloud(
                        use_ctx, use_c, ptabs, ctr_to_sb, wfn->atom_xyz, wfn->n_atoms, a, &clouds[b]);
                    cp_val = 0.5 * (int_a + int_b);
                }
            } else {
                cp_val = NAN;
            }
            pr->approx_poisson_val = cp_val;

            double cc = 0.0, ex = 0.0;
            if (clouds[a].n_nodes > 0 && clouds[b].n_nodes > 0) {
                qtaim_sb_pair_task tasks[256];
                size_t n_tasks = 1u;
                tasks[0].ia = 0;
                tasks[0].ib = 0;
                tasks[0].mult = 1.0;
                for (int round = 0; round < 6 && n_tasks < 128u; ++round) {
                    const size_t cur_n = n_tasks;
                    int split_any = 0;
                    for (size_t ti = 0; ti < cur_n && n_tasks + 2u < 256u; ++ti) {
                        const qtaim_sb_pair_task t = tasks[ti];
                        const qtaim_sb_kdnode *na = &clouds[a].nodes[t.ia];
                        const qtaim_sb_kdnode *nb = &clouds[b].nodes[t.ib];
                        if (a == b && t.ia == t.ib) {
                            if (na->left >= 0 && na->right >= 0 && (na->end - na->begin) > 64u) {
                                tasks[ti].ia = na->left;
                                tasks[ti].ib = na->left;
                                tasks[ti].mult = 1.0;
                                tasks[n_tasks].ia = na->right;
                                tasks[n_tasks].ib = na->right;
                                tasks[n_tasks].mult = 1.0;
                                ++n_tasks;
                                tasks[n_tasks].ia = na->left;
                                tasks[n_tasks].ib = na->right;
                                tasks[n_tasks].mult = 2.0;
                                ++n_tasks;
                                split_any = 1;
                            }
                        } else {
                            const int a_int = (na->left >= 0 && na->right >= 0);
                            const int b_int = (nb->left >= 0 && nb->right >= 0);
                            if (a_int || b_int) {
                                const double ra = compute_exact ? fmax(na->radius_cart, na->radius_ex) : na->radius_cart;
                                const double rb = compute_exact ? fmax(nb->radius_cart, nb->radius_ex) : nb->radius_cart;
                                const double min_r = ra + rb;
                                const double cdx = na->xc_cart[0] - nb->xc_cart[0];
                                const double cdy = na->xc_cart[1] - nb->xc_cart[1];
                                const double cdz = na->xc_cart[2] - nb->xc_cart[2];
                                const double r12 = sqrt(cdx * cdx + cdy * cdy + cdz * cdz);
                                if (!(r12 > 1e-14 && min_r <= 0.68 * r12)) {
                                    if (a_int && (!b_int || ra >= rb)) {
                                        tasks[ti].ia = na->left;
                                        tasks[n_tasks].ia = na->right;
                                        tasks[n_tasks].ib = t.ib;
                                        tasks[n_tasks].mult = t.mult;
                                    } else {
                                        tasks[ti].ib = nb->left;
                                        tasks[n_tasks].ia = t.ia;
                                        tasks[n_tasks].ib = nb->right;
                                        tasks[n_tasks].mult = t.mult;
                                    }
                                    ++n_tasks;
                                    split_any = 1;
                                }
                            }
                        }
                    }
                    if (!split_any) break;
                }
                double *task_cc = (double *)calloc(n_tasks, sizeof(double));
                double *task_ex = compute_exact ? (double *)calloc(n_tasks, sizeof(double)) : NULL;
                if (!task_cc || (compute_exact && !task_ex)) {
                    free(task_cc); free(task_ex); rc = QTAIM_ERR_NOMEM; goto cleanup_all;
                }
                double scale_est = clouds[a].nodes[0].abs_q_cart * clouds[b].nodes[0].abs_q_cart;
                if (compute_exact) {
                    const double se = clouds[a].nodes[0].abs_q_ex * clouds[b].nodes[0].abs_q_ex;
                    if (se > scale_est) scale_est = se;
                }
                const double prune_tol = 1e-13 * scale_est;
                qtaim_sb_pair_job jb = {
                    (a == b) ? 1 : 0, op_kind, op_param, compute_exact, 0.68, prune_tol,
                    &clouds[a], &clouds[b], tasks, task_cc, task_ex
                };
                qtaim_parallel_for(use_ctx, (qtaim_int)n_tasks, qtaim_sb_pair_worker, &jb);
                for (size_t i = 0; i < n_tasks; ++i) {
                    cc += task_cc[i];
                    if (compute_exact) ex += task_ex[i];
                }
                free(task_cc);
                free(task_ex);
            }
            pr->approx_approx_val = cc;
            pr->exact_val = compute_exact ? ex : NAN;
        }
    }
    rc = (total_pairs > max_pairs) ? QTAIM_ERR_RANGE : QTAIM_OK;

cleanup_all:
    qtaim_mad_poisson_free(ptabs, wfn->n_atoms);
    if (clouds) {
        for (int32_t m = 0; m < n_sb; ++m) qtaim_sb_cloud_free(&clouds[m]);
        free(clouds);
    }
    free(ctr_to_sb);
    free(basin_to_sb); free(sb_pos); free(sb_nelec);
    for (int32_t t = 0; t < n_threads; ++t) { free(col.buckets[t].xyz); free(col.buckets[t].wts); free(col.buckets[t].basin); }
    free(col.buckets); free(basins);
    free(pk_to_sb); free(sbmax_idx); free(cps); free(peaks);
    if (own_c) qtaim_multipole_approx_density_destroy(own_c);
    if (own_ctx) qtaim_ctx_destroy(use_ctx);
    return rc;
}
