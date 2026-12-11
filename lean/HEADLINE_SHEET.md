# Headline sheet: candidates after the merge of 2026-12-04

Written by an AI agent for the maintainer. **Every theorem here is proposed; nothing is approved or reviewed, and nothing here may be cited as proved.** This sheet does not mark any headline: `annotations.txt` keeps the earlier numbered list in `HEADLINES.md`, and `approvals.json` is untouched. The register IDs refer to entries of `POSTULATES.md` version 1.0, which the maintainer has approved as entries; that approves no theorem, and an entry marked open or regularity is not thereby shown.

To adopt a statement: give it a `headline:` number in `annotations.txt`, copy the wording wanted into its `plain`, `assumes` and `not` lines, and run the check. `STANDARD.md` asks for 10 to 15 headlines in all, so adopting from this sheet means replacing entries of the current 15. An independent review of the words (`STANDARD.md`) has not been made.

## Counts

| Stream | Modules | Declarations | Theorems | Candidates marked |
|---|---|---|---|---|
| before the merge | 14 | 261 | 173 | 4 |
| core | 8 | 124 | 103 | 9 |
| dirac | 8 | 301 | 232 | 11 |
| dirac-stress | 6 | 160 | 134 | 6 |
| basins | 6 | 119 | 95 | 5 |
| certify | 6 | 125 | 59 | 6 |
| topology | 5 | 95 | 71 | 6 |
| indices | 12 | 204 | 172 | 9 |
| integrals | 9 | 184 | 152 | 4 |
| open-atom | 9 | 201 | 146 | 9 |
| **total** | **83** | **1774** | **1337** | **69** |

Modules exclude the generated `AxiomsCheck` (84 files with it). Axioms used anywhere: `Classical.choice`, `Quot.sound`, `propext` (the three standard ones); added axioms: 0; `sorry`: 0. Headlines approved: 0. Unnamed `example`s (checked, not listed): 8.

## The short sheet (ranked)

### 1. Dirac: what covariance fixes in a boundary current

`QtaimProofs.Lorentz.covariant_divergence_on_shell`. Status: **proposed**

- **In words:** In the standard representation, let Q^mu be psi-bar M^mu psi plus a one-covariant-derivative term with constant matrices N^{mu nu} (with its Hermitian partner), where M and N obey the infinitesimal Lorentz vector and tensor rules, are parity even, and gamma0 M^mu-dagger gamma0 = M^mu. Then there is one real number lambda, the same for every potential, charge, mass and twice continuously differentiable Dirac solution on an open set, such that div Q = lambda box(psi-bar psi) there.
- **Register entries (approved entries):** A1, C1, F1
- **Does not show:** Anything about Q itself on a surface: only its divergence (hence the net flux through a closed surface) is fixed. That finite Lorentz covariance implies the infinitesimal rules; representation independence; time reversal; currents with two or more derivatives; that this class is the right one physically.

```lean
QtaimProofs.Lorentz.covariant_divergence_on_shell (M : Fin 4 → Matrix (Fin 4) (Fin 4) ℂ)
  (N : Fin 4 → Fin 4 → Matrix (Fin 4) (Fin 4) ℂ) (M_vector : QtaimProofs.Lorentz.IsVector M)
  (M_parity : QtaimProofs.Lorentz.ParityEvenVector M)
  (M_real : ∀ (μ : Fin 4), QtaimProofs.Lorentz.gam 0 * (M μ).conjTranspose * QtaimProofs.Lorentz.gam 0 = M μ)
  (N_tensor : QtaimProofs.Lorentz.IsTensor N) (N_parity : QtaimProofs.Lorentz.ParityEvenTensor N) :
  ∃ lam,
    ∀ (A : Fin 4 → (Fin 4 → ℝ) → ℝ) (q m : ℝ) (ψ : (Fin 4 → ℝ) → Fin 4 → ℂ) (U : Set (Fin 4 → ℝ)),
      IsOpen U →
        ContDiffOn ℝ 2 ψ U →
          (∀ y ∈ U,
              QtaimProofs.diracOp QtaimProofs.Lorentz.gam (fun ν => A ν y) q m (ψ y) (QtaimProofs.spinorPartial ψ y) =
                0) →
            ∀ x ∈ U,
              ∑ μ,
                  QtaimProofs.Gordon.cpartial (QtaimProofs.Lorentz.current (QtaimProofs.Lorentz.gam 0) M N A q ψ μ) x
                    μ =
                ↑lam *
                  ∑ μ,
                    ∑ ν,
                      QtaimProofs.Lorentz.metric μ ν *
                        QtaimProofs.Gordon.cpartial
                          (fun y =>
                            QtaimProofs.Gordon.cpartial (QtaimProofs.Gordon.bil (QtaimProofs.Lorentz.gam 0) 1 ψ) y ν)
                          x μ
```

### 2. Dirac: the pointwise surface condition is not fixed

`QtaimProofs.Lorentz.same_divergence_different_normal_component`. Status: **proposed**

- **In words:** Two such currents, N = g and N = g + sigma, both infinitesimally covariant and parity even, have the same divergence everywhere on the explicit field exp(-imt)(-2z, x+iy, 0, 0), and at the point (t,x,y,z) = (0,1,0,0) the y component of the first vanishes while that of the second does not.
- **Register entries (approved entries):** A1, C1, F1
- **Does not show:** That the field solves the free Dirac equation (the supporting theorem Lorentz.witness_solves), or that the two divergences agree on every solution (supporting). The field is not normalisable and is not an atom. Nothing selects either current.
- **Note:** Read with 1. The stream asks that the derivation notes be corrected to say net flux, not a pointwise surface (list in the merge report).

