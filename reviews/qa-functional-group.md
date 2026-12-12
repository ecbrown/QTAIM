# Independent Review: `qa-functional-group` ("What is a functional group, and why is it important to chemistry?")

- **Reviewer:** none yet. This record was prepared by the AI agent (Claude) that realigned the page; preparing it is not a review.
- **Status:** in-review; full review pending: Gemini, after 2026-12-12 20:48 CST. Codex, the first choice, was unavailable: its usage limit ends 2026-12-16 22:35 CST.
- **Date prepared:** 2026-12-11
- **Page:** `site/articles/qa-functional-group.html`, sha256 `74e4eec80b024a842e198f97b2f15d953daf687976a710d122b957bc7ac0bcb4` (the bytes to be reviewed).
- **Starting version:** the snapshot page at commit `56981f8`, sha256 `f0774c7b73aadd1dedc19b9f6fa617a3c3b257790083d65e0921e04e845caea5`.
- **Section:** the examples section ("Benchmarks and worked examples") (`site.json` section `climb`).

## What the realignment changed

- Section: the page is framed for the examples section ("Benchmarks and worked examples"); the eyebrow, the footer and the section link name it (`../ladder/`); the title suffix is AIM.
- Opening: the lede begins with a neutral question and then says how the page proceeds.
- Wording: atoms in molecules (AIM) for the method, QTAIM only for the library or Bader's theory by its published name; American English; names for postulates, theorems and requirements; no quotation marks; no surface or boundary called a wall.
- The lede question is new; the definition of a functional group (IUPAC) moves into section 1.
- Section 1 is rewritten around the selector: the atoms are the basins of the selector field (Bader's atoms for the nonrelativistic density); zero flux is a property of the basin boundary and does not single out an atom, since a union of neighboring atoms has it too; a group is a union of basins chosen by the chemist; the balance laws hold for every region; the construction diagram now reads "gradient-flow basins of ρ" and "the selector fixes the atoms".
- Section 2 states its hypotheses (integrable density, groups assigning every basin to one group, exact integration, an exact stationary Coulomb state for the virial statement) and names the origin of the dipoles of the standalone hydrogen groups.
- Section 3 names the program and the two levels (density-fitted RHF optimization with geomeTRIC; RHF without density fitting for the wavefunctions) and says the versions were not recorded.
- Section 6 pins the integrator statement to libqtaim 1.5.0 and says the default integrator is now the Biegler–König natural-flow integrator and that these values were not recomputed with it.
- Table headers carry units; the heading "Honest closure" is now "Closure and numerical checks".

## Round 1 (Codex) and the findings applied

- **Reviewer:** Codex (model gpt-6-astra, reasoning effort ultra, web search on), 2026-12-11, on the page as first realigned (the reviewed bytes are given below).
- **Reviewed bytes:** sha256 `c6e8102d5a03eb2eded19bf803f44a4e2122616dddad1fda60304c46a927be9b`.
- **Verdict:** FAIL: 8 blocking and 4 minor findings. All 180 cells of the two group tables, all 108 closure entries and the seven increments reproduced from the saved JSON files, and the references were verified. Applied in this version (a second Codex round did not run):

- 1 (blocking). The construction diagram presented zero flux as selecting atoms; the selector postulate, the nuclear rest frame and the determination theorem were missing. Applied.
- 2 (blocking). Hypotheses of the boundary statement (smooth points), of the additivity argument (integrable density, each basin in exactly one group, exact integration). Applied.
- 3 (blocking). Standalone hydrogen groups take their own nucleus as dipole origin; text and headers now say C, O, N or H. Applied.
- 4 (blocking). The atomic virial statement needs an exact stationary nonrelativistic Coulomb state; the geometries were optimized with density fitting and stationarity without it was not checked. Applied.
- 5 (blocking). Similar volumes do not establish similar shapes: replaced by a statement about volumes and charges. Applied.
- 6 (blocking). "carries 0.079 electrons" is a charge, not a population. Applied.
- 7 (blocking). Density uniqueness (Riess and Münch for bounded systems; Mezey's holographic theorem) does not forbid equal integrated group properties; the paragraph on exact transfer is replaced. Applied.
- 8 (blocking). One refinement of a signed residual shows sensitivity to the angular quadrature, not which error dominates. Applied.
- 9 (minor). The PySCF and geomeTRIC versions are not recorded: the page now says so. The provenance gap itself remains open.
- 10 (minor). Units in the table headers. Applied.
- 11 (minor). The lede's definition moves into section 1; the graph-based group paragraph is limited to the molecules considered. Applied.
- 12 (minor). XML packaging of the fragment. Not applied (the builder wraps every page).

Not checked by that round: Bader (1990) sections 1.2 and 6.4 and the [read] tag; full texts of Riess–Münch, Mezey and Wiberg part 1; fresh electronic-structure calculations and basin integrations; final-state stationarity; the PySCF and geomeTRIC versions; the green interatomic-surface traces and the library's first-crossing implementation (the library was not supplied).

## Numbers

None added or removed. Notation (the superscript of J⁰, subscripts, section numbers) is not counted as a number.

## Open items

- The round-1 changes are not yet reviewed.
- The PySCF and geomeTRIC versions were not recorded; they cannot be inferred from another installation.
- The basin results come from the ray integrator of libqtaim 1.5.0 and were not recomputed with the current default (natural flow).
- Stationarity of the wavefunctions without density fitting was not checked.

## Mechanical checks, on the committed bytes

- The page parses as XML inside the builder's `<article-source>` wrapper, and a preview build of the page reports no problem.
- 2 of 8 inline drawings differ from the snapshot's (labels, wording or spelling; the plotted data are unchanged).
- The numeric tokens of the visible text equal the snapshot's, except as listed under Numbers.
- No exclamation mark, backtick, `mathvariant="bold"`, comment, local path, quotation mark or `wall` in the page; American spelling checked by script.
- Space and join checks (a letter or punctuation mark touching an inline tag; punctuation running into the next word): no new join.

## Material prepared for the reviewer

The old page, the new page, their difference, the earlier records and outputs, the rules, the glossary, the prompt and the sources below, in one folder per page (kept by the realigning agent; the data are not in the repository).

- `build/handoff/bonds-fg-2026-12-04/` (not tracked by Git): `fg.py`, `fgb.py`, `bt.py`, `common.py`, `htm.py`, `page1_lib.py`, `page2.py`, `text2.py`, the logs, and `wfn/` (geometries, energies, per-atom basin results and molecular graphs of the twelve molecules; the methanol refinement).

## Not verified

Nothing in this record has been checked by an independent reviewer. The statements above about what was applied are the realigning agent's own, to be checked against the page and the diff.
