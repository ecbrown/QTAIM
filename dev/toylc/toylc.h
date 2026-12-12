/*
 * toylc.h -- the 1.8.0 H2+ L_chem toy: a fast analytic four-component test density with one dial per term.
 * A MODEL for testing the 1.8.0 integrator. It solves no wave equation and nothing computed from it is a property of
 * H2+. See TOY_LC.md for the formulas, for what is exact, and for what each dial does not represent.
 *
 * Units: Hartree atomic units, hbar = m_e = e = 4 pi eps0 = 1; the electron has charge -1. Large component psi_L (a
 * two-spinor), small component by restricted kinetic balance
 *     psi_S = sigma . pi psi_L / (2 c),    pi = -i grad + a(r),    a = A / c,
 * so that the magnetic field in units of hbar / (e a0^2) is b = curl a (c b is B in Gaussian atomic units).
 * J0 = (|psi_L|^2 + |psi_S|^2) / N is the default selector (flow grad J0) and j = c psi^+ alpha psi / N is the Dirac
 * number current (the electric current is -j).
 *
 * Thread safety: a built state is read only; evaluation uses the stack only and no global mutable state.
 * toylc_build_delta and the quadrature allocate working states and free them before they return.
 * SPDX-License-Identifier: MIT
 */
#ifndef TOYLC_H
#define TOYLC_H

#include <stdint.h>

/* speed of light, atomic units: QTAIM_C_AU of include/QTAIM.h, the CODATA 2018 inverse fine-structure constant (2022:
 * 137.035999177) */
#define TOYLC_C_LIGHT 137.035999084
/* the masses, mu and g below: CODATA 2022 values read from physics.nist.gov on 2026-12-05 */
#define TOYLC_M_PROTON 1836.152673426   /* proton mass, electron masses */
#define TOYLC_M_DEUTERON 3670.482967655 /* deuteron mass, electron masses */
#define TOYLC_MU_PROTON 2.79284734463   /* proton magnetic moment, nuclear magnetons */
#define TOYLC_G_ELECTRON 2.00231930436092 /* electron g factor, magnitude */
#define TOYLC_HF_ETA (8.0 / 3.0)          /* default size of the contact response, see toylc_hf_eps */

enum toylc_status {
    TOYLC_OK = 0,
    TOYLC_EINVAL = -1, /* parameters, computed normalisations/potentials or results out of range or non-finite */
    TOYLC_ENORM = -2,  /* no closed-form normalisation: the state is usable with N = 1 until toylc_set_norm */
    TOYLC_ECUSP = -3,  /* derivatives requested exactly on a point-nucleus cusp */
    TOYLC_ENOREF = -4, /* no exact reference for this state (toylc_flow_map) */
    TOYLC_ECONVERGE = -5, /* an iteration did not converge (toylc_undeform) */
    TOYLC_ENOMEM = -6    /* no memory for a working state (toylc_build_delta, the quadrature) */
};

enum toylc_kind {
    TOYLC_GAUSS = 0, /* exp(-expo |r - X|^2) */
    TOYLC_SLATER = 1 /* exp(-expo sqrt(|r - X|^2 + smooth^2)); smooth = 0 is the point-nucleus cusp */
};

#define TOYLC_MAX_RADIAL 6 /* radial functions per centre */
#define TOYLC_MAX_PRIM 128 /* primitives of a built state */
#define TOYLC_MAX_DRIVE 4  /* modes of the periodic drive */

enum toylc_drive_kind {
    TOYLC_DRIVE_SHIFT = 1,  /* F(Y) = Y - eps u g(Y) */
    TOYLC_DRIVE_STRAIN = 2, /* F(Y) = Y - eps S (Y - c) g(Y), S symmetric */
    TOYLC_DRIVE_TWIST = 3,  /* F(Y) = c + R_u(-eps g(Y)) (Y - c): preserves volume exactly */
    TOYLC_DRIVE_ROTATE = 4  /* F(Y) = c + R_u(-(omega t + phase)) (Y - c): a uniform rigid rotation */
};