```lean
QtaimProofs.Lorentz.same_divergence_different_normal_component (m : ℝ) :
  (QtaimProofs.Lorentz.IsTensor (QtaimProofs.Lorentz.form 1 0 0 0) ∧
      QtaimProofs.Lorentz.ParityEvenTensor (QtaimProofs.Lorentz.form 1 0 0 0)) ∧
    (QtaimProofs.Lorentz.IsTensor (QtaimProofs.Lorentz.form 1 0 1 0) ∧
        QtaimProofs.Lorentz.ParityEvenTensor (QtaimProofs.Lorentz.form 1 0 1 0)) ∧
      (∀ (x : Fin 4 → ℝ),
          ∑ μ,
              QtaimProofs.Gordon.cpartial
                (QtaimProofs.Lorentz.current (QtaimProofs.Lorentz.gam 0) 0 (QtaimProofs.Lorentz.form 1 0 0 0)
                  (fun x x_1 => 0) 0 (QtaimProofs.Lorentz.witness m) μ)
                x μ =
            ∑ μ,
              QtaimProofs.Gordon.cpartial
                (QtaimProofs.Lorentz.current (QtaimProofs.Lorentz.gam 0) 0 (QtaimProofs.Lorentz.form 1 0 1 0)
                  (fun x x_1 => 0) 0 (QtaimProofs.Lorentz.witness m) μ)
                x μ) ∧
        QtaimProofs.Lorentz.current (QtaimProofs.Lorentz.gam 0) 0 (QtaimProofs.Lorentz.form 1 0 0 0) (fun x x_1 => 0) 0
              (QtaimProofs.Lorentz.witness m) 2 ![0, 1, 0, 0] =
            0 ∧
          QtaimProofs.Lorentz.current (QtaimProofs.Lorentz.gam 0) 0 (QtaimProofs.Lorentz.form 1 0 1 0) (fun x x_1 => 0)
              0 (QtaimProofs.Lorentz.witness m) 2 ![0, 1, 0, 0] ≠
            0
```

### 3. Dirac: the regional action identity, any measurable region

`QtaimProofs.Action.regional_action_derivative_of_vanishing`. Status: **proposed**

- **In words:** Let psi and eta be once continuously differentiable, the potentials continuous, and the symmetrised first-order Lagrangian of psi zero on a compact set K. Let Omega_e be measurable subsets of K whose symmetric difference with Omega_0 has volume tending to zero. Then the derivative at e = 0 of the integral over Omega_e of the Lagrangian of psi + e eta is the integral over Omega_0 of its part linear in eta; the motion of the region contributes no term.
- **Register entries (approved entries):** B4, C1, F1, F3
- **Does not show:** A surface (flux) form (see 4, boxes only); nonlinear variations; that any particular family of atomic regions is continuous in measure; Maxwell-field wall terms.

```lean
QtaimProofs.Action.regional_action_derivative_of_vanishing.{u_1, u_2} {d : Type u_1} {s : Type u_2} [Fintype d]
  [Fintype s] [DecidableEq d] (γ0 : Matrix s s ℂ) (γ : d → Matrix s s ℂ) (A : d → (d → ℝ) → ℝ) (q m : ℝ)
  (F1_A : ∀ (ν : d), Continuous (A ν)) (ψ η : (d → ℝ) → s → ℂ) (F1_psi : ContDiff ℝ 1 ψ) (F1_eta : ContDiff ℝ 1 η)
  (K : Set (d → ℝ)) (hK : IsCompact K) (Ω : ℝ → Set (d → ℝ)) (meas : ∀ (ε : ℝ), MeasurableSet (Ω ε))
  (sub : ∀ (ε : ℝ), Ω ε ⊆ K)
  (cont : Filter.Tendsto (fun ε => MeasureTheory.volume (symmDiff (Ω ε) (Ω 0))) (nhds 0) (nhds 0))
  (onshell : ∀ x ∈ K, QtaimProofs.Action.lag γ0 γ A q m ψ x = 0) :
  HasDerivAt (fun ε => ∫ (x : d → ℝ) in Ω ε, QtaimProofs.Action.lag γ0 γ A q m (QtaimProofs.Action.varied ψ η ε) x)
    (∫ (x : d → ℝ) in Ω 0, QtaimProofs.Action.linearised γ0 γ A q m ψ η x) 0
```

### 4. Dirac: the same identity as a surface flux, boxes

`QtaimProofs.Action.regional_action_identity_box`. Status: **proposed**

- **In words:** Let gamma^mu-dagger gamma0 = gamma0 gamma^mu, the potentials be continuous and psi, eta once continuously differentiable. If psi solves the Dirac equation on a compact set containing the regions Omega_e, which are measurable and continuous in measure, and Omega_0 is a box, then that derivative is the flux of (i/2)(psi-bar gamma^mu eta - eta-bar gamma^mu psi) through the faces of the box.
- **Register entries (approved entries):** B4, C1, F1, F3
- **Does not show:** Curved regions or atomic basins; that this flux vanishes anywhere; Schwinger's principle itself.

```lean
QtaimProofs.Action.regional_action_identity_box.{u_2} {s : Type u_2} [Fintype s] {n : ℕ} (γ0 : Matrix s s ℂ)
  (γ : Fin (n + 1) → Matrix s s ℂ) (A : Fin (n + 1) → (Fin (n + 1) → ℝ) → ℝ) (q m : ℝ)
  (C1_adj : ∀ (μ : Fin (n + 1)), (γ μ).conjTranspose * γ0 = γ0 * γ μ) (F1_A : ∀ (ν : Fin (n + 1)), Continuous (A ν))
  (ψ η : (Fin (n + 1) → ℝ) → s → ℂ) (F1_psi : ContDiff ℝ 1 ψ) (F1_eta : ContDiff ℝ 1 η) (K : Set (Fin (n + 1) → ℝ))
  (hK : IsCompact K) (Ω : ℝ → Set (Fin (n + 1) → ℝ)) (meas : ∀ (ε : ℝ), MeasurableSet (Ω ε)) (sub : ∀ (ε : ℝ), Ω ε ⊆ K)
  (cont : Filter.Tendsto (fun ε => MeasureTheory.volume (symmDiff (Ω ε) (Ω 0))) (nhds 0) (nhds 0))
  (a b : Fin (n + 1) → ℝ) (hab : a ≤ b) (box : Ω 0 = Set.Icc a b)
  (C1_dirac : ∀ x ∈ K, QtaimProofs.diracOp γ (fun ν => A ν x) q m (ψ x) (QtaimProofs.spinorPartial ψ x) = 0) :
  HasDerivAt
    (fun ε => ∫ (x : Fin (n + 1) → ℝ) in Ω ε, QtaimProofs.Action.lag γ0 γ A q m (QtaimProofs.Action.varied ψ η ε) x)
    (QtaimProofs.Action.flux a b (QtaimProofs.Action.boundaryCurrent γ0 γ ψ η)) 0
```

### 5. Schroedinger open atom: where the net-flux condition comes from

`QtaimProofs.OpenAtom.variation_eq_current_add_net_flux`. Status: **proposed**

