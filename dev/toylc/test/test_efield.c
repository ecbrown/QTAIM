/*
 * test_efield.c -- the static electric field dial: null test, exact dipoles, symmetry under parity and mirrors,
 * and the exact planar surface of the Gaussian pair in a field of any direction.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "check.h"
#include "quad.h"
#include "toylc.h"
#include "toylc_ref_gatea.h"

static const double pts[4][3] = {{0.41, 0.33, -0.52}, {1.12, -0.21, 0.74}, {-0.63, 0.87, 0.18}, {0.05, -0.11, 1.9}};

static void test_null(void)
{
    printf("null: zero field\n");
    toylc_params p, q;
    toylc_state s, t;
    toylc_preset("gatea-gauss-tilted", &p);
    q = p;
    q.e_polar = 1.7;
    q.e_transfer = -0.9;
    toylc_build(&p, &s);
    toylc_build(&q, &t);
    int same = s.N0 == t.N0 && s.dN == t.dN;
    for (int k = 0; k < 4; ++k) {
        toylc_point a, b;
        toylc_eval(&s, pts[k], 3, &a);
        toylc_eval(&t, pts[k], 3, &b);
        same &= a.J0 == b.J0 && !memcmp(a.T, b.T, sizeof a.T) && !memcmp(a.dT, b.dT, sizeof a.dT);
    }
    check_true("E = 0 with nonzero coefficients reproduces the field-free state bit for bit", same);
}

typedef struct { const toylc_state *s; double X[3]; } dctx;
static void fun_dip(void *vc, const double r[3], double u, double sd, double *v)
{
    (void)u;
    (void)sd;
    const dctx *c = (const dctx *)vc;
    toylc_point pt;
    toylc_eval(c->s, r, 0, &pt);
    v[0] = pt.J0;
    for (int k = 0; k < 3; ++k) v[1 + k] = pt.J0 * (r[k] - c->X[k]);
}

/* one centre, Gaussian: the field shifts the whole four-component density rigidly by -e_polar E / (2 alpha) */
static void test_one_gauss(void)
{
    printf("one Gaussian centre: exact dipole\n");
    for (int m = 0; m < 2; ++m) {
        toylc_params p;
        toylc_state s;
        toylc_params_default(&p);
        p.c = m ? 3.0 : TOYLC_C_LIGHT;
        p.n_rad[1] = 0;
        p.rad[0][0].expo = 0.8;
        p.E[0] = 0.03; p.E[1] = -0.01; p.E[2] = 0.02;
        p.e_polar = 1.3;
        toylc_build(&p, &s);
        qframe f;
        qframe_make(&f, p.X[0], p.X[1]);
        dctx c = {&s, {p.X[0][0], p.X[0][1], p.X[0][2]}};
        double out[4], err = 0;
        quad_cyl(&f, -9.0, 7.0, 16, 8.0, 8, 12, 20, fun_dip, &c, 4, out);
        for (int k = 0; k < 3; ++k) err = fmax(err, fabs(out[1 + k] + 1.3 * p.E[k] / (2.0 * 0.8)));
        char what[96];
        snprintf(what, sizeof what, "c = %.0f: dipole vs -e_polar E / (2 alpha); |int J0 - 1| = %.1e", p.c, fabs(out[0] - 1.0));
        check_le(what, err, 1e-13);
    }
}

/* one centre, 1s Slater of zeta = 1: first-order dipole -2 e_polar <z^2> E = -2 e_polar E; 9/4 gives the 9/2 of H */
static double slater_dipole(double E, double *norm_err)
{
    toylc_params p;
    toylc_state s;
    toylc_params_default(&p);
    p.c = HUGE_VAL;
    p.n_rad[1] = 0;
    p.rad[0][0] = (toylc_radial){TOYLC_SLATER, 1.0, 1.0};
    p.X[0][2] = 0.0;
    p.X[1][2] = 2.0; /* a second focus for the coordinates only */
    p.E[2] = E;
    p.e_polar = 2.25;
    toylc_build(&p, &s);
    double est;
    toylc_normalize_numeric(&s, 28, &est);
    qframe f;
    qframe_make(&f, p.X[0], p.X[1]);
    dctx c = {&s, {0.0, 0.0, 0.0}};
    double out[4];
    quad_spheroidal(&f, -1.0, 1.0, 3, 42.0, 12, 6, 28, fun_dip, &c, 4, out);
    *norm_err = fabs(out[0] - 1.0);
    return out[3];
}

