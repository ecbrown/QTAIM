# Independent Review: `research-jensen-gto-vs-eto` ("Exponential-type orbitals versus Jensen tight-nucleus Gaussian basis sets for QTAIM and 3D punctured-Maxwell IQA")

- **Page:** `site/articles/research-jensen-gto-vs-eto.html` (`slug: research-jensen-gto-vs-eto`, section: `research`)
- **Independent Reviewer:** `f2578b93-c74f-41e4-b6d2-9d7199852fe7` (`Triple-Stack and Jensen GTO Reviewer`)
- **Verdict:** **historical pass for the earlier review only; superseded for the 2026-12-07 audit alerts**

## 1. Derivations, Benchmarks, & Remediations Verified
1. **Six-Basis Ladder & MolSSI BSE Exponents:** Verified all 230+ numerical values across Suites A–D (`H₂⁺`, `H₂`, `HeH⁺`, and four-electron Full-CI `LiH`) against `jensen_gto_vs_eto.json`, including exact MolSSI BSE tightest $s$-exponents (`aug-pcJ-2` `Li`: $4891.19\;\text{bohr}^{-2}$, `aug-pcJ-3` `H`/`He`/`Li`: $542.066$, $2540.32$, $21210.9\;\text{bohr}^{-2}$, `u-aug-pcJ-3`: $22526.2\;\text{bohr}^{-2}$), Spherical vs Cartesian overlap conditioning (`51.99` vs `11927.5` on `LiH`), and `21.5×–420×` Boys–Hermite speedups.
2. **Kato Cusp Calculus, SVG Plots, & Literature Citations:** Corrected the radial Gaussian slope identity to $-\frac{\partial\ln\rho_G}{\partial r}\big|_{r\to 0^+} = \frac{4r\sum_\mu c_\mu\alpha_\mu}{\sum_\mu c_\mu}\to 0$, replaced CSS-variable SVG strokes with explicit hex palettes (`#b23a2c`, `#6a3fb0`, `#1f7a4d`, `#d08a2e`) and mapped Figure 2 `<polyline>`/`<rect>` coordinates onto exact benchmark points, aligned `Cart 6d,10f` table wording (`+19` AOs on `LiH`), and updated Puchalski–Komasa–Pachucki (2017, *Phys. Rev. A* **95**, 052506, `-8.07054799 Ha`).
3. **XML & Site Guardrail Audit:** All `<math>` and `<svg>` blocks pass strict `xml.etree.ElementTree` validation (`0` errors) and all repository terminology and notation guardrails pass (`0` violations).


## 2026-12-07 audit correction (source correction; not a pass)

The page now describes finite ETO expansions as cusp approximations, changes the ETO baseline language to a two-centre reference, gives the corrected H₂⁺ reference energy, and states that the selected ray-closure cutoff does not bound or eliminate the Gaussian tail. The H₂⁺ energy differences have been recomputed from unrounded GTO energies against the high-accuracy BO benchmark. Withdrawal placeholders remain in other table columns and were not resolved by this alert audit. The active notice is retained pending independent review; this addendum is not a pass.

## 2026-12-07 evidence audit of the two active alerts (not a pass)

### Cusp statement and H₂⁺ energy

