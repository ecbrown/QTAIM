/*
 * test_cartoon.c -- the cartoon of a density, and the critical-point search it seeds
 *
 * The cartoon is checked against densities that it should and should not reproduce: an analytic density with angular
 * content up to l = 2 (exact derivatives), and its own derivatives against finite differences of its values. The
 * seeded search is checked against the exact search on every wavefunction file of tests/data: the same points (type,
 * rank, signature, position, density; the count of degenerate zeros that the sampling reaches may differ, and only
 * its being zero or not is compared), and the number of density calls of each recorded in the output. Two files
 * (the three-Gaussian models of toy_nna_*.wfn) have a pair of non-nuclear points that the cartoon at lmax 0 does not
 * contain, persistence 4e-10 and 2e-8: the danger zone has to find them. Two others (He2 at 34 bohr and He3, default
 * floor) have a Poincare-Hopf sum of 2 and 3 because their bond points lie below the floor: the seeded search has to
 * give up and return the exact search's result, bit for bit.
 *
 * Each case is its own CTest test, stack1_cartoon_<case>, with the case named on the command line.
 *
 * SPDX-License-Identifier: MIT
 */

#include "QTAIM.h"
#include "qtaim_test_threads.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXCP 128

#define CHECK(cond, ...)                      \
    do {                                      \
        if (!(cond)) {                        \
            fprintf(stderr, "FAIL: ");        \
            fprintf(stderr, __VA_ARGS__);     \
            fprintf(stderr, "\n");            \
            return 1;                         \
        }                                     \
    } while (0)

static qtaim_wfn *load(const char *name)
{
    char path[1024];
    int32_t fmt = 0, rep = 0, st = 0;
    double oerr = 1.0;
    snprintf(path, sizeof(path), "%s/tests/data/%s", QTAIM_SOURCE_DIR, name);
    return qtaim_wfn_load_file(path, &fmt, &oerr, &rep, &st);
}

/* ---------------------------------------------------------------------------------------------------------------- *
 * An analytic density with angular content l <= 2: exp(-alpha r^2) times a quadratic form in x, y, z                *
 * ---------------------------------------------------------------------------------------------------------------- */

typedef struct quad_model {
    double alpha;
    double c[10]; /* 1, x, y, z, xx, xy, xz, yy, yz, zz */
} quad_model;

static const quad_model QUAD = {0.9, {2.0, 0.3, -0.2, 0.5, 0.4, 0.25, -0.3, 0.2, 0.35, 0.6}};

static int32_t quad_eval(void *user, const double x[3], int32_t order, double *scratch, double *rho, double g[3],
                         double H[9])
{
    const quad_model *m = (const quad_model *)user;
    (void)scratch;
    const double a = m->alpha, X = x[0], Y = x[1], Z = x[2];
    const double E = exp(-a * (X * X + Y * Y + Z * Z)), *c = m->c;
    const double Q = c[0] + c[1] * X + c[2] * Y + c[3] * Z + c[4] * X * X + c[5] * X * Y + c[6] * X * Z + c[7] * Y * Y +
                     c[8] * Y * Z + c[9] * Z * Z;
    *rho = E * Q;
    if (order < 2) return QTAIM_OK;
    const double dQ[3] = {c[1] + 2 * c[4] * X + c[5] * Y + c[6] * Z, c[2] + c[5] * X + 2 * c[7] * Y + c[8] * Z,
                          c[3] + c[6] * X + c[8] * Y + 2 * c[9] * Z};
    const double ddQ[9] = {2 * c[4], c[5], c[6], c[5], 2 * c[7], c[8], c[6], c[8], 2 * c[9]};
    const double dE[3] = {-2 * a * X * E, -2 * a * Y * E, -2 * a * Z * E};
    for (int i = 0; i < 3; ++i) g[i] = E * dQ[i] + Q * dE[i];
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            const double ddE = (4 * a * a * x[i] * x[j] - (i == j ? 2 * a : 0.0)) * E;
            H[3 * i + j] = E * ddQ[3 * i + j] + dE[i] * dQ[j] + dQ[i] * dE[j] + Q * ddE;
        }
    }
    return QTAIM_OK;
}

/* a fixed set of points: radii from 0.05 to 4 bohr in every direction, from a linear congruential sequence */
static void points(int n, double *xyz)
{
    unsigned long s = 12345UL;
    for (int i = 0; i < n; ++i) {
        double u[3];
        for (int k = 0; k < 3; ++k) {
            s = (s * 1103515245UL + 12345UL) & 0x7fffffffUL;
            u[k] = (double)s / 2147483648.0;
        }
        const double r = 0.05 + 4.0 * u[0], z = 2.0 * u[1] - 1.0, ph = 6.283185307179586 * u[2], sn = sqrt(1.0 - z * z);
        xyz[3 * i] = r * sn * cos(ph);
        xyz[3 * i + 1] = r * sn * sin(ph);
        xyz[3 * i + 2] = r * z;
    }
}

/* lmax 2 reproduces the density, to the accuracy of the radial splines; lmax 0 and 1 cannot: the harmonics of degree 1
 * and 2 are in the density, and the build projects on the ones it has */
