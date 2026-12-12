# The follow-ups to the toy page (dev/toyweb, page-check.js, the re-pin, the toy's source change): review by the Wolfram AI, 2026-12-11

**Verdict: PASS for each of the three parts**, after three rounds for part A and two for each of the other parts. Part A passed in
round 3 on a reading of the instruction for the ports that was stated in the prompt of that round (see "A correction to the prompt"
below); the code was not changed to meet the findings that kept it from passing in rounds 1 and 2.

**A later change.** After this review, Codex reviewed the same branch and found defects in the two C programs of part A
(`reviews/toy-followups-codex-2026-12-11.md`). `check_article.c` was then rewritten on libexpat, in place of its hand-written XML
reader, and `check_report.c` was rewritten. The PASS of part A is therefore the verdict on the programs of commit dc390bd and before,
not on the programs now in `dev/toyweb`; the Wolfram AI reviewed those in the record of the Codex review. Parts B, C and D
describe the page as it was re-pinned to the toy at `ca9a063`. On 2026-12-12 the maintainer had Codex's three patches for the toy's
source applied and the page re-pinned to `ceb34c0`, so that part C's assets and PROVENANCE.txt, and the toy source of part D,
are no longer those of the page; the toy change and the re-pin were reviewed again, in `reviews/toy-repin-ceb34c0-2026-12-12.md`.

The reviewer is a language model (Wolfram AI Access, `LLMSynthesize`, model `gpt-5-mini`, run through the review server of
the project). It ran nothing: it read the text that was inlined into its prompt, and its answers are judgments of that text, not
runs. Every finding was judged by the author against the code; the author's own test results were part of each package.

## What was reviewed

The branch `worktree-agent-a237e8c428bb458c0`, from `merge-item0` at 4a17292. Each part is a package of files; the rest of this
record names the parts as in the prompts.

- **A. The checks of `dev/toyweb/check.sh`, ported from Python to C17**: `check_article.c`, `check_report.c`, `last_cpus.sh`,
  `test_check_tools.sh`, and `check.sh` with its diff against 4a17292 (the removed Python is in that diff). Last round built at e8e8d5b.
- **B. The page script**: the change of `site/assets/research-toy-lchem/page-check.js`, which makes its view of the stack memory
  anew in each case, with an excerpt of `page-core.js`.
- **C. The re-pin of the toy page to commit ca9a063**: the changes of `build.sh`, `tw_exact.c` and `tw_native.c`, and of
  `PROVENANCE.txt` and `NOTICE.txt`, with the first lines of the generated assets (the assets themselves, 390 kB each, were not
  inlined). Parts B and C went in one package. Last round built at 5c74e42.
- **D. The toy's source change from 5004a72 to ca9a063**: the diff of the nine files compiled into the page's module, the diff of
  the toy's tests and CMake file, the messages of the three commits between, and the nine numbers of the agreement check that
  differ. Last round built at 5c74e42; `dev/toylc` is not changed by this work.

Each package held: the diffs; the small files in full; `AGENTS.md`; the author's test results (`results.txt`); and a prompt asking
for a code review against the rules of `AGENTS.md`, with the verdict `PASS` or `CHANGES REQUIRED` and numbered findings that quote
the code, ranked HIGH, MEDIUM or LOW (PASS only without a HIGH or MEDIUM finding). The test results were: the tool test
(37 cases, then 39), the differential tests of the article check (2097 cases, the same verdict as the original Python in all) and
of the report check (1554 reports, the same in 1517; the other 37 are malformed reports that the port rejects), runs of both under
AddressSanitizer and UndefinedBehaviorSanitizer without a report, `check.sh` in its normal and its `smoke` mode with Chrome, the
toy's own 11 tests at `-Wpedantic -Werror`, the compiler runs of `dev/toyweb`, and `sha256sum -c` of the 24 hashes in
`PROVENANCE.txt`.

## How it was run

- A first submission of everything in one package (285 kB) ended with a gateway timeout of the service (HTTP 504 after 77 s). The
  review was then submitted in three packages, A, B with C, and D, which go through the server at the same time and keep each answer
  short enough to arrive.
- Part A, round 1, first submission: HTTP 500 after 80 s, no text. The package was submitted again, unchanged; the answers below are
  those of the second submission.
- What the service was sent: the files named above and nothing else. The test results of part A and of parts B and C (and the
  first combined package) quoted lines of the output of `check.sh` that held absolute paths of the machine that ran it, with its
  user account name; the other files held none. The paths are not in the appendix.
- Each answer that came took 65 to 84 s. The raw answers, the prompts and the author's answers to the findings are in
  `reviews/toy-followups-wlai-2026-12-11-appendix/`.

## Rounds

