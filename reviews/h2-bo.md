# Independent Review: `h2-bo` ("H₂ and HD within Born–Oppenheimer, in Full-CI Exponential-Type Orbitals")

- **Page:** `tools/research/web/h2-bo.html` (`slug: h2-bo`)
- **Computation & Scene:** `tools/research/h2_bo_eto.py` (`f13da47`), `tools/research/_bo_eto_iqa_fast.c`, `build/papers/h2-bo-eto-2026-12-02/scene-h2-bo.json`
- **Independent Audit:** Subagent `84f4dbb8-4b1a-4eb7-a540-2ee23886491b` line-by-line Full-CI physics, 2-RDM, C17 6D vs 3D Green's theorem, sinc-DVR, notation, XML, and UI audit (`7/7` gates passed, `agreement-h2-bo.json` passed)
- **Verdict:** **passed**

## 1. Physics, Full-CI Basis, 2-RDM Sharing, & Benchmark Audit

1. **Constant-Rank `361`-Configuration Singlet Full CI in Prolate-Spheroidal ETOs (`0` RHF, `0` GTOs):**
   - Verified inversion-adapted $^1\Sigma_g^+$ prolate-spheroidal ETO manifolds ($\sigma, \pi_\pm, \delta_\pm, \phi_\pm, \gamma_\pm$; `min_overlap_sv_ratio = 4.50e-11`, `0` dropped primitives) across `131` geometries $R \in [0.60, 7.00]\text{ bohr}$ at $\Delta R = 0.05\text{ bohr}$ spacing plus variational equilibrium $R_e = 1.401334\text{ bohr}$ ($E_{\mathrm{BO}}(R_e) = -1.17422092\text{ Ha}$) and bond-critical-point Laplacian sign crossing $R^* = 3.389252\text{ bohr}$ ($\nabla^2\rho_b = 0$).
   - Verified `G1_pachucki_2010_variational_fci_benchmark`: strictly variational above all 13 Pachucki (2010, `arXiv:1007.0322` Table IV) benchmarks ($\max_R |E_{\mathrm{BO}} - E_{\mathrm{Pachucki}}| = 3.43\times 10^{-4}\text{ Ha}$, $2.07\times 10^{-6}\text{ Ha}$ at $R = 6.00\text{ bohr}$).
   - Verified `G2_kato_nuclear_cusps_both_protons` and `G3_zero_flux_population_and_kinetic_hermiticity`: Kato spherical cusp slopes within $6.37\times 10^{-3}$ of $-2$ on both nuclei, raw $|N_A + N_B - 2| \le 4.70\times 10^{-10}$, and $|L(\Omega_A)| = |K - G| \le 4.71\times 10^{-10}\text{ Ha}$.
2. **Local 3D Punctured-Maxwell IQA, Bader Virial, & Independent C17 6D Bridge:**
   - Remediated Reviewer `84f4dbb8` Finding #1: replaced algebraic subtraction `W0_vec - s0_vec` with genuinely independent C17 `rfwb_toroidal_cross` + `rfwb_toroidal_self_paneled` 6D pair integrals (`G5_local_3d_iqa_and_greens_theorem_closure`), confirming $|V_{\mathrm{IQA}}(\Omega_A) - (V_{\mathrm{pair}}(\Omega_A) - \Delta V_{\mathrm{surf}}(\Omega_A))| \le 3.96\times 10^{-5}\text{ Ha}$ with $\Delta V_{\mathrm{surf}} = 0.0$ across all 131 geometries.
   - Verified `G4_bader_virial_theorem_and_lowdin_scaling`: $|(E_{\mathrm{vir}}^A + E_{\mathrm{vir}}^B) - E_{\mathrm{BO}}(R_e)| = 7.79\times 10^{-8}\text{ Ha}$ at $R_e$, $|(E_{\mathrm{vir}}^A - E_{\mathrm{IQA}}^A) - \tfrac{1}{2} R\,dE_{\mathrm{BO}}/dR| \le 2.10\times 10^{-5}\text{ Ha}$, and $|dE_{\mathrm{BO}}/dR_{\mathrm{vir}} - dE_{\mathrm{BO}}/dR_{\mathrm{fd}}| \le 2.65\times 10^{-7}\text{ Ha/bohr}$.
