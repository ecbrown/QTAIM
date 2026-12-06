# Independent Review: `commentary-anderson-ayers-divergence` ("The Anderson–Ayers ∇·Q ambiguity and four structural resolutions")

- **Page:** `site/articles/commentary-anderson-ayers-divergence.html` (`slug: commentary-anderson-ayers-divergence`)
- **Reviewed `rfwb` Specs:** `spec/novelty.md` (lines 102–126), `spec/chemical-lagrangian.md` §6, `spec/bohmian-madelung.md` §1.2, `spec/fock-functor.md` §3, `spec/signatures.md`
- **Verdict:** **passed**

## 1. Derivations & Literature Balance Re-derived Step by Step

1. **Introduction ($\nabla\cdot\mathbf{Q}$ on $\mathbb{R}^3$ vs. $\partial\Omega_A$):**
   - Verified step-by-step divergence integration ($\mathbf{u} = \mathbf{Q}, v = 1$) showing $\int_{\mathbb{R}^3}\nabla\cdot\mathbf{Q}\,dV = 0$ while $L_{\mathbf{Q}}(\Omega_A) = \oint_{\partial\Omega_A}[-\frac{1}{4}\nabla\rho + \mathbf{Q}]\cdot\mathbf{n}_A\,dS$, distinguishing the $\mathbf{Q} = c\,\nabla\rho$ subfamily (Cohen 1979; Bader 1990) from general $\mathbf{Q}$ (Anderson, Ayers & Rodríguez Hernández 2010; Anderson & Ayers 2018) and net vs. pointwise zero flux (Heidarzadeh & Shahbazian 2011; Shahbazian 2018). **Verdict: exact.**
2. **Resolutions 1 & 2 (Physical Admissibility Filter & Least-Flux Principle $\mathcal{J}[S] = 0$):**
   - Verified local bilinearity, $U(1)$ gauge invariance $\mathrm{Re}(\Psi^*\mathbf{D}\Psi) = \frac{1}{2}\nabla\rho$, Euclidean covariance, and Ehrenfest/Noether stress-tensor uniqueness up to $(\delta_{ik}\nabla^2 - \partial_i\partial_k)\rho$ (Nielsen & Martin 1985; Godfrey 1988; Rogers & Rappe 2002; Goli & Shahbazian 2013).
   - Verified quadratic boundary-flux functional $\mathcal{J}[S] = \int_S (\nabla\rho\cdot\mathbf{n})^2\,dS \ge 0$ attaining $\mathcal{J}[S] = 0$ uniquely along unions of $\nabla\rho$ trajectories pinned at $(3,-1)$ bond critical points. **Verdict: exact.**
3. **Resolutions 3 & 4 (Explicit Divergence Bridges $t_\alpha, u_\lambda$ & Fock Partial-Trace Invariance) and Non-Arbitrariness Conclusion:**
   - Verified $t_\alpha = G - \frac{\alpha}{4}\nabla\cdot(\nabla\rho)$ vs. $u_\lambda = \frac{1}{8\pi}|\mathbf{E}|^2 + \frac{\lambda}{4\pi}\nabla\cdot(\varphi\mathbf{E})$ ($\lambda = 1/2$ Oviedo IQA vs. $\lambda = 0$ QTAIM IQA).
   - Verified invariance of $N(\Omega_A)$, $P_n(\Omega_A)$, $S_{pq}(\Omega_A)$, and $\hat{\rho}_{\Omega_A} = \mathrm{Tr}_{\Omega_A^c}\hat{\rho}$ (Cancès et al. 2004; Francisco, Martín Pendás & Blanco 2007; Martín Pendás & Francisco 2019) under $t \mapsto t + \nabla\cdot\mathbf{Q}$, plus candid note on sharp-boundary $\mathrm{Var}\,\hat{L}(\Omega_A)$ double-layer divergence.
   - Verified explicit demonstration in header, central takeaway callout, Resolution 1, and Conclusion that enforcing universal physical admissibility ($U(1)$ gauge covariance, locality, Ehrenfest/Noether balance) and least-flux geometry $\mathcal{J}[S] = 0$ eliminates post-hoc $\nabla\cdot\mathbf{Q}$ freedom and confirms that Bader's atoms in molecules are physically determined, non-arbitrary open quantum subsystems. **Verdict: exact.**

