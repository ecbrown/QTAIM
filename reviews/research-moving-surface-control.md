# Independent Review: `research-moving-surface-control` ("Moving zero-flux surface Reynolds continuity and subsystem-steered laser optimal control")

- **Page:** `site/articles/research-moving-surface-control.html` (`slug: research-moving-surface-control`, section: `research`)
- **Independent Reviewer:** `b7b2004c-3d8d-4fb9-bb48-9a33337ab7c3` (`Research Papers Independent Reviewer`)
- **Verdict:** **passed** (all reviewer findings remediated and verified)

## 1. Derivations, Benchmarks, & Remediations Verified
1. **Moving-surface Reynolds continuity & CF4 propagation:** Verified $dN_A/dt = -\oint_{\partial\Omega_A(t)}(\mathbf{j} - \rho\mathbf{u}_S)\cdot\mathbf{n}_A\,dS + R_{\mathrm{cont},A}^{\mathrm{basis}}(t)$ (`6.79 × 10⁻¹¹ a.u.` closure, `2.56 × 10⁻¹⁶` sum cancellation), `CF4` Commutator-Free Magnus propagator (`driven_h2p.py`), `0.4134 e` moving-wall omission vs `0.3465 e` frozen-midplane tunnelling error at $R = 2.00\text{ bohr}$, and logarithmic-radius Radau tracing.
2. **Atomic transition-dipole sign & Pontryagin optimal control:** Remediated sign to $\mu_{gu}(R) = -R\,q^{\mathrm{tr}}(R) + 2\mu_L^{\mathrm{tr}}(R)$ (matching `h2p_localize_data.json` at $R = 2.00\text{ bohr}$: $-0.840102 + (-0.209841) = -1.049943\text{ a.u.}$) with lowercase $z_A$, named projected Pontryagin gradient ascent (`localize_h2p.py`), and verified all four $1\times$-fluence rows (`0.084`, `0.371 / 95%`, `0.272 / 95%`, `0.011 / 50%`).
3. **Citations & Markup:** Corrected Vismarra et al. (2024) to *Nat. Chem.* **16**, 2017 (2024) `[read]`, added Bader, Bayles & Heard (2000) `[abstract]` and Vargas-Rodríguez et al. (2026) `[abstract]`, fixed `.tablewrap` CSS class, and verified strict `ElementTree` XML validity (`0` errors).
