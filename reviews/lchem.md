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
- AIM replaces QTAIM for the method (meta description). The regime-grid drawing (figure lchem-0) is redrawn from its TikZ source with the label "Dirac-Maxwell AIM" in place of "Dirac-Maxwell QTAIM", and the label of the original drawing in the page source was corrected the same way after the last review round; the pin of the original and the hash of the TikZ source in the figure manifest were updated, and the built pages did not change when the original was corrected.
- **sha256:** before this realignment `7c38f19f538c4936be760a8f1bc821ee72089768b5711dd2f9b3a3a69dc56e09`; after `c19d55eefd8493abb928637e429e811e4020db7455dd4aeb76803c2cb1aa85ba`.
- Self-checks before submission: the preview build reports 0 problems; the only edit inside a drawing pinned in the page source is the label named above; American spelling (an en_US and en_GB dictionary comparison and a stem search); no "wall"; no quotation; the numeric tokens that differ are labels only (superscript 0 of J0, the exponents and the 8 of 8 pi in the new callout).
- Full review: see the next section. The page's status is left for the merge.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Reviewer:** the Wolfram AI (`LLMSynthesize` with model gpt-5-mini through Wolfram AI Access), a model of a different family from the page's author. It reads the inlined text of the package (the new page, the diff, the old page, the earlier record, the register, the Lean statements, the glossary and a guard report of mechanical checks), and its output is not infallible: each finding was judged and is listed below with its disposition.
- **Rounds:** 3. **Final verdict:** PASS (no blocking finding). **sha256 of the page the final round read:** `a619612a14a717892ddfe93cdd2177157d1ef055e895842bda72e20777b4b50c`.
- **sha256 of the page after the last edits:** `c19d55eefd8493abb928637e429e811e4020db7455dd4aeb76803c2cb1aa85ba` (edits made after the final round are listed below).
- **Findings and dispositions:**
  - Round 1, finding 1 (NOTE): the lede is a question; the site rule allows a neutral question as the opening. **No change.** Confirms the opening.
  - Round 1, finding 2 (NOTE): "The Dirac matter Lagrangian density vanishes on solutions" is the strong form of the Lean result; it proposed naming the symmetric first-order form and citing the lemma by name. **Applied after round 3.** At first rejected: the register's summary in the package says only "first-order", and the lemma name would put a code on the page. The reviewer was right on the primary source: the Lean definition is "the symmetrised first-order Dirac Lagrangian density" and the lemma's docstring says the same. The sentence now reads "The symmetric first-order Dirac matter Lagrangian density vanishes on solutions", as the Track C sentence already did; the lemma name stays off the page. See round 2, finding 1.
  - Round 1, finding 3 (NOTE): "as it does over most of a molecule" asserts an empirical claim that the package does not prove; soften it or qualify it. **Applied.** The clause now reads "as is usual in a molecule", which is no stronger than the register (Part 11 of the handoff: in a molecule E^2 > B^2 almost everywhere); the paragraph states that it is an argument and not a theorem proved in Lean.
  - Round 1, finding 4 (NOTE): the selector postulate and the determination theorem are stated consistently with the register and the Lean statements; it offered an enumeration of the hypotheses (smoothness, decay, tameness, countability). **Rejected.** The sentence refers to the hypotheses given in the glossary, which lists them; a second list would fall behind the glossary.
  - Round 1, finding 5 (NOTE): the paragraph on the mass-weighted field (Track B) is consistent with the earlier record; it proposed restating the displayed factors. **Rejected.** The displayed factors are unchanged text reviewed earlier; the change is the wording that makes the field a candidate selector.
  - Round 1, finding 6 (NOTE): the reworded sentences of Tracks A, B and C are consistent with the sources; it offered smoother wording for Track A with the term Reynolds transport theorem. **Rejected.** "Reynolds continuity" is the page's established name for the balance law of the moving region, and the sentence is unchanged apart from the selector wording.
  - Round 1, finding 7 (NOTE): the numeric tokens that differ are labels (the superscript 0 of J^0, exponents, the 8 of 8 pi). **No change.** Agrees with the mechanical comparison.
  - Round 1, finding 8 (NOTE): the references are appropriate (confidence from high to medium); it suggested adding DOIs. **Rejected.** The page's references give journal, volume, page and year with a provenance tag, and carry no DOIs elsewhere.
  - Round 2, finding 1 (NOTE): the sentence on the Dirac matter Lagrangian density omits a qualifier, so it can be read more strongly than the Lean statement; it proposed "symmetrized first-order" and the name of the lemma. **Applied in part in round 2, completed after round 3.** Round 2 added "first-order", the wording of the register's summary, and left out "symmetrized" on the ground that the summary does not use it. That ground was incomplete: the Lean definition and the lemma's docstring say "symmetrised first-order". After round 3 the page was changed to "symmetric first-order", matching Track C; the lemma name stays off the page.
  - Round 2, finding 2 (NOTE): "as is usual in a molecule" is an empirical claim that the package does not prove; it proposed "in many molecular situations". **Rejected.** The register states it in the same strength (E^2 > B^2 almost everywhere in a molecule), the paragraph is marked as an argument and not a Lean theorem, and the page's earlier, stronger wording was already softened after round 1.
  - Round 2, finding 3 (NOTE): the numeric tokens that differ are labels. **No change.** Confirmed.
  - Round 2, finding 4 (NOTE): the citations are correctly identified; it suggested appending a note to verify chapter pages or DOIs before publication. **Rejected.** The provenance tags [secondhand] and [abstract] already state what was checked; a note to verify belongs in this record, not on the page.
  - Round 2, finding 5 (NOTE): the selector postulate sentence is consistent with the register; it proposed adding "postulate E9 in the register". **Rejected.** The project's rule is names, not codes: the page says "the selector postulate" and links the glossary entry.
  - Round 2, finding 6 (NOTE): the opening question is allowed and the four steps fit the site's message. **No change.** Confirmed.
  - Round 3, finding 1 (NOTE): the sentence on the first-order Dirac matter Lagrangian density agrees with the Lean lemma and the handoff; it offered "symmetrized first-order" again. **Applied after round 3.** As for round 2, finding 1: the qualifier "symmetric" is now in the sentence.
  - Round 3, finding 2 (NOTE): the structure of the Maxwell-term argument is faithful to the handoff and is marked as an argument; "as is usual in a molecule" is acceptable, and "as commonly the case in molecules" would be a little more cautious. **Rejected.** The two phrases say the same; the register's claim is not weakened further.
  - Round 3, finding 3 (NOTE): the selector postulate paragraph matches the register and the Lean statements; it offered a version that names the hypotheses. **Rejected.** As for round 1, finding 4.
  - Round 3, finding 4 (NOTE): the paragraph on the mass-weighted field frames it correctly as a candidate selector; it offered a rewrite of the notation. **Rejected.** Unchanged notation.
  - Round 3, finding 5 (NOTE): the Track C paragraph is consistent with the register; it offered a rewrite. **Rejected.** The sentence is already short and names the selector postulate as the source of the surface.
  - Round 3, finding 6 (NOTE): the numeric tokens that differ are labels. **No change.** Confirmed.
  - Round 3, finding 7 (NOTE): the references are correct; the tag secondhand should stay unless the item is checked directly. **No change.** No direct check has been made, so the tag stays.
  - Round 3, finding 8 (NOTE): the opening question follows the site rule; the body has no rhetorical question. **No change.** Confirmed.
