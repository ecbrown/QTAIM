/-
The Pauli form `|σ·π φ|²/(2m)`: its first variation, the spin-current vector `W`, and the two boundary currents
(loose ends L2 and L3 of the register for `Gamma_MC^rel`, restated after the derivation note).

With `π_k φ = -i ∂_k φ + a_k φ`, `χ = σ·π φ`, `T = (1/2m) |χ|²` and a variation `δφ`:

* `pauli_first_variation` (**the first variation formula**): `(1/m) Re (χ† σ·π δφ) = (1/m) Re ((σ·π χ)† δφ) + Σ_j ∂_j B_j`
  with `B_j = (1/m) Im (χ† σ_j δφ)`. The first term is the bulk term (it contains `δφ` and no derivative of `δφ`), `B` is
  the boundary current of the kinetic term `T`; the term `(1/m) Re (χ† σ·π δφ)` is the coefficient of `t` in
  `T[φ + t δφ]` (`pauliKinetic_varied`). For a Lagrangian `-T` all signs are reversed, which is the convention of the
  derivation note (`𝔅^k = -(ε/2m) ∂_k ρ - (ε/m) W_k`).
* **Amplitude channel** (`pauli_amplitude_boundary`): for `δφ = ε φ`, `ε` real, `B_j = (ε/2m) ∂_j ρ + (ε/m) W_j` with
  the spin-current vector `W_k = - ε_{kjl} Re (φ† σ_l π_j φ)` (`pauliW`, minus the axial vector of the spin-current
  tensor `J_jl = Re (π_j φ)† σ_l φ`). **`W` is not the curl of the spin density.**
* **`W` is not divergence free** (`pauliW_div_witness`, for the state `(x + i y, 0)` with no potential, where `∇·W = -2`),
  so it is not a conserved current and not a curl (`witness_not_curl`).
* **`W` scales as `f²`** (`pauliW_rescale`, `hasDerivAt_pauliW_variation`): under `φ ↦ f φ` with `f` a real function,
  `W ↦ f² W` with no derivative of `f`. That is an identity; it is not a reason to discard the term. The strict closure
  condition of the form `|σ·π φ|²` is `n·(∇ρ + 2 W) = 0` (`boxFlux_eps_eq_zero_iff` of `GammaMCRelClosure` with
  `V = ∇ρ + 2 W`), where the componentwise form gives `n·∇ρ = 0`.
* **Phase channel** (`pauli_phase_boundary`, `pauli_phase_boundary_field`): for `δφ = -i θ φ`,
  `B_j = -(θ/m) [ Re (φ† π_j φ) + (1/2) (∇ × s)_j ]` with `s_l = φ† σ_l φ`: the orbital current plus half the curl of
  the spin density. **The curl of the spin density is the phase-channel boundary current**; it is divergence free and
  has zero flux through every box and every smooth image of a box (`spinMagnetization_boxFlux_eq_zero`,
  `spinMagnetization_imageFlux_eq_zero` of `GammaMCRelPauli`).

The register's wording of A2 ("gradient of the density plus the curl of the spin density in the real rescaling") is
false: the curl belongs to the phase channel and the real rescaling carries `W`.

Not shown: the regional (box) integral of these currents; that the form `|σ·π φ|²` is the representative that the first
principles designate (the componentwise form `|π φ|²` has neither `W` nor the curl in its amplitude channel:
`im_zScalar` of `GammaMCRelPauli`).
-/
import QtaimProofs.GammaMCRelPauli

open Matrix Complex ComplexConjugate
open QtaimProofs.Core QtaimProofs.Aim

namespace QtaimProofs.GammaMCRel

/-! ### The spin-current vector `W` -/

/-- The spin-current vector `W_k = - ε_{kjl} Re (φ† σ_l π_j φ)` at a point: minus the axial vector of the spin-current
tensor `J_jl = Re ((π_j φ)† σ_l φ)`. -/
def pauliW (a : Fin 3 → ℝ) (φ : Fin 2 → ℂ) (dφ : Fin 3 → Fin 2 → ℂ) (k : Fin 3) : ℝ :=
  -(antiVec (spinCur a φ dφ) k)

