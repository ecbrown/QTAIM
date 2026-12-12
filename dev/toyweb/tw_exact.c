/*
 * tw_exact.c -- the page's exact comparisons and computations: the gate A
 * reference (dev/toylc/ref, which shares nothing with the toy), basin integrals by the toy tests' quadrature
 * (dev/toylc/test/quad.h) as in test/test_gatea.c, three ways to follow a tiny change, the field-dressed
 * pair, currents, the moving density, and the derivative checks (test/naive.h, a second evaluation without jets).
 * No integrator is involved: these are fixed quadratures for these states.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <string.h>

#include "naive.h"
#include "quad.h"
#include "tw.h"

static double dot3(const double *a, const double *b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
static double len3(const double *a) { return sqrt(dot3(a, a)); }
static int nz3(const double *a) { return a[0] != 0.0 || a[1] != 0.0 || a[2] != 0.0; }

/* ---------------------------------------------------------------- the gate A family */
int tw_family(const toylc_params *p, refga_case *c, const char **why)
{
    *why = "";
    if (p->n_rad[0] != 1 || p->n_rad[1] != 1) { *why = "one radial function per nucleus is needed"; return -1; }
    const toylc_radial *a = &p->rad[0][0], *b = &p->rad[1][0];
    if (a->kind != b->kind || a->expo != b->expo) { *why = "the two functions must be of one kind with one exponent"; return -1; }
    double wA = p->w_re[0] * a->coef, wB = p->w_re[1] * b->coef;
    if (p->w_im[0] != 0.0 || p->w_im[1] != 0.0 || !(wA > 0.0) || !(wB > 0.0)) { *why = "both weights must be real and positive"; return -1; }
    if (p->smooth[0] != 0.0 || p->smooth[1] != 0.0) { *why = "a finite nuclear size is on"; return -1; }
    if (p->n_drive != 0) { *why = "a moving deformation is on"; return -1; }
    if (nz3(p->b) || nz3(p->rot)) { *why = "a magnetic field or a rotation is on"; return -1; }
    if (p->quad[0] != 0.0 || p->quad[1] != 0.0 || p->dip[0] != 0.0 || p->dip[1] != 0.0) { *why = "a distortion of the functions is on"; return -1; }
    int field = nz3(p->E);
    if (field && (p->nl2 != 0.0 || p->nl3 != 0.0 || p->mo_spin != 0.0 || p->mo_phase != 0.0)) { *why = "nonlinear or magneto-optic terms are on"; return -1; }
    if (nz3(p->hf_moment[0]) || nz3(p->hf_moment[1])) { *why = "a nuclear vector potential is on"; return -1; }
    if ((nz3(p->v_nuc[0]) || nz3(p->v_nuc[1])) && (p->gaunt != 0.0 || p->breit != 0.0 || p->etf != 0.0)) { *why = "moving nuclei are on"; return -1; }
    memset(c, 0, sizeof *c);
    c->expo = a->expo;
    memcpy(c->XA, p->X[0], sizeof c->XA);
    memcpy(c->XB, p->X[1], sizeof c->XB);
    c->wA = wA;
    c->wB = wB;
    c->epsA = p->hf_eps[0];
    c->epsB = p->hf_eps[1];
    c->c = p->c;
    if (a->kind == TOYLC_GAUSS) {
        c->family = REFGA_GAUSS;
        if (field) {
            /* the field dial on a Gaussian: both functions shift by -e_polar E / (2 alpha), and their weights become
             * exp(-e_transfer E . (X_N - midpoint)) (TOY_LC.md) */
            double mid[3];
            for (int i = 0; i < 3; ++i) mid[i] = 0.5 * (p->X[0][i] + p->X[1][i]);
            for (int n = 0; n < 2; ++n) {
                double d = 0.0;
                for (int i = 0; i < 3; ++i) d += p->E[i] * (p->X[n][i] - mid[i]);
                if (n) c->wB *= exp(-p->e_transfer * d);
                else c->wA *= exp(-p->e_transfer * d);
            }
            for (int i = 0; i < 3; ++i) {
                double s = -p->e_polar * p->E[i] / (2.0 * a->expo);
                c->XA[i] += s;
                c->XB[i] += s;
            }
        }
    } else {
        c->family = REFGA_SLATER;
        if (field) { *why = "an electric field with Slater functions has no exact surface here"; return -1; }
        if (!isinf(p->c)) { *why = "point-nucleus Slater functions have an exact surface only at c infinite"; return -1; }
    }
    refga_values v;
    if (refga_at(c, &v)) { *why = "the reference refuses this case (no such surface, or too near where it merges with a maximum)"; return -1; }
    return 0;
}

double tw_surface_distance(const refga_case *c, const double r[3])
{
    double l = refga_level(c, r);
    if (c->family == REFGA_GAUSS) return l;
    double a[3], b[3], d[3];
    for (int i = 0; i < 3; ++i) {
        a[i] = r[i] - c->XA[i];
        b[i] = r[i] - c->XB[i];
        d[i] = c->XB[i] - c->XA[i];
    }
    double na = len3(a), nb = len3(b), n[3];
    for (int i = 0; i < 3; ++i) n[i] = a[i] / na - b[i] / nb;
    return l * len3(d) / len3(n);
}

typedef struct { refga_case c; double mid[3], e[3], R, shift; } tw_ref;

static int ref_of(const tw_slot *w, tw_ref *f, const char **why)
{
    if (tw_family(&w->p, &f->c, why)) return -1;
    double R2 = 0.0;
    for (int i = 0; i < 3; ++i) {
        f->mid[i] = 0.5 * (f->c.XA[i] + f->c.XB[i]);
        f->e[i] = f->c.XB[i] - f->c.XA[i];
        R2 += f->e[i] * f->e[i];
    }
    f->R = sqrt(R2);
    for (int i = 0; i < 3; ++i) f->e[i] /= f->R;
    double d[3] = {f->mid[0] - w->origin[0], f->mid[1] - w->origin[1], f->mid[2] - w->origin[2]};
    f->shift = dot3(d, w->eu);
    return 0;
}

