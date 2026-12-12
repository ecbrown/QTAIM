# Review record: `selector` ("The selector and the atoms")

- **Status:** full review pending: Gemini, after 2026-12-12 20:48 CST. No independent review has run. The author's own
  checks below are not a review.
- **Page:** `site/articles/selector.html` (`slug: selector`)
- **Page SHA-256:** `f7f24011ddf4382cd2f51ac4e019f50f2703350bdd427c3dc54a6cef5fb6e31c`
- **Author:** an AI agent (Claude), 2026-12-11, branch `worktree-agent-a867caa2c346111bc`, from `dev-1.11.0` at `d21cc82`.
- **Registration:** the page is not in `site.json` yet. The entry (section `atoms`, status `in-review`) is in
  `drafts/site-structure.md`, part 6. The status is set at merge.
- **Review package:** prepared, with the prompt and the symbolic check of part 4 (the coordinator holds its path).

## What the page claims

The page states the rule that atoms are the basins of a selector field's gradient flow; Bader's atoms as the
nonrelativistic case, with the lithium dimer; the selector postulate (the electron number density J0 in the rest frame
of the nuclei) as a postulate motivated by J0's role as the Maxwell source; how the first three candidate fields (J0, the
modulus of the four-current, the scalar density) are three readings of one spinor in the spacetime algebra, with what the
algebra clarifies and what it leaves unchanged (part 4, added at the maintainer's request of 2026-12-11); what is proved
in Lean (the determination theorem, its non-vacuity, the chain for J0, and the first part of the surface law); and what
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
  `<math>`, `<a>`, `<i>`, `<b>` or `<code>`) found none in part 4; the other candidates are Lean identifiers with dots
  and four `d<b>r</b>/d<i>t</i>` forms that were already in the page.
