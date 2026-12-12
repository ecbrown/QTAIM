# Independent Review: `research-dmrg-qtaim` ("What is the connection of DMRG methods to atoms in molecules?")

- **Reviewer:** none yet. This record was prepared by the AI agent (Claude) that realigned the page; preparing it is not a review.
- **Status:** in-review; full review pending: Gemini, after 2026-12-12 20:48 CST. Codex, the first choice, was unavailable: its usage limit ends 2026-12-16 22:35 CST.
- **Date prepared:** 2026-12-11
- **Page:** `site/articles/research-dmrg-qtaim.html`, sha256 `2f533b3fcef242e1685eeb8abb372a26adff2f7615e76e35fe76fe3261bbf51a` (the bytes to be reviewed).
- **Starting version:** the snapshot page at commit `56981f8`, sha256 `1153eba3309250ef2f7cad3683c6fc6d71642c1aa33282561a074a9fae23ced8`.
- **Section:** the examples section ("Benchmarks and worked examples") (`site.json` section `climb`).

## What the realignment changed

- Section: the page is framed for the examples section ("Benchmarks and worked examples"); the eyebrow, the footer and the section link name it (`../ladder/`); the title suffix is AIM.
- Opening: the lede begins with a neutral question and then says how the page proceeds.
- Wording: atoms in molecules (AIM) for the method, QTAIM only for the library or Bader's theory by its published name; American English; names for postulates, theorems and requirements; no quotation marks; no surface or boundary called a wall.
- The lede is a neutral question; QTAIM becomes atoms in molecules throughout (figure labels included); the summary says the calculation is the DMRG run, the electron density is the selector field of this nonrelativistic setting and the atomic properties are integrals of the matrices over the basins.
- Section 11 names the electron-sector density Γ_e as the electron number density J⁰ of the selector postulate taken in the rest frame of the nuclei and ℒ_chem as a research target.
- Titles in the references are unquoted; "Block" in a caption becomes "The block entropy"; "Can basins help DMRG" becomes "Basins as input to DMRG"; spelling is American.

## Numbers

None added or removed. Notation (the superscript of J⁰, subscripts, section numbers) is not counted as a number.

## Open items

- No earlier review record existed for this page.
- The references carry [abstract] and [record] tags only; the page says no primary text was read in full.
- The computed H₂, LiH and H₈ numbers rest on scripts and output in `build/handoff/research-dmrg-qtaim/` (untracked) and on `site/assets/research-dmrg-qtaim/data.json`; the DMRG scratch files are not supplied.
- The page says libqtaim 1.5.0 does not export the basin overlap matrices; that statement is about the 1.5.0 release and was not rechecked against the current library.

## Mechanical checks, on the committed bytes

- The page parses as XML inside the builder's `<article-source>` wrapper, and a preview build of the page reports no problem.
- 2 of 12 inline drawings differ from the snapshot's (labels, wording or spelling; the plotted data are unchanged).
- The numeric tokens of the visible text equal the snapshot's, except as listed under Numbers.
- No exclamation mark, backtick, `mathvariant="bold"`, comment, local path, quotation mark or `wall` in the page; American spelling checked by script.
- Space and join checks (a letter or punctuation mark touching an inline tag; punctuation running into the next word): no new join.

## Material prepared for the reviewer

The old page, the new page, their difference, the earlier records and outputs, the rules, the glossary, the prompt and the sources below, in one folder per page (kept by the realigning agent; the data are not in the repository).

- `site/assets/research-dmrg-qtaim/data.json` (in the repository); `build/handoff/research-dmrg-qtaim/` (not tracked by Git, without the `tmp_*` scratch folders): scripts, `chain_*.json`, `h2.json`, `lih.json`, `cps.json`, logs and the wavefunction files.

## Not verified

Nothing in this record has been checked by an independent reviewer. The statements above about what was applied are the realigning agent's own, to be checked against the page and the diff.