/-- **The amplitude channel is half the gradient of the density plus `W`.** -/
theorem im_zJet_W (a : Fin 3 → ℝ) (φ : Fin 2 → ℂ) (dφ : Fin 3 → Fin 2 → ℂ) (j : Fin 3) :
    (zJet a φ dφ j).im = (1 / 2) * dRho φ dφ j + pauliW a φ dφ j := by
  rw [im_zJet]
  unfold pauliW
  ring

/-- The state `(x + i y, 0)` with no vector potential has `W = -(x, y, 0)`. -/
theorem sWitness_eq_pauliW (k : Fin 3) (q : Fin 3 → ℝ) :
    sWitness k q = pauliW 0 (phiWField q) (dJet phiWField q) k := rfl

theorem sigma_herm (j : Fin 3) : (sigma j)ᴴ = sigma j := by
  fin_cases j <;> ext i k <;> fin_cases i <;> fin_cases k <;> simp [sigma, Matrix.conjTranspose_apply]

/-- `φ† σ_l φ` is real. -/
theorem im_star_sigma_self (l : Fin 3) (φ : Fin 2 → ℂ) : (star φ ⬝ᵥ (sigma l *ᵥ φ)).im = 0 := by
  fin_cases l <;>
  simp [sigma, dotProduct, Matrix.mulVec, Fin.sum_univ_two, mul_re, mul_im] <;> ring

/-- Rescaling a spinor by a real number `f` and adding `df_k φ` to its derivatives. -/
theorem piJet_rescale (a : Fin 3 → ℝ) (φ : Fin 2 → ℂ) (dφ : Fin 3 → Fin 2 → ℂ) (f : ℝ) (df : Fin 3 → ℝ)
    (k : Fin 3) :
    piJet a ((f : ℂ) • φ) (fun k => (f : ℂ) • dφ k + (df k : ℂ) • φ) k
      = (f : ℂ) • piJet a φ dφ k + (-I * (df k : ℂ)) • φ := by
  unfold piJet
  module

/-- **The spin-current tensor of `f φ` is `f²` times that of `φ`**, whatever the derivative of `f`. -/
theorem spinCur_rescale (a : Fin 3 → ℝ) (φ : Fin 2 → ℂ) (dφ : Fin 3 → Fin 2 → ℂ) (f : ℝ) (df : Fin 3 → ℝ)
    (k l : Fin 3) :
    spinCur a ((f : ℂ) • φ) (fun k => (f : ℂ) • dφ k + (df k : ℂ) • φ) k l = f ^ 2 * spinCur a φ dφ k l := by
  unfold spinCur
  rw [piJet_rescale]
  have hs : star ((f : ℂ) • piJet a φ dφ k + (-I * (df k : ℂ)) • φ) ⬝ᵥ (sigma l *ᵥ ((f : ℂ) • φ))
      = (f : ℂ) ^ 2 * (star (piJet a φ dφ k) ⬝ᵥ (sigma l *ᵥ φ))
        + (f : ℂ) * (I * (df k : ℂ)) * (star φ ⬝ᵥ (sigma l *ᵥ φ)) := by
    simp only [star_add, star_smul, add_dotProduct, smul_dotProduct, mulVec_smul, dotProduct_smul, smul_eq_mul,
      Complex.star_def, map_mul, map_neg, conj_I, conj_ofReal]
    ring
  rw [hs]
  have him := im_star_sigma_self l φ
  generalize star φ ⬝ᵥ (sigma l *ᵥ φ) = z at him ⊢
  have e1 : ((f : ℂ) ^ 2) = ((f ^ 2 : ℝ) : ℂ) := by push_cast; ring
  have e2 : (f : ℂ) * (I * (df k : ℂ)) * z = ((f * df k : ℝ) : ℂ) * (I * z) := by push_cast; ring
  rw [e1, e2, Complex.add_re, Complex.re_ofReal_mul, Complex.re_ofReal_mul]
  have e3 : (I * z).re = 0 := by simp [Complex.mul_re, him]
  rw [e3]
  ring

theorem antiVec_const_mul (c : ℝ) (J : Fin 3 → Fin 3 → ℝ) (k : Fin 3) :
    antiVec (fun i l => c * J i l) k = c * antiVec J k := by
  fin_cases k <;> simp [antiVec] <;> ring

