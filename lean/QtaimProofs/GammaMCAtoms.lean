/-
Copyright (C) 2026 Eric C. Brown.

The atoms of the multicomponent density `Γ = Σ_t (m_e/m_t) ρ_t`, held to the marks that the electron density meets.

`GammaMCRelClosure.lean` and `GammaMCRelKinetic.lean` work on boxes. Here the region is an atomic basin of `Γ`, of any shape.

* `gamma_partition`: the basins of the peaks of `Γ` are disjoint and cover almost all of space (mark M4).
* `gamma_basin_closed`: a common real rescaling of all species leaves no boundary term on a basin of `Γ` (mark M1, gradient
  form, inverse-mass weights, the coordinates in which the kinetic energy is `Σ p²/2m`).
* `gamma_basin_kinetic`: summed over the species, the two forms of the kinetic energy agree on a basin of `Γ` (mark M2).
* `gamma_basin_virial`: summed over the species, the virial balance of a basin of `Γ` has no term from the density gradient
  (mark M2).

Not here: the energies of one species alone (`species_kinetic_counterexample` shows that they depend on the form); the terms that
appear when the centre of mass is removed; point nuclei; that a given state meets the hypotheses.
-/
import QtaimProofs.ActionBasin
import QtaimProofs.GammaMCRelKinetic
import QtaimProofs.BasinsPartition
import QtaimProofs.OpenAtomCoreVirial

open MeasureTheory Filter Set Complex
open QtaimProofs QtaimProofs.Core QtaimProofs.GammaMCRel QtaimProofs.Basins QtaimProofs.BasinInt QtaimProofs.ActionBasin
open scoped Topology

namespace QtaimProofs.GammaMCAtoms

variable {n : ℕ} {S : Type*} [Fintype S] {ι : Type*} [Fintype ι]

/-- `Γ` is positive wherever one species density is, when no density is negative and all masses are positive. -/
theorem gammaField_pos {X : Type*} (me : ℝ) (m : S → ℝ) (ρ : S → X → ℝ) (hme : 0 < me) (hm : ∀ t, 0 < m t)
    (hρ : ∀ t x, 0 ≤ ρ t x) {t : S} {x : X} (hx : 0 < ρ t x) : 0 < gammaField me m ρ x :=
  lt_of_lt_of_le (mul_pos (div_pos hme (hm t)) hx)
    (Finset.single_le_sum (f := fun u => (me / m u) * ρ u x)
      (fun u _ => mul_nonneg (div_nonneg hme.le (hm u).le) (hρ u x)) (Finset.mem_univ t))

/-- `Γ` vanishes far away when every species density does. -/
theorem tendsto_gammaField (me : ℝ) (m : S → ℝ) (ρ : S → Pt n → ℝ)
    (dec : ∀ t, Tendsto (ρ t) (cocompact (Pt n)) (𝓝 0)) : Tendsto (gammaField me m ρ) (cocompact (Pt n)) (𝓝 0) := by
  have h := tendsto_finsetSum (Finset.univ : Finset S) fun t _ => (dec t).const_mul (me / m t)
  simp only [mul_zero, Finset.sum_const_zero] at h
  exact h

/-- **The atoms of `Γ` partition space.** The hypotheses are those of the theorem for one density: smooth species densities that
are not negative and vanish far away, one of them positive almost everywhere, and countably many critical points. -/
theorem gamma_partition {I : Type*} (me : ℝ) (m : S → ℝ) (ρ : S → Pt n → ℝ) (hme : 0 < me) (hm : ∀ t, 0 < m t)
    (smooth : ∀ t, ContDiff ℝ 2 (ρ t)) (nonneg : ∀ t x, 0 ≤ ρ t x) (t₀ : S) (pos : ∀ᵐ x : Pt n, 0 < ρ t₀ x)
    (dec : ∀ t, Tendsto (ρ t) (cocompact (Pt n)) (𝓝 0)) (count : (criticalSet (gammaField me m ρ)).Countable)
    {a : I → Pt n} (ha : Function.Injective a) (all : peaks (gammaField me m ρ) ⊆ range a) :
    BasinPartition (gradient (gammaField me m ρ)) a :=
  basinPartition_of_peaks (contDiff_gammaField me m ρ smooth)
    (pos.mono fun _ hx => gammaField_pos me m ρ hme hm nonneg hx) (tendsto_gammaField me m ρ dec) count ha all

