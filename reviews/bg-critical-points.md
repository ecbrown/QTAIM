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

- **Status:** full review pending: Gemini, after 2026-12-12 20:48 CST (not independently reviewed since the realignment).
- **Page after the realignment:** `site/articles/bg-critical-points.html`, sha256 `b6d71879ce0bdfa1686c0e84557be73817d1c8fa9179b3aae077597a73c7312c`.
- **Class:** content and framing (lede; the Poincare-Hopf statement now carries its hypotheses).
- **What changed:** Lede: one sentence added (in AIM the atoms are the basins of the gradient flow of a selector field; the critical points of that field and the gradient paths that join them form the molecular graph; the electron density is the nonrelativistic case, with a pointer to the glossary). Table: the first column gives the kind by name with the (omega, sigma) label after it; the last header says AIM. Callout on point nuclei: one sentence added (the proofs about gradient-flow basins assume a continuously differentiable gradient field, so a point nucleus is outside their hypotheses). Section 2: the relation n - b + r - c = 1 now carries its hypotheses (an isolated molecule; isolated nondegenerate critical points; a density gradient that points inward on every sufficiently large sphere about it), as the glossary entry and the register (F7) state them, in place of "exact topological invariant", and ends with the statement that a mismatch flags a missing, duplicated or misclassified point or a failure of the hypotheses and that agreement does not prove completeness. No formula or number changed. Title suffix and footer: AIM.
- **Self-checks:** The preview build reports 0 problems. A guard script compared the page with its earlier text: svg, script and style blocks and every math block are identical except as listed under What changed; no number was removed or added; the page parses as XML; there is no exclamation mark, backtick, bold MathML attribute or quotation mark in the visible text; spelling is American; every ../slug/ link resolves to a page registered in site.json and every glossary anchor exists. These checks are the realigning agent's own and are not an independent review.
- **Codex findings received:** none.
