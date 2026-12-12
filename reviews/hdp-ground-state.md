# Independent review of the HD⁺ ground-state comparison

**Verdict: passed for the stationary nonrelativistic ground-state energy and pair moments.**

## Hamiltonian and independent basis

Two nuclear charges of +1 and one electron charge of −1 give the repulsive
H–D Coulomb term and two attractive electron–nucleus terms written on the
page. The relative-coordinate kinetic energy retains both nuclear masses
after center-of-mass translation is removed. The compared states are the
rotationless vibrational ground state. The published ECG calculation uses
the deuteron as the reference particle and reports a 1000-term ground-state
expansion. Its CODATA 2002 masses are printed in the article. The independent
perimetric solve uses the same masses and re-solves the coefficients in the
production basis of dimension 7115. It retains the original nonlinear scales.

For internal distances, choose
`x = r_HD + r_eH − r_eD`, `y = r_HD + r_eD − r_eH`, and
`z = r_eH + r_eD − r_HD`. The triangle inequalities give the three
nonnegative coordinates. Inverting gives `r_HD = (x+y)/2`,
`r_eH = (x+z)/2`, `r_eD = (y+z)/2`. Thus the electron–proton and
electron–deuteron columns in Table I correspond to `eH` and `eD`,
respectively, and the deuteron–proton column corresponds to `HD`.

For an operator depending on a pair distance, contract its quadrature
matrix with the same coefficient vector on both sides and divide by
the overlap contraction. This leaves the moment invariant under rescaling
the stored state. The matched-mass overlap norm in the computed report is
0.9999999999999982. The recorded 44-to-56-node moment change for the
archived state is at most 4.44×10⁻¹⁵ in atomic units.

## Numbers and provenance

- Recomputed the rounded display from the matched-mass report. With pairs
  ordered HD, eD, eH, the means round to 2.055, 1.688, 1.688 bohr and the
  mean squares to 4.268, 3.534, 3.537 bohr². The six values agree with the
  printed Table I row. Subtracting the unrounded electron pair squares
  gives +0.002720330588714 bohr².
- The matched perimetric energy is −0.5978979686053171 hartree. The printed
  ECG entry labelled “this work” is −0.5978979685 hartree. The signed
  difference is −1.053170883835719×10⁻¹⁰ hartree. The article reports its
  magnitude and explicitly states the ECG precision. Table I’s adjacent
  −0.5978979686 entry cites an earlier calculation.
- The archived CODATA 2018 vector has SHA-256
  `f22b6a1e6022a4f71fd52e55b8008d240b747ad844c2713054cb9540ccd9408a`
  and was verified against its RFwB manifest at base commit
  `d2fd1bbd8b8a459cd44ed0c42702e712f3af9254`. The independent audit also
  verified the manifest hashes of the basis code and electronic grid input.
  The mass-match comparison program is `hdp_perimetric_ecg_reference.py`,
  SHA-256 `8d8aaf6e96cca78090e92f1c1cab8f3a7a5e0c809cf5a7f1990f280eea34b417`.
  The complete computed JSON distributed beside the article has SHA-256
  `79ed68d74c6e4517247d2d342e0f5669c558a65b17620116745f8828ac3ca566`.

## Sources and evidence boundary

- The ground-state row is in Table I on page 3 of *Charge asymmetry in HD⁺*,
  J. Chem. Phys. 122, 041102 (2005). The author-hosted scan gives the table,
  mass convention, and variational basis. [Primary paper](https://sergiybubin.org/docs/publications/bubin_jcp_122_041102_2005.pdf#page=3)
- Bubin, Formanek, and Adamowicz describe all-particle ECGs for molecular
  rotationless states. The article cites this as a basis strategy for larger
  particle counts. [Primary method paper](https://doi.org/10.1016/j.cplett.2016.01.056)
- This comparison validates the stated ground-state observables. Density
  derivatives, interatomic-surface topology, and driven current and stress
  require their own checks.

## Full review (2026-12-12): Wolfram AI gpt-5.4

- **Reader and text:** Wolfram AI, gpt-5.4 (review server), 2026-12-12; readable text sha256 `7aa411bae8e6691549ba25ec0a864d3f661785da978cc1512b9545bf18d4030d`; page source sha256 `e20972b78823a691cb76c9d0b727612115e3956aa6f77559a423a0ed204758aa`. The package held the page text, DATA-hdp-perimetric-ecg.json, the glossary, the rules and the register (no source or Lean files); no earlier review. The independent review above names no reader, model, date or page hash; this entry gives them for the current page, which was byte-identical to the file committed with that review until the one word-order change below.
- **Verdict as returned:** CHANGES REQUIRED (2 findings, both marked blocking). **Re-derived:** the matched-mass comparison from the JSON: the perimetric energy, the printed ECG energy, their difference, the pair means and mean squares, the electron-H minus electron-D mean-square difference, the quadrature statement; and the statements on the role of the action, the selector, the frame and the boundary requirements against the register and glossary. **Numbers:** every value on the page agrees with the data file (energies, the difference 1.05e-10, the six pair moments perimetric and ECG, 0.00272033059); the statement that the inverse moments and the quadrature comparison are saved matches the stored data (change between the two orders 4.44e-15); not traceable in the data: the center-of-mass removal, the basis descriptions of the two methods, "finite variational bases". **Citations:** the JSON names the DOI, Table I, v = 0 and the published values of the first paper; the second link (DOI of the all-particle ECG paper) could not be checked, no source text. **Not checked:** links, figures, bibliographic metadata, the content of both papers.
- **Findings and dispositions:** 1. [blocking] "A body-relative AIM basin" is not a fixed site term (proposed: "An AIM basin for a body-relative analysis"). Applied verbatim; word order only (the sentence already used "AIM" and "interatomic surface", the terms RULES.md fixes, which has no rule against "body-relative"). | 2. [blocking] "The mass-weighted all-particle density requires a declared spatial frame" is too general (proposed: "A body-relative use of a mass-weighted all-particle density needs a declared spatial frame"). Rejected: after the center-of-mass motion is removed (first section of the page) the state does not place the molecule in space, so any density in space needs a declared frame; the project's handoff says the same (laboratory-frame one-body marginals are uniform for a total-momentum eigenstate); the glossary and register statements on frames concern the selector J0, which the sentence does not mention, and Gamma_MC is a different field; the replacement narrows the claim to one use.
- **Numbers (agent's check, scripted):** every numeric token of the page text with two or more decimals traces to the data file at the printed precision (the three tokens not traced are DOI strings).
- **Focused read** (gpt-5.4, readable text sha256 `7587d4a0e6630d804f914d46dbe7398b4fe20a7c36c0bb3f75239690ddd789db`; page source sha256 `11667f99cbb879777eb7960dd188ce6bee5f454a41850267bcd514b80e6d2155`): PASS, no finding. Item 1 found correct (a word-order change that does not alter scope); the rejection confirmed (its line "R1: does not hold" says that the finding does not hold: the sentence is supported by the page's own setup, and nothing in the register or glossary limits the frame statement to J0).
- **Status:** passed (the last read of the current text has no blocking finding). The verdict of the independent review above covers the ground-state energy and pair moments only, as before.
