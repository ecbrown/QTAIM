/-
The Schur form of a spacetime Hessian (loose end G1 of the register for `Gamma_MC^rel`).

At a critical point of a density `ρ(r, t)` the four-dimensional Hessian is the block matrix `H = [[H3, h], [hᵀ, a]]`, with
`H3` the spatial Hessian, `h = ∂_t ∇ρ` and `a = ∂_t² ρ`. When `H3` is invertible, `H` is congruent, by a unit
upper-triangular matrix, to `diag (H3, s)` with the Schur complement `s = a - hᵀ H3⁻¹ h`
(`fromBlocks_congr_schur`). Sylvester's law of inertia (Mathlib's, through `Inertia.type_invariant_under_congruence`)
then gives that the numbers of positive and negative eigenvalues and the rank of `H` are those of `H3` plus those of the
scalar `s` (`inertia_schur`). In the case of three space dimensions with `H3` nondegenerate: `rank₄ = 3 + [s ≠ 0]`, and
the signature is that of `H3` plus the sign of `s` (`inertia_schur_scalar`).
The same is stated for a Hermitian `4 × 4` matrix with the time coordinate last, in terms of the inertia pair of
`SpacetimeSignatureCount` (`matrixInertia_schur`).

Nothing here is about a density: the statements are about symmetric matrices. The identification of the Schur complement
with the second time derivative of the density on a worldline of spatial critical points is `SpacetimeWorldline`.
-/
import Mathlib.LinearAlgebra.Matrix.SchurComplement
import QtaimProofs.SpacetimeSignatureCount

open Matrix QuadraticMap
open QtaimProofs

namespace QtaimProofs.SpacetimeSchur

variable {m n : Type*} [Fintype m] [DecidableEq m] [Fintype n] [DecidableEq n]

/-- The unit upper-triangular matrix `[[1, A⁻¹ B], [0, 1]]` of the congruence. -/
noncomputable def schurP (A : Matrix m m ℝ) (B : Matrix m n ℝ) : Matrix (m ⊕ n) (m ⊕ n) ℝ :=
  fromBlocks 1 (A⁻¹ * B) 0 1

/-- The Schur complement `D - Bᵀ A⁻¹ B` of the block `A` in `[[A, B], [Bᵀ, D]]`. -/
noncomputable def schurComplement (A : Matrix m m ℝ) (B : Matrix m n ℝ) (D : Matrix n n ℝ) : Matrix n n ℝ :=
  D - Bᵀ * A⁻¹ * B

theorem det_schurP (A : Matrix m m ℝ) (B : Matrix m n ℝ) : (schurP A B).det = 1 := by
  simp [schurP]

/-- **The Schur congruence.** For a symmetric invertible block `A`, `[[A, B], [Bᵀ, D]]` is congruent, by the unit
upper-triangular matrix `schurP`, to the block diagonal matrix of `A` and the Schur complement. -/
theorem fromBlocks_congr_schur (A : Matrix m m ℝ) (hA : Aᵀ = A) (hdet : IsUnit A.det) (B : Matrix m n ℝ)
    (D : Matrix n n ℝ) :
    fromBlocks A B Bᵀ D
      = (schurP A B)ᵀ * fromBlocks A 0 0 (schurComplement A B D) * schurP A B := by
  have : Invertible A := Matrix.invertibleOfIsUnitDet A hdet
  rw [fromBlocks_eq_of_invertible₁₁ A B Bᵀ D]
  have h1 : ⅟A = A⁻¹ := Matrix.invOf_eq_nonsing_inv A
  have hsymm : (A⁻¹)ᵀ = A⁻¹ := by rw [Matrix.transpose_nonsing_inv, hA]
  unfold schurP schurComplement
  rw [h1]
  simp only [fromBlocks_transpose, Matrix.transpose_one, Matrix.transpose_zero, Matrix.transpose_mul, hsymm]

