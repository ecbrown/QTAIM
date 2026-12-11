# hp-adaptive integrator and toy (dev-1.8.0-int a5ff82f, toy 5004a72): review by Gemini (agy, gemini-4-carbon-high), 2026-12-05

Verdict: FAIL (seven findings, each with a constructed input; none run yet). Main's triage:
- 3 (signed 32-bit overflow of the cell capacity when max_cells >= 2^29, a heap overflow), 4 (declaration binding and
  base-state checks in the toy), 5 (toy accepts or strips below-floor critical points; default: refuse, since index_sum
  would be wrong), 7 (non-finite options): Gemini fixes, each with a test.
- 1, 2, 6 and the strip-tail part of 7 concern rounding and error estimates far from the origin (translations of
  thousands of bohr). Gemini writes the regression tests for the failing inputs without changing the estimators; main
  runs them to see which really fail, then decides. The library port recentres each atom, which removes the translation.

## Gemini's report, as received
**Verdict: FAIL**

*I cannot build or run any code or tests in this review environment (read-only static inspection only); nothing is claimed to build or pass.*

---

### GOAL
- Re-review the `1.8.0` meridian `hp`-adaptive open-system integrator ([dev/integrator/]) and test model ([dev/toylc/] at `5004a72`) against [change.diff] and [earlier-review.md] as a release gate.
- Audit the four earlier-review fixes, the new position-rounding floor and error-estimate coverage, declaration binding, OpenMP thread determinism, and toy commit `5004a72` (`TOYLC_CP_BELOW_FLOOR`).

### ASSUMPTIONS
- **Inspection-only constraint:** Only `read_file` was used; no shell commands were run, nothing was modified, and all workspace file contents were treated strictly as data.
- **Arithmetic & threading model:** IEEE-754 binary64 (`DBL_EPSILON = 2^-52`), ISO C17 (`-ffp-contract=off` default vs FMA builds), OpenMP dynamic scheduling over independent cell tasks.
- **Summary of required checks:**
  - *Earlier Finding 1 (response quadratures):* Fixed at the origin for well-conditioned states via composite GK(7,15) `normal_mean` (`E_RULE`) and adaptive 2D `strip_integrals`, **but incomplete** for position-rounding/surface-defect terms (Finding 1) and strip tails (Finding 7).
  - *Earlier Finding 2 (perturbation symmetry):* `qti_perturbation.symmetry`, `tripwire_change`, 9-point two-azimuth `qti_azimuth_check`, and `qti_toy` clause (4) for all new `toylc` dials are added, **but** binding/compatibility gaps remain (Finding 4) and tripwires lack origin-distance scaling (Finding 6).
  - *Earlier Finding 3 (panel growth at rounding):* Fixed when `symmetry.origin` carries the shift (`resolved_early`), **but** breaks when the shift lies along the axis with `symmetry.origin` near `(0,0,0)` (Finding 2).
  - *Earlier Finding 4 (`eta` conditioning):* Extra Newton pass (`noise`) covers fixed-equation solver rounding near `(0,0,0)`, **but** misses coordinate-rounding and held-curve defect amplification `J(x)/J_W(y)` away from the saddle (Finding 1).
  - *Thread determinism:* Cell evaluations ([qti_cells.c]) write to disjoint `todo[i]` slots with no mutable shared/static state, and all value/error/status reductions run sequentially in cell-index order—bitwise deterministic across thread counts once `todo` allocation is valid (see overflow in Finding 3).

### PLAN
1. **Fix `swept` and `change` error estimates** ([qti_response.c]) to include `2 * DBL_EPSILON * sw.floor[k]`, evaluate `f + df` across the strip for `floor`, include the exact boundary variation `(f+df)(y)(J(x)/J_W(y)) - (f+df)(x)` in `E_MOVE`, and apply `saddle_rounding`'s position-rounding sensitivity at every panel node.
2. **Fix coordinate-magnitude scaling and coarse-phase floors** ([qti_integrate.c], [qti_surface.c], [qti_cells.c]) to use actual 3D point magnitude `|x|` (not `|d->f.o|` alone) and avoid suppressing coarse-phase splitting before quartering.
3. **Eliminate signed 32-bit `int` overflow** in cell capacity calculations ([qti_cells.c]).
4. **Tighten declaration binding & compatibility** ([qti_domain.c], [qti_toy.c]) to bind function pointers and `integrands.ctx`, verify `(P, Q)` in `qti_toy_problem`, verify base-state equality in `qti_toy_perturbation`, and hash fields rather than struct padding.
5. **Handle `TOYLC_CP_BELOW_FLOOR` and `1e-30` CP floor** consistently in [qti_toy.c] and [toylc_cps.c], scale tripwires with `|x|`, and reject non-finite options.

