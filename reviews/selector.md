# Review record: `selector` ("The selector and the atoms")

- **Status:** Wolfram AI full review done on 2026-12-11 (2 rounds, final verdict PASS with no blocking finding; see "Full
  review" below). A second read of the final text (2 rounds, PASS and a focused check) was done after the proof-status changes of
  2026-12-11 (see "Second read"). At the maintainer's decision of 2026-12-11 no review waits for Gemini or Codex. A full Codex
  review (gpt-6-astra, ultra, read-only) was done on 2026-12-11 (CHANGES REQUIRED; twenty-one findings applied or applied in part, one
  rejected; a second round of eight more findings, seven applied and one in part; see "Full review (2026-12-11): Codex gpt-6-astra ultra"). A third Codex
  round could not run, because the Codex quota ended (until 2026-12-18 22:23, as the coordinator reported); a focused read of the
  changed text by the Wolfram AI with gpt-5.4 took its place (round A CHANGES REQUIRED, one blocking finding, applied; round B on the
  final text PASS, no finding; see "Focused read of the final text"). Codex has not read the final text.
  The author's own checks are not a review.
- **Page:** `site/articles/selector.html` (`slug: selector`)
- **Page SHA-256:** `9e56d3d71cb0c269ab0814c75151eecf72e1dd4c5d3ab72b340ff29f6777b0bc`
- **Author:** an AI agent (Claude), 2026-12-11, branch `worktree-agent-a867caa2c346111bc`, from `dev-1.11.0` at `d21cc82`.
- **Registration:** the page is not in `site.json` yet. The entry (section `atoms`, status `in-review`) is in
  `drafts/site-structure.md`, part 6. The status is set at merge.
- **Review package:** prepared, with the prompt and the symbolic check of part 4 (the coordinator holds its path).

## What the page claims

The page states the rule that atoms are the basins of a selector field's gradient flow; Bader's atoms as the
nonrelativistic case, with the lithium dimer; the selector postulate (the electron number density J0 in the rest frame
of the nuclei) as a postulate motivated by J0's role as the Maxwell source; how the first three candidate fields (J0, the
modulus of the four-current, the scalar density) are three readings of one spinor in the spacetime algebra, with what the
algebra clarifies and what it leaves unchanged (part 4, added at the maintainer's request of 2026-12-11); what Lean
checks about the rule (the determination theorem, its non-vacuity and the chain for J0; five of the statements are recorded
as approved and only those are called proved in Lean); what Lean checks of the surface law (the first
part awaits approval, and angle reduction, conserved currents and the source of the potential are not approved); and what
is not proved (the rest of the surface law, the limit of large c, molecular states, the frame, the postulate itself). It
adds no number beyond those of the glossary's caption of the same figure.

## Author's checks (not independent)

### Build and markup

- `python3 tools/build_site.py --preview` with the page and `action-balance` registered in an uncommitted copy of
  `site.json`: 0 problems (re-run after part 4 was added: 100 pages, 0 problems). The baseline build of `dev-1.11.0`
  also gives 0 problems.
- The fragment parses with `xml.etree.ElementTree` when wrapped in a root element; ids are unique; no `!`, no raw
  backtick, no `mathvariant="bold"`.
- Question marks: one, in the lede (a neutral opening). No quotations. No "wall". A scan for British spellings found
  none outside HTML attribute names. "QTAIM" occurs only in a file path. The join check (a word run into a following
  `<math>`, `<a>`, `<i>`, `<b>` or `<code>`) found none in part 4; the other candidates are Lean identifiers with dots,
  the file name of the check script, and four `d<b>r</b>/d<i>t</i>` forms that were already in the page.
- Part 4 uses MathML (84 `<math>` elements in the page) for formulas with accents, sub- and superscripts or operators and
  plain italics for single symbols, as the rest of the page does. The text edition of the preview lists the new
  headings in its contents.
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
| 5 | Additivity over atoms when the basins cover space | ann. `Select.Selector.additivity` | Approved headline 46 (2026-12-11). Codex C-F1: the statement needs finitely many labels (`[Fintype I]`) as well as the partition; the page now says so. Rule of 1.11.0: not recorded in `lean/approvals.json`; the page says "Lean checks the proof for a selector with this property". |
| 6 | A density with a sphere of maxima has no countable covering family | ann. `Basins.shell_not_covered` | Approved headline 10. |
| 7 | Bader's atom: attractor and basin, zero-flux boundary | glossary, atom and zero-flux surface (Bader 1990) | Bader 1990 not re-read. |
| 8 | Lithium dimer: three maxima, three basins, two surfaces; 5.051 bohr, RHF, def2-TZVP | `bg-gradient-flows` part 9 and `reviews/bg-gradient-flows.md`; the glossary's captions | That page's verdict is "changes required" (R1 to R4); the record says the lithium-dimer numbers reproduce, and the glossary passed with this figure. Codex C-F13: the source says 3 attractors and 2 bond points "among the points found" and that a grid search does not prove that nothing was missed; the page now says so. The maximum at Li is at z = 2.52551 and the nuclei are at 2.5255 (the page now says "to the precision of the computation"). Codex round 2, C2-F7: the page now says "a maximum near each nucleus". |
| 9 | Laplacian integrates to zero over a basin; L(Ω) = -(1/4) integral of the Laplacian | ann. module `BasinIntZeroFlux` (assumes, not); Lean `setIntegral_laplacian_eq_zero`, `basin_integral_laplacian`, `schwartz_basin_integral_laplacian`; glossary, atomic Lagrangian | Hypotheses on the page: bounded Lipschitz gradient, integrability of the Laplacian and a weighted gradient norm over the basin; Schwartz class for every basin. The annotation excludes point nuclei and cusps; the page says so. `basin_integral_laplacian` and `schwartz_basin_integral_laplacian` are approved headlines 25 and 29 (2026-12-11). The page now says that Lean checks the proof of the vanishing of the integral of the Laplacian over a basin (not recorded in `lean/approvals.json`) and leaves the step to L(Omega) = 0 and K = G as an identity; it does not call that step a Lean result. Codex C-F2: `Tame` includes a once continuously differentiable gradient, and the weighted norm is \|grad rho\|/(1 + \|x\|); the page now says both and no longer says "every basin" without the conditions. Codex round 2, C2-F6: K = G also needs the kinetic energy density to be integrable over the basin (psi = exp(-\|x\|^2/2) exp(i exp(\|x\|^2)) has a Schwartz density and G not integrable); the page now says so. |
| 10 | Postulate text | reg. E9 | "positive" of the register is replaced by "never negative" (AGENTS.md: no claim of strict positivity; the theorems assume positivity almost everywhere). |
| 11 | Maxwell source: charge density -J0, current -j for charge -1 | reg. E9, E6, D1; glossary, J0 | Codex C-F10: the page no longer calls (-J0, -j) the time and space components of a four-vector; it gives the charge density and the charge current. |
| 12 | Never negative; can vanish; many-electron J0 from the density matrix | glossary, J0; reg. E6 | |
| 13 | Continuity equation: d_t J0 + div j = 0 where the spinor is differentiable and obeys the Dirac equation with Hermitian alpha_k and beta in real potentials | ann. `Open.dirac_continuity` and its `assumes:` | Approved headline 24 (2026-12-11). The hypotheses are stated on the page since the second read (the Hermitian matrices were added after its change check). Rule of 1.11.0: not recorded; the page says "Lean checks the proof". |
| 14 | Frame named; uniqueness and moving nuclei not established | reg. E9 (last sentence); glossary, rest frame | |
| 15 | The postulate motivates and does not derive; the surface law narrows the step | reg. E9 ("motivates, but does not derive"); HO plan | |
| 16 | Six surfaces, in the coordinator's order, with one descriptive clause each | HO "Can the determination be unique?" and the positivity paragraph (null rings, sign change of psibar psi, the Gordon field not a gradient); `research-dirac-surfaces` part 8; reg. section S table | The Pauli surface clause follows the coordinator's formula; the spin term is `s` of `research-dirac-surfaces` part 1. HO marks parts of this unreviewed. Codex C-F11, C-F20: the Gordon and Pauli flows are not shown to give partitions (the page now says so), and the Pauli spin term is formed with the kinetic momentum (gauge invariant). |
| 17 | Only the J0 surface uses the density that enters the Maxwell source | HO "Can the determination be unique?" | HO compares four surfaces; the page extends the sentence to the large-component and Pauli surfaces, which are built from the large component alone. |
| 18 | The zero-flux condition of J0 comes from one chosen form of the action | `research-dirac-surfaces` parts 4 and 8 | Codex C-F12: the page now gives the scope of the research page: a smooth Dirac eigenstate in a static scalar potential, a fixed regular surface, arbitrary real-amplitude changes at the boundary, the component-gradient ordering of the least-squares form. |
| 19 | Expected limit as c grows | `research-dirac-surfaces` part 5 ("expected, not shown"); reg. S5 | |
| 20 | Determination theorem: hypotheses; two regions of the kind agree almost everywhere | ann. `ae_unique` (approved headline 15, 2026-12-11); the proof goes through `mem_iff_mem_basin` (approved headline 36) and `ae_mem_iff_mem_basin` (approved headline 33); Lean statements | Mapping: tame = `Tame V`; "contains a" = `ha`; "every point of P in its closure is a" = `only`; coverage = `cover`. The page does not require a to lie in P; Lean does not either. The page names the two statements as the steps `ae_unique` rests on. Rule of 1.11.0: they are not recorded in `lean/approvals.json`, and the page says that Lean checks their proofs; `ae_unique` is recorded, and the page calls it proved in Lean. |
| 21 | Counterexamples when a hypothesis is dropped | ann. `mem_iff_mem_basin`, not | Codex C-F9: the annotation records counterexamples for four hypotheses only; the page no longer says that each hypothesis is needed. |
| 22 | Zero-flux-bounded implies invariant is not shown | ann. `mem_iff_mem_basin`, not | |
| 23 | Non-vacuity; with `ae_unique`, the basin is the only region of the kind up to a null set | ann. `basin_meets_hypotheses` (approved headline 16, 2026-12-11) | The page states the combination only for attracting candidate attractors, as `basin_meets_hypotheses` requires. Rule of 1.11.0: not recorded; the page says "Lean checks the proof". |
| 24 | Peak: critical point, positive, no positive curvature | Lean `peaks`, `criticalSet`; ann. `j0_atom_determined` | Codex C-F8: a local maximum at a positive value is a peak (positivity added). |
| 25 | Chain: `j0_eq_density`, `contDiff_j0`, `ae_basin_peak`, `j0_partition`, `j0_selector_atom_determined`, `ae_basin_max_of_morse`; `j0_atom_determined` as a supporting step | the annotation of each | The page calls `j0_partition`, `j0_selector_atom_determined` and `ae_basin_max_of_morse` proved in Lean (recorded: headlines 14, 17 and 9), and says that Lean checks the proofs of `j0_eq_density`, `contDiff_j0`, `ae_basin_peak`, `j0_allPeak_partition` and, for the step `j0_selector_atom_determined` rests on, `j0_atom_determined` (headlines 31, 47, 30, 28 and 22; not recorded). The statement the page called `j0_allPeak_partition` is `BasinInt.j0_allPeak_partition` (`BasinBoundaryFlux.lean`), approved headline 28 with an annotation block on `dev-1.11.0`; the sentence follows its plain words and `not:` line (basins of the peaks, labeled by the peaks, measurable, pairwise disjoint, covering almost every point; a peak need not be nuclear; no basin need have positive volume). One inference is the author's: with every critical point of positive density nondegenerate, a peak (no direction of positive curvature) has a negative definite Hessian and is a maximum. Codex C-F4, C-F3: the page now defines a Dirac state as `Select.DiracState` does (two twice continuously differentiable two-component fields and the nuclei; no Dirac equation), says that the labels of `j0_partition` are distinct, and that the limiting two-spinor is twice continuously differentiable. Codex round 2, C2-F5: the page now says that a basin need not contain a neighborhood of its attractor and that part 5 states where that is needed. |
| 26 | One spinor field; many-electron J0 not covered | ann. `Select.DiracState`; ann. `j0_atom_determined` | The sentence that the general statements apply to a many-electron J0 if it has the stated properties is the author's reading. Codex C-F4: the same definition of a Dirac state. |
| 27 | Surface law part 1 | ann. `covariant_parallel`, `covariant_factor_radial`, `flux_iff_of_parallel`; `lean/QtaimProofs/SurfaceLaw.lean` | Covariant = every linear isometry. The page says "Lean checks the proof; the statement awaits the maintainer's approval", as the coordinator instructed (the surface law is approved only after its independent review, from Wednesday). It does not call the statement proved. Codex C-F5: `covariant_factor_radial` is for a nonzero gradient; the page says so, and that at a zero gradient the vector is zero and the factor is not determined. |
| 28 | The planned statement, and the status of its later parts: angle reduction, conserved currents and the source of the potential are checked by Lean and not approved; rigidity is in progress; the full action is not checked in Lean | HO "The surface law: statement and plan"; `STATE.md` item 5; the coordinator's instruction of 2026-12-11 for the status | Wording of the planned statement follows HO. The arguments of rigidity are HO's, not re-derived. The status is the coordinator's: the three modules were merged into `dev-1.11.0` after the last successful checker run, so they are not in `lean/axioms.txt`; they carry no candidate or headline flag, so the page says "Lean checks the proof" and not "proved in Lean". |
| 28a | Angle reduction: two pairs with the same lengths and inner product are carried one to the other by two reflections; a covariant condition on a unit normal depends only on the field value, the length of the gradient and the unoriented angle; any real inner product space; values of any type; it uses reflections and says nothing about which angle is prescribed | `SurfaceLawAngle.lean` (`SurfaceLaw.exists_isometry_of_gram_eq`, `SurfaceLaw.CovariantCondition.exists_factor_angle`); the module block of `SurfaceLawAngle` in `annotations.txt` (`assumes:`, `not:`) | Read as statements; the module was not built by the author. Codex round 2, C2-F2: at most two reflections (the isometry may be one reflection or none); the angle at a zero gradient is taken to be a right angle (the page now says both). |
| 28b | Conserved currents: for a once continuously differentiable, bounded, Lipschitz field with zero divergence in positive dimension the flow preserves volume and every basin has volume zero; a selector with such a flow and countably many attractors fails the covering requirement; the number current of a Dirac field with a time-independent density has zero divergence at that time, and the same conclusion holds for a selector built on it if the current is tame (assumed); the Jacobian determinant of a divergence-free flow map that starts at the identity is one (existence of the family assumed) | `SurfaceLawConserved.lean` (`measurePreserving_flow`, `volume_basin_eq_zero`, `not_partition_of_divg_eq_zero`, `divg_current_eq_zero_of_stationary`, `not_partition_of_stationary_current`) and `SurfaceLawJacobian.lean` (`jac_flow_eq_one`); module blocks of `SurfaceLawConserved` and `SurfaceLawJacobian` | The page adds that no actual flow is claimed to be tame and that a point nucleus is outside the statements, as the `not:` line says. The statement for dimension zero (false) is left out. |
| 28c | The source of the potential: in the frame whose time index carries gamma0, for a once continuously differentiable spinor and continuous potentials, the variation of the Dirac matter action of a box with respect to the time component of the potential contributes the source -q psi-dagger psi, minus the charge density; the spinor need not obey the Dirac equation; no action for the electromagnetic field is formalized, so Gauss's law is not derived; that the selector follows the source stays a postulate | `SurfaceLawSource.lean` (`SurfaceLaw.hasDerivAt_diracAction_timeComponent`); the module block of `SurfaceLawSource` (`assumes:`, `not:`) | The sign: the page first says that the field equation has the electron charge density, -J0, as its source, and then that the action contributes -q psi-dagger psi, which for q = -1 is +J0, minus the charge density. Both are as in the sources. Codex round 2, C2-F1: the statement is about a continuous real change chi of the time component, in natural units; the page now says so. |
| 29 | Limit of large c: pointwise statement only | ann. `Select.zero_flux_limit`, `zero_flux_limit_moving` | Headlines 48 and 49 (relayed on 2026-12-11 as approved, then deferred; not recorded in `lean/approvals.json`). The page says that Lean checks the proof of only the pointwise statement. Since the second read it also states the hypothesis of the moving-point statement: locally uniform convergence of the gradient of J0, assumed and not derived, with the points tending to x. |
| 30 | Molecular states, frame, Morse genericity, cusp | ann. `j0_atom_determined`, not; HO "Can the determination be unique?" (to prove before adopting it) | |
| 31 | Standing of each named statement | the maintainer's decisions of 2026-12-11 as relayed by the coordinator, headlines 15 to 18 and 19 to 64 (below); ann. flags of `dev-1.11.0` and `lean/approvals.json` for the rest | The table of part 7 follows the list below. |
| 32 | Part 4, opening: three fields from one spinor; the conventional form, which the project's {dyadic, G} notation calls the dyadic form, as Gibbs vectors and dyadics in space and, for the spinor, a column of four complex numbers with bilinears from 4x4 matrices, each a set of components in a frame; Lean checks none of it | the maintainer's request as relayed by the coordinator, 2026-12-11; `CONVENTIONS.md` section 6 ("classic 3x3 Gibbs vectors and dyadics", "{dyadic, G}") | `CONVENTIONS.md` defines the dyadic side as the Gibbs vectors and 3x3 dyadics. The page follows the maintainer's title and extends the word to the column-and-matrix description of the Dirac spinor, which is the conventional counterpart of the multivector there. The same word ("the dyadic form") is used throughout part 4; "matrix form" was removed. |
| 33 | Conventions: signature (+,-,-,-); four anticommuting vectors with squares +1,-1,-1,-1; the subalgebra of G(4,4,0) generated by the first four vectors; scalar part; product of vectors = dot + wedge; reverse; I = g0 g1 g2 g3, I^2 = -1, reverse of I is I; I commutes with even products and anticommutes with vectors | check script A1-A8, B9; `src/qtaim_ga44_plugin.c` (`k_ga44_sig`, `qtaim_ga44_blade_sign`, `I4` = mask 0x0F); `wolfram/QTAIM.wl` | Symbolic checks on the library's basis (A1 to A6, B9); A7 and A8 test random multivectors. "On the even multivectors ... it behaves as an imaginary unit" is the page's phrase for B1 and B9. |
| 34 | A Dirac spinor is an even multivector: eight real numbers, as many as the four complex components of the column | Hestenes 1966, 1967; Doran and Lasenby 2003, chs. 8-9, as cited on `research-ga-multivector-stress` (line 39) and `research-oneelec-surfaces` | Attribution copied, not read. The library uses eight even blades (`k_sta_even_mask`). |
| 35 | Correspondence: the column is the first column of the matrix of psi when the vector g_mu is represented by the Dirac matrix gamma^mu (Dirac representation); upper two components large, lower two small; the bilinears of the column are psi^dagger psi = \|psi_L\|^2 + \|psi_S\|^2 and psibar psi = \|psi_L\|^2 - \|psi_S\|^2 | check script D0a, D0b, D1, D2, D6 | `research-ga-multivector-stress` states the same first-column dictionary (complex i as right multiplication by gamma_2 gamma_1); not re-derived here. |
| 36 | J = psi g0 psi~; J0 = J.g0 = psi^dagger psi; the spatial part has length \|j\|/c | B3, B3b, B4, B5, D1, D4a, D4d | The sign of the spatial components depends on the correspondence (psibar gamma^k psi = -J^k when g_mu maps to gamma^mu); the page states only the length. Codex C-F16: the page now says that, for this correspondence, the matrix current psibar gamma^k psi is -J^k. Codex round 2: this row's "the page states only the length" is stale; the page now also states the sign for this correspondence. |
| 37 | The canonical form psi = rho_0^(1/2) e^(I beta/2) R exists where psi psi~ != 0: psi psi~ has grades 0 and 4 only, so it is a complex number with I as the unit; R = rho_0^(-1/2) e^(-I beta/2) psi satisfies R R~ = 1; beta is defined mod 2 pi; the Yvon-Takabayasi angle | B1, F1; Takabayasi 1957; Hestenes 1966, 1973, as attributed on `research-ga-multivector-stress` (line 208) | F1 is a 60-digit check for 20 integer spinors; the argument on the page is algebraic. The page says a rotor "represents a proper Lorentz transformation"; that R R~ = 1 even elements form the connected group is standard and not needed by the page. Attribution copied, not read. |
| 38 | psi psi~ = rho_0 e^(I beta) = rho_0 cos beta + I rho_0 sin beta; J = rho_0 v, v = R g0 R~, v^2 = 1; the phase factors cancel because I anticommutes with v | C1-C5 (R = boost times rotation; every identity is membership in the ideal of cos^2+sin^2 = 1, cosh^2-sinh^2 = 1 and unit axes, whose generators have pairwise coprime leading terms) | A general boost and rotation are used for the proofs. |
| 39 | Where psi psi~ = 0 and psi != 0 the canonical form does not exist, J is null and J0 is positive | B4, B6, D8 (example: the column (1,0,1,0)) | Consistent with part 3 ("vanishes where the current is null"). |
| 40 | v.g0 >= 1, written cosh eta, the rapidity of the current in the frame; cosh eta = (1 - u^2)^(-1/2), named the Lorentz factor of the current, with u = \|j\|/(c J0) | C7, B8, F1 | |
| 41 | The table: J0 = J.g0 = rho_0 cosh eta (frame, not angle); \|J\| = (J.J)^(1/2) = \|psi psi~\| = rho_0 (neither); psibar psi = <psi psi~>_0 = rho_0 cos beta (angle, not frame) | B3b, B6, C3, C6-C8 | |
| 42 | The coefficient of I in psi psi~ is psibar i gamma_5 psi (gamma_5 = i gamma^0 gamma^1 gamma^2 gamma^3) for this correspondence; the opposite correspondence (g_k to -gamma^k) changes the sign of this bilinear and of the spatial components of the matrix current (Codex round 2, C2-F4), and nothing else used | D3, D3b | `research-oneelec-surfaces` writes psi psi~ = Omega_S - I_4 Omega_P with Omega_P = i psibar gamma_5 psi, the opposite sign to D3. The library (`qtaim_dirac_polar_mth`) and `reviews/h2p-sta.md` give omega = psibar i gamma^5 psi with psi psi~ = sigma + I_4 omega, as D3. The difference is the choice of correspondence (D3b). The page states the choice it checked and does not comment on the other page. |
| 43 | The Fierz identity \|J\|^2 = (psibar psi)^2 + (psibar i gamma_5 psi)^2; in the algebra it is psi psi~ = rho_0 e^(I beta) with rho_0 = \|J\| | B6, D5; Fierz 1937, Takabayasi 1957, as cited on `research-oneelec-surfaces` | Attribution copied, not read. |
| 44 | J0 >= \|J\| >= \|psibar psi\| for every spinor, from (J0)^2 - \|J\|^2 = \|j\|^2/c^2 and \|J\|^2 - (psibar psi)^2 = (psibar i gamma_5 psi)^2; equalities where rho_0 > 0 only at cosh eta = 1 and at beta = 0 or pi | B5-B7, B10 (500 random spinors, 246 with psibar psi < 0), C7, C8 | |
| 45 | J0 - \|psibar psi\| is twice the smaller of \|psi_L\|^2 and \|psi_S\|^2; each of J0 - \|J\| and \|J\| - \|psibar psi\| is no larger | D6, D7, D9 | |
| 46 | The paragraph after the exact identity: for a state of positive energy and an electron whose speed is a small fraction epsilon of c, the small component is expected to be smaller than the large by a factor of order epsilon; where the large component is not small the three fields would agree with \|psi_L\|^2 and each other to relative order epsilon^2; as c grows the large component and the surfaces are expected to approach the nonrelativistic wave function and Bader's | standard Pauli-reduction estimate; `research-dirac-surfaces` part 5 ("expected, not shown"); reg. S5 | Not checked by Lean or by the script. The page says "The rest of this paragraph is expectation, not result" and uses "expected" and "would"; it cross-refers to part 6, which says that only a pointwise statement about the limit of large c is proved. The speed ratio is written epsilon so as not to collide with the unit vector v or the current speed u. Codex C-F17: the page now says "momentum a small fraction epsilon of mc", "the nonrelativistic expansion suggests", away from zeros of the large component, and that convergence of the surfaces also needs control of the derivatives and of the critical points and basin boundaries. |
| 47 | The postulate takes the reading that carries the frame: the density in Maxwell's equations in the rest frame of the nuclei is J.g0 = rho_0 cosh eta, taken with the electron charge | reg. E9, E6, D1; part 3 of the page | The algebra "shows what each field keeps" and does not choose. |
| 48 | The large-component, Gordon and Pauli fields use the large/small split or a further bilinear | `research-oneelec-surfaces` (surfaces C, Cp: the Clifford tensor component P and the Pauli spin term); `research-dirac-surfaces` | The page says only that part 4 does not treat them. |
| 49 | In the dyadic form the same relations are Fierz identities and the frame is hidden in coordinates; in the algebra the frame is an explicit vector and only J.g0 shows it | the maintainer's request as relayed | |
| 50 | The zero-flux condition for relative vectors g_k g0: <n grad f>_0 = n . grad f; the rest of the product is the bivector I(n x grad f), the dual of the cross product (E3; the page said "the cross product" until the Codex review, C-F14); the spinor does not enter | E1-E4 | The page's conclusion was the maintainer's sentence "the algebra clarifies which field to take, and it adds nothing to the surface"; after the Codex review it reads "the algebra clarifies the relations among the fields to choose from, and it adds nothing to the surface". |
| 51 | Checks and sources paragraph; links to `research-oneelec-surfaces` and `research-beyond-dyadics-ga44` | check script; both pages exist and are registered | Codex C-F15: the script tests part of the content on samples (A7, A8, B10, D0a, D0b, D9, F1, G1); the page now says which. |
### Part 4: symbolic checks of the identities

The script `wolfram/checks/ga_selector_checks.wls` is committed with this record. It uses the library's own Wolfram Language
reference for the geometric product, the reverse and the blades of G(4,4,0) (`qtaimMV44GP`, `qtaimMV44Reverse`,
`qtaimMV44Blade`), the spacetime algebra being the subalgebra of the first four generators, and an even spinor with the
library's eight symbolic real components. The page cites it. To reproduce, from the repository root:

    wolfram/run_seat_guarded_wolfram.sh <wolfram or WolframKernel> wolfram/checks/ga_selector_checks.wls

The exit code is 0 when every check passes. It ran under the seat guard on 2026-12-11 and passed 51 of 51 checks. The review
package holds a copy with its output (`sources/ga_check/`). Its parts:

- A: the conventions (squares, anticommutation, I, the reverse, the commutation of I), including `reverse(AB) =
  reverse(B) reverse(A)` and associativity on random multivectors.
- B: for a general even spinor, `psi psi~` has grades 0 and 4 only; `J = psi g0 psi~` is a vector; `J0` is the sum of the
  eight squares; `J.J = (J0)^2 - |j|^2/c^2`; the Fierz identity `J.J = s^2 + p^2`; `(J0)^2 - (s^2 + p^2) = |j|^2/c^2`; a
  500-spinor sample of `J0 >= |J| >= |psibar psi|` with 246 cases of negative `psibar psi`.
- C: the canonical form with a general boost and a general rotation, each identity as membership in the ideal of the
  constraints (a Groebner basis, since the leading terms are pairwise coprime), so each is an exact proof.
- D: the dictionary to column spinors and 4x4 Dirac matrices in the Dirac representation (the matrices multiply as the
  library does; the library's reverse is `gamma^0 M^dagger gamma^0`); `psi^dagger psi`, `psibar psi`,
  `psibar i gamma_5 psi`, `psibar gamma^mu psi`, the matrix Fierz identity, `|psi_L|^2 +- |psi_S|^2`, the exact
  identity `J0 - |psibar psi| = 2 min(|psi_L|^2, |psi_S|^2)`, and the null-current example (D8).
- E: `<n grad f>_0 = n . grad f` for relative vectors, and the cross-product remainder.
- F: for 20 random integer spinors at 60 digits, `R = rho_0^(-1/2) e^(-I beta/2) psi` satisfies `R R~ = 1` and
  reproduces `psi`, `v^2 = 1`, `v.g0 >= 1`, `J = rho_0 v`.
- G: the library routine `qtaimDiracPolarMTH` returns the same `sigma`, `omega`, `rho_0`, `beta`, `J0`, four-current and
  rotor (an implementation check of the library against the formulas, not independent validation).

Negative controls (`psi psi~ = s - I p`, `J.J = s^2 - p^2`, a wrong `J`) fail, as they must. The sign of
`psibar i gamma_5 psi` is `+p` for the correspondence `g_mu -> gamma^mu`, first column, and `-p` for `g_k -> -gamma^k`;
the page states the first. The checks cover the algebra. They do not cover the order estimate of part 4 (claim 46), the
attributions, or the statement that a rotor of the identity component is a boost times a rotation (not used).

### Standing of the named Lean statements

The rule for 1.11.0 (the coordinator's message of 2026-12-11, after the maintainer deferred the remaining Lean approvals to a point
release after 1.11.0): the site calls a statement "proved in Lean" only if it is one of the 17 recorded in `lean/approvals.json`
(headlines 1 to 15, 17 and 18). Headline 16 (`Determination.basin_meets_hypotheses`), headlines 19 to 64 and every surface-law,
rigidity and chemical-geometric-algebra statement are not recorded, and the page says "Lean checks the proof" of them. Before that
message the page called the 19 statements it names, except the surface law, "proved in Lean", on the decisions of 2026-12-11 that the coordinator had relayed (headlines 15 to 18
approved, "approve all" for headlines 19 to 64; `dev-1.11.0` carries them as `headline: N` lines in `lean/annotations.txt`, commit
`7ed5266`, and, for headlines 15, 17 and 18, in `lean/approvals.json`, commit `c3be690`). The page was changed to the rule; see "Change
to the rule of 1.11.0" below. At the last check (2026-12-11 23:26, commit `58350b4`) `lean/approvals.json` on `dev-1.11.0` still had its
17 entries. This branch does not contain those commits, so the standing below comes from `dev-1.11.0`, and the Lean records copied into
the review packages are those of `dev-1.11.0`.
A later commit of `dev-1.11.0` (`f94391b`, 2026-12-11 22:57) corrects the plain words of 76 annotation blocks and leaves the blocks of
headlines 1 to 64 byte for byte unchanged. Of the names the page cites, it changes `SurfaceLaw.covariant_parallel`,
`covariant_factor_radial`, `flux_iff_of_parallel`, `exists_isometry_of_gram_eq`, `not_partition_of_divg_eq_zero`,
`divg_current_eq_zero_of_stationary` and `not_partition_of_stationary_current`, and the module blocks of `SurfaceLaw`,
`SurfaceLawAngle`, `SurfaceLawConserved` and `SurfaceLawSource`. The page agrees with the corrected blocks: it says "where h is
not zero", "for a nonzero gradient", that the isometry is built from at most two reflections, and, for the two statements on
the partition requirement, only that the requirement fails, with the volume of the atoms as the reason. The Codex reviews below
read the records before that commit. A later commit (`de5dc9e`, 2026-12-11 23:36) merges the `assumes:` and `not:` lines of 29
headlines that lacked them and corrects some plain words. Of the statements the page names it changes `BasinInt.basin_integral_laplacian`,
`BasinInt.schwartz_basin_integral_laplacian`, `Basins.ae_basin_peak`, `Bridge.j0_eq_density`, `Select.contDiff_j0` and
`Open.dirac_continuity`. The author compared the sentences of the page with the new lines and found them within the statements (the
Laplacian integral on a basin and on a basin of a Schwartz density, the covering part of the requirement of part 1, the field J0 of a
state without any equation, and the continuity equation at a point); no reviewer has done so.

- Recorded in `lean/approvals.json`, called proved in Lean on the page (5 names): `Basins.ae_basin_max_of_morse` (9),
  `Basins.shell_not_covered` (10), `Basins.j0_partition` (14), `Determination.ae_unique` (15) and
  `Determination.j0_selector_atom_determined` (17).
- Not recorded, "Lean checks the proof" on the page (14 names): `Determination.basin_meets_hypotheses` (16),
  `Determination.j0_atom_determined` (22), `Open.dirac_continuity` (24), `BasinInt.basin_integral_laplacian` (25),
  `BasinInt.j0_allPeak_partition` (28), `BasinInt.schwartz_basin_integral_laplacian` (29), `Basins.ae_basin_peak` (30),
  `Bridge.j0_eq_density` (31), `Determination.ae_mem_iff_mem_basin` (33), `Determination.mem_iff_mem_basin` (36),
  `Select.Selector.additivity` (46), `Select.contDiff_j0` (47), `Select.zero_flux_limit` (48) and
  `Select.zero_flux_limit_moving` (49). The table of part 7 reads "Lean checks the proof; the statement is not yet recorded as
  approved".
- Not approved: the first part of the surface law (`SurfaceLaw.covariant_parallel`, `covariant_factor_radial`,
  `flux_iff_of_parallel`). The page says "Lean checks the proof; the statement awaits the maintainer's approval". Approval
  follows its independent review.
- Not approved, and not put forward: the later parts of the surface law that Lean checks (angle reduction, conserved currents with
  the Jacobian of the flow, the source of the potential; nine names, in `SurfaceLawAngle.lean`, `SurfaceLawConserved.lean`,
  `SurfaceLawJacobian.lean` and `SurfaceLawSource.lean`). The page says "Lean checks the proof" in part 6 and the table of part 7
  reads "Lean checks the proof; the statement is not approved". The last successful checker run predates their merge, so they
  are not in `lean/axioms.txt` (the coordinator, 2026-12-11).
- The page no longer uses the labels Candidate or Supporting. The table of part 7 reads "Approved headline statement" for the five
  recorded statements, "Lean checks the proof; the statement is not yet approved" for the fourteen, and the wording of the
  two bullets above for the twelve surface-law rows.

### Change to the rule of 1.11.0

After the second Codex round, and before the final read, the page was changed to the rule above (the coordinator's instruction of
2026-12-11). The readers of the earlier rounds saw the earlier wording, in which the 19 statements of headlines 9 to 49 were called
proved in Lean. The changes:

- Part 5 is titled "What Lean checks" (the anchor `proved` is kept), and the lede and the description say "what Lean checks about
  the rule" in place of "what is proved about the rule". Its introduction says that a statement is called proved in Lean only when
  the maintainer has approved its wording as a headline statement and the approval is recorded, names the five recorded statements,
  and says that for every other statement Lean checks the proof and the statement is not yet approved.
- Eleven sentences that said "proved in Lean" of an unrecorded statement now say "Lean checks the proof": additivity, the
  integral of the Laplacian over a basin (two statements), the continuity equation, the two steps of the determination theorem, the
  non-vacuity statement, the two statements of the first step of the chain, the coverage statement, the step `j0_atom_determined`,
  the partition by the peaks, and, in part 6, the limit of large c (two places). The sentences on the five recorded statements keep
  "proved in Lean".
- The table of part 7 and its introduction follow the rule (five rows approved, fourteen "not yet approved", twelve rows
  of the surface law as before).
- Part 4 says that part 6 gives only a pointwise statement about the limit of large c "proved"; it now says that Lean checks the proof
  of only that statement.

## Points for the reviewer to press

1. Wording of proof status: the page calls a statement proved in Lean only if it is recorded in `lean/approvals.json` (five of
   the statements it names) and says "Lean checks the proof" of the fourteen others of parts 1 to 5; for the first part of the
   surface law it says that Lean checks the proof and the statement awaits approval, and for the nine later statements that Lean
   checks the proof and the statement is not approved. Does every sentence of parts 1 to 3, 5 and 6 that names a statement keep within
   that statement's plain words and its `assumes:` and `not:` lines? In particular `Bridge.j0_eq_density`, `Select.contDiff_j0`,
   `Open.dirac_continuity`, `BasinInt.basin_integral_laplacian`, `BasinInt.schwartz_basin_integral_laplacian`,
   `Basins.ae_basin_peak`, and `BasinInt.j0_allPeak_partition` (new on the page since the first read: the sentence on labels by
   peaks, and the inference that a peak is a maximum when every critical point of positive density is nondegenerate).
2. The plain-word renderings of "tame", "peak" and "no solution enters or leaves" against the Lean definitions.
3. Claim 3: the step from invariance of a basin to tangency on a regular boundary is classical and not in Lean.
4. Claims 16 and 17: the surface descriptions rest on HANDOFF text that is marked unreviewed in places.
5. Claim 26 and the sentence on many-electron J0.
6. "In the rule of part 1 the basins are primary": a reading of Bader's theory, not a quotation.
7. The page has not been compared with a fresh Lean build.
8. Part 2 says "Every colored path ends at one of the three maxima." The figure also draws the two interatomic
   surfaces (whose paths end at bond points) and the bond paths of the molecular graph; the sentence is about the
   colored paths only. Does the sentence match the figure?
9. Part 4 (added later; not reviewed with the rest). Re-derive, from the conventions the part states, the canonical form,
   the products `psi psi~ = rho_0 e^(I beta)` and `J = rho_0 v`, the table, the identity `J0 - |psibar psi| = 2 min(...)` and
   the ordering `J0 >= |J| >= |psibar psi|`, and compare with the output of `wolfram/checks/ga_selector_checks.wls`
   (a copy is in `sources/ga_check/`, with the copy of `QTAIM.wl` that it loads). Report any statement that holds only under a
   convention the part does not state.
10. The sign of the pseudoscalar bilinear (claim 42): the page says `psibar i gamma_5 psi` is the coefficient of I in
    `psi psi~` for the stated correspondence. `research-oneelec-surfaces` writes the opposite sign. Is the page's
    statement of its convention enough, and does anything else in part 4 depend on it? (The Fierz identity does not.)
11. The use of "dyadic form" (claim 32). `CONVENTIONS.md` section 6 defines the dyadic side as classic Gibbs vectors
    and 3x3 dyadics; the page uses the maintainer's title and says the conventional form works with Gibbs vectors and
    dyadics in space and, for the spinor, with a column and 4x4 matrix bilinears. Is that extension of the word
    acceptable, and is the sentence in the opening of part 4 clear about it? The word is used consistently in part 4.
12. The order estimate (claim 46): the paragraph says its last sentences are expectation, not result. Does it keep within what
    is known (`research-dirac-surfaces` part 5, the register entry S5)? The exact statement `J0 - |psibar psi| = 2 min(...)` is
    tested by the script on 500 sampled spinors (D9) and follows from A + B - |A - B| = 2 min(A, B); the "relative order epsilon^2" is not tested.
13. The attributions in part 4 and the reference list (Hestenes 1966, 1967, 1973; Doran and Lasenby 2003, chs. 8-9;
    Fierz 1937; Takabayasi 1957) are those of `research-ga-multivector-stress` and `research-oneelec-surfaces`, which tag
    Hestenes, Fierz and Takabayasi `[record]` and Doran and Lasenby `[read]`. The author read none of them. Does each
    attribution (the canonical form to Takabayasi and Hestenes; the Fierz identity to Fierz and Takabayasi; the spinor as
    an even multivector to Hestenes and Doran and Lasenby) match what the sources say?
14. The claim that the large-component, Gordon and Pauli fields "use the split of the spinor into a large and a small
    part, or a further bilinear of the spinor" (claim 48).
15. Part 6, the first item (claims 28 to 28c, added at the coordinator's instruction of 2026-12-11). Compare each added sentence with
    the Lean statement it names (`SurfaceLawAngle.lean`, `SurfaceLawConserved.lean`, `SurfaceLawJacobian.lean`,
    `SurfaceLawSource.lean` in `sources/lean/QtaimProofs/`) and with the module blocks of `annotations.txt`: the hypotheses,
    the conclusion, and whether "Lean checks the proof" says no more than the files show. The mathematics of the angle reduction
    and of the rigidity paragraph should be derived independently; the rigidity paragraph is HANDOFF's argument and is marked
    in progress.

## Not checked

The Lean modules for angle reduction, conserved currents with the Jacobian of the flow, and the source of the potential
(`SurfaceLawAngle.lean`, `SurfaceLawConserved.lean`, `SurfaceLawJacobian.lean`, `SurfaceLawSource.lean`) are in `dev-1.11.0` and
not in this branch. The author read the statements and their module blocks and did not build them. They carry no candidate or
headline flag and are not in `lean/axioms.txt`, because the last successful checker run predates their merge (the coordinator).
Part 6 says "Lean checks the proof" of them on that information, and not "proved in Lean". The rigidity part is in progress.

The Lean build was not re-run (`lean/axioms.txt` of this branch does not list the `Determination` or `SurfaceLaw` statements; `STATE.md`
and commit `1261814` record that they use the standard axioms only; on `dev-1.11.0` the file lists the three first-part surface-law statements). Bader (1990) was not read. No reference was looked
up on the network. For part 4: none of Hestenes (1966, 1967, 1973), Doran and Lasenby (2003), Takabayasi (1957) or Fierz
(1937) was read, and their attributions are copied from the research pages named in claims 34, 37 and 43; the order
estimate (claim 46) has no check; the symbolic script checks algebra and the library's reference implementation, not the
physics of the Dirac equation; no Lean statement covers part 4.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access

- **Reviewer and tool:** the Wolfram AI: `LLMSynthesize` through Wolfram AI Access with model gpt-5-mini, under Wolfram Language
  15.0.1 (for Linux x86 (64-bit), July 2, 2026). Round 1 ran `build/review-packages/wlai/pagereview.wl` under the seat guard;
  round 2 went through the review server of the same directory. It reads the inlined text of one package and nothing else: it
  cannot run commands, open links, build the site, run Lean or read the cited works.
- **What it was given:** the prompt; the page as HTML (inline figure collapsed to its label) and as text with formulas written out in plain text; this record; and the sources the prompt names, cut to fit the limit of 420000 bytes: Lean files with the proofs removed and with only the theorems the page names, an excerpt of `lean/annotations.txt` (the blocks of the declarations the page names and the module blocks), `lean/approvals.json`, the register of postulates, the proof standard, the note of the maintainer's decisions of 2026-12-11, `AGENTS.md`, `STATE.md`, an excerpt of `HANDOFF.md` Part 11 and the text of the pages the prompt names. The maintainer's name, user name, e-mail address, host names and home directories were replaced by generic words in every file sent. The reviewer also had this record; the prompt told it to write its own findings first and its comparison with the record second. The Lean records it saw are the copies of this branch; they predate the approvals of 2026-12-11, which the prompt and the note state.
- **Rounds:** 2. Round 1 changed one sentence of the page (finding F1), so round 2 read the changed page. A first submission of
  round 2 failed with a service error (HTTP 504) and was submitted again; the second request produced the review.
- **Final verdict:** PASS, with no blocking finding, in round 2, on the page with SHA-256
  `890ff0ea760a7718d56e8f0a5c813ab66e417bebf1e151aa2be921e534d87def`, the page as it was then; it changed afterwards (see "Second read").
  Round 1 also gave PASS with no blocking finding.

SHA-256 of the files the reviewer read. The page was read as the HTML with the inline figure collapsed to a label (the figure is
byte-identical to the glossary's; `FIGURE_CHECK.txt`) and as the text of the preview's text edition; the committed page is
the file whose SHA-256 is in the column "Committed page".

| Round | Route | Run (elapsed) | Committed page | Page, HTML as read | Page, text as read | Record as read |
|---|---|---|---|---|---|---|
| 1 | seat-guarded `pagereview.wl` | 2026-12-11T19:47:15 (55 s) | `f7f24011ddf4382cd2f51ac4e019f50f2703350bdd427c3dc54a6cef5fb6e31c` | `2ba031010061089c469af995f4a12634708319663a00d0ba24e93c858b7673ec` | `0f9ac476d1b32d7aa107a0c0bd5c84b49dfa75c0d268d8ae7bdf08f13b0d8490` | `28b6423d05f0961e0df8e337236e8f715f455f1732250050a2d35691e0c38e79` |
| 2 | review server | 2026-12-11T20:52:25 (76 s) | `890ff0ea760a7718d56e8f0a5c813ab66e417bebf1e151aa2be921e534d87def` | `a5091d9c9828f7b67da40d9cfa16cdfc42050f113d5705d7c6c4f23ce9711d26` | `8359b85c0405ad82b4bc64ed88494ea2f6891bece351a563dfd27e128b97a34a` | `4222df3be450e4fa562040fac8380cac1be6ec7add60343e7c2c3fa43e8d1cfc` |

Findings and what was done with each. The reviewer classified every finding as non-blocking.

| # | Round | Finding (the reviewer's words, shortened) | Disposition | Reason |
|---|---|---|---|---|
| R1-F1 | 1 | The sentence on the pseudoscalar bilinear refers back only to "the correspondence of the conventions above"; restate the mapping that fixes the sign | Applied, in the author's wording | The page now says "for the correspondence stated under Conventions, in which gamma_mu is represented by gamma^mu and the column is the first column of the matrix of psi". The reviewer's sentence was not used; the opposite correspondence was already stated in the next sentence. |
| R1-F2 | 1 | "It is never negative ..." should read "nonnegative" | Rejected | A matter of taste. The sentence is accurate and says that the density can vanish; part 5 states the positivity-almost-everywhere hypotheses where the theorems need them. `AGENTS.md` asks for plain words. The register's "positive" was replaced on purpose (claim 10). |
| R1-F3 | 1 | Label the three surface-law rows of the table "Candidate (proof checked by Lean; awaits maintainer approval)" | Rejected | The wording "Lean checks the proof; the statement awaits the maintainer's approval" is the one the coordinator gave for the surface law. In the annotations only `covariant_parallel` and `covariant_factor_radial` carry `candidate: yes`; `flux_iff_of_parallel` does not, so "Candidate" would be wrong for it. |
| R2-F1 | 2 | The register says "positive", the page "never negative": the page could confuse readers about strict positivity | Rejected | As R1-F2. The page never claims strict positivity; part 5 says "positive almost everywhere" where the Lean statements assume it. |
| R2-F2 | 2 | Add a cross-reference stating that other pages adopt the alternative correspondence | Rejected | The page states its own convention and the effect of the opposite one, and cites the script in the last subsection. `research-oneelec-surfaces` does not state its correspondence; a sentence about another page's convention would be unsupported. The sign difference has been raised with the owner of that page. |
| R2-F3 | 2 | Label the symbolic checks "tested" in the sense of the proof standard | Rejected | In the standard "proved" means checked by Lean and "tested" means code behavior against independent references. The identities are exact symbolic identities, and the page says plainly that Lean checks none of part 4 and that they were checked symbolically in the library's Wolfram reference. |
| R2-F4 | 2 | Use the label "Candidate" for the surface-law rows | Rejected | As R1-F3 (a repeat). |
| R2-F5 | 2 | Add a sentence that the lithium-dimer figure is the glossary's, with its provenance | Rejected | The caption names the page the figure comes from and gives its computation; the identity with the glossary's figure is a record detail (`FIGURE_CHECK.txt`), not information the reader needs. |

**What it could not check:**

- Lean: it read statements with the proofs removed and an excerpt of the annotations; it did not run Lean, did not see the live
  approvals, and did not see the whole of `annotations.txt` (the copy is older than the approvals of 2026-12-11).
- The Wolfram script: it read `wolfram/checks/ga_selector_checks.wls` and its output, and did not run it.
- The cited works (Hestenes, Takabayasi, Fierz, Doran and Lasenby, Bader): the attributions were compared only with the
  research pages that cite the same works.
- The research pages `research-oneelec-surfaces` and `research-ga-multivector-stress`: it read excerpts of the paragraphs
  that mention the Fierz identities, the polar factorization and the sources, not the whole pages.
- The figure and its numbers, and how the page renders (MathML, the table): it saw the figure collapsed to a label and the HTML
  and text as strings.

**Other reviewers:** none is pending. At the maintainer's decision of 2026-12-11 no review waits for Gemini or Codex. The Wolfram
AI is a weaker reviewer than the one first planned for this page, and its verdicts are the reviews of this record.

## Second read (2026-12-11): Wolfram AI, gpt-5-mini

- **Why:** the first full review read the page before the maintainer's decisions of 2026-12-11 on the standing of the Lean
  statements (headlines 15 to 64: at that time every statement the page named was an approved headline statement, except the first part
  of the surface law; the later rule of 1.11.0 is under "Standing of the named Lean statements") and before the sentences that follow from them. The coordinator asked for a second read of the final text
  with the Gemini review prompt prepared for this page, because the maintainer decided that no review waits for Gemini or Codex.
- **Reviewer and tool:** as in the full review: the Wolfram AI, `LLMSynthesize` through Wolfram AI Access with model gpt-5-mini,
  under Wolfram Language 15.0.1; both rounds went through the review server. It reads the inlined text of one package and
  nothing else.
- **What it was given:** round A: the Gemini prompt for this page in the flat layout of the Wolfram AI packages, with the new
  standing and two added checks (part 5, item 5, and the changes since the first review); 22 files, all inlined (416,827 bytes
  of the 420,000 allowed): the page as HTML and as text, this record as it stood before this section, the Lean statements with
  the proofs removed, the annotation excerpt, the approvals, the proof standard (version 1.5) and the note of the decisions, all
  taken from `dev-1.11.0`, the register, `AGENTS.md`, `STATE.md`, an excerpt of `HANDOFF.md` Part 11, the symbolic script and its
  output, and the pages the prompt names. Round B: a focused read of the three paragraphs that changed after round A, as Before
  and After, with the Lean statements and annotation blocks they cite (10 files). Personal identifiers were replaced by
  generic words in every file sent. The prompt of round A told it to write its findings first, to compare with this record second,
  and not to repeat a finding the record shows as rejected.
- **Rounds:** 2. Round A gave PASS with five non-blocking findings; one was applied. After round A the author compared the
  statements `Open.dirac_continuity` and `Select.zero_flux_limit_moving` with their Lean signatures and found the page's
  sentences too short (the continuity sentence gave no hypotheses; the moving-point limit gave none of its own), and added
  them; with the applied finding, these three paragraphs were read in round B, which gave CHANGES REQUIRED on one finding it
  called blocking. The finding was right and was applied (a hypothesis of the continuity statement). That sentence changed once
  more after round B, and no further round was run. After round B, at the coordinator's instruction, the first item of part 6 was
  rewritten to say that Lean checks the proofs of the angle reduction, the conserved currents and the source of the potential
  (claims 28 to 28c); no Wolfram AI round read that text. The page of this record therefore differs from the page read in round B
  by one phrase and by that rewrite. The Codex review of the same day read the page before the rewrite of part 6 (see the section on it).
- **Verdict:** round A, PASS, no blocking finding, on the page with SHA-256
  `4acff58cea91a9262815c3dd82b355ab483e4f11f575d61d312d2ccf89fd09e3` (commit `ba63916`). Round B, CHANGES REQUIRED, one blocking
  finding, applied. No blocking finding stands. Round A did not report the two omitted hypotheses that the author found
  afterward, so its PASS is not evidence that the hypotheses of every named statement are given; round B checked three paragraphs
  only.

SHA-256 of the files the reviewer read:

| Round | Route | Run (elapsed) | Committed page | Page, HTML as read | Page, text as read | Record or change list as read | Prompt as read |
|---|---|---|---|---|---|---|---|
| A | review server | 2026-12-11T22:14:59 (87 s) | `4acff58cea91a9262815c3dd82b355ab483e4f11f575d61d312d2ccf89fd09e3` | `8a3be714f0377de605e073745dfdbe2f0c345177d78a634560a9a06f33200c03` | `c48793737b1d3ac25326ddc13a145d01f89cd54362fcf6f97ecad322f5b8403f` | `dce9693814281dc0a19d53c3ce4b518b7154f32d2ba4032bd29d91dad11e5f67` (record) | `97b5af457f2659ddb92335e6591ce12c484d91a588da148f732403c63716d6fe` |
| B | review server | 2026-12-11T22:25:31 (85 s) | not committed at the time | not given | `58994343ac646cf6bdde3b11f4eba92ef3445df86935c2955a88cf2ce9d1cf8f` | `96d0aeb61eac34f2096dcb3cc85b79ce17109b337fc61b210c76c31cff0395a0` (change list) | `01f2e3774fbfb7901af7e9ec7b3871168acf6cc55847e0972023306a93b358b0` |

| # | Round | Severity (reviewer) | Finding (the reviewer's words, shortened) | Disposition | Reason |
|---|---|---|---|---|---|
| A-F1 | A | Non-blocking | "It is never negative" should read "nonnegative" | Rejected | A repeat of R1-F2 and R2-F1. The sentence is accurate and says that the density can vanish; the reviewer says it does not consider the earlier rejection wrong. |
| A-F2 | A | Non-blocking | State that the symbolic checks test the library's reference implementation and are not Lean proofs | Rejected | The paragraph says so in these words: "checked by symbolic expansion in the Wolfram Language reference of the library", "These checks verify the algebra", "Lean checks none of this part". A repeat of R2-F3 in other words. |
| A-F3 | A | Non-blocking | "With that hypothesis every peak has a negative definite Hessian": name the hypothesis | Applied | The sentence now reads "With every critical point of positive density nondegenerate, every peak has a negative definite Hessian, so the labels are maxima of J0." |
| A-F4 | A | Non-blocking | The extension of "dyadic form" to the column and 4x4 matrices should be worded for readers who take "dyadic" to mean 3x3 dyadics | Rejected | The sentence says exactly what the word covers there, which is what the maintainer's title requires. The reviewer's replacement says the same in more words and brings back "conventional/matrix" as a second term; "matrix form" was removed on purpose so that part 4 uses one term (claim 32). |
| A-F5 | A | Non-blocking | Add a pointer to the Pauli-reduction argument and to part 5 of `research-dirac-surfaces` after the order estimate | Rejected | The paragraph already says "expectation, not result" and the closing paragraph says that Lean does not check it. A pointer by part number into another page is not the page's way; the page links pages, and part 3 links the page on the Dirac action. |
| B-F1 | B | Blocking | The continuity sentence omits that alpha_k and beta are Hermitian | Applied | Right: the annotation of `Open.dirac_continuity` says "With Hermitian alpha_k and beta and real potentials", and so does the Lean statement. The page now says "with Hermitian matrices alpha_k and beta in real potentials". The same omission in the charge bullet of the action page was repaired too. |

The reviewer found no fault with the other two changes of round B (the labels by peaks, and the limit of large c with the hypothesis of the
moving-point statement).

**What it could not check:** Lean (it read statements with the proofs removed and annotation blocks, did not run Lean, and saw
`approvals.json` without the entries for headlines 16 and 19 to 64, which had not been entered in that file); the symbolic script (it read the
script and its output, and did not run it); the cited works; the figure and the rendering of the page. Round B saw only the three
changed paragraphs with their Lean sources and the page text, not the record.

## Full review (2026-12-11): Codex gpt-6-astra ultra

- **Reviewer and tool:** Codex, model gpt-6-astra, reasoning effort ultra, `codex exec` in a read-only sandbox (no writes, no network),
  started through `build/review-packages/codex_submit.sh` in a scratch copy of the files. It could read the copy and run read-only
  commands, and it was told not to run the Wolfram kernel; it could not run Lean. Run 2026-12-11T22:32:45 to 22:42:45 (10 min), exit
  code 0; its final message (38,343 bytes) is the report.
- **What it was given:** the full-review prompt (the Gemini prompt of this page, with an added independent re-derivation of the mathematics, an audit of
  every citation and a word-by-word comparison of every sentence that names a Lean statement with its statement and annotation
  block); the page as HTML with the figure collapsed, as the full HTML and as text; this record as it stood before the
  second-read sections, which the prompt told it to open only after its own pass; the Lean files of the repository with the
  records of `dev-1.11.0` (`annotations.txt`, `approvals.json`, `axioms.txt`, the proof standard 1.5) and the note of the
  decisions of 2026-12-11; the register, `AGENTS.md`, `STATE.md`, `HANDOFF.md` Part 11, and the pages and records the prompt
  names. It had none of the Wolfram AI reviews. Personal identifiers were replaced by generic words in every file sent. For the selector page the copy also held the four
  newer surface-law modules of `dev-1.11.0`, `CONVENTIONS.md`, `HANDOFF.md` Part 10, the symbolic script and its output (to be read,
  not run) and the library source of the algebra: 182 files, 4.8 MB. The page it read was the page before part 6 was rewritten at the
  coordinator's instruction, and it was asked what part 6 should say about the newer modules.
- **Verdict:** CHANGES REQUIRED: fifteen findings it called blocking and seven it called non-blocking. It also gave a ledger of
  independent re-derivations (the covariance argument, the determination theorem, the coverage and partition statements, the
  Laplacian basin integral, the identities of part 4 derived by hand from the stated conventions, the Fierz identity, the ordering
  of the three fields, the slow-electron algebra), an audit of every Lean name, and an audit of the references. It confirmed the
  positive sign of the pseudoscalar bilinear for the page's stated correspondence and found the page's identities of part 4 correct,
  with the corrections below.
- **Page as read:** SHA-256 of the full HTML `599e044992108ed0dcf5928fed3ec739e385f029a3de826a205339e68ce09dbe`, of the text
  `da015d2b95768f68f76913273fb0436d15243f1b64557432986884f920ab6a7d`; of this record as read
  `7a9599e2bce4c0f347505aa0c667e4917a13fafb913fc068d886bc9aa5f3da21`; of the prompt
  `d320acad39fbc3e521b70b8c0fa668e5f41f3300b5e8ee66f570ec57be62a5c0`; of the report
  `645948b497e88440457422212737aff892157453170a7fa95889be9bcc5ef735`.

The "page now says" cells of this table describe the page after the first round. Where the second round (below), the corrected `HANDOFF.md` or a later change altered a sentence, the second round and the page itself supersede the wording of those cells.

| # | Severity (reviewer) | Finding (the reviewer's words, shortened) | Disposition | Reason |
|---|---|---|---|---|
| C-F1 | Blocking | The additivity claim omits finite indexing | Applied | `Select.Selector.additivity` has `[Fintype I]` and the partition (measurable basins, almost disjoint, covering almost every point). The page now says "finitely many atoms, and their basins do not overlap and cover space up to a set of zero volume". |
| C-F2 | Blocking | The basin-integral claim omits the continuous differentiability of the gradient | Applied | `Tame` includes it. The page now gives a once continuously differentiable, bounded, Lipschitz gradient and the integrability of the Laplacian and of \|grad rho\|/(1 + \|x\|), and no longer says "every basin" without the conditions. |
| C-F3 | Blocking | The finite partition needs distinct labeled points | Applied | `Function.Injective s.nuclei`; the annotation says "distinct labelled points". "Distinct" added. |
| C-F4 | Blocking | "Dirac state" hides the regularity assumptions of `Select.DiracState`; the limiting two-spinor must be twice continuously differentiable | Applied | The page now says what a Dirac state is (two twice continuously differentiable two-component fields and the positions of the nuclei; the Dirac equation is not assumed) and that the limiting two-spinor is twice continuously differentiable. |
| C-F5 | Blocking | The radial-factor claim drops the nonzero-gradient hypothesis | Applied | `covariant_factor_radial` assumes `g` nonzero. At a zero gradient the vector is zero and the factor is not determined; the page says both. |
| C-F6 | Blocking | Angle reduction does not give a single prescribed angle, so the rigidity inference has a gap | Applied in part | Right: the Lean statement gives dependence on the field value, the length of the gradient and the angle, and a condition may use several angles, a range, or restrict `f`. The page now says "depend only on f, the length of grad f and that angle", and gives the rigidity argument as a planned argument for a single prescribed angle, in progress, not checked in Lean and not yet formulated for conditions that restrict more. The reviewer's sentence that rigidity "remains open" was not used as written: the planned statement is the maintainer's, and the page keeps it with the gap stated. |
| C-F7 | Blocking | The conserved-current statement needs its flow assumptions | Applied | The page now says "a complete, continuously differentiable flow with zero divergence", that the case wanted is the current of a stationary state, and that the tameness of a molecular current has not been established. |
| C-F8 | Blocking | "A maximum is a peak" omits positivity | Applied | "A local maximum at a positive value is a peak." |
| C-F9 | Blocking | "Each hypothesis is needed" is not established | Applied | The annotation records counterexamples for four hypotheses only. The sentence now says that. |
| C-F10 | Blocking | The pair (-J0, -j) is called the time and space components of a four-vector, with inconsistent normalization | Applied | The page now says that the charge density is -J0 and the charge current is -j. |
| C-F11 | Blocking | "Other fields ... give other partitions" presents the Gordon and Pauli flows as established partitions | Applied | The page now says "candidate partitions" and that a partition for the Gordon and Pauli flows has not been established. |
| C-F12 | Blocking | The Dirac-action attribution omits the scope of the result | Applied | The scope of `research-dirac-surfaces` is now given: a smooth Dirac eigenstate in a static scalar potential, a fixed regular surface, arbitrary real-amplitude changes at the boundary, the component-gradient ordering of the least-squares form. |
| C-F13 | Blocking | The lithium-dimer census is stronger than the evidence; the computed maxima differ slightly from the nuclear coordinates | Applied in part | `bg-gradient-flows` says "3 attractors and 2 bond points among the points found" and that a grid search does not prove nothing was missed. The page now says "In the computation", "found" and "A search for maxima does not prove that none was missed". The reviewer's second remark is supported by the source table, which gives the maximum at Li at z = 2.52551 and the nuclei at 2.5255. The page now says "a maximum at each nucleus, to the precision of the computation", and its caption says "the computed density has three basins" (the glossary and `bg-gradient-flows` keep "the molecule has three basins"). |
| C-F14 | Blocking | The rest of the product of two relative vectors is the dual of the cross product, I(n x grad f) | Applied | Verified: sigma_1 sigma_2 = -gamma_1 gamma_2 = I sigma_3, so n g = n.g + I(n x g); the script (E3) says so. The page said "the cross product". |
| C-F15 | Blocking | The description of the symbolic checks overstates their scope | Applied | Part of the script runs on samples (A7, A8, B10, D0a, D0b, D9, F1, G1). The page now says that the polynomial identities were checked symbolically and lists what is tested on samples. |
| C-F16 | Non-blocking | Disclose the sign of the spatial current for the stated correspondence | Applied | One sentence: the matrix current is -J^k (script D4). |
| C-F17 | Non-blocking | The slow-electron expectation needs a precise meaning | Applied | The page now says "momentum a small fraction epsilon of mc", "the nonrelativistic expansion suggests", away from zeros of the large component, and that convergence of the surfaces also needs control of the derivatives and of the critical points and basin boundaries. |
| C-F18 | Non-blocking | The plotted Gaussian density is smooth; "together they fill its basin" | Applied | The caption now says that the plotted density is smooth and the exact density of point nuclei has cusps; the sentence on the basin is reworded. |
| C-F19 | Non-blocking | A selector is a flow in the register, and "dyadic form" extends the word | Rejected | The page's rule is stated for a scalar selector field and says so ("a scalar field is built ... called the selector field"). The use of "dyadic form" is the maintainer's title, and the sentence says what it covers (claim 32). |
| C-F20 | Non-blocking | Name the gauge convention of the Pauli spin term | Applied | "A gauge-invariant spin term built from the large component and the kinetic momentum." |
| C-F21 | Non-blocking | "The algebra clarifies which field to take" conflicts with the statement that it does not choose | Applied | In the maintainer's structure: "The algebra clarifies the relations among the fields to choose from, and it adds nothing to the surface." |
| C-F22 | Non-blocking | Written formalizations are not approved results; do not extend "Lean checks the proof" to the newer modules without a verified build | Applied in part | The reviewer read part 6 before the coordinator's instruction. The page now says "Lean checks the proof", not "proved in Lean", for the angle reduction, the conserved currents with the Jacobian of the flow, and the source of the potential, names the statements, says that none is approved and that the automatic check of the axioms they use has not yet been run on them. Checked by the author: the four modules, `AimLiouvilleFlow.lean` and the other imports contain no `sorry`, `admit`, `native_decide` or `axiom` (searched in `dev-1.11.0`), and their `.olean` files are in `lean/.lake/build` of the main checkout (built 2026-12-11 at 21:04). A compiled module shows that the statements were accepted; that no axiom is added is what the pending axiom check will show. The wording "Lean checks the proof" rests on the coordinator's instruction, not on a decision of the maintainer. |

Part 2 of the report (disagreements with the record) was acted on as follows: the overview "What the page claims" no longer counts the
first part of the surface law among what is proved; claim 50 now says that the rest of the product is the dual of the cross product;
point 12 no longer says that the script proves the exact minimum identity (the script tests it on sampled spinors, D9); claims 5, 9,
11, 16, 18, 21, 24 to 27, 36, 46 and 51 carry a note of the correction. Its remark that claim 42 does not show which dictionary
`research-oneelec-surfaces` used is right and is the sign question already passed to the owner of that page.

**Changes after the Codex review** (not read by Codex; the Wolfram AI read the text that followed, see "Focused read of the final text"): the twenty-one findings applied or applied in part changed the text of
parts 1 to 4 and 6 of the page (listed above), and the nine rows of surface-law statements in the table of part 7 stay as they were.
The citations were audited by the reviewer: Bader (1990), Hestenes (1966) confirmed from its knowledge; the others consistent with
the research pages only; no bibliographic correction was proposed.

**What it could not check:** a fresh Lean build or the compilation of the four newer modules, a rerun of the Wolfram script, the
cited works and their passages, the auxiliary center-stable-manifold proof behind the coverage statement, the raw lithium-dimer
calculation, and the molecular satisfaction of the hypotheses.

**Second round** (a confirmation read of the changed page, the last round). Codex read the page after the first round's changes and
after the rewrite of part 6, with the same package and a preface asking it to review the whole page again before opening this record.
Run 2026-12-11T22:56:47 to 23:06:01 (9 min 14 s), exit code 0; the report has 30,669 bytes (SHA-256
`3dc149ee3c95d76ff65c03b1fcfeb4851236136588f8d5d30eb419ec8997cd39`). SHA-256 of the full HTML as read
`38b992f7d791fb887ed6157231859d78b566bd82e01bc2829fe165c4a9dfd68a`, of the text
`7db98401d9fa600916bf7eff15928d853b89ea2304a04fa775ff29f89bf259a5`, of this record as read
`b501a5db278caf735d5846c8b0a960ec9363dc4427e44ac101b284e6534010e0`, of the prompt
`05b2fe568be266cc40e568c83e189be7506cf71c1e295674c6f595068d678ed8`. Verdict: CHANGES REQUIRED, eight findings it called blocking
and none non-blocking. It found each of the first round's changes resolved, with the exceptions below, and gave a fresh ledger of
re-derivations. The author applied the errors of mathematics, quantifier, attribution and the hypotheses that change a claim, and
started no third round.

| # | Finding (the reviewer's words, shortened) | Disposition | Reason |
|---|---|---|---|
| C2-F1 | The Maxwell-source statement omits that the variation chi is continuous and real, and the natural units | Applied | The page now says "in natural units", "along a continuous real change chi of the time component of the potential" and that the derivative is the integral of chi times -q psi-dagger psi. |
| C2-F2 | "Two reflections" is not right in general (a single reflection or none may suffice), and the angle at a zero gradient is a convention | Applied | The page now says "at most two reflections" and that the angle is taken to be a right angle at a zero gradient. The reviewer's example, (e1, e2) to (e1, -e2), needs one reflection. |
| C2-F3 | The summary of the action page overstates it: overdetermination is a count, and nonstationarity needs the chosen representative and the arbitrary normal displacement | Applied | The action page no longer claims overdetermination (the count is withdrawn in `HANDOFF.md` on `dev-1.11.0`), and the selector page now says "almost everywhere" and "the conditions of the free-boundary problem". |
| C2-F4 | The opposite correspondence also reverses the spatial components of the matrix current, which the page now states | Applied | Right: conjugation by Gamma^0 takes the column (L, S) to (L, -S). The page now says "and of the spatial components of the matrix current, and of nothing else used here". |
| C2-F5 | "The maximum is an attractor" is unconditional, but a maximum need not attract a neighborhood (the shell) | Applied in part | The page keeps "attractor" as the project defines it (a maximum at which paths end) and adds that a basin need not contain a neighborhood of its attractor and that part 5 states where that is needed. |
| C2-F6 | The density hypotheses give L(Omega) = 0 but not finite kinetic energies, so K = G needs the kinetic energy density to be integrable | Applied | Verified: for psi = exp(-\|x\|^2/2) exp(i exp(\|x\|^2)) the density is Schwartz and G is not integrable. The page now says "where the kinetic energy density is integrable over the basin". |
| C2-F7 | The lithium maxima are at 2.52551, not at the nuclei (2.5255) | Applied | The reviewer is right and the first reason of C-F13 is withdrawn. The page now says "a maximum near each nucleus". |
| C2-F8 | A point nucleus gives a cusp in a nonrelativistic density but a singular Dirac density | Applied | The page now says "Point nuclei give cusps in nonrelativistic densities and can give singular Dirac densities", and "how J0 behaves at a point nucleus". |

Its audit of the first round: all dispositions held; C-F6 (rigidity restated as unfinished), C-F13 (the coordinate objection) and C-F16
(the signed current, which exposed C2-F4) were the open points. It disagreed with the record on claims 8, 9, 28a, 28c, 33, 36, 42, 50 and
on point 1 (the later surface-law statements are also unapproved); these are corrected below. It raised nothing about the standing of
the 31 named statements.

**After the second round** the changes of C2-F1 to C2-F8 were made. Codex has not read them, because its quota ended; the Wolfram AI
(gpt-5.4) read them in the focused read below.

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
  23:20:08 although the waiting script had been stopped), and the same package, rebuilt with the stricter removal of paths and
  names, was submitted with gpt-5.4 (round A, below). Round B was submitted with gpt-5.4 only. No run failed, so nothing was resubmitted
  with gpt-5-mini after an error. Each answer is short (14 s to 26 s); none ran Lean, the build or a script.
- **What it was given:** round A: the prompt; the 10 changed paragraphs and list items of the page since the second Codex round (Before
  and After); the final text of the page and of the action page; the gradient-flow page; the register of postulates; the proof standard;
  the output of the symbolic check; the Lean statements of the four later surface-law modules with the proofs removed and their
  annotation blocks; the writing rules (`AGENTS.md`): 11 files, 177,347 bytes. Round B: the prompt; the 31 changed blocks since round A
  (Before and After); the final text of the page and of the action page; the list of the 17 recorded statements by name and headline
  number (`recorded-approvals.txt`, written for the read, without the approvals file); the writing rules: 6 files, 118,355 bytes.
- **Round A, gpt-5-mini (before the change of model):** PASS, nine non-blocking suggestions. SHA-256 of the output
  `be68f062a8520a96b6ad6aa5ea0cf72f1be921d54eb6bd5f9bdb73357fdec9bb`; of the text of the page as read
  `6074de8d3e620024b5aca34edb25a7c631bed73fbd44d52bc0951ecb08dd4d53`, of the changes
  `dfbcd2622764e455bb5c7dfc9dfafd953f2517cf3fb405b77e0383766cd1cd8d`, of the prompt
  `550a2de304030fcb8274d013344c1ca734d245f48858909d4a4df7e2df160531`.
- **Round A, gpt-5.4:** run 23:25:28 (14 s), CHANGES REQUIRED, one blocking finding and one non-blocking. SHA-256 of the output
  `305740bf0c3a7dfc2d5ad7f7f4450cd503dfd528bc1e33870e5fd2e8860bd41b`; of the text of the page as read
  `e17ac035f0107dbe74c16cd9dc736e588735c9a387a9e79354dba5fd32df3ee8`, of the changes
  `e61459e26eb209a117cb790015e374873afb255ac1267d88114ed2346542aefd`, of the prompt
  `6ea2cce38480e42ae76ee9b9b2cb4acc7fdf1d7512f8e550b6a34a97269907ff`. It did not answer the numbered checks of the prompt, and reported
  nothing on them.
- **Round B, gpt-5.4:** run 23:35:54 (26 s), PASS, no finding, with an answer to each of the five checks (the proof-status rule over
  the whole page and the table of part 7, the status changes against the mathematical claims, the heading, lede and introductions,
  the item on the full action against the action page, and contradictions). SHA-256 of the output
  `6bb60b550686b4203a099afc591cfb21954f5f118f68424538b7ec00662489d2`; of the text of the page as read (the final page)
  `2b1f247bfd41e366b99a8244beaa247cff8f0a758c720b60d7edbe3c03d694cc`, of the changes
  `fda12dea5743b729aa71ab687c3bf877bffa31ecee0365a2b29196848d2d9c6d`, of the prompt
  `87627ae81918158dc6518b1d8a73d641e8736b461dda37d088c867aa0fc3bca5`, of the list of recorded statements
  `3b37cf120e7f4011697b3f353f837fac07d4b0372c2b77e127c5834b4926514a`, of the text of the action page
  `40e32d95417bdecdc5dd8f1d1f3b363b4ed267992349c23e069f128740ed8611`. The page of this record has the SHA-256 at the head of the
  record; round B read its text edition.

| # | Round, model | Finding (the reviewer's words, shortened) | Disposition | Reason |
|---|---|---|---|---|
| W1 | A, gpt-5.4, blocking | The item "The full action" of part 6 says that the conditions of the free-boundary problem "are described" on the action page, which can be read as claiming more than that page supports (it distinguishes two classes of variations and plans a Lean statement for free field values only) | Applied | Right. The item now says that the action page "derives that a surface on which E^2 exceeds B^2 almost everywhere is not stationary under the full action, and states the conditions of the free-boundary problem for two classes of variations. Neither is proved in Lean." |
| W2 | A, gpt-5.4, non-blocking | The comma after "problem" splits the subject from its verb | Applied | The sentence was rewritten with W1. |
| W3 | A, gpt-5-mini, non-blocking | The lemma of the lithium sentence and of the other additions should be cited, or the terse wording of part 1 on the attractor and its basin made more explicit (F1, F2, F3, F7) | Rejected | Requests for more detail or for another register code; the page cites a statement only where Lean states it, and the writing rules forbid a code that stands alone. |
| W4 | A, gpt-5-mini, non-blocking | F4: say which bilinears change sign under the opposite correspondence | Rejected | The page says what changes ("this bilinear and the spatial components of the matrix current, and nothing else used here"); a list of what does not change is not needed. |
| W5 | A, gpt-5-mini, non-blocking | F5: say that two reflections suffice | Rejected | The page says "at most two reflections", which is exact. |
| W6 | A, gpt-5-mini, non-blocking | F6: the statement of the potential source has the hypotheses that the matrix at the time index equals gamma0 and that gamma0 squares to the identity | Applied in part | Right: `hasDerivAt_diracAction_timeComponent` assumes `γ0 * γ0 = 1`. The page now says "in the frame whose time index carries γ0, a matrix that squares to the identity". |
| W7 | A, gpt-5-mini, non-blocking | F8, F9: cite the register entries for point nuclei and the frame | Rejected | The pages name postulates and theorems by name and do not use register codes. |

The reads gave no finding on the status wording that changed with the rule of 1.11.0; round B found the five
recorded statements the only ones called proved, and the five rows of the table of part 7 the only ones "Approved headline statement".
Its answer is as good as the list of 17 statements that it was given.

**After the focused reads** the author made four corrections that no reviewer has read: part 3 now says "Part 6 says how little of this
Lean checks" (it said "is proved"); the introduction of part 5 says "Five statements named on this page are approved and recorded"
(`Basins.shell_not_covered`, one of the five, is named in part 1 and not otherwise in part 5); the introduction of part 6 says "The
following are not established" in place of "not proved in the sense of part 5, which asks for an approved statement", which fourteen
statements of part 5 no longer meet; and the standing of the fourteen is "Lean checks the proof; the statement is not yet approved" in
place of "...not yet recorded as approved", which the author took to say that an approval exists and is not entered (dev's words for
such a statement are "not yet recorded", of the glossary's headline 33; the proof standard has "Only approved headline statements may be
cited on the site as proved" and no state between reviewed and approved). The changed page has the SHA-256 at the head of this record.

## Findings and resolution

The Wolfram AI full review, the second read, the Codex review and the focused read of the final text (2026-12-11), and what was done with each finding, are in the sections above and below.

## Verdict

Wolfram AI, 2026-12-11: the full review gave PASS in round 2, with no blocking finding, on the page with SHA-256
`890ff0ea760a7718d56e8f0a5c813ab66e417bebf1e151aa2be921e534d87def`. The second read gave PASS in round A on the page with SHA-256
`4acff58cea91a9262815c3dd82b355ab483e4f11f575d61d312d2ccf89fd09e3`, and a focused round B found one blocking point, which was right
and was applied. No blocking finding stands. The page of this record differs from the page read in round B of the second read by the changes made since, which
the later sections of this record list. Codex gpt-6-astra ultra, 2026-12-11: CHANGES REQUIRED on the page with SHA-256
`599e044992108ed0dcf5928fed3ec739e385f029a3de826a205339e68ce09dbe` (fifteen blocking findings, seven non-blocking); twenty-one applied or
applied in part, one rejected. A second round on the changed page (a different text, SHA-256 of the full HTML
`38b992f7d791fb887ed6157231859d78b566bd82e01bc2829fe165c4a9dfd68a`) gave CHANGES REQUIRED with eight more blocking findings, seven applied and one in part. A third Codex
round could not run (quota, until 2026-12-18 22:23). The Wolfram AI with gpt-5.4, 2026-12-11, read the changes made after the second
Codex round (round A, text SHA-256 `e17ac035f0107dbe74c16cd9dc736e588735c9a387a9e79354dba5fd32df3ee8`): CHANGES REQUIRED, one blocking
finding (the summary of the action page in part 6), which was right and was applied, and one non-blocking finding, applied; a
gpt-5-mini read of the same changes, made before the change of model, gave PASS with nine non-blocking suggestions, one applied in
part. Round B, on the final page after the change to the proof-status rule of 1.11.0 (text SHA-256
`2b1f247bfd41e366b99a8244beaa247cff8f0a758c720b60d7edbe3c03d694cc`), gave PASS with no finding.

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

- **The rule:** the maintainer approved the remaining Lean statements, so all 67 headlines are recorded in `lean/approvals.json`. "Proved in Lean" is used for exactly those 67 theorems and "Lean checks the proof" for every other Lean statement. Of the 36 statements that the page now names, 22 are among the 67 and 14 are not (all of them statements of the surface law). The page said 5 before.
- **Changed in the page, statement by statement** (name, headline number in parentheses, and the wording):
  - Part 1, additivity: "(Lean checks the proof for a selector with this property: ...)" now reads "(proved in Lean for a selector with this property: ...)". `Select.Selector.additivity` (46).
  - Part 2, the integral of the Laplacian over a basin: "Lean checks the proof that the integral of the Laplacian over a basin vanishes when ..., and that it vanishes for every basin of a density of Schwartz class" now reads "It is proved in Lean that ...". `BasinInt.basin_integral_laplacian` (25) and `BasinInt.schwartz_basin_integral_laplacian` (29).
  - Part 3, the continuity equation: "(Lean checks the proof: ...)" now reads "(proved in Lean: ...)". `Open.dirac_continuity` (24).
  - Part 4, the cross-reference: "part 6 says that Lean checks the proof of only a pointwise statement about the limit of large c" now reads "part 6 says that only a pointwise statement about the limit of large c is proved in Lean". `Select.zero_flux_limit` (48) and `Select.zero_flux_limit_moving` (49).
  - Part 5, the determination theorem: "Lean checks their proofs" now reads "Both are proved in Lean" (`Determination.mem_iff_mem_basin` (36) and `Determination.ae_mem_iff_mem_basin` (33)); "Lean checks the proof (Determination.basin_meets_hypotheses)" now reads "This is proved in Lean (...)" (16).
  - Part 5, the chain for J0: "Lean checks the proofs of both statements" now reads "Both statements are proved in Lean" (`Bridge.j0_eq_density` (31) and `Select.contDiff_j0` (47)); "Lean checks the proof (Basins.ae_basin_peak)" now reads "This is proved in Lean (...)" (30); "whose proof Lean checks" now reads "is also proved in Lean" (`Determination.j0_atom_determined`, 22); "Lean checks the proof (BasinInt.j0_allPeak_partition)" now reads "This is proved in Lean (...)" (28). The statements that already said "This is proved in Lean" (`Basins.j0_partition` (14), `Determination.j0_selector_atom_determined` (17), `Basins.ae_basin_max_of_morse` (9), `Determination.ae_unique` (15), `Basins.shell_not_covered` (10)) are as they were.
  - Part 6, the introduction and the bullet on the limit of large c: "Lean checks the proof of only a pointwise statement" now reads "only a pointwise statement is proved in Lean" (48 and 49).
  - Part 5, the introduction: "Five statements named on this page are approved and recorded: ... For every other statement named in this part, Lean checks the proof and the statement is not yet approved. For the first part of the surface law, the statement also awaits the maintainer's approval." now reads "Twenty-two statements named on this page are approved and recorded: [the 22 names, in the order of the table]. For every other Lean statement named on this page, Lean checks the proof and the statement is not approved."
  - Part 7, the paragraph and the table: "Five statements in the table are approved. For every other statement except those of the surface law, ... not yet approved. For the first part of the surface law, ... awaits the maintainer's approval. For the later parts of part 6, ... not approved." now reads "Twenty-two statements in the table are approved. For each of the other fourteen, all of them statements of the surface law, Lean checks the proof and the statement is not approved." Each row of the table was set against `lean67.txt`: the 22 rows of statements among the 67 read "Proved in Lean; approved headline statement" (16 rows changed from "not yet approved" or "awaits the maintainer's approval", 5 from "Approved headline statement", 1 new); the 14 other rows read "Lean checks the proof; the statement is not approved" (`SurfaceLaw.flux_iff_of_parallel` changed from "awaits the maintainer's approval"; four rows are new: `SurfaceLaw.angle_eq_pi_div_two`, `SurfaceLaw.exists_two_regions_of_angle`, `SurfaceLaw.level_surface_not_determining` and `SurfaceLaw.invariant_of_zero_flux`). The table has 36 rows.
- **Changed in the page, the surface law** (the coordinator's instruction of 2026-12-12, after `SurfaceLaw.surface_law` (67) was approved): the earlier text called the law "planned", said "The wording is not final", said that "The rigidity part is in progress" and "It is not checked in Lean", and said that the axiom check had not yet been run on the surface-law modules. `SurfaceLawMain.lean` states and proves a formal version, and the full checker has run on the modules (`lean/axioms.txt` of the development branch, generated 2026-12-12 01:41, lists the seventeen `SurfaceLaw` statements named on the page with only `propext`, `Classical.choice` and `Quot.sound`; the copy of this branch lists three of them). The passage was rewritten without a claim beyond the approved plain words of `lean/annotations.txt` (`plain`, `assumes`, `not` of headlines 65, 66, 67 and the supporting definitions):
  - Part 5, the subsection "The first part of the surface law" is retitled "The surface law" (the anchor `surface-law` is kept; part 3 refers to "the surface law of part 5"). Its first paragraph says that of the three statements of the covariance part two are proved in Lean (`SurfaceLaw.covariant_parallel` (65) and `SurfaceLaw.covariant_factor_radial` (66)) and that for the third (`SurfaceLaw.flux_iff_of_parallel`, not among the 67) Lean checks the proof and the statement is not approved; the definition of a covariant rule is the one of the annotation (every linear isometry; in finite dimension, every rotation and reflection). The two paragraphs on covariance and on the limits of the covariance statements are as they were.
  - Part 5, four new paragraphs: the statement of `SurfaceLaw.surface_law` (67) in the plain words of its annotation (a boundary condition that is a relation of the field value, a gradient and a unit normal; covariant and two-sided; one prescribed angle function that is continuous with values in [0, π/2] on positive arguments, with the formula |n·g| = cos α |g|; dimension at least two; determining on a class of fields that contains every Gaussian A exp(−Σ x_i²) with A > 0; then the condition is the right angle, and every atom of a marked point of a tame density agrees with the basin up to volume zero, for every tame density whether or not it is in the class); the terms (determining, tame density, admissible region, regular frontier, atom, marked point, basin) in the plain words of the annotations of `Determining`, `TameDensity`, `IsAdmissible`, `IsAtom` and of the module `SurfaceLawRegion`; and the limits of the statement from its `not` line (it does not show that atoms exist, that a real boundary condition has the assumed form, that the hypotheses are minimal or that a peak is a local maximum; covariance and two-sidedness are assumed for all arguments and are not used by the proof; the Maxwell-source principle is not part of it).
  - Part 6, the first bullet "The rest of the surface law. The planned statement is this ..." is retitled "The surface law: supporting statements and later parts" and its lead-in now says that Lean checks the proofs of statements on angle reduction, rigidity, conserved currents and the source of the potential, that none of them is approved, and that the parts on the full action are not checked in Lean. The axiom clause and "The rigidity part is in progress" are gone with the old lead-in, and so is the closing sentence "The limits of the planned statement ..." (its content is in part 5).
  - Part 6, rigidity: the paragraph "The planned argument ... The argument is in progress. It is not checked in Lean" is replaced by what Lean checks. `SurfaceLaw.angle_eq_pi_div_two` (rigidity for a continuous angle), `SurfaceLaw.exists_two_regions_of_angle` (the counterexample for an angle that is below a right angle at one pair of positive values) and `SurfaceLaw.level_surface_not_determining` (the balls of radius 1 and 2 for the angle zero) are named, each with its hypotheses and dimension, and each "Lean checks the proof", none of the three is among the 67. The sentence "The surface law of part 5 uses the first of them" is true of `surface_law` (its proof calls `surface_law_of_angle`, which calls `angle_eq_pi_div_two`). The remark that conditions with several angles or a range, or that restrict more than the angle, are not covered stays.
  - Part 6, zero flux and invariance: "That a region bounded by a surface of zero flux is invariant is not shown" is false under conditions that `SurfaceLaw.invariant_of_zero_flux` (the zero-flux bridge, not among the 67) states, so the bullet now gives the conditions (a tame field; a region that is the interior of its closure; a frontier regular off a set S; zero derivative of every defining function along the field; the points whose orbit meets S form a set of volume zero) and the conclusion (no solution, followed in either direction of time, enters or leaves the region), says "Lean checks the proof of it under conditions on the region" and "The statement is not approved", and keeps "is not shown in general". The sentence in part 5, "That converse is not shown", now reads "Part 6 states the conditions under which Lean checks that converse."
  - Part 6, a new bullet "The existence of atoms" and the last sentence of part 7: "This page stays in review until the surface law is settled." is replaced by "What remains open for the surface law is the existence of atoms for general basins, which needs regularity of basin boundaries." The bullet says that the surface law does not show in general that an atom exists for a given density and peak, that existence for the basin of a peak needs the frontier of the interior of the closure of the basin to be regular off a set of zero area, and that this regularity is not shown for any density (the register of postulates records the regularity of basin boundaries as an open item, entry F4). It makes no claim that Lean proves existence in any case (`SurfaceLaw.isAtom_univ` and `SurfaceLaw.isAtom_regularizedBasin` are not named).
  - Part 6, the Maxwell source: "The planned statement is that this source forces f = J0" now reads "A further statement is planned: that this source forces f = J0", because "the planned statement" referred to the paragraph that is gone.
- **Not changed:** the nine statements of the angle reduction, the conserved currents, the Jacobian and the source of the potential keep "Lean checks the proof" and "not approved" (`SurfaceLaw.exists_isometry_of_gram_eq`, `SurfaceLaw.CovariantCondition.exists_factor_angle`, `SurfaceLaw.measurePreserving_flow`, `SurfaceLaw.volume_basin_eq_zero`, `SurfaceLaw.not_partition_of_divg_eq_zero`, `SurfaceLaw.divg_current_eq_zero_of_stationary`, `SurfaceLaw.not_partition_of_stationary_current`, `SurfaceLaw.jac_flow_eq_one`, `SurfaceLaw.hasDerivAt_diracAction_timeComponent`: none is among the 67); the bullet "The full action" (edited earlier today; "Neither is proved in Lean": no Lean statement); the lede, the description, the title of part 5 ("What Lean checks": part 5 still names `SurfaceLaw.flux_iff_of_parallel`, which Lean checks and which is not approved) and the identifier `proved` of its section; "Lean checks none of this part" and "Lean does not check these statements" in part 4; the bullets "Molecular states", "The frame" and "The postulate"; the sentence of part 3 "the surface law of part 5 narrows that step and does not close it", which stays true.
- **Review:** these edits are read by a focused pass (the section "Focused read of the sweep commits (2026-12-12)" below). The rewritten surface-law passages had their own read, described in the next section. The status in `site.json` is not changed (the page is not registered there).

## Focused read of the rewritten surface-law passages (2026-12-12): Wolfram AI, gpt-5.4

- **Reader:** Wolfram AI, gpt-5.4 through Wolfram AI Access (LLMSynthesize, review server, Wolfram Language 15.0.1), 2026-12-12, two rounds. Packages and reports: `build/review-packages/sweep-2026-12-12/L1-selector/` (git-ignored; folders `round1` and `round2`, reports `report-round1.md` and `report-round2.md`). No package carried a personal name, an e-mail address, a home path, the approvals file or `STATE.md` (scan: 0 hits). Codex was not called (quota until 2026-12-18 22:23).
- **Scope:** the new text of parts 5 to 7 of the page (with the table), its old text and the paragraph-by-paragraph changes; the three annotation blocks of the headlines (`SurfaceLaw.covariant_parallel`, `SurfaceLaw.covariant_factor_radial`, `SurfaceLaw.surface_law`: `plain`, `assumes`, `not`, `headline`), the annotations of the definitions they rest on and of the supporting statements named in the new text; the Lean source of the statements and of the definitions (proofs cut where long); the register entries F1, F4, F5; the list of the 22 approved and the 14 other statements. This is a read of the rewritten passages and of the proof-status wording of parts 5 to 7; it is not a full read of the page, and the earlier reads in this record stand for the text that these changes did not touch. The reader could not run Lean.
- **Round 1 (run 02:14, 31 s): CHANGES REQUIRED.** Four blocking findings and three advisories. Clause by clause, the statement of the surface law was CONFIRMED as exact (the form of the condition, covariance, two-sidedness, the angle function, the formula, dimension, the class of Gaussians, both conclusions, no claim of existence, minimality or use of covariance); checks 3, 4, 5 and 8 CONFIRMED (the covariance statements, rigidity, zero flux and invariance, stale sentences); checks 1, 2, 7 and 9 NOT CONFIRMED because of the blocking findings; check 6 (existence) CANNOT CHECK. Dispositions: (1) "countably many critical points where it is positive" in the definition of a tame density: REJECTED as to content, because the Lean set `criticalSet` is the set of critical points at positive density and the excerpt of the round did not contain its definition; the words were changed to those of the annotation, "at positive density". (2) "when it is the interior of its closure, so that it is open, contains a, ...": the clause could be read as introducing the later conditions as consequences; APPLIED ("when four things hold: ..."). (3) "The basin of a is the set of points whose paths of steepest ascent end at a": APPLIED ("from which a path of steepest ascent of f ends at a"). (4) "For every other statement named on this page": APPLIED ("every other Lean statement"). Advisories: "for every argument" became "for all arguments"; "Some are planned or open" became "Some remain open, and some are planned"; the wording of "peak" is a sentence this change did not touch (no change). Check 6: "the basin" became "the interior of the closure of the basin" and "does not show in general" was added, because `SurfaceLaw.isAtom_univ` gives an atom for a field whose peaks all equal the marked point; `criticalSet`, `isAtom_univ` and `isAtom_regularizedBasin` were added to the Lean excerpt.
- **Round 2 (run 02:16, 13 s): PASS.** All five checks CONFIRMED: the eight dispositions, the changed sentences against the Lean definitions and annotations, the existence bullet and the last sentence of part 7 against `isAtom_univ`, `isAtom_regularizedBasin`, the `surface_law` annotation and the register, the proof-status wording (the counts "Twenty-two" and "fourteen", the list of 22 names, the 36 rows), and the writing rules. One advisory: "The basin of a is the set of points from which a path of steepest ascent of f ends at a" is a looser paraphrase than the Lean definition (a trajectory of the gradient field that tends to a); it uses the words of part 1 (path of steepest ascent, ends at) and was not changed.
- **Final state:** no blocking finding is open on the text read. The status in `site.json` is not changed (the page is not registered there).
- **sha256 of the page that the edits give** (the script `edit_selector.py` applied to the page at `dff087b98f2f4f3b7f5ad5547414ec7a68eed48d642a944c55d63b8ceed5cc33`): `720ec612013b30977a454d2d5d85c01adb40f229ad227408d731457b03d19cf0`. sha256 of the text of parts 5 to 7 that round 2 read: `503abfec3c0ef6b50e77fe9fa50d46faa207d71d5fd27e07d79ba139a1e48458`; of the prompts: round 1 `74cbc4befed987863338afa58d85528f00a2aed31680658aef402eba82ab1dc9`, round 2 `7f194b514fed8e704d90695a7b6e9df21fdd21ee9445e5dd0224005cab2f149f`.
- **Could not check:** the reader could not run Lean or open repository files that the package did not inline, and could not verify the file paths named in part 7 beyond the text of the package.

## Focused read of the sweep commits (2026-12-12)

- **Reader:** Wolfram AI, gpt-5.4 through Wolfram AI Access (LLMSynthesize, review server, Wolfram Language 15.0.1), 2026-12-12; one package for each group of sweeps. Packages and reports: `build/review-packages/sweep-2026-12-12/` (git-ignored; folders `round1` to `round4`, `reports`). No package carried a personal name, an e-mail address, a home path, the approvals file or `STATE.md` (scan: 0 hits). Codex was not called (quota until 2026-12-18 22:23).
- **Scope:** the change of each sweep in its context (word-level difference of the page text), the passages of the whole site on the same subject (coverage lists), and the rule the change must meet. This is not a full read of the page: the earlier reads in this record stand for the text that these changes did not touch. A round counts as read only for the text of its package.
- **Commits read:** b552079 (sweep 5); 5005a99 (sweep 11: the proof-status rule).
- **Rounds and findings:**
  - **Package P3 (sweep 5), three rounds (runs 01:10, 01:20 and 01:24).** In each round the reader found the full-action bullet of this page ("a surface on which E² exceeds B² at almost every point of the surface is not stationary under the full action") aligned with the project's statement, and listed no finding on this page. The package's findings concerned the Dirac surfaces page and the hub (see their records).
  - **Package P6 (sweep 11: the proof-status rule of 1.11.0, 67 approved statements), one round (run 02:21): CHANGES REQUIRED, two blocking findings, both on the selector page, and four advisories.** The reader found every new "proved in Lean" on the changed pages to be a statement among the 67 (names only, from `lean/approvals.json`), every statement not among them left at "Lean checks the proof", no window of the whole site (audit of all pages) in which a statement among the 67 is still called supporting or not approved or one outside them is called proved, the counts and lists consistent (22 approved statements in the first table of the action page and in the selector page's list, 14 others on the selector page; 14 statements in the table of the Lean page), and no changed sentence stronger than the plain words, assumptions and limits of its statement. Blocking 1: a sentence of part 6 said "Lean checks the case of one prescribed angle ..." (SurfaceLaw.angle_eq_pi_div_two, not among the 67), and the rule's wording is "Lean checks the proof"; applied: "Lean checks the proof of the case ...". Blocking 2: the sentence on zero flux and invariance (SurfaceLaw.invariant_of_zero_flux, not among the 67) is conditional, but the reader could see only windows of the page and asked that the conditional scope be explicit wherever the converse is mentioned; applied: "Lean checks the proof of it only under the conditions on the region that follow"; the other mention, in part 5, already refers to part 6 for the conditions. Advisory 3: "Part 6 says how little of this Lean checks" made specific (applied: "Part 6 says which part of this is proved in Lean"). The follow-up changes were made in the commit of the sweep and were not read again.
- **Final state:** no blocking finding is open on the text that these commits changed, apart from the follow-up wording after the proof-status read where it is named above, which was not read again. The status in `site.json` follows the table that the maintainer accepted (`reviews/site-merge-2026-12-12.md`).
- **sha256 of the page after the last commit read:** `aeefee619cbc786c2e5c118b8e0548f160c7d94bce3cc0b17f9aa5553823bf37`.
- **sha256 of the prompt of each round:** P3: `a6fe35e34836f7ca8e9c7399f7d3363962d487a59e711b051543c3facba8cc33`, `78810e7a5fb8875bec9096e1e9eb4b528c47e63a905b8d10d0426c26e13ad557`, `fa80373d1644bf7a29fc277dffcd789c001761bb54fa4b6fcc298a233f3cb7c0`; P6: `6440ba0ac4ba310e0a6b4ebc5cb57c34bc7534f6ca1bf7a0ede7ad1a454708a0`.
- **Could not check:** The reader could not run code, open links or read files that the package did not inline. The reader could not open `wolfram/InterrogateHorizonsLChem.wls`, Lean files or other repository files that the package did not inline. The reader could not run Lean, the site builder or the audit scripts, and could not open files that the package did not inline (the page sources, `lean/approvals.json`, `lean/annotations.txt`, `lean/axioms.txt`); it recounted the selector table from the changes and the preparers' tables, not from the page.

## Full review (2026-12-12): Wolfram AI gpt-5.4

- **Reader and text:** Wolfram AI, gpt-5.4 (review server), 2026-12-12; readable text sha256 `9f37f23ae89c0430702bea5e939a4c2c18f03847a592890e93465c5e587931dc`; page source sha256 `aeefee619cbc786c2e5c118b8e0548f160c7d94bce3cc0b17f9aa5553823bf37`. The package held the page text, the glossary text, the Lean statements (the approved names, the words of the 67 headlines, the proof standard, `SelectorDetermination.lean`), the register of postulates and the rules; no data files, no source excerpts, no earlier review.
- **Verdict as returned:** CHANGES REQUIRED (1 finding, marked blocking). **Re-derived:** the gradient-flow and zero-flux statements, additivity, the continuity equation, the geometric-algebra identities of part 4 (canonical form, J = ρ₀v, the table, both inequalities, the large-minus-small-component statement) and the summary of the determination theorem in part 5 against the Lean statements; one error claimed (below). **Numbers:** the counts "Twenty-two" and "fourteen" agree with the table of part 7 and the approved-name lists; the lithium-dimer figure numbers (5.051 bohr, three basins, two interatomic surfaces) could not be traced (no data file in the package; the record of 2026-12-11 sources them to the page `bg-gradient-flows` and the glossary's figure, not retraced here). **Citations:** the Lean and register statements match their files; Bader 1990, Doran and Lasenby 2003, Fierz 1937, Hestenes 1966, 1967 and 1973 and Takabayasi 1957 could not be checked (no source excerpts). **Not checked:** the figure, links, `wolfram/checks/ga_selector_checks.wls`, repository-file claims, bibliographic details.
- **Findings and dispositions:** 1. [blocking] Part 4, "Three readings of one spinor": the sign of "(J⁰)² − |J|² = |j|²/c² is not negative" is said to be reversed. Rejected: with the signature (+, −, −, −), J⁰ = J·γ₀ and a spatial part of length |j|/c (part 4), J·J = (J⁰)² − |j|²/c²; the table defines |J| = (J·J)^{1/2}, so (J⁰)² − |J|² = |j|²/c² ≥ 0 as written (canonical form: ρ₀² cosh²η − ρ₀² = ρ₀² sinh²η). The reader's "replacement text" is identical to the page text.
- **Focused read** (gpt-5.4, readable text sha256 `9f37f23ae89c0430702bea5e939a4c2c18f03847a592890e93465c5e587931dc`, unchanged; page source sha256 `aeefee619cbc786c2e5c118b8e0548f160c7d94bce3cc0b17f9aa5553823bf37`, unchanged; the package held the rejection R1 and an empty difference): PASS. R1: the reader found that the finding does not hold (the sign is correct as written); no finding. It could not run Lean or the symbolic script.
- **Status:** passed (the last read of the current text has no blocking finding). Edits: 0; the page is byte-identical to the one read.
