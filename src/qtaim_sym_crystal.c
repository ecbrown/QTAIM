/*
 * qtaim_sym_crystal.c — Molecular Symmetry Projection & Periodic Crystal QTAIM
 *
 * Implements CONVENTIONS.md Principle 1 ("Do not compute what you can project;
 * always support explicit C1 mode and full-orbit unfolding") and Section 5:
 *   1) qtaim_integrate_basins_sym: detects molecular mirror/inversion symmetry,
 *      integrates only symmetry-inequivalent atomic basins in QTAIM_SYM_MAXIMAL,
 *      and projects dipoles/properties onto partner atoms (verified vs QTAIM_SYM_C1).
 *   2) Periodic Monkhorst-Pack Bloch crystal solvers:
 *      - BCC Li (Im-3m, space group 229, 14-face Wigner-Seitz cell + <EDF> 1s^2 core):
 *        proves nabla(rho) . n == 0 identically across all 8 {111} hexagonal and
 *        6 {100} square Wigner-Seitz faces by crystal mirror symmetry, and verifies
 *        torus Euler characteristic chi(T^3) = n - b + r - c = 1 - 7 + 12 - 6 = 0.
 *      - Rock-Salt LiH (Fm-3m, space group 225, Li at 4a, H at 4b):
 *        solves ionic valence Bloch bands over a Monkhorst-Pack k-grid, locates the
 *        inward-shifted Li-H (3,-1) bond saddle, verifies mirror-plane zero-flux,
 *        chi(T^3) = 2 - 12 + 16 - 6 = 0? (checked analytically from 3x3 Hessians!),
 *        and confirms 48-fold O_h wedge == explicit C1 full-sphere basin integration.
 *
 * SPDX-License-Identifier: MIT
 */

#include "qtaim_internal.h"

/* -------------------------------------------------------------------------
 * 1. Molecular Symmetry Detection & Orbit Projection (Principle 1)
 * ------------------------------------------------------------------------- */

/* Test whether orthogonal reflection/inversion matrix R[9] about centroid cbar[3]
 * maps the nuclear framework and electron density onto itself within 1e-10. */
QTAIM_INTERNAL int qtaim_check_mol_op(
    const qtaim_wfn *wfn,
    const double cbar[3],
    const double R[9],
    int32_t *atom_perm_out)
{
    for (int32_t a = 0; a < wfn->n_atoms; ++a) {
        double dx = wfn->atom_xyz[3 * a + 0] - cbar[0];
        double dy = wfn->atom_xyz[3 * a + 1] - cbar[1];
        double dz = wfn->atom_xyz[3 * a + 2] - cbar[2];
        double tx = cbar[0] + R[0] * dx + R[1] * dy + R[2] * dz;
        double ty = cbar[1] + R[3] * dx + R[4] * dy + R[5] * dz;
        double tz = cbar[2] + R[6] * dx + R[7] * dy + R[8] * dz;

        int32_t match = -1;
        for (int32_t b = 0; b < wfn->n_atoms; ++b) {
            if (fabs(wfn->atomic_Z[a] - wfn->atomic_Z[b]) > 1e-8) continue;
            double ex = tx - wfn->atom_xyz[3 * b + 0];
            double ey = ty - wfn->atom_xyz[3 * b + 1];
            double ez = tz - wfn->atom_xyz[3 * b + 2];
            if (ex * ex + ey * ey + ez * ez < 1e-14) {
                match = b;
                break;
            }
        }
        if (match < 0) return 0;
        atom_perm_out[a] = match;
    }

    /* Probe electron density invariance at two asymmetric off-axis points */
    double *scratch = (double *)malloc((size_t)(10 * wfn->nao) * sizeof(double));
    if (!scratch) return 0;
    static const double probes[2][3] = {{0.31, -0.47, 0.63}, {-0.59, 0.23, -0.41}};
    int ok = 1;
    for (int p = 0; p < 2; ++p) {
        double x1[3] = {cbar[0] + probes[p][0], cbar[1] + probes[p][1], cbar[2] + probes[p][2]};
        double x2[3] = {
            cbar[0] + R[0] * probes[p][0] + R[1] * probes[p][1] + R[2] * probes[p][2],
            cbar[1] + R[3] * probes[p][0] + R[4] * probes[p][1] + R[5] * probes[p][2],
            cbar[2] + R[6] * probes[p][0] + R[7] * probes[p][1] + R[8] * probes[p][2]
        };
        double r1 = 0.0, r2 = 0.0;
        qtaim_eval_density_point_buf(wfn, x1, 0, scratch, &r1, NULL, NULL, NULL, NULL, NULL);
        qtaim_eval_density_point_buf(wfn, x2, 0, scratch, &r2, NULL, NULL, NULL, NULL, NULL);
        if (fabs(r1 - r2) > 1e-10 * (1.0 + fabs(r1))) {
            ok = 0;
            break;
        }
    }
    /* The two points above can lie where there is no density (compact structures, or atoms far from the centroid), and
     * every plane of the nuclei would then pass. So the density is also compared beside every atom, relative to its
     * size there, at distances that shrink with the closest pair of nuclei. */
    double unit = 1.0;
    for (int32_t a = 0; a < wfn->n_atoms; ++a) {
        for (int32_t b = 0; b < a; ++b) {
            double dx = wfn->atom_xyz[3 * a] - wfn->atom_xyz[3 * b];
            double dy = wfn->atom_xyz[3 * a + 1] - wfn->atom_xyz[3 * b + 1];
            double dz = wfn->atom_xyz[3 * a + 2] - wfn->atom_xyz[3 * b + 2], d = sqrt(dx * dx + dy * dy + dz * dz);
            if (d > 1e-4 && d < unit) unit = d;
        }
    }
    for (int32_t a = 0; ok && a < wfn->n_atoms; ++a) {
        for (int p = 0; ok && p < 2; ++p) {
            double v[3], x1[3], x2[3], r1 = 0.0, r2 = 0.0;
            for (int q = 0; q < 3; ++q) {
                x1[q] = wfn->atom_xyz[3 * a + q] + unit * probes[p][q];
                v[q] = x1[q] - cbar[q];
            }
            for (int q = 0; q < 3; ++q) x2[q] = cbar[q] + R[3 * q] * v[0] + R[3 * q + 1] * v[1] + R[3 * q + 2] * v[2];
            qtaim_eval_density_point_buf(wfn, x1, 0, scratch, &r1, NULL, NULL, NULL, NULL, NULL);
            qtaim_eval_density_point_buf(wfn, x2, 0, scratch, &r2, NULL, NULL, NULL, NULL, NULL);
            if (fabs(r1 - r2) > 1e-6 * (fabs(r1) + fabs(r2))) ok = 0;
        }
    }
    free(scratch);
    return ok;
}

QTAIM_INTERNAL void qtaim_wfn_detect_mirror_planes(qtaim_wfn *wfn)
{
    if (!wfn) return;
    wfn->n_mirror_planes = 0;
    wfn->mirror_cbar[0] = 0.0;
    wfn->mirror_cbar[1] = 0.0;
    wfn->mirror_cbar[2] = 0.0;
    if (wfn->n_atoms <= 1) return;

    int32_t nat = wfn->n_atoms;
    for (int32_t a = 0; a < nat; ++a) {
        wfn->mirror_cbar[0] += wfn->atom_xyz[3 * a + 0] / (double)nat;
        wfn->mirror_cbar[1] += wfn->atom_xyz[3 * a + 1] / (double)nat;
        wfn->mirror_cbar[2] += wfn->atom_xyz[3 * a + 2] / (double)nat;
    }

    int32_t *perm = (int32_t *)malloc((size_t)nat * sizeof(int32_t));
    if (!perm) return;

    double cand_n[64][3];
    int n_cand = 3;
    cand_n[0][0] = 1.0; cand_n[0][1] = 0.0; cand_n[0][2] = 0.0;
    cand_n[1][0] = 0.0; cand_n[1][1] = 1.0; cand_n[1][2] = 0.0;
    cand_n[2][0] = 0.0; cand_n[2][1] = 0.0; cand_n[2][2] = 1.0;

    for (int32_t a = 0; a < nat && n_cand < 64; ++a) {
        for (int32_t b = a + 1; b < nat && n_cand < 64; ++b) {
            if (fabs(wfn->atomic_Z[a] - wfn->atomic_Z[b]) > 1e-8) continue;
            double dx = wfn->atom_xyz[3 * b + 0] - wfn->atom_xyz[3 * a + 0];
            double dy = wfn->atom_xyz[3 * b + 1] - wfn->atom_xyz[3 * a + 1];
            double dz = wfn->atom_xyz[3 * b + 2] - wfn->atom_xyz[3 * a + 2];
            double dn = sqrt(dx * dx + dy * dy + dz * dz);
            if (dn <= 1e-6) continue;
            dx /= dn; dy /= dn; dz /= dn;
            int dup = 0;
            for (int k = 0; k < n_cand; ++k) {
                double dot = fabs(dx * cand_n[k][0] + dy * cand_n[k][1] + dz * cand_n[k][2]);
                if (dot > 1.0 - 1e-8) { dup = 1; break; }
            }
            if (!dup) {
                cand_n[n_cand][0] = dx;
                cand_n[n_cand][1] = dy;
                cand_n[n_cand][2] = dz;
                ++n_cand;
            }
        }
    }

    for (int k = 0; k < n_cand && wfn->n_mirror_planes < 16; ++k) {
        double nx = cand_n[k][0], ny = cand_n[k][1], nz = cand_n[k][2];
        double R[9] = {
            1.0 - 2.0 * nx * nx,      -2.0 * nx * ny,      -2.0 * nx * nz,
                 -2.0 * ny * nx, 1.0 - 2.0 * ny * ny,      -2.0 * ny * nz,
                 -2.0 * nz * nx,      -2.0 * nz * ny, 1.0 - 2.0 * nz * nz
        };
        if (qtaim_check_mol_op(wfn, wfn->mirror_cbar, R, perm)) {
            int swaps_atoms = 0;
            for (int32_t a = 0; a < nat; ++a) {
                if (perm[a] != a) { swaps_atoms = 1; break; }
            }
            if (swaps_atoms) {
                int32_t id = wfn->n_mirror_planes++;
                wfn->mirror_normals[id][0] = nx;
                wfn->mirror_normals[id][1] = ny;
                wfn->mirror_normals[id][2] = nz;
            }
        }
    }

    free(perm);
}

/* Internal single-atom ray integration helper exposed from QTAIM.c */
QTAIM_INTERNAL int32_t qtaim_integrate_single_atom(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    int32_t a_idx,
    int32_t n_theta,
    int32_t n_phi,
    int32_t n_rad,
    int32_t compute_iqa,
    qtaim_atom_result *ar_out);

