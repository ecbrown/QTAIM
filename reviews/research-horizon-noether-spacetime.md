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

**Full review: Wolfram AI, in the section "Full review (2026-12-11)" below.** The maintainer approved it on 2026-12-11 in place of the earlier plan to wait for Gemini; Codex ran out of quota on 2026-12-11 and returns at 2026-12-18 22:23; where a Codex review was run before that, it is recorded in a section of this record. The verdict and the status recorded above this section refer to the page before this realignment. The status is left for the coordinator to set at merge.

Changes: The opening is a neutral question; it states that the balance holds for every region and does not choose the region, and that the selector postulate chooses it; it links the glossary entries for the selector postulate and the worldtube. "Watch what this 4D identity reveals" is a plain sentence that names the proposed polymomentum flux-traction matrix. The sentence that called zero flux "a choice that defines the atom here" says that the selector postulate gives the atom a boundary on which the condition holds because gradient paths do not cross it; for Dirac matter the "default chosen" is the selector postulate's J0 surface, and the spin-corrected row has the Gordon surface as its zero-flux surface. The ungrammatical opening of section 2 is replaced by a sentence that the variational rows give balance laws for every region and do not select a surface. The series label "Deep-Dive III" is now "Part III" (eyebrow and footer links), and the footer links follow the new titles. Unchanged by the realignment as first made: every number, equation, citation and the figure. The edits that the reviews recorded below led to followed this realignment and are listed there with their dispositions; the comparison with the page at 56981f8 in the first bullet below is made on the final page.

- **Author's self-checks (not a review):** the page parses as XML; the preview build reports 0 problems; a word diff against the page at 56981f8; a scan for British spellings and forbidden strings. Comparison with the page at 56981f8: numeric tokens removed: {'4': 2}; numeric tokens added:   {'1': 1, '01': 3}; <svg> spans: identical (1); <script> spans: identical (0); <style> spans: identical (0); <code> spans: identical (3); <math> spans: 111 -> 113; removed 4, added 6; XML parse: ok; forbidden strings: none.
- **sha256 of the realigned page:** `b4af8c3166afd01983303d2f2cd58f200f116633c649e39a78fb781129fcdfc9`.
- **Review package (page, diff, sources, prompt, runner), ready to run; session scratch, not durable:** `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/package/research-horizon-noether-spacetime/`.
- **For site.json (the coordinator owns it):** Title: "Part III: Noether currents, moving spacetime worldtubes, and proposed subsystem horizons". Card unchanged.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

**Rounds: 2. Final verdict: PASS.** Round 2 reported no blocking finding. The page changed after this round, by the edits that followed the second read and the Codex review below; the final page has sha256 `b4af8c3166afd01983303d2f2cd58f200f116633c649e39a78fb781129fcdfc9`. The status is left for the coordinator to set at merge.

The final round read the page with sha256 `a327a99100b3e7673b7f845a2a5497f00c6dc211e6567ca6ab461077b496ab0e`: its text with the large SVG blocks replaced by markers (as `new-page.html`, sha256 `81123e5ad7bf13dfa138647190ea0b73fc5f6e902773e18960cf24194b68db7d`), the word diff against the page at 56981f8, the site rules, the glossary, the register of postulates, the determination theorem, the standards table, the page's earlier review record and the text of the pages it links to. The review outputs are in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai-out/`. The final round used prompt version 1 (the first prompt; item 7, that what the package lacks is a limit of the review and not a finding against the page, was added for later runs). Both rounds ran under the first prompt.

Findings and dispositions:

- **Round 1: CHANGES REQUIRED.**
  1. BLOCKING. The tag "(derived)" is used for claims whose derivations are not in the package; replace every " (derived)" by " (stated; derivation not included in this package)". *Disposition:* Rejected as proposed, applied in part. "(derived)" is the evidence tag of the research pages; the page carried nine of them before the realignment and has nine now, and a public page cannot refer to a review package. The one claim the realignment touched, the amplitude row of a Dirac field, holds only for the symmetric first-order Lagrangian density (a total divergence added to the density changes the row), and the text now says so and says why it vanishes: "with the symmetric first-order Lagrangian density the two terms of the amplitude row cancel, so that it vanishes identically". The row is (i/2)ψ̄γ^μ(ψ/2) + (ψ̄/2)(−i/2)γ^μψ = 0. The other eight tags are unchanged, and the reviewer named no statement that fails.
  2. ADVISORY. Point the lede sentence on the numerical checks to the external recheck archive and to the record file. *Disposition:* Rejected. The record file is not served, and the page has an audit-scope paragraph that already says the molecular values come from a separate recheck outside this repository.
  3. ADVISORY. Give the provenance inline where 0.4134 and 0.41328 appear. *Disposition:* Rejected. Both numbers and the sentence are unchanged by the realignment, and the sentence already says that the first was traced to saved data and not verified to four digits, and that the second was recorded from exact H2+ states.
  4. ADVISORY. Say which of 0.4134 and 0.41328 is canonical and label the other "archival". *Disposition:* Rejected, for the same reason; the sentence already separates them.
  5. ADVISORY. Append "bibliographic record; full text not available" to the references tagged [record]. *Disposition:* Rejected. The tag [record] is the site's mark for a bibliographic record, and the audit-scope paragraph already says that references so tagged are not verified support. The realignment did not change the references.
