# Review record: `action-balance` ("The action and its balance laws")

- **Status:** full review pending: Gemini, after 2026-12-12 20:48 CST. No independent review has run. The author's own
  checks below are not a review.
- **Page:** `site/articles/action-balance.html` (`slug: action-balance`)
- **Page SHA-256:** `41d7bf556813140374758d567b9e1ea249ae19167228a016af82ca9b67b42cd8`
- **Author:** an AI agent (Claude), 2026-12-11, branch `worktree-agent-a867caa2c346111bc`, from `dev-1.11.0` at `d21cc82`.
- **Registration:** the page is not in `site.json` yet. The entry (section `action`, status `in-review`) is in
  `drafts/site-structure.md`, part 6. The status is set at merge.
- **Review package:** prepared, with the prompt (the coordinator holds its path).

## What the page claims

The action gives the field equations and balance laws that hold for every region; the balance laws are local identities
integrated over any region, with a flux term for a moving boundary. Lean checks the charge balance for any compact
region and for boxes, and local momentum and energy balances; it does not check the flux form on a curved or deforming
region. Bader's use of the action is described as the right idea (open systems with balance laws) reached by a route
that does not select the atoms. Two Lean results show that the value of the action on a region does not pick the region
(a constant on a fixed region; a Lagrangian that vanishes on solutions). The matter action is stationary under every
surface variation (Lean, headline statement 2); the full action is stationary under none where E^2 exceeds B^2
(derived, not in Lean); the free-boundary condition is overdetermined (argued, not in Lean). The page adds no number
beyond the lithium hydride geometry of the source caption.

## Author's checks (not independent)

### Build and markup

- `python3 tools/build_site.py --preview` with the page and `selector` registered in an uncommitted copy of
  `site.json`: 0 problems.
- The fragment parses with `xml.etree.ElementTree` when wrapped in a root element; ids are unique; no `!`, no raw
  backtick, no `mathvariant="bold"`.
- Question marks: one, in the lede. No quotations. No "wall". No British spellings outside HTML attribute names.
- The inline figure is the compiled TikZ figure `site/figures/bg-calculus-of-variations/bg-calculus-of-variations-3.svg`
  (name `bg-calculus-of-variations-3` in `site/figures/figures.json`), unchanged.

### Claim table

`ann.` is `lean/annotations.txt`; `reg.` is `lean/POSTULATES.md`; `HO` is `HANDOFF.md` Part 11.