- The governing Kato condition is the spherical-average density cusp for the exact Coulomb eigenfunction. The page's equation now labels this as the Kato limit for the exact eigenfunction; it no longer attributes exact cusp satisfaction to a finite ETO expansion. The publisher DOI record is Kato, *Communications on Pure and Applied Mathematics* **10**, 151–177 (1957), DOI [10.1002/cpa.3160100201](https://doi.org/10.1002/cpa.3160100201). The bibliographic record was checked; this audit does not claim a new full-text re-derivation.
- The saved ETO run is finite: `/home/ecbrown/src/rfwb/build/papers/h2p-bo-eto-2026-12-01/h2p_bo_eto.json` records `n_max = 5`, 30 Slater functions and, at R = 2 bohr, radial logarithmic slopes `−2.007506` at both protons. The HeH⁺ finite Full-CI ETO run records slopes `−3.939632` at He (Kato target `−4`) and `−1.968487` at H (target `−2`) at R = 1.463354 bohr. These data support “approximates” and do not support exact cusp satisfaction.
- The H₂⁺ data contain two distinct energies. `reference_R2.E_total_hartree` in the saved H₂⁺ record is `−0.602634214494946` Ha, the high-accuracy fixed-nuclei BO benchmark; the finite nₘₐₓ = 5 ETO result in `eto_references.H2p_R200.E_total` in `jensen_gto_vs_eto.json` is `−0.602634141577771` Ha. Their difference is `7.292×10⁻⁸` Ha, so identifying the benchmark as the ETO run was inaccurate. The saved benchmark metadata names Tsogbayar (2008 arXiv version) and Bishop–Cheung (1978); the article now cites the Madsen–Peek table and the peer-reviewed Tsogbayar paper by DOI record.
- I recomputed Suite A values as `(raw GTO E_total − 0.602634214494946 Ha) × 1000` mHa from the unrounded `suite_A_H2p_R200` energies. In table order these are `+389.789`, `+42.126`, `+144.445`, `+10.082`, `+8.308`, and `+8.148` mHa. The table labels them against the BO benchmark, separately from the finite-ETO IQA comparison.
- The page now states that finite GTO curves are finite-radius diagnostics and that both GTO and ETO finite expansions fail to impose exact cusp satisfaction. “Cusp recovery” wording was narrowed to finite-radius convergence.

### Outer-tail closure

- The saved source `/home/ecbrown/src/rfwb/tools/research/jensen_gto_vs_eto.py` passes `ias_rho_stop=5e-6` and `1e-12` into the IAS path calculation. `lengyel_diff.Surface` stops its density-gradient trace at the selected density threshold; `hehp_bo_eto.make_ias_geom` takes the endpoint tangent, and the IQA integration continues that tangent as a straight ray. This implements a threshold-conditioned ray closure. The source does not compare the traced Gaussian surface with a converged Gaussian asymptote or establish that the actual Gaussian IAS tends to that ray.
- The stored HeH⁺ `aug-pcJ-3` values are `E_IQA(He) = −2.844799725207698` Ha at `rho_stop=5e-6`, `−2.879904246008628` Ha at `rho_stop=1e-12`, and finite-ETO `E_IQA(He) = −2.843928615753248` Ha. Thus the ray-closed result is lower than the finite-ETO value by `0.871109` mHa, and changing the cutoff to `1e-12` lowers the Gaussian result by another `35.104521` mHa. Across bases, the raw `1e-12` differences from finite ETO span `−35.975630` to `+181.950348` mHa. These records establish cutoff sensitivity for the reported computation, not elimination or a bound on omitted tail error.
- The article now describes the selected cutoff and straight-ray continuation, states that neither proves the Gaussian asymptote nor bounds or removes the tail error, and removes the broad “standard polyatomic Gaussian foundation” conclusion. It also removes the attribution of the numerical straight-ray implementation to Keith and Bader.

### Status

Both alert conditions are now explicit in the article: the H₂⁺ value is distinguished from the finite ETO energy and its differences were recalculated; finite ETO cusp accuracy is described as approximate; the outer-tail claim is presented as cutoff-dependent numerical evidence with the unproven continuation stated. Promotional wording tied to exact ETO cusps and complete tail removal has been removed. The outer-tail calculation remains a thresholded approximation, so the notice should not be cleared on the strength of this text edit alone. The site manifest and audit notices were not changed. The article's XML fragment parses under a wrapper after serializing the `meta` and `hidden` attributes as XML; tab behavior remains controlled by the existing `p.hidden` code.

## Realignment (2026-12-11)

