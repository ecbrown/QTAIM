# Independent Review: `bg-rdm-cumulant` ("Units, reduced density matrices (ρ, ρ₂, ρ_xc), and cumulant modes")

- **Page:** `site/articles/bg-rdm-cumulant.html` (`slug: bg-rdm-cumulant`)
- **Reviewed `rfwb` Commit:** `e9c8528` (`spec/chemical-lagrangian.md`, `spec/iqa-tutorial.md`)
- **Verdict:** **passed**

## 1. Derivations Re-derived Step by Step

1. **Units, Legendre Transformation, & Hermitian 1-RDM Kinetic Densities:**
   - Verified Hartree atomic units + Gaussian field normalization $|\mathbf{E}|^2/(8\pi)$ and Legendre transform $H = \int d\tau\,(\Pi_\Psi\partial_t\Psi + \Pi_{\Psi^*}\partial_t\Psi^*) - L^{\mathrm{BO}} = \langle\Psi|\hat{H}_{\mathrm{BO}}|\Psi\rangle$.
   - Verified McWeeny spinless 1-RDM $\gamma_1(\mathbf{r}_1; \mathbf{r}_1') = \gamma_1^*(\mathbf{r}_1'; \mathbf{r}_1)$, strictly real kinetic densities $g(\mathbf{r})$ and $k(\mathbf{r})$ for complex orbitals, and $k(\mathbf{r}) - g(\mathbf{r}) = -\frac{1}{4}\nabla^2\rho(\mathbf{r})$. **Verdict: exact.**
2. **Cumulant Spectral Modes & Population Covariance Sum Rule:**
   - Verified $\rho_{\mathrm{xc}} = \sum_\nu \lambda_\nu g_\nu \otimes g_\nu$, $\nabla^2\varphi_\nu = -4\pi g_\nu$, complex-orbital contraction $|\mathbf{E}_{ij}|^2 \ge 0$, $\lambda_{\mathrm{cum}}(A) = N_A - \mathrm{Var}(\hat{N}_A)$, $\delta_{\mathrm{cum}}(A,B) = -2\,\mathrm{Cov}(\hat{N}_A,\hat{N}_B)$ ($A \neq B$), and $\lambda_{\mathrm{cum}}(A) + \frac{1}{2}\sum_{B\neq A}\delta_{\mathrm{cum}}(A,B) = N_A$. **Verdict: exact.**

## 2. Numbers, Citations, & Markup Audit

- **Citations Checked Against `rfwb/spec/`:** McWeeny, *Rev. Mod. Phys.* **32**, 335 (1960) `[record]`; Bader & Stephens, *J. Am. Chem. Soc.* **97**, 7391 (1975) `[record]`; Bader (1990) ch. 5 `[read]`; Francisco, Martín Pendás & Blanco, *J. Chem. Phys.* **126**, 094102 (2007) `[abstract]`.
- **Findings & Resolution:** Added explicit $\int d\tau$ in Legendre transformation; added `(A ≠ B)` beside $\delta_{\mathrm{cum}}(A,B) = -2\,\mathrm{Cov}(\hat{N}_A,\hat{N}_B)$; split `Bader & Stephens (1975) [record]` from `Bader (1990) [read]`; framed `<h1>` and lede as neutral questions; upgraded MathML bold vectors to Unicode Mathematical Bold (`47` `<math>` blocks strict XML valid).

Banner item added 5 December 2026 at the maintainer's request: the introduction's statement that ℒchem selects proper
open subsystems has not been shown; zero flux on every patch is a condition that defines the atom.

Reviewed independently on 2026-12-05 (reviews/site-banner8-2026-12-05.md): passed. The review covers the banner item
of that date, not the page's other statements, numbers or citations.

2026-12-05, text corrected (draft): the introduction no longer says that ℒchem selects proper open subsystems; zero flux is
stated as the condition that defines an atom as an open subsystem. The banner item goes. Not independently reviewed;
`review.status` was not changed.

Reviewed independently on 2026-12-05 (reviews/site-zeroflux2-2026-12-05.md): passed with the changes named there. The
review covers the sentences this text round changed (the citations in them checked against the research code’s
records, not the primary texts), not the page’s other statements, numbers or citations.
