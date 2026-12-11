# Review of the words of `lean/HEADLINE_PROPOSAL.md` (2026-12-04)

Reviewer: an AI agent that wrote none of the statements, proofs or words. Read against `lean/STANDARD.md` 1.1,
`lean/POSTULATES.md` 1.1, `reviews/lean-headlines-2026-12-04.md`, `lean/HEADLINE_SHEET.md`, `lean/annotations.txt`,
`lean/ledger.json` and the sources. This record approves nothing. No file under `lean/` was edited (checksums of every
file outside `.lake` taken before the probes matched afterwards); `approvals.json` was not touched. `Check.lean` was not
run; the library build was taken as it stands. It is not a site review.

## Verdicts

"Fit" means the words claim no more than the statement. None of the theorems was found false or vacuous.

| No. | Subject | Words | Copy into `annotations.txt` before approval | Main point |
|---|---|---|---|---|
| 1 | charge balance in a box | approved, not reopened | nothing | words and hash agree with `ledger.json` |
| 2 | regional action identity | fit; review applied correctly | plain, not, register | |
| 3 | flux through a spacetime box | fit; small change to assumes and not | assumes, not (revised) | a weaker hypothesis holds: Lagrangian zero off the box only |
| 4 | covariance, divergence and current | **reword** | plain (revised) | `sigma` is not defined in the words |
| 5 | net-flux condition | fit; applied verbatim | plain, not, register | F4 still listed against the earlier review |
| 6 | virial, zero net flux | fit | register only | register text wrong; E5 missing; "some flux condition needed" now proved |
| 7 | zero integrated Lagrangian | fit; applied correctly | plain, not | cross-reference by entry number |
| 8 | K - G | fit; applied verbatim | plain, not | |
| 9 | basins of maxima cover | fit; title applied | plain, not, register (F6) | |
| 10 | no countable family | fit; title applied | plain, not | |
| 11 | n - b + r - c = 1 | fit; title applied | plain, not, register (F7) | |
| 12 | certificate | fit; applied correctly | plain, assumes, not, register | `assumes` still says "rational data"; G2 sits on a definition |
| 13 | one H2 density | **reword "Does not show"** | not (revised), register | maxima are provably not at the nuclear positions |
| 14 | J0 partition | **reword; two findings do not hold as given** | plain, assumes, not, register, candidate | "peak" is not "maximum"; countability necessity is not shown |
| demoted | `total_force_box` | fit | nothing | new words and E5 are in place |
| Maxwell | `coupled_with_free_sources` | fit | nothing (not a candidate) | register over-listed |
| Maxwell | `external_source_continuity` | **reword** | only if offered | omits Hermitian alpha, beta, c not zero, regularity |
| Maxwell | `total_force_box_static_charge` | **reword** | only if offered | omits almost every hypothesis |
| Maxwell | `slab_solution` | **reword** | only if offered | "periodic", "densities not integrable" are not in the statement |
| tags | 79 declarations, E6 and H1-H8 | count and H lists confirmed | | two E6 omissions; one convention open |

## Before an approval hash means anything

1. The hash (`report/Report.lean`) covers the statement, the definitions, and **`plain`, `assumes` and `not`** of a
   block marked `headline` or `candidate`. The proposal prints no `assumes` for entries 2 to 14, so a maintainer reading
   only the proposal would approve text not shown. Approve from the regenerated `HEADLINES.md` / `STATEMENTS.md`, after
   the copy below, never from the proposal. Titles and register tags are outside the hash.
2. Confirmed: the annotation `plain` and `not` equal the proposal for 1, 3, 4, 6 and 13 and differ for 2, 5, 7-12 and 14.
   Every printed signature equals the ledger's. For 3, 4, 6, 13 the present hashes are those of the unrevised words.
3. Entry 14 has only a one-line `plain`, takes `assumes` and `not` from its module, and has no `candidate` mark: its
   hash covers **no words**. It needs all three of its own and the mark (or `headline`).
4. Words must not refer to proposal entry numbers (entry 1 is headline 7; numbering will change). Entries 2 and 7 do.
5. A `headline:` block needs its own `plain`, `assumes`, `not`. Adopting 14 entries means replacing the numbered list
   (numbers 1..n without gaps); the numbers are outside the hash.
