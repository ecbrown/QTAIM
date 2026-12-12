/*
 * quad.h -- the tests' own quadratures, independent of the toy and of the references: composite Gauss-Legendre in
 * cylindrical coordinates about the internuclear axis (planar surfaces) and in prolate spheroidal coordinates about
 * the two nuclei (hyperboloid surfaces, cusps), with compensated summation.
 * SPDX-License-Identifier: MIT
 */
#ifndef TOYLC_QUAD_H
#define TOYLC_QUAD_H

#include <math.h>

#define QPI 3.14159265358979323846
#define QMAXN 64
#define QMAXV 8

typedef struct { double s, c; } qsum;
static inline void qadd(qsum *a, double v)
{
    double t = a->s + v;
    a->c += fabs(a->s) >= fabs(v) ? (a->s - t) + v : (v - t) + a->s;
    a->s = t;
}
static inline double qval(const qsum *a) { return a->s + a->c; }

typedef struct { int n; double x[QMAXN], w[QMAXN]; } qrule;
/*
 * Gauss-Legendre by another road than the toy's and the references' Newton iteration on P_n: the nodes are the
 * eigenvalues of the Jacobi matrix (zero diagonal, off-diagonal k / sqrt(4 k^2 - 1)), found by bisection on its Sturm
 * count, and the weights are the Christoffel numbers 2 / sum_(k < n) (2 k + 1) P_k(x)^2.
 */
static inline int qsturm(int n, double x) /* the number of eigenvalues below x */
{
    double d = -x;
    int below = d < 0.0;
    for (int k = 1; k < n; ++k) {
        double b2 = (double)k * k / (4.0 * k * k - 1.0);
        d = -x - b2 / (d != 0.0 ? d : 1e-300);
        below += d < 0.0;
    }
    return below;
}
static inline void qrule_make(qrule *q, int n)
{
    q->n = n;
    for (int i = 0; i < n; ++i) {
        double lo = -1.0, hi = 1.0;
        for (int it = 0; it < 80 && hi - lo > 1e-17; ++it) {
            double m = 0.5 * (lo + hi);
            if (qsturm(n, m) > i) hi = m;
            else lo = m;
        }
        double x = 0.5 * (lo + hi), p0 = 1.0, p1 = x, sum = 1.0;
        for (int k = 1; k < n; ++k) {
            sum += (2.0 * k + 1.0) * p1 * p1;
            double p2 = ((2.0 * k + 1.0) * x * p1 - k * p0) / (k + 1.0);
            p0 = p1;
            p1 = p2;
        }
        q->x[i] = x;
        q->w[i] = 2.0 / sum;
    }
}

typedef struct { double mid[3], e[3], p[3], q[3], R; } qframe;
static inline void qframe_make(qframe *f, const double A[3], const double B[3])
{
    double R2 = 0.0;
    for (int k = 0; k < 3; ++k) {
        f->mid[k] = 0.5 * (A[k] + B[k]);
        f->e[k] = B[k] - A[k];
        R2 += f->e[k] * f->e[k];
    }
    f->R = sqrt(R2);
    for (int k = 0; k < 3; ++k) f->e[k] /= f->R;
    double t[3] = {0.0, 0.0, 0.0};
    t[fabs(f->e[0]) < 0.6 ? 0 : 1] = 1.0;
    double d = t[0] * f->e[0] + t[1] * f->e[1] + t[2] * f->e[2], n = 0.0;
    for (int k = 0; k < 3; ++k) {
        f->p[k] = t[k] - d * f->e[k];
        n += f->p[k] * f->p[k];
    }
    for (int k = 0; k < 3; ++k) f->p[k] /= sqrt(n);
    f->q[0] = f->e[1] * f->p[2] - f->e[2] * f->p[1];
    f->q[1] = f->e[2] * f->p[0] - f->e[0] * f->p[2];
    f->q[2] = f->e[0] * f->p[1] - f->e[1] * f->p[0];
}
static inline void qframe_point(const qframe *f, double u, double s, double phi, double r[3])
{
    for (int k = 0; k < 3; ++k) r[k] = f->mid[k] + u * f->e[k] + s * (cos(phi) * f->p[k] + sin(phi) * f->q[k]);
}

