# The follow-ups to the toy page, second review: Codex, and the Wolfram AI on its fixes, 2026-12-11

**Verdict of Codex: CHANGES REQUIRED, with 14 findings** (8 HIGH, 4 MEDIUM, 2 LOW). Ten were real defects of the checking tools
and were fixed (F1 to F6, F8, F11, F12, F14). One was partly accepted (F9). Three concern the toy's source in `dev/toylc`
(F7, F10, F13); they were not applied at first, and the maintainer decided on 2026-12-12 to apply them (see below, and
`reviews/toy-repin-ceb34c0-2026-12-12.md`).

**Decisions of the maintainer, 2026-12-12**, after the report of this review:

1. Codex's three patches for the toy (F7, F10, F13) are applied, as commit `ceb34c0` of `dev/toylc`; the page, the article and
   the records are re-pinned to it.
2. F9: **Maintainer, 2026-12-12: the port keeps the same checks on the same inputs; a failed report is rejected.**
3. libexpat is accepted for the development check tool `check_article.c` only; `check.sh` and `dev/toyweb/README.md` say how the
   tool finds it. It does not touch the library build.

**A second round of Codex did not run.** The coordinator reported that the quota of Codex ran out after the run of round 1, that a
run now ends with exit code 75, and that it can be tried again from 2026-12-18 22:23 (the author did not try). The maintainer's
rule is that no review waits. The Wolfram AI (Wolfram AI Access, model `gpt-5.4`, through the
review server of the project) reviewed the changes in its place, in three rounds. Its verdict each time was **PASS**, with no
finding. It is a reading of the text; it ran nothing. What it means, and what it does not, is at the end of this record.

The review of the same follow-ups by the Wolfram AI before Codex is `reviews/toy-followups-wlai-2026-12-11.md`. Its part A reviewed
the hand-written XML reader of `check_article.c` and the earlier JSON reader of `check_report.c`; both are replaced, as described below.

## How Codex was run

- Codex CLI 0.175.0, model `gpt-6-astra`, reasoning effort ultra, sandbox `workspace-write`, no network, in a scratch copy of the
  branch outside the real worktree. Started 22:46 and answered at 23:06 on 2026-12-11.
- The scratch copy held AGENTS.md, CONVENTIONS.md, `dev/`, `site/articles/`, `site/assets/research-toy-lchem/` and one review
  record, in two commits: the branch before the follow-ups (4a17292) and its tip then (dc390bd). Beside them, a folder of evidence:
  the diff without the two generated assets, the two Python programs that the ports replaced and the differential harnesses, the
  log and the console of a real run of the page, the source diff of the toy from 5004a72 to ca9a063 as a review package, and the
  results of the earlier review. Codex could build and run anything there; it could not run Chrome.
- The prompt asked for a code review against the C rules of AGENTS.md (memory safety, undefined behavior, warnings, reentrancy,
  portability) and, for each claim that a check makes (comments, messages, the names of the cases of the test, the header of
  `check.sh`), a test of whether it holds, by running the programs wherever possible; for the verdict `PASS` or `CHANGES REQUIRED`
  and numbered findings that quote the code and give a patch. It is in the appendix as `prompt-round1.md`; the answer is
  `review-round1.md` (the links in it pointed into the scratch copy, which is removed; the paths were cut).
- The appendix is `reviews/toy-followups-codex-2026-12-11-appendix/`.

## Findings and dispositions

The author's text on each finding, as it went to the reviewer of the fixes, is `dispositions-round1.md` in the appendix. In short:

| | | The finding of Codex | Disposition |
|---|---|---|---|
| F1 | HIGH | a signed integer overflows in the count of digits of a character reference, in the hand-written XML reader of `check_article.c` | Real. The reader is replaced by libexpat. |
| F2 | HIGH | that reader gives other verdicts than ElementTree on six inputs (two spellings of one namespace; a default namespace bound to the XML namespace; the `xml` prefix; a processing instruction with a colon; a namespace with the separator in it; 257 attributes) | Real. Same replacement; the verdicts equal the original Python's in 2157 of 2157 inputs. |
| F3 | HIGH | a damaged report gave PASS: a repeated `pass` (the first was read; Python reads the last), a key with a NUL byte, text after a NUL byte, an invalid optional field, an unreadable console log | Real. Fixed in `check_report.c`. |
| F4 | HIGH | a number was cut at 63 characters; the bound of a count was applied to the differences | Real. Fixed. |
| F5 | HIGH | a failed allocation was replaced by a made-up value, and the check passed | Real. Fixed, and tested by failing each allocation in turn. |
| F6 | HIGH | a failed write of the result file could still give PASS (only the close was looked at) | Real. Fixed. |
| F7 | HIGH | `dev/toylc/toylc_eval.c`: the new guards test `isnan`, and a result that is infinite is let through | The toy's source. Applied on 2026-12-12 as `ceb34c0`, on the maintainer's decision. |
| F8 | HIGH | two runs of `check.sh` at the same time share one folder and can read each other's report | Real, and older than the follow-ups. Fixed. |
| F9 | MEDIUM | the port is stricter than the Python on a malformed report; a failing report with `"maxRel": null` was not saved | Partly accepted: the null report is saved, read as infinity and printed; the typing stays strict; the maintainer confirmed it on 2026-12-12. |
| F10 | MEDIUM | `dev/toylc/toylc_build.c`: some new range checks refuse finite parameters of a quantity that the model does not use | The toy's source. Applied on 2026-12-12 as `ceb34c0`. |
| F11 | MEDIUM | `timeout 1800` does not bound a browser that ignores the signal; the browser's version was asked for without a limit | Real, and older than the follow-ups. Fixed. |
| F12 | MEDIUM | the test of `last_cpus.sh` was gated on a `taskset` that succeeds when one of the four processors is allowed | Real. Fixed. |
| F13 | LOW | `dev/toylc/TOY_LC.md`: the figure for the stack of the construction (66 KB) is stale; GCC reports 92096 bytes for `toylc_build` alone | The toy's documentation. Applied on 2026-12-12 as `ceb34c0`. |
| F14 | LOW | the claim that every fill and stroke is `#rrggbb` or `none` is wider than the check, which looks for the spellings `fill="..."` and `stroke="..."` | Real. The header and the message say "so spelled". |

Codex also checked, and found sound: the stack view of `page-check.js` (it ran the agreement generator under Node: 46 cases,
11365 values, the memory grows and detaches the old view; the data start at 1048576, above the stack; the peak is 285616 bytes);
the 24 hashes of `PROVENANCE.txt`; the rebuild of the module and the native values (equal but for the commit string of the toy,
seven bytes, which a copy without the history of `dev/toylc` cannot know); the 11 tests of the toy, with a failure injected at each
added allocation (`TOYLC_ENOMEM`, the caller's state unchanged, no leak); and the nine numbers that differ between 5004a72 and
ca9a063, which it traced to the rounding of nested `hypot` calls in the norm of the magnetic field. It did not check: Chrome,
other platforms, LeakSanitizer (the host forbids it), the scientific content, or the author's sentence in the post.

### The three findings that concern the toy

When this record was first written, `dev/toylc` was not changed by this work: its last commit and its clean state are embedded in
the module, in the article and in the records of the re-pin, so that a change there is a new re-pin, a new build and a new review of
the page. Codex's three patches were kept in the appendix (`not-applied-F7-toylc_eval.c.patch`, `not-applied-F10-toylc_build.c.patch`,
`not-applied-F13-TOY_LC.md.patch`; the file names say "not applied" as they did when written), and each applied to the files of
`ca9a063`.

**On 2026-12-12 the maintainer decided to apply them.** They are commit `ceb34c0` of `dev/toylc`, with a test of their own, and the
page, the article and the records are re-pinned to it. What was done, the checks and the review by the Wolfram AI are in
`reviews/toy-repin-ceb34c0-2026-12-12.md`.

### F9, and the instruction for the port

The instruction under which the ports were made reads "keeping exactly what it checks". The author reads it as: the port examines
the same properties of the same inputs as the tool is used on (the article of the page, and the report that the page writes), and
prints the same lines; it need not accept a malformed input only because the Python did by accident of its duck typing. Codex reads
it as bug-for-bug acceptance of what the Python accepted, which is the reading that makes the 37 differences of the differential
test findings. Example: given `"pass":"false"` and a failed case, the original Python prints PASS and ends with 0, because the
string "false" is true in Python; the port rejects the report. The author did not follow Codex on this. The Wolfram AI, asked in
round 1 how it read the instruction, read it as the author does; the prompt had stated the author's reading, which weakens that
agreement. The page writes only `true` and `false` for its flags. **Maintainer, 2026-12-12: the port keeps the same checks on
the same inputs; a failed report is rejected.** The reading of the author stands; the line is in the header of `check_report.c`.

What was accepted from F9 is the part about the failing run that writes `null`: the page writes `"maxRel": null` when a scale is 0
and the values differ, since `JSON.stringify(Infinity)` is `null`. The program now saves that report before it looks at the
fields, as the Python did, reads `null` as infinity for the two differences, prints "inf", and rejects a report that passes with an
infinite difference, which contradicts itself.

