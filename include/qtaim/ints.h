/*
 * qtaim/ints.h — Analytical McMurchie-Davidson 1e/2e/3c/DF integrals & external providers
 *
 * Part of the libqtaim public API (umbrella header: qtaim.h).
 * SPDX-License-Identifier: MIT
 */

#ifndef QTAIM_INTS_H
#define QTAIM_INTS_H

#include "qtaim/wfn.h"

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------
 * 4. Native Analytical McMurchie-Davidson 1e & 2e Molecular Integrals
 * ------------------------------------------------------------------------- */
QTAIM_API int32_t qtaim_md_int1e(
    const qtaim_wfn *wfn,
    double *S_out,     /* [nao * nao] nullable */
    double *T_out,     /* [nao * nao] nullable */
    double *Vnuc_out); /* [nao * nao] nullable */

QTAIM_API int32_t qtaim_md_int2e_full(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    double *eri_out);  /* [nao * nao * nao * nao] chemists' (mu nu | kappa lambda) */

/* Shell-based integral handle. AOs sharing a centre, an angular momentum and an exponent list form a shell; the
 * handle holds the Hermite expansion of every primitive pair (memory O(nao^2)) and is read-only after creation, so
 * one handle may serve concurrent calls. Returns NULL for l > 8 or on allocation failure. */
typedef struct qtaim_ints qtaim_ints;

/* Screening threshold tau (hartree). A shell quartet is skipped when its Cauchy-Schwarz bound Q_ab Q_cd (J/K builds:
 * times the largest density element it multiplies) is below tau, and primitive quartets are skipped whose bounds sum
 * to less than tau per integral. For the dense integrals every element is therefore within about 2 tau of the
 * unscreened one, up to rounding. tau = 0 skips nothing. */
#define QTAIM_INTS_TAU_DEFAULT 1e-13

typedef struct qtaim_ints_stats {
    int64_t n_quartets;       /* unique shell quartets (J/K: summed over batches, same count) */
    int64_t n_screened;       /* shell quartets skipped */
    int64_t n_prim_screened;  /* primitive quartets skipped inside evaluated shell quartets */
    double  screened_bound;   /* largest bound of any skipped shell quartet */
    char    provider[40];     /* who computed the integrals: "internal" or "name version" */
} qtaim_ints_stats;

QTAIM_API qtaim_ints *qtaim_ints_create(const qtaim_wfn *wfn);
QTAIM_API void        qtaim_ints_destroy(qtaim_ints *ints);
QTAIM_API int32_t     qtaim_ints_nao(const qtaim_ints *ints);
QTAIM_API int32_t     qtaim_ints_nshells(const qtaim_ints *ints);

/* ao_out: nullable [nfunc] AO indices of the shell (not necessarily contiguous) */
QTAIM_API int32_t qtaim_ints_shell(
    const qtaim_ints *ints,
    int32_t shell,
    int32_t *l_out,
    int32_t *nfunc_out,
    int32_t *nprim_out,
    int32_t *ao_out);

/* Q_out[nshells * nshells]: |(ab|cd)| <= Q[a,b] Q[c,d] for all functions of the shells */
QTAIM_API int32_t qtaim_ints_schwarz(const qtaim_ints *ints, double *Q_out);

/* All integrals, eri_out[nao^4], threaded through ctx; results are bit-identical for any thread count */
QTAIM_API int32_t qtaim_ints_eri_dense(
    qtaim_ctx *ctx,
    const qtaim_ints *ints,
    double tau,
    double *eri_out,
    qtaim_ints_stats *stats_out /* nullable */);

/* Direct builds without nao^4 storage: J[d][mn] = sum_kl (mn|kl) D[d][kl], K[d][mn] = sum_kl (mk|nl) D[d][kl] for
 * n_dm densities, row-major [n_dm * nao * nao], D not necessarily symmetric. Screening uses the density elements a
 * quartet multiplies; tau bounds each skipped quartet, so the error of an element of J or K is a sum of such terms.
 * Bit-identical for any thread count. Memory: threads x (2 n_dm nao^2 + one quartet) beyond the handle. */
QTAIM_API int32_t qtaim_ints_jk(
    qtaim_ctx *ctx,
    const qtaim_ints *ints,
    int32_t n_dm,
    const double *D,
    double tau,
    double *J_out,                  /* nullable */
    double *K_out,                  /* nullable */
    qtaim_ints_stats *stats_out);   /* nullable */

/* Two- and three-centre Coulomb integrals over an auxiliary basis supplied by the caller (any qtaim_wfn, turned
 * into a handle with qtaim_ints_create): V_out[naux * naux] = (P|Q), out[nao * nao * naux] = (mn|P). Unscreened. */
QTAIM_API int32_t qtaim_ints_2c(const qtaim_ints *aux, double *V_out);
QTAIM_API int32_t qtaim_ints_3c(qtaim_ctx *ctx, const qtaim_ints *orb, const qtaim_ints *aux, double *out);

/* Density fitting in the Coulomb metric, (mn|kl) ~ sum_Q B[mn Q] B[kl Q]. The metric, scaled to unit diagonal, is
 * factorised by pivoted Cholesky; auxiliary functions whose pivot does not exceed lindep (> 0) are dropped as
 * linearly dependent and counted. The fitting error is measured exactly: residual r_mn = (mn|mn) - sum_Q B[mn Q]^2
 * (>= 0 up to rounding) bounds every element, |(mn|kl) - fit| <= sqrt(r_mn r_kl) <= max_residual.
 * Memory: nao^2 naux doubles. */
