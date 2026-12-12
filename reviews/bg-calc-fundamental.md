# Independent Review: `bg-calc-fundamental` ("The Fundamental Theorem: Counting the Electron Exactly")

- **Verdict:** **passed** (including the box "How to Choose u and v" added to section 4; earlier rounds recorded below)
- **Reviewer:** an AI reviewer agent (Claude) that did not write the page. This is not a human peer review.
- **Date:** 2026-12-04
- **Page:** `site/articles/bg-calc-fundamental.html` (untracked), sha256 `9581038be5d207734047ce0a818b7e6e22a925aa7a8e1c1d661503b2ee3b5ae1`
- **Assets:** `site/assets/bg-calc/calc.js` sha256 `0fe36317034f0ba514c07d02b04dd88fc9bdf1578146bca6264bcd3acaf7e813`; `calc.css` sha256 `3b6c1142a30117555e34e3fd8ba3dce80c8e3df5d8b0b308c9db3ce98c782dd2`
- **Repository HEAD:** `bdf04fd`; **rfwb commit:** `6af3420`. The pages use no library or rfwb data; all numbers are closed-form or sums of the closed form.
- **Method:** own Python (stdlib and numpy) for the numbers; own headless-chromium DevTools driver on a preview build made by `build/handoff/bg-calc/build.sh` in a scratch copy (67 pages, 0 problems). The author's `data.json` and check scripts were not used as evidence; afterwards, 67 values in `data.json` (three rule tables and N, P) matched the reviewer's formulas exactly, and its other entries agreed on inspection.

## Check of the added box "How to Choose u and v" (2026-12-04)

- Page sha256 `1521203a9f7e17f850c1df6882be0ec1717648246be164e1432d7057ece12bec`. The diff against `build/handoff/bg-calc/published/bg-calc-fundamental.html` (sha256 `77175b5c...`, the revision passed below) is this one block, at the end of section 4. Only the block was reviewed.
- Mathematics re-derived: both steps of the good choice and the sum -e^(-2r)(2r^2+2r+1)+C; the poor choice 4/3 r^3 e^(-2r) + integral of 8/3 r^3 e^(-2r); C = 1 from N(0) = 0, matching N(R) of section 5; (ln r)' = 1/r by the chain rule; integral of ln r = r ln r - r + C; the exercise r^3 ln r/3 - r^3/9 + C. The three antiderivatives were also checked by numerical differentiation (error below 1e-8). All correct.
- Definitions: the antiderivative reading is scoped to the box and rests on section 3; ln r is defined from e, and the existence of its derivative is declared as assumed. The rule of thumb is stated as a guide with no promise of success, and the ln example shows a case where half of it fails.
- House rules: parses as XML; no `!`, raw backtick or `mathvariant="bold"`; no quotation, link or research anecdote.
- Preview rebuilt in a scratch copy (70 pages, 0 problems). At 320, 390 (light and dark) and 1000 px, answer open: no page or box overflow, no console errors; screenshots read correctly.

Recommended, not blocking:

- The sentence before the box uses the short integrals to mean limits a to b. Replace `In this box an integral <em>without limits</em> means` with `In this box, unlike in the picture above, an integral <em>without limits</em> means`.
- Section 5 comes after the box. Replace `The good result agrees with section 5:` with `The good result agrees with what section 5 finds next:`.
- Replace `Take the integral of the electron,` with `Take the integral that counts the electron,`.
- "r ln r" is set tight and looks like "rln r": add `<mspace width="0.167em"></mspace>` before the `ln` group where it follows `r` or a fraction.
- At 390 px the final period of the answer wraps to a line of its own.

## Re-check of the revised page (2026-12-04)

