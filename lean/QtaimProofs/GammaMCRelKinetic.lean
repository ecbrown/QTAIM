/-
Species-resolved kinetic energies in a region (loose end L5 of the register for `Gamma_MC^rel`).

For a species of mass `m` with orbitals `ψ_a` and occupations `n_a` (the natural orbitals of its one-particle density
matrix), set `G = (1/m) (1/2) Σ n |π ψ|²`, `K = (1/m) (1/2) Σ n Re (ψ̄ π² ψ)` and `ρ = Σ n |ψ|²`. Then
`K - G = -(1/(4 m)) Δρ` at every point (`speciesK_sub_speciesG`), so the box integral of `K - G` is `-(1/(4 m))` times the
net face flux of `∇ρ` (`integral_speciesK_sub_speciesG`): the Laplacian form and the gradient form of a species differ
by `(1/(4 m))` times the flux of its own density, and the sign is that of `G - K`: `∫(G - K) = +(1/(4 m)) ∮ ∇ρ·n`.
With the weights `1/m` the sum over species is `-(1/(4 m_e))` times the net flux of `∇Γ`, `Γ = Σ_t (m_e/m_t) ρ_t`
(`sum_integral_speciesK_sub_speciesG`), which is zero on a box whose faces carry zero flux of `∇Γ`
(`sum_integral_speciesK_sub_speciesG_eq_zero`). The separate species terms need not vanish: in the explicit example
(`species_kinetic_counterexample`) two species of masses `1` and `2` on a one-dimensional box have `∇Γ·n = 0` at both
end points while the terms of the species are `-1/2` and `+1/2`.

So the species-resolved kinetic energies of a region bounded by a zero-flux surface of `Γ` depend on the form of the
density used (Laplacian or gradient); only their sum over species does not. The gradient form is the one to which the
closure condition is applied (`GammaMCRelSpecies`): its first variation under a common real rescaling has only the
boundary term `(1/2) ε ∂_n ρ`, while that of the Laplacian form is `-(1/2) ρ ∂_n ε` (`hasDerivAt_ckineticK_rescale`,
`integral_laplacianVariation`): no `ε ∂_n ρ` term, and the face flux of `ρ ∇ε`, which cannot vanish for every `ε` when `ρ > 0`
(`laplacian_form_not_closed` of `GammaMCRelClosure`). Also here: the joint-space identity of
`ManyBodyKinetic` for the particles of one species (`jointKineticK_sub_jointKineticG_species`).
Not shown: that the box is a basin; a curved boundary; anything about the many-body marginals of a wave function (the species density `ρ` is taken as
given by natural orbitals).
-/
import QtaimProofs.GammaMCRelSpecies
import QtaimProofs.ManyBodyKinetic

open Complex ComplexConjugate MeasureTheory Set Finset
open QtaimProofs.Core

namespace QtaimProofs.GammaMCRel

section OneBody

variable {n : ℕ} {ι : Type*} [Fintype ι] {S : Type*} [Fintype S]

/-- The gradient-form kinetic density of a species of mass `mt`: `(1/mt) (1/2) Σ n |π ψ|²`. -/
noncomputable def speciesG (mt : ℝ) (c : ℝ) (A : Fin (n + 1) → Pt n → ℝ) (occ : ι → ℝ) (ψ : ι → Pt n → ℂ) :
    Pt n → ℝ :=
  fun x => (1 / mt) * ckineticG c A occ ψ x

/-- The Laplacian-form kinetic density of a species of mass `mt`: `(1/mt) (1/2) Σ n Re (ψ̄ π² ψ)`. -/
noncomputable def speciesK (mt : ℝ) (c : ℝ) (A : Fin (n + 1) → Pt n → ℝ) (occ : ι → ℝ) (ψ : ι → Pt n → ℂ) :
    Pt n → ℝ :=
  fun x => (1 / mt) * ckineticK c A occ ψ x

/-- **`K - G = -(1/(4 m)) Δρ` for one species.** -/
theorem speciesK_sub_speciesG (mt c : ℝ) (A : Fin (n + 1) → Pt n → ℝ) (occ : ι → ℝ) (ψ : ι → Pt n → ℂ) (x : Pt n)
    (hψ : ∀ a, ContDiffAt ℝ 2 (ψ a) x) (hA : ∀ k, DifferentiableAt ℝ (A k) x) :
    speciesK mt c A occ ψ x - speciesG mt c A occ ψ x = -(1 / (4 * mt)) * lap (cdensity occ ψ) x := by
  unfold speciesK speciesG
  rw [← mul_sub, ckineticK_sub_ckineticG c A occ ψ x hψ hA]
  ring

