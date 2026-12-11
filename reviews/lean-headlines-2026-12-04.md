# Independent review of the 15 proposed headline statements (2026-12-04)

Reviewer: an AI agent that wrote none of the statements, proofs or words. Subject: `lean/HEADLINE_SHEET.md`, "The short
sheet", read against `lean/STANDARD.md` 1.1 ("Review of headline statements"), `lean/POSTULATES.md` 1.0 and the sources
in `lean/QtaimProofs/`. The library's `--verify` run (84 modules) was taken as reported and not repeated.

This record approves nothing and records no state in `annotations.txt` or `approvals.json`. It is not a site review. No
file under `lean/` was edited.

## Verdicts, best first

"Fit" means the words claim no more than the statement and can be put before the maintainer as they are (register tags
aside, see "Register tags"). "Reword" means the theorem is sound and worth a headline, but the words or title need the
exact change given below.

| Rank | No. | Theorem (short) | Verdict | Main reason |
|---|---|---|---|---|
| 1 | 8 | `Open.dirac_charge_balance_box` | fit | words match; both Hermiticity hypotheses shown necessary |
| 2 | 3 | `Action.regional_action_derivative_of_vanishing` | reword (minor) | add one clause; the dropped "no equation" caveat |
| 3 | 4 | `Action.regional_action_identity_box` | reword | "box" is a spacetime box, time faces included |
| 4 | 12 | `Core.ckineticK_sub_ckineticG` | reword | K and G are not defined in the words |
| 5 | 14 | `Certify.Certificate.sound` | reword | positive weights and exponents are missing from the words |
| 6 | 10 | `Basins.ae_basin_max_of_morse` | reword | title cites S3; only the covering part is stated |
| 7 | 11 | `Basins.shell_not_covered` | reword | "smooth decaying" is not in this statement; "basins of points" |
| 8 | 5 | `OpenAtom.variation_eq_current_add_net_flux` | reword | "functional G" reads as the kinetic density G; maps need not be injective |
| 9 | 15 | `OpenAtom.schroedinger_virial_zero_flux` | reword (or restate) | injectivity caveat dropped; zero net flux already suffices |
| 10 | 13 | `Topo.poincare_hopf_molecule` | reword | no molecule in the statement; F7 untagged |
| 11 | 1 | `Lorentz.covariant_divergence_on_shell` | reword | title speaks of a boundary current; lambda is not fixed; a hypothesis is superfluous |
| 12 | 7 | `DiracStress.total_force_box` | reword | the Maxwell hypothesis restricts nothing; E5 untagged |
| 13 | 6 | `OpenAtom.Line.net_flux_does_not_select` | reword | title and "counterpart of 2" claim more than the example shows |
| 14 | 2 | `Lorentz.same_divergence_different_normal_component` | reword, or fold into 1 | equal divergence holds for every C2 field; no surface in the statement |
| 15 | 9 | `Select.zero_flux_limit_moving` | **replace** | elementary limit of a dot product; title claims convergence of surfaces |

No headline was found false, vacuous, or resting on a junk value that changes its meaning. Three have a junk or
degenerate corner that the words should not hide: 5 and 15 (signed Jacobian: a constant map satisfies everything and
gives 0 = 0), 12 (`c = 0`, stated on the sheet).

## How to read the findings

- **proved (R)**: proved in Lean for this review, in the scratch files listed at the end. These are not part of the
  library, have not passed its `--verify` audit, and are evidence for the review only.
- **proved (lib)**: already a theorem or example of the library.
- **argued**: reasoned here, not checked by Lean.
- **not settled**: neither a weaker hypothesis nor a counterexample was obtained.

## 1. `Lorentz.covariant_divergence_on_shell`: reword

