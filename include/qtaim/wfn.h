/*
 * qtaim/wfn.h — Wavefunctions, WFN/WFX/4C-spinor loaders, EM/freq/frames, state checks & selectors
 *
 * Part of the libqtaim public API (umbrella header: qtaim.h).
 * SPDX-License-Identifier: MIT
 */

#ifndef QTAIM_WFN_H
#define QTAIM_WFN_H

#include "qtaim/ctx.h"

#ifdef __cplusplus
extern "C" {
#endif

QTAIM_API qtaim_wfn *qtaim_wfn_create_gto(
    int32_t n_atoms,
    const double *atomic_Z,
    const double *atom_xyz,
    int32_t n_shells,
    const int32_t *shell_atom,
    const int32_t *shell_l,
    const int32_t *shell_nprim,
    const double *prim_exponents,
    const double *prim_coeffs,
    int32_t cart,
    int32_t coeffs_are_norm,
    int32_t n_no,
    const double *no_occ,
    const double *no_C);

/* Direct in-memory raw-primitive constructor for host quantum-chemistry packages
 * (DIRAC, Dalton, OpenMolcas, PySCF) — produces the exact same qtaim_wfn handle as
 * exporting QTAIM-WFX-3.0 without touching disk:
 *   prim_center_0based : [n_prims] 0-based atom index (0 .. n_atoms - 1)
 *   prim_keith_type    : [n_prims] Keith primitive type 1..84 (ignored if prim_lxyz_explicit != NULL)
 *   prim_lxyz_explicit : nullable [3 * n_prims] explicit (lx, ly, lz) triples, used instead of prim_keith_type
 *   prim_exponents     : [n_prims] Gaussian exponents alpha_p
 *   mo_occ             : [n_mo] spin-summed orbital/channel occupations
 *   mo_prim_coeffs     : [n_mo * n_prims] row-major unnormalized primitive coefficients
 *   rdm1_mo_optional   : nullable [n_mo * n_mo] non-diagonal 1-RDM (e.g. ZVEC_RELAXED / CI_UNRELAXED)
 *   check_unit_mos     : 1 for scalar orthonormal MOs/NOs; 0 for split multi-channel 2c/4c spinor rows
 *                        (with more than one electron such a handle starts at QTAIM_XC_UNAVAILABLE)
 * Angular momentum: a primitive used by an orbital of non-zero occupation is limited to lx + ly + lz <=
 * QTAIM_MAX_ANGULAR_MOMENTUM (6). Primitives of total 7 or 8 are accepted only where every such orbital has a zero
 * coefficient (they serve the integral engine). A negative lx, ly or lz gives QTAIM_ERR_ARG; a total above 8, or
 * above 6 on an occupied orbital, QTAIM_ERR_UNSUPPORTED. With rdm1_mo_optional the condition applies to the natural
 * orbitals computed from it, whose zeros need not stay exact: an empty high primitive may then be refused unless it
 * belongs to the first two or the last orbital.
 * qtaim_wfn_set_cumulant_modes and qtaim_wfn_set_active_2rdm refuse with QTAIM_ERR_UNSUPPORTED any matrix or listed
 * orbital that touches a primitive above 6. Before 1.7.0 such input could overflow the stack. The writers do write a
 * handle with unused primitives of total 7 or 8, and the loader refuses the file.
 * Numbers: every Gaussian exponent must be finite and within [1e-30, 1e30], and every charge, coordinate, occupation,
 * coefficient and 1-RDM element finite, and no coordinate beyond 1e6 bohr; otherwise the result is NULL with
 * QTAIM_ERR_ARG (a file with such a coordinate: QTAIM_ERR_PARSE). The Wolfram mirror and bridge do not apply the
 * 1e6 bohr bound themselves. At most 46340 primitives
 * and orbitals (QTAIM_ERR_RANGE). qtaim_wfn_create_gto applies the same rules to its numbers, takes at most 46340
 * orbitals and AO functions, and returns NULL otherwise.
 * qtaim_wfn_set_edf_primitives and qtaim_wfn_set_cumulant_modes return QTAIM_ERR_ARG for such values and leave the
 * handle as it was. */
QTAIM_API qtaim_wfn *qtaim_wfn_create_raw_prims(
    int32_t n_atoms,
    const double *atomic_Z,
    const double *atom_xyz,
    int32_t n_prims,
    const int32_t *prim_center_0based,
    const int32_t *prim_keith_type,
    const int32_t *prim_lxyz_explicit,
    const double *prim_exponents,
    int32_t n_mo,
    const double *mo_occ,
    const double *mo_prim_coeffs,
    const double *rdm1_mo_optional,
    int32_t check_unit_mos,
    double *ortho_err_out,
    int32_t *perm_repaired_out,
    int32_t *status_out);

/* Auto mode for molecules (d = 0).
 * Given ONLY atomic charges Z[n_atoms] and Cartesian coordinates atom_xyz[3*n_atoms] in bohr
 * (with net_charge = 0 and multiplicity = 0 selecting neutral lowest spin automatically),
 * builds a tight-nucleus Spherical-Harmonic GTO basis, evaluates analytical McMurchie-Davidson
 * 1e/2e integrals, solves RHF/ROHF SCF with direct J/K (no nao^4 storage; exact 1e for N_e = 1), and returns
 * qtaim_wfn*, or NULL if the SCF did not converge. */
QTAIM_API qtaim_wfn *qtaim_wfn_from_geometry(
    qtaim_ctx *ctx,
    int32_t n_atoms,
    const double *atomic_Z,
    const double *atom_xyz,
    int32_t net_charge,
    int32_t multiplicity,
    double *scf_energy_out);

/* Compatibility alias for qtaim_wfn_from_geometry. */
QTAIM_API qtaim_wfn *qtaim_wfn_from_caveman(
    qtaim_ctx *ctx,
    int32_t n_atoms,
    const double *atomic_Z,
    const double *atom_xyz,
    int32_t net_charge,
    int32_t multiplicity,
    double *scf_energy_out);

/* Attach AIMAll / ECP <EDF> core electron density primitives:
 * rho_EDF(r) = sum_k edf_coeff[k] * |r - R_{edf_atom[k]}|^0 * x^lx y^ly z^lz exp(-edf_exp[k] |r - R|^2) */
QTAIM_API int32_t qtaim_wfn_set_edf_primitives(
    qtaim_wfn *wfn,
    int32_t n_edf,
    const int32_t *edf_atom,
    const int32_t *edf_type,
    const double *edf_exp,
    const double *edf_coeff);

QTAIM_API int32_t qtaim_wfn_set_cumulant_modes(
    qtaim_wfn *wfn,
    int32_t n_modes,
    const double *mode_lambdas,
    const double *mode_ao_mats);

QTAIM_API int32_t qtaim_wfn_set_1e_exact_cumulant(qtaim_wfn *wfn);
/* Exchange cumulant -sum_spin |gamma_spin(r1, r2)|^2 of the single determinant fixed by the occupations (and, for
 * handles from a spin-labelled .wfx or qtaim_wfn_from_geometry, the orbital spins): occupations 0 or 2 (within 1e-6), at most one
 * singly occupied orbital without a spin label, or spin-labelled orbitals of occupation 0 or 1. Anything else
 * (fractional occupations, several unlabelled singly occupied orbitals) returns QTAIM_ERR_UNSUPPORTED and leaves
 * the handle at QTAIM_XC_UNAVAILABLE. The orbitals must be orthonormal within each spin; this call does not test it.
 * A handle withheld for a reason the occupations do not show (spin-orbit spinors, spinor channel rows,
 * non-orthonormal orbitals, unreadable pair data in the file) refuses this call as well. A refused call leaves a
 * handle with an exact 2-RDM unchanged. qtaim_wfn_set_1e_exact_cumulant refuses more than one electron.
 * qtaim_wfn_set_cumulant_modes is taken at the caller's word; with n_modes = 0 it asks for Hartree only.
 * While a handle is unavailable, qtaim_wfn_xc_info reports QTAIM_XC_UNAVAILABLE and every IQA request returns
 * QTAIM_ERR_UNSUPPORTED; explicit qtaim_wfn_set_cumulant_modes or qtaim_wfn_set_active_2rdm supply a pair density.
 * A handle from qtaim_wfn_create_gto with more than one electron carries no cumulant (QTAIM_XC_NONE, Hartree only)
 * until one is set. */
QTAIM_API int32_t qtaim_wfn_set_rhf_exchange_cumulant(qtaim_wfn *wfn);

/* Attach correlated active-space 1-RDM & chemist 2-RDM P2[p,q,r,s] (e.g. KS-SA-GASSCF / CASSCF / FCI):
 *   n_inact       : number of doubly-occupied inactive core MOs
 *   inact_mo_idx  : nullable [n_inact] 0-based MO indices (NULL => 0 .. n_inact - 1)
 *   n_act         : number of correlated active MOs
 *   act_mo_idx    : nullable [n_act] 0-based MO indices (NULL => n_inact .. n_inact + n_act - 1)
 *   ref_mo_C      : nullable [n_ref_mo * nao] reference MO matrix if wfn->no_C was rotated to NOs
 *   rdm1_act      : [n_act * n_act] spin-summed active 1-RDM (trace = N_act)
 *   rdm2_act_chem : [n_act^4] chemist (pq|rs) spin-summed active 2-RDM (trace P2[p,p,r,r] = N_act*(N_act-1);
 *                   0.5*N_act*(N_act-1) PV-scaled tensors are auto-detected and normalized)
 * Non-finite matrices, a 2-RDM trace that is neither of the two (to 1e-6 relative), or 2 n_inact + N_act differing
 * from the electron count of the handle by more than 1e-3 are refused with QTAIM_ERR_UNSUPPORTED; a handle without
 * an earlier exact 2-RDM is then unavailable. */
QTAIM_API int32_t qtaim_wfn_set_active_2rdm(
    qtaim_wfn *wfn,
    int32_t n_inact,
    const int32_t *inact_mo_idx,
    int32_t n_act,
    const int32_t *act_mo_idx,
    const double *ref_mo_C,
    const double *rdm1_act,
    const double *rdm2_act_chem);

/* Unified loader for classic .wfn, arbitrary-width free-form Wide-WFN, and .wfx / QTAIM-WFX-3.0:
 * automatically computes analytic primitive overlap S and verifies MO/NO orthonormality
 * (detecting and repairing third-party f/g/h shell permutations when present).
 * Files with small-component (four-component) spinor blocks are refused with QTAIM_ERR_UNSUPPORTED: the scalar
 * orbitals hold the large component only. Two-component spinor files load (density and kinetic energy), but unless
 * the Hamiltonian is spin free and the shells are closed (or a spin-free file carries <Active 2-RDMs>) the handle is
 * QTAIM_XC_UNAVAILABLE. So is any file whose occupations, <Molecular Orbital Spin Types>, alpha/beta electron
 * counts and <Active 2-RDMs> do not determine the pair density (see qtaim_wfn_set_rhf_exchange_cumulant); an
 * <Active 2-RDMs> section with values missing, non-finite or inconsistent is such a case.
 * A <2RDM Block> is used only with the unrelaxed (CI_UNRELAXED) 1-RDM of the same state ordinal. When the selected
 * 1-RDM is ZVEC_RELAXED (a plain load prefers it), or the ordinals differ, the file's pair density is not used: the
 * load succeeds, the handle is QTAIM_XC_UNAVAILABLE (qtaim_wfn_xc_info), and IQA requests return
 * QTAIM_ERR_UNSUPPORTED, while the density, its derivatives and the basins stay available.
 * Incomplete one-particle data are refused with QTAIM_ERR_PARSE: a block with too few or too many or non-finite
 * values, a block opened and not closed, a .wfn without END DATA, an extended .wfx without <End of WFX File>, or a
 * handle whose electron count differs from <Number of Electrons> by more than 1e-3. A file without the optional
 * markers that is cut exactly between blocks cannot be recognised. In spin-free X2C files the orbitals give the
 * determinant and its exchange, but G and E_IQA use non-relativistic operators: E_IQA is not the source energy.
 * Known limits: a self-consistent .wfx that stores a density as non-orthonormal rows (for instance a picture-change
 * corrected density) is refused with QTAIM_ERR_PARSE, because the electron count is compared with the sum of the row
 * occupations. In a .wfn the mark of an unavailable pair density is the line after END DATA: a file cut there, or
 * rewritten by a tool that stops at END DATA, loads with exchange if its occupations look like a determinant.
 * Orthonormality is judged to 1e-3. */
QTAIM_API qtaim_wfn *qtaim_wfn_load_file(
    const char *path,
    int32_t *format_out,
    double *ortho_err_out,
    int32_t *perm_repaired_out,
    int32_t *status_out);

QTAIM_API qtaim_wfn *qtaim_wfn_load_wfx(const char *wfx_path, int32_t *status_out);

typedef enum {
    QTAIM_WFX_CI_UNRELAXED = 1,
    QTAIM_WFX_ZVEC_RELAXED = 2
} qtaim_wfx_density_kind;

/* Select one <State Specific 1-RDMs> block of a scalar or supported two-component WFX.
 * wfx_state is the positive file-local ordinal in the RDM block header. Solver root and symmetry belong to
 * the producer's state metadata. QTAIM_ERR_UNSUPPORTED means the requested state/kind is absent or the file
 * representation is unsupported. QTAIM_ERR_PARSE means the records are malformed or the selection is duplicated.
 * The ordinary loader continues to prefer the first ZVEC_RELAXED block, followed by the first CI_UNRELAXED block. */
QTAIM_API qtaim_wfn *qtaim_wfn_load_wfx_state(const char *path, int32_t wfx_state, int32_t density_kind,
                                             int32_t *status_out);

/* Report the 1-RDM source selected during loading. Both outputs are required. When the original file did not
 * supply a selected 1-RDM, both outputs are zero and the function returns QTAIM_ERR_UNSUPPORTED. */
QTAIM_API int32_t qtaim_wfn_get_wfx_state(const qtaim_wfn *wfn, int32_t *wfx_state_out, int32_t *density_kind_out);

/* Load one explicitly selected state-specific 1-RDM from a four-component WFX as a density-only J^0 field.
 * This returns a distinct handle, never qtaim_wfn: its scalar output is J^0 = psi^dagger psi, formed from both
 * large and small components. wfx_state is a positive file-local <KRDM Block> ordinal; density_kind is the exact,
 * case-sensitive token in that block. There is no implicit first-block or occupation-only selection. The handle
 * retains that identity; source root/symmetry are reported only when the WFX contains matching COSCI provenance.
 * The direct field API provides rho and analytic Cartesian derivatives through order two. It does not supply the
 * relativistic kinetic operator, G/K, exchange, IQA energy, or source-solver energy. */
QTAIM_API qtaim_wfx_4c_density *qtaim_wfx_4c_density_load_state(
    const char *wfx_path, int32_t wfx_state, const char *density_kind, int32_t *status_out);
QTAIM_API void qtaim_wfx_4c_density_destroy(qtaim_wfx_4c_density *density);
QTAIM_API int32_t qtaim_wfx_4c_density_get_state(
    const qtaim_wfx_4c_density *density,
    int32_t *wfx_state_out,
    char *density_kind_out,
    int32_t density_kind_capacity,
    int32_t *source_root_out,
    int32_t *source_symmetry_out,
    double *electron_count_out,
    double *rdm_trace_out);

/* Copy the selected state's spinor 1-RDM exactly as the loader read it: element (i, j) of the file's <Real Part> and
 * <Imag Part> goes to re_out[i * n + j] and im_out[i * n + j], with spinors in the file's order. n_spinors_out is
 * required and receives n. Pass both arrays NULL to query n; otherwise both are required, and capacity, the length of
 * each, must be at least n * n (QTAIM_ERR_RANGE if not). */
QTAIM_API int32_t qtaim_wfx_4c_density_get_rdm(
    const qtaim_wfx_4c_density *density,
    int32_t *n_spinors_out,
    int32_t capacity,
    double *re_out,  /* nullable together with im_out: [n * n] */
    double *im_out); /* nullable together with re_out: [n * n] */

QTAIM_API int32_t qtaim_wfx_4c_density_xc_info(
    const qtaim_wfx_4c_density *density,
    int32_t *xc_tier_out,
    double *trunc_residual_out,
    double *lambda_c_out);

QTAIM_API int32_t qtaim_wfx_4c_density_eval_pair_density(
    const qtaim_wfx_4c_density *density,
    qtaim_int n_pts,
    const double *r1_xyz_bohr,
    const double *r2_xyz_bohr,
    double *rho2_out,
    double *rho2_hartree_out,
    double *rho2_xc_out);

/* -------------------------------------------------------------------------
 * State checks: an exported state against the source program's own data
 * ------------------------------------------------------------------------- */
/* These functions compare arrays the caller supplies; reading the source program's files is the caller's task.
 * Complex matrices are row-major, with real and imaginary parts in separate arrays, and a modulus is hypot(re, im).
 * Each function returns QTAIM_OK whenever its inputs are valid, whatever the verdict, which is in the report; invalid
 * or non-finite inputs give QTAIM_ERR_ARG. */

/* The source matrix N is given in the WFX spinor order (n x n), */
#define QTAIM_STATE_NATIVE_SPINOR 1
/* or as a real (n/2) x (n/2) Kramers-pair matrix P, expanded to N(2p, 2q) = N(2p+1, 2q+1) = P(p, q)/2 and zero
 * elsewhere: spinors 2p and 2p+1 form pair p (a spin-free density summed over spin, as for MP2 with nz = 1). */
#define QTAIM_STATE_NATIVE_KRAMERS_PAIR 2

typedef struct qtaim_state_rdm_report {
    int32_t n_spinors;
    int32_t matches;                    /* max_abs_difference <= tolerance */
    int32_t control_supplied;
    int32_t control_rejected;           /* a control was supplied and its difference exceeds the tolerance */
    double  max_abs_difference;         /* max over i, j of |W(i,j) - N(i,j)| */
    double  control_max_abs_difference; /* the same for the control; 0 when none was supplied */
    double  wfx_hermiticity;            /* max over i, j of |W(i,j) - conj(W(j,i))| */
    double  native_hermiticity;         /* the same for N */
    double  wfx_trace_re, wfx_trace_im;
    double  native_trace_re, native_trace_im;
} qtaim_state_rdm_report;

/* Spinor 1-RDM check, for any route that exports one selected state (MP2, CCSDG, COSCI, LUCIAREL): compares the WFX
 * matrix W (n x n; from qtaim_wfx_4c_density_get_rdm, for instance) with the source program's matrix N, given in
 * native_form. An optional control, a deliberately wrong matrix in the same form, must be rejected. native_im and
 * control_im may be NULL for a real matrix and must be NULL in the Kramers-pair form; control_re NULL means no
 * control. tolerance must be positive. */
QTAIM_API int32_t qtaim_state_check_rdm(
    int32_t n_spinors,
    const double *wfx_re,
    const double *wfx_im,
    int32_t native_form,
    const double *native_re,
    const double *native_im,  /* nullable */
    const double *control_re, /* nullable */
    const double *control_im, /* nullable */
    double tolerance,
    qtaim_state_rdm_report *report_out);

typedef struct qtaim_state_spectral_report {
    int32_t n_negative_occupations;
    int32_t occupations_admissible; /* negative_occupation_l1 and -occupation_min are <= occupation_bound */
    int32_t within_bound;           /* residual_max and residual_frobenius <= residual_bound */
    int32_t n_negative_weights;
    double  occupation_min, occupation_max;
    double  negative_occupation_l1; /* minus the sum of the negative occupations */
    double  residual_max;           /* max over i, j of |R(i,j) - D(i,j)|, with R = V diag(occupations) V^H */
    double  residual_frobenius;     /* Frobenius norm of R - D */
    double  residual_bound;         /* 100 DBL_EPSILON n max(1, max over i, j of |D(i,j)|) */
    double  negative_weight_sum;    /* sum of the negative channel weights */
} qtaim_state_spectral_report;

/* Spectral check (COSCI): the recorded natural occupations and natural spinors must rebuild the source 1-RDM D
 * (n x n). V is n x n_support, row-major (V(i,k) at v[i * n_support + k]), with 1 <= n_support <= n. weights are the
 * signed channel weights (n_weights >= 0, NULL when n_weights is 0); their negative entries are counted and summed.
 * occupation_bound must be positive. */
QTAIM_API int32_t qtaim_state_check_spectral(
    int32_t n,
    int32_t n_support,
    const double *d_re,
    const double *d_im,
    const double *v_re,
    const double *v_im,
    const double *occupations,
    double occupation_bound,
    int32_t n_weights,
    const double *weights, /* nullable when n_weights is 0 */
    qtaim_state_spectral_report *report_out);

/* Tolerances of the SCF reference check. A scaled comparison of two numbers a and b has the value
 * |a - b| / (atol + rtol max(|a|, |b|)) and passes when the maximum of its values is <= 1. The fifth tolerance bounds
 * a relative Frobenius difference directly. The numbers in brackets are the published bounds, which a NULL pointer
 * selects; a tolerance that is supplied must be finite and positive. */
typedef struct qtaim_state_scf_tolerances {
    double occupation_atol, occupation_rtol; /* pair occupations (1e-13, 1e-13) */
    double energy_atol, energy_rtol;         /* pair energies (1e-10, 1e-12) */
    double rdm_relative_frobenius;           /* primitive 1-RDMs, large and small component each (1e-12) */
    double density_atol, density_rtol;       /* density at the probe points (2e-10, 2e-11) */
} qtaim_state_scf_tolerances;

/* Every difference is the WFX side minus the native side, and the report gives its absolute value. A "_scaled" field is
 * the maximum of the scaled differences described at qtaim_state_scf_tolerances. */
typedef struct qtaim_state_scf_report {
    int32_t n_pairs;
    int32_t n_probes;
    int32_t occupations_match;  /* occupation_max_scaled <= 1 */
    int32_t energies_match;     /* energy_max_scaled <= 1 */
    int32_t rdm_match;          /* large_relative_frobenius and small_relative_frobenius <= rdm_relative_frobenius */
    int32_t density_match;      /* density_max_scaled <= 1 */
    double  occupation_max_abs, occupation_max_scaled; /* over the pairs k: |WFX n_k - native n_k| */
    double  energy_max_abs, energy_max_scaled;         /* over the pairs k: |WFX energy - native energy| */
    double  large_max_abs;                             /* max over p, q of |D_WFX(p, q) - D_native(p, q)|, large */
    double  large_relative_frobenius;                  /* ||D_WFX - D_native||_F / max(1, ||D_WFX||_F, ||D_native||_F) */
    double  small_max_abs;                             /* the same two numbers for the small component */
    double  small_relative_frobenius;
    double  density_max_abs, density_max_scaled;       /* over the probes j: |rho_WFX(j) - rho_native(j)| */
    double  wfx_electrons, native_electrons;           /* the sums of the WFX and of the native pair occupations */
} qtaim_state_scf_report;

/* SCF reference check, for a Kramers-restricted four-component SCF reference exported as Kramers pairs: compares the
 * pair occupations, the pair energies, the spin-summed primitive 1-RDMs and the density at fixed probe points of the
 * WFX with those of the source program's own orbitals.
 *
 * n_large and n_small are the numbers of primitives of the large and the small component, one shared primitive basis
 * for both sides. The caller has already unfolded the source program's contracted orbitals onto the WFX primitives, so
 * that wfx_large and native_large (and wfx_small and native_small) have the same shape [n_pairs][n_prim][4] and refer
 * to the same primitives in the same order; large_values and small_values are the primitives themselves, evaluated at
 * the probe points, [n_probes][n_prim] (the caller fixes the points). This function does no unfolding and reads no
 * files. All arrays are row-major; the four numbers of a primitive are the quaternion components Q0 to Q3 of one pair.
 * The pairs are the electronic Kramers pairs, in the same order on both sides. Occupations are in electrons (2 for a
 * filled pair), so that they sum to the electron count.
 *
 * For each side and for each component the primitive 1-RDM is D(p, q) = sum over the pairs k of n_k times the sum over
 * c = 0..3 of Q[k][p][c] Q[k][q][c], with n_k the occupation of that side's pair k. It does not change when the
 * quaternion components of a pair are rotated by a phase, (Q0, Q1) and (Q2, Q3) each as a plane rotation by that
 * phase, so the arbitrary phase of each pair cannot make a correct export fail. The density at probe j is
 * rho(j) = sum over p, q of chi_L[j][p] D_L(p, q) chi_L[j][q] plus the same sum for the small component.
 *
 * tolerances is nullable: NULL selects the published bounds named in qtaim_state_scf_tolerances, which are, for the
 * occupations 1e-13 absolute and 1e-13 relative, for the energies 1e-10 absolute and 1e-12 relative, for the
 * primitive 1-RDM relative Frobenius difference 1e-12, and for the density 2e-10 absolute and 2e-11 relative. Each
 * scaled difference is |a - b| / (atol + rtol max(|a|, |b|)) and passes when its maximum is <= 1, with the comparison
 * done on the doubles themselves.
 *
 * Every sum runs in a fixed serial order (pairs, then primitives, then probes, each in ascending index), so repeated
 * calls agree bit for bit. Memory beyond the inputs is O(n_large + n_small + n_probes): the 1-RDMs are built one row at
 * a time. The function returns QTAIM_OK for valid input, whatever the verdicts, which are in the report; a null
 * pointer, a count below 1, a size that overflows, a non-finite input or an invalid tolerance gives QTAIM_ERR_ARG, and
 * a failed allocation QTAIM_ERR_NOMEM. */
QTAIM_API int32_t qtaim_state_check_scf(
    int32_t n_pairs,
    int32_t n_large,
    int32_t n_small,
    int32_t n_probes,
    const double *wfx_occupations,    /* [n_pairs] */
    const double *native_occupations, /* [n_pairs] */
    const double *wfx_energies,       /* [n_pairs] */
    const double *native_energies,    /* [n_pairs] */
    const double *wfx_large,          /* [n_pairs][n_large][4] */
    const double *native_large,       /* [n_pairs][n_large][4] */
    const double *wfx_small,          /* [n_pairs][n_small][4] */
    const double *native_small,       /* [n_pairs][n_small][4] */
    const double *large_values,       /* [n_probes][n_large] */
    const double *small_values,       /* [n_probes][n_small] */
    const qtaim_state_scf_tolerances *tolerances, /* nullable: the published bounds */
    qtaim_state_scf_report *report_out);

/* ---- The registry of candidate selector fields (First Principles page, section 9) -----------------------------------
 * A selector is the scalar field whose gradient flow defines the atoms. A candidate is scored by five marks:
 * M1 its boundary term is the one a deformation class of the axioms produces; M2 the regional kinetic and virial
 * energies close without anomaly; M3 it is nonnegative; M4 its basins partition space and are fixed by their peaks;
 * M5 charge may cross its boundary. A mark counts when it is shown to hold or does not apply to the field;
 * an open or failed mark does not count. Five marks: green (an admissible
 * selector); four: yellow (provisional: use it only with the failed mark reported on every result); three or fewer: red
 * (a diagnostic, never an atom definition). best_case_tier is the tier if every open mark were shown. The data is
 * site/first-principles/selectors.json and the table is generated from it; the functions evaluate no field. All
 * strings are static and owned by the library. */
enum { QTAIM_MARK_NO = 0, QTAIM_MARK_YES = 1, QTAIM_MARK_NA = 2, QTAIM_MARK_OPEN = 3 };
enum { QTAIM_TIER_RED = 0, QTAIM_TIER_YELLOW = 1, QTAIM_TIER_GREEN = 2 };

typedef struct qtaim_selector_info {
    const char *id;           /* short identifier, for example "rho" or "rho_u" */
    const char *alias;        /* the project's other name for the field, or "" */
    const char *field;        /* the field in words and symbols */
    const char *slice;        /* the slice it needs: "none", "named u" or "body frame" */
    int32_t     marks[5];     /* M1..M5: QTAIM_MARK_NO, _YES, _NA or _OPEN */
    int32_t     marks_met;    /* the number of marks equal to QTAIM_MARK_YES or QTAIM_MARK_NA */
    int32_t     tier;         /* QTAIM_TIER_GREEN, _YELLOW or _RED, from marks_met */
    int32_t     best_case_tier; /* the tier if every open mark were shown to hold */
    const char *verdict;      /* "admissible", "provisional", "diagnostic" or "open" */
    const char *note;         /* a remark, or "" */
} qtaim_selector_info;

QTAIM_API int32_t qtaim_selector_count(void);
/* Copy entry `index` (0 .. count-1) into *out. QTAIM_OK, or QTAIM_ERR_ARG for a null pointer or a bad index. */
QTAIM_API int32_t qtaim_selector_get(int32_t index, qtaim_selector_info *out);
/* The index of the entry with this id, or -1 if there is none. */
QTAIM_API int32_t qtaim_selector_find(const char *id);
/* The tier that five marks give under the rule above (a pure function of the marks), or QTAIM_ERR_ARG for null. */
QTAIM_API int32_t qtaim_selector_tier_of_marks(const int32_t marks[5]);

/* Export free-form Wide-WFN (no Fortran *** column overflow) and QTAIM-WFX-3.0 */
QTAIM_API int32_t qtaim_wfn_write_wide_wfn(const qtaim_wfn *wfn, const char *path);
QTAIM_API int32_t qtaim_wfn_write_wfx3(const qtaim_wfn *wfn, const char *path);

/* QTAIM-WFX-3.0 Electromagnetic Fields, Pulses, Frequency Response RDMs & Trajectory Frames */
enum qtaim_em_envelope {
    QTAIM_EM_ENV_STATIC      = 0,
    QTAIM_EM_ENV_CW          = 1, /* A * cos(omega*(t - t0) + phase) */
    QTAIM_EM_ENV_GAUSSIAN    = 2, /* A * exp(-0.5*((t - t0)/sigma)^2) * cos(...) */
    QTAIM_EM_ENV_SIN2        = 3, /* A * sin^2(pi*(t - t0)/dur) * cos(...) inside [t0, t0+dur] */
    QTAIM_EM_ENV_TRAPEZOIDAL = 4  /* 10% ramp-up, 80% flat-top, 10% ramp-down over [t0, t0+dur] */
};

typedef struct qtaim_em_pulse_mode {
    int32_t envelope;        /* enum qtaim_em_envelope */
    double  omega_au;
    double  damping_au;
    double  t0_au;
    double  duration_au;     /* sigma (GAUSSIAN) or full pulse width (SIN2 / TRAPEZOIDAL) */
    double  phase_rad;
    double  e_re[3];
    double  e_im[3];
    double  b_re[3];
    double  b_im[3];
    double  a_re[3];
    double  a_im[3];
} qtaim_em_pulse_mode;

typedef struct qtaim_em_field_spec {
    double   efield[3];
    double   bfield[3];
    double   gauge_origin[3];
    int32_t  has_gauge_origin;
    double   vec_potential[3];
    int32_t  has_vec_potential;
    int32_t  london_giao;
    double   time_au;
    int32_t  time_step_index;
    int32_t  n_pulse_modes;
} qtaim_em_field_spec;

typedef struct qtaim_freq_response_meta {
    int32_t block_index;
    char    label[64];
    double  omega_au;
    double  damping_au;
    int32_t is_4c;
    int32_t dim;
} qtaim_freq_response_meta;

typedef struct qtaim_wfx_frame_meta {
    int32_t frame_index;
    int32_t time_step_index;
    double  time_au;
    int32_t has_nuclear_velocities;
    int32_t has_external_field;
} qtaim_wfx_frame_meta;

QTAIM_API int32_t qtaim_wfn_get_em_field(const qtaim_wfn *wfn, qtaim_em_field_spec *spec_out);
QTAIM_API int32_t qtaim_wfn_set_em_field(qtaim_wfn *wfn, const qtaim_em_field_spec *spec);
QTAIM_API int32_t qtaim_wfn_get_em_pulse_modes(
    const qtaim_wfn *wfn, int32_t *n_modes_out, int32_t capacity, qtaim_em_pulse_mode *modes_out);
QTAIM_API int32_t qtaim_wfn_set_em_pulse_modes(
    qtaim_wfn *wfn, int32_t n_modes, const qtaim_em_pulse_mode *modes);

QTAIM_API int32_t qtaim_wfx_4c_density_get_em_field(
    const qtaim_wfx_4c_density *density, qtaim_em_field_spec *spec_out);
QTAIM_API int32_t qtaim_wfx_4c_density_get_em_pulse_modes(
    const qtaim_wfx_4c_density *density, int32_t *n_modes_out, int32_t capacity, qtaim_em_pulse_mode *modes_out);

QTAIM_API int32_t qtaim_em_field_eval_point(
    const qtaim_em_field_spec *spec,
    int32_t n_modes,
    const qtaim_em_pulse_mode *modes,
    double time_au,
    const double xyz_bohr[3],
    double e_out3[3],
    double b_out3[3],
    double a_out3[3]);

QTAIM_API int32_t qtaim_wfn_freq_response_1rdm_count(const qtaim_wfn *wfn);
QTAIM_API int32_t qtaim_wfn_get_freq_response_1rdm(
    const qtaim_wfn *wfn, int32_t index, qtaim_freq_response_meta *meta_out,
    int32_t capacity, double *re_out, double *im_out);
QTAIM_API int32_t qtaim_wfn_freq_response_2rdm_count(const qtaim_wfn *wfn);
QTAIM_API int32_t qtaim_wfn_get_freq_response_2rdm(
    const qtaim_wfn *wfn, int32_t index, qtaim_freq_response_meta *meta_out,
    int32_t capacity, double *re_out, double *im_out);

QTAIM_API int32_t qtaim_wfx_4c_density_freq_response_1rdm_count(const qtaim_wfx_4c_density *density);
QTAIM_API int32_t qtaim_wfx_4c_density_get_freq_response_1rdm(
    const qtaim_wfx_4c_density *density, int32_t index, qtaim_freq_response_meta *meta_out,
    int32_t capacity, double *re_out, double *im_out);
QTAIM_API int32_t qtaim_wfx_4c_density_freq_response_2rdm_count(const qtaim_wfx_4c_density *density);
QTAIM_API int32_t qtaim_wfx_4c_density_get_freq_response_2rdm(
    const qtaim_wfx_4c_density *density, int32_t index, qtaim_freq_response_meta *meta_out,
    int32_t capacity, double *re_out, double *im_out);

QTAIM_API int32_t qtaim_wfx_frame_count(const char *wfx_path, int32_t *status_out);
QTAIM_API qtaim_wfn *qtaim_wfx_load_frame(
    const char *wfx_path, int32_t frame_index, qtaim_wfx_frame_meta *meta_out, int32_t *status_out);
QTAIM_API int32_t qtaim_wfn_get_frame_meta(
    const qtaim_wfn *wfn, qtaim_wfx_frame_meta *meta_out, double *vel_out3n);
QTAIM_API int32_t qtaim_wfn_set_nuclear_velocities(qtaim_wfn *wfn, const double *vel_3n);
QTAIM_API int32_t qtaim_wfx_4c_frame_count(const char *wfx_path, int32_t *status_out);
QTAIM_API qtaim_wfx_4c_density *qtaim_wfx_4c_load_frame(
    const char *wfx_path, int32_t frame_index, int32_t wfx_state, const char *density_kind,
    qtaim_wfx_frame_meta *meta_out, int32_t *status_out);
QTAIM_API int32_t qtaim_wfx_append_frame(
    const char *wfx_path, const qtaim_wfn *frame_wfn, const qtaim_wfx_frame_meta *meta);

QTAIM_API int32_t qtaim_wfn_nao(const qtaim_wfn *wfn);
QTAIM_API int32_t qtaim_wfn_natoms(const qtaim_wfn *wfn);
QTAIM_API double  qtaim_wfn_nelec(const qtaim_wfn *wfn);
QTAIM_API void    qtaim_wfn_destroy(qtaim_wfn *wfn);

#ifdef __cplusplus
}
#endif

#endif /* QTAIM_WFN_H */