6. `candidate: yes` is enough for the hash to cover the words but **not enough to record approval**: `Report.lean`
   rejects an `approved` record for a theorem without `headline: N`. The hash is the same under either mark and does not
   depend on N. Order: copy the words in; the main session runs the check; the maintainer reads the regenerated files;
   only then is a decision recorded. After that run entry 1 must still show hash `3d3fc49e...` as approved.

## Entry 3

Words match the statement. Vacuity corner (argued): no Clifford relation is asked, and with `gamma0 = 0` the Lagrangian
and the flux vanish for every eta, so any psi solving the equation on the box gives 0 = 0; the earlier review's moving instance (`h4_instance`) shows non-vacuity. Findings checked. Addition, **proved**
(this review, `box_identity_off_box`): the vanishing of the Lagrangian is needed only on K outside the box, since on the
box it follows from the Dirac equation. "Dirac equation on the box only, with L zero on K" is therefore not the weakest.
Replace

- `assumes:` Natural units; the adjoint relation of the matrices; real potential, charge and mass; psi and eta once continuously differentiable; continuous potential; the Lagrangian of psi zero on a compact set containing all regions; the Dirac equation on the box at 0 only; regions measurable and continuous in measure; the region at 0 a box [a,b] with a <= b in every coordinate; any finite number of spacetime coordinates and any matrices with the adjoint relation (no Clifford relation).
- `not:` Curved regions or atomic basins; that this flux vanishes anywhere; any condition distinguishing one region from another; Maxwell field dynamics; Schwinger's principle itself.

The "original theorem" alternative applies the earlier replacement correctly; its annotation still holds the old words.

## Entry 4

Definitions unfolded (`form`, `sig`, `metric`, `gam`, `witness`, `current`, `covD`, `diracOp`): the explicit field, the
point, index 2 = y, and `D = d + iqA` agree. Without the reality condition Q may be complex; the words do not say
otherwise. The findings for the new theorem (reality superfluous; both parity conditions needed, the earlier
counterexamples having real or zero M; equation not used for the equal divergences) stand. Replace

- `plain:` In the standard representation, with g = diag(1,-1,-1,-1), psi-bar = psi^dagger gamma0 and D = d + i q A, let Q^mu = psi-bar M^mu psi + sum_nu [psi-bar N^{mu nu} D_nu psi + (D_nu psi)-bar gamma0 N^{mu nu dagger} gamma0 psi] with constant matrices M, N that obey the infinitesimal Lorentz vector and tensor rules and are parity even (gamma0 M^mu gamma0 = g^{mu mu} M^mu, and the same rule on both indices of N). Then there is a real number lambda, depending on the matrices and not on the potential, charge, mass or solution, such that for every potential, charge and mass, and every twice continuously differentiable solution of the Dirac equation with them on an open set, sum_mu d_mu Q^mu = lambda box(psi-bar psi) there, where box = sum g^{mu nu} d_mu d_nu. The divergence does not fix the current: with M = 0 and no potential, N^{mu nu} = g^{mu nu} 1 and N^{mu nu} = g^{mu nu} 1 + sigma^{mu nu}, with sigma^{mu nu} = (i/2)(gamma^mu gamma^nu - gamma^nu gamma^mu), are both of this kind, give equal divergences at every point for every twice continuously differentiable field, solution or not, and on the explicit field exp(-imt)(-2z, x+iy, 0, 0) at (t,x,y,z) = (0,1,0,0) the y component of the first current vanishes while that of the second does not.

`assumes` and `not` are fit as they stand.

## Entry 6

`virialSource`, `Core.stress`, `virialFlux` agree with the formulas. "The weighted integral is the integral over the
image set when Phi is injective with non-negative determinant" is not in this statement; it rests on
`OpenAtomBoxImage` and is acceptable as a stated reading. "Space" is any finite dimension. Findings, now **proved**
(this review): on psi = sin x, V = 0, E = 1/2, [pi/4, 5pi/4], the net flux is zero while the derivative of rho on a face
is 1, so the new theorem is strictly wider (`virial_net_instance`); on [0, pi/4] the conclusion is false, so some flux
condition is needed (`virial_needs_flux`; replace "argued").