- Part 4 uses MathML (82 `<math>` elements in the page) for formulas with accents, sub- and superscripts or operators and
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
| 31 | Standing of each named statement | the maintainer's decisions of 2026-12-11 as relayed by the coordinator (below); ann. flags and `lean/approvals.json` for the rest | The table of part 7 follows the list below. |
| 32 | Part 4, opening: three fields from one spinor; the conventional form, which the project's {dyadic, G} notation calls the dyadic form, as Gibbs vectors and dyadics in space and, for the spinor, a column of four complex numbers with bilinears from 4x4 matrices, each a set of components in a frame; Lean checks none of it | the maintainer's request as relayed by the coordinator, 2026-12-11; `CONVENTIONS.md` section 6 ("classic 3x3 Gibbs vectors and dyadics", "{dyadic, G}") | `CONVENTIONS.md` defines the dyadic side as the Gibbs vectors and 3x3 dyadics. The page follows the maintainer's title and extends the word to the column-and-matrix description of the Dirac spinor, which is the conventional counterpart of the multivector there. The same word ("the dyadic form") is used throughout part 4; "matrix form" was removed. |
| 33 | Conventions: signature (+,-,-,-); four anticommuting vectors with squares +1,-1,-1,-1; the subalgebra of G(4,4,0) generated by the first four vectors; scalar part; product of vectors = dot + wedge; reverse; I = g0 g1 g2 g3, I^2 = -1, reverse of I is I; I commutes with even products and anticommutes with vectors | check script A1-A8, B9; `src/qtaim_ga44_plugin.c` (`k_ga44_sig`, `qtaim_ga44_blade_sign`, `I4` = mask 0x0F); `wolfram/QTAIM.wl` | Exact symbolic checks on the library's basis. "On the even multivectors ... it behaves as an imaginary unit" is the page's phrase for B1 and B8. |
| 34 | A Dirac spinor is an even multivector: eight real numbers, as many as the four complex components of the column | Hestenes 1966, 1967; Doran and Lasenby 2003, chs. 8-9, as cited on `research-ga-multivector-stress` (line 39) and `research-oneelec-surfaces` | Attribution copied, not read. The library uses eight even blades (`k_sta_even_mask`). |
| 35 | Correspondence: the column is the first column of the matrix of psi when the vector g_mu is represented by the Dirac matrix gamma^mu (Dirac representation); upper two components large, lower two small; the bilinears of the column are psi^dagger psi = \|psi_L\|^2 + \|psi_S\|^2 and psibar psi = \|psi_L\|^2 - \|psi_S\|^2 | check script D0a, D0b, D1, D2, D6 | `research-ga-multivector-stress` states the same first-column dictionary (complex i as right multiplication by gamma_2 gamma_1); not re-derived here. |
| 36 | J = psi g0 psi~; J0 = J.g0 = psi^dagger psi; the spatial part has length \|j\|/c | B3, B3b, B4, B5, D1, D4a, D4d | The sign of the spatial components depends on the correspondence (psibar gamma^k psi = -J^k when g_mu maps to gamma^mu); the page states only the length. |
| 37 | The canonical form psi = rho_0^(1/2) e^(I beta/2) R exists where psi psi~ != 0: psi psi~ has grades 0 and 4 only, so it is a complex number with I as the unit; R = rho_0^(-1/2) e^(-I beta/2) psi satisfies R R~ = 1; beta is defined mod 2 pi; the Yvon-Takabayasi angle | B1, F1; Takabayasi 1957; Hestenes 1966, 1973, as attributed on `research-ga-multivector-stress` (line 208) | F1 is a 60-digit check for 20 integer spinors; the argument on the page is algebraic. The page says a rotor "represents a proper Lorentz transformation"; that R R~ = 1 even elements form the connected group is standard and not needed by the page. Attribution copied, not read. |
| 38 | psi psi~ = rho_0 e^(I beta) = rho_0 cos beta + I rho_0 sin beta; J = rho_0 v, v = R g0 R~, v^2 = 1; the phase factors cancel because I anticommutes with v | C1-C5 (R = boost times rotation; every identity is membership in the ideal of cos^2+sin^2 = 1, cosh^2-sinh^2 = 1 and unit axes, whose generators have pairwise coprime leading terms) | A general boost and rotation are used for the proofs. |
| 39 | Where psi psi~ = 0 and psi != 0 the canonical form does not exist, J is null and J0 is positive | B4, B6, D8 (example: the column (1,0,1,0)) | Consistent with part 3 ("vanishes where the current is null"). |
| 40 | v.g0 >= 1, written cosh eta, the rapidity of the current in the frame; cosh eta = (1 - u^2)^(-1/2), named the Lorentz factor of the current, with u = \|j\|/(c J0) | C7, B8, F1 | |
| 41 | The table: J0 = J.g0 = rho_0 cosh eta (frame, not angle); \|J\| = (J.J)^(1/2) = \|psi psi~\| = rho_0 (neither); psibar psi = <psi psi~>_0 = rho_0 cos beta (angle, not frame) | B3b, B6, C3, C6-C8 | |
| 42 | The coefficient of I in psi psi~ is psibar i gamma_5 psi (gamma_5 = i gamma^0 gamma^1 gamma^2 gamma^3) for this correspondence; the opposite correspondence (g_k to -gamma^k) changes the sign of this bilinear and nothing else used | D3, D3b | `research-oneelec-surfaces` writes psi psi~ = Omega_S - I_4 Omega_P with Omega_P = i psibar gamma_5 psi, the opposite sign to D3. The library (`qtaim_dirac_polar_mth`) and `reviews/h2p-sta.md` give omega = psibar i gamma^5 psi with psi psi~ = sigma + I_4 omega, as D3. The difference is the choice of correspondence (D3b). The page states the choice it checked and does not comment on the other page. |
| 43 | The Fierz identity \|J\|^2 = (psibar psi)^2 + (psibar i gamma_5 psi)^2; in the algebra it is psi psi~ = rho_0 e^(I beta) with rho_0 = \|J\| | B6, D5; Fierz 1937, Takabayasi 1957, as cited on `research-oneelec-surfaces` | Attribution copied, not read. |
| 44 | J0 >= \|J\| >= \|psibar psi\| for every spinor, from (J0)^2 - \|J\|^2 = \|j\|^2/c^2 and \|J\|^2 - (psibar psi)^2 = (psibar i gamma_5 psi)^2; equalities where rho_0 > 0 only at cosh eta = 1 and at beta = 0 or pi | B5-B7, B10 (500 random spinors, 246 with psibar psi < 0), C7, C8 | |
| 45 | J0 - \|psibar psi\| is twice the smaller of \|psi_L\|^2 and \|psi_S\|^2; each of J0 - \|J\| and \|J\| - \|psibar psi\| is no larger | D6, D7, D9 | |
| 46 | The paragraph after the exact identity: for a state of positive energy and an electron whose speed is a small fraction epsilon of c, the small component is expected to be smaller than the large by a factor of order epsilon; where the large component is not small the three fields would agree with \|psi_L\|^2 and each other to relative order epsilon^2; as c grows the large component and the surfaces are expected to approach the nonrelativistic wave function and Bader's | standard Pauli-reduction estimate; `research-dirac-surfaces` part 5 ("expected, not shown"); reg. S5 | Not checked by Lean or by the script. The page says "The rest of this paragraph is expectation, not result" and uses "expected" and "would"; it cross-refers to part 6 (the limit of large c is not proved). The speed ratio is written epsilon so as not to collide with the unit vector v or the current speed u. |
| 47 | The postulate takes the reading that carries the frame: the density in Maxwell's equations in the rest frame of the nuclei is J.g0 = rho_0 cosh eta, taken with the electron charge | reg. E9, E6, D1; part 3 of the page | The algebra "shows what each field keeps" and does not choose. |
| 48 | The large-component, Gordon and Pauli fields use the large/small split or a further bilinear | `research-oneelec-surfaces` (surfaces C, Cp: the Clifford tensor component P and the Pauli spin term); `research-dirac-surfaces` | The page says only that part 4 does not treat them. |
| 49 | In the dyadic form the same relations are Fierz identities and the frame is hidden in coordinates; in the algebra the frame is an explicit vector and only J.g0 shows it | the maintainer's request as relayed | |
| 50 | The zero-flux condition for relative vectors g_k g0: <n grad f>_0 = n . grad f; the rest of the product is the bivector of the cross product; the spinor does not enter | E1-E4 | The page's conclusion, "the algebra clarifies which field to take, and it adds nothing to the surface", is the maintainer's. |
| 51 | Checks and sources paragraph; links to `research-oneelec-surfaces` and `research-beyond-dyadics-ga44` | check script; both pages exist and are registered | |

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

