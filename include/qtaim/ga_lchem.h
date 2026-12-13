/*
 * qtaim/ga_lchem.h — G_{4,4,0} Schwinger-Bader algebra, sector plugins, 15-rung L_chem & MC-QTAIM
 *
 * Part of the libqtaim public API (umbrella header: qtaim.h).
 * SPDX-License-Identifier: MIT
 */

#ifndef QTAIM_GA_LCHEM_H
#define QTAIM_GA_LCHEM_H

#include "qtaim/basin.h"

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------
 * 10. G_{4+M_F,4+M_F,0|M_B,M_B} Schwinger-Bader Core, Dyadic <-> Witt
 *     Isomorphism, Auto-Telescoping Compton Horizon, & Sector Plugins
 * ------------------------------------------------------------------------- */
#define QTAIM_GA44_DIM       256
#define QTAIM_PLUGIN_ABI_V1  1u

/* Explicitly tagged 2-body XC / cumulant tiers (CONVENTIONS.md Section 6, Principle 5) */
enum qtaim_xc_tier {
    QTAIM_XC_NONE          = 0, /* Hartree only / 1e exact */
    QTAIM_XC_EXACT_2RDM    = 1, /* Exact inactive + active 2-RDM cumulant (KS/KR-SA-GASSCF, FCI) */
    QTAIM_XC_LOWRANK_MODES = 2, /* Low-rank Cholesky / DF / natural-geminal modes + honest residual */
    QTAIM_XC_KS_DFT        = 3, /* Semilocal/hybrid Kohn-Sham DFT adapter (never conflated with 2-RDM) */
    QTAIM_XC_HF_EXCHANGE   = 4, /* Single-determinant RHF/ROHF/UHF Fock exchange cumulant */
    QTAIM_XC_UNAVAILABLE   = 5  /* The data do not determine the pair density: IQA requests return QTAIM_ERR_UNSUPPORTED */
};

/* Auto-telescoping Schwinger-Bader horizon selector (lambda_C = 0 on L_BO; 1/c on L_chem) */
enum qtaim_horizon_mode {
    QTAIM_HORIZON_AUTO    = 0,
    QTAIM_HORIZON_SHARP   = 1, /* Heaviside zero-flux basin (lambda_C = 0) */
    QTAIM_HORIZON_COMPTON = 2  /* Furry Compton POVM + Erf-Maxwell (lambda_C = 1/c) */
};

/* Sector plugin capability flags */
enum qtaim_plugin_caps {
    QTAIM_PCAP_WITT_1RDM      = (1u << 0),
    QTAIM_PCAP_EXACT_2RDM     = (1u << 1),
    QTAIM_PCAP_LOWRANK_MODES  = (1u << 2),
    QTAIM_PCAP_KS_DFT         = (1u << 3),
    QTAIM_PCAP_RELATIVISTIC   = (1u << 4),
    QTAIM_PCAP_NONBO_WEYL     = (1u << 5),
    QTAIM_PCAP_PERIODIC_BLOCH = (1u << 6)
};

/* Fixed 256-blade West-Coast G_{4,4,0} multivector (+1,-1,-1,-1, +1,-1, +1,+1):
 * bitmask b in 0..255 represents canonical ordered wedge product of g_0 .. g_7. */
typedef struct qtaim_mv44 {
    double c[QTAIM_GA44_DIM];
} qtaim_mv44;

typedef struct qtaim_plugin_dso qtaim_plugin_dso;

