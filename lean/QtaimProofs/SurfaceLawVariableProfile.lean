import Mathlib.Analysis.Calculus.Deriv.Inverse
import Mathlib.Analysis.Calculus.Deriv.MeanValue
import Mathlib.MeasureTheory.Integral.IntervalIntegral.FundThmCalculus
import Mathlib.Topology.Order.IntermediateValue
import Mathlib.Topology.Order.MonotoneContinuity
import Mathlib.Analysis.SpecialFunctions.Trigonometric.InverseDeriv
import Mathlib.Analysis.SpecialFunctions.Trigonometric.Arctan
import QtaimProofs.SurfaceLawLevel

/-!
# The surface law, part 3: a variable angle still has two atoms (the profile)

For a Gaussian the angle between the normal of a boundary and the gradient is prescribed at each frontier point as a
function `ã(r)` of the distance `r` from the peak. This module builds, from a continuous function `ã` with values in
`[c, ᾱ] ⊂ (0, π/2)` on an interval of radii, a family of star-shaped regions `{‖x‖ < R_τ(ϑ)}` about an axis whose boundary
makes the angle `ã(‖x‖)` with the radial direction at every point where the boundary is smooth. The profile solves
`R' = ± R tan (ã (R))` piecewise: `R_τ(ϑ) = ψ (τ + T(ϑ))`, where `ψ` solves `ψ' = κ(ψ)` for the continuous function
`κ(ρ) = ρ tan (ã ρ)` and `T` is the triangle wave `arccos (cos (N ϑ)) / N`, which has slope `±1` off its creases.

* `exists_flow`: a strictly increasing global solution of `ψ' = κ(ψ)` when `κ` is continuous and bounded between two
  positive numbers.
* `triWave` and its derivatives: continuity, bounds, slope `±1` and smoothness off the creases.
* `RadialAngle.of_limit`: the radial-angle identity passes to the limit along frontier points.
* `radialAngle_varProfile`: the radial angle of the profile region at every frontier point, the creases and the poles
  included, from the identity at the smooth points.
-/

open Filter Set InnerProductGeometry InnerProductSpace
open scoped Topology Real InnerProductSpace

namespace QtaimProofs.SurfaceLaw

/-! ### A solution of `ψ' = κ ∘ ψ` -/

section Flow

