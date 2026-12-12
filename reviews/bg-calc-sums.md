# Independent Review: `bg-calc-sums` ("Adding Up Slices: Counting One Electron")

- **Verdict:** **passed** (after revision; the first round asked for changes, recorded below and now resolved)
- **Reviewer:** an AI reviewer agent (Claude) that did not write the page. This is not a human peer review.
- **Date:** 2026-12-04
- **Page:** `site/articles/bg-calc-sums.html` (untracked), sha256 `1ce5fde31d51e06a9ec7f8aba8a179f31c63aa14a5e3444f0253d1485797b897`
- **Assets:** `site/assets/bg-calc/calc.js` sha256 `0fe36317034f0ba514c07d02b04dd88fc9bdf1578146bca6264bcd3acaf7e813`; `calc.css` sha256 `3b6c1142a30117555e34e3fd8ba3dce80c8e3df5d8b0b308c9db3ce98c782dd2`
- **Repository HEAD:** `bdf04fd`; **rfwb commit:** `6af3420`. The pages use no library or rfwb data; all numbers are closed-form or sums of the closed form.
- **Method:** own Python (stdlib and numpy) for the numbers; own headless-chromium DevTools driver on a preview build made by `build/handoff/bg-calc/build.sh` in a scratch copy (67 pages, 0 problems). The author's `data.json` and check scripts were not used as evidence; afterwards, 67 values in `data.json` (three rule tables and N, P) matched the reviewer's formulas exactly, and its other entries agreed on inspection.

## Re-check of the revised page (2026-12-04)

- Revised page sha256 `ba72821ea57f7a86ab9da5e4ebc0a6ae8c63a26b4689e36ac21b37fcff3b40b5`; `calc.js` `bee4f08d43e40f276f31deddf0599eab8e36bdd36ed430627ece6528b6bb6473`; `calc.css` unchanged. The hashes in the header are those of the first round.
- Diffed the revised page and `calc.js` directly against the copies in `build/handoff/bg-calc/reviewed/`: only the changes described here and in the other two records. `revise.py --verify` also reports equality.
- R1 and R2 applied as written. Recommendations applied: step 3 of the tail proof, the readout label, area shown to seven decimals, and the slider limit, in the author's wording "(the slider stops at 200 slices)", which is accurate. At 1000 and 390 px (b set to 10, n = 40) the readouts show 1.000222, 0.9999995, 0.000223. With the axis stretched a mouse press (1000 px) and a tap (390 px) at mid-plot leave b = 10; unstretched, a mouse press moves it.
- All three fragments parse as XML, with no `!` and no `mathvariant="bold"`. Preview rebuilt in a scratch copy: 0 problems; no console errors in the re-run checks.
- Still open, not blocking: the small static-figure labels at 390 px. The site-wide Google Fonts request is unchanged.

## First round: required changes

### R1. Section 7, last paragraph: the stated reason does not cover the left and right columns

For left and right sums the leading error is proportional to the difference of the end *heights*, P(b) - P(a); it nearly vanishes from 0 to 10 because both heights are about zero. Level ends remove the next term (and the leading midpoint term). The page gives only levelness. Checked: errors from 0 to 10 fall by 12.8, 15.1, 15.7, 15.6 (left) and 12.4, 15.0, 15.7, 15.9 (midpoint) per halving from n = 10 to 160.

Replace
```html
<p>You may notice that the sums from 0 to 10 in section 4 improve even faster than this. That is a special gift of this interval: the curve is level at 0 and very nearly level at 10, and the leading errors cancel between the two ends.</p>
```
with
```html
<p>You may notice that the sums from 0 to 10 in section 4 improve even faster than this: for the thinner slices in that table, halving the width divides all three errors by roughly sixteen. That is a special gift of this interval. The curve has very nearly the same height, zero, at 0 and at 10, and it is level at 0 and very nearly level at 10. The errors that would come from a difference between the two ends therefore almost cancel.</p>
```

### R2. Slider: dragging on the plot breaks when "Stretch the axis to the cutoff" is checked

The pointer position is read against the axis 0 to b, and the axis rescales on every move, so a press or drag inside the plotting area can only lower the cutoff, and a drag runs away downward. (From the code, only a position in the 12 px right margin, or a captured drag past the right edge, maps beyond b; that was not tested.) Reproduced with the mouse at 1000 px, starting at b = 10: a drag from the right edge to 60% ends at b = 1 (not 6); a further drag to 99% of the plot width leaves b = 0.5, and further in-plot drags and clicks do not raise it (the slider does).