- **Round 2: PASS.**
  1. ADVISORY. In the audit-scope paragraph, cite record.md and the external recheck paths, and say which numbers cannot be checked from the files provided. *Disposition:* Rejected. The record is not served, and the paragraph already says that the molecular numbers come from a separate recheck outside this repository and are exploratory and not reproducible from it. The proposed text also speaks of "this package", which a public page cannot do.
  2. ADVISORY. Say that the Gordon surface is a diagnostic that is not computed here. *Disposition:* Rejected. The sentence states only that the Gordon surface is the zero-flux surface of the spin-corrected row and that the hub page shows it beside the J0 surface. In the standard names the Gordon surface is a candidate selector surface (C), not a diagnostic; the page already says that no subsystem surface is computed on it.
  3. ADVISORY. Point the record for the 0.4134 e and 0.41328 e values, and say that the exact-state outputs are outside the repository. *Disposition:* Rejected, as in round 1. The sentence already separates the traced value from the recheck value and the paragraph above says the checks are outside this repository.
  4. ADVISORY. Mark each of the three criteria of section 2 in its lead sentence as a proposal or as a derived identity. *Disposition:* Rejected. The lead sentence says the three criteria are proposed, and the audit-scope paragraph says all three remain proposals or derived identities; each item carries its own tag. The longer sentence offered adds no information.

