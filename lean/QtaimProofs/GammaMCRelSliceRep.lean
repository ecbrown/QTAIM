/-
The slice representative `L_J = L_H + ∂_i Z^i` of the first-order Dirac action (loose end L9 of the register for
`Gamma_MC^rel`), with `ħ` (`hbar`) and `c` explicit.

Hamiltonian form in the standard representation: `π_k = -i ħ ∂_k - q A_k`, the Dirac residual
`R = i ħ ∂_t ψ - q φ ψ - c α·π ψ - m c² β ψ` (`diracResid`), the number density `J⁰ = ψ†ψ` and the number current
`j = c ψ† α ψ`. The first-order density is `L_H = Re ψ† R`, and the slice vector is
`Z^i = -(ħ c / 2) ψ̄ σ^{0i} ψ + (ħ / 2m) W_i`, `W = Re ψ† (Σ × π) ψ` (`zRep`).

* `zRep_eq` (**the off-shell identity**): for every `ψ`, `∂_t ψ`, `∂_k ψ`, every `φ` and `A`,
  `Z^i = -(ħ² / 4m) (∂_i J⁰ + c⁻² ∂_t j^i) + (ħ / 2mc) Im (ψ† α_i R)`, with `∂_i J⁰ = 2 Re ψ† ∂_i ψ` (`dJ0`) and
  `∂_t j^i = 2 c Re ψ† α_i ∂_t ψ` (`dtj`). The potentials cancel. The algebra of `R` without divisions is `im_alpha_resid`
  (`α_i α_k = δ_ik + i ε_ikl Σ_l`, `α_i β = -β α_i`); `zRep_eq` is that lemma and a rational identity. For an approximate state
  the term in `R` is the audit diagnostic (`two_zRep_audit`).
* `zRep_rescale`, `sliceZ_rescale`, `hasDerivAt_sliceZ_variation` (**`δZ = 2 ε Z`**): under the common real rescaling
  `ψ ↦ f ψ`, `Z ↦ f² Z` with no derivative of `f` (the only candidate term has the factor `ψ† Σ ψ`, which is real), so the
  first variation of `Z` is `2 ε Z`; the boundary current of `L_J` is `2 ε Z^i` (the first-order density `L_H` has none:
  `GammaMCRelDirac`).
* `two_zRep_on_shell`, `two_zRep_stationary`, `dtj_stationary`: on a solution (`R = 0`) the boundary current is
  `2 ε Z^i = -(ħ² / 2m) ε (∂_i J⁰ + c⁻² ∂_t j^i)`, and for a stationary state (`∂_t ψ = -(i E/ħ) ψ`) it is
  `-(ħ² / 2m) ε ∂_i J⁰`: the gradient coefficient `1/2m`.
* `closure_iff_zeroFlux_J0`, `closure_iff_species_J0` (**strict closure**): for stationary solutions of several species with one
  common `ε`, on a box with `a < b`, the face flux of `ε Σ_s 2 Z_s` vanishes for every `C¹` function `ε` exactly when
  `∇Γ^rel · n = 0` on every face, `Γ^rel = Σ_s (m_e/m_s) J⁰_s`, equivalently `Σ_s (1/m_s) ∂_n J⁰_s = 0`. It is
  `boxFlux_eps_eq_zero_iff` of `GammaMCRelClosure` applied to `Σ_s 2 Z_s = -(ħ²/2m_e) ∇Γ^rel`.

**Status.** These are statements about the **named representative** `L_J`. They are not consequences of K1 to K3: the
representatives with the same action and the same limit `c → ∞` have the closure fields `ρ_L + λ ρ_S` (`λ = 1` is `J⁰`,
`λ = -1` is the `ψ̄ψ` of `L_2`, `GammaMCRelSecondOrder`), and naming `L_J` is a hypothesis of the rank of H5; the verification
note `gamma-mc-rel-rep-verify.md` (confirmed with conditions) and the maintainer's adoption of option (ii) for K3 are not
theorems here. Conditions: the identity of closure uses the field equation (the residual is zero) with a local scalar
potential, `A` inside `π` and density-density couplings; strict closure only (no closure modulo exact terms); stationary states
for the zero-flux form; one common `ε` and the unit coefficient of `∂_i Z_s^i` for every species.

Not shown: that the Euler-Lagrange equation of `L_J` is the Dirac equation (the Euler operator of `∂_i Z^i` vanishes
identically; checked symbolically in the verification note); the regional first variation of `∫ L_J` over a box as a theorem
(the boundary term is `2 ε Z` by the divergence theorem); uniqueness of `Z` in its class; a Lorentz scalar potential, a
current-current term outside `π` or an approximate state beyond the audit identity; curved boundaries.

