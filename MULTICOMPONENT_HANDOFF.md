# Multicomponent QTAIM and RDM implementation handoff

This note defines the scientific and software boundary for adding quantum nuclei and particle-resolved reduced density matrices (RDMs) to QTAIM. Read it with `AGENTS.md`, `CONVENTIONS.md`, and `HANDOFF.md` before changing the public API, the native Wolfram reference, or the Wolfram-to-C bridge.

## The evolving natural atom and natural interatomic surface

Use one shared time and specify the topology field \(f_k\), the spatial metric \(g\), the volume measure, and the state. For \(k\) joint particles on an unreduced slice, let \(X=(\mathbf x_1,\ldots,\mathbf x_k)\) and \(d=3k\). A regular natural atom \(\Omega_A(t)\) has dimension \(d\), and a regular natural IAS \(S_{A|B}(t)\) has dimension \(d-1\). Their histories add one dimension. The atom history includes the initial and final caps and its moving interfaces.

| View | Atom on a slice | IAS on a slice | Atom history | IAS history |
| --- | ---: | ---: | ---: | ---: |
| One-particle or physical-space field | 3 | 2 | \(3+1\) | \(2+1\) |
| Joint pair | 6 | 5 | \(6+1\) | \(5+1\) |
| Joint triple | 9 | 8 | \(9+1\) | \(8+1\) |

A physical-space marginal uses the first row independently of the number of particles in its parent state. Coordinates reduced by translation, rotation, or exchange carry their own measure and domain. A normalized unreduced state of an isolated molecule needs a specified center-of-mass state. Preserve the field, state, and coordinate representation in every slice, projection, or animation.

Start a calculation from the attractors and the verified edges between them. Build each edge from a density saddle and the two ascent branches from its positive-curvature eigenspace. Retain the other critical-point classes, their connectivity, boundary terminations, and unresolved candidates with the graph. In 3D this includes ring and cage points, which matter when descending through the basin or across an IAS. In the joint views the corresponding index and connectivity data carry the geometry beyond the molecular graph. Across time, continue regular branches and record where the spatial Hessian becomes singular or an endpoint changes. The existing sampled search and bond tracer are described in the [C interface](include/QTAIM.h). Their count and local tests are diagnostics. A proof of completeness requires covering the declared search domain and accounting for its exterior or boundary.

