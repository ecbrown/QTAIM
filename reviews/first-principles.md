# Review record: First Principles (`site/articles/first-principles.html`)

**Status: in review (2026-12-12).** No independent human review has read the page. The page was drafted by the agent from the
project's Lean library, two derivations supplied by an outside AI assistant (recorded, unreviewed, in
`concordance/gemini-selector-zero-flux.md` and `concordance/lovelock-dyadic-selector.md`), the register
(`lean/POSTULATES.md`) and the proposal `lean/POSTULATES_CORE_PROPOSAL.md`.

## What was checked, and how

| Check | Result | Where |
| --- | --- | --- |
| Lean theorems cited on the page | all named theorems exist in the quoted files; the page builder fails if one does not; the new files build and depend only on `propext`, `Classical.choice`, `Quot.sound` | `lean/QtaimProofs/FirstPrinciples.lean`, `FirstPrinciplesND.lean`, `SelectorUniqueness.lean` |
| Exact symbolic checks | Beltrami identity in 3D Euclidean and 4D Lorentzian, the closed form of the surface curvature at a bond critical point (the form in the sources fails, the corrected form passes), the hydrogen regional kinetic energies and their root | `wolfram/checks/lovelock_dyadic_identities.wls`, run through the seat guard |
| Blind second opinion on twelve claims | all twelve confirmed, four with a stated regularity hypothesis | `reviews/first-principles-claims-wolfram-ai.md`, prompt in `reviews/first-principles-claims-prompt.md` |
| Full-page review by the Wolfram AI | see `reviews/first-principles-page-wolfram-ai.md` when present | |
| Site build | `tools/build_site.py --preview`: 0 problems | |

## What is not done

1. No human reviewer. Codex's quota returns 2026-12-18 22:23; the page should be re-read then.
2. The three axioms are axioms. The page states which part of each is a law, a definition or a choice.
3. Open items are listed in section 11.1 of the page (uniqueness of the density among all scalars; positivity beyond one orbital and
   the family $G+\alpha\Delta\rho$; the Dirac form; the invariance of a closed region under the flow; the $N$-electron boundary
   term; the space-time-algebra identities; translations).

## Corrections made while writing (for the record)

- K3 was first stated as closure under both amplitude and phase deformations. In a stationary state with currents the phase half
  cannot be demanded pointwise (it would freeze populations and cannot hold in a magnetic field); the axiom is now stated for the
  amplitude channel, with the phase channel measuring the allowed current.
- Poincaré–Hopf was reported as not in Lean; it is (`TopologyPoincareHopf`).
- The closed form of the surface curvature at a bond critical point, as it came in the sources, was wrong (denominator and one
  coefficient); the page has the corrected, verified form.

## Dispositions of the full-page review by the Wolfram AI (46 findings, `first-principles-page-wolfram-ai.md`)

Run 2026-12-12 13:38 on the source text of the page (gpt-5.4, Wolfram AI Access). Each finding was checked against an exact
computation where it makes a numerical claim.