/-- A real symmetric matrix has an invertible diagonalising matrix. -/
theorem exists_orthogonal_diag {H : Matrix m m ℝ} (hH : H.IsHermitian) :
    ∃ U : Matrix m m ℝ, IsUnit U.det ∧ Uᵀ * H * U = Matrix.diagonal hH.eigenvalues := by
  set U : Matrix m m ℝ := (hH.eigenvectorUnitary : Matrix m m ℝ) with hU
  have hUU : Uᵀ * U = 1 := by
    have := Unitary.coe_star_mul_self hH.eigenvectorUnitary
    rwa [Matrix.star_eq_conjTranspose, Matrix.conjTranspose_eq_transpose_of_trivial] at this
  have hdet : IsUnit U.det := by
    have := congrArg Matrix.det hUU
    rw [Matrix.det_mul, Matrix.det_one] at this
    exact IsUnit.of_mul_eq_one_right _ this
  have hD : Uᵀ * H * U = Matrix.diagonal hH.eigenvalues := by
    have := hH.conjStarAlgAut_star_eigenvectorUnitary
    rw [Unitary.conjStarAlgAut_star_apply, Matrix.star_eq_conjTranspose,
      Matrix.conjTranspose_eq_transpose_of_trivial] at this
    simpa [hU, Function.comp_def] using this
  exact ⟨U, hdet, hD⟩

/-- A block diagonal real symmetric matrix has the quadratic form of the weighted sum of squares of the eigenvalues of
its two blocks. -/
theorem equivalent_fromBlocks_diag {A : Matrix m m ℝ} {S : Matrix n n ℝ} (hA : A.IsHermitian)
    (hS : S.IsHermitian) :
    Equivalent (fromBlocks A 0 0 S).toQuadraticForm'
      (weightedSumSquares ℝ (Sum.elim hA.eigenvalues hS.eigenvalues)) := by
  obtain ⟨U, hU, hUA⟩ := exists_orthogonal_diag hA
  obtain ⟨V, hV, hVS⟩ := exists_orthogonal_diag hS
  have hP : IsUnit (fromBlocks U 0 0 V).det := by
    rw [det_fromBlocks_zero₂₁]
    exact hU.mul hV
  have hD : (fromBlocks U 0 0 V)ᵀ * fromBlocks A 0 0 S * fromBlocks U 0 0 V
      = Matrix.diagonal (Sum.elim hA.eigenvalues hS.eigenvalues) := by
    rw [fromBlocks_transpose, fromBlocks_multiply, fromBlocks_multiply]
    simp only [Matrix.transpose_zero, Matrix.zero_mul, Matrix.mul_zero, add_zero, zero_add, hUA, hVS]
    exact fromBlocks_diagonal _ _
  have := equivalent_congruence (fromBlocks A 0 0 S) (fromBlocks U 0 0 V) hP
  rwa [hD, toQuadraticForm_diagonal] at this

omit [DecidableEq m] [DecidableEq n] in
theorem ncard_pos_sum (a : m → ℝ) (b : n → ℝ) :
    {i : m ⊕ n | 0 < Sum.elim a b i}.ncard = {i | 0 < a i}.ncard + {j | 0 < b j}.ncard := by
  have e : {i : m ⊕ n | 0 < Sum.elim a b i} = Sum.inl '' {i | 0 < a i} ∪ Sum.inr '' {j | 0 < b j} := by
    ext x
    cases x <;> simp
  rw [e, Set.ncard_union_eq, Set.ncard_image_of_injective _ Sum.inl_injective,
    Set.ncard_image_of_injective _ Sum.inr_injective]
  · rw [Set.disjoint_left]
    rintro x ⟨i, _, rfl⟩ ⟨j, _, h⟩
    exact Sum.inr_ne_inl h