/* Polynomial-scaling osp(2 M_F | 2 M_B) -> G_{4,4,0} sector plugin vtable */
typedef struct qtaim_sector_plugin {
    uint32_t    abi_version;        /* QTAIM_PLUGIN_ABI_V1 */
    const char *name;               /* e.g. "dirac_4c_krgas", "pyscf_manybody", "cp2k_quickstep" */
    int32_t     m_fermi;            /* M_F fermionic Witt pairs in G_{M_F, M_F, 0} */
    int32_t     m_bose;             /* M_B bosonic Weyl pairs in W_{M_B, M_B} */
    int32_t     xc_tier;            /* enum qtaim_xc_tier */
    int32_t     horizon_mode;       /* enum qtaim_horizon_mode */
    uint32_t    capabilities;       /* bitwise OR of enum qtaim_plugin_caps */
    double      xc_trunc_residual;  /* raw unforced cumulant trace residual for LOWRANK_MODES */
    void       *provider_ctx;

    /* Project osp(2 M_F | 2 M_B) state into a qtaim_wfn* handle (1-RDM + tagged cumulant + <EDF>) */
    int32_t   (*build_wfn)(void *pctx, qtaim_ctx *ctx, qtaim_wfn **wfn_out);

    /* Optional provider-supplied body-frame scalar/current jet. Its field definition and status
     * belong to the provider; this callback alone does not define an all-particle MC-QTAIM Gamma
     * or connect the field to QTAIM critical-point/basin analysis. */
    int32_t   (*eval_osmotic_ga44)(
        void *pctx,
        qtaim_int n_pts,
        const double *xyz_pts,
        double *gamma_osm_out,
        double *grad_gamma_out,
        qtaim_mv44 *mv_current_out);

    /* Optional symplectic Weyl W_{M_B, M_B} bosonic nuclear/phonon/cavity moments {occ, <q>, <p>} */
    int32_t   (*fetch_weyl_moments)(void *pctx, int32_t *n_modes_out, double *moments_out3);

    void      (*destroy)(void *pctx);
} qtaim_sector_plugin;

typedef int32_t (*qtaim_plugin_init_fn)(qtaim_sector_plugin *out_plugin);

/* West-Coast G_{4,4,0} multivector algebra (+1,-1,-1,-1, +1,-1, +1,+1) */
QTAIM_API int32_t qtaim_ga44_metric_sig(int32_t *sig_out8);
QTAIM_API void    qtaim_mv44_zero(qtaim_mv44 *out);
QTAIM_API void    qtaim_mv44_scalar(double s, qtaim_mv44 *out);
QTAIM_API int32_t qtaim_mv44_blade(uint32_t mask, double coeff, qtaim_mv44 *out);
QTAIM_API int32_t qtaim_mv44_gp(const qtaim_mv44 *A, const qtaim_mv44 *B, qtaim_mv44 *out);
QTAIM_API int32_t qtaim_mv44_wedge(const qtaim_mv44 *A, const qtaim_mv44 *B, qtaim_mv44 *out);
QTAIM_API int32_t qtaim_mv44_lcontract(const qtaim_mv44 *A, const qtaim_mv44 *B, qtaim_mv44 *out);
QTAIM_API int32_t qtaim_mv44_reverse(const qtaim_mv44 *A, qtaim_mv44 *out);
QTAIM_API int32_t qtaim_mv44_commutator(const qtaim_mv44 *A, const qtaim_mv44 *B, qtaim_mv44 *out);

/* Conformal G_{1,1,0} null Witt pair (e_o, e_inf) & Bader virial bivector D_vir = e_o ^ e_inf */
QTAIM_API int32_t qtaim_mv44_null_conformal(
    qtaim_mv44 *eo_out,
    qtaim_mv44 *einf_out,
    qtaim_mv44 *dvir_out);

/* Bijective Isomorphism: 3x3 Gibbs Dyadic M[9] <-> G_{3,3,0}^+ Grade-2 Witt Bivector B_M in G_{4,4,0}
 *   B_M = 0.5 * sum_{i,j=1}^3 M_{ij} (w_i ^ w^j),  [B_A, B_B] == B_{[A, B]},  Tr(M) recovered exactly. */
QTAIM_API int32_t qtaim_dyadic3x3_to_witt44(const double *M9, qtaim_mv44 *B_out);
QTAIM_API int32_t qtaim_witt44_to_dyadic3x3(const qtaim_mv44 *B_in, double *M9_out, double *trace_out);

/* Faraday bivector F = E + c I_4 B and Maxwell observables from -F v F/(8 pi).
 * T_dyadic9_out is the row-major traction stress sigma_ij. With metric (+---)
 * and x^0 = c t, the outward field momentum flux is T_EM^ij = -sigma_ij. */
