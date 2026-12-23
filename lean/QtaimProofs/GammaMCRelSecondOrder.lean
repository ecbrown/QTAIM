/-
The second-order (squared-Dirac) representative `L_2`: its first variation, the amplitude boundary term on the closure scalar
`ψ̄ψ` of this representative, and the residual for the selector `J⁰ = ψ†ψ` (loose end L2 of the register for `Gamma_MC^rel`,
second-order form). `ψ̄ψ` is the closure scalar of `L_2` only; other representatives with the same field equation have other
closure fields: the named slice representative `L_J` has `J⁰` for stationary solutions of the Dirac equation (`GammaMCRelSliceRep`, with conditions), the others are not formalised here.

For a field `ψ` with a pairing matrix `γ⁰` (Hermitian, `γ⁰γ⁰ = 1` in the Dirac representation), signs `g_μ`
(`+1` for time, `-1` for space), a real potential `A_μ`, charge `q`, mass `m` and a matrix `P x` of the multiplication
term (for the Dirac field `P = (q/2) σ^{μν} F_{μν}`), the Lagrangian is
`L₂ = (1/2m) [ Σ_μ g_μ (D_μψ)‾ D_μψ - m² ψ̄ψ - ψ̄ P ψ ]`, `D_μ = ∂_μ + i q A_μ`, `ā = a† γ⁰`.

* `lag2_varied`: along `ψ + ε η` the Lagrangian is exactly quadratic in `ε`; `linearised2` is the coefficient of `ε`.
* `linearised2_eq` (**the first variation formula, off shell**): `linearised2 = el2 + Σ_μ ∂_μ B^μ`, where `el2` contains
  `η` and not its derivatives (it is `-(1/2m)` times `η̄ O ψ` plus the conjugate term, with
  `O = Σ g_μ D_μ D_μ + m² + P`) and the boundary current is
  `B^μ = (1/2m) g_μ [ η̄ D_μψ + (D_μψ)‾ η ]`. It does not depend on `m²` or on `P`: the mass term and the Pauli
  coupling `ψ̄ P ψ` are multiplication terms and contribute to the bulk only.
* `boundary2_amplitude`: for the amplitude variation `η = ε ψ` with `ε` a real function, the potential cancels and
  `B^μ = (ε/2m) g_μ ∂_μ(ψ̄ψ)`, in terms of the complex bilinear `ψ̄ψ`; `boundary2_amplitude_re` gives its real part in
  terms of the derivative of the real part of `ψ̄ψ`, and `boundary2_amplitude_im` that `B^μ` is real when `γ⁰` is Hermitian
  with `γ⁰γ⁰ = 1` (then `ψ̄ψ` is real, `bil_one_im`). The boundary term of the amplitude channel acts on the
  **closure scalar `ψ̄ψ`** of this representative, not on `ψ†ψ`.
* `boundary2_phase`: for `η = -i θ ψ` the boundary current is `θ J^μ_conv` with the convection current
  `J^μ_conv = (i/2m) g_μ [ψ̄ D_μψ - (D_μψ)‾ ψ]` (the Noether current of the second-order action; that the Dirac current
  differs from it by the identically conserved Gordon spin current is the Gordon decomposition of `DiracGordon`, not
  restated here).
* In the Dirac representation, `barPsi ψ = |ψ_L|² - |ψ_S|²` is the closure scalar and `j0Density ψ = |ψ_L|² + |ψ_S|²`:
  `j0_eq_barPsi_add` gives `J⁰ = ψ̄ψ + 2 ρ_S` with `ρ_S = |ψ_S|² ≥ 0` (`rhoSmall_nonneg`), `abs_barPsi_le_j0` gives
  `|ψ̄ψ| ≤ J⁰`, and `barPsi_not_nonneg` exhibits a spinor with `ψ̄ψ < 0`: the closure scalar is not a density.
* `closure_residual`: with common `ε` the species add (the interaction has no derivative of the fields and varies as a
  multiple of `ε` itself, so it adds no boundary term; this is not proved here, it is the hypothesis of the sum), and
  `Σ_s (1/2m_s) ∂_v (ψ̄_s ψ_s) = (1/2m_e) ∂_v Γ^rel - Σ_s (1/m_s) ∂_v ρ_{S,s}` for `Γ^rel = Σ_s (m_e/m_s) J⁰_s`.
  On a surface where `∂_n Γ^rel = 0` the normal component of the amplitude boundary current is therefore
  `ε Σ_s m_s⁻¹ ∂_n ρ_{S,s}` (`residual_on_zero_flux`): the explicit small-component residual for the `J⁰` selector.
  It is computed and reported, never rescaled away; that it is of relative order `(αZ)²` is the derivation's estimate and is
  not proved here.

Not shown: the regional (box) integral of these boundary currents, the relation of `P` to `σ^{μν} F_{μν}`, and that
the second-order action is the action to which the closure condition is applied (that is a hypothesis of the
register, not a theorem).
-/
import QtaimProofs.DiracCovariantCurrents
import QtaimProofs.GammaMCRelSpecies
import QtaimProofs.GammaMCRelDirac

open Matrix Complex ComplexConjugate
open QtaimProofs QtaimProofs.Action

namespace QtaimProofs.GammaMCRel

section SecondOrder

variable {d s : Type*} [Fintype d] [Fintype s] [DecidableEq s] [DecidableEq d]
variable (γ0 : Matrix s s ℂ) (sg : d → ℝ) (A : d → (d → ℝ) → ℝ) (q m : ℝ) (P : (d → ℝ) → Matrix s s ℂ)

