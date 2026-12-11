/*
 * test_nuclei.c -- quantum nuclei: the closed-form fields against the clamped state's density written apart (and
 * checked against the toy), integrated over the internuclear vector (Gauss-Hermite) or, for the nuclei's own
 * densities, over the electron's position; the clamped limit; normalisations and the centre-of-mass identity;
 * symmetry, parity and time reversal; mass scaling; derivatives; refusals.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "check.h"
#include "quad.h"
#include "states.h"
#include "toylc.h"

#define NGZ 18 /* Gauss-Hermite points per direction for the normalisation, and for the fields */
#define NGH 36

/* Gauss-Hermite for the standard normal weight: Sturm bisection on its Jacobi matrix, Christoffel weights */
static void gh_rule(int n, double *x, double *w)
{
    for (int i = 0; i < n; ++i) {
        double lo = -2.0 * sqrt((double)n) - 2.0, hi = -lo;
        for (int it = 0; it < 90; ++it) {
            double m = 0.5 * (lo + hi), d = -m;
            int below = d < 0.0;
            for (int k = 1; k < n; ++k) {
                d = -m - k / (d != 0.0 ? d : 1e-300);
                below += d < 0.0;
            }
            if (below > i) hi = m;
            else lo = m;
        }
        double z = 0.5 * (lo + hi), p0 = 0.0, p1 = 1.0, sum = 1.0;
        for (int k = 0; k < n - 1; ++k) {
            double p2 = (z * p1 - sqrt((double)k) * p0) / sqrt(k + 1.0);
            p0 = p1;
            p1 = p2;
            sum += p1 * p1;
        }
        x[i] = z;
        w[i] = 1.0 / sum;
    }
}

/* the model written apart from toylc_nuclei.c */
typedef struct {
    toylc_params p;
    toylc_nuclear nuc;
    double mid[3], R0[3], n[3], len, sa, se, g1, g2, kcm, me;
    double gx[NGH], gw[NGH], Z;
} model;

static void vector_of(const model *m, const double xi[3], double R[3])
{
    double along = xi[0] * m->n[0] + xi[1] * m->n[1] + xi[2] * m->n[2];
    for (int i = 0; i < 3; ++i) R[i] = m->R0[i] + m->se * xi[i] + (m->sa - m->se) * along * m->n[i];
}
/* the clamped state with the nuclei at the midpoint -+ R / 2 */
static void clamped_state(const model *m, const double R[3], toylc_state *s)
{
    toylc_params q = m->p;
    for (int i = 0; i < 3; ++i) {
        q.X[0][i] = m->mid[i] - 0.5 * R[i];
        q.X[1][i] = m->mid[i] + 0.5 * R[i];
    }
    toylc_build(&q, s);
}
/*
 * Its unnormalised density |psi_L|^2 + |sigma . (-i grad) psi_L|^2 / 4 c^2 at x from the midpoint, written apart from
 * the toy (a state build costs most of a millisecond here); checked against the toy in test_independent.
 */
