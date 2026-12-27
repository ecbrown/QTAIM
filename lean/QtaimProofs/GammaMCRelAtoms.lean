/-
Copyright (C) 2026 Eric C. Brown.

The energies of an atom of the relativistic multicomponent density `Γ^rel = Σ (m_e/m_d) J⁰_d + Σ (m_e/m_t) ρ_t`: Dirac species
(electrons) beside nonrelativistic ones (nuclei). Units with `ħ = 1`.

For a Dirac species there are two kinetic densities, both without the rest energy: that of the Hamiltonian,
`K_D = c Re ψ†α·π ψ - m c² ψ†(1 - β)ψ`, and that of the slice representative `L_J = L_H + div Z`, `G_D = K_D - div Z`. On a
stationary solution `K_D - G_D = -(1/4m) ΔJ⁰` (`diracK_sub_diracG`), the relation that the Laplacian and the gradient form of a
nonrelativistic species satisfy. So the sum over all species is `-(1/4m_e) ΔΓ^rel`, and it integrates to zero on every basin.

* `gamma_rel_basin_kinetic`: summed over the species, the two forms of the kinetic energy agree on a basin of `Γ^rel`.
* `dirac_local_virial`: `c Re ψ†α·p ψ - J⁰ x·∇V = Σ_k ∂_k (c Im ψ† α_k (x·∇) ψ)` at every point of a stationary solution.
* `gamma_rel_basin_virial`: summed over the species, the virial balance of a basin of `Γ^rel` has no term from the density
  gradient. The kinetic term of a Dirac species is `G_D + m c² ψ†(1 - β)ψ`, which tends to `2 G` in the nonrelativistic limit.

Not here: the energies of one species alone; that `G_D` is positive (it can be negative); a state that is not built from orbitals that each
obey a one-particle equation; the Breit interaction; point nuclei; the terms that appear when the centre of mass is removed.
-/
import QtaimProofs.GammaMCAtoms
import QtaimProofs.GammaMCRelSliceRep
import QtaimProofs.CoreHydrogenGauss

open Matrix MeasureTheory Filter Set Complex
open QtaimProofs QtaimProofs.Core QtaimProofs.GammaMCRel QtaimProofs.Basins QtaimProofs.BasinInt QtaimProofs.GammaMCAtoms
open scoped Topology

namespace QtaimProofs.GammaMCRelAtoms

/-! ### A basin of a weighted sum of densities -/

section Generic

variable {n : ℕ} {T : Type*} [Fintype T]

theorem sum_quarter_lap (me : ℝ) (m : T → ℝ) (hme : me ≠ 0) (ρ : T → Pt n → ℝ) (hρ : ∀ t, ContDiff ℝ 2 (ρ t)) (x : Pt n) :
    ∑ t, 1 / (4 * m t) * lap (ρ t) x = 1 / (4 * me) * laplacian (gammaField me m ρ) x := by
  rw [laplacian_eq_lap _ (contDiff_gammaField me m ρ hρ), lap_gammaField me m ρ hρ x, Finset.mul_sum]
  refine Finset.sum_congr rfl fun t _ => ?_
  by_cases ht : m t = 0
  · simp [ht]
  · field_simp

/-- If every species has `s_t = (1/4m_t) Δρ_t - f_t` at each point, the integral of `Σ s` over a basin of `Γ` is minus that of `Σ f`. -/
theorem basin_balance (me : ℝ) (m : T → ℝ) (hme : me ≠ 0) (ρ : T → Pt n → ℝ) (hρ : ∀ t, ContDiff ℝ 2 (ρ t))
    (s f : T → Pt n → ℝ) (loc : ∀ t x, s t x = 1 / (4 * m t) * lap (ρ t) x - f t x)
    (tame : Tame (gradient (gammaField me m ρ))) (a : Pt n)
    (ig : IntegrableOn (fun x => ‖gradient (gammaField me m ρ) x‖ / (1 + ‖x‖)) (basin (gradient (gammaField me m ρ)) a))
    (il : IntegrableOn (laplacian (gammaField me m ρ)) (basin (gradient (gammaField me m ρ)) a))
    (is : IntegrableOn (fun x => ∑ t, f t x) (basin (gradient (gammaField me m ρ)) a)) :
    ∫ x in basin (gradient (gammaField me m ρ)) a, ∑ t, s t x
      = -∫ x in basin (gradient (gammaField me m ρ)) a, ∑ t, f t x := by
  have e : ∀ x, ∑ t, s t x = 1 / (4 * me) * laplacian (gammaField me m ρ) x - ∑ t, f t x := fun x => by
    rw [← sum_quarter_lap me m hme ρ hρ x, ← Finset.sum_sub_distrib]
    exact Finset.sum_congr rfl fun t _ => loc t x
  simp only [e]
  rw [integral_sub (il.const_mul _) is, integral_const_mul, basin_integral_laplacian tame a ig il, mul_zero, zero_sub]

end Generic

/-! ### One Dirac orbital -/

