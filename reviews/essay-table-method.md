# Review: essay-table-method (does the table method help with the integrals of QTAIM?)

**Verdict: passed** (2026-12-05), by an independent AI reviewer agent, for `dev-site-essay-table` `bea5854` (research
code rfwb `4206db6`) with the changes of that review applied (reviews/site-essay-table-2026-12-05.md).

## Checked

- Re-derived by the reviewer: the table formula and telescoping identity; the order-m coefficients
  C_j = sum over n > j of (-1)^(n-1-j) p_n^(n-1-j), with C_j = p_(j+1) - C'_(j+1), giving the second-order boundary terms;
  the added total derivative; the two integrations by parts in space; the surface step, the curvature identity
  (the surface divergence of (n.w) n is (n.w) times that of n), the rim and edge terms; the isotropic case and Green's
  second identity; the two kinetic functionals; on a zero-flux-following region the equality of their first variations,
  which Bader's eqs. 5.93 and E5.10 obtain independently; the cusp and far-sphere arguments; the radial table,
  recursion, series and remainder; the hydrogen ball.
- Checked by the author's script `check_identities.wls`, rerun: 40 of 40 (the table to order 8, general first
  variations to order 4, the total derivative, the integrations in space, the surface formula on a ball and a half ball,
  the two functionals, hydrogen, the radial table, and the moving constraint on a plane curve by quadrature).
- Bader 1990 read against the research code's copy: pp. 28-31; pp. 147-148 with eqs. 5.45-5.53; pp. 154-164 with
  eqs. 5.93, E5.6 and E5.8-E5.10; p. 377 with eq. 8.102. Each supports the sentence citing it.
- Numbers: the arithmetic table reproduced by the author's generator byte for byte and recomputed with the reviewer's
  own high-precision reference from the program's binary64 values.
- Mechanics: the page parses; the two figures recompile byte for byte and were read; the build has no problems; the
  page was read as rendered by headless Chrome.

## Not checked

The surface divergence theorem (standard, stated as such); the bent-beam model's origin; Firefox, Safari, touch.

## Realignment (2026-12-11)

The 1.11.0 realignment tells every page of the site in the same four steps: the calculation supplies the fields; the action gives balance laws that hold for every region and does not choose the regions; the selector postulate (the electron number density J0 in the rest frame of the nuclei) fixes the atoms; the atomic properties, closure and L(Omega) among them, are reported as computed. This section records what changed on this page after the verdict above. That verdict applies to the earlier text.

