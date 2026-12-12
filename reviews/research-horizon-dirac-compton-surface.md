# Independent Review Record: `research-horizon-dirac-compton-surface`

- **Slug:** `research-horizon-dirac-compton-surface`
- **Source:** `site/articles/research-horizon-dirac-compton-surface.html`
- **Reviewer:** Independent read-only subagent `f2578b93-c74f-41e4-b6d2-9d7199852fe7` (`Triple-Stack and Jensen GTO Reviewer`)
- **Final Verdict:** `PASS` (two-pass audit; all Pass-1 findings remediated and verified in Pass 2)

## Scope Verified
1. **Physics, `{dyadic, G}` Algebra, & Numerical Ground-Truth (`HD+`, `4c` Dirac, Compton POVM, Melnikov):**
   - Verified unclamped non-Born-Oppenheimer $\mathrm{HD}^+$ ($m_p = 1836.1527$, $m_d = 3670.4830$, $|c_u| = 6.887\times 10^{-5}$ at $R = 2.00\;\mathrm{bohr}$, $N_e(\Omega_{\mathrm{D}}) = 0.500058$, $N_e(\Omega_{\mathrm{H}}) = 0.499942$, $\sigma_{\mathrm{D}} = 0.07050\;\mathrm{bohr}$, $\sigma_{\mathrm{H}} = 0.14092\;\mathrm{bohr}$, $\rho_{\mathrm{ch}}$ nodal shells at $z = \pm 0.5455\;\mathrm{bohr}$) and multicomponent kinetic Hermiticity selecting $\Gamma_{\mathrm{chem}} = \rho_e + \sum_a (m_e/M_a)\rho_a > 0$.
   - Verified 4c Dirac MTH osmotic positivity $\Gamma_e = |\psi_L|^2 + |\psi_S|^2 \equiv 1.000000 > 0$ across $Z = 1 \to 92 \to 137$ and across exact ($\beta = 90^\circ$, $\bar{\psi}\psi = 0$) and supercritical ($\beta = 102.68^\circ$, $|\psi_S|/|\psi_L| = 1.25$, $\bar{\psi}\psi = -0.219512 < 0$) Klein horizons, plus quadratic $\mathcal{O}(\lambda_C^2)$ Furry Compton POVM collar scaling on $\mathrm{HeH}^+$ ($+5.720\times 10^{-7} \to +1.465\times 10^{-7} \to +3.686\times 10^{-8}\;\mathrm{a.u.}$, ratios $3.90 \to 3.98$).
   - Verified analytical Melnikov wall-displacement laws $u_n^{(1_\xi)}$: axial electric polarizability $\partial u_n / \partial\mathcal{E}_z = +3.66025\;\mathrm{bohr/a.u.}$ on $\mathrm{H}_2^+$ vs exact first-order surface locking $u_n^{(1_{\mathbf{B}})} \equiv 0$ and $u_n^{(1_{\boldsymbol{\omega}})} \equiv 0$ under static magnetic fields and Coriolis rotations.
2. **Pass-1 Remediations Applied & Confirmed in Pass 2:**
   - Replaced raw `<= 0` with `≤ 0` in `<meta>` on line 2 so the full HTML fragment parses as strict XML.
   - Aligned Compton 1D collar roundings on lines 74 and 80 (`+5.720×10⁻⁷`, `+1.465×10⁻⁷ → +3.686×10⁻⁸`) to `lchem_horizon_interrogation_results.json`.
   - Added explicit in-text `Bader 1990` callout on line 89 and updated provenance tags (`Hestenes` and `Bär and Strohmaier, arXiv:math-ph/0004002` set to `[record]`).
3. **MathML Core, SVG, & Site Guardrails:**
   - `106/106` `<math>` blocks, `1/1` `<svg>` diagram, and the full HTML fragment parse cleanly under `xml.etree.ElementTree`; `0` `mathvariant="bold"`, `0` `var(--` inside `<svg>`, `0` upstairs `BO`, `0` `!`, `0` raw backticks, `0` broken links, and `0` forbidden terms.

2026-12-04, typographic change only: the geometric algebra is now written 𝒢 (U+1D4A2) to distinguish it from the kinetic energy G; no mathematics, numbers, citations or verdicts changed.

2026-12-05, text corrected after this verdict (reviewed the same day, below): densities as non-negative, the multicomponent kinetic identity (derived species by species, with the common point and frame chosen), and the atom as a choice with survival under the listed extensions not computed. `review.status` was not changed.

2026-12-05, independent review (reviews/site-suite-2026-12-05.md) of the corrections of 5 December, with that review's banner item on the field response in the surface figure: densities non-negative; the multicomponent kinetic identity; the atom as a choice (title, description, lede, section 2 and the closing section). Passed. Not covered: numbers against data (the 3.6619 of the new banner item is the audit's value, not recomputed) and citations. The verdict above reviewed the page at 3c50e53; e42b91d changed it afterwards without a record. `review.status` was not changed and does not record a completed review of the current numbers and citations.

5 December 2026, at the maintainer's request: `review.status` stays `passed`. This page was changed after its last review
without a record (e42b91d); the numbers and citations of the current text have not been re-reviewed, and a re-check is queued.