3. **2-RDM Pair Probabilities & Sinc-DVR Isotopologues (`H₂`, `HD`, `D₂`):**
   - Verified `G6_2rdm_pair_probabilities_and_homolytic_dissociation`: $|P_0 + P_1 + P_2 - 1| \le 6.01\times 10^{-13}$, $|\lambda(A) + \lambda(B) + \delta(A,B) - 2| \le 3.61\times 10^{-12}$, $\delta(A,B) = 0.84975$ at $R_e$, and smooth homolytic dissociation $P_1(7.00) = 0.99524 \to 1$, $\delta(7.00) = 0.00952 \to 0$.
   - Verified `G7_rovibrational_isotopologues_H2_HD_D2`: Colbert–Miller sinc-DVR gives $D_{0,\mathrm{BO}}(\mathrm{H_2}) = 36057.54\,\mathrm{cm}^{-1}$ vs Pachucki & Komasa (2009, `arXiv:0811.4355` Table II) $36112.59\,\mathrm{cm}^{-1}$ ($55.05\,\mathrm{cm}^{-1}$ variational offset), $D_{0,\mathrm{BO}}(\mathrm{HD}) = 36346.76\,\mathrm{cm}^{-1}$, and $D_{0,\mathrm{BO}}(\mathrm{D_2}) = 36690.84\,\mathrm{cm}^{-1}$.

## 2. Notation, Citations, Markup, & UI Remediations

- **Legendre Transform & Explicit Both-Conjugate Integration by Parts:** Remediated Reviewer Finding #2 in `h2-bo.html:109-145` by writing out $\Pi = \tfrac{i}{2}\Psi^*$, $\Pi^* = -\tfrac{i}{2}\Psi$, $H_{\mathrm{BO}} = \int d^3\mathbf{r}_1 d^3\mathbf{r}_2\,(\Pi\partial_t\Psi + \Pi^*\partial_t\Psi^*) - L_{\mathrm{BO}}$, $-\Psi^*\hat{V}_{\mathrm{BO}}\Psi$ inside $L_{\mathrm{BO}}$, and explicit $(u, dv, du, v)$ and $\nabla_k\cdot\mathbf{u}$ expressions for both $\delta\Psi^*$ and $\delta\Psi$.
- **Terminology, Citations, XML, & Isotopologue UI:** Verified `0` occurrences of `Oviedo`/`Pendás`/`Blanco`/`Proper IQA`/`QTAIM IQA` or banned tokens, downstairs `BO` throughout, `87/87` valid `<math>` XML blocks, aligned static default `rIdx = 17` (`R = 1.4013 bohr (R_e)`), dynamic `H`/`D` SVG nuclear relabelling in `#classic2d` and `#graph2d`, and clean `f13da47` provenance (`0` `-dirty`).

Banner item added 5 December 2026 at the maintainer's request: section 1's statement that the variation of Ψ* and Ψ
identifies the midplane zero-flux surface has not been shown; the midplane has zero flux by mirror symmetry, and zero
flux on every patch is a condition that defines the atom.

Reviewed independently on 2026-12-05 (reviews/site-banner8-2026-12-05.md): passed. The review covers the banner item
of that date, not the page's other statements, numbers or citations.

2026-12-05, text corrected (draft) in the research source (rfwb d80b14d, branch work/zero-flux-wording): section 1
says that the surface term of an amplitude variation is a net flux, that zero flux on every patch is the condition
that defines the atom, and that the midplane satisfies it by mirror symmetry. The banner item goes, and this change is
to be published only together with that source. Not independently reviewed; `review.status` was not changed.

2026-12-05, further change (draft) in the research source (rfwb fd8a707): the surface-term sentence is limited to a
uniform change of amplitude and a constant factor (the factor is stated on the spacetime-algebra page). Publish with
that source. Not independently reviewed.

Reviewed independently on 2026-12-05 (reviews/site-zeroflux2-2026-12-05.md): passed with the changes named there. The
review covers the sentences this text round changed (the citations in them checked against the research code’s
records, not the primary texts), not the page’s other statements, numbers or citations.

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0 (the calculation; the action and its balance laws; the selector and the atoms; the atomic properties). Content or framing changed: Section 1 no longer says that zero flux "is the condition that defines Bader's atom" and that Schwinger's principle "then holds for atoms so defined". It now says that zero flux holds on the boundary of every basin of ρ, that Bader's atom is such a basin (ρ the nonrelativistic limit of the selector J⁰ = ψ†ψ), that the midplane is the basin boundary by mirror symmetry, that the principle gives balance laws for every region and does not choose the regions, and that for an atom the net flux of ∇ρ vanishes.

- Edits: 9 entries in the page's `edits` list in `site.json` (0 earlier, 9 new), applied to `tools/research/web/h2-bo.html` of the research code (rfwb 5b9c3c4; source sha256 `1e7efe08a726662e693621d6bb47a6d5a7c484987665ea61f692c0eb4a3419bb`).
- Edits-list sha256 (compact JSON, UTF-8): `bb564961888dcfda6cfa415f5f20a2901080ddc330953214d8b737b197c70e30`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: full review pending: Gemini, after 2026-12-12 20:48 CST. No reviewer has seen this realignment; no reviewer findings exist yet. The page status is unchanged.