static double clamped(const model *m, const double x[3], const double R[3])
{
    const toylc_params *p = &m->p;
    double cn = 0.0;
    for (int a = 0; a < 2; ++a) cn += p->chi_re[a] * p->chi_re[a] + p->chi_im[a] * p->chi_im[a];
    cn = sqrt(cn);
    double pr[2] = {0, 0}, pi[2] = {0, 0}, dr[3][2] = {{0}}, di[3][2] = {{0}};
    for (int N = 0; N < 2; ++N) {
        double sg = N ? 0.5 : -0.5, d[3], r2 = 0.0, ed = 0.0, eR = 0.0;
        for (int i = 0; i < 3; ++i) {
            d[i] = x[i] - sg * R[i];
            r2 += d[i] * d[i];
            ed += p->E[i] * d[i];
            eR += p->E[i] * sg * R[i];
        }
        for (int k = 0; k < p->n_rad[N]; ++k) {
            double a = p->rad[N][k].expo;
            double f = p->rad[N][k].coef * (1.0 + p->hf_eps[N]) * exp(-a * r2 - p->e_polar * ed - p->e_transfer * eR);
            for (int al = 0; al < 2; ++al) {
                double cr = p->chi_re[al] / cn, ci = p->chi_im[al] / cn;
                double Cr = p->w_re[N] * cr - p->w_im[N] * ci, Ci = p->w_re[N] * ci + p->w_im[N] * cr;
                pr[al] += Cr * f;
                pi[al] += Ci * f;
                for (int i = 0; i < 3; ++i) {
                    double g = -2.0 * a * d[i] - p->e_polar * p->E[i];
                    dr[i][al] += Cr * f * g;
                    di[i][al] += Ci * f * g;
                }
            }
        }
    }
    /* S = sigma . q with q = -i grad psi_L */
    double qr[3][2], qi[3][2];
    for (int i = 0; i < 3; ++i)
        for (int al = 0; al < 2; ++al) {
            qr[i][al] = di[i][al];
            qi[i][al] = -dr[i][al];
        }
    double s1r = qr[2][0] + qr[0][1] + qi[1][1], s1i = qi[2][0] + qi[0][1] - qr[1][1];
    double s2r = qr[0][0] - qi[1][0] - qr[2][1], s2i = qi[0][0] + qr[1][0] - qi[2][1];
    double kappa = isinf(p->c) ? 0.0 : 0.25 / (p->c * p->c);
    return pr[0] * pr[0] + pi[0] * pi[0] + pr[1] * pr[1] + pi[1] * pi[1] +
           kappa * (s1r * s1r + s1i * s1i + s2r * s2r + s2i * s2i);
}
static void model_make(model *m, const toylc_params *p, const toylc_nuclear *nuc)
{
    m->p = *p;
    m->nuc = *nuc;
    m->len = 0.0;
    for (int i = 0; i < 3; ++i) {
        m->mid[i] = 0.5 * (p->X[0][i] + p->X[1][i]);
        m->R0[i] = p->X[1][i] - p->X[0][i];
        m->len += m->R0[i] * m->R0[i];
    }
    m->len = sqrt(m->len);
    for (int i = 0; i < 3; ++i) m->n[i] = m->R0[i] / m->len;
    double Ma = nuc->mass[0], Mb = nuc->mass[1], mu = Ma * Mb / (Ma + Mb);
    m->sa = isinf(nuc->k_par) ? 0.0 : pow(4.0 * nuc->k_par * mu, -0.25);
    m->se = isinf(nuc->k_perp) ? 0.0 : pow(4.0 * nuc->k_perp * mu, -0.25);
    m->g1 = Ma / (Ma + Mb);
    m->g2 = Mb / (Ma + Mb);
    m->kcm = (Ma + Mb) / (Ma + Mb + 1.0);
    m->me = 1.0 / (Ma + Mb + 1.0);
    /* Z = int G(xi) N(R(xi)) d xi, N the clamped state's closed-form normalisation */
    double zx[NGZ], zw[NGZ];
    gh_rule(NGZ, zx, zw);
    qsum z = {0, 0};
    for (int a = 0; a < NGZ; ++a)
        for (int b = 0; b < NGZ; ++b)
            for (int c = 0; c < NGZ; ++c) {
                double xi[3] = {zx[a], zx[b], zx[c]}, R[3];
                vector_of(m, xi, R);
                toylc_state s;
                clamped_state(m, R, &s);
                qadd(&z, zw[a] * zw[b] * zw[c] * (s.N0 + s.dN));
            }
    m->Z = qval(&z);
    gh_rule(NGH, m->gx, m->gw);
}
/* an electron field at y by quadrature over the internuclear vector */
static double electron_field(const model *m, int cm, const double y[3])
{
    qsum v = {0, 0};
    for (int a = 0; a < NGH; ++a)
        for (int b = 0; b < NGH; ++b)
            for (int c = 0; c < NGH; ++c) {
                double xi[3] = {m->gx[a], m->gx[b], m->gx[c]}, R[3], x[3];
                vector_of(m, xi, R);
                for (int i = 0; i < 3; ++i) x[i] = cm ? y[i] / m->kcm - 0.5 * (m->g1 - m->g2) * R[i] : y[i];
                qadd(&v, m->gw[a] * m->gw[b] * m->gw[c] * clamped(m, x, R));
            }
    return qval(&v) / m->Z / (cm ? m->kcm * m->kcm * m->kcm : 1.0);
}
/* a nucleus's field at y by quadrature over the electron's position x: R follows from y and x */
typedef struct { const model *m; double a, y[3]; } nctx;
static void fun_nucleus(void *vc, const double x[3], double u, double s, double *v)
{
    (void)u;
    (void)s;
    const nctx *c = (const nctx *)vc;
    const model *m = c->m;
    double R[3], d[3], along = 0.0, q = 0.0;
    for (int i = 0; i < 3; ++i) {
        R[i] = (c->y[i] + m->me * x[i]) / c->a;
        d[i] = R[i] - m->R0[i];
        along += d[i] * m->n[i];
    }
    for (int i = 0; i < 3; ++i) {
        double perp = d[i] - along * m->n[i];
        q += perp * perp / (m->se * m->se);
    }
    q += along * along / (m->sa * m->sa);
    double G = exp(-0.5 * q) / (pow(2.0 * QPI, 1.5) * m->sa * m->se * m->se);
    v[0] = G * clamped(m, x, R) / fabs(c->a * c->a * c->a) / m->Z;
}
static double nucleus_field(const model *m, int b, const double y[3])
{
    nctx c = {m, (b ? m->g1 : -m->g2) - m->me * 0.5 * (m->g1 - m->g2), {y[0], y[1], y[2]}};
    double A[3], B[3], out;
    for (int i = 0; i < 3; ++i) {
        A[i] = -0.5 * m->R0[i];
        B[i] = 0.5 * m->R0[i];
    }
    qframe f;
    qframe_make(&f, A, B);
    quad_cyl(&f, -7.5, 7.5, 12, 6.5, 6, 24, 14, fun_nucleus, &c, 1, &out);
    return out;
}

