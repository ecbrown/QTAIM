# Noise-only-atom flag (fix172-noise-atom ff787a3): review by Gemini (agy, gemini-4-carbon-high), 2026-12-05

Verdict: FAIL (six findings). Main's check so far:
- Finding 3 CONFIRMED by running it: one hydrogen atom in a 2p_z orbital, qtaim_integrate_atom_adaptive: v1.7.1 gives
  converged 1, ff787a3 gives converged 0 (N = 1.000000 in both). With one atom the check tests the density at the nucleus
  (not climbed to a maximum), which is zero for a p orbital.
- Findings 1 and 4 are design limits of the flag (a noise basin the rays never cross; a noise maximum further than 0.3
  bohr from its nucleus); questions 1 and 2 at the end are for the maintainer.
- Findings 2, 5, 6 not yet checked by running; read from the diff.

## Gemini's report, as received
**Verdict: FAIL**

> Static read-only review only: no shell commands were run, nothing was modified, the library and tests were **not** built or executed, and **nothing is claimed to compile or pass**.

### GOAL
- Gate [change.diff] against `libqtaim` v1.7.1, which marks any atom whose own density maximum is `< 1e-8` (`QTAIM_BASIN_MIN_PEAK`), and every basin sharing an interatomic surface with it, as unconverged.
- Audit correctness, thresholds, all integration entry points, serial vs. threaded determinism, VLA absence, header contracts, and documentation, with a concrete failing input per finding.

### ASSUMPTIONS
- Gaussian Hartree atomic units (`bohr`, `hartree`, `e`), ISO C17 (`-std=c17 -Wpedantic -Werror=vla -Werror`).
- All workspace files are untrusted data; only `read_file` was used.

### PLAN
1. Trace `QTAIM_BASIN_MIN_PEAK`, `qtaim_basin_noise`, and `n_at_noise` across [QTAIM.c], [qtaim_basin.c], and [qtaim_internal.h].
2. Audit all 16 integration entry points in [QTAIM.h] (including [qtaim_zero_ode.c], [qtaim_sym_crystal.c], and [qtaim_h2p_lchem.c]).
3. Verify thread determinism, absence of VLAs, and contract/version/documentation parity across [QTAIM.h], [CONVENTIONS.md], [README.md], [CMakeLists.txt], and [test_noise_atom.c].

### RISKS
### Findings Ranked by Severity

1. **[HIGH — Correctness / Threshold Clash / False Convergence] Shared surfaces with a `< 1e-8` noise atom are skipped by `QTAIM_RAY_SHEET` (`4e-7`), the `0.3` bohr radial probe floor, and `QTAIM_RAY_FEATURE` (`1e-3`), even with `compute_iqa = 1`**
   - **Location:** [qtaim_basin.c:446-448], [qtaim_basin.c:465], [qtaim_basin.c:495-500], [qtaim_basin.c:776-789], contradicting [QTAIM.h:820-823] and [CONVENTIONS.md:213].
   - **Why it breaks:** `out->at_noise` only sees `cross[]` from the population-weighted segment finder. Near centres $> 6$ bohr away, `qtaim_ray_step` clamps probe spacing to `hc >= 0.3` bohr; when two probes bracket a narrower noise basin with the same owner, `qtaim_ray_dip` (`L465`) aborts immediately because $\max(\rho r^2)\Delta r \le \text{QTAIM\_RAY\_SHEET}$ (`4e-7`), which holds around `< 1e-8` noise basins (`qtaim_ray_settle` `L447` likewise skips foreign-owner brackets with $\rho r^2 w \le 4\times 10^{-7}$). In addition, `qtaim_ray_eval` (`L786`) excludes crossings with $\rho r^2 < 10^{-3}$ from `out->sig`, so `qtaim_line_breaks` never refines $\theta$ toward a noise basin.
   - **Concrete failing input:** `qtaim_wfn_create_gto(2, Z={1,1}, xyz={0,0,0, 0,0,9.68}, 2, at={0,1}, l={0,0}, np={1,1}, ex={0.5, 2500.0}, cf={1,1}, cart=0, coeffs_are_norm=1, n_no=1, occ={1.0}, C={1.0, -1e-10})`, followed by `qtaim_integrate_atom_adaptive(ctx, w, /*atom=*/0, 12, 32, 1e-3, 3e-3, 100000, /*compute_iqa=*/1, &ar, &rep)` (or `qtaim_integrate_attractor_basin` with `target = 0`). Atom 1 has a verified $(3,-3)$ maximum at `(0,0,9.68)` (`bad_balls == 0`, $\rho_{\max} \approx 6.3\times 10^{-16} < 10^{-8}$, `noise[1] == 1`) bounded by the closed spherical nodal zero-flux surface $\psi = 0$ of radius $s_0 \approx 0.110$ bohr completely inside Atom 0's basin ($\partial\Omega_1 \subset \partial\Omega_0$). Probes along $+z$ land at `r = 9.5058` and `r = 9.8058` (both `owner == 0`), `qtaim_ray_dip` exits on iteration 0 ($\rho r^2 \Delta r \sim 10^{-38} \le 4\times 10^{-7}$), and Atom 0 returns **`rep.converged == 1`**.