static int test_analytic(void)
{
    const double ctr[3] = {0.0, 0.0, 0.0};
    qtaim_density_source src;
    memset(&src, 0, sizeof(src));
    src.eval = quad_eval;
    src.user = (void *)&QUAD;
    src.n_centers = 1;
    src.center_xyz = ctr;
    qtaim_ctx *ctx = qtaim_ctx_create(QTAIM_EXEC_SERIAL, 1);
    enum { N = 1000 };
    static double xyz[3 * N];
    points(N, xyz);
    static const double tol_rho[5] = {-1.0, -1.0, 1e-4, 1e-4, 1e-4};
    static const double tol_grad[5] = {-1.0, -1.0, 5e-4, 5e-4, 5e-4};
    static const double tol_hess[5] = {-1.0, -1.0, 1e-2, 1e-2, 1e-2};
    for (int lmax = 0; lmax <= 4; ++lmax) {
        qtaim_cartoon_options o = {lmax, 0, 0.0, 0.0, 0.0};
        int32_t st = -99;
        qtaim_cartoon *c = qtaim_cartoon_build_source(ctx, &src, &o, &st);
        CHECK(c && st == QTAIM_OK, "analytic: build at lmax %d: status %d", lmax, (int)st);
        double e0 = 0.0, e1 = 0.0, e2 = 0.0;
        for (int i = 0; i < N; ++i) {
            double rho, g[3], H[9], rc, gc[3], Hc[9];
            quad_eval((void *)&QUAD, &xyz[3 * i], 2, NULL, &rho, g, H);
            CHECK(qtaim_cartoon_eval(c, 1, &xyz[3 * i], 2, &rc, gc, Hc) == QTAIM_OK, "analytic: evaluation");
            e0 = fmax(e0, fabs(rho - rc));
            for (int k = 0; k < 3; ++k) e1 = fmax(e1, fabs(g[k] - gc[k]));
            for (int k = 0; k < 9; ++k) e2 = fmax(e2, fabs(H[k] - Hc[k]));
        }
        printf("analytic lmax %d: sup |rho err| %.2e, |grad err| %.2e, |hess err| %.2e\n", lmax, e0, e1, e2);
        if (lmax >= 2) {
            CHECK(e0 <= tol_rho[lmax] && e1 <= tol_grad[lmax] && e2 <= tol_hess[lmax],
                  "analytic: lmax %d errors %.2e %.2e %.2e above %.0e %.0e %.0e", lmax, e0, e1, e2, tol_rho[lmax],
                  tol_grad[lmax], tol_hess[lmax]);
        } else {
            CHECK(e0 > 0.05, "analytic: lmax %d cannot reproduce the l = 1 and 2 content (error %.2e)", lmax, e0);
        }
        qtaim_cartoon_destroy(c);
    }
    qtaim_ctx_destroy(ctx);
    return 0;
}

/* the derivatives of the cartoon against central differences of its own values and gradients (water), and its
 * values and gradients against the density of the wavefunction: the error falls with lmax, as the density's angular
 * structure is taken up, and the bounds are those the points of the sequence show with some margin */
static int test_derivatives(qtaim_ctx *ctx)
{
    qtaim_wfn *w = load("h2o_rhf_631gs.wfn");
    CHECK(w, "derivatives: no wavefunction");
    enum { N = 150 };
    static double xyz[3 * N];
    points(N, xyz);
    for (int i = 0; i < N; ++i) { /* the sequence is centred on the origin; the oxygen is at z = 0.2217 */
        xyz[3 * i + 2] += 0.2217;
    }
    static const double bound_rho[4] = {0.3, 0.25, 0.1, 0.07};
    static const double bound_grad[4] = {25.0, 4.0, 5.0, 3.0};
    double rho_exact[N], grad_exact[3 * N];
    CHECK(qtaim_eval_density_batch(ctx, w, N, xyz, 1, 0, rho_exact, grad_exact, NULL, NULL, NULL, NULL) == QTAIM_OK, "derivatives: density");
    double previous = 1e300;
    for (int lmax = 0; lmax <= 3; ++lmax) {
        qtaim_cartoon_options o = {lmax, 0, 0.0, 0.0, 0.0};
        qtaim_cartoon *c = qtaim_cartoon_build_wfn(ctx, w, &o, NULL);
        CHECK(c, "derivatives: build at lmax %d", lmax);
        double er = 0.0, egrad = 0.0;
        for (int i = 0; i < N; ++i) {
            double rc, gc[3];
            CHECK(qtaim_cartoon_eval(c, 1, &xyz[3 * i], 1, &rc, gc, NULL) == QTAIM_OK, "derivatives: evaluation");
            er = fmax(er, fabs(rc - rho_exact[i]));
            for (int k = 0; k < 3; ++k) egrad = fmax(egrad, fabs(gc[k] - grad_exact[3 * i + k]));
        }
        printf("water lmax %d: sup |rho - rho~| %.3e, sup |grad rho - grad rho~| %.3e\n", lmax, er, egrad);
        CHECK(er <= bound_rho[lmax] && egrad <= bound_grad[lmax], "derivatives: lmax %d error %.3e %.3e above %.2f %.1f", lmax, er, egrad,
              bound_rho[lmax], bound_grad[lmax]);
        CHECK(er < previous, "derivatives: the error of the value does not fall from lmax %d", lmax);
        previous = er;
        double eg = 0.0, eh = 0.0;
        const double h = 1e-5;
        for (int i = 0; i < N; ++i) {
            double rho, g[3], H[9];
            CHECK(qtaim_cartoon_eval(c, 1, &xyz[3 * i], 2, &rho, g, H) == QTAIM_OK, "derivatives: evaluation");
            for (int k = 0; k < 3; ++k) {
                double xp[3] = {xyz[3 * i], xyz[3 * i + 1], xyz[3 * i + 2]}, xm[3] = {xp[0], xp[1], xp[2]};
                xp[k] += h;
                xm[k] -= h;
                double rp, rm, gp[3], gm[3];
                qtaim_cartoon_eval(c, 1, xp, 1, &rp, gp, NULL);
                qtaim_cartoon_eval(c, 1, xm, 1, &rm, gm, NULL);
                eg = fmax(eg, fabs((rp - rm) / (2 * h) - g[k]) / fmax(1e-3, fabs(g[k])));
                for (int j = 0; j < 3; ++j) eh = fmax(eh, fabs((gp[j] - gm[j]) / (2 * h) - H[3 * j + k]) / fmax(1e-3, fabs(H[3 * j + k])));
            }
        }
        printf("derivatives lmax %d: relative difference from central differences: gradient %.1e, Hessian %.1e\n", lmax, eg, eh);
        CHECK(eg < 1e-5 && eh < 1e-4, "derivatives: lmax %d gradient %.1e Hessian %.1e", lmax, eg, eh);
        qtaim_cartoon_destroy(c);
    }
    qtaim_wfn_destroy(w);
    return 0;
}

