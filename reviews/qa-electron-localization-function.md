# Independent Review: `qa-electron-localization-function` ("What is the Electron Localization Function, and how is it useful?")

- **Reviewer:** an AI reviewer agent (Claude) that did not write the page. This is not a human review.
- **Date:** 2026-12-04. **Repository HEAD:** `531de96` (the page and its assets are untracked). No rfwb file was used.
- **Page:** `site/articles/qa-electron-localization-function.html`, `site/assets/qa-electron-localization-function/`; proposed entry `build/handoff/entries/qa-electron-localization-function.json`; scripts `build/handoff/elf-2026-12-04/`; `libqtaim` 1.5.0.
- **Verdict:** **passed** (after recheck, section 8). The first round required changes to wording, one reference and the card; all were made.

## 1. Derivations

- Conditional same-spin density, spherical average, `grad_s gamma = grad rho_s / 2`, `lap_s gamma = lap rho_s / 2 - tau_s`, `<P> = D_s s^2 / 3`: correct.
- Lagrange identity and `D_s >= 0`; vanishing for one occupied orbital: correct.
- Closed shell `D = G - |grad rho|^2/(8 rho)`, `G_W = |grad sqrt(rho)|^2 / 2`: correct.
- Uniform gas `k_F^5/(10 pi^2)`, `c_F = (3/10)(3 pi^2)^(2/3)`: correct.
- `D = K + lap rho/4 - G_W`, atomic integral `T(Omega) - T_W(Omega)`, flux statement on ELF surfaces, reading at a BCP: correct.
- Current term `-|j|^2/(2 rho)` for a closed shell: correct, and matches the cited preprint.

## 2. Numbers (own PySCF script, not the author's modules)

- RHF energies of H2O, N2, F2, LiH, C2H4: agree to the 6 decimals shown.
- All six BCP rows (rho, lap, G, G/rho, D_h, chi, ELF): agree to the 4 decimals shown.
- N2 expansion ratios 0.99994, 1.00064, 0.977, 1.278: reproduced.
- Ar and Kr minima and shell counts, sums: reproduced (Kr first minimum 0.0659, shown 0.066).
- ELF maxima (H2O lone pair and proton, N2 midpoint and lone pair, F2 midpoint and ring, C2H4 C-C and proton): positions and values reproduced; Hessians confirm maxima (ring: one zero eigenvalue).
- LiH: ELF minimum over z = 2 to 6 is 0.99800. D vanishes (ELF = 1) near z = 4.33 and 5.15, beyond the proton; a further local ELF maximum near z = 3.12 has 1 - ELF = 6e-10. From z = 3.1 to 5.15, 1 - ELF stays below 2e-9, so "position not informative" is fair.
- Maxima counts: an independent 0.12 bohr grid search with the page's density cut and core exclusion, then simplex refinement, found 4 (H2O), 3 distinct in the half-plane (N2), 3 (F2: midpoint and two ring points) and 6 (C2H4), as tabulated.
- Line plots: both hole-plot labels (D and ELF), and sampled points of the ELF curves in the profile and shell figures (largest difference 0.0025, at drawing resolution), agree. The dashed density curves were not checked.
- PySCF in the stated environment is 2.15.0. A grep of `page.py` for the main quoted values (BCP, expansion ratios) found no typed literals; they are formatted from the JSON outputs. This was not an exhaustive literal audit.
- `libqtaim` against own PySCF fields at new random points: max dELF 7.5e-8 or less, relative drho and dG 2.1e-7 or less. All critical points of the five molecules certified, counts as shown.
- The page's N2 orthonormality error 1.5e-8 reads 1.4e-8 from the `.wfn` now on disk (the file appears to have been rewritten by a later script run). Not blocking; regenerate numbers and files together.

## 3. Figures

- All 14 PNGs referenced. 600 random pixels in each of the ELF and Laplacian maps of the seven views: zero band mismatches.
- Sampled windows have rho above 1e-5 everywhere (smallest 1.2e-5), consistent with "none occur".
- Overlay BCPs, nuclei, ELF crosses and bond-path end points agree with the coordinates; surface traces are tangent to grad rho within chord error.
- The LiH low-ELF ring behind Li is confirmed: along rays from Li at 100 to 180 degrees from the Li-H direction ELF falls to nearly zero at 1.9 to 2.7 bohr and rises again before the window edge (only slightly at 160 and 180 degrees).