/-- **`W` of `f φ` is `f²` times `W` of `φ`**: no derivative of `f` appears. -/
theorem pauliW_rescale (a : Fin 3 → ℝ) (φ : Fin 2 → ℂ) (dφ : Fin 3 → Fin 2 → ℂ) (f : ℝ) (df : Fin 3 → ℝ)
    (k : Fin 3) :
    pauliW a ((f : ℂ) • φ) (fun k => (f : ℂ) • dφ k + (df k : ℂ) • φ) k = f ^ 2 * pauliW a φ dφ k := by
  unfold pauliW
  have e : spinCur a ((f : ℂ) • φ) (fun k => (f : ℂ) • dφ k + (df k : ℂ) • φ)
      = fun i l => f ^ 2 * spinCur a φ dφ i l :=
    funext fun i => funext fun l => spinCur_rescale a φ dφ f df i l
  rw [e, antiVec_const_mul]
  ring

/-- **The variation of `W` under `φ ↦ (1 + t g) φ` is `2 g W`** with no derivative of `g`. Here `g` is the value of the real
function at the point and `dg` its gradient there. -/
theorem hasDerivAt_pauliW_variation (a : Fin 3 → ℝ) (φ : Fin 2 → ℂ) (dφ : Fin 3 → Fin 2 → ℂ) (g : ℝ)
    (dg : Fin 3 → ℝ) (k : Fin 3) :
    HasDerivAt (fun t : ℝ => pauliW a (((1 + t * g : ℝ) : ℂ) • φ)
        (fun k => ((1 + t * g : ℝ) : ℂ) • dφ k + ((t * dg k : ℝ) : ℂ) • φ) k)
      (2 * g * pauliW a φ dφ k) 0 := by
  have e : (fun t : ℝ => pauliW a (((1 + t * g : ℝ) : ℂ) • φ)
        (fun k => ((1 + t * g : ℝ) : ℂ) • dφ k + ((t * dg k : ℝ) : ℂ) • φ) k)
      = fun t : ℝ => pauliW a φ dφ k + (2 * g * pauliW a φ dφ k) * t + (g ^ 2 * pauliW a φ dφ k) * t ^ 2 :=
    funext fun t => by rw [pauliW_rescale a φ dφ _ _ k]; ring
  rw [e]
  have h1 : HasDerivAt (fun t : ℝ => (2 * g * pauliW a φ dφ k) * t) (2 * g * pauliW a φ dφ k) 0 := by
    simpa using (hasDerivAt_id (0 : ℝ)).const_mul (2 * g * pauliW a φ dφ k)
  have h2 : HasDerivAt (fun t : ℝ => (g ^ 2 * pauliW a φ dφ k) * t ^ 2) 0 0 := by
    simpa using ((hasDerivAt_pow 2 (0 : ℝ)).const_mul (g ^ 2 * pauliW a φ dφ k))
  simpa using (h1.const_add (pauliW a φ dφ k)).fun_add h2

/-! ### The kinetic density and its variation -/

/-- The Pauli kinetic density `(1/2m) |σ·π φ|²` at a point, from the jet. -/
noncomputable def pauliKinetic (m : ℝ) (a : Fin 3 → ℝ) (φ : Fin 2 → ℂ) (dφ : Fin 3 → Fin 2 → ℂ) : ℝ :=
  (1 / (2 * m)) * (star (chiJet a φ dφ) ⬝ᵥ chiJet a φ dφ).re

theorem chiJet_add_smul (a : Fin 3 → ℝ) (φ ψ : Fin 2 → ℂ) (dφ dψ : Fin 3 → Fin 2 → ℂ) (t : ℝ) :
    chiJet a (φ + (t : ℂ) • ψ) (fun k => dφ k + (t : ℂ) • dψ k) = chiJet a φ dφ + (t : ℂ) • chiJet a ψ dψ := by
  unfold chiJet piJet
  rw [Finset.smul_sum, ← Finset.sum_add_distrib]
  refine Finset.sum_congr rfl fun k _ => ?_
  rw [← mulVec_smul, ← mulVec_add]
  congr 1
  module