/-- `D_μ D_μ ψ` at a point: the covariant derivative applied to the field `D_μ ψ`. -/
noncomputable def covD2 (ψ : (d → ℝ) → s → ℂ) (x : d → ℝ) (μ : d) : s → ℂ :=
  Lorentz.covD A q (fun y => Lorentz.covD A q ψ y μ) x μ

/-- The pairing `(1/2m) [ Σ_μ g_μ (D_μ a)‾ D_μ b - m² ā b - ā P b ]` of the second-order Lagrangian, the row spinor
taken from `a` and the column spinor from `b`. -/
noncomputable def cross2 (a b : (d → ℝ) → s → ℂ) (x : d → ℝ) : ℂ :=
  ((1 / (2 * m) : ℝ) : ℂ) *
    (∑ μ, (sg μ : ℂ) * (diracBar γ0 (Lorentz.covD A q a x μ) ⬝ᵥ Lorentz.covD A q b x μ)
      - ((m ^ 2 : ℝ) : ℂ) * (diracBar γ0 (a x) ⬝ᵥ b x) - diracBar γ0 (a x) ⬝ᵥ (P x *ᵥ b x))

/-- The second-order Lagrangian density of a field. -/
noncomputable def lag2 (ψ : (d → ℝ) → s → ℂ) : (d → ℝ) → ℂ := cross2 γ0 sg A q m P ψ ψ

/-- The linearised Lagrangian of the variation `η`. -/
noncomputable def linearised2 (ψ η : (d → ℝ) → s → ℂ) : (d → ℝ) → ℂ :=
  fun x => cross2 γ0 sg A q m P ψ η x + cross2 γ0 sg A q m P η ψ x

/-- The boundary current `B^μ = (1/2m) g_μ [ η̄ D_μψ + (D_μψ)‾ η ]` of the variation `η`. -/
noncomputable def boundary2 (ψ η : (d → ℝ) → s → ℂ) (μ : d) : (d → ℝ) → ℂ :=
  fun x => ((1 / (2 * m) : ℝ) : ℂ) * (sg μ : ℂ)
    * (diracBar γ0 (η x) ⬝ᵥ Lorentz.covD A q ψ x μ + diracBar γ0 (Lorentz.covD A q ψ x μ) ⬝ᵥ η x)

/-- The bulk term of the first variation: `-(1/2m)` times `η̄ O ψ + (O ψ)‾ η` with `O = Σ g_μ D_μD_μ + m² + P`,
written out. It contains `η` and no derivative of `η`. -/
noncomputable def el2 (ψ η : (d → ℝ) → s → ℂ) (x : d → ℝ) : ℂ :=
  -((1 / (2 * m) : ℝ) : ℂ) *
    (∑ μ, (sg μ : ℂ) * (diracBar γ0 (η x) ⬝ᵥ covD2 A q ψ x μ + diracBar γ0 (covD2 A q ψ x μ) ⬝ᵥ η x)
      + ((m ^ 2 : ℝ) : ℂ) * (diracBar γ0 (η x) ⬝ᵥ ψ x + diracBar γ0 (ψ x) ⬝ᵥ η x)
      + (diracBar γ0 (η x) ⬝ᵥ (P x *ᵥ ψ x) + diracBar γ0 (ψ x) ⬝ᵥ (P x *ᵥ η x)))

omit [DecidableEq s] in
theorem differentiable_covD {ψ : (d → ℝ) → s → ℂ} (hψ : ContDiff ℝ 2 ψ) (hA : ∀ μ, ContDiff ℝ 1 (A μ)) (μ : d) :
    Differentiable ℝ (fun y => Lorentz.covD A q ψ y μ) := by
  have h1 : Differentiable ℝ (fun y => fderiv ℝ ψ y (Pi.single μ 1 : d → ℝ)) :=
    ((hψ.fderiv_right (m := 1) (by norm_num)).differentiable one_ne_zero).clm_apply (differentiable_const _)
  have h2 : Differentiable ℝ (fun y => (I * ((q * A μ y : ℝ) : ℂ) : ℂ)) := by
    have : Differentiable ℝ (fun y => (q * A μ y : ℝ)) :=
      (differentiable_const q).mul ((hA μ).differentiable one_ne_zero)
    exact (differentiable_const I).mul (Complex.ofRealCLM.differentiable.comp this)
  exact h1.add (h2.smul (hψ.differentiable (by norm_num)))

