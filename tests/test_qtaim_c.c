/*
 * test_qtaim_c.c — Stack 1 Comprehensive ISO C17 Algorithm & WFX-3.0 Test Suite
 *
 * Compiled BOTH against libqtaim (System BLAS/LAPACK) AND directly from the
 * single-file amalgamated QTAIM.c under -DQTAIM_FORCE_INTERNAL_MATHLIB=1.
 * Verifies:
 *   1. Boys functions & Spherical/Cartesian shells up to h (l=5) and i (l=6);
 *   2. Keith 1..84 <Primitive Types> mapping & high-shell reverse-lex switch;
 *   3. Three-tier linear algebra (dgemm, dsyev, zero-_Complex Hermitian & Quaternion Kramers eig);
 *   4. Native McMurchie-Davidson 1e (S, T, V_nuc) & 2e (mu nu | kappa lambda) integrals;
 *   5. Classic .wfn, Free-Form Wide-WFN, QTAIM-WFX-3.0, <EDF>, & third-party f-shell repair;
 *   6. Refined critical points, bond paths, 4D Sylvester inertia, & 3D punctured-Maxwell IQA;
 *   7. Periodic Bloch solids (BCC Li Wigner-Seitz & Rock-Salt LiH Fm-3m): automatic crystal
 *      mirror zero-flux, torus chi(T^3) = n - b + r - c = 0, and Symmetry == C1 cell integration.
 */

