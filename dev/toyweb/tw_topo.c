/*
 * tw_topo.c -- critical points (the toy's finder), their tracking through the drive (the toy's Newton), bond paths and
 * dividing surfaces traced from the bond points, basins by steepest ascent, and isosurfaces. Numerical, not certified:
 * no completeness is claimed for any list made here.
 *
 * Dividing surfaces: the paths of steepest descent that leave a bond point in the plane of its two negative
 * eigenvectors sweep out the surface of gradient paths that end there. Each starts on that plane with the second-order
 * correction from the third derivatives; descending, nearby paths are drawn onto the surface, not off it. In a plane
 * that is not mapped onto itself the surface's cut is taken from the triangulated fan.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <string.h>

#include "tw.h"

#define TW_STEPS 1600  /* points of one traced path */
#define TW_RAY 64      /* points of one path of a fan after resampling by arc length */
#define TW_MAXRAYS 192
#define TW_START 0.02  /* distance from the bond point at which paths start, bohr */

static double dot3(const double *a, const double *b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
static double len3(const double *a) { return sqrt(dot3(a, a)); }
static double dist3(const double *a, const double *b)
{
    double d[3] = {a[0] - b[0], a[1] - b[1], a[2] - b[2]};
    return len3(d);
}

/* ---------------------------------------------------------------- critical points */
static int cp_rank(const toylc_cp *c) { return (c->flags & TOYLC_CP_DEGENERATE) ? 4 : (c->signature + 3) / 2; }

/* maxima first, then bond, ring and cage points, each by u */
static void order_cps(tw_slot *w)
{
    for (int i = 1; i < w->ncp; ++i) {
        toylc_cp c = w->cp[i];
        double qc[3], q[3];
        tw_to_plane(w, c.x, qc);
        int j = i - 1;
        for (; j >= 0; --j) {
            tw_to_plane(w, w->cp[j].x, q);
            if (cp_rank(&w->cp[j]) < cp_rank(&c) || (cp_rank(&w->cp[j]) == cp_rank(&c) && q[0] <= qc[0])) break;
            w->cp[j + 1] = w->cp[j];
        }
        w->cp[j + 1] = c;
    }
}

static int write_cps(const tw_slot *w, double *out)
{
    int32_t count[4] = {0, 0, 0, 0}, below = 0;
    int ph = toylc_poincare_hopf_above(w->cp, w->ncp, count, &below);
    int n = 0;
    out[n++] = w->ncp;
    for (int k = 0; k < 4; ++k) out[n++] = count[k];
    out[n++] = ph;
    out[n++] = below;
    out[n++] = TOYLC_CP_FLOOR;
    out[n++] = w->ncp >= TW_MAX_CP;
    for (int i = 0; i < w->ncp; ++i) {
        const toylc_cp *c = &w->cp[i];
        double q[3];
        tw_to_plane(w, c->x, q);
        out[n++] = c->signature;
        memcpy(out + n, c->x, sizeof c->x);
        n += 3;
        memcpy(out + n, q, sizeof q);
        n += 3;
        out[n++] = c->J0;
        memcpy(out + n, c->eig, sizeof c->eig);
        n += 3;
        out[n++] = c->rank;
        out[n++] = c->flags;
        out[n++] = c->nucleus;
    }
    return n;
}

int tw_find_cps(tw_slot *w, int use_previous, double *out)
{
    static double extra[3 * TW_MAX_CP];
    static toylc_cp found[TW_MAX_CP];
    if (!w->built) return 0;
    int ne = 0;
    if (use_previous)
        for (int i = 0; i < w->ncp; ++i, ++ne) memcpy(extra + 3 * ne, w->cp[i].x, 3 * sizeof(double));
    int n = toylc_find_cps(&w->s, ne, extra, found, TW_MAX_CP);
    w->ncp = n;
    memcpy(w->cp, found, (size_t)n * sizeof *found);
    order_cps(w);
    return write_cps(w, out);
}

/* follows the stored points: Newton from where they were; cusps move with the deformation */
int tw_track_cps(tw_slot *w, double *out)
{
    static toylc_cp next[TW_MAX_CP];
    if (!w->built) return 0;
    int n = 0;
    for (int i = 0; i < w->ncp; ++i) {
        const toylc_cp *c = &w->cp[i];
        toylc_cp d;
        if (c->flags & TOYLC_CP_CUSP) {
            d = *c;
            double r[3];
            if (c->nucleus < 0 || toylc_undeform(&w->s, w->s.X[c->nucleus], w->s.t, r) != TOYLC_OK) continue;
            memcpy(d.x, r, sizeof r);
            toylc_point pt;
            d.J0 = toylc_eval(&w->s, r, 0, &pt) == TOYLC_OK ? pt.J0 : NAN;
        } else {
            if (toylc_newton(&w->s, c->x, &d) != TOYLC_OK) continue;
        }
        int seen = 0;
        for (int k = 0; k < n; ++k) seen |= dist3(next[k].x, d.x) < 1e-6;
        if (!seen) next[n++] = d;
    }
    w->ncp = n;
    memcpy(w->cp, next, (size_t)n * sizeof *next);
    order_cps(w);
    return write_cps(w, out);
}

/* ---------------------------------------------------------------- paths */
static int flow(const toylc_state *s, const double x[3], double sign, double d[3], double *J, double *slope)
{
    toylc_point pt;
    if (toylc_eval(s, x, 1, &pt) != TOYLC_OK) return -1;
    double n = len3(pt.g);
    if (!(n > 0.0) || !isfinite(n)) return -1;
    for (int i = 0; i < 3; ++i) d[i] = sign * pt.g[i] / n;
    *J = pt.J0;
    *slope = pt.J0 > 0.0 ? n / pt.J0 : 0.0;
    return 0;
}

typedef struct {
    double jmin, rmax, length;
    const double *mid;
    const toylc_cp *targets; /* maxima that end an ascending path */
    int ntargets;
    double capture;
    double tol;
} tw_stop;

/* x' = sign grad J0 / |grad J0| by the Bogacki-Shampine 3(2) pair; returns the number of points, *end the maximum
 * reached or -1 */
static int trace(const toylc_state *s, const double x0[3], double sign, const tw_stop *st, double *path, double *arc,
                 int *end)
{
    double x[3] = {x0[0], x0[1], x0[2]}, k1[3], J, slope, h = 0.005, length = 0.0;
    int n = 0;
    *end = -1;
    memcpy(path, x, sizeof x);
    arc[n++] = 0.0;
    if (flow(s, x, sign, k1, &J, &slope)) return n;
    for (int it = 0; it < 4 * TW_STEPS && n < TW_STEPS; ++it) {
        double near = HUGE_VAL;
        for (int t = 0; t < st->ntargets; ++t) {
            double d = dist3(x, st->targets[t].x);
            if (d < near) near = d;
            if (d < st->capture) {
                *end = t;
                memcpy(path + 3 * n, st->targets[t].x, 3 * sizeof(double));
                arc[n] = length + d;
                return n + 1;
            }
        }
        double hh = h;
        if (st->ntargets && hh > 0.5 * near) hh = 0.5 * near;
        if (hh < 1e-6) hh = 1e-6;
        double y[3], k2[3], k3[3], k4[3], x3[3], J2, s2;
        for (int i = 0; i < 3; ++i) y[i] = x[i] + 0.5 * hh * k1[i];
        if (flow(s, y, sign, k2, &J2, &s2)) break;
        for (int i = 0; i < 3; ++i) y[i] = x[i] + 0.75 * hh * k2[i];
        if (flow(s, y, sign, k3, &J2, &s2)) break;
        for (int i = 0; i < 3; ++i) x3[i] = x[i] + hh * (2.0 * k1[i] + 3.0 * k2[i] + 4.0 * k3[i]) / 9.0;
        double J3, s3;
        if (flow(s, x3, sign, k4, &J3, &s3)) break;
        double err = 0.0;
        for (int i = 0; i < 3; ++i) {
            double e = hh * (-5.0 * k1[i] + 6.0 * k2[i] + 8.0 * k3[i] - 9.0 * k4[i]) / 72.0;
            err += e * e;
        }
        err = sqrt(err);
        if (err > st->tol && hh > 2e-6) {
            double f = 0.9 * cbrt(st->tol / err);
            h = hh * (f < 0.2 ? 0.2 : f);
            continue;
        }
        length += hh;
        memcpy(x, x3, sizeof x);
        memcpy(k1, k4, sizeof k1);
        memcpy(path + 3 * n, x, sizeof x);
        arc[n++] = length;
        double f = err > 0.0 ? 0.9 * cbrt(st->tol / err) : 4.0;
        h = hh * (f > 4.0 ? 4.0 : (f < 0.3 ? 0.3 : f));
        if (h > 0.08) h = 0.08;
        if (J3 < st->jmin || s3 < 1e-7 || length > st->length || (st->mid && dist3(x, st->mid) > st->rmax)) break;
    }
    return n;
}

/* the point of a path at arc length a */
static void at_arc(const double *path, const double *arc, int n, double a, int *k, double r[3])
{
    while (*k < n - 2 && arc[*k + 1] < a) ++*k;
    double span = n > 1 ? arc[*k + 1] - arc[*k] : 0.0;
    double f = span > 0.0 ? (a - arc[*k]) / span : 0.0;
    if (f < 0.0) f = 0.0;
    if (f > 1.0) f = 1.0;
    for (int i = 0; i < 3; ++i) r[i] = n > 1 ? path[3 * *k + i] + f * (path[3 * *k + 3 + i] - path[3 * *k + i]) : path[i];
}

static void resample(const double *path, const double *arc, int n, int m, double *out)
{
    int k = 0;
    for (int j = 0; j < m; ++j) at_arc(path, arc, n, arc[n - 1] * j / (m - 1), &k, out + 3 * j);
}

/* the Hessian eigenframe of a bond point with the third derivatives in it: v[0], v[1] the negative eigenvectors */
typedef struct {
    double b[3], w[3], v[3][3], T[3][3][3], J0;
} tw_bond;

static int bond_frame(const toylc_state *s, const double b[3], tw_bond *o)
{
    toylc_point pt;
    if (toylc_eval(s, b, 3, &pt) != TOYLC_OK) return -1;
    double H[9], V[9];
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) H[3 * i + j] = toylc_h(pt.H, i, j);
    toylc_eig3(H, o->w, V);
    if (!(o->w[1] < 0.0 && o->w[2] > 0.0)) return -1;
    memcpy(o->b, b, sizeof o->b);
    o->J0 = pt.J0;
    for (int a = 0; a < 3; ++a)
        for (int i = 0; i < 3; ++i) o->v[a][i] = V[3 * i + a];
    for (int a = 0; a < 3; ++a)
        for (int c = 0; c < 3; ++c)
            for (int d = 0; d < 3; ++d) {
                double t = 0.0;
                for (int i = 0; i < 3; ++i)
                    for (int j = 0; j < 3; ++j)
                        for (int k = 0; k < 3; ++k) t += toylc_t(pt.T, i, j, k) * o->v[a][i] * o->v[c][j] * o->v[d][k];
                o->T[a][c][d] = t;
            }
    return 0;
}