/* ---------------------------------------------------------------------------------------------------------------- *
 * The seeded search against the exact search                                                                        *
 * ---------------------------------------------------------------------------------------------------------------- */

static int same_point(const qtaim_cp *a, const qtaim_cp *b)
{
    const double dx = a->xyz[0] - b->xyz[0], dy = a->xyz[1] - b->xyz[1], dz = a->xyz[2] - b->xyz[2];
    return a->type == b->type && a->rank == b->rank && a->signature == b->signature &&
           sqrt(dx * dx + dy * dy + dz * dz) < 2e-5 && fabs(a->rho - b->rho) <= 1e-6 * fmax(a->rho, 1e-300) + 1e-300;
}

/* every point of one list once in the other, and the lists as long as each other */
static int same_inventory(const qtaim_cp *a, int32_t na, const qtaim_cp *b, int32_t nb)
{
    if (na != nb) return 0;
    for (int32_t i = 0; i < na; ++i) {
        int hits = 0;
        for (int32_t j = 0; j < nb; ++j) hits += same_point(&a[i], &b[j]);
        if (hits != 1) return 0;
    }
    return 1;
}

static void print_counts(const char *name, const qtaim_cartoon_report *e, const qtaim_cartoon_report *s)
{
    printf("%-26s density calls: exact search %lld; seeded %lld (build %lld, validation %lld, refinement %lld, zone %lld, fallback %lld)"
           " = %.2fx; candidates %d refined %d, found by the zone %d, pairs %d guaranteed %d matched %d, seeds refused %lld, face points refused %lld\n",
           name, (long long)e->n_eval_total, (long long)s->n_eval_total, (long long)s->n_eval_build,
           (long long)s->n_eval_validation, (long long)s->n_eval_refine, (long long)s->n_eval_zone,
           (long long)s->n_eval_fallback, (double)e->n_eval_total / (double)s->n_eval_total, s->n_candidates,
           s->n_candidates_refined, s->n_zone_found, s->n_pairs, s->n_pairs_guaranteed, s->n_pairs_matched,
           (long long)s->n_seeds_refused, (long long)s->n_face_points_refused);
}

/* The seeded search of one file at degree lmax. expect_reason: the fallback it must take (or
 * QTAIM_CARTOON_FALLBACK_NONE); min_zone: the least number of points that the zone search, not a candidate, must find;
 * saving: whether it must use fewer density calls than the exact search (not asked of the degrees whose cartoons are
 * dearer to build and sample, which save little where the density's tail is what the search spends its calls on) */