/-- **The box integral of `K - G` of one species is `-(1/(4 m))` times the net face flux of its density.** -/
theorem integral_speciesK_sub_speciesG (mt c : ℝ) (A : Fin (n + 1) → Pt n → ℝ) (occ : ι → ℝ)
    (ψ : ι → Pt n → ℂ) (hψ : ∀ a, ContDiff ℝ 2 (ψ a)) (hA : ∀ k, ContDiff ℝ 1 (A k)) (a b : Pt n) (hab : a ≤ b) :
    ∫ x in Icc a b, (speciesK mt c A occ ψ x - speciesG mt c A occ ψ x)
      = -(1 / (4 * mt)) * Open.boxFlux a b (fun i => partialD i (cdensity occ ψ)) := by
  have e : (fun x => speciesK mt c A occ ψ x - speciesG mt c A occ ψ x)
      = fun x => -(1 / (4 * mt)) * lap (cdensity occ ψ) x :=
    funext fun x => speciesK_sub_speciesG mt c A occ ψ x (fun i => (hψ i).contDiffAt)
      (fun k => (hA k).differentiable one_ne_zero x)
  rw [e, integral_const_mul, integral_lap_eq_flux (contDiff_cdensity occ ψ hψ) a b hab]
  rfl

theorem continuous_speciesG (mt c : ℝ) (A : Fin (n + 1) → Pt n → ℝ) (occ : ι → ℝ) (ψ : ι → Pt n → ℂ)
    (hψ : ∀ a, ContDiff ℝ 2 (ψ a)) (hA : ∀ k, Continuous (A k)) : Continuous (speciesG mt c A occ ψ) :=
  continuous_const.mul (continuous_ckineticG c A occ ψ hψ hA)

theorem continuous_speciesK (mt c : ℝ) (A : Fin (n + 1) → Pt n → ℝ) (occ : ι → ℝ) (ψ : ι → Pt n → ℂ)
    (hψ : ∀ a, ContDiff ℝ 2 (ψ a)) (hA : ∀ k, ContDiff ℝ 1 (A k)) : Continuous (speciesK mt c A occ ψ) := by
  have e : speciesK mt c A occ ψ
      = fun x => -(1 / (4 * mt)) * lap (cdensity occ ψ) x + speciesG mt c A occ ψ x :=
    funext fun x => by
      rw [← speciesK_sub_speciesG mt c A occ ψ x (fun i => (hψ i).contDiffAt)
        (fun k => (hA k).differentiable one_ne_zero x)]
      ring
  rw [e]
  exact (continuous_const.mul (continuous_lap (contDiff_cdensity occ ψ hψ))).add
    (continuous_speciesG mt c A occ ψ hψ (fun k => (hA k).continuous))

/-- **The two forms of the species kinetic energy of a box differ by the flux of its own density.** The difference of
the box integrals of the gradient form and the Laplacian form of one species is `(1/(4 m))` times the net face flux of
`∇ρ`. -/
theorem integral_speciesG_sub_speciesK (mt c : ℝ) (A : Fin (n + 1) → Pt n → ℝ) (occ : ι → ℝ)
    (ψ : ι → Pt n → ℂ) (hψ : ∀ a, ContDiff ℝ 2 (ψ a)) (hA : ∀ k, ContDiff ℝ 1 (A k)) (a b : Pt n) (hab : a ≤ b) :
    (∫ x in Icc a b, speciesG mt c A occ ψ x) - (∫ x in Icc a b, speciesK mt c A occ ψ x)
      = (1 / (4 * mt)) * Open.boxFlux a b (fun i => partialD i (cdensity occ ψ)) := by
  have h := integral_speciesK_sub_speciesG mt c A occ ψ hψ hA a b hab
  rw [integral_sub (continuous_speciesK mt c A occ ψ hψ hA).integrableOn_Icc
    (continuous_speciesG mt c A occ ψ hψ (fun k => (hA k).continuous)).integrableOn_Icc] at h
  linarith

/-- The Laplacian of `Γ` is the weighted sum of the Laplacians of the species densities. -/
theorem lap_gammaField (me : ℝ) (m : S → ℝ) (ρ : S → Pt n → ℝ) (hρ : ∀ t, ContDiff ℝ 2 (ρ t)) (x : Pt n) :
    lap (gammaField me m ρ) x = ∑ t, (me / m t) * lap (ρ t) x := by
  have h1 : ∀ k : Fin (n + 1), pd k (gammaField me m ρ) = fun y => ∑ t, (me / m t) * pd k (ρ t) y := fun k =>
    funext fun y => pd_gammaField me m ρ y (fun t => (hρ t).differentiable (by norm_num) y) k
  have h2 : ∀ k : Fin (n + 1), pd k (pd k (gammaField me m ρ)) x = ∑ t, (me / m t) * pd k (pd k (ρ t)) x := by
    intro k
    rw [h1 k]
    have hd : ∀ t, DifferentiableAt ℝ (pd k (ρ t)) x := fun t =>
      (contDiff_pd (m := 1) (hρ t) (by norm_num) k).differentiable one_ne_zero x
    rw [pd_sum Finset.univ (fun t _ => (hd t).const_mul (me / m t)) k]
    exact Finset.sum_congr rfl fun t _ => pd_const_mul (hd t) (me / m t) k
  change ∑ k, pd k (pd k (gammaField me m ρ)) x = _
  simp only [h2]
  rw [Finset.sum_comm]
  exact Finset.sum_congr rfl fun t _ => (Finset.mul_sum _ _ _).symm

