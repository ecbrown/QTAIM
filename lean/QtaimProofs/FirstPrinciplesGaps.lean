import Mathlib.Basic.Real.Basic
import Mathlib.Basic.Complex.Basic
import Mathlib.Tactic

namespace QtaimProofs.FirstPrinciplesGaps

/-- **FP-21** ($d$-dimensional resolution): In $d \ge 2$ spatial dimensions, the virial pin
$\alpha_d^{\mathrm{virial}} = 1/(d-1)$ and the conformal pin $4\xi_d = (d-2)/(d-1)$ coincide
if and only if $d = 3$. -/
theorem yamabe_virial_agree_iff_dim3 (d : ℕ) (hd : 2 ≤ d) :
    (1 : ℝ) / ((d : ℝ) - 1) = ((d : ℝ) - 2) / ((d : ℝ) - 1) ↔ d = 3 := by
  have hne : (d : ℝ) - 1 ≠ 0 := by
    have : (2 : ℝ) ≤ (d : ℝ) := by exact_mod_cast hd
    linarith
  constructor
  · intro h
    have hmul := congrArg (fun x => x * ((d : ℝ) - 1)) h
    field_simp [hne] at hmul
    have h3 : (d : ℝ) = 3 := by linarith
    exact_mod_cast h3
  · rintro rfl
    norm_num

/-- **FP-02** (pointwise $U(1)$ gauge invariance of $\rho$): multiplying a complex amplitude
by a unit-modulus phase $e^{i\theta}$ leaves $|\psi|^2$ invariant. -/
theorem gauge_invariance_normSq (ψ : ℂ) (θ : ℝ) :
    Complex.normSq (Complex.exp (↑θ * Complex.I) * ψ) = Complex.normSq ψ := by
  rw [map_mul, Complex.normSq_eq_norm_sq, Complex.norm_exp_ofReal_mul_I, one_pow, one_mul]

/-- **FP-27** (closed-population tube): if the rate of change of regional population equals
the negative boundary flux and the boundary flux vanishes, the population is constant. -/
theorem closed_population_of_zero_flux (dN_dt flux : ℝ)
    (h_cont : dN_dt = -flux) (h_zero : flux = 0) : dN_dt = 0 := by
  linarith

/-- **FP-31** (cap difference): if a divergence-free current satisfies
$\mathrm{cap}_2 - \mathrm{cap}_1 + \mathrm{tube} = 0$, then $\mathrm{tube} = \mathrm{cap}_1 - \mathrm{cap}_2$. -/
theorem mag_current_flux_eq_cap_diff (cap1 cap2 tube : ℝ)
    (h_div : cap2 - cap1 + tube = 0) : tube = cap1 - cap2 := by
  linarith

/-- **FP-26** (first-order Dirac amplitude cancellation): in the boundary variation
$\frac{i\hbar c}{2}[(\varepsilon - \frac{i}{\hbar}\alpha) - (\varepsilon + \frac{i}{\hbar}\alpha)]$,
the $\varepsilon$ coefficient cancels identically, leaving $\alpha c$. -/
theorem dirac_first_order_amplitude_cancels (hbar c eps alpha : ℝ) (hh : hbar ≠ 0) :
    (Complex.I * ↑hbar * ↑c / 2) *
      ((↑eps - Complex.I / ↑hbar * ↑alpha) - (↑eps + Complex.I / ↑hbar * ↑alpha)) =
      ↑(alpha * c) := by
  have hhC : (hbar : ℂ) ≠ 0 := Complex.ofReal_ne_zero.mpr hh
  field_simp [hhC]
  ring_nf
  rw [Complex.I_sq]
  push_cast
  ring

/-- **FP-29** (when $\rho_u$ and $\rho_{\mathrm{prop}}$ coincide): if $\mathbf{J} = 0$ so $|\mathbf{J}|^2 = 0$,
then $J_0^2 - |\mathbf{J}|^2 = J_0^2$. -/
theorem density_coincides_when_current_vanishes (J0 Jsq : ℝ) (hJ : Jsq = 0) :
    J0 ^ 2 - Jsq = J0 ^ 2 := by
  linarith

/-- **FP-32** (dynamical Maxwell field): $\mathcal{L}_{\mathrm{EM}} = (E^2 - B^2)/(8\pi)$
is nonzero whenever $E^2 \neq B^2$. -/
theorem maxwell_lagrangian_nonzero_of_nonnull (E2 B2 pi : ℝ) (hpi : pi ≠ 0) (hne : E2 ≠ B2) :
    (E2 - B2) / (8 * pi) ≠ 0 := by
  apply div_ne_zero
  · exact sub_ne_zero.mpr hne
  · exact mul_ne_zero (by norm_num) hpi

/-- **FP-33** (Maxwell stress invertibility): $(E^2 - B^2)^2 + 4(\mathbf{E}\cdot\mathbf{B})^2 > 0$
whenever the field is non-null ($E^2 \neq B^2$ or $\mathbf{E}\cdot\mathbf{B} \neq 0$). -/
theorem maxwell_stress_invariant_pos (E2 B2 EB : ℝ) (h : E2 ≠ B2 ∨ EB ≠ 0) :
    0 < (E2 - B2) ^ 2 + 4 * EB ^ 2 := by
  rcases h with hne | hEB
  · have h1 : 0 < (E2 - B2) ^ 2 := sq_pos_of_ne_zero (sub_ne_zero.mpr hne)
    have h2 : 0 ≤ 4 * EB ^ 2 := by positivity
    linarith
  · have h1 : 0 ≤ (E2 - B2) ^ 2 := sq_nonneg _
    have h2 : 0 < 4 * EB ^ 2 := by positivity
    linarith

/-- **FP-36** (monotone rescaling preserves zero-flux): if $f'(\rho) \neq 0$, then
$f'(\rho)(\nabla\rho \cdot \mathbf{n}) = 0 \iff \nabla\rho \cdot \mathbf{n} = 0$. -/
theorem monotone_rescaling_same_zero_flux (f_prime grad_dot_n : ℝ) (hf : f_prime ≠ 0) :
    f_prime * grad_dot_n = 0 ↔ grad_dot_n = 0 := by
  constructor
  · intro h
    exact (mul_eq_zero.mp h).resolve_left hf
  · intro h
    rw [h, mul_zero]

end QtaimProofs.FirstPrinciplesGaps
