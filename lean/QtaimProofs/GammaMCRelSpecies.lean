/-
Several species under one real rescaling: the inverse-mass weights, the field `Gamma`, and the boundary term of the
regional kinetic action (loose ends L4 and the multispecies form of the closure condition K3 of the register for
`Gamma_MC^rel`).

Every species carries its own amplitude and its own mass `m t`, and the closure condition is taken under one common
real function `ε` of position, because the region is common to all species. For the component-summed gradient form
`G = (1/2m) Σ_k |π_k ψ|²` of the Pauli reduction (the form of `Core.ckineticG`, with the Zeeman term kept apart, since it
has no derivative of the amplitude), a real rescaling `(1 + t ε) ψ` changes `G` by the exact amount of
`ckineticG_rescale`: the only term in the derivatives of `ε` is `(1/2) (1 + t ε) t ∇ε·∇ρ`. Its integral over a box is a
bulk term plus the face flux of `ε ∇ρ` (`integral_grad_dot_grad_box`). With the weights `1/m t` the face terms of all
species add to `(1/2 m_e)` times the face flux of `ε ∇Γ`, where `Γ = Σ_t (m_e/m t) ρ_t`
(`totalKineticVariation_split`); so the boundary term vanishes for every `ε` when `∇Γ·n = 0` on the faces, and at a
point it vanishes for every value of `ε` exactly when `∇Γ·n = 0` (`common_rescaling_closes_iff`). The algebra of
the weights (`gammaField`, `zeroFluxOnFaces_gamma_iff`, `common_rescaling_closes_iff`) holds for any real fields in place of
`ρ_t`, the Dirac densities `J⁰_t = ψ_t† ψ_t` included (`gammaRel`); the variational statements (`ckineticG_rescale`,
`totalKineticVariation_split`) are for the Pauli (Schroedinger) gradient form with `ρ_t` the density of the orbitals. For
Dirac species the boundary term depends on the representative: that of `L_2` acts on `ψ̄ψ` (`GammaMCRelSecondOrder`), that of the
named slice representative `L_J` on `J⁰` for stationary solutions of the Dirac equation (`GammaMCRelSliceRep`, with conditions).

This is the multispecies form of `FirstPrinciples.scaling_flux_vanishes_iff`, set beside it and not replacing it. The
approved wording of K3 (2026-12-23, after the derivation review: the gradient representative, one common `ε`, a boundary term
identically zero, the attractors of `Γ`) is not in the register `POSTULATES.md`, so these statements are pending against it.
The gradient form is used here; the Laplacian form `K = G - (1/4) Δρ` has instead the boundary term `-(1/2) ρ ∂_n ε`, with
no `ε ∂_n ρ` term (`integral_laplacianVariation` in `GammaMCRelKinetic`), which no positive density makes vanish for every `ε`
(`laplacian_form_not_closed` in `GammaMCRelClosure`). The converse of the closure statement above, that the boundary term of a
box vanishes for every `C¹` function `ε` only if `∇Γ·n = 0` on every face, is `totalKineticVariation_closed_iff` of
`GammaMCRelClosure`.
Not shown here: a curved boundary (boxes only); anything about the other representative `|σ·π ψ|²`, whose extra amplitude term
`W` and phase-channel spin curl `GammaMCRelPauliBoundary` treats.
-/
import QtaimProofs.CoreComplexKinetic
import QtaimProofs.FirstPrinciples
import QtaimProofs.OpenAtomBoxImage
import QtaimProofs.GammaMCRelDirac

open Complex ComplexConjugate MeasureTheory Set Finset
open QtaimProofs.Core

namespace QtaimProofs.GammaMCRel

/-! ### The field `Γ` and the weights -/

section Weights

variable {S : Type*} [Fintype S]

/-- The mass-weighted field `Γ = Σ_t (m_e/m_t) ρ_t` of species densities `ρ t`, for a reference mass `me` and masses
`m t`. The densities may be any real fields: number densities `ρ_t` or Dirac densities `J⁰_t`. -/
noncomputable def gammaField {X : Type*} (me : ℝ) (m : S → ℝ) (ρ : S → X → ℝ) : X → ℝ :=
  fun x => ∑ t, (me / m t) * ρ t x

/-- `Γ` is nonnegative when the densities are, the masses are positive and the reference mass is not negative. -/
theorem gammaField_nonneg {X : Type*} (me : ℝ) (m : S → ℝ) (ρ : S → X → ℝ) (hme : 0 ≤ me) (hm : ∀ t, 0 < m t)
    (hρ : ∀ t x, 0 ≤ ρ t x) (x : X) : 0 ≤ gammaField me m ρ x :=
  Finset.sum_nonneg fun t _ => mul_nonneg (div_nonneg hme (hm t).le) (hρ t x)

/-- A species of the reference mass, such as a positron, enters with weight one: its number density is added as it is. -/
theorem gammaField_weight_one {me : ℝ} {mt : ℝ} (hme : me ≠ 0) (h : mt = me) : me / mt = 1 := by
  rw [h, div_self hme]