- Revised page sha256 `77175b5c4085e5f7466b5b0e0cad127f7f70602a257c5011c257af71ddfe5b59`; `calc.js` `bee4f08d43e40f276f31deddf0599eab8e36bdd36ed430627ece6528b6bb6473`; `calc.css` unchanged. The hashes in the header are those of the first round.
- Diffed the revised page and `calc.js` directly against the copies in `build/handoff/bg-calc/reviewed/`: only the changes described here and in the other two records. `revise.py --verify` also reports equality.
- R1, R2 and R3 applied as written, as were the h < 0 step, exercise 4 and the section 8 sentence. The new MathML was viewed rendered (section 4 and exercise 4 at 390 px, section 2 steps at 1000 px, caption at 390 px) and reads correctly. The buttons carry the new labels; no page overflow with answers open.
- All three fragments parse as XML, with no `!` and no `mathvariant="bold"`. Preview rebuilt in a scratch copy: 0 problems; no console errors in the re-run checks.
- Still open, not blocking: the small static-figure labels at 390 px. The site-wide Google Fonts request is unchanged.

## First round: required changes

### R1. Section 6 buttons do not give what their labels say

The slider step is 0.01, and the buttons set r = 1.34, 2.66, 4.20. The readout then shows N = 0.501464, 0.899839 and 0.989953: the button "Nine tenths" gives less than nine tenths and "Ninety-nine hundredths" less than 0.99, against the table's 1.3370, 2.6612, 4.2030.

In `site/assets/bg-calc/calc.js`, replace
```js
    [["Half the electron", 1.34], ["Nine tenths", 2.66], ["Ninety-nine hundredths", 4.2]].forEach(function (o) {
```
with
```js
    [["About half (r = 1.34)", 1.34], ["About nine tenths (r = 2.66)", 2.66], ["About ninety-nine hundredths (r = 4.20)", 4.2]].forEach(function (o) {
```
Tried on a scratch preview copy: the buttons read as before under honest labels, with no overflow at 390 px; the page fragment with all replacements below parses as XML.

### R2. Section 4: the integrals without limits are never introduced

The series has only defined the integral with limits over a variable of x or r; the figure and the boxed equation use ∫u dv and ∫v du.

Replace
```html
Thin level slices to the left of the curve have area <math display="inline"><mrow><mi>u</mi><mspace width="0.167em"></mspace><mi>d</mi><mi>v</mi></mrow></math>.</p>
```
with
```html
Thin level slices to the left of the curve have area <math display="inline"><mrow><mi>u</mi><mspace width="0.167em"></mspace><mi>d</mi><mi>v</mi></mrow></math>, where <math display="inline"><mrow><mi>d</mi><mi>v</mi><mo>=</mo><mi>v</mi><mo>′</mo><mspace width="0.167em"></mspace><mi>d</mi><mi>x</mi></mrow></math>. Adding up each kind of slice gives two integrals, written for short without limits: <math display="inline"><mrow><mo>∫</mo><mi>v</mi><mspace width="0.167em"></mspace><mi>d</mi><mi>u</mi></mrow></math> means <math display="inline"><mrow><msubsup><mo>∫</mo><mi>a</mi><mi>b</mi></msubsup><mi>v</mi><mspace width="0.167em"></mspace><mi>u</mi><mo>′</mo><mspace width="0.167em"></mspace><mi>d</mi><mi>x</mi></mrow></math>, and <math display="inline"><mrow><mo>∫</mo><mi>u</mi><mspace width="0.167em"></mspace><mi>d</mi><mi>v</mi></mrow></math> means <math display="inline"><mrow><msubsup><mo>∫</mo><mi>a</mi><mi>b</mi></msubsup><mi>u</mi><mspace width="0.167em"></mspace><mi>v</mi><mo>′</mo><mspace width="0.167em"></mspace><mi>d</mi><mi>x</mi></mrow></math>.</p>
```

### R3. Section 5 figure: "integrand" is never introduced

The upper panel of the area figure is labelled "P(r), the integrand". None of the three pages uses or defines the word. A clause in the caption fixes it without rebuilding the figure.

Replace
```html
Above, the area up to 2 bohr.
```
with
```html
Above, the area up to 2 bohr under <math display="inline"><mrow><mi>P</mi><mo stretchy="false">(</mo><mi>r</mi><mo stretchy="false">)</mo></mrow></math>, the function being integrated, which is called the integrand.
```

## Recommended (not blocking)

