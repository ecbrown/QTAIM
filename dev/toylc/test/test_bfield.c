/*
 * test_bfield.c -- the static magnetic field dial: null test, gauge-origin independence, normalisation with phases,
 * time reversal, parity and mirrors, the exact oscillator eigenstate, the axial case (solenoidal current, exact
 * planar surface), and how far the static current of London orbitals is from divergence-free.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "check.h"
#include "naive.h"
#include "quad.h"
#include "states.h"
#include "toylc.h"
#include "toylc_ref_gatea.h"

static const double pts[5][3] = {{0.41, 0.33, -0.52}, {1.12, -0.21, 0.74}, {-0.63, 0.87, 0.38}, {-1.4, -0.9, 1.7},
                                 {0.05, -0.1, 0.2}};

static void test_null(void)
{
    toylc_params p, q;
    toylc_state s, t;
    toylc_preset("gatea-gauss-tilted", &p);
    q = p;
    q.b_origin[0] = 3.0;
    q.b_dia = 1.0;
    toylc_build(&p, &s);
    toylc_build(&q, &t);
    int same = s.N0 == t.N0 && s.dN == t.dN;
    for (int k = 0; k < 5; ++k) {
        toylc_point a, b;
        toylc_eval(&s, pts[k], 3, &a);
        toylc_eval(&t, pts[k], 3, &b);
        same &= a.J0 == b.J0 && !memcmp(a.T, b.T, sizeof a.T) && !memcmp(a.j, b.j, sizeof a.j);
    }
    check_true("b = 0 with a gauge origin and a contraction reproduces the field-free state bit for bit", same);
}

static void test_gauge(const char *name, const toylc_params *p)
{
    toylc_params q = *p;
    const double O[3] = {2.5, -1.7, 0.9};
    memcpy(q.b_origin, O, sizeof q.b_origin);
    toylc_state s, t;
    int ss = toylc_build(p, &s), st = toylc_build(&q, &t);
    double est;
    if (ss == TOYLC_ENORM) ss = toylc_normalize_numeric(&s, 28, &est);
    if (st == TOYLC_ENORM) st = toylc_normalize_numeric(&t, 28, &est);
    printf("%s\n", name);
    char what[128];
    snprintf(what, sizeof what, "normalisation does not depend on the gauge origin (N = %.15f)", s.N0 + s.dN);
    check_le(what, ss == TOYLC_OK && st == TOYLC_OK ? fabs((t.N0 + t.dN) / (s.N0 + s.dN) - 1.0) : 1.0, 2e-14);
    double worst = 0.0, jmax = 0.0;
    for (int k = 0; k < 5; ++k) {
        toylc_jet_out u, v;
        toylc_eval_jet(&s, pts[k], 4, &u);
        toylc_eval_jet(&t, pts[k], 4, &v);
        double sc = 0.0, sj = 0.0;
        for (int i = 0; i < 35; ++i) {
            sc = fmax(sc, fabs(u.J0[i]));
            for (int a = 0; a < 3; ++a) sj = fmax(sj, fabs(u.j[a][i]) + 1e-3 * fabs(u.J0[i]));
        }
        for (int i = 0; i < 35; ++i) {
            worst = fmax(worst, fabs(u.J0[i] - v.J0[i]) / sc);
            for (int a = 0; a < 3; ++a) worst = fmax(worst, fabs(u.j[a][i] - v.j[a][i]) / sj);
        }
        jmax = fmax(jmax, fabs(u.j[0][0]) + fabs(u.j[1][0]) + fabs(u.j[2][0]));
    }
    check_le("J0 and j with derivatives to order 4 do not depend on the gauge origin", worst, 5e-14);
    check_true("and the field drives a current", jmax > 1e-3);
}

static void fun_J(void *vc, const double r[3], double u, double sd, double *v)
{
    (void)u;
    (void)sd;
    toylc_point pt;
    toylc_eval((const toylc_state *)vc, r, 0, &pt);
    v[0] = pt.J0;
}

static void test_norm(const char *name, const toylc_params *p, double smax, int nphi, double limit)
{
    toylc_state s;
    int st = toylc_build(p, &s);
    qframe f;
    qframe_make(&f, p->X[0], p->X[1]);
    double out;
    quad_cyl(&f, -smax - 1.0, smax + 1.0, 18, smax, 9, nphi, 24, fun_J, &s, 1, &out);
    char what[128];
    snprintf(what, sizeof what, "%s: closed-form N with phases: |int J0 - 1| by quadrature", name);
    check_le(what, st == TOYLC_OK ? fabs(out - 1.0) : 1.0, limit);
}

static void time_reverse(const toylc_params *p, toylc_params *q)
{
    *q = *p;
    q->chi_re[0] = -p->chi_re[1]; q->chi_im[0] = p->chi_im[1];
    q->chi_re[1] = p->chi_re[0]; q->chi_im[1] = -p->chi_im[0];
    for (int n = 0; n < 2; ++n) q->w_im[n] = -p->w_im[n]; /* complex weights are conjugated */
    for (int k = 0; k < 3; ++k) q->b[k] = -p->b[k];
}

