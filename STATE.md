# State

Live status: read it first, update it last, keep it under 100 lines; earlier handoffs in [HANDOFF.md](HANDOFF.md).

*Updated 2026-12-11.*

## Focus

The 1.11.0 reel-in (rules in AGENTS.md). Order (maintainer, 2026-12-11): 0 cleanup, 1 tests, 2 basin integration, 3
state identification for every QC program, 4 Cholesky and basis reduction, 5 the 𝒢_chem pursuit.

## Open

0. **Close the cleanup.** Landed on `dev-1.11.0` (now `109a80a`): the reviewed `QTAIM-1100` Wolfram patch, the
   snapshot merge, docs, the selector Lean commit (`1e35d84`), six empty stray files removed. The Wolfram test passes
   again (994 s) after three faults hidden since 1.10.0 were fixed (`f66ba60`, `5dd60eb`, `1089bfa`). The snapshot's
   Zoo rewording and front page stay on its branch. Maintainer's rule for the 30 unmerged branches and 19 worktrees
   with changes: merge what has value, delete the rest. Backups first:
   `~/src/.backup/QTAIM-refs-2026-12-11/unmerged-branches-2026-12-11.bundle` (31 heads) and each worktree's patch and
   untracked files in `~/src/.backup/QTAIM-worktrees-2026-12-11/`. Evaluation running; merges go through worktree
   `build/merge-item0`, which is then removed.
1. **Optimize the tests** (in progress). Done (`9c83c50`..`3b491ed`): RelWithDebInfo, every processor, surgical
   splits (each also from the amalgamation), one serial check per kernel, a coverage build and change-based
   selection. GCC, all pass: 1359 s before, 1162 s now; the three largest (65%) wait on item 2. Next: profile the
   conventions test; a coverage map from the whole suite; review each test's purpose (removing one needs an OK).
   Compilers: Clang 23 1201 s, icx 1247 (needs `-fp-model=precise`); MSVC and MinGW pass; Mac GCC 15 passes, clang
   after `-ffp-contract=off`. Open: the new loop on Mac and icx; Accelerate.
3. **State identification for every QC program** (started 2026-12-11; plan approved earlier that day): three named C
   checks with a 1-RDM accessor, each with a native Wolfram version, a bridge wrapper and agreement tests; the
   verifiers become Wolfram Language scripts that read DIRAC's HDF5, load the WFX through the C loader and write
   receipts with the libqtaim version and SHA-256. First slice: MP2, CCSDG, COSCI; then SCF (the typed KS-PBE logic
   of the unapplied staging patch goes there). Committed (`29fad09`, declarations approved by the maintainer):
   `qtaim_wfx_4c_density_get_rdm`, `qtaim_state_check_rdm`, `qtaim_state_check_spectral` (`src/qtaim_state_check.c`,
   `tests/test_state_checks.c`, a manual section); clean on GCC and clang, header fine as C++17, manual check passes.
   Wolfram reference and bridge in progress. Done when every archived case gives today's verdict (baseline
   `build/state-baseline-2026-12-11/SUMMARY.md`: 73 COSCI, 895 of 901 crossed controls rejected, the 6 degenerate H3
   ones not) and none of the tools does numerics in NumPy. Findings 2, 3, 5 of the 1.11 code review each need an OK.
   Then the other programs, in the order of the list.

## Queue (in order)

