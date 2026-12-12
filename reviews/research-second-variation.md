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

**Full review: Wolfram AI, in the section "Full review (2026-12-11)" below.** The maintainer approved it on 2026-12-11 in place of the earlier plan to wait for Gemini; Codex is unavailable until 2026-12-16. The verdict and the status recorded above this section refer to the page before this realignment. The status is left for the coordinator to set at merge.

Changes: The opening is a neutral question; it states that the action does not choose the regions, that the selector postulate chooses the atoms, and that zero flux is a property of the basins. The summary and the Decision box add the page's own result of section 7, that the gradient form and the Laplacian form differ by a divergence, so whether a surface is stationary depends on the representative of the Lagrangian and the action does not choose the surface. "gate A" is described as the model-density test (gate A). The note on the Dirac second variation points to the Dirac surface derivation. British spellings corrected; "In QTAIM" became "In the theory of atoms in molecules"; the footer says that the realignment awaits independent review. Unchanged: every number, equation, table and citation, and the four registered figures.

- **Author's self-checks (not a review):** the page parses as XML; the preview build reports 0 problems; a word diff against the page at 56981f8; a scan for British spellings and forbidden strings. Comparison with the page at 56981f8: numeric tokens removed: none; numeric tokens added:   {'4': 1, '5': 1, '2026': 1, '-12': 1, '-11': 1}; <svg> spans: identical (4); <script> spans: identical (0); <style> spans: identical (0); <code> spans: identical (3); <math> spans: identical (313); XML parse: ok; forbidden strings: none.
- **sha256 of the realigned page:** `e67c8d58db4c3998aedff0c2cbcdf6631553a2025ad4c5230bd68257bc4de3c7`.
- **Review package (page, diff, sources, prompt, runner), ready to run; session scratch, not durable:** `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/package/research-second-variation/`.
- **For site.json (the coordinator owns it):** None: the title and the card agree with the realigned text.
- **Generator:** The page comes from the research code (rfwb, study tools/research/second_variation). The page now differs from the study output; the next regeneration would undo these edits unless they are made there too.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

**Rounds: 2. Final verdict: PASS.** Round 2 reported no blocking finding. The status is left for the coordinator to set at merge.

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

**Gemini recheck: after 2026-12-12 20:48 CST.** The realignment added mathematics: the statement, taken from the page's own section 7, that the gradient form and the Laplacian form differ by a divergence, so that stationarity of a surface depends on the representative of the Lagrangian.
