# Review record: `action-balance` ("The action and its balance laws")

- **Status:** Wolfram AI full review done on 2026-12-11 (3 rounds, final verdict PASS with no blocking finding, on the page before
  one change of the references and one sentence; see "Full review" below). A second read of the final text (2 rounds, PASS and a
  focused check) was done after the proof-status changes of 2026-12-11 (see "Second read"). At the maintainer's decision of
  2026-12-11 no review waits for Gemini or Codex. A full Codex review (gpt-6-astra, ultra, read-only) was done on 2026-12-11
  (CHANGES REQUIRED; seventeen findings applied or applied in part; a second round of three more findings, all applied; see "Full
  review (2026-12-11): Codex gpt-6-astra ultra"); A third Codex round could not run, because the Codex quota ended (until
  2026-12-18 22:23, as the coordinator reported); a focused read of the changed text by the Wolfram AI with gpt-5.4 took its place
  (round A CHANGES REQUIRED, one blocking finding, rejected, and one non-blocking finding, applied; round B on the final text PASS, no
  finding; round C on one sentence group reworded afterwards PASS, no finding; see "Focused read of the final text"). Codex has not read the final text. The author's own checks are not a review.
- **Page:** `site/articles/action-balance.html` (`slug: action-balance`)
- **Page SHA-256:** `ce71657c22ebc71f8b60678ef4b1ac3679c8106740e8ae79aeefacea2468c5d1`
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
surface variation (Lean, headline statement 2); a surface on which E^2 exceeds B^2 almost everywhere is not stationary under the full
action (derived, not in Lean); the conditions of the free-boundary problem are stated for two classes of variations (derived, not in Lean). The page adds no number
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
| 4 | Charge: continuity, compact region, box at rest, translating box; J0 and j defined | ann. `Open.dirac_continuity`, `dirac_charge_balance_region`, `dirac_charge_balance_box`, `dirac_charge_balance_translating_box`, `Open.density`, `Open.current` | Continuity needs differentiability; the region and box statements need once continuous differentiability. The page says each, and since the second read it also says that the matrices alpha_k and beta are Hermitian. The box statement is headline 1; `dirac_continuity`, `dirac_charge_balance_region` and `dirac_charge_balance_translating_box` are approved headlines 24, 43 and 44 (2026-12-11). Codex C-F13, C-F8: the balance formula needs more than a regular boundary (the page now says so). Rule of 1.11.0: of these only the box statement is recorded; the page says "Lean checks the proof" of the others (the page names them under "Lean checks part of this", without the word proved). |
| 5 | Balances of energy, momentum, orbital plus spin angular momentum and spin for one classical (c-number) Dirac field of charge -1 in given potentials (canonical tensor); coupled to Maxwell's equations with prescribed external sources: the total momentum of electrons and field in a rectangular box at rest, and local conservation of the total symmetrized momentum and total energy where the external sources vanish | Lean statements (`DiracStressMatter.lean`, `DiracStressSpin.lean`, `DiracStressCoupled.lean`) and annotation blocks of `DiracStress.energy_balance` (39), `momentum_balance_canonical` (40), `angular_balance_canonical` (37), `spin_balance` (41), `total_force_box` (42), `closed_conservation` (38), and the module blocks | All six are approved headlines (2026-12-11). Hypotheses on the page: Hermitian alpha_k and beta that obey the Dirac multiplication table; for the local statements the spinor twice continuously differentiable, the potentials differentiable and the equation near the point (`spin_balance` needs only differentiability and the equation at the point, a weaker hypothesis); for `total_force_box` spinor and potentials twice continuously differentiable, the equation near every point of the box and Maxwell's equations with the electron and external sources. The last sentence of the bullet echoes the `not:` lines (no derivation from an action; the symmetrized tensor is not preferred). The earlier sentence that the coupled field obeys local balances of momentum, energy, spin and angular momentum was replaced: for the coupled field only `closed_conservation` is a local statement, and `total_force_box` is the box form. Boxes at rest, flat space, classical Maxwell fields. Codex C-F10, C-F14, C-F15: the page now states the nonzero speed of light and the real potentials, writes the spin source as Pi_ij - Pi_ji, and calls the box momentum symmetrized. Rule of 1.11.0: none of the six is recorded; the page now says "Lean checks the proofs of all six statements". |
| 6 | Flux form on curved or deforming regions not checked | ann. modules `OpenRegion` (not) and `BasinIntReynolds` (not) | |
| 7 | Transport for regions carried by a flow; rigidly translating basin | ann. `BasinInt.hasDerivAt_integral_image_flow`, `hasDerivAt_translating_basin`; Lean `BasinIntReynolds.lean` | Headlines 26 and 27 (relayed on 2026-12-11 as approved, then deferred; not recorded in `lean/approvals.json`, so the page says "Lean checks the proof"). Since the second read the page gives the hypotheses of both: V once continuously differentiable, bounded and Lipschitz (Tame); the region measurable; theta once continuously differentiable and integrable with the derivative of theta along V integrable; the conclusion at time zero; for the translating basin, rho with once continuously differentiable gradient and velocity c. Codex C-F9: the page now states that the field is time independent and the integrability over all space. |
| 8 | The library reports L(Ω), the closure residual, an equilibrium virial estimate | `include/QTAIM.h` (`L`, `closure_residual`, `E_virial`); glossary, closure and atomic Lagrangian; `AGENTS.md` "Honest output" | |
| 9 | Bader's use: open system, Schwinger's principle on a region, regional theorems | `bo-spine` parts 1 and 2; `bg-calculus-of-variations` part 5; glossary, principle of stationary action | The citations are those of `bo-spine` (tagged record there); none re-read. |
| 10 | Extending Schwinger's principle to a region is a postulate | reg. B5; `qa-q021-boundary-laws` part 4 | |
| 11 | L(Ω) = K - G = -(1/4) integral of grad rho . n; the variation; net flux; "zero net flux is the further condition" | `bg-calculus-of-variations` parts 3 to 5; `qa-zero-flux` part 4 (rescaling variation gives -(eps/4) times the net flux, equal to eps L); `qa-q021-boundary-laws` part 4 | The requirement is on the variation of the net flux; zero net flux gives K = G. Codex round 2, C2-F2: the pointwise condition must be imposed on the region of every trial function; the page now says so. |
| 12 | Three reasons; the Laplacian form; three choices make the atom | HO "The boundary in four settings" (Bader boundary, dyadic); reg. E1; `qa-q021-boundary-laws` part 4 | Codex C-F1: the sign of the divergence on the page was wrong; the Laplacian form is the gradient form plus 1/4 laplacian rho (`qa-q021-boundary-laws` part 4). Codex round 2, C2-F2: the same qualification. |
| 13 | One-dimensional models: periodic density; free standing wave | ann. `netFlux_zero_not_unique`, `pointwise_flux_zero_boundary_peak`, `OpenAtom.Line.net_flux_does_not_select` | Headlines 20 and 21 (relayed on 2026-12-11 as approved, then deferred; not recorded, so the page says "Lean checks the proof") and 7 (recorded; "proved in Lean"). The page omits the constants of the models and says they are one-dimensional. Codex C-F11: the Lean statement is two flux equalities; that one interval is the closure of the basin of a maximum and the other contains no maximum is elementary and is not in the statement (the page now says so). |
| 14 | Lithium hydride: three planes of zero net flux; caption | `bg-calculus-of-variations` part 6 and `reviews/bg-calculus-of-variations.md` (net-zero heights reproduce) | The page gives no height. "Flux through each is zero in total and not at individual points": the source's gross-flux column and sentence. |
| 15 | What the use of the action gets right; the route that does not select | HO "What the variational derivation of the atom gets right, and what the action cannot do" | |
| 16 | L(Ω) is well defined and a diagnostic; near zero is necessary, not sufficient | HO "Is integrating the Lagrangian density to obtain L(Omega) a problem?"; the figure | |
| 17 | A constant is a divergence; no field variation changes; regional value any t | ann. `divg_linearField`, `hasDerivAt_add_const_iff`, `exists_const_regional_value` | Headline 18 is recorded and the page calls `exists_const_regional_value` proved in Lean; headlines 34 and 35 are not recorded, and the page names them without a status word. |
| 18 | Limits: finite positive volume; moving regions changed by c times the change of volume; coordinate-dependent divergence | ann. `exists_const_regional_value`, not | |
| 19 | The symmetrized first-order Dirac Lagrangian vanishes on solutions; every region inside has value zero | ann. `Bridge.lagrangian_zero_of_diracAt`, `Open.dirac_regional_lagrangian_zero`, `regional_value_zero_of_vanishing` | Headlines 19, 45 and 23 (relayed on 2026-12-11 as approved, then deferred; not recorded, so the page says "Lean checks the proof"). Lean is for the symmetrized form. Codex C-F8: the page now states the hypotheses of both statements (Hermitian matrices, beta^2 = 1, real potentials, differentiability; for the covariant statement the condition on the gamma matrices, natural units). |
| 20 | The one-sided form vanishes at once; the forms differ by a divergence that vanishes by continuity | HO "The boundary in four settings" | Classical, not in Lean. |
| 21 | Cioslowski and Karwowski pointed out the vanishing; the account here is second-hand, from the abstract of Zapata-Escobar and Maldonado (2025); the chapter was not read | `commentary-cioslowski-dirac`; `research-dirac-surfaces` part 11 ("original not read here"); the coordinator's message of 2026-12-11, which gives the settled chapter citation and names the abstract as the source of the account | The chapter citation (title, Springer US 2001, pp. 101-112, DOI 10.1007/978-1-4757-3273-3_7) is marked `[record]` and the paper of Zapata-Escobar and Maldonado `[abstract]`. The author did not see that abstract; the attribution is the coordinator's, from the prior-art research. |
| 22 | No general impossibility theorem is claimed | ann. `Determination` module not; HO conclusion | |
| 23 | Shape derivative: integral of the density times the normal displacement | HO "Is the action stationary under variations of the J0 surface?"; `bg-calculus-of-variations` part 5 | Fields held at a solution. Codex C-F2: for a spatial boundary the derivative is that of the regional Lagrangian; the action over a time interval is its time integral. The page now says so. Codex round 2, C2-F1: the factor "length of the interval" holds only where the on-solution density and the boundary do not depend on time; the page now says so and keeps the time integral otherwise. |
| 24 | The matter action is stationary under surface variations; Lean statement and hypotheses | ann. `Action.regional_action_derivative_of_vanishing`; Lean `DiracRegionalAction.lean` | Headline 2, approved. Hypotheses on the page (the potentials were not on the page until the Codex review, C-F7, although this record said so): psi, eta once continuously differentiable; continuous real potentials; the Lagrangian of psi zero on a compact K; regions measurable in K with symmetric difference of volume tending to zero. The annotation excludes "that any family of atomic regions is continuous in measure"; the Lean regions lie in a compact set, so an unbounded outer atom is not covered. The page says so and rests that case on the pointwise vanishing of the density (classical, not in Lean); the second table of part 7 lists it. |
| 25 | Maxwell Lagrangian density (E^2 - B^2)/8 pi in Gaussian units, in which E and B have the same dimensions; these are the units of the Lean statements of part 1 that involve the fields (atomic units, the magnetic field in the Gaussian convention, c written out) | HO ("-F F/16 pi = (E^2 - B^2)/8 pi"); `lean/QtaimProofs/DiracMaxwell.lean` (header: "Gaussian units, as used with atomic units elsewhere in this library"; energy density (E^2 + B^2)/8 pi, which is not the Lagrangian density) | The word "Lagrangian" was added after a reviewer read "density" as the energy density. The clause on the units was added after the second read. |
| 26 | A surface is stationary, for displacements that depend on time as well as position, only where E^2 - B^2 vanishes almost everywhere on it | the author's derivation: the first variation is the surface integral of f times delta n, which vanishes for every delta n only if f = 0 almost everywhere on the surface | Not in Lean; the page says so. Codex C-F5: the page now says that the surface is not stationary if some variation has a nonzero first variation. |
| 27 | Whether E^2 exceeds B^2 at almost every point of a molecule's J0 surface is a property of its fields; not proved, and the page gives no argument | HO (same sentence) | The page first called it a physical estimate. Codex C-F4: positivity almost everywhere in volume does not give positivity on a surface; the page now states the hypothesis on the surface. Codex round 2, C2-F3: near-staticity does not give E^2 > B^2 almost everywhere either; the page no longer calls it an estimate and says that it is a property of the fields on the surface and not proved. Focused read, W2: the page no longer says "argued for generic molecules", which gives an argument that no page gives. |
| 28 | The regional value of the full action gains the volume integral of the Maxwell density | HO "The boundary in four settings" (L_chem, dyadic) | |
| 29 | Planned Lean statement: with E^2 - B^2 positive on a regular surface except on a set of zero area, every continuous normal displacement of one sign that is not identically zero changes the full regional action at first order, first for star-shaped regions | HO "Is the action stationary under variations of the J0 surface?" (to prove (a)) | Codex C-F5: the planned statement says that some displacement changes the action; after the correction of `HANDOFF.md` it reads "every continuous normal displacement of one sign that is not identically zero changes the full regional action at first order", with the remark that a displacement that changes sign can have zero first variation. |
| 30 | Free boundary: with the fields carried along, n T = 0 (no energy or momentum crosses the surface); with free field values, n p = 0 and a vanishing Lagrangian density; no count of equations | HO (same section, as corrected in commit `98b0b3d`); planned (b) | The reading that the condition says no energy or momentum crosses the surface is a direct reading of the equation, not in HO. Codex C-F3: the page now states the variation class (fields carried along: T n = 0; boundary values of the fields varied independently: the natural condition of the fields and the vanishing of the Lagrangian density) and calls the count of equations a count and not a proof. After the correction of `HANDOFF.md` (the count withdrawn) the page states the conditions for the two classes of variations and no count. |
| 31 | The selector must state six things, including that its basins cover space | reg. section S; the selector page | |
| 32 | Standing of each named Lean statement | ann. `headline:` lines of `dev-1.11.0`; `lean/approvals.json` | By script. |

