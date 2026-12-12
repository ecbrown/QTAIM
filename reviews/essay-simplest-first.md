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

- **Changes:** A paragraph at the start of section 1 relates the argument to the four steps (the calculation, the balance laws of a region, the selector, the atomic properties) and says that an exact benchmark separates them; the first use of "selector" links to the glossary, and the sentence on the selector says that the atoms are the basins of its gradient flow, so that a field that loses a maximum loses an atom.
- The meta description names AIM instead of QTAIM; "artefacts" and "two-centre" are respelled.
- No claim of the essay, no number and no citation was removed or changed.
- **sha256:** before this realignment `f727e0a0e7a6b62352a0f7de15c59a9a8a0aedcf18551f4642834082c53c259b`; after `75b9aec46428a96032dd334518bdb12ad13580cc8332c7acdba5b000b7cf5449`.
- Self-checks before submission: the preview build reports 0 problems; no pinned drawing was edited; American spelling (an en_US and en_GB dictionary comparison and a stem search); no "wall"; no quotation; no numeric token differs between the old and the new text.
- Full review: see the next section. The page's status is left for the merge.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Reviewer:** the Wolfram AI (`LLMSynthesize` with model gpt-5-mini through Wolfram AI Access), a model of a different family from the page's author. It reads the inlined text of the package (the new page, the diff, the old page, the earlier record, the register, the Lean statements, the glossary and a guard report of mechanical checks), and its output is not infallible: each finding was judged and is listed below with its disposition.
- **Rounds:** 2. **Final verdict:** PASS (no blocking finding). **sha256 of the page the final round read:** `75b9aec46428a96032dd334518bdb12ad13580cc8332c7acdba5b000b7cf5449`.
- **Findings and dispositions:**
  - Round 1, finding 1 (NOTE): "the four steps told on" is informal; it suggested "described in", and said that the sentence on the selector omits the hypotheses of the determination theorem. **Applied in part.** "told on" became "described on". The hypotheses were not added: the sentence follows from the definition of the atoms as basins of the maxima of the field, not from the theorem.
  - Round 1, finding 2 (NOTE): "The selector fixes the atoms from the field, so a field that loses a maximum loses an atom" reads as a general claim; it proposed a version with the hypotheses of the theorem. **Applied in part.** The sentence now says that the atoms are the basins of the gradient flow of the field, which makes the consequence plain; the theorem's hypotheses are not needed for it.
  - Round 1, finding 3 (NOTE): the meta description (AIM instead of QTAIM), the respelling (artifacts, two-center) and the new paragraph are the only changes, and they follow the rules. **No change.** Confirmed.
  - Round 2, finding 1 (NOTE): the meta description names AIM; it offered an optional rewrite that expands the acronym. **Rejected.** Not required by the rules; the description is a single line.
  - Round 2, finding 2 (NOTE): the heading respells artifacts. **No change.** Confirmed.
  - Round 2, finding 3 (NOTE): each claim of the new paragraph matches the register, the Lean statements and the glossary; it offered a longer optional phrasing. **Rejected.** The paragraph is already short and in the site's order of the four steps.
  - Round 2, finding 4 (NOTE): the references (Bader 1990; Kolos and Wolniewicz 1965) are correct. **No change.** Confirmed.
  - Round 2, finding 5 (NOTE): no numeric token differs. **No change.** Confirmed.
- The reviewer could not check the machine-precision claim for the exponential benchmarks, which is the essay's own and is unchanged.
- **What the reviewer could not check:** it cannot open links or run commands, so it did not follow links, build the page, open the drawings (elided in its package) or run the Lean proofs (it saw statement excerpts); it checks numbers only against the data in the package, which holds the page's own text and no archived calculations. The guard report supplied the mechanical checks (XML, build, links, spelling, joined words).