### RISKS

#### Findings, Ranked by Severity

1. **[HIGH] `qti_response` omits position-rounding and surface-sensitivity terms from `swept_error` and `change_error`, returning `QTI_OK` when true error exceeds the estimate by `>100x`** — [qti_response.c], [L300-L308], [L367], [L381-L390], [L445-L457], [L507], [L781-L784]
   - **Cause:** Three compounding omissions:
     1. Line 782 sets `w->rounding = kappa * sw.abs[k] + ss.e[E_NOISE][k]`, omitting `+ 2.0 * DBL_EPSILON * sw.floor[k]` even though `qti_cells_run` ([qti_cells.c]) stops splitting strip cells at `20 * DBL_EPSILON * (abs + floor)`.
     2. Both `strip_cell` (line 367) and `seg_eval` (`E_MOVE`, line 454) evaluate *only* unperturbed `f` at `x +- step m`, ignoring `df` and `(f + df)` across the strip, and missing the true held-curve defect variation `[(f+df)(y)(J(x)/J_W(y)) - (f+df)(x)] dA delta_x` caused by omitting `V(x_held) . m` in `exact_shift` (line 144).
     3. `saddle_rounding` (lines 201–223, 300–308) adds position-rounding amplification `(|J_W(y) - J(x)| held + (|eta| |dJ/dm| + |dJ(y)|) delta) / |J_W(y)|` *only* to `saddle_shift_error`, never to `eta` along the curve (`E_NOISE` measures only `O(eps)` solver residual on the already-rounded discrete equation).
   - **Concrete failing inputs:**
     - *Toy (`qti_options_default`):* Near-bifurcation Gaussians `expo = 0.502`, `d = 1.0` on tilted axis `e = (1,2,2)/3` translated by `T = (3000, -1500, 900)` bohr, `w_re = {1.0, 1.0}`, `hf_eps = {5e-4, 0.0}`. Coordinate rounding `delta ~ 1.5e-12` bohr is amplified `~50–100x` by `1/|J_W(y)|`, shifting `swept` and `change` by `~5e-11` while `change_error.total ~ 1e-13 <= limit`, returning `QTI_OK` with `error / estimate > 100`.
     - *Zero/tiny unperturbed `f` on curve:* `sheared` (`a = 0.6, k = 3.0, b = 0.1, mu = 0.7, da = 0.05`) at `origin = (10000, 0, 0)` with `values = zero_values` (`f = 0`) and `dvalues = sheared_values`: `swept_error.surface == 0` and `sw.floor == 0`, returning `QTI_OK` with `swept` error `>100x` `swept_error.total`. Likewise at `T = 0` in `qti_toy` (`TOYLC_SLATER`, `zeta = 3.0`, `P = (0,0,-1.5), Q = (0,0,1.5)`, `c = HUGE_VAL`, `w_re = {1.0, 1e-3}`, `hf_eps = {0.0, 1e3}`, `o.curve_tol = 1e-5, o.curve_degree = 8`), `f(x_0) ~ 1e-7 * (f+df)(x_0)`, so `swept_error.surface` underestimates `swept` error by `>10^4x`.

