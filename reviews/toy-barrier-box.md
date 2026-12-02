# Independent Review: `toy-barrier-box` ("The barrier box")

- **Page:** `tools/research/web/toy-barrier-box.html` (`slug: toy-barrier-box`)
- **Computation & Scene:** `tools/research/toys_1d.py`, `build/papers/toys-2026-11-30/scene-barrier-box.json`, `agreement-barrier-box.json`
- **Reviewed `rfwb` Commit:** `698e6b2` (scene data `ec305e3`)
- **Verdict:** **passed**

## 1. Derivations & Numerical Checks

- Verified exact piecewise matching & Airy eigenstates plus 70-node Chebyshev spectral-element linear response ($E_0$ agreement to $< 10^{-12}$, $dN_L/dF$, $dx_b/dF$, and $\alpha$ against Richardson finite fields to $10^{-10}$, pointwise $\rho'' = 4(V - E)\rho$ at every critical point), degenerate subsystem birth at $V_0^* = E_0$, and fold catastrophe annihilation at $F^*$, plus `agreement-barrier-box.json` (`pass: true`).

## 2. Findings & Remediation (`698e6b2`)

- Standardized `[read]` citation tag on Bader (1990, §3.2.3 & §4.3.1) and verified neutral question/edit substitutions in `site.json`.
