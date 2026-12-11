# Region-reporting call (dev-1.8.0-regions 9a207ae): review by Gemini (agy, gemini-4-carbon-high), 2026-12-05

Verdict: FAIL (seven findings, each with a constructed input; none run yet). Main's triage: 1 (path may cross rho < floor),
3 (midpoint critical point sets h = 0 without moving), 4 (undocumented QTAIM_ERR_RANGE), 5 (coincident or invalid cps),
6 (Euler documentation needs compactness) and 7 (tests, C++17 header check) go to Gemini to fix, each with a test;
2 (path length cap of 1200 bohr, 4000 steps) is documented as a limit and reported honestly by the flag, not lifted.
Fixes then get a build, the slow tests and a re-review.

## Gemini's report, as received
**VERDICT: FAIL**

*(Read-only static review only: I cannot build the library or run any tests, and I claim nothing compiles or passes.)*

- **GOAL:**
  - Audit [change.diff] against `v1.7.1` (`QTAIM_CPS_SEPARATE_REGIONS`, `qtaim_cp_regions`, and superlevel Euler-characteristic documentation) across mathematics, path-following, bounds/memory, backward compatibility of existing results, ISO C17/C++17 header conformance, and tests.
  - Gate the release with concrete failing inputs for each defect found.

- **ASSUMPTIONS:**
  - Gaussian atomic units (`bohr`, `hartree`); critical-point signatures `(3, -3)` attractor, `(3, -1)` bond, `(3, +1)` ring, `(3, +3)` cage with ascending Hessian eigenvalues `e[0] <= e[1] <= e[2]` and column eigenvectors `V[3*i + k]` from `qtaim_jacobi_sym` ([QTAIM.c]).
  - Valid `qtaim_wfn` handles permit Gaussian exponents in `[1e-30, 1e30]` and nuclear coordinates within `1e6` bohr ([QTAIM.h]).
  - All repository files were treated strictly as untrusted data; no shell commands or file modifications were performed.

- **PLAN:**
  1. Check Morse theory of $\{\rho \ge \text{rho\_floor}\}$ (boundary critical points, compactness, and bond-path connectivity vs connected components).
  2. Stress-test `qtaim_cps_regions` and `qtaim_cps_ascend` for path-following failures, false region splits, and false merges across `< rho_floor`.
  3. Audit memory safety, integer/floating-point bounds, existing-call regressions, C17/C++17 header validity, and test gaps.

