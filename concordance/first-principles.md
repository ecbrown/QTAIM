> **Superseded 2026-12-12 (later) by the page `site/articles/first-principles.html`** (source `site/first-principles/source.txt`, built by `tools/build_first_principles.py`), which has the full derivation, the figures, the Lean quotations and the machine-readable ledger. This file is the first draft and is kept for the record. It predates the correction of K3 to the amplitude channel (page, section 6.3).

# First Principles: from the postulates to ρ, J⁰ and the zero-flux atom

*Legend: ✅ proved in Lean or checked exactly; 🟨 argued, or checked only in part; ❌ fails or is not established; ⬜ recalled from
the literature, not checked locally.*

*Page draft for the website, status **in review** (maintainer, 2026-12-12). Drafted by the recording agent from Gemini's two
derivations (`gemini-selector-zero-flux.md`, `lovelock-dyadic-selector.md`) and the project's Lean. Nothing here has had an
independent review. Each claim carries a tag: **[Lean]** proved in Lean (name given), **[checked]** exact or numeric check,
**[argued]** an argument in the text that is not machine-checked, **[recalled]** a standard result recalled from the literature
and not checked against a local primary text.*

## 1. What the page claims, in one paragraph

Given four postulates (section 2), the field whose gradient decides where an atom ends is the density `ρ = ψ†ψ` (in the
relativistic theory, `J⁰ = ψ†ψ` on a named slice), the boundary condition is `∇ρ · n = 0`, and the choice is forced in one
precise sense: the real local scaling of the amplitude produces the boundary term `ε ∇ρ · n` and nothing else, and every rule
built from one scalar and its gradient is a multiple of that gradient. What the postulates do **not** fix is the choice of the
gradient (rather than Laplacian) representative of the kinetic density; the page says so in section 6.

## 2. The postulates

- **P1 (state).** A complex amplitude `ψ`; observables are sesquilinear in `ψ`.
- **P2 (open subsystem).** A subsystem is a region `Ω`; its action is the bulk action restricted to `Ω`.
- **P3 (variation class).** Admissible variations are local one-body deformations: the *amplitude channel* `δψ = ε ψ`
  (`ε` real) and the *phase channel* `δψ = −(i/ħ) α ψ`, with `ε, α` arbitrary functions of position.
- **P4 (isotropy).** A boundary rule built at each point from one scalar field and its gradient is covariant under all linear
  isometries.
- **P5 (named frame, relativistic only).** The theory names a slice (a unit timelike `u`), as the selector postulate does
  (HANDOFF Part 11, E9).

## 3. The chain

