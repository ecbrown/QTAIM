/*
 * toylc_ref_gatea.c -- closed forms for two equal-exponent functions; see the header.
 *
 * Gaussians: the product g_X g_Y = exp(-2 alpha h^2) exp(-2 alpha (w^2 + s^2)) with m = (u_X + u_Y) / 2,
 * h = (u_X - u_Y) / 2, w = u - m, and grad g_X . grad g_Y = 4 alpha^2 (s^2 + w^2 - h^2) g_X g_Y. Integrating over the
 * planes u = const and then over a half space needs only int w^n exp(-2 alpha w^2), n <= 3 (error function).
 * Surface: d(psi)/du vanishes on the whole plane where ln(c_A / c_B) + 2 atanh(u / d) - 4 alpha d u = 0 (d = R / 2);
 * there grad J0 is tangent to the plane for every c.
 *
 * Slaters: in prolate spheroidal coordinates xi = (r_A + r_B) / R, eta = (r_A - r_B) / R,
 *   psi = exp(-q xi / 2) (c_A exp(-q eta / 2) + c_B exp(q eta / 2)),   q = zeta R,
 * so the surface is eta = ln(c_A / c_B) / q. The xi integrals are elementary; the eta integrals of exponential times
 * polynomial are taken by 48-point Gauss-Legendre quadrature on panels across which the exponent varies by at most
 * REF_PANEL, which is exact to rounding for these entire functions; zeta R above REF_ZRMAX is refused.
 * Refused as well: Gaussian cases so close to the bifurcation of the surface and a maximum that double precision does
 * not give them to about 1e-12 (|d g / du| d < REF_SLOPE for the surface equation g at the surface or a maximum).
 * Reported (REFGA_BELOW_RANGE): changes whose swept or surface parts fall below the normal double range.
 * SPDX-License-Identifier: MIT
 */
#include <float.h>
#include <math.h>

#include "toylc_ref_gatea.h"

#define REF_PI 3.14159265358979323846
#define NGL 48
#define REF_PANEL 60.0
#define REF_ZRMAX 600.0 /* beyond it the overlap terms, of order exp(-zeta R), approach the end of the double range */
#define REF_SLOPE 2e-3

enum { LOWER, UPPER, WHOLE, PLANE };