static double value(const toylc_qfield *q, const double y[3])
{
    double o[TOYLC_NDERIV];
    toylc_qfield_eval(q, y, 0, o);
    return o[0];
}

/* a rich case: contracted Gaussians, complex weights, tilted spin, small c, an electric field, light unequal nuclei */
static void rich(toylc_params *p, toylc_nuclear *nuc)
{
    state_gauss_contracted(p);
    p->E[0] = 0.03;
    p->E[1] = -0.02;
    p->E[2] = 0.04;
    p->e_polar = 0.5;
    p->e_transfer = 0.8;
    *nuc = (toylc_nuclear){{60.0, 200.0}, 0.1, 0.05};
}

static void test_independent(const model *mp)
{
    const model m = *mp;
    const toylc_params p = m.p;
    const toylc_nuclear nuc = m.nuc;
    static toylc_qfield f[5];
    int st = 0;
    for (int k = 0; k < 5; ++k) st |= toylc_qfield_build(&p, &nuc, k, &f[k]);
    check_true("all five fields build", st == TOYLC_OK);
    printf("  widths of the internuclear vector: %.4f along, %.4f across; Z = %.15e\n", m.sa, m.se, m.Z);
    check_le("normalisation of the joint density vs quadrature over R", fabs(f[0].Z / m.Z - 1.0), 1e-13);
    double mine = 0.0;
    for (int k = 0; k < 20; ++k) {
        double x[3] = {1.3 * sin(1.7 * k), 0.9 * cos(2.9 * k), 0.11 * k - 1.2};
        double R[3] = {m.R0[0] + 0.4 * sin(k), m.R0[1] - 0.3 * cos(1.3 * k), m.R0[2] + 0.5 * sin(0.7 * k)};
        toylc_state s;
        clamped_state(&m, R, &s);
        double r[3] = {m.mid[0] + x[0], m.mid[1] + x[1], m.mid[2] + x[2]};
        toylc_point pt;
        toylc_eval(&s, r, 0, &pt);
        mine = fmax(mine, fabs(clamped(&m, x, R) / (pt.J0 * (s.N0 + s.dN)) - 1.0));
    }
    check_le("the test's own conditional density agrees with the toy's clamped state", mine, 1e-13);
    double cond = 0.0;
    for (int k = 0; k < 3; ++k) {
        double R[3] = {m.R0[0] - 0.2 * k, m.R0[1] + 0.1 * k, m.R0[2] + 0.3}, r[3] = {0.4, -0.3 * k, 0.2};
        toylc_state a, b;
        int sa = toylc_conditional(&p, R, &a);
        clamped_state(&m, R, &b);
        toylc_point x, y;
        toylc_eval(&a, r, 1, &x);
        toylc_eval(&b, r, 1, &y);
        cond = fmax(cond, sa == TOYLC_OK ? fabs(x.J0 / y.J0 - 1.0) + fabs(x.g[1] - y.g[1]) / y.J0 : 1.0);
    }
    check_le("toylc_conditional: the clamped state at R about the midpoint", cond, 1e-14);
    const double pts[3][3] = {{0.3, -0.2, 0.5}, {-0.4, 0.6, -1.1}, {1.2, 0.1, 0.2}};
    double mid = 0.0, cm = 0.0;
    for (int k = 0; k < 3; ++k) {
        double a = electron_field(&m, 0, pts[k]), b = electron_field(&m, 1, pts[k]);
        mid = fmax(mid, fabs(value(&f[TOYLC_FIELD_ELECTRON_MID], pts[k]) / a - 1.0));
        cm = fmax(cm, fabs(value(&f[TOYLC_FIELD_ELECTRON_CM], pts[k]) / b - 1.0));
    }
    check_le("electron density about the nuclear midpoint vs quadrature over R", mid, 1e-12);
    check_le("electron density about the total centre of mass, likewise", cm, 1e-12);
    double nA = 0.0, nB = 0.0, gam = 0.0;
    for (int b = 0; b < 2; ++b)
        for (int k = 0; k < 2; ++k) {
            double y[3];
            for (int i = 0; i < 3; ++i) y[i] = (b ? m.g1 : -m.g2) * m.R0[i] + (k ? 0.15 : -0.07) * (i == 0 ? 1.0 : (i == 1 ? -0.5 : 0.8));
            double want = nucleus_field(&m, b, y), got = value(&f[TOYLC_FIELD_NUCLEUS_A_CM + b], y);
            (b ? (void)(nB = fmax(nB, fabs(got / want - 1.0))) : (void)(nA = fmax(nA, fabs(got / want - 1.0))));
            double parts = value(&f[1], y) + value(&f[2], y) / nuc.mass[0] + value(&f[3], y) / nuc.mass[1];
            gam = fmax(gam, fabs(value(&f[4], y) / parts - 1.0));
        }
    check_le("nucleus A about the centre of mass vs quadrature over the electron's position", nA, 1e-10);
    check_le("nucleus B, likewise", nB, 1e-10);
    check_le("Gamma_MC = rho_e + rho_A / M_A + rho_B / M_B", gam, 1e-14);
}

