# Independent review: toy jets to sixth order (31645a0) and dev/ANALYTIC_JETS.md with dev/jets (879f20f)

**Current state: the corrected flag bound (1f54a0e) passes; findings 1 and 3 below are still open. See the re-check at the end.**

Date: 2026-12-05. Reviewed: branch dev-1.8.0-toy at 31645a0 and 879f20f, exported with `git archive 879f20f` (the toy
sources there are those of 31645a0). The branch
has since moved (tip b30cb62); 1f54a0e rewrites the flag bound of section 11. That correction and the later dials are
queued and are not judged here; where I looked at the tip, it is only to say whether a finding is still open.

## Verdicts

* **Toy derivatives of orders 4 to 6 (31645a0): PASS.**
* **ANALYTIC_JETS.md sections 1 to 10 (879f20f): the derivations I re-derived and the numbers I reran hold**, apart
  from finding 6.
* **Section 11 and the flag of dev/jets (879f20f): CHANGES REQUIRED.**

## Findings, ranked

| # | severity | finding | at tip b30cb62 |
|---|---|---|---|
| 1 | high | the planned flag cannot see cancellation outside one basis function's own term list: for `.wfn`/`.wfx` input the density can lose every digit with no flag | unchanged |
| 2 | high (claim) | the "first-order bound" that was to set the flag is not a bound | rewritten at 1f54a0e; re-check queued |
| 3 | medium | functions that vanish by symmetry are flagged, so `deriv_order >= 3` would return an error status at ordinary symmetric points | unchanged |
| 4 | medium (claim) | the sharper estimate is called "still conservative"; it is exceeded routinely | text now says "not a bound" |
| 5 | low | the flag does not see precision lost to a subnormal exponential | floor added at 1f54a0e; re-check queued |
| 6 | low | two statements in the document do not match the code or itself at 879f20f; the API has no output for the estimate | first two fixed; third open |

### 1. What the flag can see

The bound runs over the term list of one basis function. Section 2.1 of the same document says that raw primitives and
loaded files give one term per function, "the contraction then sitting in the orbital coefficients". The plan asks to
"flag points that lose more than half their digits".

Reproducer (`flag_probe.c`, part 2; their `ao_d`, their flag test): `exp(-50 r^2) - exp(-50 (1 + delta) r^2)` written
as two one-term functions with orbital coefficients of opposite sign, 400 points.

| delta | AO flags raised | points whose density tensor of order 0 ... 6 lost half its digits | worst error, order 0 / 4 |
|---|---:|---|---|
| 1e-8 | 0 | 227, 263, 277, 302, 307, 292, 301 | 2.8e-4 / 2.4e-7 |
| 1e-10 | 0 | 399, then 400 at every order | 4.3e-2 / 3.3e-5 |
| 1e-12 | 0 | 400 at every order | 19 / 2.3e-3 |

Section E of `rounding_loss.c` measures the same contraction inside one function, where the flag does work. "No success
status hides it" is true of the basis function values only. Required: either say in the document and the header that
the flag covers basis function values and not orbital or density sums, or carry the running bound through the orbital
contraction and the product rule. Which of the two is a question for the maintainer.

### 2. The bound is not a bound

`kap = 2 alpha r^2 + 3n + 2l + 40` (879f20f, `dev/jets/rounding_loss.c`, `ao_d`). `d = r - centre` rounds once and
enters `exp(-a d d)` twice, followed by two rounded products, so the argument carries relative error 4u and the term
needs `4 alpha r^2`.

Measured with their own `ao_d` against their own `ao_q`:

* one s primitive, centre off the origin, 365824 random points: 5 above the bound, factor 1.03 (`bound_probe.c`);
* random shells s to g, 8.0e6 component values: 4620 above, up to 1.43; shells h and i, 3.1e6 values: 1321 above, up
  to 1.14 (`bound_fix2.c`, `bound_fix3.c`);
* points chosen where the three exponentials round worst: up to 1.58, a value error of 1308 u against 827 u charged
  (`bound_worst2.c`). The analytic worst case is about 2; I did not reach it.

Practical size: the flag threshold is wrong by at most about a factor 2 (0.3 digit). Section E could not show it,
because its centre is the origin, where `r - centre` is exact.

