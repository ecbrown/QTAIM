# Code review: the changes made after the Codex review of the toy page's follow-ups (part E)

You review code, not science. The repository is libqtaim, a C library for the quantum theory of atoms in molecules, with a
website and development code under dev/. This package holds what changed since an earlier reader, and you judge only what is
inlined. You cannot run anything. The author's own test results are in results.txt; where a finding would need a run, or a file
that is not inlined, say so under "Not checkable here".

## Background

The follow-ups to the toy page were reviewed before, in four parts, by a reader of your kind without the means to run programs
(a PASS for each). One of those parts was the port of two checks of dev/toyweb/check.sh from Python to C17: check_article.c and
check_report.c, with a test script, test_check_tools.sh. After that, a second reviewer, Codex, which could build and run programs
in a scratch copy, reviewed the whole branch and answered CHANGES REQUIRED with 14 findings. Its answer is review-codex-round1.md.
The author's judgment of each finding, and what was done, is dispositions-codex-round1.md. Under review now is the result:

- check_article.c, rewritten: its hand-written XML reader is replaced by libexpat (the library that Python's ElementTree uses);
  the rules about "!", "mathvariant", backticks and colors are as before.
- check_report.c, rewritten: the JSON reader and the handling of the report. Findings F3 to F6 and part of F9 are about it.
- check.sh and test_check_tools.sh, changed (check.sh.diff and test_check_tools.sh.diff are the changes; check.sh.txt and
  test_check_tools.sh.txt are the files as they are now; last_cpus.sh.txt is unchanged).
- original-python-article.txt and original-python-report.txt are the two Python programs that the ports replaced, for comparison
  only (they are not committed anywhere under dev/).

The findings F7, F10 and F13 of Codex concern the toy's source in dev/toylc, which is not inlined here and was not changed; the
only question about them is in E5.

## Rules to apply

AGENTS-rules.md is the part of the repository's rules that matters here. In short:

1. Languages: committed general-purpose code is ISO C17 or Wolfram Language 15 only. Shell scripts and CMake files are outside
   this rule. No Python is committed under dev/. (check.sh still runs two Python programs that already exist: the tool
   tools/build_site.py and the standard library's local web server. They are invocations, not code written here.)
2. C: C17; no variable-length arrays, no _Complex, no threads.h; reentrant, with no mutable global or file-scope state; portable
   across gcc, clang and MSVC and across Linux, macOS, the BSDs and Windows (judge the C programs, not the shell scripts' use of
   Linux tools such as taskset); no warnings at -Wall -Wextra -Wpedantic -Werror.
3. Honest output: results are reported as computed, never forced, smoothed or filled in.
4. Processes: kill only processes you started, by their PID, never by name or pattern.
5. American English and plain scientific prose in comments, messages and documents.
6. The instruction under which the ports were made (not a rule of AGENTS.md): "Port each to C17, Wolfram Language 15 or plain
   POSIX shell, keeping exactly what it checks, so that no Python remains committed under dev/." The author reads it as: the port
   examines the same properties of the same inputs as the tool is used on (the article of the toy page; the report that the page
   writes), and prints the same lines; it need not take in a malformed input only because the Python did by accident of its duck
   typing. Codex reads it as bug-for-bug acceptance of whatever the Python accepted. Say how you read it.

## Questions (not exhaustive: report anything else you find)

E1. check_article.c. (a) Does it give the verdict of ElementTree on every article? ElementTree is built on the same libexpat
    (pyexpat, parser created with the separator "}" and the encoding UTF-8 for a str); the Python parsed "<root>" + file + "</root>".
    Check the use of the library here: the creation of the parser, the pieces of at most 65536 bytes and their casts to int, the
    return value of every XML_Parse, the final call, the error message and the guard on the version for the position functions.
    (b) Memory and size_t arithmetic in the reading of the file, in the counts, in the scan for fill=" and stroke=", in add_reason.
    (c) Does each claim of the header and of the success message hold? (F14 of Codex was about the colors.)
E2. check_report.c. (a) For each of F3, F4, F5, F6 of Codex and the null part of F9: is the fix right and complete, and did it bring a
    new defect? (b) The whole file anew: the JSON reader (the pool of nodes and the indexes kept across realloc, the depth limit,
    strings with escapes, numbers), is_key, member (the last of a repeated key, as Python's json.loads), field and the three kinds
    of number, number_of (the whole token to strtod; null as infinity), read_fields, write_result (the failure of a write in the
    middle, or at the close), unquote (a NUL byte), find_report against the regular expression `selftest-report\?(\S+) HTTP`, the flow
    of main and every goto, the casts to long long, the printf formats and the status codes. (c) Is there a path to PASS (status 0)
    in which a field was replaced by a made-up value, a failure of reading, writing or allocation was ignored, or the page's verdict
    was not pass? Is there a path to a crash or an undefined behavior?
E3. check.sh (check.sh.diff, check.sh.txt). The unique folder of each run; the browser started with timeout --kill-after and its
    PID; the version of the browser asked for in a bounded, checked command; the flags for expat; the wait loops and the cleanup
    trap. Can the script hang, kill a process that it did not start, or report PASS when the page did not run? Is anything wrong in
    the shell (quoting, set -e, set -u, the arrays)?
E4. test_check_tools.sh. Does each new case test what its name says? Is a rule that the programs enforce untested? Is it correct
    POSIX sh (the function xs, the command substitutions that contain loops, the printf with %d, the use of $?, mktemp -d, trap)?
E5. dispositions-codex-round1.md. Is each judgment sound? In particular: (a) F9, where the stricter typing of check_report.c was
    kept, with the example of "pass":"false" and a failed case, which the original Python reports as PASS (original-python-report.txt
    ends with `if not r["pass"]: sys.exit("FAIL")`, and the string "false" is true in Python); (b) F7, F10 and F13, which concern the
    toy's source and were not applied here
    because the toy's last commit, its clean state and the hashes of its files are embedded in the page, the article and the records
    of the re-pin, so that a change there is a new re-pin and a new review.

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
- Then "Checked and found sound": one line for each of E1 to E5, saying what you read and found right.
- Then "Not checkable here": what would need a run, or a file that is not inlined.
