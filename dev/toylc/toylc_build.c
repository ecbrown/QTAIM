/*
 * toylc_build.c -- dials to primitives.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "toylc_internal.h"

/* a primitive's tag: the dial that built it, its centre and radial function */
enum { TAG_RADIAL = 0, TAG_HF_CONTACT = 1, TAG_MULTIPLIER = 2 };
#define TAG(source, center, index) (((source) << 16) | ((center) << 8) | (index))

void toylc_params_default(toylc_params *p)
{
    memset(p, 0, sizeof *p);
    p->c = TOYLC_C_LIGHT;
    p->X[0][2] = -1.0;
    p->X[1][2] = 1.0;
    for (int n = 0; n < 2; ++n) {
        p->w_re[n] = 1.0;
        p->n_rad[n] = 1;
        p->rad[n][0] = (toylc_radial){TOYLC_GAUSS, 1.0, 1.0};
    }
    p->chi_re[0] = 1.0;
}

void toylc_spin(const toylc_params *p, double s[3])
{
    double ar = p->chi_re[0], ai = p->chi_im[0], br = p->chi_re[1], bi = p->chi_im[1];
    double n = ar * ar + ai * ai + br * br + bi * bi;
    s[0] = 2.0 * (ar * br + ai * bi) / n;
    s[1] = 2.0 * (ar * bi - ai * br) / n;
    s[2] = (ar * ar + ai * ai - br * br - bi * bi) / n;
}

double toylc_hf_eps(const double m[3], const double s[3], double c, double eta)
{
    double sm = s[0] * m[0] + s[1] * m[1] + s[2] * m[2];
    return -eta * 0.5 * TOYLC_G_ELECTRON * sm / (4.0 * TOYLC_M_PROTON * c * c);
}

static int finite3(const double *v) { return isfinite(v[0]) && isfinite(v[1]) && isfinite(v[2]); }
static double norm3(const double *v) { return hypot(hypot(v[0], v[1]), v[2]); }

/*
 * The drive modes, checked: every mode must be invertible. SHIFT: |amp| |u| max|grad g| < 0.9 with max|grad g| =
 * sqrt(2/e) / width; STRAIN: |amp| |S| max(g + |d| |grad g|) < 0.9, that maximum being 2 e^(-1/2) (1 when uniform);
 * twists and rotations always are.
 */
static int32_t build_drive(const toylc_params *p, toylc_state *s)
{
    if (p->n_drive < 0 || p->n_drive > TOYLC_MAX_DRIVE) return TOYLC_EINVAL;
    s->n_drive = p->n_drive;
    for (int m = 0; m < p->n_drive; ++m) {
        toylc_drive q = p->drive[m];
        if (q.kind < TOYLC_DRIVE_SHIFT || q.kind > TOYLC_DRIVE_ROTATE || !finite3(q.center) || !finite3(q.u) ||
            !isfinite(q.amp) || !isfinite(q.omega) || !isfinite(q.phase) || !(q.width > 0.0))
            return TOYLC_EINVAL;
        if (q.kind != TOYLC_DRIVE_ROTATE && isfinite(q.width) && (!(q.width * q.width > 0.0) || !isfinite(q.width * q.width)))
            return TOYLC_EINVAL;
        /* S acts in a strain only, and u in the other modes: the norm of a field that does not act is no reason to
         * refuse (its entries must be finite in every mode) */
        double u = norm3(q.u), sn = 0.0;
        for (int k = 0; k < 6; ++k) {
            if (!isfinite(q.S[k])) return TOYLC_EINVAL;
            if (q.kind == TOYLC_DRIVE_STRAIN) sn = hypot(sn, (k < 3 ? 1.0 : 1.41421356237309504880) * q.S[k]);
        }
        if ((q.kind != TOYLC_DRIVE_STRAIN && !isfinite(u)) || !isfinite(sn)) return TOYLC_EINVAL;
        if (q.kind == TOYLC_DRIVE_SHIFT && !(fabs(q.amp) * u * 0.8577638849607068 / q.width < 0.9)) return TOYLC_EINVAL;
        if (q.kind == TOYLC_DRIVE_STRAIN && !(fabs(q.amp) * sn * (isfinite(q.width) ? 1.2130613194252668 : 1.0) < 0.9))
            return TOYLC_EINVAL;
        if (q.kind == TOYLC_DRIVE_TWIST || q.kind == TOYLC_DRIVE_ROTATE) {
            if (!(u > 0.0)) return TOYLC_EINVAL;
            for (int k = 0; k < 3; ++k) q.u[k] /= u;
        }
        s->drive[m] = q;
    }
    return TOYLC_OK;
}

/* field by field: the struct has padding */
static int same_drive(const toylc_drive *a, const toylc_drive *b)
{
    int same = a->kind == b->kind && a->width == b->width && a->amp == b->amp && a->omega == b->omega &&
               a->phase == b->phase;
    for (int k = 0; k < 3; ++k) same &= a->center[k] == b->center[k] && a->u[k] == b->u[k];
    for (int k = 0; k < 6; ++k) same &= a->S[k] == b->S[k];
    return same;
}

static int nonzero3(const double *v) { return v[0] != 0.0 || v[1] != 0.0 || v[2] != 0.0; }