/* one mode of the drive: g(Y) = exp(-|Y - c|^2 / width^2) (width HUGE_VAL: g = 1), eps(t) = amp cos(omega t + phase) */
typedef struct toylc_drive {
    int32_t kind;
    double center[3];
    double width;
    double u[3]; /* SHIFT: displacement; TWIST, ROTATE: axis */
    double S[6]; /* STRAIN: xx yy zz xy xz yz */
    double amp, omega, phase;
} toylc_drive;

typedef struct toylc_radial {
    int32_t kind; /* enum toylc_kind */
    double expo;  /* Gaussian exponent or Slater inverse length, > 0 */
    double coef;  /* contraction coefficient */
} toylc_radial;

/* The dials. Set the defaults with toylc_params_default, then change what is needed. */
typedef struct toylc_params {
    double c;             /* speed of light of the small component; HUGE_VAL: nonrelativistic */
    double X[2][3];       /* nuclear positions A and B: the frame of the clamped (or conditional) density */
    double w_re[2], w_im[2]; /* weight of the function of each centre */
    int32_t n_rad[2];
    toylc_radial rad[2][TOYLC_MAX_RADIAL];
    double smooth[2];     /* finite nuclear size: smoothing length of each nucleus, >= 0 */
    double chi_re[2], chi_im[2]; /* electron spinor (up, down); normalised by toylc_build */
    /* hyperfine contact response, amplitude form (Gate A): the weight of nucleus N's radial functions (not the
     * distortion multipliers below) is multiplied by 1 + hf_eps[N]. In ref/toylc_ref_gatea.c, gauss_maximum is
     * documented only for 4 alpha d^2 up to about 700 and moderate weight ratios (it overflows beyond), as
     * MEASURED.txt shows: at 4 alpha d^2 = 900 (d = 15, wA = 1, wB = 0.8), refga_at returns 0
     * (u_s = +3.7273421713436318e-03, u_max = +-15, |u_max[0] + d| + |u_max[1] - d| = 0.000e+00) while raising
     * FP invalid/divbyzero/overflow exceptions (mask 7); for wA = 5e-153, wB = 1e153 it returns status = -1 at
     * 4 alpha d^2 = 712 (d = 13.3416640641263342, measured u_max[0] = 0, exact u_max[0] = +nan, |error| = 1.000e+00,
     * mask 0) and status = 0 at 4 alpha d^2 = 900 (d = 15, u_s = -1.1751499962097620e+01, u_max = +-15, mask 7). */
    double hf_eps[2];
    /* static electric field, atomic units: each centre's function times
     * exp(-e_polar E . (r - X_N) - e_transfer E . (X_N - midpoint)) */
    double E[3];
    double e_polar;    /* atomic polarisation coefficient */
    double e_transfer; /* charge transfer coefficient */
    /* static magnetic field b = curl a in units of hbar / (e a0^2), a(r) = b x (r - b_origin) / 2: each function
     * carries the London phase exp(-i a(X_N) . r); b_dia contracts it across the field */
    double b[3];
    /* gauge origin: J0 and j do not depend on it in exact arithmetic, but London-phase cancellation in the jets loses
     * relative accuracy with the order when b_origin or the nuclei are far from the origin; accuracy at orders >= 2 is
     * not guaranteed beyond a few tens of bohr from the gauge origin (see toylc_eval_jet and TOY_LC.md) */
    double b_origin[3];
    double b_dia;       /* 1: the diamagnetic contraction exact for an isotropic oscillator function; 0: none */
    /* periodic drive: a moving deformation of the static state, composed mode by mode (mode 0 first): the density at
     * (r, t) is J0_s(X) det dX/dr with X = F_{n-1}(... F_0(r)), and the current j = adj(dX/dr) (j_s(X) - J0_s(X) dX/dt),
     * so that d J0/dt + div j = det dX/dr (div j_s)(X) exactly */
    int32_t n_drive;
    toylc_drive drive[TOYLC_MAX_DRIVE];
    /* distortions of each centre's radial functions (not their hf_eps copies): its radial function f becomes
     * (1 + sum of the multipliers below) f, with d = r - X_N; each monomial is a primitive of its own, so that every
     * amplitude sits in its spinor */
    double quad[2], quad_axis[2][3];   /* nuclear quadrupole: quad (3 (n . d)^2 - d^2), n the unit quad_axis */
    double dip[2], dip_moment[2][3];   /* spin-dipolar hyperfine: dip sum_k sigma_k (3 d_k (m . d) - m_k d^2) */
    /* on both centres, with the fields E and b above: nonlinear electric response nl2 (E . d)^2 + nl3 (E . d)^3, and
     * magneto-optic mo_spin (E . d) (b . sigma) + i mo_phase (E x b) . d */
    double nl2, nl3, mo_spin, mo_phase;
    /* vector potentials of the nuclei, with smoothing length vp_smooth (> 0 where one acts at finite c); they scale as
     * 1 / c^2 and vanish at c = infinity:
     *   hyperfine: a = m x d / (2 M_p c^2 s^3), m = hf_moment[N] in nuclear magnetons, s = sqrt(d^2 + vp_smooth^2)
     *   a nucleus (charge 1) of velocity V = v_nuc[N]: gaunt V / (c^2 s), and
     *   breit (V (1 / s + vp_smooth^2 / s^3) + (V . d) d / s^3) / (2 c^2)
     * and, independent of c, the translation factor exp(i etf V . (r - midpoint)) on that nucleus' functions */
    double hf_moment[2][3], vp_smooth;
    double v_nuc[2][3], gaunt, breit, etf;
    /* rotation with angular velocity rot about rot_origin: a = -rot x (r - rot_origin) with London phases per centre and
     * no dilation, the magnetic dial's formulas with b = -2 rot, added to it (accuracy at orders >= 2 is likewise not
     * guaranteed beyond a few tens of bohr from rot_origin) */
    double rot[3], rot_origin[3];
} toylc_params;

