# Independent Review: `hehp-bo` ("HeH⁺ within Born–Oppenheimer, in Full-CI Exponential-Type Orbitals")

- **Page:** `tools/research/web/hehp-bo.html` (`slug: hehp-bo`)
- **Computation & Scene:** `tools/research/hehp_bo_eto.py`, `tools/research/_bo_eto_iqa_fast.c`, `build/papers/hehp-bo-eto-2026-12-01/scene-hehp-bo.json`
- **Independent Audit:** Line-by-line Full-CI physics, notation, XML, and benchmark gate audit (`6/6` gates passed, `agreement-hehp-bo.json` passed)
- **Verdict:** **passed**

## 1. Physics, Full-CI Basis, & Benchmark Audit

1. **Pure Singlet Full CI in Prolate-Spheroidal Exponential-Type Orbitals (`0` RHF, `0` GTOs):**
   - Verified two-electron `737`-configuration Singlet Full CI in prolate-spheroidal ETO manifolds ($\sigma, \pi_\pm, \delta_\pm, \phi_\pm$) with variational Löwdin scale optimization across 86 internuclear distances $R \in [0.80, 5.00]\text{ bohr}$ at $\Delta R = 0.05\text{ bohr}$ spacing (with interactive range slider and step controls), locating $R_e = 1.463354\text{ bohr}$ ($E_{\mathrm{BO}}(R_e) = -2.9782932\text{ Ha}$).
   - Verified `G1_pachucki_2012_fci_benchmark`: $\max_R |E_{\mathrm{BO}}(R) - E_{\mathrm{Pachucki}}(R)| = 4.68\times 10^{-4}\text{ Ha}$ against Pachucki (2012) and spectral two-electron repulsion closure $|V_{ee}^{\mathrm{spec}} - V_{ee}| \le 3.06\times 10^{-5}\text{ Ha}$.
   - Verified `G2_kato_nuclear_cusps_He_and_H`: Full-CI ETO natural orbitals reproduce Kato's nuclear cusp slopes $(\partial\bar{\rho}/\partial r_{\mathrm{He}})/\bar{\rho} = -4$ (within $0.080$) and $(\partial\bar{\rho}/\partial r_{\mathrm{H}})/\bar{\rho} = -2$ (within $0.051$ across the covalent window).
2. **Curved Zero-Flux Surface, Bader Virial, & Oviedo IQA vs QTAIM IQA Bridge:**
   - Verified `G3_zero_flux_and_population_closure`: raw unforced population closure $|N(\mathrm{He}) + N(\mathrm{H}) - 2| \le 1.51\times 10^{-8}$ and $|L(\Omega_A)| = |K - G| \le 1.62\times 10^{-6}\text{ Ha}$.
   - Verified `G4_bader_virial_sum_at_equilibrium`: $|(-T^{\mathrm{He}} - T^{\mathrm{H}}) - E_{\mathrm{BO}}(R_e)| = 6.12\times 10^{-8}\text{ Ha}$ at $R_e$, and virial theorem residual $|(E_{\mathrm{vir}}^{\mathrm{He}} + E_{\mathrm{vir}}^{\mathrm{H}} - E_{\mathrm{BO}}) - R\,dE_{\mathrm{BO}}/dR| \le 2.19\times 10^{-7}\text{ Ha}$ across $R$.
   - Verified `G5_greens_theorem_curved_ias_bridge`: broken inversion symmetry produces nonzero interatomic surface flux $\Delta V_{\mathrm{surf}}(\Omega_A) \neq 0$ ($\min |\Delta V_{\mathrm{surf}}| = 4.73\times 10^{-4}\text{ Ha}$ across all 82 bonded points), while independent 6D toroidal Oviedo IQA and 3D Neumann–Poisson QTAIM IQA satisfy $|V_{\mathrm{QTAIM}}(\Omega_{\mathrm{H}}) - (V_{\mathrm{Oviedo}}(\Omega_{\mathrm{H}}) - \Delta V_{\mathrm{surf}}(\Omega_{\mathrm{H}}))| \le 6.99\times 10^{-7}\text{ Ha}$ across all bonded points ($1.90\times 10^{-6}\text{ Ha}$ on $\mathrm{He}$ at $R_e$, $\le 2.74\times 10^{-5}\text{ Ha}$ across $R \in [1.2, 3.0]$, and $\le 3.88\times 10^{-5}\text{ Ha}$ across all 86 points, retiring Oviedo IQA after $\mathrm{H_2^+}$ and $\mathrm{HeH^+}$).
   - Verified `G6_poincare_hopf_mononuclear_and_heterolytic_regimes`: mononuclear $(1,0,0,0)$ topology across compressed $R = 0.80\text{–}0.95\text{ bohr}$ ($\Omega_{\mathrm{He}} = \mathbb{R}^3$, $\Omega_{\mathrm{H}} = \emptyset$) and bonded $(2,1,0,0)$ topology across $R = 1.00\text{–}5.00\text{ bohr}$ dissociating heterolytically to $\mathrm{He(1s^2) + H^+}$ ($N(\mathrm{H}) = 1.49\times 10^{-4}\,e$ at $R = 5.00\text{ bohr}$).