/-- **The Pauli kinetic density of the varied field is exactly quadratic in `t`**, with the linear coefficient
`(1/m) Re (χ† σ·π δφ)`. -/
theorem pauliKinetic_varied (m : ℝ) (a : Fin 3 → ℝ) (φ ψ : Fin 2 → ℂ) (dφ dψ : Fin 3 → Fin 2 → ℂ) (t : ℝ) :
    pauliKinetic m a (φ + (t : ℂ) • ψ) (fun k => dφ k + (t : ℂ) • dψ k)
      = pauliKinetic m a φ dφ + t * ((1 / m) * (star (chiJet a φ dφ) ⬝ᵥ chiJet a ψ dψ).re)
        + t ^ 2 * pauliKinetic m a ψ dψ := by
  unfold pauliKinetic
  rw [chiJet_add_smul]
  set u := chiJet a φ dφ
  set v := chiJet a ψ dψ
  have h : (star (u + (t : ℂ) • v) ⬝ᵥ (u + (t : ℂ) • v))
      = (star u ⬝ᵥ u) + (t : ℂ) * ((star u ⬝ᵥ v) + (star v ⬝ᵥ u)) + (t : ℂ) ^ 2 * (star v ⬝ᵥ v) := by
    simp only [star_add, star_smul, add_dotProduct, dotProduct_add, smul_dotProduct, dotProduct_smul, smul_eq_mul,
      Complex.star_def, conj_ofReal]
    ring
  rw [h, show ((t : ℂ) ^ 2) = ((t ^ 2 : ℝ) : ℂ) by push_cast; ring]
  have hc := re_star_dotProduct_comm u v
  simp only [Complex.add_re, Complex.re_ofReal_mul]
  rw [← hc]
  ring

/-! ### The first variation formula, for fields -/

/-- `χ = σ·π φ` as a field. -/
noncomputable def chiF (a : Fin 3 → (Fin 3 → ℝ) → ℝ) (φ : (Fin 3 → ℝ) → Fin 2 → ℂ) : (Fin 3 → ℝ) → Fin 2 → ℂ :=
  fun y => chiJet (fun k => a k y) (φ y) (dJet φ y)

/-- The boundary current `B_j = (1/m) Im (χ† σ_j δφ)` of the kinetic density `(1/2m) |σ·π φ|²` under the variation
`δφ`. -/
noncomputable def pauliB (m : ℝ) (a : Fin 3 → (Fin 3 → ℝ) → ℝ) (φ δφ : (Fin 3 → ℝ) → Fin 2 → ℂ) (j : Fin 3) :
    (Fin 3 → ℝ) → ℝ :=
  fun y => (1 / m) * (star (chiF a φ y) ⬝ᵥ (sigma j *ᵥ δφ y)).im

theorem differentiable_mulVec_field (M : Matrix (Fin 2) (Fin 2) ℂ) {v : (Fin 3 → ℝ) → Fin 2 → ℂ}
    (hv : Differentiable ℝ v) : Differentiable ℝ (fun y => M *ᵥ v y) := by
  rw [differentiable_pi]
  intro i
  simp only [Matrix.mulVec, dotProduct]
  exact Differentiable.fun_sum fun j _ => (differentiable_const _).mul ((differentiable_pi.1 hv) j)

theorem differentiable_dJet {φ : (Fin 3 → ℝ) → Fin 2 → ℂ} (hφ : ContDiff ℝ 2 φ) (k : Fin 3) :
    Differentiable ℝ (fun y => dJet φ y k) :=
  ((hφ.fderiv_right (m := 1) (by norm_num)).differentiable one_ne_zero).clm_apply (differentiable_const _)

theorem differentiable_chiF {a : Fin 3 → (Fin 3 → ℝ) → ℝ} (ha : ∀ k, ContDiff ℝ 1 (a k))
    {φ : (Fin 3 → ℝ) → Fin 2 → ℂ} (hφ : ContDiff ℝ 2 φ) : Differentiable ℝ (chiF a φ) := by
  have hd : ∀ k, Differentiable ℝ (fun y => piJet (fun l => a l y) (φ y) (dJet φ y) k) := by
    intro k
    unfold piJet
    have h2 : Differentiable ℝ (fun y => ((a k y : ℝ) : ℂ)) :=
      Complex.ofRealCLM.differentiable.comp ((ha k).differentiable one_ne_zero)
    exact ((differentiable_dJet hφ k).const_smul (-I)).add (h2.smul (hφ.differentiable (by norm_num)))
  unfold chiF chiJet
  exact Differentiable.fun_sum fun k _ => differentiable_mulVec_field (sigma k) (hd k)

