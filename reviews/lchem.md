# Independent Review: `lchem` ("From ℒ_BO to ℒ_chem: organizing what gets added step by step")

- **Page:** `site/articles/lchem.html` (`slug: lchem`)
- **Reviewed `rfwb` Commit:** `d8ea5ba` (`spec/chemical-lagrangian.md`, `spec/action-principle.md`)
- **Verdict:** **passed**

## 1. Derivations & Sorting Re-derived Step by Step

1. **Header, Callout, & Chapter 1 ($ℒ_{\mathrm{BO}}$ vs. $L_{\mathrm{BO}} = \int ℒ_{\mathrm{BO}}\,dV$):**
   - Verified strict dimensional and notational organization: calligraphic $ℒ(\mathbf{r}, t)$ (`Ha · bohr⁻³`) for 3D spatial Lagrangian densities ($ℒ_{\mathrm{BO}}$, $ℒ_{\mathrm{chem}}$, $ℒ_\varphi$) vs. plain italic $L = \int ℒ\,dV$ (`Ha`) for volume-integrated Lagrangians ($L_{\mathrm{BO}}$, $L(\Omega_A) = \int_{\Omega_A} ℒ_{\mathrm{BO}}\,dV$, $L_\varphi[\varphi;\Omega]$), using clean matching subscripts (`BO`, `chem`, `φ`, `mech`).
   - Verified physical naming: Born–Oppenheimer $ℒ_{\mathrm{BO}}$ defines **Schrödinger–Coulomb QTAIM**, while $ℒ_{\mathrm{chem}}$ denotes the proposed **Dirac–Maxwell QTAIM** model with spinor electrons, electromagnetic fields and finite-mass, finite-size quantum nuclei. The 2026-12-07 editorial correction removes the previous attribution to Dirac 1929. [Dirac’s primary paper](https://doi.org/10.1098/rspa.1929.0094)
   - Verified underbracketed $ℒ_{\mathrm{BO}}(\mathbf{r}, t)$, its $\varphi$-eliminated volume integral $L_{\mathrm{BO}}$, and on-shell $ℒ_{\mathrm{BO}}(\mathbf{r}) = -(1/4)\nabla^2\rho(\mathbf{r})$. **Verdict: exact.**
2. **Chapter 2 (Complete $\mathscr{L}_{\mathrm{chem}}(\mathbf{r}, t)$ Ledger):**
   - Verified Hartree atomic units ($\hbar = m_e = e = 4\pi\varepsilon_0 = 1$, $c = 1/\alpha \approx 137.036$), Gaussian Faraday Lagrangian $(\mathbf{E}^2 - \mathbf{B}^2)/(8\pi)$ in Coulomb gauge $\nabla\cdot\mathbf{A} = 0$ with $\mathbf{E} = -\nabla\varphi - (1/c)\partial_t\mathbf{A}$ and $\mathbf{B} = \nabla\times\mathbf{A}$, electron charge $-1$ couplings $i\partial_t + \varphi$ and $-i\nabla + \mathbf{A}/c$, rest-energy subtraction $(\beta - 1)c^2$, positive-energy projection $\Lambda_+\psi = \psi$, and smeared finite-nucleus potentials $(\bar{\varphi}_s, \bar{\mathbf{A}}_s)$ with nuclear charge $+Z_s$ and mass $M_s$. **Verdict: exact.**
3. **Chapters 3 & 4 (Three Stepwise Tracks & 2D Matter-vs-E&M Regime Grid):**
   - Verified Track A (local $\varphi$ for IQA; static $\mathbf{F}$ charge-transfer + polarization split; static $\mathbf{B}$ / Aharonov–Bohm $\boldsymbol{\pi} = -i\nabla + \mathbf{A}/c$ preserving gauge-invariant $\nabla\rho\cdot\mathbf{n}_A = 0$ and $G[\mathbf{A}] = K[\mathbf{A}]$; time-dependent Reynolds continuity $\dot{N}_A = -\oint_{\partial\Omega_A(t)}(\mathbf{j} - \rho\mathbf{u}_S)\cdot\mathbf{n}_A\,dS$).
   - Verified Track B (adiabatic ro-vibrational averaging on $\mathrm{H_2^+}/\mathrm{HD^+}/\mathrm{D_2^+}$; full non-BO $1/(2M_s)$ yielding Goli–Shahbazian $\nabla\Gamma\cdot\mathbf{n}_A = 0$ with $\Gamma = \sum_s (m_e/M_s)\rho_s$; finite nuclear $n_s, \boldsymbol{\mu}_s, \mathbf{Q}_s$).
   - Verified Track C (order-$c^{-2}$ Breit–Pauli and `ZORA`/`X2C` two-component reductions with picture-change $U^\dagger\hat{\Theta}_{\Omega_A}U$, Anderson & Ayers 2011; 4-component Dirac–Maxwell QTAIM across $Z = 1\ldots 92$, noting vanishing on-shell first-order symmetric Dirac Lagrangian density per Cioslowski & Karwowski 2001 and active spacetime-algebra / modified-Dirac derivations) and the 4×3 SVG regime grid. **Verdict: exact.**

## 2. Citations & Markup Audit

- **Citations Checked:** Dirac (1929) `[record]`; Schwinger (1951) `[record]`; Bader (1990, 1994) `[read]`/`[abstract]`; in het Panhuis, Popelier, Munn & Ángyán (2001) `[read]`; Goli & Shahbazian (2011) `[secondhand]`; Shahbazian (2018) `[read]`; Cioslowski & Karwowski (2001) `[secondhand]`; Anderson & Ayers (2011) `[abstract]`; Hestenes (1967) `[record]`; Dyall & Fægri (2007) `[record]`.
- **Markup & Style Audit:** Strict `ElementTree` XML check passed on all `<math>` and `<svg>` blocks (`0` errors); `0` scientist first names in prose; plain `calculus` and friendly wording throughout.

Banner items added 5 December 2026 at the maintainer's request: section 3's statements that the boundary terms of the
quantum nuclei produce the zero-flux law ∇Γ·n = 0, and that four-component boundary selection is derived, have not been
shown. The nuclear terms give a net flux, zero flux on every patch being a chosen condition on a chosen common region and
frame; a surface for Dirac matter rests on a further choice.

Reviewed independently on 2026-12-05 (reviews/site-banner7-2026-12-05.md): passed. The review covers the banner items
of that date, not the page's other statements, numbers or citations.

2026-12-05, text corrected (draft), section 3: the nuclear boundary terms, summed with the electronic one over a common
region, give a net flux of the mass-weighted gradient, and its zero flux on every patch is stated as a condition that
defines the atoms (the page's Γ is now written Γ_MC with the electrons included, in the text and the figure); the
first-order Dirac Lagrangian density is said not to derive a surface, which is a further choice; the two-component
statement is limited to the scalar zero-order regular approximation. An exclamation mark goes. The two banner items go.
Not independently reviewed; `review.status` was not changed.

2026-12-05, further change on the independent check of that day: the clause that these reductions retain a second-order
kinetic operator is limited to the zero-order regular approximation.

Reviewed independently on 2026-12-05 (reviews/site-zeroflux2-2026-12-05.md): passed with the changes named there. The
review covers the sentences this text round changed (the citations in them checked against the research code’s
records, not the primary texts), not the page’s other statements, numbers or citations.

2026-12-05: references to the spine page follow its new title, "Bader's atoms and Schwinger's action principle".
Checked independently (reviews/site-retitle-2026-12-05.md).

## Realignment (2026-12-11)

The 1.11.0 realignment tells every page of the site in the same four steps: the calculation supplies the fields; the action gives balance laws that hold for every region and does not choose the regions; the selector postulate (the electron number density J0 in the rest frame of the nuclei) fixes the atoms; the atomic properties, closure and L(Omega) among them, are reported as computed. This section records what changed on this page after the verdict above. That verdict applies to the earlier text.

- **Changes:** The opening (meta description, lede) begins with a neutral question and refers to the four steps; the callout "What L_chem's AIM really is" is replaced by the callout "The four steps for L_chem": the calculation supplies the fields; the action gives balance laws that hold for every region and does not choose the regions, with the shape-derivative argument stated with its conditions (fields held at their solution; the Dirac matter density vanishes on solutions; with the Maxwell term no closed surface around an atom is stationary where E^2 exceeds B^2; not a theorem proved in Lean; no general impossibility theorem claimed); the selector postulate and the determination theorem (with a glossary link) and Bader's atoms as the same rule applied to the nonrelativistic density, with the large-c limit not proved; closure and L(Omega) reported as computed.
- The list of chapters is "Sections of this page". The introduction of section 3 and the Track A, Track B and Track C sentences on moving surfaces, the mass-weighted density and the Dirac surface were reworded to say that the regions come from the selector.
- AIM replaces QTAIM for the method (meta description). Not changed: the pinned regime-grid drawing still carries the label "Dirac-Maxwell QTAIM".
- **sha256:** before this realignment `7c38f19f538c4936be760a8f1bc821ee72089768b5711dd2f9b3a3a69dc56e09`; after `af3bbc9c3fda05e190049d75a3d97dbe97553f44a8ce76f4f0920b1ddd4257b5`.
- Self-checks before submission: the preview build reports 0 problems; no pinned drawing was edited; American spelling (an en_US and en_GB dictionary comparison and a stem search); no "wall"; no quotation; the numeric tokens that differ are labels only (superscript 0 of J0, the exponents and the 8 of 8 pi in the new callout).
- full review pending: Gemini, after 2026-12-12 20:48 CST, for sha256 `af3bbc9c3fda05e190049d75a3d97dbe97553f44a8ce76f4f0920b1ddd4257b5`. The review package is prepared (old and new page, diff, sources, prompt). The page's status is left for the merge.
