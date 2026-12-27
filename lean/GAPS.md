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
- [GammaMCRelDirac.lean](QtaimProofs/GammaMCRelDirac.lean) proves that the derivative terms of a real local rescaling cancel exactly in the symmetrised first-order Dirac density (`lag_real_smul`: the density of `f psi` is `f^2` times that of `psi`), that the boundary current of the variation `f psi` is zero at every point, off shell too (`boundaryCurrent_local_rescaling`, extending the constant case `Jet.dirac_amplitude_row`), and that the first variation of the regional action is then zero for any family of regions of a compact set on which the density vanishes (`regional_rescaling_variation_zero`). The closure condition of K3 is vacuous for that form. Curved boundaries and the second-order form are not covered.
- [GammaMCRelSpecies.lean](QtaimProofs/GammaMCRelSpecies.lean) and [GammaMCRelK3.lean](QtaimProofs/GammaMCRelK3.lean) prove, for several species under one common real function, that the boundary term of the first variation of the component-summed gradient form on a box is `1/(2 m_e)` times the face flux of `eps` times the gradient of `Gamma` (`totalKineticVariation_split`), zero for every `eps` when the normal derivative of `Gamma` vanishes on the faces (`closedBox_of_zeroFlux`), and that at a point the boundary integrand vanishes for every value of `eps` exactly then (`common_rescaling_closes_iff`, beside `FirstPrinciples.scaling_flux_vanishes_iff`). Boxes only; the converse for a box with `a < b` is `totalKineticVariation_closed_iff` of `GammaMCRelClosure`.
- [GammaMCRelClosure.lean](QtaimProofs/GammaMCRelClosure.lean) proves, for a box with `a < b`, that the boundary term of the first variation of the total gradient-form kinetic action under one common real rescaling vanishes for every `eps` exactly when `grad Gamma . n = 0` on every face (`totalKineticVariation_closed_iff`, by the fundamental lemma on a face), and that strict closure of the Laplacian form is impossible for a positive density (`laplacian_form_not_closed`).
- [GammaMCRelKinetic.lean](QtaimProofs/GammaMCRelKinetic.lean) proves `K - G = -1/(4 m) Laplacian rho` per species, the box integral `-1/(4 m)` times the net face flux of the species density, the sum over species `-1/(4 m_e)` times that of `Gamma` (zero when `Gamma` has zero flux on the faces), and an explicit example (masses 1 and 2, orbitals `x` and `2 - x^2`, box `[0, 1]`) in which the species terms are `-1/2` and `+1/2` with zero sum (`species_kinetic_counterexample`). The first variation of the Laplacian form under a real rescaling has the boundary term `-(1/2) rho` times the normal derivative of `eps` and no `eps` times normal-derivative-of-`rho` term (`integral_laplacianVariation`). The joint-space identity of `ManyBodyKinetic` is restated for the particles of one species.
- [GammaMCRelSpinCurl.lean](QtaimProofs/GammaMCRelSpinCurl.lean) proves that the curl of a twice continuously differentiable field has zero flux through the faces of every box and, pulled back, of every twice continuously differentiable image of a box (`boxFlux_curl_eq_zero`, `image_flux_curl_eq_zero`), using `OpenAtom.box_gauss` and `image_gauss_pulled` and not the assumed Gauss-Green structure of `AimRelativisticSurface`.
- [GammaMCRelPauli.lean](QtaimProofs/GammaMCRelPauli.lean) proves the two channels of the Pauli form `|sigma.pi psi|^2`: the phase channel is the orbital current plus half the curl of the spin density (`re_zJet`, `phase_channel_field`), the amplitude channel is half the gradient of the density plus the spin-current vector `W` (`im_zJet`, `amplitude_channel_field`); `W` is not a curl (`witness_not_curl`). [GammaMCRelPauliBoundary.lean](QtaimProofs/GammaMCRelPauliBoundary.lean) proves that these are the boundary currents of the first variation of the form (`pauli_first_variation`, `pauli_amplitude_boundary`, `pauli_phase_boundary_field`), that `W` is exact (`pauliW_rescale`: `W` of `f psi` is `f^2 W`) and not divergence free (`pauliW_div_witness`). See the finding below.
- [GammaMCRelSecondOrder.lean](QtaimProofs/GammaMCRelSecondOrder.lean) proves the first variation formula of the second-order (squared-Dirac) Lagrangian (`linearised2_eq`), that for this representative `L_2` the amplitude boundary current acts on the closure scalar `psibar psi` and not on `J^0` (`boundary2_amplitude`, the potential cancelling), that `J^0 = psibar psi + 2 rho_S` with `rho_S >= 0` (`j0_eq_barPsi_add`), and that on a surface where `Gamma^rel` has zero normal derivative the amplitude boundary term is `eps` times the mass-weighted normal derivative of the small-component densities (`residual_on_zero_flux`).
- [GammaMCRelSliceRep.lean](QtaimProofs/GammaMCRelSliceRep.lean) proves, for the named slice representative `L_J = L_H + d_i Z^i` of the first-order Dirac action (a statement about that representative, not a consequence of K1 to K3), the off-shell identity `Z^i = -(hbar^2/4m)(d_i J^0 + c^-2 d_t j^i) + (hbar/2mc) Im(psi^dagger alpha_i R)` with `R` the Dirac residual (`zRep_eq`), `Z[f psi] = f^2 Z[psi]` so that `delta Z = 2 eps Z` (`zRep_rescale`, `hasDerivAt_sliceZ_variation`), and that on a box strict closure of the sum over species with one common `eps` is `grad Gamma^rel . n = 0` for stationary solutions with a local scalar potential (`closure_iff_zeroFlux_J0`). Approximate states leave the audit term `two_zRep_audit`.
- [McIqaClosure.lean](QtaimProofs/McIqaClosure.lean) proves the exact closure of the one-particle and two-particle terms of every species over a finite partition (`mcIqa_closure`, `mcIqa_closure_half`, the same-species and mixed-species parts, the classical and exchange-correlation parts `closure_classical_xc`) and that the pair density of a normalised Hartree product of distinguishable species has no correlation part (`rho_c_eq_zero`, `hartree_pairDensity_eq_prod`). Integrability of actual Coulomb-weighted pair densities and the partition itself are assumed.
- [BodyFrameCritical.lean](QtaimProofs/BodyFrameCritical.lean) proves that a differentiable function invariant under rotations of determinant one in dimension at least two depends on the norm only, that its critical set off the origin is a union of spheres, and that no critical point off the origin is isolated (`critical_eq_iUnion_sphere`, `accPt_critical`).
- [SpacetimeSchur.lean](QtaimProofs/SpacetimeSchur.lean) proves the Schur form of a symmetric block matrix with an invertible corner block: congruence to the block diagonal matrix of the corner block and the Schur complement (`fromBlocks_congr_schur`), the inertia and rank as sums (`inertia_schur`), and the 3+1 form: rank `3 + [s nonzero]` and signature of the spatial block plus the sign of `s = a - h^T H3^-1 h` (`inertia_schur_scalar`, `matrixInertia_schur` for a Hermitian `4 x 4` matrix with time last).
- [SpacetimeWorldline.lean](QtaimProofs/SpacetimeWorldline.lean) proves that along a differentiable worldline of spatial critical points the velocity is `-H3^-1 h` and the second total derivative of the density is the Schur complement (`schur_is_second_total_derivative`), and that a density with zero time derivative has a block diagonal four-dimensional Hessian, so every spatial critical point is a spacetime critical point of the same type (`hess4_stationary_inertia`). The existence of the worldline is assumed.
- [SpacetimeEvents.lean](QtaimProofs/SpacetimeEvents.lean) proves that at an instant where a Schroedinger state is real the density is stationary on the slice, the mixed block vanishes and the four-dimensional Hessian is block diagonal with rank `rank H3 + [d_t^2 rho nonzero]` (`real_state_inertia`); that rank and signature of a critical point are invariant under an invertible affine change of the four coordinates, a boost included (`affine_criticalType`, `boost_criticalType`), while the critical point of a time component of a conserved current depends on the slicing (`boosted_slice_not_critical`); and an explicit fold, `rho = x^3/3 + t x + t`, whose turning point (the birth of a pair of spatial critical points, `det H3 = 0`, a simple fold) is not a spacetime critical point (`fold_turning_point_not_spacetime_critical`) while its spacetime critical point, a saddle, is elsewhere (`fold_spacetime_critical_point`, `fold_spacetime_critical_inertia`). The words are those of `SPACETIME_CP_SPEC.md`: a spacetime critical point has the gradient and the time derivative both zero, a turning point has the gradient zero and `det H3 = 0`.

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

