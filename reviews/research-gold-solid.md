# Independent Review: `research-gold-solid` ("What is the electron-density topology of face-centered cubic gold?")

- **Reviewer:** the Wolfram AI (gpt-5-mini through Wolfram AI Access: a full review, a second read of the numbers and citations and a follow-up read after the Codex review) and Codex (gpt-6-astra, ultra: a full review), models of different families from the page's author (Claude); not a human review. Gemini has not reviewed this version. This record was prepared by the agent that realigned the page.
- **Status:** in-review. Wolfram AI full review (2026-12-11): 1 round(s), final verdict PASS. Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers: PASS. Full review (2026-12-11): Codex gpt-6-astra ultra: CHANGES REQUIRED (1 review); a second Codex review could not run (quota, until 2026-12-18 22:23 CST); follow-up read by the Wolfram AI after the Codex review: PASS.
- **Date prepared:** 2026-12-11
- **Page:** `site/articles/research-gold-solid.html`, sha256 `d51c07af0eef0e415d15eb566006b3fe4b8c6b6d54e3b979a525526c999ba7ab` (the bytes to be reviewed).
- **Starting version:** the snapshot page at commit `56981f8`, sha256 `f8202dafe99349d5076bd4b964fdf30db30884957bf09b10b817f80c547a553f`.
- **Section:** the examples section ("Benchmarks and worked examples") (`site.json` section `climb`).

## What the realignment changed

- Section: the page is framed for the examples section ("Benchmarks and worked examples"); the eyebrow, the footer and the section link name it (`../ladder/`); the title suffix is AIM.
- Opening: the lede begins with a neutral question and then says how the page proceeds.
- Wording: atoms in molecules (AIM) for the method, QTAIM only for the library or Bader's theory by its published name; American English; names for postulates, theorems and requirements; no quotation marks; no surface or boundary called a wall.
- The lede now opens with the question; the clause "its conduction electrons leave a shallow, nearly flat density between the atoms" is removed because the page's own table gives a flatness of 0.356, which does not support "nearly flat".
- The summary names the field analyzed: the electron density that the all-electron code writes (core from the radial Dirac equation, valence scalar-relativistic with spin-orbit coupling), not the four-component J⁰ of the selector postulate.
- Section 5 now gives the determination argument: gradient paths do not cross the Wigner–Seitz cell surface, a region that no gradient path enters or leaves and whose closure holds one maximum is the basin of that maximum up to a set of zero volume, and the theorem's hypothesis of a continuously differentiable field excludes the nuclear cusp, so it describes the argument rather than covering this density. "proper open system" becomes "bounded by zero-flux surfaces, so an open system in Bader's sense".
- The aria-labels of three figures (and the matching asset copies) read "face-centered" and "neighbors"; the quotation marks round a title in the references are removed.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 1. **Final verdict:** PASS (round 1).
- **Page read by the final round:** sha256 `3ca835ac7a715e3a24525bf422f995281244301e1adbaf866435b83b63bf39e6`. Finding 2 was applied after this round (the word "within" was added to one sentence), and a spelling-only change followed (two labels of the basin figure, see the spelling pass below); the page was not read again by the reviewer. The Elk and critic2 source files tagged [read] were not in the round-1 package; the author checked every claim that rests on them against the local source copies (Elk 10.6.11 and 11.2.3, critic2 1.2.1005) and the excerpt is saved in the package for the Gemini recheck.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers:** PASS (1 read); page sha256 read `3f5a56ec5c5680adf24158ada0704292e7f4957ca16bed857c4812866d698a07`. The findings and their dispositions are in the section below.
- **The reviewer could not check:** A rerun of Elk, critic2 or the analysis scripts; the raw run directories outside the supplied data.json and notes; the published SourceForge checksum against an external source; the Elk and critic2 source files tagged [read] (not supplied in this round).

### Round 1: PASS (page sha256 `3ca835ac7a715e3a24525bf422f995281244301e1adbaf866435b83b63bf39e6`)