/-- The stationary Dirac equation at every point, `ħ = 1`: `E ψ = q φ ψ + c α·π ψ + m c² β ψ`. -/
def Stationary (c m q E : ℝ) (φ : Pt 2 → ℝ) (A : Fin 3 → Pt 2 → ℝ) (ψ : Pt 2 → Fin 4 → ℂ) : Prop :=
  ∀ x, diracResid 1 c m q (φ x) (fun k => A k x) (ψ x) (statT 1 E (ψ x)) (dJet4 ψ x) = 0

/-- `ψ†(1 - β)ψ`, twice the density of the small components. -/
noncomputable def smallTwice (ψ : Pt 2 → Fin 4 → ℂ) (x : Pt 2) : ℝ :=
  j0Density ψ x - (star (ψ x) ⬝ᵥ (betaM *ᵥ ψ x)).re

/-- The kinetic density of the Dirac Hamiltonian without the rest energy, `c Re ψ†α·π ψ - m c² ψ†(1 - β)ψ`. -/
noncomputable def diracK (c m q : ℝ) (A : Fin 3 → Pt 2 → ℝ) (ψ : Pt 2 → Fin 4 → ℂ) (x : Pt 2) : ℝ :=
  c * (star (ψ x) ⬝ᵥ ∑ k, alphaM k *ᵥ piD 1 q (fun j => A j x) (ψ x) (dJet4 ψ x) k).re - m * c ^ 2 * smallTwice ψ x

/-- The kinetic density of the slice representative, `K_D - div Z`. -/
noncomputable def diracG (c m q : ℝ) (A : Fin 3 → Pt 2 → ℝ) (ψ : Pt 2 → Fin 4 → ℂ) (x : Pt 2) : ℝ :=
  diracK c m q A ψ x - ∑ i, pd i (fun y => sliceZ 1 c m q A ψ y i) x

theorem div_sliceZ (c m q E : ℝ) (hc : c ≠ 0) (hm : m ≠ 0) (φ : Pt 2 → ℝ) (A : Fin 3 → Pt 2 → ℝ) (ψ : Pt 2 → Fin 4 → ℂ)
    (hψ : ContDiff ℝ 2 ψ) (eq : Stationary c m q E φ A ψ) (x : Pt 2) :
    ∑ i, pd i (fun y => sliceZ 1 c m q A ψ y i) x = -(1 / (4 * m)) * lap (j0Density ψ) x := by
  have z : ∀ i, (fun y => sliceZ 1 c m q A ψ y i) = fun y => -(1 / (4 * m)) * pd i (j0Density ψ) y := by
    intro i
    funext y
    have h := two_zRep_stationary 1 c m q (φ y) E hm hc (fun k => A k y) (ψ y) (dJet4 ψ y) i (eq y)
    rw [pd_j0Density ψ y (hψ.differentiable (by norm_num) y) i]
    unfold sliceZ
    have e : (1 : ℝ) ^ 2 / (2 * m) = 2 * (1 / (4 * m)) := by field_simp; norm_num
    rw [e] at h
    linarith
  unfold lap
  rw [Finset.mul_sum]
  refine Finset.sum_congr rfl fun i _ => ?_
  rw [z i, pd_const_mul ((contDiff_pd (m := 1) (contDiff_j0Density hψ) (by norm_num) i).differentiable one_ne_zero x)]
  rfl

/-- **`K_D - G_D = -(1/4m) ΔJ⁰` on a stationary solution.** -/
theorem diracK_sub_diracG (c m q E : ℝ) (hc : c ≠ 0) (hm : m ≠ 0) (φ : Pt 2 → ℝ) (A : Fin 3 → Pt 2 → ℝ)
    (ψ : Pt 2 → Fin 4 → ℂ) (hψ : ContDiff ℝ 2 ψ) (eq : Stationary c m q E φ A ψ) (x : Pt 2) :
    diracK c m q A ψ x - diracG c m q A ψ x = -(1 / (4 * m)) * lap (j0Density ψ) x := by
  rw [← div_sliceZ c m q E hc hm φ A ψ hψ eq x]
  unfold diracG
  ring

/-- Component `k` of the surface virial vector of a Dirac orbital, `-c Im ψ† α_k (x·∇) ψ`. -/
noncomputable def diracVirialVec (c : ℝ) (ψ : Pt 2 → Fin 4 → ℂ) (k : Fin 3) (y : Pt 2) : ℝ :=
  -c * ∑ l, y l * (star (ψ y) ⬝ᵥ (alphaM k *ᵥ pd l ψ y)).im

