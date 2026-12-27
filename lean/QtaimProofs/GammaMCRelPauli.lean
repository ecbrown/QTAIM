/-
The Pauli form `|σ·π ψ|²/(2m)` under a real and a phase rescaling (loose end L2 of the register for `Gamma_MC^rel`).

At a point, let `φ` be a two-component spinor, `∂_k φ` its derivatives and `a_k` the real vector potential (with the
sign of `Core.kinMom`, `π_k φ = -i ∂_k φ + a_k φ`), `χ = Σ_k σ_k π_k φ`, and `Z_j = χ† σ_j φ`. A local rescaling
`δφ = ξ φ` changes `|χ|²` by `2 Re (ξ |χ|²)` plus `2 Re (-i ∂_j ξ Z_j)`: the real function `ξ = ε` meets `2 ∂_j ε Im Z_j`
(the amplitude channel) and the phase `ξ = -i α` meets `-2 ∂_j α Re Z_j` (the phase channel).

What is proved here, by the algebra of the Pauli matrices and at every point:

* `re_zJet`: `Re Z_j = Re (φ† π_j φ) + (1/2) (∇ × s)_j` with `s_l = φ† σ_l φ` the spin density. The phase channel is the
  orbital current plus half the curl of the spin density: the spin-magnetization current of the Pauli equation.
* `im_zJet`: `Im Z_j = (1/2) ∂_j ρ + W_j` with `W_j = - antiVec J` and `J_kl = Re ((π_k φ)† σ_l φ)`, the antisymmetric
  part of the spin-current tensor, so `W_k = - ε_{kjl} Re (φ† σ_l π_j φ)` (`pauliW` and `im_zJet_W` of
  `GammaMCRelPauliBoundary`). The amplitude channel is half the gradient of the density plus the spin-current vector
  `W`; **it contains no curl of the spin density.** `W` depends on the vector potential.
* `witness_*`: for `φ = (x + i y, 0)` with no vector potential, `Im Z` is zero at every point while `∇ρ` is not, `W` is
  `-(x, y, 0)` and `∇ × s` is `(2y, -2x, 0)`, so `W` is neither a multiple of the spin curl nor, as a field, divergence
  free (`witness_div`, `witness_not_curl`): `W` is not an allowed current.
* `re_zScalar`, `im_zScalar`: for the component-summed gradient form `|π φ|²`, whose Zeeman companion has no derivative
  of the amplitude, the amplitude channel is exactly `(1/2) ∇ρ` and the phase channel the orbital current.

So for the form `|σ·π φ|²` the real rescaling leaves, besides `(1/2) ∇ρ`, the term `W`, which is not divergence free; its
strict closure condition is `n·(∇ρ + 2 W) = 0`. (`W` scales as `f²` under `φ ↦ f φ`, `pauliW_rescale` of
`GammaMCRelPauliBoundary`: an identity, not a reason to discard it.) The spin curl belongs to the phase channel, where it is the
allowed spin-magnetization current. For the component-summed form the amplitude channel is `(1/2) ∇ρ` alone. That `Z` is the boundary current of the first variation of the form is
`pauli_first_variation` of `GammaMCRelPauliBoundary`. The register's wording of A2 ("gradient plus curl of the spin
density" in the real rescaling) is not what the algebra gives.
Not shown: the field-level identity `|σ·π φ|² = |π φ|² + (Zeeman term) + ∇·W`; curved boundaries.
-/
import QtaimProofs.GammaMCRelSpinCurl
import QtaimProofs.DiracRegionalAction

open Matrix Complex ComplexConjugate
open QtaimProofs.Core QtaimProofs.Aim

namespace QtaimProofs.GammaMCRel

/-- The Pauli matrices `σ_x, σ_y, σ_z`. -/
def sigma : Fin 3 → Matrix (Fin 2) (Fin 2) ℂ := ![!![0, 1; 1, 0], !![0, -I; I, 0], !![1, 0; 0, -1]]

/-- The axial vector of a tensor `J`: the components `J 1 2 - J 2 1`, `J 2 0 - J 0 2` and `J 0 1 - J 1 0`. The curl of
a field `M` is the axial vector of the tensor of its first derivatives. -/
def antiVec (J : Fin 3 → Fin 3 → ℝ) : Fin 3 → ℝ := ![J 1 2 - J 2 1, J 2 0 - J 0 2, J 0 1 - J 1 0]

