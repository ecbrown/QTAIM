/*
 * toylc_drive.c -- the periodic drive: a moving deformation of the static state. The inverse map X_t is the
 * composition of the modes; its jets are carried together with those of its time derivative. The exact flow map of
 * j / J0 for axial states.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <string.h>

#include "toylc_internal.h"

static void tj_cosine(tj *c, const tj *th, int sine, int n)
{
    double f[TJ_DEG + 1], c0 = cos(th->c[0]), s0 = sin(th->c[0]), fact = 1.0;
    const double cyc[4] = {c0, -s0, -c0, s0}; /* cos, cos', cos'', cos''' */
    for (int m = 0; m <= n; ++m) {
        if (m) fact *= m;
        f[m] = cyc[(m + (sine ? 3 : 0)) % 4] / fact; /* sin = cos shifted by three */
    }
    tj_compose(c, th, f, n);
}

/* one mode applied to Y and its time derivative Yt, jets to order n */
static void apply_mode(const toylc_drive *q, double t, int n, tj Y[3], tj Yt[3])
{
    tj d[3], dt[3], g, gt;
    for (int i = 0; i < 3; ++i) {
        tj_copy(&d[i], &Y[i], n);
        d[i].c[0] -= q->center[i];
        tj_copy(&dt[i], &Yt[i], n);
    }
    if (q->kind != TOYLC_DRIVE_ROTATE && isfinite(q->width)) {
        tj r2, r2t, e;
        tj_zero(&r2, n);
        tj_zero(&r2t, n);
        for (int i = 0; i < 3; ++i) {
            tj_mla(&r2, 1.0, &d[i], &d[i], n);
            tj_mla(&r2t, 2.0, &d[i], &dt[i], n);
        }
        double w2 = q->width * q->width;
        tj_zero(&e, n);
        tj_axpy(&e, -1.0 / w2, &r2, n);
        tj_expj(&g, &e, n);
        tj_zero(&gt, n);
        tj_mla(&gt, -1.0 / w2, &g, &r2t, n);
    } else {
        tj_const(&g, 1.0, n);
        tj_zero(&gt, n);
    }
    double arg = q->omega * t + q->phase, eps = q->amp * cos(arg), deps = -q->amp * q->omega * sin(arg);
    if (q->kind == TOYLC_DRIVE_SHIFT) {
        for (int i = 0; i < 3; ++i) {
            tj_axpy(&Y[i], -eps * q->u[i], &g, n);
            tj_axpy(&Yt[i], -deps * q->u[i], &g, n);
            tj_axpy(&Yt[i], -eps * q->u[i], &gt, n);
        }
    } else if (q->kind == TOYLC_DRIVE_STRAIN) {
        static const int m[3][3] = {{0, 3, 4}, {3, 1, 5}, {4, 5, 2}};
        for (int i = 0; i < 3; ++i) {
            tj h, ht;
            tj_zero(&h, n);
            tj_zero(&ht, n);
            for (int k = 0; k < 3; ++k) {
                tj_axpy(&h, q->S[m[i][k]], &d[k], n);
                tj_axpy(&ht, q->S[m[i][k]], &dt[k], n);
            }
            tj_mla(&Y[i], -eps, &h, &g, n);
            tj_mla(&Yt[i], -deps, &h, &g, n);
            tj_mla(&Yt[i], -eps, &ht, &g, n);
            tj_mla(&Yt[i], -eps, &h, &gt, n);
        }
    } else { /* twist or rigid rotation about the axis u through c */
        tj th, tht, cs, sn, nd, ndt, nx[3], nxt[3], cst, snt;
        tj_zero(&th, n);
        tj_zero(&tht, n);
        if (q->kind == TOYLC_DRIVE_TWIST) {
            tj_axpy(&th, -eps, &g, n);
            tj_axpy(&tht, -deps, &g, n);
            tj_axpy(&tht, -eps, &gt, n);
        } else {
            th.c[0] = -arg;
            tht.c[0] = -q->omega;
        }
        tj_cosine(&cs, &th, 0, n);
        tj_cosine(&sn, &th, 1, n);
        tj_zero(&cst, n);
        tj_zero(&snt, n);
        tj_mla(&cst, -1.0, &sn, &tht, n);
        tj_mla(&snt, 1.0, &cs, &tht, n);
        const double *u = q->u;
        tj_zero(&nd, n);
        tj_zero(&ndt, n);
        for (int i = 0; i < 3; ++i) {
            tj_axpy(&nd, u[i], &d[i], n);
            tj_axpy(&ndt, u[i], &dt[i], n);
        }
        for (int i = 0; i < 3; ++i) {
            int a = (i + 1) % 3, b = (i + 2) % 3;
            tj_zero(&nx[i], n);
            tj_zero(&nxt[i], n);
            tj_axpy(&nx[i], u[a], &d[b], n);
            tj_axpy(&nx[i], -u[b], &d[a], n);
            tj_axpy(&nxt[i], u[a], &dt[b], n);
            tj_axpy(&nxt[i], -u[b], &dt[a], n);
        }
        tj vc; /* 1 - cos */
        tj_zero(&vc, n);
        tj_axpy(&vc, -1.0, &cs, n);
        vc.c[0] += 1.0;
        /* in displacement form, Y + sin u x d + (1 - cos)(u (u . d) - d): a zero angle changes no bit */
        for (int i = 0; i < 3; ++i) {
            tj w, wt;
            tj_zero(&w, n);
            tj_axpy(&w, u[i], &nd, n);
            tj_axpy(&w, -1.0, &d[i], n);
            tj_zero(&wt, n);
            tj_axpy(&wt, u[i], &ndt, n);
            tj_axpy(&wt, -1.0, &dt[i], n);
            tj_mla(&Y[i], 1.0, &sn, &nx[i], n);
            tj_mla(&Y[i], 1.0, &vc, &w, n);
            tj_mla(&Yt[i], 1.0, &snt, &nx[i], n);
            tj_mla(&Yt[i], 1.0, &sn, &nxt[i], n);
            tj_mla(&Yt[i], -1.0, &cst, &w, n);
            tj_mla(&Yt[i], 1.0, &vc, &wt, n);
        }
    }
}

