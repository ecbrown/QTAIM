# Independent review: “What Does a Zero-Flux Surface Say About Particle Transport?”

- **Verdict:** passed for the source snapshot below.
- **Reviewed source:** `site/articles/qa-q071-q088-moving-zero-flux.html`
- **SHA-256:** `731c689105cb2448fcb62d1087e7639f6bd513d1b3eff222f239c93f78a9bf46` (11,407 bytes)
- **Date:** 7 December 2026.
- **Scope:** independent derivation of the displayed hydrogenic example and moving-boundary balance; review of the stated spatial/transport distinctions, linked claims, source XML, MathML arities, and local links. No model output is introduced by this page.

## Independent checks

For the normalized hydrogenic state

\[
\psi_{2p,+1}=\frac{r e^{-r/2}\sin\theta}{8\sqrt{\pi}}e^{i\phi},
\]

direct integration gives unit norm. Its density is
\(\rho=r^2e^{-r}\sin^2\theta/(64\pi)\), and in atomic units its Schrödinger number current is
\(\mathbf j=\operatorname{Im}(\psi^*\nabla\psi)=\rho\,\mathbf e_\phi/(r\sin\theta)\). Thus every regular meridional half-plane has
\(\nabla\rho\cdot\mathbf e_\phi=0\), while its current with the stated orientation is

\[
\int_0^\infty\!dr\int_0^\pi\!d\theta\;r\,\mathbf j\cdot\mathbf e_\phi
=\frac{1}{64\pi}\left(\int_0^\infty r^2e^{-r}\,dr\right)
\left(\int_0^\pi\sin\theta\,d\theta\right)
=\frac{1}{16\pi}.
\]

The normalization, density, current orientation, half-plane area element and integrated flux are correct. The compensating currents on the two faces of a wedge are consistent with the stationary continuity equation. The Bohmian velocity is \(\mathbf j/\rho=\mathbf e_\phi/(r\sin\theta)\); away from the nodal axis its integral curves keep \(r,\theta\) fixed and cross a fixed meridional half-plane once per revolution. The stated many-electron marginal caveat is appropriate.

Applying Reynolds transport to \(\partial_t\rho+\nabla\cdot\mathbf j=0\) gives, with outward normal \(\mathbf n\) and boundary velocity \(\mathbf v_S\),
\[
\frac{d}{dt}\int_{\Omega(t)}\rho\,dV
=-\oint_{\partial\Omega(t)}(\mathbf j-\rho\mathbf v_S)\cdot\mathbf n\,dS.
\]
The sign convention and the interpretation as current relative to the boundary are correct. A density-gradient normal condition constrains the instantaneous spatial surface orientation; it does not make this relative current vanish or make a one-electron trajectory tangent to that surface. The distinctions between the spatial selector, spacetime critical points, and an event horizon are correctly stated.

The Dirac-action paragraph is consistent with the scope of the linked reviewed result: static scalar potential in the nuclear frame, its specified component-gradient action representative and variation class, and \(\Gamma_e=J_e^0=\psi^\dagger\psi\). It does not infer a current-flux condition. The spacetime-study link resolves, as does the `component-gradient` fragment in the Dirac-study link.

The fragment parses with `xml.etree.ElementTree`; the checked MathML operator arities are valid; no raw backticks, exclamation marks, `mathvariant="bold"`, or builder-forbidden wall terms occur. Both relative links resolve to existing article sources.

## Review-scope note

The linked `research-spacetime-cp-tests` review record scopes its passed verdict to HTML hash
`40a8757a4726d8761c1529ad029d655fb0c9aaaa6ddc11d93b19f242b009a869` and expressly excludes later section 8 wording and subsequent inertia implementation. This review relies only on its earlier reviewed molecular examples for the sentence pointing readers to that study; it does not extend or renew that study's review. No review status or manifest entry was changed here.

## Realignment (2026-12-11)