static void test_one_slater(void)
{
    printf("one 1s Slater centre: dipole slope\n");
    double n1, n2;
    double h = 0.01, d1 = slater_dipole(h, &n1), d2 = slater_dipole(0.5 * h, &n2);
    double slope = (8.0 * d2 - d1) / (3.0 * h); /* removes the E^3 term */
    printf("  dipole(E)/E at E = 0.01: %.12f, extrapolated slope %.12f (|int J0 - 1| = %.1e)\n", d1 / h, slope, fmax(n1, n2));
    check_le("first-order dipole -(9/2) E for e_polar = 9/4: |slope + 4.5|", fabs(slope + 4.5), 1e-5);
    check_le("quadrature normalisation of the tilted Slater: |int J0 - 1|", fmax(n1, n2), 1e-11);
}

static void mirror_z(const double r[3], double out[3]) { out[0] = r[0]; out[1] = r[1]; out[2] = -r[2]; }

static void test_symmetry(const char *name)
{
    toylc_params p;
    toylc_state s, t;
    printf("symmetry, %s pair on z\n", name);
    /* a field normal to the axis keeps the mirror through the midplane: N_A = N_B and the surface is that plane */
    toylc_preset(name, &p);
    p.E[0] = 0.05; p.E[1] = -0.02;
    p.e_polar = 1.1;
    p.e_transfer = 0.6;
    toylc_build(&p, &s);
    double e = 0, flux = 0, field = 0;
    for (int k = 0; k < 4; ++k) {
        double m[3], onplane[3] = {pts[k][0], pts[k][1], 0.0};
        mirror_z(pts[k], m);
        toylc_point a, b, c;
        toylc_eval(&s, pts[k], 0, &a);
        toylc_eval(&s, m, 0, &b);
        toylc_eval(&s, onplane, 1, &c);
        e = fmax(e, fabs(a.J0 - b.J0) / a.J0);
        flux = fmax(flux, fabs(c.g[2]) / sqrt(c.g[0] * c.g[0] + c.g[1] * c.g[1]));
        field = fmax(field, fabs(c.g[0]) / c.J0);
    }
    check_le("transverse field: J0 mirrors through the midplane (relative)", e, 1e-14);
    check_le("transverse field: d J0 / dz on the midplane (relative to the in-plane gradient)", flux, 1e-14);
    /* parallel field: mirroring the point and reversing the field is the same density */
    toylc_preset(name, &p);
    p.E[2] = 0.07;
    p.e_polar = 1.1;
    p.e_transfer = 0.6;
    toylc_build(&p, &s);
    p.E[2] = -0.07;
    toylc_build(&p, &t);
    e = 0;
    double odd = 0;
    for (int k = 0; k < 4; ++k) {
        double m[3];
        mirror_z(pts[k], m);
        toylc_point a, b, c;
        toylc_eval(&s, pts[k], 0, &a);
        toylc_eval(&t, m, 0, &b);
        toylc_eval(&t, pts[k], 0, &c);
        e = fmax(e, fabs(a.J0 / (s.norm_flags == TOYLC_NORM_EXACT ? 1.0 : 1.0) - b.J0) / a.J0);
        odd = fmax(odd, fabs(a.J0 - c.J0) / a.J0);
    }
    check_le("parallel field: J0(z; E) = J0(-z; -E) (relative)", e, 1e-14);
    check_true("and the field does change the density", odd > 1e-2);
    /* parity for a general direction: J0(-r; -E) = J0(r; E) */
    toylc_preset(name, &p);
    p.E[0] = 0.04; p.E[1] = 0.03; p.E[2] = -0.06;
    p.e_polar = 0.9;
    p.e_transfer = 0.8;
    toylc_build(&p, &s);
    for (int k = 0; k < 3; ++k) p.E[k] = -p.E[k];
    toylc_build(&p, &t);
    e = 0;
    for (int k = 0; k < 4; ++k) {
        double m[3] = {-pts[k][0], -pts[k][1], -pts[k][2]};
        toylc_point a, b;
        toylc_eval(&s, pts[k], 0, &a);
        toylc_eval(&t, m, 0, &b);
        e = fmax(e, fabs(a.J0 - b.J0) / a.J0);
    }
    check_le("general field: J0(-r; -E) = J0(r; E) (relative)", e, 1e-14);
}

