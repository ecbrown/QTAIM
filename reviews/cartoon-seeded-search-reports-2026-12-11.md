# The reports of the reviews of the cartoon-seeded critical-point search (2026-12-11)

The record of the review, with the judgment of each finding, is `reviews/cartoon-seeded-search-2026-12-11.md`. This file keeps the
reports as the reviewers gave them. The paths that a report names are those of the scratch copy of the repository that the reviewer
worked in; they are given here relative to the root of the repository. The Wolfram AI reports are those of the review server; the
first line of each names the model, and the commit that each reviewed is in the record's table of steps.

## Codex (gpt-6-astra, ultra effort), round 1, commit 5c1cd65

The requested build, all 26 cartoon cases, and `build/test_cps_c` passed. The focused probes nevertheless found memory-safety defects, incorrect failure accounting, and several contract gaps.

1. **[must-fix] Invalid extra-seed arguments cause memory corruption.**  
   [src/qtaim_cartoon.c:1004](src/qtaim_cartoon.c:1004) validates the callback, scratch size, and centers but omits the exact search’s extra-seed validation. The driver subsequently executes:
   ```c
   memcpy(&extra[3 * (n_user + m++)], &ref[3 * k], 3 * sizeof(double));
   ```
   With `n_extra_seeds=-1`, this writes before `extra`; with a positive count and null `extra_seed_xyz`, the earlier copy dereferences null. Commands `review-notes/scratch/invalid_source -1` and `review-notes/scratch/invalid_source 1` produced abort 134 and segmentation fault 139, respectively. The exact search rejected both with `QTAIM_ERR_ARG`. Validate the complete source contract before building or allocating, preferably through shared validation.

2. **[must-fix] The Bragg-radius lookup reads past its table.**  
   [src/qtaim_cartoon.c:324](src/qtaim_cartoon.c:324):
   ```c
   if (!(z >= 0.0) || z > 130.5) return 1.75;
   return qtaim_cart_bragg[(int)lround(z)];
   ```
   At `z=130.5`, the index is 131, beyond the table’s last index, 130. The public raw-wavefunction constructor accepts this charge. Command `ASAN_OPTIONS=detect_leaks=0 review-notes/scratch/kernel_probe bragg_public` reproduced an ASan global-buffer-overflow through `qtaim_cartoon_build_wfn`. Check the rounded index against the actual table length.

3. **[must-fix] Density-call counts are incorrect on failure paths.**  
   [src/qtaim_cps.c:360](src/qtaim_cps.c:360) accumulates worker counts inside:
   ```c
   for (qtaim_int i = 0; i < n && rc == QTAIM_OK; ++i)
   ```
   All workers have already finished, but the first error prevents counting later records. The refinement loop at `qtaim_cartoon.c:1797` has the same problem. Conversely, the build’s `*n_eval += ni * n_ang` at line 893 counts angular calls skipped after a callback failure.

   `review-notes/scratch/cps_callback_counts` produced:

   | Failure location | Actual callbacks | Reported |
   |---|---:|---:|
   | Exact-search seed batch | 2,635 | 1 |
   | Cartoon-candidate refinement | 6,774 | 6,665 |
   | Cartoon shell build | 72 | 520 |

   Record actual calls per work item and sum every completed record before processing errors. Count validation allocation failures similarly. Extend `counts` to exercise these paths.

4. **[must-fix] A nodal center makes the ratio splines numerically unusable.**  
   [src/qtaim_cartoon.c:941](src/qtaim_cartoon.c:941) replaces a zero monopole with `1e-290`; line 965 then computes:
   ```c
   y[0] = gl[0] / g00[0];
   ```
   For the valid nonnegative density `ρ=x² exp(-r²)`, centered at the origin with `lmax=2`, this creates an enormous artificial endpoint ratio that contaminates the entire spline. `ASAN_OPTIONS=detect_leaks=0 review-notes/scratch/kernel_probe` built successfully but returned `ρ~=-2.56133e280` at `x=.002`, versus exact `3.999984e-6`. At `x=.1`, it returned `-3.93549e280`. Handle the nodal limiting behavior explicitly, or reject the construction and invoke the exact fallback.

5. **[must-fix] Callback failures lose their source provenance.**  
   [src/qtaim_cartoon.c:1747](src/qtaim_cartoon.c:1747):
   ```c
   rc = (val.status[i] == QTAIM_ERR_NOMEM) ? val.status[i]
        : qtaim_cart_source_failure(report, val.status[i]);
   ```
   Build and refinement use equivalent distinctions. A callback returning `QTAIM_ERR_NOMEM` is mistaken for an internal allocation failure, losing `QTAIM_CPS_SOURCE_FAILED` and `source_status`. The refinement adapter at `qtaim_cps.c:965` also converts positive callback statuses before preserving their original value.

   `review-notes/scratch/cps_callback_counts` reproduced source `NOMEM` with zero source flags/status, and callback status 7 reported as −1. Carry source origin and original status separately from internal allocation errors; initialize and publish reports consistently on these exits.

6. **[must-fix] Radial shells exceed the documented box cap.**  
   [src/qtaim_cartoon.c:850](src/qtaim_cartoon.c:850):
   ```c
   double nn = ceil(log(rmax / rmin) / lq) + 1.0;
   ```
   The subsequently generated geometric radii overshoot `rmax`. The six-node minimum also overshoots sufficiently small margins. With one center, `lmax=4`, margin 12, and `ρ=exp(-.001r²)`, `ASAN_OPTIONS=detect_leaks=0 review-notes/scratch/kernel_probe` observed coordinate `12.850000893936016`; a box-restricted callback therefore failed. Cap the final shell and adjust the initial nodes for small boxes while preserving strictly increasing abscissae. Apply the corresponding correction to the Wolfram reference.

7. **[must-fix] The threaded source test contains a data race.**  
   [tests/test_cartoon.c:417](tests/test_cartoon.c:417):
   ```c
   ++m->calls;
   ```
   `test_source` uses this callback with the shared OS-thread context. Concurrent writes to this non-atomic `long` are undefined behavior. The serial `counts` case is correct. Disable counting outside that case, provide a separate pure callback, or use an appropriate atomic counter.

8. **[must-fix] The seeded-search API lacks its required Wolfram reference and bridge.**  
   [wolfram/QTAIMC.wl:136](wolfram/QTAIMC.wl:136) adds `"cartoonBuildWfn"`, `"cartoonEval"`, and `"cartoonDestroy"` only. The native package likewise adds construction and evaluation only. Neither seeded-search entry point nor its report has corresponding reference/bridge coverage. Add these interfaces and agreement tests, including fallback and report semantics. The current build/evaluation comparison does not satisfy the stated function-for-function requirement for the new public search.

9. **[must-fix] The native builder omits the C node-allocation limit.**  
   [wolfram/QTAIM.wl:3715](wolfram/QTAIM.wl:3715):
   ```wl
   radii = rmin q^Range[0, nn - 1];
   ```
   Unlike C, it does not reject `nn>4000` before allocation. An accepted ratio such as `1.000000001` requests billions of radii for ordinary inputs. Check the limit and return `Failure` before constructing the array. This finding is from inspection; Wolfram was not run.

10. **[must-fix] The header incorrectly promises successful local tests.**  
    [include/QTAIM.h:979](include/QTAIM.h:979) says every returned point “passed the same Newton and local test.” The existing search intentionally retains and flags points that fail the sampled local test.

    `review-notes/scratch/local_test_claim`, using `ρ=exp[-(x⁴+10⁻⁸x²+y²+z²)]`, returned `QTAIM_OK`, `used=1`, `fallback=0`, and one point with `local_test_passed=0` and `n_local_test_failed=1`. Change “passed” to “underwent” and direct callers to the flag and member. Preserve the existing honest reporting behavior.

