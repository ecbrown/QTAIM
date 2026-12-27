/-
The first-order Dirac form and a common real local rescaling (loose end L1 of the register for `Gamma_MC^rel`).

For the symmetrised first-order density `lag` of `DiracRegionalAction` and a real function `f` of position, the rescaled
field `f ψ` has the density `f² lag ψ` exactly: the terms in the derivatives of `f` cancel pointwise
(`lag_real_smul`). Consequently the linearised density along `δψ = f ψ` is `2 f lag ψ` (`linearised_real_smul`), a pure
bulk term, and the boundary current `(i/2)(ψ̄ γ^μ η - η̄ γ^μ ψ)` of that variation is zero at every point
(`boundaryCurrent_local_rescaling`), so its flux through every box vanishes and its divergence vanishes
(`flux_boundaryCurrent_local_rescaling`, `divergence_boundaryCurrent_local_rescaling`). For a family of regions of a
compact set on which the density vanishes the first variation of the regional action is zero
(`regional_rescaling_variation_zero`), whatever the regions are. The same holds for several species with one common
real function (`sum_boundaryCurrent_common_rescaling`).

This is the formal content of the statement that closure under real rescalings asks nothing of any region when the
action is the first-order Dirac form: the closure condition is vacuous there. The constant-multiple case of the pointwise
statement is `Jet.dirac_amplitude_row`, which this file extends to a function `f` of position.
It says nothing about the second-order (Pauli) reduction, where the real rescaling does leave a boundary term
(`GammaMCRelPauli`, `GammaMCRelSpecies`).
-/
import QtaimProofs.JetRows

open Matrix Complex ComplexConjugate MeasureTheory Filter Set
open scoped Topology symmDiff
open QtaimProofs QtaimProofs.Action

namespace QtaimProofs.GammaMCRel

variable {d s : Type*} [Fintype d] [Fintype s]

/-- The Dirac adjoint of a real multiple is the real multiple of the adjoint. -/
theorem diracBar_real_smul (γ0 : Matrix s s ℂ) (r : ℝ) (v : s → ℂ) :
    diracBar γ0 ((r : ℂ) • v) = (r : ℂ) • diracBar γ0 v := by
  unfold diracBar
  rw [star_smul, smul_vecMul, Complex.star_def, conj_ofReal]

/-- The adjoint of a real combination of two spinors. -/
theorem diracBar_real_combo (γ0 : Matrix s s ℂ) (c e : ℝ) (u v : s → ℂ) :
    diracBar γ0 ((c : ℂ) • u + (e : ℂ) • v) = (c : ℂ) • diracBar γ0 u + (e : ℂ) • diracBar γ0 v := by
  unfold diracBar
  rw [star_add, star_smul, star_smul, add_vecMul, smul_vecMul, smul_vecMul, Complex.star_def, conj_ofReal,
    conj_ofReal]