/-- `π_k φ = -i ∂_k φ + a_k φ` at a point, from the jet `(φ, dφ)` and the real potential values `a`. -/
def piJet (a : Fin 3 → ℝ) (φ : Fin 2 → ℂ) (dφ : Fin 3 → Fin 2 → ℂ) (k : Fin 3) : Fin 2 → ℂ :=
  (-I) • dφ k + (a k : ℂ) • φ

/-- `χ = σ·π φ` at a point. -/
def chiJet (a : Fin 3 → ℝ) (φ : Fin 2 → ℂ) (dφ : Fin 3 → Fin 2 → ℂ) : Fin 2 → ℂ :=
  ∑ k, sigma k *ᵥ piJet a φ dφ k

/-- The complex boundary vector `Z_j = χ† σ_j φ` of the Pauli form. -/
def zJet (a : Fin 3 → ℝ) (φ : Fin 2 → ℂ) (dφ : Fin 3 → Fin 2 → ℂ) (j : Fin 3) : ℂ :=
  star (chiJet a φ dφ) ⬝ᵥ (sigma j *ᵥ φ)

/-- The same vector for the component-summed gradient form: `(π_j φ)† φ`. -/
def zScalar (a : Fin 3 → ℝ) (φ : Fin 2 → ℂ) (dφ : Fin 3 → Fin 2 → ℂ) (j : Fin 3) : ℂ :=
  star (piJet a φ dφ j) ⬝ᵥ φ

/-- `∂_k ρ` from the jet, `2 Re (∂_k φ)† φ`. -/
def dRho (φ : Fin 2 → ℂ) (dφ : Fin 3 → Fin 2 → ℂ) (k : Fin 3) : ℝ := 2 * (star (dφ k) ⬝ᵥ φ).re

/-- `∂_k s_l` from the jet, `2 Re (∂_k φ)† σ_l φ`. -/
def dSpin (φ : Fin 2 → ℂ) (dφ : Fin 3 → Fin 2 → ℂ) (k l : Fin 3) : ℝ :=
  2 * (star (dφ k) ⬝ᵥ (sigma l *ᵥ φ)).re

/-- The orbital current `Re φ† π_k φ`. -/
def orbCurrent (a : Fin 3 → ℝ) (φ : Fin 2 → ℂ) (dφ : Fin 3 → Fin 2 → ℂ) (k : Fin 3) : ℝ :=
  (star φ ⬝ᵥ piJet a φ dφ k).re

/-- The spin-current tensor `J_kl = Re (π_k φ)† σ_l φ`. -/
def spinCur (a : Fin 3 → ℝ) (φ : Fin 2 → ℂ) (dφ : Fin 3 → Fin 2 → ℂ) (k l : Fin 3) : ℝ :=
  (star (piJet a φ dφ k) ⬝ᵥ (sigma l *ᵥ φ)).re

/-- **The phase channel of the Pauli form is the orbital current plus half the curl of the spin density.** -/
theorem re_zJet (a : Fin 3 → ℝ) (φ : Fin 2 → ℂ) (dφ : Fin 3 → Fin 2 → ℂ) (j : Fin 3) :
    (zJet a φ dφ j).re = orbCurrent a φ dφ j + (1 / 2) * antiVec (dSpin φ dφ) j := by
  fin_cases j <;>
  simp [zJet, chiJet, piJet, sigma, orbCurrent, antiVec, dSpin, dotProduct, Matrix.mulVec, Fin.sum_univ_three,
    Fin.sum_univ_two, mul_re, mul_im, add_re, add_im] <;> ring

/-- **The amplitude channel of the Pauli form is half the gradient of the density plus the spin-current term `S`, which
is minus the axial vector of the spin-current tensor.** There is no curl of the spin density in it. -/
theorem im_zJet (a : Fin 3 → ℝ) (φ : Fin 2 → ℂ) (dφ : Fin 3 → Fin 2 → ℂ) (j : Fin 3) :
    (zJet a φ dφ j).im = (1 / 2) * dRho φ dφ j - antiVec (spinCur a φ dφ) j := by
  fin_cases j <;>
  simp [zJet, chiJet, piJet, sigma, spinCur, antiVec, dRho, dotProduct, Matrix.mulVec, Fin.sum_univ_three,
    Fin.sum_univ_two, mul_re, mul_im, add_re, add_im] <;> ring

