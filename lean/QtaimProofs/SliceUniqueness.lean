/-
Copyright (C) 2026 Eric C. Brown.

Which densities a boundary vector of the slice can close, for the Dirac equation.

A boundary vector is taken in the widest form that K3 admits for the slice: at each point a real bilinear in the spinor and its
kinetic momenta `p_k = π_k ψ`, `Z_i = Re ψ† M_i ψ + Σ_k Re ψ† B_ik p_k`, with constant matrices. Strict closure (`δZ = 2 ε Z`, no
gradient of `ε`) says that every `B_ik` is Hermitian. On a stationary solution, `Σ_k α_k p_k = (e - μ β) ψ` with
`e = (E - V)/c` and `μ = m c`. Suppose that one component of `Z` is there the derivative of a density `ψ† N ψ`, that is
`Re ψ† (i N) p_i` in units of `2/ħ`, whatever the state and the energy.

* `density_commutes`: then `N` commutes with every `α_k`. No covariance is assumed.
* `density_is_J0`: if `N` also commutes with `β` (the density is even under space reflection), `N` is a real multiple of the unit
  matrix: the density is `J⁰ = ψ† ψ`, up to its scale.
* `scalar_density_not_closed`: the scalar density `ψ† β ψ` is closed by no such vector.

Not here: vectors with a time derivative (the scalar density has one); vectors with coefficients that depend on the potentials
or on position; that K1 and K2 force the choice of a representative; states that are not stationary.
-/
import QtaimProofs.GammaMCRelSliceRep

open Matrix Complex

namespace QtaimProofs.SliceUniqueness

variable {s : Type*} [Fintype s] [DecidableEq s]

/-- A matrix whose real bilinear form is zero is zero. -/
theorem eq_zero_of_re_form {X : Matrix s s ℂ} (h : ∀ u v : s → ℂ, (star u ⬝ᵥ (X *ᵥ v)).re = 0) : X = 0 := by
  ext i j
  have e : ∀ z : ℂ, star (Pi.single i (1 : ℂ) : s → ℂ) ⬝ᵥ (X *ᵥ Pi.single j z) = X i j * z := by
    intro z
    have : star (Pi.single i (1 : ℂ) : s → ℂ) = Pi.single i 1 := by
      funext k
      by_cases hk : k = i
      · subst hk; simp
      · simp [hk]
    rw [this, single_one_dotProduct, mulVec_single]
    simp
  have h1 := h (Pi.single i 1) (Pi.single j 1)
  have h2 := h (Pi.single i 1) (Pi.single j I)
  rw [e] at h1 h2
  apply Complex.ext
  · simpa using h1
  · simpa using h2

/-- A matrix with a real quadratic form that is zero is minus its adjoint. -/
theorem skew_of_re_quadratic {X : Matrix s s ℂ} (h : ∀ u : s → ℂ, (star u ⬝ᵥ (X *ᵥ u)).re = 0) : Xᴴ = -X := by
  have adj : ∀ u v : s → ℂ, (star u ⬝ᵥ (Xᴴ *ᵥ v)).re = (star v ⬝ᵥ (X *ᵥ u)).re := by
    intro u v
    have : star u ⬝ᵥ (Xᴴ *ᵥ v) = star (star v ⬝ᵥ (X *ᵥ u)) := by
      rw [star_dotProduct, star_mulVec, ← dotProduct_mulVec, conjTranspose_conjTranspose]
    rw [this]
    simp
  have : Xᴴ + X = 0 := eq_zero_of_re_form fun u v => by
    have p := h (u + v)
    rw [star_add, mulVec_add, add_dotProduct, dotProduct_add, dotProduct_add] at p
    simp only [Complex.add_re] at p
    rw [Matrix.add_mulVec, dotProduct_add, Complex.add_re, adj]
    linarith [h u, h v]
  exact eq_neg_of_add_eq_zero_left this