- **Changes:** Section 4: one sentence added (in space too, adding a divergence to a density changes its surface terms and leaves its equation alone, so the regional value of the action on a fixed region depends on the density used and does not by itself choose the region), and a second sentence sends the reader to the principle of stationary action entry of the glossary for the statement with its hypotheses. Section 6: a sentence at the start of the subsection on zero flux (everything above holds for any region); the sentence defining an atom is reworded (Bader's theory; in this project the atoms are the basins of the gradient flow of the selector); "which defines an atom" became "the condition in Bader's definition of an atom"; "It is made up of" became "The boundary of an atom is made up of". Section 9: one bullet reworded (the surface comes from the gradient flow of the selector).
- AIM replaces QTAIM for the method (title, heading, section 1, section 6, footer), and the first sentence names Bader's theory by its published name, "Bader's quantum theory of atoms in molecules (QTAIM)"; "neighbouring" is respelled; "cannot simply be applied" became "cannot be applied directly"; the first use of "selector" links to the glossary.
- **sha256:** before this realignment `a13c93937b8a5815bcc90315bc8c9e3e6d968fcb2091f38bba5fedf8ed48daa4`; after `156cb33363975c95649ed54634ebfce687038989c6c40508eb84cfdf9c7b14cf`.
- Self-checks before submission: the preview build reports 0 problems; no pinned drawing was edited; American spelling (an en_US and en_GB dictionary comparison and a stem search); no "wall"; no quotation; no numeric token differs between the old and the new text.
- Full review: see the next section. The page's status is left for the merge.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Reviewer:** the Wolfram AI (`LLMSynthesize` with model gpt-5-mini through Wolfram AI Access), a model of a different family from the page's author. It reads the inlined text of the package (the new page, the diff, the old page, the earlier record, the register, the Lean statements, the glossary and a guard report of mechanical checks), and its output is not infallible: each finding was judged and is listed below with its disposition.
- **Rounds:** 2. **Final verdict:** PASS (no blocking finding). **sha256 of the page the final round read:** `469ab60d7af708dfbe9d73a31024906b0807a1d01a1720e0e9197f27fc750128`.
- **Findings and dispositions:**
  - Round 1, finding 1 (NOTE): the first sentence mixes QTAIM with AIM used elsewhere and does not say whether it means Bader's theory or the method in general; it proposed "The atoms in molecules (AIM) approach rests on it". **Applied in part.** The sentence is about Bader's theory, so it keeps his published name and now reads "Bader's quantum theory of atoms in molecules (QTAIM) rests on it"; the proposed wording would drop the reference to the theory.
  - Round 1, finding 2 (NOTE): "The same holds in space for the regional value of the action: it depends on which density is used, so it does not choose the region" is terse and packs two points. **Applied.** The sentence now reads "The same holds in space: adding a divergence to a density changes its surface terms and leaves its equation alone, so the regional value of the action depends on which density is used and does not by itself choose the region."
  - Round 1, finding 3 (NOTE): the section 6 paragraph (any region to which Gauss's theorem applies; Bader's atom; the project's atoms as basins of the selector) agrees with the register and does not say that the action defines the atoms. **No change.** Confirms the wording.
  - Round 1, finding 4 (NOTE): the section 9 bullet ("the surface comes from the gradient flow of the selector, here the electron density") agrees with the glossary; it offered a stylistic variant. **Rejected.** A matter of taste.
  - Round 1, finding 5 (NOTE): the renaming of the title, heading and footer to AIM, and "neighboring", follow the naming standard and American spelling. **No change.** Confirmed.
  - Round 1, finding 6 (NOTE): no blocking finding; the algebra of sections 2, 4, 5 and 6, the numeric tokens and the Bader citation are unchanged and agree with the register. **No change.** Confirmed.
  - Round 1, finding 7 (NOTE): the reference to Bader (1990) is correct (high confidence); the page ranges follow Bader's numbering. **No change.** Confirmed.
  - Round 2, finding 1 (NOTE): the title, heading and footer name AIM, as the naming standard requires. **No change.** Confirmed.
  - Round 2, finding 2 (NOTE): the sentence added to section 4 is a correct, qualified conclusion from the displayed algebra and from the register; it offered a shorter wording. **Rejected.** The page's sentence states the step (a divergence changes the surface terms) that the shorter wording leaves out.
  - Round 2, finding 3 (NOTE): the section 6 paragraph is consistent with the register and the glossary; it offered a longer wording. **Rejected.** No gain in clarity.
  - Round 2, finding 4 (NOTE): the section 9 bullet is consistent with the selector postulate; it offered a stylistic variant. **Rejected.** A matter of taste.
  - Round 2, finding 5 (NOTE): the Bader citation is correct (high confidence for the book, moderate to high for the pages and equations). **No change.** The page numbers were checked against the research copy in the earlier record.
  - Round 2, finding 6 (NOTE): "AIM meets exactly this case" is terse; it proposed "AIM applies directly in this case". **Rejected.** The sentence is the author's wording with only the name changed.
  - Round 2, finding 7 (NOTE): the respellings to American English are correct. **No change.** Confirmed.
  - Round 2, finding 8 (NOTE): no blocking finding: no added sentence contradicts the register or the Lean statements, no equation or number changed. **No change.** Confirmed.
- The reviewer could not run the Wolfram and C programs that the page cites for its algebraic and numerical checks; it relied on the earlier record for them, and the page's equations and numbers are unchanged.
- **What the reviewer could not check:** it cannot open links or run commands, so it did not follow links, build the page, open the drawings (elided in its package) or run the Lean proofs (it saw statement excerpts); it checks numbers only against the data in the package, which holds the page's own text and no archived calculations. The guard report supplied the mechanical checks (XML, build, links, spelling, joined words).

## Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items

- **Why:** the maintainer decided on 2026-12-11 that no review waits for another reviewer; the items below were flagged as carrying new or changed mathematics, a statement of the determination theorem, or a statement about a Lean result, and are read once more by the Wolfram AI (`LLMSynthesize` with model gpt-5-mini, through the review server).
- **How:** the page's full-review prompt, with a focus section that names the flagged items, and the Lean sources (`SelectorDetermination.lean`, `BasinIntFlow.lean`, `BasinsPartition.lean`) verbatim in the package, so that the reviewer checks the page against the Lean text itself and not against a summary.
- **Flagged items:**
  - Section 4, the last sentence: adding a divergence to a density changes its surface terms and leaves its equation alone, so the regional value of the action depends on which density is used and does not by itself choose the region (against the displayed algebra, Gauss's theorem, the Lean statement exists_const_regional_value and the glossary).
  - Section 6, the paragraph on Bader's definition of an atom and the project's (the basins of the gradient flow of the selector), and the bullet of section 9 on the surface.
- **Reads:** 2. **Final verdict:** read 1 CHANGES REQUIRED (one blocking finding, applied); read 2 PASS (no blocking finding). **sha256 of the page the final read saw:** `156cb33363975c95649ed54634ebfce687038989c6c40508eb84cfdf9c7b14cf`.
- **Findings and dispositions:**
  - Read 1, finding 1 (BLOCKING): the section 4 sentence omits the hypotheses under which exists_const_regional_value holds (a fixed region of finite positive volume, an integrable density, a constant that in positive dimension is a divergence) and reads as an unqualified statement that could be taken for a general impossibility theorem; it proposed a longer sentence that lists them. **Applied in part.** The sentence now says "the regional value of the action on a fixed region depends on which density is used and does not by itself choose the region", and a sentence after it sends the reader to the principle of stationary action entry of the glossary, which states the result with its hypotheses and says that no general impossibility theorem is claimed. The hypotheses are not repeated in the essay, so that they cannot drift from the glossary.
  - Read 1, finding 2 (NOTE): the section 6 paragraph states Bader's definition (a zero-flux surface) and the project's (the basins of the gradient flow of the selector) correctly and does not imply that the action defines the atoms; it offered a stylistic rewrite. **Rejected.** A matter of taste.
  - Read 1, finding 3 (NOTE): the section 9 bullet is consistent with the glossary; it offered an addition on the selector postulate. **Rejected.** The bullet is about what the table method does; section 6 says what the atoms are in this project.
  - Read 1, finding 4 (NOTE): it re-derived the one-dimensional identities of section 4 and the space formulas of sections 5 and 6 and found them correct. **No change.** Confirmed.
  - Read 1, finding 5 (NOTE): no numeric token differs. **No change.** Confirmed.
  - Read 1, finding 6 (NOTE): the one reference, Bader (1990), is correct, with the page and equation ranges of the earlier record. **No change.** Confirmed.
  - Read 1, finding 7 (NOTE): the claims about the action, the selector postulate and the determination theorem are consistent with the register provided the hypotheses of the divergence argument are acknowledged (finding 1). **No change.** See finding 1.
  - Read 1, finding 8 (NOTE): the naming standard, the American spelling and the use of QTAIM for Bader's published theory are followed. **No change.** Confirmed.
  - Read 2, finding 1 (NOTE): the section 4 sentence matches the algebra, Gauss's theorem and exists_const_regional_value, with the glossary entry for the hypotheses; it offered a longer wording that lists the hypotheses. **Rejected.** The glossary entry states them; see finding 1 of read 1.
  - Read 2, finding 2 (NOTE): the section 6 paragraph is accurate; it offered a stylistic rewrite. **Rejected.** A matter of taste.
  - Read 2, finding 3 (NOTE): the section 9 bullet is accurate; it offered a stylistic variant. **Rejected.** A matter of taste.
  - Read 2, finding 4 (NOTE): nothing differs from the old page beyond the listed changes, and no numeric token differs. **No change.** Confirmed.
  - Read 2, finding 5 (NOTE): in the text view the label "What to bring" runs into the sentence that follows it. **Rejected.** An artifact of the text view, which drops the tags; in the page source the label and the text are separate elements that the page's style sheet lays out on separate lines, and the text is unchanged from the earlier page.
- The reviewer read the Lean file as text next to the section 4 sentence and found it consistent after the first edit; it could not run the Wolfram and C programs that the page cites for its arithmetic.
- **What the reviewer could not check:** it cannot open links or run commands, so it did not build the page, follow links, open the drawings (elided in its package) or run the Lean proofs; it read the Lean files as text, and it checks numbers only against the data in the package.

## Full review (2026-12-11): Codex gpt-6-astra ultra

- **Reviewer:** Codex (model gpt-6-astra, reasoning effort ultra), run read-only in a scratch copy of the review package. It is a model of a different family from the page's author and from the earlier reviewer of the page. The prompt is the full-review prompt of the page with a section that asks for an independent re-derivation of the mathematics, a check of the proof-status wording against the Lean sources, and a check of every citation; the package holds the page, its diff, the register, the glossary and the Lean files `SelectorDetermination.lean`, `BasinIntFlow.lean`, `BasinsPartition.lean` verbatim.
- **Reads:** 1. **Final verdict:** PASS (no blocking finding). **sha256 of the page the final read saw:** `156cb33363975c95649ed54634ebfce687038989c6c40508eb84cfdf9c7b14cf`.
- **Findings and dispositions:**
  - Read 1, finding 1 (NOTE): the change inventory of the prompt is incomplete: the page also has "Bader's quantum theory ..." for "The quantum theory ...", a second sentence in section 4 that sends the reader to the glossary, a link on the first "selector", "The boundary of an atom is made up" for "It is made up", "cannot be applied directly" for "cannot simply be applied", and three respellings of "neighbouring". **No change.** A remark on the prompt and not on the page; the change description of this record now lists all of them, and the change list of the prompt was completed.
  - Read 1, finding 2 (NOTE): section 6, "their boundaries are such surfaces": correct on the smooth parts of a basin boundary; the determination theorem does not itself establish smoothness; the reviewer finds the wording acceptable because of the surrounding restrictions and offered an optional sentence on the tangency of the gradient. **Rejected.** The reviewer accepts the wording, and the next sentence of the essay says that the boundary of an atom is made up of interatomic surfaces and may include portions infinitely far from the nucleus, with the reference to Bader.
- The reviewer re-derived, independently of the page: the coefficients and the cancellation of the one-dimensional table of section 4 and the boundary coefficients that remain; Gauss's theorem for an added divergence; the constant c = (t minus the regional integral) divided by the volume of exists_const_regional_value and the divergence of the linear field; the Lean hypotheses (Tame, invariance, coverage) and both directions of the proof of the determination theorem; the telescoping identity and the end conditions of sections 2 to 5; the surface and curvature identities and the isotropic Green identity; the kinetic densities and the variation under a moving constraint of section 6; the radial formulas and the hydrogen example of sections 7 and 8. It reproduced all twelve relative errors of the arithmetic table with binary64 arithmetic and a 100-digit reference, and every entry rounds to the printed value.
- The reviewer confirmed Bader (1990) and Schwinger (1951) with high confidence; it could not certify the internal section, page and equation locators of the Bader citation from memory and relies on the earlier record, which documents inspection of the local copy.
- **What the reviewer could not check:** it cannot open links, so it checks citations from its own knowledge and says how sure it is; it ran no Lean checker and no build, so it read the Lean files as text; it checks numbers only against the data in the package.

Change after review (2026-12-12): the link text to the variations essay now gives its new title, "The Calculus of
Variations, from Euler–Lagrange to Open Atoms" (maintainer, 2026-12-11). No other text changed.