/-- **Scaling of the first-order density at a point.** If the spinor and its row are multiplied by real numbers `c₁`,
`c₂` and their derivatives pick up the terms `e₁ μ`, `e₂ μ` times the undifferentiated spinor and row, the density is
`c₁ c₂` times the old one plus a term in `c₂ e₁ μ - c₁ e₂ μ`. -/
theorem diracLagrangian_scale (γ : d → Matrix s s ℂ) (A : d → ℝ) (q m : ℝ) (ψ : s → ℂ) (dψ : d → s → ℂ)
    (φ : s → ℂ) (dφ : d → s → ℂ) (c₁ c₂ : ℝ) (e₁ e₂ : d → ℝ) :
    diracLagrangian γ A q m ((c₁ : ℂ) • ψ) (fun μ => (c₁ : ℂ) • dψ μ + (e₁ μ : ℂ) • ψ)
        ((c₂ : ℂ) • φ) (fun μ => (c₂ : ℂ) • dφ μ + (e₂ μ : ℂ) • φ)
      = ((c₁ * c₂ : ℝ) : ℂ) * diracLagrangian γ A q m ψ dψ φ dφ
        + (I / 2) * ∑ μ, ((c₂ * e₁ μ - c₁ * e₂ μ : ℝ) : ℂ) * (φ ⬝ᵥ (γ μ *ᵥ ψ)) := by
  have k : ∀ μ, (((c₂ : ℂ) • φ) ⬝ᵥ (γ μ *ᵥ ((c₁ : ℂ) • dψ μ + (e₁ μ : ℂ) • ψ))
        - ((c₂ : ℂ) • dφ μ + (e₂ μ : ℂ) • φ) ⬝ᵥ (γ μ *ᵥ ((c₁ : ℂ) • ψ)))
      = ((c₁ * c₂ : ℝ) : ℂ) * (φ ⬝ᵥ (γ μ *ᵥ dψ μ) - dφ μ ⬝ᵥ (γ μ *ᵥ ψ))
        + ((c₂ * e₁ μ - c₁ * e₂ μ : ℝ) : ℂ) * (φ ⬝ᵥ (γ μ *ᵥ ψ)) := by
    intro μ
    simp only [mulVec_add, mulVec_smul, add_dotProduct, dotProduct_add, smul_dotProduct, dotProduct_smul,
      smul_eq_mul, ofReal_mul, ofReal_sub]
    ring
  have p : ∀ μ, ((q * A μ : ℝ) : ℂ) * (((c₂ : ℂ) • φ) ⬝ᵥ (γ μ *ᵥ ((c₁ : ℂ) • ψ)))
      = ((c₁ * c₂ : ℝ) : ℂ) * (((q * A μ : ℝ) : ℂ) * (φ ⬝ᵥ (γ μ *ᵥ ψ))) := by
    intro μ
    simp only [mulVec_smul, smul_dotProduct, dotProduct_smul, smul_eq_mul, ofReal_mul]
    ring
  have mm : (m : ℂ) * (((c₂ : ℂ) • φ) ⬝ᵥ ((c₁ : ℂ) • ψ)) = ((c₁ * c₂ : ℝ) : ℂ) * ((m : ℂ) * (φ ⬝ᵥ ψ)) := by
    simp only [smul_dotProduct, dotProduct_smul, smul_eq_mul, ofReal_mul]
    ring
  unfold diracLagrangian
  rw [Finset.sum_congr rfl fun μ _ => k μ, Finset.sum_congr rfl fun μ _ => p μ, mm]
  simp only [Finset.sum_add_distrib, ← Finset.mul_sum, Finset.sum_sub_distrib]
  ring

/-- The column spinor and its derivatives scaled, the row left alone. -/
theorem diracLagrangian_scale_col (γ : d → Matrix s s ℂ) (A : d → ℝ) (q m : ℝ) (ψ : s → ℂ) (dψ : d → s → ℂ)
    (φ : s → ℂ) (dφ : d → s → ℂ) (c : ℝ) (e : d → ℝ) :
    diracLagrangian γ A q m ((c : ℂ) • ψ) (fun μ => (c : ℂ) • dψ μ + (e μ : ℂ) • ψ) φ dφ
      = (c : ℂ) * diracLagrangian γ A q m ψ dψ φ dφ + (I / 2) * ∑ μ, (e μ : ℂ) * (φ ⬝ᵥ (γ μ *ᵥ ψ)) := by
  have k : ∀ μ, (φ ⬝ᵥ (γ μ *ᵥ ((c : ℂ) • dψ μ + (e μ : ℂ) • ψ)) - dφ μ ⬝ᵥ (γ μ *ᵥ ((c : ℂ) • ψ)))
      = (c : ℂ) * (φ ⬝ᵥ (γ μ *ᵥ dψ μ) - dφ μ ⬝ᵥ (γ μ *ᵥ ψ)) + (e μ : ℂ) * (φ ⬝ᵥ (γ μ *ᵥ ψ)) := by
    intro μ
    simp only [mulVec_add, mulVec_smul, dotProduct_add, dotProduct_smul, smul_eq_mul]
    ring
  have p : ∀ μ, ((q * A μ : ℝ) : ℂ) * (φ ⬝ᵥ (γ μ *ᵥ ((c : ℂ) • ψ)))
      = (c : ℂ) * (((q * A μ : ℝ) : ℂ) * (φ ⬝ᵥ (γ μ *ᵥ ψ))) := by
    intro μ
    simp only [mulVec_smul, dotProduct_smul, smul_eq_mul]
    ring
  have mm : (m : ℂ) * (φ ⬝ᵥ ((c : ℂ) • ψ)) = (c : ℂ) * ((m : ℂ) * (φ ⬝ᵥ ψ)) := by
    simp only [dotProduct_smul, smul_eq_mul]
    ring
  unfold diracLagrangian
  rw [Finset.sum_congr rfl fun μ _ => k μ, Finset.sum_congr rfl fun μ _ => p μ, mm]
  simp only [Finset.sum_add_distrib, ← Finset.mul_sum]
  ring

