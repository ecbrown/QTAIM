# Headline proposal, 2026-12-04

For the maintainer. Written by an AI agent from the headline sheet, the independent review
(`reviews/lean-headlines-2026-12-04.md`, here review 1), the maintainer's choices, and the wording review of this proposal
(`reviews/lean-headline-proposal-2026-12-04.md`, review 2), whose replacements are applied. **Only
`Open.dirac_charge_balance_box` is approved** (by the maintainer, recorded in `approvals.json` by the main session). Every
other entry is proposed and may not be cited as proved. Review 2 is a review of words; no state `reviewed` is recorded.

The plain words, assumptions and limits below are copied by program from `annotations.txt`, where the fourteen are now
headlines 1 to 14; `HEADLINES.md` carries the same words, the definitions and the hashes, and is what to approve from.
Titles and register tags are outside the hash. The fifteen statements numbered before are now supporting.

## The list

| No. | Headline | Was (sheet) |
|---|---|---|
| 1 | Dirac: charge balance in a box (`Open.dirac_charge_balance_box`) **approved** | 8 |
| 2 | Dirac: the regional action identity, any measurable region (`Action.regional_action_derivative_of_vanishing`) | 3 |
| 3 | Dirac: the same identity as a flux through a spacetime box (`Action.regional_action_identity_box_on_box`) | 4 |
| 4 | Dirac: covariance fixes the divergence of a one-derivative current up to one number, and not the current (`Lorentz.covariant_divergence_and_free_component`) | 1 with 2 |
| 5 | Schroedinger open atom: where the net-flux condition comes from (`OpenAtom.variation_eq_current_add_net_flux`) | 5 |
| 6 | Virial balance of a region with zero net flux (`OpenAtom.schroedinger_virial_net_flux`) | 15 |
| 7 | A zero integrated Lagrangian does not imply zero flux at the ends (`OpenAtom.Line.net_flux_does_not_select`) | 6 |
| 8 | K - G with complex orbitals and a vector potential (`Core.ckineticK_sub_ckineticG`) | 12 |
| 9 | When the basins of maxima cover almost all of space (the covering part of S3) (`Basins.ae_basin_max_of_morse`) | 10 |
| 10 | A positive, decaying, twice continuously differentiable density for which no countable family of point basins covers almost every point (`Basins.shell_not_covered`) | 11 |
| 11 | The critical-point count n - b + r - c = 1 for a C3 function with inward gradient (`Topo.poincare_hopf_molecule`) | 13 |
| 12 | A checked certificate gives all critical points (`Certify.Certificate.sound`) | 14 |
| 13 | One rounded H2 model density, end to end (`Densities.H2.positive_inward_census_partition`) | new, in the place of 9 |
| 14 | A partition of space into J0 basins of labelled points, under stated conditions (`Basins.j0_partition`) | new |

Fourteen entries; `STANDARD.md` asks for 10 to 15. `Lorentz.same_divergence_different_normal_component` (sheet 2) is
folded in, `DiracStress.total_force_box` (sheet 7) is demoted, `Select.zero_flux_limit_moving` (sheet 9) is replaced, so no
headline concerns the large-c limit of the J0 selector.

In the findings, **library** means proved in the library; **review 1** and **review 2** mean proved only in that review's
scratch files; **argued** not checked by Lean; **open** not settled.

### 1. Dirac: charge balance in a box

`QtaimProofs.Open.dirac_charge_balance_box`. State: **approved** (maintainer). Hash `3d3fc49ec2e499ddbeb8653cadac5eb386806eace6b5eeee719547efd5d2924f`.

**Plain words.** For a once continuously differentiable Dirac field obeying the equation in a box at time t, the integral of psi^dagger psi over the box changes at minus the outward flux of c psi^dagger alpha psi.

**Assumes.** Hermitian alpha_k and beta; real potentials; psi once continuously differentiable on spacetime; the Dirac equation in the box at that time; a rectangular box at rest.

**Does not show.** Curved or moving regions; point nuclei; existence of solutions.

**Register.** Own line: F1, F3. Ledger, with inherited entries: B2, C1, F1, F3.

**Weakest assumptions.** Hermiticity of beta and of alpha each necessary (review 1). The equation on the box needed (argued). psi C1 near the box would suffice (argued).

```lean
QtaimProofs.Open.dirac_charge_balance_box.{u_1} {n : ℕ} {s : Type u_1} [Fintype s] [DecidableEq s] (c : ℝ)
  (α : Fin (n + 1) → Matrix s s ℂ) (β : Matrix s s ℂ) (hα : ∀ (k : Fin (n + 1)), (α k).conjTranspose = α k)
  (hβ : β.conjTranspose = β) (A : Fin (n + 1) → ℝ × (Fin (n + 1) → ℝ) → ℝ) (φ : ℝ × (Fin (n + 1) → ℝ) → ℝ)
  (ψ : ℝ × (Fin (n + 1) → ℝ) → s → ℂ) (hψ : ContDiff ℝ 1 ψ) (a b : Fin (n + 1) → ℝ) (hab : a ≤ b) (t : ℝ)
  (heq : ∀ x ∈ Set.Icc a b, QtaimProofs.Open.DiracAt c α β A φ ψ (t, x)) :
  HasDerivAt (fun τ => ∫ (x : Fin (n + 1) → ℝ) in Set.Icc a b, QtaimProofs.Open.density ψ (τ, x))
    (-QtaimProofs.Open.boxFlux a b fun k x => QtaimProofs.Open.current c α ψ k (t, x)) t
```

Definitions it rests on: `Open.DiracAt`, `Open.boxFlux`, `Open.current`, `Open.density`, `Open.dt`, `Open.dx`.

### 2. Dirac: the regional action identity, any measurable region

`QtaimProofs.Action.regional_action_derivative_of_vanishing`. State: **proposed**. Hash `2ea85d295693c0f4ac38d9f5f34fa6fd61b2b5c229471cd3431d24e701e3b55b`.

**Plain words.** Let psi and eta be once continuously differentiable, the potentials continuous, and the symmetrised first-order Lagrangian of psi zero on a compact set K. Let Omega_e be measurable subsets of K whose symmetric difference with Omega_0 has volume tending to zero. Then the derivative at e = 0 of the integral over Omega_e of the Lagrangian of psi + e eta is the integral over Omega_0 of its part linear in eta; the motion of the region contributes no term. The dimension is any finite number and gamma0, gamma^mu any constant matrices; psi is not assumed to solve any equation.

**Assumes.** Natural units; psi and eta once continuously differentiable; continuous potential; the Lagrangian of psi zero on a compact set containing all regions; regions measurable and continuous in measure.

**Does not show.** That psi solves any equation; a surface (flux) form (see regional_action_identity_box_on_box, boxes only); nonlinear variations; that any family of atomic regions is continuous in measure; Maxwell-field wall terms.

**Register.** Own line: B4, F1, F3. Ledger, with inherited entries: B4, C1, F1, F3. C1 is inherited from the definition `diracBar`, not assumed. Departure: any dimension and any matrices.

**Weakest assumptions.** Vanishing Lagrangian of psi and continuity in measure each necessary (review 1). Compactness replaceable by domination, null measurability, regularity only near K (argued).

```lean
QtaimProofs.Action.regional_action_derivative_of_vanishing.{u_1, u_2} {d : Type u_1} {s : Type u_2} [Fintype d]
  [Fintype s] [DecidableEq d] (γ0 : Matrix s s ℂ) (γ : d → Matrix s s ℂ) (A : d → (d → ℝ) → ℝ) (q m : ℝ)
  (F1_A : ∀ (ν : d), Continuous (A ν)) (ψ η : (d → ℝ) → s → ℂ) (F1_psi : ContDiff ℝ 1 ψ) (F1_eta : ContDiff ℝ 1 η)
  (K : Set (d → ℝ)) (hK : IsCompact K) (Ω : ℝ → Set (d → ℝ)) (meas : ∀ (ε : ℝ), MeasurableSet (Ω ε))
  (sub : ∀ (ε : ℝ), Ω ε ⊆ K)
  (cont : Filter.Tendsto (fun ε => MeasureTheory.volume (symmDiff (Ω ε) (Ω 0))) (nhds 0) (nhds 0))
  (onshell : ∀ x ∈ K, QtaimProofs.Action.lag γ0 γ A q m ψ x = 0) :
  HasDerivAt (fun ε => ∫ (x : d → ℝ) in Ω ε, QtaimProofs.Action.lag γ0 γ A q m (QtaimProofs.Action.varied ψ η ε) x)
    (∫ (x : d → ℝ) in Ω 0, QtaimProofs.Action.linearised γ0 γ A q m ψ η x) 0
```

