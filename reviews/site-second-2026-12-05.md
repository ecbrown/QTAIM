# Independent review: the second-variation research page (dev-site-second 2b85612, rfwb dccf9fb)

Date: 2026-12-05. Updated after the first verdict with the citation and many-electron checks asked for by the review
gate. `2b85612` (signed), merged into master `850956a` (after the retitle); the one conflict, in `site/figures/figures.json`,
keeps both sets of entries. Research code rfwb `dccf9fb` (check scripts unchanged since the cited `652d2d4`). The
reviewer wrote none of it.

## Verdict: PASS, publishing only with the changes below

Proposed: `review.status` `passed` (covering what the record names; the maintainer decides).

## Required changes

1. `site/articles/research-second-variation.html`
```
old:  says that the natural condition <math><mrow><mo>∇</mo><mi>ψ</mi><mo>⋅</mo><mi>n</mi><mo>=</mo><mn>0</mn></mrow></math> is not the zero-flux condition of an atom, and that zero flux there restricts which regions are allowed rather than following from free variations.
new:  shows that on a held wall the natural condition <math><mrow><mo>∇</mo><mi>ψ</mi><mo>⋅</mo><mi>n</mi><mo>=</mo><mn>0</mn></mrow></math> implies zero flux, and that in its open-region variation, where the wall moves with the trial function, zero flux is a constraint on which regions are allowed rather than a natural condition.
```
2. `site/articles/research-second-variation.html`
```
old: Any smooth displacement of any smooth zero-flux wall of a real one-electron state can be chosen
new: Any smooth displacement of any smooth zero-flux wall of a real one-electron state that is not zero on it can be chosen
```
3. `site/articles/research-second-variation.html`
```
old: On a torus the uniform cubic coefficient vanishes
new: On the torus with radii 2 and 1/2 the uniform cubic coefficient vanishes
```
4. `site/articles/research-second-variation.html`
```
old: at an offset past the hole of the torus it gives
new: at offset 2, past the hole of the torus, it gives
```
5. `site/articles/research-second-variation.html`
```
old: <td>0.09375</td><td class="num">0.035260</td><td class="num">3.2e−3</td>
new: <td>0.09375</td><td class="num">0.035260</td><td class="num">3.1e−3</td>
```
6. `site/articles/research-second-variation.html`
```
old: <td class="num">−1.8e−5</td><td class="num">−2.8e−6</td><td class="num">−1.3e−8</td>
new: <td class="num">−1.8e−5</td><td class="num">−2.7e−6</td><td class="num">−1.3e−8</td>
```
7. `site/articles/research-second-variation.html`
```
old: <td>0.734375</td><td class="num">0.17580</td><td class="num">1.2e−1</td>
new: <td>0.734375</td><td class="num">0.17580</td><td class="num">1.3e−1</td>
```
8. `site/articles/research-second-variation.html`
```
old: <td>derived, checked; for complex or correlated states zero flux is weaker (not computed)</td>
new: <td>derived; checked for a state without a node; for complex or correlated states zero flux is weaker (not computed)</td>
```
9. `site/articles/research-second-variation.html`
```
old: <a href="../bo-spine/">atoms from Schwinger’s principle</a>
new: <a href="../bo-spine/">Bader’s atoms and Schwinger’s action principle</a>
```
10. `site/articles/research-second-variation.html`
```
old: <span>Research page, awaiting independent review.</span>
new: <span>Research page, reviewed by an AI reviewer agent on 2026-12-05.</span>
```
11. `site/articles/research-second-variation.html`
```
old: which zero flux of the density does not imply (except for one doubly occupied orbital)
new: which zero flux of the density does not imply (except for one real doubly occupied orbital that is not zero on the wall)
```
12. `site/articles/research-second-variation.html`
```
old: For a real one-electron state, or a single doubly occupied orbital, that is not zero on the wall,
new: For a real one-electron state, or a single real doubly occupied orbital, that is not zero on the wall,
```
13. `site.json`
```
old: "review": {\n        "status": "awaiting_review",\n        "record": "reviews/research-second-variation.md"\n      }
new: "review": {\n        "status": "passed",\n        "record": "reviews/research-second-variation.md"\n      }
```

Reasons: 1, the calculus page was corrected today and no longer says this. 2, false for a nodal wall: on a plane where
psi = 0 (2p_z), psi1 = psi chi moves no wall, so h1 cannot be chosen. 3-4, the torus numbers could not be checked
without its radii and offset. 5-7, double rounding in the generator (`esmall` rounds three-digit strings half-even):
3.14586e-3, -2.74896e-6 and 1.25048e-1. 8, the node case of that row is not checked numerically. 9, the maintainer's
retitle of the spine page. 10, the footer. 11-12, for a doubly occupied orbital the equivalence needs the orbital
real as well as nonzero on the wall.

