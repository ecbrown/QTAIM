# Review record: the Wolfram state verifiers for DIRAC (COSCI, MP2, CCSDG Lambda)

- **Status:** Wolfram AI review (gpt-5.4 through Wolfram AI Access, four rounds, 2026-12-12): the final verdict is
  ACCEPT WITH CHANGES with no blocking finding (the one change is applied). The record is not a site review: nothing here
  is a page whose `review.status` becomes `passed`. Codex did not read this work (its quota ends 2026-12-18 22:23). The
  author's own checks are not a review.
- **Files and SHA-256:**
  - `wolfram/QTAIMDirac.wl`: `89596a3b823accbb0393cbdff72b6dc4074151358d092682e1b39240a55fc2c8`
  - `wolfram/verifiers/VerifyDiracCOSCIState.wls`: `aa6d20b95ae5b646fb4187f703245f34f429d399c9a4a91fd86410826301250b`
  - `wolfram/verifiers/VerifyDiracMP2State.wls`: `89bf5e91ca5c3a94a0aff79d0e06c1d5ea2726bc287b09e7efcfb886269ded4d`
  - `wolfram/verifiers/VerifyDiracCCSDGLambdaState.wls`: `4d5a1d8b2ecfdedb8ce55680dd1b9deb1d0627b57cbf1ddad9b8d2878dd32cf9`
  - `wolfram/verifiers/RunDiracStateCampaign.wls`: `4c9eb2d5dadbcc07c7f5805668c20d63137c5951c9a2a28452ae41a334c491ff`
  - `wolfram/TestQTAIMDiracState.wls`: `5250ce2aa038825a2dc053da0010a796ede224032960f49b3963f7007f573d41`

  Every receipt of the run records the SHA-256 of `QTAIMDirac.wl` (the digest above, in all 102 receipts) and of the
  script that made it. The review of round 4 read the files with the digests above, except `VerifyDiracMP2State.wls`
  (read with SHA-256 `1ad6cc2dc4fece7eb0fdf9229aaec697579dcea0040af748e0f967d77056d1fe`), which changed afterwards by the one
  comment sentence that round 4 asked to reword.
- **Author:** an AI agent (Claude), 2026-12-12, branch `worktree-agent-a29f3f00b0c5b1d2c`, from `dev-1.11.0`.
- **Review package:** `build/review-packages/state-verifiers-wl/` (Git ignores it): the sources, the three Python
  verifiers as `.txt`, the baseline's classification rule and messages, the result tables of the run and `differences.md` (committed as `dirac-state-verifiers-differences.md` in this directory).
  The four review outputs are `build/review-packages/state-verifiers-wl-review-1.md` to `-4.md`.
- **Data:** the archived DIRAC cases of the baseline `build/state-baseline-2026-12-11/` (132 cases), turned into the manifest
  `build/state-wl-2026-12-12/manifest.json` (SHA-256 `acebf80348dd53bbc4ff0fd547b5af19c4890d2da7c77def7b97f94c2d921b7f`; 119
  cases, 277 control records); receipts and tables in `build/state-wl-2026-12-12/out/`.

## What the verifiers claim

A verifier reads a DIRAC checkpoint and a WFX file, rebuilds the native spinor one-particle reduced density matrix (1-RDM) in
the WFX spinor order, runs `qtaim_state_check_rdm` of libqtaim through the bridge and its native Wolfram version, and writes a
receipt that names each acceptance clause with its status and gives two verdicts. The strict verdict (`verdict_strict`) is the
verdict of the Python verifier that the script supersedes. The default verdict keeps a clause that an older or newer file
cannot satisfy apart from a clause that fails. PASS-LIMITED is not PASS: the matrices agree and every other clause holds, and
only six named clauses about the provenance and labeling of the files can be limited or unrecorded. A script exits with status
0 for PASS only and 3 for PASS-LIMITED (2 for FAIL, UNSUPPORTED or NOT-RUN, 1 for a usage error).

The comparison tests the matrix. It does not test that the spinors in the WFX (the primitives and coefficients) are the native
spinors; the Python verifiers did not either. That the C code and the Wolfram code agree is an implementation check. The
native checkpoint and the earlier verdicts of the Python verifiers are the only references that do not come from this code.

## Author's checks (not independent)

### Tests

