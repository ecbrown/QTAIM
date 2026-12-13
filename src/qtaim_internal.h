/*
 * qtaim_internal.h — Shared Private Structures & Cross-Module Declarations
 *
 * Included by all modular src/ C17 files (with hidden symbol visibility) and
 * once at the top of the single-file amalgamated qtaim.c (with static linkage).
 *
 * SPDX-License-Identifier: MIT
 */

#ifndef QTAIM_INTERNAL_H
#define QTAIM_INTERNAL_H

/* icx compiles at -fp-model=fast by default, which reassociates and contracts across statements: values then depend,
 * for one, on the derivative order asked for (CONVENTIONS.md Section 4.6). This makes the library's own code precise
 * under icx, in the modules and in the single-file copy alike, whatever flags a host compiles it with. */
#if defined(__INTEL_LLVM_COMPILER)
#  pragma float_control(precise, on)
#endif

#if !defined(_WIN32) && !defined(_POSIX_C_SOURCE)
#  define _POSIX_C_SOURCE 200809L
#endif
/* macOS hides sysconf(_SC_NPROCESSORS_ONLN) under _POSIX_C_SOURCE alone */
#if defined(__APPLE__) && !defined(_DARWIN_C_SOURCE)
#  define _DARWIN_C_SOURCE 1
#endif

#include "qtaim.h"

#include <ctype.h>
#include <fenv.h>
#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _OPENMP
#  include <omp.h>
#endif

#if defined(_WIN32)
#  define WIN32_LEAN_AND_MEAN
#  include <windows.h>
#  include <process.h>
#else
#  include <pthread.h>
#  include <unistd.h>
#  if !defined(QTAIM_DISABLE_DLOPEN)
#    include <dlfcn.h>
#  endif
#endif

#ifdef QTAIM_AMALGAMATED_TU
#  define QTAIM_INTERNAL static
#elif (defined(__GNUC__) || defined(__clang__)) && !defined(_WIN32) && !defined(__CYGWIN__) /* PE has no visibility */
#  define QTAIM_INTERNAL __attribute__((visibility("hidden")))
#else
#  define QTAIM_INTERNAL
#endif

#define QTAIM_PI        3.14159265358979323846264338327950288
#define QTAIM_TWO_PI    6.28318530717958647692528676655900577
#define QTAIM_SQRT_PI   1.77245385090551602729816748334114518
#define QTAIM_MAX_LPAIR 13
#define QTAIM_NTUV_MAX  680

struct qtaim_pool;

struct qtaim_ctx {
    int32_t           backend;
    int32_t           n_threads;
    qtaim_executor_fn custom_exec;
    void             *custom_pool;
    struct qtaim_pool *pool;               /* the workers of the OS-thread backend, started with the context; or NULL */
    void           *(*scratch_alloc)(size_t); /* NULL: malloc. The workers of the batch evaluators allocate their scratch
                                               * with it; only the tests of a failed allocation set it. */
    qtaim_density_source guide;            /* qtaim_ctx_set_basin_guide (1.12.0): an approximate density that proposes the
                                            * brackets of the ray integrator; valid when has_guide */
    int32_t           has_guide;
    qtaim_kinetic_eval_fn kinetic_eval;
    void             *kinetic_user;
    qtaim_int         kinetic_n_scratch;
};

/* Replaces malloc for the scratch of the workers of qtaim_eval_density_batch and qtaim_eval_maxwell_fields_batch (NULL
 * restores it). What alloc returns is freed with free, so it must be NULL or a block from malloc or calloc. For tests:
 * it reaches the workers' allocation, which no wavefunction can make fail. Not part of the public interface. */
QTAIM_INTERNAL void qtaim_ctx_set_scratch_allocator(qtaim_ctx *ctx, void *(*alloc)(size_t));

typedef struct qtaim_prim_term {
    double  center[3];
    double  alpha;
    double  weight;
    int32_t exp_xyz[3];
} qtaim_prim_term;

typedef struct qtaim_logdensity_term {
    double  coefficient;
    int32_t ao_index;
} qtaim_logdensity_term;

typedef struct qtaim_edf_term {
    double  center[3];
    double  alpha;
    double  coeff;
    int32_t exp_xyz[3];
} qtaim_edf_term;

typedef struct qtaim_hermite_ctr {
    double    P[3];
    double    p;
    int32_t   L_max;
    int32_t   n_tuv;
    qtaim_int coeff_off;
} qtaim_hermite_ctr;

/* A centered signed coordinate permutation maps source axis i to target_axis[i] with sign[i]. */
typedef struct qtaim_bk_signed_permutation {
    uint8_t target_axis[3];
    int8_t sign[3];
} qtaim_bk_signed_permutation;

#define QTAIM_BK_MAX_SIGNED_PERMUTATIONS 48

#define QTAIM_NELEC_TOL      1e-3 /* electrons: two statements of one electron count */
#define QTAIM_INACTIVE_TOL   1e-5 /* occupation of an orbital outside the active space against 0 or 2 */
#define QTAIM_RDM2_TRACE_TOL 1e-6 /* relative; exported 2-RDMs meet N (N - 1) to 1e-10 or better */
#define QTAIM_SPIN_ANY    0 /* no spin label: both spins when doubly occupied */
#define QTAIM_SPIN_ALPHA  1
#define QTAIM_SPIN_BETA   2
#define QTAIM_OCC_TOL     1e-6 /* occupations this close to 0, 1 or 2 are integers (.wfn prints 7 decimals; DIRAC
                                  * natural orbitals carry 3e-7 of projection noise) */

