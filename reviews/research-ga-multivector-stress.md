# Review record: "What does full multivector 𝒢_chem resolve beyond 3×3 dyadics on relativistic open atoms, and what remains a surface selector choice?" (`research-ga-multivector-stress`)

- **Date:** 6 December 2026
- **Page:** `site/articles/research-ga-multivector-stress.html` (`70,523` bytes, `sha256: de68fe9a4909e53461be3f1d5ba78f315da4550fab29bae52bddfd48f29bd3e0`)
- **Verification suite:** `/home/ecbrown/.cache/qtaim-180/ga-multivector-stress-page/check_multivector_stress.wls` (`results/multivector_stress.json`: **`62 / 62` checks passed, `0` failed, `0` Wolfram kernel messages**, CODATA 2018 `c = 137.035999084` a.u.)
- **Generator:** `/home/ecbrown/.cache/qtaim-180/ga-multivector-stress-page/page.py` (`html_helpers.py`, `svg_diagrams.py`, `page_sections_a.py`, `page_sections_b.py` — byte-for-byte deterministic across repeated executions)
- **Status:** **passed**

---

## 1. Two-Pass Independent Review & Remediations Applied

### A. First Independent Read-Only Mathematical & Numerical Audit
1. **`R1` — Moving-surface second-variation radial domain & spherical mean curvature (`part_a_checks.wl`, `check_multivector_stress.wls`):**
   - Restricted radial integration strictly to the open basin interior (`[Max[1/100, r_A - 1], r_A]` and `[2, r_0]`), included spherical mean curvature (`m + 2/r_A` and `m + 2/r_0`), and added 4th-order `FindRoot` moving-boundary finite-difference cross-checks **`A4c_dir`** (`|diff| = 1.46e-25`, `-1.218e5` vs `+9.554e4` a.u.) and **`A5a_dir`** (`|diff| = 1.34e-25`, `-4.973` vs `+4.426` Ha).
2. **`R2` — Direct equatorial Surface M root check (`part_a_checks.wl`):**
   - Added **`A2c_eq`** solving `D[|psi ~psi|(r, Pi/2), r] == 0` directly via `findRootPrecA` at `Z = 1, 40, 80` (`|diff| = 0` to 66+ digits).
3. **`R3` — Explicit Witt-pair Clifford Fock contraction & full-sphere null collapse (`part_a_checks.wl`, `page_sections_a.py`):**
   - Added **`A3_fock`** constructing the 16-blade neutral Clifford algebra `𝒢_{2,2,0} ⊂ 𝒢_AIM`, nilpotent Witt ladder operators `{a_p, a_q^dag} = delta_{pq}`, vacuum idempotent `Omega_vac`, and two-fermion state `Psi_2 = a_1^dag a_2^dag Omega_vac`, proving `<~Psi_2 O_hat Psi_2>_0 == O_++ + O_--` across all 16 blades; added **`A3_sphere`** proving `Omega_S(2p_{1/2}^2) == 0` and `Omega_P(2p_{1/2}^2) == 0` symbolically for all `(theta, phi)` at `r = r_inv`.
4. **`R4` — State & table consistency in `A3.GFT2` (`part_a_gft.wl`, `page_sections_a.py`, `svg_diagrams.py`):**
   - Evaluated `A3.GFT2` consistently on `fast2CAx`, exported both `norm_closed_n_dot_M` / `norm_closed_n_wedge_M` (Table 1 Row 3: `5.5400`, `3.1313`) and `norm_S_AB_n_dot_M` / `norm_S_AB_n_wedge_M` (Figure 1 left panel: `1.2985`, `4.6596`), and documented that Blade 1 (`Grade 0`, `-(1/c) oint j.n dS == 0`) vanishes by stationary continuity while all 15 remaining blades are non-zero (`16/16` blades verified to `2.05e-39`).