/-- The row and its derivatives scaled, the column spinor left alone. -/
theorem diracLagrangian_scale_row (γ : d → Matrix s s ℂ) (A : d → ℝ) (q m : ℝ) (ψ : s → ℂ) (dψ : d → s → ℂ)
    (φ : s → ℂ) (dφ : d → s → ℂ) (c : ℝ) (e : d → ℝ) :
    diracLagrangian γ A q m ψ dψ ((c : ℂ) • φ) (fun μ => (c : ℂ) • dφ μ + (e μ : ℂ) • φ)
      = (c : ℂ) * diracLagrangian γ A q m ψ dψ φ dφ - (I / 2) * ∑ μ, (e μ : ℂ) * (φ ⬝ᵥ (γ μ *ᵥ ψ)) := by
  have k : ∀ μ, (((c : ℂ) • φ) ⬝ᵥ (γ μ *ᵥ dψ μ) - ((c : ℂ) • dφ μ + (e μ : ℂ) • φ) ⬝ᵥ (γ μ *ᵥ ψ))
      = (c : ℂ) * (φ ⬝ᵥ (γ μ *ᵥ dψ μ) - dφ μ ⬝ᵥ (γ μ *ᵥ ψ)) - (e μ : ℂ) * (φ ⬝ᵥ (γ μ *ᵥ ψ)) := by
    intro μ
    simp only [add_dotProduct, smul_dotProduct, smul_eq_mul]
    ring
  have p : ∀ μ, ((q * A μ : ℝ) : ℂ) * (((c : ℂ) • φ) ⬝ᵥ (γ μ *ᵥ ψ))
      = (c : ℂ) * (((q * A μ : ℝ) : ℂ) * (φ ⬝ᵥ (γ μ *ᵥ ψ))) := by
    intro μ
    simp only [smul_dotProduct, smul_eq_mul]
    ring
  have mm : (m : ℂ) * (((c : ℂ) • φ) ⬝ᵥ ψ) = (c : ℂ) * ((m : ℂ) * (φ ⬝ᵥ ψ)) := by
    simp only [smul_dotProduct, smul_eq_mul]
    ring
  unfold diracLagrangian
  rw [Finset.sum_congr rfl fun μ _ => k μ, Finset.sum_congr rfl fun μ _ => p μ, mm]
  simp only [Finset.sum_sub_distrib, ← Finset.mul_sum]
  ring

section Fields

variable [DecidableEq d]

/-- The product rule for the spinor derivatives of `f ψ`, with `f` a real function. -/
theorem spinorPartial_real_smul (f : (d → ℝ) → ℝ) (ψ : (d → ℝ) → s → ℂ) (x : d → ℝ)
    (hf : DifferentiableAt ℝ f x) (hψ : DifferentiableAt ℝ ψ x) (μ : d) :
    spinorPartial (fun y => (f y : ℂ) • ψ y) x μ
      = (f x : ℂ) • spinorPartial ψ x μ + ((fderiv ℝ f x (Pi.single μ 1) : ℝ) : ℂ) • ψ x := by
  have e : (fun y => (f y : ℂ) • ψ y) = fun y => f y • ψ y := by
    funext y
    ext i
    simp [Complex.real_smul]
  unfold spinorPartial
  rw [e, fderiv_fun_smul hf hψ]
  ext i
  simp [Complex.real_smul]

/-- The density `crossL` with the column spinor multiplied by a real function: the derivative terms of `f` stay. -/
theorem crossL_real_smul_right (γ0 : Matrix s s ℂ) (γ : d → Matrix s s ℂ) (A : d → (d → ℝ) → ℝ) (q m : ℝ)
    (ψ : (d → ℝ) → s → ℂ) (f : (d → ℝ) → ℝ) (x : d → ℝ) (hf : DifferentiableAt ℝ f x)
    (hψ : DifferentiableAt ℝ ψ x) :
    crossL γ0 γ A q m ψ (fun y => (f y : ℂ) • ψ y) x
      = (f x : ℂ) * lag γ0 γ A q m ψ x
        + (I / 2) * ∑ μ, ((fderiv ℝ f x (Pi.single μ 1) : ℝ) : ℂ) * (diracBar γ0 (ψ x) ⬝ᵥ (γ μ *ᵥ ψ x)) := by
  have e : spinorPartial (fun y => (f y : ℂ) • ψ y) x
      = fun μ => (f x : ℂ) • spinorPartial ψ x μ + ((fderiv ℝ f x (Pi.single μ 1) : ℝ) : ℂ) • ψ x :=
    funext fun μ => spinorPartial_real_smul f ψ x hf hψ μ
  unfold crossL lag
  rw [e]
  exact diracLagrangian_scale_col γ (fun ν => A ν x) q m (ψ x) (spinorPartial ψ x) (diracBar γ0 (ψ x))
    (fun ν => diracBar γ0 (spinorPartial ψ x ν)) (f x) (fun μ => fderiv ℝ f x (Pi.single μ 1))