/* the exact surface's cut by the plane, as points (u, v) for v from -vmax to vmax */
int tw_exact_curve(const tw_slot *w, double vmax, int n, double *out)
{
    tw_ref f;
    const char *why;
    refga_values v;
    if (!w->built || n < 2 || ref_of(w, &f, &why) || refga_at(&f.c, &v)) return 0;
    double off[3] = {w->origin[0] - f.mid[0], w->origin[1] - f.mid[1], w->origin[2] - f.mid[2]};
    for (int i = 0; i < n; ++i) {
        double vv = -vmax + 2.0 * vmax * i / (n - 1);
        double u;
        if (f.c.family == REFGA_GAUSS) {
            u = v.u_s + f.shift;
        } else {
            double k = log(f.c.wA * (1.0 + f.c.epsA) / (f.c.wB * (1.0 + f.c.epsB))) / f.c.expo, d = 0.5 * f.R;
            double s = vv + dot3(off, w->ev); /* distance from the axis within the plane */
            u = 0.5 * k * sqrt(1.0 + s * s / (d * d - 0.25 * k * k)) + f.shift;
        }
        out[2 * i] = u;
        out[2 * i + 1] = vv;
    }
    return 2 * n;
}

/* the point at axial coordinate u (about the reference midpoint), distance s from the axis, angle phi from ev */
static void turned(const tw_slot *w, const tw_ref *f, double u, double s, double phi, double r[3])
{
    for (int i = 0; i < 3; ++i) r[i] = f->mid[i] + u * f->e[i] + s * (cos(phi) * w->ev[i] + sin(phi) * w->en[i]);
}

static int bond_u(const toylc_state *s, const tw_ref *f, double *u, double b[3])
{
    toylc_cp cp;
    if (toylc_newton(s, f->mid, &cp) != TOYLC_OK || cp.signature != -1) return -1;
    double d[3] = {cp.x[0] - f->mid[0], cp.x[1] - f->mid[1], cp.x[2] - f->mid[2]};
    *u = dot3(d, f->e);
    if (b) memcpy(b, cp.x, sizeof cp.x);
    return 0;
}

static double grad_ratio(const toylc_state *s, const double r[3], const double n[3])
{
    toylc_point pt;
    if (toylc_eval(s, r, 1, &pt) != TOYLC_OK) return NAN;
    return fabs(dot3(pt.g, n)) / len3(pt.g);
}

/* |n . grad J0| / |grad J0| at 30 points of the exact surface */
static double flux_residual(const tw_slot *w, const tw_ref *f, double u_s)
{
    static const double vv[5] = {0.2, 0.7, 1.3, 2.1, 3.0}, xx[5] = {1.02, 1.3, 2.0, 3.5, 7.0};
    double worst = 0.0;
    for (int i = 0; i < 5; ++i)
        for (int k = 0; k < 6; ++k) {
            double phi = 0.4 + 1.1 * k, r[3], n[3];
            if (f->c.family == REFGA_GAUSS) {
                turned(w, f, u_s, vv[i], phi, r);
                memcpy(n, f->e, sizeof n);
            } else {
                double d = 0.5 * f->R, eta = u_s / d, xi = xx[i];
                turned(w, f, d * xi * eta, d * sqrt((xi * xi - 1.0) * (1.0 - eta * eta)), phi, r);
                double a[3], b[3];
                for (int m = 0; m < 3; ++m) {
                    a[m] = r[m] - f->c.XA[m];
                    b[m] = r[m] - f->c.XB[m];
                }
                double na = len3(a), nb = len3(b);
                for (int m = 0; m < 3; ++m) n[m] = a[m] / na - b[m] / nb;
                double nn = len3(n);
                for (int m = 0; m < 3; ++m) n[m] /= nn;
            }
            double q = grad_ratio(&w->s, r, n);
            if (q > worst) worst = q;
        }
    return worst;
}

static int unit_down(const toylc_state *s, const double p[3], double d[3])
{
    toylc_point pt;
    if (toylc_eval(s, p, 1, &pt) != TOYLC_OK) return -1;
    double n = len3(pt.g);
    for (int i = 0; i < 3; ++i) d[i] = -pt.g[i] / n;
    return 0;
}

/* [0] zero flux on the exact surface; [1] largest distance of a fixed-step Runge-Kutta path from it
 * (from the bond point +- 1e-6, step 0.01, 300 steps); [2] the toy's bond point u; [3] the exact u_s; [4] its first
 * maximum, [5] its second; [6] [7] the largest distance along and across the axis between the slot's maxima and bond
 * point and the exact ones */
