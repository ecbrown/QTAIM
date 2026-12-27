/-
Which regions the variation of the action closes: a disproof for the first-order Dirac action.

The claim examined is: "the regions on which the surface term of the first variation vanishes, for every real local rescaling of
the amplitude, are the regions bounded by zero-flux surfaces of the density". Regions are boxes, the simplest regions with
flat faces.

First-order action (symmetrised, `lag`), with its surface term `boundaryCurrent`:
* real local rescalings `δψ = ε ψ`: **every** box is closed, whatever the spinor (`dirac_every_box_closed`). So as soon as the
  density has a nonzero spatial slope at one point, some box is closed and is not bounded by zero-flux surfaces
  (`dirac_closed_not_zeroFlux`), and the claim is false (`dirac_claim_false`);
* all continuously differentiable variations: on a closed box `ψ = 0` at every point of each face whose matrix `γ^0 γ^k` is
  invertible, as it is for a spatial `k` (`dirac_all_variations_force_zero`). A box with a point of its spatial faces where
  `ψ ≠ 0` is not closed.
The first class accepts too many regions and the second too few.

This is a property of the order of the action and not of relativity. `dirac_every_box_closed` puts no condition on the matrices `γ0`
and `γ`, so it covers every symmetrised first-order action of this form, the first-order (Levy-Leblond) form of the Schrodinger
equation included.

Second-order Schrodinger action, on a slice at one time (all coordinates of that section are spatial). The gradient and the
Laplacian forms of the kinetic density differ by a divergence, whose variation integrates to zero for every rescaling
supported inside the region (`interior_rescaling_same`), and they close different regions
(`schrodinger_representatives_disagree`): the gradient form exactly the boxes with zero flux on every face, the Laplacian form no box
where the density is positive. Zero flux is a property of the chosen representative.

Not shown: that no other class of variations and no other action selects zero-flux regions. Some do: the gradient form here, and for
the Dirac action the class `η = -i ε α^n ∂_n ψ` on a face with normal `n`. Choosing one of them is the postulate. Schwinger's principle
with its generators does not ask the surface term to vanish, and is not refuted. Curved regions, point nuclei and the Maxwell part
are not treated.
-/
import QtaimProofs.GammaMCRelDirac
import QtaimProofs.GammaMCRelClosure

open Matrix Complex ComplexConjugate MeasureTheory Filter Set
open QtaimProofs QtaimProofs.Action QtaimProofs.GammaMCRel
open scoped ComplexOrder

namespace QtaimProofs.ActionSelection

/-! ### Zero flux fails on some box -/

/-- Zero normal derivative of `f` on every spatial face of a box of time (coordinate `0`) and space. -/
def SpatialZeroFlux {n : ℕ} (f : (Fin (n + 1) → ℝ) → ℝ) (a b : Fin (n + 1) → ℝ) : Prop :=
  ∀ i : Fin (n + 1), i ≠ 0 → ∀ y ∈ Icc (a ∘ i.succAbove) (b ∘ i.succAbove),
    partialD i f (i.insertNth (a i) y) = 0 ∧ partialD i f (i.insertNth (b i) y) = 0

/-- If `f` has a nonzero spatial slope at a point, the unit box with that corner is not bounded by zero flux. -/
theorem unit_box_not_zeroFlux {n : ℕ} (f : (Fin (n + 1) → ℝ) → ℝ) (x : Fin (n + 1) → ℝ) (k : Fin (n + 1)) (hk : k ≠ 0)
    (hx : partialD k f x ≠ 0) : ¬ SpatialZeroFlux f x (fun i => x i + 1) := by
  intro h
  have hy : x ∘ k.succAbove ∈ Icc (x ∘ k.succAbove) ((fun i => x i + 1) ∘ k.succAbove) :=
    ⟨le_refl _, fun j => by simp⟩
  have e : k.insertNth (x k) (x ∘ k.succAbove) = x := Fin.insertNth_self_removeNth k x
  exact hx (by simpa only [e] using (h k hk _ hy).1)

/-! ### The first-order Dirac action -/

section Dirac

variable {s : Type*} [Fintype s] {n : ℕ}

/-- A box is closed for a class of variations when the surface term of the first variation of the first-order Dirac action
vanishes for every variation of the class. -/
def DiracClosed (γ0 : Matrix s s ℂ) (γ : Fin (n + 1) → Matrix s s ℂ) (ψ : (Fin (n + 1) → ℝ) → s → ℂ)
    (class_ : Set ((Fin (n + 1) → ℝ) → s → ℂ)) (a b : Fin (n + 1) → ℝ) : Prop :=
  ∀ η ∈ class_, flux a b (boundaryCurrent γ0 γ ψ η) = 0