typedef struct { const toylc_qfield *f; } fctx;
static void fun_moments(void *vc, const double y[3], double u, double s, double *v)
{
    (void)u;
    (void)s;
    double q = value(((fctx *)vc)->f, y);
    v[0] = q;
    for (int i = 0; i < 3; ++i) v[1 + i] = q * y[i];
    v[4] = q * (y[0] * y[0] + y[1] * y[1]);
}
/* integral, first moments and transverse second moment over a cylinder about the axis through the centre c */
static void moments(const toylc_qfield *f, const double c[3], const double n[3], double hu, double smax, int nu, int ns,
                    double out[5])
{
    double A[3], B[3];
    for (int i = 0; i < 3; ++i) {
        A[i] = c[i] - n[i];
        B[i] = c[i] + n[i];
    }
    qframe fr;
    qframe_make(&fr, A, B);
    fctx x = {f};
    quad_cyl(&fr, -hu, hu, nu, smax, ns, 24, 12, fun_moments, &x, 5, out);
}

static void test_moments(const model *mp)
{
    const model m = *mp;
    const toylc_nuclear nuc = m.nuc;
    static toylc_qfield f[5];
    for (int k = 0; k < 5; ++k) toylc_qfield_build(&m.p, &nuc, k, &f[k]);
    double o[4][5], zero[3] = {0, 0, 0}, cA[3], cB[3];
    for (int i = 0; i < 3; ++i) {
        cA[i] = -m.g2 * m.R0[i];
        cB[i] = m.g1 * m.R0[i];
    }
    moments(&f[0], zero, m.n, 9.0, 8.0, 14, 8, o[0]);
    moments(&f[1], zero, m.n, 9.0, 8.0, 14, 8, o[1]);
    /* each nucleus moves about its centre with the other's share of R's widths (and the electron's recoil) */
    double wide = fmax(m.sa, m.se);
    moments(&f[2], cA, m.n, 10.0 * m.g2 * wide, 10.0 * m.g2 * wide, 10, 8, o[2]);
    moments(&f[3], cB, m.n, 10.0 * m.g1 * wide, 10.0 * m.g1 * wide, 10, 8, o[3]);
    double e = 0.0, cmi = 0.0;
    for (int k = 0; k < 4; ++k) e = fmax(e, fabs(o[k][0] - 1.0));
    for (int i = 0; i < 3; ++i) cmi = fmax(cmi, fabs(o[1][1 + i] + nuc.mass[0] * o[2][1 + i] + nuc.mass[1] * o[3][1 + i]));
    printf("  <y> electron about the centre of mass: %+.6f %+.6f %+.6f\n", o[1][1], o[1][2], o[1][3]);
    printf("  integrals - 1: midpoint %.1e, electron %.1e, nucleus A %.1e, nucleus B %.1e\n", o[0][0] - 1.0, o[1][0] - 1.0,
           o[2][0] - 1.0, o[3][0] - 1.0);
    check_le("every density integrates to 1, so Gamma_MC to 1 + 1/M_A + 1/M_B", e, 1e-11);
    check_le("centre of mass at the origin: <y_e> + M_A <y_A> + M_B <y_B> = 0 (bohr)", cmi, 1e-10);
}