Definitions it rests on: `Action.crossL`, `Action.lag`, `Action.linearised`, `Action.varied`, `diracBar`, `diracLagrangian`, `spinorPartial`.

### 3. Dirac: the same identity as a flux through a spacetime box

`QtaimProofs.Action.regional_action_identity_box_on_box`. State: **proposed**. Hash `3e613f6e2e387e6cd67e04e2834641b6b25c4ace9377097ef96c44ecaffabe8a`.

**Plain words.** In any finite number n+1 of spacetime coordinates, let (gamma^mu)^dagger gamma0 = gamma0 gamma^mu, the potentials be continuous, q and m real, and psi, eta once continuously differentiable. Let the symmetrised first-order Lagrangian of psi be zero on a compact set K, and let Omega_e be measurable subsets of K whose symmetric difference with Omega_0 has volume tending to zero. If Omega_0 is a coordinate box in spacetime and psi solves the Dirac equation on that box, then the derivative at e = 0 of the integral over Omega_e of the Lagrangian of psi + e eta is the flux of (i/2)(psi-bar gamma^mu eta - eta-bar gamma^mu psi) through all faces of that spacetime box, the two faces at constant time included.

**Assumes.** Natural units; the adjoint relation of the matrices; real potential, charge and mass; psi and eta once continuously differentiable; continuous potential; the Lagrangian of psi zero on a compact set containing all regions; the Dirac equation on the box at 0 only; regions measurable and continuous in measure; the region at 0 a box [a,b] with a <= b in every coordinate; any finite number of spacetime coordinates and any matrices with the adjoint relation (no Clifford relation).

**Does not show.** Curved regions or atomic basins; that this flux vanishes anywhere; any condition distinguishing one region from another; Maxwell field dynamics; Schwinger's principle itself.

**Register.** Ledger, with inherited entries: B4, C1, F1, F3. Departure: any dimension and matrices with the adjoint relation.

**Weakest assumptions.** This is not the weakest form: the Lagrangian need vanish only on K outside the box, since on the box that follows from the Dirac equation (proved, review 2, `box_identity_off_box`). Continuity in measure necessary for the volume form (review 1), for the flux form argued. Adjoint relation: counterexample open. Other Gauss regions: open. a <= b needed (argued). Vacuity corner: with gamma0 = 0 both sides vanish (argued); a moving non-degenerate instance of the identity exists (review 1, `h4_instance`).

The original `Action.regional_action_identity_box` is unchanged and its annotation holds its earlier words; the first review's replacement for it is in that review.

```lean
QtaimProofs.Action.regional_action_identity_box_on_box.{u_1} {s : Type u_1} [Fintype s] {n : ℕ} (γ0 : Matrix s s ℂ)
  (γ : Fin (n + 1) → Matrix s s ℂ) (A : Fin (n + 1) → (Fin (n + 1) → ℝ) → ℝ) (q m : ℝ)
  (C1_adj : ∀ (μ : Fin (n + 1)), (γ μ).conjTranspose * γ0 = γ0 * γ μ) (F1_A : ∀ (ν : Fin (n + 1)), Continuous (A ν))
  (ψ η : (Fin (n + 1) → ℝ) → s → ℂ) (F1_psi : ContDiff ℝ 1 ψ) (F1_eta : ContDiff ℝ 1 η) (K : Set (Fin (n + 1) → ℝ))
  (hK : IsCompact K) (Ω : ℝ → Set (Fin (n + 1) → ℝ)) (meas : ∀ (ε : ℝ), MeasurableSet (Ω ε)) (sub : ∀ (ε : ℝ), Ω ε ⊆ K)
  (cont : Filter.Tendsto (fun ε => MeasureTheory.volume (symmDiff (Ω ε) (Ω 0))) (nhds 0) (nhds 0))
  (a b : Fin (n + 1) → ℝ) (hab : a ≤ b) (box : Ω 0 = Set.Icc a b)
  (onshell : ∀ x ∈ K, QtaimProofs.Action.lag γ0 γ A q m ψ x = 0)
  (dir : ∀ x ∈ Set.Icc a b, QtaimProofs.diracOp γ (fun ν => A ν x) q m (ψ x) (QtaimProofs.spinorPartial ψ x) = 0) :
  HasDerivAt
    (fun ε => ∫ (x : Fin (n + 1) → ℝ) in Ω ε, QtaimProofs.Action.lag γ0 γ A q m (QtaimProofs.Action.varied ψ η ε) x)
    (QtaimProofs.Action.flux a b (QtaimProofs.Action.boundaryCurrent γ0 γ ψ η)) 0
```

Definitions it rests on: `Action.boundaryCurrent`, `Action.crossL`, `Action.flux`, `Action.lag`, `Action.varied`, `diracBar`, `diracLagrangian`, `diracOp`, `spinorPartial`.

### 4. Dirac: covariance fixes the divergence of a one-derivative current up to one number, and not the current

`QtaimProofs.Lorentz.covariant_divergence_and_free_component`. State: **proposed**. Hash `162797a4f10e80a3fabb45b51eb6f7724d32e4d784ae651ee75ccbe870a8cf52`.

**Plain words.** In the standard representation, with g = diag(1,-1,-1,-1), psi-bar = psi^dagger gamma0 and D = d + i q A, let Q^mu = psi-bar M^mu psi + sum_nu [psi-bar N^{mu nu} D_nu psi + (D_nu psi)-bar gamma0 N^{mu nu dagger} gamma0 psi] with constant matrices M, N that obey the infinitesimal Lorentz vector and tensor rules and are parity even (gamma0 M^mu gamma0 = g^{mu mu} M^mu, and the same rule on both indices of N). Then there is a real number lambda, depending on the matrices and not on the potential, charge, mass or solution, such that for every potential, charge and mass, and every twice continuously differentiable solution of the Dirac equation with them on an open set, sum_mu d_mu Q^mu = lambda box(psi-bar psi) there, where box = sum g^{mu nu} d_mu d_nu. The divergence does not fix the current: with M = 0 and no potential, N^{mu nu} = g^{mu nu} 1 and N^{mu nu} = g^{mu nu} 1 + sigma^{mu nu}, with sigma^{mu nu} = (i/2)(gamma^mu gamma^nu - gamma^nu gamma^mu), are both of this kind, give equal divergences at every point for every twice continuously differentiable field, solution or not, and on the explicit field exp(-imt)(-2z, x+iy, 0, 0) at (t,x,y,z) = (0,1,0,0) the y component of the first current vanishes while that of the second does not.

**Assumes.** Standard representation; infinitesimal covariance; parity even; constant coefficients; at most one gauge-covariant derivative; twice continuously differentiable fields. No reality condition on M.

**Does not show.** The value of lambda (it may be zero); any statement about a surface or a flux; that the explicit field solves the free Dirac equation (supporting, witness_solves); a surface on which either current has zero flux everywhere; that finite Lorentz covariance implies the infinitesimal rules; representation independence; currents with two or more derivatives; that this class is physically right.

**Register.** Ledger, with inherited entries: A1, C1, F1. Departure: C1 generalised to any charge q; the explicit field is free.

**Weakest assumptions.** Reality of M superfluous: dropped, now in the library. Both parity conditions necessary (review 1). Vector and tensor rules, a weaker smoothness class: open. Dirac equation needed in the first part (argued) and not used for the equal divergences (library).