/-- **The pair identity** at a point: the cross terms of the kinetic variation are the divergence of the pair current
minus the bulk term, with the gauge terms cancelling. -/
theorem pair_identity (ψ η : (d → ℝ) → s → ℂ) (x : d → ℝ) (μ : d) (hη : DifferentiableAt ℝ η x)
    (hD : DifferentiableAt ℝ (fun y => Lorentz.covD A q ψ y μ) x) :
    DifferentiableAt ℝ (fun y => diracBar γ0 (η y) ⬝ᵥ Lorentz.covD A q ψ y μ
        + diracBar γ0 (Lorentz.covD A q ψ y μ) ⬝ᵥ η y) x
    ∧ diracBar γ0 (Lorentz.covD A q η x μ) ⬝ᵥ Lorentz.covD A q ψ x μ
        + diracBar γ0 (Lorentz.covD A q ψ x μ) ⬝ᵥ Lorentz.covD A q η x μ
      = fderiv ℝ (fun y => diracBar γ0 (η y) ⬝ᵥ Lorentz.covD A q ψ y μ
          + diracBar γ0 (Lorentz.covD A q ψ y μ) ⬝ᵥ η y) x (Pi.single μ 1)
        - (diracBar γ0 (η x) ⬝ᵥ covD2 A q ψ x μ + diracBar γ0 (covD2 A q ψ x μ) ⬝ᵥ η x) := by
  have p1 := fderiv_pair γ0 (1 : Matrix s s ℂ) η (fun y => Lorentz.covD A q ψ y μ) x (Pi.single μ 1) hη hD
  have p2 := fderiv_pair γ0 (1 : Matrix s s ℂ) (fun y => Lorentz.covD A q ψ y μ) η x (Pi.single μ 1) hD hη
  simp only [one_mulVec] at p1 p2
  refine ⟨p1.1.add p2.1, ?_⟩
  rw [fderiv_fun_add p1.1 p2.1, _root_.add_apply, p1.2, p2.2]
  have e1 : diracBar γ0 (Lorentz.covD A q η x μ)
      = diracBar γ0 (fderiv ℝ η x (Pi.single μ 1)) - (I * (q * A μ x : ℝ)) • diracBar γ0 (η x) :=
    Lorentz.diracBar_covD γ0 A q η x μ
  have e2 : diracBar γ0 (covD2 A q ψ x μ)
      = diracBar γ0 (fderiv ℝ (fun y => Lorentz.covD A q ψ y μ) x (Pi.single μ 1))
        - (I * (q * A μ x : ℝ)) • diracBar γ0 (Lorentz.covD A q ψ x μ) :=
    Lorentz.diracBar_covD γ0 A q (fun y => Lorentz.covD A q ψ y μ) x μ
  have e3 : Lorentz.covD A q η x μ = fderiv ℝ η x (Pi.single μ 1) + (I * (q * A μ x : ℝ)) • η x := rfl
  have e4 : covD2 A q ψ x μ = fderiv ℝ (fun y => Lorentz.covD A q ψ y μ) x (Pi.single μ 1)
      + (I * (q * A μ x : ℝ)) • Lorentz.covD A q ψ x μ := rfl
  rw [e1, e2]
  conv_lhs => rw [e3]
  conv_rhs => rw [e4]
  simp only [sub_dotProduct, smul_dotProduct, dotProduct_add, dotProduct_smul, smul_eq_mul]
  ring

omit [DecidableEq s] in
theorem covD_varied (ψ η : (d → ℝ) → s → ℂ) (ε : ℝ) (x : d → ℝ) (μ : d) (hψ : DifferentiableAt ℝ ψ x)
    (hη : DifferentiableAt ℝ η x) :
    Lorentz.covD A q (varied ψ η ε) x μ = Lorentz.covD A q ψ x μ + (ε : ℂ) • Lorentz.covD A q η x μ := by
  unfold Lorentz.covD
  rw [spinorPartial_varied ψ η ε x hψ hη]
  simp only [varied]
  module

omit [DecidableEq s] in
/-- **The Lagrangian of the varied field is exactly quadratic in `ε`.** -/
theorem lag2_varied (ψ η : (d → ℝ) → s → ℂ) (ε : ℝ) (x : d → ℝ) (hψ : DifferentiableAt ℝ ψ x)
    (hη : DifferentiableAt ℝ η x) :
    lag2 γ0 sg A q m P (varied ψ η ε) x
      = lag2 γ0 sg A q m P ψ x + (ε : ℂ) * linearised2 γ0 sg A q m P ψ η x
        + (ε : ℂ) ^ 2 * lag2 γ0 sg A q m P η x := by
  unfold lag2 linearised2 cross2
  simp only [covD_varied A q ψ η ε x _ hψ hη]
  have e : varied ψ η ε x = ψ x + (ε : ℂ) • η x := rfl
  simp only [e, diracBar_add_smul, mulVec_add, mulVec_smul, add_dotProduct, dotProduct_add, smul_dotProduct,
    dotProduct_smul, smul_eq_mul]
  have hs : ∀ (a b c e' : d → ℂ), ∑ μ, (sg μ : ℂ) * (a μ + (ε : ℂ) * b μ + (ε : ℂ) * (c μ + (ε : ℂ) * e' μ))
      = ∑ μ, (sg μ : ℂ) * a μ + (ε : ℂ) * ∑ μ, (sg μ : ℂ) * (b μ + c μ) + (ε : ℂ) ^ 2 * ∑ μ, (sg μ : ℂ) * e' μ := by
    intro a b c e'
    simp only [Finset.mul_sum, ← Finset.sum_add_distrib]
    exact Finset.sum_congr rfl fun μ _ => by ring
  rw [hs]
  simp only [mul_add, Finset.sum_add_distrib]
  ring

