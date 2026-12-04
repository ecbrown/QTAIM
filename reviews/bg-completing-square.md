# Independent Review: `bg-completing-square` ("What does completing the square buy in quantum chemistry?")

- **Reviewer:** an AI reviewer agent (Claude) that did not write the page. This is not a human peer review.
- **Date:** 2026-12-04
- **Page:** `site/articles/bg-completing-square.html` (untracked), sha256 `9f589083632af0b657714414f065cb71ead4acd3fe0249e587ab0c091a59e887`
- **Repository HEAD:** `dc00ecd`; **rfwb commit consulted:** `6af3420`; **library:** `build/libqtaim.so.1.5.0`
- **Verdict:** **passed**

## Derivations re-derived

Square roots and fractions were checked on a re-rendering of the raw MathML that keeps `msqrt` and `mfrac`.

- One variable; matrix completed square; block form and Schur complement P - Q R^-1 Q^T: correct.
- Gaussian integral, determinant form, source term: correct.
- Gaussian product theorem, including p(alpha A^2 + beta B^2) - |alpha A + beta B|^2 = alpha beta |A-B|^2, and the overlap: correct.
- Field-dressed oscillator: sign for q = -1, spectrum, shifted eigenfunctions, mean position, polarizability: correct.
- Dipole split into charge-transfer and atomic-polarization parts: correct.
- Square in phi (cross term and last term): correct. Hubbard-Stratonovich identity, both forms, and the imaginary-contour remark: correct. Displaced mode: correct under the stated commutation conditions.
- Exercises 1-4: correct.

## Numbers

| Quantity | Page | Reviewer (independent) |
|---|---|---|
| 2D Gaussian with source | 5.0627218587 | 5.0627218587 (closed form) |
| product theorem P, prefactor, 1D overlap | -0.1667, 0.1245, 0.1801976555 | same (closed form) |
| oscillator FD E0, E1, mean x | 0.18000, 1.17998, -0.80000 | 0.18000, 1.17998-1.17999 (box 8 to 10), -0.80000 |
| H2 dipole at F = 0.02, 0.05 | 0.13293, 0.33318 | 0.132927, 0.333180 |
| bond point z | 0.02039, 0.05095 | 0.020390, 0.050955 |
| alpha_zz from energies | 6.6447 | 6.64466 |
| N(lower H), F = 0.05 | 1.20959 | 1.20967 (own traced surface, cylindrical quadrature) |

The 8e-5 difference in the last row is of the order of the reported L = 8.2e-5 and sum-rule residual. The H2 table, sum-rule residual and L values match `build/handoff/bg3/p2.json`; the pointwise product-theorem difference 5.6e-17 matches the same file.

## Citations

Bibliographic data checked against Crossref (title, volume, pages, year): Boys, Proc. R. Soc. Lond. A 200, 542 (1950); Hubbard, Phys. Rev. Lett. 3, 77 (1959). The contents of the cited works were not read, which the `[record]` tag reflects; attributions of content to them are not verified by this review. The Bader book was not checked against a primary copy.
Boys and Hubbard were not found in rfwb `spec/` (commit `6af3420`). The meaning of the `[record]` tag is inferred from site usage.

## Markup and guardrails

- The article fragment parses under `xml.etree.ElementTree` inside one wrapper element; each `<math>` and `<svg>` block also parses alone.
- No `!` in visible text, no raw backticks, no `mathvariant="bold"`, no scripts; SVG colours are `#rrggbb` or `none`.
- The opening is a neutral question; no chat or private links. Relative links point to existing or co-submitted slugs.
- Not done: no site build (it removes and rewrites `preview/`), and no visual rendering check of the figures.

## Findings

No required change. The links to `bg-integrating-out` and `bg-calculus-of-variations`, which are not yet passed, do not block a build: `tools/build_site.py` (`check_rel_page`) renders them as unlinked "in review" text until those pages are live.

 Recommended for a Calculus I reader:

- Section 2: define "positive definite" (x^T A x > 0 for every nonzero x; equivalently all eigenvalues positive).
- Section 1: show the one step from the completed square to the quadratic formula, (x + b/2a)^2 = (b^2 - 4ac)/4a^2.
- Section 3: note the substitution giving each one-dimensional factor sqrt(2 pi / lambda_k).
