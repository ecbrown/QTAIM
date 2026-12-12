# Three core axioms for QTAIM in ℒ_chem, in space and in spacetime, with electromagnetism

*Note 2026-12-12 (later): the full derivation is now the page `site/articles/first-principles.html` (source `site/first-principles/source.txt`); Axiom 3 was corrected there to the amplitude channel. This file is the short form.*

*Proposal, 2026-12-12, for the maintainer. It reorganises the register (`lean/POSTULATES.md`, version 1.5) and the chain of
`first-principles.md`; it changes neither. A register entry is approved by the maintainer only; this file proposes wording.
Marks: ✅ proved in Lean or checked exactly; 🟨 argued; ❌ not established. Status: unreviewed.*

## 1. The proposal in one table

| | Axiom | Kind | Register entries it replaces or summarises |
| --- | --- | --- | --- |
| **1** | **The law.** Matter and fields obey the stationary action of ℒ_chem: gauge-covariant (`D = ∂ − i(q/ħc)A`, charge `q`), Dirac matter minimally coupled, Maxwell fields sourced by the matter four-current, nuclei as stated. In space: its reduction on a named slice (Pauli–Schrödinger). | law | A1, A2, B1–B4, C1, C4, D1, D2 |
| **2** | **Subsystems are regions, and the energy of every region is nonnegative.** A subsystem is a region `Ω` of a named slice `u`; its action and its observables are the regional integrals of local densities; the kinetic energy of every region is `≥ 0`. | law (positivity) + choice (the slice) | B5, E1 (representative), E4, E5, E6, S |
| **3** | **An atom is a region closed under local amplitude rescalings, with one attractor.** `Ω` is closed when the regional variation under local real rescalings `δψ = εψ` leaves no boundary term that is not identically zero (corrected 2026-12-12: the phase channel measures the allowed current and is not asked to close; see the page `site/articles/first-principles.html`, section 6.3); it is an atom when it is open, closed, and its closure contains exactly one attractor of the positive density. | definition | E1 (zero flux, one attractor), E2, E9 (the selector) |

Everything else in the register (the atomic energy, the Berry curvature, the stress plug-in, the current pair) is a *definition on
top of* these three or a named choice (a regularity, a truncation, a nuclear model).

## 2. What each axiom gives, and what the project already proves

