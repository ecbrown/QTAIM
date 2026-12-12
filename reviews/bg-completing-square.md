# Independent Review: `bg-completing-square` ("What does completing the square buy in quantum chemistry?")

- **Reviewer:** an AI reviewer agent (Claude) that did not write the page. This is not a human peer review.
- **Date:** 2026-12-04
- **Page:** `site/articles/bg-completing-square.html` (untracked), sha256 `9f589083632af0b657714414f065cb71ead4acd3fe0249e587ab0c091a59e887`
- **Repository HEAD:** `dc00ecd`; **rfwb commit consulted:** `6af3420`; **library:** `build/libqtaim.so.1.5.0`
- **Verdict:** **passed**

## Derivations re-derived

Square roots and fractions were checked on a re-rendering of the raw MathML that keeps `msqrt` and `mfrac`.

- One variable; matrix completed square; block form and Schur complement P - Q R^-1 Q^T: correct.
- Gaussian integral, determinant form, source term: correct.
- Gaussian product theorem, including p(alpha A^2 + beta B^2) - |alpha A + beta B|^2 = alpha beta |A-B|^2, and the overlap: correct.
- Field-dressed oscillator: sign for q = -1, spectrum, shifted eigenfunctions, mean position, polarizability: correct.
- Dipole split into charge-transfer and atomic-polarization parts: correct.
- Square in phi (cross term and last term): correct. Hubbard-Stratonovich identity, both forms, and the imaginary-contour remark: correct. Displaced mode: correct under the stated commutation conditions.
- Exercises 1-4: correct.

## Numbers

| Quantity | Page | Reviewer (independent) |
|---|---|---|
| 2D Gaussian with source | 5.0627218587 | 5.0627218587 (closed form) |
| product theorem P, prefactor, 1D overlap | -0.1667, 0.1245, 0.1801976555 | same (closed form) |
| oscillator FD E0, E1, mean x | 0.18000, 1.17998, -0.80000 | 0.18000, 1.17998-1.17999 (box 8 to 10), -0.80000 |
| H2 dipole at F = 0.02, 0.05 | 0.13293, 0.33318 | 0.132927, 0.333180 |
| bond point z | 0.02039, 0.05095 | 0.020390, 0.050955 |
| alpha_zz from energies | 6.6447 | 6.64466 |
| N(lower H), F = 0.05 | 1.20959 | 1.20967 (own traced surface, cylindrical quadrature) |

The 8e-5 difference in the last row is of the order of the reported L = 8.2e-5 and sum-rule residual. The H2 table, sum-rule residual and L values match `build/handoff/bg3/p2.json`; the pointwise product-theorem difference 5.6e-17 matches the same file.

## Citations

Bibliographic data checked against Crossref (title, volume, pages, year): Boys, Proc. R. Soc. Lond. A 200, 542 (1950); Hubbard, Phys. Rev. Lett. 3, 77 (1959). The contents of the cited works were not read, which the `[record]` tag reflects; attributions of content to them are not verified by this review. The Bader book was not checked against a primary copy.
Boys and Hubbard were not found in rfwb `spec/` (commit `6af3420`). The meaning of the `[record]` tag is inferred from site usage.

## Markup and guardrails

- The article fragment parses under `xml.etree.ElementTree` inside one wrapper element; each `<math>` and `<svg>` block also parses alone.
- No `!` in visible text, no raw backticks, no `mathvariant="bold"`, no scripts; SVG colours are `#rrggbb` or `none`.
- The opening is a neutral question; no chat or private links. Relative links point to existing or co-submitted slugs.
- Not done: no site build (it removes and rewrites `preview/`), and no visual rendering check of the figures.

## Findings

No required change. The links to `bg-integrating-out` and `bg-calculus-of-variations`, which are not yet passed, do not block a build: `tools/build_site.py` (`check_rel_page`) renders them as unlinked "in review" text until those pages are live.

 Recommended for a Calculus I reader:

- Section 2: define "positive definite" (x^T A x > 0 for every nonzero x; equivalently all eigenvalues positive).
- Section 1: show the one step from the completed square to the quadratic formula, (x + b/2a)^2 = (b^2 - 4ac)/4a^2.
- Section 3: note the substitution giving each one-dimensional factor sqrt(2 pi / lambda_k).

## Realignment (2026-12-11)

- **Status:** full review by the Wolfram AI done on 2026-12-11 (section "Full review (2026-12-11)" below); second read by the Wolfram AI on 2026-12-11, final verdict PASS (section "Full review (2026-12-11)", last entry); full review by Codex (gpt-6-astra, ultra) on 2026-12-11, final verdict CHANGES REQUIRED (section "Full review (2026-12-11): Codex gpt-6-astra ultra"); the changes after Codex run 2 read by the Wolfram AI (gpt-5.4) on 2026-12-11, final verdict PASS (section "Focused read of the changes after Codex run 2 (2026-12-11)").
- **Page after the realignment:** `site/articles/bg-completing-square.html`, sha256 `ee3f4af619320efd6bc779843dbea2be88c239b65df14621dba53538a6ab8b8b`.
- **Class:** framing (the opening question and the lede are rewritten).
- **What changed:** Opening question (h1) rewritten from "What does completing the square buy in quantum chemistry?" to "Where does completing the square enter quantum chemistry?". Lede: center; the Gaussian basis functions of a calculation; the electrostatic potential is eliminated from the action; one sentence that section 6 applies a field to a molecule and reports the properties of its atoms as computed. Section 6: AIM replaces QTAIM and the atoms are stated to be the basins of the density in the field; the closure sentence names the closure (with a glossary link) and says "as computed". American spelling (center, centered, recentered), including three registered figures whose aria-labels were British: the page's original svg elements, their three entries in site/figures/figures.json (sha256, original_aria and label only) and the three shipped svg files in site/figures/bg-completing-square/ changed in that attribute only; the tex sources and tex_sha256 values are unchanged and the build resolves the registry. No equation or number changed. Title suffix and footer: AIM.
- **Self-checks:** The preview build reports 0 problems. A guard script compared the page with its earlier text: svg, script and style blocks and every math block are identical except as listed under What changed; no number was removed and none was added except the reference to section 6; the page parses as XML; there is no exclamation mark, backtick, bold MathML attribute or quotation mark in the visible text; spelling is American; every ../slug/ link resolves to a page registered in site.json and every glossary anchor exists. These checks are the realigning agent's own and are not an independent review.
- **Codex findings received:** none.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 3. **Final verdict:** PASS (no blocking finding remains; round 3 was a confirmation round with a narrowed brief).
- **Page read by the final round:** `site/articles/bg-completing-square.html`, sha256 `ae22e7c85d1681d26fd5926dec86c0bdd5cb1a502d277d71629215c057c0bfba`. The page changed after this round: the later entries of this record and the Codex section list the changes. The committed page has sha256 `ee3f4af619320efd6bc779843dbea2be88c239b65df14621dba53538a6ab8b8b`.
- **What the reviewer saw:** a text rendering of the page with the mathematics as LaTeX, the text diff against the earlier page, this record, the glossary with its anchor ids, a script-resolved list of the page's links, the register of postulates and the rules, the Lean statements where the page cites them, and slim computed data. It saw no HTML, figures or links.
- **What it could not check:** links (resolved by a script instead), figures, numbers that have no data in the package, books such as Bader (1990), and anything that needs running a command. It is a different model family from the other reviewers and is not infallible; every finding below was judged by the realigning agent.
- **Findings and dispositions:**
  - Round 1, finding 1 (blocking): Exercise 3 of section 8 asks for the integral of exp(-x^2 + 4x) dx without limits, but its answer ("-(x-2)^2 + 4, so the integral is sqrt(pi) e^4") is the value over the whole real line; an indefinite integral is not that number (proposed: rewrite the answer with the error function). Applied, with different text. The exercise now has the limits minus infinity and infinity, so that the answer is the Gaussian integral of section 3 completed by the square. This corrects an old exercise whose answer was right for the definite integral but whose statement had no limits; it is a change of mathematics, not of wording, and the exercise's handoff template is now behind the page. The error-function rewrite was not used: the exercise belongs to the sections on completing the square and the Gaussian integral.
  - Round 2, finding 1 (optional): The answer text "-(x-2)^2 + 4, so the integral is sqrt(pi) e^4" could be misread as giving an antiderivative; proposed: say that the exponent completes to that form. The round 2 brief named the change to exercise 3 and asked for a check of the rest of the page; the reviewer again reported re-deriving sections 1 to 8. Applied: the answer now begins "The exponent becomes -(x-2)^2 + 4, so the integral is ...".
  - Round 3: No findings. Round 3 was a confirmation round: the brief asked the reviewer to confirm the corrected exercise and its answer, to say whether anything else on the page is wrong, and to report blocking findings only. The reviewer reported re-deriving sections 1 to 8 including the corrected exercise 3, and tracing the H2 table, the closure and the L values to the data. Nothing to apply. The reviewer could not open the figure files or figures.json; the guard report (which it saw) shows only the three aria-label attributes and the three registry entries changed, and the build resolves the registry. The registry hashes of all five figures of the page were checked against the page by script after the last edit.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items.** It replaces the Gemini recheck that this record named before: the maintainer decided on 2026-12-11 that no review waits for Gemini or Codex. The read was submitted through the review server with the page's notes, the flagged items below, the page, the glossary, the register, the Lean files the page cites and the slim data; it is text only and cannot open links or figures.
  - **Runs:** 1. **Final verdict:** PASS (no finding at all).
  - **Page read by the final run:** `site/articles/bg-completing-square.html`, sha256 `ae22e7c85d1681d26fd5926dec86c0bdd5cb1a502d277d71629215c057c0bfba`. The page changed after this run: the Codex section lists the changes. The committed page has sha256 `ee3f4af619320efd6bc779843dbea2be88c239b65df14621dba53538a6ab8b8b`.
  - **Flagged items:** four items: (1) exercise 3 of section 8 with its limits and its answer; (2) the statements of section 6 that the atoms are the basins of the density in the field and that the closure is as computed, against the glossary and the H2 table, closure and L values in DATA-p2.json; (3) the lede's statements against sections 4 to 7; (4) a second pass over the unchanged mathematics of sections 1 to 5 and 7.
  - **Findings and dispositions:**
    - Run 1: No findings. All four items were found correct. The reviewer re-derived the definite integral of exercise 3 (the value sqrt(pi) e^4), traced the closure and the two L values of the H2 table to DATA-p2.json, mapped each statement of the lede to its section, and found no error in the unchanged algebra. Nothing to apply.
  - **What it could not check:** the figures and their SVG files; the books (Bader 1990, Boys 1950, Hubbard 1959); a recomputation of the numbers (it cannot run scripts); links beyond the resolved list.

