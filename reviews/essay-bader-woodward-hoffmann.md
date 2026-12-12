# Independent Review: `essay-bader-woodward-hoffmann` ("Did Richard Bader’s 1962 symmetry rule anticipate the Woodward–Hoffmann rules?")

- **Reviewer:** the Wolfram AI (gpt-5-mini through Wolfram AI Access: a full review, a second read of the numbers and citations and a follow-up read after the Codex review) and Codex (gpt-6-astra, ultra: a full review), models of different families from the page's author (Claude); not a human review. Gemini has not reviewed this version. This record was prepared by the agent that realigned the page.
- **Status:** in-review. Wolfram AI full review (2026-12-11): 2 round(s), final verdict PASS. Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers: PASS. Full review (2026-12-11): Codex gpt-6-astra ultra: CHANGES REQUIRED (1 review); a second Codex review could not run (quota, until 2026-12-18 22:23 CST); follow-up read by the Wolfram AI after the Codex review: PASS.
- **Date prepared:** 2026-12-11
- **Page:** `site/articles/essay-bader-woodward-hoffmann.html`, sha256 `d7bf93c86f845732d8c324e67639eea7ddac11602a9ee0556e6c3fe36d1ce885` (the bytes to be reviewed).
- **Starting version:** the snapshot page at commit `56981f8`, sha256 `e9077206cdbfff880ec96d1958f81f6647cf9aa65f984dd975b01826a5e0bf8c`.
- **Section:** the Essays section (`site.json` section `essays`).

## What the realignment changed

- Section: the page is framed for the Essays section; the eyebrow, the footer and the section link name it (`../essays/`); the title suffix is AIM.
- Opening: the lede begins with a neutral question and then says how the page proceeds.
- Wording: atoms in molecules (AIM) for the method, QTAIM only for the library or Bader's theory by its published name; American English; names for postulates, theorems and requirements; no quotation marks; no surface or boundary called a wall.
- The answer-first lede ("In part. ...") is replaced by a neutral question; the 2.5-year lead moves to section 1 and the conclusion stays at the end of section 2.
- Section 1 gains a legend for the source tags ([read], [abstract], [record], [secondhand]); the public pointer to a build directory is replaced by "kept with the project's records".
- Headings 2 and 5 lose their rhetorical form ("Same rule, or a related one?", "smoke and mirrors").
- Section 7 is recast: the derivation and the computed case are at the level written ℒ_BO (nonrelativistic electrons, clamped nuclei); ℒ_chem is named as a research target; the selector field is ρ for nonrelativistic electrons and J⁰ in the rest frame of the nuclei in the relativistic case.
- Section 4 ends with the project's message: the calculation supplies ρ, the action supplies balance laws for every region and does not choose the regions, the selector postulate and the determination theorem fix the basins; no basins were computed.
- Inline figure text: the British spelling of "color" was corrected in the transition-density figure.

## Round 1 (Codex) and the findings applied

- **Reviewer:** Codex (model gpt-6-astra, reasoning effort ultra, web search on), 2026-12-11, on the page as first realigned (the reviewed bytes are given below).
- **Reviewed bytes:** sha256 `ceaf99795c30a7ec844c34f3f1f25a892996dbc268b8b3bd3e922da01a941a69`.
- **Verdict:** FAIL: 12 blocking and 8 minor findings. All numerical values and SVG data agreed with the supplied records; the blocking findings concerned interpretation. Applied in this version (a second Codex round did not run: the quota was reached):