- **In words:** With W once, the solution and the trial variation (any) three times and the family of maps of a box twice continuously differentiable, for a one-particle stationary solution at the image points, written on the box: the first variation of the functional G equals the flux of the generator current through the unvaried boundary plus one quarter of the first variation N' of the net flux of grad rho (N' exists).
- **Register entries (approved entries):** B4, B5, C6, E1, F1, F3, F4
- **Does not show:** That a principle should demand the current form (B5 is a choice); that pointwise zero flux is forced; that any family of regions satisfies N' = 0 for every variation; basins; point nuclei; many particles. The supporting statement variation_is_current_iff gives the equivalence: current form exactly when N' = 0.

```lean
QtaimProofs.OpenAtom.variation_eq_current_add_net_flux {n : ℕ} {W u v α β : QtaimProofs.OpenAtom.Vec n → ℝ}
  (hW : ContDiff ℝ 1 W) (hu : ContDiff ℝ 3 u) (hv : ContDiff ℝ 3 v) (hα : ContDiff ℝ 3 α) (hβ : ContDiff ℝ 3 β)
  {Θ : ℝ × QtaimProofs.OpenAtom.Vec n → QtaimProofs.OpenAtom.Vec n} (hΘ : ContDiff ℝ 2 Θ)
  (a b : QtaimProofs.OpenAtom.Vec n) (hab : a ≤ b)
  (heq : ∀ ξ ∈ Set.Icc a b, QtaimProofs.OpenAtom.StatAt W u v (Θ (0, ξ))) :
  ∃ N',
    HasDerivAt (QtaimProofs.OpenAtom.Nval u v α β Θ a b) N' 0 ∧
      HasDerivAt (QtaimProofs.OpenAtom.Gval W u v α β Θ a b)
        (QtaimProofs.Open.boxFlux a b
            (QtaimProofs.OpenAtom.pullFlux (QtaimProofs.OpenAtom.slc Θ 0)
              (QtaimProofs.OpenAtom.halfCur u v α β ∘ QtaimProofs.OpenAtom.slc Θ 0)) +
          1 / 4 * N')
        0
```

### 6. A vanishing net flux does not select the surface

`QtaimProofs.OpenAtom.Line.net_flux_does_not_select`. Status: **proposed**

- **In words:** For the free solution sin x exp(-i t/2) in one dimension, every interval of length pi has zero integrated Lagrangian at every time, while the interval starting at pi/4 has density derivative 1 at both ends.
- **Register entries (approved entries):** B4, B5, C6, E1, F1, F3
- **Does not show:** Anything about molecules, three dimensions or normalisable states.
- **Note:** Nonrelativistic counterpart of 2.

```lean
QtaimProofs.OpenAtom.Line.net_flux_does_not_select :
  (∀ (p : ℝ × ℝ),
      QtaimProofs.OpenAtom.Line.SchrAt (fun x => 0) QtaimProofs.OpenAtom.Line.waveU QtaimProofs.OpenAtom.Line.waveV p) ∧
    (∀ (c t : ℝ),
        ∫ (x : ℝ) in c..c + Real.pi,
            QtaimProofs.OpenAtom.Line.lagDens (fun x => 0) QtaimProofs.OpenAtom.Line.waveU
              QtaimProofs.OpenAtom.Line.waveV (t, x) =
          0) ∧
      ∀ (t : ℝ),
        QtaimProofs.OpenAtom.Line.dX
              (QtaimProofs.OpenAtom.Line.rho QtaimProofs.OpenAtom.Line.waveU QtaimProofs.OpenAtom.Line.waveV)
              (t, Real.pi / 4) =
            1 ∧
          QtaimProofs.OpenAtom.Line.dX
              (QtaimProofs.OpenAtom.Line.rho QtaimProofs.OpenAtom.Line.waveU QtaimProofs.OpenAtom.Line.waveV)
              (t, Real.pi / 4 + Real.pi) =
            1
```

### 7. Dirac-Maxwell: total momentum balance on a box

`QtaimProofs.DiracStress.total_force_box`. Status: **proposed**

- **In words:** For a c-number Dirac field of charge -1, with c not zero, Hermitian alpha and beta obeying the Dirac multiplication table, and twice continuously differentiable spinor and potentials, on a box at rest where the Dirac equation holds near every point and Maxwell's equations hold with the electron and external sources: each component of the total momentum in the box (symmetrised matter tensor plus field) changes at minus the integral of the Lorentz force on the external sources, minus the flux of (symmetrised matter flux minus Maxwell stress) through the faces.
- **Register entries (approved entries):** A3, B2, C1, D1, E4, F1
- **Does not show:** That the symmetrised tensor is preferred (E5 is a default; conservation does not choose); derivation from an action; moving or curved regions; atoms; existence of solutions beyond uniform witnesses. One c-number spinor: no positive-energy projector (departs from the C2 default) and the electron's own field acts on it.
- **Note:** Departs from default C2.

```lean
QtaimProofs.DiracStress.total_force_box.{u_1} {s : Type u_1} [Fintype s] [DecidableEq s] (c : ℝ)
  (α : Fin 3 → Matrix s s ℂ) (β : Matrix s s ℂ) (A : Fin 3 → QtaimProofs.Maxwell.ST → ℝ)
  (φ : QtaimProofs.Maxwell.ST → ℝ) (ψ : QtaimProofs.Maxwell.ST → s → ℂ) (ρx : QtaimProofs.Maxwell.ST → ℝ)
  (Jx : QtaimProofs.Maxwell.VF) (A3_c : c ≠ 0) (C1_herm : ∀ (k : Fin 3), (α k).conjTranspose = α k)
  (C1_herm_beta : β.conjTranspose = β) (S : Fin 3 → Matrix s s ℂ)
  (C1_matrices : QtaimProofs.Squared.DiracMatrices α β S) (F1_psi : ContDiff ℝ 2 ψ)
  (F1_A : ∀ (k : Fin 3), ContDiff ℝ 2 (A k)) (F1_phi : ContDiff ℝ 2 φ) (a b : Fin 3 → ℝ) (hab : a ≤ b) (t : ℝ)
  (C1_dirac : ∀ x ∈ Set.Icc a b, ∀ᶠ (q : ℝ × (Fin (2 + 1) → ℝ)) in nhds (t, x), QtaimProofs.Open.DiracAt c α β A φ ψ q)
  (D1_maxwell : ∀ x ∈ Set.Icc a b, QtaimProofs.DiracStress.CoupledAt c α A φ ψ ρx Jx (t, x)) (i : Fin 3) :
  HasDerivAt (fun τ => ∫ (x : Fin 3 → ℝ) in Set.Icc a b, QtaimProofs.DiracStress.totMom c α A φ ψ i (τ, x))
    ((∫ (x : Fin 3 → ℝ) in Set.Icc a b,
        -QtaimProofs.Maxwell.lorentz c (QtaimProofs.DiracStress.elec c A φ) (QtaimProofs.DiracStress.mag A) ρx Jx i
            (t, x)) -
      QtaimProofs.Open.boxFlux a b fun j x => QtaimProofs.DiracStress.totFlux c α A φ ψ i j (t, x))
    t
```