The conditions C5 to C8 of the verification note are not hypotheses here and are not proved: the positivity of the kinetic term
`K2` is not established (C5); `Z` is a vector of the slice, and the covariance is that of the slice (C6); the fields are `C¹` on
all of three-space with the Dirac equation at every point, so a point nucleus is excluded (C7); `L_J` is of degree two in the
first derivatives, a slice representative of the first-order action and not a first-order Lagrangian (C8).
-/
import QtaimProofs.GammaMCRelClosure
import QtaimProofs.GammaMCRelSecondOrder
import QtaimProofs.GammaMCRelPauliBoundary

open Matrix Complex ComplexConjugate MeasureTheory Set
open QtaimProofs.Core

namespace QtaimProofs.GammaMCRel

/-! ### The matrices of the standard representation -/

/-- The Dirac matrices `α_k = [[0, σ_k], [σ_k, 0]]`. -/
def alphaM : Fin 3 → Matrix (Fin 4) (Fin 4) ℂ :=
  ![!![0, 0, 0, 1; 0, 0, 1, 0; 0, 1, 0, 0; 1, 0, 0, 0],
    !![0, 0, 0, -I; 0, 0, I, 0; 0, -I, 0, 0; I, 0, 0, 0],
    !![0, 0, 1, 0; 0, 0, 0, -1; 1, 0, 0, 0; 0, -1, 0, 0]]

/-- The matrix `β = diag (1, 1, -1, -1)`. -/
def betaM : Matrix (Fin 4) (Fin 4) ℂ := !![1, 0, 0, 0; 0, 1, 0, 0; 0, 0, -1, 0; 0, 0, 0, -1]

/-- The spin matrices `Σ_k = diag (σ_k, σ_k)`. -/
def spinM : Fin 3 → Matrix (Fin 4) (Fin 4) ℂ :=
  ![!![0, 1, 0, 0; 1, 0, 0, 0; 0, 0, 0, 1; 0, 0, 1, 0],
    !![0, -I, 0, 0; I, 0, 0, 0; 0, 0, 0, -I; 0, 0, I, 0],
    !![1, 0, 0, 0; 0, -1, 0, 0; 0, 0, 1, 0; 0, 0, 0, -1]]

/-- `ψ† Σ_j ψ` is real. -/
theorem im_star_spinM_self (j : Fin 3) (ψ : Fin 4 → ℂ) : (star ψ ⬝ᵥ (spinM j *ᵥ ψ)).im = 0 := by
  fin_cases j <;>
  simp [spinM, dotProduct, Matrix.mulVec, Fin.sum_univ_four, mul_re, mul_im] <;> ring

/-- `ψ† α_j ψ` is real. -/
theorem im_star_alphaM_self (j : Fin 3) (ψ : Fin 4 → ℂ) : (star ψ ⬝ᵥ (alphaM j *ᵥ ψ)).im = 0 := by
  fin_cases j <;>
  simp [alphaM, dotProduct, Matrix.mulVec, Fin.sum_univ_four, mul_re, mul_im] <;> ring

/-- The real part of `u† v` is symmetric in `u` and `v`. -/
theorem re_star_dotProduct_comm' {n : Type*} [Fintype n] (u v : n → ℂ) :
    (star u ⬝ᵥ v).re = (star v ⬝ᵥ u).re := by
  unfold dotProduct
  simp only [Pi.star_apply, Complex.star_def, Complex.re_sum, mul_re, conj_re, conj_im]
  exact Finset.sum_congr rfl fun i _ => by ring

/-! ### The vector `Z`, the residual and the identity -/

/-- `π_k ψ = -i ħ ∂_k ψ - q A_k ψ` at a point, from the jet. -/
def piD (hbar q : ℝ) (A : Fin 3 → ℝ) (ψ : Fin 4 → ℂ) (dψ : Fin 3 → Fin 4 → ℂ) (k : Fin 3) : Fin 4 → ℂ :=
  (-(I * (hbar : ℂ))) • dψ k - ((q * A k : ℝ) : ℂ) • ψ

/-- The Dirac residual `R = i ħ ∂_t ψ - q φ ψ - c α·π ψ - m c² β ψ`; with `D_t = ∂_t + (i q/ħ) φ`, `i ħ D_t ψ = i ħ ∂_t ψ - q φ ψ`. -/
def diracResid (hbar c m q φ : ℝ) (A : Fin 3 → ℝ) (ψ ψt : Fin 4 → ℂ) (dψ : Fin 3 → Fin 4 → ℂ) : Fin 4 → ℂ :=
  (I * (hbar : ℂ)) • ψt - ((q * φ : ℝ) : ℂ) • ψ - (c : ℂ) • (∑ k, alphaM k *ᵥ piD hbar q A ψ dψ k)
    - ((m * (c * c) : ℝ) : ℂ) • (betaM *ᵥ ψ)

