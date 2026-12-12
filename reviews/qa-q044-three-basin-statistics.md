# Independent Review: `qa-q044-three-basin-statistics`

- **Page:** `site/articles/qa-q044-three-basin-statistics.html` (`slug: qa-q044-three-basin-statistics`)
- **Reviewed source SHA-256:** `58397a235f2d962ab10fdea626987fdbca7c1a4fe9e53b32ec638b49d433b99e`
- **Reviewed:** 2026-12-07
- **Verdict:** **passed** for the exact finite mode-model claims, their scope, and markup.

## Mathematics and independent numerical audit

The article uses ordered, spin-summed (k)-particle densities with the falling-factorial normalization
\(\int \rho_k = N(N-1)\cdots(N-k+1)\). Its spin-orbital operator definitions use the same convention: the one-body trace is \(N\), and the ordered two-body trace is \(N(N-1)\). Integrating these densities over one region gives the factorial number moments; integrating the third density over three disjoint regions gives the mixed third count moment.

I independently enumerated the nine-mode, three-electron Fock basis with exact rational weights, applying fermionic creation and annihilation signs to every one- and two-body matrix element. Ensemble X contains 54 determinants with weight \(1/54\) each. Ensemble Y contains 27 determinants with weight \(2/81\) each and three determinants with weight \(1/9\) each. Both weights sum to one. The complete \(9\times9\) one-body matrices and all \(9^4\) ordered two-body matrix entries agree exactly. Their traces are 3 and 6; representative pair entries are \(1/9\) for two distinct modes in one region and \(2/27\) for modes in different regions.

The resulting joint count laws also match the article: X gives each permutation of \((2,1,0)\) probability \(1/6\); Y gives \((1,1,1)\) probability \(2/3\) and each of \((3,0,0),(0,3,0),(0,0,3)\) probability \(1/9\). Thus the one-region first and second moments agree, while the third regional moment is 3 versus \(11/3\), and \(\langle N_A N_B N_C\rangle\) is 0 versus \(2/3\). The mixed third cumulants are consequently 0 and \(2/3\). The displayed equalities and normalizations are correct.

## Scope, references, and markup

The conclusion is correctly limited to an abstract orthogonal-mode construction. It does not claim that these mode spaces are zero-flux basins of a molecule or that a molecular state exhibits this ambiguity. The Slater-determinant qualification distinguishes the one-region law, fixed by the restricted projector eigenvalues, from the joint law, which requires the multivariate counting function for the set of region projectors.

The article's exact fractions follow from its fully specified finite combinatorial construction, so no external numerical source is required. Its molecular comparison links to the `h2-bo` page, whose G6 pair-probability calculation is recorded as passed in `reviews/h2-bo.md`; that comparison is explicitly not used as evidence for the counterexample. The other internal links resolve to the Q&A index and particle-number-moments page.

The current HTML parses with `xml.etree.ElementTree`. The reviewed source has zero `!`, raw backticks, `mathvariant="bold"`, and `rgb()` occurrences.

The page remains marked `in-review` in `site.json`; this record reviews its present mathematical content and does not change the site manifest.

## Realignment (2026-12-11)

Realigned to the 1.11.0 message: the calculation supplies the fields; the action gives balance laws for every region and does not choose the regions; the selector determines the atoms (the selector postulate); the atomic properties, closure and L(Ω) among them, are reported as computed.