| # | Statement on the page | Source | Note |
|---|---|---|---|
| 1 | Lagrangian density, regional Lagrangian, action; stationarity gives the field equations; Schwinger's form | glossary, Lagrangian density and action, principle of stationary action | |
| 2 | Noether: phase gives number conservation; translations give momentum and energy balance | standard; HO "The AIM story retold" item 2 | The Lean balances are derived from the Dirac equation, not through Noether; the page does not say otherwise. |
| 3 | Balance law with moving boundary; Reynolds transport theorem | glossary, balance law on a moving boundary | |
| 4 | Charge: continuity, compact region, box at rest, translating box; J0 and j defined | ann. `Open.dirac_continuity`, `dirac_charge_balance_region`, `dirac_charge_balance_box`, `dirac_charge_balance_translating_box`, `Open.density`, `Open.current` | Continuity needs differentiability; the region and box statements need once continuous differentiability. The page says each. The box statement is headline 1, approved. |
| 5 | Momentum, energy, spin, angular momentum balances; coupled to Maxwell; conserved where external sources vanish | ann. modules `DiracStressMatter`, `DiracStressCoupled`, `DiracStressSpin`; `DiracStress.closed_conservation`, `momentum_balance_*`, `energy_balance`, `spin_balance`, `angular_balance_*` | Boxes at rest, flat space, classical Maxwell fields. Supporting statements, named only as a namespace. |
| 6 | Flux form on curved or deforming regions not checked | ann. modules `OpenRegion` (not) and `BasinIntReynolds` (not) | |
| 7 | Transport for regions carried by a flow; rigidly translating basin | ann. `BasinInt.hasDerivAt_integral_image_flow`, `hasDerivAt_translating_basin` | |
| 8 | The library reports L(Ω), the closure residual, an equilibrium virial estimate | `include/QTAIM.h` (`L`, `closure_residual`, `E_virial`); glossary, closure and atomic Lagrangian; `AGENTS.md` "Honest output" | |
| 9 | Bader's use: open system, Schwinger's principle on a region, regional theorems | `bo-spine` parts 1 and 2; `bg-calculus-of-variations` part 5; glossary, principle of stationary action | The citations are those of `bo-spine` (tagged record there); none re-read. |
| 10 | Extending Schwinger's principle to a region is a postulate | reg. B5; `qa-q021-boundary-laws` part 4 | |
| 11 | L(Ω) = K - G = -(1/4) integral of grad rho . n; the variation; net flux; "zero net flux is the further condition" | `bg-calculus-of-variations` parts 3 to 5; `qa-zero-flux` part 4 (rescaling variation gives -(eps/4) times the net flux, equal to eps L); `qa-q021-boundary-laws` part 4 | The requirement is on the variation of the net flux; zero net flux gives K = G. |
| 12 | Three reasons; the Laplacian form; three choices make the atom | HO "The boundary in four settings" (Bader boundary, dyadic); reg. E1; `qa-q021-boundary-laws` part 4 | |
| 13 | One-dimensional models: periodic density; free standing wave | ann. `netFlux_zero_not_unique`, `pointwise_flux_zero_boundary_peak`, `OpenAtom.Line.net_flux_does_not_select` | The page omits the constants of the models and says they are one-dimensional. |
| 14 | Lithium hydride: three planes of zero net flux; caption | `bg-calculus-of-variations` part 6 and `reviews/bg-calculus-of-variations.md` (net-zero heights reproduce) | The page gives no height. "Flux through each is zero in total and not at individual points": the source's gross-flux column and sentence. |
| 15 | What the use of the action gets right; the route that does not select | HO "What the variational derivation of the atom gets right, and what the action cannot do" | |
| 16 | L(Ω) is well defined and a diagnostic; near zero is necessary, not sufficient | HO "Is integrating the Lagrangian density to obtain L(Omega) a problem?"; the figure | |
| 17 | A constant is a divergence; no field variation changes; regional value any t | ann. `divg_linearField`, `hasDerivAt_add_const_iff`, `exists_const_regional_value` | The last is approved headline 18 (2026-12-11) and the page calls it proved in Lean; the other two are supporting. |
| 18 | Limits: finite positive volume; moving regions changed by c times the change of volume; coordinate-dependent divergence | ann. `exists_const_regional_value`, not | |
| 19 | The symmetrized first-order Dirac Lagrangian vanishes on solutions; every region inside has value zero | ann. `Bridge.lagrangian_zero_of_diracAt`, `Open.dirac_regional_lagrangian_zero`, `regional_value_zero_of_vanishing` | Lean is for the symmetrized form. |
| 20 | The one-sided form vanishes at once; the forms differ by a divergence that vanishes by continuity | HO "The boundary in four settings" | Classical, not in Lean. |
| 21 | Cioslowski and Karwowski pointed out the vanishing | `commentary-cioslowski-dirac`; `research-dirac-surfaces` part 11 | The reference is tagged second-hand there ("original not read here"). |
| 22 | No general impossibility theorem is claimed | ann. `Determination` module not; HO conclusion | |
| 23 | Shape derivative: integral of the density times the normal displacement | HO "Is the action stationary under variations of the J0 surface?"; `bg-calculus-of-variations` part 5 | Fields held at a solution. |
| 24 | The matter action is stationary under surface variations; Lean statement and hypotheses | ann. `Action.regional_action_derivative_of_vanishing`; Lean `DiracRegionalAction.lean` | Headline 2, approved. Hypotheses on the page: psi, eta once continuously differentiable; continuous potential; the Lagrangian of psi zero on a compact K; regions measurable in K with symmetric difference of volume tending to zero. The annotation excludes "that any family of atomic regions is continuous in measure"; the Lean regions lie in a compact set, so an unbounded outer atom is not covered. The page says so and rests that case on the pointwise vanishing of the density (classical, not in Lean); the second table of part 7 lists it. |
| 25 | Maxwell density (E^2 - B^2)/8 pi in Gaussian units | HO ("-F F/16 pi = (E^2 - B^2)/8 pi") | |
| 26 | A surface is stationary only where E^2 - B^2 vanishes almost everywhere on it | the author's derivation: the first variation is the surface integral of f times delta n, which vanishes for every delta n only if f = 0 almost everywhere on the surface | Not in Lean; the page says so. |
| 27 | In a molecule E^2 exceeds B^2 almost everywhere | HO (same sentence) | Marked on the page as a physical estimate. |
| 28 | The regional value of the full action gains the volume integral of the Maxwell density | HO "The boundary in four settings" (L_chem, dyadic) | |
| 29 | Planned Lean statement: no stationary variation where E^2 - B^2 is positive on a surface, first for star-shaped regions | HO "Is the action stationary under variations of the J0 surface?" (to prove (a)) | |
| 30 | Free boundary: natural condition T n = 0; three or four equations for one function; overdetermined | HO (same section); planned (b) | The reading that the condition says no energy or momentum crosses the surface is a direct reading of the equation, not in HO. |
| 31 | The selector must state six things, including that its basins cover space | reg. section S; the selector page | |
| 32 | Standing of each named Lean statement | ann. flags; `lean/approvals.json` | By script. |