## Gamma_MC^rel, the Pauli reduction, the second-order action, the MC-IQA closure and spacetime events (2026-12-23)

Supporting statements, not reviewed on this line, for the loose ends L1 to L9 and G1 to G6 of the register for `Gamma_MC^rel`
(`GammaMCRelDirac`, `GammaMCRelSpecies`, `GammaMCRelClosure`, `GammaMCRelKinetic`, `GammaMCRelSpinCurl`, `GammaMCRelPauli`,
`GammaMCRelPauliBoundary`, `GammaMCRelSecondOrder`, `GammaMCRelSliceRep`, `GammaMCRelK3`, `McIqaClosure`, `BodyFrameCritical`, `SpacetimeSchur`,
`SpacetimeWorldline`, `SpacetimeEvents`). The maintainer's approved wording of K3 (2026-12-23, after the derivation review): the first
variation is taken in the gradient representative `G_s = (hbar^2/2m_s)(D psi_s)^dagger . D psi_s` (componentwise) of the reduction K1
designates, each species normalised to its number density, under one common local real rescaling of all species, with a boundary term that
is identically zero; the attractors are those of `Gamma = sum (m_e/m_s) rho_s`; the phase channel is the allowed current. There is no clause on
surface functionals and no allowed current in the amplitude sentence. The same day he decided that `J^0 = psi^dagger psi` stays the selector density and
that `psibar psi` is recorded as the closure scalar of the second-order representative `L_2` only
(`gamma-mc-rel-loose-ends.md`, sections F and H; `gamma-mc-rel-derivation-review.md`). `POSTULATES.md` is not revised on this line, so the statements are pending
against it; the one-species statements `FirstPrinciples.scaling_channel`, `phase_channel` and `scaling_flux_vanishes_iff`
are unchanged and the multispecies versions stand beside them. No statement below depends on the final wording of K3.