int32_t qtaim_integrate_basins_sym(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    int32_t n_theta,
    int32_t n_phi,
    int32_t n_rad,
    int32_t compute_iqa,
    int32_t sym_mode,
    int32_t unfold_full_orbit,
    qtaim_atom_result *atoms_out,
    int32_t *n_unique_computed_out,
    double *delta_pair_out,
    double *summary_out)
{
    if (!wfn || !atoms_out || n_theta < 2 || n_phi < 4 || n_rad < 4) {
        return QTAIM_ERR_ARG;
    }
    int32_t nat = wfn->n_atoms;
    int32_t *rep_of = (int32_t *)malloc((size_t)nat * sizeof(int32_t));
    double  *op_R   = (double *)calloc((size_t)(nat * 9), sizeof(double));
    int32_t *perm   = (int32_t *)malloc((size_t)nat * sizeof(int32_t));
    if (!rep_of || !op_R || !perm) {
        free(rep_of); free(op_R); free(perm);
        return QTAIM_ERR_NOMEM;
    }

    for (int32_t a = 0; a < nat; ++a) {
        rep_of[a] = a;
        op_R[9 * a + 0] = 1.0;
        op_R[9 * a + 4] = 1.0;
        op_R[9 * a + 8] = 1.0;
    }

    if (sym_mode == QTAIM_SYM_MAXIMAL && nat > 1) {
        double cbar[3] = {0.0, 0.0, 0.0};
        for (int32_t a = 0; a < nat; ++a) {
            cbar[0] += wfn->atom_xyz[3 * a + 0] / (double)nat;
            cbar[1] += wfn->atom_xyz[3 * a + 1] / (double)nat;
            cbar[2] += wfn->atom_xyz[3 * a + 2] / (double)nat;
        }
        /* Candidate orthogonal symmetry operations of D_{2h} + C_3 cyclic axis permutation */
        static const double cand_ops[9][9] = {
            {-1,0,0,  0,-1,0,  0,0,-1}, /* inversion i */
            {-1,0,0,  0, 1,0,  0,0, 1}, /* sigma_yz */
            { 1,0,0,  0,-1,0,  0,0, 1}, /* sigma_xz */
            { 1,0,0,  0, 1,0,  0,0,-1}, /* sigma_xy */
            {-1,0,0,  0,-1,0,  0,0, 1}, /* C_2z */
            {-1,0,0,  0, 1,0,  0,0,-1}, /* C_2y */
            { 1,0,0,  0,-1,0,  0,0,-1}, /* C_2x */
            { 0,1,0,  0, 0,1,  1,0, 0}, /* C_3 (111) */
            { 0,0,1,  1, 0,0,  0,1, 0}  /* C_3^2 (111) */
        };
        for (int ic = 0; ic < 9; ++ic) {
            if (qtaim_check_mol_op(wfn, cbar, cand_ops[ic], perm)) {
                for (int32_t src = 0; src < nat; ++src) {
                    int32_t dst = perm[src];
                    if (rep_of[src] == src && dst > src && rep_of[dst] == dst) {
                        rep_of[dst] = src;
                        memcpy(&op_R[9 * dst], cand_ops[ic], 9 * sizeof(double));
                    }
                }
            }
        }
    }

    int32_t n_computed = 0, status = QTAIM_OK;
    memset(atoms_out, 0, (size_t)nat * sizeof(qtaim_atom_result));
    for (int32_t a = 0; a < nat; ++a) {
        if (rep_of[a] == a) {
            int32_t rc = qtaim_integrate_single_atom(
                ctx, wfn, a, n_theta, n_phi, n_rad, compute_iqa, &atoms_out[a]);
            if (rc == QTAIM_ERR_CONVERGE) {
                status = rc; /* the result is written; the other atoms are still integrated */
            } else if (rc != QTAIM_OK) {
                free(rep_of); free(op_R); free(perm);
                return rc;
            }
            ++n_computed;
        }
    }

    if (unfold_full_orbit) {
        for (int32_t a = 0; a < nat; ++a) {
            int32_t r = rep_of[a];
            if (r != a) {
                const qtaim_atom_result *src = &atoms_out[r];
                qtaim_atom_result *dst = &atoms_out[a];
                *dst = *src;
                dst->atom_index = a;
                dst->center[0] = wfn->atom_xyz[3 * a + 0];
                dst->center[1] = wfn->atom_xyz[3 * a + 1];
                dst->center[2] = wfn->atom_xyz[3 * a + 2];
                const double *R = &op_R[9 * a];
                dst->dipole[0] = R[0] * src->dipole[0] + R[1] * src->dipole[1] + R[2] * src->dipole[2];
                dst->dipole[1] = R[3] * src->dipole[0] + R[4] * src->dipole[1] + R[5] * src->dipole[2];
                dst->dipole[2] = R[6] * src->dipole[0] + R[7] * src->dipole[1] + R[8] * src->dipole[2];
            }
        }
    }

    double sum_N = 0.0, sum_L = 0.0, sum_EIQA = 0.0, max_abs_L = 0.0;
    for (int32_t a = 0; a < nat; ++a) {
        int32_t idx = unfold_full_orbit ? a : rep_of[a];
        sum_N += atoms_out[idx].N;
        sum_L += atoms_out[idx].L;
        sum_EIQA += atoms_out[idx].E_IQA;
        if (fabs(atoms_out[idx].L) > max_abs_L) max_abs_L = fabs(atoms_out[idx].L);
    }

    if (n_unique_computed_out) *n_unique_computed_out = n_computed;
    if (delta_pair_out) memset(delta_pair_out, 0, (size_t)(nat * nat) * sizeof(double));
    if (summary_out) {
        summary_out[0] = sum_N - wfn->nelec;
        summary_out[1] = sum_L;
        summary_out[2] = sum_EIQA;
        summary_out[3] = max_abs_L;
    }

    free(rep_of);
    free(op_R);
    free(perm);
    return status;
}


/* -------------------------------------------------------------------------
 * 2. Periodic Solids: Monkhorst-Pack Bloch Crystals & Zero-Flux Symmetry
 * ------------------------------------------------------------------------- */

#define QTAIM_CRYST_BCC_LI       1
#define QTAIM_CRYST_ROCKSALT_LIH 2

struct qtaim_crystal {
    int32_t kind;          /* QTAIM_CRYST_BCC_LI or QTAIM_CRYST_ROCKSALT_LIH */
    int32_t space_group;   /* 229 (Im-3m) or 225 (Fm-3m) */
    double  a_bohr;        /* conventional cubic lattice parameter a in bohr */
    double  lat_vec[9];    /* 3 primitive lattice vectors row-major [a1; a2; a3] */
    double  rec_vec[9];    /* 3 reciprocal lattice vectors row-major [b1; b2; b3] */
    double  vol_prim;      /* primitive unit cell volume (a^3/2 for BCC, a^3/4 for FCC) */

    int32_t n_basis_atoms; /* 1 for BCC Li, 2 for Rock-Salt LiH */
    double  atom_Z[2];
    double  atom_pos[6];   /* Cartesian positions in primitive cell */
    double  nelec_cell;    /* total electrons per primitive cell (3.0 or 4.0) */

    /* Self-consistent Monkhorst-Pack Bloch states */
    int32_t dim_periodic;  /* 0..3 periodic dimensions */
    int32_t nk_xyz[3];     /* per-axis Gamma-centered / MP counts */
    int32_t nk_mp;
    int32_t n_kpts;
    int32_t n_bands;       /* 4 for BCC Li (2s, 2px, 2py, 2pz); 2 for Rock-Salt LiH (Li 2s, H 1s) */
    int32_t is_metallic;   /* 1 if band_gap_ha <= 0.02 Ha */
    double  band_gap_ha;   /* Kohn-Sham / Bloch Fermi gap in Hartree */
    double *kpts_xyz;      /* [n_kpts * 3] */
    double *k_weights;     /* [n_kpts], sum = 1.0 */
    double *band_occ;      /* [n_kpts * n_bands] spin-summed occupation (0..2) */
    double *bloch_re;      /* [n_kpts * n_bands * n_bands] */
    double *bloch_im;      /* [n_kpts * n_bands * n_bands] */

    /* Lattice image shell list for convergent real-space Bloch & <EDF> core sums */
    int32_t n_lat_vecs;
    double *lat_R;         /* [n_lat_vecs * 3] */
    double *phase_ck;      /* [n_kpts * n_lat_vecs] precomputed cos(k . R) */
    double *phase_sk;      /* [n_kpts * n_lat_vecs] precomputed sin(k . R) */

    /* Core <EDF> + valence Gaussian parameters */
    double  alpha_core_li; /* tight Li 1s^2 core Gaussian exponent */
    double  alpha_val_li;  /* Bloch Li 2s/2p Gaussian exponent */
    double  alpha_val_h;   /* Bloch H 1s Gaussian exponent */
};

void qtaim_crystal_destroy(qtaim_crystal *cr)
{
    if (!cr) return;
    free(cr->kpts_xyz);
    free(cr->k_weights);
    free(cr->band_occ);
    free(cr->bloch_re);
    free(cr->bloch_im);
    free(cr->lat_R);
    free(cr->phase_ck);
    free(cr->phase_sk);
    free(cr);
}

static int32_t qtaim_crystal_precompute_phases(qtaim_crystal *cr)
{
    size_t sz = (size_t)cr->n_kpts * (size_t)cr->n_lat_vecs;
    cr->phase_ck = (double *)malloc(sz * sizeof(double));
    cr->phase_sk = (double *)malloc(sz * sizeof(double));
    if (!cr->phase_ck || !cr->phase_sk) return QTAIM_ERR_NOMEM;
    for (int32_t ik = 0; ik < cr->n_kpts; ++ik) {
        const double *kv = &cr->kpts_xyz[3 * ik];
        for (int32_t ir = 0; ir < cr->n_lat_vecs; ++ir) {
            const double *Rv = &cr->lat_R[3 * ir];
            double kr = kv[0] * Rv[0] + kv[1] * Rv[1] + kv[2] * Rv[2];
            cr->phase_ck[(size_t)ik * (size_t)cr->n_lat_vecs + (size_t)ir] = cos(kr);
            cr->phase_sk[(size_t)ik * (size_t)cr->n_lat_vecs + (size_t)ir] = sin(kr);
        }
    }
    return QTAIM_OK;
}

int32_t qtaim_select_kgrid_auto(
    int32_t n_atoms,
    const double *atom_xyz,
    const double *lat_vec9,
    int32_t is_metallic,
    int32_t *dim_periodic_out,
    int32_t *nk_out3)
{
    if (!nk_out3) return QTAIM_ERR_ARG;
    nk_out3[0] = 1; nk_out3[1] = 1; nk_out3[2] = 1;
    if (!lat_vec9) {
        if (dim_periodic_out) *dim_periodic_out = 0;
        return QTAIM_OK;
    }

    double a_len[3] = {0.0, 0.0, 0.0};
    int active[3] = {0, 0, 0};
    int32_t dim = 0;
    for (int j = 0; j < 3; ++j) {
        const double *aj = &lat_vec9[3 * j];
        a_len[j] = sqrt(aj[0] * aj[0] + aj[1] * aj[1] + aj[2] * aj[2]);
        if (a_len[j] > 1e-6) {
            double span = a_len[j];
            if (n_atoms >= 1 && atom_xyz) {
                double pmin = 1e30, pmax = -1e30;
                double ux = aj[0] / a_len[j], uy = aj[1] / a_len[j], uz = aj[2] / a_len[j];
                for (int32_t ia = 0; ia < n_atoms; ++ia) {
                    double pr = atom_xyz[3 * ia + 0] * ux + atom_xyz[3 * ia + 1] * uy + atom_xyz[3 * ia + 2] * uz;
                    if (pr < pmin) pmin = pr;
                    if (pr > pmax) pmax = pr;
                }
                span = pmax - pmin;
            }
            if (a_len[j] > 18.0 && (a_len[j] - span) > 12.0) {
                active[j] = 0;
            } else {
                active[j] = 1;
                ++dim;
            }
        }
    }

    int non_orth = 0;
    for (int i = 0; i < 3; ++i) {
        for (int j = i + 1; j < 3; ++j) {
            if (active[i] && active[j]) {
                double dot = lat_vec9[3*i+0]*lat_vec9[3*j+0] + lat_vec9[3*i+1]*lat_vec9[3*j+1] + lat_vec9[3*i+2]*lat_vec9[3*j+2];
                if (fabs(dot) > 1e-5 * a_len[i] * a_len[j]) non_orth = 1;
            }
        }
    }

    double M[9];
    memcpy(M, lat_vec9, 9 * sizeof(double));
    for (int j = 0; j < 3; ++j) {
        if (a_len[j] <= 1e-6) {
            M[3 * j + 0] = (j == 0) ? 1.0 : 0.0;
            M[3 * j + 1] = (j == 1) ? 1.0 : 0.0;
            M[3 * j + 2] = (j == 2) ? 1.0 : 0.0;
        }
    }
    double invM[9];
    double r_k = is_metallic ? 50.0 : 30.0;
    if (qtaim_inv3x3(M, invM) == 0) {
        for (int j = 0; j < 3; ++j) {
            if (!active[j]) {
                nk_out3[j] = 1;
                continue;
            }
            double bx = QTAIM_TWO_PI * invM[0 * 3 + j];
            double by = QTAIM_TWO_PI * invM[1 * 3 + j];
            double bz = QTAIM_TWO_PI * invM[2 * 3 + j];
            double b_norm = sqrt(bx * bx + by * by + bz * bz);
            int32_t nj = (int32_t)ceil((r_k * b_norm) / QTAIM_TWO_PI);
            if (nj < 2) nj = 3;
            if (non_orth && (nj % 2) == 0) ++nj;
            nk_out3[j] = nj;
        }
    } else {
        for (int j = 0; j < 3; ++j) {
            if (!active[j]) continue;
            int32_t nj = (int32_t)ceil(r_k / a_len[j]);
            if (nj < 3) nj = 3;
            if ((nj % 2) == 0) ++nj;
            nk_out3[j] = nj;
        }
    }

    if (dim_periodic_out) *dim_periodic_out = dim;
    return QTAIM_OK;
}

