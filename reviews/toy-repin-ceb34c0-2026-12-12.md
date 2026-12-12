# The toy page re-pinned to dev/toylc at ceb34c0, with the three changes of the Codex review: record, 2026-12-12

**What was done.** The maintainer decided on 2026-12-12 to apply the three patches that Codex gave in its review of 2026-12-11
(F7, F10 and F13 of `reviews/toy-followups-codex-2026-12-11.md`). They are commit `ceb34c0` of `dev/toylc`. The module and the
native values were rebuilt from it (`24dd9d5`), and the page, the article and the records name it. The Wolfram AI (Wolfram AI
Access, model `gpt-5.4`) read the change and the re-pin in two rounds and answered **PASS** each time, with no finding. The full
review of the page waits for Codex, after 2026-12-18 22:23, when its quota returns; this record does not replace it.

The same decision also settled two other points of the Codex review: the port of the report check keeps its strictness, and
libexpat is accepted for the development tool `check_article.c`. They are in `295df6b` and in the Codex record.

## The change of the toy, `ceb34c0`

Codex's patches apply as given. The author wrapped their long lines at 120 columns, put a comment at each change, changed the
comment of `TOYLC_EINVAL` in `toylc.h` ("results" among what can be out of range or non-finite), and added a test.

- **F7, `toylc_eval.c`.** `toylc_eval` and `toylc_eval_jet` tested their results with `isnan`, so that a derivative that overflowed
  came back with `TOYLC_OK`. They test `isfinite`, on the same fields as before; the fields that are NaN by design (on a cusp;
  `lapL`, `GL` and `KL` of a driven state; what the order does not fill) are still not asked, and `TOYLC_ECUSP` is still returned
  before `TOYLC_EINVAL`. One Gaussian at infinite c with the exponent 1e70: the jets of order 6 had 22 entries that were not finite
  and the status `TOYLC_OK`; the status is now `TOYLC_EINVAL`.
- **F10, `toylc_build.c`.** The checks refused finite parameters of a quantity that the model does not use. In `build_drive` the
  norm of S is formed in a strain only, and the norm of u is required to be finite in the other modes only; the entries of both stay
  finite in every mode. The squares of `vp_smooth` and of `smooth[n]` are no longer asked for every state: `vp_smooth` is squared in
  `add_source`, which checks it where a source acts, and `smooth[n]` is squared in a Slater function, where a check is added. A
  rotation with `S[3] = DBL_MAX`, a strain with `u = DBL_MAX`, Gaussians with a smoothing length of 1e200, and a state with no vector
  potential and `vp_smooth = 1e200` build now; they were refused. A shift with `u = DBL_MAX`, a strain with `S[0] = DBL_MAX`, a Slater
  with a smoothing length of 1e200 and a hyperfine source with `vp_smooth = 1e200` are still refused.
