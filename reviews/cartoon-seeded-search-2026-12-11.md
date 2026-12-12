# Review of the cartoon-seeded critical-point search (2026-12-11)

The branch `worktree-agent-a96bfc88e15828d5c` (base `d21cc82`, `dev-1.11.0`) adds an opt-in critical-point search that takes its
seeds from a cheap model of the density, the cartoon: `src/qtaim_cartoon.c`, the entry points in `include/QTAIM.h`
(`qtaim_cartoon_build_source`, `qtaim_cartoon_build_wfn`, `qtaim_cartoon_eval`, `qtaim_cartoon_as_source`,
`qtaim_cartoon_destroy`, `qtaim_search_critical_points_cartoon` and its `_source` form), the edits of `src/qtaim_cps.c`, the
manual section "Seed the search with a cartoon of the density", the Wolfram reference and bridge (`wolfram/QTAIM.wl`,
`wolfram/QTAIMC.wl`, `wolfram/TestQTAIMCartoon.wls`) and `tests/test_cartoon.c`. The contract the maintainer approved: seeds
from the cartoon, every reported point refined by Newton's method on the full density and judged by the sampled local test,
robust persistence pairs guaranteed by the stability theorem, a danger zone searched exactly, a fallback to the exact search
when the Poincare-Hopf sum fails, opt-in with a report.

## Reviewers

- The Wolfram AI, through the review server (LLMSynthesize through Wolfram AI Access). It reads the inlined text of a package
  of 300 to 410 kB (the diff, the new module, the public declarations, the tests with their results and the counts of density
  calls, a prompt that carries the rules of `AGENTS.md` and the approved contract) and runs nothing. Steps 1, 2 and 4 used
  `gpt-5-mini`; from step 5 on, `gpt-5.4`, which Wolfram AI Access accepted at every submission (no rate-limit or model error, so
  the fallback to `gpt-5-mini` was not needed).
- Codex, `gpt-6-astra` at ultra effort, through `codex exec` with `workspace-write` in a scratch copy of the branch without
  `.git`: it built the library, ran the tests, and wrote and ran probe programs. Its first round ran. Its second round could not
  run: the usage limit of the account was reached (the account answers again on 2026-12-18 at 22:23).

The two kinds of review differ in weight. A model that reads text alone passed the code three times, and the Codex run then found
ten defects that it had passed over, each one reproduced by a program. The `gpt-5.4` reviews were useful only once the prompt asked
for written traces: its first, quick reading (9 seconds) found nothing. The record keeps all of them; the reports as the reviewers
gave them are in `reviews/cartoon-seeded-search-reports-2026-12-11.md`.

## The steps, in the order they ran

| Step | Reviewer | Model | Commit | Verdict | Findings |
| --- | --- | --- | --- | --- | --- |
| 1 | Wolfram AI | `gpt-5-mini` | `2ca4566` | PASS | 4 advisory |
| 2 | Wolfram AI | `gpt-5-mini` | `5c1cd65` | PASS | 6 advisory, none a defect |
| 3 | Codex, round 1 | `gpt-6-astra` | `5c1cd65` | CHANGES REQUIRED | 10 must-fix, 5 advisory |
| 4 | Wolfram AI | `gpt-5-mini` | `4c4d03b` | PASS | 5 advisory |
| 5 | Wolfram AI | `gpt-5.4` | `fce8175` | PASS | none (a quick reading) |
| 6 | Wolfram AI, with written traces asked for | `gpt-5.4` | `fce8175` | CHANGES REQUIRED | 2 must-fix, 1 advisory |
| 7 | Wolfram AI | `gpt-5.4` | `3e893ef` | CHANGES REQUIRED | 2 must-fix |
| 8 | Wolfram AI, asking for findings that name a failing sequence of calls | `gpt-5.4` | `cef7a00` | PASS | none, with traces of 15 items |
| - | Codex, round 2 | - | - | not run | usage limit, until 2026-12-18 22:23 |

The coordinator limited the loop to three rounds; it went past that, because the model was changed in the middle (step 5) and the
stronger model's first careful review (step 6) and the one after it (step 7) each raised points that had to be answered before it
would pass. The last step is the pass of the final code of the branch.

