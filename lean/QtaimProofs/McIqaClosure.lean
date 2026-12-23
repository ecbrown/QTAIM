/-
Exact closure of an MC-IQA-type partition (loose end L6 of the register for `Gamma_MC^rel`).

A finite family of regions `Ω_a` that are measurable, overlap in null sets and cover space up to a null set
(`Indices.RegionPartition`; for the basins of a selector this is the covering property S3, assumed here, never
constructed) splits every term of a multicomponent energy. The one-particle terms of species `k` (kinetic, external
potential, written as an integral of a one-body density `t k`) are additive over the regions
(`sum_setIntegral_partition`). The two-particle terms (a pair density of species `k` and `l` times a kernel, `M k l`, a
function of two points, integrable for the product measure) are the sums over all ordered pairs of regions of the two-point
integrals (`Indices.pairInt_partition`), which split into the intra-region terms `a = b` and the inter-region terms
`a ≠ b`. Hence
`E = Σ_a (T(Ω_a) + V(Ω_a, Ω_a)) + Σ_a Σ_{b ≠ a} V(Ω_a, Ω_b)` (`mcIqa_closure`), and, with the self energy and the
interaction energy of `Indices.eSelf` and `Indices.eInt`, `E = Σ_a E_self(Ω_a) + (1/2) Σ_a Σ_{b ≠ a} E_int(Ω_a, Ω_b)`
(`mcIqa_closure_half`). Within a region and between regions the pair term splits into the same-species part and the
mixed-species part (`pairTerm_eq_same_add_mixed`), each of which closes separately (`sum_pairTermSame`,
`sum_pairTermMixed`). The classical and exchange-correlation split is exact algebra: a same-species pair density is
`(1/2)(ρ ⊗ ρ + ρ_xc)` and a mixed-species one is `ρ_k ⊗ ρ_l + ρ_c` by the definition of the exchange-correlation and
correlation parts (`pair_density_split_same`, `pair_density_split_mixed`); with an integrable kernel the regional pair
terms split likewise (`pairInt_split_same`, `pairInt_split_mixed`) and the three kinds of terms each close over the
partition (`closure_classical_xc`).

This is closure, not an energy of any state: no Coulomb integrability of an actual pair density is shown, and the
kernel, the densities and the partition are arbitrary. The formulas agree with the Coulomb partition of any other family
of regions only in total.
-/
import QtaimProofs.IndicesAdditivity
import QtaimProofs.IndicesMixedRdm

open MeasureTheory Set Finset
open QtaimProofs.Indices

namespace QtaimProofs.McIqa

variable {α κ σ : Type*} [MeasurableSpace α] {μ : Measure α} {P : κ → Set α}

/-- **One-body terms are additive over a partition.** -/
theorem sum_setIntegral_partition [Fintype κ] (hP : RegionPartition μ P) {f : α → ℝ} (hf : Integrable f μ) :
    ∑ a, ∫ x in P a, f x ∂μ = ∫ x, f x ∂μ := by
  have h := integral_iUnion_ae (μ := μ) (s := P) (fun a => (hP.measurable a).nullMeasurableSet) hP.disjoint
    hf.integrableOn
  rw [tsum_fintype] at h
  rw [← h]
  have cover : (⋃ a, P a) =ᵐ[μ] (univ : Set α) := by
    refine ae_eq_univ.2 ?_
    have := hP.covers
    rw [ae_iff] at this
    refine measure_mono_null ?_ this
    intro x hx
    simpa using hx
  rw [setIntegral_congr_set cover, setIntegral_univ]

/-! ### Species-resolved regional terms and their closure -/

section Species

variable [SFinite μ] [Fintype κ] [Fintype σ]

/-- The one-particle term of a region: the sum over species of the integrals of the one-body densities `t k` over it. -/
noncomputable def oneBody (μ : Measure α) (t : σ → α → ℝ) (A : Set α) : ℝ :=
  ∑ k, ∫ x in A, t k x ∂μ