- **Page:** `site/articles/qa-q071-q088-moving-zero-flux.html`, sha256 `94a43f6c18b6cf73c6591d8bfd7164cef872ee3ee31a75dd0c4cbfa5c732f0f2`. Before this realignment (commit 56981f8): `731c689105cb2448fcb62d1087e7639f6bd513d1b3eff222f239c93f78a9bf46`.
- **Verdict:** full review done by the Wolfram AI on 2026-12-11, final verdict PASS (see below); second read (see below): PASS; Codex full review (see below): CHANGES REQUIRED. The verdict above holds for the text before the realignment only.
- **Class:** content and framing. The opening was rewritten and framing was added. The page therefore needs a full review and does not qualify for the quick diff check that is reserved for changes of names, terms, spellings or links only.
- **Reviewer:** the Wolfram AI (model gpt-5-mini through Wolfram AI Access, `LLMSynthesize`), approved by the maintainer on 2026-12-11 in place of the Codex review that the usage limit blocked (every `codex exec` run stopped at once with "You've hit your usage limit" until 2026-12-16). It is a different model family from the author and it is not infallible; each of its findings was judged, as listed below.
- **What changed:** The lede opens with a neutral question (is the particle current tangent to a surface on which the density gradient is tangent?). 'QTAIM' is replaced by the theory of atoms in molecules or by 'interatomic surface'. Section 1 (retitled 'The Flux That Is Set to Zero') names the density as the selector field, the interatomic surface as the boundary between two basins, and says why the density-gradient flux vanishes on it. Section 3 says that the moving-boundary balance holds for every moving region, an atom or not, and does not choose the region. Section 4 no longer says that the action 'selects' the pointwise condition: it is the natural boundary condition of one action representative and variation class, every surface made of gradient lines of Gamma_e satisfies it, the first-order Dirac action selects no surface (its density vanishes on every solution, proved in Lean), and for the full Dirac-Maxwell action the Maxwell field density (E^2 - B^2)/8 pi in Gaussian units remains, so that where E^2 > B^2 everywhere on a closed surface the regional action is not stationary under normal displacements of the surface (derived in the project's notes, not yet proved in Lean). The atoms come from the selector postulate and the determination theorem (glossary link).
- **Numbers:** compared token by token with commit 56981f8. Digit tokens added: 0 x1, 2 x4, 8 x1. Removed: none. The added tokens are the superscript 0 of J0, the exponents 2 of E^2 and B^2 (four tokens) and the factor 8 of 8 pi in the Maxwell field density; none was removed. The page has no SVG, table or script block. Everything else, including every value from a computation, is unchanged.
- **Data:** The page is exact algebra for the hydrogenic 2p state; no data file is involved.
- **Checks made by the author, not an independent review:** the file parses with `xml.etree.ElementTree` inside the builder's wrapper, with no bold `mathvariant`, exclamation mark or backtick; the preview build reports 0 problems; spelling, the word "wall" and the use of "QTAIM" were scanned, and the page was compared with commit 56981f8 for words, digits or punctuation that a lost trailing space of an edit would have joined to the next word or to an inline tag (none found; the matches left are superscripts and file names, and, where a footer still has two adjacent spans, the same spans as in the baseline). Claims about the register, the Lean files and the notes were compared with lean/POSTULATES.md, lean/QtaimProofs/SelectorDetermination.lean, lean/QtaimProofs/Bridges.lean and HANDOFF.md Part 11: Selector postulate (E9), determination theorem (SelectorDetermination.lean), vanishing of the first-order Dirac density (Bridges.lean), glossary anchor #determination.
- **Not done:** the reviewer cannot open links or run commands, and it checks numbers only against the data in the package; see the full review below for what that left unchecked.
- **Status:** left to the coordinator, who owns site.json. The final round of the Wolfram AI review passed with no blocking finding; the focused second read of the flagged items passed (see below). The Codex full review (see below): CHANGES REQUIRED. The numbers of the page are those of the earlier reviewed text; the realignment adds none.

### Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 2. **Final verdict:** PASS, no blocking finding.
- **What the final round read:** `new.html` (the page source; sha256 `8b25979fd65f2732f7b2431457408c5c551fbc80f47348bdb825006ad798f099`) and `new.rendered.txt` (the text edition; sha256 `9877e32ef40ea5b66eed4a5f5dc708b67033a2f4594ef40f7d2f33d7740e271b`), with the word diff against commit 56981f8.
- **Committed page:** sha256 `94a43f6c18b6cf73c6591d8bfd7164cef872ee3ee31a75dd0c4cbfa5c732f0f2`. The final round read the page before the wording about proof status was changed (next entry); the rest of the page is the page the final round read. After that the page was changed again, in answer to the Codex review (below).
- **Wording about proof status (2026-12-11, after the final round):** under the rule that 'proved in Lean' is said only of the 18 headline statements (1 to 14 approved; 15, 17 and 18 recorded as approved; 16 approved by the maintainer, its record to follow), section 4 no longer says that the vanishing of the first-order Dirac density is proved in Lean. It says that Lean checks the proof of the vanishing (`Bridge.lagrangian_zero_of_diracAt`, a supporting statement, not an approved headline), and it cites the approved headline statement `Action.regional_action_derivative_of_vanishing` (where the density vanishes on a compact set that contains the regions, the motion of a region contributes no term to the variation of the regional action). No claim, number or equation changed; the join check was run on the result, and its only flags are the dotted Lean names. The second read (below) covers this wording.
- **Round 1** (verdict FAIL; one finding called blocking, three minor):
  1. Blocking, section 4: the page states only the matter half of the pair 'stationary for every surface (matter), for none (full Dirac-Maxwell)'. Applied in my own wording: the section now says that the first-order Dirac action selects no surface because its density vanishes on every solution, which is proved in Lean, and that for the full Dirac-Maxwell action the Maxwell field density (E^2 - B^2)/8 pi remains, so that where E^2 > B^2 everywhere on a closed surface the regional action is not stationary under normal displacements of that surface, a claim derived in the project's notes and not yet proved in Lean. The reviewer's replacement paragraph was not used: it calls the full-action argument 'a reviewed physical argument', which it is not (the notes are unreviewed), and it says 'where E^2 > B^2 over regions of positive volume', whereas the argument needs E^2 > B^2 everywhere on the surface.
  2. Minor, section 1: 'rho is its nonrelativistic case' should read 'nonrelativistic limit'. Rejected: 'case' is deliberate. The page 'boundary laws' states that the limit of large c of the J0 basins is expected, not established; 'case' says only that a nonrelativistic calculation uses rho as its selector field.
  3. Minor, section 4: the fragment '#component-gradient' of the link to the Dirac surface study cannot be verified. Rejected as a false finding: the anchor exists (id="component-gradient" in research-dirac-surfaces.html), and the link is unchanged from commit 56981f8; the reviewer had no copy of that page.
  4. Minor, section 4: the sentence 'This is a result for that action representative and variation class' does not cite its source. Applied in part: the vanishing of the first-order Dirac density now carries 'which is proved in Lean'. The reviewer's wording was rejected because it attributes the component-gradient condition to Lean; that condition is the reviewed derivation of the Dirac surface study, which the section links.
- **Round 2** (verdict PASS; no findings):
  1. No finding. The reviewer confirmed the Lean theorem for the first-order Dirac matter density, the glossary anchor and the slugs against the inlined files, and re-derived the hydrogenic example.
- **What the reviewer could not check:** It cannot open links or run commands, and it checks numbers only against the data in the package. The numbers of this page are the algebra of its hydrogenic example, which follows from the displayed formulas, and the realignment adds none, so it could confirm only that no number changed; it recomputed no value beyond that example. It could not confirm the fragment '#component-gradient' of the link to the Dirac surface study, because that page is not in the package; the author checked that the id exists in that page and that the link is unchanged from the baseline. It read the Lean statements as inlined text and did not run them.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items:** verdict PASS. One read (a first submission returned a service error and no review text, and is not counted); nothing changed after it, so no re-run was needed.
  - **Flagged items (from the former Gemini recheck note):** The realignment added statements about the regional action to this page (that the first-order Dirac action selects no surface, and that the full Dirac-Maxwell action is not stationary where E^2 > B^2 on the surface, with the field density); the recheck covers these, and the wording about proof status.
  - **What the last read took:** `new.html` (the page source, figure blocks replaced by a placeholder where the page has figures; sha256 `af2b2f148909d52e83237187658bf41fcf5d4fb389083e094b68898b55d9579c`) and `new.rendered.txt` (the text edition; sha256 `d01cd3a0904902997181a018e83306d84839fd31713bf0f8e1ef0906d74d26b1`). The page the last read took was the committed page at that time; it was changed afterwards, in answer to the Codex review (below).
  - **Findings of the last read (second1; verdict PASS):**
    None.
  - **What the reader could not check:** It did not open links, run proofs or commands in Lean, or inspect pages that are not in the package (for example the linked page on the Dirac surfaces). It did not re-derive the shape-derivative claim for the full Dirac-Maxwell action independently, beyond verifying that the notes contain the derivation (unreviewed) and that it is not among the Lean statements of the package.

### Full review (2026-12-11): Codex gpt-6-astra ultra

- **Runs:** 2. **Final verdict:** CHANGES REQUIRED. The blocking finding and one minor finding of the second run were applied; the third was rejected for the reason given. The changed page was not reviewed again.
- **What the last run read:** `page/new.html` (the page source; sha256 `6cdd632c271d1728dc7dbc6441d41c9b69efc0aa5ff41316cb205f6853e63add`) with the word diff against commit 56981f8, the review record of the page with the outcomes of later reviews removed, the Lean tree, the notes (HANDOFF.md, STATE.md, AGENTS.md) and the pages linked from this page, as of dev-1.11.0. The committed page has sha256 `94a43f6c18b6cf73c6591d8bfd7164cef872ee3ee31a75dd0c4cbfa5c732f0f2`. The page was changed after the last run: section 3 and section 2 were corrected (findings 1 and 3 of the second run); the corrections were not reviewed again.
- **Run 1 (first run)** (verdict CHANGES REQUIRED; 3 blocking, 1 minor):
  1. Blocking: 'The first-order Dirac action selects no surface': vanishing of the on-shell density establishes independence from pure region displacements at fixed fields; it does not remove the boundary terms of field variations. Applied: the sentence now says that varying the region alone selects no surface and that this does not remove the boundary terms of field variations (the page's last sentence of the paragraph already refers to the Dirac surface study for phase variation); the Lean statement is described as concluding that the regional integral vanishes.
  2. Blocking: 'The approved headline statement ... shows that where the density vanishes on a compact set ...': the hypotheses of the theorem are omitted and the declaration is the subject of the sentence. Applied: the theorem is introduced by a description in words with the declaration in parentheses, and its hypotheses (continuously differentiable fields and variation, continuous potentials, linear field variation, measurable regions in a common compact set that vary continuously in measure) and its conclusion are stated.
  3. Blocking: The Maxwell statement needs its variation class (fixed solution fields, unrestricted displacements; sign-changing displacements can have zero first variation). Applied, with the grouping (E^2 - B^2)/(8 pi).
  4. Minor: The opening question in the first paragraph is a second question next to the heading. Rejected. The heading is the page's title, which on this site is a question by convention; the lede question is the opening that the writing rules require to be a neutral question, and every page of this set has both. No other rhetorical question was found.
- **Run 2 (re-run after the changes)** (verdict CHANGES REQUIRED; 1 blocking, 2 minor):
  1. Blocking, section 3, 'selects the surface orientation on each time slice': the condition constrains the orientation of the surface (at a point where the gradient is not zero a whole circle of unit normals is perpendicular to it) and does not select it. Applied: 'constrains'.
  2. Minor, heading: the title and the lede are two opening questions, and the first rejection invokes a convention. Rejected again. The writing rules in AGENTS.md say that openings are neutral questions, and every page of this set has a question as title and a question as lede; the lede is the opening. If the maintainer wants a single question per page, the nine titles would change (the proposed title here would be 'Zero-flux surfaces and particle transport'). Reported to the coordinator as a style question.
  3. Minor, section 2, 'its trajectories circle the nucleus': they circle the nodal axis at fixed cylindrical radius and height. Applied.
  4. The run confirmed that the first three changes of the first run are correct and complete, and held that the fourth (the rejection) is not justified under its instructions.
- **What it re-derived (last run):** Fourteen items: the tangency of a basin boundary and the two non-implications of section 1; the continuity equation; the hydrogenic 2p orbital (normalization 1/(8 sqrt pi) and the eigenvalue equation), its density, its current, the flux through the half-plane (1/(16 pi)) and the Bohmian velocity; the transport theorem and the relative flux; the crossing condition for a trajectory; the component-gradient density and its boundary term; the vanishing of the first-order density; the headline on the absence of a displacement term; the Maxwell field density and the shape derivative; the determination theorem; the spacetime critical point and the horizon definitions.
- **Numbers (last run):** Normalization, density coefficient, current, surface element and both flux integrals recomputed (flux 0.0198943678865 against 1/(16 pi) = 0.0198943678865); the transport sign and the shape-derivative sign checked on examples; section 2 is unchanged; the added digits are one zero, four twos and one eight, all in formulas; none was removed.
- **Citations (last run):** The declarations of the bridge theorem (statement 19) and of headline 2 were opened with their definitions; the three internal links and the two anchors resolve; the two linked research pages are recorded as passed; the page has no bibliography.
- **What the reviewer could not check:** A replay of Lean and of its approval checker; the numerical studies of the linked pages; external literature.
