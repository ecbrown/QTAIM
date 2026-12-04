/*
 * test_density_basins.c -- basins of the maxima listed by the critical-point search
 *
 * Li2 RHF/def2-TZVP has a density maximum midway between its nuclei, so it has three basins; the populations are the
 * values that test_qtaim_c.c holds qtaim_integrate_attractor_basin to with the three positions typed in. H2O has
 * nuclear maxima only, and its basins are those of qtaim_integrate_atom_adaptive. These are agreements between entry
 * points of one integrator and the closure of the populations, not independent reference values.
 *
 * SPDX-License-Identifier: MIT
 */

#include "QTAIM.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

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

static int test_li2(qtaim_ctx *serial, qtaim_ctx *threaded)
{
    qtaim_wfn *w = load("li2_rhf_def2tzvp.wfn");
    CHECK(w, "cannot load Li2");
    qtaim_atom_result b[3], b1[3];
    qtaim_basin_report r[3];
    qtaim_density_basins_report s, s1;

    /* too small a list is refused whole */
    memset(b, 0, sizeof(b));
    int32_t rc = qtaim_integrate_density_basins(threaded, w, NULL, 48, 48, 5e-5, 400000, 2, b, NULL, &s);
    CHECK(rc == QTAIM_ERR_RANGE && (s.status_flags & QTAIM_DBAS_NO_ROOM) && s.n_attractors == 3 && s.n_basins == 0 &&
              b[0].N == 0.0,
          "Li2 with room for two basins: rc=%d flags=%d n=%d", rc, s.status_flags, s.n_attractors);

    rc = qtaim_integrate_density_basins(threaded, w, NULL, 48, 48, 5e-5, 400000, 3, b, r, &s);
    CHECK(rc == QTAIM_OK, "Li2 density basins rc=%d flags=%d", rc, s.status_flags);
    printf("Li2: n=%d (%d nuclear) N=%.6f %.6f %.6f residual=%.1e max|L|=%.1e euler=%d flags=%d\n", s.n_basins,
           s.n_nuclear, b[0].N, b[1].N, b[2].N, s.closure_residual, s.max_abs_L, s.search.euler, s.status_flags);
    CHECK(s.n_basins == 3 && s.n_nuclear == 2 && s.n_non_nuclear == 1 && s.status_flags == 0 && s.search.euler == 1,
          "Li2 basin counts");
    CHECK(b[0].nuclear_charge == 3.0 && b[1].nuclear_charge == 3.0 && b[2].nuclear_charge == 0.0 &&
              b[0].center[2] < -2.5 && b[1].center[2] > 2.5 && fabs(b[2].center[2]) < 1e-6 && b[2].atom_index == 2,
          "Li2 basin order");
    CHECK(fabs(b[0].q - 0.527) < 2e-3 && fabs(b[1].q - 0.527) < 2e-3 && fabs(b[2].N - 1.053) < 3e-3,
          "Li2 populations");
    CHECK(fabs(s.closure_residual) < 1e-4 && s.max_abs_L < 1e-4 && s.closure_residual == s.sum_N - s.n_electrons &&
              s.sum_N == b[0].N + b[1].N + b[2].N,
          "Li2 closure");

    rc = qtaim_integrate_density_basins(serial, w, NULL, 48, 48, 5e-5, 400000, 3, b1, NULL, &s1);
    CHECK(rc == QTAIM_OK && memcmp(b, b1, sizeof(b)) == 0 && s1.sum_N == s.sum_N, "Li2 serial and threaded differ");

    double flat[42], cen[9], rep[27], sum[14];
    rc = qtaim_integrate_density_basins_flat(threaded, w, 48, 48, 5e-5, 400000, 3, flat, cen, rep, sum);
    CHECK(rc == QTAIM_OK && sum[4] == 3.0 && sum[8] == s.sum_N && flat[0] == b[0].N && flat[28] == b[2].N &&
              cen[8] == b[2].center[2] && rep[5] == (double)r[0].n_rays,
          "Li2 flat density basins");

    /* the flat attractor call, given the maxima of the search in the same order, repeats the basin bit for bit */
    double att[9], one[14], one_rep[9];
    qtaim_cp cps[16];
    qtaim_cp_search_report sr;
    CHECK(qtaim_search_critical_points(threaded, w, NULL, 16, cps, &sr) == QTAIM_OK, "Li2 search");
    int n = 0;
    for (int pass = 0; pass < 2; ++pass) {
        for (int j = 0; j < sr.n_written; ++j) {
            if (cps[j].type != QTAIM_CP_ATTRACTOR || (fabs(cps[j].xyz[2]) > 1.0) != (pass == 0)) continue;
            CHECK(n < 3, "Li2 has more than three maxima");
            memcpy(&att[3 * n++], cps[j].xyz, sizeof(cps[j].xyz));
        }
    }
    CHECK(n == 3, "Li2 maxima");
    if (att[2] > att[5]) {
        for (int q = 0; q < 3; ++q) {
            double t = att[q];
            att[q] = att[3 + q];
            att[3 + q] = t;
        }
    }
    CHECK(qtaim_integrate_attractor_basin_flat(threaded, w, 3, att, 2, 48, 48, 5e-5, 400000, one, one_rep) == QTAIM_OK &&
              one[0] == b[2].N && one[8] == b[2].L && one_rep[5] == (double)r[2].n_rays,
          "Li2 flat attractor basin N=%.15f %.15f", one[0], b[2].N);

    /* the older entry point still returns one result per nucleus, and says that the partition is not topological */
    qtaim_atom_result old[3];
    memset(old, 0, sizeof(old));
    CHECK(qtaim_integrate_basins(threaded, w, 24, 48, 40, 0, old, NULL, NULL) == QTAIM_ERR_CONVERGE && old[2].N == 0.0,
          "Li2 qtaim_integrate_basins");
    printf("Li2 nuclear partition: N=%.6f %.6f\n", old[0].N, old[1].N);
    CHECK(fabs(old[0].N + old[1].N - 6.0) < 2e-4 && fabs(old[0].N - 3.0) < 2e-4, "Li2 nuclear partition");
    qtaim_wfn_destroy(w);
    return 0;
}

