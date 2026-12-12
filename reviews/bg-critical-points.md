# Independent Review: `bg-critical-points` ("Critical points (3, σ), Poincaré–Hopf, and Bader's molecular graph")

- **Page:** `site/articles/bg-critical-points.html` (`slug: bg-critical-points`)
- **Reviewed `rfwb` Commit:** `e9c8528` (`spec/certified-topology.md`, `spec/bohmian-madelung.md`, `spec/iqa-tutorial.md`)
- **Verdict:** **passed**

## 1. Derivations Re-derived Step by Step

1. **Hessian Classification `(ω, σ)` & Kato Nuclear Cusps:**
   - Verified $H_{ab} = \partial^2\rho/(\partial x_a\partial x_b)$, $\nabla^2\rho = \lambda_1 + \lambda_2 + \lambda_3$, and the four rank-3 critical-point signatures `(3, −3)`, `(3, −1)`, `(3, +1)`, `(3, +3)`.
   - Verified Kato's spherical-average cusp $(\partial\bar{\rho}/\partial r_A)_{r_A=0} = -2 Z_A\rho(\mathbf{R}_A)$ acting as a `(3, −3)` attractor (sink) of $+\nabla\rho$, rounding into a differentiable `(3, −3)` maximum for finite nuclear charge distributions or quantum nuclei. **Verdict: exact.**
2. **Poincaré–Hopf Euler Relation:**
   - Verified $n - b + r - c = 1$ on $\mathbb{R}^3$ with outward-decaying density and fold-catastrophe pair creation/annihilation ($\Delta b = \Delta r = -1$). **Verdict: exact.**

## 2. Numbers, Citations, & Markup Audit

- **Numbers & Examples Checked Against Benchmarks:** Stretched equilateral $\mathrm{H}_3^+$ RCP ($R > 1.81\text{ bohr}$, vs. equilibrium $R_e = 1.65\text{ bohr}$ central NNA) and expanded tetrahedral $\mathrm{H}_4^{3+}$ CCP ($a > 6.64\text{ bohr}$, per `reviews/h4-explode.md`).
- **Citations Checked Against `rfwb/spec/`:** Bader (1990) chs. 2 & 3 `[read]`; Kato, *Commun. Pure Appl. Math.* **10**, 151 (1957) `[record]`.
- **Findings & Resolution:** Corrected vector-field orientation (`attractor (sink) of +∇ρ`); qualified stretched equilateral $\mathrm{H}_3^+$ ($R > 1.81\text{ bohr}$) and expanded tetrahedral $\mathrm{H}_4^{3+}$ ($a > 6.64\text{ bohr}$); framed `<h1>` and lede as neutral questions; upgraded MathML bold vectors to Unicode Mathematical Bold (`45` `<math>` blocks strict XML valid).

## Realignment (2026-12-11)