### 8. Dirac: charge balance in a box (layer 0)

`QtaimProofs.Open.dirac_charge_balance_box`. Status: **proposed**

- **In words:** For Hermitian alpha and beta and a once continuously differentiable spinor field obeying the Dirac equation at every point of a box at time t, the integral of psi^dagger psi over the box changes at minus the outward flux of c psi^dagger alpha psi.
- **Register entries (approved entries):** B2, C1, F1, F3
- **Does not show:** Existence of solutions; moving or curved regions; atoms.

```lean
QtaimProofs.Open.dirac_charge_balance_box.{u_1} {n : ℕ} {s : Type u_1} [Fintype s] [DecidableEq s] (c : ℝ)
  (α : Fin (n + 1) → Matrix s s ℂ) (β : Matrix s s ℂ) (hα : ∀ (k : Fin (n + 1)), (α k).conjTranspose = α k)
  (hβ : β.conjTranspose = β) (A : Fin (n + 1) → ℝ × (Fin (n + 1) → ℝ) → ℝ) (φ : ℝ × (Fin (n + 1) → ℝ) → ℝ)
  (ψ : ℝ × (Fin (n + 1) → ℝ) → s → ℂ) (hψ : ContDiff ℝ 1 ψ) (a b : Fin (n + 1) → ℝ) (hab : a ≤ b) (t : ℝ)
  (heq : ∀ x ∈ Set.Icc a b, QtaimProofs.Open.DiracAt c α β A φ ψ (t, x)) :
  HasDerivAt (fun τ => ∫ (x : Fin (n + 1) → ℝ) in Set.Icc a b, QtaimProofs.Open.density ψ (τ, x))
    (-QtaimProofs.Open.boxFlux a b fun k x => QtaimProofs.Open.current c α ψ k (t, x)) t
```

### 9. J0 surfaces tend to Bader's condition, under a stated convergence

`QtaimProofs.Select.zero_flux_limit_moving`. Status: **proposed**

- **In words:** If grad J0 of a family of states converges locally uniformly, as c grows, to grad(phi^dagger phi), points x_c tend to x, normals n_c tend to n, and grad J0(x_c).n_c = 0 for all large c, then grad(phi^dagger phi)(x).n = 0.
- **Register entries (approved entries):** B2, C1, C4, E1, E2, F1, S5
- **Does not show:** That the convergence holds for any family of Dirac solutions; that the surfaces or basins converge; existence of the points.

```lean
QtaimProofs.Select.zero_flux_limit_moving {m : ℕ} (family : ℝ → QtaimProofs.Select.DiracState m)
  (φ : { φ // ContDiff ℝ 2 φ })
  (h :
    TendstoLocallyUniformly (fun c => QtaimProofs.Select.grad (QtaimProofs.Select.j0 (family c)))
      (QtaimProofs.Select.grad (QtaimProofs.Select.sqDensity ↑φ)) Filter.atTop)
  (xc : ℝ → QtaimProofs.Select.Space) (x : QtaimProofs.Select.Space) (hx : Filter.Tendsto xc Filter.atTop (nhds x))
  (nc : ℝ → QtaimProofs.Select.Space) (n : QtaimProofs.Select.Space) (hn : Filter.Tendsto nc Filter.atTop (nhds n))
  (hz :
    ∀ᶠ (c : ℝ) in Filter.atTop, ∑ k, QtaimProofs.Select.grad (QtaimProofs.Select.j0 (family c)) (xc c) k * nc c k = 0) :
  ∑ k, QtaimProofs.Select.grad (QtaimProofs.Select.sqDensity ↑φ) x k * n k = 0
```

### 10. When attraction basins cover space (property S3)

`QtaimProofs.Basins.ae_basin_max_of_morse`. Status: **proposed**

- **In words:** Let rho on R^n be twice continuously differentiable, positive almost everywhere, tending to zero at infinity, with every critical point of positive density nondegenerate. Then almost every point lies in the basin, under the gradient flow, of a critical point whose Hessian is negative definite.
- **Register entries (approved entries):** F1, S3
- **Does not show:** That any molecular or atomic density meets these hypotheses; finitely many maxima; anything about basin boundaries or zero flux; point nuclei (cusps).
- **Note:** The basins stream delivered no annotations; its register tags and wording here were assigned during the merge.

```lean
QtaimProofs.Basins.ae_basin_max_of_morse {n : ℕ} {ρ : (Fin n → ℝ) → ℝ} (h : ContDiff ℝ 2 ρ)
  (pos : ∀ᵐ (x : Fin n → ℝ), 0 < ρ x) (dec : Filter.Tendsto ρ (Filter.cocompact (Fin n → ℝ)) (nhds 0))
  (m : QtaimProofs.Basins.Morse ρ) :
  ∀ᵐ (x : Fin n → ℝ),
    ∃ p,
      QtaimProofs.Basins.gradient ρ p = 0 ∧
        (∀ (v : Fin n → ℝ), v ≠ 0 → v ⬝ᵥ (QtaimProofs.Basins.hessian ρ p).mulVec v < 0) ∧
          x ∈ QtaimProofs.Basins.basin (QtaimProofs.Basins.gradient ρ) p
```

### 11. S3 can fail for a smooth decaying density

`QtaimProofs.Basins.shell_not_covered`. Status: **proposed**

- **In words:** For the density exp(-(r^2-1)^2) in space, no countable family of points has gradient-flow basins that cover almost every point.
- **Register entries (approved entries):** F1, S3
- **Does not show:** That this density comes from any equation; anything about uncountable families or other densities.
- **Note:** Read with 10: it shows a hypothesis there cannot simply be dropped. Register tags and wording assigned during the merge.

