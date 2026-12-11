# Spacetime critical-point locators: gas, solid, liquid

**Requested 2026-12-04.** Goal: QTAIM locates the critical points of a time-dependent electron density in
(r, t) for isolated molecules, crystals and disordered periodic cells, better than anything we can compare with.
"Better" means passing the measurable tests of section 7. It is a target, not a claim for the site.

**Status:** specification only. Prototype in the research code; promote to the library after the 1.6.0 merge, when
final, validated and reviewed.

## 1. What exists

- 3D critical-point search, refinement and a `certified` flag. The flag is a local sampled test with no completeness
  guarantee, and it passes a three-point LiH graph that misses four points (see the site's audit notice).
- Crystals: density batches, Wigner-Seitz zero-flux check, torus topology.
- `qtaim_symmetric_inertia` equilibrates by diagonal congruence and accepts entry-wise error bounds. It
  returns an undetermined count when the error does not separate an eigenvalue from zero.
  `qtaim_spacetime_sylvester_4d` wraps it without entry-wise bounds. The reported
  `diag(-1e9, -1e9, -1e9, -1e-2)` case is covered in [the C test](tests/test_inertia.c).
  Its `x0 = c t` rescaling needs explicit entry-wise bounds to decide all four signs. A spacetime
  search still needs the state jets and their numerical error estimates.

## 2. Time derivatives, by input class

| Input | Source of d(rho)/dt | Note |
|---|---|---|
| Superposition of stationary states | analytic from gamma(t) | first target |
| Real-time TD orbitals or CI | host supplies gamma, d gamma/dt, d2 gamma/dt2 at a time | continuity, -div j, as an independent check |
| Born-Oppenheimer / Ehrenfest frames | host supplies gamma, nuclear velocities and d gamma/dt | basis functions move: include their derivatives analytically |
| Frames only (densities without derivatives) | interpolation | results labelled "interpolated", with the interpolation order and a convergence test in frame spacing; never "certified" |

For a real basis, rho = sum over pq of Re gamma_pq phi_p phi_q, so rho and its time derivatives need no complex type.
Mixed derivatives need d(gamma)/dt contracted with basis gradients. The current j needs Im gamma.

## 3. Continuation algorithm

Solve F(r, t) = grad rho = 0, three equations in four unknowns: generically curves in spacetime.

1. Follow each curve by arclength continuation (predictor, Newton corrector on a pseudo-arclength system), with
   adaptive steps controlled by the corrector and by the smallest singular value of the 3 x 4 Jacobian.
2. Along a curve, d rho / ds = (partial rho / partial t) (dt/ds). Its zeros are either spacetime critical points
   (partial rho / partial t = 0) or turning points (dt/ds = 0, where det H = 0). Bracket both separately.
3. Polish spacetime points on the 4 x 4 system (grad rho, partial rho / partial t) = 0 and births/deaths on the
   augmented system (grad rho = 0, H v = 0, |v| = 1).
4. Classify: rank and signature (spacetime points). A simple fold needs a one-dimensional spatial nullspace
   spanned by v, with v · partial_t F and the third spatial derivative D³ρ[v,v,v] both nonzero. Check
   these conditions and the inertia of the two roots on the side of the fold where they exist.

Spatial curve indices must obey the Poincare-Hopf sum on every regular time slice; report violations, never repair.

## 4. Completeness

A curve can be a closed loop in spacetime that crosses no chosen time slice, as pairs born and destroyed within one
swing do. Seeds therefore need both a spatially complete slice search and a search for all folds (grad rho = 0,
det H = 0) in the whole four-dimensional box. Use "certified" only for results with interval enclosures (Krawczyk
over boxes, plus a far-field argument); everything else is "found", with the search described in the result.

## 5. Degenerate and singular sets

Report them as such, with their rank: nodal sets (zeros of rho), stationary states (each slice critical point
traces a vertical worldline),
rigid rotation (helical worldlines), symmetry-enforced lines. Point nuclei give cusps: nuclear worldlines, and a
saddle running into a cusp, are a separate class, not a Hessian event. Gaussian bases smooth the cusp and shift such
events; finite-nucleus four-component densities are smooth.

### Signature classes and the action-density census

For a smooth real scalar on 3+1 spacetime, define the Hessian character by \((r,\sigma)=(n_++n_-,n_+-n_-)\).
At full rank the signatures are \(-4,-2,0,2,4\). Including all nullities gives fifteen rank/signature pairs,
with \(r+1\) at rank \(r\). The number of allowed characters is a property of the dimension.
[Lean signature count](lean/QtaimProofs/SpacetimeSignatureCount.lean)

For a \(C^3\) scalar on \(\mathbb R^4\) with gradient inward at infinity and a complete finite set of
nondegenerate critical points, let \(C_\sigma\) count the full-rank points of signature \(\sigma\). Then
\(C_{+4}-C_{+2}+C_0-C_{-2}+C_{-4}=1\), and the total cardinality is odd. This is a signed count. An exact
census for a particular state requires root isolation and exclusion over its entire domain, including the
boundary regime used for the proof. A static lift gives a critical worldline through each spatial critical point,
with a null time direction in the Hessian. [Lean spacetime constraints](lean/QtaimProofs/SpacetimeCriticalConstraints.lean)

A \(\mathcal L_{\rm chem}\) census uses the ordinary differential of a fixed real local action density. Record the
representative, coupling and field content, state, and spacetime domain before evaluating its jets. The archived
tetrahedral \(\mathrm H_4^{3+}\) calculation classified the leading Born–Huang electron density. It found one
smooth central event at the initial cap and two later orbits of multiplicity four on swept-cusp vertex lines.
The archive assigns the two transverse vertex curvatures negative infinite limits, so those eight instances
use a cusp classification. Off-axis exclusion and a local action-density census remain open for that trajectory.
[Explosion review](reviews/h4-explode.md)

## 6. The three phases

| Phase | Domain | Needs | Main difficulty |
|---|---|---|---|
| Gas: molecules | R^3 x [t0, t1] | gamma(t) path through `qtaim_wfn` | far-field completeness; nodes and tails |
| Solid: crystals | T^3 x [t0, t1] | time-dependent density matrices per k-point, lattice sum jets | k-point and cell-shape time dependence; torus Poincare-Hopf (sum zero) |
| Liquid: disordered periodic cell | T^3 x frames, large | trajectory input, which the library does not have | scale: local basis screening, neighbour lists, events tracked across thousands of frames |

The liquid case is the largest gap. First host: CP2K (local fork), through the in-memory interface, then files.

Engineering contract as for the rest of the library: C17, no VLAs, no `_Complex`, reentrant, OpenMP over curves and
boxes with deterministic output order and bitwise serial/threaded agreement; native Wolfram and C-bridge parity.

## 7. Acceptance tests

1. H2+ superposition at R = 2: the exact fold times, |cos wt| = 0.9712 (pair born) and 0.997172 (cusp event, separate
   class), against the prolate spheroidal solution; the Gaussian-basis values against `build/handoff/anim-h2p/`.
2. The Hessian test vectors from `build/handoff/spacetime-tests/` once reviewed, including the heavy-atom scaling case.
3. Controls: a stationary state and a rigid rotation yield no isolated spacetime points.
4. A synthetic analytic field with a closed birth-death loop that misses every sampled slice.
5. Every time slice: agreement with critic2 and Multiwfn on the spatial critical points.
6. Periodic: a driven model with known events; torus Poincare-Hopf on every slice.
7. Liquid: a CP2K water box; completeness against exhaustive slice searches at refined frame spacing.
8. Benchmarks: events found, missed and false against dense slice-by-slice tracking, with wall time and memory.

## Order of work

1. Gas prototype in the research code. Continue the critical curves and check folds, stationary controls,
   and closed loops (tests 1, 3, 4). Feed error bounds into the equilibrated inertia routine.
2. Certification and completeness for the gas case.
3. Library API and Wolfram parity.
4. Solid, then liquid with CP2K.

## 8. Three-particle equal-time configuration-spacetime extension

**Status: proposed research extension.** For three particles, the common-time configuration is
`X = (r1, r2, r3)` in nine spatial dimensions. An evolving state therefore defines a field on
`D x [t0, t1]`, which has ten coordinates. This is the direct `3N + 1` extension of the one-particle
`3 + 1` construction in this specification. It is a time-indexed family of configuration probabilities;
time is not an extra random coordinate and this is not, by itself, a Lorentz-covariant 10D probability.

Let `P3(X,t)` be the spin-summed, unit-normalized diagonal of the three-particle state (equivalently, the
diagonal of the declared full 3-RDM divided by its stated trace). Use the Euclidean product volume in Cartesian
coordinates, or derive and state the measure when using internal coordinates. A positive constant change of RDM
normalization leaves the critical set unchanged. Do not take critical points of an arbitrary low-rank factor of the
3-RDM.

Keep three objects separate:

1. **Slice critical configurations:** solve `grad_X P3 = 0` at fixed `t`. The solution set in `D x [t0,t1]` is
   generically a collection of curves when the 9-by-10 derivative has rank 9.
2. **Ten-dimensional scalar critical points:** solve
   `(grad_X P3, partial_t P3) = 0`. At a nondegenerate point, classify the 10-by-10 Hessian by its Morse index.
   The time coordinate needs a declared scale for conditioning; report Hessian inertia, and do not compare raw
   mixed-unit eigenvalue magnitudes.
3. **Changes in slice topology:** solve `grad_X P3 = 0` with a singular 9-by-9 spatial Hessian. These are candidate
   births, deaths, or other degeneracies of slice critical configurations. They do not require `partial_t P3 = 0`
   and generally are not the ten-dimensional scalar critical points.

The continuation, event bracketing, and completeness logic of the 4D locator generalizes by replacing 3 spatial
coordinates and a 3-by-3 Hessian with 9 configuration coordinates and a 9-by-9 Hessian. Dense 10D grids are not a
viable search strategy. Start with direct state evaluation and analytic or automatic-differentiation jets, follow
the slice-critical curves by pseudo-arclength continuation, and search separately for Hessian-degeneracy events and
zeros of `partial_t P3`. Until a whole-domain enclosure and root-exclusion method is established, label results
`found`, not `certified`.

**Symmetry is a central feasibility issue.** An isolated molecule with its center of mass removed and total angular
momentum `J = 0` has only three internal shape coordinates for three particles (the three interparticle distances,
with the triangle domain and its induced measure). Its intrinsic time-dependent topology is therefore a 4D
shape-space problem. If represented before translation and rotation reduction, the same critical set lies on
continuous symmetry orbits in the nominal 10D space; an ordinary isolated-point Morse test will report a singular
Hessian. The full 10D result should retain and characterize these critical manifolds with Morse-Bott data on regular
orbit strata and stratified treatment where orbit dimensions change; the symmetry-reduced calculation supplies the
intrinsic isolated critical points. Do not localize the center of mass or
orientation with an arbitrary numerical pinning potential. A physical trap or applied field may define a different,
symmetry-broken problem and must be reported as such. H2+ also requires its proton-exchange sector; HD+ keeps the
distinguishable H and D labels. Collision/cusp sets and the collinear/triangle boundary are separate strata, not
ordinary interior critical points.

For a relativistic three-particle theory, distinguish this 10D common-foliation object from a multi-time wave
function on three spacetime points, which has 12 coordinates. On a chosen spacelike hypersurface `Sigma`, the
multi-time Dirac tensor current can be contracted with the three hypersurface normals to give the configuration
probability density on `Sigma^3`; evolving a common foliation then gives a 10D family. Its critical-point geometry
depends on the foliation. Interacting multi-time equations also require a compatibility analysis, so the 10D
construction is a useful bridge to Dirac physics, not a claim that a fixed three-particle sector already implements
full QED or particle creation.

### Feasibility gates

1. A manufactured smooth 9D density with known critical curves, isolated 10D scalar critical points, and distinct
   slice birth/death events. Verify invariance of the critical set under a change of time units.
2. A normalized, exchange-symmetric three-particle model with analytic derivatives; check RDM normalization and
   contraction identities independently of the topology search.
3. A non-BO H2+ or HD+ state: report both the full-coordinate critical manifolds and the symmetry-reduced
   internal-coordinate topology, including exchange, collision, and boundary treatment.
4. Only after those gates, add a relativistic common-foliation state and compare its contracted-current density
   against the equal-time limit. Keep its result distinct from the one-particle `Gamma_e` topology.

Primary background: [Lienert, Petrat, and Tumulka, *Multi-Time Wave Functions*](https://arxiv.org/abs/1702.05282),
for the multi-time configuration and hypersurface probability construction; [Petrat and Tumulka,
*Multi-Time Equations, Classical and Quantum*](https://pmc.ncbi.nlm.nih.gov/articles/PMC3928957/), for consistency
conditions and the status of relativistic interactions.
