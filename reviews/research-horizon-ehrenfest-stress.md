# Independent Review Record: `research-horizon-ehrenfest-stress`

- **Slug:** `research-horizon-ehrenfest-stress`
- **Source:** `site/articles/research-horizon-ehrenfest-stress.html`
- **Reviewer:** Independent read-only subagent `f2578b93-c74f-41e4-b6d2-9d7199852fe7` (`Triple-Stack and Jensen GTO Reviewer`)
- **Final Verdict:** `PASS` (two-pass audit; all Pass-1 findings remediated and verified in Pass 2)

## Scope Verified
1. **Physics, `{dyadic, G}` Algebra, & Numerical Ground-Truth (`H2O2`, `H2+`, `HeH+`):**
   - Verified Rank-Nullity obstruction ($\det\sigma(\mathbf{0}) = +9.828\times 10^{-3} \neq 0 \implies \ker\sigma = \{\mathbf{0}\}$ with eigenvalues $(-0.281493, -0.274561, +0.127165)\;\mathrm{a.u.}$) and Frobenius non-integrability ($\mathbf{v}_3\cdot(\nabla\times\mathbf{v}_3) = -3.888\times 10^{-3}\;\mathrm{bohr}^{-1} \neq 0$ vs $\hat{\mathbf{g}}\cdot(\nabla\times\hat{\mathbf{g}}) = -5.7\times 10^{-13}$) on chiral $C_2$ `RHF/6-31G*` $\mathrm{H}_2\mathrm{O}_2$.
   - Verified exact one-electron Ehrenfest identity $-\partial_j\sigma_{ij} = -\rho\partial_i V_{\mathrm{nuc}} = -\rho E_{\mathrm{nuc},i}$ ($q_e = -1$), Gauss's-law zero-charge trap $Q(\Omega^{\mathrm{ES}}) \equiv 0$, Singlet `FCI/cc-pVTZ` $\mathrm{HeH}^+$ ($R = 1.4632\;\mathrm{bohr}$) cuts ($z_{\mathrm{BCP}} = 1.272867$, $z_{\mathrm{ES}} = 0.765585$, $z_{\mathrm{Ehr}} = 0.832836\;\mathrm{bohr}$, $L = K - G = -0.23165\;\mathrm{Ha}$), and McWeeny 2-RDM cumulant decomposition $\mathbf{F}_{\mathrm{Ehr}} = -\rho\mathbf{E}_{\mathrm{tot}} + \mathbf{F}_{\mathrm{xc}}$.
2. **Pass-1 Remediations Applied & Confirmed in Pass 2:**
   - Added atomic-unit electron charge minus sign ($q_e = -1$) in $-\rho\mathbf{E}_{\mathrm{nuc}}$ (lines 55, 65) and $-\rho\mathbf{E}_{\mathrm{tot}} + \mathbf{F}_{\mathrm{xc}}$ (line 111), and clarified one-electron $\rho_2 \equiv 0$, $\mathbf{F}_c \equiv \mathbf{0}$, and self-exchange cancellation on $\mathrm{H}_2^+$/$\mathrm{HD}^+$.
   - Updated provenance tags (`Ayers 2000` and `Popelier 2001` set to `[record]`).
3. **MathML Core, SVG, & Site Guardrails:**
   - `118/118` `<math>` blocks, `1/1` `<svg>` diagram, and the full HTML fragment parse cleanly under `xml.etree.ElementTree`; `0` `mathvariant="bold"`, `0` `var(--` inside `<svg>`, `0` upstairs `BO`, `0` `!`, `0` raw backticks, `0` broken links, and `0` forbidden terms.

2026-12-04, typographic change only: the geometric algebra is now written 𝒢 (U+1D4A2) to distinguish it from the kinetic energy G; no mathematics, numbers, citations or verdicts changed.

2026-12-05, text corrected after this verdict (reviewed the same day, below): the quantum stress as the matter part of a chosen momentum entry rather than the translation row (the row and its displacement-term identity stated for one non-relativistic particle), and the atom as a choice. `review.status` was not changed.

2026-12-05, further correction (reviewed the same day, below): the stress-traction obstruction is stated at the points tested (section 1, its table and the summary card): a zero-traction wall needs det σ = 0 on it, no surface orthogonal to the tensile eigenvector passes through the second point, and whether walls of zero traction exist elsewhere is not shown. `review.status` was not changed.

