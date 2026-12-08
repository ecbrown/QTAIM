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