/-- The real local rescalings `δψ = ε ψ`, `ε` a smooth real function of time and position. -/
def rescalings (ψ : (Fin (n + 1) → ℝ) → s → ℂ) : Set ((Fin (n + 1) → ℝ) → s → ℂ) :=
  {η | ∃ ε : (Fin (n + 1) → ℝ) → ℝ, ContDiff ℝ 1 ε ∧ η = fun y => (ε y : ℂ) • ψ y}

/-- **Every box is closed under real rescalings.** No equation and no property of the box is used. -/
theorem dirac_every_box_closed (γ0 : Matrix s s ℂ) (γ : Fin (n + 1) → Matrix s s ℂ) (ψ : (Fin (n + 1) → ℝ) → s → ℂ)
    (a b : Fin (n + 1) → ℝ) : DiracClosed γ0 γ ψ (rescalings ψ) a b := by
  rintro η ⟨ε, _, rfl⟩
  exact flux_boundaryCurrent_local_rescaling γ0 γ ψ ε a b

/-- **The counterexample.** Where a density has a nonzero spatial slope at one point, there is a box of positive size that
the Dirac action closes and that zero-flux surfaces of the density do not bound. The density is arbitrary; `ψ†ψ` is the
case of the electron density. -/
theorem dirac_closed_not_zeroFlux (γ0 : Matrix s s ℂ) (γ : Fin (n + 1) → Matrix s s ℂ)
    (ψ : (Fin (n + 1) → ℝ) → s → ℂ) (ρ : (Fin (n + 1) → ℝ) → ℝ)
    (slope : ∃ x, ∃ k : Fin (n + 1), k ≠ 0 ∧ partialD k ρ x ≠ 0) :
    ∃ a b : Fin (n + 1) → ℝ, (∀ i, a i < b i) ∧ DiracClosed γ0 γ ψ (rescalings ψ) a b ∧ ¬ SpatialZeroFlux ρ a b := by
  obtain ⟨x, k, hk, hx⟩ := slope
  exact ⟨x, fun i => x i + 1, fun i => by simp, dirac_every_box_closed γ0 γ ψ _ _, unit_box_not_zeroFlux ρ x k hk hx⟩

/-- **The claim is false.** Real local rescalings are the class of variations. For a spinor whose electron density `ψ†ψ` has a nonzero spatial slope somewhere, it is not true
that the boxes closed under the variation of the Dirac action are the boxes bounded by zero-flux surfaces of the density. -/
theorem dirac_claim_false (γ0 : Matrix s s ℂ) (γ : Fin (n + 1) → Matrix s s ℂ) (ψ : (Fin (n + 1) → ℝ) → s → ℂ)
    (slope : ∃ x, ∃ k : Fin (n + 1), k ≠ 0 ∧ partialD k (fun y => ∑ i, normSq (ψ y i)) x ≠ 0) :
    ¬ ∀ a b : Fin (n + 1) → ℝ, (∀ i, a i < b i) →
      (DiracClosed γ0 γ ψ (rescalings ψ) a b ↔ SpatialZeroFlux (fun y => ∑ i, normSq (ψ y i)) a b) := by
  intro h
  obtain ⟨a, b, hab, hc, hz⟩ := dirac_closed_not_zeroFlux γ0 γ ψ _ slope
  exact hz ((h a b hab).1 hc)

/-- If the surface term at a point vanishes for every value of the variation, and `γ0 N` is invertible, the spinor is zero there. -/
theorem eq_zero_of_all_values [DecidableEq s] {γ0 N : Matrix s s ℂ} (h0 : IsUnit (γ0 * N)) {u : s → ℂ}
    (h : ∀ v : s → ℂ, (I / 2) * (diracBar γ0 u ⬝ᵥ (N *ᵥ v) - diracBar γ0 v ⬝ᵥ (N *ᵥ u)) = 0) : u = 0 := by
  have hI : (I / 2 : ℂ) ≠ 0 := div_ne_zero I_ne_zero two_ne_zero
  have key : ∀ v : s → ℂ, diracBar γ0 v ⬝ᵥ (N *ᵥ u) = 0 := by
    intro v
    have h1 := (mul_eq_zero.1 (h v)).resolve_left hI
    have h2 := (mul_eq_zero.1 (h (I • v))).resolve_left hI
    have e : diracBar γ0 (I • v) = (-I) • diracBar γ0 v := by
      unfold diracBar
      rw [star_smul, smul_vecMul, Complex.star_def, conj_I]
    rw [e, mulVec_smul, dotProduct_smul, smul_dotProduct, smul_eq_mul, smul_eq_mul] at h2
    have h3 : I * (diracBar γ0 u ⬝ᵥ (N *ᵥ v) + diracBar γ0 v ⬝ᵥ (N *ᵥ u)) = 0 := by linear_combination h2
    have h4 := (mul_eq_zero.1 h3).resolve_left I_ne_zero
    linear_combination (h4 - h1) / 2
  have z : (γ0 * N) *ᵥ u = 0 := by
    have h1 := key ((γ0 * N) *ᵥ u)
    unfold diracBar at h1
    rw [← dotProduct_mulVec, mulVec_mulVec] at h1
    exact dotProduct_star_self_eq_zero.1 h1
  obtain ⟨M, hM⟩ := h0.exists_left_inv
  rw [← one_mulVec u, ← hM, ← mulVec_mulVec, z, mulVec_zero]