**Finding to read first (L2 and L3).** The register of loose ends (item A2) words the boundary term of the real rescaling
of the Pauli form `|sigma.pi psi|^2/(2m)` as one half of the gradient of the density plus the curl of the spin density. The
algebra does not give that, and the derivation note of the same date says so. Let `chi = sigma.pi psi` and `Z_j = chi^dagger sigma_j psi`.
The first variation of `T = (1/2m) |chi|^2` along `delta psi` is the bulk term plus the divergence of
`B_j = (1/m) Im(chi^dagger sigma_j delta psi)` (`pauli_first_variation`). For the real rescaling `delta psi = eps psi` this is
`(eps/m) Im Z_j`, for the phase `delta psi = -i theta psi` it is `-(theta/m) Re Z_j`:

- **Amplitude channel** (`im_zJet`, `pauli_amplitude_boundary`): `B_j = (eps/2m) d_j rho + (eps/m) W_j` with the spin-current vector
  `W_k = - epsilon_{kjl} Re(psi^dagger sigma_l pi_j psi)` (`pauliW`): half the gradient of the density plus `W`. There is **no curl of
  the spin density** in it, and `W` depends on the vector potential. (For a Lagrangian `-T` all signs are reversed:
  `-(eps/2m) d_k rho - (eps/m) W_k`, the form of the derivation note.) `W` is not divergence free: for `psi = (x + i y, 0)` with no
  vector potential, `Im Z` is zero at every point while the density has the slope `(2x, 2y, 0)`, `W = -(x, y, 0)`,
  `curl s = (2y, -2x, 0)` (`witness_amplitude_zero`, `witness_dRho`, `witness_spinCurrent`, `witness_curlSpin`), and `W` has
  divergence `-2`, so it is not the curl of any field and not an allowed current (`witness_div`, `witness_not_curl`, `pauliW_div_witness`).
  `W` of `f psi` is `f^2` times `W` of `psi` with no derivative of `f` (`pauliW_rescale`, `hasDerivAt_pauliW_variation`): an identity, not a reason to discard the
  term. The strict closure condition of this representative is `n.(grad rho + 2 W) = 0` (`boxFlux_eps_eq_zero_iff` with `V = grad rho + 2 W`); the componentwise
  representative gives `n.grad rho = 0`.
