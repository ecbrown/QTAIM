# Independent Review: `qa-functional-group` ("What is a functional group, and why is it important to chemistry?")

- **Reviewer:** the Wolfram AI (gpt-5-mini through Wolfram AI Access: a full review, a second read of the numbers and citations and a follow-up read after the Codex review) and Codex (gpt-6-astra, ultra: a full review), models of different families from the page's author (Claude); not a human review. Gemini has not reviewed this version. This record was prepared by the agent that realigned the page.
- **Status:** in-review. Wolfram AI full review (2026-12-11): 3 round(s), final verdict PASS. Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers: PASS. Full review (2026-12-11): Codex gpt-6-astra ultra: CHANGES REQUIRED (1 review); a second Codex review could not run (quota, until 2026-12-18 22:23 CST); follow-up read by the Wolfram AI after the Codex review: PASS.
- **Date prepared:** 2026-12-11
- **Page:** `site/articles/qa-functional-group.html`, sha256 `20737269115914943c8b20062cb47414c0a7b9b5aa8f1c06e38701212132041b` (the bytes to be reviewed).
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

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 3. **Final verdict:** PASS (round 3).
- **Page read by the final round:** sha256 `29b54cddb91bc79f4ec2ae5c74166088949c65011dc0115aac7888e1259b075b`. The page was not changed after this round by a review finding. A spelling pass over all nine pages follows, recorded separately as spelling only.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers:** PASS (2 reads); page sha256 read `d93a73728715191eecfcead543a215afaa62b06910b7fc56ff97c96f421ed51c`. The findings and their dispositions are in the section below.
- **The reviewer could not check:** Recomputation with the current default integrator (needs the library and the wavefunctions); stationarity without density fitting; the PySCF and geomeTRIC versions and any rerun; library behavior beyond the supplied header and history excerpt.

### Round 1: PASS (page sha256 `74e4eec80b024a842e198f97b2f15d953daf687976a710d122b957bc7ac0bcb4`)

The reviewer re-derived the additivity and dipole formulas and the proportional energy assignment, reproduced the group tables from the supplied basin results, and found the citations correct; two minor findings remained.

- 1 [minor] "The library's default whole-molecule integrator is now the Biegler–König natural-flow integrator, and the values here were not recomputed with it." has no provenance in the package. Disposition: Applied. The sentence now names the function (`qtaim_integrate_density_basins`) and says that later releases integrate every in-basin segment of each ray; the package for the next round carries the public header's comment on the default integrator and the commit history that separates 1.5.0 (first segment only) from the later all-segments integration. The suggested wording "(claim: libqtaim changelog or source)" was not used.
- 2 [minor] "The PySCF and geomeTRIC versions were not recorded." should add an instruction on recording versions. Disposition: Rejected. An instruction for future practice does not belong in the page. The gap is stated on the page and cannot be closed after the fact (the versions are not to be inferred from another installation).

### Round 2: PASS (page sha256 `32364afc547f8c46e7a060fb8c32dd17d971f12c0a6b41a5b4a1f2a466c58f52`)

The reviewer re-derived the additivity, dipole and proportional-energy steps, reproduced the group tables, the methylene increments, the closure table and the methanol refinement from the supplied data, confirmed the integrator statements from the history and header excerpt and the Bader attributions from the section excerpts; four minor findings remained.

- 1 [minor] "The PySCF and geomeTRIC versions were not recorded." should add that versions should be recorded for reproducibility. Disposition: Rejected. Same finding as in round 1: advice for future practice does not belong in the page, and the gap is stated and cannot be closed after the fact.
- 2 [minor] The charge formula q(g) = sum Z - integral over g of rho has an ambiguous summation index. Disposition: Applied. The sum now runs explicitly over the atoms of the group.
- 3 [minor] "atoms-in-molecules partition" is hyphenated, against the project's wording. Disposition: Applied. The opening question now reads "How does the analysis of atoms in molecules define a functional group, ...", which keeps the term and drops the hyphenated compound.
- 4 [minor] "volume inside the density envelope" is less explicit than the tables. Disposition: Applied. It now reads "volume inside the ρ = 0.001 a.u. envelope", the value of the tables.