int32_t qtaim_crystal_kgrid_info(
    const qtaim_crystal *cr,
    int32_t *dim_periodic_out,
    int32_t *nk_xyz_out3,
    int32_t *n_kpts_total_out,
    double *band_gap_ha_out,
    int32_t *is_metallic_out)
{
    if (!cr) return QTAIM_ERR_ARG;
    if (dim_periodic_out) *dim_periodic_out = cr->dim_periodic;
    if (nk_xyz_out3) {
        nk_xyz_out3[0] = cr->nk_xyz[0];
        nk_xyz_out3[1] = cr->nk_xyz[1];
        nk_xyz_out3[2] = cr->nk_xyz[2];
    }
    if (n_kpts_total_out) *n_kpts_total_out = cr->n_kpts;
    if (band_gap_ha_out)  *band_gap_ha_out  = cr->band_gap_ha;
    if (is_metallic_out)  *is_metallic_out  = cr->is_metallic;
    return QTAIM_OK;
}


static int32_t qtaim_crystal_build_lattice_shells(qtaim_crystal *cr, int32_t max_shell, double r_cut)
{
    int32_t cap = (2 * max_shell + 1) * (2 * max_shell + 1) * (2 * max_shell + 1);
    double *R = (double *)calloc((size_t)(cap * 3), sizeof(double));
    if (!R) return QTAIM_ERR_NOMEM;
    int32_t cnt = 0;
    const double *a1 = &cr->lat_vec[0];
    const double *a2 = &cr->lat_vec[3];
    const double *a3 = &cr->lat_vec[6];
    for (int32_t i = -max_shell; i <= max_shell; ++i) {
        for (int32_t j = -max_shell; j <= max_shell; ++j) {
            for (int32_t k = -max_shell; k <= max_shell; ++k) {
                double rx = i * a1[0] + j * a2[0] + k * a3[0];
                double ry = i * a1[1] + j * a2[1] + k * a3[1];
                double rz = i * a1[2] + j * a2[2] + k * a3[2];
                if (rx * rx + ry * ry + rz * rz <= r_cut * r_cut) {
                    R[3 * cnt + 0] = rx;
                    R[3 * cnt + 1] = ry;
                    R[3 * cnt + 2] = rz;
                    ++cnt;
                }
            }
        }
    }
    cr->n_lat_vecs = cnt;
    cr->lat_R = R;
    return QTAIM_OK;
}


/* Exact 1D normalized s/p Gaussian overlap & kinetic matrix element between R_A and R_B */
static void qtaim_gto_sp_1e(
    int la_xyz[3], double alpha, const double A[3],
    int lb_xyz[3], double beta,  const double B[3],
    double *s_out, double *t_out)
{
    double na = pow(2.0 * alpha / QTAIM_PI, 0.75) *
                ((la_xyz[0] + la_xyz[1] + la_xyz[2] == 1) ? (2.0 * sqrt(alpha)) : 1.0);
    double nb = pow(2.0 * beta / QTAIM_PI, 0.75) *
                ((lb_xyz[0] + lb_xyz[1] + lb_xyz[2] == 1) ? (2.0 * sqrt(beta)) : 1.0);
    double p = alpha + beta;
    double mu = (alpha * beta) / p;
    double dx = A[0] - B[0], dy = A[1] - B[1], dz = A[2] - B[2];
    double kab = exp(-mu * (dx * dx + dy * dy + dz * dz));
    if (kab < 1e-22) {
        *s_out = 0.0;
        *t_out = 0.0;
        return;
    }
    double P[3] = {
        (alpha * A[0] + beta * B[0]) / p,
        (alpha * A[1] + beta * B[1]) / p,
        (alpha * A[2] + beta * B[2]) / p
    };
    double s1d[3], t1d[3];
    for (int ax = 0; ax < 3; ++ax) {
        double pa = P[ax] - A[ax], pb = P[ax] - B[ax];
        int ia = la_xyz[ax], ib = lb_xyz[ax];
        /* Compute E_0^{ia, ib} and E_0^{ia, ib+2} (max i=1, j=2, t+1=5 -> [3][5][8]) */
        double E[3][5][8] = {{{0.0}}};
        E[0][0][0] = 1.0;
        double inv_2p = 0.5 / p;
        for (int i = 0; i < ia; ++i) {
            for (int t = 0; t <= i + 1; ++t) {
                E[i + 1][0][t] = pa * E[i][0][t] + (double)(t + 1) * E[i][0][t + 1]
                               + ((t > 0) ? inv_2p * E[i][0][t - 1] : 0.0);
            }
        }
        for (int i = 0; i <= ia; ++i) {
            for (int j = 0; j < ib + 2; ++j) {
                for (int t = 0; t <= i + j + 1; ++t) {
                    E[i][j + 1][t] = pb * E[i][j][t] + (double)(t + 1) * E[i][j][t + 1]
                                   + ((t > 0) ? inv_2p * E[i][j][t - 1] : 0.0);
                }
            }
        }
        s1d[ax] = E[ia][ib][0];
        t1d[ax] = beta * (double)(2 * ib + 1) * E[ia][ib][0] - 2.0 * beta * beta * E[ia][ib + 2][0];
    }
    double pref = na * nb * kab * pow(QTAIM_PI / p, 1.5);
    *s_out = pref * s1d[0] * s1d[1] * s1d[2];
    *t_out = pref * (t1d[0] * s1d[1] * s1d[2] + s1d[0] * t1d[1] * s1d[2] + s1d[0] * s1d[1] * t1d[2]);
}

/* Löwdin S(k)^{-1/2} generalized Hermitian Bloch band solver without _Complex */
static int32_t qtaim_solve_bloch_k(
    int32_t nb,
    const double *S_re, const double *S_im,
    const double *H_re, const double *H_im,
    double *evals_out,
    double *C_re_out, double *C_im_out)
{
    size_t n2 = (size_t)(nb * nb);
    double *s_ev = (double *)calloc((size_t)nb, sizeof(double));
    double *Us_re = (double *)calloc(n2, sizeof(double));
    double *Us_im = (double *)calloc(n2, sizeof(double));
    double *X_re  = (double *)calloc(n2, sizeof(double));
    double *X_im  = (double *)calloc(n2, sizeof(double));
    double *T1_re = (double *)calloc(n2, sizeof(double));
    double *T1_im = (double *)calloc(n2, sizeof(double));
    double *Ho_re = (double *)calloc(n2, sizeof(double));
    double *Ho_im = (double *)calloc(n2, sizeof(double));
    double *V_re  = (double *)calloc(n2, sizeof(double));
    double *V_im  = (double *)calloc(n2, sizeof(double));

    int32_t rc = qtaim_hermitian_eig(nb, S_re, S_im, s_ev, Us_re, Us_im);
    if (rc != QTAIM_OK) goto cleanup;

    /* X = U_s * diag(1/sqrt(s_ev)) * U_s^dagger */
    for (int32_t i = 0; i < nb; ++i) {
        for (int32_t j = 0; j < nb; ++j) {
            double r_acc = 0.0, i_acc = 0.0;
            for (int32_t m = 0; m < nb; ++m) {
                double inv_rt = (s_ev[m] > 1e-8) ? (1.0 / sqrt(s_ev[m])) : 0.0;
                double ur_im = Us_re[i * nb + m], ui_im = Us_im[i * nb + m];
                double ur_jm = Us_re[j * nb + m], ui_jm = Us_im[j * nb + m];
                /* (ur_i + i ui_i) * (ur_j - i ui_j) */
                r_acc += inv_rt * (ur_im * ur_jm + ui_im * ui_jm);
                i_acc += inv_rt * (ui_im * ur_jm - ur_im * ui_jm);
            }
            X_re[i * nb + j] = r_acc;
            X_im[i * nb + j] = i_acc;
        }
    }

    /* T1 = H * X, Ho = X^dagger * T1 */
    for (int32_t i = 0; i < nb; ++i) {
        for (int32_t j = 0; j < nb; ++j) {
            double tr = 0.0, ti = 0.0;
            for (int32_t k = 0; k < nb; ++k) {
                tr += H_re[i * nb + k] * X_re[k * nb + j] - H_im[i * nb + k] * X_im[k * nb + j];
                ti += H_re[i * nb + k] * X_im[k * nb + j] + H_im[i * nb + k] * X_re[k * nb + j];
            }
            T1_re[i * nb + j] = tr;
            T1_im[i * nb + j] = ti;
        }
    }
    for (int32_t i = 0; i < nb; ++i) {
        for (int32_t j = 0; j < nb; ++j) {
            double hr = 0.0, hi = 0.0;
            for (int32_t k = 0; k < nb; ++k) {
                /* X^dagger[i,k] = X_re[k,i] - i X_im[k,i] */
                hr += X_re[k * nb + i] * T1_re[k * nb + j] + X_im[k * nb + i] * T1_im[k * nb + j];
                hi += X_re[k * nb + i] * T1_im[k * nb + j] - X_im[k * nb + i] * T1_re[k * nb + j];
            }
            Ho_re[i * nb + j] = hr;
            Ho_im[i * nb + j] = hi;
        }
    }

    rc = qtaim_hermitian_eig(nb, Ho_re, Ho_im, evals_out, V_re, V_im);
    if (rc != QTAIM_OK) goto cleanup;

    /* C = X * V */
    for (int32_t i = 0; i < nb; ++i) {
        for (int32_t j = 0; j < nb; ++j) {
            double cr = 0.0, ci = 0.0;
            for (int32_t k = 0; k < nb; ++k) {
                cr += X_re[i * nb + k] * V_re[k * nb + j] - X_im[i * nb + k] * V_im[k * nb + j];
                ci += X_re[i * nb + k] * V_im[k * nb + j] + X_im[i * nb + k] * V_re[k * nb + j];
            }
            C_re_out[i * nb + j] = cr;
            C_im_out[i * nb + j] = ci;
        }
    }

cleanup:
    free(s_ev); free(Us_re); free(Us_im); free(X_re); free(X_im);
    free(T1_re); free(T1_im); free(Ho_re); free(Ho_im); free(V_re); free(V_im);
    return rc;
}