**What is folded.** The second part is the textbook freedom of a current up to a term whose divergence vanishes identically (here the difference is sum_nu d_nu(psi-bar sigma^{mu nu} psi)). `Lorentz.covariant_divergence_on_shell` and `Lorentz.same_divergence_different_normal_component` are unchanged.

```lean
QtaimProofs.Lorentz.covariant_divergence_and_free_component :
  (∀ (M : Fin 4 → Matrix (Fin 4) (Fin 4) ℂ) (N : Fin 4 → Fin 4 → Matrix (Fin 4) (Fin 4) ℂ),
      QtaimProofs.Lorentz.IsVector M →
        QtaimProofs.Lorentz.ParityEvenVector M →
          QtaimProofs.Lorentz.IsTensor N →
            QtaimProofs.Lorentz.ParityEvenTensor N →
              ∃ lam,
                ∀ (A : Fin 4 → (Fin 4 → ℝ) → ℝ) (q m : ℝ) (ψ : (Fin 4 → ℝ) → Fin 4 → ℂ) (U : Set (Fin 4 → ℝ)),
                  IsOpen U →
                    ContDiffOn ℝ 2 ψ U →
                      (∀ y ∈ U,
                          QtaimProofs.diracOp QtaimProofs.Lorentz.gam (fun ν => A ν y) q m (ψ y)
                              (QtaimProofs.spinorPartial ψ y) =
                            0) →
                        ∀ x ∈ U,
                          ∑ μ,
                              QtaimProofs.Gordon.cpartial
                                (QtaimProofs.Lorentz.current (QtaimProofs.Lorentz.gam 0) M N A q ψ μ) x μ =
                            ↑lam *
                              ∑ μ,
                                ∑ ν,
                                  QtaimProofs.Lorentz.metric μ ν *
                                    QtaimProofs.Gordon.cpartial
                                      (fun y =>
                                        QtaimProofs.Gordon.cpartial
                                          (QtaimProofs.Gordon.bil (QtaimProofs.Lorentz.gam 0) 1 ψ) y ν)
                                      x μ) ∧
    (∀ (ψ : (Fin 4 → ℝ) → Fin 4 → ℂ),
        ContDiff ℝ 2 ψ →
          ∀ (x : Fin 4 → ℝ),
            ∑ μ,
                QtaimProofs.Gordon.cpartial
                  (QtaimProofs.Lorentz.current (QtaimProofs.Lorentz.gam 0) 0 (QtaimProofs.Lorentz.form 1 0 0 0)
                    (fun x x_1 => 0) 0 ψ μ)
                  x μ =
              ∑ μ,
                QtaimProofs.Gordon.cpartial
                  (QtaimProofs.Lorentz.current (QtaimProofs.Lorentz.gam 0) 0 (QtaimProofs.Lorentz.form 1 0 1 0)
                    (fun x x_1 => 0) 0 ψ μ)
                  x μ) ∧
      (QtaimProofs.Lorentz.IsTensor (QtaimProofs.Lorentz.form 1 0 0 0) ∧
          QtaimProofs.Lorentz.ParityEvenTensor (QtaimProofs.Lorentz.form 1 0 0 0)) ∧
        (QtaimProofs.Lorentz.IsTensor (QtaimProofs.Lorentz.form 1 0 1 0) ∧
            QtaimProofs.Lorentz.ParityEvenTensor (QtaimProofs.Lorentz.form 1 0 1 0)) ∧
          ∀ (m : ℝ),
            QtaimProofs.Lorentz.current (QtaimProofs.Lorentz.gam 0) 0 (QtaimProofs.Lorentz.form 1 0 0 0)
                  (fun x x_1 => 0) 0 (QtaimProofs.Lorentz.witness m) 2 ![0, 1, 0, 0] =
                0 ∧
              QtaimProofs.Lorentz.current (QtaimProofs.Lorentz.gam 0) 0 (QtaimProofs.Lorentz.form 1 0 1 0)
                  (fun x x_1 => 0) 0 (QtaimProofs.Lorentz.witness m) 2 ![0, 1, 0, 0] ≠
                0
```

Definitions it rests on: `Gordon.bil`, `Gordon.cpartial`, `Gordon.sig`, `Lorentz.IsTensor`, `Lorentz.IsVector`, `Lorentz.ParityEvenTensor`, `Lorentz.ParityEvenVector`, `Lorentz.covD`, `Lorentz.current`, `Lorentz.form`, `Lorentz.gam`, `Lorentz.gam5`, `Lorentz.metric`, `Lorentz.spin`, `Lorentz.witness`, `diracBar`, `diracOp`, `spinorPartial`.

### 5. Schroedinger open atom: where the net-flux condition comes from

`QtaimProofs.OpenAtom.variation_eq_current_add_net_flux`. State: **proposed**. Hash `06a05a844bf493b8c172174cf085ca3d6a5ba1712880fc4e8ce091b2903233ff`.

**Plain words.** Let W be once, u, v and the trial variation (alpha, beta) three times, and a family Theta of maps of a box twice continuously differentiable. Suppose psi = u + iv satisfies -(1/2) lap psi + W psi = 0 (W the potential minus a fixed energy) at the unvaried image points. Let G_s be the integral over the box, weighted by the signed Jacobian determinant of Theta_s, of (1/2)|grad psi_s|^2 + W|psi_s|^2 (this is not the kinetic energy density G), and N_s the same weighted integral of the Laplacian of |psi_s|^2. Then N is differentiable at s = 0 and the derivative of G there is the pulled-back flux through the faces of (1/2)(alpha grad u - u grad alpha + beta grad v - v grad beta) plus N'/4.

**Assumes.** W C1, u, v, alpha, beta C3, family of regions C2, box a <= b, stationary equation at the points of the unvaried region.

**Does not show.** That a principle should demand the current form (B5 is a choice); that pointwise zero flux is forced; that any family of regions satisfies N' = 0 for every variation; basins; point nuclei; many particles; that G_s is the integral over the image set (needs injective maps with non-negative Jacobian); normalisation.

**Register.** Own line: B4, B5, C6, E1, F1, F3. Ledger, with inherited entries: B4, B5, C6, E1, F1, F3, F4. Of E1 only the representative is used, not the zero-flux atom. F4 is not assumed.

**Weakest assumptions.** Stationary equation at the unvaried points necessary (review 1). a <= b needed (argued). Weaker smoothness classes: open.

```lean
QtaimProofs.OpenAtom.variation_eq_current_add_net_flux {n : ℕ} {W u v α β : QtaimProofs.OpenAtom.Vec n → ℝ}
  (hW : ContDiff ℝ 1 W) (hu : ContDiff ℝ 3 u) (hv : ContDiff ℝ 3 v) (hα : ContDiff ℝ 3 α) (hβ : ContDiff ℝ 3 β)
  {Θ : ℝ × QtaimProofs.OpenAtom.Vec n → QtaimProofs.OpenAtom.Vec n} (hΘ : ContDiff ℝ 2 Θ)
  (a b : QtaimProofs.OpenAtom.Vec n) (hab : a ≤ b)
  (heq : ∀ ξ ∈ Set.Icc a b, QtaimProofs.OpenAtom.StatAt W u v (Θ (0, ξ))) :
  ∃ N',
    HasDerivAt (QtaimProofs.OpenAtom.Nval u v α β Θ a b) N' 0 ∧
      HasDerivAt (QtaimProofs.OpenAtom.Gval W u v α β Θ a b)
        (QtaimProofs.Open.boxFlux a b
            (QtaimProofs.OpenAtom.pullFlux (QtaimProofs.OpenAtom.slc Θ 0)
              (QtaimProofs.OpenAtom.halfCur u v α β ∘ QtaimProofs.OpenAtom.slc Θ 0)) +
          1 / 4 * N')
        0
```

Definitions it rests on: `Open.boxFlux`, `OpenAtom.Gval`, `OpenAtom.Nval`, `OpenAtom.StatAt`, `OpenAtom.Vec`, `OpenAtom.cols`, `OpenAtom.detCols`, `OpenAtom.gDens`, `OpenAtom.halfCur`, `OpenAtom.jac`, `OpenAtom.pullFlux`, `OpenAtom.rhoS`, `OpenAtom.slc`, `lap`, `partialD`.

