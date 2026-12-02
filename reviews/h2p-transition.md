# Independent Review: `h2p-transition` ("The excitation, atom by atom")

- **Page:** `tools/research/web/h2p-transition.html` (`slug: h2p-transition`)
- **Computation & Scene:** `tools/research/transition_h2p.py`, `build/papers/transition-h2p-sto-2026-11-30/scene-transition.json`, `agreement-transition.json`
- **Reviewed `rfwb` Commit:** `698e6b2` (scene data `02ed6df`)
- **Verdict:** **passed**

## 1. Derivations & Numerical Checks

- Re-derived exact QTAIM partition of the $1s\sigma_g \to 2p\sigma_u$ transition dipole moment $\mu_{gu} = -\int z\,\psi_g\psi_u\,d^3\mathbf{r} = R\,q_{\mathrm{right}}^{\mathrm{tr}} + \mu_{\mathrm{left}}^{\mathrm{tr}} + \mu_{\mathrm{right}}^{\mathrm{tr}}$ in the union Slater basis across 19 internuclear distances $R \in [1.0, 12.0]\text{ bohr}$, verifying orthogonality $\int\psi_g\psi_u = 0$, midplane nodal $\rho_u = 0$ (antibonding excited state without a bond path), sign crossover of intra-atomic transition dipoles, Mulliken charge-resonance limit $q^{\mathrm{tr}} \to \tfrac{1}{2}$, and `agreement-transition.json` (`pass: true`, `0.0` bohr).

## 2. Findings & Remediation (`698e6b2`)

- Converted upstairs `BO` to downstairs `ℒ_BO` and updated `#prior` to cite `Bader, Bayles & Heard (J. Chem. Phys. 112, 10095, 2000 [abstract])`, `Vargas-Rodríguez et al. (J. Phys. Chem. A 130, 5367, 2026 [abstract])`, `Laidig & Bader (1990 [abstract])`, and `Mulliken (J. Chem. Phys. 7, 20, 1939 [record])`, with clean relative link `../h2p-omega/`.