QTAIM_API int32_t qtaim_maxwell_faraday_stress44(
    const double *E3,
    const double *B3,
    double c_au,
    qtaim_mv44 *F_out,
    double *lagrangian_em_out,
    double *energy_dens_out,
    double *poynting3_out,
    double *T_dyadic9_out);

/* Origin-covariant charged-basin dipole D_A = d_raw + Q_A e_o under rotor T_{-Y0} = 1 + 0.5 Y0 ^ e_inf */
QTAIM_API int32_t qtaim_covariant_dipole44(
    const double *d_raw3,
    double Q_net,
    const double *shift_Y3,
    qtaim_mv44 *D_orig_out,
    qtaim_mv44 *D_shifted_out,
    double *d_shifted3_out);

/* Madelung-Takabayasi-Hestenes 4c polar spinor decomposition in G_{1,3,0}^+ (zero _Complex):
 * returns the electron-sector density Gamma_e = J^0 = |psi_L|^2 + |psi_S|^2 >= 0. It may vanish
 * at nodes and is not the mass-weighted all-particle MC-QTAIM field. */
QTAIM_API int32_t qtaim_dirac_polar_mth(
    const double *spinor_even8,
    double *gamma_osm_out,
    double *sigma_bar_out,
    double *omega_ps_out,
    double *rho0_out,
    double *beta_yt_out,
    double *current4_out,
    double *rotor_even8_out);

/* Auto-telescoping Compton Erf-Maxwell kernel & Furry POVM skin (lambda_C = 0 -> sharp L_BO Bader) */
QTAIM_API double  qtaim_resolve_horizon_lambda_c(int32_t horizon_mode, uint32_t plugin_caps, double c_au);
QTAIM_API int32_t qtaim_compton_erf_coulomb(double r, double lambda_c, double *phi_out, double *e_rad_out);
QTAIM_API double  qtaim_compton_povm_weight(double s_signed, double mean_curv_H, double lambda_c);

/* Tagged XC metadata & dual static/DSO sector-plugin loaders (dlopen / LoadLibraryA) */
QTAIM_API int32_t qtaim_wfn_set_xc_metadata(qtaim_wfn *wfn, int32_t xc_tier, double trunc_residual, double lambda_c);
QTAIM_API int32_t qtaim_wfn_xc_info(const qtaim_wfn *wfn, int32_t *xc_tier_out, double *trunc_residual_out, double *lambda_c_out);
QTAIM_API qtaim_wfn *qtaim_wfn_from_sector_plugin(qtaim_ctx *ctx, const qtaim_sector_plugin *plugin, int32_t *status_out);
QTAIM_API qtaim_plugin_dso *qtaim_plugin_load_dso(const char *dso_path, const char *init_symbol, qtaim_sector_plugin *plugin_out, int32_t *status_out);
QTAIM_API void    qtaim_plugin_unload_dso(qtaim_plugin_dso *dso, qtaim_sector_plugin *plugin_inout);

/* -------------------------------------------------------------------------
 * 10. 15-Rung L_chem Summit Model for H2+ & HD+ (v1.5.0)
 * ------------------------------------------------------------------------- */
enum qtaim_lchem_rung_flags {
    QTAIM_LCHEM_BO_ONLY     = 0u,
    QTAIM_LCHEM_E_PAR       = (1u << 0),
    QTAIM_LCHEM_E_PERP      = (1u << 1),
    QTAIM_LCHEM_B_STATIC    = (1u << 2),
    QTAIM_LCHEM_E_OMEGA     = (1u << 3),
    QTAIM_LCHEM_MASS_DBOC   = (1u << 4),
    QTAIM_LCHEM_NUCLEI_3B   = (1u << 5),
    QTAIM_LCHEM_FINITE_SIZE = (1u << 6),
    QTAIM_LCHEM_DIRAC       = (1u << 7),
    QTAIM_LCHEM_DIRAC_B     = (1u << 8),
    QTAIM_LCHEM_MOMENTS     = (1u << 9),
    QTAIM_LCHEM_ROT_MAG     = (1u << 10),
    QTAIM_LCHEM_DIRAC_NUC   = (1u << 11),
    QTAIM_LCHEM_MIXED_OPT   = (1u << 12),
    QTAIM_LCHEM_CAVITY      = (1u << 13),
    QTAIM_LCHEM_QED_LAMB    = (1u << 14),
    QTAIM_LCHEM_ALL_MAX     = 0x7FFFu
};