The reviewer matched the critical-point counts and the Morse sum, the production bond-point values, the integration tables, the Elk provenance and charge error, the muffin-tin jump measures, the convergence-scan values and the lattice-constant and calcium citations to data.json and the supplied excerpts, and found no blocking problem; three minor findings concerned wording.

- 1 [minor] The caption "Exact values: volume 114.46427 bohr³ (the primitive cell), 79 electrons, integrated Laplacian zero." could be read as calling the numerical results exact; the reviewer proposed a longer caption with "theoretical exact values" and "would contain". Disposition: Rejected. The caption names the values that the exact basin has: the one basin of a one-atom primitive cell fills the cell, holds all 79 electrons, and has zero integrated Laplacian by the zero-flux condition and periodicity, as the reviewer agrees. The table beneath it gives the numerical results in the columns "volume − Ω" and "N(Au) − 79", so no reader can take them for the exact values, and the proposed wording is longer and no clearer.
- 2 [minor] "our reader gives the same density to a relative 3.3×10⁻⁹ in every run" is slightly imprecise: the production run gives 3.05×10⁻⁹ and the base run 3.24×10⁻⁹. Disposition: Applied in part. The figure stays. The largest per-run maximum of the relative difference in data.json is 3.28×10⁻⁹ (run gmax12), which is the 3.3×10⁻⁹ of the page; the reviewer's values belong to other runs. The sentence now says "to within", so that it reads as a bound, as the sentence before it ("at most") does. The reviewer's added figure for typical maxima was not used, because the page adds no number in a realignment.
- 3 [minor] After the sentence that the analyzed field is not the number density J⁰ of a four-component calculation, add that the analysis treats the scalar field written by Elk (Dirac core, scalar-relativistic valence, second-variational spin-orbit coupling). Disposition: Rejected. The page already says this three times: section 1 (the field is the density the code writes, not J⁰), section 2 (relativity enters at three levels, none of them a four-component treatment of the valence electrons, with spin-orbit coupling in a second variation) and section 10 (valence electrons are not four-component). A fourth statement adds nothing.

## Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers

- **Why:** the second read of these pages was planned for Gemini, after 2026-12-12 20:48 CST. On 2026-12-11 the maintainer decided that no review waits for Gemini or Codex, so the Wolfram AI made it. It was asked to check only the numbers and the citations, with the data files, the excerpts of the local primary texts that the author read, the text of the drawings and the record inlined.
- **Reads:** 1. **Final verdict:** PASS (read 1).
- **Page read by the final read:** sha256 `3f5a56ec5c5680adf24158ada0704292e7f4957ca16bed857c4812866d698a07`. The page was not changed after this read.
- **The reviewer could not check:** A rerun of Elk, critic2 or the analysis scripts; the published SourceForge checksum against the live site; files outside the excerpts (the full Elk and critic2 sources, the full PDFs).

### Read 1: PASS (page sha256 `3f5a56ec5c5680adf24158ada0704292e7f4957ca16bed857c4812866d698a07`)

The reviewer traced the numbers of the page to data.json and the working notes (the critical-point counts and Morse sum, the bond-point values, the spin-orbit shifts, the lattice constant, the Elk provenance, the core leakage, the import tests, the integration table, the convergence tables, the functional and lattice-fit tables) and found the NBS, arXiv, Elk and critic2 items tagged [read] supported by the excerpts; one minor finding concerned a truncated checksum.

- 1 [minor] "SHA-256 13de7f00037de3c3…" is truncated on the page; the reviewer proposed the full value from data.json. Disposition: Rejected. The page cites the checksum by its first sixteen hexadecimal digits, while the MD5 sum of the same archive is given in full beside it, and the full SHA-256 is in data.json, which the page names. Forty-eight more digits in the prose would help no reader, and a realignment adds no number to a page.

## Full review (2026-12-11): Codex gpt-6-astra ultra