/* one primitive of the large component:
 *   C_alpha P(d) exp(-d^T M d - zeta sqrt(|d|^2 + a^2) [Slater] + v . d + g0),   d = r - X */
typedef struct toylc_prim {
    int32_t kind;   /* enum toylc_kind */
    int32_t center; /* 0 or 1 */
    int32_t pert;   /* 1: part of the perturbation whose effect eval also returns without cancellation */
    int32_t deg;    /* degree of the polynomial prefactor P, 0 to 3 */
    double X[3];
    double M[6]; /* real symmetric: xx yy zz xy xz yz */
    double zeta, a;
    double vr[3], vi[3];
    double g0r, g0i;
    double Pr[20], Pi[20]; /* coefficients of P in the jet monomial order (degree <= 3) */
    double Cr[2], Ci[2];   /* spinor coefficient */
    int32_t tag;           /* which dial built it, its centre and radial function: matches two builds */
    int32_t has_delta;     /* 1: the perturbation changes this primitive (toylc_build_delta) */
    /* perturbed minus base: quadratic form, inverse length, smoothing squared, linear and constant exponents, spinor */
    double dM[6], dzeta, da2, dvr[3], dvi[3], dg0r, dg0i, dCr[2], dCi[2];
} toylc_prim;

#define TOYLC_MAX_SOURCE 8
enum toylc_source_kind {
    TOYLC_SOURCE_DIPOLE = 1, /* v x d / s^3 */
    TOYLC_SOURCE_GAUNT = 2,  /* v / s */
    TOYLC_SOURCE_BREIT = 3   /* (v (1 / s + s0^2 / s^3) + (v . d) d / s^3) / 2 */
};
/* a nonlinear part of the vector potential, d = r - X, s = sqrt(d^2 + s0^2) */
typedef struct toylc_source {
    int32_t kind;
    double X[3], v[3], s0;
} toylc_source;

/* the vector potential a = A / c of pi = -i grad + a */
typedef struct toylc_vecpot {
    double a0[3], A[9]; /* regular part: a_i = a0_i + sum_j A[3 i + j] r_j */
} toylc_vecpot;

enum toylc_norm_flags {
    TOYLC_NORM_EXACT = 0,
    TOYLC_NORM_SUPPLIED = 1,  /* set by toylc_set_norm */
    TOYLC_NORM_NONE = 2,      /* no closed form: N = 1 */
    TOYLC_NORM_QUADRATURE = 3 /* set by toylc_normalize_numeric */
};