- 1 (blocking). The dashed restricted Hartree–Fock curves are independently constrained results, not continuous fixed-occupation branches (the symmetry axes used to impose occupations change at the square). Applied.
- 2 (blocking). The transition-density figure shows one transition, not the density response: legends and a sentence now say so. Applied (SVG legends changed).
- 3 (blocking). "stays at least 2.13 eV above it" and "do not cross" refer to sampled geometries only. Applied.
- 4 (blocking). The month of Havinga and Schlatmann (1961) is not supported: "January 1961" becomes "1961" in the table and the timeline label. Applied.
- 5 (blocking). The first-order equation gives the energy derivative, not the force. Applied.
- 6 (blocking). Symmetry permits coupling but does not guarantee it; the easiest displacement needs complete curvatures in equally normalized coordinates (step 7 and the mixing figure). Applied.
- 7 (blocking). A transition density becomes an occupied-virtual product only for a single excitation in a common orthonormal orbital set. Applied.
- 8 (blocking). For degenerate pairs the script gives expectation values, not characters; the pair's sum is the character. Applied.
- 9 (blocking). The conical-intersection count needs states of one spin sector and independent gradients. Applied.
- 10 (blocking). Spin-orbit coupling couples states of different spin only where the total symmetry permits it. Applied.
- 11 (blocking). The five-condition count for Kramers pairs needs a time-reversal-invariant Hamiltonian with spin-orbit coupling and no further symmetry. Applied.
- 12 (blocking). The page omitted the action's balance laws and the determination theorem's role; section 4 now states them. Applied.
- 13 to 19 (minor). Assumptions and notation of the derivation; the frozen-density curvature need not be positive; "fields" for state data; finite-difference estimate of the curvature of the lowest singlet; Tanabe–Sugano and Orgel wording; Jahn–Teller scope; "can lower". Applied.
- 20 (minor). The file does not parse alone as XML because it is a fragment (title, meta and main side by side); the builder wraps it, as for every page. Not applied.

Not checked by that round: the section 7.3 account of Bader (1990) and the recollections of Bader's 2011 autobiography (the texts were not supplied; the [read] tags rest on the realigning agents' reading); full primary texts of several 1960 to 1979 papers (metadata and abstracts were verified); the FCI vectors and transition densities (PySCF was not available); the energies underlying the finite-difference curvature (not retained in h4.json); continuous state tracking along the cut.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 2. **Final verdict:** PASS (round 2).
- **Page read by the final round:** sha256 `fe50c23b1b60928d6c3f225dfcfe20ccb843f3ac0fe6212378597e31eba3f169`.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers:** PASS (1 read); page sha256 read `fe50c23b1b60928d6c3f225dfcfe20ccb843f3ac0fe6212378597e31eba3f169`. The findings and their dispositions are in the section below.
- **The reviewer could not check:** The PySCF and FCI calculations were not rerun (numbers were recomputed from the saved h4.json only); the site build and the XML parse were not run by the reviewer; full texts of the cited papers other than the two Bader excerpts (metadata and abstracts only).

### Round 1: FAIL (page sha256 `3fc95e91929901f224b124c3cde84eef49f87fb81a92d38d73318841b8603ea2`)

The reviewer found the mathematics and the recomputable numbers correct; its two blocking findings concern the [read] tags, which it could not check because the texts were not in the package, and one minor finding concerns a unit spelling.

- 1 [blocking] Bader (1990), section 7.3, is tagged [read] but the text is not supplied, so the tag cannot be verified. Disposition: Rejected. The realigning agent checked the page's summary of section 7.3 against the maintainer's local scan of the book (end of section 7.3, printed pages 287 and 288): it approximates the vibrationally induced relaxation of the density by the transition density of the lowest excited state of the appropriate symmetry, takes the displacement with the smallest energy increase, and cites the unimolecular dissociations and transition-state complexes. The tag stays; the excerpt is supplied in the next round.
- 2 [blocking] Bader (2011), the autobiography, is tagged [read] but the text is not supplied, so the tag cannot be verified. Disposition: Rejected. Checked against the maintainer's local copy (page 12433): the 1962 paper is called chemistry's first symmetry rule, presents an orbital correlation diagram from reactants through the transition state to products, an allowed reaction generating a new low-lying excited state by the noncrossing rule, the forbidden case lacking it, and the model was likened to a second-order Jahn-Teller effect. The tag stays; the excerpt is supplied in the next round.
- 3 [minor] "ångström" is not American spelling. Disposition: Applied. Changed to "angstrom" in the text and in the label of the energy figure.