`TestQTAIMDiracState.wls` has one case for each route (`cosci`, `mp2`, `ccsdg`), registered as
`stack3_wolfram_dirac_state_cosci`, `_mp2` and `_ccsdg`. Each case writes its own HDF5 checkpoint and WFX text, with numbers
that a double represents exactly, and runs the verifier on a fixture that satisfies each clause and on fixtures that violate
it. Each case passed in a fresh kernel through the license-seat guard on the final code. Among the cases:

- the readers: D and E exponents, text that is not a number, a section that must occur once, the KRDM block read row by
  row, the verdict rule, and the rule that only six clauses may be limited (any other clause with that status gives FAIL);
  the command-line number reader refuses what is not a decimal number without evaluating it;
- COSCI: the inactive diagonal, the active block with an imaginary part that is not symmetric, the choice of symmetry and
  root, the provenance clauses, the crossed-state controls, the loader cross-check, the spectral check on AIM-replay evidence;
- MP2: a permuted C1 map, the identity WFX against a permuted native map, an older export without the map, an element off by
  1e-12 and the tolerance cap, a complex density, two irreps without a map, a two-component file, the Kramers-pair matrix
  without the factor one half, and the two spinors of a pair in two blocks;
- CCSDG: a permuted map, a positronic pair between the electron pairs (accepted for native pairs 2 and 1, refused for the
  first two C1 pairs), a checkpoint without the export flags, the newer export with a JSON provenance (also two-component),
  another map, the model X2C-SCF, an element off by 1e-11, the SCF reference offered as the WFX, an unknown basis order.

Mutation checks, to show that the tests can fail: seven copies of the sources, each with one change, were run against the test
of their route, one kernel at a time. Each mutant failed the test that should catch it: the Kramers-pair expansion of the
native Wolfram check without the factor one half, and with the two spinors of a pair in two blocks (both caught by the
disagreement with libqtaim, in `mp2 match`); the electron pairs taken as the first C1 pairs (`ccsdg a positronic pair between the
electron pairs`); the limit rule without its guard (the guard assertion of the readers); the imaginary part of the COSCI active
block transposed (`cosci match`, difference 0.5); the barred spinor before the unbarred one in the CCSDG electron sector
(`ccsdg match`, difference 0.5); and the MP2 C1 map not applied (`mp2 permuted map`, difference 0.5).

The three scripts were also run as separate processes through the guard: COSCI on one state with its 14 crossed controls (PASS,
exit 0, 14 of 14 rejected), MP2 on the case whose older export lists no map (PASS-LIMITED, exit 3), CCSDG on the newer export
(PASS-LIMITED, strict UNSUPPORTED, exit 3), `--tolerance=1;Quit[]` (refused, exit 1) and a missing checkpoint (NOT-RUN, exit 2).

### The campaign over the archived cases

| route | jobs | strict verdict equals the baseline | default verdicts | largest matrix difference |
|---|---|---|---|---|
| COSCI | 79 | 79 of 79 | PASS 79 | 4.4e-16 |
| MP2 | 10 | 10 of 10 | PASS 4, PASS-LIMITED 1, UNSUPPORTED 2, NOT-RUN 3 | 4.3e-19 |
| CCSDG | 13 | 13 of 13 | PASS 1, PASS-LIMITED 12 | 6.9e-18 |

- Where the baseline recorded a matrix difference, this run gives the same number (COSCI 79 of 79; the CCSDG pass; the MP2
  cases with one exception, 1.3e-25, because the baseline value of a failure is the number in its message, with six digits).
- The COSCI spectral check on the 22 AIM replays: PASS in all 22.
- COSCI crossed-state controls: 901, of which 895 are rejected, as in the baseline; the case lists and the rejection statuses
  are identical. The six that are accepted belong to three H3 states whose native energies agree to 2e-13 hartree and whose
  matrices agree to 2e-14 (a degenerate manifold), as in the baseline.
- Wrong-checkpoint controls (a WFX against the checkpoint of another state): 198 (MP2 42, CCSDG 156), none accepted. The
  classification under the strict rule equals the baseline's in all 198. Under the default rule 27 CCSDG controls that the
  Python verifier refused before it compared anything are rejected on the matrix.
- Why 13 verdicts differ between the default and the strict rule, and what each limited clause leaves unverified, is in
  `dirac-state-verifiers-differences.md` in this directory.

### Other checks on the tree