- Section 2, step 5 uses an integral running backwards, which the series has not defined. Replace the step with
```html
<li><div class="sx">For <math display="inline"><mrow><mi>h</mi><mo>&lt;</mo><mn>0</mn></mrow></math> the slice runs from <math display="inline"><mrow><mi>x</mi><mo>+</mo><mi>h</mi></mrow></math> to <math display="inline"><mi>x</mi></math> and has width <math display="inline"><mrow><mo>−</mo><mi>h</mi></mrow></math>. Its area is <math display="inline"><mrow><mi>A</mi><mo stretchy="false">(</mo><mi>x</mi><mo stretchy="false">)</mo><mo>−</mo><mi>A</mi><mo stretchy="false">(</mo><mi>x</mi><mo>+</mo><mi>h</mi><mo stretchy="false">)</mo></mrow></math>. Dividing that by the width gives the same quotient, between the same kind of bounds.</div></li>
```
- Exercise 4 leaves the far boundary term to the reader. Replace `(at the far end by one more integration of the inequality of section 7). The last integral is` with `(at the far end because integrating the inequality of section 7 once more gives <math display="inline"><mrow><msup><mi>e</mi><mi>x</mi></msup><mo>≥</mo><msup><mi>x</mi><mn>4</mn></msup><mo>/</mo><mn>24</mn></mrow></math>, so that <math display="inline"><mrow><msup><mi>r</mi><mn>3</mn></msup><msup><mi>e</mi><mrow><mo>−</mo><mn>2</mn><mi>r</mi></mrow></msup><mo>≤</mo><mn>3</mn><mo>/</mo><mo stretchy="false">(</mo><mn>2</mn><mi>r</mi><mo stretchy="false">)</mo></mrow></math>). By section 5, letting <math display="inline"><mi>R</mi></math> grow in <math display="inline"><msub><mi>I</mi><mn>2</mn></msub></math>, the last integral is`.
- Section 8: "Two checks need no computer" is followed by three sentences, the first of which is not a check. Replace `Two checks need no computer. A ball` with `Some checks need no box sums. A ball`.
- At 390 px the static figures' tick and legend text is about 8 px or smaller.

## Mathematics re-derived

First direction (trapping between m and M; h < 0 true, see above); second direction via zero slope implies constant; the sum-of-changes heuristic; integration by parts, algebraically and as areas; I0, I1, I2 and N(R) = 1 - e^(-2R)(1+2R+2R^2), checked by differentiation and by Simpson quadrature; the inequalities e^x ≥ 1, 1+x, ..., x^3/6 and the limit; tail 221 e^(-20); the box sum and the cube bounds and half-space symmetry. All correct. Exercises 1 to 5: correct (13e^(-4); 5e^(-2) - 13e^(-4); 1; 3/2, also by quadrature; 2x P(x^2)).

## Numbers

N(R) table and the three radii (bisection: 1.337030, 2.661160, 4.202973): agree. Cube sums for 8 to 128 per edge recomputed by octant symmetry and the limit by an independent face-pyramid Gauss quadrature (0.9998714032): all sums and errors agree. Bounds 0.9994777 and 0.9999998; 9.86e-7; 4.56e-7: correct.

## Sliders against the text

36 readouts (12 distances, 3 readouts) agree with own computation, 0 mismatches; the defect is only the button labels (R1). Keyboard and mouse drag on both plots work. Touch emulation at 390 px, light and dark: vertical swipes scroll without changing r; tap and sideways drag set it; the slider responds. The violet bar and tangent match the text in the light screenshot; in the dark one (r = 6.52) the tangent is violet and the bar, which shares its style class, is too short to see.

## Self-containment and where a student may stall

Stall points: ∫u dv (R2), the h < 0 case and exercise 4 (recommended). The closing links announce that they need more mathematics; their link texts match the target pages, which are passed.

## Citations

Bader (1990) appears in rfwb `spec/action-principle.md` (line 224, marked `[read]` there); the calculus texts were not found in `spec/` by name search.

OpenStax Calculus Vol. 1 section 5.3 and Vol. 2 section 3.1 (titles match), MIT OCW RES.18-001: fetched 2026-12-04, HTTP 200, free. Bader (1990) was not checked against a primary copy; it is tagged `[record]` and cited only as the source of the atomic regions.

