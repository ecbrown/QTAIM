/*
 * test_zero_ode_h2co_critic2.c -- H2CO (PBE0/def2-TZVP, PySCF): atomic populations from
 * qtaim_integrate_basins_zero_ode against critic2's bisection integration on a 120 x 180 angular grid, to 3e-4 e.
 * SPDX-License-Identifier: MIT
 */
#include "QTAIM.h"
#include "qtaim_test_threads.h"

#include <math.h>
#include <stdio.h>

int main(void)
{
    qtaim_ctx *ctx = qtaim_ctx_create(QTAIM_EXEC_OSTHREAD, QTAIM_TEST_THREAD_COUNT);

    /* 9e. H2CO PBE0/def2-TZVP (PySCF wfn): per-atom populations against an independent
     * code, critic2 bisection integration on a 120 x 180 angular grid. */
    {
        static const double n_c2[4] = {4.97501, 9.10960, 0.95774, 0.95774};
        char path[1024];
        int32_t fmt = 0, rep = 0, st = 0;
        double oerr = 1.0;
        snprintf(path, sizeof(path), "%s/tests/data/h2co_pbe0_def2tzvp.wfn", QTAIM_SOURCE_DIR);
        qtaim_wfn *w = qtaim_wfn_load_file(path, &fmt, &oerr, &rep, &st);
        qtaim_atom_result ar[4];
        if (!w || qtaim_integrate_basins_zero_ode(ctx, w, 24, 48, 40, 0, ar, NULL) != QTAIM_OK) {
            fprintf(stderr, "FAIL: H2CO basin integration (%s)\n", path);
            return 1;
        }
        for (int a = 0; a < 4; ++a) {
            if (fabs(ar[a].N - n_c2[a]) > 3e-4) {
                fprintf(stderr, "FAIL: H2CO atom %d N=%.6f critic2=%.5f\n", a, ar[a].N, n_c2[a]);
                return 1;
            }
        }
        qtaim_wfn_destroy(w);
    }

    qtaim_ctx_destroy(ctx);
    printf("PASS: H2CO populations against critic2\n");
    return 0;
}
