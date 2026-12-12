# Independent Review: `bg-eigenvalues-inertia` ("Eigenvalues, quadratic forms and Sylvester’s law of inertia")

- **Reviewer:** none yet. This record was prepared by the AI agent (Claude) that realigned the page; preparing it is not a review.
- **Status:** in-review; full review pending: Gemini, after 2026-12-12 20:48 CST. Codex, the first choice, was unavailable: its usage limit ends 2026-12-16 22:35 CST.
- **Date prepared:** 2026-12-11
- **Page:** `site/articles/bg-eigenvalues-inertia.html`, sha256 `c6148bab024d6e4fd6d39ff86e9fd32f279704fcbcb7f9c27b391eb03a6d44f0` (the bytes to be reviewed).
- **Starting version:** the snapshot page at commit `56981f8`, sha256 `9c3e8d3a61c215f4c38662d99aff05320da85ff04b0a64e4c61f16f1340304e0`.
- **Section:** the examples section ("Benchmarks and worked examples"; `site.json` section `climb`).

## What the realignment changed

- Section: the page moves to the examples section ("Benchmarks and worked examples"); eyebrow, footer and section links name it (`../ladder/`); the title suffix is AIM.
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

Nothing in this record has been checked by an independent reviewer. The statements above about what was applied are the realigning agent's own, to be checked against the page and the diff.
