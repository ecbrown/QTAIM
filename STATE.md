# State

The one place for live status. Read it before you start and update it before you stop. Keep it under 100 lines.
The earlier handoffs are collected in [HANDOFF.md](HANDOFF.md); the operating rules are in [AGENTS.md](AGENTS.md).

*Updated 2026-12-11.*

## Focus

The 1.11.0 series reels in the exploratory work: one checkout (`~/src/QTAIM`) on `dev-1.11.0`, at most two open
items, and this one live state file.

## Open

1. **Exact solver states in the QC programs (urgent).** Each exported WFX file and each archive must be exactly the
   root, symmetry and density kind that DIRAC or the other program reports (confirmed by the maintainer on
   2026-12-11). First step: a read-only table, per program and state route, of whether a check against native data
   exists and passes. Starting points:
   - the "Electronic state identity" section of `V111_PLAN.md` and
     [HANDOFF.md, Part 1](HANDOFF.md#part-1-1110-campaign-checkpoint);
   - the checkpoint's seven unvalidated replays, now in
     `build/qtaim-1100/dirac-campaign-1.11/configured/wfx-aim/b6084f6d…/objects/`;
   - the saved changes in `~/src/.backup/QTAIM-worktrees-2026-12-11/`. `QTAIM-1100` (Wolfram wrapper, its test, a
     `V111_PLAN.md` edit) applies cleanly and is to be applied. `QTAIM-1.11-ks-pbe-v3-stage` (typed KS-PBE identity,
     about 500 lines of Python) is not applied; its logic moves into the Wolfram Language SCF verifier. `QTAIM-1100-dirac-integration` conflicts; its packer is the one the campaign
     receipts cite. The other staging changes are already committed or superseded;
   - the pinned campaign library, kept under
     `QTAIM-1100-dirac-integration/preserved/build/campaign-native/` there, with its SHA-256 in `preserved.tsv`;
   - the code review of the 1.11 code, [reviews/code-review-1.11-2026-12-11.md](reviews/code-review-1.11-2026-12-11.md):
     ten findings, three of which change results relative to 1.10. Finding 7 needs a maintainer decision.

   Exit criterion: to be agreed.
2. **Test suite review** (opened 2026-12-11). The tests take too long and hold up development. Review each test for
   appropriateness, run time and multicore use, then propose how to run less: a fast default set, and running only
   the tests a change affects (CTest labels per area, chosen from the changed files), with the full suite before a
   release. No test changes without the maintainer's OK. First data, from the baseline run in `build/dev-1.11.0` (24 tests, one at a time,
   32 OpenMP threads): `conventions_and_determinism` 75 s, `c17_loader` 28 s, and `c17_algorithms_and_crystals`
   ended at the maintainer's request after 20 min wall and 42 min CPU, about 2 of 32 cores (one thread busy).

## Queue

The maintainer picks the next item. Add new ideas here instead of starting them.

- **Merge `wip/main-checkout-2026-12-11` into `dev-1.11.0`.** That branch (`a168f1f`) holds the main checkout's
  former uncommitted work. A trial merge gave 118 conflicts: 91 generated `docs/` pages, and 27 in site tools,
  `site.json`, site sources, `CMakeLists.txt`, `CONVENTIONS.md`, `README.md`, the `FLAGSHIP_*` notes and the
  handoff files. Its library sources, header, tests and Wolfram files are older copies of dev's: before taking dev's
  side of a code conflict, confirm the snapshot's blob appears in `git log dev-1.11.0 -- <path>`. Of its Lean files,
  177 already exist on another branch; name it before merging. Exit: merged in a signed commit; C, Wolfram and site
  builds pass; `docs/` rebuilt; these link targets in HANDOFF.md resolve: `manual/transferability.adoc`,
  `DIRAC_MAXWELL_ROADMAP.md`, `CAUSAL_QTAIM_BRIEF_AUDIT.md` and six files under `lean/QtaimProofs/`. The library
  manual that AGENTS.md describes (`manual/index.adoc`, `cmake/qtaim_manual*.cmake`, the `QTAIM_ENABLE_MANUAL`
  option and the `qtaim_manual_check` target) is also only on the snapshot branch so far.
