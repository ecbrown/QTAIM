# Code review, round 2: three changes to the toy's source, and the re-pin of the toy page (a correction of one file)

You review code, not science. The repository is libqtaim, a C library for the quantum theory of atoms in molecules, with a
website and development code under dev/. You cannot run anything. The author's own test results are in results.txt.

## Where this stands

Round 1 of this review (previous-review-and-dispositions.md) answered PASS, with no finding, to the seven questions T1 to T7
below. After it, the author found that one file of the package, native-values-diff.txt, had been made against the wrong base: it
compared the new native values with an older build of the page (from toy commit 5004a72), and so showed differences in a
heading and in nine numbers that are not the change under review. Round 1's answer to T6(d) rested on that file. The file is
corrected: it now compares the page's native values file as committed (built from the toy at ca9a063) with the file rebuilt at
ceb34c0. Everything else in the package is as in round 1.

This round asks you to answer T6 again with the corrected file, and to look once more at the rest, in the light of that. The
background, the rules and the questions are as in round 1, which is repeated here.

## Background

Another reviewer, Codex, which could build and run programs, found three defects in the toy's source (its findings F7, F10 and
F13 are in codex-findings.md, with the patches that it gave). The maintainer decided to apply them. The commit is ceb34c0; the
toy's tip before it was ca9a063. toylc.diff is the whole change of dev/toylc from ca9a063 to ceb34c0. The author applied the
patches as given, wrapped their long lines, added a comment at each change, changed the comment of TOYLC_EINVAL in toylc.h, and
wrote a test of the changes (test_guards.c, which is also in toylc.diff). The toy has been reviewed before at commit 5004a72, and
the page runs it as a WebAssembly module built from these sources.

## What is under review

1. The change of the toy: toylc.diff. The files after the change are inlined whole where the question needs the context:
   toylc_build.c, toylc_eval.c, toylc_drive.c, toylc.h and test_guards.c. uses.txt lists, with line numbers, every use in dev/toylc
   of the fields that the change is about.
2. The re-pin: repin.diff is the change of the page's files against the page as committed (PROVENANCE.txt, the article, the review
   record of the page, and the headers of the three checking programs of dev/toyweb); README.md of dev/toyweb is new and inlined
   whole. generated-heads.txt is the first lines of the two generated assets (the assets themselves, 390 kB each, are not inlined).
   native-values-diff.txt (corrected) is the difference of the native values file, as committed and as rebuilt. nine-files.txt is
   the list of files of dev/toylc that differ between 5004a72, the reviewed commit, and ceb34c0.

## Rules to apply

AGENTS-rules.md is the part of the repository's rules that matters here. In short: C17, with no variable-length arrays, no
_Complex and no threads.h; reentrant, with no mutable global or file-scope state; portable; no warnings at -Wall -Wextra
-Wpedantic -Werror; honest output (a result is reported as computed, never forced, smoothed or filled in, and numbers come from
computations with their provenance); American English and plain prose in comments and documents.

## Questions

T1. F7, toylc_eval.c: the guards test !isfinite where they tested isnan. Is each tested field one that the evaluation fills with a
    finite number in the branch where it is tested; are the fields that are NaN by design still excluded; is there a valid input for
    which a tested field is infinite, so that the change refuses what it should not; do the order of the checks and the return codes
    stay as they were; does the comment of TOYLC_EINVAL in toylc.h say what the code does?
T2. F10, build_drive: the norm of S is formed in a strain only, and the norm of u is required to be finite in the other modes only.
    toylc_drive.c shows what each mode uses. Is every field that a mode uses still checked? Is any field that a mode does not use
    still a reason to refuse by its size? Is the raw check of every entry kept for all modes?
T3. F10, toylc_build: the test of the squares of vp_smooth and of smooth[n] is removed from the general checks; vp_smooth is squared
    in add_source (which checks it where a source acts) and smooth[n] in a Slater function (for which a check is added in the loop
    over the radial functions). uses.txt lists the uses. Is there a use in which a huge but finite value now gives an infinity or a
    NaN without an error? Does every Slater primitive pass the new check? Are the raw checks kept?
T4. test_guards.c: does each of the 16 checks test what its name says? results.txt shows the same file against ca9a063 (5 checks
    fail) and ceb34c0 (none). Is a case missing for a change that the diff makes?
T5. TOY_LC.md (in toylc.diff): is each statement of the new paragraph on the stack borne out by the code?
T6. The re-pin. (a) Are the commit number, the sizes and the sha256 values the same everywhere that they appear (PROVENANCE.txt,
    generated-heads.txt, the article, the record), and the old values those of the earlier record? (b) Do exactly the files that
    the diff changes (toylc_build.c, toylc_eval.c, toylc.h) have new sha256 values in PROVENANCE.txt? (c) The article names the
    commit in three places: does anything else in the article or the record say what the toy refuses or returns, so that the change
    makes it false? (d) **native-values-diff.txt (corrected):** does it support the record's statement that the native values are
    those of ca9a063, the file differing in the line that names the commit and nowhere else? (e) nine-files.txt: does it support
    "the same nine source files"?
T7. dev/toyweb/README.md and the headers of check.sh, check_article.c and check_report.c (in repin.diff): are the statements about
    where libexpat is found accurate? The line "Maintainer, 2026-12-12: ..." in check_report.c is the maintainer's own decision.

## How to answer

- First line, exactly: `VERDICT: PASS` or `VERDICT: CHANGES REQUIRED`. PASS only if there is no finding of severity HIGH or MEDIUM.
- Then the findings, numbered F1, F2, ... in order of severity. Each has: "Fn. [HIGH|MEDIUM|LOW] file: short title"; the exact
  text it concerns, quoted verbatim from an inlined file in a code block; what is wrong, and for which input or path; and the
  smallest change that fixes it. HIGH: a wrong verdict or result, memory-unsafe code, or a breach of a rule above that changes what
  is committed. MEDIUM: a defect that can give a wrong result or a hang under plausible use, or a breach of a rule above. LOW: minor.
- Report no finding about style or taste that AGENTS.md does not ask for. A finding without a verbatim quotation is not a finding.
- Then "Checked and found sound": one line for each of T1 to T7, saying what you read and found right (for T6(d), quote what the
  corrected file shows).
- Then "Not checkable here".