2026-12-05, further correction (reviewed the same day, below): section 1 says which rule each test bears on (the second concerns walls of zero
traction after the rank is lowered by hand), states det σ ≠ 0 as the condition of the geometric algebra line, and adds
that for the hydrogen ground state every sphere about the nucleus has zero traction (derived). Removed: the sentence
that a bonded atom is expected to experience nonzero traction across its interatomic wall, which the page does not
show. The published clause that vanishing occurs only for the vector sum over the closed boundary at a stationary
nuclear geometry, removed in the earlier draft of this day, is wrong: for one atom that sum is minus the Ehrenfest force
on the atom, which need not vanish at a stationary geometry (a check outside the repository on a near-exact H₂⁺ ground
state at its equilibrium separation gives a nonzero value), and for a boundary around the whole molecule it vanishes at
every geometry in a stationary state. The table, the formula lines of section 1 and the figure say that the Frobenius
value belongs to the rule with one eigenvalue removed. `review.status` was not changed.

2026-12-05, independent review (reviews/site-suite-2026-12-05.md) of the corrections of 5 December, with that review's changes (conditions on the rule with one eigenvalue removed; the summary card and the description): the stress as the matter part of a chosen momentum entry and the translation-row identities; the atom as a choice; the zero-traction obstruction at the points tested, the hydrogen example (re-derived), and the removal of the sentence on traction across an interatomic wall. Passed. Not covered: numbers against data (the hydrogen peroxide values, and the near-exact H₂⁺ value cited in the record above, were not recomputed; the banner lists wrong HeH⁺ numbers) and citations. The verdict above reviewed the page at 3c50e53; e42b91d changed it afterwards without a record. `review.status` was not changed and does not record a completed review of the current numbers and citations.

5 December 2026, at the maintainer's request: `review.status` stays `passed`. This page was changed after its last review
without a record (e42b91d); the numbers and citations of the current text have not been re-reviewed, and a re-check is queued.

2026-12-05: the banner item calling the formula for the zero of the Ehrenfest force wrong is corrected. The page's formula,
z = R√Z_A/(√Z_A + √Z_B) from nucleus A, is right and has stood since 3c50e53; the audit of 4 December quoted it without the
square roots. The independence of that zero from external laser fields is wrong, as the banner still says.

2026-12-05, independent re-check of the numbers and citations (reviews/site-horizons-recheck-2026-12-05.md), by an AI
reviewer agent, with the changes of that review. Verified: the H₂O₂ midpoint eigenvalues and determinant (spherical d),
z_BCP = 1.272867, z_Ehr = 0.832836, the shift −0.4400. Changed: the Frobenius value is −3.889e−3; the value of ĝ·(∇×ĝ)
was finite-difference round-off and is stated as the identity it is; the H₂O₂ geometry and the spherical d functions are
stated (cartesian d give −5.99e−3); z_ES = 0.765584; on Bader's surface Q(H) = +0.9340 (|L| < 2e−13 Ha on the traced
surface); on the surface of E_tot through its axial zero Q(H) = +0.5837 and L = −0.2479 Ha (volume integral and surface
flux agree, and the flux through a far cap reproduces Q to 1e−10), on the plane there +0.6025 and −0.2189; on the
Ehrenfest plane L = −0.1947 Ha, the surface through that zero not being computed (the traced line of the force ends at a
further zero off the axis); F_xc points along the axis toward He for z > 0.03 bohr, not monotonically in size; z_Ehr and
the plane value belong to −∇·σ of the cc-pVTZ wave function; the zero of −ρE_tot + F_xc, by the other route, is 0.8112,
so only the first digit of z_Ehr is independent of the route; the proton-side density maximum lies at z = 1.368, 0.095
bohr from the nucleus (no cusp in this basis), and the small N(H) depends on it; the card follows. Citations: Bader 1990
(§6.1, eqs. 6.11–6.16) and Doran and Lasenby 2003 (§11.5) read; the others checked only as bibliographic records, or per
the research code's records, and not read. Marked not yet verified: Ayers 2000, Popelier 2001 (the research record, from
the abstract, gives atomic charges as field flux through zero-flux surfaces of ρ) and Cancès et al. 2004 (record:
electron-number probabilities). The corrected values come from the reviewer's scripts outside this repository. The
mathematics was not re-reviewed beyond the statements named. The three earlier banner items are removed; one on the
unverified attributions and on the corrected values coming from scripts not yet in a repository is added.
`review.status` was not changed.

