/*
 * test_zero_ode.c -- Zero-ODE interatomic surfaces with the Gauss-Maxwell flux: the H2+ midplane found by
 * collocation (never the mirror disk), the curved HeH+ surface against the ray reference, and
 * qtaim_integrate_basins_zero_ode, the same bit for bit on two thread counts, with the H2+ closure and the HeH+
 * charges.
 * SPDX-License-Identifier: MIT
 */
#include "QTAIM.h"
#include "qtaim_test_threads.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    /* H2+ in a minimal basis: one s Gaussian (exponent 0.65) on each proton, R = 2 bohr, and the bonding orbital */
    const double Z_h2p[2] = {1.0, 1.0};
    const double R = 2.0;
    const double xyz_h2p[6] = {0.0, 0.0, 0.0, 0.0, 0.0, R};
    const int32_t sh_a[2] = {0, 1}, sh_l[2] = {0, 0}, sh_n[2] = {1, 1};
    const double al = 0.65;
    const double exps_h[2] = {al, al}, cfs_h[2] = {1.0, 1.0};
    const double S12 = exp(-0.5 * al * R * R);
    const double c_mo = 1.0 / sqrt(2.0 * (1.0 + S12));
    const double occ1[1] = {1.0}, C_h2p[2] = {c_mo, c_mo};

    qtaim_wfn *wfn_h = qtaim_wfn_create_gto(2, Z_h2p, xyz_h2p, 2, sh_a, sh_l, sh_n, exps_h, cfs_h, 0, 1, 1, occ1, C_h2p);
    qtaim_ctx *ctx = qtaim_ctx_create(QTAIM_EXEC_OSTHREAD, QTAIM_TEST_THREAD_COUNT);

    /* the exact energy of the model, from its one-electron integrals */
    double S_md[4], T_md[4], V_md[4];
    qtaim_md_int1e(wfn_h, S_md, T_md, V_md);
    double E_1e_md = 0.0;
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            E_1e_md += C_h2p[i] * C_h2p[j] * (T_md[2 * i + j] + V_md[2 * i + j]);
        }
    }
    double E_bo_exact = E_1e_md + 1.0 / R;

    /* 9a. Homonuclear H2+: 1.7.1 never takes the mirror disk (its symmetry is not proven); the collocation must
     *     still find the midplane (1.7.0 took the disk in 0 iterations here) */
    qtaim_zero_ode_ias_result ias_h;
    if (qtaim_ias_gauss_maxwell_zero_ode(ctx, wfn_h, 0, 1, 5.2, 8, 2, &ias_h) != QTAIM_OK) {
        fprintf(stderr, "FAIL: H2+ qtaim_ias_gauss_maxwell_zero_ode failed\n");
        return 1;
    }
    if (ias_h.mirror_exact != 0 || ias_h.n_iters < 1 || ias_h.n_iters > 12 || ias_h.rms_zero_flux_cos > 1e-4 ||
        fabs(ias_h.Q_net - 0.5) > 2e-4 || fabs(ias_h.N_elec - 0.5) > 2e-4) {
        fprintf(stderr, "FAIL: H2+ Zero-ODE IAS mirror=%d it=%d cos=%.2e Q=%.6f N=%.6f\n",
                (int)ias_h.mirror_exact, (int)ias_h.n_iters, ias_h.rms_zero_flux_cos, ias_h.Q_net, ias_h.N_elec);
        return 1;
    }

    /* 9b. Heteronuclear polar HeH+ curved Chebyshev-Fourier IAS + spherical cap vs 3D ray reference */
    const double z_hehp[2] = {2.0, 1.0};
    const double xyz_hehp[6] = {0.0, 0.0, 0.0,  0.0, 0.0, 1.4632};
    double e_hehp = 0.0;
    qtaim_wfn *w_hehp = qtaim_wfn_from_geometry(ctx, 2, z_hehp, xyz_hehp, 1, 1, &e_hehp);
    if (!w_hehp) {
        fprintf(stderr, "FAIL: Auto mode HeH+ construction failed\n");
        return 1;
    }
    qtaim_atom_result ar_hehp_ref[2];
    qtaim_integrate_basins(ctx, w_hehp, 24, 32, 40, 0, ar_hehp_ref, NULL, NULL);

    qtaim_zero_ode_ias_result ias_heh;
    if (qtaim_ias_gauss_maxwell_zero_ode(ctx, w_hehp, 1, 0, 4.6, 12, 2, &ias_heh) != QTAIM_OK) {
        fprintf(stderr, "FAIL: HeH+ qtaim_ias_gauss_maxwell_zero_ode failed\n");
        return 1;
    }
    if (ias_heh.mirror_exact != 0 || ias_heh.n_iters < 1 || ias_heh.rms_zero_flux_cos > 5e-3 ||
        fabs(ias_heh.Q_net - ar_hehp_ref[1].q) > 2.5e-3) {
        fprintf(stderr, "FAIL: HeH+ Zero-ODE IAS Q=%.6f vs ref=%.6f (it=%d cos=%.2e)\n",
                ias_heh.Q_net, ar_hehp_ref[1].q, (int)ias_heh.n_iters, ias_heh.rms_zero_flux_cos);
        return 1;
    }

    /* 9c. qtaim_integrate_basins_zero_ode: bit-for-bit parallel determinism & IQA energy closure */
    qtaim_ctx *ctx_alt = qtaim_ctx_create(QTAIM_EXEC_OSTHREAD, QTAIM_TEST_THREAD_COUNT_ALT);
    qtaim_atom_result ar_z_alt[2], ar_z_ost[2];
    double sum_z_alt[4] = {0.0}, sum_z_ost[4] = {0.0};
    if (qtaim_integrate_basins_zero_ode(ctx_alt, wfn_h, 16, 28, 36, 1, ar_z_alt, sum_z_alt) != QTAIM_OK ||
        qtaim_integrate_basins_zero_ode(ctx,     wfn_h, 16, 28, 36, 1, ar_z_ost, sum_z_ost) != QTAIM_OK) {
        fprintf(stderr, "FAIL: qtaim_integrate_basins_zero_ode failed on H2+\n");
        return 1;
    }
    if (memcmp(ar_z_alt, ar_z_ost, sizeof(ar_z_alt)) != 0 ||
        memcmp(sum_z_alt, sum_z_ost, sizeof(sum_z_alt)) != 0) {
        fprintf(stderr, "FAIL: basins_zero_ode differs between %d and %d threads\n", QTAIM_TEST_THREAD_COUNT_ALT,
                QTAIM_TEST_THREAD_COUNT);
        return 1;
    }
    if (fabs(sum_z_ost[0]) > 2e-4 || fabs(ar_z_ost[0].N - 0.5) > 2e-4 || fabs(sum_z_ost[2] - E_bo_exact) > 3e-3) {
        fprintf(stderr, "FAIL: H2+ basins_zero_ode closure dN=%.2e N0=%.6f dE=%.2e\n", sum_z_ost[0], ar_z_ost[0].N,
                sum_z_ost[2] - E_bo_exact);
        return 1;
    }

    qtaim_atom_result ar_hehp_z[2];
    double sum_hehp_z[4] = {0.0};
    qtaim_integrate_basins_zero_ode(ctx, w_hehp, 24, 28, 40, 0, ar_hehp_z, sum_hehp_z);
    if (fabs(sum_hehp_z[0]) > 1e-3 || fabs(ar_hehp_z[1].q - ar_hehp_ref[1].q) > 1e-3 ||
        fabs(ar_hehp_z[0].q - ar_hehp_ref[0].q) > 1e-3) {
        fprintf(stderr, "FAIL: HeH+ basins_zero_ode dN=%.2e q(H)=%.5f vs %.5f\n",
                sum_hehp_z[0], ar_hehp_z[1].q, ar_hehp_ref[1].q);
        return 1;
    }

    qtaim_ctx_destroy(ctx_alt);
    qtaim_wfn_destroy(w_hehp);
    qtaim_wfn_destroy(wfn_h);
    qtaim_ctx_destroy(ctx);
    printf("PASS: zero-ODE surfaces and basins of H2+ and HeH+\n");
    return 0;
}