**Words and statement.** Definitions unfolded (`gam`, `metric`, `spin`, `IsVector`, `IsTensor`, `ParityEven*`,
`current`, `covD`, `cpartial`, `bil`). The statement matches the sentence "there is one real lambda ... div Q = lambda
box(psi-bar psi)". The sheet's words leave "parity even" undefined (the annotation defines it). The title "what
covariance fixes in a boundary current" overstates: there is no boundary in the statement, and covariance fixes the
divergence only up to the number lambda, which depends on N and may be zero. "Hence the net flux through a closed
surface" is an inference not in this theorem; it needs a Gauss theorem and a surface bounding a region inside U, it is a
spacetime flux, and it is fixed only once lambda is.

**Vacuity, junk.** Not vacuous: `M = gam`, `N = form 1 0 1 0` satisfy all five matrix hypotheses (proved (R)), and the
free solution `witness` satisfies the field hypotheses (proved (lib), `witness_solves`). `A` carries no regularity; the
theorem is proved for every `A`, so no junk derivative weakens it. `q`, `m` are arbitrary (C1 fixes charge -1; this is
a generalisation).

**Hypotheses.**

| Hypothesis | Finding |
|---|---|
| `M_real` | **superfluous**: same conclusion without it, lambda still real, since `psi-bar gamma psi` is conserved for any complex coefficient: proved (R), `cov_no_M_real` |
| `M_parity` | necessary: `M = gamma^mu gamma5`, `N = 0` is a real vector and the conclusion fails on a uniform free solution: proved (R), `parity_needed_M` |
| `N_parity` | necessary: `N = i g gamma5`, `M = 0` is a tensor and the conclusion fails on the same solution: proved (R), `parity_needed_N` |
| `M_vector`, `N_tensor` | needed in general (arbitrary constant matrices have no reason to give a multiple of the box term): not settled, no explicit counterexample built |
| Dirac equation | needed; argued (off shell, `N = 0`, `M = gamma` has divergence not equal to any fixed multiple of the box term) |
| `ContDiffOn 2` | needed to give the second derivatives a meaning; a weaker class: not settled |
| `IsOpen U` | could be replaced by C2 and the equation on a neighbourhood of x: argued (same thing) |

**Exact replacement.** Title: "Dirac: covariance fixes the divergence of a one-derivative current up to one number".
Words: "In the standard representation, with g = diag(1,-1,-1,-1), psi-bar = psi^dagger gamma0 and D = d + i q A, let
Q^mu = psi-bar M^mu psi + sum_nu [psi-bar N^{mu nu} D_nu psi + (D_nu psi)-bar gamma0 N^{mu nu dagger} gamma0 psi] with
constant matrices M, N that obey the infinitesimal Lorentz vector and tensor rules, are parity even (gamma0 M^mu gamma0
= g^{mu mu} M^mu, and the same rule on both indices of N), and gamma0 M^mu-dagger gamma0 = M^mu. Then there is a real
number lambda, depending on the matrices and not on the potential, charge, mass or solution, such that for every twice
continuously differentiable Dirac solution on an open set, sum_mu d_mu Q^mu = lambda box(psi-bar psi) there." Does not
show: add "the value of lambda; any statement about a surface or a flux".

Notes outside the statement: lambda can be zero (argued: `N = 0` is allowed and gives it); the reality condition on `M`
is not needed (proved (R), `cov_no_M_real`).

## 2. `Lorentz.same_divergence_different_normal_component`: reword, or fold into 1

**Words and statement.** The In-words sentence matches. The title "the pointwise surface condition is not fixed" does
not: no surface, flux condition or atom occurs; one component is compared at one point. "Does not show ... that the two
divergences agree on every solution (supporting)" undersells and misleads: the two divergences agree on **every twice
continuously differentiable field, solution or not** (proved (R), `same_div_identically`). The difference is
`sum_nu d_nu(psi-bar sigma^{mu nu} psi)`, an antisymmetric superpotential. An expert will recognise the textbook
ambiguity of a conserved or Noether current; the words should say that this is what it is.

**Vacuity, junk.** Closed statement, no hypotheses (`m` any real). The field is smooth, so no junk.

**Hypotheses.** None to weaken. The statement itself can be strengthened as above.