- **Why:** the maintainer asked on 2026-12-11 for a full Codex review of every new or changed page. Codex (gpt-6-astra, reasoning effort ultra, sandbox read-only) was given a scratch copy of the review package: the old and the new page, the difference, the record, the rules, the glossary, the earlier reviews, the data, the excerpts of the local primary texts and the text of the drawings. It could compute from the files and, as far as it could, look citations up.
- **Reviews:** 1. **Final verdict:** CHANGES REQUIRED (review 1).
- **Page read by the final review:** sha256 `3f5a56ec5c5680adf24158ada0704292e7f4957ca16bed857c4812866d698a07`. The findings were applied or answered as listed, so the committed page differs from the bytes this review read. A second Codex review could not run (see below); the follow-up read by the Wolfram AI read the committed bytes.
- **Second review:** A second Codex review could not run: Codex's quota ended on 2026-12-11, and its runs answer that it is available again on 2026-12-18 at 22:23 CST. The maintainer's rule is that no review waits for Codex, so the Wolfram AI made the follow-up read below in its place. Codex has not read the changed page, and no retry was made before that date.
- **The reviewer could not check:** The original Elk and critic2 output files, so that no density or sphere-jump sample could be recomputed; the overlap-matrix failure diagnosis and the radial-integration error codes; the live published checksum and the actual build; the NBS excerpt, which holds mostly platinum and lacks the gold passages (external passages corroborate); the full texts of Bader and of Jones and Eberhart; a visual comparison of the outlined drawings with newly rendered TeX; the destination pages and the data URL; any independent electronic-structure calculation or proof of the completeness of the topology search.

### Review 1: CHANGES REQUIRED (page sha256 `3f5a56ec5c5680adf24158ada0704292e7f4957ca16bed857c4812866d698a07`)

The reported numerical values largely reproduce from the supplied data, including independent energy-volume fits and checks of the plotted data. Blocking issues remain in the basin theorem's missing hypotheses, the interpretation of the integrated Laplacian and atomic Lagrangian, and claims about convergence and comparison scope.

- 1 [blocking] Section 5: a region that no gradient path enters or leaves and whose closure holds one maximum is the basin of that maximum; the hypotheses (bounded, globally Lipschitz gradient field; almost-everywhere convergence to maxima) are missing, and the nuclear singularity and the muffin-tin discontinuities are outside the theorem. Disposition: applied. The statement now has its hypotheses, says that the computed topology supports identifying the Wigner-Seitz cell with the nuclear basin, and says that the nucleus and the muffin-tin discontinuities fall outside the cited theorem; 'Hence' became 'Under this basin identification'.
- 2 [blocking] Section 5: zero flux through every face gives a vanishing integrated Laplacian and a vanishing atomic Lagrangian; this needs the nuclear limit and the interface terms, and the Lagrangian identity is nonrelativistic. Disposition: applied. The outer surface integral, the integrated Laplacian and the Lagrangian are now separated as suggested, and the integration caption says 'integrated Laplacian zero for a smooth density with the stated zero-flux boundary'.
- 3 [blocking] Section 4: four of the five positions are fixed by site symmetry, 'so their existence as stationary points is forced'; this includes the nucleus, where the density diverges. Disposition: applied. Now: the nonnuclear fixed sites are stationary by differentiability and symmetry, the calculation determines their types, and the nucleus is a singular attractor.
- 4 [blocking] Summary: 'Converged in the number of empty states it raises the bond-point density'; the change from 60 to 90 empty states is about a fifth of the spin-orbit shift. Disposition: applied. Now: at the largest tested number of empty states it raises.
- 5 [blocking] Summary and section 7: 'differences at identical settings' and 'with 90 empty states'; the spin-orbit runs use 90 empty states and the scalar-relativistic runs 30. Disposition: applied. Now: differences at the same spatial basis and k mesh, with the enlarged empty-state set used for spin-orbit coupling; and 'with 90 empty states in the spin-orbit calculations'.
- 6 [blocking] Summary: 'the uncertainty of the absolute values is as large or larger'; the selected spread is not an uncertainty bound. Disposition: applied. Now: the observed spread of absolute values is comparable but is not an error bound.
- 7 [blocking] Both section 6 convergence captions: 'The base row gives values; every other row gives the change'; the sphere-jump column holds absolute values in every row. Disposition: applied. Both captions now say which columns give base values and changes and which give absolute values.
- 8 [blocking] Section 3: 'At the critical points found by critic2 our reader gives the same density to within a relative 3.3e-9'; the comparison excludes nuclei. Disposition: applied. Now: at the nonnuclear critical points.
- 9 [minor] Section 8: the heading 'rho_b at a0' labels interpolated estimates from a quadratic fit of log density against log lattice constant, which the page does not disclose. Disposition: applied. The heading is 'interpolated rho_b at a0' and a sentence describes the fit (checked in analyze.py).
- 10 [minor] Summary: the page omits the distinction between balance laws, the selector and the atoms. Disposition: applied. A sentence with the project message was added to the summary.
- 11 [minor] Limits: 'No ... integrated atomic Laplacians' although the bisection table reports unreliable ones. Disposition: applied. Now: no kinetic energies, atomic energies or delocalization indices; the reported integrated atomic Laplacians are not validated.