/-- The pair term of an ordered pair of regions: the sum over ordered pairs of species of the two-point integrals of
the kernel-weighted pair densities `M k l`. -/
noncomputable def pairTerm (μ : Measure α) (M : σ → σ → α × α → ℝ) (A B : Set α) : ℝ :=
  ∑ k, ∑ l, pairInt μ (M k l) A B

/-- The same-species part of the pair term. -/
noncomputable def pairTermSame (μ : Measure α) (M : σ → σ → α × α → ℝ) (A B : Set α) : ℝ :=
  ∑ k, pairInt μ (M k k) A B

/-- The mixed-species part of the pair term. -/
noncomputable def pairTermMixed [DecidableEq σ] (μ : Measure α) (M : σ → σ → α × α → ℝ) (A B : Set α) : ℝ :=
  ∑ k, ∑ l ∈ univ.erase k, pairInt μ (M k l) A B

/-- The total of the one-particle and two-particle terms over all space. -/
noncomputable def totalEnergy (μ : Measure α) (t : σ → α → ℝ) (M : σ → σ → α × α → ℝ) : ℝ :=
  (∑ k, ∫ x, t k x ∂μ) + ∑ k, ∑ l, ∫ z, M k l z ∂(μ.prod μ)

theorem sum_four_comm (F : σ → σ → κ → κ → ℝ) :
    ∑ k, ∑ l, ∑ a, ∑ b, F k l a b = ∑ a, ∑ b, ∑ k, ∑ l, F k l a b := by
  calc ∑ k, ∑ l, ∑ a, ∑ b, F k l a b = ∑ k, ∑ a, ∑ b, ∑ l, F k l a b := by
        refine Finset.sum_congr rfl fun k _ => ?_
        rw [Finset.sum_comm]
        exact Finset.sum_congr rfl fun a _ => Finset.sum_comm
    _ = ∑ a, ∑ k, ∑ b, ∑ l, F k l a b := Finset.sum_comm
    _ = ∑ a, ∑ b, ∑ k, ∑ l, F k l a b :=
        Finset.sum_congr rfl fun a _ => Finset.sum_comm

/-- **The total is the sum of the one-particle terms and of the pair terms over all ordered pairs of regions.** -/
theorem totalEnergy_eq_sum (hP : RegionPartition μ P) (t : σ → α → ℝ) (M : σ → σ → α × α → ℝ)
    (ht : ∀ k, Integrable (t k) μ) (hM : ∀ k l, Integrable (M k l) (μ.prod μ)) :
    totalEnergy μ t M = ∑ a, oneBody μ t (P a) + ∑ a, ∑ b, pairTerm μ M (P a) (P b) := by
  have h1 : ∑ k, ∫ x, t k x ∂μ = ∑ a, oneBody μ t (P a) := by
    unfold oneBody
    rw [Finset.sum_comm]
    exact Finset.sum_congr rfl fun k _ => (sum_setIntegral_partition hP (ht k)).symm
  have h2 : ∑ k, ∑ l, ∫ z, M k l z ∂(μ.prod μ) = ∑ a, ∑ b, pairTerm μ M (P a) (P b) := by
    unfold pairTerm
    rw [← sum_four_comm (fun k l a b => pairInt μ (M k l) (P a) (P b))]
    exact Finset.sum_congr rfl fun k _ => Finset.sum_congr rfl fun l _ => pairInt_partition (hM k l) hP
  unfold totalEnergy
  rw [h1, h2]

/-- **Closure, intra and inter form.** The total is the sum over regions of the one-particle term plus the pair term of
the region with itself, plus the sum over ordered pairs of distinct regions of the pair terms. -/
theorem mcIqa_closure [DecidableEq κ] (hP : RegionPartition μ P) (t : σ → α → ℝ) (M : σ → σ → α × α → ℝ)
    (ht : ∀ k, Integrable (t k) μ) (hM : ∀ k l, Integrable (M k l) (μ.prod μ)) :
    totalEnergy μ t M
      = ∑ a, (oneBody μ t (P a) + pairTerm μ M (P a) (P a))
        + ∑ a, ∑ b ∈ univ.erase a, pairTerm μ M (P a) (P b) := by
  rw [totalEnergy_eq_sum hP t M ht hM, Finset.sum_add_distrib, add_assoc,
    sum_sum_erase univ (fun a b => pairTerm μ M (P a) (P b))]