/-- The gradient of `Γ` is the weighted sum of the gradients. -/
theorem gradient_gammaField (me : ℝ) (m : S → ℝ) (ρ : S → Pt n → ℝ) (hρ : ∀ t, ContDiff ℝ 2 (ρ t)) :
    gradient (gammaField me m ρ) = fun x => ∑ t, (me / m t) • gradient (ρ t) x := by
  funext x k
  rw [Finset.sum_apply]
  exact pd_gammaField me m ρ x (fun t => (hρ t).differentiable (by norm_num) x) k

/-- **Every atom of `Γ` is closed.** One real function rescales the amplitudes of all species. The boundary term of the total
kinetic action in the gradient form, `Σ_t (1/2m_t) ∫ div (ε ∇ρ_t)`, is zero on every basin of `Γ`, for every such function. -/
theorem gamma_basin_closed (me : ℝ) (m : S → ℝ) (hme : me ≠ 0) (ρ : S → Pt n → ℝ) (hρ : ∀ t, ContDiff ℝ 2 (ρ t))
    (tame : Tame (gradient (gammaField me m ρ))) (a : Pt n) (ε : Pt n → ℝ) (hε : ContDiff ℝ 1 ε) (cs : HasCompactSupport ε) :
    ∑ t, (1 / (2 * m t)) * ∫ x in basin (gradient (gammaField me m ρ)) a, BasinInt.divg (fun y => ε y • gradient (ρ t) y) x
      = 0 := by
  have c1 : ∀ t, ContDiff ℝ 1 (fun y => ε y • gradient (ρ t) y) := fun t => hε.smul (contDiff_gradient (hρ t))
  have i1 : ∀ t, Integrable (BasinInt.divg fun y => ε y • gradient (ρ t) y) := fun t =>
    integrable_divg (c1 t) cs.smul_right
  have point : ∀ x, BasinInt.divg (fun y => ε y • gradient (gammaField me m ρ) y) x
      = ∑ t, (me / m t) * BasinInt.divg (fun y => ε y • gradient (ρ t) y) x := by
    intro x
    have e : (fun y => ε y • gradient (gammaField me m ρ) y) = fun y => ∑ t, (me / m t) • (ε y • gradient (ρ t) y) := by
      funext y
      rw [gradient_gammaField me m ρ hρ, Finset.smul_sum]
      exact Finset.sum_congr rfl fun t _ => smul_comm _ _ _
    have d : HasFDerivAt (fun y => ∑ t, (me / m t) • (ε y • gradient (ρ t) y))
        (∑ t, (me / m t) • fderiv ℝ (fun y => ε y • gradient (ρ t) y) x) x :=
      HasFDerivAt.fun_sum fun t _ => (((c1 t).differentiable one_ne_zero x).hasFDerivAt).const_smul (me / m t)
    unfold BasinInt.divg
    rw [e, d.fderiv]
    simp only [_root_.sum_apply, _root_.smul_apply, Finset.sum_apply, Pi.smul_apply, smul_eq_mul]
    rw [Finset.sum_comm]
    exact Finset.sum_congr rfl fun t _ => (Finset.mul_sum _ _ _).symm
  have h := gradient_closed_basin tame a ε hε cs
  simp only [point] at h
  rw [integral_finsetSum _ fun t _ => ((i1 t).const_mul (me / m t)).integrableOn] at h
  simp only [integral_const_mul] at h
  have h2 : ∀ t, (1 / (2 * m t)) * ∫ x in basin (gradient (gammaField me m ρ)) a, BasinInt.divg (fun y => ε y • gradient (ρ t) y) x
      = (1 / (2 * me)) * ((me / m t) *
        ∫ x in basin (gradient (gammaField me m ρ)) a, BasinInt.divg (fun y => ε y • gradient (ρ t) y) x) := by
    intro t
    by_cases ht : m t = 0
    · simp [ht]
    · field_simp
  rw [Finset.sum_congr rfl fun t _ => h2 t, ← Finset.mul_sum, h, mul_zero]

