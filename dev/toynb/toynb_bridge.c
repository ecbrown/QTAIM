/*
 * toynb_bridge.c -- a flat C17 interface to the toy (dev/toylc) and to its gate A reference, for the agreement check
 * of the Community post (CheckAgainstC.wls) through ForeignFunctionLoad. Only double, int32_t, int64_t and pointers
 * cross the interface. The toy and the reference are compiled apart, each with its own headers, as in dev/toylc.
 * No mutable global state: a state is an allocated copy that evaluation only reads.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "toylc.h"
#include "toylc_ref_gatea.h"

#if defined(_WIN32)
#define TNB_API __declspec(dllexport)
#else
#define TNB_API __attribute__((visibility("default")))
#endif

/*
 * The parameter vector: what the post's states use of toylc_params, one radial function per centre and at most one
 * drive mode. c = -1 stands for c = infinity.
 */
enum {
    P_C = 0,       /* 1 */
    P_X = 1,       /* 6: A then B */
    P_WRE = 7,     /* 2 */
    P_WIM = 9,     /* 2 */
    P_RAD = 11,    /* 6: kind, exponent, coefficient of A, then of B */
    P_SMOOTH = 17, /* 2 */
    P_CHIRE = 19,  /* 2 */
    P_CHIIM = 21,  /* 2 */
    P_HF = 23,     /* 2 */
    P_E = 25,      /* 3 */
    P_EPOL = 28,   /* 1 */
    P_ETRA = 29,   /* 1 */
    P_B = 30,      /* 3 */
    P_BORIG = 33,  /* 3 */
    P_BDIA = 36,   /* 1 */
    P_NDRIVE = 37, /* 1: 0 or 1 */
    P_DRIVE = 38,  /* 11: kind, centre (3), width, u (3), amp, omega, phase */
    P_COUNT = 49
};

typedef struct { const char *name; int32_t offset, count; } tnb_field;
static const tnb_field fields[] = {{"c", P_C, 1},         {"X", P_X, 6},          {"wre", P_WRE, 2},
                                   {"wim", P_WIM, 2},     {"radial", P_RAD, 6},   {"smooth", P_SMOOTH, 2},
                                   {"chire", P_CHIRE, 2}, {"chiim", P_CHIIM, 2},  {"hfeps", P_HF, 2},
                                   {"E", P_E, 3},         {"epolar", P_EPOL, 1},  {"etransfer", P_ETRA, 1},
                                   {"b", P_B, 3},         {"borigin", P_BORIG, 3}, {"bdia", P_BDIA, 1},
                                   {"ndrive", P_NDRIVE, 1}, {"drive", P_DRIVE, 11}};

TNB_API int32_t tnb_param_count(void) { return P_COUNT; }

/* the i-th field of the parameter vector; the name is copied into name (capacity cap). -1 past the end */
TNB_API int32_t tnb_field_info(int32_t i, uint8_t *name, int32_t cap, int32_t *offset_count)
{
    if (i < 0 || i >= (int32_t)(sizeof fields / sizeof fields[0]) || cap < 1) return -1;
    size_t n = strlen(fields[i].name);
    if (n >= (size_t)cap) n = (size_t)cap - 1;
    memcpy(name, fields[i].name, n);
    name[n] = 0;
    offset_count[0] = fields[i].offset;
    offset_count[1] = fields[i].count;
    return (int32_t)n;
}

TNB_API double tnb_constant(int32_t id)
{
    const double v[5] = {TOYLC_C_LIGHT, TOYLC_M_PROTON, TOYLC_MU_PROTON, TOYLC_G_ELECTRON, TOYLC_HF_ETA};
    return id >= 0 && id < 5 ? v[id] : NAN;
}

