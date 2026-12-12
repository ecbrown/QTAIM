# Code review: the toy's source change from commit 5004a72 to commit ca9a063 (part D)

You review code, not science. The repository is libqtaim, a C library for the quantum theory of atoms in molecules, with a
website and development code under dev/. The follow-ups below were made on one branch, in four parts; this package holds
one part (the others are reviewed separately), and you judge only what is inlined. Apply the rules of AGENTS.md (inlined
as AGENTS.md); those that matter here are listed below. You cannot run anything. The author's own test results are in
results.txt; where a finding would need a run, or a file that is not inlined, say so under "Not checkable here".

This is round 2. previous-review-and-dispositions.md holds your findings of the earlier round and what the author did
about each (fixed, with the change; or not a defect, with the reason). Check that each fix is right and complete, that
it brought no new defect, and that each rejection is sound; then review the files again as a whole. Do not repeat a
finding that was shown to be unfounded unless the reason given is wrong.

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

The toy is a small C17 module that builds a model electron density with exact atomic surfaces; its nine changed source
files are compiled into the page's WebAssembly module. toy-module-sources.diff is the change of those nine files,
toy-tests-and-cmake.diff the change of its tests, toy-commit-messages.txt the messages of the three commits between the two,
native-values-old-new.txt the 9 numbers of the page's agreement check (of 11365) that differ between a native build before and
after the change.

evidence-excerpts.txt shows lines of the toy's sources that are not in the diff (they did not change) and that the author's answers quote.

## Questions (not exhaustive: report anything else you find)

D1. For each allocation that the diff adds (malloc): is there a free on every return path, and is a failed allocation reported
    as TOYLC_ENOMEM with the caller's state unchanged, as the documentation in the diff says?
D2. The new guards against non-finite and out-of-range inputs: correct, complete, with the right error codes? Does any guard
    refuse an input that was valid before, or leave the caller's state changed after an error?
D3. Reentrancy: is any mutable static or global state added?
D4. VLAs, _Complex, threads.h; undefined behavior (signed overflow, an uninitialized read, aliasing, an out-of-range shift);
    warnings at -Wall -Wextra -Wpedantic.
D5. The message of commit e14cdfe says that results are unchanged. native-values-old-new.txt shows 9 numbers of one case that
    differ in their last digits (at most 3.65e-15 relative). Does the diff explain it, or does it point to a defect?
D6. In WebAssembly an allocation can grow the module's memory. memory.grow keeps every address valid and every byte in place; what
    it replaces is the JavaScript object memory.buffer, so only JavaScript views over the old buffer are affected, not C pointers.
    Does any C code in the diff assume that the size of the memory is fixed, or cache the size of the memory or a base address?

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
- Then "Checked and found sound": one line for each of D1 to D6, saying what you read and found right.
- Then "Not checkable here": what would need a run, or a file that is not inlined.