```lean
QtaimProofs.Basins.shell_not_covered.{u_1} {I : Type u_1} [Countable I] (a : I → QtaimProofs.Select.Space) :
  ¬∀ᵐ (x : QtaimProofs.Select.Space),
      ∃ i, x ∈ QtaimProofs.Basins.basin (QtaimProofs.Basins.gradient QtaimProofs.Basins.shellDensity) (a i)
```

### 12. K - G with complex orbitals and a vector potential

`QtaimProofs.Core.ckineticK_sub_ckineticG`. Status: **proposed**

- **In words:** For finitely many complex orbitals with any real occupations in a real vector potential, with pi = -i grad + A/c, at a point where the orbitals are twice continuously differentiable and A differentiable, K - G = -(1/4) Laplacian of the density.
- **Register entries (approved entries):** C1, E4, F1
- **Does not show:** Any wave equation, spinors or spin-magnetic terms, any integral over an atom. Uses a Cartesian Laplacian; not shown here to reduce to existing headline 1. c = 0 is allowed only because Lean sets x/0 = 0.

```lean
QtaimProofs.Core.ckineticK_sub_ckineticG.{u_1} {n : ℕ} {ι : Type u_1} [Fintype ι] (c : ℝ)
  (A : Fin (n + 1) → QtaimProofs.Core.Pt n → ℝ) (occ : ι → ℝ) (ψ : ι → QtaimProofs.Core.Pt n → ℂ)
  (x : QtaimProofs.Core.Pt n) (hψ : ∀ (a : ι), ContDiffAt ℝ 2 (ψ a) x)
  (hA : ∀ (k : Fin (n + 1)), DifferentiableAt ℝ (A k) x) :
  QtaimProofs.Core.ckineticK c A occ ψ x - QtaimProofs.Core.ckineticG c A occ ψ x =
    -(1 / 4) * QtaimProofs.lap (QtaimProofs.Core.cdensity occ ψ) x
```

### 13. The critical-point count of a molecule, smooth densities

`QtaimProofs.Topo.poincare_hopf_molecule`. Status: **proposed**

- **In words:** For a three times continuously differentiable function on three-space whose gradient points inward outside some ball and whose critical points are exactly a finite set of nondegenerate points, n - b + r - c = 1, counting points with 3, 2, 1 and 0 negative Hessian eigenvalues.
- **Register entries (approved entries):** F1, F6
- **Does not show:** Nuclear cusps; degenerate points; that any computed list is complete; basins; that the density of any state points inward.
- **Note:** The inward hypothesis is the content of register entry F7 (approved); the stream's annotation predates F7 and does not yet tag it.

```lean
QtaimProofs.Topo.poincare_hopf_molecule {ρ : QtaimProofs.Topo.Pt 2 → ℝ} (hρ : ContDiff ℝ 3 ρ)
  (hin : QtaimProofs.Topo.InwardAtInfinity (QtaimProofs.Topo.grad ρ)) (S : Finset (QtaimProofs.Topo.Pt 2))
  (hS : ∀ (x : QtaimProofs.Topo.Pt 2), QtaimProofs.Topo.grad ρ x = 0 ↔ x ∈ S)
  (hnd : ∀ z ∈ S, (QtaimProofs.Topo.hess ρ z).det ≠ 0) :
  ↑(QtaimProofs.Topo.countType ρ S 3) - ↑(QtaimProofs.Topo.countType ρ S 2) + ↑(QtaimProofs.Topo.countType ρ S 1) -
      ↑(QtaimProofs.Topo.countType ρ S 0) =
    1
```

### 14. A checked certificate gives all critical points

`QtaimProofs.Certify.Certificate.sound`. Status: **proposed**

- **In words:** For a model given as a sum of spherical Gaussians with rational data, if the Lean checker accepts a certificate, then the critical points of the model on all of space are exactly one in each isolating box, as many as there are boxes, each with invertible Hessian and the numbers of positive and negative eigenvalues the checker reads.
- **Register entries (approved entries):** F1, F6, G2, G3
- **Does not show:** Anything about densities from basis sets, about the C library's certified flag, or that a certificate exists.

```lean
QtaimProofs.Certify.Certificate.sound {m n : ℕ} (G : QtaimProofs.Certify.GModel m n)
  (c : QtaimProofs.Certify.Certificate n) (h : QtaimProofs.Certify.Certificate.check G c = true) :
  {x | fderiv ℝ G.f x = 0}.ncard = c.ks.length ∧
    (∀ (x : Fin n → ℝ), fderiv ℝ G.f x = 0 → ∃ K ∈ c.ks, x ∈ K.B.set) ∧
      ∀ K ∈ c.ks,
        ∃ x ∈ K.B.set,
          fderiv ℝ G.f x = 0 ∧
            (∀ z ∈ K.B.set, fderiv ℝ G.f z = 0 → z = x) ∧
              HasFDerivAt G.grad (QtaimProofs.Certify.jac (G.hess x)) x ∧
                (G.hess x).det ≠ 0 ∧
                  ∃ (hH : (G.hess x).IsHermitian),
                    QtaimProofs.numPos hH = QtaimProofs.Certify.KCert.pos G K ∧
                      QtaimProofs.numNeg hH = QtaimProofs.Certify.KCert.neg G K
```

### 15. Virial balance of a zero-flux region

`QtaimProofs.OpenAtom.schroedinger_virial_zero_flux`. Status: **proposed**

- **In words:** For a three times continuously differentiable solution of the stationary one-particle Schroedinger equation on all space, with a once continuously differentiable potential, and a smooth image of a box (written on the box) with zero pulled-back flux of grad rho on every face, the Jacobian-weighted integral of 2G - rho x.grad V equals minus the pulled-back surface virial.
- **Register entries (approved entries):** B4, B5, C6, E1, E4, F1, F3, F4
- **Does not show:** 2T = -V (the surface virial remains); that any such region exists for a given state; many electrons; basins; point nuclei.

