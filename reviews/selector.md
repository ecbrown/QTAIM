# Review record: `selector` ("The selector and the atoms")

- **Status:** full review pending: Gemini, after 2026-12-12 20:48 CST. No independent review has run. The author's own
  checks below are not a review.
- **Page:** `site/articles/selector.html` (`slug: selector`)
- **Page SHA-256:** `a93fc99e1d866601d2b4b0f30759808efda3d319ffe6094ab3a9fb426d4e24e0`
- **Author:** an AI agent (Claude), 2026-12-11, branch `worktree-agent-a867caa2c346111bc`, from `dev-1.11.0` at `d21cc82`.
- **Registration:** the page is not in `site.json` yet. The entry (section `atoms`, status `in-review`) is in
  `drafts/site-structure.md`, part 6. The status is set at merge.
- **Review package:** prepared, with the prompt (the coordinator holds its path).

## What the page claims

The page states the rule that atoms are the basins of a selector field's gradient flow; Bader's atoms as the
nonrelativistic case, with the lithium dimer; the selector postulate (the electron number density J0 in the rest frame
of the nuclei) as a postulate motivated by J0's role as the Maxwell source; what is proved in Lean (the determination
theorem, its non-vacuity, the chain for J0, and the first part of the surface law); and what is not proved (the rest of
the surface law, the limit of large c, molecular states, the frame, the postulate itself). It adds no number beyond those
of the glossary's caption of the same figure.

## Author's checks (not independent)

### Build and markup

- `python3 tools/build_site.py --preview` with the page and `action-balance` registered in an uncommitted copy of
  `site.json`: 0 problems. The baseline build of `dev-1.11.0` also gives 0 problems.
- The fragment parses with `xml.etree.ElementTree` when wrapped in a root element; ids are unique; no `!`, no raw
  backtick, no `mathvariant="bold"`.
- Question marks: one, in the lede (a neutral opening). No quotations. No "wall". A scan for British spellings found
  none outside HTML attribute names. "QTAIM" occurs only in a file path.
- The inline lithium-dimer figure is byte-identical to the glossary's figure (American spelling in its label).
  `lean/` file names in the text are paths of the repository.

### Claim table

Source files are in the repository at `d21cc82`. `ann.` is `lean/annotations.txt`; `reg.` is `lean/POSTULATES.md`;
`HO` is `HANDOFF.md` Part 11.