static int moving_or_magnetic_nuclei(const toylc_params *p)
{
    int moving = (nonzero3(p->v_nuc[0]) || nonzero3(p->v_nuc[1])) && (p->gaunt != 0.0 || p->breit != 0.0 || p->etf != 0.0);
    return moving || nonzero3(p->hf_moment[0]) || nonzero3(p->hf_moment[1]);
}

/* adds a_(r) = b x (r - O) / 2 to the regular potential, with London phases exp(-i a(X) . r) on the first n_base
 * primitives */
static void add_linear_potential(toylc_state *s, const double b[3], const double O[3], int32_t n_base)
{
    double A[9] = {0};
    for (int i = 0; i < 3; ++i) {
        int j = (i + 1) % 3, k = (i + 2) % 3;
        A[3 * i + j] = -0.5 * b[k];
        A[3 * i + k] = 0.5 * b[j];
    }
    for (int i = 0; i < 3; ++i) {
        for (int k = 0; k < 3; ++k) s->vp.A[3 * i + k] += A[3 * i + k];
        s->vp.a0[i] += -(A[3 * i] * O[0] + A[3 * i + 1] * O[1] + A[3 * i + 2] * O[2]);
    }
    for (int32_t n = 0; n < n_base; ++n) {
        toylc_prim *f = &s->prim[n];
        double d[3] = {f->X[0] - O[0], f->X[1] - O[1], f->X[2] - O[2]};
        double a[3] = {0.5 * (b[1] * d[2] - b[2] * d[1]), 0.5 * (b[2] * d[0] - b[0] * d[2]), 0.5 * (b[0] * d[1] - b[1] * d[0])};
        for (int k = 0; k < 3; ++k) f->vi[k] -= a[k];
        f->g0i -= a[0] * f->X[0] + a[1] * f->X[1] + a[2] * f->X[2];
    }
}

static int32_t add_source(toylc_state *s, int32_t kind, const double X[3], const double v[3], double scale, double s0)
{
    if (scale == 0.0 || !nonzero3(v)) return TOYLC_OK;
    if (!isfinite(scale) || !(s0 > 0.0) || !(s0 * s0 > 0.0) || !isfinite(s0 * s0) || s->n_src >= TOYLC_MAX_SOURCE)
        return TOYLC_EINVAL;
    toylc_source *q = &s->src[s->n_src++];
    q->kind = kind;
    memcpy(q->X, X, sizeof q->X);
    for (int k = 0; k < 3; ++k) {
        q->v[k] = scale * v[k];
        if (!isfinite(q->v[k])) return TOYLC_EINVAL;
    }
    q->s0 = s0;
    return TOYLC_OK;
}

/* the nuclei's vector potentials: all of order 1 / c^2 */
static int32_t add_sources(const toylc_params *p, toylc_state *s)
{
    if (isinf(p->c)) return TOYLC_OK;
    double c2 = p->c * p->c;
    for (int n = 0; n < 2; ++n) {
        int32_t st = add_source(s, TOYLC_SOURCE_DIPOLE, p->X[n], p->hf_moment[n], 1.0 / (2.0 * TOYLC_M_PROTON * c2), p->vp_smooth);
        if (st == TOYLC_OK) st = add_source(s, TOYLC_SOURCE_GAUNT, p->X[n], p->v_nuc[n], p->gaunt / c2, p->vp_smooth);
        if (st == TOYLC_OK) st = add_source(s, TOYLC_SOURCE_BREIT, p->X[n], p->v_nuc[n], p->breit / c2, p->vp_smooth);
        if (st != TOYLC_OK) return st;
    }
    return TOYLC_OK;
}

static int has_multipliers(const toylc_params *p)
{
    int field = p->E[0] != 0.0 || p->E[1] != 0.0 || p->E[2] != 0.0;
    return p->quad[0] != 0.0 || p->quad[1] != 0.0 || p->dip[0] != 0.0 || p->dip[1] != 0.0 ||
           (field && (p->nl2 != 0.0 || p->nl3 != 0.0 || p->mo_spin != 0.0 || p->mo_phase != 0.0));
}

/* whether every dial leaves the static state axially symmetric about a z axis through the nuclei, exactly */
static int is_axial(const toylc_params *p)
{
    int spin_axial = (p->chi_re[0] == 0.0 && p->chi_im[0] == 0.0) || (p->chi_re[1] == 0.0 && p->chi_im[1] == 0.0);
    int field_axial = (p->E[0] == 0.0 && p->E[1] == 0.0) || (p->e_polar == 0.0 && p->e_transfer == 0.0);
    return p->X[0][0] == p->X[1][0] && p->X[0][1] == p->X[1][1] && spin_axial && field_axial && p->b[0] == 0.0 &&
           p->b[1] == 0.0 && p->w_im[0] == 0.0 && p->w_im[1] == 0.0 && !has_multipliers(p) &&
           !moving_or_magnetic_nuclei(p) && p->rot[0] == 0.0 && p->rot[1] == 0.0;
}

/* one monomial's spin matrix c I + v . sigma, complex */
typedef struct {
    double cr, ci, vr[3], vi[3];
    int on;
} spin_matrix;

