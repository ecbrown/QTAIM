# Independent Review: `bg-div-grad-curl` ("Gradient, divergence, curl and the theorems of Gauss, Green and Stokes")

- **Reviewer:** the Wolfram AI (gpt-5-mini through Wolfram AI Access: a full review, a second read of the numbers and citations and a follow-up read after the Codex review) and Codex (gpt-6-astra, ultra: a full review), models of different families from the page's author (Claude); not a human review. Gemini has not reviewed this version. This record was prepared by the agent that realigned the page.
- **Status:** in-review. Wolfram AI full review (2026-12-11): 1 round(s), final verdict PASS. Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers: PASS. Full review (2026-12-11): Codex gpt-6-astra ultra: CHANGES REQUIRED (1 review); a second Codex review could not run (quota, until 2026-12-18 22:23 CST); follow-up read by the Wolfram AI after the Codex review: PASS.
- **Date prepared:** 2026-12-11
- **Page:** `site/articles/bg-div-grad-curl.html`, sha256 `a91bd417c434b1e8d20227b5bcb6c1bec06ae31dc5b7ad59eb1c0e84b48d5c72` (the bytes to be reviewed).
- **Starting version:** the snapshot page at commit `56981f8`, sha256 `e286cc41756818627cfc09d809ba42ce5459c31af4444f6e16040905019290e4`.
- **Section:** the Mathematical reference section (`site.json` section `background`).

## What the realignment changed

- Section: the page is framed for the Mathematical reference section; the eyebrow, the footer and the section link name it (`../background/`); the title suffix is AIM.
- Opening: the lede begins with a neutral question and then says how the page proceeds.
- Wording: atoms in molecules (AIM) for the method, QTAIM only for the library or Bader's theory by its published name; American English; names for postulates, theorems and requirements; no quotation marks; no surface or boundary called a wall.
- The opening question was already neutral. Section 7 gives the project's message: the calculation supplies the fields, the action supplies balance laws for every region and does not select the atoms, the selector postulate chooses the electron number density in the rest frame of the nuclei, the determination theorem fixes its basins, and for the nonrelativistic density these are Bader's atoms; zero flux is a property of the boundary of an atom (after the Codex review).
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

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 1. **Final verdict:** PASS (round 1).
- **Page read by the final round:** sha256 `3fdfa8ff658c891afca51163b8b169f2e52d1f667270ba20eb82d08cfff3e1d2`. Finding 1 was applied after this round, and the page was not read again by the reviewer.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers:** PASS (1 read); page sha256 read `d08778b8e6453be5d4019bb8ae8e25fb0c71e421dbdbeda507fc24b208965efb`. The findings and their dispositions are in the section below.
- **The reviewer could not check:** A run of p1.py or of PySCF; whether the files named in the record are available outside the working folder; the bibliographic details of Bates, Ledsham and Stewart (1953), Schey, Green (1828) and Bader (1990), which the reviewer judged from memory.

### Round 1: PASS (page sha256 `3fdfa8ff658c891afca51163b8b169f2e52d1f667270ba20eb82d08cfff3e1d2`)

The reviewer matched the numbers of section 9 (the half-space population, G and K, the force from the volume and from the stress, the ball and virial tables and the plotted curve) to p1.json, re-derived the vector-calculus identities, the hydrogen-atom worked example and the singular-field example, and found no error; two minor findings concerned the clarity of one sentence and the provenance paragraph.

