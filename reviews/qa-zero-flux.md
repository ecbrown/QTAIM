# Independent Review: `qa-zero-flux` ("Why does Bader's zero-flux condition define an open quantum atom?")

- **Page:** `site/articles/qa-zero-flux.html` (`slug: qa-zero-flux`)
- **Reviewed `rfwb` Commit:** `e9c8528` (`spec/chemical-lagrangian.md`, `spec/action-principle.md`, `spec/iqa-tutorial.md`)
- **Verdict:** **passed**

## 1. Derivations Re-derived Step by Step

1. **Symmetric Real Action & Two-Variable Leibniz Chain Rule:**
   - Verified point-by-point reality of $S[\Psi, \Psi^*]$ under $(\cdots)^*$ and verified $\frac{1}{2}(\partial_u + i\partial_v) = \partial_{\Psi^*}$ and $\frac{1}{2}(\partial_u - i\partial_v) = \partial_\Psi$ for $\Psi = u + i v$. **Verdict: exact.**
2. **Literal $\delta_{\Psi^*} S(\Omega_A)$ Variation & $N$-Electron Normalization:**
   - Verified time integration by parts ($+\frac{i}{2} + \frac{i}{2} = +i$) and spatial divergence theorem on $\mathbf{r}_1 \in \Omega_A$ ($k = 1$ boundary term $-\frac{N}{2}\oint_{\partial\Omega_A} dS \sum_{\sigma_1}\int dx_2\cdots dx_N\,(\delta\Psi^*)(\nabla_1\Psi\cdot\mathbf{n}_A)$, $k \ge 2$ vanishing at infinity).
   - Verified real scale variation $\delta\Psi^* = (\varepsilon/2)\Psi^*, \delta\Psi = (\varepsilon/2)\Psi$: imaginary currents $\pm i\mathbf{j}$ cancel via $\Psi^*\nabla_1\Psi + \Psi\nabla_1\Psi^* = \nabla_1(\Psi^*\Psi)$, yielding $\delta_{\mathrm{scale}} L(\Omega_A) = -\frac{\varepsilon}{4}\oint_{\partial\Omega_A}(\nabla\rho\cdot\mathbf{n}_A)\,dS = \varepsilon(K(\Omega_A) - G(\Omega_A))$ under $\int\rho\,dV = N$ (cross-checked analytically on a $1s$ H ball $B_R$: both sides equal $+2 R^2 e^{-2R}$).
   - Verified distinction between vanishing net flux ($\oint_{\partial\Omega_A}\nabla\rho\cdot\mathbf{n}_A\,dS = 0 \implies G = K$) and Bader's local topological condition ($\nabla\rho(\mathbf{r})\cdot\mathbf{n}_A = 0$ on every patch $dS$). **Verdict: exact.**

## 2. Numbers, Citations, & Markup Audit

- **Citations Checked Against `rfwb/spec/`:** Bader (1990) chs. 5 & 8 `[read]`; Bader, *Phys. Rev. B* **49**, 13348 (1994) `[abstract]`; Shahbazian, *Chem. Eur. J.* **24**, 5401 (2018) `[read]`.
- **Findings & Resolution:** Placed explicit $N$ prefactor on Step 1 & Step 2 regional integrals (`-N/2` on surface) to match $\int\rho\,dV = N$; distinguished net vs. local zero-flux in the lede and closing paragraph; updated `Phys. Rev. B 49, 13348 (1994)` tag to `[abstract]`; upgraded MathML bold vectors to Unicode Mathematical Bold (`101` `<math>` blocks strict XML valid).

Banner item added 5 December 2026 at the maintainer's request: section 4's statement that translations, dilations and
other Noether generators explain patchwise ∇ρ·n = 0 (citing the subsystem page) has not been shown; zero flux on every
patch is a condition that defines the atom.

2026-12-05, text corrected after the verdicts above (reviewed the same day, below), section 4: the title and the page description say that the
variation gives a surface term in the net flux of ∇ρ, with G = K where it vanishes; the passage that drew patchwise zero
flux from translations, dilations and other generators is replaced by the statement that zero flux on every patch is a
condition that defines the atom, with links to the boundary-law and subsystem pages. Nothing else on the page derives
the pointwise condition. `review.status` was not changed.

2026-12-05, independent review (reviews/site-suite-2026-12-05.md) of the corrected section 4, title and description: the surface term of the scaling variation is the net flux, L(Ω) = K(Ω) − G(Ω) on solutions, and zero flux on every patch is a condition that defines the atom. Passed; the banner item of 5 December is removed. Not covered: numbers, citations and the other sections.

2026-12-05, text corrected (draft), index card: it says that zero flux gives one value for G(Ω_A) and K(Ω_A) instead
of making the kinetic energy unambiguous (related wording named in reviews/site-banner9-2026-12-05.md). The page
itself is not changed here. Not independently reviewed; `review.status` was not changed.

2026-12-05, further change (draft), introduction: vanishing net flux makes G(Ω_A) = K(Ω_A), in place of making the
atom's kinetic energy well defined. Not independently reviewed; `review.status` was not changed.

Reviewed independently on 2026-12-05 (reviews/site-zeroflux2-2026-12-05.md): passed with the changes named there. The
review covers the sentences this text round changed (the citations in them checked against the research code’s
records, not the primary texts), not the page’s other statements, numbers or citations.