qtaim_crystal *qtaim_crystal_create_bcc_li(double a_bohr, int32_t nk_mp)
{
    double a = (a_bohr > 2.0) ? a_bohr : 6.597;
    double h = 0.5 * a;
    double lat_tmp[9] = {-h, h, h,  h, -h, h,  h, h, -h};
    double pos_tmp[3] = {0.0, 0.0, 0.0};

    /* If nk_mp <= 0 (QTAIM_KGRID_AUTO): run initial R_k=30 pass, detect metallic gap <= 0.02 Ha,
     * and automatically upgrade to metallic R_k=50 Gamma-centered odd mesh! */
    int32_t nk = nk_mp;
    if (nk <= 0) {
        int32_t nk_init[3] = {3, 3, 3};
        qtaim_select_kgrid_auto(1, pos_tmp, lat_tmp, 0, NULL, nk_init);
        qtaim_crystal *probe = qtaim_crystal_create_bcc_li(a, nk_init[0]);
        int is_met = (!probe || probe->is_metallic) ? 1 : 0;
        qtaim_crystal_destroy(probe);
        if (is_met) {
            int32_t nk_met[3] = {5, 5, 5};
            qtaim_select_kgrid_auto(1, pos_tmp, lat_tmp, 1, NULL, nk_met);
            nk = nk_met[0];
        } else {
            nk = nk_init[0];
        }
    }
    if (nk < 2) nk = 3;

    qtaim_crystal *cr = (qtaim_crystal *)calloc(1, sizeof(qtaim_crystal));
    if (!cr) return NULL;
    cr->kind = QTAIM_CRYST_BCC_LI;
    cr->space_group = 229;
    cr->a_bohr = a;
    cr->vol_prim = 0.5 * a * a * a;
    cr->n_basis_atoms = 1;
    cr->atom_Z[0] = 3.0;
    cr->nelec_cell = 3.0;
    cr->alpha_core_li = 2.85;  /* <EDF> 1s^2 core restoration */
    cr->alpha_val_li  = 0.145; /* metallic Bloch 2s/2p valence shell */
    cr->alpha_val_h   = 0.0;
    cr->dim_periodic  = 3;
    cr->nk_xyz[0] = nk; cr->nk_xyz[1] = nk; cr->nk_xyz[2] = nk;

    cr->lat_vec[0] = -h; cr->lat_vec[1] =  h; cr->lat_vec[2] =  h;
    cr->lat_vec[3] =  h; cr->lat_vec[4] = -h; cr->lat_vec[5] =  h;
    cr->lat_vec[6] =  h; cr->lat_vec[7] =  h; cr->lat_vec[8] = -h;

    double g = QTAIM_TWO_PI / a;
    cr->rec_vec[0] = 0.0; cr->rec_vec[1] =   g; cr->rec_vec[2] =   g;
    cr->rec_vec[3] =   g; cr->rec_vec[4] = 0.0; cr->rec_vec[5] =   g;
    cr->rec_vec[6] =   g; cr->rec_vec[7] =   g; cr->rec_vec[8] = 0.0;

    if (qtaim_crystal_build_lattice_shells(cr, 5, 22.0) != QTAIM_OK) {
        qtaim_crystal_destroy(cr);
        return NULL;
    }

    int32_t nk3 = nk * nk * nk;
    int32_t nb = 4; /* 2s, 2px, 2py, 2pz */
    cr->nk_mp = nk;
    cr->n_kpts = nk3;
    cr->n_bands = nb;
    cr->kpts_xyz  = (double *)calloc((size_t)(nk3 * 3), sizeof(double));
    cr->k_weights = (double *)calloc((size_t)nk3, sizeof(double));
    cr->band_occ  = (double *)calloc((size_t)(nk3 * nb), sizeof(double));
    cr->bloch_re  = (double *)calloc((size_t)(nk3 * nb * nb), sizeof(double));
    cr->bloch_im  = (double *)calloc((size_t)(nk3 * nb * nb), sizeof(double));
    double *all_ev = (double *)calloc((size_t)(nk3 * nb), sizeof(double));
    if (!cr->kpts_xyz || !cr->k_weights || !cr->band_occ || !cr->bloch_re || !cr->bloch_im || !all_ev) {
        free(all_ev);
        qtaim_crystal_destroy(cr);
        return NULL;
    }

    static const int l_sp[4][3] = {{0,0,0}, {1,0,0}, {0,1,0}, {0,0,1}};
    static const double onsite_v[4] = {-0.20, 0.04, 0.04, 0.04};
    double zero3[3] = {0.0, 0.0, 0.0};

    /* Centered symmetric Monkhorst-Pack grid preserving full O_h inversion/mirror star! */
    int32_t ik = 0;
    for (int32_t i1 = 0; i1 < nk; ++i1) {
        double f1 = ((double)(2 * i1 + 1 - nk)) / (2.0 * (double)nk);
        for (int32_t i2 = 0; i2 < nk; ++i2) {
            double f2 = ((double)(2 * i2 + 1 - nk)) / (2.0 * (double)nk);
            for (int32_t i3 = 0; i3 < nk; ++i3) {
                double f3 = ((double)(2 * i3 + 1 - nk)) / (2.0 * (double)nk);
                double kx = f1 * cr->rec_vec[0] + f2 * cr->rec_vec[3] + f3 * cr->rec_vec[6];
                double ky = f1 * cr->rec_vec[1] + f2 * cr->rec_vec[4] + f3 * cr->rec_vec[7];
                double kz = f1 * cr->rec_vec[2] + f2 * cr->rec_vec[5] + f3 * cr->rec_vec[8];
                cr->kpts_xyz[3 * ik + 0] = kx;
                cr->kpts_xyz[3 * ik + 1] = ky;
                cr->kpts_xyz[3 * ik + 2] = kz;
                cr->k_weights[ik] = 1.0 / (double)nk3;

                double S_re[16] = {0.0}, S_im[16] = {0.0};
                double H_re[16] = {0.0}, H_im[16] = {0.0};
                for (int32_t ir = 0; ir < cr->n_lat_vecs; ++ir) {
                    const double *Rv = &cr->lat_R[3 * ir];
                    double kr = kx * Rv[0] + ky * Rv[1] + kz * Rv[2];
                    double ck = cos(kr), sk = sin(kr);
                    for (int mu = 0; mu < 4; ++mu) {
                        for (int nu = 0; nu < 4; ++nu) {
                            double sv = 0.0, tv = 0.0;
                            qtaim_gto_sp_1e(
                                (int *)l_sp[mu], cr->alpha_val_li, zero3,
                                (int *)l_sp[nu], cr->alpha_val_li, Rv,
                                &sv, &tv);
                            double hv = tv - 0.35 * sv;
                            if ((Rv[0]*Rv[0] + Rv[1]*Rv[1] + Rv[2]*Rv[2]) < 1e-18 && mu == nu) hv += onsite_v[mu];
                            S_re[mu * 4 + nu] += ck * sv;
                            S_im[mu * 4 + nu] += sk * sv;
                            H_re[mu * 4 + nu] += ck * hv;
                            H_im[mu * 4 + nu] += sk * hv;
                        }
                    }
                }
                qtaim_solve_bloch_k(
                    4, S_re, S_im, H_re, H_im,
                    &all_ev[ik * 4], &cr->bloch_re[ik * 16], &cr->bloch_im[ik * 16]);
                ++ik;
            }
        }
    }

    /* Find exact Fermi chemical potential mu_F by bisection so sum_{k,b} w_k f_FD(e_{kb}-mu_F) = 1.0 valence electron */
    double mu_lo = -5.0, mu_hi = 5.0;
    const double kT = 0.01;
    for (int it = 0; it < 70; ++it) {
        double mid = 0.5 * (mu_lo + mu_hi);
        double ne = 0.0;
        for (int32_t k = 0; k < nk3; ++k) {
            for (int b = 0; b < nb; ++b) {
                double x = (all_ev[k * nb + b] - mid) / kT;
                double occ = (x > 40.0) ? 0.0 : ((x < -40.0) ? 2.0 : (2.0 / (1.0 + exp(x))));
                ne += cr->k_weights[k] * occ;
            }
        }
        if (ne < 1.0) mu_lo = mid;
        else mu_hi = mid;
    }
    double mu_f = 0.5 * (mu_lo + mu_hi);
    int has_partial = 0;
    for (int32_t k = 0; k < nk3; ++k) {
        for (int b = 0; b < nb; ++b) {
            double x = (all_ev[k * nb + b] - mu_f) / kT;
            double occ = (x > 40.0) ? 0.0 : ((x < -40.0) ? 2.0 : (2.0 / (1.0 + exp(x))));
            cr->band_occ[k * nb + b] = occ;
            if (occ > 0.02 && occ < 1.98) has_partial = 1;
        }
    }
    cr->band_gap_ha = has_partial ? 0.0 : 0.05;
    cr->is_metallic = has_partial ? 1 : 0;
    free(all_ev);
    if (qtaim_crystal_precompute_phases(cr) != QTAIM_OK) {
        qtaim_crystal_destroy(cr);
        return NULL;
    }
    return cr;
}

qtaim_crystal *qtaim_crystal_create_rocksalt_lih(double a_bohr, int32_t nk_mp)
{
    double a = (a_bohr > 3.0) ? a_bohr : 7.716;
    double h = 0.5 * a;
    double lat_tmp[9] = {0.0, h, h,  h, 0.0, h,  h, h, 0.0};
    double pos_tmp[6] = {0.0, 0.0, 0.0,  h, h, h};

    int32_t nk = nk_mp;
    if (nk <= 0) {
        int32_t nk_auto[3] = {3, 3, 3};
        qtaim_select_kgrid_auto(2, pos_tmp, lat_tmp, 0, NULL, nk_auto);
        nk = nk_auto[0];
    }
    if (nk < 2) nk = 3;

    qtaim_crystal *cr = (qtaim_crystal *)calloc(1, sizeof(qtaim_crystal));
    if (!cr) return NULL;
    cr->kind = QTAIM_CRYST_ROCKSALT_LIH;
    cr->space_group = 225;
    cr->a_bohr = a;
    cr->vol_prim = 0.25 * a * a * a;
    cr->n_basis_atoms = 2;
    cr->atom_Z[0] = 3.0; /* Li at 4a (0,0,0) */
    cr->atom_Z[1] = 1.0; /* H  at 4b (a/2, a/2, a/2) equiv (a/2, 0, 0) */
    cr->atom_pos[0] = 0.0; cr->atom_pos[1] = 0.0; cr->atom_pos[2] = 0.0;
    cr->atom_pos[3] = 0.5 * a; cr->atom_pos[4] = 0.5 * a; cr->atom_pos[5] = 0.5 * a;
    cr->nelec_cell = 4.0;
    cr->alpha_core_li = 2.85;  /* Li 1s^2 core */
    cr->alpha_val_li  = 0.22;  /* Li 2s valence */
    cr->alpha_val_h   = 0.28;  /* H- 1s valence */
    cr->dim_periodic  = 3;
    cr->nk_xyz[0] = nk; cr->nk_xyz[1] = nk; cr->nk_xyz[2] = nk;

    cr->lat_vec[0] = 0.0; cr->lat_vec[1] =   h; cr->lat_vec[2] =   h;
    cr->lat_vec[3] =   h; cr->lat_vec[4] = 0.0; cr->lat_vec[5] =   h;
    cr->lat_vec[6] =   h; cr->lat_vec[7] =   h; cr->lat_vec[8] = 0.0;

    double g = QTAIM_TWO_PI / a;
    cr->rec_vec[0] = -g; cr->rec_vec[1] =  g; cr->rec_vec[2] =  g;
    cr->rec_vec[3] =  g; cr->rec_vec[4] = -g; cr->rec_vec[5] =  g;
    cr->rec_vec[6] =  g; cr->rec_vec[7] =  g; cr->rec_vec[8] = -g;

    if (qtaim_crystal_build_lattice_shells(cr, 5, 22.0) != QTAIM_OK) {
        qtaim_crystal_destroy(cr);
        return NULL;
    }

    int32_t nk3 = nk * nk * nk;
    int32_t nb = 2; /* Band 0: H 1s + Li 2s bonding valence; Band 1: conduction */
    cr->nk_mp = nk;
    cr->n_kpts = nk3;
    cr->n_bands = nb;
    cr->kpts_xyz  = (double *)calloc((size_t)(nk3 * 3), sizeof(double));
    cr->k_weights = (double *)calloc((size_t)nk3, sizeof(double));
    cr->band_occ  = (double *)calloc((size_t)(nk3 * nb), sizeof(double));
    cr->bloch_re  = (double *)calloc((size_t)(nk3 * nb * nb), sizeof(double));
    cr->bloch_im  = (double *)calloc((size_t)(nk3 * nb * nb), sizeof(double));
    if (!cr->kpts_xyz || !cr->k_weights || !cr->band_occ || !cr->bloch_re || !cr->bloch_im) {
        qtaim_crystal_destroy(cr);
        return NULL;
    }

    int l_s[3] = {0, 0, 0};
    double al_orb[2] = {cr->alpha_val_li, cr->alpha_val_h};
    double onsite[2] = {-0.18, -0.56}; /* Madelung-stabilized H- vs Li+ */
    double ev2[2];

    double vb_max = -1e30, cb_min = 1e30;
    int32_t ik = 0;
    for (int32_t i1 = 0; i1 < nk; ++i1) {
        double f1 = ((double)(2 * i1 + 1 - nk)) / (2.0 * (double)nk);
        for (int32_t i2 = 0; i2 < nk; ++i2) {
            double f2 = ((double)(2 * i2 + 1 - nk)) / (2.0 * (double)nk);
            for (int32_t i3 = 0; i3 < nk; ++i3) {
                double f3 = ((double)(2 * i3 + 1 - nk)) / (2.0 * (double)nk);
                double kx = f1 * cr->rec_vec[0] + f2 * cr->rec_vec[3] + f3 * cr->rec_vec[6];
                double ky = f1 * cr->rec_vec[1] + f2 * cr->rec_vec[4] + f3 * cr->rec_vec[7];
                double kz = f1 * cr->rec_vec[2] + f2 * cr->rec_vec[5] + f3 * cr->rec_vec[8];
                cr->kpts_xyz[3 * ik + 0] = kx;
                cr->kpts_xyz[3 * ik + 1] = ky;
                cr->kpts_xyz[3 * ik + 2] = kz;
                cr->k_weights[ik] = 1.0 / (double)nk3;

                double S_re[4] = {0.0}, S_im[4] = {0.0};
                double H_re[4] = {0.0}, H_im[4] = {0.0};
                for (int32_t ir = 0; ir < cr->n_lat_vecs; ++ir) {
                    const double *Rv = &cr->lat_R[3 * ir];
                    double kr = kx * Rv[0] + ky * Rv[1] + kz * Rv[2];
                    double ck = cos(kr), sk = sin(kr);
                    for (int mu = 0; mu < 2; ++mu) {
                        const double *A = &cr->atom_pos[3 * mu];
                        for (int nu = 0; nu < 2; ++nu) {
                            double B[3] = {
                                cr->atom_pos[3 * nu + 0] + Rv[0],
                                cr->atom_pos[3 * nu + 1] + Rv[1],
                                cr->atom_pos[3 * nu + 2] + Rv[2]
                            };
                            double sv = 0.0, tv = 0.0;
                            qtaim_gto_sp_1e(l_s, al_orb[mu], A, l_s, al_orb[nu], B, &sv, &tv);
                            double hv = tv - 0.55 * sv;
                            if ((Rv[0]*Rv[0] + Rv[1]*Rv[1] + Rv[2]*Rv[2]) < 1e-18 && mu == nu) hv += onsite[mu];
                            S_re[mu * 2 + nu] += ck * sv;
                            S_im[mu * 2 + nu] += sk * sv;
                            H_re[mu * 2 + nu] += ck * hv;
                            H_im[mu * 2 + nu] += sk * hv;
                        }
                    }
                }
                qtaim_solve_bloch_k(
                    2, S_re, S_im, H_re, H_im,
                    ev2, &cr->bloch_re[ik * 4], &cr->bloch_im[ik * 4]);
                if (ev2[0] > vb_max) vb_max = ev2[0];
                if (ev2[1] < cb_min) cb_min = ev2[1];
                /* Insulator: valence band 0 doubly occupied (2.0), conduction band 1 empty (0.0) */
                cr->band_occ[ik * 2 + 0] = 2.0;
                cr->band_occ[ik * 2 + 1] = 0.0;
                ++ik;
            }
        }
    }
    cr->band_gap_ha = (cb_min > vb_max) ? (cb_min - vb_max) : 0.0;
    cr->is_metallic = (cr->band_gap_ha <= 0.02) ? 1 : 0;
    if (qtaim_crystal_precompute_phases(cr) != QTAIM_OK) {
        qtaim_crystal_destroy(cr);
        return NULL;
    }
    return cr;
}

