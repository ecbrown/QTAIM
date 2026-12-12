# Independent Review: `qa-lean` ("Can everything here be proven with Lean?")

- **Reviewer:** the Wolfram AI (gpt-5-mini through Wolfram AI Access), a model of a different family from the page's author (Claude); not a human review. Codex and Gemini have not reviewed this version. This record was prepared by the agent that realigned the page.
- **Status:** in-review. Wolfram AI full review (2026-12-11): 1 round(s), final verdict PASS. Gemini recheck: after 2026-12-12 20:48 CST. Codex, the first choice, was unavailable: its usage limit ends 2026-12-16 22:35 CST.
- **Date prepared:** 2026-12-11
- **Page:** `site/articles/qa-lean.html`, sha256 `6cba89f0403d2843708c2332ee2d0789ff99c4d8cff348c096bb066f80f31d0c` (the bytes to be reviewed).
- **Starting version:** the snapshot page at commit `56981f8`, sha256 `4780de121d45c77d7cc85494de236b2110cc980ebde29e2eb03f4a2a278a277f`.
- **Section:** the Questions section ("Quaestiones") (`site.json` section `questions`).

## What the realignment changed

- Section: the page is framed for the Questions section ("Quaestiones"); the eyebrow, the footer and the section link name it (`../questions/`); the title suffix is AIM.
- Opening: the lede begins with a neutral question and then says how the page proceeds.
- Wording: atoms in molecules (AIM) for the method, QTAIM only for the library or Bader's theory by its published name; American English; names for postulates, theorems and requirements; no quotation marks; no surface or boundary called a wall.
- The page is brought up to the current `lean/` tree. The state of the 14 statements shown is now as `lean/STATEMENTS.md` records it: all are supporting statements, proposed; the table of part 7 says so; the count of 173 theorems is removed.
- Part 4 is retitled "Four Results Read Closely" and says that supporting statements are not cited as results under the proof standard; the headline statements and their states are pointed to in `lean/HEADLINES.md`. The page states no approval itself.
- The row on Poincaré–Hopf says the project proves a version for three-space under stated hypotheses (a headline statement in `lean/HEADLINES.md`) while Mathlib has none; the chain rule for the Hessian is pointed to in `lean/QtaimProofs/CoreHessianChange.lean`.
- The row "Definition" becomes "Postulate": the atoms are the basins of the selector field (the selector postulate); the determination of the atoms is named as a deduction for which Lean accepts a proof in `lean/QtaimProofs/SelectorDetermination.lean`; it is not among the approved headline statements, and the page does not cite it as a result.
- Section 4.4 says that the vanishing of the Dirac Lagrangian on solutions does not choose regions: the action supplies balance laws for every region and the selector determines the atoms.
- Part 6 is retitled "What Mathlib Contains"; the footer is new.

## Earlier review (2026-12-04, two rounds, `changes required`; Claude as the reviewer), on the snapshot page sha256 `4780de121d45...`.

- F1 ("none has been approved yet" is false). Corrected: the page no longer says it; it points to `lean/HEADLINES.md`.
- F2 (five of the 14 shown are "headline"). Corrected: all 14 are supporting in `lean/STATEMENTS.md`.
- F3 ("all 173 theorems"). Count removed.
- F4 (further statements "proposed"). Sentence rewritten to point to `lean/HEADLINES.md` and `lean/STATEMENTS.md`.
- F5 (the chain-rule step "is not part of these files"). Corrected, pointing to `CoreHessianChange.lean`.
- F6 and F7 ("Lean accepts a proof" of statements that are not approved; card and description). The framing, the part 4 title, the card and the description now call them supporting results read for how Lean statements are written. Whether showing supporting statements at this length complies with rule 2 of `lean/STANDARD.md` is for the maintainer; the page does not claim an exception.
- Round 1 of the same review (R1 to R6: the Poincaré–Hopf hypothesis, self-containedness, the box-versus-basin callout, an arXiv title, the axioms belonging to Lean, a file-name rule) was recorded as applied before the snapshot. Not rechecked here.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 1. **Final verdict:** PASS (round 1).
- **Page read by the final round:** sha256 `4ed4e6731abf1c4a5ab0418ebca27c7a518b368f3bbb381435c5f79e7ab9fce0`. Finding 1 was applied after this round; the page was not read again by the reviewer.
- **Gemini recheck:** after 2026-12-12 20:48 CST.
- **The reviewer could not check:** The Mathlib source and the web searches of part 6 (no network or checkout); a run of `lake env lean --run Check.lean --verify`; the arXiv preprint and the Physlib and Lean-project pages cited in part 6; facts about the live Mathlib tree at the pinned commit.

