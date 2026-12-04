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
  1. **Stack 1 — Pure ISO C17 (`libqtaim` + `dist/QTAIM.{h,c}`):** Zero `_Complex`, zero VLAs (`-Werror=vla`), bit-deterministic 4-backend linear algebra (`Internal` Double-Double `2xIEEE754`, `OpenBLAS`, `BLIS`, `MKL`), 256-blade West-Coast `G_{4,4,0}` multivector engine (`src/qtaim_ga44.c`), and the Zero-ODE variational IAS surface solver (`src/qtaim_zero_ode.c`).
  2. **Stack 2 — Native Wolfram Language 15 (`wolfram/QTAIM.wl`):** Pure WL15 implementation of all critical-point, 3D punctured-Maxwell `IQA`, `G_{4,4,0}`, and the Zero-ODE IAS algorithm (`qtaimIASGaussMaxwellZeroODE`). The multistart critical-point search (`src/qtaim_cps.c`) has no native mirror; Stack 3 calls it through `qtaimCSearchCriticalPoints`, and the basins of the searched maxima through `qtaimCIntegrateDensityBasins`. The basin ray and angular rules (`src/qtaim_basin.c`), including the basin of a given maximum (`qtaimIntegrateAttractorBasin`), are mirrored natively.
  3. **Stack 3 — WL15 Calling C17 FFI (`LibraryLink` / `ForeignFunctionLoad`) & Pre-Evaluated Out-of-Source Notebook:** `build/notebooks/QTAIM_TripleStack.nb` (never committed to git; built and replayed by CTest `stack3_evaluated_notebook_replay`).

---

## 2. Newly Promoted Zero-ODE Subsystem APIs (`v1.4.0`)

Alongside steepest-ascent ODE ray bisection (`qtaim_integrate_basins`), `v1.4.0` promoted one **zero-ODE** surface solver for the linear first-order Liouville PDE `<grad rho, grad Theta_A>_0 = 0`:

1. **2D Bounded-Ball Chebyshev–Fourier IAS Collocation + Gauss–Maxwell Surface Flux (`qtaim_ias_gauss_maxwell_zero_ode` / `qtaimIASGaussMaxwellZeroODE`):**
   - Solves `((grad rho . n_out) / (|grad rho| |n_out|)) * rho^0.15 = 0` on `S_{A|B} cap B_{R_ball}(R_A)` via damped analytical-Hessian Gauss–Newton collocation (`K_tau = 12` Chebyshev x `M_phi = 12` Fourier modes).
   - Short-circuits in `0` iterations on symmetric `Pin(4,4)` mirror pairs (`H2+` `Q(H) = +0.50000000000000 e^-`).
   - Closes `partial(Omega_A cap B_{R_ball})` with the exact spherical cap on `S_{R_ball}(R_A)` so all `1/r^(l+2)` multipole tails cancel analytically, yielding `Q(Omega_A) = (1/(4 pi)) oint E_tot . n_out dS` via analytical Boys–Hermite electric-field evaluation (`H2O` `Q(O) = -1.166288 e^-`, error `1.85e-4 e^-`, `0` ODEs, `0` 3D grid points).
2. **`qtaim_integrate_basins_zero_ode` / `qtaimIntegrateBasinsZeroODE` is no longer zero-ODE:**
   - The one-neighbour decreasing-density DAG released in `v1.4.0` did not converge per atom (H2O RHF/6-31G* `N(O)` = 9.17366 at `(22,40,56)`, 9.09832 at `(48,96,100)`; ray integrator 9.16592), although totals closed.
   - Both names now return the ray integrator's `N`, `G`, `K`, `L` and take only `V_IQA` from a Becke grid assigned point by point with steepest ascent. Per-atom `V_IQA` depends on the vacuum convention; the ray integrator's `V_IQA` leaves vacuum regions of polyatomics uncovered (open defect). Anything quoting the old DAG numbers, including the `qa-h2o-lcao-zero-ode` page, needs recomputation.

---

## 3. Multicomponent density, RDM, and horizon status

- **Nonrelativistic MC-QTAIM:** `Gamma_MC(r) = sum_s (m_e/m_s) rho_s^(1)(r)` combines species one-body number-density marginals in a common body-frame coordinate. It is nonnegative, not necessarily strictly positive. The current QTAIM topology/basin API still accepts electron `qtaim_wfn` objects; it does not implement general multicomponent Gamma basins.
- **Relativistic electron sector:** `Gamma_e = J_e^0 = psi_e^dagger psi_e >= 0` is the electron-sector density returned by `qtaim_dirac_polar_mth`. It is not the all-particle `Gamma_MC` and may vanish at nodes. The horizon selector stores metadata; the optional Compton/Erf kernels are not consumed by core basin/IQA routines.
- **RDM hierarchy:** use species- and order-labeled `gamma_s^(1)`, `Gamma_st^(2)`, `Gamma_epp^(3)` for full non-BO H2+, and `Gamma_eHD^(3)` for full non-BO HD+. Their diagonal is the joint coordinate probability; lower RDMs are contractions. For ordered particle-counting normalization, `Tr Gamma_epp^(3) = 2`, while the corresponding unit-normalized joint probability integrates to 1; `Tr Gamma_eHD^(3) = 1`. State which convention is used. `Gamma_MC` depends on the one-body marginals; pair and three-body RDMs retain correlations.
- **Two distinct topologies:** the first is ordinary 3D critical-point and zero-flux basin topology of `Gamma_MC`. The full three-body density has joint-coordinate topology; after center-of-mass and rotational reduction its scalar internal-coordinate representation uses the three interparticle distances, their triangle domain, and the correct internal-coordinate measure. H2+ also has proton-exchange symmetry; HD+ has no H-D exchange symmetry. Any numerical factorization of a 3-RDM must name its convention and is not itself a unique physical topology. A fixed-R mass-only model has no quantum nuclear coordinates, so its plot must not be labeled as a proton 3-RDM result.
- **H$_2^+$ and HD$^+$:** proton exchange statistics in H$_2^+$ couples spatial exchange symmetry to nuclear spin and rotational state. H and D in HD$^+$ are distinguishable. For a spin-free Coulomb Hamiltonian, an equal-mass labeled control has the same symmetric ground-state spatial density as the physical exchange-even state; compare exchange-odd sectors only as separately labeled states, not as an added density term.
- **Future `Gamma_{i,j}` / `Gamma_i^mu` notation:** the Schwinger–Noether flux-traction matrix and Compton horizon are research proposals, not implemented ABI or zero-flux contracts. Orbital/spinor RDM matrix elements remain `rho_pq` and are not spatial species marginals.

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