omit [DecidableEq m] [DecidableEq n] in
theorem ncard_neg_sum (a : m → ℝ) (b : n → ℝ) :
    {i : m ⊕ n | Sum.elim a b i < 0}.ncard = {i | a i < 0}.ncard + {j | b j < 0}.ncard := by
  have e : {i : m ⊕ n | Sum.elim a b i < 0} = Sum.inl '' {i | a i < 0} ∪ Sum.inr '' {j | b j < 0} := by
    ext x
    cases x <;> simp
  rw [e, Set.ncard_union_eq, Set.ncard_image_of_injective _ Sum.inl_injective,
    Set.ncard_image_of_injective _ Sum.inr_injective]
  · rw [Set.disjoint_left]
    rintro x ⟨i, _, rfl⟩ ⟨j, _, h⟩
    exact Sum.inr_ne_inl h

/-- **The number of positive eigenvalues of a block diagonal matrix is the sum over its blocks.** -/
theorem numPos_fromBlocks_diag {A : Matrix m m ℝ} {S : Matrix n n ℝ} (hA : A.IsHermitian) (hS : S.IsHermitian)
    (h : (fromBlocks A 0 0 S).IsHermitian) : numPos h = numPos hA + numPos hS := by
  rw [← sigPos_eq_numPos h, QuadraticForm.sigPos_of_equiv_weightedSumSquares (equivalent_fromBlocks_diag hA hS),
    ncard_pos_sum]
  rfl

/-- **The number of negative eigenvalues of a block diagonal matrix is the sum over its blocks.** -/
theorem numNeg_fromBlocks_diag {A : Matrix m m ℝ} {S : Matrix n n ℝ} (hA : A.IsHermitian) (hS : S.IsHermitian)
    (h : (fromBlocks A 0 0 S).IsHermitian) : numNeg h = numNeg hA + numNeg hS := by
  rw [← sigNeg_eq_numNeg h, QuadraticForm.sigNeg_of_equiv_weightedSumSquares (equivalent_fromBlocks_diag hA hS),
    ncard_neg_sum]
  rfl

/-- **The rank of a block diagonal symmetric matrix is the sum over its blocks.** -/
theorem rank_fromBlocks_diag {A : Matrix m m ℝ} {S : Matrix n n ℝ} (hA : A.IsHermitian) (hS : S.IsHermitian)
    (h : (fromBlocks A 0 0 S).IsHermitian) : (fromBlocks A 0 0 S).rank = A.rank + S.rank := by
  rw [rank_eq_numPos_add_numNeg h, rank_eq_numPos_add_numNeg hA, rank_eq_numPos_add_numNeg hS,
    numPos_fromBlocks_diag hA hS h, numNeg_fromBlocks_diag hA hS h]
  ring

theorem numPos_congr {H H' : Matrix m m ℝ} (e : H = H') (hH : H.IsHermitian) (hH' : H'.IsHermitian) :
    numPos hH = numPos hH' := by
  subst e
  rfl

theorem numNeg_congr {H H' : Matrix m m ℝ} (e : H = H') (hH : H.IsHermitian) (hH' : H'.IsHermitian) :
    numNeg hH = numNeg hH' := by
  subst e
  rfl