### 6. Virial balance of a region with zero net flux

`QtaimProofs.OpenAtom.schroedinger_virial_net_flux`. State: **proposed**. Hash `87a247004ac22d9d953863faefb1b700cbc25df2b02befa85434cb49b923d8a5`.

**Plain words.** Let psi be a three times continuously differentiable solution on all of space of -(1/2) lap psi + V psi = E psi, with E real and V once continuously differentiable, Phi a twice continuously differentiable map of space and [a,b] a box. If the pulled-back flux of grad rho, rho = |psi|^2, summed over all faces of the box vanishes, then the integral over the box, weighted by the signed Jacobian determinant of Phi, of (2G - rho x.grad V) at Phi, where G = (1/2)|grad psi|^2, equals minus the pulled-back flux of the vector sum_k x_k sigma_kl, where sigma_kl = (1/4) d_k d_l rho - Re(conj(d_k psi) d_l psi). The weighted integral is the integral over the image set when Phi is injective with non-negative determinant, and need not be otherwise.

**Assumes.** psi C3 and V C1 on all of space; real E; stationary equation everywhere; map C2; box a <= b; zero net pulled-back flux of grad rho.

**Does not show.** 2T = -V (the surface virial remains); that zero flux is needed on each face (it is not); independence of the coordinate origin, from which x is measured; that any such region exists for a given state; many electrons; basins; point nuclei.

**Register.** Own line: C6, E1, E4, E5, F1, F3. Ledger, with inherited entries: B4, B5, C6, E1, E4, E5, F1, F3, F4. E5: sigma_kl is a chosen stress tensor. B4, B5 and F4 are not assumed. The flux condition is weaker than the atom of E1.

**Weakest assumptions.** Zero flux on each face is not needed: net zero suffices (this theorem), and it is strictly wider: psi = sin x, V = 0, E = 1/2 on [pi/4, 5pi/4] has zero net flux and nonzero face flux (proved, review 2, `virial_net_instance`). Some flux condition is needed: on [0, pi/4] the conclusion is false (proved, review 2, `virial_needs_flux`). Regularity near the image only (argued); Phi C2, complex E: open. a <= b (argued). A constant map satisfies everything and gives 0 = 0.

```lean
QtaimProofs.OpenAtom.schroedinger_virial_net_flux {n : ℕ} {V : QtaimProofs.OpenAtom.Vec n → ℝ}
  {ψ : QtaimProofs.OpenAtom.Vec n → ℂ} (E : ℝ) (hψ : ContDiff ℝ 3 ψ) (hV : ContDiff ℝ 1 V)
  (heq : ∀ (y : QtaimProofs.Core.Pt n), QtaimProofs.Core.ham V ψ y = ↑E * ψ y)
  {Φ : QtaimProofs.OpenAtom.Vec n → QtaimProofs.OpenAtom.Vec n} (hΦ : ContDiff ℝ 2 Φ) (a b : QtaimProofs.OpenAtom.Vec n)
  (hab : a ≤ b)
  (net :
    QtaimProofs.Open.boxFlux a b
        (QtaimProofs.OpenAtom.pullFlux Φ ((QtaimProofs.OpenAtom.gradVec fun y => Complex.normSq (ψ y)) ∘ Φ)) =
      0) :
  ∫ (ξ : QtaimProofs.OpenAtom.Vec n) in Set.Icc a b,
      QtaimProofs.OpenAtom.jac Φ ξ * QtaimProofs.OpenAtom.virialSource V ψ (Φ ξ) =
    -QtaimProofs.Open.boxFlux a b (QtaimProofs.OpenAtom.pullFlux Φ (QtaimProofs.OpenAtom.surfaceVirialField ψ ∘ Φ))
```

Definitions it rests on: `Core.Pt`, `Core.gradKinetic`, `Core.ham`, `Core.pd`, `Core.stress`, `Core.virialFlux`, `Open.boxFlux`, `OpenAtom.Vec`, `OpenAtom.cols`, `OpenAtom.detCols`, `OpenAtom.gradVec`, `OpenAtom.jac`, `OpenAtom.pullFlux`, `OpenAtom.surfaceVirialField`, `OpenAtom.virialSource`, `partialD`.

### 7. A zero integrated Lagrangian does not imply zero flux at the ends

`QtaimProofs.OpenAtom.Line.net_flux_does_not_select`. State: **proposed**. Hash `6c116210fb68066262289dcc4330d2c25fbadc6fa79c4c908be30aeb7791d878`.

**Plain words.** For the free solution sin x exp(-i t/2) in one dimension, every interval of length pi has zero integrated Lagrangian at every time, while the interval starting at pi/4 has density derivative 1 at both ends, so zero net flux through the two ends together does not imply zero flux at each end.

**Assumes.** The explicit free wave on the line.

**Does not show.** Anything about molecules, three dimensions or normalisable states. It concerns the value of the net flux, not the variational condition of variation_eq_current_add_net_flux.

**Register.** Own line: B4, B5, C6, E1, F1, F3. Ledger, with inherited entries: B4, B5, C6, E1, F1, F3. Of E1 only the representative is used.

**Weakest assumptions.** A closed example; no hypotheses.

```lean
QtaimProofs.OpenAtom.Line.net_flux_does_not_select :
  (∀ (p : ℝ × ℝ),
      QtaimProofs.OpenAtom.Line.SchrAt (fun x => 0) QtaimProofs.OpenAtom.Line.waveU QtaimProofs.OpenAtom.Line.waveV p) ∧
    (∀ (c t : ℝ),
        ∫ (x : ℝ) in c..c + Real.pi,
            QtaimProofs.OpenAtom.Line.lagDens (fun x => 0) QtaimProofs.OpenAtom.Line.waveU
              QtaimProofs.OpenAtom.Line.waveV (t, x) =
          0) ∧
      ∀ (t : ℝ),
        QtaimProofs.OpenAtom.Line.dX
              (QtaimProofs.OpenAtom.Line.rho QtaimProofs.OpenAtom.Line.waveU QtaimProofs.OpenAtom.Line.waveV)
              (t, Real.pi / 4) =
            1 ∧
          QtaimProofs.OpenAtom.Line.dX
              (QtaimProofs.OpenAtom.Line.rho QtaimProofs.OpenAtom.Line.waveU QtaimProofs.OpenAtom.Line.waveV)
              (t, Real.pi / 4 + Real.pi) =
            1
```

Definitions it rests on: `OpenAtom.Line.SchrAt`, `OpenAtom.Line.dT`, `OpenAtom.Line.dX`, `OpenAtom.Line.lagDens`, `OpenAtom.Line.rho`, `OpenAtom.Line.waveU`, `OpenAtom.Line.waveV`.

### 8. K - G with complex orbitals and a vector potential

`QtaimProofs.Core.ckineticK_sub_ckineticG`. State: **proposed**. Hash `3930b109e453d4064074c648e45edd15966281c551d0929f4b1370f44a38ff5b`.

**Plain words.** For finitely many complex orbitals psi_a with real occupations n_a in a real vector potential, set pi = -i grad + A/c, rho = sum n_a |psi_a|^2, G = (1/2) sum n_a |pi psi_a|^2 and K = (1/2) sum n_a Re(conj psi_a pi^2 psi_a). At a point where the orbitals are twice continuously differentiable and A differentiable, K - G = -(1/4) laplacian rho.

**Assumes.** Finitely many complex orbitals, real occupations, real vector potential, pi = -i grad + A/c, Cartesian Laplacian on n+1 coordinates; orbitals twice continuously differentiable and A differentiable at the point.

**Does not show.** Any wave equation, spinors or spin-magnetic terms, any integral over an atom; not shown to reduce to the real-orbital statement. c = 0 is allowed only because Lean sets x/0 = 0.

**Register.** Own line: C1, E4, F1. Ledger, with inherited entries: C1, E4, F1.