```lean
QtaimProofs.OpenAtom.schroedinger_virial_zero_flux {n : ℕ} {V : QtaimProofs.OpenAtom.Vec n → ℝ}
  {ψ : QtaimProofs.OpenAtom.Vec n → ℂ} (E : ℝ) (hψ : ContDiff ℝ 3 ψ) (hV : ContDiff ℝ 1 V)
  (heq : ∀ (y : QtaimProofs.Core.Pt n), QtaimProofs.Core.ham V ψ y = ↑E * ψ y)
  {Φ : QtaimProofs.OpenAtom.Vec n → QtaimProofs.OpenAtom.Vec n} (hΦ : ContDiff ℝ 2 Φ) (a b : QtaimProofs.OpenAtom.Vec n)
  (hab : a ≤ b)
  (hflux : QtaimProofs.OpenAtom.ZeroPullFlux Φ ((QtaimProofs.OpenAtom.gradVec fun y => Complex.normSq (ψ y)) ∘ Φ) a b) :
  ∫ (ξ : QtaimProofs.OpenAtom.Vec n) in Set.Icc a b,
      QtaimProofs.OpenAtom.jac Φ ξ * QtaimProofs.OpenAtom.virialSource V ψ (Φ ξ) =
    -QtaimProofs.Open.boxFlux a b (QtaimProofs.OpenAtom.pullFlux Φ (QtaimProofs.OpenAtom.surfaceVirialField ψ ∘ Φ))
```

Definitions each statement rests on are printed in `HEADLINES.md` (section Candidates) and `STATEMENTS.md`; the standard requires reading them before approval.

## Register entries: proposals not in `POSTULATES.md`

Not added. Every register ID used by an annotation is present in version 1.0 (the check enforces this). The topology stream's proposed F7 is now in the register and approved; its annotations do not yet cite it. The dirac stream proposes, without assigning IDs:

| Proposal | Hypothesis it would name | Used by |
|---|---|---|
| choice entry: admissible Lagrangian representatives (beside E1, E2) | added current: bilinear, constant coefficients, at most one covariant derivative, Lorentz vector/tensor, parity even, real | `Lorentz.covariant_divergence_on_shell` (sheet 1) |
| regularity entry, or an extension of F4; bears on B5 | region family measurable, inside a compact set, continuous in measure | `Action.regional_action_derivative*` (sheet 3, 4) |
| choice entry under B4: admissible variations | linear variations; test variations compactly supported inside the box; face conditions on value and first derivative | `Action` |

## Appendix A: the current numbered list in `HEADLINES.md` (unchanged, proposed)

1. `QtaimProofs.kineticK_sub_kineticG` (F1)
2. `QtaimProofs.type_invariant_under_congruence` (none)
3. `QtaimProofs.rank_eq_numPos_add_numNeg` (none) (marked there: proposed for demotion)
4. `QtaimProofs.integral_lap_eq_zero` (F1)
5. `QtaimProofs.diracLagrangian_eq_zero_of_dirac` (B4, C1) (marked there: proposed for demotion)
6. `QtaimProofs.Squared.squared_dirac_pointwise` (C1, F1)
7. `QtaimProofs.dirac_current_conserved` (B2, C1, F1, F3)
8. `QtaimProofs.first_variation_on_solution` (B4, E1, F1, F3)
9. `QtaimProofs.Dyadic.bivector_commutator` (none)
10. `QtaimProofs.Dyadic.bivector_comm_ι` (none) (marked there: proposed for demotion)
11. `QtaimProofs.Dyadic.recover_entry` (none)
12. `QtaimProofs.Dyadic.bivector_not_multiplicative` (none) (marked there: proposed for demotion)
13. `QtaimProofs.Dyadic.bivector_grade_four_counterexample` (none)
14. `QtaimProofs.Dyadic.recover_loses_ww` (none)
15. `QtaimProofs.Dyadic.vacuum_matrix_units` (none)

Overlaps with the short sheet: 12 extends the subject of current headline 1 (neither is shown to imply the other); 5 concerns the same question as current headline 8 on moving regions rather than a fixed box.

## Appendix B: the other candidates marked by the streams

