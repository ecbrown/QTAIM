# Review record: `action-balance` ("The action and its balance laws")

- **Status:** Wolfram AI full review done on 2026-12-11 (3 rounds, final verdict PASS with no blocking finding, on the page before
  one change of the references and one sentence; see "Full review" below). A second read of the final text, after the
  proof-status changes of 2026-12-11, is in progress. At the maintainer's decision of 2026-12-11 no review waits for Gemini
  or Codex. The author's own checks are not a review.
- **Page:** `site/articles/action-balance.html` (`slug: action-balance`)
- **Page SHA-256:** `b3a276b7858198ccb97c2116b5311a3f477116989b62629e879fe9bcd8e45ba9`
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
| 4 | Charge: continuity, compact region, box at rest, translating box; J0 and j defined | ann. `Open.dirac_continuity`, `dirac_charge_balance_region`, `dirac_charge_balance_box`, `dirac_charge_balance_translating_box`, `Open.density`, `Open.current` | Continuity needs differentiability; the region and box statements need once continuous differentiability. The page says each. The box statement is headline 1; `dirac_continuity`, `dirac_charge_balance_region` and `dirac_charge_balance_translating_box` are approved headlines 24, 43 and 44 (2026-12-11). |
| 5 | Balances of energy, momentum, orbital plus spin angular momentum and spin for one classical (c-number) Dirac field of charge -1 in given potentials (canonical tensor); coupled to Maxwell's equations with prescribed external sources: the total momentum of electrons and field in a rectangular box at rest, and local conservation of the total symmetrized momentum and total energy where the external sources vanish | Lean statements (`DiracStressMatter.lean`, `DiracStressSpin.lean`, `DiracStressCoupled.lean`) and annotation blocks of `DiracStress.energy_balance` (39), `momentum_balance_canonical` (40), `angular_balance_canonical` (37), `spin_balance` (41), `total_force_box` (42), `closed_conservation` (38), and the module blocks | All six are approved headlines (2026-12-11). Hypotheses on the page: Hermitian alpha_k and beta that obey the Dirac multiplication table; for the local statements the spinor twice continuously differentiable, the potentials differentiable and the equation near the point (`spin_balance` needs only differentiability and the equation at the point, a weaker hypothesis); for `total_force_box` spinor and potentials twice continuously differentiable, the equation near every point of the box and Maxwell's equations with the electron and external sources. The last sentence of the bullet echoes the `not:` lines (no derivation from an action; the symmetrized tensor is not preferred). The earlier sentence that the coupled field obeys local balances of momentum, energy, spin and angular momentum was replaced: for the coupled field only `closed_conservation` is a local statement, and `total_force_box` is the box form. Boxes at rest, flat space, classical Maxwell fields. |
| 6 | Flux form on curved or deforming regions not checked | ann. modules `OpenRegion` (not) and `BasinIntReynolds` (not) | |
| 7 | Transport for regions carried by a flow; rigidly translating basin | ann. `BasinInt.hasDerivAt_integral_image_flow`, `hasDerivAt_translating_basin` | Approved headlines 26 and 27 (2026-12-11). |
| 8 | The library reports L(Ω), the closure residual, an equilibrium virial estimate | `include/QTAIM.h` (`L`, `closure_residual`, `E_virial`); glossary, closure and atomic Lagrangian; `AGENTS.md` "Honest output" | |
| 9 | Bader's use: open system, Schwinger's principle on a region, regional theorems | `bo-spine` parts 1 and 2; `bg-calculus-of-variations` part 5; glossary, principle of stationary action | The citations are those of `bo-spine` (tagged record there); none re-read. |
| 10 | Extending Schwinger's principle to a region is a postulate | reg. B5; `qa-q021-boundary-laws` part 4 | |
| 11 | L(Ω) = K - G = -(1/4) integral of grad rho . n; the variation; net flux; "zero net flux is the further condition" | `bg-calculus-of-variations` parts 3 to 5; `qa-zero-flux` part 4 (rescaling variation gives -(eps/4) times the net flux, equal to eps L); `qa-q021-boundary-laws` part 4 | The requirement is on the variation of the net flux; zero net flux gives K = G. |
| 12 | Three reasons; the Laplacian form; three choices make the atom | HO "The boundary in four settings" (Bader boundary, dyadic); reg. E1; `qa-q021-boundary-laws` part 4 | |
| 13 | One-dimensional models: periodic density; free standing wave | ann. `netFlux_zero_not_unique`, `pointwise_flux_zero_boundary_peak`, `OpenAtom.Line.net_flux_does_not_select` | Approved headlines 20, 21 and 7. The page omits the constants of the models and says they are one-dimensional. |
| 14 | Lithium hydride: three planes of zero net flux; caption | `bg-calculus-of-variations` part 6 and `reviews/bg-calculus-of-variations.md` (net-zero heights reproduce) | The page gives no height. "Flux through each is zero in total and not at individual points": the source's gross-flux column and sentence. |
| 15 | What the use of the action gets right; the route that does not select | HO "What the variational derivation of the atom gets right, and what the action cannot do" | |
| 16 | L(Ω) is well defined and a diagnostic; near zero is necessary, not sufficient | HO "Is integrating the Lagrangian density to obtain L(Omega) a problem?"; the figure | |
| 17 | A constant is a divergence; no field variation changes; regional value any t | ann. `divg_linearField`, `hasDerivAt_add_const_iff`, `exists_const_regional_value` | All three are approved headlines (34, 35 and 18; 2026-12-11) and the page calls them proved in Lean. |
| 18 | Limits: finite positive volume; moving regions changed by c times the change of volume; coordinate-dependent divergence | ann. `exists_const_regional_value`, not | |
| 19 | The symmetrized first-order Dirac Lagrangian vanishes on solutions; every region inside has value zero | ann. `Bridge.lagrangian_zero_of_diracAt`, `Open.dirac_regional_lagrangian_zero`, `regional_value_zero_of_vanishing` | Approved headlines 19, 45 and 23 (2026-12-11). Lean is for the symmetrized form. |
| 20 | The one-sided form vanishes at once; the forms differ by a divergence that vanishes by continuity | HO "The boundary in four settings" | Classical, not in Lean. |
| 21 | Cioslowski and Karwowski pointed out the vanishing; the account here is second-hand, from the abstract of Zapata-Escobar and Maldonado (2025); the chapter was not read | `commentary-cioslowski-dirac`; `research-dirac-surfaces` part 11 ("original not read here"); the coordinator's message of 2026-12-11, which gives the settled chapter citation and names the abstract as the source of the account | The chapter citation (title, Springer US 2001, pp. 101-112, DOI 10.1007/978-1-4757-3273-3_7) is marked `[record]` and the paper of Zapata-Escobar and Maldonado `[abstract]`. The author did not see that abstract; the attribution is the coordinator's, from the prior-art research. |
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

