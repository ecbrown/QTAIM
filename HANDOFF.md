# `QTAIM` `v1.4.0` Architecture, Zero-ODE Solvers, & Dirac–Maxwell Subsystem Horizon Handoff

## 1. Repository & Triple-Stack ABI Status (`v1.4.0`)

- **Canonical Repository:** `/home/ecbrown/src/QTAIM` (`https://github.com/ecbrown/QTAIM.git`)
- **Live Site (`55` pages across `8` sections):** `https://ericcbrown.com/QTAIM/`
- **ABI Version:** `1.4.0` (`QTAIM_VERSION_MAJOR = 1`, `QTAIM_VERSION_MINOR = 4`, `QTAIM_VERSION_PATCH = 0` in `include/qtaim/qtaim.h`, `CONVENTIONS.md`, `wolfram/QTAIM.wl`, and amalgamated `dist/QTAIM.{h,c}`).
- **Triple-Stack Parity (`8/8` CTests Passing):**
  1. **Stack 1 — Pure ISO C17 (`libqtaim` + `dist/QTAIM.{h,c}`):** Zero `_Complex`, zero VLAs (`-Werror=vla`), bit-deterministic 4-backend linear algebra (`Internal` Double-Double `2xIEEE754`, `OpenBLAS`, `BLIS`, `MKL`), 256-blade West-Coast `G_{4,4,0}` multivector engine (`src/qtaim_ga44.c`), and Zero-ODE variational subsystem solvers (`src/qtaim_zero_ode.c`).
  2. **Stack 2 — Native Wolfram Language 15 (`wolfram/QTAIM.wl`):** Pure WL15 implementation of all critical-point, 3D punctured-Maxwell `IQA`, `G_{4,4,0}`, and Zero-ODE IAS / Lyapunov DAG algorithms (`qtaimIASGaussMaxwellZeroODE`, `qtaimIntegrateBasinsZeroODE`).
  3. **Stack 3 — WL15 Calling C17 FFI (`LibraryLink` / `ForeignFunctionLoad`) & Pre-Evaluated Out-of-Source Notebook:** `build/notebooks/QTAIM_TripleStack.nb` (never committed to git; built and replayed by CTest `stack3_evaluated_notebook_replay`).

---

## 2. Newly Promoted Zero-ODE Subsystem APIs (`v1.4.0`)

Alongside steepest-ascent ODE ray bisection (`qtaim_integrate_basins_3d_iqa`), `v1.4.0` promotes two **zero-ODE** subsystem solvers solving the linear first-order Liouville PDE `<grad rho, grad Theta_A>_0 = 0`:

1. **2D Bounded-Ball Chebyshev–Fourier IAS Collocation + Gauss–Maxwell Surface Flux (`qtaim_ias_gauss_maxwell_zero_ode` / `qtaimIASGaussMaxwellZeroODE`):**
   - Solves `((grad rho . n_out) / (|grad rho| |n_out|)) * rho^0.15 = 0` on `S_{A|B} cap B_{R_ball}(R_A)` via damped analytical-Hessian Gauss–Newton collocation (`K_tau = 12` Chebyshev x `M_phi = 12` Fourier modes).
   - Short-circuits in `0` iterations on symmetric `Pin(4,4)` mirror pairs (`H2+` `Q(H) = +0.50000000000000 e^-`).
   - Closes `partial(Omega_A cap B_{R_ball})` with the exact spherical cap on `S_{R_ball}(R_A)` so all `1/r^(l+2)` multipole tails cancel analytically, yielding `Q(Omega_A) = (1/(4 pi)) oint E_tot . n_out dS` via analytical Boys–Hermite electric-field evaluation (`H2O` `Q(O) = -1.166288 e^-`, error `1.85e-4 e^-`, `0` ODEs, `0` 3D grid points).
