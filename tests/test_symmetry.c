/*
 * test_symmetry.c -- 1.7.1 uses no molecular symmetry shortcut. QTAIM_SYM_MAXIMAL integrates every atom (and gives
 * the same numbers as QTAIM_SYM_C1), no mirror plane confines an ascent, the zero-ODE surface solver never takes
 * the mirror disk, and the crystal shortcuts need a k set that keeps the cubic group. The molecular cases are ones
 * that 1.6.0 and 1.7.0 got wrong: there a symmetry of the nuclei was accepted after the density agreed at two points
 * near their centre.
 * SPDX-License-Identifier: MIT
 */
#include "QTAIM.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define CHECK(c, ...) \
    do { if (!(c)) { fprintf(stderr, "FAIL: " __VA_ARGS__); fputc('\n', stderr); return 1; } } while (0)

static void done(const char *what)
{
    static time_t t0 = 0;
    time_t t = time(NULL);
    printf("ok: %s (%ld s)\n", what, t0 ? (long)(t - t0) : 0L);
    fflush(stdout);
    t0 = t;
}

/* overlap of two normalised s Gaussians a distance r apart */
static double s_overlap(double a, double b, double r)
{
    return pow(2.0 * sqrt(a * b) / (a + b), 1.5) * exp(-a * b / (a + b) * r * r);
}

/* both modes on one wavefunction: the numbers must be identical and every atom integrated in each */
static int both_modes(qtaim_ctx *ctx, const qtaim_wfn *w, int32_t iqa, qtaim_atom_result *sym, const char *what)
{
    int32_t nat = qtaim_wfn_natoms(w), n_sym = -1, n_c1 = -1;
    qtaim_atom_result c1[8];
    double s_sym[4], s_c1[4];
    int32_t r1 = qtaim_integrate_basins_sym(ctx, w, 12, 32, 16, iqa, QTAIM_SYM_MAXIMAL, 1, sym, &n_sym, NULL, s_sym);
    int32_t r2 = qtaim_integrate_basins_sym(ctx, w, 12, 32, 16, iqa, QTAIM_SYM_C1, 1, c1, &n_c1, NULL, s_c1);
    CHECK(r1 == QTAIM_OK || r1 == QTAIM_ERR_CONVERGE, "%s: maximal rc %d", what, (int)r1);
    CHECK(r1 == r2, "%s: rc %d (maximal) against %d (C1)", what, (int)r1, (int)r2);
    CHECK(n_sym == nat && n_c1 == nat, "%s: %d and %d of %d atoms integrated", what, (int)n_sym, (int)n_c1, (int)nat);
    CHECK(memcmp(sym, c1, (size_t)nat * sizeof(qtaim_atom_result)) == 0 && memcmp(s_sym, s_c1, sizeof(s_sym)) == 0,
          "%s: QTAIM_SYM_MAXIMAL differs from QTAIM_SYM_C1", what);
    return 0;
}

