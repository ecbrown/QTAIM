# Region report of the critical-point search, with the repairs of its three blocking items: review by the Wolfram AI, 2026-12-11

Reviewer: the Wolfram AI (LLMSynthesize through Wolfram AI Access, on the review server of the repository, Wolfram Language
15.0.1 for Linux x86; model gpt-5-mini for rounds 1 to 3 and gpt-5.4 for the two rounds on the repairs of the findings of Codex). It reads the text files of a package and runs nothing: it cannot
compile, run a test or open a link, and it says where a check needed one. The package held the diffs, the changed files in
full, the build and test logs, the earlier findings and a prompt that asked for a review against the rules of AGENTS.md
for code of the C library, with a verdict PASS or CHANGES REQUIRED and numbered findings that quote the code. The
maintainer chose this check for item 0 on 2026-12-11, in place of a second Gemini review. The first submission of round 3
ended in an error of the review service (500) and was repeated unchanged.

Code under review: `qtaim_cp_regions` and the flag `QTAIM_CPS_SEPARATE_REGIONS` (`src/qtaim_cps.c`), merged from the branch
dev-1.8.0-regions (ad0af81), and the repairs of the three blocking items of the Codex review of 2026-12-11: a regression
test of the guards that keep a rising path and a capture ball from crossing a zero of the density (R1-1), the product of two
gradients that underflows at density scales of 1e-150 and below (R1-3), and a C++17 gate on the public header with a
test of the ascent steps (R1-7). The repairs are 460108f and c07005f; the answers to the review are 4e4ff8e, ab8fe4c and
9e29c49.

Verdict: PASS at round 3 of the review of the three repairs, and PASS again at round 2 of the review of the repairs of the six
findings that Codex made afterward (below). Rounds 1 and 2 gave R1-1 CLOSED, R1-3 PARTLY, R1-7 CLOSED and CHANGES REQUIRED on one MEDIUM
finding: the direction test of `qtaim_cps_eig_step` formed the raw product of the gradient and the unit eigenvector. The
author held that the line was no defect (the eigenvector is a unit vector, so the sign of the product is not lost before
the gradient itself is subnormal) and the reviewer named no input at which it is wrong. Commit 9e29c49 nevertheless takes
the cosine there too, so that no raw product of a gradient and another vector is formed in the file; round 3 gave all three
items CLOSED and two LOW observations, which need no change. The test of the direction test, which round 1 asked for, was
added in ab8fe4c (a step at a rounding-level rise, at density scales 1 and 1e-300).

One entry of the mutation log in the package of round 3 (M9: the direction test replaced by 0) had been written before the
mutation was run. It was run afterward, with a second mutation: M9 fails the test with "a step with a rounding-level rise
and a confirmed direction is accepted" (exit 1); M10, the raw product put back, passes (exit 0), which agrees with the
author's argument that the raw product was safe and the change to the cosine is hardening. Both outputs are in the log of
the package (`results-mutation-checks.txt`).

What the reviewer could not check: it ran no build, test or probe, and it saw no other compiler or platform. It names
`probe_regions_underflow.c` at a scale of 1e-159 as the program that would show a loss of sign. That program gave flags 12,
one connected region, at every scale from 1 to 1e-305 on the code with the raw product in the eigenvector step (c07005f)
and on the code with the cosine (9e29c49); it gave flags 268, separate regions, at 1e-150 and below only before the repair
(ad0af81). The mutation checks and the probe are the author's. Codex, which can run them, reviewed the same code afterward (`reviews/111-regions-codex-2026-12-11.md`).

## Round 1 (package at 460108f, c07005f and the first answers)

### Report as received

Run 2026-12-11T21:51:16 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 60 s.