## Full review (2026-12-11): Codex gpt-6-astra ultra

- **Reviewer and route:** Codex, model gpt-6-astra, reasoning effort ultra, run read-only on a scratch copy of the full package through the maintainers' submit script. The prompt is the page's full-review prompt: an independent re-derivation of the mathematics, the numbers against the data, the citations, the message and the writing rules. It told the reviewer to form its own findings before it read the earlier reviews (the Wolfram AI full review and second read recorded above) and to say whether it agrees with each rejected or partly applied finding.
- **Runs:** 2, and a third that did not start (usage limit). **Final verdict:** CHANGES REQUIRED (both blocking findings of run 2 are applied (regularization of point charges in section 7, and the scope of the imaginary coupling); Codex was run twice; the third run, asked for afterwards, did not start because Codex reported its usage limit (see the last entry), so the changes made after run 2, including the new mathematics and the restored tags, have had no reader).
- **Page read by the final run:** `site/articles/bg-completing-square.html`, sha256 `a06488c69ce4f9fc5768cbf828a31ee4af036ce444a5067d266eeb48b22b9994`. The committed page differs from it in the changes made after run 2, listed below under "Changes to the page made because of this review". The committed page has sha256 `ee3f4af619320efd6bc779843dbea2be88c239b65df14621dba53538a6ab8b8b`.
- **What it reports having checked:** the formulas of sections 1 to 8, including the Schur complement, the electrostatic signs, the Hubbard-Stratonovich identities, the photon displacement and the corrected definite integral, all re-derived; an independent recomputation of the Gaussian sums, the sampled product error and the oscillator results; every molecular table entry, the closure, the atomic L values and the polarizability against the supplied data; all five figure hashes and the TeX hashes against the registry, and the accessibility labels across the article, the registry and the shipped SVGs; the bibliographic metadata of Boys, Hubbard and Bader.
- **What it could not check:** the molecular SCF calculations and basin integrals were not rerun and their convergence not established; the molecular figures were not regenerated; the site was not rendered; the Lean proofs were not compiled; the primary texts were not inspected; the historical preservation of the TeX sources cannot be established without baseline copies (the current hashes match the registry).
- **Findings and dispositions:**
  - Run 1, finding 1 (blocking): Lede: "lowers the value there" requires positive curvature. Applied: a nonzero linear term added to a quadratic of positive curvature moves the center and lowers the minimum.
  - Run 1, finding 2 (blocking): Section 4: "Pointwise difference ... at most" claims a bound between samples; the script measures the largest difference on its grid. Applied: "Largest pointwise difference between the two sides on the sampled grid". The number is unchanged.
  - Run 1, finding 3 (blocking): Section 6: "the basins of the density in the field" follows a definition of the net charge density, and the selector must be the electron number density. Applied: the atoms are the basins of the electron density in the field, the nonrelativistic case of the selector field, with a link.
  - Run 1, finding 4 (blocking): Section 6: the integrated atomic Lagrangian L renders italic, contrary to the notation rule. Applied: upright L.
  - Run 1, finding 5 (blocking): Section 7: the integrations by parts need convergent integrals and vanishing boundary terms; point charges need regularization; the uniform external potential of section 6 cannot be included silently. Applied in part in run 1 (the potentials fall off at large distance, and an applied external potential is kept separate); run 2 found the divergences at point charges unresolved (finding 1 of run 2).
  - Run 1, finding 6 (blocking): Section 7: the all-space identity does not establish that "the local three-dimensional IQA energy of an atom comes from" the field terms. Applied in words of the realigning agent that follow the glossary entry: restricted to a basin the field terms leave a surface term, the IQA energy also needs the kinetic energy and, for the electron-electron terms, the pair density, and the basins come from the selector field. The reviewer's own replacement was not used because it names the pair density as part of the field terms. Run 2 accepted the rewritten passage.
  - Run 1, finding 7 (blocking): Section 7, Hubbard-Stratonovich step 3: the imaginary coupling does not follow for every decoupling of a repulsive interaction, and the imaginary axis is not the only convergent contour. Applied in part in run 1 ("density-density", and the imaginary contour as a convergent choice); run 2 found the claim still too broad (finding 2 of run 2).
  - Run 1, finding 8 (optional): Section 5: "The spectrum is the free one" can be read as a free particle. Applied: "that of the oscillator without the field".
  - Run 1, finding 9 (optional): Section 6: two dipoles appear in the table; the quoted ratio uses the PySCF dipole. Applied.
  - Run 1, finding 10 (optional): The rejection of the error-function answer (limits added to exercise 3 instead) and the shorter "The exponent becomes" were agreed with. Nothing to apply.
  - Run 2, finding 1 (blocking): Section 7: the added decay assumption handles infinity but not the divergences at point charges; removing the self-interaction from the final Coulomb expression alone does not define the preceding field-energy identities. Applied after run 2, in the reviewer's wording: first take smooth localized charge densities for which the integrals converge, and for point particles regularize, establish the identity and remove the self-energy consistently before the point-particle limit.
  - Run 2, finding 2 (blocking): Section 7, Hubbard-Stratonovich step 3: "density-density" does not narrow the claim enough, because a repulsive Hubbard interaction also admits a real coupling in a spin channel; the imaginary coupling follows for the displayed positive density-square representation, and the quadratic part must be continued without complex conjugation. Applied after run 2, as the reviewer proposed: the step now concerns the positive density-square term represented above, gives the imaginary coupling and the weight, and says that the quadratic part, continued analytically as grad phi dot grad phi without complex conjugation, converges for phi = i chi and not for real phi.
  - Run 2, finding 3 (optional): The remaining dispositions of run 1 (the lede, the sampled error, the selector link, upright L, the IQA passage, findings 8 and 9) and of the Wolfram reviews are accepted. Nothing to apply.
  - Run 3 (not run): The third run was started for this page and ended at once with exit code 75: Codex reported its usage limit ("try again at Dec 18th, 2026 10:23 PM"). The package for the run is built and unchanged. Nothing was changed on the page because of it. The run can be repeated after the reset, one command for the page; until then the changes made after run 2 have had no reader.