## House rules, markup, rendering

- The opening is a neutral question. No `!` anywhere in the file (MathML and SVG included), no raw backticks, no `mathvariant="bold"`; SVG colours are `#rrggbb` or `none`. The fragment parses under `xml.etree.ElementTree` inside one wrapper. Curly quotes on the page mark terms, not quotations of a person.
- Inline SVGs are byte-identical to the files in `site/figures/bg-calc-fundamental/`.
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
- **Page after the realignment:** `site/articles/bg-calc-fundamental.html`, sha256 `b9040a005fee67677e1b95b8b2a47500581b56e65c2d755fcc1214ce4ca0a8bb`.
- **Class:** content and framing (the callout "Where this leads" and the section 7 opening are rewritten).
- **What changed:** Callout "Where this leads": AIM replaces QTAIM; a selector field determines the region of the population integral, and for the electron density the boundary of the region comes from the shape of rho itself; the derivatives needed come after the series. Section 7 retitled "The Total Is One Electron", with its rhetorical question rewritten as a statement; "The sums of part 1 were telling the truth" became "This agrees with the sums of part 1"; "You can see it in the sums" became "The sums show it"; the typographic quotation marks around rho and omega became italics; "just N(R)" became "N(R)"; American spelling (Neighboring, center, centered, centers). Section 10: the link text for the essay on the calculus of variations is now descriptive, and the bullet on the calculus-of-variations page says the action gives balance laws for every region. No equation, table value or number changed. Title suffix and footer: AIM.
- **Self-checks:** The preview build reports 0 problems. A guard script compared the page with its earlier text: svg, script and style blocks and every math block are identical except as listed under What changed; no number was removed or added; the page parses as XML; there is no exclamation mark, backtick, bold MathML attribute or quotation mark in the visible text; spelling is American; every ../slug/ link resolves to a page registered in site.json and every glossary anchor exists. These checks are the realigning agent's own and are not an independent review.
- **Codex findings received:** none.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 2. **Final verdict:** PASS (no blocking finding remains).
- **Page read by the final round:** `site/articles/bg-calc-fundamental.html`, sha256 `3e2da12ef95fd489638d33bc1e180d609a06d424db2acba4ecf40a646fcccb92`. The page changed after this round by one link text, noted at the end of this record. The committed page has sha256 `b9040a005fee67677e1b95b8b2a47500581b56e65c2d755fcc1214ce4ca0a8bb`.
- **What the reviewer saw:** a text rendering of the page with the mathematics as LaTeX, the text diff against the earlier page, this record, the glossary with its anchor ids, a script-resolved list of the page's links, the register of postulates and the rules, the Lean statements where the page cites them, and slim computed data. It saw no HTML, figures or links.
- **What it could not check:** links (resolved by a script instead), figures, numbers that have no data in the package, books such as Bader (1990), and anything that needs running a command. It is a different model family from the other reviewers and is not infallible; every finding below was judged by the realigning agent.
- **Findings and dispositions:**
  - Round 1, finding 1 (blocking): The opening question ("How do slopes and areas undo each other, and how much of the hydrogen electron lies within a given distance of the proton?") is a compound question, which the reviewer read as breaking the rule that a page opens with one neutral question (proposed: rewrite it as one clause with "while giving the fraction"). Rejected. The sentence is one neutral question about the page's two subjects; it is not rhetorical, and AGENTS.md ("Openings are neutral questions") does not limit an opening to a single clause. The opening is word for word the one the page had before the realignment, so the realignment did not rewrite it, and the proposed text changes its meaning. The round 2 brief gave the reviewer this disposition and asked it to repeat the finding only if it could name a rule in the site guidance that the sentence breaks; it did not repeat it.
  - Round 2: No findings. The reviewer reported re-deriving sections 2 to 5, 7 and 8 (both directions of the fundamental theorem, integration by parts and the area identity, the antiderivatives and N(R) = 1 - exp(-2R)(1 + 2R + 2R^2) with N'(R) = P(R), the limit of 1 as R grows, the definition of the number of electrons in a region, and exercises 1 to 5) and tracing the numbers to the data, and found that the realignment changes alter no mathematics or number and do not overstate the selector postulate or the determination theorem. Nothing to apply. The reviewer could not open the external links (OpenStax, MIT OpenCourseWare), the figures or the interactive sliders. The realignment changed no equation, table value or number on this page, so no Gemini recheck is requested.

Change after review (2026-12-12): the link text to the variations essay in section 10 now gives the essay's new title, "The Calculus of Variations, from Euler–Lagrange to Open Atoms" (maintainer, 2026-12-11). The realignment had made the text descriptive ("An essay on the calculus of variations"), in place of the essay's earlier title; this change supersedes that sentence of the realignment entry. The link target is unchanged. No other text changed. The committed page has sha256 `b9040a005fee67677e1b95b8b2a47500581b56e65c2d755fcc1214ce4ca0a8bb`; the page that the Wolfram AI read (sha256 `3e2da12ef95fd489638d33bc1e180d609a06d424db2acba4ecf40a646fcccb92`) differs from it by this link text only.

## Full review (2026-12-12): Wolfram AI gpt-5.4

- **Reader and text:** Wolfram AI, gpt-5.4 (review server), 2026-12-12; readable text sha256 `40a78d40ae247e35e28512846dcb5a22db5aa329c45e2d4d76ede5abfe95c54e`; page source sha256 `b9040a005fee67677e1b95b8b2a47500581b56e65c2d755fcc1214ce4ca0a8bb`. The package held the page text, DATA-data.json, the glossary, the rules and the register (no source or Lean files); no earlier review. This is the first read of the page as committed, with the link text of section 10 changed on 2026-12-12.
- **Verdict as returned:** CHANGES REQUIRED (2 findings, both marked blocking). **Re-derived:** sections 2 to 5 and 7 to 9: both directions of the fundamental theorem, the telescoping sum, integration by parts, the antiderivative of 4r^2 exp(-2r), N(R) = 1 - exp(-2R)(1 + 2R + 2R^2) with N'(R) = P(R), the limit 1, the shell and box formula, exercises 1 to 5; the displayed formulas are correct, and one step of section 7 is worded wrongly (finding 1). **Numbers:** N at 0.5 to 10, the radii 1.3370, 2.6612 and 4.2030, the tail and its bound, the cube value, the box-sum table with errors, the cube bounds and exercises 1 and 2 agree with DATA-data.json; the method behind "computed separately by a more accurate method" is not traceable beyond the value. **Citations:** the selector and determination statements agree with the register and glossary; the further-reading entries could not be checked. **Not checked:** figures, links, the sliders, the Bader book details, the provenance script.
- **Findings and dispositions:** 1. [blocking] section 7, first comparison step: "its slope e^x = (e^{x/2})^2 is never negative" conflates the function and its slope. Applied: "its slope is e^x = (e^{x/2})^2, which is never negative" (words only, "slope" kept as the page uses it; the math blocks are unchanged). | 2. [blocking] the opening question is informal and not neutral (proposed: a declarative sentence). Rejected: RULES.md says "Openings are neutral questions", the sentence is the page's one opening question, and the replacement would remove it; the other question marks of the visible text are two exercise statements.
- **Numbers (agent's check, scripted):** every numeric token of the page text with two or more decimals (40 distinct) traces to DATA-data.json at the printed precision, directly or as 1 minus the value (the two written in scientific notation, 4.56 and 9.86 times 10^-7, were matched by hand to tail.exact and tail.bound).
- **Focused read** (gpt-5.4, readable text sha256 `5cd90753d82ae58435164d3965724783a9ae0602f14c8b7bea2e1d028c3ac5d2`; page source sha256 `6ef666a98a513b3ef1ff8ae42d364df281970fabf02b7ec41eb7a0f860a55bbd`): PASS, no finding. Item 1 found correct; the rejection confirmed (its line "R1: holds" says the rejection holds: the opening is a neutral question under the rule).
- **Status:** passed (the last read of the current text has no blocking finding). The link text change of 2026-12-12 is covered by this read.