### Standing of the named Lean statements

The rule for 1.11.0 (the coordinator's message of 2026-12-11, after the maintainer deferred the remaining Lean approvals to a point
release after 1.11.0): the site calls a statement "proved in Lean" only if it is one of the 17 recorded in `lean/approvals.json`
(headlines 1 to 15, 17 and 18). Headline 16 (`Determination.basin_meets_hypotheses`), headlines 19 to 64 and every surface-law,
rigidity and chemical-geometric-algebra statement are not recorded, and the page says "Lean checks the proof" of them. Before that
message the page called all 22 statements it names "proved in Lean", on the decisions of 2026-12-11 that the coordinator had relayed (headlines 15 to 18
approved, "approve all" for headlines 19 to 64; `dev-1.11.0` carries them as `headline: N` lines in `lean/annotations.txt`, commit
`7ed5266`, and, for headlines 15, 17 and 18, in `lean/approvals.json`, commit `c3be690`). The page was changed to the rule; see "Change
to the rule of 1.11.0" below. At the last check (2026-12-11 23:26, commit `58350b4`) `lean/approvals.json` on `dev-1.11.0` still had its
17 entries. This branch does not contain those commits, so the standing below comes from `dev-1.11.0`, and the Lean records copied into
the review packages are those of `dev-1.11.0`.
A later commit of `dev-1.11.0` (`f94391b`, 2026-12-11 22:57) corrects annotation blocks of other modules and leaves the blocks of
headlines 1 to 64 byte for byte unchanged, so the standing below is unchanged by it. A later commit (`de5dc9e`, 2026-12-11 23:36)
merges the `assumes:` and `not:` lines of 29 headlines that lacked them and corrects some plain words. Of the statements the page names
it changes `Open.dirac_continuity`, `Open.dirac_charge_balance_region`, `Open.dirac_charge_balance_translating_box`, five of the six
`DiracStress` statements (not `total_force_box`), `BasinInt.hasDerivAt_integral_image_flow`, `BasinInt.hasDerivAt_translating_basin`,
`Bridge.lagrangian_zero_of_diracAt`, `Determination.divg_linearField` and `Determination.hasDerivAt_add_const_iff`. The author compared
the sentences of the page with the new lines. The hypotheses stated for the stress statements are at least as strong as those of each
(for the energy and momentum balances the page also assumes the Dirac multiplication table, which they do not need). One sentence
changed: the corrected plain words of `hasDerivAt_add_const_iff` say that the statement is about a real function of one parameter and
that its reading as the action of a fixed region needs a region of finite volume and an integrable density, so the page now says that
(read in round C below).

Of the 22 statements the page names, four are recorded in `lean/approvals.json` and the page calls them proved in Lean:
`Open.dirac_charge_balance_box` (1), `Action.regional_action_derivative_of_vanishing` (2),
`OpenAtom.Line.net_flux_does_not_select` (7) and `Determination.exists_const_regional_value` (18). For the other 18 the page says
"Lean checks the proof", and the table of part 7 reads "Lean checks the proof; the statement is not yet approved":
`Bridge.lagrangian_zero_of_diracAt` (19), `Determination.netFlux_zero_not_unique` (20),
`Determination.pointwise_flux_zero_boundary_peak` (21), `Determination.regional_value_zero_of_vanishing` (23),
`Open.dirac_continuity` (24), `BasinInt.hasDerivAt_integral_image_flow` (26), `BasinInt.hasDerivAt_translating_basin` (27),
`Determination.divg_linearField` (34), `Determination.hasDerivAt_add_const_iff` (35), the six `DiracStress` statements
`angular_balance_canonical` (37), `closed_conservation` (38), `energy_balance` (39), `momentum_balance_canonical` (40),
`spin_balance` (41) and `total_force_box` (42), `Open.dirac_charge_balance_region` (43),
`Open.dirac_charge_balance_translating_box` (44) and `Open.dirac_regional_lagrangian_zero` (45). The page no longer uses the
labels Candidate or Supporting, and the second table of part 7 lists the claims Lean does not check.

### Change to the rule of 1.11.0

After the second Codex round, and before the final read, the page was changed to the rule above (the coordinator's instruction of
2026-12-11). The readers of the earlier rounds saw the earlier wording, in which all 22 statements were called proved in Lean. The
changes:

- Six sentences that said "proved in Lean" of an unrecorded statement now say that Lean checks the proof: the six `DiracStress`
  statements (part 1), the transport theorem and the translating basin (part 1), the one-dimensional models of the periodic density
  (part 2), the sentence that opens part 3 ("Two statements that Lean checks"), and the symmetrized Lagrangian (part 3). The
  sentences on the four recorded statements keep "proved in Lean" (the free standing wave, the constant on a fixed region, the
  derivative of the regional action).
- The introduction to part 7 says that a statement is called proved in Lean only when the maintainer has approved its wording and the
  approval is recorded, names the four recorded statements, and says that for the others Lean checks the proof and the statement is
  not yet approved. The first table reads accordingly.
- The sentence in the paragraph on related pages now says "what Lean checks about them and what is not proved" of the selector page.


1. Fairness of part 2 toward Bader: each step against the cited pages, and the sentence "The idea was right, and the
   route to the boundary was not".
2. Claim 26, the derivation of "stationary only where E^2 - B^2 vanishes almost everywhere" (for displacements that depend on
   time as well as position), and claim 30, the conditions of the free boundary for each class of variations, which the page labels
   derived.
3. Claim 20: the one-sided form of the Dirac Lagrangian.
4. Claim 2: whether the Noether paragraph overstates what the Lean statements establish.
5. Claim 14: the phrase "none is an interatomic surface" and the gross-flux reading.
6. The consistency of part 4 with `research-dirac-surfaces`, where one chosen form of the action does give a zero-flux
   condition for J0.