**Exact replacement, claiming only the present Lean statement.** Title: "Dirac: two covariant currents with one
divergence and different components". Words: "The currents of the class of statement 1 with M = 0, no potential, and
N = g or N = g + sigma are both infinitesimally covariant and parity even, and have the same divergence everywhere on
the explicit field exp(-imt)(-2z, x+iy, 0, 0), where at (t,x,y,z) = (0,1,0,0) the y component of the first vanishes and
that of the second does not." Does not show: "that the field solves the free Dirac equation (supporting,
`witness_solves`); a surface on which either current has zero flux everywhere; that the equal divergences are special to
this field or to solutions (they are not, see this review)".

**Better, but a new statement for the maintainer.** Add `same_div_identically` to the library and state in the headline
that the two divergences are equal for every twice continuously differentiable field. Until then that fact rests on the
review scratch only.

## 3. `Action.regional_action_derivative_of_vanishing`: reword (minor)

**Words and statement.** The sentence matches. The theorem is calculus: the Lagrangian of `psi + e eta` is exactly
quadratic in `e`. The title says "Dirac" while no equation is assumed, and the sheet dropped the annotation's caveat
saying so.

**Exact addition.** Append to the words: "The dimension is any finite number and gamma0, gamma^mu any constant matrices;
psi is not assumed to solve any equation." Add to "Does not show": "that psi solves any equation".

**Vacuity, junk.** Not vacuous, with a region that really moves and a nonzero derivative (-1): proved (R),
`h4_instance` (one dimension, 1 x 1 matrices, psi = 1, eta = i x, regions [0, 1+e]). It is a toy, not a four-dimensional
Dirac field. All integrands are continuous on a compact set, so no integral is junk.

**Hypotheses.**

| Hypothesis | Finding |
|---|---|
| Lagrangian of psi zero on K | necessary: otherwise the boundary motion contributes (derivative 1 against 0): proved (R), `h3_needs_onshell` |
| continuity in measure | necessary: regions that jump to empty: proved (R), `h3_needs_continuity` |
| regions inside a compact K | used for integrability; could be replaced by a domination condition: argued, not proved |
| measurability | null-measurability should suffice: argued |
| psi, eta C1 everywhere; A continuous everywhere | on an open neighbourhood of K (A on K) suffices: argued |

## 4. `Action.regional_action_identity_box`: reword

**Words and statement.** Match, except that "box" is a box in the `n+1` coordinates of spacetime, so the flux includes
the two time faces. A QTAIM reader will take "box" and "surface flux" as spatial.

**Vacuity, junk.** `h4_instance` meets every hypothesis (proved (R)).

**Hypotheses.**

| Hypothesis | Finding |
|---|---|
| Dirac equation on all of K | **weaker suffices**: the equation on the box Omega_0 only, with the Lagrangian zero on K: proved (R), `box_identity_weaker` |
| continuity in measure | necessary: the volume form fails (`h3_needs_continuity`, proved (R)); carrying that to the flux form on the same data by `integral_divergence`: argued |
| `C1_adj` | used for the adjoint equation; counterexample when dropped: not settled |
| Omega_0 a box | any region with a Gauss theorem should do; not available in the library for Dirac: not settled |
| `a <= b` | needed for the orientation of the faces: argued |
| regularity, compactness | as in 3 |

**Exact replacement.** Replace "Omega_0 is a box" by "Omega_0 is a coordinate box in spacetime" and "through the faces
of the box" by "through all faces of that spacetime box, the two faces at constant time included".

## 5. `OpenAtom.variation_eq_current_add_net_flux`: reword

**Words and statement.** `Gval` is `integral over the label box of jac(Theta_s) * [(1/2)|grad psi_s|^2 + W |psi_s|^2]`,
`StatAt` is `-(1/2) lap u + W u = 0` and the same for v, `Nval` is the Jacobian-weighted integral of `lap rho_s`.
Three defects. (a) "the functional G" is undefined on the sheet and a QTAIM reader will take it for the gradient kinetic
energy density G(r) or its integral; it contains `W |psi|^2`. (b) The annotation's caveat that the integrals equal those
over the image only for an injective map with non-negative Jacobian was dropped; "family of maps of a box" admits folded
and constant maps. (c) `W = V - E` with E held fixed; there is no normalisation constraint.

