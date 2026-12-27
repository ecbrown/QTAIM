/-
Spacetime critical points, turning points and slicings of a density: a real state, invariance under affine changes of
coordinates, and an explicit fold (loose ends G4, G5 and G6 of the register for `Gamma_MC^rel`).

The words are those of `SPACETIME_CP_SPEC.md`: a **spacetime critical point** is a point where `∇ρ = 0` and `∂_t ρ = 0`; a
**turning point** (a birth or a death of a pair of spatial critical points, a fold) is a point where `∇ρ = 0` and
`det H3 = 0`, with `H3` the spatial Hessian.

* **G5, a real instant** (`real_state_density_stationary`, `real_state_stationary_slice`, `real_state_spacetime_critical`,
  `real_state_hessMixed_eq_zero`, `real_state_hess4`, `real_state_inertia`). For a solution `ψ = u + i v` of the Schroedinger equation, if `ψ` is real at
  the time `t` (`v (t, y) = 0` for every `y`), the probability current `u ∇v - v ∇u` is zero on that slice, so by the
  continuity equation (`Jet.phase_row_conserved`) `∂_t ρ = 0` there, on the whole slice, and so is `∂_t ∇ρ`. Hence every
  spatial critical point of that slice is a spacetime critical point, and the four-dimensional Hessian there is block
  diagonal, the spatial Hessian and `∂_t² ρ`: its rank is `rank H3 + [∂_t² ρ ≠ 0]` and the numbers of positive and of
  negative eigenvalues are those of `H3` plus the sign of `∂_t² ρ`.
* **G6, affine invariance** (`affine_criticalType`, `affine_critical_iff`, `boost_criticalType`). For an invertible `Λ`
  and any `c` (this includes the Lorentz boosts and any mixing of time and space), `y` is a critical point of
  `f ∘ (Λ · + c)` exactly when `Λ y + c` is one of `f`, and then the Hessian matrices are congruent by `Λ`, so the rank and
  the numbers of positive and negative eigenvalues are equal: this is `Core.criticalType_comp` for the affine map in four
  coordinates. The selector field itself is not invariant: it is the time component of a four-vector, `J'⁰ = γ (J⁰ - v J¹)`
  in one space dimension, so its critical points belong to a named slicing family (`boosted_slice_not_critical`: for the
  conserved current `J⁰ = 1 - x² - t`, `J¹ = x`, the density has a critical point at `x = 0` on the slice `t = 0` and slope
  `-2 γ² v` along the boosted slice through the same spacetime point).
* **G4, a fold (turning point)** (`foldDensity`). In one space dimension `ρ (t, x) = x³/3 + t x + t` has
  `∂_x ρ = x² + t`: two critical points `±√(-t)` with `∂_x² ρ = ±2 √(-t)` of opposite type for `t < 0` (`fold_pair`), none
  for `t > 0` (`fold_no_spatial_critical`), one degenerate point at `t = 0`. That point, `(t, x) = (0, 0)`, is a simple fold:
  `∂_x ρ = 0`, `∂_x² ρ = 0` (`det H3 = 0`), `∂_x ∂_t ρ = 1 ≠ 0` and `∂_x³ ρ = 2 ≠ 0`; but `∂_t ρ = 1 ≠ 0`, so the turning point
  is not a spacetime critical point (`fold_turning_point_not_spacetime_critical`). The density has a genuine spacetime critical
  point, a nondegenerate saddle of rank two, elsewhere, at `(-1, -1)` (`fold_spacetime_critical_point`,
  `fold_spacetime_critical_inertia`). That a fold is generically not a spacetime critical point is a count of conditions (the
  fold curve meets `∂_t ρ = 0` only if one more condition holds); only this explicit example is proved.
-/
import QtaimProofs.SpacetimeWorldline
import QtaimProofs.JetRows
import QtaimProofs.CoreHessianChange

open Matrix Filter
open scoped Topology
open QtaimProofs.Open (dt dx)
open QtaimProofs.OpenAtom (rho SchrAt)

namespace QtaimProofs.SpacetimeEvents

section RealState

variable {n : ℕ}

/-- A function on spacetime that vanishes on a time slice has zero derivative along every direction of the slice. -/
theorem dx_eq_zero_of_slice_zero {f : ℝ × OpenAtom.Vec n → ℝ} (hf : Differentiable ℝ f) {t : ℝ}
    (h : ∀ y, f (t, y) = 0) (j : Fin (n + 1)) (x : OpenAtom.Vec n) : dx j f (t, x) = 0 := by
  rw [← Core.pd_slice hf t j x]
  have e : (fun y => f (t, y)) = fun _ => 0 := funext h
  rw [e]
  simp [Core.pd]

