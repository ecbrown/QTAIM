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

**Full review pending: Gemini, after 2026-12-12 20:48 CST.** The maintainer chose Codex as the reviewer; Codex is unavailable until 2026-12-16, and the content and framing pages go to Gemini from Saturday night. No independent review has run on the realigned text, so the verdict and the status recorded above refer to the page before this realignment. The status is left for the coordinator to set at merge.

Changes: The opening is a neutral question; it states that the action does not choose the regions, that the selector postulate chooses the atoms, and that zero flux is a property of the basins. The summary and the Decision box add the page's own result of section 7, that the gradient form and the Laplacian form differ by a divergence, so whether a surface is stationary depends on the representative of the Lagrangian and the action does not choose the surface. "gate A" is described as the model-density test (gate A). The note on the Dirac second variation points to the Dirac surface derivation. British spellings corrected; "In QTAIM" became "In the theory of atoms in molecules"; the footer says that the realignment awaits independent review. Unchanged: every number, equation, table and citation, and the four registered figures.

- **Author's self-checks (not a review):** the page parses as XML; the preview build reports 0 problems; a word diff against the page at 56981f8; a scan for British spellings and forbidden strings. Comparison with the page at 56981f8: numeric tokens removed: none; numeric tokens added:   {'2026': 1, '-12': 1, '-11': 1}; <svg> spans: identical (4); <script> spans: identical (0); <style> spans: identical (0); <code> spans: identical (3); <math> spans: identical (313); XML parse: ok; forbidden strings: none.
- **sha256 of the realigned page:** `fa6657ca304cd1b7b963cc3a47ebea62933841bf48696e53c320be04aa614c29`.
- **Review package (page, diff, sources, prompt, runner), ready to run; session scratch, not durable:** `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/package/research-second-variation/`.
- **For site.json (the coordinator owns it):** None: the title and the card agree with the realigned text.
- **Generator:** The page comes from the research code (rfwb, study tools/research/second_variation). The page now differs from the study output; the next regeneration would undo these edits unless they are made there too.