The title "where the net-flux condition comes from" is acceptable only with the "Does not show" line as written.

**Vacuity, junk.** Not vacuous: `u = sin x`, `v = 0`, `W = -1/2` solves the equation everywhere (proved (R),
`h5_instance`), and any smooth variation and family may then be taken. Constant `Theta` gives 0 = 0. Existence of `N'`
is part of the conclusion, so no junk derivative.

**Hypotheses.**

| Hypothesis | Finding |
|---|---|
| stationary equation at the unvaried image points | necessary: a dilated interval with psi = 1, W = 1 gives derivative 1 against 0: proved (R), `h5_needs_equation`. It is already required only there |
| `a <= b` | needed (otherwise the box integral is zero and the face terms need not be): argued |
| u, v C3; alpha, beta C3 | C3 gives `lap rho` one derivative along the moving region; weaker: not settled |
| W C1 | weaker: not settled |
| Theta C2 | used for the divergence identity of the cofactors; weaker: not settled |

**Exact replacement.** "Let W be once, u, v and the trial variation (alpha, beta) three times, and a family Theta of
maps of a box twice continuously differentiable. Suppose psi = u + iv satisfies -(1/2) lap psi + W psi = 0 (W the
potential minus a fixed energy) at the unvaried image points. Let G_s be the integral over the box, weighted by the
signed Jacobian determinant of Theta_s, of (1/2)|grad psi_s|^2 + W|psi_s|^2 (this is not the kinetic energy density G),
and N_s the same weighted integral of the Laplacian of |psi_s|^2. Then N is differentiable at s = 0 and the derivative
of G there is the pulled-back flux through the faces of (1/2)(alpha grad u - u grad alpha + beta grad v - v grad beta)
plus N'/4." Add to "Does not show": "that G_s is the integral over the image set (needs injective maps with non-negative
Jacobian); normalisation".

## 6. `OpenAtom.Line.net_flux_does_not_select`: reword

**Words and statement.** The In-words sentence matches. The title and note do not. The example shows that for one fixed
state a vanishing integrated Lagrangian (zero **value** of the net flux) does not force the density derivative to vanish
at the ends. The condition in statement 5 concerns the **first variation** N' of the net flux under variations of state
and region; nothing here shows that N' vanishes for all variations on the interval from pi/4 (with fixed ends it is a
difference of derivatives of `u alpha`, generically nonzero: argued). It is also not the nonrelativistic counterpart of
2, which is about adding a superpotential to a current.

**Vacuity, junk.** Closed statement; the wave is smooth.

**Hypotheses.** None.

**Exact replacement.** Title: "A zero integrated Lagrangian does not imply zero flux at the ends". Words: as on the
sheet, followed by "so zero net flux through the two ends together does not imply zero flux at each end". Replace the
note by: "Concerns the value of the net flux, not the variational condition of statement 5."

## 7. `DiracStress.total_force_box`: reword

**Words and statement.** Match after unfolding (`CoupledAt`, `MaxwellAt`, `elec`, `mag`, `symMom`, `symFlux`, `totMom`,
`totFlux`, `DiracMatrices`). One thing a reader will not see: the external sources `rho_x`, `J_x` are arbitrary
functions with no equation, continuity law or link to nuclei. For `c != 0` and any C2 potentials and any spinor there
exist sources satisfying the Maxwell hypothesis everywhere (proved (R), `maxwell_never_restricts`). So `D1_maxwell`
defines the external sources as whatever is left over. The balance is still a real identity (it uses the Dirac equation
and fixes the force term), but it is not a statement that the potentials are produced by the electron and given nuclei.

