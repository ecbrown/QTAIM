# Independent Review Record: `research-lchem-subsystem-horizons`

- **Slug:** `research-lchem-subsystem-horizons`
- **Source:** `site/articles/research-lchem-subsystem-horizons.html`
- **Reviewer:** Independent read-only subagent `f2578b93-c74f-41e4-b6d2-9d7199852fe7` (`Triple-Stack and Jensen GTO Reviewer`)
- **Final Verdict:** `PASS` (two-pass audit; all Pass-1 findings remediated and verified in Pass 2)

## Scope Verified
1. **Physics, `{dyadic, G}` Algebra, & 11-Candidate Master Scorecard:**
   - Verified unified collision-free notation separating scalar Schwinger-Bader osmotic density $\Gamma_{\mathrm{chem}}(x) > 0$, indexed Schwinger-Noether polymomentum flux-traction matrix $\Gamma_{i,j}(\mathbf{r})$ / $\Gamma_i^\mu(x)$, and McWeeny orbital/spinor 1-RDM elements $\rho_{pq}(\mathbf{r})$.
   - Verified West-Coast $\mathcal{G}_{1,3,0} \subset \mathcal{G}_{4,4,0}$ contravariant spacelike 4-normal $N_A^\mu = \gamma_S(+u_n/c, \mathbf{n}_A)$ ($N_A^2 = -1$) paired with outward covariant normal 1-form $\nu_{A,\mu} = -\eta_{\mu\nu}N_A^\nu = \gamma_S(-u_n/c, \mathbf{n}_A)$ yielding $\sum_{\mu=0}^3 \Gamma_i^\mu \nu_{A,\mu} = -\langle N_A \Gamma_i\rangle_0 = 0$ and $\mu = 0$ Reynolds advection $-(u_n/c)\Gamma_i^0$.
   - Verified the three-rung differential-geometric integrability ladder (Rank-Nullity, Frobenius helicity $\mathbf{V}\cdot(\nabla\times\mathbf{V}) = 0$, and Morse-Smale $(3,-3)$ nuclear attractors), the two-layer relativistic verdict (2D guiding zero-flux worldtube + $\mathcal{O}(\lambda_C^2)$ Furry Compton POVM skin $\Theta_{\Omega_A}^{\lambda_C}$), Melnikov surface perturbations $u_n$, and all 11 scorecard benchmark values against `wolfram/InterrogateHorizonsLChem.wls` and `libqtaim` `v1.4.0`.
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
