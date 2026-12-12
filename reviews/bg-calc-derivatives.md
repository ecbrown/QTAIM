# Independent Review: `bg-calc-derivatives` ("Running Totals and Rates: The Derivative")

- **Verdict:** **passed** (after revision; the first round asked for changes, recorded below and now resolved)
- **Reviewer:** an AI reviewer agent (Claude) that did not write the page. This is not a human peer review.
- **Date:** 2026-12-04
- **Page:** `site/articles/bg-calc-derivatives.html` (untracked), sha256 `96d6a6c43fee2d1ec8f67e74c0ab7b2f7700a417c469632e73f1644a6b4ccd8d`
- **Assets:** `site/assets/bg-calc/calc.js` sha256 `0fe36317034f0ba514c07d02b04dd88fc9bdf1578146bca6264bcd3acaf7e813`; `calc.css` sha256 `3b6c1142a30117555e34e3fd8ba3dce80c8e3df5d8b0b308c9db3ce98c782dd2`
- **Repository HEAD:** `bdf04fd`; **rfwb commit:** `6af3420`. The pages use no library or rfwb data; all numbers are closed-form or sums of the closed form.
- **Method:** own Python (stdlib and numpy) for the numbers; own headless-chromium DevTools driver on a preview build made by `build/handoff/bg-calc/build.sh` in a scratch copy (67 pages, 0 problems). The author's `data.json` and check scripts were not used as evidence; afterwards, 67 values in `data.json` (three rule tables and N, P) matched the reviewer's formulas exactly, and its other entries agreed on inspection.

## Re-check of the revised page (2026-12-04)

- Revised page sha256 `3b8dc1494363f0fc19232ad3945c39446dfe79a8420dfc77b7a7a39e611f18c3`; `calc.js` `bee4f08d43e40f276f31deddf0599eab8e36bdd36ed430627ece6528b6bb6473`; `calc.css` unchanged. The hashes in the header are those of the first round.
- Diffed the revised page and `calc.js` directly against the copies in `build/handoff/bg-calc/reviewed/`: only the changes described here and in the other two records. `revise.py --verify` also reports equality.
- R1 applied as written. Recommendations applied: the special base, Δy, the reciprocal limit and the h = 0.5 slider position (readout: h 0.500, secant slope 0.346923, as in the table).
- All three fragments parse as XML, with no `!` and no `mathvariant="bold"`. Preview rebuilt in a scratch copy: 0 problems; no console errors in the re-run checks.
- Still open, not blocking: the small static-figure labels at 390 px. The site-wide Google Fonts request is unchanged.

## First round: required change

### R1. Section 3: wrong section number

The formula that produces 0.735759 is in section 6 (Differentiating the Radial Density); section 5 gives only the rules.

Replace `Section 5 will produce that number from a formula.` with `Section 6 will produce that number from a formula.`

## Recommended (not blocking)

- Section 5, the exponential: the existence of the special base is asserted. Replace `In between is a base for which the number is exactly 1.` with `We also take it as given that this number grows steadily with the base, so that in between there is exactly one base for which it is 1.`
- Chain rule, step 3: Δy is never defined. Replace `Put <math display="inline"><mrow><mi>k</mi><mo>=</mo><mi mathvariant="normal">Δ</mi><mi>u</mi></mrow></math> and divide by` with `Put <math display="inline"><mrow><mi>k</mi><mo>=</mo><mi mathvariant="normal">Δ</mi><mi>u</mi></mrow></math>, call the resulting change in <math display="inline"><mi>y</mi></math> <math display="inline"><mrow><mi mathvariant="normal">Δ</mi><mi>y</mi></mrow></math>, and divide by`.
- Exercise 2 needs the limit of a quotient, which is not among the three quoted facts. After `and a constant factor can be taken outside.` add ` (For a reciprocal we also use that the limit of 1/g is 1 divided by the limit of g, when that limit is not zero.)`
- The step slider is logarithmic and shows 0.501, never the table's 0.5. In `calc.js`, replace `h = Math.pow(10, -k.get() / 10)` with `h = k.get() === 3 ? 0.5 : Math.pow(10, -k.get() / 10)`.
- At 390 px the static figures' tick labels are about 8 px.

The slider change was tried on a scratch preview copy (the secant slope then reads 0.346923, as in the table), and the page fragment with all replacements here parses as XML.

## Mathematics re-derived

