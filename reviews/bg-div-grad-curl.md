# Independent Review: `bg-div-grad-curl` ("Gradient, divergence, curl and the theorems of Gauss, Green and Stokes")

- **Reviewer:** none yet. This record was prepared by the AI agent (Claude) that realigned the page; preparing it is not a review.
- **Status:** in-review; full review pending: Gemini, after 2026-12-12 20:48 CST. Codex, the first choice, was unavailable: its usage limit ends 2026-12-16 22:35 CST.
- **Date prepared:** 2026-12-11
- **Page:** `site/articles/bg-div-grad-curl.html`, sha256 `a07398fa3921c2928fe5e5645bd0560d5bb54c7bc6cfe40bb084d35de4d6bfcd` (the bytes to be reviewed).
- **Starting version:** the snapshot page at commit `56981f8`, sha256 `e286cc41756818627cfc09d809ba42ce5459c31af4444f6e16040905019290e4`.
- **Section:** the examples section ("Benchmarks and worked examples"; `site.json` section `climb`).

## What the realignment changed

- Section: the page moves to the examples section ("Benchmarks and worked examples"); eyebrow, footer and section links name it (`../ladder/`); the title suffix is AIM.
- Opening: the lede begins with a neutral question and then says how the page proceeds.
- Wording: atoms in molecules (AIM) for the method, QTAIM only for the library or Bader's theory by its published name; American English; names for postulates, theorems and requirements; no quotation marks; no surface or boundary called a wall.
- The opening question was already neutral. Section 7 now says that the atoms are the basins of a selector field (ρ for nonrelativistic electrons), that zero flux is a property of the boundary, and that the condition does not by itself single out atoms.
- The ball figure's legend read "signed wall integral" in the inline copy; the page now carries the recompiled `dgc-ball.svg` (same data), whose legend reads "signed surface integral". The other two inline figures equal their files.
- A path in the provenance paragraph, one pair of straight quotation marks, "QTAIM" and British spellings are removed.

## Earlier review (2026-12-04, `changes required`; Claude as the reviewer), on a page whose sha256 differs from the snapshot's.

- R1 (zero flux does not define an atom; the cone and half space pass through the nucleus). Applied.
- R2 (Stokes: the orientation convention and smoothness). Applied.
- R3 (Gauss: hypotheses; unbounded regions). Applied.
- R4 (atomic units: the size of the charge and Coulomb's constant). Applied.
- R5 (Hermiticity needs the flux through a large sphere to vanish). Applied.
- R6 (the spheroidal table shows unconverged last digits). Applied in words; no new number.
- Recommended and applied: the Schey clause removed; "cusp" explained; the electronic energy stated without the proton repulsion. Not applied: the kink of L at a = 2 in a caption (adds a number); no-wrap of exponents; Green (1828) was not checked.

## Numbers

None added or removed. Notation (the superscript of J⁰, subscripts, section numbers) is not counted as a number.

## Open items

- Green (1828) was not checked by the earlier review.
- The numbers of section 9 come from one script and its saved output (untracked, `build/handoff/bg-math/`).
- The H₂⁺ values were computed outside the library and with PySCF; the earlier review reproduced them with its own spheroidal code.

## Mechanical checks, on the committed bytes

- The page parses as XML inside the builder's `<article-source>` wrapper, and a preview build of the page reports no problem.
- 1 of 3 inline drawings differ from the snapshot's (labels, wording or spelling; the plotted data are unchanged).
- The numeric tokens of the visible text equal the snapshot's, except as listed under Numbers.
- No exclamation mark, backtick, `mathvariant="bold"`, comment, local path, quotation mark or `wall` in the page; American spelling checked by script.
- Space and join checks (a letter or punctuation mark touching an inline tag; punctuation running into the next word): no new join.

## Material prepared for the reviewer

The old page, the new page, their difference, the earlier records and outputs, the rules, the glossary, the prompt and the sources below, in one folder per page (kept by the realigning agent; the data are not in the repository).

- `build/handoff/bg-math/` (not tracked by Git): `p1.py`, `p1.json`, `common.py`, `figs.py`, `ms.py`, `render.py`, `bg-div-grad-curl.tpl`; the TikZ sources in `site/figures/bg-div-grad-curl/`.

## Not verified

Nothing in this record has been checked by an independent reviewer. The statements above about what was applied are the realigning agent's own, to be checked against the page and the diff.