/-- `∂_i J⁰ = 2 Re ψ† ∂_i ψ` at a point. -/
def dJ0 (ψ : Fin 4 → ℂ) (dψ : Fin 3 → Fin 4 → ℂ) (i : Fin 3) : ℝ := 2 * (star ψ ⬝ᵥ dψ i).re

/-- `∂_t j^i = 2 c Re ψ† α_i ∂_t ψ` at a point, for `j = c ψ† α ψ`. -/
def dtj (c : ℝ) (ψ ψt : Fin 4 → ℂ) (i : Fin 3) : ℝ := 2 * c * (star ψ ⬝ᵥ (alphaM i *ᵥ ψt)).re

/-- The slice vector `Z^i = -(ħ c/2) ψ̄ σ^{0i} ψ + (ħ/2m) W_i` at a point, with `ψ̄ σ^{0i} ψ = i ψ† β α_i ψ` and
`W = Re ψ† (Σ × π) ψ` (`W_i` is the axial vector of the tensor `Re ψ† Σ_j π_k ψ`). -/
noncomputable def zRep (hbar c m q : ℝ) (A : Fin 3 → ℝ) (ψ : Fin 4 → ℂ) (dψ : Fin 3 → Fin 4 → ℂ) (i : Fin 3) : ℝ :=
  -(hbar * c / 2) * (I * (star ψ ⬝ᵥ ((betaM * alphaM i) *ᵥ ψ))).re
    + (hbar / (2 * m)) * antiVec (fun j k => (star ψ ⬝ᵥ (spinM j *ᵥ piD hbar q A ψ dψ k)).re) i

/-- **The algebra of the residual, without divisions.** `Im ψ† α_i R = ħ Re ψ† α_i ∂_t ψ + c ħ Re ψ† ∂_i ψ + c W_i
- m c² Re (i ψ† β α_i ψ)`, with `W = Re ψ† (Σ × π) ψ` (`α_i α_k = δ_ik + i ε_ikl Σ_l` and `α_i β = - β α_i`). -/
theorem im_alpha_resid (hbar c m q φ : ℝ) (A : Fin 3 → ℝ) (ψ ψt : Fin 4 → ℂ) (dψ : Fin 3 → Fin 4 → ℂ) (i : Fin 3) :
    (star ψ ⬝ᵥ (alphaM i *ᵥ diracResid hbar c m q φ A ψ ψt dψ)).im
      = hbar * (star ψ ⬝ᵥ (alphaM i *ᵥ ψt)).re + c * hbar * (star ψ ⬝ᵥ dψ i).re
        + c * antiVec (fun j k => (star ψ ⬝ᵥ (spinM j *ᵥ piD hbar q A ψ dψ k)).re) i
        - m * (c * c) * (I * (star ψ ⬝ᵥ ((betaM * alphaM i) *ᵥ ψ))).re := by
  fin_cases i <;>
  simp [diracResid, piD, antiVec, alphaM, betaM, spinM, dotProduct, Matrix.mulVec, Matrix.mul_apply,
    Matrix.vecHead, Matrix.vecTail, Fin.sum_univ_three, Fin.sum_univ_four, mul_re, mul_im, add_re, add_im, sub_re,
    sub_im] <;> ring

/-- **The off-shell identity.** For every spinor and its first derivatives, every potential values `φ`, `A`:
`Z^i = -(ħ²/4m) (∂_i J⁰ + c⁻² ∂_t j^i) + (ħ/2mc) Im (ψ† α_i R)`. -/
theorem zRep_eq (hbar c m q φ : ℝ) (hm : m ≠ 0) (hc : c ≠ 0) (A : Fin 3 → ℝ) (ψ ψt : Fin 4 → ℂ)
    (dψ : Fin 3 → Fin 4 → ℂ) (i : Fin 3) :
    zRep hbar c m q A ψ dψ i
      = -(hbar ^ 2 / (4 * m)) * (dJ0 ψ dψ i + (1 / c ^ 2) * dtj c ψ ψt i)
        + (hbar / (2 * m * c)) * (star ψ ⬝ᵥ (alphaM i *ᵥ diracResid hbar c m q φ A ψ ψt dψ)).im := by
  rw [im_alpha_resid hbar c m q φ A ψ ψt dψ i]
  unfold zRep dJ0 dtj
  generalize (star ψ ⬝ᵥ (alphaM i *ᵥ ψt)).re = T
  generalize (star ψ ⬝ᵥ dψ i).re = D
  generalize antiVec (fun j k => (star ψ ⬝ᵥ (spinM j *ᵥ piD hbar q A ψ dψ k)).re) i = W
  generalize (I * (star ψ ⬝ᵥ ((betaM * alphaM i) *ᵥ ψ))).re = B
  field_simp
  ring