/-- **G5: at a real instant the density is stationary.** Let `ψ = u + i v` solve the Schroedinger equation at `(t, x)`,
with `u` and `v` twice continuously differentiable, and let `ψ` be real at the time `t`. Then `∂_t ρ (t, x) = 0`. -/
theorem real_state_density_stationary {W u v : ℝ × OpenAtom.Vec n → ℝ} (hu : ContDiff ℝ 2 u) (hv : ContDiff ℝ 2 v)
    {t : ℝ} {x : OpenAtom.Vec n} (h : SchrAt W u v (t, x)) (hreal : ∀ y, v (t, y) = 0) :
    dt (rho u v) (t, x) = 0 := by
  have hd := Jet.phase_row_conserved hu hv h
  have du : Differentiable ℝ u := hu.differentiable two_ne_zero
  have dv : Differentiable ℝ v := hv.differentiable two_ne_zero
  have hz : ∀ j, dx j (fun q => u q * dx j v q - v q * dx j u q) (t, x) = 0 := by
    intro j
    have xu : Differentiable ℝ (dx j u) :=
      (OpenAtom.contDiff_dx' hu (m := 1) (by norm_num) j).differentiable one_ne_zero
    have xv : Differentiable ℝ (dx j v) :=
      (OpenAtom.contDiff_dx' hv (m := 1) (by norm_num) j).differentiable one_ne_zero
    have hcur : Differentiable ℝ (fun q => u q * dx j v q - v q * dx j u q) := (du.mul xv).sub (dv.mul xu)
    refine dx_eq_zero_of_slice_zero hcur (t := t) (fun y => ?_) j x
    have h1 : v (t, y) = 0 := hreal y
    have h2 : dx j v (t, y) = 0 := dx_eq_zero_of_slice_zero dv hreal j y
    simp [h1, h2]
  simp only [hz, Finset.sum_const_zero, add_zero] at hd
  exact hd

/-- At a real instant the density is stationary on the whole slice. -/
theorem real_state_stationary_slice {W u v : ℝ × OpenAtom.Vec n → ℝ} (hu : ContDiff ℝ 2 u) (hv : ContDiff ℝ 2 v)
    {t : ℝ} (hS : ∀ y, SchrAt W u v (t, y)) (hreal : ∀ y, v (t, y) = 0) (y : OpenAtom.Vec n) :
    fderiv ℝ (rho u v) (t, y) (1, 0) = 0 :=
  real_state_density_stationary hu hv (hS y) hreal

/-- **At a real instant a spatial critical point is a spacetime critical point.** If `ψ` is real on the slice through `(t, x)`,
solves the Schroedinger equation there, and the spatial derivatives of the density vanish at `(t, x)`, the derivative of the
density in spacetime vanishes there: the time derivative is zero by `real_state_density_stationary`. -/
theorem real_state_spacetime_critical {W u v : ℝ × OpenAtom.Vec n → ℝ} (hu : ContDiff ℝ 2 u) (hv : ContDiff ℝ 2 v)
    {t : ℝ} {x : OpenAtom.Vec n} (h : SchrAt W u v (t, x)) (hreal : ∀ y, v (t, y) = 0)
    (hx : ∀ i, fderiv ℝ (rho u v) (t, x) (0, Pi.single i 1) = 0) : fderiv ℝ (rho u v) (t, x) = 0 := by
  have hdt : fderiv ℝ (rho u v) (t, x) (1, 0) = 0 := real_state_density_stationary hu hv h hreal
  refine ContinuousLinearMap.ext fun q => ?_
  obtain ⟨s, w⟩ := q
  have split : ((s, w) : ℝ × OpenAtom.Vec n) = s • ((1 : ℝ), (0 : OpenAtom.Vec n)) + ((0 : ℝ), w) := by simp
  rw [split, map_add, map_smul, hdt, SpacetimeWorldline.apply_zero_prod_eq_sum (fderiv ℝ (rho u v) (t, x)) w]
  simp [hx]

/-- **At a real instant the mixed block of the four-dimensional Hessian vanishes**: `∂_i ∂_t ρ = 0` there. -/
theorem real_state_hessMixed_eq_zero {W u v : ℝ × OpenAtom.Vec n → ℝ} (hu : ContDiff ℝ 2 u) (hv : ContDiff ℝ 2 v)
    {t : ℝ} (hS : ∀ y, SchrAt W u v (t, y)) (hreal : ∀ y, v (t, y) = 0) (x : OpenAtom.Vec n) :
    SpacetimeWorldline.hessMixed (rho u v) (t, x) = 0 := by
  have hρ : ContDiff ℝ 2 (rho u v) := OpenAtom.contDiff_rho hu hv
  funext i
  have hslice : HasFDerivAt (fun y : OpenAtom.Vec n => ((t, y) : ℝ × OpenAtom.Vec n))
      (ContinuousLinearMap.inr ℝ ℝ (OpenAtom.Vec n)) x :=
    (hasFDerivAt_const t x).prodMk (hasFDerivAt_id x) |>.congr_fderiv (by ext <;> simp)
  have h1 := (SpacetimeWorldline.hasFDerivAt_fderiv_apply hρ (t, x) (1, 0)).comp x hslice
  have z : (fun q : ℝ × OpenAtom.Vec n => fderiv ℝ (rho u v) q ((1 : ℝ), (0 : OpenAtom.Vec n)))
      ∘ (fun y : OpenAtom.Vec n => ((t, y) : ℝ × OpenAtom.Vec n)) = fun _ => 0 :=
    funext fun y => real_state_stationary_slice hu hv hS hreal y
  rw [z] at h1
  have h2 := h1.unique (hasFDerivAt_const (0 : ℝ) x)
  have h3 := congrArg (fun L : OpenAtom.Vec n →L[ℝ] ℝ => L (Pi.single i 1)) h2
  simpa [SpacetimeWorldline.hessMixed] using h3

/-- **At a real instant the four-dimensional Hessian is block diagonal**, the spatial Hessian and `∂_t² ρ`. -/
theorem real_state_hess4 {W u v : ℝ × OpenAtom.Vec n → ℝ} (hu : ContDiff ℝ 2 u) (hv : ContDiff ℝ 2 v)
    {t : ℝ} (hS : ∀ y, SchrAt W u v (t, y)) (hreal : ∀ y, v (t, y) = 0) (x : OpenAtom.Vec n) :
    SpacetimeWorldline.hess4 (rho u v) (t, x)
      = fromBlocks (SpacetimeWorldline.hessSpace (rho u v) (t, x)) 0 0
          (SpacetimeSchur.scalarMatrix (SpacetimeWorldline.hessTime (rho u v) (t, x))) := by
  unfold SpacetimeWorldline.hess4
  rw [real_state_hessMixed_eq_zero hu hv hS hreal x]
  have c : SpacetimeSchur.colMatrix (0 : OpenAtom.Vec n) = 0 := by
    ext i j
    simp [SpacetimeSchur.colMatrix]
  rw [c]
  simp

/-- **The Hessian of a spacetime critical point at a real instant.** At a real instant of a Schroedinger state (where a spatial
critical point of the slice is a spacetime critical point, `real_state_spacetime_critical`) the numbers of positive and of
negative eigenvalues, and the rank, of the four-dimensional Hessian are those of the spatial Hessian plus one for the sign
of `∂_t² ρ`: rank `rank H3 + [∂_t² ρ ≠ 0]`. -/
theorem real_state_inertia {W u v : ℝ × OpenAtom.Vec n → ℝ} (hu : ContDiff ℝ 2 u) (hv : ContDiff ℝ 2 v)
    {t : ℝ} (hS : ∀ y, SchrAt W u v (t, y)) (hreal : ∀ y, v (t, y) = 0) (x : OpenAtom.Vec n) :
    QtaimProofs.numPos (SpacetimeWorldline.hess4_isHermitian (OpenAtom.contDiff_rho hu hv) (t, x))
        = QtaimProofs.numPos (SpacetimeWorldline.hessSpace_isHermitian (OpenAtom.contDiff_rho hu hv) (t, x))
          + (if 0 < SpacetimeWorldline.hessTime (rho u v) (t, x) then 1 else 0)
      ∧ QtaimProofs.numNeg (SpacetimeWorldline.hess4_isHermitian (OpenAtom.contDiff_rho hu hv) (t, x))
          = QtaimProofs.numNeg (SpacetimeWorldline.hessSpace_isHermitian (OpenAtom.contDiff_rho hu hv) (t, x))
            + (if SpacetimeWorldline.hessTime (rho u v) (t, x) < 0 then 1 else 0)
      ∧ (SpacetimeWorldline.hess4 (rho u v) (t, x)).rank
          = (SpacetimeWorldline.hessSpace (rho u v) (t, x)).rank
            + (if SpacetimeWorldline.hessTime (rho u v) (t, x) = 0 then 0 else 1) := by
  have hρ : ContDiff ℝ 2 (rho u v) := OpenAtom.contDiff_rho hu hv
  have e := real_state_hess4 hu hv hS hreal x
  have hA := SpacetimeWorldline.hessSpace_isHermitian hρ (t, x)
  have hSc := SpacetimeSchur.scalarMatrix_isHermitian (SpacetimeWorldline.hessTime (rho u v) (t, x))
  have hM : (fromBlocks (SpacetimeWorldline.hessSpace (rho u v) (t, x)) 0 0
      (SpacetimeSchur.scalarMatrix (SpacetimeWorldline.hessTime (rho u v) (t, x)))).IsHermitian :=
    Matrix.IsHermitian.fromBlocks hA (by simp) hSc
  refine ⟨?_, ?_, ?_⟩
  · rw [SpacetimeSchur.numPos_congr e (SpacetimeWorldline.hess4_isHermitian hρ (t, x)) hM,
      SpacetimeSchur.numPos_fromBlocks_diag hA hSc hM, SpacetimeSchur.numPos_scalar]
  · rw [SpacetimeSchur.numNeg_congr e (SpacetimeWorldline.hess4_isHermitian hρ (t, x)) hM,
      SpacetimeSchur.numNeg_fromBlocks_diag hA hSc hM, SpacetimeSchur.numNeg_scalar]
  · rw [e, SpacetimeSchur.rank_fromBlocks_diag hA hSc hM, SpacetimeSchur.rank_scalar]

end RealState

/-! ### G6: affine changes of the four coordinates, and the dependence on the slicing -/

section Affine

/-- The affine map `z ↦ Λ z + c` of four-dimensional coordinates: any mixing of time and space, boosts included. -/
def affineMap (Λ : Matrix (Fin 4) (Fin 4) ℝ) (c : Fin 4 → ℝ) : (Fin 4 → ℝ) → (Fin 4 → ℝ) :=
  fun z => Λ *ᵥ z + c

theorem hasFDerivAt_affineMap (Λ : Matrix (Fin 4) (Fin 4) ℝ) (c : Fin 4 → ℝ) (y : Fin 4 → ℝ) :
    HasFDerivAt (affineMap Λ c) (LinearMap.toContinuousLinearMap (Matrix.mulVecLin Λ)) y :=
  (LinearMap.toContinuousLinearMap (Matrix.mulVecLin Λ)).hasFDerivAt.add_const c

theorem contDiff_affineMap (Λ : Matrix (Fin 4) (Fin 4) ℝ) (c : Fin 4 → ℝ) : ContDiff ℝ 2 (affineMap Λ c) :=
  (LinearMap.toContinuousLinearMap (Matrix.mulVecLin Λ)).contDiff.add contDiff_const

theorem jacobianMatrix_affineMap (Λ : Matrix (Fin 4) (Fin 4) ℝ) (c : Fin 4 → ℝ) (y : Fin 4 → ℝ) :
    Core.jacobianMatrix (affineMap Λ c) y = Λ := by
  ext i j
  simp [Core.jacobianMatrix, (hasFDerivAt_affineMap Λ c y).fderiv]

/-- **A critical point of the four-dimensional density keeps its type under an invertible affine change of the
coordinates**: with the Jacobian `Λ` invertible, `y` is a critical point of `f ∘ (Λ · + c)` when `Λ y + c` is one of `f`,
and the two Hessian matrices have the same rank and the same numbers of positive and negative eigenvalues. The
statement is `Core.criticalType_comp` for four coordinates, one of them time; a Lorentz boost is the case of a
matrix `Λ` of determinant one. -/
theorem affine_criticalType (f : (Fin 4 → ℝ) → ℝ) (Λ : Matrix (Fin 4) (Fin 4) ℝ) (c y : Fin 4 → ℝ)
    (hf : ContDiffAt ℝ 2 f (affineMap Λ c y)) (hc : fderiv ℝ f (affineMap Λ c y) = 0) (hΛ : IsUnit Λ.det)
    (h1 : (Core.hessianMatrix f (affineMap Λ c y)).IsHermitian)
    (h2 : (Core.hessianMatrix (f ∘ affineMap Λ c) y).IsHermitian) :
    fderiv ℝ (f ∘ affineMap Λ c) y = 0 ∧ QtaimProofs.numPos h2 = QtaimProofs.numPos h1
      ∧ QtaimProofs.numNeg h2 = QtaimProofs.numNeg h1
      ∧ (Core.hessianMatrix (f ∘ affineMap Λ c) y).rank = (Core.hessianMatrix f (affineMap Λ c y)).rank :=
  Core.criticalType_comp f (affineMap Λ c) y hf (contDiff_affineMap Λ c).contDiffAt hc
    (by rw [jacobianMatrix_affineMap]; exact hΛ) h1 h2

/-- **The converse**: for an invertible `Λ`, critical points of `f ∘ (Λ · + c)` are exactly the preimages of the critical
points of `f`. -/
theorem affine_critical_iff (f : (Fin 4 → ℝ) → ℝ) (Λ : Matrix (Fin 4) (Fin 4) ℝ) (c y : Fin 4 → ℝ)
    (hf : DifferentiableAt ℝ f (affineMap Λ c y)) (hΛ : IsUnit Λ.det) :
    fderiv ℝ (f ∘ affineMap Λ c) y = 0 ↔ fderiv ℝ f (affineMap Λ c y) = 0 :=
  Core.critical_comp_iff f (affineMap Λ c) y hf ((contDiff_affineMap Λ c).differentiable (by norm_num) y)
    (by rw [jacobianMatrix_affineMap]; exact hΛ)

/-- The boost of velocity `v` and Lorentz factor `γ` in the `(t, x)` plane, with `c = 1`. -/
def boostMatrix (γ v : ℝ) : Matrix (Fin 4) (Fin 4) ℝ :=
  !![γ, -(γ * v), 0, 0; -(γ * v), γ, 0, 0; 0, 0, 1, 0; 0, 0, 0, 1]

theorem det_boostMatrix (γ v : ℝ) : (boostMatrix γ v).det = γ ^ 2 * (1 - v ^ 2) := by
  simp [boostMatrix, Matrix.det_succ_row_zero, Fin.sum_univ_succ, Fin.succAbove]
  ring

/-- **A boost keeps the type of a critical point of the four-dimensional density.** -/
theorem boost_criticalType (f : (Fin 4 → ℝ) → ℝ) (γ v : ℝ) (hγ : γ ^ 2 * (1 - v ^ 2) = 1) (c y : Fin 4 → ℝ)
    (hf : ContDiffAt ℝ 2 f (affineMap (boostMatrix γ v) c y)) (hc : fderiv ℝ f (affineMap (boostMatrix γ v) c y) = 0)
    (h1 : (Core.hessianMatrix f (affineMap (boostMatrix γ v) c y)).IsHermitian)
    (h2 : (Core.hessianMatrix (f ∘ affineMap (boostMatrix γ v) c) y).IsHermitian) :
    fderiv ℝ (f ∘ affineMap (boostMatrix γ v) c) y = 0 ∧ QtaimProofs.numPos h2 = QtaimProofs.numPos h1
      ∧ QtaimProofs.numNeg h2 = QtaimProofs.numNeg h1
      ∧ (Core.hessianMatrix (f ∘ affineMap (boostMatrix γ v) c) y).rank
          = (Core.hessianMatrix f (affineMap (boostMatrix γ v) c y)).rank :=
  affine_criticalType f (boostMatrix γ v) c y hf hc (by rw [det_boostMatrix, hγ]; exact isUnit_one) h1 h2

/-- A conserved current in one space dimension: `J⁰ = 1 - x² - t`, `J¹ = x`, with `∂_t J⁰ + ∂_x J¹ = 0`. -/
def exJ0 (t x : ℝ) : ℝ := 1 - x ^ 2 - t

def exJ1 (_t x : ℝ) : ℝ := x

theorem exJ_continuity (t x : ℝ) :
    HasDerivAt (fun s => exJ0 s x) (-1) t ∧ HasDerivAt (fun y => exJ1 t y) 1 x := by
  refine ⟨?_, ?_⟩
  · unfold exJ0
    simpa using ((hasDerivAt_id t).const_sub (1 - x ^ 2))
  · unfold exJ1
    exact hasDerivAt_id x

/-- On the slice `t = 0` the density `J⁰` has a critical point at `x = 0`. -/
theorem exJ0_critical : HasDerivAt (fun x => exJ0 0 x) 0 0 := by
  unfold exJ0
  simpa using (((hasDerivAt_pow 2 (0 : ℝ)).const_sub 1).sub_const 0)

/-- The time component in the frame boosted by `v`, `J'⁰ = γ (J⁰ - v J¹)`, along the boosted slice `t' = 0` through the
origin, whose spacetime points are `(t, x) = (γ v x', γ x')`. -/
def boostedSlice (γ v x' : ℝ) : ℝ := γ * (exJ0 (γ * v * x') (γ * x') - v * exJ1 (γ * v * x') (γ * x'))

/-- **The critical point of the density depends on the slicing.** The point `x = 0` is a critical point of `J⁰` on the
slice `t = 0`, but along the boosted slice through the same spacetime point the density has the slope `-2 γ² v`, which is not zero
for a boost `v ≠ 0`. -/
theorem boosted_slice_not_critical (γ v : ℝ) (hγ : γ ≠ 0) (hv : v ≠ 0) :
    HasDerivAt (boostedSlice γ v) (-2 * γ ^ 2 * v) 0 ∧ -2 * γ ^ 2 * v ≠ 0 := by
  refine ⟨?_, ?_⟩
  · have e : boostedSlice γ v = fun x' => γ * (1 - γ ^ 2 * x' ^ 2 - 2 * γ * v * x') := by
      funext x'
      unfold boostedSlice exJ0 exJ1
      ring
    rw [e]
    have h1 : HasDerivAt (fun x' : ℝ => γ ^ 2 * x' ^ 2) 0 0 := by
      simpa using ((hasDerivAt_pow 2 (0 : ℝ)).const_mul (γ ^ 2))
    have h2 : HasDerivAt (fun x' : ℝ => 2 * γ * v * x') (2 * γ * v) 0 := by
      simpa using (hasDerivAt_id (0 : ℝ)).const_mul (2 * γ * v)
    have h3 := (((h1.const_sub 1).fun_sub h2).const_mul γ)
    exact h3.congr_deriv (by ring)
  · have : γ ^ 2 ≠ 0 := pow_ne_zero 2 hγ
    intro h
    have h' : (-2 : ℝ) * (γ ^ 2 * v) = 0 := by linarith
    rcases mul_eq_zero.1 h' with h0 | h0
    · norm_num at h0
    · rcases mul_eq_zero.1 h0 with h1 | h1
      · exact this h1
      · exact hv h1

end Affine

/-! ### G4: a fold (turning point), the birth of a pair of spatial critical points, which is not a spacetime critical point -/

section Fold

/-- **A fold.** In one space dimension `ρ (t, x) = x³/3 + t x + t`: `∂_x ρ = x² + t` and `∂_t ρ = x + 1`. -/
noncomputable def foldDensity : ℝ × (Fin 1 → ℝ) → ℝ := fun p => (1 / 3) * (p.2 0) ^ 3 + p.1 * p.2 0 + p.1

theorem hasFDerivAt_fold_x (p : ℝ × (Fin 1 → ℝ)) :
    HasFDerivAt (fun q : ℝ × (Fin 1 → ℝ) => q.2 0)
      ((ContinuousLinearMap.proj (R := ℝ) (φ := fun _ : Fin 1 => ℝ) 0).comp
        (ContinuousLinearMap.snd ℝ ℝ (Fin 1 → ℝ))) p :=
  ((ContinuousLinearMap.proj (R := ℝ) (φ := fun _ : Fin 1 => ℝ) 0).comp
    (ContinuousLinearMap.snd ℝ ℝ (Fin 1 → ℝ))).hasFDerivAt

theorem hasFDerivAt_fold_t (p : ℝ × (Fin 1 → ℝ)) :
    HasFDerivAt (fun q : ℝ × (Fin 1 → ℝ) => q.1) (ContinuousLinearMap.fst ℝ ℝ (Fin 1 → ℝ)) p :=
  hasFDerivAt_fst

theorem hasFDerivAt_fold (p : ℝ × (Fin 1 → ℝ)) :
    HasFDerivAt foldDensity
      ((p.2 0 + 1) • ContinuousLinearMap.fst ℝ ℝ (Fin 1 → ℝ)
        + (p.2 0 ^ 2 + p.1) • (ContinuousLinearMap.proj (R := ℝ) (φ := fun _ : Fin 1 => ℝ) 0).comp
            (ContinuousLinearMap.snd ℝ ℝ (Fin 1 → ℝ))) p := by
  have h := (((hasFDerivAt_fold_x p).pow 3).const_mul (1 / 3)).add
    ((hasFDerivAt_fold_t p).mul (hasFDerivAt_fold_x p)) |>.add (hasFDerivAt_fold_t p)
  refine h.congr_fderiv ?_
  refine ContinuousLinearMap.ext fun v => ?_
  simp
  ring

theorem fold_fderiv (p u : ℝ × (Fin 1 → ℝ)) :
    fderiv ℝ foldDensity p u = (p.2 0 + 1) * u.1 + (p.2 0 ^ 2 + p.1) * u.2 0 := by
  rw [(hasFDerivAt_fold p).fderiv]
  simp

theorem contDiff_fold : ContDiff ℝ 2 foldDensity := by
  have hx : ContDiff ℝ 2 (fun q : ℝ × (Fin 1 → ℝ) => q.2 0) :=
    ((ContinuousLinearMap.proj (R := ℝ) (φ := fun _ : Fin 1 => ℝ) 0).comp
      (ContinuousLinearMap.snd ℝ ℝ (Fin 1 → ℝ))).contDiff
  have ht : ContDiff ℝ 2 (fun q : ℝ × (Fin 1 → ℝ) => q.1) := contDiff_fst
  exact ((contDiff_const.mul (hx.pow 3)).add (ht.mul hx)).add ht

/-- The second derivative of the fold: `∂² ρ (u, w) = u_x w_t + (2 x u_x + u_t) w_x`. -/
theorem fold_fderiv_fderiv (p u w : ℝ × (Fin 1 → ℝ)) :
    fderiv ℝ (fderiv ℝ foldDensity) p u w = u.2 0 * w.1 + (2 * p.2 0 * u.2 0 + u.1) * w.2 0 := by
  have h1 := SpacetimeWorldline.hasFDerivAt_fderiv_apply contDiff_fold p w
  have e : (fun q => fderiv ℝ foldDensity q w)
      = fun q : ℝ × (Fin 1 → ℝ) => (q.2 0 + 1) * w.1 + (q.2 0 ^ 2 + q.1) * w.2 0 :=
    funext fun q => fold_fderiv q w
  rw [e] at h1
  have h2 : HasFDerivAt (fun q : ℝ × (Fin 1 → ℝ) => (q.2 0 + 1) * w.1 + (q.2 0 ^ 2 + q.1) * w.2 0)
      (w.1 • ((ContinuousLinearMap.proj (R := ℝ) (φ := fun _ : Fin 1 => ℝ) 0).comp
          (ContinuousLinearMap.snd ℝ ℝ (Fin 1 → ℝ)))
        + w.2 0 • ((2 * p.2 0) • (ContinuousLinearMap.proj (R := ℝ) (φ := fun _ : Fin 1 => ℝ) 0).comp
          (ContinuousLinearMap.snd ℝ ℝ (Fin 1 → ℝ)) + ContinuousLinearMap.fst ℝ ℝ (Fin 1 → ℝ))) p := by
    have hx := hasFDerivAt_fold_x p
    have ht := hasFDerivAt_fold_t p
    have h := (((hx.add_const 1).mul_const w.1).add (((hx.pow 2).add ht).mul_const (w.2 0)))
    refine h.congr_fderiv ?_
    refine ContinuousLinearMap.ext fun v => ?_
    simp
  have h3 := h1.unique h2
  have h4 := congrArg (fun L : (ℝ × (Fin 1 → ℝ)) →L[ℝ] ℝ => L u) h3
  simp at h4
  rw [h4]
  ring

/-- The spatial critical points of the slice at time `t` are the solutions of `x² + t = 0`. -/
theorem fold_spatial_critical_iff (t x : ℝ) :
    fderiv ℝ foldDensity (t, fun _ => x) (0, Pi.single 0 1) = 0 ↔ x ^ 2 + t = 0 := by
  rw [fold_fderiv]
  simp

/-- **No critical point for `t > 0`.** -/
theorem fold_no_spatial_critical (t : ℝ) (ht : 0 < t) (x : ℝ) :
    fderiv ℝ foldDensity (t, fun _ => x) (0, Pi.single 0 1) ≠ 0 := by
  rw [Ne, fold_spatial_critical_iff]
  nlinarith [sq_nonneg x]

/-- **Two critical points of opposite type for `t < 0`**: `x = ± r` with `r = √(-t)`, where the spatial second
derivative `∂_x² ρ = 2 x` is `+2 r` and `-2 r`: the pair born at the turning point `t = 0`. -/
theorem fold_pair (t : ℝ) (ht : t < 0) :
    (∃ r : ℝ, 0 < r ∧ r ^ 2 + t = 0
      ∧ fderiv ℝ foldDensity (t, fun _ => r) (0, Pi.single 0 1) = 0
      ∧ fderiv ℝ foldDensity (t, fun _ => -r) (0, Pi.single 0 1) = 0
      ∧ 0 < SpacetimeWorldline.hessSpace foldDensity (t, fun _ => r) 0 0
      ∧ SpacetimeWorldline.hessSpace foldDensity (t, fun _ => -r) 0 0 < 0) := by
  refine ⟨Real.sqrt (-t), Real.sqrt_pos.2 (by linarith), ?_, ?_, ?_, ?_, ?_⟩
  · rw [Real.sq_sqrt (by linarith)]
    ring
  · rw [fold_spatial_critical_iff, Real.sq_sqrt (by linarith)]
    ring
  · rw [fold_spatial_critical_iff, neg_sq, Real.sq_sqrt (by linarith)]
    ring
  · have hr : 0 < Real.sqrt (-t) := Real.sqrt_pos.2 (neg_pos.2 ht)
    simp only [SpacetimeWorldline.hessSpace, Matrix.of_apply, fold_fderiv_fderiv]
    simp
    linarith
  · have hr : 0 < Real.sqrt (-t) := Real.sqrt_pos.2 (neg_pos.2 ht)
    simp only [SpacetimeWorldline.hessSpace, Matrix.of_apply, fold_fderiv_fderiv]
    simp
    linarith

/-- **A fold (turning point) is not a spacetime critical point.** At the turning point `(t, x) = (0, 0)` of the fold density
the spatial gradient `∂_x ρ` is zero and so is the spatial second derivative `∂_x² ρ` (`det H3 = 0`, a degenerate spatial
critical point at which the pair of critical points is born); the null direction `v = ∂_x` has `v · ∂_t ∇ρ = ∂_x ∂_t ρ = 1`
and `∂_x³ ρ = 2`, both not zero (a simple fold); but `∂_t ρ = 1`, so the four-dimensional gradient is not zero. -/
theorem fold_turning_point_not_spacetime_critical :
    fderiv ℝ foldDensity (0, fun _ => 0) (0, Pi.single 0 1) = 0
      ∧ SpacetimeWorldline.hessSpace foldDensity (0, fun _ => 0) 0 0 = 0
      ∧ SpacetimeWorldline.hessMixed foldDensity (0, fun _ => 0) 0 = 1
      ∧ deriv (deriv (deriv (fun x : ℝ => foldDensity (0, fun _ => x)))) 0 = 2
      ∧ fderiv ℝ foldDensity (0, fun _ => 0) (1, 0) = 1
      ∧ fderiv ℝ foldDensity (0, fun _ => 0) ≠ 0 := by
  have h1 : fderiv ℝ foldDensity (0, fun _ => (0 : ℝ)) (1, 0) = 1 := by
    rw [fold_fderiv]
    simp
  have h3 : deriv (deriv (deriv (fun x : ℝ => foldDensity (0, fun _ => x)))) 0 = 2 := by
    have e : (fun x : ℝ => foldDensity (0, fun _ => x)) = fun x => (1 / 3 : ℝ) * x ^ 3 := by
      funext x
      simp [foldDensity]
    have d1 : deriv (fun x : ℝ => (1 / 3 : ℝ) * x ^ 3) = fun x => x ^ 2 := by
      funext x
      rw [((hasDerivAt_pow 3 x).const_mul (1 / 3 : ℝ)).deriv]
      ring
    have d2 : deriv (fun x : ℝ => x ^ 2) = fun x => 2 * x := by
      funext x
      rw [(hasDerivAt_pow 2 x).deriv]
      simp
    have d3 : deriv (fun x : ℝ => 2 * x) 0 = 2 := by
      simp
    rw [e, d1, d2, d3]
  refine ⟨?_, ?_, ?_, h3, h1, ?_⟩
  · rw [fold_fderiv]
    simp
  · simp only [SpacetimeWorldline.hessSpace, Matrix.of_apply, fold_fderiv_fderiv]
    simp
  · simp only [SpacetimeWorldline.hessMixed, fold_fderiv_fderiv]
    simp
  · intro h
    rw [h] at h1
    simp at h1

/-- **A spacetime critical point of the fold density.** The density has a spacetime critical point, `∇ρ = 0` and
`∂_t ρ = 0`, at `(t, x) = (-1, -1)`, a nondegenerate saddle: `∂_x² ρ = -2`, `∂_x ∂_t ρ = 1`, `∂_t² ρ = 0`, with the Schur complement `1/2`. -/
theorem fold_spacetime_critical_point :
    fderiv ℝ foldDensity (-1, fun _ => -1) = 0
      ∧ SpacetimeWorldline.hessSpace foldDensity (-1, fun _ => -1) = SpacetimeSchur.scalarMatrix (-2)
      ∧ SpacetimeWorldline.hessMixed foldDensity (-1, fun _ => -1) = (fun _ => 1)
      ∧ SpacetimeWorldline.hessTime foldDensity (-1, fun _ => -1) = 0
      ∧ SpacetimeWorldline.schurTime foldDensity (-1, fun _ => -1) = 1 / 2 := by
  have hs : SpacetimeWorldline.hessSpace foldDensity (-1, fun _ => -1) = SpacetimeSchur.scalarMatrix (-2) := by
    ext i j
    fin_cases i
    fin_cases j
    simp only [SpacetimeWorldline.hessSpace, Matrix.of_apply, fold_fderiv_fderiv, SpacetimeSchur.scalarMatrix]
    simp
  have hm : SpacetimeWorldline.hessMixed foldDensity (-1, fun _ => -1) = fun _ => 1 := by
    funext i
    fin_cases i
    simp only [SpacetimeWorldline.hessMixed, fold_fderiv_fderiv]
    simp
  have ht : SpacetimeWorldline.hessTime foldDensity (-1, fun _ => -1) = 0 := by
    simp only [SpacetimeWorldline.hessTime, fold_fderiv_fderiv]
    simp
  refine ⟨?_, hs, hm, ht, ?_⟩
  · refine ContinuousLinearMap.ext fun u => ?_
    rw [fold_fderiv]
    simp
  · have inv : (SpacetimeSchur.scalarMatrix (-2))⁻¹ = SpacetimeSchur.scalarMatrix (-1 / 2) := by
      refine Matrix.inv_eq_right_inv ?_
      ext i j
      fin_cases i
      fin_cases j
      simp [SpacetimeSchur.scalarMatrix, Matrix.mul_apply]
      norm_num
    unfold SpacetimeWorldline.schurTime
    rw [hs, hm, ht, inv]
    simp [SpacetimeSchur.scalarMatrix, Matrix.mulVec, dotProduct]
    norm_num

/-- **The inertia of that spacetime critical point**: one positive and one negative eigenvalue, rank two. -/
theorem fold_spacetime_critical_inertia :
    QtaimProofs.numPos (SpacetimeWorldline.hess4_isHermitian contDiff_fold ((-1 : ℝ), fun _ : Fin 1 => (-1 : ℝ))) = 1
      ∧ QtaimProofs.numNeg (SpacetimeWorldline.hess4_isHermitian contDiff_fold ((-1 : ℝ), fun _ : Fin 1 => (-1 : ℝ))) = 1
      ∧ (SpacetimeWorldline.hess4 foldDensity (-1, fun _ => -1)).rank = 2 := by
  obtain ⟨_, hs, hm, ht, _⟩ := fold_spacetime_critical_point
  have hA : (SpacetimeWorldline.hessSpace foldDensity (-1, fun _ => -1)).IsHermitian :=
    SpacetimeWorldline.hessSpace_isHermitian contDiff_fold _
  have hdet : IsUnit (SpacetimeWorldline.hessSpace foldDensity (-1, fun _ => -1)).det := by
    rw [hs]
    simp [SpacetimeSchur.scalarMatrix, Matrix.det_unique]
  have hsymm : (SpacetimeWorldline.hessSpace foldDensity (-1, fun _ => -1))ᵀ
      = SpacetimeWorldline.hessSpace foldDensity (-1, fun _ => -1) := by
    have h := hA
    unfold Matrix.IsHermitian at h
    rwa [Matrix.conjTranspose_eq_transpose_of_trivial] at h
  have h := SpacetimeSchur.inertia_schur_scalar hsymm hdet (SpacetimeWorldline.hessMixed foldDensity (-1, fun _ => -1))
    (SpacetimeWorldline.hessTime foldDensity (-1, fun _ => -1))
    (SpacetimeWorldline.hess4_isHermitian contDiff_fold _) hA
  have hschur := (fold_spacetime_critical_point).2.2.2.2
  unfold SpacetimeWorldline.schurTime at hschur
  obtain ⟨a1, a2, a3⟩ := h
  have nA : QtaimProofs.numPos hA = 0 ∧ QtaimProofs.numNeg hA = 1 ∧ (SpacetimeWorldline.hessSpace foldDensity (-1, fun _ => -1)).rank = 1 := by
    have hsc : (SpacetimeSchur.scalarMatrix (-2)).IsHermitian := SpacetimeSchur.scalarMatrix_isHermitian _
    have e1 : QtaimProofs.numPos hA = QtaimProofs.numPos hsc := by
      congr 1
    have e2 : QtaimProofs.numNeg hA = QtaimProofs.numNeg hsc := by
      congr 1
    refine ⟨?_, ?_, ?_⟩
    · rw [e1, SpacetimeSchur.numPos_scalar]; simp
    · rw [e2, SpacetimeSchur.numNeg_scalar]; simp
    · rw [hs, SpacetimeSchur.rank_scalar]; simp
  rw [hschur] at a1 a2 a3
  refine ⟨?_, ?_, ?_⟩
  · refine a1.trans ?_
    rw [nA.1]
    norm_num
  · refine a2.trans ?_
    rw [nA.2.1]
    norm_num
  · refine a3.trans ?_
    rw [nA.2.2]
    norm_num

end Fold

end QtaimProofs.SpacetimeEvents