struct qtaim_wfn {
    int32_t  wfx_state;
    int32_t  wfx_density_kind;
    int32_t  n_atoms;
    double  *atomic_Z;
    double  *atom_xyz;     /* [n_atoms * 3] */
    int32_t  cart;
    int32_t  nao;
    int32_t *ao_term_off;  /* [nao + 1] */
    qtaim_prim_term *terms;
    int32_t  n_no;
    double  *no_occ;
    double  *no_C;         /* [n_no * nao] */
    double  *dm1_ao;       /* [nao * nao] */
    double   nelec;

    /* Optional AIMAll / ECP <EDF> core electron density primitives */
    int32_t         n_edf;
    qtaim_edf_term *edf_terms;

    /* External fields & metadata from QTAIM-WFX-3.0 */
    double   ext_efield[3];
    double   ext_bfield[3];
    double   c_light;
    int32_t  xc_tier;
    double   xc_trunc_residual;
    double   horizon_lambda_c;
    int32_t  pair_unavailable; /* 1: the data do not determine the pair density (QTAIM_XC_UNAVAILABLE) */
    uint8_t *no_spin;          /* nullable [n_no]: QTAIM_SPIN_ANY, _ALPHA or _BETA */
    int32_t  no_exchange;      /* 1: the occupations do not describe a determinant here, whatever they are */
    double  *mo_C_im;          /* nullable [n_no * nao]: imaginary part of complex RT-TDDFT MOs */
    double  *nuclear_vel;      /* nullable [3 * n_atoms]: nuclear velocities in bohr / a.u. time */
    int32_t  has_ext_field_frame;
    double   em_gauge_origin[3];
    int32_t  em_has_gauge_origin;
    double   em_vec_potential[3];
    int32_t  em_has_vec_potential;
    int32_t  em_london_giao;
    double   em_time_au;
    int32_t  em_time_step_index;
    int32_t  em_frame_index;
    int32_t  em_n_pulse_modes;
    qtaim_em_pulse_mode *em_pulse_modes;
    int32_t  n_freq1;
    void    *freq1_blocks;
    int32_t  n_freq2;
    void    *freq2_blocks;

    /* Cumulant modes & precompressed Hermite-Maxwell buffers (mode 0 = dm1_ao, 1..n_xc = cumulant) */
    int32_t  n_xc_modes;
    double  *xc_lambdas;
    double  *xc_ao_mats;
    int32_t  herm_dirty;
    int32_t  n_hcenters;
    qtaim_hermite_ctr *hcenters;
    double  *herm_coeffs;

    /* Interatomic mirror planes (r - mirror_cbar) . n_m = 0; none are recorded in 1.7.1 (n_mirror_planes = 0) */
    int32_t  n_mirror_planes;
    double   mirror_cbar[3];
    double   mirror_normals[16][3];

    /* BK-only exact scalar-field symmetry. These do not populate legacy ray/IAS mirror state. */
    int32_t  n_bk_mirror_planes;
    double   bk_mirror_cbar[3];
    double   bk_mirror_normals[16][3];
    int32_t  n_bk_signed_permutations;
    double   bk_signed_permutation_center[3];
    qtaim_bk_signed_permutation bk_signed_permutations[QTAIM_BK_MAX_SIGNED_PERMUTATIONS];
};

/* Angular momentum bounds of a primitive, lx + ly + lz. The density code (Hermite expansion of qtaim_md_1d_gen,
 * the R^0_{tuv} tables and the fields built on them) holds pairs up to total 12, so a primitive that carries density
 * is limited to QTAIM_MAX_ANGULAR_MOMENTUM in total, not merely in each of lx, ly, lz. The integral engine goes to
 * QTAIM_MAX_PRIM_L; raw primitives above the first bound may exist for it as long as no orbital or matrix of the
 * density touches them. */
#define QTAIM_MAX_PRIM_L 8

/* Gaussian exponents that the constructors accept: finite, positive and within a range that keeps pair sums, products
 * and the prefactors built from them finite. A NaN or negative exponent led out of bounds in the integral tables. */
#define QTAIM_MAX_SQUARE 46340 /* largest count whose square is a 32-bit integer */

#define QTAIM_ALPHA_MIN 1e-30
#define QTAIM_ALPHA_MAX 1e30

static inline int qtaim_alpha_ok(double alpha) { return alpha >= QTAIM_ALPHA_MIN && alpha <= QTAIM_ALPHA_MAX; }

static inline int qtaim_alphas_ok(const double *alpha, size_t n)
{
    for (size_t k = 0; k < n; ++k) {
        if (!qtaim_alpha_ok(alpha[k])) return 0;
    }
    return 1;
}

/* nuclear coordinates: finite and within this many bohr of the origin; the searches and rays do not return far beyond */
#define QTAIM_COORD_MAX 1e6

static inline int qtaim_coords_ok(const double *x, size_t n)
{
    for (size_t k = 0; k < n; ++k) {
        if (!(fabs(x[k]) <= QTAIM_COORD_MAX)) return 0;
    }
    return 1;
}

static inline int qtaim_all_finite(const double *v, size_t n)
{
    for (size_t k = 0; k < n; ++k) {
        if (!isfinite(v[k])) return 0;
    }
    return 1;
}