int tw_surface_checks(tw_slot *w, double *out)
{
    tw_ref f;
    const char *why;
    refga_values v;
    if (!w->built || ref_of(w, &f, &why) || refga_at(&f.c, &v)) return 0;
    out[0] = flux_residual(w, &f, v.u_s);
    double u = NAN, b[3], worst = NAN;
    if (!bond_u(&w->s, &f, &u, b)) {
        worst = 0.0;
        for (int side = -1; side <= 1; side += 2) {
            double p[3];
            for (int i = 0; i < 3; ++i) p[i] = b[i] + side * 1e-6 * w->ev[i];
            const double h = 0.01;
            for (int step = 0; step < 300; ++step) {
                double k1[3], k2[3], k3[3], k4[3], q[3];
                if (unit_down(&w->s, p, k1)) break;
                for (int i = 0; i < 3; ++i) q[i] = p[i] + 0.5 * h * k1[i];
                if (unit_down(&w->s, q, k2)) break;
                for (int i = 0; i < 3; ++i) q[i] = p[i] + 0.5 * h * k2[i];
                if (unit_down(&w->s, q, k3)) break;
                for (int i = 0; i < 3; ++i) q[i] = p[i] + h * k3[i];
                if (unit_down(&w->s, q, k4)) break;
                for (int i = 0; i < 3; ++i) p[i] += h / 6.0 * (k1[i] + 2.0 * k2[i] + 2.0 * k3[i] + k4[i]);
                double d = fabs(tw_surface_distance(&f.c, p));
                if (d > worst) worst = d;
            }
        }
    }
    out[1] = worst;
    out[2] = u + f.shift;
    out[3] = v.u_s + f.shift;
    out[4] = v.u_max[0] + f.shift;
    out[5] = v.u_max[1] + f.shift;
    /* the slot's critical points against the exact ones on the axis (Gaussians: both maxima and the bond point;
     * Slaters: the bond point; the maxima are the nuclei) */
    double apart = 0.0, off = 0.0;
    int found = 0;
    for (int k = 0; k < w->ncp; ++k) {
        const toylc_cp *c = &w->cp[k];
        double d[3] = {c->x[0] - f.mid[0], c->x[1] - f.mid[1], c->x[2] - f.mid[2]};
        double along = dot3(d, f.e), across[3] = {d[0] - along * f.e[0], d[1] - along * f.e[1], d[2] - along * f.e[2]};
        double want = c->signature == -1 ? v.u_s : v.u_max[along > v.u_s];
        if (c->signature != -1 && c->signature != -3) continue;
        ++found;
        if (fabs(along - want) > apart) apart = fabs(along - want);
        if (len3(across) > off) off = len3(across);
    }
    out[6] = found ? apart : NAN;
    out[7] = found ? off : NAN;
    return 8;
}

/* ---------------------------------------------------------------- the tiny change */
int tw_tiny_numbers(double *out)
{
    const double s[3] = {0.0, 0.0, 1.0}, m[3] = {0.0, 0.0, TOYLC_MU_PROTON};
    double c = TOYLC_C_LIGHT;
    double eps = toylc_hf_eps(m, s, c, TOYLC_HF_ETA);
    double psi = 1.0 / sqrt(TW_PI);
    double contact = (8.0 * TW_PI / 3.0) * (1.0 / (c * c)) * (TOYLC_G_ELECTRON / 4.0) *
                     (TOYLC_MU_PROTON / (2.0 * TOYLC_M_PROTON)) * psi * psi;
    out[0] = eps;
    out[1] = contact;
    out[2] = contact + eps;
    out[3] = c;
    out[4] = TOYLC_G_ELECTRON;
    out[5] = TOYLC_M_PROTON;
    out[6] = TOYLC_MU_PROTON;
    out[7] = TOYLC_M_DEUTERON;
    out[8] = TOYLC_HF_ETA;
    return 9;
}

static toylc_state scratch0, scratch1;

/* the state of the same settings without the contact response */
static int unperturbed(const tw_slot *w, toylc_state *s)
{
    toylc_params p = w->p;
    p.hf_eps[0] = p.hf_eps[1] = 0.0;
    return toylc_build(&p, s) == TOYLC_OK ? 0 : -1;
}

/* [0] 0; then the reference's numbers: u_s, du_s, first-order du_s, maxima; for N M Q of atoms A B (6 each): unperturbed,
 * perturbed, change, fixed region, swept region, first order, its fixed and surface parts; eps A, B; the toy's bond
 * point u without and with the change, its shift, its first-order shift -d_n dJ0 / H_nn, both relative errors, and the
 * exact dN_A + dN_B */
int tw_gatea(tw_slot *w, double *out)
{
    tw_ref f;
    const char *why;
    refga_values v, v0;
    refga_change d;
    out[0] = -1;
    if (!w->built || ref_of(w, &f, &why)) return 1;
    refga_case c0 = f.c;
    c0.epsA = c0.epsB = 0.0;
    if (refga_at(&f.c, &v) || refga_at(&c0, &v0) || refga_change_of(&f.c, &d)) return 1;
    if (unperturbed(w, &scratch0)) return 1;
    int n = 0;
    out[n++] = 0;
    out[n++] = v0.u_s;
    out[n++] = d.du_s;
    out[n++] = d.lin_du_s;
    out[n++] = v.u_max[0];
    out[n++] = v.u_max[1];
    /* the elements are const, as they were before; C17 converts double(*)[2] to const double(*)[2] only by a cast */
    const double(*const tables[8])[2] = {
        (const double(*)[2])v0.obs,      (const double(*)[2])v.obs,   (const double(*)[2])d.d,
        (const double(*)[2])d.fixed,     (const double(*)[2])d.shift, (const double(*)[2])d.lin,
        (const double(*)[2])d.lin_fixed, (const double(*)[2])d.lin_shift};
    for (int t = 0; t < 8; ++t)
        for (int k = 0; k < 3; ++k)
            for (int a = 0; a < 2; ++a) out[n++] = tables[t][k][a];
    out[n++] = f.c.epsA;
    out[n++] = f.c.epsB;
    double u0 = NAN, u1 = NAN, b0[3] = {NAN, NAN, NAN};
    double toy_du = NAN, toy_lin = NAN;
    if (!bond_u(&scratch0, &f, &u0, b0) && !bond_u(&w->s, &f, &u1, NULL)) {
        toy_du = u1 - u0;
        toylc_point p0, p1;
        if (toylc_eval(&scratch0, b0, 2, &p0) == TOYLC_OK && toylc_eval(&w->s, b0, 2, &p1) == TOYLC_OK) {
            double h = 0.0, g = dot3(p1.dg, f.e);
            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 3; ++j) h += f.e[i] * toylc_h(p0.H, i, j) * f.e[j];
            toy_lin = -g / h;
        }
    }
    out[n++] = u0;
    out[n++] = u1;
    out[n++] = toy_du;
    out[n++] = toy_lin;
    out[n++] = d.du_s != 0.0 ? fabs(toy_du / d.du_s - 1.0) : NAN;
    out[n++] = d.lin_du_s != 0.0 ? fabs(toy_lin / d.lin_du_s - 1.0) : NAN;
    out[n++] = d.d[0][0] + d.d[0][1]; /* the exact changes of N_A and N_B, summed */
    return n;
}