What I checked as a repair (not a proposed rule): `4 alpha r^2 + 4n + 3l + 20`. Counting, first order in u: argument
`4u a d^2` and `exp` within 1 ulp per axis; the recursion adds at most `(4m - 1)u` to `g_m`; a Leibniz term adds at most
`4 a_i + 2 k_i + min(a_i, k_i)` per axis; the product 3u; in all at most `4 a r^2 + 4n + 3l + 9`, and the rest of the
constant is left for the weights. Assumptions: IEEE double, no fused operations, `exp` and `pow` within 1 ulp (glibc
here), no underflow. No exceedance in the runs above (largest 0.82), today's orders 0 to 2 included.

The maintainer's choice was stated as "the guaranteed first-order bound sets the library flag". The expression then on
the table was not guaranteed. He should be told, and shown the corrected statement with its assumptions after it has
been re-checked.

### 3. Exact zeros are flagged

`flag_probe.c`, part 1, one spherical d shell: at (0.7, 0.7, 0.7) and (-0.4, 0.4, -0.4) two of the five functions are
flagged at order 0, at (0.9, 0.9, 0.31) one. The flagged values are zero by symmetry (computed 0 or 1.4e-17). Section 11
returns `QTAIM_ERR_PRECISION` for `deriv_order >= 3` "when anything is imprecise", so every point on such a plane or cube
diagonal through an atom with d or higher spherical functions (the C-H bond paths of a tetrahedral molecule in standard
orientation) would end in an error status although all values are good. Options: judge a function against the magnitude
of its shell or of the point, or return the mask with a success status and let the caller decide. At least say it.

### 4. The sharper estimate

`alpha r^2 + 2` per term: exceeded at 305747 of 8.0e6 component values on random shells, up to 2.97, and up to 3.30
at chosen points. The tip now says it is not a bound and quotes "up to 3.1 times"; that is the largest in that sample,
not a ceiling. The tip also says "the reviewer found up to about 2" of the first proposal: I measured 1.58; about 2 is
the analytic worst case.

### 5. Underflow

One s primitive, alpha = 1e8, `alpha x^2` from 732 to 738: order 4 and 6 values (3e-284 down to 3e-298) carry relative errors
1.1e-6 to 7.2e-4, no flag (`flag_probe.c`, part 3). Physically negligible; a "guaranteed" statement needs an underflow
clause. The tip adds one (floor 1e-250).

### 6. Document

* 6.4 says `S_P` contains "the perturbation's own vector potential acting on psi_B". At 879f20f `toylc_state` has one
  vector potential and `eval_static` has no such term. It arrives later (`vpd`).
* Section 5 refers to "section 7.7", which does not exist.
* Section 11 (tip too): the maintainer wants the estimate "reported beside" the bound, but the described API returns only
  `imprecise_out`.

## What holds

* **Toy jets, my own check** (`jetcheck2.c`): random states filled straight into the public struct (anisotropic
  Gaussians, complex linear exponents, cubic prefactors, spinors, a vector potential, smoothed and point-nucleus
  Slaters, perturbation primitives, supplied norm), against my `__float128` evaluation with explicit Pauli matrices,
  differenced on a 13-point tensor stencil. All components of J0, dJ0, j, dj. Largest tensor error over orders 0 to 6:
  5.1e-15 (Gaussian states), 1.6e-14 (mixed), 1.3e-13 (smoothed Slaters), 1.0e-12 (point-nucleus Slaters, points at
  least 0.3 from the centres, order 6). Orders agree bit for bit with each other and with `toylc_eval`: 0 disagreements.
* ctest 4/4; test_jets 51 checks and test_core 120, no failure; clang memory sanitizer and address plus
  undefined-behaviour sanitizers on the core, gate A, electric field and jet tests: no report.
* Re-derived: the 1D factors (2.2), the product-rule density formulas with G, K and the laplacian (3), the log density
  (4), the jet product, composition and exp-of-quadratic recurrences and the multiplication counts (6.2), the primitive
  jets (6.3), S, J0, j, the perturbation split, K - G = -lap rho_L / 4 and the Gordon form (6.4), the moment recursion
  (6.5), the gauge shift (6.6), the continuity source of the planned drive (6.7).
* Section 9: `check_library_jets` reproduces the table of 9.1; the numbers of 9.2 match my logs. In `tests/` there is
  indeed no finite-difference test of the Hessian, G or K.
* Section 10: `rounding_loss` reproduces A to E. The node and tight-core statements follow from those runs.
* `-9` is unused in `include/QTAIM.h` and `src/` (879f20f, tip, dev-1.8.0-int). The CONVENTIONS section 3 units remark is
  right: B in hbar/(|e| a0^2) goes with `pi = -i grad + A`, and the code has `B^2 <r_perp^2>/8`.
