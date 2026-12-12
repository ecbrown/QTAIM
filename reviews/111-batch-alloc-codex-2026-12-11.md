# Report of a worker that cannot allocate its scratch, in the batch evaluators: review by Codex, 2026-12-11 (ended on its quota)

Reviewer: Codex (gpt-6-astra, effort ultra), run with write access in a scratch copy of the branch merge-item0 (a detached git
worktree at 4d849a8; removed afterward), on the code that the Wolfram AI had passed at its second round
(`reviews/111-batch-alloc-wolfram-ai-2026-12-11.md`). The review did not finish: Codex's usage limit ended while it waited for
the last long tests, and the run exited with "try again at Dec 18th, 2026 10:23 PM" before it wrote its verdict. There is no
verdict and no report. What there is is the commentary that Codex wrote while it worked, taken from the log of the run (below),
and one finding in it.

What the commentary says Codex did and found: it built the tree and ran the requested ten tests of the regular build (all
passed; the two H2CO zero-flux tests took about 25 minutes) and the standard zero-ODE tests under AddressSanitizer and
UndefinedBehaviorSanitizer (passed; the two H2CO ones were still running); it found the outputs of the evaluators on a
successful call byte-identical to those of the parent revision on all four backends, and byte-identical for the optional
output of the IQA pair density; its probes of failures in the middle of a multi-chunk run, of an allocator that fails
for the array of marks, and of the four flux-sum paths gave `QTAIM_ERR_NOMEM` with every output left as it was, no leaked
library allocation and no sanitizer report; and the two mutations that remove the marking of failed points made the test fail. It
found one defect: "the IAS solver can ignore a failed Jacobian refresh, continue with stale data, and return QTAIM_OK" (a MEDIUM
finding, by its own words, "an accepted IAS step can keep the previous residual and Jacobian after the density batch reports an
allocation failure").

Disposition: accepted, reproduced and repaired in commit 35588c6. On the H2+ model of the zero-ODE test the solver makes 16
requests for scratch; with the K-th refused it returned QTAIM_ERR_CONVERGE for K = 1 and 2, QTAIM_OK for K = 3 to 12 (a failed
trial evaluation was taken for a step to reject, and a failed refresh of the Jacobian was ignored), and QTAIM_ERR_NOMEM for
K = 13 to 16 (the flux sums, which commit 6bf321f had repaired). The solver now returns the status of the evaluator at all four
sites, and `tests/test_batch_alloc.c` refuses each of the 16 requests in turn and expects `QTAIM_ERR_NOMEM`; with each of the four
repairs taken back alone the test fails at the request that it covers (1, 2, 3 and 12). The Wolfram AI saw the first two rounds
before this finding was known, and reviewed the repair at its round 3 (`reviews/111-batch-alloc-wolfram-ai-2026-12-11.md`).
The fault is of the kind that the first round of the Wolfram AI had listed as not checked: other callers that ignore the
status. Its caller search was limited to the excerpt that it was given; the author's search then found only
`src/qtaim_zero_ode.c` in the library, and had looked at its two flux sums and not at the evaluation inside the collocation.

What was not checked, because the review ended: the verdict on the extract as a whole, the thread-safety of two threads that
call one evaluator with one context, the 32-bit conversions, the H2CO sanitizer runs, and whatever else Codex had on its list.

## What Codex wrote while it worked (the commentary of the log, in order)

```
I’ll read the repository rules and review context, then build the code and run the requested tests. I’ll also check allocation failures and compare successful outputs with the parent revision, without changing tracked files.

The main build is nearly complete. The new failure path marks points before writing any outputs, and the custom-executor contract now requires disjoint ranges and completion before return. I’m checking those guarantees with concurrent calls and a failure in the middle of a multi-chunk run.

The loader, basis, header, batch-allocation, and standard zero-ODE tests have passed. The two larger zero-ODE cases are still running. The caller audit found an earlier IAS call that ignores a density-evaluator failure; I’m testing whether it can still return success.

Successful outputs match the parent revision byte for byte across all four backends. The allocation probe also confirmed a remaining caller defect: the IAS solver can ignore a failed Jacobian refresh, continue with stale data, and return QTAIM_OK. The four newly guarded flux-call failures return QTAIM_ERR_NOMEM cleanly under ASan/UBSan.

The multi-chunk probes passed: failed points kept every sentinel value, and successful points matched the reference bit for bit. Both mutations that remove failure marking made the regression test fail. The larger zero-ODE tests and sanitizer suite are still running.

Forcing allocation of the failure-byte array to fail also returned QTAIM_ERR_NOMEM with all outputs untouched. The audit has one actionable finding so far: the ignored IAS Jacobian-refresh failure. The remaining work is to finish the requested long-running tests and check cleanup accounting.

Allocation tracking found no leaked library allocations in any of the four new flux-error paths. ASan/UBSan reported no invalid access or undefined behavior in those probes. The larger numerical tests are still running without a reported failure.

The standard zero-ODE tests have now passed under ASan/UBSan as well, in both modular and amalgamated builds. The remaining tests are the H₂CO comparisons against critic2 in the regular and sanitizer builds.

The H₂CO tests are still running and have reported no failures. The review’s substantive checks are complete; the final verdict will include the reproduced IAS error-propagation defect.

The larger tests remain in progress. I’m finishing the parent-revision comparison for the optional IQA output, using a handle with available pair density; the earlier comparison covered the other density and Maxwell outputs.

The optional IQA output also matches the parent revision byte for byte. All code inspection and focused probes are complete. Only the four H₂CO test runs remain unfinished.

The H₂CO tests continue without new output or reported failures. I’m waiting for them to finish, as requested. Tracked files remain unchanged.

The regular H₂CO tests have run for about 17 minutes; the sanitizer versions are also still active. Neither has reported an error. The focused allocation-failure and cleanup checks have all completed.

No new test results yet. The review still has one MEDIUM finding: an accepted IAS step can keep the previous residual and Jacobian after the density batch reports an allocation failure.

The regular H₂CO pair is still running after roughly 19 minutes, so the sanitizer pair may take substantially longer. I’ll keep both runs active and wait for their results; no additional tests or source changes are needed.

All 10 requested regular-build tests passed. The H₂CO pair took about 25 minutes. The standard zero-ODE sanitizer tests and all targeted error-path probes have passed; only the two H₂CO sanitizer tests remain active.
```
