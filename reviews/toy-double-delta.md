# Independent Review: `toy-double-delta` ("The double delta")

- **Page:** `tools/research/web/toy-double-delta.html` (`slug: toy-double-delta`)
- **Computation & Scene:** `tools/research/toys_1d.py`, `build/papers/toys-2026-11-30/scene-double-delta.json`, `agreement-double-delta.json`
- **Reviewed `rfwb` Commit:** `698e6b2` (scene data `ec305e3`)
- **Verdict:** **passed**

## 1. Derivations & Numerical Checks

- Verified closed-form Lambert-$W$ / transcendental $\sigma_g$ and $\sigma_u$ eigenstates of the 1D two-centre Dirac-delta model, exact Kato cusp $(\rho' / \rho)_{\pm} = \mp 2Z$, orthogonality $\int\psi_g\psi_u\,dx = 0$, transition-moment partition $\mu_{gu} = R\,q^{\mathrm{tr}} + 2\mu_{\mathrm{intra}}^{\mathrm{tr}}$ across $R$ up to the continuum threshold $R = 1/Z$, and `agreement-double-delta.json` (`pass: true`).

## 2. Findings & Remediation (`698e6b2`)

- Added verified citations (`Frost, J. Chem. Phys. 25, 1150, 1956 [record]`, `Mulliken, J. Chem. Phys. 7, 20, 1939 [record]`, `Bader, Bayles & Heard, J. Chem. Phys. 112, 10095, 2000 [abstract]`) and relative link `../h2p-transition/`.