int main(void)
{
    qtaim_ctx *ctx = qtaim_ctx_create(QTAIM_EXEC_OSTHREAD, 4);
    qtaim_atom_result r[8];
    CHECK(ctx != NULL, "context");
    done("start");

    { /* two protons 20 bohr apart with the electron on the first: 1.7.0 gave N = 1, 1 */
        const double Z[2] = {1.0, 1.0}, x[6] = {0.0, 0.0, -10.0, 0.0, 0.0, 10.0}, a[2] = {0.5, 0.5};
        const double one[2] = {1.0, 1.0}, occ[1] = {1.0}, C[2] = {1.0, 0.0};
        const int32_t at[2] = {0, 1}, l[2] = {0, 0}, np[2] = {1, 1};
        qtaim_wfn *w = qtaim_wfn_create_gto(2, Z, x, 2, at, l, np, a, one, 0, 1, 1, occ, C);
        CHECK(w != NULL, "two protons");
        if (both_modes(ctx, w, 0, r, "two protons")) return 1;
        CHECK(fabs(r[0].N - 1.0) < 1e-4 && fabs(r[1].N) < 1e-4, "two protons: N = %.6f, %.6f", r[0].N, r[1].N);
        qtaim_wfn_destroy(w);
    }
    done("two protons");
    { /* polarised as by a field: a homonuclear bond orbital with unequal weights (a maximum at each nucleus) */
        const double R = 2.0, al = 1.2, ca = 0.8, cb = 0.5, S = s_overlap(al, al, R);
        const double nrm = sqrt(ca * ca + cb * cb + 2.0 * ca * cb * S);
        const double Z[2] = {1.0, 1.0}, x[6] = {0.0, 0.0, -0.5 * R, 0.0, 0.0, 0.5 * R}, a[2] = {al, al};
        const double one[2] = {1.0, 1.0}, occ[1] = {1.0}, C[2] = {ca / nrm, cb / nrm};
        const int32_t at[2] = {0, 1}, l[2] = {0, 0}, np[2] = {1, 1};
        qtaim_wfn *w = qtaim_wfn_create_gto(2, Z, x, 2, at, l, np, a, one, 0, 1, 1, occ, C);
        CHECK(w != NULL, "polarised");
        if (both_modes(ctx, w, 1, r, "polarised")) return 1;
        CHECK(r[0].N - r[1].N > 0.2 && r[1].N > 0.1, "polarised: N = %.6f, %.6f", r[0].N, r[1].N);
        qtaim_wfn_destroy(w);
    }
    done("polarised");
    { /* a symmetric bond orbital: the zero-ODE surface solver no longer takes the mirror disk (1.7.0 did, after two
       * sample points); the surface it finds is still the midplane within the collocation's accuracy */
        const double R = 2.0, al = 0.65, S = s_overlap(al, al, R), v = 1.0 / sqrt(2.0 * (1.0 + S));
        const double Z[2] = {1.0, 1.0}, x[6] = {0.0, 0.0, -0.5 * R, 0.0, 0.0, 0.5 * R}, a[2] = {al, al};
        const double one[2] = {1.0, 1.0}, occ[1] = {1.0}, C[2] = {v, v};
        const int32_t at[2] = {0, 1}, l[2] = {0, 0}, np[2] = {1, 1};
        qtaim_wfn *w = qtaim_wfn_create_gto(2, Z, x, 2, at, l, np, a, one, 0, 1, 1, occ, C);
        CHECK(w != NULL, "symmetric bond");
        qtaim_zero_ode_ias_result ias;
        CHECK(qtaim_ias_gauss_maxwell_zero_ode(ctx, w, 0, 1, 5.2, 8, 2, &ias) == QTAIM_OK, "symmetric bond: zero-ODE");
        CHECK(ias.mirror_exact == 0 && ias.n_iters >= 1, "symmetric bond: mirror disk taken (%d, %d iterations)",
              (int)ias.mirror_exact, (int)ias.n_iters);
        CHECK(fabs(ias.Q_net - 0.5) < 2e-4, "symmetric bond: zero-ODE Q = %.8f", ias.Q_net);
        printf("symmetric bond, zero-ODE by collocation: Q = %.12f (%d iterations, rms cos %.2e)\n", ias.Q_net,
               (int)ias.n_iters, ias.rms_zero_flux_cos);
        if (both_modes(ctx, w, 0, r, "symmetric bond")) return 1;
        CHECK(fabs(r[0].N - 0.5) < 2e-4 && fabs(r[1].N - 0.5) < 2e-4, "symmetric bond: N = %.6f, %.6f", r[0].N, r[1].N);
        qtaim_wfn_destroy(w);
    }
    done("symmetric bond");
    { /* core-hole-like: three electrons, a tight orbital occupied on one atom only, far from the centre */
        const double Z[2] = {2.0, 2.0}, x[6] = {0.0, 0.0, -4.0, 0.0, 0.0, 4.0};
        const double a[4] = {6.0, 0.4, 6.0, 0.4}, one[4] = {1.0, 1.0, 1.0, 1.0};
        const int32_t at[4] = {0, 0, 1, 1}, l[4] = {0, 0, 0, 0}, np[4] = {1, 1, 1, 1};
        const double S = s_overlap(6.0, 0.4, 0.0), k = sqrt(1.0 - S * S);
        /* per atom: the tight function, and the diffuse one orthogonalised to it */
        const double C[12] = {1.0, 0.0, 0.0, 0.0,  -S / k, 1.0 / k, 0.0, 0.0,  0.0, 0.0, -S / k, 1.0 / k};
        const double occ[3] = {1.0, 1.0, 1.0};
        qtaim_wfn *w = qtaim_wfn_create_gto(2, Z, x, 4, at, l, np, a, one, 0, 1, 3, occ, C);
        CHECK(w != NULL, "core hole");
        if (both_modes(ctx, w, 0, r, "core hole")) return 1;
        CHECK(r[0].N - r[1].N > 0.9, "core hole: N = %.6f, %.6f", r[0].N, r[1].N);
        qtaim_wfn_destroy(w);
    }
    done("core hole");
    { /* four centres with a false mirror x = 0 (review of the box search): atoms 2 and 3 have occupations 2 and 0.6
       * in unnormalised s functions; 1.7.0 gave 11.370 and 3.107 with equal charges and 11.424 and 3.053 when the
       * charges differed by 1e-6, which hid the plane. Now the charge must not matter. */
        double N_eq[2], N_split[2];
        for (int pass = 0; pass < 2; ++pass) {
            const double Z[4] = {2.0, 2.0, 2.0, pass ? 2.000001 : 2.0};
            const double x[12] = {-1.2, 0.0, 0.0, 1.2, 0.0, 0.0, -1.2, 14.0, 0.0, 1.2, 14.0, 0.0};
            const double occ[4] = {2.0, 2.0, 2.0, 0.6}, a[4] = {0.5, 0.5, 0.5, 0.5}, co[4] = {1.0, 1.0, 1.0, 1.0};
            const int32_t sa[4] = {0, 1, 2, 3}, sl[4] = {0, 0, 0, 0}, sn[4] = {1, 1, 1, 1};
            double C[16] = {0.0};
            for (int i = 0; i < 4; ++i) C[5 * i] = 1.0;
            qtaim_wfn *w = qtaim_wfn_create_gto(4, Z, x, 4, sa, sl, sn, a, co, 1, 0, 4, occ, C);
            CHECK(w != NULL, "four centres");
            for (int k = 0; k < 2; ++k) {
                qtaim_basin_report rep;
                qtaim_atom_result ar;
                int32_t rc = qtaim_integrate_atom_adaptive(ctx, w, 2 + k, 16, 32, 1e-3, 1e-1, 6000, 0, &ar, &rep);
                CHECK(rc == QTAIM_OK, "four centres: atom %d rc %d", 2 + k, (int)rc);
                (pass ? N_split : N_eq)[k] = ar.N;
            }
            qtaim_wfn_destroy(w);
        }
        CHECK(fabs(N_eq[0] - N_split[0]) < 2e-3 && fabs(N_eq[1] - N_split[1]) < 2e-3,
              "four centres: N = %.5f, %.5f with equal charges, %.5f, %.5f with split ones", N_eq[0], N_eq[1],
              N_split[0], N_split[1]);
        CHECK(N_eq[1] < 3.08, "four centres: N(atom 3) = %.5f, the false mirror's value is 3.107", N_eq[1]);
    }
    done("four centres");
    { /* two H2 molecules 30 bohr apart with unequal basis sets on the two atoms of each: the nuclei have D2h
       * symmetry, the density does not have the mirror that exchanges the atoms of a molecule */
        const double Z[4] = {1.0, 1.0, 1.0, 1.0};
        const double x[12] = {-15.0, 0.0, -0.7, -15.0, 0.0, 0.7, 15.0, 0.0, -0.7, 15.0, 0.0, 0.7};
        const int32_t at[6] = {0, 0, 1, 2, 2, 3}, l[6] = {0, 0, 0, 0, 0, 0}, np[6] = {1, 1, 1, 1, 1, 1};
        const double a[6] = {4.0, 1.0, 2.5, 4.0, 1.0, 2.5}, one[6] = {1.0, 1.0, 1.0, 1.0, 1.0, 1.0};
        const double c[3] = {0.25, 0.45, 0.55};
        const double S01 = s_overlap(4.0, 1.0, 0.0), S02 = s_overlap(4.0, 2.5, 1.4), S12 = s_overlap(1.0, 2.5, 1.4);
        const double nrm = sqrt(c[0] * c[0] + c[1] * c[1] + c[2] * c[2] +
                                2.0 * (c[0] * c[1] * S01 + c[0] * c[2] * S02 + c[1] * c[2] * S12));
        double C[12] = {0.0};
        for (int k = 0; k < 3; ++k) {
            C[k] = c[k] / nrm;
            C[6 + 3 + k] = c[k] / nrm;
        }
        const double occ[2] = {2.0, 2.0};
        qtaim_wfn *w = qtaim_wfn_create_gto(4, Z, x, 6, at, l, np, a, one, 0, 1, 2, occ, C);
        CHECK(w != NULL, "two H2");
        if (both_modes(ctx, w, 0, r, "two H2")) return 1;
        CHECK(fabs(r[0].N - r[1].N) > 0.01, "two H2: atoms of one molecule equal, N = %.6f, %.6f", r[0].N, r[1].N);
        /* the two molecules are images of each other: integrated separately, they agree */
        CHECK(fabs(r[0].N - r[2].N) < 2e-4 && fabs(r[1].N - r[3].N) < 2e-4, "two H2: molecules differ: %.6f %.6f %.6f %.6f",
              r[0].N, r[1].N, r[2].N, r[3].N);
        qtaim_wfn_destroy(w);
    }
    done("two H2");
    { /* crystals: the octants and the torus topology need the cubic group, which an even rock-salt grid breaks */
        double mx[16], c1[16], sm[3], sc[3];
        int32_t nbrc[4], euler;
        qtaim_crystal *cr = qtaim_crystal_create_rocksalt_lih(7.716, 4);
        CHECK(cr != NULL, "crystal");
        CHECK(qtaim_crystal_integrate_cell_flat(ctx, cr, 12, 20, 20, QTAIM_SYM_MAXIMAL, mx, sm) == QTAIM_OK, "max");
        CHECK(qtaim_crystal_integrate_cell_flat(ctx, cr, 12, 20, 20, QTAIM_SYM_C1, c1, sc) == QTAIM_OK, "c1");
        CHECK(memcmp(mx, c1, 7 * sizeof(double)) == 0 && memcmp(mx + 8, c1 + 8, 7 * sizeof(double)) == 0,
              "even grid: QTAIM_SYM_MAXIMAL is not integrated as QTAIM_SYM_C1");
        CHECK(isnan(mx[7]) && isnan(mx[15]), "even grid: a bond point is reported");
        CHECK(qtaim_crystal_torus_topology(cr, nbrc, &euler) == QTAIM_ERR_UNSUPPORTED, "even grid: topology");
        qtaim_crystal_destroy(cr);
        cr = qtaim_crystal_create_rocksalt_lih(7.716, 3);
        CHECK(cr != NULL && qtaim_crystal_torus_topology(cr, nbrc, &euler) == QTAIM_OK && euler == 0,
              "odd grid: topology");
        CHECK(qtaim_crystal_integrate_cell_flat(ctx, cr, 12, 20, 20, QTAIM_SYM_MAXIMAL, mx, sm) == QTAIM_OK, "max");
        CHECK(qtaim_crystal_integrate_cell_flat(ctx, cr, 12, 20, 20, QTAIM_SYM_C1, c1, sc) == QTAIM_OK, "c1");
        CHECK(!isnan(mx[7]) && fabs(mx[1] - c1[1]) < 1.5e-2 && fabs(mx[9] - c1[9]) < 1.5e-2, "odd grid: octants");
        qtaim_crystal_destroy(cr);
        cr = qtaim_crystal_create_bcc_li(6.597, 4);
        CHECK(cr != NULL && qtaim_crystal_torus_topology(cr, nbrc, &euler) == QTAIM_OK, "BCC even grid: cubic");
        qtaim_crystal_destroy(cr);
    }
    done("crystals");
    qtaim_ctx_destroy(ctx);
    printf("PASS: no symmetry shortcut\n");
    return 0;
}