5. **`R5` — Non-planar 3D Stokes rim spin current (`part_b_stress.wl`, `page_sections_b.py`, `svg_diagrams.py`):**
   - Evaluated the non-planar off-axis curved surface cut `D_off` (`z = z_{IAS}(rho)`) on both `fast2CTilt` (all 3 spatial components strictly non-zero: `(+0.004668, -0.002892, +0.000060)` a.u., 3D rim residual `2.13e-51` a.u., **`B2c–B2d`**) and axisymmetric `fast2CAx` (`(+0.006580, -0.009870, +0.000000)` a.u., residual `2.01e-51` a.u.).
6. **`R6` — Dynamic digit claims & boost vector formatting (`html_helpers.py`, `page_sections_a.py`, `page_sections_b.py`, `svg_diagrams.py`):**
   - Computed every digit-precision claim (`33`, `38`, `50`, `41`) and rational vector dynamically from `results/multivector_stress.json` (`0` hardcoded study literals verified by Python AST scan).
7. **`R7` — Grade-2 bivector symbol & `c`-free number-density units (`page_sections_a.py`):**
   - Named the spatial Grade-2 bivector `S_biv = (c/2) ~psi Sigma^{ij} psi` and stated `J/c = (J^0, j/c)` in `bohr^-3` explicitly.
8. **`R8` — CODATA 2018 & bibliographic provenance tags (`page_sections_b.py`):**
   - Cited `CODATA 2018`, restored Tetrode's exact German title `"Der Impuls-Energiesatz in der Diracschen Quantentheorie des Elektrons"`, and restricted `[read]` strictly to primary texts verified on disk (`Doran and Lasenby 2003`, `Bader 1990`), `[secondhand]` to `Cioslowski and Karwowski 2001`, and `[record]` to the remaining 11 DOI/bibliographic records.

### B. Second Independent Technical Audit
1. **`C1` — Punctured-domain Helmholtz–Dirac benchmark phrasing (`page_sections_a.py`, `page_sections_b.py`):** Replaced `"normalizable ... eigenstates"` on the two-centre modified-Helmholtz spinor (`e^{-kappa r}/r`) with exact punctured-domain (`R^3 \ {R_A, R_B}`) free-Dirac spinor wording integrated over bounded valence caps `Omega_cap` away from the point sources.
2. **`C2–C3` — `fast2CAx` consistency & `16/16` blade explanation (`part_a_gft.wl`, `page_sections_a.py`):** Unified `A3.GFT2` on `fast2CAx` and documented Grade-0 stationary current conservation (`div j = 0`).
3. **`C4` — `J_G = -L_G` sign convention & compactly supported held-surface Dirac packets (`check_multivector_stress.wls`, `page_sections_a.py`):** Stated `J_G = -L_G` explicitly (`delta^2 J_G >= 0` `<=>` `delta^2 L_G <= 0`) and verified both held-surface Dirac signs (`+119.2` vs `-0.4999` a.u., **`A5b`**) on radial packets compactly supported strictly inside `[1/2, 3/2] subset [0, r_A]`.
4. **`C5` — Accurate surface-cut description on tilted spinor (`part_b_stress.wl`, `page_sections_b.py`, `svg_diagrams.py`):** Described `D_off` on `fast2CTilt` accurately as a non-planar curved surface cut `z = z_{IAS}(rho)` rather than claiming `z_{IAS}` is the zero-flux surface of the tilted spinor.
5. **`C6` — Explicit `T_F^(-1)` surface-transport check (`check_multivector_stress.wls`, `page_sections_a.py`):** Added **`A5d`** verifying `dz_sad/dlambda = -(d_lambda F_z)/T_F` against 4th-order `FindRoot` saddle shifts on Surface A (`1.06e-34` rel. err.) and Surface M (`7.85e-35` rel. err.).
6. **`C7` — Provenance & CODATA alignment (`page_sections_b.py`):** Applied alongside `R8`.

---

## 2. Final Re-Verification Sign-Off
- Independent re-audit of all `.wl`/`.wls` modules, Python generators, `results/multivector_stress.json`, and `site/articles/research-ga-multivector-stress.html` confirmed **zero remaining defects** across mathematical identities, 30+-digit numerical parity, strict `xml.etree.ElementTree` XML/MathML (`256` `<math>` blocks, `2` `<svg>` blocks, exact child arity, `0` bare `<mi>𝒢</mi>`), `tools/build_site.py` compatibility, bibliographic provenance tags, and terminology guardrails (`0` `"wall"` occurrences).


