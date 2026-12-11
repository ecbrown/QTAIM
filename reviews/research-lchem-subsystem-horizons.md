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