/-- **The first variation formula, off shell.** The linearised second-order Lagrangian is the bulk term `el2`, which
has no derivative of the variation `η`, plus the divergence of the boundary current `B^μ`. Neither the mass term nor
the multiplication term `P` contributes to `B^μ`. -/
theorem linearised2_eq (hA : ∀ μ, ContDiff ℝ 1 (A μ)) {ψ η : (d → ℝ) → s → ℂ} (hψ : ContDiff ℝ 2 ψ)
    (hη : ContDiff ℝ 1 η) (x : d → ℝ) :
    linearised2 γ0 sg A q m P ψ η x
      = el2 γ0 sg A q m P ψ η x + ∑ μ, fderiv ℝ (boundary2 γ0 sg A q m ψ η μ) x (Pi.single μ 1) := by
  have hηd : DifferentiableAt ℝ η x := hη.differentiable one_ne_zero x
  have key := fun μ => pair_identity γ0 A q ψ η x μ hηd ((differentiable_covD A q hψ hA μ) x)
  have hb : ∀ μ, fderiv ℝ (boundary2 γ0 sg A q m ψ η μ) x (Pi.single μ 1)
      = ((1 / (2 * m) : ℝ) : ℂ) * (sg μ : ℂ)
        * fderiv ℝ (fun y => diracBar γ0 (η y) ⬝ᵥ Lorentz.covD A q ψ y μ
            + diracBar γ0 (Lorentz.covD A q ψ y μ) ⬝ᵥ η y) x (Pi.single μ 1) := by
    intro μ
    unfold boundary2
    rw [fderiv_const_mul (key μ).1]
    simp
  have e5 : ∀ F : d → ℂ, ∑ μ, ((1 / (2 * m) : ℝ) : ℂ) * (sg μ : ℂ) * F μ
      = ((1 / (2 * m) : ℝ) : ℂ) * ∑ μ, (sg μ : ℂ) * F μ := by
    intro F
    rw [Finset.mul_sum]
    exact Finset.sum_congr rfl fun μ _ => by ring
  have hs : ∑ μ, (sg μ : ℂ) * (diracBar γ0 (Lorentz.covD A q η x μ) ⬝ᵥ Lorentz.covD A q ψ x μ
        + diracBar γ0 (Lorentz.covD A q ψ x μ) ⬝ᵥ Lorentz.covD A q η x μ)
      = ∑ μ, (sg μ : ℂ) * fderiv ℝ (fun y => diracBar γ0 (η y) ⬝ᵥ Lorentz.covD A q ψ y μ
            + diracBar γ0 (Lorentz.covD A q ψ y μ) ⬝ᵥ η y) x (Pi.single μ 1)
        - ∑ μ, (sg μ : ℂ) * (diracBar γ0 (η x) ⬝ᵥ covD2 A q ψ x μ + diracBar γ0 (covD2 A q ψ x μ) ⬝ᵥ η x) := by
    rw [← Finset.sum_sub_distrib]
    refine Finset.sum_congr rfl fun μ _ => ?_
    rw [(key μ).2]
    ring
  rw [Finset.sum_congr rfl fun μ _ => hb μ, e5]
  unfold linearised2 cross2 el2
  simp only [mul_add, Finset.sum_add_distrib] at hs ⊢
  linear_combination ((1 / (2 * m) : ℝ) : ℂ) * hs

/-! ### The amplitude and phase channels -/

omit [DecidableEq s] in
theorem diracBar_smul_c (u : ℂ) (v : s → ℂ) : diracBar γ0 (u • v) = conj u • diracBar γ0 v := by
  unfold diracBar
  rw [star_smul, smul_vecMul]
  rfl

omit [DecidableEq d] in
/-- The derivative of the real part along a direction. -/
theorem fderiv_re_apply {F : (d → ℝ) → ℂ} {x : d → ℝ} (hF : DifferentiableAt ℝ F x) (v : d → ℝ) :
    fderiv ℝ (fun y => (F y).re) x v = (fderiv ℝ F x v).re := by
  have h := Complex.reCLM.hasFDerivAt.comp x hF.hasFDerivAt
  have h2 : fderiv ℝ (fun y => (F y).re) x = Complex.reCLM.comp (fderiv ℝ F x) := h.fderiv
  rw [h2]
  rfl

omit [DecidableEq d] in
theorem fderiv_im_apply {F : (d → ℝ) → ℂ} {x : d → ℝ} (hF : DifferentiableAt ℝ F x) (v : d → ℝ) :
    fderiv ℝ (fun y => (F y).im) x v = (fderiv ℝ F x v).im := by
  have h := Complex.imCLM.hasFDerivAt.comp x hF.hasFDerivAt
  have h2 : fderiv ℝ (fun y => (F y).im) x = Complex.imCLM.comp (fderiv ℝ F x) := h.fderiv
  rw [h2]
  rfl

theorem fderiv_apply_eq_sum (F : (d → ℝ) → ℝ) (x v : d → ℝ) :
    fderiv ℝ F x v = ∑ μ, v μ * fderiv ℝ F x (Pi.single μ 1) := by
  have e : v = ∑ μ, v μ • (Pi.single μ 1 : d → ℝ) := by
    funext i
    simp [Finset.sum_apply, Pi.single_apply]
  conv_lhs => rw [e]
  rw [map_sum]
  simp [smul_eq_mul]

