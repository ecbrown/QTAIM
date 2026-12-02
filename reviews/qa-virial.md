# Independent Review: `qa-virial` ("When does Bader's virial theorem E(Ω_A) = −T(Ω_A) hold, and how does IQA extend it?")

- **Page:** `site/articles/qa-virial.html` (`slug: qa-virial`)
- **Reviewed `rfwb` Commit:** `e9c8528` (`spec/iqa-tutorial.md`, `spec/chemical-lagrangian.md`)
- **Verdict:** **passed**

## 1. Derivations Re-derived Step by Step

1. **Regional Virial Theorem & Diatomic Slater Virial:**
   - Verified $2 T(\Omega_A) + V_{\mathrm{vir}}(\Omega_A) = 0 \implies V_{\mathrm{vir}}(\Omega_A) = -2 T(\Omega_A)$ and $E_{\mathrm{vir}}(\Omega_A) = -T(\Omega_A)$ on every zero-flux basin $\Omega_A$ (Bader 1990 ch. 6).
   - Verified diatomic virial sum $2 T + V = -R(dE/dR)$, giving $\sum_A V_{\mathrm{vir}}(\Omega_A) = V + R(dE/dR)$ and $\sum_A(-T^A) = E + R(dE/dR)$, reducing to exact $\sum_A E_{\mathrm{vir}}(\Omega_A) = E$ at $dE/dR = 0$. **Verdict: exact.**
2. **Euler Homogeneity Conditions & Exact IQA Extensions:**
   - Verified Euler's homogeneous-function theorem $\mathbf{r}\cdot\nabla f = n f$, the five homogeneity conditions underlying $2 T + V = 0$, and exact geometry-independent additivity $\sum_A E^A = E$ for both Martín Pendás's 6D IQA and local 3D Maxwell QTAIM IQA. **Verdict: exact.**

## 2. Numbers, Citations, & Markup Audit

- **Citations Checked Against `rfwb/spec/`:** Bader & Beddall, *J. Chem. Phys.* **56**, 3320 (1972) `[record]`; Bader (1990) ch. 6 `[read]`; Blanco, Martín Pendás & Francisco, *J. Chem. Theory Comput.* **1**, 1096 (2005) `[abstract]`.
- **Findings & Resolution:** Tagged `Bader & Beddall (1972)` as `[record]` separately from `Bader (1990) ch. 6 [read]`; clarified stationary nuclear geometry $-\nabla_A E = \mathbf{F}_A = \mathbf{0}$ and Dirac's mass-shifted kinetic operator; upgraded MathML bold vectors to Unicode Mathematical Bold (`47` `<math>` blocks strict XML valid).