/* Error-free sum of two finite binary64 values (Knuth TwoSum). */
static inline void qtaim_two_sum(double a, double b, double *sum_out, double *error_out)
{
    const double sum = a + b;
    const double b_virtual = sum - a;
    const double a_virtual = sum - b_virtual;
    const double b_roundoff = b - b_virtual;
    const double a_roundoff = a - a_virtual;
    *sum_out = sum;
    *error_out = a_roundoff + b_roundoff;
}

static inline int qtaim_exact_pair_sum_equal(double a, double b, double c, double d)
{
    double sum_ab, error_ab, sum_cd, error_cd;
    qtaim_two_sum(a, b, &sum_ab, &error_ab);
    qtaim_two_sum(c, d, &sum_cd, &error_cd);
    return sum_ab == sum_cd && error_ab == error_cd;
}

/* Exact real-coordinate check for y = c_target + sign * (x - c_source), without trusting a rounded affine result. */
static inline int qtaim_exact_centered_coordinate_match(double x, double c_source, int sign,
                                                         double c_target, double y)
{
    if (sign == 1) return qtaim_exact_pair_sum_equal(c_target, x, y, c_source);
    if (sign == -1) return qtaim_exact_pair_sum_equal(c_target, c_source, y, x);
    return 0;
}

static inline int qtaim_ao_above_density_l(const qtaim_wfn *wfn, int32_t mu)
{
    for (int32_t it = wfn->ao_term_off[mu]; it < wfn->ao_term_off[mu + 1]; ++it) {
        const int32_t *l = wfn->terms[it].exp_xyz;
        if (l[0] + l[1] + l[2] > QTAIM_MAX_ANGULAR_MOMENTUM) return 1;
    }
    return 0;
}

/* an AO coefficient vector with weight on such a function */
static inline int qtaim_vector_above_density_l(const qtaim_wfn *wfn, const double *c)
{
    for (int32_t mu = 0; mu < wfn->nao; ++mu) {
        if (c[mu] != 0.0 && qtaim_ao_above_density_l(wfn, mu)) return 1;
    }
    return 0;
}

/* an AO matrix [nao * nao] with an element in the row or column of such a function */
static inline int qtaim_matrix_above_density_l(const qtaim_wfn *wfn, const double *m)
{
    size_t n = (size_t)wfn->nao;
    for (size_t mu = 0; mu < n; ++mu) {
        if (!qtaim_ao_above_density_l(wfn, (int32_t)mu)) continue;
        for (size_t nu = 0; nu < n; ++nu) {
            if (m[mu * n + nu] != 0.0 || m[nu * n + mu] != 0.0) return 1;
        }
    }
    return 0;
}

/* Inline combinatorics & Boys function shared across modules */
static inline double qtaim_dfact_odd(int n)
{
    double p = 1.0;
    for (int k = 1; k <= n; k += 2) {
        p *= (double)k;
    }
    return p;
}

static inline int qtaim_tuv_idx(int t, int u, int v)
{
    int s = t + u + v;
    int rem = u + v;
    return (s * (s + 1) * (s + 2)) / 6 + (rem * (rem + 1)) / 2 + v;
}

static inline void qtaim_boys_vec(int m_max, double T, double *F)
{
    if (T <= 1e-15) {
        for (int m = 0; m <= m_max; ++m) {
            F[m] = 1.0 / (double)(2 * m + 1) - T / (double)(2 * m + 3);
        }
        return;
    }
    /* the asymptotic form drops exp(-T) terms, which stays below 1e-13 relative from T = 62 only for m <= 13 */
    if (T >= ((m_max > 13) ? 120.0 : 62.0)) {
        double inv_2T = 0.5 / T;
        F[0] = 0.5 * QTAIM_SQRT_PI / sqrt(T);
        for (int m = 1; m <= m_max; ++m) {
            F[m] = (double)(2 * m - 1) * inv_2T * F[m - 1];
        }
        return;
    }
    double exp_mT = exp(-T);
    if (T < 18.0) {
        int m_seed = m_max + 16;
        double two_T = 2.0 * T;
        double denom = (double)(2 * m_seed + 1);
        double term = 1.0 / denom;
        double sum = term;
        for (int k = 1; k < 140; ++k) {
            denom += 2.0;
            term *= two_T / denom;
            sum += term;
            if (term <= 1e-16 * sum) {
                break;
            }
        }
        double fm = exp_mT * sum;
        for (int m = m_seed - 1; m >= 0; --m) {
            fm = (two_T * fm + exp_mT) / (double)(2 * m + 1);
            if (m <= m_max) {
                F[m] = fm;
            }
        }
    } else {
        double sT = sqrt(T);
        double inv_2T = 0.5 / T;
        F[0] = (0.5 * QTAIM_SQRT_PI / sT) * erf(sT);
        for (int m = 0; m < m_max; ++m) {
            F[m + 1] = ((double)(2 * m + 1) * F[m] - exp_mT) * inv_2T;
        }
    }
}

/* Cross-module internal functions */
QTAIM_INTERNAL void    qtaim_wfn_mark_pair_unavailable(qtaim_wfn *wfn);
QTAIM_INTERNAL void    qtaim_parallel_for(const qtaim_ctx *ctx, qtaim_int n_items, qtaim_range_fn fn, void *arg);
QTAIM_INTERNAL void    qtaim_gauss_legendre(int n, double *x_out, double *w_out);