static void unpack(const double *v, toylc_params *p)
{
    toylc_params_default(p);
    p->c = v[P_C] < 0.0 ? HUGE_VAL : v[P_C];
    for (int n = 0; n < 2; ++n) {
        for (int k = 0; k < 3; ++k) p->X[n][k] = v[P_X + 3 * n + k];
        p->w_re[n] = v[P_WRE + n];
        p->w_im[n] = v[P_WIM + n];
        p->n_rad[n] = 1;
        p->rad[n][0] = (toylc_radial){(int32_t)v[P_RAD + 3 * n], v[P_RAD + 3 * n + 1], v[P_RAD + 3 * n + 2]};
        p->smooth[n] = v[P_SMOOTH + n];
        p->chi_re[n] = v[P_CHIRE + n];
        p->chi_im[n] = v[P_CHIIM + n];
        p->hf_eps[n] = v[P_HF + n];
    }
    for (int k = 0; k < 3; ++k) {
        p->E[k] = v[P_E + k];
        p->b[k] = v[P_B + k];
        p->b_origin[k] = v[P_BORIG + k];
    }
    p->e_polar = v[P_EPOL];
    p->e_transfer = v[P_ETRA];
    p->b_dia = v[P_BDIA];
    p->n_drive = v[P_NDRIVE] != 0.0;
    if (p->n_drive) {
        const double *d = v + P_DRIVE;
        p->drive[0] = (toylc_drive){(int32_t)d[0], {d[1], d[2], d[3]}, d[4], {d[5], d[6], d[7]}, {0}, d[8], d[9], d[10]};
    }
}

/* a toy preset as a parameter vector; -1 where the vector cannot hold it */
TNB_API int32_t tnb_preset(int32_t i, uint8_t *name, int32_t cap, double *v)
{
    const char *s = toylc_preset_name(i);
    toylc_params p;
    if (!s || cap < 1 || toylc_preset(s, &p) != TOYLC_OK) return -1;
    size_t n = strlen(s);
    if (n >= (size_t)cap) return -1;
    memcpy(name, s, n + 1);
    if (p.n_rad[0] != 1 || p.n_rad[1] != 1 || p.n_drive > 1) return -2;
    memset(v, 0, P_COUNT * sizeof *v);
    v[P_C] = isinf(p.c) ? -1.0 : p.c;
    for (int m = 0; m < 2; ++m) {
        for (int k = 0; k < 3; ++k) v[P_X + 3 * m + k] = p.X[m][k];
        v[P_WRE + m] = p.w_re[m];
        v[P_WIM + m] = p.w_im[m];
        v[P_RAD + 3 * m] = p.rad[m][0].kind;
        v[P_RAD + 3 * m + 1] = p.rad[m][0].expo;
        v[P_RAD + 3 * m + 2] = p.rad[m][0].coef;
        v[P_SMOOTH + m] = p.smooth[m];
        v[P_CHIRE + m] = p.chi_re[m];
        v[P_CHIIM + m] = p.chi_im[m];
        v[P_HF + m] = p.hf_eps[m];
    }
    for (int k = 0; k < 3; ++k) {
        v[P_E + k] = p.E[k];
        v[P_B + k] = p.b[k];
        v[P_BORIG + k] = p.b_origin[k];
    }
    v[P_EPOL] = p.e_polar;
    v[P_ETRA] = p.e_transfer;
    v[P_BDIA] = p.b_dia;
    v[P_NDRIVE] = p.n_drive;
    if (p.n_drive) {
        const toylc_drive *d = &p.drive[0];
        double *o = v + P_DRIVE;
        o[0] = d->kind;
        for (int k = 0; k < 3; ++k) o[1 + k] = d->center[k], o[5 + k] = d->u[k];
        o[4] = d->width;
        o[8] = d->amp;
        o[9] = d->omega;
        o[10] = d->phase;
    }
    return 0;
}

/* a built state (TOYLC_OK, or TOYLC_ENORM normalised by quadrature); NULL on failure, the status in *status */
TNB_API void *tnb_state_new(const double *v, int32_t *status)
{
    toylc_params p;
    unpack(v, &p);
    toylc_state *s = malloc(sizeof *s);
    if (!s) {
        *status = TOYLC_EINVAL;
        return NULL;
    }
    int32_t st = toylc_build(&p, s);
    if (st == TOYLC_ENORM) {
        double estimate;
        st = toylc_normalize_numeric(s, 28, &estimate);
    }
    *status = st;
    if (st != TOYLC_OK) {
        free(s);
        return NULL;
    }
    return s;
}

TNB_API void tnb_state_free(void *s) { free(s); }

/* N0 + dN and the normalisation flag */
TNB_API void tnb_state_norm(const void *s, double *out)
{
    const toylc_state *t = s;
    out[0] = t->N0 + t->dN;
    out[1] = t->norm_flags;
}

