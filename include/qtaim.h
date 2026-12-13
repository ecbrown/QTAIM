/*
 * qtaim.h — Umbrella Public ISO C17 / C++17 Header for the QTAIM Triple-Stack Library
 *
 * Authoritative conventions: see CONVENTIONS.md (schema: qtaim.conventions.v1 / QTAIM-WFX-3.0)
 *   - Units: Gaussian Hartree atomic units (hbar = m_e = |e| = 4*pi*eps_0 = 1)
 *   - Principles: (1) Maximal symmetry projection + explicit C1 mode + full-orbit unfolding;
 *                 (2) Analytic derivatives & McMurchie-Davidson integrals over FD/quadrature;
 *                 (3) Pure side-effect-free functions; (4) Bit-deterministic parallelism;
 *                 (5) Unforced physical honesty; (6) Scale-relative conditioning;
 *                 (7) Exact telescopic L_chem -> L_BO limit recovery.
 *   - Harmonics: Spherical Harmonics (cart = 0: 1s, 3p, 5d, 7f, 9g, 11h, 13i) by default;
 *                Cartesian GTOs (cart = 1: Keith types 1..84, s..i) for completeness & WFX.
 *   - Linear Algebra: 3-tier fallback (System BLAS/LAPACK -> optional FetchContent LAPACK ->
 *                     built-in pure-C17 mathlib under QTAIM_FORCE_INTERNAL_MATHLIB).
 *   - Portability: C17 (-std=c17 -Werror=vla) and C++17; zero VLAs, zero _Complex,
 *                  zero <threads.h>, zero mutable global state.
 *
 * SPDX-License-Identifier: MIT
 */


#ifndef QTAIM_H
#define QTAIM_H

#include "qtaim/export.h"
#include "qtaim/types.h"
#include "qtaim/ctx.h"
#include "qtaim/wfn.h"
#include "qtaim/ints.h"
#include "qtaim/jet.h"
#include "qtaim/topology.h"
#include "qtaim/basin.h"
#include "qtaim/aimh5.h"
#include "qtaim/crystal.h"
#include "qtaim/ga_lchem.h"

#endif /* QTAIM_H */
