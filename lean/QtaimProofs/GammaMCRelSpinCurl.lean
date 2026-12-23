/-
The curl of a field has no net flux: boxes and smooth images of boxes (loose end L3 of the register for `Gamma_MC^rel`).

The spin-magnetization part of the Pauli and Gordon currents is the curl of a vector field (the spin density, times a
constant). The curl of a twice continuously differentiable field `M` of three-space has divergence zero at every point
(`AimRelativisticSurface.div3_curl3_eq_zero`, which this file uses), and so, by Gauss' theorem on a box
(`OpenAtom.box_gauss`), the outward flux of `∇ × M` through the faces of every box is zero
(`boxFlux_curl_eq_zero`). For a twice continuously differentiable map `Φ` of a box, the pulled-back flux of `(∇ × M) ∘ Φ`
through the faces of the box is zero as well (`image_flux_curl_eq_zero`, from `OpenAtom.image_gauss_pulled`), and, when
`Φ` is injective with a Jacobian determinant that is not negative, the integral of the divergence over the image set
(`image_gauss`) agrees with that.

This is the formal content of classing the spin-magnetization current as an allowed current: it can cross a surface
locally, but it adds nothing to the net flux through the boundary of any such region. It is not shown for a curved
boundary that is not the image of a box.
-/
import QtaimProofs.AimRelativisticSurface
import QtaimProofs.OpenAtomBoxImage

open MeasureTheory Set
open QtaimProofs.Aim QtaimProofs.Core

namespace QtaimProofs.GammaMCRel

/-- The curl of a field `M` of three-space as a vector-valued function of the point. -/
noncomputable def curlField (M : Fin 3 → (Fin 3 → ℝ) → ℝ) : (Fin 3 → ℝ) → (Fin 3 → ℝ) :=
  fun x i => curl3 M i x

theorem contDiff_curl3_component {M : Fin 3 → (Fin 3 → ℝ) → ℝ} (hM : ∀ i, ContDiff ℝ 2 (M i)) (i : Fin 3) :
    ContDiff ℝ 1 (curl3 M i) :=
  contDiff_pi.1 (contDiff_curl3 hM) i

/-- The divergence of `OpenAtom` (a sum of components of the derivative of a vector-valued function) is that of `Aim`
(a sum of partial derivatives of components), for differentiable components. -/
theorem divg_eq_div3 (V : Fin 3 → (Fin 3 → ℝ) → ℝ) (x : Fin 3 → ℝ) (hV : ∀ i, DifferentiableAt ℝ (V i) x) :
    OpenAtom.divg (fun y i => V i y) x = div3 V x := by
  unfold OpenAtom.divg div3
  refine Finset.sum_congr rfl fun k _ => ?_
  rw [fderiv_pi hV]
  rfl

/-- **The curl of a twice continuously differentiable field is divergence free at every point**, in the form of
`OpenAtom.divg`. -/
theorem divg_curlField_eq_zero {M : Fin 3 → (Fin 3 → ℝ) → ℝ} (hM : ∀ i, ContDiff ℝ 2 (M i)) (x : Fin 3 → ℝ) :
    OpenAtom.divg (curlField M) x = 0 := by
  have h := divg_eq_div3 (curl3 M) x fun i => (contDiff_curl3_component hM i).differentiable one_ne_zero x
  exact h.trans (div3_curl3_eq_zero hM x)

/-- **The flux of a curl through the faces of a box is zero.** -/
theorem boxFlux_curl_eq_zero {M : Fin 3 → (Fin 3 → ℝ) → ℝ} (hM : ∀ i, ContDiff ℝ 2 (M i)) (a b : Fin 3 → ℝ)
    (hab : a ≤ b) : Open.boxFlux a b (curl3 M) = 0 := by
  have g := OpenAtom.box_gauss (curl3 M) (contDiff_curl3_component hM) a b hab
  rw [← g]
  have z : ∀ ξ : Fin 3 → ℝ, ∑ i, partialD i (curl3 M i) ξ = 0 := fun ξ => div3_curl3_eq_zero hM ξ
  simp only [z, integral_zero]

/-- **The pulled-back flux of a curl through the faces of a smooth image of a box is zero.** For a twice continuously
differentiable map `Φ` of the box `[a, b]`, the sum over the faces of the integrals of the pulled-back flux of
`(∇ × M) ∘ Φ` is zero. -/
theorem image_flux_curl_eq_zero {M : Fin 3 → (Fin 3 → ℝ) → ℝ} (hM : ∀ i, ContDiff ℝ 2 (M i))
    {Φ : (Fin 3 → ℝ) → (Fin 3 → ℝ)} (hΦ : ContDiff ℝ 2 Φ) (a b : Fin 3 → ℝ) (hab : a ≤ b) :
    Open.boxFlux a b (OpenAtom.pullFlux Φ (curlField M ∘ Φ)) = 0 := by
  have hw : ContDiff ℝ 1 (curlField M) := contDiff_curl3 hM
  have g := OpenAtom.image_gauss_pulled hΦ hw a b hab
  rw [← g]
  have z : ∀ ξ : Fin 3 → ℝ, OpenAtom.jac Φ ξ * OpenAtom.divg (curlField M) (Φ ξ) = 0 := fun ξ => by
    rw [divg_curlField_eq_zero hM, mul_zero]
  simp only [z, integral_zero]

end QtaimProofs.GammaMCRel