**Vacuity, junk.** Not vacuous: the library's unnamed `example` in `DiracStressWitness` (uniform spinor at rest, uniform
external charge; both sides zero), with the matrix hypotheses for `stdAlpha`, `stdBeta` in the `example` of
`DiracStressMatter` (proved (lib)); and, by the result above, any C2 solution in any C2 potentials. `rho_x` is determined
by Gauss's law on the box at time t and is continuous there, so the force integral is not junk.

**Hypotheses.**

| Hypothesis | Finding |
|---|---|
| `D1_maxwell` | Faraday and no-monopole follow from the potentials; only Gauss and Ampere carry content, and they can always be met by choosing sources: proved (R) |
| Dirac equation near each point of the box | needed (the symmetrised balance differentiates it); weaker: not settled |
| `c != 0` | at `c = 0` Lean's `x/0 = 0` changes the definitions; counterexample: not settled |
| `alpha`, `beta` Hermitian | needed already for charge balance (see 8): argued for this statement |
| `DiracMatrices` | used to pass to the symmetrised tensor; counterexample: not settled |
| psi, A, phi C2 on all spacetime | near the box at time t suffices: argued |
| `a <= b` | argued as in 8 |

**Exact replacement.** After "with the electron and external sources" insert "(the external charge and current are
unrestricted functions, so Maxwell's equations here define them and constrain neither the potentials nor the spinor)".
Register: add E5 (named in the words but not tagged). Departures: besides C2, the field is the full classical self-field
of one c-number spinor, not the C3 default (Dirac-Coulomb-Breit); no gauge independence (D2) is shown.

## 8. `Open.dirac_charge_balance_box`: fit

**Words and statement.** Match. `n+1` space dimensions and any finite spinor size; no multiplication table is needed.
Real potentials are built into the types. Overlaps current headline 7 (`dirac_current_conserved`), which it extends to a
box.

**Vacuity, junk.** Not vacuous (uniform rest solution in the first `example` of `DiracStressWitness`; `stdAlpha`,
`stdBeta` Hermitian in the `example` of `DiracStressMatter`: proved (lib)). Integrands are continuous.
`A`, `phi` need no regularity.

**Hypotheses.**

| Hypothesis | Finding |
|---|---|
| `beta` Hermitian | necessary: `alpha = 0`, `beta = i`: proved (R), `beta_herm_needed` |
| `alpha` Hermitian | necessary: `alpha = i`, `beta = 0`: proved (R), `alpha_herm_needed` |
| equation on the box at time t | necessary (the two counterexamples are non-Hermitian forms of it; dropping it is trivial): argued |
| psi C1 on all spacetime | C1 near the box at time t suffices: argued |
| `a <= b` | argued: with one coordinate reversed the box is empty while other faces need not cancel |

## 9. `Select.zero_flux_limit_moving`: replace

**Words and statement.** The In-words sentence matches. The title "J0 surfaces tend to Bader's condition" does not:
there are no surfaces, `c` is only the index of an arbitrary family (no state solves any equation, `c` enters nothing),
the nuclei are unused, `n` need not be a unit vector (`n_c = 0` satisfies everything), and the limit `phi^dagger phi` is
not shown to be a density rho of any Schroedinger solution. Mathematically it is: a convergent sequence of vectors
dotted with a convergent sequence of vectors, each term zero.

**Vacuity, junk.** Hypotheses met by `decayingState` (proved (lib), `decayingState_locally_uniform`), with `x_c = 0` and
`n = e_2`, since the gradient is along the first axis (argued).

**Hypotheses.**

| Hypothesis | Finding |
|---|---|
| locally uniform convergence | **weaker suffices**: only `grad J0_c(x_c) -> grad(phi^dagger phi)(x)`: proved (R), `h9_weaker`. Pointwise convergence alone is not enough with moving points (a bump moving with the points): argued |
| phi C2 | not needed beyond the convergence just stated: proved (R) (`h9_weaker` takes any `phi`) |
| states C2 | built into the type `DiracState`; weaker: not settled |
| `x_c -> x` | only through the previous line |
| `n_c -> n`, zero flux for large c | necessary: argued |