/-- **The boundary current of the amplitude variation `η = ε ψ`, `ε` real.** The potential cancels, and the current is
`(ε/2m) g_μ` times the derivative of the bilinear `ψ̄ψ`: the amplitude channel acts on the closure scalar. -/
theorem boundary2_amplitude (ε : (d → ℝ) → ℝ) {ψ : (d → ℝ) → s → ℂ} (x : d → ℝ) (μ : d)
    (hψ : DifferentiableAt ℝ ψ x) :
    boundary2 γ0 sg A q m ψ (fun y => (ε y : ℂ) • ψ y) μ x
      = (((1 / (2 * m)) * sg μ * ε x : ℝ) : ℂ) * Gordon.cpartial (Gordon.bil γ0 1 ψ) x μ := by
  rw [Gordon.cpartial_bil γ0 1 ψ x hψ μ]
  unfold boundary2
  simp only [one_mulVec, diracBar_real_smul, smul_dotProduct, dotProduct_smul, smul_eq_mul]
  rw [Lorentz.diracBar_covD]
  unfold Lorentz.covD
  simp only [sub_dotProduct, smul_dotProduct, dotProduct_add, dotProduct_smul, smul_eq_mul]
  push_cast
  ring

omit [Fintype d] [DecidableEq d] in
/-- The bilinear `ψ̄ψ` is real when `γ⁰` is Hermitian with `γ⁰γ⁰ = 1`. -/
theorem bil_one_im (herm : γ0ᴴ = γ0) (sq : γ0 * γ0 = 1) (ψ : (d → ℝ) → s → ℂ) (x : d → ℝ) :
    (Gordon.bil γ0 1 ψ x).im = 0 := by
  classical
  have h := Lorentz.conj_bar γ0 herm sq 1 (ψ x) (ψ x)
  rw [Matrix.conjTranspose_one, Matrix.mul_one, sq] at h
  simp only [Gordon.bil, one_mulVec] at h ⊢
  exact Complex.conj_eq_iff_im.1 h

/-- **The amplitude boundary current is real, and its real part is `(ε/2m) g_μ ∂_μ(ψ̄ψ)` for the real scalar `ψ̄ψ`.** -/
theorem boundary2_amplitude_re (ε : (d → ℝ) → ℝ) {ψ : (d → ℝ) → s → ℂ}
    (x : d → ℝ) (μ : d) (hψ : DifferentiableAt ℝ ψ x) :
    (boundary2 γ0 sg A q m ψ (fun y => (ε y : ℂ) • ψ y) μ x).re
      = (1 / (2 * m)) * sg μ * ε x
        * fderiv ℝ (fun y => (Gordon.bil γ0 1 ψ y).re) x (Pi.single μ 1) := by
  have hb : DifferentiableAt ℝ (Gordon.bil γ0 1 ψ) x := by
    have p := fderiv_pair γ0 (1 : Matrix s s ℂ) ψ ψ x (Pi.single μ 1) hψ hψ
    exact p.1
  rw [boundary2_amplitude γ0 sg A q m ε x μ hψ, Complex.re_ofReal_mul, fderiv_re_apply hb]
  rfl

theorem boundary2_amplitude_im (herm : γ0ᴴ = γ0) (sq : γ0 * γ0 = 1) (ε : (d → ℝ) → ℝ) {ψ : (d → ℝ) → s → ℂ}
    (x : d → ℝ) (μ : d) (hψ : DifferentiableAt ℝ ψ x) :
    (boundary2 γ0 sg A q m ψ (fun y => (ε y : ℂ) • ψ y) μ x).im = 0 := by
  have hb : DifferentiableAt ℝ (Gordon.bil γ0 1 ψ) x := by
    have p := fderiv_pair γ0 (1 : Matrix s s ℂ) ψ ψ x (Pi.single μ 1) hψ hψ
    exact p.1
  rw [boundary2_amplitude γ0 sg A q m ε x μ hψ, Complex.im_ofReal_mul]
  have h0 : fderiv ℝ (fun y => (Gordon.bil γ0 1 ψ y).im) x (Pi.single μ 1) = 0 := by
    have : (fun y => (Gordon.bil γ0 1 ψ y).im) = fun _ => (0 : ℝ) := funext (bil_one_im γ0 herm sq ψ)
    rw [this]
    simp
  rw [fderiv_im_apply hb] at h0
  unfold Gordon.cpartial
  rw [h0, mul_zero]

/-- The convection current `J^μ_conv = (1/2m) g_μ i [ψ̄ D_μψ - (D_μψ)‾ ψ]`, the Noether current of the second-order
action. -/
noncomputable def jConv (ψ : (d → ℝ) → s → ℂ) (μ : d) (x : d → ℝ) : ℂ :=
  ((1 / (2 * m) : ℝ) : ℂ) * (sg μ : ℂ)
    * (I * (diracBar γ0 (ψ x) ⬝ᵥ Lorentz.covD A q ψ x μ - diracBar γ0 (Lorentz.covD A q ψ x μ) ⬝ᵥ ψ x))

omit [Fintype d] [DecidableEq s] in
/-- **The boundary current of the phase variation `η = -i θ ψ` is `θ J^μ_conv`.** -/
theorem boundary2_phase (θ : (d → ℝ) → ℝ) (ψ : (d → ℝ) → s → ℂ) (x : d → ℝ) (μ : d) :
    boundary2 γ0 sg A q m ψ (fun y => (-I * (θ y : ℂ)) • ψ y) μ x
      = (θ x : ℂ) * jConv γ0 sg A q m ψ μ x := by
  unfold boundary2 jConv
  simp only [diracBar_smul_c, smul_dotProduct, dotProduct_smul, smul_eq_mul]
  have : conj (-I * (θ x : ℂ)) = I * (θ x : ℂ) := by simp
  rw [this]
  ring

end SecondOrder

/-! ### The Dirac representation: closure scalar, selector density and small component -/

section DiracRep

variable {d : Type*} [Fintype d] [DecidableEq d] {X : Type*}

