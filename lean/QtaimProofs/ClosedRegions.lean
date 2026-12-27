/-
Copyright (C) 2026 Eric C. Brown.

The gradient form closes exactly the regions that the gradient flow preserves, for regions of any shape.

`ActionBasin.lean` has one direction: a region that no gradient path enters or leaves is closed
(`gradient_closed_of_invariant`). Here is the converse. Suppose `∫_Ω div (ε ∇ρ) = 0` for every test function `ε`. Then at
every time `t` the flow carries `Ω` onto itself, except for a set of measure zero. As in `ActionBasin.lean` there is no
surface, no normal and no smoothness of the boundary. No derivative of the flow with respect to its starting point is used.

How. Smooth the indicator of `Ω` with a bump carried by a small cube. The result is differentiable, and its rate of change
along the field is bounded by the mean distance of the indicator from its value at the centre of the cube: the field is
Lipschitz, and the hypothesis removes what is left. That mean distance tends to zero at almost every point (Lebesgue
differentiation). In the limit the indicator is constant along almost every path.

* `comp_flow_ae_eq`: a bounded measurable `u` with `∫ u div (ε V) = 0` for every `ε` is constant along the flow of `V`.
* `gradient_closed_image_flow`: a closed region differs from its image under the flow by a set of measure zero.
* `gradient_closed_iff_ae_invariant`: closed means preserved by the flow up to measure zero.
* `gradient_closed_iff_exists_invariant`: and it means equal, up to measure zero, to a region that no path enters or leaves.
* `gradient_closed_inter_iUnion_basin`: if a closed region contains or misses a neighbourhood of every attractor, then its
  part inside the basins is, up to measure zero, a union of whole basins.
* `gradient_closed_ae_eq_iUnion_basin`: so where the basins cover space, such a region is a union of basins.
* `gradient_closed_not_union_of_basins`: without the condition at the attractors this is false. The proof takes a Gaussian on
  the line: the half line is closed, and the only basin that is not empty is the whole line.

Not here:
* any statement about the boundary of a closed region, or about flux through a surface;
* regions that volume cannot measure: the equivalences ask for a null measurable set;
* a region that is itself preserved: the integrals do not see sets of measure zero, so only some equal set is;
* fields that are not `Tame`. A density with point nuclei has a gradient that jumps at each nucleus and is not covered;
* that the basins of critical points cover space. `BasinsPartition.lean` has that; here it is a hypothesis;
* the Laplacian form, which closes other regions (`schrodinger_representatives_disagree`), and densities that move in time.
-/
import Mathlib.Analysis.Calculus.BumpFunction.Normed
import Mathlib.Analysis.Calculus.ContDiff.Convolution
import Mathlib.MeasureTheory.Covering.DensityTheorem
import QtaimProofs.ActionBasin

open MeasureTheory Filter Set Metric
open scoped Topology NNReal ENNReal Convolution
open QtaimProofs.Basins QtaimProofs.BasinInt QtaimProofs.ActionBasin

namespace QtaimProofs.ClosedRegions

variable {n : ℕ} {V : (Fin n → ℝ) → (Fin n → ℝ)}

/-! ### Averages over small cubes -/

