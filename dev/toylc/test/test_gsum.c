/*
 * test_gsum.c -- the Gaussian-sum variant: evaluation against its closed forms and differences, dyadic parameters, the
 * critical points found numerically (residuals, Poincare-Hopf, repeated searches from quasi-random seeds), no
 * symmetry, and a line where three basins meet.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "check.h"
#include "toylc.h"

/* value, gradient and Hessian from the closed forms, written apart */
static double closed(const toylc_gsum *g, const double x[3], double gr[3], double H[9])
{
    double f = 0.0;
    for (int i = 0; i < 3; ++i) gr[i] = 0.0;
    for (int i = 0; i < 9; ++i) H[i] = 0.0;
    for (int a = 0; a < g->n; ++a) {
        double d[3] = {x[0] - g->A[a][0], x[1] - g->A[a][1], x[2] - g->A[a][2]}, al = g->alpha[a];
        double e = g->w[a] * exp(-al * (d[0] * d[0] + d[1] * d[1] + d[2] * d[2]));
        f += e;
        for (int i = 0; i < 3; ++i) {
            gr[i] -= 2.0 * al * d[i] * e;
            for (int j = 0; j < 3; ++j) H[3 * i + j] += e * (4.0 * al * al * d[i] * d[j] - (i == j ? 2.0 * al : 0.0));
        }
    }
    return f;
}

static void test_eval(const toylc_gsum *g)
{
    double e = 0.0, fd = 0.0;
    static const int ij[6][2] = {{0, 0}, {0, 1}, {0, 2}, {1, 1}, {1, 2}, {2, 2}};
    for (int k = 0; k < 6; ++k) {
        double x[3] = {0.4 * k - 0.3, 0.7 - 0.2 * k, 0.15 * k}, o[TOYLC_NDERIV], gr[3], H[9];
        toylc_gsum_eval(g, x, 2, o);
        double f = closed(g, x, gr, H);
        e = fmax(e, fabs(o[0] - f) / f);
        for (int i = 0; i < 3; ++i) e = fmax(e, fabs(o[1 + i] - gr[i]) / f);
        for (int i = 0; i < 6; ++i) e = fmax(e, fabs(o[4 + i] - H[3 * ij[i][0] + ij[i][1]]) / f);
        for (int n = 3; n <= 6; ++n) {
            double a[TOYLC_NDERIV], b[3][4][TOYLC_NDERIV], h = 1e-3, scale = 0.0;
            static const double off[4] = {-2.0, -1.0, 1.0, 2.0};
            toylc_gsum_eval(g, x, n, a);
            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 4; ++j) {
                    double q[3] = {x[0], x[1], x[2]};
                    q[i] += off[j] * h;
                    toylc_gsum_eval(g, q, n - 1, b[i][j]);
                }
            for (int v = n * (n + 1) * (n + 2) / 6; v < (n + 1) * (n + 2) * (n + 3) / 6; ++v) scale = fmax(scale, fabs(a[v]));
            for (int lx = 0; lx <= n; ++lx)
                for (int ly = 0; ly <= n - lx; ++ly) {
                    int p[3] = {lx, ly, n - lx - ly};
                    for (int i = 0; i < 3; ++i) {
                        if (!p[i]) continue;
                        --p[i];
                        int low = toylc_deriv_index(p[0], p[1], p[2]);
                        ++p[i];
                        double d = (b[i][0][low] - 8.0 * b[i][1][low] + 8.0 * b[i][2][low] - b[i][3][low]) / (12.0 * h);
                        fd = fmax(fd, fabs(d - a[toylc_deriv_index(p[0], p[1], p[2])]) / scale);
                    }
                }
        }
    }
    check_le("value, gradient and Hessian vs the closed forms", e, 1e-14);
    check_le("orders 3 to 6 vs differences of the order below", fd, 1e-8);
}

/* ascend along grad f from x until within r of a maximum; its index, or -1 */
static int ascend(const toylc_gsum *g, const double x0[3], const toylc_cp *cp, int n)
{
    double x[3] = {x0[0], x0[1], x0[2]};
    for (int it = 0; it < 20000; ++it) {
        double gr[3], H[9];
        closed(g, x, gr, H);
        for (int k = 0; k < n; ++k)
            if (cp[k].signature == -3) {
                double d = hypot(hypot(x[0] - cp[k].x[0], x[1] - cp[k].x[1]), x[2] - cp[k].x[2]);
                if (d < 0.02) return k;
            }
        double len = sqrt(gr[0] * gr[0] + gr[1] * gr[1] + gr[2] * gr[2]), h = 0.005;
        if (!(len > 0.0)) return -1;
        double m[3], g2[3];
        for (int i = 0; i < 3; ++i) m[i] = x[i] + 0.5 * h * gr[i] / len;
        closed(g, m, g2, H);
        double l2 = sqrt(g2[0] * g2[0] + g2[1] * g2[1] + g2[2] * g2[2]);
        for (int i = 0; i < 3; ++i) x[i] += h * g2[i] / l2;
    }
    return -1;
}