static void monomial_add(spin_matrix M[20], int k, int l, int m, double cr, double ci, const double *vr)
{
    if (cr == 0.0 && ci == 0.0 && (!vr || (vr[0] == 0.0 && vr[1] == 0.0 && vr[2] == 0.0))) return;
    int e[3] = {0, 0, 0};
    ++e[k];
    if (l >= 0) ++e[l];
    if (m >= 0) ++e[m];
    spin_matrix *q = &M[toylc_deriv_index(e[0], e[1], e[2])];
    q->on = 1;
    q->cr += cr;
    q->ci += ci;
    if (vr)
        for (int a = 0; a < 3; ++a) q->vr[a] += vr[a];
}

/* the multipliers of centre n as a polynomial in d with spin-matrix coefficients */
static void multipliers(const toylc_params *p, int n, spin_matrix M[20])
{
    memset(M, 0, 20 * sizeof *M);
    if (p->quad[n] != 0.0) {
        const double *a = p->quad_axis[n];
        double len = norm3(a), u[3] = {a[0] / len, a[1] / len, a[2] / len};
        for (int k = 0; k < 3; ++k)
            for (int l = k; l < 3; ++l)
                monomial_add(M, k, l, -1, p->quad[n] * (k == l ? 3.0 * u[k] * u[k] - 1.0 : 6.0 * u[k] * u[l]), 0.0, NULL);
    }
    if (p->dip[n] != 0.0) {
        const double *m = p->dip_moment[n];
        for (int k = 0; k < 3; ++k)
            for (int l = k; l < 3; ++l) {
                double v[3] = {0.0, 0.0, 0.0};
                if (k == l) {
                    for (int a = 0; a < 3; ++a) v[a] = -p->dip[n] * m[a];
                    v[k] += 3.0 * p->dip[n] * m[k];
                } else {
                    v[k] = 3.0 * p->dip[n] * m[l];
                    v[l] = 3.0 * p->dip[n] * m[k];
                }
                monomial_add(M, k, l, -1, 0.0, 0.0, v);
            }
    }
    const double *E = p->E, *bf = p->b;
    for (int k = 0; k < 3; ++k) {
        for (int l = k; l < 3; ++l) {
            monomial_add(M, k, l, -1, p->nl2 * (k == l ? 1.0 : 2.0) * E[k] * E[l], 0.0, NULL);
            for (int m = l; m < 3; ++m) {
                double times = k == m ? 1.0 : (k == l || l == m ? 3.0 : 6.0); /* orderings of d_k d_l d_m */
                monomial_add(M, k, l, m, p->nl3 * times * E[k] * E[l] * E[m], 0.0, NULL);
            }
        }
        int i = (k + 1) % 3, j = (k + 2) % 3;
        double v[3] = {p->mo_spin * E[k] * bf[0], p->mo_spin * E[k] * bf[1], p->mo_spin * E[k] * bf[2]};
        monomial_add(M, k, -1, -1, 0.0, p->mo_phase * (E[i] * bf[j] - E[j] * bf[i]), v);
    }
}

/* copies of the radial functions (the first n_base primitives), one per monomial of the multipliers */
static int32_t add_multipliers(const toylc_params *p, toylc_state *s, int32_t n_base)
{
    for (int32_t i = 0; i < n_base; ++i) {
        int n = s->prim[i].center;
        spin_matrix M[20];
        multipliers(p, n, M);
        for (int mono = 1; mono < 20; ++mono) {
            const spin_matrix *q = &M[mono];
            if (!q->on) continue;
            if (s->n_prim >= TOYLC_MAX_PRIM) return TOYLC_EINVAL;
            toylc_prim *f = &s->prim[s->n_prim++];
            *f = s->prim[i];
            f->tag = TAG(TAG_MULTIPLIER, n, (s->prim[i].tag & 0xff) * 20 + mono);
            f->deg = mono < 4 ? 1 : (mono < 10 ? 2 : 3);
            memset(f->Pr, 0, sizeof f->Pr);
            memset(f->Pi, 0, sizeof f->Pi);
            f->Pr[mono] = 1.0;
            const double *Cr = s->prim[i].Cr, *Ci = s->prim[i].Ci;
            /* (c I + v . sigma) C */
            double mr[4] = {q->cr + q->vr[2], q->vr[0] + q->vi[1], q->vr[0] - q->vi[1], q->cr - q->vr[2]};
            double mi[4] = {q->ci + q->vi[2], q->vi[0] - q->vr[1], q->vi[0] + q->vr[1], q->ci - q->vi[2]};
            for (int a = 0; a < 2; ++a) {
                f->Cr[a] = mr[2 * a] * Cr[0] - mi[2 * a] * Ci[0] + mr[2 * a + 1] * Cr[1] - mi[2 * a + 1] * Ci[1];
                f->Ci[a] = mr[2 * a] * Ci[0] + mi[2 * a] * Cr[0] + mr[2 * a + 1] * Ci[1] + mi[2 * a + 1] * Cr[1];
            }
        }
    }
    return TOYLC_OK;
}

