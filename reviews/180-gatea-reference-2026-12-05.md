# Independent review: libqtaim 1.8.0 gate A reference (dev/toylc at 03244f9)

**Current verdict: PASS at b30cb62** (re-check of the far-apart fix at the end).

Date: 2026-12-05. Reviewed at commit 03244f9 (branch dev-1.8.0-toy): `dev/toylc/TOY_LC.md`,
`dev/toylc/ref/toylc_ref_gatea.{h,c}`, the gate A presets and the hyperfine contact dial. At the later tip 7d46f1b
`ref/` is unchanged; the static-field dial and the higher jets added since are not covered here.

## Verdict: PASS

(First review, at 03244f9. The re-checks at adc80b4 and b30cb62 are at the end; the last is current.)

The reference is right. On the three gate A presets and nine further cases of its two families, an independent
quad-precision method of mine agrees with the values and changes it returns to double rounding (largest difference
3.5e-15, except 4.5e-14 next to the bifurcation). Every gate A number in TOY_LC.md prints as stated. No finding changes
a gate A number. Findings 1 and 2 bear on what the gate can claim; the rest are edge cases, wording and rules.

## Findings, ranked

| # | severity | finding |
|---|---|---|
| 1 | medium (what the gate tests) | the unperturbed surface is a flat midplane in all three presets, and M never tests the surface |
| 2 | low to medium (misdescribed result) | TOY_LC.md puts demonstration (iii) under "N, M and Q of both atoms"; the test measures N of atom A only |
| 3 | low (wrong value with success) | `refga_at` returns 0 with maxima wrong by up to 20 times when 2 alpha d^2 - 1 <= 1e-11 |
| 4 | low (wrong value with success, overclaim) | "48-point ... exact to rounding": Slater normalisation off by 1.6e-5 at zeta R = 300, status 0 |
| 5 | low (wording) | "Inputs are CODATA 2022 values": the speed of light inside eps is the 2018 value |
| 6 | low (wording) | two statements about the dial lack their conditions |
| 7 | low | the swept part of M at u_s = 0 has 9 good digits; the table prints 16 |
| 8 | low (rule) | the tests' quadrature and the reference share one Gauss-Legendre routine |

Paths below are under `/home/ecbrown/.cache/qtaim-180/review/item1/`.

### 1. What the presets leave untested

All three have alpha = zeta = 1, R = 2, equal weights and eps on nucleus A only.

- Equal weights turn the Slater hyperboloid into a plane. No preset integrates a basin whose unperturbed surface is
  curved; only the perturbed one is, at order eps.
- The first-order surface term of M is identically zero (`build/toylc_gatea` prints `surface -0.000000000000000e+00`),
  and the swept part of M is 6.9e-17 (Gaussians) and 3.0e-16 (Slater), 2.9e-9 and 1.7e-8 of the change. An integrator
  that never moved the surface would pass M at 1e-6. N and Q do test the motion (swept part 18 % to 63 % of the change).
- Demonstration (ii) on the Gaussians takes dn = -d_n dJ0 / H_nn from the full dJ0. By the symmetry of the preset this
  is the exact displacement up to order eps^2, so N and Q come out to 1e-15 and the error of a strictly first-order
  surface term is not seen there (the Slater run shows it: 1.3e-8 to 1.7e-8).