Register: the proposal says B4, B5, F4 "are inherited"; they are written on the module `HeadlineVirial` itself. B5 and
F4 are not assumed. Add **E5**: sigma_kl is a chosen stress tensor and POSTULATES E5 asks every surface-traction
statement to name it. Proposed own line: `register: C6, E1, E4, E5, F1, F3`.

## Entry 13

The words match (`InwardAtInfinity`, `countType`, `BasinPartition` unfolded; no junk value: the density is smooth).
"RHF/STO-3G at 1.4 bohr" is provenance (computed), not something Lean proves about a Hartree-Fock solution; the words
say "rounded rational model", which is adequate with the "Does not show" line.

Over-reading. A QTAIM reader will assume the two maxima are the nuclei and the third point a (3,-1) bond critical point.

- "Does not show ... positions of the maxima relative to the nuclei" understates. **Proved** (this review,
  `h2_centres_not_critical`): the gradient does not vanish at (0,0,+-0.7), the Gaussian centres. The isolating boxes of
  the maxima have 0.587167 <= |z| <= 0.647167. So with atoms labelled by those positions both basins would be empty (from the library's `basin_eq_empty`;
  that last step argued).
- The statement does not say the points are nondegenerate; the third has two negative eigenvalues and nothing about the
  third eigenvalue here. `Densities.H2.topology` has `det != 0`.
- The verdict table of the proposal says "One real H2 density". Drop "real": use "One rounded H2 model density, end to
  end" in table and heading.

Replace

- `not:` The exact molecule or the exact Hartree-Fock solution; how far the rounded model is from either; that the two maxima are at the nuclear positions of the calculation (they are not at the Gaussian centres (0,0,+-0.7): by the supporting theorems Densities.H2.topology and Densities.H2.types_read they lie in boxes with 0.587167 <= |z| <= 0.647167); that the three critical points are nondegenerate (also in Densities.H2.topology, not in this statement); that a basin has positive volume; bond paths, interatomic surfaces, zero flux or atomic integrals; anything about the C library.

The composed fact (the gradient does not vanish at the centres) exists only in the review's probe; the two cited library
theorems give it by inspection of the boxes in `DensitiesDataH2.lean`. If no positive claim is wanted inside hashed
words, use instead "that the two maxima are at the nuclear positions of the calculation;" and leave a library theorem
about the centres to the maintainer.

Register: the module line tags F6 and F7, which the proposal says are not assumed (F6) and concluded (F7). Own line:
`register: C6, E1, E3, F1, G1, G3, S3`. F6 will still be inherited from `Topo.countType`, `Topo.grad`, `Topo.hess`,
`Topo.negIndex` and `Certify.rv`; removing it from the ledger means retagging those, otherwise say "inherited".
E1 is listed although no zero-flux surface occurs.

Weakest assumptions: no hypotheses; agreed. The counterexamples cited for other densities (`planes_not_inward`,
`shell_uncountable`) say what the proposal says.

## Entry 14

The statement is correct and met (`ball_partition`, `two_partition`). The words need three corrections.

- "Peak" is Lean's `peaks`: no direction of positive curvature. It includes degenerate points that are not maxima, and
  `all` forces a label on each.
- A label need not carry an atom. **Proved** (`empty_atom_allowed`): the Gaussian state with labels at 0 and (1,0,0)
  satisfies every hypothesis, and the second atom is empty. Entry 13's density with labels at
  its Gaussian centres does not meet "every peak labelled": the maxima are elsewhere.
- "Nuclear positions" are bare points of the structure `DiracState`, unrelated to the fields.

The E2 departure is stated honestly; it should also be in the hashed `assumes`. If the maintainer wants no departure,
`basinPartition_of_peaks` without the word "nuclear" is the better headline.

Weakest assumptions, replacing the proposal's paragraph:

| Hypothesis | Finding |
|---|---|
| Morse | not needed (lib, `basinPartition_of_peaks`) |
| every peak labelled | cannot be dropped: Gaussian state, no label, all else holds, no partition (**proved**, `need_all`). It is **not necessary state by state**: the reason given in the proposal ("a peak left without a label is not covered") is **false** for degenerate peaks. For J0 = exp(-(x^2+z^2-y^4+y^6)) the origin is a peak (`origin_is_peak`), is not a maximum, has its basin in the plane y = 0, and the two other peaks alone partition space (**proved**, `two_labels_suffice`). Labelling only the peaks with non-null basin should suffice (argued). The cited `j0_basin_empty_of_not_critical` concerns labels at non-critical points and shows nothing about unlabelled peaks |
| distinct labels | cannot be dropped: two labels on the Gaussian maximum (**proved**, `need_injective`). Duplicates with a null basin would do no harm (argued) |
| countably many critical points | **not settled.** The cited density of entry 10 has uncountably many peaks, so with finitely many labels it also violates "every peak labelled"; it does not isolate countability |
| positive a.e. | cannot be dropped: zero fields with no label or one (lib, `zero_not_partition`; the other hypotheses hold trivially) |
| decay | cannot be dropped: J0 = exp(x_0), no critical point, no label (**proved**, `need_decay`) |
| C2 | built into `DiracState`; not settled |

Replace

- Title: "A partition of space into J0 basins of labelled points, under stated conditions"
- `plain:` Take two twice continuously differentiable two-component fields on three-space (called large and small), finitely many distinct labelled points (called nuclear positions; nothing ties them to the fields), and J0 the sum of the squared moduli of the fields. Suppose J0 is positive almost everywhere, tends to zero at infinity, has countably many critical points where it is positive, and every peak of J0, meaning a critical point of positive density at which no direction has positive second derivative (every local maximum there, and possibly degenerate points that are not maxima), is one of the labelled points. Then the basins of the labelled points under the gradient flow of J0 are measurable, overlap only in sets of measure zero, and cover almost every point. A labelled point need not carry an atom: its basin may be empty.
- `assumes:` J0 of two twice continuously differentiable two-component fields; distinct labelled points; J0 positive almost everywhere, vanishing at infinity, with countably many critical points where positive; every peak among the labels. Departs from the E2 default: atoms are labelled by given points, which must include every peak, not by the maxima of J0.
- `not:` That the fields solve any equation, Dirac or other; that any molecular state meets the hypotheses; that a labelled point is a maximum or has a nonempty basin (a point where grad J0 is not zero has an empty one, supporting theorem j0_basin_empty_of_not_critical); that any computed density has its maxima at nuclear positions; that a basin has positive volume; surfaces or zero flux; point nuclei; anything about large c.
- `register: B2, C1, E2, F1` (S3 concluded; C4, S1-S6 inherited); `candidate: yes`

## Entries 2, 3 (alternative), 7-12: application of the earlier review

2, 3 alternative, 7 (title, suffix, note), 8, 9 (title), 10 (title, added line), 11 (title, F7 proposed) and 12 (words)
follow the earlier replacements; 5 as well. Remaining:

- 5: the earlier review listed F4 as not assumed by the statement; the proposal still lists it.
- 2: "C1 is inherited, not assumed" but C1 is on the module line as well as on `diracBar`; an own register line removes
  only the former.
- 12: `assumes` must say positive weights and exponents. "Remove G2": the declaration's own line has no G2; it comes
  from the definition `Certify.jac`. F6 is concluded but stays on the certificate definitions.
- 10: the title's "positive, decaying, twice continuously differentiable" rests on the separate theorems named under
  "Does not show", as the earlier review accepted; titles are outside the hash.

## The demoted statement and the Maxwell theorems

`total_force_box`: annotation words, E5, departures and removal of the candidate mark are as the proposal says; fit.

New theorems: the mathematics in the proposal's three items matches the sources (spinor, potential, charge, sign of the
force integral). The annotation `plain` lines of three of them are not fit to be cited as they stand, and all take
generic module `assumes`/`not`. None has a weakest-assumption finding; one is owed if any is offered as a headline.
Not offering them now is sound. Replacement blocks, should they be kept citable:

```text
## QtaimProofs.DiracStress.external_source_continuity
plain: Let c be not zero and alpha_k, beta Hermitian. At a spacetime point let psi satisfy the Dirac equation in the potentials A, phi, let psi and the external charge rho_x and current J_x be differentiable there and the fields E and B of the potentials twice continuously differentiable there, and let Maxwell's equations, with sources -psi^dagger psi + rho_x and -c psi^dagger alpha psi + J_x, hold near it. Then d rho_x/dt + div J_x = 0 at that point: external data violating this there admit no solution of this regularity.
assumes: One c-number Dirac field (departs from C2) and the classical Maxwell field; the hypotheses in the words.
not: That data satisfying continuity admit a solution; anything about nuclei or about integrated charge.

## QtaimProofs.DiracStress.total_force_box_static_charge
plain: Let c be not zero, alpha and beta Hermitian and obeying the Dirac multiplication table, psi, A and phi twice continuously differentiable, [a,b] a box in three-space and t a time. Suppose the Dirac equation holds near every point of the box at time t, and Maxwell's equations hold at those points with the electron and an external charge rho_n, a function of position given in advance, and no external current. Then at t each component of the total momentum in the box (symmetrised matter tensor plus field) has time derivative equal to minus the integral of rho_n E_i over the box minus the flux through its faces of (symmetrised matter flux minus Maxwell stress).
assumes: As in the words; a <= b. Departs from the C2 default (one c-number spinor, its own field acts on it) and the C3 default.
not: A new identity (it is total_force_box with these sources); existence of a solution for a given nucleus; self-consistency for a finite nuclear distribution; gauge independence; atoms.

## QtaimProofs.DiracStress.slab_solution
plain: In the standard representation with c = 1, let f = exp(-sin 2z / 2)(cos z + sin z)/2 and g = exp(-sin 2z / 2)(cos z - sin z)/2, psi = (f, 0, i g, 0), phi = sin 2z - 1 and A = 0. These twice continuously differentiable fields solve the Dirac equation everywhere and Maxwell's equations everywhere with the external charge exp(-sin 2z)/2 + sin 2z / pi, which is positive everywhere, and no external current; the electron density is positive everywhere, and the integral of that charge times the third component of E over the box [0,1] x [0,1] x [0, pi/8] is negative.
assumes: The explicit functions in the definitions; c = 1 in place of the measured value (departs from A3).
not: A nucleus or a normalisable electron: the functions depend on the third coordinate only, so the densities are not integrable over space (argued, not part of the statement); existence for a charge not read off a spinor chosen first.
```

For `total_force_box_static_charge` the force integral is not a junk value (argued): Gauss's law on the box fixes rho_n
there in terms of C1 quantities and the continuous electron density, so it is continuous on the box. The `#print axioms`
lines of the four Maxwell theorems and of the new theorems behind 3, 4, 6 and 13 in `lean/axioms.txt` list only
`propext`, `Classical.choice`, `Quot.sound`.

Register: the module line puts A3, B2, C1, C5, D1, E4, E5, F1, F3 on every theorem. Not assumed: C5 and E5 and E4 for
`coupled_with_free_sources` and `external_source_continuity` (no nucleus, no stress, no regional observable); F3 for the
former. `slab_solution` and `slab_coupled` set c = 1: A3 is departed from, not assumed.

In the proposal's text, "data violating it admit no solution" should read "admit no solution of the stated regularity".

## Register tags (E6, H1-H8)

Confirmed: 79 declarations carry E6 or an H entry; for each of H1 to H8 the ledger set equals the list in
`HEADLINE_ADDENDUM.md` (20, 17, 7, 1, 1, 4, 2, 3). Spot check against signatures: H1 (`DomC1`), H2
(`FirstOrderEq`/`SchroedingerEq`), H4, H7 (antisymmetry at all times in the two box statements) and H8 (symmetry
hypothesis) are consistent. A scan of `ManyBody` signatures for those structure names found every theorem that takes one
as a hypothesis tagged; the untagged hits construct them (`domC1_of_compact`, `domC1_mul`, `meanFieldNoPair_constant`;
`domC1_gaussian` likewise by its name) or use antisymmetry as a lemma (`antisym_tail`, `sum_pair0_antisym`,
`latState_antisym`). The addendum's table agrees with section H in substance.