## 4. Citations

- Desmarais et al., arXiv:2405.15530v2: text fetched and read for this review. It supports the restated total-density formula and excess-kinetic reading (attributed there to Savin et al. 1992), the current term, the failure under local spin rotations and the list of added terms. No author's local copy was found by searching this repository, the sibling research-code `spec/` directories, or `~/Downloads`; the `[read]` tag may stand on the reading made for this review.
- Becke-Edgecombe, Savin et al. 1992, Silvi-Savin: bibliographic data confirmed at Crossref. Kohout-Savin (Li to Sr) and Savin et al. 1997: confirmed by web search, abstract from an index mirror for the former. Bader 1990: not rechecked.
- Primary texts of the `[record]` items were not read. The Silvi-Savin basin nomenclature and shared/closed-shell statement, and the application of the 1992 reading to Kohn-Sham orbitals, are unverified against them.
- Savin, Nesper, Wengert and Faessler (1997) is listed but never cited in the text.

## 5. Links and markup

- Linked ELF deep-dive is `passed` in `site.json` and covers H2+, HD+, H2 and Li2. The water page uses the same geometry with 6-31G*.
- All 53 MathML blocks parse with `xml.etree.ElementTree`, and the file parses when wrapped in one root element. A bare `ET.parse` of the file fails because it is a multi-root fragment, as `qa-virial.html` also is. Colours in `fill`/`stroke` are `#rrggbb` or `none`; no `!` in the raw file, no backticks in the text, no bold `mathvariant`, no forbidden substrings.
- Build: `site/assets/` is copied whole into the output, so the entry's empty `files` is correct. `../lchem/` is a `passed` page and `../questions/` a section slug. The build itself was not run.

## 6. Required edits (make in `page.py` and regenerate)

1. Entry `card`: replace "ELF basins against QTAIM atoms" with "ELF maxima against QTAIM atoms" (no basins are computed).
2. References: cite Savin et al. (1997) in section 11, e.g. after "ELF topology, introduced for bond classification by Silvi and Savin (1994)" add " and reviewed by Savin and co-workers (1997)"; or delete the reference.
3. References: after the tag legend add "Statements attributed to [record] items are from general knowledge of those works and were not verified against their primary texts."
4. Section 3: "works through that collapse and its consequences for H₂⁺, HD⁺, H₂ and Li₂" suggests Li₂ collapses. Replace with "works through that collapse for H₂⁺, HD⁺ and restricted Hartree–Fock H₂, and examines what ELF gives for Li₂".
5. Section 6, row "near 1", column "what it says": replace "D is far below the uniform-gas value: locally the kinetic density is close to that of a single orbital shape" with "D is far below the uniform-gas value: on that scale, G exceeds the single-orbital value G_W very little".
6. LiH caption: the axis minimum is not at the BCP (ELF 0.047 at z = 1.19 bohr; BCP at 1.35 bohr, ELF 0.087). Replace "and a deep minimum between them that holds the bond critical point" with "and a deep low-ELF region between them that contains the bond critical point (the lowest value on the axis lies slightly toward Li)". Add the two numbers only if the script computes them.
7. Section 13, Tails: replace "depends strongly on the basis set" with "can depend strongly on the basis set" (no basis comparison is shown).
8. Section 7: replace "No action principle selects ELF surfaces." with "The zero-flux action principle of QTAIM does not select ELF surfaces."

## 7. Optional

- Section 3: note that with several orbitals D can still vanish at isolated points (in LiH it does on the axis beyond H).
- Section 9: "The sign of the Laplacian and the size of ELF need not agree" is better as "The sign of the Laplacian does not fix the size of ELF."
- Map caption: say that core ELF maxima at the nuclei are not marked.

After edits 1 to 8, a short recheck of the changed text suffices.

## 8. Recheck (2026-12-04, same AI reviewer agent)

- Required edits 1 to 8 are present in the regenerated page and the entry card. Edit 5 reads "the single-orbital (Weizsäcker) value |∇ρ|²/8ρ" in place of "G_W": correct and accepted.
- The diff of `page.py` against `page.py.pre-review` shows only these text changes (the optional suggestions were not applied). The page still parses when wrapped in one root element and contains no `!`. Numbers and figures were not rechecked.
- Sections 4 and 6 above describe the page before these edits. **Verdict: passed.**

