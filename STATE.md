# State

The one place for live status. Read it before you start and update it before you stop. Keep it under 100 lines.
The earlier handoffs are collected in [HANDOFF.md](HANDOFF.md); the operating rules are in [AGENTS.md](AGENTS.md).

*Updated 2026-12-11.*

## Focus

The 1.11.0 series reels in the exploratory work: one checkout (`~/src/QTAIM`) on `dev-1.11.0`, at most two open
items, and this one live state file. The maintainer's order (2026-12-11): 0 finish the cleanup, 1 optimize the
tests, 2 state identification for every QC program, 3 basin integration performance and correctness.

## Open

0. **Finish the cleanup.**
   - Apply the reviewed `QTAIM-1100` patch (Wolfram wrapper, its test, a `V111_PLAN.md` edit) from
     `~/src/.backup/QTAIM-worktrees-2026-12-11/QTAIM-1100/`, pointing its checkpoint link at HANDOFF.md Part 1.
   - Merge `wip/main-checkout-2026-12-11` (`a168f1f`, the main checkout's former uncommitted work) into
     `dev-1.11.0`. A trial merge gave 118 conflicts: 91 generated `docs/` pages and 27 in site tools, `site.json`,
     site sources, `CMakeLists.txt`, `CONVENTIONS.md`, `README.md`, `FLAGSHIP_*` and the handoff files. Its library
     sources, header, tests and Wolfram files are older copies of dev's: before taking dev's side of a code conflict,
     confirm the snapshot's blob appears in `git log dev-1.11.0 -- <path>`. Name the branch that holds its 177 Lean
     files. Exit: merged and signed; builds pass; `docs/` rebuilt; HANDOFF.md's links to
     `manual/transferability.adoc`, `DIRAC_MAXWELL_ROADMAP.md`, `CAUSAL_QTAIM_BRIEF_AUDIT.md` and six files under
     `lean/QtaimProofs/` resolve; the library manual is present; the conventions page no longer names the removed
     `test_qtaim_c` and `test_amalg_internal_c`.
   - The 48 worktrees still registered outside `~/src` and the 107 local branches: removing them needs a go.
1. **Optimize the tests** (in progress).
   - Done: `RelWithDebInfo` by default (`9c83c50`); threaded tests use every processor (`f6e8235`), and so does a
     context created with `n_threads <= 0` (`20ccf4f`, checked on macOS too); `test_qtaim_c.c` became 16 feature
     tests (`fe0c5e1`) and `test_density_basins.c` 11 cases (`56fb89b`), each built against libqtaim and against the
     amalgamation, now compiled once; crystal cells integrate on every thread (`b08142d`, 31.7 s to 7.7 s, bit for
     bit). Labels: `quick`, `slow` (over 10 s on 32 threads), `wolfram`, and `amalgamated` on the twins.
   - Measured (GCC 16, 32 threads, `build/test-profile-2026-12-11/`): the C suite took 45 min at 18 cores before
     the splits; slowest now H2CO against critic2 271 s (21 cores) and H2O basins 230 s (9.8 cores).
   - Next: the compiler comparison (maintainer, 2026-12-11): GCC 16, Clang 23 with libomp, icx 2026 (its fast
     floating-point default may break the bitwise checks), then Apple clang and MSVC. Per test: time, cores used,
     numeric agreement, hotspots, missed vectorization. With it: whether the many small matrices profit from BLAS
     (OpenBLAS 0.3.34 is linked, but products up to m·n·k = 4096 and eigenproblems up to n = 128 stay in the
     library's own code: measure both cutoffs against OpenBLAS and MKL), and the shared library against the
     amalgamation, test by test. Then change-based selection by module labels, `compile_commands.json` for clangd,
     and a review of each test's purpose; removing a test or a twin needs an OK.

## Queue (in order)

2. **State identification for every QC program** (DIRAC first): each exported WFX file and archive must be exactly
   the root, symmetry and density kind the program reports. Read-only baseline in
   `build/state-baseline-2026-12-11/SUMMARY.md`: COSCI 73 of 73 pass (6 crossed-root controls are not rejected,
   all for three degenerate H3 states); SCF 8 of 8; MP2 4 of 10; CCSDG 1 of 13; no verifier yet for LUCIAREL,
   KR-MCSCF, KRCI-GASCIP, LUCITA or Z-vector (28 cases). Plan: three state checks in C17 with Wolfram reference
   and bridge versions; verifiers in Wolfram Language, which reads DIRAC's HDF5; the KS-PBE logic of the unapplied
   `QTAIM-1.11-ks-pbe-v3-stage` patch; receipts that record the libqtaim version and SHA-256. Findings 2, 3 and 5 of
   [reviews/code-review-1.11-2026-12-11.md](reviews/code-review-1.11-2026-12-11.md) belong here. Inputs:
   `V111_PLAN.md`, [HANDOFF.md, Part 1](HANDOFF.md#part-1-1110-campaign-checkpoint), the seven validated replays in
   `build/qtaim-1100/dirac-campaign-1.11/configured/wfx-aim/b6084f6d…/objects/`, and the pinned campaign library
   in the backup's `QTAIM-1100-dirac-integration/preserved/`.
3. **Basin integration performance and correctness.** Rebalance the work across threads (maintainer, 2026-12-11):
   both backends give each thread one equal, fixed chunk, so on this hybrid i9-14900K (8 performance cores with two
   threads each, 16 efficiency cores) and with rays of uneven cost the slowest chunk sets the pace; the H2O basins
   average 9.8 of 32 cores. Hand out small chunks as threads free up, summed in a fixed order to stay bit for bit.
   Also: the hot path (`qtaim_eval_logdensity` through `qtaim_basin_owner`); the OS-thread backend creates threads
   for every call; review findings 1, 4 and 6.
- Where H₂⁺/HD⁺ stands on the ladder to full `L_chem`; docs, site and code in sync.
- One exemplary AIM exposition of a molecule (molecular graph, contour plots of a plane and a hyperplane),
  replicated for the other systems, with pages that read like a story.
- Site caching: the pages are on GitHub Pages (a fixed 10-minute cache); the scene data comes from
  `ftp.ericcbrown.com` through Caddy, whose caching another session changed on 2026-12-11 (keep its cross-origin
  header). If reloads must show new content at once, give the site build cache-busting URLs.
- CMake: track files more aggressively (meaning to be agreed).
- Port the other Python tools in `tools/` (37 files, about 15,500 lines) to C or Wolfram Language.
- The rest of the 1.11 DIRAC campaign, from Part 1 of HANDOFF.md.

## Checkouts and branches

- `~/src/QTAIM` is on `dev-1.11.0`, ahead of `origin/dev-1.11.0`. Pushing would publish notes not committed before;
  push nothing without the maintainer's go. Local `master` is at `52ab39c`; `origin/master` is v1.10.0 (`e7f7a18`).
- `~/src` holds only `QTAIM`, `QTAIM.jl.old` and `QTAIM.wl.old` (cleanup of 2026-12-11; branches kept). Each removed
  entry's saved work is in `~/src/.backup/QTAIM-worktrees-2026-12-11/<name>/`, and the main checkout's former
  changes are byte-exact in `~/src/.backup/QTAIM-main-checkout-2026-12-11/`.
- `build/qtaim-1100/` is the former `QTAIM-1100/build/`; `MOVED-FROM.txt` there maps old paths and six ended runs.
- `lean/.lake`, `lean/LEDGER.md` and `lean/ledger.json` show as untracked until the merge brings `lean/.gitignore`.
- Discarded build output may still be in a btrfs snapshot of `/home` (`sudo snapper -c home list`).
- Profiling is enabled until the next reboot (`perf_event_paranoid=1`, `ptrace_scope=0`).

## Running processes

- PID 2271480: the compiler comparison of 2026-12-11; results and progress in `build/compiler-matrix-2026-12-11/`.

## Decisions (2026-12-11)

- The 1.11.0 series reels in the exploratory work; rules for every agent live in `AGENTS.md`.
- HANDOFF.md collects the earlier handoffs; live status lives only here.
- General-purpose code is committed only as C17 and Wolfram Language; browser JavaScript and build scripts are
  outside that rule. The state verifiers move to C17 and Wolfram Language end to end (review finding 7).
- Use all processors; overload is tolerable, underuse is not. CMake defaults to `RelWithDebInfo`; `Debug` only to
  debug. A context's automatic thread count is every processor.
- Tests are surgical: one feature or case each, built against libqtaim and the amalgamation.
- `TMPDIR` for ecbrown is `/run/media/ecbrown/ssd4t/ecbrown/tmp` (private, NOCOW).