/-- **Closure, self energy plus half the interactions.** With `E_self(Ω_a) = T(Ω_a) + V(Ω_a, Ω_a)` and
`E_int(Ω_a, Ω_b) = V(Ω_a, Ω_b) + V(Ω_b, Ω_a)`, the total is `Σ_a E_self + (1/2) Σ_a Σ_{b ≠ a} E_int`. -/
theorem mcIqa_closure_half [DecidableEq κ] (hP : RegionPartition μ P) (t : σ → α → ℝ) (M : σ → σ → α × α → ℝ)
    (ht : ∀ k, Integrable (t k) μ) (hM : ∀ k l, Integrable (M k l) (μ.prod μ)) :
    totalEnergy μ t M
      = ∑ a, eSelf (fun a => oneBody μ t (P a)) (fun a b => pairTerm μ M (P a) (P b)) a
        + 1 / 2 * ∑ a, ∑ b ∈ univ.erase a, eInt (fun a b => pairTerm μ M (P a) (P b)) a b := by
  rw [totalEnergy_eq_sum hP t M ht hM,
    group_energy (fun a => oneBody μ t (P a)) (fun a b => pairTerm μ M (P a) (P b)) univ]

omit [SFinite μ] [Fintype κ] in
/-- The pair term is its same-species and its mixed-species part. -/
theorem pairTerm_eq_same_add_mixed [DecidableEq σ] (M : σ → σ → α × α → ℝ) (A B : Set α) :
    pairTerm μ M A B = pairTermSame μ M A B + pairTermMixed μ M A B := by
  unfold pairTerm pairTermSame pairTermMixed
  rw [← Finset.sum_add_distrib]
  exact Finset.sum_congr rfl fun k _ => (Finset.add_sum_erase univ _ (mem_univ k)).symm

omit [SFinite μ] [Fintype σ] in
theorem sum_ab_sum_comm (s : Finset σ) (f : σ → κ → κ → ℝ) :
    ∑ a, ∑ b, ∑ l ∈ s, f l a b = ∑ l ∈ s, ∑ a, ∑ b, f l a b := by
  calc ∑ a, ∑ b, ∑ l ∈ s, f l a b = ∑ a, ∑ l ∈ s, ∑ b, f l a b :=
        Finset.sum_congr rfl fun a _ => Finset.sum_comm
    _ = ∑ l ∈ s, ∑ a, ∑ b, f l a b := Finset.sum_comm

/-- **The same-species pair terms close over the partition.** -/
theorem sum_pairTermSame (hP : RegionPartition μ P) (M : σ → σ → α × α → ℝ)
    (hM : ∀ k l, Integrable (M k l) (μ.prod μ)) :
    ∑ a, ∑ b, pairTermSame μ M (P a) (P b) = ∑ k, ∫ z, M k k z ∂(μ.prod μ) := by
  unfold pairTermSame
  rw [sum_ab_sum_comm univ (fun k a b => pairInt μ (M k k) (P a) (P b))]
  exact Finset.sum_congr rfl fun k _ => (pairInt_partition (hM k k) hP).symm

/-- **The mixed-species pair terms close over the partition.** -/
theorem sum_pairTermMixed [DecidableEq σ] (hP : RegionPartition μ P) (M : σ → σ → α × α → ℝ)
    (hM : ∀ k l, Integrable (M k l) (μ.prod μ)) :
    ∑ a, ∑ b, pairTermMixed μ M (P a) (P b) = ∑ k, ∑ l ∈ univ.erase k, ∫ z, M k l z ∂(μ.prod μ) := by
  unfold pairTermMixed
  rw [sum_ab_sum_comm univ (fun k a b => ∑ l ∈ univ.erase k, pairInt μ (M k l) (P a) (P b))]
  refine Finset.sum_congr rfl fun k _ => ?_
  rw [sum_ab_sum_comm (univ.erase k) (fun l a b => pairInt μ (M k l) (P a) (P b))]
  exact Finset.sum_congr rfl fun l _ => (pairInt_partition (hM k l) hP).symm