/-- The density `crossL` with the row spinor multiplied by a real function. -/
theorem crossL_real_smul_left (γ0 : Matrix s s ℂ) (γ : d → Matrix s s ℂ) (A : d → (d → ℝ) → ℝ) (q m : ℝ)
    (ψ : (d → ℝ) → s → ℂ) (f : (d → ℝ) → ℝ) (x : d → ℝ) (hf : DifferentiableAt ℝ f x)
    (hψ : DifferentiableAt ℝ ψ x) :
    crossL γ0 γ A q m (fun y => (f y : ℂ) • ψ y) ψ x
      = (f x : ℂ) * lag γ0 γ A q m ψ x
        - (I / 2) * ∑ μ, ((fderiv ℝ f x (Pi.single μ 1) : ℝ) : ℂ) * (diracBar γ0 (ψ x) ⬝ᵥ (γ μ *ᵥ ψ x)) := by
  have e : spinorPartial (fun y => (f y : ℂ) • ψ y) x
      = fun μ => (f x : ℂ) • spinorPartial ψ x μ + ((fderiv ℝ f x (Pi.single μ 1) : ℝ) : ℂ) • ψ x :=
    funext fun μ => spinorPartial_real_smul f ψ x hf hψ μ
  unfold crossL lag
  simp only [e, diracBar_real_smul, diracBar_real_combo]
  exact diracLagrangian_scale_row γ (fun ν => A ν x) q m (ψ x) (spinorPartial ψ x) (diracBar γ0 (ψ x))
    (fun ν => diracBar γ0 (spinorPartial ψ x ν)) (f x) (fun μ => fderiv ℝ f x (Pi.single μ 1))

/-- **The derivative terms of a real rescaling cancel.** The first-order density of `f ψ` is `f²` times that of `ψ`,
exactly and at every point where `f` and `ψ` are differentiable. No equation is used. -/
theorem lag_real_smul (γ0 : Matrix s s ℂ) (γ : d → Matrix s s ℂ) (A : d → (d → ℝ) → ℝ) (q m : ℝ)
    (ψ : (d → ℝ) → s → ℂ) (f : (d → ℝ) → ℝ) (x : d → ℝ) (hf : DifferentiableAt ℝ f x)
    (hψ : DifferentiableAt ℝ ψ x) :
    lag γ0 γ A q m (fun y => (f y : ℂ) • ψ y) x = ((f x : ℝ) : ℂ) ^ 2 * lag γ0 γ A q m ψ x := by
  have e : spinorPartial (fun y => (f y : ℂ) • ψ y) x
      = fun μ => (f x : ℂ) • spinorPartial ψ x μ + ((fderiv ℝ f x (Pi.single μ 1) : ℝ) : ℂ) • ψ x :=
    funext fun μ => spinorPartial_real_smul f ψ x hf hψ μ
  unfold lag crossL
  simp only [e, diracBar_real_smul, diracBar_real_combo]
  rw [diracLagrangian_scale γ (fun ν => A ν x) q m (ψ x) (spinorPartial ψ x) (diracBar γ0 (ψ x))
    (fun ν => diracBar γ0 (spinorPartial ψ x ν)) (f x) (f x) (fun μ => fderiv ℝ f x (Pi.single μ 1))
    (fun μ => fderiv ℝ f x (Pi.single μ 1))]
  simp [sq]

/-- **The linearised density along `δψ = f ψ` is a bulk term.** It is `2 f` times the density of `ψ`; the derivatives of
`f` do not appear. -/
theorem linearised_real_smul (γ0 : Matrix s s ℂ) (γ : d → Matrix s s ℂ) (A : d → (d → ℝ) → ℝ) (q m : ℝ)
    (ψ : (d → ℝ) → s → ℂ) (f : (d → ℝ) → ℝ) (x : d → ℝ) (hf : DifferentiableAt ℝ f x)
    (hψ : DifferentiableAt ℝ ψ x) :
    linearised γ0 γ A q m ψ (fun y => (f y : ℂ) • ψ y) x = 2 * (f x : ℂ) * lag γ0 γ A q m ψ x := by
  unfold linearised
  rw [crossL_real_smul_right γ0 γ A q m ψ f x hf hψ, crossL_real_smul_left γ0 γ A q m ψ f x hf hψ]
  ring

