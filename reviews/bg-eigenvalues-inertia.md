# Independent Review: `bg-eigenvalues-inertia` ("Eigenvalues, quadratic forms and Sylvester’s law of inertia")

- **Reviewer:** the Wolfram AI (gpt-5-mini through Wolfram AI Access: a full review, a second read of the numbers and citations and a follow-up read after the Codex review) and Codex (gpt-6-astra, ultra: a full review), models of different families from the page's author (Claude); not a human review. Gemini has not reviewed this version. This record was prepared by the agent that realigned the page.
- **Status:** in-review. Wolfram AI full review (2026-12-11): 1 round(s), final verdict PASS. Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers: PASS. Full review (2026-12-11): Codex gpt-6-astra ultra: CHANGES REQUIRED (1 review); a second Codex review could not run (quota, until 2026-12-18 22:23 CST); follow-up read by the Wolfram AI after the Codex review: PASS.
- **Date prepared:** 2026-12-11
- **Page:** `site/articles/bg-eigenvalues-inertia.html`, sha256 `c96cb7f114691eedce10131d8144a7c45ca7a90be6deb74c6b6f214e5ef79373` (the bytes to be reviewed).
- **Starting version:** the snapshot page at commit `56981f8`, sha256 `9c3e8d3a61c215f4c38662d99aff05320da85ff04b0a64e4c61f16f1340304e0`.
- **Section:** the Mathematical reference section (`site.json` section `background`).

## What the realignment changed

- Section: the page is framed for the Mathematical reference section; the eyebrow, the footer and the section link name it (`../background/`); the title suffix is AIM.
- Opening: the lede begins with a neutral question and then says how the page proceeds.
- Wording: atoms in molecules (AIM) for the method, QTAIM only for the library or Bader's theory by its published name; American English; names for postulates, theorems and requirements; no quotation marks; no surface or boundary called a wall.
- The opening question was already neutral. Section 9 gives the project's message in full (after the Codex review): the calculation supplies the fields, the action gives balance laws for every region and does not choose the regions, the selector postulate and the determination theorem fix the basins, and for nonrelativistic electrons the field is ρ and its basins are Bader's atoms. Section 11 says that this page uses only the critical points of ρ.
- "QTAIM" and a build path in the provenance paragraph are replaced; the molecular graph is defined in the figure caption.
- The earlier review's required changes that need no new result are applied (below).
- After the Codex review: the sentence on the carbon curvature ("reflect the narrowest Gaussian functions used") is replaced by "are those of this Gaussian-basis density, which has no nuclear cusp", because the cause was not supported by the saved data (an unprompted change; Codex listed it as not verified). The anchor of the lower-right C label of the cyclopropane drawing is changed (Codex finding 14): `eig-c3h6.tex` and `eig-c3h6.svg` are recompiled with the repository's figure pipeline, one glyph position differs from the committed file, and the inline block equals the asset.

## Earlier review (2026-12-04, `changes required`; Claude as the reviewer), on the snapshot page sha256 `9c3e8d3a61c2...`.

- R1 ("preserved only by orthogonal changes" is false; "smooth invertible" is too weak). Applied.
- R2 (the hydrogen maximum is not at the proton). Applied: the table label reads "maximum near H" and the text says it lies a small distance from the proton, toward the carbon, without the reviewer's value.
- R3 (the rotated frame is never defined). Applied with the parameters of the generating script (0.7 radian about the direction (1, 2, 3)).
- R4 (the trace step needs Q Qᵀ = I). Applied.
- Recommended and applied: the extreme value theorem remark; the molecular graph defined in the caption. Recommended and not applied: the reason after "Hence Av = λv"; the zero-pivot sentence of section 8; the curved-coordinates sentence with two numbers; the crowded label of the cyclopropane figure (TikZ source).

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 1. **Final verdict:** PASS (round 1).
- **Page read by the final round:** sha256 `09063c6f992a527a5051fed04e2e78ee77570392e6fde8b88ee212d28fb0882e`.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers:** PASS (1 read); page sha256 read `09063c6f992a527a5051fed04e2e78ee77570392e6fde8b88ee212d28fb0882e`. The findings and their dispositions are in the section below.
- **The reviewer could not check:** The bibliographic details of Sylvester (1852), Horn and Johnson (2013) and Bader (1990), chapter 2; a run of p2.py or of PySCF; the TikZ sources of the figures.

### Round 1: PASS (page sha256 `09063c6f992a527a5051fed04e2e78ee77570392e6fde8b88ee212d28fb0882e`)

The reviewer re-derived the spectral theorem steps, the congruence transformation, Sylvester's law of inertia, the completing-the-square argument and the worked example of section 10 by hand, and matched every number of the cyclopropane tables and frames of section 11 (including the finite-difference checks, the ratio of determinants and the crossing along the segment) to p2.json; one minor finding concerned a citation.