/-- **A term of the first variation, algebraically.** For a Hermitian matrix `M`, at a point with
`U = χ`, `dU = ∂_j χ`, `V = δφ`, `dV = ∂_j δφ`:
`Re (U† M π dV) - Re ((M π U)† V) = Im (dU† M V) + Im (U† M dV)`. -/
theorem re_pi_identity (M : Matrix (Fin 2) (Fin 2) ℂ) (hM : Mᴴ = M) (a : ℝ) (U dU V dV : Fin 2 → ℂ) :
    (star U ⬝ᵥ (M *ᵥ ((-I) • dV + (a : ℂ) • V))).re
      - (star (M *ᵥ ((-I) • dU + (a : ℂ) • U)) ⬝ᵥ V).re
    = (star dU ⬝ᵥ (M *ᵥ V)).im + (star U ⬝ᵥ (M *ᵥ dV)).im := by
  have h1 : star (M *ᵥ ((-I) • dU + (a : ℂ) • U)) ⬝ᵥ V
      = I * (star dU ⬝ᵥ (M *ᵥ V)) + (a : ℂ) * (star U ⬝ᵥ (M *ᵥ V)) := by
    have e : star (M *ᵥ ((-I) • dU + (a : ℂ) • U)) ⬝ᵥ V = star ((-I) • dU + (a : ℂ) • U) ⬝ᵥ (M *ᵥ V) := by
      rw [Matrix.star_mulVec, hM, ← Matrix.dotProduct_mulVec]
    rw [e]
    simp only [star_add, star_smul, add_dotProduct, smul_dotProduct, smul_eq_mul, Complex.star_def, map_neg,
      conj_I, conj_ofReal, neg_neg]
  have h0 : star U ⬝ᵥ (M *ᵥ ((-I) • dV + (a : ℂ) • V))
      = -I * (star U ⬝ᵥ (M *ᵥ dV)) + (a : ℂ) * (star U ⬝ᵥ (M *ᵥ V)) := by
    simp only [mulVec_add, mulVec_smul, dotProduct_add, dotProduct_smul, smul_eq_mul]
  rw [h0, h1]
  simp [Complex.add_re, Complex.mul_re, Complex.mul_im]
  ring