static int search_case(qtaim_ctx *ctx, const char *file, double rho_floor, int32_t lmax, int32_t expect_reason, int32_t min_zone,
                       int saving)
{
    qtaim_wfn *w = load(file);
    CHECK(w, "%s: no wavefunction", file);
    static qtaim_cp ex[MAXCP], ex2[MAXCP], sd[MAXCP];
    qtaim_cp_search_report rex, rex2, rsd;
    qtaim_cartoon_report cex, csd;
    const qtaim_cp_search_options so = {rho_floor, 0.0, 0, 0};
    const int32_t rc_ex = qtaim_search_critical_points(ctx, w, &so, MAXCP, ex, &rex);
    /* without cartoon options the same search, and the count of its density calls */
    const int32_t rc_ex2 = qtaim_search_critical_points_cartoon(ctx, w, &so, NULL, MAXCP, ex2, &rex2, &cex);
    CHECK(rc_ex2 == rc_ex && memcmp(&rex, &rex2, sizeof(rex)) == 0 && memcmp(ex, ex2, sizeof(qtaim_cp) * (size_t)rex.n_written) == 0,
          "%s: no cartoon options must be the exact search (rc %d, %d)", file, (int)rc_ex, (int)rc_ex2);
    CHECK(cex.used == 0 && cex.fallback == 0 && cex.n_eval_total > 0 && cex.n_eval_total == cex.n_eval_fallback,
          "%s: report of the exact search alone", file);
    const qtaim_cartoon_options co = {lmax, 0, 0.0, 0.0, 0.0};
    const int32_t rc_sd = qtaim_search_critical_points_cartoon(ctx, w, &so, &co, MAXCP, sd, &rsd, &csd);
    printf("lmax %d: ", (int)lmax);
    print_counts(file, &cex, &csd);
    CHECK(rc_sd == rc_ex, "%s: status %d against %d of the exact search", file, (int)rc_sd, (int)rc_ex);
    CHECK(csd.fallback_reason == expect_reason && csd.fallback == (expect_reason != QTAIM_CARTOON_FALLBACK_NONE) &&
              csd.used == (expect_reason == QTAIM_CARTOON_FALLBACK_NONE),
          "%s: fallback %d reason %d, expected reason %d", file, (int)csd.fallback, (int)csd.fallback_reason, (int)expect_reason);
    CHECK(csd.n_eval_total == csd.n_eval_build + csd.n_eval_validation + csd.n_eval_refine + csd.n_eval_zone + csd.n_eval_fallback,
          "%s: the counts of the phases do not add up", file);
    if (expect_reason != QTAIM_CARTOON_FALLBACK_NONE) {
        /* the exact search ran: its result, bit for bit, and its count */
        CHECK(memcmp(&rex, &rsd, sizeof(rex)) == 0 && memcmp(ex, sd, sizeof(qtaim_cp) * (size_t)rex.n_written) == 0,
              "%s: the fallback is not the exact search", file);
        CHECK(csd.n_eval_fallback == cex.n_eval_total, "%s: fallback count %lld against %lld", file,
              (long long)csd.n_eval_fallback, (long long)cex.n_eval_total);
    } else {
        CHECK(rsd.n_found == rex.n_found && rsd.n_written == rex.n_written && rsd.euler == rex.euler &&
                  memcmp(rsd.counts_nbrc, rex.counts_nbrc, sizeof(rex.counts_nbrc)) == 0 &&
                  (rsd.n_degenerate > 0) == (rex.n_degenerate > 0) && rsd.n_local_test_failed == rex.n_local_test_failed &&
                  rsd.status_flags == rex.status_flags,
              "%s: report differs: found %d/%d flags %d/%d degenerate %d/%d", file, (int)rsd.n_found, (int)rex.n_found,
              (int)rsd.status_flags, (int)rex.status_flags, (int)rsd.n_degenerate, (int)rex.n_degenerate);
        CHECK(same_inventory(ex, rex.n_written, sd, rsd.n_written), "%s: the seeded search lists other points", file);
        for (int32_t i = 0; i < rsd.n_written; ++i) {
            for (int32_t j = 0; j < rex.n_written; ++j) {
                if (same_point(&sd[i], &ex[j])) {
                    CHECK(sd[i].local_test_passed == ex[j].local_test_passed, "%s: local test differs at point %d", file, (int)i);
                }
            }
        }
        CHECK(csd.n_zone_found >= min_zone, "%s: the zone search found %d points, at least %d expected", file,
              (int)csd.n_zone_found, (int)min_zone);
        CHECK(csd.n_pairs_matched == csd.n_pairs_guaranteed, "%s: %d of %d guaranteed pairs matched", file,
              (int)csd.n_pairs_matched, (int)csd.n_pairs_guaranteed);
        CHECK(!saving || csd.n_eval_total < cex.n_eval_total, "%s: %lld density calls, not fewer than the %lld of the exact search", file,
              (long long)csd.n_eval_total, (long long)cex.n_eval_total);
    }
    CHECK(csd.lmax == lmax && csd.n_candidates >= 1 && csd.error_rho > 0.0 && csd.zone_length > 0.0, "%s: report of the cartoon", file);
    qtaim_wfn_destroy(w);
    return 0;
}

/* LiH with a floor that cuts the density tail between its points (as test_cps.c): the Poincare-Hopf sum of the
 * exact search is 2, so the seeded one gives up, and says why */
static int test_fallback_floor(qtaim_ctx *ctx)
{
    return search_case(ctx, "lih_rhf_631gs.wfn", 2e-7, 0, QTAIM_CARTOON_FALLBACK_SUM, 0, 0);
}

