/-
Closure of a box is equivalent to zero normal flux on its faces, and the Laplacian form never closes (loose ends L4 and L5
of the register for `Gamma_MC^rel`).

A box is the simplest regular patch: its faces are flat and carry a normal. For the gradient representative
`G_s = (1/2 m_s) Σ_k |π_k ψ_s|²` (componentwise), each species normalised to its number density, and one common real function
`ε` rescaling the amplitudes of all species, the boundary term of the first variation of the total regional action on a box is
`(1/(2 m_e))` times the face flux of `ε ∇Γ` (`totalKineticVariation_split`), with `Γ = Σ_s (m_e/m_s) ρ_s`.

* `face_eq_zero_of_integral_smooth` (the fundamental lemma on a face). A continuous function on a closed box in `ℝ^m` with
  non-empty interior whose product integrates to zero against every smooth function compactly supported in the open box vanishes on the
  closed box.
* `boxFlux_eps_eq_zero_iff`. For any continuous vector field `V` and a box with `a < b`, the face flux of `ε V` is zero for every
  `C¹` function `ε` exactly when the normal component of `V` is zero at every point of every face (`⇒` by the fundamental
  lemma applied to `ε(z) = χ(z_i) φ(z')` with `φ` smooth and supported inside the open face, `χ` affine; `⇐` is
  `OpenAtom.boxFlux_eq_zero_of_faces`).
* `totalKineticVariation_closed_iff` (**multispecies closure for the gradient representative**). The boundary term of the total
  first variation vanishes for every common `C¹` rescaling `ε` exactly when `∇Γ·n = 0` on the faces of the box, equivalently
  `Σ_s (1/m_s) ∂_n ρ_s = 0` at every face point (`zeroFluxOnFaces_gamma_iff`). This is the converse that `GammaMCRelSpecies`
  left open (`totalKineticVariation_closed` is the other direction).
* `laplacian_form_not_closed` (**strict closure of the Laplacian form is impossible for `ρ > 0`**). The boundary term of the Laplacian
  form is `-(1/2) ρ ∂_n ε` (`integral_laplacianVariation`); for a continuous positive density and a box there is a function `ε`,
  `ε(z) = (z_0 - a_0)²`, for which the face flux of `ρ ∇ε` is `2 (b_0 - a_0) ∫ ρ` over the face `z_0 = b_0`, which is positive.

Not shown: curved boundaries (only boxes, whose faces are the regular patches here); the same statement for surfaces that are the
images of boxes; boxes with `a_i = b_i` for some `i`; the statement for the form `|σ·π ψ|²`, whose boundary field is `∇ρ + 2 W`
(`boxFlux_eps_eq_zero_iff` applies to it with `V = ∇ρ + 2 W`).
-/
import QtaimProofs.GammaMCRelKinetic
import Mathlib.Analysis.Distribution.AEEqOfIntegralContDiff

open MeasureTheory Set
open scoped ContDiff
open QtaimProofs.Core

namespace QtaimProofs.GammaMCRel