end Species

/-! ### The classical and the exchange-correlation split -/

section Split

variable [SFinite μ]

/-- The exchange-correlation part of a same-species pair density `ρ2` relative to the one-body density `ρ`:
`ρ_xc = 2 ρ2 - ρ ⊗ ρ`, so that `ρ2 = (1/2)(ρ ⊗ ρ + ρ_xc)`. -/
def xcPart (ρ : α → ℝ) (ρ2 : α × α → ℝ) : α × α → ℝ := fun z => 2 * ρ2 z - ρ z.1 * ρ z.2

/-- The correlation part of a mixed-species pair density `ρ2` relative to the one-body densities `ρk`, `ρl`:
`ρ_c = ρ2 - ρk ⊗ ρl`. -/
def corrPart (ρk ρl : α → ℝ) (ρ2 : α × α → ℝ) : α × α → ℝ := fun z => ρ2 z - ρk z.1 * ρl z.2

omit [MeasurableSpace α] [SFinite μ] in
theorem pair_density_split_same (ρ : α → ℝ) (ρ2 : α × α → ℝ) (z : α × α) :
    ρ2 z = (1 / 2) * (ρ z.1 * ρ z.2 + xcPart ρ ρ2 z) := by
  unfold xcPart
  ring

omit [MeasurableSpace α] [SFinite μ] in
theorem pair_density_split_mixed (ρk ρl : α → ℝ) (ρ2 : α × α → ℝ) (z : α × α) :
    ρ2 z = ρk z.1 * ρl z.2 + corrPart ρk ρl ρ2 z := by
  unfold corrPart
  ring

omit [SFinite μ] in
/-- **The regional pair term of a same-species pair density is half the classical term plus half the exchange-correlation
term**, for any kernel `w` and any two regions, when the kernel times the pair density and the kernel times the product of
the one-body densities are integrable over the product of the regions. -/
theorem pairInt_split_same (w : α × α → ℝ) (ρ : α → ℝ) (ρ2 : α × α → ℝ) (A B : Set α)
    (hcl : IntegrableOn (fun z => w z * (ρ z.1 * ρ z.2)) (A ×ˢ B) (μ.prod μ))
    (hp : IntegrableOn (fun z => w z * ρ2 z) (A ×ˢ B) (μ.prod μ)) :
    pairInt μ (fun z => w z * ρ2 z) A B
      = (1 / 2) * pairInt μ (fun z => w z * (ρ z.1 * ρ z.2)) A B
        + (1 / 2) * pairInt μ (fun z => w z * xcPart ρ ρ2 z) A B := by
  unfold pairInt
  have hxc : IntegrableOn (fun z => w z * xcPart ρ ρ2 z) (A ×ˢ B) (μ.prod μ) := by
    have e : (fun z => w z * xcPart ρ ρ2 z) = fun z => 2 * (w z * ρ2 z) - w z * (ρ z.1 * ρ z.2) := by
      funext z
      unfold xcPart
      ring
    rw [e]
    exact (hp.const_mul 2).sub hcl
  have e : (fun z => w z * ρ2 z)
      = fun z => (1 / 2) * (w z * (ρ z.1 * ρ z.2)) + (1 / 2) * (w z * xcPart ρ ρ2 z) := by
    funext z
    unfold xcPart
    ring
  rw [e, integral_add (hcl.const_mul _) (hxc.const_mul _), integral_const_mul, integral_const_mul]