Open points:

- `ManyBody.no_pair_defect` and `ManyBody.massless_rate_balance` are density-current balances of a Dirac operator
  without E6, while `finite_basis_defect` has it. Add E6. The words of `massless_rate_balance` call one expression "the
  projected rate", which rests on H5: tag it or reword.
- Momentum balances: the `DiracStress` force statements carry E6, the `ManyBody` ones (`firstOrder_force`,
  `dirac_marginal_force`, `dirac_force_box`, `projected_force`, `manyElectron_force`) do not. Their force (`cforce`,
  minus Re psi^dagger (d_w M) psi for a potential matrix M) is not written through the counted pair, so this is defensible, but one rule should be stated. `spin_balance` untagged is
  consistent with that.
- Question 6 of the proposal names `Indices*` and `Core*` only; `schroedinger_continuity`,
  `schroedinger_marginal_continuity`, `pauliFierz_continuity` and `mode_region_current*` are in the same position.
- `ladder_commutator` and `number_commutator` (truncated ladder) have no H6 while `mode_equation` has; harmless if H6 is
  meant only for dynamics.

## Copy-in blocks for entries 2, 5, 7-12

Proposal words verbatim, except: entry-number cross-references replaced by theorem names; `assumes` of 12 corrected;
register lines as this review reads them (F4 dropped from 5; C1 from 2). Each line replaces the same key in the
existing block. Inherited register entries will still appear in the ledger.