**Replacement.** Preferred: `Basins.basinPartition_of_peaks` or `Basins.j0_partition` (S3 for the J0 selector under
stated conditions; the latter is not now marked as a candidate). Alternative with more content for a reader:
`Topo.relation_does_not_prove_completeness`, read with 13. **None of the three replacements has been reviewed here**;
each needs the same review before adoption. `j0_partition` labels atoms by the nuclei and assumes every peak sits at
one, whereas the E2 default labels atoms by the maxima of J0; its words would have to say so. If 9 is kept, retitle it "A pointwise zero-flux condition
passes to a limit of gradients" and add "no surface, wave equation or nonrelativistic limit of a solution is involved".

## 10. `Basins.ae_basin_max_of_morse`: reword

**Words and statement.** The In-words sentence matches (`Morse` only where rho > 0). The title says "(property S3)":
S3 also asks for measurability and disjointness of labelled basins; only covering is stated here (the rest follows for
distinct points by `basinPartition_of_covers`).

**Vacuity, junk.** Not vacuous: `ballDensity = exp(-r^2)` meets all four hypotheses (proved (R), `ball_morse`). `basin`
requires a trajectory for all later times with derivative, so no junk.

**Hypotheses.**

| Hypothesis | Finding |
|---|---|
| Morse | **weaker suffices**: countably many critical points where positive, conclusion then "a peak" (no direction of positive curvature) instead of negative definite: proved (lib), `ae_basin_peak`. Dropping countability and nondegeneracy altogether: false, `shell_not_covered` with the sphere of degenerate maxima and no negative definite critical point (the last clause argued) |
| positive a.e. | necessary: rho = 0: proved (R), `h10_needs_pos` |
| decay | necessary: rho = exp(x0): proved (R), `h10_needs_decay` |
| C2 | the flow must be defined; C1 with locally Lipschitz gradient: not settled |

**Exact replacement.** Title: "When the basins of maxima cover almost all of space (the covering part of S3)". Register:
add F6 (the Morse hypothesis).

## 11. `Basins.shell_not_covered`: reword

**Words and statement.** The In-words sentence matches. The title's "smooth decaying" rests on separate theorems
(`contDiff_shellDensity`, which gives C2, and `shell_decay`). "S3 can fail" is true for atoms labelled by **points**;
the sphere of maxima taken as one attracting set does cover almost everything (argued), and an expert would say so.

**Vacuity, junk.** Closed statement. Countable includes empty and finite.

**Hypotheses.** Countability is necessary: the family of all points of the unit sphere covers everything but the origin
(argued).

**Exact replacement.** Title: "A positive, decaying, twice continuously differentiable density for which no countable family of
point basins covers almost every point". Add to "Does not show": "that a sphere of maxima taken as one attractor fails to have a covering basin".

## 12. `Core.ckineticK_sub_ckineticG`: reword

**Words and statement.** The identity matches, but the sheet's words never define K, G or the density.

**Vacuity, junk.** Obviously satisfiable (constant orbitals, `A = 0`). `c = 0` holds by `x/0 = 0`, stated.

**Hypotheses.**

| Hypothesis | Finding |
|---|---|
| A differentiable at x | necessary as Lean defines derivatives: `A = |x|`, psi = 1 + x^2 at 0 gives K - G = 0 against -1 (junk zero derivative of a non-differentiable product): proved (R), `h12_needs_hA`. Differentiability of `A_k` along axis k only: argued to suffice, not proved |
| psi twice continuously differentiable at x | twice differentiable at x: not settled |

**Exact replacement.** "For finitely many complex orbitals psi_a with real occupations n_a in a real vector potential,
set pi = -i grad + A/c, rho = sum n_a |psi_a|^2, G = (1/2) sum n_a |pi psi_a|^2 and K = (1/2) sum n_a Re(conj psi_a
pi^2 psi_a). At a point where the orbitals are twice continuously differentiable and A differentiable, K - G = -(1/4)
laplacian rho."

