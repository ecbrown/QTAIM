# Independent Review: `research-gold-solid` ("What is the electron-density topology of face-centered cubic gold?")

- **Reviewer:** the Wolfram AI (gpt-5-mini through Wolfram AI Access), a model of a different family from the page's author (Claude); not a human review. Codex and Gemini have not reviewed this version. This record was prepared by the agent that realigned the page.
- **Status:** in-review. Wolfram AI full review (2026-12-11): 1 round(s), final verdict PASS. Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers: PASS. Codex, the first choice, was unavailable: its usage limit ends 2026-12-16 22:35 CST.
- **Date prepared:** 2026-12-11
- **Page:** `site/articles/research-gold-solid.html`, sha256 `3f5a56ec5c5680adf24158ada0704292e7f4957ca16bed857c4812866d698a07` (the bytes to be reviewed).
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

## Spelling pass (2026-12-11, after the full review)

Spelling only. The page, its figure sources and its assets were scanned by script for British forms by pattern, not by word list: -ise, -isation, -isable and -isably, -yse, -our, -re, doubled l as in the past tense of label and model, -wards, ae and oe, and a list of other British words; the British and American aspell dictionaries were compared as well. The snapshot of this page had 11 distinct British forms, all converted by the realignment, except the two labels described below; the scan of the text of the committed page finds none (every hit is an American word such as the plural of coefficient). No quotation or title of a cited work was touched. The one case that the scan of the visible text could not see was in the figure of the atomic basin: two labels used the British spelling of "center" in the TikZ source and, as outlines, in the committed SVG. Both now use the American spelling (`site/assets/research-gold-solid/gold-basin.tex`). The figure was recompiled with the repository's figure pipeline (`tools/build_figures.py`: LuaLaTeX and pdftocairo); recompiling the unchanged source first reproduced the committed SVG byte for byte, and after the edit only the glyph references of the two labels differ. The inline copy on the page equals the asset `site/assets/research-gold-solid/gold-basin.svg`. The figure is not in `site/figures/figures.json`, and neither its file names nor the sha256 of the old files (`gold-basin.svg` 374695cf85065cc1, `gold-basin.tex` a7ac181720953ad0) occur in `site.json`, `site/figures/figures.json`, `tools/`, `STATE.md` or any other tracked file of this branch or of `dev-1.11.0`, so no registered text and no pinned file was edited. The ten outlined figures of the nine pages (four of this page, three each of the two reference pages) were each recompiled from their TeX source and reproduce the committed SVG byte for byte, so the scanned TeX text is the text that the page shows. The reviewer did not read this change: it is a mechanical change on top of the reviewed text.

## Numbers

None added or removed. Notation (the superscript of J⁰, subscripts, section numbers) is not counted as a number.

## Open items

- No earlier review record existed for this page.
- The Elk 10.6.11 and critic2 runs live outside the repository; `data.json` (public, linked from the page) carries the numbers and the provenance of the programs, the rest of the working files are in `build/handoff/gold/`.
- The [read] tags on NBS Circular 539 and on arXiv:1012.0803 were checked by the reviewer against excerpts in the package. The Elk and critic2 source claims (the density includes the Dirac core, core leakage is not added to it, critic2's last checked Elk version is 10.6.11, and Elk 11.2.3 writes a further record before the density) were not in the package of round 1: the author checked them against the local source copies, and the excerpt is kept for the second read.
- No independent solid-state code was run (stated on the page, section 9).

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

The Wolfram AI reviewer worked from the inlined text only (no web, no programs, no Lean, no PySCF), so statements about files not inlined, sources that were not supplied and the citation details that it could not confirm remain unverified, in the full review and in the second read. Gemini and Codex have not reviewed this version. The statements above about what was applied are the realigning agent's own, to be checked against the page and the diff.