Fix the generator too, or a rerun restores 5-7: in `check_end.wls` store the series errors with more digits
(`svSig[partial[l, m] - exact, 8]` instead of 3); with such values `page.py` changes exactly those three cells.

## Record (new file `reviews/research-second-variation.md`)

```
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
```

Apply and re-diff: `sv_merge.sh <dir> 850956a` then `sv_apply.py <dir>` (in `~/.cache/qtaim-site-review/`); my copy
`svpub/` (master `850956a`, rfwb `cf789ad`): 80 pages, 0 problems, none awaiting review.

## Citations and many-electron statements (added)

- Public abstracts and pages, read on the web: Novruzi and Pierre (the abstract says that at critical shapes the second
  derivative depends only on the normal component); Dambrine and Lamboley (stability under structural hypotheses, for
  smooth perturbations; minimality generally fails for non-smooth ones); Anderson and Ayers 2018 (Crossref record: a
  general setting for the zero-flux condition, any Hamiltonian); Shahbazian (open problems); Monroy (a second-order
  open Hessian, no zero-flux surfaces); Graffi and Grecchi (existence of resonances and Borel summability to them);
  the Wikipedia pages on the second variation, Weyl's tube formula (odd powers 2A e + (4 pi/3) chi e^3) and Borel's
  lemma; the offset-surface course notes (area element 1 + 2tH + t^2 K with H the mean). Wiley refused the Anderson
  and Ayers page, and no PDF was fetched.
- Herbst and Simon read in full (the copy whose download the maintainer approved): Borel summability at non-real
  (imaginary) field and a dispersion relation between the coefficients for large n and the resonance width, as the
  page says.
- Many-electron statements re-derived. Free values of Psi on the wall for every position of the other electrons give
  d_{n,1}Psi = 0; zero flux of rho integrates it over those positions and does not imply it (two orbitals can cancel),
  except for one real doubly occupied orbital nonzero on the wall. Along zero-flux families the two forms agree, the
  other electrons' kinetic differences integrate away, and the first and second variations hold with the others
  integrated out. With psi1 = Psi sum chi(r_i) the layer gives delta2 L = M oint rho a h1 + O(1) again: the other
  electrons' terms on the wall are total divergences and the pair-density corrections are of order 1/M^2.

## Checked

- Re-derived: both fixed-region second variations; the natural condition, delta2 L_G = -int rho |grad chi|^2, and the
  node case (a state with a node is not the Neumann ground state, so a lower Neumann eigenfunction gives a positive
  second variation; connected region, E below any essential spectrum); the moving-wall formula and
  h2 = theta2.n - 2 tau.grad_S v + II(tau, tau); the zero-flux first and second variations; Th1 and Th2, the latter term
  by term; the layer asymptotics for a general smooth wall with psi nonzero on it; the tilted construction and, more
  generally, that vanishing first variation leaves both signs; the net-flux indeterminacy; the no-functional argument
  (symmetry of the Hessian forces w grad_S rho = 0); Steiner, tube and offset-derivative formulas; the plane's wall
  equation, recursion and radius.
- Rerun of `run.sh`: 300 of 300, all values identical to the committed results; `page.py` reproduces the committed
  article and manifests.
- Own computations (`sv/sv_indep.py`, `sv_series.py`, `sv_ntab.py`): hydrogen values by hand; offset plane
  second and third variations, splits, motion a, held-wall and parallel-plane checks, rigid shift, both layer tables,
  net-flux walls; the second-order atomic responses of both model densities; the curved sheet's action derivatives; the
  Slater continuation; E2-E6 and the ratios and extrapolation through F^50; wall partial sums at 0.9 and the radius
  0.74168725; the error table (three cells above, the rest right); torus; ellipsoid area, mean-curvature integral and
  first row of the general-integrand table. All agree with the page to its digits.
- The transport equation on `research-bader-keith` and `research-moving-surface-control`: same equation, signs match.
- Figures recompile byte for byte; mechanics pass (upright L throughout).
- Citations: all labelled by what was read; none of the page's results rests on them.

## Not blocking

- Notation against the table-method essay: this page writes p1, p2 for the end coefficients and F_j for dF/dy^(j); the
  essay writes p_j for dL/dy^(j) and C_j for the end coefficients. Settle it when the essay is reviewed.
- Section 7, "field and wall independently" refers to the gradient form; the row could say so.

## Not checked

As in the record.
