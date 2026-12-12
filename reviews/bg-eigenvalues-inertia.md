# Independent Review: `bg-eigenvalues-inertia` ("Eigenvalues, quadratic forms and Sylvester’s law of inertia")

- **Reviewer:** the Wolfram AI (gpt-5-mini through Wolfram AI Access), a model of a different family from the page's author (Claude); not a human review. Codex and Gemini have not reviewed this version. This record was prepared by the agent that realigned the page.
- **Status:** in-review. Wolfram AI full review (2026-12-11): 1 round(s), final verdict PASS. Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers: PASS. Codex, the first choice, was unavailable: its usage limit ends 2026-12-16 22:35 CST.
- **Date prepared:** 2026-12-11
- **Page:** `site/articles/bg-eigenvalues-inertia.html`, sha256 `09063c6f992a527a5051fed04e2e78ee77570392e6fde8b88ee212d28fb0882e` (the bytes to be reviewed).
- **Starting version:** the snapshot page at commit `56981f8`, sha256 `9c3e8d3a61c215f4c38662d99aff05320da85ff04b0a64e4c61f16f1340304e0`.
- **Section:** the Mathematical reference section (`site.json` section `background`).

## What the realignment changed

- Section: the page is framed for the Mathematical reference section; the eyebrow, the footer and the section link name it (`../background/`); the title suffix is AIM.
- Opening: the lede begins with a neutral question and then says how the page proceeds.
- Wording: atoms in molecules (AIM) for the method, QTAIM only for the library or Bader's theory by its published name; American English; names for postulates, theorems and requirements; no quotation marks; no surface or boundary called a wall.
- The opening question was already neutral. Section 9 now says that for nonrelativistic electrons ρ is the selector field, whose basins are the atoms, and section 11 that this page uses only the critical points of ρ.
- "QTAIM" and a build path in the provenance paragraph are replaced; the molecular graph is defined in the figure caption.
- The earlier review's required changes that need no new result are applied (below).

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

## Spelling pass (2026-12-11, after the full review)

Spelling only, and no change. The page, its figure sources and its assets were scanned by script for British forms by pattern, not by word list: -ise, -isation, -isable and -isably, -yse, -our, -re, doubled l as in the past tense of label and model, -wards, ae and oe, and a list of other British words; the British and American aspell dictionaries were compared as well. The snapshot of this page had 4 distinct British forms, all converted by the realignment; the scan of the text of the committed page finds none (every hit is an American word such as the plural of coefficient). No quotation or title of a cited work was touched. The three figures of the page are outlines: each was recompiled from its TeX source (`site/figures/bg-eigenvalues-inertia/eig-*.tex`) and reproduces the committed SVG byte for byte, and the TeX text has no British spelling.

## Numbers

Added: the parameters 0.7 (radian) and (1, 2, 3) (R3), from the generating script. No result is changed. Notation (the superscript of J⁰, subscripts, section numbers) is not counted as a number.

## Open items

- The earlier record left Horn and Johnson's edition ("2nd ed., 2013") unconfirmed.
- The numbers of section 11 come from one script and its saved output (untracked, `build/handoff/bg-math/`); the page no longer names the path.
- The three inline figures equal the TikZ outputs in `site/figures/bg-eigenvalues-inertia/`; they are not registered in `site/figures/figures.json`, which needs no entry for the page to display them.

## Mechanical checks, on the committed bytes

- The page parses as XML inside the builder's `<article-source>` wrapper, and a preview build of the page reports no problem.
- 0 of 3 inline drawings differ from the snapshot's (labels, wording or spelling; the plotted data are unchanged).
- The numeric tokens of the visible text equal the snapshot's, except as listed under Numbers.
- No exclamation mark, backtick, `mathvariant="bold"`, comment, local path, quotation mark or `wall` in the page; American spelling checked by script.
- Space and join checks (a letter or punctuation mark touching an inline tag; punctuation running into the next word): no new join.

## Material prepared for the reviewer

The old page, the new page, their difference, the earlier records and outputs, the rules, the glossary, the prompt and the sources below, in one folder per page (kept by the realigning agent; the data are not in the repository).

- `build/handoff/bg-math/` (not tracked by Git): `p2.py`, `p2.json`, `common.py`, `figs.py`, `ms.py`, `render.py`, `bg-eigenvalues-inertia.tpl`; the TikZ sources in `site/figures/bg-eigenvalues-inertia/`.

## Not verified

The Wolfram AI reviewer worked from the inlined text only (no web, no programs, no Lean, no PySCF), so statements about files not inlined, sources that were not supplied and the citation details that it could not confirm remain unverified, in the full review and in the second read. Gemini and Codex have not reviewed this version. The statements above about what was applied are the realigning agent's own, to be checked against the page and the diff.
