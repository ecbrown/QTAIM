# Multicomponent QTAIM and RDM implementation handoff

This note defines the scientific and software boundary for adding quantum nuclei and particle-resolved reduced density matrices (RDMs) to QTAIM. Read it with `AGENTS.md`, `CONVENTIONS.md`, and `HANDOFF.md` before changing the public API, the native Wolfram reference, or the Wolfram-to-C bridge.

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