typedef struct { const toylc_state *s; double mid[3], e[3]; } nctx;
static void fun_J(void *vc, const double r[3], double u, double sd, double *v)
{
    (void)u;
    (void)sd;
    toylc_point pt;
    toylc_eval(((const nctx *)vc)->s, r, 0, &pt);
    v[0] = pt.J0;
}

/*
 * Gaussians of equal exponent in a field of any direction: both functions shift by -e_polar E / (2 alpha) and their
 * weights become exp(-e_transfer E . (X_N - midpoint)), so the exact references of gate A apply.
 */
static void test_gauss_any_direction(void)
{
    printf("Gaussian pair in a field of any direction: exact planar surface\n");
    static const double fields[3][3] = {{0.02, -0.01, 0.03}, {0.11, 0.07, -0.05}, {-0.04, 0.2, 0.15}};
    for (int m = 0; m < 3; ++m) {
        toylc_params p;
        toylc_state s;
        toylc_preset("e-gauss", &p);
        memcpy(p.E, fields[m], sizeof p.E);
        p.hf_eps[0] = m == 2 ? -0.02 : 0.0; /* together with the gate A dial */
        toylc_build(&p, &s);
        refga_case rc;
        rc.family = REFGA_GAUSS;
        rc.expo = 1.0;
        double Ed = 0.0;
        for (int k = 0; k < 3; ++k) {
            rc.XA[k] = p.X[0][k] - p.e_polar * p.E[k] / (2.0 * rc.expo);
            rc.XB[k] = p.X[1][k] - p.e_polar * p.E[k] / (2.0 * rc.expo);
            Ed += p.E[k] * (p.X[1][k] - p.X[0][k]);
        }
        rc.wA = exp(0.5 * p.e_transfer * Ed);
        rc.wB = exp(-0.5 * p.e_transfer * Ed);
        rc.epsA = p.hf_eps[0];
        rc.epsB = 0.0;
        rc.c = p.c;
        refga_values v;
        check_true("reference accepts the shifted case", !refga_at(&rc, &v));
        toylc_cp cp[32];
        int n = toylc_find_cps(&s, 0, NULL, cp, 32), nb = 0;
        qframe f;
        qframe_make(&f, rc.XA, rc.XB);
        double us = NAN;
        for (int k = 0; k < n; ++k)
            if (cp[k].signature == -1) {
                us = 0.0;
                for (int i = 0; i < 3; ++i) us += (cp[k].x[i] - f.mid[i]) * f.e[i];
                ++nb;
            }
        check_true("two maxima and one bond point", n == 3 && nb == 1);
        check_le("bond point of the toy on the reference plane", fabs(us - v.u_s), 1e-13);
        nctx c;
        c.s = &s;
        double q[2];
        quad_cyl(&f, -8.0, us, 9, 8.0, 6, 3, 24, fun_J, &c, 1, &q[0]);
        quad_cyl(&f, us, 8.0, 9, 8.0, 6, 3, 24, fun_J, &c, 1, &q[1]);
        char what[96];
        snprintf(what, sizeof what, "field %d: N_A = %.15f, N_B = %.15f vs reference", m, q[0], q[1]);
        check_le(what, fmax(fabs(q[0] - v.obs[0][0]), fabs(q[1] - v.obs[0][1])), 3e-14);
    }
}

static void test_range(void)
{
    toylc_params p;
    toylc_state s;
    toylc_preset("base-slater", &p);
    p.E[2] = 1.0;
    p.e_polar = 0.95;
    check_true("a tilt that would stop a Slater from decaying is refused", toylc_build(&p, &s) == TOYLC_EINVAL);
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    test_null();
    test_one_gauss();
    test_one_slater();
    test_symmetry("base-gauss");
    test_symmetry("base-slater");
    test_gauss_any_direction();
    test_range();
    return check_report("test_efield");
}