/* a start on the surface at angle phi in the (v0, v1) plane, to second order */
static void surface_start(const tw_bond *o, double phi, double r[3])
{
    double a[2] = {TW_START * cos(phi), TW_START * sin(phi)}, h = 0.0;
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j) h += 0.5 * a[i] * a[j] * o->T[2][i][j] / (o->w[i] + o->w[j] - o->w[2]);
    for (int k = 0; k < 3; ++k) r[k] = o->b[k] + a[0] * o->v[0][k] + a[1] * o->v[1][k] + h * o->v[2][k];
}

/* a start on the bond path, side +1 or -1, to second order */
static void path_start(const tw_bond *o, double side, double r[3])
{
    double z = side * TW_START, a[2];
    for (int i = 0; i < 2; ++i) a[i] = 0.5 * z * z * o->T[i][2][2] / (2.0 * o->w[2] - o->w[i]);
    for (int k = 0; k < 3; ++k) r[k] = o->b[k] + z * o->v[2][k] + a[0] * o->v[0][k] + a[1] * o->v[1][k];
}

static tw_stop descent_stop(const toylc_state *s, const tw_bond *o, const double *mid)
{
    double d[3] = {s->X[1][0] - s->X[0][0], s->X[1][1] - s->X[0][1], s->X[1][2] - s->X[0][2]};
    tw_stop st = {1e-5 * o->J0, 0.5 * len3(d) + 4.5, 14.0, mid, NULL, 0, 0.0, 1e-7};
    return st;
}

