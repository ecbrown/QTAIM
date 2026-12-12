# Independent Review Record: `research-lchem-subsystem-horizons`

- **Slug:** `research-lchem-subsystem-horizons`
- **Source:** `site/articles/research-lchem-subsystem-horizons.html`
- **Reviewer:** Independent read-only subagent `f2578b93-c74f-41e4-b6d2-9d7199852fe7` (`Triple-Stack and Jensen GTO Reviewer`)
- **Final Verdict:** `PASS` for the original two-pass review snapshot only; subsequent edits and the current Compton proposal are not covered by that verdict

## Scope Verified
1. **Physics, `{dyadic, G}` Algebra, & 11-Candidate Master Scorecard:**
   - Verified unified collision-free notation separating scalar Schwinger-Bader osmotic density $\Gamma_{\mathrm{chem}}(x) > 0$, indexed Schwinger-Noether polymomentum flux-traction matrix $\Gamma_{i,j}(\mathbf{r})$ / $\Gamma_i^\mu(x)$, and McWeeny orbital/spinor 1-RDM elements $\rho_{pq}(\mathbf{r})$.
   - Verified West-Coast $\mathcal{G}_{1,3,0} \subset \mathcal{G}_{4,4,0}$ contravariant spacelike 4-normal $N_A^\mu = \gamma_S(+u_n/c, \mathbf{n}_A)$ ($N_A^2 = -1$) paired with outward covariant normal 1-form $\nu_{A,\mu} = -\eta_{\mu\nu}N_A^\nu = \gamma_S(-u_n/c, \mathbf{n}_A)$ yielding $\sum_{\mu=0}^3 \Gamma_i^\mu \nu_{A,\mu} = -\langle N_A \Gamma_i\rangle_0 = 0$ and $\mu = 0$ Reynolds advection $-(u_n/c)\Gamma_i^0$.
   - Verified the three-rung differential-geometric integrability ladder (Rank-Nullity, Frobenius helicity $\mathbf{V}\cdot(\nabla\times\mathbf{V}) = 0$, and Morse-Smale $(3,-3)$ nuclear attractors), the two-dimensional guiding zero-flux worldtube, Melnikov surface perturbations $u_n$, and all 11 scorecard benchmark values against `wolfram/InterrogateHorizonsLChem.wls` and `libqtaim` `v1.4.0`. The former $\mathcal{O}(\lambda_C^2)$ Furry Compton POVM claim is withdrawn in the 2026-12-07 audit below; neither that scaling nor a Compton skin is established.
2. **Pass-1 Remediations Applied & Confirmed in Pass 2:**
   - Synchronized West-Coast contravariant $N_A^\mu = \gamma_S(+u_n/c, \mathbf{n}_A)$ vs outward covariant 1-form $\nu_{A,\mu} = \gamma_S(-u_n/c, \mathbf{n}_A)$ on lines 59, 62, and 149.
   - Added atomic-unit electron sign $-\rho\mathbf{E}_{\mathrm{nuc}}$ on line 215 and clarified one-electron $\mathbf{F}_c \equiv \mathbf{0}$ (zero nuclear cusps) on line 191.
   - Updated SVG labels to calligraphic `ℒ_BO → ℒ_chem` and `ℒ_chem` on lines 114 and 137, and verified provenance tags (`[read]` restricted strictly to locally verified texts).
3. **MathML Core, SVG, & Site Guardrails:**
   - `227/227` `<math>` blocks, `1/1` `<svg>` diagram, and the full HTML fragment parse cleanly under `xml.etree.ElementTree`; `0` `mathvariant="bold"`, `0` `var(--` inside `<svg>`, `0` upstairs `BO`, `0` `!`, `0` raw backticks, `0` broken links, and `0` forbidden terms.

2026-12-04, typographic change only: the geometric algebra is now written 𝒢 (U+1D4A2) to distinguish it from the kinetic energy G; no mathematics, numbers, citations or verdicts changed.

2026-12-05, virial row corrected after the verdict above, on the independent check of its weight in `reviews/180-virial-weight-2026-12-05.md`: the row of the dilation is that of the norm-preserving weight w = 3/2 (−r·σ + ¼∇ρ for one non-relativistic particle in a real potential, without a vector potential, on a stationary state, with the displacement term, up to an identically divergence-free term); the former −¼ form is named as weight 1/2, which also rescales the amplitude; for Dirac matter no such gradient term arises from either. Nothing else on the page changed. The verdict above predates this change.

The corrected virial row (commit 548888d) was re-derived independently and passed on 2026-12-05. That check covers the clause, the banner note and this entry, not the rest of the page.

Banner item added 5 December 2026 at the maintainer's request: the amplitude row given as −¼∇Γchem does not follow for
the Dirac densities (the amplitude row of the symmetrized first-order Dirac Lagrangian density vanishes identically: with δψ = εψ and
δψ̄ = εψ̄ for real ε, (i/2)ψ̄γ^μ(εψ) − (i/2)(εψ̄)γ^μψ = 0).

