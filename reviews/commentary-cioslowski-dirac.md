# Independent Review: `commentary-cioslowski-dirac` ("The Cioslowski–Karwowski Dirac boundary problem and four complementary resolutions")

- **Page:** `site/articles/commentary-cioslowski-dirac.html` (`slug: commentary-cioslowski-dirac`)
- **Reviewed `rfwb` Specs:** `spec/action-principle.md` `(I3)–(I4)`, `spec/novelty.md` (candidate 6 & relativistic table), `spec/fock-functor.md` §2.5, `spec/bohmian-madelung.md` §1.2–1.3
- **Verdict:** **passed**

## 1. Derivations & Literature Balance Re-derived Step by Step

1. **Introduction (Cioslowski–Karwowski Theorem & Bär–Strohmaier Unique Continuation):**
   - Verified symmetrized 4c Dirac Lagrangian density $\mathscr{L}_D$, step-by-step regional integration by parts yielding $\mathscr{L}_D = 0$ pointwise on shell and stationary current conservation $\nabla\cdot\mathbf{j} = 0 \implies \oint_{\partial\Omega_A}\mathbf{j}\cdot\mathbf{n}_A\,dS = 0$ on every closed surface, and Bär–Strohmaier (2001) unique continuation with Compton boundary collar $2\|P_-\Theta_{\Omega_A}\psi\| \sim \sqrt{\lambda_C}$ ($\lambda_C = 1/c \approx 7.30 \times 10^{-3}\text{ bohr}$). **Verdict: exact.**
2. **Resolution 1 (Two-Component `X2C` / `ZORA` Folding):**
   - Verified `SR-ZORA` kinetic difference $G_{\mathrm{ZORA}}(\Omega_A) - K_{\mathrm{ZORA}}(\Omega_A) = \frac{1}{4}\oint_{\partial\Omega_A} K(\mathbf{r})(\nabla\rho_{\mathrm{2c}}\cdot\mathbf{n}_A)\,dS$ with $K(\mathbf{r}) > 0$ (Anderson & Ayers 2011), unitary picture-change accounting $U^\dagger\hat{\Theta}_{\Omega_A}U$, and candid attribution of spin–orbit conventions (Pilmé et al. 2014; Anderson & Ayers 2018 `[abstract]`). **Verdict: exact.**
3. **Resolutions 2, 3, & 4 (Squared Dirac / Dirac–Kähler, Hestenes STA Madelung Connection, & Fock/Maxwell Open Systems):**
   - Verified Kramers–Feynman–Gell-Mann squared Dirac identity $[\boldsymbol{\pi}^2 - \frac{1}{c}\boldsymbol{\Sigma}\cdot\mathbf{B} + \frac{i}{c}\boldsymbol{\alpha}\cdot\mathbf{E}]\psi = c^{-2}[(E_{\mathrm{rel}} + \varphi)^2 - c^4]\psi$ and Zapata-Escobar & Maldonado (2025–2026) context.
   - Verified conformal Madelung connection $A_k^{\mathrm{Mad}} = -(\partial_k\ln\rho)E_{\mathrm{dil}} + \Omega_k$ isolating osmotic $\mathbf{n}_A\cdot\mathbf{u}_{\mathrm{osm}} = 0 \iff \nabla\rho\cdot\mathbf{n}_A = 0$ and Lorentz factor $|J|/(\psi^\dagger\psi) = \sqrt{1 - v_{\mathrm{Bohm}}^2/c^2}$.
   - Verified finite Gaussian nuclear profiles $n_s$ replacing $r_A^{\gamma - 1}$ point singularities, Fock algebra vs. Furry state distinction, and local Maxwell $(\mathbf{E}^2 - \mathbf{B}^2)/(8\pi)$ partitioning. **Verdict: exact.**

## 2. Tone, Citations, & Markup Audit

- **Tone & Style:** Reserved, collegial, generous to colleagues (`0` exclamation marks, `0` first names in prose, plain `calculus`, downstairs `BO`).
- **Markup Audit:** Strict `ElementTree` XML validation passed on all `<math>` and `<svg>` blocks (`0` errors).