```
R1-1: CLOSED
- Evidence (tests exercising the guards): "/* test_cps_guards.c -- the steps of the region report that keep a rising path and a capture ball on the right side of a zero of the density (src/qtaim_cps.c). */" (tests/test_cps_guards.c, top comment)
- Evidence (the functions the tests call are exported for testing): "QTAIM_INTERNAL int32_t qtaim_cps_eig_step(...)" (src/qtaim_internal.h)
- Evidence (mutation checks show the tests fail when a needed guard is removed): "=== mutation M2_eig_step_midpoint_tests: eig_step: no test at the midpoint at all ... test_cps_guards_c exit: 1     FAIL: the step ends on the near side of the zero at 0.001 (zero at 0.0005)" (results-mutation-checks.txt)

R1-3: PARTLY
- Evidence that the intended fix is present: "/* Cosine ... Each vector is divided by its length before the products are formed: ... */ QTAIM_INTERNAL double qtaim_cps_cosine(const double a[3], const double b[3]) { ... }" (src/qtaim_cps.c)
- Evidence that ascend uses the new cosine helper: "int up = qtaim_cps_cosine(gy, gm) > 0.0;" (src/qtaim_cps.c)
- Evidence that a raw (unnormalized) product still exists in the eigenvector step: "int up = gy[0] * v[0] + gy[1] * v[1] + gy[2] * v[2] > 0.0;" (src/qtaim_cps.c)
  - This leaves the original underflow hazard that motivated the fix partly open: the cosine helper protects the gm·gy test in qtaim_cps_ascend, but qtaim_cps_eig_step still uses an unnormalized dot product (gy·v).

R1-7: CLOSED
- Evidence (C++17 header gate added to CMake): "add_test(NAME stack1_header_cxx17 COMMAND ${QTAIM_HEADER_CXX_CMD} \"${CMAKE_CURRENT_SOURCE_DIR}/include/QTAIM.h\")" (diff-blocker-fixes-460108f-c07005f.diff / CMakeLists-excerpt-region-tests.txt)
- Evidence (header C++17 tests passed in CI): "Test #88: stack1_header_cxx17 ....................   Passed" (results-region-tests-final-tip.txt)
- Evidence (the tests exercise the new internal helpers from C): "add_executable(test_cps_guards_c tests/test_cps_guards.c) ... target_include_directories(test_cps_guards_c PRIVATE src)" (diff-blocker-fixes-460108f-c07005f.diff / CMakeLists-excerpt-region-tests.txt)

Findings

1) MEDIUM — qtaim_cps_eig_step still uses an unnormalized gradient-product that can lose sign at extreme scales
- Exact quoted code: "int up = gy[0] * v[0] + gy[1] * v[1] + gy[2] * v[2] > 0.0;" (src/qtaim_cps.c)
- Problem: the fix for R1-3 introduced qtaim_cps_cosine and replaced the vulnerable gradient·gradient product in qtaim_cps_ascend with a normalized comparison, but qtaim_cps_eig_step still decides "up" using the raw product gy·v. When components of gy are extremely small (subnormal / near underflow) this unnormalized product can underflow or lose sign information and therefore cause eigenvector-step acceptance/rejection to behave incorrectly at extreme density scales.
- Severity: MEDIUM
- Concrete sequence that shows it: run the quartic model probe used in the review (probe_regions_underflow.c / test_cps_regions_scale.c style): rho = C exp(-F) with parameters A = 3.125e6, b = 2e-4, a = 1e-3, eps = 4e-5, set C to an extremely small scale (the Codex report used C = 1e-159) and rho_floor = C/2, then run qtaim_search_critical_points_source (or qtaim_cp_regions flow that triggers eig_step). The analytic trace in codex-report-2026-12-11 indicates the same construction reproduces the symptom; the probe program probe_regions_underflow.c is exactly this model.
- Repair: make the eigenvector-step "up" test robust the same way as the ascend test — compute a cosine (use qtaim_cps_cosine or otherwise normalize gy and v before taking their dot product) instead of the raw gy·v. Concretely replace the quoted line with:
  - int up = qtaim_cps_cosine(gy, v) > 0.0;
  - or, if v may be a unit eigenvector already, at least compute gn = qtaim_cps_norm3(gy); if gn==0 treat as not up; else compare (gy[0]/gn)*v[0] + ... > 0.0.
  This matches the defensive approach used elsewhere and closes the residual underflow avenue.

2) LOW — the mutation checks show some single-sample guards are redundant when adjacent rise-tests remain, but the tests exercise the whole ensemble
- Exact quoted text (mutation log): "=== mutation M1_eig_step_midpoint_floor: eig_step: no floor test at the midpoint alone (its rise test implies it) ... test_cps_guards_c exit: 0" (results-mutation-checks.txt)
- Exact quoted code (midpoint + rise checks in eig_step): "rc = qtaim_cps_jet(src, ym, 0, scratch, &rm, NULL, NULL); if (rc != QTAIM_OK) return rc; if (!(rm >= floor)) continue; ... int up = gy[0] * v[0] + gy[1] * v[1] + gy[2] * v[2] > 0.0; if (qtaim_cps_step_up(rho, rm, 0.125 * e2 * d * d, 1) && qtaim_cps_step_up(rm, ry, 0.375 * e2 * d * d, up) && qtaim_cps_step_up(rho, ry, 0.5 * e2 * d * d, up)) { ... }" (src/qtaim_cps.c)
- Problem / observation: the mutation log shows removing the midpoint floor test alone (keeping the other rise checks) did not cause the guard tests to fail; the test suite and mutation log therefore support the authors' claim that some single checks are implied by the adjacent rise tests. That is acceptable but worth noting: the test-suite demonstrates the guards together are effective, and a single guard may be redundant.
- Severity: LOW
- Concrete input: the mutation M1 in results-mutation-checks.txt demonstrates this (the test run shown there).
- Repair / suggestion: keep the explicit midpoint/endpoint sample checks (they document intent and make reasoning clearer), but consider documenting which checks are redundant to aid future maintainers. No code change required for correctness provided the ensemble of checks is maintained.

3) LOW — qtaim_cp_regions argument validation and error/documentation are consistent, but documented returns include QTAIM_ERR_RANGE and code uses it
- Exact quoted documentation: "Returns QTAIM_OK; QTAIM_ERR_CONVERGE, with every output written, when a path from a bond point ... or, with nothing written, QTAIM_ERR_ARG (...), QTAIM_ERR_NOMEM (allocation failure), or QTAIM_ERR_RANGE (a density or derivative evaluation is not finite)." (include/QTAIM.h / QTAIM-h-excerpt-region-report.h)
- Exact quoted code (argument checks and finite checks): "if (!wfn || wfn->n_atoms < 1 || n_cps < 0 || (n_cps > 0 && (!cps || !region_out)) || !n_regions_out || !isfinite(rho_floor)) { return QTAIM_ERR_ARG; }" and in qtaim_cps_jet: "return ok ? QTAIM_OK : QTAIM_ERR_RANGE;" (src/qtaim_cps.c)
- Problem: none — this is a verification that the earlier finding about undocumented QTAIM_ERR_RANGE is addressed. I list it as LOW to record the check and the match between header and implementation.
- Severity: LOW
- Action: none required.

Logs / claims that I could not re-run or fully validate
- NOT CHECKED: I cannot actually run the test programs, compile or execute the code on my host; where a numeric reproduction would require running the probe program (probe_regions_underflow.c) or the full CTest, I relied on the supplied run logs (results-*.txt). I did not and could not independently run or re-create the analytic numeric traces that Codex described; the quoted run logs are taken as evidence (not as blind trust).

VERDICT: CHANGES REQUIRED
- Rationale: R1-1 and R1-7 are closed by the code and the tests. R1-3 is only partly closed: the main ascend comparison was fixed by using qtaim_cps_cosine and is exercised by tests, but a similar unnormalized product survives in qtaim_cps_eig_step ("int up = gy[0] * v[0] + ... > 0.0;") and can defeat the rounding-level fix at extreme density scales. This is a MEDIUM issue and should be fixed by normalizing that dot-product test (use qtaim_cps_cosine or equivalent normalization). After that change (and a focused regression using the quartic probe or the probe_regions_underflow.c construction at extreme scale), the set of three review items would be closed.

NOT CHECKED:
- I could not run or re-run the tests or the probe program locally; everything that required execution is assessed from the inlined logs (results-*.txt).
```