## Realignment (2026-12-11)

Realigned to the 1.11.0 message: the calculation supplies the fields; the action gives balance laws for every region and does not choose the regions; the selector determines the atoms (the selector postulate); the atomic properties, closure and L(Ω) among them, are reported as computed.

- **Page:** `site/articles/qa-electron-localization-function.html`, sha256 `f9278c1e2d9a1e4040ff1dca7f28127094447860ae6a5db5cb3f131de1432a37`. Before realignment, at dev-1.11.0 `56981f8`: `8aab2ad7159bbcca34213de3a3d22558ed7a9263ab837438fb7ea70cdd52b24b`.
- **Changed:** Section 7: the sentence The zero-flux action principle of QTAIM does not select ELF surfaces is replaced by the statement that the action gives balance laws for every region with a piecewise smooth boundary, including a region bounded by an ELF surface, and does not choose the region. The lede says that the basins of ELF need not coincide with the atoms in molecules and defines ELF at the points where the spin density is positive. Section 11: the first paragraph names the electron density ρ as the selector field of these nonrelativistic calculations, ∇ρ as the gradient that AIM follows, ∇ELF as a different field, and says that the selector postulate does not choose ELF. QTAIM atoms became atoms in molecules; the heading So how is it useful? became Uses of ELF; British spellings (normalisation, neighbourhood, greyed, labelled, two-centre, optimised) are American; AIM for QTAIM. After the Codex reviews: the paramagnetic current of section 13, the nearly flat LiH region, χ in the density tail, natural orbitals with their occupation numbers, the effective core potential, the units of the ELF integral over an atom, and four plain headings and phrases of sections 5, 7 and 14.
- **Not changed:** Every equation, number, figure and reference; the registered figures are byte-identical; three tables changed in wording only (a row label, integral over an atom in a molecule; the caption and a header of the table in section 11; the caption of the geometry table, optimized), and no table value changed; two cells (the units of the ELF integral over an atom, and the LiH plateau) were reworded after the Codex reviews, without a value.
- **Author checks:** `python3 tools/build_site.py --preview` reports 0 problems; the source parses as XML; the join check finds no new missing space. Against the base, the numeric tokens, the MathML blocks, and the `<svg>`, `<script>`, `<style>` and `<table>` blocks were compared on the final page: no number, displayed equation or reference changed; the numeric tokens and the 53 MathML blocks are identical, and the 18 `<svg>` blocks are identical; three of the tables differ in wording only (see Not changed). No `wall`, exclamation mark, British spelling, rhetorical question other than the opening, or `QTAIM` for the method remains in the prose.
- **Independent review:** full review done by the Wolfram AI, see the entry below
- **Status:** `review.status` in `site.json` is not changed by this entry.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 3. **Final verdict:** PASS, no blocking finding (round 3). **sha256 of the page the final round read:** `5da5f9128b491d724a02ceb7117abfe4310117533e0f30fa020d65b5f2c0ec87`.
- **Reviewer's inputs:** Final round (round 3): the prompt; the page as readable text only; the page before realignment as readable text only; the diff, readable form only; the record before and after the Realignment entry; and 11 shared files: AGENTS.md, the glossary (readable text), the surface naming, the HANDOFF Part 11 notes, the Lean files POSTULATES.md, STANDARD.md, SelectorDetermination.lean, and the readable text of the pages bg-punctured-greens, conventions, iqa-model, research-lagrangian-ga44. Not given to the reviewer: the HTML of the page and of the page before realignment (MathML source, figures and link targets), which exceeds the driver's limit of 200,000 bytes per file, so the reviewer saw the readable text only; the raw diff (also over the limit). Earlier rounds differ: round 1 had the full shared set (19 files). The other earlier rounds read the same files as the final round. The outputs of every round are kept with the review package.
- **Round 1** (page sha256 `f92942c6b7bdf59ba183b3bdac5e9aded77c4c8c321f924bde178d029c17137f`): PASS.
  1. The phrase which has no reason to vanish is colloquial. Minor. **Disposition:** Applied: the sentence now says which need not vanish.
  2. The arXiv reference of Desmarais and co-workers carries the tag [read], but the package holds no copy of the primary text. Minor. **Disposition:** Rejected: the provenance tag was set by the earlier review, which had the text; the realignment does not change it. Listed below as not checked.
  3. The angular-average test numbers of section 2 need an explicit provenance. Minor. **Disposition:** Rejected: the section is unchanged by the realignment, and the closing section How these numbers were computed gives the provenance.
  4. The sentence its basins are not atoms in molecules should use the abbreviation AIM. Minor. **Disposition:** Rejected: the site convention is to write atoms in molecules for the method; the abbreviation is used after it has been introduced.