/* the two paths of a surface that stay in the plane, when the plane is mapped onto itself; returns 0 when they leave it.
 * Their points go to a and b */
static int plane_paths(const tw_slot *w, const toylc_state *s, const tw_bond *o, double *a, double *aa, int *na,
                       double *b, double *ba, int *nb)
{
    double q[3];
    tw_to_plane(w, o->b, q);
    if (fabs(q[2]) > 1e-8) return 0;
    /* the direction in the negative eigenplane that lies in the plane */
    double c0 = dot3(o->v[1], w->en), c1 = -dot3(o->v[0], w->en), n = sqrt(c0 * c0 + c1 * c1);
    if (n < 1e-10) return 0;
    double phi = atan2(c1 / n, c0 / n);
    tw_stop st = descent_stop(s, o, w->origin);
    double x0[3];
    int end;
    surface_start(o, phi, x0);
    *na = trace(s, x0, -1.0, &st, a, aa, &end);
    surface_start(o, phi + TW_PI, x0);
    *nb = trace(s, x0, -1.0, &st, b, ba, &end);
    for (int k = 0; k < 2; ++k) {
        const double *p = k ? b : a;
        int m = k ? *nb : *na;
        for (int i = 0; i < m; ++i) {
            double qq[3];
            tw_to_plane(w, p + 3 * i, qq);
            if (fabs(qq[2]) > 1e-6) return 0;
        }
    }
    return 1;
}

