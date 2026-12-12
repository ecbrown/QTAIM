# Gaps: what the site's claims need that is not yet proved

Written by hand on 2026-12-04, revised the same day after two merges of proof streams. "Not found" means a text search
of Mathlib v4.36.0 (commit `fc4f59e5`) and, where said, of the physics library Physlib (commit `5fc5dfb1`, Apache-2.0,
read only, not a dependency, not compiled here) turned up nothing; it is not proof of absence. Not every stream
searched both. Effort is a rough judgement for someone fluent in Mathlib: S is days, M is weeks, L is months.
Priority 1 is first. `HEADLINES.md` records maintainer-approved statements and `STATEMENTS.md` gives their scopes. "Proved"
below always means: under the hypotheses written in the statement.

## Supporting proofs added since the gap register

- [BasinBoundaryFlux.lean](QtaimProofs/BasinBoundaryFlux.lean) gives pointwise zero gradient flux on a local regular basin frontier for a tame flow. It proves openness given an attracting neighborhood and gives a Morse \(J^0\) partition over all peaks. General regularity and adjacency of molecular frontiers remain open.
- [TwoCentreBoundary.lean](QtaimProofs/TwoCentreBoundary.lean) identifies both full basins and their common IAS for the explicit smooth two-centre density. Its saddle basin is the separating plane, including the BCP itself.
- [BKChartCrossingStrict.lean](QtaimProofs/BKChartCrossingStrict.lean) proves unique crossing of a differentiable launch level with strictly inward ascent, for an exterior trajectory converging to an enclosed attractor. The numerical solver still needs certified cores, whole-basin change of variables and numerical error bounds.
- [BKCoreBasin.lean](QtaimProofs/BKCoreBasin.lean) proves that a compact signed core with one stationary point and a strictly inward Lie derivative belongs to the point's basin. The remaining numerical certificate must verify the hypotheses on the stored field.
- [OpenAtomGraphFlux.lean](QtaimProofs/OpenAtomGraphFlux.lean) proves Gauss flux on a vertical graph slab with two caps and four side faces. The general curved atomic-boundary theorem remains open.
- [OpenAtomLaplacian.lean](QtaimProofs/OpenAtomLaplacian.lean) proves, for one particle in a real potential, the time-dependent first variation of the action of the Laplacian representative of the Lagrangian density over any smooth family of images of a box. Off shell it is the field equations contracted with the variation, a current-flux term and the density carried by the displacement of the boundary; on a solution only the current-flux term remains, with no term in the variation of the net flux of the gradient of the density. The cases of a fixed region and of a box at rest are written out. Regions built from the density (basins that move with the state), many electrons, a vector potential and the converse (the equations from stationarity) remain open.
- [JointMovingBalance.lean](QtaimProofs/JointMovingBalance.lean) specializes moving-region continuity to the nine Cartesian coordinates of three particles on a common time slice. It identifies the relative current and sweep over a regular transported region. Applying it to molecular joint basins requires verification of the geometry and continuity hypotheses.
- [ManyBodyKinetic.lean](QtaimProofs/ManyBodyKinetic.lean) proves the inverse-mass-weighted \(K-G\) identity from actual second derivatives of the smooth spin-summed joint density. The regional flux statement also requires the divergence theorem for the selected domain and control at collision faces.
- [IsotopeReflection.lean](QtaimProofs/IsotopeReflection.lean) proves the reversed-pair population sum and the homonuclear half population by change of variables under a measure-preserving involution. Basin exchange and coverage hold almost everywhere, allowing a null dividing surface. The result projects the reflected entries of the isotope table once the state and basin reflection hypotheses are established.
- [DiracActionVariations.lean](QtaimProofs/DiracActionVariations.lean) proves the exact second variation and zero third and higher variations for compactly supported affine variations of the Dirac field over a fixed box. Variations in the state-selected shape remain open.
- [IndicesMixedRdm.lean](QtaimProofs/IndicesMixedRdm.lean) proves discrete three-to-two-to-one contractions and trace identities for a pure state with one particle in each of three distinguishable finite species. Continuum and mass-weighted basin extensions remain open.
- [BosonPolynomialCCR.lean](QtaimProofs/BosonPolynomialCCR.lean) represents the bosonic creation and annihilation relations on polynomials with arbitrary species and mode labels. The combined orthosymplectic algebra and Hilbert-space operator domains remain open.
- [SpacetimeSignatureCount.lean](QtaimProofs/SpacetimeSignatureCount.lean) counts five full-rank and fifteen total 3+1 Hessian characters. [SpacetimeCriticalConstraints.lean](QtaimProofs/SpacetimeCriticalConstraints.lean) proves the stationary-worldline result and the conditional four-dimensional alternating count and parity. A complete root census for a named local action density requires a separate state and domain certificate.