#define TNB_RECORD 28
/*
 * n points at time t, derivative order 0 to 3; per point: J0, g (3), H (6), dJ0, dg (3), dH (6), j (3), dj (3), J0t,
 * source. Returns the first status other than TOYLC_OK.
 */
TNB_API int32_t tnb_eval(const void *s, double t, int64_t n, const double *xyz, int32_t order, double *out)
{
    toylc_state u = *(const toylc_state *)s;
    toylc_set_time(&u, t);
    int32_t status = TOYLC_OK;
    for (int64_t i = 0; i < n; ++i) {
        toylc_point p;
        int32_t st = toylc_eval(&u, xyz + 3 * i, order, &p);
        if (st != TOYLC_OK && status == TOYLC_OK) status = st;
        double *o = out + TNB_RECORD * i;
        o[0] = p.J0;
        memcpy(o + 1, p.g, sizeof p.g);
        memcpy(o + 4, p.H, sizeof p.H);
        o[10] = p.dJ0;
        memcpy(o + 11, p.dg, sizeof p.dg);
        memcpy(o + 14, p.dH, sizeof p.dH);
        memcpy(o + 20, p.j, sizeof p.j);
        memcpy(o + 23, p.dj, sizeof p.dj);
        o[26] = p.J0t;
        o[27] = p.source;
    }
    return status;
}

/* all derivatives of J0 to the given order (84 values at order 6), in the toy's component order */
TNB_API int32_t tnb_jet(const void *s, const double *xyz, int32_t order, double *J0)
{
    toylc_jet_out o;
    int32_t st = toylc_eval_jet(s, xyz, order, &o);
    if (st != TOYLC_OK) return st;
    memcpy(J0, o.J0, (size_t)((order + 1) * (order + 2) * (order + 3) / 6) * sizeof *J0);
    return TOYLC_OK;
}

/* critical points of the toy: per point x (3), J0, signature, flags; returns the number found */
TNB_API int32_t tnb_find_cps(const void *s, int32_t max, double *out)
{
    toylc_cp cp[64];
    int32_t n = toylc_find_cps(s, 0, NULL, cp, max < 64 ? max : 64);
    for (int32_t k = 0; k < n; ++k) {
        double *o = out + 6 * k;
        memcpy(o, cp[k].x, sizeof cp[k].x);
        o[3] = cp[k].J0;
        o[4] = cp[k].signature;
        o[5] = cp[k].flags;
    }
    return n;
}

/* the reference's case: family, exponent, XA (3), XB (3), wA, wB, epsA, epsB, c (-1: infinity) */
static void to_case(const double *v, refga_case *c)
{
    c->family = (int)v[0];
    c->expo = v[1];
    memcpy(c->XA, v + 2, sizeof c->XA);
    memcpy(c->XB, v + 5, sizeof c->XB);
    c->wA = v[8];
    c->wB = v[9];
    c->epsA = v[10];
    c->epsB = v[11];
    c->c = v[12] < 0.0 ? HUGE_VAL : v[12];
}

/* u_s, u_max (2), norm, obs (N, M, Q by atom A, B) */
TNB_API int32_t tnb_ref_at(const double *v, double *out)
{
    refga_case c;
    refga_values r;
    to_case(v, &c);
    if (refga_at(&c, &r)) return -1;
    out[0] = r.u_s;
    out[1] = r.u_max[0];
    out[2] = r.u_max[1];
    out[3] = r.norm;
    for (int k = 0; k < 3; ++k)
        for (int a = 0; a < 2; ++a) out[4 + 2 * k + a] = r.obs[k][a];
    return 0;
}

/* du_s, then change, fixed and swept (each N, M, Q by atom A, B) */
TNB_API int32_t tnb_ref_change(const double *v, double *out)
{
    refga_case c;
    refga_change r;
    to_case(v, &c);
    if (refga_change_of(&c, &r)) return -1;
    out[0] = r.du_s;
    for (int k = 0; k < 3; ++k)
        for (int a = 0; a < 2; ++a) {
            out[1 + 2 * k + a] = r.d[k][a];
            out[7 + 2 * k + a] = r.fixed[k][a];
            out[13 + 2 * k + a] = r.shift[k][a];
        }
    return 0;
}