int32_t toylc_build(const toylc_params *p, toylc_state *s)
{
    if (!(p->c > 0.0)) return TOYLC_EINVAL;
    double cn2 = 0.0;
    for (int a = 0; a < 2; ++a) cn2 += p->chi_re[a] * p->chi_re[a] + p->chi_im[a] * p->chi_im[a];
    double cn = (cn2 > 1e-290 && isfinite(cn2))
                    ? sqrt(cn2)
                    : hypot(hypot(p->chi_re[0], p->chi_im[0]), hypot(p->chi_re[1], p->chi_im[1]));
    if (!(cn > 0.0) || !isfinite(cn)) return TOYLC_EINVAL;
    if (p->n_rad[0] < 0 || p->n_rad[1] < 0 || p->n_rad[0] + p->n_rad[1] < 1) return TOYLC_EINVAL;
    if (!finite3(p->E) || !isfinite(p->e_polar) || !isfinite(p->e_transfer)) return TOYLC_EINVAL;
    if (!finite3(p->b) || !finite3(p->b_origin) || !isfinite(p->b_dia)) return TOYLC_EINVAL;
    if (!isfinite(p->nl2) || !isfinite(p->nl3) || !isfinite(p->mo_spin) || !isfinite(p->mo_phase)) return TOYLC_EINVAL;
    /* vp_smooth is squared where a vector potential acts (add_source checks it there), and a smoothing length where
     * a Slater function has one (checked below) */
    if (!(p->vp_smooth >= 0.0) || !isfinite(p->vp_smooth) || !isfinite(p->gaunt) || !isfinite(p->breit) ||
        !isfinite(p->etf) || !finite3(p->rot) || !finite3(p->rot_origin))
        return TOYLC_EINVAL;
    for (int n = 0; n < 2; ++n) {
        if (p->n_rad[n] > TOYLC_MAX_RADIAL || !finite3(p->X[n]) || !(p->smooth[n] >= 0.0) || !isfinite(p->smooth[n]) ||
            !isfinite(p->w_re[n]) || !isfinite(p->w_im[n]) || !isfinite(p->hf_eps[n]))
            return TOYLC_EINVAL;
        if (!isfinite(p->quad[n]) || !finite3(p->quad_axis[n]) || !isfinite(p->dip[n]) || !finite3(p->dip_moment[n]))
            return TOYLC_EINVAL;
        if (!finite3(p->hf_moment[n]) || !finite3(p->v_nuc[n])) return TOYLC_EINVAL;
        if (p->quad[n] != 0.0) {
            double qlen = norm3(p->quad_axis[n]);
            if (!(qlen > 0.0) || !isfinite(qlen)) return TOYLC_EINVAL;
        }
        for (int k = 0; k < p->n_rad[n]; ++k) {
            const toylc_radial *q = &p->rad[n][k];
            if ((q->kind != TOYLC_GAUSS && q->kind != TOYLC_SLATER) || !(q->expo > 0.0) || !isfinite(q->expo) ||
                !isfinite(q->coef))
                return TOYLC_EINVAL;
            if (q->kind == TOYLC_SLATER && !isfinite(p->smooth[n] * p->smooth[n])) return TOYLC_EINVAL;
        }
    }
    toylc_state out;
    memset(&out, 0, sizeof out);
    out.c = p->c;
    out.kappa = isinf(p->c) ? 0.0 : 0.25 / (p->c * p->c);
    if (!isfinite(out.kappa)) return TOYLC_EINVAL;
    memcpy(out.X, p->X, sizeof out.X);
    int32_t sd = build_drive(p, &out);
    if (sd != TOYLC_OK) return sd;
    out.axial = is_axial(p);
    /* the functions of the two centres */
    int32_t n_base = 0;
    for (int n = 0; n < 2; ++n) {
        for (int k = 0; k < p->n_rad[n]; ++k) {
            const toylc_radial *q = &p->rad[n][k];
            if (out.n_prim >= TOYLC_MAX_PRIM) return TOYLC_EINVAL;
            toylc_prim *f = &out.prim[out.n_prim++];
            f->kind = q->kind;
            f->center = n;
            f->tag = TAG(TAG_RADIAL, n, k);
            memcpy(f->X, p->X[n], sizeof f->X);
            if (q->kind == TOYLC_GAUSS) {
                f->M[0] = f->M[1] = f->M[2] = q->expo;
            } else {
                f->zeta = q->expo;
                f->a = p->smooth[n];
            }
            f->Pr[0] = 1.0;
            double wr = p->w_re[n] * q->coef, wi = p->w_im[n] * q->coef;
            for (int al = 0; al < 2; ++al) {
                double cr = p->chi_re[al] / cn, ci = p->chi_im[al] / cn;
                f->Cr[al] = wr * cr - wi * ci;
                f->Ci[al] = wr * ci + wi * cr;
            }
        }
    }
    n_base = out.n_prim;
    /* static electric field: exp(-e_polar E . d) polarises each centre's function against the field (the electron has
     * charge -1), exp(-e_transfer E . (X_N - midpoint)) moves weight to the nucleus on the side of lower E . r */
    double mid[3];
    for (int k = 0; k < 3; ++k) {
        double sum = p->X[0][k] + p->X[1][k];
        mid[k] = isfinite(sum) ? 0.5 * sum : 0.5 * p->X[0][k] + 0.5 * p->X[1][k];
    }
    for (int32_t i = 0; i < n_base; ++i) {
        toylc_prim *f = &out.prim[i];
        for (int k = 0; k < 3; ++k) {
            f->vr[k] -= p->e_polar * p->E[k];
            f->g0r -= p->e_transfer * p->E[k] * (f->X[k] - mid[k]);
        }
        /* a tilted Slater must still decay in every direction */
        if (f->kind == TOYLC_SLATER && !(norm3(f->vr) < 0.9 * f->zeta)) return TOYLC_EINVAL;
    }
    /* static magnetic field: London phase exp(-i a(X) . r) = exp(-i a(X) . d - i a(X) . X) on each centre's function,
     * the same a(r) = b x (r - O) / 2 in pi; the diamagnetic contraction across b */
    double bn = norm3(p->b);
    if (!isfinite(bn)) return TOYLC_EINVAL;
    if (bn > 0.0) {
        for (int i = 0; i < 3; ++i) {
            int j = (i + 1) % 3, k = (i + 2) % 3;
            out.vp.A[3 * i + j] = -0.5 * p->b[k];
            out.vp.A[3 * i + k] = 0.5 * p->b[j];
        }
        for (int i = 0; i < 3; ++i)
            out.vp.a0[i] = -(out.vp.A[3 * i] * p->b_origin[0] + out.vp.A[3 * i + 1] * p->b_origin[1] +
                             out.vp.A[3 * i + 2] * p->b_origin[2]);
        double h[3] = {p->b[0] / bn, p->b[1] / bn, p->b[2] / bn};
        for (int32_t n = 0; n < n_base; ++n) {
            toylc_prim *f = &out.prim[n];
            double d[3] = {f->X[0] - p->b_origin[0], f->X[1] - p->b_origin[1], f->X[2] - p->b_origin[2]};
            double a[3] = {0.5 * (p->b[1] * d[2] - p->b[2] * d[1]), 0.5 * (p->b[2] * d[0] - p->b[0] * d[2]),
                           0.5 * (p->b[0] * d[1] - p->b[1] * d[0])};
            for (int k = 0; k < 3; ++k) f->vi[k] -= a[k];
            f->g0i -= a[0] * f->X[0] + a[1] * f->X[1] + a[2] * f->X[2];
            if (p->b_dia != 0.0) {
                double add;
                if (f->kind == TOYLC_GAUSS) {
                    /* sqrt(alpha^2 + dia^2 b^2 / 16) - alpha, formed without cancellation */
                    double al = f->M[0], db = fabs(p->b_dia) * (0.25 * bn);
                    if (!isfinite(db)) return TOYLC_EINVAL;
                    double hyp = hypot(al, db);
                    if (!isfinite(hyp)) return TOYLC_EINVAL;
                    add = (db / (hyp + al)) * db;
                } else {
                    if (p->b_dia < 0.0) return TOYLC_EINVAL;
                    double bz = bn / (4.0 * f->zeta);
                    add = (p->b_dia * bz) * bz;
                }
                if (!isfinite(add)) return TOYLC_EINVAL;
                /* add (1 - h h^T) */
                for (int k = 0; k < 3; ++k) f->M[k] += add * (1.0 - h[k] * h[k]);
                f->M[3] -= add * h[0] * h[1];
                f->M[4] -= add * h[0] * h[2];
                f->M[5] -= add * h[1] * h[2];
            }
        }
    }
    /* rotation: the magnetic dial's potential and phases with b = -2 rot about rot_origin, without dilation */
    if (nonzero3(p->rot)) {
        double bb[3] = {-2.0 * p->rot[0], -2.0 * p->rot[1], -2.0 * p->rot[2]};
        add_linear_potential(&out, bb, p->rot_origin, n_base);
    }
    /* translation factors of moving nuclei: exp(i etf V . (r - midpoint)) */
    for (int32_t i = 0; i < n_base; ++i) {
        toylc_prim *f = &out.prim[i];
        const double *V = p->v_nuc[f->center];
        if (p->etf == 0.0 || !nonzero3(V)) continue;
        for (int k = 0; k < 3; ++k) {
            f->vi[k] += p->etf * V[k];
            f->g0i += p->etf * V[k] * (f->X[k] - mid[k]);
        }
    }
    int32_t sv = add_sources(p, &out);
    if (sv != TOYLC_OK) return sv;
    /* hyperfine contact response, amplitude form: copies of the nucleus' functions times eps */
    for (int32_t i = 0; i < n_base; ++i) {
        double eps = p->hf_eps[out.prim[i].center];
        if (eps == 0.0) continue;
        if (out.n_prim >= TOYLC_MAX_PRIM) return TOYLC_EINVAL;
        toylc_prim *f = &out.prim[out.n_prim++];
        *f = out.prim[i];
        f->tag = TAG(TAG_HF_CONTACT, 0, 0) | (out.prim[i].tag & 0xffff);
        f->pert = 1;
        for (int al = 0; al < 2; ++al) {
            f->Cr[al] *= eps;
            f->Ci[al] *= eps;
        }
    }
    int32_t sm = add_multipliers(p, &out, n_base);
    if (sm != TOYLC_OK) return sm;
    if (!finite3(out.vp.a0)) return TOYLC_EINVAL;
    for (int k = 0; k < 9; ++k)
        if (!isfinite(out.vp.A[k])) return TOYLC_EINVAL;
    for (int32_t i = 0; i < out.n_prim; ++i) {
        const toylc_prim *f = &out.prim[i];
        if (!finite3(f->vr) || !finite3(f->vi) || !isfinite(f->g0r) || !isfinite(f->g0i) || !isfinite(f->Cr[0]) ||
            !isfinite(f->Cr[1]) || !isfinite(f->Ci[0]) || !isfinite(f->Ci[1]))
            return TOYLC_EINVAL;
        for (int k = 0; k < 6; ++k)
            if (!isfinite(f->M[k])) return TOYLC_EINVAL;
    }
    double N0, dN;
    int32_t st = toylc_norm_closed(&out, &N0, &dN);
    if (st == TOYLC_OK) {
        if (!(N0 > 0.0) || !isfinite(N0) || !isfinite(dN) || !(N0 + dN > 0.0) || !isfinite(N0 + dN))
            return TOYLC_EINVAL;
        out.N0 = N0;
        out.dN = dN;
        out.norm_flags = TOYLC_NORM_EXACT;
        *s = out;
        return TOYLC_OK;
    }
    if (st != TOYLC_ENORM) return st;
    out.N0 = 1.0;
    out.dN = 0.0;
    out.norm_flags = TOYLC_NORM_NONE;
    *s = out;
    return st;
}