typedef struct toylc_state {
    double c, kappa; /* kappa = 1 / (4 c^2), 0 for c = HUGE_VAL */
    int32_t n_prim;
    int32_t norm_flags;
    double N0, dN; /* normalisation integral without the perturbation, and the perturbation's change of it */
    double norm_estimate; /* of the quadrature, relative to N0; 0 for closed forms */
    double kappa_delta;   /* the perturbation's change of kappa */
    toylc_vecpot vp, vpd; /* the vector potential without the perturbation, and the perturbation's part of it */
    int32_t n_src, n_srcd;
    toylc_source src[TOYLC_MAX_SOURCE], srcd[TOYLC_MAX_SOURCE]; /* likewise, its nonlinear parts */
    double X[2][3];
    int32_t n_drive;
    int32_t axial; /* 1: the static state is axially symmetric about a z axis through the nuclei with an azimuthal
                    * current, by construction (every transverse dial exactly zero): toylc_flow_map applies */
    double t;      /* the time of evaluation (toylc_set_time) */
    toylc_drive drive[TOYLC_MAX_DRIVE];
    toylc_prim prim[TOYLC_MAX_PRIM];
} toylc_state;

/* sets the time at which a driven state is evaluated (a state is read only during evaluation: set the time on a copy
 * to evaluate at several times at once) */
static inline void toylc_set_time(toylc_state *s, double t) { s->t = t; }

/* the inverse deformation X_t(r) with its Jacobian dX_i / dr_k (row major, nullable) and dX/dt (nullable) */
void toylc_deform(const toylc_state *s, const double r[3], double t, double X[3], double DX[9], double Xt[3]);
/* r with X_t(r) = X (Newton per mode; TOYLC_EINVAL for non-finite inputs, TOYLC_ECONVERGE if it fails) */
int32_t toylc_undeform(const toylc_state *s, const double X[3], double t, double r[3]);
/*
 * The exact flow map of the velocity j / J0 from (r0, t0) to t1, with its Jacobian F = d r1 / d r0 (nullable), for
 * axial states away from cusps and nodal points J0 = 0 (TOYLC_EINVAL for non-finite inputs, TOYLC_ENOREF otherwise):
 * r1 = X_t1^-1( R(Omega(X0) (t1 - t0)) X0 ), X0 = X_t0(r0), where
 * Omega = j_s,phi / (distance from the axis x J0_s) is constant on every circle about the axis.
 */
int32_t toylc_flow_map(const toylc_state *s, const double r0[3], double t0, double t1, double r1[3], double F[9]);
/* a test of the machinery (not the electron's flow, which is that of j / J0): the exact flow map of jc / J0,
 * r1 = X_t1^-1(X_t0(r0)), F as above (TOYLC_EINVAL for non-finite inputs) */
int32_t toylc_convective_flow_map(const toylc_state *s, const double r0[3], double t0, double t1, double r1[3],
                                  double F[9]);

void toylc_params_default(toylc_params *p);
/* builds the primitives and the closed-form normalisation; returns an enum toylc_status (TOYLC_EINVAL if any parameter
 * or derived primitive/normalisation overflows or underflows the usable double range, leaving *s unchanged on error) */
int32_t toylc_build(const toylc_params *p, toylc_state *s);
/*
 * Designates any dial, or several, as the perturbation: the state evaluates the density of `full`, and dJ0 and dj are
 * its change from `base`, formed from the differences of the parameters (an expm1 of the change of each exponent),
 * never by subtracting two densities. Nuclear positions and functions must agree; `full` may add dials. N0 is the base
 * state's (closed form, else quadrature) and dN the quadrature of the change itself. TOYLC_EINVAL when the nuclei
 * coincide (X[0] == X[1]), when parameters or normalisations are out of range, or when `base` has a function or source
 * absent in `full`; TOYLC_ENOMEM when a working state cannot be allocated. Leaves *s unchanged on error.
 */