/* (3,-3) attractors near the nuclei and their capture radii: att_xyz[3 nat], att_cap[nat]; symmetrised only over the
 * mirror planes of the wavefunction, of which 1.7.1 records none */
QTAIM_INTERNAL void    qtaim_find_basin_attractors(const qtaim_wfn *wfn, double *att_xyz, double *att_cap);
/* ---- integration over one atomic basin (src/qtaim_basin.c) ----
 * The density enters only through the callbacks, so any real density with a gradient can use it. The callbacks run
 * concurrently, each caller with its own scratch of n_scratch doubles, and must be deterministic. The attractors are
 * a list of its own, of any length: the maxima of the density, nuclear or not. An ascent that reaches none of them
 * is assigned to the nearest. */
typedef struct qtaim_basin_field {
    const void    *user;
    qtaim_int      n_scratch;
    /* ln(rho) and grad(rho)/rho */
    void         (*log_density)(const void *user, const double x[3], double *scratch, double *ln_rho, double g[3]);
    double       (*density)(const void *user, const double x[3], double *scratch);
    /* out4 = {rho, G, K, V_IQA (0 without compute_iqa)} */
    void         (*sample)(const void *user, const double x[3], double *scratch, double out4[4]);
    int32_t        n_attr;
    int32_t        target;        /* the attractor whose basin is integrated */
    const double  *attr_xyz;      /* [3 * n_attr] */
    const double  *attr_cap;      /* [n_attr]: capture radius, bohr */
    const double  *attr_weight;   /* [n_attr] or NULL: preference in the choice of the polar axis */
    double         origin[3];     /* the rays start here, inside the target basin: its nucleus or attractor */
    double         origin_Z;      /* nuclear charge there, for the radial break points; 0 where there is none */
    int32_t        compute_iqa;
    int32_t        n_center;      /* further centres of the density (nuclei, basis centres); may be 0 */
    const double  *center_xyz;    /* [3 * n_center] */
    int32_t        n_mirror;      /* symmetry planes (r - mirror_point) . n = 0 that no ascent crosses */
    const double  *mirror_normals; /* [3 * n_mirror] */
    const double  *mirror_point;   /* [3] */
    double         unit;           /* the unit of length of all of the above, in bohr; 0 is 1. qtaim_basin_view_create
                                    * sets it below 1 where centers come closer than ordinary bond lengths */
    /* 1.12.0, optional (NULL: nothing changes): the same field with a cheap approximate density, in the same unit of
     * length and with the same attractors. The ray integrator uses it only to propose brackets of an interatomic
     * surface; every proposal is checked with this field's own density before it is used. */
    const struct qtaim_basin_field *guide;
} qtaim_basin_field;

typedef struct qtaim_ray_tol {
    double N; /* electrons per basin */
    double L; /* hartree, for int (K - G) */
    double E; /* hartree, for G + V_IQA */
} qtaim_ray_tol;

typedef struct qtaim_ray_accum {
    double N;
    double dip[3]; /* - int (r - origin) rho */
    double vol;    /* where rho >= 0.001 */
    double G;
    double K;
    double V_IQA;
    double err_N;      /* radial error estimates: sum of |Kronrod - Gauss| over accepted panels */
    double err_L;
    double err_V;
    int64_t n_points;
    int32_t n_unconverged;
} qtaim_ray_accum; /* sums over rays */

typedef struct qtaim_crossing {
    double  r;
    int32_t neighbor; /* the other basin */
} qtaim_crossing;

#define QTAIM_RAY_NSEG 16

/* attractor reached by adaptive steepest ascent from pt. gmin_out (may be NULL) receives the smallest
 * |grad ln rho| met on the way, which vanishes on an interatomic surface. An ascent that ends on a maximum of
 * density 1e-8 or more further than 0.5 bohr from every listed attractor gives pt to the listed attractor nearest to
 * pt, whether or not unlisted_out is given; unlisted_out (may be NULL) is then set to 1, and left alone otherwise.
 * captured_out (may be NULL) distinguishes terminal capture from the fallback owner at an early stop. An ascent that
 * the unit-speed rule cannot finish (beside a nearly degenerate pair of critical points) is carried on by exponential
 * steps of the linearized gradient field; unlisted_out is then also set where it ends on a maximum no listed attractor
 * holds, or runs out of steps. */
/* Counters of the ray integrator, for tests and for measuring the guide (1.12.0). Plain integers: meant for a serial
 * context. Off by default; qtaim_basin_stats_enable(1) also makes the integrator count its calls of the density. */
enum {
    QTAIM_STAT_EXACT_LOGRHO = 0, /* calls of the field's log_density */
    QTAIM_STAT_EXACT_DENSITY,    /* calls of the field's density */
    QTAIM_STAT_GUIDE_CALLS,      /* calls of the guide's log_density */
    QTAIM_STAT_PROBES,           /* exact ascents started by the ray scan (qtaim_ray_probe) */
    QTAIM_STAT_GUIDE_TRIALS,     /* guide proposals that reached exact verification */
    QTAIM_STAT_GUIDE_HITS,       /* of those, the proposals that held */
    QTAIM_STAT_COUNT
};
QTAIM_INTERNAL void qtaim_basin_stats_enable(int on);
QTAIM_INTERNAL int  qtaim_basin_stats_on(void);
QTAIM_INTERNAL void qtaim_basin_stats_reset(void);
QTAIM_INTERNAL void qtaim_basin_stats_add(int which, int64_t n);
QTAIM_INTERNAL int64_t qtaim_basin_stats_get(int which);