/-- **Summed over species with the weights `1/m`, the box integrals of `K - G` are `-(1/(4 m_e))` times the box
integral of `ΔΓ`.** -/
theorem sum_integral_speciesK_sub_speciesG (c : ℝ) (A : S → Fin (n + 1) → Pt n → ℝ) (occ : S → ι → ℝ)
    (ψ : S → ι → Pt n → ℂ) (me : ℝ) (m : S → ℝ) (hme : me ≠ 0) (hψ : ∀ t a, ContDiff ℝ 2 (ψ t a))
    (hA : ∀ t k, ContDiff ℝ 1 (A t k)) (a b : Pt n) :
    ∑ t, ∫ x in Icc a b, (speciesK (m t) c (A t) (occ t) (ψ t) x - speciesG (m t) c (A t) (occ t) (ψ t) x)
      = -(1 / (4 * me)) * ∫ x in Icc a b, lap (gammaField me m fun t => cdensity (occ t) (ψ t)) x := by
  set ρ : S → Pt n → ℝ := fun t => cdensity (occ t) (ψ t) with hρdef
  have hρ : ∀ t, ContDiff ℝ 2 (ρ t) := fun t => contDiff_cdensity (occ t) (ψ t) (hψ t)
  have e : ∀ t, ∫ x in Icc a b, (speciesK (m t) c (A t) (occ t) (ψ t) x - speciesG (m t) c (A t) (occ t) (ψ t) x)
      = -(1 / (4 * me)) * ((me / m t) * ∫ x in Icc a b, lap (ρ t) x) := by
    intro t
    have e1 : (fun x => speciesK (m t) c (A t) (occ t) (ψ t) x - speciesG (m t) c (A t) (occ t) (ψ t) x)
        = fun x => -(1 / (4 * m t)) * lap (ρ t) x :=
      funext fun x => speciesK_sub_speciesG (m t) c (A t) (occ t) (ψ t) x (fun i => (hψ t i).contDiffAt)
        (fun k => (hA t k).differentiable one_ne_zero x)
    rw [e1, integral_const_mul]
    by_cases ht : m t = 0
    · simp [ht]
    · field_simp
  rw [Finset.sum_congr rfl fun t _ => e t, ← Finset.mul_sum]
  congr 1
  have hlap : ∀ x, lap (gammaField me m ρ) x = ∑ t, (me / m t) * lap (ρ t) x := lap_gammaField me m ρ hρ
  simp only [hlap]
  rw [integral_finsetSum _ fun t _ => ((continuous_lap (hρ t)).const_mul (me / m t)).integrableOn_Icc]
  exact Finset.sum_congr rfl fun t _ => (integral_const_mul _ _).symm

/-- **On a box whose faces carry zero flux of `∇Γ`, the species terms sum to zero.** -/
theorem sum_integral_speciesK_sub_speciesG_eq_zero (c : ℝ) (A : S → Fin (n + 1) → Pt n → ℝ) (occ : S → ι → ℝ)
    (ψ : S → ι → Pt n → ℂ) (me : ℝ) (m : S → ℝ) (hme : me ≠ 0) (hψ : ∀ t a, ContDiff ℝ 2 (ψ t a))
    (hA : ∀ t k, ContDiff ℝ 1 (A t k)) (a b : Pt n) (hab : a ≤ b)
    (hflux : ZeroFluxOnFaces (gammaField me m fun t => cdensity (occ t) (ψ t)) a b) :
    ∑ t, ∫ x in Icc a b, (speciesK (m t) c (A t) (occ t) (ψ t) x - speciesG (m t) c (A t) (occ t) (ψ t) x) = 0 := by
  rw [sum_integral_speciesK_sub_speciesG c A occ ψ me m hme hψ hA a b,
    integral_lap_eq_zero (contDiff_gammaField me m _ fun t => contDiff_cdensity (occ t) (ψ t) (hψ t)) a b hab hflux,
    mul_zero]

end OneBody

/-! ### An explicit example in one dimension -/

section Example

/-- In one dimension the face integrals are values: the net flux through the end points `a` and `b` is the difference of
the values of the component at the two ends. -/
theorem boxFlux_fin_one (a b : Fin 1 → ℝ) (w : Fin 1 → (Fin 1 → ℝ) → ℝ) :
    Open.boxFlux a b w = w 0 (fun _ => b 0) - w 0 (fun _ => a 0) := by
  have ins : ∀ (z : ℝ) (y : Fin 0 → ℝ), (Fin.insertNth (0 : Fin 1) z y : Fin 1 → ℝ) = fun _ => z := by
    intro z y
    ext i
    fin_cases i
    simp
  have face : ∀ z : ℝ, ∫ y in Icc (a ∘ (0 : Fin 1).succAbove) (b ∘ (0 : Fin 1).succAbove),
      w 0 (Fin.insertNth (0 : Fin 1) z y) = w 0 (fun _ => z) := by
    intro z
    have hc : ∀ y : Fin 0 → ℝ, w 0 (Fin.insertNth (0 : Fin 1) z y) = w 0 (fun _ => z) := fun y => by rw [ins]
    rw [setIntegral_congr_fun measurableSet_Icc (g := fun _ => w 0 (fun _ => z)) fun y _ => hc y,
      setIntegral_const]
    have v : volume.real (Icc (a ∘ (0 : Fin 1).succAbove) (b ∘ (0 : Fin 1).succAbove)) = 1 := by
      rw [measureReal_def, Real.volume_Icc_pi]
      simp
    rw [v]
    simp
  unfold Open.boxFlux
  rw [Fin.sum_univ_one, face, face]