- **Changes to the page made because of this review:** run 1: the lede, the caption of section 4, the electron density and selector link in section 6, upright L, the hypotheses and the IQA sentence of section 7, the Hubbard-Stratonovich step, the wording of section 5 and the PySCF dipole; after run 2: the regularization of point charges and the rewritten Hubbard-Stratonovich step.

## Focused read of the changes after Codex run 2 (2026-12-11): Wolfram AI Access

- **Why:** the third Codex run could not start (Codex reported its usage limit; it resets on 2026-12-18 at 22:23). On the coordinator's instruction the changes made after Codex run 2 were read instead by the Wolfram AI, through the review server. The Wolfram AI is a different and weaker reader than Codex, and its verdict is not a Codex verdict; the Codex run can still be repeated after the reset.
- **What was read:** the changes made after Codex run 2, as a text diff against the page as that run read it, together with the whole page, this record, the glossary of the development branch, the register, the Lean files the page cites, the slim data and the short passages of Bader (1990) or the library constant where the changes cite them. Text only. The package of the second read was scanned before its submission and carried no name of the maintainer, no email address and no home-directory path; the package of the first read, made before that rule, was built by the same script from the same sources and was not scanned before its submission.
- **Reads:** read 1: model gpt-5-mini, verdict PASS (made before the coordinator moved the reviews to gpt-5.4); read 2: model gpt-5.4, verdict PASS.
- **Final verdict:** PASS (no finding in either read).
- **Page read by the final read:** `site/articles/bg-completing-square.html`, sha256 `ee3f4af619320efd6bc779843dbea2be88c239b65df14621dba53538a6ab8b8b`.
- **Flagged changes:** two changes in section 7: (1) the two sentences on smooth localized charge densities and on the regularization of point particles, in the paragraph that introduces phi_*; (2) the rewritten step 3 of the Hubbard-Stratonovich identity (the positive density-square term, the imaginary coupling, the imaginary-time weight and the analytic continuation of the quadratic part).
- **Findings and dispositions:**
  - Read 1: No findings. All flagged changes were found correct. Nothing to apply.
  - Read 2: No findings. All flagged changes were found correct. Nothing to apply.
- **Changes to the page made because of these reads:** none: neither read asked for a change.
- **What it could not check:** the links beyond the resolved list; figures; the cited books and papers; anything that needs running code or recomputing integrals.