---

## Realignment (2026-12-11)

- **Scope:** the page is realigned to the 1.11.0 message (the calculation supplies the fields; the action gives balance laws for every region and does not choose the regions; the selector postulate takes J⁰ in the rest frame of the nuclei; the atomic properties are reported as computed). Every lettered surface type is named, the surfaces are listed best first with the meaning of "best" stated, and the page now says that a grade of nM must still be chosen by the selector.
- **Classification:** content and framing (the page gains a definitions paragraph, a sentence on the two splits of the algebra, a closing paragraph after the no-go callout, and a caption sentence; the figure labels change; the opening's verb "rescuing" becomes "repairing").
- **Baseline:** `sha256: 68f72ec83d355dd5e16cc40d5be2dafcb9668805606b967e5136294e925f11c9` (the page at commit 56981f8).
- **New page:** `site/articles/research-ga-multivector-stress.html`, `sha256: a9948911c0a90f57f36f2f596969b29ae22c1f0b45d9b3f4e73b2280bef80aa2`.
- **Review:** the full reviews of this realignment are recorded in the sections "Full review (2026-12-11)" that follow it, when there are any. The status in `site.json` is for the coordinator to set at merge.
- **Author's checks (not independent):** the page parses under `xml.etree.ElementTree`; `python3 tools/build_site.py --preview` reports 0 problems; a comparison of the numeric tokens of the visible text, SVG text included, with code-like names masked, finds none removed and, as added, only the subscript 0 of 𝒢₀, "Grade-1", and the indices and the factor c/2 of the dictionary sentences (γ⁵ = iγ⁰γ¹γ²γ³, I₄, ψγ₃ψ̃, Σ^{0k}); the join check for words glued to inline tags or to following words found 0 joins; the permuted table of section 2 was compared cell by cell with the old table, so that the qualifier "(eq.)" (equatorial root of the modulus surface) stays with the modulus-surface value; no `Surface [A-Z]`, `Win`, `QTAIM` or "centre" remains. The page has no Pauli surface, so the coordinator's note on the Pauli and Gordon surfaces needs no change here. A second comparison, on the text nodes with all tags removed (so that numerals inside MathML are included), gives the same result.

### Codes and their names

| Old code | New name | What the old code denoted on this page | Symbol subscript kept |
|---|---|---|---|
| Surface A | the J⁰ surface | zero flux of ∇J⁰, J⁰ = u_mol·J/c (Grade-1 nuclear-frame density slope); also the equatorial plane z = 0 of the one-center state and the half-basin it bounds | A (z_A, r_A, Ω_A) |
| Surface M | the modulus surface | zero flux of ∇\|ψψ̃\| = ∇\|J\|/c (Grade 0 ⊕ 4 invariant slope) | M |
| Surface S | the scalar-density surface | zero flux of ∇Ω_S, Ω_S = ψ̄ψ (Grade-0 scalar slope) | S |
| Surface C | the Gordon surface | zero flux of the Gordon polarization P (Grade-2 Gordon flux) | C |

Order on the page, best first: the J⁰ surface, the modulus surface, the scalar-density surface, the Gordon surface. "Best" means fewest defects found on the page (core sign inversion, null ring, Frobenius twist), and the one-electron surfaces page ranks the same surfaces by the criteria they meet.

### Other changes

- "Win 1" to "Win 3" become "Result 1" to "Result 3"; "blunt" and "sharp" are dropped; "rescue" becomes "repair" and "cure" becomes "remove".
- "QTAIM" becomes "AIM" (title suffix, footer, "Throughout this project", "AIM stability", "AIM domains"). "centre" becomes "center" throughout, SVG labels and description included.
- The table in section 2 lists its columns best first (modulus surface before scalar-density surface); the qualifier "(eq.)" stays with the modulus-surface value, which is the equatorial root and equals the scalar-density root (the one-electron surfaces page writes Zr_S = Zr_M,eq); the enumeration of the four surfaces in section 2 runs best first.- Figure 1 labels "Surface C (0.115254)" and "A (0.123441) / S (0.123442)" become "z_C 0.115254" and "z_A 0.123441 / z_S 0.123442", defined in the caption.
- The half-basin and equatorial-plane uses of "Surface A" become "the half-basin bounded by the J⁰ surface" and "the equatorial plane of its exact J⁰ surface".

### Added text, for the reviewer to check

1. A sentence that the page splits the algebra by generators (the Fock algebra filed under 𝒢_AIM) whereas the glossary splits by role, and that the combination in the glossary's sense is a research proposal.
2. A paragraph defining the four names, the best-first criterion and the subscripts.
3. A closing paragraph after the no-go callout: a grade of nM must still be chosen, the selector does the choosing, the selector postulate takes J⁰, and the other surfaces are candidates.
4. The Figure 1 caption names z_A, z_S and z_C.
5. The sentences on the dictionary between the column spinor and the multivector at the head of section 1 (added after the full review, at the coordinator's request of 2026-12-11 to settle the sign of the spatial vectors). They state the correspondence that the page's own checks use (`part_a_checks.wl`, checks A1a to A1c, which assert that the Dirac matrix γ^μ acting on the column is γ^μψγ₀ for the contravariant vector γ^μ of the algebra, that the components of ψγ₀ψ̃ and ψγ₃ψ̃ equal ψ̄γ^μψ and ψ̄γ^μγ⁵ψ, and that the coefficient of I₄ in ψψ̃ is −iψ̄γ⁵ψ): the contravariant vectors γ^μ are represented by the Dirac matrices γ^μ in the Dirac representation, so that γ_k is represented by −γ^k, and the column is the first column of the matrix of the multivector. The earlier sentence "Dirac matrix action maps to γ^μΨ ↔ γ^μψγ₀" is right for it; the page did not say that γ^μ on the right is the contravariant vector. The sentences define γ⁵ = iγ⁰γ¹γ²γ³ and Ω_P = −iψ̄γ⁵ψ (the coefficient of I₄), and give the relations that follow: the components of J/c = ψγ₀ψ̃ along γ_μ are those of ψ̄γ^μψ; those of ψγ₃ψ̃ are those of the axial current ψ̄γ^μγ⁵ψ; the components of (c/2)ψI_sψ̃ along the blades γ_kγ₀ and γ_jγ_i (i<j) are (c/2)ψ̄Σ^{0k}ψ and (c/2)ψ̄Σ^{ij}ψ. They add that the library routine `qtaim_dirac_polar_mth` and the one-electron surfaces page use the other natural correspondence (γ_μ represented by γ^μ), with which the coefficient of I₄ is +iψ̄γ⁵ψ, the spatial components of J/c, the time component of ψγ₃ψ̃ and the boost components of the grade-2 term change sign, and the spatial components of the grade-2 term do not. All of it was checked in exact rational arithmetic at 60 random integer multivectors for each correspondence (a development script, not committed; it is in the review package). A first version of these sentences stated the library's correspondence for this page; the focused second read found that the display "s_ax^0 = ⟨γ₀ψγ₃ψ̃⟩₀ = ψ†γ⁵ψ" then has the wrong sign, which led to the page's own correspondence being stated instead (see the section "Full review").

### Open items

- The out-of-repository generator `page.py` still emits the old codes; the committed HTML is now the source.
- `site.json` carries this page's title and card; neither disagrees with the realigned text.
- The dictionary sentence is settled (see the added text, item 5); the earlier open item is closed.


---

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 2.
- **Final verdict:** PASS in round 2 (no blocker and no major finding). Round 1 also returned PASS, with two minor findings (one point), which were applied; round 2 read the page after that edit and returned two minor findings, both rejected.
- **Page read by the final round of the full review:** `site/articles/research-ga-multivector-stress.html`, `sha256: 8ce0a44601d0cd857b9b0d004441f00a1a20bb6ec21bb10e6d66839b17b79dbe` (the hash that the driver printed for the inlined file). Round 1 read `sha256: e73f603a77bac164e7004a96b1c973e5879f9e9fe6114d05a5e6bb2d90615797`, the page before the edit. After the full review the dictionary sentences at the head of section 1 were added and read a second time (below); the page in the commit is `sha256: 99ef882ba605d7a85f2dadb54cad6daf4f36285fe76c84e9f702bed4da417b92`.
- **Method:** the driver `build/review-packages/wlai/pagereview.wl` with model gpt-5-mini, through the review guard. The package was slimmed to the prompt, the page (HTML and a flattened text copy), the diff of the flattened texts before and after the realignment, this record, the author's brief, the page's results file (`multivector_stress.json`) and the scorecard of the one-electron page (where Zr_S = Zr_M,eq), and, as shared files, the glossary, the repository's writing rules and the register of postulates. Round 2 also had the findings of round 1 with their dispositions, and the diff between the two pages. The reviewer could not run code.

| Round | No. | Severity | Finding | Disposition |
|---|---|---|---|---|
| 1 | 1 | minor | The page says that the subscripts A, M, S and C index the four surfaces, but A and B also label the two centers of the two-center example (R_A, R_B, the figure labels "Center A" and "Center B"); the letters must be defined once for both uses. | Applied: the sentence on subscripts now ends "The letters A and B also name the two centers of the two-center example, as in R_A and R_B." |
| 1 | 2 | minor | The same point for "z_A 0.123441 / z_S 0.123442" and R_A,B = (0,0,±1) (a repeat of finding 1). | Applied with finding 1. |
| 2 | 1 | minor | The notation of the electron number density is inconsistent: "J0" in some places and "J^0" in the sentence on the J⁰ surface. | Rejected. The reviewer read the flattened text, which shows a superscript set in HTML (`J<sup>0</sup>`) as "J0" and a superscript set in MathML as "J^0". In the page both render as J with the superscript 0; the page writes the density that way everywhere, as the glossary does. |
| 2 | 2 | minor | The caption of Figure 1 names z_A, z_S and z_C but not z_M; proposes to add z_M. | Rejected. The figure carries only the labels z_C, z_A and z_S (the old labels were the C, A and S surfaces); the caption defines exactly the symbols that the figure shows. The axial position of the modulus surface is in the table of section 2 (it equals that of the scalar-density surface on the axis). |

- **What the reviewer could not check:** the Wolfram Language verification suite and the numerical proofs (it relied on the earlier record and the results file), the hashes of the generator artifacts against the committed page, the author's build and parsing checks, and the external links and cited works. It found the numbers of the permuted table of section 2 (for instance Zr_S = 1.545570 and Zr_C = 5.261107 at Z = 80) in the page and in the results file, the qualifier "(eq.)" with the modulus-surface value, the names defined once and used consistently, and the message on the action and the selector as the brief requires.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items.** The coordinator asked for the open sentence on the dictionary between the column spinor and the multivector (the sign of the spatial vectors) to be settled and read a second time; the maintainer decided that no review waits for Gemini or Codex. The page's own checks (`part_a_checks.wl`, A1a to A1c) were read to find which correspondence the page uses, and the dictionary was checked term by term in exact rational arithmetic (a development script, not committed; it is in the review package).
  - **Items:** the sentences at the head of section 1 (the correspondence, γ⁵, the coefficient of I₄, the components of ψγ₀ψ̃, ψγ₃ψ̃ and (c/2)ψI_sψ̃, and the statement on the other correspondence), and whether other statements of the page depend on these signs (the sentence on the boost and spatial blades, the display of M_HDL, the display with S_HDL, s_ax⁰ and K^{ijk}, and ψψ̃ = Ω_S + I₄Ω_P).
  - **Pass 1** read `sha256: 02e98d724990979c127cf23e9bb948b4579f6953aeb4a341085bac0b7381d7ed`, whose new sentences stated the correspondence of the library (γ_μ represented by γ^μ). Verdict: FAIL, with one major and one minor finding.
  - **Pass 2** read `sha256: 99ef882ba605d7a85f2dadb54cad6daf4f36285fe76c84e9f702bed4da417b92`, the page in the commit, whose sentences state the page's own correspondence. **Verdict: PASS** (no blocker and no major finding; one minor finding, rejected). No further pass was run, because nothing changed after it.

| Pass | No. | Severity | Finding | Disposition |
|---|---|---|---|---|
| 1 | 1 | major | The display "s_ax⁰ = ⟨γ₀ψγ₃ψ̃⟩₀ = ψ†γ⁵ψ" has the wrong sign under the correspondence that the sentences stated: for the library's correspondence the time component of ψγ₃ψ̃ is −ψ†γ⁵ψ. | Right about the sentences, not about the display. The page's own checks use the contravariant vector γ^μ of the algebra represented by the Dirac matrix γ^μ (so γ_k by −γ^k); for it the components of ψγ₃ψ̃ equal those of the axial current exactly, those of ψγ₀ψ̃ equal ψ̄γ^μψ, and the coefficient of I₄ is −iψ̄γ⁵ψ, so the display is right. The error was the sentence that stated the library's correspondence for this page. The sentences now state the page's own correspondence (and Ω_P = −iψ̄γ⁵ψ, the coefficient of I₄), and say how the library's and the one-electron page's differ and which signs change. The display is unchanged. |
| 1 | 2 | minor | The mixed use of the matrix γ^μ and the algebra vector γ_μ in "γ^μΨ ↔ γ_μψγ₀" could confuse. | Moot: the sentence now reads "γ^μΨ ↔ γ^μψγ₀", with γ^μ the contravariant vector, as the page's checks have it. |
| 2 | 1 | minor | "the vector γ_μ represented by the Dirac matrix γ^μ" (the library's correspondence) is hard to parse; proposes "the algebra's covariant vector γ_μ is represented by the Dirac matrix γ^μ (equivalently g_k ↦ −γ^k)". | Rejected. The reviewer found the sentence technically correct; its replacement is wrong where it says "equivalently g_k ↦ −γ^k", since that is the page's own correspondence, not the library's (for the library γ_k is represented by +γ^k). The page's sentence is exact and stays. |

  - **What the reviewer could not check:** it could not run the scripts or the library routine; it read the scripts, their output and the excerpt of the study's check. It found the stated correspondence unambiguous and correct for the page, each relation of the sentences confirmed by the exact check and by A1a to A1c, the statement on the other correspondence right, and the displays of M_HDL, of S_HDL with s_ax⁰ and of ψψ̃ consistent with the page's correspondence.

---

## Full review (2026-12-11): Codex gpt-6-astra ultra

- **Rounds:** 1 of 2. Round 2 could not run: the Codex quota was exhausted (exit code 75, "try again at Dec 18th, 2026 10:23 PM"), and the maintainer's standing instruction is that no review waits. The follow-up read that takes its place (the Wolfram AI, focused on what changed since this reader) is recorded in the next section.
- **Verdict of round 1:** CHANGES REQUIRED, 15 findings (7 major, 8 minor). It confirmed that the dictionary sentences of the earlier round state the correspondence unambiguously and with the right signs. Most findings concern statements that predate the realignment.
- **Page read:** `site/articles/research-ga-multivector-stress.html`, `sha256: 99ef882ba605d7a85f2dadb54cad6daf4f36285fe76c84e9f702bed4da417b92`, the page of the previous commit.
- **Method:** `build/review-packages/codex_submit.sh` (model gpt-6-astra, reasoning effort ultra, read-only) on a scratch copy that held the page, its baseline and the diff, the author's realignment section (without any later review section), the brief, the glossary, the writing rules, the register of postulates, the two linked pages, the study's scripts and results, the exact dictionary check and the library routine.

| No. | Severity | Finding | Disposition |
|---|---|---|---|
| 1 | major | Frobenius's criterion tests planes perpendicular to P; the condition P·n = 0 makes P tangent to a surface (P = (−y, x, 1) has helicity but every cylinder is a zero-flux surface). | Applied in the ranking sentence, the no-go item and Result 3: the computed 0.3550 rules out a local representation P = λ∇f; it does not rule out surfaces with P·n = 0 or show whether basins cover space; rewriting in geometric algebra leaves the helicity unchanged. |
| 2 | major | Choosing a grade of nM is not the density-gradient selector: J⁰ is a scalar component of u·J, its boundary condition uses ∇J⁰, and M_HDL contains no derivative. | Applied. The lead-in of section 2 lists the four candidate zero-flux conditions by the field they use and says that they need not define the same surfaces (the tabulated positions of the selected surfaces differ); the closing paragraph says that neither no-go result chooses an atomic partition, that the selector postulate independently takes the J⁰ basins, and that this is not a grade projection of nM. |
| 3 | major | "qtaim_dirac_polar_mth stores J/c = (J⁰, j/c)" conflicts with the stated library correspondence, under which the spatial coefficients are the negatives of the column current. | Applied: the routine stores the c-free coefficients of ψγ₀ψ̃ in bohr⁻³, and their relation to the column current follows the correspondence of section 1. |
| 4 | major | The comparison attributes to dyadic notation a limit that belongs to the Belinfante symmetrization; the page's canonical stress is itself an asymmetric 3×3 tensor. | Applied in part. Result 1 now says that the symmetric Belinfante stress combines the canonical orbital and spin contributions, that retaining the canonical stress and the spin-current tensor separately exposes their exchange, and that these can be represented by tensors or in geometric algebra; "erasing internal spin–orbit coupling" became "leaving that internal exchange unresolved in the combined torque"; the table header, the box label and the figure text that said "Gibbs" for the symmetrized tensor now say Belinfante or symmetrized. Not changed: the title and the lede (neutral questions), the label of the divergence-theorem box (it contrasts the vector divergence theorem with the full geometric product). |
| 5 | major | The universal patch-force claims exceed Stokes's theorem (a constant axial density on the rim makes the integral vanish; the page's own axisymmetric example has ΔF_z = 0). | Applied: the caption speaks of the reported tilted-state cut; the general statement is that the integrated difference equals (c/4)∮ s_ax⁰ dr and can be nonzero; the "≠ 0" is removed from the identity; "pointwise tractions can differ (0.12485 a.u. on the reported patch)". |
| 6 | major | Scalar invariance (check A4a) is reported as a verified surface result; it evaluates a scalar at a point, not a gradient, a foliation or a basin boundary. | Applied: the contraction makes ρ_mol a Lorentz scalar under joint transformation of u_mol and J (checked error 0); the J⁰ basins are constructed on nuclear-rest-frame spatial slices. |
| 7 | major | The text conflates the scalar action density (A2a) with the grades of the separately defined M_HDL (A2b); grade 4 is not nonzero everywhere (the pure 2p₁/₂ state has zero pseudoscalar on its equatorial plane). | Applied: the scalar action density vanishes on these eigenstates; the observable M_HDL has nonzero grade-2 and grade-4 components at the reported sample points. |
| 8 | minor | "Summed modulus" names the wrong order: the code sums the scalar and pseudoscalar bilinears and then takes the modulus. | Applied in the text and in the figure label ("Modulus of the summed bilinears"). |
| 9 | minor | "Every identity ... to at least 33 digits" is unsupported: the direct moving-boundary comparisons are checked to 10⁻²⁰ relative (the checks A4c_dir and A5a_dir give 1.46 × 10⁻²⁵ and 1.34 × 10⁻²⁵). | Applied in a modified form, keeping the number where the data support it: the surface-transport response checks agree to at least 33 digits (the page prints relative errors of 1.06 × 10⁻³⁴ and 7.85 × 10⁻³⁵) and the direct moving-boundary comparisons are checked to a looser tolerance. |
| 10 | minor | Parity oddness does not make s_ax⁰ vanish pointwise; the central fixed-κ states have a purely imaginary upper–lower overlap. | Applied. |
| 11 | minor | The regular polar factorization needs ρ > 0. | Applied: "Where ρ > 0, ..."; the modulus stays defined at the null ring, where the regular polar factorization is singular. |
| 12 | minor | Local saddle continuation is presented as general AIM stability. | Applied: local saddle continuation is controlled by the invertible T_F; the response is checked; reading it as boundary stability is proposed on the second-variation page; the heading no longer says "stability". |
| 13 | minor | The sampled values need positions: 5525.90 is the value of J⁰ at the equatorial point of the r_inv sphere, not "everywhere". | Applied: the values are placed at the equatorial point of the r = r_inv sphere (the data keys end in _eq). The proposed "strictly positive for finite r > 0" is not claimed. |
| 14 | minor | The region subscripts A and B are not explained. | Applied: R_A and R_B are the center positions, Ω_A is region A, S_AB is the interatomic surface between regions A and B. |
| 15 | minor | Headings with wording excluded by the writing rules. | Applied to the three headings named, and to the fourth ("3-level stability"). |

- **What the reviewer checked:** every dictionary clause (28 pair sums of the eight even basis elements in both correspondences), and the output of the exact check, which it reran; the scalar/pseudoscalar decomposition, the Fierz modulus, the grade content of M_HDL, the invertibility of the boundary product; 27 spin anticommutators and the Belinfante coefficient; the sign of the rim integral; the moving-sphere second variation; the sums of the Kramers pair before and after the modulus; 123 displayed result occurrences against 95 JSON paths and 19 values from the Dirac radial polynomials (all match); the three tables cell by cell; the 302 MathML blocks and two SVG blocks.
- **What the reviewer could not check:** three linked pages that were not in its package (they exist in the site); the primary publications; the Wolfram quadrature suite (its master script writes files, which the read-only run forbids); exact equality from formatted zeros.

---

## Follow-up read (2026-12-11): Wolfram AI, gpt-5.4, in place of the second Codex round

- **Why:** the second Codex round could not run (the Codex quota was exhausted until 2026-12-18 22:23), and the maintainer's standing instruction is that no review waits. A Wolfram AI read, focused on what changed since the Codex reader, stands in its place. Codex round 1, above, stands as recorded.
- **Model:** gpt-5.4 through Wolfram AI Access (LLMSynthesize), by way of the review server (`build/review-packages/wlai/review_submit.sh`), as the coordinator specified; no read needed the fallback to gpt-5-mini.
- **Package:** the prompt (the reader checks each finding of the Codex report against its disposition and reads every changed passage as a new reader), the page as flattened text with the passages that changed since the Codex read (flattened text and HTML with MathML), the Codex report, the author's dispositions, this record up to the Wolfram full review, the author's brief, the glossary, the writing rules, the register of postulates, and the study sources that the changes depend on. The package carries no personal name, e-mail address or path under a home directory. The reader could not run code, compute hashes or open links.
- **Page read:** `sha256: a9948911c0a90f57f36f2f596969b29ae22c1f0b45d9b3f4e73b2280bef80aa2`, which is the committed page.
- **Verdict:** PASS, with no finding. The reader re-derived the helicity point (α ∧ dα = (P·∇×P) dV; P = (−y, x, 1) has helicity and tangent cylinders), the grade argument and nM = 0 ⇒ M = 0, and checked the library-routine sentence against the exact dictionary check, the patch-force statements against Stokes's theorem and the JSON (the tilted patch (+0.004668, −0.002892, +0.000060) a.u. and the axisymmetric patch with ΔF_z = 0), the digits sentence against the results (relative errors 1.06 × 10⁻³⁴ and 7.85 × 10⁻³⁵ for the transport response; about 10⁻²⁵ and a tolerance of 10⁻²⁰ for A4c_dir and A5a_dir), and the positions of the sampled values (the JSON keys end in _eq). It found each of the fifteen dispositions right, including the author's reason for leaving the title and the lede (neutral questions) and the label of the divergence-theorem box unchanged.
- **What the reader could not check:** cross-page consistency with the linked pages (only quoted descriptions were in the package); reruns of the Wolfram and C code; the page hash.