The maintainer's decisions of 2026-12-11, relayed by the coordinator: headlines 15 to 18 approved ("approve the four, surface
law waits") and the 46 statements the site cites approved as headlines 19 to 64 ("approve all"). `dev-1.11.0` records them in
`lean/annotations.txt` as `headline: N` lines (commit `7ed5266`) and, for headlines 15, 17 and 18, in `lean/approvals.json`
(commit `c3be690`). The entries of `lean/approvals.json` for headlines 19 to 64 were being recorded when this record was
written. This branch does not contain those commits, so the standing below comes from `dev-1.11.0` and the relayed decisions,
and the Lean records copied into the review package are those of `dev-1.11.0`.

Every one of the 22 statements the page names is an approved headline statement, and the page calls each proved in Lean:
`Open.dirac_charge_balance_box` (1), `Action.regional_action_derivative_of_vanishing` (2),
`OpenAtom.Line.net_flux_does_not_select` (7), `Determination.exists_const_regional_value` (18), `Bridge.lagrangian_zero_of_diracAt` (19),
`Determination.netFlux_zero_not_unique` (20), `Determination.pointwise_flux_zero_boundary_peak` (21),
`Determination.regional_value_zero_of_vanishing` (23), `Open.dirac_continuity` (24),
`BasinInt.hasDerivAt_integral_image_flow` (26), `BasinInt.hasDerivAt_translating_basin` (27),
`Determination.divg_linearField` (34), `Determination.hasDerivAt_add_const_iff` (35), the six `DiracStress` statements
`angular_balance_canonical` (37), `closed_conservation` (38), `energy_balance` (39), `momentum_balance_canonical` (40),
`spin_balance` (41) and `total_force_box` (42), `Open.dirac_charge_balance_region` (43),
`Open.dirac_charge_balance_translating_box` (44) and `Open.dirac_regional_lagrangian_zero` (45). The page no longer uses the
labels Candidate or Supporting, and the second table of part 7 lists the claims Lean does not check.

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
7. Gaussian units against the atomic units of the rest of the page. In the library's convention (`qtaimMaxwellFaradayStress44`:
   F = E + c I B, B in atomic units, density <F^2>_0/8 pi) the density is (E^2 - c^2 B^2)/8 pi; the page's (E^2 - B^2)/8 pi is
   the form with B in Gaussian units. The Lean statements of `DiracStress` use the Gaussian form with c explicit
   (`lean/QtaimProofs/DiracMaxwell.lean`: the energy density (E^2 + B^2)/8 pi, the momentum density E x B/(4 pi c), the
   electric field -grad phi - (1/c) dA/dt). Is the sentence "On solutions the Maxwell density is (E^2 - B^2)/8 pi in Gaussian
   units" correct as written, and is it clear that it is the Gaussian form?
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
  instruction (see "Changes after round 3"); the page of this record has SHA-256 `653fb31623d2051cf48aafdadcb2e92302399e897155bff71c2e5ae6f767f228`, and the Wolfram AI has not read it.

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
page of this record has SHA-256 `653fb31623d2051cf48aafdadcb2e92302399e897155bff71c2e5ae6f767f228`.

**Gemini recheck:** after 2026-12-12 20:48 CST. The page is new, and the Wolfram AI is a weaker reviewer than the one planned
for this page; its verdict does not replace the Gemini review. The Gemini review reads the page after the change above.

## Findings and resolution

The Wolfram AI review of 2026-12-11 and what was done with each finding are in the section above. The Gemini recheck may add findings.

## Verdict

Wolfram AI, 2026-12-11: PASS, no blocking finding, in round 3, on the page with SHA-256
`490632f27ae962f24c993e78b2b29c82f186e1013c0a7c54e160b4941ae3758c`. The page of this record (SHA-256 above) differs from it by the
change after round 3 and has not been read by the Wolfram AI. Gemini recheck pending: after 2026-12-12 20:48 CST.
