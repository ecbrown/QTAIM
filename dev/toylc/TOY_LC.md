# TOY_LC.md: the 1.8.0 H2+ L_chem toy

A fast analytic four-component test density with one dial per 1.8.0 term, on which the new integrator is tested.

**It is a test bed, not a solution of H2+.** No wave equation is solved. Nothing computed from it is a property of H2+.
It lives in `dev/toylc/`, outside the library build; it is C17 without variable-length arrays, `_Complex` or
`threads.h`, with no mutable global state, deterministic, MIT.

## Files

| File | Content |
|---|---|
| `toylc.h`, `toylc_build.c` | dials, primitives, presets, hyperfine size |
| `toylc_eval.c` | pointwise evaluation by Taylor jets |
| `toylc_drive.c` | the periodic drive: deformation jets, inverse, flow maps |
| `toylc_nuclei.c` | quantum nuclei: closed-form densities in both frames, Gamma_MC |
| `toylc_gsum.c` | the Gaussian-sum variant and its critical points |
| `toylc_norm.c`, `toylc_quadnorm.c` | normalisation in closed form, or by quadrature |
| `toylc_cps.c` | numerical critical points of J0 (not certified) |
| `toylc_jet.h`, `toylc_jet_tables.h`, `gen_jet.c` | truncated Taylor series in three variables to degree 7, and their index tables |
| `ref/toylc_ref_gatea.{h,c}` | exact gate A values; includes nothing of the toy |
| `test/` | tests; their own quadratures (`quad.h`, Gauss-Legendre nodes by Sturm bisection, not the Newton iteration of toy and reference) and a second evaluation without jets (`naive.h`) |
| `tool/toylc_gatea.c` | prints the gate A reference table; `speed` times evaluations |

## Build and test

    cmake -S dev/toylc -B build/toylc
    cmake --build build/toylc -j 4
    ctest --test-dir build/toylc
    build/toylc/toylc_gatea                  # exact gate A values
    build/toylc/toylc_gatea speed

## The model

Units: Hartree atomic units (hbar = m_e = e = 4 pi eps0 = 1), electron charge -1. The large component is a two-spinor,
the small component follows by restricted kinetic balance,

    psi_S = sigma . pi psi_L / (2 c),     pi = -i grad + a(r),     a = A / c,

so b = curl a is the magnetic field in units of hbar / (e a0^2) (about 2.35e5 T); the field in Gaussian atomic units is
c b. The speed of light `c` is a dial; `HUGE_VAL` removes the small component exactly.

    J0 = (|psi_L|^2 + |psi_S|^2) / N          the default selector: its flow is grad J0
    j  = c psi^+ alpha psi / N                the Dirac number current (the electric current is -j)

Under kinetic balance `j = Re(psi_L^+ pi psi_L)/N + curl(psi_L^+ sigma psi_L)/(2 N)` exactly (Gordon form), so `N j`
does not depend on `c`. The large-component kinetic densities `G = |pi psi_L|^2/2N` and
`K = Re psi_L^+ pi^2 psi_L/2N` obey `K - G = -lap(|psi_L|^2/N)/4`. The atomic Lagrangian of the selector,
`-(1/4) int_basin lap J0`, vanishes on zero-flux basins of J0: an integrator test, not physics.

`psi_L` is a sum of primitives (two nuclei, each with a contracted radial function times a centre weight and one spinor
`chi`):

    C P(d) exp(-d^T M d - zeta sqrt(|d|^2 + s^2) + v . d + g0),     d = r - X

(Gaussians use `M`; Slaters use `zeta` and the finite-nucleus smoothing length `s`; `P` is a polynomial of degree <= 3;
`v` and `g0` are complex). Perturbation dials add primitives marked as such; the evaluator carries them apart and
returns `dJ0 = J0 - J0(without them)`, `dj`, and all their derivatives, formed without cancellation.

### Evaluation