/-- **The kinetic energy of an atom of `Γ` does not depend on the form.** Summed over the species, the Laplacian form minus the
gradient form integrates to zero over every basin of `Γ`. -/
theorem gamma_basin_kinetic (c : ℝ) (A : S → Fin (n + 1) → Pt n → ℝ) (occ : S → ι → ℝ) (ψ : S → ι → Pt n → ℂ)
    (me : ℝ) (m : S → ℝ) (hme : me ≠ 0) (hψ : ∀ t i, ContDiff ℝ 2 (ψ t i)) (hA : ∀ t k, ContDiff ℝ 1 (A t k))
    (tame : Tame (gradient (gammaField me m fun t => cdensity (occ t) (ψ t)))) (a : Pt n)
    (ig : IntegrableOn (fun x => ‖gradient (gammaField me m fun t => cdensity (occ t) (ψ t)) x‖ / (1 + ‖x‖))
      (basin (gradient (gammaField me m fun t => cdensity (occ t) (ψ t))) a))
    (il : IntegrableOn (laplacian (gammaField me m fun t => cdensity (occ t) (ψ t)))
      (basin (gradient (gammaField me m fun t => cdensity (occ t) (ψ t))) a)) :
    ∫ x in basin (gradient (gammaField me m fun t => cdensity (occ t) (ψ t))) a,
      ∑ t, (speciesK (m t) c (A t) (occ t) (ψ t) x - speciesG (m t) c (A t) (occ t) (ψ t) x) = 0 := by
  have hρ : ∀ t, ContDiff ℝ 2 (cdensity (occ t) (ψ t)) := fun t => contDiff_cdensity (occ t) (ψ t) (hψ t)
  have hΓ := contDiff_gammaField me m (fun t => cdensity (occ t) (ψ t)) hρ
  have e : (fun x => ∑ t, (speciesK (m t) c (A t) (occ t) (ψ t) x - speciesG (m t) c (A t) (occ t) (ψ t) x))
      = fun x => -(1 / (4 * me)) * laplacian (gammaField me m fun t => cdensity (occ t) (ψ t)) x := by
    funext x
    rw [laplacian_eq_lap _ hΓ, lap_gammaField me m _ hρ x, Finset.mul_sum]
    refine Finset.sum_congr rfl fun t _ => ?_
    rw [speciesK_sub_speciesG (m t) c (A t) (occ t) (ψ t) x (fun i => (hψ t i).contDiffAt)
      (fun k => (hA t k).differentiable one_ne_zero x)]
    by_cases ht : m t = 0
    · simp [ht]
    · field_simp
  rw [e, integral_const_mul, basin_integral_laplacian tame a ig il, mul_zero]

/-- `2 G - ρ x·∇V` summed over the species and their orbitals, each species with its mass and its own potential. -/
noncomputable def speciesVirialSource (m : S → ℝ) (occ : S → ι → ℝ) (V : S → Pt n → ℝ) (ψ : S → ι → Pt n → ℂ) (x : Pt n) : ℝ :=
  ∑ t, ∑ i, occ t i * ((1 / m t) * (2 * gradKinetic (ψ t i) x) - normSq (ψ t i x) * ∑ k, x k * pd k (V t) x)

/-- The divergence of the surface virial vector, summed over the species with the weights `1/m`. -/
noncomputable def speciesVirialFlux (m : S → ℝ) (occ : S → ι → ℝ) (ψ : S → ι → Pt n → ℂ) (x : Pt n) : ℝ :=
  ∑ t, ∑ i, occ t i * ((1 / m t) * ∑ l, pd l (virialFlux (ψ t i) l) x)