### Round 2: PASS (page sha256 `fe50c23b1b60928d6c3f225dfcfe20ccb843f3ac0fe6212378597e31eba3f169`)

With the two excerpts of the local texts in the package, the reviewer found the mathematics, the recomputed numbers and the two Bader attributions correct; one minor provenance remark remained.

- 1 [minor] The raw FCI artifacts (run logs, CI vectors, wavefunction files) are not in the bundle, so the calculation cannot be rerun independently. Disposition: Not applied. The page does not claim to supply them. The saved output `h4.json` and the scripts are in the package; the CI vectors and run logs were not kept (the record already says that the energies behind the curvature estimate are not in the saved output). Nothing to change on the page.

## Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers

- **Why:** the second read of these pages was planned for Gemini, after 2026-12-12 20:48 CST. On 2026-12-11 the maintainer decided that no review waits for Gemini or Codex, so the Wolfram AI made it. It was asked to check only the numbers and the citations, with the data files, the excerpts of the local primary texts that the author read, the text of the drawings and the record inlined.
- **Reads:** 1. **Final verdict:** PASS (read 1).
- **Page read by the final read:** sha256 `fe50c23b1b60928d6c3f225dfcfe20ccb843f3ac0fe6212378597e31eba3f169`. The page was not changed after this read.
- **The reviewer could not check:** The months and the abstract named in the dispositions, which the author checked against public bibliographic records that are not inlined; the other references tagged [record] or [abstract], none of which was inlined; the raw FCI artifacts, which were not kept.

### Read 1: PASS (page sha256 `fe50c23b1b60928d6c3f225dfcfe20ccb843f3ac0fe6212378597e31eba3f169`)

The reviewer checked the numbers of the H4 case cell by cell against h4.json and h4.py (the singlet gaps, the symmetry characters, the couplings, the curvature and its step, the single-term estimate, the 4.96 eV and 2.13 eV statements) and found the two Bader items tagged [read] supported by the supplied excerpts; two minor findings concerned the month of one citation and the abstract of another.

- 1 [minor] "March 1960" for Bader, Mol. Phys. 3, 137 [record] cannot be verified from the package; the reviewer proposed to drop the month. Disposition: Rejected. The month is the print date of the issue in the bibliographic record: Mol. Phys. 3(2), 137–151, published 1960-03 (Crossref, which I read for this purpose). I checked the other dated entries of the table the same way: June 1962 (Can. J. Chem. 40(6), 1164–1175), January 1965 (J. Am. Chem. Soc. 87(2), 395–397) and May 1965 (87(9), 2045–2046 and 2046–2048). The date of 30 November 1964 carries the tag [secondhand] on the page.
- 2 [minor] The sentence that the abstract of Bader's 1962 paper "states the method and the prediction of reaction-coordinate symmetry" cannot be checked, because the abstract is not in the package. Disposition: Rejected. The page says that it rests on the abstract, as its tag [abstract] states. I checked the sentence against the public abstract record (OpenAlex): the abstract says that second-order perturbation theory determines how the electron density changes in a nuclear vibration, and that this predicts the symmetry of the reaction coordinate in unimolecular and bimolecular reactions.

## Full review (2026-12-11): Codex gpt-6-astra ultra