| Part | Round 1 | Round 2 | Round 3 |
|---|---|---|---|
| A, the ports of the checks | CHANGES REQUIRED: F1 HIGH, F2 MEDIUM, F3 MEDIUM | CHANGES REQUIRED: F1 HIGH, F2 MEDIUM, F3 LOW | **PASS**: F1 LOW |
| B and C, page script and re-pin | "PASS", with F1 and F2 marked MEDIUM, F3 and F4 LOW | **PASS**: no finding | |
| D, the toy's source change | CHANGES REQUIRED: F1 to F3 MEDIUM, F4 and F5 LOW | **PASS**: F1 LOW | |

## Findings and dispositions

### Part A

Round 1 (answers to all three were given in `dispositions-round1-part-A.md`).

- **F1 [HIGH]** `check_report.c`, `field()`: "(want == K_BOOL && (t == J_TRUE || t == J_FALSE))" rejects a number where a flag is read, as
  the Python's duck typing did not. *Not a defect; no change.* The page writes `pass`, `dataAbove` and `overflowTrapped` as booleans
  (`page-check.js`), so no report that passes is refused. One report that the page can write is not a clean case: a failing run in
  which a scale is 0 and the values differ makes `compare()` give an infinite relative difference, and `JSON.stringify` writes `null`
  for it (`"maxRel": null`); the original Python stopped on that with a traceback and the port stops with a message, both with status
  1, so no verdict differs (both were run on such a report). The proposed change would accept a report that the page did not write:
  run on a report with `"pass": "false"`, one failed case and a stack overflow that did not trap, the original Python block prints PASS
  and ends with status 0, and the port rejects it (`evidence-extra-round3-part-A.txt`).