/-- **Sylvester's law for the Schur form.** If the block `A` is symmetric and invertible, the numbers of positive and
of negative eigenvalues, and the rank, of `[[A, B], [Bᵀ, D]]` are the sums of those of `A` and of the Schur complement. -/
theorem inertia_schur {A : Matrix m m ℝ} (hAsymm : Aᵀ = A) (hdet : IsUnit A.det) {B : Matrix m n ℝ}
    {D : Matrix n n ℝ} (hH : (fromBlocks A B Bᵀ D).IsHermitian) (hA : A.IsHermitian)
    (hS : (schurComplement A B D).IsHermitian) :
    numPos hH = numPos hA + numPos hS ∧ numNeg hH = numNeg hA + numNeg hS
      ∧ (fromBlocks A B Bᵀ D).rank = A.rank + (schurComplement A B D).rank := by
  set M : Matrix (m ⊕ n) (m ⊕ n) ℝ := fromBlocks A 0 0 (schurComplement A B D) with hM
  set P := schurP A B with hPdef
  have e : fromBlocks A B Bᵀ D = Pᵀ * M * P := fromBlocks_congr_schur A hAsymm hdet B D
  have hMH : M.IsHermitian := Matrix.IsHermitian.fromBlocks hA (by simp) hS
  have hP : IsUnit P.det := by rw [hPdef, det_schurP]; exact isUnit_one
  have hH' : (Pᵀ * M * P).IsHermitian := e ▸ hH
  have key := type_invariant_under_congruence hMH hP hH'
  have p1 : numPos hH = numPos hH' := numPos_congr e hH hH'
  have p2 : numNeg hH = numNeg hH' := numNeg_congr e hH hH'
  refine ⟨?_, ?_, ?_⟩
  · rw [p1, key.1, numPos_fromBlocks_diag hA hS hMH]
  · rw [p2, key.2.1, numNeg_fromBlocks_diag hA hS hMH]
  · rw [e, key.2.2, rank_fromBlocks_diag hA hS hMH]

/-! ### The scalar block: one time coordinate -/

/-- The one-by-one matrix `(s)`. -/
def scalarMatrix (s : ℝ) : Matrix (Fin 1) (Fin 1) ℝ := Matrix.of fun _ _ => s

/-- The column matrix of a vector. -/
def colMatrix (h : m → ℝ) : Matrix m (Fin 1) ℝ := Matrix.of fun i _ => h i

theorem scalarMatrix_eq_diagonal (s : ℝ) : scalarMatrix s = Matrix.diagonal fun _ => s := by
  ext i j
  have hi : i = 0 := Subsingleton.elim (α := Fin 1) i 0
  have hj : j = 0 := Subsingleton.elim (α := Fin 1) j 0
  subst hi hj
  simp [scalarMatrix]

theorem scalarMatrix_isHermitian (s : ℝ) : (scalarMatrix s).IsHermitian := by
  rw [scalarMatrix_eq_diagonal, Matrix.isHermitian_diagonal_iff]
  intro i
  simp [IsSelfAdjoint]

theorem numPos_scalar (s : ℝ) (h : (scalarMatrix s).IsHermitian) : numPos h = if 0 < s then 1 else 0 := by
  rw [← sigPos_eq_numPos h, scalarMatrix_eq_diagonal, toQuadraticForm_diagonal,
    QuadraticForm.sigPos_weightedSumSquares]
  by_cases hs : 0 < s
  · simp [hs]
  · simp [hs]

theorem numNeg_scalar (s : ℝ) (h : (scalarMatrix s).IsHermitian) : numNeg h = if s < 0 then 1 else 0 := by
  rw [← sigNeg_eq_numNeg h, scalarMatrix_eq_diagonal, toQuadraticForm_diagonal,
    QuadraticForm.sigNeg_weightedSumSquares]
  by_cases hs : s < 0
  · simp [hs]
  · simp [hs]

