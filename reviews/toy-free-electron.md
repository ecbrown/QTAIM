# Independent Review: `toy-free-electron` ("The free electron")

- **Page:** `tools/research/web/toy-free-electron.html` (`slug: toy-free-electron`)
- **Computation & Scene:** `tools/research/toys_1d.py`, `build/papers/toys-2026-11-30/scene-free-electron.json`, `agreement-free-electron.json`
- **Reviewed `rfwb` Commit:** `698e6b2` (scene data `ec305e3`)
- **Verdict:** **passed**

## 1. Derivations & Numerical Checks

- Verified uniform plane-wave density ($G - K = 0$ pointwise, zero flux everywhere, no subsystem boundaries) and uniform-field Airy eigenstate $\mathrm{Ai}((2F)^{1/3}(x - E/F))$ whose critical points all lie in the classically allowed region $V - E < 0$ with $\rho'' = 4(V - E)\rho$ verified at all six maxima, plus `agreement-free-electron.json` (`pass: true`).

## 2. Findings & Remediation (`698e6b2`)

- Replaced unverified note with verified citation (`Becke & Edgecombe, J. Chem. Phys. 92, 5397, 1990 [record]`) and neutral opening substitution in `site.json`.