/* ---------------------------------------------------------------- basin integrals (as in test/test_gatea.c) */
typedef struct { const toylc_state *s; int delta; } qctx;
static void fun_obs(void *vc, const double r[3], double u, double s, double *v)
{
    const qctx *c = (const qctx *)vc;
    toylc_point pt;
    toylc_eval(c->s, r, 0, &pt);
    double J = c->delta ? pt.dJ0 : pt.J0;
    v[0] = J;
    v[1] = J * u;
    v[2] = J * s * s;
}

/* integrals over basin atom of a surface at surf (Gaussian: plane u = surf; Slater: eta = surf) */
static void basin(const toylc_state *st, const qframe *f, int family, int atom, double surf, int delta, int order,
                  double out[3])
{
    qctx c = {st, delta};
    if (family == REFGA_GAUSS) {
        double lo = atom ? surf : -8.0, hi = atom ? 8.0 : surf;
        quad_cyl(f, lo, hi, 9, 8.0, 6, 3, order, fun_obs, &c, 3, out);
    } else {
        double lo = atom ? surf : -1.0, hi = atom ? 1.0 : surf;
        quad_spheroidal(f, lo, hi, 2, 28.0, 9, 3, order, fun_obs, &c, 3, out);
    }
}

/*
 * J0 over the slab the surface sweeps, from the unperturbed surface by width (negative: backwards), with the same
 * panels and rules as basin() across it. The weights carry the width itself: forming (surf + width) - surf would lose
 * the digits of a width of order 1e-8
 */
static void slab(const toylc_state *st, const qframe *f, int family, double surf, double width, int order, double out[3])
{
    qrule g;
    qrule_make(&g, order);
    qsum acc[3] = {{0, 0}};
    double d = 0.5 * f->R;
    int np = family == REFGA_GAUSS ? 6 : 9;
    for (int ix = 0; ix < np; ++ix)
        for (int i = 0; i < g.n; ++i) {
            /* across the other coordinate: s for Gaussians, xi for Slaters */
            double a, b;
            if (family == REFGA_GAUSS) {
                a = 8.0 * ix / np;
                b = 8.0 * (ix + 1.0) / np;
            } else {
                a = 1.0 + 28.0 * ((double)ix / np) * ((double)ix / np);
                b = 1.0 + 28.0 * ((ix + 1.0) / np) * ((ix + 1.0) / np);
            }
            double q = 0.5 * (a + b) + 0.5 * (b - a) * g.x[i], wq = 0.5 * (b - a) * g.w[i];
            for (int j = 0; j < g.n; ++j) {
                double x = surf + width * 0.5 * (1.0 + g.x[j]), wx = 0.5 * width * g.w[j];
                double u, s, vol;
                if (family == REFGA_GAUSS) {
                    u = x;
                    s = q;
                    vol = q;
                } else {
                    u = d * q * x;
                    s = d * sqrt((q * q - 1.0) * (1.0 - x * x));
                    vol = d * d * d * (q * q - x * x);
                }
                for (int k = 0; k < 3; ++k) {
                    double r[3];
                    qframe_point(f, u, s, 2.0 * QPI * (k + 0.3) / 3, r);
                    toylc_point pt;
                    toylc_eval(st, r, 0, &pt);
                    double w = wq * wx * vol * 2.0 * QPI / 3;
                    qadd(&acc[0], w * pt.J0);
                    qadd(&acc[1], w * pt.J0 * u);
                    qadd(&acc[2], w * pt.J0 * s * s);
                }
            }
        }
    for (int k = 0; k < 3; ++k) out[k] = qval(&acc[k]);
}

static void frame_of(const tw_ref *f, qframe *q) { qframe_make(q, f->c.XA, f->c.XB); }
static double parameter(const tw_ref *f, double u) { return f->c.family == REFGA_GAUSS ? u : 2.0 * u / f->R; }

/* [0] 0; exact N M Q of atoms A B; quadrature minus exact; exact closure N_A + N_B - 1; the quadrature's; the toy's bond
 * point u; the exact u_s */
int tw_populations(tw_slot *w, double *out)
{
    tw_ref f;
    const char *why;
    refga_values v;
    out[0] = -1;
    if (!w->built || ref_of(w, &f, &why) || refga_at(&f.c, &v)) return 1;
    qframe q;
    frame_of(&f, &q);
    double u, a[3], b[3];
    if (bond_u(&w->s, &f, &u, NULL)) return 1;
    basin(&w->s, &q, f.c.family, 0, parameter(&f, u), 0, 24, a);
    basin(&w->s, &q, f.c.family, 1, parameter(&f, u), 0, 24, b);
    int n = 0;
    out[n++] = 0;
    for (int k = 0; k < 3; ++k)
        for (int atom = 0; atom < 2; ++atom) out[n++] = v.obs[k][atom];
    for (int k = 0; k < 3; ++k)
        for (int atom = 0; atom < 2; ++atom) out[n++] = (atom ? b[k] : a[k]) - v.obs[k][atom];
    out[n++] = v.obs[0][0] + v.obs[0][1] - 1.0;
    out[n++] = a[0] + b[0] - 1.0;
    out[n++] = u + f.shift;
    out[n++] = v.u_s + f.shift;
    return n;
}

/*
 * Three ways to follow the change of atom A's N, M and Q: 1, the difference of two full integrations, each
 * up to the surface through its own bond point; 2, the integral of dJ0 over the unperturbed basin plus the swept slab
 * with the surface moved by -d_n dJ0 / H_nn; 3, the same with the second-order shift (Slater pair: the exact shift
 * log(1 + eps) / (zeta R) in eta). Each at quadrature order 24 and, for the usual estimate, 20.
 * [0] 0; [1] number of methods; per method: id, three values, three relative errors, three estimates; then the two
 * Gaussian shifts and the exact surface shift
 */