- 1 [minor] "J. J. Sylvester, Phil. Mag. 4, 138 (1852) [record]." could not be confirmed from the package; the reviewer proposed to add the title or a DOI. Disposition: Rejected. The tag [record] says that the page rests on the bibliographic record of the paper and not on a reading of it. The reference is in the short form of the page's other entries (journal, volume, page, year), and the reviewer found no error in it; that it could not confirm the entry is a limit of its package, which has no bibliographic service. The title is not needed to find the paper. Checking the citations is the task of the Gemini recheck.

## Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers

- **Why:** the second read of these pages was planned for Gemini, after 2026-12-12 20:48 CST. On 2026-12-11 the maintainer decided that no review waits for Gemini or Codex, so the Wolfram AI made it. It was asked to check only the numbers and the citations, with the data files, the excerpts of the local primary texts that the author read, the text of the drawings and the record inlined.
- **Reads:** 1. **Final verdict:** PASS (read 1).
- **Page read by the final read:** sha256 `09063c6f992a527a5051fed04e2e78ee77570392e6fde8b88ee212d28fb0882e`. The page was not changed after this read.
- **The reviewer could not check:** The three references against the books and the paper themselves (the author checked bibliographic records only, which are not inlined); a run of p2.py or of PySCF.

### Read 1: PASS (page sha256 `09063c6f992a527a5051fed04e2e78ee77570392e6fde8b88ee212d28fb0882e`)

The reviewer checked every number of the cyclopropane tables and frames of section 11 against p2.json (positions, densities, eigenvalues, signatures, copies, the counts of maxima, bond points and ring points, the frames, pivots, traces and determinants, the finite-difference checks, the crossing along the segment, the energy, the basis and the program version) and recomputed the worked example of section 10; three minor findings concerned the three references, which are tagged [record].

- 1 [minor] "J. J. Sylvester, Phil. Mag. 4, 138 (1852) [record]." cannot be confirmed from the package. Disposition: Rejected. The tag [record] says that the page rests on the bibliographic record. The record confirms the entry: J. J. Sylvester, "A demonstration of the theorem that every homogeneous quadratic polynomial is reducible by real orthogonal substitutions to the form of a sum of positive and negative squares", Philosophical Magazine, series 4, volume 4 (issue 23), pages 138–142, August 1852 (Crossref, DOI 10.1080/14786445208647087, which I read for this purpose). The title is not needed to find the paper.
- 2 [minor] "R. A. Horn and C. R. Johnson, Matrix Analysis, 2nd ed. (Cambridge University Press, 2013) [record]." cannot be confirmed from the package. Disposition: Rejected. The copyright page of the second edition reads "second edition first published 2013" (ISBN 978-0-521-83940-2 hardback and 978-0-521-54823-6 paperback); the publisher's product page gives October 2012. The page follows the copyright page. I read both through a web search for this purpose.
- 3 [minor] "R. F. W. Bader, Atoms in Molecules: A Quantum Theory (Oxford University Press, 1990), ch. 2 [record]." cannot be confirmed from the package. Disposition: Rejected. The book is as cited. The local scan of chapter 2 (which I read for this purpose) defines the rank and the signature of a critical point as the page uses them; the page makes no statement in its text that rests on Bader beyond that, and the tag [record] says that no passage is quoted.

## Full review (2026-12-11): Codex gpt-6-astra ultra

- **Why:** the maintainer asked on 2026-12-11 for a full Codex review of every new or changed page. Codex (gpt-6-astra, reasoning effort ultra, sandbox read-only) was given a scratch copy of the review package: the old and the new page, the difference, the record, the rules, the glossary, the earlier reviews, the data, the excerpts of the local primary texts and the text of the drawings. It could compute from the files and, as far as it could, look citations up.
- **Reviews:** 1. **Final verdict:** CHANGES REQUIRED (review 1).
- **Page read by the final review:** sha256 `09063c6f992a527a5051fed04e2e78ee77570392e6fde8b88ee212d28fb0882e`. The findings were applied or answered as listed, so the committed page differs from the bytes this review read. A second Codex review could not run (see below); the follow-up read by the Wolfram AI read the committed bytes.
- **Second review:** A second Codex review could not run: Codex's quota ended on 2026-12-11, and its runs answer that it is available again on 2026-12-18 at 22:23 CST. The maintainer's rule is that no review waits for Codex, so the Wolfram AI made the follow-up read below in its place. Codex has not read the changed page, and no retry was made before that date.
- **The reviewer could not check:** Independent reproduction of the electronic-structure calculation (PySCF unavailable); the raw Cartesian and skew finite differences (only maxima are saved); independent gradient evaluations at every symmetry image, the bond-path integration and the zero-crossing bisection; the attribution of the carbon curvature to the narrowest Gaussian functions (I softened that sentence); the complete theorem text of Horn and Johnson and the body of Bader's chapter; the destination pages and the site manifest; a browser rendering.

