# Independent Review: `research-ga-graphics-reconstruction` ("Geometric-algebra graphics, relativistic QTAIM questions, a proposed open-atom Mori–Zwanzig model, and inverse QTAIM reconstruction")

- **Page:** `site/articles/research-ga-graphics-reconstruction.html` (`slug: research-ga-graphics-reconstruction`, section: `research`)
- **Independent Reviewer:** `b7b2004c-3d8d-4fb9-bb48-9a33337ab7c3` (`Research Papers Independent Reviewer`)
- **Verdict:** **passed** (2026-12-04 diff check by an AI reviewer agent, at the end of this file; the working `site.json` title and card may stand with status `passed`). The reopening notes and the "changes required" re-review below are history.

> **Review reopened 2026-12-03:** the Mori–Zwanzig section has since been narrowed to a proposal and open derivation, and now distinguishes the fixed-reference population autocorrelation from longitudinal-field response. The prior pass predates these edits and does not review the current wording. The manifest is `awaiting_review`; do not publish a rebuilt version until the revised page receives an independent review.

> **Research update 2026-12-03:** an exploratory finite-basis fixed-reference H₂⁺ population kernel and direct-vs-Volterra autocorrelation comparison now exist. The full surface-current versus `i[H,q]` residual remains 0.170 in the Kubo–Mori-weighted norm, so the boundary-current interpretation is not yet validated. A spectral active-space check also shows that the q autocorrelation approaches the full retained-space result faster than the memory kernel. The article now reports these limits and cites molecular-junction memory-kernel prior art. The prior independent review did not inspect this computation or the updated wording; the manifest remains `awaiting_review`.

> **Research update 2026-12-03:** the draft now also reports a joint finite-basis (q, μ_z) Mori kernel, its q–dipole response reconstruction, and a direct weak-pulse comparison with full retained-space CF4 propagation. These are same-basis consistency checks. The vector kernel, surface-current interpretation, and basis convergence still need independent mathematical and numerical review. The manifest remains `awaiting_review`.

> **Research update 2026-12-03:** a 48-state cutoff for the joint (q, μ_z) projection retains 99.9835% of the full covariance and reproduces the direct response within 6.72×10⁻⁴ relative RMS, while its kernel differs by 49.4% RMS; the 2-state joint covariance is rank-deficient. These are same-basis cutoff diagnostics and make kernel convergence a remaining issue. They have not received independent review; the manifest remains `awaiting_review`.

## 1. Derivations, Hierarchy, & Remediations Verified
1. **Conformal $G_{4,1,0}$ Madelung versor & West Coast STA:** Verified $V(\mathbf{x},t) = \exp(-\frac{1}{2}\ln\rho\,\mathbf{E}_{\mathrm{dil}} + \frac{1}{2}\boldsymbol{\Omega}_{\mathrm{spin}})$, $M\mathbf{e}_o\tilde{M} = \rho(\mathbf{X})P(\mathbf{X})$, $|J|/(\psi^\dagger\psi) = \sqrt{1 - |\mathbf{v}_{\mathrm{Bohm}}|^2/c^2}$, `(I4)` $\langle\psi|\Lambda_+\Theta_{\Omega_A}\Lambda_+|\psi\rangle = \int_{\Omega_A}\psi^\dagger\psi\,dV$, and `(I3)` labelled-convention / local-operator scope on Bär & Strohmaier (2001).
2. **Mori–Zwanzig framework & Four-Tier Inverse Hierarchy:** Framed moving-basin Mori–Zwanzig / `AOC` accurately as a formal projection framework and programmatic target, verified Tiers 0–3 including two-chart Hopf Kramers alignment and generic first-order nodal parity gluing.
3. **Citations & Markup:** Corrected Bär & Strohmaier (2001) to *Differential Geom. Appl.* **15**, 175 (2001) `[read]`, Oriols (2007) to *Phys. Rev. Lett.* **98**, 066803 (2007) `[record]`, Martín Pendás & Francisco (2019) to *J. Chem. Theory Comput.* **15**, 1079 (2019) `[abstract]`, Symons initials (`B. C. B. Symons`), added Hohenberg & Kohn (1964) `[record]` and Harriman (1981) `[record]`, replaced raw backticks with `<code>PGA</code>`, fixed `.tablewrap`, and verified strict `ElementTree` XML validity (`0` errors).

