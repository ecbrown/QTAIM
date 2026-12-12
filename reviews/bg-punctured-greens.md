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

## Realignment (2026-12-11)

- **Status:** full review pending: Gemini, after 2026-12-12 20:48 CST (not independently reviewed since the realignment).
- **Page after the realignment:** `site/articles/bg-punctured-greens.html`, sha256 `1d1cfeccdad55a7bf4c2050922b4d2a7c3c8ebd62a21a34a9ab961abf7f06345`.
- **Class:** content and framing (lede; one claim added; rhetorical questions rewritten).
- **What changed:** The h1 spells out Interacting Quantum Atoms (IQA). Lede: the neutral opening question is kept; "Here is every line of calculus" replaced; two sentences added (the identities hold for any partition of space into regions that contain the nuclei in their interiors, because the divergence theorem applies to every such region and the surface terms cancel across shared surfaces; the atoms are the partition the selector field gives; pointer to the glossary entry on Interacting Quantum Atoms). Two rhetorical questions in the derivation and one exclamation mark became statements; "Bader basin" became "atomic basin". Last paragraph: two sentences added (the identity is exact for exact basins; for computed basins the sum is reported as computed and is not forced to equal V_BO). No equation or number changed. Title suffix and footer: AIM.
- **Self-checks:** The preview build reports 0 problems. A guard script compared the page with its earlier text: svg, script and style blocks and every math block are identical except as listed under What changed; no number was removed or added; the page parses as XML; there is no exclamation mark, backtick, bold MathML attribute or quotation mark in the visible text; spelling is American; every ../slug/ link resolves to a page registered in site.json and every glossary anchor exists. These checks are the realigning agent's own and are not an independent review.
- **Codex findings received:** none.