typedef struct qtaim_h2p_lchem_params {
    int32_t  is_hd_plus;     /* 0 = H2+, 1 = HD+ */
    uint32_t rung_flags;     /* bitmask of enum qtaim_lchem_rung_flags */
    int32_t  J_rot;          /* rotational angular momentum J >= 0 */
    double   R_bohr;         /* internuclear distance R > 0.15; QED flag requires R <= 7 bohr */
    double   F_z_au;         /* static axial electric field */
    double   F_x_au;         /* static transverse electric field */
    double   B_z_au;         /* static axial magnetic induction */
    double   omega_au;       /* optical driving frequency */
    double   gamma_damp_au;  /* resonant Lorentzian damping */
    double   lambda_cav_au;  /* Pauli-Fierz cavity coupling strength */
    double   omega_cav_au;   /* quantized cavity mode frequency */
    double   c_au;           /* speed of light (<= 0 uses QTAIM_C_AU) */
} qtaim_h2p_lchem_params;

typedef struct qtaim_h2p_lchem_result {
    double E_BO;
    double alpha_par;
    double alpha_perp;
    double E_DBOC;
    double E_nonBO_shift;
    double N_atom1;
    double N_atom2;
    double z_bcp;
    double rho_bcp;
    double lap_bcp;
    double E_fns;
    double E_Dirac_shift;
    double E_recoil_rel;
    double E_QED_tot; /* fixed-nucleus electronic O(alpha^3) Bethe-log radiative contact term only */
    double E_cavity_PF;
    double E_total_max;
    double E_IQA_atom1;
    double E_IQA_atom2;
    double re_alpha_w;
    double im_alpha_w;
    double beta_zzz;
    double alpha_prime_xy;
    double delta_g_par_ppm;
    double delta_g_perp_ppm;
    double bF_1_MHz;
    double bF_2_MHz;
    double NQCC_D_kHz;
    double g_rot;
    double n_photon;
    double g_super_norm;
} qtaim_h2p_lchem_result;

/* Sign convention of this model: a positive F_z (F_x) draws the electron toward +z (+x), toward atom 2.
 * Populations: the zero-flux surface of the first-order density is followed from the bond critical point and
 * both atoms are integrated independently; N_atom1 + N_atom2 - 1 is not forced.
 * NaN marks what the model cannot supply:
 *  - E_DBOC (MASS_DBOC or NUCLEI_3B): not computed; hence E_total_max;
 *  - HD+ with NUCLEI_3B: the finite-mass g/u asymmetry, hence every quantity that depends on the density;
 *  - F_x and F_z both nonzero: the surface is not one of revolution, so no populations;
 *  - F_x nonzero: no bond-critical-point values;
 *  - an F_z so strong (or R so large) that the first-order density has no bond critical point or no surface
 *    reaching the density tail: no BCP, populations or atomic energies;
 *  - E_IQA_atom1/2: whenever a requested term has no basin partition (transverse field, B^2 diamagnetic,
 *    DBOC, mass-velocity, recoil, rotation, cavity). Otherwise they are the one-electron IQA energies plus
 *    each nucleus' contact terms, and their sum is not forced onto E_total_max.
 * The B-field g-shift anisotropy (DIRAC_B), the rotational g factor (ROT_MAG) and the recoil expression
 * (DIRAC_NUC) contain coefficients with no cited derivation; qtaim_h2p_lchem_diag.empirical_flags marks them. */