#define QTAIM_DF_LINDEP_DEFAULT 1e-12

typedef struct qtaim_df qtaim_df;

typedef struct qtaim_df_report {
    int32_t n_aux;                  /* auxiliary functions supplied */
    int32_t n_fit;                  /* kept; n_aux - n_fit were dropped as linearly dependent */
    double  smallest_pivot;         /* smallest kept pivot of the unit-diagonal metric */
    double  largest_dropped_pivot;  /* 0 if none was dropped */
    double  max_residual;           /* hartree */
    double  min_residual;           /* negative values show the rounding level */
} qtaim_df_report;

QTAIM_API qtaim_df *qtaim_df_create(
    qtaim_ctx *ctx,
    const qtaim_ints *orb,
    const qtaim_ints *aux,
    double lindep,
    qtaim_df_report *report_out /* nullable */);
QTAIM_API void    qtaim_df_destroy(qtaim_df *df);
QTAIM_API int32_t qtaim_df_residual(const qtaim_df *df, double *residual_out /* [nao * nao] */);
/* as qtaim_ints_jk, with the fitted integrals */
QTAIM_API int32_t qtaim_df_jk(
    qtaim_ctx *ctx,
    const qtaim_df *df,
    int32_t n_dm,
    const double *D,
    double *J_out,   /* nullable */
    double *K_out);  /* nullable */

/* The Boys function as the engine evaluates it: F_out[m_max + 1] = F_0..F_m_max(T), T >= 0, for m_max up to four
 * times the largest l in the handle, to better than 1e-14 relative (table with a bounded Taylor remainder below
 * T = 36, erf and upward recursion above). */
QTAIM_API int32_t qtaim_ints_boys(const qtaim_ints *ints, int32_t m_max, double T, double *F_out);

/* S, T and V_ne (each [nao * nao], nullable) from the handle's provider */
QTAIM_API int32_t qtaim_ints_int1e(const qtaim_ints *ints, double *S_out, double *T_out, double *Vnuc_out);

/* Optional external providers of the shell integrals. The internal engine is the default and the reference; a
 * provider is used only by a handle created with qtaim_ints_create_with_provider, and never as a fallback. The
 * library links none: a provider is a table of functions, filled by the caller or by the init symbol of a shared
 * library loaded explicitly with qtaim_ints_provider_load. Handles with a provider serve int1e, eri_shells,
 * schwarz, eri_dense and jk (shell-level screening only); two-/three-centre integrals and density fitting are
 * internal and refuse such handles.
 *
 * Contract. Function f of a shell is sum_k sum_c weights[(k * nfunc + f) * ncart + c] x^lx y^ly z^lz
 * exp(-exponents[k] r^2), r from center, ncart = (l+1)(l+2)/2 monomials with lx descending, then ly descending; all
 * normalisation is in the weights. Integral blocks are row-major in shell function order: pair_1e writes [na * nb]
 * blocks (nullable), eri_shells writes (ab|cd) into [na * nb * nc * nd]. Both must be callable concurrently on one
 * state and deterministic, and return QTAIM_OK or an error code. create returns NULL and sets *status on failure;
 * the views are valid only during the call. */
#define QTAIM_INTS_PROVIDER_ABI 1u

typedef struct qtaim_ints_shell_view {
    int32_t       l, nfunc, nprim;
    double        center[3];
    const double *exponents;   /* [nprim] */
    const double *weights;     /* [nprim * nfunc * ncart] */
} qtaim_ints_shell_view;

typedef struct qtaim_ints_provider {
    uint32_t    abi_version;   /* QTAIM_INTS_PROVIDER_ABI */
    const char *name;
    const char *version;
    void *(*create)(int32_t n_shells, const qtaim_ints_shell_view *shells, int32_t n_atoms, const double *atomic_Z,
                    const double *atom_xyz, int32_t *status);
    void (*destroy)(void *state);
    int32_t (*pair_1e)(const void *state, int32_t a, int32_t b, double *S, double *T, double *Vnuc);
    int32_t (*eri_shells)(const void *state, int32_t a, int32_t b, int32_t c, int32_t d, double *out);
} qtaim_ints_provider;

typedef int32_t (*qtaim_ints_provider_init_fn)(qtaim_ints_provider *provider_out);
typedef struct qtaim_ints_provider_dso qtaim_ints_provider_dso;

/* init_symbol NULL: "qtaim_ints_provider_init". Unload only after every handle using the provider is destroyed. */
QTAIM_API qtaim_ints_provider_dso *qtaim_ints_provider_load(
    const char *dso_path,
    const char *init_symbol,
    qtaim_ints_provider *provider_out,
    int32_t *status_out);
QTAIM_API void qtaim_ints_provider_unload(qtaim_ints_provider_dso *dso);

QTAIM_API qtaim_ints *qtaim_ints_create_with_provider(
    const qtaim_wfn *wfn,
    const qtaim_ints_provider *provider,
    int32_t *status_out /* nullable */);
QTAIM_API const char *qtaim_ints_provider_name(const qtaim_ints *ints);

/* (ab|cd) of one shell quartet, row-major out[na * nb * nc * nd] in the AO order of qtaim_ints_shell */
QTAIM_API int32_t qtaim_ints_eri_shells(
    const qtaim_ints *ints,
    int32_t a,
    int32_t b,
    int32_t c,
    int32_t d,
    double *out);

#ifdef __cplusplus
}
#endif

#endif /* QTAIM_INTS_H */