static void test_clamped(void)
{
    toylc_params p;
    toylc_nuclear nuc;
    rich(&p, &nuc);
    toylc_state s;
    toylc_build(&p, &s);
    double mid[3];
    for (int i = 0; i < 3; ++i) mid[i] = 0.5 * (p.X[0][i] + p.X[1][i]);
    static toylc_qfield f;
    const double pts[3][3] = {{0.3, -0.2, 0.5}, {-0.4, 0.6, -1.1}, {1.2, 0.1, 0.2}};
    double e = 0.0;
    int st = 0;
    const int which[3] = {TOYLC_FIELD_ELECTRON_MID, TOYLC_FIELD_ELECTRON_CM, TOYLC_FIELD_GAMMA_CM};
    for (int w = 0; w < 3; ++w) {
        nuc.mass[0] = nuc.mass[1] = HUGE_VAL;
        st |= toylc_qfield_build(&p, &nuc, which[w], &f);
        for (int k = 0; k < 3; ++k) {
            double r[3] = {mid[0] + pts[k][0], mid[1] + pts[k][1], mid[2] + pts[k][2]}, o[TOYLC_NDERIV];
            toylc_jet_out j;
            toylc_eval_jet(&s, r, 3, &j);
            toylc_qfield_eval(&f, pts[k], 3, o);
            for (int c = 0; c < 20; ++c) e = fmax(e, fabs(o[c] - j.J0[c]) / j.J0[0]);
        }
    }
    check_true("infinitely heavy nuclei build", st == TOYLC_OK);
    check_le("infinitely heavy nuclei: midpoint density and Gamma_MC are the clamped J0, to third derivatives", e, 1e-12);
    /* and the general formulas approach it as sigma^2 ~ M^(-1/2) */
    double d[2];
    for (int k = 0; k < 2; ++k) {
        nuc.mass[0] = nuc.mass[1] = k ? 1e12 : 1e8;
        toylc_qfield_build(&p, &nuc, TOYLC_FIELD_ELECTRON_MID, &f);
        double r[3] = {mid[0] + 0.3, mid[1] - 0.2, mid[2] + 0.5};
        toylc_point pt;
        toylc_eval(&s, r, 0, &pt);
        d[k] = value(&f, pts[0]) - pt.J0;
    }
    printf("  rho - J0 at M = 1e8 and 1e12: %+.6e %+.6e\n", d[0], d[1]);
    check_le("the difference scales as M^(-1/2): |ratio / 100 - 1|", fabs(d[0] / d[1] / 100.0 - 1.0), 1e-3);
}

