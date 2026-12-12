# Region report of the critical-point search: final review by Codex, 2026-12-11

Reviewer: Codex (gpt-6-astra, effort ultra), run with write access in a scratch copy of the branch merge-item0 (a detached git
worktree at 4d849a8; removed afterward), on the code that the Wolfram AI had passed at its third round
(`reviews/111-regions-wolfram-ai-2026-12-11.md`). It built the tree, ran the seven region tests (all passed), took the
guards of `qtaim_cps.c` back one at a time and ran the tests, ran Codex's own probes (the quartic of the earlier review, a
capture ball at scales to 1e-300, a contraction test at 1e-290, a scratch whose byte size wraps), injected an error at each of
167 evaluation sites, compared a serial and an OpenMP build bit for bit at four scales, ran the sanitizers on the memory paths,
and compiled the files with the macros that windows.h defines. The prompt gave the three blocking items of the earlier review,
the Wolfram AI records, the rules of AGENTS.md for the C library and the output form.

Verdict: CHANGES REQUIRED. The three blocking items of the earlier review stand repaired in the sense that the original failures
are gone (R1-1 and R1-7 closed; for R1-3 the product of two gradients is repaired, and the probe of the first review gave flags 12
at 1e-159), and the guards and the C++17 gate are meaningful (each mutation of a guard fails a test). But the review gave six
findings that no earlier reviewer had, all with inputs that reproduce them: one HIGH, four MEDIUM and one LOW.

| Finding | Where | Disposition |
|---|---|---|
| 1 HIGH, the byte size of the scratch of a density source wraps | `qtaim_cps_scratch` (older than the regions) | repaired: a count whose size wraps is refused (`QTAIM_ERR_NOMEM`, before the source is called) |
| 2 MEDIUM, `near` and `far` are macros in windows.h | `qtaim_cps_ascend`, `tests/test_cps_guards.c` | repaired: `d_near`, `distant` |
| 3 MEDIUM, the displacement of an ascent step is `l * g / gn` | `qtaim_cps_ascend` | repaired: `l * (g / gn)` |
| 4 MEDIUM, the capture ball tests the inward direction with a raw dot product | `qtaim_cps_fit_ball` | repaired: the sign of the cosine |
| 5 MEDIUM, the sampled contraction test inverts an unscaled Hessian; `fmax` discards NaNs | `qtaim_cps_describe` | repaired: divided by the largest eigenvalue, non-finite bounds fail |
| 6 LOW, the cap of eight saddle escapes is undocumented | header, manual | repaired: stated in both |

All six were accepted and repaired in commit 69171c4 (src/qtaim_cps.c, tests/test_cps_guards.c, tests/test_cps_regions_scale.c,
include/QTAIM.h, manual/index.adoc). Each of the four code repairs has a case that fails with the repair taken back, run for
this record: scratch wrap, "status 0, 23575 calls of the source"; displacement, flags 332 at C = 1e-300 and k = 1e-6 where
C = 1 gives 76; ball, radius 0 at C = 1e-300; contraction test, "passed" at C = 1e-290 for a Hessian that varies by a factor 12
over the box. The renames (finding 2) are not tested: a test would need windows.h or a compile with `-Dnear= -Dfar=`; the
identifiers `near` and `far` otherwise occur only in tests that do not include the internal header (`tests/test_cps.c`,
`tests/test_ao_jets.c`, `tests/test_angular_bounds.c`), where windows.h is not included.

Two things the review shows about the Wolfram AI reviews of the same code. They read the files and the logs and passed it at
round 3; Codex ran it and found six defects, which is the difference between a reading and a run. And the finding on which the
Wolfram AI held back for two rounds, the raw product in the eigenvector step, was no defect, as the author held; Codex confirms
that putting the cosine there or the raw product back changes no test result.

A second Codex round on the repairs could not be run: the quota of Codex ended on 2026-12-11 (runs exit with "try again at
Dec 18th, 2026 10:23 PM"; the run was started and stopped at once). The repairs were instead reviewed by the Wolfram AI (Round 4
in `reviews/111-regions-wolfram-ai-2026-12-11.md`), which cannot run code; a second Codex round after 2026-12-18 is open.

