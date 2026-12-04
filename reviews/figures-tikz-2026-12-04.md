# Review of the TikZ redrawings of the static figures, 2026-12-04

Reviewer: an AI reviewer agent (Claude), which did not make the figures. This is not a human review.

## Overall verdict

**Ready to publish: 37 of 37 figures pass** after the recheck of 2026-12-04. R1 to R3 were applied by the figures' side, and the four affected figures were recompiled. Rechecked by this AI reviewer: arrowheads in `bo-spine-0` and `iqa-model-0` are symmetric about their shafts; the `research-jensen-gto-vs-eto-0` legend is below the plot, covering no data, with nothing clipped; the L-hat in `research-lagrangian-ga44-0` is bold. A new worktree production build reports 62 pages, 0 problems. Only those four were rechecked. S1 to S7 and the pre-existing items remain as non-blocking notes.

## Method

- Production build in a temporary git worktree of HEAD with the uncommitted `site.json`, `tools/build_site.py`, `tools/build_figures.py`, `site/figures/` and `site.local.json`: 8 sections, 62 pages, 0 awaiting review, 0 problems. The main `docs/` was not built.
- All 37 replaced SVGs rendered in headless Chromium beside the HEAD `docs/` originals, each 700 px wide, light theme, and inspected; selected figures enlarged with rsvg-convert. Dark theme sampled on two figures.
- Digits in the original `<text>` compared with the TeX labels: none lost; the only additions are the exponent 2 where "Lap" became a squared nabla (two figures). Text element counts match label counts where originals are in `site/articles/`. Signs, units, symbols and transliterations were checked by eye in the side-by-side renders. For the text-dense `research-bader-keith-0`, `research-horizon-dirac-compton-surface-0`, `research-horizon-elf-orbital-fock-0`, `research-neumann-poisson-0` and `research-lagrangian-ga44-0` (labels 2 onward; labels 0 and 1 were checked separately), each source string was also compared with its TeX label: no changed sign, operator or value. Math segments containing L or G were searched in all TeX files: integrated L is upright, densities are script L, kinetic G is plain.
- Root `<svg>` sizing styles of the originals (the `max-width` of the ELF figures) are carried over.
- All 198 inline SVGs in the built pages (outside scripts) parse as XML; no duplicate ids on any page; no dangling `href`/`url(#)` references in the redrawn pages. Every replacement has a non-empty `aria-label` that fits the picture.
- `h2p-tunnelling`: the canvas edit renders N with downstairs L and R, values unchanged, no overlap.
- Stray files: no new PostScript or image files from an accidental shell run (ImageMagick `import`) at top level of the repository, `tools/`, `site/`, `reviews/`, `~/src` or the home directory since 2026-12-03.

## Required fixes of the first pass (all applied)

- **R1 (bo-spine-0, iqa-model-0): arrowhead rotation has the wrong sign.** The `cm={a,b,c,d,...}` matrices act in PGF canvas coordinates (y up), but were written for SVG (y down). Each head is rotated by minus the tangent angle, an error of twice that angle (about 10 to 38 degrees). In every `\begin{scope}[cm={a,b,c,d,(0,0)}]` of these two files, use `cm={a,-b,-c,d,(0,0)}` (7 in `bo-spine-0.tex`, 4 in `iqa-model-0.tex`; the 180 degree one is unaffected). No other figure uses this construct. Confirm at high zoom that each head is symmetric about its shaft.
- **R2 (research-jensen-gto-vs-eto-0): the legend covers data.** The box at x 78 to 296, y 34 to 126 hides the blue and violet curves between about r = 1e-4 and 1e-3 bohr. The source has the same rectangle, but the original never rendered it (see below), so the replacement is the first to show the occlusion. Move the legend off all curves (for example above or beside the plot, enlarging the viewBox).
- **R3 (research-lagrangian-ga44-0): L-hat notation.** The figure sets `\hat{L}` (not bold); the page's own equation for the same vacuum contraction sets a bold upright L with hat. Use `\hat{\mathbf{L}}`. `L_chem(x)` in the title is correctly script. `CONVENTIONS.md` gives no separate rule for this operator that I found.

## Recommended, not blocking