Beyond numbers and citations, in the same change: the description, opening and section 2 heading no longer claim a
computation on H₂⁺ or that both surfaces fail there.


## 2026-12-07 audit correction (source correction; not a pass)

The article now scopes the corrected numerical comparisons as exploratory and not reproducible from this repository, and marks the specified Ayers, Popelier, and Cancès attributions as unchecked against full texts. Those exact gates remain active; this note is not a pass.

## 2026-12-07 evidence follow-up (scope correction; not a pass)

The preceding note accurately said the artifacts were absent from the QTAIM repository, but it left the impression that no versioned recheck was available. The scripts and JSON outputs are tracked in the separate RFwB repository at commit `5b9c3c4aa65b95c10817b593ed6702d2dc7bb8d3`, under `tools/horizon-recheck-2026-12-05/`. The committed files include `work/mol_checks.py` and `mol_checks.json` for the H₂O₂ stress and principal-direction values, and `work/heh.py`, `heh_planes.json`, `heh_bader.py/.json`, `heh_esurf.py/.json`, `heh_zehr2.py/.json`, and `heh_fxc.py/.json` for the HeH⁺ cuts, basin integrations, and alternate force route. Running `sha256sum -c SHA256SUMS` from that directory verified every listed script hash. The outputs are tracked in the commit, though the checksum manifest covers scripts rather than JSON outputs.

I inspected those scripts and stored outputs; I did not rerun the PySCF calculations. The scripts specify molecular geometries and basis choices, but the archive has no dependency lockfile and omits large intermediate arrays and logs. Its outputs are computational rechecks, not comparison to an independent external quantum-chemistry reference. The article's numbers therefore remain exploratory and scoped to the particular cuts, points, and traced surface.

The HeH⁺ stress-divergence root is `z = 0.8328360547` bohr, while `heh_zehr2.py` reports `z = 0.8111985216` bohr for `−ρE_tot + F_xc`; the same archive preserves both results but does not resolve the discrepancy. The table identifies its root as the stress-divergence route. The H₂O₂ `v₃·(∇×v₃)` value is `−0.0038886982 bohr⁻¹` for spherical d functions; the same script gives `−0.0059878984 bohr⁻¹` for Cartesian d functions. The page now states that the pointwise rank/eigenvector results depend on the displayed stress representative. No scan of other stress gauges or proof about global zero-traction walls is available.

The unverified Ayers, Popelier, and Cancès claims have been removed. Record-only source attributions to Schwinger, Bader 1980, Frobenius, Nielsen–Martin, Godfrey, and McWeeny have also been removed from this page. The one-electron stress-divergence identity, the divergence-free stress-gauge shift, the local principal-direction obstruction, and the pair-density force split are stated as direct derivations from their definitions and Schrödinger/Coulomb assumptions. Bader 1990 and Doran–Lasenby 2003 remain, scoped to the reviewed passages and to the geometric-algebra background; the latter is not cited as validation of the project-specific dyadic embedding.

The text now distinguishes local traction from integrated electronic force and both from nuclear force. A divergence-free gauge shift preserves the closed-surface flux while changing local traction and potentially changing the pointwise rank and principal directions. The one-electron force identity is qualified at density nodes, where the force density also vanishes. The canonical row is denoted `Π_i^j`, keeping the project's `Γ_{i,j}` notation for the proposed flux-traction matrix. These corrections do not complete a review of all article claims or change `review.status`.

Remaining proof/data gaps: the finite-basis force-route residual is unresolved; the PySCF environment is not pinned; no independent reference comparison was made for the molecular numbers; no alternative stress-gauge calculation or global surface search was performed; and the candidate `F_xc·n = 0` surface has not been computed. `review.status` remains unchanged.

## Realignment (2026-12-11)