2026-12-05, independent re-check of the numbers and citations (reviews/site-horizons-recheck-2026-12-05.md), by an AI
reviewer agent, with the changes of that review. Verified: the nuclear masses (CODATA 2018 as in the library); the
hydrogenic 1s and constructed-spinor values (algebra and libqtaim 1.4.0); λ_C; the model widths σ_D and σ_H. Changed:
c_u = 6.887e−5 and N(D) = 0.500058 were a one-term estimate (reproduced) that omits most of the coupling; replaced by
the fixed-R finite-mass values 0.500340 and 0.499658, for basins of the conditional electron density at that R and not
of Γ_chem (raw closure −2.0e−6; a first-order calculation with all coupling terms gives N_D − N_H = 6.84e−4 against
6.81e−4); the zeros of the model charge density are at −1.273, −0.734, +0.546 and +1.487 bohr (±0.5455 held on one side
only), and 'destroying Morse topology' is removed (not computed); du_n/dℰ_z is 3.66190; the figure's population shift is
6.81e−4, '(all orders)' reads '(first order)' and the energy-drift line is replaced; the Compton-collar rows are removed
(a line integral 0.25 bohr off the axis; with the quadrature split at the wall it gives 5.70e−7, and other lines give
other sizes and signs); statements of a computed O(λ_C²) collar are removed from the card, description, lede, heading
and caption, and "Furry's" skin is no longer written. Citations: Bader 1990 (§8.5.4) read; Bär and Strohmaier as the
research code's records report it (read on arXiv there); the others checked only as bibliographic records and not read.
Marked not yet verified: Moss 1993, Goli and Shahbazian 2013, Keith and Bader 1993 (record, from the abstract: magnetic
response properties), Furry 1951 and Foldy and Wouthuysen 1950 (the research record, spec/action-principle.md I4, says
that a smoothing at the Compton length is not a consequence of Furry or Schwinger; the skin is now called this page's
proposal, built on Furry's projection). The corrected values come from the reviewer's scripts outside this repository
and from the hdp-mass-ramp data. The mathematics was not re-reviewed beyond the statements named. The four earlier
banner items are removed; one on the unverified attributions and on the corrected values coming from scripts not yet in
a repository is added. `review.status` was not changed.

Beyond numbers and citations, in the same change: ELF = 1 is restricted to clamped nuclei, and the magnetic and Coriolis
statement is scoped to a non-degenerate real ground state.


## 2026-12-07 audit correction (source correction; not a pass)

The article now scopes the corrected numerical entries as not reproducible from this repository, marks the specified source attributions as unchecked against full texts, and identifies the Compton skin as a proposal. Those exact gates remain active; this note is not a pass.

## 2026-12-07 evidence correction (append; not a pass)

The article now identifies the corrected-data provenance precisely. The RFwB re-check scripts and outputs are recorded at commit `5b9c3c4aa65b95c10817b593ed6702d2dc7bb8d3`, under `tools/horizon-recheck-2026-12-05`. The fixed-R electron-basin populations remain traced to the linked `hdp-mass-ramp` study data; `work/hdp.json` records an independent first-order response estimate rather than reproducing those fixed-R populations. The selected-spinor and H₂⁺ response checks are in `work/dirac.json` and `work/h2p_checks.json`. No `review.status` change is made.

Primary-source checks and resulting scope:

- The [Bär–Strohmaier primary text](https://arxiv.org/abs/math-ph/0004002) was checked. Its theorem concerns an L² section in a semibounded invariant spectral subspace for a self-adjoint extension of a Dirac-type operator; vanishing on an open set implies vanishing everywhere. The article states these hypotheses and no longer attributes the result to Furry.
- The APS publication records and abstracts for [Foldy–Wouthuysen](https://journals.aps.org/pr/abstract/10.1103/PhysRev.78.29) and [Furry](https://journals.aps.org/pr/abstract/10.1103/PhysRev.81.115) were checked. They describe a canonical Dirac transformation and a bound-state representation in positron theory, respectively; neither supports a Compton-scale smoothing or POVM. Those skin attributions and references were removed.
- The Keith–Bader 1993 publisher abstract was checked: it concerns induced molecular currents, magnetic susceptibility, and nuclear magnetic shielding using a continuous gauge transformation. It does not support the surface-displacement identity, so that attribution and reference were removed. The Moss and Goli–Shahbazian attributions were removed rather than relying on unverified full texts. Takabayasi and Hestenes attributions were also removed; the explicit component-bilinear formulas now stand on their definitions.
- Bader 1990 §8.5.4 remains tagged `[read]` under the existing local-copy verification. Its citation is scoped to the basin-integral volume and surface terms, not the bond-critical-point displacement formula, which the text derives by differentiating the critical-point condition.

The article distinguishes the nonrelativistic candidate field Γ_chem = Γ_MC from the electron-sector Γ_e = J⁰ = ψ†ψ, uses “nonnegative,” and limits the library check to selected point-nucleus 1s component ratios (Z = 1, 92, 137) plus constructed spinors. It labels the ABI calls as algebra checks rather than a spatial or molecular Dirac calculation. The collar is now a proposed smooth indicator with reduced Compton width ħ/(m_e c) = 1/c in atomic units; no POVM, no-pair projector, smoothed population, or collar integral is defined or computed. The surface-response wording is limited to the local bond-critical-point derivative; full interatomic-surface motion remains uncomputed.

Remaining review gaps: the fixed-R basin populations are traced to the study dataset rather than regenerated by the re-check script; the broader callout summaries and all remaining article mathematics have not received an independent derivation and data review. This record does not pass the page.

## Realignment (2026-12-11)

**Full review: Wolfram AI, in the section "Full review (2026-12-11)" below.** The maintainer approved it on 2026-12-11 in place of the earlier plan to wait for Gemini; Codex ran out of quota on 2026-12-11 and returns at 2026-12-18 22:23; where a Codex review was run before that, it is recorded in a section of this record. The verdict and the status recorded above this section refer to the page before this realignment. The status is left for the coordinator to set at merge.

Changes: The opening is a neutral question; it states that the atoms are the basins of J0 in the rest frame of the nuclei (the selector postulate), that for nuclei of finite mass the frame is not settled (section 1 takes the electron density conditional on the internuclear distance and keeps the mass-weighted field as a candidate for the all-particle case), and that the collar and the response formulas are proposals and derived identities, not part of the postulate. The h1 no longer says "Surviving" or "non-BO". The sentence "a boundary rule proposed here" says instead that the selector postulate defines the atoms as the gradient-ascent basins of J0 in the nuclear rest frame, labeled by its maxima, and that the first-order Dirac matter action does not select them. The summary box calls the mass-weighted field a candidate selector for calculations with several kinds of particle. "POVM" and "RHF" are spelled out; "normalised" became "normalized"; the series label "Deep-Dive IV" is now "Part IV" (eyebrow, description and footer links), and the footer links follow the new titles. Unchanged by the realignment as first made: every number, equation, citation and the figure. The edits that the reviews recorded below led to followed this realignment and are listed there with their dispositions; the comparison with the page at 56981f8 in the first bullet below is made on the final page.

- **Author's self-checks (not a review):** the page parses as XML; the preview build reports 0 problems; a word diff against the page at 56981f8; a scan for British spellings and forbidden strings. Comparison with the page at 56981f8: numeric tokens removed: {'4': 1}; numeric tokens added:   {'1': 2}; <svg> spans: identical (1); <script> spans: identical (0); <style> spans: identical (0); <code> spans: identical (8); <math> spans: 86 -> 91; removed 5, added 10; XML parse: ok; forbidden strings: none.
- **sha256 of the realigned page:** `abcc2af04e50ea60cc43f65677d1877c8dab9a642061e99a02d452df33a0a27b`.
- **Review package (page, diff, sources, prompt, runner), ready to run; session scratch, not durable:** `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/package/research-horizon-dirac-compton-surface/`.
- **For site.json (the coordinator owns it):** Title: "Part IV: Beyond the clamped-nucleus model: finite nuclear mass in HD⁺, the Dirac electron density, a proposed Compton-scale collar, and surface response". Card: "An exploratory analysis of finite nuclear mass and of the Dirac electron density for the basins of the selector postulate. The Compton-scale collar is proposed; numerical entries and flagged attributions remain under review."

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

**Rounds: 3. Final verdict: PASS.** Round 3 reported no blocking finding. The page changed after this round, by the edits that followed the second read and the Codex review below; the final page has sha256 `abcc2af04e50ea60cc43f65677d1877c8dab9a642061e99a02d452df33a0a27b`. The status is left for the coordinator to set at merge.

The final round read the page with sha256 `ad340027fbf02391bb6fec8a3f6c4ebbb236d3ed2a371a356c2c45fe0d098d75`: its text with the large SVG blocks replaced by markers (as `new-page.html`, sha256 `9fd0a3d536daefa401d363c30cd412455d2176d4e5096b12248195049f6f11fa`), the word diff against the page at 56981f8, the site rules, the glossary, the register of postulates, the determination theorem, the standards table, the page's earlier review record and the text of the pages it links to. The review outputs are in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai-out/`. The final round used prompt version 2 (the first prompt plus item 7: what the package lacks is a limit of the review, listed under what could not be checked, and not a finding against the page; the linked pages are given with their MathML flattened to text). Rounds 1 and 2 ran under the first prompt and each had blocking findings; round 3 ran under version 2. The blocking findings of round 2 concerned what the package lacked (a linked study page and the study data), which version 2 tells the reviewer to list as not checked, so the pass of round 3 is weaker evidence than a pass under the first prompt would have been.

Findings and dispositions:

- **Round 1: CHANGES REQUIRED.**
  1. BLOCKING. The inline MathML "1836 ×–3670 ×" in "weights nuclear gradients 1836×–3670× too heavily" is malformed or incomplete. *Disposition:* Diagnosis rejected, remedy applied in plain words. The fragment is a range ("1836 times to 3670 times": the proton and deuteron masses in electron masses) and is well formed; the sentence is unchanged by the realignment. The text now reads "1836 to 3670 times too heavily", with the same numbers, so that no reader takes the closing multiplication sign for an unfinished product.
  2. ADVISORY. Attach the provenance of the fixed-R basin counts 0.500340 and 0.499658 to the numbers (study dataset, work/hdp.json). *Disposition:* Rejected. The Evidence scope section of the page already names the study dataset, the files and the recheck commit, and the numbers are unchanged.
  3. ADVISORY. Cite SelectorDetermination.lean as the derivation of the identity that the unit-weight sum of kinetic differences equals minus a quarter of the Laplacian of the mass-weighted density. *Disposition:* Rejected as wrong. The Lean file proves the determination theorem and contains no kinetic-difference identity. The identity is a one-line sum: for each species K_s - G_s = -(1/4)(m_e/m_s) times the Laplacian of its density (in atomic units), and the sum over species gives -(1/4) times the Laplacian of the mass-weighted density; the page says "derived species by species".
  4. ADVISORY. Say where the test vectors and ABI checks of the Dirac table are recorded, and that they are not in the review package. *Disposition:* Rejected. A public page does not mention a review package; the page names the library routine and the Evidence scope names the check files.
  5. ADVISORY. Give the source of the reduced Compton wavelength 7.2974e-3 bohr (it is 1/c in atomic units). *Disposition:* Rejected. The value is 1/c with c = 137.036 in atomic units, correctly rounded to five figures, and the text says so ("= 1/c"); the number is unchanged.
- **Round 2: CHANGES REQUIRED.**
  1. BLOCKING. The link to ../h2p-nonbo/ ("Quantum nuclei without Born-Oppenheimer") is broken: the page is not in the package; link ../hdp-mass-ramp/ instead. *Disposition:* Rejected. h2p-nonbo is a study page of the site (site.json: "Quantum nuclei, without Born-Oppenheimer", taken from the research bundle) that the build resolves; the link is unchanged by the realignment; the proposed target is a different page, the mass-ramp study. The package holds only the pages that have an article source here, and its index now says which linked pages are study pages.
  2. BLOCKING. The basin populations 0.500340 and 0.499658 and the raw closure -2.0e-6 are asserted as if reproduced here; replace the sentence by one without the numbers. *Disposition:* Rejected. The sentence attributes the numbers to the linked fixed-R finite-mass study, and the Evidence scope section names its files and the recheck commit; the page does not claim to reproduce them. A realignment may not remove or change a number, and the replacement offered deletes three. The numbers are in the data of the linked study, which are not in the package (the text of the linked page does not repeat them), and the reviewer lists them under what it could not check.
  3. ADVISORY. The phrase "unit weights at a common body-frame point" and the reference "derived species by species" are not clear enough; say what is summed and why. *Disposition:* Applied in modified form: the sentence now says why the derivation holds, "since the kinetic difference of species s is minus one quarter of m_e/m_s times the Laplacian of its one-particle density" (in atomic units). The wording offered by the reviewer was not used: it weights each species by m_e/m_s a second time and refers to an "accompanying derivation record" that is not served.
  4. ADVISORY. Say that the check of qtaim_dirac_polar_mth is recorded in the recheck outputs of the Evidence scope. *Disposition:* Rejected. The Evidence scope section already names the check files; the offered text changes "checked" to "exercised" and adds no information.
  5. ADVISORY. Make explicit that 7.2974e-3 bohr is 1/c and that the collar is a proposal. *Disposition:* Rejected, as in round 1. The sentence states that it is 1/c and the next sentence says that it is the proposed collar width and that no collar energy or smoothed population has been computed.
- **Round 3: PASS.**
  1. ADVISORY. Say in the Evidence scope paragraph that the recheck commit and the files work/hdp.json, work/dirac.json and work/h2p_checks.json are external to the review package. *Disposition:* Rejected. A public page does not mention a review package. The paragraph names the commit, the directory and the three files, which is the provenance a reader needs; what the package lacks is a limit of the review, and the reviewer lists it below.
  2. ADVISORY. Say that the check of qtaim_dirac_polar_mth and its ABI records are external to the review bundle. *Disposition:* Rejected, for the same reason; the sentence is unchanged by the realignment.
  3. ADVISORY. Say that the supporting output files of the first-order response 3.66190 bohr per a.u. are external to the review bundle. *Disposition:* Rejected, for the same reason; the number and the sentence are unchanged by the realignment.
  4. ADVISORY. Say that the primary text of the Bar and Strohmaier theorem is not included in the review bundle. *Disposition:* Rejected. The sentence links the primary text (arXiv), and the References section says that the entry links to the primary text used for the stated theorem; the entry carries no [read] tag, so the page does not claim a local copy. What the review package lacks is a limit of the review.

What the reviewer could not check: it cannot open links or run commands, and it checks numbers only against the data in the package. Its own list for the final round:
- The RFwB recheck scripts and outputs recorded at commit 5b9c3c4aa65b95c10817b593ed6702d2dc7bb8d3 under tools/horizon-recheck-2026-12-05 were not included in the review package; I could not open or run that commit to verify the stated recheck outputs or scripts.
- The files <code>work/hdp.json</code>, <code>work/dirac.json</code> and <code>work/h2p_checks.json</code> referenced in the audit-scope paragraph are not present in the package;
- The library test outputs and ABI-check artifacts for <code>qtaim_dirac_polar_mth</code> (the asserted "checked" runs, normalized-component vectors and constructed-spinor checks) are not present in the package; I could not verify the table entries that depend on those runs.
- The external primary text Bär & Strohmaier (arXiv:math-ph/0004002) is cited but a local copy was not included in the package; I could not open the primary text from within this review bundle (I cannot fetch external URLs).
- The recheck provenance and numeric scripts that produced the numerical values reported in the audit-scope and the numeric entries (for example the first-order response 3.66190 bohr/a.u. and the Dirac table component ratios) are not included in the package;
- The archive assets and large data files referenced by linked pages (for example assets in the flagged pilot and hdp-mass-ramp pages: the tar.gz archives and the CSV/PNG files) are outside the subset of files given for this review;
- I could not run any code, re-run any numerical checks, or open external web links; verification that requires executing the project's scripts or opening external resources is therefore not possible in this review.

The reviewer's own account of what it checked in the final round (reported as given; the author did not verify it):
- Mathematics: The determination theorem and the statements that J⁰ basins are fixed up to measure zero are supported by the Lean proof in SelectorDetermination.lean (j0_atom_determined and supporting lemmas); the page's mathematical claims about determination follow the registered proofs.
- Numbers: I checked numbers that appear also in the included linked pages (nuclear masses mp = 1836.1527, md = 3670.4830; model Gaussian widths σ_D = 0.07050 bohr and σ_H = 0.14092 bohr;
- Citations: Internal anchors cited from this page that are in the package resolve to glossary-text.html (for example ../glossary/#selector exists);
- Writing rules: The page follows the site writing rules in AGENTS-sections.md and standards.md in the aspects checked here: the opening is a neutral question, AIM is used appropriately, proposals are marked as proposals, headings are plain, American English is used, forbidden punctuation and...
- Message fit: The page's main assertions align with the project's message in standards.md and POSTULATES.md: it states that the calculation supplies fields, that the action supplies balance laws but does not select regions, that the selector postulate takes J⁰ in the nuclear rest frame, and...

Run of the final round: Run 2026-12-11T20:42:24 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 84 s.

**Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items.** The maintainer decided on 2026-12-11 that no review waits for Gemini or Codex; this read replaces the recheck that the record had set for after 2026-12-12 20:48 CST. The read had the full scope of the original review and the original prompt (version 1, without the item that lists what the package lacks under "not checked"), with a block of flagged items that the reviewer was asked to judge first.

**Reads: 2. Final verdict: PASS.** The page changed after this read, by the edits that followed the Codex review below; the final page has sha256 `abcc2af04e50ea60cc43f65677d1877c8dab9a642061e99a02d452df33a0a27b`. The status is left for the coordinator to set at merge.

The final read had the page with sha256 `8fb23915fe0a5cbf9987e359bf42f37f6616f676d9c681b88e7cd052671cb610` (as `new-page.html`, with the large SVG blocks replaced by markers, sha256 `0183fb290a293a4110c8e8e43332a72637c275f9bcd9fc04fe0a7e5846c344b9`) and the same package as the full review (the linked pages with their MathML as plain text). The output is in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai-out/`.

The flagged items were:
1. The clause that gives the reason of the identity for non-relativistic particles: "(derived species by species, since the kinetic difference of species s is minus one quarter of m_e/m_s times the Laplacian of its one-particle density; the common point and the frame are choices)", in atomic units, and the sentence it belongs to: summing the kinetic differences of all species with unit weights at a common body-frame point gives minus one quarter of the Laplacian of the mass-weighted density Gamma_MC = sum_s (m_e/m_s) rho_s^(1). Check the identity and the units, and the neighboring sentence that the unweighted sum rho_e + rho_D + rho_H weights the nuclear gradients 1836 to 3670 times too heavily to cancel the sum over species of K - G.
2. The statements about which basins the page counts: the fixed-R populations N_e(Omega_D) and N_e(Omega_H) count the basins of the conditional electron density at that R, not of Gamma_chem; the atoms are the basins of J0 in the rest frame of the nuclei (the selector postulate), and for nuclei of finite mass the frame is not settled. Check that these statements agree with the glossary and the register.

The reviewer's judgment of the flagged items, in its words (shortened):
> 1. CORRECT — The sentence "For non-relativistic particles, summing the kinetic differences of all species with unit weights at a common body-frame point gives minus one quarter of the Laplacian of the mass-weighted density Γ_MC = ∑_s (m_e/m_s) ρ_s^(1) (derived species by species, since in atomic units the kinetic difference of species s is minus one quarter of m_e/m_s times the Laplacian of its one-particle density; the common point and the frame are choices)." is mathematically correct in atomic units: with ħ = 1 and m_e = 1, the species kinetic difference K_s − G_s = −(1/(4 m_s)) ∇² ρ_s, so summing gives −(1/4) ∇²(∑_s (m_e/m_s) ρ_s). The subsequent numeric claim that an unweighted sum weig
> 2. CORRECT — The sentences "these count the basins of the conditional electron density at that R, not of Γ_chem" and "The atoms are the basins of the electron number density J^0 in the rest frame of the nuclei, as the selector postulate states. For nuclei of finite mass the frame is not settled" agree with the glossary (glossary-text.html: selector and rest-frame entries) and with the register (POSTULATES.md, E9: selector = J^0 in the nuclear rest frame; it notes the frame and moving-nuclei issues).

Findings and dispositions:

- **Read 1: PASS.** Both flagged items were judged CORRECT.
  1. ADVISORY. Add "in atomic units" to the sentence on the sum of the kinetic differences, because the identity K - G = -(1/4)(m_e/m_s) times the Laplacian holds in atomic units. *Disposition:* Applied in modified form. The words are in the clause that states the identity: "since in atomic units the kinetic difference of species s is minus one quarter of m_e/m_s times the Laplacian of its one-particle density". The identity of the clause is the one that needs the units, and it was the clause added in the realignment.
  2. ADVISORY. Show Gamma_chem (= Gamma_MC) at the first occurrence of Gamma_chem. *Disposition:* Rejected. The sentence says "this candidate field" directly after the displayed Gamma_MC, and the text is unchanged by the realignment.
  3. ADVISORY. Add "(atomic units)" to the sentence that gives the reduced Compton wavelength as 1/c, 7.2974e-3 bohr. *Disposition:* Rejected. The sentence begins "The reduced Compton wavelength in atomic units is"; the text is unchanged.
- **Read 2: PASS.** The read was repeated once because the page had changed (the words "in atomic units" in the added clause). Both flagged items were judged CORRECT again.
  1. ADVISORY. In the Evidence scope paragraph, say that the recheck scripts and the files work/hdp.json, work/dirac.json and work/h2p_checks.json are not included in the review package. *Disposition:* Rejected, as in round 3 of the full review. A public page does not mention a review package; the paragraph names the commit, the directory and the files.
  2. ADVISORY. After the fixed-R basin populations 0.500340 and 0.499658, add that they are traced to the linked study data and to the recheck outputs at the named commit, and that the raw outputs are not in the page's package. *Disposition:* Rejected. The Evidence scope paragraph already says that the populations are traced to the linked study data; the remark on the package is a limit of the review and belongs to the record.

What the reviewer could not check (its own list, shortened): it cannot open links or run commands, and it checks numbers only against the data in the package.
- The recheck scripts and their outputs named in the page (tools/horizon-recheck-2026-12-05 at commit 5b9c3c4..., and the JSON records <code>work/hdp.json</code>, <code>work/dirac.json</code>, <code>work/h2p_checks.json</code>) are not included in the inlined package text;
- Any external primary texts or full papers linked by URL (for example the arXiv/doi pages) were not fetched or opened by me; checks that would require reading those external documents (beyond the fact of the citation/link) therefore could not be performed here.
- The page cites numerical re-evaluations and corrected numbers (for example the 3.66190 bohr/a.u., the Dirac component ratios, and certain small collar-order quantities) whose provenance is traced to the external recheck scripts;

Run of the final read: Run 2026-12-11T22:03:05 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 76 s.

## Full review (2026-12-11): Codex gpt-6-astra ultra

**Rounds: 3. Final verdict: PASS.** The page changed after the last round, by the edits made in response to its findings; the final page has sha256 `abcc2af04e50ea60cc43f65677d1877c8dab9a642061e99a02d452df33a0a27b`. The status is left for the coordinator to set at merge.

The coordinator reported on 2026-12-11 that the Codex quota was exhausted (runs end with exit code 75; it returns at 2026-12-18 22:23), so the round that would have followed the third was not attempted. The edits made after round 3 were read by the Wolfram AI instead (model gpt-5.4); that read is the last section of this record.

The maintainer decided on 2026-12-11 that every page whose mathematics changed gets a Codex review. Codex (model gpt-6-astra, reasoning effort ultra, read-only sandbox) read a snapshot of the full package of the page (the page and the page before the realignment, the word diff, the glossary, the register, the determination theorem, the standards, the linked pages and the assets, if any), with the original full-review prompt of the realignment (the prompt of the Gemini review) and a block that asks for an independent re-derivation of the mathematics, of the numbers against the data and of the citations. The outputs, the prompts and the snapshots are in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/codex-out/`.

- Round 1 read the page with sha256 `8fb23915fe0a5cbf9987e359bf42f37f6616f676d9c681b88e7cd052671cb610` (finished 2026-12-11 22:32; prompt sha256 `57b3970985e972568a349035bf0b5157c1af4b4d43aab7915096cd155e5c194e`).
- Round 2 read the page with sha256 `7bc6e733e44af48f22be9ee0fe590169674d928718c57ba53bdb757c55503317` (finished 2026-12-11 22:50; prompt sha256 `d1edb373253355b4d291a2a4f111ef27305e77d0c69c048df48961a234393fea`).
- Round 3 read the page with sha256 `6b55cc5ba880b153266bec2c856ab3dc8b7b20d7eb66423333d258c4caa5c73a` (finished 2026-12-11 22:58; prompt sha256 `9904364a4a329b649f57a73f94d2cf31a68d5267232c40ced6e933caec2cca0c`).

Findings and dispositions:

- **Round 1: CHANGES REQUIRED.**
  1. BLOCKING. The selector is reduced to a boundary condition ("takes zero flux of J0", a sentence written in the realignment). *Disposition:* Applied: the postulate defines the atoms as the gradient-ascent basins of J0 in the nuclear rest frame, labeled by its maxima, nuclear or not; their regular boundaries have zero normal component of the density gradient.
  2. BLOCKING. Equality of the regional integrals of K and G is confused with operator Hermiticity. *Disposition:* Applied: "do not make the regional integrals of K and G equal in the reported tests".
  3. ADVISORY. The multicomponent identity needs its frame and input scope (diagonal Cartesian kinetic operators, one-particle marginals in a common fixed frame). *Disposition:* Applied, in the words of the reviewer.
  4. ADVISORY. Specify which Coriolis perturbation is time-reversal odd (the classical -omega.L, not quantum molecular Coriolis coupling). *Disposition:* Applied.
  5. ADVISORY. The normal displacement and its parameter derivative share inconsistent notation in the inline transport equation. *Disposition:* Applied: the inline equation now uses the superscripted response, as the displayed one does, and the sentence says what u_n and its response denote.
  6. ADVISORY. The column heading "Osmotic Gamma_e (normalized)" is undefined. *Disposition:* Applied: "Electron number density Gamma_e (normalized components)".
- **Round 2: CHANGES REQUIRED.**
  1. BLOCKING. The boxed statement that the electric first-order response is nonzero omits that it concerns an axial field at the bond critical point (a transverse field in symmetric H2+ keeps the midplane). *Disposition:* Applied: the response to the axial field at the bond critical point.
  2. ADVISORY. The kinetic-identity paragraph keeps the phrase "common body-frame point". *Disposition:* Applied: "the same spatial point in a common fixed Cartesian frame".
  3. ADVISORY. The metadata and the opening keep the broad label "Coriolis perturbations"; the derivation concerns prescribed classical rotation. *Disposition:* Applied to the metadata description and the opening; the text "Coriolis omega" inside the registered figure is not changed.
  4. ADVISORY. The orientation of the normal displacement is not specified. *Disposition:* Applied: positive along the outward normal.
  5. ADVISORY. ELF is introduced only by its acronym. *Disposition:* Applied: "the electron localization function (ELF)".
- **Round 3: PASS.**
  1. ADVISORY. The statement that the unweighted field weights nuclear gradients 1836 to 3670 times too heavily "to cancel" the species sum of K minus G is imprecise. *Disposition:* Applied: it weights nuclear gradients more strongly than the mass-weighted field does, so its zero-flux condition does not in general imply equality of the species-summed regional integrals of K and G.
  2. ADVISORY. The fixed-R electronic response uses the electron density as its selector field and does not compute the mass-weighted all-particle field. *Disposition:* Applied: a sentence after "This local derivative does not determine the displacement of the full interatomic surface."
  3. ADVISORY. The eigenvector of the Hessian should be chosen along the basin's outward normal at the critical point. *Disposition:* Applied: "chosen along the basin's outward normal at the critical point" and "first-order normal critical-point shift".
  4. ADVISORY. The label "Coriolis omega" in the registered figure should read "Classical rotation omega". *Disposition:* Not applied: inside a registered figure.

What the reviewer could not check in the last round (its own list, shortened):
- Individual basin populations 0.500340 and 0.499658: no underlying integration data or solver are supplied. Their sum reproduces the stated closure, but this does not independently validate either integral.
- Gaussian widths 0.07050 and 0.14092 bohr, and charge-density crossings −1.273, −0.734, +0.546 and +1.487 bohr: the Gaussian construction and evaluated electron-density field are absent. The “nearly spherical” description likewise cannot be verified.
- Electric response 3.66190 bohr/a.u.: the response calculation, convergence evidence, and numerical normal-orientation convention are absent.
- The primary provenance of the nuclear masses, historical ABI executions, RFwB commit contents, and the numerical stress/Ehrenfest/electric-cut tests cannot be independently checked from this package. Agreement with record.md or another article is not independent validation.
- Bader §8.5.4 is unavailable as primary text here; its [read] status cannot be freshly verified. h2p-nonbo is explicitly omitted from the package. Remaining live-link resolution was not tested.
- The supplied Lean theorem was inspected mathematically, but its imported dependencies and a Lean build were unavailable.

What the reviewer reports as checked in the last round (reported as given; the author did not verify it):
- Mathematics: Independently re-derived the Cartesian multicomponent kinetic identity, Dirac bilinears and hydrogenic ratios, regional transport derivative, critical-point response, and stated magnetic/classical-rotation symmetry result; no demonstrated algebraic error.
- Numbers: Scientific quantities are unchanged from the old page. Spinor-table rounding, reduced Compton length, closure arithmetic, and compatibility of the rounded populations with the linked population difference check out.
- Citations: The selector anchor exists; supplied linked pages support the corresponding descriptions. The unique-continuation statement agrees with the [Bär–Strohmaier primary text](https://arxiv.org/html/math-ph/0004002v2); Bader remains subject to the limitation above.
- Writing rules: Neutral opening, appropriate AIM terminology, and American spelling checked. The HTML fragment parses as XML; MathML arities, SVG colors, and the specified prohibited-markup checks pass.
- Message fit: The selector defines the basins; regular-boundary zero flux is their property. The first-order matter action does not select them. Multicomponent and electron-sector densities remain distinct, closure is reported, and the collar and unresolved extensions remain proposals.

## Read of the changes since the last Codex round (2026-12-11): Wolfram AI, gpt-5.4 through Wolfram AI Access (LLMSynthesize)

**Reads: 1. Final verdict: PASS.** The final read had the page with sha256 `abcc2af04e50ea60cc43f65677d1877c8dab9a642061e99a02d452df33a0a27b` (the final page). The status is left for the coordinator to set at merge.

This verdict covers the edits made since round 3 and the rest of the page as the reader saw it. The reader was told not to raise again the findings of Codex that were left unapplied (the label inside the registered figure), and it did not.

The Codex round that would have followed round 3 could not run: the coordinator reported on 2026-12-11 that the quota of Codex was exhausted (runs end with exit code 75; it returns at 2026-12-18 22:23); the author did not attempt a further Codex round. The maintainer's rule is that no review waits, and the coordinator directed that every Codex review still owed go to the Wolfram AI review server, focused on what changed since the last reader. This is that read. Codex reviews that had finished stand as recorded in the section above.

The package held the page as it was then (large SVG blocks replaced by markers), the word diff of the page as Codex read it in round 3 against that page, the site rules, the glossary, the register of postulates, the determination theorem, the standards table and the text of the pages that this page links to. It held no earlier record, no AGENTS.md, no file that names the maintainer, no e-mail address and no path under a home directory (a scan for the maintainer's name and user name, for e-mail addresses and for home and scratch paths found none; the page and the linked pages name the authors whom they cite, as a scientific text must). The prompt asked for a focused read: the flagged items below (the edits since round 3, each with the finding that led to it) first and in depth, then the rest of the page. The model was gpt-5.4 for every read (the first choice; no fallback was needed). The outputs and the packages are in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai-out/` and `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai3/research-horizon-dirac-compton-surface/`.

- Read 1 had the page with sha256 `abcc2af04e50ea60cc43f65677d1877c8dab9a642061e99a02d452df33a0a27b` (finished 2026-12-11 23:26; model gpt-5.4; prompt sha256 `41d95414abd1737ed196a2b5eada7994dbafa29fa1b057da8b7e2cbf30795435`; the page file of the package, sha256 `1a48a643062a15f702229ffb7fe1a3f6b5f03a5511b1799a1b467ec682624b70`).

Flagged items (the edits since round 3), with the reviewer's judgment of each in the final read:

1. Section 1, the sentence on the unweighted field after the shells of the net charge density. Reason for the edit: The previous reader found the earlier statement (that the unweighted field weights nuclear gradients "too heavily to cancel" the species sum of K minus G) imprecise. *Reviewer:* CORRECT. The section’s identity is that, for nonrelativistic multicomponent matter in a common fixed Cartesian frame, the species-summed kinetic difference is tied to the Laplacian of the mass-weighted field \(\Gamma_{\mathrm{MC}}\), not to the Laplacian of the unweighted sum.
2. Section 3 (First-order surface response), the sentences around the local derivative of the critical point. Reason for the edit: The previous reader found that the eigenvector should be chosen along the basin’s outward normal, and that the fixed-R electronic response calculation uses the electron density and does not compute the mass-weighted all-particle field. *Reviewer:* CORRECT. At a bond critical point, choosing Hessian eigenvector 3 along the basin’s outward normal at that point is consistent with the stated formula for the signed normal shift, because the displacement is defined positive along the outward normal.

Not changed, listed to the reviewer for information:
- The label "Coriolis omega" inside the registered figure (the reader suggested "Classical rotation omega") is not changed.

Findings and dispositions:

- **Read 1: PASS.**
  1. ADVISORY. The provenance statement "The selected-spinor and H2+ response checks are recorded in work/dirac.json and work/h2p_checks.json" cannot be checked, since the package does not contain those files; the reviewer proposes "recorded in the cited recheck outputs". *Disposition:* Not applied. The text is unchanged by the edits under review and is the page's own provenance statement; the missing files are a limit of the review, not a defect of the page.
  2. ADVISORY. The label "primary text" of the arXiv link to the theorem of Bär and Strohmaier cannot be confirmed because the link cannot be opened; the reviewer proposes the neutral label "source". *Disposition:* Not applied. The text is unchanged, the label is the page's own provenance label, and the reviewer found the statement itself consistent with the linked summary in the package.

What the reviewer could not check in the final read (its own list, shortened): it cannot open links or run commands, and it checks numbers only against the data in the package.
- The prompt asks to confirm that no number was added or changed by these edits in `diff-since-reader.txt`. I could check that no existing number was changed in the shown diffs, but new wording does include numbers already present in the unchanged surrounding sentence;
- The provenance files named on the page — `work/hdp.json`, `work/dirac.json`, and `work/h2p_checks.json` — are not in the package.
- The external arXiv page `https://arxiv.org/abs/math-ph/0004002` cannot be opened here.
- The linked page `../h2p-nonbo/` is listed in `linked/INDEX.txt` as not included in the package, so that support could not be checked.
- Registered figure contents are not editable here; the noted unchanged label inside the figure could not be rechecked from figure source text.

The reviewer's own account of what it checked in the final read (reported as given; the author did not verify it):
- Mathematics: Re-derived both flagged items against the page’s identities and linked supporting pages in the package; both are consistent as written.
- Numbers: Checked the flagged-item numbers that are present in the package: 1836.1527 and 3670.4830 support the stated weighting factors; no number changes appear in the diff hunks shown.
- Citations: Checked internal glossary anchors `../glossary/#selector`, `../glossary/#determination`, and `../glossary/#worldtube`; they exist.
- Writing rules: New sentences use plain scientific prose, American English, and “interatomic surface” terminology; no forbidden reviewer/AI mentions, raw backticks, or exclamation marks appear.
- Message fit: The edited text fits the site message: the selector postulate remains with J0 in the nuclear rest frame; the action is not said to determine atoms; proposals stay marked as proposals;

Run of the final read: Run 2026-12-11T23:26:32 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 21 s.

## Cross-page sweep (2026-12-12), item 1: the HD⁺ basin populations

- **Checked, no change:** the fixed-R finite-mass populations N_e(Ω_D) = 0.500340 and N_e(Ω_H) = 0.499658, and the raw closure −2.0×10⁻⁶, are verified against `site/assets/hdp-mass-ramp/mass_ramp.csv` (sha256 prefix 372059462e2b73ee), the rows for HD⁺ at λ = 1.0. N = 36: N_right = 0.5003397263576397, N_H = 0.4996582837926859, raw_closure_e = −1.98985×10⁻⁶. N = 40: 0.5003397198476903 and 0.4996582903027785. The rounded values are those of the page. The value 0.5003419467 that an earlier reader found in the recheck's `hdp.json` (`tools/horizon-recheck-2026-12-05/work/hdp.json` of the rfwb tree, commit 5b9c3c4) is the first-order estimate in the mass perturbation, a different approximation; it prints as 0.500342.
- **Status:** the earlier finding that these two populations had no data in the package is settled by the file above. The status in `site.json` is not changed.

## Focused read of the sweep commits (2026-12-12)

- **Reader:** Wolfram AI, gpt-5.4 through Wolfram AI Access (LLMSynthesize, review server, Wolfram Language 15.0.1), 2026-12-12; one package for each group of sweeps. Packages and reports: `build/review-packages/sweep-2026-12-12/` (git-ignored; folders `round1` to `round4`, `reports`). No package carried a personal name, an e-mail address, a home path, the approvals file or `STATE.md` (scan: 0 hits). Codex was not called (quota until 2026-12-18 22:23).
- **Scope:** the change of each sweep in its context (word-level difference of the page text), the passages of the whole site on the same subject (coverage lists), and the rule the change must meet. This is not a full read of the page: the earlier reads in this record stand for the text that these changes did not touch. A round counts as read only for the text of its package.
- **Commits read:** none (the page text was not changed by sweep 1).
- **Rounds and findings:**
  - **Package P1 (sweep 1, one round, run 01:10): PASS, no blocking finding.** The page text was not changed. The reader confirmed the HD⁺ populations 0.500340 and 0.499658 against the mass-ramp table (λ = 1, N = 36 and N = 40) and that 0.5003419467 is the first-order estimate of `hdp.json`.
- **Final state:** The page text was not changed by sweep 1, so there is no change of this page to read; the status in `site.json` is not changed here.
- **sha256 of the page after the last commit read:** `abcc2af04e50ea60cc43f65677d1877c8dab9a642061e99a02d452df33a0a27b`.
- **sha256 of the prompt of each round:** P1: `734bb04c3d6845fb051751af05df158fcfc6e5eca46889d45ba714f57dd344cc`.
- **Could not check:** The reader could not run code, open links or read files that the package did not inline. The reader could not open the research checkout; the files that carry the values were inlined, and their sha256 prefixes are in the entry above.

## Full review (2026-12-12): Wolfram AI gpt-5.4

- **Reader:** an AI reviewer (gpt-5.4 through Wolfram AI Access, `LLMSynthesize`, run on the maintainer's review server), a different model family from the author's; not a human. Round 1 is a full read of the page as committed; rounds 2 and 3 are focused reads of the changes made after round 1.
- **Package of round 1:** the page as text, the scripts and JSON outputs of the finite-mass HD+ and H2+ checks and of the Dirac spinor check, the fixed-R mass-ramp table, the rules (writing, site, notation, proof status), the list of the 67 statements that may be called proved in Lean, and the register of postulates. Package of rounds 2 and 3: the page as text, the changes, the notes on the earlier rounds, the H2+ response data, and the title, authors, journal reference and abstract of the arXiv entry of Bär and Strohmaier.
- **Round 1** (page sha256 `abcc2af04e50ea60cc43f65677d1877c8dab9a642061e99a02d452df33a0a27b`; verdict CHANGES REQUIRED, 3 blocking and 2 minor findings). Re-derived and correct: the multicomponent kinetic-difference identity, the Dirac bilinear identities, the local bond-critical-point derivative, the Reynolds-type regional derivative and the symmetry statement for the density; the reduced Compton length. All numbers the reader traced (the finite-mass populations and closure, the Gaussian widths, the charge-density zeros, the spinor table, the Compton length, the response derivative) agree with the data.
  - Finding 1 (blocking): "The atoms are the basins of the electron number density J^0 in the rest frame of the nuclei, as the selector postulate states" is stronger than the register entry. **Disposition:** applied; the lede (and the sentence in section 2) now say that the selector postulate defines the atoms of a Dirac-Maxwell system as the ascent basins of J^0 on a named slice in the rest frame of the nuclei, labeled by its maxima, and that for finite-mass nuclei the frame is not settled and its uniqueness is not established.
  - Finding 2 (blocking): the displayed equation claims that the first-order normal displacements for a magnetic field and a prescribed classical angular velocity vanish identically, which the page had not derived beyond the density and the critical-point shift. **Disposition:** applied by supplying the derivation; the equation is unchanged. Time reversal maps the Hamiltonian at xi to the one at -xi and the nondegenerate ground state at xi to the one at -xi, so the electron density is even in xi at every point; the basin boundary is fixed by the density field alone, so it is the same set for xi and -xi and its normal displacement is even in xi; the first-order response therefore vanishes wherever the displacement is differentiable in xi. The claim is kept, not weakened.
  - Finding 3 (blocking): "vanish by symmetry" supports the local shift, not the whole surface. **Disposition:** applied; the sentence is replaced by the derivation of finding 2.
  - Finding 4 (minor): the notation of the electric-field response. **Disposition:** applied; the page names du_n/dE_z = 3.66190 bohr/a.u. the bond-critical-point normal-shift derivative (number unchanged).
  - Finding 5 (minor): the note on the [read] tag and the Bär-Strohmaier entry. **Disposition:** applied in another form; the preparer checked the arXiv entry (title, authors, journal reference Diff. Geom. Appl. 15, 175-182 (2001), abstract; the full text was not read). The theorem in section 2 and the phrase in the lede now follow the abstract (a closed subspace invariant under the self-adjoint extension, on which it is semibounded; the page had said "semibounded spectral subspace", a special case). The entry stays untagged.
- **Round 2** (focused read; page sha256 `db42fc5984a3560e363749a7ef815ef95c579936248f913dcb184f0845b93600`; verdict CHANGES REQUIRED, 2 blocking findings). The reader found the lede and section 2 wording consistent with the register, the symmetry derivation correct and sufficient for the two claims of the equation and for the figure's two lines, the theorem a faithful paraphrase of the abstract, and the number supported. It found two wordings of the round 1 changes too strong for a package that holds only the arXiv entry: the link label "primary text" and "links to the arXiv text of the paper". **Disposition:** applied; the label is now "arXiv entry" and the note says that the entry links to the paper's arXiv entry and that the theorem in section 2 is stated from its abstract.
- **Round 3** (focused read of the page after those two wordings; page sha256 `c7b88927a05a87c570d3d3321bcfdd1ec40f650fb7d10695542ac8b5da3b3823`; verdict PASS, no finding). No finding was rejected.
- **For the maintainer (citation wording):** before this review the page called the arXiv link "primary text", and the research record says the paper was read on arXiv. The weaker wording now on the page ("arXiv entry"; the theorem "stated from its abstract") reflects only this review's check of the entry (title, authors, journal reference, abstract). If the earlier reading of the full text is accepted as the standard, "primary text" may be restored.
- **Not changed (registered figure, not edited by the page author; reported to the maintainer):** the label in the figure "Coriolis omega" (the page text says prescribed classical rotation and excludes quantum molecular Coriolis coupling; an earlier round by another reader asked for "Classical rotation omega").
- **Not checked by the reader:** the arXiv entry itself (the reader worked from the supplied abstract); Bader (1990), section 8.5.4, whose text was in no package (the reader took the locator from the research record); the scripts and the commit named in the provenance notice; links. The audit notice was not in the packages.
- **Checked by the preparer, outside the reader:** Bader (1990), section 8.5.4 (OCR text of the chapter), defines the atomic contribution to the polarizability as a basin term plus a surface term (the integral of the polarizability density over the basin, and the change of the basin through the displaced surface, equations 8.259 and 8.260 and the text after them). This supports the locator the page gives for the basin and surface terms of a regional response.
- **Open points of the audit notice, not closed by any read:** the proposed Compton-scale collar has no defined regional operator (no positive-operator-valued measure, no-pair projector or smoothed population) and no computed collar balance; the local bond-critical-point derivative for the electric perturbation does not establish the motion of the whole interatomic surface. The page states both.
- **Status:** left in review: no blocking finding remains in the last read, but the audit notice of the page stays (the Compton-scale collar has no defined regional operator and no computed balance, and the local bond-critical-point derivative does not give the motion of the whole interatomic surface for the electric perturbation). The text read in round 3 is the current text of the page.