### Round 3: PASS (page sha256 `29b54cddb91bc79f4ec2ae5c74166088949c65011dc0115aac7888e1259b075b`)

This round read the page with the three small edits of round 2, including the rewritten first sentence of the lede. The reviewer re-derived the additivity step, the dipole decomposition and the proportional-energy assignment, reproduced representative table entries (the methanol CH3 group, the methylene increments, the closure table) from the supplied data, and confirmed the integrator statements from the library history and header excerpt; one minor finding repeated the point of rounds 1 and 2.

- 1 [minor] "The PySCF and geomeTRIC versions were not recorded." should add an instruction to record program names and versions alongside the input files. Disposition: Rejected. Same finding as in rounds 1 and 2. The sentence states a gap that cannot be closed later, because the versions cannot be inferred from another installation; advice for future practice does not belong in the page.

## Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers

- **Why:** the second read of these pages was planned for Gemini, after 2026-12-12 20:48 CST. On 2026-12-11 the maintainer decided that no review waits for Gemini or Codex, so the Wolfram AI made it. It was asked to check only the numbers and the citations, with the data files, the excerpts of the local primary texts that the author read, the text of the drawings and the record inlined.
- **Reads:** 2. **Final verdict:** PASS (read 2).
- **Page read by the final read:** sha256 `d93a73728715191eecfcead543a215afaa62b06910b7fc56ff97c96f421ed51c`. The page was not changed after this read.
- **The reviewer could not check:** The entries tagged [record] against the papers themselves, and the IUPAC entry against the Gold Book page (the author checked bibliographic records and search results, which are not inlined); a rerun of libqtaim or PySCF.

### Read 1: PASS (page sha256 `29b54cddb91bc79f4ec2ae5c74166088949c65011dc0115aac7888e1259b075b`)

The reviewer reproduced representative rows of the group tables (the methyl groups of acetaldehyde and methanol, the methylene rows), the methylene increments, the closure table and the methanol refinement from the supplied data, and found the integrator statements and the two Bader sections supported by the excerpts; eight minor findings concerned the entries tagged [record], the attribution to Mezey and to Riess and Münch, and the wording of the IUPAC definition.

- 1 [minor] The paragraph that attributes the holographic theorem to Mezey and a treatment of bounded systems to Riess and Münch rests on entries tagged [record] with no supporting excerpt; the reviewer proposed to hedge the whole paragraph. Disposition: Applied in part. I read the bibliographic records of both papers for this purpose. Mezey's paper is "The holographic electron density theorem and quantum similarity measures", Mol. Phys. 96, 169–178 (1999); its abstract opens by asking how much information about the complete molecule is present in a part of the molecule, which is the subject of the theorem, so the statement of the theorem stays. The Riess and Münch paper is "The theorem of Hohenberg and Kohn for subdomains of a quantum system", Theor. Chim. Acta 58, 295–300 (1981). The page said that they "treated bounded quantum systems", which the title does not say; the sentence now says that they extended the theorem of Hohenberg and Kohn to subdomains of a quantum system. The reviewer's hedged replacement is not used, because it would turn a theorem into an interpretation.
- 2 [minor] "J. Am. Chem. Soc. 109, 985 and 1001 (1987)" gives two page numbers; perhaps two items. Disposition: Rejected. It is two papers, and the entry names both by their first pages: part 1 (pages 985–1001) and part 2 (pages 1001–1012) of "Theoretical analysis of hydrocarbon properties" by Wiberg, Bader and Lau, J. Am. Chem. Soc. 109(4), February 1987 (Crossref).
- 3 [minor] Bader et al., J. Chem. Phys. 87, 1142 (1987): no excerpt, cannot confirm. Disposition: Rejected. The entry is correct: R. F. W. Bader, A. Larouche, C. Gatti, M. T. Carroll, P. J. MacDougall and K. B. Wiberg, "Properties of atoms in molecules: Dipole moments and transferability of properties", J. Chem. Phys. 87, 1142–1152 (1987) (Crossref). The tag [record] says that the page rests on the record, and no sentence depends on a reading of the paper.
- 4 [minor] Riess and Münch, Theor. Chim. Acta 58, 295 (1981): cannot confirm the details or the attribution. Disposition: Applied in part. See finding 1. The entry is correct (pages 295–300).
- 5 [minor] Mezey, Mol. Phys. 96, 169 (1999): cannot confirm the attribution of the holographic theorem. Disposition: Rejected. See finding 1. The entry is correct (volume 96, issue 2, pages 169–178), and the name of the theorem is the title of the paper.
- 6 [minor] The IUPAC Gold Book entry F02555 cannot be fetched from the package, so its wording cannot be checked. Disposition: Applied. The entry defines a functional group as an atom, or a group of atoms, that has similar chemical properties whenever it occurs in different compounds; its source is PAC 66, 1077 (1994). The Gold Book site refused my fetch, and I read the entry through search results. The page had put its own wording under the IUPAC attribution: "linked atoms", the three examples and "recognizably the same way in many molecules". The attributed sentence now follows the entry, and the page's own meaning of a group (a set of linked atoms, such as a hydroxyl, a carbonyl or a methyl) is a separate sentence.
- 7 [minor] "The PySCF and geomeTRIC versions were not recorded." is correct as stated; the reviewer says that no fix is required. Disposition: Not applied. Nothing to apply.
- 8 [minor] The methanol convergence numbers match the data; the reviewer says that no fix is required. Disposition: Not applied. Nothing to apply.