int tw_methods(tw_slot *w, double *out)
{
    tw_ref f;
    const char *why;
    refga_change d;
    out[0] = -1;
    if (!w->built || ref_of(w, &f, &why) || refga_change_of(&f.c, &d)) return 1;
    if (unperturbed(w, &scratch0)) return 1;
    double u0, u1, b0[3];
    if (bond_u(&scratch0, &f, &u0, b0) || bond_u(&w->s, &f, &u1, NULL)) return 1;
    int gauss = f.c.family == REFGA_GAUSS;
    double shift1 = NAN, shift2 = NAN, wide[3] = {0.0, 0.0, 0.0};
    if (gauss) {
        toylc_point p0, p1;
        if (toylc_eval(&scratch0, b0, 3, &p0) != TOYLC_OK || toylc_eval(&w->s, b0, 2, &p1) != TOYLC_OK) return 1;
        double h2 = 0.0, h3 = 0.0, d1 = dot3(p1.dg, f.e), d2 = 0.0;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j) {
                h2 += f.e[i] * toylc_h(p0.H, i, j) * f.e[j];
                d2 += f.e[i] * toylc_h(p1.dH, i, j) * f.e[j];
                for (int k = 0; k < 3; ++k) h3 += toylc_t(p0.T, i, j, k) * f.e[i] * f.e[j] * f.e[k];
            }
        shift1 = -d1 / h2;
        shift2 = shift1 - (d2 * shift1 + 0.5 * h3 * shift1 * shift1) / h2;
        wide[1] = shift1;
        wide[2] = shift2;
    } else {
        wide[2] = (log1p(f.c.epsA) - log1p(f.c.epsB)) / (f.c.expo * f.R);
    }
    qframe q;
    frame_of(&f, &q);
    static const int ids_gauss[3] = {1, 2, 3}, ids_slater[2] = {1, 3};
    const int *ids = gauss ? ids_gauss : ids_slater;
    int nm = gauss ? 3 : 2;
    double value[2][3][3];
    for (int o = 0; o < 2; ++o) {
        int order = o ? 20 : 24;
        double full1[3], full0[3], fixed[3], s[3];
        basin(&w->s, &q, f.c.family, 0, parameter(&f, u1), 0, order, full1);
        basin(&scratch0, &q, f.c.family, 0, parameter(&f, u0), 0, order, full0);
        basin(&w->s, &q, f.c.family, 0, parameter(&f, u0), 1, order, fixed);
        for (int m = 0; m < nm; ++m) {
            if (ids[m] == 1) {
                for (int k = 0; k < 3; ++k) value[o][m][k] = full1[k] - full0[k];
            } else {
                slab(&w->s, &q, f.c.family, parameter(&f, u0), wide[ids[m] - 1], order, s);
                for (int k = 0; k < 3; ++k) value[o][m][k] = fixed[k] + s[k];
            }
        }
    }
    int n = 0;
    out[n++] = 0;
    out[n++] = nm;
    for (int m = 0; m < nm; ++m) {
        out[n++] = ids[m];
        for (int k = 0; k < 3; ++k) out[n++] = value[0][m][k];
        for (int k = 0; k < 3; ++k) out[n++] = fabs(value[0][m][k] / d.d[k][0] - 1.0);
        for (int k = 0; k < 3; ++k) out[n++] = fabs((value[0][m][k] - value[1][m][k]) / d.d[k][0]);
    }
    out[n++] = shift1;
    out[n++] = shift2;
    out[n++] = d.du_s;
    for (int k = 0; k < 3; ++k) out[n++] = d.d[k][0];
    return n;
}

/* the exact change with the coupling times 10^k, k = 0 ... 5: factor, change of N_A, and |change / factor / first order
 * - 1| for N, M, Q of atom A */
int tw_coupling(tw_slot *w, double *out)
{
    tw_ref f;
    const char *why;
    refga_change d;
    out[0] = -1;
    if (!w->built || ref_of(w, &f, &why) || refga_change_of(&f.c, &d)) return 1;
    int n = 0;
    out[n++] = 0;
    double factor = 1.0;
    for (int k = 0; k <= 5; ++k, factor *= 10.0) {
        refga_case c = f.c;
        c.epsA *= factor;
        c.epsB *= factor;
        refga_change e;
        out[n++] = factor;
        if (refga_change_of(&c, &e)) {
            for (int i = 0; i < 4; ++i) out[n++] = NAN;
            continue;
        }
        out[n++] = e.d[0][0];
        for (int i = 0; i < 3; ++i) out[n++] = fabs(e.d[i][0] / factor / d.lin[i][0] - 1.0);
    }
    return n;
}

/* the toy's difference of two full integrations with the coupling times 10^k: relative error of the changes of N, M, Q
 * of atom A against the reference, then the toy's and the exact change of N_A */
int tw_coupling_quadrature(tw_slot *w, int power, double *out)
{
    tw_ref f;
    const char *why;
    out[0] = -1;
    if (!w->built || ref_of(w, &f, &why) || power < 0 || power > 7) return 1;
    double factor = 1.0;
    for (int k = 0; k < power; ++k) factor *= 10.0;
    toylc_params p = w->p;
    p.hf_eps[0] *= factor;
    p.hf_eps[1] *= factor;
    refga_case c = f.c;
    c.epsA *= factor;
    c.epsB *= factor;
    refga_change d;
    if (toylc_build(&p, &scratch1) != TOYLC_OK || unperturbed(w, &scratch0) || refga_change_of(&c, &d)) return 1;
    double u0, u1, a[3], b[3];
    if (bond_u(&scratch0, &f, &u0, NULL) || bond_u(&scratch1, &f, &u1, NULL)) return 1;
    qframe q;
    frame_of(&f, &q);
    basin(&scratch1, &q, f.c.family, 0, parameter(&f, u1), 0, 24, a);
    basin(&scratch0, &q, f.c.family, 0, parameter(&f, u0), 0, 24, b);
    out[0] = 0;
    for (int k = 0; k < 3; ++k) out[1 + k] = fabs((a[k] - b[k]) / d.d[k][0] - 1.0);
    out[4] = a[0] - b[0];
    out[5] = d.d[0][0];
    return 6;
}