- 1 [minor] The sentence on the numerical integration in spherical coordinates about proton A is terse and can be read as self-contradictory, because it does not say which proton is the center, where the polar angle starts and which half space is meant. Disposition: Applied. The sentence now says that the coordinates are centered on proton A, the proton in the half space z < 0, that the polar angle is measured from the positive z axis, and that this half space is then the set r ≤ 1 at all angles together with the points r > 1, cos θ < 1/r. This was checked against the script that produced the numbers (p1.py): proton A is at z = -1, and the integration nodes have z = r cos θ − 1 with the upper limit cos θ < 1/r for r > 1. The sentence adds no number: the page gives the separation of 2.0 bohr, from which the distance of 1 from each proton to the midplane follows.
- 2 [minor] The provenance sentence is too vague for reproducibility; it should name the output file, the script and the environment. Disposition: Rejected. The snapshot's sentence named paths into an untracked working folder, which a page may not do, and was replaced by a statement that the numbers come from the saved output of one script kept with the project's records. The identifiers that the reviewer proposed (the script's SHA-256 and the versions of NumPy and PySCF, from the provenance block of the saved output) are numbers that a realignment may not add to a page; they are in the record, and whether the Reference pages should carry them is proposed to the coordinator. The page already names PySCF 2.15.0 for the Gaussian runs. The same reasoning was applied to the provenance finding on the page on bonds.

## Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers

- **Why:** the second read of these pages was planned for Gemini, after 2026-12-12 20:48 CST. On 2026-12-11 the maintainer decided that no review waits for Gemini or Codex, so the Wolfram AI made it. It was asked to check only the numbers and the citations, with the data files, the excerpts of the local primary texts that the author read, the text of the drawings and the record inlined.
- **Reads:** 1. **Final verdict:** PASS (read 1).
- **Page read by the final read:** sha256 `d08778b8e6453be5d4019bb8ae8e25fb0c71e421dbdbeda507fc24b208965efb`. The page was not changed after this read.
- **The reviewer could not check:** A run of p1.py or of PySCF; the references against the books and papers themselves (Schey, Green, Bader, Bates, Ledsham and Stewart), which are tagged [record].

### Read 1: PASS (page sha256 `d08778b8e6453be5d4019bb8ae8e25fb0c71e421dbdbeda507fc24b208965efb`)

The reviewer checked every number of section 9 against p1.json (the spheroidal-expansion table, the ball and virial table, the Gaussian-basis table) and recomputed the hydrogen worked example, including L(1) = 2/e² = 0.270671; one minor finding repeated the provenance point of the full review.

- 1 [minor] The provenance sentence "All numbers in section 9 and the curves of its figures are read from the saved output of one calculation script, kept with the project’s records." is too vague; the reviewer proposed to name p1.json and p1.py. Disposition: Rejected. Same finding as in the full review. The snapshot's sentence named a path into an untracked working folder, which a page may not do, and it was replaced by this statement; the files are named in the record, with their provenance block (script, SHA-256, PySCF and NumPy versions), and the reviewer has confirmed that block in p1.json. Whether the Reference pages should carry those identifiers is proposed to the coordinator in the record.

## Full review (2026-12-11): Codex gpt-6-astra ultra

- **Why:** the maintainer asked on 2026-12-11 for a full Codex review of every new or changed page. Codex (gpt-6-astra, reasoning effort ultra, sandbox read-only) was given a scratch copy of the review package: the old and the new page, the difference, the record, the rules, the glossary, the earlier reviews, the data, the excerpts of the local primary texts and the text of the drawings. It could compute from the files and, as far as it could, look citations up.
- **Reviews:** 1. **Final verdict:** CHANGES REQUIRED (review 1).
- **Page read by the final review:** sha256 `d08778b8e6453be5d4019bb8ae8e25fb0c71e421dbdbeda507fc24b208965efb`. The findings were applied or answered as listed, so the committed page differs from the bytes this review read. A second Codex review could not run (see below); the follow-up read by the Wolfram AI read the committed bytes.
- **Second review:** A second Codex review could not run: Codex's quota ended on 2026-12-11, and its runs answer that it is available again on 2026-12-18 at 22:23 CST. The maintainer's rule is that no review waits for Codex, so the Wolfram AI made the follow-up read below in its place. Codex has not read the changed page, and no retry was made before that date.
- **The reviewer could not check:** The full source contents of Bader's chapters, Schey, Bates and Green (all tagged record); a full computational reproduction (PySCF unavailable); the convergence of every plotted point; the destination pages of the internal links; a browser rendering of the outlined drawings.

### Review 1: CHANGES REQUIRED (page sha256 `d08778b8e6453be5d4019bb8ae8e25fb0c71e421dbdbeda507fc24b208965efb`)

All 48 numerical table cells match the supplied data and independent arithmetic; no numerical transcription error was found. The regional virial derivation is correct, but the force label, probability-current explanation, and several mathematical qualifications need correction. Citation metadata was verified, with limits on access to the underlying texts.

- 1 [blocking] Force table: 'force on the half density, volume integral of rho dV/dz' reverses the physical meaning; the force of the potential is minus that integral. Disposition: applied. The label is 'minus the force of the potential on the half density, the volume integral of rho dV/dz'. Both entries are unchanged.
- 2 [blocking] 'On a region it need not: an open atom exchanges probability through its boundary at the rate set by this current'; openness does not imply a nonzero current, and the real stationary states used have none. Disposition: applied. Rewritten as suggested: Hermiticity on a region depends on the boundary conditions; probability current can cross the boundary of an open atom, vanishes for the real stationary states used below, and is distinct from the density-gradient flux.
- 3 [blocking] 'For continuous f ... one variable at a time, in any order'; continuity does not justify Fubini on the unbounded regions used. Disposition: applied. Now: if f is absolutely integrable over the region, its volume integral can be evaluated one variable at a time, in any order (Fubini's theorem, used without proof).
- 4 [blocking] Gradient statements need a nonzero gradient and a regular level surface; the gradient of r fails at the origin; 'any curve C'. Disposition: applied. The qualifications were added, with 'away from the origin' in the exercise answer and 'piecewise smooth curve C in the domain of f'.
- 5 [minor] L in the approximate-wavefunction tables and plot is evaluated as minus the flux over 4, which equals the integral of the Lagrangian only when the Schrödinger equation holds. Disposition: applied. A sentence gives that interpretation.
- 6 [minor] The computational state is never named. Disposition: applied. The page now names the electron density of the clamped-nuclei, nonrelativistic electronic ground state, and the hydrogen ground state.
- 7 [minor] 'In it the atoms are the basins of a selector field' merges the selector terminology with the Bader attribution and omits the distinction between balance laws and selection. Disposition: applied. Replaced by the paragraph with the project message.
- 8 [minor] The eyebrow and the footer place the page in Mathematical reference, whereas the package RULES.md said Benchmarks and worked examples. Disposition: not applied. The section is the maintainer's decision of 2026-12-11; the line of the package RULES.md that put every page in Benchmarks and worked examples was wrong for this page and is corrected for the second review.
- 9 [minor] 'All numbers in section 9 ... are read from the saved output of one calculation script' names no identifiable artifact. Disposition: applied. The sentence names p1.json and p1.py and says that the provenance block of the output records the script hash and the software versions (checked in p1.json). The file names are not links, because the artifacts are not published.

## Follow-up read after the Codex review (2026-12-11): Wolfram AI, gpt-5.4, focused on what changed since Codex read the page

- **Why:** A second Codex review could not run: Codex's quota ended on 2026-12-11, and its runs answer that it is available again on 2026-12-18 at 22:23 CST. The maintainer's rule is that no review waits for Codex, so the Wolfram AI made the follow-up read below in its place. Codex has not read the changed page, and no retry was made before that date. The Wolfram AI was given the text of the page now, the difference from the version that Codex read, the text of Codex's review, this record, the rules and the data of the earlier second read, and was asked to check that each Codex finding was resolved correctly and to review the changed text as new text. It reads inlined text only and runs nothing. The model is gpt-5.4, as the coordinator directed on 2026-12-11; a first submission to gpt-5-mini was superseded when that instruction arrived and is not recorded. The package held no personal name, e-mail address or path under the home directory (placeholders replace them in the scripts and logs).
- **Reads:** 1. **Final verdict:** PASS (read 1).
- **Page read by the final read:** sha256 `a91bd417c434b1e8d20227b5bcb6c1bec06ae31dc5b7ad59eb1c0e84b48d5c72`. No edit of the page followed this read.
- **The reviewer could not check:** The XML parsing and the build behavior; the existence of the internal link targets; Codex's bibliographic web checks of Green, Bader, Schey and Bates et al.

### Read 1: PASS (page sha256 `a91bd417c434b1e8d20227b5bcb6c1bec06ae31dc5b7ad59eb1c0e84b48d5c72`)

Reviewer's summary: each Codex finding was checked against the record, the diff, the page and the data; all are resolved or rejected for a sound reason, and no new blocking issue was found. The reviewer judged Codex findings 1 to 7 and 9 resolved and the reason for not applying finding 8 sound, and rechecked the force label against p1.py, the energy, the residual and the hydrogen example (0.270671 hartree).

- 1 [minor] 'The provenance block of the output records the script hash and the software versions.' says output where p1.json is meant; the reviewer proposes naming p1.json. Disposition: not applied. The sentence before it names p1.json as the output of p1.py, and the statement is true as it stands (checked in p1.json). The page was not changed, so that the bytes of this read are the committed ones.

## Spelling pass (2026-12-11, after the full review)

Spelling only, and no change. The page, its figure sources and its assets were scanned by script for British forms by pattern, not by word list: -ise, -isation, -isable and -isably, -yse, -our, -re, doubled l as in the past tense of label and model, -wards, ae and oe, and a list of other British words; the British and American aspell dictionaries were compared as well. The snapshot of this page had 3 distinct British forms, all converted by the realignment; the scan of the text of the committed page finds none (every hit is an American word such as the plural of coefficient). No quotation or title of a cited work was touched. The three figures of the page are outlines: each was recompiled from its TeX source (`site/figures/bg-div-grad-curl/dgc-*.tex`) and reproduces the committed SVG byte for byte, and the TeX text has no British spelling.

## Numbers

None added or removed. The label z < 0 of the half space is written once more in section 9 (notation, not a result). The file names p1.json and p1.py are named in section 9 (labels, not numbers). Notation (the superscript of J⁰, subscripts, section numbers) is not counted as a number.

## Open items

- Green (1828) was not checked by the earlier review.
- The numbers of section 9 come from one script and its saved output (untracked, `build/handoff/bg-math/`); the provenance block of `p1.json` records the script's SHA-256 (`0e7f759c317fd3559b2f534a51b474e8b6b538bc921967096aa9af42d53c22e7`), PySCF 2.15.0 and NumPy 2.5.4.
- Proposal for the coordinator: the provenance paragraph of this page and of `bg-eigenvalues-inertia` could name the script's SHA-256 prefix and the program versions. A realignment may not add numbers, so neither page does; the Wolfram AI review of this page asked for it.
- The H₂⁺ values were computed outside the library and with PySCF; the earlier review reproduced them with its own spheroidal code.
- Codex review, finding 9: the page now names `p1.json` and `p1.py` and says that the output's provenance block records the script hash and the software versions (checked in `p1.json`); the file names are not links, because the artifacts are not published.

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

The Wolfram AI reviewer worked from the inlined text only (no web, no programs, no Lean, no PySCF), so statements about files not inlined, sources that were not supplied and the citation details that it could not confirm remain unverified, in the full review and in the second read. Codex read the package with its tools and could compute from the files; what it could not check is listed in its section. Gemini has not reviewed this version. The statements above about what was applied are the realigning agent's own, to be checked against the page and the diff.