/-- **The fundamental lemma on a closed box.** -/
theorem face_eq_zero_of_integral_smooth {m : ℕ} {F : (Fin m → ℝ) → ℝ} (hF : Continuous F) {a' b' : Fin m → ℝ}
    (hab : ∀ k, a' k < b' k)
    (h : ∀ φ : (Fin m → ℝ) → ℝ, ContDiff ℝ ∞ φ → HasCompactSupport φ →
        tsupport φ ⊆ Set.pi Set.univ (fun k => Ioo (a' k) (b' k)) → ∫ y, φ y * F y = 0) :
    ∀ y ∈ Icc a' b', F y = 0 := by
  set U : Set (Fin m → ℝ) := Set.pi Set.univ (fun k => Ioo (a' k) (b' k)) with hU
  have hUo : IsOpen U := isOpen_set_pi Set.finite_univ (fun k _ => isOpen_Ioo)
  have hae := hUo.ae_eq_zero_of_integral_contDiff_smul_eq_zero (μ := volume)
    (hF.locallyIntegrable.locallyIntegrableOn U)
    (fun g hg hc hs => by simpa [smul_eq_mul] using h g hg hc hs)
  have hU0 : ∀ y ∈ U, F y = 0 := by
    have h1 : F =ᵐ[volume.restrict U] fun _ => (0 : ℝ) := by
      rw [Filter.EventuallyEq, ae_restrict_iff' hUo.measurableSet]
      exact hae
    exact fun y hy => Measure.eqOn_open_of_ae_eq h1 hUo hF.continuousOn continuousOn_const hy
  have hcl : closure U = Icc a' b' := by
    rw [hU, closure_pi_set]
    simp only [closure_Ioo (hab _).ne]
    exact Set.pi_univ_Icc a' b'
  have hclosed : IsClosed {y | F y = 0} := isClosed_eq hF continuous_const
  intro y hy
  rw [← hcl] at hy
  exact (closure_minimal (fun z hz => hU0 z hz) hclosed) hy

section Box

variable {n : ℕ}

/-- **The face flux of a product `χ(z_i) φ(z')` times a field.** For `φ` supported inside the open box of the face
`i`, only the faces `z_i = a_i` and `z_i = b_i` carry flux, and they carry `χ(a_i)` and `χ(b_i)` times the integral of
`φ V_i` over the face. -/
theorem boxFlux_profile (V : Fin (n + 1) → Pt n → ℝ) (a b : Pt n) (i : Fin (n + 1)) (χ : ℝ → ℝ)
    (φ : (Fin n → ℝ) → ℝ)
    (hφ : tsupport φ ⊆ Set.pi Set.univ (fun k => Ioo ((a ∘ i.succAbove) k) ((b ∘ i.succAbove) k))) :
    Open.boxFlux a b (fun k z => (χ (z i) * φ (fun l => z (i.succAbove l))) * V k z)
      = χ (b i) * (∫ y in Icc (a ∘ i.succAbove) (b ∘ i.succAbove), φ y * V i (i.insertNth (b i) y))
        - χ (a i) * (∫ y in Icc (a ∘ i.succAbove) (b ∘ i.succAbove), φ y * V i (i.insertNth (a i) y)) := by
  have hz : ∀ z : Fin n → ℝ, (∃ k, z k ∉ Ioo (a (i.succAbove k)) (b (i.succAbove k))) → φ z = 0 := by
    rintro z ⟨k, hk⟩
    have : z ∉ tsupport φ := fun hmem => hk (hφ hmem k (Set.mem_univ k))
    exact image_eq_zero_of_notMem_tsupport this
  unfold Open.boxFlux
  rw [Finset.sum_eq_single i]
  · have eb : ∀ y : Fin n → ℝ,
        (χ ((i.insertNth (b i) y : Pt n) i) * φ (fun l => (i.insertNth (b i) y : Pt n) (i.succAbove l)))
          * V i (i.insertNth (b i) y) = χ (b i) * (φ y * V i (i.insertNth (b i) y)) := by
      intro y
      simp only [Fin.insertNth_apply_same, Fin.insertNth_apply_succAbove]
      ring
    have ea : ∀ y : Fin n → ℝ,
        (χ ((i.insertNth (a i) y : Pt n) i) * φ (fun l => (i.insertNth (a i) y : Pt n) (i.succAbove l)))
          * V i (i.insertNth (a i) y) = χ (a i) * (φ y * V i (i.insertNth (a i) y)) := by
      intro y
      simp only [Fin.insertNth_apply_same, Fin.insertNth_apply_succAbove]
      ring
    simp only [eb, ea, integral_const_mul]
  · intro j _ hj
    obtain ⟨k, hk⟩ := Fin.exists_succAbove_eq hj
    subst hk
    have hb : ∀ y : Fin n → ℝ, φ (fun l => ((i.succAbove k).insertNth (b (i.succAbove k)) y : Pt n) (i.succAbove l)) = 0 := by
      intro y
      refine hz _ ⟨k, ?_⟩
      simp only [Fin.insertNth_apply_same]
      exact fun h => lt_irrefl _ h.2
    have ha : ∀ y : Fin n → ℝ, φ (fun l => ((i.succAbove k).insertNth (a (i.succAbove k)) y : Pt n) (i.succAbove l)) = 0 := by
      intro y
      refine hz _ ⟨k, ?_⟩
      simp only [Fin.insertNth_apply_same]
      exact fun h => lt_irrefl _ h.1
    rw [setIntegral_eq_zero_of_forall_eq_zero (fun y _ => by simp only [hb y, mul_zero, zero_mul]),
      setIntegral_eq_zero_of_forall_eq_zero (fun y _ => by simp only [ha y, mul_zero, zero_mul]), sub_zero]
  · intro h
    exact absurd (Finset.mem_univ i) h

/-- **Closure of a box is zero normal flux on its faces.** For a continuous vector field `V` and a box with `a < b`, the face
flux of `ε V` vanishes for every `C¹` function `ε` exactly when the normal component of `V` is zero at every point of every
face. -/
theorem boxFlux_eps_eq_zero_iff (V : Fin (n + 1) → Pt n → ℝ) (hV : ∀ k, Continuous (V k)) (a b : Pt n)
    (hab : ∀ i, a i < b i) :
    (∀ ε : Pt n → ℝ, ContDiff ℝ 1 ε → Open.boxFlux a b (fun k y => ε y * V k y) = 0) ↔
      ∀ i : Fin (n + 1), ∀ y ∈ Icc (a ∘ i.succAbove) (b ∘ i.succAbove),
        V i (i.insertNth (a i) y) = 0 ∧ V i (i.insertNth (b i) y) = 0 := by
  constructor
  · intro H i
    have hFb : Continuous (fun y : Fin n → ℝ => V i (i.insertNth (b i) y)) :=
      (hV i).comp (Continuous.finInsertNth i continuous_const continuous_id)
    have hFa : Continuous (fun y : Fin n → ℝ => V i (i.insertNth (a i) y)) :=
      (hV i).comp (Continuous.finInsertNth i continuous_const continuous_id)
    have hba : 0 < b i - a i := sub_pos.2 (hab i)
    have key : ∀ (χ : ℝ → ℝ), ContDiff ℝ 1 χ → ∀ φ : (Fin n → ℝ) → ℝ, ContDiff ℝ ∞ φ → 
        tsupport φ ⊆ Set.pi Set.univ (fun k => Ioo ((a ∘ i.succAbove) k) ((b ∘ i.succAbove) k)) →
        χ (b i) * (∫ y in Icc (a ∘ i.succAbove) (b ∘ i.succAbove), φ y * V i (i.insertNth (b i) y))
          - χ (a i) * (∫ y in Icc (a ∘ i.succAbove) (b ∘ i.succAbove), φ y * V i (i.insertNth (a i) y)) = 0 := by
      intro χ hχ φ hφ hs
      have hε : ContDiff ℝ 1 (fun z : Pt n => χ (z i) * φ (fun l => z (i.succAbove l))) := by
        refine (hχ.comp (contDiff_coord i)).mul ?_
        exact (hφ.of_le (by exact_mod_cast le_top)).comp (contDiff_pi.2 fun l => contDiff_coord (i.succAbove l))
      rw [← boxFlux_profile V a b i χ φ hs]
      exact H _ hε
    have toWhole : ∀ (φ : (Fin n → ℝ) → ℝ) (F : (Fin n → ℝ) → ℝ),
        tsupport φ ⊆ Set.pi Set.univ (fun k => Ioo ((a ∘ i.succAbove) k) ((b ∘ i.succAbove) k)) →
        ∫ y in Icc (a ∘ i.succAbove) (b ∘ i.succAbove), φ y * F y = ∫ y, φ y * F y := by
      intro φ F hs
      refine setIntegral_eq_integral_of_forall_compl_eq_zero fun y hy => ?_
      have : y ∉ tsupport φ := fun hmem => hy ⟨fun k => (hs hmem k (Set.mem_univ k)).1.le,
        fun k => (hs hmem k (Set.mem_univ k)).2.le⟩
      rw [image_eq_zero_of_notMem_tsupport this, zero_mul]
    have upper : ∀ y ∈ Icc (a ∘ i.succAbove) (b ∘ i.succAbove), V i (i.insertNth (b i) y) = 0 := by
      refine face_eq_zero_of_integral_smooth hFb (fun k => hab (i.succAbove k)) ?_
      intro φ hφ hc hs
      have h1 := key (fun s => (s - a i) / (b i - a i)) ((contDiff_id.sub contDiff_const).div_const _) φ hφ hs
      simp only [sub_self, zero_div, zero_mul, sub_zero, div_self hba.ne', one_mul] at h1
      rw [← toWhole φ _ hs]
      exact h1
    have lower : ∀ y ∈ Icc (a ∘ i.succAbove) (b ∘ i.succAbove), V i (i.insertNth (a i) y) = 0 := by
      refine face_eq_zero_of_integral_smooth hFa (fun k => hab (i.succAbove k)) ?_
      intro φ hφ hc hs
      have h1 := key (fun s => (b i - s) / (b i - a i)) ((contDiff_const.sub contDiff_id).div_const _) φ hφ hs
      beta_reduce at h1
      have e1 : (b i - b i) / (b i - a i) = 0 := by rw [sub_self, zero_div]
      have e2 : (b i - a i) / (b i - a i) = 1 := div_self hba.ne'
      rw [e1, e2] at h1
      rw [← toWhole φ _ hs]
      linarith
    exact fun y hy => ⟨lower y hy, upper y hy⟩
  · intro h ε _
    exact OpenAtom.boxFlux_eq_zero_of_faces _ a b fun i y hy => by
      obtain ⟨h1, h2⟩ := h i y hy
      exact ⟨by simp only [h1, mul_zero], by simp only [h2, mul_zero]⟩

end Box

section Closure

variable {n : ℕ} {ι : Type*} [Fintype ι] {S : Type*} [Fintype S]

/-- **Multispecies closure for the gradient representative, on a box.** For species with orbitals `ψ t a`, masses `m t`,
vector potentials `A t`, each normalised to its number density `ρ_t = Σ n |ψ|²`, and one common `C¹` real function `ε`
rescaling every amplitude, the boundary term of the first variation of the total gradient-form kinetic action of a box is
`(1/(2 m_e))` times the face flux of `ε ∇Γ` (`totalKineticVariation_split`); it vanishes for every `ε` exactly when
`∇Γ·n = 0` on every face of the box, `Γ = Σ_t (m_e/m t) ρ_t`. The two sides read: the first variation equals its bulk term, for
every `ε`; and the normal derivative of `Γ` is zero at every face point. -/
theorem totalKineticVariation_closed_iff (c : ℝ) (A : S → Fin (n + 1) → Pt n → ℝ) (occ : S → ι → ℝ)
    (ψ : S → ι → Pt n → ℂ) (me : ℝ) (m : S → ℝ) (hme : me ≠ 0)
    (hA : ∀ t k, Continuous (A t k)) (hψ : ∀ t a, ContDiff ℝ 2 (ψ t a)) (a b : Pt n) (hab : ∀ i, a i < b i) :
    (∀ ε : Pt n → ℝ, ContDiff ℝ 1 ε →
        ∑ t, (1 / m t) * (∫ x in Icc a b, gradVariation c (A t) (occ t) (ψ t) ε x)
          = (∑ t, (1 / m t) * (∫ x in Icc a b, 2 * ε x * ckineticG c (A t) (occ t) (ψ t) x))
            - (1 / (2 * me)) * (∫ x in Icc a b, ε x * lap (gammaField me m fun t => cdensity (occ t) (ψ t)) x))
      ↔ ZeroFluxOnFaces (gammaField me m fun t => cdensity (occ t) (ψ t)) a b := by
  set ρ : S → Pt n → ℝ := fun t => cdensity (occ t) (ψ t) with hρdef
  have hρ : ∀ t, ContDiff ℝ 2 (ρ t) := fun t => contDiff_cdensity (occ t) (ψ t) (hψ t)
  have hΓ : ContDiff ℝ 2 (gammaField me m ρ) := contDiff_gammaField me m ρ hρ
  have hV : ∀ k, Continuous (fun y => pd k (gammaField me m ρ) y) := fun k => (contDiff_partialD hΓ k).continuous
  have e : ∀ ε : Pt n → ℝ, ContDiff ℝ 1 ε →
      ((∑ t, (1 / m t) * (∫ x in Icc a b, gradVariation c (A t) (occ t) (ψ t) ε x)
          = (∑ t, (1 / m t) * (∫ x in Icc a b, 2 * ε x * ckineticG c (A t) (occ t) (ψ t) x))
            - (1 / (2 * me)) * (∫ x in Icc a b, ε x * lap (gammaField me m ρ) x))
        ↔ Open.boxFlux a b (fun k y => ε y * pd k (gammaField me m ρ) y) = 0) := by
    intro ε hε
    rw [totalKineticVariation_split c A occ ψ me m hme hA hψ ε hε a b (fun i => (hab i).le)]
    have h2 : (1 / (2 * me)) ≠ 0 := by
      have : (2 * me) ≠ 0 := mul_ne_zero two_ne_zero hme
      exact one_div_ne_zero this
    constructor
    · intro h
      have h' : (1 / (2 * me)) * Open.boxFlux a b (fun k y => ε y * pd k (gammaField me m ρ) y) = 0 := by linarith
      exact (mul_eq_zero.1 h').resolve_left h2
    · intro h
      rw [h, mul_zero, add_zero]
  exact (forall_congr' fun ε => imp_congr_right fun hε => e ε hε).trans
    (boxFlux_eps_eq_zero_iff (fun k y => pd k (gammaField me m ρ) y) hV a b hab)

/-- The same, in terms of the species: the first variation equals its bulk term for every common `C¹` rescaling exactly when
`Σ_t (1/m t) ∂_n ρ_t = 0` at every face point of the box. -/
theorem totalKineticVariation_closed_iff_species (c : ℝ) (A : S → Fin (n + 1) → Pt n → ℝ) (occ : S → ι → ℝ)
    (ψ : S → ι → Pt n → ℂ) (me : ℝ) (m : S → ℝ) (hme : me ≠ 0)
    (hA : ∀ t k, Continuous (A t k)) (hψ : ∀ t a, ContDiff ℝ 2 (ψ t a)) (a b : Pt n) (hab : ∀ i, a i < b i) :
    (∀ ε : Pt n → ℝ, ContDiff ℝ 1 ε →
        ∑ t, (1 / m t) * (∫ x in Icc a b, gradVariation c (A t) (occ t) (ψ t) ε x)
          = (∑ t, (1 / m t) * (∫ x in Icc a b, 2 * ε x * ckineticG c (A t) (occ t) (ψ t) x))
            - (1 / (2 * me)) * (∫ x in Icc a b, ε x * lap (gammaField me m fun t => cdensity (occ t) (ψ t)) x))
      ↔ ∀ i : Fin (n + 1), ∀ y ∈ Icc (a ∘ i.succAbove) (b ∘ i.succAbove),
          ∑ t, (1 / m t) * partialD i (cdensity (occ t) (ψ t)) (i.insertNth (a i) y) = 0
          ∧ ∑ t, (1 / m t) * partialD i (cdensity (occ t) (ψ t)) (i.insertNth (b i) y) = 0 :=
  (totalKineticVariation_closed_iff c A occ ψ me m hme hA hψ a b hab).trans
    (zeroFluxOnFaces_gamma_iff me m hme (fun t => cdensity (occ t) (ψ t))
      (fun t => (contDiff_cdensity (occ t) (ψ t) (hψ t)).of_le (by norm_num)) a b)

/-- A continuous positive function has a positive integral over a box with `a < b`. -/
theorem setIntegral_Icc_pos {m : ℕ} {g : (Fin m → ℝ) → ℝ} (hg : Continuous g) (hpos : ∀ y, 0 < g y)
    {a' b' : Fin m → ℝ} (hab : ∀ k, a' k < b' k) : 0 < ∫ y in Icc a' b', g y := by
  rw [setIntegral_pos_iff_support_of_nonneg_ae (Filter.Eventually.of_forall fun y => (hpos y).le)
    hg.integrableOn_Icc]
  have hs : Function.support g = Set.univ := by
    ext y
    simp [(hpos y).ne']
  rw [hs, Set.univ_inter]
  have hU : IsOpen (Set.pi Set.univ fun k => Ioo (a' k) (b' k)) :=
    isOpen_set_pi Set.finite_univ (fun k _ => isOpen_Ioo)
  have hne : (Set.pi Set.univ fun k => Ioo (a' k) (b' k)).Nonempty :=
    ⟨fun k => (a' k + b' k) / 2, fun k _ => ⟨by linarith [hab k], by linarith [hab k]⟩⟩
  have hsub : (Set.pi Set.univ fun k => Ioo (a' k) (b' k)) ⊆ Icc a' b' := fun y hy =>
    ⟨fun k => (hy k (Set.mem_univ k)).1.le, fun k => (hy k (Set.mem_univ k)).2.le⟩
  exact lt_of_lt_of_le (hU.measure_pos volume hne) (measure_mono hsub)

/-- **Strict closure of the Laplacian form is impossible for `ρ > 0`.** The boundary term of the Laplacian form under the common
rescaling `ε` is `-(1/2) ρ ∂_n ε` (`integral_laplacianVariation`): for a continuous positive density `ρ` and a box with `a < b`
the face flux of `ρ ∇ε` is not zero for every twice continuously differentiable `ε`; the function `ε(z) = (z_0 - a_0)²`
gives `2 (b_0 - a_0)` times the integral of `ρ` over the face `z_0 = b_0`, which is positive. -/
theorem laplacian_form_not_closed (ρ : Pt n → ℝ) (hρ : Continuous ρ) (hpos : ∀ x, 0 < ρ x) (a b : Pt n)
    (hab : ∀ i, a i < b i) :
    ¬ ∀ ε : Pt n → ℝ, ContDiff ℝ 2 ε → Open.boxFlux a b (fun k y => ρ y * pd k ε y) = 0 := by
  intro H
  set ε : Pt n → ℝ := fun z => (z 0 - a 0) ^ 2 with hε
  have hεd : ContDiff ℝ 2 ε := ((contDiff_coord 0).sub contDiff_const).pow 2
  have h0 := H ε hεd
  have hpd : ∀ (k : Fin (n + 1)) (y : Pt n), pd k ε y = if k = 0 then 2 * (y 0 - a 0) else 0 := by
    intro k y
    have h := ((hasFDerivAt_apply (𝕜 := ℝ) (0 : Fin (n + 1)) y).sub_const (a 0)).pow 2
    unfold pd
    have h2 : fderiv ℝ ε y = ((2 * (y 0 - a 0)) • (ContinuousLinearMap.proj (R := ℝ) (φ := fun _ : Fin (n + 1) => ℝ) 0)) := by
      have := h.fderiv
      simpa [hε] using this
    rw [h2]
    by_cases hk : k = 0
    · subst hk
      simp
    · simp [hk]
  unfold Open.boxFlux at h0
  rw [Finset.sum_eq_single (0 : Fin (n + 1))] at h0
  · have hb : ∀ y : Fin n → ℝ, ρ ((0 : Fin (n + 1)).insertNth (b 0) y)
        * pd 0 ε ((0 : Fin (n + 1)).insertNth (b 0) y)
        = (2 * (b 0 - a 0)) * ρ ((0 : Fin (n + 1)).insertNth (b 0) y) := by
      intro y
      rw [hpd]
      simp only [ite_true, Fin.insertNth_apply_same]
      ring
    have ha : ∀ y : Fin n → ℝ, ρ ((0 : Fin (n + 1)).insertNth (a 0) y)
        * pd 0 ε ((0 : Fin (n + 1)).insertNth (a 0) y) = 0 := by
      intro y
      rw [hpd]
      simp
    simp only [hb, ha, integral_const_mul, integral_zero, sub_zero] at h0
    have hint : 0 < ∫ y in Icc (a ∘ (0 : Fin (n + 1)).succAbove) (b ∘ (0 : Fin (n + 1)).succAbove),
        ρ ((0 : Fin (n + 1)).insertNth (b 0) y) :=
      setIntegral_Icc_pos (hρ.comp (Continuous.finInsertNth 0 continuous_const continuous_id))
        (fun y => hpos _) (fun k => hab _)
    have h2 : 0 < 2 * (b 0 - a 0) := by linarith [hab 0]
    exact absurd h0 (mul_pos h2 hint).ne'
  · intro j _ hj
    have hz : ∀ y : Fin n → ℝ, ∀ c : ℝ, ρ (j.insertNth c y) * pd j ε (j.insertNth c y) = 0 := by
      intro y c
      rw [hpd]
      simp [hj]
    rw [setIntegral_eq_zero_of_forall_eq_zero (fun y _ => hz y _),
      setIntegral_eq_zero_of_forall_eq_zero (fun y _ => hz y _), sub_zero]
  · intro h
    exact absurd (Finset.mem_univ _) h

end Closure

end QtaimProofs.GammaMCRel