### The author's dispositions

The review (`record-round1-review.md`, model gpt-5-mini) gave R1-1 CLOSED, R1-3 PARTLY, R1-7 CLOSED, three findings, and the
verdict CHANGES REQUIRED. The author's answers:

#### Finding 1 (MEDIUM): `int up = gy[0] * v[0] + gy[1] * v[1] + gy[2] * v[2] > 0.0;` in `qtaim_cps_eig_step` "still uses an
unnormalized gradient-product that can lose sign at extreme scales"

Disposition: NOT A DEFECT; a comment and a test were added.

- R1-3 (Codex, `codex-report-2026-12-11.txt`) is about the product of the gradients at two points, `gy . gm` in
  `qtaim_cps_ascend`. Each factor can be 1e-160, and then the product is below the smallest subnormal and has lost its sign.
  That product is formed nowhere any more: `qtaim_cps_cosine` divides each gradient by its length (`hypot`) first.
- In `qtaim_cps_eig_step` the second factor is `v`, the unit eigenvector of the Hessian (the function's own comment says so,
  and its callers pass the columns of the orthonormal matrix of `qtaim_jacobi_sym`). Each term is a gradient component times a
  number of absolute value at most 1, so no term is larger than its gradient component. Some component of `v` has absolute
  value at least 1/sqrt(3), about 0.577, so the sum has a term of at least 0.577 times a gradient component, and as long as the
  gradient components are normal doubles (at the density scales of the tests they are, to 1e-300) that term does not
  underflow. A term that underflows is smaller than it. The sign of the sum can then differ from the true sign only where the
  terms cancel, that is, where the gradient is perpendicular to `v` to rounding, and there the direction is not confirmed or
  refuted by any means, with a cosine as little as with a dot product.
- The pipeline is exercised at density scales 1, 1e-150 and 1e-300 by `test_cps_regions_scale.c` (flags 12 at every scale,
  `results-probe-before-after.txt` to 1e-305). Round 2 adds a case to `test_cps_guards.c` that calls `qtaim_cps_eig_step`
  itself at a rounding-level rise at scales 1 and 1e-300, where the gradient (2 rho0 k z, about 1e-23 of the density) is in the
  subnormal range at the second scale, and the step is accepted only if `up` is true. With `up` forced to 0 the case fails
  (`results-mutation-checks.txt`, M8).
- Comments in `qtaim_cps.c` state the argument at the line.

If the reviewer still holds that the line is a defect: give the input (the gradient `gy`, the unit vector `v`, the scale)
at which `gy . v > 0` has the wrong sign and `qtaim_cps_cosine(gy, v) > 0` the right one, not a general statement about
underflow.

#### Finding 2 (LOW): the mutation log shows that single floor tests of the eigenvector step are redundant

Disposition: ACCEPTED AS OBSERVATION; documented. The author's own log says so (M1 and M7 are marked as implied by the rise
tests next to them). A comment in `qtaim_cps.c` now says that the floor tests overlap the rise tests, differ by the
rounding-level tolerance of `qtaim_cps_step_up`, and are kept because they say what the step is for.

#### Finding 3 (LOW): `qtaim_cp_regions` argument validation and the documented returns agree

Disposition: no action (the reviewer records a check).

## Round 2 (after 4e4ff8e and ab8fe4c)

### Report as received

Run 2026-12-11T22:19:11 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 99 s.

