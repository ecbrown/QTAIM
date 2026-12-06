# Independent review: the suite drafts (dev-site-suite 603e345)

Date: 2026-12-05. Head `603e345bc9ac6def806935b6a2cb523d021e8d93` (signed), compared with `10a641b`; trial merge with
master `95d7f28`. Six pages: hub (`research-lchem-subsystem-horizons`), Deep-Dive I
(`research-horizon-ehrenfest-stress`), Deep-Dive IV (`research-horizon-dirac-compton-surface`),
`research-lagrangian-ga44`, `conventions`, `qa-zero-flux`. The reviewer wrote none of it.

## Verdicts

| Page | Verdict |
| --- | --- |
| `conventions` | PASS |
| `qa-zero-flux` (banner removed) | PASS |
| `research-lagrangian-ga44` | PASS |
| hub (its zero-traction change judged here, as published text) | CHANGES REQUIRED: finding 1 |
| Deep-Dive I | CHANGES REQUIRED: findings 1 to 3 and 5 |
| Deep-Dive IV | CHANGES REQUIRED: finding 4 (a banner item) |

With the strings below applied exactly, the three become PASS on a re-diff.

## Findings (ranked)

1. **The second traction test is marked derived without two hypotheses** (hub section 2 "Rank 2"; Deep-Dive I section
   1). Walls of zero traction of σ − λ₃v₃v₃ are those orthogonal to v₃ only where the other two eigenvalues are
   nonzero; the pointwise Frobenius step needs v₃ differentiable at the point, that is, λ₃ simple. The pages print
   eigenvalues at the O–O midpoint only, not at (0.35, 0.22, 0.28). With the clauses the step is right: if a surface
   f = 0 through the point has normal v₃, write v₃ = N + f w with N = ∇f/|∇f|; then v₃·(∇×v₃) = 0 there.
2. **Deep-Dive I card, on an index without a banner: "break kinetic Hermiticity on H₂⁺".** For any H₂⁺ eigenstate the
   density, the electron field and the nuclear field are mirror symmetric, so the midplane is at once the zero-flux
   surface of ρ, of E_tot and of the Ehrenfest force, and K = G on it. The page computes a defect on HeH⁺ only.
3. **The same card: "F_xc · n = 0 isolates the exchange-correlation hole".** The banner says no surface was computed;
   the lede and the meta description now say "proposed". (The standard of the Deep-Dive III card.)
4. **Deep-Dive IV's figure gives +3.66025 bohr per atomic unit with no warning on that page.** The audit finds it wrong
   (3.66190; 3.66025 is a finite difference at E = 0.01). The hub's banner says so; Deep-Dive IV's does not.

5. **Deep-Dive I's meta description** (pointed out by the author) still lists Frobenius helicity among the obstructions
   of the full 3x3 traction. It bears only on the rule with one eigenvalue removed.

## Path to PASS (each old string occurs once; `suite-strings.json` in `~/.cache/qtaim-site-review/`)

1. hub
   - old: `and asks for walls of zero traction of what remains, which are everywhere orthogonal to`
   - new: `and asks for walls of zero traction of what remains, which, where the other two eigenvalues are nonzero, are everywhere orthogonal to`
2. hub
   - old: `the plane distribution twists non-integrably there, so no surface orthogonal to <math><msub><mi>𝐯</mi><mn>3</mn></msub></math> passes through that point.`
   - new: `the plane distribution twists non-integrably there, so, taking the eigenvalue of <math><msub><mi>𝐯</mi><mn>3</mn></msub></math> to be simple there, no surface orthogonal to <math><msub><mi>𝐯</mi><mn>3</mn></msub></math> passes through that point.`
3. Deep-Dive I
   - old: `They are surfaces everywhere orthogonal`
   - new: `Where the other two eigenvalues are nonzero, they are surfaces everywhere orthogonal`
