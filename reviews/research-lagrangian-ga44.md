# Independent Review: `research-lagrangian-ga44` ("The multivector chemical Lagrangian in G_{4+M_F,4+M_F,0|M_B,M_B}: Schwinger–Bader open atoms, Witt bivector virials, and punctured-Maxwell IQA")

- **Page:** `site/articles/research-lagrangian-ga44.html` (`slug: research-lagrangian-ga44`, section: `research`)
- **Independent Reviewer:** `f2578b93-c74f-41e4-b6d2-9d7199852fe7` (`Triple-Stack and Jensen GTO Reviewer`)
- **Verdict:** **passed** (all Pass 1 findings and reproducibility notes remediated and verified in Pass 2)

## 1. Derivations, Benchmarks, & Remediations Verified
1. **Neutral Split Signature & Faraday Square:** Verified $\mathcal{G}_{4+M_F,4+M_F,0\mid M_B,M_B}\cong \mathcal{G}_{4,4,0}\otimes\mathcal{G}_{M_F,M_F,0}\otimes\mathcal{W}_{M_B,M_B}$, West-Coast $(+1,-1,-1,-1,\,+1,-1,\,+1,+1)$ basis ($\dim = 256$), $\frac{1}{8\pi}F^2 = \mathcal{L}_{\text{EM}} + \frac{1}{4\pi}I_4(\mathbf{E}\cdot\mathbf{B})$ (`c_au = 1`, $\mathbf{B}\equiv c\mathbf{B}_{\text{au}}$), and spatial traction $P_{\mathbb{R}^3}[-(1/8\pi)F\mathbf{n}_A F]$ (`1.74e-18` and `3.47e-18` residuals vs `libqtaim.so.1.3.0`).
2. **MTH Polar Spinors, Witt Bivector Virials, & Conformal Dipoles:** Verified $\psi = \rho_0^{1/2}e^{I_4\beta/2}R$ and $\Gamma_e = |\psi_L|^2+|\psi_S|^2 > 0$ across $\beta = \pi/2$ ($\sigma = 0, \omega = 1.5625, \Gamma_e = 1.5625$), associative Witt commutator $[B_A,B_B]=B_{[A,B]}$ (`4.44e-16`), and the full conformal dipole identity $T_{-\mathbf{Y}_0}D_A\tilde{T}_{-\mathbf{Y}_0} = [\mathbf{d}_{\text{raw}}(\Omega_A)-Q(\Omega_A)\mathbf{Y}_0] + Q(\Omega_A)e_o + [\mathbf{d}_{\text{raw}}(\Omega_A)\cdot\mathbf{Y}_0 - \frac{1}{2}Q(\Omega_A)|\mathbf{Y}_0|^2]e_\infty$ preserving conformal norm invariance (`3.12e-17` on $\mathrm{B}_2^-$ half-anions).
3. **Citations, CSS, & XML Audit:** Verified primary Witt/GA citations (`Doran, Hestenes, Sommen, and Van Acker 1993`; `Lasenby, Lasenby, and Doran 2000`; `Doran and Lasenby 2003, §11.3`; `Cioslowski and Karwowski 2001, pp. 101–112 [secondhand]`), provenance tags, `site/article.css` compliance, `14×24×28` `dlopen` `libqtaim_demo_plugin.so` parity (`-0.48911904 Ha`, residual `0.00e+00`), and `0` XML or guardrail errors across all 185 `<math>` blocks and `<svg>`.

2026-12-04, typographic change only: the geometric algebra is now written 𝒢 (U+1D4A2) to distinguish it from the kinetic energy G; no mathematics, numbers, citations or verdicts changed.

2026-12-05, text corrected after this verdict (reviewed the same day, below): the electron density Γ_e as non-negative (zero exactly where the spinor vanishes), and the Klein-horizon statement limited to points with ρ₀ > 0, without the claim that the zero-flux surface never degenerates. `review.status` was not changed.

2026-12-05, further correction (reviewed the same day, below): zero flux is stated as a chosen wall condition rather than generated or selected by the action or the geometric calculus identity (title, description, summary card, section 4 and figure 1). `review.status` was not changed.

2026-12-05, independent review (reviews/site-suite-2026-12-05.md): Γe non-negative, the Klein-horizon statement, and zero flux as a chosen wall condition (title, description, summary card, section 4 and figure 1, recompiled from its source). Passed; the banner item on strict positivity is removed. Not covered: numbers against data, citations and the page's other statements.
