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

## Realignment (2026-12-11)

The 1.11.0 realignment tells every page of the site in the same four steps: the calculation supplies the fields; the action gives balance laws that hold for every region and does not choose the regions; the selector postulate (the electron number density J0 in the rest frame of the nuclei) fixes the atoms; the atomic properties, closure and L(Omega) among them, are reported as computed. This section records what changed on this page after the verdict above. That verdict applies to the earlier text.

- **Changes:** A paragraph at the start of section 1 relates the argument to the four steps (the calculation, the balance laws of a region, the selector, the atomic properties) and says that an exact benchmark separates them; the first use of "selector" links to the glossary.
- The meta description names AIM instead of QTAIM; "artefacts" and "two-centre" are respelled.
- No claim of the essay, no number and no citation was removed or changed.
- **sha256:** before this realignment `f727e0a0e7a6b62352a0f7de15c59a9a8a0aedcf18551f4642834082c53c259b`; after `b046d08317cd2a0d031512849293aa1ea6ca4066f6dc2f577291742c2af13855`.
- Self-checks before submission: the preview build reports 0 problems; no pinned drawing was edited; American spelling (an en_US and en_GB dictionary comparison and a stem search); no "wall"; no quotation; no numeric token differs between the old and the new text.
- full review pending: Gemini, after 2026-12-12 20:48 CST, for sha256 `b046d08317cd2a0d031512849293aa1ea6ca4066f6dc2f577291742c2af13855`. The review package is prepared (old and new page, diff, sources, prompt). The page's status is left for the merge.