```
R1-1: CLOSED
- Evidence: "/* test_cps_guards.c -- the steps of the region report that keep a rising path and a capture ball on the right side of a zero of the density (src/qtaim_cps.c). */" (tests/test_cps_guards.c, file head comment)
- Evidence: "QTAIM_INTERNAL int32_t qtaim_cps_eig_step(...)" (src/qtaim_internal.h, prototype exposing the helper the tests call)
- Evidence: "=== mutation M2_eig_step_midpoint_tests: eig_step: no test at the midpoint at all ... FAIL: the step ends on the near side of the zero at 0.001 (zero at 0.0005)" (results-mutation-checks.txt; mutation run shows the tests would fail if the midpoint guard were removed)

R1-3: PARTLY
- Evidence the main fix is present: "QTAIM_INTERNAL double qtaim_cps_cosine(const double a[3], const double b[3]) { ... }" (src/qtaim_cps.c, cosine helper)
- Evidence ascend uses the helper: "int up = qtaim_cps_cosine(gy, gm) > 0.0;" (src/qtaim_cps.c, qtaim_cps_ascend)
- Evidence a raw unnormalised product remains: "int up = gy[0] * v[0] + gy[1] * v[1] + gy[2] * v[2] > 0.0;" (src/qtaim_cps.c, qtaim_cps_eig_step) — this line leaves the underflow / sign-loss avenue open and is the reason R1-3 is only partly closed. The project added tests (tests/test_cps_guards.c and tests/test_cps_regions_scale.c) that exercise many scales and catch several mutations, but the unnormalized dot-product remains in the code and was not changed to the same normalized form used for the ascent.

R1-7: CLOSED
- Evidence: CMake header gate added: "add_test(NAME stack1_header_cxx17 COMMAND ${QTAIM_HEADER_CXX_CMD} \"${CMAKE_CURRENT_SOURCE_DIR}/include/QTAIM.h\")" (diff-blocker-fixes-460108f-c07005f.diff / CMakeLists-excerpt-region-tests.txt)
- Evidence: the header-C++17 checks passed in CI: "Test #88: stack1_header_cxx17 ....................   Passed" (results-region-tests-ab8fe4c.txt)
- Evidence: tests exercise internal helpers via the internal prototype exposure: "add_executable(test_cps_guards_c tests/test_cps_guards.c) ... target_include_directories(test_cps_guards_c PRIVATE src)" (CMakeLists-excerpt-region-tests.txt) and the tests themselves call the helpers (tests/test_cps_guards.c).

Findings

1) MEDIUM — qtaim_cps_eig_step decides "up" with an unnormalized dot product that can lose sign by underflow
- Exact quoted code: "int up = gy[0] * v[0] + gy[1] * v[1] + gy[2] * v[2] > 0.0;" (src/qtaim_cps.c)
- File: src/qtaim_cps.c
- Problem: The primary underflow fix replaced vulnerable gradient·gradient products by a cosine that normalizes each gradient first; however qtaim_cps_eig_step still computes the acceptance-direction test as a raw dot product gy·v. When components of gy are extremely small (subnormal) this sum can underflow or lose sign information (or be dominated by cancellation), causing acceptance/rejection of small rounding-level eigenvector steps to be incorrect and in turn causing paths to fail to join maxima at extreme density scales.
- Concrete input / reproduction sequence: run the quartic probe used in the review (probe_regions_underflow.c or the same model used by test_cps_regions_scale.c) at a very small global scale such as C = 1e-159 (set rho_floor = C/2), i.e. call qtaim_search_critical_points_source with the quartic model of probe_regions_underflow.c (A = 3.125e6, b = 2e-4, a = 1e-3, eps = 4e-5) and centres as in that probe. Codex's analytic trace shows the z-directed bond paths can be lost at such scales because a dot product like gy·v underflows to zero even though the geometric direction is nonzero.
  - Note: I cannot execute the probe here; I cite probe_regions_underflow.c as the concrete program and recommend running it with scale 1e-159 to reproduce the described pathology (the repository already contains probe_regions_underflow.c and the related test test_cps_regions_scale.c).
- Repair: make the eigenvector-step direction test robust the same way as the ascent test — use the normalized cosine helper or normalize gy before dotting with v. Concretely replace that line with:
  - int up = qtaim_cps_cosine(gy, v) > 0.0;
  or, equivalently,
  - double gnorm = qtaim_cps_norm3(gy); if (!(gnorm > 0.0)) up = 0; else up = ((gy[0] / gnorm) * v[0] + (gy[1] / gnorm) * v[1] + (gy[2] / gnorm) * v[2]) > 0.0;
  This matches the defensive approach used elsewhere and closes the underflow/signedness avenue.

2) LOW — some single sample floor tests are redundant but are kept for clarity; mutation log documents this
- Exact quoted text (mutation log): "=== mutation M1_eig_step_midpoint_floor: eig_step: no floor test at the midpoint alone (its rise test implies it) ... test_cps_guards_c exit: 0" (results-mutation-checks.txt)
- Exact quoted code (the ensemble of checks in eig_step): the sequence of midpoint/end floor tests and the step-up/rise tests in qtaim_cps_eig_step, e.g. "rc = qtaim_cps_jet(src, ym, 0, scratch, &rm, NULL, NULL); ... if (!(rm >= floor)) continue; ... if (qtaim_cps_step_up(rho, rm, 0.125 * e2 * d * d, 1) && qtaim_cps_step_up(rm, ry, 0.375 * e2 * d * d, up) && qtaim_cps_step_up(rho, ry, 0.5 * e2 * d * d, up)) { ... }" (src/qtaim_cps.c)
- File: src/qtaim_cps.c and results-mutation-checks.txt
- Problem / observation: the mutation runs show removing the midpoint floor test (keeping the neighbouring rise tests) does not cause the guard test to fail; the set of rise tests implies some single explicit floor checks. This is not correctness-losing (the ensemble is still effective), but it means some individual checks are redundant with adjacent "rise" tests. The project kept the explicit tests as documentation of intent.
- Severity: LOW
- Concrete input: mutation M1 in results-mutation-checks.txt (the test run there shows the control and the mutation both pass for the full test suite).
- Repair / suggestion: none required for correctness; keep the explicit checks (they document intent). Optionally annotate the code or tests documenting which checks are implied by others for future maintainers.

3) LOW — qtaim_cp_regions argument validation and documented returns are consistent (verification)
- Exact quoted documentation: "Returns QTAIM_OK; QTAIM_ERR_CONVERGE, with every output written, when a path from a bond point ... or, with nothing written, QTAIM_ERR_ARG (...), QTAIM_ERR_NOMEM (allocation failure), or QTAIM_ERR_RANGE (a density or derivative evaluation is not finite)." (include/QTAIM.h / QTAIM-h-excerpt-region-report.h)
- Exact quoted code (argument checks): "if (!wfn || wfn->n_atoms < 1 || n_cps < 0 || (n_cps > 0 && (!cps || !region_out)) || !n_regions_out || !isfinite(rho_floor)) { return QTAIM_ERR_ARG; }" and the documented QTAIM_ERR_RANGE path in qtaim_cps_jet returning QTAIM_ERR_RANGE when isfinite tests fail (src/qtaim_cps.c)
- File: include/QTAIM.h and src/qtaim_cps.c
- Problem: none — this is a verification / low-severity note that the earlier undocumented QTAIM_ERR_RANGE case is now documented and the implementation does argument checks as documented.
- Severity: LOW
- Action: informational; no change required.

VERDICT: CHANGES REQUIRED
- Rationale: R1-1 and R1-7 are closed by the added tests, internal prototypes and CMake gate; R1-3 is only partly closed. The main ascent comparison was fixed and covered by tests, but qtaim_cps_eig_step still computes its "up" test as an unnormalized dot product "gy·v" (quoted above) and therefore remains vulnerable to the same kind of binary64 underflow / sign-loss at extreme density scales that motivated the original fix. The remaining MEDIUM finding (finding 1 above) should be addressed by normalizing that test (use qtaim_cps_cosine or equivalent) and adding a focused regression (probe_regions_underflow.c or the quartic test at C ≲ 1e-159) that demonstrates the corrected behaviour.
- NOT CHECKED: I could not run or re-run any of the tests or the probe program locally (no compilation/execution here). Where a numeric reproduction or CI run would be required I noted the concrete program and arguments to run (e.g. probe_regions_underflow.c at scale 1e-159); I relied on the supplied run logs (results-*.txt) and the inlined source files for the static analysis and test coverage statements.
```