`ctest -LE "wolfram|slow"` on the merged tree: 59 of 59 pass (the state-check tests among them: accessor, 1-RDM, spectral, SCF,
SCF gauge, SCF ties and SCF input, each for libqtaim and the amalgamation). The manual builds and its check passes
(`qtaim_manual_check`). The Python tests of the three tools and of the SCF verifier pass (9 tests). The Python tools carry a
note saying which Wolfram script supersedes each; none is removed.

## Review (Wolfram AI, gpt-5.4, through Wolfram AI Access, 2026-12-12)

Every round read the package that the author built from the files of that time. The reviewer could not run anything.

| round | verdict | what it required | what changed |
|---|---|---|---|
| 1 | ACCEPT WITH CHANGES | the Python sources in the package; the baseline outputs; an account of the wrong-checkpoint controls whose class changes under the default rule; unambiguous wording for the six accepted crossed-state controls | the three Python tools (as `.txt`), the baseline's classification rule and the baseline's messages and numbers were added; section 3 of `differences.md` gives the table of classes and says why 27 CCSDG controls change; "not rejected" became "accepted (the matrix is within the tolerance of the claimed state)" |
| 2 | REJECT | (1) that the default verdict not read as an accepting verdict when provenance clauses are limited; (2) a narrower claim that the Wolfram verifiers make "the same acceptance test"; (3) removal of the unqualified sentence that no control is accepted; (4) no `ToExpression` on the `--tolerance=` flag | (1) scripts exit 0 for PASS only and 3 for PASS-LIMITED; the header of `QTAIMDirac.wl` states that PASS-LIMITED is not PASS and names the six clauses that may be limited; `qtaimDiracVerdict` turns any other clause with that status into a failure (tested); `differences.md` has a clause-by-clause account of what each extension leaves unverified and of the baseline FAIL; (2) the headers of the three Python tools, the three scripts, the manual and the roadmap say that only the strict verdict equals the Python verdict; (3) the sentence is scoped to the wrong-checkpoint controls; (4) `qtaimDiracParseNumber` (a decimal number or a refusal, evaluated only after a pattern match) and `FromDigits`; `qtaimDiracReals` also refuses any character that a decimal number does not have (tested) |
| 3 | ACCEPT WITH CHANGES; every earlier finding resolved, no blocking finding | a test that isolates the factor one half of the MP2 expansion; a CCSDG test with a positronic pair between the electron pairs; an explicit note that the COSCI provenance clause is outside the Python parity | both tests added (and the MP2 test with the two spinors in two blocks); the note added to `differences.md` |
| 4 | ACCEPT WITH CHANGES; no blocking finding | one sentence of the MP2 script header (not of `differences.md`, as the reviewer wrote) said that the agreement of the matrix is "the evidence" that an older export used the native map, which overstates it | reworded: supporting evidence, not a proof, because a density that is invariant under the column permutation would agree under another map |

Round 4 on the final code found: the four findings of round 2 and the three of round 3 resolved; the clause parity of MP2 and
CCSDG (the Python `_read_wfx` and `_native_density` against the Wolfram clauses) faithful in the strict rule, with the
documented extensions only in the default rule; the Fortran-order reshape of the MP2 density, the Kramers-pair expansion, the
C1 map, the electron-sector selection by `shell_id_C1` and the COSCI active-block assembly consistent with the Python
verifiers and tested on fixtures that are not symmetric; the strict-verdict parity, the matrix differences, the control
counts and the six accepted controls supported by the tables; no value forced, smoothed or filled in. The reviewer notes that
the orientation of the reshape of the COSCI roots is tested indirectly.

## Not checked

- That the WFX spinors and primitive coefficients equal the native ones. The SCF reference verifier tests those for an SCF
  state; no verifier does for COSCI, MP2 or CCSDG.
- The routes that no verifier covers: LUCIAREL (6 cases), KR-MCSCF (1), KRCI-GASCIP (12), LUCITA (8), the Z-vector (1).
- Other programs. OpenMolcas, Dalton, LSDalton, PySCF and CP2K come first in the plan for 1.12 (`HANDOFF.md`, Part 12, item 1).
- Agreement of the Wolfram verifier with the Python verifier is shown on the archived cases and on the fixtures of the tests;
  it is not shown for every possible file. A change of the DIRAC export format needs a new case and, if the format is not
  one of those read here, a new clause.