/-- The first species of the example: the real orbital `ψ(x) = x`. -/
noncomputable def exOrb0 : Unit → Pt 0 → ℂ := fun _ x => ((x 0 : ℝ) : ℂ)

/-- The second species of the example: the real orbital `ψ(x) = 2 - x²`. -/
noncomputable def exOrb1 : Unit → Pt 0 → ℂ := fun _ x => ((2 - (x 0) ^ 2 : ℝ) : ℂ)

/-- The orbitals of the two species of the example. -/
noncomputable def exOrb : Fin 2 → Unit → Pt 0 → ℂ := ![exOrb0, exOrb1]

/-- Occupation one for the single orbital of each species. -/
def exOcc : Fin 2 → Unit → ℝ := fun _ _ => 1

/-- The masses of the example: `m_e = 1` and `2`. -/
def exMass : Fin 2 → ℝ := ![1, 2]

/-- No vector potential. -/
def exA : Fin 2 → Fin 1 → Pt 0 → ℝ := fun _ _ _ => 0

theorem partialD_zero_comp (g : ℝ → ℝ) (g' : ℝ) (x : Fin 1 → ℝ) (hg : HasDerivAt g g' (x 0)) :
    partialD 0 (fun y : Fin 1 → ℝ => g (y 0)) x = g' := by
  have h := hg.comp_hasFDerivAt x (hasFDerivAt_apply (𝕜 := ℝ) (0 : Fin 1) x)
  unfold partialD
  change fderiv ℝ (g ∘ fun y : Fin 1 → ℝ => y 0) x (Pi.single 0 1) = g'
  rw [h.fderiv]
  simp

theorem exRho0 : cdensity (exOcc 0) (exOrb 0) = fun x : Pt 0 => (x 0) * (x 0) := by
  funext x
  simp only [cdensity, exOcc, exOrb, Matrix.cons_val_zero, exOrb0, Finset.univ_unique, Finset.sum_singleton,
    one_mul, Complex.normSq_ofReal]

theorem exRho1 : cdensity (exOcc 1) (exOrb 1) = fun x : Pt 0 => (2 - (x 0) ^ 2) * (2 - (x 0) ^ 2) := by
  funext x
  simp only [cdensity, exOcc, exOrb, Matrix.cons_val_one, Matrix.cons_val_zero, exOrb1, Finset.univ_unique,
    Finset.sum_singleton, one_mul, Complex.normSq_ofReal]

theorem partialD_exRho0 (x : Pt 0) : partialD 0 (cdensity (exOcc 0) (exOrb 0)) x = 2 * x 0 := by
  rw [exRho0]
  have h : HasDerivAt (fun u : ℝ => u * u) (2 * x 0) (x 0) := by
    have := (hasDerivAt_id' (x 0)).mul (hasDerivAt_id' (x 0))
    convert this using 1
    ring
  exact partialD_zero_comp _ _ x h

theorem partialD_exRho1 (x : Pt 0) :
    partialD 0 (cdensity (exOcc 1) (exOrb 1)) x = -4 * x 0 * (2 - (x 0) ^ 2) := by
  rw [exRho1]
  have h0 : HasDerivAt (fun u : ℝ => 2 - u ^ 2) (-(2 * x 0)) (x 0) := by
    simpa using (hasDerivAt_pow 2 (x 0)).const_sub 2
  have h : HasDerivAt (fun u : ℝ => (2 - u ^ 2) * (2 - u ^ 2)) (-4 * x 0 * (2 - (x 0) ^ 2)) (x 0) := by
    convert h0.mul h0 using 1
    ring
  exact partialD_zero_comp _ _ x h

theorem contDiff_exOrb (t : Fin 2) (a : Unit) : ContDiff ℝ 2 (exOrb t a) := by
  have hx : ContDiff ℝ 2 (fun x : Pt 0 => x 0) := contDiff_coord 0
  fin_cases t
  · exact Complex.ofRealCLM.contDiff.comp hx
  · exact Complex.ofRealCLM.contDiff.comp (contDiff_const.sub (hx.pow 2))

/-- **At both end points of the box `[0, 1]` the normal derivative of `Γ` is zero.** The masses are `1` and `2`, the
orbitals `x` and `2 - x²`: `Γ' = 2x(x² - 1)`. -/
theorem exGamma_zeroFlux :
    ZeroFluxOnFaces (gammaField 1 exMass fun t => cdensity (exOcc t) (exOrb t)) (fun _ : Fin 1 => (0 : ℝ))
      (fun _ => 1) := by
  intro i y _
  have hi : i = 0 := Subsingleton.elim (α := Fin 1) i 0
  subst hi
  have ins : ∀ z : ℝ, (Fin.insertNth (0 : Fin 1) z y : Fin 1 → ℝ) = fun _ => z := by
    intro z
    ext j
    fin_cases j
    simp
  have hρ : ∀ t, ContDiff ℝ 1 (cdensity (exOcc t) (exOrb t)) := fun t =>
    (contDiff_cdensity (exOcc t) (exOrb t) fun a => contDiff_exOrb t a).of_le (by norm_num)
  have g : ∀ z : ℝ, partialD 0 (gammaField 1 exMass fun t => cdensity (exOcc t) (exOrb t)) (fun _ => z)
      = 2 * z - 2 * z * (2 - z ^ 2) := by
    intro z
    rw [partialD_gammaField 1 exMass _ _ (fun t => (hρ t).differentiable one_ne_zero _) 0, Fin.sum_univ_two,
      partialD_exRho0, partialD_exRho1]
    simp [exMass]
    ring
  rw [ins, ins, g, g]
  constructor <;> norm_num