### Standing of the named Lean statements

Approved headline statements: `Open.dirac_charge_balance_box` (1), `Action.regional_action_derivative_of_vanishing` (2),
`OpenAtom.Line.net_flux_does_not_select` (7) and, on 2026-12-11 as relayed by the coordinator,
`Determination.exists_const_regional_value` (18). The page calls them proved in Lean. The candidate is
`Open.dirac_regional_lagrangian_zero`; the rest are supporting, and the page does not cite them as proved on their own.
The approval of 2026-12-11 is being recorded in `lean/annotations.txt` and `lean/approvals.json` on `dev-1.11.0` and is
not yet in this branch, so the Lean records copied into the review package predate it; check part 7's table against
the updated files after the merge. The page lists each statement with its file in part 7, and lists in a second table
the claims Lean does not check.

## Points for the reviewer to press

1. Fairness of part 2 toward Bader: each step against the cited pages, and the sentence "The idea was right, and the
   route to the boundary was not".
2. Claim 26, the derivation of "stationary only where E^2 - B^2 vanishes almost everywhere", and claim 30, the count of
   equations against unknowns, which the page labels derived or argued.
3. Claim 20: the one-sided form of the Dirac Lagrangian.
4. Claim 2: whether the Noether paragraph overstates what the Lean statements establish.
5. Claim 14: the phrase "none is an interatomic surface" and the gross-flux reading.
6. The consistency of part 4 with `research-dirac-surfaces`, where one chosen form of the action does give a zero-flux
   condition for J0.
7. Gaussian units against the atomic units of the rest of the page.
8. Claim 24: whether the sentence on unbounded regions is accurate and sufficient, and whether the matter action is
   "stationary under variations of the J0 surface" is stated within what the Lean statement and the pointwise argument
   each support.

## Not checked

The Lean build was not re-run. Bader (1990), Srebrenik and Bader (1975), Bader, Nguyen-Dang and Tal (1981),
Cioslowski and Karwowski (2001) and Schwinger (1951) were not read; the reference lines copy those of `bo-spine`, the
commentary page and the glossary. No reference was looked up on the network.

## Findings and resolution

None yet.

## Verdict

Pending: full review pending: Gemini, after 2026-12-12 20:48 CST.