11. **[advisory] The exponential-tail join is not generally differentiable.**  
    [src/qtaim_cartoon.c:584](src/qtaim_cartoon.c:584) initializes `h1=h2=0` and uses only `hv=q[0]` in the tail. This abruptly freezes the higher-channel ratios; the monopole also resets its log-profile second derivative.

    `ASAN_OPTIONS=detect_leaks=0 review-notes/scratch/kernel_probe` measured gradients `−.32998809` and `−.35601124` immediately across one join for an everywhere-positive analytic density. Match derivatives through the join, preferably through second order, or explicitly document piecewise derivatives and remove the unqualified “smooth” description. Add join-specific tests.

12. **[advisory] Finite coordinates can produce NaN outputs with success status.**  
    [src/qtaim_cartoon.c:679](src/qtaim_cartoon.c:679) checks only `qtaim_all_finite(xyz + 3 * i, 3)`. Squaring sufficiently large finite coordinates overflows, and Hessian expressions encounter `inf*0`. `ASAN_OPTIONS=detect_leaks=0 review-notes/scratch/kernel_probe` returned status 0 with `Hxx=NaN` at `{1e200,0,0}`. Enforce a documented coordinate bound or detect non-finite outputs and return `QTAIM_ERR_RANGE`.

13. **[advisory] A clean report does not imply the exact search’s inventory.**  
    [src/qtaim_cartoon.c:1917](src/qtaim_cartoon.c:1917) falls back on `zrep.euler != 1` or unmatched guaranteed pairs. These checks miss compensating omissions.

    Command `review-notes/scratch/completeness 10 1` uses
    `ρ=e^{-|r|²}+e^{-10|r-(1,.6,.4)|²}`, one center at the origin, and margin 6. The exact search finds three points; the seeded search finds one. Both return status 0, Euler 1, and flags 0. The seeded report has `cartoon_consistent=1`, no pairs, and no fallback. Analytic reduction independently confirms the omitted maximum–bond pair.

    This is consistent with the explicit sampled-error caveat, so it is not an undisclosed completeness bug. Add it as a negative regression case and soften the header’s assertion that a poor cartoon makes “the zone … everything.” Also distinguish endpoint proximity matching from persistence-diagram matching: the stability theorem controls critical values, not spatial distances. [Primary derivation](https://link.springer.com/content/pdf/10.1007/s00454-006-1276-5.pdf).

14. **[advisory] Several tests and comments overstate their coverage.**  
    [tests/test_cartoon.c:349](tests/test_cartoon.c:349) compares only `40 * sizeof(double)` of cartoon values, although gradients and Hessians were evaluated and discarded. Compare all three outputs. Error reductions such as `fmax(error, fabs(...))` should first reject NaNs. Add cases for build/pair fallback and mid-operation failures. The truncation assertion should compare the returned inventory, as its comment promises.

15. **[advisory] Finish the documentation consistency pass.**  
    [include/QTAIM.h:974](include/QTAIM.h:974), “The cartoon proposes, the density decides,” conflicts with the requested plain prose. New comments also use “centres” and “atom-centred.” Use American spelling and direct descriptions. The `fallback` member’s “after the cartoon was built” comment should include failed builds. The manual should qualify “a small fraction of the cost” for arbitrary callbacks.

Areas checked and found sound:

- The separate options, report, and entry points preserve the legacy embedded-struct ABI. This is the right trade.
- Harmonic normalization, derivative rows, angular exactness, spline equations, pivoting, and the chain rule checked out away from the tail joins. `kernel_math` exercised degrees 0–8 and polynomial spline reproduction; maximum errors were approximately `2.5e-14` and `6.21e-15`, respectively.
- Library state is per object or work item; constant tables are immutable. Reductions and seed collection retain fixed ordering.
- Initial center/extra-seed exemptions, face-refusal accounting, counter reset, and third-round stopping passed focused serial/threaded checks.
- Dimension-0 elder ordering and dimension-2 reverse ordering are consistent. Fallback matching examines the full collected list before caller truncation.
- Withdrawing guarantees for an inconsistent cartoon is defensible for this explicitly heuristic opt-in API. It does not establish completeness.
- Current documentation acknowledges additive fallback work. “Worst case costs what the search costs today” would be inaccurate: the cost is the exact search **plus** the attempted acceleration. The measured 1.15 factor is not a bound.
- The Wolfram construction/evaluation oracle has useful implementation independence through symbolic harmonics and a separate spline system.
- Inspected cleanup paths release their allocations; no additional leak was identified.

Validation limits: the full suite was not rerun. The header passed strict C17/C++17 checks. A temporary single translation unit containing all listed modules passed GCC and Clang checks, including `-Werror=vla`; the official amalgamation target was unavailable because this copy omits its generator. Wolfram, manual builds, and other platform compilers were not run. Focused ASan/UBSan checks disabled leak detection because LeakSanitizer cannot operate under this environment’s ptrace setup. No tracked files were edited.

VERDICT: CHANGES REQUIRED

## Wolfram AI, step 1 (second submission; the first came back with a 504 from the service), commit 2ca4566

Review by the Wolfram AI (LLMSynthesize through Wolfram AI Access, model gpt-5-mini, review server)
Run 2026-12-11T22:13:31 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 84 s.

VERDICT: PASS

1. [advisory] src/qtaim_cps.c, qtaim_cps_search_ext / include/QTAIM-existing-context.h: qtaim_cps_ext fields require caller initialization
Quote:
    /* ---- the critical-point search as the cartoon-seeded search uses it (src/qtaim_cps.c) ----
     * admit (may be NULL) is asked about every seed before its Newton iteration and may refuse it, except the nuclei and the
     * caller's extra seeds of the first round, which always start; screen_face (may be NULL) is asked about every point of
     * the box-face mesh and may refuse the evaluation of the density there. Both are pure
     * functions of the point, called concurrently. The search adds to the counts: n_eval is the number of calls of the
     * density callback, summed in seed order, so it does not depend on the backend or the thread count. With stop_on_sum
     * the search stops at the end of its third round if the Poincare-Hopf sum of the points found is not 1, where it would
     * go on to its last round to look for the points that are missing (a caller that falls back to the full search
     * anyway has no use for those rounds). */
...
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
Problem:
- The code treats a non-NULL qtaim_cps_ext pointer as meaning its function-pointer fields may be invoked (see qtaim_cps_admit_worker which calls jb->ext->admit). If a caller provides a qtaim_cps_ext object that is not fully initialized (for example, left unzeroed on the stack), an indeterminate function pointer can be called -> undefined behaviour. The header's comment documents the meanings of the members but does not state that a non-NULL ext must be initialized (zeroed) when a caller wants only some fields set.
Fix:
- Document in the header that the callee expects either NULL or a qtaim_cps_ext structure whose unused pointer fields are NULL and whose integer counters are initialized to zero; or make the search defensive by treating ext->admit and ext->screen_face only when ext is non-NULL and the corresponding pointer is non-NULL (the code already checks that in the callers that set up the admit pass, but callers could still pass an uninitialized non-NULL ext). A safe change is to require callers to memset(ext, 0, sizeof(*ext)) before setting any members and document that in include/QTAIM-existing-context.h; alternatively, on entry qtaim_cps_search_ext could sanitise ext by locally copying it and forcing NULL for any pointer that looks obviously invalid (less ideal).
Confidence: certain. Assumes: nothing beyond the inlined headers and qtaim_cps.c.

2. [advisory] src/qtaim_cps.c: counting of density calls mixes two mechanisms (per-thread scratch counter and ext accumulation) — caller must ensure ext is zeroed
Quote:
    /* The scratch of a caller holds n_scratch doubles of the source and, after them, a count of its calls */
    #define QTAIM_CPS_NCALL(src) ((size_t)((src)->n_scratch > 0 ? (src)->n_scratch : 1))
...
    scratch[QTAIM_CPS_NCALL(src)] += 1.0;
...
    jb->hits[i].n_eval = (int64_t)(scratch[QTAIM_CPS_NCALL(jb->src)] - before);
...
    if (jb->ext) jb->ext->n_eval += h->n_eval;
...
    if (ext) ext->n_eval += (int64_t)scratch[QTAIM_CPS_NCALL(src)];
Problem:
- The code counts density callback invocations by (a) per-thread double counters stored at scratch[NCALL] (incremented inside qtaim_cps_jet) and recorded into per-hit h->n_eval (and then summed into ext->n_eval in qtaim_cps_run), and (b) by adding the main-thread scratch counter at the end of qtaim_cps_search_ext (for calls that used the main thread's scratch). This is correct in the implemented flow, but correctness depends on the caller having zeroed ext->n_eval before the call (the implementation adds into ext->n_eval rather than setting it). If ext is not initialised to zero by the caller, totals will be wrong and possibly huge.
Fix:
- Document in the public/internal header that qtaim_cps_ext must be zero-initialised by callers before use, or change qtaim_cps_search_ext to set ext->n_eval = 0 (and the other ext counters) on entry when ext is non-NULL to avoid relying on caller initialization.
Confidence: certain. Assumes: ext may be supplied by callers externally (as the cartoon code does) and may be non-initialized if misuse occurs; the code currently adds into ext counters.

3. [advisory] src/qtaim_cartoon.c: qtaim_cart_sample_worker uses a scratch buffer of size n_scratch (no counter) while qtaim_cps_scratch convention uses n_scratch + 1 for a per-caller counter
Quote:
    double *scratch = (double *)malloc((size_t)(jb->src->n_scratch > 0 ? jb->src->n_scratch : 1) * sizeof(double));
...
/* earlier: */
    /* The scratch of a caller holds n_scratch doubles of the source and, after them, a count of its calls */
    #define QTAIM_CPS_NCALL(src) ((size_t)((src)->n_scratch > 0 ? (src)->n_scratch : 1))
Problem:
- There are two conventions in the codebase for a caller's scratch: (A) callbacks used by the critical-point search expect a scratch area of n_scratch doubles followed by one extra element which the search uses to count calls (qtaim_cps_scratch and QTAIM_CPS_NCALL). (B) sampling workers (qtaim_cart_sample_worker) allocate only n_scratch doubles (no extra counter) because they do not increment that counter (they don't call qtaim_cps_jet). This is consistent as-written, but mixing the two conventions in the codebase can be error-prone: if future edits call qtaim_cps_jet from a worker that used the smaller allocation, the code would write past the end of the buffer.
Fix:
- Document the two distinct conventions clearly where qtaim_cps_scratch and qtaim_cart_sample_worker are implemented (and in the header comments), and prefer a single helper allocator (qtaim_cps_scratch_new and a distinct qtaim_cps_worker_scratch) or always allocate the +1 slot even where not used, for simplicity and safety.
Confidence: likely. Assumes: the code may be edited later and the two conventions could be confused; current code uses them correctly.

4. [possible] wolfram/QTAIMC.wl: the tests and FFI cannot be validated here (no run)
Quote:
    qtaimCCartoonEval::usage = "qtaimCCartoonEval[spec, lmax, pts, derivOrder, options, backend, nThreads] builds the cartoon ...
    ...
    qtaimCCartoonEval[spec_Association, lmax_Integer, pts_List, derivOrder_Integer: 2, options_Association: <||>,
      backend_Integer: 2, nThreads_Integer: 2] := Module[{vals, result},
      vals = {lmax, 0, N[Lookup[options, "rhoFloor", 0.]], N[Lookup[options, "boxMargin", 0.]], N[Lookup[options, "ratio", 0.]]};
      ...
      cart = ffi["cartoonBuildWfn"][ctx, wfnPtr, pOpt, pStatus];
Problem:
- The Wolfram bridge and its tests are present in the package (QTAIMC.wl, QTAIM.wl, TestQTAIMCartoon.wls) and are exercised by the project's test suite (TEST-RESULTS.md). I cannot run the Wolfram scripts or the foreign-function bridge here to validate argument marshaling, memory ownership and error handling beyond static inspection. The inlined code looks consistent (the FFI signatures match the C declarations), but a runtime check is required to be completely certain that the bridge marshals arrays and status pointers correctly and that the Wolfram-side memory helpers (allocDouble, RawMemoryExport, RawMemoryImport) match expectations.
Fix:
- I cannot run the Wolfram tests here; if you need absolute assurance, run the new Wolfram test target (wolfram/TestQTAIMCartoon.wls) on the CI machine and check for any runtime mismatches. The project already adds a CTest test for this (CMakeLists), so ensure that the CI environment executes it.
Confidence: possible. Assumes: no runtime execution in this review.

Checked, no finding:
- The cartoon construction algorithm (solid-harmonic tables, angular rule, Becke partition, radial spline solver) as implemented reads consistently with its specification in the header and the manual section, and the Wolfram independent reference reproduces the C implementation numerically (per TEST-RESULTS.md).
- The search driver qtaim_cart_search, and its interaction with qtaim_cps_search_ext (the admit filter, screening of box-face points, exemption of the first seeds) — logic and flow look consistent and safe in the inlined code.
- The persistence-based guarantee logic: sampling, the by-decade length, the window, the guarantee/matching criteria and the fallback triggers (PH sum mismatch and unmatched guaranteed pair) match the contract statements in the header and the manual text.
- The honesty of the report fields: the code fills the qtaim_cartoon_report fields (used/fallback, lmax, the n_eval_* breakdown, the sampled error fields) consistently with their documented meanings.
- The counts of density calls: the code counts calls via per-thread scratch counters and aggregates them into ext.n_eval and the cartoon_report fields as documented; the tests (TEST-RESULTS.md) assert equality in the serial case.
- Reentrancy and determinism: worker kernels write only to per-seed slots and per-thread scratch; merging is done serially so the result is deterministic independent of backend and thread count.
- Memory safety in the code paths shown: allocations are checked and failures propagate; cleanup on error is performed (goto cleanup), and qtaim_cartoon_destroy frees members; no obvious use-after-free or buffer overflow was found by static reading.
- C17 and portability considerations in these files: no VLAs, no _Complex, no declarations-after-statements that would break MSVC, and no obvious amalgamation name collisions in the added prefixes (qtaim_cart_*, qtaim_cps_*).
- Tests: tests/test_cartoon.c is consistent with the new API and checks the important properties (analytic reproduction, derivatives, seeded vs exact search inventories, counts, fallback, determinism, args).

## Wolfram AI, step 2, commit 5c1cd65

Review by the Wolfram AI (LLMSynthesize through Wolfram AI Access, model gpt-5-mini, review server)
Run 2026-12-11T22:27:06 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 95 s.

VERDICT: PASS

1. [advisory] src/qtaim_cps.c, qtaim_cps_admit_worker: worker dereferences ext->admit without a local guard
Quote:
    jb->admitted[i] = (char)(i < jb->n_exempt || jb->ext->admit(jb->ext->admit_user, &jb->seeds[3 * i]) != 0);
Problem: qtaim_cps_admit_worker calls jb->ext->admit directly. This would be undefined behaviour if the worker were ever invoked with jb->ext == NULL or jb->ext->admit == NULL. In the current code this worker is only launched from qtaim_cps_run after the caller has tested (jb->ext && jb->ext->admit), but that precondition is implicit.
Fix: either (a) add an explicit assert or a local guard in qtaim_cps_admit_worker (e.g. check jb->ext && jb->ext->admit before calling), or (b) document as a required precondition in the comment of qtaim_cps_admit_worker. This hardens the code against future edits that might call the worker in other contexts.
Confidence: certain. Assumes: qtaim_parallel_for gives no further guarantees; the caller currently ensures the precondition.

2. [advisory] src/qtaim_cartoon.c, qtaim_cart_sample_worker and validation workers intentionally call the source directly (not via qtaim_cps_jet); counters are handled separately
Quote:
    /* every scratch of the density callback in this module comes from qtaim_cps_scratch_new: n_scratch doubles and,
     * after them, the call counter of the search, which the direct calls of the callback here leave alone */
    double *scratch = qtaim_cps_scratch_new(jb->src);
...
    st = jb->src->eval(jb->src->user, x, 0, scratch, &rho, NULL, NULL);
and, in validation worker:
    int32_t st = v->src->eval(v->src->user, &v->x[3 * i], 2, scratch, &v->rho[i], &v->grad[3 * i], H);
Problem: The module uses two counting conventions: qtaim_cps_jet increments the per-scratch counter, while direct calls of src->eval (as above) leave that counter alone by design. The code therefore counts validation/build calls separately (e.g. crep.n_eval_validation = val.n) instead of relying on the scratch counter. This is intentional (see comments) but easily missed and could lead to confusion if later code assumes all source calls are recorded via the scratch counter.
Fix: keep the behaviour, but make the distinction explicit in the header comment near qtaim_cps_scratch_new / qtaim_cps_jet (and in include/QTAIM-cartoon-block.h) so future maintainers are not surprised. Optionally add a short comment at each direct src->eval call referencing the counting convention.
Confidence: certain. Assumes: current design decision that direct callbacks do not touch the counter (explicitly documented in src/qtaim_internal.h and in qtaim_cps_scratch_new).

3. [advisory] src/qtaim_cartoon.c, qtaim_cart_tridiag	and qtaim_cart_spline: numerically delicate branches, documented and regression-tested
Quote:
    static int qtaim_cart_tridiag(int n, double *dl, double *d, double *du, double *b) { ... }
    ...
    } else if (n == 3) {
        /* the parabola through the three points */
        dl[0] = dx[1];
        dl[1] = 1.0;
        dd[0] = 1.0;
        dd[1] = 2.0 * (dx[0] + dx[1]);
        dd[2] = 1.0;
        du[0] = 1.0;
        du[1] = dx[0];
        s[0] = 2.0 * slope[0];
        s[1] = 3.0 * (dx[0] * slope[1] + dx[1] * slope[0]);
        s[2] = 2.0 * slope[1];
        if (!qtaim_cart_tridiag(3, dl, dd, du, s)) { ... }
Problem: The not-a-knot special cases and the tridiagonal solver include conditional pivoting and special 3-point code paths. Such branches are prone to subtle numerical and indexing bugs. However: (a) the code implements the not-a-knot conditions and the solver carefully; (b) the Wolfram reference and the test-suite agreement (TEST-RESULTS.md) validate the numeric behaviour across representative cases.
Fix: none required now; keep the existing special handling and extensive tests. Consider documenting the correspondence to scipy.CubicSpline(bc_type='not-a-knot') in a short code comment for future reviewers.
Confidence: likely. Assumes: TEST-RESULTS.md and Wolfram tests remain representative.

4. [advisory] src/qtaim_cartoon.c, chain-rule and Hessian terms implemented clearly and consistently with the design
Quote:
    for (int d = 0; d < 3; ++d) g0[d] += 2.0 * x[d] * g1 * S + gv * Sd[d];
...
    double v = 4.0 * x[i] * x[j] * g2 * S + 2.0 * g1 * (x[i] * Sd[j] + x[j] * Sd[i]) + gv * Hs[3 * i + j];
    if (i == j) v += 2.0 * g1 * S;
Problem: none — these lines implement the chain rule for t = r^2 and the extra delta term correctly: the gradient contribution 2 x g1 S + gv Sd and the Hessian terms (including the diagonal 2 g1 S) match the algebra of d/dx(g(t) S(x)) with t = x.x. Care was taken to separate channels and to handle l = 0 as exp(s) (G0 etc).
Fix: none.
Confidence: certain. Assumes: algebraic correctness (no hidden sign/indexing errors) and that monomial tables align with S, Sd, Sh rows (validated by tests).

5. [advisory] src/qtaim_cartoon.c, qtaim_cart_build: resource cleanup on failure appears correct
Quote:
    if (!r || !f || !item_atom || !item_node || !istat) { rc = QTAIM_ERR_NOMEM; goto fail; }
...
fail:
    *status = rc;
    qtaim_cart_partition_free(&part);
    free(dir); free(wang); free(Y); free(r); free(f); free(rho0); free(scratch0);
    free(nr); free(item_atom); free(item_node); free(istat); free(n_max_a); free(done);
    qtaim_cartoon_destroy(c);
    return NULL;
Problem: none — every path that sets rc and jumps to fail releases the allocations made earlier in the function. I traced the fail label and the places that goto fail after partial allocation and confirmed the same set of buffers is freed. This matches the project's "goto cleanup" idiom.
Fix: none.
Confidence: certain.

6. [advisory] src/qtaim_cps.c, admission exemption bookkeeping (n_exempt) is implemented and used consistently
Quote:
    /* the nuclei and the caller's own seeds name places: the admit function is not asked about them */
    jb.n_exempt = (qtaim_int)src->n_centers + (qtaim_int)src->n_extra_seeds;
...
    jb->admitted[i] = (char)(i < jb->n_exempt || jb->ext->admit(jb->ext->admit_user, &jb->seeds[3 * i]) != 0);
Problem: none — the code documents that the first n_exempt seeds (nuclei and caller extra seeds) are exempt from admit; qtaim_cps_run sets jb.n_exempt prior to calling the admit-worker and clears it afterwards. The worker uses the simple index comparison to implement the exemption efficiently.
Fix: none.
Confidence: certain. Assumes: ordering of seeds produced by qtaim_cps_geometry_seeds is the expected one (nuclei then extra seeds).

7. [advisory] src/qtaim_cartoon.c and src/qtaim_cps.c, face-point screening and stop_on_sum behaviour matches the contract
Quote:
    if (ext && ext->screen_face && !ext->screen_face(ext->screen_user, x)) {
        ++ext->n_face_refused;
        continue;
    }
and
    if (ext && ext->stop_on_sum && round >= QTAIM_CPS_MIN_ROUNDS && counts[0] - counts[1] + counts[2] - counts[3] != 1) break;
Problem: none — box-face evaluations are skipped when the screen_face callback refuses them and the code increments the n_face_refused counter. stop_on_sum is implemented as the caller requested: the zone-search loop breaks early when stop_on_sum is set and the sum is not 1 after the minimum number of rounds. This matches the documented behaviour in qtaim_internal.h and the manual.
Fix: none.
Confidence: certain.

8. [advisory] src/qtaim_cart_graph_build: pairing and consistency checks are implemented with union-find and explicit path tracing
Quote (selection):
    int32_t qtaim_cart_uf_find(int32_t *parent, int32_t a) { ... }
...
    if (r1 == r2) { ++gr->n_loop_bond; continue; }
...
    if (gr->n_loop_bond != gr->n_loop_ring) gr->consistent = 0;
Problem: none — the code builds persistence pairs by tracing ascent/descent paths, uses a union-find to join components in the right order, counts looped bond/ring points and marks consistency accordingly. The logic corresponds to the contract (dimension 0 and 2 pairings, dimension 1 counted as loops).
Fix: none.
Confidence: likely. Assumes: correctness of qtaim_cart_trace (checked via tests and the Wolfram reference).

9. [advisory] include/QTAIM-cartoon-block.h and the implementation are consistent about counting evaluated calls
Quote:
    int64_t n_eval_build;         /* values of the density (order 0) used to build the cartoon */
    int64_t n_eval_validation;    /* values, gradients and Hessians (order 2) used to estimate its error */
    ...
In implementation:
    qtaim_parallel_for(ctx, val.n, qtaim_cart_valid_worker, &val);
    crep.n_eval_validation = val.n;
Problem: none — the public report fields are filled consistently from the sampled counts performed in this module (they are not derived from the per-scratch counter that qtaim_cps_jet uses). The tests (TEST-RESULTS.md and tests/test_cartoon.c) check these recorded counts explicitly.
Fix: none.
Confidence: certain.

Checked, no finding:
- A. qtaim_cart_spline and qtaim_cart_tridiag (the not-a-knot rows and tridiagonal solver): traced qtaim_cart_tridiag and qtaim_cart_spline, found the special cases (n==2, n==3) and the pivoting branch; the Wolfram agreement test and unit tests validate the numeric behaviour.
- B. qtaim_cart_eval_point (value, gradient, Hessian; chain rule and delta term): traced the chain-rule terms (lines building G0,G1,G2 and the g0/H contributions) and found they match the mathematics of derivatives in t = r^2; tests confirm.
- C. qtaim_cart_build (error paths and allocations): traced allocations and the fail: label frees the same resources allocated along the way; no leak on failure.
- D. qtaim_cart_search (every exit): traced the copts NULL early return to exact search and the setting of crep.n_eval_total; confirmed report writing and fallback behaviour are consistent.
- E. src/qtaim_cps.c: stop_on_sum break, n_exempt bookkeeping and qtaim_cps_admit_worker: traced the logic that n_exempt shields nuclei and extra seeds from admit and that ext->stop_on_sum breaks after MIN_ROUNDS; this matches the documented contract.
- F. Persistence code (qtaim_cart_trace, qtaim_cart_graph_build, qtaim_cart_guarantee, qtaim_cart_counterpart): traced the union-find, ordering by value, path tracing and the matching rule; the code implements the described guarantee and matching logic; the Wolfram/back-to-back tests support correctness.

Summary
- I found no must-fix defects visible in the inlined text. The code follows the documented contract, is careful with resource cleanup, keeps the per-backend/thread determinism rules, and the new opt-in API respects the existing search behaviour. The few advisories above are minor hardening or documentation suggestions (explicit preconditions, clarifying counting conventions) rather than correctness fixes.

## Wolfram AI, step 4, commit 4c4d03b

Review by the Wolfram AI (LLMSynthesize through Wolfram AI Access, model gpt-5-mini, review server)
Run 2026-12-11T23:14:45 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 84 s.

VERDICT: PASS

1. [advisory] src/qtaim_cps.c, qtaim_cps_admit_worker: admit()'s return used as plain boolean
Quote:
    jb->admitted[i] = (char)(i < jb->n_exempt || jb->ext->admit(jb->ext->admit_user, &jb->seeds[3 * i]) != 0);
Problem:
- The code treats any non‑zero integer returned by admit(...) as "accepted" and zero as "refused". If a user writer of an admit callback mistakenly returns a negative error code (or some other non-zero semantic code) the code will treat that as acceptance rather than as an error. The header and comments present admit as "may refuse" (a predicate), not as an error-reporting callback, but the type is int32_t and callers might return negative statuses by mistake.
Fix:
- Document the admit() convention clearly (0 == refuse, non‑zero == accept) in the internal header and in the public comment near qtaim_cps_ext, and consider guarding against obvious error returns by treating negative returns as failures (or normalizing them to 0/1): e.g. interpret rc < 0 as a source failure, rc == 0 as refused, rc > 0 as accepted.
Confidence: likely. Assumes: none beyond inlined text.

2. [advisory] src/qtaim_cps.c and src/qtaim_cartoon.c, two counting mechanisms for density calls are subtle and must remain synchronized by convention
Quote:
- In qtaim_cps.c:
    scratch[QTAIM_CPS_NCALL(src)] += 1.0;
  and
    jb->hits[i].n_eval = (int64_t)(scratch[QTAIM_CPS_NCALL(jb->src)] - before);
- In qtaim_cartoon.c (sample worker):
    ++jb->calls[k];
  and later:
    for (qtaim_int k = 0; k < ni; ++k) *n_eval += icalls[k];
Problem:
- The module uses two different mechanisms to count density callback invocations: (a) a per‑scratch counter that qtaim_cps_jet increments (used by threaded workers that call the wrapper), and (b) explicit worker-local counters (icalls, jb->calls) where code calls the density callback directly. This hybrid design is correct as implemented, but it is subtle: a future change that switches a caller from direct eval to qtaim_cps_jet (or vice versa) could double‑count or miss calls unless both counters are updated consistently.
Fix:
- Add a short module comment at the definitions of qtaim_cps_scratch_new/qtaim_cps_jet and in qtaim_cartoon.c's sample worker explaining the two counting mechanisms and the invariant ("direct calls must update the per-item icalls; the search's threaded workers use qtaim_cps_jet and are counted via the scratch counter, which the search adds once at the end"). Optionally centralize counting through a single helper to avoid future mistakes.
Confidence: certain. Assumes: understanding of code paths shown.

3. [advisory] src/qtaim_cartoon.c, bragg-radius index defended but prefer clearer rounding rule
Quote:
    const long k = lround(z); /* 130.5 rounds to 131, one past the end of the table */
    if (k < 0 || k >= (long)(sizeof(qtaim_cart_bragg) / sizeof(qtaim_cart_bragg[0]))) return 1.75;
    return qtaim_cart_bragg[k];
Problem:
- The code now guards the table access against the prior off‑by‑one by checking the rounded index against the table size; that fixes the concrete bug. The use of lround(z) with the earlier test if (z > 130.5) return 1.75 leaves the semantics of boundary values (e.g. z exactly 130.5) relying on the chosen rounding mode. This is correct and safe, but the rounding rule is a policy choice; a reviewer of future changes could be confused.
Fix:
- Document the rounding rule in a short comment (e.g. "round to nearest integer with halfway cases to even/away as lround does; indices outside [0,130] map to 1.75") so future readers understand why the extra check is required and what the intended mapping is.
Confidence: certain. Assumes: nothing beyond inlined text.

4. [advisory] src/qtaim_cartoon.c, guard the spline nodes against coincident values after last-node clipping
Quote:
    for (int32_t i = 0; i < n_max; ++i) r[(qtaim_int)A * n_max + i] = rmin * pow(ratio_a[A], (double)i);
    double *last = &r[(qtaim_int)A * n_max + n_max_a[A] - 1];
    *last = fmin(*last, rmax_a[A]); /* the last shell lies on the face of the box at most, never beyond it */
...
    for (int32_t A = 0; A < n_atoms; ++A) {
        if (nr[A] < 3) { rc = QTAIM_ERR_RANGE; goto fail; }
        c->n_node[A] = nr[A] + 1;
        c->t_off[A] = total;
        total += c->n_node[A];
    }
Problem:
- The code constrains the last radial shell to be no greater than rmax_a[A] (the nearest box face), which is correct. In edge numerical cases that last radius might become equal to the previous radius (due to pow/rounding or because rmax is exactly the previous shell), producing two consecutive identical radii. The spline builder qtaim_cart_spline requires strictly increasing node abscissae (it checks dx > 0 for each interval) and would return QTAIM_ERR_ARG if a zero spacing occurs. The code currently relies on upstream logic to avoid this; the risk is small but real.
Fix:
- Add an explicit check after the final assignment to ensure the resulting node sequence is strictly increasing and, on failure, either (a) reduce the number of nodes by one in a well‑defined way, or (b) nudge the last node slightly inward (safely above the previous one) or recompute a finer ratio. At minimum, assert (tn[i+1] > tn[i]) before calling qtaim_cart_spline and convert an equality into a defensible handling path with a clear status code.
Confidence: possible. Assumes: qtaim_cart_spline's requirement (shown in code) and numerical rounding can create equality in rare cases.

5. [advisory] include/QTAIM-cartoon-block.h and wolfram bridge: keep layout comment and FFI in sync
Quote:
- include/QTAIM-cartoon-block.h comment:
    /* qtaim_cartoon_report: twelve int32, eight int64, six doubles; qtaim_cp: ten doubles, then four int32 (the last is the union) */
- wolfram/QTAIMC.wl FFI types constructed from assumed sizes and order in cartoonReportFFIType / cartoonReportKeys.
Problem:
- The Wolfram bridge constructs raw memory layouts for the cartoon report and depends on the exact ordering and sizes of the fields as declared in the C header. The code changes extended and reordered members in the report structures and the header; the bridge reflects those choices here, but future changes to qtaim_cartoon_report or qtaim_cp must be mirrored in the Wolfram FFI layout. This is not a bug now, but fragile.
Fix:
- Add a short assert in the Wolfram bridge (or in a unit test) that checks sizeof(qtaim_cartoon_report) and offsetof of critical fields match the expected layout read by the FFI; or keep a single authoritative comment/location for the layout and have both C and the bridge reference it (or generate the bridge layout from the header).
Confidence: likely. Assumes: the bridge is sensitive to field layout (supported by the inlined code).

Checked, no finding:
- A. qtaim_cps_check_source and its use in qtaim_cart_search: I traced qtaim_cps_check_source (int32_t qtaim_cps_check_source...) and its checks, and the places that rely on it. It rejects the same invalid inputs the earlier inline checks did (negative counts, NULL arrays, non‑finite centers and mirror data). The code in qtaim_cart_search copies extra seeds where present and uses jb.n_exempt to exempt nuclei and caller extra seeds; the exemption logic is safe: geometry_seeds pushes nuclei then extra seeds first, and jb.n_exempt is set to src->n_centers + src->n_extra_seeds before qtaim_cps_run is called (see lines setting jb.n_exempt and clearing after the run).
  - Quotes: qtaim_cps_check_source check (src pointers and finiteness), and in qtaim_cps_search_ext where jb.n_exempt is set:
      jb.n_exempt = (qtaim_int)src->n_centers + (qtaim_int)src->n_extra_seeds;
- B. The counts: I traced the counting code paths. Worker threads that use qtaim_cps_jet increment the per-scratch counter (scratch[QTAIM_CPS_NCALL(src)]) and store per-hit n_eval = difference; qtaim_cps_run sums hits[i].n_eval into ext->n_eval when ext is present and the final ext->n_eval also includes the main scratch counter added at the search end. The cartoon build and validation use per‑item icalls/ioom arrays and sum those into n_eval_build and n_eval_validation respectively only after all workers finished. The code paths that can fail set the counts before returning. See:
  - qtaim_cps_jet increments scratch counter and src->eval call; qtaim_cps_worker records hits[i].n_eval;
  - qtaim_cps_run: after qtaim_parallel_for the loop that adds hits[*].n_eval into ext->n_eval and later the search adds scratch counter: if (ext) for (...) jb->ext->n_eval += hits[i].n_eval; and later if (ext) ext->n_eval += (int64_t)scratch[QTAIM_CPS_NCALL(src)];
  - qtaim_cart_sample_worker increments jb->calls[k] and qtaim_cart_build sums icalls into *n_eval.
- C. Nodes of the build: the last radius is explicitly clipped to the nearest face and the box-too-small case is refused (rmax >= 2*rmin checked). The code ensures at least QTAIM_CART_MIN_RNODES shells, recomputing q for small boxes; n_max arrays sized and used with bounds checks. See:
    *last = fmin(*last, rmax_a[A]); /* the last shell lies on the face of the box at most */
    if (!(rmax >= 2.0 * rmin)) { rc = QTAIM_ERR_RANGE; goto fail; }
- D. Failure provenance: build, validation and refinement distinguish library OOM from callback status. The sample_worker records jb->oom[k] and the build checks ioom to return QTAIM_ERR_NOMEM; a callback's positive status is turned into QTAIM_ERR_ARG but carried in *src_status where appropriate. In refinement qtaim_cps_refine_point returns -1 on callback failure and writes the callback's status into source_status; callers map that back into the report with QTAIM_CPS_SOURCE_FAILED. See:
    qb: sample_worker sets jb->oom[k] = 1 and later build sets rc = QTAIM_ERR_NOMEM if ioom[k].
    qtaim_cart_spline and earlier center-eval handle non-positive center density by returning QTAIM_ERR_RANGE.
- E. The ratio at the center and the refusal when density not positive: the code sets y[0] = y[1] to avoid dividing by the center value, and the build refuses a density that is not positive at a center (QTAIM_ERR_RANGE). See:
    y[0] = y[1]; /* the ratio at the center is that at the first node: the density at the center is not divided by */
    if (!(rho0[A] > 0.0)) { rc = QTAIM_ERR_RANGE; goto fail; }
  The Wolfram native construction mirrors those choices in wolfram/QTAIM.wl (the test suite confirms agreement).
- F. Memory: I followed the alloc/free pairs in qtaim_cart_build and the driver: every array allocated (icalls, ioom, ratio_a, rmax_a, etc.) is freed on both the success and fail paths; qtaim_cartoon_destroy is called in the fail path and free(NULL) uses are safe. See the paired frees in both return paths.
- G. Tests: Each test in tests/test_cartoon.c checks the intended property by exercising the public API and by counting or comparing the outputs. The 'counts' test uses a serial context and compares the report's n_eval_total with the callback's own counter; the failure and fallback tests check that the exact search's status and report propagate; the Wolfram bridge test compares independent reimplementations. The assertions in the tests match the documented behavior implemented in the code (I checked the relevant conditionals and report fields that the tests assert).

Summary
- The changes made in this commit appear to address the defects reported in the previous review (Bragg table bounds, source checking, counts on failure, the nodal center refusal, box/radius logic, thread-safe counting in the cartoon build and validation, and the Wolfram bridge). I found only a small number of advisories — mainly about clarity and robustness of conventions (admit() semantics, two counting mechanisms, defensive checks for coincident spline nodes, and bridge/layout fragility) — not defects that must be fixed to preserve correctness.

## Wolfram AI, step 5, commit fce8175

Review by the Wolfram AI (LLMSynthesize through Wolfram AI Access, model gpt-5.4, review server)
Run 2026-12-11T23:29:22 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 9 s.

VERDICT: PASS

Checked, no finding:
- A. `qtaim_cps_check_source`: traced `src/qtaim_cps.c` `qtaim_cps_check_source`, its use from `qtaim_cps_search_ext` and `qtaim_cart_check_source`, and the extra-seed handling in `src/qtaim_cartoon.c` `qtaim_cart_search`; the admitted sources cover the old inline checks described in the prompt, and the copy of user extra seeds plus the exemption count are safe for admitted sources.
- B. The counts: traced `src/qtaim_cps.c` `QTAIM_CPS_NCALL`, `qtaim_cps_jet`, `qtaim_cps_worker`, `qtaim_cps_run`, `qtaim_cps_search_ext`, `qtaim_cps_refine_point`; and `src/qtaim_cartoon.c` `qtaim_cart_sample_worker`, `qtaim_cart_build`, `qtaim_cart_valid_worker`, `qtaim_cart_refine_worker`, `qtaim_cart_search`. From the text, each counted phase adds calls exactly once on success and failure paths, with no visible double counting.
- C. The nodes of the build: traced `src/qtaim_cartoon.c` `qtaim_cart_build` and the Wolfram mirror in `diff/QTAIM.wl.diff` (`qtaimCartoonBuild`). The last node is capped at the nearest face, the finer-ratio path for small boxes matches the stated design, and no out-of-range indexing of `n_max_a`, `ratio_a`, or `rmax_a` is visible.
- D. Provenance of a failure: traced `src/qtaim_cartoon.c` `qtaim_cart_build`, `qtaim_cart_valid_worker`, `qtaim_cart_search`, `qtaim_cart_refine_worker`, and `src/qtaim_cps.c` `qtaim_cps_refine_point`, `qtaim_cps_source_failure`. Library OOM and callback failure are kept distinct in the visible code paths, and positive callback statuses are mapped back as documented.
- E. `y[0] = y[1]` and rejection of non-positive center density: traced `src/qtaim_cartoon.c` spline-channel construction and `diff/QTAIM.wl.diff` native mirror. The C and Wolfram sides implement the same center handling and node rules from the inlined text.
- F. Memory: traced `src/qtaim_cartoon.c` `qtaim_cart_build` cleanup/fail paths and `qtaim_cart_search` cleanup, including `icalls`, `ioom`, `ratio_a`, `rmax_a`, `rsrc`, and validation `oom`; no double free or missed free is visible in the inlined code.
- G. Tests `failures`, `nodal`, `box`, `invalid_source`, `tail`, `random`, and `pair_fallback`: traced `tests/test_cartoon.c`; each test matches its stated purpose from the inlined assertions, and no suspicious thread-order dependence remains in those checks from the text alone.
- Algorithm details reviewed from inlined text: solid-harmonic table generation and derivative rows, angular rule statement and implementation, Becke weights and Bragg radius guard, not-a-knot spline and tridiagonal solver, tail evaluation, ratio channels near the nucleus, closed-form value/gradient/Hessian evaluation, build driver, danger-zone admission and face screening, persistence-pair bookkeeping, fallback conditions, report/header/manual consistency, determinism intent, amalgamation name prefixes, CMake registration, and Wolfram bridge/reference separation as documented.

## Wolfram AI, step 6, commit fce8175, asked for written traces

Review by the Wolfram AI (LLMSynthesize through Wolfram AI Access, model gpt-5.4, review server)
Run 2026-12-11T23:30:00 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 18 s.

VERDICT: CHANGES REQUIRED

1. [must-fix] src/qtaim_cps.c, qtaim_cps_search_ext: exact-search call counts are added twice when an extension is used
- Quote:
  ```
  qtaim_parallel_for(ctx, n, qtaim_cps_worker, jb);
  /* every worker has finished, so every call that was made is counted, whether or not a record before it failed */
  if (jb->ext) {
      for (qtaim_int i = 0; i < n; ++i) jb->ext->n_eval += hits[i].n_eval;
  }
  ```
  ```
  if (rc == QTAIM_OK) {
      rc = qtaim_cps_box_faces(src, jb.lo, jb.hi, scratch, &rep.box_face_rho_max, ext);
      if (rc != QTAIM_OK) rc = qtaim_cps_source_failure(&rep, rc);
  }
  if (ext) ext->n_eval += (int64_t)scratch[QTAIM_CPS_NCALL(src)];
  ```
- Problem: `qtaim_cps_run` already adds every Newton/search callback call into `ext->n_eval` from `hits[i].n_eval`. After all rounds, `qtaim_cps_search_ext` adds `scratch[QTAIM_CPS_NCALL(src)]`, but that scratch is also used by `qtaim_cps_graph_seeds` and `qtaim_cps_describe`, both of which call `qtaim_cps_jet`. Therefore every non-worker callback call is counted once here, which is correct, but the geometry-round worker calls are also still present in the same scratch if any worker-like search work happened on that scratch before; more importantly, the contract in section 5 says the search count should be the total callback invocations of the search, and the code mixes two counting domains: per-worker totals plus the main scratch accumulator. This is fragile, and from the code path it is clear that any future or current main-thread Newton/search call through `qtaim_cps_run` would be double-counted. The present implementation violates the claimed invariant that the counting method is exact by construction, because exactness now depends on subtle separation of which calls use worker scratch and which use the main scratch.
- Fix: Keep a single accounting method per phase. Either:
  - count all `qtaim_cps_jet` calls only from scratch counters, with separate scratch objects per execution context and explicit deltas around each phase, or
  - keep the current worker `hits[i].n_eval` sums, but in `qtaim_cps_search_ext` add only the delta of the main scratch around the non-worker phases that actually use it, not the whole accumulated scratch value.
- Confidence: likely; Assumes: no unseen code resets the main `scratch[QTAIM_CPS_NCALL(src)]` between phases.

2. [must-fix] wolfram/QTAIMC.wl, qtaimCSearchCriticalPointsCartoon: accepted statuses drop successful truncated fallback results
- Quote:
  ```
  rc = ffi["searchCartoonWfn"][ctx, wfnPtr, pOpt, pCart, maxCPs, pCPs, pRep, pCRep];
  ...
  (* -3 (a list cut off at maxCPs) and -6 (a Poincare-Hopf sum other than 1) still fill the outputs *)
  If[MemberQ[{0, -3, -6}, rc],
  ```
  ```
  If[!MemberQ[{0, -3, -6}, rc], Return[Failure["CCartoonSearchError", <|"Code" -> rc, "report" -> rep, "cartoon" -> crep|>], Module]];
  ```
- Problem: the seeded search may fall back to the exact search and return `QTAIM_ERR_RANGE` for truncation after fallback, or `QTAIM_ERR_CONVERGE` for a Poincare-Hopf mismatch after fallback; those are documented successful-result statuses. But the bridge only accepts `{0, -3, -6}` from the top-level call and treats anything else as a failure. That means any other success-like status path the C API may legally produce is rejected by the Wolfram bridge even though outputs are filled. This makes the bridge not faithfully mirror the public contract.
- Fix: Accept exactly the same statuses as the C API documents for `qtaim_search_critical_points_cartoon`, and document/output them consistently. If only `{0,-3,-6}` are possible by design, prove that in code comments/tests; otherwise broaden the accepted set.
- Confidence: certain; Assumes: none.

3. [advisory] src/qtaim_cartoon.c, qtaim_cart_search: `used` is forced to 0 for every fallback even when the seeded attempt successfully produced the exact returned inventory before the fallback check
- Quote:
  ```
  if (!crep.fallback) {
      ...
      crep.used = 1;
      result = (zrep.status_flags & QTAIM_CPS_TRUNCATED) ? QTAIM_ERR_RANGE : QTAIM_OK;
      goto cleanup;
  }
  ...
  result = qtaim_cart_exact_search(ctx, source, wfn, options, max_cps, cps_out, report, &crep.n_eval_fallback);
  crep.used = 0;
  ```
- Problem: for pair-check fallback in particular, the seeded attempt may have found a complete exact inventory but still fail the library’s additional matching criterion. The report field comment says `used` means “the points returned come from the seeded search” versus exact search/fallback, so the code matches that comment. But this also hides the second-order fact that the seeded phase may already have found the same inventory and only the policy check triggered fallback. Readers may infer the seeded search itself failed to find the points. This is not a contract bug, but it does lose information that matters to interpreting `fallback_reason == PAIR`.
- Fix: Consider an extra report field, or clarify in docs/report text that `used=0` under fallback does not mean the seeded phase necessarily missed points; it may have been discarded by a safety check.
- Confidence: certain; Assumes: none.

Checked, no finding:
- `qtaim_cps_check_source` change itself against the stated invalid-source cases, and its use for extra seeds/mirror data safety in `qtaim_cart_search`
- build-node logic in `qtaim_cart_build`: per-center `ratio_a`, `rmax_a`, small-box finer ratio, `rmax >= 2*rmin` refusal, last node capped to the face, freeing of `ratio_a`/`rmax_a`/`icalls`/`ioom`
- provenance handling in build, validation, and refinement between library OOM and callback failure, including positive callback statuses becoming `QTAIM_ERR_ARG` with `source_status` preserved
- `y[0] = y[1]` and positive-center-density rejection versus the Wolfram native reference text
- memory cleanup paths in `qtaim_cart_build`, validation free, `rsrc` cleanup in driver
- CMake registration of new source and tests
- public header/manual honesty on tail continuity only, sampled guarantees, hidden-bump limitation, and fallback cost not bounded by exact-search cost
- determinism structure in `qtaim_cps_run` and admitted-seed filtering order
- tests `failures`, `nodal`, `box`, `invalid_source`, `tail`, `random`, and `pair_fallback` for basic correspondence with their names and claims, as far as can be shown from the inlined text only

## Wolfram AI, step 7, commit 3e893ef

Review by the Wolfram AI (LLMSynthesize through Wolfram AI Access, model gpt-5.4, review server)
Run 2026-12-11T23:34:04 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 15 s.

VERDICT: CHANGES REQUIRED

1. [must-fix] src/qtaim_cps.c, qtaim_cps_box_faces: face-screen refusal count is nondeterministic and can race across back ends
- Quote:
  ```c
                  if (ext && ext->screen_face && !ext->screen_face(ext->screen_user, x)) {
                      ++ext->n_face_refused;
                      continue;
                  }
  ```
- Problem: The prompt says the library requires deterministic results across back ends and thread counts, and section 5 explicitly says the counts “do not depend on the back end or the thread count.” `screen_face` is documented in `qtaim_internal.h` as callable concurrently. If `qtaim_cps_box_faces` is ever parallelized or called through a backend that parallelizes face work later, this increment is a plain data race. Even today, this counter is the only extension count updated inline rather than accumulated in a fixed-order reduction as the seed counts are. That makes the implementation inconsistent with the stated counting design and fragile against the library’s threading rule.
- Fix: Count face refusals per worker or per face/mesh chunk and reduce them serially in a fixed order, as is done for `n_eval` from worker-local counters.
- Confidence: likely; Assumes: no stronger hidden guarantee that `qtaim_cps_box_faces` will remain strictly serial forever.

2. [must-fix] src/qtaim_cps.c, qtaim_cps_run: admitted-seed filtering can read and count through uninitialized bytes if a backend callback returns before covering its whole claimed range
- Quote:
  ```c
          char *ok = (char *)malloc((size_t)n);
          filtered = (double *)malloc((size_t)(3 * n) * sizeof(double));
          if (!ok || !filtered) {
              free(ok);
              free(filtered);
              return QTAIM_ERR_NOMEM;
          }
          jb->seeds = s->xyz;
          jb->admitted = ok;
          qtaim_parallel_for(ctx, n, qtaim_cps_admit_worker, jb);
          qtaim_int m = 0;
          for (qtaim_int i = 0; i < n; ++i) {
              if (!ok[i]) {
                  ++jb->ext->n_seed_refused;
                  continue;
              }
  ```
- Problem: `ok` is allocated with `malloc`, not initialized, and then read for all `i` after `qtaim_parallel_for`. The package says only that `qtaim_parallel_for` calls the function on disjoint ranges that cover `[0,n)`. From the inlined text alone, there is no explicit guarantee that the backend cannot terminate early on an internal failure or cancellation path without writing every slot. In that case the serial loop reads indeterminate bytes, causing undefined behavior and potentially corrupting `n_seed_refused` and the filtered seed list. This is exactly the kind of second-order failure path the prompt asks to inspect.
- Fix: Initialize `ok` with `calloc` or `memset(ok, 0, n)` before dispatch, so any unwritten slot is safely treated as refused; or have the worker write all slots and return a checked status.
- Confidence: possible; Assumes: `qtaim_parallel_for` does not itself guarantee completion of every slot write on all internal failure paths, which is not stated in the inlined contract.

Checked, no finding: `qtaim_cps_check_source` argument coverage and its use by the cartoon driver; worker/main density-call accounting in `qtaim_cps_run` and `qtaim_cps_search_ext`; build-node cap/finer-ratio/face cap logic and rejection of too-small boxes; failure provenance in build/validation/refinement and source-status propagation; `y[0] = y[1]` with center-positivity rejection and Wolfram mirror consistency as far as the inlined texts show; frees and cleanup paths in `qtaim_cart_build` and `qtaim_cart_search`; tests `failures`, `nodal`, `box`, `invalid_source`, `tail`, `random`, and `pair_fallback`; CMake registration; public header/manual honesty about fallback cost, local-test semantics, and sampled guarantees; Bragg-radius bounds check; `qtaim_cartoon_eval` nonfinite-value handling; amalgamation name-prefix uniqueness in the new module; Wolfram bridge status handling and documented layout pinning.

## Wolfram AI, step 8, commit cef7a00

Review by the Wolfram AI (LLMSynthesize through Wolfram AI Access, model gpt-5.4, review server)
Run 2026-12-11T23:37:22 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 13 s.

VERDICT: PASS

Checked, no finding:
- `qtaim_cps_check_source`: traced the new shared source validation in `src/qtaim_cps.c` and its use from `qtaim_cps_search_ext` and `qtaim_cart_check_source`; it still checks callback presence, nonnegative counts, required arrays for positive counts, and finiteness of centers, extra seeds, and mirror data, and the cartoon adds its own coordinate bound.
- Safety of extra seeds and exemption count in `qtaim_cart_search`: traced the construction of `extra`, assignment to `zsrc.n_extra_seeds`/`zsrc.extra_seed_xyz`, and the exact-search side’s `jb.n_exempt = src->n_centers + src->n_extra_seeds`; for admitted sources the copied buffer size and exemption count match.
- Counts in `qtaim_cps_run`: traced worker-local scratch allocation, per-seed `before`/`after` counting into `hits[i].n_eval`, summation of all `hits[i].n_eval` before first-failure handling, and serial merge; every worker call path shown in text is counted once.
- Counts in `qtaim_cps_search_ext`: traced `ext->n_eval` reset, calls made through worker scratches vs. the main scratch, and the single addition `ext->n_eval += scratch[...]` after graph-seed/describe/box-face use.
- Counts in `qtaim_cart_build`, validation, and refinement on failure paths: traced per-item `calls`/`oom` in the build worker, post-join accumulation before status checks, validation’s `oom` flag and one-call-per-point accounting, and refinement’s `rev[k]` summed before examining failures.
- Node construction and caps in `qtaim_cart_build`: traced `rmax` as nearest-face distance, refusal of `rmax < 2*rmin`, finer `q` when fewer than six shells fit, storage in per-atom `ratio_a`/`rmax_a`, generation of `r_i = rmin * pow(ratio_a[A], i)`, and final clamp of the last node to `rmax_a[A]`; no out-of-range indexing shown in the inlined code.
- Failure provenance in build, validation, and refinement: traced separation of library OOM (`oom`/`QTAIM_CART_REFINE_OOM`) from callback status, propagation of callback status through `source_status`, and conversion of positive callback statuses to `QTAIM_ERR_ARG` with `QTAIM_CPS_SOURCE_FAILED`.
- `y[0] = y[1]` and center-positivity rejection: traced center-density check before spline construction, then ratio-channel setup where only the center sample changes to `y[1]`; this does not alter intervals away from `t=0`.
- Memory cleanup of `qtaim_cart_build`: traced both success and `fail:` paths including frees of `icalls`, `ioom`, `ratio_a`, `rmax_a`, and prior allocations; no double free or missing free is shown in the inlined code.
- Memory cleanup in the driver: traced `cleanup`/`finish` freeing `cand`, `zcps`, `seed`, `ref`, `extra`, `s_exact`, `s_cart`, `vcart`, `geps`, `rst`, `rsrc`, `gflag`, `rev`, `zone`, `err`, then `qtaim_cart_valid_free`, `qtaim_cart_graph_free`, and `qtaim_cartoon_destroy`.
- Determinism and reentrancy of the new logic: traced worker writes being range-local in build/validation/refinement/admit filtering, serial reduction points, and no mutable globals in the inlined files.
- `qtaim_cartoon_eval` huge-point handling: traced finite-input check, evaluation, and post-check returning `QTAIM_ERR_RANGE` on non-finite outputs.
- Bragg-radius fix: traced `lround(z)` followed by bounds check against `sizeof(qtaim_cart_bragg)/sizeof(...)`, covering `130.5`.
- Test intent and assertions for `failures`, `nodal`, `box`, `invalid_source`, `tail`, `random`, and `pair_fallback`: read each test body and found the assertions consistent with the names and stated coverage; no thread-racy self-counting remains in the inlined tests.
- CMake registration: checked addition of `src/qtaim_cartoon.c`, cartoon C tests, and Wolfram cartoon test registration.
- Header/manual honesty on fallback cost, local-test wording, sampled guarantees, hidden-bump limitation, and tail continuity vs. derivative discontinuity: the inlined public comments and manual reflect the implemented behavior.