2026-12-05, text corrected after the verdict above (draft, apart from the published virial row): the wall speed (bond saddle and gradient-line formulas replace the level-set quotient), densities as non-negative, the momentum entry (translation row shown; chosen flux with the Maxwell stress sign set by momentum conservation), the amplitude row for Schrödinger and Dirac matter with a spin-corrected row beside the J⁰ default, basins of all the maxima, the atom as a choice with the page assumptions for the static wall, what the first-order Dirac action asks of a region, the moving-region balance written with the density of the phase current, and the figure. The virial row is the published one recorded above. The banner item on the amplitude row is removed in this draft, which corrects the row. The verdict above does not cover the corrected or new text, which awaits independent review; `review.status` was not changed.

2026-12-05, independent review of the corrections of 5 December (`reviews/site-horizons-2026-12-05.md`), against
`lean/JET_MAPPING.md` at 24cc8a7 and the reviewer's own derivations: amplitude, translation, phase and virial rows;
momentum entry, Maxwell sign and the covariant-derivative condition; wall speeds and the translating counterexample;
the basin statement; the Dirac amplitude and spin-corrected rows; the assumptions for the static wall; the two
readings of the first-order Dirac action; the moving-region balance. Passed with the banner items of that review.
Not covered: numbers against data, citations, and claims these corrections did not change. The verdict of
2026-12-02 reviewed the page at 3c50e53; e42b91d changed it afterwards without a record, and the audit of 4 December
does not bear out that all eleven scorecard values were verified. `review.status` `passed` keeps the page online
under its audit banner by the maintainer's decision; it does not record a completed review of numbers and citations.

2026-12-05, further correction (reviewed the same day, below): the full stress-traction obstruction is stated at the points tested (the suite list above section 1, section 2, figure 1 and scorecard row 7): a zero-traction wall needs det σ = 0 on it, and whether such walls exist elsewhere is not shown. `review.status` was not changed.

2026-12-05, further correction (reviewed the same day, below): section 2 states each traction test as local and says which rule it bears on.
A nonzero det σ excludes a zero-traction wall through the O–O midpoint of H₂O₂ only; the Frobenius value bears on the
rule obtained by lowering the rank by hand; and the condition can be met, since for the hydrogen ground state every
sphere about the nucleus has zero traction (derived). The text therefore no longer makes the inference named in the
first banner item of the review of 5 December. The suite list above section 1, figure 1 and scorecard row 7 say the
same. `review.status` was not changed.

2026-12-05, independent review (reviews/site-suite-2026-12-05.md) of the zero-traction text (suite list, section 2, figure 1, scorecard row 7), with that review's conditions on the rule with one eigenvalue removed; the hydrogen stress formula re-derived. Passed; the banner item on that inference is removed. Not covered: numbers against data (hydrogen peroxide not recomputed) and citations. `review.status` stays as the record above says.

Banner item added 5 December 2026 at the maintainer's request, on section 3: the static wall condition derived from an
added current that depends on ψ alone and is invariant under the global phase and rotations holds for a one-component
wave function only. For a two-component particle K = λψ†σψ meets both assumptions and the condition becomes n·(∇ρ −
4λψ†σψ) = 0.

Reviewed independently on 2026-12-05 (reviews/site-banner9-2026-12-05.md): passed, the identities re-checked
exactly. The review covers this banner item, not the page's other statements, numbers or citations.

2026-12-05, text corrected (draft), section 3: both sentences on the static condition are scoped to a one-component
wave function, and for a two-component one the page gives K = λψ†σψ, which meets the two assumptions, with n·(∇ρ −
4λψ†σψ) = 0 (the wording asked for in reviews/site-banner9-2026-12-05.md). The banner item goes. The new text is not
independently reviewed; `review.status` was not changed.

Reviewed independently on 2026-12-05 (reviews/site-zeroflux2-2026-12-05.md): passed with the changes named there. The
review covers the sentences this text round changed (the citations in them checked against the research code’s
records, not the primary texts), not the page’s other statements, numbers or citations.

