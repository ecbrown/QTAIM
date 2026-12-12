# Independent Review: `research-gold-solid` ("What is the electron-density topology of face-centered cubic gold?")

- **Reviewer:** none yet. This record was prepared by the AI agent (Claude) that realigned the page; preparing it is not a review.
- **Status:** in-review; full review pending: Gemini, after 2026-12-12 20:48 CST. Codex, the first choice, was unavailable: its usage limit ends 2026-12-16 22:35 CST.
- **Date prepared:** 2026-12-11
- **Page:** `site/articles/research-gold-solid.html`, sha256 `3ca835ac7a715e3a24525bf422f995281244301e1adbaf866435b83b63bf39e6` (the bytes to be reviewed).
- **Starting version:** the snapshot page at commit `56981f8`, sha256 `f8202dafe99349d5076bd4b964fdf30db30884957bf09b10b817f80c547a553f`.
- **Section:** the examples section ("Benchmarks and worked examples"; `site.json` section `climb`).

## What the realignment changed

- Section: the page moves to the examples section ("Benchmarks and worked examples"); eyebrow, footer and section links name it (`../ladder/`); the title suffix is AIM.
- Opening: the lede begins with a neutral question and then says how the page proceeds.
- Wording: atoms in molecules (AIM) for the method, QTAIM only for the library or Bader's theory by its published name; American English; names for postulates, theorems and requirements; no quotation marks; no surface or boundary called a wall.
- The lede now opens with the question; the clause "its conduction electrons leave a shallow, nearly flat density between the atoms" is removed because the page's own table gives a flatness of 0.356, which does not support "nearly flat".
- The summary names the field analyzed: the electron density that the all-electron code writes (core from the radial Dirac equation, valence scalar-relativistic with spin-orbit coupling), not the four-component J⁰ of the selector postulate.
- Section 5 now gives the determination argument: gradient paths do not cross the Wigner–Seitz cell surface, a region that no gradient path enters or leaves and whose closure holds one maximum is the basin of that maximum up to a set of zero volume, and the theorem's hypothesis of a continuously differentiable field excludes the nuclear cusp, so it describes the argument rather than covering this density. "proper open system" becomes "bounded by zero-flux surfaces, so an open system in Bader's sense".
- The aria-labels of three figures (and the matching asset copies) read "face-centered" and "neighbors"; the timing key "wall" of `data.json` is renamed "elapsed"; the quotation marks round a title in the references are removed.

## Numbers

None added or removed. Notation (the superscript of J⁰, subscripts, section numbers) is not counted as a number.

## Open items

- No earlier review record existed for this page.
- The Elk 10.6.11 and critic2 runs live outside the repository; `data.json` (public, linked from the page) carries the numbers and the provenance of the programs, the rest of the working files are in `build/handoff/gold/`.
- The [read] tags (NBS Circular 539, arXiv:1012.0803, the Elk and critic2 sources) rest on a reading the reviewer cannot repeat.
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

## Not verified

Nothing in this record has been checked by an independent reviewer. The statements above about what was applied are the realigning agent's own, to be checked against the page and the diff.