## What was changed

All in `dev/toyweb`:

- `check_article.c`: the XML reader is libexpat, the library of ElementTree, created with the same separator `}` and encoding UTF-8,
  fed `<root>`, the article and `</root>`; 654 lines became 209. The rules about `!`, `mathvariant`, backticks outside `<code>` and
  the colors are as before. **It needs libexpat and its header** (`-lexpat`; `EXPAT_CFLAGS` and `EXPAT_LIBS` in `check.sh` and in the
  tool test say where they are). The calls for the position of an error are chosen by the version of Expat (2.9 deprecated the
  older ones, which `-Werror` would refuse).
- `check_report.c`: rewritten. It reads the JSON as spans of its text with their lengths, so that a NUL byte is data; it compares a
  key with its escapes resolved and without allocating; it takes the last of a repeated key; it reads each number from its whole
  token and knows three kinds of number (a count, finite and below 9e18; a difference, finite or null, read as infinity; any finite
  number); `smoked` is optional but a count if present; it saves the report before it looks at the fields; it checks `ferror` as well
  as `fclose`; every failed allocation, read or write ends the check with 1 and a message, and nothing is put in its place.
- `check.sh`: a folder of its own for each run (`build/toyweb-check.XXXXXX`, named first, not removed); the browser under
  `timeout --kill-after=5 1800`; its version asked for in a bounded, checked command; a message when neither Chrome nor Chromium is
  found; `-lexpat`; `-B` for the two Python programs, so that no bytecode files are written beside the tools; the header says so.
- `test_check_tools.sh`: 62 cases, from 39. New: the five cases of namespaces, processing instructions and attributes; the
  duplicate `pass` both ways; the NUL in a key and after the report; `smoked` null, a string and absent; the whole number of a count;
  `maxRel` of 1e20; `maxRel` null, failing (saved, printed as inf) and passing (rejected); a count of values that is null; a console
  log that does not exist; a result of exactly 4097 bytes written to `/dev/full`; each of the processors 0 to 3 asked for alone.
- While fixing, the author found and corrected: the message for a failed allocation was "not a JSON object"; the test of
  finiteness is now `isfinite`; the pool of JSON nodes started at one node and doubled, and its first growth was meant to be 256
  (the line had a branch that could not be reached, found by the reading of round 2); `check.sh` stopped without a word when no
  browser was found.

## Checks after the changes

Run by the author at the files of this commit, on the date of the record. `results-after-fixes.txt` in the appendix is the file that
the reviewer of round 3 was shown; rounds 1 and 2 were shown the same sections as they were before the change of the pool of nodes
(the allocation counts of its section 7 were then 15 and 21).

- Both programs build with gcc and clang at `-std=c17 -O2 -Wall -Wextra -Wpedantic -Wshadow -Werror -Werror=vla` with no warning (libexpat
  2.11.0). Both are stable under clang-format.
- The tool test: 62 cases, each goes the way it should.
- The differential test of `check_article` against the original Python, with AddressSanitizer and UndefinedBehaviorSanitizer: the
  85 articles of the site, 62 named faults, 1950 random edits and the 60 cases that Codex saved. The same verdict in 2157 of 2157;
  the first version of this program differed on the six cases of F2.