### The author's dispositions

Round 2 (`record-round2-review.md`) gave R1-1 CLOSED, R1-3 PARTLY, R1-7 CLOSED, one MEDIUM and two LOW findings, and the verdict
CHANGES REQUIRED. It repeats finding 1 of round 1 and gives no input at which the line gives a wrong sign: the program that it
names (`probe_regions_underflow.c` at 1e-159) gave flags 12 with the raw product too (`results-probe-before-after.txt`, "after"
column, the code of c07005f), and `test_cps_regions_scale.c` passed at 1e-300.

#### Finding 1 (MEDIUM): the direction test of `qtaim_cps_eig_step` is a raw dot product gy . v

Disposition: APPLIED AS HARDENING, NOT BECAUSE A FAILING INPUT WAS FOUND. The author's analysis of round 1 stands: `v` is a unit
vector, each term is a gradient component times a number of at most 1, and some term is at least 0.577 of a gradient component, so
the raw product keeps its sign wherever the gradient components are normal doubles; the case that round 2 of the author added to
`test_cps_guards.c` (the step at a rounding-level rise at density scales 1 and 1e-300) passed with the raw product.
The line is now `int up = qtaim_cps_cosine(gy, v) > 0.0;` (`diff-round2-response-9e29c49.diff`): both direction tests of the
region report take a cosine, so that the question does not depend on the argument about the unit vector. The cost is two `hypot`
calls per candidate step; the sign differs from that of the dot product only where the two vectors are perpendicular to rounding.
Results after the change (`results-region-tests-9e29c49.txt`, `results-probe-after-9e29c49.txt`): the 7 region tests pass; the
probe gives flags 12 at every scale from 1 to 1e-305; with `up` forced to 0 the new case fails (`results-mutation-checks.txt`, M9).
The reviewer's repair is this change; its second request, a regression at a very small scale, is the case added in round 2.

#### Finding 2 (LOW), finding 3 (LOW)

As in round 1: finding 2 is an observation that two single floor tests overlap the rise tests (a comment in `qtaim_cps.c` says so);
finding 3 records a check and asks for nothing.

## Round 3 (after 9e29c49)

### Report as received

Run 2026-12-11T22:29:09 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 47 s.