```text
## QtaimProofs.Action.regional_action_derivative_of_vanishing
plain: Let psi and eta be once continuously differentiable, the potentials continuous, and the symmetrised first-order Lagrangian of psi zero on a compact set K. Let Omega_e be measurable subsets of K whose symmetric difference with Omega_0 has volume tending to zero. Then the derivative at e = 0 of the integral over Omega_e of the Lagrangian of psi + e eta is the integral over Omega_0 of its part linear in eta; the motion of the region contributes no term. The dimension is any finite number and gamma0, gamma^mu any constant matrices; psi is not assumed to solve any equation.
assumes: Natural units; psi and eta once continuously differentiable; continuous potential; the Lagrangian of psi zero on a compact set containing all regions; regions measurable and continuous in measure.
not: That psi solves any equation; a surface (flux) form (see regional_action_identity_box_on_box, boxes only); nonlinear variations; that any family of atomic regions is continuous in measure; Maxwell-field wall terms.
register: B4, F1, F3
candidate: yes

## QtaimProofs.OpenAtom.variation_eq_current_add_net_flux
plain: Let W be once, u, v and the trial variation (alpha, beta) three times, and a family Theta of maps of a box twice continuously differentiable. Suppose psi = u + iv satisfies -(1/2) lap psi + W psi = 0 (W the potential minus a fixed energy) at the unvaried image points. Let G_s be the integral over the box, weighted by the signed Jacobian determinant of Theta_s, of (1/2)|grad psi_s|^2 + W|psi_s|^2 (this is not the kinetic energy density G), and N_s the same weighted integral of the Laplacian of |psi_s|^2. Then N is differentiable at s = 0 and the derivative of G there is the pulled-back flux through the faces of (1/2)(alpha grad u - u grad alpha + beta grad v - v grad beta) plus N'/4.
assumes: W C1, u, v, alpha, beta C3, family of regions C2, box a <= b, stationary equation at the points of the unvaried region.
not: That a principle should demand the current form (B5 is a choice); that pointwise zero flux is forced; that any family of regions satisfies N' = 0 for every variation; basins; point nuclei; many particles; that G_s is the integral over the image set (needs injective maps with non-negative Jacobian); normalisation.
register: B4, B5, C6, E1, F1, F3
candidate: yes

## QtaimProofs.OpenAtom.Line.net_flux_does_not_select
plain: For the free solution sin x exp(-i t/2) in one dimension, every interval of length pi has zero integrated Lagrangian at every time, while the interval starting at pi/4 has density derivative 1 at both ends, so zero net flux through the two ends together does not imply zero flux at each end.
assumes: The explicit free wave on the line.
not: Anything about molecules, three dimensions or normalisable states. It concerns the value of the net flux, not the variational condition of variation_eq_current_add_net_flux.
register: B4, B5, C6, E1, F1, F3
candidate: yes

## QtaimProofs.Core.ckineticK_sub_ckineticG
plain: For finitely many complex orbitals psi_a with real occupations n_a in a real vector potential, set pi = -i grad + A/c, rho = sum n_a |psi_a|^2, G = (1/2) sum n_a |pi psi_a|^2 and K = (1/2) sum n_a Re(conj psi_a pi^2 psi_a). At a point where the orbitals are twice continuously differentiable and A differentiable, K - G = -(1/4) laplacian rho.
assumes: Finitely many complex orbitals, real occupations, real vector potential, pi = -i grad + A/c, Cartesian Laplacian on n+1 coordinates; orbitals twice continuously differentiable and A differentiable at the point.
not: Any wave equation, spinors or spin-magnetic terms, any integral over an atom; not shown to reduce to the real-orbital statement. c = 0 is allowed only because Lean sets x/0 = 0.
register: C1, E4, F1
candidate: yes

## QtaimProofs.Basins.ae_basin_max_of_morse
plain: Let rho on R^n be twice continuously differentiable, positive almost everywhere, tending to zero at infinity, with every critical point of positive density nondegenerate. Then almost every point lies in the basin, under the gradient flow, of a critical point whose Hessian is negative definite.
assumes: rho C2, positive almost everywhere, vanishing at infinity, Morse where positive.
not: Measurability and disjointness of basins; that any molecular density meets the hypotheses; finitely many maxima; basin boundaries or zero flux; point nuclei.
register: F1, F6, S3
candidate: yes

## QtaimProofs.Basins.shell_not_covered
plain: For the density exp(-(r^2-1)^2) in space, no countable family of points has gradient-flow basins that cover almost every point.
assumes: The density defined as shellDensity.
not: That this density comes from any equation; anything about uncountable families or other densities; that a sphere of maxima taken as one attractor fails to have a covering basin. Smoothness and decay are the separate theorems contDiff_shellDensity and shell_decay.
register: F1, S3
candidate: yes

## QtaimProofs.Topo.poincare_hopf_molecule
plain: For a three times continuously differentiable function on three-space whose gradient points inward outside some ball and whose critical points are exactly a finite set of nondegenerate points, n - b + r - c = 1, counting points with 3, 2, 1 and 0 negative Hessian eigenvalues.
assumes: Conditional. C3 on all of space (excludes nuclear cusps); gradient inward at infinity; every critical point in the list; every Hessian nonsingular.
not: No molecule, density or nucleus is in the statement; cusps are excluded; degenerate points; that any computed list is complete (Topo.relation_does_not_prove_completeness, supporting, shows the relation cannot certify it); basins.
register: F1, F6, F7
candidate: yes

## QtaimProofs.Certify.Certificate.sound
plain: For a model given as a sum of spherical Gaussians with positive rational weights and exponents and rational centres, if the Lean checker accepts a certificate, then the critical points of the model on all of space are exactly one in each isolating box, as many as there are boxes, each with invertible Hessian and the numbers of positive and negative eigenvalues the checker reads.
assumes: A Gaussian sum with positive rational weights and exponents and rational centres, and a certificate accepted by the checker.
not: Anything about densities from basis sets, about the C library's certified flag, or that a certificate exists.
register: F1, G3
candidate: yes
```

Other entries: 3, new `assumes` and `not`; 4, new `plain`; 6, register line only; 13, new `not` and register line; 14,
the whole block. Keys not named stay as they are.

## Probes

`/run/media/ecbrown/ssd4t/ecbrown/lean-review2/scratch/P1.lean` (entries 13, 14) and `P2.lean` (entries 3, 6), compiled
with `../run.sh` against a copy of the built `.olean` files, two Lean threads, `nice -n 15`. The final logs show no
error; every `#print axioms` lists only `propext`, `Classical.choice`, `Quot.sound`. They are evidence for this review
only: not part of the library and not through `Check.lean`.