/* the same result, bit for bit, for every backend and thread count (1 against the processor count and one fewer) */
static int test_determinism(void)
{
    qtaim_wfn *w = load("h2o_rhf_631gs.wfn");
    CHECK(w, "determinism: no wavefunction");
    static const int32_t backend[3] = {QTAIM_EXEC_SERIAL, QTAIM_EXEC_OSTHREAD, QTAIM_EXEC_OPENMP};
    static const int32_t threads[3] = {1, QTAIM_TEST_THREAD_COUNT, QTAIM_TEST_THREAD_COUNT_ALT};
    static qtaim_cp cps[3][MAXCP];
    qtaim_cp_search_report rep[3];
    qtaim_cartoon_report crep[3];
    const qtaim_cartoon_options co = {1, 0, 0.0, 0.0, 0.0};
    for (int k = 0; k < 3; ++k) {
        qtaim_ctx *ctx = qtaim_ctx_create(backend[k], threads[k]);
        memset(cps[k], 0, sizeof(cps[k]));
        memset(&rep[k], 0, sizeof(rep[k]));
        memset(&crep[k], 0, sizeof(crep[k]));
        const int32_t rc = qtaim_search_critical_points_cartoon(ctx, w, NULL, &co, MAXCP, cps[k], &rep[k], &crep[k]);
        qtaim_ctx_destroy(ctx);
        CHECK(rc == QTAIM_OK && crep[k].used == 1, "determinism: backend %d: rc %d", (int)backend[k], (int)rc);
    }
    for (int k = 1; k < 3; ++k) {
        CHECK(memcmp(&rep[0], &rep[k], sizeof(rep[0])) == 0 && memcmp(cps[0], cps[k], sizeof(cps[0])) == 0,
              "determinism: points or report differ with %d threads", (int)threads[k]);
        CHECK(memcmp(&crep[0], &crep[k], sizeof(crep[0])) == 0, "determinism: the report of the cartoon differs with %d threads",
              (int)threads[k]);
    }
    /* the cartoon itself */
    qtaim_cartoon *c[3];
    static double v[3][4 * 40];
    double x[3 * 40];
    points(40, x);
    for (int k = 0; k < 3; ++k) {
        qtaim_ctx *ctx = qtaim_ctx_create(backend[k], threads[k]);
        c[k] = qtaim_cartoon_build_wfn(ctx, w, &co, NULL);
        qtaim_ctx_destroy(ctx);
        CHECK(c[k], "determinism: build");
        double g[3 * 40], H[9 * 40];
        qtaim_cartoon_eval(c[k], 40, x, 2, v[k], g, H);
        qtaim_cartoon_destroy(c[k]);
    }
    CHECK(memcmp(v[0], v[1], 40 * sizeof(double)) == 0 && memcmp(v[0], v[2], 40 * sizeof(double)) == 0,
          "determinism: the cartoon depends on the thread count");
    qtaim_wfn_destroy(w);
    return 0;
}

static int test_args(qtaim_ctx *ctx)
{
    qtaim_wfn *w = load("h2o_rhf_631gs.wfn");
    CHECK(w, "args: no wavefunction");
    qtaim_cp cps[MAXCP];
    qtaim_cp_search_report rep;
    qtaim_cartoon_report crep;
    qtaim_cartoon_options co = {0, 0, 0.0, 0.0, 0.0};
    int32_t st = 0;
    co.lmax = 9;
    CHECK(qtaim_search_critical_points_cartoon(ctx, w, NULL, &co, MAXCP, cps, &rep, &crep) == QTAIM_ERR_ARG, "args: lmax 9");
    CHECK(qtaim_cartoon_build_wfn(ctx, w, &co, &st) == NULL && st == QTAIM_ERR_ARG, "args: build, lmax 9");
    co.lmax = 0;
    co.radial_ratio = 0.5;
    CHECK(qtaim_cartoon_build_wfn(ctx, w, &co, &st) == NULL && st == QTAIM_ERR_ARG, "args: ratio 0.5");
    co.radial_ratio = 5.0;
    CHECK(qtaim_cartoon_build_wfn(ctx, w, &co, &st) == NULL && st == QTAIM_ERR_ARG, "args: ratio 5");
    co.radial_ratio = 0.0;
    CHECK(qtaim_cartoon_build_wfn(ctx, NULL, &co, &st) == NULL && st == QTAIM_ERR_ARG, "args: no wavefunction");
    CHECK(qtaim_search_critical_points_cartoon(ctx, NULL, NULL, &co, MAXCP, cps, &rep, &crep) == QTAIM_ERR_ARG, "args: search, no wavefunction");
    CHECK(qtaim_search_critical_points_cartoon(ctx, w, NULL, &co, MAXCP, cps, NULL, &crep) == QTAIM_ERR_ARG, "args: no report");
    CHECK(qtaim_search_critical_points_cartoon(ctx, w, NULL, &co, MAXCP, NULL, &rep, &crep) == QTAIM_ERR_ARG, "args: no output");
    CHECK(qtaim_search_critical_points_cartoon(ctx, w, NULL, &co, -1, cps, &rep, &crep) == QTAIM_ERR_ARG, "args: negative size");
    qtaim_density_source src;
    memset(&src, 0, sizeof(src));
    CHECK(qtaim_search_critical_points_cartoon_source(ctx, &src, NULL, &co, MAXCP, cps, &rep, &crep) == QTAIM_ERR_ARG, "args: empty source");
    CHECK(qtaim_cartoon_build_source(ctx, &src, &co, &st) == NULL && st == QTAIM_ERR_ARG, "args: build, empty source");
    CHECK(qtaim_cartoon_eval(NULL, 1, cps[0].xyz, 0, &rep.rho_floor, NULL, NULL) == QTAIM_ERR_ARG, "args: evaluation, no cartoon");
    qtaim_cartoon *c = qtaim_cartoon_build_wfn(ctx, w, NULL, &st);
    CHECK(c && st == QTAIM_OK, "args: default options");
    double x[3] = {0.0, 0.0, 1.0}, rho, g[3], H[9];
    CHECK(qtaim_cartoon_eval(c, 1, x, 3, &rho, g, H) == QTAIM_ERR_ARG, "args: order 3");
    CHECK(qtaim_cartoon_eval(c, 1, x, 1, &rho, NULL, NULL) == QTAIM_ERR_ARG, "args: no gradient array");
    CHECK(qtaim_cartoon_eval(c, 1, x, 2, &rho, g, NULL) == QTAIM_ERR_ARG, "args: no Hessian array");
    x[1] = NAN;
    CHECK(qtaim_cartoon_eval(c, 1, x, 0, &rho, NULL, NULL) == QTAIM_ERR_ARG, "args: point that is not a number");
    CHECK(qtaim_cartoon_eval(c, 0, NULL, 0, NULL, NULL, NULL) == QTAIM_OK, "args: no points");
    CHECK(qtaim_cartoon_as_source(c, NULL) == QTAIM_ERR_ARG, "args: no source");
    qtaim_cartoon_destroy(c);
    qtaim_cartoon_destroy(NULL);
    qtaim_wfn_destroy(w);
    return 0;
}

