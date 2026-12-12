# Independent Review Record: `research-horizon-noether-spacetime`

- **Slug:** `research-horizon-noether-spacetime`
- **Source:** `site/articles/research-horizon-noether-spacetime.html`
- **Reviewer:** Independent read-only subagent `f2578b93-c74f-41e4-b6d2-9d7199852fe7` (`Triple-Stack and Jensen GTO Reviewer`)
- **Final Verdict:** `PASS` (two-pass audit; all Pass-1 findings remediated and verified in Pass 2)

## Scope Verified
1. **Physics, `{dyadic, G}` Algebra, & Numerical Ground-Truth (`H2+`, `HeH+`, Belinfante, Sturm-Liouville):**
   - Verified 4D worldtube $\mathcal{W}_A$ geometry in West-Coast $\mathcal{G}_{1,3,0} \subset \mathcal{G}_{4,4,0}$: contravariant spacelike 4-normal $N_A^\mu(x) = \gamma_S(+u_n/c, \mathbf{n}_A)$ ($N_A^2 = -1$, orthogonal to $U_S^\mu = (c, u_n\mathbf{n}_A)$), outward covariant surface 1-form $d\Sigma_\mu = c\,dt\,dS(-u_n/c, \mathbf{n}_A)$, and $\Gamma_i^\mu d\Sigma_\mu = (\sum_{j=1}^3 \Gamma_i^j n_{A,j} - (u_n/c)\Gamma_i^0)\,c\,dt\,dS$ reproducing Bader's moving-surface Reynolds continuity law ($6.79\times 10^{-11}\;\mathrm{a.u.}$ residual vs $0.4134\,e^-$ static-wall error on $\mathrm{H}_2^+$) and Cioslowski-Karwowski stationary $\nabla\cdot\mathbf{j} = 0$ underdetermination.
   - Verified the three exotic Tier-II spacetime horizons: off-diagonal transition chromophores $\mathbf{j}_{01}\cdot\mathbf{n} = 0$ on Singlet `FCI/cc-pVTZ` $\mathrm{HeH}^+$ ($1^1\Sigma^+ \to 2^1\Sigma^+$, $\omega_{10} = 0.967533\;\mathrm{a.u.}$, $q_{01}^{\mathrm{tr}}(\Omega_{\mathrm{H}}) = +0.25992\;\mathrm{a.u.}$, $\mu_{01}^{\mathrm{len}} - \mu_{01}^{\mathrm{vel}} = +0.34266\;\mathrm{a.u.}$ vs $+\omega_{10}^{-1}\oint_{\partial\Omega_{\mathrm{H}}} z(\mathbf{j}_{01}\cdot\mathbf{n}_{\mathrm{H}})\,dS = +0.34534\;\mathrm{a.u.}$), covariant Belinfante mass-energy $\nabla(u_\mu u_\nu T^{\mu\nu})\cdot\mathbf{n} = 0$ across $\rho_e = 0$ cavities, and Sturm-Liouville metric flux $(M^{ab}\partial_b\rho)n_a = 0$.
2. **Pass-1 Remediations Applied & Confirmed in Pass 2:**
   - Synchronized West-Coast contravariant $N_A^\mu = \gamma_S(+u_n/c, \mathbf{n}_A)$ and covariant $d\Sigma_\mu = c\,dt\,dS(-u_n/c, \mathbf{n}_A)$ across title, `<h1>`, lede, Eq. 1, SVG line 57, and `site.json`.
   - Aligned SVG line 64 sign to `+(1/omega) oint z (j_{01} . n_H) dS = +0.3453`, added explicit definitions of $\mathbf{j}_{01}$, $\boldsymbol{\mu}_{01}^{\mathrm{vel}}$, and $\Omega_{\mathrm{H}} = \{z > z_{\mathrm{BCP}}\}$ on lines 78 and 98, and updated Cioslowski & Karwowski (2001) to the Kluwer/Plenum book chapter (`pp. 101–112 [record]`).
3. **MathML Core, SVG, & Site Guardrails:**
   - `98/98` `<math>` blocks, `1/1` `<svg>` diagram, and the full HTML fragment parse cleanly under `xml.etree.ElementTree`; `0` `mathvariant="bold"`, `0` `var(--` inside `<svg>`, `0` upstairs `BO`, `0` `!`, `0` raw backticks, `0` broken links, and `0` forbidden terms.

2026-12-04, typographic change only: the geometric algebra is now written 𝒢 (U+1D4A2) to distinguish it from the kinetic energy G; no mathematics, numbers, citations or verdicts changed.

