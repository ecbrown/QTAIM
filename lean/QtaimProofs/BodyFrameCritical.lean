/-
A rotation-invariant density has no isolated critical point off the origin (loose end L8 of the register for
`Gamma_MC^rel`; the formal reason that the body frame is required).

`E` is a finite-dimensional real inner product space of dimension at least two (three-space is the case of interest).
A real function `ρ` on `E` is *rotation invariant* when `ρ (R x) = ρ x` for every linear isometry `R` of determinant one.
Then:

* two vectors of the same norm are joined by such a rotation (`exists_rotation_of_norm_eq`: a reflection taking one to the
  other, followed by a reflection that fixes the second and a vector orthogonal to it), so `ρ` depends on the norm only
  (`rotationInvariant_radial`; Mathlib's `Function.isRadial_iff_comp_linearIsometryEquiv` is the statement for all
  isometries);
* for a differentiable `ρ`, the gradient at `R x` is the gradient at `x` turned by `R`, so the critical points of `ρ`
  are carried to critical points by every rotation (`fderiv_eq_zero_rotation`), and a critical point `x` makes the whole
  sphere of radius `‖x‖` critical (`sphere_subset_critical`);
* hence the critical set off the origin is a union of spheres (`critical_eq_iUnion_sphere`), and no critical point
  `x ≠ 0` is isolated (`accPt_critical`): every neighbourhood of `x` holds another critical point of `ρ`.

A rotationally averaged density of a molecule (the lab-frame density of a freely rotating state) is of this kind, so its
critical points off the origin form spheres, not isolated points, and no partition into basins of isolated maxima, bond
critical points and rings can be read from it: the body frame must be named. This file proves the statement for a given
rotation-invariant `ρ`; it does not construct the average of a state, and it says nothing about the origin.
-/
import Mathlib.Analysis.InnerProductSpace.Projection.Reflection
import Mathlib.Analysis.InnerProductSpace.Projection.FiniteDimensional
import Mathlib.Analysis.Normed.Module.Connected
import Mathlib.Analysis.Calculus.FDeriv.Comp
import Mathlib.Analysis.Calculus.FDeriv.Linear
import Mathlib.Topology.Perfect

open Metric Set Filter Topology

namespace QtaimProofs.BodyFrame

variable {E : Type*} [NormedAddCommGroup E] [InnerProductSpace ℝ E] [FiniteDimensional ℝ E]

/-- A function on `E` is rotation invariant when it is unchanged by every linear isometry of determinant one. -/
def RotationInvariant (ρ : E → ℝ) : Prop :=
  ∀ R : E ≃ₗᵢ[ℝ] E, LinearMap.det R.toLinearEquiv.toLinearMap = 1 → ∀ x, ρ (R x) = ρ x

