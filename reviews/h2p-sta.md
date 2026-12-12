# Independent Review: `h2p-sta` ("Where Bader's atoms live for a Dirac electron")

- **Page:** `tools/research/web/h2p-sta.html` (`slug: h2p-sta`)
- **Scene & Data:** `build/papers/sta-h2p-2026-11-30/scene-sta.json`, `h2p_sta.json`, `gates.json`, `dirac_crosscheck.json`, `rstar_checks.json`
- **Reviewed `rfwb` Commits:** Solver & data `201591b` / `4d94101`; scene & page after resolution of all blocking findings `3062a56` (`05121e0`)
- **Verdict:** **passed**

## 1. Derivations Re-derived Step by Step

1. **Restricted Kinetic Balance (RKB) Two-Centre Dirac–Coulomb Operator (`dirac2c.py`):**
   - Verified closed-form $\boldsymbol{\sigma}\cdot\nabla$ action on two-centre Slater spinor primitives $w_a z^b r^k e^{-\zeta r}$ for both Kramers partners $m_j = +\tfrac{1}{2}$ and $m_j = -\tfrac{1}{2}$, associated Legendre and radial normalizations, prolate-spheroidal $\ln(\lambda - 1) \times \operatorname{atanh}(\mu)$ quadrature Jacobians, and Dyall's modified Dirac generalized eigenproblem with mass-gap midpoint branch cut $E > -c^2$ ($E_{\mathrm{Dirac}} > 0$). **Verdict: exact.**
2. **Spacetime Algebra ($G_{1,3,0}$, West Coast) Bilinears, Analytic Derivatives, & Symmetry:**
   - Re-derived analytic values, gradients, and Hessians for all eight fields: $J^0 = \psi^\dagger\psi$, $\sigma = \bar{\psi}\psi$, $\omega = \bar{\psi} i \gamma^5 \psi = -2\operatorname{Im}(L^\dagger S)$, proper density $|J| = \sqrt{(J^0)^2 - |\mathbf{j}|^2/c^2} = \sqrt{\sigma^2 + \omega^2}$ (Fierz identity), spatial current $\mathbf{j} = c\,\psi^\dagger\boldsymbol{\alpha}\psi$, and Doran–Lasenby chiral angle $\beta_{\mathrm{DL}} = -\operatorname{atan2}(\omega, \sigma)$.
   - Verified cylindrical symmetry along the internuclear axis $s = 0$ ($\mathbf{j} = \mathbf{0} \implies |J| = \psi^\dagger\psi$, while $\omega \ne 0$ off the midplane) and $\sigma_{1/2g}$ inversion parity $\beta P = +1$ across the midplane $t = 1$ ($\omega = \beta = 0$ on $t = 1$ so $|J| = \bar{\psi}\psi$ where $\sigma > 0$, and $\psi_S(\mathbf{r}_b) = \mathbf{0}$ at the midpoint so all three densities share $Z^{-3}\rho_b$ while splitting in $Z^{-5}\nabla^2\rho_b$).
   - Verified Kramers closed-shell pairing: summing $\psi_+$ and $\mathcal{T}\psi_+$ cancels $\mathbf{j}$ and $\omega$ so $|J_{\mathrm{pair}}| = J^0_{\mathrm{pair}}$, whereas $\sigma_{\mathrm{pair}} = J^0_{\mathrm{pair}} - 4|S_+|^2$ remains smaller wherever $S_+ \ne 0$. **Verdict: exact.**
3. **Regional Dirac Action & Zero-Flux Convention (`I3`):**
   - Re-derived on-shell vanishing of the symmetric first-order Dirac Lagrangian density $\mathcal{L}_D(\mathbf{r}) \equiv 0$ and the boundary current variation, confirming that 4-component zero-flux basins of $|J|$, $\psi^\dagger\psi$, and $\bar{\psi}\psi$ are distinct candidate definitions whose differences scale as $O(Z^2\alpha^2)$. **Verdict: exact.**

## 2. Numbers Checked Against Data & Independent Reference

- **Gates 0–9 (`gates.json`, `dirac_crosscheck.json`):**
  - Analytic gradients/Hessians vs central differences: worst relative difference $8.1 \times 10^{-10}$.
  - One-centre point nucleus vs exact $c^2(\gamma - 1)$: $+5.5 \times 10^{-11}$ ($Z = 92$) to $+7.5 \times 10^{-10}$ ($Z = 1$); Visscher–Dyall Gaussian nucleus vs DOP853 shooting (`radial_1s`) agrees to $4 \times 10^{-10}$ ($Z = 92$ shift $+7.0389836$ vs $+7.0389832$ Ha).
  - `DIRAC` `.ONESYS` cross-check (`Z = 1, 20, 50, 92`, Gaussian nuclei): dimer energy within $2.7 \times 10^{-8}$ to $9.1 \times 10^{-8}$ relative; 10-point $\psi^\dagger\psi$ within $4.6 \times 10^{-4}$.
  - Independent PySCF 4-component RKB spinor cross-check (`int1e_spnucsp_spinor`) independently reproduced $E_{\mathrm{Dirac}}$ and all six pointwise bilinears (`charge`, `scalar`, `proper`, `omega`, `beta`, `j_phi`) on and off the axis at $Z = 1, 20, 50, 92$.
