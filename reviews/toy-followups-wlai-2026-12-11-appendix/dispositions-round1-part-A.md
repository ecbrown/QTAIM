## What the author did about each finding (round 1, part A)

The first submission of this package ended with a service error (HTTP 500) and was submitted again unchanged; the text above is the
second answer. The excerpts of page-check.js that the answers quote are in evidence-excerpts.txt.

- F1 [HIGH] check_report.c, `field()` accepts only true and false for a boolean: **not a defect; deliberate.** The page writes `pass`,
  `dataAbove` and `overflowTrapped` as JavaScript booleans, so the report holds `true` and `false`: `result` is built with
  `pass: false`, `dataAbove: ex.__data_end.value > size` (a comparison), `overflowTrapped: false`; and `result.pass` is assigned
  `result.failed.length === 0 && result.overflowTrapped && ...` (E1 to E3 in evidence-excerpts.txt). A report with the number 1 in
  `pass` was not written by the page. The Python took it for a verdict by accident of duck typing (`not 1` is False) and, for
  `dataAbove`, printed `0` where it prints `True` or `False`; accepting such a report as a PASS would weaken the check, not keep it.
  "Keeping exactly what it checks" is met for every report the page can write: the same figures, the same lines, the same verdict and the
  same JSON in 1517 of the 1554 reports of the differential test, and no report that is well formed differs. The 37 that differ are
  all malformed (a field of another kind, an entry of the math library that is not a name and three numbers, a number that is no
  count); the port rejects them with a message, and the Python accepted them or fell over (a traceback, status 1). The change that the
  review proposes would let a malformed or doctored report pass. No change.

- F2 [MEDIUM] check_report.c, `libm_entry_ok`: **not a defect.** The review says that the Python "accepted numeric-like JSON strings";
  it did not: it formats an entry with `"%s %d/%d (%d ulp)" % tuple(x)`, and `%d` of a string raises TypeError. What it accepted in these
  cases was an entry whose second item is 0 (the entry is then never formatted, so that its content was not looked at), a name that is
  not a string (printed as it was), or a number too large to print as a count. The page writes `[LIBM[f], differ, Math.ceil(n / 15),
  most]` (E4), which is always a string and three numbers. The review also asks for tests of the same malformed cases: the tool test
  had none for the math library, and has now ("a report with a malformed entry of the math library"). No other change.

- F3 [MEDIUM] check_report.c, `find_report`: **not a defect.** It does what the regular expression `selftest-report\?(\S+) HTTP` does: a
  run of characters that are not white space, then a space, then "HTTP". `\S+` is greedy and cannot skip a space, so the regular
  expression, too, finds nothing when something else comes between the report and " HTTP"; the proposed "skip characters until
  ' HTTP'" would find a report that the expression would not, and that is a change of what is checked. The log lines are those of
  Python's local server, `"GET /path?query HTTP/1.1" 404 -`, as before, and the page URL-encodes its report, so that no space is in it.

- Not from the review, found by the author: check_report.c printed "cannot write" when the result file could not be opened, and then
  went on to PASS; the Python stopped at the failed open. **Fixed** (commit 5c74e42): it now ends with 1. A case of test_check_tools.sh
  covers it ("a good report whose result file cannot be written"); the old program ended with 0 on it, the new one with 1. The tool test
  has 39 cases now. The differential test of the report check gives the same result after the change (1517 the same, 37 stricter).