1. Wording of proof status: part 5 calls only approved headline statements "proved in Lean", names supporting statements
   so that they can be found without citing them as proved on their own, and says of the first part of the surface law
   that Lean checks the proof and the statement awaits approval. Does every sentence of parts 1 to 3, 5 and 6 keep within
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
    proved by the script; the "relative order epsilon^2" is not.
13. The attributions in part 4 and the reference list (Hestenes 1966, 1967, 1973; Doran and Lasenby 2003, chs. 8-9;
    Fierz 1937; Takabayasi 1957) are those of `research-ga-multivector-stress` and `research-oneelec-surfaces`, which tag
    Hestenes, Fierz and Takabayasi `[record]` and Doran and Lasenby `[read]`. The author read none of them. Does each
    attribution (the canonical form to Takabayasi and Hestenes; the Fierz identity to Fierz and Takabayasi; the spinor as
    an even multivector to Hestenes and Doran and Lasenby) match what the sources say?
14. The claim that the large-component, Gordon and Pauli fields "use the split of the spinor into a large and a small
    part, or a further bilinear of the spinor" (claim 48).

## Not checked

The Lean build was not re-run (`lean/axioms.txt` does not list the `Determination` or `SurfaceLaw` statements; `STATE.md`
and commit `1261814` record that they use the standard axioms only). Bader (1990) was not read. No reference was looked
up on the network. For part 4: none of Hestenes (1966, 1967, 1973), Doran and Lasenby (2003), Takabayasi (1957) or Fierz
(1937) was read, and their attributions are copied from the research pages named in claims 34, 37 and 43; the order
estimate (claim 46) has no check; the symbolic script checks algebra and the library's reference implementation, not the
physics of the Dirac equation; no Lean statement covers part 4.

## Findings and resolution

None yet.

## Verdict

Pending: full review pending: Gemini, after 2026-12-12 20:48 CST.
