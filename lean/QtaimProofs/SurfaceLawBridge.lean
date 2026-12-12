import Mathlib.Analysis.Calculus.MeanValue
import Mathlib.Analysis.Calculus.Deriv.MeanValue
import Mathlib.Topology.MetricSpace.HausdorffDistance
import QtaimProofs.SurfaceLawRegion
import QtaimProofs.SelectorDetermination
import QtaimProofs.BasinBoundaryFlux

/-!
# The surface law, part 3: pointwise zero flux on a regular boundary gives invariance

`Invariant.fderiv_boundary_eq_zero` shows that the boundary of a region that no gradient path enters or leaves has
zero flux at each point where it has a defining function. This module proves the converse, under stated conditions.

* `exists_flow_mem_of_isLittleO` is an invariance theorem for closed sets in the manner of Nagumo and of Bony and
  Brezis. A compact set `Z` through `x` that the flow of a Lipschitz field leaves only by `o(s)` in time `s`, from each
  of its points near `x`, holds the orbit of `x` for a short time. The proof compares the distance from the orbit to
  `Z` with an exponential, by the one-sided slope comparison of Mathlib.
* `exists_zero_near` is the estimate that a function with a derivative bounded below along a fixed direction has a
  zero near each point, within a fixed multiple of the size of the function there.
* `IsDefiningAt.flow_mem_frontier` is the local statement. Let `g` be a defining function at the boundary point `x`
  with a derivative that is not zero, and let the field be tangent to the level set of `g` (zero derivative of `g`
  along the field at nearby frontier points). Then the orbit of `x` stays in the frontier of `Ω` for a short time,
  in both directions. Only continuous differentiability of `g` is used: no second derivative, no existence theorem
  for solutions of a differential equation with a merely continuous right side.
* `invariant_of_zero_flux` is the global statement. For a tame field, a regular open region whose frontier is regular
  off a set `S` of null saturation, and zero flux at the regular frontier points, the region is invariant.
* `ae_eq_basin_of_zero_flux` joins it to the determination theorem: such a region around a point `a`, with no other
  peak of the density in its closure, agrees almost everywhere with the basin of `a`.
-/

open Filter Set MeasureTheory
open scoped Topology NNReal

namespace QtaimProofs.SurfaceLaw

open QtaimProofs.BasinInt

variable {n : ℕ} {V : (Fin n → ℝ) → (Fin n → ℝ)}

/-! ### An invariance theorem for closed sets -/