/-- **The audit form.** Twice `Z^i` is `-(ħ²/2m) (∂_i J⁰ + c⁻² ∂_t j^i)` plus `(ħ/mc) Im (ψ† α_i R)`, linear in the
residual of an approximate state. -/
theorem two_zRep_audit (hbar c m q φ : ℝ) (hm : m ≠ 0) (hc : c ≠ 0) (A : Fin 3 → ℝ) (ψ ψt : Fin 4 → ℂ)
    (dψ : Fin 3 → Fin 4 → ℂ) (i : Fin 3) :
    2 * zRep hbar c m q A ψ dψ i
      = -(hbar ^ 2 / (2 * m)) * (dJ0 ψ dψ i + (1 / c ^ 2) * dtj c ψ ψt i)
        + (hbar / (m * c)) * (star ψ ⬝ᵥ (alphaM i *ᵥ diracResid hbar c m q φ A ψ ψt dψ)).im := by
  linear_combination 2 * zRep_eq hbar c m q φ hm hc A ψ ψt dψ i

/-- **On a solution**: the boundary current of `L_J` under a real rescaling, `2 ε Z^i`, is
`-(ħ²/2m) ε (∂_i J⁰ + c⁻² ∂_t j^i)`. -/
theorem two_zRep_on_shell (hbar c m q φ : ℝ) (hm : m ≠ 0) (hc : c ≠ 0) (A : Fin 3 → ℝ) (ψ ψt : Fin 4 → ℂ)
    (dψ : Fin 3 → Fin 4 → ℂ) (i : Fin 3) (hR : diracResid hbar c m q φ A ψ ψt dψ = 0) :
    2 * zRep hbar c m q A ψ dψ i = -(hbar ^ 2 / (2 * m)) * (dJ0 ψ dψ i + (1 / c ^ 2) * dtj c ψ ψt i) := by
  rw [two_zRep_audit hbar c m q φ hm hc A ψ ψt dψ i, hR]
  simp

/-- The time derivative of a stationary state, `∂_t ψ = -(i E/ħ) ψ`. -/
noncomputable def statT (hbar E : ℝ) (ψ : Fin 4 → ℂ) : Fin 4 → ℂ := (-(I * ((E / hbar : ℝ) : ℂ))) • ψ

/-- **The number current of a stationary state is constant in time**: `∂_t j^i = 0`. -/
theorem dtj_stationary (hbar E c : ℝ) (ψ : Fin 4 → ℂ) (i : Fin 3) : dtj c ψ (statT hbar E ψ) i = 0 := by
  have him := im_star_alphaM_self i ψ
  unfold dtj statT
  rw [Matrix.mulVec_smul, dotProduct_smul, smul_eq_mul]
  generalize star ψ ⬝ᵥ (alphaM i *ᵥ ψ) = z at him ⊢
  generalize E / hbar = ω
  have : (-(I * (ω : ℂ)) * z).re = 0 := by
    simp [Complex.mul_re, Complex.mul_im, him]
  rw [this, mul_zero]

/-- **A stationary solution**: the boundary current is `2 ε Z^i = -(ħ²/2m) ε ∂_i J⁰`, the gradient coefficient `1/2m`. -/
theorem two_zRep_stationary (hbar c m q φ E : ℝ) (hm : m ≠ 0) (hc : c ≠ 0) (A : Fin 3 → ℝ) (ψ : Fin 4 → ℂ)
    (dψ : Fin 3 → Fin 4 → ℂ) (i : Fin 3) (hR : diracResid hbar c m q φ A ψ (statT hbar E ψ) dψ = 0) :
    2 * zRep hbar c m q A ψ dψ i = -(hbar ^ 2 / (2 * m)) * dJ0 ψ dψ i := by
  rw [two_zRep_on_shell hbar c m q φ hm hc A ψ (statT hbar E ψ) dψ i hR, dtj_stationary, mul_zero, add_zero]

/-! ### The rescaling `δZ = 2 ε Z` -/