7. Gaussian units against the atomic units of the rest of the page. In the library's convention (`qtaimMaxwellFaradayStress44`:
   F = E + c I B, B in atomic units, density <F^2>_0/8 pi) the density is (E^2 - c^2 B^2)/8 pi; the page's (E^2 - B^2)/8 pi is
   the form with B in Gaussian units. The Lean statements of `DiracStress` use the Gaussian form with c explicit
   (`lean/QtaimProofs/DiracMaxwell.lean`: the energy density (E^2 + B^2)/8 pi, the momentum density E x B/(4 pi c), the
   electric field -grad phi - (1/c) dA/dt). Is the sentence "On solutions the Maxwell Lagrangian density is (E^2 - B^2)/8 pi in
   Gaussian units, in which E and B have the same dimensions" correct, and is the clause that follows it, on the units of the Lean statements, correct and clear?
8. Claim 24: whether the sentence on unbounded regions is accurate and sufficient, and whether the matter action is
   "stationary under variations of the J0 surface" is stated within what the Lean statement and the pointwise argument
   each support.
9. Part 1, the bullet "Momentum, energy, spin and angular momentum" (rewritten after round 3, and read by no reviewer). Compare each clause
   with the Lean statements of the six names (`DiracStressMatter.lean`, `DiracStressSpin.lean`, `DiracStressCoupled.lean` in the
   package) and their annotation blocks: the hypotheses (a classical Dirac field of charge -1 in given potentials, Hermitian
   matrices with the Dirac multiplication table, the regularity, the equation near the point), the right-hand sides (the work
   of the electric field on the electrons; the Lorentz force density; the moment of that force; the antisymmetric part of the
   canonical momentum flux), what `total_force_box` says (a rectangular box at rest, matter and field together, the force on the
   external sources, the flux of the symmetrized matter flux less the Maxwell stress) and what `closed_conservation` says
   (a local statement at a point where the external sources vanish). Does the bullet claim more than the six statements, or
   omit a hypothesis?
10. The attribution of the vanishing of the first-order Dirac Lagrangian to Cioslowski and Karwowski (2001), with the account
    marked second-hand from the abstract of Zapata-Escobar and Maldonado (2025) (claim 21). The author did not see that abstract;
    the attribution was relayed. Does the sentence stay within what `research-dirac-surfaces` records of that paper?

## Not checked

The Lean build was not re-run. Bader (1990), Srebrenik and Bader (1975), Bader, Nguyen-Dang and Tal (1981),
Cioslowski and Karwowski (2001) and Schwinger (1951) were not read; the reference lines copy those of `bo-spine`, the commentary page and the glossary. The Cioslowski and Karwowski chapter is cited as the prior-art research settled it (relayed by the coordinator, 2026-12-11) and is marked `[record]`; the author read neither the chapter nor the abstract of Zapata-Escobar and Maldonado (2025), whose DOI is that of `research-heavy-hydride-surfaces`. No reference was looked up on the network.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access

- **Reviewer and tool:** the Wolfram AI: `LLMSynthesize` through Wolfram AI Access with model gpt-5-mini, under Wolfram Language
  15.0.1 (for Linux x86 (64-bit), July 2, 2026). Rounds 1 and 2 ran `build/review-packages/wlai/pagereview.wl` under the
  seat guard; round 3 went through the review server of the same directory. It reads the inlined text of one package and nothing
  else: it cannot run commands, open links, build the site, run Lean or read the cited works.