4. Deep-Dive I
   - old: `so no surface orthogonal to <math><msub><mi>𝐯</mi><mn>3</mn></msub></math> passes through that point (derived)`
   - new: `so, taking the eigenvalue of <math><msub><mi>𝐯</mi><mn>3</mn></msub></math> to be simple there, no surface orthogonal to <math><msub><mi>𝐯</mi><mn>3</mn></msub></math> passes through that point (derived)`
5. Deep-Dive I (meta description)
   - old: `meet as open-atom boundaries via Rank-Nullity, Frobenius helicity n . (curl n) ≠ 0, and H2+ / HeH+ / H2O2 benchmarks`
   - new: `meet as open-atom boundaries via Rank-Nullity (with Frobenius helicity n . (curl n) ≠ 0 for walls with one stress eigenvalue removed) and H2+ / HeH+ / H2O2 benchmarks`
6. site.json (Deep-Dive I card)
   - old: `why Ehrenfest and E_tot · n = 0 break kinetic Hermiticity on H₂⁺ and Full-CI HeH⁺`
   - new: `why Ehrenfest and E_tot · n = 0 break kinetic Hermiticity on Full-CI HeH⁺`
7. site.json (Deep-Dive I card)
   - old: `and how the 2-RDM cumulant F_xc · n = 0 isolates the exchange–correlation hole.`
   - new: `and why the 2-RDM cumulant F_xc · n = 0 is proposed as an exchange–correlation diagnostic.`
8. audit-notices.json (Deep-Dive IV list)
   - old: `"Survival of the construction under all the listed extensions has not been computed."`
   - new: `"Survival of the construction under all the listed extensions has not been computed.",\n   "The surface-perturbation figure gives the H₂⁺ field response of the bond point as +3.66025 bohr per atomic unit of field; it should read 3.6619 (3.66025 is a finite difference at E = 0.01)."`

## Records

