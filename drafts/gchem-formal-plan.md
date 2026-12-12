# The chemical geometric algebra beyond the surface law: a formal plan

*Draft of 2026-12-11 for item 5 of [STATE.md](../STATE.md), release 1.11.0. The agent's proposal, unreviewed. Internal:
nothing here is on the site, in the C ABI or in `CONVENTIONS.md` until it is derived and reviewed. The aim and the
definitions of 𝒢_0 and 𝒢_AIM are the maintainer's ([HANDOFF.md, Part 11](../HANDOFF.md#part-11-unified-aim-in-the-chemical-geometric-algebra));
where this plan departs from the proposals written there, the departure is marked "clarification" or "finding".*

Every claim carries a label: **Lean** (a theorem of `lean/QtaimProofs/Gchem.lean`, standard axioms only),
**Wolfram** (a symbolic check in the library's reference algebra, `wolfram/checks/GchemCore.wls`), **classical** (a known
theorem, cited from memory and to be verified before any site use, not formalized), **proposed** (a definition or
statement of this plan) or **open**.

## 1. The aim in one paragraph

QTAIM is to carry all of atoms-in-molecules theory in one computational and theoretical framework, with every object
expressed in its Clifford algebra and not in disconnected dyadics. The message of the project has four steps: the
calculation gives the fields; the action gives balance laws for every region; the selector determines the atoms (the
selector postulate, E9); AIM is what is computed on them. The two algebras of the title serve steps 1 and 4: 𝒢_0 is the
calculation, 𝒢_AIM is AIM done on it. This plan says what each is as a mathematical object, which statements make the
unification precise, which of them are proved, which are provable now, and which are open. The cohomology question gets
an answer in section 5.

## 2. What the objects are

### 2.1 The algebra 𝒢_chem

𝒢_chem is the Clifford(-Weyl) algebra of the quadratic space of ℒ_chem (`CONVENTIONS.md` section 6). Its
single-particle core is 𝒢_{4,4,0}, with generators g_0 … g_7 and signature (+,−,−,−,+,−,+,+). **Lean:** this core is
Mathlib's `CliffordAlgebra` of the diagonal form. The library's 256 blades are the ascending products of generators
(`blade`, `bladeM`); they form a basis (`bladeBasis`, `finrank_Cl`); the product of two blades is the signed blade of
the symmetric difference with the sign table of `qtaim_ga44_blade_sign` and `$ga44SignTable` (`blade_mul`,
`bladeM_mul`); reversion has the sign (−1)^{k(k−1)/2} (`blade_reverse`); and in the coordinates of the basis the product
and the reversion are the convolution and the sign that `qtaim_mv44_gp` and `qtaim_mv44_reverse` compute (`coord_mul`,
`coord_reverse`). This addresses the gap "the specific 256-blade product shown to be this Clifford algebra" of
`lean/GAPS.md`; it says nothing about the C or Wolfram code beyond fixing the rule they are tested against.
**Wolfram:** the sign table equals the product of independent real 16 × 16 matrices for all 65536 pairs of blades, and
`qtaimMV44Reverse` equals the reversed ordered product (Section A of the check).

### 2.2 𝒢_0, the calculation

**Proposed definition.** A calculation is a state in a module of 𝒢_chem together with the local fields it produces.
Concretely, three pieces, each of which exists whether AIM is done or not:

1. an algebra 𝒢_chem (above, and the Fock sector built from the Witt pairs, `DyadicClifford`);
2. a module of it, the space of states (a minimal left ideal; in a finite orbital basis the exterior algebra
   Λ(ℝ^M) on which `fock` acts), and a state in it (a determinant is a blade there);
3. the 𝒢-valued local fields obtained by evaluating local operators in the state: for one electron the even
   multivector ψ ∈ 𝒢⁺_{1,3,0}, the Faraday bivector F, the Dirac current J = ψγ_0ψ̃, the stress F v F, and so on.

AIM asks of a calculation only two things: a scalar selector field f built from its fields (J⁰ = ψ†ψ in the nuclear rest
frame by default) and a family of local densities with their balance laws. This is the maintainer's split: the many-body
state is 𝒢_0, and the Fock generators acting on it belong to its AIM analysis.

**Lean** (local algebra of the calculation, in the spacetime algebra g_0 … g_3):