void toylc_drive_jets(const toylc_state *s, const double r[3], double t, int n, tj Y[3], tj Yt[3])
{
    for (int i = 0; i < 3; ++i) {
        tj_zero(&Y[i], n);
        Y[i].c[0] = r[i];
        if (n >= 1) Y[i].c[1 + i] = 1.0;
        tj_zero(&Yt[i], n);
    }
    for (int m = 0; m < s->n_drive; ++m) apply_mode(&s->drive[m], t, n, Y, Yt);
}

void toylc_deform(const toylc_state *s, const double r[3], double t, double X[3], double DX[9], double Xt[3])
{
    tj Y[3], Yt[3];
    toylc_drive_jets(s, r, t, 1, Y, Yt);
    for (int i = 0; i < 3; ++i) {
        X[i] = Y[i].c[0];
        if (Xt) Xt[i] = Yt[i].c[0];
        if (DX)
            for (int k = 0; k < 3; ++k) DX[3 * i + k] = Y[i].c[1 + k];
    }
}

static int solve3(const double A[9], const double b[3], double x[3])
{
    double c0 = A[4] * A[8] - A[5] * A[7], c1 = A[5] * A[6] - A[3] * A[8], c2 = A[3] * A[7] - A[4] * A[6];
    double det = A[0] * c0 + A[1] * c1 + A[2] * c2;
    if (!(fabs(det) > 0.0)) return -1;
    x[0] = (c0 * b[0] + (A[2] * A[7] - A[1] * A[8]) * b[1] + (A[1] * A[5] - A[2] * A[4]) * b[2]) / det;
    x[1] = (c1 * b[0] + (A[0] * A[8] - A[2] * A[6]) * b[1] + (A[2] * A[3] - A[0] * A[5]) * b[2]) / det;
    x[2] = (c2 * b[0] + (A[1] * A[6] - A[0] * A[7]) * b[1] + (A[0] * A[4] - A[1] * A[3]) * b[2]) / det;
    return 0;
}

/* the value and Jacobian of one mode at z */
static void mode_at(const toylc_drive *q, double t, const double z[3], double F[3], double J[9])
{
    tj Y[3], Yt[3];
    for (int i = 0; i < 3; ++i) {
        tj_zero(&Y[i], 1);
        Y[i].c[0] = z[i];
        Y[i].c[1 + i] = 1.0;
        tj_zero(&Yt[i], 1);
    }
    apply_mode(q, t, 1, Y, Yt);
    for (int i = 0; i < 3; ++i) {
        F[i] = Y[i].c[0];
        for (int k = 0; k < 3; ++k) J[3 * i + k] = Y[i].c[1 + k];
    }
}

