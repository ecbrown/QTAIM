# Independent Review: `guide-glossary`

- **Page:** `site/articles/guide-glossary.html` (`slug: guide-glossary`)
- **Reviewed:** 2026-12-07 against the working-tree `CONVENTIONS.md`, `SCIENCE_HANDOFF.md`, the linked articles, and `site.json` route/review metadata.
- **Verdict:** **passed**

## Factual scope

The glossary keeps the ordinary fixed-nuclei BO density selector distinct from the relativistic electron-sector density and the nonrelativistic all-particle \(\Gamma_{\rm MC}\) field. Its descriptions agree with `CONVENTIONS.md` §6: both \(\Gamma\) fields are nonnegative and may vanish; the BO, \(\Gamma_{\rm MC}\), and \(J_e^0\) selectors are not interchangeable; particle- and order-labeled RDMs describe correlations rather than additional terms in \(\Gamma_{\rm MC}\); and the fixed-\(R\) mass-only model supplies no quantum nuclear coordinates.

The glossary distinguishes spatial critical points, points on time-parametrized spatial critical curves, and four-dimensional critical points. That separation matches the scope limits in `SCIENCE_HANDOFF.md`: the reviewed examples do not constitute an exhaustive molecular locator or establish general slice-topology changes. The directed conormal expression uses the West-Coast metric convention recorded in `CONVENTIONS.md`; the glossary labels the associated flux-traction notation as proposed rather than a production basin API.

The current and moving-wall equation has the correct sign. From \(\partial_t q+\nabla\cdot\mathbf j=s\) and Reynolds transport,

\[
\frac{d}{dt}\int_{\Omega(t)}q\,dV
=\int_{\Omega(t)}s\,dV-\oint_{\partial\Omega(t)}(\mathbf j-q u_n)\cdot\mathbf n\,dS.
\]

The text correctly says this balance law does not itself choose a selector or construct basins. The updated \(L(\Omega)\) entry also distinguishes local kinetic densities \(K(\mathbf r),G(\mathbf r)\) inside the integral from their integrated values \(K(\Omega),G(\Omega)\), in line with `CONVENTIONS.md` §3 and the public result struct.

Other definitions align with the handoff and conventions: a punctured basin keeps the inward-pointing hole normal through the limit; IQA depends on pair-density availability and is reported without forced closure; the stationary \(J_e^0\) selector is scoped to the named action, variation, potential, and held regular surface; and \(\mathcal L_{\rm chem}\) / \(\mathcal G_{\rm chem}\) remain broader research targets than the production BO path.

## Route and markup audit

- All 24 internal links resolve to existing page-source routes whose current manifest review status is `passed`. The glossary contains 17 unique local IDs and has no fragment links to missing anchors.
- `guide-glossary` itself is registered at its intended slug and remains `in-review`; therefore a public `docs/guide-glossary/` route is not expected yet. The builder will include it in preview output and can publish the route after the review gate is updated.
- The current moving-wall balance is a general continuity/Reynolds statement. The linked `research-dirac-transport` page is a reviewed study of parameterized zero-flux surface motion and its geometry, not a time-dependent physical-current propagation result. The glossary does not claim it computes such a propagation. `essay-qtaim-in-time` is the passed linked example that explicitly demonstrates current plus wall sweep; adding it directly to the current-balance entry would make that reader path more direct.
- The fragment parses under the site builder's `<article-source>…</article-source>` XML wrapper. It has no forbidden `mathvariant="bold"`, exclamation mark, raw backtick, or `[read]` marker.