static void test_critical(const toylc_gsum *g)
{
    toylc_cp cp[64];
    int n = toylc_gsum_find_cps(g, cp, 64);
    int32_t c[4];
    int ph = toylc_poincare_hopf(cp, n, c);
    printf("  critical points found: %d (n, b, r, c) = (%d, %d, %d, %d), n - b + r - c = %d\n", n, c[0], c[1], c[2], c[3], ph);
    double res = 0.0;
    int degenerate = 0;
    for (int k = 0; k < n; ++k) {
        double gr[3], H[9], f = closed(g, cp[k].x, gr, H), w[3], V[9];
        res = fmax(res, sqrt(gr[0] * gr[0] + gr[1] * gr[1] + gr[2] * gr[2]) / f);
        toylc_eig3(H, w, V);
        degenerate += (cp[k].flags & TOYLC_CP_DEGENERATE) != 0;
        printf("  %+d  (%+.15f, %+.15f, %+.15f)  f = %.15f  eig %+.6f %+.6f %+.6f\n", cp[k].signature, cp[k].x[0],
               cp[k].x[1], cp[k].x[2], cp[k].J0, w[0], w[1], w[2]);
    }
    check_le("gradient at every point found (closed form), over f", res, 1e-13);
    check_true("no degenerate point, n - b + r - c = 1", degenerate == 0 && ph == 1);
    /* a further 4000 quasi-random seeds in the box of the centres find nothing new */
    double lo[3] = {0, 0, 0}, hi[3] = {2.25, 1.9375, 1.8125};
    for (int a = 0; a < g->n; ++a)
        for (int i = 0; i < 3; ++i) {
            lo[i] = fmin(lo[i], g->A[a][i]);
            hi[i] = fmax(hi[i], g->A[a][i]);
        }
    int fresh = 0, converged = 0;
    for (int s = 0; s < 4000; ++s) {
        double u[3] = {fmod(0.5 + 0.8191725133961645 * s, 1.0), fmod(0.5 + 0.6710436067037893 * s, 1.0),
                       fmod(0.5 + 0.5497004779019703 * s, 1.0)};
        double x[3];
        for (int i = 0; i < 3; ++i) x[i] = lo[i] + (hi[i] - lo[i]) * u[i];
        toylc_cp q;
        if (toylc_gsum_newton(g, x, &q) != TOYLC_OK) continue;
        ++converged;
        int seen = 0;
        for (int k = 0; k < n; ++k)
            if (fabs(q.x[0] - cp[k].x[0]) + fabs(q.x[1] - cp[k].x[1]) + fabs(q.x[2] - cp[k].x[2]) < 1e-7) seen = 1;
        fresh += !seen;
    }
    printf("  %d of 4000 further seeds converged, %d to a point not in the list\n", converged, fresh);
    check_true("further seeds find nothing new (evidence, not a certificate)", fresh == 0 && converged > 2000);
    /* no symmetry: no two points of one kind have the same value */
    double near = HUGE_VAL;
    for (int k = 0; k < n; ++k)
        for (int l = k + 1; l < n; ++l)
            if (cp[k].signature == cp[l].signature) near = fmin(near, fabs(cp[k].J0 / cp[l].J0 - 1.0));
    printf("  closest values among points of one kind differ by %.3e\n", near);
    check_true("no two points of one kind share a value (no symmetry)", near > 1e-3);
    /* the molecular graph: the maxima that the two sides of each bond point ascend to */
    int paths = 0;
    for (int k = 0; k < n; ++k) {
        if (cp[k].signature != -1) continue;
        double gr[3], H[9], w[3], V[9];
        closed(g, cp[k].x, gr, H);
        toylc_eig3(H, w, V);
        int end[2];
        for (int sg = 0; sg < 2; ++sg) {
            double x[3];
            for (int i = 0; i < 3; ++i) x[i] = cp[k].x[i] + (sg ? -0.01 : 0.01) * V[3 * i + 2];
            end[sg] = ascend(g, x, cp, n);
        }
        printf("  bond point %d joins maxima %d and %d\n", k, end[0], end[1]);
        paths += end[0] >= 0 && end[1] >= 0 && end[0] != end[1];
    }
    check_true("every bond point joins two different maxima", paths == c[1]);
    /* around each ring point, in the plane of its two positive eigenvalues, three basins */
    int lines = 0, three = 0;
    for (int k = 0; k < n; ++k) {
        if (cp[k].signature != 1) continue;
        ++lines;
        double gr[3], H[9], w[3], V[9];
        closed(g, cp[k].x, gr, H);
        toylc_eig3(H, w, V);
        int seen[64] = {0}, distinct = 0, share[64] = {0};
        for (int m = 0; m < 720; ++m) {
            double th = 2.0 * 3.14159265358979323846 * (m + 0.5) / 720.0, x[3];
            for (int i = 0; i < 3; ++i) x[i] = cp[k].x[i] + 0.05 * (cos(th) * V[3 * i + 1] + sin(th) * V[3 * i + 2]);
            int a = ascend(g, x, cp, n);
            if (a >= 0) ++share[a];
            if (a >= 0 && !seen[a]) {
                seen[a] = 1;
                ++distinct;
            }
        }
        /* its line leaves along the eigenvector of the negative eigenvalue; in the plane across it the two positive
         * eigenvalues: when their ratio is large, one basin's sector is too thin for the circle to sample */
        printf("  ring point %d (eigenvalue ratio %.1f in the plane across, line direction %+.6f %+.6f %+.6f):\n", k,
               w[2] / w[1], V[0], V[3], V[6]);
        printf("    the circle around its line reaches %d maxima, in shares", distinct);
        for (int a = 0; a < n; ++a)
            if (share[a]) printf(" %d:%d/720", a, share[a]);
        printf("\n");
        three += distinct == 3;
    }
    check_true("a ring point whose circle reaches exactly three maxima: three basins meet along its line", lines > 0 && three > 0);
}