- **Status:** full review done on 2026-12-11 by the Wolfram AI (section "Full review (2026-12-11)" below); Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items: PASS (section "Full review (2026-12-11)" below). The realignment was made by Claude (Sonnet 5.5); the reviewer is an AI of a different family, not a human. The page status in `site.json` is left for the coordinator to set at the merge.
- **Page:** `site/articles/research-horizon-ehrenfest-stress.html`, sha256 `777439bacf39337c722abcaa6b3b231e8fa54fb172ec467bef658160ae005191`. Before the realignment (commit `56981f8`): `d11e2f005dad6379cf9d1bc4ac510c2cb12ccc9802735b553770d0e6490be90c`.
- **Class:** framing, because the opening is rewritten as one neutral question that places the page in the argument (the calculation supplies the fields; the action gives balance laws for every region; a selector, the selector postulate, chooses the atoms; the atomic properties follow). It is therefore not eligible for the quick diff check.
- **Changes:**
  - Title, heading and eyebrow: `Interrogating Ehrenfest force, electrostatic, and quantum stress-tensor partitions` became `Stress, force, and electrostatic criteria for atomic boundaries`; `Deep-Dive I` became `Part I`.
  - Opening: one neutral question (which mechanical rules could cut a molecule into atoms and how they compare with the zero-flux condition of the density), then the argument in order: the calculation supplies the fields; the action supplies balance laws that hold for every region, among them the integrated Ehrenfest force, and does not choose the region; the selector postulate (J0 in the rest frame of the nuclei; gradient-flow basins fixed up to measure zero under the stated hypotheses; for the nonrelativistic electron density, Bader's zero-flux atoms) chooses it. The three candidate rules are listed in the order of the sections (stress traction, Ehrenfest force density, total electric field). The closing sentence states that the tested regional-value and flux criteria do not determine atoms and points to Summary Hub section 3 for what the regional action does under displacements of the boundary, with its conditions and its status.
  - Terms: `2-RDM cumulant`, `pure two-body cumulant force` and `cumulant-hole diagnostic` became `exchange-correlation pair-density force` and `exchange-correlation force diagnostic`; `Bader osmotic` became `Zero flux of the density (Bader)`; QTAIM became AIM.
  - Labels: `Gauss Charge Trap` and `zero-charge trap ... kinetic Hermiticity collapse` became `Ehrenfest Force and Gauss's Law` and `Gauss's law for E_tot . n = 0 and the regional kinetic difference in HeH+`.
  - Figure (not compiled): `Bader's Osmotic Horizon` became `Bader's Zero-Flux Surface`, `Bader IAS` became `Bader zero-flux surface`, `K = G` became `K ~ G`, `density-gradient surfaces are locally integrable` became `density level surfaces are locally integrable`. The text says `the unit normal to a density level surface` where it said `the unit density-gradient normal`.
  - One clarifying sentence after the displacement identity: the Lagrangian density is the gradient-form Schrodinger density on the stated stationary eigenfunction.
- **Numbers:** Added: indices and constants of formulas only: the 0 of J0, the factor 2 of the Witt identity, and the factors 1/2 and indices of the new Witt definitions. No value changed. (Method: the numeric tokens of the visible text, including formulas and figure text, of the base page and the new page were compared.)
- **Self-checks:** Preview build (`python3 tools/build_site.py --preview`) reports 0 problems; the source parses as XML (the build checks it and its list of forbidden terms). No raw backtick or mathvariant added, no exclamation mark added, every contents anchor resolves, and every link into the glossary (`#selector`, `#determination`) resolves. American spelling: none of the usual British forms left (`labelled`, `centre`, `towards`, `normalisation`). The visible text was read word by word against the base commit.
- **Independent review before the pause (Codex, 2026-12-11):** an AI reviewer (OpenAI Codex, model gpt-6-astra at ultra reasoning effort, read-only), independent of the author. One round, on the earlier state of the page, sha256 `77d3f64f625fe495ad5d9046b045f9354f45f25e95dbf30e6be1b938eee98612`. Verdict: **CHANGES REQUIRED**. The Codex account then became unavailable (until 2026-12-16), so the corrected page was not reviewed again.
  - Findings applied:
    - A1 (the opening leaves the tested criteria and the variation class unspecified): applied, first with both halves of the stationarity statement in the opening; after the Codex round that was shortened to a pointer to the hub paragraph, so that the status of the argument (proved vanishing; displacement step and Maxwell statement not yet proved) is stated once.
    - A2 (the defined rho_xc = rho_2 - rho rho includes exchange and is not the conventional fermionic 2-RDM cumulant): applied (terms above).
    - A3 (Gauss Charge Trap is rhetorical; a nonzero K - G does not establish kinetic Hermiticity collapse): applied (labels above).
    - A4 (K = G beside a computed charge, while the data record L = -1.55e-13 Ha): applied in the figure (`K ~ G`).
    - A5 (the gradient-normal integrability comparison concerns density level surfaces): applied, wording only.
    - A6 (Interrogating and Deep-Dive are promotional): applied (title, heading, eyebrow; the series label is now Part I to IV in this page and in the hub).
    - B1 (the displacement identity needs the gradient-form Lagrangian representative): applied as a clarifying sentence.
    - B2 (the Witt normal and derivative are undefined; a factor): checked and corrected in a second round; see the next item.
  - Findings not applied, and findings that need nothing:
    - C1 and C2 (basin closure of the population table cannot be checked from the archive; the original execution environment was not retained): nothing to apply.
- **Pre-existing findings checked in a second round (2026-12-11), by computation where possible:** the computation is a Wolfram Language script with a small Clifford algebra in the library's basis (signature (+,-,-,-,+,-,+,+); Witt pairs w_i = (g_p + g_i)/sqrt(2), w^i = (g_p - g_i)/sqrt(2), from `src/qtaim_ga44_plugin.c`); the script and its output are kept by the author outside the repository.
  - **B2 (Witt normal, derivative and a factor).** Finding: the Witt normal and derivative are not defined on the page, and with the library's definitions the scalar contraction of the stress divergence is half n . (div sigma), so the displayed force equality needs a factor.
    - Check: library basis, B_sigma = (1/2) sum sigma_ij w_i ^ w^j with w_i . w^j = delta: the library round trip M_ij = w^i . [B, w_j] returns sigma_ij; with n_w = sum n_i w_i and nabla_w = sum w^j d_j, <n_w (nabla_w . B_sigma)>_0 = (1/2) n . (div sigma) for a symbolic third-rank tensor d_k sigma_ij (ratio exactly 1/2); <B_sigma n_w>_1 = (1/2) sum_i (sigma n)_i w_i, which vanishes exactly when sigma n = 0, whatever the factor.
    - Outcome: real: the displayed identity was off by a factor 2; the rank and traction conditions are unaffected.
    - Change: the definitions of n_w and nabla_w are stated after the sentence on the embedding, with the two contractions and the origin of the factor 1/2; the identity now reads `-2 <n_w (nabla_w . B_sigma)>_0 = -rho <n gamma_0 F_nuc>_0`.
- **For the reviewer:**
  - The reviewed state is not the present state: every Codex finding applied above is unreviewed.
  - The opening points to the new paragraph of the hub (section 3) for the action's stationarity under boundary displacements; the status of that argument is stated there and needs the full review.
  - The title in `site.json` still begins `Deep-Dive I: Interrogating ...`; the proposed replacement is in the coordinator's list.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 2. **Final verdict:** PASS. The final round read the page with sha256 `777439bacf39337c722abcaa6b3b231e8fa54fb172ec467bef658160ae005191`.
- **Page after the review:** sha256 `299fc0fe3330708ccc75e5561dbb3dedcdaa912401a1fcb64c6a4d3f2ef8c687` (edits after the final round are listed below).
- **Reviewer:** an AI reviewer (gpt-5-mini through Wolfram AI Access, `LLMSynthesize`, run with the maintainer's driver `pagereview.wl`), a different model family from the author's and independent of the author. Not a human review. The inlined package: the page as it stood, the page before the realignment, the changes, the record before the realignment, the register of postulates, the determination theorem, the passed glossary, the page-specific sources, and the author's prompt (the message and the writing rules).
- **Could not check:** It cannot open links or run commands. It checks numbers only against the data inlined in the package, so numbers without data in the package (for example values from the archived runs outside this repository) were not checked; it does not see the cited sources, so citations were checked only as far as the model knows them; it does not build the Lean files or the site.
- **Round 1** (page sha256 `777439bacf39337c722abcaa6b3b231e8fa54fb172ec467bef658160ae005191`; verdict PASS):
  - Math check M1 to M13: every changed passage and the page's main formulas were re-derived with no error: the one-electron force identity, the Witt-basis identity with the defined n_w and nabla_w (the factor 1/2 and the identity -2<n_w(nabla_w . B_sigma)>_0 = n . F_Ehr), the divergence theorem for F_Ehr, the stress-tensor identities, the divergence-free term, the kernel statement, the Frobenius one-form identity, the hydrogen stress, Gauss's law, and the pair-density force split. **Disposition:** No change.
  - A (introduced by the realignment): none; the reviewer found no statement that the action selects atoms and no unqualified impossibility claim. **Disposition:** No change.
  - B1 (informational): the evidence-scope sentence about the external RFwB commit and its SHA-256 manifest asserts provenance that the package does not contain; the reviewer offered softer wording. **Disposition:** Rejected: the sentence is pre-existing and unchanged, the commit and the manifest are in the research code repository, outside this package, and the proposed wording would remove the stated check (script hashes match the manifest).
  - B2 (informational): the unresolved difference between the stress-divergence root and the archived route (0.832836 and 0.811199 bohr) is stated correctly; the reviewer offered an optional pointer to the JSON files. **Disposition:** No change (numbers untouched; the page already names the archive).
  - C1 to C3: could not be verified from the package: the external manifest and commit; reproduction of the HeH+ traced surface and the H2O2 finite-difference values; the full texts behind the attributions the page marks not yet verified (Ayers 2000, Popelier 2001, Cancès et al. 2004). **Disposition:** Not applicable: each limitation is stated on the page and was not introduced by the realignment.
- **Round 2** (page sha256 `777439bacf39337c722abcaa6b3b231e8fa54fb172ec467bef658160ae005191`; verdict PASS):
  - Math check M1 to M17: all re-derived with no error, including the Witt-basis identity (factor 1/2 and the factor 2 of the force identity), the one-electron force identity, the signed pair-density split, the Gauss-law implication, the numerical roots against the archived JSON values and the Frobenius identity for a gradient field. **Disposition:** No change.
  - A1 (non-blocking): the opening sentence that lists the three candidate rules is long and its parenthesis interrupts it. **Disposition:** Applied after the round (wording only): the sentence is split into one sentence that introduces the comparison and three short sentences, one for each rule; no content changed, so the page was not read again.
  - A2 (non-blocking): the exchange-correlation pair-density force "is defined as a diagnostic": the site says proposed. **Disposition:** Applied after the round: "is proposed as a diagnostic" (the page already says, in section 3, that its use as a basin boundary remains a proposal).
  - A3 (non-blocking): point from the factor 1/2 to the computation in the working files. **Disposition:** Rejected: the site does not point to working files, and the identity is derived on the page.
  - B4, B5, C6 to C8: informational or not checkable here: the evidence scope of the 5 December recheck, the stress-gauge caution, the attributions marked not yet verified, and the proof status of the stationarity argument (C8 quotes the maintainer's note, which is not on this page; the page points to the hub for it). **Disposition:** No change.
- Round 1 read a text conversion of the page that had lost 224 characters (the passage on the exchange-correlation force between "0.03 < z < R" and the following sentence), because the conversion took a less-than sign for the start of a tag. The conversion was corrected, and round 2 read the complete page. Both rounds read the page with the sha256 above; the two wording edits of round 2 followed.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items.** Rounds: 1. Final verdict: PASS. Page sha256 read in the final round: `299fc0fe3330708ccc75e5561dbb3dedcdaa912401a1fcb64c6a4d3f2ef8c687`. Done under the maintainer's decision of 2026-12-11 that no review waits for Gemini or Codex; it replaces the planned Gemini recheck. The reviewer received the page text, the changes, the register, the Lean files, the glossary and the evidence files named in each item; it cannot run commands or open links.
  - Round 1 (page sha256 `299fc0fe3330708ccc75e5561dbb3dedcdaa912401a1fcb64c6a4d3f2ef8c687`; verdict PASS):
    - F1 (the Witt-basis identity of section 2): CONFIRMED. The reviewer derived grad_w . B_sigma = (1/2) sum_j (div sigma)_j w^j from w^k . (w_i ^ w^j) = (w^k . w_i) w^j - (w^k . w^j) w_i, hence <n_w (grad_w . B_sigma)>_0 = (1/2) n . (div sigma) and <B_sigma n_w>_1 = (1/2) sum_i (sigma n)_i w_i; the factor 1/2 is right.
    - F2 (the force identity of section 2): CONFIRMED. With F_Ehr = -div sigma = -rho E_nuc (q_e = -1) and <n gamma_0 F_nuc>_0 = n . E_nuc, -2 <n_w (grad_w . B_sigma)>_0 = -n . (div sigma) = -rho <n gamma_0 F_nuc>_0; the sign and the factor 2 are right.
    - B1 (state E_nuc = dV in section 1): a clarity preference. **Disposition:** Not applied: section 2 states F_Ehr = -rho E_nuc with q_e = -1.
    - B2 (explain the factor 1/2 further): a clarity preference. **Disposition:** Not applied: the page already says that it is the reason for the factor 2.
    - C1, C2: not checkable here: the external archive and the numerical roots. **Disposition:** No change.