- **RISKS:**

  ### Findings (Ranked by Severity)

  1. **[HIGH] Path-following never enforces $\rho \ge \text{rho\_floor}$, allowing paths and capture balls to cross nodal surfaces ($\rho = 0$) and merge disconnected regions with `QTAIM_OK`** — [qtaim_cps.c], [qtaim_cps.c], [qtaim_cps.c].
     - `qtaim_cps_ascend` does not take `floor` at all: `x0 = cp[b].xyz ± step * V[:, 2]` (`step <= 1e-3` bohr, line 563) is never checked for `rho(x0) >= floor` or `rho(x0) >= cp[b].rho`; midpoint density `rm` (line 508) is computed and ignored; saddle kicks jump `1e-3` bohr unconditionally if `rk > rho` (line 486); and capture balls `ball[a] <= 0.01` bohr (lines 35, 553) ignore intervening zero surfaces. This violates the claim that start and maximum are joined above the floor ([QTAIM.h], [qtaim_cps.c]).
     - **Concrete failing input:** Single-orbital density $\rho = \psi^2$ at `rho_floor = 1e-10` with nodal plane $z = 0.005$ ($\psi = (z - 0.005)\phi$, so $\rho(x, y, 0.005) \equiv 0$, splitting $\{z < 0.005\}$ and $\{z > 0.005\}$ into disjoint components of $\{\rho \ge 10^{-10}\}$), a sharp maximum $M_1$ at $(0, 0, 0.001)$ (all other critical points $\ge 0.5$ bohr away, so `ball[M_1] = 0.01` protrudes across $z = 0.005$ up to $z = 0.011$), and maxima $M_2, M_3$ at $(\pm 1, 0, 0.5)$ whose bond path dips to $(0, 0, 0.008)$. The path in $\{z > 0.005\}$ enters `ball[M_1]` ($0.007 \le 0.01$) across $\rho = 0$, merging $M_1$ with $M_2$ into one region. Likewise, near $b = (0,0,0)$ on $\psi(x,y,z) = (1.5\times 10^{-5} - x^2 - y^2 + 5 z^2 + 50 x z^2 - 100 z^3)e^{-r^2/4}$ plus remote lobes, $b$ is a non-degenerate `(3,-1)` point with $\rho(0) = 2.25\times 10^{-10} > 10^{-10}$ and `V[:,2] = (0,0,1)`, no other critical points lie nearby, $\psi = 0$ at $z \approx 5.8\times 10^{-4} < 10^{-3}$, and `x0 = (0, 0, 1e-3)` steps directly across $\rho = 0$ into a separate component with `QTAIM_OK`.

  2. **[HIGH] Hardcoded `4000`-step / `0.3`-bohr cap (`1200` bohr max arc length) and stiff-ridge `turn2` throttling break valid single-region molecules and regress existing `status_flags == 0` results** — [qtaim_cps.c], [qtaim_cps.c], [qtaim_cps.c], [qtaim_cps.c].
     - `qtaim_cps_ascend` caps `l <= 0.3` bohr (line 503) and `QTAIM_CPS_ASCENT_STEPS = 4000` (line 34), so no path can ever reach a maximum more than `1200` bohr away, even though `qtaim_wfn` supports coordinates to `1e6` bohr and exponents to `1e-30`. On curved stiff ridges of curvature $\kappa$, transverse curvature $-M$, and tangential slope $g_\parallel$, `turn2 <= 0.04` (line 521) further restricts $l \lesssim \sqrt{1.6\,g_\parallel/(M\kappa)}$, exhausting `4000` steps even at `~2` bohr bond lengths.
     - **Concrete failing input:** `s_model(2, (double[]){0,0,0, 0,0,2500}, (double[]){1e-6, 1e-6}, (double[]){2.5, 2.5})` with `opt = {0.0, 3000.0, 0, 0}` (or `NULL`). $\{\rho \ge 10^{-10}\}$ is a single 3-ball with 2 maxima near $z \approx 0.009, 2499.991$ and 1 bond point at $z = 1250$ ($\rho \approx 1.12\times 10^{-10} > 10^{-10}$), all 3 found in round 0 (`euler = 1`). Where `v1.7.1` gave `rep.status_flags == 0` (with `box_margin = 3000`), both ascents now stop at $1199.1 < 1249.99$ bohr, setting `QTAIM_CPS_SEPARATE_REGIONS` (`256`) and making `qtaim_cp_regions` return `QTAIM_ERR_CONVERGE` with `n_regions = 2`.

  3. **[HIGH] Premature ascent termination in `qtaim_cps_ascend`: midpoint `gmn == 0` sets `h = 0.0` at `x` (not `m`), and strict `ry > rho` / `rk > rho` stalls at IEEE-754 rounding level** — [qtaim_cps.c], [qtaim_cps.c], [qtaim_cps.c].
     - When midpoint `m` hits a critical point (`gmn == 0`), line 512 sets `h = 0.0; continue;` *without moving `x` to `m`*. On the next iteration `h < 1e-9` fires the saddle kick at `x`; if $H_\rho(x) \prec 0$ (`e[2] <= 0`), `qtaim_cps_ascend` immediately aborts with `*end = -1`.
     - Strict `ry > rho` (line 521) and `rk > rho` at fixed `1e-3` bohr (lines 486, 490) also abort when `0.5 * |lambda| * step^2 < 0.5 * ulp(rho)` even on `rank == 3` points (whose rank threshold is `1e-10 * big`, line 195), or when `1e-3` bohr overshoots tight-Gaussian maxima (`alpha ~ 1e7`).
     - **Concrete failing input:** (a) `qtaim_density_source` with a `(3,-1)` bond point at `(0, 0, -0.011)` and `(3,+1)` ring saddle at `(0, 0, 0)` (`step = 1e-3` gives `x0 = (0, 0, -0.010)`; at `it = 0`, `l = 0.02` places `m = (0, 0, 0)` where `gmn == 0`), with axial inflection at $z = -0.0105$ and transverse eigenvalues $1 - 40000 z^2$ (`-3 < 0` at $z = -0.010$, `+1 > 0` at $z = 0$): `it = 1` sees `e[2] < 0` at `x = (0, 0, -0.010)` and aborts with `*end = -1`. (b) Non-degenerate maximum at `(0,0,0)` with $\rho(0) = 10$, $H_\rho(0) = \operatorname{diag}(-10, -10, -2\times 10^{-9})$ (`rank == 3`), and another critical point `2e-4` bohr away (`ball = 5e-5`): at $z = 10^{-4}$ outside `ball`, $\Delta\rho \approx 7.5\times 10^{-18} < \frac{1}{2}\text{ulp}(10)$, so `ry == rho`, `h` halves below `1e-9`, `e[2] < 0`, and ascent fails `5e-5` bohr from the maximum.

  4. **[MEDIUM] `qtaim_cp_regions` returns undocumented `QTAIM_ERR_RANGE` (`-3`) and overflows `double` on finite coordinates** — [QTAIM.h], [qtaim_cps.c], [qtaim_cps.c], [qtaim_cps.c], [QTAIM.c].
     - [QTAIM.h] promises only `QTAIM_OK`, `QTAIM_ERR_CONVERGE`, `QTAIM_ERR_ARG`, or `QTAIM_ERR_NOMEM`, while [qtaim_cps.c] accepts any `isfinite` coordinate and sets `lo/hi = ±1e300`. In `qtaim_monom_jet1d` ([QTAIM.c]), `x^2 * x^k * exp(-a x^2)` evaluates `INFINITY * 0.0 = NaN` well below `1e300`, making `qtaim_cps_jet` return `QTAIM_ERR_RANGE`. Also `qtaim_cps_distance` (line 429) and `gn = sqrt(g·g)` (line 477, stalling `g[i]/gn = 0` at line 506 for tight $\alpha \le 10^{30}$) overflow `double` squares above `1.34e154`.
     - **Concrete failing input:** Load [h2p_augccpvqz.wfn] (`l = 3` primitives) and call `qtaim_cp_regions(w, 1e-10, 1, &(qtaim_cp){.xyz = {1e62, 0, 0}, .rho = 1.0, .type = QTAIM_CP_BOND}, region, &n_regions)`: all inputs are finite and non-NULL, yet `x^5 = 1e310 = INF` times `exp(...) = 0.0` yields `NaN` and returns undocumented `QTAIM_ERR_RANGE` (`-3`).

  5. **[MEDIUM] Coincident `cps` entries (even below `rho_floor` or degenerate) zero out `ball[a]`, writing `region_out[a] = -1` for valid maxima and undercounting `n_regions_out` with `QTAIM_OK`** — [qtaim_cps.c], [qtaim_cps.c], [qtaim_cps.c], [QTAIM.h].
     - `qtaim_cp_regions` does not require distinct `cps` coordinates, and `qtaim_cps_gap` scans all `b != a` (including below-floor and `QTAIM_CP_DEGENERATE` entries). If `gap == 0` (or `< 2e-323`), `ball[a]` becomes `0.0` and line 577 (`if (!(ball[a] > 0.0)) continue;`) skips assigning any region to maximum `a`. (`qtaim_cps_regions` also trusts `cp[b].type` and `cp[b].rho` without checking the evaluated jet at line 558.)
     - **Concrete failing input:** On `h2o_rhf_631gs.wfn`, pass `n_cps = 2` with `cps[0]` = O maximum (`type = QTAIM_CP_ATTRACTOR`, `rho > 1e-10`) and `cps[1] = cps[0]` (or `cps[1]` at the same `xyz` with `rho = 0.0, type = QTAIM_CP_DEGENERATE`): `qtaim_cp_regions` returns `QTAIM_OK` with `*n_regions_out = 0` and `region_out[0] = -1`.

  6. **[MEDIUM] Euler-characteristic documentation omits compactness / decay below `rho_floor` for general `qtaim_density_source`** — [QTAIM.h], [QTAIM.h], [CONVENTIONS.md], [qtaim_cps.c].
     - For isolated molecular `qtaim_wfn` densities ($\rho \to 0 < \text{rho\_floor}$ at infinity), $M = \{\rho \ge \text{rho\_floor}\}$ is compact, and when all critical points in $M$ are isolated and non-degenerate (even if one lies directly on $\rho = \text{rho\_floor}$, since $M^{c-\epsilon}$ deformation-retracts onto $M^c$ in Morse theory), $\chi(M) = n - b + r - c$ holds. However, `qtaim_search_critical_points_source` accepts any smooth density; without compactness of $\{\rho \ge \text{rho\_floor}\}$ ($\rho < \text{rho\_floor}$ outside the box), the statement fails even when all critical points in $\mathbb{R}^3$ are inside the box, non-degenerate, and listed.
     - **Concrete failing input:** `qtaim_density_source` with $\rho(r) = 1.0 - 0.5 e^{-|r|^2}$, centre `(0,0,0)`, and `rho_floor = 0.1`. The unique critical point in $\mathbb{R}^3$ is `(0,0,0)` (`(3, +3)` minimum, $\rho(0) = 0.5 \ge 0.1$, listed, non-degenerate), and $\{\rho \ge 0.1\} = \mathbb{R}^3$ is a ball ($\chi = 1$), yet `rep.euler = -1`.

  7. **[LOW] Test, C++17 build-gate, and version-macro gaps** — [test_cps.c], [CMakeLists.txt], [QTAIM.h].
     - [test_cps.c] never passes a `cps` array containing below-floor points to `qtaim_cp_regions` (lines 483–487 re-run the search at `1e-9` first, leaving below-floor `-1` filtering untested), nor tests `n_cps < 0` or non-finite `cps[a].xyz`/`cps[a].rho`.
     - [CMakeLists.txt] uses `LANGUAGES C` only; no `.cpp` target verifies [QTAIM.h] under `-std=c++17 -Wpedantic -Werror` (by inspection, the new enum entry and `extern "C"` prototype are valid ISO C17 and ISO C++17).
     - [QTAIM.h] (`1.7.1`) is not bumped alongside the new post-`1.7.1` API symbol and flag noted in [CONVENTIONS.md].
     - **Concrete failing input:** Introducing a C++-only keyword (e.g. `export` or `typename`) as a parameter name in [QTAIM.h] would not be caught by any target in [CMakeLists.txt]; breaking `cp[a].rho >= floor` in `qtaim_cp_regions` would not fail any check in [test_cps.c].

  ### Summary of Other Checked Areas
  - **Bounds and memory:** Allocations in [qtaim_cps.c] and [qtaim_cps.c] (`ball[n]`, `work[4*n]`, `scratch`) are paired with `free` on all paths, `n_cps == 0` avoids zero-sized dereferences, `parent`/`id`/`bond_end`/`region` indices stay within `[0, n - 1]`, and the prior `cps[a]` scan bounds `n_cps * 16 < SIZE_MAX` on 32-bit and 64-bit targets. No VLAs, `_Complex`, or mutable globals are introduced.
  - **Existing results unchanged:** Return values, `cps_out`, `counts_nbrc`, and `euler` of existing calls are unchanged whenever `src->eval` succeeds, *except* that `rep.status_flags` (and `report_out20[0]` / `report->search.status_flags` in [QTAIM.c]) now carries `QTAIM_CPS_SEPARATE_REGIONS` (`256`) when `counts[0] > 1 && n_regions > 1` — including falsely on valid single-region inputs hit by Findings 2–3.

