/*
 * test_basin_guide.c - the guide of the ray integrator (qtaim_ctx_set_basin_guide, 1.12.0).
 *
 * The ray integrator bisects every interatomic surface with ascents on the exact density. A guide (here the multipole approximate density of
 * the wavefunction's density) proposes the interval first; the exact density checks its two ends and the exact
 * bisection resumes inside it. The test integrates one atom of each molecule without and with the guide in a serial
 * context and checks that the results are the same bit for bit, and prints the counts of calls of the exact density and
 * the wall time of both. It links the static library (the counters are internal) and has no amalgamated twin.
 *
 * SPDX-License-Identifier: MIT
 */
#include "qtaim.h"
#include "qtaim_internal.h"

#include <math.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

static int g_failures = 0;
#define CHECK(cond, ...)                \
    do {                                \
        if (!(cond)) {                  \
            printf("FAIL: " __VA_ARGS__); \
            printf("\n");               \
            ++g_failures;               \
        }                               \
    } while (0)

static double now_s(void)
{
#ifdef TIME_UTC
    struct timespec t;
    timespec_get(&t, TIME_UTC);
    return (double)t.tv_sec + 1e-9 * (double)t.tv_nsec;
#else
    return (double)clock() / (double)CLOCKS_PER_SEC;
#endif
}

static qtaim_wfn *load(const char *name)
{
    char path[1024];
    int32_t fmt = 0, rep = 0, st = 0;
    double oerr = 1.0;
    snprintf(path, sizeof(path), "%s/tests/data/%s", QTAIM_SOURCE_DIR, name);
    return qtaim_wfn_load_file(path, &fmt, &oerr, &rep, &st);
}

typedef struct run_result {
    double out[14], rep[9];
    int64_t exact_calls, guide_calls, probes, trials, hits;
    double seconds;
    int32_t rc;
} run_result;

static run_result run(qtaim_ctx *ctx, const qtaim_wfn *w, int atom)
{
    run_result r;
    memset(&r, 0, sizeof(r));
    qtaim_basin_stats_reset();
    qtaim_basin_stats_enable(1);
    double t0 = now_s();
    r.rc = qtaim_integrate_atom_adaptive_flat(ctx, w, atom, 8, 16, 2e-3, 3e-3, 5000, 0, r.out, r.rep);
    r.seconds = now_s() - t0;
    qtaim_basin_stats_enable(0);
    r.exact_calls = qtaim_basin_stats_get(QTAIM_STAT_EXACT_LOGRHO) + qtaim_basin_stats_get(QTAIM_STAT_EXACT_DENSITY);
    r.guide_calls = qtaim_basin_stats_get(QTAIM_STAT_GUIDE_CALLS);
    r.probes = qtaim_basin_stats_get(QTAIM_STAT_PROBES);
    r.trials = qtaim_basin_stats_get(QTAIM_STAT_GUIDE_TRIALS);
    r.hits = qtaim_basin_stats_get(QTAIM_STAT_GUIDE_HITS);
    return r;
}