2026-12-05, independent re-check of the numbers and citations (reviews/site-horizons-recheck-2026-12-05.md), by an AI
reviewer agent, with the changes of that review. Numbers re-computed with the reviewer's own code. Verified: the O–O
midpoint stress eigenvalues and determinant of H₂O₂ and the Frobenius value at the second point (RHF/6-31G*, spherical
d, the research script's geometry; cartesian d functions give det 9.65e−3 and −5.99e−3); λ_C; the values of the
constructed Klein spinors; a finite-range trend in the norm of the negative-energy projection after a sharp half-line cut (one-dimensional free-particle test; rechecked below, not a general bound). Traced to saved
data, not verified to four digits: the moving-wall error 0.4134 e (exact H₂⁺ states give 0.41328 e between 8 and 92 % of
a half period at R = 2). Changed: du_n/dℰ_z is 3.66190 (3.66025 is a finite difference at 0.01); HD⁺ N(D) is 0.500340
from the fixed-R study, for the basin of the conditional electron density and not of Γ_chem (the former 0.500058 was a
one-term mixing estimate across the midplane; a first-order calculation with all coupling terms gives N_D − N_H =
6.84e−4, the study 6.81e−4); the HeH⁺ planar-cut transition gap is 0.3477 a.u., origin at He; L on the E_tot surface is
−0.2479 Ha (−0.2189 on the plane); L on the Ehrenfest plane is −0.1947 Ha; L of the Li₂ slab is +0.0061 Ha (+0.0177 came
from a slab cut off at 5 bohr from the axis); the B₂⁻ values are withdrawn (the self-consistent solution is internally
unstable, and at the quoted point the total density is a maximum along the axis, so the surface through it runs along
the axis and not across the bond), and the section 4 heading no longer names B₂⁻; the Compton-collar value and its λ_C²
statement are removed (a line integral whose size and sign depend on the line); the five 'Valid' verdicts read
'Proposed'; the survival statement of section 3 and the verification sentence of section 4 are corrected; figure 1
follows. Citations: Bader 1990 (eq. 5.103) and Doran and Lasenby 2003 (§11.5) read in the local copies; the other
references checked only as bibliographic records, or per the research code's records, and not read; Marked not yet
verified: Goli and Shahbazian 2013, and Furry 1951 and Foldy and Wouthuysen 1950 (the research record,
spec/action-principle.md I4, says that a smoothing at the Compton length is not a consequence of Furry or Schwinger;
section 3 now calls the skin this page's proposal, and figure 1 and the block heading no longer name Furry); row 4 says
that no cumulant-force surface was computed. The corrected values come from the reviewer's scripts outside this
repository (listed with hashes in the review). The mathematics was not re-reviewed beyond the statements named. The
banner items resolved by these changes are removed; the one that remains says that the corrected values come from
scripts not yet in a repository. `review.status` was not changed.

Beyond numbers and citations, in the same change: 'Masterpiece' is removed from the description; the lede says the laws
are tested algebraically and several numerically; ELF = 1 is restricted to clamped nuclei (suite list, row 10, figure
1); the magnetic and Coriolis statement is scoped to a non-degenerate real ground state; figure 1's stationary-current
line reads 'no net flux on closed surfaces'.


## 2026-12-07 audit correction (source correction; not a pass)

The single-particle virial row is corrected to the norm-preserving dilation form with +¼∇ρ. The remaining notice is retained because the 5 December numerical corrections depend on scripts outside the repository and specified literature attributions remain unchecked against full texts. This note is not an independent pass; the page remains in review.


## 2026-12-07 Compton boundary proposal audit (not a pass)

### Derivation and source check

For the free one-particle Dirac operator, let \(P_+\) be the orthogonal projection onto its positive-energy subspace \(\mathcal H_+\), and let \(\chi_{\Omega}\) be multiplication by a region's sharp characteristic function. The compressed regional effect \(E_{\Omega}=P_+\chi_{\Omega}P_+\), restricted to \(\mathcal H_+\), is a positive contraction because \(0\leq\chi_{\Omega}\leq I\). For a spatial partition, the effects sum to the identity on \(\mathcal H_+\), so they form a POVM. For \(P_+\psi=\psi\), \(\langle\psi,E_{\Omega}\psi\rangle=\int_{\Omega}\psi^{\dagger}\psi\,d^3r\): this is exactly the sharp regional probability and does not smooth the boundary.

Bär and Strohmaier's full arXiv text was read online: [“Semi-Bounded Restrictions of Dirac Type Operators and the Unique Continuation Property”](https://arxiv.org/html/math-ph/0004002). Their theorem proves unique continuation for an \(L^2\) section in a closed invariant subspace on which a self-adjoint Dirac-type operator is semibounded. The free Dirac positive-energy subspace satisfies these hypotheses. Consequently, if \(\chi_{\Omega}\psi\) is nonzero and vanishes on a nonempty open subset of the complement, it cannot lie wholly in \(\mathcal H_+\); its negative-energy projection is nonzero. The theorem gives neither a norm bound nor spatial localization of that component. It does not establish a \(\sqrt{\bar\lambda_C}\) law, a boundary-local “collar,” a molecular result, or an atomic energy.

The official APS abstracts for [Furry (1951)](https://journals.aps.org/pr/abstract/10.1103/PhysRev.81.115) and [Foldy and Wouthuysen (1950)](https://journals.aps.org/pr/abstract/10.1103/PhysRev.78.29) were checked. They describe positron bound-state representation/vacuum issues and the separation of positive- and negative-energy states under a canonical transformation, respectively. Neither abstract establishes a region-compressed effect or a Compton-scale smoothing. Their full texts were inaccessible during this review, so the page no longer cites them as support for the regional effect. The distinct Goli–Shahbazian citation in §1 remains a bibliographic/text-verification blocker outside this Compton-scope correction.

The proposed length is now identified as the reduced electron Compton length \(\bar\lambda_C=\hbar/(m_ec)=1/c\) in atomic units. No smoothing kernel or smooth regional effect is specified in the page or this audit. Positivity of any future regularized effect and recovery of a Bader boundary as \(c\to\infty\) have not been derived or tested.

### Archived one-dimensional calculation

The auxiliary calculation is `work/collar_norm.py` in rfwb-spacetime-basin-balance commit `5b9c3c4aa65b95c10817b593ed6702d2dc7bb8d3`; its SHA256 is `1b7be0f74162bab2e63d9acfac50602c8da8762d5cba02ecbe86860fb8827ada`, matching that commit's `tools/horizon-recheck-2026-12-05/SHA256SUMS`. The script was rerun from `main` without modifying either repository. It constructs a normalized positive-energy projection of a one-dimensional Gaussian spinor for the free Hamiltonian \(H=c\sigma_xp+\sigma_zc^2\), applies a sharp half-line cut at \(x_0=0.3\), projects the result onto negative energies, and reports its squared norm \(w\). The finite periodic FFT grid has \(L=40\), \(N=2^{21}\), and \(\Delta x=L/N\). The code tests only \(c=50,100,200,400,800\).

| \(c\) | negative-energy weight \(w\) | \(w/[\rho(x_0)/c]\) | \(\sqrt w\) |
|---:|---:|---:|---:|
| 50 | 1.639658e−03 | 0.15902 | 4.0493e−02 |
| 100 | 8.193714e−04 | 0.15891 | 2.8625e−02 |
| 200 | 4.090957e−04 | 0.15868 | 2.0226e−02 |
| 400 | 2.039455e−04 | 0.15821 | 1.4281e−02 |
| 800 | 1.013761e−04 | 0.15729 | 1.0069e−02 |

These five finite-grid points show a trend compatible with \(w\) scaling approximately as \(1/c\), and hence \(\sqrt w\) as \(c^{-1/2}\), for this particular packet and cut. This is a finite-range numerical observation, not a proved asymptotic \(O(\sqrt{\bar\lambda_C})\) law. The script has no domain-size or grid-refinement study and supplies no error bound; it is one-dimensional, periodic, and has no molecular density, QTAIM basin surface, or collar-energy integral. The earlier use of “collar norm \(O(\sqrt{\lambda_C})\)” in this review is therefore withdrawn as a general claim and should be read only as shorthand for this model-specific observed trend.

### Article changes and remaining blockers

The article now distinguishes the exact sharp effect \(P_+\chi_{\Omega}P_+\) from an unconstructed Compton-length boundary regularization, states the precise consequence and limits of unique continuation, removes the Furry/Foldy–Wouthuysen attribution to that effect, and avoids the unsupported claim that the regularized boundary tends to the Bader surface. It states that no molecular collar energy has been computed.

Remaining blockers for a scientific pass are the undefined regularization kernel/effect; no derivation of its positivity, covariance, or non-relativistic limit; no 3D molecular/basin calculation or collar-energy calculation; and no convergence/error study for the archived 1D numerical trend. The separate Goli–Shahbazian claim remains unverified against its full text. The worktree scripts are recorded in a different repository and are not bundled in QTAIM, so that calculation is not independently reproducible from this article alone. This audit does not review the rest of the page's mathematics or numerical claims and does not change review status.

## Realignment (2026-12-11)

- **Status:** full review done on 2026-12-11 by the Wolfram AI (section "Full review (2026-12-11)" below); Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items: PASS (section "Full review (2026-12-11)" below). The realignment was made by Claude (Sonnet 5.5); the reviewer is an AI of a different family, not a human. The page status in `site.json` is left for the coordinator to set at the merge.
- **Page:** `site/articles/research-lchem-subsystem-horizons.html`, sha256 `6cce1b66e708be3261df399bed53f57164fd3633d579706dae2ef0106e096a72` at the end of the realignment and the second round of corrections (the page after the Wolfram AI review has the sha256 given in the Full review section). Before the realignment (commit `56981f8`): `ecabf7b0daacefb7bc7e61dd336a07a686e3beecac4d0a0972d287ec17f5afaf`.
- **Class:** framing, because the opening is rewritten as one neutral question that places the page in the argument (the calculation supplies the fields; the action gives balance laws for every region; a selector, the selector postulate, chooses the atoms; the atomic properties follow). It is therefore not eligible for the quick diff check.
- **Changes:**
  - Title, heading and opening: the heading is now `Candidate boundary laws for a Dirac-Maxwell quantum subsystem across L_chem, side by side in dyadic and geometric algebra G_chem form` (it was a question that named `Schwinger-Bader osmotic zero flux`). The opening is one neutral question, then the argument in order: the calculation supplies the fields; the action supplies balance laws that hold for every region and its variational rows (section 3) do not single out a region; the regions come from a selector, the selector postulate (J0 = psi^dagger psi in the rest frame of the nuclei; gradient-flow basins fixed up to measure zero under the stated hypotheses, the determination theorem; Bader's atoms are the nonrelativistic case). The page then proposes the ascent basins of the mass-weighted density Gamma_chem as the selector for several kinds of particle.
  - The statement that `the atom is defined by Schwinger-Bader osmotic zero flux` is gone. Gamma_chem is no longer `the Schwinger-Bader osmotic density` but `the mass-weighted density`, a proposed selector field; in the scorecard row, the Tier I verdict and the figure, `Atom adopted here` is `Selector proposed here`, `Not Adopted as the Atom` is `Not Adopted as the Selector`, and the figure caption speaks of a choice of selector. The word `osmotic` no longer appears.
  - Selector postulate: the Dirac matter paragraph now says that the postulate defines the atoms as the ascent basins of J0 in the nuclear rest frame, labeled by its maxima, motivated by the role of J0 in Maxwell's equations and not derived from the action; their regular boundaries satisfy the zero-flux condition, the J0 surface, which alone does not determine the basins. The two displays carry the label `(boundary consequence of the selector postulate)`.
  - Action: a new paragraph in section 3 states that the first-order Dirac matter Lagrangian with minimal coupling vanishes on solutions (proved in Lean, `lean/QtaimProofs/Bridges.lean`) and then, as an argument that is not yet proved, that a normal displacement of the boundary changes the regional action by the surface integral of the Lagrangian density times the displacement, so that the matter action of a region is stationary under every such displacement of every surface and selects none, while for the full Dirac-Maxwell action the Maxwell density (E^2 - B^2)/(8 pi) remains on the surface and a surface on which E^2 > B^2 is not stationary under arbitrary normal displacements; the paragraph says that this is not a general impossibility theorem. The paragraph before it (the two readings of an added density) is unchanged.
  - Headings and names: five question headings became statements (sections 1, 2, 3 and two subsections); `three-theorem differential-geometric ladder` became `conditions for surface existence and basin partition`; `Surface Breathing` became `Surface Motion`; `Master side-by-side scorecard` became `Comparison of candidate boundary laws`; `Zero-charge trap` became `Closed cells have zero net charge`; `blind` became `constant ELF for the stated single-orbital cases` and `the force density is`; `collapses` and `spawns` became plain verbs. The scalar density of psibar psi is named `the scalar-density surface` in the table and the figure. `Deep-Dive I to IV` became `Part I to IV` and `five-paper` became `five-part` (the other suite pages still use the old label; their owners were told). `2-RDM cumulant` became `exchange-correlation pair-density force` (the Ehrenfest page has the same change). `kinetic Hermiticity` became `unequal regional kinetic forms K and G`.
  - The smoothed regularization `Theta^(lambda_C)` and its partition of unity were removed from the display (the text already says that no regularized effect is constructed); `the MTH osmotic scalar` became `the mass-weighted body-frame density of section 1`, with Takabayasi and Hestenes cited as background on the single-electron Dirac representations.
  - Spelling and terms: `normalisation` twice; QTAIM became AIM (title suffix, footer, and the link text of the neighboring page); a quoted phrase in the list of assumptions was reworded; `we establish` became `this section fixes`.
  - Row 10 of the scorecard and the contents entry for Paper II now say that the Li2 slab integrals are withdrawn on the linked page (where the quadrature has not been independently rechecked, the reason that page gives); the values are kept.
- **Numbers:** Added: indices and constants of formulas only: the 0 of J0 and of gamma_0, the signs +1 and -1 of N.N, the 2 of the symmetrized product, and the constant 8 of 8 pi in the Maxwell density of the new paragraph. No value changed. (Method: the numeric tokens of the visible text, including formulas and figure text, of the base page and the new page were compared.)
- **Self-checks:** Preview build (`python3 tools/build_site.py --preview`) reports 0 problems; the source parses as XML (the build checks it and its list of forbidden terms). No raw backtick or mathvariant added, no exclamation mark added, every contents anchor resolves, and every link into the glossary (`#selector`, `#determination`) resolves. American spelling: none of the usual British forms left (`labelled`, `centre`, `towards`, `normalisation`). The visible text was read word by word against the base commit.
- **Independent review before the pause (Codex, 2026-12-11):** an AI reviewer (OpenAI Codex, model gpt-6-astra at ultra reasoning effort, read-only), independent of the author. One round, on the earlier state of the page, sha256 `9a09812f09b0b32a1cdbfaf7c4e5a00f3e837a72b63998ef2cd3537e9736d600`. Verdict: **CHANGES REQUIRED**. The Codex account then became unavailable (until 2026-12-16), so the corrected page was not reviewed again.
  - Findings applied:
    - A1 (selector postulate: zero flux alone does not determine an atom; the register requires ascent basins labeled by maxima): applied in section 1 and in the displays, in section 3 item 1 and the closing sentence, and in the lede, row 1 and section 1 item 1 (`ascent basins`).
    - A2 (the smoothed Theta display presents a proposal as an equation): applied; the display keeps only the sharp effect.
    - A3 (the action distinction for the full Dirac-Maxwell action was missing): applied as the new paragraph of section 3. After the Codex round the paragraph was reworded so that only the vanishing of the Dirac matter Lagrangian on solutions is stated as proved (Lean) and the displacement step and the Maxwell statement are marked as an argument not yet proved; the full-action half is conditional on E^2 > B^2 on the surface, and the paragraph says that it is not a general impossibility theorem.
    - A4 (the attribution of Gamma_chem to Takabayasi and Hestenes): applied.
    - A5 (ladder, Breathing, scorecard, trap, blind): applied.
    - A6 (missing spaces before inline mathematics at eight places, introduced by the edits): applied; two more in the Lagrangian page.
    - B3 (Hermiticity overclaim, pre-existing): applied in the contents and the row-8 verdict, to agree with the Ehrenfest page.
    - B1, B2, B5, B6 and B7 (pre-existing): checked and corrected in a second round; see the next item.
    - B4 (the Li2 slab value withdrawn on the linked page): partly applied: the value is kept and marked withdrawn, with the reason the linked page gives (the quadrature has not been independently rechecked); nothing was deleted, because a number may not be changed.
  - Findings not applied, and findings that need nothing:
    - C1 and C2 (primary texts unavailable for Schwinger 1951, Bader 1980, De Donder, Weyl, Frobenius, McWeeny, Takabayasi, Hestenes, Goli-Shahbazian and Cioslowski-Karwowski; no regularization kernel exists): nothing to apply.
- **Pre-existing findings checked in a second round (2026-12-11), by computation where possible:** the computation is a Wolfram Language script with a small Clifford algebra in the library's basis (signature (+,-,-,-,+,-,+,+); Witt pairs w_i = (g_p + g_i)/sqrt(2), w^i = (g_p - g_i)/sqrt(2), from `src/qtaim_ga44_plugin.c`); the script and its output are kept by the author outside the repository.
  - **B1 (spacetime divergence theorem).** Finding: the display `integral over W of <d Gamma_i>_0 d^4x = - closed integral over dW of <N_A Gamma_i>_0 |d Sigma|` has one minus sign on the whole boundary; it belongs to the lateral boundary (spacelike normal) and not to the initial and final time caps (timelike normal).
    - Check: 1+1 dimensions, region 0 <= t <= 1, 1/2 + t/5 <= x <= 2 + t/3, polynomial current J = rho g0 + j g1: the integral of the divergence is 1234/135; the page formula on the whole boundary gives -373309/40500, which differs by 2 (N(1) - N(0)) = 743509/40500; the form with the factor N.N (+1 on the caps, -1 on the lateral boundary) gives 1234/135 exactly; the lateral part alone equals the Reynolds flux integral of (j - rho u_n) dt. On the lateral boundary N.N = -1 (gamma^2 N.N = u_n^2 - 1), on a cap N = +-g0 and N.N = +1.
    - Outcome: real.
    - Change: the display now reads `integral over dW of (N_A . N_A) <N_A Gamma_i>_0 |d Sigma|`, and a sentence states the value of N_A . N_A on the lateral boundary and on the caps. The lateral flux of section 1 (with its minus sign) is unchanged.
  - **B2 (geometric-algebra normal).** Finding: with the spatial normal a spacetime vector, `<n gamma_0 J>_0` vanishes identically (a product of three vectors has odd grade), so the conditions of the transition-chromophore row and of the stationary-current row were empty.
    - Check: <n gamma_0 J>_0 = 0 for n = n^j gamma_j and a symbolic current J = rho gamma_0 + j^k gamma_k; <n J>_0 = - n . j; for a relative vector n = n^j gamma_j gamma_0 the same scalar is - n . j; <n gamma_0 F>_0 = n . E for the electric Faraday bivector F = E^k gamma_k gamma_0, so row 9 is not affected.
    - Outcome: real, as a notation inconsistency (the page itself writes the normal of the worldtube as N_A = gamma_S (u_n gamma_0 / c + n_A^j gamma_j), a spatial unit normal being the vector n^j gamma_j).
    - Change: the two conditions read `<n J_IJ>_0 = 0` and `<n J>_0 = 0`; the paragraph after the display in section 2 states that a spatial unit normal is the spacetime vector n^j gamma_j in the geometric-algebra column.
  - **B5 (positivity of the channel).** Finding: `O >= 0` does not make the symmetrized product of O with the natural-orbital density matrix positive semidefinite; the linked page requires (gamma O + O gamma)/2 >= 0.
    - Check: gamma = [[2,1],[1,1]] and O = diag(1,0) are positive semidefinite; (gamma O + O gamma)/2 = [[2,1/2],[1/2,0]] has the eigenvalues (2 +- sqrt 5)/2, one of them negative (-0.118); gamma^(1/2) O gamma^(1/2) has the eigenvalues 2 and 0; for 2000 random pairs of positive-semidefinite 3x3 matrices the symmetrized product is indefinite in 1713.
    - Outcome: real: the summary row was weaker than the condition on the linked page.
    - Change: the row and the contents entry state the condition on the symmetrized product, as the linked page does. The construction on the linked page (the channel density from the eigenmodes of the symmetrized product) was not touched and is not a page of this review.
  - **B6 (Frobenius remark in the rank-1 rung).** Finding: the rung says that because the field is a gradient the identity ghat ^ (nabla ^ ghat) = 0 holds, and that no ascent path closes; the identity concerns the planes orthogonal to the gradient, that is the level surfaces, whereas zero-flux surfaces are tangent to the gradient.
    - Check: for a generic polynomial G, ghat . curl ghat = 0 with ghat = grad G / |grad G| (the planes orthogonal to grad G are integrable; their integral surfaces are the level surfaces of G); along an ascent path dG/ds = |grad G|^2 > 0, so no ascent path closes; a surface with grad G . n = 0 is tangent to grad G, so its normal is not parallel to grad G and the level-surface identity does not apply to it.
    - Outcome: real as a misplaced justification: the identity is true, but it does not bear on the zero-flux surfaces, whose existence rests on the stable manifolds of the bond saddles (the sentence that follows, unchanged).
    - Change: the sentence now says that the planes orthogonal to the gradient are integrable (level surfaces), that the zero-flux surfaces are tangent to the gradient and are unions of ascent paths, and that no ascent path closes because the field strictly increases along it.
  - **B7 (withdrawn attributions).** Finding: the contents entry for Part III attributes the stationary-current underdetermination to Cioslowski-Karwowski and the photon-cavity horizons to Belinfante, which the linked page says it no longer attributes.
    - Check: read the linked page (research-horizon-noether-spacetime): its opening says that the body no longer attributes the stationary-current theorem, the proposed stress-energy boundary or the SR-ZORA metric factor to the Cioslowski-Karwowski, Belinfante or Anderson-Ayers texts, and that the records tagged [record] are bibliographic records, not verified support.
    - Outcome: real.
    - Change: the contents entry says `stationary-current underdetermination` and `proposed photon-cavity boundaries based on the gradient of the stress-energy density`. The word Belinfante stays where it names the symmetrized stress-energy tensor (section 1 and the scorecard row), which is a name of a tensor and not an attribution.
- **For the reviewer:**
  - The reviewed state is not the present state: all of the Codex findings applied above are unreviewed. In particular the new paragraph on the stationarity of the regional action (what is proved, what is an argument) and the ascent-basin wording of the selector postulate need the full review.
  - The title in `site.json` (a question that names the Schwinger-Bader zero flux) no longer matches the page; the proposed replacement is in the coordinator's list.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 4. **Final verdict:** PASS. The final round read the page with sha256 `9e47ec549813dc00c7deab7b657e4e864657a037ce68b26d48813d9d3a65950c`.
- **Reviewer:** an AI reviewer (gpt-5-mini through Wolfram AI Access, `LLMSynthesize`, run with the maintainer's driver `pagereview.wl`), a different model family from the author's and independent of the author. Not a human review. The inlined package: the page as it stood, the page before the realignment, the changes, the record before the realignment, the register of postulates, the determination theorem, the passed glossary, the page-specific sources, and the author's prompt (the message and the writing rules).
- **Could not check:** It cannot open links or run commands. It checks numbers only against the data inlined in the package, so numbers without data in the package (for example values from the archived runs outside this repository) were not checked; it does not see the cited sources, so citations were checked only as far as the model knows them; it does not build the Lean files or the site.
- **Round 1** (page sha256 `6cce1b66e708be3261df399bed53f57164fd3633d579706dae2ef0106e096a72`; verdict CHANGES REQUIRED (the reviewer marked limitations of the package BLOCKING, against the rule of the prompt; no real group A finding)):
  - 1 (A, non-blocking): the opening sentence should state the proof status of the stationarity argument. **Disposition:** Rejected: the sentence speaks of the variational rows only; the stationarity paragraph of section 3 states its own status.
  - 2 (A, non-blocking): the opening should cite the postulate code and the Lean theorem identifier. **Disposition:** Rejected: AGENTS.md asks for names, not codes; the two links into the glossary lead to the entries.
  - 3, 4 (B): two correct statements noted as such. **Disposition:** No change.
  - 5 to 9 (C, marked BLOCKING by the reviewer): the external recheck scripts, the texts of Goli-Shahbazian, Furry and Foldy-Wouthuysen, and the auxiliary POVM calculation are not in the package. **Disposition:** Not applicable: each limitation is stated on the page (evidence scope), none was introduced by the realignment, and group C cannot block.
- **Round 2** (page sha256 `6cce1b66e708be3261df399bed53f57164fd3633d579706dae2ef0106e096a72`; verdict PASS):
  - Math check M1 to M14: all re-derived, no error. **Disposition:** No change.
  - A1 (non-blocking): quotes "The MTH osmotic scalar ..." as inconsistent terminology. **Disposition:** Rejected: that text is the wording before the realignment (it occurs only in the old text); the page no longer contains it.
  - A2 (non-blocking): the sentence on recomputed numbers and external scripts. **Disposition:** Rejected: the sentence is pre-existing and unchanged, and it already states that the comparisons are not independently reproducible here.
  - B, C: informational (external scripts, unchecked texts). **Disposition:** No change.
- **Round 3** (page sha256 `6cce1b66e708be3261df399bed53f57164fd3633d579706dae2ef0106e096a72`; verdict CHANGES REQUIRED (one BLOCKING group A finding, applied)):
  - Math check M1 to M29: all re-derived, no error (including the shape-derivative statement, the Frobenius sentence, the Witt identity and the Ehrenfest force identity). **Disposition:** No change.
  - A1 (BLOCKING): proposing the ascent basins of the mass-weighted density as "the selector" could be read as replacing the selector postulate. **Disposition:** Applied: the opening, the item in section 1, the item in section 3 and the first scorecard row now say "a selector, beside the selector postulate and not in place of it".
  - A2 (non-blocking): the Compton-length sentence should say "modelling proposal". **Disposition:** Rejected: the sentence already says that it is this page's proposal and lists what is not defined, proved or computed.
  - B1, B2, C1 to C3: informational (external scripts, unchecked texts). **Disposition:** No change.
- **Round 4** (page sha256 `9e47ec549813dc00c7deab7b657e4e864657a037ce68b26d48813d9d3a65950c`; verdict PASS):
  - Math check M1 to M33: all re-derived, no error: the selector wording of section 1 (beside the selector postulate), the signed divergence theorem with the factor (N_A . N_A), the Frobenius sentence with the level surfaces and the tangent zero-flux surfaces, the stress identities, the one-electron force identity, the H2O2 midpoint stress and the pair-density split. **Disposition:** No change.
  - A1 (non-blocking): the sentence that proposes the mass-weighted selector mixes definition and proposal; the reviewer asked to say that positivity, covariance and the nonrelativistic limit are unproved. **Disposition:** Rejected: the page shows positivity (a sum of nonnegative terms) and the nonrelativistic limit of the density; what is unproved (a smooth kernel, positivity of the regularization, the Bader limit of the regularized atom) is stated in the next sentence of the page.
  - A2 (non-blocking): the sentence on the selector postulate should cite the register entry and the determination theorem. **Disposition:** Rejected: the writing rules ask for names, not codes; the glossary link leads to both, and the sentence already says that the postulate is not derived from the action.
  - A3 (non-blocking): point from the divergence theorem to the sign convention of N_A . N_A. **Disposition:** Rejected: the next sentence of the page already gives the sign on the lateral boundary and on the caps.
  - B1 to B3, C1 to C3: informational or not checkable here: the H2O2 stress eigenvalues and the Lean statement are correct as stated; the external recheck scripts and the texts of Goli-Shahbazian, Furry and Foldy-Wouthuysen are not in the package. **Disposition:** No change.
- Rounds 1 to 3 read a text conversion of the page that lacked 176 characters, because the conversion took a less-than sign for the start of a tag: the Li2 sentence of the scorecard (including its mark that the slab integrals are withdrawn), the cell with the geometric-algebra form of the selector condition, and the cell with the bound on the scalar density. The conversion was corrected, and round 4 read the complete page as it stands, so round 4 (a fourth round, beyond the cap of three rounds, justified by that defect) is the review of record. The wording applied after round 3 (a selector beside the selector postulate) is therefore reviewed in round 4.
- Round 1 used a prompt that the reviewer misapplied (the verdict rule); the prompt was then tightened (only group A can block; a one-line math check per changed passage). The list of changed passages that was added to the prompt for round 3 mixed old and new words in some entries (shown by the first review of the Lagrangian page); it was replaced by exact new sentences for the later reviews.
- The prompt of round 4 listed the changed sentences that contain mathematics, at most 20, and the hub has 34; the scorecard rows with corrected formulas came after the 20th and received no line from the reviewer: the row on the transition chromophore and the row on the stationary current with the scalar-density surface (both now stated as the scalar part of the normal times the current, equal to zero), and the row on the positive-semidefinite subspaces with (gamma O + O gamma)/2 positive semidefinite. These three corrections rest on the author's computation (computations/ga_checks.wls, items C1 and C3) until the gemini recheck.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items.** Rounds: 1. Final verdict: PASS. Page sha256 read in the final round: `9e47ec549813dc00c7deab7b657e4e864657a037ce68b26d48813d9d3a65950c`. Done under the maintainer's decision of 2026-12-11 that no review waits for Gemini or Codex; it replaces the planned Gemini recheck. The reviewer received the page text, the changes, the register, the Lean files, the glossary and the evidence files named in each item; it cannot run commands or open links.
  - Round 1 (page sha256 `9e47ec549813dc00c7deab7b657e4e864657a037ce68b26d48813d9d3a65950c`; verdict PASS):
    - F1 (scorecard row 2, the transition chromophore, [[<nJ_IJ>_0 = 0]]): CONFIRMED. The reviewer derived that the scalar part of the product of the unit normal n = n^j gamma_j and the current J = J^0 gamma_0 + j^k gamma_k is -n . j in the signature (+1,-1,-1,-1), so the row states the same condition as j_IJ . n = 0.
    - F2 (scorecard row 11, the stationary current and the scalar-density surface): CONFIRMED for both alternatives: the first as in F1; for the second, the scalar part of n times the gradient of <psi~ psi>_0 gives the zero condition n . grad(psi-bar psi) = 0.
    - F3 (scorecard row 6, the positive-semidefinite subspaces): CONFIRMED. For positive-semidefinite gamma and O the symmetrized product (gamma O + O gamma)/2 need not be positive semidefinite (the counterexample gamma = [[2,1],[1,1]], O = diag(1,0) has eigenvalues (2 +- sqrt 5)/2), so the row states an additional condition on O and not a consequence. The reviewer did not check whether the condition suffices for G_O = K_O.
    - F4 (the stationarity paragraph of section 3): CONFIRMED. The paragraph claims no more than Bridges.lean and the maintainer's note: the vanishing of the first-order Dirac matter Lagrangian on solutions is proved in Lean; the remaining steps are an argument that is not yet proved.
    - B1 (add that [[<nJ>_0 = -n . j]] to the rows): the identity is right. **Disposition:** Not applied: the zero condition does not depend on the sign, and the page states no sign.
    - B2 (the same for the gradient, with a minus sign): the reviewer wrote [[<n grad phi>_0 = -n . grad phi]]. **Disposition:** Rejected: for the vector derivative grad = gamma^mu d_mu the scalar part is +n . grad phi, while <nJ>_0 = -n . j; checked numerically on 200 random draws (computations/sign_check.py, errors below 1e-15). The minus sign would put a wrong identity on the page.
    - B3 (the symmetrized condition is an extra constraint on O): as the row says. **Disposition:** No change: the row already states it as a condition.
    - C1 to C3: not checkable here: the external recheck scripts, the Lean run and the external texts. **Disposition:** No change.
