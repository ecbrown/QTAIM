# State

Live status: read it first, update it last, keep it under 100 lines; earlier handoffs in [HANDOFF.md](HANDOFF.md).

*Updated 2026-12-12 (early morning), at the maintainer's request to bring 1.11.0 to a quick conclusion.*

## Focus

1.11.0 is close: numerics, selector theory with Lean proofs (all 67 headlines approved and recorded), the DIRAC state
verifiers, the whole site realigned. Left: the site merge (the maintainer's table of titles, cards and statuses, then
`docs/`), item 3's merge, one final validation, the version bump, and the release on the maintainer's go. 1.12.0: the
plan in [HANDOFF.md, Part 12](HANDOFF.md#part-12-the-1120-plan).

## Done on dev-1.11.0 (2026-12-11/12)

- Item 0 complete: jets, regions with repairs, the ray port (its number changes accepted by the maintainer),
  allocation
  fixes, custom-executor contract, toy and follow-ups (`1bd414d`); the 13 Wolfram bindings, contexts checked, thread
  defaults `$ProcessorCount` (`2dde330`); the older Lean work as supporting statements; the seat guard fixed.
- Item 4 complete: the opt-in cartoon-seeded critical-point search, bridge only (`463052b`).
- Item 5: the surface law formalized (13 modules, `03b256a`); hash rule hardened (`06f6e1a`); register 1.5 with E7
  and
  E8 (`ec8280a`); all 67 headlines approved and recorded (`083544b`; maintainer: "approve all", "approve the lean").
- Item 6: every site branch and recomputation merged; the maintainer's decisions applied (H3+ 1.81 out, G_{1,4,0},
  the particles title, the plainer essay, the ring wording, rejected findings, the graphics claim removed).
- Concordance (chapter 8, L_chem to the selector) and the parked H2+ Stark and EPR record on dev.

## In flight (2026-12-12)

- Lean: regeneration run (PIDs 531916, 531917, 532000; log `build/check-lean-2026-12-12f.log`). When it passes,
  commit
  `lean/HEADLINES.md`, `STATEMENTS.md`, `axioms.txt`, `QtaimProofs/AxiomsCheck.lean`. If it fails, restore them.
- Final validation of dev: fresh build `build/final-1.11-dev`, full `ctest -j16` (PIDs 740034 and children; log
  `build/final-1.11-dev.log`). Watch `TestQTAIMCallingC.wls` lines 582, 591, 619 (`converged == 1`): dev's C refuses
  a listed attractor that is not a density maximum, the native Wolfram reference does not check it.
- Item 3 (branch of the item 3 agent): COSCI, MP2, CCSDG verifiers final (102/102 equal to the baseline); the SCF
  check (declaration approved 2026-12-12) and its verifier in their last runs. Merge into dev, rerun its tests.
- Site merge agent (worktree branch): cross-page sweeps, the name and path scrub of `reviews/`, the switch to "proved
  in Lean" for the 67; the table `build/research/site-titles-cards-statuses-2026-12-12.md` for the maintainer.
- Started 2026-12-12, deferrable: item 1 (test profile, coverage map, purpose review, Mac/icx), item 2 (item 4's four
  critical-point findings, basin findings 1/4/6, perf, batching, the native attractor check), G_chem U9-U13 in Lean,
  the manual retold selector first with README and CONVENTIONS section 6, register 2.0 reconciliation and nine
  glossary terms. Each on its own worktree branch.
- Review server: launcher PID 1295324 (`build/review-packages/wlai/run_review_guarded.sh`); a file named STOP in
  `build/review-packages/wlai/queue/` ends it.

## To finish 1.11.0, in order

1. Merge the site merge agent's branch; the maintainer decides the table; set titles, cards, statuses in `site.json`.
2. Re-record the reviewed study bundle: a non-preview `--rfwb` build into a docs tree, then
   `tools/import_reviewed_site.py --docs <tree>`; rebuild `docs/` and its text edition (`python
   tools/build_site.py`).
3. Merge item 3; commit the Lean listings; rerun the tests item 3 touches.
4. Version bump to 1.11.0 (header, CMake, CITATION.cff, manual); full suites; NUC and Mac if the maintainer wants
   them.
5. Before any push: scrub names and home paths from the review records (54 files; the site merge agent does it).
6. Tag and push, and upload staged data (`tools/upload.py --go`), only on the maintainer's go.

## Maintainer, 2026-12-12 (low on credits)

- Stopped and deferred to 1.11.1: item 1 (test profile, coverage map, purpose review, Mac/icx), item 2 (item 4's
  four critical-point findings, basin findings 1/4/6, perf, batching, the native attractor check), G_chem U9-U13, the
  manual retold selector first with README and CONVENTIONS section 6, register 2.0 reconciliation and the nine
  glossary terms. Their partial work stays on their worktree branches.
- Item 3 merged (`0e40930`). Deferred to 1.11.1 (maintainer): the verdict change of case d1a8a477 (B3LYP, now
  UNSUPPORTED; stated in the release notes), the packer half of the KS-PBE staging patch (Python; until then the
  packer cannot read v3 receipts), a captured DIRAC PBE case, and the DIRAC routes without a verifier.
- The site table is accepted as proposed; the site merge agent applies it in site.json.
- Release on green (the maintainer's go): once item 3 is merged, the table applied and the final validation green,
  rebuild docs/ and re-record the study bundle, scrub the review records, then tag v1.11.0 (annotated, signed, as
  v1.10.0 on master), push, and upload the staged data. The NUC and Mac runs are deferred to 1.11.1.

## Decisions (2026-12-11/12)

- Reviews: Codex is out until 2026-12-18 22:23; then it re-reads what only the Wolfram AI read (accepted). Wolfram AI
  through `review_submit.sh <pkg> <out> gpt-5.4`. Packages carry no names, emails, home paths, approvals.json,
  STATE.md.
- Proof status: "proved in Lean" for exactly the 67 theorems in `lean/approvals.json`; otherwise "Lean checks the
  proof".
- Hash rule hardened; optional build out of 1.11; Aim modules supporting only; E7 and E8 added.
- The ray port's number changes accepted; the toy change's cause is still to isolate.
- Queue (1.11.x or 1.12): the natural-flow integrator fails on LiH (default falls back to rays); a resume gradient
  that
  scales with length; a forced-stall test; DBL_MAX density matrix gives an infinite occupation with OK; a Windows
  macro
  gate; the README's 1.7.0 "Still open"; a checker warning for blocks without their own assumes; native Wolfram
  mirrors
  of both search drivers (1.12); the research code's AGM clamp, flagship findings.pdf, one-electron page generator.
- Notes for the merge: `build/site-merge-checklist.md` (local) lists every merge, sweep and open item of
  2026-12-11/12.

## Checkouts

- `~/src/QTAIM` on `dev-1.11.0`, far ahead of `origin/dev-1.11.0`; push nothing without the maintainer's go.
- Agent worktrees in `.claude/worktrees/agent-*`; merged ones can be removed once their harness lock is released.
- `TMPDIR` for ecbrown is `/run/media/ecbrown/ssd4t/ecbrown/tmp`.
