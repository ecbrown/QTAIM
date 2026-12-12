# Independent Review: `research-open-system-definitions` ("Which definitions of an open quantum subsystem suit the chemical Lagrangian ℒ_chem?")

- **Reviewer:** none yet. This record was prepared by the AI agent (Claude) that realigned the page; preparing it is not a review.
- **Status:** in-review; full review pending: Gemini, after 2026-12-12 20:48 CST. Codex, the first choice, was unavailable: its usage limit ends 2026-12-16 22:35 CST.
- **Date prepared:** 2026-12-11
- **Page:** `site/articles/research-open-system-definitions.html`, sha256 `2cf37b070320ea0acc615a5dfa20d49fe1b795248fd06e31a22eb74aa0c9b77b` (the bytes to be reviewed).
- **Starting version:** the snapshot page at commit `56981f8`, sha256 `56d989449d5842894834afb07bfd66d0e9c5e5217a9bf3e8cae3ea745c9c2844`.
- **Section:** the examples section ("Benchmarks and worked examples") (`site.json` section `climb`).

## What the realignment changed

- Section: the page is framed for the examples section ("Benchmarks and worked examples"); the eyebrow, the footer and the section link name it (`../ladder/`); the title suffix is AIM.
- Opening: the lede begins with a neutral question and then says how the page proceeds.
- Wording: atoms in molecules (AIM) for the method, QTAIM only for the library or Bader's theory by its published name; American English; names for postulates, theorems and requirements; no quotation marks; no surface or boundary called a wall.
- The lede asks which definitions give balance laws, additive observables and a single-valued kinetic energy and which of them choose the atoms; it names the selector postulate (J⁰ in the rest frame of the nuclei) as the general rule and Bader's atoms as the basins of the density.
- The requirement codes D1 to D8 are replaced by names (selection; additivity, with the register's "basins cover space"; stationary action, with "balance laws for every region"; kinetic uniqueness; gauge, with "state and gauge"; frame; limit, with "limit of large c"; existence and computability, with "regularity and singular set" and "nuclei and nodes"); a paragraph maps them to the register's selector requirements and says that stationary action is a property of every region, which the action supplies without choosing regions.
- Section 2 is retitled "Basins of the electron density (Bader's atoms)"; section 3 names the J⁰ surface (surface type A) as the selector postulate's choice.
- The verdict table's headers and first cells use names; the order of the candidates still follows the sections, not a ranking.

## Earlier review (2026-12-04, `changes required`; Claude as the reviewer), on the snapshot page.

- E1 (the water E residual is numerical error, not "resolution-limited"). Applied in words, without the reviewer's 64 by 32 numbers; the preferred rerun at a finer grid is OPEN.
- E2 (a non-nuclear attractor in the LiH tail, found by the reviewer's own recomputation, missing from the graph). NOT applied: it needs numbers from a recomputation that is not in the repository. OPEN.
- E3 (Pendás and Hernández-Trujillo: topology of the stress-divergence field is highly sensitive to the Gaussian basis at long range). Applied.
- E4 (the LiH sphere: an unclassified arc, and the flux check is not independent). Applied.
- E5 (gauge: the no-pair edge term holds gauge-covariantly only for a covariant projector). Applied in the text and the table.
- E6 (the Γ_MC zero-flux condition alone does not select). Applied.
- E7 (E basins for an anion: an extra region). Applied in the table.
- E8 (volume and pages for three references). Applied; this adds citation numbers (109, 726, 2009; 137, 134101, 2012; 111, 9859, 2007), taken from the earlier record, which cites Crossref.
- E9 (wording of two sentences). Applied.

## Numbers

Added: the volume, page and year of three references (E8). Removed: the year 2008 of one reference, replaced by 2009. No result is changed. Notation (the superscript of J⁰, subscripts, section numbers) is not counted as a number.

## Open items

- E2 and the finer rerun of E1 are open; both need new computation.
- The candidate table is not ranked best first; the order follows the sections. A ranking is a judgment for the reviewer or the maintainer.
- The numbers come from `build/handoff/open-system-2026-12-04/` (untracked); the computed comparison uses PySCF densities and libqtaim 1.5.0.

## Mechanical checks, on the committed bytes

- The page parses as XML inside the builder's `<article-source>` wrapper, and a preview build of the page reports no problem.
- 0 of 7 inline drawings differ from the snapshot's (labels, wording or spelling; the plotted data are unchanged).
- The numeric tokens of the visible text equal the snapshot's, except as listed under Numbers.
- No exclamation mark, backtick, `mathvariant="bold"`, comment, local path, quotation mark or `wall` in the page; American spelling checked by script.
- Space and join checks (a letter or punctuation mark touching an inline tag; punctuation running into the next word): no new join.

## Material prepared for the reviewer

The old page, the new page, their difference, the earlier records and outputs, the rules, the glossary, the prompt and the sources below, in one folder per page (kept by the realigning agent; the data are not in the repository).

- `build/handoff/open-system-2026-12-04/` (not tracked by Git, without `__pycache__`): `page.py`, `common.py`, `figs.py`, `mm.py`, `part.py`, `rho3.py`, the JSON results for LiH, HeH⁺ and water, the logs and `wfn/`.

## Not verified

Nothing in this record has been checked by an independent reviewer. The statements above about what was applied are the realigning agent's own, to be checked against the page and the diff.