static void test_symmetry(void)
{
    toylc_params p;
    toylc_params_default(&p);
    toylc_nuclear nuc = {{TOYLC_M_PROTON, TOYLC_M_DEUTERON}, 0.1, 0.1};
    static toylc_qfield mid, cm;
    toylc_qfield_build(&p, &nuc, TOYLC_FIELD_ELECTRON_MID, &mid);
    toylc_qfield_build(&p, &nuc, TOYLC_FIELD_ELECTRON_CM, &cm);
    double sym = 0.0, asym = 0.0;
    for (int k = 0; k < 5; ++k) {
        double a[3] = {0.3 * k - 0.5, 0.2, 0.35 * k + 0.1}, b[3] = {a[0], a[1], -a[2]};
        sym = fmax(sym, fabs(value(&mid, a) / value(&mid, b) - 1.0));
        asym = fmax(asym, fabs(value(&cm, a) / value(&cm, b) - 1.0));
    }
    check_le("HD+, adiabatic: the electron density about the midpoint is g/u symmetric", sym, 1e-13);
    printf("  about the centre of mass it is not: largest |rho(z) / rho(-z) - 1| = %.3e\n", asym);
    check_true("about the total centre of mass it is not (a kinematic shift)", asym > 1e-5);
    /* homonuclear: both frames differ by the scale kappa only */
    nuc.mass[1] = TOYLC_M_PROTON;
    toylc_qfield_build(&p, &nuc, TOYLC_FIELD_ELECTRON_MID, &mid);
    toylc_qfield_build(&p, &nuc, TOYLC_FIELD_ELECTRON_CM, &cm);
    double kappa = 2.0 * TOYLC_M_PROTON / (2.0 * TOYLC_M_PROTON + 1.0), e = 0.0;
    for (int k = 0; k < 5; ++k) {
        double a[3] = {0.3 * k - 0.5, 0.2, 0.35 * k + 0.1}, b[3] = {a[0] * kappa, a[1] * kappa, a[2] * kappa};
        e = fmax(e, fabs(value(&cm, b) * kappa * kappa * kappa / value(&mid, a) - 1.0));
    }
    check_le("H2+: rho_CM(kappa x) kappa^3 = rho_mid(x)", e, 1e-13);
}

/* parity (y, nuclei and E mirrored) and time reversal (spin reversed, weights conjugated) leave every field */
static void test_parity_time(const model *mp)
{
    toylc_params p = mp->p, q = p, t = p;
    for (int i = 0; i < 3; ++i) {
        q.X[0][i] = -p.X[0][i];
        q.X[1][i] = -p.X[1][i];
        q.E[i] = -p.E[i];
    }
    t.chi_re[0] = -p.chi_re[1];
    t.chi_im[0] = p.chi_im[1];
    t.chi_re[1] = p.chi_re[0];
    t.chi_im[1] = -p.chi_im[0];
    for (int n = 0; n < 2; ++n) t.w_im[n] = -p.w_im[n];
    static toylc_qfield a, b, c;
    double par = 0.0, tim = 0.0;
    for (int k = 0; k < 5; ++k) {
        toylc_qfield_build(&p, &mp->nuc, k, &a);
        toylc_qfield_build(&q, &mp->nuc, k, &b);
        toylc_qfield_build(&t, &mp->nuc, k, &c);
        double y[3] = {0.3, -0.2, 0.5}, my[3] = {-0.3, 0.2, -0.5};
        if (k == 2 || k == 3)
            for (int i = 0; i < 3; ++i) {
                y[i] = (k == 3 ? mp->g1 : -mp->g2) * mp->R0[i] + 0.1;
                my[i] = -y[i];
            }
        par = fmax(par, fabs(value(&b, my) / value(&a, y) - 1.0));
        tim = fmax(tim, fabs(value(&c, y) / value(&a, y) - 1.0));
    }
    check_le("parity: every field mirrored", par, 1e-13);
    check_le("time reversal: every field unchanged", tim, 1e-13);
}