theorem virial_algebra (c e μ v : ℝ) (u w P Q : Fin 4 → ℂ)
    (hP : (c : ℂ) • P = I • ((e : ℂ) • u - (μ : ℂ) • (betaM *ᵥ u)))
    (hQ : (c : ℂ) • Q = I • ((e : ℂ) • w - (v : ℂ) • u - (μ : ℂ) • (betaM *ᵥ w))) :
    c * ((star P ⬝ᵥ w).im + (star u ⬝ᵥ Q).im) = -v * (star u ⬝ᵥ u).re := by
  have h1 : (c : ℂ) * (star P ⬝ᵥ w) = star ((c : ℂ) • P) ⬝ᵥ w := by
    rw [star_smul, smul_dotProduct]; simp
  have h2 : (c : ℂ) * (star u ⬝ᵥ Q) = star u ⬝ᵥ ((c : ℂ) • Q) := by
    rw [dotProduct_smul]; simp
  have g : c * ((star P ⬝ᵥ w).im + (star u ⬝ᵥ Q).im) = ((c : ℂ) * (star P ⬝ᵥ w) + (c : ℂ) * (star u ⬝ᵥ Q)).im := by
    simp [mul_add]
  have b : ∀ z : Fin 4 → ℂ, betaM *ᵥ z = ![z 0, z 1, -z 2, -z 3] := by
    intro z
    funext i
    fin_cases i <;> simp [betaM, Matrix.mulVec, dotProduct, Fin.sum_univ_four]
  rw [g, h1, h2, hP, hQ, b, b]
  simp only [dotProduct, Fin.sum_univ_four, Pi.star_apply, Pi.smul_apply, Pi.sub_apply, smul_eq_mul, Matrix.cons_val]
  simp
  ring

theorem alphaM_adjoint (k : Fin 3) (u w : Fin 4 → ℂ) : star u ⬝ᵥ (alphaM k *ᵥ w) = star (alphaM k *ᵥ u) ⬝ᵥ w := by
  fin_cases k <;> simp [alphaM, dotProduct, Matrix.mulVec, Fin.sum_univ_four] <;> ring

/-- A matrix acting on a spinor, as a real continuous linear map. -/
noncomputable def matL (M : Matrix (Fin 4) (Fin 4) ℂ) : (Fin 4 → ℂ) →L[ℝ] (Fin 4 → ℂ) :=
  (Matrix.mulVecLin M).toContinuousLinearMap.restrictScalars ℝ

theorem pd_mulVec (M : Matrix (Fin 4) (Fin 4) ℂ) {f : Pt 2 → Fin 4 → ℂ} {x : Pt 2} (hf : DifferentiableAt ℝ f x) (l : Fin 3) :
    pd l (fun y => M *ᵥ f y) x = M *ᵥ pd l f x :=
  pd_clm (matL M) hf l

theorem differentiableAt_mulVec (M : Matrix (Fin 4) (Fin 4) ℂ) {f : Pt 2 → Fin 4 → ℂ} {x : Pt 2}
    (hf : DifferentiableAt ℝ f x) : DifferentiableAt ℝ (fun y => M *ᵥ f y) x :=
  (matL M).differentiableAt.comp x hf

/-- The equation without a vector potential, solved for the derivative term. -/
theorem stationary_solved (c m q E : ℝ) (φ : Pt 2 → ℝ) (ψ : Pt 2 → Fin 4 → ℂ)
    (eq : Stationary c m q E φ (fun _ _ => 0) ψ) (y : Pt 2) :
    (c : ℂ) • ∑ k, alphaM k *ᵥ pd k ψ y
      = I • (((E - q * φ y : ℝ) : ℂ) • ψ y - ((m * c ^ 2 : ℝ) : ℂ) • (betaM *ᵥ ψ y)) := by
  have h := eq y
  have p : ∀ k, piD 1 q (fun _ => 0) (ψ y) (dJet4 ψ y) k = (-I) • pd k ψ y := by
    intro k
    simp [piD, dJet4, pd]
  unfold diracResid at h
  simp only [p, mulVec_smul, ← Finset.smul_sum] at h
  generalize (∑ k, alphaM k *ᵥ pd k ψ y) = P at h ⊢
  funext a
  have ha := congrFun h a
  simp only [statT, Pi.sub_apply, Pi.smul_apply, smul_eq_mul, Pi.zero_apply] at ha ⊢
  push_cast at ha ⊢
  have hI : (I : ℂ) * I = -1 := I_mul_I
  linear_combination (-I) * ha + (c * P a - I * E * ψ y a) * hI

