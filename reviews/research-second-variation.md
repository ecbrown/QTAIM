# Review: research-second-variation (is the zero-flux surface a stable stationary choice?)

**Verdict: passed** (2026-12-05), by an independent AI reviewer agent, for `dev-site-second` `2b85612` (research code
rfwb `dccf9fb`) with the changes of that review applied (reviews/site-second-2026-12-05.md).

## Checked

- Mathematics re-derived: the one-dimensional second variation; the second variations of both forms on a fixed region;
  the natural condition and its sign, with and without a node (the node case by the Neumann ground state); the
  moving-wall formula and the retracking identity; the zero-flux first and second variations; the transport equations
  to second order; the layer asymptotics for general walls and the tilted-wall construction; the net-flux
  indeterminacy; the symmetry argument against a functional of the wall; the Steiner and tube formulas and the
  offset derivative formula; the wall equation, recursion and radius of convergence of the offset plane.
- The research checks rerun: 300 of 300 pass, with results identical to the committed ones; the page generator
  reproduces the committed article.
- Independently recomputed with the reviewer's own formulas and quadrature: the hydrogen-ball values; the offset-plane
  and curved-sheet second and third variations, splits, layers, tilted and net-flux walls, rigid shift; the
  second-order atomic responses against the formulas; the Stark coefficients through F^50 and their ratios; the wall
  series, its partial sums and radius; the error table by order (three entries corrected for double rounding); the
  torus, ellipsoid area and mean curvature.
- Transport equation signs against the surface-transport and moving-surface pages.
- Figures recompile byte for byte from their sources and were read; the page parses.
- Many-electron statements re-derived: the natural condition d_{n,1}Psi = 0 for every position of the other
  electrons, which zero flux of the density does not imply (one real doubly occupied orbital excepted); the zero-flux
  formulas with the other electrons integrated out; the layer argument with chi summed over the electrons. The page
  keeps its more cautious labels "expected" where it has them.
- Citations, against their public abstracts or pages (web reading, 2026-12-05): Novruzi and Pierre; Dambrine and
  Lamboley; Anderson and Ayers 2018 (record with abstract); Shahbazian; Monroy; Graffi and Grecchi; the summaries of
  the second variation, Weyl's tube formula, Borel's lemma and the offset formula; Herbst and Simon in full text (a
  copy whose download the maintainer approved). Each supports the sentence citing it. Bader 1990 is cited through the
  site pages. No result of the page rests on a citation.

## Not checked

The Wolfram code line by line; the cited works beyond what is named above; Bader's book; browsers.

## Realignment (2026-12-11)

**Full review: Wolfram AI, in the section "Full review (2026-12-11)" below.** The maintainer approved it on 2026-12-11 in place of the earlier plan to wait for Gemini; Codex ran out of quota on 2026-12-11 and returns at 2026-12-18 22:23; where a Codex review was run before that, it is recorded in a section of this record. The verdict and the status recorded above this section refer to the page before this realignment. The status is left for the coordinator to set at merge.

Changes: The opening is a neutral question; it states that the action does not choose the regions, that the selector postulate chooses the atoms, and that zero flux is a property of the basins. The summary and the Decision box add the page's own result of section 7, that the gradient form and the Laplacian form differ by a divergence, so whether a surface is stationary depends on the representative of the Lagrangian and the action does not choose the surface. "gate A" is described as the model-density test (gate A). The note on the Dirac second variation points to the Dirac surface derivation. British spellings corrected; "In QTAIM" became "In the theory of atoms in molecules"; the footer says that the realignment awaits independent review. Unchanged by the realignment as first made: every number, equation, table and citation, and the four registered figures. The edits that the reviews recorded below led to followed this realignment and are listed there with their dispositions; the comparison with the page at 56981f8 in the first bullet below is made on the final page.

- **Author's self-checks (not a review):** the page parses as XML; the preview build reports 0 problems; a word diff against the page at 56981f8; a scan for British spellings and forbidden strings. Comparison with the page at 56981f8: numeric tokens removed: none; numeric tokens added:   none; <svg> spans: identical (4); <script> spans: identical (0); <style> spans: identical (0); <code> spans: identical (3); <math> spans: 313 -> 313; removed 3, added 3; XML parse: ok; forbidden strings: none.
- **sha256 of the realigned page:** `578e58d831a30ea23f47f8d952dc7e40b549cd0f68736294cc396bac713a3127`.
- **Review package (page, diff, sources, prompt, runner), ready to run; session scratch, not durable:** `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/package/research-second-variation/`.
- **For site.json (the coordinator owns it):** None: the title and the card agree with the realigned text.
- **Generator:** The page comes from the research code (rfwb, study tools/research/second_variation). The page now differs from the study output; the next regeneration would undo these edits unless they are made there too.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