```
R1-1: CLOSED
- Evidence: "/* the rounding-level acceptance of a step, along an eigenvector (also at a density scale of 1e-300) and in the\n *     ascent, and the cosine of two gradients, which is formed from unit vectors so that gradients near the bottom of\n *     the double range keep their sign. */" (tests/test_cps_guards.c, head comment)
- Evidence: "QTAIM_INTERNAL int32_t qtaim_cps_eig_step(...)" (src/qtaim_internal.h, prototype exposes helper the tests call)
- Evidence: mutation check shows removing a needed guard makes the test fail: "=== mutation M2_eig_step_midpoint_tests: eig_step: no test at the midpoint at all ... test_cps_guards_c exit: 1     FAIL: the step ends on the near side of the zero at 0.001 (zero at 0.0005)" (results-mutation-checks.txt)

R1-3: CLOSED
- Evidence (the protective helper added): "/* Cosine of the angle between a and b, 0 when either is the zero vector. Each vector is divided by its length before\n * the products are formed: the gradient of a density near the bottom of the double range (1e-150 and below) has\n * components whose product underflows to zero, and the sign of that product would then be lost. */\n QTAIM_INTERNAL double qtaim_cps_cosine(const double a[3], const double b[3]) { ... }" (src/qtaim_cps.c)
- Evidence (both uses of the direction test use the cosine): "int up = qtaim_cps_cosine(gy, gm) > 0.0;" (src/qtaim_cps.c, qtaim_cps_ascend) and "int up = qtaim_cps_cosine(gy, v) > 0.0;" (src/qtaim_cps.c, qtaim_cps_eig_step)
- Evidence (regression/probe runs pass): "Codex's model (probe_regions_underflow.c), the library of 9e29c49 (both direction tests use the cosine); ... C=1e-159    rc=  0 flags= 12 (256 = separate regions) ..." (results-probe-after-9e29c49.txt)

R1-7: CLOSED
- Evidence (C++17 header gate added): "add_test(NAME stack1_header_cxx17 COMMAND ${QTAIM_HEADER_CXX_CMD} \"${CMAKE_CURRENT_SOURCE_DIR}/include/QTAIM.h\")" (CMakeLists-excerpt-region-tests.txt)
- Evidence (the header gate ran in CI): "6/7 Test #88: stack1_header_cxx17 ....................   Passed    0.01 sec" (results-region-tests-9e29c49.txt)
- Evidence (tests exercise internal helpers): "add_executable(test_cps_guards_c tests/test_cps_guards.c) ... target_include_directories(test_cps_guards_c PRIVATE src)" (CMakeLists-excerpt-region-tests.txt) and tests/test_cps_guards.c calls the internal functions

Findings

1) LOW — Some single floor/sample checks are redundant but kept as documentation
- Exact quoted text: "/* The floor tests overlap the rise tests below: a point that rises from rho >= floor is at or above the floor,\n * and the tests differ only by the rounding-level tolerance of qtaim_cps_step_up. They are kept because they\n * say what the step is for. */" (src/qtaim_cps.c)
- File: src/qtaim_cps.c
- Problem: Mutation testing shows that removing an individual sample/floor check (the midpoint floor test alone) can be harmless because adjacent rise tests imply it, i.e. some single checks are redundant. This is an observation rather than a correctness defect; the explicit checks remain and document intent.
- Severity: LOW
- Concrete input / reproduction: mutation M1 in results-mutation-checks.txt ("=== mutation M1_eig_step_midpoint_floor: eig_step: no floor test at the midpoint alone (its rise test implies it) ... test_cps_guards_c exit: 0") demonstrates the redundancy.
- Repair / action: none required for correctness; keep the explicit checks for clarity and future maintainability (as the author has done), or add a short code comment explicitly identifying which checks are implied to assist future readers.

2) LOW — Small note: the public documentation now correctly states the sampling limitation but users should be aware of it
- Exact quoted text: "The density is sampled at the start, the middle and the end of each step and on 26 directions about each maximum, so a zero of the density between samples is not detected." (manual-paragraph-region-report.txt, and repeated in QTAIM.h excerpt)
- File: manual-paragraph-region-report.txt / include/QTAIM.h (QTAIM-h-excerpt-region-report.h)
- Problem: This is not a defect in code; it is a documented numerical limitation (sampled checks can miss very thin below-floor features between samples). I record it as informational: the code, tests and docs now agree and the limitation is exposed to users.
- Severity: LOW
- Concrete input: any extremely thin zero surface lying strictly between the tested sample points (start, midpoint, end) of a step can be missed; the probe/test fixtures and the documentation explicitly acknowledge this.
- Repair / action: none required; the documentation already discloses the limit.

Answer to the underflow question (R1-3 specific)

- Question: "State for R1-3 whether any product of two gradients, or of a gradient and another vector, that can lose its sign by underflow is still formed in qtaim_cps.c; if you say yes, quote it and give the input."
- Answer: No raw product of two gradients that can lose its sign by underflow remains in qtaim_cps.c. Evidence:
  - The normalized helper is defined: "QTAIM_INTERNAL double qtaim_cps_cosine(const double a[3], const double b[3]) { ... }" and it is used where a product of two gradients was previously the acceptance test: "int up = qtaim_cps_cosine(gy, gm) > 0.0;" (src/qtaim_cps.c, qtaim_cps_ascend) and "int up = qtaim_cps_cosine(gy, v) > 0.0;" (src/qtaim_cps.c, qtaim_cps_eig_step). Those lines replace the vulnerable raw gm·gy product that Codex flagged earlier.
  - The remaining dot products in the file are of a gradient with a unit or bounded vector (unit eigenvector v or sampled unit direction u), e.g. "if (!(ry >= floor) || !(g[0] * u[0] + g[1] * u[1] + g[2] * u[2] < 0.0))" (src/qtaim_cps.c, qtaim_cps_fit_ball) — those are gradient-component times numbers of absolute value <= 1 and therefore cannot create a new tiny product whose sign is lost beyond the gradient's own underflow. The hazardous case that motivated the change was a product of two independently small gradients (gm·gy); that form no longer appears.
- If anyone wishes to reproduce the earlier hazard (now fixed) the repository contains the analytic probe: probe_regions_underflow.c (quartic model) and the test test_cps_regions_scale.c; the probe used by Codex showed the difference before the normalization and now the probe's runs in results-probe-after-9e29c49.txt show the normalized code reports the connected region at all tested scales.

VERDICT: PASS
- Rationale: R1-1, R1-3 and R1-7 are closed by the code changes and the added tests. The primary MEDIUM issue identified earlier (a raw gradient·gradient product that could lose its sign) has been removed: qtaim_cps_cosine is used in both ascent and eigenvector-step direction tests. The test suite and mutation checks exercise the guards; CI logs show the header C++17 gate and the region tests passing. Only low-severity observations remain (redundant single checks documented, and the documented sampling limitation).

NOT CHECKED:
- I could not compile or run the code myself (no command execution here). All dynamic assertions about test outcomes and numerical behaviour rely on the supplied run logs (results-*.txt) and on static reading of the inlined sources. Where an independent execution would be required (extra regression runs at extremely small scales, sanitizer / overflow stress runs, or platform-specific builds), I noted that I could not perform those runs.
```