- **Why:** the maintainer asked on 2026-12-11 for a full Codex review of every new or changed page. Codex (gpt-6-astra, reasoning effort ultra, sandbox read-only) was given a scratch copy of the review package: the old and the new page, the difference, the record, the rules, the glossary, the earlier reviews, the data, the excerpts of the local primary texts and the text of the drawings. It could compute from the files and, as far as it could, look citations up.
- **Reviews:** 1. **Final verdict:** CHANGES REQUIRED (review 1).
- **Page read by the final review:** sha256 `fe50c23b1b60928d6c3f225dfcfe20ccb843f3ac0fe6212378597e31eba3f169`. The findings were applied or answered as listed, so the committed page differs from the bytes this review read. A second Codex review could not run (see below); the follow-up read by the Wolfram AI read the committed bytes.
- **Second review:** A second Codex review could not run: Codex's quota ended on 2026-12-11, and its runs answer that it is available again on 2026-12-18 at 22:23 CST. The maintainer's rule is that no review waits for Codex, so the Wolfram AI made the follow-up read below in its place. Codex has not read the changed page, and no retry was made before that date.
- **The reviewer could not check:** Independent reproduction of the electronic-structure calculations (PySCF unavailable; CI vectors, convergence logs and density matrices absent); the displaced energies and the step-size convergence behind the curvature; symmetry labels, overlaps and continuous tracking of the gray state; the full texts of several early references; the original scans behind the Bader excerpts; the destination pages and the site manifest; regeneration of the page from its historical generator, which still holds wording removed by the reviews.

### Review 1: CHANGES REQUIRED (page sha256 `fe50c23b1b60928d6c3f225dfcfe20ccb843f3ac0fe6212378597e31eba3f169`)

The displayed equations and recomputable numbers are correct, and the earlier review's requested corrections are substantially incorporated. Two interpretations still exceed the retained evidence: the symmetry and continuity assigned to the gray energy curve, and the definite local-maximum conclusion drawn from a single-step curvature estimate.

- 1 [blocking] Section 4: the gray curve is described as a singlet of another species that crosses the upper A_g curve, but the plotting code only picks the first saved singlet energy that differs from the two plotted A_g energies, so its symmetry and continuity are not established. Disposition: applied. The sentence now says that the gray curve connects the lowest saved singlet energy distinct from the plotted A_g energies at each geometry, that the sampled energies change order relative to the upper A_g curve, and that the symmetry and continuity of the gray branch were not established.
- 2 [blocking] Section 4: the square is called a maximum along d and the FCI ground state is said to pass through smoothly with a maximum there; the evidence is a one-step finite-difference estimate and a sampled scan. Disposition: applied. Now: negative at the reported step, consistent with a local maximum along d; and the sampled lowest FCI singlet energy is highest at the square. The numbers are unchanged.
- 3 [minor] The eyebrow, the footer and the link place the essay in Essays, whereas the package RULES.md said Benchmarks and worked examples. Disposition: not applied. The section is the maintainer's decision of 2026-12-11; the line of the package RULES.md that put every page in Benchmarks and worked examples was wrong for this page and is corrected for the second review.
- 4 [minor] Section 5: a closed-shell determinant is unchanged when its occupied orbitals are rotated among themselves; a unitary rotation can multiply it by an overall phase. Disposition: applied. The sentence now says unchanged up to an overall phase.

## Follow-up read after the Codex review (2026-12-11): Wolfram AI, gpt-5.4, focused on what changed since Codex read the page

- **Why:** A second Codex review could not run: Codex's quota ended on 2026-12-11, and its runs answer that it is available again on 2026-12-18 at 22:23 CST. The maintainer's rule is that no review waits for Codex, so the Wolfram AI made the follow-up read below in its place. Codex has not read the changed page, and no retry was made before that date. The Wolfram AI was given the text of the page now, the difference from the version that Codex read, the text of Codex's review, this record, the rules and the data of the earlier second read, and was asked to check that each Codex finding was resolved correctly and to review the changed text as new text. It reads inlined text only and runs nothing. The model is gpt-5.4, as the coordinator directed on 2026-12-11; a first submission to gpt-5-mini was superseded when that instruction arrived and is not recorded. The package held no personal name, e-mail address or path under the home directory (placeholders replace them in the scripts and logs).
- **Reads:** 1. **Final verdict:** PASS (read 1).
- **Page read by the final read:** sha256 `d7bf93c86f845732d8c324e67639eea7ddac11602a9ee0556e6c3fe36d1ce885`. No edit of the page followed this read.
- **The reviewer could not check:** XML parsing of the fragment and the existence of the link targets (nothing was run or opened); claims that depend on data/essay-bwh/page.py, which was not inlined; the drawings themselves (only their text was available).

