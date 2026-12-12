/*
 * toylc_ref_gatea.h -- exact values for the gate A dial (the hyperfine contact response, amplitude form).
 * This file and toylc_ref_gatea.c include nothing of the toy: they are an independent reference for it.
 *
 * Two functions of equal exponent on the nuclei A and B with positive weights (1 + eps_N) w_N:
 *   REFGA_GAUSS   exp(-expo |r - X|^2), four-component with restricted kinetic balance, any c > sqrt(expo / 2)
 *                 including HUGE_VAL. The interatomic surface of J0 is exactly a plane normal to the axis.
 *   REFGA_SLATER  exp(-expo |r - X|), point nuclei, c = HUGE_VAL only. The surface is exactly the sheet
 *                 r_A - r_B = ln(w_A (1 + eps_A) / (w_B (1 + eps_B))) / expo of a hyperboloid.
 * Axial coordinate u = (r - midpoint) . e with e from A to B; s is the distance from the axis.
 * SPDX-License-Identifier: MIT
 */
#ifndef TOYLC_REF_GATEA_H
#define TOYLC_REF_GATEA_H

enum { REFGA_GAUSS = 0, REFGA_SLATER = 1 };
enum { REFGA_N = 0, REFGA_M = 1, REFGA_Q = 2, REFGA_NOBS = 3 }; /* int J0, int J0 u, int J0 s^2 over a basin */
enum { REFGA_BELOW_RANGE = -2 };                                /* refga_change_of: see there */

typedef struct refga_case {
    int family;
    double expo;
    double XA[3], XB[3];
    double wA, wB;     /* unperturbed weights, > 0 */
    double epsA, epsB; /* relative changes of the weights, > -1 */
    double c;
} refga_case;

typedef struct refga_values {
    double u_s;                /* where the surface crosses the axis */
    double u_max[2];           /* the two maxima on the axis (Slater: the nuclei) */
    double norm;               /* integral of the unnormalised density */
    double obs[REFGA_NOBS][2]; /* [observable][atom 0 = A, 1 = B], of the normalised density */
} refga_values;

typedef struct refga_change {
    double du_s;
    double d[REFGA_NOBS][2];     /* obs(eps) - obs(0), formed without cancellation; d = fixed + shift */
    double fixed[REFGA_NOBS][2]; /* integral over the unperturbed basin of the change of the density */
    double shift[REFGA_NOBS][2]; /* integral of the perturbed density over the region the surface sweeps, signed */
    double lin_du_s;             /* first order in eps */
    double lin[REFGA_NOBS][2], lin_fixed[REFGA_NOBS][2], lin_shift[REFGA_NOBS][2];
} refga_change;

/* 0 on success; -1 when the case is outside the family (Slater: expo R > 600 included), has no interatomic surface of
 * this kind, or, Gaussian, lies too close to where the surface and a maximum merge for double precision (at the surface
 * or a maximum the slope of the surface equation times d below 2e-3; equal weights: 2 expo d^2 - 1 < 1e-3) */
int refga_at(const refga_case *c, refga_values *v);          /* the perturbed state (eps_A, eps_B) */
/* From eps = 0 to (eps_A, eps_B). 0 on success; -1 as refga_at. REFGA_BELOW_RANGE when the surface moves and the swept
 * or surface part of N or Q, which cannot vanish then, is below the normal double range, as exp(-2 alpha d^2) makes them
 * for Gaussians from about 4 alpha d^2 = 1400 (sooner for smaller dials): every field is then written, shift and
 * lin_shift carry no digits, and the other fields are as usual. */
int refga_change_of(const refga_case *c, refga_change *out);
/* negative inside basin A of the perturbed state, zero on its surface */
double refga_level(const refga_case *c, const double r[3]);
/* first-order normal displacement, away from A, of the unperturbed surface at a point r on it */
double refga_normal_shift(const refga_case *c, const double r[3]);

#endif