## Rounds on the repairs of the findings of Codex (model gpt-5.4)

Codex, which can run code, reviewed the same code after the third round above and gave CHANGES REQUIRED with six findings
(`reviews/111-regions-codex-2026-12-11.md`). Commit 69171c4 repaired them, each with a case that fails when the repair is taken
back. A second Codex round could not run, because the quota of Codex had ended (until 2026-12-18, 22:23), so the repairs went to the
Wolfram AI, in a package of their own: the diff of the repairs, the three files, the report of Codex as received, the runs of
each repair taken back, and the CTest run of the region and batch tests. The first submission, with gpt-5-mini, was withdrawn from
the queue before it was read, because the diff carried the name and address of the author in its commit header: from then on
the packages are scrubbed of names, addresses and paths under the home directory.

### Round 1 on the repairs (package at 69171c4)

#### Report as received

Run 2026-12-11T23:23:17 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 42 s.

```
FINDING 1: REPAIRED  
Evidence:  
- `if ((uint64_t)n > (uint64_t)(SIZE_MAX / sizeof(double))) return NULL;`  
- `return (double *)malloc((size_t)n * sizeof(double));`  
- `const qtaim_int too_many = (qtaim_int)(SIZE_MAX / sizeof(double)) + 1;`  
The comparison is correct on 32-bit `size_t`: `SIZE_MAX / sizeof(double)` is formed in `size_t`, then widened to `uint64_t`, and `n` is positive before the cast.

FINDING 2: REPAIRED  
Evidence:  
- `double d_near = 1e300;`  
- `ridge distant = {1.0, 4e4, 0.5, 2e-5}; /* not "far": windows.h defines that name as a macro */`

FINDING 3: REPAIRED  
Evidence:  
- `for (int i = 0; i < 3; ++i) m[i] = x[i] + 0.5 * l * (g[i] / gn); /* normalize first: l * g[i] can underflow */`  
- `for (int i = 0; i < 3; ++i) y[i] = x[i] + l * (gm[i] / gmn);`  
- `FAIL: k 1e-06, scale 1e-300: a region that is one ball is reported as separate regions (flags 332)`  
I did not find another product in `qtaim_cps.c` that forms a step displacement from a tiny gradient before dividing by its norm.

FINDING 4: REPAIRED  
Evidence:  
- `if (!(ry >= floor) || !(qtaim_cps_cosine(g, u) < 0.0)) { ok = 0; break; }`  
- `return (a[0] / na) * (b[0] / nb) + (a[1] / na) * (b[1] / nb) + (a[2] / na) * (b[2] / nb);`  
- `FAIL: scale 1e-300: the ball of a maximum with no zero near it keeps its radius 0.01: 0`  
I did not find another raw sign test in `qtaim_cps.c` that multiplies a tiny gradient by another quantity before normalization for this purpose.

FINDING 5: REPAIRED  
Evidence:  
- `inv[3 * i + j] = V[3 * i] * V[3 * j] / (e[0] / big) + ...`  
- `double yi = fabs(inv[3 * i] * (g[0] / big) + inv[3 * i + 1] * (g[1] / big) + ...);`  
- `if (finite && isfinite(bound) && bound < rad && 1.25 * max_norm < 1.0) {`  
For ordinary densities this is algebraically the old formula multiplied through by `big`: `inv_new = big*inv_old`, `y_inf_new = y_inf_old`, `max_norm_new = max_norm_old`, `bound_new = bound_old`. A finite bound is not rejected wrongly by the scaling itself; only nonfinite intermediates now fail, which is intended. An infinite bound cannot pass because `isfinite(bound)` is required. A NaN cannot reach `passed = 1`: `finite` is cleared on nonfinite `yi` or `rsum`, and `bound` must also be finite.

FINDING 6: REPAIRED  
Evidence:  
- `* that stalls on a saddle (as along a symmetry axis into a ring point), goes on along an ascending eigenvector, at most`  
- `* eight times along one path; a maximum more than about 1200 bohr along a path, or beyond a ninth saddle, is therefore`  
- ``qtaim_cp_regions` ... `A path is followed for at most 4000 steps of at most 0.3 bohr and leaves at most eight saddles along an ascending eigenvector, so ... or beyond a ninth saddle, is not joined.`

1. LOW  
Code: `const qtaim_int too_many = (qtaim_int)(SIZE_MAX / sizeof(double)) + 1;`  
File: `tests/test_cps_regions_scale.c`  
Problem: The new portability claim for the scratch test is not fully true. On a target where `qtaim_int` cannot represent `SIZE_MAX / sizeof(double) + 1`, this expression can overflow on conversion or produce an implementation-defined result, so the test is not portable by the standard's rules.  
Concrete input: any build with `sizeof(size_t) > sizeof(qtaim_int)` or with `qtaim_int` narrower than needed for `SIZE_MAX / sizeof(double) + 1`.  
Repair: guard the test with a representability check, e.g. skip unless `SIZE_MAX / sizeof(double) < (size_t)INT64_MAX`, or build `too_many` only when it is representable in `qtaim_int`.

VERDICT: CHANGES REQUIRED
NOT CHECKED: I could not compile or run the code, so I could not independently verify the CTest log, the mutation log, MinGW/MSVC behavior, or execution-level portability beyond the inlined sources and logs.
```

#### The author's dispositions

The review (`record-round1-review.md`, model gpt-5.4, 42 s) gave FINDING 1 to FINDING 6 REPAIRED, one LOW finding of its own, and
the verdict CHANGES REQUIRED (the prompt's rule is that PASS means no HIGH or MEDIUM finding; the reviewer held back on the LOW).

##### Finding 1 (LOW): the test of the oversized scratch is not portable where `qtaim_int` cannot hold `SIZE_MAX / sizeof(double) + 1`

Disposition: ACCEPTED as a static assertion. On every platform that the project builds for, `size_t` has 32 or 64 bits and
`qtaim_int` is `int64_t`, so the count is 2^29 or 2^61 and fits; the reviewer's case, a `size_t` wider than 64 bits, does not
occur. The assumption is now stated where it is made: `_Static_assert((uint64_t)(SIZE_MAX / sizeof(double)) <
(uint64_t)INT64_MAX, ...)` at the top of `tests/test_cps_regions_scale.c`, so that a platform where it fails stops at compile time
instead of overflowing in the conversion (`diff-round1-response-65fb42f.diff`). No code of the library changed.

### Round 2 on the repairs (after 65fb42f)

#### Report as received

Run 2026-12-11T23:26:03 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 19 s.

```
FINDING 1: REPAIRED  
- `if ((uint64_t)n > (uint64_t)(SIZE_MAX / sizeof(double))) return NULL;`  
- `return (double *)malloc((size_t)n * sizeof(double));`  
- `_Static_assert((uint64_t)(SIZE_MAX / sizeof(double)) < (uint64_t)INT64_MAX, "SIZE_MAX / sizeof(double) + 1 fits qtaim_int");`  
The guard is correct on 32-bit and 64-bit `size_t`: `n` is positive before the cast, the comparison is against `SIZE_MAX / sizeof(double)`, and the test’s new static assertion guarantees `SIZE_MAX / sizeof(double) + 1` is representable in `qtaim_int` on the tested platform.

FINDING 2: REPAIRED  
- `double d_near = 1e300;`  
- `ridge distant = {1.0, 4e4, 0.5, 2e-5}; /* not "far": windows.h defines that name as a macro */`

FINDING 3: REPAIRED  
- `for (int i = 0; i < 3; ++i) m[i] = x[i] + 0.5 * l * (g[i] / gn); /* normalize first: l * g[i] can underflow */`  
- `for (int i = 0; i < 3; ++i) y[i] = x[i] + l * (gm[i] / gmn);`  
- `FAIL: k 1e-06, scale 1e-300: a region that is one ball is reported as separate regions (flags 332)`  
I did not find another step-displacement product in `qtaim_cps.c` that multiplies a tiny gradient by a step length before dividing by its norm.

FINDING 4: REPAIRED  
- `if (!(ry >= floor) || !(qtaim_cps_cosine(g, u) < 0.0)) { ok = 0; break; }`  
- `return (a[0] / na) * (b[0] / nb) + (a[1] / na) * (b[1] / nb) + (a[2] / na) * (b[2] / nb);`  
- `FAIL: scale 1e-300: the ball of a maximum with no zero near it keeps its radius 0.01: 0`  
I did not find another raw sign test in `qtaim_cps.c` for this purpose that forms products of a tiny gradient before normalization.

FINDING 5: REPAIRED  
- `inv[3 * i + j] = V[3 * i] * V[3 * j] / (e[0] / big) + V[3 * i + 1] * V[3 * j + 1] / (e[1] / big) +`  
- `double yi = fabs(inv[3 * i] * (g[0] / big) + inv[3 * i + 1] * (g[1] / big) +`  
- `if (finite && isfinite(bound) && bound < rad && 1.25 * max_norm < 1.0) {`  
For ordinary densities the scaled arithmetic is algebraically equal to the old: `inv_new = big * inv_old`, while the factors of `1/big` in `y_inf` and `max_norm` cancel, so `y_inf`, `max_norm`, and `bound` are unchanged. A finite bound is not wrongly rejected by the scaling itself; only nonfinite intermediates now fail. An infinite bound cannot pass because `isfinite(bound)` is required. A NaN cannot reach `passed = 1` because `finite` is cleared on nonfinite `yi` or `rsum`, and `bound` must also be finite.

FINDING 6: REPAIRED  
- `* that stalls on a saddle (as along a symmetry axis into a ring point), goes on along an ascending eigenvector, at most`  
- `* eight times along one path; a maximum more than about 1200 bohr along a path, or beyond a ninth saddle, is therefore`  
- ``qtaim_cp_regions` numbers the regions ... `A path is followed for at most 4000 steps of at most 0.3 bohr and leaves at most eight saddles along an ascending eigenvector, so a maximum more than about 1200 bohr along a path, or beyond a ninth saddle, is not joined.`

VERDICT: PASS
NOT CHECKED: I could not compile or run the code, so I could not independently verify the CTest log, the mutation log, Windows/MSVC/MinGW compilation, or runtime behavior beyond the inlined sources and the provided results files.
```