In `site/assets/bg-calc/calc.js`, replace
```js
    plot.drag(function (v) { b.set(Math.round(v * 2) / 2); draw(); });
```
with
```js
    plot.drag(function (v) { if (zoom.checked) return; b.set(Math.round(v * 2) / 2); draw(); });
```
and, in the same function's `draw()`, add after the `plot.start(...)` line
```js
      plot.svg.style.cursor = zoom.checked ? "default" : "";
```
On the page replace `you can also press or drag on the plot to move the cutoff.` with `while the axis is not stretched, you can also press or drag on the plot to move the cutoff.` Tried on a scratch preview copy of `calc.js`: with the axis stretched, a click at mid-plot leaves b = 10; the patched page fragment parses as XML.

## Recommended (not blocking)

- Section 8, step 3: replace `The area of that slice is at most the same number.` with `(Apply step 2 once for each of the k moves.) The slice is one bohr wide, so its area is at most the same number.`
- Readout label: "Left beyond b, out of one electron" can be read as the *left* sum. In `calc.js` use `"Remaining beyond b, out of one electron"`.
- The n slider stops at 200, so the 1000 and 10 000 rows of section 5 cannot be reproduced; "Double n" from 160 gives 200. A half sentence in section 3 would do: "(the slider stops at 200 slices)".
- At b = 10, n = 40 the readouts show sum 1.000222, area 1.000000 and difference 0.000223, which do not subtract as displayed (the area is 0.9999995). Showing the area to seven decimals would help: in `calc.js` replace `area: fmt(N(end), 6)` with `area: fmt(N(end), 7)`.
- At 390 px the 600-unit static figures shrink so that tick labels are about 8 px.

## Mathematics re-derived

Shell volume times e^(-2r)/π; the three rectangle sums; R_n - L_n; the lower and upper bounds on a rising stretch and the gap 0.541341/n; limit and integral definitions and the three rules; the triangle argument for first-order left error and midpoint cancellation; the tail bound ((r+1)/r ≤ 1.1, q = 1.21 e^(-2), geometric sum, P(10)/(1-q)); the improper integral definition. All correct apart from R1. Exercises 1 to 5: correct (0.815963; 1/2 + 1/(2n); n ≥ 542; 0.010827, 0.25133, 0.04308; 0.6147076).

## Numbers

Every table cell recomputed from the closed forms: all agree to the printed digits (the 199-cell script covers all numeric tables of the three pages). Inline: 0.635284, 1.270568, q = 0.163756, 9.86e-7, 0.761897, slice error 0.000223 (unrounded 0.00022293), cutoff error 4.56e-7, 1.000222, 0.9999995. 52.9 pm agrees with the NIST 2022 sheet (5.291 772 105 44e-11 m).

## Sliders against the text

1485 readouts (3 rules, 9 cutoffs, 11 values of n, 5 readouts) agree with own computation, 0 mismatches. Keyboard: arrows, PageUp/PageDown, Home/End on both sliders, radios, checkbox, buttons, visible focus. Mouse drag (unstretched) works. Touch emulation at 390 px, light and dark: vertical and slightly slanted swipes scroll without changing b; tap and sideways drag set it; sliders and radio labels respond.

## Self-containment and where a student may stall

Terms are introduced before use; the one forward reference (the curve only falls beyond 1 bohr) is declared and is proved in part 2 without using part 1's tail. The hardest passage is the tail proof (see the first recommendation).

## Citations

Checked against rfwb `spec/` (`6af3420`): the OpenStax, Active Calculus, MIT OCW and NIST wall-chart references were not found there by name or URL search; they are tagged `[record]`.

All links fetched 2026-12-04, HTTP 200, free to read: OpenStax Calculus Vol. 1 section 5.1 (title matches), Active Calculus 2e (index redirects to front matter), MIT OCW RES.18-001 (open textbook, Strang), NIST wall chart PDF. Book contents beyond titles were not read, consistent with `[record]`.

## House rules, markup, rendering