## Core QTAIM

| Priority | Needed for | Proved here now | Still missing | Effort |
| --- | --- | --- | --- | --- |
| 1 | Surface identities on atomic boundaries: divergence theorem on a bounded region with curved boundary, surface measure and normal | Boxes (also cut and punctured by a box); smooth images of boxes in pulled-back form (`OpenAtom*`); on regions invariant under a bounded Lipschitz C1 field, integrals of `div(g V)` vanish as volume integrals, so `L(Omega) = 0` and `K = G` over basins of tame densities (`BasinInt*`) | Every surface expression: pointwise zero flux, a normal, the surface force and virial, the generator current as a surface integral. Needs Gauss-Green for sets of finite perimeter, or stable manifolds and a divergence theorem on such domains; text search of Mathlib found neither | L |
| 1 | Atomic basin as a geometric object: openness, interatomic surface as a stable manifold | Basins of gradient flows are Borel and disjoint; they cover almost every point under stated hypotheses (`Basins*`); a null-set substitute for the stable manifold theorem; basins at point singularities (`Cusps*`) | Shape, openness in general, interatomic surfaces as smooth surfaces with zero flux; no stable manifold or Hartman-Grobman theorem found | L |
| 1 | `K - G` with complex orbitals and a vector potential | Done pointwise, with box integrals (`CoreComplexKinetic`) | Spinors and spin-magnetic terms | S to M |
| 1 | Local virial and Ehrenfest force identities and box forms | Done for one orbital in a multiplicative potential (`CoreLocalForce`); integrated balance over smooth images of boxes (`OpenAtom*`); force and virial with point nuclei inside a box, stationary (`CuspsClass`); many-electron forms on configuration space and boxes for smooth solutions (`ManyBody*`) | Bader's atomic virial theorem on a zero-flux basin (surface virial); vector potential in the force identity | L for basins |
| 2 | Schwinger's variation of an open atom | Variation with a given moving family of regions (`OpenAtom*`); on a stationary one-particle state, volume form over families of invariant regions, assuming continuity of the family in the volume integral (`BasinInt*`) | That basins vary continuously with the state; a family with moving boundary and nonzero derivative as an example; surface form | L |
| 2 | Chain rule for the Hessian at a critical point | Done (`CoreHessianChange`) | Link between the `Topo` and `Core` Hessian definitions | S |
| 2 | Certification of a critical point | Krawczyk and inertia theorems; a kernel-run checker for positive sums of spherical Gaussians (`Certify*`) and for rational Gaussian-basis models with polynomial factors and mixed signs (`Densities*`); complete topology of one rounded H2/STO-3G density | The library's `certified` flag is still a sampled test; certificates for real molecules beyond small examples (kernel cost); exact wave functions; LiH is complete only in a cylinder (optional build) | L |
| 3 | `n - b + r - c = 1` (Poincare-Hopf) | Done for C3 densities on R^3 with inward gradient at infinity and nondegenerate listed critical points; periodic cubic cell (`Topology*`); fields on R^n by the degree integral | Cusps, degenerate points, general lattices, manifolds | M to L |
| 3 | Regularity and Kato cusp for Coulomb eigenfunctions; point nuclei | Radial cusp condition under an assumed derivative bound (`CoreRadialCusp`); classes of densities with point singularities, Gauss, zero flux on boxes, atoms by arrival (`CuspsClass`, `CuspsFlow`); smoothness of one-particle states for smeared potentials from the Fourier side, a state assumed (`CuspsRegularity`) | That any Coulomb eigenfunction lies in these classes; existence of eigenstates; Poincare-Hopf with cusps; zero flux on curved atoms with cusps | L |
| 3 | Energy partition (IQA) | Sums over cut boxes and over countably many basins; two-point region integrals over groups (`IndicesAdditivity`) | Coulomb integrability for actual densities; surface forms on punctured basins | M to L |
| 3 | Population statistics and delocalization indices | Identities for position laws, determinants and finite-basis RDMs (`Indices*`) | Occupations at most 1 from antisymmetry; identification of three-centre determinant formulas with correlated cumulants | M |
| 3 | Integral formulas used by the C code | Primitive overlap, kinetic, attraction and repulsion integrals and truncation bounds (`Integrals*`) | Contraction, spherical transform, loops, rounding: nothing about the program | not a theorem about code |

