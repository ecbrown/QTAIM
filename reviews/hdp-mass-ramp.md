# Independent review: `hdp-mass-ramp`

- **Page:** `site/articles/hdp-mass-ramp.html` (`slug: hdp-mass-ramp`)
- **Data source:** RFwB fixed-R=2 H₂⁺/HD⁺ three-body workflow, `rfwb.hdp_mass_ramp_r2.v2`
- **RFwB base commit:** `6af34200dfaa6936dffb8ed5455177475dc04369`
- **Reviewed workflow SHA-256:** `957aebec53c10d26eb2b482857d34fcee28bcd46f9e831d665bd3f3b20f67014`
- **Verdict:** **passed** for the stated fixed-R conditional-electron-density result and its dual-notation explanation.

## 1. Mathematics and scope re-derived

1. At matched fixed nuclear coordinates, the BO electronic Hamiltonian depends on the two nuclear charges and positions. H₂⁺ and HD⁺ both have charges +1 and the same R, so the electronic eigenproblem and inversion-symmetric reference density coincide. The nuclear repulsion is a coordinate-independent constant for this electronic eigenproblem.
2. The finite-mass path changes the nuclear kinetic coefficients by scaling the physical masses as M_A(λ)=M_A/λ. At λ=0 the study uses the shared clamped BO limit; at λ=1 it uses CODATA 2018 proton/deuteron masses. The resulting HD⁺ kinetic operator is not invariant under midpoint inversion, while H₂⁺ retains identical-proton inversion symmetry. H and D are distinguishable; the page does not describe HD⁺ as an identical-particle exchange sector.
3. The field analyzed is the normalized electron density conditioned on R=2 bohr in the geometric-midpoint body frame. It is not a vibrational average and it is not the all-particle MC-QTAIM Γ field.
4. The Cartesian zero-flux condition ∇ρ·n=0 is exactly the scalar part of the GA product ∇ρ n = ∇ρ·n + ∇ρ∧n. The dyadic tangent projector I−n⊗n leaves ∇ρ unchanged on the zero-flux surface. The page correctly presents these as two representations of the same field and surface.
5. The HD⁺ reference-plane and moving-IAS terms are kept distinct from the directly integrated population difference. The displayed direct-minus-split residual is signed correctly, and no population closure is imposed.
6. The MC-QTAIM expression is presented as a future field built from species one-particle marginals. The page correctly says the current conditional electron density cannot replace the electron marginal in Γ and separately names the H₂⁺ epp and HD⁺ eHD 3-RDMs.

## 2. Numbers checked against the generated records

The final data contain 46 solved records: two λ=0 references and 44 physical-mass/basis solves. There are 22 low/high-basis comparisons, one for each isotope and each of the 11 nonzero λ values. The recorded parallel settings are 22 workers and one BLAS thread per worker; elapsed time is 36.7 s.

I independently selected the smaller basis at each system/λ and reconstructed the basin difference from N_right−N_H, then checked raw closure from N_H+N_right−1. The physical-mass HD⁺ values are:

- N_D−N_H = +6.814425650×10⁻⁴ e.
- z_BCP = −4.131127374×10⁻⁴ bohr.
- Fixed-midplane density contribution = +2.969483375×10⁻⁴ e.
- Moving-IAS contribution = +3.846830172×10⁻⁴ e.
- Direct-minus-split = −1.887897256×10⁻⁷ e.
- Raw population closure = −1.989849674×10⁻⁶ e.
- Raw IAS surface-flux L residual = −7.744353082×10⁻⁸.

The H₂⁺ path remains symmetric to roundoff: the largest absolute basin difference is 1.11×10⁻¹⁶ e and all sampled BCP coordinates remain zero. Reconstructing the 22 basis comparisons from the raw low/high records gives maximum absolute changes 7.476477970×10⁻⁸ e in basin difference, 2.208441406×10⁻⁸ bohr in BCP position, and 1.828153369×10⁻⁶ e bohr⁻³ in BCP density. The largest included density-map relative L2 difference is 1.513313887×10⁻⁵. These are finite-basis differences, not rigorous error estimates.

The fixed-R slice marginal used to normalize the conditional electron density converges by less than 4×10⁻¹⁵ relative between quadrature orders 32 and 64 at the endpoint. The DBOC-only control gives 2.591385616×10⁻⁴ Ha for H₂⁺ and 1.943860865×10⁻⁴ Ha for HD⁺, while the frozen orbital QTAIM observables remain unchanged.

The raw basin-volume L values are not promoted. The report retains the cusp-related disagreement between generic Hessian volume integration and the independent surface-flux form, and makes no physical L_BO + L_mass claim.

The seven plotted PNGs, three CSV files, and provenance JSON staged under `site/assets/hdp-mass-ramp/` match their generated outputs. The full multi-megabyte meridian arrays are excluded from the site assets, as stated on the page.

## 3. Citation review

- Bader’s book record is linked to Oxford University Press and supports the orthodox zero-flux QTAIM framing.
- Bubin, Bednarz, and Adamowicz, J. Chem. Phys. 122, 041102 (2005), DOI 10.1063/1.1850905, is correctly identified as a primary non-BO HD⁺ charge-asymmetry reference. It is not cited as a source for the new fixed-R numerical values.
- Goli and Shahbazian, Phys. Chem. Chem. Phys. 17, 245–255 (2015), DOI 10.1039/C4CP03722G, supports the mass-weighted MC-QTAIM Γ context.
- The NIST CODATA 2018 publication is linked for the isotope mass values used by this run.