/-- The closure scalar `ψ̄ψ = ψ† γ⁰ ψ` of a four-component field in the standard representation. -/
noncomputable def barPsi (ψ : X → Fin 4 → ℂ) : X → ℝ :=
  fun x => (diracBar (Lorentz.gam 0) (ψ x) ⬝ᵥ ψ x).re

/-- The large-component density `ρ_L = |ψ₀|² + |ψ₁|²`. -/
noncomputable def rhoLarge (ψ : X → Fin 4 → ℂ) : X → ℝ := fun x => normSq (ψ x 0) + normSq (ψ x 1)

/-- The small-component density `ρ_S = |ψ₂|² + |ψ₃|²`. -/
noncomputable def rhoSmall (ψ : X → Fin 4 → ℂ) : X → ℝ := fun x => normSq (ψ x 2) + normSq (ψ x 3)

theorem barPsi_eq (ψ : X → Fin 4 → ℂ) (x : X) : barPsi ψ x = rhoLarge ψ x - rhoSmall ψ x := by
  unfold barPsi rhoLarge rhoSmall diracBar
  simp [Lorentz.gam, Matrix.vecMul, dotProduct, Fin.sum_univ_four, Complex.normSq_apply, Complex.mul_re]
  ring

theorem j0Density_eq_large_add_small (ψ : X → Fin 4 → ℂ) (x : X) :
    j0Density ψ x = rhoLarge ψ x + rhoSmall ψ x := by
  rw [j0Density_eq]
  simp [rhoLarge, rhoSmall, Fin.sum_univ_four]
  ring

/-- **`J⁰ = ψ̄ψ + 2 ρ_S`** at every point, from the split of the spinor into large and small components. -/
theorem j0_eq_barPsi_add (ψ : X → Fin 4 → ℂ) (x : X) : j0Density ψ x = barPsi ψ x + 2 * rhoSmall ψ x := by
  rw [j0Density_eq_large_add_small, barPsi_eq]
  ring

theorem rhoSmall_nonneg (ψ : X → Fin 4 → ℂ) (x : X) : 0 ≤ rhoSmall ψ x :=
  add_nonneg (normSq_nonneg _) (normSq_nonneg _)

theorem rhoLarge_nonneg (ψ : X → Fin 4 → ℂ) (x : X) : 0 ≤ rhoLarge ψ x :=
  add_nonneg (normSq_nonneg _) (normSq_nonneg _)

/-- `J⁰ - ψ̄ψ = 2 ρ_S ≥ 0`. -/
theorem j0_sub_barPsi_nonneg (ψ : X → Fin 4 → ℂ) (x : X) : 0 ≤ j0Density ψ x - barPsi ψ x := by
  rw [j0_eq_barPsi_add]
  linarith [rhoSmall_nonneg ψ x]

/-- **`|ψ̄ψ| ≤ J⁰`**: the selector density bounds the closure scalar. -/
theorem abs_barPsi_le_j0 (ψ : X → Fin 4 → ℂ) (x : X) : |barPsi ψ x| ≤ j0Density ψ x := by
  rw [j0Density_eq_large_add_small, barPsi_eq]
  exact abs_le.2 ⟨by linarith [rhoSmall_nonneg ψ x, rhoLarge_nonneg ψ x], by linarith [rhoSmall_nonneg ψ x]⟩

/-- **`J⁰ = ψ̄ψ` exactly where the small component vanishes.** -/
theorem j0_eq_barPsi_iff (ψ : X → Fin 4 → ℂ) (x : X) : j0Density ψ x = barPsi ψ x ↔ rhoSmall ψ x = 0 := by
  rw [j0_eq_barPsi_add]
  constructor <;> intro h <;> linarith

/-- **The closure scalar is not a density**: the spinor `(0, 0, 1, 0)` has `ψ̄ψ = -1`. -/
theorem barPsi_not_nonneg : ∃ ψ : Unit → Fin 4 → ℂ, barPsi ψ () < 0 := by
  refine ⟨fun _ => ![0, 0, 1, 0], ?_⟩
  rw [barPsi_eq]
  simp [rhoLarge, rhoSmall]

omit [DecidableEq d] in
theorem contDiff_normSq_comp {n : WithTop ℕ∞} {f : (d → ℝ) → ℂ} (hf : ContDiff ℝ n f) :
    ContDiff ℝ n (fun y => normSq (f y)) := by
  have e : (fun y => normSq (f y)) = fun y => (f y).re * (f y).re + (f y).im * (f y).im :=
    funext fun y => normSq_apply _
  rw [e]
  exact ((Complex.reCLM.contDiff.comp hf).mul (Complex.reCLM.contDiff.comp hf)).add
    ((Complex.imCLM.contDiff.comp hf).mul (Complex.imCLM.contDiff.comp hf))

omit [DecidableEq d] in
theorem contDiff_rhoSmall {n : WithTop ℕ∞} {ψ : (d → ℝ) → Fin 4 → ℂ} (hψ : ContDiff ℝ n ψ) :
    ContDiff ℝ n (rhoSmall ψ) :=
  (contDiff_normSq_comp (contDiff_pi.1 hψ 2)).add (contDiff_normSq_comp (contDiff_pi.1 hψ 3))