### Upstream search record

Kept from the first version of this file, written before the proof streams were merged. It concerns the upstream
libraries only.

| Needed for | Mathlib | Other Lean libraries |
| --- | --- | --- |
| Divergence theorem on a bounded region with a smooth or piecewise smooth curved boundary, and surface integrals there. Every atomic-property surface identity depends on it | Boxes only (`DivergenceTheorem.lean`); manifolds with boundary exist, integration of forms on them not found; no coarea formula found | Stokes for smooth singular cubes, preprint arXiv:2605.01028 (not examined beyond its abstract) |
| Atomic basin: the set of points whose gradient path ends at a maximum; invariance, openness, the interatomic surface as a stable manifold with zero flux | Existence and uniqueness for ODEs, integral curves; no stable manifold or Hartman-Grobman theorem found | None found |
| Complex orbitals and a vector potential in `K - G = -(1/4) laplacian rho` | Enough | None needed |
| Local virial and Ehrenfest force identities from the Schroedinger equation, then their box forms | Enough for smooth functions on boxes | Physlib has a classical particle virial and hydrogen radial material; no quantum local virial found |
| Schwinger's variation of an open atom: the boundary moves with the field, and zero flux is what closes the principle | No shape derivative or transport theorem found | Physlib has Euler-Lagrange and first-variation material with fixed domains |
| Chain rule for the Hessian at a critical point under a smooth change of coordinates, completing the invariance of (rank, signature) | Enough | None needed |
| Certification of a critical point (interval Newton or Krawczyk: existence and uniqueness in a box) | Contraction mapping and inverse function theorems; no verified interval pipeline for our densities | Not searched |
| `n - b + r - c = 1` (Poincare-Hopf or Morse theory) | Not found | None found |
| Regularity and the Kato cusp for Coulomb eigenfunctions; basins with non-smooth maxima at nuclei | Sobolev inequalities and distribution-based spaces; unbounded operators (`LinearPMap`) | Physlib has a Kato-Rellich file |
| Energy partition (IQA): sums over disjoint regions, and the surface form on punctured basins | Measure-theoretic additivity is available | None found |

## Actual densities

| Priority | Needed for | State | Effort |
| --- | --- | --- | --- |
| 1 | That wave-function densities meet the theorems' conditions | Gaussian-basis densities are analytic and decay; positive almost everywhere if occupations are nonnegative and not identically zero (`Densities*`). For the rounded rational RHF/STO-3G model of H2 (and, in the optional build, of H3+) every condition of the basin partition and Poincare-Hopf theorems is discharged; the exact molecules are not covered | L beyond small bases |
| 1 | Inward gradient at infinity (F7) | Two sufficient classes proved; a strictly positive finite-Gaussian density violates it about every centre (`planes_not_inward`). Open: shared smallest exponent with mixed signs, d or higher diffuse functions | M |
| 2 | Countably many critical points without a certificate | Fails by symmetry for a filled-p-shell form (`shell_uncountable`); no short criterion known for asymmetric molecules | M to L |
| 2 | Agreement of the C library's evaluation with the formula certified | Not checked | outside these files |

## Dirac and Maxwell