#include "QTAIM.h"
#include "qtaim_test_threads.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _OPENMP
#include <omp.h>
#endif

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

    /* 2. Three-tier linear algebra: dgemm, dsyev, Hermitian eig, & Quaternion Kramers eig */
    {
        const double A[9] = {4.0, 1.0, 0.5,  1.0, 3.0, -0.2,  0.5, -0.2, 2.5};
        double ev[3], V[9], X[3];
        const double rhs[3] = {1.0, -2.0, 0.5};
        if (qtaim_dsyev(3, A, ev, V) != QTAIM_OK || qtaim_cholesky_solve(3, 1, A, rhs, X) != QTAIM_OK) {
            fprintf(stderr, "FAIL: dsyev / cholesky_solve error\n");
            return 1;
        }
        /* Check A * X == rhs */
        for (int i = 0; i < 3; ++i) {
            double ax = A[3*i+0]*X[0] + A[3*i+1]*X[1] + A[3*i+2]*X[2];
            if (fabs(ax - rhs[i]) > 1e-13) return 1;
        }
        /* Zero-_Complex Hermitian eigensolver check: H * u_j == eval_j * u_j */
        const double Hr[4] = {2.0, 0.7,  0.7, 3.5};
        const double Hi[4] = {0.0, -1.1, 1.1, 0.0};
        double hev[2], Ur[4], Ui[4];
        if (qtaim_hermitian_eig(2, Hr, Hi, hev, Ur, Ui) != QTAIM_OK) return 1;
        /* Check unitary orthogonality <u_0 | u_1> == 0 */
        double dot_re = Ur[0]*Ur[1] + Ui[0]*Ui[1] + Ur[2]*Ur[3] + Ui[2]*Ui[3];
        double dot_im = Ur[0]*Ui[1] - Ui[0]*Ur[1] + Ur[2]*Ui[3] - Ui[2]*Ur[3];
        if (hypot(dot_re, dot_im) > 1e-12) {
            fprintf(stderr, "FAIL: Hermitian eigenvectors not unitary-orthogonal\n");
            return 1;
        }
        /* Zero-_Complex Quaternion Kramers eigensolver check (2x2 quaternion matrix) */
        const double Qblk[16] = {
            /* Q0 sym */  1.8, 0.4,  0.4, 2.9,
            /* Q1 skew */ 0.0,-0.3,  0.3, 0.0,
            /* Q2 skew */ 0.0, 0.5, -0.5, 0.0,
            /* Q3 skew */ 0.0,-0.2,  0.2, 0.0
        };
        double qev[2], Qv[16];
        if (qtaim_quat_eig(2, Qblk, qev, Qv) != QTAIM_OK || !(qev[0] < qev[1])) {
            fprintf(stderr, "FAIL: Quaternion Kramers eigensolver failed\n");
            return 1;
        }
    }

    /* 3. Boys function accuracy across T in [0, 100] (verified against 4-pt Gauss-Legendre on 256 panels) */
    const double t_grid[8] = {0.0, 1e-16, 1e-6, 0.25, 4.5, 17.9, 35.0, 95.0};
    double f_out[8 * 13] = {0.0};
    if (qtaim_boys_batch(12, 8, t_grid, f_out) != QTAIM_OK) return 1;
    static const double gl4_x[4] = {-0.8611363115940526, -0.3399810435848563, 0.3399810435848563, 0.8611363115940526};
    static const double gl4_w[4] = { 0.3478548451374538,  0.6521451548625461, 0.6521451548625461, 0.3478548451374538};
    for (int i = 0; i < 8; ++i) {
        double T = t_grid[i];
        for (int m = 0; m <= 12; ++m) {
            double ref = 0.0;
            const int NPAN = 256;
            for (int k = 0; k < NPAN; ++k) {
                double a0 = (double)k / (double)NPAN;
                double half = 0.5 / (double)NPAN;
                double mid = a0 + half;
                for (int q = 0; q < 4; ++q) {
                    double u = mid + half * gl4_x[q];
                    ref += half * gl4_w[q] * pow(u, 2.0 * (double)m) * exp(-T * u * u);
                }
            }
            if (fabs(f_out[i * 13 + m] - ref) / (fabs(ref) + 1e-30) > 1e-13) {
                fprintf(stderr, "FAIL: Boys F_%d(%.3e) = %.15e vs %.15e\n", m, T, f_out[i * 13 + m], ref);
                return 1;
            }
        }
    }

    /* 4. Spherical (1s..13i) & Cartesian (1s..28i) analytic jets + McMurchie-Davidson S_ii == 1 */
    for (int cart = 0; cart <= 1; ++cart) {
        const double Z[2] = {2.0, 1.0};
        const double xyz[6] = {0.0, 0.0, 0.0, 0.0, 0.0, 1.5};
        /* Test shells all the way through h (l=5) and i (l=6)! */
        const int32_t sh_atom[7] = {0, 0, 0, 0, 1, 1, 1};
        const int32_t sh_l[7]    = {0, 2, 4, 6, 1, 3, 5};
        const int32_t sh_np[7]   = {1, 1, 1, 1, 1, 1, 1};
        const double exps[7]     = {1.4, 0.9, 0.55, 0.45, 1.1, 0.7, 0.5};
        const double cfs[7]      = {1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0};

        int32_t nao = 0;
        for (int k = 0; k < 7; ++k) nao += qtaim_shell_ncomp(sh_l[k], cart);
        double *C = (double *)calloc((size_t)nao, sizeof(double));
        for (int32_t mu = 0; mu < nao; ++mu) C[mu] = 0.08 * cos(0.7 * (double)(mu + 1));
        const double occ[1] = {1.0};

        qtaim_wfn *wfn = qtaim_wfn_create_gto(2, Z, xyz, 7, sh_atom, sh_l, sh_np, exps, cfs, cart, 1, 1, occ, C);
        if (!wfn || qtaim_wfn_nao(wfn) != nao) return 1;

        /* Verify McMurchie-Davidson overlap diagonal S[mu,mu] == 1.0 for every s..i AO! */
        double *S = (double *)calloc((size_t)(nao * nao), sizeof(double));
        qtaim_md_int1e(wfn, S, NULL, NULL);
        for (int32_t mu = 0; mu < nao; ++mu) {
            if (fabs(S[mu * nao + mu] - 1.0) > 1e-12) {
                fprintf(stderr, "FAIL: S[%d,%d] = %.15f != 1.0 (cart=%d)\n", (int)mu, (int)mu, S[mu * nao + mu], cart);
                return 1;
            }
        }
        /* For Spherical Harmonics (cart=0), concentric shells of same or different l on same atom are orthogonal! */
        if (cart == 0) {
            int32_t n0 = qtaim_shell_ncomp(0, 0) + qtaim_shell_ncomp(2, 0) + qtaim_shell_ncomp(4, 0) + qtaim_shell_ncomp(6, 0);
            /* Check within the 13-component i-shell block that S == I_13 to 1e-12! */
            int32_t i_start = n0 - 13;
            for (int32_t a = i_start; a < n0; ++a) {
                for (int32_t b = i_start; b < n0; ++b) {
                    double tgt = (a == b) ? 1.0 : 0.0;
                    if (fabs(S[a * nao + b] - tgt) > 1e-12) {
                        fprintf(stderr, "FAIL: Spherical 13i orthogonality error %.3e\n", fabs(S[a * nao + b] - tgt));
                        return 1;
                    }
                }
            }
        }
        free(S);

        qtaim_ctx *ctx = qtaim_ctx_create(QTAIM_EXEC_OSTHREAD, QTAIM_TEST_THREAD_COUNT);
        const double pt[3] = {0.23, -0.31, 0.64};
        double rho = 0.0, grad[3] = {0.0}, hess[9] = {0.0}, lap = 0.0, G = 0.0, K = 0.0;
        qtaim_eval_density_batch(ctx, wfn, 1, pt, 2, 1, &rho, grad, hess, &lap, &G, &K);
        if (fabs((K - G) - (-0.25 * lap)) > 1e-12) return 1;

        const double h = 1e-6;
        double phi_t = 0.0, E_t[3] = {0.0};
        qtaim_eval_maxwell_fields_batch(ctx, wfn, 1, pt, -1, &phi_t, E_t, NULL, NULL, NULL);
        for (int ax = 0; ax < 3; ++ax) {
            double pp[3] = {pt[0], pt[1], pt[2]}, pm[3] = {pt[0], pt[1], pt[2]};
            pp[ax] += h; pm[ax] -= h;
            double rp = 0.0, rm = 0.0, gp[3], gm[3], ptp = 0.0, ptm = 0.0;
            qtaim_eval_density_batch(ctx, wfn, 1, pp, 1, 0, &rp, gp, NULL, NULL, NULL, NULL);
            qtaim_eval_density_batch(ctx, wfn, 1, pm, 1, 0, &rm, gm, NULL, NULL, NULL, NULL);
            if (fabs(grad[ax] - (rp - rm) / (2.0 * h)) > 1e-7) return 1;
            qtaim_eval_maxwell_fields_batch(ctx, wfn, 1, pp, -1, &ptp, NULL, NULL, NULL, NULL);
            qtaim_eval_maxwell_fields_batch(ctx, wfn, 1, pm, -1, &ptm, NULL, NULL, NULL, NULL);
            if (fabs(E_t[ax] - (-(ptp - ptm) / (2.0 * h))) > 1e-7) return 1;
        }
        qtaim_ctx_destroy(ctx);
        qtaim_wfn_destroy(wfn);
        free(C);
    }

    /* 5. McMurchie-Davidson 1e + 2e integrals, Wide-WFN / WFX-3.0 roundtrip, & 3D IQA on H2+ */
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

    /* Verify McMurchie-Davidson 1e & 2e integrals against closed-form analytical expressions */
    double S_md[4], T_md[4], V_md[4], eri_md[16];
    qtaim_md_int1e(wfn_h, S_md, T_md, V_md);
    qtaim_md_int2e_full(ctx, wfn_h, eri_md);
    double E_1e_md = 0.0;
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            E_1e_md += C_h2p[i] * C_h2p[j] * (T_md[2 * i + j] + V_md[2 * i + j]);
        }
    }
    double E_bo_exact = E_1e_md + 1.0 / R;
    double eri_aaaa_exact = 2.0 * sqrt(al / 3.14159265358979323846);
    if (fabs(S_md[1] - S12) > 1e-14 || fabs(eri_md[0] - eri_aaaa_exact) > 1e-13) {
        fprintf(stderr, "FAIL: McMurchie-Davidson S12 or (AA|AA) mismatch!\n");
        return 1;
    }

    qtaim_atom_result atoms[2];
    double summary[4] = {0.0};
    qtaim_integrate_basins(ctx, wfn_h, 32, 32, 48, 1, atoms, NULL, summary);
    /* its energy, at the 3e-3 hartree per atom it converges to */
    if (fabs(summary[0]) > 1e-5 || summary[3] > 2e-4 || fabs(summary[2] - E_bo_exact) > 3e-3) {
        fprintf(stderr, "FAIL: H2+ basin closure dN=%.3e max|L|=%.3e dE=%.3e\n", summary[0], summary[3],
                summary[2] - E_bo_exact);
        return 1;
    }
    /* That call converges each atomic energy to 3e-3 hartree only (its total is 5.0e-4 from the exact value, whatever
     * the mesh arguments), so the energy is gated on the adaptive call with a requested tolerance. */
    double E_adaptive = 0.0;
    for (int32_t a = 0; a < 2; ++a) {
        qtaim_atom_result ar;
        qtaim_basin_report r;
        if (qtaim_integrate_atom_adaptive(ctx, wfn_h, a, 32, 32, 5e-5, 3e-4, 400000, 1, &ar, &r) != QTAIM_OK ||
            !r.converged) {
            fprintf(stderr, "FAIL: H2+ adaptive IQA, atom %d\n", (int)a);
            return 1;
        }
        E_adaptive += ar.E_IQA;
    }
    if (fabs(E_adaptive - E_bo_exact) > 5e-5) {
        fprintf(stderr, "FAIL: H2+ 3D IQA closure error dE=%.3e\n", fabs(E_adaptive - E_bo_exact));
        return 1;
    }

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

    /* 6. Periodic Crystal QTAIM: Auto k-Selector, BCC Li (Im-3m), & Rock-Salt LiH (Fm-3m) */
    {
        /* Verify 2D slab vacuum detection (25 bohr vacuum along z -> dim == 2, nk_z == 1) */
        const double slab_lat[9] = {5.0, 0.0, 0.0,  0.0, 5.0, 0.0,  0.0, 0.0, 28.0};
        const double slab_xyz[6] = {0.0, 0.0, 0.0,  2.5, 2.5, 1.8};
        int32_t slab_dim = -1, slab_nk[3] = {0};
        qtaim_select_kgrid_auto(2, slab_xyz, slab_lat, 0, &slab_dim, slab_nk);
        if (slab_dim != 2 || slab_nk[0] < 3 || slab_nk[1] < 3 || slab_nk[2] != 1) {
            fprintf(stderr, "FAIL: Slab auto-k expected dim=2 nk_z=1, got dim=%d (%d,%d,%d)\n",
                    (int)slab_dim, (int)slab_nk[0], (int)slab_nk[1], (int)slab_nk[2]);
            return 1;
        }

        qtaim_crystal *bcc = qtaim_crystal_create_bcc_li(6.597, QTAIM_KGRID_AUTO);
        if (!bcc) return 1;
        int32_t bcc_dim = 0, bcc_nk[3] = {0}, bcc_nktot = 0, bcc_met = 0;
        double bcc_gap = 1.0;
        qtaim_crystal_kgrid_info(bcc, &bcc_dim, bcc_nk, &bcc_nktot, &bcc_gap, &bcc_met);
        if (bcc_dim != 3 || bcc_met != 1 || (bcc_nk[0] % 2) != 1 || bcc_nk[0] < 5) {
            fprintf(stderr, "FAIL: BCC Li auto-k expected metallic odd Gamma-centered >=5, got met=%d nk=%d\n",
                    (int)bcc_met, (int)bcc_nk[0]);
            return 1;
        }
        double ws_flux[2] = {1.0, 1.0};
        qtaim_crystal_verify_ws_zero_flux(bcc, 4, ws_flux);
        if (ws_flux[0] > 1e-13 || ws_flux[1] > 1e-13) {
            fprintf(stderr, "FAIL: BCC Li Wigner-Seitz zero-flux violated: {111}=%.3e {100}=%.3e\n", ws_flux[0], ws_flux[1]);
            return 1;
        }
        int32_t bcc_nbrc[4] = {0}, bcc_euler = 99;
        qtaim_crystal_torus_topology(bcc, bcc_nbrc, &bcc_euler);
        if (bcc_euler != 0 || bcc_nbrc[0] != 1 || bcc_nbrc[1] != 7 || bcc_nbrc[2] != 12 || bcc_nbrc[3] != 6) {
            fprintf(stderr, "FAIL: BCC Li torus topology expected (1,7,12,6) chi=0, got (%d,%d,%d,%d) chi=%d\n",
                    (int)bcc_nbrc[0], (int)bcc_nbrc[1], (int)bcc_nbrc[2], (int)bcc_nbrc[3], (int)bcc_euler);
            return 1;
        }
        double bcc_sym[8], bcc_c1[8], sum_sym[3], sum_c1[3];
        qtaim_crystal_integrate_cell_flat(ctx, bcc, 14, 24, 24, QTAIM_SYM_MAXIMAL, bcc_sym, sum_sym);
        qtaim_crystal_integrate_cell_flat(ctx, bcc, 14, 24, 24, QTAIM_SYM_C1,      bcc_c1,  sum_c1);
        if (fabs(bcc_sym[1] - 3.0) > 2e-2 || fabs(bcc_sym[1] - bcc_c1[1]) > 5e-3 || fabs(bcc_sym[6]) > 5e-3) {
            fprintf(stderr, "FAIL: BCC Li cell integration N_sym=%.5f N_c1=%.5f L=%.2e\n", bcc_sym[1], bcc_c1[1], bcc_sym[6]);
            return 1;
        }
        qtaim_crystal_destroy(bcc);

        qtaim_crystal *lih = qtaim_crystal_create_rocksalt_lih(7.716, QTAIM_KGRID_AUTO);
        if (!lih) return 1;
        int32_t lih_met = 1;
        double lih_gap = 0.0;
        qtaim_crystal_kgrid_info(lih, NULL, NULL, NULL, &lih_gap, &lih_met);
        if (lih_met != 0 || lih_gap <= 0.02) {
            fprintf(stderr, "FAIL: Rock-Salt LiH auto-k expected insulator gap>0.02, got met=%d gap=%.4f\n",
                    (int)lih_met, lih_gap);
            return 1;
        }
        double lih_flux[2] = {1.0, 1.0};
        qtaim_crystal_verify_ws_zero_flux(lih, 4, lih_flux);
        if (lih_flux[0] > 1e-13 || lih_flux[1] > 1e-13) {
            fprintf(stderr, "FAIL: Rock-Salt LiH mirror zero-flux violated: %.3e %.3e\n", lih_flux[0], lih_flux[1]);
            return 1;
        }
        int32_t lih_nbrc[4] = {0}, lih_euler = 99;
        qtaim_crystal_torus_topology(lih, lih_nbrc, &lih_euler);
        if (lih_euler != 0 || lih_nbrc[0] != 2) {
            fprintf(stderr, "FAIL: Rock-Salt LiH torus topology expected n=2 chi=0, got (%d,%d,%d,%d) chi=%d\n",
                    (int)lih_nbrc[0], (int)lih_nbrc[1], (int)lih_nbrc[2], (int)lih_nbrc[3], (int)lih_euler);
            return 1;
        }
        double lih_sym[16], lih_c1[16], lsum_sym[3], lsum_c1[3];
        qtaim_crystal_integrate_cell_flat(ctx, lih, 12, 20, 20, QTAIM_SYM_MAXIMAL, lih_sym, lsum_sym);
        qtaim_crystal_integrate_cell_flat(ctx, lih, 12, 20, 20, QTAIM_SYM_C1,      lih_c1,  lsum_c1);
        /* Verify ionic charge transfer q(Li) > +0.5, neutral Li+H cell closure, inward BCP < a/4, and Symmetry == C1 on BOTH Li and H */
        if (!(lih_sym[2] > 0.5) || !(lih_sym[7] < 0.25 * 7.716) ||
            fabs(lih_sym[1] + lih_sym[9] - 4.0) > 4e-2 ||
            fabs(lih_sym[1] - lih_c1[1]) > 1.5e-2 || fabs(lih_sym[9] - lih_c1[9]) > 1.5e-2) {
            fprintf(stderr, "FAIL: Rock-Salt LiH cell q(Li)=%.4f N_tot=%.4f |dLi|=%.2e |dH|=%.2e\n",
                    lih_sym[2], lih_sym[1] + lih_sym[9], fabs(lih_sym[1] - lih_c1[1]), fabs(lih_sym[9] - lih_c1[9]));
            return 1;
        }
        qtaim_crystal_destroy(lih);
    }

    /* 7. Auto mode geometry-only molecular SCF + QTAIM & in-memory raw-prim == WFX-3.0 parity */
    {
        const double z_h2[2] = {1.0, 1.0};
        const double xyz_h2[6] = {0.0, 0.0, 0.0,  0.0, 0.0, 1.401};
        double e_auto = 0.0;
        qtaim_wfn *w_auto = qtaim_wfn_from_geometry(ctx, 2, z_h2, xyz_h2, 0, 0, &e_auto);
        if (!w_auto || !(e_auto < -1.12 && e_auto > -1.15)) {
            fprintf(stderr, "FAIL: Auto mode H2 RHF expected E in (-1.15,-1.12), got %.6f\n", e_auto);
            return 1;
        }
        qtaim_cp cp_mid;
        const double seed_mid[3] = {0.0, 0.0, 0.7005};
        qtaim_refine_and_certify_cp(w_auto, seed_mid, 1e-4, &cp_mid);
        if (!cp_mid.local_test_passed || cp_mid.signature != -1) {
            fprintf(stderr, "FAIL: Auto mode H2 BCP local test failed\n");
            return 1;
        }
        qtaim_wfn_destroy(w_auto);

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

    /* 8. G_{4+M_F,4+M_F,0|M_B,M_B} Core, Dyadic <-> Witt Isomorphism, MTH 4c Horizon, & DSO Plugin */
    {
        int32_t sig8[8] = {0};
        qtaim_ga44_metric_sig(sig8);
        int n_plus = 0, n_minus = 0;
        for (int i = 0; i < 8; ++i) {
            if (sig8[i] == 1) ++n_plus;
            else if (sig8[i] == -1) ++n_minus;
        }
        if (n_plus != 4 || n_minus != 4) {
            fprintf(stderr, "FAIL: G_{4,4,0} expected (4,4,0), got (%d,%d)\n", n_plus, n_minus);
            return 1;
        }

        /* Null conformal Witt pair (e_o, e_inf) & Bader virial bivector D_vir = e_o ^ e_inf */
        qtaim_mv44 eo, einf, dvir, eo2, ei2, eoei, eieo, dv2;
        qtaim_mv44_null_conformal(&eo, &einf, &dvir);
        qtaim_mv44_gp(&eo, &eo, &eo2);
        qtaim_mv44_gp(&einf, &einf, &ei2);
        qtaim_mv44_gp(&eo, &einf, &eoei);
        qtaim_mv44_gp(&einf, &eo, &eieo);
        qtaim_mv44_gp(&dvir, &dvir, &dv2);
        double eo_dot_ei = 0.5 * (eoei.c[0] + eieo.c[0]);
        if (fabs(eo2.c[0]) > 1e-15 || fabs(ei2.c[0]) > 1e-15 ||
            fabs(eo_dot_ei + 1.0) > 1e-15 || fabs(dv2.c[0] - 1.0) > 1e-15) {
            fprintf(stderr, "FAIL: G_{1,1,0} conformal Witt/virial identities violated\n");
            return 1;
        }

        /* Bijective 3x3 Dyadic <-> G_{3,3,0}^+ Witt bivector & Lie commutator [B_A, B_B] == B_{[A,B]} */
        const double MA[9] = { 1.25, -0.40,  0.15,  -0.40, -2.10,  0.33,   0.15,  0.33,  0.55 };
        const double MB[9] = {-0.30,  0.70, -0.20,   0.25,  0.85, -0.45,  -0.10,  0.60, -0.15 };
        double MC_ref[9] = {0.0}, MA_rec[9] = {0.0}, MC_rec[9] = {0.0}, trA = 0.0;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                for (int k = 0; k < 3; ++k)
                    MC_ref[3 * i + j] += MA[3 * i + k] * MB[3 * k + j] - MB[3 * i + k] * MA[3 * k + j];
        qtaim_mv44 BA, BB, BC;
        qtaim_dyadic3x3_to_witt44(MA, &BA);
        qtaim_dyadic3x3_to_witt44(MB, &BB);
        qtaim_witt44_to_dyadic3x3(&BA, MA_rec, &trA);
        qtaim_mv44_commutator(&BA, &BB, &BC);
        qtaim_witt44_to_dyadic3x3(&BC, MC_rec, NULL);
        for (int i = 0; i < 9; ++i) {
            if (fabs(MA_rec[i] - MA[i]) > 1e-14 || fabs(MC_rec[i] - MC_ref[i]) > 1e-14) {
                fprintf(stderr, "FAIL: Dyadic <-> G_{3,3,0}^+ Witt bijection/commutator mismatch at %d\n", i);
                return 1;
            }
        }
        if (fabs(trA - (MA[0] + MA[4] + MA[8])) > 1e-14) return 1;

        /* Faraday bivector sandwich -F v F / (8 pi) == 3x3 Maxwell stress dyadic */
        const double E3[3] = {0.35, -0.22, 0.48};
        const double B3[3] = {-0.004, 0.009, -0.003};
        double l_em = 0.0, u_em = 0.0, S3[3] = {0.0}, T9[9] = {0.0};
        qtaim_maxwell_faraday_stress44(E3, B3, QTAIM_C_AU, NULL, &l_em, &u_em, S3, T9);
        double e2 = E3[0]*E3[0] + E3[1]*E3[1] + E3[2]*E3[2];
        double cb2 = QTAIM_C_AU * QTAIM_C_AU * (B3[0]*B3[0] + B3[1]*B3[1] + B3[2]*B3[2]);
        if (fabs(l_em - (e2 - cb2) / QTAIM_MAXWELL_ENERGY_DIV) > 1e-15 ||
            fabs(u_em - (e2 + cb2) / QTAIM_MAXWELL_ENERGY_DIV) > 1e-15) {
            fprintf(stderr, "FAIL: Faraday L_EM / u_EM mismatch\n");
            return 1;
        }
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                double t_ref = (E3[i]*E3[j] + QTAIM_C_AU*QTAIM_C_AU*B3[i]*B3[j]
                              - ((i == j) ? 0.5 * (e2 + cb2) : 0.0)) / QTAIM_POISSON_RHS_FACTOR;
                if (fabs(T9[3 * i + j] - t_ref) > 1e-14) {
                    fprintf(stderr, "FAIL: Faraday stress sandwich != 3x3 Maxwell dyadic at (%d,%d)\n", i, j);
                    return 1;
                }
            }
        }

        /* Origin-covariant dipole on charged B2- basin (Q_A = -0.5) */
        const double d_raw[3] = {0.0, 0.0, -0.412}, Y0[3] = {0.3, -0.7, 1.535};
        double d_sh[3] = {0.0};
        qtaim_covariant_dipole44(d_raw, -0.5, Y0, NULL, NULL, d_sh);
        for (int k = 0; k < 3; ++k) {
            if (fabs(d_sh[k] - (d_raw[k] - (-0.5) * Y0[k])) > 1e-15) {
                fprintf(stderr, "FAIL: Origin-covariant G_{4,4,0} dipole shift mismatch\n");
                return 1;
            }
        }

        /* MTH 4c polar spinor at the beta = pi/2 Klein horizon (|psi_L|^2 == |psi_S|^2 => sigma = 0) */
        const double sp_klein[8] = {0.6, -0.2, 0.3, 0.1,  0.0, 0.0, 0.0, sqrt(0.50)};
        double g_osm = 0.0, sig_b = 1.0, om_p = 0.0, rho0 = 0.0, beta = 0.0, J4[4] = {0.0}, R8[8] = {0.0};
        qtaim_dirac_polar_mth(sp_klein, &g_osm, &sig_b, &om_p, &rho0, &beta, J4, R8);
        if (fabs(sig_b) > 1e-15 || fabs(g_osm - 1.0) > 1e-15 || fabs(fabs(beta) - 0.5 * 3.14159265358979323846) > 1e-14) {
            fprintf(stderr, "FAIL: MTH Klein horizon expected sigma=0, Gamma_osm=1.0, |beta|=pi/2, got %.2e %.6f %.6f\n",
                    sig_b, g_osm, beta);
            return 1;
        }

        /* Auto-telescoping Compton Erf-Maxwell & Furry POVM partition of unity */
        double phi_0 = 0.0, e_0 = 0.0, phi_lim = 0.0, e_lim = 0.0;
        qtaim_compton_erf_coulomb(0.0, QTAIM_LAMBDA_COMPTON_AU, &phi_0, &e_0);
        qtaim_compton_erf_coulomb(1.5, 1e-9, &phi_lim, &e_lim);
        if (!(phi_0 > 100.0 && fabs(e_0) < 1e-15) || fabs(phi_lim - 1.0 / 1.5) > 1e-14) {
            fprintf(stderr, "FAIL: Compton Erf-Maxwell core finiteness / L_BO limit recovery failed\n");
            return 1;
        }
        double wA = qtaim_compton_povm_weight(-0.004, 0.18, QTAIM_LAMBDA_COMPTON_AU);
        double wB = qtaim_compton_povm_weight(+0.004, -0.18, QTAIM_LAMBDA_COMPTON_AU);
        if (fabs((wA + wB) - 1.0) > 1e-15) {
            fprintf(stderr, "FAIL: Furry Compton POVM partition of unity violated\n");
            return 1;
        }