static int test_h2o(qtaim_ctx *threaded)
{
    qtaim_wfn *w = load("h2o_rhf_631gs.wfn");
    CHECK(w, "cannot load H2O");
    qtaim_atom_result b[3], a;
    qtaim_basin_report r[3], ra;
    qtaim_density_basins_report s;
    int32_t rc = qtaim_integrate_density_basins(threaded, w, NULL, 24, 48, 5e-5, 400000, 3, b, r, &s);
    CHECK(rc == QTAIM_OK && s.n_basins == 3 && s.n_nuclear == 3 && s.n_non_nuclear == 0,
          "H2O density basins rc=%d flags=%d n=%d", rc, s.status_flags, s.n_attractors);
    CHECK(fabs(s.closure_residual) < 2e-4, "H2O closure %.2e", s.closure_residual);
    for (int k = 0; k < 3; ++k) {
        CHECK(qtaim_integrate_atom_adaptive(threaded, w, k, 24, 48, 5e-5, 3e-3, 400000, 0, &a, &ra) == QTAIM_OK,
              "H2O atom %d", k);
        printf("H2O atom %d: N=%.7f adaptive %.7f\n", k, b[k].N, a.N);
        CHECK(b[k].nuclear_charge == a.nuclear_charge && fabs(b[k].N - a.N) < 1e-4 && fabs(b[k].L - a.L) < 1e-4,
              "H2O atom %d differs", k);
    }
    qtaim_wfn_destroy(w);
    return 0;
}

int main(void)
{
    qtaim_ctx *serial = qtaim_ctx_create(QTAIM_EXEC_SERIAL, 1);
    qtaim_ctx *threaded = qtaim_ctx_create(QTAIM_EXEC_OSTHREAD, 6);
    CHECK(serial && threaded, "context");
    int rc = test_li2(serial, threaded);
    if (rc == 0) rc = test_h2o(threaded);
    qtaim_ctx_destroy(serial);
    qtaim_ctx_destroy(threaded);
    if (rc == 0) printf("PASS: density basins of the searched maxima\n");
    return rc;
}
