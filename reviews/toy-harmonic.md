# Independent Review: `toy-harmonic` ("Harmonic and double well")

- **Page:** `tools/research/web/toy-harmonic.html` (`slug: toy-harmonic`)
- **Computation & Scene:** `tools/research/toys_1d.py`, `build/papers/toys-2026-11-30/scene-harmonic.json`, `agreement-harmonic.json`
- **Reviewed `rfwb` Commit:** `698e6b2` (scene data `ec305e3`)
- **Verdict:** **passed**

## 1. Derivations & Numerical Checks

- Verified exact parabolic-cylinder levels against 120-node Chebyshev spectral elements, exact single-well polarizability $\alpha(\omega) = 1/(\omega_0^2 - \omega^2)$ with rigid Kohn translation $\rho_1 = -\rho_0'/(\omega_0^2 - \omega^2)$ (pure intra-basin polarization, zero inter-basin charge transfer), double-well charge-resonance pole at the tunnelling splitting $\Delta$, boundary identity $\rho''(0) = 4(V(0) - E_0)\rho(0)$, and `agreement-harmonic.json` (`pass: true`).

## 2. Findings & Remediation (`698e6b2`)

- Added verified citations (`Laidig & Bader, J. Chem. Phys. 93, 7213, 1990 [abstract]`, `Keith in Matta & Boyd 2007, ch. 3 [read]`, `Kohn, Phys. Rev. 123, 1242, 1961 [record]`) and relative link `../h2p-omega/`.