**Rounds: 2. Final verdict: PASS.** Round 2 reported no blocking finding. The page changed after this round, by the edits that followed the second read and the Codex review below; the final page has sha256 `578e58d831a30ea23f47f8d952dc7e40b549cd0f68736294cc396bac713a3127`. The status is left for the coordinator to set at merge.

The final round read the page with sha256 `e67c8d58db4c3998aedff0c2cbcdf6631553a2025ad4c5230bd68257bc4de3c7`: its text with the large SVG blocks replaced by markers (as `new-page.html`, sha256 `c01fe2d17f65c9721620c8a8b3daf93d52a435d010eb8d2738e09faaa63f78a3`), the word diff against the page at 56981f8, the site rules, the glossary, the register of postulates, the determination theorem, the standards table, the page's earlier review record and the text of the pages it links to. The review outputs are in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai-out/`. The final round used prompt version 2 (the first prompt plus item 7: what the package lacks is a limit of the review, listed under what could not be checked, and not a finding against the page; the linked pages are given with their MathML flattened to text). Round 1 ran under the first prompt and round 2 under version 2; both passed.

Findings and dispositions:

- **Round 1: PASS.**
  1. ADVISORY. The sentence naming the surface-transport and moving-surface pages should say that they are not linked. *Disposition:* Rejected. The text is unchanged by the realignment and "(page currently in review)" already says that the pages are not linked on the site.
  2. ADVISORY. Say where the numerical outputs of the model-density test are stored and that the numbers derive from the named commits. *Disposition:* Rejected. The proposed text states that the commit records reference totals and that outputs are stored with the Wolfram runs; the package supports neither. The page already names the commit.
  3. ADVISORY. Cite the place in the background page where the held-surface natural condition and the open-region constraint are derived. *Disposition:* Applied, after checking the text of the background page in the package: "(sections 4 and 5)". Section 4 gives the natural condition on a held region and section 5 the open-region variation; the proposed "section 5" alone was incomplete.
- **Round 2: PASS.**
  1. ADVISORY. Say, where the page names the surface-transport and moving-surface pages, that they are in review and not included in the review package. *Disposition:* Rejected. The page already marks both "(page currently in review)", which tells the reader that they are not yet linked on the site; a public page does not mention a review package. The sentence is unchanged by the realignment.
  2. ADVISORY. Say that the C code of the model-density test (gate A) is cited but not included in the review package. *Disposition:* Rejected, for the same reason. The page names the development branch and the commit of the code in its provenance paragraph; what the package lacks is a limit of the review, and the reviewer lists it below.
  3. ADVISORY. Say that the Wolfram notebooks and research-code commits of the runs are not included in the review package. *Disposition:* Rejected, for the same reason. The page names the Wolfram version, the thread count, the commit and the study path, and marks what was not checked numerically.

What the reviewer could not check: it cannot open links or run commands, and it checks numbers only against the data in the package. Its own list for the final round:
- Any numerical recomputation or code inspection that would require running the research code, Wolfram notebooks or the C reference program: Reason: the package contains only the page texts and linked article HTML files, not the referenced runtime artifacts or data-producing code;
- External cited works and their full texts beyond what is present in the package: Reason: the review package provides only the page text and local linked pages; it does not include the external articles.
- The pages that the reviewed page explicitly marks "(page currently in review)": Reason: those pages are referenced but their texts are not included in the supplied files, so I could not check the cited material there.