/-- The phase channel of the component-summed form is the orbital current alone. -/
theorem re_zScalar (a : Fin 3 → ℝ) (φ : Fin 2 → ℂ) (dφ : Fin 3 → Fin 2 → ℂ) (j : Fin 3) :
    (zScalar a φ dφ j).re = orbCurrent a φ dφ j := by
  unfold zScalar orbCurrent
  simp [dotProduct, Fin.sum_univ_two, piJet, mul_re, mul_im]
  ring

/-- The amplitude channel of the component-summed form is exactly half the gradient of the density. -/
theorem im_zScalar (a : Fin 3 → ℝ) (φ : Fin 2 → ℂ) (dφ : Fin 3 → Fin 2 → ℂ) (j : Fin 3) :
    (zScalar a φ dφ j).im = (1 / 2) * dRho φ dφ j := by
  unfold zScalar dRho
  simp [dotProduct, Fin.sum_univ_two, piJet, mul_re, mul_im]
  ring

/-! ### A state for which the amplitude channel of `|σ·π φ|²` is zero while the density has a slope -/

/-- The spinor `(x + i y, 0)` at the point `(x, y, ·)`. -/
def phiW (x y : ℝ) : Fin 2 → ℂ := ![(x : ℂ) + (y : ℂ) * I, 0]

/-- The derivatives of the spinor field `p ↦ (p₀ + i p₁, 0)`: constant. -/
def dphiW : Fin 3 → Fin 2 → ℂ := ![![1, 0], ![I, 0], ![0, 0]]

/-- **The amplitude channel of `|σ·π φ|²` vanishes at every point of the state `φ = (x + i y, 0)`** with no vector
potential, whatever the point. -/
theorem witness_amplitude_zero (x y : ℝ) (j : Fin 3) : (zJet 0 (phiW x y) dphiW j).im = 0 := by
  rw [im_zJet]
  fin_cases j <;>
  simp [phiW, dphiW, dRho, spinCur, piJet, antiVec, sigma, dotProduct, Matrix.mulVec, Fin.sum_univ_two, mul_re,
    mul_im]

/-- The density of the same state has the slope `(2x, 2y, 0)`. -/
theorem witness_dRho (x y : ℝ) : dRho (phiW x y) dphiW 0 = 2 * x ∧ dRho (phiW x y) dphiW 1 = 2 * y
    ∧ dRho (phiW x y) dphiW 2 = 0 := by
  refine ⟨?_, ?_, ?_⟩ <;>
  simp [phiW, dphiW, dRho, dotProduct, Fin.sum_univ_two, mul_re, mul_im]

/-- The axial vector of the spin-current tensor of the state is `(x, y, 0)`, so that `S = (-x, -y, 0)`. -/
theorem witness_spinCurrent (x y : ℝ) : antiVec (spinCur 0 (phiW x y) dphiW) = ![x, y, 0] := by
  ext j
  fin_cases j <;>
  simp [phiW, dphiW, spinCur, piJet, antiVec, sigma, dotProduct, Matrix.mulVec, Fin.sum_univ_two, mul_re,
    mul_im]

/-- The curl of the spin density of the state is `(2y, -2x, 0)`. -/
theorem witness_curlSpin (x y : ℝ) : antiVec (dSpin (phiW x y) dphiW) = ![2 * y, -(2 * x), 0] := by
  ext j
  fin_cases j <;>
  simp [phiW, dphiW, dSpin, antiVec, sigma, dotProduct, Matrix.mulVec, Fin.sum_univ_two, mul_re, mul_im]

/-! ### Fields: the jets are the derivatives -/

section Fields

/-- The derivatives `∂_k φ` of a spinor field at a point, as a jet. -/
noncomputable def dJet (φ : (Fin 3 → ℝ) → Fin 2 → ℂ) (x : Fin 3 → ℝ) : Fin 3 → Fin 2 → ℂ :=
  fun k => fderiv ℝ φ x (Pi.single k 1)

