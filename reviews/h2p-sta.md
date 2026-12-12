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

The page was realigned to the four-step message of release 1.11.0 (the calculation; the action and its balance laws; the selector and the atoms; the atomic properties). Content or framing changed: The opening is now a neutral question ("Which scalar field of a Dirac electron cuts space into atoms?"). The lede no longer says that zero flux "defines Bader's atom" or that three scalar fields "compete to define an atom"; it says that Bader's atoms are the basins of ρ, that the action gives balance laws for every region and does not choose the regions, that the first-order Dirac Lagrangian vanishes on shell so the action leaves the atoms to a selector, that the selector postulate takes J⁰ = ψ†ψ in the rest frame of the nuclei, and that |J| and ψ̄ψ are the two other candidate selectors. In the section on the first-order Dirac action "labelled conventions" became "alternative selectors", and "three conventions" became "three selectors". A note under the gap register says that its entries predate the selector postulate. After the first full review (below) the long sentence of the first-order Dirac passage was split into four sentences, and a factor in a displayed equation that predates the realignment was corrected: the boundary term of the regional variation, −(i/c)∮j·n dS, is −i∮j·n dS (the page defines J = (ψ†ψ, j/c)). After the second read (below) the last sentence of the lede no longer gives the symbols ρ = |J| and σ = ψ̄ψ, so that ρ means the electron density there.

- Edits: 13 entries in the page's `edits` list in `site.json` (0 earlier, 13 new), applied to `tools/research/web/h2p-sta.html` of the research code (rfwb 5b9c3c4; source sha256 `2a5f1ee8647722a5561be0dfb2824c0e4453bb65455c758a568a9ee9470507d7`).
- Edits-list sha256 (compact JSON, UTF-8): `3897529b4b0950c37826ac0a02cb35801f2c6c3966c1731a795d79ac42fa25b7`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: full review by the Wolfram AI, and a second read of the flagged mathematical statements, (below). The page status is unchanged.

### Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

Rounds: 3. Final verdict: PASS (round 3), no blocking finding; DATA: all data available. The final round read `PAGE-new-built.html` (the page as built from the research source with the edits above), sha256 `7d93897f6a34552ba15cbf382058523e206cc5178523b9789a42b9361cace6d1`, and `PAGE-TEXT-new.txt` (its visible text after the scripts ran), sha256 `604dab31e3f6e0d43cf5e9238176f56b669e6785934804783aeedfecffc52faf`. Round 1 read the page as first realigned (page html sha256 757f7c83183e376c110e6c1cb4dd144728594c4adaf7d04dd4fd5f2d48f92663, text sha256 33721728cbd2fa609d726e40b7c4d4eb81dbb02e17e649e6dd2a4e50fd1116c0) and returned FAIL on one blocking finding, a wrong factor in a displayed equation that predates the realignment. Rounds 2 and 3 read the edited page (the two hashes above). Round 2 returned FAIL on one blocking finding that was the correction itself: the reviewer found the corrected equation algebraically right but read the rule that a realignment may not change an equation as forbidding it. Round 3 had a file (EDITS-AFTER-REVIEW.txt) that lists the two edits made after round 1 with their reasons, and the rule stated with that exception; it confirmed the correction and passed the page. The three rounds are the limit, so the suggestions of round 3 were not applied (none changes a claim, and none is blocking). The page was edited after this round, as the second read below describes; the second read gives the sha256 of the page as committed.

