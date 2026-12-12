# G_AIM applied to G_SM as well as G_chem (proposal; sequestered)

Status: a proposal and a list of what would have to be shown. Nothing here is a result, nothing is formalized, and it is outside the library. It was written from the project's formalism notes (the open-subsystem extension F_AIM and the partition lattice Delta G_AIM) and not from a repository page that defines them.

## 1. The statement proposed

F_AIM maps a bulk algebra to its open-subsystem extension:

    F_AIM : G_bulk  |->  G_bulk (boxplus) Delta G_AIM(G_bulk),    Delta E_global = 0,

where Delta G_AIM is the Boolean partition lattice of the basins selected by the zero-flux condition. The proposal is that F_AIM is defined on a class of bulk algebras and that both G_chem and G_SM belong to that class, so that chemistry is the case G_bulk = G_chem and not a separate construction.

## 2. Why the Standard Model should be in the domain

1. The selection step does not use the gauge group. Closure under a local real amplitude rescaling cancels any Hermitian connection (Lean: `nonabelian_scaling_channel`, for any complex inner-product space). The condition that results is the same zero-flux condition for G_chem and for G_SM.
2. Delta E_global = 0 is a statement about boundaries. On a shared zero-flux surface the two boundary terms have opposite normals and cancel, whatever the bulk algebra is.
3. If the Lie algebra of G_SM is realized as bivectors of a Clifford algebra, G_bulk and Delta G_AIM are in one algebra, and the cancellation of the connection is the statement that a bivector is odd under reversion: the scalar part of an odd element is zero, so the scalar part of (Phi~ D Phi) + (D Phi)~ Phi is the derivative of the scalar part of Phi~ Phi. This identity was checked by hand only.

## 3. Where F_AIM is undefined or degenerate (from the Standard Model page)

| Sector | What happens to F_AIM |
| --- | --- |
| first-order chiral fermions | the amplitude channel is empty, so no boundary condition: undefined at first order |
| color and weak-isospin charge | not a gauge-invariant regional population: F_AIM acts only on the gauge-invariant (singlet) subalgebra |
| confined hadrons | the free-boundary condition closes the current: the partition lattice is the trivial partition, one closed basin |
| gauge fields | part of G_bulk, not partitioned; the on-shell density (E^2 - B^2)/8 pi is not zero, which is the obstruction recorded for the moving boundary |
| Higgs doublet, spin-0 matter, two-component electrons and muons | defined: nonnegative second-order density with an amplitude channel |

## 4. What would have to be shown

1. A definition of the class of bulk algebras on which F_AIM is defined (second-order positive matter sector with a Hermitian connection), stated so that G_chem and the Higgs, spin-0 and Pauli sectors are members.
2. That Delta E_global = 0 holds when the gauge-field energy is in the bulk: this is exactly where the obstruction for a dynamical field sits, and it may fail or need a condition.
3. That restriction to the gauge-invariant subalgebra is a functor and that the partition is compatible with it.
4. A Clifford realization of the gauge algebra (so(n), u(n) and su(2) as bivectors are standard; su(3) x su(2) x u(1) in one algebra is the literature of Spin(10) and related embeddings, to be read and cited, not assumed).
5. A Lean statement of the reversion identity in section 2.3 (Mathlib has `CliffordAlgebra`).

## 5. Boundaries of this note

No library code is changed. The library knows only the electromagnetic U(1) connection. The generalization is not scheduled; it needs the maintainer's decision.