- **F2 [MEDIUM]** `check_report.c`, `libm_entry_ok`: an entry of the table of the math library must be a name and three numbers; the
  Python accepted more. *Not a defect; one test case added.* The Python formats an entry only when its second item is not 0, with
  `%d`, so that a numeric string there raised an error (the review's claim that it accepted such strings is not borne out); what it
  let through was an entry never looked at and a name that is a number. The page writes `[name, number, number, number]`.
- **F3 [MEDIUM]** `check_report.c`, `find_report`: "brittle" about " HTTP". *Not a defect; no change.* It does what the regular
  expression `selftest-report\?(\S+) HTTP` of the Python does.
- **Found by the author, not by the review.** `check_report.c` printed "cannot write" when the result file could not be opened, and
  went on to PASS; the Python stopped at the failed open. *Fixed* (5c74e42): it now ends with 1. A case of the tool test covers it;
  the old program ended with 0 on it, the new one with 1.

Round 2 repeated F1 and F2 (HIGH, MEDIUM) and F3 (LOW) on the same grounds. The author's answers stood; the header of
`check_report.c` now says why it rejects a report of the wrong kind (e8e8d5b), and the prompt was corrected (below).

Round 3: **PASS.** The review took the page's own script (`evidence-excerpts-part-A.txt`) as showing that the stricter typing "does not make
it refuse reports the page can write" and judged the author's choice sound under the stated reading of the instruction.

- **F1 [LOW]** `check_article.c`, `add_reason`: "the code relies on" `snprintf` having terminated the buffer after the clamp of `*used`.
  *Not a defect; no change, so that the reviewed code is the committed code.* `*used` is clamped to `size - 1` after every call, so
  `room` is at least 1 in the next, and `snprintf` with a `room` of at least 1 always writes the terminator.

### Parts B and C

Round 1. The verdict line said PASS while F1 and F2 were marked MEDIUM; the author took the review as CHANGES REQUIRED until they
were judged.

- **F1 [MEDIUM]** `tw_exact.c`: "`double(*const tables[8])[2]` is not the same in meaning as the declaration it replaces", which was
  `const double(*tables[8])[2]`. *Right, and fixed* (18ec38f). The elements were const and the new type lets a write through them.
  The review's replacement, `const double (*const tables[8])[2]` with the plain initializers, does not compile at `-Wpedantic`
  (GCC: "invalid use of pointers to arrays with different qualifiers in ISO C before C23"), which was the reason for the change. The
  declaration is now `const double(*const tables[8])[2]` and each initializer is cast to `const double(*)[2]`; it builds at
  `-Wall -Wextra -Wpedantic -Wshadow -Wcast-qual -Werror` with gcc and clang and for wasm32. The WebAssembly module is the same
  byte for byte, so only the hash of `tw_exact.c` in `PROVENANCE.txt` changed.
- **F2 [MEDIUM]** `page-check.js`: "a held view over ex.memory.buffer caused a runtime TypeError". *Not a finding*: it restates the
  defect that the change fixes, and ends "No further change needed".
- **F3 [LOW]** `page-check.js`, the comment on the first `size` bytes. *Accepted*: the comment now names `--stack-first` and the check
  of where the static data end.
- **F4 [LOW]** `PROVENANCE.txt`, `NOTICE.txt`, `build.sh`, generated assets: consistent; "None required". No change.

Round 2: **PASS**, no finding. The review read the new declaration as "the acceptable and portable solution".

### Part D

Round 1. No change was made to `dev/toylc`.

- **F1 [MEDIUM]** `toylc_build.c`: "`!(q.width * q.width > 0.0) || !isfinite(q.width * q.width)`" refuses a tiny width that was
  accepted before. *Not a defect.* `toylc_drive.c` has `double w2 = q->width * q->width;` and then `-1.0 / w2`: a width whose
  square underflows gave a division by zero and NaN densities, and is now refused with `TOYLC_EINVAL`.
- **F2 [MEDIUM]** `toylc_build.c`: the length of the quadrupole axis "uses the squared-sum norm". *Unfounded*: `norm3` is
  `hypot(hypot(v[0], v[1]), v[2])`, which does not underflow; the only new refusal is of a finite axis whose length overflows.
- **F3 [MEDIUM]** `toylc_build_delta`: "keeps heap pointers across calls that may allocate", said to be fragile in WebAssembly.
  *Unfounded*: `memory.grow` keeps every address valid; only the JavaScript object `memory.buffer` is replaced. The prompt's question
  D6 had invited the reading and was reworded for round 2.
- **F4 [LOW]** `toylc_build.c`, `add_source`: `s0 * s0 > 0.0`. *Not a defect*, as F1: `toylc_eval.c` adds `q->s0 * q->s0` to a squared
  distance and takes its inverse square root.
- **F5 [LOW]** The message of commit e14cdfe says "Results are unchanged." while nine numbers of one case differ in their last digits
  (at most 3.65e-15 relative). *Noted; not a defect of the code, not changed.* The message belongs to the toy's development branch, which
  is not part of this repository's history; the difference is stated in the Realignment entry of `reviews/research-toy-lchem.md`
  and in the article.

Round 2: **PASS.** The review accepted the answers to F1 to F4 ("the author's choice is sound") and kept one LOW finding, the
message of e14cdfe, as F5 of round 1; the disposition stands.

## A correction to the prompt

The prompts of rounds 1 and 2 listed, among the rules "from AGENTS.md", the sentence "keeping exactly what it checks". It is not in
AGENTS.md: it is part of the instruction under which the ports were made ("Port each to C17, Wolfram Language 15 or plain POSIX
shell, keeping exactly what it checks, so no Python remains committed under dev/"). The review's HIGH and MEDIUM findings of part A
rested on reading it as a duty to accept every input that the Python accepted, by accident of its duck typing. The prompt of round 3
said so, quoted the instruction, and gave the author's reading: the same checks of the same inputs as the tool is used on, and the
same lines printed, without a duty to accept a malformed input only because the Python did; a stricter handling is a defect only if it
can make the port give a wrong verdict or refuse a report that the page can write (the exception, a failing run that writes `null` for
an infinite relative difference, ends with status 1 under the Python too). The reviewer was asked to say how it read the
instruction if differently. Its round-3 verdict is PASS under that reading. If the maintainer reads the instruction as bug-for-bug
acceptance, F1 and F2 of part A stay open; the example of the verdict "false" (`evidence-extra-round3-part-A.txt`) is the reason why
it was not followed. **Decided by the maintainer on 2026-12-12: the port keeps the same checks on the same inputs; a failed report
is rejected.** The reading of the author stands (`reviews/toy-followups-codex-2026-12-11.md`).

## Changes made because of the review

- 18ec38f: `tw_exact.c` keeps the elements of its tables const (a cast on each initializer); `page-check.js` names the layout that
  its stack view relies on; `PROVENANCE.txt` as `build.sh` wrote it.
- 5c74e42: `check_report.c` ends with 1 when it cannot write its result file; two cases added to the tool test (a malformed entry of
  the math library; a result file that cannot be written).
- e8e8d5b: the headers of `check_article.c` and `check_report.c` (comments only).
- 80c1694: the header of `check_report.c` says that a failing run can write `null` for an infinite relative difference (comment
  only); found after the last round, when the claim "the page cannot write a report of another kind" was checked.

`dispositions-round1-part-D.md` in the appendix is as it was sent to the reviewer, except that three spellings of "center" were made
American. After the changes, run again at commit 80c1694 with fresh AddressSanitizer and UndefinedBehaviorSanitizer builds: the tool
test (39 cases) goes the way it should; the differential test of the article check gives the same verdict as the original Python in all
2097 cases; that of the report check gives the same lines, verdict and file in 1517 of 1554 reports, and the other 37 are rejected by
the port as before; no sanitizer report. `check.sh smoke` with Google Chrome 159.0.8154.58 passes at e8e8d5b, before the comment
change of 80c1694 (a fresh build equal to the committed assets; 11365 values in 46 cases, 0 outside their guard; 213 controls moved;
0 errors in the page).

## What the review cannot show

It ran no code and saw only inlined text: not the generated assets, not the whole of `dev/toylc` (the diff only), not other browsers,
not other platforms and not other compilers than the ones reported. A language model's reading of 100 kB of C is not a proof of its
absence of defects, and its verdict has weight only with its findings and the author's judgments of them, which are above. The
maintainer decided on 2026-12-11 that the checks of this item are made with the Wolfram AI instead of waiting for Codex.