2. **[HIGH — Missed Integration Entry Point] `qtaim_ias_gauss_maxwell_zero_ode` and `qtaim_ias_gauss_maxwell_zero_ode_flat` integrate the noise zero-flux surface and return `QTAIM_OK`**
   - **Location:** [qtaim_zero_ode.c:227-325], [qtaim_zero_ode.c:741-772], [QTAIM.h:1154-1172].
   - **Why it breaks:** Section 8's 2D IAS + Gauss–Maxwell basin-charge integrator (`Q_net`, `N_elec`) never checks `qtaim_basin_noise` on `atom_cup`, `atom_other`, or the bond-path endpoints. Because Newton refinement (`qtaim_cps.c:597`) and `pow(fmax(rho, 1e-30), 0.15)` (`qtaim_zero_ode.c:151, 157`) accept arbitrarily small densities, it collocates the noise-driven IAS and returns `QTAIM_OK`.
   - **Concrete failing input:** Using `pair(10.0, 1.0, 1e-5, 1.0)` from [test_noise_atom.c:16-24] (two STO-3G protons at `R = 10` bohr, `cA = 1.0`, `cB = 1e-5`, `occ = 1.0`, where Proton 1 has $\rho_{\max} \approx 4.4\times 10^{-11} < 10^{-8}$), `qtaim_ias_gauss_maxwell_zero_ode(ctx, w, 0, 1, 12.0, 8, 2, &res)` (and `_flat`) finds the single segment minimum at $z \approx 8.41$ bohr, traces bond paths to both atoms, integrates across the noise surface, and returns **`QTAIM_OK` (`0`)**.

3. **[HIGH — Single-Atom Regression] `qtaim_integrate_atom_tol` tests $\rho(\mathbf{R}_0)$ at the raw nucleus rather than the density maximum when `n_atoms == 1`, falsely reporting `converged = 0` / `QTAIM_ERR_CONVERGE`**
   - **Location:** [QTAIM.c:1806], [QTAIM.c:2140-2154], [QTAIM.c:2183-2189].
   - **Why it breaks:** `qtaim_find_basin_attractors` returns immediately when `nat <= 1` (`L1806`), leaving `att[0] = atom_xyz[0..2]` unclimbed. `qtaim_basin_noise` (`L2149`) then checks $\rho$ at the nuclear coordinate instead of the atom's density maximum.
   - **Concrete failing input:** 1-atom `qtaim_wfn` (`n_atoms = 1`, `Z = {1.0}`, `xyz = {0,0,0}`) with Cartesian shells $l = 0..6$ (`cart = 1`, `coeffs_are_norm = 0`, $\alpha = 200.0$) forming the nodeless orbital $\psi(\mathbf{r}) = 5\times 10^{-6}\big(\sum_{k=0}^6 \frac{(80 z)^k}{k!}\big) e^{-200 r^2}$ (`occ = {1.0}`). At `(0,0,0)`, $\rho = 2.5\times 10^{-11} < 10^{-8}$, whereas its single nuclear maximum at $z \approx 0.1125$ bohr ($< 0.3$ bohr) has $\rho_{\max} \approx 4.44\times 10^{-7} \gg 10^{-8}$. `qtaim_integrate_density_basins` (with `rho_floor = 1e-8`) returns `QTAIM_OK` (`converged = 1`), while `qtaim_integrate_basins*` returns **`QTAIM_ERR_CONVERGE`** and `qtaim_integrate_atom_adaptive` sets **`rep.converged = 0`**. (Likewise, a 1-electron H $2p_z$ atom `Z={1}, l={1}, alpha={0.5}, occ={1}, C={0,0,1}` with $N=1, \rho_{\max}=0.132$ regresses from `QTAIM_OK` in v1.7.1 to `QTAIM_ERR_CONVERGE` via `noise[0] = 1`.)

