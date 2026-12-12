import Mathlib.Analysis.InnerProductSpace.Basic
import Mathlib.Tactic.Linarith

open scoped ComplexInnerProductSpace

namespace QtaimProofs

/-- **Non-Abelian gauge cancellation.** For any Hermitian gauge connection component `A`
(`inner ℂ (A u) (v) = inner ℂ (u) (A v)`, representing `𝒜_μ = g_a A_μ^a T^a` in any unitary representation
of a compact gauge group) and covariant derivative `D_μ Φ = Φ' - i A Φ`, the gauge potential
cancels identically from `inner ℂ (Φ) (D_μ Φ) + inner ℂ (D_μ Φ) (Φ)`. -/
theorem nonabelian_gauge_cancels
    {V : Type*} [NormedAddCommGroup V] [InnerProductSpace ℂ V]
    (A : V →ₗ[ℂ] V) (hA : ∀ u v : V, inner ℂ (A u) (v) = inner ℂ (u) (A v))
    (Φ Φ' : V) :
    inner ℂ (Φ) (Φ' - Complex.I • A Φ) + inner ℂ (Φ' - Complex.I • A Φ) (Φ) =
      inner ℂ (Φ) (Φ') + inner ℂ (Φ') (Φ) := by
  have hI : (starRingEnd ℂ) Complex.I = -Complex.I := by
    apply Complex.ext <;> simp
  rw [inner_sub_right, inner_sub_left, inner_smul_right, inner_smul_left, hI, hA Φ Φ]
  ring

/-- **The non-Abelian amplitude channel (K3).** Under a local real rescaling `δΦ = ε Φ`,
every Hermitian non-Abelian gauge field drops out of the second-order boundary integrand
`inner ℂ (δΦ) (D_μ Φ) + inner ℂ (D_μ Φ) (δΦ)`, leaving `2 ε Reinner ℂ (Φ) (Φ') = ε ∂_μ(‖Φ‖²)`. -/
theorem nonabelian_scaling_channel
    {V : Type*} [NormedAddCommGroup V] [InnerProductSpace ℂ V]
    (A : V →ₗ[ℂ] V) (hA : ∀ u v : V, inner ℂ (A u) (v) = inner ℂ (u) (A v))
    (ε : ℝ) (Φ Φ' : V) :
    inner ℂ ((ε : ℂ) • Φ) (Φ' - Complex.I • A Φ) +
      inner ℂ (Φ' - Complex.I • A Φ) ((ε : ℂ) • Φ) =
      ((2 * ε * (inner ℂ (Φ) (Φ')).re : ℝ) : ℂ) := by
  have hε : (starRingEnd ℂ) (ε : ℂ) = (ε : ℂ) := by
    apply Complex.ext <;> simp
  rw [inner_smul_left, inner_smul_right, hε, ← mul_add,
    nonabelian_gauge_cancels A hA Φ Φ']
  have hre : inner ℂ (Φ) (Φ') + inner ℂ (Φ') (Φ) = ((2 * (inner ℂ (Φ) (Φ')).re : ℝ) : ℂ) := by
    rw [← inner_conj_symm Φ' Φ]
    apply Complex.ext <;> simp only [Complex.add_re, Complex.add_im, Complex.ofReal_re, Complex.ofReal_im, Complex.mul_re, Complex.mul_im, Complex.conj_re, Complex.conj_im, Complex.I_re, Complex.I_im, Complex.neg_re, Complex.neg_im] <;> ring
  rw [hre]
  push_cast
  ring

/-- **Non-Abelian gauge invariance of the modulus density.** Any local Hermitian generator
`T = θ^a(x) T^a` acting via `δΦ = -i T Φ` leaves `ρ = inner ℂ (Φ) (Φ)` pointwise invariant. -/
theorem nonabelian_gauge_preserves_density
    {V : Type*} [NormedAddCommGroup V] [InnerProductSpace ℂ V]
    (T : V →ₗ[ℂ] V) (hT : ∀ u v : V, inner ℂ (T u) (v) = inner ℂ (u) (T v)) (Φ : V) :
    inner ℂ ((-Complex.I) • T Φ) (Φ) + inner ℂ (Φ) ((-Complex.I) • T Φ) = 0 := by
  have hI : (starRingEnd ℂ) (-Complex.I) = Complex.I := by
    apply Complex.ext <;> simp
  rw [inner_smul_left, inner_smul_right, hI, hT Φ Φ]
  ring

/-- **The non-Abelian gauge/phase channel.** For `δΦ = -i T Φ`, the boundary integrand is
`-2 Iminner ℂ (T Φ) (D_μ Φ)`, the covariant Yang-Mills Noether current along generator `T`. -/
theorem nonabelian_gauge_channel
    {V : Type*} [NormedAddCommGroup V] [InnerProductSpace ℂ V]
    (T : V →ₗ[ℂ] V) (Φ DΦ : V) :
    inner ℂ ((-Complex.I) • T Φ) (DΦ) + inner ℂ (DΦ) ((-Complex.I) • T Φ) =
      ((-(2 * (inner ℂ (T Φ) (DΦ)).im) : ℝ) : ℂ) := by
  have hI : (starRingEnd ℂ) (-Complex.I) = Complex.I := by
    apply Complex.ext <;> simp
  rw [inner_smul_left, inner_smul_right, hI, ← inner_conj_symm DΦ (T Φ)]
  apply Complex.ext <;> simp only [Complex.add_re, Complex.add_im, Complex.ofReal_re, Complex.ofReal_im, Complex.mul_re, Complex.mul_im, Complex.conj_re, Complex.conj_im, Complex.I_re, Complex.I_im, Complex.neg_re, Complex.neg_im] <;> ring

end QtaimProofs