- **Status:** full review done on 2026-12-11 by the Wolfram AI (section "Full review (2026-12-11)" below); Gemini recheck: not required (no mathematics added or changed). The realignment was made by Claude (Sonnet 5.5); the reviewer is an AI of a different family, not a human. The page status in `site.json` is left for the coordinator to set at the merge.
- **Page:** `site/articles/research-jensen-gto-vs-eto.html`, sha256 `b01ad4d669991166822486eedb2551e08c467336f798719661525ff00e0cd8e1`. Before the realignment (commit `56981f8`): `60f56d10db58803750b452562c0cae4d5e900ea5af48249fe57ea97beaab7d21`.
- **Class:** framing, because the opening is rewritten as one neutral question that places the page in the argument (the calculation supplies the fields; the action gives balance laws for every region; a selector, the selector postulate, chooses the atoms; the atomic properties follow). It is therefore not eligible for the quick diff check.
- **Changes:**
  - Opening: one neutral question (whether Jensen tight-nucleus Gaussian basis sets reproduce the density topology and the three-dimensional IQA energies of exponential-type-orbital references), then one sentence: the calculation supplies the fields, so the basis set affects which attractors, critical points and interatomic surfaces the density has; the atoms are the basins of that density, and closure is reported as computed, not forced.
  - Spelling: `centre` became `center` at every occurrence in the opening, the text, a table note and a card heading and in the axis label of the compiled Pareto figure (TikZ source, inline SVG, hash in `site/figures/figures.json` and compiled SVG changed together). The notice for this page in `site/audit-notices.json` had `two-centre` and now has `two-center`.
  - Terms: `IAS trace` became `interatomic-surface trace`; QTAIM became AIM (title, description, heading, footer); `benchmark ladder` became `benchmark comparison` (heading and contents).
  - References: quotation marks around two article titles removed.
- **Numbers:** None added or changed. (Method: the numeric tokens of the visible text, including formulas and figure text, of the base page and the new page were compared.)
- **Self-checks:** Preview build (`python3 tools/build_site.py --preview`) reports 0 problems; the source parses as XML (the build checks it and its list of forbidden terms). No raw backtick or mathvariant added, no exclamation mark added, every contents anchor resolves, and every link into the glossary (`#selector`, `#determination`) resolves. American spelling: none of the usual British forms left (`labelled`, `centre`, `towards`, `normalisation`). The visible text was read word by word against the base commit.
- **Independent review before the pause:** none was run for this page.
- **For the reviewer:**
  - The new first two sentences.
  - The site.json card still says `two-centre` (see the coordinator's list).

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 1. **Final verdict:** PASS. The final round read the page with sha256 `8dc58731c52104d6cae73e54d25944f84b23b8cea0e002813a741ff65b772021`.
- **Page after the review:** sha256 `524ae8d6a7e99897a1b0e86c12b00597a60c802b518d1536ef5caca00964ecdc` (edits after the final round are listed below).
- **Reviewer:** an AI reviewer (gpt-5-mini through Wolfram AI Access, `LLMSynthesize`, run with the maintainer's driver `pagereview.wl`), a different model family from the author's and independent of the author. Not a human review. The inlined package: the page as it stood, the page before the realignment, the changes, the record before the realignment, the register of postulates, the determination theorem, the passed glossary, the page-specific sources, and the author's prompt (the message and the writing rules).
- **Could not check:** It cannot open links or run commands. It checks numbers only against the data inlined in the package, so numbers without data in the package (for example values from the archived runs outside this repository) were not checked; it does not see the cited sources, so citations were checked only as far as the model knows them; it does not build the Lean files or the site.
- **Round 1** (page sha256 `8dc58731c52104d6cae73e54d25944f84b23b8cea0e002813a741ff65b772021`; verdict PASS):
  - Math check M1 to M15: all re-derived without error, including the Kato cusp statement, the zero slope of a Gaussian expansion at the nucleus, the linear estimate of the attractor shift, the exponent scalings, the differences quoted from the tables (26.8 to 60.0 mbohr, 11.1 %, 16.7 mbohr = 0.9810 - 0.9643 bohr) and the speed-up ratios. **Disposition:** No change; no number was added or changed by the realignment.
  - A1 (non-blocking): "the density has" could be read as the exact density. **Disposition:** Applied after the round: "the computed density has".
  - A2 (non-blocking): the closing clause of the opening should say that the identification with Bader's atoms is for the nonrelativistic clamped-nuclei case. **Disposition:** Applied after the round: "for these nonrelativistic clamped-nuclei densities they are Bader's zero-flux atoms".
  - B1, B2, C1 to C4: informational or not checkable here: the table cells marked withdrawn pending the corrected reference, the analytic field evaluation, the exponents fetched from the Basis Set Exchange (SHA-256), the kernel runs, the timings and the provenance tags. **Disposition:** No change.
- The two wording edits followed the round and were not read again; they change no mathematics.
- **Gemini recheck:** not required under the maintainer's rule of 2026-12-11 (Gemini rechecks only pages with new mathematics and new pages): the realignment changed wording, names and labels, and added or changed no mathematics. The coordinator may still send the page.