/* Slater functions at finite c: J0 next to nucleus A depends on the side it is approached from (the Slater pair on the
 * z axis): [0] approached from beyond A relative to from between the nuclei, minus 1; [1] from the side, likewise */
int tw_cusp_jump(double *out)
{
    toylc_params p;
    toylc_params_default(&p);
    for (int n = 0; n < 2; ++n) p.rad[n][0] = (toylc_radial){TOYLC_SLATER, 1.0, 1.0};
    p.w_re[1] = 0.6;
    if (toylc_build(&p, &scratch1) != TOYLC_OK) return 0;
    const double h = 1e-12, off[3][3] = {{0.0, 0.0, -h}, {h, 0.0, 0.0}, {0.0, 0.0, h}};
    double J[3];
    for (int k = 0; k < 3; ++k) {
        double r[3] = {p.X[0][0] + off[k][0], p.X[0][1] + off[k][1], p.X[0][2] + off[k][2]};
        toylc_point pt;
        toylc_eval(&scratch1, r, 0, &pt);
        J[k] = pt.J0;
    }
    out[0] = J[0] / J[2] - 1.0;
    out[1] = J[1] / J[2] - 1.0;
    return 2;
}

/* ---------------------------------------------------------------- fields, currents and motion */
/* the page's Gaussian pair in a field of the given strength along its axis (e_polar 1, e_transfer 1/2), left in the
 * slot: [0] 0; exact N_A (the equivalent pair); N_A of the field-dressed density by quadrature up to the surface
 * through its bond point; the bond point u and the exact u_s in the slot's plane; the difference */
int tw_field_point(tw_slot *w, double strength, double *out)
{
    toylc_params p;
    out[0] = -1;
    if (tw_preset_params(tw_preset_find("pair-gauss"), &p) != TOYLC_OK) return 1;
    double a[3] = {p.X[1][0] - p.X[0][0], p.X[1][1] - p.X[0][1], p.X[1][2] - p.X[0][2]}, n = len3(a);
    for (int i = 0; i < 3; ++i) p.E[i] = strength * a[i] / n;
    p.e_polar = 1.0;
    p.e_transfer = 0.5;
    w->p = p;
    w->delta_group = 0;
    if (tw_build(w) != TOYLC_OK) return 1;
    tw_ref f;
    const char *why;
    refga_values v;
    if (ref_of(w, &f, &why) || refga_at(&f.c, &v)) return 1;
    qframe q;
    frame_of(&f, &q);
    double u, o[3];
    if (bond_u(&w->s, &f, &u, NULL)) return 1;
    basin(&w->s, &q, f.c.family, 0, u, 0, 20, o);
    out[0] = 0;
    out[1] = v.obs[0][0];
    out[2] = o[0];
    out[3] = u + f.shift;
    out[4] = v.u_s + f.shift;
    out[5] = o[0] - v.obs[0][0];
    return 6;
}

/* the field state of the slot against the shifted and reweighted pair written as its own state: largest relative
 * difference of the densities at fixed points, and zero flux of the field state on the pair's plane */
int tw_field_equivalence(tw_slot *w, double *out)
{
    tw_ref f;
    const char *why;
    refga_values v;
    out[0] = -1;
    if (!w->built || ref_of(w, &f, &why) || refga_at(&f.c, &v)) return 1;
    toylc_params p = w->p;
    p.E[0] = p.E[1] = p.E[2] = 0.0;
    memcpy(p.X[0], f.c.XA, sizeof p.X[0]);
    memcpy(p.X[1], f.c.XB, sizeof p.X[1]);
    p.w_re[0] = f.c.wA / p.rad[0][0].coef;
    p.w_re[1] = f.c.wB / p.rad[1][0].coef;
    if (toylc_build(&p, &scratch1) != TOYLC_OK) return 1;
    double worst = 0.0;
    double a[3] = {w->p.X[1][0] - w->p.X[0][0], w->p.X[1][1] - w->p.X[0][1], w->p.X[1][2] - w->p.X[0][2]};
    double len = len3(a), mid[3];
    for (int i = 0; i < 3; ++i) mid[i] = 0.5 * (w->p.X[0][i] + w->p.X[1][i]);
    for (double u = -1.5; u <= 1.5; u += 0.5)
        for (int k = 0; k < 4; ++k) {
            double s = 0.2 + 0.6 * k, r[3];
            for (int i = 0; i < 3; ++i) r[i] = mid[i] + u * a[i] / len + s * (cos(1.0) * w->ev[i] + sin(1.0) * w->en[i]);
            toylc_point p0, p1;
            toylc_eval(&w->s, r, 0, &p0);
            toylc_eval(&scratch1, r, 0, &p1);
            double e = fabs(p0.J0 / p1.J0 - 1.0);
            if (e > worst) worst = e;
        }
    out[0] = 0;
    out[1] = worst;
    out[2] = flux_residual(w, &f, v.u_s);
    return 3;
}

static void probe_point(int k, double r[3])
{
    static const double s[4] = {-1.1, -0.3, 0.4, 1.2};
    r[0] = s[k / 16];
    r[1] = s[(k / 4) % 4];
    r[2] = s[k % 4];
}

static double divergence_ratio(const toylc_state *s)
{
    double d = 0.0, j = 0.0;
    for (int k = 0; k < 64; ++k) {
        double r[3];
        probe_point(k, r);
        toylc_point p;
        toylc_eval(s, r, 1, &p);
        if (fabs(p.divj) > d) d = fabs(p.divj);
        for (int i = 0; i < 9; ++i)
            if (fabs(p.Dj[i]) > j) j = fabs(p.Dj[i]);
    }
    return d / j;
}

