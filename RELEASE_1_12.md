# AIM 1.12.0

This release extends `libqtaim` and `QTAIM-WFX-3.0` across relativistic four-component pair densities and interacting quantum atoms (IQA), static and pulsed electromagnetic fields, linear frequency-response density matrices, multi-frame trajectories, multipole approximate density guides with persistent superbasins, and a multicomponent non-Born–Oppenheimer (`MC-QTAIM`) prototype. The calculation gives the fields. The action gives balance laws for every region. The selector determines the atoms. AIM is computed on them.

## Relativistic four-component IQA, current, and kinetic sources

- Four-component Dirac–Coulomb–Breit (`4c`) and exact two-component (`X2C`, `n_prim_s == 0`) spinor loaders (`qtaim_wfx_4c_density_*`), including `4C-DHF` occupation density matrices and ghost-center filtering.
- Relativistic Dirac three-current evaluation (`qtaim_wfx_4c_density_eval_current`, `qtaim_wfx_4c_density_eval_current_batch`), Zero-ODE interatomic-surface current flux (`qtaim_wfx_4c_ias_current_flux`), and relativistic kinetic density callbacks (`qtaim_wfx_4c_density_as_kinetic_source`, `qtaim_ctx_set_basin_kinetic`).
- Four-component pair density and Coulomb, Gaunt, and Breit IQA (`qtaim_wfx_4c_density_eval_pair_density`, `qtaim_wfx_4c_density_xc_info`, `qtaim_wfx_4c_iqa`), separating one-electron and two-electron contributions with `<K2RDM>` cumulants and adaptive KD-tree multipole compression. On native DIRAC wavefunctions (`bench_dirac`), `hf_kitchen.wfx` verifies in `4.39 s`, and `uo2_native_DIRAC.wfx` (`CI_UNRELAXED`, tolerance `5e-3`) verifies across `3` basins on state `1` (`374.96 s`, `2,208,678` points, population residual `-5.80e-4`) and state `2` (`369.31 s`, `2,187,888` points, population residual `-2.31e-4`).

## QTAIM-WFX-3.0 fields, response density matrices, and trajectories

- Static and pulsed electromagnetic field metadata and point evaluation (`qtaim_em_field_spec`, `qtaim_em_pulse_mode`, `qtaim_wfn_get_em_field`, `qtaim_wfn_set_em_field`, `qtaim_wfn_get_em_pulse_modes`, `qtaim_wfn_set_em_pulse_modes`, `qtaim_wfx_4c_density_get_em_field`, `qtaim_wfx_4c_density_get_em_pulse_modes`, `qtaim_em_field_eval_point`).
- Linear frequency-response one-particle and two-particle reduced density matrices (`qtaim_freq_response_meta`, `qtaim_wfn_freq_response_1rdm_count`, `qtaim_wfn_get_freq_response_1rdm`, `qtaim_wfn_freq_response_2rdm_count`, `qtaim_wfn_get_freq_response_2rdm`, and the matching `qtaim_wfx_4c_density_freq_response_*` accessors).
- Multi-frame `<Frame>` trajectory loading, appending, and spacetime critical-point search (`qtaim_wfx_frame_meta`, `qtaim_wfx_frame_count`, `qtaim_wfx_load_frame`, `qtaim_wfn_get_frame_meta`, `qtaim_wfn_set_nuclear_velocities`, `qtaim_wfx_4c_frame_count`, `qtaim_wfx_4c_load_frame`, `qtaim_wfx_append_frame`, `qtaim_spacetime_eval_frames`, `qtaim_search_spacetime_critical_points`, `qtaim_spacetime_eval_4c_frames`, `qtaim_search_spacetime_4c_critical_points`).
- Ten legacy `.wfn` test fixtures under `tests/data/` are replaced by `.wfx` fixtures (`13` `.wfx` files added).

## Multipole approximate density, basin guides, and persistent superbasins

- Breaking rename of the opt-in `1.11.0` `qtaim_cartoon*` critical-point seed API to `qtaim_multipole_approx_density*` (`qtaim_multipole_approx_density`, `qtaim_multipole_approx_density_options`, `qtaim_multipole_approx_density_report`, `qtaim_multipole_approx_density_build_source`, `qtaim_multipole_approx_density_build_wfn`, `qtaim_multipole_approx_density_eval`, `qtaim_multipole_approx_density_eval_center`, `qtaim_multipole_approx_density_as_source`, `qtaim_multipole_approx_density_destroy`, `qtaim_search_critical_points_multipole_approx_density`, `qtaim_search_critical_points_multipole_approx_density_source`), mirrored in `wolfram/QTAIM.wl` and `wolfram/QTAIMC.wl`.
- Basin-integration density sources and guides (`qtaim_integrate_density_basins_flow_source`, `qtaim_ray_basin_source`, `qtaim_ctx_set_basin_guide`), seeding exact critical-point refinement and Biegler–König flow pre-refinement from the context guide when present.
- Persistent superbasin topology for field-modulated densities (`qtaim_persistence_peak`, `qtaim_persistence_report`, `qtaim_persistence_superbasins`, `qtaim_persistence_superbasins_wfn`) pairing field-induced local maxima back to each `superbasin_maximum`, together with two-basin operator matrix elements (`qtaim_superbasin_op_options`, `qtaim_superbasin_op_pair`, `qtaim_superbasin_pair_operator`).

