# Independent Review: `research-open-system-definitions` ("Which definitions of an open quantum subsystem suit the chemical Lagrangian ℒ_chem?")

- **Reviewer:** the Wolfram AI (gpt-5-mini through Wolfram AI Access), a model of a different family from the page's author (Claude); not a human review. Codex and Gemini have not reviewed this version. This record was prepared by the agent that realigned the page.
- **Status:** in-review. Wolfram AI full review (2026-12-11): 2 round(s), final verdict PASS. Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers: PASS. Codex, the first choice, was unavailable: its usage limit ends 2026-12-16 22:35 CST. The page stays in review for its numbers whatever the verdict of the second read: E2 and the finer rerun of E1 need new computation and are open.
- **Date prepared:** 2026-12-11
- **Page:** `site/articles/research-open-system-definitions.html`, sha256 `6aa02b47b3604af60de8d20ae10e52e92dfde49ec9159427ee939b4fed7b7a63` (the bytes to be reviewed).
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

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 2. **Final verdict:** PASS (round 2).
- **Page read by the final round:** sha256 `bd9c7aba5757b4610db69eb15a5525b283919aad338984e0bad704686d236e4e`. Finding 2 was applied after this round (one sentence added to a table caption); the page was not read again by the reviewer.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers:** PASS (1 read); page sha256 read `6aa02b47b3604af60de8d20ae10e52e92dfde49ec9159427ee939b4fed7b7a63`. The findings and their dispositions are in the section below.
- **The reviewer could not check:** A rerun of the scripts, libqtaim or PySCF; the citations, none of which was read in full (the page says so); the size of the no-pair edge term, which the page does not compute.

### Round 1: FAIL (page sha256 `2cf37b070320ea0acc615a5dfa20d49fe1b795248fd06e31a22eb74aa0c9b77b`)

The reviewer re-derived the identities K - G = -1/4 laplacian of rho and L = -1/4 times the flux of the density gradient, matched the numbers of the section 10 table for LiH, HeH+ and water to the JSON results, and confirmed the 0.0052 electron bound for the E basins and the counts of unconverged trajectories. It could not find the sources of five numbers of the prose and called three of them blocking; all five are in the working files of the study, which the package did not give the reviewer as readable text, and the round is repeated with them.

- 1 [blocking] The half-space example in LiH (z* = 1.1003 bohr from Li, 2.1897 electrons, a volume integral of K - G of 2.1e-8 hartree, and 0.0560 hartree for the integral over the plane of the absolute value of the z derivative of ρ, divided by 4) has no source in the supplied data. Disposition: Rejected. The numbers are in the working files of the study. The planes list of lih_plane.json, written by plane_check.py and printed in extra.log, holds z = 1.10025, N = 2.18969 and 0.055964 for that integral; its field L_volume holds 2.11e-8, which is the 2.1e-8 of the page. The package carried extra.log and plane_check.py, but the review driver inlines neither .log nor .py files, and lih_plane.json was left out because its plot grids are large. Round 2 carries a summary of the plane files without the grids, the logs and the scripts as text.
- 2 [blocking] The local maximum of 9.3e-7 electron per cubic bohr in the LiH tail has no source in the supplied data. Disposition: Rejected. extra.log lists the local maxima of ρ along the LiH axis tail ([-5.75, 9.2914e-07] is the largest), and lih_plane.json holds them as tail.extrema. This is the same gap as finding 1; round 2 carries them.
- 3 [blocking] The distance of 1.820 bohr from Li to the saddle of E in LiH has no source in the supplied data (the 1.346 bohr of the bond critical point is in lih.json). Disposition: Rejected. phi_saddle of lih_plane.json and extra.log give 1.82049 bohr, with 1.34620 bohr for the bond critical point. This is the same gap as finding 1; round 2 carries them.
- 4 [minor] "the two expressions above agree to 8.8e-7 hartree over all atoms" has no single file that shows the value. Disposition: Applied in part. The value is the largest of |L - L_from_grad_w| over the Hirshfeld atoms of the three molecules; it belongs to the oxygen atom of water (8.818e-7), and the other six atoms agree to 5.2e-8 or better. It follows from lih.json, hehp.json and h2o.json by the expression of the page generator. The sentence now says "to within 8.8e-7 hartree for every atom of the three molecules". The reviewer's file names are not used, because the page names no working file. Round 2 carries the derived value.
- 5 [minor] The counts of trajectories that did not converge should name the grid they belong to. Disposition: Applied in part. The counts are those of the finer runs that give the table rows for the density and the electric field of this study (the rho_fine and phi_fine entries of the results files). The sentence now says "of the ∇ρ and E runs of the table". The reviewer's reference to file names is not used.
- 6 [minor] The tag statement in the references (abstract and record tags, no primary text read) should be replaced by a statement that points to the checked primary source. Disposition: Rejected. The tag statement is the page's own statement of provenance, as the project requires: it says which citations rest on an abstract and which on a record only. The proposed text would say less, and would claim a check that was not made. Checking the citations is the task of the Gemini recheck.

### Round 2: PASS (page sha256 `bd9c7aba5757b4610db69eb15a5525b283919aad338984e0bad704686d236e4e`)

