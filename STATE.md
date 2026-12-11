# State

The one place for live status. Read it before you start and update it before you stop. Keep it under 100 lines.
The earlier handoffs are collected in [HANDOFF.md](HANDOFF.md); the operating rules are in [AGENTS.md](AGENTS.md).

*Updated 2026-12-11.*

## Focus

The 1.11.0 series reels in the exploratory work: one checkout (`~/src/QTAIM`) on `dev-1.11.0`, at most two open
items, and this one live state file.

## Open

1. **Clean up `~/src/QTAIM*`** (approved 2026-12-11; in progress). Keep only `QTAIM`, `QTAIM.jl.old` and
   `QTAIM.wl.old`. Save each entry's uncommitted changes and untracked files to `~/src/.backup/`, then remove it.
   First check the build data of `QTAIM-1100`, `QTAIM-200-modular`, `QTAIM-zoo-3d`, `QTAIM-zoo-release` and
   `QTAIM-au4` for results. `QTAIM-1100/build/` holds `basin-brackets/` and `density-baseline/comparison-final.json`,
   which [HANDOFF.md, Part 2](HANDOFF.md#part-2-code-audit-and-performance) cites.

## Queue

The maintainer picks the next item. Add new ideas here instead of starting them.

- **Exact solver states in the QC programs (urgent; first after the cleanup).** Each exported WFX file and each
  archive must be exactly the root, symmetry and density kind that DIRAC or the other program reports (confirmed by
  the maintainer on 2026-12-11). Starting points: the "Electronic state identity" section of `V111_PLAN.md`,
  [HANDOFF.md, Part 1](HANDOFF.md#part-1-1110-campaign-checkpoint), and the saved changes of the 1.11 staging
  worktrees. First step: a read-only table, per program and state route, of whether a check against native data
  exists and passes, including the checkpoint's seven unvalidated archives. Exit criterion: to be agreed.
- **Merge `wip/main-checkout-2026-12-11` into `dev-1.11.0`.** That branch (`a168f1f`) holds the main checkout's
   former uncommitted work. A trial merge gave 118 conflicts: 91 generated `docs/` pages, and 27 in site tools,
   `site.json`, site sources, `CMakeLists.txt`, `CONVENTIONS.md`, `README.md`, the `FLAGSHIP_*` notes and the
   handoff files. Its library sources, header, tests and Wolfram files are older copies of dev's: before taking
   dev's side of a code conflict, confirm the snapshot's blob appears in `git log dev-1.11.0 -- <path>`. Of its
   Lean files, 177 already exist on another branch; name it before merging. Exit: merged in a signed commit; C,
   Wolfram and site builds pass; `docs/` rebuilt; these link targets in HANDOFF.md resolve:
   `manual/transferability.adoc`, `DIRAC_MAXWELL_ROADMAP.md`, `CAUSAL_QTAIM_BRIEF_AUDIT.md` and six files under
   `lean/QtaimProofs/`. The library manual that AGENTS.md describes (`manual/index.adoc`,
   `cmake/qtaim_manual*.cmake`, the `QTAIM_ENABLE_MANUAL` option and the `qtaim_manual_check` target) is also only on
   the snapshot branch so far.
- Where H₂⁺/HD⁺ stands on the ladder to full `L_chem`; docs, site and code in sync.
- One exemplary AIM exposition of a molecule (molecular graph, contour plots of a plane and a hyperplane),
  replicated for the other systems, with pages that read like a story.
- CMake: track files more aggressively (meaning to be agreed).
- The rest of the 1.11 DIRAC campaign, from Part 1 of HANDOFF.md.

## Checkouts and branches

- `~/src/QTAIM` is on `dev-1.11.0`, ahead of `origin/dev-1.11.0`. Pushing would publish the merged HANDOFF.md,
  including notes not committed before. Push nothing without the maintainer's go.
- `QTAIM-1100` is detached at `20c0302`. It holds the uncommitted Wolfram wrapper and its test, a `CMakeLists.txt`
  change, a `V111_PLAN.md` edit, the original checkpoint and the 1.11 campaign data in `build/`.
- Local `master` is untouched at `52ab39c`; `origin/master` is the v1.10.0 release head `e7f7a18`.
- `lean/.lake`, `lean/LEDGER.md` and `lean/ledger.json` show as untracked until the merge brings `lean/.gitignore`.
- A byte-exact copy of the main checkout's former changes is in `~/src/.backup/QTAIM-main-checkout-2026-12-11/`.

## Running processes

Six processes started on 2026-12-09 are suspended (state `T`) and use `QTAIM-1100/build/basin-trace-repair/`:
OpenMolcas replays 2197871, 2197874 and 2197877; Dalton traces 2292085 and 2305373; `run_cage_basin.py` 2238183.
The maintainer approved ending them as part of the cleanup.

## Decisions

- 2026-12-11: the 1.11.0 series reels in the exploratory work; rules for every agent live in `AGENTS.md`.
- 2026-12-11: HANDOFF.md collects the earlier handoffs; live status lives only here.
- 2026-12-11: `TMPDIR` for ecbrown is `/run/media/ecbrown/ssd4t/ecbrown/tmp` (private, NOCOW).
- 2026-12-11: use all processors; overload is tolerable, underuse is not.