static void gauss_legendre(int n, double *x, double *w)
{
    for (int i = 0; i < n; ++i) {
        double z = cos(REF_PI * (i + 0.75) / (n + 0.5)), dp = 1.0;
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

typedef struct frame { double R, d, mid[3], e[3]; } frame;

static int make_frame(const refga_case *c, frame *f)
{
    double R2 = 0.0;
    for (int k = 0; k < 3; ++k) {
        f->mid[k] = 0.5 * (c->XA[k] + c->XB[k]);
        f->e[k] = c->XB[k] - c->XA[k];
        R2 += f->e[k] * f->e[k];
    }
    if (!(R2 > 0.0)) return -1;
    f->R = sqrt(R2);
    f->d = 0.5 * f->R;
    for (int k = 0; k < 3; ++k) f->e[k] /= f->R;
    if (!(c->expo > 0.0) || !(c->wA > 0.0) || !(c->wB > 0.0) || !(c->epsA > -1.0) || !(c->epsB > -1.0)) return -1;
    if (c->family == REFGA_GAUSS) {
        if (!(c->c * c->c > 0.5 * c->expo) || !(2.0 * c->expo * f->d * f->d > 1.0)) return -1;
    } else if (c->family == REFGA_SLATER) {
        if (!isinf(c->c) || !(c->expo * f->R <= REF_ZRMAX)) return -1;
    } else {
        return -1;
    }
    return 0;
}

/* ---- Gaussian pair integrals: int over the part of space (or the plane at u) of (g_X g_Y + kappa grad . grad) o */
static void gauss_pair(const refga_case *c, const frame *f, int X, int Y, int part, double u, double S[REFGA_NOBS])
{
    double a = c->expo, kappa = isinf(c->c) ? 0.0 : 0.25 / (c->c * c->c);
    double uX = X ? f->d : -f->d, uY = Y ? f->d : -f->d, m = 0.5 * (uX + uY), h = 0.5 * (uX - uY);
    double w = u - m, e = exp(-2.0 * a * w * w), I[4];
    if (part == PLANE) {
        I[0] = e; I[1] = w * e; I[2] = w * w * e; I[3] = w * w * w * e;
    } else if (part == WHOLE) {
        I[0] = sqrt(REF_PI / (2.0 * a)); I[1] = 0.0; I[2] = I[0] / (4.0 * a); I[3] = 0.0;
    } else {
        double sg = part == LOWER ? 1.0 : -1.0;
        I[0] = 0.5 * sqrt(REF_PI / (2.0 * a)) * erfc(-sg * sqrt(2.0 * a) * w);
        I[1] = -sg * e / (4.0 * a);
        I[2] = (I[0] - sg * w * e) / (4.0 * a);
        I[3] = -sg * e * (w * w / (4.0 * a) + 1.0 / (8.0 * a * a));
    }
    double pre = exp(-2.0 * a * h * h);
    double mI0 = m * I[0] + I[1];                 /* int (m + w) */
    double mI2 = m * I[2] + I[3];                 /* int (m + w) w^2 */
    S[REFGA_N] = pre * (REF_PI / (2.0 * a) * I[0] + kappa * REF_PI * (I[0] + 2.0 * a * (I[2] - h * h * I[0])));
    S[REFGA_M] = pre * (REF_PI / (2.0 * a) * mI0 + kappa * REF_PI * (mI0 + 2.0 * a * (mI2 - h * h * mI0)));
    S[REFGA_Q] = pre * (REF_PI / (4.0 * a * a) * I[0] + kappa * REF_PI * (I[0] / a + I[2] - h * h * I[0]));
}

/* ---- Slater pair integrals: over eta in [lo, hi], or (part == PLANE) the integrand per unit eta at u = eta */
static void slater_integrand(const refga_case *c, const frame *f, int X, int Y, double eta, double S[REFGA_NOBS])
{
    /* with X_n = int_1^inf xi^n exp(-q xi) dxi = exp(-q) / q times a polynomial in 1 / q, the combinations
     * X_2 - eta^2 X_0, X_3 - eta^2 X_1 and X_4 - (1 + eta^2) X_2 + eta^2 X_0 written with positive terms only (at large
     * q they cancel to order 1 / q^2); g = 1 - eta^2 */
    double q = c->expo * f->R, iq = 1.0 / q, g = (1.0 - eta) * (1.0 + eta);
    double ex = (X == Y) ? -q * (X ? 1.0 - eta : 1.0 + eta) : -q; /* the exponent of the pair, times exp(-q) */
    double pre = 2.0 * REF_PI * f->R * f->R * f->R / 8.0 * exp(ex) * iq;
    S[REFGA_N] = pre * (g + iq * (2.0 + 2.0 * iq));
    S[REFGA_M] = pre * f->d * eta * (g * (1.0 + iq) + iq * (2.0 + iq * (6.0 + 6.0 * iq)));
    S[REFGA_Q] = pre * f->d * f->d * g * iq * (2.0 * g + iq * (8.0 + 2.0 * g + iq * (24.0 + 24.0 * iq)));
}
static void slater_pair(const refga_case *c, const frame *f, int X, int Y, double lo, double hi, double S[REFGA_NOBS])
{
    double x[NGL], w[NGL], t[REFGA_NOBS];
    gauss_legendre(NGL, x, w);
    for (int k = 0; k < REFGA_NOBS; ++k) S[k] = 0.0;
    /* the exponent q eta varies by q (hi - lo) */
    int np = (int)ceil(c->expo * f->R * fabs(hi - lo) / REF_PANEL);
    if (np < 1) np = 1;
    for (int p = 0; p < np; ++p) {
        double a = p == 0 ? lo : lo + (hi - lo) * p / np, b = p == np - 1 ? hi : lo + (hi - lo) * (p + 1) / np;
        for (int i = 0; i < NGL; ++i) {
            slater_integrand(c, f, X, Y, 0.5 * (a + b) + 0.5 * (b - a) * x[i], t);
            for (int k = 0; k < REFGA_NOBS; ++k) S[k] += 0.5 * (b - a) * w[i] * t[k];
        }
    }
}

/*
 * Sum over pairs with coefficients q[X][Y]. part LOWER: basin A of a surface at s (Gaussian: plane u = s; Slater:
 * eta = s); UPPER: basin B; WHOLE; PLANE: the integrand per unit s on the surface.
 */
static void assemble(const refga_case *c, const frame *f, double q[2][2], int part, double s, double out[REFGA_NOBS])
{
    for (int k = 0; k < REFGA_NOBS; ++k) out[k] = 0.0;
    for (int X = 0; X < 2; ++X)
        for (int Y = 0; Y < 2; ++Y) {
            double S[REFGA_NOBS];
            if (c->family == REFGA_GAUSS) gauss_pair(c, f, X, Y, part, s, S);
            else if (part == PLANE) slater_integrand(c, f, X, Y, s, S);
            else slater_pair(c, f, X, Y, part == UPPER ? s : -1.0, part == LOWER ? s : 1.0, S);
            for (int k = 0; k < REFGA_NOBS; ++k) out[k] += q[X][Y] * S[k];
        }
}

/* the Gaussian surface equation and its derivative; L = ln(c_A / c_B) */
static double surf_dg(const refga_case *c, const frame *f, double u)
{
    return 2.0 * f->d / (f->d * f->d - u * u) - 4.0 * c->expo * f->d;
}
/* surface of the weights (a, b): the parameter s (Gaussian: u; Slater: eta) */
static int surface_of(const refga_case *c, const frame *f, double a, double b, double *s)
{
    double L = log(a / b);
    if (c->family == REFGA_SLATER) {
        *s = L / (c->expo * f->R);
        return fabs(*s) < 1.0 ? 0 : -1;
    }
    double u = -L / (2.0 / f->d - 4.0 * c->expo * f->d);
    int found = 0;
    for (int it = 0; it < 100 && !found; ++it) {
        if (!(fabs(u) < f->d) || !(surf_dg(c, f, u) < 0.0)) return -1;
        double step = (L + 2.0 * atanh(u / f->d) - 4.0 * c->expo * f->d * u) / surf_dg(c, f, u);
        u -= step;
        found = fabs(step) <= 1e-17 * f->d;
    }
    *s = u;
    if (!found && !(fabs(L + 2.0 * atanh(u / f->d) - 4.0 * c->expo * f->d * u) < 1e-14)) return -1;
    return surf_dg(c, f, u) * f->d <= -REF_SLOPE ? 0 : -1;
}
/* change of the surface parameter when L changes by dL, solved for the change itself */
static int surface_change(const refga_case *c, const frame *f, double s0, double dL, double *ds)
{
    if (c->family == REFGA_SLATER) {
        *ds = dL / (c->expo * f->R);
        return fabs(s0 + *ds) < 1.0 ? 0 : -1;
    }
    double d = f->d, x = -dL / surf_dg(c, f, s0);
    for (int it = 0; it < 100; ++it) {
        if (!(fabs(s0 + x) < d) || !(surf_dg(c, f, s0 + x) < 0.0)) return -1;
        double h = dL + 2.0 * atanh(x * d / (d * d - s0 * (s0 + x))) - 4.0 * c->expo * d * x;
        double step = h / surf_dg(c, f, s0 + x);
        x -= step;
        if (fabs(step) <= 2.3e-16 * fabs(x) || step == 0.0) break;
    }
    *ds = x;
    if (!(fabs(s0 + x) < d) || !(surf_dg(c, f, s0 + x) * d <= -REF_SLOPE)) return -1;
    double h = dL + 2.0 * atanh(x * d / (d * d - s0 * (s0 + x))) - 4.0 * c->expo * d * x;
    return fabs(h) <= 1e-13 * (fabs(dL) + 4.0 * c->expo * d * fabs(x)) ? 0 : -1;
}

/*
 * The root of F(u) = c_A (d + u) exp(-4 alpha d u) - c_B (d - u) between a nucleus and the surface: a maximum. F(-d) is
 * negative and F(d) positive without evaluating there, where the exponential leaves the double range once 4 alpha d^2
 * passes about 700; the end next to the surface (inner) must have the other sign. -1 if it does not, or if the root is
 * too close to merging with the surface.
 */
static int gauss_maximum(const refga_case *c, const frame *f, double a, double b, double inner, int upper, double *u)
{
    double fin = a * (f->d + inner) * exp(-4.0 * c->expo * f->d * inner) - b * (f->d - inner);
    double lo = upper ? inner : -f->d, hi = upper ? f->d : inner; /* F < 0 at lo, > 0 at hi */
    if (!(lo < hi) || (upper ? !(fin < 0.0) : !(fin > 0.0))) return -1;
    for (int it = 0; it < 200; ++it) {
        double m = 0.5 * (lo + hi);
        double fm = a * (f->d + m) * exp(-4.0 * c->expo * f->d * m) - b * (f->d - m);
        if (fm > 0.0) hi = m;
        else lo = m;
    }
    *u = 0.5 * (lo + hi);
    return surf_dg(c, f, *u) * f->d >= REF_SLOPE ? 0 : -1;
}

int refga_at(const refga_case *c, refga_values *v)
{
    frame f;
    if (make_frame(c, &f)) return -1;
    double a = c->wA * (1.0 + c->epsA), b = c->wB * (1.0 + c->epsB), s;
    if (surface_of(c, &f, a, b, &s)) return -1;
    double q[2][2] = {{a * a, a * b}, {b * a, b * b}};
    double tot[REFGA_NOBS], lo[REFGA_NOBS], hi[REFGA_NOBS];
    assemble(c, &f, q, WHOLE, s, tot);
    assemble(c, &f, q, LOWER, s, lo);
    assemble(c, &f, q, UPPER, s, hi);
    v->norm = tot[REFGA_N];
    for (int k = 0; k < REFGA_NOBS; ++k) {
        v->obs[k][0] = lo[k] / tot[REFGA_N];
        v->obs[k][1] = hi[k] / tot[REFGA_N];
    }
    if (c->family == REFGA_GAUSS) {
        v->u_s = s;
        if (gauss_maximum(c, &f, a, b, s - 1e-6 * f.d, 0, &v->u_max[0]) ||
            gauss_maximum(c, &f, a, b, s + 1e-6 * f.d, 1, &v->u_max[1]))
            return -1;
    } else {
        v->u_s = s * f.d;
        v->u_max[0] = -f.d;
        v->u_max[1] = f.d;
    }
    return 0;
}

int refga_change_of(const refga_case *c, refga_change *o)
{
    frame f;
    if (make_frame(c, &f)) return -1;
    double a0 = c->wA, b0 = c->wB, a = a0 * (1.0 + c->epsA), b = b0 * (1.0 + c->epsB), s0, ds;
    double dL = log1p(c->epsA) - log1p(c->epsB), dL1 = c->epsA - c->epsB;
    if (surface_of(c, &f, a0, b0, &s0) || surface_change(c, &f, s0, dL, &ds)) return -1;
    const double e[2] = {c->epsA, c->epsB}, w[2] = {a0, b0}, wp[2] = {a, b};
    double q0[2][2], qd[2][2], q1[2][2], qp[2][2]; /* unperturbed, change, first-order change, perturbed */
    for (int X = 0; X < 2; ++X)
        for (int Y = 0; Y < 2; ++Y) {
            q0[X][Y] = w[X] * w[Y];
            qd[X][Y] = w[X] * w[Y] * (e[X] + e[Y] + e[X] * e[Y]);
            q1[X][Y] = w[X] * w[Y] * (e[X] + e[Y]);
            qp[X][Y] = wp[X] * wp[Y];
        }
    double T0[REFGA_NOBS], Td[REFGA_NOBS], T1[REFGA_NOBS];
    assemble(c, &f, q0, WHOLE, s0, T0);
    assemble(c, &f, qd, WHOLE, s0, Td);
    assemble(c, &f, q1, WHOLE, s0, T1);
    double N0 = T0[REFGA_N], dN = Td[REFGA_N], N = N0 + dN;
    /* the swept region: Gauss-Legendre in the surface parameter from s0 over ds */
    double x[20], gw[20], slab[REFGA_NOBS] = {0.0, 0.0, 0.0}, plane0[REFGA_NOBS];
    gauss_legendre(20, x, gw);
    for (int i = 0; i < 20; ++i) {
        double t[REFGA_NOBS];
        assemble(c, &f, qp, PLANE, s0 + 0.5 * ds * (1.0 + x[i]), t);
        for (int k = 0; k < REFGA_NOBS; ++k) slab[k] += 0.5 * ds * gw[i] * t[k];
    }
    assemble(c, &f, q0, PLANE, s0, plane0);
    double lin_ds = c->family == REFGA_SLATER ? dL1 / (c->expo * f.R) : -dL1 / surf_dg(c, &f, s0);
    double scale = c->family == REFGA_SLATER ? f.d : 1.0;
    o->du_s = scale * ds;
    o->lin_du_s = scale * lin_ds;
    for (int atom = 0; atom < 2; ++atom) {
        double R0[REFGA_NOBS], Rd[REFGA_NOBS], R1[REFGA_NOBS], sign = atom ? -1.0 : 1.0;
        assemble(c, &f, q0, atom ? UPPER : LOWER, s0, R0);
        assemble(c, &f, qd, atom ? UPPER : LOWER, s0, Rd);
        assemble(c, &f, q1, atom ? UPPER : LOWER, s0, R1);
        for (int k = 0; k < REFGA_NOBS; ++k) {
            o->fixed[k][atom] = (Rd[k] * N0 - R0[k] * dN) / (N0 * N);
            o->shift[k][atom] = sign * slab[k] / N;
            o->d[k][atom] = o->fixed[k][atom] + o->shift[k][atom];
            o->lin_fixed[k][atom] = (R1[k] * N0 - R0[k] * T1[REFGA_N]) / (N0 * N0);
            o->lin_shift[k][atom] = sign * lin_ds * plane0[k] / N0;
            o->lin[k][atom] = o->lin_fixed[k][atom] + o->lin_shift[k][atom];
        }
    }
    /* the swept and surface parts of N and Q cannot vanish while the surface moves: below the normal range they carry
     * no digits (M can vanish by symmetry and is not judged) */
    int below = 0;
    if (ds != 0.0) below |= fabs(slab[REFGA_N] / N) < DBL_MIN || fabs(slab[REFGA_Q] / N) < DBL_MIN;
    if (lin_ds != 0.0)
        below |= fabs(lin_ds * plane0[REFGA_N] / N0) < DBL_MIN || fabs(lin_ds * plane0[REFGA_Q] / N0) < DBL_MIN;
    return below ? REFGA_BELOW_RANGE : 0;
}

double refga_level(const refga_case *c, const double r[3])
{
    frame f;
    double s;
    if (make_frame(c, &f) || surface_of(c, &f, c->wA * (1.0 + c->epsA), c->wB * (1.0 + c->epsB), &s)) return NAN;
    if (c->family == REFGA_GAUSS)
        return (r[0] - f.mid[0]) * f.e[0] + (r[1] - f.mid[1]) * f.e[1] + (r[2] - f.mid[2]) * f.e[2] - s;
    double rA = 0.0, rB = 0.0;
    for (int k = 0; k < 3; ++k) {
        rA += (r[k] - c->XA[k]) * (r[k] - c->XA[k]);
        rB += (r[k] - c->XB[k]) * (r[k] - c->XB[k]);
    }
    return (sqrt(rA) - sqrt(rB)) / f.R - s;
}

double refga_normal_shift(const refga_case *c, const double r[3])
{
    frame f;
    double s0;
    if (make_frame(c, &f) || surface_of(c, &f, c->wA, c->wB, &s0)) return NAN;
    double dL1 = c->epsA - c->epsB;
    if (c->family == REFGA_GAUSS) return -dL1 / surf_dg(c, &f, s0);
    double rA = 0.0, rB = 0.0;
    for (int k = 0; k < 3; ++k) {
        rA += (r[k] - c->XA[k]) * (r[k] - c->XA[k]);
        rB += (r[k] - c->XB[k]) * (r[k] - c->XB[k]);
    }
    double xi = (sqrt(rA) + sqrt(rB)) / f.R;
    double h = f.d * sqrt((xi * xi - s0 * s0) / (1.0 - s0 * s0)); /* scale factor of eta */
    return h * dL1 / (c->expo * f.R);
}