The reviewer re-derived the on-shell identities, the family of kinetic densities and the no-pair edge term, matched the table entries for LiH, HeH+ and water to the JSON results, and found every number of the prose that round 1 could not trace (the half-space example, the tail maximum, the E saddle distance and the Hirshfeld agreement) in the files now supplied; no blocking finding remains and two minor findings concerned wording.

- 1 [minor] The tag statement in the references leaves some attributions resting on abstracts or records; the reviewer proposed to say that the primary texts were not read in full and that a reference entry indicates where a claim depends on a primary text. Disposition: Rejected. The statement on the page is complete: it says what each tag means and that no primary text was read for this page. The proposed text would weaken the last statement to "not in full", which is not what happened, and would promise a note in the entries that they do not carry. Checking the citations is the task of the Gemini recheck.
- 2 [minor] The column header "ΣN − N" is terse; replace it by "Σ N(atom) − N(molecule)". Disposition: Applied in part. The header stays, because the prose of section 10 uses the same symbol, and the caption of the table now defines it: the sum of the atomic populations minus the number of electrons of the molecule, and ΣL as the sum of the L(Ω) over all atoms.

## Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers

- **Why:** the second read of these pages was planned for Gemini, after 2026-12-12 20:48 CST. On 2026-12-11 the maintainer decided that no review waits for Gemini or Codex, so the Wolfram AI made it. It was asked to check only the numbers and the citations, with the data files, the excerpts of the local primary texts that the author read, the text of the drawings and the record inlined.
- **Reads:** 1. **Final verdict:** PASS (read 1).
- **Page read by the final read:** sha256 `6aa02b47b3604af60de8d20ae10e52e92dfde49ec9159427ee939b4fed7b7a63`. The page was not changed after this read.
- **Status:** the page stays in review for its numbers whatever the verdict: E2 and the finer rerun of E1 need new computation and are open.
- **The reviewer could not check:** The references against their primary texts (none was read, as the page says); a rerun of libqtaim, PySCF or the scripts. The open items E2 and the finer rerun of E1 are not touched by this read.

### Read 1: PASS (page sha256 `6aa02b47b3604af60de8d20ae10e52e92dfde49ec9159427ee939b4fed7b7a63`)

The reviewer traced every number of the prose (the half-space example, the saddle and bond-point distances, the sphere arc, the E-basin deviations, the closure residuals, the unconverged counts, the tail maximum, the Hirshfeld agreement), the table of section 9 (from the eigenvalue lists) and the table of section 10, with the definitions in its caption, to the JSON results, the derived quantities and the logs, and found no numeric error; one minor finding repeated the point on the reference tags.

- 1 [minor] The tag statement in the references says that no primary text was read, so the package cannot support the references; the reviewer proposed to supply excerpts or to record that a later recheck is required. Disposition: Rejected. The statement is the page's own statement of provenance, and no excerpt can be supplied, because no primary text was read. For this read I checked the four entries that carry a DOI against the public bibliographic records (Crossref): Nasertayoob and Shahbazian, Int. J. Quantum Chem. 109(4), 726–732 (published online in 2008, in the volume of 2009), Martín Pendás and Hernández-Trujillo, J. Chem. Phys. 137, 134101 (2012), Mata, Molins and Espinosa, J. Phys. Chem. A 111, 9859–9870 (2007), and Goli and Shahbazian, Theor. Chem. Acc. 131, 1208 (2012); all four agree with the page. The other entries are tagged [abstract] or [record] on the page.

## Spelling pass (2026-12-11, after the full review)

Spelling only, and no change. The page, its figure sources and its assets were scanned by script for British forms by pattern, not by word list: -ise, -isation, -isable and -isably, -yse, -our, -re, doubled l as in the past tense of label and model, -wards, ae and oe, and a list of other British words; the British and American aspell dictionaries were compared as well. The snapshot of this page had 4 distinct British forms, all converted by the realignment; the scan of the text of the committed page finds none (every hit is an American word such as the plural of coefficient). No quotation or title of a cited work was touched.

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
- Added for round 2 of the Wolfram AI review, because round 1 could not find five numbers of the prose (the review driver reads no `.log` or `.py` files, and `lih_plane.json` was left out for its size): the logs and scripts as `.txt` copies, `plane-summaries.json` (the keys of the three `*_plane.json` files other than the plot grids) and `derived-quantities.json` (the aggregates quoted in sections 8 and 10, computed with the expressions of `page.py`). The numbers of the prose are: the half-space example (`planes` of `lih_plane.json`, from `plane_check.py`, and `extra.log`), the tail maximum (`tail.extrema`), the saddle of E (`phi_saddle`), the Hirshfeld agreement (`hirshfeld` blocks of the three JSON results) and the unconverged counts (`unconverged_trajectories`).

## Not verified

The Wolfram AI reviewer worked from the inlined text only (no web, no programs, no Lean, no PySCF), so statements about files not inlined, sources that were not supplied and the citation details that it could not confirm remain unverified, in the full review and in the second read. Gemini and Codex have not reviewed this version. The statements above about what was applied are the realigning agent's own, to be checked against the page and the diff.