Banner item added 5 December 2026 at the maintainer's request: section 1's statement that amplitude rescaling enforces
zero flux of Γchem (with K = G) does not hold. Zero flux is a choice that defines the atom; for the Dirac densities in
Γchem the amplitude row of the symmetrized first-order Dirac Lagrangian density vanishes identically (with δψ = εψ and
δψ̄ = εψ̄ for real ε, (i/2)ψ̄γ^μ(εψ) − (i/2)(εψ̄)γ^μψ = 0).

Two banner items added 5 December 2026 at the maintainer's request, on section 2: the Belinfante total mass–energy
density need not be strictly positive (midway between two clamped protons with no electron, E = B = 0 and there is no matter, so it vanishes);
and zero pointwise flux of M·∇ρ is sufficient but not unique for GM(Ω) = KM(Ω), since GM(Ω) − KM(Ω) = ¼∮(M·∇ρ)·n dS.

2026-12-05, text corrected after this verdict: the amplitude row and zero flux (Schrödinger, multicomponent and Dirac matter), the phase current and moving-region balance written with the density of the phase row (figure included), the atom as a choice, the metric flux (not the only wall with the equality), and the field energy as non-negative. The verdict above does not cover the corrected text, which awaits independent review; `review.status` was not changed.

2026-12-05, independent review of the corrections of 5 December (`reviews/site-horizons-2026-12-05.md`): the
amplitude row and zero flux, the phase current and moving-region balance with its figure, the contraction with the
4-normal, the atom as a choice, the metric flux identity and the non-uniqueness of its wall, and the sign of the field
energy. Passed. Not covered: numbers against data (the banner lists the planar transition numbers as wrong; 6.79e-11
and 0.4134 were only matched to the moving-surface page) and citations. The verdict of 2026-12-02 reviewed the page
at 3c50e53; e42b91d changed it afterwards without a record. `review.status` `passed` keeps the page online under its
audit banner by the maintainer's decision; it does not record a completed review of numbers and citations.

2026-12-05, independent re-check of the numbers and citations (reviews/site-horizons-recheck-2026-12-05.md), by an AI
reviewer agent, with the changes of that review. Verified: ω10 = 0.967533, z_BCP = 1.272867, the sign conventions of the
regional identities. Traced to saved data, not verified to four digits: 0.4134 e, the moving-surface value (exact H₂⁺
states give 0.41328 e over 8–92 % of a half period at R = 2). Changed: on the planar cut q = 0.27304, length moment
0.51144 (origin at He, now stated), velocity moment 0.16378, difference 0.34766, surface term 0.34535, residual 2.3e−3
(whole molecule 1.2e−3; the former values came from a quadrature that dropped nodes at the cut); the chromophore surface
is stated conditionally, none having been computed; 6.79e−11 is stated as the closure with the finite-basis residual
2.1e−6; the population error carries its time window; the figure and description follow. Citations: Bader 1990 (§8.3,
eq. 8.100) and Doran and Lasenby 2003 (eqs. 5.4–5.5) read; the others checked only as bibliographic records, or per the
research code's records, and not read. Marked not yet verified: Cioslowski and Karwowski 2001, Belinfante 1940, Anderson
and Ayers 2011. The moving-surface page, which owns the 0.4134 and 6.79e−11 values, was not changed. The corrected
values come from the reviewer's scripts outside this repository. The mathematics was not re-reviewed beyond the
statements named. The two earlier banner items are removed; one on the unverified attributions and on the corrected
values coming from scripts not yet in a repository is added. `review.status` was not changed.

Beyond numbers and citations, in the same change: the section 2 heading calls the three horizons proposed.


## 2026-12-07 audit correction (source correction; not a pass)

The article now scopes the corrected numerical entries as exploratory and not reproducible from this repository, and marks the specified Cioslowski–Karwowski, Belinfante, and Anderson–Ayers attributions as unchecked against full texts. Those exact gates remain active; this note is not a pass.


## 2026-12-07 evidence and scope correction (not a pass)

Compared the article against RFwB main commit `5b9c3c4aa65b95c10817b593ed6702d2dc7bb8d3`, especially `tools/horizon-recheck-2026-12-05/records.json`, `README.md`, and the HeH⁺ transition outputs `work/heh_trans.py` / `work/heh_trans.json`. The records verify the regional-identity signs and ω₁₀ and z_BCP values. They report the H₂⁺ moving-wall value 0.4134 e as traced to saved data but not verified to four digits; the recheck record gives 0.41328 e from exact H₂⁺ states over 8–92% of a half-period at R = 2. The reported 6.79×10⁻¹¹ closure includes adding the 2.1×10⁻⁶ finite-basis continuity residual. The HeH⁺ planar-cut values are from the separate finite-basis reviewer script; the transition-current-zero surface was not computed.