### Round 1: PASS (page sha256 `4ed4e6731abf1c4a5ab0418ebca27c7a518b368f3bbb381435c5f79e7ab9fce0`)

The reviewer re-derived the four results from the inlined Lean sources (the kinetic identity, rank and signature under congruence, the box flux identities and the Dirac Lagrangian on solutions), matched the 14 axiom lines and the class and state of the 14 statements to the supplied extracts, and found no blocking problem; three minor findings concerned dated searches and the build command.

- 1 [minor] The sentence on the Mathlib reading and the web search of 4 December 2026 should say that the searches were not repeated. Disposition: Applied. The sentence now ends "both on 4 December 2026; neither was repeated when this page was last revised." The reviewer's wording was "not repeated for the present realignment"; a claim that nothing was repeated since 4 December could not be checked, so the page states only what is known: that the realignment did not repeat them.
- 2 [minor] Add "see the date of the searches above" to the sentence on the weakness of a search that finds nothing. Disposition: Rejected. The date is already stated in the sentence before it, and finding 1 now says the searches were not repeated; the extra clause would only repeat it.
- 3 [minor] After the command `lake env lean --run Check.lean --verify`, add that this review did not run it. Disposition: Rejected. The page already tells the reader to run the command in lean/. That the reviewer did not run it belongs to the record (it lists the missing fresh build as an open item), not to the page.

## Spelling pass (2026-12-11, after the full review)

Spelling only, and no change. The page, its figure sources and its assets were scanned by script for British forms by pattern, not by word list: -ise, -isation, -isable and -isably, -yse, -our, -re, doubled l as in the past tense of label and model, -wards, ae and oe, and a list of other British words; the British and American aspell dictionaries were compared as well. The snapshot of this page had 3 distinct British forms, all converted by the realignment; the scan of the text of the committed page finds none (every hit is an American word such as the plural of coefficient). No quotation or title of a cited work was touched.

## Numbers

Removed: "173" (stale count). None added. Notation (the superscript of J⁰, subscripts, section numbers) is not counted as a number.

## Open items

- No fresh Lean build was run (`lake env lean --run Check.lean --verify`); the 14 axiom lines were compared with `lean/axioms.txt`, and class and state with `lean/STATEMENTS.md`, by script.
- Part 6 (Mathlib file names and the web searches) is dated 2026-12-04 and was not repeated.
- The pointer to the determination statement (`SelectorDetermination.lean`), which is not an approved headline statement, may be dropped if the maintainer prefers that the page mention only approved statements.
- The Lean code blocks are as at the snapshot; their match with `lean/QtaimProofs/{KineticIdentity,Inertia,BoxFlux,Dirac}.lean` is to be checked by the reviewer.

## Mechanical checks, on the committed bytes

- The page parses as XML inside the builder's `<article-source>` wrapper, and a preview build of the page reports no problem.
- 0 of 0 inline drawings differ from the snapshot's (labels, wording or spelling; the plotted data are unchanged).
- The numeric tokens of the visible text equal the snapshot's, except as listed under Numbers.
- No exclamation mark, backtick, `mathvariant="bold"`, comment, local path, quotation mark or `wall` in the page; American spelling checked by script.
- Space and join checks (a letter or punctuation mark touching an inline tag; punctuation running into the next word): no new join.

## Material prepared for the reviewer

The old page, the new page, their difference, the earlier records and outputs, the rules, the glossary, the prompt and the sources below, in one folder per page (kept by the realigning agent; the data are not in the repository).

- `lean/` of this checkout: `STANDARD.md`, `README.md`, `HEADLINES.md`, `STATEMENTS.md`, `POSTULATES.md`, `approvals.json`, `axioms.txt`, the toolchain pin, and the modules `KineticIdentity`, `Inertia`, `BoxFlux`, `Dirac`, `CoreComplexKinetic`, `CoreHessianChange`, `TopologyPoincareHopf`, `SelectorDetermination`. Mathlib's source for the pinned release is read from `lean/.lake/packages/mathlib` (not tracked).

## Not verified

The Wolfram AI reviewer worked from the inlined text only (no web, no programs, no Lean, no PySCF), so citations, numbers outside the package and every statement about files not inlined remain for the Gemini recheck. The statements above about what was applied are the realigning agent's own, to be checked against the page and the diff.
