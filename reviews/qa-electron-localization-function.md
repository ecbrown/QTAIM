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
