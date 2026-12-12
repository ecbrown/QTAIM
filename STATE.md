# State

Live status: read it first, update it last, keep it under 100 lines; earlier handoffs in [HANDOFF.md](HANDOFF.md).

*Updated 2026-12-11 (late).*

## Focus

1.11.0 (maintainer, 2026-12-11): numerics; selector theory with Lean proofs, surface law and 𝒢_chem beyond it; the
DIRAC state verifiers (rest of HANDOFF Part 1); the manual retold selector first; the whole site realigned; then
version bump, full suites, NUC and Mac, docs, tag and push on a go. Lean approvals beyond the 17 recorded wait for a
point release after 1.11.0, which the maintainer takes up with other agents ("i will come back with other agents at a
point release"); until then every unrecorded statement is cited as "Lean checks the proof", never "proved in Lean".
1.12.0: the plan in [HANDOFF.md, Part 12](HANDOFF.md#part-12-the-1120-plan) (adopted 2026-12-11).

## Open

0. **Close the cleanup.** Landed: snapshot merge, Wolfram patch, docs; branches pruned (backups in
   `~/src/.backup/QTAIM-{refs,worktrees}-2026-12-11/`); roadmap; CITATION.cff. `merge-item0` (`build/merge-item0`,
   not yet on dev) holds the jets (API approved), toy, dev/toylc, dev/toyweb, dev/toynb, the ray port (`679aef8`),
   the regions fixes, the worker-allocation extract (`6bf321f`) and the custom-executor contract. Next there (merge
   agent): the maintainer's sentence in the toy post ("I checked all assumptions, proofs, results, text, and
   values."); merge dev in; full ctest with the slow list (record the 13th exact-basin case, the 3e-6 pitchfork) and
   the Wolfram calling test; then merge into dev. In worktrees: the 13 fix171-wl bindings (mid-merge, defaults
   `$ProcessorCount`); the toyweb follow-ups (rename the static `finite` in check_report.c); the Lean fork,
   dev-1.8.0-lean (35 commits) and 2.0's five Aim modules, with a decision file for the point release (the optional
   build, the old approval records, re-approvals). To 1.12: dev-1.8.0-open, dev/integrator, the ports (Part 12, 5).
1. **Optimize the tests** (in progress). Done: RelWithDebInfo, every processor, surgical splits, one serial check per
   kernel, a coverage build, change-based selection; GCC 1359 s before, 1162 s now. Next: profile the conventions
   test; a whole-suite coverage map; review each test's purpose (removal needs an OK); the new loop on Mac and icx.
3. **State identification for every QC program** (plan approved 2026-12-11; the programs, DIRAC first, are in the
   roadmap). In: accessor, spinor 1-RDM and spectral checks, Wolfram half, findings 3 and 2. Next: verifiers for
   COSCI, MP2, CCSDG on the archived cases (baseline `build/state-baseline-2026-12-11/SUMMARY.md`: 895 of 901
   crossed controls rejected, the 6 degenerate H3 ones not); the SCF check (typed KS-PBE logic); then the programs.

## Queue (in order)

2. **Basin integration.** In: load balancing, product cutoff, kernel restructure (bit for bit), screening at e^-60
   in C and the Wolfram reference (`5b55e0b`). Uncommitted in the main checkout: the Wolfram thread defaults and test
   calls set to `$ProcessorCount` (maintainer: "make the thread-count change"); commit after a Wolfram suite rerun.
   Next: `perf annotate`; points in batches; surface-model brackets (bit-identical form first); findings 1, 4, 6.
4. **Cholesky and basis reduction.** Experiment done (`build/item4-cartoon-2026-12-11/`). In 1.11.0: an opt-in
   cartoon-seeded critical-point search (exact Newton, persistence guarantee, danger zones, Poincare-Hopf
   fallback); its agent is finishing the review.
5. **Selector theory.** Recorded approvals: 17 (headlines 1 to 15, 17 and 18). For the point release:
   - headline 16 (its hash changed with a spelling fix) and headlines 19 to 64 ("approve all" given); 29 of them
     need their new `assumes` and `not` lines approved (branch `worktree-agent-ad5ba36849f62c4fa`), and 25, 30
     and 35 corrected plain words (report `build/research/headline-assumes-not-2026-12-11.md`);
   - the surface law's first part (sheet `build/research/surface-law-part1-approval-2026-12-11.md`);
   - the rigidity result and combined law (agent), and the Lean fork's decisions.
   Then one full checker run (it fails until those 29 blocks have their lines) and the records. Done: the plain-word
   corrections of the independent review (`f94391b`); HANDOFF Part 11 corrected after Codex (`98b0b3d`). Queue: a
   checker warning for a theorem with hypotheses and no `assumes` line of its own.
6. **Realign the site, manuals and documents** (maintainer, carte blanche). Ten site agents in worktrees; first
   reviews, Wolfram AI second reads and many Codex full reviews done; checklist `build/site-merge-checklist.md`.
   Maintainer: keep H3+'s "1.81" out; the new particles title; 𝒢_{1,4,0} for the conformal multipole bundle
   (CONVENTIONS `58350b4`; pages by their agents). At the merge: titles, cards and statuses to the maintainer
   before docs are rebuilt; the proof-status sweep; spelling; the identity's hypotheses; the footer; the openings;
   an editorial pass on the hypothesis ledgers. Then the manual retold selector first, README, the Lean headlines.
- **Concordance (from 1.12):** on dev (`851e069`): chapter 8 and the ℒ_chem-to-selector derivation, checked against
  the page images (gpt-5.4) and reviewed by Codex (findings applied; a gpt-5.4 read of them is running). The H₂⁺
  Stark and EPR experiment is parked in `concordance/h2p-stark-epr.md` (rfwb branch `work/h2p-spectroscopy`).
- Where H₂⁺/HD⁺ stands on the ladder to full `L_chem`; docs, site and code in sync.
- Better starting values, never final numbers (maintainer): coarse sampling seeds the fine integration.
- Site caching: pages on GitHub Pages (10-minute cache); scene data from the data host via Caddy (keep CORS).
- Harness readiness (maintainer): presets, sanitizers, clang-tidy, fuzzing, JUnit, timings; CI needs a go.
- Port the other Python tools in `tools/` (37 files, about 15,500 lines) to C or Wolfram Language.

## Checkouts and branches

- `~/src/QTAIM` is on `dev-1.11.0`, ahead of `origin/dev-1.11.0`; push nothing without the maintainer's go. Local
  `master` is at `52ab39c`; `origin/master` is v1.10.0 (`e7f7a18`).
- Agent worktrees: `.claude/worktrees/agent-*` on branches `worktree-agent-*`; merge each after its review, then
  remove it. `build/merge-item0` is item 0's worktree.
- Saved work: `~/src/.backup/QTAIM-worktrees-2026-12-11/` and `~/src/.backup/QTAIM-main-checkout-2026-12-11/`.
- `lean/.lake`, `lean/LEDGER.md` and `lean/ledger.json` show as untracked until the merge brings `lean/.gitignore`.
- Until reboot: profiling on (`perf_event_paranoid=1`, `ptrace_scope=0`); the NVIDIA driver is mismatched.

## Running processes

- The Wolfram AI review server: launcher PID 1295324 (`build/review-packages/wlai/run_review_guarded.sh`), one
  Wolfram seat; a file named STOP in `build/review-packages/wlai/queue/` ends it after the current batch.
- Background agents of this session: ten site agents, the merge agent, the bindings, the toyweb follow-ups, the
  cartoon-seeded search, the rigidity proofs, the 29 headline lines, the Lean fork, the H₂⁺ spectroscopy and the
  concordance. They commit only to their own branches. Review scratch is in the session scratchpad (tmpfs): copy
  what matters to `build/review-packages/` before a reboot.

## Decisions (2026-12-11)

- Reviews: Codex is out until 2026-12-18 22:23 (an uncapped fan-out used it up). Maintainer: no review waits; the
  Wolfram AI review server takes them (`review_submit.sh <pkg> <out> gpt-5.4`; gpt-5-mini on a rate limit). After
  the reset, Codex re-reads everything only the Wolfram AI read (accepted). Review packages carry no personal names,
  email addresses, home paths, `lean/approvals.json` or `STATE.md`.
- Tests are surgical: one feature or case each, built against libqtaim and the amalgamation.
- `TMPDIR` for ecbrown is `/run/media/ecbrown/ssd4t/ecbrown/tmp` (private, NOCOW).
