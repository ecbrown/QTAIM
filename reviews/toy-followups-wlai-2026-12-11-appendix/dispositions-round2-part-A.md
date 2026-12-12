## What the author did about each finding (round 2, part A)

Round 2 repeats F1, F2 and F3 of round 1 on the same grounds. The author's answers of round 1 stand (they are above). This adds what is
new, and a correction of the author's own prompt.

**A correction.** The prompt of rounds 1 and 2 listed, as rule 6 "from AGENTS.md", the sentence "keeping exactly what it checks".
That sentence is not in AGENTS.md. It is part of the instruction under which the ports were made: "Port each to C17, Wolfram Language 15
or plain POSIX shell, keeping exactly what it checks, so that no Python remains committed under dev/." Your findings F1 and F2 cite it
as AGENTS.md's. The prompt of this round says so, quotes the instruction, and gives the author's reading of it. If you read it
differently, the prompt asks you to say how and what in the code follows from that reading.

- F1 [HIGH] check_report.c, `field()` and the booleans: **not a defect; no change.** New in this round:
  1. The statement that the change "prevents the 37 differing verdicts" is not right. Of the 37 cases, 32 concern an entry of the math
     library that is not a name and three numbers, and 5 concern a field of another kind (`pass` as 1 and as null, `dataAbove` as 0,
     `stackPeakCase` as 3, `cases` as true). None can be written by the page (evidence-excerpts.txt, E1 to E4). The proposed change
     would make only the first two of these five pass.
  2. Taking over the Python's duck typing is not harmless. Run on a report in which `pass` is the string "false", with a failed case
     and `overflowTrapped` false, the Python prints "PASS" and ends with status 0, because the string "false" is true in Python
     (`not "false"` is False). The port rejects that report ("the page's report lacks the field pass, or it is of the wrong kind",
     status 1). A port that accepts what the Python accepted by accident would also accept this. (The report is in
     evidence-extra.txt, with both outputs.)
  3. The header of check_report.c now says why it rejects reports whose fields are of another kind (commit e8e8d5b).

- F2 [MEDIUM] check_report.c, `libm_entry_ok`: **not a defect; no change.** The review proposes to accept "numeric-like JSON strings"
  in the three numeric places, "as the Python did". The Python did not: for an entry whose second item is not 0 it evaluates
  `"%s %d/%d (%d ulp)" % tuple(x)`, and `%d` of a string raises TypeError (a traceback, status 1). Nothing in results.txt shows
  an entry with a numeric string that the Python accepted. What the Python accepted, in the DIFF lines of results.txt, is an entry
  whose second item is 0 and which it therefore never examined, and an entry whose name is a number, which `%s` prints. The page
  always writes `[name, number, number, number]` (E4). The case is tested in test_check_tools.sh since round 1.

- F3 [LOW] check_report.c, `find_report`: **not a defect; no change.** The regular expression `selftest-report\?(\S+) HTTP` has a
  literal space before HTTP, as the C has; "any single whitespace character" would find a line that the expression does not, so the
  proposed change widens what is accepted. The log is that of Python's local server, which writes a space.

The verdict of round 2 for part A is CHANGES REQUIRED because of F1 and F2 alone; neither is a defect by the author's reading of the
instruction, and the prompt of round 3 asks the review to judge that reading.