omit [Fintype d] [DecidableEq d] in
/-- **No boundary current for a real rescaling.** For `δψ = f ψ` with `f` real, the boundary current
`(i/2)(ψ̄ γ^μ η - η̄ γ^μ ψ)` is zero at every point, off shell as well as on, whatever the derivatives of `f` are. The
case of a constant `f` is `Jet.dirac_amplitude_row`. -/
theorem boundaryCurrent_local_rescaling (γ0 : Matrix s s ℂ) (γ : d → Matrix s s ℂ) (ψ : (d → ℝ) → s → ℂ)
    (f : (d → ℝ) → ℝ) (μ : d) (x : d → ℝ) :
    boundaryCurrent γ0 γ ψ (fun y => (f y : ℂ) • ψ y) μ x = 0 :=
  Jet.dirac_amplitude_row γ0 γ ψ (f x) μ x

omit [Fintype d] [DecidableEq d] in
/-- The boundary current of a real rescaling is the zero function. -/
theorem boundaryCurrent_local_rescaling_fun (γ0 : Matrix s s ℂ) (γ : d → Matrix s s ℂ) (ψ : (d → ℝ) → s → ℂ)
    (f : (d → ℝ) → ℝ) (μ : d) :
    boundaryCurrent γ0 γ ψ (fun y => (f y : ℂ) • ψ y) μ = fun _ => 0 :=
  funext fun x => boundaryCurrent_local_rescaling γ0 γ ψ f μ x

/-- The divergence of the boundary current of a real rescaling is zero. -/
theorem divergence_boundaryCurrent_local_rescaling (γ0 : Matrix s s ℂ) (γ : d → Matrix s s ℂ)
    (ψ : (d → ℝ) → s → ℂ) (f : (d → ℝ) → ℝ) (x : d → ℝ) :
    ∑ μ, fderiv ℝ (boundaryCurrent γ0 γ ψ (fun y => (f y : ℂ) • ψ y) μ) x (Pi.single μ 1) = 0 := by
  simp only [boundaryCurrent_local_rescaling_fun, fderiv_fun_const, Pi.zero_apply, zero_apply,
    Finset.sum_const_zero]

/-- **The first variation along a real rescaling is the equations contracted with the variation, and nothing else.**
Off shell, the linearised first-order density along `δψ = f ψ` is the Dirac equation and its adjoint contracted with
`δψ`; the divergence of the boundary current, which `linearised_eq` adds in general, is zero. -/
theorem linearised_rescaling_eq_equations (γ0 : Matrix s s ℂ) (γ : d → Matrix s s ℂ) (A : d → (d → ℝ) → ℝ)
    (q m : ℝ) (ψ : (d → ℝ) → s → ℂ) (f : (d → ℝ) → ℝ) (x : d → ℝ) (hf : DifferentiableAt ℝ f x)
    (hψ : DifferentiableAt ℝ ψ x) :
    linearised γ0 γ A q m ψ (fun y => (f y : ℂ) • ψ y) x
      = diracBar γ0 ((f x : ℂ) • ψ x) ⬝ᵥ diracOp γ (fun ν => A ν x) q m (ψ x) (spinorPartial ψ x)
        + adjointOp γ (fun ν => A ν x) q m (diracBar γ0 (ψ x)) (fun ν => diracBar γ0 (spinorPartial ψ x ν))
          ⬝ᵥ ((f x : ℂ) • ψ x) := by
  have hη : DifferentiableAt ℝ (fun y => (f y : ℂ) • ψ y) x :=
    ((Complex.ofRealCLM.differentiableAt.comp x hf).smul hψ)
  rw [linearised_eq γ0 γ A q m ψ _ x hψ hη, divergence_boundaryCurrent_local_rescaling, add_zero]

