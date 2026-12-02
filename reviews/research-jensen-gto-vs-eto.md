# Independent Review: `research-jensen-gto-vs-eto` ("Exponential-type orbitals versus Jensen tight-nucleus Gaussian basis sets for QTAIM and 3D punctured-Maxwell IQA")

- **Page:** `site/articles/research-jensen-gto-vs-eto.html` (`slug: research-jensen-gto-vs-eto`, section: `research`)
- **Independent Reviewer:** `f2578b93-c74f-41e4-b6d2-9d7199852fe7` (`Triple-Stack and Jensen GTO Reviewer`)
- **Verdict:** **passed** (all Pass 1 and Pass 2 reviewer findings remediated and verified)

## 1. Derivations, Benchmarks, & Remediations Verified
1. **Six-Basis Ladder & MolSSI BSE Exponents:** Verified all 230+ numerical values across Suites A–D (`H₂⁺`, `H₂`, `HeH⁺`, and four-electron Full-CI `LiH`) against `jensen_gto_vs_eto.json`, including exact MolSSI BSE tightest $s$-exponents (`aug-pcJ-2` `Li`: $4891.19\;\text{bohr}^{-2}$, `aug-pcJ-3` `H`/`He`/`Li`: $542.066$, $2540.32$, $21210.9\;\text{bohr}^{-2}$, `u-aug-pcJ-3`: $22526.2\;\text{bohr}^{-2}$), Spherical vs Cartesian overlap conditioning (`51.99` vs `11927.5` on `LiH`), and `21.5×–420×` Boys–Hermite speedups.
2. **Kato Cusp Calculus, SVG Plots, & Literature Citations:** Corrected the radial Gaussian slope identity to $-\frac{\partial\ln\rho_G}{\partial r}\big|_{r\to 0^+} = \frac{4r\sum_\mu c_\mu\alpha_\mu}{\sum_\mu c_\mu}\to 0$, replaced CSS-variable SVG strokes with explicit hex palettes (`#b23a2c`, `#6a3fb0`, `#1f7a4d`, `#d08a2e`) and mapped Figure 2 `<polyline>`/`<rect>` coordinates onto exact benchmark points, aligned `Cart 6d,10f` table wording (`+19` AOs on `LiH`), and updated Puchalski–Komasa–Pachucki (2017, *Phys. Rev. A* **95**, 052506, `-8.07054799 Ha`).
3. **XML & Site Guardrail Audit:** All `<math>` and `<svg>` blocks pass strict `xml.etree.ElementTree` validation (`0` errors) and all repository terminology and notation guardrails pass (`0` violations).
