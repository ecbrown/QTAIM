# Independent Review: `essay-simplest-first` ("Why start with the simplest molecules before heavy chemistry?")

- **Page:** `site/articles/essay-simplest-first.html` (`slug: essay-simplest-first`)
- **Reviewed `rfwb` Commit:** `e9c8528` (`spec/approach.md`, `spec/iqa-tutorial.md`)
- **Verdict:** **passed**

## 1. Mathematical & Physical Claims Audited

1. **Basis-Set Artefacts vs. Exponential Benchmarks:**
   - Verified Kato's $-2 Z_A$ logarithmic density cusp vs. zero radial slope of Gaussian orbitals at point nuclei, Gaussian orbital tail sign oscillations at $\rho \sim 10^{-12}\text{ au}$ in external fields, and Galerkin regional continuity residuals on $\Omega_A(t)$.
   - Verified benchmark progression: one-electron two-centre dimers ($\mathrm{H}_2^+, \mathrm{HD}^+$, Dirac dimers up to $Z = 92$), tetrahedral $\mathrm{H}_4^{3+}$ ($T_d$, all four 3D critical-point types and 4D spacetime saddles), and two-electron correlation (linear $r_{12}$ cusps in Kołos–Wolniewicz bases on $\mathrm{H}_2, \mathrm{HD}, \mathrm{HeH}^+$ and explicitly correlated Gaussians on $\mathrm{H}_3^+$). **Verdict: exact.**

## 2. Citations & Markup Audit

- **Citations Checked Against `rfwb/spec/`:** Bader (1990) `[read]`; Kołos & Wolniewicz, *J. Chem. Phys.* **43**, 2429 (1965) `[record]`; Blanco, Martín Pendás & Francisco, *J. Chem. Theory Comput.* **1**, 1096 (2005) `[abstract]`.
- **Findings & Resolution:** Clarified logarithmic density cusp, Gaussian orbital tail crossing, one-electron Dirac dimers up to $Z = 92$, and Kołos–Wolniewicz vs. ECG two-electron bases; verified `14` `<math>` blocks strict XML valid (`0` forbidden tokens).