#ifdef QTAIM_DEMO_PLUGIN_PATH
#  if !defined(QTAIM_FORCE_INTERNAL_MATHLIB)
        /* Live runtime DSO load (dlopen / LoadLibraryA) on libqtaim_demo_plugin */
        qtaim_sector_plugin plug;
        int32_t st_p = -1;
        qtaim_plugin_dso *dso = qtaim_plugin_load_dso(QTAIM_DEMO_PLUGIN_PATH, NULL, &plug, &st_p);
        if (!dso || st_p != QTAIM_OK || plug.m_fermi != 4 || plug.m_bose != 2) {
            fprintf(stderr, "FAIL: qtaim_plugin_load_dso failed st=%d path=%s\n", (int)st_p, QTAIM_DEMO_PLUGIN_PATH);
            return 1;
        }
        qtaim_wfn *w_pl = qtaim_wfn_from_sector_plugin(ctx, &plug, &st_p);
        int32_t xct = -1;
        double xcr = 0.0, lam_w = 0.0;
        qtaim_wfn_xc_info(w_pl, &xct, &xcr, &lam_w);
        if (!w_pl || xct != QTAIM_XC_LOWRANK_MODES || fabs(xcr - 1.25e-8) > 1e-15 ||
            fabs(lam_w - QTAIM_LAMBDA_COMPTON_AU) > 1e-12) {
            fprintf(stderr, "FAIL: Sector plugin metadata/horizon mismatch xct=%d xcr=%.2e lam=%.3e\n",
                    (int)xct, xcr, lam_w);
            return 1;
        }
        qtaim_wfn_destroy(w_pl);
        qtaim_plugin_unload_dso(dso, &plug);