/-- The number density `ρ = φ† φ` of a spinor field. -/
noncomputable def densityF (φ : (Fin 3 → ℝ) → Fin 2 → ℂ) : (Fin 3 → ℝ) → ℝ :=
  fun x => (star (φ x) ⬝ᵥ φ x).re

/-- The spin density `s_l = φ† σ_l φ` of a spinor field. -/
noncomputable def spinF (φ : (Fin 3 → ℝ) → Fin 2 → ℂ) (l : Fin 3) : (Fin 3 → ℝ) → ℝ :=
  fun x => (star (φ x) ⬝ᵥ (sigma l *ᵥ φ x)).re

/-- The real part of `u† v` is symmetric in `u` and `v`. -/
theorem re_star_dotProduct_comm (u v : Fin 2 → ℂ) : (star u ⬝ᵥ v).re = (star v ⬝ᵥ u).re := by
  simp [dotProduct, Fin.sum_univ_two, mul_re]
  ring

/-- The real part of `u† σ_l v` is symmetric in `u` and `v`: the Pauli matrices are Hermitian. -/
theorem re_star_sigma_comm (l : Fin 3) (u v : Fin 2 → ℂ) :
    (star u ⬝ᵥ (sigma l *ᵥ v)).re = (star v ⬝ᵥ (sigma l *ᵥ u)).re := by
  fin_cases l <;>
  simp [sigma, dotProduct, Matrix.mulVec, Fin.sum_univ_two, mul_re, mul_im] <;> ring

/-- A product rule for `Re (φ† M φ)` with `M` one of the matrices `1`, `σ_l`: its derivative is `2 Re (∂φ)† M φ`. -/
theorem pd_re_bilinear (M : Matrix (Fin 2) (Fin 2) ℂ) (hM : ∀ u v : Fin 2 → ℂ,
    (star u ⬝ᵥ (M *ᵥ v)).re = (star v ⬝ᵥ (M *ᵥ u)).re) (φ : (Fin 3 → ℝ) → Fin 2 → ℂ) (x : Fin 3 → ℝ)
    (hφ : DifferentiableAt ℝ φ x) (k : Fin 3) :
    pd k (fun y => (star (φ y) ⬝ᵥ (M *ᵥ φ y)).re) x = 2 * (star (dJet φ x k) ⬝ᵥ (M *ᵥ φ x)).re := by
  have e : (fun y => (star (φ y) ⬝ᵥ (M *ᵥ φ y)).re)
      = fun y => (diracBar (1 : Matrix (Fin 2) (Fin 2) ℂ) (φ y) ⬝ᵥ (M *ᵥ φ y)).re := by
    funext y
    simp [diracBar]
  have hp := Action.fderiv_pair (1 : Matrix (Fin 2) (Fin 2) ℂ) M φ φ x (Pi.single k 1) hφ hφ
  rw [e, pd_re hp.1 k]
  unfold pd
  rw [hp.2]
  simp only [diracBar, Matrix.vecMul_one, add_re]
  have := hM (fderiv ℝ φ x (Pi.single k 1)) (φ x)
  unfold dJet
  linarith

theorem pd_densityF (φ : (Fin 3 → ℝ) → Fin 2 → ℂ) (x : Fin 3 → ℝ) (hφ : DifferentiableAt ℝ φ x) (k : Fin 3) :
    pd k (densityF φ) x = dRho (φ x) (dJet φ x) k := by
  have h := pd_re_bilinear 1 (fun u v => by simpa using re_star_dotProduct_comm u v) φ x hφ k
  have e : densityF φ = fun y => (star (φ y) ⬝ᵥ ((1 : Matrix (Fin 2) (Fin 2) ℂ) *ᵥ φ y)).re := by
    funext y
    simp [densityF]
  rw [e, h]
  simp [dRho]

theorem pd_spinF (φ : (Fin 3 → ℝ) → Fin 2 → ℂ) (x : Fin 3 → ℝ) (hφ : DifferentiableAt ℝ φ x) (k l : Fin 3) :
    pd k (spinF φ l) x = dSpin (φ x) (dJet φ x) k l :=
  pd_re_bilinear (sigma l) (re_star_sigma_comm l) φ x hφ k

