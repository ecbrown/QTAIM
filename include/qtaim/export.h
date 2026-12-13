/*
 * qtaim/export.h — Visibility macros, versions, physical constants, enums & status codes
 *
 * Part of the libqtaim public API (umbrella header: qtaim.h).
 * SPDX-License-Identifier: MIT
 */

#ifndef QTAIM_EXPORT_H
#define QTAIM_EXPORT_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32) && defined(QTAIM_BUILD_SHARED)
#  define QTAIM_API __declspec(dllexport)
#elif defined(_WIN32) && defined(QTAIM_USE_SHARED)
#  define QTAIM_API __declspec(dllimport)
#elif defined(__GNUC__) || defined(__clang__)
#  define QTAIM_API __attribute__((visibility("default")))
#else
#  define QTAIM_API
#endif

/* Semantic version (mirrors CONVENTIONS.md qtaim.conventions.v1) */
#define QTAIM_VERSION_MAJOR 1
#define QTAIM_VERSION_MINOR 12
#define QTAIM_VERSION_PATCH 1

/* Automatic symmetry-preserving Gamma-centered k-point selector sentinel */
#define QTAIM_KGRID_AUTO 0

/* Fundamental constants in Gaussian atomic units (CONVENTIONS.md Section 3) */
#define QTAIM_C_AU                  137.035999084
#define QTAIM_LAMBDA_COMPTON_AU     (1.0 / 137.035999084)   /* alpha * a_0 = 1 / c */
#define QTAIM_POISSON_RHS_FACTOR    12.56637061435917295385 /* 4 * pi */
#define QTAIM_MAXWELL_ENERGY_DIV    25.13274122871834590770 /* 8 * pi */
#define QTAIM_KATO_SLOPE_PER_Z      (-2.0)
#define QTAIM_MAX_ANGULAR_MOMENTUM  6                       /* s, p, d, f, g, h, i */
#define QTAIM_KEITH_MAX_WFX_TYPE    84

/* Jets of the basis functions (qtaim_eval_ao_jet, Section 5): the highest derivative order, the number of components
 * of a jet to order d, and the component of d^lx/dx^lx d^ly/dy^ly d^lz/dz^lz. Arguments are evaluated more than
 * once. */
#define QTAIM_AO_JET_MAX_ORDER      6
#define QTAIM_AO_JET_NCOMP(d)       (((d) + 1) * ((d) + 2) * ((d) + 3) / 6)
#define QTAIM_AO_JET_INDEX(lx, ly, lz)                                                                   \
    (((lx) + (ly) + (lz)) * ((lx) + (ly) + (lz) + 1) * ((lx) + (ly) + (lz) + 2) / 6 +                   \
     ((ly) + (lz)) * ((ly) + (lz) + 1) / 2 + (lz))

/* The precision judgment of qtaim_eval_density_jet (CONVENTIONS.md Section 4.6): the length an order that vanishes as a
 * whole is judged over, and the bound below which no derivative is imprecise */
#define QTAIM_DENSITY_JET_LENGTH    1e-3                    /* bohr */
#define QTAIM_DENSITY_JET_FLOOR     1e-250

/* Execution backends (CONVENTIONS.md Section 1) */
enum qtaim_exec_backend {
    QTAIM_EXEC_SERIAL   = 0,
    QTAIM_EXEC_OPENMP   = 1,
    QTAIM_EXEC_OSTHREAD = 2,
    QTAIM_EXEC_CUSTOM   = 3
};

/* Symmetry modes (CONVENTIONS.md Principle 1: Do not compute what you can project). The legacy atom-grid
 * qtaim_integrate_basins_sym path remains C1. qtaim_integrate_density_basins_flow_sym can use only exact supported
 * signed-coordinate operations on the represented scalar field; all other molecular paths retain C1 behavior.
 * Crystals keep the octant rule only where the cubic group passes the tests of qtaim_crystal_integrate_cell_flat. */
enum qtaim_sym_mode {
    QTAIM_SYM_C1      = 0, /* Explicit "dumb way" C1 reference evaluation */
    QTAIM_SYM_MAXIMAL = 1  /* Exact supported projection for the selected calculation path */
};

/* Three-tier linear algebra active backend (CONVENTIONS.md Section 1.5) */
enum qtaim_linalg_backend {
    QTAIM_LINALG_INTERNAL = 0, /* Built-in pure-C17 mathlib */
    QTAIM_LINALG_FETCH    = 1, /* CMake FetchContent Reference-LAPACK */
    QTAIM_LINALG_SYSTEM   = 2  /* System BLAS / LAPACK */
};

/* Wavefunction file formats (CONVENTIONS.md Section 4) */
enum qtaim_wfn_format {
    QTAIM_FMT_UNKNOWN     = 0,
    QTAIM_FMT_WFN_CLASSIC = 1,
    QTAIM_FMT_WIDE_WFN    = 2,
    QTAIM_FMT_WFX_1_0     = 3,
    QTAIM_FMT_PGA_WFX_2_0 = 4,
    QTAIM_FMT_QTAIM_WFX_3 = 5,
    QTAIM_FMT_AIMH5       = 6
};

/* Status codes */
enum qtaim_status {
    QTAIM_OK            =  0,
    QTAIM_ERR_ARG       = -1,
    QTAIM_ERR_NOMEM     = -2,
    QTAIM_ERR_RANGE     = -3,
    QTAIM_ERR_IO        = -4,
    QTAIM_ERR_PARSE     = -5,
    QTAIM_ERR_CONVERGE  = -6,
    QTAIM_ERR_UNSUPPORTED = -8, /* the data cannot be represented, or do not determine the requested quantity */
    QTAIM_ERR_PRECISION = -9    /* a derivative may have lost more than half its digits, by its rounding bound
                                   (qtaim_eval_density_jet); every output is written */
};

/* Critical-point signatures (3, s) */
enum qtaim_cp_type {
    QTAIM_CP_DEGENERATE = 0,
    QTAIM_CP_ATTRACTOR  = 1, /* (3, -3) */
    QTAIM_CP_BOND       = 2, /* (3, -1) */
    QTAIM_CP_RING       = 3, /* (3, +1) */
    QTAIM_CP_CAGE       = 4  /* (3, +3) */
};

#ifdef __cplusplus
}
#endif

#endif /* QTAIM_EXPORT_H */