/* ---------------------------------------------------------------------------------------------------------------- *
 * The search of a density source: eight Gaussians at the corners of a cube (27 critical points), with the callback    *
 * counted. The count is made with a serial context, so that no two calls overlap, and must equal the one the report  *
 * gives, in the seeded search, in the fallback and in the exact search alone.                                        *
 * ---------------------------------------------------------------------------------------------------------------- */

typedef struct cube_model {
    double xyz[24];
    double alpha;
    long   calls;
    int    fail;
} cube_model;

static int32_t cube_eval(void *user, const double x[3], int32_t order, double *scratch, double *rho, double grad[3],
                         double hess[9])
{
    cube_model *m = (cube_model *)user;
    (void)scratch;
    ++m->calls;
    if (m->fail) return QTAIM_ERR_RANGE;
    *rho = 0.0;
    if (order >= 2) {
        memset(grad, 0, 3 * sizeof(double));
        memset(hess, 0, 9 * sizeof(double));
    }
    const double k = 2.0 * m->alpha;
    for (int a = 0; a < 8; ++a) {
        double d[3], r2 = 0.0;
        for (int i = 0; i < 3; ++i) {
            d[i] = x[i] - m->xyz[3 * a + i];
            r2 += d[i] * d[i];
        }
        const double v = pow(k / 3.14159265358979323846, 1.5) * exp(-k * r2);
        *rho += v;
        if (order < 2) continue;
        for (int i = 0; i < 3; ++i) {
            grad[i] += -2.0 * k * d[i] * v;
            for (int j = 0; j < 3; ++j) hess[3 * i + j] += (4.0 * k * k * d[i] * d[j] - (i == j ? 2.0 * k : 0.0)) * v;
        }
    }
    return QTAIM_OK;
}

static void cube_setup(cube_model *m, qtaim_density_source *src)
{
    memset(m, 0, sizeof(*m));
    for (int i = 0; i < 8; ++i) {
        m->xyz[3 * i] = (i & 4) ? 1.3 : -1.3;
        m->xyz[3 * i + 1] = (i & 2) ? 1.3 : -1.3;
        m->xyz[3 * i + 2] = (i & 1) ? 1.3 : -1.3;
    }
    m->alpha = 0.6;
    memset(src, 0, sizeof(*src));
    src->eval = cube_eval;
    src->user = m;
    src->n_centers = 8;
    src->center_xyz = m->xyz;
}