| # | Statement on the page | Source | Note |
|---|---|---|---|
| 1 | Rule: gradient path, attractor, basin, atom (part 1) | glossary entries gradient path, attractor, basin, atom; Lean `Basins.basin`, `Traj` | Definitions as in the glossary. |
| 2 | Most maxima lie at nuclei; a non-nuclear maximum has a basin of its own | glossary, attractor | |
| 3 | No path crosses a basin boundary; where regular, the gradient is tangent: zero flux follows from the rule | glossary, atom (callout); `bg-gradient-flows` part 6; Lean `BasinInt.invariant_basin` | Classical for a regular surface. The page says the converse is not shown (ann. of `mem_iff_mem_basin`). |
| 4 | Six requirements S1 to S6, with the standard names | reg. section S table; the coordinator's names | Wording condensed. |
| 5 | Additivity over atoms when the basins cover space | ann. `Select.Selector.additivity` | Candidate. |
| 6 | A density with a sphere of maxima has no countable covering family | ann. `Basins.shell_not_covered` | Approved headline 10. |
| 7 | Bader's atom: attractor and basin, zero-flux boundary | glossary, atom and zero-flux surface (Bader 1990) | Bader 1990 not re-read. |
| 8 | Lithium dimer: three maxima, three basins, two surfaces; 5.051 bohr, RHF, def2-TZVP | `bg-gradient-flows` part 9 and `reviews/bg-gradient-flows.md`; the glossary's captions | That page's verdict is "changes required" (R1 to R4); the record says the lithium-dimer numbers reproduce, and the glossary passed with this figure. |
| 9 | Laplacian integrates to zero over a basin; L(Ω) = -(1/4) integral of the Laplacian | ann. module `BasinIntZeroFlux` (assumes, not); Lean `setIntegral_laplacian_eq_zero`, `basin_integral_laplacian`, `schwartz_basin_integral_laplacian`; glossary, atomic Lagrangian | Hypotheses on the page: bounded Lipschitz gradient, integrability of the Laplacian and a weighted gradient norm over the basin; Schwartz class for every basin. The annotation excludes point nuclei and cusps; the page says so. |
| 10 | Postulate text | reg. E9 | "positive" of the register is replaced by "never negative" (AGENTS.md: no claim of strict positivity; the theorems assume positivity almost everywhere). |
| 11 | Maxwell source: charge density -J0, current -j for charge -1 | reg. E9, E6, D1; glossary, J0 | |
| 12 | Never negative; can vanish; many-electron J0 from the density matrix | glossary, J0; reg. E6 | |
| 13 | Continuity equation | ann. `Open.dirac_continuity` | Supporting. |
| 14 | Frame named; uniqueness and moving nuclei not established | reg. E9 (last sentence); glossary, rest frame | |
| 15 | The postulate motivates and does not derive; the surface law narrows the step | reg. E9 ("motivates, but does not derive"); HO plan | |
| 16 | Six surfaces, in the coordinator's order, with one descriptive clause each | HO "Can the determination be unique?" and the positivity paragraph (null rings, sign change of psibar psi, the Gordon field not a gradient); `research-dirac-surfaces` part 8; reg. section S table | The Pauli surface clause follows the coordinator's formula; the spin term is `s` of `research-dirac-surfaces` part 1. HO marks parts of this unreviewed. |
| 17 | Only the J0 surface uses the density that enters the Maxwell source | HO "Can the determination be unique?" | HO compares four surfaces; the page extends the sentence to the large-component and Pauli surfaces, which are built from the large component alone. |
| 18 | The zero-flux condition of J0 comes from one chosen form of the action | `research-dirac-surfaces` parts 4 and 8 | |
| 19 | Expected limit as c grows | `research-dirac-surfaces` part 5 ("expected, not shown"); reg. S5 | |
| 20 | Determination theorem: hypotheses; two regions of the kind agree almost everywhere | ann. `ae_unique` (approved headline 15, 2026-12-11); the proof goes through `mem_iff_mem_basin` and `ae_mem_iff_mem_basin` (supporting only); Lean statements | Mapping: tame = `Tame V`; "contains a" = `ha`; "every point of P in its closure is a" = `only`; coverage = `cover`. The page does not require a to lie in P; Lean does not either. The page names the two supporting statements only as the steps `ae_unique` rests on. |
| 21 | Counterexamples when a hypothesis is dropped | ann. `mem_iff_mem_basin`, not | |
| 22 | Zero-flux-bounded implies invariant is not shown | ann. `mem_iff_mem_basin`, not | |
| 23 | Non-vacuity; with `ae_unique`, the basin is the only region of the kind up to a null set | ann. `basin_meets_hypotheses` (approved headline 16, 2026-12-11) | The page states the combination only for attracting candidate attractors, as `basin_meets_hypotheses` requires. |
| 24 | Peak: critical point, positive, no positive curvature | Lean `peaks`, `criticalSet`; ann. `j0_atom_determined` | |
| 25 | Chain: `j0_eq_density`, `contDiff_j0`, `ae_basin_peak`, `j0_partition`, `j0_selector_atom_determined`, `ae_basin_max_of_morse`; `j0_atom_determined` as a supporting step | the annotation of each | The page calls `j0_partition`, `j0_selector_atom_determined` and `ae_basin_max_of_morse` proved in Lean (approved headlines 14, 17, 9); `j0_atom_determined` is supporting only and is named as the step `j0_selector_atom_determined` rests on. `j0_allPeak_partition` has no annotation block; the page names it only as the register and the annotation of `j0_atom_determined` do. |
| 26 | One spinor field; many-electron J0 not covered | ann. `Select.DiracState`; ann. `j0_atom_determined` | The sentence that the general statements apply to a many-electron J0 if it has the stated properties is the author's reading. |
| 27 | Surface law part 1 | ann. `covariant_parallel`, `covariant_factor_radial`, `flux_iff_of_parallel`; `lean/QtaimProofs/SurfaceLaw.lean` | Covariant = every linear isometry. The page says "Lean checks the proof; the statement awaits the maintainer's approval", as the coordinator instructed (the surface law is approved only after its independent review, from Wednesday). It does not call the statement proved. |
| 28 | Planned parts: statement, angle reduction, rigidity, conserved currents, Maxwell source | HO "The surface law: statement and plan"; `STATE.md` item 5 | Wording follows HO. The arguments of angle reduction and rigidity are HO's, not re-derived. |
| 29 | Limit of large c: pointwise statement only | ann. `Select.zero_flux_limit`, `zero_flux_limit_moving` | |
| 30 | Molecular states, frame, Morse genericity, cusp | ann. `j0_atom_determined`, not; HO "Can the determination be unique?" (to prove before adopting it) | |
| 31 | Standing of each named statement | the maintainer's decisions of 2026-12-11 as relayed by the coordinator (below); ann. flags and `lean/approvals.json` for the rest | The table of part 6 follows the list below. |