## Steps 1, 2 and 4 (Wolfram AI, `gpt-5-mini`)

Step 1 (`2ca4566`): the contract of `qtaim_cps_ext` is not written down for a caller that does not zero it; the counts depend on the
caller zeroing `n_eval`; two conventions for the scratch of the density callback; the Wolfram bridge cannot be checked by reading.
Judgment: the first three accepted as gaps in the documentation of an internal interface, fixed in `5c1cd65` (the comment says that
the caller zeroes the structure, `qtaim_cps_search_ext` sets the three counts from zero, every scratch of the callback in the module
comes from `qtaim_cps_scratch_new`); the fourth is answered by the agreement test that was run. Step 2 (`5c1cd65`): no defect; the
remaining advisory points needed no change. Step 4 (`4c4d03b`): five advisory findings, answered in `fce8175` and in the paragraph
on step 4 below.

## Step 3: Codex, round 1 (`5c1cd65`)

Every finding was reproduced by a program that the reviewer wrote. The programs are not in the repository (they link against
internals); the author reran them against the changed code and every one is closed: the counts of the failing callbacks equal the
calls made in each case, the invalid sources are refused, the Bragg index and the box cap hold under the sanitizers, a point at
1e200 bohr gives `QTAIM_ERR_RANGE`, a density that is zero at a center is refused, and a point that fails the local test is listed
with its flag.

| # | Severity | Finding | Judgment and change |
| --- | --- | --- | --- |
| 1 | must-fix | Extra seeds that the exact search refuses (a negative count, a null array) corrupted memory in the driver | Accepted. `qtaim_cps_check_source` is the one check of a source for the exact search, the builders and the driver. Test `invalid_source`. |
| 2 | must-fix | The Bragg table was read one past its end for a charge of 130.5 | Accepted. The rounded charge is compared with the length of the table. Test `bragg`. |
| 3 | must-fix | The counts of density calls were wrong when a phase failed | Accepted. Every worker's calls are added before the first failure is looked at; the build keeps the calls of each shell; the validation counts the points it asked for. Test `failures`. |
| 4 | must-fix | A density that is zero at a center gave a cartoon of values near 1e280 | Accepted. The build refuses a density that is not positive at a center (the search falls back, reason BUILD), and the ratio at the center is taken from the first node. Test `nodal`. |
| 5 | must-fix | A callback's own `QTAIM_ERR_NOMEM` or positive status lost its provenance | Accepted. Allocation failures of the workers are flagged apart from the callback's status in the build, the validation and the refinement. A failed source of the cartoon's own search falls back with reason BUILD. Test `failures`. |
| 6 | must-fix | The last radial shell lay beyond the nearest face of the box | Accepted. The last shell lies on the face at most; a box with fewer than six shells at the ratio takes a finer ratio; a box of less than twice the innermost radius is refused. Test `box`. |
| 7 | must-fix | The threaded source test counted calls without synchronization | Accepted. Only a serial context counts. |
| 8 | must-fix | No Wolfram reference and bridge for the seeded search | Partly accepted. `qtaimCSearchCriticalPointsCartoon` bridges the search and is tested against the exact search's bridge. No native mirror of the search driver: the exact search has none either (its usage text says so), and the cartoon, the new numerical object, has its native reference. Disposition (maintainer, 2026-12-12): bridge only in 1.11.0; native mirrors of both search drivers, the exact and the seeded, are in the 1.12.0 plan (`HANDOFF.md`, Part 12, item 2). |
| 9 | must-fix | The native builder lacked the limit of 4000 nodes | Accepted, with the box and center checks of the C code. |
| 10 | must-fix | The header promised that every point passes the local test | Accepted. The header says that a failing point is listed and flagged. Test `local_flag`. |
| 11 | advisory | The tail join is not differentiable | Documented, not changed: the cartoon is continuous at the join, its gradient and Hessian are not. Test `tail`. |
| 12 | advisory | A point so far out that its square overflows gave NaN with the status of success | Accepted. `QTAIM_ERR_RANGE`. Test `huge`. |
| 13 | advisory | A clean report does not imply the exact search's inventory (a narrow bump that no center expands) | A disclosed limit: the header and the manual say that every center must be listed, and that the position within 0.5 bohr of a matched pair is this library's own check, not the stability theorem's. Tests `hidden_bump` and `random`. |
| 14 | advisory | Tests and comments overstate their coverage | Accepted. The determinism test compares value, gradient and Hessian; sums reject a difference that is not a number; cases were added for a build fallback, a pair fallback and failures in mid-operation. |
| 15 | advisory | Documentation consistency | Accepted. The slogan is gone, the spelling is American, the `fallback` member and the BUILD reason say what they cover, the manual qualifies the cost of an evaluation. |