The reviewer's own account of what it checked in the final round (reported as given; the author did not verify it):
- Mathematics: The derivations and displayed operators are consistent with the background material in bg-calculus-of-variations.html and with the SelectorDetermination.lean statements present in the package;
- Numbers: Internal arithmetic checks in the page’s own tables (sums of table rows, totals derived from component pieces) are consistent within the page;
- Citations and links: All internal glossary anchors used in the page are present in glossary-text.html (for example ../glossary/#selector exists and matches the use).
- Writing rules: The page follows the site's prose rules in the package: the opening is a neutral question; American English spelling is used; "atoms in molecules" terminology and "zero-flux surface", "interatomic surface" and "basin boundary" are used appropriately;
- Fit to the message: The page adheres to the site message set in standards.md: it reports that the action supplies balance laws for every region and does not choose the regions, it cites the selector postulate and the determination theorem for J0 = ψ†ψ, and it marks proposals and expectations clea...

Run of the final round: Run 2026-12-11T20:39:58 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 74 s.

**Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items.** The maintainer decided on 2026-12-11 that no review waits for Gemini or Codex; this read replaces the recheck that the record had set for after 2026-12-12 20:48 CST. The read had the full scope of the original review and the original prompt (version 1, without the item that lists what the package lacks under "not checked"), with a block of flagged items that the reviewer was asked to judge first.

**Reads: 1. Final verdict: PASS.** The page changed after this read, by the edits that followed the Codex review below; the final page has sha256 `578e58d831a30ea23f47f8d952dc7e40b549cd0f68736294cc396bac713a3127`. The status is left for the coordinator to set at merge.

The final read had the page with sha256 `e67c8d58db4c3998aedff0c2cbcdf6631553a2025ad4c5230bd68257bc4de3c7` (as `new-page.html`, with the large SVG blocks replaced by markers, sha256 `c01fe2d17f65c9721620c8a8b3daf93d52a435d010eb8d2738e09faaa63f78a3`) and the same package as the full review (the linked pages with their MathML as plain text). The output is in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai-out/`.

The flagged items were:
1. The statement of section 7 that the gradient form and the Laplacian form of the Lagrangian differ by a divergence, so that whether a surface is stationary depends on the representative of the Lagrangian and the action does not choose the surface; and the sentences of the summary and of the Decision box that repeat it. Check the identity, the claim that the stationarity condition changes with the representative, and that the page claims no more (for example, that the choice of a representative selects an atom).
2. The sentence that cites the background page for the held-surface natural condition and the open-region constraint "(sections 4 and 5)": check the section numbers against linked/bg-calculus-of-variations.html and that the sentence says what those sections say.
3. The callout "For a real one-orbital state, a zero-flux surface held fixed is the natural boundary condition" and the paragraph that follows it: check the hypotheses stated (a real one-electron state, or a single real doubly occupied orbital, not zero on the surface), the statement that in general the two conditions differ, and the statement that free motion of the boundary still does not produce zero flux.

The reviewer's judgment of the flagged items, in its words (shortened):
> 1. FLAG 1 — CORRECT. The page’s statement "The two forms differ by a divergence, so whether a surface is stationary depends on the representative of the Lagrangian: the action does not choose the surface." follows from the displayed identities in section 3 (ℒ_K = ℒ_G + (1/4)∇²ρ) and the subsequent surface-term algebra: adding a divergence changes only the surface term and so can change whether a given surface is stationary for that representative. The page does not claim that the action thereby selects the atoms; it explicitly attributes selection to the selector postulate elsewhere.
> 2. FLAG 2 — CORRECT. The sentence "<a href="../bg-calculus-of-variations/">The background page</a> (sections 4 and 5) shows that on a held surface the natural condition ∇ψ⋅n=0 implies zero flux, and that in its open-region variation, where the boundary moves with the trial function, zero flux is a constraint ..." correctly cites sections 4 and 5 of the linked bg-calculus-of-variations.html (section 4 = Natural boundary conditions; section 5 = An open region: Schwinger's principle and Bader's atom) and accurately summarizes those sections’ content.
> 3. FLAG 3 — CORRECT. The callout "For a real one-orbital state, a zero-flux surface held fixed is the natural boundary condition" and the paragraph after it state the hypotheses and limits correctly: they require a real one-electron state (or a single real doubly occupied orbital) not vanishing on the surface for equivalence of ∂nψ = 0 and ∂nρ = 0; the page also correctly says the two conditions differ in general and that free motion of the boundary does not produce zero flux (with section 4 cited).

Findings and dispositions:

- **Read 1: PASS.** All three flagged items were judged CORRECT. The first attempt of this read returned no text (the service answered with an internal server error) and was submitted again on the same package.
  1. ADVISORY. The reproducibility of the numerical checks from the page alone: add to the paragraph "Run with Wolfram 15.0.1, one thread; research code commit 652d2d4 ..." the commit b30cb62 of the C reference and a sentence that reproducing the checks requires running that code. *Disposition:* Rejected. The paragraph that holds the provenance already names the Wolfram version, the thread count, the commit and the study path; the commit b30cb62 of the C reference is named where the model-density test (gate A) is described. A sentence that the reader cannot rerun the code from the article adds no information, and a page that passed a full review is changed afterwards only for an error. The quoted "exact current text" of the finding is a different sentence (the list of what was not checked), which the finding does not discuss.

What the reviewer could not check (its own list, shortened): it cannot open links or run commands, and it checks numbers only against the data in the package.
- All numerical values appearing in the numeric tables, example computations, and the "checks passed" tables were not independently recomputed by me from raw data, because the package does not include runnable binaries or captured numerical-output files sufficient to reproduce the numbers without e...
- Any statement that would require running external code or downloading outputs (for example, comparing partial sums at high order, reproducing the series inversion numerics, or the "computed to X digits" claims) could not be checked here because I cannot run Wolfram or the C17 programs from this r...

Run of the final read: Run 2026-12-11T22:00:28 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 83 s.

## Full review (2026-12-11): Codex gpt-6-astra ultra

**Rounds: 3. Final verdict: CHANGES REQUIRED.** The page changed after the last round, by the edits made in response to its findings; the final page has sha256 `578e58d831a30ea23f47f8d952dc7e40b549cd0f68736294cc396bac713a3127`. Findings of the last round that were applied are listed below; Codex did not read the page again after them. The status is left for the coordinator to set at merge.

The coordinator reported on 2026-12-11 that the Codex quota was exhausted (runs end with exit code 75; it returns at 2026-12-18 22:23), so the round that would have followed the third was not attempted. The edits made after round 3 were read by the Wolfram AI instead (model gpt-5.4); that read is the last section of this record.

The maintainer decided on 2026-12-11 that every page whose mathematics changed gets a Codex review. Codex (model gpt-6-astra, reasoning effort ultra, read-only sandbox) read a snapshot of the full package of the page (the page and the page before the realignment, the word diff, the glossary, the register, the determination theorem, the standards, the linked pages and the assets, if any), with the original full-review prompt of the realignment (the prompt of the Gemini review) and a block that asks for an independent re-derivation of the mathematics, of the numbers against the data and of the citations. The outputs, the prompts and the snapshots are in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/codex-out/`.

- Round 1 read the page with sha256 `e67c8d58db4c3998aedff0c2cbcdf6631553a2025ad4c5230bd68257bc4de3c7` (finished 2026-12-11 22:34; prompt sha256 `ab9079ee21c469b6b2228efc69088c5bedcc9e86c512cc368d1c7d51528539b9`).
- Round 2 read the page with sha256 `f1147efb2e7cbd3074d25bfe1a8d8fb62656c617fbbdad7d2ea8f7be36ee8ba8` (finished 2026-12-11 22:52; prompt sha256 `2c9f0f86f3e578178df304322c2d9decf891ac23dcfb9257414e63ae1e3040c9`).
- Round 3 read the page with sha256 `fa39b557c8674679d240e87b0a7fe4636477fb9592bfc4abd123bee1ffcb34de` (finished 2026-12-11 23:04; prompt sha256 `f26df19f96b98aaff9fd3daae2be8a4968fb480b615d1f00f4d5e1fcfc1c2fc8`).

Findings and dispositions:

- **Round 1: CHANGES REQUIRED.**
  1. BLOCKING. Local nondegeneracy of the bond point does not establish global regularity of the response (the sentence "What is stable", the list item "Stable as a solution" and the table cell). *Disposition:* Applied in all three places. The sentence that follows ("Calling ... the surface's stability is a reading, proposed") now refers to the local continuation.
  2. BLOCKING. A quadratic action ends at the second order only along a field family linear in the coupling, with the operator fixed (four places). *Disposition:* Applied in all four.
  3. BLOCKING. Convergence near the merging point is misstated ("no number suffices"). *Disposition:* Applied.
  4. BLOCKING. The opening makes the single bond point on an interatomic surface universal. *Disposition:* Applied: a non-degenerate bond point is locally a maximum within the surface and a minimum across it, for the surfaces considered.
  5. BLOCKING. The heading "No functional of the surface alone" exceeds what is proved (and a table cell). *Disposition:* Applied.
  6. ADVISORY. The second-order term is confused with its coefficient. *Disposition:* Applied.
  7. ADVISORY. One table row omits the representative (gradient form). *Disposition:* Applied.
  8. ADVISORY. The Stark summability statement needs its field-domain qualification and the hydrogen resonance. *Disposition:* Applied, with the clause of Herbst and Simon kept as the page had it; the replacement of the reviewer was fitted to the sentence.
  9. BLOCKING. Rhetorical questions remain outside the opening (two body sentences, two headings). *Disposition:* Applied in all four.
  10. BLOCKING. The realignment added numbers, "(sections 4 and 5)" and the date of the realignment in the footer. *Disposition:* Applied: both removed.
  11. ADVISORY. The framing leaves the selector's field, frame and the qualified determination implicit. *Disposition:* Applied, in the words of the reviewer.
- **Round 2: CHANGES REQUIRED.**
  1. BLOCKING. The atomic-response calculations omit that the reference density is normalized at every coupling (without it the sign of the Gaussian population derivative differs). *Disposition:* Applied, in the words of the reviewer.
  2. BLOCKING. Two family-level flux conditions use the fixed boundary instead of the moving boundary. *Disposition:* Applied to both occurrences; the later formulas at the unperturbed surface keep their domains.
  3. BLOCKING. The summaries say that the gradient form is not stationary under free motion of the boundary (and that the Laplacian form does not see the boundary); the gradient form is stationary where the Laplacian of the density vanishes on the boundary, and the Laplacian form vanishes for every region on a solution. *Disposition:* Applied to the introductory text and to section 7.
  4. BLOCKING. The stationarity table drops the hypothesis that the real state is nonzero on the boundary (the harmonic-oscillator function x exp(-r^2/2) is a counterexample). *Disposition:* Applied.
  5. ADVISORY. The net-flux exception omits the complex conjugate and the real part. *Disposition:* Applied.
  6. ADVISORY. One conclusion loses the local and global qualifications. *Disposition:* Applied, in the words of the reviewer.
  7. ADVISORY. Two headings keep informal phrasing ("The sign: none"; "It diverges but still means something."). *Disposition:* Applied.
  8. ADVISORY. The coefficient ratio 0.741687 should be identified as a limit. *Disposition:* Applied; the number is unchanged.
- **Round 3: CHANGES REQUIRED.**
  1. BLOCKING. The net-flux argument omits a nondegeneracy condition: when the density Laplacian vanishes identically on the surface the second-order constraint can restrict the admissible first-order displacements further (the reviewer gave a counterexample with a nondegenerate bond point, in which every admissible continuation has the same second variation). *Disposition:* Applied, in the words of the reviewer: the first-order displacement "obeys the first-order integral constraint"; the cross term lets the second variation take any value only if the density Laplacian is not identically zero on the surface and the net-flux constraint has a smooth local continuation; the cell of the summary table now reads "the field family need not fix the second variation".
  2. BLOCKING. The polynomial degree and the loss of finite termination are stated unconditionally (leading coefficients can vanish; a Rayleigh quotient over the same region makes the Laplacian-form regional action zero; a non-polynomial functional can restrict to a polynomial along a family). *Disposition:* Applied: "at most third order", "at most fourth", and "can remove finite termination".
  3. ADVISORY. The general offset formula needs a convention for its first two orders (negative derivative orders appear). *Disposition:* Applied: "omitting any term with a negative derivative order".
  4. ADVISORY. The opening presupposes stationarity and keeps figurative prose ("climbs", "the endless ones"). *Disposition:* Applied, in the words of the reviewer.
  5. ADVISORY. The termination summary omits the condition of a field family linear in the coupling, and "no end of the road" is figurative. *Disposition:* Applied, in the words of the reviewer.

What the reviewer could not check in the last round (its own list, shortened):
- Section 3’s natural-condition test values −1.063128228 and −0.19461898: the trial change and displaced-plane position are insufficiently specified.
- Section 4’s nonradial moving-surface contributions, three tracking values, and model motion-comparison differences: explicit motion functions and sampling locations are absent.
- Section 5’s second-order field correction 0.174528 and resulting −0.0141465589042: the second-order field is unspecified.
- Reported transport-agreement errors, tiny symmetry residuals, reference-comparison residuals, reference-roundoff-floor entries, and section 13’s check counts and maximum errors: no originating run artifacts are supplied.
- The hyperfine “exact change” columns at their full printed precision: the supplied coupling is rounded. Their consistency with the independently computed derivatives was checked.
- Section 10’s three finite-coupling oscillator remainders: the couplings and relaxation procedure are unspecified. The leading quartic term and limiting sextic coefficient were independently derived.
- No assets/ directory is supplied. The cited source commits, implementation independence, historical runs, and historical literature searches could not be audited.
- All four supplied SVGs contain only text labels; the actual diagrams and plotted curves could not be inspected.

## Read of the changes since the last Codex round (2026-12-11): Wolfram AI, gpt-5.4 through Wolfram AI Access (LLMSynthesize)

**Reads: 2. Final verdict: CHANGES REQUIRED.** The final read had the page with sha256 `578e58d831a30ea23f47f8d952dc7e40b549cd0f68736294cc396bac713a3127` (the final page). The status is left for the coordinator to set at merge.

The Codex round that would have followed round 3 could not run: the coordinator reported on 2026-12-11 that the quota of Codex was exhausted (runs end with exit code 75; it returns at 2026-12-18 22:23); the author did not attempt a further Codex round. The maintainer's rule is that no review waits, and the coordinator directed that every Codex review still owed go to the Wolfram AI review server, focused on what changed since the last reader. This is that read. Codex reviews that had finished stand as recorded in the section above.

The package held the page as it was then (large SVG blocks replaced by markers), the word diff of the page as Codex read it in round 3 against that page, the site rules, the glossary, the register of postulates, the determination theorem, the standards table and the text of the pages that this page links to. It held no earlier record, no AGENTS.md, no file that names the maintainer, no e-mail address and no path under a home directory (a scan for the maintainer's name and user name, for e-mail addresses and for home and scratch paths found none; the page and the linked pages name the authors whom they cite, as a scientific text must). The prompt asked for a focused read: the flagged items below (the edits since round 3, each with the finding that led to it) first and in depth, then the rest of the page. The model was gpt-5.4 for every read (the first choice; no fallback was needed). The outputs and the packages are in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai-out/` and `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai3/research-second-variation/` (the package of read 1 is in `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai3-f1/research-second-variation/`).

- Read 1 had the page with sha256 `8d50f32bc3a7a7294b2dfc2807dac3f62aa2d45beb7460c046f51210816446f0` (finished 2026-12-11 23:26; model gpt-5.4; prompt sha256 `7fa40a95cf691833cee3360a62277f7ec00fa820c0ec13c614445d7fa7daf557`; the page file of the package, sha256 `8f8aae02b8e2e87128485e5c2cd61363d0c01a960edf7e7e7b497827fddfe7fd`).
- Read 2 had the page with sha256 `578e58d831a30ea23f47f8d952dc7e40b549cd0f68736294cc396bac713a3127` (finished 2026-12-11 23:31; model gpt-5.4; prompt sha256 `749721e1e8eda64ff99932a74a295837674f88e36ff200dbc3300d779c34e09e`; the page file of the package, sha256 `34aa45a51e3c22aecb75a420fb39db5571a9ce499ddef3bf41cc35d28f8451cc`).

Flagged items (the edits since round 3), with the reviewer's judgment of each in the final read:

1. The lede (the paragraph under the title), last two sentences. Reason for the edit: The previous reader found that the earlier wording presupposed stationarity and kept figurative prose ("climbs", "the endless ones"). *Reviewer:* CORRECT. The new lede no longer presupposes stationarity and it matches the page’s scope: sections 2, 4, 5, 8, 9 and 10 do treat one-dimensional examples, moving surfaces, and higher-order termination or convergence. The wording is plain.
2. Section 5 (Zero-flux surfaces), the sentences that follow "But then h1"; and the summary table of section 7, the cell of the row "surface tied only by net zero flux". Reason for the edit: The previous reader found that the earlier text ("h1 is fixed only in one integral ... and the cross term lets the second variation take any value") omits a nondegeneracy condition. When the density Laplacian vanishes identically on the surface the second-order constraint can restrict the admissible first-order displacements further. Its counterexample: rho = C exp[-(y^2+z^2)(1+2x^2) + 2x^2 - x^4] with psi = sqrt(rho) and V - E = Laplacian(psi)/(2 psi); the plane x = 0 is an interatomic surface with a nondegenerate bond point and the density Laplacian is zero on all of it; for psi1 = psi chi with chi = x^2 eta(x) b(y,z) (cutoffs smooth and compactly supported, eta = 1 near the plane), differentiating the net zero flux twice forces the integral over the plane of h1 rho b to vanish, so every admissible continuation has the same second variation. A first read of these changes took the last sentence apart from its first condition and asked for a change; the sentence has since been restructured so that its three conditions stand in one clause, with the same content (the earlier form had the proportionality as a parenthetical exception). *Reviewer:* CORRECT. The counterexample checks out: on \(x=0\), \(\nabla^2\rho=\rho[4-4(y^2+z^2)-2+4y^2-2+4z^2]=0\) identically. With that possibility excluded, the added conditions are enough for the stated local freedom of the cross term, and the summary-table cell “the field family need not fix the second variation” matches the conditional conclusion.
3. Section 8 (Where the variations end), the paragraph on a quadratic action on a fixed region (the sentence after the formula with binomial coefficients). Reason for the edit: The previous reader found that the earlier sentence stated the degree and the loss of finite termination unconditionally: leading coefficients can vanish; a Rayleigh quotient over the same region makes the Laplacian-form regional action identically zero; a non-polynomial functional can restrict to a polynomial along a particular family. *Reviewer:* CORRECT. The hedged statement is mathematically sound: linear dependence of \(V\) or \(E\) can raise the degree by at most one beyond the quadratic field dependence, Coulomb self-interaction by at most two, and normalization or a non-polynomial density functional can but need not destroy finite termination.
4. Section 8 (Where the variations end), the sentence that introduces the general offset formula. Reason for the edit: The previous reader found that the displayed formula contains negative derivative orders for the first two orders of the table that follows; the zero prefactors need an explicit omission convention. *Reviewer:* CORRECT. With the convention “omitting any term with a negative derivative order,” the displayed formula is well defined for \(n=1\) and \(n=2\): the \(\partial_n^{\,n-2}\) and \(\partial_n^{\,n-3}\) terms are omitted when their orders would be negative, matching the first two rows of the table.
5. Section 8 (Where the variations end), the last sentences of the paragraph on zero-flux surfaces. Reason for the edit: The previous reader found that the earlier summary ("So for atoms bounded by zero-flux surfaces there is in general no end of the road; the ends found here are the quadratic fixed region and volumes under offsets") omitted the condition of a linear field family and was figurative. *Reviewer:* CORRECT. The revised summary matches sections 3 and 8: finite termination is shown for a fixed quadratic action on a fixed region only along a field family linear in the coupling, and for volume under normal offsets; zero-flux-surface expansions need not terminate.

Findings and dispositions:

- **Read 1: CHANGES REQUIRED.**
  1. BLOCKING. The sentence "the cross term lets the second variation take any value for the same field family (unless Re[psi*(H-E)psi1] on the surface happens to be proportional to the Laplacian there)" is false in the zero-Laplacian counterexample, where proportionality to the Laplacian is vacuous; the reviewer proposes the same sentence without the parentheses and without the words "happens to be". *Disposition:* Applied in form, not in substance. The sentence follows "If the density Laplacian is not identically zero on the surface and the net-flux constraint has a smooth local continuation", which excludes the zero-Laplacian case, and the reviewer's replacement of the paragraph keeps that clause and differs from the page only in the parentheses and the words "happens to be"; the author read the finding as a sentence taken apart from its condition. To remove the possible misreading, the sentence was restructured so that its three conditions stand in one clause (the density Laplacian is not identically zero on the surface; Re[psi*(H-E)psi1] on the surface is not proportional to the Laplacian there; the net-flux constraint has a smooth local continuation), with the same content. The reviewer judged the counterexample, the cell of the summary table and the four other flagged items correct. A second read followed.
- **Read 2: CHANGES REQUIRED.**
  1. BLOCKING. The page uses the "forbidden attribute" mathvariant="normal" on the upright L of the displayed formulas; the reviewer asks to replace every <mi mathvariant="normal">L</mi> by <mi>L</mi>. *Disposition:* Not applied. The rule of the site forbids mathvariant="bold"; the notation of the site requires an upright L for integrated subsystem Lagrangians, and the page writes it with mathvariant="normal", as the page before the realignment did. The reviewer's own text admits that the stated rule is about "bold". All five flagged items, including the restructured sentence, were judged CORRECT in this read. The page is unchanged.

What the reviewer could not check in the final read (its own list, shortened): it cannot open links or run commands, and it checks numbers only against the data in the package.
- External links and citations that require opening the web or DOI targets, including Wikipedia, DOI, arXiv, Caltech Authors, Brick Island notes, and experts.mcmaster.ca, could not be checked because the package does not include their contents and I cannot open links.
- Numerical values said to be “computed directly,â “checked numerically,” or derived from research code and C17 code, including commit-specific outputs in sections 2, 3, 4, 5, 6, 8, 9, 10, and 13, could not be independently recomputed from the package because the underlying code and data are not...
- The pages marked in the text as “page currently in review” are not included as linked article text in the package, so the claimed agreement with those pages could not be checked.
- The statement in the prompt “No number is added or changed by these edits” was checked only against the provided diff text; I could not compare generated page artifacts or source history outside the package.

The reviewer's own account of what it checked in the final read (reported as given; the author did not verify it):
- Mathematics: Re-derived the flagged mathematical claims from the displayed formulas and surrounding derivations; the five flagged items are mathematically consistent as stated.
- Numbers: Checked the algebraic counterexample formula in flagged item 2 and confirmed the diff introduces no changed numeric literals in the edited passages; other numerical results were not independently reproducible from package data.
- Citations: Checked internal glossary anchors `#selector` and `#determination`; both exist in glossary-text.html. Checked linked internal pages in the package where cited by flagged items: bg-calculus-of-variations supports the Schwinger-form first-variation claim;
- Writing rules: The changed sentences are plain, non-figurative, and fit the site style; no changed heading or sentence violates the prose rules.
- Message fit: The changed text stays within the site message that the action gives balance laws for every region and does not choose the regions, and that the selector postulate determines the atoms.

Run of the final read: Run 2026-12-11T23:31:45 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 12 s.

## Cross-page sweep (2026-12-12), item 7: the link text to the variations essay

- **Changed in the page:** the last bullet of section 12 ("Nearby work") labeled its link to `essay-variations-first` "one move, many equations", the subtitle of the essay's former title. The label is now the essay's title in `site.json`, "The Calculus of Variations, from Euler–Lagrange to Open Atoms", and the three entries of the bullet are separated by semicolons because the title contains a comma. No sentence, number or reference changed.
- **Whole-site search:** the former title "In Praise of the Calculus of Variations" no longer occurs in any page, script, figure or data file. The other two links to the essay (`bg-calc-fundamental`, `essay-table-method`) already carry the new title (commit cf37ced and the essays merge f0424ec).
- **Review:** these edits are read by a focused pass (a section below, when it exists). The status in `site.json` is not changed.

## Cross-page sweep (2026-12-12), item 3: the stability reading is proposed, not established

- **Rule applied:** the second-variation page derives that near a nondegenerate (3,-1) bond saddle the surface-transport operator T_F is invertible, so a smooth field family fixes the local displacement of the surface order by order (local uniqueness, derived, checked on two model states). Calling that continuation the stability of the surface is a reading that is proposed, not established. Every page that states the reading now says so in one form: "reading this local uniqueness as boundary stability is proposed, not established" (with the tag "proposed" where the page uses tags, and the link to the second-variation page where the sentence already pointed to it).
- **Pages changed:** `research-second-variation` (the callout bullet "Stable as a solution", the status cell of the table in section 7, the closing sentence of the decision), `research-dirac-transport` (the summary item 4 and the third level of the second-variation comparison; "is put forward" became "is proposed"), `research-ga-multivector-stress` (the third level of the second-variation comparison), `research-oneelec-surfaces` (the two sentences on the scorecard criterion C6 in sections 1 and 3). No number, equation or reference changed. The name of the criterion C6, "PDE solution stability", is the page's own label for a chosen criterion (the sentence that defines it is tagged "choice") and is not changed.
- **Pages read and unchanged:** `qa-q041-higher-variations` (it distinguishes fixed from moving surfaces and says the moving-surface second variation can have either sign; it states no stability reading), `research-dirac-surfaces` (second variations are indefinite; no stability reading), `essay-table-method` and `research-gold-solid` (the words "second variation" there mean a notation of the table method and a second-variational spin-orbit step, not this reading), `selector`, `action-balance`.
- **Left for the maintainer (strings in `site.json`, not edited):** the reading text of the section "What's New", item "stationary-surface" ("The second variation gives the stability test for that same class of variations"), and, for this page, the title ("a stable stationary choice"), the card ("the resulting stationarity and stability conditions") and the label ("What the second variation tests"). They use "stable" or "stability" without the qualification.
- **Review:** these edits are read by a focused pass (a section below, when it exists). The status in `site.json` is not changed.

## Cross-page sweep (2026-12-12), item 3, follow-up after the focused read: one wording, literally

- **Why:** the focused read of the first commit (gpt-5.4, 2026-12-12; see the section "Focused read of the sweep commits" below, when it exists) confirmed the substance and found that the clause on the stability reading was not literally the same on each page. It now reads on every page "reading this local uniqueness as boundary stability is proposed, not established", with the tag "proposed" where the page uses tags and a link to the second-variation page where the sentence already pointed to it.
- **Changed:** `research-second-variation`: the status cell of the table in section 7 and the closing sentence of the decision (the callout bullet keeps its label "Stable as a solution, proposed, not established"); `research-dirac-transport`: summary item 4 (the link moved to a parenthesis); `research-ga-multivector-stress`: the third level of the comparison; `research-oneelec-surfaces`: sections 1 and 3 (in section 3 the derived uniqueness is stated first and the reading after it). No number, equation or reference changed.

## Cross-page sweep (2026-12-12), item 3, second follow-up: the clause verbatim

- **Why:** round 2 of the focused read found that three places still worded the clause with an inserted phrase or a different lead ("Stable as a solution, proposed, not established"; "..., rather than as an action extremum, is proposed, not established"). The clause "reading this local uniqueness as boundary stability is proposed, not established" now stands verbatim in all eight places (the tag "proposed" is part of the page's markup, not of the words).
- **Changed:** `research-second-variation`, the third bullet of "In short": its lead "Stable as a solution" became "Local uniqueness of the surface response", tagged derived (the table of section 7 already says "uniqueness derived, checked on two model states"), and the bullet ends with the clause; `research-oneelec-surfaces`, sections 1 and 3: the inserted phrases moved after the clause ("it is not a statement that the surface is an action extremum"; "it is not a statement of action minimality"). No number, equation or reference changed.