* Section 8: the library table reproduced roughly; toy timings agree except Gaussian order 4 (11 us against 7.2, one run
  at load 12, not a finding).

## Not checked

`exp` and `pow` accuracy off glibc (MSVC, macOS, BSD); rounding in the stored weights and contraction normalisation (the
quad reference uses the same double weights); the spherical harmonic coefficient tables beyond the existing tests; the
crystal evaluator beyond its thresholds; the refusal of four-component files; timings on a quiet machine; anything after
879f20f (queued).

## Reproducing

Everything is under `/home/ecbrown/.cache/qtaim-180/review/item4/` (`src/` export, `build/`, `mine/`, `*.log`). The probes
include their `dev/jets/rounding_loss.c` and are built like it, for example

    cc -std=gnu17 -O2 -ffp-contract=off -DQTAIM_FORCE_INTERNAL_MATHLIB=1 -Ibuild/lib/amalgamation -Isrc/dev/toylc \
       mine/flag_probe.c build/toylc/libtoylc.a -lquadmath -lm -lpthread -ldl -o mine/flag_probe
    gcc -O2 -std=gnu17 -fcx-limited-range -I src/dev/toylc mine/jetcheck2.c build/toylc/libtoylc.a -o mine/jetcheck2 \
       -lquadmath -lm

Outputs: `mine/jetcheck2.log`, `flag_probe.log`, `bound_probe.log`, `bound_worst.log`, `bound_worst2.log`,
`bound_fix2.log`, `bound_fix3.log`.

## Re-check of the flag bound, 1f54a0e (read at b30cb62)

The library sources are unchanged from 879f20f. Measurements are on glibc only.

### Verdict: PASS for the bound and its derivation

* **Derivation (section 11, steps 1 to 7)** recounted term by term: steps 1 to 6 hold. Their `5n + 2l` and my
  `4n + 3l` differ only in how the `min(n, k)` Leibniz additions are charged (to the derivative order, or to the power);
  both are valid. Today's orders 0 to 2: `+ k + 5, + k + 9, + k + 14` are right (the last has one unit to spare).
* **Their section F** reproduces: no exceedance in 31 million componentwise errors, largest 0.715; the first proposal
  exceeded up to 1.39; the estimate up to 3.06. Section E reproduces (bound flags 111 to 333 of 400 at 1e-6).
* **My attacks** (`item8/mine/bound_tip.c`, their `ao_d` against their `ao_q`): 3.6e6 errors on random shells s to i,
  exponents 0.3 to 1e6: none above `u B`, largest 0.68. Points chosen where the three exponentials round worst, shells
  s, d, g, h, i: none above, largest 0.81 (the first proposal 1.58, the estimate 3.29).
* **Underflow, step 7:** with normalised shells up to alpha = 1e10 and l = 6, weights to 2.8e38, one exponential
  subnormal or only the product of three: `|error| <= u B + 1e-250` in every case (largest excess 4e-257).

### Small points

1. Step 7 claims the floor for `|w| <= 1e10`. Normalised shells pass that early (a d shell at alpha = 1e6 has weight
   5e10), and section F stops at alpha = 1e7 for s and l = 4. In my runs the floor held far outside the range; state the
   condition on what is tested, or on `|w|` times the polynomial growth.
2. "The reviewer found up to about 2": I measured 1.58; about 2 is the analytic worst case. "Exceeded by up to 3.1
   times" is the largest in their sample; I found 3.29.
3. The 1 ulp assumption on `exp` and `pow` is stated; nothing here tests it off glibc.

### Findings 1 to 6 above at b30cb62

| finding | state |
|---|---|
| 1 flag cannot see cancellation outside a function's term list | **open** (`flag_probe` part 2 repeated: 0 flags, density lost) |
| 2 first bound not a bound | closed |
| 3 exact zeros flagged, status error at order 3 and above | **open** (part 1 repeated: same flags) |
| 4 "still conservative" | closed (see small point 2) |
| 5 underflow | closed by the floor (small point 1) |
| 6 document statements; no output for the estimate | statements fixed; the described API still returns only `imprecise_out` |

Later (2026-12-05): findings 1 and 3 closed by the jets library review (reviews/180-library-jets-2026-12-05.md).