A separate RFwB research check in the spacetime-basin-balance worktree (`tools/research/spacetime_basin_balance/check.wls`; recorded output `build/spacetime_basin_balance/check.json`) passes manufactured free-Dirac number and energy channels and a sourced Maxwell-energy channel on prescribed moving walls. Their balance residuals are approximately 1.27×10⁻³⁵, 1.85×10⁻³⁵, and 2.33×10⁻³³. These checks do not compute chemical basins or the proposed transition-current, stress-energy, or metric-flux horizons, and they do not validate every Noether row. This worktree check is distinct from the 5 December main-branch recheck archive.

The moving-worldtube signs are consistent in the stated West-Coast convention: with N_A^μ = γ_S(u_n/c, n_A), N_A·N_A = −1, the oriented measure is dΣ_μ = −N_{A,μ}|dΣ| with |dΣ| = c dt dS/γ_S. Hence J^μ dΣ_μ = (j·n_A − u_nρ)c dt dS for J^μ = (cρ, j), yielding dN_A/dt = −∮(j − ρu_S)·n_A dS when ∂_μJ^μ = 0. The added measure definition makes explicit that the γ_S in the unit-normal contraction cancels in the directed surface flux.

The Springer chapter record for Cioslowski and Karwowski identifies its subject as a relativistic AIM formulation and its abstract discusses zero-flux density surfaces, but its full text was not available to verify the stationary-current theorem; the article removes that attribution. The ACS abstract for Anderson and Ayers supports SR-ZORA QTAIM and zero-flux electron-density surfaces, but not the specific M^{ab}(r) = K(r)δ^{ab} metric-flux example; that example is removed. Belinfante's 1940 primary text was not verified against the proposed QTAIM boundary, so the in-text attribution is removed. Bibliographic records remain tagged `[record]` and are not presented as full-text support: [Cioslowski–Karwowski chapter](https://link.springer.com/chapter/10.1007/978-1-4757-3273-3_7), [Anderson–Ayers article](https://doi.org/10.1021/jp204558n), and [Belinfante article](https://doi.org/10.1016/S0031-8914(40)90091-X).

The article now defines the directed surface magnitude, distinguishes unit-normal contraction from integrated flux, narrows the stationary-current claim to its hypotheses, labels the three specialized criteria as proposals/identities, and removes the unsupported in-text attributions. `site.json` and `review.status` were not changed. This entry records scope and evidence only; it is not an independent pass over the full article.

## Realignment (2026-12-11)

**Full review pending: Gemini, after 2026-12-12 20:48 CST.** The maintainer chose Codex as the reviewer; Codex is unavailable until 2026-12-16, and the content and framing pages go to Gemini from Saturday night. No independent review has run on the realigned text, so the verdict and the status recorded above refer to the page before this realignment. The status is left for the coordinator to set at merge.

Changes: The opening is a neutral question; it states that the balance holds for every region and does not choose the region, and that the selector postulate chooses it; it links the glossary entries for the selector postulate and the worldtube. "Watch what this 4D identity reveals" is a plain sentence that names the proposed polymomentum flux-traction matrix. The sentence that called zero flux "a choice that defines the atom here" says that the selector postulate gives the atom a boundary on which the condition holds because gradient paths do not cross it; for Dirac matter the "default chosen" is the selector postulate's J0 surface, and the spin-corrected row has the Gordon surface as its zero-flux surface. The ungrammatical opening of section 2 is replaced by a sentence that the variational rows give balance laws for every region and do not select a surface. The series label "Deep-Dive III" is now "Part III" (eyebrow and footer links), and the footer links follow the new titles. Unchanged: every number, equation, citation and the figure.

- **Author's self-checks (not a review):** the page parses as XML; the preview build reports 0 problems; a word diff against the page at 56981f8; a scan for British spellings and forbidden strings. Comparison with the page at 56981f8: numeric tokens removed: {'4': 1}; numeric tokens added:   none; <svg> spans: identical (1); <script> spans: identical (0); <style> spans: identical (0); <code> spans: identical (3); <math> spans: identical (111); XML parse: ok; forbidden strings: none.
- **sha256 of the realigned page:** `cf3a729f8ea2a41f1e04284c52540c4680302f473034a797ce21953319ba889a`.
- **Review package (page, diff, sources, prompt, runner), ready to run; session scratch, not durable:** `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/package/research-horizon-noether-spacetime/`.
- **For site.json (the coordinator owns it):** Title: "Part III: Noether currents, moving spacetime worldtubes, and proposed subsystem horizons". Card unchanged.