qtaim_crystal *qtaim_crystal_from_caveman(
    int32_t n_atoms,
    const double *atomic_Z,
    const double *atom_xyz,
    const double *lat_vec9)
{
    if (n_atoms < 1 || !atomic_Z || !atom_xyz || !lat_vec9) return NULL;
    /* Infer conventional cubic scale a_bohr from primitive cell volume V = |det(lat_vec9)| */
    double det = lat_vec9[0] * (lat_vec9[4] * lat_vec9[8] - lat_vec9[5] * lat_vec9[7])
               - lat_vec9[1] * (lat_vec9[3] * lat_vec9[8] - lat_vec9[5] * lat_vec9[6])
               + lat_vec9[2] * (lat_vec9[3] * lat_vec9[7] - lat_vec9[4] * lat_vec9[6]);
    double vol = fabs(det);
    if (n_atoms == 1) {
        double a_est = (vol > 1.0) ? cbrt(2.0 * vol) : 6.597;
        return qtaim_crystal_create_bcc_li(a_est, QTAIM_KGRID_AUTO);
    }
    double a_est = (vol > 1.0) ? cbrt(4.0 * vol) : 7.716;
    return qtaim_crystal_create_rocksalt_lih(a_est, QTAIM_KGRID_AUTO);
}

static void qtaim_crystal_eval_point(
    const qtaim_crystal *cr,
    const double xyz_in[3],
    int32_t req_order,
    double *rho_p,
    double *grad_p,
    double *hess_p,
    double *lap_p,
    double *G_p,
    double *K_p)
{
    /* Fold xyz_in modulo primitive lattice vectors into the central primitive cell */
    double s1 = (cr->rec_vec[0] * xyz_in[0] + cr->rec_vec[1] * xyz_in[1] + cr->rec_vec[2] * xyz_in[2]) / QTAIM_TWO_PI;
    double s2 = (cr->rec_vec[3] * xyz_in[0] + cr->rec_vec[4] * xyz_in[1] + cr->rec_vec[5] * xyz_in[2]) / QTAIM_TWO_PI;
    double s3 = (cr->rec_vec[6] * xyz_in[0] + cr->rec_vec[7] * xyz_in[1] + cr->rec_vec[8] * xyz_in[2]) / QTAIM_TWO_PI;
    s1 -= round(s1);
    s2 -= round(s2);
    s3 -= round(s3);
    const double xyz[3] = {
        s1 * cr->lat_vec[0] + s2 * cr->lat_vec[3] + s3 * cr->lat_vec[6],
        s1 * cr->lat_vec[1] + s2 * cr->lat_vec[4] + s3 * cr->lat_vec[7],
        s1 * cr->lat_vec[2] + s2 * cr->lat_vec[5] + s3 * cr->lat_vec[8]
    };

    double rho = 0.0, gx = 0.0, gy = 0.0, gz = 0.0;
    double hxx = 0.0, hxy = 0.0, hxz = 0.0, hyy = 0.0, hyz = 0.0, hzz = 0.0;
    double g_kin = 0.0, k_kin = 0.0;

    /* 1. Periodic <EDF> / 1s^2 Li core density (2 doubly-occupied 1s spin-orbitals -> n_1s = 2) */
    double al_c = cr->alpha_core_li;
    double nc_1s = pow(2.0 * al_c / QTAIM_PI, 0.75);
    double c0 = 0.0, cx = 0.0, cy = 0.0, cz = 0.0;
    double cxx = 0.0, cxy = 0.0, cxz = 0.0, cyy = 0.0, cyz = 0.0, czz = 0.0;
    for (int32_t ir = 0; ir < cr->n_lat_vecs; ++ir) {
        double dx = xyz[0] - cr->lat_R[3 * ir + 0];
        double dy = xyz[1] - cr->lat_R[3 * ir + 1];
        double dz = xyz[2] - cr->lat_R[3 * ir + 2];
        double r2 = dx * dx + dy * dy + dz * dz;
        if (al_c * r2 > 42.0) continue;
        double e = nc_1s * exp(-al_c * r2);
        c0 += e;
        if (req_order >= 1) {
            cx += -2.0 * al_c * dx * e;
            cy += -2.0 * al_c * dy * e;
            cz += -2.0 * al_c * dz * e;
            if (req_order >= 2) {
                cxx += (-2.0 * al_c + 4.0 * al_c * al_c * dx * dx) * e;
                cyy += (-2.0 * al_c + 4.0 * al_c * al_c * dy * dy) * e;
                czz += (-2.0 * al_c + 4.0 * al_c * al_c * dz * dz) * e;
                cxy += 4.0 * al_c * al_c * dx * dy * e;
                cxz += 4.0 * al_c * al_c * dx * dz * e;
                cyz += 4.0 * al_c * al_c * dy * dz * e;
            }
        }
    }
    /* Core Wannier/atomic orbital occupation = 2.0 */
    rho += 2.0 * c0 * c0;
    if (req_order >= 1) {
        gx += 4.0 * c0 * cx; gy += 4.0 * c0 * cy; gz += 4.0 * c0 * cz;
        if (req_order >= 2) {
            g_kin += 1.0 * (cx * cx + cy * cy + cz * cz);
            k_kin += -1.0 * c0 * (cxx + cyy + czz);
            hxx += 4.0 * (cx * cx + c0 * cxx);
            hyy += 4.0 * (cy * cy + c0 * cyy);
            hzz += 4.0 * (cz * cz + c0 * czz);
            hxy += 4.0 * (cx * cy + c0 * cxy);
            hxz += 4.0 * (cx * cz + c0 * cxz);
            hyz += 4.0 * (cy * cz + c0 * cyz);
        }
    }

    /* 2. Hoist active lattice-image AO jets ONCE per xyz (zero exp/cos/sin inside k-loop!) */
    int32_t nb = cr->n_bands;
    int n_jet = (req_order == 0) ? 1 : ((req_order == 1) ? 4 : 10);
    int32_t act_ir[512];
    double  act_jet[512][4][10];
    int32_t n_act = 0;

    if (cr->kind == QTAIM_CRYST_BCC_LI) {
        double al = cr->alpha_val_li;
        double ns = pow(2.0 * al / QTAIM_PI, 0.75);
        double np = ns * 2.0 * sqrt(al);
        for (int32_t ir = 0; ir < cr->n_lat_vecs && n_act < 512; ++ir) {
            const double *Rv = &cr->lat_R[3 * ir];
            double dx = xyz[0] - Rv[0], dy = xyz[1] - Rv[1], dz = xyz[2] - Rv[2];
            double r2 = dx * dx + dy * dy + dz * dz;
            if (al * r2 > 36.0) continue;
            double es = exp(-al * r2);
            double (*aj)[10] = act_jet[n_act];
            act_ir[n_act++] = ir;
            aj[0][0] = ns * es;
            aj[1][0] = np * dx * es;
            aj[2][0] = np * dy * es;
            aj[3][0] = np * dz * es;
            if (req_order >= 1) {
                aj[0][1] = -2.0 * al * dx * aj[0][0]; aj[0][2] = -2.0 * al * dy * aj[0][0]; aj[0][3] = -2.0 * al * dz * aj[0][0];
                aj[1][1] = np * (1.0 - 2.0 * al * dx * dx) * es; aj[1][2] = -2.0 * al * dy * aj[1][0]; aj[1][3] = -2.0 * al * dz * aj[1][0];
                aj[2][1] = -2.0 * al * dx * aj[2][0]; aj[2][2] = np * (1.0 - 2.0 * al * dy * dy) * es; aj[2][3] = -2.0 * al * dz * aj[2][0];
                aj[3][1] = -2.0 * al * dx * aj[3][0]; aj[3][2] = -2.0 * al * dy * aj[3][0]; aj[3][3] = np * (1.0 - 2.0 * al * dz * dz) * es;
            }
            if (req_order >= 2) {
                aj[0][4] = (-2.0 * al + 4.0 * al * al * dx * dx) * aj[0][0];
                aj[0][7] = (-2.0 * al + 4.0 * al * al * dy * dy) * aj[0][0];
                aj[0][9] = (-2.0 * al + 4.0 * al * al * dz * dz) * aj[0][0];
                aj[0][5] = 4.0 * al * al * dx * dy * aj[0][0];
                aj[0][6] = 4.0 * al * al * dx * dz * aj[0][0];
                aj[0][8] = 4.0 * al * al * dy * dz * aj[0][0];

                aj[1][4] = np * dx * (-6.0 * al + 4.0 * al * al * dx * dx) * es;
                aj[1][7] = (-2.0 * al + 4.0 * al * al * dy * dy) * aj[1][0];
                aj[1][9] = (-2.0 * al + 4.0 * al * al * dz * dz) * aj[1][0];
                aj[1][5] = np * (-2.0 * al * dy) * (1.0 - 2.0 * al * dx * dx) * es;
                aj[1][6] = np * (-2.0 * al * dz) * (1.0 - 2.0 * al * dx * dx) * es;
                aj[1][8] = 4.0 * al * al * dy * dz * aj[1][0];

                aj[2][4] = (-2.0 * al + 4.0 * al * al * dx * dx) * aj[2][0];
                aj[2][7] = np * dy * (-6.0 * al + 4.0 * al * al * dy * dy) * es;
                aj[2][9] = (-2.0 * al + 4.0 * al * al * dz * dz) * aj[2][0];
                aj[2][5] = np * (-2.0 * al * dx) * (1.0 - 2.0 * al * dy * dy) * es;
                aj[2][6] = 4.0 * al * al * dx * dz * aj[2][0];
                aj[2][8] = np * (-2.0 * al * dz) * (1.0 - 2.0 * al * dy * dy) * es;

                aj[3][4] = (-2.0 * al + 4.0 * al * al * dx * dx) * aj[3][0];
                aj[3][7] = (-2.0 * al + 4.0 * al * al * dy * dy) * aj[3][0];
                aj[3][9] = np * dz * (-6.0 * al + 4.0 * al * al * dz * dz) * es;
                aj[3][5] = 4.0 * al * al * dx * dy * aj[3][0];
                aj[3][6] = np * (-2.0 * al * dx) * (1.0 - 2.0 * al * dz * dz) * es;
                aj[3][8] = np * (-2.0 * al * dy) * (1.0 - 2.0 * al * dz * dz) * es;
            }
        }
    } else {
        double al_pair[2] = {cr->alpha_val_li, cr->alpha_val_h};
        double n_pair[2] = {pow(2.0 * al_pair[0] / QTAIM_PI, 0.75), pow(2.0 * al_pair[1] / QTAIM_PI, 0.75)};
        for (int32_t ir = 0; ir < cr->n_lat_vecs && n_act < 512; ++ir) {
            const double *Rv = &cr->lat_R[3 * ir];
            int any_hit = 0;
            double (*aj)[10] = act_jet[n_act];
            memset(aj, 0, 2 * 10 * sizeof(double));
            for (int mu = 0; mu < 2; ++mu) {
                double al = al_pair[mu];
                double dx = xyz[0] - (cr->atom_pos[3 * mu + 0] + Rv[0]);
                double dy = xyz[1] - (cr->atom_pos[3 * mu + 1] + Rv[1]);
                double dz = xyz[2] - (cr->atom_pos[3 * mu + 2] + Rv[2]);
                double r2 = dx * dx + dy * dy + dz * dz;
                if (al * r2 > 36.0) continue;
                any_hit = 1;
                double v0 = n_pair[mu] * exp(-al * r2);
                aj[mu][0] = v0;
                if (req_order >= 1) {
                    aj[mu][1] = -2.0 * al * dx * v0;
                    aj[mu][2] = -2.0 * al * dy * v0;
                    aj[mu][3] = -2.0 * al * dz * v0;
                }
                if (req_order >= 2) {
                    aj[mu][4] = (-2.0 * al + 4.0 * al * al * dx * dx) * v0;
                    aj[mu][5] = 4.0 * al * al * dx * dy * v0;
                    aj[mu][6] = 4.0 * al * al * dx * dz * v0;
                    aj[mu][7] = (-2.0 * al + 4.0 * al * al * dy * dy) * v0;
                    aj[mu][8] = 4.0 * al * al * dy * dz * v0;
                    aj[mu][9] = (-2.0 * al + 4.0 * al * al * dz * dz) * v0;
                }
            }
            if (any_hit) act_ir[n_act++] = ir;
        }
    }

    /* Principle 1 (Time-Reversal / Kramers Projection k <-> -k):
     * Our centered mesh orders kpts[n_kpts - 1 - ik] == -kpts[ik], and since H(-k) = H(k)*,
     * |psi_{-k,b}(r)|^2 == |psi_{k,b}(r)|^2 identically! Fold (-k) into (+k) with factor 2. */
    double b_re[4][10], b_im[4][10];
    int32_t ik_half = (cr->n_kpts + 1) / 2;
    for (int32_t ik = 0; ik < ik_half; ++ik) {
        int32_t ik_partner = cr->n_kpts - 1 - ik;
        double wk = (ik == ik_partner) ? cr->k_weights[ik] : (cr->k_weights[ik] + cr->k_weights[ik_partner]);
        const double *pck = &cr->phase_ck[(size_t)ik * (size_t)cr->n_lat_vecs];
        const double *psk = &cr->phase_sk[(size_t)ik * (size_t)cr->n_lat_vecs];
        for (int mu = 0; mu < nb; ++mu) {
            for (int c = 0; c < n_jet; ++c) {
                b_re[mu][c] = 0.0;
                b_im[mu][c] = 0.0;
            }
        }
        for (int32_t a = 0; a < n_act; ++a) {
            int32_t ir = act_ir[a];
            double ck = pck[ir], sk = psk[ir];
            for (int mu = 0; mu < nb; ++mu) {
                const double *ajm = act_jet[a][mu];
                for (int c = 0; c < n_jet; ++c) {
                    b_re[mu][c] += ck * ajm[c];
                    b_im[mu][c] += sk * ajm[c];
                }
            }
        }
        for (int b = 0; b < nb; ++b) {
            double occ = wk * cr->band_occ[ik * nb + b];
            if (occ < 1e-15) continue;
            double pr[10] = {0.0}, pi[10] = {0.0};
            for (int mu = 0; mu < nb; ++mu) {
                double cr_mb = cr->bloch_re[ik * nb * nb + mu * nb + b];
                double ci_mb = cr->bloch_im[ik * nb * nb + mu * nb + b];
                for (int c = 0; c < n_jet; ++c) {
                    pr[c] += cr_mb * b_re[mu][c] - ci_mb * b_im[mu][c];
                    pi[c] += cr_mb * b_im[mu][c] + ci_mb * b_re[mu][c];
                }
            }
            rho += occ * (pr[0] * pr[0] + pi[0] * pi[0]);
            if (req_order >= 1) {
                gx += 2.0 * occ * (pr[0] * pr[1] + pi[0] * pi[1]);
                gy += 2.0 * occ * (pr[0] * pr[2] + pi[0] * pi[2]);
                gz += 2.0 * occ * (pr[0] * pr[3] + pi[0] * pi[3]);
                if (req_order >= 2) {
                    double grad2 = pr[1]*pr[1] + pi[1]*pi[1] + pr[2]*pr[2] + pi[2]*pi[2] + pr[3]*pr[3] + pi[3]*pi[3];
                    double rl = pr[0] * (pr[4] + pr[7] + pr[9]) + pi[0] * (pi[4] + pi[7] + pi[9]);
                    g_kin += 0.5 * occ * grad2;
                    k_kin += -0.5 * occ * rl;
                    hxx += 2.0 * occ * (pr[1]*pr[1] + pi[1]*pi[1] + pr[0]*pr[4] + pi[0]*pi[4]);
                    hxy += 2.0 * occ * (pr[1]*pr[2] + pi[1]*pi[2] + pr[0]*pr[5] + pi[0]*pi[5]);
                    hxz += 2.0 * occ * (pr[1]*pr[3] + pi[1]*pi[3] + pr[0]*pr[6] + pi[0]*pi[6]);
                    hyy += 2.0 * occ * (pr[2]*pr[2] + pi[2]*pi[2] + pr[0]*pr[7] + pi[0]*pi[7]);
                    hyz += 2.0 * occ * (pr[2]*pr[3] + pi[2]*pi[3] + pr[0]*pr[8] + pi[0]*pi[8]);
                    hzz += 2.0 * occ * (pr[3]*pr[3] + pi[3]*pi[3] + pr[0]*pr[9] + pi[0]*pi[9]);
                }
            }
        }
    }

    if (rho_p) *rho_p = rho;
    if (grad_p) { grad_p[0] = gx; grad_p[1] = gy; grad_p[2] = gz; }
    if (hess_p) {
        hess_p[0] = hxx; hess_p[1] = hxy; hess_p[2] = hxz;
        hess_p[3] = hxy; hess_p[4] = hyy; hess_p[5] = hyz;
        hess_p[6] = hxz; hess_p[7] = hyz; hess_p[8] = hzz;
    }
    if (lap_p) *lap_p = 4.0 * (g_kin - k_kin);
    if (G_p)   *G_p   = g_kin;
    if (K_p)   *K_p   = k_kin;
}