### Review 1: CHANGES REQUIRED (page sha256 `09063c6f992a527a5051fed04e2e78ee77570392e6fde8b88ee212d28fb0882e`)

The displayed numerical values agree with the supplied data, and all three bibliographic references check out. Several mathematical statements need qualifications, the zero-pivot argument is incomplete, and 'maximum at C' contradicts the saved coordinates.

- 1 [blocking] Section 6: 'This is not the similarity M^-1 H M unless M is orthogonal'; the necessity is false for singular Hessians (H = diag(1, 0), M = diag(1, 2)). Disposition: applied. Now: congruence multiplies by the transpose of M on the left, similarity by its inverse; the two rules agree when M is orthogonal; in general the eigenvalues of H' differ from those of H.
- 2 [blocking] Section 9: 'With omega < 3 it does not decide'; a degenerate Hessian with eigenvalues of both signs still gives a saddle. Disposition: applied. Now: with omega < 3 the quadratic term need not decide the local type.
- 3 [blocking] Sections 1 and 9: no regularity assumption on f, and the cubic-remainder sentence needs control in every direction. Disposition: applied. Section 1 now assumes continuous second derivatives near the point; the omega = 3 sentence now uses the second-order Taylor remainder, the bound on the eigenvalues for the definite cases and the eigendirections for the saddle.
- 4 [blocking] Section 8: the zero-pivot instruction omits the zero-row case, and the numbered argument does not say it assumes nonzero pivots. Disposition: applied. The argument now begins by supposing every successive pivot is nonzero, and the zero-pivot paragraph distinguishes a zero row (set aside) from reordering or mixing.
- 5 [blocking] Critical-point table: 'maximum at C'; in p2.json the carbon maximum lies 2.4952732e-6 bohr from the nucleus. Disposition: applied. Now 'maximum near C' (I recomputed the displacement from p2.json). The coordinates are unchanged.
- 6 [minor] Section 5: 'For a Hessian the trace is the Laplacian' needs Cartesian coordinates. Disposition: applied. Now 'in Cartesian coordinates'.
- 7 [minor] Section 6: 'Away from a critical point the second sum survives'; a nonzero gradient does not make it nonzero. Disposition: applied. Now: the second sum need not vanish, so the matrix of second derivatives does not in general transform by congruence.
- 8 [minor] Section 11: the inertia changes 'where one of them passes through zero'; touching zero also changes it. Disposition: applied. Now 'reaches zero'.
- 9 [minor] Three sets of axes: M carries lengths, so the skew coordinates are dimensionless and the Hessian entries have different units. Disposition: applied. A sentence gives the units (the columns of M are lengths in bohr).
- 10 [minor] Cylindrical comparison: the two phi-phi entries are given without saying which method gives which. Disposition: applied. Now: 0.02696 by finite differences and 0.06889 from J^T H J, the first minus the second being the second sum (checked in p2.json).
- 11 [minor] Section 11: the charge and spin state of the calculation are implicit. Disposition: applied. Now: the converged neutral singlet solution of restricted Hartree-Fock (the defaults of common.py are charge 0, spin 0).
- 12 [minor] Section 9: only part of the project message is given. Disposition: applied. A paragraph with the full message was added in section 9.
- 13 [minor] The eyebrow, the footer and the navigation place the page in Mathematical reference, whereas the package RULES.md said Benchmarks and worked examples. Disposition: not applied. The section is the maintainer's decision of 2026-12-11; the line of the package RULES.md that put every page in Benchmarks and worked examples was wrong for this page and is corrected for the second review.
- 14 [minor] Cyclopropane drawing: a C-H bond path crosses the lower-right C label. Disposition: applied. The TeX anchor of that node was changed from center to north west, the figure was recompiled (only one glyph position moved) and the inline block and the asset were replaced.

## Follow-up read after the Codex review (2026-12-11): Wolfram AI, gpt-5.4, focused on what changed since Codex read the page