Words are the annotation words (the streams'; for basins written during the merge), unreviewed. Some lean on a neighbouring statement; where marked, the words were expanded on this sheet only and the annotation is unchanged. All proposed.


### before the merge

- `Open.dirac_regional_lagrangian_zero` (B4, C1, F1, F3). For any set of spacetime points and any measure, if psi is differentiable and obeys the Dirac equation at every point of the set, the integral over it of the symmetrised first-order Lagrangian density is zero.
- `Select.Selector.additivity` (S3). For a selector satisfying S3, the integral of an integrable quantity over space is the sum of its integrals over the atoms.

### core

- `Core.box_virial_stationary` (C6, E4, F1, F3). For a stationary solution on all space, the box integral of 2G - rho x.grad V, minus a quarter of the flux of grad rho, plus the flux of x.sigma, is zero.
- `Core.ckineticG_gauge` (D2, F1). G is unchanged by the gauge transformation where chi and the orbitals are differentiable.
- `Core.ckineticK_gauge` (D2, E4, F1). K is unchanged by the gauge transformation where chi and the orbitals are twice continuously differentiable and A differentiable.
- `Core.criticalType_comp` (F1). If phi has invertible Jacobian at x and phi x is a critical point of f, then x is a critical point of f after phi and the two Hessians have equal numbers of positive and of negative eigenvalues and equal rank.
- `Core.hydrogen_box_gauss` (C4, C6, F1). On a box containing the origin in its interior, the Laplacian of exp(-2r)/pi is integrable and its integral equals the flux of the gradient through the faces.
- `Core.local_ehrenfest` (C6, E4, F1, F3). If i d_t psi = H psi near a point at time t, the time derivative of the momentum density there is minus the density times d_k V plus the divergence of the stress.
- `Core.punctured_box_gauss` (F1). For nested boxes and a field continuously differentiable at every point of the outer box outside the open inner box, the integral of the divergence between them is the outer flux minus the inner flux.
- `Core.stationary_local_virial` (C6, E4, F1, F3). If H psi = E psi near a point with E real, then there 2G - (1/4) Laplacian rho - rho x.grad V + div(x.sigma) = 0.

### dirac

- `Action.dirac_stationary_add_divergence_iff` (B4, C1, F1, F3). With gamma0 Hermitian and of square one: the first-order Dirac action of a box plus the integral over the box of the divergence of any current built from the point, the field and its first derivative (continuously differentiable along the varied fields) is stationary under all smooth variations compactly supported inside the box exactly when psi satisfies the Dirac equation at every interior point.
- `Gauge.diracAt_gauge_iff` (C1, D2, F1). For c not zero and chi, psi differentiable at a point: the atomic-unit Dirac equation holds there for exp(i chi/c) psi with potentials A - grad chi and phi + d_t chi / c exactly when it holds for psi with A and phi.
- `Gordon.gordon_decomposition` (A1, B2, C1, F1). With psi-bar = psi^dagger gamma0 and sigma^{mu nu} = (i/2)(gamma^mu gamma^nu - gamma^nu gamma^mu): where a differentiable spinor field satisfies the Dirac equation (i gamma^mu (d_mu + i q A_mu) - m) psi = 0, 2m psi-bar gamma^mu psi equals sum_nu [i eta^{mu nu}(psi-bar d_nu psi - d_nu psi-bar psi) - 2 q A_nu eta^{mu nu} psi-bar psi] plus sum_nu d_nu (psi-bar sigma^{mu nu} psi).
- `Lorentz.tensor_classification` (A1, C1, F1). Every family N^{mu nu} of 4x4 matrices with [N^{mu nu}, gamma_a gamma_b / 2] = g^{mu a} N^{b nu} - g^{mu b} N^{a nu} + g^{nu a} N^{mu b} - g^{nu b} N^{mu a} for a < b is g^{mu nu}(c1 + c2 gamma5) + (c3 + c4 gamma5) sigma^{mu nu}.
- `Maxwell.force_balance_box` (A3, D1, F1). For once continuously differentiable E and B satisfying Maxwell's equations in a box at time t, the rate of change of the field momentum in the box is the flux of the Maxwell stress through its faces minus the integral of the Lorentz force density.
- `Maxwell.poynting_box` (A3, D1, F1). For once continuously differentiable E and B satisfying Maxwell's equations in a box at time t, the field energy in the box changes at the rate minus the integral of J.E minus the outward flux of the Poynting vector.
- `SquaredTime.squared_dirac_time` (C1, F1). For c not zero, smooth time-dependent potentials A, phi and 4x4 matrices with alpha_k^2 = beta^2 = 1, alpha_1 alpha_2 = -alpha_2 alpha_1 = i Sigma_3 and cyclically, alpha_k beta + beta alpha_k = 0: a smooth spinor with (i d_t + phi) psi = (c alpha.pi + c^2 beta) psi, where pi = -i grad + A/c, satisfies (pi^2 + Sigma.B/c - (i/c) alpha.E) psi = (i d_t + phi)^2 psi / c^2 - c^2 psi, with E = -grad phi - d_t A/c and B = curl A.

### dirac-stress

- `DiracStress.matter_torque_box_canonical` (A3, B2, C1, D1, E4, F1). Open box: d/dt of orbital plus spin angular momentum is the integrated moment of force minus the face flux of orbital and spin fluxes.
- `DiracStress.momentum_balance_symmetric` (A3, B2, C1, D1, E4, F1). For a Dirac field obeying its equation near a point, d_t of the symmetrised matter momentum density plus the divergence of the symmetrised matter flux equals the Lorentz force density on the electron field. (Words expanded on this sheet.)
- `DiracStress.spin_balance` (A3, C1, D1, E4, F1). On solutions at a point: d_t s_ij + sum_k d_k sigma_ijk = Pi_ij - Pi_ji.
- `DiracStress.total_momentum_symmetric` (A3, B2, C1, D1, E4, F1). At a point where the Dirac equation holds nearby and Maxwell's equations hold with electron and external sources, d_t of symmetrised matter momentum plus field momentum, plus the divergence of symmetrised matter flux minus Maxwell stress, equals minus the Lorentz force density on the external sources. (Words expanded on this sheet.)
- `DiracStress.total_virial_box` (A3, B2, C1, D1, E4, F1). Open box, matter and field: d/dt of x.(total momentum) is the integral of -x.f_ext + u - c^2 psi^dagger beta psi + field energy density, minus the face flux of x_i (Pi_sym - T)_ij.

### basins

- `Basins.basinPartition_of_peaks` (F1, S3). For rho twice continuously differentiable on R^n, positive almost everywhere, tending to zero at infinity, with countably many critical points where positive: if distinct labelled points include every peak (critical point of positive density without a direction of positive curvature), their basins are Borel, disjoint and cover almost every point.
- `Basins.two_partition` (B2, C1, C4, E2, F1, S1, S2, S3, S4, S5, S6). For one explicit two-nucleus spinor state with J0 = exp(-((x0^2-1)^2 + x1^2 + x2^2)), the basins of the J0 selector's two attractors partition space up to measure zero (property S3).
- `Basins.volume_stable_zero` (F1, S3). Let V be a once continuously differentiable flow on R^n and Z any set of points at each of which the derivative of V is a symmetric matrix with a direction v such that v.Av > 0. Then the points having a trajectory that tends to a point of Z form a set of volume zero.

### certify

- `Certify.TwoGaussian.three_critical_points` (F1, F6, G3). The function exp(-|x-e|^2) + exp(-|x+e|^2) on R^3, e = (1,0,0), has exactly three critical points: the origin, with one positive and two negative Hessian eigenvalues, and one in each of two stated boxes around plus and minus (0.9575,0,0), with three negative ones; all three Hessians are invertible.
- `Certify.inertia_interval` (F6, G2). If a midpoint H0, a radius E and a matrix P satisfy a row dominance inequality with margin, every symmetric H within E of H0 is invertible with the numbers of positive and negative eigenvalues read from the diagonal of P transpose H0 P.
- `Certify.krawczyk` (F1, G2, G3). If F has derivative J on a box with positive half widths r, y bounds the absolute components of C F at the centre, M bounds the entries of 1 minus C J on the box, and y plus M r is below r in every component, then F has exactly one zero in the box, every zero in the box is interior, C is invertible and J is invertible on the box.
- `Certify.mem_convexHull_of_ggrad_eq_zero` (F1, G3). With at least one term and positive weights and exponents, every zero of the gradient lies in the convex hull of the centres.
- `Certify.sampled_jacobian_test_not_sufficient` (F1, G2, G3). There is a field on R^3 whose Jacobian equals the identity at all 27 points with coordinates -1, 0, 1, whose value at the centre is componentwise at most one half, and which has no zero in the box of half width 1.

### topology

- `Topo.bondPath_on_line` (F1, F6). Suppose the gradient of a density along the line p + s v is g(s) v with g once continuously differentiable, zero at a < c < b, negative on (a,c) and positive on (c,b). Then the two segments are ascent paths from the point at c to the points at a and at b. (Words expanded on this sheet.)
- `Topo.critical_of_symmetric` (F1). If a point is fixed by affine symmetries whose linear parts leave no nonzero linear functional invariant, the derivative vanishes there. Its author calls it supporting rather than headline.
- `Topo.poincare_hopf_crystal` (F1, F6). For a C3 function whose gradient has period 1 in every coordinate, with one listed representative of every critical point up to integer translations, all nondegenerate, n - b + r - c = 0.
- `Topo.relation_does_not_prove_completeness` (F1, F6, G3). Some C3 function meeting all hypotheses of the counting relation has three critical points and a one-point sublist that also satisfies n - b + r - c = 1.
- `Topo.sum_sign_det_of_inward` (F1, F6). For a C2 field pointing inward at infinity whose zeros are the nondegenerate points of a finite set, the signs of the Jacobian determinant sum to (-1) to the power of the dimension.

### indices

- `Indices.deloc_detLaw` (B2, B3, F1, G1, S3). The delocalization index of disjoint regions is 2 tr(S^A S^B).
- `Indices.exists_negative_deloc` (B2, B3, S3). A normalised antisymmetric two-particle amplitude and two disjoint regions with delocalization index -1/2.
- `Indices.loc_add_half_sum_deloc` (B2, S3). For every state and partition: localization index plus half the delocalization indices with all other regions equals the population.
- `Indices.loc_group` (B2, S3). The localization index of a group is the members' localization indices plus half the delocalization indices of ordered distinct member pairs.
- `Indices.number_distribution` (B2, B3, F1, G1, S3). The probability of exactly n particles of a determinant in a region is that of independent two-valued variables with the eigenvalues of S as chances.
- `Indices.pairForm_sqrt_self_neg` (F1, G1). With square-root weights and occupations at most 1, the pair form is negative at coincident points where an orbital with fractional occupation does not vanish.
- `Indices.product_sum_rule_iff` (F1, G1). With occupations in [0, 1] product weights obey it for a region exactly when each orbital has occupation 0 or 1 or a vanishing diagonal element there.
- `Indices.sqrt_sum_rule` (F1, G1). Square-root weights obey the sum rule for all occupations.
- `Indices.sum_cumulants_vanish` (G1, S3). For positive semidefinite matrices summing to the unit matrix, every derivative of order at least one of the sum of the first partial derivatives of the joint cumulant generating function vanishes. (Words expanded on this sheet.)

### integrals

- `Integrals.boys_table_truncation_rel` (none). Eight Taylor terms about a point within 0.05 err by at most 1.02e-15 times F_m(T).
- `Integrals.eri_primitive` (C3, C4). The two-electron integral of four primitives equals the prefactor times the double Hermite sum with sign and R.
- `Integrals.nuclear_attraction_primitive` (C3, C4). The attraction integral of two primitives to a unit point charge equals (2 pi/p) times the sum of E E E R.
- `Integrals.pairDensity_schwarz` (C3, C4). For two such densities with positive exponent sums, |(f|g)| <= sqrt(f|f) sqrt(g|g).

### open-atom

- `OpenAtom.balance_moving_image` (F1). If the continuity equation holds on the region at time t, the content of the density over a smooth moving image of a box, written on the box, changes at the rate of the pulled-back flux of density times boundary velocity minus the current.
- `OpenAtom.hasDerivAt_action` (B4, B5, C6, E1, F1, F3, F4). On a solution, for any smooth trial variation and any smooth family of moving images of a box, the first variation of the action written on the box is the change between the two times of the content of the generator plus the time integral of the surface term.
- `OpenAtom.image_gauss` (F1). For a twice differentiable map injective on a box with non-negative Jacobian there, the integral of the divergence of a once differentiable field over the image set equals the pulled-back flux through the faces of the box.
- `OpenAtom.regional_lagrangian_zero_of_zero_flux` (B4, B5, C6, E1, F1, F3, F4). If the pulled-back flux of the density gradient vanishes on every face, the Jacobian-weighted integral over the box of the Lagrangian density of a solution at the image points vanishes at that time.
- `OpenAtom.transport` (F1). For a jointly twice differentiable family of maps of a box and a once differentiable field, the rate of change of the integral over the moving image, written on the box, is the integral of the field's partial derivative plus the pulled-back flux of field times boundary velocity.
- `OpenAtom.variation_equivalent_functional` (B4, B5, C6, E1, F1, F3, F4). Subtracting lambda over four times the integral of the Laplacian of the density from the functional written on the box gives the same current plus (1 - lambda)/4 times the variation of the net flux; at lambda = 1 no condition on the region remains.

Named by a stream as worth citing but not marked: `OpenAtom.variation_is_current_iff`, `OpenAtom.hasDerivAt_action` companion `surfTerm_eq_current_net_flux`, `OpenAtom.sector_integral_lap_eq_zero`, `OpenAtom.regional_action`, `OpenAtom.Line.wave_zero_flux_interval`, `Basins.ae_basin_peak_of_converges` (**conditional**: assumes that almost every trajectory has a limit).

## Appendix C: results proved more than once (kept, not merged)

- Box divergence theorem for a time slice or box: `Core.box_gauss`, `OpenAtom.box_gauss`, `Open.integral_divergence_slice`.
- Differentiation under a regional integral: `OpenAtom.hasDerivAt_integral_compact` generalises `Open.hasDerivAt_regionIntegral`.
- The smooth-function operator layer of `SquaredDiracFields` (static) is repeated over spacetime in `DiracSquaredTime`.
- Invariance of critical-point type: `Core.criticalType_comp` (smooth changes of coordinates) covers the affine case in `Topo.type_of_symmetric` / `hess_of_invariant`; `QtaimProofs.type_invariant_under_congruence` is the matrix statement. No lemma links `Topo.grad`/`hess` to `Core.hessianMatrix`.
- Continuity: `Maxwell.electron_source_continuity` states the charge four-current form beside `Open.dirac_continuity`.
- One-dimensional and general forms of the open-atom statements: `OpenAtom.Line.*` beside `OpenAtom.*` (`variation_eq_current_add_net_flux`, `regional_lagrangian`, `lagDens_on_solution`).
- Same short name, separate definitions per namespace (for example `grad`, `hess`, `jac`, `stress`, `density`, `current`, `contDiff_coord`): no clash, but check the namespace when reading.