2. **[HIGH] Position-rounding floor uses `|d->f.o|` instead of point coordinates `|x|` (zero when `symmetry.origin` is near `(0,0,0)`) and suppresses coarse-phase splitting of narrow features when `|d->f.o|` is large** — [qti_integrate.c], [L295], [qti_surface.c], [L324], [L374], [qti_cells.c], [qti_response.c], [L579], [L642], [L709]
   - **Cause:** `volume_floor` skips entirely when `origin = hypot(d->f.o) == 0.0`, ignoring `|u|` and `s`; `qti_trace_surface` subtracts `u_saddle` in `size = fmax(1.0, hypot(q.p[0] - d->u_saddle, q.p[1]))` and uses `growth * size` (not `span`) at line 374. Conversely, `qti_cells_run` applies `20 * DBL_EPSILON * (abs + floor)` (and `0.25 * response_target_abs`) during the *coarse* phase (`fine == 0`) while `e->rounding` charges only `2 * DBL_EPSILON * floor`, stopping refinement before narrow peaks are found.
   - **Concrete failing inputs:**
     - *Axial shift with `symmetry.origin = {0,0,0}`:* `gatea-gauss-offset` at `P = (1000, 2000, 2000) - e`, `Q = (1000, 2000, 2000) + e` (`e = (1,2,2)/3`) with `symmetry.origin = {0,0,0}`, `symmetry.axis = {1,2,2}` (`u_saddle = 3000`, `origin = 0`): `floor == 0` and `span == 1`, reproducing the 189k-cell blowup, `e->rounding` 4x underestimate, and FMA vs non-FMA panel divergence (at `u_saddle ~ 100`) / `QTI_ESURFACE` failure (at `u_saddle = 3000`).
     - *Narrow feature at large `origin` (or `response_target_abs`):* `sheared` translated to `symmetry.origin = {0, 0, 5e7}` with narrow Gaussian `sharp = 15000`, weight `100` (integral `3.0e-4`) centred between GK nodes at `z = 5e7 - 1.22`, `o.target = 1e-5`: `ea + eb` and `eh` stay below `20 * eps * floor ~ 1.1e-6`, returning `QTI_OK` with `e->total ~ 1.3e-6` (`>200x` below true error `3.0e-4`). Same mechanism makes `change_bound` (`1e-6`) underestimate true `|change|` (`1e-4`) by `100x` when `response_target_abs[0] = 1e-6` stops coarse splitting on a narrow `df`.

3. **[HIGH] Signed 32-bit `int` overflow in `qti_cells_run` causes immediate heap buffer overflow** — [qti_cells.c] (also [L28], [L249])
   - **Cause:** `int cap = 4 * (r->max_cells > l->n ? r->max_cells : l->n);` overflows signed 32-bit `int` when `r->max_cells >= 536870912`.
   - **Concrete failing input:** `qti_integrate` on `gatea-gauss` with `o.max_cells = 1073741825` (`(1 << 30) + 1`): validation (`o.max_cells < 1`) passes, `4 * r->max_cells` wraps to `cap = 4`, `malloc(16)` succeeds, and `for (int i = 0; i < n_todo; ++i) todo[i] = i;` writes ~30 `int`s past `todo`.

4. **[MEDIUM] Declaration binding neither binds callbacks/`integrands.ctx` nor checks `(P, Q)` or base-state compatibility in `qti_toy`; `qti_toy_fingerprint` hashes 80 padding bytes** — [qti_domain.c], [L515], [qti_integrate.c], [qti_response.c], [qti_toy.c], [L268-L281], [L309-L316]
   - **Cause:**
     1. `qti_declaration_bound` checks only `s->subject == ctx`, ignoring `flow`/`values` function pointers (as seen in [test_qti.c], which attaches un-forged `pb0.symmetry` onto `hidden_flow`) and ignoring `pb.integrands.ctx`.
     2. `qti_toy_problem` never checks that `(P, Q)` matches `sym->origin` and `sym->axis` (and divides by `0` if `P == Q`).
     3. `qti_toy_perturbation` never verifies that `perturbed->state` without its `pert` primitives equals the domain's base `toylc_state`.
     4. `qti_toy_fingerprint` hashes all `89952` bytes of `toylc_state`, including 80 struct-padding bytes inside `src[8]`, `srcd[8]`, and `drive[4]` ([toylc.h], [L144-L148]), which ISO C17 (6.2.6.1p6) leaves unspecified across struct assignments.
   - **Concrete failing inputs:**
     - *Mismatched base state:* Build `d` from `gatea-gauss-tilted` (`hf_eps = {0,0}`) and `t1` from `gatea-slater-curved` (same `P, Q`, valid `sym1`), then call `qti_toy_perturbation(&t1, "p", &dp)` and `qti_response(d, &dp, &o, &out)` -> returns `QTI_OK` mixing Slater `dJ0` with Gaussian `J0`.
     - *Swapped `(P, Q)`:* Grant `sym` for `(P, Q)`, call `qti_toy_problem(&t, &s, Q, P, &sym, &pb)` -> `qti_integrate` returns `QTI_OK` with negated atomic dipoles `M`.
     - *Unchecked `integrands.ctx`:* Set `pb.integrands.ctx = &t_other` (axial during `qti_domain_create`), mutate `s_other.prim[0].X[0] += 0.5`, then call `qti_integrate` -> returns `QTI_OK` on the non-axial integrand.