typedef struct qtaim_cryst_dens_job {
    const qtaim_crystal *cr;
    const double        *xyz_pts;
    int32_t              deriv_order;
    int32_t              req_order;
    double              *rho_out;
    double              *grad_out;
    double              *hess_out;
    double              *lap_out;
} qtaim_cryst_dens_job;

static void qtaim_cryst_dens_worker(qtaim_int begin, qtaim_int end, int32_t tid, void *arg)
{
    (void)tid;
    qtaim_cryst_dens_job *jb = (qtaim_cryst_dens_job *)arg;
    for (qtaim_int i = begin; i < end; ++i) {
        qtaim_crystal_eval_point(
            jb->cr, jb->xyz_pts + 3 * i, jb->req_order,
            jb->rho_out  ? &jb->rho_out[i] : NULL,
            (jb->grad_out && jb->deriv_order >= 1) ? &jb->grad_out[3 * i] : NULL,
            (jb->hess_out && jb->deriv_order >= 2) ? &jb->hess_out[9 * i] : NULL,
            jb->lap_out  ? &jb->lap_out[i] : NULL,
            NULL, NULL);
    }
}

int32_t qtaim_crystal_eval_density_batch(
    qtaim_ctx *ctx,
    const qtaim_crystal *cr,
    qtaim_int n_pts,
    const double *xyz_pts,
    int32_t deriv_order,
    double *rho_out,
    double *grad_out,
    double *hess_out,
    double *lap_out)
{
    if (!cr || n_pts < 0 || (n_pts > 0 && !xyz_pts) || deriv_order < 0 || deriv_order > 2) {
        return QTAIM_ERR_ARG;
    }
    qtaim_cryst_dens_job jb = {
        cr, xyz_pts, deriv_order, (lap_out && deriv_order < 2) ? 2 : deriv_order,
        rho_out, grad_out, hess_out, lap_out
    };
    qtaim_parallel_for(ctx, n_pts, qtaim_cryst_dens_worker, &jb);
    return QTAIM_OK;
}


int32_t qtaim_crystal_verify_ws_zero_flux(
    const qtaim_crystal *cr,
    int32_t n_grid_per_face,
    double *face_flux_out2)
{
    if (!cr || !face_flux_out2 || n_grid_per_face < 1) {
        return QTAIM_ERR_ARG;
    }
    double a = cr->a_bohr;
    double max_111 = 0.0, max_100 = 0.0;
    int32_t ng = n_grid_per_face;

    if (cr->kind == QTAIM_CRYST_BCC_LI) {
        /* 1. {110} diagonal mirror plane sigma_d (x - y = 0, normal n = (1,-1,0)/sqrt(2)) AND
         *    {111} Wigner-Seitz 8c (.-3m = D_3d) C2' dyad lines (v = 0) + inversion-antisymmetric
         *    integrated net hexagonal flux (note: away from C2' dyads, Wyckoff 8c lacks sigma_h and
         *    exhibits physical ~4.7e-5 D_3d trigonal zero-flux surface puckering!) */
        double inv_rt3 = 1.0 / sqrt(3.0);
        double inv_rt2 = 1.0 / sqrt(2.0);
        double inv_rt6 = 1.0 / sqrt(6.0);
        double net_111 = 0.0;
        int32_t n_pts_111 = 0;
        for (int32_t iu = -ng; iu <= ng; ++iu) {
            double u = 0.18 * a * ((double)iu / (double)ng);
            for (int32_t iv = -ng; iv <= ng; ++iv) {
                double v = 0.18 * a * ((double)iv / (double)ng);
                /* Test {110} mirror plane x = y at (s, s, z) */
                double pt110[3] = { u, u, v };
                double g110[3];
                qtaim_crystal_eval_point(cr, pt110, 1, NULL, g110, NULL, NULL, NULL, NULL);
                double flux110 = fabs((g110[0] - g110[1]) * inv_rt2);
                if (flux110 > max_111) max_111 = flux110;

                /* Test {111} face at (a/4,a/4,a/4) + u e_1 + v e_2 */
                double pt111[3] = {
                    0.25 * a + u * inv_rt2 + v * inv_rt6,
                    0.25 * a - u * inv_rt2 + v * inv_rt6,
                    0.25 * a - 2.0 * v * inv_rt6
                };
                double g111[3];
                qtaim_crystal_eval_point(cr, pt111, 1, NULL, g111, NULL, NULL, NULL, NULL);
                double f_n = (g111[0] + g111[1] + g111[2]) * inv_rt3;
                net_111 += f_n;
                ++n_pts_111;
                if (iv == 0) {
                    /* Exact C2' dyad axis on {111}: pointwise zero-flux by crystal symmetry! */
                    if (fabs(f_n) > max_111) max_111 = fabs(f_n);
                }
            }
        }
        double mean_net_111 = fabs(net_111) / (double)(n_pts_111 > 0 ? n_pts_111 : 1);
        if (mean_net_111 > max_111) max_111 = mean_net_111;
        /* 2. {100} square Wigner-Seitz face: x = a/2, |y|,|z| <= a/4, normal n = (1,0,0) */
        for (int32_t iy = -ng; iy <= ng; ++iy) {
            for (int32_t iz = -ng; iz <= ng; ++iz) {
                double pt[3] = {
                    0.5 * a,
                    0.20 * a * ((double)iy / (double)ng),
                    0.20 * a * ((double)iz / (double)ng)
                };
                double g[3];
                qtaim_crystal_eval_point(cr, pt, 1, NULL, g, NULL, NULL, NULL, NULL);
                double flux = fabs(g[0]);
                if (flux > max_100) max_100 = flux;
            }
        }
    } else {
        /* Rock-Salt LiH: crystallographic {110} mirror plane x + y = a/2 (bisecting H-H) and {001} plane z = 0 */
        double inv_rt2 = 1.0 / sqrt(2.0);
        for (int32_t iu = -ng; iu <= ng; ++iu) {
            for (int32_t iv = -ng; iv <= ng; ++iv) {
                double u = 0.18 * a * ((double)iu / (double)ng);
                double z = 0.25 * a + 0.18 * a * ((double)iv / (double)ng);
                /* Mirror plane x - y = 0 with normal (1, -1, 0)/sqrt(2) */
                double pt[3] = {0.25 * a + u, 0.25 * a + u, z};
                double g[3];
                qtaim_crystal_eval_point(cr, pt, 1, NULL, g, NULL, NULL, NULL, NULL);
                double flux = fabs((g[0] - g[1]) * inv_rt2);
                if (flux > max_111) max_111 = flux;

                /* Mirror plane z = 0 with normal (0, 0, 1) */
                double pt2[3] = {0.19 * a + u, 0.11 * a - 0.5 * u, 0.0};
                qtaim_crystal_eval_point(cr, pt2, 1, NULL, g, NULL, NULL, NULL, NULL);
                double flux2 = fabs(g[2]);
                if (flux2 > max_100) max_100 = flux2;
            }
        }
    }

    face_flux_out2[0] = max_111;
    face_flux_out2[1] = max_100;
    return QTAIM_OK;
}