### Read 1: PASS (page sha256 `d7bf93c86f845732d8c324e67639eea7ddac11602a9ee0556e6c3fe36d1ce885`)

Reviewer's summary: each Codex finding was checked against the record, the diff, the page and the supplied data; the two blocking Codex findings are resolved as recorded, the one rejected minor finding has a sound reason, and no new blocking problem was found in the changed text. The reviewer judged Codex findings 1, 2 and 4 resolved and the reason for not applying finding 3 sound, and recomputed from h4.json the curvature, the coupling term 2.7534, the offset of 4.96 eV from the lower restricted Hartree-Fock result and the smallest sampled gap.

- 1 [minor] 'At the square itself the quarter turn tells them apart.' is compressed; the reviewer proposes 'the computed quarter-turn symmetry distinguishes them'. Disposition: not applied. The sentence was not changed in this phase; it states the quarter-turn test of the square symmetry that the earlier reviews accepted, and the proposal is a matter of taste.

## Spelling pass (2026-12-11, after the full review)

Spelling only, and no change. The page, its figure sources and its assets were scanned by script for British forms by pattern, not by word list: -ise, -isation, -isable and -isably, -yse, -our, -re, doubled l as in the past tense of label and model, -wards, ae and oe, and a list of other British words; the British and American aspell dictionaries were compared as well. The snapshot of this page had 7 distinct British forms, all converted by the realignment; the scan of the text of the committed page finds none (every hit is an American word such as the plural of coefficient). No quotation or title of a cited work was touched.

## Numbers

No result is changed. The word "January" is removed; "1962", "1965" and the other dates are unchanged. Two numerals are added only as notation: "singlet 1" is repeated in a new sentence, and the subscript 0n labels the transition density. Notation (the superscript of J⁰, subscripts, section numbers) is not counted as a number.

## Open items

- The changes that follow the Codex round-1 findings were not reviewed by Codex; the Wolfram AI read the page with them applied (round 2: PASS).
- The [read] tags on Bader (1990) section 7.3 and Bader's 2011 autobiography were checked by the realigning agent against the maintainer's local copies; the package carries the two excerpts, so the second read can repeat the check.
- The FCI numbers rest on PySCF 2.15.0 scripts and output kept outside the repository (`build/handoff/essay-bwh/`); the energies behind the curvature estimate are not in the saved output.

## Mechanical checks, on the committed bytes

- The page parses as XML inside the builder's `<article-source>` wrapper, and a preview build of the page reports no problem.
- 4 of 5 inline drawings differ from the snapshot's (labels, wording or spelling; the plotted data are unchanged).
- The numeric tokens of the visible text equal the snapshot's, except as listed under Numbers.
- No exclamation mark, backtick, `mathvariant="bold"`, comment, local path, quotation mark or `wall` in the page; American spelling checked by script.
- Space and join checks (a letter or punctuation mark touching an inline tag; punctuation running into the next word): no new join.

## Material prepared for the reviewer

The old page, the new page, their difference, the earlier records and outputs, the rules, the glossary, the prompt and the sources below, in one folder per page (kept by the realigning agent; the data are not in the repository).

- `build/handoff/essay-bwh/` (not tracked by Git): `h4.py`, `h4_ag.py`, `h4.json`, `page.py`.
- Excerpts, in the review package, of the maintainer's local copies of Bader (1990), end of section 7.3 (printed pages 287 and 288), and Bader (2011), page 12433.

## Not verified

The Wolfram AI reviewer worked from the inlined text only (no web, no programs, no Lean, no PySCF), so statements about files not inlined, sources that were not supplied and the citation details that it could not confirm remain unverified, in the full review and in the second read. Codex read the package with its tools and could compute from the files; what it could not check is listed in its section. Gemini has not reviewed this version. The statements above about what was applied are the realigning agent's own, to be checked against the page and the diff.