omit [SFinite μ] in
/-- **The regional pair term of a mixed-species pair density is the Hartree term plus the correlation term.** -/
theorem pairInt_split_mixed (w : α × α → ℝ) (ρk ρl : α → ℝ) (ρ2 : α × α → ℝ) (A B : Set α)
    (hcl : IntegrableOn (fun z => w z * (ρk z.1 * ρl z.2)) (A ×ˢ B) (μ.prod μ))
    (hp : IntegrableOn (fun z => w z * ρ2 z) (A ×ˢ B) (μ.prod μ)) :
    pairInt μ (fun z => w z * ρ2 z) A B
      = pairInt μ (fun z => w z * (ρk z.1 * ρl z.2)) A B
        + pairInt μ (fun z => w z * corrPart ρk ρl ρ2 z) A B := by
  unfold pairInt
  have hc : IntegrableOn (fun z => w z * corrPart ρk ρl ρ2 z) (A ×ˢ B) (μ.prod μ) := by
    have e : (fun z => w z * corrPart ρk ρl ρ2 z) = fun z => w z * ρ2 z - w z * (ρk z.1 * ρl z.2) := by
      funext z
      unfold corrPart
      ring
    rw [e]
    exact hp.sub hcl
  have e : (fun z => w z * ρ2 z)
      = fun z => w z * (ρk z.1 * ρl z.2) + w z * corrPart ρk ρl ρ2 z := by
    funext z
    unfold corrPart
    ring
  rw [e, integral_add hcl hc]

/-- **The classical and exchange-correlation terms close over the partition.** The kernel-weighted same-species pair
density integrates over all space to half the sum over ordered pairs of regions of the classical terms plus half the
sum of the exchange-correlation terms, and each of the two terms closes by itself. -/
theorem closure_classical_xc [Fintype κ] (hP : RegionPartition μ P) (w : α × α → ℝ) (ρ : α → ℝ)
    (ρ2 : α × α → ℝ) (hcl : Integrable (fun z => w z * (ρ z.1 * ρ z.2)) (μ.prod μ))
    (hp : Integrable (fun z => w z * ρ2 z) (μ.prod μ)) :
    (∫ z, w z * (ρ z.1 * ρ z.2) ∂(μ.prod μ)
        = ∑ a, ∑ b, pairInt μ (fun z => w z * (ρ z.1 * ρ z.2)) (P a) (P b))
      ∧ (∫ z, w z * xcPart ρ ρ2 z ∂(μ.prod μ)
        = ∑ a, ∑ b, pairInt μ (fun z => w z * xcPart ρ ρ2 z) (P a) (P b))
      ∧ (∫ z, w z * ρ2 z ∂(μ.prod μ)
        = (1 / 2) * (∑ a, ∑ b, pairInt μ (fun z => w z * (ρ z.1 * ρ z.2)) (P a) (P b))
          + (1 / 2) * (∑ a, ∑ b, pairInt μ (fun z => w z * xcPart ρ ρ2 z) (P a) (P b))) := by
  have hxc : Integrable (fun z => w z * xcPart ρ ρ2 z) (μ.prod μ) := by
    have e : (fun z => w z * xcPart ρ ρ2 z) = fun z => 2 * (w z * ρ2 z) - w z * (ρ z.1 * ρ z.2) := by
      funext z
      unfold xcPart
      ring
    rw [e]
    exact (hp.const_mul 2).sub hcl
  refine ⟨pairInt_partition hcl hP, pairInt_partition hxc hP, ?_⟩
  rw [pairInt_partition hp hP, Finset.mul_sum, Finset.mul_sum, ← Finset.sum_add_distrib]
  refine Finset.sum_congr rfl fun a _ => ?_
  rw [Finset.mul_sum, Finset.mul_sum, ← Finset.sum_add_distrib]
  exact Finset.sum_congr rfl fun b _ =>
    pairInt_split_same w ρ ρ2 (P a) (P b) hcl.integrableOn hp.integrableOn

end Split

/-! ### Distinguishable Hartree-product species: no correlation between species -/

section Hartree

open QtaimProofs.Indices.Mixed
open scoped ComplexConjugate

variable {E P D : Type*} [Fintype E] [Fintype P] [Fintype D]

/-- A Hartree product state of one particle of each of three distinguishable species. -/
def prodState (φ : E → ℂ) (χ : P → ℂ) (ω : D → ℂ) : State E P D := fun e p d => φ e * χ p * ω d