## Follow-up read after the Codex review (2026-12-11): Wolfram AI, gpt-5.4, focused on what changed since Codex read the page

- **Why:** A second Codex review could not run: Codex's quota ended on 2026-12-11, and its runs answer that it is available again on 2026-12-18 at 22:23 CST. The maintainer's rule is that no review waits for Codex, so the Wolfram AI made the follow-up read below in its place. Codex has not read the changed page, and no retry was made before that date. The Wolfram AI was given the text of the page now, the difference from the version that Codex read, the text of Codex's review, this record, the rules and the data of the earlier second read, and was asked to check that each Codex finding was resolved correctly and to review the changed text as new text. It reads inlined text only and runs nothing. The model is gpt-5.4, as the coordinator directed on 2026-12-11; a first submission to gpt-5-mini was superseded when that instruction arrived and is not recorded. The package held no personal name, e-mail address or path under the home directory (placeholders replace them in the scripts and logs).
- **Reads:** 1. **Final verdict:** PASS (read 1).
- **Page read by the final read:** sha256 `d51c07af0eef0e415d15eb566006b3fe4b8c6b6d54e3b979a525526c999ba7ab`. No edit of the page followed this read.
- **The reviewer could not check:** The resolution of the relative links on the built site; any rerun of Elk, critic2 or the analysis scripts; the live published checksum and the external bibliographic pages; the rendering of the drawings.

### Read 1: PASS (page sha256 `d51c07af0eef0e415d15eb566006b3fe4b8c6b6d54e3b979a525526c999ba7ab`)

Reviewer's summary: every changed passage was checked against the diff, the record and the inlined data and source excerpts; the Codex blocking findings are resolved as recorded and no new blocking problem was found. The reviewer recomputed the spin-orbit shifts, the empty-state settings of the paired runs, the spread of the tighter settings, the 3.3e-9 comparison, the sphere-jump absolute value and the log-log quadratic fit from data.json and the inlined scripts, and judged all eleven Codex findings resolved.

- No finding.

## Spelling pass (2026-12-11, after the full review)