Running total; secant and derivative; derivatives of a constant, x and x^2; differentiable implies no jumps; sum, constant factor, product, power (induction) and chain rules (the leftover E(k) argument is sound and never divides by Δu); exponential slope proportional to height; P' = 8r(1-r)e^(-2r); sign table and maximum at r = 1; P'' = 8(1-4r+2r^2)e^(-2r), P''(1) = -8e^(-2), P''(0) = 8. All correct. Exercises 1 to 5: correct (3x^2; -1/x^2; maximum e^(-1) at 1; -2e^(-2r)/π, never zero; r = 1 ∓ √2/2 = 0.2929, 1.7071).

## Numbers

Every cell of the running-total, average-rate, secant, base-2/e/3 and P, P' tables recomputed: all agree. Inline 0.541341, 0.735759, -1.082682, 0.6931, 1.0986: correct.

## Sliders against the text

240 readouts (12 distances, 5 steps, 4 readouts) agree with own computation, 0 mismatches. Table rows h = 1, 0.1, 0.01, 0.001 are reproducible; h = 0.5 is not (see above). "Level" is reported at r = 1 and r = 0. Keyboard (arrows, PageUp/PageDown, Home/End, both buttons) and mouse drag on both plots work. Touch emulation at 390 px, light and dark: vertical swipes on either plot scroll without changing r; tap and sideways drag set it; both sliders respond. The colour names (orange dashed, violet) match in both themes.

## Self-containment and where a student may stall

The mean value theorem is quoted and explained in words. The likely stall points are Δy, the special base and the reciprocal limit (recommendations above). Other section cross-references were checked and are right.

## Citations

Neither calculus text was found in rfwb `spec/` (`6af3420`) by name search.

OpenStax Calculus Vol. 1 section 3.1 (title matches) and Active Calculus 2e: fetched 2026-12-04, HTTP 200, free. Contents beyond titles not read, consistent with `[record]`.

## House rules, markup, rendering

- The opening is a neutral question. No `!` anywhere in the file (MathML and SVG included), no raw backticks, no `mathvariant="bold"`; SVG colours are `#rrggbb` or `none`. The fragment parses under `xml.etree.ElementTree` inside one wrapper. Curly quotes on the page mark terms, not quotations of a person.
- Inline SVGs are byte-identical to the files in `site/figures/bg-calc-derivatives/`.
- Headless chromium at 1000 and 390 px, light and dark (`prefers-color-scheme`; `data-theme="dark"` also switches the background): no horizontal page overflow, answers open or closed; no console errors or warnings. Spot-checked screenshots show legible figures and controls; two elements with a few pixels of `scrollHeight` excess showed no visible clipping.
- JavaScript off: the fallback sentence appears and is true; answers open.
- Requests: the page's own HTML, `calc.css`, `calc.js`, plus Google Fonts (stylesheet and font files). The fonts link is added by `tools/build_site.py` to every `qtaim` page, not by this page; if "no external requests" is meant strictly, that is a site-wide change.
- Relative links resolve in the preview. In a live build, links among the three parts render as "in review" until each target is passed.

## Not done

- Replacement HTML was checked only for XML parsing, not rendered; the added MathML writes primes without the inner `<mrow>` the page uses, so look at them after applying.
- No Firefox or Safari, no physical touch device (touch was emulated), no screen-reader or print check.
- Contrast was judged by eye, not measured. TikZ figures were inspected as rendered, not recompiled.

## Realignment (2026-12-11)

- **Status:** quick diff check: fresh Claude Sonnet 5.5 agent, low effort, 2026-12-11, PASS.
- **Page after the realignment:** `site/articles/bg-calc-derivatives.html`, sha256 `247dce4454fcf9edb09b41363e072f9ebc93d86af947251e53e3ca2ef7589a3d`.
- **Class:** mechanical (names, terms, spelling and typography only). A first version also carried two framing sentences about attractors; they were removed because the series pages are self-contained and the sentences introduced a term the page does not explain.
- **What changed:** Title suffix and footer: AIM. Section 2 heading: "How Fast Does the Total Grow?" became "The Rate of Growth of the Total". The typographic quotation marks around the rate at a point became italics. The word "just" removed from the definition of the tangent. No claim, number or equation changed.
- **Self-checks:** The preview build reports 0 problems. A guard script compared the page with its earlier text: svg, script and style blocks and every math block are identical except as listed under What changed; no number was removed or added; the page parses as XML; there is no exclamation mark, backtick, bold MathML attribute or quotation mark in the visible text; spelling is American; every ../slug/ link resolves to a page registered in site.json and every glossary anchor exists. These checks are the realigning agent's own and are not an independent review.
- **Codex findings received:** none. The quick check by the fresh agent reported PASS on all four points: no claim, number, equation, opening or framing changed; names follow the standard; spelling is American; the page builds with 0 problems. No finding to apply.