On a regular time slice the volume chart uses descent from a launch surface with \(d-1\) labels and one trajectory parameter. At a nondegenerate density saddle with one positive and \(d-1\) negative curvatures, ascent has a \((d-1)\)-dimensional stable manifold. Reversing the trajectories gives the IAS chart from the saddle. A small launch sphere on that manifold supplies \(d-2\) angular labels, and descent supplies one trajectory parameter. In 3D this is radiation from the bond critical point with a circle of initial directions. In 9D the launch sphere is \(S^7\). The negative Hessian eigenspace gives the tangent plane at the saddle. At finite radius on a curved IAS, the launch must follow the stable manifold. Use several charts where faces meet, a chart loses transversality, or symmetry creates critical sets. [Bader's gradient-trajectory construction](https://www.chemistry.mcmaster.ca/aim/aim_2.html)

### Finding bond-saddle directions from an attractor

For a smooth density, write \(f(r,n)=\rho(a+rn)\) for attractor \(a\), radius \(r>0\), and direction \(n\) on the unit sphere. A spherical-harmonic expansion of \(f(r,\cdot)\) can seed angular stationary branches. For any tangent variation \(\delta n\) with \(n\cdot\delta n=0\), the chain rule gives \(\delta_n f=r\,\nabla\rho\cdot\delta n\). The radial derivative is \(f_r=n\cdot\nabla\rho\). Thus

\[
 \nabla_{S^2}f=r(I-nn^{\mathsf T})\nabla\rho,\qquad
 \nabla\rho=n f_r+\frac1r\nabla_{S^2}f .
\]

An angular stationary point is a full density critical point precisely where its radial derivative also vanishes. Along a smooth angular ridge, let \(\theta(r)\) be local angular coordinates with \(f_\theta=0\) and angular Hessian \(B=f_{\theta\theta}\prec0\). Then

\[
 \theta'(r)=-B^{-1}f_{\theta r},\qquad
 \frac{d}{dr}f(r,\theta(r))=f_r,\qquad
 \frac{d^2}{dr^2}f(r,\theta(r))=f_{rr}-f_{r\theta} B^{-1} f_{\theta r}.
\]

At a radial zero, positive reduced curvature gives one positive and two negative curvatures in the full Hessian. The two bond-path directions are the signs of its unique positive-curvature eigenvector. Trace both branches uphill to identify their attractors. A local multipole truncation proposes directions. A complete count needs coverage of all relevant angular branches and their bifurcations or a separate domain-wide root count. On a site with threefold symmetry, \(\lvert m\rvert=3\) is the first allowed nonzero azimuthal harmonic. It can seed a triplet of directions related by rotation. Pair searches can run without a distance cutoff, while a separate density search covers hollow regions and off-nuclear attractors. Verified field symmetry allows projection of equivalent results.

The same derivative split holds on \(S^{d-1}\) with the declared spatial metric in orthonormal linear coordinates. The ridge Hessian then has \(d-1\) angular directions. In three dimensions the Cerjan–Miller and Baker saddle searches are useful refinement alternatives when applied to \(-\rho\). Their index-one energy saddle corresponds to one positive density curvature. The two uphill density traces still give the graph endpoints. [Cerjan–Miller](https://doi.org/10.1063/1.442352) · [Baker](https://doi.org/10.1002/jcc.540070402)

### The spacetime Jacobian and moving flux

Write a time-preserving volume chart as \(\Phi(t,\xi)=(t,X(t,\xi))\), using the same time units in the domain and image. Its differential is

\[
D\Phi =
\begin{pmatrix}
  1 & 0 \\
  \partial_t X & D_\xi X
\end{pmatrix},
\qquad
\det D\Phi=\det D_\xi X .
\]

Expansion by the first row gives the determinant. For a nonconstant volume density, include its ratio between image and domain in the change of measure. The time column still enters the side geometry. For an IAS given by \(F(t,X)=0\), with interior \(F<0\), differentiate \(F(t,X_S(t))=0\) along a boundary path to get

\[
\partial_t F+d_XF(\partial_t X_S)=0,
\qquad
n=\frac{\nabla_g F}{\lVert\nabla_g F\rVert_g},
\qquad
u_n=-\frac{\partial_t F}{\lVert\nabla_g F\rVert_g}.
\]

For a density \(p\) with physical current \(\mathscr J\), source \(s\), and fixed spatial volume measure, integrate \(\partial_t p+\operatorname{div}\mathscr J=s\) over the moving atom. Motion of the side adds \(pu_n\) to the rate of the cap integral. The divergence theorem gives the outward current term. Together they give

\[
Q(t_1)-Q(t_0)
+\int_{t_0}^{t_1}\!\int_{\partial\Omega_A(t)}
  (\mathscr J\cdot n-pu_n)\,dS\,dt
=\int_{t_0}^{t_1}\!\int_{\Omega_A(t)}s\,dV\,dt ,
\qquad Q(t)=\int_{\Omega_A(t)}p\,dV .
\]

Include each side patch and every finite-domain boundary in the surface integral. In general coordinates use the declared measure and corresponding flux form. The slice rule \(\nabla_g f_k\cdot n=0\) specifies the partition. Evaluate the physical side flux, cap changes, and sources separately. A flow whose evolution parameter also moves the time coordinate has its own vector field and volume form. Its log Jacobian evolves by the divergence in that full volume form.

### Critical events and the \(4\times4\) Hessian

Use \(\tau=ct\) for space and time in the same units. A physical-space critical event in \((\tau,\mathbf x)\) uses a \(4\times4\) Hessian. In a declared frame or foliation, \(J^0\) or the normal component of the physical current can supply the topology scalar. A joint field uses all time–particle and interparticle blocks of its \(7\times7\) or \(10\times10\) Hessian.

The existing C and Wolfram \(4\times4\) inertia routines classify a supplied matrix, with an undetermined sign where the numerical test cannot resolve curvature. A spacetime search still needs time and mixed derivatives from the evolving state and a search or continuation step to locate the events. There are five nondegenerate Hessian types. Including every Hessian rank gives \(\sum_{r=0}^{4}(r+1)=15\) inertia classes, since for each rank \(r\) the positive count can be any of \(0,\ldots,r\). Degenerate critical geometry depends on more than the inertia.

Let \(X_\star(\tau)\) be a branch with \(\partial_X f_k=0\) and invertible spatial Hessian \(A=\partial_X^2 f_k\). Differentiating the slice critical-point equation and the critical value yields

\[
0=b+A X_\star',\qquad b=\partial_X\partial_\tau f_k,\qquad
\frac{d}{d\tau}f_k(\tau,X_\star)=\partial_\tau f_k .
\]

The branch reaches a spacetime critical event when \(\partial_\tau f_k=0\). At that event complete the square in the Hessian quadratic form, with variations \(u\) in time and \(v\) in space:

\[
 f_{\tau\tau}u^2+2u b^\mathsf{T}v+v^\mathsf{T}Av
 =(v+A^{-1}bu)^\mathsf{T}A(v+A^{-1}bu)
  +(f_{\tau\tau}-b^\mathsf{T}A^{-1}b)u^2 .
\]

The sign of \(f_{\tau\tau}-b^\mathsf{T}A^{-1}b\), the second derivative of the critical value along the branch, adds the time direction to the inertia of the spatial block. Report the inertia of the real quadratic form and the coordinate and frame conventions. A zero Schur complement calls for higher variation along the branch. A singular spatial block calls for a local degeneracy or bifurcation analysis. In a stationary field, a nondegenerate slice critical point persists as a critical line with a time null direction. [Haynsworth's inertia formula](https://doi.org/10.1016/0024-3795(68)90050-5)

For example, take a translating Gaussian with a varying peak \(f=\exp[a\tau^2/2-(X-V\tau)^\mathsf{T}K(X-V\tau)/2]\) and \(K\) positive definite. At \((0,0)\), \(A=-K\), \(b=KV\), and \(f_{\tau\tau}=a-V^\mathsf{T}KV\). Completing the square cancels the translation term and leaves time curvature \(a\). When \(a=0\), the translating peak is a critical line, despite the negative time diagonal at a fixed \(X\) for \(V\ne0\).

### Frame orientation, quantities, and geometric export

Store a reference point, oriented frame, and time continuation for each volume or IAS patch. At a regular IAS the outward normal selects the side. A 3D IAS still has an in-plane angle, the yaw of the frame. In higher dimensions keep the rotation of the whole tangent frame. When curvature is repeated, carry the eigenspace and a frame transport rule. Changing the frame rotates vector and tensor components and leaves scalar integrals unchanged. Pull back density, current, kinetic densities, stress, traction, and volume or area form to the same chart. Across states, a chart correspondence is valid on the common patches with the declared alignment and measure.

In Lengyel's physical-spacetime PGA, a critical event is a homogeneous point \(P\). For independent ideal directions \(u_1,\ldots,u_k\), the blade \(P\wedge u_1\wedge\cdots\wedge u_k\) gives the affine tangent \(k\)-flat through that event. This encodes the tangent geometry of every Hessian signature. Store the Hessian or its curvature data with the blades. A straight connection uses \(P_1\wedge P_2\), and a curved path uses an oriented parametric curve or an ordered set of segments. Record whether the curve traces the slice critical set or follows a specified gradient or current field, and evaluate its causal character from its tangent and the spacetime metric. The joint \(9+1\) geometry requires a higher-dimensional exterior representation or a declared projection to physical spacetime. [Lengyel's projective spacetime algebra](https://terathon.com/blog/relativistic-inertia.html)

Use this convention for new derivations, solvers, and graphics. The implementation status below identifies the paths available today.

## Current status

- The production `qtaim_wfn` topology, critical-point, and basin routines operate on the electronic one-particle density. The C API has an electronic active-space 2-RDM path; it does not have proton/electron mixed RDMs, a three-particle RDM, or a general MC-QTAIM Gamma-basin pipeline.
- `qtaim_dirac_polar_mth` returns the electron-sector density `Gamma_e = J_e^0 = psi† psi >= 0`. It may vanish at nodes. It is not a mass-weighted electron-plus-nuclear density.
- The optional `qtaim_sector_plugin.eval_osmotic_ga44` callback is provider-defined and is not connected to QTAIM critical-point or basin analysis. Compton/Erf helpers and horizon metadata are likewise not an active basin path.
- The separate `rfwb` research solver stores the full three-body variational coefficients and exposes the midpoint electron marginal and a center-of-mass mass-weighted Gamma. Its current accelerated API returns Gamma component **values** for `order == -1`, and total Gamma jets for orders 0–2. It does not expose species-resolved derivative jets or pair-/three-body RDM factors for QTAIM.

## Keep these mathematical objects distinct

For a nonrelativistic multicomponent state in a common body-frame coordinate, define the species number-density marginals `rho_s^(1)(r)` and

```text
Gamma_MC(r) = sum_s (m_e / m_s) rho_s^(1)(r) >= 0.
```

This is the scalar field whose three-dimensional zero-flux basins define the MC-QTAIM partition. The mass factors are part of this field definition. `Gamma_MC` is nonnegative; it is not guaranteed strictly positive. The electron density `rho_e(r)` and `Gamma_MC(r)` are distinct fields at finite masses and must be labeled by state, frame, and normalization.

For the full non-Born–Oppenheimer three-particle states, distinguish the two RDM hierarchies:

- **H2+ (`e,p,p`):** `gamma_e^(1)` and `gamma_p^(1)` have traces 1 and 2; `Gamma_ep^(2)` is the electron–proton pair RDM and `Gamma_pp^(2)` the ordered proton-pair RDM; `Gamma_epp^(3)` is the full three-particle RDM. In ordered particle-counting normalization, their traces are 2, 2, and 2, respectively, for `Gamma_ep^(2)`, `Gamma_pp^(2)`, and `Gamma_epp^(3)`. The normalized joint probability `|Psi(r_e,r_p1,r_p2)|^2` instead integrates to 1. The proton coordinates obey the spatial exchange condition selected jointly with nuclear spin and rotation.
- **HD+ (`e,H,D`):** `gamma_e^(1)`, `gamma_H^(1)`, and `gamma_D^(1)` have trace 1; `Gamma_eH^(2)`, `Gamma_eD^(2)`, and `Gamma_HD^(2)` are pair RDMs; `Gamma_eHD^(3)` is the full mixed-species three-body RDM. Each mixed-species RDM has trace 1 in particle-counting normalization here. H and D are distinguishable; there is no H–D exchange constraint.

For either system, the diagonal of the full 3-RDM is the joint coordinate probability (up to the stated RDM normalization); contraction over one coordinate yields the appropriate pair RDM, and further contractions yield the one-body species marginals. `Gamma_MC` depends only on those one-body marginals; the pair and three-body RDMs retain correlations.

State the RDM normalization convention in every API and data file. Under particle-counting normalization, one-body traces are `N_s`, same-species two-body traces are `N_s (N_s - 1)`, and mixed-species two-body traces are `N_s N_t`. A unit-normalized joint probability is a different but related convention. For H2+, the proton 1-RDM has trace 2 and an ordered proton–proton 2-RDM has trace 2; an unordered-pair probability can instead be normalized to 1. Never silently compare these conventions.

`Gamma_MC` depends on one-body marginals. Pair and three-body RDMs encode correlations that explain and enrich the result; they are not extra additive terms in `Gamma_MC`. Ordinary QTAIM topology is the topology of a three-dimensional one-body field. Topology of the full joint density is a separate configuration-space problem. For a three-particle scalar state, after center-of-mass and rotational reduction one can use the three interparticle distances as internal coordinates, together with the triangle domain, the correct internal-coordinate measure, boundary conditions, and an explicitly derived critical-point interpretation. H2+ additionally identifies configurations under proton exchange; HD+ does not identify H and D. A low-rank or natural-function “factor” decomposition of a 3-RDM must name its representation and is not a unique physical topology on its own.

The fixed-R mass-only HD+ rung keeps nuclear coordinates clamped; it can change the electronic field and its QTAIM basins, but it has no quantum proton coordinate and no nuclear RDM. The full e-p-p / e-H-D three-body RDM analysis is a separate non-BO rung and must be labeled and plotted separately.

For systems with identical particles, label species and exchange sectors explicitly. H2+ contains two identical fermionic protons; spatial exchange symmetry is coupled to nuclear spin and rotation. HD+ contains distinguishable H and D nuclei. In a spin-free, equal-mass Coulomb model, removing the proton-identical-particle label does not change the nodeless symmetric ground-state spatial solution. That is a useful null control. An exchange-odd state is a different state/sector and must include its spin and angular-momentum assumptions; it is not a density term added to the ground state.

## Implementation contract across the three stacks

1. **C17 public API:** add an explicit multicomponent state/field handle and a separate result type. Do not encode `Gamma_MC` as a fictitious electron `qtaim_wfn`, and do not reuse `qtaim_atom_result.N`, `q`, `G`, `K`, or `L` with electron meanings. Expose species labels, masses, particle counts, exchange/statistics metadata, coordinate frame, RDM order/normalization, and per-component values. Keep existing electron APIs stable.
2. **Topology and basin properties:** derive critical points and zero-flux surfaces from `Gamma_MC`; integrate each species' property density over those same basins. Report raw component and total populations, `L_s`, their raw sum, and an independently evaluated Gamma surface-flux residual. Never infer one basin population from closure. Implement a separate joint-configuration topology entry point for the full three-body density; it must report the coordinate chart, measure, exchange constraints, and domain boundaries.
3. **Native Wolfram Language:** implement both topology paths and the same result schema natively, with exact/arbitrary-precision evaluation where practical. Make RDM contractions, traces, permutation symmetry, and the `rho -> Gamma_MC` mass limit inspectable.
4. **WL+C bridge:** bind both topology paths through `ForeignFunctionLoad`; compare C/native-WL results on the same state, coordinate chart, and RDM convention. The bridge must not reinterpret C-only callbacks or hide the field source.
5. **Parallel execution:** parallelize independent point, tensor, and quadrature kernels with OpenMP. Keep component accumulation and reductions in a fixed documented order for serial/threaded reproducibility. Avoid nested parallel regions in the electronic/nuclear solver and QTAIM integrator.

## Validation gates before plots or publication

- RDM traces and all contraction identities hold at the stated normalization.
- Same-species permutation symmetry/antisymmetry and H2+ nuclear-spin/rotational exchange selection are enforced; HD+ uses distinguishable H and D labels.
- Joint-density critical points/topology are invariantly reported with their internal-coordinate chart, measure, exchange quotient, singular/collision boundaries, and convergence checks; do not present grid-cell extrema as certified critical points.
- Component density jets sum to the total Gamma jets in one frame and coordinate convention.
- `integral Gamma_MC = sum_s (m_e/m_s) N_s` and the raw basin-population closure are reported, not forced.
- Each component's basin `L_s` is compared against its own surface flux on the Gamma-defined boundary; the raw total is reported even when numerical cancellation remains.
- The infinite-nuclear-mass / clamped limit recovers the appropriately normalized electron-field analysis; equal-mass labeled and physical exchange-even ground states agree as a null control.
- Basis, quadrature, surface, and thread-count convergence are shown. C/WL parity is a cross-implementation check, not an independent science reference.
- A page review is not marked passed until an independent derivation, numerical provenance audit, and citation audit are recorded.

## Ordered result set

1. Finish and report the fixed-R=2 bohr HD+ finite-mass rung. It has clamped nuclei and no proton RDM; do not imply that it answers the quantum-proton question.
2. For full non-BO `J = 0, v = 0` H2+ and HD+, show the 3D topology of `Gamma_MC`, each particle-resolved one-body contribution, and pair-correlation maps derived by contracting the 3-RDM.
3. Also report the topology of `Gamma_epp^(3)` for H2+ and `Gamma_eHD^(3)` for HD+ in a declared internal-coordinate representation. These are distinct configuration-space results, not extra 3D QTAIM basins. Apply the H2+ proton-exchange condition and the distinguishable H/D coordinates in HD+.
4. Add the equal-mass labeled/exchange-even null control, then any exchange-odd sector only as a separately specified state with valid spin/rotational quantum numbers.

For a 3-RDM “factor” or low-rank component, report whether it is a contraction, a symmetry/permutation component, or a numerical decomposition (including its basis and normalization). Only the complete state-derived density and its well-defined marginals have a direct physical interpretation; an arbitrary decomposition factor's topology is representation-dependent.

Primary references for the definitions and exchange constraints:

- [Gharabaghi and Shahbazian, “Incorporating nuclear vibrational energies into the ‘atom in molecules’ analysis: An analytical study” (2016)](https://arxiv.org/pdf/1611.04608), especially the MC-QTAIM mass-weighted Gamma and species one-particle densities.
- [Goli and Shahbazian, “The Two-Component Quantum Theory of Atoms in Molecules (TC-QTAIM)” (2013)](https://arxiv.org/abs/1310.5086), on second-order RDMs and particle localization/delocalization.
- [Schiller et al., “Quantum state preparation of homonuclear molecular ions enabled via a cold buffer gas” (Phys. Rev. A 95, 043411 (2017))](https://doi.org/10.1103/PhysRevA.95.043411), on H2+ proton exchange, nuclear spin, and rotational sectors.