typedef struct qtaim_h2p_lchem_diag {
    double   N_residual;        /* N_atom1 + N_atom2 - 1, as computed */
    double   N_error_estimate;  /* embedded error estimate of the surface-direction quadrature */
    double   E_el_atom1;        /* one-electron IQA energy of the density (NaN if F_x != 0) */
    double   E_el_atom2;
    double   E_el_residual;     /* E_el_atom1 + E_el_atom2 - (E_BO - alpha_par F_z^2 / 2); O(F_z^4) */
    double   E_IQA_residual;    /* E_IQA_atom1 + E_IQA_atom2 - E_total_max */
    double   surface_eta_end;   /* eta of the surface at large xi */
    double   surface_xi_frozen; /* beyond this xi (negligible density) eta is held constant */
    uint32_t unsupported_flags; /* requested rungs with outputs returned as NaN */
    uint32_t empirical_flags;   /* requested rungs whose values contain uncited coefficients */
} qtaim_h2p_lchem_diag;

QTAIM_API int32_t qtaim_h2p_lchem_max_diag(
    const qtaim_h2p_lchem_params *params,
    qtaim_h2p_lchem_result *out_res,
    qtaim_h2p_lchem_diag *diag_out /* may be NULL */);

/* out_diag10: the members of qtaim_h2p_lchem_diag in order */
QTAIM_API int32_t qtaim_h2p_lchem_max_diag_flat(
    int32_t is_hd_plus,
    uint32_t rung_flags,
    int32_t J_rot,
    const double *dials9,
    double *out_diag10);

QTAIM_API int32_t qtaim_h2p_lchem_max(
    const qtaim_h2p_lchem_params *params,
    qtaim_h2p_lchem_result *out_res);

QTAIM_API int32_t qtaim_h2p_lchem_max_flat(
    int32_t is_hd_plus,
    uint32_t rung_flags,
    int32_t J_rot,
    const double *dials9,
    double *out_buf30);

/* =========================================================================
 * Multicomponent Non-Born-Oppenheimer (MC-QTAIM) Prototype (<Non-BO Quantum Species>)
 * =========================================================================
 * Implements Gamma_MC(r) = sum_s (m_e / m_s) rho_s^(1)(r) >= 0 with explicit species
 * metadata, exchange statistics, mass factors, RDM normalization, and per-species
 * kinetic/basin results kept strictly distinct from qtaim_atom_result.
 * Note: "gamma_MC" carries QTAIM_TIER_RED (best-case GREEN) in the First Principles
 * selector registry (qtaim_selector_find("gamma_MC")), reported on every result.
 */
#define QTAIM_MC_MAX_SPECIES 16

enum qtaim_mc_stats {
    QTAIM_MC_FERMION         = 1,
    QTAIM_MC_BOSON           = 2,
    QTAIM_MC_DISTINGUISHABLE = 3
};

enum qtaim_mc_rdm_norm {
    QTAIM_MC_NORM_PARTICLE_COUNTING = 1,
    QTAIM_MC_NORM_UNIT              = 2
};

typedef struct qtaim_mc_state qtaim_mc_state;

typedef struct qtaim_mc_state_info {
    char    coordinate_frame[64];
    int32_t rdm_norm;             /* enum qtaim_mc_rdm_norm */
    int32_t selector_tier;        /* QTAIM_TIER_RED from qtaim_selector_find("gamma_MC") */
    int32_t has_electrons;
    int32_t n_quantum_species;    /* non-electronic quantum species count */
    int32_t total_species;        /* (has_electrons ? 1 : 0) + n_quantum_species */
    double  n_electrons;
    double  tr_gamma_mc;          /* analytic sum_s (m_e / m_s) tr_s */
} qtaim_mc_state_info;

typedef struct qtaim_mc_species_info {
    char    symbol[32];
    double  mass_me;              /* M_s / m_e > 0 */
    double  charge;               /* Z_s */
    double  spin;                 /* I_s >= 0 */
    int32_t statistics;           /* enum qtaim_mc_stats */
    int32_t is_callback;          /* 1 when supplied via qtaim_density_source callback, 0 for GTO */
    int32_t n_prims;
    int32_t n_orb;
    double  n_particles;
    double  tr_rdm1;              /* analytic Tr(Gamma_s^(1) S_s) for GTO, else n_particles */
    int32_t has_ea_2rdm;
    int32_t ea_n_e_orb;
    int32_t ea_n_sp_orb;
    double  tr_ea_2rdm;           /* analytic trace when electron-species pair 2-RDM is attached */
} qtaim_mc_species_info;