/-- **Species-resolved kinetic energies are form-dependent; only the sum is defined.** On the box `[0, 1]` the normal
derivative of `Γ` vanishes at both ends (`exGamma_zeroFlux`), the sum over the two species of the box integrals of
`K - G` is zero, and yet the term of the first species is `-1/2` and that of the second `+1/2`: the Laplacian form and
the gradient form of a species differ, by `(1/(4 m))` times the flux of its own density, and the difference cancels only
in the weighted sum. -/
theorem species_kinetic_counterexample :
    ZeroFluxOnFaces (gammaField 1 exMass fun t => cdensity (exOcc t) (exOrb t)) (fun _ : Fin 1 => (0 : ℝ))
        (fun _ => 1)
      ∧ (∫ x in Icc (fun _ : Fin 1 => (0 : ℝ)) (fun _ => 1),
          (speciesK (exMass 0) 1 (exA 0) (exOcc 0) (exOrb 0) x - speciesG (exMass 0) 1 (exA 0) (exOcc 0) (exOrb 0) x)
            = -(1 / 2))
      ∧ (∫ x in Icc (fun _ : Fin 1 => (0 : ℝ)) (fun _ => 1),
          (speciesK (exMass 1) 1 (exA 1) (exOcc 1) (exOrb 1) x - speciesG (exMass 1) 1 (exA 1) (exOcc 1) (exOrb 1) x)
            = 1 / 2)
      ∧ (∑ t, ∫ x in Icc (fun _ : Fin 1 => (0 : ℝ)) (fun _ => 1),
          (speciesK (exMass t) 1 (exA t) (exOcc t) (exOrb t) x - speciesG (exMass t) 1 (exA t) (exOcc t) (exOrb t) x)
            = 0) := by
  have hab : (fun _ : Fin 1 => (0 : ℝ)) ≤ fun _ => 1 := fun _ => by norm_num
  have hA : ∀ t k, ContDiff ℝ 1 (exA t k) := fun t k => contDiff_const
  have v0 : ∫ x in Icc (fun _ : Fin 1 => (0 : ℝ)) (fun _ => 1),
      (speciesK (exMass 0) 1 (exA 0) (exOcc 0) (exOrb 0) x - speciesG (exMass 0) 1 (exA 0) (exOcc 0) (exOrb 0) x)
        = -(1 / 2) := by
    rw [integral_speciesK_sub_speciesG _ _ _ _ _ (fun a => contDiff_exOrb 0 a) (hA 0) _ _ hab, boxFlux_fin_one]
    simp only [partialD_exRho0, exMass, Matrix.cons_val_zero]
    norm_num
  have v1 : ∫ x in Icc (fun _ : Fin 1 => (0 : ℝ)) (fun _ => 1),
      (speciesK (exMass 1) 1 (exA 1) (exOcc 1) (exOrb 1) x - speciesG (exMass 1) 1 (exA 1) (exOcc 1) (exOrb 1) x)
        = 1 / 2 := by
    rw [integral_speciesK_sub_speciesG _ _ _ _ _ (fun a => contDiff_exOrb 1 a) (hA 1) _ _ hab, boxFlux_fin_one]
    simp only [partialD_exRho1, exMass, Matrix.cons_val_one, Matrix.cons_val_zero]
    norm_num
  refine ⟨exGamma_zeroFlux, v0, v1, ?_⟩
  rw [Fin.sum_univ_two, v0, v1]
  norm_num

end Example

/-! ### The joint-space identity, one species at a time -/

section Joint

open QtaimProofs.ManyBody

variable {P : Type*} [NormedAddCommGroup P] [NormedSpace ℝ P]
variable {σ Particle Sp : Type*} [Fintype σ] [Fintype Particle] {d : ℕ}

/-- The inverse-mass weights of the particles of one species, zero for the others. -/
def speciesWeight [DecidableEq Sp] (sp : Particle → Sp) (κ : Particle → ℝ) (t : Sp) : Particle → ℝ :=
  fun a => if sp a = t then κ a else 0