/-- The surface term along `ε v`, `v` a fixed spinor, is `ε` times that along `v`. -/
theorem boundaryCurrent_const (γ0 : Matrix s s ℂ) (γ : Fin (n + 1) → Matrix s s ℂ) (ψ : (Fin (n + 1) → ℝ) → s → ℂ)
    (ε : (Fin (n + 1) → ℝ) → ℝ) (v : s → ℂ) (k : Fin (n + 1)) (x : Fin (n + 1) → ℝ) :
    boundaryCurrent γ0 γ ψ (fun y => (ε y : ℂ) • v) k x = (ε x : ℂ) * boundaryCurrent γ0 γ ψ (fun _ => v) k x := by
  unfold boundaryCurrent
  simp only [diracBar_real_smul, mulVec_smul, dotProduct_smul, smul_dotProduct, smul_eq_mul]
  ring

/-- **All variations ask for `ψ = 0` on the faces.** If the surface term of the first-order Dirac action vanishes on a box for every
continuously differentiable variation, the spinor is zero at every point of each face whose normal matrix is invertible. -/
theorem dirac_all_variations_force_zero [DecidableEq s] (γ0 : Matrix s s ℂ) (γ : Fin (n + 1) → Matrix s s ℂ)
    (ψ : (Fin (n + 1) → ℝ) → s → ℂ) (hψ : Continuous ψ) (a b : Fin (n + 1) → ℝ) (hab : ∀ i, a i < b i)
    (h : DiracClosed γ0 γ ψ {η | ContDiff ℝ 1 η} a b) (k : Fin (n + 1)) (hk : IsUnit (γ0 * γ k))
    (y : Fin n → ℝ) (hy : y ∈ Icc (a ∘ k.succAbove) (b ∘ k.succAbove)) :
    ψ (k.insertNth (a k) y) = 0 ∧ ψ (k.insertNth (b k) y) = 0 := by
  have cont : ∀ (v : s → ℂ) (i : Fin (n + 1)), Continuous (boundaryCurrent γ0 γ ψ (fun _ => v) i) := by
    intro v i
    unfold boundaryCurrent diracBar
    fun_prop
  have cint : ∀ (v : s → ℂ) (ε : (Fin (n + 1) → ℝ) → ℝ), Continuous ε → ∀ (i : Fin (n + 1)) (t : ℝ),
      IntegrableOn (fun z : Fin n → ℝ => (ε (i.insertNth t z) : ℂ) * boundaryCurrent γ0 γ ψ (fun _ => v) i (i.insertNth t z))
        (Icc (a ∘ i.succAbove) (b ∘ i.succAbove)) := by
    intro v ε hε i t
    have hi : Continuous fun z : Fin n → ℝ => (i.insertNth t z : Fin (n + 1) → ℝ) := by fun_prop
    exact ((Complex.continuous_ofReal.comp (hε.comp hi)).mul ((cont v i).comp hi)).continuousOn.integrableOn_compact
      isCompact_Icc
  have parts : ∀ (L : ℂ →L[ℝ] ℝ), (∀ (r : ℝ) (z : ℂ), L ((r : ℂ) * z) = r * L z) → ∀ v : s → ℂ,
      L (boundaryCurrent γ0 γ ψ (fun _ => v) k (k.insertNth (a k) y)) = 0 ∧
        L (boundaryCurrent γ0 γ ψ (fun _ => v) k (k.insertNth (b k) y)) = 0 := by
    intro L hL v
    refine (boxFlux_eps_eq_zero_iff (fun i z => L (boundaryCurrent γ0 γ ψ (fun _ => v) i z))
      (fun i => L.continuous.comp (cont v i)) a b hab).1 (fun ε hε => ?_) k y hy
    have h1 := congrArg L (h (fun z => (ε z : ℂ) • v)
      ((Complex.ofRealCLM.contDiff.comp hε).smul contDiff_const))
    unfold flux at h1
    rw [map_sum, map_zero] at h1
    unfold Open.boxFlux
    rw [← h1]
    refine Finset.sum_congr rfl fun i _ => ?_
    simp only [boundaryCurrent_const]
    rw [map_sub, ← L.integral_comp_comm (cint v ε hε.continuous i (b i)),
      ← L.integral_comp_comm (cint v ε hε.continuous i (a i))]
    simp only [hL]
  have re := parts Complex.reCLM (fun r z => by simp)
  have im := parts Complex.imCLM (fun r z => by simp)
  exact ⟨eq_zero_of_all_values hk fun v => Complex.ext (re v).1 (im v).1,
    eq_zero_of_all_values hk fun v => Complex.ext (re v).2 (im v).2⟩