- The differential test of `check_report`: the same lines, verdict and file in 1517 of 1554 reports, as before the changes. The
  other 37 are reports with a malformed entry of the math library (32) or a field of another kind (5), which the program rejects and
  the Python let through. The saved file equals the Python's as JSON in all; in ten it differs as text, in the spelling of a number
  (the Python rewrites 1E60 as 1e+60; the program keeps the page's text). No sanitizer report.
- F5, tested: each allocation of the program failing in turn, every `realloc` moving its block, under both sanitizers
  (`evidence-F5-allocation-failures/`). The program before the fixes passed after a failed allocation in 148 of 172 runs. The
  program now ends with 1, with no PASS, no leak and no sanitizer report in each of its runs: in each of the 10 runs on the same
  report, and in each of the 15 on the report of a real run of the page (the program makes fewer allocations).
- F3, F4, F6 and the 4097-byte case: on each, the program before the fixes ended with 0 or printed the wrong figure; the program now
  ends with 1 or prints the right one (`results-after-fixes.txt`, section 6).
- `check.sh smoke` with Google Chrome 159.0.8154.58, at the files of this commit: a fresh build equal to the committed assets;
  11365 values in 46 cases, none outside its guard; the stack peak 285616 bytes of 1048576; 213 controls moved; 0 errors in the
  page; PASS. It passed too at the first version of the new `check.sh` (the unique folder, the kill-after, the Expat build).

## The review of the changes by the Wolfram AI

The reviewer is the model `gpt-5.4` of Wolfram AI Access, run through the review server of the project, as in the earlier record
but with the model that the coordinator named for every review from now on: it is stronger than `gpt-5-mini`, which was reaching a
token rate limit. No run needed the fallback to `gpt-5-mini`.

What was sent: the text of the two programs, `check.sh` and the test script (whole files, and their changes since dc390bd),
`last_cpus.sh`, the original Python, the rules of AGENTS.md that apply, Codex's answer, the author's judgment of each finding, and
the test results. No file named a person or an account or held an address or a path in a home folder (a search of the package
for such text, before each submission, found none); the one default path in `check.sh` was replaced by a placeholder in the copy
that was sent.

| Round | What it asked | Verdict |
|---|---|---|
| 1 | five questions: the use of Expat (E1), the fixes of F3 to F6 and the whole of `check_report.c` (E2), `check.sh` (E3), the new test cases (E4), the author's judgments (E5) | **PASS**, no finding (11 s) |
| 2 | a line-by-line reading against 20 hazards (H1 to H20), each to be answered with the lines quoted | **PASS**, all twenty "right", no finding (57 s) |
| 3 | the one change made after round 2 (the first growth of the pool of nodes), with the diff against the file of round 2 | **PASS**, no finding (5 s) |

The answers are in the appendix (`wlai-round1-review.md` and so on, with the prompts). Three remarks on them.

- One sentence of round 1 is wrong. It says that "%d is not used in shell printf"; the test script has `printf ' a%d=""' "$i"`, and
  %d is a conversion of POSIX `printf`. It is not a finding. Round 2 was told so.
- In round 2, the answer to H2 says that the first growth of the pool of nodes is "from capacity 1 to 256". The code did not do
  that: `cap = j->cap ? 2 * j->cap : 256;` with `j->cap` always at least 1 made the pool grow 1, 2, 4, 8 and left the 256 unreachable.
  The result was right, but the line did not say what its author meant. It was changed to `j->cap < 256 ? 256 : 2 * j->cap`, and the
  tests were run again (the allocation counts of the failure test change; no verdict does). Round 3 asked about this line only.
- No finding was made in any round. That is weaker evidence than a list of findings that were judged: the reader ran nothing, and
  the earlier review by the Wolfram AI had passed the programs in which Codex, which ran them, found seven HIGH defects. The fixes
  were tested by running them (above); the review is a second reading of the result.

## For the maintainer, and what the maintainer decided on 2026-12-12

1. **F7, F10 and F13** (the toy's source): applied on 2026-12-12 as `ceb34c0`, with the rebuild of the page, a new
   `PROVENANCE.txt`, the new commit in the three places of the article that name it and in the record of the page, as the
   maintainer decided. The page stays under the pending full review ("full review pending: Gemini, after 2026-12-12 20:48 CST").
   Details: `reviews/toy-repin-ceb34c0-2026-12-12.md`.
2. **The reading of "keeping exactly what it checks"** (F9, the typing of a malformed report): decided, as quoted in F9 above.
3. **A new dependency:** `check_article.c` needs libexpat and `expat.h`, where it needed nothing. Python's own XML reader uses the
   same library, so a machine that runs the site builder has it, but a header may be missing (`libexpat1-dev` on Debian and Ubuntu).
   Nothing else builds the tool: no workflow in `.github/` and no CMake file of the repository refers to `dev/toyweb`.
   Accepted by the maintainer on 2026-12-12 for this development check tool only; `check.sh` and `dev/toyweb/README.md` say how
   the tool finds the library, and the library build does not touch it.
4. **A second round of Codex** on the fixed files, once its quota is back (after 2026-12-18 22:23), if the maintainer wants it.

## What the reviews cannot show

Codex ran the programs but not Chrome, and not on other platforms or with other compilers than GCC and Clang (it cross-built with
MinGW); the Wolfram AI ran nothing. The Chrome part of `check.sh` was run by the author, with the result above. Neither is a proof of
the absence of defects in about 1200 lines of C and shell. The agreement of `check_article` with ElementTree holds for the inputs
tried, by construction (the same library) rather than by proof; that of `check_report` with the Python is deliberately not complete
(F9). The scientific content of the page is not reviewed here: this record concerns the checking tools and the re-pin.
