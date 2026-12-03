# `QTAIM` Architecture, Zero-ODE Solvers, & Dirac–Maxwell Subsystem Horizon Handoff

## Current implementation update (2026-12-03)

- The H₂⁺/HD⁺ summit is a finite variational model. `E_QED_tot` includes only the fixed-nucleus electronic leading
  O(α³) Bethe-log radiative contact term. The published table is interpolated on 0–7 bohr and QED requests above
  7 bohr are rejected; finite-mass recoil terms and higher radiative orders are omitted. See
  [SCIENCE_HANDOFF.md](SCIENCE_HANDOFF.md) for the derivation, sources, and remaining limits.
- Channel assembly reuses basis values at quadrature nodes and uses OpenMP across independent matrix rows. Each matrix
  element keeps a fixed quadrature accumulation order. Serial and threaded H₂⁺ results compare bit for bit. See
  [PERFORMANCE_HANDOFF.md](PERFORMANCE_HANDOFF.md); a preliminary local default-build sample measured 2.33× at 22
  threads, while an optimized Release-build benchmark remains to be done.
- `cmake --build build -j 22` succeeded. All eight CTests passed, including modular and amalgamated C, native Wolfram,
  C/Wolfram FFI parity, evaluated notebook replay, and examples. The site builder produced 55 pages in 8 sections with
  zero problems.
- The v1.4.0 architecture and v1.5.0 checkpoint below are historical notes. Recheck Git and hosted-site state before
  resuming work. The configured website mirror is `site.local.json`; `tools/upload.py --go` also publishes staged data,
  so use its `sync_tree` helper for a site-only mirror when data publication is not requested.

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
cmake --build /home/ecbrown/src/QTAIM/build -j 22
OMP_NUM_THREADS=22 OMP_DYNAMIC=FALSE ctest --test-dir /home/ecbrown/src/QTAIM/build -j 1 --output-on-failure

# 2. Run standalone WL15 L_chem {dyadic, G} horizon interrogation verifier (respecting 4-seat cap)
/home/ecbrown/src/QTAIM/wolfram/run_seat_guarded_wolfram.sh \
  /usr/local/bin/wolfram \
  /home/ecbrown/src/QTAIM/wolfram/InterrogateHorizonsLChem.wls \
  /home/ecbrown/src/QTAIM

# 3. Rebuild all static site pages
python3 /home/ecbrown/src/QTAIM/tools/build_site.py --rfwb /home/ecbrown/src/rfwb
```

For a site-only local mirror, load `site_host.local_dir` from ignored `site.local.json` and call
`tools.upload.sync_tree("docs", site_host.local_dir)`. `tools/upload.py --go` also publishes staged data to the data
host; only run it when that separate upload is explicitly requested. Pushing `master` publishes the committed `docs/`
tree through GitHub Pages; both actions require the maintainer's explicit authorization.

---

## 7. Historical v1.5.0 checkpoint (2026-12-02)

An earlier session stopped with the v1.5.0 implementation, site review, push, and deployment still in progress. Its
“uncommitted” and “not done” statements are obsolete after the 2026-12-03 update above. The old private session handoff
is intentionally not required to resume this repository; use `SCIENCE_HANDOFF.md` and `PERFORMANCE_HANDOFF.md`.
