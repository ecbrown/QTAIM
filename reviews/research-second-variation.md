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