- The opening is a neutral question. No `!` anywhere in the file (MathML and SVG included), no raw backticks, no `mathvariant="bold"`; SVG colours are `#rrggbb` or `none`. The fragment parses under `xml.etree.ElementTree` inside one wrapper. Curly quotes on the page mark terms, not quotations of a person.
- Inline SVGs are byte-identical to the files in `site/figures/bg-calc-sums/`.
- Headless chromium at 1000 and 390 px, light and dark (`prefers-color-scheme`; `data-theme="dark"` also switches the background): no horizontal page overflow, answers open or closed; no console errors or warnings. Spot-checked screenshots show legible figures and controls; two elements with a few pixels of `scrollHeight` excess showed no visible clipping.
- JavaScript off: the fallback sentence appears and is true; answers open.
- Requests: the page's own HTML, `calc.css`, `calc.js`, plus Google Fonts (stylesheet and font files). The fonts link is added by `tools/build_site.py` to every `qtaim` page, not by this page; if "no external requests" is meant strictly, that is a site-wide change.
- Relative links resolve in the preview. In a live build, links among the three parts render as "in review" until each target is passed.

## Not done

- Replacement HTML was checked only for XML parsing, not rendered; the added MathML writes primes without the inner `<mrow>` the page uses, so look at them after applying.
- No Firefox or Safari, no physical touch device (touch was emulated), no screen-reader or print check.
- Contrast was judged by eye, not measured. TikZ figures were inspected as rendered, not recompiled.

## Realignment (2026-12-11)

- **Status:** full review by the Wolfram AI done on 2026-12-11 (section "Full review (2026-12-11)" below).
- **Page after the realignment:** `site/articles/bg-calc-sums.html`, sha256 `1155b4a0afcbfbd84c035ae72ffd9a39478339f2c9c6c195d21a0cb84cc231a6`.
- **Class:** content and framing (introductory paragraph; one sentence added to section 10; wording of several sentences).
- **What changed:** Introductory paragraph: the audience sentence made plain and one sentence added (the population of an atom in a molecule is the integral of the electron density over a region, which the series builds for the hydrogen atom; pointer to the glossary entry on atomic population). Typographic quotation marks became italics; "Why the shape?" and "Our question for this page" became statements; "The area has nowhere to hide", "certainly" and "a special gift" replaced by plain wording; section 7 retitled "The Error of a Sum"; "pretence" and "Neighbouring" became American spellings; one sentence added to section 10 (part 3 turns the same integral into the population of a region of space). No equation, table value or number changed. Title suffix and footer: AIM.
- **Self-checks:** The preview build reports 0 problems. A guard script compared the page with its earlier text: svg, script and style blocks and every math block are identical except as listed under What changed; no number was removed and none was added except the reference to part 3; the page parses as XML; there is no exclamation mark, backtick, bold MathML attribute or quotation mark in the visible text; spelling is American; every ../slug/ link resolves to a page registered in site.json and every glossary anchor exists. These checks are the realigning agent's own and are not an independent review.
- **Codex findings received:** none.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 1. **Final verdict:** PASS (no blocking finding; no finding at all).
- **Page read by the final round:** `site/articles/bg-calc-sums.html`, sha256 `1155b4a0afcbfbd84c035ae72ffd9a39478339f2c9c6c195d21a0cb84cc231a6`.
- **What the reviewer saw:** a text rendering of the page with the mathematics as LaTeX, the text diff against the earlier page, this record, the glossary with its anchor ids, a script-resolved list of the page's links, the register of postulates and the rules, the Lean statements where the page cites them, and slim computed data. It saw no HTML, figures or links.
- **What it could not check:** links (resolved by a script instead), figures, numbers that have no data in the package, books such as Bader (1990), and anything that needs running a command. It is a different model family from the other reviewers and is not infallible; every finding below was judged by the realigning agent.
- **Findings and dispositions:**
  - Round 1: No findings. The reviewer reported re-deriving sections 1 to 8 (the radial density, the left, midpoint and right sums and the summation notation, R_n - L_n = (P(b) - P(a)) times the width, the trapping bounds and their gap, the definition of the integral and its three rules, the error orders, and the tail bound with q = 1.21 e^(-2) and the geometric sum), and tracing the tables and quoted values to the data. Nothing to apply. The reviewer could not open the external links (OpenStax, Active Calculus, MIT OpenCourseWare, NIST), the figures, or the interactive sliders. The realignment changed no equation, table value or number on this page, so no Gemini recheck is requested.