What the reviewer could not check: it cannot open links or run commands, and it checks numbers only against the data in the package. Its own list for the final round:
- The numerical balance residuals reported as "about 1.3×10⁻³⁵, 1.8×10⁻³⁵, and 2.3×10⁻³³" (audit-scope) and the detailed manufactured-field check outputs: I could not re-run or re-derive these numbers from files in the inlined package because the RFwB research check outputs and the scripts that gen...
- The HeH⁺ planar-cut numbers (ω₁₀ = 0.967533 a.u.; q₀₁^{tr}(Ω_H) = +0.27304 a.u.; μ_len = +0.51144 a.u.; μ_vel = +0.16378 a.u.; length–velocity difference +0.34766 a.u.; surface term +0.34535 a.u.; finite-basis residual 2.3×10⁻³;
- The H₂⁺ moving-surface population values (0.4134 e traced to saved data; 0.41328 e from exact states in an external recheck) and the closure 6.79×10⁻¹¹ (which the page states includes adding a 2.1×10⁻⁶ finite-basis continuity residual) likewise rely on external RFwB logs and recheck scripts not p...
- The detailed manufactured-worldtube checks (balance residuals per channel, as above) are recorded in external RFwB worktree outputs (tools/research/spacetime_basin_balance/check.wls -> build/spacetime_basin_balance/check.json per record.md) that are not supplied here;
- Full texts of some bibliography items cited as [record] in the References (Cioslowski & Karwowski 2001 chapter; Belinfante 1940; Anderson & Ayers 2011) were not supplied in the package; accordingly I could not verify any specific attributions against their full texts.
- Any numerical checks (quadratures, basin integrals, Reynolds continuity residuals beyond the local summaries in record.md) require the external RFwB scripts and data referenced in record.md; those are not in the inlined package and therefore were not run.

The reviewer's own account of what it checked in the final round (reported as given; the author did not verify it):
- Mathematics: The displayed 4D worldtube geometry, the oriented covariant surface 1-form dΣ_μ = c dt dS (-u_n/c, n_A), its contraction with a polymomentum flux-traction row, and the Reynolds transport identity are consistent (units in atomic units and the omitted ħ²/4m factor are consistent...
- Numbers: I checked that the page's numeric literals match the numbers recorded in record.md and in the text diffs;
- Citations and links: Every internal anchor cited from glossary-text.html exists (for example ../glossary/#selector and ../glossary/#worldtube).
- Writing rules: The opening is a neutral question; American English and the site terminology ("interatomic surface", "zero-flux surface", "basin boundary", "atoms in molecules (AIM)") are used; the page avoids rhetorical questions, quotes of people, raw backticks, and mathvariant="bold".
- Message fit: The page adheres to the MESSAGE in standards.md: it treats the action as supplying balance laws for every region (not selecting regions), states that the selector postulate takes J0 in the nuclear rest frame and that its basins are the atoms (and cites the Lean determination t...

Run of the final round: Run 2026-12-11T20:06:57 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 84 s.

**Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items.** The maintainer decided on 2026-12-11 that no review waits for Gemini or Codex; this read replaces the recheck that the record had set for after 2026-12-12 20:48 CST. The read had the full scope of the original review and the original prompt (version 1, without the item that lists what the package lacks under "not checked"), with a block of flagged items that the reviewer was asked to judge first.

**Reads: 1. Final verdict: PASS.** The page changed after this read, by the edits that followed the Codex review below; the final page has sha256 `b4af8c3166afd01983303d2f2cd58f200f116633c649e39a78fb781129fcdfc9`. The status is left for the coordinator to set at merge.

The final read had the page with sha256 `a327a99100b3e7673b7f845a2a5497f00c6dc211e6567ca6ab461077b496ab0e` (as `new-page.html`, with the large SVG blocks replaced by markers, sha256 `81123e5ad7bf13dfa138647190ea0b73fc5f6e902773e18960cf24194b68db7d`) and the same package as the full review (the linked pages with their MathML as plain text). The output is in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai-out/`.

The flagged items were:
1. The sentence on the amplitude row of a Dirac field: "For a Dirac field with the symmetric first-order Lagrangian density the two terms of the amplitude row cancel, so that it vanishes identically (derived)". The amplitude variation is delta psi = psi/2 and delta psibar = psibar/2. Check the cancellation, whether the statement is exact, whether its hypothesis (the symmetric first-order density) is stated correctly, and whether the neighboring statements (the selector postulate takes J0 = psi^dagger psi in the rest frame of the nuclei for Dirac matter; the spin-corrected row whose zero-flux surface is the Gordon surface) are consistent with it.

The reviewer's judgment of the flagged items, in its words (shortened):
> 1. CORRECT — "For a Dirac field with the symmetric first-order Lagrangian density the two terms of the amplitude row cancel, so that it vanishes identically (derived)". Reason: the package’s math/record/Lean material (record.md and SelectorDetermination.lean) explicitly records and proves that with a real scaling variation (δψ = ε ψ, δψ̄ = ε ψ̄) the two amplitude terms (i/2 ψ̄ γ^μ (εψ) − (i/2)(εψ̄) γ^μ ψ) cancel; the page’s statement matches that result and its stated hypothesis (symmetric first-order Dirac Lagrangian).

Findings and dispositions:

- **Read 1: PASS.** The flagged item was judged CORRECT; the reviewer notes that the earlier record of the page (as it stood before the realignment) already says that the amplitude row of the symmetrized first-order Dirac Lagrangian density vanishes identically for the variation delta psi = epsilon psi. The first attempt of this read returned no text (internal server error) and was submitted again on the same package.
  1. ADVISORY. Write the amplitude variation of the Schroedinger statement as delta psi = epsilon psi, epsilon real, in place of delta psi = psi/2. *Disposition:* Rejected. The factor one half is the convention of the page for the amplitude row; the coefficient -1/4 of Gamma_0,j depends on it, and the replacement would change an equation of the page.
  2. ADVISORY. Split the sentence on the amplitude row of a Dirac field into two clauses and add that Schwinger's first-order regional action distinguishes no region. *Disposition:* Rejected. The second clause is not a statement of the page and would add a claim to it; the replacement text also contains a corrupted character. The sentence is correct as the reviewer says.
  3. ADVISORY. Add after the sentence on the numerical worldtube checks a note that the molecular numbers are exploratory and not reproducible from the files of the article, with a pointer to the record. *Disposition:* Rejected. The audit-scope paragraph of the page says so, and the record is not served on the site.

What the reviewer could not check (its own list, shortened): it cannot open links or run commands, and it checks numbers only against the data in the package.
- Independent numerical re-evaluation of the reported manufactured-field worldtube balance residuals (~1.3×10⁻³⁵, 1.8×10⁻³⁵, 2.3×10⁻³³) — cannot be checked here because the RFwB research check outputs and the supporting code are recorded outside this article package (record.md points to external RF...
- Independent verification of the separate 5 December finite-basis recheck numbers (HeH⁺ planar-cut transition-charge +0.27304 a.u., length/velocity moments 0.51144 / 0.16378 a.u., surface integral 0.34535 a.u., residual 2.3×10⁻³, and the H₂⁺ moving-surface 0.4134 e vs recheck 0.41328 e) — cannot b...
- Primary-text verification of the three cited items tagged [record] in the references (Cioslowski & Karwowski 2001 chapter; F. J. Belinfante 1940; J. S. M. Anderson and P. W. Ayers 2011) — the package intentionally tags them [record] and records that their full texts were not read in this review;
- Any runtime checks that would require building and running the RFwB research checks, Wolfram scripts or external tooling (to reproduce the numerical residuals, the HeH⁺/H₂⁺ rechecks, or the RFwB manufactured-field experiments) — cannot be performed here because execution and external files are no...

Run of the final read: Run 2026-12-11T22:01:48 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 80 s.

## Full review (2026-12-11): Codex gpt-6-astra ultra

**Rounds: 3. Final verdict: CHANGES REQUIRED.** The page changed after the last round, by the edits made in response to its findings; the final page has sha256 `b4af8c3166afd01983303d2f2cd58f200f116633c649e39a78fb781129fcdfc9`. The one blocking finding of round 3 is the heading text of a registered figure ("Exotic Chromophore ..."), which this realignment does not change; it is reported to the coordinator for the owner of the figure. The three other findings were applied, and Codex did not read the page again after them. The status is left for the coordinator to set at merge.

The coordinator reported on 2026-12-11 that the Codex quota was exhausted (runs end with exit code 75; it returns at 2026-12-18 22:23), so the round that would have followed the third was not attempted. The edits made after round 3 were read by the Wolfram AI instead (model gpt-5.4); that read is the last section of this record.

The maintainer decided on 2026-12-11 that every page whose mathematics changed gets a Codex review. Codex (model gpt-6-astra, reasoning effort ultra, read-only sandbox) read a snapshot of the full package of the page (the page and the page before the realignment, the word diff, the glossary, the register, the determination theorem, the standards, the linked pages and the assets, if any), with the original full-review prompt of the realignment (the prompt of the Gemini review) and a block that asks for an independent re-derivation of the mathematics, of the numbers against the data and of the citations. The outputs, the prompts and the snapshots are in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/codex-out/`.

- Round 1 read the page with sha256 `a327a99100b3e7673b7f845a2a5497f00c6dc211e6567ca6ab461077b496ab0e` (finished 2026-12-11 22:33; prompt sha256 `f5bd551672ecd96333ee2388de2869e1c36861baa5e2430ec7eaeb1a6026ab32`).
- Round 2 read the page with sha256 `a72583da8a8c10fb321c71d6442572169fd5f89da4c2632fe165a06626fb9898` (finished 2026-12-11 22:49; prompt sha256 `4648b42e4178f7e1b6bce89f1f29a01d2e43e9778a0634acb5667903aad6ab46`).
- Round 3 read the page with sha256 `bd855b54708a69c6ec92caa812d29ebb0a06b0a38223d29ed2cc5e0df3c5cb2a` (finished 2026-12-11 22:59; prompt sha256 `aa4e07cb8293f4de7ab1f12322f53591b16666c0bd7dac181b682554ceda5836`).

Findings and dispositions:

- **Round 1: CHANGES REQUIRED.**
  1. BLOCKING. The four-current of the phase row is defined with J^0 = c rho, while J^0 = rho elsewhere; the phase row is c psibar gamma^mu psi. *Disposition:* Applied: the phase row is Gamma_phase^mu = c J^mu = (c rho, j), with the normalized current J^mu = (rho, j/c).
  2. BLOCKING. The phase row is assigned energy transport; energy balance comes from time translations. *Disposition:* Applied: "The phase row and population transport".
  3. BLOCKING. The selector postulate is restated as a zero-flux criterion (a sentence written in the realignment). *Disposition:* Applied. The sentence now says that the postulate defines the atoms as ascent basins labeled by their maxima, nuclear or not, that the determination theorem fixes them under its hypotheses, and that zero normal derivative holds at regular boundary points but does not determine the basin.
  4. BLOCKING. The numbers of the moving-surface study are quoted although the linked page withdraws its earlier numerical results. *Disposition:* Applied: the sentence now says that the figures are exploratory, that the linked page withdraws its earlier numerical results pending updated independent review, and that the closure residual quoted is the earlier reported one. The linked page was read and says so.
  5. ADVISORY. First-order time dependence alone does not give the amplitude-row cancellation: the representative must be named. *Disposition:* Applied: "the symmetric Schroedinger Lagrangian density".
  6. ADVISORY. The transition identities need explicit definitions and hypotheses. *Disposition:* Applied, with the sentence that introduces the list closed by a period and the paragraph of definitions placed before the list.
  7. ADVISORY. The observer four-velocity needs its normalization and the spatial gradient its slice. *Disposition:* Applied.
  8. ADVISORY. The heading text of a figure ("Exotic Chromophore ...") is promotional and the numbers beneath it concern a cut with nonzero transition flux. *Disposition:* Not applied: the text is inside a registered figure.
- **Round 2: CHANGES REQUIRED.**
  1. BLOCKING. The multicomponent identity lacks the frame restriction (diagonal Cartesian kinetic operators, a common fixed frame); a molecular frame gives reduced masses. *Disposition:* Applied, in the words of the reviewer, as on the Part IV page.
  2. ADVISORY. The geometric contraction does not derive the variational rows; amplitude scaling is not a conservation symmetry. *Disposition:* Applied; the notation of the matrix is kept.
  3. ADVISORY. The three criteria are not all constructed as rows of the polymomentum matrix. *Disposition:* Applied: they are "considered", and their identification with rows is "not established here".
  4. ADVISORY. The heading text of a figure obscures what was computed. *Disposition:* Not applied: inside a registered figure.
  5. ADVISORY. The rounded figure values do not satisfy the displayed equality (0.5114 - 0.1638 gives 0.3476). *Disposition:* Not applied: inside a registered figure; the prose gives the more precise values.
- **Round 3: CHANGES REQUIRED.**
  1. BLOCKING. The heading inside the registered figure ("Exotic Chromophore j_01 . n = 0 ...") violates the plain-heading rule; it should describe the planar-cut calculation. *Disposition:* Not applied: the text is inside a registered figure (it was reported in rounds 1 and 2 as well). The source of the figure is site/figures/research-horizon-noether-spacetime/research-horizon-noether-spacetime-0.tex.
  2. ADVISORY. The Schroedinger formulas omit the inverse mass: they apply to one electron in atomic units, and "particle" is too general beside the discussion of nuclear masses. *Disposition:* Applied to both sentences, in the words of the reviewer.
  3. ADVISORY. The rounded operands of the displayed subtraction in the figure give 0.3476, not 0.3477. *Disposition:* Not applied: inside a registered figure; the prose gives the more precise operands, whose difference rounds to 0.3477.
  4. ADVISORY. The metric identity does not itself establish that other zero-net-flux surfaces exist ("That surface is not the only one"). *Disposition:* Applied: "The same equality holds for every region whose boundary carries zero net flux of M.grad rho".

What the reviewer could not check in the last round (its own list, shortened):
- Manufactured-field results: 1.3×10⁻³⁵, 1.8×10⁻³⁵, and 2.3×10⁻³³. The fields, scripts, precision settings, and integration outputs are absent.
- H₂⁺ results: 0.4134 e, 0.41328 e, 6.79×10⁻¹¹, and 2.1×10⁻⁶, including their provenance at R = 2 bohr over 8–92 percent of a half-period. No states or raw results are supplied.
- HeH⁺ results: ω₁₀ = 0.967533, z_BCP = 1.272867, transition charge 0.27304, moments 0.51144 and 0.16378, surface term 0.34535, and whole-molecule discrepancy 1.2×10⁻³. Their calculation and attribution of discrepancies to finite-basis error cannot be checked without inputs and outputs.
- Citations: Primary texts and publisher records are absent. Bibliographic details and the historical [read] assertions cannot be independently certified offline. Earlier review statements were not used as correctness evidence.
- Formal verification: The supplied determination theorem was inspected, but its imported Lean dependencies are absent, preventing compilation.
- Proposals: No transition-current, total stress–energy, or metric-flux surface is supplied. No bath model is supplied from which to establish the proposed causal dynamics.

## Read of the changes since the last Codex round (2026-12-11): Wolfram AI, gpt-5.4 through Wolfram AI Access (LLMSynthesize)

**Reads: 1. Final verdict: PASS.** The final read had the page with sha256 `b4af8c3166afd01983303d2f2cd58f200f116633c649e39a78fb781129fcdfc9` (the final page). The status is left for the coordinator to set at merge.

This verdict covers the edits made since round 3 and the rest of the page as the reader saw it. The reader was told not to raise again the findings of Codex that were left unapplied, and it did not. Codex's last verdict on this page was CHANGES REQUIRED; its blocking finding on the heading text inside the registered figure was not applied and stands as recorded in the section above.

The Codex round that would have followed round 3 could not run: the coordinator reported on 2026-12-11 that the quota of Codex was exhausted (runs end with exit code 75; it returns at 2026-12-18 22:23); the author did not attempt a further Codex round. The maintainer's rule is that no review waits, and the coordinator directed that every Codex review still owed go to the Wolfram AI review server, focused on what changed since the last reader. This is that read. Codex reviews that had finished stand as recorded in the section above.

The package held the page as it was then (large SVG blocks replaced by markers), the word diff of the page as Codex read it in round 3 against that page, the site rules, the glossary, the register of postulates, the determination theorem, the standards table and the text of the pages that this page links to. It held no earlier record, no AGENTS.md, no file that names the maintainer, no e-mail address and no path under a home directory (a scan for the maintainer's name and user name, for e-mail addresses and for home and scratch paths found none; the page and the linked pages name the authors whom they cite, as a scientific text must). The prompt asked for a focused read: the flagged items below (the edits since round 3, each with the finding that led to it) first and in depth, then the rest of the page. The model was gpt-5.4 for every read (the first choice; no fallback was needed). The outputs and the packages are in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai-out/` and `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai3/research-horizon-noether-spacetime/`.

- Read 1 had the page with sha256 `b4af8c3166afd01983303d2f2cd58f200f116633c649e39a78fb781129fcdfc9` (finished 2026-12-11 23:26; model gpt-5.4; prompt sha256 `42923f87eced5183902def4da3e53e2d95c0b90cf3edb4b2622619fdc2de38ae`; the page file of the package, sha256 `7a17db39b057a000cba953508688439a333847f82710145635071fcb6b6a4efe`).

Flagged items (the edits since round 3), with the reviewer's judgment of each in the final read:

1. Section 1, the list item "Why instantaneous spatial zero-flux stays purely spatial", and the list item "The phase row and population transport" (two places). Reason for the edit: The previous reader found that the displayed amplitude row and probability current omit the inverse particle mass, so they apply to an electron in atomic units, and that "particle" was too general beside the treatment of nuclear masses. *Reviewer:* CORRECT. For one nonrelativistic electron in atomic units with no vector potential, the standard current is \( \mathbf{j}=\mathrm{Im}(\psi^*\nabla\psi)\), and the kinetic-density identity gives \(K-G=-(1/4)\nabla^2\rho\), so the amplitude-row spatial component \(\Gamma_{0,j}=-\tfrac14 \partial_j\rho\) and the stated nonrelativistic current formula are correct as now restricted.
2. Section 2, the list item on the metric-flux identity, the last sentence. Reason for the edit: The previous reader found that the earlier sentence ("That surface is not the only one: every region ...") suggested that the identity establishes the existence of several such surfaces, whereas it establishes equality of the regional kinetic expressions whenever the integrated flux vanishes. *Reviewer:* CORRECT. From Green's identity, \(G_M(\Omega)-K_M(\Omega)=\tfrac14\int_\Omega \partial_a(M^{ab}\partial_b\rho)\,dV=\tfrac14\oint_{\partial\Omega}(M\!\cdot\!\nabla\rho)\!\cdot\!\mathbf n\,dS\), so vanishing net boundary flux is sufficient for the regional equality \(G_M(\Omega)=K_M(\Omega)\).

Not changed, listed to the reviewer for information:
- The heading text inside the registered figure ("Exotic Chromophore ... (HeH+ 1Sigma+ to 2Sigma+)") and the displayed relation there (mu_len (+0.5114) - mu_vel (+0.1638) = +0.3477, which the rounded operands give as 0.3476) are not changed; the prose of the page gives the more precise operands, whose difference rounds to 0.3477.

Findings and dispositions:

- **Read 1: PASS.**
  1. ADVISORY. The one advisory item states that no number was added or changed, and proposes no change. *Disposition:* No action.

What the reviewer could not check in the final read (its own list, shortened): it cannot open links or run commands, and it checks numbers only against the data in the package.
- The numerical provenance claims in the audit-scope and body that depend on external "separate RFwB research check", "separate finite-basis recheck script outside this repository", and saved data could not be independently verified from this package, because the underlying scripts, raw data, and o...
- The external references not in the package, including Bader 1990, Schwinger 1951, and the full cited literature, could not be opened here; citation support was checked only against in-package linked pages, glossary, standards, postulates, and Lean text.
- Internal links to pages listed in linked/INDEX.txt but not included as files in this package cannot be checked beyond their listing: none beyond those in the provided linked/ files were needed for the flagged items.
- XML parsing and live anchor/link resolution in a browser or build step cannot be executed here; I checked anchors and markup only by inspection of the inlined text.

The reviewer's own account of what it checked in the final read (reported as given; the author did not verify it):
- Mathematics: Re-derived the flagged nonrelativistic and Dirac current formulas, the amplitude-row mass factor restriction to one electron in atomic units, the Reynolds transport balance sign structure, and the metric-flux identity; all are correct as stated in the changed text.
- Numbers: Checked that no numbers were added or changed in the edits shown by diff-since-reader.txt; for the flagged items, there are no newly changed numerical values to recompute.
- Citations: Checked glossary anchors ../glossary/#selector, ../glossary/#worldtube, and ../glossary/#determination; they exist. Checked linked support from the provided hub and related pages for the changed claims they touch; they are consistent.
- Writing rules: New sentences follow plain scientific prose, American English, and the site's terminology; no forbidden wording from the rules was introduced by the edits.
- Message fit: The changed text stays within the message that balance laws hold for every region, the selector postulate chooses atoms, and tested regional-value/flux criteria do not determine atoms; the revised metric-flux sentence now fits that message better.

Run of the final read: Run 2026-12-11T23:26:32 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 21 s.

## Cross-page sweep (2026-12-12), item 1: the H₂⁺ transferred-charge value

- **Changed in the page:** two sentences that gave the static-surface population error as 0.4134 e⁻ "traced to saved data but not verified to four digits" beside the recheck's 0.41328 e⁻ (the paragraph "Evidence scope" and the bullet on the earlier moving-surface study). They now give each value with its computation: 0.41328 e⁻ in the 5 December recheck with exact H₂⁺ states and 0.41337 e⁻ in the saved finite-basis study of the same case, which agree to three digits. No other number changed.
- **Data:** the recheck's `tools/horizon-recheck-2026-12-05/work/h2p_beat.json` (rfwb commit 5b9c3c4, sha256 prefix 9709171880d02039; outside this repository) gives `error_without_wall_term` = 0.41327992035697036 for R = 2 bohr, mixing angle π/4, 8 to 92 percent of a half period (`h2p_beat.py`, same folder). The saved driven study (`build/papers/driven-h2p-sto-2026-12-01/gates.json` of the rfwb tree, sha256 prefix 6558c4509d22346e; `tools/research/driven_h2p.py`, gate 5, the same R, mixing angle and window in a finite basis) gives `frozen_surface_error` = 0.4133729532553384, which is the origin of the earlier 0.4134. The earlier wording that the value could not be verified to four digits is therefore settled: the saved value is 0.41337, and it differs from the exact-state value 0.41328 in the fourth digit.
- **Other pages:** the hub prints 0.4133 (the value of the exact-state recheck, whose window it states). In `qa-q021-boundary-laws` and `research-open-system-definitions` the string 0.4134 names other quantities (a helium share of directions; Hirshfeld-weight charges of LiH) and is unchanged.
- **Review:** these edits are read by a focused pass (the section "Focused read of the sweep commits (2026-12-12)" below). The status in `site.json` is not changed.

## Focused read of the sweep commits (2026-12-12)

- **Reader:** Wolfram AI, gpt-5.4 through Wolfram AI Access (LLMSynthesize, review server, Wolfram Language 15.0.1), 2026-12-12; one package for each group of sweeps. Packages and reports: `build/review-packages/sweep-2026-12-12/` (git-ignored; folders `round1` to `round4`, `reports`). No package carried a personal name, an e-mail address, a home path, the approvals file or `STATE.md` (scan: 0 hits). Codex was not called (quota until 2026-12-18 22:23).
- **Scope:** the change of each sweep in its context (word-level difference of the page text), the passages of the whole site on the same subject (coverage lists), and the rule the change must meet. This is not a full read of the page: the earlier reads in this record stand for the text that these changes did not touch. A round counts as read only for the text of its package.
- **Commits read:** 569be66 (sweep 1).
- **Rounds and findings:**
  - **Package P1 (sweep 1, one round, run 01:10): PASS, no blocking finding, two advisories, no change.** Part III gives 0.41328 e⁻ (recheck file, `error_without_wall_term` = 0.41327992035697036) and 0.41337 e⁻ (saved finite-basis study, `frozen_surface_error` = 0.4133729532553384) for the same case; the reader confirmed both values, the common case, and that the two agree to three digits. Advisory: the phrases exact states and finite basis are not words of the excerpted scripts; the page names the source of each value, and no change was made.
- **Final state:** no blocking finding is open on the text that these commits changed, apart from the follow-up wording after the proof-status read where it is named above, which was not read again. The status in `site.json` follows the table that the maintainer accepted (`reviews/site-merge-2026-12-12.md`).
- **sha256 of the page after the last commit read:** `c443f131ea0b29f4a211fbe5270a95c4c629d59f9e69ef48695960f730b15702`.
- **sha256 of the prompt of each round:** P1: `734bb04c3d6845fb051751af05df158fcfc6e5eca46889d45ba714f57dd344cc`.
- **Could not check:** The reader could not run code, open links or read files that the package did not inline. The reader could not open the research checkout; the files that carry the values were inlined, and their sha256 prefixes are in the entry above.

## Full review (2026-12-12): Wolfram AI gpt-5.4

- **Reader:** an AI reviewer (gpt-5.4 through Wolfram AI Access, `LLMSynthesize`, run on the maintainer's review server), a different model family from the author's; not a human. Round 1 is a full read of the page as committed; round 2 is a focused read of the changes made after round 1.
- **Package of round 1:** the page as text, the scripts and JSON outputs of the HeH+ and H2+ calculations, the Wolfram script of the manufactured-field check (without its printed output), the OCR text of the chapter of Bader (1990) that holds section 8.3, the rules (writing, site, notation, proof status), the list of the 67 statements that may be called proved in Lean, and the register of postulates. Package of round 2: the page as text, the changes, the notes on round 1, the glossary entry and the Lean statements of the determination theorem, and the HeH+ transition data.
- **Round 1** (page sha256 `c443f131ea0b29f4a211fbe5270a95c4c629d59f9e69ef48695960f730b15702`; verdict CHANGES REQUIRED, 2 blocking findings). Re-derived and correct: the worldtube geometry and the Reynolds balance from the continuity equation, the directed surface contraction, the nonrelativistic amplitude row and K - G = -(1/4) laplacian rho, the stationary-current net-flux statement, the transition continuity identity, the regional charge identity, the length-minus-velocity surface identity, the Maxwell energy density and the metric-flux identity. All HeH+ and H2+ numbers the reader could trace agree with the data; the manufactured-field residuals, 0.41337, 6.79e-11 and 2.1e-6 have no data file in the package.
  - Finding 1 (blocking): the page says that the selector postulate gives the atom a boundary with zero normal derivative of the density at every instant "because gradient paths do not cross a basin boundary". **Disposition:** applied; the sentence now derives what holds and states its hypotheses: for a continuously differentiable, bounded, Lipschitz gradient field a basin is invariant under the flow, so its boundary is invariant, and the gradient is tangent to the boundary at each point where the boundary is a C^1 surface; K = G follows where the divergence theorem holds on the atom, with no flux through infinity and the uncovered boundary points of zero area. The reader's replacement text (the zero-flux condition as a definition under the Schroedinger-regime entry E1) was not used, because the selector postulate of the page is the gradient-basin entry E9 and the zero normal derivative is derived from it.
  - Finding 2 (blocking): "matching" 0.34535 to a residual of 2.3e-3 is not supported, since the charge identity is not matched numerically on the cut. **Disposition:** applied in part. The numbers belong to the second identity and agree with the data (0.34766 - 0.34535 = 2.3e-3, DATA-heh_trans.json); the page makes no numerical claim about the charge identity. The word "matching" was removed; the sentence now says that the surface term differs from the regional length-minus-velocity difference by the finite-basis residual. No number was changed or added. The charge-identity residual (q = 0.27304 against its surface term 0.27131, residual 1.7e-3; keys q_H, (1/w)oint_j.n and q_H-(1/w)oint_j.n) is in the data and is not printed on the page; the reader ruled in round 2 that the omission is not misleading.
- **Round 2** (page sha256 `2fdf2991db414f13b1d615c77b80c7f0455a53e0c1100d13edf000232b321248`; verdict PASS, no finding). The reader re-derived the invariance of the basin and of its boundary and the tangency of the gradient, the condition for K = G, the consistency with the later sentence on regular boundary points, with entries E1 and E9 and with the determination theorem, and the residual 2.3e-3 from the data keys. No finding was rejected.
- **Not changed (registered figure, not edited by the page author; reported to the maintainer):** the heading text inside the figure ("Exotic Chromophore ...", the blocking finding of an earlier round by another reader) and the figure's relation 0.5114 - 0.1638 = 0.3477, whose rounded operands give 0.3476 (the unrounded operands on the page, 0.51144 and 0.16378, give 0.34766, which rounds to 0.3477).
- **Not checked by the reader:** the manufactured-field residuals (about 1.3e-35, 1.8e-35 and 2.3e-33), 0.41337, 6.79e-11 and 2.1e-6, whose scripts and outputs are outside the repository (the page says so); the bibliographic records of the references other than Bader (1990), section 8.3 (verified by the reader in round 1 against the OCR text of the chapter) and Doran and Lasenby (2003) (recalled and consistent, text not in the package); links; the drawing. The audit notice was not in either package.
- **Open points of the audit notice, not closed by any read:** a common-state, whole-region calculation of the coupled matter and field stress is open; the archived examples check limited molecular or model inputs; no transition-current, stress-energy or metric-flux surface is computed. The page states each of them.
- **Status:** left in review: no blocking finding remains in the last read, but (1) the heading text inside the registered figure ("Exotic Chromophore ...", a blocking finding of an earlier round by another reader) is not applied, because the figure is a registry item, and (2) the audit notice of the page stays (the coupled matter and field stress is not computed on a common state over a whole region, and the archived examples cover limited inputs). The text read in round 2 is the current text of the page.