## Multicomponent non-Born–Oppenheimer prototype

- New `src/qtaim_mc.c` module (`qtaim_mc_state`, `QTAIM_MC_MAX_SPECIES`, `qtaim_mc_state_create`, `qtaim_mc_state_load_file`, `qtaim_mc_state_load_buffer`, `qtaim_mc_state_destroy`, `qtaim_mc_state_attach_electrons_wfn`, `qtaim_mc_state_attach_electrons_source`, `qtaim_mc_state_add_species_gto`, `qtaim_mc_state_add_species_source`, `qtaim_mc_state_set_species_ea_2rdm`, `qtaim_mc_state_get_info`, `qtaim_mc_state_get_species_info`, `qtaim_mc_state_as_density_source`, `qtaim_mc_state_as_kinetic_source`, `qtaim_mc_state_eval_point`, `qtaim_mc_integrate_basins`).
- Parses `<Non-BO Quantum Species>` blocks in `QTAIM-WFX-3.0`, evaluates the mass-weighted multicomponent density `Γ_MC(r) = Σ_s (m_e / m_s) ρ_s^(1)(r)` and species-resolved kinetic densities `(G_s, K_s, L_s)` from Gaussian basis sets or callbacks, and integrates species properties over the shared `Γ_MC` zero-flux partition (`tests/test_mc_qtaim.c`, `tests/test_lchem_kitchen_sink.c`).

## Build, portability, and test coverage

- All CTest targets enforce `RUN_SERIAL` (`ctest -j1`) so that each multi-threaded basin test holds the full machine without oversubscription.
- Portability fixes for `-O3` string-builder bounds under GCC 16 and MinGW-w64 (`src/qtaim_wfx.c`), unused static helpers under Clang 23, Intel `icx 2026.0.0`, and `zig cc 0.17.1` (`src/qtaim_wfx_4c_iqa.c`), and `<stdatomic.h>` / `TIME_UTC` fallbacks under `tcc 0.9.28rc` (`tests/qtaim_test_threads.h`, `tests/test_basin_guide.c`, `toy/`).
- Verification on Linux (`Intel Core i9-14900K`, 24 cores / 32 threads):
  - Stack 1 C17 serial suite (`build-v112`): `214` of `214` tests passed (`2485.87 s`).
  - Stack 2 and Stack 3 Wolfram Language 15 suite (`build/`): `21` of `21` tests passed (`1176.93 s`), with `build/notebooks/QTAIM_TripleStack.nb` evaluated out of source.
  - Library manual (`qtaim_manual_check`): `45` of `45` build targets and `35` of `35` bounds passed (`51`-page `qtaim-manual.pdf`).
  - Compiler and cross-compilation build check (`0` warnings across `16` passing configurations): Linux `gcc` (`-O3`), `clang 23.1.5` (with OpenMP 5.1 and C-only `-O3`), Intel `icx 2026.0.0` (`-O3`), `tcc 0.9.28rc` (`204` of `204` C targets), Windows `x86_64-w64-mingw32-gcc 16.2.0` (`203` of `203` PE `.dll`/`.a`/`.exe` targets), all `6` `zig cc 0.17.1` cross targets (`linux-x86_64`, `linux-aarch64`, `linux-riscv64`, `windows-x86_64`, `macos-aarch64`, `freebsd-x86_64`), and `C++17` header checks of `include/QTAIM.h` and `amalgamation/QTAIM.h` under `g++`, `clang++`, `icx`, `x86_64-w64-mingw32-g++`, and all `6` `zig c++` targets. Cross-compiled Windows, macOS, ARM64, RISC-V, and FreeBSD binaries were built on Linux, not executed on native target hosts in this release.

## Limits and development

- `1.12.1` carries the DIRAC QTAIM integration test suite, standardized `.QTAIM` output, and the DIRAC Zoo updates.
- `1.12.2` carries performance work (`UO2` flow setup and Pass 2 IQA, `LiH` natural flow, guide tuning) and the moved-back Part 12 items from `HANDOFF.md`.
- `1.12.3` carries cross-architecture SIMD optimizations, native target-OS CTest runs, and CMake cross-compiler wrapper refinements, followed by the five-host amalgamation sync (`PySCF`, `CP2K`, `OpenMolcas`, `Dalton`, `DIRAC`) at the close of the `1.12.*` series.
- `1.13.0` targets relativistic `MC-QTAIM` and DIRAC spectroscopy; `1.14.0` targets periodic solids (`Elk`).