static void test_newton_guards(const toylc_gsum *g)
{
    toylc_cp cp;
    const double nan0[3] = {NAN, 0.0, 0.0}, nan1[3] = {0.0, NAN, 0.0}, nan2[3] = {0.0, 0.0, NAN};
    const double inf0[3] = {HUGE_VAL, 0.0, 0.0};
    check_true("toylc_gsum_newton rejects NaN and infinite seeds",
               toylc_gsum_newton(g, nan0, &cp) == TOYLC_EINVAL && toylc_gsum_newton(g, nan1, &cp) == TOYLC_EINVAL &&
                   toylc_gsum_newton(g, nan2, &cp) == TOYLC_EINVAL && toylc_gsum_newton(g, inf0, &cp) == TOYLC_EINVAL);
    toylc_gsum small;
    memset(&small, 0, sizeof small);
    small.n = 1;
    small.w[0] = 1e-11;
    small.alpha[0] = 1.0;
    const double seed[3] = {0.05, -0.03, 0.02};
    int st_below = toylc_gsum_newton(&small, seed, &cp);
    check_true("1e-12 < f < TOYLC_CP_FLOOR converges and sets TOYLC_CP_BELOW_FLOOR",
               st_below == TOYLC_OK && (cp.flags & TOYLC_CP_BELOW_FLOOR) != 0 && cp.signature == -3);
    small.w[0] = 1e-13;
    check_true("f <= 1e-12 is rejected by toylc_gsum_newton", toylc_gsum_newton(&small, seed, &cp) == TOYLC_EINVAL);
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    toylc_gsum g;
    check_true("preset", toylc_gsum_preset("tetra", &g) == TOYLC_OK && toylc_gsum_preset("none", &g) != TOYLC_OK);
    toylc_gsum_preset("tetra", &g);
    int dyadic = 1;
    for (int a = 0; a < g.n; ++a) {
        double v[5] = {g.w[a], g.alpha[a], g.A[a][0], g.A[a][1], g.A[a][2]};
        for (int i = 0; i < 5; ++i) dyadic &= ldexp(v[i], 10) == floor(ldexp(v[i], 10));
        printf("  centre %d: w = %.17g, alpha = %.17g, A = (%.17g, %.17g, %.17g)\n", a, g.w[a], g.alpha[a], g.A[a][0],
               g.A[a][1], g.A[a][2]);
    }
    check_true("every parameter is a dyadic rational (2^10 times it is an integer)", dyadic);
    test_eval(&g);
    test_critical(&g);
    test_newton_guards(&g);
    return check_report("test_gsum");
}
