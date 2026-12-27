# Proposed core axioms K1–K3 for the register (for approval, line by line)

*Draft 2026-12-12, from `concordance/core-axioms.md`. **Nothing in `lean/POSTULATES.md` is changed.** Each proposed entry is in
the register's format (ID, wording, kind, what it leaves out or risks). It becomes part of the register only when the
maintainer approves it, as for every earlier entry; a changed or new entry is proposed again until approved. Postulates enter
Lean only as named hypotheses (STANDARD.md, rule 4).*

## 1. The three entries

| ID | Postulate | Kind | Leaves out or risks |
| --- | --- | --- | --- |
| **K1** | **The law.** Matter and electromagnetic fields obey the stationary action of ℒ_chem on flat spacetime of signature (+,−,−,−): a Dirac field of charge q minimally coupled through the gauge-covariant derivative D = ∂ − i(q/ħc)A, a Maxwell field sourced by the matter four-current, and nuclei as stated in C4, C5. In space, on a named slice at rest, the same statement for its Pauli–Schrödinger reduction, with the same gauge covariance. Consequently the balance laws (continuity, local Ehrenfest force and virial) hold for every region, with every surface term kept. | law | gravity, weak and strong forces (A2); field quantisation (D3–D5); the choice of projector, truncation and nuclear model (C2–C6). It names no subsystem. |
| **K2** | **Subsystems are regions of a named slice, and the kinetic energy of every region is nonnegative.** A subsystem is a region Ω of a slice with a stated unit timelike vector u (the nuclear rest frame by default); its action and its observables are the regional integrals of local densities of the slice; and for every Ω and every state the regional kinetic energy T(Ω) ≥ 0. | law (nonnegativity), choice (the slice and the regional form) | **The slice is a choice:** the basins depend on u, the index sum does not. **Scope of the consequence:** the Lean result that nonnegativity forces the gradient density G over the family G + αΔρ is proved for one orbital in any finite dimension (`FirstPrinciplesND`); other jets of the same order, many orbitals with the Dirac inner product, and the frame-free competitor ρ_prop are not covered. |
| **K3** | **An atom is a region of the slice that is closed under local amplitude rescalings and has one attractor.** Ω is closed when the first variation of its regional action under every local real rescaling of the amplitude, δψ = εψ with ε an arbitrary real function of position (zero at the end times), has no boundary term other than one that is identically zero. A local change of phase is a gauge transformation: it measures the current crossing the boundary, which is allowed (a boundary that forbade it would freeze every population), and a constant phase leaves the net flux, which is zero for a stationary state. Ω is an atom when it is closed, open, and its closure contains exactly one attractor of the positive density ρ_u = ψ†ψ of the slice. Attractors need not be at nuclei. | definition | **The deformation class is a choice:** a constant ε gives only net zero flux; an unrestricted δψ gives ∇ψ·n = 0, which fails on nodal surfaces. **Corrected 2026-12-12:** an earlier wording asked for closure under the phase channel as well; for a stationary state with currents (a magnetic field) that cannot hold pointwise, and for real states it is trivial. The amplitude channel carries the condition. The first-order Dirac action has no amplitude boundary term: closure is stated for the second-order (K2) action. |

## 2. What each follows from, with the Lean that proves the step

*(✅ proved in Lean or checked exactly; 🟨 argued; ❌ not established.)*

| Consequence | From | Status and name |
| --- | --- | --- |
| Continuity, local force and virial for every region | K1 | ✅ `DiracCurrent.dirac_current_conserved`, `DiracGordon.gordon_pointwise`, `CoreLocalForce.local_ehrenfest`, `local_virial` |
| The representative: G, not the Laplacian form | K2 | ✅ one orbital, any dimension: `FirstPrinciples.positivity_forces_gradient_representative_nd`; the one-variable form `positivity_forces_gradient_representative`; the identity `KineticIdentity.kineticK_sub_kineticG` |
| The Laplacian form vanishes on shell | K2 | ✅ `OpenAtomLaplacian.lagK_on_solution` |
| Closure under amplitude scaling is ∇ρ·n = 0 | K3 | ✅ `FirstPrinciples.scaling_channel`, `scaling_flux_vanishes_iff`, `hasDerivAt_normSq` |
| The phase channel measures the current through the boundary and is allowed to be nonzero | K3 | ✅ `FirstPrinciples.phase_channel` (the boundary term is the probability current) |
| The flux condition is independent of constants and monotone functions of ρ | K3 | ✅ `SurfaceLaw.covariant_parallel`, `flux_iff_of_parallel`, `SelectorUniqueness.zeroFlux_iff_J0` |
| No other covariant first-order boundary rule determines the atom | K3 | ✅ `SurfaceLaw.CovariantCondition.exists_factor_angle`, `SurfaceLawVariable` |
| A closed region with one attractor is the basin | K3 | ✅ `BasinInt.basin_boundary_gradient_flux_zero`, `Determination.mem_iff_mem_basin`, `Determination.j0_atom_determined` |
| The basins cover space almost everywhere | K3 | ✅ `Basins.j0_partition`; with nuclear cusps `Cusps.atom_partition` |
| Regional kinetic and virial energies close without anomaly | K2, K3 | ✅ `OpenAtomRegionalAction.regional_action_zero_of_zero_flux` |
| n − b + r − c = 1 (0 in a crystal) | K3 | ✅ `Topo.alternating_count_of_inward`, `Topo.sum_sign_det_of_periodic` |
| The four critical-point classes | K3 | ✅ `SelectorUniqueness.critical_point_attractor_iff`, `critical_point_cage_iff` |
| In the first-order Dirac action the amplitude channel is empty | K1 | ✅ `SelectorUniqueness.dirac_amplitude_boundary_term_vanishes` |
| Electromagnetism leaves the amplitude boundary term unchanged | K1, K3 | ✅ `scaling_channel` has no A; the phase channel's current has A |
| Non-nuclear attractors have basins of their own (register E3) | K3 | 🟨 the definition covers it; the released code does not yet build them |

## 3. How the existing entries map

| Existing | Becomes |
| --- | --- |
| A1, A2, B1–B4, C1, C4, D1, D2 | **K1** (kept as the law) |
| B5 (Schwinger's principle for a region), E1 (representative), E4, E5, E6, S (Layer 0) | **K2**; the representative of E1 is derived from nonnegativity, not chosen |
| E1 (zero flux, one attractor), E2 (selector, default J⁰), E9 (selector motivated by the Maxwell source) | **K3**; E2 and E9 become theorems about K3 and the named slice: the labelling by maxima, nuclear or not, is a corollary |
| E3 | corollary of K3, with the code gap noted |
| E7, E8 | definitions on top of K1–K3, unchanged |
| C2, C3, C5, C6, D3, D4, D5, A3 | unchanged inputs, choices and open items |

## 4. What stays open, stated plainly

1. K2's nonnegativity is a statement about nature that has to be justified for every region, including regions whose boundary
   cuts through a nucleus (cusps); the Lean treats smooth amplitudes only.
2. The relativistic form of K2 (positive inner product of the slice, the coercive representative) is argued, not proved. The
   frame-free positive density ρ_prop is a competitor that these three do not exclude.
3. K3's closure is the amplitude class only; the phase channel is allowed to carry current, and translations (stress traction) and
   higher-order deformations are not asked to close.

## 5. Approval

Reply with the lines to approve, change or reject (K1, K2, K3, and the mapping in section 3). Nothing is added to
`POSTULATES.md` or to `ledger.json` until then.