/* integrand: fills v[0 .. nv-1] at the point r with axial coordinate u and distance s from the axis */
typedef void (*qfun)(void *ctx, const double r[3], double u, double s, double *v);

/* u in [ulo, uhi] in nu panels, s in [0, smax] in ns panels, nphi equally spaced azimuths */
static inline void quad_cyl(const qframe *f, double ulo, double uhi, int nu, double smax, int ns, int nphi, int order,
                            qfun fun, void *ctx, int nv, double *out)
{
    qrule g;
    qrule_make(&g, order);
    qsum acc[QMAXV] = {{0, 0}};
    double hu = (uhi - ulo) / nu, hs = smax / ns;
    for (int iu = 0; iu < nu; ++iu)
        for (int i = 0; i < g.n; ++i) {
            double u = ulo + hu * (iu + 0.5 * (1.0 + g.x[i])), wu = 0.5 * hu * g.w[i];
            for (int is = 0; is < ns; ++is)
                for (int j = 0; j < g.n; ++j) {
                    double s = hs * (is + 0.5 * (1.0 + g.x[j])), ws = 0.5 * hs * g.w[j];
                    for (int k = 0; k < nphi; ++k) {
                        double r[3], v[QMAXV];
                        qframe_point(f, u, s, 2.0 * QPI * (k + 0.3) / nphi, r);
                        fun(ctx, r, u, s, v);
                        for (int m = 0; m < nv; ++m) qadd(&acc[m], wu * ws * s * 2.0 * QPI / nphi * v[m]);
                    }
                }
        }
    for (int m = 0; m < nv; ++m) out[m] = qval(&acc[m]);
}

/* xi = (r_A + r_B) / R in [1, 1 + tmax] on graded panels, eta = (r_A - r_B) / R in [lo, hi] in ne panels */
static inline void quad_spheroidal(const qframe *f, double lo, double hi, int ne, double tmax, int nx, int nphi,
                                   int order, qfun fun, void *ctx, int nv, double *out)
{
    qrule g;
    qrule_make(&g, order);
    qsum acc[QMAXV] = {{0, 0}};
    double d = 0.5 * f->R, he = (hi - lo) / ne;
    for (int ix = 0; ix < nx; ++ix) {
        double t0 = tmax * ((double)ix / nx) * ((double)ix / nx), t1 = tmax * ((ix + 1.0) / nx) * ((ix + 1.0) / nx);
        for (int i = 0; i < g.n; ++i) {
            double xi = 1.0 + 0.5 * (t0 + t1) + 0.5 * (t1 - t0) * g.x[i], wx = 0.5 * (t1 - t0) * g.w[i];
            for (int ie = 0; ie < ne; ++ie)
                for (int j = 0; j < g.n; ++j) {
                    double eta = lo + he * (ie + 0.5 * (1.0 + g.x[j])), we = 0.5 * he * g.w[j];
                    double u = d * xi * eta, s = d * sqrt((xi * xi - 1.0) * (1.0 - eta * eta));
                    double vol = d * d * d * (xi * xi - eta * eta);
                    for (int k = 0; k < nphi; ++k) {
                        double r[3], v[QMAXV];
                        qframe_point(f, u, s, 2.0 * QPI * (k + 0.3) / nphi, r);
                        fun(ctx, r, u, s, v);
                        for (int m = 0; m < nv; ++m) qadd(&acc[m], wx * we * vol * 2.0 * QPI / nphi * v[m]);
                    }
                }
        }
    }
    for (int m = 0; m < nv; ++m) out[m] = qval(&acc[m]);
}

#endif