int32_t toylc_undeform(const toylc_state *s, const double X[3], double t, double r[3])
{
    if (!isfinite(X[0]) || !isfinite(X[1]) || !isfinite(X[2]) || !isfinite(t)) return TOYLC_EINVAL;
    double w[3] = {X[0], X[1], X[2]};
    for (int m = s->n_drive - 1; m >= 0; --m) {
        const toylc_drive *q = &s->drive[m];
        double z[3] = {w[0], w[1], w[2]}, F[3], J[9];
        if (q->kind == TOYLC_DRIVE_TWIST || q->kind == TOYLC_DRIVE_ROTATE) {
            /* the distance from c is kept, so the angle is known: rotate back */
            toylc_drive inv = *q;
            if (q->kind == TOYLC_DRIVE_TWIST) inv.amp = -q->amp;
            else {
                inv.omega = -q->omega;
                inv.phase = -q->phase;
            }
            mode_at(&inv, t, w, z, J);
        } else {
            int done = 0;
            for (int it = 0; it < 100 && !done; ++it) {
                mode_at(q, t, z, F, J);
                double res[3] = {F[0] - w[0], F[1] - w[1], F[2] - w[2]}, dz[3];
                if (solve3(J, res, dz)) return TOYLC_ECONVERGE;
                for (int i = 0; i < 3; ++i) z[i] -= dz[i];
                done = fabs(dz[0]) + fabs(dz[1]) + fabs(dz[2]) <= 4e-16 * (1.0 + fabs(z[0]) + fabs(z[1]) + fabs(z[2]));
            }
            mode_at(q, t, z, F, J);
            if (!(fabs(F[0] - w[0]) + fabs(F[1] - w[1]) + fabs(F[2] - w[2]) <= 1e-13 * (1.0 + fabs(w[0]) + fabs(w[1]) + fabs(w[2]))))
                return TOYLC_ECONVERGE;
        }
        if (!isfinite(z[0]) || !isfinite(z[1]) || !isfinite(z[2])) return TOYLC_ECONVERGE;
        memcpy(w, z, sizeof w);
    }
    memcpy(r, w, sizeof w);
    return TOYLC_OK;
}

/* the static angular velocity about the axis through (x0, y0) along z, and its gradient */
static int32_t angular_velocity(const toylc_state *s, const double Y[3], double *Om, double dOm[3])
{
    double x = Y[0] - s->X[0][0], y = Y[1] - s->X[0][1], r2 = x * x + y * y;
    if (!isfinite(r2)) return TOYLC_ENOREF;
    toylc_state st = *s;
    st.n_drive = 0;
    if (r2 > 1e-12) {
        toylc_point p;
        if (toylc_eval(&st, Y, 1, &p) != TOYLC_OK || !(p.J0 > 0.0)) return TOYLC_ENOREF;
        double num = -y * p.j[0] + x * p.j[1], den = r2 * p.J0;
        if (!(den > 0.0)) return TOYLC_ENOREF;
        *Om = num / den;
        for (int k = 0; k < 3; ++k) {
            double dn = -y * p.Dj[k] + x * p.Dj[3 + k] + (k == 0 ? p.j[1] : 0.0) - (k == 1 ? p.j[0] : 0.0);
            double dd = r2 * p.g[k] + (k == 0 ? 2.0 * x * p.J0 : 0.0) + (k == 1 ? 2.0 * y * p.J0 : 0.0);
            double d2 = den * den;
            dOm[k] = (d2 > 0.0 && isfinite(d2)) ? dn / den - num * dd / d2 : dn / den - (num / den) * (dd / den);
        }
    } else { /* on the axis: Omega = (curl j)_z / 2 J0, constant across by symmetry */
        toylc_jet_out o;
        if (toylc_eval_jet(&st, Y, 2, &o) != TOYLC_OK || !(o.J0[0] > 0.0)) return TOYLC_ENOREF;
        double J0 = o.J0[0], w = o.j[1][toylc_deriv_index(1, 0, 0)] - o.j[0][toylc_deriv_index(0, 1, 0)];
        double wz = o.j[1][toylc_deriv_index(1, 0, 1)] - o.j[0][toylc_deriv_index(0, 1, 1)];
        *Om = w / (2.0 * J0);
        dOm[0] = dOm[1] = 0.0;
        dOm[2] = wz / (2.0 * J0) - *Om * o.J0[toylc_deriv_index(0, 0, 1)] / J0;
    }
    if (!isfinite(*Om) || !isfinite(dOm[0]) || !isfinite(dOm[1]) || !isfinite(dOm[2])) return TOYLC_ENOREF;
    return TOYLC_OK;
}

