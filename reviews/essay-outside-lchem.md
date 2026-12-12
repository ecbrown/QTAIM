# Independent Review: `essay-outside-lchem` ("What lies outside the chemical Lagrangian — and the path back")

- **Page:** `site/articles/essay-outside-lchem.html` (`slug: essay-outside-lchem`)
- **Reviewed `rfwb` Commit:** `e9c8528` (`spec/chemical-lagrangian.md`, `spec/marginalized-phenomena.md`, `spec/action-principle.md`)
- **Verdict:** **passed**

## 1. Physical Scope & Numerical Scales Audited

1. **Inside $\mathcal{L}_{\mathrm{chem}}$:**
   - Verified positive-energy no-pair projected Dirac electrons ($\Lambda_+\psi = \psi$), species quantum nuclei ($Z_s, M_s, I_s, n_s$, magnetic dipole $\boldsymbol{\mu}_s$ for $I_s \ge 1/2$, electric quadrupole $\mathbf{Q}_s$ for $I_s \ge 1$), and Maxwell field $(\mathbf{E}^2 - \mathbf{B}^2)/(8\pi)$ including $O(1/c^2)$ Breit and Pauli–Fierz cavity QED regimes. **Verdict: exact.**
2. **Phenomena Outside $\mathcal{L}_{\mathrm{chem}}$ & Numerical Constants:**
   - Verified CODATA 2018 scales: pair-creation threshold $2 m_e c^2 = 2/\alpha^2 = 37\,557.73\text{ Ha} \approx 3.76 \times 10^4\text{ Ha}$; Lamb shift $O((\alpha/\pi)(Z\alpha)^4 m_e c^2)$; nuclear excitation scale $\mathrm{keV}\text{–}\mathrm{MeV}$; parity-violation shifts $10^{-19}\text{–}10^{-14}\text{ Ha}$ via $\hat{H}_{\mathrm{PV}} \propto G_F Q_W \gamma^5 n_A(\mathbf{r})$; gravitational-to-Coulomb ratios $G m_p^2 / e^2 \approx 8.1 \times 10^{-37}$ and $G m_e m_p / e^2 \approx 4.4 \times 10^{-40}$. **Verdict: exact.**

## 2. Citations & Markup Audit

- **Citations Checked Against `rfwb/spec/`:** Dirac, *Proc. R. Soc. London A* **123**, 714 (1929) `[record]`; Dyall & Fægri (2007) `[read]`; Sucher, *Phys. Rev. A* **22**, 348 (1980) `[record]`; Visscher & Dyall, *At. Data Nucl. Data Tables* **67**, 207 (1997) `[record]`; Yerokhin & Shabaev, *J. Phys. Chem. Ref. Data* **44**, 033103 (2015) `[read]`; Quack, Seyfang & Wichmann, *Chem. Sci.* **13**, 10598 (2022) `[abstract]`.
- **Findings & Resolution:** Corrected $2 m_e c^2$ rounding (`3.75 × 10^4` $\to$ `3.76 × 10^4 Ha`); updated Lamb shift prefactor, Mössbauer hyperfine vs. isomer shift wording, parity-violation upper range, and CODATA gravitational ratios; corrected `Visscher & Dyall (1997)` tag to `[record]` and added `marginalized-phenomena.md` primary sources; framed `<h1>` and lede as neutral questions; upgraded MathML bold vectors to Unicode Mathematical Bold (`30` `<math>` blocks strict XML valid).

## Realignment (2026-12-11)

The 1.11.0 realignment tells every page of the site in the same four steps: the calculation supplies the fields; the action gives balance laws that hold for every region and does not choose the regions; the selector postulate (the electron number density J0 in the rest frame of the nuclei) fixes the atoms; the atomic properties, closure and L(Omega) among them, are reported as computed. This section records what changed on this page after the verdict above. That verdict applies to the earlier text.

- **Changes:** One paragraph at the start of section 1 says that the chemical Lagrangian is the action of the second of the four steps, that the calculation supplies the fields of its sectors, and that the selector postulate, not the action, fixes the atoms; the first use of "selector postulate" links to the glossary.
- Nothing else changed. The page had no QTAIM, British spelling or body question to correct.
- **sha256:** before this realignment `a66f6fb7c5c1b7d77131e210d13fe3f0ac7d9dc2394b3b3ff65d4474e083f74f`; after `53e81dc8e1471718beb94d78697f64fa3c454fd7299eb9c397d69cf309fea0fc`.
- Self-checks before submission: the preview build reports 0 problems; no pinned drawing was edited; American spelling (an en_US and en_GB dictionary comparison and a stem search); no "wall"; no quotation; no numeric token differs between the old and the new text.
- full review pending: Gemini, after 2026-12-12 20:48 CST, for sha256 `53e81dc8e1471718beb94d78697f64fa3c454fd7299eb9c397d69cf309fea0fc`. The review package is prepared (old and new page, diff, sources, prompt). The page's status is left for the merge.