- The page's argument about stationarity (the shape derivative of the regional action of the matter vanishes, the Maxwell term does not) is new mathematical prose, which the reviewer re-derived in outline from the handoff excerpt and found consistent; it could not run the Lean proofs. A second reviewer is therefore due after 2026-12-12 20:48 CST (below).
- The drawing of the regime grid (figure lchem-0) was redrawn with the label Dirac-Maxwell AIM; the reviewer did not see the drawing. After the final round the label of the original drawing in the page source was corrected in the same way (the original is pinned by hash in the figure manifest, whose pin was updated). The reviewer's package elides drawings, and the built pages are byte for byte the same before and after that correction, so the final round's reading of the text stands.
- After the final round the callout sentence was changed to say "symmetric first-order" (finding 1 of round 1, round 2 and round 3), so the page that the final round read differs from the final page by that qualifier and by the label of the original drawing named above. No further round was run (three is the limit); the Gemini recheck below should check the sentence against the Lean definition (Dirac.lean, diracLagrangian) and the lemma (Bridges.lean, lagrangian_zero_of_diracAt).
- **What the reviewer could not check:** it cannot open links or run commands, so it did not follow links, build the page, open the drawings (elided in its package) or run the Lean proofs (it saw statement excerpts); it checks numbers only against the data in the package, which holds the page's own text and no archived calculations. The guard report supplied the mechanical checks (XML, build, links, spelling, joined words).
- **Gemini recheck:** after 2026-12-12 20:48 CST (the realignment added or changed mathematics on this page).