/-- **`Z` of `f ψ` is `f²` times `Z` of `ψ`**, whatever the gradient of `f`. -/
theorem zRep_rescale (hbar c m q : ℝ) (A : Fin 3 → ℝ) (ψ : Fin 4 → ℂ) (dψ : Fin 3 → Fin 4 → ℂ) (f : ℝ)
    (df : Fin 3 → ℝ) (i : Fin 3) :
    zRep hbar c m q A ((f : ℂ) • ψ) (fun k => (f : ℂ) • dψ k + (df k : ℂ) • ψ) i
      = f ^ 2 * zRep hbar c m q A ψ dψ i := by
  have hsym : ∀ j k : Fin 3,
      (star ((f : ℂ) • ψ) ⬝ᵥ (spinM j *ᵥ piD hbar q A ((f : ℂ) • ψ)
          (fun k => (f : ℂ) • dψ k + (df k : ℂ) • ψ) k)).re
        = f ^ 2 * (star ψ ⬝ᵥ (spinM j *ᵥ piD hbar q A ψ dψ k)).re := by
    intro j k
    have hpi : piD hbar q A ((f : ℂ) • ψ) (fun k => (f : ℂ) • dψ k + (df k : ℂ) • ψ) k
        = (f : ℂ) • piD hbar q A ψ dψ k + (-(I * (hbar : ℂ)) * (df k : ℂ)) • ψ := by
      simp only [piD]
      module
    rw [hpi]
    have hs : star ((f : ℂ) • ψ) ⬝ᵥ (spinM j *ᵥ ((f : ℂ) • piD hbar q A ψ dψ k + (-(I * (hbar : ℂ)) * (df k : ℂ)) • ψ))
        = (f : ℂ) ^ 2 * (star ψ ⬝ᵥ (spinM j *ᵥ piD hbar q A ψ dψ k))
          + (f : ℂ) * (-(I * (hbar : ℂ)) * (df k : ℂ)) * (star ψ ⬝ᵥ (spinM j *ᵥ ψ)) := by
      simp only [star_smul, mulVec_add, mulVec_smul, smul_dotProduct, dotProduct_add,
        dotProduct_smul, smul_eq_mul, Complex.star_def, conj_ofReal]
      ring
    rw [hs]
    have him := im_star_spinM_self j ψ
    generalize star ψ ⬝ᵥ (spinM j *ᵥ ψ) = z at him ⊢
    generalize star ψ ⬝ᵥ (spinM j *ᵥ piD hbar q A ψ dψ k) = w
    have e1 : ((f : ℂ) ^ 2) = ((f ^ 2 : ℝ) : ℂ) := by push_cast; ring
    have e2 : (f : ℂ) * (-(I * (hbar : ℂ)) * (df k : ℂ)) * z = ((f * hbar * df k : ℝ) : ℂ) * (-(I * z)) := by
      push_cast; ring
    rw [e1, e2, Complex.add_re, Complex.re_ofReal_mul, Complex.re_ofReal_mul]
    have e3 : (-(I * z)).re = 0 := by simp [Complex.mul_re, him]
    rw [e3]
    ring
  have hbs : (I * (star ((f : ℂ) • ψ) ⬝ᵥ ((betaM * alphaM i) *ᵥ ((f : ℂ) • ψ)))).re
      = f ^ 2 * (I * (star ψ ⬝ᵥ ((betaM * alphaM i) *ᵥ ψ))).re := by
    have h : star ((f : ℂ) • ψ) ⬝ᵥ ((betaM * alphaM i) *ᵥ ((f : ℂ) • ψ))
        = ((f ^ 2 : ℝ) : ℂ) * (star ψ ⬝ᵥ ((betaM * alphaM i) *ᵥ ψ)) := by
      simp only [star_smul, mulVec_smul, smul_dotProduct, dotProduct_smul, smul_eq_mul, Complex.star_def, conj_ofReal]
      push_cast
      ring
    have h2 : I * (((f ^ 2 : ℝ) : ℂ) * (star ψ ⬝ᵥ ((betaM * alphaM i) *ᵥ ψ)))
        = ((f ^ 2 : ℝ) : ℂ) * (I * (star ψ ⬝ᵥ ((betaM * alphaM i) *ᵥ ψ))) := by ring
    rw [h, h2, Complex.re_ofReal_mul]
  have e : (fun j k : Fin 3 => (star ((f : ℂ) • ψ) ⬝ᵥ (spinM j *ᵥ piD hbar q A ((f : ℂ) • ψ)
          (fun k => (f : ℂ) • dψ k + (df k : ℂ) • ψ) k)).re)
      = fun j k => f ^ 2 * (star ψ ⬝ᵥ (spinM j *ᵥ piD hbar q A ψ dψ k)).re :=
    funext fun j => funext fun k => hsym j k
  unfold zRep
  rw [hbs, e, antiVec_const_mul]
  ring

/-! ### Fields -/

/-- The spatial derivatives of a four-component field on space, as a jet. -/
noncomputable def dJet4 (ψ : Pt 2 → Fin 4 → ℂ) (x : Pt 2) : Fin 3 → Fin 4 → ℂ :=
  fun k => fderiv ℝ ψ x (Pi.single k 1)

