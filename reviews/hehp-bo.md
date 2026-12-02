# Independent Review: `hehp-bo` ("HeH⁺ within Born–Oppenheimer, in Full-CI Exponential-Type Orbitals")

- **Page:** `tools/research/web/hehp-bo.html` (`slug: hehp-bo`)
- **Computation & Scene:** `tools/research/hehp_bo_eto.py`, `tools/research/_bo_eto_iqa_fast.c`, `build/papers/hehp-bo-eto-2026-12-01/scene-hehp-bo.json`
- **Independent Audit:** Line-by-line Full-CI physics, notation, XML, and benchmark gate audit (`6/6` gates passed, `agreement-hehp-bo.json` passed)
- **Verdict:** **passed**

## 1. Physics, Full-CI Basis, & Benchmark Audit

1. **Pure Singlet Full CI in Prolate-Spheroidal Exponential-Type Orbitals (`0` RHF, `0` GTOs):**
   - Verified two-electron `737`-configuration Singlet Full CI in prolate-spheroidal ETO manifolds ($\sigma, \pi_\pm, \delta_\pm, \phi_\pm$) with variational Löwdin scale optimization across 10 internuclear distances $R \in [0.80, 5.00]\text{ bohr}$, locating $R_e = 1.463354\text{ bohr}$ ($E_{\mathrm{BO}}(R_e) = -2.9782932\text{ Ha}$).
   - Verified `G1_pachucki_2012_fci_benchmark`: $\max_R |E_{\mathrm{BO}}(R) - E_{\mathrm{Pachucki}}(R)| = 4.68\times 10^{-4}\text{ Ha}$ against Pachucki (2012) and spectral two-electron repulsion closure $|V_{ee}^{\mathrm{spec}} - V_{ee}| \le 2.25\times 10^{-5}\text{ Ha}$.
   - Verified `G2_kato_nuclear_cusps_He_and_H`: Full-CI ETO natural orbitals reproduce Kato's nuclear cusp slopes $(\partial\bar{\rho}/\partial r_{\mathrm{He}})/\bar{\rho} = -4$ (within $0.079$) and $(\partial\bar{\rho}/\partial r_{\mathrm{H}})/\bar{\rho} = -2$ (within $0.048$ across the covalent window).
2. **Curved Zero-Flux Surface, Bader Virial, & Oviedo IQA vs QTAIM IQA Bridge:**
   - Verified `G3_zero_flux_and_population_closure`: raw unforced population closure $|N(\mathrm{He}) + N(\mathrm{H}) - 2| \le 1.02\times 10^{-8}$ and $|L(\Omega_A)| = |K - G| \le 1.62\times 10^{-6}\text{ Ha}$.
   - Verified `G4_bader_virial_sum_at_equilibrium`: $|(-T^{\mathrm{He}} - T^{\mathrm{H}}) - E_{\mathrm{BO}}(R_e)| = 6.12\times 10^{-8}\text{ Ha}$ at $R_e$, and virial theorem residual $|(E_{\mathrm{vir}}^{\mathrm{He}} + E_{\mathrm{vir}}^{\mathrm{H}} - E_{\mathrm{BO}}) - R\,dE_{\mathrm{BO}}/dR| \le 2.19\times 10^{-7}\text{ Ha}$ across $R$.
   - Verified `G5_greens_theorem_curved_ias_bridge`: broken inversion symmetry produces nonzero interatomic surface flux $\Delta V_{\mathrm{surf}}(\Omega_A) \neq 0$ ($\min |\Delta V_{\mathrm{surf}}| = 4.73\times 10^{-4}\text{ Ha}$ across bonded points), while independent 6D toroidal Oviedo IQA and 3D Neumann–Poisson QTAIM IQA satisfy $|V_{\mathrm{QTAIM}}(\Omega_A) - (V_{\mathrm{Oviedo}}(\Omega_A) - \Delta V_{\mathrm{surf}}(\Omega_A))| \le 6.11\times 10^{-6}\text{ Ha}$ across the covalent window ($1.90\times 10^{-6}\text{ Ha}$ at $R_e$) and $\le 3.88\times 10^{-5}\text{ Ha}$ across the full scan.
   - Verified `G6_poincare_hopf_mononuclear_and_heterolytic_regimes`: mononuclear $(1,0,0,0)$ topology at compressed $R = 0.80\text{ bohr}$ ($\Omega_{\mathrm{He}} = \mathbb{R}^3$, $\Omega_{\mathrm{H}} = \emptyset$) and bonded $(2,1,0,0)$ topology for $R \ge 1.00\text{ bohr}$ dissociating heterolytically to $\mathrm{He(1s^2) + H^+}$ ($N(\mathrm{H}) = 1.49\times 10^{-4}\,e$ at $R = 5.00\text{ bohr}$).

## 2. Notation, Citations, & Markup Audit

- **Notation & Terminology:** Verified 3D density $\mathscr{L}_{\mathrm{BO}}$ vs volume integral $L_{\mathrm{BO}} = \int \mathscr{L}_{\mathrm{BO}}\,d^3\mathbf{r}$, downstairs `BO` subscripts throughout, `Oviedo IQA` alongside `QTAIM IQA`, and pure Full-CI ETO treatment (`0` RHF, `0` GTO, `0` forbidden tokens).
- **Citations & XML:** Verified Bader & Beddall (1972) `[record]`, Bader (1990) `[read]`, Blanco, Martín Pendás & Francisco (2005) `[record]`, Kato (1957) `[record]`, Löwdin (1959) `[record]`, and Pachucki (2012) `[read]`. Strict `ElementTree` XML check passed on all `<math>` and `<svg>` blocks (`0` errors).