Spelling only. The page, its figure sources and its assets were scanned by script for British forms by pattern, not by word list: -ise, -isation, -isable and -isably, -yse, -our, -re, doubled l as in the past tense of label and model, -wards, ae and oe, and a list of other British words; the British and American aspell dictionaries were compared as well. The snapshot of this page had 11 distinct British forms, all converted by the realignment, except the two labels described below; the scan of the text of the committed page finds none (every hit is an American word such as the plural of coefficient). No quotation or title of a cited work was touched. The one case that the scan of the visible text could not see was in the figure of the atomic basin: two labels used the British spelling of "center" in the TikZ source and, as outlines, in the committed SVG. Both now use the American spelling (`site/assets/research-gold-solid/gold-basin.tex`). The figure was recompiled with the repository's figure pipeline (`tools/build_figures.py`: LuaLaTeX and pdftocairo); recompiling the unchanged source first reproduced the committed SVG byte for byte, and after the edit only the glyph references of the two labels differ. The inline copy on the page equals the asset `site/assets/research-gold-solid/gold-basin.svg`. The figure is not in `site/figures/figures.json`, and neither its file names nor the sha256 of the old files (`gold-basin.svg` 374695cf85065cc1, `gold-basin.tex` a7ac181720953ad0) occur in `site.json`, `site/figures/figures.json`, `tools/`, `STATE.md` or any other tracked file of this branch or of `dev-1.11.0`, so no registered text and no pinned file was edited. The ten outlined figures of the nine pages (four of this page, three each of the two reference pages) were each recompiled from their TeX source and reproduce the committed SVG byte for byte, so the scanned TeX text is the text that the page shows. The reviewer did not read this change: it is a mechanical change on top of the reviewed text.

## Numbers

None added or removed. Notation (the superscript of J⁰, subscripts, section numbers) is not counted as a number.

## Open items

- No earlier review record existed for this page.
- The Elk 10.6.11 and critic2 runs live outside the repository; `data.json` (public, linked from the page) carries the numbers and the provenance of the programs, the rest of the working files are in `build/handoff/gold/`.
- The [read] tags on NBS Circular 539 and on arXiv:1012.0803 were checked by the reviewer against excerpts in the package. The Elk and critic2 source claims (the density includes the Dirac core, core leakage is not added to it, critic2's last checked Elk version is 10.6.11, and Elk 11.2.3 writes a further record before the density) were not in the package of round 1: the author checked them against the local source copies, and the excerpt is kept for the second read.
- No independent solid-state code was run (stated on the page, section 9).
- Codex review: the supplied NBS excerpt is mostly platinum and does not contain the gold passages that support the numbers; external indexed passages corroborate them. The [read] tag on NBS Circular 539 rests on the author's local copy, and the maintainer may extend the excerpt or lower the tag.

## Mechanical checks, on the committed bytes

- The page parses as XML inside the builder's `<article-source>` wrapper, and a preview build of the page reports no problem.
- 3 of 4 inline drawings differ from the snapshot's (labels, wording or spelling; the plotted data are unchanged).
- The numeric tokens of the visible text equal the snapshot's, except as listed under Numbers.
- No exclamation mark, backtick, `mathvariant="bold"`, comment, local path, quotation mark or `wall` in the page; American spelling checked by script.
- Space and join checks (a letter or punctuation mark touching an inline tag; punctuation running into the next word): no new join.

## Material prepared for the reviewer

The old page, the new page, their difference, the earlier records and outputs, the rules, the glossary, the prompt and the sources below, in one folder per page (kept by the realigning agent; the data are not in the repository).

- `site/assets/research-gold-solid/data.json` (in the repository); `build/handoff/gold/` (not tracked by Git): `NOTES.txt`, `runs.json`, `campaign.json`, `plane.json`, `analyze.py`, `collect.py`, `figures.py`, `page.py` and the logs.
- Excerpts for the [read] tags: NBS Circular 539 section 2.15 and arXiv:1012.0803 (in the package of round 1), and the Elk 10.6.11, Elk 11.2.3 and critic2 source lines (added after round 1).

## Not verified

The Wolfram AI reviewer worked from the inlined text only (no web, no programs, no Lean, no PySCF), so statements about files not inlined, sources that were not supplied and the citation details that it could not confirm remain unverified, in the full review and in the second read. Codex read the package with its tools and could compute from the files; what it could not check is listed in its section. Gemini has not reviewed this version. The statements above about what was applied are the realigning agent's own, to be checked against the page and the diff.
