/-
The Schur complement as the second time derivative of the density on a worldline of spatial critical points, and the
stationary ridge (loose ends G2 and G3 of the register for `Gamma_MC^rel`).

Spacetime is `ℝ × (Fin d → ℝ)` with the time coordinate first; `ρ` is a twice continuously differentiable density.
At `p = (t, r)` write `H3 = hessSpace ρ p` (the spatial Hessian), `h = hessMixed ρ p` (the mixed derivatives `∂_t ∂_i ρ`),
`a = hessTime ρ p` (`∂_t² ρ`) and `s = schurTime ρ p = a - hᵀ H3⁻¹ h`.

* `schur_is_second_total_derivative` (G2). Let `γ` be a worldline of spatial critical points near `t₀`, differentiable,
  with `H3` invertible at `(t₀, γ t₀)`. Then `γ'(t₀) = -H3⁻¹ h` (implicit differentiation of `∇ρ (t, γ t) = 0`,
  `worldline_derivative_eq`), the total derivative of the density along the worldline is `∂_t ρ (t, γ t)`
  (`hasDerivAt_density_worldline`), and its derivative at `t₀`, the second total derivative `d²/dt² ρ (t, γ t)`, is the
  Schur complement `s`. So a spacetime critical point (`∂_t ρ = 0` on the worldline) with `s ≠ 0` is a temporal extremum
  of the density on the worldline, a maximum when `s < 0`.
* `fderiv_eq_zero_iff_of_stationary`, `hessMixed_eq_zero_of_stationary`, `hessTime_eq_zero_of_stationary`,
  `hess4_stationary` (G3). If `∂_t ρ` is zero everywhere, every spatial critical point is a spacetime critical point and
  the mixed block and the time-time entry vanish, so the four-dimensional Hessian is block diagonal with the spatial
  Hessian and zero: its rank, and its numbers of positive and of negative eigenvalues, are those of `H3`
  (`hess4_stationary_inertia`). With `H3` nondegenerate in three dimensions, `rank₄ = 3`: the stationary ridge.

The existence of the worldline (the implicit function theorem for `∇ρ (t, r) = 0` at a nondegenerate point) is assumed.
-/
import Mathlib.Analysis.Calculus.FDeriv.Symmetric
import QtaimProofs.SpacetimeSchur

open Matrix Filter
open scoped Topology

namespace QtaimProofs.SpacetimeWorldline

variable {d : ℕ}

/-- The spatial Hessian of `ρ` at a spacetime point, in the Cartesian basis. -/
noncomputable def hessSpace (ρ : ℝ × (Fin d → ℝ) → ℝ) (p : ℝ × (Fin d → ℝ)) : Matrix (Fin d) (Fin d) ℝ :=
  Matrix.of fun i j => fderiv ℝ (fderiv ℝ ρ) p (0, Pi.single i 1) (0, Pi.single j 1)

/-- The mixed derivatives `∂_i ∂_t ρ` at a spacetime point. -/
noncomputable def hessMixed (ρ : ℝ × (Fin d → ℝ) → ℝ) (p : ℝ × (Fin d → ℝ)) : Fin d → ℝ :=
  fun i => fderiv ℝ (fderiv ℝ ρ) p (0, Pi.single i 1) (1, 0)

/-- The second time derivative `∂_t² ρ` at a spacetime point. -/
noncomputable def hessTime (ρ : ℝ × (Fin d → ℝ) → ℝ) (p : ℝ × (Fin d → ℝ)) : ℝ :=
  fderiv ℝ (fderiv ℝ ρ) p (1, 0) (1, 0)

/-- The Schur complement of the spatial block: `∂_t² ρ - hᵀ H3⁻¹ h`. -/
noncomputable def schurTime (ρ : ℝ × (Fin d → ℝ) → ℝ) (p : ℝ × (Fin d → ℝ)) : ℝ :=
  hessTime ρ p - hessMixed ρ p ⬝ᵥ ((hessSpace ρ p)⁻¹ *ᵥ hessMixed ρ p)

/-- The four-dimensional Hessian of `ρ` in block form: spatial block, mixed column and time-time entry. -/
noncomputable def hess4 (ρ : ℝ × (Fin d → ℝ) → ℝ) (p : ℝ × (Fin d → ℝ)) :
    Matrix (Fin d ⊕ Fin 1) (Fin d ⊕ Fin 1) ℝ :=
  fromBlocks (hessSpace ρ p) (SpacetimeSchur.colMatrix (hessMixed ρ p)) (SpacetimeSchur.colMatrix (hessMixed ρ p))ᵀ
    (SpacetimeSchur.scalarMatrix (hessTime ρ p))

