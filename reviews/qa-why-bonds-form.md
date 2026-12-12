# Independent Review: `qa-why-bonds-form` ("Why do chemical bonds form?")

- **Reviewer:** none yet. This record was prepared by the AI agent (Claude) that realigned the page; preparing it is not a review.
- **Status:** in-review; full review pending: Gemini, after 2026-12-12 20:48 CST. Codex, the first choice, was unavailable: its usage limit ends 2026-12-16 22:35 CST.
- **Date prepared:** 2026-12-11
- **Page:** `site/articles/qa-why-bonds-form.html`, sha256 `e43a848784a62c0086ee6a336e34af2fe738cbe78e2aa1b4672eed2548065d9f` (the bytes to be reviewed).
- **Starting version:** the snapshot page at commit `56981f8`, sha256 `59c64f6f0f09cfdb220c5655ed1b9ef0c1b9cd382808744b2f23746322a20e21`.
- **Section:** the examples section ("Benchmarks and worked examples") (`site.json` section `climb`).

## What the realignment changed

- Section: the page is framed for the examples section ("Benchmarks and worked examples"); the eyebrow, the footer and the section link name it (`../ladder/`); the title suffix is AIM.
- Opening: the lede begins with a neutral question and then says how the page proceeds.
- Wording: atoms in molecules (AIM) for the method, QTAIM only for the library or Bader's theory by its published name; American English; names for postulates, theorems and requirements; no quotation marks; no surface or boundary called a wall.
- The lede answered itself; it is now a neutral question. Section 1 and 9 headings are plainer; the quoted question is unquoted.
- Section 8 begins from the selector: the electron density of these nonrelativistic clamped-nucleus models is the selector field, so the atoms are Bader's atoms; the integrated Lagrangian "vanishes for an exact basin; the table reports it as computed".
- Section 8's table caption says the numbers come from the ray integrator of libqtaim 1.5.0 and were not recomputed with the current default (natural flow), and qualifies the graph statement as the result of that release's critical-point search.
- Section 2 names ℒ_chem as a research target.

## Earlier review (2026-12-04, `changes required`; Claude as the reviewer), on the snapshot page sha256 `59c64f6f0f09...`.

- R1 (answer-first lede). Applied: a neutral question.
- R2 (the virial-residual sentence is false). Applied in words, without the earlier record's numbers.
- R3 ("ΔT reaches its minimum −0.0635 near 4.25" is a grid value; the minimum is −0.0636 at 4.34; "3.67" should read 3.66). The text now says "on the grid of separations used"; the corrected values need a number change: OPEN.
- R4 (the integral-identity numbers use an inconsistent reference atom: −0.17334 should read −0.17329 and −0.21170 should read −0.21161). OPEN (number change).
- R5 (library results come from a superseded release; the L(H) and ΣN − N values change when the files are rerun). OPEN. The page states the release and the integrator and that the values were not recomputed.
- R6 ("forming the bond raises the kinetic energy of each atom" is false for two rows). Applied.
- R7 (the graph statement does not hold for the large-basis cases under a later release, which finds far-tail points of negligible density). The statement is qualified to the 1.5.0 search; the table of extra points is not added. OPEN (new numbers).
- R7a, R8, R9, R10 (maxima near the nuclei; frozen and optimized 1s forces; Feynman's proposal; units of the first moment). Applied without new numbers.
- R11 (Berlin partition: last-digit errors of the point-wise quadrature; the table values change). OPEN (number change).

## Numbers

None added or removed. Notation (the superscript of J⁰, subscripts, section numbers) is not counted as a number.

## Open items

- R3, R4, R5, R7 (table of extra points) and R11 of the earlier review change numbers and were not applied under the rule that a realignment changes none; the page cannot pass review until they are applied or the maintainer accepts the differences.
- The numbers come from `build/handoff/bonds-fg-2026-12-04/` (untracked), computed with PySCF 2.15 and libqtaim 1.5.0.

## Mechanical checks, on the committed bytes

- The page parses as XML inside the builder's `<article-source>` wrapper, and a preview build of the page reports no problem.
- 1 of 19 inline drawings differ from the snapshot's (labels, wording or spelling; the plotted data are unchanged).
- The numeric tokens of the visible text equal the snapshot's, except as listed under Numbers.
- No exclamation mark, backtick, `mathvariant="bold"`, comment, local path, quotation mark or `wall` in the page; American spelling checked by script.
- Space and join checks (a letter or punctuation mark touching an inline tag; punctuation running into the next word): no new join.

## Material prepared for the reviewer

The old page, the new page, their difference, the earlier records and outputs, the rules, the glossary, the prompt and the sources below, in one folder per page (kept by the realigning agent; the data are not in the repository).

- `build/handoff/bonds-fg-2026-12-04/` (not tracked by Git): `bonds.py`, `bonds.json`, `bonds.log`, `maps.py`, `maps.json`, `maps.log`, `maps_lib.py`, `page1.py`, `page1_lib.py`, `text1.py`, `common.py`, `htm.py`, and `wfn/` with the exported wavefunctions; the six heat-map PNGs are in `site/assets/qa-why-bonds-form/`.

## Not verified

Nothing in this record has been checked by an independent reviewer. The statements above about what was applied are the realigning agent's own, to be checked against the page and the diff.