/-- **The virial balance of an atom of `Γ`.** Every orbital solves the stationary equation of its species, `-Δψ/2m + V ψ = E ψ`.
On a basin of `Γ` the integral of `2 G - ρ x·∇V`, summed over the species, is minus the integrated divergence of the surface
virial. No term from the gradient of a density is left, as for one species on its own zero-flux region. -/
theorem gamma_basin_virial (occ : S → ι → ℝ) (ψ : S → ι → Pt n → ℂ) (V : S → Pt n → ℝ) (E : S → ι → ℝ)
    (me : ℝ) (m : S → ℝ) (hme : me ≠ 0) (hm : ∀ t, m t ≠ 0) (hψ : ∀ t i, ContDiff ℝ 3 (ψ t i)) (hV : ∀ t, ContDiff ℝ 1 (V t))
    (heq : ∀ t i y, ham (fun z => m t * V t z) (ψ t i) y = ((m t * E t i : ℝ) : ℂ) * ψ t i y)
    (tame : Tame (gradient (gammaField me m fun t => cdensity (occ t) (ψ t)))) (a : Pt n)
    (ig : IntegrableOn (fun x => ‖gradient (gammaField me m fun t => cdensity (occ t) (ψ t)) x‖ / (1 + ‖x‖))
      (basin (gradient (gammaField me m fun t => cdensity (occ t) (ψ t))) a))
    (il : IntegrableOn (laplacian (gammaField me m fun t => cdensity (occ t) (ψ t)))
      (basin (gradient (gammaField me m fun t => cdensity (occ t) (ψ t))) a))
    (is : IntegrableOn (speciesVirialFlux m occ ψ) (basin (gradient (gammaField me m fun t => cdensity (occ t) (ψ t))) a)) :
    ∫ x in basin (gradient (gammaField me m fun t => cdensity (occ t) (ψ t))) a, speciesVirialSource m occ V ψ x
      = -∫ x in basin (gradient (gammaField me m fun t => cdensity (occ t) (ψ t))) a, speciesVirialFlux m occ ψ x := by
  have h2 : ∀ t i, ContDiff ℝ 2 (ψ t i) := fun t i => (hψ t i).of_le (by norm_num)
  have hρ : ∀ t, ContDiff ℝ 2 (cdensity (occ t) (ψ t)) := fun t => contDiff_cdensity (occ t) (ψ t) (h2 t)
  have hΓ := contDiff_gammaField me m (fun t => cdensity (occ t) (ψ t)) hρ
  have hn : ∀ t i, ContDiff ℝ 2 (fun y => normSq (ψ t i y)) := fun t i => contDiff_normSq (h2 t i)
  have lapc : ∀ t x, lap (cdensity (occ t) (ψ t)) x = ∑ i, occ t i * lap (fun y => normSq (ψ t i y)) x := by
    intro t x
    have := lap_gammaField 1 (fun i => 1 / occ t i) (fun i y => normSq (ψ t i y)) (hn t) x
    have e : gammaField 1 (fun i => 1 / occ t i) (fun i y => normSq (ψ t i y)) = cdensity (occ t) (ψ t) := by
      funext y
      simp [gammaField, cdensity]
    rw [e] at this
    simpa using this
  have point : ∀ x, speciesVirialSource m occ V ψ x
      = (1 / (4 * me)) * laplacian (gammaField me m fun t => cdensity (occ t) (ψ t)) x - speciesVirialFlux m occ ψ x := by
    intro x
    rw [laplacian_eq_lap _ hΓ, lap_gammaField me m _ hρ x, speciesVirialSource, speciesVirialFlux, Finset.mul_sum,
      ← Finset.sum_sub_distrib]
    refine Finset.sum_congr rfl fun t _ => ?_
    rw [lapc t x, Finset.mul_sum, Finset.mul_sum, ← Finset.sum_sub_distrib]
    refine Finset.sum_congr rfl fun i _ => ?_
    have h := stationary_local_virial (fun z => m t * V t z) (m t * E t i) (ψ t i) x (hψ t i).contDiffAt
      (((hV t).differentiable one_ne_zero x).const_mul (m t)) (Eventually.of_forall (heq t i))
    have hp : ∀ k, pd k (fun z => m t * V t z) x = m t * pd k (V t) x := fun k =>
      pd_const_mul ((hV t).differentiable one_ne_zero x) (m t) k
    simp only [hp] at h
    have hs : ∑ k, x k * (m t * pd k (V t) x) = m t * ∑ k, x k * pd k (V t) x := by
      rw [Finset.mul_sum]
      exact Finset.sum_congr rfl fun k _ => by ring
    rw [hs] at h
    have hm' := hm t
    field_simp
    linear_combination (4 * occ t i) * h
  simp only [point]
  rw [integral_sub (il.const_mul _) is, integral_const_mul, basin_integral_laplacian tame a ig il, mul_zero, zero_sub]

/-! ### The weights when the centre of mass is removed: two particles -/

/-- **Two particles seen from their centre of mass.** With `r = r₁ - r₂`, particle 1 is at `(m₂/M) r`. The internal kinetic
energy has the weight `1/μ`, and each of the two derivatives in `div (ε ∇ρ₁)` carries a factor `m₂/M`. The weight of species 1 is
then `(1/μ) (m₂/M)² = 1/m₁ - 1/M`, and not `1/m₁`. -/
theorem body_frame_weight_two (m₁ m₂ : ℝ) (h₁ : 0 < m₁) (h₂ : 0 < m₂) :
    (1 / m₁ + 1 / m₂) * (m₂ / (m₁ + m₂)) ^ 2 = 1 / m₁ - 1 / (m₁ + m₂) := by
  have : m₁ + m₂ ≠ 0 := (add_pos h₁ h₂).ne'
  field_simp
  ring

end QtaimProofs.GammaMCAtoms