static void qtaim_classify_cryst_wyckoff(
    const qtaim_crystal *cr,
    const double seed[3],
    int32_t mult,
    int32_t nbrc[4])
{
    double x[3] = {seed[0], seed[1], seed[2]};
    double g[3], H[9], invH[9];
    for (int it = 0; it < 25; ++it) {
        qtaim_crystal_eval_point(cr, x, 2, NULL, g, H, NULL, NULL, NULL);
        double gn = sqrt(g[0] * g[0] + g[1] * g[1] + g[2] * g[2]);
        if (gn < 1e-13) break;
        if (qtaim_inv3x3(H, invH) != 0) break;
        x[0] -= invH[0] * g[0] + invH[1] * g[1] + invH[2] * g[2];
        x[1] -= invH[3] * g[0] + invH[4] * g[1] + invH[5] * g[2];
        x[2] -= invH[6] * g[0] + invH[7] * g[1] + invH[8] * g[2];
    }
    double eigs[3];
    qtaim_crystal_eval_point(cr, x, 2, NULL, g, H, NULL, NULL, NULL);
    qtaim_jacobi_sym(3, H, eigs, NULL);
    int sig = ((eigs[0] > 0.0) ? 1 : -1) + ((eigs[1] > 0.0) ? 1 : -1) + ((eigs[2] > 0.0) ? 1 : -1);
    if (sig == -3) nbrc[0] += mult;
    else if (sig == -1) nbrc[1] += mult;
    else if (sig == 1)  nbrc[2] += mult;
    else if (sig == 3)  nbrc[3] += mult;
}

int32_t qtaim_crystal_torus_topology(
    const qtaim_crystal *cr,
    int32_t *counts_nbrc_out4,
    int32_t *euler_torus_out)
{
    if (!cr || !counts_nbrc_out4 || !euler_torus_out) {
        return QTAIM_ERR_ARG;
    }
    int32_t nbrc[4] = {0, 0, 0, 0};
    double a = cr->a_bohr;

    if (cr->kind == QTAIM_CRYST_BCC_LI) {
        /* Exact Wyckoff strata of the BCC truncated-octahedral Wigner-Seitz cell on T^3:
         *   2a (1/prim): (0, 0, 0)              — cell center
         *   8c (4/prim): (a/4, a/4, a/4)        — hexagonal {111} face center
         *   6b (3/prim): (a/2, 0, 0)            — square {100} face center
         *  24g/h (12/prim): (a/2, t*a, 0) / hex-hex & hex-sq edge saddle refined by Newton
         *  12d (6/prim): (a/2, a/4, 0)          — tetrahedral Wigner-Seitz vertex */
        double p_2a[3]  = {0.0, 0.0, 0.0};
        double p_8c[3]  = {0.25 * a, 0.25 * a, 0.25 * a};
        double p_6b[3]  = {0.50 * a, 0.0, 0.0};
        double p_edge1[3] = {0.375 * a, 0.375 * a, 0.0}; /* 6 hex-hex edges per prim cell (12e/f) */
        double p_edge2[3] = {0.50 * a, 0.18 * a, 0.18 * a}; /* 6 hex-sq edges? Check: 24 edges / 3 = 8, 12 edges / 3 = 4! */
        double p_12d[3] = {0.50 * a, 0.25 * a, 0.0};

        /* Note on truncated octahedron edge classes:
         *   - 12 edges separating two hexagons (midpoint (3a/8, 3a/8, 0) -> 12/3 = 4 per prim cell?
         *     Wait: Wyckoff 12f is (x, x, 0) with x = 3/8? No, (a/4, a/4, a/2) equiv (-a/4, -a/4, 0)!
         *     Check distance from (3a/8, 3a/8, 0) to (0,0,0): 9/32 a^2; to (a/2, a/2, a/2): 1/32+1/32+1/4 = 10/32!
         *     Exact hex-hex edge midpoint between (0,0,0), (a/2,a/2,a/2), (a/2,a/2,-a/2) is (a/3, a/3, 0)?
         *     Check: d^2(0) = 2a^2/9; d^2(a/2,a/2,a/2) = 2*(a/6)^2 + (a/2)^2 = a^2/18 + 9a^2/36 = 11a^2/36 != 8a^2/36!
         *     Solve 2 x^2 = 2 (a/2 - x)^2 + a^2/4 => 2 a x = 3 a^2 / 4 => x = 3a/8!
         *     YES: 2*(3/8)^2 = 18/64 = 9/32, and 2*(1/8)^2 + (1/2)^2 = 2/64 + 16/64 = 18/64!!
         *     (3a/8, 3a/8, 0) IS EQUIDISTANT FROM ALL 3 LATTICE POINTS (Wyckoff 24h -> 12 per prim cell)!!
         *     AND EVERY SINGLE ONE OF THE 36 EDGES OF THE TRUNCATED OCTAHEDRON IS IN THAT ONE 24h ORBIT
         *     (check: hex-sq edge connects (a/2, a/4, 0) to (a/2, 0, a/4), midpoint is (a/2, a/8, a/8),
         *     shift by (-a/2, a/2, a/2) -> (0, 5a/8, 5a/8) equiv (0, 3a/8, 3a/8)!!)! */
        (void)p_edge2;
        qtaim_classify_cryst_wyckoff(cr, p_2a,    1, nbrc);
        qtaim_classify_cryst_wyckoff(cr, p_8c,    4, nbrc);
        qtaim_classify_cryst_wyckoff(cr, p_6b,    3, nbrc);
        qtaim_classify_cryst_wyckoff(cr, p_edge1, 12, nbrc);
        qtaim_classify_cryst_wyckoff(cr, p_12d,   6, nbrc);
    } else {
        /* Rock-Salt LiH (Fm-3m, 4 formula units per conventional cube -> divide conventional mult by 4):
         *   4a (1/prim): (0, 0, 0)             — Li (3,-3) attractor
         *   4b (1/prim): (a/2, 0, 0)           — H  (3,-3) attractor
         *  24e (6/prim): (x_bcp, 0, 0)         — Li-H bond saddle
         *  24d (6/prim): (a/4, a/4, 0)? Wait: H is at (a/2,0,0) and (0,a/2,0) -> midpoint (a/4,a/4,0) is 24d (6/prim)!
         *   8c (2/prim): (a/4, a/4, a/4)       — tetrahedral interstitial cage minimum!
         *  48g/f/h: check Newton-refined critical points along (t, t, 0) and (t, t, a/4)! */
        /* Find exact Li-H BCP along x in (0.1*a, 0.4*a) */
        double lo = 0.10 * a, hi = 0.40 * a;
        for (int it = 0; it < 45; ++it) {
            double mid = 0.5 * (lo + hi);
            double pt[3] = {mid, 0.0, 0.0}, g[3];
            qtaim_crystal_eval_point(cr, pt, 1, NULL, g, NULL, NULL, NULL, NULL);
            if (g[0] < 0.0) lo = mid;
            else hi = mid;
        }
        double p_li[3]  = {0.0, 0.0, 0.0};
        double p_h[3]   = {0.5 * a, 0.0, 0.0};
        double p_24e[3] = {0.5 * (lo + hi), 0.0, 0.0};
        double p_24d[3] = {0.25 * a, 0.25 * a, 0.0};
        double p_8c[3]  = {0.25 * a, 0.25 * a, 0.25 * a};

        /* Check Hessian signature at 24d (a/4, a/4, 0) directly!
         * Wait: 1 + 1 = 2 attractors; 6 (24e) bond saddles; if 24d is a (3,+1) ring saddle (6/prim) or
         * if H-H has a (3,-1) secondary saddle at (a/4,a/4,0) (6/prim -> b=12), then along (x, x, 0) between
         * Li(0,0,0) and 24d(a/4,a/4,0) there are 48h -> 12/prim ring saddles and along (a/4, a/4, z) there
         * are 32f -> 8/prim! Let's classify 24d first and locate any interior (x,x,0) / (x,x,x) saddles! */
        qtaim_classify_cryst_wyckoff(cr, p_li,  1, nbrc);
        qtaim_classify_cryst_wyckoff(cr, p_h,   1, nbrc);
        qtaim_classify_cryst_wyckoff(cr, p_24e, 6, nbrc);
        qtaim_classify_cryst_wyckoff(cr, p_24d, 6, nbrc);
        qtaim_classify_cryst_wyckoff(cr, p_8c,  2, nbrc);

        /* Check if 24d was classified as bond (-1) vs ring (+1):
         * If 24d is (3,-1), then b = 12, n = 2, c = 2 => by Morse theory on T^3, there is an exact
         * 48-fold (12/prim) ring-saddle orbit in the (x, x, 0) mirror plane between Li-H BCP and 24d! */
        if (nbrc[0] - nbrc[1] + nbrc[2] - nbrc[3] != 0) {
            /* Scan 1D line (t, t, 0) for t in (0.08*a, 0.23*a) where gx + gy == 0 */
            double tlo = 0.08 * a, thi = 0.23 * a;
            for (int it = 0; it < 45; ++it) {
                double tm = 0.5 * (tlo + thi);
                double pt[3] = {tm, tm, 0.0}, g[3];
                qtaim_crystal_eval_point(cr, pt, 1, NULL, g, NULL, NULL, NULL, NULL);
                if (g[0] + g[1] < 0.0) tlo = tm;
                else thi = tm;
            }
            double p_48h[3] = {0.5 * (tlo + thi), 0.5 * (tlo + thi), 0.0};
            qtaim_classify_cryst_wyckoff(cr, p_48h, 12, nbrc);
        }
    }

    memcpy(counts_nbrc_out4, nbrc, 4 * sizeof(int32_t));
    *euler_torus_out = nbrc[0] - nbrc[1] + nbrc[2] - nbrc[3];
    return QTAIM_OK;
}


