# Code review, round 2: a line-by-line reading of check_article.c and check_report.c (part E)

You review code, not science. The repository is libqtaim, a C library for the quantum theory of atoms in molecules, with a
website and development code under dev/. You cannot run anything. The author's own test results are in results.txt.

## Where this stands

previous-review-and-dispositions.md is the answer of round 1 on this package: VERDICT: PASS, with no finding, after a reading of the
whole package against five questions. Round 1 read the files for their general soundness. This round asks for something else: a
closer reading of the two C programs against a fixed list of hazards, with the lines that handle each hazard quoted. The files of
the package are the same as in round 1, except that one comment of check_report.c (above is_space_char) was reworded.
Read prompt.md of round 1 in your own words as follows: the programs replace two Python programs (original-python-article.txt,
original-python-report.txt); check_article.c now uses libexpat; check_report.c reads the JSON of the page's report; the author's
reading of the instruction "keeping exactly what it checks" is stated in dispositions-codex-round1.md (F9).

One remark on round 1: its answer to E4 says that "%d is not used in shell printf". It is used: test_check_tools.sh has
`printf ' a%d=""' "$i"`. The conversion %d is part of POSIX printf. Do not repeat that remark; do read the line.

## Rules to apply

The rules of AGENTS-rules.md: C17; no variable-length arrays, no _Complex, no threads.h; reentrant, with no mutable global or
file-scope state; portable; no warnings at -Wall -Wextra -Wpedantic -Werror; honest output (no value forced, smoothed or made up);
American English in comments and messages.

## The hazards

For each hazard, answer "right" or "defect". A "right" needs the quotation of the lines that make it so, from the inlined file, in a
code block; without the quotation, the hazard counts as not checked. A "defect" follows the format at the end.

check_report.c
- H1. slurp: the growth of the buffer (cap + 1 and the doubling cannot overflow; every failure frees and returns NULL), the
  terminator at buf[n], *len set only on success, the use of ferror.
- H2. add_node and the pool: no pointer into the pool is kept across a realloc (indexes only); node 0 is unused; the first growth
  from the pool of one node; the guard on the size.
- H3. scan_string: control characters, the escapes, "\u" with four hexadecimal digits inside the text, a backslash at the end or
  before a NUL byte, a string that does not end.
- H4. the grammar of a number in parse_value (a leading zero, "-" alone, a digit after ".", the exponent), and what strtod reads
  from the token's first character (can it read past the token?).
- H5. parse_container and parse_value: the depth limit, a missing key, the links of siblings, an empty container, a trailing comma,
  text after the value in main.
- H6. decode: the size of the output buffer against the longest output of any escape, the loop bound, the read of the four
  hexadecimal digits after "\u", the surrogate pair.
- H7. is_key and member: a key compared with its escapes resolved and without strlen; a key with an embedded NUL; the last of a
  repeated key wins; no allocation.
- H8. field and the three kinds of number (K_COUNT, K_METRIC, K_NUMBER): the bounds; null read as infinity for K_METRIC only.
- H9. libm_entry_ok: the walk over four elements by index; an entry with fewer or more; the casts it makes safe.
- H10. write_result: the member "browser" of the page dropped and ours added; a write that fails in the middle or at the close;
  the escaping of the browser text.
- H11. unquote, find_report, trim: the percent-decoding (a "%" near the end; a NUL byte), the regular expression
  `selftest-report\?(\S+) HTTP`, the white space.
- H12. main: every `goto done` and `goto no_memory`: what is freed, and that the status is 1 on each path except the printed PASS;
  the order (the result is written before the fields are read, as the Python did); the message and the status when the console log
  cannot be read; that a report which passes with an infinite difference is rejected.
- H13. the printed figures: the casts to long long (are they inside the range?), "%.*s" with an int length, "%.3g" of infinity.
- H14. undefined behavior or implementation-defined behavior of any kind, and any path to a result that is made up, ignored or
  forced (AGENTS.md: honest output).

check_article.c
- H15. the reading of the file (growth, ferror, a file of exactly 65536 bytes, an empty file) and the casts of lengths.
- H16. check_xml: the parser, "<root>", the pieces, the final call, the error text, the PREFIX offset in the column, the guard on the
  version, that the parser is freed on every path.
- H17. count_text, backticks_outside_code and the scan for fill=" and stroke=": each loop makes progress; the bounds of every
  memcmp; the same result as the regular expressions of original-python-article.txt (`<code>.*?</code>` across lines).
- H18. add_reason: the clamp, the NUL terminator, the cut at 200 bytes; the use of the buffer in main.

check.sh and test_check_tools.sh
- H19. check.sh: every variable that is used before it is set; the quoting of "$WORK", "${LOW[@]}", ${EXPAT_CFLAGS:-} and
  ${EXPAT_LIBS:--lexpat}; set -e and the commands that are expected to fail; the two waits; the kill of $BROWSER and $SERVER, which
  are the processes of the script.
- H20. test_check_tools.sh: each of the cases added since dc390bd (they are the ones in test_check_tools.sh.diff): the command, the
  expected status, and whether it can pass for the wrong reason (for instance, a program that crashed with status 1).

## How to answer

- First line, exactly: `VERDICT: PASS` or `VERDICT: CHANGES REQUIRED`. PASS only if there is no finding of severity HIGH or MEDIUM.
- Then, for each hazard H1 to H20, one entry: "Hn. right" or "Hn. defect", the quoted lines, and one or two sentences.
- Then the defects as findings, numbered F1, F2, ... by severity. Each has: "Fn. [HIGH|MEDIUM|LOW] file: short title"; the exact text it
  concerns, quoted verbatim in a code block; what is wrong, and for which input or path; and the smallest change that fixes it.
  HIGH: a wrong verdict or result, memory-unsafe code, or a breach of a rule above that changes what is committed.
  MEDIUM: a defect that can give a wrong result or a hang under plausible use, or a breach of a rule above.
  LOW: minor.
- Report no finding about style or taste that AGENTS.md does not ask for. A finding without a verbatim quotation is not a finding.
- Then "Not checkable here".