### Read 2: PASS (page sha256 `d93a73728715191eecfcead543a215afaa62b06910b7fc56ff97c96f421ed51c`)

This read had the page with the IUPAC sentence and the Riess and Münch sentence reworded. The reviewer again recomputed the group tables, the methylene increments and the closure table from the data and found them correct, accepted that the Riess and Münch sentence matches the title of the paper, and raised three minor findings that repeat the earlier point about the entries tagged [record].

- 1 [minor] The entries tagged [record] (Wiberg, Bader and Lau; Bader and others; Riess and Münch; Mezey) have no excerpt in the package; the reviewer proposed to append "[record — bibliographic record only; supporting excerpt not supplied in data/sources/]" to each. Disposition: Rejected. The tag [record] says that the page rests on the bibliographic record; the proposed text would describe the review package, not the page. The bibliographic details of these entries were checked against public bibliographic records in the first read.
- 2 [minor] The IUPAC entry has no excerpt in data/sources/, so its wording cannot be checked. Disposition: Rejected. The sentence now follows the entry: an atom, or a group of atoms, that has similar chemical properties whenever it occurs in different compounds. I read the entry through search results, because the Gold Book site refused my fetch, so I have no verbatim excerpt to supply; the tag stays [record].
- 3 [minor] The Riess and Münch sentence matches the title of the paper, but no excerpt supports it. Disposition: Rejected. The sentence says only what the title of the paper says (the theorem of Hohenberg and Kohn for subdomains of a quantum system), and the tag [record] says that nothing more is claimed.

## Full review (2026-12-11): Codex gpt-6-astra ultra

- **Why:** the maintainer asked on 2026-12-11 for a full Codex review of every new or changed page. Codex (gpt-6-astra, reasoning effort ultra, sandbox read-only) was given a scratch copy of the review package: the old and the new page, the difference, the record, the rules, the glossary, the earlier reviews, the data, the excerpts of the local primary texts and the text of the drawings. It could compute from the files and, as far as it could, look citations up.
- **Reviews:** 1. **Final verdict:** CHANGES REQUIRED (review 1).
- **Page read by the final review:** sha256 `d93a73728715191eecfcead543a215afaa62b06910b7fc56ff97c96f421ed51c`. The findings were applied or answered as listed, so the committed page differs from the bytes this review read. A second Codex review could not run (see below); the follow-up read by the Wolfram AI read the committed bytes.
- **Second review:** A second Codex review could not run: Codex's quota ended on 2026-12-11, and its runs answer that it is available again on 2026-12-18 at 22:23 CST. The maintainer's rule is that no review waits for Codex, so the Wolfram AI made the follow-up read below in its place. Codex has not read the changed page, and no retry was made before that date.
- **The reviewer could not check:** Fresh electronic-structure calculations and basin integrations, final-state stationarity, frequency stability and the original PySCF and geomeTRIC versions; rigorous error bounds for individual groups and the completeness of the critical-point searches; the underlying Lean determination proof and the library implementation; the complete original texts of Riess and Münch, Mezey, Wiberg (part 1) and the dipole paper, and the original scan of the Bader excerpts; the existence and contents of the linked pages.