What Codex could not check: MSVC, Intel, Apple, BSD or Windows execution (it compiled with MinGW headers only); exhaustive
inputs and error paths; a nine-saddle numerical model; LeakSanitizer was unavailable under the sandbox's process-trace
restriction (allocation accounting verified the exercised cleanup paths); the unnamed slow tests were not run.

## Codex's report, as received

```
Reviewed commit 4d849a8. The requested build succeeded; the requested CTest selection reported “100% tests passed out of 7”. Tracked files remain unchanged. No review processes remain running.

Review 1 — R1-1 CLOSED; R1-3 DEFECT for remaining subnormal cases; R1-7 CLOSED.
The original gradient-product failure is repaired. Guard-removal tests and the C++17 gate are meaningful.
  Midpoint mutation: “FAIL: the step ends on the near side of the zero at 0.001 (zero at 0.0005)”
  Capture-floor mutation: “FAIL: the ball stops short of the zero at 0.005: radius 0.01”
  Original probe: “C=1e-159   rc=  0 flags= 12”; both C++17 header tests passed.
Replacing the cosine helper with a raw product also failed its test. Restoring the raw ascent product failed the scale regression. Individual overlapping floor checks can survive mutation; that does not make the behavioral tests vacuous.

Review 2 — DEFECT.
Additional analytic models expose subnormal step loss, capture-ball sign loss, and inverse-Hessian overflow.
  Public quartic probe: “C=1e-300   rc=  0 flags=332”
  Capture-ball probe: “radius=0 … raw_dot=0 cosine=-0.35355339059327379”
  Contraction probe: “local_pass=1 … normalized_H_variation=12.00000000000005 invalid=1 overflow=1”

Review 3 — DEFECT in allocation sizing and Windows portability; tested determinism and ordinary error paths CORRECT.
  Scratch-size probe: “n_scratch=2305843009213693953 first_malloc=8 callback_calls=23575 rc=0 found=1”
  Error injection: “all 167 evaluation sites return ERR_RANGE, preserve outputs, free allocations”
  Serial/OpenMP comparison: “cmp” exited 0; complete reports and CP arrays were byte-identical.
All seven combinations of the three region-allocation failures preserved outputs and freed successful allocations. Separate serial and 32-thread OpenMP builds agreed at scales 1, 1e-150, 1e-300, and 1e200.

Review 4 — DEFECT in the sampled-contraction result; no wholly vacuous test identified.
  Public search at C=1: “flags=72 found=1 local_failed=1 first_local_pass=0”
  Same model at C=1e-290: “flags=64 found=1 local_failed=0 first_local_pass=1”
The eigen-step rounding fixture survives restoration of its raw dot product and forcing its direction predicate true. It tests successful rounding-level acceptance, not every possible direction failure.

Review 5 — The three named documented limits are CORRECT; an additional undocumented limit is a LOW DEFECT.
  include/QTAIM.h:979: “ascent for at most 4000 steps of at most 0.3 bohr”
  src/qtaim_cps.c:37: “#define QTAIM_CPS_ASCENT_KICKS  8”
The sampled floor and contraction qualifications are appropriate. The eight-escape limit is absent from the public region documentation.

Findings:

1. HIGH — Scratch allocation size can wrap.
File: src/qtaim_cps.c:127.
  “return (double *)malloc((size_t)(src->n_scratch > 0 ? src->n_scratch : 1) * sizeof(double));”
A positive accepted scratch count can overflow the byte-size calculation. The callback then receives substantially less storage than its declared scratch requirement, permitting an out-of-bounds write.
Reproduce: codex-probes/root/probe_scratch_size
Result: requesting 2305843009213693953 doubles allocated eight bytes; the public search returned success. The probe deliberately accessed only scratch[0].
Repair: reject counts exceeding SIZE_MAX / sizeof(double) before conversion/multiplication; apply checked allocation arithmetic consistently.

2. MEDIUM — Windows macro collisions prevent compilation.
Files: src/qtaim_cps.c:699; tests/test_cps_guards.c:105.
  “double near = 1e300;”
  “ridge far = {1.0, 4e4, 0.5, 2e-5};”
Windows headers included through qtaim_internal.h define near and far as empty macros. MinGW compilation fails for both the implementation and guard test.
Reproduce: python3 codex-probes/guard-mutations/check_portability.py
Additional test reproduction: python3 codex-probes/guard-mutations/confirm_windows_far.py
Result: “error: expected identifier or ‘(’ before ‘=’ token”.
Repair: rename these locals. Renaming alone made strict MinGW compilation pass, including the implementation’s OpenMP configuration.

3. MEDIUM — Ascent multiplies subnormal gradients before normalizing.
File: src/qtaim_cps.c:749, :768.
  “m[i] = x[i] + 0.5 * l * g[i] / gn;”
  “y[i] = x[i] + l * gm[i] / gmn;”
The products can round to zero while the normalized displacement remains representable. Paths stall and a connected region receives the separation flag.
Reproduce: codex-probes/root/probe_flat_quartic 1e-300 1e-6
This uses the supplied quartic model with rho=C exp(-k F), C=1e-300, k=1e-6. It finds the same nine points but reports flags 332; at C=1 it reports 76.
Repair: normalize first: 0.5*l*(g[i]/gn) and l*(gm[i]/gmn). Changing only these expressions in a scratch copy restored flags 76. Add this subnormal-gradient regression.

4. MEDIUM — Capture-ball direction testing still loses a sign.
File: src/qtaim_cps.c:627.
  “!(g[0] * u[0] + g[1] * u[1] + g[2] * u[2] < 0.0)”
For subnormal components, rounded products can cancel to zero even when the represented gradient points inward. A valid maximum consequently loses its capture ball.
Reproduce: codex-probes/numeric-agent/probe_ball
Input: rho=C exp(-k x^T A x/2), k=7e-22, A={{2,-3,0},{-3,5,0},{0,0,1}}, floor=C/2.
At C=1 the radius is .01; at C=1e-300 it becomes zero. One sampled gradient is (DBL_TRUE_MIN,-2*DBL_TRUE_MIN,0), whose raw dot is zero but normalized cosine is negative.
Repair: use the normalized direction predicate here too. That single scratch-copy change restored radius .01. This reproduction establishes the helper failure, not an independently demonstrated public connectivity error.

5. MEDIUM — Inverse overflow falsely passes the sampled contraction test.
File: src/qtaim_cps.c:226–229, :243.
  “inv[3 * i + j] = V[3 * i] * V[3 * j] / e[0] +”
  “max_norm = fmax(max_norm, rsum);”
Tiny finite eigenvalues produce infinite inverse entries and subsequent NaNs. The fmax operations discard NaNs, retaining zero bounds and reporting local_test_passed=1.
Reproduce: codex-probes/numeric-agent/probe_describe
Input: rho=C exp[-1e-20 sum_i(0.5*x_i^2+1e8*x_i^4)]. At C=1e-290 the public search falsely passes its unique maximum despite normalized Hessian variation approximately 12 at an actual sample.
Repair: scale the Hessian, gradient, and residual calculation consistently before inversion; explicitly reject nonfinite intermediates. Add a scale-invariance regression. This is a failure of the sampled calculation itself, not its documented lack of an interval proof.

6. LOW — The saddle-escape budget is undocumented.
File: src/qtaim_cps.c:730; public description: include/QTAIM.h:979–985 and manual/index.adoc:104.
  “kicks < QTAIM_CPS_ASCENT_KICKS”
The implementation permits only eight successful saddle escapes, independently of the 4000-iteration budget. The public description discusses continuing from saddles without stating this additional cap.
Reproduce: rg -n 'ASCENT_KICKS|kicks <' src/qtaim_cps.c
Repair: document the eight-escape cap and its unresolved-path outcome.

VERDICT: CHANGES REQUIRED
NOT CHECKED: Native MSVC, Intel, Apple, BSD, or Windows runtime execution; exhaustive inputs/error paths; a nine-saddle numerical model. Sanitizers covered the instrumented CP implementation, not every dependency. LeakSanitizer was unavailable under ptrace; allocation accounting verified the exercised cleanup paths. No unnamed slow tests were run.
```