static int case_one(qtaim_ctx *ctx, const char *name, int atom)
{
    qtaim_wfn *w = load(name);
    CHECK(w != NULL, "cannot load %s", name);
    if (!w) return 1;
    int before = g_failures;

    CHECK(qtaim_ctx_set_basin_guide(ctx, NULL) == QTAIM_OK, "clear");
    run_result plain = run(ctx, w, atom);
    CHECK(plain.rc == QTAIM_OK, "%s atom %d without guide: rc %d", name, atom, (int)plain.rc);

    int32_t st = 0;
    qtaim_multipole_approx_density_options opts;
    memset(&opts, 0, sizeof(opts));
    opts.lmax = 6;
    qtaim_multipole_approx_density *mad = qtaim_multipole_approx_density_build_wfn(ctx, w, &opts, &st);
    CHECK(mad != NULL, "%s multipole approximate density status %d", name, (int)st);
    if (!mad) { qtaim_wfn_destroy(w); return 1; }
    qtaim_density_source src;
    memset(&src, 0, sizeof(src));
    CHECK(qtaim_multipole_approx_density_as_source(mad, &src) == QTAIM_OK, "%s multipole approximate density source", name);
    CHECK(qtaim_ctx_set_basin_guide(ctx, &src) == QTAIM_OK, "set guide");
    run_result guided = run(ctx, w, atom);
    CHECK(guided.rc == QTAIM_OK, "%s atom %d with guide: rc %d", name, atom, (int)guided.rc);

    int same = memcmp(plain.out, guided.out, sizeof(plain.out)) == 0 && memcmp(plain.rep, guided.rep, sizeof(plain.rep)) == 0;
    printf("%s atom %d: N=%.9f  same bits: %s\n", name, atom, plain.out[0], same ? "yes" : "NO");
    printf("   exact density calls %lld -> %lld (%.1f%%), ascents %lld -> %lld, guide proposals %lld of which %lld held, guide calls %lld\n",
           (long long)plain.exact_calls, (long long)guided.exact_calls,
           plain.exact_calls ? 100.0 * (double)guided.exact_calls / (double)plain.exact_calls : 0.0,
           (long long)plain.probes, (long long)guided.probes, (long long)guided.trials, (long long)guided.hits,
           (long long)guided.guide_calls);
    printf("   wall time %.2f s -> %.2f s\n", plain.seconds, guided.seconds);
    if (!same) {
        for (int k = 0; k < 14; ++k)
            if (plain.out[k] != guided.out[k]) printf("   out[%d] %.17g vs %.17g\n", k, plain.out[k], guided.out[k]);
    }
    CHECK(same, "%s atom %d: the guide changed the result", name, atom);
    CHECK(plain.trials == 0 && plain.hits == 0 && plain.guide_calls == 0, "%s: the guide was used without being set", name);

    qtaim_ctx_set_basin_guide(ctx, NULL);
    qtaim_multipole_approx_density_destroy(mad);
    qtaim_wfn_destroy(w);
    return g_failures != before;
}

int main(void)
{
    qtaim_ctx *ctx = qtaim_ctx_create(QTAIM_EXEC_SERIAL, 1);
    CHECK(ctx != NULL, "context");
    if (!ctx) return 1;
    qtaim_density_source bad;
    memset(&bad, 0, sizeof(bad));
    CHECK(qtaim_ctx_set_basin_guide(ctx, &bad) == QTAIM_ERR_ARG, "a guide without eval is refused");
    CHECK(qtaim_ctx_set_basin_guide(NULL, &bad) == QTAIM_ERR_ARG, "no context is refused");
    case_one(ctx, "h2o_rhf_631gs.wfx", 0);
    {
        qtaim_wfn *w = load("h2o_rhf_631gs.wfx");
        CHECK(w != NULL, "load h2o for BK");
        if (w) {
            qtaim_ctx *omp = qtaim_ctx_create(QTAIM_EXEC_OPENMP, 0);
            qtaim_basin_flow_result ref[8], got[8];
            qtaim_density_basins_report rep_ref, rep_got;
            memset(ref, 0, sizeof(ref));
            memset(got, 0, sizeof(got));
            int32_t rc1 = qtaim_integrate_density_basins_flow(omp, w, NULL, NULL, 8, ref, &rep_ref);
            CHECK(rc1 == QTAIM_OK, "BK plain");
            qtaim_multipole_approx_density_options bopts;
            memset(&bopts, 0, sizeof(bopts));
            bopts.lmax = 2;
            int32_t cst = 0;
            qtaim_multipole_approx_density *bmad = qtaim_multipole_approx_density_build_wfn(omp, w, &bopts, &cst);
            CHECK(bmad != NULL, "BK multipole approximate density build");
            if (bmad) {
                qtaim_density_source bsrc;
                memset(&bsrc, 0, sizeof(bsrc));
                qtaim_multipole_approx_density_as_source(bmad, &bsrc);
                CHECK(qtaim_ctx_set_basin_guide(omp, &bsrc) == QTAIM_OK, "BK set guide");
                int32_t rc2 = qtaim_integrate_density_basins_flow(omp, w, NULL, NULL, 8, got, &rep_got);
                CHECK(rc2 == QTAIM_OK && rep_got.n_basins == rep_ref.n_basins, "BK guided");
                for (int32_t i = 0; i < rep_ref.n_basins && i < rep_got.n_basins; ++i) {
                    CHECK(fabs(ref[i].N - got[i].N) < 1e-8, "BK basin %d match %.3e", i, fabs(ref[i].N - got[i].N));
                }
                qtaim_ctx_set_basin_guide(omp, NULL);
                qtaim_multipole_approx_density_destroy(bmad);
            }
            qtaim_ctx_destroy(omp);
            qtaim_wfn_destroy(w);
        }
    }
    qtaim_ctx_destroy(ctx);
    if (g_failures) printf("%d failure(s)\n", g_failures);
    return g_failures ? 1 : 0;
}