static double fan_gap(const double *a, const double *b)
{
    double g = 0.0;
    for (int j = 0; j < TW_RAY; ++j) {
        double d = dist3(a + 3 * j, b + 3 * j);
        if (d > g) g = d;
    }
    return g;
}

/* the fan of descending paths, with angles inserted where neighbours part; returns the number of paths */
static int fan(const toylc_state *s, const tw_bond *o, const double *mid, int rays, double *pts, double *phi)
{
    static double path[3 * TW_STEPS], arc[TW_STEPS], tmp[3 * TW_RAY];
    tw_stop st = descent_stop(s, o, mid);
    if (rays < 8) rays = 8;
    if (rays > TW_MAXRAYS) rays = TW_MAXRAYS;
    int n = rays, end;
    for (int i = 0; i < n; ++i) {
        double x0[3];
        phi[i] = 2.0 * TW_PI * i / n;
        surface_start(o, phi[i], x0);
        int m = trace(s, x0, -1.0, &st, path, arc, &end);
        resample(path, arc, m, TW_RAY, pts + 3 * TW_RAY * i);
    }
    for (int pass = 0; pass < 3; ++pass) {
        for (int i = 0; i < n && n < TW_MAXRAYS; ++i) {
            int j = (i + 1) % n;
            double next = j ? phi[j] : 2.0 * TW_PI;
            if (next - phi[i] < 1e-3 || fan_gap(pts + 3 * TW_RAY * i, pts + 3 * TW_RAY * j) < 0.45) continue;
            double x0[3], f = 0.5 * (phi[i] + next);
            surface_start(o, f, x0);
            int m = trace(s, x0, -1.0, &st, path, arc, &end);
            resample(path, arc, m, TW_RAY, tmp);
            memmove(pts + 3 * TW_RAY * (i + 2), pts + 3 * TW_RAY * (i + 1), (size_t)(3 * TW_RAY * (n - i - 1)) * sizeof(double));
            memmove(phi + i + 2, phi + i + 1, (size_t)(n - i - 1) * sizeof(double));
            memcpy(pts + 3 * TW_RAY * (i + 1), tmp, sizeof tmp);
            phi[i + 1] = f;
            ++n;
            ++i;
        }
    }
    return n;
}

/* ---- records written by tw_surfaces ----
 * 1 bond path:   1, bond, count, (u v w) x count
 * 2 fan:         2, bond, rays, points, (u v w) x rays x points
 * 3 plane cut:   3, bond, in_plane (1: paths traced in the plane, 0: cut of the fan), segments, (u1 v1 u2 v2) x segments
 * 4 summary:     4, greatest distance of traced points from the exact surface (-1: no exact surface), fans
 * 5 carried:     5, count, residual of zero flux on it off the axis, u where it crosses the axis, u of the nearest bond
 *                point of J0(t), (u v) x count: the static surface moved by the deformation
 * 0 end
 */
typedef struct { double *out; int used, cap, full; } tw_writer;
static double *claim(tw_writer *t, int n)
{
    if (t->used + n + 1 > t->cap) {
        t->full = 1;
        return NULL;
    }
    double *p = t->out + t->used;
    t->used += n;
    return p;
}

static double exact_worst(const tw_slot *w, const refga_case *c, const double *x, int n, double worst)
{
    double d[3] = {w->s.X[1][0] - w->s.X[0][0], w->s.X[1][1] - w->s.X[0][1], w->s.X[1][2] - w->s.X[0][2]};
    for (int i = 0; i < n; ++i) {
        if (dist3(x + 3 * i, w->origin) > 0.5 * len3(d) + 2.0) continue;
        double e = fabs(tw_surface_distance(c, x + 3 * i));
        if (e > worst) worst = e;
    }
    return worst;
}