- **Phase channel** (`re_zJet`, `phase_channel_field`, `pauli_phase_boundary_field`): `B_j = -(theta/m) [ Re(psi^dagger pi_j psi) + (1/2) (curl s)_j ]`
  with `s_l = psi^dagger sigma_l psi`: the orbital current plus half the curl of the spin density. **The curl of the spin density is the
  phase-channel boundary current.** It is divergence free and its flux through every box and every smooth image of a box is zero
  (`boxFlux_curl_eq_zero`, `spinMagnetization_boxFlux_eq_zero`, `image_flux_curl_eq_zero`). This is the formal content of calling it allowed.
- The **component-summed gradient form** `G = (1/2m) sum |pi psi_a|^2` of `Core.ckineticG` and the page `first-principles` (section 3.1), with the
  Zeeman term kept apart because it carries no derivative of the amplitude, has the amplitude channel exactly `(1/2) grad rho`
  (`ckineticG_rescale`, `im_zScalar`) and the multispecies condition is exactly `n.grad Gamma = 0`. The two forms differ by the Zeeman term and
  a divergence, `|sigma.pi psi|^2 = |pi psi|^2 + psi^dagger sigma.(curl a) psi + div W` with `pi = -i grad + a` (derived by hand and checked symbolically outside
  the repository for a general spinor; not proved in Lean, see below).
- The **Laplacian form** `K = G - (1/4) Laplacian rho` has the first variation `gradVariation - (1/2) Laplacian(eps rho)` (`hasDerivAt_ckineticK_rescale`),
  whose box integral is `2 integral eps K - (1/2)` times the face flux of `rho grad eps` (`integral_laplacianVariation`): no `eps d_n rho` term, and the face flux of `rho grad eps`, which is not
  zero for every `eps` when `rho > 0` (`laplacian_form_not_closed`): strict closure of the Laplacian form is impossible for a positive density. Loose ends L4 and L5 use the gradient form.

**The second-order action** (`GammaMCRelSecondOrder`). The first variation of `L_2 = (1/2m)[ sum g_mu (D_mu psi)bar D_mu psi - m^2 psibar psi - psibar P psi ]`
is a bulk term plus the divergence of `B^mu = (1/2m) g_mu [ etabar D_mu psi + (D_mu psi)bar eta ]` (`linearised2_eq`), independent of the mass and of the
multiplication term `P`. For `eta = eps psi` the potential cancels and `B^mu = (eps/2m) g_mu d_mu(psibar psi)` (`boundary2_amplitude`): the amplitude channel
acts, for this representative, on the closure scalar `psibar psi = |psi_L|^2 - |psi_S|^2`, which is not a density (`barPsi_not_nonneg`) and is not the selector. It is the closure scalar of `L_2` only: the derivation review
gives other representatives with the same field equation and other closure fields (`L_2'` with no boundary term on shell, not formalised; the slice representative `L_J = L_H + d_i Z^i`, which has `J^0` for stationary states, is formalised in `GammaMCRelSliceRep` as a statement about that named representative). For `eta = -i theta psi` it is `theta` times the
convection current (`boundary2_phase`). With `J^0 = psibar psi + 2 rho_S`, `rho_S >= 0` (`j0_eq_barPsi_add`, `abs_barPsi_le_j0`), at a point where `Gamma^rel = sum (m_e/m_s) J^0_s` has
zero normal derivative the total amplitude boundary term under one common `eps` is exactly `eps sum_s m_s^-1 d_n rho_{S,s}` (`closure_residual`, `residual_on_zero_flux`): the explicit
small-component residual of `L_2`, reported and not rescaled. Its size (relative order `(alpha Z)^2`) is not proved here.