**Weakest assumptions.** Differentiability of A necessary (review 1); along axis k only: argued. Merely twice differentiable orbitals: open.

```lean
QtaimProofs.Core.ckineticK_sub_ckineticG.{u_1} {n : ℕ} {ι : Type u_1} [Fintype ι] (c : ℝ)
  (A : Fin (n + 1) → QtaimProofs.Core.Pt n → ℝ) (occ : ι → ℝ) (ψ : ι → QtaimProofs.Core.Pt n → ℂ)
  (x : QtaimProofs.Core.Pt n) (hψ : ∀ (a : ι), ContDiffAt ℝ 2 (ψ a) x)
  (hA : ∀ (k : Fin (n + 1)), DifferentiableAt ℝ (A k) x) :
  QtaimProofs.Core.ckineticK c A occ ψ x - QtaimProofs.Core.ckineticG c A occ ψ x =
    -(1 / 4) * QtaimProofs.lap (QtaimProofs.Core.cdensity occ ψ) x
```

Definitions it rests on: `Core.Pt`, `Core.cdensity`, `Core.ckineticG`, `Core.ckineticK`, `Core.kinMom`, `Core.kinMomSq`, `Core.pd`, `lap`, `partialD`.

### 9. When the basins of maxima cover almost all of space (the covering part of S3)

`QtaimProofs.Basins.ae_basin_max_of_morse`. State: **proposed**. Hash `f632b8b3a86cb4c31da061cf53a19717d72c2f9c5fba4386a9e426a96ab2713e`.

**Plain words.** Let rho on R^n be twice continuously differentiable, positive almost everywhere, tending to zero at infinity, with every critical point of positive density nondegenerate. Then almost every point lies in the basin, under the gradient flow, of a critical point whose Hessian is negative definite.

**Assumes.** rho C2, positive almost everywhere, vanishing at infinity, Morse where positive.

**Does not show.** Measurability and disjointness of basins; that any molecular density meets the hypotheses; finitely many maxima; basin boundaries or zero flux; point nuclei.

**Register.** Own line: F1, F6, S3. Ledger, with inherited entries: F1, F6, S3.

**Weakest assumptions.** Countably many critical points suffice, with 'a peak' for 'negative definite' (library, `Basins.ae_basin_peak`); without countability false (`Basins.shell_not_covered`). Positivity and decay each necessary (review 1). C1 with Lipschitz gradient: open.

```lean
QtaimProofs.Basins.ae_basin_max_of_morse {n : ℕ} {ρ : (Fin n → ℝ) → ℝ} (h : ContDiff ℝ 2 ρ)
  (pos : ∀ᵐ (x : Fin n → ℝ), 0 < ρ x) (dec : Filter.Tendsto ρ (Filter.cocompact (Fin n → ℝ)) (nhds 0))
  (m : QtaimProofs.Basins.Morse ρ) :
  ∀ᵐ (x : Fin n → ℝ),
    ∃ p,
      QtaimProofs.Basins.gradient ρ p = 0 ∧
        (∀ (v : Fin n → ℝ), v ≠ 0 → v ⬝ᵥ (QtaimProofs.Basins.hessian ρ p).mulVec v < 0) ∧
          x ∈ QtaimProofs.Basins.basin (QtaimProofs.Basins.gradient ρ) p
```

Definitions it rests on: `Basins.Morse`, `Basins.Traj`, `Basins.basin`, `Basins.criticalSet`, `Basins.gradient`, `Basins.hessian`.

### 10. A positive, decaying, twice continuously differentiable density for which no countable family of point basins covers almost every point

`QtaimProofs.Basins.shell_not_covered`. State: **proposed**. Hash `d2bc0b09e0a85d84c9ca69f2ad26fe475d35be9ce1cb918690706b4a78263002`.

**Plain words.** For the density exp(-(r^2-1)^2) in space, no countable family of points has gradient-flow basins that cover almost every point.

**Assumes.** The density defined as shellDensity.

**Does not show.** That this density comes from any equation; anything about uncountable families or other densities; that a sphere of maxima taken as one attractor fails to have a covering basin. Smoothness and decay are the separate theorems contDiff_shellDensity and shell_decay.

**Register.** Own line: F1, S3. Ledger, with inherited entries: F1, S3.

**Weakest assumptions.** Countability necessary (argued).

```lean
QtaimProofs.Basins.shell_not_covered.{u_1} {I : Type u_1} [Countable I] (a : I → QtaimProofs.Select.Space) :
  ¬∀ᵐ (x : QtaimProofs.Select.Space),
      ∃ i, x ∈ QtaimProofs.Basins.basin (QtaimProofs.Basins.gradient QtaimProofs.Basins.shellDensity) (a i)
```

Definitions it rests on: `Basins.Traj`, `Basins.basin`, `Basins.gradient`, `Basins.shellDensity`, `Basins.shellQ`, `Select.Space`.

### 11. The critical-point count n - b + r - c = 1 for a C3 function with inward gradient

`QtaimProofs.Topo.poincare_hopf_molecule`. State: **proposed**. Hash `91e90e61db73d41489e732a9052132c5d6f16f16d91569004f52ee0e2f2e8c93`.

**Plain words.** For a three times continuously differentiable function on three-space whose gradient points inward outside some ball and whose critical points are exactly a finite set of nondegenerate points, n - b + r - c = 1, counting points with 3, 2, 1 and 0 negative Hessian eigenvalues.

**Assumes.** Conditional. C3 on all of space (excludes nuclear cusps); gradient inward at infinity; every critical point in the list; every Hessian nonsingular.

**Does not show.** No molecule, density or nucleus is in the statement; cusps are excluded; degenerate points; that any computed list is complete (Topo.relation_does_not_prove_completeness, supporting, shows the relation cannot certify it); basins.

**Register.** Own line: F1, F6, F7. Ledger, with inherited entries: F1, F6, F7.

**Weakest assumptions.** Nondegeneracy and inward gradient necessary (review 1); completeness of the list necessary (argued). Finiteness follows (library). C2: open.

```lean
QtaimProofs.Topo.poincare_hopf_molecule {ρ : QtaimProofs.Topo.Pt 2 → ℝ} (hρ : ContDiff ℝ 3 ρ)
  (hin : QtaimProofs.Topo.InwardAtInfinity (QtaimProofs.Topo.grad ρ)) (S : Finset (QtaimProofs.Topo.Pt 2))
  (hS : ∀ (x : QtaimProofs.Topo.Pt 2), QtaimProofs.Topo.grad ρ x = 0 ↔ x ∈ S)
  (hnd : ∀ z ∈ S, (QtaimProofs.Topo.hess ρ z).det ≠ 0) :
  ↑(QtaimProofs.Topo.countType ρ S 3) - ↑(QtaimProofs.Topo.countType ρ S 2) + ↑(QtaimProofs.Topo.countType ρ S 1) -
      ↑(QtaimProofs.Topo.countType ρ S 0) =
    1
```

Definitions it rests on: `Topo.InwardAtInfinity`, `Topo.Pt`, `Topo.countType`, `Topo.grad`, `Topo.hess`, `Topo.jac`, `Topo.negIndex`, `Topo.sq`, `numNeg`.

### 12. A checked certificate gives all critical points

`QtaimProofs.Certify.Certificate.sound`. State: **proposed**. Hash `d1959d66b1cd363d900c1b0e72bec6b9781f87be3a5997967dfb4ba4a47731e8`.

**Plain words.** For a model given as a sum of spherical Gaussians with positive rational weights and exponents and rational centres, if the Lean checker accepts a certificate, then the critical points of the model on all of space are exactly one in each isolating box, as many as there are boxes, each with invertible Hessian and the numbers of positive and negative eigenvalues the checker reads.

**Assumes.** A Gaussian sum with positive rational weights and exponents and rational centres, and a certificate accepted by the checker.

**Does not show.** Anything about densities from basis sets, about the C library's certified flag, or that a certificate exists.

**Register.** Own line: F1, G3. Ledger, with inherited entries: F1, F6, G2, G3. F6 is concluded, not assumed; it and G2 stay in the ledger because the certificate definitions carry them.

