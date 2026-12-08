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