/-- Once differentiable averaging kernels carried by the cube of half side `2δ`, with the bounds that scaling gives. -/
theorem exists_kernel (n : ℕ) : ∃ C : ℝ, 0 ≤ C ∧ ∀ δ : ℝ, 0 < δ → ∃ k : (Fin n → ℝ) → ℝ,
    ContDiff ℝ 1 k ∧ HasCompactSupport k ∧ (∫ x, k x) = 1 ∧ (∀ x, 2 * δ < ‖x‖ → k x = 0 ∧ fderiv ℝ k x = 0) ∧
      (∀ x, ‖k x‖ ≤ C / δ ^ n) ∧ ∀ x, ‖fderiv ℝ k x‖ ≤ C / (δ ^ n * δ) := by
  let φ : ContDiffBump (0 : Fin n → ℝ) := ⟨1, 2, one_pos, one_lt_two⟩
  set g : (Fin n → ℝ) → ℝ := φ.normed volume with hg
  have cg : ContDiff ℝ 1 g := φ.contDiff_normed
  have sg : HasCompactSupport g := φ.hasCompactSupport_normed
  obtain ⟨C0, h0⟩ := sg.exists_bound_of_continuous cg.continuous
  obtain ⟨C1, h1⟩ := (sg.fderiv ℝ).exists_bound_of_continuous (cg.continuous_fderiv one_ne_zero)
  have C00 : 0 ≤ C0 := (norm_nonneg _).trans (h0 0)
  have C10 : 0 ≤ C1 := (norm_nonneg _).trans (h1 0)
  refine ⟨C0 + C1, add_nonneg C00 C10, fun δ δ0 => ⟨fun x => (δ ^ n)⁻¹ * g (δ⁻¹ • x), ?_, ?_, ?_, ?_, ?_, ?_⟩⟩
  · exact contDiff_const.mul (cg.comp (contDiff_id.const_smul _))
  · exact (sg.comp_smul (inv_ne_zero δ0.ne')).mul_left
  · rw [integral_const_mul, Measure.integral_comp_inv_smul_of_nonneg _ _ δ0.le, Module.finrank_fin_fun, smul_eq_mul,
      hg, φ.integral_normed, mul_one, inv_mul_cancel₀ (pow_ne_zero _ δ0.ne')]
  · intro x hx
    have out : δ⁻¹ • x ∉ tsupport g := by
      rw [hg, φ.tsupport_normed_eq, mem_closedBall_zero_iff, not_le, norm_smul,
        Real.norm_of_nonneg (inv_nonneg.2 δ0.le)]
      change 2 < δ⁻¹ * ‖x‖
      rwa [lt_inv_mul_iff₀ δ0, mul_comm]
    have near : (fun y => (δ ^ n)⁻¹ * g (δ⁻¹ • y)) =ᶠ[𝓝 x] fun _ => 0 := by
      have : ∀ᶠ y in 𝓝 x, δ⁻¹ • y ∉ tsupport g :=
        ((continuous_const_smul δ⁻¹).tendsto x).eventually ((isClosed_tsupport g).isOpen_compl.mem_nhds out)
      filter_upwards [this] with y hy
      rw [image_eq_zero_of_notMem_tsupport hy, mul_zero]
    exact ⟨near.self_of_nhds, by rw [near.fderiv_eq, fderiv_const_apply]⟩
  · intro x
    rw [norm_mul, Real.norm_of_nonneg (inv_nonneg.2 (pow_nonneg δ0.le _)), inv_mul_eq_div]
    exact div_le_div_of_nonneg_right ((h0 _).trans (le_add_of_nonneg_right C10)) (pow_nonneg δ0.le _)
  · intro x
    have d : fderiv ℝ (fun x => (δ ^ n)⁻¹ * g (δ⁻¹ • x)) x = (δ ^ n)⁻¹ • δ⁻¹ • fderiv ℝ g (δ⁻¹ • x) := by
      have dd : DifferentiableAt ℝ (fun y => g (δ⁻¹ • y)) x :=
        (cg.differentiable one_ne_zero _).comp x (differentiableAt_id.const_smul δ⁻¹)
      rw [fderiv_const_mul dd, fderiv_comp_smul]
    rw [d, norm_smul, norm_smul, Real.norm_of_nonneg (inv_nonneg.2 (pow_nonneg δ0.le _)),
      Real.norm_of_nonneg (inv_nonneg.2 δ0.le)]
    have b := (h1 (δ⁻¹ • x)).trans (le_add_of_nonneg_left C00)
    refine (mul_le_mul_of_nonneg_left (mul_le_mul_of_nonneg_left b (inv_nonneg.2 δ0.le))
      (inv_nonneg.2 (pow_nonneg δ0.le _))).trans_eq ?_
    field_simp

/-- The integral of the distance of `u` from `u x` over the cube of half side `2δ` about `x`, divided by `δ ^ n`. -/
noncomputable def meanGap (u : (Fin n → ℝ) → ℝ) (δ : ℝ) (x : Fin n → ℝ) : ℝ :=
  (δ ^ n)⁻¹ * ∫ y in closedBall x (2 * δ), ‖u y - u x‖

theorem volume_real_cube (x : Fin n → ℝ) {δ : ℝ} (δ0 : 0 ≤ δ) : volume.real (closedBall x (2 * δ)) = 4 ^ n * δ ^ n := by
  have r : (0 : ℝ) ≤ 2 * δ := mul_nonneg zero_le_two δ0
  rw [measureReal_def, Real.volume_pi_closedBall x r, Fintype.card_fin,
    ENNReal.toReal_ofReal (pow_nonneg (mul_nonneg zero_le_two r) _), ← mul_pow]
  congr 1
  ring

theorem meanGap_le {u : (Fin n → ℝ) → ℝ} {M : ℝ} (bu : ∀ x, ‖u x‖ ≤ M) {δ : ℝ} (δ0 : 0 < δ) (x : Fin n → ℝ) :
    meanGap u δ x ≤ 2 * M * 4 ^ n := by
  have b : ‖∫ y in closedBall x (2 * δ), ‖u y - u x‖‖ ≤ (2 * M) * volume.real (closedBall x (2 * δ)) := by
    refine norm_setIntegral_le_of_norm_le_const measure_closedBall_lt_top fun y _ => ?_
    rw [norm_norm, two_mul]
    exact (norm_sub_le _ _).trans (add_le_add (bu y) (bu x))
  rw [volume_real_cube x δ0.le] at b
  refine (mul_le_mul_of_nonneg_left ((Real.le_norm_self _).trans b) (inv_nonneg.2 (pow_nonneg δ0.le _))).trans_eq ?_
  have := pow_ne_zero n δ0.ne'
  field_simp

theorem locallyIntegrable_of_bounded {u : (Fin n → ℝ) → ℝ} (mu : Measurable u) {M : ℝ} (bu : ∀ x, ‖u x‖ ≤ M) :
    LocallyIntegrable u volume :=
  locallyIntegrable_iff.2 fun _ hk =>
    Measure.integrableOn_of_bounded hk.measure_lt_top.ne mu.aestronglyMeasurable (M := M) (Eventually.of_forall bu)

/-- **Lebesgue differentiation** for a bounded measurable function: the mean gap vanishes at almost every point. -/
theorem ae_tendsto_meanGap {u : (Fin n → ℝ) → ℝ} (mu : Measurable u) {M : ℝ} (bu : ∀ x, ‖u x‖ ≤ M) :
    ∀ᵐ x, Tendsto (fun δ => meanGap u δ x) (𝓝[>] 0) (𝓝 0) := by
  filter_upwards [IsUnifLocDoublingMeasure.ae_tendsto_average_norm_sub (μ := volume)
    (locallyIntegrable_of_bounded mu bu) 1] with x hx
  have two : Tendsto (fun δ : ℝ => 2 * δ) (𝓝[>] 0) (𝓝[>] 0) := by
    refine tendsto_nhdsWithin_iff.2 ⟨?_, ?_⟩
    · have : Tendsto (fun δ : ℝ => 2 * δ) (𝓝 0) (𝓝 (2 * 0)) := (continuous_const_mul 2).tendsto 0
      rw [mul_zero] at this
      exact this.mono_left nhdsWithin_le_nhds
    · filter_upwards [self_mem_nhdsWithin] with δ (δ0 : 0 < δ)
      exact mul_pos two_pos δ0
  have lim := hx (fun _ => x) (fun δ => 2 * δ) two (by
    filter_upwards [self_mem_nhdsWithin] with δ (δ0 : 0 < δ)
    exact mem_closedBall_self (mul_nonneg zero_le_one (mul_nonneg zero_le_two δ0.le)))
  have lim4 := lim.const_mul ((4 : ℝ) ^ n)
  rw [mul_zero] at lim4
  refine lim4.congr' ?_
  filter_upwards [self_mem_nhdsWithin] with δ (δ0 : 0 < δ)
  rw [setAverage_eq, volume_real_cube x δ0.le, smul_eq_mul, meanGap]
  have := pow_ne_zero n δ0.ne'
  field_simp

/-! ### Weakly constant functions -/

/-- **Smoothing.** Let `u` be bounded, measurable and weakly constant along the field. Then `u` has once differentiable
approximations whose distance from `u`, and whose rate of change along the field, are both bounded by the mean gap. -/
theorem exists_smoothing (h : Tame V) {u : (Fin n → ℝ) → ℝ} (mu : Measurable u) {M : ℝ} (bu : ∀ x, ‖u x‖ ≤ M)
    (weak : ∀ ε : (Fin n → ℝ) → ℝ, ContDiff ℝ 1 ε → HasCompactSupport ε →
      ∫ x, u x * BasinInt.divg (fun y => ε y • V y) x = 0) :
    ∃ A : ℝ, 0 ≤ A ∧ ∀ δ : ℝ, 0 < δ → ∃ g : (Fin n → ℝ) → ℝ, ContDiff ℝ 1 g ∧
      ∀ x, ‖g x - u x‖ ≤ A * meanGap u δ x ∧ ‖fderiv ℝ g x (V x)‖ ≤ A * meanGap u δ x := by
  obtain ⟨K, hK⟩ := h.lipschitz
  obtain ⟨C, C0, ker⟩ := exists_kernel n
  have K0 : (0 : ℝ) ≤ K := K.coe_nonneg
  refine ⟨C * (1 + K * (n + 2)), mul_nonneg C0 (by positivity), fun δ δ0 => ?_⟩
  obtain ⟨k, ck, sk, one, far, bk, bd⟩ := ker δ δ0
  have lu := locallyIntegrable_of_bounded mu bu
  set g : (Fin n → ℝ) → ℝ := k ⋆[ContinuousLinearMap.lsmul ℝ ℝ, volume] u with hg
  have cg : ContDiff ℝ 1 g := sk.contDiff_convolution_left _ ck lu
  refine ⟨g, cg, fun x => ?_⟩
  -- the kernel about `x`, its derivative against the field at `x` and along the field, and the divergence term
  set P : (Fin n → ℝ) → ℝ := fun y => fderiv ℝ k (x - y) (V x) with hP
  set Q : (Fin n → ℝ) → ℝ := fun y => fderiv ℝ k (x - y) (V y) with hQ
  set R : (Fin n → ℝ) → ℝ := fun y => k (x - y) * BasinInt.divg V y with hR
  set w : (Fin n → ℝ) → ℝ := fun y => u y - u x with hw
  have off : ∀ y ∉ closedBall x (2 * δ), k (x - y) = 0 ∧ fderiv ℝ k (x - y) = 0 := by
    intro y hy
    refine far _ ?_
    rwa [mem_closedBall, dist_comm, dist_eq_norm, not_le] at hy
  have cdk : Continuous fun y => fderiv ℝ k (x - y) :=
    (ck.continuous_fderiv one_ne_zero).comp (continuous_const.sub continuous_id)
  have cε : ContDiff ℝ 1 fun y => k (x - y) := ck.comp (contDiff_const.sub contDiff_id)
  have sε : HasCompactSupport fun y => k (x - y) :=
    HasCompactSupport.intro (isCompact_closedBall x (2 * δ)) fun y hy => (off y hy).1
  have iε : Integrable fun y => k (x - y) := cε.continuous.integrable_of_hasCompactSupport sε
  have iP : Integrable P := (cdk.clm_apply continuous_const).integrable_of_hasCompactSupport
    (HasCompactSupport.intro (isCompact_closedBall x (2 * δ)) fun y hy => by simp [(off y hy).2])
  have iQ : Integrable Q := (cdk.clm_apply h.smooth.continuous).integrable_of_hasCompactSupport
    (HasCompactSupport.intro (isCompact_closedBall x (2 * δ)) fun y hy => by simp [(off y hy).2])
  have iR : Integrable R := (cε.continuous.mul (continuous_divg h.smooth)).integrable_of_hasCompactSupport
    (HasCompactSupport.intro (isCompact_closedBall x (2 * δ)) fun y hy => by simp [(off y hy).1])
  have mw : Measurable w := mu.sub measurable_const
  have bw : ∀ y, ‖w y‖ ≤ M + M := fun y => (norm_sub_le _ _).trans (add_le_add (bu y) (bu x))
  have times : ∀ f : (Fin n → ℝ) → ℝ, Integrable f → Integrable fun y => w y * f y := fun f hf =>
    hf.bdd_mul (c := M + M) mw.aestronglyMeasurable (Eventually.of_forall bw)
  have gx : g x = ∫ y, k (x - y) * u y := by
    rw [hg, convolution_eq_swap]
    rfl
  -- the derivative of the average along the field
  have dg : fderiv ℝ g x (V x) = ∫ y, P y * u y := by
    have ex : Integrable fun t => ((ContinuousLinearMap.lsmul ℝ ℝ : ℝ →L[ℝ] ℝ →L[ℝ] ℝ).precompL (Fin n → ℝ))
        (fderiv ℝ k t) (u (x - t)) :=
      (sk.fderiv ℝ).convolutionExists_left _ (ck.continuous_fderiv one_ne_zero) lu x
    rw [(sk.hasFDerivAt_convolution_left (ContinuousLinearMap.lsmul ℝ ℝ) ck lu x).fderiv, convolution_def,
      ContinuousLinearMap.integral_apply ex,
      ← integral_sub_left_eq_self (fun y => P y * u y) volume x]
    refine integral_congr_ae (Eventually.of_forall fun t => ?_)
    simp [hP, ContinuousLinearMap.precompL_apply, sub_sub_cancel]
  -- the constant field `V x` has no divergence, and the derivative of the kernel integrates to zero
  have Pz : ∫ y, P y = 0 := by
    have tc : Tame (fun _ : Fin n → ℝ => V x) :=
      ⟨contDiff_const, ⟨‖V x‖, fun _ => le_rfl⟩, 0, LipschitzWith.const _⟩
    rw [hP, integral_sub_left_eq_self (fun z => fderiv ℝ k z (V x)) volume x, integral_fderiv_apply tc sk ck]
    simp [BasinInt.divg]
  -- the hypothesis, used for the kernel about `x`
  have wk : ∫ y, w y * (R y - Q y) = 0 := by
    set D := BasinInt.divg (fun z => k (x - z) • V z) with hD
    have dv : ∀ y, D y = R y - Q y := by
      intro y
      have d : fderiv ℝ (fun z => k (x - z)) y (V y) = -Q y := by
        have e : HasFDerivAt (fun z => k (x - z))
            ((fderiv ℝ k (x - y)).comp (-ContinuousLinearMap.id ℝ (Fin n → ℝ))) y :=
          (ck.differentiable one_ne_zero (x - y)).hasFDerivAt.comp y ((hasFDerivAt_id y).const_sub x)
        rw [e.fderiv]
        simp [hQ]
      rw [hD, divg_smul (cε.differentiable one_ne_zero y) (h.smooth.differentiable one_ne_zero y), d, hR]
      ring
    have cw : ContDiff ℝ 1 (fun y => k (x - y) • V y) := cε.smul h.smooth
    have sw : HasCompactSupport (fun y => k (x - y) • V y) := sε.smul_right
    have iD : Integrable D := integrable_divg cw sw
    have total : ∫ y, D y = 0 := by
      have := setIntegral_divg_smul_eq_zero h MeasurableSet.univ invariant_univ cε
        (integrableOn_weight (cw.continuous.integrable_of_hasCompactSupport sw).integrableOn) iD.integrableOn
      rwa [setIntegral_univ] at this
    have iuD : Integrable fun y => u y * D y :=
      iD.bdd_mul (c := M) mu.aestronglyMeasurable (Eventually.of_forall bu)
    calc ∫ y, w y * (R y - Q y) = ∫ y, (u y * D y - u x * D y) := by
          refine integral_congr_ae (Eventually.of_forall fun y => ?_)
          simp only [dv, hw, sub_mul]
      _ = 0 := by
          rw [integral_sub iuD (iD.const_mul _), integral_const_mul, weak _ cε sε, total, mul_zero, sub_zero]
  have rate : fderiv ℝ g x (V x) = ∫ y, w y * (P y - Q y + R y) := by
    have e1 : ∫ y, P y * u y = ∫ y, w y * P y := by
      have : (fun y => w y * P y) = fun y => u y * P y - u x * P y := by
        funext y
        simp only [hw, sub_mul]
      rw [this, integral_sub (iP.bdd_mul (c := M) mu.aestronglyMeasurable (Eventually.of_forall bu))
        (iP.const_mul _), integral_const_mul, Pz, mul_zero, sub_zero]
      exact integral_congr_ae (Eventually.of_forall fun y => mul_comm _ _)
    have e2 : (fun y => w y * (P y - Q y + R y)) = fun y => w y * P y + w y * (R y - Q y) := by
      funext y
      ring
    have i2 : Integrable fun y => w y * (R y - Q y) := times _ (iR.sub iQ)
    rw [dg, e1, e2, integral_add (times P iP) i2, wk, add_zero]
  -- both are integrals of `w` against something carried by the cube
  have bound : ∀ (f : (Fin n → ℝ) → ℝ) (B : ℝ), (∀ y ∉ closedBall x (2 * δ), f y = 0) →
      (∀ y ∈ closedBall x (2 * δ), ‖f y‖ ≤ B / δ ^ n) → ‖∫ y, w y * f y‖ ≤ B * meanGap u δ x := by
    intro f B zero le
    have iw : IntegrableOn (fun y => ‖w y‖) (closedBall x (2 * δ)) :=
      Measure.integrableOn_of_bounded measure_closedBall_lt_top.ne mw.norm.aestronglyMeasurable (M := M + M)
        (Eventually.of_forall fun y => by rw [norm_norm]; exact bw y)
    have key : ‖∫ y, w y * f y‖ ≤ ∫ y, (closedBall x (2 * δ)).indicator (fun y => B / δ ^ n * ‖w y‖) y := by
      refine norm_integral_le_of_norm_le ((integrable_indicator_iff measurableSet_closedBall).2 (iw.const_mul _))
        (Eventually.of_forall fun y => ?_)
      by_cases hy : y ∈ closedBall x (2 * δ)
      · rw [indicator_of_mem hy, norm_mul, mul_comm (B / δ ^ n)]
        exact mul_le_mul_of_nonneg_left (le y hy) (norm_nonneg _)
      · rw [indicator_of_notMem hy, zero y hy, mul_zero, norm_zero]
    refine key.trans_eq ?_
    rw [integral_indicator measurableSet_closedBall, integral_const_mul, meanGap, div_eq_mul_inv, mul_assoc]
  have gap0 : 0 ≤ meanGap u δ x :=
    mul_nonneg (inv_nonneg.2 (pow_nonneg δ0.le _)) (integral_nonneg fun _ => norm_nonneg _)
  have A1 : C ≤ C * (1 + K * (n + 2)) := le_mul_of_one_le_right C0 (le_add_of_nonneg_right (by positivity))
  have A2 : C * (K * (n + 2)) ≤ C * (1 + K * (n + 2)) := mul_le_mul_of_nonneg_left (le_add_of_nonneg_left zero_le_one) C0
  constructor
  · have err : g x - u x = ∫ y, w y * k (x - y) := by
      have e : (fun y => w y * k (x - y)) = fun y => k (x - y) * u y - u x * k (x - y) := by
        funext y
        simp only [hw]
        ring
      have i1 : Integrable fun y => k (x - y) * u y :=
        iε.mul_bdd (c := M) mu.aestronglyMeasurable (Eventually.of_forall bu)
      rw [e, integral_sub i1 (iε.const_mul _), integral_const_mul, integral_sub_left_eq_self k volume x, one,
        mul_one, gx]
    rw [err]
    exact (bound _ C (fun y hy => (off y hy).1) fun y _ => bk _).trans (mul_le_mul_of_nonneg_right A1 gap0)
  · rw [rate]
    refine (bound _ (C * (K * (n + 2))) (fun y hy => ?_) fun y hy => ?_).trans (mul_le_mul_of_nonneg_right A2 gap0)
    · simp [hP, hQ, hR, (off y hy).1, (off y hy).2]
    have PQ : ‖P y - Q y‖ ≤ C / (δ ^ n * δ) * (K * (2 * δ)) := by
      have e : P y - Q y = fderiv ℝ k (x - y) (V x - V y) := by simp [hP, hQ, map_sub]
      rw [e]
      refine ((fderiv ℝ k (x - y)).le_opNorm _).trans
        (mul_le_mul (bd _) ?_ (norm_nonneg _) (div_nonneg C0 (mul_nonneg (pow_nonneg δ0.le _) δ0.le)))
      rw [← dist_eq_norm]
      refine (hK.dist_le_mul _ _).trans (mul_le_mul_of_nonneg_left ?_ K0)
      rwa [dist_comm]
    have Rb : ‖R y‖ ≤ C / δ ^ n * (n * K) := by
      simp only [hR, norm_mul]
      refine mul_le_mul (bk _) ?_ (norm_nonneg _) (div_nonneg C0 (pow_nonneg δ0.le _))
      rw [Real.norm_eq_abs]
      exact abs_divg_le hK y
    refine (norm_add_le _ _).trans ((add_le_add PQ Rb).trans_eq ?_)
    have := δ0.ne'
    field_simp
    ring

/-- The flow carries no set of positive measure into a set of measure zero. -/
theorem quasiMeasurePreserving_flow (h : Tame V) (t : ℝ) : QuasiMeasurePreserving (flow h t) volume volume := by
  obtain ⟨K, hK⟩ := h.lipschitz
  exact ⟨(continuous_flow_right h t).measurable.aemeasurable,
    Measure.absolutelyContinuous_of_le_smul (map_flow_le h hK t)⟩

/-- **A weakly constant function is constant along the flow.** `V` is `Tame`; `u` is bounded and measurable, and
`∫ u div (ε V) = 0` for every once continuously differentiable `ε` of compact support. Then at every time `t` the
equation `u (φ_t x) = u x` holds for almost every `x`. -/
theorem comp_flow_ae_eq (h : Tame V) {u : (Fin n → ℝ) → ℝ} (mu : Measurable u) {M : ℝ} (bu : ∀ x, ‖u x‖ ≤ M)
    (weak : ∀ ε : (Fin n → ℝ) → ℝ, ContDiff ℝ 1 ε → HasCompactSupport ε →
      ∫ x, u x * BasinInt.divg (fun y => ε y • V y) x = 0) (t : ℝ) : ∀ᵐ x, u (flow h t x) = u x := by
  obtain ⟨A, A0, sm⟩ := exists_smoothing h mu bu weak
  have sm' : ∀ δ : ℝ, ∃ g : (Fin n → ℝ) → ℝ, 0 < δ → ContDiff ℝ 1 g ∧
      ∀ x, ‖g x - u x‖ ≤ A * meanGap u δ x ∧ ‖fderiv ℝ g x (V x)‖ ≤ A * meanGap u δ x := by
    intro δ
    by_cases δ0 : 0 < δ
    · obtain ⟨g, hg⟩ := sm δ δ0
      exact ⟨g, fun _ => hg⟩
    · exact ⟨0, fun c => absurd c δ0⟩
  choose g hg using sm'
  have good := ae_tendsto_meanGap mu bu
  set N := toMeasurable volume {x | ¬ Tendsto (fun δ => meanGap u δ x) (𝓝[>] 0) (𝓝 0)} with hN
  have N0 : volume N = 0 := by
    rw [hN, measure_toMeasurable]
    exact ae_iff.1 good
  have off : ∀ y ∉ N, Tendsto (fun δ => meanGap u δ y) (𝓝[>] 0) (𝓝 0) := by
    intro y hy
    by_contra c
    exact hy (subset_toMeasurable _ _ c)
  -- almost every path spends almost no time in the bad set
  have along : ∀ᵐ x, ∀ᵐ s : ℝ, flow h s x ∉ N := by
    refine (Measure.ae_ae_comm (p := fun x s => flow h s x ∉ N) ?_).2 (Eventually.of_forall fun s => ?_)
    · exact (((continuous_flow h).comp continuous_swap).measurable (measurableSet_toMeasurable _ _)).compl
    · exact (quasiMeasurePreserving_flow h s).ae (measure_eq_zero_iff_ae_notMem.1 N0)
  filter_upwards [good, (quasiMeasurePreserving_flow h t).ae good, along] with x hx htx hs
  have lim : ∀ y, Tendsto (fun δ => meanGap u δ y) (𝓝[>] 0) (𝓝 0) →
      Tendsto (fun δ => g δ y) (𝓝[>] 0) (𝓝 (u y)) := by
    intro y hy
    have z := hy.const_mul A
    rw [mul_zero] at z
    refine tendsto_iff_norm_sub_tendsto_zero.2 (squeeze_zero' (Eventually.of_forall fun _ => norm_nonneg _) ?_ z)
    filter_upwards [self_mem_nhdsWithin] with δ δ0
    exact ((hg δ δ0).2 y).1
  have cont : ∀ δ : ℝ, 0 < δ → Continuous fun s => fderiv ℝ (g δ) (flow h s x) (V (flow h s x)) := by
    intro δ δ0
    exact (((hg δ δ0).1.continuous_fderiv one_ne_zero).clm_apply h.smooth.continuous).comp
      ((continuous_flow h).comp (continuous_id.prodMk continuous_const))
  have int : Tendsto (fun δ => ∫ s in (0 : ℝ)..t, fderiv ℝ (g δ) (flow h s x) (V (flow h s x))) (𝓝[>] 0)
      (𝓝 (∫ _ in (0 : ℝ)..t, (0 : ℝ))) := by
    refine intervalIntegral.tendsto_integral_filter_of_dominated_convergence (fun _ => A * (2 * M * 4 ^ n))
      ?_ ?_ intervalIntegrable_const ?_
    · filter_upwards [self_mem_nhdsWithin] with δ δ0
      exact (cont δ δ0).aestronglyMeasurable
    · filter_upwards [self_mem_nhdsWithin] with δ δ0
      exact Eventually.of_forall fun s _ =>
        ((hg δ δ0).2 _).2.trans (mul_le_mul_of_nonneg_left (meanGap_le bu δ0 _) A0)
    · filter_upwards [hs] with s hs' _
      have z := (off _ hs').const_mul A
      rw [mul_zero] at z
      refine squeeze_zero_norm' ?_ z
      filter_upwards [self_mem_nhdsWithin] with δ δ0
      exact ((hg δ δ0).2 _).2
  have ftc : (fun δ => ∫ s in (0 : ℝ)..t, fderiv ℝ (g δ) (flow h s x) (V (flow h s x)))
      =ᶠ[𝓝[>] 0] fun δ => g δ (flow h t x) - g δ x := by
    filter_upwards [self_mem_nhdsWithin] with δ δ0
    have d : ∀ s, HasDerivAt (fun s => g δ (flow h s x)) (fderiv ℝ (g δ) (flow h s x) (V (flow h s x))) s :=
      fun s => ((hg δ δ0).1.differentiable one_ne_zero _).hasFDerivAt.comp_hasDerivAt s (sol_flow h x s)
    rw [intervalIntegral.integral_eq_sub_of_hasDerivAt (fun s _ => d s) ((cont δ δ0).intervalIntegrable _ _),
      flow_zero]
  have e := tendsto_nhds_unique ((lim _ htx).sub (lim _ hx)) (int.congr' ftc)
  rw [intervalIntegral.integral_zero] at e
  exact sub_eq_zero.1 e

/-! ### Regions -/

/-- A region over which `∫ div (ε V)` vanishes for every test function `ε` is preserved by the flow of `V`, except for a
set of measure zero. -/
theorem flow_mem_ae_iff_of_closed (h : Tame V) {Ω : Set (Fin n → ℝ)} (mΩ : NullMeasurableSet Ω volume)
    (closed : ∀ ε : (Fin n → ℝ) → ℝ, ContDiff ℝ 1 ε → HasCompactSupport ε →
      ∫ x in Ω, BasinInt.divg (fun y => ε y • V y) x = 0) (t : ℝ) : ∀ᵐ x, flow h t x ∈ Ω ↔ x ∈ Ω := by
  set W := toMeasurable volume Ω with hW
  have mW : MeasurableSet W := measurableSet_toMeasurable _ _
  have e : W =ᵐ[volume] Ω := mΩ.toMeasurable_ae_eq
  set u : (Fin n → ℝ) → ℝ := W.indicator fun _ => 1 with hu
  have weak : ∀ ε : (Fin n → ℝ) → ℝ, ContDiff ℝ 1 ε → HasCompactSupport ε →
      ∫ x, u x * BasinInt.divg (fun y => ε y • V y) x = 0 := by
    intro ε cε sε
    rw [← closed ε cε sε, ← setIntegral_congr_set e, ← integral_indicator mW]
    refine integral_congr_ae (Eventually.of_forall fun x => ?_)
    by_cases hx : x ∈ W <;> simp [hu, hx]
  have key := comp_flow_ae_eq h (u := u) (measurable_const.indicator mW) (M := 1)
    (fun x => (norm_indicator_le_norm_self _ _).trans_eq norm_one) weak t
  have eΩ : ∀ᵐ x, x ∈ W ↔ x ∈ Ω := eventuallyEqSet_iff.1 e
  filter_upwards [key, eΩ, (quasiMeasurePreserving_flow h t).ae eΩ] with x k a b
  rw [← a, ← b]
  by_cases h1 : flow h t x ∈ W <;> by_cases h2 : x ∈ W <;> simp [hu, h1, h2] at k ⊢

/-- A region that the flow preserves up to measure zero at each time is, up to measure zero, a region that no solution
enters or leaves: the points whose solution is in the region at almost every time. -/
theorem exists_invariant_ae_eq (h : Tame V) {Ω : Set (Fin n → ℝ)} (mΩ : NullMeasurableSet Ω volume)
    (inv : ∀ t, ∀ᵐ x, flow h t x ∈ Ω ↔ x ∈ Ω) : ∃ W, MeasurableSet W ∧ Invariant V W ∧ W =ᵐ[volume] Ω := by
  set B := toMeasurable volume Ω with hB
  have mB : MeasurableSet B := measurableSet_toMeasurable _ _
  have e : ∀ᵐ x, x ∈ B ↔ x ∈ Ω := eventuallyEqSet_iff.1 mΩ.toMeasurable_ae_eq
  have invB : ∀ t, ∀ᵐ x, flow h t x ∈ B ↔ x ∈ B := by
    intro t
    filter_upwards [inv t, e, (quasiMeasurePreserving_flow h t).ae e] with x a b c
    rw [c, a, b]
  have mS : MeasurableSet {p : (Fin n → ℝ) × ℝ | flow h p.2 p.1 ∈ B} :=
    ((continuous_flow h).comp continuous_swap).measurable mB
  refine ⟨{x | ∀ᵐ s : ℝ, flow h s x ∈ B}, ?_, ?_, ?_⟩
  · have : {x | ∀ᵐ s : ℝ, flow h s x ∈ B}
        = (fun x => volume (Prod.mk x ⁻¹' {p : (Fin n → ℝ) × ℝ | flow h p.2 p.1 ∈ B}ᶜ)) ⁻¹' {0} := by
      ext x
      exact ae_iff
    rw [this]
    exact measurable_measure_prodMk_left mS.compl (measurableSet_singleton 0)
  · intro γ hγ h0 t
    have eγ := Sol.eq_flow h hγ
    change ∀ᵐ s : ℝ, flow h s (γ 0) ∈ B at h0
    change ∀ᵐ s : ℝ, flow h s (γ t) ∈ B
    have : ∀ᵐ s : ℝ, flow h (s + t) (γ 0) ∈ B :=
      (measurePreserving_add_right volume t).quasiMeasurePreserving.ae (p := fun s => flow h s (γ 0) ∈ B) h0
    filter_upwards [this] with s hs
    rwa [congrFun eγ t, flow_add]
  · refine eventuallyEqSet_iff.2 ?_
    have swap : ∀ᵐ x, ∀ᵐ s : ℝ, (flow h s x ∈ B ↔ x ∈ B) := by
      refine (Measure.ae_ae_comm (p := fun x s => (flow h s x ∈ B ↔ x ∈ B)) ?_).2 (Eventually.of_forall invB)
      exact measurableSet_setOfPred.2 ((measurableSet_setOfPred.1 mS).iff (measurableSet_setOfPred.1 (measurable_fst mB)))
    filter_upwards [swap, e] with x hx ex
    rw [← ex]
    constructor
    · intro m
      obtain ⟨s, a, b⟩ := (m.and hx).exists
      exact b.1 a
    · intro m
      filter_upwards [hx] with s hs
      exact hs.2 m

/-- The image of a region under the flow at time `t` is its preimage under the flow at time `-t`. -/
theorem image_flow_eq_preimage (h : Tame V) (t : ℝ) (Ω : Set (Fin n → ℝ)) : flow h t '' Ω = flow h (-t) ⁻¹' Ω :=
  congrFun (image_eq_preimage_of_inverse (flow_neg_flow h t) (flow_flow_neg h t)) Ω

variable {ρ : (Fin n → ℝ) → ℝ} {Ω : Set (Fin n → ℝ)}

/-- **A closed region is preserved by the gradient flow.** If `∫_Ω div (ε ∇ρ) = 0` for every test function `ε`, then at
every time the flow carries `Ω` onto itself except for a set of measure zero. -/
theorem gradient_closed_image_flow (h : Tame (gradient ρ)) (mΩ : NullMeasurableSet Ω volume) (c : GradientClosed ρ Ω)
    (t : ℝ) : volume (symmDiff (flow h t '' Ω) Ω) = 0 := by
  rw [measure_symmDiff_eq_zero_iff, image_flow_eq_preimage]
  exact eventuallyEqSet_iff.2 (flow_mem_ae_iff_of_closed h mΩ c (-t))

/-- **Closed means equal, up to measure zero, to a region that no gradient path enters or leaves.** -/
theorem gradient_closed_iff_exists_invariant (h : Tame (gradient ρ)) (mΩ : NullMeasurableSet Ω volume) :
    GradientClosed ρ Ω ↔ ∃ W, MeasurableSet W ∧ Invariant (gradient ρ) W ∧ W =ᵐ[volume] Ω := by
  refine ⟨fun c => exists_invariant_ae_eq h mΩ (flow_mem_ae_iff_of_closed h mΩ c), ?_⟩
  rintro ⟨W, mW, iW, e⟩ ε cε sε
  rw [← setIntegral_congr_set e]
  exact gradient_closed_of_invariant h mW iW ε cε sε

/-- **The gradient form closes exactly the regions that the gradient flow preserves**, up to sets of measure zero. -/
theorem gradient_closed_iff_ae_invariant (h : Tame (gradient ρ)) (mΩ : NullMeasurableSet Ω volume) :
    GradientClosed ρ Ω ↔ ∀ t, volume (symmDiff (flow h t '' Ω) Ω) = 0 := by
  refine ⟨fun c t => gradient_closed_image_flow h mΩ c t, fun H => ?_⟩
  refine (gradient_closed_iff_exists_invariant h mΩ).2 (exists_invariant_ae_eq h mΩ fun t => ?_)
  have := H (-t)
  rw [measure_symmDiff_eq_zero_iff, image_flow_eq_preimage, neg_neg] at this
  exact eventuallyEqSet_iff.1 this

/-! ### Basins -/

/-- If a region that the flow preserves contains a neighbourhood of `a`, it contains the basin of `a`, in both cases up
to measure zero. -/
theorem basin_ae_subset (h : Tame V) (inv : ∀ t, ∀ᵐ x, flow h t x ∈ Ω ↔ x ∈ Ω) {a : Fin n → ℝ}
    {U : Set (Fin n → ℝ)} (hU : U ∈ 𝓝 a) (sub : ∀ᵐ x, x ∈ U → x ∈ Ω) : ∀ᵐ x, x ∈ basin V a → x ∈ Ω := by
  have inv' : ∀ᵐ x, ∀ k : ℕ, (flow h k x ∈ Ω ↔ x ∈ Ω) := ae_all_iff.2 fun k => inv k
  have sub' : ∀ᵐ x, ∀ k : ℕ, flow h k x ∈ U → flow h k x ∈ Ω :=
    ae_all_iff.2 fun k => (quasiMeasurePreserving_flow h k).ae sub
  filter_upwards [inv', sub'] with x i s ⟨γ, hγ, hl⟩
  have fwd : Traj V x (fun t => flow h t x) := ⟨flow_zero h x, fun t _ => sol_flow h x t⟩
  have lim : Tendsto (fun t => flow h t x) atTop (𝓝 a) :=
    hl.congr' ((eventually_ge_atTop 0).mono fun t ht => Traj.unique h.smooth hγ fwd ht)
  obtain ⟨k, hk⟩ := ((lim.comp tendsto_natCast_atTop_atTop).eventually hU).exists
  exact (i k).1 (s k hk)

/-- **Closed regions and atoms.** Take countably many points `a i` and a closed region `Ω`. Suppose that for each `i` the
region contains a neighbourhood of `a i`, or misses one, both up to measure zero, or that the basin of `a i` has measure
zero. Then the part of `Ω` inside these basins is, up to measure zero, the union of the whole basins of those `a i` of which
it contains a neighbourhood. Nothing is said about points in none of the basins. -/
theorem gradient_closed_inter_iUnion_basin (h : Tame (gradient ρ)) (mΩ : NullMeasurableSet Ω volume)
    (c : GradientClosed ρ Ω) {I : Type*} [Countable I] {a : I → (Fin n → ℝ)}
    (sides : ∀ i, (∃ U ∈ 𝓝 (a i), ∀ᵐ x, x ∈ U → x ∈ Ω) ∨ (∃ U ∈ 𝓝 (a i), ∀ᵐ x, x ∈ U → x ∉ Ω)
      ∨ volume (basin (gradient ρ) (a i)) = 0) :
    (Ω ∩ ⋃ i, basin (gradient ρ) (a i) : Set (Fin n → ℝ))
      =ᵐ[volume] ⋃ i ∈ {i | ∃ U ∈ 𝓝 (a i), ∀ᵐ x, x ∈ U → x ∈ Ω}, basin (gradient ρ) (a i) := by
  have inv := flow_mem_ae_iff_of_closed h mΩ c
  have out : ∀ t, ∀ᵐ x, flow h t x ∈ Ωᶜ ↔ x ∈ Ωᶜ := fun t => (inv t).mono fun x hx => not_congr hx
  have each : ∀ i, ∀ᵐ x, x ∈ basin (gradient ρ) (a i) →
      (x ∈ Ω ↔ ∃ U ∈ 𝓝 (a i), ∀ᵐ x, x ∈ U → x ∈ Ω) := by
    intro i
    by_cases hi : ∃ U ∈ 𝓝 (a i), ∀ᵐ x, x ∈ U → x ∈ Ω
    · obtain ⟨U, hU, sub⟩ := id hi
      exact (basin_ae_subset h inv hU sub).mono fun x hx m => iff_of_true (hx m) hi
    · rcases (sides i).resolve_left hi with ⟨U, hU, sub⟩ | null
      · exact (basin_ae_subset h out hU sub).mono fun x hx m => iff_of_false (hx m) hi
      · exact (measure_eq_zero_iff_ae_notMem.1 null).mono fun x hx m => absurd m hx
  refine eventuallyEqSet_iff.2 ?_
  filter_upwards [ae_all_iff.2 each] with x e
  simp only [mem_inter_iff, mem_iUnion, exists_prop]
  exact ⟨fun ⟨m, j, hj⟩ => ⟨j, (e j hj).1 m, hj⟩, fun ⟨i, hi, m⟩ => ⟨(e i m).2 hi, i, m⟩⟩

/-- **Where the basins cover space, a closed region that does not cut through an attractor is a union of basins**, up to
measure zero. The condition at the points `a i` is that of `gradient_closed_inter_iUnion_basin`. -/
theorem gradient_closed_ae_eq_iUnion_basin (h : Tame (gradient ρ)) (mΩ : NullMeasurableSet Ω volume)
    (c : GradientClosed ρ Ω) {I : Type*} [Countable I] {a : I → (Fin n → ℝ)}
    (covers : ∀ᵐ x, ∃ i, x ∈ basin (gradient ρ) (a i))
    (sides : ∀ i, (∃ U ∈ 𝓝 (a i), ∀ᵐ x, x ∈ U → x ∈ Ω) ∨ (∃ U ∈ 𝓝 (a i), ∀ᵐ x, x ∈ U → x ∉ Ω)
      ∨ volume (basin (gradient ρ) (a i)) = 0) :
    Ω =ᵐ[volume] ⋃ i ∈ {i | ∃ U ∈ 𝓝 (a i), ∀ᵐ x, x ∈ U → x ∈ Ω}, basin (gradient ρ) (a i) := by
  refine eventuallyEqSet_iff.2 ?_
  filter_upwards [covers, eventuallyEqSet_iff.1 (gradient_closed_inter_iUnion_basin h mΩ c sides)] with x hx e
  rw [← e]
  exact ⟨fun m => ⟨m, mem_iUnion.2 hx⟩, fun m => m.1⟩

/-- **A closed region need not be a union of basins.** There is a positive density on the line, vanishing at infinity, for
which the half line `x > 0` is closed, the basin of the origin is the whole line, and no family of basins has the half line
as its union, not even up to measure zero. The proof takes the Gaussian `exp (-x²)`. -/
theorem gradient_closed_not_union_of_basins : ∃ ρ : (Fin 1 → ℝ) → ℝ,
    ContDiff ℝ 2 ρ ∧ (∀ x, 0 < ρ x) ∧ Tendsto ρ (cocompact (Fin 1 → ℝ)) (𝓝 0) ∧ Tame (gradient ρ) ∧
      basin (gradient ρ) 0 = univ ∧ GradientClosed ρ {x | 0 < x 0} ∧
      ∀ S : Set (Fin 1 → ℝ), ¬ {x : Fin 1 → ℝ | 0 < x 0} =ᵐ[volume] ⋃ a ∈ S, basin (gradient ρ) a := by
  set ρ : (Fin 1 → ℝ) → ℝ := fun x => Real.exp (-(x 0) ^ 2) with hρ
  have c2 : ContDiff ℝ 2 ρ := Real.contDiff_exp.comp ((contDiff_apply ℝ (fun _ : Fin 1 => ℝ) 0).pow 2).neg
  have pos : ∀ x, 0 < ρ x := fun x => Real.exp_pos _
  have nrm : ∀ x : Fin 1 → ℝ, ‖x‖ = ‖x 0‖ := fun x =>
    le_antisymm ((pi_norm_le_iff_of_nonneg (norm_nonneg _)).2 fun i => by rw [Fin.eq_zero i]) (norm_le_pi_norm x 0)
  have dec : Tendsto ρ (cocompact (Fin 1 → ℝ)) (𝓝 0) := by
    have e : ρ = (fun r : ℝ => Real.exp (-r ^ 2)) ∘ fun x => ‖x‖ := by
      funext x
      simp only [hρ, Function.comp, nrm, Real.norm_eq_abs, sq_abs]
    rw [e]
    exact (Real.tendsto_exp_atBot.comp (tendsto_neg_atTop_atBot.comp (tendsto_pow_atTop two_ne_zero))).comp
      tendsto_norm_cocompact_atTop
  -- the gradient, written out
  set f : ℝ → ℝ := fun s => Real.exp (-s ^ 2) * -(2 * s) with hf
  have grad : ∀ x k, gradient ρ x k = f (x 0) := by
    intro x k
    have p : HasFDerivAt (fun y : Fin 1 → ℝ => y 0)
        (ContinuousLinearMap.proj (R := ℝ) (φ := fun _ : Fin 1 => ℝ) 0) x := hasFDerivAt_apply 0 x
    have d : HasFDerivAt ρ (Real.exp (-(x 0) ^ 2) •
        -((2 • x 0 ^ (2 - 1)) • ContinuousLinearMap.proj (R := ℝ) (φ := fun _ : Fin 1 => ℝ) 0)) x :=
      ((p.pow 2).neg).exp
    change fderiv ℝ ρ x (Pi.single k 1) = f (x 0)
    rw [d.fderiv, Fin.eq_zero k]
    simp [hf]
  have df : ∀ s, HasDerivAt f (Real.exp (-s ^ 2) * (4 * s ^ 2 - 2)) s := by
    intro s
    have a := ((hasDerivAt_pow 2 s).neg).exp
    have b := ((hasDerivAt_id s).const_mul (2 : ℝ)).neg
    refine (a.mul b).congr_deriv ?_
    simp only [Pi.neg_apply, id_eq]
    push_cast
    ring
  have small : ∀ s : ℝ, Real.exp (-s ^ 2) * (s ^ 2 + 1) ≤ 1 := by
    intro s
    refine (mul_le_mul_of_nonneg_left (Real.add_one_le_exp (s ^ 2)) (Real.exp_pos _).le).trans_eq ?_
    rw [← Real.exp_add, neg_add_cancel, Real.exp_zero]
  have tame : Tame (gradient ρ) := by
    refine ⟨contDiff_gradient c2, ⟨1, fun x => ?_⟩, 6, LipschitzWith.of_dist_le_mul fun x y => ?_⟩
    · refine (pi_norm_le_iff_of_nonneg zero_le_one).2 fun k => ?_
      rw [grad, Real.norm_eq_abs, hf, abs_mul, abs_of_pos (Real.exp_pos _), abs_neg]
      refine (mul_le_mul_of_nonneg_left ?_ (Real.exp_pos _).le).trans (small (x 0))
      rw [abs_le]
      constructor <;> nlinarith [sq_nonneg (x 0 - 1), sq_nonneg (x 0 + 1)]
    · have lip : LipschitzWith 6 f := by
        refine lipschitzWith_of_nnNorm_deriv_le (fun s => (df s).differentiableAt) fun s => ?_
        rw [← NNReal.coe_le_coe, coe_nnNorm, (df s).deriv, Real.norm_eq_abs, abs_mul, abs_of_pos (Real.exp_pos _)]
        have a : |4 * s ^ 2 - 2| ≤ 4 * s ^ 2 + 2 := by
          rw [abs_le]
          constructor <;> nlinarith [sq_nonneg s]
        refine (mul_le_mul_of_nonneg_left a (Real.exp_pos _).le).trans ?_
        have b := small s
        have c : (0 : ℝ) ≤ Real.exp (-s ^ 2) * s ^ 2 := mul_nonneg (Real.exp_pos _).le (sq_nonneg s)
        push_cast
        nlinarith [Real.exp_pos (-s ^ 2)]
      refine (dist_pi_le_iff (mul_nonneg (NNReal.coe_nonneg _) dist_nonneg)).2 fun k => ?_
      rw [grad, grad]
      exact (lip.dist_le_mul _ _).trans (mul_le_mul_of_nonneg_left (dist_le_pi_dist x y 0) (NNReal.coe_nonneg _))
  have crit : ∀ p, gradient ρ p = 0 → p = 0 := by
    intro p hp
    have e : f (p 0) = 0 := by rw [← grad p 0, hp, Pi.zero_apply]
    have z : p 0 = 0 := by simpa [hf, (Real.exp_pos _).ne'] using e
    funext k
    rw [Fin.eq_zero k, z, Pi.zero_apply]
  have rest0 : gradient ρ 0 = 0 := by
    funext k
    rw [grad]
    simp [hf]
  have all : basin (gradient ρ) 0 = univ := by
    refine eq_univ_of_forall fun x => unimodal_basin c2 dec (a := 0) (fun p hp => ?_) (pos x)
    exact mem_singleton_iff.2 (crit p hp.1)
  have inv : Invariant (gradient ρ) {x | 0 < x 0} := by
    intro γ hγ h0 t
    by_contra c
    replace c : γ t 0 ≤ 0 := not_lt.1 c
    have h0' : 0 < γ 0 0 := h0
    have cont : Continuous fun s => γ s 0 :=
      (continuous_apply 0).comp (continuous_iff_continuousAt.2 fun s => (hγ s).continuousAt)
    obtain ⟨s, hs⟩ := mem_range_of_exists_le_of_exists_ge cont ⟨t, c⟩ ⟨0, h0'.le⟩
    have zero : γ s = 0 := by
      funext k
      rw [Fin.eq_zero k, Pi.zero_apply]
      exact hs
    have still : Sol (gradient ρ) fun _ => (0 : Fin 1 → ℝ) := fun r => by
      rw [rest0]
      exact hasDerivAt_const r 0
    have e : (fun r => γ (r + s)) = fun _ => 0 := by
      have a := Sol.eq_flow tame (hγ.shift s)
      have b := Sol.eq_flow tame still
      simp only [zero_add] at a
      rw [a, zero]
      exact b.symm
    have z := congrFun e (-s)
    rw [neg_add_cancel] at z
    rw [z] at h0'
    exact lt_irrefl _ h0'
  have half : MeasurableSet {x : Fin 1 → ℝ | 0 < x 0} := measurableSet_lt measurable_const (measurable_pi_apply 0)
  refine ⟨ρ, c2, pos, dec, tame, all, gradient_closed_of_invariant tame half inv, fun S hS => ?_⟩
  have up : volume {x : Fin 1 → ℝ | 0 < x 0} ≠ 0 :=
    (isOpen_lt continuous_const (continuous_apply 0)).measure_ne_zero volume ⟨fun _ => 1, by simp⟩
  have down : volume {x : Fin 1 → ℝ | x 0 < 0} ≠ 0 :=
    (isOpen_lt (continuous_apply 0) continuous_const).measure_ne_zero volume ⟨fun _ => -1, by simp⟩
  by_cases h0 : (0 : Fin 1 → ℝ) ∈ S
  · have e : (⋃ a ∈ S, basin (gradient ρ) a) = univ :=
      eq_univ_of_forall fun x => mem_iUnion₂.2 ⟨0, h0, all ▸ mem_univ x⟩
    rw [e, ae_eq_univ] at hS
    refine down (measure_mono_null (fun x hx => ?_) hS)
    exact fun m => lt_asymm (show x 0 < 0 from hx) (show 0 < x 0 from m)
  · have e : (⋃ a ∈ S, basin (gradient ρ) a) = ∅ := by
      refine eq_empty_of_forall_notMem fun x hx => ?_
      obtain ⟨a, ha, m⟩ := mem_iUnion₂.1 hx
      have a0 : a ≠ 0 := fun c => h0 (c ▸ ha)
      rw [basin_eq_empty tame.smooth.continuous.continuousAt (fun c => a0 (crit a c))] at m
      exact m
    rw [e, ae_eq_empty] at hS
    exact up hS

end QtaimProofs.ClosedRegions