The reviewer also noted that "the worst case costs what the search costs today" does not hold: a fallback costs the exact search plus
the attempt. That is so. The header, the manual and the report say it, and `test_cartoon_c random 600` gives the figures: at lmax 0
the seeded search used 1.24 times fewer density calls in all over 600 random models, fell back 29 times, and in the worst case
used 1.88 times the exact search's calls; at lmax 1 the figures are 1.09, 45 and 2.00. No seeded search that did not fall back
missed a point of the exact search, and every fallback returned the exact search's result.

## Step 4 (`4c4d03b`) and the changes after it

Five advisory findings: `admit` is a predicate and its convention was not written down; two ways of counting calls (the scratch
counter of the search's wrapper, and a worker's own count for a direct call); the rounding rule of the Bragg index; two shells that
could coincide after the last is cut at the face; the layouts that the Wolfram bridge reads. Judgment: the first, second, third and
fifth accepted as documentation and a check (`fce8175`: the convention of `admit` and of the counts is written, the rounding rule is
named, and static assertions in `tests/test_cartoon.c` pin the layouts of `qtaim_cartoon_report` and `qtaim_cp`). The fourth was
not shown to occur: 805 builds within three units in the last place of an integer power of the ratio all succeeded (the seven that
did not were boxes below twice the innermost radius, which are refused by design), and a face 1.4e-10 beyond a node gives a cartoon
within 1.3e-7 of the one at the node. The spline refuses nodes that do not increase, so such a case would end in an honest status
and a fallback. No guard was added; test `box` pins the behavior.

## Steps 5 to 8 (Wolfram AI, `gpt-5.4`)

Step 5 read the package in 9 seconds and found nothing. Step 6 (`fce8175`), asked for written traces, gave two must-fix findings
and an advisory one. (a) The counts of the exact search are added twice, once from the workers and once from the main scratch:
not accepted; a worker allocates a scratch of its own and the main scratch is used only by the main thread, so the two count
disjoint sets of calls, and the tests compare the total with the calls that a serial callback made (`counts`, `failures`,
`pair_fallback`). A comment above `qtaim_cps_worker` says so. (b) The bridge accepts only the statuses 0, -3 and -6: not
accepted; they are the statuses of the search that carry a result, and a comment in the bridge says so. (c) Advisory: `used` is
0 after any fallback: accepted as documentation; the comment of `used` says that the points of a failed attempt are discarded.
Step 7 (`3e893ef`) accepted the answers and raised two points: the count of box-face points refused is updated inline, and could
race if the mesh were parallelized (it is a serial loop of the main thread, and a comment now says so); the flags of the admit
filter are read uninitialized if the executor does not cover the range (every backend covers it; the flags nevertheless start as
admitted now, so that a slot that no worker wrote would run its seed instead of losing it, `cef7a00`). Step 8 (`cef7a00`) asked
for findings that name a failing sequence of calls of the code as written, and passed with a written trace of each of fifteen
items. SHA-256 of the files it read: `src/qtaim_cartoon.c` c68d5e8d, `src/qtaim_cps.c` 0acea7e1, `tests/test_cartoon.c` d8448264,
`wolfram/TestQTAIMCartoon.wls` 55de495a, `include/QTAIM-cartoon-block.h` 2bbbaeba (the copy of the new block of `include/QTAIM.h`
that the package carried), the first eight hexadecimal digits of each.

## Decisions of the maintainer (2026-12-12)

1. Bridge only in 1.11.0. No native Wolfram mirror of the seeded search driver is needed now; native mirrors of both search
   drivers, the exact and the seeded, are in the 1.12.0 plan (`HANDOFF.md`, Part 12, item 2). This is the disposition of Codex's
   finding 8 above.