/-- **The first variation formula for the Pauli kinetic density.** The coefficient `(1/m) Re (χ† σ·π δφ)` of `t` in the
density of the varied field is the bulk term `(1/m) Re ((σ·π χ)† δφ)` plus the divergence of the boundary current
`B_j = (1/m) Im (χ† σ_j δφ)`. -/
theorem pauli_first_variation (m : ℝ) {a : Fin 3 → (Fin 3 → ℝ) → ℝ} (ha : ∀ k, ContDiff ℝ 1 (a k))
    {φ δφ : (Fin 3 → ℝ) → Fin 2 → ℂ} (hφ : ContDiff ℝ 2 φ) (hδ : ContDiff ℝ 1 δφ) (x : Fin 3 → ℝ) :
    (1 / m) * (star (chiF a φ x) ⬝ᵥ chiJet (fun k => a k x) (δφ x) (dJet δφ x)).re
      = (1 / m) * (star (chiJet (fun k => a k x) (chiF a φ x) (dJet (chiF a φ) x)) ⬝ᵥ δφ x).re
        + ∑ j, pd j (pauliB m a φ δφ j) x := by
  have hχ : DifferentiableAt ℝ (chiF a φ) x := (differentiable_chiF ha hφ) x
  have hδd : DifferentiableAt ℝ δφ x := hδ.differentiable one_ne_zero x
  have key : ∀ j, pd j (pauliB m a φ δφ j) x
      = (1 / m) * ((star (dJet (chiF a φ) x j) ⬝ᵥ (sigma j *ᵥ δφ x)).im
          + (star (chiF a φ x) ⬝ᵥ (sigma j *ᵥ dJet δφ x j)).im) := by
    intro j
    have hp := Action.fderiv_pair (1 : Matrix (Fin 2) (Fin 2) ℂ) (sigma j) (chiF a φ) δφ x (Pi.single j 1) hχ hδd
    have hp1 : DifferentiableAt ℝ (fun y => star (chiF a φ y) ⬝ᵥ (sigma j *ᵥ δφ y)) x := by
      simpa [diracBar] using hp.1
    have hp2 : pd j (fun y => star (chiF a φ y) ⬝ᵥ (sigma j *ᵥ δφ y)) x
        = star (dJet (chiF a φ) x j) ⬝ᵥ (sigma j *ᵥ δφ x)
          + star (chiF a φ x) ⬝ᵥ (sigma j *ᵥ dJet δφ x j) := by
      have := hp.2
      simp only [diracBar, Matrix.vecMul_one] at this
      exact this
    have him : DifferentiableAt ℝ (fun y => (star (chiF a φ y) ⬝ᵥ (sigma j *ᵥ δφ y)).im) x :=
      Complex.imCLM.differentiableAt.comp x hp1
    show pd j (fun y => (1 / m) * (star (chiF a φ y) ⬝ᵥ (sigma j *ᵥ δφ y)).im) x = _
    have h3 : pd j (fun y => (star (chiF a φ y) ⬝ᵥ (sigma j *ᵥ δφ y)).im) x
        = (pd j (fun y => star (chiF a φ y) ⬝ᵥ (sigma j *ᵥ δφ y)) x).im := pd_clm Complex.imCLM hp1 j
    rw [pd_const_mul him, h3, hp2]
    simp
  have hsum1 : (star (chiF a φ x) ⬝ᵥ chiJet (fun k => a k x) (δφ x) (dJet δφ x)).re
      = ∑ j, (star (chiF a φ x) ⬝ᵥ (sigma j *ᵥ piJet (fun k => a k x) (δφ x) (dJet δφ x) j)).re := by
    unfold chiJet
    rw [dotProduct_sum, Complex.re_sum]
  have hsum2 : (star (chiJet (fun k => a k x) (chiF a φ x) (dJet (chiF a φ) x)) ⬝ᵥ δφ x).re
      = ∑ j, (star (sigma j *ᵥ piJet (fun k => a k x) (chiF a φ x) (dJet (chiF a φ) x) j) ⬝ᵥ δφ x).re := by
    unfold chiJet
    rw [star_sum, sum_dotProduct, Complex.re_sum]
  have per : ∀ j, (star (chiF a φ x) ⬝ᵥ (sigma j *ᵥ piJet (fun k => a k x) (δφ x) (dJet δφ x) j)).re
      = (star (sigma j *ᵥ piJet (fun k => a k x) (chiF a φ x) (dJet (chiF a φ) x) j) ⬝ᵥ δφ x).re
        + ((star (dJet (chiF a φ) x j) ⬝ᵥ (sigma j *ᵥ δφ x)).im
          + (star (chiF a φ x) ⬝ᵥ (sigma j *ᵥ dJet δφ x j)).im) := by
    intro j
    have h := re_pi_identity (sigma j) (sigma_herm j) (a j x) (chiF a φ x) (dJet (chiF a φ) x j) (δφ x)
      (dJet δφ x j)
    unfold piJet
    linarith
  rw [hsum1, hsum2]
  simp only [per, key, Finset.sum_add_distrib, Finset.mul_sum, mul_add]

/-! ### The two channels of the Pauli boundary current -/