static void test_reversal(void)
{
    toylc_params p, q;
    state_gauss_contracted(&p);
    p.hf_eps[0] = p.hf_eps[1] = 0.0;
    p.b[0] = 0.3; p.b[1] = -0.4; p.b[2] = 0.5;
    p.b_dia = 1.0;
    time_reverse(&p, &q);
    toylc_state s, t;
    toylc_build(&p, &s);
    toylc_build(&q, &t);
    double e = 0.0, ej = 0.0;
    for (int k = 0; k < 5; ++k) {
        toylc_point a, b;
        toylc_eval(&s, pts[k], 1, &a);
        toylc_eval(&t, pts[k], 1, &b);
        e = fmax(e, fabs(a.J0 - b.J0) / a.J0);
        for (int i = 0; i < 3; ++i) ej = fmax(ej, fabs(a.j[i] + b.j[i]) / (fabs(a.j[0]) + fabs(a.j[1]) + fabs(a.j[2])));
    }
    check_le("time reversal (b, spin, conjugation): J0 unchanged", e, 1e-14);
    check_le("time reversal: j reversed", ej, 1e-13);
}

static void test_mirrors(void)
{
    /* equal Gaussians on z about the origin, spin along a field normal to the axis (x) */
    toylc_params p, q;
    toylc_params_default(&p);
    p.b[0] = 0.35;
    p.b_dia = 1.0;
    p.chi_re[0] = p.chi_re[1] = 1.0; /* spin along x */
    toylc_state s;
    toylc_build(&p, &s);
    double e = 0.0, par = 0.0, flux = 0.0, jn = 0.0, jt = 0.0;
    for (int k = 0; k < 5; ++k) {
        double m[3] = {pts[k][0], pts[k][1], -pts[k][2]}, inv[3] = {-pts[k][0], -pts[k][1], -pts[k][2]};
        double on[3] = {pts[k][0], pts[k][1], 0.0};
        toylc_point a, b, c, d;
        toylc_eval(&s, pts[k], 0, &a);
        toylc_eval(&s, m, 0, &b);
        toylc_eval(&s, inv, 0, &c);
        toylc_eval(&s, on, 1, &d);
        e = fmax(e, fabs(a.J0 - b.J0) / a.J0);
        par = fmax(par, fabs(a.J0 - c.J0) / a.J0);
        flux = fmax(flux, fabs(d.g[2]) / sqrt(d.g[0] * d.g[0] + d.g[1] * d.g[1]));
        jn = fmax(jn, fabs(d.j[2]));
        jt = fmax(jt, fabs(d.j[0]) + fabs(d.j[1]));
    }
    check_le("transverse field, spin along it: J0 mirrors through the midplane", e, 1e-14);
    check_le("so the midplane stays zero-flux: |d_z J0| / |in-plane gradient|", flux, 1e-14);
    printf("  yet the current crosses it: largest |j_z| there %.3e (in plane %.3e)\n", jn, jt);
    check_true("current through the zero-flux surface of a transverse field", jn > 1e-4);
    check_le("parity: J0(-r) = J0(r) for equal centres in any field (b axial)", par, 1e-14);
    /* the divergence of the static current of London orbitals: not an eigenstate, so not zero off the axis */
    double rel[2];
    for (int m = 0; m < 2; ++m) {
        q = p;
        q.c = m ? TOYLC_C_LIGHT : HUGE_VAL;
        toylc_state t;
        toylc_build(&q, &t);
        double div = 0.0, size = 0.0;
        for (int k = 0; k < 5; ++k) {
            toylc_point a;
            toylc_eval(&t, pts[k], 1, &a);
            div = fmax(div, fabs(a.divj));
            for (int i = 0; i < 9; ++i) size = fmax(size, fabs(a.Dj[i]));
        }
        rel[m] = div / size;
    }
    printf("  transverse field: largest |div j| / largest |d_k j_i| = %.3e (c = inf), %.3e (physical c)\n", rel[0], rel[1]);
    check_true("London orbitals across the axis do not give a divergence-free current", rel[0] > 1e-3);
}