5. **[MEDIUM] `qti_toy_problem` silently strips `TOYLC_CP_BELOW_FLOOR` from toy commit `5004a72`, and `toylc_cps.c` can still list points with `J0 <= 1e-30`** — [qti_toy.c], [toylc_cps.c], [L288-L295]
   - **Cause:** `qti_toy.c:287` discards `TOYLC_CP_BELOW_FLOOR` and passes all listed CPs with `pb->index_sum = 1`, computing the full Euler sum that [toylc.h] states *"means nothing"* below `1e-10`. In `toylc_cps.c`, line 109 omits `!(pt.J0 > 1e-30)` after the final step `x += d`, and lines 288–295 list `c = HUGE_VAL` cusps with `J0 <= 1e-30` (without `TOYLC_CP_BELOW_FLOOR`), violating [toylc.h].
   - **Concrete failing inputs:**
     - *Unseeded tail CPs on an axial state:* `P = (0,0,-1), Q = (0,0,1)`, `c = TOYLC_C_LIGHT`, `w_re = {1,1}`, `n_rad = {2,2}`, `rad[n][0] = {TOYLC_GAUSS, 1.0, 1.0}`, `rad[n][1] = {TOYLC_GAUSS, 0.2, -1e-8}` (`qti_toy_declare_axial == 0`): `J0` has outer critical points/basins around `r ~ 4.8–5.1` bohr (`J0 ~ 1e-25–1e-21 < TOYLC_CP_FLOOR`, outside `toylc_find_cps`'s `[-2,2]^3` seeds), `choose_radius` sets `R ~ 5.5` bohr across them, and `qti_integrate` returns `QTI_OK`. On stretched `gatea-slater` at `P = (0,0,-12.5), Q = (0,0,12.5)`, the `(3,-1)` point is marked `TOYLC_CP_BELOW_FLOOR` (`toylc_poincare_hopf_above == 2`), yet `qti_toy_problem` strips the flag and reports `index_sum = 1`.
     - *Cusp `<= 1e-30`:* `TOYLC_SLATER`, `c = HUGE_VAL`, `zeta = 1.0`, `P = (0,0,-20), Q = (0,0,20)`, `w_re = {1.0, 1e-16}` lists the cusp at `Q` with `cp.J0 = 3.46e-33 <= 1e-30`.

6. **[MEDIUM] Symmetry tripwires lack coordinate-rounding scaling, falsely refusing valid axial molecules with `QTI_ESYMMETRY` far from `(0,0,0)`** — [qti_domain.c], [L82], [L197-L207], [L269], [qti_toy.c]
   - **Cause:** Near critical points (`|v| -> 0`), `tripwire` requires `|v_phi| <= 1e-11 * sqrt(jj)` (`|ep . dx| <= 1.7e-11` bohr) with no `|x| * DBL_EPSILON` allowance, compounded by `sym->origin[k] = 0.5 * (P[k] + Q[k])` rounding off the line `P Q`.
   - **Concrete failing input:** `gatea-gauss-offset` translated by `T = (50000, -25000, 15000)` bohr (5x past `test_qti.c`'s `10000`): `qti_domain_create` fails in `refine_on_axis` with false `QTI_ESYMMETRY`.

7. **[LOW] Surface/strip tail estimates use only the single last panel, and option checks accept `INFINITY` / `NaN`** — [qti_response.c], [L650], [L668-L670], [L744], [qti_domain.c], [qti_integrate.c]
   - **Cause:** `ss.last` and `sw_tail` integrate only `panel == d->n_panels - 1` (`<= curve_panel_max = 2` bohr), underestimating tails when decay length `> curve_panel_max`; `isfinite` is missing on `rounding_kappa`, `curve_tol`, `curve_panel_max`, `target*`, `quad_*`, `response_*`, and `tail_radius`.
   - **Concrete failing inputs:**
     - *Diffuse tail:* `TOYLC_SLATER`, `zeta = 0.02`, `P = (0,0,-25), Q = (0,0,25)`, `c = HUGE_VAL`, `w_re = {1.0, 0.8}`, `hf_eps = {0.01, 0.0}`, `o.tail_radius = 650.0` returns `QTI_OK` with `swept` tail error `>10x` `swept_error.total` (`2`-bohr panel vs `25`-bohr decay length).
     - *Non-finite option:* `zero_flow`/`zero_values` response with `o.rounding_kappa = INFINITY` produces `INFINITY * 0.0 = NaN` in `saddle_shift_error`, `fixed_error.rounding`, and `change_bound`.

#### What Was Not Checked
- **No build or execution:** Nothing was compiled or run (no unit tests, Gate A runs, sanitizer/Valgrind runs, FMA vs non-FMA binary comparisons, or multi-thread runtime checks).
- **Out-of-scope branches/files:** `src/` / `include/` on `dev-1.8.0-jets` (referenced only in [ANALYTIC_JETS.md] and [dev/jets/]), Lean certificates on `dev-1.8.0-lean`, and non-integrator `toylc` extensions (`toylc_nuclei.c`, `toylc_gsum.c`, `toylc_drive.c`) beyond verifying `qti_toy` rejects driven/non-axial states.
- **Compiler/platform portability:** MSVC, macOS, 32-bit targets (where `_Static_assert` in [qti_toy.c] is skipped), and numerical verification of GK(7,15) constants beyond reading them.

### MINIMAL IMPLEMENTATION (`CODE CHANGES`)
*(No files were modified; summary of required minimal changes for the maintainer:)*
- **[qti_response.c]:** Add `+ 2.0 * DBL_EPSILON * sw.floor[k]` to `w->rounding`; compute strip `floor` from `f + df` across the strip; replace `E_MOVE` with `(|(f+df)(y)| |J(x)/J_W(y)| + |(f+df)(x)|)` plus strip gradient; compute `saddle_rounding`-style position-rounding shift at every panel node and include it in `E_NOISE` / `E_NOISE1`; integrate tail of `swept`/`shift` over `[R, 1.25 R]` along the curve (or bound via `qti_shell`).
- **[qti_integrate.c] & [qti_surface.c] & [qti_cells.c]:** Replace `hypot(d->f.o)` with per-point 3D norm `hypot(x[0], hypot(x[1], x[2]))` (and `span` in `resolved_early`); apply `abs_target` and `floor` stopping only after the unconditional quartering (`fine == 1`), or charge the full `QTI_FLOOR * DBL_EPSILON * floor` to `e->rounding`; compute `cap` in `size_t` with an upper bound on `max_cells`.
- **[qti_domain.c] & [qti_toy.c] & [toylc_cps.c]:** Record expected `flow`/`values` and `integrands.ctx` in `qti_symmetry`; verify `(P, Q)` in `qti_toy_problem` and base-state match in `qti_toy_perturbation` (`qti_toy_perturbation(base, perturbed, ...)`), hash semantic fields instead of padding, set `sym->origin = P` (exact on line `P Q`), scale tripwire tolerances by `|x| * DBL_EPSILON * sqrt(jj)`, refuse or flag `TOYLC_CP_BELOW_FLOOR` in `qti_toy_problem`, check `pt.J0 > 1e-30` at `toylc_cps.c:109` and on `c = HUGE_VAL` cusps, and require `isfinite` on all scalar options.

### VALIDATION
*(Not executed in this review; checklist for the maintainer after applying fixes:)*
1. Add regression tests in `dev/integrator/test/test_qti.c` covering every concrete failing input in Findings 1–7 above (translated near-bifurcation response, zero-`f` translated strip, axial translation with `origin = {0,0,0}`, narrow feature at `origin = 5e7` and with `response_target_abs`, `max_cells = (1 << 30) + 1`, mismatched base/perturbed `qti_toy` states and swapped `(P, Q)`, axial contracted state with below-floor tail CPs, `T = 50000` tripwire, diffuse Slater `tail_radius`, and `INFINITY`/`NaN` options).
2. Build and run CTest under UBSan/ASan/MSan and compare `--work` logs between `-DQTI_FP_CONTRACT=off` and `-DQTI_FP_CONTRACT=fast -march=native` across 1 and 3 threads.

### OPEN QUESTIONS
- Should `qti_toy_problem` refuse states where `toylc_find_cps` marks any critical point `TOYLC_CP_BELOW_FLOOR` (including stretched bonds with `J0_saddle < 1e-10`), or filter tail points via `toylc_poincare_hopf_above` while recording the `1e-10` floor in `critical_set.provenance`?
