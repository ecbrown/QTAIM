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