static void test_axial(void)
{
    toylc_params p;
    toylc_preset("b-axial", &p);
    p.b_origin[0] = 0.7;
    p.hf_eps[0] = -0.02;
    toylc_state s;
    toylc_build(&p, &s);
    double sym = 0.0, div = 0.0, jr = 0.0;
    for (int k = 0; k < 5; ++k) {
        double rho = hypot(pts[k][0], pts[k][1]), r[3] = {rho * cos(2.1), rho * sin(2.1), pts[k][2]};
        toylc_point a, b;
        toylc_eval(&s, pts[k], 1, &a);
        toylc_eval(&s, r, 0, &b);
        sym = fmax(sym, fabs(a.J0 - b.J0) / a.J0);
        double size = 0.0;
        for (int i = 0; i < 9; ++i) size = fmax(size, fabs(a.Dj[i]));
        div = fmax(div, fabs(a.divj) / size);
        double jm = fabs(a.j[0]) + fabs(a.j[1]) + fabs(a.j[2]);
        jr = fmax(jr, (fabs(a.j[0] * pts[k][0] + a.j[1] * pts[k][1]) / rho + fabs(a.j[2])) / jm);
    }
    check_le("axial field and spin: J0 is axially symmetric", sym, 1e-14);
    check_le("the current is azimuthal: radial and axial parts / |j|", jr, 1e-14);
    check_le("and solenoidal: |div j| / largest |d_k j_i|", div, 1e-14);
    /* nonrelativistic populations in an axial field with the gate A dial: the exact planar surface of the reference,
     * since every pair shares the same factor across the axis; the second moment across scales by alpha / alpha_perp */
    p.c = HUGE_VAL;
    toylc_build(&p, &s);
    refga_case c;
    c.family = REFGA_GAUSS;
    c.expo = 1.0;
    memcpy(c.XA, p.X[0], sizeof c.XA);
    memcpy(c.XB, p.X[1], sizeof c.XB);
    c.wA = c.wB = 1.0;
    c.epsA = p.hf_eps[0];
    c.epsB = 0.0;
    c.c = HUGE_VAL;
    refga_values v;
    check_true("reference accepts the axial case", !refga_at(&c, &v));
    qframe f;
    qframe_make(&f, p.X[0], p.X[1]);
    double out[2];
    quad_cyl(&f, -8.0, v.u_s, 9, 8.0, 6, 3, 24, fun_J, &s, 1, &out[0]);
    quad_cyl(&f, v.u_s, 8.0, 9, 8.0, 6, 3, 24, fun_J, &s, 1, &out[1]);
    check_le("axial field, c = inf, gate A dial: N_A and N_B equal the field-free reference",
             fmax(fabs(out[0] - v.obs[REFGA_N][0]), fabs(out[1] - v.obs[REFGA_N][1])), 3e-14);
}

/* one Gaussian centre of exponent alpha with the contraction: exact ground state of pi^2/2 + omega^2 |d|^2/2,
 * omega = 2 alpha, energy alpha + 2 sqrt(alpha^2 + b^2/16); H applied by differences of the naive psi_L */
