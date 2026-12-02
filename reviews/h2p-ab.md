# Independent Review: `h2p-ab` ("H₂⁺ and HD⁺ in a magnetic field and an Aharonov–Bohm flux")

- **Page:** `tools/research/web/h2p-ab.html` (`slug: h2p-ab`)
- **Computation & Scene:** `tools/research/ab_h2p.py`, `tools/research/_ab_h2p_fast.c`, `build/papers/ab-h2p-2026-12-01/scene-ab.json`, `gates.json`, `agreement-ab.json`
- **Reviewed `rfwb` Commits:** Solver & audit fixes `e4a65ad`, `698e6b2`
- **Verdict:** **passed**

## 1. Derivations & Numerical Gates Checked

- Re-derived minimal-coupling Pauli–Schrödinger Lagrangian $\mathcal{L}_{\mathrm{BO},\mathbf{B}}$ in Gaussian atomic units ($\pi = -i\nabla + \mathbf{A}/c$), exact London GIAO gauge-origin invariance, Identity (`I1`) $G[\mathbf{A}](\Omega) - K[\mathbf{A}](\Omega) = \tfrac{1}{4}\oint_{\partial\Omega}\nabla\rho\cdot\mathbf{n}\,dS$ (`Gate 1`, verified on both zero-flux basins and displaced non-zero-flux cuts $z < 0.70\text{ bohr}$), Bader–Keith basin + interatomic-surface current-flux magnetizability (`Gate 2`), and Byers–Yang $\Phi_0$-periodicity with topological bond-point splitting at half-flux $\Phi = \tfrac{1}{2}\Phi_0$ (`Gate 3`).
- Verified `Gate 0` 1s hydrogen London diamagnetism $c^2\chi_{1s} = -\tfrac{1}{2}$ against `PySCF libcint` and `agreement-ab.json` (`pass: true`, `0.0` bohr difference).

## 2. Findings & Remediation (`698e6b2`)

- Converted upstairs `\mathcal{L}^{\mathrm{BO},\mathbf{B}}`, `V^{\mathrm{BO}}`, and `ℒ_chem^BO` to downstairs `\mathcal{L}_{\mathrm{BO},\mathbf{B}}`, `V_{\mathrm{BO}}`, and `ℒ_BO`, and updated neighbour links to `../toy-ab-ring/`, `../h2p-field/`, `../h2p-tunnelling/`, and `../h2p-sta/`.