/-- The exponential bound that the Lipschitz estimate of the flow leaves: for small positive `σ`,
`exp (L σ) ≤ 1 + (L + 1) σ`. -/
theorem eventually_exp_le (L : ℝ) : ∀ᶠ σ in 𝓝[>] (0 : ℝ), Real.exp (L * σ) ≤ 1 + (L + 1) * σ := by
  have hd : HasDerivAt (fun σ : ℝ => Real.exp (L * σ)) (Real.exp (L * 0) * (L * 1)) 0 :=
    ((hasDerivAt_id' (0 : ℝ)).const_mul L).exp
  have hd' : HasDerivAt (fun σ : ℝ => Real.exp (L * σ)) L 0 := by simpa using hd
  have hs := hasDerivAt_iff_tendsto_slope.1 hd'
  have hlt : ∀ᶠ σ in 𝓝[≠] (0 : ℝ), slope (fun σ : ℝ => Real.exp (L * σ)) 0 σ < L + 1 :=
    hs.eventually (gt_mem_nhds (lt_add_one L))
  have hlt' : ∀ᶠ σ in 𝓝[>] (0 : ℝ), slope (fun σ : ℝ => Real.exp (L * σ)) 0 σ < L + 1 :=
    hlt.filter_mono (nhdsWithin_mono _ fun t ht => ne_of_gt ht)
  filter_upwards [hlt', self_mem_nhdsWithin] with σ hσ hpos
  have hpos' : (0 : ℝ) < σ := hpos
  rw [slope_def_field] at hσ
  simp only [mul_zero, Real.exp_zero, sub_zero] at hσ
  rw [div_lt_iff₀ hpos'] at hσ
  linarith

/-- **A closed set that the flow can leave only to higher order holds the orbit of a point for a short time.** Let `Z`
be closed and `x` a point of `Z`. Suppose that from every point `z` of `Z` within `r` of `x` the flow leaves `Z` by
`o(s)` in time `s`: the distance from the point `φ_s z` to `Z` is at most `ε s` for every `ε > 0` and small `s > 0`.
Then for some `T > 0` the point `φ_t x` lies in `Z` for `0 ≤ t ≤ T`. The field is tame, so the flow is Lipschitz in the
starting point; the proof bounds the distance from the orbit to `Z` by an exponential. -/
theorem exists_flow_mem_of_isLittleO (h : Tame V) {Z : Set (Fin n → ℝ)} (hZ : IsClosed Z) {x : Fin n → ℝ}
    (hx : x ∈ Z) {r : ℝ} (hr : 0 < r)
    (tang : ∀ z ∈ Z, dist z x ≤ r → ∀ ε > 0, ∀ᶠ s in 𝓝[>] (0 : ℝ), Metric.infDist (flow h s z) Z ≤ ε * s) :
    ∃ T > 0, ∀ t ∈ Icc (0 : ℝ) T, flow h t x ∈ Z := by
  obtain ⟨M, hM⟩ := h.bounded
  obtain ⟨K, hK⟩ := h.lipschitz
  have hM0 : 0 ≤ M := (norm_nonneg _).trans (hM x)
  set L : ℝ := (K : ℝ) with hL
  have hL0 : 0 ≤ L := K.coe_nonneg
  set T : ℝ := r / (4 * (M + 1)) with hT
  have hTpos : 0 < T := by positivity
  have hT4 : 4 * (M + 1) * T = r := by rw [hT]; field_simp
  refine ⟨T, hTpos, ?_⟩
  have hZne : Z.Nonempty := ⟨x, hx⟩
  set D : ℝ → ℝ := fun t => Metric.infDist (flow h t x) Z with hD
  have horb : Continuous fun t : ℝ => flow h t x :=
    (continuous_flow h).comp (continuous_id.prodMk continuous_const)
  have hDcont : Continuous D := (Metric.continuous_infDist_pt Z).comp horb
  have hD0 : D 0 = 0 := by
    simp only [hD, flow_zero]
    exact Metric.infDist_zero_of_mem hx
  have hDnn : ∀ t, 0 ≤ D t := fun t => Metric.infDist_nonneg
  -- the slope bound at each time before `T`
  have key : ∀ t ∈ Ico (0 : ℝ) T, ∀ r' : ℝ, (L + 1) * D t < r' → ∃ᶠ s in 𝓝[>] t, slope D t s < r' := by
    intro t ht r' hr'
    obtain ⟨z, hzZ, hz⟩ := hZ.exists_infDist_eq_dist hZne (flow h t x)
    have hDt : D t = dist (flow h t x) z := hz
    have hzx : dist z x ≤ r := by
      have h1 : dist (flow h t x) x ≤ M * t := by
        have := norm_flow_sub_le h hM 0 t x
        rw [flow_zero, Real.norm_of_nonneg (by simpa using ht.1)] at this
        simpa [dist_eq_norm] using this
      have h2 : D t ≤ dist (flow h t x) x := Metric.infDist_le_dist_of_mem hx
      have h3 : dist z x ≤ dist z (flow h t x) + dist (flow h t x) x := dist_triangle _ _ _
      rw [dist_comm z (flow h t x), ← hDt] at h3
      have h4 : M * t ≤ M * T := mul_le_mul_of_nonneg_left ht.2.le hM0
      nlinarith
    have htz := tang z hzZ hzx
    set ε : ℝ := (r' - (L + 1) * D t) / 2 with hε
    have hεpos : 0 < ε := by rw [hε]; linarith
    have ev : ∀ᶠ σ in 𝓝[>] (0 : ℝ), D (t + σ) ≤ D t + ((L + 1) * D t + ε) * σ := by
      filter_upwards [htz ε hεpos, eventually_exp_le L, self_mem_nhdsWithin] with σ h1 h2 hσ
      have hσ' : (0 : ℝ) < σ := hσ
      have hdist := dist_flow_le_of_nonneg h hK hσ'.le (flow h t x) z
      rw [← hDt] at hdist
      have hflow : flow h (t + σ) x = flow h σ (flow h t x) := by rw [add_comm, flow_add]
      have h5 : D (t + σ) ≤ Metric.infDist (flow h σ z) Z + dist (flow h σ (flow h t x)) (flow h σ z) := by
        simp only [hD]
        rw [hflow]
        exact Metric.infDist_le_infDist_add_dist
      have h6 : D t * Real.exp (L * σ) ≤ D t * (1 + (L + 1) * σ) := mul_le_mul_of_nonneg_left h2 (hDnn t)
      nlinarith
    obtain ⟨u, hu, hsub⟩ := mem_nhdsGT_iff_exists_Ioo_subset.1 ev
    have hu' : (0 : ℝ) < u := hu
    have hev2 : ∀ᶠ s in 𝓝[>] t, D s ≤ D t + ((L + 1) * D t + ε) * (s - t) := by
      filter_upwards [Ioo_mem_nhdsGT (show t < t + u by linarith)] with s hs
      have := hsub (show s - t ∈ Ioo 0 u from ⟨by linarith [hs.1], by linarith [hs.2]⟩)
      simpa using this
    have hr'eq : r' = (L + 1) * D t + 2 * ε := by rw [hε]; ring
    refine (hev2.and self_mem_nhdsWithin).frequently.mono fun s ⟨hs, hst⟩ => ?_
    have hst' : t < s := hst
    rw [slope_def_field, div_lt_iff₀ (sub_pos.2 hst')]
    nlinarith [mul_pos hεpos (sub_pos.2 hst')]
  -- the comparison with an exponential
  have fence : ∀ ε₀ : ℝ, 0 < ε₀ → ∀ t ∈ Icc (0 : ℝ) T, D t ≤ ε₀ * Real.exp ((L + 2) * t) := by
    intro ε₀ hε₀
    have hB : ∀ t : ℝ, HasDerivAt (fun t : ℝ => ε₀ * Real.exp ((L + 2) * t))
        (ε₀ * (Real.exp ((L + 2) * t) * ((L + 2) * 1))) t :=
      fun t => (((hasDerivAt_id' t).const_mul (L + 2)).exp).const_mul ε₀
    refine image_le_of_liminf_slope_right_lt_deriv_boundary (f := D) (f' := fun t => (L + 1) * D t)
      hDcont.continuousOn key (B := fun t : ℝ => ε₀ * Real.exp ((L + 2) * t)) ?_ hB ?_
    · simpa [hD0] using hε₀.le
    · intro t ht heq
      have hpos := mul_pos hε₀ (Real.exp_pos ((L + 2) * t))
      change (L + 1) * D t < ε₀ * (Real.exp ((L + 2) * t) * ((L + 2) * 1))
      have heq' : D t = ε₀ * Real.exp ((L + 2) * t) := heq
      rw [heq']
      nlinarith
  intro t ht
  have hle : D t = 0 := by
    by_contra hne
    have hpos : 0 < D t := lt_of_le_of_ne (hDnn t) (Ne.symm hne)
    set E : ℝ := Real.exp ((L + 2) * T) with hE
    have hEpos : 0 < E := Real.exp_pos _
    have h1 := fence (D t / (2 * E)) (by positivity) t ht
    have hexp : Real.exp ((L + 2) * t) ≤ E :=
      Real.exp_le_exp.2 (mul_le_mul_of_nonneg_left ht.2 (by positivity))
    have h2 : D t / (2 * E) * Real.exp ((L + 2) * t) ≤ D t / (2 * E) * E :=
      mul_le_mul_of_nonneg_left hexp (by positivity)
    have h3 : D t / (2 * E) * E = D t / 2 := by field_simp
    linarith
  exact (hZ.mem_iff_infDist_zero hZne).2 hle

/-! ### A zero of a function near each point -/

/-- **A function whose derivative is bounded below along a fixed direction has a zero near each point.** Let `g` be
differentiable on a ball, with `g' u > 1/2` along a fixed direction `u` everywhere on it. If the segment of length
`2 ‖u‖ |g y|` about the point `y`, in the direction `u`, stays in the ball, then `g` has a zero within `2 ‖u‖ |g y|`
of `y`. The zero is found by the intermediate value theorem: `g` changes by more than `|g y|` along each half of
the segment. -/
theorem exists_zero_near {g : (Fin n → ℝ) → ℝ} {x u y : Fin n → ℝ} {R : ℝ}
    (hdiff : ∀ w ∈ Metric.ball x R, DifferentiableAt ℝ g w)
    (hder : ∀ w ∈ Metric.ball x R, (1 / 2 : ℝ) < fderiv ℝ g w u)
    (hy : dist y x + 2 * ‖u‖ * |g y| < R) :
    ∃ z, g z = 0 ∧ dist z y ≤ 2 * ‖u‖ * |g y| := by
  rcases eq_or_ne (g y) 0 with h0 | hne
  · exact ⟨y, h0, by simp [h0]⟩
  · set η := g y with hη
    set σ : ℝ := 2 * |η| with hσ
    have hηpos : 0 < |η| := abs_pos.2 hne
    have hσpos : 0 < σ := by positivity
    have hseg : ∀ s ∈ Icc (-σ) σ, y + s • u ∈ Metric.ball x R := by
      intro s hs
      rw [Metric.mem_ball]
      have habs : |s| ≤ σ := abs_le.2 hs
      calc dist (y + s • u) x ≤ dist (y + s • u) y + dist y x := dist_triangle _ _ _
        _ = |s| * ‖u‖ + dist y x := by
          rw [dist_eq_norm, add_sub_cancel_left, norm_smul, Real.norm_eq_abs]
        _ ≤ σ * ‖u‖ + dist y x := by gcongr
        _ < R := by rw [hσ]; nlinarith [norm_nonneg u]
    set φ : ℝ → ℝ := fun s => g (y + s • u) with hφ
    have hφd : ∀ s ∈ Icc (-σ) σ, HasDerivAt φ (fderiv ℝ g (y + s • u) u) s := by
      intro s hs
      have hline : HasDerivAt (fun s : ℝ => y + s • u) u s := by
        simpa using ((hasDerivAt_id s).smul_const u).const_add y
      exact ((hdiff _ (hseg s hs)).hasFDerivAt).comp_hasDerivAt s hline
    have hcont : ContinuousOn φ (Icc (-σ) σ) := fun s hs => (hφd s hs).continuousAt.continuousWithinAt
    have hdo : DifferentiableOn ℝ φ (interior (Icc (-σ) σ)) := fun s hs =>
      (hφd s (interior_subset hs)).differentiableAt.differentiableWithinAt
    have hge : ∀ s ∈ interior (Icc (-σ) σ), (1 / 2 : ℝ) ≤ deriv φ s := by
      intro s hs
      rw [(hφd s (interior_subset hs)).deriv]
      exact (hder _ (hseg s (interior_subset hs))).le
    have hmvt := Convex.mul_sub_le_image_sub_of_le_deriv (convex_Icc (-σ) σ) hcont hdo hge
    have hφ0 : φ 0 = η := by simp [hφ, hη]
    have hz : ∃ s ∈ Icc (-σ) σ, φ s = 0 := by
      rcases lt_or_gt_of_ne hne with hneg | hpos
      · have habs : |η| = -η := abs_of_neg hneg
        have h1 := hmvt 0 ⟨by linarith, hσpos.le⟩ σ ⟨by linarith, le_rfl⟩ hσpos.le
        have h2 : 0 ≤ φ σ := by rw [hφ0] at h1; nlinarith
        have hmem : (0 : ℝ) ∈ Icc (φ 0) (φ σ) := ⟨by rw [hφ0]; exact hneg.le, h2⟩
        have hsub : Icc (0 : ℝ) σ ⊆ Icc (-σ) σ := Icc_subset_Icc (by linarith) le_rfl
        obtain ⟨s, hs, hs0⟩ := intermediate_value_Icc hσpos.le (hcont.mono hsub) hmem
        exact ⟨s, hsub hs, hs0⟩
      · have habs : |η| = η := abs_of_pos hpos
        have h1 := hmvt (-σ) ⟨le_rfl, by linarith⟩ 0 ⟨by linarith, hσpos.le⟩ (by linarith)
        have h2 : φ (-σ) ≤ 0 := by rw [hφ0] at h1; nlinarith
        have hmem : (0 : ℝ) ∈ Icc (φ (-σ)) (φ 0) := ⟨h2, by rw [hφ0]; exact hpos.le⟩
        have hsub : Icc (-σ) (0 : ℝ) ⊆ Icc (-σ) σ := Icc_subset_Icc le_rfl hσpos.le
        obtain ⟨s, hs, hs0⟩ := intermediate_value_Icc (by linarith : -σ ≤ (0 : ℝ)) (hcont.mono hsub) hmem
        exact ⟨s, hsub hs, hs0⟩
    obtain ⟨s, hs, hs0⟩ := hz
    refine ⟨y + s • u, hs0, ?_⟩
    rw [dist_eq_norm, add_sub_cancel_left, norm_smul, Real.norm_eq_abs]
    have habs : |s| ≤ σ := abs_le.2 hs
    calc |s| * ‖u‖ ≤ σ * ‖u‖ := by gcongr
      _ = 2 * ‖u‖ * |η| := by rw [hσ]; ring

/-! ### The flow leaves a zero set of a function only to higher order -/

/-- **The flow leaves the zero set of a tangent function only to higher order.** Let `g` be differentiable on the
ball of radius `R` about `x`, with `g' u > 1/2` there, and let the field `V` be tangent to the zero set of `g`
(`g' (V w) = 0` where `g w = 0`). Put `Z = {w : dist w x ≤ ρ and g w = 0}`, with `2 ρ < R`. From a point `z` of `Z`
within `ρ / 2` of `x` the flow reaches, in small time `s`, a point whose distance to `Z` is at most `ε s`. -/
theorem infDist_flow_le (h : Tame V) {g : (Fin n → ℝ) → ℝ} {x u : Fin n → ℝ} {R ρ : ℝ}
    (hdiff : ∀ w ∈ Metric.ball x R, DifferentiableAt ℝ g w)
    (hder : ∀ w ∈ Metric.ball x R, (1 / 2 : ℝ) < fderiv ℝ g w u)
    (htan : ∀ w ∈ Metric.ball x R, g w = 0 → fderiv ℝ g w (V w) = 0)
    (hρ : 0 < ρ) (hρR : 2 * ρ < R) {z : Fin n → ℝ} (hz : dist z x ≤ ρ / 2) (hgz : g z = 0) {ε : ℝ}
    (hε : 0 < ε) :
    ∀ᶠ s in 𝓝[>] (0 : ℝ), Metric.infDist (flow h s z) {w | dist w x ≤ ρ ∧ g w = 0} ≤ ε * s := by
  obtain ⟨M, hM⟩ := h.bounded
  have hM0 : 0 ≤ M := (norm_nonneg _).trans (hM x)
  have hzball : z ∈ Metric.ball x R := by
    rw [Metric.mem_ball]
    linarith
  have hu0 : 0 ≤ ‖u‖ := norm_nonneg u
  -- the line through `z` in the direction of the field
  have hline : HasDerivAt (fun s : ℝ => z + s • V z) (V z) 0 := by
    simpa using ((hasDerivAt_id (0 : ℝ)).smul_const (V z)).const_add z
  have h1 : HasFDerivAt g (fderiv ℝ g z) (z + (0 : ℝ) • V z) := by
    simpa using (hdiff z hzball).hasFDerivAt
  have hgd : HasDerivAt (fun s : ℝ => g (z + s • V z)) (fderiv ℝ g z (V z)) 0 := h1.comp_hasDerivAt 0 hline
  rw [htan z hzball hgz] at hgd
  have hflowd : HasDerivAt (fun s : ℝ => flow h s z) (V z) 0 := by
    simpa only [flow_zero] using sol_flow h z 0
  -- the two little-o estimates
  set c₁ : ℝ := min 1 (ε / (4 * (‖u‖ + 1))) with hc₁
  have hc₁pos : 0 < c₁ := lt_min one_pos (by positivity)
  have ev1 : ∀ᶠ s in 𝓝 (0 : ℝ), |g (z + s • V z)| ≤ c₁ * |s| := by
    have := hgd.isLittleO.def hc₁pos
    filter_upwards [this] with s hs
    simpa [hgz, Real.norm_eq_abs] using hs
  have ev2 : ∀ᶠ s in 𝓝 (0 : ℝ), ‖flow h s z - (z + s • V z)‖ ≤ (ε / 2) * |s| := by
    have := hflowd.isLittleO.def (show 0 < ε / 2 by positivity)
    filter_upwards [this] with s hs
    simpa [flow_zero, Real.norm_eq_abs, sub_sub] using hs
  set s₁ : ℝ := min (ρ / (4 * (M + 1))) (ρ / (8 * (‖u‖ + 1))) with hs₁
  have hs₁pos : 0 < s₁ := lt_min (by positivity) (by positivity)
  have ev3 : ∀ᶠ s in 𝓝[>] (0 : ℝ), s < s₁ := by
    filter_upwards [Ioo_mem_nhdsGT hs₁pos] with s hs
    exact hs.2
  filter_upwards [nhdsWithin_le_nhds ev1, nhdsWithin_le_nhds ev2, ev3, self_mem_nhdsWithin] with s h1' h2' h3' h4'
  have hs0 : (0 : ℝ) < s := h4'
  set y : Fin n → ℝ := z + s • V z with hy
  have hs_abs : |s| = s := abs_of_pos hs0
  rw [hs_abs] at h1' h2'
  have hsM : s * M ≤ ρ / 4 := by
    have h5 : s ≤ ρ / (4 * (M + 1)) := (h3'.trans_le (min_le_left _ _)).le
    calc s * M ≤ ρ / (4 * (M + 1)) * M := by gcongr
      _ ≤ ρ / 4 := by
        rw [div_mul_eq_mul_div, div_le_div_iff₀ (by positivity) (by positivity)]
        nlinarith
  have hsg : s ≤ ρ / (8 * (‖u‖ + 1)) := (h3'.trans_le (min_le_right _ _)).le
  have hgy : |g y| ≤ s := by
    have : c₁ * s ≤ 1 * s := mul_le_mul_of_nonneg_right (min_le_left _ _) hs0.le
    linarith
  have hgy2 : |g y| ≤ ε / (4 * (‖u‖ + 1)) * s := by
    have : c₁ * s ≤ ε / (4 * (‖u‖ + 1)) * s := mul_le_mul_of_nonneg_right (min_le_right _ _) hs0.le
    linarith
  have hyx : dist y x ≤ 3 * ρ / 4 := by
    have h5 : dist y z ≤ s * M := by
      rw [hy, dist_eq_norm, add_sub_cancel_left, norm_smul, Real.norm_eq_abs, hs_abs]
      exact mul_le_mul_of_nonneg_left (hM z) hs0.le
    have h6 := dist_triangle y z x
    linarith
  have hug : 2 * ‖u‖ * |g y| ≤ ρ / 4 := by
    have h5 : 2 * ‖u‖ * |g y| ≤ 2 * ‖u‖ * (ρ / (8 * (‖u‖ + 1))) :=
      mul_le_mul_of_nonneg_left (hgy.trans hsg) (by positivity)
    have h6 : 2 * ‖u‖ * (ρ / (8 * (‖u‖ + 1))) ≤ ρ / 4 := by
      rw [mul_div_assoc', div_le_div_iff₀ (by positivity) (by positivity)]
      nlinarith
    linarith
  obtain ⟨z', hz'0, hz'y⟩ := exists_zero_near hdiff hder (y := y) (by linarith)
  have hz'Z : z' ∈ {w : Fin n → ℝ | dist w x ≤ ρ ∧ g w = 0} := by
    refine ⟨?_, hz'0⟩
    have h6 := dist_triangle z' y x
    linarith
  calc Metric.infDist (flow h s z) {w : Fin n → ℝ | dist w x ≤ ρ ∧ g w = 0}
      ≤ dist (flow h s z) z' := Metric.infDist_le_dist_of_mem hz'Z
    _ ≤ dist (flow h s z) y + dist y z' := dist_triangle _ _ _
    _ ≤ (ε / 2) * s + 2 * ‖u‖ * |g y| := by
        rw [dist_eq_norm, dist_comm y z']
        exact add_le_add h2' hz'y
    _ ≤ (ε / 2) * s + 2 * ‖u‖ * (ε / (4 * (‖u‖ + 1)) * s) := by
        gcongr
    _ ≤ ε * s := by
        have h7 : 2 * ‖u‖ * (ε / (4 * (‖u‖ + 1)) * s) ≤ ε / 2 * s := by
          have h8 : 2 * ‖u‖ * (ε / (4 * (‖u‖ + 1)) * s) = (‖u‖ / (‖u‖ + 1)) * (ε / 2 * s) := by
            field_simp
            ring
          rw [h8]
          have h9 : ‖u‖ / (‖u‖ + 1) ≤ 1 := by
            rw [div_le_one (by positivity)]
            linarith
          have h10 : 0 ≤ ε / 2 * s := by positivity
          nlinarith
        linarith

/-! ### Frontier points and defining functions -/

/-- A point of the frontier of `Ω` at which a function is continuous and negative exactly on `Ω` (near the point)
is a zero of that function. -/
theorem eq_zero_of_mem_frontier {X : Type*} [TopologicalSpace X] {Ω : Set X} {g : X → ℝ} {z : X}
    (hg : ContinuousAt g z) (hΩ : ∀ᶠ w in 𝓝 z, w ∈ Ω ↔ g w < 0) (hz : z ∈ frontier Ω) : g z = 0 := by
  apply le_antisymm
  · by_contra hpos
    rw [not_le] at hpos
    have h1 : ∀ᶠ w in 𝓝 z, 0 < g w := hg.eventually (lt_mem_nhds hpos)
    obtain ⟨w, ⟨hw1, hw3⟩, hw2⟩ := mem_closure_iff_nhds.1 hz.1 _ (h1.and hΩ)
    have := hw3.1 hw2
    linarith
  · by_contra hneg
    rw [not_le] at hneg
    have h1 : ∀ᶠ w in 𝓝 z, g w < 0 := hg.eventually (gt_mem_nhds hneg)
    apply hz.2
    rw [mem_interior_iff_mem_nhds]
    filter_upwards [h1, hΩ] with w hw1 hw2 using hw2.2 hw1

/-- **A boundary point with a defining function of nonzero derivative lies in the frontier.** -/
theorem IsDefiningAt.mem_frontier {Ω : Set (Fin n → ℝ)} {g : (Fin n → ℝ) → ℝ} {z : Fin n → ℝ}
    (hg : IsDefiningAt Ω g z) (hne : fderiv ℝ g z ≠ 0) : z ∈ frontier Ω := by
  have hzΩ : z ∉ Ω := by
    intro hz
    have := (hg.2.2.self_of_nhds).1 hz
    linarith [hg.2.1]
  -- a direction in which `g` decreases
  obtain ⟨w, hw⟩ : ∃ w : Fin n → ℝ, fderiv ℝ g z w ≠ 0 := by
    by_contra hcon
    exact hne (ContinuousLinearMap.ext fun v => by
      by_contra hv
      exact hcon ⟨v, hv⟩)
  obtain ⟨v, hv⟩ : ∃ v : Fin n → ℝ, fderiv ℝ g z v < 0 := by
    rcases lt_or_gt_of_ne hw with hlt | hgt
    · exact ⟨w, hlt⟩
    · exact ⟨-w, by rw [map_neg]; linarith⟩
  have hcl : z ∈ closure Ω := by
    refine mem_closure_of_tendsto (f := fun t : ℝ => z + t • v) (b := 𝓝[>] (0 : ℝ)) ?_ (hg.eventually_mem hv)
    have h0 : Tendsto (fun t : ℝ => z + t • v) (𝓝 (0 : ℝ)) (𝓝 (z + (0 : ℝ) • v)) :=
      (continuous_const.add (continuous_id.smul continuous_const)).continuousAt.tendsto
    simpa using h0.mono_left nhdsWithin_le_nhds
  exact ⟨hcl, fun hint => hzΩ (interior_subset hint)⟩

/-! ### Local invariance of a regular piece of the frontier -/

/-- **Local invariance (Nagumo, Bony and Brezis).** Let `g` be a defining function of `Ω` at `x` with a nonzero
derivative, and let the tame field `V` be tangent to the frontier of `Ω` near `x`: `g' (V z) = 0` at the frontier
points `z` near `x`. Then the orbit of `x` stays in the frontier of `Ω` for a short time, forward and backward. Only the
continuous differentiability of `g` is used. -/
theorem IsDefiningAt.flow_mem_frontier (h : Tame V) {Ω : Set (Fin n → ℝ)} {g : (Fin n → ℝ) → ℝ}
    {x : Fin n → ℝ} (hg : IsDefiningAt Ω g x) (hne : fderiv ℝ g x ≠ 0)
    (tangent : ∀ᶠ z in 𝓝 x, z ∈ frontier Ω → fderiv ℝ g z (V z) = 0) :
    ∀ᶠ t in 𝓝 (0 : ℝ), flow h t x ∈ frontier Ω := by
  obtain ⟨hC, hgx, hΩ⟩ := hg
  -- a direction in which `g` has derivative one
  obtain ⟨u₁, hu₁⟩ : ∃ u : Fin n → ℝ, fderiv ℝ g x u ≠ 0 := by
    by_contra hcon
    exact hne (ContinuousLinearMap.ext fun v => by
      by_contra hv
      exact hcon ⟨v, hv⟩)
  set u : Fin n → ℝ := (fderiv ℝ g x u₁)⁻¹ • u₁ with hu
  have hxu : fderiv ℝ g x u = 1 := by
    rw [hu, map_smul, smul_eq_mul, inv_mul_cancel₀ hu₁]
  -- the facts that hold near `x`
  have F1 : ∀ᶠ y in 𝓝 x, ContDiffAt ℝ 1 g y := hC.eventually (by simp)
  have hcont : ContinuousAt (fun y => fderiv ℝ g y u) x :=
    (hC.fderiv_right (m := 0) (by norm_num)).continuousAt.clm_apply continuousAt_const
  have F2 : ∀ᶠ y in 𝓝 x, (1 / 2 : ℝ) < fderiv ℝ g y u :=
    hcont.eventually (lt_mem_nhds (by
      show (1 / 2 : ℝ) < fderiv ℝ g x u
      rw [hxu]
      norm_num))
  have F3 : ∀ᶠ y in 𝓝 x, ∀ᶠ w in 𝓝 y, (w ∈ Ω ↔ g w < 0) := hΩ.eventually_nhds
  obtain ⟨R, hR, hball⟩ := Metric.eventually_nhds_iff_ball.1 (F1.and (F2.and (F3.and tangent)))
  have hdiff : ∀ w ∈ Metric.ball x R, DifferentiableAt ℝ g w := fun w hw =>
    (hball w hw).1.differentiableAt (by norm_num)
  have hder : ∀ w ∈ Metric.ball x R, (1 / 2 : ℝ) < fderiv ℝ g w u := fun w hw => (hball w hw).2.1
  have hne' : ∀ w ∈ Metric.ball x R, fderiv ℝ g w ≠ 0 := by
    intro w hw h0
    have := hder w hw
    rw [h0] at this
    norm_num at this
  have hdef : ∀ w ∈ Metric.ball x R, g w = 0 → IsDefiningAt Ω g w := fun w hw hgw =>
    ⟨(hball w hw).1, hgw, (hball w hw).2.2.1⟩
  have htan : ∀ w ∈ Metric.ball x R, g w = 0 → fderiv ℝ g w (V w) = 0 := fun w hw hgw =>
    (hball w hw).2.2.2 ((hdef w hw hgw).mem_frontier (hne' w hw))
  have htan' : ∀ w ∈ Metric.ball x R, g w = 0 → fderiv ℝ g w ((fun y => -V y) w) = 0 := by
    intro w hw hgw
    simp [htan w hw hgw]
  -- the compact piece of the zero set
  set ρ : ℝ := R / 3 with hρdef
  have hρ : 0 < ρ := by positivity
  have hρR : 2 * ρ < R := by rw [hρdef]; linarith
  set Z : Set (Fin n → ℝ) := {w | dist w x ≤ ρ ∧ g w = 0} with hZ
  have hcb : Metric.closedBall x ρ ⊆ Metric.ball x R := fun w hw => by
    rw [Metric.mem_closedBall] at hw
    rw [Metric.mem_ball]
    linarith
  have hZclosed : IsClosed Z := by
    have hco : ContinuousOn g (Metric.closedBall x ρ) := fun w hw =>
      (hdiff w (hcb hw)).continuousAt.continuousWithinAt
    have := hco.preimage_isClosed_of_isClosed Metric.isClosed_closedBall (isClosed_singleton (x := (0 : ℝ)))
    have hZeq : Z = Metric.closedBall x ρ ∩ g ⁻¹' {0} := by
      ext w
      simp [hZ, Metric.mem_closedBall]
    rw [hZeq]
    exact this
  have hxZ : x ∈ Z := ⟨by simp [hρ.le], hgx⟩
  have hZfront : ∀ w ∈ Z, w ∈ frontier Ω := fun w hw =>
    (hdef w (hcb (Metric.mem_closedBall.2 hw.1)) hw.2).mem_frontier (hne' w (hcb (Metric.mem_closedBall.2 hw.1)))
  obtain ⟨T₁, hT₁, hfw⟩ := exists_flow_mem_of_isLittleO h hZclosed hxZ (r := ρ / 2) (by positivity)
    (fun z hzZ hzx ε hε => infDist_flow_le h hdiff hder htan hρ hρR hzx hzZ.2 hε)
  obtain ⟨T₂, hT₂, hbw⟩ := exists_flow_mem_of_isLittleO (tame_neg h) hZclosed hxZ (r := ρ / 2) (by positivity)
    (fun z hzZ hzx ε hε => infDist_flow_le (tame_neg h) hdiff hder htan' hρ hρR hzx hzZ.2 hε)
  have hmem : Ioo (-T₂) T₁ ∈ 𝓝 (0 : ℝ) := Ioo_mem_nhds (by linarith) hT₁
  filter_upwards [hmem] with t ht
  by_cases ht0 : 0 ≤ t
  · exact hZfront _ (hfw t ⟨ht0, ht.2.le⟩)
  · have := hbw (-t) ⟨by linarith, by linarith [ht.1]⟩
    rw [flow_neg_field h, neg_neg] at this
    exact hZfront _ this

end QtaimProofs.SurfaceLaw