**Axiom 1 gives the balance laws for every region**, with every surface term kept (the register's Layer 0): continuity, local
Ehrenfest force and virial.

- ✅ `DiracCurrent.dirac_current_conserved`, `DiracGordon.gordon_pointwise`, `CoreLocalForce.local_ehrenfest`,
  `CoreLocalForce.local_virial`, `CoreLocalForce.box_ehrenfest`, `OpenAtomVirial.virial_image`.
- Electromagnetism: the covariant derivative makes `ρ`, `G` and `J` gauge invariant. The magnetic field enters the force (the
  Lorentz term) and the squared Dirac equation (the Zeeman term, a lower-order term that adds no boundary term). It does not
  change the amplitude channel of Axiom 3: the boundary term `ε ∇ρ·n` has no `A` in it, while the phase channel's current does
  (`J = ħ/2mi(ψ̄Dψ − …)`, with `A`). ✅ `FirstPrinciples.scaling_channel` (no `A`), `FirstPrinciples.phase_channel`.

**Axiom 2 gives the representative, from positivity.** This is the new step. The kinetic density has a one-parameter family of
equivalent forms `T_α = G + α∇²ρ` (the gradient form `G ≥ 0` plus a divergence). All have the same field equations and the same
global integral, so the first-order principle cannot choose (register E1, E2: "the representative is a choice").
Nonnegativity of the kinetic energy of *every* region does:

- at a critical point of `ψ` one has `G = 0`, and `∇²ρ` takes both signs across states (`ψ_ε = 1 + εx²`: `∇²ρ = 4ε`);
- so `T_α ≥ 0` on every small region requires `4αε ≥ 0` for both signs: `α = 0`.

✅ `FirstPrinciples.positivity_forces_gradient_representative` (one variable, with `family_values`) and, in any finite dimension with one orbital,
`FirstPrinciples.positivity_forces_gradient_representative_nd` (`FirstPrinciplesND.lean`, test states `1 + c⟪v,x⟫²`), standard axioms only. The Laplacian form
`K = G − (ħ²/4m)∇²ρ` (✅ `KineticIdentity.kineticK_sub_kineticG`) is excluded because its regional integral is negative on some
regions: ✅ the same lemma. In Dirac theory the same argument on the slice's positive inner product selects the
coercive `u`-projected representative `G_u ≥ 0` (Branch B) and excludes the indefinite frame-free `ψ̄ψ` (Branch A, whose
density is not `≥ 0`). 🟨 for the Dirac statement: the argument is the same, the Lean is for the one-variable family only.

*What this removes.* The dyadic text's axiom Q1 ("no bare second-order jets") and the register's "the representative is a
choice" are replaced by a physical statement, positivity of regional kinetic energy. *What it does not remove:* the slice
(`u`) is still named, and the family `T_α` is the family of jets of that order; a different family (higher jets) is not excluded
by the Lean lemma. ❌ completeness over all local densities.

**Axiom 3 gives the zero-flux atom.** With `G` (Axiom 2) the amplitude channel carries exactly `ε ∇ρ·n` and the phase channel the
current. Closure means both vanish.

- ✅ `FirstPrinciples.hasDerivAt_normSq`, `scaling_channel`, `phase_channel`, `scaling_flux_vanishes_iff`: closure under local
  amplitude scalings is `∇ρ·n = 0` pointwise; a constant `ε` gives only the net flux.
- For real stationary states the phase channel is zero, so the amplitude channel carries the condition. 🟨 (time reversal, not in Lean).
- ✅ covariance: `SurfaceLaw.covariant_parallel`, `flux_iff_of_parallel`; `SelectorUniqueness.zeroFlux_iff_J0` (the flux of any multiple of
  `∇ρ`, so the condition does not depend on which constant or monotone function of `ρ` is used).
- ✅ the region is the basin: `BasinInt.basin_boundary_gradient_flux_zero`, `Determination.mem_iff_mem_basin`,
  `Determination.j0_atom_determined`; coverage `Basins.j0_partition`, with cusps `Cusps.atom_partition`.
- ✅ the index rule for the attractors, bonds, rings and cages: `Topo.alternating_count_of_inward`
  (`n − b + r − c = 1`), `Topo.sum_sign_det_of_periodic` (`0` in a crystal).
- ✅ the regional kinetic and virial energies close without anomaly on such a region (the zero-flux case of the regional action:
  `OpenAtomRegionalAction.regional_action_zero_of_zero_flux`).

## 3. Space and spacetime

| | Space (named slice at rest, with `B` and `E`) | Spacetime (worldtube, first-order Dirac) |
| --- | --- | --- |
| Field | `ρ = ψ†ψ` | `ρ_u = ψ†ψ` on the slice `u`; frame-free competitors `ρ_S`, `ρ_prop` |
| Axiom 1 | Pauli–Schrödinger, gauge covariant | Dirac–Maxwell; the first-order action's amplitude channel is identically zero ✅ `SelectorUniqueness.dirac_amplitude_boundary_term_vanishes` |
| Axiom 2 | `G ≥ 0` by positivity | positivity selects the coercive `G_u` on a named slice; the indefinite `ρ_S` is excluded 🟨 |
| Axiom 3 | `∇ρ·n = 0` | `n·(h_u ∇ρ_u) = 0` on the timelike boundary of the worldtube; allows charge transfer (`J·n ≠ 0`) |
| Frame | none | the slice is named (register E2, P5); basins depend on `u`; the index sum does not |
| Open | none within the three | ❌ `ρ_prop`: frame-free and positive; whether an action produces it |

Why Axiom 2 is needed in spacetime: the first-order action cannot choose the atom (the amplitude channel is zero), so the choice
is forced to the second-order form, and positivity then picks which one. This is the register's E2 ("nothing in the first-order
action selects it") made into a derivation, up to the slice.

In geometric algebra the same chain reads in one grade (HANDOFF Part 11): the boundary term of closure is the scalar part
`⟨n ∇ρ⟩₀ = n·∇ρ`, and requiring the whole `n M = 0` forces `M = 0`. The Takabayasi decomposition `ψψ̃ = ρ e^{iβ}` makes `ρ_prop`
and `ρ_S` the magnitude and the real part of one object (`first-principles.md` §7).

## 4. Which are really axioms

- Axiom 1 is a law; it is the project's A1–D2 and cannot be reduced.
- Axiom 2 has two parts: a law (regional positivity), and a choice (the slice, and the regional form of the action). Of these
  only positivity is a statement about nature that can be tested.
- Axiom 3 is a definition: closure under the stated deformation class. The deformation class (local complexified scaling) is the
  choice behind it. The theorem is that this definition is equivalent to the basin definition; the register's E9 can then be
  stated as a *theorem about* Axiom 3, with the maxima labelling the atoms.

Could it be two? Merge 2 and 3 as "atoms are the regions of a slice that are closed under their own deformations and have
nonnegative kinetic energy", at the price of one longer axiom. Could it be one? Not honestly: the law (1) cannot imply the
definition of a subsystem (3). So "two or three" is the answer; three is the clearest.

## 5. What would make this a theorem and not a proposal

1. ✅ Done for one orbital in any finite dimension (the family `G + αΔρ`). Still open: many orbitals, the full family of
   local densities of that jet order, and the Dirac inner product.
2. State Axiom 3's closure class as a Lean definition and prove the equivalence with the basin definition from it, in one
   file that cites the existing `Determination` and `BasinInt` results.
3. The relativistic statement: positivity with the Dirac positive inner product; and the open question of `ρ_prop`.
4. A review (blind) of the axiom wording, then the maintainer's approval line by line, as for the register.
