# Code review: the ports of the checks of dev/toyweb/check.sh to C17 (part A)

You review code, not science. The repository is libqtaim, a C library for the quantum theory of atoms in molecules, with a
website and development code under dev/. The follow-ups below were made on one branch, in four parts; this package holds
one part (the others are reviewed separately), and you judge only what is inlined. Apply the rules of AGENTS.md (inlined
as AGENTS.md); those that matter here are listed below. You cannot run anything. The author's own test results are in
results.txt; where a finding would need a run, or a file that is not inlined, say so under "Not checkable here".

This is round 3. previous-review-and-dispositions.md holds your findings of the earlier round and what the author did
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

A correction, made in round 3. Rounds 1 and 2 listed the next sentence as a rule of AGENTS.md. It is not in AGENTS.md. It is the
instruction under which the ports of part A were made, and it reads: "Port each to C17, Wolfram Language 15 or plain POSIX shell,
keeping exactly what it checks, so that no Python remains committed under dev/."

6. (the instruction, not a rule of AGENTS.md.) The author's reading: a port keeps the checks, that is, it examines the same properties
   of the same inputs as the tool is used on (here, the article of the toy page, and the report that the page writes), and it prints
   the same lines. It does not have to take in an input that is outside that use only because the Python took it in by accident.
   Report a stricter handling of such an input as a defect only if it can make the port give a wrong verdict, or refuse a report that
   the page can write. If you read the instruction differently, say how, and say what in the code follows from your reading.

## What is under review

Before, check.sh held two of its checks as Python; the removed Python is in check.sh.diff (lines that begin with "-").
- check_article.c replaces the first Python block (step "2. the article"). It must accept exactly the files that the Python
  accepted and reject the others. The Python parsed "<root>" + file + "</root>" with xml.etree.ElementTree
  (namespace-aware), counted "!" and "mathvariant", counted the backticks left after removing each <code>...</code>, and
  checked every fill=" and stroke=" value.
- check_report.c replaces the last Python block (the end of step 3). It finds the page's report in the log of the local
  server, URL-decodes it, parses the JSON, writes it with the browser added, prints figures, and ends with status 1
  unless the page's own verdict is pass.
- last_cpus.sh replaces a one-line Python call; test_check_tools.sh is new and tests the three programs; check.sh.txt is
  check.sh as it is now, and check.sh.diff is the change.

evidence-excerpts.txt shows the lines of page-check.js, the script that writes the report, that the author's answers quote.
evidence-extra.txt shows the original Python block and this port on one report that the page cannot write.

## Questions (not exhaustive: report anything else you find)

A1. check_article.c. Is there an input that it accepts and ElementTree would reject, or the reverse? Look at: the check of
    characters and UTF-8, names, attribute syntax and repeated attributes (also by expanded name), xmlns declarations and
    prefixes, the five predefined entities and numeric character references, "]]>" in text, comments, CDATA, processing
    instructions, an XML declaration inside the root, content after the root. (A "!" anywhere makes the rules fail anyway,
    and comments and CDATA contain one, so only the verdict matters.) Do the regular-expression rules of the Python
    (`<code>.*?</code>` across lines; `fill="` and `stroke="` at any place, value up to the next quote) match what the C does?
A2. Memory safety and arithmetic in check_article.c and check_report.c: every index and length (size_t), decode() used only
    on valid UTF-8, the fixed array of 256 attributes, realloc growth and any pointer or index kept across it, snprintf
    truncation, strtod, casts of lengths to int, the JSON parser's depth limit, use after free, leaks on every return path.
A3. check_report.c against the Python it replaced: the lines printed and their formats, the exit status, the percent-decoding
    (as urllib.parse.unquote does it), find_report against the regular expression `selftest-report\?(\S+) HTTP`, the strictness
    of the JSON reading, the file written (one space of indent, as json.dump(indent=1)). results.txt lists 37 of 1554 cases
    in which the port is stricter than the Python on a malformed report: is that acceptable, or a defect?
A4. test_check_tools.sh. Does each case test what its name says? Is a case missing for a rule that the programs enforce? Is the
    script correct POSIX sh (quoting, $?, set -u, mktemp -d, trap, the printf with an octal escape)?
A5. check.sh. The wait loops, the cleanup trap and each PID it kills, quoting, the interplay with set -e, the reading of the
    server's port from its first line (python3 -I -u -m http.server 0), the choice of -E -s for build_site.py. Can the script
    hang, kill a process that it did not start, or report PASS when the page did not run?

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
- Then "Checked and found sound": one line for each of A1 to A5, saying what you read and found right.
- Then "Not checkable here": what would need a run, or a file that is not inlined.