/-- **Inverse-mass weights and `Γ` give the same zero.** For numbers `d t` (normal derivatives of the species
densities at a boundary point) the sum with weights `1/m t` is zero exactly when the sum with weights `m_e/m t` is. -/
theorem invMass_sum_eq_zero_iff (me : ℝ) (m : S → ℝ) (hme : me ≠ 0) (d : S → ℝ) :
    (∑ t, (1 / m t) * d t = 0) ↔ (∑ t, (me / m t) * d t = 0) := by
  have e : ∑ t, (me / m t) * d t = me * ∑ t, (1 / m t) * d t := by
    rw [Finset.mul_sum]
    refine Finset.sum_congr rfl fun t _ => ?_
    rw [div_eq_mul_one_div me (m t)]
    ring
  rw [e]
  exact ⟨fun h => by rw [h, mul_zero], fun h => (mul_eq_zero.1 h).resolve_left hme⟩

/-- The boundary integrand of a common real rescaling, summed over species with the weights `1/(2 m t)`, is `ε/(2 m_e)`
times the `Γ` sum. -/
theorem common_rescaling_integrand (me : ℝ) (m : S → ℝ) (hme : me ≠ 0) (ε : ℝ) (d : S → ℝ) :
    ∑ t, ε * ((1 / (2 * m t)) * d t) = (ε / (2 * me)) * ∑ t, (me / m t) * d t := by
  rw [Finset.mul_sum]
  refine Finset.sum_congr rfl fun t _ => ?_
  by_cases ht : m t = 0
  · simp [ht]
  · field_simp

/-- **The multispecies closure condition at a boundary point.** The boundary integrand of a common real rescaling,
`ε Σ_t (1/(2 m t)) ∂ₙρ_t`, vanishes for every value of `ε` exactly when `Σ_t (m_e/m t) ∂ₙρ_t = ∂ₙΓ = 0`. This is the
multispecies form of `FirstPrinciples.scaling_flux_vanishes_iff`. -/
theorem common_rescaling_closes_iff (me : ℝ) (m : S → ℝ) (hme : me ≠ 0) (d : S → ℝ) :
    (∀ ε : ℝ, ∑ t, ε * ((1 / (2 * m t)) * d t) = 0) ↔ ∑ t, (me / m t) * d t = 0 := by
  constructor
  · intro h
    have h1 := h 1
    rw [common_rescaling_integrand me m hme] at h1
    have h2 : (1 / (2 * me)) ≠ 0 := by positivity
    exact (mul_eq_zero.1 h1).resolve_left h2
  · intro h ε
    rw [common_rescaling_integrand me m hme, h, mul_zero]

/-- The pointwise scaling channel for several species: for the amplitude values `z t` and derivative values `w t`, the
sum over species with weights `κ t` of the boundary integrands `δψ̄ ψ' + ψ̄' δψ` of `δψ = ε ψ` is `ε` times the weighted
sum of the derivatives of the densities. (`FirstPrinciples.scaling_channel` for one species.) -/
theorem scaling_channel_species (κ : S → ℝ) (ε : ℝ) (z w : S → ℂ) :
    ∑ t, (κ t : ℂ) * (starRingEnd ℂ ((ε : ℂ) * z t) * w t + starRingEnd ℂ (w t) * ((ε : ℂ) * z t))
      = ((ε * ∑ t, κ t * (2 * (starRingEnd ℂ (z t) * w t).re) : ℝ) : ℂ) := by
  have h : ∀ t, (κ t : ℂ) * (starRingEnd ℂ ((ε : ℂ) * z t) * w t + starRingEnd ℂ (w t) * ((ε : ℂ) * z t))
      = ((ε * (κ t * (2 * (starRingEnd ℂ (z t) * w t).re)) : ℝ) : ℂ) := by
    intro t
    rw [FirstPrinciples.scaling_channel ε (z t) (w t)]
    push_cast
    ring
  rw [Finset.sum_congr rfl fun t _ => h t, ← Complex.ofReal_sum, ← Finset.mul_sum]

end Weights

/-! ### The gradient form under a real rescaling -/

section Rescaling

variable {n : ℕ} {ι : Type*} [Fintype ι]