int32_t toylc_build_delta(const toylc_params *full, const toylc_params *base, toylc_state *s);
/* a primitive with its change applied: the perturbed primitive */
void toylc_prim_full(const toylc_prim *p, toylc_prim *full);
/* supplies N (N0 without and N0 + dN with the perturbation), for states without a closed form */
void toylc_set_norm(toylc_state *s, double N0, double dN);
/* closed-form N0 and dN of a built state; TOYLC_ENORM where there is none */
int32_t toylc_norm_closed(const toylc_state *s, double *N0, double *dN);
/*
 * N0 and dN by Gauss-Legendre quadrature in prolate spheroidal coordinates about the two nuclei (panels graded toward
 * them, with a floor on the innermost panel width), dN integrated by itself; sets the state's norm. order: points per
 * panel, 12 to 40. estimate receives the difference from the rule with four points fewer, relative to N0: an estimate,
 * not a bound. TOYLC_EINVAL when the nuclei coincide or the integral is non-finite/non-positive, TOYLC_ENOMEM when its
 * working state cannot be allocated.
 */
int32_t toylc_normalize_numeric(toylc_state *s, int32_t order, double *estimate);

/* electron spin direction s = chi^+ sigma chi of the normalised spinor */
void toylc_spin(const toylc_params *p, double s[3]);
/*
 * Size of the contact hyperfine response for a nuclear moment m (a vector, in nuclear magnetons) and electron spin s:
 *     eps = -eta (g_e / 2) (s . m) / (4 M_p c^2)
 * eta = 8/3 makes |eps| equal to the hydrogen 1s contact energy in hartree for aligned proton and electron spins and an
 * infinitely heavy proton (the reduced-mass factor, -0.16 %, is not included).
 */
double toylc_hf_eps(const double m[3], const double s[3], double c, double eta);

/* named parameter sets; returns TOYLC_EINVAL for an unknown name */
int32_t toylc_preset(const char *name, toylc_params *p);
const char *toylc_preset_name(int32_t i); /* NULL past the end */

/* ---- evaluation ----
 * Symmetric index order: second derivatives xx yy zz xy xz yz; third xxx yyy zzz xxy xxz xyy yyz xzz yzz xyz. */
typedef struct toylc_point {
    int32_t order; /* highest derivative order of J0 filled (0 to 3) */
    double J0, g[3], H[6], T[10];
    /* J0 minus J0 of the state without the perturbation primitives, formed without cancellation */
    double dJ0, dg[3], dH[6], dT[10];
    double j[3], Dj[9], divj; /* Dirac current; Dj[3 i + k] = d j_i / d x_k (order >= 1) */
    double dj[3], dDj[9];     /* the perturbation's part of j and Dj */
    double rhoL;              /* |psi_L|^2 / N */
    double lapL;              /* laplacian of rhoL (order >= 1) */
    double GL, KL;            /* |pi psi_L|^2 / 2N and Re psi_L^+ pi^2 psi_L / 2N; KL needs order >= 1. Driven states:
                               * lapL, GL, KL are NaN */
    /* time derivatives: J0t = dJ0/dt (zero for static states), gt = d grad J0 / dt (order >= 1), Ht = d Hessian / dt
     * (order >= 2); and the continuity source, J0t + divj = source, exactly: div j for static states (order >= 1; NaN
     * at order 0), the transported static divergence det dX/dr (div j_s)(X) for driven ones (order >= 0) */
    double J0t, gt[3], Ht[6];
    double source;
    /* a test of the drive's machinery, not a current of the model: jc = -J0 (dX/dr)^-1 dX/dt, the part of j carried
     * by the deformation alone, and its gradient (order >= 1); zero for static states; J0t + div jc = 0 for every state.
     * Lagrangian structures follow j / J0: where source != 0, report the source and claim no conservation */
    double jc[3], Djc[9];
} toylc_point;

/* the velocity j / J0 and, for order >= 1, its gradient du_i / dx_k (row major, nullable) */
static inline void toylc_velocity(const toylc_point *p, double u[3], double Du[9])
{
    for (int i = 0; i < 3; ++i) {
        u[i] = p->j[i] / p->J0;
        if (Du)
            for (int k = 0; k < 3; ++k) Du[3 * i + k] = p->Dj[3 * i + k] / p->J0 - u[i] * p->g[k] / p->J0;
    }
}

int32_t toylc_eval(const toylc_state *s, const double r[3], int32_t order, toylc_point *pt);