/* F = DX_t1(r1)^-1 M DX_t0(r0) */
static int32_t chain_jacobian(const toylc_state *s, const double r0[3], double t0, const double r1[3], double t1,
                              const double M[9], double F[9])
{
    double X0[3], A0[9], X1[3], A1[9], B[9];
    toylc_deform(s, r0, t0, X0, A0, NULL);
    toylc_deform(s, r1, t1, X1, A1, NULL);
    for (int i = 0; i < 3; ++i)
        for (int k = 0; k < 3; ++k) B[3 * i + k] = M[3 * i] * A0[k] + M[3 * i + 1] * A0[3 + k] + M[3 * i + 2] * A0[6 + k];
    for (int k = 0; k < 3; ++k) {
        double col[3] = {B[k], B[3 + k], B[6 + k]}, x[3];
        if (solve3(A1, col, x)) return TOYLC_ECONVERGE;
        for (int i = 0; i < 3; ++i) {
            if (!isfinite(x[i])) return TOYLC_ECONVERGE;
            F[3 * i + k] = x[i];
        }
    }
    return TOYLC_OK;
}

int32_t toylc_convective_flow_map(const toylc_state *s, const double r0[3], double t0, double t1, double r1[3],
                                  double F[9])
{
    if (!isfinite(r0[0]) || !isfinite(r0[1]) || !isfinite(r0[2]) || !isfinite(t0) || !isfinite(t1))
        return TOYLC_EINVAL;
    double Y[3];
    toylc_deform(s, r0, t0, Y, NULL, NULL);
    if (!isfinite(Y[0]) || !isfinite(Y[1]) || !isfinite(Y[2])) return TOYLC_ECONVERGE;
    int32_t st = toylc_undeform(s, Y, t1, r1);
    if (st != TOYLC_OK || !F) return st;
    static const double I[9] = {1, 0, 0, 0, 1, 0, 0, 0, 1};
    return chain_jacobian(s, r0, t0, r1, t1, I, F);
}

int32_t toylc_flow_map(const toylc_state *s, const double r0[3], double t0, double t1, double r1[3], double F[9])
{
    if (!isfinite(r0[0]) || !isfinite(r0[1]) || !isfinite(r0[2]) || !isfinite(t0) || !isfinite(t1))
        return TOYLC_EINVAL;
    if (!s->axial) return TOYLC_ENOREF;
    double Y0[3];
    toylc_deform(s, r0, t0, Y0, NULL, NULL);
    if (!isfinite(Y0[0]) || !isfinite(Y0[1]) || !isfinite(Y0[2])) return TOYLC_ECONVERGE;
    double Om, dOm[3];
    int32_t st = angular_velocity(s, Y0, &Om, dOm);
    if (st != TOYLC_OK) return st;
    double th = Om * (t1 - t0);
    if (!isfinite(th)) return TOYLC_ENOREF;
    double c = cos(th), sn = sin(th);
    double px = Y0[0] - s->X[0][0], py = Y0[1] - s->X[0][1];
    double qx = c * px - sn * py, qy = sn * px + c * py;
    double Y1[3] = {s->X[0][0] + qx, s->X[0][1] + qy, Y0[2]};
    st = toylc_undeform(s, Y1, t1, r1);
    if (st != TOYLC_OK || !F) return st;
    /* M = d Y1 / d Y0 */
    double M[9] = {c, -sn, 0.0, sn, c, 0.0, 0.0, 0.0, 1.0};
    for (int k = 0; k < 3; ++k) {
        M[k] += -qy * (t1 - t0) * dOm[k];
        M[3 + k] += qx * (t1 - t0) * dOm[k];
    }
    return chain_jacobian(s, r0, t0, r1, t1, M, F);
}