void toylc_set_norm(toylc_state *s, double N0, double dN)
{
    s->N0 = N0;
    s->dN = dN;
    s->norm_flags = TOYLC_NORM_SUPPLIED;
    s->norm_estimate = 0.0;
}

/* ---------------------------------------------------------------- the perturbation as a designated difference */
void toylc_prim_full(const toylc_prim *p, toylc_prim *f)
{
    *f = *p;
    if (!p->has_delta) return;
    for (int k = 0; k < 6; ++k) f->M[k] += p->dM[k];
    f->zeta += p->dzeta;
    if (p->da2 != 0.0) {
        double a2 = p->a * p->a + p->da2;
        f->a = a2 > 0.0 ? sqrt(a2) : 0.0;
    }
    for (int k = 0; k < 3; ++k) {
        f->vr[k] += p->dvr[k];
        f->vi[k] += p->dvi[k];
    }
    f->g0r += p->dg0r;
    f->g0i += p->dg0i;
    for (int a = 0; a < 2; ++a) {
        f->Cr[a] += p->dCr[a];
        f->Ci[a] += p->dCi[a];
    }
    f->has_delta = 0;
    memset(f->dM, 0, sizeof f->dM);
    f->dzeta = f->da2 = f->dg0r = f->dg0i = 0.0;
    memset(f->dvr, 0, sizeof f->dvr);
    memset(f->dvi, 0, sizeof f->dvi);
    memset(f->dCr, 0, sizeof f->dCr);
    memset(f->dCi, 0, sizeof f->dCi);
}