| Findings | Subject | Disposition |
| --- | --- | --- |
| F1, F2, F3 | the hydrogen regional energies "wrong, sign reversed, difference off by 2" | **Rejected: the reviewer is wrong.** The reviewer's integral drops a factor $-2$ ($-2\int(r^2-2r)e^{-2r}dr$ was set equal to $e^{-2R}(\tfrac12R^2-\tfrac12R-\tfrac14)$) and its surface integral drops a factor 2. Exact symbolic integration in Wolfram (FP-05) and a direct numerical integration at $R=2$ (page, 5.2: $T_G=0.119052$, $T_K=-0.027473$, difference $-0.146525=-8e^{-4}$) agree with the page. The surface identity $-\tfrac14\oint\nabla\rho\cdot\mathbf{n}\,dS=-\tfrac14(2\rho)(4\pi R^2)=-2R^2e^{-2R}$ is a third check. The page now records the disagreement (12.2) and carries the numerical line. |
| F4, F40, F41 | the evidence file name does not suggest the checks it holds | Applied: section 12.3 maps each block of the script to its claim. |
| F5, F6 | Theorem 1 is pointwise, K2 is regional | Applied: the localisation by continuity is stated in 5.3 and the theorem is stated in both forms; FP-06 scope unchanged (the Lean theorem is pointwise). |
| F7 | divergence shifts: needs the one-orbital hypothesis | Applied (FP-07 restricted to a single scalar amplitude). |
| F8, F43 | "can be nothing else", "the only odd-parity vector" | Applied: "a multiple of that gradient (where the multiple vanishes the rule says nothing)"; "within its class". |
| F9, F10, F34 | a local phase of $\psi$ alone is not a gauge transformation | Applied: wording fixed in 6.1, 6.3 and K3 (the phase boundary term is the current; the whole-system gauge transformation also shifts $\mathbf{A}$). |
| F11 | $N$-electron extension | Kept as argued (FP-09), with the reviewer's hypothesis recorded. |
| F12, F37 | the boundary fundamental lemma; FP-10 is only the pointwise step | Applied: the proof names the lemma on the patch times time; FP-10 renamed "the pointwise step". |
| F13 | the cusp is assumed | Applied: Kato's cusp cited as recalled, standing hypothesis 3.3.1. |
| F14 | no example of a current crossing a zero-flux surface | Applied: the benzene ring current example (argued from symmetry, not computed). |
| F15, F16, F30, F35, F44, F46 | "forced", "full mathematics", "the page proves", unconditional early summaries | Applied: "within its class"; the lede, the axiom callout and the answer paragraph carry the hypotheses and the open competitor. |
| F17, F38 | conserved currents: wording | Applied: "no basins of positive volume". |
| F18 | invariance needs Lipschitz and critical points on the boundary | Applied in 7.4. |
| F19, F20 | degree convention for $-\nabla\rho$ against ascent basins | Applied: the convention paragraph under the table. |
| F21, F22 | the virial trace is not machine checked; "they agree" | Applied. |
| F23, F24 | "the only condition the first-order action can impose" | Applied: within the deformation class of K3. |
| F25, F26 | reverse Cauchy–Schwarz needs unit future vectors; the null case | Applied. |
| F28, F29 | factor of $c$ in the algebra line | Applied: $J=c\,\psi\gamma_0\tilde\psi$, $J\cdot J=c^2\rho^2$, $(J/c)^2=\rho^2$. |
| F31, F32, F33 | K1, K2, K3 need standing hypotheses | Applied: new section 3.3 (nuclei, decay, tameness, one-body locality, regions, time). |
| F36 | FP-04 cusp extension not in the evidence | Applied: `point_box_virial` added. |
| F39 | FP-18 bundles nonvacuity | Applied: `basin_meets_hypotheses` added to the evidence. |
| F42 | FP-26 status lean overstates | Applied: status argued, with the algebraic core in Lean. |
| F45 | the axioms are tailored | Not an error; answered in the new section 11.2 and kept as the stated limit of the page. |

## Full review (2026-12-12): Wolfram AI gpt-5.4, ten rounds; published by maintainer decision

Reader: the Wolfram AI (gpt-5.4, through Wolfram AI Access), given the page source, the rules, the register, the approved
theorem names, the Lean statements, the exact-check script and output, and extracts of the cited site pages. Rounds 1 to 10
each returned CHANGES REQUIRED. Real findings were applied each round (signature of the Beltrami check, order of the nucleus
flux, C^3 regularity, hypotheses of the basin and index statements, the spacetime Gauss formula, the split of FP-04 into a
Lean-checked part and an argued part, the scope of the heavy-hydride numbers, the status wording). Findings that were wrong
were answered: the hydrogen example (exact and numerical integration agree with the page), the claim that the Maxwell stress is
not invertible for a pure electric field (its eigenvalues are plus and minus sqrt((E^2-B^2)^2+4(E.B)^2)/8pi), and the proof
labels of FP-41 and of the other claims (the builder labels by full theorem name). The last round left five wording findings,
four of which were applied after it.
The reviewer therefore did not return a clean PASS. The maintainer decided on 2026-12-12 to publish the page anyway; the page
states this in its status paragraph. A reading by a human or a second independent reviewer is still wanted.

## Independent review (2026-12-12): Gemini

An independent review of the published page identified four concrete action items, all of which were applied:
1. Downgraded four-component Dirac `$J^0$ in space` from Green (5/5) to Yellow (4/5, M1 open: `FP-26` cancels at first order; `FP-39` is argued via Pauli slice reduction, not an all-orders four-component slice variation), while keeping two-component Pauli–Schrödinger `$\rho$` Green.
2. Closed the open remark in `FP-21` by noting that $\alpha_d^{\mathrm{virial}} = 1/(d-1)$ and $4\xi_d = (d-2)/(d-1)$ coincide uniquely in $d=3$ spatial dimensions.
3. Clarified in `FP-07` that the kinetic density functional has no explicit dependence on $(\mathbf{E},\mathbf{B})$ or spin densities beyond minimal coupling $D$, and added the non-local no-pair projection $\Lambda_+$ / normal-ordering caveat to Section 11.1.
4. Expanded Section 12.4 with primary references (Anderson–Ayers–Rodríguez Hernández, Bader–Keith, Cioslowski–Karwowski, Tachibana, Goli–Shahbazian, Zapata-Escobar–Maldonado).