QTAIM_INTERNAL int32_t qtaim_basin_owner(const qtaim_basin_field *fd, const double pt[3], double lat_tol,
                                         double *scratch, double *gmin_out, int *unlisted_out, int *captured_out);
/* An ascent that comes within its capture radius of an attractor is taken to be in that basin. This checks the balls:
 * from sample points on each sphere (26 fixed directions, the principal axes of the Hessian of ln rho at the maximum,
 * and towards and away from the attractors within 6 bohr) the ascent, run with that ball shrunk eightfold, must still
 * end on the attractor. A ball that fails is reduced until it passes and then by four more; cap is updated in place
 * (fd->attr_cap must be cap). Balls that pass keep their radius, so results change only where a ball held part of
 * another basin. A listed attractor must also be a maximum (Newton iteration from it reaches a point of negative
 * definite Hessian of ln rho within half the radius) and no two may reach the same one; a failure is counted like a
 * ball that cannot be verified. A sampled test, not a proof. Returns the number of balls and entries that still fail at
 * 1e-5 bohr, or a negative status. */
QTAIM_INTERNAL int32_t qtaim_basin_fit_capture(const qtaim_basin_field *fd, double *cap);
/* The same field measured in another unit of length (bohr): densities times unit^3, so that N, int G, int K and the
 * IQA energy are the same numbers, and dipoles and volumes come back as unit and unit^3 times those of the view.
 * Returns NULL when out of memory; free with qtaim_basin_view_destroy. */
typedef struct qtaim_basin_view qtaim_basin_view;
QTAIM_INTERNAL qtaim_basin_view *qtaim_basin_view_create(const qtaim_basin_field *fd, double unit);
QTAIM_INTERNAL void    qtaim_basin_view_destroy(qtaim_basin_view *v);
QTAIM_INTERNAL const qtaim_basin_field *qtaim_basin_view_field(const qtaim_basin_view *v);
/* one direction (unit vector) from the origin, over all of its in-basin segments, per steradian */
QTAIM_INTERNAL int32_t qtaim_basin_ray(const qtaim_basin_field *fd, const qtaim_ray_tol *tol, const double dir[3],
                                       qtaim_ray_accum *out);
/* the whole basin: n_scan intervals of each meridian scan, n_sectors initial intervals in phi */
QTAIM_INTERNAL int32_t qtaim_basin_cubature(qtaim_ctx *ctx, const qtaim_basin_field *fd, const qtaim_ray_tol *tol,
                                            int32_t n_scan, int32_t n_sectors, int64_t max_rays,
                                            qtaim_ray_accum *total, qtaim_basin_report *report /* may be NULL */);

QTAIM_INTERNAL void    qtaim_jacobi_sym(int n, const double *A_in, double *evals, double *evecs);
QTAIM_INTERNAL int     qtaim_inv3x3(const double M[9], double inv[9]);
/* Newton step -H^{-1} g in the eigenbasis of H, with no absolute threshold on H: returns 0 if H vanishes */
QTAIM_INTERNAL int     qtaim_newton_step3(const double H[9], const double g[3], double step[3]);
QTAIM_INTERNAL int     qtaim_solve_linear4x4(const double A_in[16], const double b_in[4], double x_out[4]);
QTAIM_INTERNAL int32_t qtaim_spline1d_fit(int32_t n, const double *x, const double *y, double *c);
QTAIM_INTERNAL void    qtaim_spline1d_eval(
    int32_t n, const double *x, const double *c, double t, double *val_out, double *d1_out, double *d2_out);
QTAIM_INTERNAL void    qtaim_md_1d_gen(int la, int lb, double p, double PA, double PB, double kab, double E[7][7][14]);
QTAIM_INTERNAL void    qtaim_hermite_seeded_R(
    int L_top, double X_PC, double Y_PC, double Z_PC, const double *seed_n, double *R0_out);
QTAIM_INTERNAL void    qtaim_hermite_coulomb_R0(int L_top, double p, double X_PC, double Y_PC, double Z_PC, double *R0_out);
QTAIM_INTERNAL int32_t qtaim_wfn_rebuild_hermite(qtaim_wfn *wfn);
QTAIM_INTERNAL void    qtaim_wfn_detect_mirror_planes(qtaim_wfn *wfn);
QTAIM_INTERNAL void    qtaim_wfn_detect_bk_reflections(qtaim_wfn *wfn);
QTAIM_INTERNAL void    qtaim_eval_density_point_buf(
    const qtaim_wfn *wfn,
    const double *xyz,
    int32_t req_order,
    double *ao_scratch,
    double *rho_p,
    double *grad_p,
    double *hess_p,
    double *lap_p,
    double *G_p,
    double *K_p);
QTAIM_INTERNAL int32_t qtaim_eval_wfn_current_point(
    const qtaim_wfn *wfn,
    double time_au,
    const double xyz[3],
    double *ao_scratch,
    double *rho_out,
    double grad_out[3],
    double current_out[3],
    double *div_current_out);
QTAIM_INTERNAL int32_t qtaim_wfx_4c_density_eval_current_div(
    const qtaim_wfx_4c_density *density,
    const double xyz_bohr[3],
    double j_out[3],
    double *div_j_out);