static void put_curve(tw_writer *t, const tw_slot *w, int bond, const double *a, int na, const double *b, int nb)
{
    int seg = (na > 1 ? na - 1 : 0) + (nb > 1 ? nb - 1 : 0) + 2;
    double *p = claim(t, 4 + 4 * seg);
    if (!p) return;
    p[0] = 3.0;
    p[1] = bond;
    p[2] = 1.0;
    p[3] = seg;
    double *q = p + 4, bq[3];
    tw_to_plane(w, w->cp[bond].x, bq);
    for (int side = 0; side < 2; ++side) {
        const double *x = side ? b : a;
        int m = side ? nb : na;
        double prev[3] = {bq[0], bq[1], bq[2]};
        for (int i = 0; i < m; ++i) {
            double c[3];
            tw_to_plane(w, x + 3 * i, c);
            q[0] = prev[0]; q[1] = prev[1]; q[2] = c[0]; q[3] = c[1];
            q += 4;
            memcpy(prev, c, sizeof c);
        }
        if (m < 1) { q[0] = q[2] = bq[0]; q[1] = q[3] = bq[1]; q += 4; }
    }
}

/* the cut of a fan (points in plane coordinates, TW_RAY per path, n paths) by the plane w = 0 */
static void put_cut(tw_writer *t, int bond, const double *uvw, int n, const double bq[3])
{
    static double seg[4 * 2 * TW_RAY * TW_MAXRAYS];
    int ns = 0;
    for (int i = 0; i < n; ++i) {
        const double *a = uvw + 3 * TW_RAY * i, *b = uvw + 3 * TW_RAY * ((i + 1) % n);
        for (int j = -1; j < TW_RAY - 1; ++j) {
            const double *tri[2][3] = {{j < 0 ? bq : a + 3 * j, a + 3 * (j + 1), b + 3 * (j + 1)},
                                       {j < 0 ? bq : a + 3 * j, b + 3 * (j + 1), j < 0 ? bq : b + 3 * j}};
            for (int k = 0; k < (j < 0 ? 1 : 2); ++k) {
                double p[2][2];
                int m = 0;
                for (int e = 0; e < 3 && m < 2; ++e) {
                    const double *u = tri[k][e], *v = tri[k][(e + 1) % 3];
                    double du = u[2], dv = v[2];
                    if ((du >= 0.0) == (dv >= 0.0)) continue;
                    double f = du / (du - dv);
                    p[m][0] = u[0] + f * (v[0] - u[0]);
                    p[m][1] = u[1] + f * (v[1] - u[1]);
                    ++m;
                }
                if (m == 2) {
                    seg[4 * ns] = p[0][0]; seg[4 * ns + 1] = p[0][1]; seg[4 * ns + 2] = p[1][0]; seg[4 * ns + 3] = p[1][1];
                    ++ns;
                }
            }
        }
    }
    double *q = claim(t, 4 + 4 * ns);
    if (!q) return;
    q[0] = 3.0;
    q[1] = bond;
    q[2] = 0.0;
    q[3] = ns;
    memcpy(q + 4, seg, (size_t)(4 * ns) * sizeof(double));
}

/* the static surface of a driven state, carried by the deformation: the image under X_t^-1 of the plane curve of the
 * static state. With it: the largest |n . grad J0| / |grad J0| of J0(t) on the carried curve between 0.3 and 2 bohr from
 * the axis (n its normal; where it crosses the axis the ratio is 1 unless J0(t) has a critical point there, by
 * symmetry), where it crosses the axis, and the bond point of J0(t) nearest that crossing */
static void carried(tw_writer *t, const tw_slot *w)
{
    static toylc_state still;
    static toylc_cp cps[TW_MAX_CP];
    static double a[3 * TW_STEPS], aa[TW_STEPS], b[3 * TW_STEPS], ba[TW_STEPS], uv[2 * (2 * TW_STEPS + 1)];
    if (w->s.n_drive == 0) return;
    still = w->s;
    still.n_drive = 0;
    int n = toylc_find_cps(&still, 0, NULL, cps, TW_MAX_CP);
    for (int c = 0; c < n; ++c) {
        tw_bond o;
        int na = 0, nb = 0;
        if (cps[c].signature != -1 || bond_frame(&still, cps[c].x, &o)) continue;
        if (!plane_paths(w, &still, &o, a, aa, &na, b, ba, &nb)) continue;
        int m = 0;
        double worst = 0.0, cross_u = NAN;
        /* one curve: the first path backwards, the bond point, the second path */
        for (int i = 0; i < na + 1 + nb; ++i) {
            const double *X = i < na ? a + 3 * (na - 1 - i) : (i == na ? o.b : b + 3 * (i - na - 1));
            double r[3], q[3];
            if (toylc_undeform(&w->s, X, w->s.t, r) != TOYLC_OK) continue;
            tw_to_plane(w, r, q);
            if (fabs(q[2]) > 1e-6) return; /* the deformation leaves the plane */
            if (i == na) cross_u = q[0];
            uv[2 * m] = q[0];
            uv[2 * m + 1] = q[1];
            ++m;
        }
        for (int i = 2; i < m - 2; ++i) {
            double tu = uv[2 * i + 2] - uv[2 * i - 2], tv = uv[2 * i + 3] - uv[2 * i - 1], tn = sqrt(tu * tu + tv * tv);
            double across = fabs(uv[2 * i + 1]);
            if (!(tn > 1e-9) || across < 0.3 || across > 2.0) continue;
            double r[3];
            tw_from_plane(w, uv[2 * i], uv[2 * i + 1], 0.0, r);
            toylc_point pt;
            if (toylc_eval(&w->s, r, 1, &pt) != TOYLC_OK) continue;
            double gu = dot3(pt.g, w->eu), gv = dot3(pt.g, w->ev), g = len3(pt.g);
            double f = g > 0.0 ? fabs(gu * (-tv / tn) + gv * (tu / tn)) / g : 0.0;
            if (f > worst) worst = f;
        }
        double bond_u = NAN, near = HUGE_VAL;
        for (int k = 0; k < w->ncp; ++k) {
            double q[3];
            if (w->cp[k].signature != -1) continue;
            tw_to_plane(w, w->cp[k].x, q);
            double d = (q[0] - cross_u) * (q[0] - cross_u) + q[1] * q[1] + q[2] * q[2];
            if (d < near) {
                near = d;
                bond_u = q[0];
            }
        }
        double *p = claim(t, 5 + 2 * m);
        if (!p) return;
        p[0] = 5.0;
        p[1] = m;
        p[2] = worst;
        p[3] = cross_u;
        p[4] = bond_u;
        memcpy(p + 5, uv, (size_t)(2 * m) * sizeof(double));
    }
}