/-- `Z_j` of a field at a point, from the vector potential values and the derivatives of the field there. -/
noncomputable def zField (a : Fin 3 → (Fin 3 → ℝ) → ℝ) (φ : (Fin 3 → ℝ) → Fin 2 → ℂ) (x : Fin 3 → ℝ)
    (j : Fin 3) : ℂ :=
  zJet (fun k => a k x) (φ x) (dJet φ x) j

/-- The curl is the axial vector of the tensor of first derivatives. -/
theorem curl3_eq_antiVec (M : Fin 3 → (Fin 3 → ℝ) → ℝ) (x : Fin 3 → ℝ) (j : Fin 3) :
    curl3 M j x = antiVec (fun k l => pd k (M l) x) j := by
  fin_cases j <;> rfl

/-- **The phase channel of the Pauli form, for a spinor field**: the orbital current plus half the curl of the spin
density field. -/
theorem phase_channel_field (a : Fin 3 → (Fin 3 → ℝ) → ℝ) (φ : (Fin 3 → ℝ) → Fin 2 → ℂ) (x : Fin 3 → ℝ)
    (hφ : DifferentiableAt ℝ φ x) (j : Fin 3) :
    (zField a φ x j).re = orbCurrent (fun k => a k x) (φ x) (dJet φ x) j + (1 / 2) * curl3 (spinF φ) j x := by
  unfold zField
  rw [re_zJet, curl3_eq_antiVec]
  simp only [pd_spinF φ x hφ]

/-- **The amplitude channel of the Pauli form, for a spinor field**: half the gradient of the density field, minus the
axial vector of the spin-current tensor. -/
theorem amplitude_channel_field (a : Fin 3 → (Fin 3 → ℝ) → ℝ) (φ : (Fin 3 → ℝ) → Fin 2 → ℂ) (x : Fin 3 → ℝ)
    (hφ : DifferentiableAt ℝ φ x) (j : Fin 3) :
    (zField a φ x j).im
      = (1 / 2) * pd j (densityF φ) x - antiVec (spinCur (fun k => a k x) (φ x) (dJet φ x)) j := by
  unfold zField
  rw [im_zJet, pd_densityF φ x hφ]

theorem contDiff_spinF (φ : (Fin 3 → ℝ) → Fin 2 → ℂ) (hφ : ContDiff ℝ 2 φ) (l : Fin 3) :
    ContDiff ℝ 2 (spinF φ l) := by
  have hc : ∀ i, ContDiff ℝ 2 (fun y => φ y i) := fun i => contDiff_pi.1 hφ i
  have h : ContDiff ℝ 2 (fun y => star (φ y) ⬝ᵥ (sigma l *ᵥ φ y)) := by
    simp only [dotProduct, Matrix.mulVec, Pi.star_apply]
    refine ContDiff.sum fun i _ => ?_
    refine ContDiff.mul ?_ (ContDiff.sum fun j _ => contDiff_const.mul (hc j))
    exact conjCLE.toContinuousLinearMap.contDiff.comp (hc i)
  exact reCLM.contDiff.comp h

/-- **The spin-magnetization current of a spinor field has zero flux through the faces of every box.** -/
theorem spinMagnetization_boxFlux_eq_zero (φ : (Fin 3 → ℝ) → Fin 2 → ℂ) (hφ : ContDiff ℝ 2 φ)
    (a b : Fin 3 → ℝ) (hab : a ≤ b) : Open.boxFlux a b (curl3 (spinF φ)) = 0 :=
  boxFlux_curl_eq_zero (fun l => contDiff_spinF φ hφ l) a b hab

/-- **The same for a smooth image of a box**, pulled back to the box. -/
theorem spinMagnetization_imageFlux_eq_zero (φ : (Fin 3 → ℝ) → Fin 2 → ℂ) (hφ : ContDiff ℝ 2 φ)
    {Φ : (Fin 3 → ℝ) → (Fin 3 → ℝ)} (hΦ : ContDiff ℝ 2 Φ) (a b : Fin 3 → ℝ) (hab : a ≤ b) :
    Open.boxFlux a b (OpenAtom.pullFlux Φ (curlField (spinF φ) ∘ Φ)) = 0 :=
  image_flux_curl_eq_zero (fun l => contDiff_spinF φ hφ l) hΦ a b hab