QTAIM_INTERNAL int32_t qtaim_eval_logdensity(
    const qtaim_wfn *wfn,
    const int32_t *group,
    const int32_t *lead,
    int32_t n_group,
    const int32_t *orbital_offsets,
    const qtaim_logdensity_term *orbital_terms,
    const double *xyz,
    double *scratch,
    double *ln_rho,
    double g[3]);

/* Steps of the region report (src/qtaim_cps.c) that tests/test_cps_guards.c calls with synthetic densities. */
QTAIM_INTERNAL double  qtaim_cps_cosine(const double a[3], const double b[3]);
QTAIM_INTERNAL int     qtaim_cps_step_up(double r0, double r1, double dr, int up);
QTAIM_INTERNAL int32_t qtaim_cps_fit_ball(
    const qtaim_density_source *src,
    const double x_a[3],
    double floor,
    const double lo[3],
    const double hi[3],
    double *r_io,
    double *scratch);
QTAIM_INTERNAL int32_t qtaim_cps_eig_step(
    const qtaim_density_source *src,
    const double x[3],
    double rho,
    const double v[3],
    double e2,
    double step0,
    double floor,
    const double lo[3],
    const double hi[3],
    double *scratch,
    double y[3],
    double *ry_out,
    double gy[3],
    int *ok);

/* ---- the critical-point search as the multipole-approximate-density-seeded search uses it (src/qtaim_cps.c) ----
 * admit (may be NULL) is asked about every seed before its Newton iteration: it returns 0 to refuse the seed and any other
 * value to let it start (it cannot fail), and it is not asked about the nuclei and the
 * caller's extra seeds of the first round, which always start; screen_face (may be NULL) is asked about every point of
 * the box-face mesh and may refuse the evaluation of the density there. Both are pure
 * functions of the point, called concurrently. The caller zeroes the structure and then sets the members it uses: a
 * member left at NULL or 0 does nothing. The search sets the three counts, from zero, whatever they held: n_eval is the
 * number of calls of the density callback, summed in seed order, so it does not depend on the backend or the thread
 * count; n_seed_refused and n_face_refused count what admit and screen_face refused. With stop_on_sum
 * the search stops at the end of its third round if the Poincare-Hopf sum of the points found is not 1, where it would
 * go on to its last round to look for the points that are missing (a caller that falls back to the full search
 * anyway has no use for those rounds). */
typedef struct qtaim_cps_ext {
    int32_t (*admit)(void *user, const double x[3]);
    void     *admit_user;
    int32_t (*screen_face)(void *user, const double x[3]);
    void     *screen_user;
    int32_t   stop_on_sum;
    int64_t   n_eval;
    int64_t   n_seed_refused;
    int64_t   n_face_refused;
} qtaim_cps_ext;

QTAIM_INTERNAL int32_t qtaim_cps_search_ext(qtaim_ctx *ctx, const qtaim_density_source *src,
                                            const qtaim_cp_search_options *options, int32_t max_cps, qtaim_cp *cps_out,
                                            qtaim_cp_search_report *report, qtaim_cps_ext *ext);
/* as qtaim_cps_search_ext for a wavefunction's density, with the near-nuclear seeds of qtaim_search_critical_points */
QTAIM_INTERNAL int32_t qtaim_cps_search_wfn_ext(qtaim_ctx *ctx, const qtaim_wfn *wfn,
                                                const qtaim_cp_search_options *options, int32_t max_cps,
                                                qtaim_cp *cps_out, qtaim_cp_search_report *report, qtaim_cps_ext *ext);
/* scratch for a caller of the density callback: n_scratch doubles and, after them, the call counter that the search
 * adds to (qtaim_cps_jet); release it with free. A direct call of the callback leaves the counter alone. */
QTAIM_INTERNAL double *qtaim_cps_scratch_new(const qtaim_density_source *src);
/* Newton on the density from seed, as the search runs it. Returns 1 when it reached a point the search would list (in
 * xyz_out), 0 when it did not, and -1 when the density callback failed, with the status that it returned in
 * *source_status (0 otherwise; the pointer may be NULL). The calls made are added to *n_eval, whatever the outcome. */
QTAIM_INTERNAL int32_t qtaim_cps_refine_point(const qtaim_density_source *src, double rho_floor, const double lo[3],
                                              const double hi[3], const double seed[3], double *scratch,
                                              double xyz_out[3], int64_t *n_eval, int32_t *source_status);
/* The arguments of a density source that the searches take as given: the callback, at least one center, and the extra
 * seeds and the mirror planes with their data, all finite. QTAIM_OK or QTAIM_ERR_ARG. */
QTAIM_INTERNAL int32_t qtaim_cps_check_source(const qtaim_density_source *src);

/* Critical-point search seeded with an already-built multipole approximate density guide (danger-zone culled). Returns
 * QTAIM_ERR_UNSUPPORTED if guide is not a compatible multipole approximate density source, so the caller may use generic seeding. */
QTAIM_INTERNAL int32_t qtaim_multipole_approx_density_search_guide(
    qtaim_ctx *ctx,
    const qtaim_density_source *source,
    const qtaim_density_source *guide,
    const qtaim_cp_search_options *options,
    int32_t max_cps,
    qtaim_cp *cps_out,
    qtaim_cp_search_report *report);

