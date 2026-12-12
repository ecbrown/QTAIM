# Code review: the page script and the re-pin of the toy page (parts B and C)

You review code, not science. The repository is libqtaim, a C library for the quantum theory of atoms in molecules, with a
website and development code under dev/. The follow-ups below were made on one branch, in four parts; this package holds
one part (the others are reviewed separately), and you judge only what is inlined. Apply the rules of AGENTS.md (inlined
as AGENTS.md); those that matter here are listed below. You cannot run anything. The author's own test results are in
results.txt; where a finding would need a run, or a file that is not inlined, say so under "Not checkable here".

## Rules to apply (from AGENTS.md)

1. Languages: committed general-purpose code is ISO C17 or Wolfram Language 15 only. Shell scripts and CMake files are
   outside this rule. No Python is committed under dev/. (check.sh still runs two Python programs that already exist: the
   tool tools/build_site.py and the standard library's local web server. They are invocations, not code written here.)
2. C: C17; no variable-length arrays, no _Complex, no threads.h; reentrant, with no mutable global or file-scope state;
   portable across gcc, clang and MSVC and across Linux, macOS, the BSDs and Windows (judge the C programs, not the shell
   scripts' use of Linux tools such as taskset); no warnings at -Wall -Wextra -Wpedantic -Werror.
3. Honest output: results are reported as computed, never forced, smoothed or filled in. Numbers come from computations
   with their provenance; no value is typed in.
4. Processes: kill only processes you started, by their PID, never by name or pattern.
5. American English and plain scientific prose in comments, messages and documents; no slogans.
6. A tool that is ported keeps what it checked ("keeping exactly what it checks") and its output lines.

## What is under review

B. page-check.js (page-check.js.diff, and the whole file page-check.js.txt). The change makes the page's view of the module's
   stack memory anew in each case, because the toy now allocates and WebAssembly memory can then grow, which detaches the
   buffer that an older view was made over. page-core-excerpt.txt shows how the page's other script takes its views.
C. The re-pin of the page to a newer commit of the toy: build-and-sources.diff (build.sh, tw_exact.c, tw_native.c),
   provenance-and-notice.diff (PROVENANCE.txt and NOTICE.txt, which build.sh writes), generated-assets-heads.txt (the
   generated assets are 390 kB each and are not inlined), build.sh.txt (the whole script).

## Questions (not exhaustive: report anything else you find)

B1. Is the change to page-check.js correct and complete? Name every place in page-check.js (and, from the excerpt,
    page-core.js) where a typed-array view over ex.memory.buffer is held across a call into the module that may grow the memory.
B2. Is the stack really the first `size` bytes of the memory, so that new Uint8Array(ex.memory.buffer, 0, size) is valid after
    a growth? Is the comment in the new code true?
C1. Do the PROVENANCE.txt and NOTICE.txt diffs agree with each other, with build.sh and with generated-assets-heads.txt (counts,
    the wording about the source being public, dates, the compiler versions)? Does anything in the diffs contradict results.txt?
C2. Is the build as reproducible as the comments say (-ffile-prefix-map, TOY_COMMIT from git, "+modified")? Are the comments of
    build.sh true? Is `double(*const tables[8])[2]` valid C17 and the same in meaning as the declaration it replaces?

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
- Then "Checked and found sound": one line for each of B1, B2, C1 and C2, saying what you read and found right.
- Then "Not checkable here": what would need a run, or a file that is not inlined.