theorem rank_scalar (s : ℝ) : (scalarMatrix s).rank = if s = 0 then 0 else 1 := by
  rw [rank_eq_numPos_add_numNeg (scalarMatrix_isHermitian s), numPos_scalar, numNeg_scalar]
  rcases lt_trichotomy s 0 with hs | hs | hs
  · simp [hs, not_lt.2 hs.le, hs.ne]
  · simp [hs]
  · simp [hs, not_lt.2 hs.le, hs.ne']

/-- The quadratic form `hᵀ A⁻¹ h`. -/
theorem schurComplement_scalar (A : Matrix m m ℝ) (h : m → ℝ) (a : ℝ) :
    schurComplement A (colMatrix h) (scalarMatrix a) = scalarMatrix (a - h ⬝ᵥ (A⁻¹ *ᵥ h)) := by
  ext i j
  simp only [schurComplement, scalarMatrix, colMatrix, Matrix.sub_apply, Matrix.of_apply, Matrix.mul_apply,
    Matrix.transpose_apply, dotProduct, Matrix.mulVec]
  congr 1
  simp only [Finset.sum_mul, Finset.mul_sum]
  rw [Finset.sum_comm]
  exact Finset.sum_congr rfl fun k _ => Finset.sum_congr rfl fun l _ => by ring

/-- **The 3+1 form.** For a symmetric invertible spatial block `A`, a column `h` and a corner `a`, the numbers of
positive and negative eigenvalues of `[[A, h], [hᵀ, a]]` are those of `A` plus one when the Schur complement
`s = a - hᵀ A⁻¹ h` is positive, respectively negative, and the rank is that of `A` plus one when `s ≠ 0`. -/
theorem inertia_schur_scalar {A : Matrix m m ℝ} (hAsymm : Aᵀ = A) (hdet : IsUnit A.det) (h : m → ℝ) (a : ℝ)
    (hH : (fromBlocks A (colMatrix h) (colMatrix h)ᵀ (scalarMatrix a)).IsHermitian) (hA : A.IsHermitian) :
    numPos hH = numPos hA + (if 0 < a - h ⬝ᵥ (A⁻¹ *ᵥ h) then 1 else 0)
      ∧ numNeg hH = numNeg hA + (if a - h ⬝ᵥ (A⁻¹ *ᵥ h) < 0 then 1 else 0)
      ∧ (fromBlocks A (colMatrix h) (colMatrix h)ᵀ (scalarMatrix a)).rank
          = A.rank + (if a - h ⬝ᵥ (A⁻¹ *ᵥ h) = 0 then 0 else 1) := by
  have e := schurComplement_scalar A h a
  have hS : (schurComplement A (colMatrix h) (scalarMatrix a)).IsHermitian := by
    rw [e]
    exact scalarMatrix_isHermitian _
  have key := inertia_schur hAsymm hdet hH hA hS
  refine ⟨?_, ?_, ?_⟩
  · rw [key.1, numPos_congr e hS (scalarMatrix_isHermitian _), numPos_scalar]
  · rw [key.2.1, numNeg_congr e hS (scalarMatrix_isHermitian _), numNeg_scalar]
  · rw [key.2.2, e, rank_scalar]

/-! ### Reindexing -/

/-- Reindexing the coordinates of a symmetric matrix by a bijection does not change the quadratic form up to
equivalence. -/
theorem equivalent_submatrix {l : Type*} [Fintype l] [DecidableEq l] (H : Matrix m m ℝ) (e : l ≃ m) :
    Equivalent (H.submatrix e e).toQuadraticForm' H.toQuadraticForm' := by
  let f : (l → ℝ) ≃ₗ[ℝ] (m → ℝ) := LinearEquiv.funCongrLeft ℝ ℝ e.symm
  have key : (H.submatrix e e).toQuadraticForm' = H.toQuadraticForm'.comp (f : (l → ℝ) →ₗ[ℝ] (m → ℝ)) := by
    ext x
    have hf : (f : (l → ℝ) →ₗ[ℝ] (m → ℝ)) x = x ∘ e.symm := rfl
    rw [QuadraticMap.comp_apply, hf]
    simp only [Matrix.toQuadraticForm', LinearMap.BilinMap.toQuadraticMap_apply, Matrix.toLinearMap₂'_apply',
      dotProduct, Matrix.mulVec, Matrix.submatrix_apply, Function.comp_apply]
    refine (Fintype.sum_equiv e _ _ fun i => ?_)
    simp only [Equiv.symm_apply_apply]
    refine congrArg _ ?_
    exact Fintype.sum_equiv e _ _ fun j => by simp
  rw [key]
  exact ⟨(isometryEquivOfCompLinearEquiv _ f).symm⟩

theorem numPos_submatrix_equiv {l : Type*} [Fintype l] [DecidableEq l] {H : Matrix m m ℝ} (e : l ≃ m)
    (hH : H.IsHermitian) (hs : (H.submatrix e e).IsHermitian) : numPos hs = numPos hH := by
  rw [← sigPos_eq_numPos hs, ← sigPos_eq_numPos hH]
  exact (equivalent_submatrix H e).sigPos_eq

theorem numNeg_submatrix_equiv {l : Type*} [Fintype l] [DecidableEq l] {H : Matrix m m ℝ} (e : l ≃ m)
    (hH : H.IsHermitian) (hs : (H.submatrix e e).IsHermitian) : numNeg hs = numNeg hH := by
  rw [← sigNeg_eq_numNeg hs, ← sigNeg_eq_numNeg hH]
  exact (equivalent_submatrix H e).sigNeg_eq

/-! ### The Hermitian `4 × 4` matrix with the time coordinate last -/

/-- The spatial block of a `4 × 4` matrix whose last coordinate is time. -/
def spatialBlock (H : Matrix (Fin 4) (Fin 4) ℝ) : Matrix (Fin 3) (Fin 3) ℝ :=
  H.submatrix Fin.castSucc Fin.castSucc

theorem spatialBlock_isHermitian (H : Matrix (Fin 4) (Fin 4) ℝ) (hH : H.IsHermitian) :
    (spatialBlock H).IsHermitian :=
  hH.submatrix Fin.castSucc

/-- The mixed column `h`, the entries between the three space coordinates and time. -/
def timeColumn (H : Matrix (Fin 4) (Fin 4) ℝ) : Fin 3 → ℝ := fun i => H i.castSucc (Fin.last 3)

/-- The time-time entry. -/
def timeTime (H : Matrix (Fin 4) (Fin 4) ℝ) : ℝ := H (Fin.last 3) (Fin.last 3)

/-- The Schur complement of the spatial block: `a - hᵀ H3⁻¹ h`. -/
noncomputable def schurScalar (H : Matrix (Fin 4) (Fin 4) ℝ) : ℝ :=
  timeTime H - timeColumn H ⬝ᵥ ((spatialBlock H)⁻¹ *ᵥ timeColumn H)

/-- A Hermitian `4 × 4` matrix, with the coordinates regrouped as three space coordinates and one time coordinate, is the
block matrix of its spatial block, time column and time-time entry. -/
theorem submatrix_eq_fromBlocks (H : Matrix (Fin 4) (Fin 4) ℝ) (hH : H.IsHermitian) :
    H.submatrix finSumFinEquiv finSumFinEquiv
      = fromBlocks (spatialBlock H) (colMatrix (timeColumn H)) (colMatrix (timeColumn H))ᵀ
          (scalarMatrix (timeTime H)) := by
  have hsym : ∀ i j : Fin 4, H i j = H j i := fun i j => by
    have := hH.apply j i
    simpa using this
  have hl : ∀ i : Fin 3, (finSumFinEquiv (Sum.inl i : Fin 3 ⊕ Fin 1) : Fin 4) = i.castSucc := fun i => by
    rw [finSumFinEquiv_apply_left]
    rfl
  have hr : (finSumFinEquiv (Sum.inr (0 : Fin 1) : Fin 3 ⊕ Fin 1) : Fin 4) = Fin.last 3 := rfl
  ext i j
  rcases i with i | i <;> rcases j with j | j
  · simp only [Matrix.submatrix_apply, hl, spatialBlock, fromBlocks_apply₁₁]
  · have hj : j = 0 := Subsingleton.elim (α := Fin 1) j 0
    subst hj
    simp only [Matrix.submatrix_apply, hl, hr, timeColumn, colMatrix, fromBlocks_apply₁₂, Matrix.of_apply]
  · have hi : i = 0 := Subsingleton.elim (α := Fin 1) i 0
    subst hi
    simp only [Matrix.submatrix_apply, hl, hr, timeColumn, colMatrix, fromBlocks_apply₂₁, Matrix.transpose_apply,
      Matrix.of_apply]
    exact hsym _ _
  · have hi : i = 0 := Subsingleton.elim (α := Fin 1) i 0
    have hj : j = 0 := Subsingleton.elim (α := Fin 1) j 0
    subst hi hj
    simp only [Matrix.submatrix_apply, hr, timeTime, scalarMatrix, fromBlocks_apply₂₂, Matrix.of_apply]

/-- **The Schur form of a four-dimensional Hessian with the time coordinate last** (loose end G1). If the spatial block of
a Hermitian `4 × 4` matrix is invertible, the rank is three plus one when the Schur complement is not zero, and the
rank and signed signature in the sense of `SpacetimeSignatureCount.matrixInertia` are those of the spatial block plus
the sign of the Schur complement. -/
theorem matrixInertia_schur (H : Matrix (Fin 4) (Fin 4) ℝ) (hH : H.IsHermitian)
    (hdet : IsUnit (spatialBlock H).det) :
    H.rank = 3 + (if schurScalar H = 0 then 0 else 1)
      ∧ SpacetimeSignature.rankSignature (SpacetimeSignature.matrixInertia H hH)
        = (3 + (if schurScalar H = 0 then 0 else 1),
            ((numPos (spatialBlock_isHermitian H hH) : ℤ) - numNeg (spatialBlock_isHermitian H hH))
              + ((if 0 < schurScalar H then 1 else 0 : ℕ) - (if schurScalar H < 0 then 1 else 0 : ℕ))) := by
  set e : Fin 3 ⊕ Fin 1 ≃ Fin 4 := finSumFinEquiv with he
  have hA : (spatialBlock H).IsHermitian := spatialBlock_isHermitian H hH
  have hAsymm : (spatialBlock H)ᵀ = spatialBlock H := by
    have := hA
    unfold Matrix.IsHermitian at this
    rwa [Matrix.conjTranspose_eq_transpose_of_trivial] at this
  have hs : (H.submatrix e e).IsHermitian := hH.submatrix e
  have eq := submatrix_eq_fromBlocks H hH
  have hHb : (fromBlocks (spatialBlock H) (colMatrix (timeColumn H)) (colMatrix (timeColumn H))ᵀ
      (scalarMatrix (timeTime H))).IsHermitian := eq ▸ hs
  have key := inertia_schur_scalar hAsymm hdet (timeColumn H) (timeTime H) hHb hA
  have hrank : H.rank = (H.submatrix e e).rank := (Matrix.rank_submatrix H e e).symm
  have p1 : numPos hs = numPos hH := numPos_submatrix_equiv e hH hs
  have n1 : numNeg hs = numNeg hH := numNeg_submatrix_equiv e hH hs
  have p2 : numPos hs = numPos hHb := numPos_congr eq hs hHb
  have n2 : numNeg hs = numNeg hHb := numNeg_congr eq hs hHb
  have hrk : H.rank = (spatialBlock H).rank + (if schurScalar H = 0 then 0 else 1) := by
    rw [hrank, eq, key.2.2]
    rfl
  have hArank : (spatialBlock H).rank = 3 := by
    rw [Matrix.rank_of_isUnit _ ((Matrix.isUnit_iff_isUnit_det _).2 hdet)]
    simp
  refine ⟨by rw [hrk, hArank], ?_⟩
  rw [SpacetimeSignature.matrixInertia_rankSignature, hrk, hArank]
  refine Prod.ext rfl ?_
  have a1 : numPos hH = numPos hA + (if 0 < schurScalar H then 1 else 0) := by
    rw [← p1, p2]
    exact key.1
  have a2 : numNeg hH = numNeg hA + (if schurScalar H < 0 then 1 else 0) := by
    rw [← n1, n2]
    exact key.2.1
  simp only [a1, a2]
  push_cast
  ring

end QtaimProofs.SpacetimeSchur