2. **Basin integration.** In: load balancing (`59ad3ba`), product cutoff (`fc28f7b`), the kernel restructure
   (`109a80a`, bit for bit). Next: screening at e^-60 with the Wolfram reference changed to match; a `perf annotate`
   of both kernels (exp, pow, the orbital contraction); points in batches so the contraction is a BLAS product;
   primitives as structure of arrays. Assembly only with a go (a third language; MSVC x64 has no inline assembly; ARM
   Macs). The lever: the surface bisection, 58% of the time; loosening it needs an OK. The maintainer chose
   surface-model brackets (kind 5): first the bit-identical form (the cartoon predicts the bisection path, the full
   density checks that interval's ends, exact bisection resumes). Review findings 1, 4, 6.
4. **Cholesky** (maintainer, 2026-12-11). The question: what basis-set reduction conserves the information content of
   the topology of ρ or J0, with an Occam principle (see better starting values, below). Also: scale and pivot the
   surface fit's `qtaim_cholesky_solve` (zero-ODE) with a relative threshold, or solve by QR; give density fitting's
   serial pivoted Cholesky of the ERI metric LAPACK `dpstrf` or threads. First experiment (maintainer: something for
   nothing, apples to apples): on the 13 test wavefunctions, fitted densities (pivoted Cholesky, nested ranks) and
   atom-centered expansions (kinds 2, 3: maintainer's choice); record the rank at which critical points and molecular
   graph match, the persistence margin (pairs above twice the sup error survive) and the cost per evaluation; drop it
   below a few-fold gain. The cartoon finds, seeds and brackets; reported numbers come from the full density.
5. **Selector theory.** `SelectorDetermination.lean` (19 declarations, standard axioms only, reviewed by Codex) and
   register 1.4 are in; the selector is E9 (register 2.0, on an unmerged line, uses E7 and E8; its E1, E2, E6
   differ). Check.lean fails on 163 earlier gaps (154 unannotated declarations in 14 snapshot modules, 9 missing from
   the ledger). Next (maintainer): after the branch evaluation, close the gaps (reusing the 2.0 annotations), run
   Check.lean, record the seven candidate headlines and their definitions under "approve all after proofs are in";
   reconcile with register 2.0; the Schwinger-Dirac-Maxwell balance laws on a moving surface; 𝒢_chem formal. Details:
   [HANDOFF.md, Part 11](HANDOFF.md#part-11-unified-aim-in-the-chemical-geometric-algebra).
6. **Realign the site, manuals and documents** (maintainer, carte blanche): one message, plain prose (AGENTS.md).
   Glossary rules: every term in neither McQuarrie nor Bader; theirs as originally stated; our changes annotated with
   figures, molecular graphs and examples; a story. Draft `site/articles/glossary.html` (in review; 54 entries; five
   computed figures; the old page stays live until it passes). Snapshot page `bg-gradient-flows`, source of three
   figures, registered in review; nine other snapshot articles are unregistered (compare site/articles with
   site.json). Next: a computed Laplacian-shell figure, the full term audit, the reviews; then the site, the manual,
   README, CONVENTIONS §6, the Lean headlines and the 30-odd top-level plan files.
- Where H₂⁺/HD⁺ stands on the ladder to full `L_chem`; docs, site and code in sync.
- One exemplary AIM exposition (molecular graph, plane and hyperplane contours), replicated; pages read like a story.
- Better starting values, never final numbers (maintainer): first H, then common atoms; a coarse sampling gives the
  natural-atom description (`schemas/natural-geometry-v1.md`) for the fine integration to start from; later a library
  of wisdom, transferability made operational (`manual/transferability.adoc`; prior art: FFLUX; claims need the
  review gate).
- Site caching: pages on GitHub Pages (10-minute cache); scene data from `ftp.ericcbrown.com` via Caddy (keep CORS).
- Harness readiness (maintainer): CMake presets, compile_commands.json, sanitizers, clang-tidy, -fanalyzer, WFN/WFX
  fuzzing, JUnit output, per-commit timings; CI needs a go.
- Port the other Python tools in `tools/` (37 files, about 15,500 lines) to C or Wolfram Language.
- The rest of the 1.11 DIRAC campaign, from Part 1 of HANDOFF.md.

## Checkouts and branches
- `~/src/QTAIM` is on `dev-1.11.0`, ahead of `origin/dev-1.11.0`. Pushing would publish notes not committed before;
  push nothing without the maintainer's go. Local `master` is at `52ab39c`; `origin/master` is v1.10.0 (`e7f7a18`).
- `~/src` holds only `QTAIM`, `QTAIM.jl.old` and `QTAIM.wl.old`; saved work in
  `~/src/.backup/QTAIM-worktrees-2026-12-11/<name>/` and `~/src/.backup/QTAIM-main-checkout-2026-12-11/`.
- `build/qtaim-1100/` is the former `QTAIM-1100/build/`; `MOVED-FROM.txt` there maps old paths and six ended runs.
- `lean/.lake`, `lean/LEDGER.md` and `lean/ledger.json` show as untracked until the merge brings `lean/.gitignore`.
- Until reboot: profiling on (`perf_event_paranoid=1`, `ptrace_scope=0`); the NVIDIA driver is mismatched.

## Running processes

- Two background agents of this session (the Wolfram half of item 3; the branch evaluation); no other process.

## Decisions (2026-12-11)

- Tests are surgical: one feature or case each, built against libqtaim and the amalgamation.
- `TMPDIR` for ecbrown is `/run/media/ecbrown/ssd4t/ecbrown/tmp` (private, NOCOW).
