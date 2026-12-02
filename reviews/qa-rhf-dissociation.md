# Independent Review: `qa-rhf-dissociation` ("Why does stretching a covalent bond require the correlated pair cumulant ρ_xc?")

- **Page:** `site/articles/qa-rhf-dissociation.html` (`slug: qa-rhf-dissociation`)
- **Reviewed `rfwb` Commit:** `e9c8528` (`spec/iqa-tutorial.md`)
- **Verdict:** **passed**

## 1. Derivations Re-derived Step by Step

1. **Pair Cumulant Decomposition & Hole Sum Rule:**
   - Verified $\rho_2(\mathbf{r}_1, \mathbf{r}_2) = \rho(\mathbf{r}_1)\rho(\mathbf{r}_2) + \rho_{\mathrm{xc}}(\mathbf{r}_1, \mathbf{r}_2)$, $V_{ee} = \frac{1}{2}\iint (\rho_2/r_{12})\,dV_1 dV_2$, and $\int \rho_{\mathrm{xc}}(\mathbf{r}_1, \mathbf{r}_2)\,dV_2 = -\rho(\mathbf{r}_1)$ from $\int\rho\,dV = N$ and $\iint\rho_2\,dV_1 dV_2 = N(N - 1)$. **Verdict: exact.**
2. **Stretched Singlet $\mathrm{H}_2$ ($R \to \infty$): RHF vs. Correlated Cumulant Modes:**
   - Verified singlet RHF ($N = 2$): $\rho_{\mathrm{xc}}^{\mathrm{RHF}} = -\frac{1}{2}\rho\otimes\rho \implies \rho_2^{\mathrm{RHF}} = +\frac{1}{2}\rho\otimes\rho$, H $1s$ self-Coulomb integral $\iint \rho_{1s}(1)\rho_{1s}(2)/r_{12}\,dV_1 dV_2 = \frac{5}{8}\text{ Ha} = 0.625\text{ Ha}$, spurious intra-atomic $V_{ee}^{AA,\mathrm{RHF}} = \frac{1}{4}\cdot\frac{5}{8} = \frac{5}{32}\text{ Ha} = +0.15625\text{ Ha}$, and $\delta^{\mathrm{RHF}}(A,B) = 1$.
   - Verified normalized correlated spatial state $\Psi_{\mathrm{spatial}} = c_g\sigma_g\sigma_g - c_u\sigma_u\sigma_u$ ($c_g, c_u \to 2^{-1/2}$, $c_g^2 + c_u^2 = 1$): $-\frac{1}{2}(\rho_A + \rho_B)^2 - \frac{1}{2}(\rho_A - \rho_B)^2 = -\rho_A\rho_A - \rho_B\rho_B$, restoring $V_{ee}^{AA} \to 0$, $E^A \to -0.5\text{ Ha}$, $V_{\mathrm{xc}}^{AB} \to 0$, and $\delta_{\mathrm{cum}}(A,B) \to 0$. **Verdict: exact.**

## 2. Numbers, Citations, & Markup Audit

- **Numbers Checked:** `5/8 Ha`, `5/32 = +0.15625 Ha`, `-0.5 Ha`, `-1/2`, `1` — all exact analytical constants.
- **Citations Checked Against `rfwb/spec/`:** Francisco, Martín Pendás & Blanco, *J. Chem. Phys.* **126**, 094102 (2007) `[abstract]`; Martín Pendás & Francisco, *J. Chem. Theory Comput.* **15**, 1079 (2019) `[abstract]`.
- **Findings & Resolution:** Removed redundant $2^{-1/2}$ factor in $\Psi_{\mathrm{spatial}} = c_g\sigma_g\sigma_g - c_u\sigma_u\sigma_u$; replaced `≈` with exact `=` for `5/32 Ha = +0.15625 Ha`; upgraded MathML bold vectors to Unicode Mathematical Bold (`48` `<math>` blocks strict XML valid).