/* ---- jets to sixth order ----
 * Derivatives of J0, dJ0 and j up to total order 6, in the component order of qtaim_eval_ao_jet: by total order, then
 * x exponent descending, then y exponent descending (value; x y z; xx xy xz yy yz zz; ...), at toylc_deriv_index.
 * Only the first (order + 1)(order + 2)(order + 3) / 6 entries of each array are written. Orders up to 3 agree bit
 * for bit with toylc_eval.
 *
 * Distance limit for magnetic (and rotating) states: the library port recentres each atom, so the toy is only used near
 * the origin. When the gauge origin or the nuclei are far from the origin, the jets of magnetic states lose relative
 * accuracy with the order, and accuracy at orders >= 2 is not guaranteed beyond a few tens of bohr from the gauge
 * origin. Measured relative errors (rel_err(J0), rel_err(j)) against the same state at the origin in MEASURED.txt:
 *   - b-gauss at the origin with b_origin = (4000, -3000, 2000) (|b_origin| = 5385.2 bohr, |N(far)/N(near) - 1| =
 *     0.000e+00): order 0 (6.497e-16, 3.854e-13), order 1 (9.280e-14, 1.047e-12), order 2 (1.649e-12, 2.610e-10),
 *     order 3 (3.205e-10, 4.748e-09), order 4 (1.389e-08, 1.090e-06), order 5 (1.534e-06, 1.315e-05),
 *     order 6 (3.288e-05, 3.397e-03);
 *   - b-gauss at T = (1000, -500, 300) (|T| = 1157.6 bohr) with b_origin = (-3000, 2500, -1700) (|b_origin| = 4259.1
 *     bohr, |T - b_origin| = 5385.2 bohr, |N(far)/N(near) - 1| = 3.397e-14): order 0 (7.678e-13, 9.707e-11),
 *     order 1 (2.376e-12, 7.112e-12), order 2 (1.721e-12, 5.352e-10), order 3 (1.034e-09, 6.327e-09),
 *     order 4 (9.720e-09, 1.433e-06), order 5 (2.829e-06, 1.377e-05), order 6 (3.530e-05, 3.237e-03);
 *   - dyadic b-axial at T = (8192, -4096, 2048) (|T| = 9385.1 bohr) with b_origin = (0, 0, 0) (|N(far)/N(near) - 1| =
 *     0.000e+00): order 0 (3.791e-16, 1.426e-13), order 1 (1.175e-13, 2.528e-11), order 2 (8.406e-12, 1.068e-08),
 *     order 3 (1.566e-08, 9.877e-07), order 4 (1.507e-06, 2.820e-04), order 5 (3.743e-04, 6.428e-02),
 *     order 6 (5.175e-02, 1.078e+01). */
#define TOYLC_MAX_ORDER 6
#define TOYLC_NDERIV 84

typedef struct toylc_jet_out {
    int32_t order;
    double J0[TOYLC_NDERIV], dJ0[TOYLC_NDERIV];
    double j[3][TOYLC_NDERIV], dj[3][TOYLC_NDERIV];
} toylc_jet_out;

/* position of d^lx_x d^ly_y d^lz_z in those arrays */
static inline int toylc_deriv_index(int lx, int ly, int lz)
{
    int n = lx + ly + lz, k = ly + lz;
    return n * (n + 1) * (n + 2) / 6 + k * (k + 1) / 2 + lz;
}

int32_t toylc_eval_jet(const toylc_state *s, const double r[3], int32_t order, toylc_jet_out *out);

static inline double toylc_h(const double H[6], int i, int j)
{
    static const int m[3][3] = {{0, 3, 4}, {3, 1, 5}, {4, 5, 2}};
    return H[m[i][j]];
}
static inline double toylc_t(const double T[10], int i, int j, int k)
{
    int n[3] = {0, 0, 0};
    ++n[i]; ++n[j]; ++n[k];
    if (n[0] == 3) return T[0];
    if (n[1] == 3) return T[1];
    if (n[2] == 3) return T[2];
    if (n[0] == 2) return n[1] ? T[3] : T[4];
    if (n[1] == 2) return n[0] ? T[5] : T[6];
    if (n[2] == 2) return n[0] ? T[7] : T[8];
    return T[9];
}