- **Round 2** (page sha256 `4f4cd73c63964b01d3cca5ca0da39a38833c116b1961bcca07ddcbfefa3e96d1`): PASS.
  1. The bold lead ELF chooses G personifies ELF (two findings on the same sentence). Minor. **Disposition:** Applied: the lead now reads ELF uses G.
- **Round 3** (page sha256 `5da5f9128b491d724a02ceb7117abfe4310117533e0f30fa020d65b5f2c0ec87`): PASS.
  1. The arXiv reference of Desmarais and co-workers carries [read] without a copy of the text in the package (repeat of round 1). Minor. **Disposition:** Rejected for the reason given in round 1.
  2. The figure legend text appears garbled (run-together band labels such as 00.20.40.60.81). Minor. **Disposition:** Rejected: the legend is a row of separate labeled swatches in the page; the readable text supplied to the reviewer joined the labels.
  3. The rows of the table in section 6 are run together with separators. Minor. **Disposition:** Rejected: this is the same artifact of the readable text; the page has a table.
- **Not checked by the reviewer:** The reviewer reads only the text inlined into its prompt. It cannot open links or run commands, so it did not run the Lean proofs, the C library or any script, and it did not open the cited publications; it checks numbers only against data in the package, and the package holds no wavefunction or run data. Citations were taken as the page states them. For this page the reviewer recomputed the bond-critical-point table (G/ρ, D_h, χ and ELF from ρ and G) and found agreement to the printed precision. The maps, the ELF maxima, the radial quadratures and the angular-average test need wavefunction data that the package does not hold; the figures and their TeX sources were not inlined. The reviewer read the readable rendering of the page because the page itself exceeds the driver's per-file size limit. The HTML of the page was not given, so link targets, MathML markup and the figures were not checked.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items.** It is the recheck that had been put off to a later date; the maintainer decided that no review waits for another reviewer. The prompt is the page's full-review prompt reduced to the flagged items, with the proof-status rule added; the earlier record and its dispositions were not given to the reviewer.
  - **Flagged items:** (1) the bullet ELF is not a term in ℒ, in section 7 (the action and a region bounded by an ELF surface; the flux that need not vanish); (2) section 11 (the selector field and the selector postulate; ELF follows ∇ELF, a different field); (3) the lede sentence on the basins, the first paragraph of section 7 (G and K as the kinetic densities of AIM and their difference) and the bullet of section 14 on charges, energies and L(Ω) = 0.
  - **First read** (page sha256 `5da5f9128b491d724a02ceb7117abfe4310117533e0f30fa020d65b5f2c0ec87`): FAIL. Items: items 1 and 2 confirmed with changes; item 3 not confirmed.
    Read: the prompt, the page as readable text, and HTML excerpts of the flagged sections (flagged-sections.html), the diff (readable); and 9 shared files (AGENTS.md, glossary.rendered.txt, lean/POSTULATES.md, lean/STANDARD.md, lean/SelectorDetermination.lean, lean/approvals.json, lean/headlines-19-64-plain-words.md, lean/headlines-19-64.json, surface-naming.txt). The reviewer read the readable text and the HTML excerpts of the flagged sections, not the whole page as HTML.
    1. Minor, item 1: the section 7 relation should be written as an explicit regional identity with its sign and a regularity hypothesis. **Disposition:** Applied in part: the sentence now says every region with a piecewise smooth boundary, as the page on the action does. The explicit identity is not added: the page says differ by, which fixes no sign, the pointwise identity ℒ = K − G = −(1/4)∇²ρ is the displayed equation of the same section, and the realignment may not add an equation.
    2. Minor, item 2: section 11 should name the hypotheses under which basins are atoms, hedge each maximum of ρ belongs to a nucleus, and separate the selector field from the selector postulate. **Disposition:** Rejected: the sentence says what each method follows; the hypotheses of the determination theorem belong where the theorem is stated (the glossary entry Determination of the atoms); the clause about the maxima is the page's own statement about the molecules shown and is unchanged by the realignment; the sentence already names the selector field and the selector postulate separately.
    3. Blocking, item 3: the lede says its basins are not atoms in molecules, which is too strong and conflicts with the glossary. **Disposition:** Applied in part: the lede now says that its basins form a different partition of space from the atoms in molecules, which is the wording of the heading of section 11 and of the glossary. The proposed in general is not used, because it would suggest that ELF basins are sometimes the atoms.
  - **Re-run 1** (page sha256 `3091f696cd54d0bb254288b4de520b1118f10fd601405ba94547ec0bfa12f53f`): PASS. Items: items 1 to 5 confirmed (items 4 and 5 are the two sentences changed after the first read).
    Read: the prompt, the page as readable text, and HTML excerpts of the flagged sections (flagged-sections.html), the diff (readable); and 9 shared files (AGENTS.md, glossary.rendered.txt, lean/POSTULATES.md, lean/STANDARD.md, lean/SelectorDetermination.lean, lean/approvals.json, lean/headlines-19-64-plain-words.md, lean/headlines-19-64.json, surface-naming.txt). The reviewer read the readable text and the HTML excerpts of the flagged sections, not the whole page as HTML.
    No findings.
  - **Last read of the second read:** PASS on the page with sha256 `3091f696cd54d0bb254288b4de520b1118f10fd601405ba94547ec0bfa12f53f`. The page was changed once, after the first read, and the changed page was read again. The page was edited again after the Codex reviews; see the Codex entry below.
  - **Proof status:** No sentence of the page says that a statement is proved in Lean (a search for proved, proof and Lean finds none), and the flagged items make no Lean claim.
  - **Not checked by the reviewer:** it cannot open links or run commands, so it did not run the Lean proofs or any script; the derivations were re-derived by reading only. The reviewer did not see the whole page as HTML (the page is over 200,000 bytes): link targets, MathML and figures outside the four excerpts were not checked.