/-- The spinor field `p ↦ (p₀ + i p₁, 0)`. -/
def phiWField : (Fin 3 → ℝ) → Fin 2 → ℂ := fun p => phiW (p 0) (p 1)

theorem hasFDerivAt_phiWField (p : Fin 3 → ℝ) :
    HasFDerivAt phiWField (ContinuousLinearMap.pi ![Complex.ofRealCLM.comp (ContinuousLinearMap.proj 0)
      + (I : ℂ) • Complex.ofRealCLM.comp (ContinuousLinearMap.proj 1), 0]) p := by
  rw [hasFDerivAt_pi']
  intro i
  fin_cases i
  · have h0 := Complex.ofRealCLM.hasFDerivAt.comp p (hasFDerivAt_apply (𝕜 := ℝ) (0 : Fin 3) p)
    have h1 := Complex.ofRealCLM.hasFDerivAt.comp p (hasFDerivAt_apply (𝕜 := ℝ) (1 : Fin 3) p)
    have h := h0.add (h1.mul_const (I : ℂ))
    convert h using 1
    · ext v
      simp [phiWField, phiW, mul_comm]
    · ext v
      simp
  · simp [phiWField, phiW]
    exact hasFDerivAt_const _ _

theorem dJet_phiWField (p : Fin 3 → ℝ) : dJet phiWField p = dphiW := by
  funext k
  unfold dJet
  rw [(hasFDerivAt_phiWField p).fderiv]
  fin_cases k <;> ext i <;> fin_cases i <;> simp [dphiW]

/-- The spin-current term `S = -(axial vector of the spin-current tensor)` of the field `p ↦ (p₀ + i p₁, 0)` with no
vector potential, as a field. -/
noncomputable def sWitness : Fin 3 → (Fin 3 → ℝ) → ℝ :=
  fun k q => -(antiVec (spinCur 0 (phiWField q) (dJet phiWField q)) k)

/-- `S = -(p₀, p₁, 0)` for that field. -/
theorem sWitness_eq (k : Fin 3) (q : Fin 3 → ℝ) : sWitness k q = -(![q 0, q 1, 0] k) := by
  unfold sWitness
  rw [dJet_phiWField, show phiWField q = phiW (q 0) (q 1) from rfl, witness_spinCurrent]

/-- **The spin-current term `S` is not divergence free.** For the field `p ↦ (p₀ + i p₁, 0)` its divergence is `-2` at
every point. -/
theorem witness_div (p : Fin 3 → ℝ) : div3 sWitness p = -2 := by
  have h0 : sWitness 0 = fun q : Fin 3 → ℝ => -(q 0) := funext fun q => by rw [sWitness_eq]; rfl
  have h1 : sWitness 1 = fun q : Fin 3 → ℝ => -(q 1) := funext fun q => by rw [sWitness_eq]; rfl
  have h2 : sWitness 2 = fun _ : Fin 3 → ℝ => (0 : ℝ) := funext fun q => by rw [sWitness_eq]; simp
  have c : ∀ j : Fin 3, pd j (fun q : Fin 3 → ℝ => -(q j)) p = -1 := by
    intro j
    unfold pd
    rw [((hasFDerivAt_apply (𝕜 := ℝ) j p).fun_neg).fderiv]
    simp
  unfold div3
  rw [Fin.sum_univ_three, h0, h1, h2, c 0, c 1]
  simp [pd]
  norm_num

/-- **The spin-current term `S` of the Pauli form is not the curl of any twice continuously differentiable field**,
so it is not a spin-magnetization current: the divergence of a curl is zero, that of `S` is not. -/
theorem witness_not_curl : ¬ ∃ M : Fin 3 → (Fin 3 → ℝ) → ℝ, (∀ i, ContDiff ℝ 2 (M i)) ∧ sWitness = curl3 M := by
  rintro ⟨M, hM, h⟩
  have h1 := div3_curl3_eq_zero hM 0
  rw [← h, witness_div] at h1
  norm_num at h1

end Fields

end QtaimProofs.GammaMCRel