**Weakest assumptions.** The one hypothesis is acceptance, which includes at least one Gaussian, positive weights and exponents, centres inside the domain box and disjoint isolating boxes. Dropping positivity, or existence of a certificate for every Morse model: open.

```lean
QtaimProofs.Certify.Certificate.sound {m n : ℕ} (G : QtaimProofs.Certify.GModel m n)
  (c : QtaimProofs.Certify.Certificate n) (h : QtaimProofs.Certify.Certificate.check G c = true) :
  {x | fderiv ℝ G.f x = 0}.ncard = c.ks.length ∧
    (∀ (x : Fin n → ℝ), fderiv ℝ G.f x = 0 → ∃ K ∈ c.ks, x ∈ K.B.set) ∧
      ∀ K ∈ c.ks,
        ∃ x ∈ K.B.set,
          fderiv ℝ G.f x = 0 ∧
            (∀ z ∈ K.B.set, fderiv ℝ G.f z = 0 → z = x) ∧
              HasFDerivAt G.grad (QtaimProofs.Certify.jac (G.hess x)) x ∧
                (G.hess x).det ≠ 0 ∧
                  ∃ (hH : (G.hess x).IsHermitian),
                    QtaimProofs.numPos hH = QtaimProofs.Certify.KCert.pos G K ∧
                      QtaimProofs.numNeg hH = QtaimProofs.Certify.KCert.neg G K
```

Definitions it rests on (55; full list in `ledger.json`): `Certify.Certificate`, `Certify.Certificate.check`, `Certify.GModel`, `Certify.GModel.grad`, `Certify.GModel.hess`, and the interval, Krawczyk and tree checks they call, `numNeg`, `numPos`.

### 13. One rounded H2 model density, end to end

`QtaimProofs.Densities.H2.positive_inward_census_partition`. State: **proposed**. Hash `cee6633b7d519b567ea9c4197e8ace714a4f94d2cea702326cc91f9c1baeabd0`.

**Plain words.** The density of the rounded rational RHF/STO-3G model of H2 at 1.4 bohr is positive everywhere; outside some ball about the origin its gradient has negative radial component; it has exactly 3 critical points on all of space, 2 with three negative Hessian eigenvalues and 1 with two; and the gradient-flow basins of the two maxima are Borel sets, disjoint, and cover almost every point.

**Assumes.** Only the stated rounded rational model. The calculation behind it used clamped point nuclei (departs from C4/C5); nuclei do not enter the statement. A nonrelativistic density (departs from the C1 and E2 defaults).

**Does not show.** The exact molecule or the exact Hartree-Fock solution; how far the rounded model is from either; that the two maxima are at the nuclear positions of the calculation (they are not at the Gaussian centres (0,0,+-0.7): by the supporting theorems Densities.H2.topology and Densities.H2.types_read they lie in boxes with 0.587167 <= |z| <= 0.647167); that the three critical points are nondegenerate (also in Densities.H2.topology, not in this statement); that a basin has positive volume; bond paths, interatomic surfaces, zero flux or atomic integrals; anything about the C library.

**Register.** Own line: C6, E1, E3, F1, G1, G3, S3. Ledger, with inherited entries: C6, E1, E3, F1, F6, G1, G3, S3. F6 is not assumed (inherited from the topology definitions); F7 is concluded; E1 is listed although no zero-flux surface occurs. Departures: C1, E2, C4/C5.

**Weakest assumptions.** No hypotheses: a closed statement about one rounded model; review 2 agrees. The gradient does not vanish at the Gaussian centres (0,0,+-0.7) (proved, review 2; also read off the boxes of `Densities.H2.topology` and `Densities.H2.types_read`), so with atoms labelled by those positions both basins would be empty (argued). F7 cannot be assumed for every finite-Gaussian density (`Densities.planes_not_inward`) and F6 fails for some (`Densities.shell_uncountable`).

Companions, supporting: `Densities.H2.census` and `Densities.H2.topology` (the latter also states nondegeneracy). A reader should not take the two maxima for the nuclei or the third point for a certified bond critical point.

```lean
QtaimProofs.Densities.H2.positive_inward_census_partition :
  (∀ (x : Fin 3 → ℝ), 0 < QtaimProofs.Densities.H2.model.toReal.rho x) ∧
    QtaimProofs.Topo.InwardAtInfinity (QtaimProofs.Topo.grad QtaimProofs.Densities.H2.model.toReal.rho) ∧
      ∃ S,
        (∀ (x : Fin 3 → ℝ), fderiv ℝ QtaimProofs.Densities.H2.model.toReal.rho x = 0 ↔ x ∈ S) ∧
          S.card = 3 ∧
            QtaimProofs.Topo.countType QtaimProofs.Densities.H2.model.toReal.rho S 3 = 2 ∧
              QtaimProofs.Topo.countType QtaimProofs.Densities.H2.model.toReal.rho S 2 = 1 ∧
                QtaimProofs.Topo.countType QtaimProofs.Densities.H2.model.toReal.rho S 1 = 0 ∧
                  QtaimProofs.Topo.countType QtaimProofs.Densities.H2.model.toReal.rho S 0 = 0 ∧
                    QtaimProofs.Basins.BasinPartition
                      (QtaimProofs.Basins.gradient QtaimProofs.Densities.H2.model.toReal.rho) fun p => ↑p
```

Definitions it rests on: `Basins.BasinPartition`, `Basins.Traj`, `Basins.basin`, `Basins.gradient`, `Certify.rv`, `Densities.H2.model`, `Densities.Orbitals`, `Densities.Orbitals.orb`, `Densities.Orbitals.rho`, `Densities.Prim`, `Densities.Prim.value`, `Densities.QOrbitals`, `Densities.QOrbitals.toReal`, `Densities.QPrim`, `Densities.QPrim.toReal`, `Densities.fac`, `Topo.InwardAtInfinity`, `Topo.Pt`, `Topo.countType`, `Topo.grad`, `Topo.hess`, `Topo.jac`, `Topo.negIndex`, `Topo.sq`, `numNeg`.

### 14. A partition of space into J0 basins of labelled points, under stated conditions

`QtaimProofs.Basins.j0_partition`. State: **proposed**. Hash `9489fda1872cc62fc638a471e2d7bdda84e09aaf59167851ab76b0fa0b2bcbef`.

**Plain words.** Take two twice continuously differentiable two-component fields on three-space (called large and small), finitely many distinct labelled points (called nuclear positions; nothing ties them to the fields), and J0 the sum of the squared moduli of the fields. Suppose J0 is positive almost everywhere, tends to zero at infinity, has countably many critical points where it is positive, and every peak of J0, meaning a critical point of positive density at which no direction has positive second derivative (every local maximum there, and possibly degenerate points that are not maxima), is one of the labelled points. Then the basins of the labelled points under the gradient flow of J0 are measurable, overlap only in sets of measure zero, and cover almost every point. A labelled point need not carry an atom: its basin may be empty.

**Assumes.** J0 of two twice continuously differentiable two-component fields; distinct labelled points; J0 positive almost everywhere, vanishing at infinity, with countably many critical points where positive; every peak among the labels. Departs from the E2 default: atoms are labelled by given points, which must include every peak, not by the maxima of J0.

**Does not show.** That the fields solve any equation, Dirac or other; that any molecular state meets the hypotheses; that a labelled point is a maximum or has a nonempty basin (a point where grad J0 is not zero has an empty one, supporting theorem j0_basin_empty_of_not_critical); that any computed density has its maxima at nuclear positions; that a basin has positive volume; surfaces or zero flux; point nuclei; anything about large c.

**Register.** Own line: B2, C1, E2, F1. Ledger, with inherited entries: B2, C1, C4, E2, F1, S1, S2, S3, S4, S5, S6. S3 is concluded; C4 and S1 to S6 are inherited from the selector structure. Departure: E2.

**Weakest assumptions.**

From review 2.