int tw_surfaces(tw_slot *w, int rays, int flags, double *out, int cap)
{
    static double path[3 * TW_STEPS], arc[TW_STEPS], a[3 * TW_STEPS], aa[TW_STEPS], b[3 * TW_STEPS], ba[TW_STEPS];
    static double pts[3 * TW_RAY * TW_MAXRAYS], uvw[3 * TW_RAY * TW_MAXRAYS], phi[TW_MAXRAYS];
    static toylc_cp maxima[TW_MAX_CP];
    tw_writer t = {out, 0, cap, 0};
    if (!w->built) {
        out[0] = 0.0;
        return 1;
    }
    refga_case c;
    const char *why;
    int family = tw_family(&w->p, &c, &why) == 0;
    double worst = family ? 0.0 : -1.0;
    int fans = 0, nm = 0;
    for (int k = 0; k < w->ncp; ++k)
        if (w->cp[k].signature == -3) maxima[nm++] = w->cp[k];
    for (int k = 0; k < w->ncp && !t.full; ++k) {
        if (w->cp[k].signature != -1 || (w->cp[k].flags & TOYLC_CP_DEGENERATE)) continue;
        tw_bond o;
        if (bond_frame(&w->s, w->cp[k].x, &o)) continue;
        /* the bond path: up both ways to a maximum */
        for (int side = -1; side <= 1; side += 2) {
            double x0[3];
            path_start(&o, side, x0);
            tw_stop st = {0.0, 20.0, 12.0, NULL, maxima, nm, 0.012, 1e-7};
            int end, m = trace(&w->s, x0, 1.0, &st, path, arc, &end);
            double *p = claim(&t, 3 + 3 * (m + 1));
            if (!p) break;
            p[0] = 1.0;
            p[1] = k;
            p[2] = m + 1;
            tw_to_plane(w, o.b, p + 3);
            for (int i = 0; i < m; ++i) tw_to_plane(w, path + 3 * i, p + 6 + 3 * i);
        }
        /* the surface: in the plane when the plane is mapped onto itself, else the cut of the fan */
        int na = 0, nb = 0, in_plane = plane_paths(w, &w->s, &o, a, aa, &na, b, ba, &nb);
        if (in_plane) {
            put_curve(&t, w, k, a, na, b, nb);
            if (family) worst = exact_worst(w, &c, a, na, exact_worst(w, &c, b, nb, worst));
        }
        if ((flags & 1) || !in_plane) {
            int nr = fan(&w->s, &o, w->origin, rays, pts, phi);
            for (int i = 0; i < nr * TW_RAY; ++i) tw_to_plane(w, pts + 3 * i, uvw + 3 * i);
            if (family) worst = exact_worst(w, &c, pts, nr * TW_RAY, worst);
            if (!in_plane) {
                double bq[3];
                tw_to_plane(w, o.b, bq);
                put_cut(&t, k, uvw, nr, bq);
            }
            if (flags & 1) {
                double *p = claim(&t, 4 + 3 * TW_RAY * nr);
                if (p) {
                    p[0] = 2.0;
                    p[1] = k;
                    p[2] = nr;
                    p[3] = TW_RAY;
                    memcpy(p + 4, uvw, (size_t)(3 * TW_RAY * nr) * sizeof(double));
                    ++fans;
                }
            }
        }
    }
    if (flags & 2) carried(&t, w);
    double *p = claim(&t, 3);
    if (p) {
        p[0] = 4.0;
        p[1] = worst;
        p[2] = fans;
    }
    out[t.used++] = 0.0;
    return t.used;
}