/-- The mixed-species pair density of the first two species: the third is summed out. It is the diagonal of the
two-species reduced density matrix `rdmEP`. -/
def pairDensityEP (Ψ : State E P D) (e : E) (p : P) : ℝ := ∑ d, jointDensity Ψ e p d

/-- The one-body density of the first species. -/
def oneBodyE (Ψ : State E P D) (e : E) : ℝ := ∑ p, ∑ d, jointDensity Ψ e p d

/-- The one-body density of the second species. -/
def oneBodyP (Ψ : State E P D) (p : P) : ℝ := ∑ e, ∑ d, jointDensity Ψ e p d

omit [Fintype E] [Fintype P] [Fintype D] in
theorem jointDensity_prodState (φ : E → ℂ) (χ : P → ℂ) (ω : D → ℂ) (e : E) (p : P) (d : D) :
    jointDensity (prodState φ χ ω) e p d = Complex.normSq (φ e) * Complex.normSq (χ p) * Complex.normSq (ω d) := by
  simp [jointDensity, prodState, Complex.normSq_mul]

omit [Fintype E] [Fintype P] in
/-- The mixed pair density of a product state factorises, up to the norm of the traced species. -/
theorem pairDensityEP_prodState (φ : E → ℂ) (χ : P → ℂ) (ω : D → ℂ) (e : E) (p : P) :
    pairDensityEP (prodState φ χ ω) e p
      = Complex.normSq (φ e) * Complex.normSq (χ p) * ∑ d, Complex.normSq (ω d) := by
  unfold pairDensityEP
  simp only [jointDensity_prodState, ← Finset.mul_sum]

omit [Fintype E] in
theorem oneBodyE_prodState (φ : E → ℂ) (χ : P → ℂ) (ω : D → ℂ) (e : E) :
    oneBodyE (prodState φ χ ω) e
      = Complex.normSq (φ e) * (∑ p, Complex.normSq (χ p)) * ∑ d, Complex.normSq (ω d) := by
  unfold oneBodyE
  simp only [jointDensity_prodState, ← Finset.mul_sum, ← Finset.sum_mul]

omit [Fintype P] in
theorem oneBodyP_prodState (φ : E → ℂ) (χ : P → ℂ) (ω : D → ℂ) (p : P) :
    oneBodyP (prodState φ χ ω) p
      = (∑ e, Complex.normSq (φ e)) * Complex.normSq (χ p) * ∑ d, Complex.normSq (ω d) := by
  unfold oneBodyP
  simp only [jointDensity_prodState, ← Finset.mul_sum, ← Finset.sum_mul]

theorem jointMass_prodState (φ : E → ℂ) (χ : P → ℂ) (ω : D → ℂ) :
    jointMass (prodState φ χ ω)
      = (∑ e, Complex.normSq (φ e)) * (∑ p, Complex.normSq (χ p)) * ∑ d, Complex.normSq (ω d) := by
  unfold jointMass
  simp only [jointDensity_prodState, ← Finset.mul_sum, ← Finset.sum_mul]

/-- **For a product state the pair density times the total mass is the product of the one-body densities.** No
normalisation is assumed. -/
theorem pairDensityEP_mul_jointMass (φ : E → ℂ) (χ : P → ℂ) (ω : D → ℂ) (e : E) (p : P) :
    pairDensityEP (prodState φ χ ω) e p * jointMass (prodState φ χ ω)
      = oneBodyE (prodState φ χ ω) e * oneBodyP (prodState φ χ ω) p := by
  rw [pairDensityEP_prodState, oneBodyE_prodState, oneBodyP_prodState, jointMass_prodState]
  ring

/-- **The correlation part of the mixed-species pair density of a normalised Hartree product is zero.** -/
theorem rho_c_eq_zero (φ : E → ℂ) (χ : P → ℂ) (ω : D → ℂ) (hmass : jointMass (prodState φ χ ω) = 1)
    (e : E) (p : P) :
    pairDensityEP (prodState φ χ ω) e p
      - oneBodyE (prodState φ χ ω) e * oneBodyP (prodState φ χ ω) p = 0 := by
  have h := pairDensityEP_mul_jointMass φ χ ω e p
  rw [hmass, mul_one] at h
  rw [h, sub_self]