/* [0] max |div j| / max |dj| at 64 fixed points; [1] the largest part of j away from or along the z axis there,
 * over the largest |j|; on the midplane z = 0 (x, y from -1.45 to 1.45 in steps of 0.3, which misses the bond point):
 * [2] largest |dJ0/dz| / |grad J0|, [3] largest |j| across the plane, [4] largest |j| within it */
int tw_current_stats(tw_slot *w, double *out)
{
    if (!w->built) return 0;
    out[0] = divergence_ratio(&w->s);
    double part = 0.0, most = 0.0;
    for (int k = 0; k < 64; ++k) {
        double r[3];
        probe_point(k, r);
        toylc_point p;
        toylc_eval(&w->s, r, 0, &p);
        double radial = (r[0] * p.j[0] + r[1] * p.j[1]) / sqrt(r[0] * r[0] + r[1] * r[1]);
        if (fabs(radial) > part) part = fabs(radial);
        if (fabs(p.j[2]) > part) part = fabs(p.j[2]);
        if (len3(p.j) > most) most = len3(p.j);
    }
    out[1] = most > 0.0 ? part / most : 0.0;
    double g = 0.0, across = 0.0, within = 0.0;
    for (int i = 0; i <= 9; ++i)
        for (int k = 0; k <= 9; ++k) {
            double r[3] = {-1.45 + 0.3 * i, -1.45 + 0.3 * k, 0.0};
            toylc_point p;
            toylc_eval(&w->s, r, 1, &p);
            double n = len3(p.g);
            if (n > 0.0 && fabs(p.g[2]) / n > g) g = fabs(p.g[2]) / n;
            if (fabs(p.j[2]) > across) across = fabs(p.j[2]);
            if (sqrt(p.j[0] * p.j[0] + p.j[1] * p.j[1]) > within) within = sqrt(p.j[0] * p.j[0] + p.j[1] * p.j[1]);
        }
    out[2] = g;
    out[3] = across;
    out[4] = within;
    return 5;
}

/* [0] static current: max |div j| / max |dj|; at time t: [1] continuity max |dJ0/dt + div j| / max |dJ0/dt| at the
 * points; [2] integral of J0 minus 1 */
int tw_moving_stats(tw_slot *w, double t, double *out)
{
    if (!w->built) return 0;
    scratch1 = w->s;
    scratch1.n_drive = 0;
    out[0] = divergence_ratio(&scratch1);
    scratch1 = w->s;
    toylc_set_time(&scratch1, t);
    double e = 0.0, m = 0.0;
    for (int k = 0; k < 64; ++k) {
        double r[3];
        probe_point(k, r);
        toylc_point p;
        toylc_eval(&scratch1, r, 1, &p);
        if (fabs(p.J0t + p.divj) > e) e = fabs(p.J0t + p.divj);
        if (fabs(p.J0t) > m) m = fabs(p.J0t);
    }
    out[1] = m > 0.0 ? e / m : NAN; /* NaN: dJ0/dt vanishes at this time */
    qframe q;
    qframe_make(&q, w->p.X[0], w->p.X[1]);
    qctx c = {&scratch1, 0};
    double v[3];
    quad_cyl(&q, -8.0, 8.0, 9, 8.0, 6, 3, 20, fun_obs, &c, 3, v);
    out[2] = v[0] - 1.0;
    return 3;
}

/* the largest relative variation of J0 around the axis, at fixed points */
int tw_symmetry(tw_slot *w, double *out)
{
    if (!w->built) return 0;
    static const double uu[3] = {-1.3, 0.2, 0.9}, vv[2] = {0.3, 1.1};
    double worst = 0.0;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 2; ++j) {
            double lo = HUGE_VAL, hi = -HUGE_VAL, sum = 0.0;
            for (int k = 0; k <= 6; ++k) {
                double r[3];
                tw_from_plane(w, uu[i], vv[j] * cos((double)k), vv[j] * sin((double)k), r);
                toylc_point p;
                toylc_eval(&w->s, r, 0, &p);
                if (p.J0 < lo) lo = p.J0;
                if (p.J0 > hi) hi = p.J0;
                sum += p.J0;
            }
            double e = (hi - lo) / (sum / 7.0);
            if (e > worst) worst = e;
        }
    out[0] = worst;
    return 1;
}

/* ---------------------------------------------------------------- derivatives */
static const double jet_points[3][3] = {{0.41, 0.33, -0.52}, {1.12, -0.21, 0.74}, {-0.63, 0.87, 0.18}};

static void exponents(int k, int e[3])
{
    int n = 0;
    e[0] = e[1] = e[2] = 0;
    for (int d = 0; d <= TOYLC_MAX_ORDER; ++d)
        for (int a = d; a >= 0; --a)
            for (int c = 0; c <= d - a; ++c, ++n)
                if (n == k) {
                    e[0] = a;
                    e[1] = d - a - c;
                    e[2] = c;
                    return;
                }
}
static int first_of(int n) { return n * (n + 1) * (n + 2) / 6; }

/* two Gaussians of one exponent with real weights, no field: psi_S = sigma . (-i grad psi_L) / 2c, so that
 * N J0 = sum_XY w_X w_Y exp(-a |X - Y|^2 / 2) exp(-2 a d^2) (1 + 4 kappa a^2 (d^2 - |X - Y|^2 / 4)), d = r - (X + Y)/2:
 * its derivatives follow from Hermite polynomials one axis at a time. Returns N and fills the derivatives at r */
