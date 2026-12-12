# The author's judgment of the findings of the Codex review (round 1)

Codex (gpt-6-astra, reasoning effort ultra) reviewed a scratch copy of the branch at its tip before the changes under review
now (commit dc390bd). It could build and run programs there. Its answer is in review-codex-round1.md; the verdict was
CHANGES REQUIRED, with 14 findings. Below, "fixed" means fixed in the files of this package, which are the working tree after
the fixes. Every finding was checked against the code before it was accepted.

## Findings that were real, and what was done

- **F1 [HIGH], signed overflow of a digit counter in the XML reader of check_article.c.** Real. The hand-written XML reader of
  check_article.c is gone: it is replaced by libexpat, the library that Python's xml.etree.ElementTree uses, so that the two give the same
  verdict by construction. No counter of this kind remains.
- **F2 [HIGH], the XML reader gave other verdicts than ElementTree** (namespace values compared as written and not as
  normalized; a default namespace bound to a reserved URI; the limit of 256 attributes; a processing instruction with a colon in
  its target; a namespace URI that holds the character "}" of the separator). Real, for all six inputs of the table. Fixed by the same replacement. The
  differential test against the original Python (85 articles of the site, 62 named faults, 1950 random edits, and the 60 cases that
  Codex saved) gives the same verdict in 2157 of 2157; the first version differed on the six.
- **F3 [HIGH], a damaged report could give PASS** (a repeated "pass": the first one was read, Python's json.loads takes the
  last; a key "pass\u0000ignored" read as "pass"; a NUL byte and text after the JSON; an invalid optional field "smoked"
  taken as absent; an unreadable console log not noticed). Real, each of the five. Fixed: the last member of a name is the one
  read; a key is compared with its escapes resolved and its length kept (no strlen); the text is parsed with its length, so that text
  after a NUL byte is an error; "smoked" is optional but a count if it is there; a console log that cannot be read ends the check with 1.
  The old and the new program were run on each case: the old ended with 0, the new ends with 1 (results.txt).
- **F4 [HIGH], number tokens cut at 63 characters; the bound of a count applied to a difference.** Real. Fixed: strtod reads the
  whole token; there are three kinds of number (a count, finite and below 9e18; a metric, finite or null; any finite number). A
  count written as 1.(70 zeros)e4 prints 10000 (it printed 1); a relative difference of 1e20 is accepted.
- **F5 [HIGH], an allocation that failed was replaced by a made-up value, and the check still passed.** Real. Fixed: the keys
  asked for are compared without allocating; every other allocation that fails ends with a message and with status 1 (no empty
  string is put in its place). Tested by failing each allocation in turn, with every realloc moving its block, under
  AddressSanitizer and UndefinedBehaviorSanitizer (alloc_harness.c, alloc_inject.sh in the record): the old program passed after a
  failed allocation in 148 of 172 runs, the new one in none of 15 (and none of 21 on the real report), with no leak and no
  sanitizer report.
- **F6 [HIGH], a write of the result file that failed could still give PASS** (fclose succeeded after an earlier buffered
  write had failed; seen with a result of 4097 bytes written to /dev/full). Real. Fixed: ferror is read before fclose, and both
  count. A test case writes a result of exactly 4097 bytes to /dev/full; the old program ended with 0, the new one with 1.
- **F8 [HIGH], two runs of check.sh used one folder and could read each other's report.** Real, and older than the follow-ups.
  Fixed: each run makes a folder of its own, build/toyweb-check.XXXXXX with mktemp, names it first, and does not remove it.
- **F11 [MEDIUM], `timeout 1800` does not bound a browser that ignores the first signal; the browser's version was asked for
  without a limit, and its failure hidden.** Real, and older than the follow-ups. Fixed: `timeout --kill-after=5 1800`; the
  version is asked for in a separate, checked command with `timeout --kill-after=5 10`.
- **F12 [MEDIUM], the test of last_cpus.sh was gated on `taskset -c 0-3 true`, which succeeds when only one of the four
  processors is allowed.** Real. Fixed: each of the processors 0 to 3 is asked for alone.
- **F14 [LOW], the claim that every fill and stroke is "#rrggbb" or "none" is wider than the check, which looks for the
  spellings fill="..." and stroke="..." only.** Real; the original Python had the same limit and it is kept. Fixed: the header
  and the success message say "so spelled".

## Findings that were partly accepted

- **F9 [MEDIUM], the port is stricter than the Python on a malformed report, and a failing report whose relative difference is
  infinite was not saved.** Two parts. (a) The page can write a failing report with "maxRel": null (JSON.stringify of Infinity). The
  Python saved the report first, and then stopped with a traceback. Accepted and fixed: the port saves the report before it looks at
  the fields, reads null as infinity for the two differences, prints "inf", and rejects a report that passes with an infinite difference
  (it contradicts itself). (b) The stricter typing (a flag that is a number or a string, an entry of the table of the math library
  that is not a name and three numbers) is kept. The instruction for the port was "keeping exactly what it checks"; the author reads it
  as keeping the checks of the same inputs that the tool is used on, and not as accepting a malformed report because the Python's
  duck typing did. Example: with "pass":"false" and a failed case, the original Python prints PASS and ends with 0; the port
  rejects the report. Codex reads the instruction as bug-for-bug acceptance. This is left to the maintainer.

## Findings about the toy's source, not applied

dev/toylc is not changed by this work: its last commit and its clean state are embedded in the module, the article and the records
of the re-pin, so a change there is a new re-pin and a new review. Codex's patches are saved in the record.

- **F7 [HIGH]**, toylc_eval.c: the new guards test isnan and let an infinite derivative through (the example of Codex returns
  TOYLC_OK with ten infinite derivatives). Not applied. The infinities come from an overflow that was there before.
- **F10 [MEDIUM]**, toylc_build.c: some of the new range checks refuse finite parameters of a quantity that the chosen model does not
  use. Not applied.
- **F13 [LOW]**, TOY_LC.md: the figure for the stack of the construction (66 KB) is stale; GCC reports 92096 bytes for toylc_build
  alone. Not applied. The page measures its own peak (285616 bytes in its largest case, of 1048576).

## Found by the author while fixing

- check_report.c printed "is not a JSON object" for a failed allocation too, and an allocation failure of its first block fell into the
  same message; both now say "out of memory". Its own test of finiteness is replaced by the isfinite of math.h.
- check.sh stopped without a word when neither Chrome nor Chromium was found (set -e at the assignment); it now says so.
  check.sh passes -B to the Python that it starts, so that it writes no bytecode files beside the tools.