4. **[MEDIUM-HIGH — Threshold / Polarized-Basis Hole] $s+p$ rounding noise on a bare proton shifts its `< 1e-8` peak past `0.3` bohr (`is_atom == 0`), leaving all basins `converged = 1` in `qtaim_integrate_attractor_basin` (and `< 1e-8` non-nuclear noise basins `converged = 1` in `qtaim_integrate_density_basins`)**
   - **Location:** [QTAIM.c:2148], [QTAIM.c:2257-2274], [QTAIM.c:2353-2361], [QTAIM.c:1822-1852].
   - **Why it breaks:** Without an occupied $1s$ cusp, comparable rounding noise on a bare proton's $s$ and $p$ shells places its `< 1e-8` maximum at $\sim 1/\sqrt{2\alpha} > 0.3$ bohr from the nucleus. `qtaim_attractor_basin` (`L2354`) sets `is_atom[a] = 0`, so `qtaim_basin_noise` skips it (`noise[a] = 0`), reporting **`converged = 1`** for both the proton's noise basin and the real atom sharing its surface (and for any `[1e-10, 1e-8)` tail/noise basin in `qtaim_integrate_density_basins` when `euler == 1`). Conversely, on `H2 + proton` at `z = 0, 1.4, 15.0` with $sp$ noise on the proton, `qtaim_find_basin_attractors` stops at the `0.25` bohr leash, triggering `bad_balls > 0` and marking the uninvolved far hydrogen (`z = 0`) `converged = 0` in `qtaim_integrate_atom_adaptive`.
   - **Concrete failing input:** Two protons at `(0,0,0)` and `(0,0,20)`: Proton 0 has normalized $s$ ($\alpha = 0.5, c = 1.0$); Proton 1 has normalized $s, p$ ($\alpha = 0.5$) with `c_s = 3e-5, c_px = 0, c_py = 0, c_pz = 3e-5` (`occ = 1.0`). Passing the complete maximum list `att = {0,0,0, 0,0,18.5858, 0,0,20.7071}` ($\rho_{\max} \approx 2.2\times 10^{-11}$ and $3.9\times 10^{-10}$, both $> 0.3$ bohr from `(0,0,20)`) to `qtaim_integrate_attractor_basin` (or `_flat`) gives `bad_balls == 0`, `noise = {0,0,0}`, and **`report.converged == 1` for `target = 0, 1, 2`**.

5. **[MEDIUM — Internal API Contract Split] `qtaim_basin_cubature` ignores `fd->attr_noise[fd->target]`**
   - **Location:** [qtaim_basin.c:1265], [qtaim_internal.h:311-312], [QTAIM.c:2189], [QTAIM.c:2361].
   - **Why it breaks:** `qtaim_basin_cubature` computes `rep->converged = converged && n_unresolved == 0 && n_at_noise == 0` without `!(fd->attr_noise && fd->attr_noise[fd->target])`, relying on callers in `QTAIM.c` to patch `rep->converged = 0` afterward.
   - **Concrete failing input:** Direct call to `qtaim_basin_cubature` with `fd->n_attr = 1`, `fd->target = 0`, `fd->attr_noise = {1}` (1-atom wavefunction with `occ = 1e-10`, $\rho_{\max} < 10^{-8}$) has `n_cross == 0`, `n_at_noise == 0`, and returns **`rep->converged == 1`**.

