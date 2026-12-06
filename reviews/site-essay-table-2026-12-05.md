# Independent review: the table-method essay (dev-site-essay-table bea5854, rfwb 4206db6)

Date: 2026-12-05. `bea5854` (signed), merged into master `bfd1a70`; the one conflict, in `site/figures/figures.json`,
keeps both sets of entries. Research programs rfwb `4206db6` (signed). The reviewer wrote none of it.

## Verdict: PASS, publishing with the two required strings below

Proposed: `review.status` `passed` (the maintainer decides). The PASS covers a later master that does not change the
essay, its figures or its card.

## Required changes

1. `site/articles/essay-table-method.html`
```
old: gives the population of the ball and its two kinetic energies
new: gives the population of the ball (the number of electrons in it) and its two kinetic energies
```
2. `site/articles/essay-table-method.html`
```
old:  The derivation needs enough smoothness
new:  The <a href="../research-second-variation/">second-variation page</a> uses other letters: it writes <math><mi>F</mi></math> for the density, <math><msub><mi>F</mi><mi>j</mi></msub></math> for the derivatives written <math><msub><mi>p</mi><mi>j</mi></msub></math> here, and <math><msub><mi>p</mi><mn>1</mn></msub></math>, <math><msub><mi>p</mi><mn>2</mn></msub></math> for its end coefficients, which are <math><msub><mi>C</mi><mn>0</mn></msub></math>, <math><msub><mi>C</mi><mn>1</mn></msub></math> here. The derivation needs enough smoothness
```
3. `site.json`
```
old: "review": {\n        "status": "pending",\n        "record": "reviews/essay-table-method.md"\n      }
new: "review": {\n        "status": "passed",\n        "record": "reviews/essay-table-method.md"\n      }
```

1 puts the one QTAIM term the essay used without saying what it is ("population") into words. 2 settles the notation
against the published second-variation page, where p1 means F1 - F2' while here p1 is dL/dy': a bridge here, no change
there. 3 is the review field, with the record below.

Apply and re-diff: `es_merge.sh <dir> <master>` then `es_apply.py <dir>` (in `~/.cache/qtaim-site-review/`); my copy
`espub/` on `bfd1a70`: 81 pages, 0 problems, none awaiting review.

## Derivations behind "re-derived"

- Order m: apply the section 2 formula to each int p_n eta^(n); the boundary coefficient of eta^(j) collects
  k = n - 1 - j, giving C_j; adding C'_(j+1) leaves p_(j+1). For m = 2 this is the section 3 bracket.
- Total derivative: dp0 = (F_y)', dp1 = F_y + (F_y')', dp2 = F_y', which cancel in the last rows.
- Surface: since the surface gradient of n.w is tangent, div_S((n.w) n) = (n.w) div_S n, so
  div_S w_t = div_S w - kappa (n.w); integrating div_S(eta w_t) over a face gives the conormal term.
- Following surface: differentiating int lap rho = 0 over the moving region and using G - K = lap rho / 4 on a solution
  turns delta J_G into delta J_K; Bader's eqs. 5.93 and E5.10 reach the same boundary term.
- Radial: with u = e^(-r) every diagonal is positive and vanishes at 0, and the remainder is between 0 and v_(n+1)(R).

## The author's other points

- The bent-beam model without a citation: a textbook example; no citation needed.
- Section 10 names research files a reader may not open: as on other pages. rfwb `work/essay-table` is not on rfwb
  main: merge it there at publication so that the named files exist.
- Rendering: read in headless Chrome (primes, tables and the arithmetic table render correctly); not in Firefox.

## Not blocking

"two rows give" (section 2) and "Stopping after one row" / "One row gives a recursion" (section 7) count steps, while
elsewhere a table of n steps has n + 1 rows; "steps" would be exact.

## Record (new file `reviews/essay-table-method.md`)

```
# Review: essay-table-method (does the table method help with the integrals of QTAIM?)

**Verdict: passed** (2026-12-05), by an independent AI reviewer agent, for `dev-site-essay-table` `bea5854` (research
code rfwb `4206db6`) with the changes of that review applied (reviews/site-essay-table-2026-12-05.md).

## Checked

- Re-derived by the reviewer: the table formula and telescoping identity; the order-m coefficients
  C_j = sum over n > j of (-1)^(n-1-j) p_n^(n-1-j), with C_j = p_(j+1) - C'_(j+1), giving the second-order boundary terms;
  the added total derivative; the two integrations by parts in space; the surface step, the curvature identity
  (the surface divergence of (n.w) n is (n.w) times that of n), the rim and edge terms; the isotropic case and Green's
  second identity; the two kinetic functionals; on a zero-flux-following region the equality of their first variations,
  which Bader's eqs. 5.93 and E5.10 obtain independently; the cusp and far-sphere arguments; the radial table,
  recursion, series and remainder; the hydrogen ball.
- Checked by the author's script `check_identities.wls`, rerun: 40 of 40 (the table to order 8, general first
  variations to order 4, the total derivative, the integrations in space, the surface formula on a ball and a half ball,
  the two functionals, hydrogen, the radial table, and the moving constraint on a plane curve by quadrature).
- Bader 1990 read against the research code's copy: pp. 28-31; pp. 147-148 with eqs. 5.45-5.53; pp. 154-164 with
  eqs. 5.93, E5.6 and E5.8-E5.10; p. 377 with eq. 8.102. Each supports the sentence citing it.
- Numbers: the arithmetic table reproduced by the author's generator byte for byte and recomputed with the reviewer's
  own high-precision reference from the program's binary64 values.
- Mechanics: the page parses; the two figures recompile byte for byte and were read; the build has no problems; the
  page was read as rendered by headless Chrome.

## Not checked

The surface divergence theorem (standard, stated as such); the bent-beam model's origin; Firefox, Safari, touch.
```

## Not checked

As in the record.