## Re-review 2026-12-04 (AI reviewer agent)

I am an AI reviewer agent (Claude) and did not write the page or the edits. Scope: the uncommitted changes to `site/articles/research-ga-graphics-reconstruction.html` (title, description, lede, contents, section 3, two references) and the script-G convention. Sections 1, 2 and 4 are unchanged by that diff and were not re-derived. This section supersedes the "passed" verdict above for the current wording.

**Verdict: changes required (G1-G5).** Keep the manifest at `awaiting_review`.

### Reviewed text

sha256 of the HTML reviewed: `0fbe3d2bb46a72a3e1643bb95285ed324af299f29f335eb2d93ff51a0255f5d2`.

### Checked

- Section 3 against `CAUSAL_QTAIM_BRIEF_AUDIT.md` and `OPEN_ATOM_MORI_ZWANZIG_HANDOFF.md`: the proposal framing, time-dependent projector, separate FDT assumptions, no delocalization-index or excursion identity, and FFLUX as comparator only, all agree.
- Data: section 3 statements against the saved output `rfwb-open-atom-mori/build/papers/h2p-mori-fixed-basin-2026-12-03/h2p_mori_summary.json` (sha256 `d11564891ffba77dd1846bee84d4971093a26e56b44294082350394e78de1b90`; uncommitted script on `6af3420`) and the run record (`docs/status/handoff-2026-12-03-open-atom-mori.md`). Confirmed: 2-state joint covariance rank-deficient; current/commutator residual 0.818 unweighted and 0.170 weighted; 48 of 63 states, q kernel 35.4% against correlation RMS 8.63e-4; joint reconstruction 1.55e-5; CF4 comparison about 9.3e-7; joint 48-state covariance 99.9835%, response 6.72e-4, kernel 49.4%. (0.818 unweighted taken from the run record). They agree. In the same file the initial kernel value grows from 0.19 (2 states) to 0.51 (48) to 0.77 (63), consistent with the finding below. I reran the script (sha256 `c8013492eb33eff8e4473e7523653ac05363cd7bd76ec73190fdbcc01f180f53`, one thread, 226 s, output outside the repository) with cutoffs 2,4,8,16,32,48,63: every entry at the shared cutoffs 2, 48, 63 and every other common number agrees with the saved summary to 1e-3 relative (values below 1e-8 not compared). The initial kernel over the full ladder is 0.19, 0.20, 0.21, 0.22, 0.31, 0.51, 0.77. This reproduces the same code; it is not an independent implementation or a basis-convergence study.
- Crossref bibliographic records only: Mori, *Prog. Theor. Phys.* 33, 423 (1965) and Dan, Xu, Yan, Shi, *J. Chem. Phys.* 156, 134114 (2022) match. The Dan et al. abstract (the page tags it `[abstract]`) was not reread; the other references were not rechecked.
- The changed `site.json` title and card for this page and the changed essay-section card agree with the new section 3 wording.
- ElementTree parse passes; no `!`, backtick or `mathvariant`; MathML child counts are correct.

### Finding on the mathematics

For a sharp basin the current is not normalizable in the Kubo-Mori product. Derivation: differentiating e^{λH}Ae^{−λH} in λ and integrating over [0, β] gives (i[H,A], B) = −iβ⁻¹⟨[A†,B]⟩; with A = q and B = i[H,q] this is (q̇, q̇) = β⁻¹⟨[q,[H,q]]⟩. For q = Θ − 1/2 and a local potential, [Θ,[H,Θ]] = |∇Θ|², so (q̇, q̇) = β⁻¹∫ρ_β |∇Θ|² d³r, which diverges when the density is nonzero on the surface. (Also noted, there marked unchecked, in `IAS_CONTROL_HANDOFF.md`.) Time-reversal symmetry makes F = q̇ at t = 0, so K(0) = (F,F)/(q,q) is infinite in a complete basis. The page presents the exact-theory kernel and "basis convergence remains open" without saying this.