/-- **Two vectors of the same norm are joined by a rotation**, in a space of dimension at least two. -/
theorem exists_rotation_of_norm_eq (h2 : 2 ≤ Module.finrank ℝ E) {x y : E} (hxy : ‖x‖ = ‖y‖) :
    ∃ R : E ≃ₗᵢ[ℝ] E, LinearMap.det R.toLinearEquiv.toLinearMap = 1 ∧ R x = y := by
  by_cases hx : x = y
  · exact ⟨LinearIsometryEquiv.refl ℝ E, by simp, by simp [hx]⟩
  have hv : x - y ≠ 0 := sub_ne_zero.2 hx
  have hy : y ≠ 0 := by
    rintro rfl
    exact hx (norm_eq_zero.1 (by simpa using hxy))
  -- the reflection taking `x` to `y`
  set R₁ : E ≃ₗᵢ[ℝ] E := (ℝ ∙ (x - y))ᗮ.reflection with hR₁
  have h₁ : R₁ x = y := Submodule.reflection_sub hxy
  have d₁ : LinearMap.det R₁.toLinearEquiv.toLinearMap = -1 := by
    have h := Submodule.det_reflection (𝕜 := ℝ) (ℝ ∙ (x - y))ᗮ
    have a := Submodule.finrank_add_finrank_orthogonal (ℝ ∙ (x - y))
    have b := Submodule.finrank_add_finrank_orthogonal (ℝ ∙ (x - y))ᗮ
    rw [finrank_span_singleton hv] at a
    have c : Module.finrank ℝ (ℝ ∙ (x - y))ᗮᗮ = 1 := by omega
    rw [c] at h
    have h' : LinearMap.det R₁.toLinearEquiv.toLinearMap = (-1) ^ 1 := h
    rw [h']
    norm_num
  -- a vector orthogonal to `y`
  have hpos : 0 < Module.finrank ℝ (ℝ ∙ y)ᗮ := by
    have := Submodule.finrank_add_finrank_orthogonal (ℝ ∙ y)
    rw [finrank_span_singleton hy] at this
    omega
  obtain ⟨w, hw⟩ := Module.finrank_pos_iff_exists_ne_zero.1 hpos
  have hw0 : (w : E) ≠ 0 := fun h => hw (Subtype.ext h)
  have hyw : y ∈ (ℝ ∙ (w : E))ᗮ := by
    rw [Submodule.mem_orthogonal_singleton_iff_inner_left]
    have := w.2
    rw [Submodule.mem_orthogonal_singleton_iff_inner_left] at this
    rw [real_inner_comm]
    exact this
  set R₂ : E ≃ₗᵢ[ℝ] E := (ℝ ∙ (w : E))ᗮ.reflection with hR₂
  have h₂ : R₂ y = y := Submodule.reflection_mem_subspace_eq_self hyw
  have d₂ : LinearMap.det R₂.toLinearEquiv.toLinearMap = -1 := by
    have h := Submodule.det_reflection (𝕜 := ℝ) (ℝ ∙ (w : E))ᗮ
    have a := Submodule.finrank_add_finrank_orthogonal (ℝ ∙ (w : E))
    have b := Submodule.finrank_add_finrank_orthogonal (ℝ ∙ (w : E))ᗮ
    rw [finrank_span_singleton hw0] at a
    have c : Module.finrank ℝ (ℝ ∙ (w : E))ᗮᗮ = 1 := by omega
    rw [c] at h
    have h' : LinearMap.det R₂.toLinearEquiv.toLinearMap = (-1) ^ 1 := h
    rw [h']
    norm_num
  refine ⟨R₁.trans R₂, ?_, by simp [h₁, h₂]⟩
  have e : (R₁.trans R₂).toLinearEquiv.toLinearMap = R₂.toLinearEquiv.toLinearMap ∘ₗ R₁.toLinearEquiv.toLinearMap :=
    rfl
  rw [e, LinearMap.det_comp, d₁, d₂]
  norm_num

/-- **A rotation-invariant function depends on the norm only.** -/
theorem rotationInvariant_radial (h2 : 2 ≤ Module.finrank ℝ E) {ρ : E → ℝ} (hρ : RotationInvariant ρ) {x y : E}
    (hxy : ‖x‖ = ‖y‖) : ρ x = ρ y := by
  obtain ⟨R, hdet, hR⟩ := exists_rotation_of_norm_eq h2 hxy
  rw [← hR, hρ R hdet x]

omit [FiniteDimensional ℝ E] in
/-- **Critical points go to critical points under a rotation.** If `ρ` is differentiable and unchanged by the linear
isometry `R`, then its derivative at `R x` vanishes when its derivative at `x` does. -/
theorem fderiv_eq_zero_rotation {ρ : E → ℝ} (hd : Differentiable ℝ ρ) (R : E ≃ₗᵢ[ℝ] E) (hR : ∀ x, ρ (R x) = ρ x)
    {x : E} (hx : fderiv ℝ ρ x = 0) : fderiv ℝ ρ (R x) = 0 := by
  have hρR : ρ ∘ R = ρ := funext hR
  have hRc : HasFDerivAt (R : E → E) (R.toContinuousLinearEquiv : E →L[ℝ] E) x :=
    (R.toContinuousLinearEquiv : E →L[ℝ] E).hasFDerivAt
  have h : fderiv ℝ ρ x = (fderiv ℝ ρ (R x)).comp (R.toContinuousLinearEquiv : E →L[ℝ] E) := by
    conv_lhs => rw [← hρR]
    rw [fderiv_comp x (hd (R x)) hRc.differentiableAt, hRc.fderiv]
  rw [hx] at h
  ext v
  have := congrArg (fun L : E →L[ℝ] ℝ => L (R.symm v)) h
  simpa using this.symm

/-- **A critical point makes the whole sphere through it critical.** -/
theorem sphere_subset_critical (h2 : 2 ≤ Module.finrank ℝ E) {ρ : E → ℝ} (hd : Differentiable ℝ ρ)
    (hρ : RotationInvariant ρ) {x : E} (hx : fderiv ℝ ρ x = 0) :
    sphere (0 : E) ‖x‖ ⊆ {z | fderiv ℝ ρ z = 0} := by
  intro y hy
  have hn : ‖x‖ = ‖y‖ := by simpa using hy.symm
  obtain ⟨R, hdet, hR⟩ := exists_rotation_of_norm_eq h2 hn
  rw [← hR]
  exact fderiv_eq_zero_rotation hd R (hρ R hdet) hx

/-- **The critical set off the origin is a union of spheres.** -/
theorem critical_eq_iUnion_sphere (h2 : 2 ≤ Module.finrank ℝ E) {ρ : E → ℝ} (hd : Differentiable ℝ ρ)
    (hρ : RotationInvariant ρ) :
    {z | z ≠ 0 ∧ fderiv ℝ ρ z = 0}
      = ⋃ r ∈ {r : ℝ | 0 < r ∧ ∃ x : E, ‖x‖ = r ∧ fderiv ℝ ρ x = 0}, sphere (0 : E) r := by
  ext z
  simp only [Set.mem_ofPred_eq, mem_iUnion, mem_sphere_iff_norm, sub_zero, exists_prop]
  constructor
  · rintro ⟨hz, hzc⟩
    exact ⟨‖z‖, ⟨norm_pos_iff.2 hz, z, rfl, hzc⟩, rfl⟩
  · rintro ⟨r, ⟨hr, x, hxr, hxc⟩, hzr⟩
    have hzx : ‖z‖ = ‖x‖ := by rw [hzr, hxr]
    refine ⟨?_, ?_⟩
    · intro h0
      rw [h0, norm_zero] at hzr
      exact hr.ne hzr
    · have := sphere_subset_critical h2 hd hρ hxc (show z ∈ sphere (0 : E) ‖x‖ by simpa using hzx)
      exact this

/-- **No critical point off the origin is isolated.** If `x ≠ 0` is critical, every neighbourhood of `x` contains
another critical point. -/
theorem accPt_critical (h2 : 2 ≤ Module.finrank ℝ E) {ρ : E → ℝ} (hd : Differentiable ℝ ρ)
    (hρ : RotationInvariant ρ) {x : E} (hx0 : x ≠ 0) (hx : fderiv ℝ ρ x = 0) :
    AccPt x (𝓟 {z | fderiv ℝ ρ z = 0}) := by
  have hrank : 1 < Module.rank ℝ E := by
    rw [← Module.finrank_eq_rank]
    exact_mod_cast (by omega : 1 < Module.finrank ℝ E)
  have hpre : IsPreconnected (sphere (0 : E) ‖x‖) := isPreconnected_sphere hrank 0 ‖x‖
  have hnt : (sphere (0 : E) ‖x‖).Nontrivial :=
    ⟨x, by simp, -x, by simp, fun h => hx0 (by
      have : x = -x := h
      have h2' : (2 : ℝ) • x = 0 := by rw [two_smul]; nth_rewrite 1 [this]; simp
      exact (smul_eq_zero.1 h2').resolve_left (by norm_num))⟩
  have hpf : Preperfect (sphere (0 : E) ‖x‖) := hpre.preperfect_of_nontrivial hnt
  exact (hpf x (by simp)).mono (principal_mono.2 (sphere_subset_critical h2 hd hρ hx))

end QtaimProofs.BodyFrame
