# State

Live status: read it first, update it last, keep it under 100 lines; earlier handoffs in [HANDOFF.md](HANDOFF.md).

*Updated 2026-12-12.*

## Released

AIM 1.11.0 on 2026-12-12: annotated, signed tag `v1.11.0` at `b2e30b8` ("Build the reviewed AIM 1.11.0 website"),
`master` and `dev-1.11.0` pushed to GitHub, Gitea and GitLab; staged data and site uploaded (`tools/upload.py --go`,
0 problems). Release notes: [RELEASE_1_11.md](RELEASE_1_11.md). Final validation on the release tree: CTest 201 of
201 (including the Wolfram calling and native tests), then after item 3's merge the quick suite 164 of 164 and the 28
state, SCF, cartoon and bridge tests. Lean: 67 headlines approved and recorded, 2678 theorems, no lapsed record,
standard axioms only. Website: 55 pages published; 54 stay in review (the maintainer chose to publish the 55).

## Focus: 1.11.1

Open (maintainer, 2026-12-12): item 1 only, reader the Wolfram AI (gpt-5.4). Done so far: 34 of the 54 pages passed
and published (site of 89 pages, `952fb13`, pushed and uploaded 2026-12-12). Still in review (20): five climb pages
(their wording is in the research code's scene data), qa-particles-in-g, qa-h2o-lcao-zero-ode, qa-why-bonds-form
(recomputation), lchem-ga44-showcase and lagrangian-ga44 (numbers without archive or not reproduced), basin-balances,
open-system-definitions, neumann-poisson (timings), the five audit-notice pages, elf-orbital-fock, toy-lchem.
For the maintainer from the re-reads: the second-variation title, card and label say "stable" unqualified; the
dirac-surfaces label says "proof"; lagrangian and showcase titles differ from their headings; about 15 pages carry
stale "(page currently in review)" notes. Item 3's decisions accepted and applied (`1d441fd`).

CI (found 2026-12-12): the C core of v1.11.0 fails to build on Windows MSVC and clang-cl. The amalgamation carries
the empty `near` macro of windows.h into the cartoon code, and MSVC rejects a shadowed `u` (C4456). Fixed in
`61735a6`: MinGW reproduces the failure and now builds, and the object code on Linux is unchanged. CI confirms after
the next push. Site since `952fb13`: sections numbered from 1 (`ce7ec2a`, published); the zoo draws water with the
oxygen on top (`07fae05`); the molecular-graph gallery has thicker bond paths (`dadb719`). AGENTS.md now says that
section numbers start at 1 and that the site's design is settled (targeted changes only).

1. **Re-read and republish the pages in review** (54, among them the introduction, the glossary and the climb
   pages): Codex re-reads, after its quota returns on 2026-12-18 22:23, everything only the Wolfram AI read; then set
   the statuses, rebuild `docs/` and re-record the study bundle (`build_site.py --rfwb`, `import_reviewed_site.py`).
2. **Platform runs:** the full suites on the NUC (Windows) and the Mac (`~/qtaim-mac`), icx and MinGW.
3. **Deferred items** (stopped 2026-12-12; partial work on their worktree branches): the test profile, coverage map
   and purpose review; item 4's four critical-point findings, basin review findings 1, 4, 6, perf and batching, and
   the native Wolfram check that a listed attractor is a maximum; 𝒢_chem U9-U13 in Lean; the manual retold selector
   first with README and CONVENTIONS section 6; the register 2.0 reconciliation (E1, E2, E6) and nine glossary terms.
4. **Item 3's decisions:** the verdict change of case d1a8a477 (B3LYP now UNSUPPORTED), the packer half of the
   KS-PBE staging patch (Python; the packer cannot read v3 receipts until then), a captured DIRAC PBE case, and the
   DIRAC routes without a verifier (LUCIAREL, KR-MCSCF, KRCI-GASCIP, LUCITA, Z-vector).
5. **Queue:** the natural-flow integrator fails on LiH (the default falls back to rays); isolate the cause of the
   three-Gaussian toy's basin change in the ray port; a resume gradient that scales with length; a forced-stall
   test; an all-DBL_MAX density matrix gives an infinite occupation with OK; a Windows macro gate; the README's
   1.7.0 "Still open"; a checker warning for blocks without their own assumes; the research code's AGM clamp, the
   flagship `findings.pdf`, the one-electron page generator, and the two unmerged research branches (gl24-nodes,
   oneelec-scorecard).

1.12.0: the plan in [HANDOFF.md, Part 12](HANDOFF.md#part-12-the-1120-plan), including native Wolfram mirrors of
both critical-point search drivers and cartoon-guided brackets for basin integration.

## Decisions (2026-12-11/12)

- Reviews: Codex returns 2026-12-18 22:23; meanwhile the Wolfram AI review server (`review_submit.sh <pkg> <out>
  gpt-5.4`). Packages carry no names, emails, home paths, `lean/approvals.json` or `STATE.md`.
- Proof status: "proved in Lean" for exactly the 67 theorems in `lean/approvals.json`; otherwise "Lean checks the
  proof".
- Lean: hash rule hardened (structure field order); optional build out; Aim modules supporting only; register 1.5.
- The ray port's number changes accepted; the cartoon-seeded search opt-in and bridge only.

## Running processes

- The Wolfram AI review server: launcher PID 1295324 (`build/review-packages/wlai/run_review_guarded.sh`); a file
  named STOP in `build/review-packages/wlai/queue/` ends it.

## Checkouts

- `~/src/QTAIM` on `dev-1.11.0`, equal to `master` and the remotes at the release. Push nothing more without a go.
- Agent worktrees in `.claude/worktrees/agent-*`: merged ones can be removed once their harness lock is released;
  the five stopped on 2026-12-12 hold the deferred partial work.
- `TMPDIR` for ecbrown is `/run/media/ecbrown/ssd4t/ecbrown/tmp`.