- **Status:** full review by the Wolfram AI done on 2026-12-11 (section "Full review (2026-12-11)" below); second read by the Wolfram AI on 2026-12-11, final verdict PASS (section "Full review (2026-12-11)", last entry).
- **Page after the realignment:** `site/articles/bg-critical-points.html`, sha256 `b6d71879ce0bdfa1686c0e84557be73817d1c8fa9179b3aae077597a73c7312c`.
- **Class:** content and framing (lede; the Poincare-Hopf statement now carries its hypotheses).
- **What changed:** Lede: one sentence added (in AIM the atoms are the basins of the gradient flow of a selector field; the critical points of that field and the gradient paths that join them form the molecular graph; the electron density is the nonrelativistic case, with a pointer to the glossary). Table: the first column gives the kind by name with the (omega, sigma) label after it; the last header says AIM. Callout on point nuclei: one sentence added (the proofs about gradient-flow basins assume a continuously differentiable gradient field, so a point nucleus is outside their hypotheses). Section 2: the relation n - b + r - c = 1 now carries its hypotheses (an isolated molecule; isolated nondegenerate critical points; a density gradient that points inward on every sufficiently large sphere about it), as the glossary entry and the register (F7) state them, in place of "exact topological invariant", and ends with the statement that a mismatch flags a missing, duplicated or misclassified point or a failure of the hypotheses and that agreement does not prove completeness. No formula or number changed. Title suffix and footer: AIM.
- **Self-checks:** The preview build reports 0 problems. A guard script compared the page with its earlier text: svg, script and style blocks and every math block are identical except as listed under What changed; no number was removed or added; the page parses as XML; there is no exclamation mark, backtick, bold MathML attribute or quotation mark in the visible text; spelling is American; every ../slug/ link resolves to a page registered in site.json and every glossary anchor exists. These checks are the realigning agent's own and are not an independent review.
- **Codex findings received:** none.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 1. **Final verdict:** PASS (no blocking finding; no finding at all).
- **Page read by the final round:** `site/articles/bg-critical-points.html`, sha256 `b6d71879ce0bdfa1686c0e84557be73817d1c8fa9179b3aae077597a73c7312c`.
- **What the reviewer saw:** a text rendering of the page with the mathematics as LaTeX, the text diff against the earlier page, this record, the glossary with its anchor ids, a script-resolved list of the page's links, the register of postulates and the rules, the Lean statements where the page cites them, and slim computed data. It saw no HTML, figures or links.
- **What it could not check:** links (resolved by a script instead), figures, numbers that have no data in the package, books such as Bader (1990), and anything that needs running a command. It is a different model family from the other reviewers and is not infallible; every finding below was judged by the realigning agent.
- **Findings and dispositions:**
  - Round 1: No findings. The reviewer reported re-deriving the Taylor expansion at a critical point, the Hessian and its real eigenvalues, the signature classification into the four nondegenerate kinds, Kato's cusp formula, and the Poincare-Hopf relation n - b + r - c = 1 under the hypotheses now stated (isolated nondegenerate critical points; a density gradient pointing inward on every sufficiently large sphere), and found the page consistent with the register and the glossary. Nothing to apply. It could not check the two example thresholds (stretched equilateral H3+, R > 1.81 bohr; expanded tetrahedral H4 3+, a > 6.64 bohr), because no data for them were in the package; they are unchanged by the realignment and rest on the earlier review (reviews/h4-explode.md).
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items.** It replaces the Gemini recheck that this record named before: the maintainer decided on 2026-12-11 that no review waits for Gemini or Codex. The read was submitted through the review server with the page's notes, the flagged items below, the page, the glossary, the register, the Lean files the page cites and the slim data; it is text only and cannot open links or figures.
  - **Runs:** 1. **Final verdict:** PASS (no finding at all).
  - **Page read by the final run:** `site/articles/bg-critical-points.html`, sha256 `b6d71879ce0bdfa1686c0e84557be73817d1c8fa9179b3aae077597a73c7312c`.
  - **Flagged items:** four items: (1) the Poincare-Hopf relation of section 2 with its hypotheses (an isolated molecule, isolated nondegenerate critical points, a density gradient that points inward on every large enough sphere); (2) the closing statements on pairs of critical points at a catastrophe boundary and on what a mismatch and an agreement of the counts mean; (3) the callout on point nuclei, including the new sentence that the proofs about gradient-flow basins assume a continuously differentiable gradient field, against BasinIntFlow.lean (the structure Tame) and the glossary; (4) the table of the four kinds with their labels, eigenvalue signs and geometry, and the new lede sentence.
  - **Findings and dispositions:**
    - Run 1: No findings. All four items were found correct. The reviewer used the glossary entries on the Poincare-Hopf relation, structural stability, the attractor, the critical point and the selector, the register entry on the inward-pointing gradient, and the statement of the structure Tame (a once continuously differentiable function), which a cusp does not satisfy. Nothing to apply.
  - **What it could not check:** the figures; the books (Bader 1990, Kato 1957); links beyond the resolved list; the example thresholds R > 1.81 bohr for the stretched H3+ ion and a > 6.64 bohr for the expanded H4 3+ ion, because no data for them are in the package (they rest on reviews/h4-explode.md).