- The pseudoscalar I = g_0g_1g_2g_3 squares to −1 (`I4_sq`); the Pauli generators e_k = g_kg_0 square to 1, anticommute,
  satisfy e_1e_2 = Ie_3 cyclically and commute with I (`e_sq`, `e_anticomm`, `e_mul_succ`, `I4_comm_e`); the Pauli product is
  (a·e)(b·e) = a·b + I(a×b)·e (`pe_mul`).
- **Maxwell.** For F = E·e + I B·e, F² = (E²−B²) + 2(E·B)I (`faraday_sq`), and 1 and I are independent, so the two parts are the
  grade 0 and grade 4 parts (`faraday_parts`). The duality rotation F ↦ cos t F + sin t I F leaves F v F unchanged for every
  spacetime vector v (`dualRot_stress`) and rotates the pair (E²−B², 2E·B) by twice the angle (`dualRot_sq`). A purely
  electric field and the purely magnetic field with the same vector have the same F v F and opposite F² (`electric_magnetic_stress`,
  `electric_magnetic_square`, `maxwell_blind_example`), and the field E = (1,0,0) and its duality rotation by π/4 have the same F v F while the pseudoscalar
  part of F² is 0 for one and 1 for the other (`pontryagin_blind_example`). So no function of the Maxwell stress, dyadic or tensor, determines the sign of E²−B² or the Pontryagin
  part E·B: this is the precise form of "dyadics are blind to grade 4" for the Maxwell sector.
- **Dirac.** For an even element ψ = (s + v·e) + I(w_0 + w·e): ψψ̃ = σ + ωI with σ = s²−|v|²−w_0²+|w|² and ω = 2(sw_0−v·w) (`spinor_mul_reverse`);
  ψg_0ψ̃ is the spacetime vector with time component J⁰ = s²+|v|²+w_0²+|w|² and space part 2(sv+w_0w+v×w) (`current_eq`);
  (J⁰)² − |J|² = σ² + ω² (`J0_sq_sub`, the Fierz identity); hence √(σ²+ω²) ≤ J⁰ (`rho_le_J0`) and |σ| ≤ √(σ²+ω²)
  (`abs_sigma_le_rho`). J⁰ is the sum of squares of the eight coordinates (`J0_psi8`) and vanishes only at ψ = 0
  (`J0_eq_zero_iff`); σ takes both signs (`sigma_pos_example`, `sigma_neg_example`) and is a quadratic form with four positive and four negative coefficients (`sigma8`); and an
  element with σ = ω = 0 < J⁰ exists, with a nonzero null current (`null_example`). So ψ̄ψ = σ is not a density, ψ†ψ = J⁰ is positive
  definite, and ρ = |ψψ̃| lies between them; this is the maintainer's request to keep ψ̄ψ and ψ†ψ straight, stated as theorems. The
  eight-coordinate forms are those of `qtaim_dirac_polar_mth` (`psi8_eq`, `psi8_mul_reverse`, `psi8_current`). **Wolfram:** the same
  identities hold in `qtaimMV44GP`, and `qtaimDiracPolarMTH` returns these σ, ω and current at 20 random rational spinors.
- **Two square roots of −1.** I is central in the Pauli algebra generated by the e_k (`I4_central_even`); the spin plane
  I_s = g_2g_1 = Ie_3 squares to −1 (`Is_sq`) but anticommutes with e_1, so it is not central (`Is_not_central`); hence
  I ≠ ±I_s (`I4_ne_Is`). The i of Maxwell duality and the i of the Dirac equation (in Hestenes's form, right
  multiplication by I_s) are two different elements, and complex arithmetic merges them.

- **The surface condition as a grade.** For spatial vectors a, b the two orders of the product add up to −2a·b and the scalar part of ab is −a·b (`svec_mul_add_swap`,
  `scalarPart_svec_mul`). With a = n the unit normal and b = ∇ρ, the pointwise zero-flux condition is the vanishing of the grade 0 part of n∇ρ; the rest of n∇ρ is the bivector
  n∧∇ρ, which carries no pointwise condition. For a twice continuously differentiable ρ the geometric derivative of the gradient is the Laplacian with no bivector part,
  ∇∇ρ = −(Σ_i ∂_i²ρ) in this signature, because mixed second derivatives agree (`hessE_symm`, `gradGrad_eq`); that the flux of the bivector part through a closed surface vanishes then
  needs the fundamental theorem of geometric calculus (N1), not yet in Lean.
  A unit normal is invertible (`svec_sq`: n² = −1), so demanding every grade of nM to vanish would demand M = 0 (`mul_eq_zero_of_unit`). The condition therefore has to select one grade,
  and which grade is the choice of representative of ℒ that the surface law and the selector postulate settle. This is the Lean form of the sentence of HANDOFF Part 11, "the zero-flux
  surface removes that ∇ρ-type boundary term through one grade".