/* Leaf quadrature sample emitter for Biegler-Koenig flow basins */
typedef int32_t (*qtaim_flow_sample_sink_fn)(
    int32_t basin_idx,
    int32_t atom_idx,
    int32_t tid,
    qtaim_int n_pts,
    const double *xyz_pts,
    const double *weights,
    void *user);

QTAIM_INTERNAL int32_t qtaim_integrate_density_basins_flow_sampled(
    qtaim_ctx *ctx,
    const qtaim_density_source *source,
    const qtaim_cp_search_options *cp_options,
    const qtaim_basin_flow_options *flow_options,
    int32_t max_basins,
    qtaim_basin_flow_result *basins_out,
    qtaim_density_basins_report *report,
    qtaim_flow_sample_sink_fn sample_sink,
    void *sample_user);

struct qtaim_wfx_4c_density {
    int32_t n_atoms;
    int32_t real_n_atoms;
    int32_t n_prims;
    int32_t n_prim_l;
    int32_t n_prim_s;
    int32_t n_spinors;
    int32_t n_active_spinors;
    int32_t wfx_state;
    int32_t source_root;
    int32_t source_symmetry;
    char density_kind[64];
    double electron_count;
    double rdm_trace;
    double c_light;
    int32_t xc_tier;
    int32_t pair_unavailable;
    int32_t has_active_2rdm;
    int32_t n_k2_act;
    double  rdm2_trace;
    int32_t *k2_act_spinors;
    double  *k2_re;
    double  *k2_im;
    double  *k2_cum_re;
    double  *k2_cum_im;
    double *atomic_Z;
    double *nuclear_zeta;
    double *real_atomic_Z;
    double state_energy;
    double total_energy;
    double *atom_xyz;
    double *real_atom_xyz;
    qtaim_prim_term *terms;
    double *l_re, *l_im;
    double *s_re, *s_im;
    double *d_re, *d_im;
    int32_t *active_spinors;
    int32_t *nz_ai_p, *nz_ai_q;
    size_t *nz_c_off;
    int32_t *nz_c_ai;
    double *nz_c_re, *nz_c_im;
    size_t n_nz;
    int32_t *nz_p, *nz_q;
    double *nz_re, *nz_im;
    uint8_t *prim_comp_base;
    int32_t n_shells;
    size_t *shell_off;
    double *prim_cmax;
    int32_t n_acc_chunks;
    size_t *sh_chunk_off;
    size_t *chunk_prim_off;
    uint8_t *chunk_comp_base;
    size_t *chunk_act_off;
    size_t *chunk_data_off;
    int32_t *chunk_ai;
    double *chunk_c_re;
    double *chunk_c_im;
    double *chunk_row_re_max;
    double *chunk_row_im_max;
    double  em_efield[3];
    double  em_bfield[3];
    double  em_gauge_origin[3];
    int32_t em_has_gauge_origin;
    double  em_vec_potential[3];
    int32_t em_has_vec_potential;
    int32_t em_london_giao;
    double  em_time_au;
    int32_t em_time_step_index;
    int32_t em_frame_index;
    int32_t em_has_field_frame;
    int32_t em_n_pulse_modes;
    qtaim_em_pulse_mode *em_pulse_modes;
    int32_t n_freq1;
    void   *freq1_blocks;
    int32_t n_freq2;
    void   *freq2_blocks;
    double *nuclear_vel;
};

typedef struct qtaim_freq_rdm_block {
    int32_t block_index;
    char    label[64];
    double  omega_au;
    double  damping_au;
    int32_t is_4c;
    int32_t dim;
    double *re;
    double *im;
} qtaim_freq_rdm_block;

QTAIM_INTERNAL void qtaim_freq_rdm_blocks_free(void *blocks, int32_t count);

QTAIM_INTERNAL int32_t qtaim_wfx_4c_eval_amplitudes(
    const qtaim_wfx_4c_density *density,
    const double xyz[3],
    double *psi_re_out,
    double *psi_im_out,
    double *chi_buf);

/* Combined 4c/2c source + T_Dirac kinetic fast path sharing one jet pass when both match qtaim_wfx_4c_density.
 * Returns 1 if handled (with status in *rc_out), 0 if caller should use generic source->eval + kinetic_eval. */
QTAIM_INTERNAL int qtaim_wfx_4c_try_eval_with_kinetic(
    const qtaim_density_source *source,
    qtaim_kinetic_eval_fn kinetic_eval,
    void *kinetic_user,
    const double xyz[3],
    int32_t deriv_order,
    double *scratch,
    double *rho_out,
    double grad_out[3],
    double hess_out[9],
    double *G_out,
    double *K_out,
    int32_t *rc_out);

QTAIM_INTERNAL int32_t qtaim_cps_refine_certify_source(
    const qtaim_density_source *src,
    const double *seed_xyz,
    double krawczyk_box_halfwidth,
    qtaim_cp *cp_out);

/* Bounded-ball Zero-ODE IAS patch geometry + spherical cap quadrature generated from any density source */
typedef struct qtaim_ias_patch_geometry {
    double  bcp_xyz[3];
    double  bcp_rho;
    double  r0_bcp;
    double  r_ball;
    double  rms_zero_flux_cos;
    double  ias_area;
    int32_t n_iters;
    int32_t mirror_exact;
    int32_t nq_tot;
    double *Pq_ias; /* [3 * nq_tot] */
    double *Nq_ias; /* [3 * nq_tot] */
    double *Pq_cap; /* [3 * nq_tot] */
    double *Nq_cap; /* [3 * nq_tot] */
} qtaim_ias_patch_geometry;