/-- **The amplitude channel of the Pauli form.** For `δφ = ε φ` with `ε` real, the boundary current of the kinetic
density `(1/2m) |σ·π φ|²` is half the gradient of the density plus the spin-current vector `W`:
`B_j = (ε/2m) ∂_j ρ + (ε/m) W_j`. (For the Lagrangian `-T` the sign is reversed: `𝔅^j = -(ε/2m) ∂_j ρ - (ε/m) W_j`.)
There is no curl of the spin density in it. -/
theorem pauli_amplitude_boundary (m : ℝ) (a : Fin 3 → (Fin 3 → ℝ) → ℝ) {φ : (Fin 3 → ℝ) → Fin 2 → ℂ}
    (ε : (Fin 3 → ℝ) → ℝ) (x : Fin 3 → ℝ) (hφ : DifferentiableAt ℝ φ x) (j : Fin 3) :
    pauliB m a φ (fun y => (ε y : ℂ) • φ y) j x
      = (ε x / (2 * m)) * pd j (densityF φ) x
        + (ε x / m) * pauliW (fun k => a k x) (φ x) (dJet φ x) j := by
  unfold pauliB
  have e : star (chiF a φ x) ⬝ᵥ (sigma j *ᵥ ((ε x : ℂ) • φ x))
      = (ε x : ℂ) * zJet (fun k => a k x) (φ x) (dJet φ x) j := by
    simp only [zJet, chiF, mulVec_smul, dotProduct_smul, smul_eq_mul]
  show (1 / m) * (star (chiF a φ x) ⬝ᵥ (sigma j *ᵥ ((ε x : ℂ) • φ x))).im = _
  rw [e, Complex.im_ofReal_mul, im_zJet_W, pd_densityF φ x hφ]
  ring

/-- **The phase channel of the Pauli form.** For `δφ = -i θ φ`, the boundary current is minus `θ/m` times the orbital
current plus half the curl of the spin density: `B_j = -(θ/m) [ Re (φ† π_j φ) + (1/2) (∇ × s)_j ]`. -/
theorem pauli_phase_boundary (m : ℝ) (a : Fin 3 → (Fin 3 → ℝ) → ℝ) {φ : (Fin 3 → ℝ) → Fin 2 → ℂ}
    (θ : (Fin 3 → ℝ) → ℝ) (x : Fin 3 → ℝ) (j : Fin 3) :
    pauliB m a φ (fun y => (-I * (θ y : ℂ)) • φ y) j x
      = -(θ x / m) * (orbCurrent (fun k => a k x) (φ x) (dJet φ x) j
        + (1 / 2) * antiVec (dSpin (φ x) (dJet φ x)) j) := by
  unfold pauliB
  have e : star (chiF a φ x) ⬝ᵥ (sigma j *ᵥ ((-I * (θ x : ℂ)) • φ x))
      = (-I * (θ x : ℂ)) * zJet (fun k => a k x) (φ x) (dJet φ x) j := by
    simp only [zJet, chiF, mulVec_smul, dotProduct_smul, smul_eq_mul]
  show (1 / m) * (star (chiF a φ x) ⬝ᵥ (sigma j *ᵥ ((-I * (θ x : ℂ)) • φ x))).im = _
  rw [e, Complex.mul_im, ← re_zJet]
  simp
  ring

/-- **The same, with the curl of the spin-density field.** The phase-channel boundary current of the form
`|σ·π φ|²/(2m)` is `-(θ/m)` times the orbital current plus half the curl of the spin density, which has zero
divergence and zero flux through every box and every smooth image of a box. -/
theorem pauli_phase_boundary_field (m : ℝ) (a : Fin 3 → (Fin 3 → ℝ) → ℝ) {φ : (Fin 3 → ℝ) → Fin 2 → ℂ}
    (θ : (Fin 3 → ℝ) → ℝ) (x : Fin 3 → ℝ) (hφ : DifferentiableAt ℝ φ x) (j : Fin 3) :
    pauliB m a φ (fun y => (-I * (θ y : ℂ)) • φ y) j x
      = -(θ x / m) * (orbCurrent (fun k => a k x) (φ x) (dJet φ x) j + (1 / 2) * curl3 (spinF φ) j x) := by
  rw [pauli_phase_boundary, curl3_eq_antiVec]
  simp only [pd_spinF φ x hφ]

/-- **`W` is not divergence free.** For the field `(x + i y, 0)` with no vector potential, `W = -(x, y, 0)` and
`∇·W = -2` at every point: `W` is not an allowed current and not a curl (`witness_not_curl`). -/
theorem pauliW_div_witness (p : Fin 3 → ℝ) :
    div3 (fun k q => pauliW 0 (phiWField q) (dJet phiWField q) k) p = -2 :=
  witness_div p

end QtaimProofs.GammaMCRel
