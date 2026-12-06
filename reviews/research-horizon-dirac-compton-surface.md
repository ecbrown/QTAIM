# Independent Review Record: `research-horizon-dirac-compton-surface`

- **Slug:** `research-horizon-dirac-compton-surface`
- **Source:** `site/articles/research-horizon-dirac-compton-surface.html`
- **Reviewer:** Independent read-only subagent `f2578b93-c74f-41e4-b6d2-9d7199852fe7` (`Triple-Stack and Jensen GTO Reviewer`)
- **Final Verdict:** `PASS` (two-pass audit; all Pass-1 findings remediated and verified in Pass 2)

## Scope Verified
1. **Physics, `{dyadic, G}` Algebra, & Numerical Ground-Truth (`HD+`, `4c` Dirac, Compton POVM, Melnikov):**
   - Verified unclamped non-Born-Oppenheimer $\mathrm{HD}^+$ ($m_p = 1836.1527$, $m_d = 3670.4830$, $|c_u| = 6.887\times 10^{-5}$ at $R = 2.00\;\mathrm{bohr}$, $N_e(\Omega_{\mathrm{D}}) = 0.500058$, $N_e(\Omega_{\mathrm{H}}) = 0.499942$, $\sigma_{\mathrm{D}} = 0.07050\;\mathrm{bohr}$, $\sigma_{\mathrm{H}} = 0.14092\;\mathrm{bohr}$, $\rho_{\mathrm{ch}}$ nodal shells at $z = \pm 0.5455\;\mathrm{bohr}$) and multicomponent kinetic Hermiticity selecting $\Gamma_{\mathrm{chem}} = \rho_e + \sum_a (m_e/M_a)\rho_a > 0$.
   - Verified 4c Dirac MTH osmotic positivity $\Gamma_e = |\psi_L|^2 + |\psi_S|^2 \equiv 1.000000 > 0$ across $Z = 1 \to 92 \to 137$ and across exact ($\beta = 90^\circ$, $\bar{\psi}\psi = 0$) and supercritical ($\beta = 102.68^\circ$, $|\psi_S|/|\psi_L| = 1.25$, $\bar{\psi}\psi = -0.219512 < 0$) Klein horizons, plus quadratic $\mathcal{O}(\lambda_C^2)$ Furry Compton POVM collar scaling on $\mathrm{HeH}^+$ ($+5.720\times 10^{-7} \to +1.465\times 10^{-7} \to +3.686\times 10^{-8}\;\mathrm{a.u.}$, ratios $3.90 \to 3.98$).
   - Verified analytical Melnikov wall-displacement laws $u_n^{(1_\xi)}$: axial electric polarizability $\partial u_n / \partial\mathcal{E}_z = +3.66025\;\mathrm{bohr/a.u.}$ on $\mathrm{H}_2^+$ vs exact first-order surface locking $u_n^{(1_{\mathbf{B}})} \equiv 0$ and $u_n^{(1_{\boldsymbol{\omega}})} \equiv 0$ under static magnetic fields and Coriolis rotations.
2. **Pass-1 Remediations Applied & Confirmed in Pass 2:**
   - Replaced raw `<= 0` with `≤ 0` in `<meta>` on line 2 so the full HTML fragment parses as strict XML.
   - Aligned Compton 1D collar roundings on lines 74 and 80 (`+5.720×10⁻⁷`, `+1.465×10⁻⁷ → +3.686×10⁻⁸`) to `lchem_horizon_interrogation_results.json`.
   - Added explicit in-text `Bader 1990` callout on line 89 and updated provenance tags (`Hestenes` and `Bär and Strohmaier, arXiv:math-ph/0004002` set to `[record]`).
3. **MathML Core, SVG, & Site Guardrails:**
   - `106/106` `<math>` blocks, `1/1` `<svg>` diagram, and the full HTML fragment parse cleanly under `xml.etree.ElementTree`; `0` `mathvariant="bold"`, `0` `var(--` inside `<svg>`, `0` upstairs `BO`, `0` `!`, `0` raw backticks, `0` broken links, and `0` forbidden terms.

2026-12-04, typographic change only: the geometric algebra is now written 𝒢 (U+1D4A2) to distinguish it from the kinetic energy G; no mathematics, numbers, citations or verdicts changed.

2026-12-05, text corrected after this verdict (reviewed the same day, below): densities as non-negative, the multicomponent kinetic identity (derived species by species, with the common point and frame chosen), and the atom as a choice with survival under the listed extensions not computed. `review.status` was not changed.

2026-12-05, independent review (reviews/site-suite-2026-12-05.md) of the corrections of 5 December, with that review's banner item on the field response in the surface figure: densities non-negative; the multicomponent kinetic identity; the atom as a choice (title, description, lede, section 2 and the closing section). Passed. Not covered: numbers against data (the 3.6619 of the new banner item is the audit's value, not recomputed) and citations. The verdict above reviewed the page at 3c50e53; e42b91d changed it afterwards without a record. `review.status` was not changed and does not record a completed review of the current numbers and citations.

5 December 2026, at the maintainer's request: `review.status` stays `passed`. This page was changed after its last review
without a record (e42b91d); the numbers and citations of the current text have not been re-reviewed, and a re-check is queued.