typedef struct qtaim_mc_species_basin {
    char    symbol[32];
    double  mass_weight;          /* m_e / m_s */
    double  N_s;                  /* raw int_{Omega} rho_s^(1)(r) d^3r (never rescaled) */
    double  Gamma_N_s;            /* (m_e / m_s) * N_s contribution to Gamma_N */
    double  G_s;                  /* int_{Omega} G_s(r) d^3r (NAN if no kinetic callback) */
    double  K_s;                  /* int_{Omega} K_s(r) d^3r (NAN if no kinetic callback) */
    double  L_s;                  /* K_s - G_s = -(1/(4 m_s)) int_{Omega} Delta rho_s^(1) d^3r */
} qtaim_mc_species_basin;

typedef struct qtaim_mc_basin_result {
    int32_t attractor_index;
    int32_t atom_index;
    int32_t converged;
    int32_t selector_tier;        /* QTAIM_TIER_RED */
    double  attractor_xyz[3];
    double  Gamma_N;              /* raw int_{Omega} Gamma_MC(r) d^3r */
    double  volume;               /* int_{Omega, rho>=cutoff} d^3r */
    double  G_mc;                 /* sum_s G_s */
    double  K_mc;                 /* sum_s K_s */
    double  L_mc;                 /* K_mc - G_mc */
    double  component_sum_N_diff; /* (sum_s Gamma_N_s) - Gamma_N */
    int32_t n_species;
    qtaim_mc_species_basin species[QTAIM_MC_MAX_SPECIES];
} qtaim_mc_basin_result;

typedef struct qtaim_mc_report {
    int32_t selector_tier;        /* QTAIM_TIER_RED */
    int32_t n_basins;
    int32_t n_unconverged_basins;
    int32_t n_species;
    int32_t n_sample_points;
    double  sum_Gamma_N;
    double  ref_Gamma_N;
    double  closure_residual_Gamma_N;
    double  sum_N_species[QTAIM_MC_MAX_SPECIES];
    double  ref_N_species[QTAIM_MC_MAX_SPECIES];
    double  sum_L_species[QTAIM_MC_MAX_SPECIES];
    double  sum_L_mc;
    qtaim_density_basins_report bk_report;
} qtaim_mc_report;

QTAIM_API qtaim_mc_state *qtaim_mc_state_create(
    const char *coordinate_frame,
    int32_t rdm_norm,
    int32_t *status_out);

/* Parse a .wfx file / memory buffer containing optional electronic orbitals and
 * <Non-BO Quantum Species> ... </Non-BO Quantum Species>. */
QTAIM_API qtaim_mc_state *qtaim_mc_state_load_file(
    const char *wfx_path,
    int32_t *status_out);

QTAIM_API qtaim_mc_state *qtaim_mc_state_load_buffer(
    const char *buf,
    size_t len,
    int32_t *status_out);

QTAIM_API void qtaim_mc_state_destroy(qtaim_mc_state *mc);

/* Attach an external borrowed electronic qtaim_wfn* (caller keeps ownership and must outlive mc),
 * or an arbitrary density/kinetic callback source (including 4-component qtaim_wfx_4c_density). */
QTAIM_API int32_t qtaim_mc_state_attach_electrons_wfn(
    qtaim_mc_state *mc,
    const qtaim_wfn *wfn_borrowed);

QTAIM_API int32_t qtaim_mc_state_attach_electrons_source(
    qtaim_mc_state *mc,
    const qtaim_density_source *source,
    qtaim_kinetic_eval_fn kinetic_eval,
    void *kinetic_user,
    qtaim_int kinetic_n_scratch,
    double n_electrons);