/* ---------------------------------------------------------------- basins */
static int sorted_maxima(const tw_slot *w, const toylc_cp **m)
{
    int n = 0;
    for (int k = 0; k < w->ncp; ++k)
        if (w->cp[k].signature == -3) m[n++] = &w->cp[k]; /* already ordered by u */
    return n;
}

/* steepest ascent by the midpoint rule with a fixed step until near a maximum; its number from 1, or 0 */
int tw_ascend(const tw_slot *w, const double r[3], double step)
{
    const toylc_cp *m[TW_MAX_CP];
    double capture[TW_MAX_CP];
    int n = sorted_maxima(w, m);
    if (!n) return 0;
    for (int i = 0; i < n; ++i) {
        capture[i] = 0.08;
        for (int k = 0; k < w->ncp; ++k) {
            if (&w->cp[k] == m[i]) continue;
            double d = 0.5 * dist3(w->cp[k].x, m[i]->x);
            if (d < capture[i]) capture[i] = d;
        }
    }
    double p[3] = {r[0], r[1], r[2]}, h = step;
    for (int i = 0; i < n; ++i)
        if (h > capture[i]) h = capture[i];
    for (int it = 0; it < 2000; ++it) {
        for (int i = 0; i < n; ++i)
            if (dist3(p, m[i]->x) < capture[i]) return i + 1;
        double k1[3], k2[3], q[3], J, slope;
        if (flow(&w->s, p, 1.0, k1, &J, &slope)) return 0;
        for (int i = 0; i < 3; ++i) q[i] = p[i] + 0.5 * h * k1[i];
        if (flow(&w->s, q, 1.0, k2, &J, &slope)) return 0;
        for (int i = 0; i < 3; ++i) p[i] += h * k2[i];
    }
    return 0;
}

/* one row of a basin map: nu labels, then the number of points farther than margin from the exact surface, of those
 * whose ascent agrees with their side of it, and of points that reached no maximum */
int tw_basin_row(tw_slot *w, int j, int nu, int nv, double umin, double umax, double vmin, double vmax, double margin,
                 double *out)
{
    if (!w->built || nu < 2 || nv < 2) return 0;
    refga_case c;
    const char *why;
    int family = tw_family(&w->p, &c, &why) == 0;
    double v = vmin + (vmax - vmin) * j / (nv - 1);
    int far = 0, agree = 0, none = 0;
    for (int i = 0; i < nu; ++i) {
        double u = umin + (umax - umin) * i / (nu - 1), r[3];
        tw_from_plane(w, u, v, 0.0, r);
        int label = tw_ascend(w, r, 0.02);
        out[i] = label;
        if (!label) ++none;
        if (family) {
            double d = tw_surface_distance(&c, r);
            if (fabs(d) > margin) {
                ++far;
                if (label == (d < 0.0 ? 1 : 2)) ++agree;
            }
        }
    }
    out[nu] = family ? far : -1;
    out[nu + 1] = family ? agree : -1;
    out[nu + 2] = none;
    return nu + 3;
}

/* ---------------------------------------------------------------- isosurfaces (marching tetrahedra) */
#define TW_ISO 160000

static void edge_point(const double *pa, double va, const double *pb, double vb, double level, double *p)
{
    double f = (level - va) / (vb - va);
    for (int k = 0; k < 3; ++k) p[k] = pa[k] + f * (pb[k] - pa[k]);
}

/* the surface J0 = level on a grid of spacing step over u in [umin, umax], v and w in [-vmax, vmax] (cut: w <= 0), as
 * triangles (u v w) x 3 and the basin of each; labels: the side of the exact surface where there is one, else the
 * ascent from the cube's centre. Returns the number of doubles written, the first the number of triangles */
