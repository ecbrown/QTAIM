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
- Review: full review pending: Gemini, after 2026-12-12 20:48 CST. No reviewer has seen this realignment; no reviewer findings exist yet. The page status is unchanged.
