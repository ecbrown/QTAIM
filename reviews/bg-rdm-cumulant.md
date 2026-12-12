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

## Realignment (2026-12-11)

- **Status:** full review by the Wolfram AI done on 2026-12-11 (section "Full review (2026-12-11)" below); Gemini recheck pending, after 2026-12-12 20:48 CST.
- **Page after the realignment:** `site/articles/bg-rdm-cumulant.html`, sha256 `199ba4a7c9549e0c9f9f7422ead9c2f452927302f9a6f0d2d54258bf9e633381`.
- **Class:** content and framing (lede rewritten; one claim added in section 3).
- **What changed:** Lede: the sentence that made zero flux of the density gradient define the atom is replaced by the statements that a quantum-chemistry calculation supplies the state, that the fields (density, pair density, exchange-correlation cumulant) are reductions of it, that the fields do not choose the atoms, that the selector field determines them, and that the atomic properties of section 3 are integrals of the reduced fields over the atoms. Section 1 heading: "bridge" replaced by "the Hamiltonian from the Lagrangian". Section 3: the basins of two atoms; one added sentence that the sum rule holds for any partition of space into regions and that the atoms are the partition the selector field gives (checked by hand: with the total N fixed, the sum over B of Cov(N_A, N_B) is zero, which gives the sum rule for any partition). No equation or number changed. Title suffix and footer: AIM.
- **Self-checks:** The preview build reports 0 problems. A guard script compared the page with its earlier text: svg, script and style blocks and every math block are identical except as listed under What changed; no number was removed and none was added except the reference to section 3; the page parses as XML; there is no exclamation mark, backtick, bold MathML attribute or quotation mark in the visible text; spelling is American; every ../slug/ link resolves to a page registered in site.json and every glossary anchor exists. These checks are the realigning agent's own and are not an independent review.
- **Codex findings received:** none.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 1. **Final verdict:** PASS (no blocking finding; no finding at all).
- **Page read by the final round:** `site/articles/bg-rdm-cumulant.html`, sha256 `199ba4a7c9549e0c9f9f7422ead9c2f452927302f9a6f0d2d54258bf9e633381`.
- **What the reviewer saw:** a text rendering of the page with the mathematics as LaTeX, the text diff against the earlier page, this record, the glossary with its anchor ids, a script-resolved list of the page's links, the register of postulates and the rules, the Lean statements where the page cites them, and slim computed data. It saw no HTML, figures or links.
- **What it could not check:** links (resolved by a script instead), figures, numbers that have no data in the package, books such as Bader (1990), and anything that needs running a command. It is a different model family from the other reviewers and is not infallible; every finding below was judged by the realigning agent.
- **Findings and dispositions:**
  - Round 1: No findings. The reviewer reported re-deriving the Born-Oppenheimer Hamiltonian, the spinless one-particle reduced density matrix and the kinetic densities g and k with k - g = -(1/4) laplacian rho, the spectral factorization of rho_xc with its Poisson fields, the localization and delocalization indices as variance and covariance of the region populations, and the sum rule lambda_cum(A) + (1/2) sum over B not equal to A of delta_cum(A,B) = N_A. Nothing to apply. The page has no computed data; its derivations are the evidence.
- **Gemini recheck:** after 2026-12-12 20:48 CST (the realignment added or changed mathematics).