omit [DecidableEq d] in
theorem contDiff_rhoLarge {n : WithTop ℕ∞} {ψ : (d → ℝ) → Fin 4 → ℂ} (hψ : ContDiff ℝ n ψ) :
    ContDiff ℝ n (rhoLarge ψ) :=
  (contDiff_normSq_comp (contDiff_pi.1 hψ 0)).add (contDiff_normSq_comp (contDiff_pi.1 hψ 1))

omit [DecidableEq d] in
theorem contDiff_barPsi {n : WithTop ℕ∞} {ψ : (d → ℝ) → Fin 4 → ℂ} (hψ : ContDiff ℝ n ψ) :
    ContDiff ℝ n (barPsi ψ) := by
  have e : barPsi ψ = fun y => rhoLarge ψ y - rhoSmall ψ y := funext (barPsi_eq ψ)
  rw [e]
  exact (contDiff_rhoLarge hψ).sub (contDiff_rhoSmall hψ)

end DiracRep

/-! ### Several species with one common rescaling: the residual for the `J⁰` selector -/

section Residual

variable {d S : Type*} [Fintype d] [DecidableEq d] [Fintype S]

theorem gam0_herm : (Lorentz.gam 0)ᴴ = Lorentz.gam 0 := by
  ext i j
  fin_cases i <;> fin_cases j <;> simp [Lorentz.gam, Matrix.conjTranspose_apply]

theorem gam0_sq : Lorentz.gam 0 * Lorentz.gam 0 = 1 := by
  ext i j
  fin_cases i <;> fin_cases j <;> simp [Lorentz.gam, Matrix.mul_apply, Fin.sum_univ_four]

omit [Fintype d] [DecidableEq d] in
theorem re_bil_gam0 (ψ : (d → ℝ) → Fin 4 → ℂ) :
    (fun y => (Gordon.bil (Lorentz.gam 0) 1 ψ y).re) = barPsi ψ := by
  funext y
  simp [Gordon.bil, barPsi]

/-- The closure field `Γ^(2) = Σ_s (m_e/m_s) ψ̄_s ψ_s` built from the closure scalars. It is not a selector: it can be
negative. -/
noncomputable def gammaClosure (me : ℝ) (m : S → ℝ) (ψ : S → (d → ℝ) → Fin 4 → ℂ) : (d → ℝ) → ℝ :=
  gammaField me m fun t => barPsi (ψ t)

omit [Fintype d] [DecidableEq d] in
/-- **`Γ^rel = Γ^(2) + 2 Σ_s (m_e/m_s) ρ_{S,s}`** at every point. -/
theorem gammaRel_eq_gammaClosure_add (me : ℝ) (m : S → ℝ) (ψ : S → (d → ℝ) → Fin 4 → ℂ) (x : d → ℝ) :
    gammaRel me m ψ x = gammaClosure me m ψ x + 2 * ∑ t, (me / m t) * rhoSmall (ψ t) x := by
  unfold gammaRel gammaClosure gammaField
  rw [Finset.mul_sum, ← Finset.sum_add_distrib]
  refine Finset.sum_congr rfl fun t _ => ?_
  show _ * j0Density (ψ t) x = _
  rw [j0_eq_barPsi_add]
  ring

omit [Fintype d] [DecidableEq d] in
/-- **`Γ^(2) ≤ Γ^rel`** for non-negative `m_e` and positive masses. -/
theorem gammaClosure_le_gammaRel (me : ℝ) (m : S → ℝ) (hme : 0 ≤ me) (hm : ∀ t, 0 < m t)
    (ψ : S → (d → ℝ) → Fin 4 → ℂ) (x : d → ℝ) : gammaClosure me m ψ x ≤ gammaRel me m ψ x := by
  rw [gammaRel_eq_gammaClosure_add]
  have : 0 ≤ ∑ t, (me / m t) * rhoSmall (ψ t) x :=
    Finset.sum_nonneg fun t _ => mul_nonneg (div_nonneg hme (hm t).le) (rhoSmall_nonneg _ _)
  linarith

omit [DecidableEq d] in
/-- The derivative of the weighted selector `Γ^rel = Σ_s (m_e/m_s) J⁰_s` along a direction, split into the closure
scalars and the small-component densities. -/
theorem fderiv_gammaRel_apply (me : ℝ) (m : S → ℝ) {ψ : S → (d → ℝ) → Fin 4 → ℂ}
    (hψ : ∀ t, ContDiff ℝ 1 (ψ t)) (x v : d → ℝ) :
    fderiv ℝ (gammaRel me m ψ) x v
      = ∑ t, (me / m t) * (fderiv ℝ (barPsi (ψ t)) x v + 2 * fderiv ℝ (rhoSmall (ψ t)) x v) := by
  have e : gammaRel me m ψ = fun y => ∑ t, (me / m t) * (barPsi (ψ t) y + 2 * rhoSmall (ψ t) y) := by
    funext y
    unfold gammaRel gammaField
    exact Finset.sum_congr rfl fun t _ => by show _ * j0Density (ψ t) y = _; rw [j0_eq_barPsi_add]
  have h : ∀ t ∈ (Finset.univ : Finset S), HasFDerivAt (fun y => (me / m t) * (barPsi (ψ t) y + 2 * rhoSmall (ψ t) y))
      ((me / m t) • (fderiv ℝ (barPsi (ψ t)) x + (2 : ℝ) • fderiv ℝ (rhoSmall (ψ t)) x)) x := fun t _ => by
    have hb := ((contDiff_barPsi (hψ t)).differentiable one_ne_zero x).hasFDerivAt
    have hr := ((contDiff_rhoSmall (hψ t)).differentiable one_ne_zero x).hasFDerivAt
    exact (hb.add (hr.const_mul 2)).const_mul (me / m t)
  rw [e, (HasFDerivAt.fun_sum h).fderiv]
  simp only [_root_.sum_apply, _root_.smul_apply, _root_.add_apply, smul_eq_mul]

