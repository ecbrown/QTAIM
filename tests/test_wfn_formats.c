/*
 * test_wfn_formats.c -- Wavefunction formats: the Keith primitive types 1 to 84 (s to i) and the
 * reverse-lexicographic order of the h and i shells; Wide-WFN and QTAIM-WFX-3.0 round trips of the H2+ model;
 * automatic repair of a third-party lexicographic d-shell order; and raw primitives in memory against the GTO
 * density.
 * SPDX-License-Identifier: MIT
 */
#include "QTAIM.h"
#include "qtaim_test_threads.h"

#include <math.h>
#include <stdio.h>

int main(void)
{
    /* 1. Keith 1..84 (s..i) bijection & high-shell reverse-lexicographic switch */
    for (int32_t t = 1; t <= 84; ++t) {
        int32_t lxyz[3] = {-1, -1, -1};
        if (qtaim_keith_type_to_lxyz(t, lxyz) != QTAIM_OK) return 1;
        if (qtaim_lxyz_to_keith_type(lxyz[0], lxyz[1], lxyz[2]) != t) {
            fprintf(stderr, "FAIL: Keith type roundtrip failed at t=%d\n", (int)t);
            return 1;
        }
    }
    int32_t h_first[3], h_last[3], i_first[3], i_last[3];
    qtaim_keith_type_to_lxyz(36, h_first);
    qtaim_keith_type_to_lxyz(56, h_last);
    qtaim_keith_type_to_lxyz(57, i_first);
    qtaim_keith_type_to_lxyz(84, i_last);
    if (h_first[2] != 5 || h_last[0] != 5 || i_first[2] != 6 || i_last[0] != 6) {
        fprintf(stderr, "FAIL: Keith reverse-lexicographic h/i boundary check failed\n");
        return 1;
    }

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

    /* Test Wide-WFN & QTAIM-WFX-3.0 roundtrip + automatic MO overlap verification */
    char wwfn_path[1024], wfx3_path[1024];
    snprintf(wwfn_path, sizeof(wwfn_path), "%s/test_h2p.wwfn", QTAIM_BINARY_DIR);
    snprintf(wfx3_path, sizeof(wfx3_path), "%s/test_h2p_v3.wfx", QTAIM_BINARY_DIR);
    if (qtaim_wfn_write_wide_wfn(wfn_h, wwfn_path) != QTAIM_OK ||
        qtaim_wfn_write_wfx3(wfn_h, wfx3_path) != QTAIM_OK) {
        return 1;
    }
    int32_t fmt_w = 0, fmt_x = 0, rep_w = 0, st_w = 0, st_x = 0;
    double oerr_w = 1.0, oerr_x = 1.0;
    qtaim_wfn *w_wide = qtaim_wfn_load_file(wwfn_path, &fmt_w, &oerr_w, &rep_w, &st_w);
    qtaim_wfn *w_wfx3 = qtaim_wfn_load_file(wfx3_path, &fmt_x, &oerr_x, NULL,   &st_x);
    if (!w_wide || !w_wfx3 || fmt_w != QTAIM_FMT_WIDE_WFN || fmt_x != QTAIM_FMT_QTAIM_WFX_3 ||
        oerr_w > 1e-13 || oerr_x > 1e-13) {
        fprintf(stderr, "FAIL: Wide-WFN / QTAIM-WFX-3.0 roundtrip failed (fmt=%d,%d oerr=%.2e,%.2e)\n",
                (int)fmt_w, (int)fmt_x, oerr_w, oerr_x);
        return 1;
    }
    const double probe[3] = {0.1, -0.2, 0.7};
    double r_orig = 0.0, r_wide = 0.0, r_wfx3 = 0.0;
    qtaim_eval_density_batch(ctx, wfn_h,  1, probe, 0, 0, &r_orig, NULL, NULL, NULL, NULL, NULL);
    qtaim_eval_density_batch(ctx, w_wide, 1, probe, 0, 0, &r_wide, NULL, NULL, NULL, NULL, NULL);
    qtaim_eval_density_batch(ctx, w_wfx3, 1, probe, 0, 0, &r_wfx3, NULL, NULL, NULL, NULL, NULL);
    if (fabs(r_orig - r_wide) > 1e-13 || fabs(r_orig - r_wfx3) > 1e-13) return 1;
    qtaim_wfn_destroy(w_wide);
    qtaim_wfn_destroy(w_wfx3);

    /* Test automatic third-party lexicographic d-shell permutation detection & repair!
     * Suppose an external program wrote MO coeffs in lexicographic d-order (xx, xy, xz, yy, yz, zz)
     * across two bonded centers (so off-center <xx_A | xy_B> != <yy_A | xy_B> breaks C S C^T == I
     * whenever the shell is mislabelled as Keith axis-first 5..10 = xx, yy, zz, xy, xz, yz)! */
    {
        char mis_path[1024];
        snprintf(mis_path, sizeof(mis_path), "%s/test_misordered_d.wfx", QTAIM_BINARY_DIR);
        double al_d = 0.8;
        /* Construct an exact normalized MO over 12 lexicographic d-primitives on 2 centers at (0,0,0) and (0.7, 0.5, 1.1) */
        const double dxyz[6] = {0.0, 0.0, 0.0,  0.7, 0.5, 1.1};
        const double dZ[2]   = {6.0, 6.0};
        const int32_t dsh_a[2] = {0, 1}, dsh_l[2] = {2, 2}, dsh_n[2] = {1, 1};
        const double dexps[2] = {al_d, al_d}, dcfs[2] = {1.0, 1.0};
        /* Note: qtaim_wfn_create_gto(..., cart=1) builds AOs in EXACT lexicographic order (xx, xy, xz, yy, yz, zz)! */
        double raw_c[12] = {0.35, -0.22, 0.18, 0.41, -0.15, 0.27,  0.29, 0.31, -0.19, -0.24, 0.33, 0.14};
        qtaim_wfn *w_lex = qtaim_wfn_create_gto(2, dZ, dxyz, 2, dsh_a, dsh_l, dsh_n, dexps, dcfs, 1, 1, 1, occ1, raw_c);
        double S12d[144];
        qtaim_md_int1e(w_lex, S12d, NULL, NULL);
        double norm_sq = 0.0;
        for (int i = 0; i < 12; ++i)
            for (int j = 0; j < 12; ++j)
                norm_sq += raw_c[i] * S12d[12 * i + j] * raw_c[j];
        for (int i = 0; i < 12; ++i) raw_c[i] /= sqrt(norm_sq);

        /* Convert normalized Cart AO coeffs to unnormalized raw primitive coeffs in LEXICOGRAPHIC order,
         * but mislabel <Primitive Types> as 5 6 7 8 9 10! */
        double n_diag = pow(2.0 * al_d / 3.14159265358979323846, 0.75) * (4.0 * al_d / sqrt(3.0));
        double n_off  = pow(2.0 * al_d / 3.14159265358979323846, 0.75) * (4.0 * al_d);
        const double lex_norms[6] = {n_diag, n_off, n_off, n_diag, n_off, n_diag};
        FILE *fm = fopen(mis_path, "wb");
        fprintf(fm,
            "<Title>\n Third-party lexicographic d-shell test\n</Title>\n"
            "<Number of Nuclei>\n 2\n</Number of Nuclei>\n"
            "<Number of Primitives>\n 12\n</Number of Primitives>\n"
            "<Number of Occupied Molecular Orbitals>\n 1\n</Number of Occupied Molecular Orbitals>\n"
            "<Nuclear Charges>\n 6.0 6.0\n</Nuclear Charges>\n"
            "<Nuclear Cartesian Coordinates>\n 0.0 0.0 0.0\n 0.7 0.5 1.1\n</Nuclear Cartesian Coordinates>\n"
            "<Primitive Centers>\n 1 1 1 1 1 1  2 2 2 2 2 2\n</Primitive Centers>\n"
            "<Primitive Types>\n 5 6 7 8 9 10  5 6 7 8 9 10\n</Primitive Types>\n"
            "<Primitive Exponents>\n %.12f %.12f %.12f %.12f %.12f %.12f %.12f %.12f %.12f %.12f %.12f %.12f\n</Primitive Exponents>\n"
            "<Molecular Orbital Occupation Numbers>\n 1.0\n</Molecular Orbital Occupation Numbers>\n"
            "<Molecular Orbital Primitive Coefficients>\n<MO Number>\n 1\n</MO Number>\n",
            al_d, al_d, al_d, al_d, al_d, al_d, al_d, al_d, al_d, al_d, al_d, al_d);
        for (int i = 0; i < 12; ++i) fprintf(fm, " %.16e", raw_c[i] * lex_norms[i % 6]);
        fprintf(fm, "\n</Molecular Orbital Primitive Coefficients>\n");
        fclose(fm);
        qtaim_wfn_destroy(w_lex);

        int32_t fmt_m = 0, repaired_m = 0, st_m = 0;
        double oerr_m = 1.0;
        qtaim_wfn *w_m = qtaim_wfn_load_file(mis_path, &fmt_m, &oerr_m, &repaired_m, &st_m);
        if (!w_m || st_m != QTAIM_OK || repaired_m != 1 || oerr_m > 1e-12) {
            fprintf(stderr, "FAIL: Third-party d-shell permutation auto-repair expected repaired=1 oerr<1e-12, got %d %.3e\n",
                    (int)repaired_m, oerr_m);
            return 1;
        }
        qtaim_wfn_destroy(w_m);
    }

    {
        /* In-memory qtaim_wfn_create_raw_prims == WFX-3.0 exact parity */
        const int32_t p_ctr0[2] = {0, 1};
        const int32_t p_typ[2]  = {1, 1};
        const double  n_1s = pow(2.0 * al / 3.14159265358979323846, 0.75);
        const double  raw_mo[2] = {c_mo * n_1s, c_mo * n_1s};
        double oerr_mem = 1.0;
        int32_t rep_mem = 0, st_mem = 0;
        qtaim_wfn *w_mem = qtaim_wfn_create_raw_prims(
            2, Z_h2p, xyz_h2p, 2, p_ctr0, p_typ, NULL, exps_h, 1, occ1, raw_mo, NULL, 1,
            &oerr_mem, &rep_mem, &st_mem);
        if (!w_mem || st_mem != QTAIM_OK || oerr_mem > 1e-14) {
            fprintf(stderr, "FAIL: qtaim_wfn_create_raw_prims failed oerr=%.3e\n", oerr_mem);
            return 1;
        }
        double r_mem = 0.0;
        qtaim_eval_density_batch(ctx, w_mem, 1, probe, 0, 0, &r_mem, NULL, NULL, NULL, NULL, NULL);
        if (fabs(r_mem - r_orig) > 1e-15) {
            fprintf(stderr, "FAIL: in-memory raw prims != GTO density diff=%.3e\n", fabs(r_mem - r_orig));
            return 1;
        }
        qtaim_wfn_destroy(w_mem);
    }

    qtaim_wfn_destroy(wfn_h);
    qtaim_ctx_destroy(ctx);
    printf("PASS: Keith types, Wide-WFN and WFX-3.0 round trips, d-shell repair, raw primitives\n");
    return 0;
}