end Dirac

/-! ### The Schrodinger action: two representatives of one equation -/

section Schrodinger

variable {n : ℕ}

/-- **The two forms agree in the interior.** The first variations of the gradient and the Laplacian forms along the rescaling `ε`
differ by half the integral of the Laplacian of `ε ρ` (`integral_laplacianVariation`), and that integral is zero for every `ε`
supported inside the box. Only rescalings are treated here, not every variation of the field. -/
theorem interior_rescaling_same (ρ ε : (Fin (n + 1) → ℝ) → ℝ) (hρ : ContDiff ℝ 2 ρ) (hε : ContDiff ℝ 2 ε)
    (a b : Fin (n + 1) → ℝ) (hab : a ≤ b) (supp : tsupport ε ⊆ interior (Icc a b)) :
    ∫ x in Icc a b, lap (fun y => ε y * ρ y) x = 0 := by
  refine integral_lap_eq_zero (hε.mul hρ) a b hab ?_
  have off : ∀ z, z ∉ interior (Icc a b) → ∀ i, partialD i (fun y => ε y * ρ y) z = 0 := by
    intro z hz i
    have hn : z ∉ tsupport ε := fun hh => hz (supp hh)
    have h0 : (fun y => ε y * ρ y) =ᶠ[nhds z] fun _ => 0 := by
      filter_upwards [notMem_tsupport_iff_eventuallyEq.1 hn] with y hy
      simp [hy]
    unfold partialD
    rw [h0.fderiv_eq]
    simp
  intro i y _
  constructor
  all_goals
    refine off _ (fun hz => ?_) i
    rw [← pi_univ_Icc, interior_pi_set finite_univ] at hz
    have hi := hz i (mem_univ i)
    simp only [interior_Icc, Fin.insertNth_apply_same, mem_Ioo] at hi
    first | exact lt_irrefl _ hi.1 | exact lt_irrefl _ hi.2

/-- **Different regions.** For a positive twice continuously differentiable density and a box: the surface term `ε ∂_n ρ` of the
gradient form vanishes for every `ε` exactly when the box is bounded by zero-flux faces; the surface term `ρ ∂_n ε` of the
Laplacian form never vanishes for every `ε`. -/
theorem schrodinger_representatives_disagree (ρ : (Fin (n + 1) → ℝ) → ℝ) (hρ : ContDiff ℝ 2 ρ) (pos : ∀ x, 0 < ρ x)
    (a b : Fin (n + 1) → ℝ) (hab : ∀ i, a i < b i) :
    ((∀ ε : (Fin (n + 1) → ℝ) → ℝ, ContDiff ℝ 1 ε → Open.boxFlux a b (fun k y => ε y * partialD k ρ y) = 0)
        ↔ ZeroFluxOnFaces ρ a b) ∧
      ¬ ∀ ε : (Fin (n + 1) → ℝ) → ℝ, ContDiff ℝ 2 ε → Open.boxFlux a b (fun k y => ρ y * partialD k ε y) = 0 :=
  ⟨boxFlux_eps_eq_zero_iff (fun k y => partialD k ρ y) (fun k => (contDiff_partialD hρ k).continuous) a b hab,
    laplacian_form_not_closed ρ hρ.continuous pos a b hab⟩

/-- On a box that is bounded by zero-flux faces the two representatives give opposite verdicts. -/
theorem opposite_verdicts (ρ : (Fin (n + 1) → ℝ) → ℝ) (hρ : ContDiff ℝ 2 ρ) (pos : ∀ x, 0 < ρ x)
    (a b : Fin (n + 1) → ℝ) (hab : ∀ i, a i < b i) (hz : ZeroFluxOnFaces ρ a b) :
    (∀ ε : (Fin (n + 1) → ℝ) → ℝ, ContDiff ℝ 1 ε → Open.boxFlux a b (fun k y => ε y * partialD k ρ y) = 0) ∧
      ¬ ∀ ε : (Fin (n + 1) → ℝ) → ℝ, ContDiff ℝ 2 ε → Open.boxFlux a b (fun k y => ρ y * partialD k ε y) = 0 :=
  ⟨(schrodinger_representatives_disagree ρ hρ pos a b hab).1.2 hz, (schrodinger_representatives_disagree ρ hρ pos a b hab).2⟩

end Schrodinger

end QtaimProofs.ActionSelection