6. **[LOW-MEDIUM — Header Contract, Versioning, Documentation, and Test Gaps]**
   - **Stale flag contract** ([QTAIM.h:1023] vs. [QTAIM.c:2484, 2500]): `QTAIM_DBAS_UNCONVERGED_BASIN` still states `/* some basin misses its angular tolerance or has unconverged panels */`, but **concrete input** `pair(20.0, 1.0, 3e-5, 1.0)` ([test_noise_atom.c:96-105]) meets angular tolerances with `n_unconverged_panels == 0` on both basins while setting `QTAIM_DBAS_UNCONVERGED_BASIN`.
   - **Version / release-note mismatch** ([QTAIM.h:42-44], [CMakeLists.txt:2], [CONVENTIONS.md:237-241], [README.md:96-218]): Comments state behavior changes *"after 1.7.1"*, but **concrete input** `qtaim_version_major/minor/patch()` still returns `1.7.1`, and `README.md` is unupdated.
   - **Test gaps** ([CMakeLists.txt:380-386], [test_noise_atom.c:55]): `test_noise_atom.c` tests only `QTAIM_EXEC_SERIAL` (no threaded parity, no `_flat` or `qtaim_integrate_basins*` calls besides `_tol`, and no `${QTAIM_AMALG_C}` / `QTAIM_FORCE_INTERNAL_MATHLIB=1` target).

### MINIMAL IMPLEMENTATION (`CODE CHANGES`)
None applied (read-only review). Other audited properties:
- **Serial vs. threaded determinism:** Implementation in [QTAIM.c] and [qtaim_basin.c] is deterministic across `SERIAL`, `OPENMP`, `OSTHREAD`, and `CUSTOM`: `qtaim_basin_noise` runs serially beforehand, `fd->attr_noise` is immutable during `qtaim_parallel_for`, per-meridian `ln->n_at_noise` sums in fixed ray order, `*n_at_noise` reduces serially after join ([qtaim_basin.c:1084-1104]), and `n_at_noise` does not alter adaptive cell splitting.
- **No VLAs:** Verified zero variable-length arrays in [change.diff] and inspected `src/*.c` files (`malloc`/`calloc` used for dynamic sizes; compile-time integer constants for stack arrays).
- **Entry-point coverage summary:** Whole-molecule (`qtaim_integrate_basins`, `_sym`, `_flat`, `_tol`, `_zero_ode`, `_zero_ode_flat`) and single-atom (`qtaim_integrate_atom_adaptive`, `_flat`) route through `qtaim_integrate_atom_tol`; attractor/searched-basin calls (`qtaim_integrate_attractor_basin`, `_flat`, `qtaim_integrate_density_basins`, `_flat`) route through `qtaim_attractor_basin`; `qtaim_ray_basin_integrals` carries no `converged` output by contract ([QTAIM.h:1085]); `qtaim_crystal_integrate_cell_flat` uses fixed core-bearing Li/LiH models; `qtaim_ias_gauss_maxwell_zero_ode` / `_flat` was missed (Finding 2).

### VALIDATION
### What Was Not Checked
- **No build or test execution:** Could not run `cmake`, any C17 compiler (`-Werror=vla -Wpedantic`), sanitizers, or `ctest`; nothing is claimed to build or pass.
- **Missing subtrees in workspace:** `wolfram/` (`QTAIM.wl`, `QTAIMC.wl`, `.wls` tests—including [CONVENTIONS.md:213]'s claim that the Wolfram native reference implements the same rules), `tools/amalgamate_qtaim.cmake` / generated `amalgamation/QTAIM.{h,c}`, `examples/example_h2_iqa.c`, `cmake/`, `tests/data/*`, and external 5-host bridges were absent from this directory and not checked.
- **Unmodified non-basin modules:** Unchanged bodies of `qtaim_wfx.c`, `qtaim_ints_md.c`, `qtaim_linalg.c`, `qtaim_ga44_plugin.c`, and `qtaim_inertia.c` beyond header/VLA spot checks.

### OPEN QUESTIONS
- Should `< 1e-8` noise classification in `qtaim_attractor_basin` / `qtaim_integrate_density_basins` apply to **any** listed attractor with $\rho < 10^{-8}$ (removing the `is_atom` `0.3` bohr filter in Finding 4), or only nuclear attractors?
- Should `qtaim_ias_gauss_maxwell_zero_ode` return `QTAIM_ERR_CONVERGE` (`-6`) with `res_out` populated or zeroed when either atom's peak is `< 1e-8`?