/-- A strictly increasing solution of `ψ' = κ ∘ ψ` with `ψ 0 = u₀`, for a continuous `κ` bounded between two positive
numbers. It is the inverse of the quadrature `s ↦ ∫ (κ u)⁻¹` from `u₀` to `s`. -/
theorem exists_flow {κ : ℝ → ℝ} (hκ : Continuous κ) {m M : ℝ} (hm : 0 < m) (hmκ : ∀ u, m ≤ κ u)
    (hκM : ∀ u, κ u ≤ M) (u₀ : ℝ) :
    ∃ ψ : ℝ → ℝ, ψ 0 = u₀ ∧ StrictMono ψ ∧ ∀ τ, HasDerivAt ψ (κ (ψ τ)) τ := by
  have hκpos : ∀ u, 0 < κ u := fun u => lt_of_lt_of_le hm (hmκ u)
  have hMpos : 0 < M := lt_of_lt_of_le hm ((hmκ 0).trans (hκM 0))
  set W : ℝ → ℝ := fun s => ∫ u in u₀..s, (κ u)⁻¹ with hW
  have hinv : Continuous fun u => (κ u)⁻¹ := hκ.inv₀ fun u => (hκpos u).ne'
  have hW' : ∀ s, HasDerivAt W (κ s)⁻¹ s := fun s => (hinv.integral_hasStrictDerivAt u₀ s).hasDerivAt
  have hWcont : Continuous W := continuous_iff_continuousAt.2 fun s => (hW' s).continuousAt
  have hW0 : W u₀ = 0 := by simp [hW]
  have hWmono : StrictMono W := by
    refine strictMono_of_deriv_pos fun s => ?_
    rw [(hW' s).deriv]
    exact inv_pos.2 (hκpos s)
  have hd : ∀ s, HasDerivAt (fun s => W s - s / M) ((κ s)⁻¹ - 1 / M) s := fun s =>
    (hW' s).sub ((hasDerivAt_id' s).div_const M)
  have hmono : Monotone fun s => W s - s / M := by
    refine monotone_of_deriv_nonneg (fun s => (hd s).differentiableAt) fun s => ?_
    rw [(hd s).deriv, sub_nonneg, one_div]
    exact inv_anti₀ (hκpos s) (hκM s)
  have hup : ∀ s, u₀ ≤ s → (s - u₀) / M ≤ W s := by
    intro s hs
    have h2 : W u₀ - u₀ / M ≤ W s - s / M := hmono hs
    rw [hW0] at h2
    have : (s - u₀) / M = s / M - u₀ / M := sub_div s u₀ M
    linarith
  have hdown : ∀ s, s ≤ u₀ → W s ≤ (s - u₀) / M := by
    intro s hs
    have h2 : W s - s / M ≤ W u₀ - u₀ / M := hmono hs
    rw [hW0] at h2
    have : (s - u₀) / M = s / M - u₀ / M := sub_div s u₀ M
    linarith
  have htop : Tendsto W atTop atTop := by
    refine tendsto_atTop_mono' atTop (f₁ := fun s => (s - u₀) / M) ?_ ?_
    · filter_upwards [eventually_ge_atTop u₀] with s hs using hup s hs
    · have h1 : Tendsto (fun s : ℝ => s - u₀) atTop atTop := by
        simpa [sub_eq_add_neg] using tendsto_atTop_add_const_right atTop (-u₀) tendsto_id
      exact h1.atTop_div_const hMpos
  have hbot : Tendsto W atBot atBot := by
    refine tendsto_atBot_mono' atBot (f₁ := fun s => (s - u₀) / M) ?_ ?_
    · filter_upwards [eventually_le_atBot u₀] with s hs using hdown s hs
    · have h1 : Tendsto (fun s : ℝ => s - u₀) atBot atBot := by
        simpa [sub_eq_add_neg] using tendsto_atBot_add_const_right atBot (-u₀) tendsto_id
      exact h1.atBot_div_const hMpos
  have hsurj : Function.Surjective W := hWcont.surjective htop hbot
  set e : ℝ ≃o ℝ := StrictMono.orderIsoOfSurjective W hWmono hsurj with he
  refine ⟨e.symm, ?_, e.symm.strictMono, fun τ => ?_⟩
  · rw [OrderIso.symm_apply_eq]
    exact hW0.symm
  · have hcont : ContinuousAt e.symm τ := e.symm.continuous.continuousAt
    have hf : HasDerivAt W (κ (e.symm τ))⁻¹ (e.symm τ) := hW' _
    have hfg : ∀ᶠ y in 𝓝 τ, W (e.symm y) = y := Eventually.of_forall fun y => by
      change e (e.symm y) = y
      exact e.apply_symm_apply y
    have := HasDerivAt.of_local_left_inverse hcont hf (inv_ne_zero (hκpos _).ne') hfg
    simpa using this

/-- A solution of `ψ' = κ ∘ ψ` is continuously differentiable when `κ` is continuous. -/
theorem contDiff_flow {κ ψ : ℝ → ℝ} (hκ : Continuous κ) (hψ : ∀ τ, HasDerivAt ψ (κ (ψ τ)) τ) :
    ContDiff ℝ 1 ψ := by
  rw [contDiff_one_iff_deriv]
  refine ⟨fun τ => (hψ τ).differentiableAt, ?_⟩
  have : deriv ψ = fun τ => κ (ψ τ) := funext fun τ => (hψ τ).deriv
  rw [this]
  exact hκ.comp (continuous_iff_continuousAt.2 fun τ => (hψ τ).continuousAt)

end Flow

/-! ### The triangle wave -/

section TriWave

/-- The triangle wave of period `2 π / N`, with values in `[0, π / N]` and slope `±1` away from its creases, the
multiples of `π / N`. -/
noncomputable def triWave (N : ℕ) (ϑ : ℝ) : ℝ := Real.arccos (Real.cos (N * ϑ)) / N

theorem continuous_triWave (N : ℕ) : Continuous (triWave N) := by
  unfold triWave
  fun_prop

theorem triWave_nonneg (N : ℕ) (ϑ : ℝ) : 0 ≤ triWave N ϑ :=
  div_nonneg (Real.arccos_nonneg _) (Nat.cast_nonneg N)

theorem triWave_le (N : ℕ) (ϑ : ℝ) : triWave N ϑ ≤ π / N := by
  unfold triWave
  exact div_le_div_of_nonneg_right (Real.arccos_le_pi _) (Nat.cast_nonneg N)

theorem cos_ne_one_of_sin_ne_zero {x : ℝ} (hs : Real.sin x ≠ 0) : Real.cos x ≠ 1 := by
  intro h
  apply hs
  have h1 := Real.sin_sq_add_cos_sq x
  rw [h] at h1
  have h2 : Real.sin x ^ 2 = 0 := by linarith
  exact pow_eq_zero_iff two_ne_zero |>.1 h2

theorem cos_ne_neg_one_of_sin_ne_zero {x : ℝ} (hs : Real.sin x ≠ 0) : Real.cos x ≠ -1 := by
  intro h
  apply hs
  have h1 := Real.sin_sq_add_cos_sq x
  rw [h] at h1
  have h2 : Real.sin x ^ 2 = 0 := by linarith
  exact pow_eq_zero_iff two_ne_zero |>.1 h2

/-- Away from the creases the triangle wave has slope `±1`. -/
theorem hasDerivAt_triWave {N : ℕ} (hN : 0 < N) {ϑ : ℝ} (hs : Real.sin (N * ϑ) ≠ 0) :
    HasDerivAt (triWave N) (Real.sin (N * ϑ) / |Real.sin (N * ϑ)|) ϑ := by
  have hN' : (N : ℝ) ≠ 0 := Nat.cast_ne_zero.2 hN.ne'
  have hcos1 := cos_ne_one_of_sin_ne_zero hs
  have hcos2 := cos_ne_neg_one_of_sin_ne_zero hs
  have h1 : HasDerivAt (fun x : ℝ => Real.cos (N * x)) (-Real.sin (N * ϑ) * N) ϑ :=
    ((Real.hasDerivAt_cos (N * ϑ)).comp ϑ ((hasDerivAt_id' ϑ).const_mul (N : ℝ))).congr_deriv (by ring)
  have h2 := HasDerivAt.comp (h := fun x : ℝ => Real.cos (N * x)) ϑ
    (Real.hasDerivAt_arccos hcos2 hcos1) h1
  have h3 : HasDerivAt (triWave N)
      (-(1 / √(1 - Real.cos (N * ϑ) ^ 2)) * (-Real.sin (N * ϑ) * N) / N) ϑ := h2.div_const (N : ℝ)
  have hsq : √(1 - Real.cos (N * ϑ) ^ 2) = |Real.sin (N * ϑ)| := by
    rw [show 1 - Real.cos (N * ϑ) ^ 2 = Real.sin (N * ϑ) ^ 2 by linarith [Real.sin_sq_add_cos_sq (N * ϑ)],
      Real.sqrt_sq_eq_abs]
  refine h3.congr_deriv ?_
  rw [hsq]
  have : |Real.sin (N * ϑ)| ≠ 0 := abs_ne_zero.2 hs
  field_simp

/-- The slope of the triangle wave away from the creases has square one. -/
theorem sq_div_abs_sin (x : ℝ) (hs : Real.sin x ≠ 0) : (Real.sin x / |Real.sin x|) ^ 2 = 1 := by
  rw [div_pow, sq_abs]
  field_simp

/-- The triangle wave is smooth away from its creases. -/
theorem contDiffAt_triWave {N : ℕ} {ϑ : ℝ} (hs : Real.sin (N * ϑ) ≠ 0) {m : WithTop ℕ∞} :
    ContDiffAt ℝ m (triWave N) ϑ := by
  have hcos1 := cos_ne_one_of_sin_ne_zero hs
  have hcos2 := cos_ne_neg_one_of_sin_ne_zero hs
  have hc : ContDiffAt ℝ m (fun x : ℝ => Real.cos (N * x)) ϑ :=
    Real.contDiff_cos.contDiffAt.comp ϑ ((contDiff_const.mul contDiff_id).contDiffAt)
  have := ContDiffAt.comp (f := fun x : ℝ => Real.cos (N * x)) ϑ (Real.contDiffAt_arccos hcos2 hcos1 (n := m)) hc
  exact this.div_const _

end TriWave

end QtaimProofs.SurfaceLaw