### Required edits

**G1 (script G, U+1D4A2).** Six occurrences denote the geometric algebra:

| line | now | replace with |
|---|---|---|
| 13 (contents) | `G<sub>4,1,0</sub>` | `𝒢<sub>4,1,0</sub>` |
| 22 (h2) | `<msub><mi>G</mi>` (4,1,0) | `<msub><mi>𝒢</mi>` |
| 23 | `<msub><mi>G</mi>` (4,1,0) | `<msub><mi>𝒢</mi>` |
| 53 | `<msub><mi>G</mi>` (1,3,0) | `<msub><mi>𝒢</mi>` |
| 83 | `<msub><mi>G</mi>` (4,1,0) | `<msub><mi>𝒢</mi>` |
| 83 | `<msub><mi>G</mi>` (1,3,0) | `<msub><mi>𝒢</mi>` |

**G2 (Bär-Strohmaier status).** The changed title, description, lede and card call this a proposed application or a question, while the unchanged contents item 2, section 2 heading and body call it a corollary and say "Consequently ... carry exact regional populations". Choose one status. To match the new framing (recommended, since no independent derivation of the application was reviewed here):
- contents: `and the Bär–Strohmaier corollary` → `and a proposed Bär–Strohmaier application`
- section 2 heading: `and the Bär–Strohmaier corollary` → `and a proposed Bär–Strohmaier application`
- body: `Consequently, the positive-energy Hilbert space` → `We propose the following reading for QTAIM: the positive-energy Hilbert space`
- equally the closing clause: `carry exact regional populations` → `would carry regional populations`

To keep "corollary" instead, restore that status in the lede (`a proposed application of the Bär–Strohmaier unique-continuation result` → `a corollary of the Bär–Strohmaier unique-continuation result`), the description and the card, and have section 2 re-reviewed against that claim.

**G3 (setup and wording, section 3).**
- `At fixed <math><mi>R</mi></math>, define the H₂⁺ basin-population imbalance <code>q = N_A − 1/2</code> from the field-free equilibrium density used for the Kubo–Mori product.` → `At fixed <math><mi>R</mi></math>, define the H₂⁺ basin-population imbalance <code>q = N_A − 1/2</code>, with the basin taken from the same field-free canonical equilibrium density that defines the Kubo–Mori product.`
- `the memory kernel as the equilibrium correlation of the orthogonalized current force` → `the memory kernel as the equilibrium correlation, normalized by that of <code>q</code>, of the orthogonalized current force`
- `An exploratory finite-basis H₂⁺ calculation has evaluated` → `An exploratory, unpublished H₂⁺ calculation (R = 2 bohr, β = 100 per hartree, an 84-function Slater-type basis with 63 retained states) has evaluated`
- `a 48-state model can closely track` → `a model keeping 48 of the 63 states can closely track`

**G4 (divergence).** After `(Mori 1965)</a>.` add: `For a sharp surface this exact-theory expression is singular at zero time: the Kubo–Mori norm of the current is proportional to the integral of ρ|∇Θ|², which diverges when the density is nonzero on the surface. A finite-basis value of the kernel there therefore cannot be expected to converge with basis completeness; a smeared basin of stated width, or a time-integrated quantity, needs to be defined and tested.`

**G5 (uncited references).** Robertson, Kawasaki-Gunton, Symons and Dan et al. are listed but no longer cited in the text.
- `so a projector built from it is time-dependent.` → `so a projector built from it is time-dependent (compare the time-dependent projections of Robertson 1966 and Kawasaki and Gunton 1973).`
- `FFLUX uses machine-learned models trained on QTAIM/QCT atomic energies and multipole moments,` → `FFLUX uses machine-learned models trained on QTAIM/QCT atomic energies and multipole moments (Symons, Bane, and Popelier 2021),`
- After `covariance agreement alone therefore cannot certify a reduced model.` add: `Exact memory kernels for state populations and current have been computed before for molecular junctions (Dan, Xu, Yan, and Shi 2022), so memory in charge transfer is not itself new.`