## 13. `Topo.poincare_hopf_molecule`: reword

**Words and statement.** Match (`InwardAtInfinity`: the radial component of the gradient is strictly negative outside a
ball; `countType` counts negative Hessian eigenvalues; the Hessian is symmetric under C3, so its fallback value 0 for a
non-Hermitian matrix is never used). The title "of a molecule" has nothing behind it: no molecule, density or nucleus,
and cusps are excluded.

**Vacuity, junk.** Not vacuous: `pairDensity` (proved (lib), `relation_does_not_prove_completeness`); it is a polynomial
tending to minus infinity, not a density.

**Hypotheses.**

| Hypothesis | Finding |
|---|---|
| nondegeneracy | necessary: `-r^4`, one flat maximum, count -1: proved (R), `h13_needs_nondeg` |
| inward at infinity | necessary: rho = x, no critical point, count 0: proved (R), `h13_needs_inward` |
| S contains every critical point | necessary: argued (omit one maximum of `pairDensity` only). Satisfying the relation does not show completeness: proved (lib) |
| finiteness of S | not an extra assumption: follows from the others, `finite_zeros_of_inward` (proved (lib)) |
| C3 | C2 should suffice: not settled |

**Exact replacement.** Title: "The critical-point count n - b + r - c = 1 for a C3 function with inward gradient".
Register: add F7.

## 14. `Certify.Certificate.sound`: reword

**Words and statement.** `Certificate.check` also requires at least one Gaussian, **all weights and exponents
positive**, the centres inside the domain box and disjoint isolating boxes. The words say only "spherical Gaussians with
rational data"; since the checker rejects other signs, the theorem says nothing about them, and a reader would not know.
The set cardinality (`ncard`, which is 0 for infinite sets) is harmless: the second and third conjuncts force
finiteness.

**Vacuity, junk.** Not vacuous: `TwoGaussian.cert_accepted` and `three_critical_points` (proved (lib)). The checker is
a Lean function evaluated by the kernel, so nothing about the C library follows.

**Hypotheses.** The single hypothesis is acceptance by the checker. Positivity is what confines critical points to the
hull of the centres; dropping it would require another exclusion argument at infinity: not settled. Whether every Morse
model of this class has an accepted certificate: not settled, and not claimed.

**Exact replacement.** Replace "a sum of spherical Gaussians with rational data" by "a sum of spherical Gaussians with
positive rational weights and exponents and rational centres". Register: drop G2 (no claim about a program computing a
formula is assumed; the annotation does not tag it). F6 is concluded, not assumed.

## 15. `OpenAtom.schroedinger_virial_zero_flux`: reword (or restate)

**Words and statement.** Match as formulas (`virialSource = 2G - rho x.grad V`, `surfaceVirialField_l = sum_k x_k
sigma_kl`). The annotation's caveat on injectivity and the sign of the Jacobian was dropped; a constant map satisfies
every hypothesis and gives 0 = 0.

**Vacuity, junk.** Not vacuous and not trivial: psi = sin x on [pi/2, 3pi/2] with the identity map, V = 0, E = 1/2 has
zero flux at both ends and a source equal to 1 at pi: proved (R), `h15_instance`. (One dimension, nodes, no nucleus.)

**Hypotheses.**

| Hypothesis | Finding |
|---|---|
| zero pulled-back flux on **every face** | **weaker suffices**: zero **net** pulled-back flux of grad rho gives the same conclusion: proved (R), `virial_net_flux`. This matters for the title |
| some flux condition | needed (otherwise a quarter of the net flux remains, `Core.box_virial_stationary`): argued |
| psi C3, V C1 on all space | near the image of the box suffices: argued |
| Phi C2 | not settled |
| E real | complex E: not settled |
| `a <= b` | needed for the orientation of the faces: argued, as in 8 |