/* the same primitive of two builds: built by the same dial for the same centre and function */
static int same_function(const toylc_prim *a, const toylc_prim *b)
{
    return a->tag == b->tag && a->kind == b->kind && a->center == b->center && a->deg == b->deg &&
           toylc_same_doubles(a->X, b->X, 3) && toylc_same_doubles(a->Pr, b->Pr, 20) &&
           toylc_same_doubles(a->Pi, b->Pi, 20);
}

/* d = f - b; returns 1 if any difference is not zero, -1 if any difference overflows */
static int set_delta(toylc_prim *d, const toylc_prim *f, const toylc_prim *b)
{
    int any = 0;
    for (int k = 0; k < 6; ++k) {
        any |= (d->dM[k] = f->M[k] - b->M[k]) != 0.0;
        if (!isfinite(d->dM[k])) return -1;
    }
    any |= (d->dzeta = f->zeta - b->zeta) != 0.0;
    any |= (d->da2 = (f->a - b->a) * (f->a + b->a)) != 0.0;
    if (!isfinite(d->dzeta) || !isfinite(d->da2)) return -1;
    for (int k = 0; k < 3; ++k) {
        any |= (d->dvr[k] = f->vr[k] - b->vr[k]) != 0.0;
        any |= (d->dvi[k] = f->vi[k] - b->vi[k]) != 0.0;
        if (!isfinite(d->dvr[k]) || !isfinite(d->dvi[k])) return -1;
    }
    any |= (d->dg0r = f->g0r - b->g0r) != 0.0;
    any |= (d->dg0i = f->g0i - b->g0i) != 0.0;
    if (!isfinite(d->dg0r) || !isfinite(d->dg0i)) return -1;
    for (int a = 0; a < 2; ++a) {
        any |= (d->dCr[a] = f->Cr[a] - b->Cr[a]) != 0.0;
        any |= (d->dCi[a] = f->Ci[a] - b->Ci[a]) != 0.0;
        if (!isfinite(d->dCr[a]) || !isfinite(d->dCi[a])) return -1;
    }
    return any;
}