### Observation (not required by this re-review)

The lede now calls the Bär-Strohmaier use a "proposed application", while the contents and section 2 still call it a "corollary". The authors should make these agree.

## Diff check 2026-12-04 (AI reviewer agent): passed

- Compared with the pre-edit copy (sha256 `0fbe3d2b...`, the text re-reviewed above): the changes are G1 (six script-G symbols), G2 (contents, section 2 heading and body now say proposed application, "would carry"), G3, G4 and G5. No other text changed. The optional lede-count rewording of the first draft of this re-review was not required.
- The Crossref abstract of Dan et al. supports the added sentence (memory kernels for state populations and tunneling current, junction models).
- ElementTree parse and MathML child counts pass; no forbidden tokens.
- `site.json`: the working title matches the page heading and the card matches the revised claims. Both may stand with status `passed`. The manifest was not edited by this reviewer, and `docs/` has to be rebuilt.
- sha256 of the passed HTML: `c889426bf00d6f1be8b191fb2b9758805922b1ea236ec7e2c34975baace384c1`.
- Limits of the pass: sections 1 and 4 and the unchanged mathematics of section 2 rest on the earlier review; the Mori calculation was rerun with the same code, not independently implemented.

## Realignment (2026-12-11)

- **Status:** full review done on 2026-12-11 by the Wolfram AI (section "Full review (2026-12-11)" below); final verdict CHANGES REQUIRED after three rounds (one blocking finding is rejected with a reason, listed in the section; on 2026-12-11 the coordinator ruled that the back-end statement stays and goes to a further read; the second read found it not supported for the Avogadro 2 plugin, and it was narrowed); Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items: PASS (section "Full review (2026-12-11)" below). The realignment was made by Claude (Sonnet 5.5); the reviewer is an AI of a different family, not a human. The page status in `site.json` is left for the coordinator to set at the merge.
- **Earlier status:** This page had status passed before the realignment (verdict at the top of this record). Whether the realigned wording keeps that status is for the full review; the coordinator sets the status at the merge.
- **Page:** `site/articles/research-ga-graphics-reconstruction.html`, sha256 `d5a934dad65153dcdbf6b4de78daebe83c3b87922089666e9368fb47f4640f68`. Before the realignment (commit `56981f8`): `0f61d74e1c08d99bd55f82615149ad7588c19b9db4f91db02b16a4a57c3b4b95`.
- **Class:** framing, because the opening is rewritten as one neutral question that places the page in the argument (the calculation supplies the fields; the action gives balance laws for every region; a selector, the selector postulate, chooses the atoms; the atomic properties follow). It is therefore not eligible for the quick diff check.
- **Changes:**
  - Opening: one neutral question (what geometric-algebra graphics, a relativistic extension, a moving-basin dynamical model and an inverse reconstruction contribute to the theory of atoms in molecules, and which of them are only proposals), then one placement sentence (the calculation supplies the fields; the atoms are the basins of a selector, the selector postulate). The four-item list of the old opening follows unchanged apart from the term below.
  - Terms: QTAIM became AIM or `atoms in molecules` (title, description, heading, opening, contents, sections 2 and 4, table header, footer). The FFLUX sentence now reads `atomic energies and multipole moments from atoms in molecules and quantum chemical topology (QCT)` where it read `QTAIM/QCT atomic energies and multipole moments`.
  - Madelung connection: the term `osmotic` is glossed at first use (`density-gradient (osmotic) part`) and the display label `osmotic slot => Bader grad rho . n = 0`, which stated that the slot implies the zero-flux condition, now reads `density-gradient slot; grad rho . n = 0 on a zero-flux surface`, so the condition is a property of the zero-flux surface and not an implication of the connection. The contents and display titles say `density-gradient/spin connection`.
  - Section 4: the opening question of the section became a statement (`This section asks how much regional AIM subsystem information ... is required`).
  - Spelling `labelled` became `labeled`. Quotation marks around two article titles in the references removed.