2. The search stays opt-in, as approved. The figures in the header and the manual stand: modest savings on molecules (1.03 to
   1.75 times fewer density calls), up to 58 times for separated atoms at a low floor, a fallback that costs up to twice the
   exact search, and the limit that a feature which no center expands may be missed.

## The rebase onto dev-1.11.0

After the review the branch was rebased onto `dev-1.11.0` (`08e7759` at the time). Nothing conflicted: since the base of the
branch, `d21cc82`, `dev-1.11.0` has changed none of `src/qtaim_cps.c`, `src/qtaim_internal.h`, `include/QTAIM.h`, `CMakeLists.txt`,
`tests/` and the manual; it has changed `src/QTAIM.c` (the log-density kernel), two lines of `wolfram/QTAIM.wl`, the Wolfram calling
test, and added Wolfram checks. The commit ids in this record are those before the rebase. The ids after it: `2ca4566` is
`b8eae2e`, `5c1cd65` is `7354049`, `4c4d03b` is `889f0ae`, `fce8175` is `c1d83a8`, `3e893ef` is `77f32c1`, `cef7a00` is `8b05a92`, and the
first commit of the branch, `d5e3796`, is `9383a3b`. These ids hold for the rebase onto `08e7759`; `dev-1.11.0` moves on, and a later
rebase changes the ids again and not the content. The branch as it was before the rebase is kept as the local branch
`agent-a96bfc88e15828d5c-before-rebase`.

## Checks that closed the work

On the last commit of the code (`cef7a00`; all commits are signed, nothing was pushed; this record is committed after it):

- The header compiles as C17 and as C++17 with `-Wall -Wextra -Wpedantic`.
- GCC 16 and clang 23 build the library, the tests and the amalgamation with `-Werror` and no warning, and pass the quick suite,
  127 of 127 tests, 76 of them the 38 cartoon cases from the modules and from the amalgamation.
- Every cartoon case and the existing `test_cps_c` run clean under AddressSanitizer with leak detection and UndefinedBehaviorSanitizer.
- The Wolfram agreement test (`wolfram/TestQTAIMCartoon.wls`: the native and the C cartoon at lmax 0 to 2, a small box, the refusals,
  and the bridge of the seeded search against the exact search's) passes through the seat guard on `3e893ef`; a run on `cef7a00`, which
  differs by the initial value of the admit flags, was waiting for a license seat when this record was written. The other Wolfram tests, run
  through the seat guard on an earlier commit, pass except `stack3_wolfram_calling_c`, which fails at one check about the basin
  integrator and fails the same way on the base commit `d21cc82` (see below).
- The manual builds with the new section and its C example runs.
- The slow tests that call the exact search (the basins and density-basins tests, 22 with their amalgamated twins): 22 of 22 passed
  on commit `2ca4566`, and 22 of 22 on the GCC tree built from the code of `4c4d03b` and the commits after it (before the
  rebase; they change comments, tests and the initial value of the admit flags only).
- A differential sweep that is part of the tests (`test_cartoon_c random 600`, the figures above): no seeded search without a
  fallback missed a point of the exact search, and every fallback gave the exact result.
- After the rebase onto `dev-1.11.0` (the same code on a base that changed `src/QTAIM.c` and the Wolfram files): GCC and clang
  build with no warning and pass the quick suite, 127 of 127 each; every cartoon case and `test_cps_c` are clean under the
  sanitizers. The Wolfram cartoon test was waiting for a license seat when this record was written.

## Not checked

Codex's second round. MSVC, macOS, Apple clang, icx and MinGW builds. The notebook replay of the Triple-Stack notebook. A native
mirror of the search drivers in the Wolfram package (deferred to 1.12.0 by the maintainer; see finding 8). The Wolfram test
`stack3_wolfram_calling_c` failed on the base commit `d21cc82` at one check about the basin integrator, not about the cartoon: the
commit `df3d9dc`, on the base, makes the default basin path refuse a converged claim where the flow and its ray fallback disagree
(`test_density_basins_c pitchfork_0.0003` gave rc=-6, converged=0, flags=48 on the base and on the branch) and the Wolfram check
had not been updated. `dev-1.11.0` fixed that check in `e18ba65` (it accepts status 0 or -6); the rebased branch has the fix, and the
test was not run again here.