/* ---- critical points of the selector J0 (numerical, not certified) ---- */
/*
 * The floor of the search, on J0 in the state's units (a state without a norm has N = 1): the library's default
 * rho_floor. A critical point below it is listed like any other and marked TOYLC_CP_BELOW_FLOOR (a cusp never is), but
 * the list there is uncertified: the seeds do not search the tail systematically, so further points may exist and a sum
 * over everything listed means nothing. No point with J0 <= 1e-30 is listed at all.
 */
#define TOYLC_CP_FLOOR 1e-10
enum toylc_cp_flags { TOYLC_CP_CUSP = 1, TOYLC_CP_DEGENERATE = 2, TOYLC_CP_BELOW_FLOOR = 4 };

typedef struct toylc_cp {
    double x[3], J0, eig[3];
    int32_t signature; /* number of positive minus number of negative eigenvalues; -3 for a cusp maximum */
    int32_t rank, flags;
    int32_t nucleus; /* of a cusp, else -1 */
} toylc_cp;

/* damped Newton iteration on grad J0 from a seed; 0 when converged */
int32_t toylc_newton(const toylc_state *s, const double seed[3], toylc_cp *cp);
/* cusps plus Newton from nuclei, midpoints, a grid and n_extra extra seeds; returns the number found (0 if n_extra < 0
 * or max_cp <= 0). It keeps at most max_cp points, so a return of max_cp may mean that some were dropped. */
int32_t toylc_find_cps(const toylc_state *s, int32_t n_extra, const double *extra_xyz, toylc_cp *cp, int32_t max_cp);
/* n - b + r - c over nondegenerate points and cusp maxima; counts[0..3] = n b r c */
int32_t toylc_poincare_hopf(const toylc_cp *cp, int32_t n, int32_t counts[4]);
/* the same over the points not marked TOYLC_CP_BELOW_FLOOR, and in *n_below (nullable) the number so marked. When every
 * critical point of a smooth J0 at or above the floor is listed and nondegenerate, it is the Euler characteristic of the
 * region J0 >= TOYLC_CP_FLOOR, 1 when that region is a ball; by itself it does not show that none are missing. */
int32_t toylc_poincare_hopf_above(const toylc_cp *cp, int32_t n, int32_t counts[4], int32_t *n_below);
/* eigenvalues (ascending) and eigenvectors (columns) of a symmetric 3 x 3 matrix, row major */
void toylc_eig3(const double A[9], double w[3], double V[9]);

/* ---- the Gaussian-sum variant ----
 * f(r) = sum_a w_a exp(-alpha_a |r - A_a|^2) with w_a, alpha_a > 0: the model class GModel of the Lean certificate
 * statements for it (TOY_LC.md, "The Gaussian-sum variant"). A positive density of its own: not |psi|^2 of the
 * four-component model, and none of the dials acts on it. */
#define TOYLC_MAX_GSUM 16
typedef struct toylc_gsum {
    int32_t n;
    double w[TOYLC_MAX_GSUM], alpha[TOYLC_MAX_GSUM], A[TOYLC_MAX_GSUM][3];
} toylc_gsum;
/* "tetra": four centres, no symmetry, every parameter a dyadic rational */
int32_t toylc_gsum_preset(const char *name, toylc_gsum *g);
/* f and its derivatives to order 0 to 6, in the layout of toylc_jet_out.J0 */
int32_t toylc_gsum_eval(const toylc_gsum *g, const double r[3], int32_t order, double out[TOYLC_NDERIV]);
/* damped Newton from a finite seed; 0 when f > 1e-12 and |grad f| <= 1e-12 f (cp->J0 holds f; f < TOYLC_CP_FLOOR sets
 * TOYLC_CP_BELOW_FLOOR), TOYLC_EINVAL when f <= 1e-12, seed/g is invalid, or iteration does not converge */
int32_t toylc_gsum_newton(const toylc_gsum *g, const double seed[3], toylc_cp *cp);
/* Newton from every centroid of up to four centres and a grid over their box; numerical, not certified */
int32_t toylc_gsum_find_cps(const toylc_gsum *g, toylc_cp *cp, int32_t max_cp);