| Hypothesis | Finding |
|---|---|
| Morse | not needed (library, `Basins.basinPartition_of_peaks`) |
| every peak labelled | cannot be dropped: Gaussian state, no label, all else holds, no partition (proved, review 2). Not necessary state by state: for J0 = exp(-(x^2+z^2-y^4+y^6)) the origin is a peak but no maximum, its basin lies in a plane, and the two other peaks alone partition space (proved, review 2). Labelling the peaks with non-null basin should suffice (argued) |
| distinct labels | cannot be dropped: two labels on one maximum (proved, review 2) |
| countably many critical points | not settled |
| positive almost everywhere | cannot be dropped: zero fields (library, `zero_not_partition`) |
| decay | cannot be dropped: J0 = exp(x_0), no label (proved, review 2) |
| C2 | built into `DiracState`; not settled |

Met by `Basins.ball_partition` and `Basins.two_partition`. A label need not carry an atom (proved, review 2). If no departure from E2 is wanted, `Basins.basinPartition_of_peaks`, without the word nuclear, is the better headline.

```lean
QtaimProofs.Basins.j0_partition {m : ℕ} (s : QtaimProofs.Select.DiracState m)
  (pos : ∀ᵐ (x : QtaimProofs.Select.Space), 0 < QtaimProofs.Select.j0 s x)
  (dec : Filter.Tendsto (QtaimProofs.Select.j0 s) (Filter.cocompact QtaimProofs.Select.Space) (nhds 0))
  (count : (QtaimProofs.Basins.criticalSet (QtaimProofs.Select.j0 s)).Countable) (inj : Function.Injective s.nuclei)
  (all : QtaimProofs.Basins.peaks (QtaimProofs.Select.j0 s) ⊆ Set.range s.nuclei) :
  (QtaimProofs.Select.j0Selector m).Partition s
```

Definitions it rests on: `Basins.criticalSet`, `Basins.gradient`, `Basins.hessian`, `Basins.peaks`, `Select.DiracState`, `Select.LargeComponentLimit`, `Select.Selector`, `Select.Selector.Partition`, `Select.Selector.basin`, `Select.Space`, `Select.Two`, `Select.basinOf`, `Select.gaugeState`, `Select.grad`, `Select.j0`, `Select.j0Selector`, `Select.phase`, `Select.shiftState`, `Select.sqDensity`, `partialD`.

## Demoted: total force balance on a box (sheet 7)

`QtaimProofs.DiracStress.total_force_box` stays in the library, supporting. Its words say that its Maxwell hypothesis
restricts nothing: the external sources are free functions (`DiracStress.coupled_with_free_sources`). E5 is among its
register entries; it departs from C2 and C3.

### Maxwell with content: what was added

New theorems in `QtaimProofs/HeadlineMaxwell.lean`; the original is unchanged. Words as in `annotations.txt`.

**`DiracStress.external_source_continuity`.** Let c be not zero and alpha_k, beta Hermitian. At a spacetime point let psi satisfy the Dirac equation in the potentials A, phi, let psi and the external charge rho_x and current J_x be differentiable there and the fields E and B of the potentials twice continuously differentiable there, and let Maxwell's equations, with sources -psi^dagger psi + rho_x and -c psi^dagger alpha psi + J_x, hold near it. Then d rho_x/dt + div J_x = 0 at that point: external data violating this there admit no solution of this regularity. **Assumes:** One c-number Dirac field (departs from C2) and the classical Maxwell field; the hypotheses in the words. **Does not show:** That data satisfying continuity admit a solution; anything about nuclei or about integrated charge. **Register (ledger, inherited entries included):** A3, B2, C1, D1, E4, E6, F1, F3.

```lean
QtaimProofs.DiracStress.external_source_continuity.{u_1} {s : Type u_1} [Fintype s] [DecidableEq s] (c : ℝ)
  (A3_c : c ≠ 0) (α : Fin 3 → Matrix s s ℂ) (β : Matrix s s ℂ) (C1_herm : ∀ (k : Fin 3), (α k).conjTranspose = α k)
  (C1_herm_beta : β.conjTranspose = β) (A : Fin 3 → QtaimProofs.Maxwell.ST → ℝ) (φ : QtaimProofs.Maxwell.ST → ℝ)
  (ψ : QtaimProofs.Maxwell.ST → s → ℂ) (ρx : QtaimProofs.Maxwell.ST → ℝ) (Jx : QtaimProofs.Maxwell.VF)
  (p : QtaimProofs.Maxwell.ST) (F1_psi : DifferentiableAt ℝ ψ p)
  (F1_E : ∀ (k : Fin 3), ContDiffAt ℝ 2 (QtaimProofs.DiracStress.elec c A φ k) p)
  (F1_B : ∀ (k : Fin 3), ContDiffAt ℝ 2 (QtaimProofs.DiracStress.mag A k) p) (F1_rho : DifferentiableAt ℝ ρx p)
  (F1_J : ∀ (k : Fin 3), DifferentiableAt ℝ (Jx k) p) (C1_dirac : QtaimProofs.Open.DiracAt c α β A φ ψ p)
  (D1_maxwell : ∀ᶠ (q : QtaimProofs.Maxwell.ST) in nhds p, QtaimProofs.DiracStress.CoupledAt c α A φ ψ ρx Jx q) :
  QtaimProofs.Open.dt ρx p + QtaimProofs.Maxwell.dvg Jx p = 0
```

**`DiracStress.total_force_box_static_charge`.** Let c be not zero, alpha and beta Hermitian and obeying the Dirac multiplication table, psi, A and phi twice continuously differentiable, [a,b] a box in three-space and t a time. Suppose the Dirac equation holds near every point of the box at time t, and Maxwell's equations hold at those points with the electron and an external charge rho_n, a function of position given in advance, and no external current. Then at t each component of the total momentum in the box (symmetrised matter tensor plus field) has time derivative equal to minus the integral of rho_n E_i over the box minus the flux through its faces of (symmetrised matter flux minus Maxwell stress). **Assumes:** As in the words; a <= b. Departs from the C2 default (one c-number spinor, its own field acts on it) and the C3 default. **Does not show:** A new identity (it is total_force_box with these sources); existence of a solution for a given nucleus; self-consistency for a finite nuclear distribution; gauge independence; atoms. **Register (ledger, inherited entries included):** A3, B2, C1, C5, D1, E4, E5, E6, F1, F3.

```lean
QtaimProofs.DiracStress.total_force_box_static_charge.{u_1} {s : Type u_1} [Fintype s] [DecidableEq s] (c : ℝ)
  (α : Fin 3 → Matrix s s ℂ) (β : Matrix s s ℂ) (A : Fin 3 → QtaimProofs.Maxwell.ST → ℝ)
  (φ : QtaimProofs.Maxwell.ST → ℝ) (ψ : QtaimProofs.Maxwell.ST → s → ℂ) (ρn : (Fin 3 → ℝ) → ℝ) (A3_c : c ≠ 0)
  (C1_herm : ∀ (k : Fin 3), (α k).conjTranspose = α k) (C1_herm_beta : β.conjTranspose = β) (S : Fin 3 → Matrix s s ℂ)
  (C1_matrices : QtaimProofs.Squared.DiracMatrices α β S) (F1_psi : ContDiff ℝ 2 ψ)
  (F1_A : ∀ (k : Fin 3), ContDiff ℝ 2 (A k)) (F1_phi : ContDiff ℝ 2 φ) (a b : Fin 3 → ℝ) (hab : a ≤ b) (t : ℝ)
  (C1_dirac : ∀ x ∈ Set.Icc a b, ∀ᶠ (q : ℝ × (Fin (2 + 1) → ℝ)) in nhds (t, x), QtaimProofs.Open.DiracAt c α β A φ ψ q)
  (D1_maxwell :
    ∀ x ∈ Set.Icc a b, QtaimProofs.DiracStress.CoupledAt c α A φ ψ (fun q => ρn q.2) (fun x x_1 => 0) (t, x))
  (i : Fin 3) :
  HasDerivAt (fun τ => ∫ (x : Fin 3 → ℝ) in Set.Icc a b, QtaimProofs.DiracStress.totMom c α A φ ψ i (τ, x))
    ((∫ (x : Fin 3 → ℝ) in Set.Icc a b, -(ρn x * QtaimProofs.DiracStress.elec c A φ i (t, x))) -
      QtaimProofs.Open.boxFlux a b fun j x => QtaimProofs.DiracStress.totFlux c α A φ ψ i j (t, x))
    t
```