/-- The slice vector `Z^i` of a field at a point. -/
noncomputable def sliceZ (hbar c m q : ℝ) (A : Fin 3 → Pt 2 → ℝ) (ψ : Pt 2 → Fin 4 → ℂ) (x : Pt 2) (i : Fin 3) : ℝ :=
  zRep hbar c m q (fun k => A k x) (ψ x) (dJet4 ψ x) i

theorem dJet4_real_smul (ψ : Pt 2 → Fin 4 → ℂ) (g : Pt 2 → ℝ) (x : Pt 2) (hψ : DifferentiableAt ℝ ψ x)
    (hg : DifferentiableAt ℝ g x) (k : Fin 3) :
    dJet4 (fun y => (g y : ℂ) • ψ y) x k = (g x : ℂ) • dJet4 ψ x k + ((pd k g x : ℝ) : ℂ) • ψ x := by
  have h : HasFDerivAt (fun y => (g y : ℂ) • ψ y)
      ((g x : ℂ) • fderiv ℝ ψ x + (Complex.ofRealCLM.comp (fderiv ℝ g x)).smulRight (ψ x)) x :=
    (Complex.ofRealCLM.hasFDerivAt.comp x hg.hasFDerivAt).smul hψ.hasFDerivAt
  unfold dJet4 pd
  rw [h.fderiv]
  simp

/-- **`Z` of the rescaled field is `g²` times `Z`**: at a point, for a real function `g`. -/
theorem sliceZ_rescale (hbar c m q : ℝ) (A : Fin 3 → Pt 2 → ℝ) (ψ : Pt 2 → Fin 4 → ℂ) (g : Pt 2 → ℝ) (x : Pt 2)
    (hψ : DifferentiableAt ℝ ψ x) (hg : DifferentiableAt ℝ g x) (i : Fin 3) :
    sliceZ hbar c m q A (fun y => (g y : ℂ) • ψ y) x i = (g x) ^ 2 * sliceZ hbar c m q A ψ x i := by
  unfold sliceZ
  have e : dJet4 (fun y => (g y : ℂ) • ψ y) x = fun k => (g x : ℂ) • dJet4 ψ x k + ((pd k g x : ℝ) : ℂ) • ψ x :=
    funext fun k => dJet4_real_smul ψ g x hψ hg k
  rw [e]
  exact zRep_rescale hbar c m q (fun k => A k x) (ψ x) (dJet4 ψ x) (g x) (fun k => pd k g x) i

/-- **`δZ = 2 ε Z`**: the derivative at `τ = 0` of `Z[(1 + τ ε) ψ]` is `2 ε Z`, with no derivative of `ε`. -/
theorem hasDerivAt_sliceZ_variation (hbar c m q : ℝ) (A : Fin 3 → Pt 2 → ℝ) (ψ : Pt 2 → Fin 4 → ℂ) (ε : Pt 2 → ℝ)
    (x : Pt 2) (hψ : DifferentiableAt ℝ ψ x) (hε : DifferentiableAt ℝ ε x) (i : Fin 3) :
    HasDerivAt (fun τ : ℝ => sliceZ hbar c m q A (fun y => (((1 + τ * ε y : ℝ)) : ℂ) • ψ y) x i)
      (2 * ε x * sliceZ hbar c m q A ψ x i) 0 := by
  have e : (fun τ : ℝ => sliceZ hbar c m q A (fun y => (((1 + τ * ε y : ℝ)) : ℂ) • ψ y) x i)
      = fun τ : ℝ => sliceZ hbar c m q A ψ x i + (2 * ε x * sliceZ hbar c m q A ψ x i) * τ
          + (ε x ^ 2 * sliceZ hbar c m q A ψ x i) * τ ^ 2 :=
    funext fun τ => by
      have h := sliceZ_rescale hbar c m q A ψ (fun y => 1 + τ * ε y) x hψ ((hε.const_mul τ).const_add 1) i
      refine h.trans ?_
      show (1 + τ * ε x) ^ 2 * sliceZ hbar c m q A ψ x i = _
      ring
  rw [e]
  have h1 : HasDerivAt (fun τ : ℝ => (2 * ε x * sliceZ hbar c m q A ψ x i) * τ)
      (2 * ε x * sliceZ hbar c m q A ψ x i) 0 := by
    simpa using (hasDerivAt_id (0 : ℝ)).const_mul (2 * ε x * sliceZ hbar c m q A ψ x i)
  have h2 : HasDerivAt (fun τ : ℝ => (ε x ^ 2 * sliceZ hbar c m q A ψ x i) * τ ^ 2) 0 0 := by
    simpa using ((hasDerivAt_pow 2 (0 : ℝ)).const_mul (ε x ^ 2 * sliceZ hbar c m q A ψ x i))
  have h3 : HasDerivAt (fun τ : ℝ => sliceZ hbar c m q A ψ x i + (2 * ε x * sliceZ hbar c m q A ψ x i) * τ
      + (ε x ^ 2 * sliceZ hbar c m q A ψ x i) * τ ^ 2) (2 * ε x * sliceZ hbar c m q A ψ x i + 0) 0 :=
    (h1.const_add (sliceZ hbar c m q A ψ x i)).add h2
  rwa [add_zero] at h3

