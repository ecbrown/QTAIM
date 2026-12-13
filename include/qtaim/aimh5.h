/*
 * qtaim/aimh5.h — AIM HDF5 Format (aimh5 v1.0, default .h5 / .aimh5) HDF5 container, libver, locking,
 * multi-molecule, /integrals, /approx_density, /qtaim & /qtaim/debug traced paths
 *
 * Part of the libqtaim public API (umbrella header: qtaim.h).
 * SPDX-License-Identifier: MIT
 */

#ifndef QTAIM_AIMH5_H
#define QTAIM_AIMH5_H

#include "qtaim/basin.h"

#ifdef __cplusplus
extern "C" {
#endif

/* aimh5 v1.0 HDF5 binary storage standard (CONVENTIONS.md Section 4.8).
 * qtaim_has_hdf5() returns 1 if libqtaim was compiled with HDF5 support, 0 otherwise.
 * qtaim_is_aimh5_file() checks HDF5 magic bytes and, when HDF5 is available, root attribute format="aimh5".
 * When HDF5 is disabled, qtaim_wfx_to_aimh5 / qtaim_aimh5_to_wfx return QTAIM_ERR_UNSUPPORTED. */
QTAIM_API int32_t qtaim_has_hdf5(void);
QTAIM_API int32_t qtaim_is_aimh5_file(const char *path);
QTAIM_API int32_t qtaim_wfx_to_aimh5(const char *wfx_path, const char *aimh5_path);
QTAIM_API int32_t qtaim_aimh5_to_wfx(const char *aimh5_path, const char *wfx_path);

/* HDF5 file-format compatibility bounds (H5Pset_libver_bounds). Default is (V110, V110) so files written on
 * HDF5 2.x remain readable by HDF5 >= 1.10 readers. */
typedef enum qtaim_aimh5_libver {
    QTAIM_AIMH5_LIBVER_V18    = 1,
    QTAIM_AIMH5_LIBVER_V110   = 2,
    QTAIM_AIMH5_LIBVER_V112   = 3,
    QTAIM_AIMH5_LIBVER_V114   = 4,
    QTAIM_AIMH5_LIBVER_LATEST = 5
} qtaim_aimh5_libver;

QTAIM_API int32_t qtaim_aimh5_set_libver(int32_t low_bound, int32_t high_bound);
QTAIM_API int32_t qtaim_aimh5_get_libver(int32_t *low_bound_out, int32_t *high_bound_out);
QTAIM_API int32_t qtaim_aimh5_get_file_libver(
    const char *aimh5_path, int32_t *low_bound_out, int32_t *high_bound_out);

/* Process-wide recursive mutex serializing all libhdf5 access ("one thread access at a time"). */
QTAIM_API void qtaim_aimh5_io_lock(void);
QTAIM_API void qtaim_aimh5_io_unlock(void);

/* Multi-molecule calculation project containers (/project + /molecules/<mol_id>/...) alongside
 * "path/to/project.aimh5#mol_id" addressing accepted by qtaim_wfn_load_file, qtaim_wfx_4c_density_load_state,
 * and all qtaim_aimh5_* functions. */
QTAIM_API int32_t qtaim_aimh5_project_create(const char *aimh5_path, const char *project_title);
QTAIM_API int32_t qtaim_aimh5_molecule_count(const char *aimh5_path, int32_t *count_out);
QTAIM_API int32_t qtaim_aimh5_molecule_id(
    const char *aimh5_path, int32_t mol_index, int32_t id_capacity, char *mol_id_out);
QTAIM_API int32_t qtaim_aimh5_set_active_molecule(const char *aimh5_path, const char *mol_id);
QTAIM_API int32_t qtaim_aimh5_get_active_molecule(
    const char *aimh5_path, int32_t id_capacity, char *mol_id_out);
QTAIM_API int32_t qtaim_aimh5_add_wfx_molecule(
    const char *aimh5_path, const char *mol_id, const char *wfx_path);
QTAIM_API int32_t qtaim_aimh5_add_wfn_molecule(
    const char *aimh5_path, const char *mol_id, const qtaim_wfn *wfn, const char *title);
QTAIM_API int32_t qtaim_aimh5_extract_molecule_wfx(
    const char *aimh5_path, const char *mol_id, const char *wfx_out_path);
QTAIM_API qtaim_wfn *qtaim_aimh5_load_molecule(
    const char *aimh5_path, const char *mol_id, double *ortho_err_out, int32_t *status_out);
QTAIM_API int32_t qtaim_aimh5_run_all_molecules(
    qtaim_ctx *ctx, const char *aimh5_path, int32_t compute_iqa, int32_t populate_integrals,
    int32_t *n_done_out);

typedef struct qtaim_aimh5_int1e {
    const char   *basis_space;        /* "unrolled_primitives", "contracted_ao", "mo", "spinor" */
    const char   *provider;           /* nullable */
    int32_t       n_basis;
    double        core_energy_hartree; /* NAN if unset */
    const double *overlap;            /* nullable [n_basis * n_basis] */
    const double *kinetic;            /* nullable [n_basis * n_basis] */
    const double *nuclear_attraction; /* nullable [n_basis * n_basis] */
    const double *ecp;                /* nullable [n_basis * n_basis] */
    const double *core_hamiltonian;   /* nullable [n_basis * n_basis] */
    const double *fock;               /* nullable [n_basis * n_basis] */
    const double *multipole_origin;   /* nullable [3] bohr */
    const double *dipole;             /* nullable [3 * n_basis * n_basis] */
    const double *quadrupole;         /* nullable [6 * n_basis * n_basis] */
} qtaim_aimh5_int1e;

QTAIM_API int32_t qtaim_aimh5_write_int1e(const char *aimh5_path, const qtaim_aimh5_int1e *ints1e);
QTAIM_API int32_t qtaim_aimh5_read_core_energy(const char *aimh5_path, double *core_energy_out);
/* Query (out == NULL) or read a 1e integral tensor from /integrals/one_electron (or /integrals/relativistic
 * when matrix_name is "overlap_large", "overlap_small", or "linear_momentum_ls").
 * For 2D [N, N] matrices, *n_comp_out = 1, *n_row_out = N, *n_col_out = N; for 3D [C, R, K], *n_comp_out = C. */
QTAIM_API int32_t qtaim_aimh5_read_int1e_matrix(
    const char *aimh5_path,
    const char *matrix_name,
    int32_t *n_comp_out,
    int32_t *n_row_out,
    int32_t *n_col_out,
    size_t capacity,
    double *out);

QTAIM_API int32_t qtaim_aimh5_write_eri(
    const char *aimh5_path,
    const char *basis_space,
    int32_t n_basis,
    double tau,
    int32_t as_sparse_coo,
    const double *eri_dense_chemist);
QTAIM_API int32_t qtaim_aimh5_write_eri_coo(
    const char *aimh5_path,
    const char *basis_space,
    int32_t n_basis,
    int32_t symmetry_fold,
    double tau,
    qtaim_int n_nonzero,
    const int32_t *indices_pqrs_0based,
    const double *values_re,
    const double *values_im);
QTAIM_API int32_t qtaim_aimh5_write_cholesky_df(
    const char *aimh5_path,
    const char *basis_space,
    int32_t n_basis,
    int32_t n_fit,
    double max_residual,
    const double *factors_re);
/* Reconstruct dense chemist [n_basis^4] ERI from "dense", "sparse_coo" (fold 1 or 8), or "cholesky_df".
 * Pass eri_out == NULL to query *n_basis_out. */
QTAIM_API int32_t qtaim_aimh5_read_eri_dense(
    const char *aimh5_path,
    int32_t *n_basis_out,
    size_t capacity,
    double *eri_out);

QTAIM_API int32_t qtaim_aimh5_write_aom(
    const char *aimh5_path,
    const char *basis_space,
    int32_t n_basins,
    int32_t n_orb,
    const double *aom_re,
    const double *aom_im);
QTAIM_API int32_t qtaim_aimh5_read_aom(
    const char *aimh5_path,
    int32_t *n_basins_out,
    int32_t *n_orb_out,
    int32_t *has_im_out,
    size_t capacity,
    double *aom_re_out,
    double *aom_im_out);

/* Compute exact analytical McMurchie-Davidson 1e (S, T, V_ne, H_core = T + V_ne, V_nn) and optional 2e
 * integrals (screened at tau, stored as dense or 8-fold sparse_coo) from wfn into /integrals of aimh5_path. */
QTAIM_API int32_t qtaim_aimh5_populate_md_integrals(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    const char *aimh5_path,
    int32_t include_2e,
    int32_t as_sparse_coo,
    double tau);

/* -------------------------------------------------------------------------
 * 8b. aimh5 v1.0 /qtaim Calculation Project Persistence & End-to-End Driver
 * ------------------------------------------------------------------------- */
typedef struct qtaim_aimh5_iqa_data {
    int32_t n_atoms;
    int32_t is_four_component;             /* 0 = NR/scalar IQA, 1 = 4c Dirac-Coulomb-(Gaunt/Breit) */
    const double *e_intra;                 /* [n_atoms], may be NULL */
    const double *e_inter_matrix;          /* [n_atoms * n_atoms], may be NULL */
    const double *v_coul_matrix;           /* [n_atoms * n_atoms], may be NULL */
    const double *v_xc_matrix;             /* [n_atoms * n_atoms], may be NULL */
    const double *v_gaunt_matrix;          /* [n_atoms * n_atoms], may be NULL */
    const double *v_breit_retard_matrix;   /* [n_atoms * n_atoms], may be NULL */
    const double *v_nuc_rep_matrix;        /* [n_atoms * n_atoms], may be NULL */
    const qtaim_4c_atom_iqa *atoms_4c;     /* [n_atoms], may be NULL */
    const qtaim_4c_iqa_report *report_4c;  /* may be NULL */
} qtaim_aimh5_iqa_data;

QTAIM_API int32_t qtaim_aimh5_write_topology(
    const char *aimh5_path,
    int32_t n_cps,
    const qtaim_cp *cps,
    const qtaim_cp_search_report *report_opt);

/* Pass cps_out == NULL to query *n_cps_out (and optionally *report_out). */
QTAIM_API int32_t qtaim_aimh5_read_topology(
    const char *aimh5_path,
    int32_t *n_cps_out,
    int32_t max_cps,
    qtaim_cp *cps_out,
    qtaim_cp_search_report *report_out);

QTAIM_API int32_t qtaim_aimh5_write_basins(
    const char *aimh5_path,
    int32_t n_atoms,
    const qtaim_atom_result *atoms,
    const qtaim_basin_error *errors_opt,
    int32_t has_iqa);

/* Pass atoms_out == NULL to query *n_atoms_out (and optionally *has_iqa_out). */
QTAIM_API int32_t qtaim_aimh5_read_basins(
    const char *aimh5_path,
    int32_t *n_atoms_out,
    int32_t *has_iqa_out,
    int32_t max_atoms,
    qtaim_atom_result *atoms_out,
    qtaim_basin_error *errors_out);

QTAIM_API int32_t qtaim_aimh5_write_iqa(
    const char *aimh5_path,
    const qtaim_aimh5_iqa_data *iqa);

/* Read "e_intra" ([n_atoms, 1]) or any [n_atoms, n_atoms] IQA dataset from /qtaim/iqa.
 * Pass out == NULL to query *n_row_out and *n_col_out. */
QTAIM_API int32_t qtaim_aimh5_read_iqa_matrix(
    const char *aimh5_path,
    const char *name,
    int32_t *n_row_out,
    int32_t *n_col_out,
    size_t capacity,
    double *out);

/* Load aimh5_path, run critical-point search + adaptive basin integration (with optional IQA) + optional
 * McMurchie-Davidson integral population (populate_integrals: 0=none, 1=1e, 2=1e+2e), and store results
 * in /qtaim and /integrals of aimh5_path. */
QTAIM_API int32_t qtaim_aimh5_run_project(
    qtaim_ctx *ctx,
    const char *aimh5_path,
    int32_t compute_iqa,
    int32_t populate_integrals,
    int32_t *n_cps_out,
    int32_t *n_atoms_out);

/* /approx_density ("cartoon") Becke multipole cubic-spline model & superlevel persistence merge tree */
QTAIM_API int32_t qtaim_aimh5_write_approx_density(
    const char *aimh5_path,
    const qtaim_multipole_approx_density *approx,
    const qtaim_multipole_approx_density_report *report_opt,
    int32_t n_cartoon_cps,
    const qtaim_cp *cartoon_cps_opt);

QTAIM_API qtaim_multipole_approx_density *qtaim_aimh5_load_approx_density(
    const char *aimh5_path,
    qtaim_multipole_approx_density_report *report_out_opt,
    int32_t *status_out);

QTAIM_API int32_t qtaim_aimh5_build_and_store_approx_density(
    qtaim_ctx *ctx,
    const char *aimh5_path,
    const qtaim_multipole_approx_density_options *options_opt);

QTAIM_API int32_t qtaim_aimh5_write_persistence_tree(
    const char *aimh5_path,
    int32_t n_peaks,
    const qtaim_persistence_peak *peaks,
    const qtaim_persistence_report *report_opt);

QTAIM_API int32_t qtaim_aimh5_read_persistence_tree(
    const char *aimh5_path,
    int32_t *n_peaks_out,
    int32_t capacity,
    qtaim_persistence_peak *peaks_out,
    qtaim_persistence_report *report_out_opt);

/* /qtaim/debug traced gradient paths (BCP bond-path branches, RCP branches, & basin-flow debug rays) */
enum qtaim_aimh5_path_kind {
    QTAIM_AIMH5_PATH_BOND_BRANCH    = 1, /* ascending grad(rho) branch from a (3,-1) BCP to a (3,-3) attractor */
    QTAIM_AIMH5_PATH_RING_BRANCH    = 2, /* branch from a (3,+1) RCP */
    QTAIM_AIMH5_PATH_BASIN_FLOW_RAY = 3, /* sampled basin-integration / steepest-ascent diagnostic ray */
    QTAIM_AIMH5_PATH_CUSTOM_DEBUG   = 4  /* general solver/user diagnostic trajectory */
};

typedef struct qtaim_aimh5_traced_path_meta {
    int32_t path_kind;           /* enum qtaim_aimh5_path_kind */
    int32_t source_cp_index;     /* 0-based CP index (e.g. BCP index), or -1 */
    int32_t branch_sign;         /* -1 or +1 along principal eigenvector, or 0 */
    int32_t terminus_atom_index; /* 0-based nucleus/atom index reached, or -1 */
    int32_t terminus_cp_index;   /* 0-based attractor CP index reached, or -1 */
    int32_t n_points;            /* number of 3D vertices in this path */
    int32_t point_offset;        /* 0-based start offset into points_xyz[total_points * 3] */
    int32_t converged;           /* 1 if reached a listed attractor/terminus, else 0 */
    double  arc_length_bohr;     /* cumulative Euclidean polyline arc length in bohr */
    double  min_rho;             /* minimum density sampled along path */
    double  max_rho;             /* maximum density sampled along path */
} qtaim_aimh5_traced_path_meta;

QTAIM_API int32_t qtaim_aimh5_write_traced_paths(
    const char *aimh5_path,
    int32_t n_paths,
    const qtaim_aimh5_traced_path_meta *paths,
    int32_t total_points,
    const double *points_xyz,
    const double *points_rho_opt,
    const double *points_grad_norm_opt);

/* Pass paths_out == NULL to query *n_paths_out and *total_points_out. */
QTAIM_API int32_t qtaim_aimh5_read_traced_paths(
    const char *aimh5_path,
    int32_t *n_paths_out,
    int32_t *total_points_out,
    int32_t max_paths,
    qtaim_aimh5_traced_path_meta *paths_out,
    size_t max_points,
    double *points_xyz_out,
    double *points_rho_out_opt,
    double *points_grad_norm_out_opt);

#ifdef __cplusplus
}
#endif

#endif /* QTAIM_AIMH5_H */