`toylc_eval(state, r, order, &pt)` with order 0 to 3 returns J0 and `dJ0` with analytic spatial derivatives to that
order (the flow `grad J0`, its Jacobian, and the third derivatives a surface's curvature needs), j with its gradient and
divergence, `|psi_L|^2/N`, its Laplacian, G and K. Derivatives come from Taylor-jet arithmetic (`psi_L` to degree
order + 1), without truncation error: near the origin they are accurate to rounding, whereas for magnetic (or rotating)
states with the gauge origin or nuclei far from the origin, London-phase cancellation loses relative accuracy with the
order and accuracy at orders >= 2 is not guaranteed beyond a few tens of bohr from the gauge origin (the library port
recentres each atom, so the toy is only used near the origin; see Static magnetic field below). A built state is read
only; evaluation uses the stack only. Orders 1 and 3 agree bit for bit on the quantities both return.

The working states in `toylc_build_delta` and the quadrature are heap allocated and freed before return
(`TOYLC_ENOMEM` on allocation failure). Construction also uses a local `toylc_state` to preserve the caller's state
on error. GCC 16.2.1 with `-O2 -ffp-contract=off -fstack-usage` reports a 92,080-byte frame for `toylc_build` alone,
before its callees. Thus the earlier 66 KB peak reported for `toylc_build_delta` predates this state-preservation change
and is no longer applicable. Size a thread's stack for caller-owned states and the full call chain. The page's
WebAssembly build configures a 1 MiB stack in `dev/toyweb/build.sh`; a complete peak measurement must be repeated
when the call chain or compiler changes.

`toylc_eval_jet(state, r, order, &jets)` gives all derivatives of J0, dJ0, j and dj to order 4, 5 or 6 (or lower) in
the component order of `qtaim_eval_ao_jet` (by total order, x exponent descending, then y). Order K needs `psi_L` to
degree K + 1: the jets go to degree 7. Orders 0 to 3 agree bit for bit with `toylc_eval`, and nothing above the order
asked for is computed. For magnetic (or rotating) states, accuracy at orders >= 2 is not guaranteed beyond a few tens of
bohr from the gauge origin (see Static magnetic field below for the measured relative errors through order 6).
`dev/ANALYTIC_JETS.md` gives the formulas, the checks and the cost.

Cost, one thread (load average about 2), gate A states of three primitives: from 0.26 us (Gaussians, order 0) and
0.40 us (Slaters) to 3.5 and 6.4 us (order 3), 7 and 14 us (order 4), 14 and 28 us (order 5), 27 and 62 us (order 6).
`toylc_gatea speed` repeats the measurement.

### Normalisation

Closed form for Gaussians (any quadratic exponent, complex linear terms, polynomial prefactors, a linear vector
potential) including the small component, and for point-nucleus 1s Slaters without field (equal inverse lengths on the
two centres). Otherwise (other Slater states, and any state with the nuclei's vector potentials) `toylc_build` returns
`TOYLC_ENORM`, N = 1; `toylc_normalize_numeric` computes N by quadrature, `toylc_set_norm` accepts a value. A
Gaussian state costs about 25 us per pair of primitives to normalise (0.9 ms for 8 primitives in a field); evaluation
does not depend on it.

Each pair of Gaussians is integrated about a point near its centres (their midpoint rounded to multiples of 8 bohr), so
the normalisation N of a molecule far from the origin keeps its digits (pointwise jets of magnetic states at orders >= 2
still require nuclei near the gauge origin; see Static magnetic field below); integrated about the origin, the constant
of the Gaussian product
cancels terms growing with the square of the distance (N wrong by 3e-12 at 100 bohr, found by the integrator review).
Pairs near the origin are computed as before: the presets' normalisations are the same bits. With the offset preset
shifted by up to 10000 bohr, N and the change of N agree to 2e-14 between gcc and clang builds with and without fused
operations, by the closed form and by quadrature (before the midpoint rule, up to 5e-9 apart).

### Critical points

`toylc_find_cps` runs damped Newton from seeds at the nuclei and between them, a grid and any extra seeds, and then
ascends J0 from each nucleus itself, because Newton reaches the maximum at a sharply smoothed nucleus only from within
about the smoothing length (the other seeds missed it at smoothing 0.05; the Poincare-Hopf check refused). Nothing is
certified and completeness is not claimed. The presets' critical points are the same bits as before the ascent.

**The floor.** A point other than a cusp with J0 < `TOYLC_CP_FLOOR` = 1e-10 (the library's default `rho_floor`, in the
state's units; N = 1 without a norm) is marked `TOYLC_CP_BELOW_FLOOR`, and `toylc_poincare_hopf_above` sums over the
others and counts the marked ones. Marked points stay listed, but below the floor the list is uncertified: the seeds do
not search there systematically, and a sum over everything listed means nothing. `toylc_newton` also gives up where
J0 <= 1e-30, so no point below that is listed. A caller that shows n - b + r - c should show the sum at or above the
floor, name the floor, and show marked points as uncertified. Above the floor nothing is certified either: the built-in
seeds miss a ring point at J0 = 0.04 of a strongly strained driven state (`test_drive.c`).

With every dial on at once (`every_dial` in `test_core.c`; N = 3.0419 by `toylc_normalize_numeric`) J0 has, besides 2
maxima and a bond point, critical points in its tail: a cage at J0 = 6.7e-21 with a ring at 1.5e-20 (4.3 bohr from the
origin), a cage at 2.7e-21 with a ring at 4.3e-20 (4.4 to 4.5 bohr), and a maximum at 5.5e-27 with a bond point at
9.2e-29, 0.14 bohr from it (5.5 to 5.7 bohr). They are not rounding: an independent evaluator of J0 in quadruple
precision finds the same nine points, with the same J0 to 1e-14. All nine give n - b + r - c = 3 - 2 + 2 - 2 = 1, and
the degree of grad J0 / |grad J0| on spheres (refined where the direction turns) agrees with them radius by radius from
4 to 10 bohr. Dense seeding from 3 to 8 bohr and a close search around the far maximum found no others; completeness is
not claimed. The features are 0.01 to 0.1 bohr across and mostly beyond the built-in seeds, so which tail points are
listed depends on the seeds. The quadruple precision and sphere programs are not part of the branch; `test_core.c`
keeps their points and values.

A bond point falls below the floor too when the nuclei are far apart (1s Slaters of exponent 1: beyond about 22.5
bohr); it stays listed, marked, and the sum at or above the floor is then 2, one for each region where J0 reaches the
floor.

### Point nuclei under kinetic balance

With unsmoothed Slater functions and finite `c`, J0 is **not continuous at a nucleus**: the small component of one
centre's cusp interferes with the other's gradient, so J0 depends on the direction of approach (measured jump
5.6e-6 relative at R = 2, c = 137). The exact Dirac density with a point nucleus does not do this. Use `c = HUGE_VAL`,
a smoothing length, or Gaussians. At a cusp exactly, evaluation returns `TOYLC_ECUSP`.

### Designating the perturbation

`toylc_build` returns `dJ0` for the hyperfine dial only. Every term of the ledger, and any combination, can be
designated by a change that keeps every function and source of the base: `toylc_build_delta(&full, &base, &state)`
evaluates the density of `full`, with `dJ0` and `dj` (all derivatives) its change from `base`. Dials may be added or
changed; coincident nuclei (`X[0] == X[1]`), switching off a dial that added functions or sources (the distortions, the hyperfine contact, the nuclei's
potentials), turning a quadrupole axis to one with fewer monomials, or changing `vp_smooth` returns `TOYLC_EINVAL`. The change is formed from parameter differences: each primitive's change is
`(C + dC) f (exp(dE) - 1) + dC f`, with `dE` the change of its exponent built as a jet and `exp(dE) - 1` by `expm1`
and the series without its constant; changes of the vector potential and of c enter the small component directly. So
nothing is lost at small couplings: `dJ0/lambda` for the electric and magnetic fields agrees between couplings of
1e-9 and 1e-12 to 6e-11. `N0` is the base state's normalisation and `dN` the quadrature of the change itself
(`norm_estimate` reports the quadrature's own estimate). Tests (test/test_delta.c): against two states built apart,
J0 and dJ0 to order 3 agree to 3e-14 for the electric and magnetic fields (singly and together), the speed of light
(the Dirac term, from c = infinity) and the finite nuclear size on Slaters; for the hyperfine dial the delta state
reproduces the gate A split bit for bit.

## Dials

Each dial states its formula, its behaviour under parity P and time reversal T (T: `psi -> i sigma_y psi*`, magnetic
fields, moments, spins and velocities reversed), its scaling, a null test, an exact value where there is one, and what
it does not represent.

| dial | parameters (`toylc_params` unless said) | exact check |
|---|---|---|
| speed of light | `c` | `J0(c) - J0(inf) ~ c^-2` |
| hyperfine contact, amplitude form (gate A) | `hf_eps` | exact surfaces and basin values (`ref/`) |
| finite nuclear size | `smooth` | `K_2` normalisation |
| nuclear quadrupole | `quad`, `quad_axis` | closed-form norm and quadrupole |
| spin-dipolar hyperfine | `dip`, `dip_moment` | closed-form norm |
| nonlinear electric | `nl2`, `nl3` | closed-form dipole |
| magneto-optic | `mo_spin`, `mo_phase` | closed-form density and current |
| static electric field | `E`, `e_polar`, `e_transfer` | exact dipole; Gaussian-pair surfaces |
| static magnetic field | `b`, `b_origin`, `b_dia` | gauge independence near `b_origin`; Fock-Darwin state |
| rotation | `rot`, `rot_origin` | equals the magnetic dial; Larmor |
| hyperfine potential, moving nuclei | `hf_moment`, `v_nuc`, `gaunt`, `breit`, `etf`, `vp_smooth` | current identities; Galilean boost |
| periodic drive | `n_drive`, `drive[]` | continuity; flow maps |
| quantum nuclei | `toylc_nuclear` with `toylc_qfield_*` | independent quadratures; centre of mass |
| Gaussian-sum variant (not a dial) | `toylc_gsum` | critical points listed; Lean certificate on `dev-1.8.0-lean`, not reviewed |

All the `toylc_params` dials can be designated as the perturbation (`toylc_build_delta`) as additions or changes that
keep every function and source of the base; the drive must be the same in both states.

### Speed of light `c`

Enters `psi_S` and N. `J0(c) - J0(inf)` scales as `c^-2` (test: ratio between c = 137 and 1370 is 100 to 3.3e-5).
Not represented: kinetic balance is not the Dirac relation `psi_S = c sigma.p psi_L / (E - V + c^2)`; there is no
`r^(2(gamma-1))` singularity of the Dirac point nucleus and no negative-energy physics.

### Hyperfine contact response, amplitude form (the gate A dial)

    nucleus N's radial functions' weight (not the distortion multipliers) is multiplied by 1 + eps_N,
    eps_N = -eta (g_e/2) (s . m_N) / (4 M_p c^2)        (toylc_hf_eps; eta = 8/3 by default)

with `s = chi^+ sigma chi` and `m_N` the nuclear moment in nuclear magnetons. For a proton moment (m = 2.79284734463)
with the electron spin along it `eps = -5.406063561244e-08`: eta = 8/3 makes |eps| the hydrogen 1s contact energy in
hartree for aligned spins and an infinitely heavy proton (the reduced-mass factor, -0.16 %, is not included).
Inputs: g_e, the proton moment and masses are CODATA 2022 values read from physics.nist.gov on 2026-12-05; c is the
library's `QTAIM_C_AU` = 137.035999084, the CODATA 2018 inverse fine-structure constant (2022: 137.035999177; |eps|
would change by 1.4e-9 of itself, in toy and reference alike). Every preset sizes eps with this physical c, the
c = infinity Slater presets included, whose density is nonrelativistic.

* P, T: `s . m` is a scalar, even under both (s and m are axial and T-odd).
* Scaling: linear in the moments, `1/(M_p c^2)` (alpha^2 m_e/M_p).
* Null tests: spin normal to the moment gives `eps = 0`; equal `eps` on both nuclei only rescales `psi_L`, so J0 does
  not change at all (tested to 8.5e-16 of the dial).
* Gate A quantities are density integrals over basins (populations and moments). No hyperfine energy and no energy
  partition enters.
* Not represented: the shape of a real contact response (short ranged; here a whole atomic function is rescaled), its
  symmetric part (equal on both nuclei, invisible here), spin dipolar and magnetic-vector-potential parts (later dials).
  `eta` sets a size; it is not a derived coefficient.

### Finite nuclear size (smoothing length of a Slater function)

    exp(-zeta |r - X_N|)  ->  exp(-zeta sqrt(|r - X_N|^2 + a_N^2))        (smooth[N] = a_N, bohr)

* P, T: a scalar length, even under both.
* Scaling: the density changes within about a_N of the nucleus; for one function at zeta = 1 and c = infinity the
  normalisation obeys `N(a) - N(0) = -pi a^2 (1 + a^2 (ln a + gamma - 3/4) + ...)`.
* Null tests: a = 0 is the point nucleus; Gaussian functions are unchanged by any a (bit for bit).
* Exact (test/test_dials.c, c = infinity; the small component adds to N at finite c): `N = 4 pi a^2 K_2(2 zeta a) /
  (2 zeta)` (9e-16), `J0(X) = exp(-2 zeta a)/N` with zero gradient there, and the series above at a = 1e-3 (7e-10).
  With finite c the smoothing removes the point nucleus's discontinuity of J0 under kinetic balance.
* **Not represented:** a charge distribution of any particular nucleus (the form is chosen for smoothness; the length
  is an input), and nothing else of the nuclear structure. `toylc_build_delta` designates it as a perturbation.

### Distortions of a nucleus' functions

The next dials multiply each centre's radial functions f (not their hyperfine copies) by `1 + sum of the multipliers`,
each a polynomial in `d = r - X_N` with spin-matrix coefficients. Every monomial becomes a primitive of its own, its
amplitude in the spinor, so any of them can be designated as the perturbation (against two states built apart: 1e-13).
Gaussian states keep closed-form normalisations; Slater states are normalised by quadrature; quantum nuclei refuse them.
Their strengths are inputs: no operator is solved and no nuclear data stands behind a value.

**Nuclear quadrupole** (`quad`, `quad_axis`): `1 + q (3 (n . d)^2 - d^2)`.
* P, T: even under both (the tensor `n n^T - 1/3` is even). Linear in q at first order. Null: q = 0 adds nothing.
* Exact: the first-order terms of three orthogonal axes cancel identically (the second-order remainders scale as q^2
  to 2e-10, c = infinity and 3); one Gaussian (`sigma^2 = 1/4 alpha`) at c = infinity: `N/N0 - 1 = 12 sigma^4 q^2`
  (at c = 3 the review found 13/12 of it), and the density's `<3 z^2 - r^2>` changes by `24 sigma^4 q` at first order
  (axis z; at c = 3 too, to the review's 7e-8).
* Not represented: the coupling of a real quadrupole moment (the deuteron's) to the electric field gradient.

**Spin-dipolar hyperfine** (`dip`, `dip_moment`): `1 + k sum_i sigma_i (3 d_i (m . d) - m_i d^2)`.
* P: even (`sigma` and m axial). T: even (both reverse). Linear in k and m.
* Exact: one Gaussian with spin along m at c = infinity, `N/N0 - 1 = 30 sigma^4 k^2` (4e-15; at c = 3 the review found
  13/12 of it); its angular average vanishes at first order (5e-13); T leaves J0 and reverses j, parity mirrors J0 (to
  rounding).
* Not represented: the `r^(-3)` radial form of the dipolar operator and its response; the vector potential of the
  moment is a separate dial.

**Nonlinear electric response** (`nl2`, `nl3`, with the field E): `1 + nl2 (E . d)^2 + nl3 (E . d)^3` on both centres.
* P, T: even. Quadratic and cubic in E. Null: E = 0 adds nothing.
* Exact: `(E . d)^2` leaves one Gaussian's dipole zero at any strength (parity, 1.5e-16); `(E . d)^3` gives
  `<d> = (3/8) nl3 |E|^2 E / alpha^2` at first order at c = infinity (2e-9; at c = 3 the review found 23/24 of it).

**Magneto-optic** (`mo_spin`, `mo_phase`, with E and b): `1 + mo_spin (E . d)(b . sigma) + i mo_phase (E x b) . d`.
* P: even (E and `E x b` polar, b and sigma axial). T: even (b and sigma reverse; the imaginary term is T-even).
  Bilinear in E and b. Null: E = 0 adds nothing.
* Exact (c = infinity): with the spin along b the first term multiplies the density by `(1 + g |b| E . d)^2` (4e-16);
  with the spin along `n = unit E x b` the second gives `(j/J0 - a) . n = g |E x b| / (1 + g^2 (E x b . d)^2)`
  (5e-15) and changes the density only at second order (7e-12). T and parity with everything on: to rounding.
* b also switches on the magnetic dial (London phases, contraction); these multipliers come on top of it.
* Not represented: any optical response function; the frequency dependence; coefficients are inputs.

### Static electric field E (atomic units, any direction)

    each centre's function times  exp(-e_polar E . (r - X_N) - e_transfer E . (X_N - midpoint))

The first factor polarises a function against the field (the electron has charge -1), the second moves weight to the
nucleus on the side of lower `E . r`; both coefficients are free. A Slater tilted this way must still decay:
`e_polar |E| < 0.9 zeta`, else `TOYLC_EINVAL`.

* P, T: E is polar and T-even; both factors are scalars. Time reversal does nothing to the dial.
* Scaling: linear in E at small field (slope one in the coupling), with the exact exponential at any field.
* Null tests: E = 0 reproduces the field-free state bit for bit. A field normal to the axis of equal centres keeps the
  mirror through the midplane, so that plane stays zero-flux and N_A = N_B; a field along the axis gives
  J0(mirrored r; -E) = J0(r; E); any field gives J0(-r; -E) = J0(r; E) about the midpoint.
* Exact: one Gaussian centre shifts rigidly, dipole `-e_polar E / (2 alpha)` at any c. One 1s Slater with zeta = 1 has
  first-order dipole `-2 e_polar E`, so `e_polar = 9/4` reproduces the 9/2 polarisability of the hydrogen atom (tested:
  slope -4.4999997 against -4.5). **Gaussian pair, field in any direction:** both functions shift by
  `-e_polar E/(2 alpha)` and their weights become `exp(-e_transfer E . (X_N - midpoint))`, so the gate A references
  give the surface (a plane normal to the unchanged axis) and N, M, Q exactly (tested to 3.3e-16 in N).
* Presets: `e-gauss` (tilted pair, E = (0.02, -0.01, 0.03), e_polar 1, e_transfer 0.5), `e-slater` (the same field,
  c = infinity; normalise with `toylc_normalize_numeric`).
* Not represented: the size of the real polarisability (the coefficients are inputs); the field's effect on the small
  component beyond kinetic balance; field ionisation (the dressed state has no tunnelling tail).

### Static magnetic field b (units hbar/(e a0^2), any direction)

    a(r) = b x (r - O) / 2,   each centre's function times the London phase exp(-i a(X_N) . r),
    optional contraction across the field: M += k (1 - bb^T/|b|^2),
    Gaussian: k = sqrt(alpha^2 + dia^2 |b|^2/16) - alpha  (formed without cancellation),  Slater: k = dia |b|^2/(16 zeta^2)

`a` enters `pi` (so the small component and the current) and `b = curl a`; with `a = A/c` this is the field in units
of hbar/(e a0^2).

* P, T: b is axial and T-odd. T: (b, spin) reversed and complex weights conjugated leaves J0 and reverses j (tested to
  2e-16). Parity: J0(-r) = J0(r) about equal centres, whatever b.
* Scaling: J0 has a term linear in b only through the spin in the small component (order c^-2); otherwise b^2.
* Null test: b = 0 (any origin and contraction) reproduces the field-free state bit for bit.
* Exact near the gauge origin: J0, j and their derivatives do not depend on the gauge origin O in exact arithmetic
  (measured to 8e-16 through order 4 at `O = (2.5, -1.7, 0.9)`, and 1e-11 through order 6; N identical for two nearby
  origins). **Distance limit (`MEASURED.txt`, `test/test_toylc_far.c`):** the library port recentres each atom, so the
  toy is only used near the origin. When the gauge origin or the nuclei are far from the origin, differentiating the
  London phases `exp(-i a(X_N) . r)` and cancelling them against `a(r)` in `pi psi_L` loses relative accuracy with the
  derivative order; **accuracy at orders >= 2 is not guaranteed beyond a few tens of bohr from the gauge origin**.
  Measured relative errors `(rel_err(J0), rel_err(j))` against the same state at the origin:
  * `b-gauss` at the origin with `b_origin = (4000, -3000, 2000)` (`|b_origin| = 5385.2` bohr,
    `|N(far)/N(near) - 1| = 0.000e+00`): order 0 `(6.497e-16, 3.854e-13)`, order 1 `(9.280e-14, 1.047e-12)`,
    order 2 `(1.649e-12, 2.610e-10)`, order 3 `(3.205e-10, 4.748e-09)`, order 4 `(1.389e-08, 1.090e-06)`,
    order 5 `(1.534e-06, 1.315e-05)`, order 6 `(3.288e-05, 3.397e-03)`;
  * `b-gauss` translated by `T = (1000, -500, 300)` (`|T| = 1157.6` bohr) with `b_origin = (-3000, 2500, -1700)`
    (`|b_origin| = 4259.1` bohr, `|T - b_origin| = 5385.2` bohr, `|N(far)/N(near) - 1| = 3.397e-14`):
    order 0 `(7.678e-13, 9.707e-11)`, order 1 `(2.376e-12, 7.112e-12)`, order 2 `(1.721e-12, 5.352e-10)`,
    order 3 `(1.034e-09, 6.327e-09)`, order 4 `(9.720e-09, 1.433e-06)`, order 5 `(2.829e-06, 1.377e-05)`,
    order 6 `(3.530e-05, 3.237e-03)`;
  * dyadic `b-axial` (`b_z = 0.125`, `w_re = (1, 0.75)`) at `T = (8192, -4096, 2048)` (`|T| = 9385.1` bohr) with
    `b_origin = (0, 0, 0)` (`|N(far)/N(near) - 1| = 0.000e+00`): order 0 `(3.791e-16, 1.426e-13)`,
    order 1 `(1.175e-13, 2.528e-11)`, order 2 `(8.406e-12, 1.068e-08)`, order 3 `(1.566e-08, 9.877e-07)`,
    order 4 `(1.507e-06, 2.820e-04)`, order 5 `(3.743e-04, 6.428e-02)`, order 6 `(5.175e-02, 1.078e+01)`.
  One Gaussian centre with dia = 1 is the exact ground state of the isotropic oscillator
  `pi^2/2 + (2 alpha)^2 |d|^2/2`, energy `alpha + 2 sqrt(alpha^2 + |b|^2/16)` (H psi = E psi by differences, 7e-10),
  and its current is solenoidal. Axial b (and axial spin) on equal Gaussians: J0 axially symmetric, j azimuthal and
  divergence-free, the gate A plane stays exact and for c = infinity so do N_A, N_B (2e-16). Transverse b with the spin
  along it: the midplane stays zero-flux (N_A = N_B), **yet the current crosses it** (|j_z| = 0.059 on the test pair).
* Presets: `b-gauss` (tilted pair, b = (0.08, -0.05, 0.1), dia 1), `b-axial` (b = 0.1 along the axis).
* **Not represented: current conservation off the axis.** London orbitals are not eigenstates: for a transverse field
  the static current has `div j` of 3.2e-2 of its largest derivative on the test pair, at c = 137 as at c = infinity.
  Balances of j over regions must include the volume integral of div j. Spin Zeeman splitting changes no density here;
  there is no field-dependent orbital relaxation beyond the contraction.

### Rotation of the molecule (`rot`, `rot_origin`)

    a_rot(r) = -rot x (r - rot_origin),   London phase exp(-i a_rot(X_N) . r) on each centre's function

(the Coriolis term of the rotating frame in `pi`; no centrifugal dilation): the magnetic dial's formulas with
`b = -2 rot`, added to it.

* P, T: rot is axial and T-odd. Linear in rot.
* Null: rot = 0 adds nothing.
* Exact: equal to the magnetic dial with `b = -2 rot` and `b_dia = 0` about the same origin, and a field `b = 2 rot`
  with `b_dia = 0` cancels it (Larmor), both bit for bit; one function at c = infinity keeps J0 and gains the
  rotating-frame current `-rot x (r - X) J0` (5e-16). Because it uses the same London phases about `rot_origin`, jet
  accuracy at orders >= 2 is likewise not guaranteed beyond a few tens of bohr from `rot_origin`.
* The dials that read `b` do not read `rot`: with the magneto-optic dials on, `b = -2 rot` switches them on and the
  rotation does not.
* Not represented: the spin-rotation coupling, centrifugal distortion, rotational states.

### Hyperfine vector potential and moving nuclei (`hf_moment`, `v_nuc`, `gaunt`, `breit`, `etf`, `vp_smooth`)

    hyperfine   a = m x d / (2 M_p c^2 s^3)                             m in nuclear magnetons
    Gaunt-like  a = gaunt V / (c^2 s)                                    a nucleus of charge 1 and velocity V
    Breit-like  a = breit (V (1/s + a0^2/s^3) + (V . d) d / s^3) / (2 c^2)
    translation factor   exp(i etf V . (r - midpoint)) on the nucleus' functions
    d = r - X_N,  s = sqrt(d^2 + a0^2),  a0 = vp_smooth > 0

The potentials enter `pi` (the small component, current and kinetic densities) and are of order `c^-2`: they vanish at
c = infinity, and need `a0 > 0`. States with them have no closed-form normalisation (`toylc_normalize_numeric`, graded
toward `a0`). The translation factor is independent of c.

* P: `m` axial, V polar: all three potentials polar. T: m, V reversed. Linear in m and V; V scales as 1/M.
* Null: nuclei at rest without moments add nothing, bit for bit.
* Exact (test/test_dials.c, potentials written apart): `N j - N0 j0 = a |psi_L|^2` and the divergences differ by
  `a . grad |psi_L|^2 + (div a) |psi_L|^2` (6e-14; the hyperfine and Breit potentials are solenoidal, the Gaunt one not);
  the hyperfine density change goes as `c^-4`; a translation factor with one velocity on both nuclei at c = infinity is
  a Galilean boost: J0 unchanged, `j` gains `V J0` (4e-16); everything on together: charge 1 (7e-16), P, T, and
  the designated perturbation against two states (2e-15).
* Not represented: the response of `psi_L` to any of these (only kinetic balance); retardation; the nucleus' spin-orbit
  and magnetic form factor; the electron's anomalous moment (kinetic balance couples the spin with g = 2; only the
  amplitude contact dial uses the measured g_e); a nuclear motion consistent with the density (`v_nuc` moves nothing:
  the state is static). The Gaunt- and Breit-like forms are the low-velocity potentials of a charge, not the
  electron-nucleus interaction operator.

### Periodic drive (a moving deformation)

    X = X_t(r) = F_{n-1}( ... F_0(r) ),    eps(t) = amp cos(omega t + phase),    g = exp(-|Y - c|^2 / w^2)
    shift   F(Y) = Y - eps u g
    strain  F(Y) = Y - eps S (Y - c) g          (S symmetric)
    twist   F(Y) = c + R_u(-eps g) (Y - c)      (volume preserving exactly)
    rotate  F(Y) = c + R_u(-(omega t + phase)) (Y - c)

    J0(r, t) = J0_s(X) det DX
    j  = adj(DX) (j_s(X) - J0_s(X) dX/dt)
    jc = -adj(DX) J0_s(X) dX/dt                  (the convective part: a machinery test only)

`J0_s`, `j_s` are the static state's; `w = HUGE_VAL` makes a mode uniform. Up to `TOYLC_MAX_DRIVE` = 4 modes compose.
`toylc_build` refuses a mode that might not be invertible (sufficient conditions: `|amp| |u| sqrt(2/e) / w < 0.9` for
the shift, `|amp| |S|_F 2 e^(-1/2) < 0.9` for a localised strain, `|amp| |S|_F < 0.9` for a uniform one). Set the time
with `toylc_set_time` (on a copy, to evaluate at several times at once). `toylc_eval` returns, besides J0, j and their
derivatives, `J0t = dJ0/dt`, `gt`, `Ht` (grad and Hessian of J0t), `jc`, `Djc` and the continuity `source`.

**Continuity.** By the Piola identity `div(adj(DX) v(X)) = det DX (div v)(X)`,
`dJ0/dt + div j = det DX (div j_s)(X) = source`, exactly. The source vanishes where the static current is solenoidal
(real weights without a magnetic field across the axis; the axial states), and not for complex weights or a transverse
field (largest `|source|/J0` on the test states 0.26 and 0.057). **Lagrangian structures follow `j/J0`. On a state with
a source, report the source and claim no conservation.**

`jc` alone satisfies `dJ0/dt + div jc = 0` for every state. It is exposed only as a labelled test of the deformation
machinery, not as a current of the model.

**Flow maps.** For the velocity `u = j/J0`, `Y = X_t(r(t))` obeys `dY/dt = j_s(Y)/J0_s(Y)`: the driven flow is the
static velocity field's flow carried by the deformation, for every state. For axial states that static flow is a
rotation about the axis at a rate constant on each circle, so the whole flow map and its Jacobian are closed form
(`toylc_flow_map`, `TOYLC_ENOREF` otherwise); for other states it is an autonomous ODE. As a test of the machinery
only, the velocity `jc/J0 = -DX^-1 dX/dt` has the exact flow `r(t1) = X_t1^-1(X_t0(r0))`
(`toylc_convective_flow_map`).

**Where u = j/J0 is singular.** Only where `J0 = 0`. At finite c, `|j| <= c J0` exactly, so `|u| <= c` wherever
`J0 > 0`; next to a node of `psi_L` it reaches c within about `1/(2 c)` (peak/c = 0.999995 on an antibonding test
state). At c = infinity, `|u|` grows as 1/distance next to a nodal surface when the spin lies in it (the magnetisation
current), and stays bounded when the spin is normal to it. The nodes move with `X_t^-1`.

**Surfaces.** Under a uniform strain along the axis the image of the static zero-flux plane of an axial state is both
zero-flux for `J0(t)` and material (no flux of j across it as it moves). Under a localised shift the image stays
material and stops being zero-flux (`|n . grad J0| / |grad J0|` up to 0.49): Lagrangian and instantaneous surfaces part.

* P, T: parity reverses nuclei, E, drive centres and shifts, and leaves b, spin, rotation axes and S: J0 and J0t even,
  j and jc odd (tested bit for bit). T: `t -> -t` with every phase reversed (a rigid rotation: omega reversed) and the
  static state time reversed leaves J0 and reverses j (2.5e-16).
* Scaling: to first order in the amplitude the density is displaced, `dJ0/d amp = -cos(omega t + phase) div(J0_s xi)`
  with `xi = g u`, `g S (r - c)` or `g u x (r - c)` (tested to 4e-11); `J0t` and `jc` scale with omega (doubling every
  frequency at half the time doubles them and leaves J0, bit for bit).
* Null test: zero amplitude (on shift, strain and twist modes) reproduces the static state bit for bit except
  `pt.source` at order 0 (computed for driven states, `NaN` for static ones; `lapL`, `GL` and `KL` are always `NaN` on
  driven states), with zero time derivatives and jc; with modes at
  frequencies 1, 3, 5 the average over a cycle differs from the static density only at second order in the amplitude
  (the first and third orders average out; ratio test to 2e-6).
* Exact: uniform shifts, strains and rigid rotations give J0, j, jc in closed form (7e-16); the twist keeps
  `det DX = 1`; the integral of J0 is 1 at all times (4.2e-13, the tests' quadrature); a bond point moves with
  `-H^-1 d grad J0/dt` (6e-10).
* Point-nucleus cusps move to `X_t^-1(X_nucleus)`. There the density is the static one times `det DX`, so a cusp is a
  maximum when its isotropic slope outweighs `grad_X |psi_L|^2 + |psi_L|^2 DX^-T grad ln det DX`; the critical-point
  finder applies this (checked against sampled one-sided slopes: a localised strain of 0.10 keeps both maxima, 0.42
  destroys one). The finder's built-in seeds miss a ring point of the strongly strained state; with extra seeds the
  counts satisfy `n - b + r - c = 1`. It claims no completeness.
* Presets: `drive-gauss` (tilted pair with the hyperfine dial, a localised shift along the axis), `drive-axial` (axial
  magnetic field, two localised modes that break the axis).
* **Not represented:** no solution of any time-dependent equation; the drive amplitude is not derived from a field.
  The density is transported as a density, not as a wavefunction: no G, K or Laplacian of `|psi_L|^2` for driven states
  (NaN), and no atomic Lagrangian or energy from them. The deformation moves the density with its cusps, which a real
  drive of the electron does not. No radiation, no energy exchange. A drive cannot itself be the designated
  perturbation of `toylc_build_delta`; with the same drive in both states, any static change can be.

### Quantum nuclei: the internuclear vector distributed

    R = R0 + T xi,  xi standard normal,  T = s_par n n^T + s_perp (1 - n n^T),  n = R0/|R0|,
    s = (4 k mu)^(-1/4)                              (harmonic ground state, mu the reduced mass, k a force constant)
    P(x, R) = G(R) (|psi_L(x; R)|^2 + |psi_S(x; R)|^2) / Z,     x = r - (R_A + R_B)/2

`R0 = X[1] - X[0]` of the preset; `psi(x; R)` is the clamped state with the nuclei at the midpoint -+ R/2
(`toylc_conditional`). G is the distribution of R above; **the nuclei's own distribution is then `G(R) N(R) / Z`**, N the
clamped normalisation. P is a sum of Gaussians times quadratics, so every field below is closed form, with derivatives
to order 6 (`toylc_qfield_build`, `toylc_qfield_eval`). Two frames, stated wherever a number appears:

    electron, nuclear midpoint     y = x_mid = r_e - (R_A + R_B)/2
    about the total centre of mass, with g1 = M_A/(M_A + M_B), g2 = 1 - g1, M = M_A + M_B + 1:
      electron                     y = (M_A + M_B)/M  (x_mid + (g1 - g2) R/2)
      nucleus A                    y = -g2 R - (x_mid + (g1 - g2) R/2)/M
      nucleus B                    y =  g1 R - (x_mid + (g1 - g2) R/2)/M
    Gamma_MC = rho_e + rho_A/M_A + rho_B/M_B        (all about the total centre of mass; Goli and Shahbazian)

The frame about the centre of mass keeps space-fixed axes: with `s_perp > 0` it is not the body frame in which
MULTICOMPONENT_HANDOFF.md defines Gamma_MC. A and B are labels: for H2+ the proton density is `rho_A + rho_B`, and the
distribution of R is not symmetrised under their exchange (Gamma_MC is unaffected).

Masses are in electron masses, independent (`HD+`: `TOYLC_M_PROTON`, `TOYLC_M_DEUTERON`); `HUGE_VAL` is infinitely
heavy (both: `g1 = g2 = 1/2`). `k_perp = HUGE_VAL` keeps the axis fixed: the nuclei then spread across it only by the
electron's recoil. **None of these fields is the selector J0 of a clamped state**; the conditional electron density at
each R is.

* Scaling: the widths go as `(k mu)^(-1/4)`; the midpoint density approaches the clamped J0 as `s^2 ~ M^(-1/2)` (ratio
  between M = 1e8 and 1e12 is 100 to 1.2e-4).
* P, T: every field is even under both. Parity mirrors y, R0 and E; T (spin reversed, weights conjugated) keeps the
  small component's spin term `kappa s . (g_i x g_j)` (tested, both).
* Null test: infinitely heavy nuclei give the clamped J0 in both frames, and Gamma_MC = J0, to third derivatives
  (1.5e-14).
* Exact (tests/test_nuclei.c, against clamped states written apart and integrated over R or over x): the normalisation
  and all four densities to 2e-14; every density integrates to 1 (7e-16), so Gamma_MC to `1 + 1/M_A + 1/M_B`; the
  centre of mass is at the origin, `<y_e> + M_A <y_A> + M_B <y_B> = 0` (6e-14 bohr); for HD+ the density about the
  midpoint is g/u symmetric (2e-16) while about the centre of mass it is shifted; for H2+ the two frames differ by the
  scale `(M_A + M_B)/M` only (4e-16); with the axis fixed the nuclear transverse spread is the recoil,
  `<s_A^2> M^2 = <s_e^2>` with `s_e` the electron's spread about the nuclear **midpoint** (1.5e-11).
* Cost (6 pairs, load average about 19): building 0.15 ms; midpoint density 0.47, 5.2, 61 us at orders 0, 3, 6; Gamma_MC
  1.5, 20, 250 us.
* Gaussian radial functions only (up to 12 primitives); the electric field and hyperfine weights are kept; a magnetic
  field, a drive and Slater functions are refused (`TOYLC_EINVAL`). A nucleus infinitely heavier than the other sits at
  the centre of mass, and two infinitely heavy ones have no width: those nucleus fields are points, refused.
* **Not represented:** no three-body solution; the conditional density is the clamped toy at R, so there is no
  non-adiabatic g/u localisation (HD+ stays symmetric about the midpoint, which the real ion does not); no rotational
  averaging (R is a Gaussian vector about R0, not a distribution on a sphere); no vibrational excitation; no nuclear
  spin; no `dJ0` for these fields; no critical points or basins computed for them. Nucleus densities are narrow
  (width `g s`) and need quadratures fitted to them.

### Normalisation by quadrature

States without a closed form (Slaters with field tilts, smoothing or phases) are normalised with
`toylc_normalize_numeric(state, order, &estimate)`: Gauss-Legendre in prolate spheroidal coordinates about the nuclei,
panels graded toward them, compensated summation, `dN` integrated by itself. The estimate is the difference from the
rule with four points fewer per panel; it is not a bound. Tested against the closed forms (2e-16 to 7e-16 relative) and
against the tests' own quadrature.

## The Gaussian-sum variant

`f(r) = sum_a w_a exp(-alpha_a |r - A_a|^2)` with positive weights: exactly the model class `GModel` of the Lean
certificate statements (positive rational w and alpha, rational centres). A positive density of its own, not `|psi|^2`
of the four-component model; no dial acts on it. Preset `tetra` (every parameter a dyadic rational, so double
arithmetic and the certificate see the same model):

| centre | w | alpha | A |
|---:|---:|---:|---|
| 0 | 1 | 1.25 | (0, 0, 0) |
| 1 | 0.875 | 1.5 | (2.25, 0.125, -0.0625) |
| 2 | 1.125 | 1.375 | (1.0625, 1.9375, 0.1875) |
| 3 | 0.75 | 1.625 | (1.1875, 0.6875, 1.8125) |

**Certificate** (branch `dev-1.8.0-lean`, a0c9318; **not independently reviewed**, no approval recorded):

* `QtaimProofs.Certify.Wide.sound`: soundness of a certificate checked with a wider enclosure of exp (that of
  `Certify.Certificate.check` is crude below exp(-8), and it rejects the small boxes about the first two maxima);
* `Certify.Tetra.eleven_critical_points`, in the default build: eleven distinct, nondegenerate critical points of the
  types below, each within 1e-5 of the listed point in every coordinate; it excludes no others;
* `Certify.Tetra.census_of_tree`: an accepted subdivision tree makes them all the critical points on all of space;
* `Certify.Tetra.census`, that tree's kernel check, in the optional build `lean/optional-tetra/` (outside the default
  build and its check; built and replayed once on 2026-12-05 with the three standard axioms; no annotation, hash or
  approval state).

Gate B needs the positions only to 1e-5, which `eleven_critical_points` gives.

**Critical points found numerically** by the toy (Newton from centroids, a grid and 4000 further quasi-random seeds,
which find nothing new; gradient at each `<= 1.1e-15 f`; the toy itself certifies nothing): 4 maxima, 5 bond points, 2 ring points, no cage,
`n - b + r - c = 1`. No two points of one kind share a value (closest 4.9 %): no symmetry.

| # | type | x | y | z | f |
|---:|---|---:|---:|---:|---:|
| 0 | maximum | 0.003000273853749 | 0.003057846224479 | 0.000648211644959 | 1.001921123175860 |
| 1 | maximum | 2.243744117808705 | 0.128139032355625 | -0.061387893465944 | 0.878664567772087 |
| 2 | maximum | 1.061540964696042 | 1.931744635854697 | 0.188376558683645 | 1.128677580067050 |
| 3 | maximum | 1.185705601305819 | 0.691049133780063 | 1.801637583639336 | 0.755636263537195 |
| 4 | bond 1-0 | 1.183270643732850 | 0.136627367827086 | -0.012097345334534 | 0.341952165909940 |
| 5 | bond 2-0 | 0.546215484019266 | 0.940955340008546 | 0.105615136134901 | 0.428786051638764 |
| 6 | bond 2-1 | 1.650063113318982 | 0.938045663837400 | 0.070557132225765 | 0.372604328124625 |
| 7 | bond 3-0 | 0.722950997994290 | 0.536978394723800 | 0.886043884232559 | 0.300599866065816 |
| 8 | bond 3-2 | 1.122798589970824 | 1.204668841156504 | 1.072191651893472 | 0.391599978803809 |
| 9 | ring (0, 1, 2) | 1.183275145184734 | 0.578729891865481 | 0.059119364037790 | 0.317943921781786 |
| 10 | ring (0, 2, 3) | 0.744267989429522 | 0.602784918297923 | 0.850108574710123 | 0.300478359303103 |

**Where three basins meet:** along the line through ring point 9 (leaving it along (0.038, -0.133, 0.990)). Ascents from
a circle around it in the plane across reach maxima 0, 1 and 2 (253, 300 and 167 of 720). At ring point 10 the two
in-plane eigenvalues differ by a factor 14 and the circle reaches maxima 0 and 3 only; the third basin's sector is too
thin for this sampling, so that line is not shown to be a triple line here.

## Gate A: exact reference values

`ref/toylc_ref_gatea.c` (no code in common with the toy) covers two equal-exponent functions with positive weights:

1. **Gaussians, four-component, any c > sqrt(alpha/2), physical c included.** The interatomic surface of J0 is exactly
   the plane `u = u_s` (u: axial coordinate from the midpoint) with
   `ln(c_A/c_B) + 2 atanh(u/d) - 4 alpha d u = 0`, `d = R/2`: on it `d psi_L/du` vanishes identically, hence
   `grad J0` is tangent to it. The critical points of `psi_L` are exactly those of J0. Basin integrals are error
   functions.
2. **Point-nucleus Slaters, c = infinity.** The surface is exactly the hyperboloid sheet
   `r_A - r_B = ln(c_A/c_B)/zeta` (curved, with cusp maxima); xi integrals elementary, eta integrals by 48-point
   Gauss-Legendre on panels across which the exponent varies by at most 60 (exact to rounding for these entire
   functions), the pair integrands written with positive terms only.

Refused (return -1): Slaters with zeta R > 600, and Gaussians where the slope of the surface equation, times d, is
below 2e-3 at the surface or at a maximum (equal weights: `2 alpha d^2 - 1 < 1e-3`), where double precision does not
give the maxima to about 1e-12. A change whose swept or surface part of N or Q falls below the normal double range
(Gaussians from about `4 alpha d^2 = 1400`, sooner for smaller dials) returns `REFGA_BELOW_RANGE` (-2): the fields are
written, but `shift` and `lin_shift` carry no digits. Tested at the edges against forms written apart: maxima at `2 alpha d^2 - 1 = 2e-3`
against a series (4e-13), Slaters at zeta R = 150, 300, 599 against one-centre values (5e-14), and Gaussian basin
integrals and `u_s` at moderate weights (`wA = 1, wB = 0.8`) up to `4 alpha d^2 = 4e4`, where `exp(4 alpha d^2)` leaves
the double range. **Range limit of `gauss_maximum` (`MEASURED.txt`, `test/test_toylc_far.c`):** `gauss_maximum` in
`ref/toylc_ref_gatea.c` (called by `refga_at`) is documented only for `4 alpha d^2` up to about 700 and moderate weight
ratios (it overflows beyond, because its bisection evaluates `exp(-4 alpha d m)` near `+-d`). As `MEASURED.txt` shows:
at `4 alpha d^2 = 900` (`alpha = 1, d = 15, wA = 1, wB = 0.8`), `refga_at` returns `0`
(`u_s = +3.7273421713436318e-03`, `u_max[0] = -1.5000000000000000e+01`, `u_max[1] = +1.5000000000000000e+01`,
`|u_max[0] + d| + |u_max[1] - d| = 0.000e+00`) while raising floating-point invalid, divide-by-zero and overflow
exceptions (FP exception mask `7`); for extreme weights `wA = 5e-153, wB = 1e153`, `refga_at` returns `status = -1` at
`4 alpha d^2 = 712` (`d = 13.3416640641263342`, `u_s = +0.0000000000000000e+00`,
`measured u_max[0] = +0.0000000000000000e+00`, `exact u_max[0] = +nan`, `|error| = 1.000e+00`, FP exception mask `0`,
returning a wrong maximum) and returns `status = 0` at `4 alpha d^2 = 900` (`d = 15`,
`u_s = -1.1751499962097620e+01`, `measured u_max[0] = -1.5000000000000000e+01`,
`exact u_max[0] = -1.5000000000000000e+01`, `u_max[1] = +1.5000000000000000e+01`,
`|u_max[0] - exact| + |u_max[1] - d| = 0.000e+00`) while raising FP exception mask `7`.

For each: N, M = int J0 u and Q = int J0 s^2 over both basins; their change from eps = 0 formed without cancellation,
split as *fixed region* (integral of dJ0 over the unperturbed basin) plus *swept region*; the first-order split into
fixed region and surface integral `closed_surface int J0 dn dA`; the surface displacement `dn`.

Presets, all alpha or zeta = 1, R = 2, spin and the proton moment on nucleus A along z: `gatea-gauss`,
`gatea-gauss-tilted` (axis (1,2,2)/3, midpoint (0.1, -0.2, 0.3), so nothing is aligned with the coordinates),
`gatea-slater`, all three with equal weights, whose unperturbed surface is the flat midplane (so the first-order
surface term of M vanishes there); and, on the tilted axis with weights 1 and 0.6, `gatea-gauss-offset` (an offset
plane, u = 0.26164) and `gatea-slater-curved` (a curved hyperboloid sheet crossing the axis at u = 0.25541), on
which M tests the surface too.

Values at physical strength (clamped nuclei, preset coordinates; u from the nuclear midpoint; full table:
`toylc_gatea`):

| preset | quantity | change | fixed region | swept region |
|---|---|---:|---:|---:|
| gatea-gauss | N_A | -2.786670146474551e-08 | -2.272502083522972e-08 | -5.141680629515785e-09 |
| gatea-gauss | M_A | +2.380837672961166e-08 | +2.380837666012103e-08 | +6.9490633e-17 |
| gatea-gauss | Q_A | -1.393372170427894e-08 | -1.136281294097903e-08 | -2.570908763299912e-09 |
| gatea-slater | N_A | -2.395582379121998e-08 | -1.242646849508015e-08 | -1.152935529613984e-08 |
| gatea-slater | M_A | +1.703821086769950e-08 | +1.703821057163946e-08 | +2.960600388702991e-16 |
| gatea-slater | Q_A | -5.828806741182652e-08 | -2.139413046417904e-08 | -3.689393694764748e-08 |
| gatea-gauss-offset | N_A | -2.214663944658532e-08 | -1.749757512447921e-08 | -4.649064322106104e-09 |
| gatea-gauss-offset | M_A | +1.904595194412618e-08 | +2.026233771740702e-08 | -1.216385773280836e-09 |
| gatea-gauss-offset | Q_A | -1.107361454648771e-08 | -8.749020494839436e-09 | -2.324594051648274e-09 |
| gatea-slater-curved | N_A | -2.045229749670815e-08 | -1.009432718724333e-08 | -1.035797030946482e-08 |
| gatea-slater-curved | M_A | +1.115791987583093e-08 | +1.621283385774026e-08 | -5.054913981909326e-09 |
| gatea-slater-curved | Q_A | -4.634068637975868e-08 | -1.491643579169848e-08 | -3.142425058806020e-08 |

(The swept part of M for the equal-weight Gaussians cancels in its closed form and carries about 9 digits; 8 are
printed. For the other presets it is full precision, checked in quad arithmetic.)

Atom B: N changes by the opposite of A (closure 2e-23); M_B and Q_B are computed independently of A.
The change divided by the coupling approaches the first-order value linearly:
`d/factor/linear - 1` = 2.70e-08 x factor (flat surfaces), 5.04e-08 (offset plane), 4.36e-08 (curved sheet), for N_A.

## Gate A: the three demonstrations, carried out in the tests

`test/test_gatea.c` runs them with the tests' own quadratures (cylindrical for the planes, prolate spheroidal for the
hyperboloids). This shows that the toy and the reference can carry gate A; **it is not a test of any integrator**.
Relative errors against the exact change of N, M and Q of both atoms:

| demonstration | surface used | flat presets | offset plane | curved sheet |
|---|---|---:|---:|---:|
| (i) difference of two full integrations | the toy's own bond critical point | 6.0e-09 | 1.2e-08 | 6.9e-09 |
| (ii) integral of dJ0 over the unperturbed basin plus surface integral | planes: displacement from the toy's `-d_n dJ0 / H_nn`; hyperboloids: the reference's `dn`, checked against the linearised zero-flux equation with toy derivatives (residual 2.6e-8 flat, 4.2e-8 curved) | 1.7e-08 | 3.7e-09 | 3.6e-08 |
| (iii) coupling times 1 to 1e5, full integrations, all six quantities | toy bond point | 6.0e-09 | 1.2e-08 | 6.9e-09 |
| (iii) largest `abs(slope - 1)` per decade, in units of factor x eps | | 0.30 | 0.37 | 0.41 |

**What an integrator's error estimate must cover in (i).** At physical strength the change is 3e-8 of a population near
0.5. With compensated summation the difference of two integrals still carries a few units in the last place of 0.5:
about 1e-8 of the change. Estimates built from the difference of two quadrature orders can read zero while the error is
at this floor, and the figure itself moves within it with the quadrature's rounding (8.0e-9 with the tests' earlier
node generator).

In (ii) the first-order surface term differs from the exact swept region by the second-order term (up to 3.6e-8
relative at physical strength, on the curved sheet).

## Derivatives in detail

`dev/ANALYTIC_JETS.md` gives every formula with its file and function, the checks, the cost and the rounding loss of
the jets at tight cores.

## Not in this toy

QED and the cavity are a later layer and are not implemented; there is no weak interaction. The Lean certificate of the
Gaussian sum lives on its own branch (see "The Gaussian-sum variant"); the toy does not run or check it.
