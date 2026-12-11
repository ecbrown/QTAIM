# H2+ two-centre Dirac solver, steps 1-3 (rfwb-h2p-dirac 94400bb): review by Gemini (agy, gemini-4-carbon-high), 2026-12-05

Verdict: FAIL on two defects; the mathematics, the c = infinity fix and the earlier review's seven findings are reported
sound. Main read the first defect in the code: precond_free frees P->K and P->d without clearing them, precond_init calls
it on failure, and h2pd_solve_general calls it again at the end (src/h2pd_general.c lines 380, 486, 1130): a double free.
Gemini fixes: 1 (double free), 2 (author and equation number of arXiv:1602.00613: Szmytkowski and Lukasik, Eq. (3.42);
the -28/27 is the relative coefficient), 3 (bound two_jz, null check of v in h2pd_flow, zero *out on invalid input),
4 (the six documentation mismatches), 5 only where a test is wrongly worded ("from above"). Main builds and runs the
tests; then a short re-review.

## Gemini's report, as received
## Verdict: **FAIL**

I cannot run builds, sanitizers, CMake/CTest, or Python reference scripts in this review (`read_file` only; no shell commands run and nothing modified), so **I do not claim that any build or test passes**.

The step-1/2 follow-ups answering [earlier-review.md] (including the `c = infinity` `M2`-alone out-of-bounds fix in `gapply`), the step-3 coupled-sector Dirac/Pauli operator algebra, Fourier weight series, Kramers/time-reversal projection, jet density/current formulas, [nr_field.py] matrix elements, and all numerical digits taken from the six texts in `papers/` are mathematically sound. However, the review **FAILs** on two defects that must be fixed before sign-off:
1. **High (Memory safety / C17 UB):** Double `free` of preconditioner buffers `P.K` and `P.d` in `h2pd_solve_general` whenever `precond_init` fails (including the documented `H2PD_EGAP` gap-violation return).
2. **Medium (Literature attribution & citation):** `arXiv:1602.00613` is cited with the wrong co-author (`P. Stefanska` instead of `G. Lukasik`) and wrong equation number (`Eq. (3.2)` instead of `Eq. (3.42)`) across `test_refs.h`, `METHODS.md`, and `ref/dirac_alpha.py`.

---

- **GOAL:**
  - Independently audit post-`earlier-review.md` fixes and step 3 (general static $\mathbf{E}$ and $\mathbf{B}$ fields) of `tools/research/h2pd` (C17): mathematics in [METHODS.md] vs code, memory safety in general/coupled solvers, run-derived test tolerances, and all literature values/offsets against `papers/`.

- **ASSUMPTIONS:**
  - Hartree atomic units ($\hbar = m_e = |e| = 4\pi\varepsilon_0 = 1$, electron charge $-1$), $\boldsymbol{\pi} = -i\nabla + \mathbf{A}$ with $\mathbf{A} = \frac{1}{2}\mathbf{B}\times(\mathbf{x}-\mathbf{x}_G)$, electronic energy $E$ measured from $+c^2$, nuclei at $(0,0,\mp R/2)$.
  - Time reversal on two-spinors uses $T\phi = -i\sigma_y\phi^*$ (`T^2 = -I`), mapping sector $+j$ (`m_u = j-1/2, m_d = j+1/2`) without Condon–Shortley sign to sector $-j$ as `(u', d') = (-d^*, u^*)`.
  - Tool constraint note: `read_file` in this harness rejects non-absolute paths at the schema layer (`path is not absolute`), so every read was restricted strictly to files inside the working directory `/home/ecbrown/.cache/qtaim-180/agy-research/solver/in/`; no external files or shell commands were used.

- **PLAN:**
  1. Verify all follow-up changes against findings 1–7 and the `c = infinity` follow-up in [earlier-review.md].
  2. Re-derive step-3 coupled-sector equations, Fourier weights, preconditioner, LOBPCG Ritz directions, Kramers projection, property evaluators, and `ref/nr_field.py` against C/Python sources.
  3. Audit all allocations, index bounds, `rfwb_blas_int` casts, OpenMP regions, and error-cleanup paths for memory safety and C17 UB.
  4. Audit test tolerances in `test/test_*.c` against run provenance in `METHODS.md` §7, and verify every literature value/offset against the texts in `papers/`.