### Standing of the named Lean statements

The page follows the maintainer's decisions of 2026-12-11, relayed by the coordinator, who records them in
`lean/annotations.txt` and `lean/approvals.json` on `dev-1.11.0`. This branch does not yet contain that record, so the
Lean records copied into the review package predate it; check the table against the updated files after the merge.

- Approved as headline statements on 2026-12-11: `Determination.ae_unique` (15), `Determination.basin_meets_hypotheses`
  (16), `Determination.j0_selector_atom_determined` (17) and `Determination.exists_const_regional_value` (18; named on
  the action page). The page calls them proved in Lean.
- Approved earlier: `Basins.shell_not_covered` (10), `Basins.j0_partition` (14), `Basins.ae_basin_max_of_morse` (9).
  The page calls them proved in Lean.
- Supporting only: `Determination.mem_iff_mem_basin`, `Determination.ae_mem_iff_mem_basin`,
  `Determination.j0_atom_determined`. The page names them only as steps that a headline statement rests on.
- Not approved: the surface law (`SurfaceLaw.covariant_parallel`, `covariant_factor_radial`, `flux_iff_of_parallel`).
  The page says "Lean checks the proof; the statement awaits the maintainer's approval". Approval follows its
  independent review, from Wednesday.
- Unchanged by the decisions: candidates `Select.Selector.additivity` and `Select.zero_flux_limit_moving`; the other
  named statements supporting; `j0_allPeak_partition` without an annotation block.

## Points for the reviewer to press

1. Wording of proof status: part 4 calls only approved headline statements "proved in Lean", names supporting statements
   so that they can be found without citing them as proved on their own, and says of the first part of the surface law
   that Lean checks the proof and the statement awaits approval. Does every sentence of parts 1 to 5 keep within
   `lean/STANDARD.md` (only approved headline statements may be cited as proved)? In particular the sentences that
   state a supporting statement's content: `Basins.ae_basin_peak` (named as the supporting statement the next two chain
   items rest on), `Bridge.j0_eq_density`, `Select.contDiff_j0`, `Open.dirac_continuity` and
   `BasinInt.basin_integral_laplacian`.
2. The plain-word renderings of "tame", "peak" and "no solution enters or leaves" against the Lean definitions.
3. Claim 3: the step from invariance of a basin to tangency on a regular boundary is classical and not in Lean.
4. Claims 16 and 17: the surface descriptions rest on HANDOFF text that is marked unreviewed in places.
5. Claim 26 and the sentence on many-electron J0.
6. "In the rule of part 1 the basins are primary": a reading of Bader's theory, not a quotation.
7. The page has not been compared with a fresh Lean build.
8. Part 2 says "Every colored path ends at one of the three maxima." The figure also draws the two interatomic
   surfaces (whose paths end at bond points) and the bond paths of the molecular graph; the sentence is about the
   colored paths only. Does the sentence match the figure?

## Not checked

The Lean build was not re-run (`lean/axioms.txt` does not list the `Determination` or `SurfaceLaw` statements; `STATE.md`
and commit `1261814` record that they use the standard axioms only). Bader (1990) was not read. No reference was looked
up on the network.

## Findings and resolution

None yet.

## Verdict

Pending: full review pending: Gemini, after 2026-12-12 20:48 CST.