/-- A continuous linear map out of `ℝ × (Fin d → ℝ)` at `(0, v)` is the combination of its values on the space basis
vectors. -/
theorem apply_zero_prod_eq_sum {F : Type*} [NormedAddCommGroup F] [NormedSpace ℝ F]
    (L : (ℝ × (Fin d → ℝ)) →L[ℝ] F) (v : Fin d → ℝ) :
    L (0, v) = ∑ i, v i • L (0, Pi.single i 1) := by
  have e : ((0 : ℝ), v) = ∑ i, v i • ((0 : ℝ), (Pi.single i 1 : Fin d → ℝ)) :=
    Prod.ext (by simp [Prod.fst_sum]) (by funext j; simp [Prod.snd_sum, Finset.sum_apply, Pi.single_apply])
  rw [e, map_sum]
  simp only [map_smul]

theorem hasDerivAt_curve (γ : ℝ → Fin d → ℝ) {t : ℝ} {γ' : Fin d → ℝ} (h : HasDerivAt γ γ' t) :
    HasDerivAt (fun s => (s, γ s)) (1, γ') t :=
  (hasDerivAt_id t).prodMk h

variable {ρ : ℝ × (Fin d → ℝ) → ℝ}

/-- The second derivative of a twice continuously differentiable density is symmetric. -/
theorem fderiv_fderiv_symm (hρ : ContDiff ℝ 2 ρ) (p : ℝ × (Fin d → ℝ)) (u v : ℝ × (Fin d → ℝ)) :
    fderiv ℝ (fderiv ℝ ρ) p u v = fderiv ℝ (fderiv ℝ ρ) p v u :=
  (hρ.contDiffAt.isSymmSndFDerivAt (by simp)).eq u v

theorem hasFDerivAt_fderiv_apply (hρ : ContDiff ℝ 2 ρ) (p : ℝ × (Fin d → ℝ)) (w : ℝ × (Fin d → ℝ)) :
    HasFDerivAt (fun q => fderiv ℝ ρ q w) ((fderiv ℝ (fderiv ℝ ρ) p).flip w) p := by
  have hd : DifferentiableAt ℝ (fderiv ℝ ρ) p :=
    (hρ.fderiv_right (m := 1) (by norm_num)).differentiable one_ne_zero p
  have := hd.hasFDerivAt.clm_apply (hasFDerivAt_const w p)
  simpa using this

/-- The derivative along a curve of the derivative of `ρ` in a fixed direction. -/
theorem hasDerivAt_fderiv_along (hρ : ContDiff ℝ 2 ρ) {γ : ℝ → Fin d → ℝ} {γ' : Fin d → ℝ} {t0 : ℝ}
    (hγ : HasDerivAt γ γ' t0) (w : ℝ × (Fin d → ℝ)) :
    HasDerivAt (fun s => fderiv ℝ ρ (s, γ s) w) (fderiv ℝ (fderiv ℝ ρ) (t0, γ t0) (1, γ') w) t0 := by
  have h := (hasFDerivAt_fderiv_apply hρ (t0, γ t0) w).comp_hasDerivAt t0 (hasDerivAt_curve γ hγ)
  simp only [ContinuousLinearMap.flip_apply] at h
  exact h

/-- **Implicit differentiation of the worldline.** If `∇ρ (t, γ t) = 0` for `t` near `t₀`, then `H3 γ' + h = 0`. -/
theorem worldline_derivative_eq (hρ : ContDiff ℝ 2 ρ) {γ : ℝ → Fin d → ℝ} {γ' : Fin d → ℝ} {t0 : ℝ}
    (hγ : HasDerivAt γ γ' t0)
    (hcrit : ∀ᶠ t in 𝓝 t0, ∀ i, fderiv ℝ ρ (t, γ t) (0, Pi.single i 1) = 0) :
    hessSpace ρ (t0, γ t0) *ᵥ γ' + hessMixed ρ (t0, γ t0) = 0 := by
  funext i
  have h1 := hasDerivAt_fderiv_along hρ hγ (0, Pi.single i 1)
  have h2 : HasDerivAt (fun s => fderiv ℝ ρ (s, γ s) (0, Pi.single i 1)) 0 t0 :=
    (hasDerivAt_const t0 (0 : ℝ)).congr_of_eventuallyEq (hcrit.mono fun t ht => ht i)
  have h3 := h1.unique h2
  have split : ((1 : ℝ), γ') = ((1 : ℝ), (0 : Fin d → ℝ)) + ((0 : ℝ), γ') := by simp
  rw [split, map_add, _root_.add_apply, apply_zero_prod_eq_sum (fderiv ℝ (fderiv ℝ ρ) (t0, γ t0)) γ',
    _root_.sum_apply] at h3
  simp only [_root_.smul_apply, smul_eq_mul] at h3
  have sym : ∀ j, fderiv ℝ (fderiv ℝ ρ) (t0, γ t0) (0, Pi.single j 1) (0, Pi.single i 1)
      = fderiv ℝ (fderiv ℝ ρ) (t0, γ t0) (0, Pi.single i 1) (0, Pi.single j 1) := fun j =>
    fderiv_fderiv_symm hρ _ _ _
  simp only [Pi.add_apply, Pi.zero_apply, Matrix.mulVec, dotProduct, hessSpace, hessMixed, Matrix.of_apply]
  rw [fderiv_fderiv_symm hρ _ (1, 0) (0, Pi.single i 1)] at h3
  simp only [sym] at h3
  have : ∑ j, γ' j * fderiv ℝ (fderiv ℝ ρ) (t0, γ t0) (0, Pi.single i 1) (0, Pi.single j 1)
      = ∑ j, fderiv ℝ (fderiv ℝ ρ) (t0, γ t0) (0, Pi.single i 1) (0, Pi.single j 1) * γ' j :=
    Finset.sum_congr rfl fun j _ => mul_comm _ _
  linarith

/-- **The total derivative of the density along a worldline of spatial critical points is the time derivative.** -/
theorem hasDerivAt_density_worldline (hρ : ContDiff ℝ 2 ρ) {γ : ℝ → Fin d → ℝ} {t : ℝ}
    (hγ : DifferentiableAt ℝ γ t) (hcrit : ∀ i, fderiv ℝ ρ (t, γ t) (0, Pi.single i 1) = 0) :
    HasDerivAt (fun s => ρ (s, γ s)) (fderiv ℝ ρ (t, γ t) (1, 0)) t := by
  have h := (hρ.differentiable (by norm_num) (t, γ t)).hasFDerivAt.comp_hasDerivAt t
    (hasDerivAt_curve γ hγ.hasDerivAt)
  have split : ((1 : ℝ), deriv γ t) = ((1 : ℝ), (0 : Fin d → ℝ)) + ((0 : ℝ), deriv γ t) := by simp
  have z : fderiv ℝ ρ (t, γ t) (0, deriv γ t) = 0 := by
    rw [apply_zero_prod_eq_sum (fderiv ℝ ρ (t, γ t)) (deriv γ t)]
    simp [hcrit]
  rw [split, map_add, z, add_zero] at h
  exact h

/-- **G2: the Schur complement is the second total derivative of the density on the critical worldline.** Let `γ` be a
worldline of spatial critical points of the twice continuously differentiable density `ρ` near `t₀`, differentiable
there, with the spatial Hessian invertible at `(t₀, γ t₀)`. Then `γ'(t₀) = -H3⁻¹ h`, and the derivative of the total
derivative `d/dt ρ (t, γ t)` at `t₀` is the Schur complement `∂_t² ρ - hᵀ H3⁻¹ h`. -/
theorem schur_is_second_total_derivative (hρ : ContDiff ℝ 2 ρ) {γ : ℝ → Fin d → ℝ} {γ' : Fin d → ℝ} {t0 : ℝ}
    (hγ : HasDerivAt γ γ' t0) (hγe : ∀ᶠ t in 𝓝 t0, DifferentiableAt ℝ γ t)
    (hcrit : ∀ᶠ t in 𝓝 t0, ∀ i, fderiv ℝ ρ (t, γ t) (0, Pi.single i 1) = 0)
    (hdet : IsUnit (hessSpace ρ (t0, γ t0)).det) :
    γ' = -((hessSpace ρ (t0, γ t0))⁻¹ *ᵥ hessMixed ρ (t0, γ t0))
      ∧ HasDerivAt (fun s => deriv (fun r => ρ (r, γ r)) s) (schurTime ρ (t0, γ t0)) t0 := by
  have h1 := worldline_derivative_eq hρ hγ hcrit
  have hγ' : γ' = -((hessSpace ρ (t0, γ t0))⁻¹ *ᵥ hessMixed ρ (t0, γ t0)) := by
    have : hessSpace ρ (t0, γ t0) *ᵥ γ' = -hessMixed ρ (t0, γ t0) := eq_neg_of_add_eq_zero_left h1
    calc γ' = ((hessSpace ρ (t0, γ t0))⁻¹ * hessSpace ρ (t0, γ t0)) *ᵥ γ' := by
          rw [Matrix.nonsing_inv_mul _ hdet, Matrix.one_mulVec]
      _ = -((hessSpace ρ (t0, γ t0))⁻¹ *ᵥ hessMixed ρ (t0, γ t0)) := by
          rw [← Matrix.mulVec_mulVec, this, Matrix.mulVec_neg]
  refine ⟨hγ', ?_⟩
  -- the first derivative is `∂_t ρ` along the worldline, near `t₀`
  have first : ∀ᶠ s in 𝓝 t0, deriv (fun r => ρ (r, γ r)) s = fderiv ℝ ρ (s, γ s) (1, 0) := by
    filter_upwards [hγe, hcrit] with s hs hc
    exact (hasDerivAt_density_worldline hρ hs hc).deriv
  -- the derivative of `∂_t ρ` along the worldline
  have second := hasDerivAt_fderiv_along hρ hγ ((1 : ℝ), (0 : Fin d → ℝ))
  have split : ((1 : ℝ), γ') = ((1 : ℝ), (0 : Fin d → ℝ)) + ((0 : ℝ), γ') := by simp
  rw [split, map_add, _root_.add_apply, apply_zero_prod_eq_sum (fderiv ℝ (fderiv ℝ ρ) (t0, γ t0)) γ',
    _root_.sum_apply] at second
  simp only [_root_.smul_apply, smul_eq_mul] at second
  refine (second.congr_of_eventuallyEq first).congr_deriv ?_
  unfold schurTime hessTime
  have hdot : ∑ j, γ' j * fderiv ℝ (fderiv ℝ ρ) (t0, γ t0) (0, Pi.single j 1) (1, 0)
      = hessMixed ρ (t0, γ t0) ⬝ᵥ γ' := by
    rw [dotProduct_comm]
    exact Finset.sum_congr rfl fun j _ => by simp [hessMixed]
  rw [hdot, hγ', dotProduct_neg]
  ring

/-! ### G3: the stationary ridge -/

/-- The density has no time dependence in the sense that its time derivative is zero at every point. -/
def Stationary (ρ : ℝ × (Fin d → ℝ) → ℝ) : Prop := ∀ p, fderiv ℝ ρ p (1, 0) = 0

/-- **A spatial critical point of a stationary density is a spacetime critical point.** -/
theorem fderiv_eq_zero_iff_of_stationary (hs : Stationary ρ) (p : ℝ × (Fin d → ℝ)) :
    fderiv ℝ ρ p = 0 ↔ ∀ i, fderiv ℝ ρ p (0, Pi.single i 1) = 0 := by
  constructor
  · intro h i
    rw [h]
    rfl
  · intro h
    refine ContinuousLinearMap.ext fun x => ?_
    obtain ⟨s, v⟩ := x
    have split : ((s, v) : ℝ × (Fin d → ℝ)) = s • ((1 : ℝ), (0 : Fin d → ℝ)) + ((0 : ℝ), v) := by simp
    rw [split, map_add, map_smul, hs p, apply_zero_prod_eq_sum (fderiv ℝ ρ p) v]
    simp [h]

/-- The mixed block of the Hessian of a stationary density vanishes. -/
theorem hessMixed_eq_zero_of_stationary (hρ : ContDiff ℝ 2 ρ) (hs : Stationary ρ) (p : ℝ × (Fin d → ℝ)) :
    hessMixed ρ p = 0 := by
  funext i
  have h : HasFDerivAt (fun q => fderiv ℝ ρ q (1, 0)) ((fderiv ℝ (fderiv ℝ ρ) p).flip (1, 0)) p :=
    hasFDerivAt_fderiv_apply hρ p (1, 0)
  have z : (fun q => fderiv ℝ ρ q ((1 : ℝ), (0 : Fin d → ℝ))) = fun _ => 0 := funext hs
  rw [z] at h
  have := h.unique (hasFDerivAt_const (0 : ℝ) p)
  have := congrArg (fun L : (ℝ × (Fin d → ℝ)) →L[ℝ] ℝ => L (0, Pi.single i 1)) this
  simpa [hessMixed] using this

/-- The time-time entry of the Hessian of a stationary density vanishes. -/
theorem hessTime_eq_zero_of_stationary (hρ : ContDiff ℝ 2 ρ) (hs : Stationary ρ) (p : ℝ × (Fin d → ℝ)) :
    hessTime ρ p = 0 := by
  have h : HasFDerivAt (fun q => fderiv ℝ ρ q (1, 0)) ((fderiv ℝ (fderiv ℝ ρ) p).flip (1, 0)) p :=
    hasFDerivAt_fderiv_apply hρ p (1, 0)
  have z : (fun q => fderiv ℝ ρ q ((1 : ℝ), (0 : Fin d → ℝ))) = fun _ => 0 := funext hs
  rw [z] at h
  have := h.unique (hasFDerivAt_const (0 : ℝ) p)
  have := congrArg (fun L : (ℝ × (Fin d → ℝ)) →L[ℝ] ℝ => L (1, 0)) this
  simpa [hessTime] using this

theorem hessSpace_isHermitian (hρ : ContDiff ℝ 2 ρ) (p : ℝ × (Fin d → ℝ)) : (hessSpace ρ p).IsHermitian := by
  refine Matrix.IsHermitian.ext fun i j => ?_
  simp only [hessSpace, Matrix.of_apply, star_trivial]
  exact fderiv_fderiv_symm hρ _ _ _

theorem hess4_isHermitian (hρ : ContDiff ℝ 2 ρ) (p : ℝ × (Fin d → ℝ)) : (hess4 ρ p).IsHermitian := by
  unfold hess4
  refine Matrix.IsHermitian.fromBlocks (hessSpace_isHermitian hρ p) ?_ (SpacetimeSchur.scalarMatrix_isHermitian _)
  rw [Matrix.conjTranspose_eq_transpose_of_trivial]

/-- **G3: for a stationary density the four-dimensional Hessian is block diagonal**, the spatial Hessian and a zero entry. -/
theorem hess4_stationary (hρ : ContDiff ℝ 2 ρ) (hs : Stationary ρ) (p : ℝ × (Fin d → ℝ)) :
    hess4 ρ p = fromBlocks (hessSpace ρ p) 0 0 (SpacetimeSchur.scalarMatrix 0) := by
  unfold hess4
  rw [hessMixed_eq_zero_of_stationary hρ hs p, hessTime_eq_zero_of_stationary hρ hs p]
  have c : SpacetimeSchur.colMatrix (0 : Fin d → ℝ) = 0 := by
    ext i j
    simp [SpacetimeSchur.colMatrix]
  rw [c]
  simp

/-- **G3: the stationary ridge.** For a stationary twice continuously differentiable density the rank, and the numbers of
positive and of negative eigenvalues, of the four-dimensional Hessian are those of the spatial Hessian. With a
nondegenerate spatial Hessian in three dimensions the rank is three: the critical points of the slices are critical
points of spacetime, of rank three, and are not searched for separately. -/
theorem hess4_stationary_inertia (hρ : ContDiff ℝ 2 ρ) (hs : Stationary ρ) (p : ℝ × (Fin d → ℝ)) :
    QtaimProofs.numPos (hess4_isHermitian hρ p) = QtaimProofs.numPos (hessSpace_isHermitian hρ p)
      ∧ QtaimProofs.numNeg (hess4_isHermitian hρ p) = QtaimProofs.numNeg (hessSpace_isHermitian hρ p)
      ∧ (hess4 ρ p).rank = (hessSpace ρ p).rank := by
  have e := hess4_stationary hρ hs p
  have hA := hessSpace_isHermitian hρ p
  have hS := SpacetimeSchur.scalarMatrix_isHermitian 0
  have hM : (fromBlocks (hessSpace ρ p) 0 0 (SpacetimeSchur.scalarMatrix 0)).IsHermitian :=
    Matrix.IsHermitian.fromBlocks hA (by simp) hS
  refine ⟨?_, ?_, ?_⟩
  · rw [SpacetimeSchur.numPos_congr e (hess4_isHermitian hρ p) hM,
      SpacetimeSchur.numPos_fromBlocks_diag hA hS hM, SpacetimeSchur.numPos_scalar]
    simp
  · rw [SpacetimeSchur.numNeg_congr e (hess4_isHermitian hρ p) hM,
      SpacetimeSchur.numNeg_fromBlocks_diag hA hS hM, SpacetimeSchur.numNeg_scalar]
    simp
  · rw [e, SpacetimeSchur.rank_fromBlocks_diag hA hS hM, SpacetimeSchur.rank_scalar]
    simp

end QtaimProofs.SpacetimeWorldline