static void test_eigenstate(void)
{
    toylc_params p;
    toylc_state s;
    toylc_params_default(&p);
    p.c = HUGE_VAL;
    p.n_rad[1] = 0;
    p.rad[0][0].expo = 0.7;
    p.X[0][0] = 0.3; p.X[0][1] = -0.4; p.X[0][2] = 0.2;
    p.b[0] = 0.6; p.b[1] = -0.3; p.b[2] = 0.8;
    p.b_origin[1] = 1.2;
    p.b_dia = 1.0;
    p.chi_re[0] = 0.6; p.chi_im[1] = 0.8;
    toylc_build(&p, &s);
    double al = 0.7, b2 = 0.36 + 0.09 + 0.64, omega = 2.0 * al, ap = sqrt(al * al + b2 / 16.0), E = al + 2.0 * ap;
    double worst = 0.0;
    const double h = 1e-3;
    for (int k = 0; k < 5; ++k) {
        const double *r = pts[k];
        npsi u = naive_psi(&s, r);
        double d2[2][2] = {{0}}, g[3][2][2], a[3];
        for (int i = 0; i < 3; ++i) {
            double q[3] = {r[0], r[1], r[2]};
            npsi f[4];
            const double off[4] = {-2.0, -1.0, 1.0, 2.0};
            for (int m = 0; m < 4; ++m) {
                q[i] = r[i] + off[m] * h;
                f[m] = naive_psi(&s, q);
            }
            for (int al2 = 0; al2 < 2; ++al2) {
                d2[al2][0] += (-f[0].re[al2] + 16.0 * f[1].re[al2] - 30.0 * u.re[al2] + 16.0 * f[2].re[al2] - f[3].re[al2]) / (12.0 * h * h);
                d2[al2][1] += (-f[0].im[al2] + 16.0 * f[1].im[al2] - 30.0 * u.im[al2] + 16.0 * f[2].im[al2] - f[3].im[al2]) / (12.0 * h * h);
                g[i][al2][0] = (f[0].re[al2] - 8.0 * f[1].re[al2] + 8.0 * f[2].re[al2] - f[3].re[al2]) / (12.0 * h);
                g[i][al2][1] = (f[0].im[al2] - 8.0 * f[1].im[al2] + 8.0 * f[2].im[al2] - f[3].im[al2]) / (12.0 * h);
            }
            a[i] = s.vp.a0[i] + s.vp.A[3 * i] * r[0] + s.vp.A[3 * i + 1] * r[1] + s.vp.A[3 * i + 2] * r[2];
        }
        double d[3] = {r[0] - p.X[0][0], r[1] - p.X[0][1], r[2] - p.X[0][2]};
        double V = 0.5 * omega * omega * (d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        double a2 = a[0] * a[0] + a[1] * a[1] + a[2] * a[2];
        for (int al2 = 0; al2 < 2; ++al2) {
            double pr = u.re[al2], pim = u.im[al2], gr = 0.0, gi = 0.0;
            for (int i = 0; i < 3; ++i) {
                gr += a[i] * g[i][al2][0];
                gi += a[i] * g[i][al2][1];
            }
            /* H psi = (-lap - 2 i a . grad + |a|^2) psi / 2 + V psi (div a = 0) */
            double hr = 0.5 * (-d2[al2][0] + 2.0 * gi + a2 * pr) + V * pr;
            double hi = 0.5 * (-d2[al2][1] - 2.0 * gr + a2 * pim) + V * pim;
            double sc = E * (fabs(u.re[0]) + fabs(u.im[0]) + fabs(u.re[1]) + fabs(u.im[1]));
            worst = fmax(worst, (fabs(hr - E * pr) + fabs(hi - E * pim)) / sc);
        }
    }
    check_le("one centre with the contraction is the exact oscillator eigenstate: |H psi - E psi| / E |psi|", worst, 1e-7);
    double div = 0.0;
    for (int k = 0; k < 5; ++k) {
        toylc_point a;
        toylc_eval(&s, pts[k], 1, &a);
        double size = 0.0;
        for (int i = 0; i < 9; ++i) size = fmax(size, fabs(a.Dj[i]));
        div = fmax(div, fabs(a.divj) / size);
    }
    check_le("and its current is solenoidal, as an eigenstate's must be", div, 1e-13);
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    test_null();
    toylc_params p;
    toylc_preset("b-gauss", &p);
    test_gauge("Gaussian pair, tilted axis, field in a general direction, physical c", &p);
    state_gauss_contracted(&p);
    p.b[0] = 0.3; p.b[1] = -0.4; p.b[2] = 0.5;
    p.b_dia = 1.0;
    test_gauge("contracted Gaussians, complex weights, spin, c = 3", &p);
    state_slater_spin(&p, 0.2, 3.0);
    p.b[0] = 0.2; p.b[2] = -0.3;
    p.b_dia = 1.0;
    test_gauge("smoothed Slaters in a field, c = 3 (normalised by quadrature)", &p);
    toylc_preset("b-gauss", &p);
    test_norm("Gaussian pair, physical c", &p, 9.0, 24, 2e-14);
    state_gauss_contracted(&p);
    p.b[0] = 0.3; p.b[1] = -0.4; p.b[2] = 0.5;
    p.b_dia = 1.0;
    p.b_origin[2] = -0.6;
    test_norm("contracted Gaussians, spin, c = 3", &p, 10.0, 32, 5e-13);
    test_reversal();
    test_mirrors();
    test_axial();
    test_eigenstate();
    return check_report("test_bfield");
}
