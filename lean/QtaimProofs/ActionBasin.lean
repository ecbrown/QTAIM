/-
Copyright (C) 2026 Eric C. Brown.

The regions that the action closes, for regions of any shape.

`ActionSelection.lean` works on boxes. An atom is not a box: its surface is curved, may have edges, and can reach infinity.
Here the condition is written over the volume, `∫_Ω div (ε J) = 0` for every test function `ε`, so that no surface, no normal
and no smoothness of the boundary is needed. For a region with a smooth boundary it is the flux of `ε J` through the surface.

* `gradient_closed_of_invariant`: the gradient form closes every region that no gradient path enters or leaves.
* `gradient_closed_basin`: so it closes every atomic basin of the density, whatever its shape.
* `dirac_every_region_closed`: the first-order Dirac form closes every set. It cannot tell an atom from any other region.

Not here: which other regions the gradient form closes. On boxes this is `schrodinger_representatives_disagree`, and for any shape
`ClosedRegions.lean`.
-/
import QtaimProofs.BasinIntZeroFlux
import QtaimProofs.GammaMCRelDirac

open Matrix Complex ComplexConjugate MeasureTheory Filter Set
open QtaimProofs QtaimProofs.Action QtaimProofs.GammaMCRel QtaimProofs.Basins QtaimProofs.BasinInt

namespace QtaimProofs.ActionBasin

/-- A region is closed for the gradient form under real local rescalings: the integral of `div (ε ∇ρ)` over it is zero for
every once continuously differentiable `ε` that vanishes far away. -/
def GradientClosed {n : ℕ} (ρ : (Fin n → ℝ) → ℝ) (Ω : Set (Fin n → ℝ)) : Prop :=
  ∀ ε : (Fin n → ℝ) → ℝ, ContDiff ℝ 1 ε → HasCompactSupport ε →
    ∫ x in Ω, BasinInt.divg (fun y => ε y • gradient ρ y) x = 0

/-- The divergence of a once continuously differentiable field with compact support is integrable. -/
theorem integrable_divg {n : ℕ} {w : (Fin n → ℝ) → (Fin n → ℝ)} (hw : ContDiff ℝ 1 w) (cs : HasCompactSupport w) :
    Integrable (BasinInt.divg w) := by
  have c : Continuous (fderiv ℝ w) := hw.continuous_fderiv one_ne_zero
  refine Continuous.integrable_of_hasCompactSupport ?_ ?_
  · unfold BasinInt.divg
    fun_prop
  · refine (cs.fderiv ℝ).mono fun x hx => ?_
    rw [Function.mem_support] at hx ⊢
    intro h0
    apply hx
    simp [BasinInt.divg, h0]

/-- **A region that no gradient path enters or leaves is closed.** Nothing is asked of its boundary. -/
theorem gradient_closed_of_invariant {n : ℕ} {ρ : (Fin n → ℝ) → ℝ} (h : Tame (gradient ρ)) {Ω : Set (Fin n → ℝ)}
    (mΩ : MeasurableSet Ω) (inv : Invariant (gradient ρ) Ω) : GradientClosed ρ Ω := by
  intro ε cε sε
  have cw : ContDiff ℝ 1 (fun y => ε y • gradient ρ y) := cε.smul h.smooth
  have sw : HasCompactSupport (fun y => ε y • gradient ρ y) := sε.smul_right
  exact setIntegral_divg_smul_eq_zero h mΩ inv cε
    (integrableOn_weight (cw.continuous.integrable_of_hasCompactSupport sw).integrableOn)
    (integrable_divg cw sw).integrableOn

/-- **Every atomic basin is closed under real rescalings for the gradient form**, whatever the shape of its surface. -/
theorem gradient_closed_basin {n : ℕ} {ρ : (Fin n → ℝ) → ℝ} (h : Tame (gradient ρ)) (a : Fin n → ℝ) :
    GradientClosed ρ (basin (gradient ρ) a) :=
  gradient_closed_of_invariant h (measurableSet_basin h.smooth a) (invariant_basin h a)

/-- A union of countably many basins, a functional group for example, is closed too. -/
theorem gradient_closed_group {n : ℕ} {ρ : (Fin n → ℝ) → ℝ} (h : Tame (gradient ρ)) {I : Type*} [Countable I]
    (a : I → (Fin n → ℝ)) : GradientClosed ρ (⋃ i, basin (gradient ρ) (a i)) :=
  gradient_closed_of_invariant h (MeasurableSet.iUnion fun i => measurableSet_basin h.smooth (a i))
    (invariant_iUnion fun i => invariant_basin h (a i))

variable {s : Type*} [Fintype s] {n : ℕ}

/-- A region is closed for the first-order Dirac form under real local rescalings: the integral over it of the divergence of
the boundary current of `δψ = ε ψ` is zero for every `ε`. -/
def DiracRegionClosed (γ0 : Matrix s s ℂ) (γ : Fin n → Matrix s s ℂ) (ψ : (Fin n → ℝ) → s → ℂ) (Ω : Set (Fin n → ℝ)) : Prop :=
  ∀ ε : (Fin n → ℝ) → ℝ,
    ∫ x in Ω, ∑ μ, fderiv ℝ (boundaryCurrent γ0 γ ψ (fun y => (ε y : ℂ) • ψ y) μ) x (Pi.single μ 1) = 0

/-- **The first-order Dirac form closes every set.** Its boundary current for a real rescaling is zero at every point, so the
shape, the size and the place of the region do not matter. -/
theorem dirac_every_region_closed (γ0 : Matrix s s ℂ) (γ : Fin n → Matrix s s ℂ) (ψ : (Fin n → ℝ) → s → ℂ)
    (Ω : Set (Fin n → ℝ)) : DiracRegionClosed γ0 γ ψ Ω := by
  intro ε
  refine setIntegral_eq_zero_of_forall_eq_zero fun x _ => Finset.sum_eq_zero fun μ _ => ?_
  rw [boundaryCurrent_local_rescaling_fun γ0 γ ψ ε μ]
  simp

end QtaimProofs.ActionBasin