- **Numbers:** None added or changed. (Method: the numeric tokens of the visible text, including formulas and figure text, of the base page and the new page were compared.)
- **Self-checks:** Preview build (`python3 tools/build_site.py --preview`) reports 0 problems; the source parses as XML (the build checks it and its list of forbidden terms). No raw backtick or mathvariant added, no exclamation mark added, every contents anchor resolves, and every link into the glossary (`#selector`, `#determination`) resolves. American spelling: none of the usual British forms left (`labelled`, `centre`, `towards`, `normalisation`). The visible text was read word by word against the base commit.
- **Independent review before the pause:** none was run for this page.
- **For the reviewer:**
  - The reworded display label (a representation statement, not a derivation).
  - The Mori-Zwanzig section and the Bar-Strohmaier reading are marked as proposals, as before; nothing in them was changed.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 3. **Final verdict:** CHANGES REQUIRED (one BLOCKING group A finding, rejected as pre-existing and not checkable from the package). The final round read the page with sha256 `15be5667f19fa5406e4e8d873199855d23a3632b527268ff8ee2c7bfdcb9d9d1`.
- **Page after the review:** sha256 `c306e97ca2bc36b760121abdddc4c61e662adbff05e946fc2f621eeeada7f15d` (edits after the final round, and after the second read, are listed below).
- **Reviewer:** an AI reviewer (gpt-5-mini through Wolfram AI Access, `LLMSynthesize`, run with the maintainer's driver `pagereview.wl`), a different model family from the author's and independent of the author. Not a human review. The inlined package: the page as it stood, the page before the realignment, the changes, the record before the realignment, the register of postulates, the determination theorem, the passed glossary, the page-specific sources, and the author's prompt (the message and the writing rules).
- **Could not check:** It cannot open links or run commands. It checks numbers only against the data inlined in the package, so numbers without data in the package (for example values from the archived runs outside this repository) were not checked; it does not see the cited sources, so citations were checked only as far as the model knows them; it does not build the Lean files or the site.
- **Round 1** (page sha256 `d5a934dad65153dcdbf6b4de78daebe83c3b87922089666e9368fb47f4640f68`; verdict CHANGES REQUIRED (two BLOCKING group A findings: one applied, one rejected)):
  - Math check M1 to M11: the commuting Madelung versor and its Maurer-Cartan connection, the Lorentz-factor identity of the Bohm velocity, the compressed projector identity, the Mori equation, the divergence of the Kubo-Mori norm for a sharp surface and the conformal translation were re-derived without error. **Disposition:** No change.
  - A1 (BLOCKING): the proposed reading of the unique-continuation theorem says that four-component zero-flux basins "would carry regional populations with zero Compton smoothing needed for finite Visscher-Dyall Gaussian nuclei"; the reviewer takes it for an unproved claim. **Disposition:** Rejected: the sentence is pre-existing (the realignment changed only "QTAIM" to "AIM" and "labelled" to "labeled"), it is introduced as a proposal ("We propose the following reading ...", "would"), and a regional population is the integral of the density over the basin, which is defined without smoothing; the Compton-scale proposals are stated, with their limits, on the hub page. The reviewer's replacement invents "our computational practice".
  - A2 (BLOCKING): the opening names the selector postulate but not its field and frame. **Disposition:** Applied: the opening now says that the selector postulate takes the electron number density J^0 = psi^dagger psi in the rest frame of the nuclei.
  - A3 (non-blocking): the commuting of the dilation generator with the spin rotors (the reason for the vanishing cross terms of the Baker-Campbell-Hausdorff series) has no reference. **Disposition:** Rejected: pre-existing and unchanged; the page states the commutation as part of the construction.
  - B and C: informational or not checkable here: the use of the theorem as a motivation, the unpublished H2+ run, the library back ends of the graphics, the Lean statements and the DOIs. **Disposition:** No change.
- **Round 2** (page sha256 `3f40f563c4b9d4ad141b07624bb063dabb77815e827a9316f8e84db551664df4`; verdict CHANGES REQUIRED (one BLOCKING group A finding, applied)):
  - Math check M1 to M12: all re-derived; the new opening matches the register. **Disposition:** No change.
  - A1 (BLOCKING): the versor V = exp(-(1/2) ln rho E_dil + (1/2) Omega_spin) contains ln rho, which is undefined at exact nodes (rho = 0); the displayed formula and the statement that the conformal point stays smooth across nodes give no domain. **Disposition:** Applied: the label of the display now says "defined where rho > 0", and the sentence on the conformal point says that the versor itself is not defined at the nodes because it contains ln rho (the conformal point M e_o M~ = rho P(X) is a product with rho and is smooth there).
  - A2 (non-blocking): the same statement about the nodes appears in the translation sentence. **Disposition:** Applied together with A1.
  - A3 (non-blocking): the sentence on FFLUX should avoid the abbreviation QTAIM. **Disposition:** No change: the page has no QTAIM left (the sentence reads "atoms in molecules and quantum chemical topology"); the reviewer notes the wording is acceptable.
  - B1 to B3, C1 to C4: informational or not checkable here (the wording of the unique-continuation statement, the unit of the Compton length, the bibliography, the unpublished H2+ run and the proofs in Lean). **Disposition:** No change.
- **Round 3** (page sha256 `15be5667f19fa5406e4e8d873199855d23a3632b527268ff8ee2c7bfdcb9d9d1`; verdict CHANGES REQUIRED (one BLOCKING group A finding, rejected as pre-existing and not checkable from the package)):
  - Math check M1 to M5 and F1 to F15: all re-derived, including the new domain qualifier (the conformal point rho P(X) is defined at rho = 0 although the versor is not); the reviewer marks the multi-back-end verification as not supported in the package. **Disposition:** No change.
  - A1 (BLOCKING): the sentence on the conformal point and the neutral projective primitives says they are "verified across web SVG/WebGL, LuaLaTeX/TikZ, Wolfram Language 15, glTF, and Avogadro 2 back ends", and the package holds no evidence for the verification. **Disposition:** Rejected as not introduced by the realignment: the statement is pre-existing and unchanged (the reviewer's own account puts it in group B or C: the package holds no render files or scripts), and the realignment did not touch it. It is not checked by this review. The reviewer's replacement would remove the statement without showing a defect in it.
  - A2 (non-blocking): restate the reason why the conformal point is defined at the nodes. **Disposition:** Rejected: the preceding clause of the sentence gives the identity M e_o M~ = rho P(X).
  - A3 (non-blocking): support the statement on finite Gaussian nuclei and Compton smoothing by a citation or mark it as a modelling choice. **Disposition:** Rejected: same as A1 of round 1 (pre-existing; stated as a proposal).
  - B1, B2, C1 to C4: informational or not checkable here: the unique-continuation motivation, the message of the action, the multi-back-end renderings, the unpublished H2+ run, the literature search and the Visscher-Dyall convergence. **Disposition:** No change.
- What remains after the third round: the review of record is CHANGES REQUIRED because of one group A finding that this record rejects (it concerns a pre-existing statement of the page, the verification of the graphics across five back ends, which the package cannot show). The page was not changed for it. On 2026-12-11 the coordinator ruled to leave the statement: it predates this work, and the page passed its earlier review (2026-12-04) with it. No review on record has verified it from the package: the reviewer could not in round 1 (group C) or round 3 (group A, rejected), and the 2026-12-04 review kept in this file does not mention the five back ends. It is an item of the Gemini recheck, to be checked against the evidence in the research code.
- The first round used a text conversion of the page that was complete for this page; no text was lost on it (the page has no less-than sign in its MathML).
- The gemini recheck is requested because round 2 added one mathematical qualifier (the domain of the logarithm in the versor).
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items.** Rounds: 2. Final verdict: PASS. Page sha256 read in the final round: `c306e97ca2bc36b760121abdddc4c61e662adbff05e946fc2f621eeeada7f15d`. Done under the maintainer's decision of 2026-12-11 that no review waits for Gemini or Codex; it replaces the planned Gemini recheck. The reviewer received the page text, the changes, the register, the Lean files, the glossary and the evidence files named in each item; it cannot run commands or open links.
  - Round 1 (page sha256 `15be5667f19fa5406e4e8d873199855d23a3632b527268ff8ee2c7bfdcb9d9d1`; verdict CHANGES REQUIRED (one BLOCKING finding, applied)):
    - F1 (the statement that the primitives are verified across five back ends): NOT CONFIRMED. The evidence is the research tree (commit 5b9c3c4) and tests run on 2026-12-11 on one stored scene (H2+ in a static field). Web SVG/WebGL: the resolver agreement test passes (184 combinations, 1,063,984 coordinates, largest difference 0; invariance under a moved frame 2.5e-14). Wolfram Language 15: the resolver agreement test passes (2,127,968 numbers, 5.6e-16 bohr). glTF: the export check passes (100,356 coordinates, 1.15e-7 bohr, float32 against float64). LuaLaTeX/TikZ: compiled figures of the same scene exist and the back end draws the Python resolver's primitives; there is no separate numeric agreement. Avogadro 2: the plugin's protocol test, which does not run the Avogadro application, passes 13 of 14 checks (the failed check is "bond path: nucleus - BCP - nucleus"; its cause was not investigated), and the checklist of the research tree says that the plugin runs in Avogadro once pixi is installed. So "verified across ... Avogadro 2 back ends" is not supported as worded.
    - F2 (the domain of the versor): CONFIRMED: V contains ln(rho) and needs rho > 0; M e_o M~ = rho P(X) is smooth where rho is, including at nodes.
    - A1 (BLOCKING, from F1): the statement overstates the Avogadro 2 verification. **Disposition:** Applied: the statement now says that the resolved coordinates of the primitives agree, in the research code's agreement tests, between the web SVG/WebGL, Wolfram Language 15 and glTF back ends; that LuaLaTeX/TikZ draws the same resolved primitives; and that an Avogadro 2 plugin exports them, with a protocol test, run without the Avogadro application, that passes all but one of its checks. The reviewer's longer wording was not used: it carries numbers, and the page adds none. This departs from the coordinator's ruling of the same day to leave the statement, because the evidence that the ruling asked for contradicts its Avogadro part.
    - C (the phrase "pedagogical synthesis not found in prior literature searched"): no record of the search is in the package. **Disposition:** Unchanged: pre-existing.
  - Round 2 (page sha256 `c306e97ca2bc36b760121abdddc4c61e662adbff05e946fc2f621eeeada7f15d`; verdict PASS):
    - F1 (the three clauses of the narrowed statement): CONFIRMED, each against the evidence: the agreement tests of the web, Wolfram Language 15 and glTF back ends; the compiled TikZ figures from the same resolver; the Avogadro protocol test without the application (13 of 14 checks).
    - F2 (the domain of the versor): CONFIRMED.
    - B1 (mention the float32 roundoff of the glTF export): the agreement is to about 1.2e-7 bohr, not bit for bit. **Disposition:** Not applied: it would add a tolerance number to the page.
    - B2 (wording of the TikZ clause): informational. **Disposition:** No change.
    - C (the identity M e_o M~ = rho P(X) has no derivation in the package): pre-existing. **Disposition:** No change.
  - Remaining for the maintainer: (1) the failed check "bond path: nucleus - BCP - nucleus" of the Avogadro protocol test on the stored field scene (rfwb/tools/research/avogadro/test/protocol_test.py), whose cause was not investigated; (2) the plugin has not been run inside the Avogadro application; (3) the phrase "pedagogical synthesis not found in prior literature searched" has no search record in the package. The evidence files and the outputs of the runs are in the review package of this page.