- **Status:** `review.status` in `site.json` is not changed by this entry.

## Full review (2026-12-11): Codex gpt-6-astra ultra

- **Rounds:** 2. **Verdict as returned:** round 1 CHANGES REQUIRED; round 2 CHANGES REQUIRED. **sha256 of the page the final round read:** `6b0e5228ef1eb2e3fe449ea9485998c7781d6bf2784a306aba9ecaa593bb4f7d`. The prose findings of round 2 were applied after it and were not read again, so the final page (sha256 `f9278c1e2d9a1e4040ff1dca7f28127094447860ae6a5db5cb3f131de1432a37`) differs from the page that round read.
- **Reviewer's inputs:** Codex (model gpt-6-astra, reasoning effort ultra) through `build/review-packages/codex_submit.sh`, in read-only mode, in a scratch copy of the package. It was given the full HTML of the page and of the page before realignment, their readable text and the diff; AGENTS.md; the glossary as text and HTML; the surface naming; the HANDOFF Part 11 notes; the Lean files (POSTULATES.md, STANDARD.md version 1.5, HEADLINES.md and the approvals register of the main checkout, SelectorDetermination.lean, and the list of headlines 19 to 64 with its plain words); and eight related pages as HTML and text; the library's LiH def2-TZVP test wavefunction (a nearby geometry); round 2 added the 14 raster maps and the current pages qa-zero-flux and qa-particles-in-g. The prompt is the full-review prompt of the page (mathematics, numbers, citations, writing rules, message fit, proof status), and round 2 words the preservation rule as the brief gives it (no number changed or added; no displayed equation, figure, table value or reference changed). No review record and no output of another reviewer was given. Codex ran its own read-only computations and consulted web records for the citations, which its reports link. The reports are kept with the review package.
- **Round 1** (page sha256 `3091f696cd54d0bb254288b4de520b1118f10fd601405ba94547ec0bfa12f53f`): CHANGES REQUIRED (2 blocking, 13 minor). The page was then edited and checked, and the preview was rebuilt with 0 problems.
  1. [blocking] AIM follows ∇ρ, the selector field: the selector field is ρ; its gradient supplies the flow. **Disposition:** Applied: in these nonrelativistic calculations the selector field is the electron density ρ, and AIM follows its gradient.
  2. [blocking] The current-density correction needs the paramagnetic current when G uses ordinary gradients; with a magnetic field the physical current does not give the claimed gauge invariance. **Disposition:** For the maintainer: real, but it rewrites a statement of section 13 and needs the text of Desmarais and co-workers, which is not in the repository. Codex cites the paper's equations.
  3. [minor] ELF at a bond critical point is not the rescaled ratio; the rescaling gives χ. **Disposition:** Applied: χ is the rescaled ratio and ELF follows from χ.
  4. [minor] Every column of the bond table follows from ρ and G, but ∇²ρ does not. **Disposition:** Applied: the columns other than ∇²ρ follow from ρ and G; the Laplacian is evaluated separately.
  5. [minor] The ELF integral over an atom has the units of a volume when finite, not no unit. **Disposition:** Applied in the cell of the comparison table: a volume when finite; not a charge or energy.
  6. [minor] ELF is undefined where the spin density vanishes; one-orbital statements need the positive-density qualification; the derivation needs smooth orbitals. **Disposition:** Applied in the lede, in the first paragraph of section 1, in step 3 and in the limits list.
  7. [minor] The lede's basins form a different partition is too categorical. **Disposition:** Applied: its basins need not coincide with the atoms in molecules.
  8. [minor] Nonnegativity of G does not give D ≥ 0; step 3 gives G ≥ G_W. **Disposition:** Applied.
  9. [minor] V in the local virial theorem is not defined on the page. **Disposition:** For the maintainer: the glossary has no definition of V to copy.
  10. [minor] Small-core effective potentials keep outer-core shells; only the replaced core orbitals are absent. **Disposition:** Applied.
  11. [minor] All results here are closed shell: the analytical examples include H and H₂⁺. **Disposition:** Applied: all numerical examples.
  12. [minor] The heading The yardstick is figurative. **Disposition:** Applied: The uniform electron gas as reference.
  13. [minor] The classic success is promotional. **Disposition:** Applied: ELF resolves atomic shell structure.
  14. [minor] Exact and simple judges difficulty. **Disposition:** Applied: the following identities hold.
  15. [minor] The phrase with the QTAIM molecular graph remains in seven SVG accessibility labels. **Disposition:** Not applied: the labels are inside registered SVG blocks, whose hashes are recorded in figures.json; editing them breaks the build. Reported for the maintainer.