/* with the axis fixed (k_perp infinite) the nuclei are spread across it by the electron's recoil only */
static void test_fixed_axis(void)
{
    toylc_params p;
    toylc_params_default(&p);
    toylc_nuclear nuc = {{60.0, 200.0}, 0.1, HUGE_VAL};
    static toylc_qfield mid, a;
    toylc_qfield_build(&p, &nuc, TOYLC_FIELD_ELECTRON_MID, &mid);
    int st = toylc_qfield_build(&p, &nuc, TOYLC_FIELD_NUCLEUS_A_CM, &a);
    check_true("a fixed axis: nucleus fields build (recoil spreads them)", st == TOYLC_OK);
    double n[3] = {0, 0, 1}, zero[3] = {0, 0, 0}, om[5], oa[5], c[3] = {0, 0, -200.0 / 260.0 * 2.0};
    moments(&mid, zero, n, 9.0, 8.0, 14, 8, om);
    double me = 1.0 / 261.0;
    moments(&a, c, n, 4.0, 12.0 * me, 12, 6, oa);
    printf("  <s^2> of the electron %.10f; of nucleus A times M_tot^2 %.10f\n", om[4], oa[4] / (me * me));
    check_le("nucleus A integrates to 1", fabs(oa[0] - 1.0), 1e-11);
    check_le("its transverse spread is the recoil: <s_A^2> M_tot^2 = <s_e^2>", fabs(oa[4] / (me * me) / om[4] - 1.0), 1e-10);
}

static void test_derivatives(const model *mp)
{
    const model m = *mp;
    static toylc_qfield f;
    double worst = 0.0;
    const double off[4] = {-2.0, -1.0, 1.0, 2.0};
    for (int k = 0; k < 5; ++k) {
        toylc_qfield_build(&m.p, &m.nuc, k, &f);
        double h = k == 2 || k == 3 ? 3e-4 : 8e-4, y[3] = {0.3, -0.2, 0.5};
        if (k == 2 || k == 3)
            for (int i = 0; i < 3; ++i) y[i] = (k == 3 ? m.g1 : -m.g2) * m.R0[i] + 0.1;
        for (int n = 1; n <= 6; ++n) {
            double a[TOYLC_NDERIV], b[3][4][TOYLC_NDERIV];
            toylc_qfield_eval(&f, y, n, a);
            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 4; ++j) {
                    double q[3] = {y[0], y[1], y[2]};
                    q[i] += off[j] * h;
                    toylc_qfield_eval(&f, q, n - 1, b[i][j]);
                }
            double scale = 0.0;
            for (int v = n * (n + 1) * (n + 2) / 6; v < (n + 1) * (n + 2) * (n + 3) / 6; ++v) scale = fmax(scale, fabs(a[v]));
            for (int lx = 0; lx <= n; ++lx)
                for (int ly = 0; ly <= n - lx; ++ly) {
                    int e[3] = {lx, ly, n - lx - ly};
                    for (int i = 0; i < 3; ++i) {
                        if (!e[i]) continue;
                        --e[i];
                        int low = toylc_deriv_index(e[0], e[1], e[2]);
                        ++e[i];
                        double fd = (b[i][0][low] - 8.0 * b[i][1][low] + 8.0 * b[i][2][low] - b[i][3][low]) / (12.0 * h);
                        worst = fmax(worst, fabs(fd - a[toylc_deriv_index(e[0], e[1], e[2])]) / scale);
                    }
                }
        }
    }
    check_le("derivatives of all five fields, orders 1 to 6, against differences of the order below", worst, 1e-7);
}