static int32_t build_delta(const toylc_params *full, const toylc_params *base, toylc_state *f, toylc_state *b,
                           toylc_state *d, toylc_state *s)
{
    int32_t sf = toylc_build(full, f), sb = toylc_build(base, b);
    if (sf != TOYLC_OK && sf != TOYLC_ENORM) return sf;
    if (sb != TOYLC_OK && sb != TOYLC_ENORM) return sb;
    if (!toylc_same_doubles(f->X[0], b->X[0], 3) || !toylc_same_doubles(f->X[1], b->X[1], 3)) return TOYLC_EINVAL;
    /* the drive moves both: it cannot itself be the designated change */
    if (f->n_drive != b->n_drive) return TOYLC_EINVAL;
    for (int m = 0; m < f->n_drive; ++m)
        if (!same_drive(&f->drive[m], &b->drive[m])) return TOYLC_EINVAL;
    *d = *b;
    d->axial = f->axial && b->axial;
    int used[TOYLC_MAX_PRIM] = {0};
    for (int32_t j = 0; j < d->n_prim; ++j) d->prim[j].pert = 0; /* the base's own perturbations fold into it */
    for (int32_t i = 0; i < f->n_prim; ++i) {
        int32_t j = 0;
        while (j < b->n_prim && (used[j] || !same_function(&f->prim[i], &b->prim[j]))) ++j;
        if (j < b->n_prim) {
            used[j] = 1;
            int ch = set_delta(&d->prim[j], &f->prim[i], &b->prim[j]);
            if (ch < 0) return TOYLC_EINVAL;
            d->prim[j].has_delta = ch;
        } else {
            if (d->n_prim >= TOYLC_MAX_PRIM) return TOYLC_EINVAL;
            d->prim[d->n_prim] = f->prim[i];
            d->prim[d->n_prim++].pert = 1;
        }
    }
    for (int32_t j = 0; j < b->n_prim; ++j)
        if (!used[j]) return TOYLC_EINVAL; /* the full model must hold every function of the base */
    d->c = f->c;
    d->kappa = b->kappa;
    d->kappa_delta = f->kappa - b->kappa;
    for (int k = 0; k < 3; ++k) {
        d->vpd.a0[k] = f->vp.a0[k] - b->vp.a0[k];
        if (!isfinite(d->vpd.a0[k])) return TOYLC_EINVAL;
    }
    for (int k = 0; k < 9; ++k) {
        d->vpd.A[k] = f->vp.A[k] - b->vp.A[k];
        if (!isfinite(d->vpd.A[k])) return TOYLC_EINVAL;
    }
    /* the nonlinear potentials are linear in their strengths v: the change is a source with the difference */
    int taken[TOYLC_MAX_SOURCE] = {0};
    for (int32_t i = 0; i < f->n_src; ++i) {
        toylc_source q = f->src[i];
        int32_t j = 0;
        while (j < b->n_src && (taken[j] || b->src[j].kind != q.kind || b->src[j].s0 != q.s0 ||
                                !toylc_same_doubles(b->src[j].X, q.X, 3)))
            ++j;
        if (j < b->n_src) {
            taken[j] = 1;
            for (int k = 0; k < 3; ++k) {
                q.v[k] -= b->src[j].v[k];
                if (!isfinite(q.v[k])) return TOYLC_EINVAL;
            }
            if (!nonzero3(q.v)) continue;
        }
        if (d->n_srcd >= TOYLC_MAX_SOURCE) return TOYLC_EINVAL;
        d->srcd[d->n_srcd++] = q;
    }
    for (int32_t j = 0; j < b->n_src; ++j)
        if (!taken[j]) return TOYLC_EINVAL;
    /* N0 is the base's normalisation, dN the quadrature of the change itself */
    double est = 0.0;
    if (sb != TOYLC_OK) {
        int32_t st = toylc_normalize_numeric(b, 28, &est);
        if (st != TOYLC_OK) return st;
    }
    d->N0 = b->N0 + b->dN;
    d->dN = 0.0;
    if (!(d->N0 > 0.0) || !isfinite(d->N0)) return TOYLC_EINVAL;
    double parts[2], e2 = 0.0;
    int32_t st = toylc_quadrature(d, 28, parts, &e2);
    if (st != TOYLC_OK) return st;
    d->dN = parts[1];
    d->norm_flags = TOYLC_NORM_QUADRATURE;
    d->norm_estimate = est + e2;
    if (!isfinite(d->dN) || !(d->N0 + d->dN > 0.0) || !isfinite(d->N0 + d->dN) || !isfinite(d->norm_estimate))
        return TOYLC_EINVAL;
    *s = *d;
    return TOYLC_OK;
}

/* The working builds are large states: on the heap, so that a thread of 512 KB or a WebAssembly stack holds the rest */
int32_t toylc_build_delta(const toylc_params *full, const toylc_params *base, toylc_state *s)
{
    toylc_state *work = malloc(3 * sizeof *work);
    if (!work) return TOYLC_ENOMEM;
    int32_t st = build_delta(full, base, &work[0], &work[1], &work[2], s);
    free(work);
    return st;
}

/* ---------------------------------------------------------------- presets */
static const char *const preset_names[] = {"base-gauss", "base-slater", "gatea-gauss", "gatea-gauss-tilted",
                                           "gatea-slater", "e-gauss", "e-slater", "b-gauss", "b-axial",
                                           "drive-gauss", "drive-axial", "gatea-gauss-offset", "gatea-slater-curved"};

const char *toylc_preset_name(int32_t i)
{
    return (i >= 0 && i < (int32_t)(sizeof preset_names / sizeof preset_names[0])) ? preset_names[i] : NULL;
}