- **RISKS:** *(Ranked Findings, Literature & Offset Audit, and What Was Not Checked)*

  ### Ranked Findings

  1. **[HIGH — Memory Safety / Double Free] `h2pd_solve_general` double-frees `P.K` and `P.d` when `precond_init` fails**
     - **Where:** `tools/research/h2pd/src/h2pd_general.c:380-384`, `458`, `487`, `972-973`, `1130` ([h2pd_general.c], [h2pd_general.c], [h2pd_general.c], [h2pd_general.c]).
     - **Defect:** `precond_free(precond *P)` frees `P->K` and `P->d` without setting them to `NULL`. When `precond_init(&P, &g, E)` fails—which happens not only on partial `H2PD_ENOMEM` (`line 458`) or `H2PD_ELAPACK` (`line 478`), but on a normal **`H2PD_EGAP`** return (`lines 465-466`) whenever an axial field $F_z$ makes $E_{\text{ref}} + 2c^2 - V_{\text{axial}} \le 0$ on the box—`precond_init` calls `precond_free(P)` (`line 487`) and returns `st`. `h2pd_solve_general` (`line 973`) jumps via `goto done;` to `line 1130`, calling `precond_free(&P)` a **second time** on the non-NULL dangling pointers. (`test_fields.c:box_states_below` missed this only because it set transverse `F = (0.1, 0, 0)` with $F_z = 0$ at $c = 137$.)

  2. **[MEDIUM — Literature Citation Errors] Wrong co-author and wrong equation number for `arXiv:1602.00613`**
     - **Where:** `tools/research/h2pd/test/test_refs.h:168`, `tools/research/h2pd/ref/dirac_alpha.py:3`, `tools/research/h2pd/METHODS.md:462` ([test_refs.h], [dirac_alpha.py], [METHODS.md]) vs `papers/arxiv-1602.00613.txt:10, 359, 783-789, 3592, 3638` ([arxiv-1602.00613.txt], [arxiv-1602.00613.txt], [arxiv-1602.00613.txt]).
     - **Defect:**
       1. `test_refs.h:168` and `dirac_alpha.py:3` attribute `arXiv:1602.00613` to *"R. Szmytkowski and P. Stefanska"*. The authors are **Radosław Szmytkowski and Grzegorz Łukasik**.
       2. `test_refs.h:168`, `dirac_alpha.py:3`, and `METHODS.md:462` cite **`Eq. (3.2)`**. In `1602.00613`, `Eq. (3.2)` is the electronic charge density $\rho(\mathbf{r})$; the ground-state static dipole polarizability $\alpha_1$ is **`Eq. (3.42)`** (and the formula implemented in `dirac_alpha.py:25-29` matches `Eq. (3.42)` exactly).
       3. Minor: `ALPHA_H_Z1` in `test_refs.h:170` (`4.499751495177876`, float64 rounding in `dirac_alpha.py`) is 1 ulp above Table I (`4.499 751 495 177 875 011...`, `line 3592`, harmless at `1e-6` tolerance); and `METHODS.md:462` calls `-28/27` *"the $(\alpha Z)^2$ term"*, whereas Table III (`line 3638`) has $\alpha_1 \simeq Z^{-4}\frac{9}{2}[1 - \frac{28}{27}(\alpha Z)^2]$ (so $-28/27$ is the relative coefficient; the $(\alpha Z)^2$ term is $-14/3$).

  3. **[LOW-MEDIUM — Input Validation / Signed Overflow UB] Unbounded `two_jz` in axial entry points and missing `v != NULL` check in `h2pd_flow`**
     - **Where:** `tools/research/h2pd/src/h2pd_model.c:44`, `tools/research/h2pd/src/h2pd_axial.c:370, 427`, `tools/research/h2pd/src/h2pd_state.c:562-569`, `tools/research/h2pd/src/h2pd_general.c:923-926` ([h2pd_model.c], [h2pd_axial.c], [h2pd_state.c]).
     - **Defect:** `h2pd_solve_axial` and `h2pd_count_below` check `two_jz % 2 == 0` but impose no magnitude limit (unlike `gsys_init:58`). Passing `two_jz = INT32_MAX` or `-INT32_MAX` evaluates `abs(two_jz) + 1` in 32-bit `int` at `h2pd_model.c:44` (**C17 signed integer overflow UB**); moderate odd values (e.g. `2001`) underflow `B_ii` to `0` and fail with `H2PD_ELAPACK` instead of `H2PD_EINVAL`. Also, `h2pd_flow` checks `!J` when `order == 1` (`line 571`) but omits `if (!v) return H2PD_EINVAL;` before `v[0] = d[1]`; and `h2pd_solve_general` / `h2pd_solve_axial` return `H2PD_EINVAL` on invalid parameters before zeroing `*out`.

  4. **[LOW — Documentation vs Code Mismatches] Six minor discrepancies between `METHODS.md` / `h2pd.h` and the C code**
     - **Preconditioner (`METHODS.md:203-205` vs `src/h2pd_general.c:410, 461-485, 972`):** [METHODS.md] writes $S_{jj}(E) - \sigma B_{jj}$ as if updated with $E$ and a single shift $\sigma$. In code, `precond_init` runs **once** at $E = E_{\text{ref}}$ before the Newton loop (using $V_{\text{axial}}$ only), and each sector independently shifts $s = -0.5, -1.5, -3.5, \dots$ until `dpotrf` succeeds (`P->sigma` at `line 485` is dead). Note that if a sector requires large $|s|$, $\sqrt{\langle r, K^{-1}r\rangle}$ shrinks as $|s|^{-1/2}$, loosening the stopping test at `line 837`.
     - **General Newton stopping tolerance (`METHODS.md:155, 205` vs `src/h2pd_general.c:1010, 1092`):** `METHODS.md:205` refers to *"the Newton iteration of section 2.5"* (`1e-12 (1 + |E|)`, 60 steps), whereas `h2pd_solve_general` stops at `1e-10 * (1.0 + fabs(E))` (40 steps).
     - **Small-splitting refusal (`METHODS.md:219`, `include/h2pd.h:176` vs `src/h2pd_general.c:1085`):** Docs state energy splitting `< 1e-8 (1 + |E|)` hartree is refused; `line 1085` tests $|\theta_{\text{partner}} - \theta_{\text{target}}| \le 10^{-8}(1 + |E|)$, which equals $(1 + \|\chi^*\|^2/\|\phi\|^2)|\Delta E|$ ($\approx 1.15|\Delta E|$ at $Z=90$).
     - **Fourier series cutoff (`METHODS.md:36-37, 199-200` vs `src/h2pd_general.c:103, 1011`):** `fourier_order` is recomputed at every Newton step (`line 1011`) and returns `H2PD_EGAP` when `nF > GMAXF` (`24`, i.e. $\rho|\mathbf{F}_\perp| \ge 0.365(E + 2c^2 - V_{\text{axial}})$), even while the gap $D = a - b > 0$ remains positive.
     - **Polar-patch continuity of $J_0$ (`include/h2pd.h:214-215` vs `METHODS.md:309`, `src/h2pd_state.c:482-492`):** [h2pd.h] states *"across polar-patch boundaries only `J0` itself is continuous"*. Because $\phi_h$ is only $C^0$ across $t = h$ and $\chi^* \propto \boldsymbol{\sigma}\cdot\boldsymbol{\pi}\phi_h$ contains $\nabla\phi_h$, $|\chi^*|^2$—and hence $J_0$ for $c < \infty$—has a discretization-level jump (`5e-12` for $\text{H}_2^+$ in `METHODS.md:309`, larger at high $Z$).
     - **$\text{Th}_2^{179+}$ Fermi wording (`METHODS.md:248-250`):** `7.8e-7` hartree is called *"The converged value"* difference, but `7.8e-7` is the order-12 difference (`line 386`); the order-16 value on `line 250` differs by `7.4e-7`. (Also in `lobpcg` `src/h2pd_general.c:802, 1104`, entry `zheev_small` and final scaling `1/sqrt(1 + small)` assume `y^H B y == 1` across Newton steps without dividing by `y^H B y` when `lobpcg` converges at `it == 0`; actual Ritz-space drift is $\sim 10^{-14}$.)

  5. **[LOW — Test Coverage & Run-Derived Tolerances] High-$Z$ transverse $\mathbf{F}$ skipped; several bounds sit at 52%–70% of unconverged run values**
     - **Skipped high-$Z$ transverse electric field (`test/test_fields.c:564`):** In [test_fields.c], `if (cs[i].Z == 1.0)` skips the coupled transverse-$F_x$ polarizability check for $Z = 90$ on polar patches (unlike `magnetizability:518-529` which tests both $Z = 1$ and $Z = 90$ across the axis). Thus the Fourier weight series `nF > 0` (`W_n, W2_n`) is never checked against an external/closed-form reference at strong relativity or on polar patches.
     - **Run-set tolerances (`test/test_fields.c:313, 412, 442, 455, 457, 658`):** Bounds are set tightly around sector-truncated or field-perturbed run outputs: `hydrogen_b1` $2J\le 17$ (`2.6e-8` vs `5e-8`, 52%), `h2p_inclined` $90^\circ$ $2J\le 15$ (`2.7e-8` vs `5e-8`, 54%), `kramers_member` $B=5\times 10^{-8}$ vs $5\times 10^{-6}$ (`2.1e-6` vs `3e-6`, 70%). At `line 455`, `e15 > ref - 1e-10` allows `e15` below `ref` (`NRF` is converged to `7e-11` at $90^\circ$) despite the check text *"from above"*. In `field_mesh_accuracy` (`line 658`, `METHODS.md:425-426`), raising order 10 $\to$ 12 on `mesh_h2p` (`first = 0.4, growth = 1.35`) degrades pointwise $J_0$ (`5.3e-7` $\to$ `4.2e-6`) and $\mathbf{j}$ (`2.5e-6` $\to$ `3.5e-6`), passing under `1e-5` (properly disclosed as a warning against over-interpreting `gauge`'s `1e-8`/`2e-7` differences).

  ---

  ### Verification of `earlier-review.md` Corrections & `c = infinity` OOB Fix
  - **Findings 1–7 of `earlier-review.md`:** All addressed (`METHODS.md:349-350, 457` and `test_refs.h:81-82` fix the `(1) = 10^1` notation and 9-digit accuracy statement of `[T]`; `test_density.c:336-362` adds `[T]` Table 2/3 wave-function checks; `METHODS.md:11, 251-261` and `test_finite.c:7-9` state the Fermi gap cause is not identified; `METHODS.md:110-131` separates the Galerkin/Courant–Fischer step from the eigenvalue identification and records the `arXiv:2206.06327` Theorem 4.3 remark; `test_density.c:435-436` tightens the Breit–Pauli $E_1$-from-$J_0$ bound from `1e-9` to `1e-11`).
  - **Author's `c = infinity` `M2`-alone OOB fix:** Verified in [h2pd_general.c] (`if (!Sx && !Bx && (!Mx || isinf(m->sys.c))) return H2PD_OK;` after zeroing `Mx`). Inside the cell loop (`line 195`), `!want_s && !want_m` is now reachable only when `Bx != NULL` (`want_b == 1`, `na == 1`), preventing the zero-size `A` out-of-bounds write. All other allocations in `gapply`, `borth`, `directions`, and `work_alloc` (`19 * blk`) stay in bounds.

  ---

  ### Literature & Claimed-Offsets Audit Against `papers/`

  | Reference in `METHODS.md` / `test_refs.h` | File in `papers/` | Audit result |
  |---|---|---|
  | `2610.03217`: $\text{H}_2^+$ $R=2$, $c=137.035999084$, agrees to $\ge 18$ digits (`METHODS.md:451`) | [arxiv-2610.03217.txt] | **Matches.** Table I ($n_b=400$): $E_{\text{rel}} = -1.102\,641\,581\,032\,577\,168\,053$ vs `NKK_E[3]` $-1.102\,641\,581\,032\,577\,164\,12$ (18 significant digits agree; $\Delta = 3.9\times 10^{-18}$). |
  | `[DTE]` `2012.00044v3` T.2: H atom, $\gamma=1$, $1s_0$ spinless $-0.6623377934663160712\text{ Ry}$ (`test_refs.h:151-156`) | [arxiv-2012.00044.txt] | **Matches** all 19 digits (`line 2222`), infinite-mass Hamiltonian (`line 146`), Ry/spin-down conversion `E/2 - 0.5`. (Minor note: Baye `...3159` and Stubbins `...3166` agree to 15 rounded significant digits rather than 16.) |
  | `[S16]` `1606.09489` T.1: Dirac $1s$ $\chi$ in $\alpha^2 a_0^3$ at $\alpha^{-1}=137.035999139$ (`test_refs.h:159-164`) | [arxiv-1606.09489.txt] | **Matches** all digits and sign convention ($E_{\text{avg}} = E_0 - \frac{1}{2}\chi B^2$): $Z=1$ `-4.999 644 993 669(-1)` (`line 232`), $Z=90$ `-2.859 984 379 546(-5)` (`line 275`). |
  | `1602.00613`: Dirac $1s$ static dipole $\alpha_1$ (`test_refs.h:167-171`, `dirac_alpha.py`, `METHODS.md:462`) | [arxiv-1602.00613.txt] | **Formula matches Eq. (3.42); citation fails** (Finding 2: co-author is G. Łukasik, not P. Stefańska; equation is `Eq. (3.42)`, not `Eq. (3.2)`; `ALPHA_H_Z1` is 1 ulp off Table I `line 3592`; $Z=90$ is not tabulated in Table II and comes from `dirac_alpha.py`). |
  | `[TLV]` `astro-ph/0310849` T.I: $\text{H}_2^+$, $B=1\text{ a.u.}$ axial (`test_refs.h:174-179`, `METHODS.md:427, 459`) | [arxiv-astro-ph-0310849.txt] | **Matches.** Table I (`line 248`): $E_T = -0.94992\text{ Ry}$ at $R_{\text{eq}} = 1.752 \pm 0.003$ (`0212463` T.I `line 1082` had $-0.94991\text{ Ry}$). Electronic spin-down $\frac{1}{2}E_T - 1/R - \frac{1}{2} = -1.54573626\,E_h$, which lies **$+2.82\times 10^{-5}\,E_h$** above `NRF_H2P_B1_AXIAL` ($-1.545764500355\,E_h$), matching `2.8e-5`. |
  | `[TLV03]` `astro-ph/0212463` T.II, T.III: $\text{H}_2^+$, $B=1\text{ a.u.}$ at $45^\circ, 90^\circ$ (`test_refs.h:191-198`, `METHODS.md:293-294, 427, 460`) | [arxiv-astro-ph-0212463.txt] | **Matches.** T.II ($45^\circ$, `line 1131`): $E_T = -0.918494\text{ Ry}$, $R_{\text{eq}}=1.667 \implies -1.55912702\,E_h$, **$+3.00\times 10^{-3}\,E_h$** above `NRF_H2P_B1_45` ($-1.562123909\,E_h$). T.III ($90^\circ$, `line 1178`): $E_T = -0.89911\text{ Ry}$, $R_{\text{eq}}=1.635 \implies -1.56117580\,E_h$, **$+1.13\times 10^{-3}\,E_h$** above `NRF_H2P_B1_90` ($-1.562306457\,E_h$). Both offsets match `3.0e-3` and `1.1e-3` (TLV's real trial function in a 1-parameter linear gauge omits complex paramagnetic circulation for $\theta \ne 0$). |
  | **Kappes et al.** offsets (quoted in `0310849` T.I & `0212463` T.I, T.III) | [arxiv-astro-ph-0310849.txt], [arxiv-astro-ph-0212463.txt] | **Not mentioned in `METHODS.md` or `test/`.** In the texts in `papers/`: at **$0^\circ$** (`0310849:250`, `0212463:1084`), Kappes et al. give $E_T = -0.94642\text{ Ry}$ at $R_{\text{eq}}=1.76$, which in total energy $\frac{1}{2}E_T$ is **$+1.75\times 10^{-3}\,E_h$** above TLV and **$+1.78\times 10^{-3}\,E_h$** above `NRF` (at $R=1.752$, near minimum). At **$45^\circ$**, no Kappes value exists (`0212463:799`). At **$90^\circ$** (`0212463:1180`), Kappes et al. give $E_T = -0.89774\text{ Ry}$ at $R_{\text{eq}}=1.65$, which in $\frac{1}{2}E_T$ is **$+6.85\times 10^{-4}\,E_h$** above TLV and **$+1.82\times 10^{-3}\,E_h$** above `NRF` ($E_T = -0.9013713\text{ Ry}$ at $R=1.635$; note electronic energies alone cannot be subtracted across $R=1.65$ vs $1.635$ without a $5.56\times 10^{-3}\,E_h$ $1/R$ shift). |

  ---

  ### What Was Not Checked
  - **No builds or executions:** Compiler warnings, CMake configure, unit/integration tests (`h2pd.*`), `tool/convergence.sh`, ASan/UBSan/TSan/Valgrind, OpenMP determinism at runtime, and numerical outputs of `ref/nr_field.py`, `ref/dirac_alpha.py`, `ref/nr_separated.py`, and `ref/radial_dirac.py` were **not run**.
  - **Files outside the working directory referenced by build/docs:** `${RFWB_ROOT}/c/src/rfwb_blas.h`, `${RFWB_ROOT}/c/src/rfwb_config.h.in`, `${RFWB_ROOT}/cmake/RfwbToolchain.cmake`, `RfwbDepsCache.cmake`, `RfwbDependencies.cmake`, `RfwbSubsetCheck.cmake`, `RfwbNoWritableGlobals.cmake`, `tools/research/dirac2c.py`, `dev/integrator/qti.h`, and `~/.cache/qtaim-180/review/item11/`.
  - **Papers not present in `papers/`:** Talman, *Phys. Rev. Lett.* **57**, 1091 (1986); primary Kappes & Schmelcher articles (*J. Chem. Phys.* **100**, 2878 (1994); *Phys. Rev. A* **51**, 4542 (1995); **53**, 3869 (1996); **54**, 1313 (1996)); Esteban–Lewin–Séré multi-centre/magnetic min-max references; and the eight step-1/2 PDFs previously audited in `earlier-review.md` (`0812.4595`, `1411.2519`, `2204.05702`, `2204.07087`, `2206.06327`, `2303.04521`, `2411.12427`, `2508.04242`).

- **MINIMAL IMPLEMENTATION (`CODE CHANGES`):**
  *(Proposed minimal fixes only; no files were modified.)*
  1. **Fix double-free in `src/h2pd_general.c:380-384`:**
     ```c
     static void precond_free(precond *P)
     {
         free(P->K);
         free(P->d);
         P->K = P->d = NULL;
     }
     ```
     *(Do the same pointer-nulling in `gsys_free` and `pencil_free` defensively.)*
  2. **Fix `arXiv:1602.00613` author and equation in `test/test_refs.h:168`, `ref/dirac_alpha.py:3`, and `METHODS.md:462`:**
     Replace `R. Szmytkowski and P. Stefanska` with `R. Szmytkowski and G. Lukasik`, replace `Eq. (3.2)` with `Eq. (3.42)`, and clarify `relative (alpha Z)^2 coefficient -28/27` in `METHODS.md:462`.
  3. **Bound `two_jz` and null-check `v`:**
     Reject `two_jz < -H2PD_MAX_SECTORS || two_jz > H2PD_MAX_SECTORS` in `h2pd_solve_axial` (`src/h2pd_axial.c:370`) and `h2pd_count_below` (`line 427`); add `if (!v) return H2PD_EINVAL;` in `h2pd_flow` (`src/h2pd_state.c:563`); remove `if (cs[i].Z == 1.0)` in `test/test_fields.c:564` so $Z = 90$ transverse $F_x$ is also tested.

- **VALIDATION:**
  - Build with `-fsanitize=address,undefined` and add a negative test calling `h2pd_solve_general` with an axial electric field violating $E_{\text{ref}} + 2c^2 - V_{\text{axial}} > 0$ (e.g. $c = 5$, $\text{box} = 30$, $F_z = 2.0$) to verify clean `H2PD_EGAP` return with zero ASan/Valgrind errors.
  - Run `ctest --test-dir build/h2pd -L h2pd --output-on-failure` including $Z = 90$ coupled `F_x` in `test_fields.c:polarizability`.

- **OPEN QUESTIONS:**
  - None.