**Open for 𝒢_0:** the spin–orbit torque at a surface (the asymmetric canonical stress with its spin flux) needs the stress balance
of the Dirac–Maxwell fields stated in 𝒢 (`DiracStress*` has the dyadic form); the many-body fields of a Fock state need the
state expectation values of section 4.

### 2.3 𝒢_AIM, AIM done on a calculation

**Proposed definition.** 𝒢_AIM is not a second tensor factor. It is a construction applied to an *AIM input datum*:
a space M, a scalar selector field f on it, and a family of 𝒢-valued densities ω on M. Its parts, in increasing
strength of hypothesis:

- **(a) Region operators.** The commutative algebra generated by the indicators θ_A of the basins of f. When the basins
  partition space, θ_Aθ_B = δ_ABθ_A and Σ_Aθ_A = 1: a resolution of the identity into projectors. On the many-body side
  N̂_A = ∫_{Ω_A}ψ†ψ = Σ_{pq}S_{pq}(Ω_A)a_p†a_q is the second quantization of the overlap matrix S(Ω_A).
- **(b) Atomic integration**, ω ↦ (∫_{Ω_A}ω)_A, an additive map that is natural in the coefficient space.
- **(c) The cell complex 𝒦(f) and its cochains** (section 5): the Morse–Smale decomposition of M by the ascending manifolds
  of f, the cochain complex C^•(𝒦; 𝒢), and the integration map from forms to cochains. This is an assumption-laden layer.

**Lean for (a) and (b):**

- A partition of unity by idempotent weights is a partition into indicators: at every point exactly one weight is 1, and different weights
  have zero product (`idempotent_iff_indicator`, `partition_idempotents`). A weight strictly between 0 and 1 anywhere is not idempotent
  (`fuzzy_not_idempotent`): fuzzy partitions of unity such as Hirshfeld's are not resolutions of the identity into projectors. This is the
  precise statement of "basins are projectors; fuzzy atoms are not".
- **One construction for every calculation.** For a selector whose basins cover space up to measure zero (S3), the integral over the atom i commutes with every
  continuous linear map L of the values, and Σ_i L(∫_{Ω_i}f) = ∫ L(f) (`atomic_integral_natural`). Grade projections, reversion and
  multiplication by a fixed multivector are such maps, so a linear identity between local multivector fields holds atom by atom. This is what
  "one 𝒢_AIM serves every 𝒢_0" means, and it fails for what is not linear in the coefficients: the integral of a product is not the product of
  integrals. Pair quantities (localization and delocalization indices) need the product cover Ω_A × Ω_B of M × M and the pair density. Mathlib
  gives `CliffordAlgebra` no norm, so the statement is for abstract normed spaces; a norm from the blade basis would make it literal.
- **Operators.** For a matrix M let dΓ(M) = B(M) + ½ tr M, with B the dyadic-to-bivector map of `DyadicClifford` (`numberOp`). Then
  [dΓ(A), dΓ(C)] = dΓ([A,C]) (`numberOp_commutator`); in the Fock representation dΓ(M) annihilates the vacuum, maps the orbital x to Mx
  on one-particle states, and satisfies dΓ(M)(x∧z) = x∧dΓ(M)z + (Mx)∧z, so it is the derivation of the exterior algebra that extends M
  (`fock_numberOp_vacuum`, `fock_numberOp_one_particle`, `fock_numberOp_creation`). The bridge between dyadics and bivectors proved in
  `DyadicClifford` is therefore second quantization. With S_A the overlap matrices of a resolution of the identity, Σ_A dΓ(S_A) = dΓ(1)
  (`numberOp_resolution`), and dΓ(S_A), dΓ(S_B) commute exactly when S_AS_B = S_BS_A (`numberOp_commute_iff`). **A finding:** in a finite orbital
  basis the overlap matrices of three regions need not commute, and then neither do the number operators: three rank-one positive
  matrices u_ku_k^T with Σ_k u_ku_k^T = 1 in a two-orbital space have noncommuting dΓ (`finite_basis_noncommuting`). The exact basin
  indicators commute; the finite-basis operators are compressions of them. So "the number operators of atoms commute" holds for the exact indicators and fails
  for their compressions to a finite basis. **Wolfram:** the same
  noncommutation in the library's three-mode embedding.

