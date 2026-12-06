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