**`DiracStress.slab_solution`.** In the standard representation with c = 1, let f = exp(-sin 2z / 2)(cos z + sin z)/2 and g = exp(-sin 2z / 2)(cos z - sin z)/2, psi = (f, 0, i g, 0), phi = sin 2z - 1 and A = 0. These twice continuously differentiable fields solve the Dirac equation everywhere and Maxwell's equations everywhere with the external charge exp(-sin 2z)/2 + sin 2z / pi, which is positive everywhere, and no external current; the electron density is positive everywhere, and the integral of that charge times the third component of E over the box [0,1] x [0,1] x [0, pi/8] is negative. **Assumes:** The explicit functions in the definitions; c = 1 in place of the measured value (departs from A3). **Does not show:** A nucleus or a normalisable electron: the functions depend on the third coordinate only, so the densities are not integrable over space (argued, not part of the statement); existence for a charge not read off a spinor chosen first. **Register (ledger, inherited entries included):** A3, B2, C1, C5, D1, E4, E5, E6, F1, F3.

The static-charge balance is no new identity; what changes is that the potentials must satisfy Gauss and Ampere for a
charge fixed beforehand, and continuity of any prescribed sources is forced (data violating it admit no solution of the
stated regularity). The explicit solution is periodic in one coordinate and uniform in the other two (argued), stationary,
and its charge was read off a spinor chosen first. No instance with a finite (integrable) nuclear distribution or a
normalisable electron was found.

**Assessment: not offered as a headline now.** No weakest-assumption findings have been made for these three; they are
owed if any is offered. It would be worth offering with an instance, or an existence theorem, for an integrable nuclear
charge.

## Replaced and reserve

- **Sheet 9** (`Select.zero_flux_limit_moving`) is replaced: an elementary limit of a dot product (the review proves it from
  convergence along the moving points alone). It stays in the library.
- **Reserve for a fifteenth place** (not proposed; not independently reviewed):
  `BasinInt.schwartz_basin_integral_laplacian`, the Laplacian of a Schwartz function integrates to zero over every
  gradient-flow basin (volume identity, no surface). The more general `BasinInt.basin_integral_laplacian` needs its words
  to say that a non-differentiable density has Lean's zero gradient.
- **Pending, not a headline:** the mean-field projector results (local balance of a stationary self-consistent no-pair
  solution on a finite lattice with local interaction, the leak formula and its vanishing cases) in
  `/run/media/ecbrown/ssd4t/ecbrown/lean-work/projector/`. Not merged, not run through `Check.lean`, no annotations; they
  lean on a mean-field solution assumed to exist (register entry H4, approved as an assumption, kind open).

## Questions for the maintainer

1. **F3** (solutions exist) is tagged unevenly: on `Open.dirac_charge_balance_box`, `Action.regional_action_derivative_of_vanishing`, `Action.regional_action_identity_box_on_box`, `OpenAtom.variation_eq_current_add_net_flux`, `OpenAtom.schroedinger_virial_net_flux`, `OpenAtom.Line.net_flux_does_not_select`, and not on `Lorentz.covariant_divergence_and_free_component`,
   while `Action.regional_action_derivative_of_vanishing` assumes no solution. Which convention?
2. **C2** (projector): `Open.dirac_charge_balance_box`, the two `Action` identities and the covariance statement are also
   about one unprojected c-number field. Must each declare the departure?
3. `Basins.j0_partition` departs from the E2 labelling. Keep it, or take `Basins.basinPartition_of_peaks`?
4. The approved `Open.dirac_charge_balance_box` has F3 among its tags and does not mention C2. Nothing about it was
   changed beyond its headline number.
5. **E6 on `Open.dirac_charge_balance_box`**: it is a charge balance of the default Dirac pair, so the tag is warranted.
   It was not added. Add it? (A tag is outside the hash.)
6. **E6 scope.** It is on statements written through the counted Dirac density and current, not on the `ManyBody` force
   statements. The nonrelativistic ones (`Indices*`, `Core*`, `ManyBody.schroedinger_continuity`,
   `ManyBody.schroedinger_marginal_continuity`, `ManyBody.pauliFierz_continuity`, `ManyBody.mode_region_current*`) are not
   tagged: should they declare a departure? `ladder_commutator` and `number_commutator` carry no H6.
7. The hashed "Does not show" of the H2 entry includes a fact outside its statement (the maxima are not at the Gaussian
   centres, read from two supporting theorems), as review 2 gave it. Review 2 offers a version without that positive claim;
   choosing it changes the hash.
8. The fifteen statements numbered before are supporting now. Should any return?

## Tooling change

`report/Report.lean` accepted register IDs with letters A to G and S only. H was added to that list. An ID that is not a
row of a table in `POSTULATES.md` still fails.

## Not covered by review 2

Review 2 saw the proposal before its replacements were applied. Done afterwards by the author: the register lines of the
Maxwell theorems, the E6 and H5 tags on `ManyBody.massless_rate_balance` (review 2 offered tagging or rewording) and E6 on
`ManyBody.no_pair_defect`, the addendum's lines on them, and the arrangement of this file.

## Hashes

| No. | Theorem | State | Hash |
|---|---|---|---|
| 1 | `Open.dirac_charge_balance_box` | approved | `3d3fc49ec2e499ddbeb8653cadac5eb386806eace6b5eeee719547efd5d2924f` |
| 2 | `Action.regional_action_derivative_of_vanishing` | proposed | `2ea85d295693c0f4ac38d9f5f34fa6fd61b2b5c229471cd3431d24e701e3b55b` |
| 3 | `Action.regional_action_identity_box_on_box` | proposed | `3e613f6e2e387e6cd67e04e2834641b6b25c4ace9377097ef96c44ecaffabe8a` |
| 4 | `Lorentz.covariant_divergence_and_free_component` | proposed | `162797a4f10e80a3fabb45b51eb6f7724d32e4d784ae651ee75ccbe870a8cf52` |
| 5 | `OpenAtom.variation_eq_current_add_net_flux` | proposed | `06a05a844bf493b8c172174cf085ca3d6a5ba1712880fc4e8ce091b2903233ff` |
| 6 | `OpenAtom.schroedinger_virial_net_flux` | proposed | `87a247004ac22d9d953863faefb1b700cbc25df2b02befa85434cb49b923d8a5` |
| 7 | `OpenAtom.Line.net_flux_does_not_select` | proposed | `6c116210fb68066262289dcc4330d2c25fbadc6fa79c4c908be30aeb7791d878` |
| 8 | `Core.ckineticK_sub_ckineticG` | proposed | `3930b109e453d4064074c648e45edd15966281c551d0929f4b1370f44a38ff5b` |
| 9 | `Basins.ae_basin_max_of_morse` | proposed | `f632b8b3a86cb4c31da061cf53a19717d72c2f9c5fba4386a9e426a96ab2713e` |
| 10 | `Basins.shell_not_covered` | proposed | `d2bc0b09e0a85d84c9ca69f2ad26fe475d35be9ce1cb918690706b4a78263002` |
| 11 | `Topo.poincare_hopf_molecule` | proposed | `91e90e61db73d41489e732a9052132c5d6f16f16d91569004f52ee0e2f2e8c93` |
| 12 | `Certify.Certificate.sound` | proposed | `d1959d66b1cd363d900c1b0e72bec6b9781f87be3a5997967dfb4ba4a47731e8` |
| 13 | `Densities.H2.positive_inward_census_partition` | proposed | `cee6633b7d519b567ea9c4197e8ace714a4f94d2cea702326cc91f9c1baeabd0` |
| 14 | `Basins.j0_partition` | proposed | `9489fda1872cc62fc638a471e2d7bdda84e09aaf59167851ab76b0fa0b2bcbef` |