static double closed_pair(const refga_case *c, const double r[3], double out[TOYLC_NDERIV])
{
    double a = c->expo, kappa = isinf(c->c) ? 0.0 : 0.25 / (c->c * c->c), N = 0.0;
    double w[2] = {c->wA * (1.0 + c->epsA), c->wB * (1.0 + c->epsB)};
    const double *X[2] = {c->XA, c->XB};
    for (int k = 0; k < TOYLC_NDERIV; ++k) out[k] = 0.0;
    for (int p = 0; p < 2; ++p)
        for (int q = 0; q < 2; ++q) {
            double D2 = 0.0;
            for (int i = 0; i < 3; ++i) D2 += (X[p][i] - X[q][i]) * (X[p][i] - X[q][i]);
            double C = w[p] * w[q] * exp(-0.5 * a * D2), E[3][7], X2[3][7];
            for (int i = 0; i < 3; ++i) {
                double d = r[i] - 0.5 * (X[p][i] + X[q][i]), t = sqrt(2.0 * a) * d, H[7], f = 1.0;
                H[0] = 1.0;
                H[1] = 2.0 * t;
                for (int m = 1; m < 6; ++m) H[m + 1] = 2.0 * t * H[m] - 2.0 * m * H[m - 1];
                for (int m = 0; m < 7; ++m, f *= -sqrt(2.0 * a)) E[i][m] = f * H[m] * exp(-2.0 * a * d * d);
                for (int m = 0; m < 7; ++m)
                    X2[i][m] = d * d * E[i][m] + (m >= 1 ? 2.0 * m * d * E[i][m - 1] : 0.0) +
                               (m >= 2 ? m * (m - 1.0) * E[i][m - 2] : 0.0);
            }
            double s = TW_PI / (2.0 * a);
            N += C * s * sqrt(s) * (1.0 + 3.0 * kappa * a - kappa * a * a * D2);
            for (int k = 0; k < TOYLC_NDERIV; ++k) {
                int e[3];
                exponents(k, e);
                out[k] += C * ((1.0 - kappa * a * a * D2) * E[0][e[0]] * E[1][e[1]] * E[2][e[2]] +
                               4.0 * kappa * a * a * (X2[0][e[0]] * E[1][e[1]] * E[2][e[2]] +
                                                      E[0][e[0]] * X2[1][e[1]] * E[2][e[2]] +
                                                      E[0][e[0]] * E[1][e[1]] * X2[2][e[2]]));
            }
        }
    for (int k = 0; k < TOYLC_NDERIV; ++k) out[k] /= N;
    return N;
}

/*
 * The toy's derivatives of J0 to order 6 at one of three fixed points: for a pair of Gaussians without field
 * against the closed form above; otherwise each order against fourth-order central differences of the order below
 * (as in test/test_jets.c), and the value against the evaluation without jets (test/naive.h).
 * [0] kind (0 closed form, 1 differences); seven relative errors; seven largest derivatives; the closed form's N
 * relative to the toy's, minus 1 (NaN for differences)
 */
int tw_jet_errors(tw_slot *w, int point, double *out)
{
    static toylc_jet_out jet, side[3][4];
    static double exact[TOYLC_NDERIV];
    if (!w->built || point < 0 || point > 2) return 0;
    const double *r = jet_points[point];
    toylc_eval_jet(&w->s, r, 6, &jet);
    refga_case c;
    const char *why;
    int closed = w->s.n_drive == 0 && !nz3(w->p.E) && !tw_family(&w->p, &c, &why) && c.family == REFGA_GAUSS;
    double N = NAN;
    if (closed) N = closed_pair(&c, r, exact);
    out[0] = closed ? 0 : 1;
    const double h = 8e-4, off[4] = {-2.0, -1.0, 1.0, 2.0};
    if (!closed)
        for (int i = 0; i < 3; ++i)
            for (int m = 0; m < 4; ++m) {
                double q[3] = {r[0], r[1], r[2]};
                q[i] += off[m] * h;
                toylc_eval_jet(&w->s, q, 5, &side[i][m]);
            }
    for (int n = 0; n <= 6; ++n) {
        double sc = 0.0, err = 0.0;
        for (int k = first_of(n); k < first_of(n + 1); ++k)
            if (fabs(jet.J0[k]) > sc) sc = fabs(jet.J0[k]);
        for (int k = first_of(n); k < first_of(n + 1); ++k) {
            if (closed) {
                double e = fabs(jet.J0[k] - exact[k]);
                if (e > err) err = e;
            } else if (n == 0) {
                nval v = naive_eval(&w->s, r, 2e-4);
                err = fabs(v.J0 - jet.J0[0]);
            } else {
                int ex[3];
                exponents(k, ex);
                for (int i = 0; i < 3; ++i) {
                    if (!ex[i]) continue;
                    --ex[i];
                    int l = toylc_deriv_index(ex[0], ex[1], ex[2]);
                    ++ex[i];
                    double fd = (side[i][0].J0[l] - 8.0 * side[i][1].J0[l] + 8.0 * side[i][2].J0[l] - side[i][3].J0[l]) / (12.0 * h);
                    double e = fabs(fd - jet.J0[k]);
                    if (e > err) err = e;
                }
            }
        }
        out[1 + n] = sc > 0.0 ? err / sc : 0.0;
        out[8 + n] = sc;
    }
    out[15] = closed ? N / (w->s.N0 + w->s.dN) - 1.0 : NAN;
    return 16;
}

/* count evaluations of jets to the given order (-1: toylc_eval order 0), for timing; returns a checksum */
double tw_jet_repeat(const tw_slot *w, int order, int count)
{
    static toylc_jet_out jet;
    double sum = 0.0;
    if (!w->built) return NAN;
    for (int i = 0; i < count; ++i) {
        double r[3] = {0.3 + 1e-6 * (i % 1000), -0.4, 0.2 + 1e-5 * (i % 97)};
        if (order < 0) {
            toylc_point pt;
            toylc_eval(&w->s, r, 0, &pt);
            sum += pt.J0;
        } else {
            toylc_eval_jet(&w->s, r, order, &jet);
            sum += jet.J0[0];
        }
    }
    return sum;
}