/-- The kinetic momentum of a real multiple: `π_k (g ψ) = g π_k ψ - i (∂_k g) ψ`. -/
theorem kinMom_real_mul (c : ℝ) (A : Fin (n + 1) → Pt n → ℝ) (k : Fin (n + 1)) (ψ : Pt n → ℂ) (g : Pt n → ℝ)
    (x : Pt n) (hg : DifferentiableAt ℝ g x) (hψ : DifferentiableAt ℝ ψ x) :
    kinMom c A k (fun y => ((g y : ℝ) : ℂ) * ψ y) x
      = ((g x : ℝ) : ℂ) * kinMom c A k ψ x - I * ((pd k g x : ℝ) : ℂ) * ψ x := by
  unfold kinMom
  rw [pd_mul (differentiableAt_ofReal' hg) hψ, pd_ofReal hg]
  ring

/-- **The cross term of the gradient form under a real multiple is the gradient of the density.** The one term of
`|π_k (g ψ)|²` that contains the derivative of `g` and is linear in it is `g ∂_k g ∂_k |ψ|²`; no vector potential
and no spin enters it. -/
theorem normSq_kinMom_real_mul (c : ℝ) (A : Fin (n + 1) → Pt n → ℝ) (k : Fin (n + 1)) (ψ : Pt n → ℂ)
    (g : Pt n → ℝ) (x : Pt n) (hg : DifferentiableAt ℝ g x) (hψ : DifferentiableAt ℝ ψ x) :
    normSq (kinMom c A k (fun y => ((g y : ℝ) : ℂ) * ψ y) x)
      = (g x) ^ 2 * normSq (kinMom c A k ψ x) + g x * pd k g x * pd k (fun y => normSq (ψ y)) x
        + (pd k g x) ^ 2 * normSq (ψ x) := by
  rw [kinMom_real_mul c A k ψ g x hg hψ, pd_normSq hψ k]
  unfold kinMom
  generalize ψ x = u
  generalize pd k ψ x = v
  generalize A k x / c = a
  generalize g x = g0
  generalize pd k g x = g1
  simp only [normSq_apply, mul_re, mul_im, add_re, add_im, sub_re, sub_im, neg_re, neg_im, I_re, I_im, conj_re,
    conj_im, ofReal_re, ofReal_im]
  ring

theorem differentiableAt_im' {f : Pt n → ℂ} {x : Pt n} (hf : DifferentiableAt ℝ f x) :
    DifferentiableAt ℝ (fun y => (f y).im) x :=
  imCLM.differentiableAt.comp x hf

theorem differentiableAt_normSq' {f : Pt n → ℂ} {x : Pt n} (hf : DifferentiableAt ℝ f x) :
    DifferentiableAt ℝ (fun y => normSq (f y)) x := by
  have e : (fun y => normSq (f y)) = fun y => (f y).re * (f y).re + (f y).im * (f y).im :=
    funext fun y => normSq_apply _
  rw [e]
  exact ((differentiableAt_re' hf).mul (differentiableAt_re' hf)).add
    ((differentiableAt_im' hf).mul (differentiableAt_im' hf))

/-- The gradient of the density of orbitals is the occupation-weighted sum of the gradients of their squared moduli. -/
theorem pd_cdensity (occ : ι → ℝ) (ψ : ι → Pt n → ℂ) (x : Pt n) (hψ : ∀ a, DifferentiableAt ℝ (ψ a) x)
    (k : Fin (n + 1)) :
    pd k (cdensity occ ψ) x = ∑ a, occ a * pd k (fun y => normSq (ψ a y)) x := by
  have e : cdensity occ ψ = fun y => ∑ a, occ a * normSq (ψ a y) := rfl
  rw [e, pd_sum Finset.univ (fun a _ => (differentiableAt_normSq' (hψ a)).const_mul (occ a))]
  exact Finset.sum_congr rfl fun a _ => pd_const_mul (differentiableAt_normSq' (hψ a)) (occ a) k

/-- **The exact change of the gradient form under a real multiple `g`.**
`G[g ψ] = g² G + (1/2) g ∇g·∇ρ + (1/2) |∇g|² ρ`: the only term linear in `∇g` is `(1/2) g ∇g·∇ρ`, with no vector
potential and no spin in it. -/
theorem ckineticG_rescale (c : ℝ) (A : Fin (n + 1) → Pt n → ℝ) (occ : ι → ℝ) (ψ : ι → Pt n → ℂ)
    (g : Pt n → ℝ) (x : Pt n) (hg : DifferentiableAt ℝ g x) (hψ : ∀ a, DifferentiableAt ℝ (ψ a) x) :
    ckineticG c A occ (fun a y => ((g y : ℝ) : ℂ) * ψ a y) x
      = (g x) ^ 2 * ckineticG c A occ ψ x + (1 / 2) * g x * ∑ k, pd k g x * pd k (cdensity occ ψ) x
        + (1 / 2) * (∑ k, (pd k g x) ^ 2) * cdensity occ ψ x := by
  have hT : ∀ a, ∑ k, normSq (kinMom c A k (fun y => ((g y : ℝ) : ℂ) * ψ a y) x)
      = (g x) ^ 2 * ∑ k, normSq (kinMom c A k (ψ a) x)
        + g x * ∑ k, pd k g x * pd k (fun y => normSq (ψ a y)) x
        + (∑ k, (pd k g x) ^ 2) * normSq (ψ a x) := by
    intro a
    rw [Finset.mul_sum, Finset.mul_sum, Finset.sum_mul, ← Finset.sum_add_distrib, ← Finset.sum_add_distrib]
    exact Finset.sum_congr rfl fun k _ => by rw [normSq_kinMom_real_mul c A k _ g x hg (hψ a)]; ring
  have hmid : ∑ k, pd k g x * pd k (cdensity occ ψ) x
      = ∑ a, occ a * ∑ k, pd k g x * pd k (fun y => normSq (ψ a y)) x := by
    simp only [pd_cdensity occ ψ x hψ, Finset.mul_sum]
    rw [Finset.sum_comm]
    exact Finset.sum_congr rfl fun a _ => Finset.sum_congr rfl fun k _ => by ring
  have key : ∀ (p q r : ι → ℝ) (g0 s : ℝ), (1 / 2 : ℝ) * ∑ a, occ a * (g0 ^ 2 * p a + g0 * q a + s * r a)
      = g0 ^ 2 * ((1 / 2) * ∑ a, occ a * p a) + (1 / 2) * g0 * ∑ a, occ a * q a
        + (1 / 2) * s * ∑ a, occ a * r a := by
    intro p q r g0 s
    have e : ∀ a, occ a * (g0 ^ 2 * p a + g0 * q a + s * r a)
        = g0 ^ 2 * (occ a * p a) + g0 * (occ a * q a) + s * (occ a * r a) := fun a => by ring
    simp only [e, Finset.sum_add_distrib, ← Finset.mul_sum]
    ring
  unfold ckineticG
  simp only [hT]
  rw [hmid]
  exact key (fun a => ∑ k, normSq (kinMom c A k (ψ a) x))
    (fun a => ∑ k, pd k g x * pd k (fun y => normSq (ψ a y)) x) (fun a => normSq (ψ a x)) (g x)
    (∑ k, (pd k g x) ^ 2)

/-- The first variation of the gradient form along `δψ = ε ψ`: `2 ε G + (1/2) ∇ε·∇ρ`. -/
noncomputable def gradVariation (c : ℝ) (A : Fin (n + 1) → Pt n → ℝ) (occ : ι → ℝ) (ψ : ι → Pt n → ℂ)
    (ε : Pt n → ℝ) (x : Pt n) : ℝ :=
  2 * ε x * ckineticG c A occ ψ x + (1 / 2) * ∑ k, pd k ε x * pd k (cdensity occ ψ) x

theorem pd_one_add_mul (ε : Pt n → ℝ) (τ : ℝ) (x : Pt n) (hε : DifferentiableAt ℝ ε x) (k : Fin (n + 1)) :
    pd k (fun y => 1 + τ * ε y) x = τ * pd k ε x := by
  unfold pd
  rw [fderiv_const_add, fderiv_const_mul hε]
  rfl

/-- **The exact expansion of the gradient form under `(1 + τ ε) ψ`:** `G + τ V + τ² W`, with `V` the first variation. -/
theorem ckineticG_one_add_rescale (c : ℝ) (A : Fin (n + 1) → Pt n → ℝ) (occ : ι → ℝ) (ψ : ι → Pt n → ℂ)
    (ε : Pt n → ℝ) (τ : ℝ) (x : Pt n) (hε : DifferentiableAt ℝ ε x) (hψ : ∀ a, DifferentiableAt ℝ (ψ a) x) :
    ckineticG c A occ (fun a y => (((1 + τ * ε y : ℝ)) : ℂ) * ψ a y) x
      = ckineticG c A occ ψ x + τ * gradVariation c A occ ψ ε x
        + τ ^ 2 * ((ε x) ^ 2 * ckineticG c A occ ψ x + (1 / 2) * ε x * ∑ k, pd k ε x * pd k (cdensity occ ψ) x
          + (1 / 2) * (∑ k, (pd k ε x) ^ 2) * cdensity occ ψ x) := by
  have hg : DifferentiableAt ℝ (fun y => 1 + τ * ε y) x := (hε.const_mul τ).const_add 1
  rw [ckineticG_rescale c A occ ψ (fun y => 1 + τ * ε y) x hg hψ]
  have e1 : ∑ k, τ * pd k ε x * pd k (cdensity occ ψ) x = τ * ∑ k, pd k ε x * pd k (cdensity occ ψ) x := by
    rw [Finset.mul_sum]
    exact Finset.sum_congr rfl fun k _ => by ring
  have e2 : ∑ k, (τ * pd k ε x) ^ 2 = τ ^ 2 * ∑ k, (pd k ε x) ^ 2 := by
    rw [Finset.mul_sum]
    exact Finset.sum_congr rfl fun k _ => by ring
  simp only [pd_one_add_mul ε τ x hε, gradVariation, e1, e2]
  ring

/-- **The first variation of the gradient form** along the common real rescaling `δψ = ε ψ`, at a point: the derivative
at `τ = 0` of `G[(1 + τ ε) ψ]` is `2 ε G + (1/2) ∇ε·∇ρ`. The vector potential and the spin do not enter the term in `∇ε`. -/
theorem hasDerivAt_ckineticG_rescale (c : ℝ) (A : Fin (n + 1) → Pt n → ℝ) (occ : ι → ℝ) (ψ : ι → Pt n → ℂ)
    (ε : Pt n → ℝ) (x : Pt n) (hε : DifferentiableAt ℝ ε x) (hψ : ∀ a, DifferentiableAt ℝ (ψ a) x) :
    HasDerivAt (fun τ : ℝ => ckineticG c A occ (fun a y => (((1 + τ * ε y : ℝ)) : ℂ) * ψ a y) x)
      (gradVariation c A occ ψ ε x) 0 := by
  set V := gradVariation c A occ ψ ε x
  set W := (ε x) ^ 2 * ckineticG c A occ ψ x + (1 / 2) * ε x * ∑ k, pd k ε x * pd k (cdensity occ ψ) x
    + (1 / 2) * (∑ k, (pd k ε x) ^ 2) * cdensity occ ψ x
  have e : (fun τ : ℝ => ckineticG c A occ (fun a y => (((1 + τ * ε y : ℝ)) : ℂ) * ψ a y) x)
      = fun τ => ckineticG c A occ ψ x + τ * V + τ ^ 2 * W :=
    funext fun τ => ckineticG_one_add_rescale c A occ ψ ε τ x hε hψ
  rw [e]
  have h1 : HasDerivAt (fun τ : ℝ => τ * V) V 0 := by
    simpa using (hasDerivAt_id (0 : ℝ)).mul_const V
  have h2 : HasDerivAt (fun τ : ℝ => τ ^ 2 * W) 0 0 := by
    simpa using ((hasDerivAt_pow 2 (0 : ℝ)).mul_const W)
  have h3 := (h1.const_add (ckineticG c A occ ψ x)).add h2
  rw [add_zero] at h3
  exact h3

end Rescaling

/-! ### Boxes: bulk term and face flux -/

section Box

variable {n : ℕ}

/-- **Integration by parts on a box.** For `ε` once and `ρ` twice continuously differentiable,
`∫ ∇ε·∇ρ = (face flux of ε ∇ρ) - ∫ ε Δρ`. -/
theorem integral_grad_dot_grad_box (ε ρ : Pt n → ℝ) (hε : ContDiff ℝ 1 ε) (hρ : ContDiff ℝ 2 ρ) (a b : Pt n)
    (hab : a ≤ b) :
    ∫ x in Icc a b, ∑ k, pd k ε x * pd k ρ x
      = Open.boxFlux a b (fun k y => ε y * pd k ρ y) - ∫ x in Icc a b, ε x * lap ρ x := by
  have hF : ∀ k, ContDiff ℝ 1 (fun y => ε y * pd k ρ y) := fun k => hε.mul (contDiff_partialD hρ k)
  have g := OpenAtom.box_gauss (fun k y => ε y * pd k ρ y) hF a b hab
  have pt : ∀ x, ∑ k, partialD k (fun y => ε y * pd k ρ y) x
      = ∑ k, pd k ε x * pd k ρ x + ε x * lap ρ x := by
    intro x
    unfold lap
    rw [Finset.mul_sum, ← Finset.sum_add_distrib]
    refine Finset.sum_congr rfl fun k _ => ?_
    have h1 : DifferentiableAt ℝ ε x := hε.differentiable one_ne_zero x
    have h2 : DifferentiableAt ℝ (partialD k ρ) x := (contDiff_partialD hρ k).differentiable one_ne_zero x
    exact pd_mul h1 h2 k
  simp only [pt] at g
  have c1 : Continuous (fun x => ∑ k, pd k ε x * pd k ρ x) := by
    refine continuous_finsetSum _ fun k _ => ?_
    exact (contDiff_zero.1 (contDiff_pd (m := 0) hε (by norm_num) k)).mul
      (contDiff_partialD hρ k).continuous
  have c2 : Continuous (fun x => ε x * lap ρ x) := hε.continuous.mul (continuous_lap hρ)
  rw [integral_add c1.integrableOn_Icc c2.integrableOn_Icc] at g
  linarith

end Box

/-! ### Several species with one common `ε` on a box -/

section Species

variable {n : ℕ} {ι : Type*} [Fintype ι] {S : Type*} [Fintype S]

theorem contDiff_gammaField {X : Type*} [NormedAddCommGroup X] [NormedSpace ℝ X] (me : ℝ) (m : S → ℝ)
    (ρ : S → X → ℝ) {k : WithTop ℕ∞} (h : ∀ t, ContDiff ℝ k (ρ t)) : ContDiff ℝ k (gammaField me m ρ) :=
  ContDiff.sum fun t _ => contDiff_const.mul (h t)

/-- The gradient of `Γ` is the weighted sum of the gradients of the species densities. -/
theorem partialD_gammaField (me : ℝ) (m : S → ℝ) (ρ : S → Pt n → ℝ) (x : Pt n)
    (hρ : ∀ t, DifferentiableAt ℝ (ρ t) x) (k : Fin (n + 1)) :
    partialD k (gammaField me m ρ) x = ∑ t, (me / m t) * partialD k (ρ t) x := by
  unfold gammaField
  exact (pd_sum Finset.univ (fun t _ => (hρ t).const_mul (me / m t)) k).trans
    (Finset.sum_congr rfl fun t _ => pd_const_mul (hρ t) (me / m t) k)

/-- The same, with the partial derivative of `Core`. -/
theorem pd_gammaField (me : ℝ) (m : S → ℝ) (ρ : S → Pt n → ℝ) (x : Pt n)
    (hρ : ∀ t, DifferentiableAt ℝ (ρ t) x) (k : Fin (n + 1)) :
    pd k (gammaField me m ρ) x = ∑ t, (me / m t) * pd k (ρ t) x :=
  partialD_gammaField me m ρ x hρ k

/-- **Zero flux of `Γ` on the faces of a box, in terms of the species.** `∇Γ·n = 0` at a face point exactly when the
inverse-mass-weighted sum of the normal derivatives of the species densities is zero. -/
theorem zeroFluxOnFaces_gamma_iff (me : ℝ) (m : S → ℝ) (hme : me ≠ 0) (ρ : S → Pt n → ℝ)
    (hρ : ∀ t, ContDiff ℝ 1 (ρ t)) (a b : Pt n) :
    ZeroFluxOnFaces (gammaField me m ρ) a b
      ↔ ∀ i : Fin (n + 1), ∀ y ∈ Icc (a ∘ i.succAbove) (b ∘ i.succAbove),
          ∑ t, (1 / m t) * partialD i (ρ t) (i.insertNth (a i) y) = 0
          ∧ ∑ t, (1 / m t) * partialD i (ρ t) (i.insertNth (b i) y) = 0 := by
  unfold ZeroFluxOnFaces
  refine forall_congr' fun i => forall_congr' fun y => forall_congr' fun hy => ?_
  rw [partialD_gammaField me m ρ _ (fun t => (hρ t).differentiable one_ne_zero _) i,
    partialD_gammaField me m ρ _ (fun t => (hρ t).differentiable one_ne_zero _) i,
    ← invMass_sum_eq_zero_iff me m hme, ← invMass_sum_eq_zero_iff me m hme]

/-- The first variation of one species, integrated over a box: the bulk term `2 ε G` plus half the volume integral of
`∇ε·∇ρ`. -/
theorem integral_gradVariation (c : ℝ) (A : Fin (n + 1) → Pt n → ℝ) (occ : ι → ℝ) (ψ : ι → Pt n → ℂ)
    (ε : Pt n → ℝ) (hA : ∀ k, Continuous (A k)) (hψ : ∀ a, ContDiff ℝ 2 (ψ a)) (hε : ContDiff ℝ 1 ε)
    (a b : Pt n) :
    ∫ x in Icc a b, gradVariation c A occ ψ ε x
      = (∫ x in Icc a b, 2 * ε x * ckineticG c A occ ψ x)
        + (1 / 2) * ∫ x in Icc a b, ∑ k, pd k ε x * pd k (cdensity occ ψ) x := by
  have hρ : ContDiff ℝ 2 (cdensity occ ψ) := contDiff_cdensity occ ψ hψ
  have hG : Continuous (ckineticG c A occ ψ) := continuous_ckineticG c A occ ψ hψ hA
  have c1 : Continuous (fun x => 2 * ε x * ckineticG c A occ ψ x) :=
    (continuous_const.mul hε.continuous).mul hG
  have c2 : Continuous (fun x => ∑ k, pd k ε x * pd k (cdensity occ ψ) x) := by
    refine continuous_finsetSum _ fun k _ => ?_
    exact (contDiff_zero.1 (contDiff_pd (m := 0) hε (by norm_num) k)).mul
      (contDiff_partialD hρ k).continuous
  unfold gradVariation
  rw [integral_add c1.integrableOn_Icc (c2.const_mul (1 / 2)).integrableOn_Icc, integral_const_mul]

/-- **The boundary term of the total first variation is the flux of `ε ∇Γ`.** For species with orbitals `ψ t a`,
masses `m t` and one common real function `ε`, the first variation of the total gradient-form kinetic energy
`Σ_t (1/m t) ∫_box G_t` along `δψ = ε ψ` is a bulk term plus `(1/(2 m_e))` times the face flux of `ε ∇Γ`, with
`Γ = Σ_t (m_e/m t) ρ_t`. The faces of the species do not appear separately. -/
theorem totalKineticVariation_split (c : ℝ) (A : S → Fin (n + 1) → Pt n → ℝ) (occ : S → ι → ℝ)
    (ψ : S → ι → Pt n → ℂ) (me : ℝ) (m : S → ℝ) (hme : me ≠ 0)
    (hA : ∀ t k, Continuous (A t k)) (hψ : ∀ t a, ContDiff ℝ 2 (ψ t a)) (ε : Pt n → ℝ) (hε : ContDiff ℝ 1 ε)
    (a b : Pt n) (hab : a ≤ b) :
    ∑ t, (1 / m t) * ∫ x in Icc a b, gradVariation c (A t) (occ t) (ψ t) ε x
      = (∑ t, (1 / m t) * ∫ x in Icc a b, 2 * ε x * ckineticG c (A t) (occ t) (ψ t) x)
        - (1 / (2 * me)) * (∫ x in Icc a b, ε x * lap (gammaField me m fun t => cdensity (occ t) (ψ t)) x)
        + (1 / (2 * me)) * Open.boxFlux a b
            (fun k y => ε y * pd k (gammaField me m fun t => cdensity (occ t) (ψ t)) y) := by
  set ρ : S → Pt n → ℝ := fun t => cdensity (occ t) (ψ t) with hρdef
  have hρ : ∀ t, ContDiff ℝ 2 (ρ t) := fun t => contDiff_cdensity (occ t) (ψ t) (hψ t)
  have hΓ : ContDiff ℝ 2 (gammaField me m ρ) := contDiff_gammaField me m ρ hρ
  have hint : ∀ t, ∫ x in Icc a b, gradVariation c (A t) (occ t) (ψ t) ε x
      = (∫ x in Icc a b, 2 * ε x * ckineticG c (A t) (occ t) (ψ t) x)
        + (1 / 2) * ∫ x in Icc a b, ∑ k, pd k ε x * pd k (ρ t) x :=
    fun t => integral_gradVariation c (A t) (occ t) (ψ t) ε (hA t) (hψ t) hε a b
  -- the sum of the volume integrals of `∇ε·∇ρ_t`, weighted, is that of `∇ε·∇Γ`
  have hc : ∀ t, Continuous (fun x => ∑ k, pd k ε x * pd k (ρ t) x) := fun t => by
    refine continuous_finsetSum _ fun k _ => ?_
    exact (contDiff_zero.1 (contDiff_pd (m := 0) hε (by norm_num) k)).mul (contDiff_partialD (hρ t) k).continuous
  have hΓint : ∫ x in Icc a b, ∑ k, pd k ε x * pd k (gammaField me m ρ) x
      = ∑ t, (me / m t) * ∫ x in Icc a b, ∑ k, pd k ε x * pd k (ρ t) x := by
    have pt : ∀ x, ∑ k, pd k ε x * pd k (gammaField me m ρ) x
        = ∑ t, (me / m t) * ∑ k, pd k ε x * pd k (ρ t) x := by
      intro x
      simp only [pd_gammaField me m ρ x (fun t => (hρ t).differentiable (by norm_num) x), Finset.mul_sum]
      rw [Finset.sum_comm]
      exact Finset.sum_congr rfl fun t _ => Finset.sum_congr rfl fun k _ => by ring
    simp only [pt]
    rw [integral_finsetSum _ fun t _ => ((hc t).const_mul (me / m t)).integrableOn_Icc]
    exact Finset.sum_congr rfl fun t _ => integral_const_mul _ _
  have by_parts := integral_grad_dot_grad_box ε (gammaField me m ρ) hε hΓ a b hab
  rw [hΓint] at by_parts
  have e : ∀ t, (1 / m t) * ∫ x in Icc a b, gradVariation c (A t) (occ t) (ψ t) ε x
      = (1 / m t) * (∫ x in Icc a b, 2 * ε x * ckineticG c (A t) (occ t) (ψ t) x)
        + (1 / (2 * me)) * ((me / m t) * ∫ x in Icc a b, ∑ k, pd k ε x * pd k (ρ t) x) := by
    intro t
    rw [hint t]
    field_simp
  calc ∑ t, (1 / m t) * ∫ x in Icc a b, gradVariation c (A t) (occ t) (ψ t) ε x
      = ∑ t, ((1 / m t) * (∫ x in Icc a b, 2 * ε x * ckineticG c (A t) (occ t) (ψ t) x)
          + (1 / (2 * me)) * ((me / m t) * ∫ x in Icc a b, ∑ k, pd k ε x * pd k (ρ t) x)) :=
        Finset.sum_congr rfl fun t _ => e t
    _ = (∑ t, (1 / m t) * ∫ x in Icc a b, 2 * ε x * ckineticG c (A t) (occ t) (ψ t) x)
          + (1 / (2 * me)) * ∑ t, (me / m t) * ∫ x in Icc a b, ∑ k, pd k ε x * pd k (ρ t) x := by
        rw [Finset.sum_add_distrib, ← Finset.mul_sum]
    _ = _ := by
        rw [by_parts]
        ring

/-- **The boundary term vanishes for every `ε` when `∇Γ·n = 0` on the faces.** Whatever the function `ε`, the face flux
of `ε ∇Γ`, which is the boundary term of `totalKineticVariation_split`, is zero if the normal derivative of `Γ` is zero at
every point of every face. (The faces of the separate species need not have zero flux; see `GammaMCRelKinetic`.) -/
theorem boxFlux_eps_gamma_eq_zero (me : ℝ) (m : S → ℝ) (ρ : S → Pt n → ℝ) (ε : Pt n → ℝ) (a b : Pt n)
    (h : ZeroFluxOnFaces (gammaField me m ρ) a b) :
    Open.boxFlux a b (fun k y => ε y * pd k (gammaField me m ρ) y) = 0 :=
  OpenAtom.boxFlux_eq_zero_of_faces _ a b fun i y hy => by
    obtain ⟨h1, h2⟩ := h i y hy
    exact ⟨by simp only [pd_eq_partialD, h1, mul_zero], by simp only [pd_eq_partialD, h2, mul_zero]⟩

/-- **The boundary term of the total first variation vanishes when `∇Γ·n = 0` on the faces of a box.** With species
orbitals `ψ t a`, masses `m t`, one common `C¹` function `ε` and zero flux of `Γ = Σ_t (m_e/m t) ρ_t` on the faces, the
first variation of `Σ_t (1/m t) ∫_box G_t` along `δψ = ε ψ` is the bulk term alone: the boundary term of
`totalKineticVariation_split` is zero. -/
theorem totalKineticVariation_closed (c : ℝ) (A : S → Fin (n + 1) → Pt n → ℝ) (occ : S → ι → ℝ)
    (ψ : S → ι → Pt n → ℂ) (me : ℝ) (m : S → ℝ) (hme : me ≠ 0)
    (hA : ∀ t k, Continuous (A t k)) (hψ : ∀ t a, ContDiff ℝ 2 (ψ t a)) (ε : Pt n → ℝ) (hε : ContDiff ℝ 1 ε)
    (a b : Pt n) (hab : a ≤ b)
    (hflux : ZeroFluxOnFaces (gammaField me m fun t => cdensity (occ t) (ψ t)) a b) :
    ∑ t, (1 / m t) * ∫ x in Icc a b, gradVariation c (A t) (occ t) (ψ t) ε x
      = (∑ t, (1 / m t) * ∫ x in Icc a b, 2 * ε x * ckineticG c (A t) (occ t) (ψ t) x)
        - (1 / (2 * me)) * (∫ x in Icc a b, ε x * lap (gammaField me m fun t => cdensity (occ t) (ψ t)) x) := by
  rw [totalKineticVariation_split c A occ ψ me m hme hA hψ ε hε a b hab,
    boxFlux_eps_gamma_eq_zero me m _ ε a b hflux, mul_zero, add_zero]

end Species

/-! ### The Dirac densities `J⁰` as the species fields -/

section Dirac

variable {S : Type*} [Fintype S] {X : Type*} {s : Type*} [Fintype s]

/-- The Dirac number density `J⁰ = ψ† ψ` of a spinor field. -/
noncomputable def j0Density (ψ : X → s → ℂ) : X → ℝ := fun x => (star (ψ x) ⬝ᵥ ψ x).re

/-- `J⁰ = ψ† ψ` is the sum of the squared moduli of the components, hence not negative. -/
theorem j0Density_eq (ψ : X → s → ℂ) (x : X) : j0Density ψ x = ∑ i, normSq (ψ x i) := by
  unfold j0Density
  simp only [dotProduct, Pi.star_apply, Complex.star_def, Complex.re_sum]
  refine Finset.sum_congr rfl fun i _ => ?_
  rw [mul_comm, Complex.mul_conj, Complex.ofReal_re]

theorem j0Density_nonneg (ψ : X → s → ℂ) (x : X) : 0 ≤ j0Density ψ x := by
  rw [j0Density_eq]
  exact Finset.sum_nonneg fun i _ => Complex.normSq_nonneg _

/-- **The relativistic field** `Γ^rel = Σ_t (m_e/m t) J⁰_t`: the field `gammaField` with the Dirac densities. All the
statements about `gammaField` as a field apply to it unchanged. -/
noncomputable def gammaRel (me : ℝ) (m : S → ℝ) (ψ : S → X → s → ℂ) : X → ℝ :=
  gammaField me m fun t => j0Density (ψ t)

/-- `Γ^rel` is nonnegative for positive masses and a nonnegative reference mass. -/
theorem gammaRel_nonneg (me : ℝ) (m : S → ℝ) (ψ : S → X → s → ℂ) (hme : 0 ≤ me) (hm : ∀ t, 0 < m t) (x : X) :
    0 ≤ gammaRel me m ψ x :=
  gammaField_nonneg me m _ hme hm (fun t y => j0Density_nonneg (ψ t) y) x

end Dirac

end QtaimProofs.GammaMCRel
