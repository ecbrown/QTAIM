# Independent Review: `bg-punctured-greens` ("Green's theorem on a punctured atomic basin (Ω_A \ B_ε)")

- **Page:** `site/articles/bg-punctured-greens.html` (`slug: bg-punctured-greens`)
- **Reviewed `rfwb` Commit:** `e9c8528` (`spec/iqa-tutorial.md`)
- **Verdict:** **passed**

## 1. Derivations Re-derived Step by Step

1. **Integrability at Point Nuclei & Pointwise Divergence Identity on $\Omega_{A,\varepsilon}$:**
   - Verified $|\mathbf{E}_A^{\mathrm{nuc}} + \mathbf{E}_{\mathrm{reg}}|^2 - |\mathbf{E}_A^{\mathrm{nuc}}|^2 = 2\mathbf{E}_A^{\mathrm{nuc}}\cdot\mathbf{E}_{\mathrm{reg}} + |\mathbf{E}_{\mathrm{reg}}|^2 = O(r_A^{-2})$, finite against spherical shell measure $r_A^2\sin\theta\,dr_A\,d\theta\,d\varphi$.
   - Verified $\nabla\cdot(\varphi\mathbf{E}) = -|\mathbf{E}|^2 - \varphi\nabla^2\varphi$, $\nabla^2\varphi_{\mathrm{tot}} = +4\pi\rho$, and $\nabla^2\varphi_\nu = -4\pi g_\nu$ on $\Omega_{A,\varepsilon} = \Omega_A \setminus B_\varepsilon(\mathbf{R}_A)$, yielding $u_{\mathrm{Max}} = -\frac{1}{2}\rho\varphi_{\mathrm{tot}} + \frac{1}{2}\sum_\nu \lambda_\nu g_\nu\varphi_\nu - \frac{1}{8\pi}\nabla\cdot\mathbf{S}_{\mathrm{Max}}$. **Verdict: exact.**
2. **Inner Puncture Sphere Limit ($\varepsilon \to 0^+$) & Exact Bridge Theorem:**
   - Verified volume limit $\frac{1}{2}V_{ne}^{AA} + V_{ee}^{AA} + \frac{1}{2}\sum_{B\neq A}(V_{en}^{AB} + V_{ee}^{AB})$ and inner sphere limit ($\mathbf{n}_{\mathrm{inner}} = -\hat{\mathbf{r}}_A$, area $4\pi\varepsilon^2$) giving $+\frac{1}{8\pi}\psi_{\mathrm{reg}}(\mathbf{R}_A)(Z_A/\varepsilon^2)(4\pi\varepsilon^2) = +\frac{1}{2}Z_A\psi_{\mathrm{reg}}(\mathbf{R}_A) = +\frac{1}{2}V_{ne}^{AA} + \frac{1}{2}\sum_{B\neq A}(V_{nn}^{AB} + V_{ne}^{AB})$.
   - Verified exact bridge $V_{\mathrm{Max}}(\Omega_A) = V_{\mathrm{Pend\acute{a}s}}^A - \Delta V_{\mathrm{surf}}(\Omega_A)$ and $\sum_A \Delta V_{\mathrm{surf}}(\Omega_A) = 0$ (cross-checked to $2.67 \times 10^{-15}\text{ Ha}$ in 64-node Gauss–Legendre quadrature). **Verdict: exact.**

## 2. Numbers, Citations, & Markup Audit

- **Citations Checked Against `rfwb/spec/`:** Bader (1990) `[read]`; Blanco, Martín Pendás & Francisco, *J. Chem. Theory Comput.* **1**, 1096 (2005) `[abstract]`; Popelier, *Theor. Chem. Acc.* **105**, 393 (2001) `[abstract]`; in het Panhuis, Popelier, Munn & Ángyán, *J. Chem. Phys.* **114**, 7951 (2001) `[read]`.
- **Findings & Resolution:** Corrected `in het Panhuis et al. (2001)` page number (`9951` $\to$ `7951`) and added Bader (1990) and Popelier (2001); added explicit definitions of $V_{en}^{AB}, V_{ne}^{AB}, V_{ee}^{AA}, V_{ee}^{AB}$; framed `<h1>` as a neutral question; upgraded MathML bold vectors to Unicode Mathematical Bold (`74` `<math>` blocks strict XML valid).

## Clarification on pointwise behavior (2026-12-07)

An independent re-derivation confirmed that the nuclear self-square cancels and that the
remaining cross field can scale as the inverse square of distance from a point nucleus.
Multiplying by the radial volume measure gives a finite puncture-ball integral. The opening
description now says that the basin integral converges, and the derivation calls the field
density locally integrable. The finite inner Green term and the signed interatomic correction
are unchanged.
