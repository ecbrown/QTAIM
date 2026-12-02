# Independent Review: `h2p-r` ("H₂⁺ across R: Exponential-Type vs Gaussian Orbitals")

- **Page:** `tools/research/web/h2p-rscan.html` (`slug: h2p-r`)
- **Computation & Scene:** `tools/research/rscan_h2p.py`, `build/papers/rscan-h2p-sto-2026-11-30/scene-r.json`, `build/papers/rscan-h2p-2026-11-30/scene-r.json`
- **Reviewed `rfwb` Commit:** `698e6b2` (scene data `a00334d`)
- **Verdict:** **passed**

## 1. Derivations, Basis Comparison, & Numbers Checked

- Verified exact one-electron variational solutions across internuclear distance $R \in [1.0, 12.0]\text{ bohr}$ in both optimized Slater Exponential-Type Orbitals (`-2` Kato nuclear cusp at each proton) and `aug-cc-pV5Z` Gaussian orbitals (cuspless inward `(3,-3)` attractor offset and Gaussian far-tail behaviour), with and without weak axial electric fields.
- Verified bond-critical-point Laplacian sign crossing $\nabla^2\rho_b = 4(V_b - E)\rho_b = 0$ at $R^* \approx 5.8429\text{ bohr}$, atomic population/dipole closures, and `agreement-r.json` (`pass: true`, `0.0` bohr difference in both bases).

## 2. Findings & Remediation (`698e6b2`)

- Converted upstairs `ℒ_chem^BO` eyebrow notation to downstairs `ℒ_BO` and clarified the page title/card so it serves explicitly as the Exponential-Type vs Gaussian basis comparison across $R$ alongside the 123-point ETO IQA benchmark (`h2p-bo`).