omit [Fintype E] [Fintype P] in
/-- **The two-species reduced density matrix of a Hartree product is the tensor product of the one-species matrices**
times the norm of the traced species. -/
theorem rdmEP_prodState (φ : E → ℂ) (χ : P → ℂ) (ω : D → ℂ) (e e' : E) (p p' : P) :
    rdmEP (prodState φ χ ω) (e, p) (e', p')
      = (φ e * conj (φ e')) * (χ p * conj (χ p')) * ((∑ d, Complex.normSq (ω d) : ℝ) : ℂ) := by
  simp only [rdmEP, Matrix.of_apply, prodState, map_mul, Complex.ofReal_sum, Complex.normSq_eq_conj_mul_self,
    Finset.mul_sum]
  refine Finset.sum_congr rfl fun d _ => ?_
  ring

/-- **No correlation energy between Hartree-product species, for any pair of regions.** If the pair density of two
species factorises, the correlation term of every kernel-weighted regional pair integral is zero, so the regional pair
term is the Hartree term alone. -/
theorem pairInt_corr_eq_zero [SFinite μ] (w : α × α → ℝ) (ρk ρl : α → ℝ) (ρ2 : α × α → ℝ)
    (h : ∀ z : α × α, ρ2 z = ρk z.1 * ρl z.2) (A B : Set α) :
    pairInt μ (fun z => w z * corrPart ρk ρl ρ2 z) A B = 0 := by
  unfold pairInt
  have e : (fun z => w z * corrPart ρk ρl ρ2 z) = fun _ => 0 := by
    funext z
    unfold corrPart
    rw [h z, sub_self, mul_zero]
  rw [e]
  simp

end Hartree

/-! ### Hartree products on measure spaces -/

section Continuum

variable {X Y Z : Type*} [MeasurableSpace X] [MeasurableSpace Y] [MeasurableSpace Z]

omit [MeasurableSpace X] [MeasurableSpace Y] in
/-- **The mixed pair density of a Hartree product of three species**, with the third integrated out, is the product of
the squared moduli of the first two factors times the norm of the third. -/
theorem hartree_pairDensity (νz : Measure Z) (φ : X → ℂ) (χ : Y → ℂ) (ω : Z → ℂ) (x : X) (y : Y) :
    ∫ z, ‖φ x * χ y * ω z‖ ^ 2 ∂νz = ‖φ x‖ ^ 2 * ‖χ y‖ ^ 2 * ∫ z, ‖ω z‖ ^ 2 ∂νz := by
  simp only [norm_mul, mul_pow]
  exact integral_const_mul (‖φ x‖ ^ 2 * ‖χ y‖ ^ 2) fun z => ‖ω z‖ ^ 2

/-- **For normalised factors the pair density is the product of the one-body densities: the correlation part is
zero.** The one-body density of the first species is the pair density integrated over the second, and conversely. -/
theorem hartree_pairDensity_eq_prod (νx : Measure X) (νy : Measure Y) (νz : Measure Z) (φ : X → ℂ) (χ : Y → ℂ)
    (ω : Z → ℂ) (hφ : ∫ x, ‖φ x‖ ^ 2 ∂νx = 1) (hχ : ∫ y, ‖χ y‖ ^ 2 ∂νy = 1)
    (hω : ∫ z, ‖ω z‖ ^ 2 ∂νz = 1) (x : X) (y : Y) :
    ∫ z, ‖φ x * χ y * ω z‖ ^ 2 ∂νz
      = (∫ y', ∫ z, ‖φ x * χ y' * ω z‖ ^ 2 ∂νz ∂νy) * (∫ x', ∫ z, ‖φ x' * χ y * ω z‖ ^ 2 ∂νz ∂νx) := by
  simp only [hartree_pairDensity νz _ _ ω, hω, mul_one]
  rw [integral_const_mul, hχ, integral_mul_const, hφ]
  ring

end Continuum

end QtaimProofs.McIqa