Proved, by loose end (all under the hypotheses written in each statement):

| Loose end | Status | Statements |
| --- | --- | --- |
| L1, first-order Dirac form | proved, pointwise and box form | `lag_real_smul`, `linearised_real_smul`, `boundaryCurrent_local_rescaling`, `divergence_boundaryCurrent_local_rescaling`, `flux_boundaryCurrent_local_rescaling`, `first_order_every_box_closed`, `regional_rescaling_variation_zero`. Constant case already in `Jet.dirac_amplitude_row`; neither `DiracActionVariations` nor `DiracBoundary` has it |
| L2, amplitude boundary term | proved at a point and for fields, with the correction above; Pauli form with `W` exactly, second-order form with `psibar psi`, residual for `J^0` | `pauli_first_variation`, `im_zJet`, `im_zJet_W`, `pauli_amplitude_boundary`, `pauliW_rescale`, `re_zScalar`, `im_zScalar`, `ckineticG_rescale`, `hasDerivAt_ckineticG_rescale`; `linearised2_eq`, `boundary2_amplitude`, `boundary2_amplitude_re`, `j0_eq_barPsi_add`, `closure_residual`, `residual_on_zero_flux` |
| L3, spin curl | proved: divergence free, zero flux through a box and an image of a box, and it is the phase-channel boundary current | `divg_curlField_eq_zero`, `boxFlux_curl_eq_zero`, `image_flux_curl_eq_zero`, `spinMagnetization_boxFlux_eq_zero`, `spinMagnetization_imageFlux_eq_zero`, `re_zJet`, `phase_channel_field`, `pauli_phase_boundary_field`; pointwise `Aim.div3_curl3_eq_zero` already existed |
| L4, common rescaling of several species (gradient form): closure is `grad Gamma . n = 0` on the faces of a box | proved, pointwise, faces of a box and box flux, with the converse | `invMass_sum_eq_zero_iff`, `common_rescaling_closes_iff`, `zeroFluxOnFaces_gamma_iff`, `totalKineticVariation_split`, `totalKineticVariation_closed`, `totalKineticVariation_closed_iff`, `totalKineticVariation_closed_iff_species`, `boxFlux_eps_eq_zero_iff`, `closedBox_of_zeroFlux`, `netFlux_zero_of_closedBox`; the algebra of the weights applies to any real fields, `J^0` included (`gammaRel`), but the variational statements are for the Schroedinger gradient form: for Dirac species the boundary term of the representative `L_2` acts on `psibar psi`, not on `J^0`, and the closure statement for the `J^0` selector is the residual of the L2 row (`residual_on_zero_flux`) |
| L5, species-resolved `K - G`, and the Laplacian form | proved, box form, with an explicit example | `speciesK_sub_speciesG`, `integral_speciesK_sub_speciesG`, `sum_integral_speciesK_sub_speciesG`, `sum_integral_speciesK_sub_speciesG_eq_zero`, `species_kinetic_counterexample`, `jointKineticK_sub_jointKineticG_species`, `integral_laplacianVariation`, `laplacian_form_not_closed`. Sign: `K - G` integrates to `-1/(4 m)` times the flux of the species density; the register's `+1/(4 m)` is `G - K` |
| L6, MC-IQA closure | proved, assuming the partition and integrability | `mcIqa_closure`, `mcIqa_closure_half`, `sum_pairTermSame`, `sum_pairTermMixed`, `closure_classical_xc`, `pairInt_split_same`, `pairInt_split_mixed` |
| L7, Hartree product | proved, finite bases and measure spaces | `rho_c_eq_zero`, `pairDensityEP_mul_jointMass`, `rdmEP_prodState`, `hartree_pairDensity_eq_prod`, `pairInt_corr_eq_zero` |
| L8, body frame | proved (rotations of determinant one, dimension at least two) | `exists_rotation_of_norm_eq`, `rotationInvariant_radial`, `sphere_subset_critical`, `critical_eq_iUnion_sphere`, `accPt_critical` |
| L9, the slice representative `L_J = L_H + d_i Z^i` (a statement about the named representative, not a consequence of K1 to K3) | proved at a point (jets) and for closure on a box, for stationary solutions | `im_alpha_resid`, `zRep_eq`, `two_zRep_audit`, `two_zRep_on_shell`, `two_zRep_stationary`, `dtj_stationary`, `zRep_rescale`, `sliceZ_rescale`, `hasDerivAt_sliceZ_variation`, `closure_iff_zeroFlux_J0`, `closure_iff_species_J0` |
| G1, Schur form | proved, Sylvester's law from Mathlib | `fromBlocks_congr_schur`, `inertia_schur`, `inertia_schur_scalar`, `matrixInertia_schur` |
| G2, worldline | proved for a given differentiable worldline; existence assumed | `worldline_derivative_eq`, `hasDerivAt_density_worldline`, `schur_is_second_total_derivative` |
| G3, stationary ridge | proved | `fderiv_eq_zero_iff_of_stationary`, `hessMixed_eq_zero_of_stationary`, `hessTime_eq_zero_of_stationary`, `hess4_stationary`, `hess4_stationary_inertia` |
| G4, a fold (turning point) is not a spacetime critical point | proved for one explicit one-dimensional density; genericity (a count of conditions) not proved | `fold_spatial_critical_iff`, `fold_no_spatial_critical`, `fold_pair`, `fold_turning_point_not_spacetime_critical`, `fold_spacetime_critical_point`, `fold_spacetime_critical_inertia` |
| G5, real state | proved for the Schroedinger equation on a whole slice | `real_state_density_stationary`, `real_state_stationary_slice`, `real_state_spacetime_critical`, `real_state_hessMixed_eq_zero`, `real_state_hess4`, `real_state_inertia` |
| G6, affine invariance and slicing | proved: invariance of rank and inertia; one explicit example of the slicing dependence | `affine_criticalType`, `affine_critical_iff`, `boost_criticalType`, `exJ_continuity`, `boosted_slice_not_critical` |