Proposed (the plan's decision): one more preset per family with unequal weights. The reference needs no change: my
curved cases S1 and S2 below agree with it to 2.3e-15, and `refga_normal_shift` on the curved surface to 2e-16.

### 2. Demonstration (iii) measured one quantity

The table in TOY_LC.md is headed "Relative errors against the exact change of N, M and Q of both atoms"; its row (iii)
reads "6.6e-09; slope - 1 = 0.20 factor eps". `test/test_gatea.c` (from line 302) integrates atom A and compares only
N. I ran all six quantities in a copy of the test (`mine/iii/test_iii`): all pass 1e-6, the worst relative error is
8.0e-9 (not 6.6e-9) and slope - 1 reaches 0.31 factor eps (M of A, Slater). Fix the row or make the test measure all six.

### 3. Maxima near the bifurcation

`gauss_maximum` brackets each maximum no closer than 1e-6 d to the surface and bisects a difference with rounding noise
near 1e-16. With t = 2 alpha d^2 - 1, `u_max` comes back with status 0 and a relative error of 3e-5 at t = 1e-8, 4e-4 at
1e-9, 2e-2 at 1e-10, 4.6 times too small at 1e-11 and 20 times too large at 1e-15. The presets have t = 1, and no
surface or basin integral uses `u_max`. Reproduce: `mine/refuse`. Also, by reading only: `surface_change` returns 0
after 100 iterations with no residual test (`surface_of` has one); I did not trigger it.

### 4. The Slater rule at large zeta R

Relative error of the normalisation integral against the closed overlap, status 0 throughout: 3e-14 or better up to
zeta R = 120, 1.6e-11 at 150, 1.6e-8 at 200, 1.6e-5 at 300 (`mine/refuse`, `mine/probe2`). The presets have
zeta R = 2. State a range and refuse outside it, or split the eta interval.

### 5. CODATA

`TOYLC_C_LIGHT` = 137.035999084, the library's `QTAIM_C_AU`, enters eps. That is the CODATA 2018 inverse
fine-structure constant; the 2022 value is 137.035999177 (labelled blocks in the local `dirac/src/gp/codata.F90`:
`cvel2018`, `cvel2022`). The toy's g_e equals that file's `gfac2022`, and its proton mass agrees with the file's 2022
masses to their precision. |eps| changes by 1.4e-9 of itself; no comparison is affected, since toy and reference take
the same eps. Say that c is the library's. I fetched nothing; the deuteron mass and mu_p are unchecked.

### 6. The dial: truthful in substance, two conditions missing

I recomputed |eps| from the Fermi contact operator: 5.406063561243835e-8, equal to `toylc_hf_eps`.

- "eta = 8/3 makes |eps| the hydrogen 1s contact energy" holds for aligned spins (the stretched state, a quarter of the
  contact hyperfine constant) and for infinite nuclear mass (the reduced-mass factor would be -0.16 %). TOY_LC.md omits
  "aligned" (`toylc.h` has it); neither says infinite mass.
- Nothing says that the c = infinity Slater preset still sizes eps with the physical c.

These are stated truthfully: no wave equation is solved; eta is not derived; the shape of a contact response, its part
equal on both nuclei and the dipolar parts are not represented; equal eps on both nuclei changes nothing (the exact
reason: it rescales psi_L). P, T and the scaling follow from eps ~ s.m / (M c^2). The jump of J0 across a point nucleus
(5.6e-6) reproduces, and the exact Dirac density does not share it at leading order (the s1/2, p1/2 cross term
vanishes there because g g' + f f' = 0).

### 7. Swept M

For the equal-weight presets the reference and the table give 6.949063267890575e-17 (Gaussians); quad precision gives
6.9490632615300e-17, 9.2e-10 apart, because m I0 + I1 cancels to u I0 near u = 0. That is 3e-18 of the change of M.

### 8. Shared code

`gauss_legendre` in the reference and `qrule_make` in `test/quad.h` are the same lines. The tests' "own quadratures"
share their nodes with what they are compared with, throughout in the Slater case. My tanh-sinh method agrees, so no
error results.

## Re-derivation

- Gaussians. psi_L = F chi with F = f(u) g(s) real, so |psi_S|^2 = |grad F|^2 / 4c^2 for every spin direction, and with
  kappa = 1/4c^2: N J0 = e^{-2 alpha s^2} [f^2 (1 + 4 kappa alpha^2 s^2) + kappa f'^2], whose derivatives are
  d_u = 2 e^{-2 alpha s^2} f' [f (1 + 4 kappa alpha^2 s^2) + kappa f''] and
  d_s = -4 alpha s e^{-2 alpha s^2} [f^2 (1 - 2 kappa alpha + 4 kappa alpha^2 s^2) + kappa f'^2].
  For c^2 > alpha/2 the brackets are positive: every critical point is on the axis at f' = 0, the plane through the
  middle root is zero-flux, and J0 falls strictly with s on it, so it is exactly the saddle's stable manifold. Below
  that c a ring maximum appears at s^2 = (alpha - 2c^2)/(2 alpha^2), so the condition is needed. 2 alpha d^2 > 1 is
  necessary; unequal weights also need |ln(wA/wB)| < 4 alpha d u* - 2 atanh(u*/d), u* = sqrt(d^2 - 1/(2 alpha)).
- Slaters, c = infinity. On the sheet r_A - r_B = k, grad J0 . (n_A - n_B) = 0, so grad J0 is tangent to it, and there
  J0 ~ e^{-2 zeta r_A} falls away from the axis: the sheet is the saddle's stable manifold. It needs |k| < R.
- The pair integrals, the fixed and swept split, the first-order formulas and dn = h_eta d(eta) check algebraically.
- Refusals: single maximum, 2 alpha d^2 = 1, c <= sqrt(alpha/2), |ln(wA/wB)| beyond the bound (1e-6 either side), a
  perturbed state beyond it, |k| >= R, finite c for Slaters, eps <= -1, weights <= 0, R = 0: all return -1.

## Third method

`mine/third.c`, `mine/compare.c`: `__float128`; the four components from explicit Pauli matrices and complex pairs;
the saddle by bisection; the surface traced from this J0 alone (descent from the saddle), never from a closed form,
with ascents from both sides; tanh-sinh quadrature, cylindrical (Gaussians) or spherical about each nucleus (Slaters);
fixed, swept and total as plain differences of three integrals; first order by central differences. Two quadrature
levels agree to about 1e-22. Nothing of `dev/toylc` is included; only the driver calls the reference.

Largest relative differences from the reference (changes, fixed and swept parts relative to the change):

| case | change, fixed, swept | values | first order and dn |
|---|---:|---:|---:|
| gatea-gauss, gatea-gauss-tilted | 4.9e-16 | 2.6e-16 | 3.2e-16 |
| gatea-slater | 1.3e-15 | 8.5e-16 | 1.0e-15 |
| G1: alpha 0.7, R 2.79 tilted, weights 1 / 0.6, eps -0.02 / 0.013, general spin | 6.0e-16 | 3.6e-16 | 2.4e-16 |
| G2: alpha 2.3, R 1.6, weights 0.5 / 1.7, c = 3 | 3.6e-16 | 3.1e-16 | 7.7e-16 |
| G3: alpha 2, c = 1.0000001 (just above sqrt(alpha/2)) | 3.9e-16 | 3.1e-16 | 4.5e-16 |
| G4: 2 alpha d^2 = 1.02, weights 1 / 1.001 (conditioning of u_s) | 4.1e-14 | 1.4e-15 | 4.5e-14 |
| G5: alpha 1.9, R 3, weights 1 / 0.35, c = infinity, eps near 5e-8 | 1.1e-15 | 2.8e-16 | 3.5e-15 |
| S1: Slater zeta 1.4, R 1.6 tilted, weights 1 / 0.55 (curved) | 2.1e-15 | 7.4e-16 | 1.7e-15 |
| S2: zeta 0.6, R 3.1, weights 0.8 / 1.9, eps 0.05 / -0.03 | 2.3e-15 | 9.6e-16 | 2.2e-15 |
| gatea-gauss and gatea-slater at 1e6 times eps | 1.3e-15 | 8.0e-16 | 9.6e-16 |

Full three dimensions (`mine/lab3d.c`, long double, gatea-gauss-tilted, no symmetry assumed: rays from each nucleus
about the laboratory z axis, basin decided by ascent of ln J0 with bisection): at 64 x 128 directions the changes of N,
M and Q of both atoms are within 2.1e-12 (relative) of my quad values (at 32 x 64 within 5e-8), the normalisation
within 1.9e-15; no unresolved ascent.

The toy the integrator will call, against my density (`mine/toycmp.c`), 4000 points per preset including near the
nuclei and far out: J0, dJ0 (relative to J0 eps) and gradients within 3.5e-14; N0 and dN within 5e-16.

## Reproduced

`git archive 03244f9 dev/toylc include`, gcc 16.2.1, `ctest` 2/2 (83 and 84 checks, 0 failures). Printed as stated:
the table, eps, (i) 8.0e-9, (ii) 1.7e-8, (iii) 6.6e-9 and 0.20 (for N of A), hyperboloid residual 2.6e-8,
2.703e-8 x factor, closure 2e-23, null test 8.5e-16, the c^-2 ratio 3.3e-5, the jump 5.6e-6. Evaluation times are
consistent at a lower load (0.36 to 6.3 us).

## Commands

    cd /home/ecbrown/.cache/qtaim-180/review/item1
    cmake -S src/dev/toylc -B build && cmake --build build -j 2 && ctest --test-dir build
    cd mine
    gcc -O2 -std=gnu17 -fcx-limited-range -I ../src/dev/toylc/ref third.c compare.c \
        ../src/dev/toylc/ref/toylc_ref_gatea.c -o compare -lquadmath -lm
    ./compare                 # list of cases;  ./compare N 20 1  runs case N
    ./refuse ; ./probe2       # findings 3 and 4 (refuse.c, probe2.c: link the reference and -lquadmath -lm)
    gcc -O2 -std=gnu17 -fopenmp -ffp-contract=off lab3d.c -o lab3d -lm && OMP_NUM_THREADS=4 ./lab3d 64 128
    cd iii && ./test_iii      # finding 2

## Not checked

The toy's j, dj, G, K and its critical-point search beyond its own tests; anything after 03244f9 except that `ref/` is
unchanged; the CODATA inputs against NIST itself; clang, Windows, macOS; any integrator (none was run against the
reference).

## Re-check at adc80b4 (dev-1.8.0-toy), 2026-12-05

### Verdict: PASS

Gate A can be judged against this reference. The eight findings above are fixed, the new presets are right, and the
rewritten Slater integrands are correct. One new defect, outside the presets, comes with the fixes.

### The fixes

| finding | state | checked |
|---|---|---|
| 1 presets | `gatea-gauss-offset` (u = 0.26164) and `gatea-slater-curved` (u = 0.25541) added; M's surface term is no longer zero | their table values print as in TOY_LC.md; my method agrees with the reference on both to 1.0e-15 or better |
| 2 (iii) | all six quantities | (i) 6.0e-9 / 1.2e-8 / 6.9e-9, (ii) 1.7e-8 / 3.7e-9 / 3.6e-8, (iii) 6.0e-9 / 1.2e-8 / 6.9e-9 (flat / offset / curved), slope 0.30 / 0.37 / 0.41, residuals 2.6e-8 and 4.2e-8 reproduce |
| 3 maxima | refused next to the merge | refused for 2 alpha d^2 - 1 <= 1e-8 and next to the fold; just inside the threshold the maxima are within 6e-14 |
| 4 large zeta R | panels, positive-term integrands, refusal beyond 600 | the three new forms are identities (checked by hand); normalisation within 1e-14 up to 300 (was 1.6e-5); the cancellation reproduces: panels with the old integrand give Q off by 3.15e-12 at 599, now 1.4e-14 |
| 5, 6 wording | right | |
| 7 swept M | 8 digits printed for the equal-weight Gaussians; full precision elsewhere | confirmed in quad |
| 8 shared nodes | tests use Sturm bisection | rules integrate x^m exactly to 6.7e-16 |

`ctest` 7/7 (`test_gatea` 144 checks, 0 failures). The reference at adc80b4 against my method on all twelve earlier
cases, the two new presets and Slaters at zeta R = 20, 60, 150: at most 3.5e-15 on the families' ordinary cases,
4.1e-14 next to the bifurcation, at most 9.6e-15 at large zeta R (argument rounding in exp). The toy at adc80b4 against
my density on all five gate presets: J0, dJ0 and gradients within 3.8e-14, N0 and dN within 4.1e-16.

`gatea-slater`'s M fixed part now prints ...946 in the 16th digit; quad gives ...9469, so either rounding is within
double precision.

The integrator branch has since moved its pin to adc80b4 (dev-1.8.0-int, cbf450a); line 81 of V180_PLAN.md still says
03244f9.

### New finding (low): valid Gaussians refused at large alpha d^2

The new bracket test in `gauss_maximum` evaluates its function at u = +-d. At u = +d it underflows to zero once
4 alpha d^2 exceeds about 720, so no sign change is seen and `refga_at` returns -1 (`refga_change_of` accepts the same
case). alpha = 1: d = 13.4 accepted, d = 14 refused; 03244f9 accepted these with the right maxima. In 169885 random
cases inside 95 % of the family bounds, 4108 are refused for this reason (`item1b/mine/fr4`, `fr2new`, `fr2old`). The
header's stated refusals do not include them. The presets have 4 alpha d^2 = 4. The signs at +-d are known (negative,
positive); do not evaluate there, or compare logarithms.

Noted, as before: `refga_change_of` refuses a few large changes next to the fold (7 of the 169885, the same at 03244f9)
where the perturbed surface exists: Newton from the linear guess overshoots. Safe, and undocumented.

### Not checked

The static-field, magnetic and drive dials and the higher jets (the jets are the subject of a separate item); the
quadrature normalisation; clang, Windows, macOS.

Paths: `/home/ecbrown/.cache/qtaim-180/review/item1b/` (`src/` is `git archive adc80b4 dev/toylc include`; `mine/`
holds `compare`, `toycmp`, `refuse`, `probe2`, `probe3`, `fr2new`, `fr2old`, `fr4`, `q599old`, `q599new`).

## Re-check at b30cb62 (the refusal of Gaussians far apart)

Read: the change to `gauss_maximum` and its new tests. Verdict: **PASS**.

* The maxima are now bracketed between the surface and a nucleus without evaluating at the nucleus. The refusals found
  at adc80b4 are gone: alpha = 1 with d = 14 and 20 is accepted with maxima at the nuclei; the same random sweep
  (169885 members inside 95 % of the family bounds) gives no refusal with `4 alpha d^2 > 700` (4108 before). The 7
  refusals of `refga_change_of` next to the fold are unchanged.
* The five gate presets over the factors 1 to 1e6: every reference value, the level and the normal shift are bit for bit
  those of adc80b4, and so are the toy's fields on those states (orders 0 to 6 at 40 points). The integrator's pin can
  move to b30cb62 without changing a number.
* Against my quad method at `4 alpha d^2` = 900, 1296 and 5000: absolute values, changes and maxima agree to 1.8e-13 or
  better (that figure is my quadrature at alpha = 50). The swept part, too small for the difference of two quadratures,
  I checked as a plane integral between the two surfaces: 1.2e-15 at 2.9e-200 and 2.5e-286.
* Not documented: from `4 alpha d^2` of about 1400 the swept and surface parts leave the double range and are returned
  as 0 (d = 19 gives a subnormal 1.7e-318) with status 0. Say so in the header.
* At `4 alpha d^2` = 4e4 the midplane density underflows quad precision too; I did not compare there beyond their own
  one-centre test.

Reproducing: `/home/ecbrown/.cache/qtaim-180/review/item8/mine/` (`refdump.c`, `toydump.c`, `farcmp.c`, `farshift.c`,
`far.c`; logs `fr4_new.log`, `far.log`, `farcmp.log`, `farshift.log`) with the earlier `fr2.c` and `fr4.c` of
`item1b/mine`.