/-- **The density closed on shell commutes with every `α`.** `i` is one direction; `B k` are the matrices of component `i`. -/
theorem density_commutes (α : Fin 3 → Matrix s s ℂ) (β : Matrix s s ℂ) (sq : ∀ k, α k * α k = 1)
    (anti : ∀ j k, j ≠ k → α j * α k = -(α k * α j)) (herm : ∀ k, (α k)ᴴ = α k) (μ : ℝ) (i : Fin 3)
    (M : Matrix s s ℂ) (B : Fin 3 → Matrix s s ℂ) (hB : ∀ k, (B k)ᴴ = B k) (N : Matrix s s ℂ) (hN : Nᴴ = N)
    (closed : ∀ (e : ℝ) (ψ : s → ℂ) (p : Fin 3 → s → ℂ),
      ∑ k, α k *ᵥ p k = (e : ℂ) • ψ - (μ : ℂ) • (β *ᵥ ψ) →
      (star ψ ⬝ᵥ (M *ᵥ ψ)).re + ∑ k, (star ψ ⬝ᵥ (B k *ᵥ p k)).re = (star ψ ⬝ᵥ ((I • N) *ᵥ p i)).re) :
    ∀ k, N * α k = α k * N := by
  -- jets with `p_i = v`, `p_j` fixed by the equation, and the third momentum zero
  have test : ∀ j, j ≠ i → ∀ (e : ℝ) (ψ v : s → ℂ),
      (star ψ ⬝ᵥ (M *ᵥ ψ)).re + (star ψ ⬝ᵥ (B i *ᵥ v)).re
        + (star ψ ⬝ᵥ (B j *ᵥ (α j *ᵥ ((e : ℂ) • ψ - (μ : ℂ) • (β *ᵥ ψ) - α i *ᵥ v)))).re
      = (star ψ ⬝ᵥ ((I • N) *ᵥ v)).re := by
    intro j hj e ψ v
    have h := closed e ψ
      (fun k => if k = i then v else if k = j then α j *ᵥ ((e : ℂ) • ψ - (μ : ℂ) • (β *ᵥ ψ) - α i *ᵥ v) else 0) ?_
    · rw [ite_eq_left rfl, ← Finset.add_sum_erase _ _ (Finset.mem_univ i),
        ← Finset.add_sum_erase _ _ (Finset.mem_erase.2 ⟨hj, Finset.mem_univ j⟩), ite_eq_left rfl, ite_eq_right hj, ite_eq_left rfl,
        Finset.sum_eq_zero, add_zero] at h
      · linarith
      · intro k hk
        simp only [Finset.mem_erase] at hk
        rw [ite_eq_right hk.2.1, ite_eq_right hk.1, mulVec_zero, dotProduct_zero, Complex.zero_re]
    · rw [← Finset.add_sum_erase _ _ (Finset.mem_univ i),
        ← Finset.add_sum_erase _ _ (Finset.mem_erase.2 ⟨hj, Finset.mem_univ j⟩), ite_eq_left rfl, ite_eq_right hj, ite_eq_left rfl,
        Finset.sum_eq_zero, add_zero, mulVec_mulVec, sq, one_mulVec]
      · abel
      · intro k hk
        simp only [Finset.mem_erase] at hk
        rw [ite_eq_right hk.2.1, ite_eq_right hk.1, mulVec_zero]
  -- the part linear in `v`
  have lin : ∀ j, j ≠ i → B i - B j * α j * α i = I • N := by
    intro j hj
    rw [← sub_eq_zero]
    refine eq_zero_of_re_form fun ψ v => ?_
    have h1 := test j hj 0 ψ v
    have h0 := test j hj 0 ψ 0
    simp only [mulVec_sub, mulVec_zero, dotProduct_sub, dotProduct_zero, Complex.sub_re, Complex.zero_re, mulVec_mulVec,
      sub_zero, add_zero] at h1 h0
    simp only [sub_mulVec, dotProduct_sub, Complex.sub_re, Matrix.mul_assoc] at h1 h0 ⊢
    linarith
  -- the part linear in the energy
  have skew : ∀ j, j ≠ i → (B j * α j)ᴴ = -(B j * α j) := by
    intro j hj
    refine skew_of_re_quadratic fun ψ => ?_
    have h1 := test j hj 1 ψ 0
    have h0 := test j hj 0 ψ 0
    simp only [mulVec_sub, mulVec_zero, dotProduct_sub, dotProduct_zero, Complex.sub_re, Complex.zero_re, mulVec_mulVec,
      sub_zero, add_zero, Complex.ofReal_one, one_smul, Complex.ofReal_zero, zero_smul] at h1 h0
    linarith
  have key : ∀ j, j ≠ i → (2 * I) • N = -(B j * α j * α i) - α i * (B j * α j) := by
    intro j hj
    have a := lin j hj
    have b := congrArg conjTranspose a
    rw [conjTranspose_sub, conjTranspose_mul, skew j hj, herm, hB, conjTranspose_smul, hN] at b
    have c : (star I : ℂ) = -I := by simp
    rw [c] at b
    have d : (2 * I) • N = I • N - (-I) • N := by module
    rw [d, ← a, ← b]
    noncomm_ring
  have two : (2 * I : ℂ) ≠ 0 := mul_ne_zero two_ne_zero I_ne_zero
  have cancel : ∀ k, ((2 * I) • N) * α k = α k * ((2 * I) • N) → N * α k = α k * N := by
    intro k h
    rw [smul_mul_assoc, mul_smul_comm] at h
    exact smul_right_injective _ two h
  intro k
  apply cancel
  by_cases hk : k = i
  · subst hk
    obtain ⟨j, hj⟩ : ∃ j : Fin 3, j ≠ k := exists_ne k
    rw [key j hj, sub_mul, mul_sub, neg_mul, mul_neg, Matrix.mul_assoc _ (α k) (α k), sq, Matrix.mul_assoc (α k) _ (α k),
      ← Matrix.mul_assoc (α k) (α k), sq]
    noncomm_ring
  · have hX : B k * α k * α k = -(α k * (B k * α k)) := by
      have h := skew k hk
      rw [conjTranspose_mul, herm, hB] at h
      rw [← Matrix.mul_assoc, h, neg_mul, neg_neg]
    have ai : α i * α k = -(α k * α i) := anti i k (Ne.symm hk)
    have e1 : B k * α k * α i * α k = α k * (B k * α k * α i) := by
      rw [Matrix.mul_assoc _ (α i), ai, mul_neg, ← Matrix.mul_assoc _ (α k) (α i), hX, neg_mul, neg_neg, Matrix.mul_assoc]
    have e2 : α i * (B k * α k) * α k = α k * (α i * (B k * α k)) := by
      rw [Matrix.mul_assoc (α i), hX, mul_neg, ← Matrix.mul_assoc, ai, neg_mul, neg_neg, Matrix.mul_assoc]
    rw [key k hk, sub_mul, mul_sub, neg_mul, mul_neg, e1, e2]