2. **3D Monotone Lyapunov DAG Basin Classifier & Punctured-Maxwell `IQA` (`qtaim_integrate_basins_zero_ode` / `qtaimIntegrateBasinsZeroODE`):**
   - Evaluates `(rho, grad rho, G, K)` once per multi-center Becke–Bragg–Slater rational spherical vertex, sorts vertices in strictly decreasing order of `rho(r_p)`, seeds Krawczyk-certified `(3,-3)` attractors (`r_seed < 0.06 bohr`), and propagates basin ownership in one deterministic upwind sweep over the union of `kNN(24)` and the structured 26-neighbor `(ir+-1, it+-1, ip+-1)` spherical lattice stencil (preventing polar azimuthal crowding near `theta -> 0, pi`).

---

## 3. Unified `Gamma_chem`, `Gamma_i^mu`, & `rho_{pq}` Conventions (`CONVENTIONS.md` §6.6)

- **Scalar `Gamma_chem(x) > 0` — Schwinger–Bader Osmotic Density:**
  - Strictly positive mass-weighted body-frame probability density `u_{CM,mu} J^mu_{prob,e} + sum_a (m_e / M_a) u_{CM,mu} J^mu_{prob,a} + ... = |psi_L|^2 + |psi_S|^2 + ... > 0` (reducing telescopically to `rho(r)` in `L_BO`, and using causal Schwinger–Keldysh `Gamma^cl = (1/2)(Gamma^+ + Gamma^-)` in real-time open dynamics).
- **Indexed `Gamma_{i,j}(r)` / `Gamma_i^mu(x)` — Schwinger–Noether Polymomentum Flux-Traction Matrix:**
  - Row `i` indexes the symmetry generator / field channel across `spin(4,4) (+) osp(2M_F | 2M_B)` (`i = 0` amplitude scaling giving `-(1/4) grad_j Gamma_chem`; `i in {1,2,3}` momentum giving stress `-sigma_{ij} + T^EM_{ij} <-> B_Gamma in G^+_{3,3,0}`; `i = phase` giving `J^mu`; `i = vir` giving `D_vir = e_o ^ e_inf`; `i = O` giving internal Witt subspaces).
  - Column `j in {1,2,3}` or `mu in {0,1,2,3}` indexes the spatial/spacetime divergence slot contracted with `n_A` or with the outward covariant normal 1-form `nu_{A,mu} = -eta_{mu nu} N_A^nu = gamma_S(-u_n/c, n_A)` of the West-Coast spacelike 4-normal `N_A^mu = gamma_S(+u_n/c, n_A)` (`N_A^2 = -1`), where `mu = 0` is `x^0 = c t` delivering Reynolds moving-wall advection `-(u_n/c) Gamma_i^0`.
- **Orbital / Spinor 1-RDM Matrix Elements `rho_{pq}(r)`:**
  - Follow McWeeny normalization (`sum_p rho_{pp} = N_e`), keeping `(p, q)` completely separate from `(i, j / mu)`.

---

## 4. Six Newly Published Live Articles (`55/55` Site Build)

1. **Q&A Companion (`qa-h2o-lcao-zero-ode`):**
   - `https://ericcbrown.com/QTAIM/qa-h2o-lcao-zero-ode/` — *How do I locate the oxygen atom in H2O from a Gaussian LCAO-MO wavefunction in `{dyadic, G}`—and can I get its properties without tracing ODE paths?*
2. **Five-Paper Dirac–Maxwell Subsystem Horizon Suite (`group: "lchem_horizons"`):**
   - **Summary & Synthesis Hub (`research-lchem-subsystem-horizons`):** `https://ericcbrown.com/QTAIM/research-lchem-subsystem-horizons/`
   - **Deep-Dive I (`research-horizon-ehrenfest-stress`):** `https://ericcbrown.com/QTAIM/research-horizon-ehrenfest-stress/`
   - **Deep-Dive II (`research-horizon-elf-orbital-fock`):** `https://ericcbrown.com/QTAIM/research-horizon-elf-orbital-fock/`
   - **Deep-Dive III (`research-horizon-noether-spacetime`):** `https://ericcbrown.com/QTAIM/research-horizon-noether-spacetime/`
   - **Deep-Dive IV (`research-horizon-dirac-compton-surface`):** `https://ericcbrown.com/QTAIM/research-horizon-dirac-compton-surface/`

---