### Review 1: CHANGES REQUIRED (page sha256 `d93a73728715191eecfcead543a215afaa62b06910b7fc56ff97c96f421ed51c`)

The displayed tables and numerical figures reproduce from the supplied data. Blocking issues remain in the interpretation of virial scaling, the scope of a cited theorem, and claims about numerical agreement and Hartree-Fock polarity.

- 1 [blocking] Section 2: the virial scaling is a convention that 'distributes a small basis error'; it distributes the molecular virial discrepancy and says nothing about the size of the basis error. Disposition: applied. The clause is removed; the sentence says only that the scaling is a convention for the finite-basis states used here.
- 2 [blocking] Section 5: Riess and Münch extended the Hohenberg-Kohn theorem to subdomains of a quantum system; the publisher's abstract restricts the result to bounded systems. Disposition: applied. Now 'subdomains of bounded quantum systems'. The Wolfram second read had removed 'bounded'; it is restored on the strength of the publisher abstract that Codex read.
- 3 [blocking] Section 6: 'Restricted Hartree-Fock overstates bond polarity relative to correlated densities'; no correlated calculation was made, and the literature supports a tendency of dipole magnitudes, not a universal inequality. Disposition: applied. The clause now says that restricted Hartree-Fock omits electron correlation and that no correlated calculation was made.
- 4 [blocking] Section 4: the propanol methyl 'matches the alkane methyl charge at the present precision'; the differences from propane, butane and pentane exceed the displayed resolution, and closure residuals do not bound individual group errors. Disposition: applied. Now: numerically close to the methyl charges in propane, butane and pentane, although the uncertainty of each group charge has not been bounded.
- 5 [minor] Construction caption: 'No reference molecule, basis function or fitted radius enters after the density is known' mixes defining the region with computing its properties; the kinetic density needs the orbitals. Disposition: applied. The caption says that the region is defined from the density without reference molecules or fitted radii and that each property is integrated from its own computed density.
- 6 [minor] Section 4: the methyl volumes range 'from 210.9 to 211.5 bohr^3' over the displayed representatives; the omitted equivalent propane methyl sums to 211.61 bohr^3 (propane.b32.json). Disposition: applied. The sentence now says that the tabulated methyl volumes range from 210.9 to 211.5 bohr^3. No number changed and the omitted equivalent group was not added.
- 7 [minor] Section 1: the definition of a functional group reproduces the IUPAC wording almost verbatim, against the no-quotation rule. Disposition: applied. Reworded as: a functional group is defined by the similar chemical behavior of an atom or a group of atoms across different compounds (IUPAC Compendium of Chemical Terminology).
- 8 [minor] Section 4: 'Chemical accuracy is 0.0016 hartree' gives neither a source nor the conventional status of the value. Disposition: applied in part. The sentence now calls it a conventional target for thermochemical accuracy of about 0.0016 hartree. The two suggested sources are not added: a realignment adds no reference, and neither is among the references the author checked.

## Follow-up read after the Codex review (2026-12-11): Wolfram AI, gpt-5.4, focused on what changed since Codex read the page