/-! ### Closure on a box -/

theorem contDiff_j0Density {n : WithTop ℕ∞} {ψ : Pt 2 → Fin 4 → ℂ} (hψ : ContDiff ℝ n ψ) :
    ContDiff ℝ n (j0Density ψ) := by
  rw [show j0Density ψ = fun y => ∑ i, normSq (ψ y i) from funext (j0Density_eq ψ)]
  exact ContDiff.sum fun i _ => contDiff_normSq_comp (contDiff_pi.1 hψ i)

/-- The derivative of the density `J⁰ = ψ† ψ` is `dJ0`. -/
theorem pd_j0Density (ψ : Pt 2 → Fin 4 → ℂ) (x : Pt 2) (hψ : DifferentiableAt ℝ ψ x) (k : Fin 3) :
    pd k (j0Density ψ) x = dJ0 (ψ x) (dJet4 ψ x) k := by
  have e : j0Density ψ = fun y => (diracBar (1 : Matrix (Fin 4) (Fin 4) ℂ) (ψ y)
      ⬝ᵥ ((1 : Matrix (Fin 4) (Fin 4) ℂ) *ᵥ ψ y)).re := by
    funext y
    simp [j0Density, diracBar]
  have hp := Action.fderiv_pair (1 : Matrix (Fin 4) (Fin 4) ℂ) (1 : Matrix (Fin 4) (Fin 4) ℂ) ψ ψ x
    (Pi.single k 1) hψ hψ
  rw [e, pd_re hp.1 k]
  unfold pd
  rw [hp.2]
  simp only [diracBar, Matrix.vecMul_one, one_mulVec, add_re]
  unfold dJ0 dJet4
  rw [re_star_dotProduct_comm' (fderiv ℝ ψ x (Pi.single k 1)) (ψ x)]
  ring

/-- **Strict closure for the slice representative, on a box.** Let the species `s` have four-component fields `ψ s`, once
continuously differentiable, masses `m s`, charges `q s`, energies `E s`, one common potential `(φ, A)`, and satisfy the
stationary Dirac equation (`diracResid = 0` with `∂_t ψ = -(i E/ħ) ψ`). On a box with `a < b`, the face flux of `ε Σ_s 2 Z_s`,
the boundary term of the first variation of `L_J` under one common real rescaling, is zero for every `C¹` function `ε`
exactly when `∇Γ^rel · n = 0` on every face, `Γ^rel = Σ_s (m_e/m_s) J⁰_s`. -/
theorem closure_iff_zeroFlux_J0 {S : Type*} [Fintype S] (hbar c me : ℝ) (hhbar : hbar ≠ 0) (hc : c ≠ 0) (hme : me ≠ 0)
    (m q E : S → ℝ) (hm : ∀ s, m s ≠ 0) (A : Fin 3 → Pt 2 → ℝ) (φ : Pt 2 → ℝ) (ψ : S → Pt 2 → Fin 4 → ℂ)
    (hψ : ∀ s, ContDiff ℝ 1 (ψ s))
    (hR : ∀ s x, diracResid hbar c (m s) (q s) (φ x) (fun k => A k x) (ψ s x) (statT hbar (E s) (ψ s x))
      (dJet4 (ψ s) x) = 0)
    (a b : Pt 2) (hab : ∀ i, a i < b i) :
    (∀ ε : Pt 2 → ℝ, ContDiff ℝ 1 ε →
        Open.boxFlux a b (fun k y => ε y * ∑ s, 2 * sliceZ hbar c (m s) (q s) A (ψ s) y k) = 0)
      ↔ ZeroFluxOnFaces (gammaRel me m ψ) a b := by
  have hΓ : ContDiff ℝ 1 (gammaRel me m ψ) :=
    contDiff_gammaField me m _ (fun s => contDiff_j0Density (hψ s))
  have hV : ∀ (k : Fin 3) (y : Pt 2), ∑ s, 2 * sliceZ hbar c (m s) (q s) A (ψ s) y k
      = -(hbar ^ 2 / (2 * me)) * pd k (gammaRel me m ψ) y := by
    intro k y
    have hd : ∀ s, DifferentiableAt ℝ (j0Density (ψ s)) y := fun s =>
      ((contDiff_j0Density (hψ s)).differentiable one_ne_zero) y
    have e1 : pd k (gammaRel me m ψ) y = ∑ s, (me / m s) * dJ0 (ψ s y) (dJet4 (ψ s) y) k := by
      unfold gammaRel
      rw [pd_gammaField me m (fun s => j0Density (ψ s)) y hd k]
      exact Finset.sum_congr rfl fun s _ => by
        rw [pd_j0Density (ψ s) y (((hψ s).differentiable one_ne_zero) y) k]
    have e2 : ∀ s, 2 * sliceZ hbar c (m s) (q s) A (ψ s) y k
        = -(hbar ^ 2 / (2 * m s)) * dJ0 (ψ s y) (dJet4 (ψ s) y) k := fun s =>
      two_zRep_stationary hbar c (m s) (q s) (φ y) (E s) (hm s) hc (fun j => A j y) (ψ s y) (dJet4 (ψ s) y) k
        (hR s y)
    rw [e1, Finset.mul_sum]
    refine Finset.sum_congr rfl fun s _ => ?_
    rw [e2 s]
    have := hm s
    field_simp
  have hc0 : -(hbar ^ 2 / (2 * me)) ≠ 0 :=
    neg_ne_zero.2 (div_ne_zero (pow_ne_zero 2 hhbar) (mul_ne_zero two_ne_zero hme))
  have hVc : ∀ k, Continuous (fun y => -(hbar ^ 2 / (2 * me)) * pd k (gammaRel me m ψ) y) := fun k =>
    continuous_const.mul ((hΓ.continuous_fderiv one_ne_zero).clm_apply continuous_const)
  have key := boxFlux_eps_eq_zero_iff (fun k y => -(hbar ^ 2 / (2 * me)) * pd k (gammaRel me m ψ) y) hVc a b hab
  have step1 : (∀ ε : Pt 2 → ℝ, ContDiff ℝ 1 ε →
        Open.boxFlux a b (fun k y => ε y * ∑ s, 2 * sliceZ hbar c (m s) (q s) A (ψ s) y k) = 0)
      ↔ (∀ ε : Pt 2 → ℝ, ContDiff ℝ 1 ε →
        Open.boxFlux a b (fun k y => ε y * (-(hbar ^ 2 / (2 * me)) * pd k (gammaRel me m ψ) y)) = 0) := by
    refine forall_congr' fun ε => imp_congr_right fun _ => ?_
    simp only [hV]
  refine step1.trans (key.trans ?_)
  unfold ZeroFluxOnFaces
  refine forall_congr' fun i => forall_congr' fun y => forall_congr' fun hy => ?_
  simp only [mul_eq_zero, hc0, false_or, pd_eq_partialD]

/-- The same, written in the species: `Σ_s (1/m_s) ∂_n J⁰_s = 0` at every face point. -/
theorem closure_iff_species_J0 {S : Type*} [Fintype S] (hbar c me : ℝ) (hhbar : hbar ≠ 0) (hc : c ≠ 0) (hme : me ≠ 0)
    (m q E : S → ℝ) (hm : ∀ s, m s ≠ 0) (A : Fin 3 → Pt 2 → ℝ) (φ : Pt 2 → ℝ) (ψ : S → Pt 2 → Fin 4 → ℂ)
    (hψ : ∀ s, ContDiff ℝ 1 (ψ s))
    (hR : ∀ s x, diracResid hbar c (m s) (q s) (φ x) (fun k => A k x) (ψ s x) (statT hbar (E s) (ψ s x))
      (dJet4 (ψ s) x) = 0)
    (a b : Pt 2) (hab : ∀ i, a i < b i) :
    (∀ ε : Pt 2 → ℝ, ContDiff ℝ 1 ε →
        Open.boxFlux a b (fun k y => ε y * ∑ s, 2 * sliceZ hbar c (m s) (q s) A (ψ s) y k) = 0)
      ↔ ∀ i : Fin 3, ∀ y ∈ Icc (a ∘ i.succAbove) (b ∘ i.succAbove),
          ∑ s, (1 / m s) * partialD i (j0Density (ψ s)) (i.insertNth (a i) y) = 0
          ∧ ∑ s, (1 / m s) * partialD i (j0Density (ψ s)) (i.insertNth (b i) y) = 0 :=
  (closure_iff_zeroFlux_J0 hbar c me hhbar hc hme m q E hm A φ ψ hψ hR a b hab).trans
    (zeroFluxOnFaces_gamma_iff me m hme (fun s => j0Density (ψ s)) (fun s => contDiff_j0Density (hψ s)) a b)

end QtaimProofs.GammaMCRel
