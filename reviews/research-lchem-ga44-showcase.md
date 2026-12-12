# Independent Review: `research-lchem-ga44-showcase` ("Ab initio QTAIM across all of ℒ_chem in G_{4+M_F,4+M_F,0|M_B,M_B}: chiral Dirac–Coulomb (P)/(M)-H₂O₂•+, H₃ conical holonomy, HOOD non-BO & ²D Witt NQR, and Pauli–Fierz cavity atoms")

- **Page:** `site/articles/research-lchem-ga44-showcase.html` (`slug: research-lchem-ga44-showcase`, section: `research`)
- **Independent Reviewer:** `f2578b93-c74f-41e4-b6d2-9d7199852fe7` (`Triple-Stack and Jensen GTO Reviewer`)
- **Verdict:** **passed** (Pass 1 identified 4 items—adiabatic `project_init_guess` seeding for `HOOD` `CASSCF(6e,6o)/cc-pVDZ`, exact `+2 Im(ψ_L† ψ_S)` sign alignment with `qtaim_dirac_polar_mth`, `Appel` / `0118` in Ruggenthaler et al. 2018, and `site.json` title / footer subscript sync; all 4 remediated and confirmed **`PASS`** with `0` remaining defects in Pass 2)

## 1. Full-`ℒ_chem` Ab Initio Sectors, XML/SVG, & Guardrails Verified
1. **Four-Component Dirac–Coulomb Chirality (`4c-DHF/6-31G` `(P)/(M)-H₂O₂•+` & Neutral `H₂O₂`):** Verified `(𝒫, 𝒯)`-odd selection rules, Kramers cancellation vs positive relativistic core excess `Δ_rel(O) = +3.982327×10⁻³ e⁻` on neutral `(P)-H₂O₂`, `C_{2x}`-polarized `+Σ_x` constructive `O₁ = O₂` equality (`8.1116531112`), `3×3` BCP Hessian blindness (`2.4×10⁻¹⁵`), exact opposite-sign `Ω_ps` (`∓1.92737354×10⁻⁵`) and self-generated `Π_EM^self` (`±0.0087527970 a.u.`, zero external field), and `qtaim_dirac_polar_mth` parity (`gamma_err = 0.0`, `sigma_err = 0.0`, `omega_err = 3.5×10⁻¹⁸`).
2. **Double-Cover Holonomy, Conformal Ions, Witt NQR, Non-BO Recoil, Cavity QED, & `𝕋³` Solids:** Verified `Full-CI/6-31G*` `H₃` conical holonomy `−1.000000000000000` (`‖ΔH‖ = 0.00`), `C₂` `CASSCF(6e,6o)/cc-pVDZ` conformal ion norm `⟨D_O²⟩_0 = −1.619855179468` (origin-shift error `≤ 8.9×10⁻¹⁶`), bosonic `²D` Witt NQR `+349.25 kHz` (`¹H/³T = 0.00 kHz`), adiabatically seeded `HOOD` non-BO recoil `ΔQ(D − H) = +0.001195 e⁻`, Pauli–Fierz cavity DSE (`+3523.04 μHa` on O, `+562.26 μHa` on H), `Rock-Salt LiH` / `BCC Li` `𝕋³` Bloch topology (`χ = 0`, WS flux `< 10⁻¹⁴`), and zero-ODE Gauss–Maxwell 2D surface-flux reduction on `H₂O`.
3. **Citations, XML, SVG, & Guardrails:** Verified all 14 bibliographic references with `[read]`/`[abstract]`/`[record]` tags, `334/334` `<math>` blocks + `1/1` `<svg>` block (`0` XML errors, explicit hex colors), and `0` guardrail violations.

2026-12-04, typographic change only: the geometric algebra is now written 𝒢 (U+1D4A2) to distinguish it from the kinetic energy G; no mathematics, numbers, citations or verdicts changed.


## 2026-12-07 audit correction (source correction; not a pass)

The H₂O₂, CASSCF/isotope, frozen-cation, cavity, water-surface, and periodic material claims are withdrawn or scoped as model-density examples; the conformal norm is identified with minus the squared dipole, and the remaining H₃ loop is labeled as one fixed-basis calculation. This correction does not independently validate the retained calculation; the page remains in review.

## Realignment (2026-12-11)

- **Status:** full review pending: Gemini, after 2026-12-12 20:48 CST. The realignment was made by Claude (Sonnet 5.5) and has had no independent review. The page status in `site.json` is left for the coordinator to set at the merge.
- **Page:** `site/articles/research-lchem-ga44-showcase.html`, sha256 `a9acba368becb2c27c6bd35b08f07a1c3c3d38720541f560bebe6e355edcb516`. Before the realignment (commit `56981f8`): `6f71c5ca5b8327d796be26040419c6d691c9d83557d2d1835c9e0685dd7f8ec2`.
- **Class:** framing, because the opening is rewritten as one neutral question that places the page in the argument (the calculation supplies the fields; the action gives balance laws for every region; a selector, the selector postulate, chooses the atoms; the atomic properties follow). It is therefore not eligible for the quick diff check.
- **Changes:**
  - Opening: one neutral question (which exploratory examples of atoms in molecules across the chemical Lagrangian remain after review), then one sentence: the calculation supplies the fields and the atoms come from a selector (the selector postulate). The retained calculation is described as `the holonomy of the even rotor around a closed loop of nuclear geometries`, which is what section 3 computes. The withdrawal sentences are unchanged.
  - Terms: QTAIM became AIM (title, description, heading, opening, footer).
  - Contents entries for sections 2, 4 and 5 now match the headings. They had announced withdrawn results as if they were sections of results (`Four-component Dirac-Coulomb chirality without external probes ...`, `Withdrawn CASSCF and model results ...`).
- **Numbers:** Five digits `2` of formula subscripts in two contents labels are gone (the new labels are the headings' plain text); no value changed. (Method: the numeric tokens of the visible text, including formulas and figure text, of the base page and the new page were compared.)
- **Self-checks:** Preview build (`python3 tools/build_site.py --preview`) reports 0 problems; the source parses as XML (the build checks it and its list of forbidden terms). No raw backtick or mathvariant added, no exclamation mark added, every contents anchor resolves, and every link into the glossary (`#selector`, `#determination`) resolves. American spelling: none of the usual British forms left (`labelled`, `centre`, `towards`, `normalisation`). The visible text was read word by word against the base commit.
- **Independent review before the pause:** none was run for this page.
- **For the reviewer:**
  - The description of the retained calculation in the opening (check against section 3).