| Priority | Still missing | Effort |
| --- | --- | --- |
| 1 | The strict closure conditions of the other representatives as statements about regions with a regional first variation: the Pauli form `|sigma.pi psi|^2` (here the boundary current and `boxFlux_eps_eq_zero_iff`), `L_2'` and the elimination action of the derivation review | M |
| 1 | For `L_J`: that its Euler-Lagrange equation is the Dirac equation (the Euler operator of `d_i Z^i` vanishes identically; checked symbolically in the verification note, not here); the regional first variation of the integral of `L_J` over a box as a theorem (its boundary term is the flux of `2 eps Z` by the divergence theorem); the conditions C1 of the verification note as formal statements (a Lorentz scalar potential, a current-current term outside `pi`, nonlocal exchange, no-pair approximate states beyond the audit identity `two_zRep_audit`); the uniqueness of `Z` in its class | M |
| 1 | The field-level identity `|sigma.pi psi|^2 = |pi psi|^2 + (Zeeman term) + div W`, with second derivatives and the commutator of the kinetic momenta | M |
| 1 | The converse of closure on curved boundaries and images of boxes, and for boxes with `a_i = b_i` (the converse on the faces of a box with `a < b` is `totalKineticVariation_closed_iff`); the composition of `laplacian_form_not_closed` (stated for an abstract positive density) with `integral_laplacianVariation` for the density of orbitals, and the non-closure for densities that vanish somewhere | S |
| 1 | The identification of the integral of the pointwise first variation `gradVariation` with the derivative at `tau = 0` of the regional integral of `G[(1 + tau eps) psi]` (the expansion is an exact quadratic in `tau`, `ckineticG_one_add_rescale`; the integration is not written), and the non-kinetic terms of the regional action (the time term and the interaction, hypothesis H1) | S |
| 1 | The regional (box) integral of the second-order boundary currents, the relation of the multiplication term `P` to `sigma^{mu nu} F_{mu nu}`, and the identification of the bulk term `el2` with `(O psi)bar eta` under a Hermiticity hypothesis on `P`; that the second-order action is the action to which closure is applied (the register's hypothesis H5) | M |
| 1 | The mixed case of the decision on nuclei (Dirac electrons with Schroedinger nuclei, `J_e^0 + sum_p (m_e/m_p) rho_p`, weight one for a positron): `residual_on_zero_flux` takes every species as four-component, so a nonrelativistic species and the mixed weights are not covered | M |
| 1 | The size of the small-component residual `eps sum_s m_s^-1 d_n rho_{S,s}` for states in the no-pair regime (order `(alpha Z)^2`), here stated exactly and not estimated | M |
| 1 | Every boundary statement on curved basin boundaries (Gauss-Green on sets of finite perimeter; the first row of the Core QTAIM table) | L |
| 2 | The identification of the block Hessian `hess4` on time times space (time first, blocks on `Fin d + Fin 1`) with `Core.hessianMatrix` of the same density on `Fin 4 -> R`, and the reconciliation of the time-index conventions (time first in `SpacetimeWorldline`, last in `matrixInertia_schur`, index 0 in `boostMatrix`): `affine_criticalType` and `matrixInertia_schur` are therefore not formally statements about the Hessian of G2 to G5; the block statement `inertia_schur_scalar` is | S |
| 2 | Existence of the worldline of spatial critical points at a nondegenerate point (the implicit function theorem for `grad rho (t, r) = 0`); the converse of the stationary ridge | S |
| 2 | The real-instant statement for the Dirac field (here the Schroedinger equation); the covariance of the selector field under boosts beyond the one explicit example (the time component of a conserved four-vector, `J'^0 = gamma (J^0 - v.J)`) | M |
| 2 | Species densities as marginals of a many-body wavefunction, and the Laplacian and gradient forms from the one-particle density matrix; here the species density comes from natural orbitals | M |
| 2 | The Pauli reduction of K1 derived from the first-order Dirac action (argued on the page, not proved); the Dirac-picture `J^0` against the Foldy-Wouthuysen density at order `(alpha Z)^2` | L |
| 2 | Coulomb integrability of actual pair densities and basins as the regions of the closure; same-species exchange of identical bosons or fermions in a product state | M |
| 3 | The rotational average of a state is rotation invariant (Haar average over `SO(3)`); the Hessian at a critical point of a rotation-invariant function is degenerate along the sphere | S |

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
- `SpacetimeWorldline.fderiv_eq_zero_iff_of_stationary`, `hess4_stationary` and `hess4_stationary_inertia` repeat, for a density with zero time derivative on time times space, what `Spacetime.stationaryLift_critical_iff` and `stationaryLift_hessian_time_kernel` say for the lift of a function of position (the time direction in the kernel of the Hessian); the rank and signature statement is new. Not reconciled.
- `GammaMCRel.boundaryCurrent_local_rescaling` extends `Jet.dirac_amplitude_row` (a constant real multiple) to a function of position; its proof applies it. `GammaMCRel.boxFlux_curl_eq_zero` and `image_flux_curl_eq_zero` give from Mathlib's divergence theorem on boxes the flux statement that `Aim.aim_magnetization_curl_closed_flux_zero` states for an assumed Gauss-Green structure; both use `Aim.div3_curl3_eq_zero`. `GammaMCRel.speciesK_sub_speciesG` is `Core.ckineticK_sub_ckineticG` with the factor `1/m`. `McIqa.mcIqa_closure_half` applies `Indices.group_energy` and `McIqa.sum_setIntegral_partition` is the one-body analogue of `Indices.pairInt_partition`.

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