/* Add a quantum nuclear / exotic species in Cartesian GTO basis with natural-orbital (occ, mo_C)
 * OR full primitive-basis symmetric 1-RDM (gamma_prim [n_prims * n_prims]). One of {mo_occ/mo_C, gamma_prim}
 * must be non-NULL; both are NOT supplied simultaneously. */
QTAIM_API int32_t qtaim_mc_state_add_species_gto(
    qtaim_mc_state *mc,
    const char *symbol,
    double mass_me,
    double charge,
    double spin,
    int32_t statistics,
    double n_particles,
    int32_t n_prims,
    const double *center_xyz,     /* [3 * n_prims] */
    const int32_t *prim_type,     /* [n_prims], Keith 1..84 */
    const double *prim_exp,       /* [n_prims], > 0 */
    int32_t n_orb,                /* 0 when using gamma_prim directly */
    const double *mo_occ,         /* [n_orb], nullable */
    const double *mo_C,           /* [n_orb * n_prims], nullable */
    const double *gamma_prim);    /* [n_prims * n_prims], nullable */

/* Add an arbitrary quantum species backed by a user qtaim_density_source + optional kinetic callback. */
QTAIM_API int32_t qtaim_mc_state_add_species_source(
    qtaim_mc_state *mc,
    const char *symbol,
    double mass_me,
    double charge,
    double spin,
    int32_t statistics,
    double n_particles,
    const qtaim_density_source *source,
    qtaim_kinetic_eval_fn kinetic_eval,
    void *kinetic_user,
    qtaim_int kinetic_n_scratch);

/* Attach an electron-species pair 2-RDM tensor [n_e_orb^2 * n_sp_orb^2] (chemist notation) to species idx. */
QTAIM_API int32_t qtaim_mc_state_set_species_ea_2rdm(
    qtaim_mc_state *mc,
    int32_t quantum_species_idx,
    int32_t n_e_orb,
    int32_t n_sp_orb,
    const double *gamma_ea);

QTAIM_API int32_t qtaim_mc_state_get_info(
    const qtaim_mc_state *mc,
    qtaim_mc_state_info *info_out);

QTAIM_API int32_t qtaim_mc_state_get_species_info(
    const qtaim_mc_state *mc,
    int32_t total_species_idx,
    qtaim_mc_species_info *info_out);

/* Expose Gamma_MC = sum_s (m_e/m_s) rho_s^(1) and total mass-weighted kinetic (G_mc, K_mc)
 * as standard thread-safe QTAIM callbacks for CP search, BK flow, and multipole approx density. */
QTAIM_API int32_t qtaim_mc_state_as_density_source(
    const qtaim_mc_state *mc,
    qtaim_density_source *source_out);

QTAIM_API int32_t qtaim_mc_state_as_kinetic_source(
    const qtaim_mc_state *mc,
    qtaim_kinetic_eval_fn *eval_out,
    qtaim_int *n_scratch_out);

/* Evaluate total Gamma_MC jet and per-species breakdown at xyz. Out buffers are nullable;
 * when non-NULL, rho_species_out/G_species_out/K_species_out hold info.total_species doubles. */
QTAIM_API int32_t qtaim_mc_state_eval_point(
    const qtaim_mc_state *mc,
    const double xyz[3],
    double *gamma_mc_out,
    double grad_out[3],
    double hess_out[9],
    double *rho_species_out,
    double *G_species_out,
    double *K_species_out);

/* Integrate zero-flux basins defined by grad Gamma_MC . n = 0 using Biegler-Koenig flow
 * and accumulate every species' raw N_s, G_s, K_s, L_s over the shared Gamma_MC partition. */
QTAIM_API int32_t qtaim_mc_integrate_basins(
    qtaim_ctx *ctx,
    const qtaim_mc_state *mc,
    const qtaim_cp_search_options *cp_options,
    const qtaim_basin_flow_options *flow_options,
    int32_t max_basins,
    qtaim_mc_basin_result *basins_out,
    qtaim_mc_report *report_out);

#ifdef __cplusplus
}
#endif

#endif /* QTAIM_GA_LCHEM_H */
