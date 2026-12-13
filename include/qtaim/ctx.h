/*
 * qtaim/ctx.h — Context lifecycle, Three-Tier linear algebra & Boys batch evaluator
 *
 * Part of the libqtaim public API (umbrella header: qtaim.h).
 * SPDX-License-Identifier: MIT
 */

#ifndef QTAIM_CTX_H
#define QTAIM_CTX_H

#include "qtaim/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------
 * 1. Version, Conventions Metadata, & Reentrant Context Lifecycle
 * ------------------------------------------------------------------------- */
QTAIM_API int32_t qtaim_version_major(void);
QTAIM_API int32_t qtaim_version_minor(void);
QTAIM_API int32_t qtaim_version_patch(void);
QTAIM_API int32_t qtaim_has_openmp(void);
QTAIM_API int32_t qtaim_linalg_tier(void);
QTAIM_API int32_t qtaim_shell_ncomp(int32_t l, int32_t cart);

/* Canonical Keith 1..84 (s..i) <-> (lx, ly, lz) mapping (CONVENTIONS.md Section 4.2) */
QTAIM_API int32_t qtaim_keith_type_to_lxyz(int32_t ptype, int32_t *lxyz_out3);
QTAIM_API int32_t qtaim_lxyz_to_keith_type(int32_t lx, int32_t ly, int32_t lz);

/* n_threads <= 0 uses every processor the system reports (4 where it reports none); n_threads == 1 runs serially. */
QTAIM_API qtaim_ctx *qtaim_ctx_create(int32_t backend, int32_t n_threads);
QTAIM_API int32_t    qtaim_ctx_set_custom_executor(qtaim_ctx *ctx, qtaim_executor_fn exec_fn, void *user_pool);
QTAIM_API int32_t    qtaim_ctx_backend(const qtaim_ctx *ctx);
QTAIM_API int32_t    qtaim_ctx_num_threads(const qtaim_ctx *ctx);
QTAIM_API void       qtaim_ctx_destroy(qtaim_ctx *ctx);

/* -------------------------------------------------------------------------
 * 2. Three-Tier Linear Algebra (System BLAS/LAPACK -> Fetch -> C17 Mathlib)
 * ------------------------------------------------------------------------- */
/* Row-major C[m x n] = alpha * op(A)[m x k] * op(B)[k x n] + beta * C[m x n] */
QTAIM_API int32_t qtaim_dgemm(
    int32_t trans_a,
    int32_t trans_b,
    int32_t m,
    int32_t n,
    int32_t k,
    double alpha,
    const double *A,
    const double *B,
    double beta,
    double *C);

/* Real symmetric eigensolver (ascending evals[n], row-major evecs[n*n] with V[:,j] = eigenvector j) */
QTAIM_API int32_t qtaim_dsyev(
    int32_t n,
    const double *A_sym,
    double *evals_out,
    double *evecs_out);

/* Zero-_Complex Hermitian eigensolver (H = A_re + i A_im, evals[n] ascending, U_re[n*n], U_im[n*n]). Up to 1.7.0
 * this and qtaim_quat_eig could lose an eigenvalue of a matrix with a repeated or nearly repeated eigenvalue and
 * return QTAIM_OK (see README, Changes in 1.7.1). */
QTAIM_API int32_t qtaim_hermitian_eig(
    int32_t n,
    const double *A_re,
    const double *A_im,
    double *evals_out,
    double *U_re_out,
    double *U_im_out);

/* Zero-_Complex Quaternion Kramers Hermitian eigensolver (Q = Q0 + i Q1 + j Q2 + k Q3):
 * returns n Kramers-pair eigenvalues evals_out[n] and quaternion eigenvectors Q_vecs_out[4 * n * n]. */
QTAIM_API int32_t qtaim_quat_eig(
    int32_t n,
    const double *Q_blocks4, /* [4 * n * n]: Q0 (sym), Q1, Q2, Q3 (skew-sym) */
    double *evals_out,
    double *Q_vecs_out);

/* Cholesky SPD linear solver A * X = B (row-major A[n*n], B[n*nrhs], X_out[n*nrhs]) */
QTAIM_API int32_t qtaim_cholesky_solve(
    int32_t n,
    int32_t nrhs,
    const double *A_spd,
    const double *B_rhs,
    double *X_out);

/* -------------------------------------------------------------------------
 * 3. Boys Function, Wavefunctions, .wfn / Wide-WFN / QTAIM-WFX-3.0, & <EDF>
 * ------------------------------------------------------------------------- */
QTAIM_API int32_t qtaim_boys_batch(
    int32_t m_max,
    qtaim_int n_pts,
    const double *T_arr,
    double *F_out);

#ifdef __cplusplus
}
#endif

#endif /* QTAIM_CTX_H */