| Step | Statement | Status |
| --- | --- | --- |
| 1 | The derivative of `|ψ|²` along a line is `2 Re(ψ̄ ψ′)`. | ✅ `FirstPrinciples.hasDerivAt_normSq` |
| 2 | Amplitude channel: the boundary integrand `δψ̄ ψ′ + ψ̄′ δψ` is the real number `ε (|ψ|²)′`. | ✅ `FirstPrinciples.scaling_channel` |
| 3 | Phase channel: the same integrand is `−2(α/ħ) Im(ψ̄ ψ′)`, the probability current. | ✅ `FirstPrinciples.phase_channel` |
| 4 | The amplitude-channel term vanishes for every `ε` iff `ρ′ = 0` on the boundary. | ✅ `FirstPrinciples.scaling_flux_vanishes_iff` |
| 5 | The two representatives differ by a divergence: `K − G = −¼ Δρ` (project normalisation). | ✅ `KineticIdentity.kineticK_sub_kineticG`, `kinetic_identity_one_orbital` |
| 6 | The Laplacian representative of the Lagrangian density is zero on every solution; the gradient one is not. | ✅ `OpenAtomLaplacian.lagK_on_solution`; the regional action of the other representative is zero when the flux is zero: ✅ `OpenAtomRegionalAction.regional_action_zero_of_zero_flux` |
| 7 | The first-order Dirac form holds exactly when the added regional integral is stationary: representatives again. | ✅ `DiracBoundary.first_order_form_iff` |
| 8 | A rule from one scalar and its gradient, covariant under all isometries, is a multiple of the gradient; its flux condition is the gradient's where the multiplier is nonzero. | ✅ `SurfaceLaw.covariant_parallel`, `SurfaceLaw.flux_iff_of_parallel`, `SelectorUniqueness.zeroFlux_iff_J0` |
| 9 | A 0-jet vector (no gradient) vanishes; an `O(n)`-equivariant vector of a scalar and the curvature dyadic vanishes. | ✅ `SurfaceLaw.covariant_at_zero`, `SelectorUniqueness.isotropic_vector_eq_zero` |
| 10 | The angle to the gradient is the only freedom left; no continuous angle other than a right angle determines the atom. | ✅ `SurfaceLaw.CovariantCondition.exists_factor_angle`, `SurfaceLawVariable` |
| 11 | Conserved currents cannot partition space (a divergence-free tame flow has no basin of positive volume). | ✅ `SurfaceLaw.volume_basin_eq_zero`, `SurfaceLaw.not_partition_of_stationary_current` |
| 12 | Zero flux is a property of the gradient-flow basin: at a regular boundary patch `∇ρ·n = 0`. | ✅ `BasinInt.Invariant.fderiv_boundary_eq_zero`, `BasinInt.basin_boundary_gradient_flux_zero`, `BasinInt.j0_basin_boundary_flux_zero` |
| 13 | The basins cover almost every point; a region no solution crosses is the basin of its peak. | ✅ `Basins.j0_partition`, `Determination.mem_iff_mem_basin`, `Determination.j0_atom_determined`; with nuclear cusps ✅ `Cusps.atom_partition` |
| 14 | In the nonrelativistic limit zero flux passes to the limit at moving points (convergence assumed). | ✅ `Select.zero_flux_limit_moving` (the convergence is a hypothesis: 🟨) |
| 15 | For real stationary states the phase channel is zero (`J ≡ 0`): the amplitude channel carries the whole condition. | 🟨 time-reversal argument, not in Lean |
| 16 | Dirac: the four-current is conserved; the Gordon decomposition holds pointwise on solutions. | ✅ `DiracCurrent.dirac_current_conserved`, `DiracGordon.gordon_pointwise` |
| 17 | In the first-order Dirac action the amplitude channel leaves no boundary term. | ✅ `SelectorUniqueness.dirac_amplitude_boundary_term_vanishes` |
| 18 | The index sum `n(3,−3) − n(3,−1) + n(3,+1) − n(3,+3) = 1` for a field pointing inward at infinity (molecule), and `0` for a periodic field (crystal). | ✅ `Topo.alternating_count_of_inward`, `Topo.sum_sign_det_of_inward`, `Topo.sum_sign_det_of_periodic`, `Topo.sign_det_eq_neg_one_pow` |
| 19 | The four critical-point classes by the Cayley–Hamilton invariants. | ✅ `SelectorUniqueness.critical_point_attractor_iff`, `critical_point_cage_iff` |
| 20 | The inertia (signature) types of a real symmetric 4×4 Hessian are counted: 15 pairs, 14 proper. | ✅ `SpacetimeSignatureCount.matrixInertia_rankSignature`, `inertiaPair4_card`, `properPair4_card` |
| 21 | The virial trace pins `α = ½` and equals the 3D conformal coupling: `ξ₃ = 1/8`, `ξ₄ = 1/6`, `α = 4ξ₃ = ½`. | ✅ `FirstPrinciples.yamabe_virial_agree`; the stress family and the 4D CCJ identities ✅ checked exactly (`wolfram/checks/lovelock_dyadic_identities.wls`) |