omit [DecidableEq d] in
/-- **The phase row for a function of position.** For `δψ = -i f ψ` the boundary current is `f` times the Dirac current:
this is the channel that carries the current, and it is not asked to vanish. -/
theorem boundaryCurrent_local_phase (γ0 : Matrix s s ℂ) (γ : d → Matrix s s ℂ) (ψ : (d → ℝ) → s → ℂ)
    (f : (d → ℝ) → ℝ) (μ : d) (x : d → ℝ) :
    boundaryCurrent γ0 γ ψ (fun y => (-I * (f y : ℂ)) • ψ y) μ x = (f x : ℂ) * diracCurrent γ0 γ ψ μ x := by
  have e : (fun y => (-I * (f y : ℂ)) • ψ y) = fun y => (-I) • ((f y : ℂ) • ψ y) := by
    funext y
    rw [smul_smul]
  rw [e, boundaryCurrent_generator]
  unfold diracCurrent
  simp only [diracBar_real_smul, mulVec_smul, dotProduct_smul, smul_dotProduct, smul_eq_mul]
  ring

omit [Fintype d] [DecidableEq d] in
/-- **A common real function for several species.** The boundary currents of the species add to zero because each is
zero. -/
theorem sum_boundaryCurrent_common_rescaling {S : Type*} [Fintype S] (γ0 : S → Matrix s s ℂ)
    (γ : S → d → Matrix s s ℂ) (ψ : S → (d → ℝ) → s → ℂ) (f : (d → ℝ) → ℝ) (μ : d) (x : d → ℝ) :
    ∑ t, boundaryCurrent (γ0 t) (γ t) (ψ t) (fun y => (f y : ℂ) • ψ t y) μ x = 0 :=
  Finset.sum_eq_zero fun t _ => boundaryCurrent_local_rescaling (γ0 t) (γ t) (ψ t) f μ x

/-- **No region is asked for anything.** Let the density of `ψ` vanish on a compact set `K` (as it does where `ψ` solves
the Dirac equation) and let `Ω ε ⊆ K` be any measurable family continuous at `0` in measure. Then the derivative at `0`
of the regional action of `ψ + ε f ψ` is zero, for every real `f` once continuously differentiable. -/
theorem regional_rescaling_variation_zero (γ0 : Matrix s s ℂ) (γ : d → Matrix s s ℂ) (A : d → (d → ℝ) → ℝ)
    (q m : ℝ) (F1_A : ∀ ν, Continuous (A ν)) (ψ : (d → ℝ) → s → ℂ) (f : (d → ℝ) → ℝ)
    (F1_psi : ContDiff ℝ 1 ψ) (F1_f : ContDiff ℝ 1 f) (K : Set (d → ℝ)) (hK : IsCompact K)
    (Ω : ℝ → Set (d → ℝ)) (meas : ∀ ε, MeasurableSet (Ω ε)) (sub : ∀ ε, Ω ε ⊆ K)
    (cont : Tendsto (fun ε => volume (Ω ε ∆ Ω 0)) (𝓝 0) (𝓝 0))
    (onshell : ∀ x ∈ K, lag γ0 γ A q m ψ x = 0) :
    HasDerivAt (fun ε => ∫ x in Ω ε, lag γ0 γ A q m (varied ψ (fun y => (f y : ℂ) • ψ y) ε) x) 0 0 := by
  have F1_eta : ContDiff ℝ 1 (fun y => (f y : ℂ) • ψ y) := (Complex.ofRealCLM.contDiff.comp F1_f).smul F1_psi
  have h := regional_action_derivative_of_vanishing γ0 γ A q m F1_A ψ _ F1_psi F1_eta K hK Ω meas sub cont onshell
  have z : ∫ x in Ω 0, linearised γ0 γ A q m ψ (fun y => (f y : ℂ) • ψ y) x = 0 := by
    rw [setIntegral_congr_fun (meas 0) (g := fun _ => (0 : ℂ)) fun x hx => ?_]
    · simp
    · simp only
      rw [linearised_real_smul γ0 γ A q m ψ f x (F1_f.differentiable one_ne_zero x)
        (F1_psi.differentiable one_ne_zero x), onshell x (sub 0 hx), mul_zero]
  rwa [z] at h

end Fields

/-- **A box: the first variation is a bulk term and the boundary flux is zero.** -/
theorem flux_boundaryCurrent_local_rescaling {n : ℕ} (γ0 : Matrix s s ℂ) (γ : Fin (n + 1) → Matrix s s ℂ)
    (ψ : (Fin (n + 1) → ℝ) → s → ℂ) (f : (Fin (n + 1) → ℝ) → ℝ) (a b : Fin (n + 1) → ℝ) :
    flux a b (boundaryCurrent γ0 γ ψ (fun y => (f y : ℂ) • ψ y)) = 0 := by
  unfold flux
  simp only [boundaryCurrent_local_rescaling_fun, integral_zero, sub_self, Finset.sum_const_zero]

end QtaimProofs.GammaMCRel
