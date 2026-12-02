# Independent Review: `qa-where-is-potential` ("Where do Coulomb attraction and repulsion live inside ℒ_chem?")

- **Page:** `site/articles/qa-where-is-potential.html` (`slug: qa-where-is-potential`)
- **Reviewed `rfwb` Commit:** `e9c8528` (`spec/chemical-lagrangian.md`, `spec/iqa-tutorial.md`)
- **Verdict:** **passed**

## 1. Derivations Re-derived Step by Step

1. **Electrostatic Functional $L_\varphi[\varphi; \Omega]$ & Completing the Square:**
   - Verified $L_\varphi[\varphi; \Omega] = \int_\Omega [\frac{1}{8\pi}|\nabla\varphi|^2 - \rho_c\varphi]\,dV$ in Hartree atomic units with Gaussian electromagnetic normalization ($\mathbf{E} = -\nabla\varphi$, electron charge $-1$, nuclear charge $+Z_A$).
   - Verified both the real one-variable parabola completion $\frac{1}{2}a x^2 - b x = \frac{1}{2}a(x - x_\star)^2 - \frac{1}{2}b x_\star$ ($a x_\star = b$) and the complex Hermitian mode completion $a z^* z - b^* z - z^* b = a(z^* - b^*/a)(z - b/a) - (b^* b)/a$ ($\partial/\partial z^*|_z = a z - b = 0$). **Verdict: exact.**
2. **Integration by Parts & Emergence of $-V_{\mathrm{BO}}$ in $L$ and $+V_{\mathrm{BO}}$ in $H$:**
   - Verified Poisson's equation $-\frac{1}{4\pi}\nabla^2\varphi_\star = \rho_c$, outer sphere scaling $O(R^{-1}) \to 0$ on $S_R$, cross-term cancellation $+\int\rho_c\delta\varphi\,dV - \int\rho_c\delta\varphi\,dV = 0$, and $(\frac{1}{2} - 1)\int\rho_c\varphi_\star\,dV = -\frac{1}{2}\iint (\rho_c(\mathbf{r}_1)\rho_c(\mathbf{r}_2)/r_{12})\,dV_1 dV_2$.
   - Verified microscopic $N$-electron density $\hat{\rho}_c(\mathbf{r}) = \sum_A Z_A\delta(\mathbf{r}-\mathbf{R}_A) - \sum_{i=1}^N \delta(\mathbf{r}-\mathbf{r}_i)$ and normal-ordering subtraction ($i = j$, $A = B$) yielding $-V_{\mathrm{BO}}$ in $L$ and $+V_{\mathrm{BO}}$ in $H$, plus boundary sign $-\frac{1}{8\pi}\oint_{\partial\Omega_A}\varphi_\star(\mathbf{E}_\star\cdot\mathbf{n}_A)\,dS$ inside a finite basin $\Omega_A$. **Verdict: exact.**

## 2. Numbers, Citations, & Markup Audit

- **Citations Checked Against `rfwb/spec/`:** Bader (1990) ch. 8 `[read]`; Bader, *Phys. Rev. B* **49**, 13348 (1994) `[abstract]`; Blanco, Martín Pendás & Francisco, *J. Chem. Theory Comput.* **1**, 1096 (2005) `[abstract]`.
- **Findings & Resolution:** Clarified microscopic $N$-electron $\hat{\rho}_e(\mathbf{r})$ vs. Hartree mean density so two-electron correlation enters $V_{\mathrm{BO}}$ without approximation; separated `[read]` and `[abstract]` tags on Bader (1990, 1994); upgraded all bold vectors to W3C MathML Core Unicode Mathematical Bold codepoints; verified `98` `<math>` blocks and `<main>` strict XML balance (`0` errors, `0` forbidden tokens).