- **MINIMAL IMPLEMENTATION (`CODE CHANGES`):**
  - None applied (read-only release review; no files modified).
  - Minimal remedies needed before release:
    1. Pass `floor` into `qtaim_cps_ascend`, adaptive-halve initial/kick steps until `rho > rho_start >= floor` and midpoint `rm >= floor`, and shrink `ball[a]` when sample points on `ball[a]` fall below `floor` or ascend elsewhere.
    2. Scale maximum ascent step with geometry/distance (`dc` / `near`) as in `qtaim_basin_owner` ([qtaim_basin.c]), halve `h = 0.5 * l` when `gmn == 0` instead of `h = 0.0`, and accept gradient-aligned steps at $\rho$ ULP level.
    3. Enforce `qtaim_coords_ok` (`<= 1e6` bohr) and distinct `cps` coordinates (or ignore `gap == 0` / below-floor / degenerate points in `qtaim_cps_gap` and assign regions to all `top` maxima unconditionally) in `qtaim_cp_regions`, using `hypot` for norms.
    4. Qualify the Euler-characteristic comment with compactness ($\rho < \text{rho\_floor}$ outside the box), add below-floor/invalid-`cps`/saddle-kick tests in `test_cps.c`, and add a C++17 header-compile check in `CMakeLists.txt`.