/-! ### The Dirac matrices -/

open QtaimProofs.GammaMCRel (alphaM betaM)

theorem alphaM_sq (k : Fin 3) : alphaM k * alphaM k = 1 := by
  fin_cases k <;> ext a b <;> fin_cases a <;> fin_cases b <;>
    simp [alphaM, Matrix.mul_apply, Fin.sum_univ_four]

theorem alphaM_anti (j k : Fin 3) (h : j ≠ k) : alphaM j * alphaM k = -(alphaM k * alphaM j) := by
  fin_cases j <;> fin_cases k <;> try exact absurd rfl h
  all_goals
    ext a b
    fin_cases a <;> fin_cases b <;> simp [alphaM, Matrix.mul_apply, Fin.sum_univ_four]

theorem alphaM_herm (k : Fin 3) : (alphaM k)ᴴ = alphaM k := by
  fin_cases k <;> ext a b <;> fin_cases a <;> fin_cases b <;> simp [alphaM, conjTranspose_apply]

/-- **The density of the slice is `J⁰`.** A density `ψ† N ψ` that is even under space reflection and whose derivative is, on
every stationary solution, a component of a boundary vector of the slice, is a real multiple of `ψ† ψ`. -/
theorem density_is_J0 (μ : ℝ) (i : Fin 3) (M : Matrix (Fin 4) (Fin 4) ℂ) (B : Fin 3 → Matrix (Fin 4) (Fin 4) ℂ)
    (hB : ∀ k, (B k)ᴴ = B k) (N : Matrix (Fin 4) (Fin 4) ℂ) (hN : Nᴴ = N) (parity : N * betaM = betaM * N)
    (closed : ∀ (e : ℝ) (ψ : Fin 4 → ℂ) (p : Fin 3 → Fin 4 → ℂ),
      ∑ k, alphaM k *ᵥ p k = (e : ℂ) • ψ - (μ : ℂ) • (betaM *ᵥ ψ) →
      (star ψ ⬝ᵥ (M *ᵥ ψ)).re + ∑ k, (star ψ ⬝ᵥ (B k *ᵥ p k)).re = (star ψ ⬝ᵥ ((I • N) *ᵥ p i)).re) :
    ∃ a : ℝ, N = (a : ℂ) • (1 : Matrix (Fin 4) (Fin 4) ℂ) := by
  have c := density_commutes alphaM betaM alphaM_sq alphaM_anti alphaM_herm μ i M B hB N hN closed
  have x := fun a b => congrFun (congrFun (c 0) a) b
  have y := fun a b => congrFun (congrFun (c 1) a) b
  have z := fun a b => congrFun (congrFun (c 2) a) b
  have q := fun a b => congrFun (congrFun parity a) b
  have real : (N 0 0).im = 0 := by
    have := congrFun (congrFun hN 0) 0
    rw [conjTranspose_apply] at this
    exact Complex.conj_eq_iff_im.1 this
  refine ⟨(N 0 0).re, ?_⟩
  have r : ((N 0 0).re : ℂ) = N 0 0 := Complex.ext (by simp) (by simp [real])
  rw [r]
  simp only [alphaM, betaM, Matrix.mul_apply, Fin.sum_univ_four] at x y z q
  have all : ∀ a b, N a b = (N 0 0) * (1 : Matrix (Fin 4) (Fin 4) ℂ) a b := by
    simp [Fin.forall_fin_succ, Matrix.one_apply] at x y z q ⊢
    have hI : (I : ℂ) * I = -1 := I_mul_I
    grind
  ext a b
  simpa using all a b

