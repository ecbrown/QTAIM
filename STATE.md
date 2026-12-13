# State

Live status: read it first, update it last, keep it under 100 lines; earlier handoffs in [HANDOFF.md](HANDOFF.md).

*Updated 2026-12-13.*

## Released

AIM 1.11.0 on 2026-12-12: annotated, signed tag `v1.11.0` at `b2e30b8` ("Build the reviewed AIM 1.11.0 website"),
`master` and `dev-1.11.0` pushed to GitHub, Gitea and GitLab; staged data and site uploaded (`tools/upload.py --go`,
0 problems). Release notes: [RELEASE_1_11.md](RELEASE_1_11.md). Final validation on the release tree: CTest 201 of
201 (including the Wolfram calling and native tests), then after item 3's merge the quick suite 164 of 164 and the 28
state, SCF, cartoon and bridge tests. Lean: 67 headlines approved and recorded, 2678 theorems, no lapsed record,
standard axioms only. Website: 55 pages published; 54 stay in review (the maintainer chose to publish the 55).

AIM 1.11.1 on 2026-12-12: point release (Windows build fix, DIRAC input, website, the compiler-launcher fix for the C++17
header check). Tag `v1.11.1`, `master` and `dev-1.11.0` pushed to GitHub, Gitea and GitLab; site uploaded. Notes:
[RELEASE_1_11.md](RELEASE_1_11.md). Quick suite 168 of 168 on Linux (gcc, clang, icx, `zig cc`) and macOS (Apple clang,
`zig cc`); full suites at `2cec420` on Linux (gcc, clang) and macOS (four configurations).

AIM 1.12.0 on 2026-12-13: annotated, signed tag `v1.12.0` at `003c262` ("Build the AIM 1.12.0 website"), `master` and `dev-1.12.0` pushed to GitHub, GitLab and Gitea; site uploaded (`tools/upload.py --go`, 104 HTTPS URLs checked, 0 problems); GitHub Release published. Release notes: [RELEASE_1_12.md](RELEASE_1_12.md). Final validation on Linux (i9-14900K): serial Stack 1 CTest 214 of 214 (2485.87 s), Wolfram Stack 2/3 CTest 21 of 21 (1176.93 s), native DIRAC 4c IQA benchmarks 3 of 3 (HF and UO2 states 1–2), manual check 45 of 45 (35/35 bounds), and 16 of 17 compiler/cross-OS/C++17 configurations with 0 warnings.

## Focus: 1.12 series (`1.12.0` -> `1.12.1` -> `1.12.2` -> `1.12.3`)

- **`1.12.0` (`v1.12.0`, shipped):** Core `libqtaim` & C17/WL features — `QTAIM-WFX-3.0` static/pulsed EM fields & response RDMs, 4c pair density & Coulomb+Gaunt+Breit IQA (`1e/2e` split, adaptive KD compression, `BK`/kinetic closures), clean `multipole_approx_density` / `superbasin_maximum` rename, `MC-QTAIM` prototype (`src/qtaim_mc.c`), `RUN_SERIAL` CTest enforcement, and cross-compiler/cross-OS build fixes.
- **`1.12.1` (active):** Open items (2):
  1. Adopt **`aimh5 v1.0` (`.aimh5`)** as the primary binary storage and project container (including `/integrals` and `/qtaim` topology/basins/IQA/evidence results) across `QTAIM` and `DIRAC`, with `.wfx` (`QTAIM-WFX-3.0`) as lossless text companion / non-HDF5 fallback: support two DIRAC CMake options (`ENABLE_QTAIM_WFX=ON` default without linking `libqtaim`; `ENABLE_QTAIM_DIRECT=OFF` optional direct Fortran hook synced with `libqtaim 1.12.1`), cleanly split commits (`Commit 0` prerequisites, `Commit 1` pure `ENABLE_QTAIM_WFX`, `Commit 2` optional `ENABLE_QTAIM_DIRECT`), pass all DIRAC AIM/WFX CTests serially (`ctest -j1`), and produce `(*.aimh5, *.wfx)` project pairs (input + post-QTAIM augmented `.aimh5` / `.wfx` with standardized Standard + Molecule-Specific `.QTAIM` reports).
  2. Update the templated **DIRAC Zoo** (`zoo-dirac.html`, `site/assets/dirac-zoo.js`, `site/data/zoo/dirac/`) so each case links the `.aimh5` and `.wfx` input/output project assets (hosted under `ftp.ericcbrown.com/pub/QTAIM/`) with host/timing metadata, 2D/3D contours, and AIM analysis notes.
- **`1.12.2` (moved back from `1.12.1`):** Performance, bug-hunting, and algorithmic optimization (concurrent while advancing to `dev-1.13.0`: `UO2` `prep+BK` & Pass 2 speedups, `LiH` natural flow, guide tuning) plus moved-back `HANDOFF.md` Part 12 backlog items (`1`–`19`).
- **`1.12.3` (moved back from `1.12.2`):** Cross-architecture (`x86_64`, `ARM64`, `RISC-V`), SIMD & `-O3` optimizations, full target OS runtime CTests (Windows/macOS/ARM64/RISC-V/BSD/TCC), `BuildEvaluatedNotebook.wls` non-`build/` path policy, and CMake cross-`g++` / `zig` wrapper fixes.
- **End of `1.12.*` series:** Five-host `QTAIM.{h,c}` amalgamation sync (`PySCF`, `CP2K`, `OpenMolcas`, `Dalton`, `DIRAC`) once `1.12.1`–`1.12.3` settle.
- **`dev-1.13.0` / `dev-1.14.0`:** `1.13.0` relativistic `MC-QTAIM` + DIRAC spectroscopy (`Tracks A+B+C`: `pyscf-cneo`, `.NUCMOD 2` + `abavib`, DIRAC/Dalton response RDMs into `freq1_blocks`); `1.14.0` periodic solids (`Elk`).

All non-shipped `1.11.1` / Part 12 items (`HANDOFF.md`, Part 12, items `1`–`19`: verifiers beyond DIRAC, WL single-kernel mirrors, `L_SM`/Bader/correl./open-bath/cavity backlog, 20 pages in review, full Windows/Mac runs, worktree deferred items) move back to `1.12.2+` / `1.13.0+`.

## Decisions (2026-12-11/12)

- Reviews: Codex returns 2026-12-18 22:23; meanwhile the Wolfram AI review server (`review_submit.sh <pkg> <out>
  gpt-5.4`). Packages carry no names, emails, home paths, `lean/approvals.json` or `STATE.md`.
- Proof status: "proved in Lean" for exactly the 67 theorems in `lean/approvals.json`; otherwise "Lean checks the
  proof".
- Lean: hash rule hardened (structure field order); optional build out; Aim modules supporting only; register 1.5.
- The ray port's number changes accepted; the cartoon-seeded search opt-in and bridge only.

## Running processes

- Wolfram AI review server (`PID 1295324`): exited (verified 2026-12-13). Active local validation: none (serial `build-v112` Stack 1 CTest `task-9331` passed 214/214 in 2485.87 s).

## Checkouts

- `~/src/QTAIM` on `dev-1.12.0` (started `1.12.1`; push/tag/upload nothing without explicit maintainer go).
- `~/src/dirac` on `qtaim` (active `1.12.1` DIRAC QTAIM integration & test suite).
- Agent worktrees in `.claude/worktrees/agent-*`: merged ones can be removed once their harness lock is released;
  the five stopped on 2026-12-12 hold the deferred partial work.
- `TMPDIR` for ecbrown is `/run/media/ecbrown/ssd4t/ecbrown/tmp`.