| Priority | Needed for | State | Effort |
| --- | --- | --- | --- |
| 1 | Time-dependent squared Dirac equation | Done for smooth fields (`DiracSquaredTime`); finite differentiability open | S to M |
| 1 | Gordon decomposition | Done (`DiracGordon`) | |
| 1 | Maxwell stress and Poynting identities, force balance on a box | Done for boxes at rest (`DiracMaxwell`) | M for moving or curved regions |
| 2 | Stress tensor and Noether identities of the coupled fields | Balance identities pointwise and on boxes for one c-number field, verified from the equations (`DiracStress*`); not derived from symmetries, no covariant formulation, no curved regions | M |
| 2 | Gauge covariance | Dirac equation and bilinears done (`DiracGauge`); squared equation not | S |
| 2 | Many electrons | Balances for orbital-restricted dynamics in a finite set, formal unprojected first-quantised equations, truncated field models, projector of a finite matrix (`ManyBody*`). Missing: the antisymmetric space over L2, self-adjointness, the exact positive-energy projector, existence of self-consistent solutions, untruncated fields. Interacting four-dimensional QED is not constructed (register D5) | L or open |
| 3 | Nonrelativistic limit with an error bound | Nothing | L |
| 3 | Dirac-Coulomb operator: self-adjointness, spectrum, behaviour at the nucleus | Only a model power `r^(-b)`: Gauss across it holds iff `b < 1` (`CuspsDirac`) | L |

### Upstream search record

Kept from the first version of this file, written before the proof streams were merged. It concerns the upstream
libraries only.

| Needed for | Mathlib | Other Lean libraries |
| --- | --- | --- |
| Time-dependent squared Dirac equation, and finite differentiability instead of smoothness | Enough | None found |
| Gordon decomposition of the current | Enough | None found |
| Maxwell stress and Poynting identities with sources; force balance on a box | Enough on boxes | Physlib has electromagnetism, including a box charge conservation statement |
| Stress tensor and Noether identities of the coupled Dirac-Maxwell fields | Enough pointwise | Physlib states QED Lagrangian terms in a jet algebra; variational derivation listed there as future work |
| Gauge covariance of the Dirac and squared equations | Enough | Physlib has gauge transformations of the potential |
| Nonrelativistic limit with an error bound | Little ready-made | None found |
| Dirac-Coulomb operator: self-adjointness, spectrum, behaviour at the nucleus | Not found | Physlib material on spectral theory, not on Dirac-Coulomb as far as searched |

## Dyadics and the geometric algebra

| Priority | Needed for | Mathlib | Ours | Effort |
| --- | --- | --- | --- | --- |
| 1 | General grade decomposition of `(B A)(B C)`: scalar, bivector and four-vector parts for arbitrary matrices | `equivExterior`; no grade projection for the product found | Commutator part in general; grade 0 and grade 4 shown on matrix units | M |
| 2 | Rotations implemented by Spin elements (rotors), not only by the induced algebra automorphism | Spin group (`SpinGroup.lean`) | Equivariance under the induced automorphism and the infinitesimal commutator | M |
| 2 | Bosonic factor `M_B` (Weyl algebra) and the orthosymplectic superalgebra of `G_chem` | No Weyl algebra or superalgebra of this kind found by name | Nothing | L |
| 2 | Position-dependent fields: `B M(r)` and derivatives | Continuous linear maps over the reals with a chosen topology on the algebra | Pointwise only | S |
| 3 | The specific 256-blade product of `src/qtaim_ga44_plugin.c`, shown to be this Clifford algebra | Enough in principle | Witt pairs shown to be an isometry over the reals | M; says nothing about floating point |

## Open regions and selectors (`POSTULATES.md` section S)

| Priority | Needed for | State | Effort |
| --- | --- | --- | --- |
| 1 | S3 for J0: basins of `grad J0` cover space up to measure zero (register F5, F6) | Proved for J0 twice continuously differentiable, positive almost everywhere, vanishing at infinity, with countably many critical points and all peaks labelled (`Basins*`); false for some smooth states (a sphere of maxima). Open for point nuclei with J0, and for degenerate critical sets without a convergence theorem. No actual Dirac state is shown to meet the hypotheses | L |
| 1 | Layer 0 for deforming and curved regions, with surface terms | Compact regions in volume form; smooth images of boxes (`OpenAtom*`) | L for general surfaces |
| 2 | Point and finite nuclei for J0 (S2, S6) | Gradient-flow atoms at point singularities and a model Dirac power (`Cusps*`); the approved selector design (`Selector.lean`) is unchanged: `basinOf` collapses at a cusp and `cuspAtom` is a proposed replacement there | L |
| 2 | S5: large and small component hypotheses; convergence of basins | The limit of the zero-flux condition at a point, under assumed convergence | L |
| 2 | Boost behaviour of J0 stated and shown (not covariant) | Only translations claimed; rotations not stated | S to M |

## Findings about the C code and CONVENTIONS section 6 (not theorems about the C code)