Findings and dispositions:
1. Round 1, blocking: the displayed variation of the Dirac action, "δW(Ω) → −ic∮ψ†(α·n)ψ dS = −(i/c)∮j·n dS = 0", has a wrong factor. The reviewer is right: the page defines the four-current as J = (ψ†ψ, j/c), so ψ†αψ = j/c and −ic∮ψ†(α·n)ψ dS = −i∮j·n dS. Applied: −(i/c) became −i in that equation; the zero on its right is unchanged. This corrects an error in the page as it stood before the realignment. It is the only equation already on one of the nine pages that was changed, so the page has a second read of the flagged statements (below).
2. Round 1, minor: the attribution of the on-shell vanishing of ℒD to Cioslowski and Karwowski 2001 needs its provenance (the project's Lean proof). Rejected: the page cites its source, and its section on specialist work says that the report is secondary ("as reported in Zapata-Escobar and Maldonado 2025, abstract"); a Lean identifier is not a name a reader can use.
3. Round 1, minor: the same citation reported through a secondary source; the page should say so. Rejected: it does, in the words just quoted.
4. Round 1, minor: several citations are "abstract only" and the page should mark that consistently. Rejected: it does ("abstract", "abstract only — … not confirmed from the full text").
5. Round 1, minor: the realigned sentence on G − K, the atoms, the 4c Lagrangian and the selector postulate is long, and should cite POSTULATES.md (E9). Applied in part: the sentence was split into four short sentences (the writing rule asks for short declarative sentences), with no change of claim. Rejected: the citation of the register and its code (the rule is names, not codes; the register is a project file, not a page).
6. Round 1, minor: two numbers computed in the browser (8.82e−2, 0.856 rad) should cite their data path. Rejected: the text is unchanged, and naming data paths in prose would add references.
7. Round 1, minor: the note under the gap register runs on. Rejected: an artifact of flattening the text (the note is a paragraph of its own), and the reviewer's rewording names a Lean identifier.
8. Round 1, minor: a paragraph bundles several numbers (the three R* values and the shifts). Rejected: the text is unchanged except for "conventions" and "selectors".
9. Round 2, blocking: the corrected equation violates the rule that a realignment may not change an equation (the reviewer found the corrected equation algebraically right). Resolved as described in the note; the round-3 reviewer confirmed that the correction is right.
10. Round 2, minor: the Lagrangian −¼∇²ρ lacks ħ²/4m or a statement of atomic units. Rejected: the sentence is the page's own, and the page works in atomic units.
11. Round 2, minor: name the register entry (E9) beside the selector postulate; the hypotheses (F1–F3) of the derivation. Rejected, as in round 1 (names, not codes).
12. Round 2, minor: say in the lede that |J| is frame invariant and ψ̄ψ may change sign. Rejected: the lede already calls |J| a Lorentz scalar and calls both fields "candidate selectors"; the signs are discussed in the body.
13. Round 2, minor: cite the nuclear model (Visscher and Dyall 1997) in a sentence that is unchanged. Rejected: the reference is the page's own; the realignment may not add one.
14. Round 3, minor: the parenthesized Dirac operator annihilates ψ only with the Dyall restricted-kinetic-balance form. Rejected: the sentence concerns a solution of the Dirac equation, which the operator annihilates whatever the basis; RKB is a way of solving the equation in a basis.
15. Round 3, minor: state "using j = cψ†αψ" at the corrected equation. Not applied (the round limit is reached). The page defines J = (ψ†ψ, j/c) in the section that follows, which is the convention the correction uses. Noted for the maintainer.
16. Round 3, minor: the register entry for the selector postulate; the provenance of Cioslowski and Karwowski; the browser-computed 10.076 % and −0.05925; provenance tags on the citations. Rejected, for the reasons given in rounds 1 and 2.

What the reviewer could not check: The cited works (Cioslowski and Karwowski 2001; Zapata-Escobar and Maldonado; Anderson and Ayers 2011, 2017, 2018; Pilmé et al. 2014; Hestenes; Doran and Lasenby; Visscher and Dyall 1997; Dyall and Faegri 2007), which the reviewer cannot look up; the running page (the reviewer read the script and traced the derived numbers 10.076 and −0.05925 to their formulas); and the scene file (too large to inline; the digest and the number map carry its values). It re-derived the on-shell vanishing of ℒD, the boundary term of the regional variation in its corrected form, the Fierz identity and the axis and midplane symmetry statements, and matched the displayed numbers (energies, norms, bond-point values, R* and its shifts) to the data.

### Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items

Flagged items: The realignment rewrote the lede (a neutral opening question; the action leaves the atoms to a selector; the selector postulate takes J⁰ = ψ†ψ in the rest frame of the nuclei; |J| and ψ̄ψ are the two other candidate selectors) and the paragraph on the first-order Dirac action (the atoms are the basins of ρ; the 4c Lagrangian leaves no regional term, so the action does not choose among ψ†ψ, |J| and ψ̄ψ). A displayed equation was also corrected after the first review round: the boundary term of the regional variation is −i∮j·n dS (it read −(i/c)∮j·n dS), with j = cψ†αψ. Please recheck these statements and the corrected equation.

Reads: 2. Final verdict: PASS (second run); the first run also gave PASS, with two findings labelled blocking. The final read inlined `PAGE-TEXT-new.txt`, the visible text of the page as committed, sha256 `32d4df590077e82d7c00629a26e304e472f1ee79422cb6ed016e398ac2b7a904` (the page as built, `PAGE-new-built.html`: sha256 `6e695ff9f5dd7ade931d2078dfb6639297e6a6980108ace5bc3701eea82937a2`). The first run read the page as the last round of the full review had read it (text sha256 604dab31e3f6e0d43cf5e9238176f56b669e6785934804783aeedfecffc52faf); it found D1, D2, D3 and D5 correct only under conditions the page does not state and D4 correct. One edit followed, to the lede (below); the second run read the page as committed, with a note on the edit, and found D1 to D4 correct and D5 correct if "symmetric" is read as the symmetrized Lagrangian. Both runs inlined the page text, the changes, the glossary, the postulates, the Lean annotations, BasinBoundaryFlux.lean, Bridges.lean and the extract of the research note on the Dirac Lagrangian (item I3). Both re-derived the corrected equation: with j = cψ†αψ, −ic∮ψ†(α·n)ψ dS = −i∮j·n dS.

Findings and dispositions:
1. Run 1, labelled blocking: the lede says "Bader's atoms are the basins of ρ, and their boundaries have zero flux, ∇ρ·n = 0, so their Lagrangian vanishes", and later in the same lede ρ = |J| is Hestenes' proper density; the reviewer also wanted the regularity hypotheses of the Lean theorem (a tame field, a regular patch) added. Applied in part: the symbols are gone from the last sentence of the lede ("Hestenes' Lorentz-scalar proper density |J| and the Dirac scalar density ψ̄ψ are the two other candidate selectors"), so that ρ means the electron density there. Not applied: the regularity hypotheses. The sentence states Bader's definition in the words of the glossary ("the zero-flux condition holds on the basin boundary because gradient paths do not cross it"); the Lean hypotheses are those of a proof, and the densities of the page are smooth.
2. Run 1, labelled blocking: "that flux vanishes through every closed surface" needs the divergence theorem's smoothness and no singularity inside. Rejected: ∇·j = 0 is the stationary continuity equation, which holds at the nuclei too, because they are no source of charge; the flux through a small sphere about a point nucleus is of order ε^{2γ} and vanishes with ε, and the page's nuclei are Gaussian as well as point-like. The statement is the one of the research note (I3, item 3).
3. Run 1, minor: "symmetric Lagrangian": the Lean theorem concerns the symmetrized covariant form. Not applied, as in run 2: "symmetric" is the page's own word for it, and the form the page displays vanishes on shell by the same argument (the operator annihilates ψ).
4. Run 2, minor: name the symmetrized density and its equivalence, up to a divergence that vanishes for solutions, to the one-sided form. Not applied, for the reason above; the reviewer called the word acceptable.
5. Run 2, minor: ρ means the electron density in the lede and Hestenes' |J| in the section on the polar form. Not applied: the section follows Doran and Lasenby's notation, which is the page's own and older than the realignment; the lede no longer uses ρ for |J|. Reported to the coordinator.

What the reviewer could not check: The Lean proofs (it used the statements and the annotations); Cioslowski and Karwowski (2001), which it read through the research note; and the matrix algebra of Bridges.lean, which it did not rederive line by line.