int tw_isosurface(tw_slot *w, double level, double step, double umin, double umax, double vmax, int cut, double *out,
                  int cap)
{
    static double value[TW_ISO];
    if (!w->built || !(level > 0.0) || !(step > 0.0)) return 0;
    int nu, nv, nw;
    for (;;) {
        nu = (int)ceil((umax - umin) / step) + 1;
        nv = (int)ceil(2.0 * vmax / step) + 1;
        nw = (int)ceil((cut ? vmax : 2.0 * vmax) / step) + 1;
        if ((long)nu * nv * nw <= TW_ISO) break;
        step *= 1.15;
    }
    double du = (umax - umin) / (nu - 1), dv = 2.0 * vmax / (nv - 1), dw = (cut ? vmax : 2.0 * vmax) / (nw - 1);
    double target = log(level);
    for (int k = 0; k < nw; ++k)
        for (int j = 0; j < nv; ++j)
            for (int i = 0; i < nu; ++i) {
                double r[3];
                tw_from_plane(w, umin + i * du, -vmax + j * dv, -vmax + k * dw, r);
                toylc_point pt;
                double J = toylc_eval(&w->s, r, 0, &pt) == TOYLC_OK ? pt.J0 : 0.0;
                value[(k * nv + j) * nu + i] = J > 1e-300 ? log(J) : -690.0;
            }
    refga_case c;
    const char *why;
    int family = tw_family(&w->p, &c, &why) == 0;
    static const int corner[8][3] = {{0, 0, 0}, {1, 0, 0}, {1, 1, 0}, {0, 1, 0}, {0, 0, 1}, {1, 0, 1}, {1, 1, 1}, {0, 1, 1}};
    static const int tet[6][4] = {{0, 5, 1, 6}, {0, 1, 2, 6}, {0, 2, 3, 6}, {0, 3, 7, 6}, {0, 7, 4, 6}, {0, 4, 5, 6}};
    int used = 1, ntri = 0;
    for (int k = 0; k < nw - 1; ++k)
        for (int j = 0; j < nv - 1; ++j)
            for (int i = 0; i < nu - 1; ++i) {
                double p[8][3], f[8];
                int above = 0;
                for (int q = 0; q < 8; ++q) {
                    int ii = i + corner[q][0], jj = j + corner[q][1], kk = k + corner[q][2];
                    p[q][0] = umin + ii * du;
                    p[q][1] = -vmax + jj * dv;
                    p[q][2] = -vmax + kk * dw;
                    f[q] = value[(kk * nv + jj) * nu + ii];
                    above += f[q] > target;
                }
                if (above == 0 || above == 8) continue;
                int label = 0;
                if (!family) {
                    double r[3];
                    tw_from_plane(w, p[0][0] + 0.5 * du, p[0][1] + 0.5 * dv, p[0][2] + 0.5 * dw, r);
                    label = tw_ascend(w, r, 0.04);
                }
                for (int t = 0; t < 6; ++t) {
                    int in[4], nin = 0, outv[4], nout = 0;
                    for (int q = 0; q < 4; ++q) {
                        if (f[tet[t][q]] > target) in[nin++] = tet[t][q];
                        else outv[nout++] = tet[t][q];
                    }
                    double e[4][3];
                    int ne = 0, tris = 0;
                    if (nin == 1 || nin == 3) {
                        int apex = nin == 1 ? in[0] : outv[0];
                        const int *rest = nin == 1 ? outv : in;
                        for (int q = 0; q < 3; ++q) edge_point(p[apex], f[apex], p[rest[q]], f[rest[q]], target, e[ne++]);
                        tris = 1;
                    } else if (nin == 2) {
                        edge_point(p[in[0]], f[in[0]], p[outv[0]], f[outv[0]], target, e[0]);
                        edge_point(p[in[0]], f[in[0]], p[outv[1]], f[outv[1]], target, e[1]);
                        edge_point(p[in[1]], f[in[1]], p[outv[1]], f[outv[1]], target, e[2]);
                        edge_point(p[in[1]], f[in[1]], p[outv[0]], f[outv[0]], target, e[3]);
                        tris = 2;
                    }
                    for (int s = 0; s < tris; ++s) {
                        if (used + 10 > cap) goto full;
                        const double *v0 = e[0], *v1 = e[s + 1], *v2 = e[s + 2];
                        memcpy(out + used, v0, 3 * sizeof(double));
                        memcpy(out + used + 3, v1, 3 * sizeof(double));
                        memcpy(out + used + 6, v2, 3 * sizeof(double));
                        int lab = label;
                        if (family) {
                            double r[3];
                            tw_from_plane(w, (v0[0] + v1[0] + v2[0]) / 3.0, (v0[1] + v1[1] + v2[1]) / 3.0,
                                          (v0[2] + v1[2] + v2[2]) / 3.0, r);
                            lab = tw_surface_distance(&c, r) < 0.0 ? 1 : 2;
                        }
                        out[used + 9] = lab;
                        used += 10;
                        ++ntri;
                    }
                }
            }
full:
    out[0] = ntri;
    return used;
}