- **Normalisation.** The identities need `w_i . w^j = delta_ij`, that is `w_i w^j + w^j w_i = 2 delta_ij`. It is written
  in the comment of `src/qtaim_ga44_plugin.c`; CONVENTIONS section 6 states `B_M` and the commutator identity but not
  this normalisation, and should.
- **`g_4` is shared.** `g_4` is the `p` vector of the first Witt pair (`g_4`, `g_6`, `g_7` pair with `g_1`, `g_2`,
  `g_3`) and half of the conformal pair (`g_4`, `g_5`). So the `G_{1,1,0}` and `G_{3,3,0}` factors listed in section 6
  are not orthogonal: `w_1 ^ w^1 = g_1 g_4` anticommutes with `D_vir = g_4 g_5` (by hand, and independently in
  `reviews/lean-proofs-2026-12-04.md`).
- **"Bijective", "lossless", "isomorphism"** hold onto the span of `w_i ^ w^j`, for linear structure and commutator
  only (`recover_loses_ww`, `bivector_not_multiplicative`).
- **The `certified` flag** of `qtaim_refine_and_certify_cp` is a sampled test, not a proof
  (`Certify.sampled_jacobian_test_not_sufficient`; the audit is in the certify stream's notes, outside this directory).
- **Proposed C test (not applied).** The test near line 473 of `tests/test_qtaim_c.c` compares recovered matrices, to
  which some bivectors are invisible. Compare the whole multivector instead:

```c
/* after qtaim_mv44_commutator(&BA, &BB, &BC); MC_ref = MA MB - MB MA */
qtaim_mv44 BC_ref;
qtaim_dyadic3x3_to_witt44(MC_ref, &BC_ref);
for (int b = 0; b < QTAIM_GA44_DIM; ++b)
    if (fabs(BC.c[b] - BC_ref.c[b]) > 1e-14) return 1;
```

## Lean track of 1.8.0: spheres, symmetry, responses (2026-12-05)

Supporting statements, not reviewed on this line: `BasinsSphere`, `BasinsSymmetry`, `BasinIntResponse`. What the plan's
boxes still lack:

| Plan box | Proved here | Still missing |
| --- | --- | --- |
| Spheres about maxima | A Euclidean ball on which a C1 flow, resting at the center, points strictly inward everywhere else is kept and lies in the basin of the center; the flow need not be a gradient | That a given density has such a ball, and how large; point nuclei and cusps (the field is C1 everywhere; `Cusps.dominant_cusp_attracts` is a different statement at a cusp); evaluating the inward condition for a computed density |
| Symmetry projection | Basins and basin integrals under isometries `x -> A x + c` the flow commutes with; fixed points are neither left nor reached; one explicit density with a fixed plane through the interior of two basins | Reduction of an integral to a fundamental domain or to one atom per orbit as a stated sum; that a wavefunction or density has a symmetry; anything about the surfaces between atoms |
| Responses and moving regions | Over a region carried by a parameter-independent flow, the derivative is a fixed-region part plus a boundary-shift part (volume form); face-integral forms on boxes and smooth images of boxes | That basins of a perturbed density are carried by such a flow (only rigid translation, `BasinInt.hasDerivAt_translating_basin`); a surface form on other regions, in particular basins (needs Gauss on curved boundaries: the first row of the table under "Core QTAIM"; `OpenAtomGraphFlux` gives the flux through a vertical graph slab); carrying fields that depend on the parameter; second and higher orders; a pointwise criterion for the derivative in the mean, which is assumed |

Overlap with modules already on dev, kept (nothing was merged). `Basins.inward_ball_subset_basin` is, for a gradient flow of a twice continuously differentiable density and a radius R not zero,
a case of `BKCoreBasin.signedCore_subset_basin` (core: the ball; chart: |x - a|^2 - R^2; its hypotheses follow from the inward condition: the chart is inward at the boundary, and the center is the only
stationary point of the ball). That reduction is argued here, not proved in Lean. The new statement takes any once continuously differentiable flow, gradient or not, and the inward condition on the whole
punctured ball. `BasinBoundaryFlux.isOpen_basin_of_attracting_neighborhood` is related and not repeated: it gives that the whole basin of a tame flow is open when an open neighborhood of the attractor lies in
it, while `Basins.mem_interior_basin_of_inward` gives only that the center is an interior point. That the two maxima of `Basins.fixed_plane_not_boundary` are interior points of their own basins also follows
from `Basins.twoDensity_attractor_basin` of `TwoCentreBoundary` (each basin is an open half space); that module also gives the stable set of the saddle and the common frontier, which this one does not.

## Schwinger's principle and the atom of a Dirac electron (2026-12-05)

Supporting statements, not reviewed on this line: `DiracBoundary`, beside `DiracRegionalAction`, `DiracTotalDivergence`,
`DiracCovariantCurrents` and `HeadlineLorentz`. Here "the first-order form" is the integral over the unvaried region of
the linearized first-order Lagrangian (on a box, the flux of its boundary current), and it stays that when a density is
added. Asking it of a region is a choice (B5), and so is holding it there. For the first-order action alone it asks
nothing of any family of regions (headline 2), so nothing there distinguishes one region from another. With an added
density it holds exactly when the integral of that density over the varied regions is stationary
(`first_order_form_iff`): a condition on the family of regions through one net number, which depends on the density
chosen, also through terms that vanish on the solution (`value_on_solution_does_not_fix_condition`). Had the linear
part of the sum been asked instead, a density that vanishes on the solution would ask nothing of any region (argued;
headline 2 is proved for the first-order Lagrangian only).

Other statements there concern values and currents, not that condition: zero net flux of the gradient of J0 through
boxes does not give zero flux at every point of their faces (`density_net_flux_zero_not_pointwise`); no bilinear,
parity-even covariant current with constant matrices and at most one derivative has, on all free solutions, a
divergence equal to a non-zero multiple of the Laplacian of J0 (`no_covariant_divergence_is_frame_laplacian`); the
squared action paired with psi^dagger has the value -(1/4) laplacian J0 on eigenstates, but the equation it gives by the
standard variation (not proved) holds for them only where E or psi vanishes (`psi_dagger_squared_value`,
`psi_dagger_equation_iff`). The claim table, with the lines that are only derived on paper (time reversal, a Gordon
companion current that vanishes on solutions and, with the first-order form held, still imposes a condition no region
of positive volume meets, the Maxwell field), is in `JET_MAPPING.md`, section 5.

| Priority | Still missing | Effort |
| --- | --- | --- |
| 1 | A classification of the currents that vanish, or are conserved, on solutions but not off them, and of the sets of trial variations for which some surface satisfies the condition | M |
| 2 | The Gordon companion example in Lean: its divergence at first order for the variation by x3 alpha3 (derived in the mapping) | S |
| 3 | The other reading of the first-order form for an added density that vanishes on the solution, the linear part of the sum: that it then asks nothing of any region (argued from headline 2) | S |
| 2 | The dynamical Maxwell field: its Lagrangian does not vanish on solutions, so a moving region keeps a field boundary term; no Lean statement (the volume form of that term follows from `BasinInt.hasDerivAt_response_carried`, argued) | M |
| 2 | Many electrons and a no-pair projector; point nuclei; states of finite norm | L |
| 3 | The Euler-Lagrange equation of the action paired with psi^dagger, derived in Lean; the family L†L + c S†S as representatives (only its Laplacians are compared) | S |

## Polymomentum rows beside Schroedinger, Bader and Dirac (2026-12-05)

Supporting statements, not reviewed on this line: `JetRows`. The line-by-line mapping, with what is only derived on paper
and what is proposed, is `JET_MAPPING.md`.

| Priority | Still missing | Effort |
| --- | --- | --- |
| 1 | Many electrons: the rows on configuration space integrated over the other particles, as one statement (tools: `ManyBody.DomC1.D_marg`, `ManyBody.DomC1.integral_D_removed`) | S |
| 1 | The restriction of the added total derivatives by global phase and rotation invariance | S |
| 2 | The Dirac balance of a moving region (joining the coordinates of `dirac_current_conserved` to `OpenAtom.balance_moving_image`) | S |
| 2 | The dilation (virial) row and its weight | S |
| 2 | The nuclear-frame Dirac row of a variation by gamma0 psi and the identity tying it to the gradient of J0 and a spin term (derived in the mapping, not in Lean) | S |
| 2 | The speed of a zero-flux wall at a bond critical point and along a separatrix, which needs differentiable dependence of stable manifolds on the density | M |
| 2 | Every line on atomic basins in place of smooth images of boxes (register F4) | L |

Overlap kept. `Jet.basin_two_half_space` and `Jet.basin_two_eq` repeat `Basins.twoDensity_attractor_basin` of `TwoCentreBoundary` for `twoDensity`.
The first two conjuncts of `Jet.zero_flux_wall_speed_is_not_level_set_speed` (the basin of the translated maximum is a half space and its frontier a plane) are translates of `twoDensity_attractor_basin` and
`twoDensity_attractor_frontier`, and the first-axis component of the gradient in its third is the translate of `twoDensity_plane_zero_flux`; the vanishing time derivative and the nonvanishing gradient off the axis are not in that module.
`Jet.phase_balance_moving_image` is `OpenAtom.balance_moving_image` for the Schroedinger density and its probability current; its proof applies that theorem.

## Certificate for the toy's Gaussian sum (2026-12-05)

Supporting statements, not reviewed on this line: `CertifyWide`, `CertifyTetra`, for the preset `tetra` of the toy of the
1.8.0 line (`dev/toylc`, branch `dev-1.8.0-toy`, `TOY_LC.md`, commit b30cb62): four spherical Gaussians with dyadic
data.

- `TOY_LC.md` expects this preset to be certified by `Certify.Certificate.sound`. The box test of that checker rejects
  the small boxes centered on the first two maxima (kernel: `CertifyTetra`, `narrow_exp_rejects`): `Certify.Iv.exp`
  gives [0, 1] below exp(-8), and the Gaussian of the fourth center has exponent about -8.4 and -8.03 there. Boxes
  of half width 0.06 about those maxima, with centers moved toward that center (by 0.06 and 0.005) so that their
  midpoints stay above exp(-8), pass the same box tests (kernel, in a scratch file kept with the generator in the
  research code, not in this tree; preconditioner the inverse Hessian at the midpoint rounded to three digits). A
  certificate under that checker for the whole preset, its tree included, was neither found nor ruled out: it was not
  attempted. `CertifyWide` uses the enclosure of `DensitiesEnclosure` instead; nothing existing changed.
- In the default build: eleven critical points, exactly one in each of eleven boxes of side at most 1/100000 about the
  listed points, nondegenerate, of the listed types (`eleven_critical_points`), and what an accepted subdivision tree
  adds (`census_of_tree`).
- Not on this line: the tree itself and its script. On the 1.8.0 line (branch `dev-1.8.0-lean`, `optional-tetra/`) they
  were built and replayed on 2026-12-05 with the three standard axioms, and an accepted tree gave that there are no
  other critical points (`Certify.Tetra.census`, a headline of that optional build, approved there). On this line no
  tree is built or checked, so the completeness of the critical set is not proved here. Whether the optional build comes
  onto this line is the maintainer's decision.
- The census is that of the exact data. The independent review of the 1.8.0 line finds numerically that lowering the
  third exponent by 0.6% already gives nine critical points.

| Priority | Still missing | Effort |
| --- | --- | --- |
| 1 | Completeness inside the default build. It can be moved there as it is, at a cost: the check pays the tree's kernel time (about 9 minutes on one thread) three times, and the about 700 generated declarations (179 pieces and 178 joins, a definition and a theorem each) would each need an annotation. A much cheaper enclosure (exact integer arithmetic was only prototyped, without soundness proofs) would lower it. On the 1.8.0 line the maintainer chose to keep the tree optional | S, or M with a new enclosure |
| 1 | The line where three basins meet at ring point 9 (listed point 9), the thin third sector at listed point 10, and which maxima each bond point joins: needs stable manifolds or validated integration | L |
| 2 | Poincare-Hopf and the basin partition for this sum (inward gradient at infinity and a bridge to `DensitiesComplete`); the counts 4 - 5 + 2 - 0 = 1 are only arithmetic here | S |
| 2 | Values of the function at the critical points, and that no isometry keeps the sum | S |
| - | That the C code of the toy evaluates this function and that its Newton search found these points: tests, not theorems (register G2) | |

## Supporting proofs brought from the 2.0 line (2026-12-11)

Supporting statements, no approval carried over: `AimSurfaceTransport`, `AimRelativisticSurface`, `AimAtomicEnergy`,
`AimQuantumMetric`, `AimLengyelRGA`, beside `AimCurvedGauss` and `AimLiouvilleFlow`. Every region statement among them
rests on a structure that assumes the Gauss-Green identity and ties its two functionals to no region.

- `AimAtomicEnergy`: the sum of the atomic energies G + V over a family follows by algebra from two fields of the
  structure, the covering of the total integral by the members' integrals and the zero total of the interatomic flux
  terms. It states no energy of any molecule. The register of this line has no entry for atomic energy (entry E7 of the
  2.0 register is not here), so the module's block lists none.
- `AimQuantumMetric`: the quantum metric of a finite orbital set is nonnegative for any values of the derivative
  vectors, and the Berry curvature is the negative curl of the vector A = Im(Pi) / J0 for twice continuously
  differentiable orbitals. The register of this line has no entry for the metric (entry E8 of the 2.0 register is not
  here), so the module's block lists none.
- `AimSurfaceTransport`, `AimLengyelRGA`, `AimRelativisticSurface`: identities for curves of vectors, incidence
  formulas of a point-based geometric algebra in coordinates, and the surface flux of a curl; none ties its words to a
  basin or a density.
- Overlap kept. In `AimLengyelRGA`, `cl44Form`, `gVec`, `eSpatial` and the relations `gVec_sq_0`, `gVec_sq_spatial`, `gVec_sq_4`, `gVec_sq_5`, `gVec_anticomm`, `eSpatial_sq` and `eSpatial_anticomm` repeat `Gchem.form`,
  `Gchem.gen`, `Gchem.e`, `Gchem.gen_sq`, `Gchem.gen_anticomm`, `Gchem.e_sq` and `Gchem.e_anticomm`: the same signature (+, -, -, -, +, -, +, +) in the same order of generators, and `e k = g_(k+1) g_0` in both. The two
  forms are separate definitions, and no equality between them is stated. The join and meet formulas, `eNull` (`(g_4 + g_5) / 2`) with its two relations, and `Dual0D` have no counterpart in `Gchem`. `DyadicClifford` has null vectors
  too, but as the Witt basis `w i` and `wUp j` of a split form on pairs of vectors, not as a vector of this diagonal form (searched by name and for the expression).

## Kept duplicates

Several results are proved more than once under different namespaces and definitions; none was merged, so that no
existing statement changes. `HEADLINE_SHEET.md` (appendix C) lists those of the first merge. From the second:

- Divergence of a field: `BasinInt.divg` (`Fin n`) beside `OpenAtom.divg` (`Fin (n+1)`).
- Gradient and Hessian: closed forms in `Densities*`, tied to the `Basins` and `Topo` definitions by
  `DensitiesBridge`.
- The certificate checker of `DensitiesChecker` generalises that of `CertifyChecker` to any field with enclosures;
  the older one is unchanged.
- `Cusps.pd_coulomb.pd_rad_rpow_nucleus` repeats `Cusps.pd_rad_rpow` in three dimensions; `Cusps.rad` is not linked to
  core's `radius3`, so core's hydrogen Gauss statement is not stated as an instance of `Cusps.Singular.box_gauss`;
  `Cusps.integral_eq_sum_atoms` repeats selector additivity without a selector. `Cusps.slope` and `Cusps.conv` reuse
  Mathlib names inside their namespace.
- `ManyBody.schroedinger_force` beside core's `local_ehrenfest` (coordinate free, several components, no vector
  potential); `ManyBody.firstOrder_continuity` beside `Open.dirac_continuity`; `ManyBody.firstOrder_force` beside the
  canonical balance of `DiracStress*`. Not reconciled.

## Citation rule

Nothing in `tools/` reads the ledger, so the site build does not stop a page citing an unapproved statement as
proved. `CiteCheck.lean` is a proposal for such a check; it is not wired into any build. Until then the rule is applied
by hand.

## Limits of the checker

It trusts the toolchain, the downloaded Mathlib build, `Check.lean`, `report/Report.lean` and Git for
`approvals.json`. The forbidden-word list is a blunt guard; the elaboration pass and `leanchecker` are the checks.
It does not look outside `QtaimProofs/`: the files in `optional-densities/` are checked only when built as described
there.

## Outside the reach of these files

- The C and Wolfram Language code: would need a formal semantics of the language and floating-point reasoning.
- Computed numbers: would need rigorous error bounds checked in Lean.
- Physics and the choice of definitions: not mathematical theorems.