## 2. Tone, Citations, & Markup Audit

- **Tone & Style:** Reserved, collegial, generous to colleagues (`0` exclamation marks, `0` first names in prose, plain `calculus`, downstairs `BO`).
- **Markup Audit:** Strict `ElementTree` XML validation passed on all `<math>` and `<svg>` blocks (`0` errors).

Two banner items added 5 December 2026 at the maintainer's request. Uniform amplitude variation changes the regional
Lagrangian by a multiple of ¼∮∇ρ·n dS and does not require that integral to vanish. The functional ∫(∇ρ·n)² dS is zero
exactly on surfaces with ∇ρ·n = 0, so its minimum restates the condition; and passing through a bond saddle does not
single out one surface: a mirror plane is tangent to ∇ρ at every point, and in water the molecular plane passes through
both bond saddles.

Reviewed independently on 2026-12-05 (reviews/site-banner6-2026-12-05.md): passed. The review covers the banner
item(s) of that date, not the page's other statements, numbers or citations.

2026-12-05, text corrected (reviewed the same day, below); this changes the page's headline conclusion. The lede, the takeaway, section 2 with
its figure, the conclusion and the summary card no longer say that symmetry and a least-flux functional fix Bader's atoms
uniquely or that atoms are physically determined: pointwise zero flux of ∇ρ on whole basins is stated as a chosen
condition, given which the density fixes the partition; J[S] = 0 restates it; passing through a bond saddle does not
single out a surface (the molecular plane of water); and uniform amplitude variation gives a boundary term in the net
flux, not the net condition. The Pontryagin uniqueness sentence is removed. Section 1 was not re-derived; at review, its uniqueness statements were restricted to one-component wave functions. The two banner items go. `review.status` was not changed.

2026-12-05, independent review (reviews/site-zeroflux-2026-12-05.md) of the corrected lede, takeaway, section 2 with its figure, conclusion and summary card, with that review's changes (section 1's uniqueness statements restricted to one-component wave functions and, on a further check after publication, to time-reversal-even vectors bilinear in Ψ and its first covariant derivatives alone, since a spinor has further gauge-invariant, time-reversal-even vectors and no symmetry forbids one that uses the external potential; the takeaway): passed, and the two banner items are removed. Not covered: sections 1, 3 and 4 otherwise, numbers and citations.

Banner item added 5 December 2026 at the maintainer's request, on section 1: for a spinor the statement that the
quantum stress is unique up to a multiple of (δ∇² − ∂∂)ρ needs the momentum density to be fixed. With H = −∇²/2 + V, j
+ c∇×(ψ†σψ) is conserved for every c and balances momentum with the stress plus c times the symmetrised curl of the
spin current, a symmetric term not of that form (checked exactly on polynomial spinors).

Reviewed independently on 2026-12-05 (reviews/site-banner9-2026-12-05.md): passed, the identities re-checked
exactly. The review covers this banner item, not the page's other statements, numbers or citations.

2026-12-05, text corrected (draft), section 1: the stress uniqueness is stated with the momentum density fixed as the
current j (the wording asked for in reviews/site-banner9-2026-12-05.md) and, beyond that wording, among stresses
bilinear in Ψ with two derivatives in all and no other field (checked exactly: of the real, rotation-covariant,
symmetric stresses of that kind on a two-component spinor, the identically divergence-free ones are the multiples of
(δ∇² − ∂∂)ρ). The freedom of a spinor's conserved current and the stress change it brings are given. The banner item
goes. The new text is not independently reviewed; `review.status` was not changed.

Reviewed independently on 2026-12-05 (reviews/site-zeroflux2-2026-12-05.md): passed with the changes named there. The
review covers the sentences this text round changed (the citations in them checked against the research code’s
records, not the primary texts), not the page’s other statements, numbers or citations.
