# Independent Review: `research-beyond-dyadics-ga44` ("Five atomic observables that 3×3 dyadics cannot represent: chirality, Klein angles, spinor holonomy, conformal ion bundles, and vibronic cumulants in G")

- **Page:** `site/articles/research-beyond-dyadics-ga44.html` (`slug: research-beyond-dyadics-ga44`, section: `research`)
- **Independent Reviewer:** `f2578b93-c74f-41e4-b6d2-9d7199852fe7` (`Triple-Stack and Jensen GTO Reviewer`)
- **Verdict:** **passed** (`0` errors found on independent line-by-line verification)

## 1. Representation Theory, Counterexamples, & Guardrails Verified
1. **$O(3)$ vs $\mathrm{Pin}(4,4)$ Representation Proof:** Verified $\mathbb{R}^3\otimes\mathbb{R}^3 \cong \mathbf{1}^+\oplus\mathbf{3}^+\oplus\mathbf{5}^+$ across polar and quadratic axial $3\times 3$ dyadics, $\mathrm{Spin}(3)\twoheadrightarrow\mathrm{SO}(3)$ double-cover sign erasure, and exact compile-time bitmask blade counts (`9` symmetric Witt bivectors, `6` Faraday bivectors, `8` MTH spinor blades, `5` conformal Grade-1 blades).
2. **Five Live `libqtaim.so.1.3.0` Counterexamples:** Verified exact `0.00` dyadic difference vs nonzero $G$ invariants across Row 1 (`±0.004392676429` Pontryagin chirality), Row 2 (`±1.24707658` MTH pseudoscalar), Row 3 (`±1.0` holonomy), Row 4 (`-0.589056250000` conformal norm vs `0.533431` 3D drift), and Row 5 (`{1.0, 0.05}` Weyl occupation), plus `test_conventions_c` `PASS`.
3. **Citations, XML, & Guardrails:** Verified all 8 DOI/book citations with provenance tags, `135/135` `<math>` blocks with `0` XML or MathML Core errors, and `0` guardrail violations.

2026-12-04, typographic change only: the geometric algebra is now written 𝒢 (U+1D4A2) to distinguish it from the kinetic energy G; no mathematics, numbers, citations or verdicts changed.


## 2026-12-07 audit correction (source correction; not a pass)

The representation claim is limited to what one polar rank-2 tensor alone encodes; the conformal norm is identified as minus the squared dipole, and the vibronic populations are labeled typed-in test-fixture values rather than a computed state. This is a source correction, not a new independent review; the page remains in review.

## Realignment (2026-12-11)

- **Status:** full review pending: Gemini, after 2026-12-12 20:48 CST. The realignment was made by Claude (Sonnet 5.5) and has had no independent review. The page status in `site.json` is left for the coordinator to set at the merge.
- **Page:** `site/articles/research-beyond-dyadics-ga44.html`, sha256 `dc0751472eddbb008471ca05559a99cb85549fa52d700b075694d595d0dcd686`. Before the realignment (commit `56981f8`): `d18360c80b66ea8d2fe0fc9426333fd3d92840c35821b5c02bb5fc73c07b03f4`.
- **Class:** framing, because the opening is rewritten as one neutral question that places the page in the argument (the calculation supplies the fields; the action gives balance laws for every region; a selector, the selector postulate, chooses the atoms; the atomic properties follow). It is therefore not eligible for the quick diff check.
- **Changes:**
  - Opening: one neutral question (which atomic properties one polar rank-2 tensor cannot encode), then one placement sentence: the calculation supplies the fields, the atoms are the basins of a selector (the selector postulate), and the page concerns the atomic properties computed on those basins and how a 3x3 tensor or the algebra represents them. The statements that followed are unchanged.
  - Terms: QTAIM became AIM (title, description, heading, footer); `osmotic excess` became `the relativistic excess`; `(blind)` became `(no signal)` in four table cells.
  - Contents entries for sections 3 and 4 now match the headings (they read `Illustrative constructions in libqtaim (v1.3.0)` and `Blade-mask specialization: full chem generality at bare-dyadic SIMD cost`; the headings read `Illustrative constructions and limits of the examples` and `Blade-mask representation and the source layout`). The version label `v1.3.0` is still given in the text of section 3.
- **Numbers:** Removed: `1.3.0` from one contents label (still in the text). Added: `rank-2` and `3x3` in the new opening (descriptive, not data). (Method: the numeric tokens of the visible text, including formulas and figure text, of the base page and the new page were compared.)
- **Self-checks:** Preview build (`python3 tools/build_site.py --preview`) reports 0 problems; the source parses as XML (the build checks it and its list of forbidden terms). No raw backtick or mathvariant added, no exclamation mark added, every contents anchor resolves, and every link into the glossary (`#selector`, `#determination`) resolves. American spelling: none of the usual British forms left (`labelled`, `centre`, `towards`, `normalisation`). The visible text was read word by word against the base commit.
- **Independent review before the pause:** none was run for this page.
- **For the reviewer:**
  - The new opening.