/* ---- quantum nuclei ----
 * The internuclear vector R = R_B - R_A is distributed: R = R0 + T xi with xi standard normal, R0 = X[1] - X[0] of the
 * params, T = s_par n n^T + s_perp (1 - n n^T), n = R0 / |R0|, each width s = (4 k mu)^(-1/4) (a harmonic ground
 * state; mu the reduced mass; k or mu HUGE_VAL: s = 0). The electron's density at R is the clamped state with the
 * nuclei at mid0 -+ R / 2, and the joint density is
 *     P(x, R) = G(R) (|psi_L(x; R)|^2 + |psi_S(x; R)|^2) / Z,     x = r - mid0, mid0 = (X[0] + X[1]) / 2,
 * G the distribution of R above, so the nuclei's own distribution is G(R) N(R) / Z with N(R) the clamped
 * normalisation. P is a sum of Gaussians times quadratics, so every field below is closed form. Gaussian radial
 * functions only; the electric field dial and the hyperfine weights are kept; a magnetic field, a drive or Slater
 * functions are refused. None of these fields is the selector J0 of a clamped state. */
#define TOYLC_MAX_QPRIM 12
#define TOYLC_MAX_QPAIR (TOYLC_MAX_QPRIM * (TOYLC_MAX_QPRIM + 1) / 2)

enum toylc_field {
    TOYLC_FIELD_ELECTRON_MID = 0, /* electron density about the nuclear midpoint: y = r - (R_A + R_B) / 2 + ... = x */
    TOYLC_FIELD_ELECTRON_CM = 1,  /* electron density about the total centre of mass: y = x_e - R_CM */
    TOYLC_FIELD_NUCLEUS_A_CM = 2, /* nucleus A's density about the total centre of mass */
    TOYLC_FIELD_NUCLEUS_B_CM = 3, /* nucleus B's, likewise */
    TOYLC_FIELD_GAMMA_CM = 4      /* Gamma_MC = rho_e + (m_e/M_A) rho_A + (m_e/M_B) rho_B, all about the total
                                   * centre of mass (Goli and Shahbazian) */
};

typedef struct toylc_nuclear {
    double mass[2];       /* nuclear masses in electron masses; HUGE_VAL: infinitely heavy */
    double k_par, k_perp; /* force constants of the fluctuations of R along and across R0, hartree / bohr^2;
                           * HUGE_VAL: frozen (k_perp = HUGE_VAL keeps the axis fixed) */
} toylc_nuclear;

typedef struct toylc_qpair {
    double scale;          /* weight / Z times the normalisation of the Gaussian in y (twice for i < j) */
    double m[3], P[6];     /* its mean and inverse covariance (xx yy zz xy xz yz) */
    double ai[3], aj[3];   /* the gradient factors of the two primitives given y: a(y) = a + A (y - m) */
    double Ai[9], Aj[9];
    double tr, eps[3];     /* trace and antisymmetric part of their conditional covariance */
    double n[2], s[3][2];  /* C_i^+ C_j and C_i^+ sigma C_j (real, imaginary) */
} toylc_qpair;

typedef struct toylc_qfield {
    int32_t field, n_part, n_pair;
    double kappa;
    double Z;         /* int int G(R) N(R) dR: the normalisation of the joint density */
    double weight[3]; /* of the parts: 1, 1 / M_A, 1 / M_B for Gamma_MC */
    toylc_qpair pair[3][TOYLC_MAX_QPAIR];
} toylc_qfield;

void toylc_nuclear_widths(const toylc_nuclear *nuc, double *s_par, double *s_perp);
/* the clamped state at internuclear vector R about the params' midpoint: the electron's density given R */
int32_t toylc_conditional(const toylc_params *p, const double R[3], toylc_state *s);
/* TOYLC_EINVAL also for a nucleus field when that nucleus's distribution about the centre of mass is a point */
int32_t toylc_qfield_build(const toylc_params *p, const toylc_nuclear *nuc, int32_t field, toylc_qfield *f);
/* the field and its derivatives to order 0 to 6 at y, in the layout of toylc_jet_out.J0 */
int32_t toylc_qfield_eval(const toylc_qfield *f, const double y[3], int32_t order, double out[TOYLC_NDERIV]);

#endif