- **Why:** A second Codex review could not run: Codex's quota ended on 2026-12-11, and its runs answer that it is available again on 2026-12-18 at 22:23 CST. The maintainer's rule is that no review waits for Codex, so the Wolfram AI made the follow-up read below in its place. Codex has not read the changed page, and no retry was made before that date. The Wolfram AI was given the text of the page now, the difference from the version that Codex read, the text of Codex's review, this record, the rules and the data of the earlier second read, and was asked to check that each Codex finding was resolved correctly and to review the changed text as new text. It reads inlined text only and runs nothing. The model is gpt-5.4, as the coordinator directed on 2026-12-11; a first submission to gpt-5-mini was superseded when that instruction arrived and is not recorded. The package held no personal name, e-mail address or path under the home directory (placeholders replace them in the scripts and logs).
- **Reads:** 1. **Final verdict:** PASS (read 1).
- **Page read by the final read:** sha256 `20737269115914943c8b20062cb47414c0a7b9b5aa8f1c06e38701212132041b`. No edit of the page followed this read.
- **The reviewer could not check:** Whether the IUPAC Gold Book entry and the publisher abstract of Riess and Münch say what the page now says (no web access); fresh electronic-structure calculations, basin integrations or a stationarity check; the contents of the linked pages.

### Read 1: PASS (page sha256 `20737269115914943c8b20062cb47414c0a7b9b5aa8f1c06e38701212132041b`)

Reviewer's summary: the changed passages match the stated fixes, and the changed numerical and mathematical claims are supported by the tables and the data or properly limited; no blocking issue remains in the changed text. The reviewer judged Codex findings 1 to 6 and 8 resolved and finding 7 not fully resolved (a minor writing point), and checked the propanol methyl charge against the alkane methyls and the methyl volume range against the tables.

- 1 [minor] 'A functional group is defined by the similar chemical behavior of an atom or a group of atoms across different compounds' still tracks the IUPAC wording closely; the reviewer proposes 'In chemistry, a functional group is identified by the similar chemical behavior of an atom or set of atoms across different compounds.' Disposition: not applied. The sentence is an attributed paraphrase (the Compendium is named in the parentheses) and has no quotation marks; a definition cannot be restated much further without changing its meaning, and Codex asked only that the wording not be near-verbatim. The maintainer may prefer to cite the entry without restating it.

## Spelling pass (2026-12-11, after the full review)

Spelling only, and no change. The page, its figure sources and its assets were scanned by script for British forms by pattern, not by word list: -ise, -isation, -isable and -isably, -yse, -our, -re, doubled l as in the past tense of label and model, -wards, ae and oe, and a list of other British words; the British and American aspell dictionaries were compared as well. The snapshot of this page had 10 distinct British forms, all converted by the realignment; the scan of the text of the committed page finds none (every hit is an American word such as the plural of coefficient). No quotation or title of a cited work was touched.

## Numbers

None added or removed. The value ρ = 0.001 a.u. of the density envelope, given in the figure and table captions, is stated once more in the additivity table of section 4 (round 2 of the Wolfram AI review). Notation (the superscript of J⁰, subscripts, section numbers) is not counted as a number.

## Open items

- The changes made after the Codex round 1 (listed above) were read by the Wolfram AI reviewer; they are also for the second read.
- The PySCF and geomeTRIC versions were not recorded; they cannot be inferred from another installation.
- The basin results come from the ray integrator of libqtaim 1.5.0 and were not recomputed with the current default (natural flow).
- Stationarity of the wavefunctions without density fitting was not checked.
- Codex review, finding 8: two sources for the conventional thermochemical-accuracy target (an arXiv paper and the NIST unit table) were suggested and not added; a realignment adds no reference.
- Codex review, finding 6: the equivalent propane methyl (211.61 bohr³ in `propane.b32.json`) lies outside the printed range of methyl volumes; the page now says that the range is that of the tabulated groups.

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

The Wolfram AI reviewer worked from the inlined text only (no web, no programs, no Lean, no PySCF), so statements about files not inlined, sources that were not supplied and the citation details that it could not confirm remain unverified, in the full review and in the second read. Codex read the package with its tools and could compute from the files; what it could not check is listed in its section. Gemini has not reviewed this version. The statements above about what was applied are the realigning agent's own, to be checked against the page and the diff.