In every paragraph this branch added to the six records: replace `(draft)` by `(reviewed the same day, below)`;
replace both closing sentences ("Not independently reviewed; `review.status` was not changed." and "The verdict above
does not cover the corrected text, which awaits independent review; `review.status` was not changed.") by
"`review.status` was not changed."; and append:

- `conventions.md`: 2026-12-05, independent review (reviews/site-suite-2026-12-05.md) of the section 6 correction of the polymomentum item: the momentum entry and the sign of the Maxwell stress, the covariant-derivative condition, the scale row case by case, and Γchem non-negative. Passed. Not covered: numbers, citations and the page's other statements.
- `qa-zero-flux.md`: 2026-12-05, independent review (reviews/site-suite-2026-12-05.md) of the corrected section 4, title and description: the surface term of the scaling variation is the net flux, L(Ω) = K(Ω) − G(Ω) on solutions, and zero flux on every patch is a condition that defines the atom. Passed; the banner item of 5 December is removed. Not covered: numbers, citations and the other sections.
- `research-horizon-dirac-compton-surface.md`: 2026-12-05, independent review (reviews/site-suite-2026-12-05.md) of the corrections of 5 December, with that review's banner item on the field response in the surface figure: densities non-negative; the multicomponent kinetic identity; the atom as a choice (title, description, lede, section 2 and the closing section). Passed. Not covered: numbers against data and citations. The verdict above reviewed the page at 3c50e53; e42b91d changed it afterwards without a record. `review.status` was not changed and does not record a completed review of the current numbers and citations.
- `research-horizon-ehrenfest-stress.md`: 2026-12-05, independent review (reviews/site-suite-2026-12-05.md) of the corrections of 5 December, with that review's changes (conditions on the rule with one eigenvalue removed; the summary card and the description): the stress as the matter part of a chosen momentum entry and the translation-row identities; the atom as a choice; the zero-traction obstruction at the points tested, the hydrogen example (re-derived), and the removal of the sentence on traction across an interatomic wall. Passed. Not covered: numbers against data (the hydrogen peroxide values were not recomputed; the banner lists wrong HeH⁺ numbers and the Ehrenfest-zero formula) and citations. The verdict above reviewed the page at 3c50e53; e42b91d changed it afterwards without a record. `review.status` was not changed and does not record a completed review of the current numbers and citations.
- `research-lagrangian-ga44.md`: 2026-12-05, independent review (reviews/site-suite-2026-12-05.md): Γe non-negative, the Klein-horizon statement, and zero flux as a chosen wall condition (title, description, summary card, section 4 and figure 1, recompiled from its source). Passed; the banner item on strict positivity is removed. Not covered: numbers against data, citations and the page's other statements.
- `research-lchem-subsystem-horizons.md`: 2026-12-05, independent review (reviews/site-suite-2026-12-05.md) of the zero-traction text (suite list, section 2, figure 1, scorecard row 7), with that review's conditions on the rule with one eigenvalue removed; the hydrogen stress formula re-derived. Passed; the banner item on that inference is removed. Not covered: numbers against data (hydrogen peroxide not recomputed) and citations. `review.status` stays as the record above says.

Deep-Dive I and Deep-Dive IV are in the position of the hub and Deep-Dive III: `e42b91d` changed them after their
verdicts without a record. Your decision that the hub and Deep-Dive III keep `passed` does not name them; please have
the maintainer extend or refuse it.

## Merging

Against master `95d7f28` two files conflict:

- `site/audit-notices.json`, list `conventions`: drop the geometry-solver item (removed by `0be0e8e`) and the two
  section 6 items (removed here): seven items remain, and the last ("The critical-point certified flag ...") loses its
  trailing comma.
- `reviews/conventions.md`: keep both blocks, master's first.

`site/articles/conventions.html` merges by itself. I built exactly that merge with the strings and records above:
78 pages, 0 problems; `docs/` differs from master's in the six pages, the research index and the manifest. That tree
(`~/.cache/qtaim-site-review/mclone2/`) is the re-diff target. The PASS covers a further merge of master that changes
none of the six articles, their figures, their cards or their banner lists, with record conflicts resolved by keeping
both blocks. No record states a banner count that the merge falsifies.

## The author's open points

| Point | Finding |
| --- | --- |
| no surface orthogonal to v₃ passes through the point | right with λ₃ simple (finding 1) |
| walls orthogonal to v₃ assume the other two eigenvalues nonzero | yes; state it (finding 1) |
| the traction of σ on them is the removed eigenvalue times n | right |
| hydrogen formula σ = ψ²(r̂r̂ − 1)/(2r) | right (`~/.cache/qtaim-site-review/suite/hydrogen.wls`), from σ_ij = ½(ψ∂ᵢ∂ⱼψ − ∂ᵢψ∂ⱼψ), the hub's σ; σ·r̂ = 0 |
| hydrogen peroxide numbers | not recomputed here; the audit reproduced the midpoint eigenvalues, determinant and Frobenius value |
| Deep-Dive IV card names Furry Compton POVM skins on the index | acceptable: it names a subject and claims no success. Dropping "O(λ_C²)" would be better, the scaling resting on a line integral |
| Deep-Dive I deletion | a pure deletion; no remaining sentence on any of the six pages makes the claim, so the scratch H₂⁺ number (not rechecked) carries nothing on the site |
| conventions sign | agrees with momentum balance and with my matrix check of the sandwich in the horizon review; consistent with section 3, whose B is c times the library's |

## Checked and found right

- Banner removals: conventions (momentum sign, amplitude row), qa-zero-flux (generators), ga44 and Deep-Dive IV
  (strict positivity), hub (det σ at one point): in the full text, figure text, titles, descriptions and cards of the six
  pages no instance of a removed item survives. The other articles and cards were searched for the momentum sign, the amplitude row of Γ_chem,
  "strictly positive", zero-traction and Frobenius or rank-nullity wording and patchwise flux from translations or
  dilations: no instance of a removed claim (`qa-q021-boundary-laws` states the traction condition correctly).
- Rows and walls: the translation row and its displacement-term form (as passed on the hub); the scale-variation surface
  term δL = εL = ε(K − G) = −(ε/4)∮∇ρ·n dS; the multicomponent kinetic identity with weights m_e/m_s; J⁰ ≥ ρ₀ at
  a Klein point with ρ₀ > 0; "regions with only a vanishing net flux also have K = G".
- Cross-references: hub §3 "Do the rows single out one atom?" says what is cited; `qa-q021-boundary-laws` has the
  net-zero-flux examples.
- Figures: the three changed figures recompile byte for byte from their `.tex`, hashes match `figures.json`, hex colours
  only; rendered, no overflow.
- Mechanics: the six sources parse as XML; no bold variant, `!` or backtick in text.

## Not blocking

- `research-lagrangian-ga44`, unchanged text: "both difficulties disappear cleanly" (section 3) and the card's
  "resolving the relativistic vanishing-Dirac-Lagrangian paradox" claim more than the page shows.

- Conventions calls row i = 0 "the scale row"; the hub calls it the amplitude row and has a separate dilation row.
  "Amplitude (scale) row" would prevent a misreading.
- Deep-Dive I's section 2 heading says the surfaces "fail on H₂⁺ and HeH⁺"; on field-free H₂⁺ they coincide with
  Bader's midplane (what fails there is only their sensitivity to the state).
- Deep-Dive IV's multicomponent identity holds for kinetic terms in inertial coordinates; "the common point and the
  frame are choices" does not say that body-fixed coordinates add cross terms.

## Not checked

Numbers against data and citations on all six pages; the 𝔰𝔭𝔦𝔫/𝔬𝔰𝔭, Witt, Furry and Compton statements the corrections
did not change; Windows, macOS, Firefox.

## Follow-up after publication (master `74e188c`)

Published as the target tree. Three corrections, found on a last check of this report:

1. **A published banner clause is false (older than this suite).** Deep-Dive I: "The formula for the zero of the
   Ehrenfest force for any one-electron state is wrong, as is its independence of external laser fields." The page has
   given z = R√Z_A/(√Z_A + √Z_B), the right formula, since `3c50e53`; the audit of 4 December quoted it without the
   square roots. Only the laser-field clause stands. My Deep-Dive I record sentence repeated the error.
   - `site/audit-notices.json`: replace that item by
     `The statement that the zero of the Ehrenfest force of a one-electron state is independent of external laser fields is wrong: an external field enters the force.`
   - `reviews/research-horizon-ehrenfest-stress.md`: replace "(the hydrogen peroxide values were not recomputed; the
     banner lists wrong HeH⁺ numbers and the Ehrenfest-zero formula) and citations." by "(the hydrogen peroxide values,
     and the near-exact H₂⁺ value cited in the record above, were not recomputed; the banner lists wrong HeH⁺ numbers)
     and citations." and append: "2026-12-05: the banner item calling the formula for the zero of the Ehrenfest force
     wrong is corrected. The page's formula, z = R√Z_A/(√Z_A + √Z_B) from nucleus A, is right and has stood since
     3c50e53; the audit of 4 December quoted it without the square roots. The independence of that zero from external
     laser fields is wrong, as the banner still says."
2. `reviews/conventions.md`: replace "scale row case by case, and Γchem non-negative. Passed. Not covered: numbers,
   citations and the page's other statements." by "scale row case by case, and Γchem non-negative. Passed. Not covered:
   numbers, citations, the page's other statements, and the check of the sign against the linked library reported above
   (the sign was checked with the reviewer's own matrices, reviews/site-horizons-2026-12-05.md)."
3. `reviews/research-horizon-dirac-compton-surface.md`: replace "Passed. Not covered: numbers against data and
   citations." by "Passed. Not covered: numbers against data (the 3.6619 of the new banner item is the audit's value,
   not recomputed) and citations."

The audit's entry 4 for Deep-Dive I should be annotated (`reviews/audit-2026-12-04.md`).