- **Why:** A second Codex review could not run: Codex's quota ended on 2026-12-11, and its runs answer that it is available again on 2026-12-18 at 22:23 CST. The maintainer's rule is that no review waits for Codex, so the Wolfram AI made the follow-up read below in its place. Codex has not read the changed page, and no retry was made before that date. The Wolfram AI was given the text of the page now, the difference from the version that Codex read, the text of Codex's review, this record, the rules and the data of the earlier second read, and was asked to check that each Codex finding was resolved correctly and to review the changed text as new text. It reads inlined text only and runs nothing. The model is gpt-5.4, as the coordinator directed on 2026-12-11; a first submission to gpt-5-mini was superseded when that instruction arrived and is not recorded. The package held no personal name, e-mail address or path under the home directory (placeholders replace them in the scripts and logs).
- **Reads:** 1. **Final verdict:** PASS (read 1).
- **Page read by the final read:** sha256 `c96cb7f114691eedce10131d8144a7c45ca7a90be6deb74c6b6f214e5ef79373`. No edit of the page followed this read.
- **The reviewer could not check:** A rendering of the changed label of the cyclopropane drawing (only the one glyph shift of svg-changes.txt could be seen); the existence of the linked pages; the bibliographic details against the publishers.

### Read 1: PASS (page sha256 `c96cb7f114691eedce10131d8144a7c45ca7a90be6deb74c6b6f214e5ef79373`)

Reviewer's summary: each Codex finding was checked against the record, the diff, the page and the data; the applied fixes are present and mathematically sound and no new blocking problem was found. The reviewer judged Codex findings 1 to 12 and 14 resolved and the reason for not applying finding 13 sound, and recomputed from p2.json the carbon displacement, the two phi-phi entries and their difference, the energy, the finite-difference agreement and the zero crossing.

- 1 [minor] In the spectral-theorem step the closing bar of the norm in the condition on the unit sphere (the norm of u equal to one) is encoded as a prefix operator; the reviewer proposes form postfix. Disposition: not applied. The text is unchanged from the snapshot; the same encoding is used for every absolute value of this page (the bars of the bound on the eigenvalues too), and in MathML the vertical bar has the same spacing in both forms, so the rendering does not change.

## Spelling pass (2026-12-11, after the full review)

Spelling only, and no change. The page, its figure sources and its assets were scanned by script for British forms by pattern, not by word list: -ise, -isation, -isable and -isably, -yse, -our, -re, doubled l as in the past tense of label and model, -wards, ae and oe, and a list of other British words; the British and American aspell dictionaries were compared as well. The snapshot of this page had 4 distinct British forms, all converted by the realignment; the scan of the text of the committed page finds none (every hit is an American word such as the plural of coefficient). No quotation or title of a cited work was touched. The three figures of the page are outlines recompiled from their TeX sources (`site/figures/bg-eigenvalues-inertia/eig-*.tex`); at the time of the spelling pass each reproduced the committed SVG byte for byte, and the TeX text has no British spelling. The drawing of cyclopropane (`eig-c3h6`) was recompiled afterward, with one label anchor changed (Codex finding 14); only one glyph position differs.

## Numbers

Added: the parameters 0.7 (radian) and (1, 2, 3) (R3), from the generating script. No result is changed. Notation (the superscript of J⁰, subscripts, section numbers) is not counted as a number.

## Open items

- The earlier record left Horn and Johnson's edition ("2nd ed., 2013") unconfirmed.
- The numbers of section 11 come from one script and its saved output (untracked, `build/handoff/bg-math/`); the page no longer names the path.
- The three inline figures equal the TikZ outputs in `site/figures/bg-eigenvalues-inertia/`; they are not registered in `site/figures/figures.json`, which needs no entry for the page to display them.

## Mechanical checks, on the committed bytes

- The page parses as XML inside the builder's `<article-source>` wrapper, and a preview build of the page reports no problem.
- 1 of 3 inline drawings differ from the snapshot's (labels, wording or spelling; the plotted data are unchanged).
- The numeric tokens of the visible text equal the snapshot's, except as listed under Numbers.
- No exclamation mark, backtick, `mathvariant="bold"`, comment, local path, quotation mark or `wall` in the page; American spelling checked by script.
- Space and join checks (a letter or punctuation mark touching an inline tag; punctuation running into the next word): no new join.

## Material prepared for the reviewer

The old page, the new page, their difference, the earlier records and outputs, the rules, the glossary, the prompt and the sources below, in one folder per page (kept by the realigning agent; the data are not in the repository).

- `build/handoff/bg-math/` (not tracked by Git): `p2.py`, `p2.json`, `common.py`, `figs.py`, `ms.py`, `render.py`, `bg-eigenvalues-inertia.tpl`; the TikZ sources in `site/figures/bg-eigenvalues-inertia/`.

## Not verified

The Wolfram AI reviewer worked from the inlined text only (no web, no programs, no Lean, no PySCF), so statements about files not inlined, sources that were not supplied and the citation details that it could not confirm remain unverified, in the full review and in the second read. Codex read the package with its tools and could compute from the files; what it could not check is listed in its section. Gemini has not reviewed this version. The statements above about what was applied are the realigning agent's own, to be checked against the page and the diff.