/* the gate A dial: a proton moment on nucleus A only, along z, the electron spin along z */
static void hf_on_a(toylc_params *p)
{
    double s[3], m[3] = {0.0, 0.0, TOYLC_MU_PROTON};
    toylc_spin(p, s);
    p->hf_eps[0] = toylc_hf_eps(m, s, TOYLC_C_LIGHT, TOYLC_HF_ETA);
}

/* nuclei on an axis aligned with nothing: (1, 2, 2) / 3 through (0.1, -0.2, 0.3), R = 2 */
static void tilt(toylc_params *p)
{
    const double mid[3] = {0.1, -0.2, 0.3}, e[3] = {1.0 / 3.0, 2.0 / 3.0, 2.0 / 3.0};
    for (int k = 0; k < 3; ++k) {
        p->X[0][k] = mid[k] - e[k];
        p->X[1][k] = mid[k] + e[k];
    }
}

int32_t toylc_preset(const char *name, toylc_params *p)
{
    toylc_params_default(p);
    if (strcmp(name, "base-gauss") == 0) return TOYLC_OK;
    if (strcmp(name, "gatea-gauss") == 0) {
        hf_on_a(p);
        return TOYLC_OK;
    }
    if (strcmp(name, "gatea-gauss-tilted") == 0) {
        tilt(p);
        hf_on_a(p);
        return TOYLC_OK;
    }
    if (strcmp(name, "gatea-gauss-offset") == 0 || strcmp(name, "gatea-slater-curved") == 0) {
        /* unequal weights, tilted: an offset interatomic plane (Gaussians), a curved hyperboloid sheet (point-nucleus
         * Slaters at c = infinity) */
        tilt(p);
        p->w_re[1] = 0.6;
        if (strcmp(name, "gatea-slater-curved") == 0) {
            p->c = HUGE_VAL;
            for (int n = 0; n < 2; ++n) p->rad[n][0] = (toylc_radial){TOYLC_SLATER, 1.0, 1.0};
        }
        hf_on_a(p);
        return TOYLC_OK;
    }
    if (strcmp(name, "e-gauss") == 0) {
        tilt(p);
        const double E[3] = {0.02, -0.01, 0.03};
        memcpy(p->E, E, sizeof p->E);
        p->e_polar = 1.0;
        p->e_transfer = 0.5;
        return TOYLC_OK;
    }
    if (strcmp(name, "b-gauss") == 0) {
        tilt(p);
        const double b[3] = {0.08, -0.05, 0.1};
        memcpy(p->b, b, sizeof p->b);
        p->b_dia = 1.0;
        return TOYLC_OK;
    }
    if (strcmp(name, "b-axial") == 0) {
        p->b[2] = 0.1;
        p->b_dia = 1.0;
        return TOYLC_OK;
    }
    if (strcmp(name, "drive-gauss") == 0) {
        /* charge carried along the tilted axis and back, across the interatomic surface */
        tilt(p);
        hf_on_a(p);
        p->n_drive = 1;
        p->drive[0] = (toylc_drive){TOYLC_DRIVE_SHIFT, {0.1, -0.2, 0.3}, 1.0, {1.0 / 3.0, 2.0 / 3.0, 2.0 / 3.0}, {0},
                                    0.4, 1.0, 0.0};
        return TOYLC_OK;
    }
    if (strcmp(name, "drive-axial") == 0) {
        /* an axial state (axial field and spin, the gate A dial) under a deformation that breaks the axis */
        p->b[2] = 0.1;
        p->b_dia = 1.0;
        hf_on_a(p);
        p->n_drive = 2;
        p->drive[0] = (toylc_drive){TOYLC_DRIVE_SHIFT, {0.0, 0.0, 0.2}, 1.5, {0.3, 0.1, 0.0}, {0}, 0.5, 0.7, 0.0};
        p->drive[1] = (toylc_drive){TOYLC_DRIVE_TWIST, {0.1, 0.0, 0.0}, 2.0, {1.0, 1.0, 0.0}, {0}, 0.3, 1.3, 0.4};
        return TOYLC_OK;
    }
    if (strcmp(name, "e-slater") == 0) {
        /* no closed-form normalisation: call toylc_normalize_numeric after building */
        p->c = HUGE_VAL;
        for (int n = 0; n < 2; ++n) p->rad[n][0] = (toylc_radial){TOYLC_SLATER, 1.0, 1.0};
        const double E[3] = {0.02, -0.01, 0.03};
        memcpy(p->E, E, sizeof p->E);
        p->e_polar = 1.0;
        p->e_transfer = 0.5;
        return TOYLC_OK;
    }
    if (strcmp(name, "base-slater") == 0 || strcmp(name, "gatea-slater") == 0) {
        /* point-nucleus 1s Slaters; nonrelativistic, because the exact surface needs it (TOY_LC.md) */
        p->c = HUGE_VAL;
        for (int n = 0; n < 2; ++n) p->rad[n][0] = (toylc_radial){TOYLC_SLATER, 1.0, 1.0};
        if (name[0] == 'g') hf_on_a(p);
        return TOYLC_OK;
    }
    return TOYLC_EINVAL;
}
