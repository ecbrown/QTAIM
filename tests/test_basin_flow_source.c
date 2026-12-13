/*
 * test_basin_flow_source.c - verify qtaim_integrate_density_basins_flow_source against qtaim_integrate_density_basins_flow.
 * SPDX-License-Identifier: MIT
 */
#include "QTAIM.h"
#include "qtaim_internal.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

static int32_t wfn_source_eval(void *user, const double xyz[3], int32_t deriv_order, double *scratch,
                               double *rho, double grad[3], double hess[9])
{
    (void)scratch;
    const qtaim_wfn *wfn = (const qtaim_wfn *)user;
    qtaim_eval_density_point_buf(wfn, xyz, deriv_order, scratch, rho, grad, hess, NULL, NULL, NULL);
    return QTAIM_OK;
}

static int32_t wfn_kinetic_eval(void *user, const double xyz[3], double *scratch, double *G, double *K)
{
    (void)scratch;
    const qtaim_wfn *wfn = (const qtaim_wfn *)user;
    double rho = 0.0;
    qtaim_eval_density_point_buf(wfn, xyz, 2, scratch, &rho, NULL, NULL, NULL, G, K);
    return QTAIM_OK;
}

int main(void)
{
    const char *path = QTAIM_SOURCE_DIR "/tests/data/h2o_rhf_631gs.wfx";
    qtaim_wfn *wfn = qtaim_wfn_load_file(path, NULL, NULL, NULL, NULL);
    if (!wfn) {
        printf("FAIL: could not load %s\n", path);
        return 1;
    }
    qtaim_ctx *ctx = qtaim_ctx_create(QTAIM_EXEC_SERIAL, 1);
    if (!ctx) {
        qtaim_wfn_destroy(wfn);
        return 1;
    }

    qtaim_basin_flow_result ref[8], got[8];
    qtaim_density_basins_report rep_ref, rep_got;
    memset(ref, 0, sizeof(ref));
    memset(got, 0, sizeof(got));

    qtaim_density_source src;
    memset(&src, 0, sizeof(src));
    src.eval = wfn_source_eval;
    src.user = wfn;
    src.n_scratch = (qtaim_int)(10 * wfn->nao);
    src.n_centers = wfn->n_atoms;
    src.center_xyz = wfn->atom_xyz;

    int32_t rc2 = qtaim_integrate_density_basins_flow_source(ctx, &src, NULL, NULL, 8, got, &rep_got);
    if (rc2 != QTAIM_OK) {
        printf("FAIL: source flow returned %d (search flags=%d n_written=%d, dbas flags=%d, n_basins=%d)\n",
               rc2, rep_got.search.status_flags, rep_got.search.n_written, rep_got.status_flags, rep_got.n_basins);
        for (int32_t i = 0; i < rep_got.n_basins && i < 8; ++i) {
            printf("  basin %d status=%d beta=%g N=%g\n", i, got[i].status, got[i].beta_radius, got[i].N);
        }
        qtaim_ctx_destroy(ctx);
        qtaim_wfn_destroy(wfn);
        return 1;
    }

    int32_t rc1 = qtaim_integrate_density_basins_flow(ctx, wfn, NULL, NULL, 8, ref, &rep_ref);
    if (rc1 != QTAIM_OK) {
        printf("FAIL: reference flow returned %d\n", rc1);
        qtaim_ctx_destroy(ctx);
        qtaim_wfn_destroy(wfn);
        return 1;
    }

    int fails = 0;
    if (rep_ref.n_basins != rep_got.n_basins) {
        printf("FAIL: n_basins %d vs %d\n", rep_ref.n_basins, rep_got.n_basins);
        ++fails;
    }
    for (int32_t i = 0; i < rep_ref.n_basins && !fails; ++i) {
        if (fabs(ref[i].N - got[i].N) > 1e-7) {
            printf("FAIL: basin %d N %.15g vs %.15g\n", i, ref[i].N, got[i].N);
            ++fails;
        }
        if (!isnan(got[i].G) || !isnan(got[i].K)) {
            printf("FAIL: basin %d expected NaN G/K, got %.6g / %.6g\n", i, got[i].G, got[i].K);
            ++fails;
        }
    }

    if (!fails) {
        if (qtaim_ctx_set_basin_kinetic(ctx, wfn_kinetic_eval, wfn, (qtaim_int)(10 * wfn->nao)) != QTAIM_OK) {
            printf("FAIL: set_basin_kinetic failed\n");
            ++fails;
        } else {
            qtaim_basin_flow_result got_k[8];
            qtaim_density_basins_report rep_k;
            memset(got_k, 0, sizeof(got_k));
            memset(&rep_k, 0, sizeof(rep_k));
            int32_t rc3 = qtaim_integrate_density_basins_flow_source(ctx, &src, NULL, NULL, 8, got_k, &rep_k);
            if (rc3 != QTAIM_OK || rep_k.n_basins != rep_ref.n_basins) {
                printf("FAIL: kinetic source flow returned %d\n", rc3);
                ++fails;
            }
            for (int32_t i = 0; i < rep_ref.n_basins && !fails; ++i) {
                if (fabs(ref[i].N - got_k[i].N) > 1e-7 ||
                    fabs(ref[i].G - got_k[i].G) > 1e-7 ||
                    fabs(ref[i].K - got_k[i].K) > 1e-7) {
                    printf("FAIL: kinetic basin %d N/G/K mismatch\n", i);
                    ++fails;
                }
            }
            qtaim_ctx_set_basin_kinetic(ctx, NULL, NULL, 0);
        }
    }

    qtaim_ctx_destroy(ctx);
    qtaim_wfn_destroy(wfn);
    if (!fails) printf("ok (%d basins matched)\n", rep_got.n_basins);
    return fails ? 1 : 0;
}
