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

## Realignment (2026-12-11)

The 1.11.0 realignment tells every page of the site in the same four steps: the calculation supplies the fields; the action gives balance laws that hold for every region and does not choose the regions; the selector postulate (the electron number density J0 in the rest frame of the nuclei) fixes the atoms; the atomic properties, closure and L(Omega) among them, are reported as computed. This section records what changed on this page after the verdict above. That verdict applies to the earlier text.

- **Changes:** The lede is rewritten: the selector fixed the atoms, the potential energy of an atom is an atomic property (the last of the four steps), and its surface terms cancel between neighboring basins; it no longer says that the action moves beyond Born-Oppenheimer.
- "QTAIM IQA" is renamed "AIM IQA" throughout, including the subscripts of V and E in the equations; the title suffix and the footer name AIM. The list of chapters is "Sections of this page"; the heading of section 2 and its opening sentence (questions) and one exclamation became statements, and the quotation marks around the term IQA were removed; the first sentence of section 3 says that the basins are those of the selector.
- **Notation (maintainer, 2026-12-11: accepted the upright integrated Lagrangian, as AGENTS.md has it):** the integrated Lagrangian L is set upright (mathvariant normal) in L_phi[phi; Omega] and in L_BO; the calligraphic script L of the densities is unchanged; no equation changed; nothing else on the page changed.
- **sha256:** before this realignment `edd73b56731572254d27d5fb6e3a8d503c74d802cfa10d8171e047e5e8dc84f3`; after `3124c401bc36596f6e0704312010581ee529be800e4b94657a04f4dfc4f26477`.
- Self-checks before submission: the preview build reports 0 problems; no pinned drawing was edited; American spelling (an en_US and en_GB dictionary comparison and a stem search); no "wall"; no quotation; no numeric token differs between the old and the new text.
- Full review: see the next section. The page's status is left for the merge.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Reviewer:** the Wolfram AI (`LLMSynthesize` with model gpt-5-mini through Wolfram AI Access), a model of a different family from the page's author. It reads the inlined text of the package (the new page, the diff, the old page, the earlier record, the register, the Lean statements, the glossary and a guard report of mechanical checks), and its output is not infallible: each finding was judged and is listed below with its disposition.
- **Rounds:** 2. **Final verdict:** PASS (no blocking finding). **sha256 of the page the final round read:** `5c9533f43204ad722fd3fd5211a5bc1d89984cb0f1f0d9436ef66767952da02f`.
- **Findings and dispositions:**
  - Round 1, finding 1 (BLOCKING): the sentence "everywhere else on this site and on every subsequent molecule, "IQA" refers directly to AIM IQA" keeps quotation marks around the term IQA, against the rule of no quotations. **Applied.** The marks named a term, not a quotation of a person, but the plain form reads as well; they were removed here and in the label of the same callout.
  - Round 1, finding 2 (NOTE): the new first sentence (the selector fixed the atoms; zero-flux basins; kinetic energies) agrees with the register and the Lean statements; "fixed the atoms" might be misread as a derivation (stylistic). **No change.** The same paragraph says the selector, not the action, fixes the atoms; confirmed.
  - Round 1, finding 3 (NOTE): the equations are unchanged apart from the renaming of the subscripts from QTAIM to AIM; it re-derived the elimination of phi, the divergence-equivalent family and the bridge identity. **No change.** Confirms the unchanged mathematics.
  - Round 1, finding 4 (NOTE): numeric tokens are identical; the benchmark values could not be checked without the archived data. **No change.** Agrees with the mechanical comparison; the values are unchanged.
  - Round 1, finding 5 (NOTE): the references (Blanco and others 2005, 2006, 2007; Bader; Bader and Beddall; Kato; Kolos and Wolniewicz; in het Panhuis and others) are correct from its knowledge. **No change.** No error found.
  - Round 1, finding 6 (NOTE): the claims about the selector, the action and the determination theorem are correctly stated. **No change.** Confirms the lede.
  - Round 1, finding 7 (NOTE): the renaming to AIM follows the naming standard. **No change.** Confirmed.
  - Round 2, finding 1 (NOTE): in the plain-text view the prefactor of the field-energy integral reads "18π"; it proposed writing "(1/(8π))". **Rejected.** An artifact of the package's text view, which flattens the fraction; the page's MathML uses a fraction, as the reviewer noted, and is unchanged.
  - Round 2, finding 2 (NOTE): the lede states that the selector, not the action, fixes the atoms, and matches the register and the Lean determination theorem. **No change.** Confirmed.
  - Round 2, finding 3 (NOTE): the same "18π" reading in the bridge theorem; the renaming left the algebra unchanged. **Rejected.** As for finding 1.
  - Round 2, finding 4 (NOTE): numeric tokens are identical. **No change.** Confirmed.
  - Round 2, finding 5 (NOTE): the references are correct. **No change.** Confirmed.
  - Round 2, finding 6 (NOTE): the naming (AIM for the method, the callout about IQA) follows the standard; the quotation marks are gone. **No change.** Confirms round 1's fix.
- The reviewer could not run the library or the benchmarks; the statement that libqtaim 1.5.0 failed total-energy closure is the page's own caveat and was not checked.
- **What the reviewer could not check:** it cannot open links or run commands, so it did not follow links, build the page, open the drawings (elided in its package) or run the Lean proofs (it saw statement excerpts); it checks numbers only against the data in the package, which holds the page's own text and no archived calculations. The guard report supplied the mechanical checks (XML, build, links, spelling, joined words).

## Focused read of the edits of 2026-12-11: Wolfram AI, gpt-5.4

- **Why:** On 2026-12-11 the maintainer accepted two edits before the merge: the integrated Lagrangian is set upright, as AGENTS.md has it (CONVENTIONS.md on the development branch now says "upright (roman)"), and the variations essay has a plainer title and plainer headings. One read of the Wolfram AI covered the edits of the three pages that they touch (iqa-model, conventions and essay-variations-first).
- **Reviewer and model:** the Wolfram AI (`LLMSynthesize`, through the review server), model gpt-5.4; the run needed no fallback to gpt-5-mini.
- **Package:** the markup differences of the three pages against the committed versions, the pages after the edit (iqa-model and conventions as markup with the drawings elided, the essay as text), the entry of the essay in site.json, the notation rule of AGENTS.md and of CONVENTIONS.md, the register and the glossary; no earlier review record and no person's name, e-mail address or path under a home directory (checked by a search before the submission).
- **The edit of this page, as the reviewer was told:**
  - The integrated Lagrangian L is upright (mathvariant normal) in L_phi[phi; Omega] and L_BO; the calligraphic script L is unchanged.
- **Reads:** 1. **Final verdict:** PASS (no blocking finding). **sha256 of the page the read saw:** `3124c401bc36596f6e0704312010581ee529be800e4b94657a04f4dfc4f26477`.
- **Findings and dispositions:**
  - None for this page (the two NOTEs of the read concern the variations essay; see its record).
- **What the reviewer checked and found correct:** that both changed L stand for integrated Lagrangians (the first is the volume integral of the electrostatic density, the second the integral of the Born-Oppenheimer density), that no italic L for an integrated Lagrangian remains on the page, that the calligraphic script L is unchanged, that no bold attribute was added, and that the diff shows only the two attributes.
- **What the reviewer could not check:** it cannot open links or run commands, so it did not build the page, follow links or open the drawings (elided in its package); it could not open site.json itself and read the entry in the package instead; it checks hashes only against the file of the package.