## 4. Markup, build, and publication scope

- `xml.etree.ElementTree` parses the article fragment when wrapped in a root element. The source has zero exclamation marks, zero `mathvariant="bold"`, and zero raw backticks.
- `tools/build_site.py --preview --rfwb /home/ecbrown/src/rfwb` built 56 pages with zero problems. All seven image references and four downloads resolve in the preview.
- This review passes the one QTAIM article, which is built to both configured mirrors. It does not certify a separate dyadic website or a general Γ/3-RDM implementation.

2026-12-04, typographic change only: the geometric algebra is now written 𝒢 (U+1D4A2) to distinguish it from the kinetic energy G; no mathematics, numbers, citations or verdicts changed.

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0 (the calculation; the action and its balance laws; the selector and the atoms; the atomic properties). Content or framing changed: The paragraph on the Cartesian description now says that AIM starts from the scalar field ρ(r), here the electron density, the nonrelativistic limit of the selector J⁰ = ψ†ψ, and its gradient; that the atoms are the basins of that gradient flow, each bounded by an interatomic surface; and that the zero-flux condition on that surface is the scalar contraction. "QTAIM" became "AIM" for the method in the title, headings, captions and text ("MC-QTAIM" and the cited title keep their published names). "as requested" was removed.

- Page file: `site/articles/hdp-mass-ramp.html`, sha256 `e752d5abeefcf942fd69e627a448cbccdc4274074d7d00c029abeb631588b55f`.
- Self-checks (2026-12-11): the preview build reports 0 problems, including the XML parse of the article; the only number-like token added to the text is the superscript index of J⁰, and none changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Kept as published names: "MC-QTAIM" (the multicomponent method of Goli and Shahbazian) in the text, and the title of the cited work.
- Review: full review by the Wolfram AI (below). The page status is unchanged.

### Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

Rounds: 1. Final verdict: PASS (round 1), no blocking finding; DATA: all data available. The final round read `PAGE-new-built.html` (the page as built from `site/articles/hdp-mass-ramp.html`), sha256 `342136e35e4d6a8a24c342cfdd7ba3fd1fa36f45a4be2cb891ec8a09cb590146`, and `PAGE-TEXT-new.txt` (its visible text after the scripts ran), sha256 `d2ce77a5099aae483e1acfe6746222c01204fc04d1ad8911a94676cf8732d772`. The page was not edited after the review. The package inlined the page, the diffs, the three data files and the provenance file (data/), the number map, the glossary, the postulates, and a note with the two energies that the published data files lack (see the fourth finding). The realignment added no equation (the changed paragraph restates that the zero-flux condition on the interatomic surface is the scalar contraction g·n = 0) and changed no derivation, so no Gemini recheck is needed.

Findings and dispositions:
1. Round 1, minor: "An oriented area element may also be written dA = I n̂ dA" uses dA on both sides. The notation is ambiguous (the left side is the oriented element, the right side its scalar magnitude), but the sentence is unchanged by the realignment and changing a symbol changes the page's mathematics. Not applied; reported to the coordinator for the next content review.
2. Round 1, minor: "BCP" is not expanded at its first use (the subscript of z_BCP in the first equation of section 2). Rejected: the abbreviation is standard and in the glossary, and the captions of the figures that follow, in the same section, spell out "bond critical point"; the text is unchanged by the realignment.
3. Round 1, minor: print the exact residual (−1.887897256×10⁻⁷ e) beside the rounded −1.888×10⁻⁷ e. Rejected: it would add a number, which the realignment may not do; the printed value is the correctly rounded difference of the direct integration and the two contributions (checked by the reviewer and here: 6.814425650×10⁻⁴ − 6.816313…×10⁻⁴ from the CSV).
4. Round 1, minor: the two DBOC energies (2.591385616×10⁻⁴ Ha for H₂⁺, 1.943860865×10⁻⁴ Ha for HD⁺) show as "no match" in the number map. Not a defect of the page. They are not in the published data files; they come from the research output (build/papers/lchem-status/status.json of the research code, cells mass|h2p and mass|hdp, clamped R = 2 bohr, analytic DBOC C_ad(R)/(2μ₁₂): 0.0002591385616387797 and 0.00019438608652393632 hartree). The package carried them in data/research-output-DBOC.txt, and the reviewer matched both. Their provenance is therefore recorded here.
5. Round 1, minor: the same notation point as the first, in the following sentence. Same disposition.

What the reviewer could not check: The DOIs and the bibliographic details of the cited works, which the reviewer cannot resolve; the running page (a static article, no scripts); and the quadrature orders (32 to 64) of the slice-marginal check, which are not recorded in the published data files (the script that made the files, hdp_mass_ramp_r2.py, is not in the research checkout). The reviewer matched "less than 4×10⁻¹⁵" to the column R_slice_marginal_density_relative_change of mass_ramp.csv; the four endpoint rows (λ = 1) read 2.99, 3.15, 3.38 and 3.54 ×10⁻¹⁵, and the largest value in the file is 4.06×10⁻¹⁵ (HD⁺, λ = 0.7), so the page's bound holds at the endpoint only.