- **F13, `TOY_LC.md`.** The paragraph on the stack no longer gives 66 KB for `toylc_build_delta`, which predates the local
  `toylc_state` that `toylc_build` keeps to leave the caller's state unchanged on error. GCC 16.2.1 with `-O2 -ffp-contract=off
  -fstack-usage` reports 92,080 bytes for `toylc_build` alone (Codex measured 92,096 before the wraps). **The paragraph goes with
  the figures that the old one gave for evaluation (64 KB static, 200 KB driven), `toylc_flow_map` (155 KB) and
  `toylc_qfield_build` (143 KB). Those were not measured again.** The page measures its own peak: 285,616 bytes in its largest case,
  of its 1,048,576.
- **`test/test_guards.c`** (new, in `CMakeLists.txt`): 16 checks, one case each. Run against the toy as it was at `ca9a063`, 5 fail
  (the four cases above that must build, and the jets of the exponent 1e70); against `ceb34c0`, none. The others are controls that
  the change must not move. There is no check of the guard of the point evaluation `toylc_eval` itself: its overflow cannot be
  reached from the exponent, because `toylc_build` refuses an exponent of about 3e102 and more before a third derivative overflows
  (probed: at 1e102 it is 5e306). The guard has the form of the one of the jets, and the 12 tests and the page run it on finite
  values.

## The re-pin, `24dd9d5`

| | at `5004a72` (the reviews) | at `ca9a063` | at `ceb34c0` (the page now) |
|---|---|---|---|
| module | 290487 bytes, `1dce7df8...` | 309684 bytes, `7417436779307efb7c060ef2b04ce4b5949e94a2af844c9289aa20c55327fd19` | 310958 bytes, `f6686abe32fb1f83500420b0208693e31f86320ae6b0e265563625642764dd4a` |
| `toylc-native.js` | `30fd900f...` | `8253a66ecd949d55d2e43fd780e8596dd854778d95f7d7cddadc9465be4d907e` | `279cc1bd8d2ae6d8b23d3db42ac97fe0d8d83a401b3aca8e1333f0c0f79a866d` |

The native values are those of `ca9a063`: the file differs in its third line, which names the commit, and nowhere else. The module
is 1274 bytes larger (the new tests). Three of the sha256 values in `PROVENANCE.txt` change, those of `toylc_build.c`,
`toylc_eval.c` and `toylc.h`; all 24 check (`sha256sum -c`). The toy differs from `5004a72` in the same nine source files as
`ca9a063` did. The article names the commit in three places, and these are the only change to it; the Realignment entry of
`reviews/research-toy-lchem.md` is updated with the values above. Two sentences of the article speak of what the toy refuses, and
the change makes neither false: "Where the toy refuses a designation, the explorer says so", which the change narrows; and, in the
section on the quantum nuclei, "Only Gaussian functions; a magnetic field, a motion or Slater functions are refused", which is a
refusal of that builder and not of the checks that the change moves.

## Checks

Run by the author on the committed files; the times are those of a machine at a load average of about 200, others' tests included.

- The toy's own tests: 12 of 12 pass (the 11 of before and `toylc_guards`), at `-Wpedantic -Werror` with gcc 16.2.1, with no
  warning in the build.
- `test_guards.c`: 16 checks; 5 fail at `ca9a063`, none at `ceb34c0` (`results.txt` in the appendix, section 2).
- `dev/toyweb/check.sh smoke`, Google Chrome 159.0.8154.58: a fresh build equal to the assets; 11365 values in 46 cases, 0 outside
  their guard; the largest use of the stack 285,616 bytes; an overflow traps; 213 controls moved; 0 errors in the page; PASS.
- The tool test of `dev/toyweb`: 62 cases, each goes the way it should.

## The review by the Wolfram AI

The reviewer is the model `gpt-5.4` of Wolfram AI Access, through the review server of the project. No run needed the fallback
to `gpt-5-mini`. What was sent: the diff of `dev/toylc` from `ca9a063` to `ceb34c0`; `toylc_build.c`, `toylc_eval.c`,
`toylc_drive.c`, `toylc.h` and `test_guards.c` whole; a list of every use in `dev/toylc` of the fields that the change is about;
Codex's three findings and its patches; the diff of the page's files (`PROVENANCE.txt`, the article, the record, the headers of the
checking programs) and the new `README.md`; the first lines of the two generated assets; the list of the nine files; the rules of
`AGENTS.md` that apply; and the test results. A search of the package before each submission found no name, account, address or
home folder in it.

| Round | What it asked | Verdict |
|---|---|---|
| 1 | seven questions: T1 the guards of the evaluation, T2 `build_drive`, T3 the squares of `vp_smooth` and `smooth[n]`, T4 the test, T5 the stack paragraph, T6 the re-pin (a to e), T7 the note on libexpat | **PASS**, no finding (9 s) |
| 2 | the same questions, after the author found that one file of round 1 had a wrong base | **PASS**, no finding (the answer to T6(d) quotes the corrected file) |

One file of round 1 was wrong. `native-values-diff.txt` compared the native values with the page's file at the git commit
`ca9a063`, which holds the page as built from the toy at `5004a72` (the page was re-pinned after that commit, in `613883a`), so
that it showed a changed heading and nine numbers that are not the change under review. The reviewer's answer to T6(d) rested on
it and spoke of "tiny unchanged-data formatting diffs". The author found it when reading the answer. The file was made again against
the page as committed, and round 2 read it: one changed line, the one that names the commit. Both versions are in the appendix.

No finding in two rounds is weaker evidence than a list of findings that were judged: the reviewer ran nothing, and the earlier
review of the checking programs by the Wolfram AI had passed code in which Codex, which ran it, found seven HIGH defects. What
supports the change is above all that it was run: the 12 tests, the test of the change before and after, and the page in Chrome.

## For the maintainer

1. **Merge without a rebase or a squash.** The page, its module, the article and the records name the toy by the id of its last
   commit, `ceb34c0`, and `check.sh` step 1 derives that id from the history of `dev/toylc`. A rebase or a squash of the commits
   changes the id and breaks step 1, by design.
2. **The full review of the page** is pending (Codex, after 2026-12-18 22:23, when its quota is back). It now covers the toy at `ceb34c0`.
3. **The stack figures** for evaluation, `toylc_flow_map` and `toylc_qfield_build` are gone from `TOY_LC.md` and not re-measured.
4. **A second round of Codex** on the fixed files and on this change, once its quota is back (after 2026-12-18 22:23), if wanted.

The appendix is `reviews/toy-repin-ceb34c0-2026-12-12-appendix/`: the prompts and the answers of both rounds, the file of round 1
with the wrong base and the corrected one, and the results as the reviewer saw them.