- **All 60/60 `(Z, model, density)` `R*` roots & Lengyel collars:**
  - Verified at $Z = 92$ (point): $Z R^* = 4.40$ ($\psi^\dagger\psi$), $4.87$ ($|J|$), $5.79$ ($\bar{\psi}\psi$), exceeding the extended-basis (`d8 f6 g3`) spread ($\le 0.019$) by $25\times$–$73\times$.
  - `agreement-sta.json` passes across all 180 view combinations (`max_abs_difference_bohr = 0.0`, moved-frame motor invariance $1.12 \times 10^{-14}$).

## 3. Citations & Findings Resolution

- Checked Doran & Lasenby (2003) ch. 8 eqs. (8.20), (8.67)–(8.83), Visscher & Dyall (1997), and `spec/action-principle.md` / `spec/novelty.md` tags (`(abstract)` qualifiers added for unread/abstract-only relativistic QTAIM papers, and scalar ZORA $\mathbf{p}\cdot K(\mathbf{r})\mathbf{p}$ distinguished from spin–orbit $\boldsymbol{\sigma}\cdot\mathbf{p} K(\mathbf{r})\boldsymbol{\sigma}\cdot\mathbf{p}$).
- All seven Part-A blocking findings (`A1` axis vs midplane $\omega,\beta$ symmetry and axisymmetric $\beta$ canvas, `A2` closed-shell Kramers Fierz statement, `A3` Gate 6/8/9 JSON bindings with zero numeric fallback literals, `A4` Brent endpoint jitter vs fixed-basis smoothness and unsigned zero formatting, `A5` scaled `Z z` graph scale bar and labels, `A6` clean `3062a56` provenance with zero `-dirty` strings, and `A7` scalar ZORA operator & `[abstract]` tags) were verified resolved on `rfwb` `3062a56`.

- **Post-Remediation Audit (`rfwb 698e6b2`):** Standardized `[record]`/`[read]` tags on Hestenes (1966, 1973), Doran & Lasenby (2003), Kutzelnigg (1989), Visscher & Dyall (1997), and Dyall & Fægri (2007), and updated `#links` to relative site slugs.

Banner item added 5 December 2026 at the maintainer's request: the introduction's statement that Schwinger's regional
variation singles out the zero-flux surface of Schrödinger mechanics has not been shown. On shell the density is
−¼∇²ρ, whose integral is a net flux; zero flux on every patch is a condition that defines the atom.

Reviewed independently on 2026-12-05 (reviews/site-banner8-2026-12-05.md): passed. The review covers the banner item
of that date, not the page's other statements, numbers or citations.

2026-12-05, text corrected (draft) in the research source (rfwb 3f61033, branch work/zero-flux-wording): the
introduction no longer says that the regional variation singles out the zero-flux surface; pairing the conjugate terms
leaves a net flux, and zero flux on every patch is the condition that defines the atom, for which the principle then
holds. The banner item goes, and this change is to be published only together with that source. Not independently
reviewed; `review.status` was not changed.

2026-12-05, further change (draft): the two sentences outside the introduction named in the independent check of 5
December (reviews/site-banner8-2026-12-05.md) are corrected in rfwb 2ff5554, which holds the earlier changes too;
publish with that source. Not independently reviewed.

2026-12-05: the research source of these drafts is rfwb da24086 (branch work/zero-flux-wording), which separates the
consequence about the boundary term from the attribution; publish with it. Not independently reviewed.

2026-12-05, further change (draft) in the research source (rfwb fd8a707): the surface-term sentence is limited to a
uniform change of amplitude and a constant factor (the factor is stated on the spacetime-algebra page). Publish with
that source. Not independently reviewed.

Reviewed independently on 2026-12-05 (reviews/site-zeroflux2-2026-12-05.md): passed with the changes named there. The
review covers the sentences this text round changed (the citations in them checked against the research code’s
records, not the primary texts), not the page’s other statements, numbers or citations.

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0 (the calculation; the action and its balance laws; the selector and the atoms; the atomic properties). Content or framing changed: The opening is now a neutral question ("Which scalar field of a Dirac electron cuts space into atoms?"). The lede no longer says that zero flux "defines Bader's atom" or that three scalar fields "compete to define an atom"; it says that Bader's atoms are the basins of ρ, that the action gives balance laws for every region and does not choose the regions, that the first-order Dirac Lagrangian vanishes on shell so the action leaves the atoms to a selector, that the selector postulate takes J⁰ = ψ†ψ in the rest frame of the nuclei, and that |J| and ψ̄ψ are the two other candidate selectors. In the section on the first-order Dirac action "labelled conventions" became "alternative selectors", and "three conventions" became "three selectors". A note under the gap register says that its entries predate the selector postulate.

- Edits: 12 entries in the page's `edits` list in `site.json` (0 earlier, 12 new), applied to `tools/research/web/h2p-sta.html` of the research code (rfwb 5b9c3c4; source sha256 `2a5f1ee8647722a5561be0dfb2824c0e4453bb65455c758a568a9ee9470507d7`).
- Edits-list sha256 (compact JSON, UTF-8): `07ff6b87eec2e492fae9564629a0fc293a3a3b4252aad0853e028982316818f7`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: full review pending: Gemini, after 2026-12-12 20:48 CST. No reviewer has seen this realignment; no reviewer findings exist yet. The page status is unchanged.