QTAIM_INTERNAL int32_t qtaim_ias_solve_patch_source(
    qtaim_ctx *ctx,
    const qtaim_density_source *source,
    int32_t atom_cup,
    int32_t atom_other,
    double r_ball_bohr,
    int32_t n_cheb,
    int32_t m_fourier,
    qtaim_ias_patch_geometry *geom_out);

QTAIM_INTERNAL void qtaim_ias_patch_geometry_free(qtaim_ias_patch_geometry *geom);

QTAIM_INTERNAL char *qtaim_wfx_read_file_buf(const char *path, size_t *len_out, int32_t *status_out);
QTAIM_INTERNAL char *qtaim_wfx_read_raw_file_buf(const char *path, size_t *len_out, int32_t *status_out);
QTAIM_INTERNAL double qtaim_wfx_strtod_fortran(const char *s, char **endptr);
QTAIM_INTERNAL qtaim_wfn *qtaim_wfx_load_wfn_buffer_internal(
    const char *buf,
    size_t len,
    int32_t *status_out);
#ifdef QTAIM_HAVE_HDF5
QTAIM_INTERNAL int32_t qtaim_wfx_unfold_raw_primitives_internal(
    const qtaim_wfn *wfn,
    int32_t **ctr_out,
    int32_t **typ_out,
    int32_t **lxyz_out,
    double **exp_out,
    double **mo_prim_re_out,
    double **mo_prim_im_out);
#endif
QTAIM_INTERNAL int qtaim_aimh5_buf_has_magic(const char *buf, size_t len);
QTAIM_INTERNAL int qtaim_aimh5_file_has_magic(const char *path);
QTAIM_INTERNAL char *qtaim_aimh5_read_as_wfx_buf(const char *aimh5_path, size_t *len_out, int32_t *status_out);

/* Cross-module helpers exposed from modular QTAIM core splits */
QTAIM_INTERNAL void qtaim_eval_maxwell_point(
    const qtaim_wfn *wfn,
    const double *pt,
    int32_t punctured_atom_A,
    const int idx_xp1[560],
    const int idx_yp1[560],
    const int idx_zp1[560],
    double *mode_scratch,
    double *phi_tot_p,
    double *E_tot_p,
    double *phi_e_p,
    double *E_e_p,
    double *u_iqa_p);

#define QTAIM_MAD_LMAX_MAX    8
#define QTAIM_MAD_EXPS        9     /* exponents 0..8 of a monomial */
#define QTAIM_MAD_NPOLY       (QTAIM_MAD_EXPS * QTAIM_MAD_EXPS * QTAIM_MAD_EXPS)
#define QTAIM_MAD_NMON_MAX    165   /* monomials of degree <= 8 */

struct qtaim_multipole_approx_density {
    int32_t    n_atoms, lmax, nlm, nmon, nterm;
    double    *xyz;       /* [3 n_atoms] */
    int32_t   *n_node;    /* [n_atoms] nodes in t, t[0] = 0 */
    qtaim_int *t_off;     /* [n_atoms + 1] offsets into t */
    double    *t;         /* node abscissae t = r^2 */
    double    *coef;      /* [4 nlm t_off[n_atoms]]: atom A, channel lm, node i, then 4 spline coefficients */
    double    *kappa;     /* [n_atoms] decay rate in t beyond the last node */
    int32_t   *mon;       /* [3 nmon] exponents of the monomials */
    int32_t   *ptr;       /* [10 nlm + 1] CSR rows: S, Sx, Sy, Sz, Sxx, Sxy, Sxz, Syy, Syz, Szz of each lm */
    int32_t   *mi;        /* [nterm] */
    double    *cf;        /* [nterm] */
    int32_t    n_angular; /* points of the angular rule of the build */
};

QTAIM_INTERNAL int32_t qtaim_mad_check_source(const qtaim_density_source *src);
QTAIM_INTERNAL int32_t qtaim_mad_wfn_eval(
    void *user, const double xyz[3], int32_t deriv_order, double *scratch,
    double *rho, double grad[3], double hess[9]);
QTAIM_INTERNAL int32_t qtaim_mad_uf_find(int32_t *parent, int32_t a);
QTAIM_INTERNAL void qtaim_mad_sort_idx(int32_t *idx, int32_t n, const double *v, int descending);

#ifdef QTAIM_HAVE_HDF5
QTAIM_INTERNAL int32_t qtaim_mad_export_raw(
    const qtaim_multipole_approx_density *approx,
    int32_t *n_atoms_out,
    int32_t *lmax_out,
    int32_t *nlm_out,
    int32_t *n_angular_out,
    const double **xyz_out,
    const int32_t **n_node_out,
    const qtaim_int **t_off_out,
    const double **t_out,
    const double **coef_out,
    const double **kappa_out);
QTAIM_INTERNAL qtaim_multipole_approx_density *qtaim_mad_import_raw(
    int32_t n_atoms,
    int32_t lmax,
    int32_t n_angular,
    const double *xyz,
    const int32_t *n_node,
    const qtaim_int *t_off,
    const double *t,
    const double *coef,
    const double *kappa,
    int32_t *status_out);
#endif

#endif /* QTAIM_INTERNAL_H */