- **Round 2** (page sha256 `6b0e5228ef1eb2e3fe449ea9485998c7781d6bf2784a306aba9ecaa593bb4f7d`): CHANGES REQUIRED (2 blocking, 5 minor). Findings that repeat round 1 are marked as repeats.
  1. [blocking] The current correction requires the paramagnetic particle-current density; the physical current with the vector potential does not give the gauge cancellation (repeat of round 1). **Disposition:** Applied after a direct check: for one orbital φ = a e^{iχ} the combination G − |∇ρ|²/(8ρ) − |𝐣|²/(2ρ) vanishes only with 𝐣 = a²∇χ, the paramagnetic current; the page now says so and defines it as the occupation-weighted sum of Im(φ_i*∇φ_i).
  2. [blocking] The nomenclature of valence basins compresses a topological classification into proximity to cores; the classification aid statement about maxima. **Disposition:** For the maintainer: statements of the page's section 11 and its limits; they need the analysis of ELF level surfaces that the page does not report.
  3. [minor] The LiH plateau is nearly flat, not constant. **Disposition:** Applied in the caption and in the table cell: nearly flat; this range alone does not determine a maximum's position. No number changes.
  4. [minor] In the density tail χ, not ELF, is the ratio of two vanishing quantities. **Disposition:** Applied.
  5. [minor] V in the local virial theorem is not defined (repeat of round 1). **Disposition:** For the maintainer.
  6. [minor] Natural orbitals must be used with their occupation numbers in the formula of step 4. **Disposition:** Applied.
  7. [minor] The phrase with the QTAIM molecular graph remains in seven registered SVG labels (repeat of round 1). **Disposition:** Not applied: inside registered SVG blocks (figures.json). Reported for the maintainer.
