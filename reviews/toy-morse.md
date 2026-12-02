# Independent Review: `toy-morse` ("The Morse oscillator")

- **Page:** `tools/research/web/toy-morse.html` (`slug: toy-morse`)
- **Computation & Scene:** `tools/research/toys_1d.py`, `build/papers/toys-2026-11-30/scene-morse.json`, `agreement-morse.json`
- **Reviewed `rfwb` Commit:** `698e6b2` (scene data `ec305e3`)
- **Verdict:** **passed**

## 1. Derivations & Numerical Checks

- Verified closed-form associated-Laguerre Morse eigenvalues $E_v = -D_e + \omega_e(v + \tfrac{1}{2}) - \omega_e x_e(v + \tfrac{1}{2})^2$ and expectation values $\langle R\rangle_v$ across $\mathrm{H_2^+}$, $\mathrm{HD^+}$, and $\mathrm{D_2^+}$ against Colbert–Miller sinc `DVR` (`vib_h2p.dvr_states` on $R \in [0.5, 12.0]\text{ bohr}$, agreeing to $< 10^{-11}\text{ Ha}$), documenting the inner-wall truncation artifact when $R_{\min} = 0.9\text{ bohr}$, plus `agreement-morse.json` (`pass: true`).

## 2. Findings & Remediation (`698e6b2`)

- Replaced unverified placeholders with verified citations (`Morse, Phys. Rev. 34, 57, 1929 [record]`, `Colbert & Miller, J. Chem. Phys. 96, 1982, 1992 [record]`, `Gharabaghi & Shahbazian 2017 [abstract]`, `Goli & Shahbazian 2011–2013 [secondhand]`, `Shahbazian 2024 [read], 2026 [read]`) and relative link `../h2p-nonbo/`.