## 5. Five Synchronized Quantum Chemistry Host Forks (`libqtaim` `v1.4.0`, Branch `ecbrown`)

All five quantum chemistry host codes are synced to amalgamated `dist/QTAIM.{h,c}` `v1.4.0`, incrementally rebuilt locally, GPG-signed (`verified == true`), and pushed on branch `ecbrown`:

| Host Code | Local Path | Remote Fork(s) (`ecbrown` branch) | Verified Commit SHA | Built Target(s) |
| :--- | :--- | :--- | :---: | :--- |
| **PySCF** | `/home/ecbrown/src/pyscf` | `https://github.com/ecbrown/pyscf/tree/ecbrown` | `df054950be` | `pyscf/lib/libqtaim.so` |
| **CP2K** | `/home/ecbrown/src/cp2k` | `https://github.com/ecbrown/cp2k/tree/ecbrown` | `9ddb5fd762` | `bin/cp2k.psmp` |
| **OpenMolcas** | `/home/ecbrown/src/OpenMolcas` | `https://github.com/ecbrown/OpenMolcas/tree/ecbrown` (`100%` 7-bit ASCII + LGPL v2.1 header) | `9fa6c7cbf7` | `rasscf.exe`, `rassi.exe` |
| **Dalton** | `/home/ecbrown/src/dalton` | `https://github.com/ecbrown/dalton/tree/ecbrown` | `7609081232` | `dalton.x` |
| **DIRAC** | `/home/ecbrown/src/dirac` | `https://github.com/ecbrown/dirac/tree/ecbrown` & `https://gitlab.com/ecbrown/dirac/-/tree/ecbrown` (`28,881` commits; `:stieltjes` `.gitmodules` fixed & 9 deleted `>100 MiB` `.out` blobs stripped) | `6b68ebe284` | `dirac.x` |

---

## 6. Exact Verification & Reproduction Commands

```bash
# 1. Build out-of-source C17 + WL15 + evaluated .nb targets and run all 8 Triple-Stack CTests
cmake --build /home/ecbrown/src/QTAIM/build -j 6
ctest --test-dir /home/ecbrown/src/QTAIM/build -j 1 --output-on-failure

# 2. Run standalone WL15 L_chem {dyadic, G} horizon interrogation verifier (respecting 4-seat cap)
/home/ecbrown/src/QTAIM/wolfram/run_seat_guarded_wolfram.sh \
  /usr/local/bin/wolfram \
  /home/ecbrown/src/QTAIM/wolfram/InterrogateHorizonsLChem.wls \
  /home/ecbrown/src/QTAIM

# 3. Rebuild all 55 static site pages (0 awaiting review, 0 problems) and deploy live
python3 /home/ecbrown/src/QTAIM/tools/build_site.py --rfwb /home/ecbrown/src/rfwb
python3 /home/ecbrown/src/QTAIM/tools/upload.py --go
```

---

## 7. v1.5.0 work in progress (stopped 2026-12-02, uncommitted)

Out of agent credits mid-task. State, open problems, and resume order are recorded in the session handoff artifact
(`~/.gemini/antigravity-cli/brain/e991acf0-caaf-4aa8-bf8e-b4824c423534/handoff.md`). Summary:

- Uncommitted in this repo: `src/qtaim_h2p_lchem.c` (new), `include/QTAIM.h`, `CMakeLists.txt` (1.5.0), `CONVENTIONS.md`, `src/QTAIM.c`, `src/qtaim_linalg.c`, `wolfram/*`, `tests/test_qtaim_c.c`, `site.json`, `tools/build_site.py`, `site/*`.
- CTests: 8/8 pass on v1.5.0 (C17, amalgamation, native WL15, WL15 FFI parity on 30 observables, notebook replay, example).
- Site: "The Climb" renamed "The Ladder" in source but not built; `/climb/` redirect emitter written; rung pages other than `h2p-lchem-max` are unverified drafts.
- Not done: review gate, `conventions.html` 1.5.0, host-fork sync, push, deploy. Live site and forks remain v1.4.0.
- Notation: never print literal `{dyadic, G}`; write "side by side in dyadic and Geometric Algebra G form".