- **Not checked by the reviewer:** The exact wavefunctions of H₂O, N₂, F₂ and C₂H₄ and the Ar and Kr radial data; the 14 raster maps; the angular-average test of N₂; the ELF-maximum searches; the primary texts behind the [read] tag. Codex recomputed the bond-critical-point table (all rows consistent within rounding), wrote its own evaluator for the library's LiH test wavefunction (a nearby geometry) and reproduced the LiH bond-critical-point values and the two LiH profile figures, and checked eight citations. Round 2 still lacked the exact wavefunctions of the molecules other than a nearby LiH, the N₂ angular-average data, the extrema and surface searches, the Ar and Kr radial data and the validation records; the 14 raster maps and the SVG figures were present and checked for internal consistency.
- **Real findings left for the maintainer** (they need a changed equation, number, table, figure or reference, or a scientific revision, which the realignment may not make; the page keeps the verdict as returned): the nomenclature of valence basins and the classification-aid statement (section 11 and the limits); the definition of V in the local virial theorem; the phrase QTAIM molecular graph in seven registered SVG labels.
- **Status:** `review.status` in `site.json` is not changed by this entry.

## Focused read (2026-12-11): Codex round 3 not run (quota until 2026-12-18 22:23); focused Wolfram AI read instead

- **Reader:** Wolfram AI, gpt-5.4 through Wolfram AI Access (LLMSynthesize), by the review server; no run fell back to gpt-5-mini. Run 2026-12-11T23:35:29 (elapsed 31 s). **Verdict as returned:** PASS (1 minor finding). **sha256 of the page read:** `f9278c1e2d9a1e4040ff1dca7f28127094447860ae6a5db5cb3f131de1432a37`.
- **What was read:** the prompt (the message the page must fit, the writing rules, the proof-status rule of 2026-12-11 for release 1.11.0, seven reference points on the determination theorem, the selector field, attribution, fluxes, the action and the regions, closure and wording, and the flagged items below); the page as readable text; the readable-text diff since the version of the page before its latest round of corrections (the version that the second Codex round read, commit 4beb140); and eight shared files with no personal name, e-mail address or path (conventions excerpts, the glossary as text, the surface naming, POSTULATES.md, SelectorDetermination.lean, STANDARD.md, the list of the 17 approved statements by name and date, and the statements of the dyadic Lean module). Every file was inlined; the header of the output lists none as left out. The review record, the earlier findings and their dispositions were not given.
- **What was asked (flagged items):** the lede and section 7 (ELF is not a probability; its basins are a different partition from the atoms; the action gives balance laws for every region and does not choose it; G and K differ by one quarter of the flux of grad rho); section 11 (the selector field is rho and AIM follows its gradient; ELF follows grad ELF); section 13, the bullet on complex orbitals and currents (the paramagnetic particle-current density, the gauge-invariant curvature), and the bullets on natural orbitals and on the density tail; the LiH caption (section 8) and the LiH row of the table (section 11).
- **Confirmed by the reader:** All five items. The reader re-derived K - G = -(1/4) laplacian rho, L(Omega) = -(1/4) times the flux, and the gauge-corrected curvature with the paramagnetic current. Points R1 to R5 and R7 match.
- **Findings and dispositions:**
  1. [minor] 'charges, energies and L(Omega) = 0 belong to the zero-flux atoms of rho' is stronger than the rule that L is reported as computed; replacement 'the computed L(Omega)'. **Disposition:** Rejected: the sentence states the exact property of the zero-flux atoms of rho (L(Omega) = 0 for a basin); the as-computed rule is stated in the section 14 bullets that the reader quotes.
- **Not checked by the reviewer:** the reviewer cannot open links or run commands, so it did not run Lean or any script and did not open the cited publications; credits and reference lines were judged from the page text, the shared files and its own knowledge. The cited papers and the numerical data (for example the LiH range 0.9980 to 1.0000) were not available to it; the numbers were checked for consistency of wording only.
- **Author checks after the read:** No page change followed from this read. No sentence of the page breaks the proof-status rule (a statement is called proved in Lean only if it is one of the 17 approved statements; none of the page's sentences claims that).
- **Status:** `review.status` in `site.json` is not changed by this entry.