- **Page:** `site/articles/qa-q044-three-basin-statistics.html`, sha256 `80be3842ce9272d91edeef294c6de659f560bd97112aa415c84972175a2b2003`. Before realignment, at dev-1.11.0 `56981f8`: `58397a235f2d962ab10fdea626987fdbca7c1a4fe9e53b32ec638b49d433b99e`.
- **Changed:** The heading of section 1, a question (Which particle order measures a basin count?), is now a noun phrase; AIM for QTAIM in the title and footer.
- **Not changed:** Every equation, number and reference; the footer link and its label.
- **Author checks:** `python3 tools/build_site.py --preview` reports 0 problems; the source parses as XML. Against the base, the numeric tokens, the MathML blocks, and the `<svg>`, `<script>`, `<style>` and `<table>` blocks were compared: numeric tokens and all MathML blocks are identical. No `wall`, exclamation mark, British spelling, rhetorical question other than the opening, or `QTAIM` for the method remains in the prose.
- **Independent review:** full review done by the Wolfram AI, see the entry below. A quick diff check by a fresh Claude Sonnet 5.5 agent (low effort, 2026-12-11) returned FAIL on one point: rewording a section heading is more than a change of a name, term, spelling or link. No claim, number or equation changed.
- **Status:** `review.status` in `site.json` is not changed by this entry.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 1. **Final verdict:** PASS, no blocking finding (round 1). **sha256 of the page the final round read:** `80be3842ce9272d91edeef294c6de659f560bd97112aa415c84972175a2b2003`.
- **Reviewer's inputs:** Final round (round 1): the prompt; the page as readable text and as HTML; the page before realignment as readable text and as HTML; the diff, raw and readable; the record before and after the Realignment entry; and 11 shared files: AGENTS.md, the glossary (readable text), the surface naming, the HANDOFF Part 11 notes, the Lean files POSTULATES.md, STANDARD.md, SelectorDetermination.lean, and the readable text of the pages bg-punctured-greens, conventions, iqa-model, research-lagrangian-ga44. The outputs of every round are kept with the review package.
- **Round 1** (page sha256 `80be3842ce9272d91edeef294c6de659f560bd97112aa415c84972175a2b2003`): PASS. No findings.
- **Not checked by the reviewer:** The reviewer reads only the text inlined into its prompt. It cannot open links or run commands, so it did not run the Lean proofs, the C library or any script, and it did not open the cited publications; it checks numbers only against data in the package, and the package holds no wavefunction or run data. Citations were taken as the page states them.
- **Second read:** not required, because the realignment added or changed no mathematics: a section heading became a noun phrase and the abbreviation changed; no claim, equation or number was changed.
- **Status:** `review.status` in `site.json` is not changed by this entry.

## Focused read (2026-12-11): Codex round 3 not run (quota until 2026-12-18 22:23); focused Wolfram AI read instead

- **Reader:** Wolfram AI, gpt-5.4 through Wolfram AI Access (LLMSynthesize), by the review server; no run fell back to gpt-5-mini. Run 2026-12-11T23:35:54 (elapsed 26 s). **Verdict as returned:** PASS (no finding). **sha256 of the page read:** `80be3842ce9272d91edeef294c6de659f560bd97112aa415c84972175a2b2003`.
- **What was read:** the prompt (the message the page must fit, the writing rules, the proof-status rule of 2026-12-11 for release 1.11.0, seven reference points on the determination theorem, the selector field, attribution, fluxes, the action and the regions, closure and wording, and the flagged items below); the page as readable text; the readable-text diff since the page before the realignment of this release (commit 56981f8); and eight shared files with no personal name, e-mail address or path (conventions excerpts, the glossary as text, the surface naming, POSTULATES.md, SelectorDetermination.lean, STANDARD.md, the list of the 17 approved statements by name and date, and the statements of the dyadic Lean module). Every file was inlined; the header of the output lists none as left out. The review record, the earlier findings and their dispositions were not given.
- **What was asked (flagged items):** whether the page states or implies that the action defines, selects or chooses atoms (it does not); its statements on 'zero-flux basins of a particular molecule'; its scope statements and any credit to an author or work.
- **Confirmed by the reader:** Both items. The reader re-derived the finite-state counterexample (the one-region means, the second moments, the pair occupations and the differing third moments) and found the statement on a single Slater determinant consistent with determinantal counting statistics. Points R1, R2 and R4 to R7 match; R3 (the pointer to the H2 and HD page) carries no credit to check.
- **Findings and dispositions:**
- **Not checked by the reviewer:** the reviewer cannot open links or run commands, so it did not run Lean or any script and did not open the cited publications; credits and reference lines were judged from the page text, the shared files and its own knowledge. It could not open the page on H2 and HD to which the last sentence points.
- **Author checks after the read:** No page change followed from this read. No sentence of the page breaks the proof-status rule (a statement is called proved in Lean only if it is one of the 17 approved statements; none of the page's sentences claims that).
- **Status:** `review.status` in `site.json` is not changed by this entry.
