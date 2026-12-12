# Code review, round 3: one change since round 2 (part E)

You review code, not science. The repository is libqtaim, a C library for the quantum theory of atoms in molecules, with a
website and development code under dev/. You cannot run anything. The author's test results are in results.txt.

Rounds 1 and 2 of this review (previous-review-and-dispositions.md says what they found) gave PASS for the package. After round 2,
the author found, while judging the answer to hazard H2, that one line of check_report.c did not do what its author meant, and
changed it. This round asks only about that change. The files of the package are those of round 2 except check_report.c, which
differs in that line and in nothing else; check_report.since-round-2.diff is the whole difference.

## The change

Before (round 2), in add_node:

    cap = j->cap ? 2 * j->cap : 256;

After:

    cap = j->cap < 256 ? 256 : 2 * j->cap; /* the pool starts with one node, so 256 is the first growth */

main sets `j.count = j.cap = 1` and allocates one node with calloc before the first call of add_node, so that `j->cap` is 1 on the
first growth. Before the change the pool grew 1, 2, 4, 8, ...; the value 256 could not be reached. After it, the pool grows 256,
512, 1024, ...

## Questions

G1. Is the new line right, for every value of j->cap that can occur (1 at the first growth, then 256 and its doubles)? Can cap *
    sizeof *grown overflow, given the guard on the line above it (`if (j->cap > SIZE_MAX / 2 / sizeof *grown) return ...`)? Does
    the pool keep node 0 and the nodes already made (realloc keeps them)? Does any other line of the file depend on the old growth?
G2. Does the diff change anything else (compare it with the file)? Is the claim "check_report.c differs from the file of round 2 in
    this line and nothing else" borne out by check_report.since-round-2.diff?
G3. results.txt: the tests of the package were run again after this change: the second block in its section 3 lists the tool test; the
    allocation-failure test of section 7 has new counts of allocations (the pool grows less often). Do the results, as they read,
    support that the change did not alter any verdict? (They are the results of the author's runs, not yours.)

## How to answer

- First line, exactly: `VERDICT: PASS` or `VERDICT: CHANGES REQUIRED`. PASS only if there is no finding of severity HIGH or MEDIUM.
- Then the findings, numbered F1, F2, ..., each with: "Fn. [HIGH|MEDIUM|LOW] file: short title"; the exact text it concerns, quoted
  verbatim from an inlined file in a code block; what is wrong, and for which input or path; and the smallest change that fixes it.
- Then "Checked and found sound": one line for each of G1 to G3.
- Then "Not checkable here".
