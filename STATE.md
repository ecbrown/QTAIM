# State

Live status: read it first, update it last, keep it under 100 lines; earlier handoffs in [HANDOFF.md](HANDOFF.md).

*Updated 2026-12-11.*

## Focus

The 1.11.0 reel-in (rules in AGENTS.md). Order (maintainer, 2026-12-11): 0 cleanup, 1 tests, 2 basin integration, 3
state identification for every QC program, 4 Cholesky and basis reduction, 5 the 𝒢_chem pursuit.

## Open

0. **Finish the cleanup.** Branch `merge-item0` (worktree `build/merge-item0`): the reviewed `QTAIM-1100` Wolfram
   patch (`06888ed`) and the merge of `wip/main-checkout-2026-12-11` (`8aded03`, `95e0c29`; 121 conflicts, reviewed
   by Codex), bringing the manual and 176 Lean files. Left: merge `dev-1.11.0` into it; build and test, with the new
   Wolfram test; rebuild `docs/`; fast-forward `dev-1.11.0`; remove the worktree and branch. The snapshot's Zoo
   rewording and front page stay on its branch for review. Removed 2026-12-11: 30 clean worktrees (25 were the
   2026-12-07 archive; its ignored build caches went too; commits are on `master`) and 74 merged branches, refs in
   `~/src/.backup/QTAIM-refs-2026-12-11/`. To decide: 20 worktrees with changes, 30 unmerged branches.
1. **Optimize the tests** (in progress).
   - Done (`9c83c50`..`5b13106`): `RelWithDebInfo` by default; every processor; the omnibus and density tests split
     into 16 feature tests and 11 cases, each also built from the amalgamation (compiled once); crystal cells
     threaded; portability fixes; one cheap serial check per kernel, 31 against 32 threads in heavy tests.
   - GCC, all 40 pass: 1359 s before, 1162 s now (`build/compiler-matrix-2026-12-11/final-gcc/`). The three largest
     (LiH def2-TZVP 291 s, H2CO against critic2 270 s, LiF 195 s; 65% of the time) did not move: item 2. Next:
     profile the conventions test (38 s, 2 cores; not its grid); build the coverage map from the whole suite (the
     quick tests alone run 88% of the lines); review each test's purpose (removing a test or a twin needs an OK).
   - Compilers (same directory): Clang 23 fastest (1201 s; GCC 1359, icx 1247); icx needs `-fp-model=precise`; MSVC
     and MinGW 36 of 36; Mac GCC 15 40 of 40, Clang 22 and Apple clang 39 (the FMA case, fixed since by
     `-ffp-contract=off`). Open: the new loop on Windows (running), Mac and icx; Accelerate; profiles.

## Queue (in order)

2. **Basin integration performance and correctness.** In: load balancing (`59ad3ba`; guided chunks, bit for bit) and
   BLAS cutoffs (`fc28f7b`). Next, each needing an OK because last digits change: per-ray precomputation and
   screening of primitives in `qtaim_eval_logdensity` (about 65% of the time); seeding each ray's surface search from
   its neighbour to cut `qtaim_basin_owner` probes. Also review findings 1, 4 and 6.