Steps 1 to 4 and 8 to 13 are the substance; steps 5 to 7 are why the representative is a choice. The honest limits of the chain are
steps 14 and 15 and what is **not** a step: ❌ the uniqueness of `ρ` among all scalars (section 5) and ❌ a derivation that the gradient
representative, not the Laplacian one, is the one an action principle must use (section 6).

## 4. What "J⁰" and "ρ" are, and the relation to ∇ρ and ∇J⁰

- Nonrelativistic: `ρ = ψ†ψ` (summed over spin and other particles), flux vector `∇ρ`; Bader's dilation flux is
  `−(ħ²/4m)∇ρ`, a constant multiple, so the zero-flux conditions are the same condition (step 6).
- Relativistic: `J⁰ = ψ†ψ` is the time component of the Dirac four-current on the named slice, `ρ_u = −u·J_D/c ≥ 0`. The
  boundary condition is `n · (h_u · ∇ρ_u) = 0` with `h_u = I + u u` the projector onto the slice. It is the same statement as
  the nonrelativistic one, with the slice named. Gemini's text calls the flux vector `J⁰` in both settings; the project's `J⁰`
  is the density, so this page writes `∇ρ` and `∇ρ_u`.

## 5. Competitors and the marks

The marks a partition field must meet, from the postulates:

- **M1 (variational):** its boundary term is the one an admissible variation class produces.
- **M2 (closure):** the regional kinetic and virial identities hold without a boundary anomaly (`𝒜_T = G(Ω) − K(Ω) = 0`).
- **M3 (positivity):** it is a density, `≥ 0`, so the ascent basins are those of an honest density.
- **M4 (partition):** the basins cover space almost everywhere and are determined by their peaks.
- **M5 (open):** charge may cross the boundary (`J · n ≠ 0` allowed).