- **(d) Atoms are multivectors.** For a multivector density M(x) (F², ψψ̃, the stress F v F, the dipole D = d + Qe_o) the atomic value M_A = ∫_{Ω_A}M is a multivector, and by
  naturality its grade k part is the atomic integral of the grade k part. The "𝒢-exclusive" observables of `CONVENTIONS.md` section 6.4, the Pontryagin chirality and the MTH
  pseudoscalar, are grade 4 parts of atomic multivectors; their local densities are the coefficients 2E·B and ω of this module (`faraday_parts`, `psi8_parts`). A dyadic
  is a grade 2 element of the Witt block (`DyadicClifford`: the image of `bivector`), so it holds no grade 4 part; section 2.2 shows the Maxwell stress is blind to one.

### 2.4 The connective

`CONVENTIONS.md` section 6 writes 𝒢_chem ≅ 𝒢_{4,4,0} ⊗̂ 𝒢_{M_F,M_F,0} ⊗̂ W. **Lean:** for an orthogonal sum of generator blocks the
Clifford algebra is the graded tensor product of the algebras of the blocks (`blockSplit`, an instance of Mathlib's
`CliffordAlgebra.prodEquiv` for the blocks g_0 … g_3 and g_4 … g_7), so ⊞ on generators is ⊠ on algebras. **Finding
(already recorded in `lean/GAPS.md`, proved here), against the reading of `CONVENTIONS.md` section 6.1:** the sectors listed there are not an orthogonal sum. The Witt bivector
w_1∧w^1 = g_1g_4 and the dilation D_vir = g_4g_5 share the generator g_4; they anticommute and their product is nonzero
(`sector_overlap`; **Wolfram:** the same in the library's algebra). So this assignment of generators does not separate 𝒢_0 from 𝒢_AIM, and the
role split of the maintainer is the right reading: a state lives in a module, an operator acts on it, and both are elements of one
algebra. 𝒢_0 ⊞ 𝒢_AIM then means: the calculation, together with the operators and maps of section 2.3 acting on it.

## 3. Statements that would make the unification precise

| # | Statement | Status |
| --- | --- | --- |
| U1 | The library's algebra is Mathlib's Clifford algebra; its product, reversion and coordinates are given by the formulas the library implements | **Lean** (§2.1) |
| U2 | An orthogonal sum of generator blocks is a graded tensor product; the library's sectors are not an orthogonal sum | **Lean** (§2.4) |
| U3 | Maxwell sector: F² splits into the Lagrangian and Pontryagin parts, which rotate under duality while the stress does not | **Lean** (§2.2) |
| U4 | Dirac sector: J⁰ ≥ ρ ≥ \|ψ̄ψ\| and the Fierz identity; J⁰ is positive definite; ψ̄ψ takes both signs (its signature (4,4) is read off the coefficients of `sigma8`) | **Lean** (§2.2) |
| U5 | The pseudoscalar and the spin plane are distinct square roots of −1; only the first is central | **Lean** (§2.2) |
| U6 | Idempotent weights are indicators; fuzzy weights are not projectors | **Lean** (§2.3) |
| U7 | Atomic integration is linear and natural in the coefficient space, additive over atoms | **Lean** (§2.3) |
| U8 | dΓ is second quantization; atomic number operators commute exactly when the compressed overlaps do; they need not in a finite basis | **Lean** (§2.3) |
| U9 | A determinant is a blade; the one-body projector, ρ and J⁰ depend only on the blade up to sign; ρ(x) = ‖e(x) ⌟ Ψ‖² for the evaluation vector e(x) and the blade Ψ | **provable now** (§6, N2) |
| U10 | The population of an atom in a determinant is Tr(P S_A) for the blade's projector P | **provable now** (N3) |
| U11 | The fundamental theorem of geometric calculus on a box, ∫∇M = ∮nM, with the grade split nM = n·M + n∧M; then the balance laws of every region are grade parts of one identity. The pointwise part, ∇∇ρ = −Δρ with no bivector part, and the scalar part ⟨n b⟩₀ = −n·b are **Lean** (`gradGrad_eq`, `scalarPart_svec_mul`) | integral form **provable now** (N1) |
| U12 | The finite cell complex: ∂² = 0, antisymmetric fluxes, additivity as the augmentation, the Euler relation | **provable now** in the abstract (N4), **open** for the Morse–Smale complex of a density |
| U13 | Grade decomposition of B_AB_C: grade 2 is ½B_{[A,C]}, grade 0 is ¼tr(AC) | **Wolfram** for three modes; **provable now** for any number of modes (N5) |
| U14 | The integration map from forms to cochains is a cochain map (Stokes), for the cells of a Morse–Smale selector | **open** |
| U15 | The persistence of the selector's critical points is stable under perturbation of the state | **classical**; **open** to formalize |

How the statements connect to the four steps. Step 1 (the calculation gives the fields): U1, U3, U4, U5, and the field side of U9. Step 2 (the
action gives balance laws for every region): U11 and U14, and the algebraic content of the balance laws in U3 (the stress) and U4 (the
current); the Lean results already in the repository (`Open*`, `BasinInt*`, `DiracStress*`) state them on boxes and on invariant regions. The
action does not choose the regions: `Determination.exists_const_regional_value` and `netFlux_zero_not_unique`. Step 3 (the selector determines
the atoms): `Determination.ae_unique`, `j0_atom_determined` and the surface law in `SurfaceLaw`; U6 and U7 say what changes when the partition
is sharp. Step 4 (AIM is what is computed on them): U6 to U8, U10, U12 to U14.

## 4. Operators rather than vectors, and the maintainer's idea about blades

The maintainer's idea is that products such as A∧B∧C lead straight to ρ or J⁰. The precise form is classical linear algebra, **provable now** with Mathlib's exterior
powers (`LinearMap.BilinForm.exteriorPower` gives the Gram determinant on Λ^N) and not yet formalized (N2): for orthonormal orbitals φ_1 … φ_N the wedge φ_1∧…∧φ_N has norm 1; two
orthonormal frames of the same subspace have wedges that differ by det U = ±1; the subspace is recovered from the blade (v∧Ψ = 0 exactly for v in
the span); the projector P = Σ|φ_i⟩⟨φ_i| is a function of the blade; and ρ(x) = Σ_i φ_i(x)² = ‖e(x) ⌟ Ψ‖², with e(x) the evaluation vector and ⌟ the
contraction. For spinors J⁰(x) = Σ_α ‖e_α(x) ⌟ Ψ‖². That is "ρ from a product" with no sum of coefficients times basis functions: the blade is the Plücker
point of the subspace, and ρ and J⁰ are quadratic functions on the Grassmannian. The regressive product A∨B∨C (meet) has no counterpart in Mathlib; the
statement for it is **open** and no use is claimed.

The operator reading of section 2.3 is the many-body companion: Ψ is a blade in the Fock module, dΓ(S_A) acts on it as a derivation, and the population is
⟨Ψ, dΓ(S_A)Ψ⟩ = Tr(PS_A). The derivation property is proved; the expectation value needs the inner product of Λ^N (**provable now**, N3).

**A caution on delocalization indices.** A natural guess is that the localization and delocalization indices are the grade 4 channel B_{S_A}∧B_{S_B} of
the product of two regional bivectors. **The test of this plan does not support it as stated.** For two bivectors AB = A·B + ½[A,B] + A∧B, and **Wolfram** (three modes) gives the
grade 2 part of B_AB_C as ½B_{[A,C]} and the grade 0 part as ¼tr(AC), a trace over all orbitals, independent of the state. A delocalization index is an expectation in a
state, Tr(P S_A P S_B) for a determinant, and the grade decomposition is state independent. What the grade 4 part carries is the two-body part of the operator
product, whose expectation is a state quantity; the relation is to be derived (N5 and N3), not assumed. Listed as **open**.

## 5. The cohomology question

**What would be meant.** The maintainer's hypothesis: one 𝒢_AIM, perhaps a cohomology, serves every 𝒢_0. HANDOFF Part 11 proposes the Čech complex of the nerve of the basin
cover with total differential D = δ + (−1)^p∇.

**Clarification: the cover must be by closed cells, and the cell complex is the better object.** The open basins of a Morse selector are disjoint, so the Čech nerve of
that open cover has no simplices above dimension 0. The nerve of the closed basins is a simplicial complex that forgets the incidence numbers (two closed basins that meet only
at a point already span an edge); the cell complex of the sets W(p) defined below keeps them. The next definition uses the cell complex.

**Proposed definition (assumption: Morse–Smale).** Let f be a Morse function on M = ℝ³ whose gradient flow is Morse–Smale, whose gradient points inward at infinity (F7), with finitely
many critical points; this is **assumed**, and fails at nuclear cusps (the density is not smooth there), at degenerate critical points and where stable and
unstable manifolds do not meet transversally. For each critical point p let W(p) be the set of points whose ascent ẋ = ∇f tends to p; it is a cell of dimension λ(p), the number of negative Hessian eigenvalues at p: basins for the nuclear maxima (λ=3), interatomic surfaces for the bond points (λ=2), ring lines (λ=1), cage points (λ=0). The cells decompose M. Let 𝒦(f) be this cell complex,
C_•(𝒦) its chain complex with ∂ the boundary of cells, and C^•(𝒦;𝒢) = Hom(C_•, ℝ) ⊗ 𝒢 its 𝒢-valued cochains. Then 𝒢_AIM[f] := (C^•(𝒦;𝒢), δ), together with the integration map
∫: ω ↦ (σ ↦ ∫_σω) from forms of rapid decay to cochains.

**What follows, classically** (cited from memory; verify):

1. (**classical**, Stokes) ∫ is a cochain map: ∫dω = δ∫ω. A flux through an interatomic surface is a 2-cochain; the balance law of an atom, dN_A/dt = −Σ_BF_{AB}, is the 3-cochain statement; F_{AB} = −F_{BA}
   because the surface appears in ∂Ω_A and ∂Ω_B with opposite orientations; Σ_AN_A is conserved because the augmentation ε: C^3 → ℝ (sum over atoms) vanishes on the image of δ. Additivity is ε.
2. (**classical**, Morse theory) The homology of (C_•, ∂) is the locally finite (Borel–Moore) homology of ℝ³, which is ℝ in degree 3 and 0 otherwise. Its Euler characteristic, Σ(−1)^dim of the cells, is −n+b−r+c = −1, that is
   n − b + r − c = 1, the critical-point rule of `CONVENTIONS.md` section 2, Principle 5 (unforced physical honesty). Stated with the sign: the rule is minus the compactly supported Euler characteristic χ_c(ℝ³) = −1, because the cells have dimensions 3, 2, 1, 0.
3. (**classical**) For a bounded atom, a compact manifold with boundary, the atomic property is a class in the relative cohomology H³(Ω_A, ∂Ω_A) ≅ ℝ, one for each atom (unbounded basins need a decay condition in place of compactness). The sum of
   these groups is C³, which is a group of *cochains*, not the cohomology of the complex.
4. Representatives. Adding the divergence of a current K to ℒ changes the regional integral of atom A by the flux of K through ∂Ω_A. Independence of the representative for every atom means
   F_{AB}(K) = 0 on every interatomic surface for every admitted K: the overdetermination of the boundary condition when several currents are admitted, and the zero-flux condition when only ∇ρ is. This
   is the statement the Lean results `exists_const_regional_value` and `pointwise_flux_zero_boundary_peak` already make for constants and for one dimension.

**Answer** (the agent's position, unreviewed, under the assumptions stated above). *Not literally.* The cohomology of the AIM cochain complex is H³ = ℝ, given by the sum over atoms, and H^k = 0 otherwise, for every selector and every state: it is a constant of the topology of space.
All atomic information (populations, energies, fluxes, bond paths, the molecular graph) lives in the cochains and in the cell structure, that is, before cohomology is taken; the class of the population cochain in H³ is the total
electron number and nothing more. What is cohomological about AIM is the structure that passes through the differential: the balance law (Stokes), additivity (the augmentation), the critical-point rule (the Euler characteristic) and the
independence of regional integrals from added divergences (relative exactness). What is state dependent is the cell structure and the incidence numbers, a combinatorial datum that changes at bifurcations of the
molecular graph.

**What a state-dependent cohomology would have to be.** The candidate is the *persistent* homology of the superlevel sets {f ≥ t}: it records, for each critical point, the value of f at which a component is born (nuclei), merges (bond
points), a loop is born and filled (ring and cage points), and it is stable: the bottleneck distance between the diagrams of two functions is at most their sup-norm distance (**classical**, Cohen-Steiner, Edelsbrunner and Harer). Stability would
give a theorem for the project's critical-point search: a critical point whose persistence exceeds twice the error of the density cannot appear or vanish under that error. Persistence theory is absent from Mathlib, so this is
**open** to formalize.

**Open, in order of cost:** (i) the abstract complex in Lean (N4); (ii) Stokes on curved cells with corners, for flows with the stated hypotheses (regularity of basin boundaries and gradient-flow facts, F4 and F5); (iii) nuclear cusps, where the density is not smooth and the cells need a punctured
treatment; (iv) the time-dependent complex for moving surfaces, whose differential would carry the term J⁰v_n; (v) the 𝒢-valued coefficients: the claim that every grade part of an atomic multivector integral is the atomic integral of that
grade part is `atomic_integral_natural`, for a norm on 𝒢 that Mathlib does not supply.

## 6. Provable now, in order

| Id | Statement | Needs | Size |
| --- | --- | --- | --- |
| N1 | Fundamental theorem of geometric calculus on a box, ∫∇M = ∮nM, and with it the closed-surface statement ∮ n∧∇ρ = 0 (the pointwise ∇∇ρ = −Δρ is done) | Mathlib's box divergence theorem; a norm on the coefficient space from the blade basis | M |
| N2 | The blade of an orthonormal frame determines the projector; ρ(x) = ‖e(x) ⌟ Ψ‖² | `LinearMap.BilinForm.exteriorPower`, `contractLeft` | M |
| N3 | ⟨Ψ, dΓ(S)Ψ⟩ = Tr(PS) for a determinant | N2, the derivation property of `fock_numberOp_creation`, Cauchy–Binet or Laplace expansion | M |
| N4 | The finite cell complex: ∂² = 0 implies antisymmetric fluxes and conservation; the Euler characteristic equals the alternating sum of the Betti numbers | Mathlib's homological algebra or plain linear algebra | S |
| N5 | Grade decomposition of the product of two regional bivectors for any number of modes | the blade machinery of `Gchem.lean` for the Witt form | M |
| N6 | `blockSplit` made concrete: the even-odd gradings of the two blocks, and the subalgebra of the spacetime block with its Pauli algebra | Mathlib's `evenOdd` | S |

## 7. Recommendations for the maintainer (none marked)

Candidates for headline statements, best first; the agent has not marked any. Each would need the maintainer's reading of the statement and of the definitions it rests on.

1. **The Dirac positivity chain** (`J0_sq_sub`, `rho_le_J0`, `abs_sigma_le_rho`, `J0_eq_zero_iff`, with `sigma8` and `null_example`): J⁰ ≥ ρ ≥ |ψ̄ψ|, J⁰ positive definite, ψ̄ψ indefinite with signature (4,4), and a null
   current with positive J⁰. It answers a request already on record, is a statement about the algebra alone, and bears on the choice of J⁰ as the selector field (the current-pair plug-in, E6, and the selector postulate, E9). Strength: elementary algebra, short; it is content that a dyadic or
   ψ̄ψ-based treatment does not state. Spine: relativistic Dirac–Maxwell.
2. **The Maxwell duality theorem** (`faraday_sq`, `faraday_parts`, `dualRot_stress`, `dualRot_sq`, `electric_magnetic_stress`, `maxwell_blind_example`, `pontryagin_blind_example`): the Maxwell stress is invariant under the duality rotation while the Lagrangian and Pontryagin
   densities rotate; a purely electric and a purely magnetic field of the same vector have the same stress and opposite Lagrangian. The precise form of "dyadics are blind to grade 4". Spine: multivector.
3. **The library's algebra is Mathlib's Clifford algebra** (`blade_mul`, `blade_reverse`, `bladeBasis`, `coord_mul`): a statement about the specification that every other result rests on. A foundation more than a result; it would be supporting or a
   single headline for the multivector spine.
4. **Idempotent weights are indicators** (`partition_idempotents`, `fuzzy_not_idempotent`) with **the finite-basis noncommutation** (`finite_basis_noncommuting`) and the derivation property (`fock_numberOp_creation`): what separates QTAIM's
   atoms from fuzzy atoms at the operator level, and what compression to a finite basis does to the operators. Spine: AIM operators.
5. **Atomic integration is natural in the coefficient space** (`atomic_integral_natural`): the precise form of "one 𝒢_AIM for every 𝒢_0". Short, and it rests on `Selector.additivity`; supporting rather than headline.
6. **Two distinct square roots of −1** (`I4_ne_Is`) and **the sector overlap** (`sector_overlap`): findings; supporting.

## 8. Order of work

1. The maintainer reads this plan and `lean/QtaimProofs/Gchem.lean` (its docstring and the annotation of each declaration say what is and is not claimed).
2. N4, N2, N3 (population of a determinant from its blade), N1 (geometric calculus on a box), in this order; N5 alongside.
3. The surface law's remaining parts (angle reduction, rigidity, divergence-free flows) are unchanged by this plan; 𝒢 adds the grade statement N1: the scalar part ⟨n∇ρ⟩₀ is the pointwise zero-flux condition and the bivector part n∧∇ρ integrates to zero on every
   closed surface.
4. Only then the cell complex of a density: Stokes on curved cells (U14), with the assumptions of section 5 stated, and persistence (U15).
5. Reconcile with register 2.0: the 2.0 line's `AimLengyelRGA` defines `cl44Form`, `gVec` and `eNull` in `QtaimProofs.Aim` for the same algebra by a different route (the diagonal form without the sign table or the basis). The names do not clash with the namespace `QtaimProofs.Gchem`, but the two should be merged
   into one definition of the algebra when the 2.0 modules are merged.

## 9. What was checked

- **Lean:** `lake build QtaimProofs.Gchem` succeeds; `leanchecker` accepts the module; `#print axioms` of all 132 theorems gives exactly `propext`, `Classical.choice`, `Quot.sound`; the forbidden-word scan of the checker is clean; the report generator of
  `lean/Check.lean`, run on this module with `DyadicClifford` and `Selector` in a scratch copy, finds an annotation, all required fields and valid register entries for each of the 174 declarations of the module (a script that compares the
  annotation file with the source agrees). The full `lake env lean --run Check.lean` was not run: it rewrites the generated files, which are left for the coordinator, and it fetches Mathlib's cache.
- **Wolfram:** `wolfram/checks/GchemCore.wls`, run on 2026-12-11 through `wolfram/run_seat_guarded_wolfram.sh` with Wolfram Language 15.0.1 (the job waited 27 minutes for a free seat; 93 s of computation), printed 43 groups "PASS", no "FAIL", and "ALL PASS".
  They cover: the sign table against independent real 16 × 16 matrices for all 65536 pairs, the generators' signature, reversion for all 256 blades, the Pauli relations and product, the Faraday bivector of `qtaimMaxwellFaradayStress44` and its
  square, the duality rotation (stress invariant, square rotated), the even spinor of `qtaimDiracPolarMTH` (σ, ω, J and the Fierz identity, and the library's own function at 20 random rational spinors), the spin plane, the sector overlap,
  spatial vectors (scalar part, anticommutator, unit invertibility, ∇∇ρ for a symmetric Hessian), and, for three modes, the regional-bivector commutator, the noncommutation of the tight-frame example and the grade structure of B_AB_C
  (grades 0, 2, 4 only; grade 2 is ½B_{[A,C]}; grade 0 is ¼tr(AC); the grade 4 part has 15 nonzero blades). Not covered by Wolfram: `pontryagin_blind_example` (the duality formulas it uses are covered), `blockSplit`, the Fock-representation
  theorems, the partition and naturality theorems, and the calculus of `gradGrad_eq` beyond its algebraic core.
- **Also run, scratch only:** a Python re-implementation of the sign formula of `qtaim_ga44_blade_sign` reproduced σ, ω, J⁰, J, F², the duality identities, the Pauli product, `Is` and the sector overlap at random rational points.
- **Not checked:** anything about the C code or about floating-point arithmetic; the classical statements of sections 4 and 5; the physical reading of any statement.
