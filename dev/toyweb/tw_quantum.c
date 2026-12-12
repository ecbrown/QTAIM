/*
 * tw_quantum.c -- the toy's quantum nuclei: closed-form densities about the nuclear midpoint and about the total centre
 * of mass, and Gamma_MC = rho_e + rho_A / M_A + rho_B / M_B. None of them is the selector J0 of a clamped state, and
 * the toy computes no critical points or basins for them.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <string.h>

#include "tw.h"

#define TW_FIELDS 5

static toylc_qfield qf[TW_FIELDS];
static int32_t qst[TW_FIELDS];
static toylc_state clamped;
static int32_t clamped_st = TOYLC_EINVAL;

static double positive_or_infinite(double v) { return v > 0.0 && isfinite(v) ? v : HUGE_VAL; }

/* builds the five fields for the slot's settings; masses and force constants <= 0 stand for infinity.
 * [0..4] the toy's status of each field; [5] [6] the widths along and across; [7] Z; [8] status of the clamped state */
int tw_quantum_build(const tw_slot *w, double mass_a, double mass_b, double k_par, double k_perp, double *out)
{
    toylc_nuclear n = {{positive_or_infinite(mass_a), positive_or_infinite(mass_b)}, positive_or_infinite(k_par),
                       positive_or_infinite(k_perp)};
    double Z = NAN;
    for (int f = 0; f < TW_FIELDS; ++f) {
        qst[f] = toylc_qfield_build(&w->p, &n, f, &qf[f]);
        out[f] = qst[f];
        if (qst[f] == TOYLC_OK) Z = qf[f].Z;
    }
    double par = NAN, perp = NAN;
    toylc_nuclear_widths(&n, &par, &perp);
    double R[3] = {w->p.X[1][0] - w->p.X[0][0], w->p.X[1][1] - w->p.X[0][1], w->p.X[1][2] - w->p.X[0][2]};
    clamped_st = toylc_conditional(&w->p, R, &clamped);
    out[5] = par;
    out[6] = perp;
    out[7] = Z;
    out[8] = clamped_st;
    return 9;
}

/* field -1: the clamped J0 at R0 about the nuclear midpoint */
static double value_at(const tw_slot *w, int f, const double y[3])
{
    if (f < 0) {
        if (clamped_st != TOYLC_OK) return NAN;
        double r[3];
        for (int i = 0; i < 3; ++i) r[i] = 0.5 * (w->p.X[0][i] + w->p.X[1][i]) + y[i];
        toylc_point p;
        return toylc_eval(&clamped, r, 0, &p) == TOYLC_OK ? p.J0 : NAN;
    }
    if (f >= TW_FIELDS || qst[f] != TOYLC_OK) return NAN;
    static double o[TOYLC_NDERIV];
    return toylc_qfield_eval(&qf[f], y, 0, o) == TOYLC_OK ? o[0] : NAN;
}

/* log10 of a field on a plane through the axis, coordinates from the field's own origin; then least and greatest */
int tw_quantum_grid(const tw_slot *w, int field, double umin, double umax, double vmin, double vmax, int nu, int nv,
                    double *out)
{
    if (nu < 2 || nv < 2 || nu * nv + 2 > TW_BUFFER) return 0;
    double lo = HUGE_VAL, hi = -HUGE_VAL;
    for (int j = 0; j < nv; ++j) {
        double v = vmin + (vmax - vmin) * j / (nv - 1);
        for (int i = 0; i < nu; ++i) {
            double u = umin + (umax - umin) * i / (nu - 1), y[3];
            for (int k = 0; k < 3; ++k) y[k] = u * w->eu[k] + v * w->ev[k];
            double q = value_at(w, field, y);
            q = isfinite(q) ? (q > 1e-300 ? log10(q) : -300.0) : NAN;
            out[j * nu + i] = q;
            if (isfinite(q) && q > -299.0) {
                if (q < lo) lo = q;
                if (q > hi) hi = q;
            }
        }
    }
    out[nu * nv] = lo;
    out[nu * nv + 1] = hi;
    return nu * nv + 2;
}

/* along the axis: for each of n points u: u, clamped J0, electron about the midpoint, electron about the centre of mass,
 * nucleus A, nucleus B, Gamma_MC */
int tw_quantum_profile(const tw_slot *w, double umin, double umax, int n, double *out)
{
    if (n < 2 || 7 * n > TW_BUFFER) return 0;
    for (int i = 0; i < n; ++i) {
        double u = umin + (umax - umin) * i / (n - 1), y[3];
        for (int k = 0; k < 3; ++k) y[k] = u * w->eu[k];
        out[7 * i] = u;
        for (int f = -1; f < TW_FIELDS; ++f) out[7 * i + 2 + f] = value_at(w, f, y);
    }
    return 7 * n;
}