static int test_counts(void)
{
    qtaim_ctx *ctx = qtaim_ctx_create(QTAIM_EXEC_SERIAL, 1);
    cube_model m;
    qtaim_density_source src;
    cube_setup(&m, &src);
    static qtaim_cp ex[MAXCP], sd[MAXCP];
    qtaim_cp_search_report rex, rsd;
    qtaim_cartoon_report cex, csd;
    /* the exact search alone */
    m.calls = 0;
    int32_t rc = qtaim_search_critical_points_cartoon_source(ctx, &src, NULL, NULL, MAXCP, ex, &rex, &cex);
    CHECK(rc == QTAIM_OK && rex.n_written == 27 && rex.euler == 1, "counts: exact search: rc %d, %d points", (int)rc, (int)rex.n_written);
    CHECK(cex.n_eval_total == m.calls, "counts: exact search counted %lld, callback called %ld", (long long)cex.n_eval_total, m.calls);
    /* the seeded search */
    const qtaim_cartoon_options co = {0, 0, 0.0, 0.0, 0.0};
    m.calls = 0;
    rc = qtaim_search_critical_points_cartoon_source(ctx, &src, NULL, &co, MAXCP, sd, &rsd, &csd);
    print_counts("cube of Gaussians", &cex, &csd);
    CHECK(rc == QTAIM_OK && csd.n_eval_total == m.calls, "counts: seeded search counted %lld, callback called %ld", (long long)csd.n_eval_total, m.calls);
    CHECK(csd.fallback == 0 && csd.used == 1 && same_inventory(ex, rex.n_written, sd, rsd.n_written), "counts: seeded search: fallback %d, other points", (int)csd.fallback);
    CHECK(csd.n_eval_total < cex.n_eval_total, "counts: the seeded search used %lld calls, the exact one %lld", (long long)csd.n_eval_total, (long long)cex.n_eval_total);
    /* a floor above the saddles and the ring points: the sum is not 1, the exact search is run after the seeded one, and
     * the calls of both are in the count */
    const qtaim_cp_search_options high = {0.3, 0.0, 0, 0};
    m.calls = 0;
    rc = qtaim_search_critical_points_cartoon_source(ctx, &src, &high, &co, MAXCP, sd, &rsd, &csd);
    CHECK(rc == QTAIM_ERR_CONVERGE && csd.fallback == 1 && csd.fallback_reason == QTAIM_CARTOON_FALLBACK_SUM,
          "counts: high floor: rc %d fallback %d reason %d", (int)rc, (int)csd.fallback, (int)csd.fallback_reason);
    CHECK(csd.n_eval_total == m.calls && csd.n_eval_fallback > 0 && csd.n_eval_zone > 0,
          "counts: high floor: counted %lld, callback called %ld", (long long)csd.n_eval_total, m.calls);
    /* a callback that fails: the status, and the flag of a failed source, as the exact search gives them */
    m.fail = 1;
    rc = qtaim_search_critical_points_cartoon_source(ctx, &src, NULL, &co, MAXCP, sd, &rsd, &csd);
    CHECK(rc == QTAIM_ERR_RANGE && rsd.status_flags == QTAIM_CPS_SOURCE_FAILED && rsd.source_status == QTAIM_ERR_RANGE &&
              rsd.n_written == 0,
          "counts: failing callback: rc %d flags %d status %d", (int)rc, (int)rsd.status_flags, (int)rsd.source_status);
    qtaim_ctx_destroy(ctx);
    return 0;
}

/* the same cube on the threaded context: the 27 points */
static int test_source(qtaim_ctx *ctx)
{
    cube_model m;
    qtaim_density_source src;
    cube_setup(&m, &src);
    static qtaim_cp ex[MAXCP], sd[MAXCP];
    qtaim_cp_search_report rex, rsd;
    qtaim_cartoon_report csd;
    CHECK(qtaim_search_critical_points_source(ctx, &src, NULL, MAXCP, ex, &rex) == QTAIM_OK, "source: exact search");
    for (int lmax = 0; lmax <= 3; ++lmax) {
        const qtaim_cartoon_options co = {lmax, 0, 0.0, 0.0, 0.0};
        const int32_t rc = qtaim_search_critical_points_cartoon_source(ctx, &src, NULL, &co, MAXCP, sd, &rsd, &csd);
        printf("cube of Gaussians, lmax %d: %lld density calls, fallback %d, pairs %d guaranteed %d\n", lmax,
               (long long)csd.n_eval_total, (int)csd.fallback, (int)csd.n_pairs, (int)csd.n_pairs_guaranteed);
        CHECK(rc == QTAIM_OK && rsd.n_written == 27 && same_inventory(ex, rex.n_written, sd, rsd.n_written),
              "source: lmax %d: rc %d, %d points", lmax, (int)rc, (int)rsd.n_written);
        CHECK(csd.lmax == lmax, "source: lmax %d reported as %d", lmax, (int)csd.lmax);
    }
    /* the cartoon of the cube as a density source of its own: the same evaluation, and a search that finds the 27 points of
     * the cube (the cartoon of eight equal Gaussians at lmax 0 has them all) */
    {
        const qtaim_cartoon_options co1 = {0, 0, 0.0, 0.0, 0.0};
        int32_t st = -99;
        qtaim_cartoon *cart = qtaim_cartoon_build_source(ctx, &src, &co1, &st);
        CHECK(cart && st == QTAIM_OK, "source: cartoon of the cube: status %d", (int)st);
        qtaim_density_source csrc;
        CHECK(qtaim_cartoon_as_source(cart, &csrc) == QTAIM_OK && csrc.n_centers == 8 && csrc.eval != NULL, "source: as a source");
        const double probe[3] = {0.4, -0.9, 1.1};
        double rho_a, g_a[3], H_a[9], rho_b, g_b[3], H_b[9];
        CHECK(csrc.eval(csrc.user, probe, 2, NULL, &rho_a, g_a, H_a) == QTAIM_OK &&
                  qtaim_cartoon_eval(cart, 1, probe, 2, &rho_b, g_b, H_b) == QTAIM_OK && rho_a == rho_b &&
                  memcmp(g_a, g_b, sizeof(g_a)) == 0 && memcmp(H_a, H_b, sizeof(H_a)) == 0,
              "source: the source and qtaim_cartoon_eval give different values");
        qtaim_cp cps[MAXCP];
        qtaim_cp_search_report rep;
        const int32_t rc = qtaim_search_critical_points_source(ctx, &csrc, NULL, MAXCP, cps, &rep);
        CHECK(rc == QTAIM_OK && rep.n_written == 27 && rep.euler == 1, "source: the cartoon's own critical points: rc %d, %d points", (int)rc,
              (int)rep.n_written);
        qtaim_cartoon_destroy(cart);
    }
    /* a list that max_cps cuts off is the exact search's list cut off, with the status of a truncation */
    const qtaim_cartoon_options co0 = {0, 0, 0.0, 0.0, 0.0};
    qtaim_cp few[5];
    qtaim_cp_search_report rfew;
    const int32_t rc = qtaim_search_critical_points_cartoon_source(ctx, &src, NULL, &co0, 5, few, &rfew, &csd);
    CHECK(rc == QTAIM_ERR_RANGE && (rfew.status_flags & QTAIM_CPS_TRUNCATED) && rfew.n_written == 5 && rfew.n_found == 27 &&
              rfew.euler == 1,
          "source: truncation: rc %d written %d found %d", (int)rc, (int)rfew.n_written, (int)rfew.n_found);
    return 0;
}