- Where H₂⁺/HD⁺ stands on the ladder to full `L_chem`; docs, site and code in sync.
- One exemplary AIM exposition of a molecule (molecular graph, contour plots of a plane and a hyperplane),
  replicated for the other systems, with pages that read like a story.
- CMake: track files more aggressively (meaning to be agreed).
- Port the other Python tools in `tools/` (37 files, about 15,500 lines, including the site build, upload, packer,
  flagship replayer and reference generators) to C or Wolfram Language.
- The rest of the 1.11 DIRAC campaign, from Part 1 of HANDOFF.md.
- The 48 worktrees still registered outside `~/src` (in `~/.claude/jobs`, `~/src/.backup/QTAIM-worktrees-2026-12-07`,
  `build/`, `~/tmp` and `/tmp`) and the 107 local branches. Removing or pruning them needs the maintainer's go.

## Checkouts and branches

- `~/src/QTAIM` is on `dev-1.11.0`, ahead of `origin/dev-1.11.0`. Pushing would publish the merged HANDOFF.md,
  including notes not committed before. Push nothing without the maintainer's go.
- Only `QTAIM`, `QTAIM.jl.old` and `QTAIM.wl.old` remain of `~/src/QTAIM*` (cleanup of 2026-12-11; branches kept).
  For each removed entry, `~/src/.backup/QTAIM-worktrees-2026-12-11/<name>/` holds `info.txt`, the uncommitted
  `changes.patch` (checked to apply to its HEAD), `untracked.tar.gz`, referenced files in `preserved/` (SHA-256 in
  `preserved.tsv`) and moved result data in `moved/`.
- `build/qtaim-1100/` is the former `QTAIM-1100/build/`. Receipts that cite `/home/ecbrown/src/QTAIM-1100/build/<path>`
  refer to `build/qtaim-1100/<path>`; its `MOVED-FROM.txt` records the move. Output of the six runs ended on
  2026-12-11 under `basin-trace-repair/` is partial; `MOVED-FROM.txt` lists it.
- Local `master` is untouched at `52ab39c`; `origin/master` is the v1.10.0 release head `e7f7a18`.
- `lean/.lake`, `lean/LEDGER.md` and `lean/ledger.json` show as untracked until the merge brings `lean/.gitignore`.
- A byte-exact copy of the main checkout's former changes is in `~/src/.backup/QTAIM-main-checkout-2026-12-11/`.
- The cleanup discarded the removed entries' unreferenced build output and a Lean package cache. Free space did
  not change afterwards, which suggests a btrfs snapshot of `/home` still holds them (the snapshot folder last
  changed at 07:05, before the removals at 07:37–07:41). Listing it needs root: `sudo snapper -c home list`.

## Running processes

None started by agents. The six replay processes suspended since 2026-12-09 were ended on 2026-12-11 with the
maintainer's approval.

## Decisions

- 2026-12-11: the 1.11.0 series reels in the exploratory work; rules for every agent live in `AGENTS.md`.
- 2026-12-11: HANDOFF.md collects the earlier handoffs; live status lives only here.
- 2026-12-11: `~/src` keeps only `QTAIM`, `QTAIM.jl.old` and `QTAIM.wl.old`.
- 2026-12-11: `TMPDIR` for ecbrown is `/run/media/ecbrown/ssd4t/ecbrown/tmp` (private, NOCOW).
- 2026-12-11: use all processors; overload is tolerable, underuse is not.
- 2026-12-11: CMake defaults to `RelWithDebInfo`; `Debug` only to debug. Builds before this ran unoptimized.
- 2026-12-11: general-purpose code is committed only as C17 and Wolfram Language; Python is for development only.
  Browser JavaScript and build scripts are outside the rule (`AGENTS.md`, `CONVENTIONS.md`).
- 2026-12-11: the state verifiers move to C17 and Wolfram Language end to end (code review finding 7): three state
  checks in C17 with Wolfram reference and bridge versions; DIRAC's HDF5 files are read in Wolfram Language.