/-- **`K - G` on the configuration space for the particles of one species.** The Laplacian-form and gradient-form
densities restricted to the particles of species `t` differ by `-(ħ²/4)` times the weighted Laplacian of the joint density
taken over those particles only. (`ManyBody.jointKineticK_sub_jointKineticG` with the weights of one species.) -/
theorem jointKineticK_sub_jointKineticG_species [DecidableEq Sp] (hbar : ℝ) (sp : Particle → Sp) (κ : Particle → ℝ)
    (t : Sp) (e : Particle → Fin (d + 1) → P) (ψ : σ → P → ℂ) (p : P) (hψ : ∀ s, ContDiff ℝ 2 (ψ s)) :
    jointKineticK hbar (speciesWeight sp κ t) e ψ p - jointKineticG hbar (speciesWeight sp κ t) e ψ p
      = -(hbar ^ 2 / 4) * jointMassLaplacian (speciesWeight sp κ t) e ψ p :=
  jointKineticK_sub_jointKineticG hbar (speciesWeight sp κ t) e ψ p hψ

omit [Fintype Particle] in
/-- The species weights add up to the weights of all particles. -/
theorem sum_speciesWeight [DecidableEq Sp] [Fintype Sp] (sp : Particle → Sp) (κ : Particle → ℝ) (a : Particle) :
    ∑ t, speciesWeight sp κ t a = κ a := by
  unfold speciesWeight
  simp

/-- **The species terms add up to the total.** Summed over the species, the Laplacian-form kinetic densities restricted
to one species each are the Laplacian-form density of all the particles; likewise for the gradient form. -/
theorem sum_jointKinetic_species [DecidableEq Sp] [Fintype Sp] (hbar : ℝ) (sp : Particle → Sp)
    (κ : Particle → ℝ) (e : Particle → Fin (d + 1) → P) (ψ : σ → P → ℂ) (p : P) :
    (∑ t, jointKineticK hbar (speciesWeight sp κ t) e ψ p = jointKineticK hbar κ e ψ p)
      ∧ (∑ t, jointKineticG hbar (speciesWeight sp κ t) e ψ p = jointKineticG hbar κ e ψ p) := by
  constructor
  · unfold jointKineticK
    rw [Finset.sum_comm]
    refine Finset.sum_congr rfl fun a _ => ?_
    rw [Finset.sum_comm]
    refine Finset.sum_congr rfl fun k _ => ?_
    rw [← Finset.mul_sum, ← Finset.sum_mul, sum_speciesWeight]
  · unfold jointKineticG
    rw [Finset.sum_comm]
    refine Finset.sum_congr rfl fun a _ => ?_
    rw [Finset.sum_comm]
    refine Finset.sum_congr rfl fun k _ => ?_
    rw [← Finset.mul_sum, ← Finset.sum_mul, sum_speciesWeight]

end Joint

/-! ### The Laplacian form under a common real rescaling

The gradient form `G` has the first variation `2 ε G + (1/2) ∇ε·∇ρ` (`hasDerivAt_ckineticG_rescale`), whose only term in
the derivatives of `ε` has the boundary term `(1/2) ε ∂_n ρ`: this is the representative to which the closure condition
of `GammaMCRelSpecies` is applied. The Laplacian form `K = G - (1/4) Δρ` has instead the boundary term
`-(1/2) ρ ∂_n ε` (`integral_laplacianVariation`): no `ε ∂_n ρ` term, and the face flux of `ρ ∇ε`, which no positive density
makes vanish for every `ε` (`laplacian_form_not_closed` of `GammaMCRelClosure`). -/

section LaplacianForm

variable {n : ℕ} {ι : Type*} [Fintype ι]

/-- The Laplacian is linear on twice continuously differentiable functions. -/
theorem lap_add_mul_local {f g : Pt n → ℝ} (hf : ContDiff ℝ 2 f) (hg : ContDiff ℝ 2 g) (r : ℝ) (x : Pt n) :
    lap (fun y => f y + r * g y) x = lap f x + r * lap g x := by
  unfold lap
  rw [Finset.mul_sum, ← Finset.sum_add_distrib]
  refine Finset.sum_congr rfl fun k _ => ?_
  have p : partialD k (fun z => f z + r * g z) = fun z => partialD k f z + r * partialD k g z := by
    funext z
    exact OpenAtom.partialD_add_smul' (hf.differentiable two_ne_zero z) (hg.differentiable two_ne_zero z) r k
  rw [p]
  exact OpenAtom.partialD_add_smul' ((contDiff_partialD hf k).differentiable one_ne_zero x)
    ((contDiff_partialD hg k).differentiable one_ne_zero x) r k

theorem cdensity_rescale (occ : ι → ℝ) (ψ : ι → Pt n → ℂ) (g : Pt n → ℝ) (y : Pt n) :
    cdensity occ (fun a z => ((g z : ℝ) : ℂ) * ψ a z) y = g y ^ 2 * cdensity occ ψ y := by
  unfold cdensity
  rw [Finset.mul_sum]
  refine Finset.sum_congr rfl fun a _ => ?_
  rw [normSq_mul, normSq_ofReal]
  ring