- **What it was given:** the prompt; the page as HTML (inline figure collapsed to its label) and as text with formulas written out in plain text; this record; and the sources the prompt names, cut to fit the limit of 420000 bytes: Lean files with the proofs removed and with only the theorems the page names, an excerpt of `lean/annotations.txt` (the blocks of the declarations the page names and the module blocks), `lean/approvals.json`, the register of postulates, the proof standard, the note of the maintainer's decisions of 2026-12-11, `AGENTS.md`, `STATE.md`, an excerpt of `HANDOFF.md` Part 11 and the text of the pages the prompt names. The maintainer's name, user name, e-mail address, host names and home directories were replaced by generic words in every file sent. The reviewer also had this record; the prompt told it to write its own findings first and its comparison with the record second. The Lean records it saw are the copies of this branch; they predate the approvals of 2026-12-11, which the prompt and the note state.
- **Rounds:** 3. Round 1 gave three blocking findings, all judged wrong or partly right (below); the page was changed for two of
  them, and round 2 gave PASS. Round 2 gave six non-blocking findings; the page was changed for two of them, and round 3, on the
  changed page, gave PASS again. A first submission of round 3 failed with a service error (HTTP 500) and was submitted
  again. The prompt of rounds 2 and 3 gained a note on how to read the Lean flags (a "candidate: yes" flag does not contradict an
  approval; the copies of the Lean records lag the maintainer's decisions), after round 1 misread them.
- **Final verdict:** PASS, with no blocking finding, in round 3, on the page with SHA-256
  `490632f27ae962f24c993e78b2b29c82f186e1013c0a7c54e160b4941ae3758c`. The page was changed afterwards, at the coordinator's
  instruction (see "Changes after round 3"); the page then had SHA-256 `653fb31623d2051cf48aafdadcb2e92302399e897155bff71c2e5ae6f767f228`.
  The second read (below) read the page after that change and after the proof-status changes of 2026-12-11.

SHA-256 of the files the reviewer read. The page was read as the HTML with the inline figure collapsed to a label and as the text
of the preview's text edition; the committed page is the file whose SHA-256 is in the column "Committed page".

| Round | Route | Run (elapsed) | Committed page | Page, HTML as read | Page, text as read | Record as read |
|---|---|---|---|---|---|---|
| 1 | new seat guard, `pagereview.wl` | 2026-12-11T20:25:08 (76 s) | `41d7bf556813140374758d567b9e1ea249ae19167228a016af82ca9b67b42cd8` | `f2bfe5d2443479a0cd6b0f72e672b74ca300ae1a69a285550dd653394bc52fde` | `66dd08c77f7bd0e3bdb018a8af0ee3c7e039c052058bf12ee8ac5802b7cfd24d` | `158a6756fe46dc8e53e6ee206260ba4dada3acaa4d5e5917df535bdaf5b80db0` |
| 2 | new seat guard, `pagereview.wl` | 2026-12-11T20:38:40 (79 s) | `c3dc98f15ef1ea83c458100e317ff0df9efaaecd7321fba551b389a98c5bddf6` | `a6a8c2a079095c90dfb8915b609f42fc9956492852f42b785491053b622f8c88` | `4e9ec19b62bc3d112d72a03cb6bbaebafa9837699465180bc57124be8de1457b` | `203740b4e1d7736de694d33db686697e47894539caef128540d6ab1af7eac9c6` |
| 3 | review server | 2026-12-11T20:53:46 (80 s) | `490632f27ae962f24c993e78b2b29c82f186e1013c0a7c54e160b4941ae3758c` | `e057856d97d226bd8523b70883d594a3f96791e47dc4471edd28fc3af4359df7` | `9481f93e4c253d25cf22810b42bf2d5d30a217b7327d0326a099833446a8f3bf` | `eb039f5c54987dda3bc6bb64c7cebed0386917b1079f6d2a07b57731bdc3a48c` |

Findings and what was done with each.

| # | Round | Severity (reviewer) | Finding (the reviewer's words, shortened) | Disposition | Reason |
|---|---|---|---|---|---|
| R1-F1 | 1 | Blocking | `Action.regional_action_derivative_of_vanishing` is called proved in Lean although the annotations say "candidate: yes" and the package copies disagree | Rejected | "candidate: yes" marks a statement put forward for approval; the approval is in `approvals.json` (approved 2026-12-05). Nothing in the page contradicts a source. |
| R1-F2 | 1 | Blocking | The same for `Determination.exists_const_regional_value` | Rejected | Approved by the maintainer on 2026-12-11 (the note in the package, which the prompt told the reviewer to apply). The copy of `approvals.json` predates that day, and contrary to the reviewer's statement it does not contain the entry. The lag is known and stated in this record. |
| R1-F3 | 1 | Blocking | The table lists the namespace `DiracStress` with no annotation block | Applied in part | The premise is wrong: each module has a module block and each declaration has its own block. The concern is right that a namespace is a loose citation. The page now names six statements, each with an annotation block (`momentum_balance_canonical`, `energy_balance`, `spin_balance` (a candidate), `angular_balance_canonical`, `total_force_box`, `closed_conservation`), and the table has a row for each. |
| R1-F4 | 1 | Non-blocking | "The matter action is stationary when any surface is varied" is stated without its hypotheses | Applied in part | The sentence now begins "With the fields held at a solution". It is the pointwise argument, not the Lean statement, whose hypotheses follow in the paragraph; the reviewer's replacement would have narrowed it to the Lean statement. |
| R1-F5 | 1 | Non-blocking | Annotate each cited Lean item with the `not:` caveats of its annotation | Rejected | Each bullet states its hypotheses; the next paragraph states the main exclusion; the second table of part 7 lists what Lean does not check. Copying the annotation lines beside every citation would duplicate part 7. |
| R2-F1 | 2 | Non-blocking | The matter-action sentence still lacks the compact-set hypothesis | Rejected | The reviewer's quotation leaves out the opening words "With the fields held at a solution", which the page has had since the edit after round 1. The sentence is the pointwise argument; the Lean hypotheses and the unbounded-region caveat follow in the same paragraph. |
| R2-F2 | 2 | Non-blocking | The Maxwell density is in Gaussian units while the page uses atomic units | Rejected | The sentence names its units: it says "in Gaussian units". The question stays in the points for the Gemini recheck (point 7). |
| R2-F3 | 2 | Non-blocking | The count "three or four equations" is terse | Rejected | It is the count of `HANDOFF.md` Part 11, and the page says the argument is argued and not proved in Lean. The reviewer found no error. |
| R2-F4 | 2 | Non-blocking | The Cioslowski and Karwowski attribution should state its second-hand provenance | Applied in part | The reference now carries the tag "secondhand", as on the commentary page. The sentence "pointed out" is unchanged: it is how the commentary page and the glossary state it. Superseded after round 3: see "Changes after round 3". |
| R2-F5 | 2 | Non-blocking | The compact-set qualifier appears after the unqualified claim | Rejected | A repeat of R2-F1. |
| R2-F6 | 2 | Non-blocking | The Cioslowski and Karwowski reference has no page numbers | Applied | "pp. 101-112" added, as three research pages that cite the chapter give it ("secondhand" or "record" there). Those pages name the publisher as Kluwer Academic / Plenum, New York; the reference line keeps "Kluwer, Dordrecht", copied from the commentary page; one other research page gives only "p. 101". Not verified by the author. Superseded after round 3: see "Changes after round 3". |
| R3-F1 | 3 | Non-blocking | "The Dirac matter density vanishes at every point of a solution, so the shape derivative is zero" omits the Lean hypotheses | Rejected | A repeat of R2-F1: the sentence is the pointwise argument. |
| R3-F2 | 3 | Non-blocking | Gaussian units | Rejected | A repeat of R2-F2. |
| R3-F3 | 3 | Non-blocking | "A surface can then be stationary only where E^2 - B^2 vanishes ..." omits that it is derived here and not proved in Lean | Rejected | The next sentences of the page already say it is derived here and is not proved in Lean, as the reviewer notes. |
| R3-F4 | 3 | Non-blocking | "... so it selects none" should repeat the compact-set hypothesis | Rejected | The next two sentences give it. Moving the caveat before the conclusion was considered and not done, so that the final page is the page read in round 3. |
| R3-F5 | 3 | Non-blocking | The sentence on Cioslowski and Karwowski should say that it follows a secondary report | Rejected | The reference list now carries the tag; see R2-F4. Superseded after round 3: the sentence now says that the account is second-hand (see "Changes after round 3"). |

**What it could not check:**

- Lean: it read statements with the proofs removed and an excerpt of the annotations; it did not run Lean, did not see the live
  approvals, and did not see the whole of `annotations.txt`.
- The Lean statements of the six `DiracStress` names the page cites: the `DiracStress` Lean files were not in the package, so it read
  only their annotation blocks (rounds 2 and 3; in round 1 the page named only the namespace). The file `lean-statements.txt` has
  the same SHA-256 in all three rounds.
- The lithium hydride figure and the numbers of the pages it cites: it saw the figure collapsed to a label, and could not
  recompute the curve.
- The cited works (Bader 1990, Srebrenik and Bader 1975, Bader, Nguyen-Dang and Tal 1981, Schwinger 1951, Cioslowski and
  Karwowski 2001): it compared the page only with the pages in the package.
- How the page renders (the table, the figure) and the page's HTML as a document.

**Changes after round 3** (not read by the Wolfram AI). The coordinator gave the settled citation of the Cioslowski and Karwowski
chapter on 2026-12-11, from the prior-art research: J. Cioslowski and J. Karwowski, Quantum-Mechanical Theory of Atoms in
Molecules: A Relativistic Formulation, in Fundamentals of Molecular Similarity (Springer US, 2001), pp. 101-112, DOI
10.1007/978-1-4757-3273-3_7, to be marked `[record]` because the chapter text was not read, with the second-hand account of its
result taken from the abstract of A. D. Zapata-Escobar and A. F. Maldonado, J. Chem. Phys. 163, 024310 (2025). The page now has the
chapter under that citation with the tag `[record]` (replacing the line of round 2 with its tag "secondhand", its Kluwer
imprint and its editors), has Zapata-Escobar and Maldonado as a new reference with the tag `[abstract]` (the initials are those
of `LIBRARY_LIST.md`, the DOI that of `research-heavy-hydride-surfaces`), and says in part 3, in a new sentence, that the account
is second-hand, from that abstract, and that the chapter was not read. The change touches the references and one sentence. The
page then had SHA-256 `653fb31623d2051cf48aafdadcb2e92302399e897155bff71c2e5ae6f767f228`.

**Other reviewers:** none is pending. At the maintainer's decision of 2026-12-11 no review waits for Gemini or Codex. The Wolfram
AI is a weaker reviewer than the one first planned for this page, and its verdicts are the reviews of this record. The second read
(below) read the page after the change above.

## Second read (2026-12-11): Wolfram AI, gpt-5-mini

- **Why:** as for the selector page: the standing of the Lean statements changed on 2026-12-11 (all 22 statements the page names
  are approved headline statements), and the coordinator asked for a read of the final text with the Gemini review prompt
  prepared for this page, including the Lean statements of the six `DiracStress` names, which no reviewer had seen, and the
  question of units. The text of 653fb316 (the Cioslowski and Karwowski citation) had not been read either.
- **Reviewer and tool:** the Wolfram AI as above, through the review server.
- **What it was given:** round A: the Gemini prompt in the flat layout, with the new standing and two added checks (the six
  `DiracStress` statements clause by clause, and the units); 21 files, all inlined (408,169 bytes): the page as HTML and as text,
  this record as it stood before this section, the Lean statements with the proofs removed (now including `DiracStressMatter.lean`,
  `DiracStressSpin.lean`, `DiracStressCoupled.lean` and `DiracMaxwell.lean`), the annotation excerpt, the approvals, the proof
  standard and the note, all from `dev-1.11.0`, an excerpt of the library's Wolfram routine that builds the Faraday multivector
  (`qtaimMaxwellFaradayStress44`), the register, `AGENTS.md`, `STATE.md`, an excerpt of `HANDOFF.md` Part 11 and the text of the
  pages the prompt names. Round B: a focused read of the three paragraphs that changed after round A, as Before and After, with the
  Lean statements and annotation blocks they cite (10 files). Personal identifiers were replaced by generic words in every file
  sent.
- **Rounds:** 2. A first submission of round A failed with a service error (HTTP 500) and was submitted again. Round A gave PASS
  with four non-blocking findings. After round A the author compared the rewritten bullet on the six `DiracStress` statements and
  the sentence on transport with the Lean signatures and added hypotheses the reviewer had not asked for (the electric and
  magnetic fields differentiable and the Maxwell equations holding at the point, for `closed_conservation`; the Maxwell sources
  unrestricted, for `total_force_box`; the hypotheses of the two transport statements), and one of its findings led to a clause on
  units. Round B read these three paragraphs and gave CHANGES REQUIRED on one finding it called blocking, which was a misreading
  (below); two other changes were made after round B, and no further round was run.
- **Verdict:** round A, PASS, no blocking finding, on the page with SHA-256
  `b3a276b7858198ccb97c2116b5311a3f477116989b62629e879fe9bcd8e45ba9` (commit `ba63916`). Round B, CHANGES REQUIRED, one blocking
  finding judged wrong, applied in part. No blocking finding stands. Round A reported nothing about the hypotheses of the six
  `DiracStress` statements, so its PASS is not evidence that the bullet is right; round B checked the bullet, and the paragraph on
  transport, against the Lean statements and found no fault, but it checked three paragraphs only.

SHA-256 of the files the reviewer read:

| Round | Route | Run (elapsed) | Committed page | Page, HTML as read | Page, text as read | Record or change list as read | Prompt as read |
|---|---|---|---|---|---|---|---|
| A | review server (second submission) | 2026-12-11T22:20:27 (76 s) | `b3a276b7858198ccb97c2116b5311a3f477116989b62629e879fe9bcd8e45ba9` | `6782b93a8bcbd412ae01f4f57c18a7ab9e0b4d8535cb2a32234a20514d37f0fb` | `161b56449535cc6e4fbcfbcb0d82c690ee12c9f0b14dce7060d84cdb2c38854c` | `512d4a3de5ec7d179e7f1abadc1fcc5ba5a385552d6a8879fd1bda385be67f63` (record) | `9022124797882f5dc498c933318564f1bde67f260f6168ebc8b44b06f6a56283` |
| B | review server | 2026-12-11T22:25:31 (85 s) | not committed at the time | not given | `847df6057a88d96a20fb681bbac5ce794039861427af5b105ba620f3fc5be324` | `49236baeff95f35b1d9b5fd3154be3131692938e7dbee655b83fd4996b4a3c10` (change list) | `6d45b8de0b43b31ac04e51a6d7c83716cd2c5f6b6adf2eefde5c0e63011f0c06` |

| # | Round | Severity (reviewer) | Finding (the reviewer's words, shortened) | Disposition | Reason |
|---|---|---|---|---|---|
| A-F1 | A | Non-blocking | "On solutions the Maxwell density is (E^2 - B^2)/8 pi in Gaussian units" is correct as the Gaussian form but ambiguous beside the library's F = E + c I B with B in atomic units, where the density reads (E^2 - c^2 B^2)/8 pi | Applied in part | The sentence is right, and the reviewer says so; the Lean header of `DiracMaxwell.lean` ("Gaussian units, as used with atomic units elsewhere in this library") shows that the units of the Lean statements are the Gaussian form. The page now adds "in which E and B have the same dimensions. These are the units of the Lean statements of part 1 that involve the fields: atomic units, with the magnetic field in the Gaussian convention and the speed of light c written out." The reviewer's replacement, which carries the library's own variables, was not used: the library's convention is an implementation detail that the page does not need. Point 7 is answered. |
| A-F2 | A | Non-blocking | Expand "All six statements are proved in Lean. None derives its balance from an action, and none makes the symmetrized tensor preferred" to point to the annotation caveats | Rejected | The reviewer finds the clauses correct and supported. They are the `not:` lines of the annotations (`total_force_box`: "derivation from an action", "that the symmetrized tensor is preferred") and the header of `DiracStressMatter.lean` ("The tensor used is chosen, not derived"). The replacement says no more and writes "formalised". |
| A-F3 | A | Non-blocking | "three or four equations" is unclear | Rejected | A repeat of R2-F3. It is the count of `HANDOFF.md` Part 11, and the page says that the argument is not proved in Lean. The distinction the reviewer proposes (timelike against spacelike normals) is not in the sources. |
| A-F4 | A | Non-blocking | The Cioslowski and Karwowski sentence should say that it follows the abstract and that the chapter was not consulted | Rejected | The page says so: "The account here is second-hand, from the abstract of Zapata-Escobar and Maldonado (2025), and the chapter was not read." The reviewer could not check the bibliographic details, which came from the prior-art research (relayed) and are marked `[record]` and `[abstract]`. |
| B-F1 | B | Blocking | The Maxwell energy density is (E^2 + B^2)/8 pi, not (E^2 - B^2)/8 pi | Rejected; the wording improved | A misreading: the page speaks of the density of the action, the Lagrangian density, which in Gaussian units is (E^2 - B^2)/8 pi; (E^2 + B^2)/8 pi is the energy density (`DiracMaxwell.lean`), a different quantity. But the word "density" alone invited the misreading, and the page now says "the Maxwell Lagrangian density". |
| B-F2 | B | Non-blocking | The first sentence of the bullet packs the hypotheses of several statements | Rejected | It gives the hypotheses common to the four local statements (`spin_balance` needs less, which the record notes); the box statement and `closed_conservation` have their own sentences. The reviewer found no hypothesis missing. |
| B-F3 | B | Non-blocking | Use the name Tame for the field of the transport statement | Rejected | The page spells out the three conditions. The word "tame" is introduced on the selector page, not on this one. |
| B-F4 | B | Non-blocking | The clause on units is stylistically loose | Rejected | The clause says the same as the header of `DiracMaxwell.lean` that the reviewer quotes; its replacement drops the statement that the magnetic field is in the Gaussian convention. |

Two changes followed round B: the word "Lagrangian" (B-F1 above), and "with Hermitian matrices alpha_k and beta" in the charge bullet,
the same omission as the selector page's continuity sentence (round B of the selector page).

**What it could not check:** Lean (statements with the proofs removed, annotation blocks, no build; `approvals.json` without the
entries for headlines 19 to 64); the lithium hydride figure and its numbers; the cited works and the DOI of the 2025 paper; the
rendering of the page.

## Full review (2026-12-11): Codex gpt-6-astra ultra

- **Reviewer and tool:** Codex, model gpt-6-astra, reasoning effort ultra, `codex exec` in a read-only sandbox (no writes, no network),
  started through `build/review-packages/codex_submit.sh` in a scratch copy of the files. It could read the copy and run read-only
  commands, and it was told not to run the Wolfram kernel; it could not run Lean. Run 2026-12-11T22:32:47 to 22:42:11 (9 min 24 s),
  exit code 0; its final message (34,531 bytes) is the report.
- **What it was given:** the full-review prompt (the Gemini prompt of this page, with an added independent re-derivation of the mathematics, an audit of
  every citation and a word-by-word comparison of every sentence that names a Lean statement with its statement and annotation
  block); the page as HTML with the figure collapsed, as the full HTML and as text; this record as it stood before the
  second-read sections, which the prompt told it to open only after its own pass; the Lean files of the repository with the
  records of `dev-1.11.0` (`annotations.txt`, `approvals.json`, `axioms.txt`, the proof standard 1.5) and the note of the
  decisions of 2026-12-11; the register, `AGENTS.md`, `STATE.md`, `HANDOFF.md` Part 11, and the pages and records the prompt
  names. It had none of the Wolfram AI reviews. Personal identifiers were replaced by generic words in every file sent. For the action page the copy also held the Lean files of the six `DiracStress`
  statements and of `DiracMaxwell.lean`, the library header, an excerpt of the library's Maxwell routine and the source of the figure:
  176 files, 4.4 MB.
- **Verdict:** CHANGES REQUIRED: thirteen findings it called blocking and four it called non-blocking. It also gave a ledger of
  independent re-derivations of all 22 named Lean statements (their exact hypotheses and conclusions), of the other mathematical and
  physical claims of the page, of the figure's formula, and an audit of the references. It found the six `DiracStress` statements,
  the charge statements and the transport statements correct as to sign, source and scope of the balances, and asked for the premises
  listed below to be stated.
- **Page as read:** SHA-256 of the full HTML `ba62155c50da8cd8c5bad70f07dbc1b70dcff6829291f26a102bcb3c99a75331`, of the text
  `cc91ab82d5b292b46aed3818769e916560e27d829a3348efb3a7ae83c15afcb6`; of this record as read
  `8d72dfca6036af88af071408ff2fb12ba371f9c0bddb325dff26f53131def220`; of the prompt
  `ffbbd2752eaa4077b2a012da28b70fccddf596bd4686ab40ca9f419e5ae2c1a2`; of the report
  `d4c765f20ccb264214156671a20d3e46856c170a17835223600fa94018af974d`.

The "page now says" cells of this table describe the page after the first round. Where the second round (below), the corrected `HANDOFF.md` or a later change altered a sentence, the second round and the page itself supersede the wording of those cells.

| # | Severity (reviewer) | Finding (the reviewer's words, shortened) | Disposition | Reason |
|---|---|---|---|---|
| C-F1 | Blocking | "The Laplacian form differs from it by the divergence -1/4 laplacian rho" has the wrong sign | Applied | Right. With rho = \|psi\|^2, laplacian rho = 2\|grad psi\|^2 + 2 psi laplacian psi, so the Laplacian form is the gradient form plus 1/4 laplacian rho; `qa-q021-boundary-laws` part 4 gives the same family (lambda = -1 vanishes on solutions). The page now says "the gradient form plus the divergence 1/4 laplacian rho". |
| C-F2 | Blocking | The shape derivative of a spatial region is called an action derivative without the time integral | Applied | Right: the regional Lagrangian changes by the surface integral of the density times delta n, and the action over a time interval by its time integral. Part 4 now says so, and that for a boundary that does not change in time the statements about the regional action hold per unit time for the regional Lagrangian. The later "regional value of the full action" became "regional Lagrangian". |
| C-F3 | Blocking | The natural condition T n = 0 and the nonexistence conclusion are not established; they depend on the allowed variations | Applied in part | Derived by the author and found as the reviewer says: with the fields carried along the first variation is minus the boundary integral of n T V, which gives T n = 0; with the boundary values of the fields varied independently the conditions are the natural condition of the fields and the vanishing of the Lagrangian density (for any nonzero normal, null or not, since the normal displacement is arbitrary). Part 5 now states the variation class and the second case, calls the equation count "a count and not a proof", and says no result about atomic surfaces is claimed. The reviewer's replacement (no overdetermination result established) was not used as written, because the page already said "argued, not proved" and the planned statement is the maintainer's; the table row says it is a count. |
| C-F4 | Blocking | Positivity of E^2 - B^2 almost everywhere in volume does not exclude a stationary surface | Applied | Right, and the reviewer's example is correct (E = (\|x\|^2 - R^2) x with B = 0 is curl free and its Lagrangian vanishes on the sphere of radius R). The page now states the hypothesis on the surface, says the J0 surface is expected to satisfy it because the set where E^2 = B^2 is exceptional, and that this is not shown; part 6 and the table follow. |
| C-F5 | Blocking | "No variation of the surface leaves the action stationary" has the wrong quantifier | Applied | Right: non-stationarity means that some variation has a nonzero first variation. The planned statement now says so. |
| C-F6 | Blocking | The Maxwell density need not be nonzero on solutions | Applied | "Unlike the Dirac matter density, it need not vanish on solutions." Part 3 says "need not vanish" too. |
| C-F7 | Blocking | The regional-action theorem needs continuous real potentials, and its regions converge in the volume of the symmetric difference | Applied | The page now says "the real potentials continuous", "a compact set of spacetime points", "symmetric difference", "in natural units", and that for a change of the region alone the derivative is zero. The record's claim 24 said the page stated the continuous potentials; it did not, and the row is corrected. |
| C-F8 | Blocking | The on-shell integral statements omit their explicit Dirac assumptions | Applied | Hermitian alpha_k and beta with beta^2 = 1, real potentials and differentiability for `Bridge.lagrangian_zero_of_diracAt`; the condition on the matrices and real potential, charge and mass for `Open.dirac_regional_lagrangian_zero`. |
| C-F9 | Blocking | The transport theorem's global and time-independent scope is not explicit | Applied | The page now says "a field on all of space, independent of time", theta and its derivative along the field integrable over space, and for the translating basin a gradient of rho once continuously differentiable on all of space. |
| C-F10 | Blocking | The premise c nonzero, and real potentials, of the six stress statements is not stated | Applied | "Given real potentials, with a nonzero speed of light c." |
| C-F11 | Blocking | The Lean proposition `netFlux_zero_not_unique` states two flux equalities, not the basin interpretation | Applied | The page now says that Lean proves zero net flux for two intervals and that the identification of the first with the closure of a basin and of the second as containing no maximum is elementary and not part of the Lean statement. |
| C-F12 | Blocking | A fixed-region value theorem is cited for a shape derivative | Applied | The sentence now separates the classical change of the shape derivative by c times the integral of delta n from what Lean proves (any regional value on a fixed region). |
| C-F13 | Blocking | A regular boundary alone does not suffice for the balance formula | Applied | The sentence now asks for a region that changes regularly enough, the divergence theorem, and integrable and differentiable density and current. |
| C-F14 | Non-blocking | The spin source is Pi_ij - Pi_ji, twice the conventional antisymmetric part | Applied | The page now writes Pi_ij - Pi_ji. |
| C-F15 | Non-blocking | The total momentum of `total_force_box` is the symmetrized one | Applied | "The total symmetrized momentum." |
| C-F16 | Non-blocking | The library's magnetic input is B/c | Applied | One sentence: the library's routine takes b = B/c and returns (E^2 - c^2 b^2)/8 pi. The reviewer verified it; the Wolfram AI had asked for the same and the author had not used it then. |
| C-F17 | Non-blocking | "The partition is the right one" and "The idea was right, and the route to the boundary was not" are less precise than the surrounding argument | Applied in part | "The partition stands", "stands as well", "The step from the action to the boundary does not follow." The reviewer's replacement paragraph was not used. |

Part 2 of the report (disagreements with the record) was acted on as follows: claim 24 is corrected (the page did not state the
continuous potentials); claims 12, 13, 23 to 30 and 5, 7, 19 carry a note of the correction; the Maxwell paragraph of the record
now reads "Lagrangian density". The reviewer's remark that the earlier PASS of the Wolfram AI does not establish the page's
correctness is right: that review had not seen the Lean statements of the six `DiracStress` names and did not report these points.

**Changes after the Codex review** (not read by Codex; the Wolfram AI read the text that followed, see "Focused read of the final text"): the seventeen findings applied or applied in part changed parts 1
to 6 of the page as listed above and the second table of part 7. The references were audited by the reviewer: Schwinger (1951) and
Bader (1990) confirmed from its knowledge; the others consistent with the research pages only. It could not verify the chapter
title, imprint, pages and DOI of the Cioslowski and Karwowski reference (relayed from the prior-art research and tagged
`[record]`), nor the abstract of Zapata-Escobar and Maldonado (2025) and the middle initial in "A. D." (taken from
`LIBRARY_LIST.md`); no replacement was proposed and none was made.

**What it could not check:** a fresh Lean build or approval-hash reproduction, the primary cited texts and the 2025 abstract, the
lithium hydride calculation and the exact plotting transformation, a molecular calculation of the sign of E^2 - B^2 on candidate
surfaces, and the runtime behavior of the library.

**Second round** (a confirmation read of the changed page, the last round). Codex read the page after the first round's changes, with
the same package and a preface asking it to review the whole page again before opening this record. Run 2026-12-11T22:56:49 to
23:05:38 (8 min 49 s), exit code 0; the report has 29,344 bytes (SHA-256
`13b9f2549de70f2d5ee995194b28e722bd0ea097280eea02b15d23ab567fb487`). SHA-256 of the full HTML as read
`a0aa1f2d4ffd7c9257dd46fce3113628dc27f282044d84d566a890423fdf3a46`, of the text
`fce76e5f65cd825577ee92029e41711de2cbf3a441c3765f8fd68558b5db4f60`, of this record as read
`a2672cb4faff36d13832df98e8ed1acae09bb3369b56ddba364a3343a8ec1556`, of the prompt
`eae4b15ec0f96ba05b927075c6d98937f536afcd4d7ce88d7236cf6a450b1af1`. Verdict: CHANGES REQUIRED, three findings it called blocking, all
about the classical argument around the Lean statements. It found that all 22 named statements, and the paraphrases of their
hypotheses, hold (the six `DiracStress` statements, the charge and transport statements, the two Lagrangian statements and the
regional-action derivative, each with its hypotheses and conclusion re-derived), that the Gaussian formulas and the library
conversion `b = B/c` are right, and that the corrections of the first round were made correctly, with the exception of the time
integral. The author applied all three and started no third round.

| # | Finding (the reviewer's words, shortened) | Disposition | Reason |
|---|---|---|---|
| C2-F1 | A time-independent boundary does not justify removing the time integral | Applied | Right: the on-solution density may depend on time. The reviewer's standing wave (E = E0 cos(kz) cos(ckt), B = E0 sin(kz) sin(ckt)) has a Lagrangian density E0^2/(16 pi) (cos 2kz + cos 2ckt), whose time integral over a period vanishes on the plane cos 2kz = 0 although its instantaneous value does not. The page now says that in a stationary state the factor is the length of the interval, that otherwise the time integral is kept, and that stationarity of a surface "for displacements that depend on time as well as position" needs the density to vanish almost everywhere on it. |
| C2-F2 | Pointwise zero flux is sufficient for the variational condition only when imposed on every trial density | Applied | The reviewer's example (psi_lambda = 1 + lambda x^2 on [0, 1]) is right, and `bg-calculus-of-variations` part 5 says "imposed on each trial density". The page now says "imposed on the region of every trial function". |
| C2-F3 | Near-staticity does not give E^2 > B^2 almost everywhere in volume | Applied | Right: where E vanishes and B does not, B^2 exceeds E^2 on an open set (the reviewer's static example E = kappa (x, y, -2z), B = b e_z). The page no longer calls it an estimate. It says that whether E^2 exceeds B^2 at almost every point of a molecule's J0 surface is a property of the fields, argued for generic molecules and not proved (the phrase "argued for generic molecules" was removed afterwards, W2 of the focused read), which is how the corrected `HANDOFF.md` of `dev-1.11.0` (commit `98b0b3d`) states it. |

After the first round the coordinator reported that `HANDOFF.md` Part 11 was corrected on `dev-1.11.0` for the four statements found wrong
(the regional Lagrangian, the hypothesis on the surface, one-signed displacements, and the free-boundary conditions by class of
variation, with the equation count withdrawn). The page now agrees: part 5 gives the conditions for the two classes of variations,
states no count and no overdetermination, and the planned statement of part 4 reads "every continuous normal displacement of one sign
that is not identically zero changes the full regional action at first order", with the remark that a displacement that changes sign
can have zero first variation.

**After the second round** the changes of C2-F1 to C2-F3 and of the corrected `HANDOFF.md` were made. Codex has not read them, because
its quota ended; the Wolfram AI (gpt-5.4) read them in the focused read below.

## Focused read of the final text (2026-12-11): Wolfram AI, gpt-5.4

- **Why:** the text changed after the second Codex round (eight findings of the selector page, three of the action page, and the
  corrected Part 11 of `HANDOFF.md` on `dev-1.11.0`) had not been read. The coordinator reported that the Codex quota was exhausted
  (runs exit with code 75, "try again at Dec 18th, 2026 10:23 PM", that is, until 2026-12-18 22:23), so a third Codex round could not
  run, and applied the maintainer's standing instruction that no review waits: a focused read of the changed text by the Wolfram AI took
  its place. Three later messages of the coordinator shaped the reads. The model for every Wolfram AI review became gpt-5.4 (with one
  resubmission with gpt-5-mini on a rate-limit or model error), and the package may carry no person's name, no e-mail address, no path
  under the home directory and no copy of `lean/approvals.json`. The proof-status rule of 1.11.0 followed (see "Standing of the named
  Lean statements" and "Change to the rule of 1.11.0"); round B read the page after that change.
- **Reviewer and tool:** the Wolfram AI, `LLMSynthesize` through Wolfram AI Access, review server, one flat package per read. Round A
  was first submitted with gpt-5-mini (at 23:17, before the instruction to use gpt-5.4; the review server finished the run at
  23:21:38 although the waiting script had been stopped), and the same package, rebuilt with the stricter removal of paths and
  names, was submitted with gpt-5.4 (round A, below). Round B was submitted with gpt-5.4 only. No run failed, so nothing was resubmitted
  with gpt-5-mini after an error. Each answer is short (14 s to 26 s); none ran Lean, the build or a script.
- **What it was given:** round A: the prompt; the 9 changed blocks of the page since the second Codex round (Before and After); the
  final text of the page; the passage of the development notes on the free boundary (`HANDOFF.md` Part 11, as corrected on
  `dev-1.11.0`, commit `98b0b3d`); the pages on the calculus of variations and on the boundary laws; the writing rules (`AGENTS.md`):
  7 files, 118,395 bytes. Round B: the prompt; the 27 changed blocks since round A (Before and After); the final text of the page; the
  passage of the notes; the list of the 17 recorded statements by name and headline number (without the approvals file); the writing
  rules: 6 files, 75,858 bytes.
- **Round A, gpt-5-mini (before the change of model):** PASS, five non-blocking suggestions. SHA-256 of the output
  `8868dd99d9e7784c5e74f660610d2444a4c86c45271a8bc05e7d24c504fc9a3c`; of the text of the page as read
  `1d1192b969cfad6a6ee6a202516a51edaaab9471dd57207fedea1c5eb22025aa`, of the changes
  `fb08fa543311b98f35871d46de73725567f29715f6d51e7927b4d7b5baf2a7f8`, of the prompt
  `d5e704ccd8e1d7736d5965c03d78fbe14efe62e8e9b49123e0ee121caf401504`.
- **Round A, gpt-5.4:** run 23:25:44 (16 s), CHANGES REQUIRED, one blocking finding and one non-blocking. SHA-256 of the output
  `1af5c4828d9cb0e7a8da332a977e00d072f270a9d54ba495c465ea0d3986e4fb`; the same inputs as the gpt-5-mini read. It did not answer the
  numbered checks of the prompt.
- **Round B, gpt-5.4:** run 23:35:54 (26 s), PASS, no finding, with an answer to each of the six checks (the proof-status rule over
  the whole page and the first table of part 7, the status changes against the mathematical claims, the sentences on electric
  dominance, the sentence on free field values, the second table, contradictions). SHA-256 of the output
  `e91723120749c7fe8abf091da9c6839f26108e3a6b993ab94cd72e1cea63e9bb`; of the text of the page as read (the final page)
  `40e32d95417bdecdc5dd8f1d1f3b363b4ed267992349c23e069f128740ed8611`, of the changes
  `483ee3ec4f52764e2f1d6adb26a8ceeb90ce44f47f39be3b551e5264bedc8b1b`, of the prompt
  `add67bf3ba0a91bc390d918c8d011b13a64d9423cf490f0deb9c88ea31cd199f`, of the passage of the notes
  `b6b26e680805b8ef0ead8fff66561f1b2d4d7d6d147e58f5340df5d7a7c0bc26`, of the list of recorded statements
  `3b37cf120e7f4011697b3f353f837fac07d4b0372c2b77e127c5834b4926514a`. The page of this record has the SHA-256 at the head of the
  record; round B read its text edition except for one sentence group (the constant added to a Lagrangian density), which was
  reworded afterwards and read in round C.
- **Round C, gpt-5.4:** run 23:43:12 (6 s), PASS, no finding, with an answer to each of four checks (the sentence against the plain words,
  the assumptions and the "not" line of `Determination.hasDerivAt_add_const_iff`; the derivation of the reading as the action of a fixed
  region; the proof-status rule; consistency with the rest of the paragraph). The text of the paragraph is the only change since round B.
  SHA-256 of the output `618576430531e394bb7316332602ef2222634f7614ae2e75911abb80dde52773`; of the text of the page as read (the final
  page) `d6853a49151949e5fad413673d630d23b7b6d8132a2225fb7fd5ccd85627802f`, of the change
  `02d37828e81f7cdc037edc039232ef8a167204d9c316c8adfafb1e82ddefd805`, of the prompt
  `c1c5ea3d20b45f4d77e8aa9d3723d20f66884c05641c4d15ece131dc90d420be`, of the annotation excerpt
  `0e0ba365c3302be7779662c0518d666d51372c9955a09c43a9e268ee71eabd0c`.

| # | Round, model | Finding (the reviewer's words, shortened) | Disposition | Reason |
|---|---|---|---|---|
| W1 | A, gpt-5.4, blocking | The sentence on free values of the fields, "the natural condition of each field, n_mu p^mu = 0 ...", states a condition for each field and so for the Dirac field, whose consequence (psi = 0 on the surface) the notes mark as unreviewed | Rejected | The sentence states the natural condition of the first variation for a class of variations, which is textbook and needs no consequence for any field; the page states no consequence for the Dirac field, and says that the conditions are derived and not proved in Lean. In round B the same reviewer, asked whether the sentence is inexact in a way that matters, found it acceptable as a high-level statement of the first variation for that class and asked for no change. |
| W2 | A, gpt-5.4, non-blocking | "It is argued for generic molecules and is not proved" points to an argument that no inlined file gives | Applied | Right, and the same as the point of the gpt-5-mini read (W3 below). The page now says "It is not proved, and this page gives no argument that it holds", and the second table says that the claim for the J0 surface of a molecule "is not proved, and this page gives no argument that it is". The phrase "argued for generic molecules" is that of `HANDOFF.md` Part 11, which still has it; it is for the coordinator to align. |
| W3 | A, gpt-5-mini, non-blocking | F2: the same point as W2 | Applied | See W2. |
| W4 | A, gpt-5-mini, non-blocking | F1: the two clauses of the sentence on the stationary state restate one point | Rejected | They state two different things: the case of a boundary that does not move and a density that does not depend on time, and the case in which the displacement depends on time. |
| W5 | A, gpt-5-mini, non-blocking | F3: state that the fields are fixed and that the density and the displacement are integrable in the planned statement | Rejected | The fields are held at a solution as part 4 says; regularity and integrability belong to the Lean statement, which does not exist yet. |
| W6 | A, gpt-5-mini, non-blocking | F4: say that the natural condition is one scalar condition for each field | Rejected | A matter of presentation; the statement is for each field, as written. |
| W7 | A, gpt-5-mini, non-blocking | F5: cross-refer to the unreviewed note on the Dirac spinor | Rejected | A site page may not refer to the development notes, and the unreviewed consequence is not on the page. |

**After the focused reads** the author changed the standing of the 18 statements that are not recorded from "Lean checks the proof; the
statement is not yet recorded as approved" to "...is not yet approved" in the table of part 7 and its introduction (the first wording
could be read to say that an approval exists and is not entered), and no reviewer has read that change. The changed page has the SHA-256
at the head of this record.

## Findings and resolution

The Wolfram AI full review, the second read, the Codex review and the focused read of the final text (2026-12-11), and what was done with each finding, are in the sections above and below.

## Verdict

Wolfram AI, 2026-12-11: the full review gave PASS in round 3, with no blocking finding, on the page with SHA-256
`490632f27ae962f24c993e78b2b29c82f186e1013c0a7c54e160b4941ae3758c`. The second read gave PASS in round A on the page with SHA-256
`b3a276b7858198ccb97c2116b5311a3f477116989b62629e879fe9bcd8e45ba9`, and a focused round B found one point it called blocking, which
was a misreading; the wording was made clearer. No blocking finding stands. The page of this record (SHA-256 above) differs from the
page read in round B of the second read by the changes made since, which the later sections of this record list. Codex gpt-6-astra ultra, 2026-12-11: CHANGES REQUIRED on the page with SHA-256
`ba62155c50da8cd8c5bad70f07dbc1b70dcff6829291f26a102bcb3c99a75331` (thirteen blocking findings, four non-blocking), all applied or
applied in part. A second round on the changed page gave CHANGES REQUIRED with three more blocking findings, all applied. A third Codex round could
not run (quota, until 2026-12-18 22:23). The Wolfram AI with gpt-5.4, 2026-12-11, read the changes made after the second Codex round
(round A, text SHA-256 `1d1192b969cfad6a6ee6a202516a51edaaab9471dd57207fedea1c5eb22025aa`): CHANGES REQUIRED, one blocking finding
(the sentence on free field values), which was not an error and was rejected, and one non-blocking finding (the phrase "argued for
generic molecules"), applied; a gpt-5-mini read of the same changes, made before the change of model, gave PASS with five
non-blocking suggestions, one applied. Round B, on the final page after the change to the proof-status rule of 1.11.0 (text SHA-256
`40e32d95417bdecdc5dd8f1d1f3b363b4ed267992349c23e069f128740ed8611`), gave PASS with no finding. One sentence group (the constant added
to a Lagrangian density) was reworded afterwards, to follow the corrected annotation block of `Determination.hasDerivAt_add_const_iff`
on `dev-1.11.0`; round C read it with the final page (text SHA-256 `d6853a49151949e5fad413673d630d23b7b6d8132a2225fb7fd5ccd85627802f`)
and gave PASS with no finding.

Overall: Codex gave CHANGES REQUIRED twice and its findings were applied; Codex has not read the final text. The Wolfram AI read the
final text and gave PASS. That is weaker evidence than a Codex pass: the Wolfram AI passes of earlier texts preceded errors that Codex
then found, and the reads of the final text were short and did not run Lean, the build or the scripts. The page is not a passed page.

## Cross-page sweep (2026-12-12), item 5: what the action accepts, and on what the condition on E² and B² is made

- **The statement every page must fit** (HANDOFF Part 11, "Is the action stationary under variations of the J0 surface?", as corrected on dev): the action fixes the fields and gives balance laws for every region, the J0 basins included; asked to choose the region, the matter action accepts every surface, and the full action accepts no surface on which E² > B² on the surface itself, except on a set of zero area. The hypothesis is on the surface, not on the volume, because a surface has zero volume; the claim is that some continuous normal displacement of one sign changes the action at first order, not that every displacement does.
- **Changed in the page(s):** the closing sentence of part 6 of `action-balance` ("What follows"), which is step 2 of the site's message as the page states it, said that the full action accepts no surface on which "E² exceeds B² almost everywhere", which a reader can take as almost everywhere in the volume. It now reads "the matter action accepts every surface, and the full action accepts no surface on which E² exceeds B² at almost every point of the surface". The same words replace "almost everywhere" in the status row of the table of part 7 of `action-balance` ("Standing of the statements") ("A surface on which E² exceeds B² at almost every point of the surface is not stationary under the full action") and in the bullet "The full action" of part 6 of `selector` ("What is not proved"), which cites the action page. Section 4 of `action-balance` already said "at almost every point of it" and is unchanged. No number, equation or reference changed.
- **Read in full and left as they are** (each makes the matter statement for the first-order density only, and states the condition for the full action on the surface itself: everywhere on it, or except on a set of zero area, or on a candidate surface throughout the time interval): `qa-q041-higher-variations`, `qa-q071-q088-moving-zero-flux`, `qa-q021-boundary-laws`, `qa-q020-what-is-new`, `qa-coverage-lchem`, `lchem` (item 2 of the four steps), `research-lchem-subsystem-horizons` (the paragraph on the regional action in section 3), `research-dirac-surfaces` (the end of section 2: a closed surface at some point of which the Maxwell density does not vanish is not stationary under every normal displacement, which is true for localized displacements; the statement above adds that, where E² > B² on the surface, a displacement of one sign already changes the action), `bo-spine` (step 2: "Nothing in the action selects a region", said of the clamped-nucleus action, which has no Maxwell term), `essay-simplest-first`, `essay-outside-lchem`, `commentary-cioslowski-dirac`, `research-spacetime-basin-balances`. The sentence "A criterion that every surface satisfies, or that none does, chooses nothing" on three pages is a remark about criteria and does not state what the full action does. `qa-zero-flux` says that whether the full action selects a region "is not settled here"; that is weaker than the statement above and not wrong, and is left to the owner.
- **Proof status:** the matter half uses the approved headline `Action.regional_action_derivative_of_vanishing`; the full-action half is derived in the project's notes and is not proved in Lean. Both pages say so; neither sentence changed.
- **Review:** these edits are read by a focused pass (the section "Focused read of the sweep commits (2026-12-12)" below). The status in `site.json` is not changed.

## Cross-page sweep (2026-12-12), item 11: the proof-status rule (67 approved statements)

- **The rule applied:** "proved in Lean" is used of exactly the 67 theorems recorded in `lean/approvals.json` (headlines 1 to 64 and the three statements of the surface law), and "Lean checks the proof" of every other Lean statement. The 22 Lean names this page cites (all in the first table of part 7) were compared one by one with the 67; every one is among them. The page therefore has no statement left at "Lean checks the proof".
- **Changed in the page:**
  - The page's description (`<meta name="description">`): "two results checked in Lean" now reads "two results proved in Lean". The two results are those of part 3 (`Determination.exists_const_regional_value`, and the Dirac Lagrangian that vanishes on solutions: `Bridge.lagrangian_zero_of_diracAt`, `Open.dirac_regional_lagrangian_zero`, `Determination.regional_value_zero_of_vanishing`); all are among the 67.
  - Part 1, before the list of balance laws: "Lean checks part of this." now reads "Part of this is proved in Lean." The statements that follow are `Open.dirac_continuity`, `Open.dirac_charge_balance_region`, `Open.dirac_charge_balance_box`, `Open.dirac_charge_balance_translating_box` and the six `DiracStress.*` statements; all ten are among the 67.
  - Part 1, end of the list: "Lean checks the proofs of all six statements." now reads "All six statements are proved in Lean." The six are `DiracStress.energy_balance`, `momentum_balance_canonical`, `angular_balance_canonical`, `spin_balance`, `total_force_box` and `closed_conservation`; each is among the 67.
  - Part 1, the transport theorem at time zero: "Lean checks the proof (BasinInt.hasDerivAt_integral_image_flow)" now reads "it is proved in Lean (...)"; "Lean checks the proof of this as well (BasinInt.hasDerivAt_translating_basin)" now reads "This is proved in Lean as well (...)". Both names are among the 67.
  - Part 2, the one-dimensional models: the lead-in "Lean checks the proof that many regions have zero net flux, in a one-dimensional model." now reads "In a one-dimensional model many regions have zero net flux." and the status moved to the sentences that carry the names: "it is proved in Lean that the net flux of ρ′ is zero through each of two intervals (`Determination.netFlux_zero_not_unique`)" and "It is also proved in Lean that an interval can have zero flux at both ends and still hold a maximum on its boundary (`Determination.pointwise_flux_zero_boundary_peak`)". Both names are among the 67. The sentence on the free standing wave (`OpenAtom.Line.net_flux_does_not_select`, among the 67) already said "it is proved in Lean" and is unchanged. The remark that "that they are is elementary and is not part of the Lean statement" is unchanged.
  - Part 3, first sentence: "Two statements that Lean checks show ..." now reads "Two statements proved in Lean show ...". The statements of the part (`Determination.divg_linearField`, `hasDerivAt_add_const_iff`, `exists_const_regional_value`, `Bridge.lagrangian_zero_of_diracAt`, `Open.dirac_regional_lagrangian_zero`, `Determination.regional_value_zero_of_vanishing`) are all among the 67.
  - Part 3, the Lagrangian that vanishes on solutions: "Lean checks the proof for the symmetrized form." now reads "This is proved in Lean for the symmetrized form." The pointwise statement behind the sentence is `QtaimProofs.diracLagrangian_eq_zero_of_dirac` (the Dirac equation at a point makes the symmetrized first-order Lagrangian vanish; `Dirac.lean`), from which `Bridge.lagrangian_zero_of_diracAt` (the next sentence) is derived; both are among the 67.
  - Part 7: "Four statements in the first table are approved: [four names]. For every other statement in the first table, Lean checks the proof and the statement is not yet approved." now reads "All 22 statements in the first table are approved." (the first table lists exactly 22 statements and all are among the 67, so the list is the table). The definition of "approved" and the sentence that this page calls such a statement proved in Lean are unchanged.
  - Part 7, the first table, column "Standing": the 18 cells "Lean checks the proof; the statement is not yet approved" and the 4 cells "Approved headline statement" now all read "Proved in Lean" (each of the 22 names is among the 67; a column that mixed the two readings would keep a distinction that no longer exists).
- **Not changed:** the sentences that say what Lean does not check or what is not proved ("Lean does not check the flux form of the balance on a curved or deforming region", the two "is not proved in Lean" sentences of parts 4 and 5, the second table of part 7 with its "A proof in Lean is planned"); "Lean states a version that also varies the fields" and "the Lean statement needs the regions to lie in a compact set" (descriptions, no status word); "This is proved in Lean" for `Determination.exists_const_regional_value` (part 3) and `Action.regional_action_derivative_of_vanishing` (part 4), and "What Lean proves, for a fixed region, is that a suitable constant ..." (part 4): the statements are among the 67 and the wording already agrees with the rule; "what Lean checks about them" (part 6): a generic pointer to the selector page, not a status claim about a statement. No sentence of the page now says "Lean checks the proof" of a named statement, because no named statement is outside the 67. The sentences edited earlier today (the one-sign statement "at almost every point of the surface", in part 6, in the second table of part 7 and in part 4) were not touched; their counts in the page are unchanged.
- **Review:** these edits are read by a focused pass (the section "Focused read of the sweep commits (2026-12-12)" below). The status in `site.json` is not changed.

## Focused read of the sweep commits (2026-12-12)

- **Reader:** Wolfram AI, gpt-5.4 through Wolfram AI Access (LLMSynthesize, review server, Wolfram Language 15.0.1), 2026-12-12; one package for each group of sweeps. Packages and reports: `build/review-packages/sweep-2026-12-12/` (git-ignored; folders `round1` to `round4`, `reports`). No package carried a personal name, an e-mail address, a home path, the approvals file or `STATE.md` (scan: 0 hits). Codex was not called (quota until 2026-12-18 22:23).
- **Scope:** the change of each sweep in its context (word-level difference of the page text), the passages of the whole site on the same subject (coverage lists), and the rule the change must meet. This is not a full read of the page: the earlier reads in this record stand for the text that these changes did not touch. A round counts as read only for the text of its package.
- **Commits read:** b552079 (sweep 5); 5005a99 (sweep 11: the proof-status rule).
- **Rounds and findings:**
  - **Package P3 (sweep 5), three rounds (runs 01:10, 01:20 and 01:24).** In each round the reader found the passages of this page that state the full action's verdict ("the full action accepts no surface on which E² exceeds B² at almost every point of the surface", the table row, and the sentence of section 6) aligned with the project's statement (on the surface itself, except on a set of zero area; some displacement changes the action, not every one), and listed no finding on this page. The package's findings concerned the Dirac surfaces page and the hub (see their records).
  - **Package P6 (sweep 11: the proof-status rule of 1.11.0, 67 approved statements), one round (run 02:21): CHANGES REQUIRED, two blocking findings, both on the selector page, and four advisories.** The reader found every new "proved in Lean" on the changed pages to be a statement among the 67 (names only, from `lean/approvals.json`), every statement not among them left at "Lean checks the proof", no window of the whole site (audit of all pages) in which a statement among the 67 is still called supporting or not approved or one outside them is called proved, the counts and lists consistent (22 approved statements in the first table of the action page and in the selector page's list, 14 others on the selector page; 14 statements in the table of the Lean page), and no changed sentence stronger than the plain words, assumptions and limits of its statement. No finding on this page.
- **Final state:** no blocking finding is open on the text that these commits changed, apart from the follow-up wording after the proof-status read where it is named above, which was not read again. The status in `site.json` follows the table that the maintainer accepted (`reviews/site-merge-2026-12-12.md`).
- **sha256 of the page after the last commit read:** `b725afd851d24dd8c66626ce54a88f636b4ef2fb13ad935f61efd3048119ac8d`.
- **sha256 of the prompt of each round:** P3: `a6fe35e34836f7ca8e9c7399f7d3363962d487a59e711b051543c3facba8cc33`, `78810e7a5fb8875bec9096e1e9eb4b528c47e63a905b8d10d0426c26e13ad557`, `fa80373d1644bf7a29fc277dffcd789c001761bb54fa4b6fcc298a233f3cb7c0`; P6: `6440ba0ac4ba310e0a6b4ebc5cb57c34bc7534f6ca1bf7a0ede7ad1a454708a0`.
- **Could not check:** The reader could not run code, open links or read files that the package did not inline. The reader could not open `wolfram/InterrogateHorizonsLChem.wls`, Lean files or other repository files that the package did not inline. The reader could not run Lean, the site builder or the audit scripts, and could not open files that the package did not inline (the page sources, `lean/approvals.json`, `lean/annotations.txt`, `lean/axioms.txt`); it recounted the selector table from the changes and the preparers' tables, not from the page.

## Full review (2026-12-12): Wolfram AI gpt-5.4

- **Reader and text:** Wolfram AI, gpt-5.4 (review server), 2026-12-12; readable text sha256 `ac58054a81a000ad55881f710468906d7246a178e4beffa2b5ae3608d7e90537`; page source sha256 `b725afd851d24dd8c66626ce54a88f636b4ef2fb13ad935f61efd3048119ac8d`. The package held the page text, the glossary text, the Lean statements (the approved names, the words of the 67 headlines, the proof standard, `SelectorDetermination.lean`), the register of postulates and the rules; no data files, no source excerpts, no earlier review.
- **Verdict as returned:** CHANGES REQUIRED (3 numbered findings, 2 marked blocking; the second is written "No finding"). **Re-derived:** the moving-boundary balance law with the sign of the outward normal speed; K − G = −¼∫∇²ρ in atomic units; the Laplacian form differs from the gradient form by ¼∇²ρ; the one-dimensional examples (ρ = 2 + cos x, zero net flux on both intervals); the constant on a fixed region; the shape-derivative statements for the matter and Maxwell densities in Gaussian units. **Numbers:** the one-dimensional numbers check; "Li at z = 0 and H at z = 3.015 bohr" and "the curve crosses zero at three heights" could not be traced (no data files). **Citations:** all 22 names of the first table are approved, so "proved in Lean" is allowed; Schwinger 1951, Srebrenik and Bader 1975, Bader, Nguyen-Dang and Tal 1981 and Bader 1990 look correct; the second-hand and record tags are consistent with the rules; Cioslowski and Karwowski 2001 and Zapata-Escobar and Maldonado 2025 could not be checked. **Not checked:** figures and all figure-derived and computed numbers, links, the contents of books and papers, repository files, any run-time fact.
- **Findings and dispositions:** 1. [blocking] Part 6: "its basins cover space" is stronger than S3 of the register. Applied: the reader's words, "cover space without overlap up to a set of measure zero". 2. [no finding] "All 22 statements in the first table are approved": the reader wrote "No finding"; nothing changed. 3. [blocking] Part 4, "The full action": "A region on which this integrand is positive and integrable therefore has a positive regional value ..." lacks its hypothesis. Applied in the page's own words, not the reader's longer replacement: "On solutions, where the matter part vanishes, ... a positive regional value of the full Lagrangian ..." (the clause repeats a hypothesis that the paragraph already states).
- **Focused read** (gpt-5.4, readable text sha256 `877ae2e1ad73b7b82f24f9150ede72271c5cec9969f4ab1fa341be43e0289585`; page source sha256 `356316e133cfe622512bdbab1a1752cf22bf7fb09399c0f8a21da29218067391`): PASS. Items 1 and 2 correct (item 1 matches S3 word for word; item 2 holds under "Let the fields be held at a solution" and "the matter part still vanishes"); no finding.
- **Status:** passed (the last read of the current text has no blocking finding). Edits: 2. Numbers: the guard finds no numeric token of the visible text removed or added, the page is well-formed XML, and the page has no "!", no backtick and no British spelling (the guard's flag on "neighbors" is the American spelling).
