# Code review: three changes to the toy's source, and the re-pin of the toy page to the new commit

You review code, not science. The repository is libqtaim, a C library for the quantum theory of atoms in molecules, with a
website and development code under dev/. This package holds one commit of the toy (dev/toylc, a test density used by a web
page) and the re-pin of the page to it. You cannot run anything. The author's own test results are in results.txt; where a
finding would need a run, or a file that is not inlined, say so under "Not checkable here".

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
2. The re-pin: repin.diff is the change of the page's files (PROVENANCE.txt, the article, the review record of the page, and
   dev/toyweb/README.md and the headers of the two checking programs, which the maintainer also asked for). generated-heads.txt is
   the first lines of the two generated assets (the assets themselves, 390 kB each, are not inlined). native-values-diff.txt is
   the difference of the native values file between ca9a063 and ceb34c0. nine-files.txt is the list of files of dev/toylc that
   differ between 5004a72, the reviewed commit, and ceb34c0.

## Rules to apply

AGENTS-rules.md is the part of the repository's rules that matters here. In short: C17, with no variable-length arrays, no
_Complex and no threads.h; reentrant, with no mutable global or file-scope state; portable; no warnings at -Wall -Wextra
-Wpedantic -Werror; honest output (a result is reported as computed, never forced, smoothed or filled in, and numbers come from
computations with their provenance); American English and plain prose in comments and documents.

## Questions (not exhaustive: report anything else you find)

T1. F7, toylc_eval.c. The guards of toylc_eval and toylc_eval_jet tested isnan and now test !isfinite. (a) Is each field that is
    tested one that the evaluation fills with a finite number in the branch where it is tested? The code sets some fields to NaN by
    design (on a cusp; for a driven state; for what the order does not fill): is every one of those still excluded, as before?
    (b) Is there an input for which the evaluation is valid and one of the tested fields is infinite, so that the change now
    refuses what it should not? (c) Does the order of the checks, and the return codes (TOYLC_ECUSP before TOYLC_EINVAL), stay as
    they were? (d) Does the comment of TOYLC_EINVAL in toylc.h say what the code now does?
T2. F10, toylc_build.c, build_drive. The norm of S is formed in a strain only, and the norm of u is required to be finite in the
    other modes only. toylc_drive.c shows what each mode uses. Is every field that a mode uses still checked (finite; the bound that
    makes the mode invertible)? Is any field that a mode does not use still a reason to refuse by its size? Is the raw check of
    every entry (finite) kept for all modes?
T3. F10, toylc_build.c, toylc_build. The test of the square of vp_smooth and of smooth[n] is removed from the general checks;
    vp_smooth is squared in add_source, which checks it where a source acts, and smooth[n] is squared in a Slater function, for which
    a check is added in the loop over the radial functions. uses.txt lists the uses. (a) Is there a use in which a huge but finite
    value of either now gives an infinity or a NaN without an error (the evaluation guard of T1 would then be the only one)? (b) Is
    the new check on the Slater smoothing placed where every Slater primitive passes it? (c) Are the raw checks (finite, not
    negative) kept?
T4. test_guards.c. Does each of the 16 checks test what its name says? results.txt shows the output of the same file against ca9a063
    (5 checks fail) and against ceb34c0 (none). Is a case missing for a change that the diff makes?
T5. TOY_LC.md. The paragraph on the stack was replaced as Codex's patch gives it; the author changed 92,096 to 92,080 bytes, the
    figure that GCC 16.2.1 reports for toylc_build at ceb34c0 (results.txt). Is each statement of the new paragraph borne out by the
    code (the local toylc_state in toylc_build, the heap-allocated working states)? Does the page's build.sh, which sets the stack to
    1 MiB, support the sentence on it?
T6. The re-pin. (a) Are the commit number, the sizes and the sha256 values the same everywhere that they appear (PROVENANCE.txt,
    generated-heads.txt, the article, the record), and the old values those of the earlier record? (b) PROVENANCE.txt lists the
    sha256 of each source of the module: do exactly the files that the diff changes (toylc_build.c, toylc_eval.c, toylc.h) have new
    values in repin.diff? (c) The article names the commit in three places. Does anything else in the article, or in the record, say
    what the toy refuses or returns, so that the change makes it false? (d) native-values-diff.txt: does it support the record's
    statement that the native values are those of ca9a063? (e) nine-files.txt: does it support "the same nine source files"?
T7. dev/toyweb/README.md and the headers of check.sh, check_article.c and check_report.c (in repin.diff): are the statements about
    where libexpat is found accurate (the compiler's own paths; EXPAT_CFLAGS and EXPAT_LIBS; that nothing in the library build uses
    it)? The line "Maintainer, 2026-12-12: ..." in the header of check_report.c is the maintainer's own decision, quoted.

## How to answer

- First line, exactly: `VERDICT: PASS` or `VERDICT: CHANGES REQUIRED`. PASS only if there is no finding of severity HIGH or MEDIUM.
- Then the findings, numbered F1, F2, ... in order of severity. Each has: "Fn. [HIGH|MEDIUM|LOW] file: short title"; the exact
  text it concerns, quoted verbatim from an inlined file in a code block (with the line number if you can tell it); what is
  wrong, and for which input or path; and the smallest change that fixes it.
  HIGH: a wrong verdict or result, memory-unsafe code, or a breach of a rule above that changes what is committed.
  MEDIUM: a defect that can give a wrong result or a hang under plausible use, or a breach of a rule above.
  LOW: minor.
- Report no finding about style or taste that AGENTS.md does not ask for. A finding without a verbatim quotation is not a finding.
  Do not repeat the author's own notes, comments or results as findings.
- Then "Checked and found sound": one line for each of T1 to T7, saying what you read and found right.
- Then "Not checkable here": what would need a run, or a file that is not inlined.
