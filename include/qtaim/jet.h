/*
 * qtaim/jet.h — Analytical AO & density jets (up to 6th order) and batch evaluators
 *
 * Part of the libqtaim public API (umbrella header: qtaim.h).
 * SPDX-License-Identifier: MIT
 */

#ifndef QTAIM_JET_H
#define QTAIM_JET_H

#include "qtaim/wfn.h"

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------
 * 5. Analytic Density, Gradient, Hessian, Kinetic (G, K), & Lagrangian Jets
 * ------------------------------------------------------------------------- */
/* Every basis function and its derivatives at one point, to order deriv_order = 0 .. QTAIM_AO_JET_MAX_ORDER:
 * ao_out[comp * nao + mu] for comp < QTAIM_AO_JET_NCOMP(deriv_order), nao = qtaim_wfn_nao(wfn). Components are ordered
 * by total order, then by the power of d/dx descending, then of d/dy descending (value; x, y, z; xx, xy, xz, yy, yz,
 * zz; xxx, xxy, xxz, ...): component (lx, ly, lz) is QTAIM_AO_JET_INDEX(lx, ly, lz) (CONVENTIONS.md Section 4.5).
 * The components of orders 0 to 2 are computed as for deriv_order 2 whatever the order asked for (the same bits under
 * the floating-point model of Section 4.6). Orders 3 to 6 are new in 1.11.0. This function makes no precision
 * judgment: QTAIM_OK says nothing about how many digits survive where terms cancel (qtaim_eval_density_jet judges the
 * density's derivatives). QTAIM_ERR_ARG, with nothing written, for a NULL pointer or deriv_order outside the range. */
QTAIM_API int32_t qtaim_eval_ao_jet(
    const qtaim_wfn *wfn,
    const double *xyz,
    int32_t deriv_order,
    double *ao_out);

/* The density and its derivatives of order 0 to 2, and G and K, at many points (K - G = -lap rho / 4). It makes no
 * precision judgment and cannot see cancellation across orbital coefficients: a density from a .wfn or .wfx file can
 * lose every digit there with QTAIM_OK. qtaim_eval_density_jet judges the density's derivatives.
 * Returns QTAIM_OK; QTAIM_ERR_ARG, with nothing written, for a NULL wfn, n_pts below 0, NULL xyz_pts with points to
 * evaluate, or deriv_order outside 0 to 2; QTAIM_ERR_NOMEM when a worker could not allocate its scratch, or when the
 * n_pts bytes that record this could not be had: the outputs of the points of a worker that failed are then not
 * written, and the others are. */
QTAIM_API int32_t qtaim_eval_density_batch(
    qtaim_ctx *ctx,
    const qtaim_wfn *wfn,
    qtaim_int n_pts,
    const double *xyz_pts,
    int32_t deriv_order,
    int32_t need_kin,
    double *rho_out,
    double *grad_out,
    double *hess_out,
    double *lap_out,
    double *G_out,
    double *K_out);

/* The density rho = sum_i n_i |psi_i|^2, with <EDF> core densities, and its derivatives at one point, to order
 * deriv_order = 0 .. QTAIM_AO_JET_MAX_ORDER, judged by a bound of their rounding error (CONVENTIONS.md Section 4.6):
 * rho_out[comp] for comp < QTAIM_AO_JET_NCOMP(deriv_order), in the order of QTAIM_AO_JET_INDEX. Orders 0 to 2 are the
 * bits of qtaim_eval_density_batch; as there, orbitals of occupation exactly 0 are left out, of rho_out and of
 * bound_out alike. The identity of bits, with the batch and between the orders asked, needs floating point evaluated
 * expression by expression (CONVENTIONS.md Section 4.6): compile the library or its amalgamation with
 * -ffp-contract=off, not as gnu17 with -march=native, which contracts across statements. Under icx the sources set
 * precise floating point themselves.
 *   bound_out (nullable, same size) bounds each |computed - exact|, to first order in DBL_EPSILON / 2, from the basis
 *     functions through the orbital contraction and the product rule. The stored weights, exponents and coefficients are
 *     taken as exact; underflow is not included. Section 4.6 gives the condition under which the underflow of one
 *     basis-function term stays below the floor; the contraction and the product rule can magnify it beyond.
 *   estimate_out (nullable, same size) is the same with less charged to each term. It is NOT a bound: errors exceed it.
 *   imprecise_out (nullable) has bit n set when order n is imprecise: some derivative of order n or its bound is not
 *     finite, or some bound is above both sqrt(DBL_EPSILON) times the size of order n and QTAIM_DENSITY_JET_FLOOR. The
 *     size of an order is the Frobenius norm of all its derivatives at the point. An order that vanishes as a whole, its
 *     size not above the same norm of its bounds (as at a critical point, an inversion center or a node), is judged also
 *     against T_m QTAIM_DENSITY_JET_LENGTH^(m - n) for the higher orders m that keep their digits, T_m their sizes.
 * Returns QTAIM_OK, or QTAIM_ERR_PRECISION with every output written when some order up to deriv_order is imprecise;
 * QTAIM_ERR_ARG, with nothing written, for a NULL wfn, xyz or rho_out, deriv_order outside the range or a coordinate
 * that is not finite; QTAIM_ERR_NOMEM. */
QTAIM_API int32_t qtaim_eval_density_jet(
    const qtaim_wfn *wfn,
    const double *xyz,
    int32_t deriv_order,
    double *rho_out,
    double *bound_out,
    double *estimate_out,
    int32_t *imprecise_out);

#ifdef __cplusplus
}
#endif

#endif /* QTAIM_JET_H */