/-- **The local virial theorem of a stationary Dirac orbital.** -/
theorem dirac_local_virial (c m q E : ℝ) (φ : Pt 2 → ℝ) (ψ : Pt 2 → Fin 4 → ℂ) (hψ : ContDiff ℝ 2 ψ) (hφ : ContDiff ℝ 1 φ)
    (eq : Stationary c m q E φ (fun _ _ => 0) ψ) (x : Pt 2) :
    c * (star (ψ x) ⬝ᵥ ∑ k, alphaM k *ᵥ piD 1 q (fun _ => 0) (ψ x) (dJet4 ψ x) k).re
        - j0Density ψ x * ∑ l, x l * (q * pd l φ x)
      = -∑ k, pd k (diracVirialVec c ψ k) x := by
  have d0 : DifferentiableAt ℝ ψ x := hψ.differentiable (by norm_num) x
  have d1 : ∀ l, DifferentiableAt ℝ (pd l ψ) x := fun l =>
    (contDiff_pd (m := 1) hψ (by norm_num) l).differentiable one_ne_zero x
  have dφ : DifferentiableAt ℝ φ x := hφ.differentiable one_ne_zero x
  -- the equation, differentiated
  have dif : ∀ l, (c : ℂ) • ∑ k, alphaM k *ᵥ pd k (pd l ψ) x
      = I • (((E - q * φ x : ℝ) : ℂ) • pd l ψ x - ((q * pd l φ x : ℝ) : ℂ) • ψ x
          - ((m * c ^ 2 : ℝ) : ℂ) • (betaM *ᵥ pd l ψ x)) := by
    intro l
    have L : pd l (fun y => (c : ℂ) • ∑ k, alphaM k *ᵥ pd k ψ y) x = (c : ℂ) • ∑ k, alphaM k *ᵥ pd k (pd l ψ) x := by
      have s : DifferentiableAt ℝ (fun y => ∑ k, alphaM k *ᵥ pd k ψ y) x :=
        DifferentiableAt.fun_sum fun k _ => differentiableAt_mulVec _ (d1 k)
      have e1 : pd l (fun y => (c : ℂ) • ∑ k, alphaM k *ᵥ pd k ψ y) x
          = (c : ℂ) • pd l (fun y => ∑ k, alphaM k *ᵥ pd k ψ y) x := by
        have : ∀ F : Pt 2 → Fin 4 → ℂ, DifferentiableAt ℝ F x → pd l (fun y => (c : ℂ) • F y) x = (c : ℂ) • pd l F x := by
          intro F hF
          unfold pd
          rw [fderiv_fun_const_smul hF]
          rfl
        exact this _ s
      rw [e1, pd_sum _ fun k _ => differentiableAt_mulVec _ (d1 k)]
      refine congrArg _ (Finset.sum_congr rfl fun k _ => ?_)
      rw [pd_mulVec _ (d1 k), pd_comm hψ.contDiffAt l k]
    rw [← L, funext (stationary_solved c m q E φ ψ eq)]
    funext a
    have da : DifferentiableAt ℝ (fun y => ψ y a) x := differentiableAt_pi.1 d0 a
    have db : DifferentiableAt ℝ (fun y => (betaM *ᵥ ψ y) a) x := differentiableAt_pi.1 (differentiableAt_mulVec _ d0) a
    have dV : HasFDerivAt (fun y => ((E - q * φ y : ℝ) : ℂ)) (ofRealCLM.comp (-(q • fderiv ℝ φ x))) x :=
      ofRealCLM.hasFDerivAt.comp x ((dφ.hasFDerivAt.const_mul q).const_sub E)
    have ap : ∀ (F : Pt 2 → Fin 4 → ℂ), DifferentiableAt ℝ F x → pd l F x a = fderiv ℝ (fun y => F y a) x (Pi.single l 1) := by
      intro F hF
      unfold pd
      rw [(hasFDerivAt_pi'.1 hF.hasFDerivAt a).fderiv]
      rfl
    have dW : DifferentiableAt ℝ (fun y => I • (((E - q * φ y : ℝ) : ℂ) • ψ y - ((m * c ^ 2 : ℝ) : ℂ) • (betaM *ᵥ ψ y))) x :=
      ((dV.differentiableAt.fun_smul d0).fun_sub ((differentiableAt_mulVec _ d0).fun_const_smul _)).fun_const_smul _
    have H := ((dV.mul da.hasFDerivAt).sub (db.hasFDerivAt.const_mul ((m * c ^ 2 : ℝ) : ℂ))).const_mul I
    rw [ap _ dW]
    have He : fderiv ℝ (fun y => (I • (((E - q * φ y : ℝ) : ℂ) • ψ y - ((m * c ^ 2 : ℝ) : ℂ) • (betaM *ᵥ ψ y))) a) x = _ :=
      H.fderiv
    rw [He]
    have pa := ap ψ d0
    have pb := ap (fun y => betaM *ᵥ ψ y) (differentiableAt_mulVec _ d0)
    rw [pd_mulVec _ d0] at pb
    simp only [Pi.sub_apply, Pi.smul_apply, smul_eq_mul, _root_.smul_apply, _root_.sub_apply, _root_.add_apply,
      ContinuousLinearMap.comp_apply, _root_.neg_apply, ofRealCLM_apply, pa, pb]
    unfold pd
    push_cast
    ring
  -- the divergence of the virial vector
  have dg : ∀ k l, DifferentiableAt ℝ (fun y => star (ψ y) ⬝ᵥ (alphaM k *ᵥ pd l ψ y)) x ∧
      pd k (fun y => star (ψ y) ⬝ᵥ (alphaM k *ᵥ pd l ψ y)) x
        = star (pd k ψ x) ⬝ᵥ (alphaM k *ᵥ pd l ψ x) + star (ψ x) ⬝ᵥ (alphaM k *ᵥ pd k (pd l ψ) x) := by
    intro k l
    have h := Action.fderiv_pair (1 : Matrix (Fin 4) (Fin 4) ℂ) (alphaM k) ψ (pd l ψ) x (Pi.single k 1) d0 (d1 l)
    simp only [diracBar, Matrix.vecMul_one] at h
    exact h
  have dv : ∀ k, pd k (diracVirialVec c ψ k) x = -c * ((star (ψ x) ⬝ᵥ (alphaM k *ᵥ pd k ψ x)).im
      + ∑ l, x l * ((star (pd k ψ x) ⬝ᵥ (alphaM k *ᵥ pd l ψ x)).im + (star (ψ x) ⬝ᵥ (alphaM k *ᵥ pd k (pd l ψ) x)).im)) := by
    intro k
    have one : (star (ψ x) ⬝ᵥ (alphaM k *ᵥ pd k ψ x)).im
        = ∑ l, (if l = k then 1 else 0) * (star (ψ x) ⬝ᵥ (alphaM k *ᵥ pd l ψ x)).im := by
      simp [ite_mul, Finset.sum_ite_eq']
    rw [one, ← Finset.sum_add_distrib]
    have di : ∀ l, DifferentiableAt ℝ (fun y => (star (ψ y) ⬝ᵥ (alphaM k *ᵥ pd l ψ y)).im) x := fun l =>
      imCLM.differentiableAt.comp x (dg k l).1
    have dc : ∀ l : Fin 3, DifferentiableAt ℝ (fun y : Pt 2 => y l) x := fun l => differentiableAt_apply l x
    unfold diracVirialVec
    rw [pd_const_mul (DifferentiableAt.fun_sum fun l _ => (dc l).fun_mul (di l)), pd_sum _ fun l _ => (dc l).fun_mul (di l)]
    refine congrArg _ (Finset.sum_congr rfl fun l _ => ?_)
    rw [pd_mul (dc l) (di l), pd_coord]
    have : pd k (fun y => (star (ψ y) ⬝ᵥ (alphaM k *ᵥ pd l ψ y)).im) x
        = (pd k (fun y => star (ψ y) ⬝ᵥ (alphaM k *ᵥ pd l ψ y)) x).im := pd_clm imCLM (dg k l).1 k
    rw [this, (dg k l).2, Complex.add_im]
  have alg : ∀ l, c * ∑ k, ((star (pd k ψ x) ⬝ᵥ (alphaM k *ᵥ pd l ψ x)).im + (star (ψ x) ⬝ᵥ (alphaM k *ᵥ pd k (pd l ψ) x)).im)
      = -(q * pd l φ x) * j0Density ψ x := by
    intro l
    have h := virial_algebra c (E - q * φ x) (m * c ^ 2) (q * pd l φ x) (ψ x) (pd l ψ x) _ _
      (stationary_solved c m q E φ ψ eq x) (dif l)
    rw [star_sum, sum_dotProduct, dotProduct_sum, Complex.im_sum, Complex.im_sum, ← Finset.sum_add_distrib] at h
    simp only [← alphaM_adjoint] at h
    exact h
  have kin : c * (star (ψ x) ⬝ᵥ ∑ k, alphaM k *ᵥ piD 1 q (fun _ => 0) (ψ x) (dJet4 ψ x) k).re
      = c * ∑ k, (star (ψ x) ⬝ᵥ (alphaM k *ᵥ pd k ψ x)).im := by
    rw [dotProduct_sum, Complex.re_sum]
    refine congrArg _ (Finset.sum_congr rfl fun k _ => ?_)
    have p : piD 1 q (fun _ => 0) (ψ x) (dJet4 ψ x) k = (-I) • pd k ψ x := by simp [piD, dJet4, pd]
    rw [p, mulVec_smul, dotProduct_smul]
    simp
  rw [kin]
  have three : ∀ f : Fin (2 + 1) → ℝ, ∑ i, f i = f 0 + f 1 + f 2 := fun f => Fin.sum_univ_three f
  simp only [dv, three] at alg ⊢
  have a0 := alg 0
  have a1 := alg 1
  have a2 := alg 2
  linear_combination -(x 0) * a0 - (x 1) * a1 - (x 2) * a2

/-! ### Dirac species beside nonrelativistic ones -/

/-- The local virial theorem of one nonrelativistic species, with its term from the density. -/
theorem species_virial_local {ι : Type*} [Fintype ι] (m : ℝ) (hm : m ≠ 0) (occ : ι → ℝ) (χ : ι → Pt 2 → ℂ) (V : Pt 2 → ℝ)
    (E : ι → ℝ) (hχ : ∀ i, ContDiff ℝ 3 (χ i)) (hV : ContDiff ℝ 1 V)
    (heq : ∀ i y, ham (fun z => m * V z) (χ i) y = ((m * E i : ℝ) : ℂ) * χ i y) (x : Pt 2) :
    ∑ i, occ i * ((1 / m) * (2 * gradKinetic (χ i) x) - normSq (χ i x) * ∑ k, x k * pd k V x)
      = 1 / (4 * m) * lap (cdensity occ χ) x - ∑ i, occ i * ((1 / m) * ∑ l, pd l (virialFlux (χ i) l) x) := by
  have hn : ∀ i, ContDiff ℝ 2 (fun y => normSq (χ i y)) := fun i => contDiff_normSq ((hχ i).of_le (by norm_num))
  have lapc : lap (cdensity occ χ) x = ∑ i, occ i * lap (fun y => normSq (χ i y)) x := by
    have := lap_gammaField 1 (fun i => 1 / occ i) (fun i y => normSq (χ i y)) hn x
    have e : gammaField 1 (fun i => 1 / occ i) (fun i y => normSq (χ i y)) = cdensity occ χ := by
      funext y
      simp [gammaField, cdensity]
    rw [e] at this
    simpa using this
  rw [lapc, Finset.mul_sum, ← Finset.sum_sub_distrib]
  refine Finset.sum_congr rfl fun i _ => ?_
  have h := stationary_local_virial (fun z => m * V z) (m * E i) (χ i) x (hχ i).contDiffAt
    ((hV.differentiable one_ne_zero x).const_mul m) (Eventually.of_forall (heq i))
  have hp : ∀ k, pd k (fun z => m * V z) x = m * pd k V x := fun k => pd_const_mul (hV.differentiable one_ne_zero x) m k
  simp only [hp] at h
  have hs : ∑ k, x k * (m * pd k V x) = m * ∑ k, x k * pd k V x := by
    rw [Finset.mul_sum]
    exact Finset.sum_congr rfl fun k _ => by ring
  rw [hs] at h
  field_simp
  linear_combination (4 * occ i) * h


section Mixed

variable {D N κ ι : Type*} [Fintype D] [Fintype N] [Fintype κ] [Fintype ι]

/-- `J⁰` of a Dirac species with orbitals `ψ i` and occupations `occ i`. -/
noncomputable def diracDensity (occ : κ → ℝ) (ψ : κ → Pt 2 → Fin 4 → ℂ) (x : Pt 2) : ℝ := ∑ i, occ i * j0Density (ψ i) x

theorem contDiff_diracDensity (occ : κ → ℝ) (ψ : κ → Pt 2 → Fin 4 → ℂ) (h : ∀ i, ContDiff ℝ 2 (ψ i)) :
    ContDiff ℝ 2 (diracDensity occ ψ) :=
  ContDiff.sum fun i _ => contDiff_const.mul (contDiff_j0Density (h i))

theorem lap_diracDensity (occ : κ → ℝ) (ψ : κ → Pt 2 → Fin 4 → ℂ) (h : ∀ i, ContDiff ℝ 2 (ψ i)) (x : Pt 2) :
    lap (diracDensity occ ψ) x = ∑ i, occ i * lap (j0Density (ψ i)) x := by
  have := lap_gammaField 1 (fun i => 1 / occ i) (fun i => j0Density (ψ i)) (fun i => contDiff_j0Density (h i)) x
  have e : gammaField 1 (fun i => 1 / occ i) (fun i => j0Density (ψ i)) = diracDensity occ ψ := by
    funext y
    simp [gammaField, diracDensity]
  rw [e] at this
  simpa using this

/-- `Γ^rel = Σ (m_e/m_d) J⁰_d + Σ (m_e/m_t) ρ_t`. -/
noncomputable def gammaRel (me : ℝ) (mD : D → ℝ) (mN : N → ℝ) (occD : D → κ → ℝ) (ψ : D → κ → Pt 2 → Fin 4 → ℂ)
    (occN : N → ι → ℝ) (χ : N → ι → Pt 2 → ℂ) : Pt 2 → ℝ :=
  gammaField me (Sum.elim mD mN) (Sum.elim (fun d => diracDensity (occD d) (ψ d)) fun t => cdensity (occN t) (χ t))

/-- `Γ^rel` written out. -/
theorem gammaRel_eq (me : ℝ) (mD : D → ℝ) (mN : N → ℝ) (occD : D → κ → ℝ) (ψ : D → κ → Pt 2 → Fin 4 → ℂ)
    (occN : N → ι → ℝ) (χ : N → ι → Pt 2 → ℂ) (x : Pt 2) :
    gammaRel me mD mN occD ψ occN χ x
      = ∑ d, (me / mD d) * diracDensity (occD d) (ψ d) x + ∑ t, (me / mN t) * cdensity (occN t) (χ t) x := by
  simp [gammaRel, gammaField, Fintype.sum_sum_type]

/-- **The kinetic energy of an atom of `Γ^rel` does not depend on the form.** Dirac species and nonrelativistic species together:
summed over all of them, the one form minus the other integrates to zero over every basin of `Γ^rel`. -/
theorem gamma_rel_basin_kinetic (c me : ℝ) (hc : c ≠ 0) (hme : me ≠ 0) (mD : D → ℝ) (hmD : ∀ d, mD d ≠ 0) (mN : N → ℝ)
    (qD : D → ℝ) (E : D → κ → ℝ) (φ : D → Pt 2 → ℝ) (A : Fin 3 → Pt 2 → ℝ) (AN : N → Fin 3 → Pt 2 → ℝ) (occD : D → κ → ℝ)
    (ψ : D → κ → Pt 2 → Fin 4 → ℂ) (occN : N → ι → ℝ) (χ : N → ι → Pt 2 → ℂ) (hψ : ∀ d i, ContDiff ℝ 2 (ψ d i))
    (hχ : ∀ t i, ContDiff ℝ 2 (χ t i)) (hAN : ∀ t k, ContDiff ℝ 1 (AN t k))
    (dirac : ∀ d i, Stationary c (mD d) (qD d) (E d i) (φ d) A (ψ d i))
    (tame : Tame (gradient (gammaRel me mD mN occD ψ occN χ))) (a : Pt 2)
    (ig : IntegrableOn (fun x => ‖gradient (gammaRel me mD mN occD ψ occN χ) x‖ / (1 + ‖x‖))
      (basin (gradient (gammaRel me mD mN occD ψ occN χ)) a))
    (il : IntegrableOn (laplacian (gammaRel me mD mN occD ψ occN χ)) (basin (gradient (gammaRel me mD mN occD ψ occN χ)) a)) :
    ∫ x in basin (gradient (gammaRel me mD mN occD ψ occN χ)) a,
      (∑ d, ∑ i, occD d i * (diracG c (mD d) (qD d) A (ψ d i) x - diracK c (mD d) (qD d) A (ψ d i) x)
        + ∑ t, (speciesG (mN t) c (AN t) (occN t) (χ t) x - speciesK (mN t) c (AN t) (occN t) (χ t) x)) = 0 := by
  have h := basin_balance me (Sum.elim mD mN) hme
    (Sum.elim (fun d => diracDensity (occD d) (ψ d)) fun t => cdensity (occN t) (χ t))
    (Sum.rec (fun d => contDiff_diracDensity _ _ (hψ d)) fun t => contDiff_cdensity _ _ (hχ t))
    (Sum.elim (fun d x => ∑ i, occD d i * (diracG c (mD d) (qD d) A (ψ d i) x - diracK c (mD d) (qD d) A (ψ d i) x))
      fun t x => speciesG (mN t) c (AN t) (occN t) (χ t) x - speciesK (mN t) c (AN t) (occN t) (χ t) x)
    (fun _ _ => 0) ?_ tame a ig il (by simp)
  · simpa [Fintype.sum_sum_type, gammaRel] using h
  · rintro (d | t) x
    · simp only [Sum.elim_inl, sub_zero]
      rw [lap_diracDensity _ _ (hψ d), Finset.mul_sum]
      refine Finset.sum_congr rfl fun i _ => ?_
      linear_combination (-occD d i) * diracK_sub_diracG c (mD d) (qD d) (E d i) hc (hmD d) (φ d) A (ψ d i) (hψ d i) (dirac d i) x
    · simp only [Sum.elim_inr, sub_zero]
      linear_combination -speciesK_sub_speciesG (mN t) c (AN t) (occN t) (χ t) x (fun i => (hχ t i).contDiffAt)
        (fun k => (hAN t k).differentiable one_ne_zero x)

/-- `G_D + m c² ψ†(1 - β)ψ - J⁰ x·∇(qφ)` summed over the orbitals of a Dirac species. -/
noncomputable def diracVirialSource (c m q : ℝ) (φ : Pt 2 → ℝ) (occ : κ → ℝ) (ψ : κ → Pt 2 → Fin 4 → ℂ) (x : Pt 2) : ℝ :=
  ∑ i, occ i * (diracG c m q (fun _ _ => 0) (ψ i) x + m * c ^ 2 * smallTwice (ψ i) x
    - j0Density (ψ i) x * ∑ l, x l * (q * pd l φ x))

/-- The divergence of the surface virial vector of a Dirac species. -/
noncomputable def diracVirialFlux (c : ℝ) (occ : κ → ℝ) (ψ : κ → Pt 2 → Fin 4 → ℂ) (x : Pt 2) : ℝ :=
  ∑ i, occ i * ∑ k, pd k (diracVirialVec c (ψ i) k) x

theorem dirac_species_virial (c m q : ℝ) (hc : c ≠ 0) (hm : m ≠ 0) (φ : Pt 2 → ℝ) (hφ : ContDiff ℝ 1 φ) (occ : κ → ℝ)
    (ψ : κ → Pt 2 → Fin 4 → ℂ) (E : κ → ℝ) (hψ : ∀ i, ContDiff ℝ 2 (ψ i))
    (eq : ∀ i, Stationary c m q (E i) φ (fun _ _ => 0) (ψ i)) (x : Pt 2) :
    diracVirialSource c m q φ occ ψ x = 1 / (4 * m) * lap (diracDensity occ ψ) x - diracVirialFlux c occ ψ x := by
  rw [lap_diracDensity _ _ hψ, Finset.mul_sum]
  unfold diracVirialSource diracVirialFlux
  rw [← Finset.sum_sub_distrib]
  refine Finset.sum_congr rfl fun i _ => ?_
  have h1 := dirac_local_virial c m q (E i) φ (ψ i) (hψ i) hφ (eq i) x
  have h2 := diracK_sub_diracG c m q (E i) hc hm φ (fun _ _ => 0) (ψ i) (hψ i) (eq i) x
  have h3 : diracK c m q (fun _ _ => 0) (ψ i) x
      = c * (star (ψ i x) ⬝ᵥ ∑ k, alphaM k *ᵥ piD 1 q (fun _ => 0) (ψ i x) (dJet4 (ψ i) x) k).re
        - m * c ^ 2 * smallTwice (ψ i) x := rfl
  linear_combination occ i * (h1 - h2 + h3)

/-- **The virial balance of an atom of `Γ^rel`.** Every Dirac orbital solves the stationary Dirac equation of its species and every
nonrelativistic orbital the Schrödinger equation of its own, each with a scalar potential. On a basin of `Γ^rel` the integral of the
kinetic terms minus `density · x·∇V`, summed over all species, is minus the integrated divergence of the surface virial. No term
from the gradient of a density is left. -/
theorem gamma_rel_basin_virial (c me : ℝ) (hc : c ≠ 0) (hme : me ≠ 0) (mD : D → ℝ) (hmD : ∀ d, mD d ≠ 0) (mN : N → ℝ)
    (hmN : ∀ t, mN t ≠ 0) (qD : D → ℝ) (E : D → κ → ℝ) (EN : N → ι → ℝ) (φ : D → Pt 2 → ℝ) (V : N → Pt 2 → ℝ)
    (occD : D → κ → ℝ) (ψ : D → κ → Pt 2 → Fin 4 → ℂ) (occN : N → ι → ℝ) (χ : N → ι → Pt 2 → ℂ)
    (hψ : ∀ d i, ContDiff ℝ 2 (ψ d i)) (hχ : ∀ t i, ContDiff ℝ 3 (χ t i)) (hφ : ∀ d, ContDiff ℝ 1 (φ d))
    (hV : ∀ t, ContDiff ℝ 1 (V t))
    (dirac : ∀ d i, Stationary c (mD d) (qD d) (E d i) (φ d) (fun _ _ => 0) (ψ d i))
    (schroedinger : ∀ t i y, ham (fun z => mN t * V t z) (χ t i) y = ((mN t * EN t i : ℝ) : ℂ) * χ t i y)
    (tame : Tame (gradient (gammaRel me mD mN occD ψ occN χ))) (a : Pt 2)
    (ig : IntegrableOn (fun x => ‖gradient (gammaRel me mD mN occD ψ occN χ) x‖ / (1 + ‖x‖))
      (basin (gradient (gammaRel me mD mN occD ψ occN χ)) a))
    (il : IntegrableOn (laplacian (gammaRel me mD mN occD ψ occN χ)) (basin (gradient (gammaRel me mD mN occD ψ occN χ)) a))
    (is : IntegrableOn (fun x => ∑ d, diracVirialFlux c (occD d) (ψ d) x + speciesVirialFlux mN occN χ x)
      (basin (gradient (gammaRel me mD mN occD ψ occN χ)) a)) :
    ∫ x in basin (gradient (gammaRel me mD mN occD ψ occN χ)) a,
        (∑ d, diracVirialSource c (mD d) (qD d) (φ d) (occD d) (ψ d) x + speciesVirialSource mN occN V χ x)
      = -∫ x in basin (gradient (gammaRel me mD mN occD ψ occN χ)) a,
        (∑ d, diracVirialFlux c (occD d) (ψ d) x + speciesVirialFlux mN occN χ x) := by
  have h := basin_balance me (Sum.elim mD mN) hme
    (Sum.elim (fun d => diracDensity (occD d) (ψ d)) fun t => cdensity (occN t) (χ t))
    (Sum.rec (fun d => contDiff_diracDensity _ _ (hψ d)) fun t => contDiff_cdensity _ _ fun i => (hχ t i).of_le (by norm_num))
    (Sum.elim (fun d => diracVirialSource c (mD d) (qD d) (φ d) (occD d) (ψ d)) fun t x =>
      ∑ i, occN t i * ((1 / mN t) * (2 * gradKinetic (χ t i) x) - normSq (χ t i x) * ∑ k, x k * pd k (V t) x))
    (Sum.elim (fun d => diracVirialFlux c (occD d) (ψ d)) fun t x =>
      ∑ i, occN t i * ((1 / mN t) * ∑ l, pd l (virialFlux (χ t i) l) x)) ?_ tame a ig il
    (by simpa [Fintype.sum_sum_type, speciesVirialFlux, gammaRel] using is)
  · simpa [Fintype.sum_sum_type, gammaRel, speciesVirialSource, speciesVirialFlux] using h
  · rintro (d | t) x
    · exact dirac_species_virial c (mD d) (qD d) hc (hmD d) (φ d) (hφ d) (occD d) (ψ d) (E d) (hψ d) (dirac d) x
    · exact species_virial_local (mN t) (hmN t) (occN t) (χ t) (V t) (EN t) (hχ t) (hV t) (schroedinger t) x

end Mixed

end QtaimProofs.GammaMCRelAtoms