/-- **The first variation of the Laplacian form** along `δψ = ε ψ`, at a point: the derivative at `τ = 0` of
`K[(1 + τ ε) ψ]` is the first variation of the gradient form minus `(1/2) Δ(ε ρ)`. It involves the second derivatives of
`ε`. -/
theorem hasDerivAt_ckineticK_rescale (c : ℝ) (A : Fin (n + 1) → Pt n → ℝ) (occ : ι → ℝ) (ψ : ι → Pt n → ℂ)
    (ε : Pt n → ℝ) (x : Pt n) (hε : ContDiff ℝ 2 ε) (hψ : ∀ a, ContDiff ℝ 2 (ψ a))
    (hA : ∀ k, DifferentiableAt ℝ (A k) x) :
    HasDerivAt (fun τ : ℝ => ckineticK c A occ (fun a y => (((1 + τ * ε y : ℝ)) : ℂ) * ψ a y) x)
      (gradVariation c A occ ψ ε x - (1 / 2) * lap (fun y => ε y * cdensity occ ψ y) x) 0 := by
  have hρ : ContDiff ℝ 2 (cdensity occ ψ) := contDiff_cdensity occ ψ hψ
  have hερ : ContDiff ℝ 2 (fun y => ε y * cdensity occ ψ y) := hε.mul hρ
  have hε2ρ : ContDiff ℝ 2 (fun y => ε y ^ 2 * cdensity occ ψ y) := (hε.pow 2).mul hρ
  set L0 := lap (cdensity occ ψ) x
  set L1 := lap (fun y => ε y * cdensity occ ψ y) x
  set L2 := lap (fun y => ε y ^ 2 * cdensity occ ψ y) x
  have step : ∀ τ : ℝ, ckineticK c A occ (fun a y => (((1 + τ * ε y : ℝ)) : ℂ) * ψ a y) x
      = ckineticG c A occ (fun a y => (((1 + τ * ε y : ℝ)) : ℂ) * ψ a y) x
        - (1 / 4) * L0 - ((1 / 2) * L1) * τ - ((1 / 4) * L2) * τ ^ 2 := by
    intro τ
    have hc : ∀ a, ContDiffAt ℝ 2 ((fun a y => (((1 + τ * ε y : ℝ)) : ℂ) * ψ a y) a) x := fun a =>
      (Complex.ofRealCLM.contDiff.comp ((contDiff_const.add (contDiff_const.mul hε)))).mul (hψ a) |>.contDiffAt
    have h := ckineticK_sub_ckineticG c A occ (fun a y => (((1 + τ * ε y : ℝ)) : ℂ) * ψ a y) x hc hA
    have hd : cdensity occ (fun a y => (((1 + τ * ε y : ℝ)) : ℂ) * ψ a y)
        = fun y => (cdensity occ ψ y + (2 * τ) * (ε y * cdensity occ ψ y)) + τ ^ 2 * (ε y ^ 2 * cdensity occ ψ y) := by
      funext y
      rw [cdensity_rescale]
      ring
    rw [hd, lap_add_mul_local (hρ.add (contDiff_const.mul hερ)) hε2ρ, lap_add_mul_local hρ hερ] at h
    linarith
  have hG := hasDerivAt_ckineticG_rescale c A occ ψ ε x (hε.differentiable two_ne_zero x)
    (fun a => (hψ a).differentiable two_ne_zero x)
  have h1 : HasDerivAt (fun τ : ℝ => ((1 / 2) * L1) * τ) ((1 / 2) * L1) 0 := by
    simpa using (hasDerivAt_id (0 : ℝ)).const_mul ((1 / 2) * L1)
  have h2 : HasDerivAt (fun τ : ℝ => ((1 / 4) * L2) * τ ^ 2) 0 0 := by
    simpa using ((hasDerivAt_pow 2 (0 : ℝ)).const_mul ((1 / 4) * L2))
  have h3 := ((hG.sub_const ((1 / 4) * L0)).fun_sub h1).fun_sub h2
  rw [show (fun τ : ℝ => ckineticK c A occ (fun a y => (((1 + τ * ε y : ℝ)) : ℂ) * ψ a y) x)
      = fun τ => ckineticG c A occ (fun a y => (((1 + τ * ε y : ℝ)) : ℂ) * ψ a y) x - (1 / 4) * L0
        - ((1 / 2) * L1) * τ - ((1 / 4) * L2) * τ ^ 2 from funext step]
  simpa using h3