int main(int argc, char **argv)
{
    (void)setvbuf(stdout, NULL, _IOLBF, BUFSIZ);
    const char *only = argc > 1 ? argv[1] : NULL;
    qtaim_ctx *ctx = qtaim_ctx_create(QTAIM_EXEC_OSTHREAD, QTAIM_TEST_THREAD_COUNT);
    CHECK(ctx, "context");
    int rc = 0, ran = 0;
#define CASE(label, call)                                              \
    do {                                                               \
        if (rc == 0 && (only == NULL || strcmp(only, (label)) == 0)) { \
            ++ran;                                                     \
            rc = (call);                                               \
        }                                                              \
    } while (0)
    const int32_t none = QTAIM_CARTOON_FALLBACK_NONE, sum = QTAIM_CARTOON_FALLBACK_SUM;
    CASE("analytic", test_analytic());
    CASE("derivatives", test_derivatives(ctx));
    CASE("ethane", search_case(ctx, "ethane_pyscf.wfn", 0.0, 0, none, 0, 1));
    CASE("h2co", search_case(ctx, "h2co_pbe0_def2tzvp.wfn", 0.0, 0, none, 0, 1));
    CASE("h2o", search_case(ctx, "h2o_rhf_631gs.wfn", 0.0, 0, none, 0, 1));
    CASE("he2_8bohr", search_case(ctx, "he2_8bohr_631g.wfn", 0.0, 0, none, 0, 1));
    CASE("he2_34bohr", search_case(ctx, "he2_34bohr_631g.wfn", 0.0, 0, sum, 0, 0));
    CASE("he2_34bohr_floor", search_case(ctx, "he2_34bohr_631g.wfn", 1e-100, 0, none, 0, 1));
    CASE("he3_far", search_case(ctx, "he3_far_631g.wfn", 0.0, 0, sum, 0, 0));
    CASE("he3_far_floor", search_case(ctx, "he3_far_631g.wfn", 1e-100, 0, none, 0, 1));
    CASE("li2", search_case(ctx, "li2_rhf_def2tzvp.wfn", 0.0, 0, none, 0, 1));
    CASE("lif", search_case(ctx, "lif_rhf_631gd.wfn", 0.0, 0, none, 0, 1));
    CASE("lih_631gs", search_case(ctx, "lih_rhf_631gs.wfn", 0.0, 0, none, 0, 1));
    CASE("lih_def2tzvp", search_case(ctx, "lih_rhf_def2tzvp.wfn", 0.0, 0, none, 0, 1));
    CASE("tetrahedrane", search_case(ctx, "tetrahedrane_rhf_def2tzvp.wfx", 0.0, 0, none, 0, 1));
    CASE("zone_toy_0.0003", search_case(ctx, "toy_nna_0.0003.wfn", 0.0, 0, none, 2, 1));
    CASE("zone_toy_0.002", search_case(ctx, "toy_nna_0.002.wfn", 0.0, 0, none, 2, 1));
    /* degrees above 0: the cartoon is negative where the density is small, and the magnitude screen must not take
     * that for a density below the floor (it did, and LiH lost its far points, the Poincare-Hopf sum staying 1) */
    CASE("lih_631gs_lmax2", search_case(ctx, "lih_rhf_631gs.wfn", 0.0, 2, none, 0, 0));
    CASE("lih_def2tzvp_lmax2", search_case(ctx, "lih_rhf_def2tzvp.wfn", 0.0, 2, none, 0, 0));
    CASE("h2o_lmax3", search_case(ctx, "h2o_rhf_631gs.wfn", 0.0, 3, none, 0, 0));
    CASE("tetrahedrane_lmax1", search_case(ctx, "tetrahedrane_rhf_def2tzvp.wfx", 0.0, 1, none, 0, 0));
    CASE("fallback_floor", test_fallback_floor(ctx));
    CASE("determinism", test_determinism());
    CASE("args", test_args(ctx));
    CASE("counts", test_counts());
    CASE("source", test_source(ctx));
#undef CASE
    qtaim_ctx_destroy(ctx);
    CHECK(ran > 0, "no case named %s", only);
    if (rc == 0) printf("PASS: cartoon and the cartoon-seeded critical-point search (%s)\n", only ? only : "every case");
    return rc;
}
