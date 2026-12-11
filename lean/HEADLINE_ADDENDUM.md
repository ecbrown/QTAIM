# Headline addendum: candidates from the second merge of 2026-12-04

Written by an AI agent for the maintainer, beside `HEADLINE_SHEET.md`, which is not changed. **Every theorem here is proposed; nothing is approved or reviewed, and nothing here may be cited as proved.** Nothing is marked as a headline in `annotations.txt`, and `approvals.json` is untouched. The words are the annotation words (the streams'; for the Gaussian-basis densities written during this merge), not independently reviewed. Where a note and the words differ in strength, read the Lean statement.

Of the 33 theorems listed here, 17 carry `candidate: yes` in `annotations.txt` and also appear in the generated `HEADLINES.md`. The other 16 are candidates only on this sheet; their Assumes and Does not show lines are mostly the wording of their module, and the Note line, where present, narrows it. They are: `BasinInt.setIntegral_divg_smul_eq_zero`, `BasinInt.basin_integral_laplacian`, `BasinInt.schwartz_basin_integral_laplacian`, `BasinInt.setIntegral_kineticK_eq_kineticG`, `BasinInt.hasDerivAt_G_over_atoms`, `BasinInt.hasDerivAt_integral_image_flow`, `BasinInt.two_atoms_laplacian`, `BasinInt.weight_needed`, `Cusps.point_box_force`, `Densities.H2.topology`, `Densities.H2.census`, `Densities.planes_not_inward`, `Densities.Orbitals.inward_of_diffuse`, `Densities.Orbitals.rho_ae_pos`, `Densities.volume_zeros_of_analytic`, `Densities.shell_uncountable`.

## Integral identities on basins (`BasinInt*`)

Suggested first if few: 1, 2, 4. Definitions an approver would have to approve with them: `BasinInt.Tame`, `BasinInt.Invariant`. `Invariant` quantifies over solutions defined for all times; without completeness of the flow it can hold with nothing to check (`completeness_needed`).

### 1.

#### `QtaimProofs.BasinInt.setIntegral_divg_smul_eq_zero`

Status: **proposed**. Register entries (as the ledger lists them): E1, F1, F3.

- **In words:** On a measurable invariant region, if div(gV) and |gV|/(1+|x|) are integrable there, the integral of div(gV) over it is zero.
- **Assumes:** A bounded Lipschitz C1 field (for a density: C2 with bounded Lipschitz gradient); measurable invariant regions; the integrability written in each statement.
- **Does not show:** Zero flux only as an identity of volume integrals tested against functions: no surface, no normal, no pointwise condition. Point nuclei and cusps excluded.
- **Note:** No surface, normal or pointwise zero flux.

```lean
QtaimProofs.BasinInt.setIntegral_divg_smul_eq_zero {n : ℕ} {V : (Fin n → ℝ) → Fin n → ℝ}
  (h : QtaimProofs.BasinInt.Tame V) {Ω : Set (Fin n → ℝ)} (mΩ : MeasurableSet Ω)
  (inv : QtaimProofs.BasinInt.Invariant V Ω) {g : (Fin n → ℝ) → ℝ} (cg : ContDiff ℝ 1 g)
  (iF : MeasureTheory.IntegrableOn (fun x => ‖g x • V x‖ / (1 + ‖x‖)) Ω MeasureTheory.volume)
  (idiv : MeasureTheory.IntegrableOn (QtaimProofs.BasinInt.divg fun y => g y • V y) Ω MeasureTheory.volume) :
  ∫ (x : Fin n → ℝ) in Ω, QtaimProofs.BasinInt.divg (fun y => g y • V y) x = 0
```

### 2.

#### `QtaimProofs.BasinInt.basin_integral_laplacian`

Status: **proposed**. Register entries (as the ledger lists them): E1, F1, F3.

- **In words:** The same on a basin of the gradient flow.
- **Assumes:** A bounded Lipschitz C1 field (for a density: C2 with bounded Lipschitz gradient); measurable invariant regions; the integrability written in each statement.
- **Does not show:** Zero flux only as an identity of volume integrals tested against functions: no surface, no normal, no pointwise condition. Point nuclei and cusps excluded.
- **Note:** Add twice continuous differentiability of the density to read `gradient rho` as the true gradient. Cusps excluded.

```lean
QtaimProofs.BasinInt.basin_integral_laplacian {n : ℕ} {ρ : (Fin n → ℝ) → ℝ}
  (h : QtaimProofs.BasinInt.Tame (QtaimProofs.Basins.gradient ρ)) (a : Fin n → ℝ)
  (ig :
    MeasureTheory.IntegrableOn (fun x => ‖QtaimProofs.Basins.gradient ρ x‖ / (1 + ‖x‖))
      (QtaimProofs.Basins.basin (QtaimProofs.Basins.gradient ρ) a) MeasureTheory.volume)
  (il :
    MeasureTheory.IntegrableOn (QtaimProofs.BasinInt.laplacian ρ)
      (QtaimProofs.Basins.basin (QtaimProofs.Basins.gradient ρ) a) MeasureTheory.volume) :
  ∫ (x : Fin n → ℝ) in QtaimProofs.Basins.basin (QtaimProofs.Basins.gradient ρ) a, QtaimProofs.BasinInt.laplacian ρ x =
    0
```

### 3.

#### `QtaimProofs.BasinInt.schwartz_basin_integral_laplacian`

Status: **proposed**. Register entries (as the ledger lists them): E1, F1.

- **In words:** For every Schwartz function and every point, the Laplacian integrates to zero over the basin of the point.
- **Assumes:** A bounded Lipschitz C1 field (for a density: C2 with bounded Lipschitz gradient); measurable invariant regions; the integrability written in each statement.
- **Does not show:** Zero flux only as an identity of volume integrals tested against functions: no surface, no normal, no pointwise condition. Point nuclei and cusps excluded.
- **Note:** The only hypothesis is that the density is a Schwartz function; the module wording under Assumes is more general than needed here.

```lean
QtaimProofs.BasinInt.schwartz_basin_integral_laplacian {n : ℕ} (ρ : SchwartzMap (Fin n → ℝ) ℝ) (a : Fin n → ℝ) :
  ∫ (x : Fin n → ℝ) in QtaimProofs.Basins.basin (QtaimProofs.Basins.gradient ⇑ρ) a,
      QtaimProofs.BasinInt.laplacian (⇑ρ) x =
    0
```

### 4.

#### `QtaimProofs.BasinInt.setIntegral_kineticK_eq_kineticG`

Status: **proposed**. Register entries (as the ledger lists them): C6, E1, E4, F1, F3.

- **In words:** On a region invariant under the gradient flow of the density, the two kinetic energy densities of complex orbitals in a vector potential have equal integrals, under the stated integrability.
- **Assumes:** Smooth wave functions on all space, a density with bounded Lipschitz gradient, the integrability written in each statement.
- **Does not show:** Volume integrals only. The surface virial and the generator current are not turned into surface integrals. Continuity of a family of basins is assumed. Point nuclei excluded.

```lean
QtaimProofs.BasinInt.setIntegral_kineticK_eq_kineticG.{u_1} {n : ℕ} {ι : Type u_1} [Fintype ι] (c : ℝ)
  (A : Fin (n + 1) → QtaimProofs.Core.Pt n → ℝ) (occ : ι → ℝ) (ψ : ι → QtaimProofs.Core.Pt n → ℂ)
  (hψ : ∀ (a : ι), ContDiff ℝ 2 (ψ a)) (hA : ∀ (k : Fin (n + 1)), Differentiable ℝ (A k))
  (h : QtaimProofs.BasinInt.Tame (QtaimProofs.Basins.gradient (QtaimProofs.Core.cdensity occ ψ)))
  {Ω : Set (QtaimProofs.Core.Pt n)} (mΩ : MeasurableSet Ω)
  (inv : QtaimProofs.BasinInt.Invariant (QtaimProofs.Basins.gradient (QtaimProofs.Core.cdensity occ ψ)) Ω)
  (ig :
    MeasureTheory.IntegrableOn (fun x => ‖QtaimProofs.Basins.gradient (QtaimProofs.Core.cdensity occ ψ) x‖ / (1 + ‖x‖))
      Ω MeasureTheory.volume)
  (il :
    MeasureTheory.IntegrableOn (QtaimProofs.BasinInt.laplacian (QtaimProofs.Core.cdensity occ ψ)) Ω
      MeasureTheory.volume)
  (iG : MeasureTheory.IntegrableOn (QtaimProofs.Core.ckineticG c A occ ψ) Ω MeasureTheory.volume) :
  MeasureTheory.IntegrableOn (QtaimProofs.Core.ckineticK c A occ ψ) Ω MeasureTheory.volume ∧
    ∫ (x : QtaimProofs.Core.Pt n) in Ω, QtaimProofs.Core.ckineticK c A occ ψ x =
      ∫ (x : QtaimProofs.Core.Pt n) in Ω, QtaimProofs.Core.ckineticG c A occ ψ x
```

### 5.

#### `QtaimProofs.BasinInt.hasDerivAt_G_over_atoms`

Status: **proposed**. Register entries (as the ledger lists them): B4, B5, C6, E1, E4, F1, F3, F4.

- **In words:** For a stationary state and admissible regions whose integrals of the generator current divergence are continuous, G over the regions has derivative equal to that integral over the unvaried region.
- **Assumes:** Smooth wave functions on all space, a density with bounded Lipschitz gradient, the integrability written in each statement.
- **Does not show:** Volume integrals only. The surface virial and the generator current are not turned into surface integrals. Continuity of a family of basins is assumed. Point nuclei excluded.
- **Note:** The continuity along the family is assumed; the only example has a constant region and zero derivative. Not a surface integral.

```lean
QtaimProofs.BasinInt.hasDerivAt_G_over_atoms {n : ℕ} {W u v α β : QtaimProofs.Core.Pt n → ℝ} (hu : ContDiff ℝ 3 u)
  (hv : ContDiff ℝ 3 v) (hα : ContDiff ℝ 3 α) (hβ : ContDiff ℝ 3 β)
  (st : ∀ (x : QtaimProofs.OpenAtom.Vec n), QtaimProofs.OpenAtom.StatAt W u v x) (Ω : ℝ → Set (QtaimProofs.Core.Pt n))
  (atom : ∀ᶠ (s : ℝ) in nhds 0, QtaimProofs.BasinInt.AtomAt u v α β (Ω s) s)
  (g0 : MeasureTheory.Integrable (QtaimProofs.Basins.gradient (QtaimProofs.OpenAtom.rhoS u v)) MeasureTheory.volume)
  (g1 :
    MeasureTheory.Integrable (QtaimProofs.Basins.gradient (QtaimProofs.OpenAtom.deltaRhoS u v α β))
      MeasureTheory.volume)
  (g2 : MeasureTheory.Integrable (QtaimProofs.Basins.gradient (QtaimProofs.OpenAtom.rhoS α β)) MeasureTheory.volume)
  (l0 : MeasureTheory.Integrable (QtaimProofs.lap (QtaimProofs.OpenAtom.rhoS u v)) MeasureTheory.volume)
  (l1 : MeasureTheory.Integrable (QtaimProofs.lap (QtaimProofs.OpenAtom.deltaRhoS u v α β)) MeasureTheory.volume)
  (l2 : MeasureTheory.Integrable (QtaimProofs.lap (QtaimProofs.OpenAtom.rhoS α β)) MeasureTheory.volume)
  (G1 : MeasureTheory.Integrable (QtaimProofs.OpenAtom.gLin W u v α β) MeasureTheory.volume)
  (G2 : MeasureTheory.Integrable (QtaimProofs.OpenAtom.gDens W α β) MeasureTheory.volume)
  (cont :
    Filter.Tendsto
      (fun s =>
        ∫ (x : QtaimProofs.Core.Pt n) in Ω s, QtaimProofs.OpenAtom.divg (QtaimProofs.OpenAtom.halfCur u v α β) x)
      (nhds 0)
      (nhds
        (∫ (x : QtaimProofs.Core.Pt n) in Ω 0, QtaimProofs.OpenAtom.divg (QtaimProofs.OpenAtom.halfCur u v α β) x))) :
  HasDerivAt
    (fun s =>
      ∫ (x : QtaimProofs.Core.Pt n) in Ω s,
        QtaimProofs.OpenAtom.gDens W (fun y => u y + s * α y) (fun y => v y + s * β y) x)
    (∫ (x : QtaimProofs.Core.Pt n) in Ω 0, QtaimProofs.OpenAtom.divg (QtaimProofs.OpenAtom.halfCur u v α β) x) 0
```

### 6.

#### `QtaimProofs.BasinInt.hasDerivAt_integral_image_flow`

Status: **proposed**. Register entries (as the ledger lists them): F1, F3.

- **In words:** Reynolds transport at time zero for any measurable set carried by the flow: the rate is the integral over the set of div(theta V).
- **Assumes:** A measurable set carried by the flow of a time independent bounded Lipschitz C1 field.
- **Does not show:** No surface integral. That the basins of a time dependent density are carried by such a flow is shown only for rigid translation.

```lean
QtaimProofs.BasinInt.hasDerivAt_integral_image_flow {n : ℕ} {V : (Fin n → ℝ) → Fin n → ℝ}
  (h : QtaimProofs.BasinInt.Tame V) {Ω : Set (Fin n → ℝ)} (mΩ : MeasurableSet Ω) {θ : (Fin n → ℝ) → ℝ}
  (cθ : ContDiff ℝ 1 θ) (iθ : MeasureTheory.Integrable θ MeasureTheory.volume)
  (iH : MeasureTheory.Integrable (fun x => (fderiv ℝ θ x) (V x)) MeasureTheory.volume) :
  HasDerivAt (fun t => ∫ (x : Fin n → ℝ) in QtaimProofs.BasinInt.flow h t '' Ω, θ x)
    (∫ (x : Fin n → ℝ) in Ω, QtaimProofs.BasinInt.divg (fun y => θ y • V y) x) 0
```

### 7.

#### `QtaimProofs.BasinInt.two_atoms_laplacian`

Status: **proposed**. Register entries (as the ledger lists them): E1, E2, F1, S3.

- **In words:** The two basins are disjoint, of positive volume, and the Laplacian integrates to zero on each.
- **Assumes:** The stated mathematical densities.
- **Does not show:** Not solutions of a molecular Schroedinger equation; the two-centre potential is chosen to fit the density.
- **Note:** Non-vacuity. Read with the next.

```lean
QtaimProofs.BasinInt.two_atoms_laplacian :
  Disjoint (QtaimProofs.Basins.basin (QtaimProofs.Basins.gradient QtaimProofs.Basins.twoDensity) ![1, 0, 0])
      (QtaimProofs.Basins.basin (QtaimProofs.Basins.gradient QtaimProofs.Basins.twoDensity) ![-1, 0, 0]) ∧
    ∀ (s : ℝ),
      s = 1 ∨ s = -1 →
        0 <
            MeasureTheory.volume
              (QtaimProofs.Basins.basin (QtaimProofs.Basins.gradient QtaimProofs.Basins.twoDensity) ![s, 0, 0]) ∧
          ∫ (x : Fin 3 → ℝ) in
              QtaimProofs.Basins.basin (QtaimProofs.Basins.gradient QtaimProofs.Basins.twoDensity) ![s, 0, 0],
              QtaimProofs.BasinInt.laplacian QtaimProofs.Basins.twoDensity x =
            0
```

### 8.

#### `QtaimProofs.BasinInt.weight_needed`

Status: **proposed**. Register entries (as the ledger lists them): E1, E2, F1, F3, S3.

- **In words:** With all other hypotheses met, the Laplacian integrates to a negative number over a basin: the weighted integrability of the gradient cannot be dropped.
- **Assumes:** The stated mathematical densities.
- **Does not show:** Not solutions of a molecular Schroedinger equation; the two-centre potential is chosen to fit the density.
- **Note:** Necessity of the integrability condition on the gradient.

```lean
QtaimProofs.BasinInt.weight_needed :
  QtaimProofs.BasinInt.Tame (QtaimProofs.Basins.gradient QtaimProofs.BasinInt.slowDensity) ∧
    QtaimProofs.Basins.basin (QtaimProofs.Basins.gradient QtaimProofs.BasinInt.slowDensity) 0 = Set.univ ∧
      MeasureTheory.IntegrableOn (QtaimProofs.BasinInt.laplacian QtaimProofs.BasinInt.slowDensity)
          (QtaimProofs.Basins.basin (QtaimProofs.Basins.gradient QtaimProofs.BasinInt.slowDensity) 0)
          MeasureTheory.volume ∧
        ∫ (x : Fin 3 → ℝ) in QtaimProofs.Basins.basin (QtaimProofs.Basins.gradient QtaimProofs.BasinInt.slowDensity) 0,
              QtaimProofs.BasinInt.laplacian QtaimProofs.BasinInt.slowDensity x <
            0 ∧
          ¬MeasureTheory.IntegrableOn
              (fun x => ‖QtaimProofs.Basins.gradient QtaimProofs.BasinInt.slowDensity x‖ / (1 + ‖x‖))
              (QtaimProofs.Basins.basin (QtaimProofs.Basins.gradient QtaimProofs.BasinInt.slowDensity) 0)
              MeasureTheory.volume
```

## Point and finite nuclei (`Cusps*`)

Admitting point nuclei departs from the approved C4/C5 default. `cuspAtom` is a new definition beside the approved selector design. The weakest-assumption review that `STANDARD.md` asks for has not been made.

### 1.

#### `QtaimProofs.Cusps.Singular.box_gauss`

Status: **proposed**. Register entries (as the ledger lists them): C4, F1.

- **In words:** For a function of the singular class the integral of the Laplacian over a box, singular points inside, equals the flux of the gradient through the faces.
- **Assumes:** A function twice continuously differentiable away from finitely many points with first derivatives O(r^-beta) and second O(r^-(beta+1)), 0 <= beta < dimension - 1; a box with no such point on its boundary. Departs from the approved C4/C5 default (finite nuclei): point singularities are admitted.
- **Does not show:** Atomic basins, curved surfaces, spheres, singular points on a face; that any wave-function density lies in the class.

```lean
QtaimProofs.Cusps.Singular.box_gauss {n : ℕ} {S : Finset (QtaimProofs.Core.Pt n)} {β : ℝ}
  {ρ : QtaimProofs.Core.Pt n → ℝ} (h : QtaimProofs.Cusps.Singular S β ρ) (h0 : 0 ≤ β) (hβ : β < ↑n)
  (a b : QtaimProofs.Core.Pt n) (hab : a ≤ b) (off : QtaimProofs.Cusps.OffBoundary S a b) :
  ∫ (x : QtaimProofs.Core.Pt n) in Set.Icc a b, QtaimProofs.lap ρ x =
    QtaimProofs.Open.boxFlux a b fun i => QtaimProofs.Core.pd i ρ
```

### 2.

#### `QtaimProofs.Cusps.point_box_virial`

Status: **proposed**. Register entries (as the ledger lists them): C4, C6, E4, F1, F3.

- **In words:** For a stationary one-orbital state, on a box containing point nuclei, the integral of 2G - rho x.grad V, minus a quarter of the flux of grad rho, plus the flux of x.sigma, is zero, the integral converging absolutely.
- **Assumes:** Dimension at least three; one particle of unit mass, one complex orbital of the class (C^3 away from the points, value and gradient bounded, Hessian O(1/r)); potential C^1 away from the points with gradient O(1/r^2); H psi = E psi, E real, away from the points; a box with no point on its boundary. Departs from the approved C4/C5 default (finite nuclei): point singularities are admitted.
- **Does not show:** A zero-flux basin; many electrons; Bader's atomic virial theorem; 2T + V = 0; that Coulomb eigenfunctions lie in the class (only the hydrogen-like exponential is checked).

```lean
QtaimProofs.Cusps.point_box_virial {n : ℕ} {S : Finset (QtaimProofs.Core.Pt n)} {ψ : QtaimProofs.Core.Pt n → ℂ}
  {V : QtaimProofs.Core.Pt n → ℝ} {E : ℝ} (hn : 2 ≤ n) (h : QtaimProofs.Cusps.CuspOrbital S 3 ψ)
  (hV : QtaimProofs.Cusps.CoulombLike S V) (heq : ∀ x ∉ S, QtaimProofs.Core.ham V ψ x = ↑E * ψ x)
  (a b : QtaimProofs.Core.Pt n) (hab : a ≤ b) (off : QtaimProofs.Cusps.OffBoundary S a b) :
  MeasureTheory.IntegrableOn
      (fun x => 2 * QtaimProofs.Core.gradKinetic ψ x - Complex.normSq (ψ x) * ∑ k, x k * QtaimProofs.Core.pd k V x)
      (Set.Icc a b) MeasureTheory.volume ∧
    ((∫ (x : QtaimProofs.Core.Pt n) in Set.Icc a b,
            2 * QtaimProofs.Core.gradKinetic ψ x - Complex.normSq (ψ x) * ∑ k, x k * QtaimProofs.Core.pd k V x) -
          1 / 4 * QtaimProofs.Open.boxFlux a b fun l => QtaimProofs.Core.pd l fun y => Complex.normSq (ψ y)) +
        QtaimProofs.Open.boxFlux a b (QtaimProofs.Core.virialFlux ψ) =
      0
```

### 3.

#### `QtaimProofs.Cusps.point_box_force`

Status: **proposed**. Register entries (as the ledger lists them): C4, C6, E4, F1, F3.

- **In words:** Force balance of a box containing point nuclei, stationary state.
- **Assumes:** Boxes; the function classes as written. Departs from the approved C4/C5 default (finite nuclei): point singularities are admitted.
- **Does not show:** Nothing about atomic basins; no eigenfunction is shown to lie in the classes.

```lean
QtaimProofs.Cusps.point_box_force {n : ℕ} {S : Finset (QtaimProofs.Core.Pt n)} {ψ : QtaimProofs.Core.Pt n → ℂ}
  {V : QtaimProofs.Core.Pt n → ℝ} {E : ℝ} (hn : 2 ≤ n) (h : QtaimProofs.Cusps.CuspOrbital S 3 ψ)
  (hV : QtaimProofs.Cusps.CoulombLike S V) (heq : ∀ x ∉ S, QtaimProofs.Core.ham V ψ x = ↑E * ψ x) (k : Fin (n + 1))
  (a b : QtaimProofs.Core.Pt n) (hab : a ≤ b) (off : QtaimProofs.Cusps.OffBoundary S a b) :
  MeasureTheory.IntegrableOn (fun x => Complex.normSq (ψ x) * QtaimProofs.Core.pd k V x) (Set.Icc a b)
      MeasureTheory.volume ∧
    ((-∫ (x : QtaimProofs.Core.Pt n) in Set.Icc a b, Complex.normSq (ψ x) * QtaimProofs.Core.pd k V x) +
        QtaimProofs.Open.boxFlux a b fun l => QtaimProofs.Core.stress k l ψ) =
      0
```

### 4.

#### `QtaimProofs.Cusps.mem_atom_iff_reaches`

Status: **proposed**. Register entries (as the ledger lists them): C4, E3, F1.

- **In words:** Away from the singular set, the atom of a singular or critical point consists exactly of the points whose gradient trajectory arrives there in finite or infinite time.
- **Assumes:** A density of the singular class with beta < 3; a starting point away from the singular set; an end point that is singular or critical. Departs from the approved C4/C5 default (finite nuclei): point singularities are admitted.
- **Does not show:** Anything about wave functions; the shape or surface of the atom. The atom is a new definition beside the approved selector design.

```lean
QtaimProofs.Cusps.mem_atom_iff_reaches {n : ℕ} {S : Finset (QtaimProofs.Core.Pt n)} {β : ℝ}
  {ρ : QtaimProofs.Core.Pt n → ℝ} (h : QtaimProofs.Cusps.Singular S β ρ) (hβ : β < 3) {x p : QtaimProofs.Core.Pt n}
  (hx : x ∉ S) (hp : p ∈ S ∨ QtaimProofs.Basins.gradient ρ p = 0) :
  x ∈ QtaimProofs.Cusps.cuspAtom S ρ p ↔ QtaimProofs.Cusps.Reaches S ρ x p
```

### 5.

#### `QtaimProofs.Cusps.ae_atom`

Status: **proposed**. Register entries (as the ledger lists them): C4, E3, F1, F6.

- **In words:** Almost every point lies in the atom of a singular point or of a critical point without positive curvature.
- **Assumes:** A density of the singular class with beta < 3, positive almost everywhere, vanishing at infinity, with countably many critical points away from the singular set (an assumption; that nondegeneracy implies it is not proved for this class). Departs from the approved C4/C5 default (finite nuclei): point singularities are admitted.
- **Does not show:** That a molecular density has countably many critical points; zero flux or regularity of atomic surfaces; finitely many atoms.

```lean
QtaimProofs.Cusps.ae_atom {n : ℕ} {S : Finset (QtaimProofs.Core.Pt n)} {β : ℝ} {ρ : QtaimProofs.Core.Pt n → ℝ}
  (h : QtaimProofs.Cusps.Singular S β ρ) (hβ : β < 3) (pos : ∀ᵐ (x : QtaimProofs.Core.Pt n), 0 < ρ x)
  (dec : Filter.Tendsto ρ (Filter.cocompact (QtaimProofs.Core.Pt n)) (nhds 0))
  (count : (QtaimProofs.Cusps.critAway S ρ).Countable) :
  ∀ᵐ (x : QtaimProofs.Core.Pt n),
    ∃ p, (p ∈ S ∨ p ∈ QtaimProofs.Cusps.peaksAway S ρ) ∧ x ∈ QtaimProofs.Cusps.cuspAtom S ρ p
```

### 6.

#### `QtaimProofs.Cusps.dominant_cusp_attracts`

Status: **proposed**. Register entries (as the ledger lists them): C4, E3, F1.

- **In words:** A dominant cusp draws in a whole ball, each point arriving within time distance over the constant.
- **Assumes:** A density of the singular class with beta < 3 whose radial derivative near the singular point is at most a negative constant. Departs from the approved C4/C5 default (finite nuclei): point singularities are admitted.
- **Does not show:** That a nucleus in a molecule satisfies this; the Kato cusp condition alone (a spherical average) does not imply it.

```lean
QtaimProofs.Cusps.dominant_cusp_attracts {n : ℕ} {S : Finset (QtaimProofs.Core.Pt n)} {β : ℝ}
  {ρ : QtaimProofs.Core.Pt n → ℝ} (h : QtaimProofs.Cusps.Singular S β ρ) (hβ : β < 3) {p : QtaimProofs.Core.Pt n}
  (hp : p ∈ S) {c : ℝ} (dom : QtaimProofs.Cusps.DominantCusp ρ p c) :
  ∃ δ > 0,
    ∀ (x : QtaimProofs.Core.Pt n),
      x ≠ p →
        QtaimProofs.Cusps.rad p x < δ →
          x ∈ QtaimProofs.Cusps.cuspAtom S ρ p ∧
            ∃ T,
              0 < T ∧
                T ≤ QtaimProofs.Cusps.rad p x / c ∧
                  ∃ γ,
                    γ 0 = x ∧
                      (∀ t ∈ Set.Ico 0 T, γ t ∉ S ∧ HasDerivAt γ (QtaimProofs.Basins.gradient ρ (γ t)) t) ∧
                        Filter.Tendsto γ (nhdsWithin T (Set.Iio T)) (nhds p)
```

### 7.

#### `QtaimProofs.Cusps.fourier_regularity`

Status: **proposed**. Register entries (as the ledger lists them): C6, F1, F3.

- **In words:** A state with integrable transform solving the Fourier-side equation for a potential with K moments is K+2 times continuously differentiable and solves H psi = E psi everywhere.
- **Assumes:** Conditional: a solution u is assumed. u and W integrable, W with moments up to order K, F^-1 W real, the Fourier-side equation almost everywhere.
- **Does not show:** Existence of such u for a given nucleus; that u integrable follows from the state being in a Sobolev space; point nuclei (their transform is not integrable).
- **Note:** Conditional: a state is assumed.

```lean
QtaimProofs.Cusps.fourier_regularity {n : ℕ} {W u : QtaimProofs.Core.Pt n → ℂ} {E : ℝ} {K : ℕ}
  (hu : MeasureTheory.Integrable u MeasureTheory.volume) (hW : MeasureTheory.Integrable W MeasureTheory.volume)
  (mW : QtaimProofs.Cusps.Moments K W) (real : ∀ (x : QtaimProofs.Core.Pt n), (QtaimProofs.Cusps.invF W x).im = 0)
  (heq : QtaimProofs.Cusps.FourierEquation W u E) :
  ContDiff ℝ (↑(K + 2)) (QtaimProofs.Cusps.invF u) ∧
    (ContDiff ℝ ↑K fun x => (QtaimProofs.Cusps.invF W x).re) ∧
      ∀ (x : QtaimProofs.Core.Pt n),
        QtaimProofs.Core.ham (fun y => (QtaimProofs.Cusps.invF W y).re) (QtaimProofs.Cusps.invF u) x =
          ↑E * QtaimProofs.Cusps.invF u x
```

### 8.

#### `QtaimProofs.Cusps.gaussian_nucleus_regularity`

Status: **proposed**. Register entries (as the ledger lists them): C4, C5, C6, E3, F1, F3.

- **In words:** Every state with integrable transform solving the Fourier-side equation for a Gaussian nucleus is smooth and solves the equation everywhere.
- **Assumes:** Conditional: a solution u is assumed, and the only one exhibited in Lean for this nucleus is zero (trivially). Three dimensions, one electron, a Gaussian nucleus, u integrable and solving the Fourier-side equation.
- **Does not show:** Existence of such a state; electron-electron interaction; other nuclear charge profiles.
- **Note:** Conditional: no nonzero state for this nucleus is exhibited.

```lean
QtaimProofs.Cusps.gaussian_nucleus_regularity (Z : ℝ) {a : ℝ} (ha : 0 < a) {u : QtaimProofs.Core.Pt 2 → ℂ} {E : ℝ}
  (hu : MeasureTheory.Integrable u MeasureTheory.volume)
  (heq : QtaimProofs.Cusps.FourierEquation (QtaimProofs.Cusps.nucleusHat Z a) u E) :
  (∀ (m : ℕ), ContDiff ℝ (↑m) (QtaimProofs.Cusps.invF u)) ∧
    ∀ (x : QtaimProofs.Core.Pt 2),
      QtaimProofs.Core.ham (QtaimProofs.Cusps.nucleusPot 0 Z a) (QtaimProofs.Cusps.invF u) x =
        ↑E * QtaimProofs.Cusps.invF u x
```

### 9.

#### `QtaimProofs.Cusps.power_gauss_iff`

Status: **proposed**. Register entries (as the ledger lists them): C4, E2, F1.

- **In words:** Gauss' theorem on the cube about the singularity holds for r^(-b), with integrable Laplacian, exactly when b < 1.
- **Assumes:** The pure power r^(-b), b > 0, three dimensions, the cube of half-width one. Departs from the approved C4/C5 default (finite nuclei): point singularities are admitted.
- **Does not show:** Any Dirac solution; the exponential factor; other regions.
- **Note:** A model power, not a Dirac solution.

```lean
QtaimProofs.Cusps.power_gauss_iff {b : ℝ} (p : QtaimProofs.Core.Pt 2) (hb : 0 < b) :
  (MeasureTheory.IntegrableOn (QtaimProofs.lap (QtaimProofs.Cusps.powerDensity p b))
        (Set.Icc (p - fun x => 1) (p + fun x => 1)) MeasureTheory.volume ∧
      ∫ (x : Fin (2 + 1) → ℝ) in Set.Icc (p - fun x => 1) (p + fun x => 1),
          QtaimProofs.lap (QtaimProofs.Cusps.powerDensity p b) x =
        QtaimProofs.Open.boxFlux (p - fun x => 1) (p + fun x => 1) fun i =>
          QtaimProofs.Core.pd i (QtaimProofs.Cusps.powerDensity p b)) ↔
    b < 1
```

## Many electrons and truncated fields (`ManyBody*`)

Suggested first if few: `manyElectron_balance`, `no_pair_defect`, `integral_leakSrc_eq_zero`. Where a result departs from an approved default (C1, C2, E5) the stream's merge note says so; `no_pair_defect` does not use the default projector.

### 1.

#### `QtaimProofs.ManyBody.manyElectron_balance`

Status: **proposed**. Register entries (as the ledger lists them): B1, B3, C1, C2, C3, F1, F3, G1.

- **In words:** For n+2 electrons in any finite set of spinor orbitals, with coefficients solving the many-particle equation of Hermitian one- and two-body matrices, the one-body density and current satisfy continuity up to three stated sources (residual of the orbitals, nonlocal one-body part, two-body matrix term).
- **Assumes:** Differentiable orbitals; Hermitian alpha, M, K, W; antisymmetry at the time; K and W arbitrary Hermitian (no projector named: departs from the default of C2 in that the statement holds for any choice).
- **Does not show:** That any source is nonzero (see no_pair_defect, finite_basis_defect, lattice_pair_defect); existence of orbitals or solutions; atomic basins.

```lean
QtaimProofs.ManyBody.manyElectron_balance.{u_2, u_3, u_4, u_6} {X : Type u_2} {σ : Type u_3} {κ : Type u_4} [Fintype X]
  [Fintype σ] [Fintype κ] [DecidableEq X] {E : Type u_6} [NormedAddCommGroup E] [NormedSpace ℝ E] {c : ℝ} {e : κ → E}
  {α : κ → Matrix σ σ ℂ} {M : Matrix σ σ ℂ} {φ w : X → σ → ℝ × E → ℂ} {K : Matrix X X ℂ} {n : ℕ}
  {Ψ : ℝ → (Fin (n + 2) → X) → ℂ} {W : Matrix (X × X) (X × X) ℂ} (t : ℝ) (y : E) (hα : ∀ (l : κ), (α l).IsHermitian)
  (hM : M.IsHermitian) (hK : K.IsHermitian) (hW : W.IsHermitian) (hφ : ∀ (p : X) (a : σ), Differentiable ℝ (φ p a))
  (hA : QtaimProofs.ManyBody.Antisym (Ψ t))
  (heq :
    ∀ (x : Fin (n + 2) → X),
      HasDerivAt (fun s => Ψ s x) (-Complex.I * QtaimProofs.ManyBody.manyH K W (n + 2) (Ψ t) x) t) :
  QtaimProofs.ManyBody.D (1, 0) (QtaimProofs.ManyBody.pdens (fun p q z => QtaimProofs.Indices.rdm1 (Ψ z.1) p q) φ)
        (t, y) +
      ∑ l,
        QtaimProofs.ManyBody.D (0, e l)
          (QtaimProofs.ManyBody.pcur c α (fun p q z => QtaimProofs.Indices.rdm1 (Ψ z.1) p q) φ l) (t, y) =
    (QtaimProofs.ManyBody.leakSrc (QtaimProofs.Indices.rdm1 (Ψ t)) (fun q a => φ q a (t, y))
          (QtaimProofs.ManyBody.resid c (1, 0) (fun l => (0, e l)) α M φ w K (t, y)) +
        QtaimProofs.ManyBody.nonlocalSrc (QtaimProofs.Indices.rdm1 (Ψ t)) (fun q a => φ q a (t, y)) fun p a =>
          w p a (t, y)) +
      QtaimProofs.ManyBody.pairSrc
        (Matrix.of fun p q => QtaimProofs.ManyBody.pairTerm W (QtaimProofs.Indices.rdm2 (Ψ t)) p q) fun q a =>
        φ q a (t, y)
```

### 2.

#### `QtaimProofs.ManyBody.no_pair_defect`

Status: **proposed**. Register entries (as the ledger lists them): B1, C1, C2, C3, F1, F3.

- **In words:** For the massless one-dimensional Dirac operator, a positive-energy plane wave and an external potential 2 cos 2x, applying the positive-energy projector of the free operator to the plane-wave components of V psi gives d rho/dt + dj/dx = 4 sin 2x, not zero.
- **Assumes:** The projected rate as written, with the free-particle projector (not that of h + V) acting component by component on plane waves; plane waves are not normalisable. Uses the free-particle positive projector with the external potential outside it (departs from the approved C2 default).
- **Does not show:** Nothing about the mean-field projector of the default C2: with the projector of the operator that includes V this leak is absent. No operator on a Hilbert space is constructed; one particle, massless, one dimension.

```lean
QtaimProofs.ManyBody.no_pair_defect (x : ℝ) :
  2 *
        (QtaimProofs.ManyBody.ov (QtaimProofs.ManyBody.wave 1 x) fun a =>
            -Complex.I *
              (QtaimProofs.ManyBody.wave 1 x a +
                ((QtaimProofs.ManyBody.posProj (↑3 • QtaimProofs.ManyBody.sigmaX)).mulVec ![1, 1] a *
                    Complex.exp (Complex.I * ↑3 * ↑x) +
                  (QtaimProofs.ManyBody.posProj (↑(-1) • QtaimProofs.ManyBody.sigmaX)).mulVec ![1, 1] a *
                    Complex.exp (Complex.I * ↑(-1) * ↑x)))).re +
      deriv
        (fun y =>
          (QtaimProofs.ManyBody.bil QtaimProofs.ManyBody.sigmaX (QtaimProofs.ManyBody.wave 1 y)
              (QtaimProofs.ManyBody.wave 1 y)).re)
        x =
    4 * Real.sin (2 * x)
```

### 3.

#### `QtaimProofs.ManyBody.integral_leakSrc_eq_zero`

Status: **proposed**. Register entries (as the ledger lists them): C2, C3, F1, F3.

- **In words:** For orthonormal orbitals and the Galerkin matrix of the operator between them, the one-body residual source integrates to zero over all space.
- **Assumes:** Square integrability as written; coefficients uniform in space.
- **Does not show:** Local vanishing; the two-body part is integral_pairResidual_eq_zero.

```lean
QtaimProofs.ManyBody.integral_leakSrc_eq_zero.{u_2, u_3, u_5} {X : Type u_2} {σ : Type u_3} [Fintype X] [Fintype σ]
  [DecidableEq X] {Z : Type u_5} [MeasurableSpace Z] {μ : MeasureTheory.Measure Z} (u v : X → Z → σ → ℂ)
  (γ K : Matrix X X ℂ) (hu : ∀ (q p : X), MeasureTheory.Integrable (fun x => QtaimProofs.ManyBody.ov (u q x) (u p x)) μ)
  (hv : ∀ (q p : X), MeasureTheory.Integrable (fun x => QtaimProofs.ManyBody.ov (u q x) (v p x)) μ)
  (ortho : ∀ (q p : X), ∫ (x : Z), QtaimProofs.ManyBody.ov (u q x) (u p x) ∂μ = if q = p then 1 else 0)
  (hK : ∀ (q p : X), K q p = ∫ (x : Z), QtaimProofs.ManyBody.ov (u q x) (v p x) ∂μ) :
  ∫ (x : Z), QtaimProofs.ManyBody.leakSrc γ (fun q => u q x) fun p a => v p x a - ∑ s, u s x a * K s p ∂μ = 0
```

### 4.

#### `QtaimProofs.ManyBody.dirac_marginal_continuity`

Status: **proposed**. Register entries (as the ledger lists them): B1, B3, C1, C3, E4, E5, F1, F3, F4.

- **In words:** Integrating all but the kept coordinates out of a smooth solution of a first-order many-particle equation with Hermitian alpha and any Hermitian multiplication operator gives an exactly conserved density and current.
- **Assumes:** Smooth solution on all of configuration space; domination of density and currents; Hermitian matrices.
- **Does not show:** No projector (departs from C2); existence; regularity of point Coulomb or Breit kernels; a single kept particle, not symmetrised over electrons.

```lean
QtaimProofs.ManyBody.dirac_marginal_continuity.{u_1, u_2, u_3, u_4, u_5} {Q : Type u_1} {Y : Type u_2}
  [NormedAddCommGroup Q] [NormedSpace ℝ Q] [FiniteDimensional ℝ Q] [NormedAddCommGroup Y] [NormedSpace ℝ Y]
  [FiniteDimensional ℝ Y] [MeasurableSpace Y] [BorelSpace Y] {μ : MeasureTheory.Measure Y} [μ.IsAddHaarMeasure]
  {σ : Type u_3} {α : Type u_4} {β : Type u_5} [Fintype σ] [Fintype α] [Fintype β] {τ1 : Q} {e1 : α → Q} {e2 : β → Y}
  {c : ℝ} {a : α ⊕ β → Matrix σ σ ℂ} {M : Q × Y → Matrix σ σ ℂ} {Ψ : σ → Q × Y → ℂ}
  (ha : ∀ (l : α ⊕ β), (a l).IsHermitian) (hM : ∀ (p : Q × Y), (M p).IsHermitian)
  (hΨ : ∀ (s : σ), Differentiable ℝ (Ψ s))
  (h : QtaimProofs.ManyBody.FirstOrderEq (τ1, 0) (QtaimProofs.ManyBody.dirs e1 e2) c a M Ψ)
  (hd : QtaimProofs.ManyBody.DomC1 μ (QtaimProofs.ManyBody.cdens Ψ))
  (hj : ∀ (l : α ⊕ β), QtaimProofs.ManyBody.DomC1 μ (QtaimProofs.ManyBody.ccur c a Ψ l)) (q : Q) :
  QtaimProofs.ManyBody.D τ1 (QtaimProofs.ManyBody.marg μ (QtaimProofs.ManyBody.cdens Ψ)) q +
      ∑ i, QtaimProofs.ManyBody.D (e1 i) (QtaimProofs.ManyBody.marg μ (QtaimProofs.ManyBody.ccur c a Ψ (Sum.inl i))) q =
    0
```

### 5.

#### `QtaimProofs.ManyBody.schroedinger_pair_force`

Status: **proposed**. Register entries (as the ledger lists them): B1, B3, C1, C3, E4, E5, F1, F3, F4.

- **In words:** For a many-particle Schroedinger solution with symmetric density, the force balance of one particle has the one-body force on its density and the pair force against the pair density, plus the divergence of the integrated stress.
- **Assumes:** Smooth solution, domination and integrability as written; the split of the derivative of V. Nonrelativistic electrons (departs from the approved C1 default).
- **Does not show:** Point charges; existence; that dominated solutions exist for interacting systems; atomic basins.

```lean
QtaimProofs.ManyBody.schroedinger_pair_force.{u_1, u_2, u_3, u_4, u_5} {Q : Type u_1} [NormedAddCommGroup Q]
  [NormedSpace ℝ Q] [FiniteDimensional ℝ Q] {Z : Type u_2} [NormedAddCommGroup Z] [NormedSpace ℝ Z]
  [FiniteDimensional ℝ Z] [MeasureTheory.MeasureSpace Z] [BorelSpace Z] [MeasureTheory.SigmaFinite MeasureTheory.volume]
  {n : ℕ} [MeasureTheory.volume.IsAddHaarMeasure] {σ : Type u_3} {α : Type u_4} {β : Type u_5} [Fintype σ] [Fintype α]
  [Fintype β] {τ1 w : Q} {e1 : α → Q} {e2 : β → Fin (n + 1) → Z} {V : Q × (Fin (n + 1) → Z) → ℝ}
  {ψ : σ → Q × (Fin (n + 1) → Z) → ℂ} (hψ : ∀ (s : σ), ContDiff ℝ 3 (ψ s)) (hV : Differentiable ℝ V)
  (h : QtaimProofs.ManyBody.SchroedingerEq (τ1, 0) (QtaimProofs.ManyBody.dirs e1 e2) V ψ)
  (hg : QtaimProofs.ManyBody.DomC1 MeasureTheory.volume (QtaimProofs.ManyBody.cmom ψ (w, 0)))
  (hs :
    ∀ (l : α ⊕ β),
      QtaimProofs.ManyBody.DomC1 MeasureTheory.volume
        (QtaimProofs.ManyBody.sstress (QtaimProofs.ManyBody.dirs e1 e2) ψ (w, 0) l))
  (q : Q) (dv : ℝ) (dw : Z → ℝ)
  (split : ∀ (y : Fin (n + 1) → Z), QtaimProofs.ManyBody.D (w, 0) V (q, y) = dv + ∑ j, dw (y j))
  (symm :
    ∀ (π : Equiv.Perm (Fin (n + 1))) (y : Fin (n + 1) → Z),
      QtaimProofs.ManyBody.cdens ψ (q, y ∘ ⇑π) = QtaimProofs.ManyBody.cdens ψ (q, y))
  (int : MeasureTheory.Integrable (fun y => QtaimProofs.ManyBody.cdens ψ (q, y)) MeasureTheory.volume)
  (intw :
    ∀ (j : Fin (n + 1)),
      MeasureTheory.Integrable (fun y => QtaimProofs.ManyBody.cdens ψ (q, y) * dw (y j)) MeasureTheory.volume) :
  QtaimProofs.ManyBody.D τ1 (QtaimProofs.ManyBody.marg MeasureTheory.volume (QtaimProofs.ManyBody.cmom ψ (w, 0))) q -
      ∑ i,
        QtaimProofs.ManyBody.D (e1 i)
          (QtaimProofs.ManyBody.marg MeasureTheory.volume
            (QtaimProofs.ManyBody.sstress (QtaimProofs.ManyBody.dirs e1 e2) ψ (w, 0) (Sum.inl i)))
          q =
    -(dv * QtaimProofs.ManyBody.marg MeasureTheory.volume (QtaimProofs.ManyBody.cdens ψ) q +
        ∫ (z : Z), dw z * QtaimProofs.ManyBody.pairDensity (fun y => QtaimProofs.ManyBody.cdens ψ (q, y)) z)
```

### 6.

#### `QtaimProofs.ManyBody.projected_rate`

Status: **proposed**. Register entries (as the ledger lists them): B1, C2.

- **In words:** For a state in the range of a projector Q evolving with Q H Q, the rate of any Hermitian observable is the unprojected commutator expectation minus 2 Im (O psi)+ (1-Q) H psi.
- **Assumes:** Finite dimension; Hermitian H, Q, O.
- **Does not show:** Locality; that Q is a positive-energy projector.

```lean
QtaimProofs.ManyBody.projected_rate.{u_1} {m : Type u_1} [Fintype m] [DecidableEq m] {H Q O : Matrix m m ℂ}
  (hH : H.IsHermitian) (hQ : Q.IsHermitian) (hO : O.IsHermitian) (ψ : ℝ → m → ℂ) (t : ℝ)
  (h : HasDerivAt ψ (-Complex.I • (Q * H * Q).mulVec (ψ t)) t) (hr : Q.mulVec (ψ t) = ψ t) :
  HasDerivAt (fun s => QtaimProofs.ManyBody.expect O (ψ s))
    (Complex.I * QtaimProofs.ManyBody.expect (H * O - O * H) (ψ t) -
      2 * ↑(star (O.mulVec (ψ t)) ⬝ᵥ (1 - Q).mulVec (H.mulVec (ψ t))).im)
    t
```

### 7.

#### `QtaimProofs.ManyBody.eq_posProj`

Status: **proposed**. Register entries (as the ledger lists them): B1, C2.

- **In words:** A Hermitian idempotent commuting with a Hermitian matrix, with positive energy on its range and non-positive on its kernel, is the projector onto the positive eigenvalues.
- **Assumes:** Finite complex matrices.
- **Does not show:** Self-consistency or its existence.

```lean
QtaimProofs.ManyBody.eq_posProj.{u_1} {m : Type u_1} [Fintype m] [DecidableEq m] {F Q : Matrix m m ℂ}
  (hF : F.IsHermitian) (hQ : QtaimProofs.ManyBody.IsPosProj F Q) : Q = QtaimProofs.ManyBody.posProj F
```

### 8.

#### `QtaimProofs.ManyBody.mode_equation`

Status: **proposed**. Register entries (as the ledger lists them): B1, D3, F1.

- **In words:** For one field mode with photon number cut at M, i[H,a] = -i omega a - i J + i(M+1) J times the projector on the highest number.
- **Assumes:** H = H_m + omega a+a + J(a + a+).
- **Does not show:** Anything about the untruncated field; more than one mode; convergence as M grows.

```lean
QtaimProofs.ManyBody.mode_equation.{u_1} (M : ℕ) {m : Type u_1} [Fintype m] [DecidableEq m] (Hm J : Matrix m m ℂ)
  (ω : ℝ) :
  Complex.I •
      (QtaimProofs.ManyBody.modeH M Hm J ω *
          Matrix.kroneckerMap (fun x1 x2 => x1 * x2) 1 (QtaimProofs.ManyBody.lower M) -
        Matrix.kroneckerMap (fun x1 x2 => x1 * x2) 1 (QtaimProofs.ManyBody.lower M) *
          QtaimProofs.ManyBody.modeH M Hm J ω) =
    -(Complex.I * ↑ω) • Matrix.kroneckerMap (fun x1 x2 => x1 * x2) 1 (QtaimProofs.ManyBody.lower M) -
        Complex.I • Matrix.kroneckerMap (fun x1 x2 => x1 * x2) J 1 +
      (Complex.I * (↑M + 1)) • Matrix.kroneckerMap (fun x1 x2 => x1 * x2) J (QtaimProofs.ManyBody.topProj M)
```

### 9.

#### `QtaimProofs.ManyBody.pauliFierz_continuity`

Status: **proposed**. Register entries (as the ledger lists them): B1, C1, C3, D3, F1, F3.

- **In words:** With a matrix-valued Hermitian vector potential on finitely many field states, one electron's probability traced over the field is locally conserved.
- **Assumes:** Smooth solution; Hermitian A_l and U; one electron, nonrelativistic. Nonrelativistic electrons (departs from the approved C1 default).
- **Does not show:** Gauge invariance, Maxwell equations, force balance, many electrons, spin current.

```lean
QtaimProofs.ManyBody.pauliFierz_continuity.{u_1, u_2, u_3} {P : Type u_1} [NormedAddCommGroup P] [NormedSpace ℝ P]
  {F : Type u_2} {κ : Type u_3} [Fintype F] [Fintype κ] {τ : P} {e : κ → P} {c : ℝ} {A : κ → P → Matrix F F ℂ}
  {U : P → Matrix F F ℂ} {ψ : F → P → ℂ} (hA : ∀ (l : κ) (p : P), (A l p).IsHermitian)
  (hAd : ∀ (l : κ) (a b : F), Differentiable ℝ fun p => A l p a b) (hU : ∀ (p : P), (U p).IsHermitian)
  (hψ : ∀ (a : F), ContDiff ℝ 2 (ψ a)) (h : QtaimProofs.ManyBody.PauliFierzEq τ e c A U ψ) (p : P) :
  QtaimProofs.ManyBody.D τ (QtaimProofs.ManyBody.cdens ψ) p +
      ∑ l, QtaimProofs.ManyBody.D (e l) (QtaimProofs.ManyBody.pfCur e c A ψ l) p =
    0
```

## Actual Gaussian-basis densities (`Densities*`)

All certified molecular objects are rounded rational RHF/STO-3G models, nonrelativistic (departs from the C1 and E2 defaults), from calculations with point nuclei (departs from C5). `H3.topology` and `H3.census` (7 critical points: 3, 3, 1, 0) and `LiH.complete_in_cylinder` are candidates of the stream too, but live in `optional-densities/`, outside the default build, the ledger and the hashes; they cannot be adopted as headlines without adding them to the build.

### 1.

#### `QtaimProofs.Densities.H2.topology`

Status: **proposed**. Register entries (as the ledger lists them): C6, E1, E3, F1, F6, F7, G1, G2, G3, S3.

- **In words:** For the rounded H2 model: the density is positive everywhere, its gradient points inward at infinity, and the certificate gives its complete topology.
- **Assumes:** Only the rounded rational RHF/STO-3G model of H2 at 1.4 bohr. The underlying calculation used clamped point nuclei (departs from the approved C4/C5 default); nuclei do not enter the statements. Departs from the approved C1 and E2 defaults: these are nonrelativistic densities, not J0 of a Dirac state.
- **Does not show:** Not the exact molecule or the exact Hartree-Fock solution; no bond path, interatomic surface, zero flux or atomic integral; the positions of the maxima relative to the nuclei are not part of these statements.
- **Note:** Read with `H2.census`. Not bond paths or interatomic surfaces.

```lean
QtaimProofs.Densities.H2.topology :
  (∀ (x : Fin 3 → ℝ), 0 < QtaimProofs.Densities.H2.model.toReal.rho x) ∧
    QtaimProofs.Topo.InwardAtInfinity (QtaimProofs.Topo.grad QtaimProofs.Densities.H2.model.toReal.rho) ∧
      ∃ z, QtaimProofs.Densities.H2.model.Topology QtaimProofs.Densities.H2.cert z
```

### 2.

#### `QtaimProofs.Densities.H2.census`

Status: **proposed**. Register entries (as the ledger lists them): C6, E1, E3, F1, F6, F7, G1, G3, S3.

- **In words:** The density of the rounded H2 model has exactly 3 critical points on all of space: 2 maxima, 1 point with two negative eigenvalues, and none of the other two types.
- **Assumes:** Only the rounded rational RHF/STO-3G model of H2 at 1.4 bohr. The underlying calculation used clamped point nuclei (departs from the approved C4/C5 default); nuclei do not enter the statements. Departs from the approved C1 and E2 defaults: these are nonrelativistic densities, not J0 of a Dirac state.
- **Does not show:** Not the exact molecule or the exact Hartree-Fock solution; no bond path, interatomic surface, zero flux or atomic integral; the positions of the maxima relative to the nuclei are not part of these statements.

```lean
QtaimProofs.Densities.H2.census :
  ∃ S,
    (∀ (x : Fin 3 → ℝ), fderiv ℝ QtaimProofs.Densities.H2.model.toReal.rho x = 0 ↔ x ∈ S) ∧
      S.card = 3 ∧
        QtaimProofs.Topo.countType QtaimProofs.Densities.H2.model.toReal.rho S 3 = 2 ∧
          QtaimProofs.Topo.countType QtaimProofs.Densities.H2.model.toReal.rho S 2 = 1 ∧
            QtaimProofs.Topo.countType QtaimProofs.Densities.H2.model.toReal.rho S 1 = 0 ∧
              QtaimProofs.Topo.countType QtaimProofs.Densities.H2.model.toReal.rho S 0 = 0
```

### 3.

#### `QtaimProofs.Densities.planes_not_inward`

Status: **proposed**. Register entries (as the ledger lists them): F1, F6, F7, G1.

- **In words:** About every centre and outside every radius there is a point at which this density increases along the ray from the centre.
- **Assumes:** Two explicit mathematical Gaussian densities.
- **Does not show:** Not densities of any stated molecule or wave-function calculation.
- **Note:** F7 cannot be assumed for the whole finite-Gaussian class; it remains an assumption in the register.

```lean
QtaimProofs.Densities.planes_not_inward (c : Fin 3 → ℝ) (R : ℝ) :
  ∃ x, R ^ 2 ≤ ∑ k, (x k - c k) ^ 2 ∧ 0 < ∑ k, QtaimProofs.Densities.planes.drho x k * (x k - c k)
```

### 4.

#### `QtaimProofs.Densities.Orbitals.inward_of_diffuse`

Status: **proposed**. Register entries (as the ledger lists them): F1, F7, G1.

- **In words:** With such a split, nonnegative occupations and the diffuse polynomial bounded below by a positive number, the density decreases along rays from that centre outside some ball (radius not explicit).
- **Assumes:** Gaussian-basis densities of the two classes written in the statements. Departs from the approved C1 and E2 defaults: these are nonrelativistic densities, not J0 of a Dirac state.
- **Does not show:** Nothing for mixed-sign coefficients with the smallest exponent shared by several centres, or with d or higher diffuse functions.
- **Note:** Radius not explicit.

```lean
QtaimProofs.Densities.Orbitals.inward_of_diffuse {n P M : ℕ} (S : QtaimProofs.Densities.Orbitals n P M) {a : ℝ}
  {C : Fin n → ℝ} {s : Fin M → ℝ} {w : Fin M → Fin n → ℝ} {T : QtaimProofs.Densities.Orbitals n P M}
  (h : S.Diffuse a C s w T) (hn : 0 < n) (occ : ∀ (i : Fin M), 0 ≤ S.occ i) {m : ℝ} (m0 : 0 < m)
  (low : ∀ (y : Fin n → ℝ), m ≤ ∑ i, S.occ i * (s i + ∑ k, w i k * y k) ^ 2) :
  ∃ R, ∀ (x : Fin n → ℝ), R ^ 2 ≤ ∑ k, (x k - C k) ^ 2 → ∑ k, S.drho x k * (x k - C k) < 0
```

### 5.

#### `QtaimProofs.Densities.Orbitals.rho_ae_pos`

Status: **proposed**. Register entries (as the ledger lists them): F1, G1.

- **In words:** With nonnegative occupations and one point of nonzero density, the density is positive almost everywhere.
- **Assumes:** Functions analytic on all of R^n; densities of the Gaussian-basis form. Departs from the approved C1 and E2 defaults: these are nonrelativistic densities, not J0 of a Dirac state.
- **Does not show:** Positivity is almost everywhere only, and needs one point of nonzero density.

```lean
QtaimProofs.Densities.Orbitals.rho_ae_pos {n P M : ℕ} (S : QtaimProofs.Densities.Orbitals n P M)
  (occ : ∀ (i : Fin M), 0 ≤ S.occ i) (ne : ∃ x, S.rho x ≠ 0) : ∀ᵐ (x : Fin n → ℝ), 0 < S.rho x
```

### 6.

#### `QtaimProofs.Densities.volume_zeros_of_analytic`

Status: **proposed**. Register entries (as the ledger lists them): F1, G1.

- **In words:** The zero set of a function analytic on all of R^n and somewhere nonzero has volume zero.
- **Assumes:** Functions analytic on all of R^n; densities of the Gaussian-basis form. Departs from the approved C1 and E2 defaults: these are nonrelativistic densities, not J0 of a Dirac state.
- **Does not show:** Positivity is almost everywhere only, and needs one point of nonzero density.

```lean
QtaimProofs.Densities.volume_zeros_of_analytic {n : ℕ} {f : (Fin n → ℝ) → ℝ} :
  AnalyticOnNhd ℝ f Set.univ → (∃ x, f x ≠ 0) → MeasureTheory.volume {x | f x = 0} = 0
```

### 7.

#### `QtaimProofs.Densities.shell_uncountable`

Status: **proposed**. Register entries (as the ledger lists them): F1, F6, F7, G1, S3.

- **In words:** This density has nonnegative occupations, is positive almost everywhere, vanishes at infinity and has inward gradient at infinity, but its set of critical points is uncountable.
- **Assumes:** Two explicit mathematical Gaussian densities.
- **Does not show:** Not densities of any stated molecule or wave-function calculation.

```lean
QtaimProofs.Densities.shell_uncountable :
  (∀ (i : Fin 3), 0 ≤ QtaimProofs.Densities.shell.occ i) ∧
    (∀ᵐ (x : Fin 3 → ℝ), 0 < QtaimProofs.Densities.shell.rho x) ∧
      Filter.Tendsto QtaimProofs.Densities.shell.rho (Filter.cocompact (Fin 3 → ℝ)) (nhds 0) ∧
        QtaimProofs.Topo.InwardAtInfinity (QtaimProofs.Topo.grad QtaimProofs.Densities.shell.rho) ∧
          ¬(QtaimProofs.Basins.criticalSet QtaimProofs.Densities.shell.rho).Countable
```

## Register entries H1 to H8 (adopted in `POSTULATES.md` 1.1)

From the many-body stream. The maintainer approved them on 2026-12-04; they are section H of `POSTULATES.md` version 1.1,
whose wording is the authority, and `report/Report.lean` accepts the letter H. The theorems that assume them are tagged in
`annotations.txt`. The table describes each; the declarations that carry an ID are those with it in the `register` field of
`ledger.json` and in `STATEMENTS.md`, and the list below repeats those for H1 to H8. The register lines in the entries above were written before
version 1.1 and do not show these tags or E6; `STATEMENTS.md` has the current ones.

| ID | Kind | Hypothesis and Lean names |
| --- | --- | --- |
| H1 | regularity | `DomC1`: fields integrated out, and their derivatives, are locally uniformly dominated by integrable functions |
| H2 | regularity | smooth solutions of the many-particle equation on all configuration space (excludes point Coulomb and Breit kernels) |
| H3 | choice | restricted dynamics: stated orbitals, coefficient equation with stated `K`, `W`; coefficients uniform in space |
| H4 | open | a self-consistent mean-field no-pair solution exists (`MeanFieldNoPair`) |
| H5 | choice | the positive projector on non-normalisable plane waves acts component by component |
| H6 | choice | truncated field: finitely many field states, or photon number at most M; vector potential a Hermitian matrix field |
| H7 | regularity | antisymmetry of the coefficients holds along the history (`manyElectron_momentum_box`, `manyElectron_population_box`) |
| H8 | regularity | symmetry of the configuration density in the removed particles (follows from B3 through `cdens_exchange` when the spin permutation is supplied) |

Declarations tagged, in the namespace `QtaimProofs.ManyBody`:

- **H1:** `DomC1.D_marg`, `DomC1.contDiff_marg`, `DomC1.continuous_fderiv_slice`, `DomC1.hasFDerivAt_marg`, `DomC1.integrable`, `DomC1.integrable_D`, `DomC1.integrable_comp_inl`, `DomC1.integrable_fderiv`, `DomC1.integral_D_removed`, `DomC1.neg`, `marginal_law`, `dirac_force_box`, `dirac_marginal_continuity`, `dirac_marginal_force`, `dirac_population_box`, `schroedinger_marginal_continuity`, `schroedinger_marginal_force`, `schroedinger_pair_force`, `schroedinger_virial_box`, `schroedinger_virial_box_pairs`.
- **H2:** `FirstOrderEq.pair`, `FirstOrderEq.time`, `SchroedingerEq.time`, `dcb_continuity`, `dirac_force_box`, `dirac_marginal_continuity`, `dirac_marginal_force`, `dirac_population_box`, `firstOrder_continuity`, `firstOrder_force`, `schroedinger_continuity`, `schroedinger_force`, `schroedinger_marginal_continuity`, `schroedinger_marginal_force`, `schroedinger_pair_force`, `schroedinger_virial_box`, `schroedinger_virial_box_pairs`.
- **H3:** `hasDerivAt_rdm1`, `manyElectron_balance`, `manyElectron_force`, `manyElectron_momentum_box`, `manyElectron_population_box`, `projected_continuity`, `projected_force`.
- **H4:** `MeanFieldNoPair.laws`.
- **H5:** `no_pair_defect`, `massless_rate_balance`.
- **H6:** `pauliFierz_continuity`, `mode_equation`, `mode_region_current`, `mode_region_current_diagonal`.
- **H7:** `manyElectron_momentum_box`, `manyElectron_population_box`.
- **H8:** `schroedinger_pair_force`, `schroedinger_virial_box_pairs`, `integral_pair_symm`.

E6 (current pair) is on the balance, flux, population and Maxwell-source statements whose terms are written through the
counted density and current. The `ManyBody` force statements, whose force is written through the derivative of the
potential matrix and not through that pair, do not carry it.

The other three streams propose no new entry. They suggest these changes of wording or reading, which are the
maintainer's to make:

| Entry | Suggestion | From |
| --- | --- | --- |
| F1 | for the basin integral identities read "twice continuously differentiable with bounded Lipschitz gradient" | basin integrals |
| F4 | not needed for `L(Omega) = 0`, `K = G` or the volume form of the variation; still needed for surface expressions | basin integrals |
| F1 | where it says that smooth-function theorems exclude point nuclei, it can name the singular classes that include them | cusps |
| E1, E2 | the basin of a singular nucleus is defined by arrival (`cuspAtom`); whether the selector design takes it | cusps |
| F7 | shown for rounded STO-3G densities (H2; H3+ and LiH in the optional build); sufficient conditions for two classes; false for some finite-Gaussian densities | real densities |
| F1 | point nuclei aside, finite-Gaussian densities satisfy the smoothness requirements (proved) | real densities |
| F6, G3 | discharged for the rounded hydrogen models only; open for the library | real densities |

## Other suggestions, not applied

- `annotations.txt` still holds four `@planned` entries. The subjects of `gordon_decomposition`,
  `atomic_virial_box` (box forms) and `poincare_hopf_molecule` now have theorems under other names; `gradient_basin`
  asks for a smooth zero-flux boundary, which is still missing.