| Field | M1 variational | M2 closure | M3 positive | M4 partition | M5 open | Verdict |
| --- | :---: | :---: | :---: | :---: | :---: | --- |
| `ρ = ψ†ψ` (NR); `ρ_u = ψ†ψ` on the slice | ✅ steps 2, 4 | ✅ | ✅ | ✅ step 13 | ✅ | **meets all five** |
| `f(ρ)`, `f′ ≠ 0` | ✅ same condition (step 8) | ✅ | ✅ | ✅ same gradient lines | ✅ | equivalent, not a competitor: the invariant is the gradient foliation of `ρ` |
| `ρ_S = ψ̄ψ` (Lorentz scalar) | ✅ second-order action only | ✅ | ❌ indefinite | 🟨 Hessian inertia types vary (step 20) | ✅ | frame-free but not a density |
| `ρ_prop = √(ρ_S² + ρ_P²)` (Takabayasi–Eckart) | ❌ not shown | ❌ not shown | ✅ | ✅ (basins differ from `ρ_u`'s) | ✅ | **the one open competitor**: frame-free and positive; whether it comes from an action is not established |
| Noether current `J` | 🟨 phase channel only | ❌ not selective | ❌ | ❌ (step 11) | ❌ closed-population tube | not an atom selector |
| ELF | ❌ | ❌ `𝒜_T ≠ 0` | ✅ | ✅ | ✅ | pair-localization domains, not open subsystems |
| MEP `−∇φ_es` | ❌ classical Poisson sector | ❌ | ➖ | ✅ | ❌ electroneutral | screened pseudoatoms |
| Ehrenfest `f_Eh = −∇·σ` | ❌ 2-RDM divergence | ❌ | ➖ | ❌ oblique crossings | ✅ | force-attribution basins |

Reading: among the fields the variation produces (M1), `ρ` (or `ρ_u` on a named slice) is the one that is also positive.
`ρ_S` meets the variational marks without positivity. `ρ_prop` is the open competitor: it is frame-free and positive, and
the claim that it comes from an action is not established here (the dyadic text asserts an "intrinsic `u_J`-projected
hydrodynamic action", unverified). The page should state this as the single open competitor, not hide it.

## 6. What the postulates do not fix

1. **The representative.** `K = G − (ħ²/4m)∇²ρ` (Lean: `kineticK_sub_kineticG`, steps 5 to 7) and `G` have the same global integral (`∮∇ρ·n = 0` at infinity) and the same
   field equations. The condition `∇ρ·n = 0` follows when the action uses `G`. With `K` there is no condition. The dyadic
   text removes `K` by an axiom (no bare second-order jets); that is a choice (concordance 5.1, `lovelock-dyadic-selector.md`
   2.1). The page states it as the one choice, and says why `G` is the natural one: it is positive, `G ≥ 0` pointwise.
2. **The variation class.** P3 is a postulate. The classification table (phase `→ J·n`; amplitude `→ ∇ρ·n`; translation `→`
   stress traction, overdetermined) is what the page proves; "uniqueness of the zero-flux condition" is not claimed.
3. **Pointwise against net flux.** A constant `ε` gives only `∮ ∇ρ·n = 0`; the pointwise condition needs `ε` local.
4. **The frame.** In the relativistic theory the basins depend on `u` (P5). The index sum is frame independent; the count is not.

## 7. Geometric algebra (Hestenes) and what it adds

*[recalled]: Hestenes, Space-Time Algebra (1966) and the Dirac-theory papers; Doran and Lasenby, Geometric Algebra for Physicists.
Not checked against a local primary text. The project's Track II is the same `Cl_{1,3}`.*

In the space-time algebra the Dirac spinor is an even multivector `ψ ∈ Cl⁺_{1,3}`, and the current is `J = ψ γ₀ ψ̃`. The
quantity `ψ ψ̃` has a scalar and a pseudoscalar part, `ψψ̃ = ρ e^{iβ}` (with `i` the pseudoscalar), so:

- `ρ_prop = ρ` is the magnitude, `ρ_S = ρ cos β` and `ρ_P = ρ sin β` (the Takabayasi angle `β`). The Fierz–Pauli–Kofink
  identity `J² = ρ²` is one line, not a table of bilinear identities.
- The rotor `R = (ψψ̃)^{−1/2} ψ` (`ψ = √ρ e^{iβ/2} R`) gives the local frame: `v = R γ₀ R̃` is the unit Eckart velocity
  (`J = ρ v`) and `s = R γ₃ R̃` the spin direction. This is the frame the dyadic text's `u_J` needs.
- The Gordon decomposition and the Belinfante term are grade splits of `∂ψ` rather than separate identities.

What is computable with it that is awkward otherwise, and bears on the claims above:

1. **Whether the `u_J`-slices exist.** Slices orthogonal to `v` exist iff `v ∧ (∇ ∧ v) = 0` (Frobenius). In a molecule with a
   magnetic field or spin–orbit coupling, `J` has a spatial part and `∇ ∧ v ≠ 0`, so the "intrinsic Eckart slice" of the
   dyadic text's Theorem 8.1 does not exist as a hypersurface family. The trivector `v ∧ ∇ ∧ v` (a helicity density of the flow)
   measures the failure. The dyadic text states the slice as integrable without a condition. **[argued]**
2. **A frame-free selector.** `ρ_prop` and `v` are defined without any slice; their gradient flow lives on spacetime. Whether
   zero flux can be stated for `ρ_prop` in that setting (the open competitor of section 5) is a question GA states cleanly: the
   flux of `∇ρ` through a worldtube is `⟨n ∇ρ⟩₀`.
3. **The Takabayasi angle** `β` and its gradient as the carrier of the difference between `ρ_u` and `ρ_prop` basins: where `β`
   is constant the two fields' gradients are parallel up to the frame tilt.

## 8. Reading list of the follow-up (before the page goes up)

Items for review, in order: (a) steps 5 and 11; (b) the relation of `ρ_prop` to an action; (c) the representative `K` against `G`;
(d) the nodal-surface test; (e) the GA claims of section 7 against Hestenes' papers; (f) the page's figure, one basin boundary
with its three boundary terms.
