# Independent Review: `research-bader-keith` ("Shoring up Bader and Keith: analytical zero-flux surface transport, asymptotic outer-cone closure, and magnetic response from CSGT to four-component Dirac")

- **Page:** `site/articles/research-bader-keith.html` (`slug: research-bader-keith`, section: `research`)
- **Independent Reviewer:** `b7b2004c-3d8d-4fb9-bb48-9a33337ab7c3` (`Research Papers Independent Reviewer`)
- **Verdict:** **passed** (all reviewer findings remediated and verified)

## 1. Derivations, Benchmarks, & Remediations Verified
1. **Analytical Melnikov zero-flux surface transport (`(B1)`, `(T2)`, `(P1)`):** Verified $u_b = -\partial_3\rho^{(1)}(\mathbf{r}_b)/\lambda_3$, $\|\nabla\rho^{(0)}\|\,du/dl + H_{nn}(l)u(l) = -\partial_n\rho^{(1)}(l)$, initial slope $-\delta\mathbf{u}_3 - \mathbf{K}\delta\mathbf{r}_b^\parallel$, and $\mathrm{H_2^+}$ ($R = 2.00\text{ bohr}$) $|dN_A/dF_z| = 3.8729948\text{ a.u.}$.
2. **Asymptotic solid-angle outer-cone closure:** Verified $q(\Omega_A) = \frac{1}{4\pi}\sum_{B\ne A}\int_{S_{AB}}\mathbf{E}\cdot\mathbf{n}_A\,dS + Q_{\mathrm{mol}}(\omega_\infty^A/4\pi)$, $O(R_\infty^{-1})$ decay of outer-sphere $\mathbf{S}_{\mathrm{IQA}}/(8\pi)$, and equilibrium $\mathrm{HeH^+}$ ($R_e = 1.4634\text{ bohr}$) bridge closure $1.90\times 10^{-6}\text{ Ha}$.
3. **Minimal coupling `(I1)` & Aharonov–Bohm circulation:** Remediated sign of electron ($q = -1$, $\mathbf{D} = \nabla + (i/c)\mathbf{A}$) AB circulation to $\oint \mathbf{v}_{\mathrm{Bohm}}\cdot d\mathbf{l} = 2\pi(m + \Phi/\Phi_0)$ (`ab_ring.py`), distinguished probability current $\mathbf{j}$ from electric charge current $\mathbf{J}_{\mathrm{el}} = -\mathbf{j}$, and qualified off-axis 3D $\mathrm{H_2^+}$ saddle splitting vs nondegenerate two-path AB ring nodal destruction.
4. **CSGT to 4c Dirac $\Lambda_-$ diamagnetism & Citations:** Fixed SVG Pauli paramagnetic factor to `(1/c) A · p`, corrected Keith & Bader (1996) citation to *Can. J. Chem.* **74**, 185 (1996) `[abstract]`, and added Aucar et al. (1999) `[record]` and Komorovský et al. (2008) `[record]`. Strict `ElementTree` XML check passed (`0` errors).
