# Independent Review: `h2p-vibration` ("H₂⁺, HD⁺ and D₂⁺ vibrating")

- **Page:** `tools/research/web/h2p-vib.html` (`slug: h2p-vibration`)
- **Computation & Scene:** `tools/research/vib_h2p.py`, `build/papers/vib-h2p-sto-2026-11-30/scene-vib.json`, `agreement-vib.json`
- **Reviewed `rfwb` Commit:** `698e6b2` (scene data `e299d04`)
- **Verdict:** **passed**

## 1. Derivations & Numerical Checks

- Verified sinc discrete-variable representation (`DVR`) rovibrational eigenstates ($v = 0..10$, $J = 0, 10$) across $\mathrm{H_2^+}$, $\mathrm{HD^+}$, and $\mathrm{D_2^+}$ on the multi-start Slater potential curve $E(R)$, checking inner-wall grid convergence ($R_{\min} = 0.5\text{ bohr}$, cross-checked against exact Laguerre Morse levels on `toy-morse`), anharmonic zero-point width ratios $\Delta R(\mathrm{H_2^+})/\Delta R(\mathrm{D_2^+})$, rovibrationally averaged QTAIM bond properties $\langle\rho_b\rangle$, $\langle\nabla^2\rho_b\rangle$, $\langle dN/dF\rangle$, and `agreement-vib.json` (`pass: true`, `0.0` bohr).

## 2. Findings & Remediation (`698e6b2`)

- Updated `#prior` to cite `Gharabaghi & Shahbazian (J. Chem. Phys. 146, 154106, 2017 [abstract])` and `Goli & Shahbazian (2011–2013 [secondhand]; Shahbazian 2024 [read], 2026 [read])`, replaced external artifact URLs with `../toy-morse/` and `../h2p-nonbo/`, and stripped personal references cleanly.