omit [DecidableEq d] in
/-- **The closure identity for several species.** Writing `J⁰ = ψ̄ψ + 2 ρ_S` species by species, the weighted sum of the
derivatives of the closure scalars is that of `Γ^rel` minus the weighted derivatives of the small-component densities. -/
theorem closure_residual (me : ℝ) (m : S → ℝ) (hme : me ≠ 0) (hm : ∀ t, m t ≠ 0)
    {ψ : S → (d → ℝ) → Fin 4 → ℂ} (hψ : ∀ t, ContDiff ℝ 1 (ψ t)) (x v : d → ℝ) :
    ∑ t, (1 / (2 * m t)) * fderiv ℝ (barPsi (ψ t)) x v
      = (1 / (2 * me)) * fderiv ℝ (gammaRel me m ψ) x v
        - ∑ t, (1 / m t) * fderiv ℝ (rhoSmall (ψ t)) x v := by
  rw [fderiv_gammaRel_apply me m hψ x v, Finset.mul_sum, ← Finset.sum_sub_distrib]
  refine Finset.sum_congr rfl fun t _ => ?_
  have := hm t
  field_simp
  ring

/-- **The normal component of the amplitude boundary current** of the second-order action on the closure scalar, for a
direction `v` that has no time component (`g_μ = -1` where `v_μ ≠ 0`): `-(ε/2m) ∂_v (ψ̄ψ)`. -/
theorem normal_component_amplitude (sg : d → ℝ) (A : d → (d → ℝ) → ℝ) (q m : ℝ) (v : d → ℝ)
    (hsg : ∀ μ, v μ ≠ 0 → sg μ = -1) (ε : (d → ℝ) → ℝ) {ψ : (d → ℝ) → Fin 4 → ℂ} (x : d → ℝ)
    (hψ : DifferentiableAt ℝ ψ x) :
    ∑ μ, v μ * (boundary2 (Lorentz.gam 0) sg A q m ψ (fun y => (ε y : ℂ) • ψ y) μ x).re
      = -(ε x / (2 * m)) * fderiv ℝ (barPsi ψ) x v := by
  have h1 : ∀ μ, (boundary2 (Lorentz.gam 0) sg A q m ψ (fun y => (ε y : ℂ) • ψ y) μ x).re
      = (1 / (2 * m)) * sg μ * ε x * fderiv ℝ (barPsi ψ) x (Pi.single μ 1) := by
    intro μ
    rw [boundary2_amplitude_re (Lorentz.gam 0) sg A q m ε x μ hψ, re_bil_gam0]
  rw [fderiv_apply_eq_sum (barPsi ψ) x v, Finset.mul_sum]
  refine Finset.sum_congr rfl fun μ _ => ?_
  rw [h1 μ]
  by_cases hv : v μ = 0
  · simp [hv]
  · rw [hsg μ hv]
    field_simp

/-- **The residual of closure for the `J⁰` selector.** Let the species `t` have four-component fields `ψ t`, masses
`m t`, charges `q t` and the common potential `A`, and let one real function `ε` rescale all amplitudes. Along a
direction `v` without time component, at a point where `Γ^rel = Σ_s (m_e/m_s) J⁰_s` has zero derivative, the total
normal component of the amplitude boundary current of the second-order action is exactly
`ε Σ_s m_s⁻¹ ∂_v ρ_{S,s}`, the weighted derivative of the small-component densities. -/
theorem residual_on_zero_flux (me : ℝ) (m q : S → ℝ) (hme : me ≠ 0) (hm : ∀ t, m t ≠ 0) (sg : d → ℝ)
    (A : d → (d → ℝ) → ℝ) (v : d → ℝ) (hsg : ∀ μ, v μ ≠ 0 → sg μ = -1) (ε : (d → ℝ) → ℝ)
    {ψ : S → (d → ℝ) → Fin 4 → ℂ} (hψ : ∀ t, ContDiff ℝ 1 (ψ t)) (x : d → ℝ)
    (h0 : fderiv ℝ (gammaRel me m ψ) x v = 0) :
    ∑ t, ∑ μ, v μ * (boundary2 (Lorentz.gam 0) sg A (q t) (m t) (ψ t) (fun y => (ε y : ℂ) • ψ t y) μ x).re
      = ε x * ∑ t, (1 / m t) * fderiv ℝ (rhoSmall (ψ t)) x v := by
  have h := closure_residual me m hme hm hψ x v
  rw [h0, mul_zero, zero_sub] at h
  have e : ∀ t, ∑ μ, v μ * (boundary2 (Lorentz.gam 0) sg A (q t) (m t) (ψ t) (fun y => (ε y : ℂ) • ψ t y) μ x).re
      = -(ε x) * ((1 / (2 * m t)) * fderiv ℝ (barPsi (ψ t)) x v) := by
    intro t
    rw [normal_component_amplitude sg A (q t) (m t) v hsg ε x ((hψ t).differentiable one_ne_zero x)]
    ring
  simp only [e]
  rw [← Finset.mul_sum, h]
  ring

end Residual

end QtaimProofs.GammaMCRel