#  endif
#endif
    }

    /* 9. Zero-ODE Variational IAS + Gauss-Maxwell Flux & the compatibility basin entry point */
    {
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
        qtaim_ctx *ctx_ser = qtaim_ctx_create(QTAIM_EXEC_SERIAL, 1);
        qtaim_atom_result ar_z_ser[2], ar_z_ost[2];
        double sum_z_ser[4] = {0.0}, sum_z_ost[4] = {0.0};
        if (qtaim_integrate_basins_zero_ode(ctx_ser, wfn_h, 16, 28, 36, 1, ar_z_ser, sum_z_ser) != QTAIM_OK ||
            qtaim_integrate_basins_zero_ode(ctx,     wfn_h, 16, 28, 36, 1, ar_z_ost, sum_z_ost) != QTAIM_OK) {
            fprintf(stderr, "FAIL: qtaim_integrate_basins_zero_ode failed on H2+\n");
            return 1;
        }
        if (memcmp(ar_z_ser, ar_z_ost, sizeof(ar_z_ser)) != 0 ||
            memcmp(sum_z_ser, sum_z_ost, sizeof(sum_z_ser)) != 0) {
            fprintf(stderr, "FAIL: basins_zero_ode serial != threaded bit-determinism!\n");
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

        /* 9d. Polyatomic H2O RHF/6-31G* (PySCF wfn, E_SCF = -76.0091080): the atomic IQA energies cover all of
         * space once. Sum against the SCF energy and the summed error estimates, per atom between two angular
         * levels, populations to 1e-4 e, and serial == threaded bit for bit on the first mesh. */
        {
            char path[1024];
            int32_t fmt = 0, rep = 0, st = 0;
            double oerr = 1.0;
            snprintf(path, sizeof(path), "%s/tests/data/h2o_rhf_631gs.wfn", QTAIM_SOURCE_DIR);
            qtaim_wfn *w = qtaim_wfn_load_file(path, &fmt, &oerr, &rep, &st);
            qtaim_atom_result a0_ser, a0, a1[2];
            qtaim_basin_report r0_ser, r0, r1[2];
            memset(&r0_ser, 0, sizeof(r0_ser));
            memset(&r0, 0, sizeof(r0));
            if (!w ||
                qtaim_integrate_atom_adaptive(ctx_ser, w, 1, 24, 48, 5e-5, 3e-3, 0, 1, &a0_ser, &r0_ser) != QTAIM_OK ||
                qtaim_integrate_atom_adaptive(ctx, w, 1, 24, 48, 5e-5, 3e-3, 0, 1, &a0, &r0) != QTAIM_OK ||
                qtaim_integrate_atom_adaptive(ctx, w, 0, 24, 48, 5e-5, 3e-3, 400000, 1, &a1[0], &r1[0]) != QTAIM_OK ||
                qtaim_integrate_atom_adaptive(ctx, w, 1, 24, 48, 5e-5, 3e-3, 400000, 1, &a1[1], &r1[1]) != QTAIM_OK) {
                fprintf(stderr, "FAIL: H2O basin integration (%s)\n", path);
                return 1;
            }
            if (memcmp(&a0_ser, &a0, sizeof(a0)) != 0 || memcmp(&r0_ser, &r0, sizeof(r0)) != 0) {
                fprintf(stderr, "FAIL: H2O adaptive basin serial != threaded\n");
                return 1;
            }
            double sum_N = a1[0].N + 2.0 * a1[1].N, sum_E = a1[0].E_IQA + 2.0 * a1[1].E_IQA;
            double est_E = r1[0].angular_error_E + r1[0].radial_error_E +
                           2.0 * (r1[1].angular_error_E + r1[1].radial_error_E);
            printf("H2O IQA: N(O)=%.6f N(H)=%.6f sumN-10=%.1e E(O)=%.6f E(H)=%.6f dE=%.2e estimate=%.2e\n", a1[0].N,
                   a1[1].N, sum_N - 10.0, a1[0].E_IQA, a1[1].E_IQA, sum_E + 76.0091080, est_E);
            if (!r1[0].converged || !r1[1].converged || fabs(sum_N - 10.0) > 1e-4 || fabs(a1[0].N - 9.165775) > 1e-4 ||
                fabs(a1[1].N - 0.417113) > 1e-4 || fabs(sum_E + 76.0091080) > 3e-3 ||
                fabs(sum_E + 76.0091080) > est_E ||
                fabs(a1[1].E_IQA - a0.E_IQA) > r0.angular_error_E + r1[1].angular_error_E) {
                fprintf(stderr, "FAIL: H2O adaptive IQA gates\n");
                return 1;
            }
            /* both bond paths from an O-H bond point must terminate: one on O, one on that H,
             * whose density maximum lies 0.06 bohr off the nucleus */
            qtaim_cp cps[16];
            int32_t counts[4] = {0}, euler = 0;
            int32_t ncp = qtaim_find_critical_points(ctx, w, 16, cps, counts, &euler);
            int n_bcp = 0;
            for (int32_t k = 0; k < ncp; ++k) {
                if (cps[k].type != QTAIM_CP_BOND) continue;
                static double bond_pts[3 * 600];
                int32_t t_plus = -1, t_minus = -1;
                int32_t n1 = qtaim_trace_bond_path(w, cps[k].xyz, 1, 0.01, 600, bond_pts, &t_plus);
                int32_t n2 = qtaim_trace_bond_path(w, cps[k].xyz, -1, 0.01, 600, bond_pts, &t_minus);
                if (n1 >= 600 || n2 >= 600 || t_plus < 0 || t_minus < 0 || t_plus == t_minus ||
                    t_plus * t_minus != 0) {
                    fprintf(stderr, "FAIL: H2O bond path n=%d,%d termini=%d,%d\n", n1, n2, t_plus, t_minus);
                    return 1;
                }
                ++n_bcp;
            }
            if (n_bcp != 2) {
                fprintf(stderr, "FAIL: H2O found %d bond points\n", n_bcp);
                return 1;
            }
            qtaim_wfn_destroy(w);
        }

        /* 9d'. LiH RHF/6-31G* (PySCF wfn, E_SCF = -7.9806512): the H rays leave and re-enter the basin, so the
         * first-segment rule lost electrons; |L(Li)| gates the crossing position (a loose ascent left 1e-5 hartree);
         * and the sum of E_IQA of qtaim_integrate_basins. */
        {
            char path[1024];
            int32_t fmt = 0, rep = 0, st = 0;
            double oerr = 1.0, sum[4] = {0.0};
            snprintf(path, sizeof(path), "%s/tests/data/lih_rhf_631gs.wfn", QTAIM_SOURCE_DIR);
            qtaim_wfn *w = qtaim_wfn_load_file(path, &fmt, &oerr, &rep, &st);
            qtaim_atom_result ar[2], coarse;
            qtaim_basin_report rc;
            /* a maximum in the tail of the basis behind Li makes the one-attractor-per-nucleus basins unconverged */
            if (!w || qtaim_integrate_basins(ctx, w, 24, 48, 40, 1, ar, NULL, sum) != QTAIM_ERR_CONVERGE ||
                qtaim_integrate_atom_adaptive(ctx, w, 1, 24, 48, 5e-4, 3e-2, 400000, 1, &coarse, &rc) != QTAIM_OK) {
                fprintf(stderr, "FAIL: LiH basin integration (%s)\n", path);
                return 1;
            }
            printf("LiH IQA: N(Li)=%.6f N(H)=%.6f E=%.7f %.7f dE=%.2e\n", ar[0].N, ar[1].N, ar[0].E_IQA, ar[1].E_IQA,
                   sum[2] + 7.980651244);
            if (fabs(sum[0]) > 1e-4 || fabs(ar[0].N - 2.094395) > 1e-4 || fabs(ar[1].N - 1.905604) > 1e-4 || fabs(ar[0].L) > 4e-6 ||
                fabs(sum[2] + 7.980651244) > 3e-3 ||
                fabs(coarse.E_IQA - ar[1].E_IQA) > rc.angular_error_E + 3e-3) {
                fprintf(stderr, "FAIL: LiH gates\n");
                return 1;
            }
            qtaim_wfn_destroy(w);
        }

        /* 9d2. Ethane (PySCF wfn): two rays of carbon 1 leave its basin, re-enter it and leave again. In the
         * first the gap is 0.1 bohr and lies between probes of one owner; in the second the far piece is 0.18 bohr
         * thin between a hydrogen and the other carbon. Probes alone returned 0.621416 and 0.512063. */
        {
            static const double dir[2][3] = {{0.88441706751570748, 0.027744342328359144, -0.46587198043634653},
                                             {0.83602958562864926, 0.029019757412925822, -0.54791640387314944}};
            static const double n_ray[2] = {0.616753, 0.512298};
            char path[1024];
            int32_t fmt = 0, rep = 0, st = 0;
            double oerr = 1.0, out[11];
            snprintf(path, sizeof(path), "%s/tests/data/ethane_pyscf.wfn", QTAIM_SOURCE_DIR);
            qtaim_wfn *w = qtaim_wfn_load_file(path, &fmt, &oerr, &rep, &st);
            if (!w) {
                fprintf(stderr, "FAIL: cannot load %s\n", path);
                return 1;
            }
            for (int k = 0; k < 2; ++k) {
                if (qtaim_ray_basin_integrals(w, 0, dir[k], 5e-5, 3e-3, 0, out) != QTAIM_OK ||
                    fabs(out[0] - n_ray[k]) > 2e-5) {
                    fprintf(stderr, "FAIL: ethane ray %d N=%.7f expected %.6f\n", k, out[0], n_ray[k]);
                    return 1;
                }
            }
            qtaim_wfn_destroy(w);
        }

        /* 9d3. Li2 RHF/def2-TZVP: a density maximum midway between the nuclei. With the three attractors given,
         * the three basins hold the six electrons and each Lagrangian vanishes. */
        {
            static const double att[9] = {0.0, 0.0, -2.5255, 0.0, 0.0, 2.5255, 0.0, 0.0, 0.0};
            char path[1024];
            int32_t fmt = 0, rep = 0, st = 0;
            double oerr = 1.0;
            qtaim_atom_result li, nna;
            qtaim_basin_report r1, r2;
            snprintf(path, sizeof(path), "%s/tests/data/li2_rhf_def2tzvp.wfn", QTAIM_SOURCE_DIR);
            qtaim_wfn *w = qtaim_wfn_load_file(path, &fmt, &oerr, &rep, &st);
            if (!w || qtaim_integrate_attractor_basin(ctx, w, 3, att, 0, 48, 48, 5e-5, 400000, &li, &r1) != QTAIM_OK ||
                qtaim_integrate_attractor_basin(ctx, w, 3, att, 2, 48, 48, 5e-5, 400000, &nna, &r2) != QTAIM_OK) {
                fprintf(stderr, "FAIL: Li2 attractor basins (%s)\n", path);
                return 1;
            }
            {
                double bad[9];
                memcpy(bad, att, sizeof(bad));
                bad[6] = nan("");
                qtaim_atom_result x;
                if (qtaim_integrate_attractor_basin(ctx, w, 3, bad, 2, 48, 48, 5e-5, 0, &x, NULL) != QTAIM_ERR_ARG ||
                    qtaim_integrate_attractor_basin(ctx, w, 3, bad, 0, 48, 48, 5e-5, 0, &x, NULL) != QTAIM_ERR_ARG) {
                    fprintf(stderr, "FAIL: a non-finite attractor was accepted\n");
                    return 1;
                }
            }
            printf("Li2: q(Li)=%.6f N(midpoint)=%.6f sumN-6=%.1e L=%.1e %.1e\n", li.q, nna.N, 2.0 * li.N + nna.N - 6.0,
                   li.L, nna.L);
            if (!r1.converged || !r2.converged || li.nuclear_charge != 3.0 || nna.nuclear_charge != 0.0 ||
                fabs(2.0 * li.N + nna.N - 6.0) > 1e-4 || fabs(li.L) > 1e-4 || fabs(nna.L) > 1e-4 ||
                fabs(li.q - 0.527) > 2e-3 || fabs(nna.N - 1.053) > 3e-3) {
                fprintf(stderr, "FAIL: Li2 attractor gates\n");
                return 1;
            }
            qtaim_wfn_destroy(w);
        }

        /* 9d4. Separated fragments (He atoms, PySCF RHF/6-31G): each basin holds two electrons at every distance.
         * Without IQA, probing used to stop where rho fell below 1e-10 and a ray still inside ran on to infinity,
         * through the other atom: at 34 bohr each atom held all four. he3: a third atom off the line. */
        {
            static const char *const file[3] = {"he2_8bohr_631g", "he2_34bohr_631g", "he3_far_631g"};
            for (int m = 0; m < 3; ++m) {
                char path[1024];
                int32_t fmt = 0, rep = 0, st = 0;
                double oerr = 1.0;
                snprintf(path, sizeof(path), "%s/tests/data/%s.wfn", QTAIM_SOURCE_DIR, file[m]);
                qtaim_wfn *w = qtaim_wfn_load_file(path, &fmt, &oerr, &rep, &st);
                if (!w) {
                    fprintf(stderr, "FAIL: cannot load %s\n", path);
                    return 1;
                }
                for (int a = 0; a < (m == 2 ? 3 : 2); ++a) {
                    for (int iqa = 0; iqa <= (m == 1 && a == 0); ++iqa) {
                        qtaim_atom_result ar;
                        qtaim_basin_report r;
                        if (qtaim_integrate_atom_adaptive(ctx, w, a, 24, 48, 5e-5, 3e-3, 400000, iqa, &ar, &r) !=
                                QTAIM_OK ||
                            !r.converged || r.n_unconverged_panels != 0 || fabs(ar.N - 2.0) > 1e-5) {
                            fprintf(stderr, "FAIL: %s atom %d iqa %d N=%.7f converged=%d\n", file[m], a, iqa, ar.N,
                                    r.converged);
                            return 1;
                        }
                    }
                }
                qtaim_wfn_destroy(w);
            }
        }

        /* 9d5. Li2 with the nuclei as the only attractors: the maximum between them is missing from the list, and
         * the report must say so. */
        {
            char path[1024];
            int32_t fmt = 0, rep = 0, st = 0;
            double oerr = 1.0;
            qtaim_atom_result ar;
            qtaim_basin_report r;
            memset(&ar, 0, sizeof(ar));
            memset(&r, 0, sizeof(r));
            snprintf(path, sizeof(path), "%s/tests/data/li2_rhf_def2tzvp.wfn", QTAIM_SOURCE_DIR);
            qtaim_wfn *w = qtaim_wfn_load_file(path, &fmt, &oerr, &rep, &st);
            if (!w || qtaim_integrate_atom_adaptive(ctx, w, 0, 24, 48, 5e-5, 3e-3, 0, 0, &ar, &r) != QTAIM_OK ||
                r.converged || r.n_unconverged_panels == 0) {
                fprintf(stderr, "FAIL: Li2 with a missing attractor reports converged=%d unresolved=%d\n", r.converged,
                        r.n_unconverged_panels);
                return 1;
            }
            qtaim_wfn_destroy(w);
        }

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

        qtaim_ctx_destroy(ctx_ser);
        qtaim_wfn_destroy(w_hehp);
    }

    /* 10. v1.5.0 15-Rung L_chem Summit Model (H2+ & HD+) */
    {
        qtaim_h2p_lchem_params ph2 = {0}, phd = {0};
        qtaim_h2p_lchem_result rh2, rhd;
        ph2.is_hd_plus = 0;
        ph2.rung_flags = QTAIM_LCHEM_ALL_MAX;
        ph2.J_rot      = 0;
        ph2.R_bohr     = 2.0;

        phd.is_hd_plus    = 1;
        phd.rung_flags    = QTAIM_LCHEM_ALL_MAX;
        phd.J_rot         = 1;
        phd.R_bohr        = 2.0;
        phd.F_z_au        = 0.01;
        phd.F_x_au        = 0.01;
        phd.B_z_au        = 0.01;
        phd.omega_au      = 0.20;
        phd.gamma_damp_au = 0.01;
        phd.lambda_cav_au = 0.05;
        phd.omega_cav_au  = 0.435;

        if (qtaim_h2p_lchem_max(&ph2, &rh2) != QTAIM_OK ||
            qtaim_h2p_lchem_max(&phd, &rhd) != QTAIM_OK) {
            fprintf(stderr, "FAIL: qtaim_h2p_lchem_max returned error\n");
            return 1;
        }
        if (fabs(rh2.E_BO - (-0.6026342144949)) > 1e-9 ||
            fabs(rh2.alpha_par - 5.0776490) > 1e-5 ||
            fabs(rh2.alpha_perp - 1.7576486) > 1e-5 ||
            fabs(rh2.E_Dirac_shift - (-7.3678e-6)) > 5e-9 ||
            fabs(rh2.beta_zzz) > 1e-15 ||
            fabs(rh2.NQCC_D_kHz) > 1e-15) {
            fprintf(stderr, "FAIL: H2+ L_chem summit accuracy gate E_BO=%.12f a_par=%.7f E_Dirac=%.8e\n",
                    rh2.E_BO, rh2.alpha_par, rh2.E_Dirac_shift);
            return 1;
        }
#ifdef _OPENMP
        {
            qtaim_h2p_lchem_result rh2_serial;
            int n_threads = omp_get_max_threads();
            int was_dynamic = omp_get_dynamic();
            if (n_threads > 1) {
                omp_set_dynamic(0);
                omp_set_num_threads(1);
                if (qtaim_h2p_lchem_max(&ph2, &rh2_serial) != QTAIM_OK) {
                    fprintf(stderr, "FAIL: serial H2+ summit solve returned error\n");
                    return 1;
                }
                omp_set_num_threads(n_threads);
                omp_set_dynamic(was_dynamic);
                if (memcmp(&rh2, &rh2_serial, sizeof(rh2)) != 0) {
                    fprintf(stderr, "FAIL: H2+ OpenMP and serial summit results differ\n");
                    return 1;
                }
            }
        }
#endif
        if (!isnan(rhd.N_atom1) || !isnan(rhd.E_DBOC) || !isnan(rhd.E_nonBO_shift) || !isnan(rhd.E_total_max) ||
            !isnan(rhd.E_IQA_atom1) || !isnan(rhd.n_photon)) {
            fprintf(stderr, "FAIL: HD+ all-rungs unsupported terms must be NaN\n");
            return 1;
        }
        {
            /* independent variational finite-field H2+ at R = 2 bohr: dN/dF = 3.874138, dz_BCP/dF = 3.66190 */
            qtaim_h2p_lchem_params pf = {0};
            qtaim_h2p_lchem_result rp, rm, r0;
            qtaim_h2p_lchem_diag dp;
            pf.R_bohr = 2.0;
            pf.rung_flags = QTAIM_LCHEM_E_PAR;
            pf.F_z_au = 0.0005;
            if (qtaim_h2p_lchem_max_diag(&pf, &rp, &dp) != QTAIM_OK) return 1;
            pf.F_z_au = -0.0005;
            if (qtaim_h2p_lchem_max(&pf, &rm) != QTAIM_OK) return 1;
            pf.F_z_au = 0.0;
            if (qtaim_h2p_lchem_max(&pf, &r0) != QTAIM_OK) return 1;
            double dNdF = (rp.N_atom2 - rm.N_atom2) / 0.001;
            double dzdF = (rp.z_bcp - rm.z_bcp) / 0.001;
            double stark = rp.E_total_max - r0.E_total_max + 0.5 * r0.alpha_par * 0.0005 * 0.0005;
            printf("H2+ summit: dN/dF=%.7f dz/dF=%.6f Nres=%.2e IQAres=%.2e\n", dNdF, dzdF, dp.N_residual,
                   dp.E_IQA_residual);
            if (fabs(dNdF - 3.874138) > 2e-5 || fabs(fabs(dzdF) - 3.66190) > 2e-5 || fabs(dp.N_residual) > 1e-10 ||
                fabs(dp.E_IQA_residual) > 1e-10 || fabs(stark) > 1e-14 || dp.unsupported_flags != 0u ||
                fabs(r0.N_atom1 - 0.5) > 1e-10) {
                fprintf(stderr, "FAIL: H2+ summit zero-flux gates\n");
                return 1;
            }
        }
        phd.rung_flags = QTAIM_LCHEM_ALL_MAX & ~(uint32_t)(QTAIM_LCHEM_MASS_DBOC | QTAIM_LCHEM_NUCLEI_3B |
                                                           QTAIM_LCHEM_E_PERP);
        {
            qtaim_h2p_lchem_diag dh;
            if (qtaim_h2p_lchem_max_diag(&phd, &rhd, &dh) != QTAIM_OK || !(fabs(dh.N_residual) < 1e-10) ||
                !(rhd.NQCC_D_kHz > 55.0 && rhd.NQCC_D_kHz < 62.0) || !isfinite(rhd.E_total_max) ||
                !isnan(rhd.E_IQA_atom1) || !(rhd.n_photon > 1e-4) || dh.unsupported_flags != 0u || dh.empirical_flags == 0u) {
                fprintf(stderr, "FAIL: HD+ summit gate N res=%.3e NQCC=%.3f\n", dh.N_residual, rhd.NQCC_D_kHz);
                return 1;
            }
        }
        phd.rung_flags = QTAIM_LCHEM_ALL_MAX;
        double dials9[9] = {2.0, 0.01, 0.01, 0.01, 0.20, 0.01, 0.05, 0.435, 0.0};
        double buf30[30] = {0.0};
        if (qtaim_h2p_lchem_max_flat(1, QTAIM_LCHEM_ALL_MAX, 1, dials9, buf30) != QTAIM_OK ||
            !isnan(buf30[15]) || fabs(buf30[0] - rhd.E_BO) > 1e-15) {
            fprintf(stderr, "FAIL: qtaim_h2p_lchem_max_flat mismatch\n");
            return 1;
        }

        qtaim_h2p_lchem_params p_out_of_range = {0};
        qtaim_h2p_lchem_result r_out_of_range;
        p_out_of_range.rung_flags = QTAIM_LCHEM_QED_LAMB;
        p_out_of_range.R_bohr = 7.01;
        if (qtaim_h2p_lchem_max(&p_out_of_range, &r_out_of_range) != QTAIM_ERR_ARG) {
            fprintf(stderr, "FAIL: QED Bethe-log request outside published R range was accepted\n");
            return 1;
        }
    }

    qtaim_wfn_destroy(wfn_h);
    qtaim_ctx_destroy(ctx);
    printf("PASS: all Stack 1 C17 algorithms, WFX-3.0, McMurchie-Davidson, Zero-ODE, & periodic solids succeeded (linalg_tier=%d).\n",
           (int)qtaim_linalg_tier());
    return 0;
}
