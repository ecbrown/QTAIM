# hp-adaptive integrator and toy (dev-1.8.0-int 7e63e75 and the round-2 commit, toy 08fe79e): review by Codex (gpt-6-luna, max effort), 2026-12-05

Reviewer: Codex run in a sandboxed scratch copy (workspace-write, no network); it built both libraries, ran the suites and
its own adversarial programs, including under AddressSanitizer and UndefinedBehaviorSanitizer. Before it: two static
Gemini reviews (reviews/180-integrator-gemini-2026-12-05.md and a second one), both FAIL, whose findings main fixed
(round 1 and round 2) and tested. Verdict of this review: PASS. Documented limits (maintainer): rounding of error
estimates far from the coordinate origin (the library port recentres each atom).

## Codex's report, as received
## Verdict: PASS

No release blocking finding reproduced in the changed code.

### Checks

- Release builds succeeded for `dev/toylc` and `dev/integrator`. CTest passed **10/10** toy tests and **3/3** integrator tests. Standalone `test_qti_far` passed **14/14** checks.
- For the Gaussian model, the critical value from the stated surface equation is `εcrit = 3.36962469772×10⁻⁴`. Responses succeeded just below it. Just above it, default options returned `QTI_ESURFACE`; with relaxed response tolerances, the closest above-threshold sample returned `QTI_EUNRESOLVED`—still a refusal. No sampled valid response below the threshold was refused.
- Both integration rebind variants and both response rebind variants returned `QTI_EINVAL`. Huge/non-finite options were rejected across domain creation, integration, and response. `n_prim = 129` was refused before indexing, and a NaN azimuth returned `QTI_EINVAL`.
- The diffuse Slater comparison stayed covered at the tested radii and targets: the worst true-error/estimate ratio was about **0.50**. At radius 650 the default response was unresolved; the looser targets and radius 750 returned `QTI_OK` with errors below their estimates.
- The custom adversarial probe passed under AddressSanitizer and UndefinedBehaviorSanitizer with leak detection disabled. LeakSanitizer itself exited because it does not work under this runner’s ptrace setup.

Relevant checks are in [qti_response.c](/home/ecbrown/.claude/jobs/734d3d4a/tmp/int-codex/dev/integrator/qti_response.c:119), [qti_toy.c](/home/ecbrown/.claude/jobs/734d3d4a/tmp/int-codex/dev/integrator/gatea/qti_toy.c:209), and [qti_util.c](/home/ecbrown/.claude/jobs/734d3d4a/tmp/int-codex/dev/integrator/qti_util.c:140).

One make warning appeared while the two `-j2` builds ran concurrently: `jobserver mkfifo ... File exists`. Both builds completed; there were no compiler warnings or test failures.

### Not checked

I did not run the full test suites under sanitizers, test a 32-bit build or other compilers, exhaustively scan perturbations, or test arbitrary callback tails beyond the supplied toy models. No project source files or Git history were changed; the probe and build artifacts are under `build-review`.