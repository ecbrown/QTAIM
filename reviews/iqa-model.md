# Independent Review: `iqa-model` ("The Interacting Quantum Atoms Model: Oviedo IQA and QTAIM IQA")

- **Page:** `site/articles/iqa-model.html` (`slug: iqa-model`)
- **Reviewed `rfwb` Commit:** `d8ea5ba` (`spec/iqa-tutorial.md`, `spec/chemical-lagrangian.md`)
- **Verdict:** **passed**

## 1. Derivations Re-derived Step by Step

1. **Chapter 1 (Oviedo IQA — Blanco, Martín Pendás, and Francisco 2005):**
   - Verified basin indicator partition $1 = \sum_A \Theta_A(\mathbf{r})$, McWeeny spinless 2-RDM $\rho_2(\mathbf{r}_1,\mathbf{r}_2) = \rho(\mathbf{r}_1)\rho(\mathbf{r}_2) + \rho_{\mathrm{xc}}(\mathbf{r}_1,\mathbf{r}_2)$, intra-atomic $E_{\mathrm{net}}^A$, classical electrostatic $V_{\mathrm{cl}}^{AB}$, quantum exchange–correlation $V_{\mathrm{xc}}^{AB}$, and symmetric half-share $E_{\mathrm{Oviedo}}^A = E_{\mathrm{net}}^A + \frac{1}{2}\sum_{B\neq A}(V_{\mathrm{cl}}^{AB} + V_{\mathrm{xc}}^{AB})$. **Verdict: exact.**
2. **Chapter 2 (Eliminating $\varphi(\mathbf{r})$ by Completing the Square & Step-by-Step Integration by Parts):**
   - Verified $L_\varphi[\varphi;\Omega] = \int_\Omega [\frac{1}{8\pi}|\nabla\varphi|^2 - \rho_c\varphi]\,dV$, parabola warm-up $\frac{1}{2}ax^2 - bx = \frac{1}{2}a(x - x_\star)^2 - \frac{1}{2}bx_\star$, Poisson solution $-\frac{1}{4\pi}\nabla^2\varphi_\star = \rho_c$, explicit $(\mathbf{u}, \nabla v, \nabla\cdot\mathbf{u}, v)$ matching in both 3D integrations by parts, $O(R^{-1}) \to 0$ outer-sphere limits, and bare point-particle self-energy subtraction yielding $-V_{\mathrm{BO}}$ in $L^{\mathrm{BO}}$ (`+V_BO` in $\hat{H}_{\mathrm{BO}}$). **Verdict: exact.**
3. **Chapters 3 & 4 (QTAIM IQA, $u_\lambda$ Family, & Punctured-Ball Bridge Theorem):**
   - Verified $V_{\mathrm{QTAIM}}(\Omega_A) = \frac{1}{8\pi}\int_{\Omega_A}[|\mathbf{E}_{\mathrm{tot}}|^2 - \sum_C|\mathbf{E}_C^{\mathrm{nuc}}|^2 + \sum_\nu\lambda_\nu|\mathbf{E}_\nu|^2]\,dV$, $1/r_A^4$ cancellation leaving integrable $O(1/r_A^2)$ against $4\pi r_A^2 dr_A$, divergence-equivalent $u_\lambda$ family ($\lambda = 1/2$ Oviedo IQA vs. $\lambda = 0$ QTAIM IQA), and the 4-step Green's-theorem proof on $\Omega_A \setminus B_\varepsilon(\mathbf{R}_A)$ establishing $E_{\mathrm{QTAIM}}^A = E_{\mathrm{Oviedo}}^A - \Delta V_{\mathrm{surf}}(\Omega_A)$ with $\sum_A \Delta V_{\mathrm{surf}}(\Omega_A) = 0$. **Verdict: exact.**

## 2. Citations & Markup Audit

- **Citations Checked:** Blanco, Martín Pendás & Francisco (2005) `[abstract]`; Francisco, Martín Pendás & Blanco (2006, 2007) `[abstract]`; Bader (1990) `[read]`; Bader & Beddall (1972) `[record]`; Kato (1957) `[record]`; Kołos & Wolniewicz (1965) `[record]`; in het Panhuis et al. (2001) `[read]`.
- **Markup & Style Audit:** Strict `ElementTree` XML check passed on all `<math>` and `<svg>` blocks (`0` errors); `0` scientist first names in prose; plain `calculus` and friendly wording throughout.

2026-12-05: references to the spine page follow its new title, "Bader's atoms and Schwinger's action principle".
Checked independently (reviews/site-retitle-2026-12-05.md).


## 2026-12-07 audit correction (source correction; not a pass)

The text now distinguishes the exact IQA definitions from libqtaim 1.5.0 implementation results, records the energy-closure failure, and describes the finite ETO cusps as approximate. This is a source correction, not a new independent review; the page remains in review.


The 2026-12-07 re-review additionally narrows the article's extension claim: the demonstrated field-energy partition is the nonrelativistic Born–Oppenheimer construction. External-field, time-dependent, quantum-nuclear, and relativistic versions require their own energy-density and boundary derivations. The previous wording that they follow without modification is removed. This is a scope correction; no new numerical results are added.


## 2026-12-07 independent re-review — passed

The corrected prose now limits the derived field-energy partition to the stated nonrelativistic Born–Oppenheimer model. The extension to external fields, time dependence, quantum nuclei, and relativity is explicitly left to separate derivations. The implementation callout limits the library claim to its actual 1.5.0 status, and the finite ETO description no longer asserts exact cusps. I rechecked these scope changes against the earlier derivation review and the implementation limitations in `SCIENCE_HANDOFF.md`; no new computed values were added. **The narrowed article passes review.**