## 2. Notation, Citations, & Markup Audit

- **Notation & Terminology:** Verified 3D density $\mathscr{L}_{\mathrm{BO}}$ vs volume integral $L_{\mathrm{BO}} = \int \mathscr{L}_{\mathrm{BO}}\,d^3\mathbf{r}$, downstairs `BO` subscripts throughout, `Oviedo IQA` alongside `QTAIM IQA`, and pure Full-CI ETO treatment (`0` RHF, `0` GTO, `0` forbidden tokens).
- **Citations & XML:** Verified Bader & Beddall (1972) `[record]`, Bader (1990) `[read]`, Blanco, Martín Pendás & Francisco (2005) `[record]`, Kato (1957) `[record]`, Löwdin (1959) `[record]`, and Pachucki (2012) `[read]`. Strict `ElementTree` XML check passed on all `<math>` and `<svg>` blocks (`0` errors).

Banner item added 5 December 2026 at the maintainer's request: the statement that Schwinger's regional generators,
with boundary deformations, single out the curved zero-flux surface has not been shown; zero flux on every patch is a
condition that defines the atom.

Reviewed independently on 2026-12-05 (reviews/site-banner8-2026-12-05.md): passed. The review covers the banner item
of that date, not the page's other statements, numbers or citations.

2026-12-05, text corrected (draft) in the research source (rfwb 3f61033, branch work/zero-flux-wording): the theory
section no longer says that the regional generators single out the curved zero-flux surface; pairing the conjugate
terms leaves a net flux, and zero flux on every patch is the condition that defines the atom, for which the principle
then holds. The banner item goes, and this change is to be published only together with that source. Not independently
reviewed; `review.status` was not changed.

2026-12-05, further change (draft) in the research source (rfwb fd8a707): the surface-term sentence is limited to a
uniform change of amplitude and a constant factor (the factor is stated on the spacetime-algebra page). Publish with
that source. Not independently reviewed.

Reviewed independently on 2026-12-05 (reviews/site-zeroflux2-2026-12-05.md): passed with the changes named there. The
review covers the sentences this text round changed (the citations in them checked against the research code’s
records, not the primary texts), not the page’s other statements, numbers or citations.

2026-12-05: references to the spine page follow its new title, "Bader's atoms and Schwinger's action principle", in the research source (rfwb cf789ad).
Checked independently (reviews/site-retitle-2026-12-05.md).

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0 (the calculation; the action and its balance laws; the selector and the atoms; the atomic properties). Content or framing changed: Section 1 no longer says that zero flux on every patch "is the condition that defines Bader's curved atomic surface" and that the regional generators "then apply to atoms so defined". It now says that zero flux holds on the boundary of every basin of ρ, that Bader's atom is such a basin and its curved atomic surface is that boundary (ρ the nonrelativistic limit of the selector J⁰ = ψ†ψ), that the generators give balance laws for every region and do not choose the regions, and that for an atom the net flux of ∇ρ vanishes.

- Edits: 32 entries in the page's `edits` list in `site.json` (0 earlier, 32 new), applied to `tools/research/web/hehp-bo.html` of the research code (rfwb 5b9c3c4; source sha256 `5170320b3c182ac6a50b2d37cd6cfbb1d24e724ff31bd3881ff1f49c4c78103c`).
- Edits-list sha256 (compact JSON, UTF-8): `ee4bca823bb47a975306edbaf9abb008208cceb5e38a41ead9ae5ee2e9b865f6`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: full review pending: Gemini, after 2026-12-12 20:48 CST. No reviewer has seen this realignment; no reviewer findings exist yet. The page status is unchanged.