**Exact replacement.** Insert after "smooth image of a box (written on the box)": "with the signed Jacobian determinant
as weight, which is the integral over the image when the map is injective with non-negative determinant, and need not
be otherwise". Add to "Does not show": "that x is measured other than from the coordinate origin (the surface virial
and the source both depend on that origin; the annotation says so and the sheet dropped it)"; and "that zero flux on each face is needed: zero net flux gives the same identity (not yet a library
statement)". Better: add the net-flux form to the library and make it the headline, with the face-wise form as a
corollary. That is a new statement and needs the maintainer.

## Register tags

All IDs on the sheet exist in `POSTULATES.md` 1.0. The sheet's tags are the ledger's (inherited through dependencies),
so several name entries that are not assumptions of the statement, and a few that are assumed are missing. Entries are
approved as entries; none of this approves a theorem.

| No. | Missing | Listed but not assumed by the statement | Departures from approved defaults to state |
|---|---|---|---|
| 1 | | | C1 generalised: any charge q |
| 2 | | | C1: no coupling (free field) |
| 3 | | C1 (any matrices, any dimension) | |
| 4 | | | any dimension and matrices with the adjoint relation |
| 5 | | F4; of E1 only the representative is used, not the zero-flux atom | |
| 6 | | of E1 only the representative is used | |
| 7 | E5 | | C2 (stated); C3 (not stated) |
| 8 | | | |
| 9 | | C1, C4 (states solve nothing; nuclei unused) | E2 default J0, named |
| 10 | F6 | | covering part of S3 only |
| 11 | | | |
| 12 | | | |
| 13 | F7 (the sheet's note says so) | | |
| 14 | | G2; F6 is a conclusion | |
| 15 | | B4, B5, F4 (inherited) | |

Two inconsistencies are left to the maintainer. **F3** (solutions exist with the assumed regularity) is tagged on 3, 4,
5, 6, 8 and 15 and not on 1, 2 and 7, although all but 3 take a solution as hypothesis or example and none proves or
needs a general existence statement; 3 assumes no solution at all. One convention should be applied to all. **C2**
(positive-energy projector): the sheet declares a departure only for 7. Statements 1 to 4 and 8 are also about one
unprojected c-number field; 7 differs in that the field acts on itself, where a projector would matter. Whether the
others must declare it too, under "a theorem that departs from a default must say so", is the maintainer's reading.

## Points across the sheet

- The sheet dropped caveats that the annotations carry (3: "that psi solves any equation"; 5 and 15: injectivity and
  orientation). The words adopted into `annotations.txt` should not lose them.
- 5, 6 and 15 concern one-particle, nonrelativistic, smooth fields and images of boxes; none constructs an atom. The
  titles of 6, 9 and 13 are where a QTAIM reader would most likely read more than is shown.
- `STANDARD.md` asks for 10 to 15 headlines. If 2 is folded into 1 and 9 replaced, the count stays within that range.

## Scratch files

In `/run/media/ecbrown/ssd4t/ecbrown/lean-review/scratch/`, compiled with `run.sh` against a copy of the library's
built `.olean` files (`../work/`), two Lean threads, `nice -n 15`; Mathlib was not compiled.

| File | Content | Result |
|---|---|---|
| `R1.lean` | 1 without the reality condition | compiles |
| `R2.lean` | 1: the two parity counterexamples and a matrix instance | compiles |
| `R3.lean` | 5, 8, 9, 12, 15: instances, weaker hypotheses, counterexamples | compiles |
| `R4.lean` | 2 for every C2 field; 3 and 4: moving instance, counterexamples, weaker box form; 7: sources always exist | compiles |
| `R5.lean` | 10: Morse instance and counterexamples; 13: counterexamples | compiles |

The final logs (`R1.log` to `R5.log`) show no error, and each `#print axioms` line in them lists only `propext`,
`Classical.choice` and `Quot.sound`; no `sorryAx`. Every item labelled "proved (R)" above refers to a theorem in these
final files. A checksum of every file under `lean/` (excluding `.lake`) taken before the review matched at the end.