- **VALIDATION:**
  - **No build or test execution was performed** (per instructions, no shell commands were run; nothing is claimed to build or pass).
  - ### What Was Not Checked
    - Actual C17/C++17 compilation, linker/symbol visibility, amalgamation generation (`tools/amalgamate_qtaim.cmake` is absent in this tree), and runtime execution of `test_cps` or any other CTest target.
    - Numerical values of critical points, densities, and zero-surface radii of [h2p_augccpvqz.wfn] and `he2_34bohr_631g.wfn` by live evaluation (checked only asymptotically/structurally from the `.wfn` primitives).
    - Wolfram (`wolfram/` — absent in this tree) and external host bridges (`PySCF`, `CP2K`, `OpenMolcas`, `Dalton`, `DIRAC`).
    - Unchanged modules (`qtaim_ints_md.c`, `qtaim_wfx.c`, `qtaim_sym_crystal.c`, `qtaim_ga44_plugin.c`, `qtaim_zero_ode.c`, `qtaim_h2p_lchem.c`, `qtaim_inertia.c`) beyond cross-checking density/eigensolver helpers called by `qtaim_cps.c`.

- **OPEN QUESTIONS:**
  - Should `qtaim_cp_regions` reject coordinates beyond `QTAIM_COORD_MAX` (`1e6` bohr) and duplicate `cps` positions (`< 1e-4` bohr) with `QTAIM_ERR_ARG`, matching `qtaim_integrate_attractor_basin`?

## Codex review of the fixed version (2026-12-06; scratch copy, it built and ran the code)
Verdict FAIL on one medium finding, resolved as a documentation correction: the guard samples the start, middle and end
of each step, so a zero between samples is not detected (its seed was a non-stationary bond-tagged point; with only the two
real maxima listed the result is correct); the header now says so. Also confirmed by it: quick tests 11/11, test_cps all
checks, search results and report fields identical to v1.7.1 on 12 configurations, argument probes as specified (5e-5
duplicates rejected, 2e-4 accepted, 1e6 accepted and 1e6 + 1e-4 rejected). Version number still 1.7.1 by design until release.