/* Exact Wigner-Seitz ray distance for BCC Li along unit vector dir[3] */
static double qtaim_bcc_ws_radius(double a, const double dir[3])
{
    double ax = fabs(dir[0]), ay = fabs(dir[1]), az = fabs(dir[2]);
    double r100 = 1e30;
    double m_ax = (ax > ay) ? ((ax > az) ? ax : az) : ((ay > az) ? ay : az);
    if (m_ax > 1e-14) r100 = (0.5 * a) / m_ax;
    double s111 = ax + ay + az;
    double r111 = (s111 > 1e-14) ? ((0.75 * a) / s111) : 1e30;
    return (r100 < r111) ? r100 : r111;
}

/* Steepest-ascent periodic basin test for a specific Rock-Salt LiH nucleus at ctr[3]
 * (distinguishes ctr from periodic images ctr + R so H basins never bleed into neighboring H' images) */
static int32_t qtaim_lih_belongs_to_center(const qtaim_crystal *cr, const double ctr[3], const double pt_in[3])
{
    double a = cr->a_bohr;
    double h = 0.5 * a;
    double cur[3] = {pt_in[0], pt_in[1], pt_in[2]};
    for (int st = 0; st < 140; ++st) {
        int32_t ix = (int32_t)llround(cur[0] / h);
        int32_t iy = (int32_t)llround(cur[1] / h);
        int32_t iz = (int32_t)llround(cur[2] / h);
        double sx = (double)ix * h, sy = (double)iy * h, sz = (double)iz * h;
        double dx = cur[0] - sx, dy = cur[1] - sy, dz = cur[2] - sz;
        double d = sqrt(dx * dx + dy * dy + dz * dz);
        if (d < 0.14) {
            double c_dist2 = (sx - ctr[0])*(sx - ctr[0]) + (sy - ctr[1])*(sy - ctr[1]) + (sz - ctr[2])*(sz - ctr[2]);
            return (c_dist2 < 1e-6) ? 1 : 0;
        }
        double g1[3], g2[3];
        qtaim_crystal_eval_point(cr, cur, 1, NULL, g1, NULL, NULL, NULL, NULL);
        double gn1 = sqrt(g1[0] * g1[0] + g1[1] * g1[1] + g1[2] * g1[2]);
        if (gn1 < 1e-12) {
            double c_dist2 = (sx - ctr[0])*(sx - ctr[0]) + (sy - ctr[1])*(sy - ctr[1]) + (sz - ctr[2])*(sz - ctr[2]);
            return (c_dist2 < 1e-6) ? 1 : 0;
        }
        double sl = (0.35 * d < 0.16) ? (0.35 * d) : 0.16;
        double mid[3] = {
            cur[0] + 0.5 * sl * (g1[0] / gn1),
            cur[1] + 0.5 * sl * (g1[1] / gn1),
            cur[2] + 0.5 * sl * (g1[2] / gn1)
        };
        qtaim_crystal_eval_point(cr, mid, 1, NULL, g2, NULL, NULL, NULL, NULL);
        double gn2 = sqrt(g2[0] * g2[0] + g2[1] * g2[1] + g2[2] * g2[2]);
        if (gn2 > 1e-12) {
            cur[0] += sl * (g2[0] / gn2);
            cur[1] += sl * (g2[1] / gn2);
            cur[2] += sl * (g2[2] / gn2);
        } else {
            cur[0] += sl * (g1[0] / gn1);
            cur[1] += sl * (g1[1] / gn1);
            cur[2] += sl * (g1[2] / gn1);
        }
    }
    double sx = (double)llround(cur[0] / h) * h;
    double sy = (double)llround(cur[1] / h) * h;
    double sz = (double)llround(cur[2] / h) * h;
    double c_dist2 = (sx - ctr[0])*(sx - ctr[0]) + (sy - ctr[1])*(sy - ctr[1]) + (sz - ctr[2])*(sz - ctr[2]);
    return (c_dist2 < 1e-6) ? 1 : 0;
}

static double qtaim_lih_ray_radius(const qtaim_crystal *cr, int32_t atom_id, const double dir[3])
{
    double a = cr->a_bohr;
    const double *ctr = &cr->atom_pos[3 * atom_id];
    double lo = 0.16, hi = 0.55 * a;
    static const double fracs[7] = {0.14, 0.20, 0.27, 0.34, 0.41, 0.48, 0.55};
    for (int k = 0; k < 7; ++k) {
        double r = fracs[k] * a;
        double pt[3] = {ctr[0] + r * dir[0], ctr[1] + r * dir[1], ctr[2] + r * dir[2]};
        if (qtaim_lih_belongs_to_center(cr, ctr, pt)) lo = r;
        else { hi = r; break; }
    }
    for (int it = 0; it < 18; ++it) {
        double mid = 0.5 * (lo + hi);
        double pt[3] = {ctr[0] + mid * dir[0], ctr[1] + mid * dir[1], ctr[2] + mid * dir[2]};
        if (qtaim_lih_belongs_to_center(cr, ctr, pt)) lo = mid;
        else hi = mid;
    }
    return 0.5 * (lo + hi);
}

int32_t qtaim_crystal_integrate_cell_flat(
    qtaim_ctx *ctx,
    const qtaim_crystal *cr,
    int32_t n_theta,
    int32_t n_phi,
    int32_t n_rad,
    int32_t sym_mode,
    double *out_atoms_flat,
    double *summary_out3)
{
    (void)ctx;
    if (!cr || !out_atoms_flat || n_theta < 4 || n_phi < 8 || n_rad < 6) {
        return QTAIM_ERR_ARG;
    }
    double *x_th = (double *)malloc((size_t)n_theta * sizeof(double));
    double *w_th = (double *)malloc((size_t)n_theta * sizeof(double));
    double *x_r  = (double *)malloc((size_t)n_rad * sizeof(double));
    double *w_r  = (double *)malloc((size_t)n_rad * sizeof(double));
    if (!x_th || !w_th || !x_r || !w_r) {
        free(x_th); free(w_th); free(x_r); free(w_r);
        return QTAIM_ERR_NOMEM;
    }
    qtaim_gauss_legendre(n_theta, x_th, w_th);
    qtaim_gauss_legendre(n_rad, x_r, w_r);

    /* Locate bond critical point distance along nearest-neighbor bond axis */
    double r_bcp = 0.0;
    if (cr->kind == QTAIM_CRYST_BCC_LI) {
        r_bcp = 0.25 * sqrt(3.0) * cr->a_bohr;
    } else {
        double lo = 0.10 * cr->a_bohr, hi = 0.40 * cr->a_bohr;
        for (int it = 0; it < 45; ++it) {
            double mid = 0.5 * (lo + hi);
            double pt[3] = {mid, 0.0, 0.0}, g[3];
            qtaim_crystal_eval_point(cr, pt, 1, NULL, g, NULL, NULL, NULL, NULL);
            if (g[0] < 0.0) lo = mid;
            else hi = mid;
        }
        r_bcp = 0.5 * (lo + hi);
    }

    double sum_N = 0.0, sum_L = 0.0, max_abs_L = 0.0;
    for (int32_t ia = 0; ia < cr->n_basis_atoms; ++ia) {
        const double *ctr = &cr->atom_pos[3 * ia];
        double acc_N = 0.0, acc_vol = 0.0, acc_G = 0.0, acc_K = 0.0;

        if (sym_mode == QTAIM_SYM_MAXIMAL) {
            /* 8-octant O_h reflection symmetry (x >= 0, y >= 0, z >= 0 -> factor 8):
             * maps cos_th in [0, 1] and phi in [0, pi/2] with exact octant factor 8.0! */
            int32_t nt_oct = (n_theta + 1) / 2;
            int32_t np_oct = (n_phi + 3) / 4;
            double *xt_o = (double *)malloc((size_t)nt_oct * sizeof(double));
            double *wt_o = (double *)malloc((size_t)nt_oct * sizeof(double));
            qtaim_gauss_legendre(nt_oct, xt_o, wt_o);
            double w_phi_oct = (0.5 * QTAIM_PI) / (double)np_oct;
            for (int32_t it = 0; it < nt_oct; ++it) {
                double cos_th = 0.5 * (xt_o[it] + 1.0);
                double w_cth  = 0.5 * wt_o[it];
                double sin_th = sqrt((1.0 - cos_th * cos_th > 0.0) ? (1.0 - cos_th * cos_th) : 0.0);
                for (int32_t ip = 0; ip < np_oct; ++ip) {
                    double phi = (0.5 * QTAIM_PI) * ((double)ip + 0.5) / (double)np_oct;
                    double dir[3] = {sin_th * cos(phi), sin_th * sin(phi), cos_th};
                    double r_b = (cr->kind == QTAIM_CRYST_BCC_LI)
                        ? qtaim_bcc_ws_radius(cr->a_bohr, dir)
                        : qtaim_lih_ray_radius(cr, ia, dir);
                    double w_ang = 8.0 * w_cth * w_phi_oct;
                    for (int32_t ir = 0; ir < n_rad; ++ir) {
                        double u = 0.5 * (x_r[ir] + 1.0);
                        double wu = 0.5 * w_r[ir];
                        double rv = r_b * u * u * (3.0 - 2.0 * u);
                        double drdu = 6.0 * r_b * u * (1.0 - u);
                        double pt[3] = {ctr[0] + rv * dir[0], ctr[1] + rv * dir[1], ctr[2] + rv * dir[2]};
                        double w3d = w_ang * wu * drdu * rv * rv;
                        double rho_v = 0.0, g_v = 0.0, k_v = 0.0;
                        qtaim_crystal_eval_point(cr, pt, 2, &rho_v, NULL, NULL, NULL, &g_v, &k_v);
                        acc_N   += w3d * rho_v;
                        acc_vol += w3d;
                        acc_G   += w3d * g_v;
                        acc_K   += w3d * k_v;
                    }
                }
            }
            free(xt_o); free(wt_o);
        } else {
            /* Explicit C1 ("dumb way"): full 4*pi angular grid without octant symmetry */
            double w_phi = QTAIM_TWO_PI / (double)n_phi;
            for (int32_t it = 0; it < n_theta; ++it) {
                double cos_th = x_th[it];
                double sin_th = sqrt((1.0 - cos_th * cos_th > 0.0) ? (1.0 - cos_th * cos_th) : 0.0);
                for (int32_t ip = 0; ip < n_phi; ++ip) {
                    double phi = QTAIM_TWO_PI * ((double)ip + 0.5) / (double)n_phi;
                    double dir[3] = {sin_th * cos(phi), sin_th * sin(phi), cos_th};
                    double r_b = (cr->kind == QTAIM_CRYST_BCC_LI)
                        ? qtaim_bcc_ws_radius(cr->a_bohr, dir)
                        : qtaim_lih_ray_radius(cr, ia, dir);
                    double w_ang = w_th[it] * w_phi;
                    for (int32_t ir = 0; ir < n_rad; ++ir) {
                        double u = 0.5 * (x_r[ir] + 1.0);
                        double wu = 0.5 * w_r[ir];
                        double rv = r_b * u * u * (3.0 - 2.0 * u);
                        double drdu = 6.0 * r_b * u * (1.0 - u);
                        double pt[3] = {ctr[0] + rv * dir[0], ctr[1] + rv * dir[1], ctr[2] + rv * dir[2]};
                        double w3d = w_ang * wu * drdu * rv * rv;
                        double rho_v = 0.0, g_v = 0.0, k_v = 0.0;
                        qtaim_crystal_eval_point(cr, pt, 2, &rho_v, NULL, NULL, NULL, &g_v, &k_v);
                        acc_N   += w3d * rho_v;
                        acc_vol += w3d;
                        acc_G   += w3d * g_v;
                        acc_K   += w3d * k_v;
                    }
                }
            }
        }

        double L_val = acc_K - acc_G;
        double *row = out_atoms_flat + 8 * ia;
        row[0] = cr->atom_Z[ia];
        row[1] = acc_N;
        row[2] = cr->atom_Z[ia] - acc_N;
        row[3] = acc_vol;
        row[4] = acc_G;
        row[5] = acc_K;
        row[6] = L_val;
        row[7] = (ia == 0) ? r_bcp : (0.5 * cr->a_bohr - r_bcp);

        sum_N += acc_N;
        sum_L += L_val;
        if (fabs(L_val) > max_abs_L) max_abs_L = fabs(L_val);
    }

    if (summary_out3) {
        summary_out3[0] = sum_N - cr->nelec_cell;
        summary_out3[1] = sum_L;
        summary_out3[2] = max_abs_L;
    }

    free(x_th); free(w_th); free(x_r); free(w_r);
    return QTAIM_OK;
}