- S1: `research-horizon-ehrenfest-stress-0`, the F_Ehr = 0 (z = 0.8328) label is at 8.6 (original 11) and hard to read at 700 px; break it over two lines at about 11.
- S2: set the unit e upright in `qa-electron-localization-function-17` ("2.21 e" and the others); similar italic e^- occurs in other figures.
- S3: give the N(...) labels of `bg-integrating-out-4` a light halo or bold weight.
- S4: the redrawings have fixed light backgrounds and colours, while at least some originals followed the theme variables. They stay readable in dark mode but appear as light panels. This is a maintainer decision.
- S5: labels are now glyph paths, so in-figure text is no longer selectable or searchable; the `aria-label` summaries do not carry the numbers of the text-heavy research figures. Consider fuller descriptions.
- S6: `research-lagrangian-ga44-0` and `research-lchem-ga44-showcase-0` originals had `<title>` and `<desc>` (via `aria-labelledby`; recorded as no original aria-label). The new labels are sound but less specific (for example the Pontryagin density and the signature of the algebra are not named); consider reusing the `<desc>` text.
- S7: `qa-alkane-methyls-0` axis ticks C4 to C12 are now set as C with a subscript. Accepted as the usual notation for chain length under an axis titled "carbon atoms in the chain"; revert if plain C4 is preferred.

## Pre-existing, outside the redrawing

- The originals of `research-lagrangian-ga44-0`, `research-lchem-ga44-showcase-0` and both `research-jensen-gto-vs-eto` figures render broken in the HEAD `docs/` (HTML `<sub>` inside SVG `<text>` ends the SVG). The redrawings fix the display; the invalid markup remains in `site/articles/`.
- `research-jensen-gto-vs-eto-0` draws five lines including the reference but has four legend entries; one entry names two basis sets in one colour while a grey curve has no matching entry. Check against the data.
- Whole-page XML parsing of the checked pages fails at line 10 (the head) identically in HEAD and in the new build.

## Figures

| Figure | Result |
|---|---|
| bg-calculus-of-variations-0 | PASS |
| bg-calculus-of-variations-1 | PASS; density term script L |
| bg-calculus-of-variations-3 | PASS; integrated L upright |
| bg-completing-square-0 | PASS |
| bg-completing-square-1 | PASS |
| bg-completing-square-2 | PASS |
| bg-completing-square-3 | PASS |
| bg-completing-square-4 | PASS |
| bg-integrating-out-0 | PASS |
| bg-integrating-out-1 | PASS |
| bg-integrating-out-2 | PASS |
| bg-integrating-out-3 | PASS |
| bg-integrating-out-4 | PASS; see S3 (contour runs through the thinner N(C) label) |
| bo-spine-0 | PASS on recheck (R1 applied) |
| commentary-anderson-ayers-divergence-0 | PASS |
| commentary-cioslowski-dirac-0 | PASS; L_BO script with upright downstairs BO |
| essay-variations-first-1 | PASS; fixes label overlap |
| essay-variations-first-2 | PASS |
| iqa-model-0 | PASS on recheck (R1 applied) |
| lchem-0 | PASS |
| qa-alkane-methyls-0 | PASS |
| qa-electron-localization-function-0 | PASS |
| qa-electron-localization-function-1 | PASS |
| qa-electron-localization-function-16 | PASS |
| qa-electron-localization-function-17 | PASS; see S2 (unit e set italic) |
| qa-h2o-lcao-zero-ode-2 | PASS |
| research-bader-keith-0 | PASS; two box lines reduced 11.5 to 10, now fit (original overflowed) |
| research-horizon-dirac-compton-surface-0 | PASS |
| research-horizon-ehrenfest-stress-0 | PASS; see S1 (F_Ehr label shrunk 11 to 8.6) |
| research-horizon-elf-orbital-fock-0 | PASS |
| research-horizon-noether-spacetime-0 | PASS |
| research-jensen-gto-vs-eto-0 | PASS on recheck (R2 applied) |
| research-jensen-gto-vs-eto-1 | PASS; restores broken original axis titles; smaller top label (10.2 vs 11.5) |
| research-lagrangian-ga44-0 | PASS on recheck (R3 applied) |
| research-lchem-ga44-showcase-0 | PASS; restores content missing from the original rendering (checked against source text) |
| research-lchem-subsystem-horizons-0 | PASS |
| research-neumann-poisson-0 | PASS |