3. **State identification for every QC program**: DIRAC first, then OpenMolcas, Dalton, LSDalton, PySCF, CP2K,
   COLUMBUS, Elk, Psi4, ORCA, NWChem, GAMESS (US), Quantum ESPRESSO, ABINIT, CRYSTAL, ADF/AMS, Q-Chem, Molpro,
   ReSpect, BAGEL, FHI-aims, Octopus, GPAW and VASP (LSDalton onward added 2026-12-11; commercial licences to check).
   Cross-checks: critic2, Multiwfn, TOPOND (CRYSTAL) and the Henkelman Bader code; not AIMAll (commercial, no
   licence). Each exported WFX file and archive must be exactly the root, symmetry and density kind the program
   reports. Baseline: `build/state-baseline-2026-12-11/SUMMARY.md`: COSCI 73 of 73 pass (6 crossed-root controls of
   degenerate H3 states pass unrejected); SCF 8 of 8; MP2 4 of 10; CCSDG 1 of 13; no verifier yet for LUCIAREL,
   KR-MCSCF, KRCI-GASCIP, LUCITA or Z-vector (28 cases). Plan: three state checks in C17 with Wolfram reference and
   bridge versions; verifiers in C17 and Wolfram Language end to end (review finding 7; Wolfram Language reads
   DIRAC's HDF5); the KS-PBE logic of the unapplied `QTAIM-1.11-ks-pbe-v3-stage` patch; receipts with the libqtaim
   version and SHA-256. Findings 2, 3 and 5 of [the 1.11 code review](reviews/code-review-1.11-2026-12-11.md) belong
   here. Inputs: `V111_PLAN.md`, [HANDOFF.md, Part 1](HANDOFF.md#part-1-1110-campaign-checkpoint), the seven
   validated replays in `build/qtaim-1100/dirac-campaign-1.11/configured/wfx-aim/b6084f6d…/objects/`, and the pinned
   campaign library in the backup's `QTAIM-1100-dirac-integration/preserved/`.
4. **Cholesky** (maintainer, 2026-12-11). The question: what basis-set reduction conserves the information content of
   the topology of ρ or J0, with an Occam principle (see better starting values, below). Also: scale and pivot the
   surface fit's `qtaim_cholesky_solve` (zero-ODE) with a relative threshold, or solve by QR; give density fitting's
   serial pivoted Cholesky of the ERI metric LAPACK `dpstrf` or threads.
5. **The 𝒢_chem pursuit** (maintainer, 2026-12-11): orthodox QTAIM as the maintainer defines it, the only way to
   certain quantities (§6.4), everything expressed naturally in its Clifford algebra, not in disconnected dyadics.
   𝒢_chem = 𝒢_0 ⊞ 𝒢_AIM, with 𝒢_chem = 𝒢_{4+M_F,4+M_F,0|M_B,M_B} holding every calculation of ℒ_chem (BO,
   relativistic, quantum, fermion, boson). 𝒢_0 is the calculation: any QC program, which knows nothing of AIM. 𝒢_AIM
   is AIM done on it (IAS and the like: open systems, subsystems, atoms in molecules). Hypothesis: one 𝒢_AIM, perhaps
   a cohomology, applies to every 𝒢_0 regardless of its character. A many-body state is 𝒢_0; its AIM analysis is 𝒢_0
   ⊞ 𝒢_AIM (the passed page `research-ga-multivector-stress` files the Fock sector under 𝒢_AIM). Ideas: A ∧ B ∧ C or
   A ∨ B ∨ C leading straight to ρ or J0, perhaps replacing a sum of coefficients times basis functions; 𝒢_AIM as
   operators rather than vectors.
- Where H₂⁺/HD⁺ stands on the ladder to full `L_chem`; docs, site and code in sync.
- One exemplary AIM exposition (molecular graph, plane and hyperplane contours), replicated; pages read like a story.
- Better starting values, never final numbers (maintainer, 2026-12-11). First H, then other common atoms: a coarse
  sampling (few rays, loose tolerance) gives the natural-atom description quickly (`schemas/natural-geometry-v1.md`),
  and the fine integration starts from it. Also approximate densities (any basis) for critical-point seeds; later a
  library of wisdom: atom descriptions in similar environments, transferability made operational
  (`manual/transferability.adoc`; prior art: Popelier's FFLUX; claims need the review gate). First: log each H
  basin's panels needed against those spent.
- Site caching: pages on GitHub Pages (fixed 10-minute cache); scene data from `ftp.ericcbrown.com` via Caddy
  (caching changed by another session, 2026-12-11; keep CORS). For instant reloads, cache-busting URLs.
- Harness readiness (maintainer, 2026-12-11): CMake presets, `compile_commands.json`, ASan/UBSan and TSan, clang-tidy
  and `-fanalyzer`, WFN/WFX fuzzing, JUnit output, per-commit timings, CMake tracking files more aggressively
  (meaning to be agreed); CI needs a go.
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

- NUC build and tests of `5b13106` (`qtaim-win\cmp-5b13106`), started 2026-12-11.

## Decisions (2026-12-11)

- Tests are surgical: one feature or case each, built against libqtaim and the amalgamation.
- `TMPDIR` for ecbrown is `/run/media/ecbrown/ssd4t/ecbrown/tmp` (private, NOCOW).