/-- **The boundary term of the Laplacian form.** On a box the first variation of the Laplacian form under
`δψ = ε ψ` (`ε` twice continuously differentiable) integrates to the bulk term `2 ε K` and the face flux of `-(1/2) ρ ∇ε`:
there is no `ε ∂_n ρ` term; the remaining term is the face flux of `ρ ∇ε`, which cannot vanish for every `ε` when `ρ > 0`
(`laplacian_form_not_closed` of `GammaMCRelClosure`). -/
theorem integral_laplacianVariation (c : ℝ) (A : Fin (n + 1) → Pt n → ℝ) (occ : ι → ℝ) (ψ : ι → Pt n → ℂ)
    (ε : Pt n → ℝ) (hA : ∀ k, ContDiff ℝ 1 (A k)) (hψ : ∀ a, ContDiff ℝ 2 (ψ a)) (hε : ContDiff ℝ 2 ε)
    (a b : Pt n) (hab : a ≤ b) :
    ∫ x in Icc a b, (gradVariation c A occ ψ ε x - (1 / 2) * lap (fun y => ε y * cdensity occ ψ y) x)
      = (∫ x in Icc a b, 2 * ε x * ckineticK c A occ ψ x)
        - (1 / 2) * Open.boxFlux a b (fun k y => cdensity occ ψ y * pd k ε y) := by
  have hρ : ContDiff ℝ 2 (cdensity occ ψ) := contDiff_cdensity occ ψ hψ
  have hε1 : ContDiff ℝ 1 ε := hε.of_le (by norm_num)
  have hερ : ContDiff ℝ 2 (fun y => ε y * cdensity occ ψ y) := hε.mul hρ
  have hA' : ∀ k, Continuous (A k) := fun k => (hA k).continuous
  have hG : Continuous (ckineticG c A occ ψ) := continuous_ckineticG c A occ ψ hψ hA'
  have c1 : Continuous (fun x => ∑ k, pd k ε x * pd k (cdensity occ ψ) x) := by
    refine continuous_finsetSum _ fun k _ => ?_
    exact (contDiff_zero.1 (contDiff_pd (m := 0) hε1 (by norm_num) k)).mul
      (contDiff_partialD hρ k).continuous
  have cgv : Continuous (gradVariation c A occ ψ ε) := by
    unfold gradVariation
    exact ((continuous_const.mul hε.continuous).mul hG).add (continuous_const.mul c1)
  have i1 := integral_gradVariation c A occ ψ ε hA' hψ hε1 a b
  have i2 := integral_grad_dot_grad_box ε (cdensity occ ψ) hε1 hρ a b hab
  have i3 : ∫ x in Icc a b, lap (fun y => ε y * cdensity occ ψ y) x
      = Open.boxFlux a b (fun k y => partialD k (fun z => ε z * cdensity occ ψ z) y) :=
    integral_lap_eq_flux hερ a b hab
  have cF1 : ∀ k, Continuous (fun y => cdensity occ ψ y * pd k ε y) := fun k =>
    hρ.continuous.mul (contDiff_zero.1 (contDiff_pd (m := 0) hε1 (by norm_num) k))
  have cF2 : ∀ k, Continuous (fun y => ε y * pd k (cdensity occ ψ) y) := fun k =>
    hε.continuous.mul (contDiff_partialD hρ k).continuous
  have split : Open.boxFlux a b (fun k y => partialD k (fun z => ε z * cdensity occ ψ z) y)
      = Open.boxFlux a b (fun k y => cdensity occ ψ y * pd k ε y)
        + Open.boxFlux a b (fun k y => ε y * pd k (cdensity occ ψ) y) := by
    have e : (fun k y => partialD k (fun z => ε z * cdensity occ ψ z) y)
        = fun k y => cdensity occ ψ y * pd k ε y + ε y * pd k (cdensity occ ψ) y := by
      funext k y
      have h := pd_mul (hε1.differentiable one_ne_zero y) ((hρ.differentiable two_ne_zero) y) k
      rw [pd_eq_partialD] at h
      rw [h]
      ring
    rw [e]
    exact OpenAtom.boxFlux_add a b _ _ cF1 cF2
  have iK : ∫ x in Icc a b, 2 * ε x * ckineticK c A occ ψ x
      = (∫ x in Icc a b, 2 * ε x * ckineticG c A occ ψ x)
        - (1 / 2) * ∫ x in Icc a b, ε x * lap (cdensity occ ψ) x := by
    have e : (fun x => 2 * ε x * ckineticK c A occ ψ x)
        = fun x => 2 * ε x * ckineticG c A occ ψ x - (1 / 2) * (ε x * lap (cdensity occ ψ) x) := by
      funext x
      have h := ckineticK_sub_ckineticG c A occ ψ x (fun i => (hψ i).contDiffAt)
        (fun k => (hA k).differentiable one_ne_zero x)
      have : ckineticK c A occ ψ x = ckineticG c A occ ψ x - (1 / 4) * lap (cdensity occ ψ) x := by linarith
      rw [this]
      ring
    have j1 : IntegrableOn (fun x => 2 * ε x * ckineticG c A occ ψ x) (Icc a b) :=
      ((continuous_const.mul hε.continuous).mul hG).integrableOn_Icc
    have j2 : IntegrableOn (fun x => 1 / 2 * (ε x * lap (cdensity occ ψ) x)) (Icc a b) :=
      (continuous_const.mul (hε.continuous.mul (continuous_lap hρ))).integrableOn_Icc
    rw [e, integral_sub j1 j2, integral_const_mul]
  have j3 : IntegrableOn (gradVariation c A occ ψ ε) (Icc a b) := cgv.integrableOn_Icc
  have j4 : IntegrableOn (fun x => 1 / 2 * lap (fun y => ε y * cdensity occ ψ y) x) (Icc a b) :=
    (continuous_const.mul (continuous_lap hερ)).integrableOn_Icc
  rw [integral_sub j3 j4, integral_const_mul, i1, i3, split, iK]
  have i2' : ∫ x in Icc a b, ∑ k, pd k ε x * pd k (cdensity occ ψ) x
      = Open.boxFlux a b (fun k y => ε y * pd k (cdensity occ ψ) y) - ∫ x in Icc a b, ε x * lap (cdensity occ ψ) x := i2
  rw [i2']
  ring

end LaplacianForm

end QtaimProofs.GammaMCRel