/-- **The scalar density `ψ̄ψ` is out of reach of the slice.** -/
theorem scalar_density_not_closed (μ : ℝ) (i : Fin 3) (M : Matrix (Fin 4) (Fin 4) ℂ) (B : Fin 3 → Matrix (Fin 4) (Fin 4) ℂ)
    (hB : ∀ k, (B k)ᴴ = B k) :
    ¬ ∀ (e : ℝ) (ψ : Fin 4 → ℂ) (p : Fin 3 → Fin 4 → ℂ),
      ∑ k, alphaM k *ᵥ p k = (e : ℂ) • ψ - (μ : ℂ) • (betaM *ᵥ ψ) →
      (star ψ ⬝ᵥ (M *ᵥ ψ)).re + ∑ k, (star ψ ⬝ᵥ (B k *ᵥ p k)).re = (star ψ ⬝ᵥ ((I • betaM) *ᵥ p i)).re := by
  intro closed
  have hb : (betaM)ᴴ = betaM := by
    ext a b; fin_cases a <;> fin_cases b <;> simp [betaM, conjTranspose_apply]
  obtain ⟨a, h⟩ := density_is_J0 μ i M B hB betaM hb rfl closed
  have h0 := congrFun (congrFun h 0) 0
  have h2 := congrFun (congrFun h 2) 2
  simp [betaM] at h0 h2
  rw [← h0] at h2
  norm_num at h2

end QtaimProofs.SliceUniqueness