static void test_refusals(void)
{
    toylc_params p;
    toylc_params_default(&p);
    toylc_nuclear nuc = {{HUGE_VAL, TOYLC_M_PROTON}, 0.1, 0.1};
    static toylc_qfield f;
    int a = toylc_qfield_build(&p, &nuc, TOYLC_FIELD_NUCLEUS_A_CM, &f);
    int b = toylc_qfield_build(&p, &nuc, TOYLC_FIELD_NUCLEUS_B_CM, &f);
    int g = toylc_qfield_build(&p, &nuc, TOYLC_FIELD_GAMMA_CM, &f);
    check_true("A infinitely heavy: it sits at the centre of mass (a point, refused); B and Gamma_MC build",
               a != TOYLC_OK && b == TOYLC_OK && g == TOYLC_OK);
    nuc.mass[1] = HUGE_VAL;
    check_true("two infinitely heavy nuclei have no width: their fields are refused",
               toylc_qfield_build(&p, &nuc, TOYLC_FIELD_NUCLEUS_B_CM, &f) != TOYLC_OK);
    toylc_params q = p;
    q.b[2] = 0.1;
    int mag = toylc_qfield_build(&q, &nuc, 0, &f);
    toylc_preset("drive-gauss", &q);
    int drv = toylc_qfield_build(&q, &nuc, 0, &f);
    toylc_preset("base-slater", &q);
    int sl = toylc_qfield_build(&q, &nuc, 0, &f);
    check_true("magnetic field, drive and Slater functions refused", mag && drv && sl);
}

static void test_huge_masses(void)
{
    toylc_params p;
    toylc_preset("gatea-gauss-tilted", &p);
    toylc_nuclear nuc = {{1e308, 1e308}, 0.1, 100.0};
    double sa = NAN, se = NAN;
    toylc_nuclear_widths(&nuc, &sa, &se);
    double want_sa = pow(4.0 * 0.1 * 5e307, -0.25);
    double want_se = 1.0 / (sqrt(2.0) * sqrt(sqrt(100.0)) * sqrt(sqrt(5e307)));
    check_le("toylc_nuclear_widths at mass = 1e308 avoids overflow",
             (isfinite(sa) && isfinite(se)) ? fabs(sa / want_sa - 1.0) + fabs(se / want_se - 1.0) : 1.0, 1e-14);
    toylc_state clamped_s;
    toylc_build(&p, &clamped_s);
    double mid[3];
    for (int i = 0; i < 3; ++i) mid[i] = 0.5 * (p.X[0][i] + p.X[1][i]);
    static toylc_qfield f_cm, f_gam;
    int st1 = toylc_qfield_build(&p, &nuc, TOYLC_FIELD_ELECTRON_CM, &f_cm);
    int st2 = toylc_qfield_build(&p, &nuc, TOYLC_FIELD_GAMMA_CM, &f_gam);
    double y[3] = {0.3, -0.2, 0.5}, r[3] = {mid[0] + 0.3, mid[1] - 0.2, mid[2] + 0.5};
    double o_cm[TOYLC_NDERIV], o_gam[TOYLC_NDERIV];
    toylc_point pt;
    toylc_eval(&clamped_s, r, 0, &pt);
    int ev1 = st1 == TOYLC_OK ? toylc_qfield_eval(&f_cm, y, 0, o_cm) : TOYLC_EINVAL;
    int ev2 = st2 == TOYLC_OK ? toylc_qfield_eval(&f_gam, y, 0, o_gam) : TOYLC_EINVAL;
    check_le("toylc_qfield_build at mass = 1e308 matches clamped J0 without NaN",
             (ev1 == TOYLC_OK && ev2 == TOYLC_OK)
                 ? fabs(o_cm[0] / pt.J0 - 1.0) + fabs(o_gam[0] / pt.J0 - 1.0)
                 : 1.0,
             1e-12);
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    toylc_params p;
    toylc_nuclear nuc;
    rich(&p, &nuc);
    static model m;
    model_make(&m, &p, &nuc);
    test_independent(&m);
    test_moments(&m);
    test_clamped();
    test_symmetry();
    test_parity_time(&m);
    test_fixed_axis();
    test_derivatives(&m);
    test_refusals();
    test_huge_masses();
    return check_report("test_nuclei");
}
