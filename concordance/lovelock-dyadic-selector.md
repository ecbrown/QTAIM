# Lovelock-style dyadic derivation of the selector action and the zero-flux surface: scrutiny, Lean, the page idea, and the spacetime version

*Recorded 2026-12-12 for item 4 of the 1.12.0 plan (HANDOFF Part 12), the Bader (1990) concordance. It succeeds the shorter
`gemini-selector-zero-flux.md` (the first Gemini text): this is Gemini's second, coordinate-free (Gibbs–Wilson dyadic) text,
pasted by the maintainer. The derivation is Gemini's. The scrutiny, the checks and the Lean are the recording agent's and are
not an independent review.*

**Status: unreviewed.** Nothing here may enter the manual or the site before a passed review (AGENTS.md). Section 4 holds the
checked results, section 5 the page idea, section 6 the spacetime version, section 7 the follow-up.

## 1. What the text claims (seven parts)

| Part | Claim | Verdict of the scrutiny |
| --- | --- | --- |
| I | Five axioms A1–A5 and four lemmas make the coupled action `L₀ + Q(χ̇ − A·ḃ)` unique for a phase-torsor selector (Theorem 1). | 🟨 minimal-coupling uniqueness, plausible. ✅ Lemma 1.4 (Lean). ❌ Lemma 1.1 has a gap. ❌ Claim 4 (Born–Haar) is imported, not derived. |
| II | Axioms Q1–Q4 give `T = G` and the pointwise condition `J⁰·n = 0` (Theorem 2). | ❌ **Circular at the decisive step** (2.1). ✅ Lemma 2.2 (the boundary term) checks. |
| III | The stress-dyadic family `σ_B + ΔσH(α,β)` is classified; only `α + β = 0` keeps regional forces exact; the trace pins `α = 0` or `α = ½` (Theorem 3). | ✅ Algebra checks (trace, Beltrami, divergence-free line). 🟨 claims 1 and 2 of Theorem 3 not rechecked. |
| IV | Projected-Hessian geometry of the bond path (Lemmas 4.1–4.3, Theorem 4). | ❌ Lemma 4.2's closed form is wrong as pasted (✅ corrected and verified). 🟨 Lemma 4.3 and Theorem 4 not rechecked. |
| V | Fold, conflict and pitchfork classification (Theorem 5). | ✅ Fold: consistent. ❌ Conflict (item 2): the dimension count is wrong as written. |
| VI | A dyadic Kronecker-degree identity and the Poincaré–Hopf sum rule (Lemma 6.1, Theorem 6). | ✅ The degrees and signs check, and the sum rule is proved in the project's Lean (`TopologyPoincareHopf`). |
| VII | A classification of `k`-th order 1-body generators and a partition table (Theorem 7). | ✅ The table is a good idea. ❌ Theorem 7 item 2 is unproved (and omits the boundary-motion term). |

## 2. Findings

### 2.1 Part II does not derive the zero-flux condition from an action principle

1. **Q1 does the work of removing the ambiguity, and it is a choice.** The Laplacian representative `K` and the gradient
   representative `G` differ by `∇·J⁰ = −(ħ²/4m)∇²ρ`, which is a second-order jet of `γ₁` (`DDγ₁`, `D′*D′*γ₁`). Q1 forbids bare
   second-order jets, so `K` is excluded by the definition of the admissible class. Q3 does not exclude it: `∫K = ∫G` on whole
   space because `∮∇ρ·n = 0` at infinity. The ambiguity of concordance section 5.1 therefore reappears as the choice of Q1
   ("depends on a choice").
2. **Q4 is the conclusion.** The first variation of the open-basin functional under a local real scaling `ε(r, t)` is the surface
   term `2ε J⁰·n` (Lemma 2.2, which does check). Requiring it to vanish for every `ε` is the pointwise condition. The statement is
   an equivalence between two ways of writing one condition, so Theorem 2 classifies variation classes by the condition each
   imposes; it does not derive the condition. This is Bader's "amounts to imposing the variational constraint" (p. 380) made
   precise, not removed.
3. **"iff" mixes two kinds of axiom.** Q1–Q3 select the integrand `T`; Q4 selects the region `Ω`. The theorem's "Ω satisfies Q1–Q4
   iff the flux conditions" is a statement about `Ω` given `T = G`.
4. **The real-state triviality.** For real time-reversal-invariant states `J ≡ 0`, so the phase channel gives nothing; the
   pointwise condition rests entirely on the scaling channel.
5. **Theorem 7 item 2.** A local translation `δΨ = −ξ·DΨ` also moves the boundary, which adds a term `−ℒ ξ·n` that the text omits.
   "Admits no bounded closed basins" is not proved.

What survives, stated honestly: *among the local 1-body variation classes, the real scaling is the one whose boundary term is
exactly `J⁰·n`; the phase class gives `J·n`; translations give a stress traction and are overdetermined (unproved).* That is a
correct and useful table. It is a classification, not a uniqueness theorem.

### 2.2 Part I

- **Lemma 1.1.** The first branch says that `∂²L/∂χ̇² ≠ 0` makes the Cauchy space `T𝕋 ≅ 𝕋 × ℝ`, and that this admits no
  translation-invariant finite measure. The 𝕋-translation-invariant probabilities on `𝕋 × ℝ` exist (`dχ/2π ⊗ μ`), so A1 as
  stated does not exclude the branch; A2 (first-order flow) does, directly. Fix: strengthen A1 to invariance under the whole
  Cauchy group, or drop the Weil argument and use A2.
- **Lemma 1.4** is correct in this version: the vector is a function of `(q, I, F)`, and the point reflection fixes `I` and
  `F` and reverses a vector. Proved in Lean (`isotropic_vector_eq_zero`). It needs full `O(n)` covariance (A4 says so). In
  `n = 3` a vector can be built from `F` with the `ε` tensor (the axial vector `*F`), so the proper rotation group `SO(3)` is not
  enough; in `n = 4` it is (section 6.1).
- **Lemmas 1.2 and 1.3** (the variation formula and the Bianchi closure) were not rechecked. A symbolic check is on the
  follow-up list.
- **Claim 4 of Theorem 1** (Gleason/Busch and Haar give Born statistics) is an import. The lemma chain proves the action, parallel
  transport, charge conservation and the Lorentz-type reaction; it does not prove Born's rule.

### 2.3 Parts III to VII

- **Lemma 3.3** (the Beltrami form) checks symbolically: `inc(φ𝐈) = (∇²φ)𝐈 − ∇∇φ`, so `Φ = −αħ²ρ/4m · 𝐈` reproduces `ΔσH(α,−α)`
  (`wolfram/checks/lovelock_dyadic_identities.wls`, exact). That "Schur selects only this `Φ`" is argued, not proved.
- **Lemma 3.1 and 3.2.** The 1s test and the divergence algebra check by hand.
- **Theorem 3, claim 3.** `−½ 𝐈:σ_{(α,−α)} = G + (½ − α)∇·J⁰`, with `∇·J⁰ = K − G`, checks; `α = ½` makes the trace `G`.
- **Section 4.1** (the four critical-point classes by `I₁, I₂, I₃`) is correct and is now in Lean.
- **Lemma 4.2.** The rational closed form for the Weingarten dyadic is wrong as pasted: its denominator should be
  `(λ₃ − τ⊥)(λ₃² − 2λ₃τ⊥ + 4δ⊥)`, not `(λ₃ − 2τ⊥)(…)`, and the `𝐓` coefficient is `λ₃² − 3τ⊥λ₃ + 2τ⊥² + 2δ⊥`, not
  `λ₃(λ₃ − 2τ⊥) + 2δ⊥`. The integral form is right. Corrected form:
  `W = −[ (λ₃² − 3τλ₃ + 2τ² + 2δ)T + (λ₃ − 2τ)(HT + TH) + 2HTH ] / [ (λ₃ − τ)(λ₃² − 2τλ₃ + 4δ) ]`
  (with `H = H⊥⊥`, `T = T⊥⊥∥`, `τ = τ⊥`, `δ = δ⊥`). The text's remark that the denominator is
  `(λ₃ − λ₁ − λ₂)(λ₃ − 2λ₁)(λ₃ − 2λ₂)` is right and contradicts its own formula: `λ₁ + λ₂ = τ`, not `2τ`. Verified exactly
  (the pasted form fails, the corrected form passes) and numerically to 1e-16.
- **Theorem 5, item 2 (conflict catastrophe).** Under the ascent flow `ẋ = ∇ρ` a `(3,+1)` point has a *one*-dimensional stable
  manifold and a two-dimensional unstable one (two positive and one negative Hessian eigenvalue). The text says `W^s(RCP)` is
  two-dimensional and takes the unit normal to it. The connection that needs tuning is `W^u(BCP)` (1D) meeting `W^s(RCP)` (1D)
  in `ℝ³`, a codimension-one event with a *scalar* separation along the common perpendicular. The Melnikov integral needs
  restating on that basis, and its exponent (`τ̃⊥/|∇ρ|` against the arc length) needs a derivation.
- **Theorem 6** (Poincaré–Hopf) checks: the degree of `−∇ρ/|∇ρ|` is `+1, −1, +1, −1` for the four classes (`−sgn I₃(H)`), `+1`
  at a Kato nucleus, `+1` at infinity for a molecule, `0` on `𝕋³`. Lemma 6.1's block-triangular Jacobian argument is sound.
- **Notation.** The text's `𝐉⁰ = −(ħ²/4m)∇ρ` clashes with the project's `J⁰ = ψ†ψ` (HANDOFF Part 11, AGENTS.md). Rename (for example
  `𝐊 := −(ħ²/4m)∇ρ`, "the dilation flux").

## 3. Lean (new file `lean/QtaimProofs/SelectorUniqueness.lean`, standard axioms only, builds)

| Lean name | What it is | Connects to |
| --- | --- | --- |
| `isotropic_vector_eq_zero` | Lemma 1.4: an `O(n)`-equivariant vector of `(q, F)` vanishes | generalises `SurfaceLaw.covariant_at_zero` (no dyadic) |
| `kinetic_coefficients_unique` | Lemma 2.1's coefficient step: `κ₀ = 0`, `κ₂ = 1` | the kinetic-representative choice of concordance 5.1 |
| `critical_point_attractor_iff`, `critical_point_cage_iff` | section 4.1: all-negative / all-positive eigenvalues by `I₁, I₂, I₃` | the Hessian classification used by `BasinsSaddle` and the critical-point search |
| `zeroFlux_iff_J0` | `J⁰·n = 0 ↔ ∇ρ·n = 0` | `SurfaceLaw.flux_iff_of_parallel` |
| `dirac_amplitude_boundary_term_vanishes` | spacetime: a real scaling leaves no boundary term in the first-order Dirac action | section 6.2 |

Already in the project's Lean and relevant (existing, not new): `KineticIdentity.kineticK_sub_kineticG` (`K − G = −¼Δρ`, the representative ambiguity); `OpenAtomLaplacian.lagK_on_solution` and `OpenAtomRegionalAction.regional_action_zero_of_zero_flux` (the Laplacian representative vanishes on shell; the regional action of the other is zero when the flux is); `TopologyPoincareHopf.alternating_count_of_inward`, `sum_sign_det_of_inward`, `sum_sign_det_of_periodic` (Theorem 6); `DiracGordon.gordon_pointwise` and `DiracCurrent.dirac_current_conserved` (Gordon, conservation); `DiracBoundary.first_order_form_iff` (representatives of the Dirac action); `SpacetimeSignatureCount.matrixInertia_rankSignature` (inertia types of a 4D Hessian); `SurfaceLaw*`, `BasinInt*`, `Determination` (the surface law and the basins). The new file is built on these.

Not in Lean, and why: the variation formula and Bianchi closure (needs a jet-bundle development), Gleason/Busch and Haar (Born
rule), the Sylvester closed form (a 2×2 matrix identity; checked in Wolfram instead), the Beltrami identity (second derivatives;
checked in Wolfram), Poincaré–Hopf: **corrected: this is already in the project's Lean** (`TopologyPoincareHopf`, `TopologyDegree`; see `first-principles.md` step 18); the coordinate-free degree identity of Lemma 6.1 itself is not restated there.

## 4. Checks run (2026-12-12)

- `wolfram/checks/lovelock_dyadic_identities.wls`, through the seat guard: Lemma 4.2 as pasted **fails**, corrected **passes**;
  Lemma 3.3 `inc(φ𝐈) = (∇²φ)𝐈 − ∇∇φ` **passes**.
- Numerical Sylvester solve (random negative-definite `H`, symmetric `T`): pasted form errs by 0.1 to 1.5, corrected form by 1e-16.
- Lean: `lake build QtaimProofs.SelectorUniqueness`; `#print axioms` gives `propext`, `Classical.choice`, `Quot.sound` for all
  five main theorems.

## 5. The page idea (for the website, after review)

**Working title:** *What an action principle does and does not choose: the atomic boundary.* Status "in review" until a passed
review; the site's design is settled (AGENTS.md), so this is one page in the existing form.

1. **The table of variations** (the page's core): phase channel → `J·n = 0`, trivial for real states; amplitude scaling →
   `J⁰·n = 0`, the QTAIM condition; translation → stress traction, overdetermined; first-order Dirac action → the amplitude
   channel gives nothing (spacetime, section 6). One picture: a basin with the three boundary terms.
2. **What it does not do:** the choice of the gradient representative (Q1) is still a choice; zero net flux is weaker than pointwise
   zero flux; the nodal-surface check.
3. **The partition comparison table** (QTAIM, Noether current, Ehrenfest, MEP, ELF) with the anomaly `𝒜_T = G(Ω) − K(Ω)`: zero only
   for QTAIM; Gauss's law forces electroneutrality for MEP basins at the cost of `𝒜_T ≠ 0`. A good small figure: H₂O or LiH.
4. **The selector as minimal coupling:** the phase-torsor action with its five axioms and what breaks when each is dropped (the
   paste's table, which is good).
5. **The stress ambiguity:** `α = 0` (Bader) against `α = ½` (virial-coercive), with the unique divergence-free line `α + β = 0`.
6. **The Poincaré–Hopf rule** in the coordinate-free degree form, with the four degrees.
7. **What is proved in Lean** (the table in section 3) and what is argued.

Page rules to keep: no claim of a derivation of zero flux; "depends on a choice" is stated in the open; every formula in the page
is one that the checks above cover or is marked "argued".

## 6. The spacetime version (proposals; nothing here is proved)

### 6.1 Part I on Minkowski space (worldline selector)

Take the base `B = (ℝ^{1,3}, η)` with signature `(+,−,−,−)` and a worldline `x^μ(τ)`. A3 then applies to the whole action (the
free particle `−mc√(η ẋẋ)` is reparametrization invariant). The theorem reads: `S = ∫[−mc√(η ẋẋ) + Q(χ̇ − A_μ ẋ^μ)] dτ`, with
parallel transport of the phase, `Q̇ = 0` and the Lorentz force `d(m u_μ)/dτ = −Q F_{μν}u^ν` (sign by convention).

- **A4 can be weakened.** In `n = 4` every polynomial concomitant of a skew `F` and `η` has an even number of free indices (the
  Levi-Civita tensor has four, an even number), so a vector from `(q, η, F)` does not exist even under the proper
  orthochronous group. Lemma 1.4's parity elimination then needs no `−𝐈` (which is `PT`, a symmetry the weak interaction
  breaks). In `n = 3` it does need it (the axial vector `*F`). *Claim to prove*: the same holds for smooth, not only
  polynomial, isotropic functions (stabiliser argument for generic `F`; null `F` needs a continuity step).
- This is the Lagrangian form of minimal coupling. It does not use the `F` field's own dynamics (the Maxwell term is not
  derived), consistent with concordance section 5.4.

### 6.2 Part II for the Dirac field

- **The first-order Dirac action sees only the phase channel.** For `ℒ = (iħc/2)(ψ̄γ^μ∂_μψ − ∂_μψ̄γ^μψ) − mc²ψ̄ψ`, a real local scaling
  `ψ ↦ (1+ε)ψ` leaves the boundary term `(i/2)(∂_με)(J^μ − conj J^μ) = 0` (Lean: `dirac_amplitude_boundary_term_vanishes`), and a
  phase `α` leaves `ħc α J^μ n_μ`. So Q4's amplitude channel gives **no** condition in the first-order action: the
  `∇ρ·n = 0` of QTAIM cannot come from it. This is the precise content of the concordance's open item 5 ("the second-order Dirac
  representative that gives a zero-flux condition for J⁰ was not re-derived").
- **The second-order form brings the choice back, as Gordon's decomposition.** `J^μ = (1/2m)(ψ̄ iħ∂^μψ + c.c.) + (ħ/2m)∂_ν(ψ̄σ^{μν}ψ)`:
  the convection term and the spin-magnetisation term. The magnetisation term has zero flux across any closed surface (Stokes),
  but not pointwise: `J^μ n_μ` and the convection flux differ pointwise by a tangential divergence on the boundary. This is the
  spacetime form of Part II step 1's Pauli spin-curl, and it shows the pointwise condition depends on which current is
  imposed.
- **The named slice.** The selector field is `ρ_u = u_μ J^μ` on the slice orthogonal to a unit timelike `u`; the boundary
  condition is `n^μ P_{u μ}{}^ν ∂_ν ρ_u = 0` with `n ⊥ u`. Changing `u` changes the basins (the selector frame postulate of
  HANDOFF Part 11). Theorems 2, 3, 4 and 6 hold slice by slice.
- **Poincaré–Hopf is frame-independent as a sum, not as a count.** The index sum `n_{(3,−3)} − n_BCP + n_RCP − n_CCP = 1` holds
  in every frame; the individual numbers may differ between frames. In spacetime the critical points are worldlines, and the
  catastrophes of Theorem 5 are events on them (fold: a worldline pair is born; the index sum is conserved).
- **Projective Super-GA.** Whether the Lovelock argument lifts to `G_{p,q,r}` Clifford formalism (Track II, STA `Cl_{1,3}`) is not
  examined here. The two natural statements are the STA form of Lemma 1.4 (a vector from a bivector) and the Gordon
  decomposition in `Cl_{1,3}`, where `ψ̃γ^μψ` and the spin bivector are the primitives.

## 7. Follow-up work (in order)

1. Blind review of: Lemma 1.1's gap, Theorem 2's reading as a classification (section 2.1), Theorem 5 item 2, and Lemma 4.3. Codex after
   2026-12-18 22:23; the Wolfram AI meanwhile (`review_submit.sh <pkg> <out> gpt-5.4`).
2. A symbolic check (Wolfram) of Lemma 1.2's variation formula and Lemma 1.3's closure; a numeric check of Lemma 4.3's curvature
   formula on a model density.
3. The nodal-surface test (H₂⁺ or LiH): pointwise `∇ρ·n = 0` from local scaling, not from `∇ψ·n = 0`.
4. Lean: restate Lemma 1.1 with the strengthened A1; the dilation scaling of `∫ρ` and `∫G` (`kinetic_coefficients_unique`'s
   hypothesis from the dilation action); the one-dimensional case of Lemma 1.2 (a jet of one variable); the index of a
   non-degenerate critical point as `−sgn I₃`.
5. Rename `𝐉⁰` of this text before any use; add the Gordon decomposition to the spacetime section after a derivation.
6. Decide, with the maintainer, whether the page of section 5 is written now (as "in review") or after the first review.

## 8. The addendum: Part VIII, the 4D Lorentzian dyadics and CCJ stress rigidity (pasted 2026-12-12; scrutiny)

Sanity check of Gemini's Part VIII (sections 8.1 to 8.5). Legend: ✅ checks (exact, numeric or Lean); ❌ a problem or an overclaim; 🟨 plausible, not rechecked.

| Item | Verdict |
| --- | --- |
| Signature `(−,+,+,+)` | ❌ The project's convention is West-Coast `(+,−,−,−)` (AGENTS.md). Convert before use: `u·u = −1` becomes `+1`, the Clifford relation `sym(γγ) = −I` becomes `+I`, `h_u = I + uu` becomes `I − uu`. |
| `I₄` in traces; Segre types; null screen projector `I:S⊥ = 2` | ✅ (`I₄` is the standard Newton form; `n·k = −1` gives `4 − 2 = 2`.) |
| Lorentzian Gauss theorem signs | ✅ (checked: outward normal of the future cap is `+u`, of the past cap `−u`; `ε = −1` gives the written signs.) |
| `(γ·U)(γ·V) = −U·V − iσ:(UV)`; Fierz–Pauli–Kofink `J·J = −J₅·J₅ = −c²(ρ_S² + ρ_P²)`, `J·J₅ = 0` | ✅ in `(−+++)` [recalled]. |
| Lemma 8.1 (first-order Dirac): the `ε` term cancels, `δ₁S = ∫α J_D·n` | ✅ `SelectorUniqueness.dirac_amplitude_boundary_term_vanishes` (the `ε` part, in the form `(i/2)(r − r̄) = 0`). The consequence for static states (`J_D ∥ u`, so `J_D·n = 0` trivially) holds. |
| Theorem 8.1 Branch A (Feynman–Gell-Mann, frame-free) | ❌ The claimed uniqueness has the same status as Part II: the second-order `(1,1)` action is a choice of representative, and the `ε` boundary term `ε n·∇ρ_S` is the Leibniz step (Lean: `FirstPrinciples.hasDerivAt_normSq` is the nonrelativistic analogue). `ρ_S = ψ̄ψ` is indefinite, so it is not a density. The Gordon magnetisation current `J_mag` has zero flux across a closed *spatial* 2-surface (Stokes); across the worldtube it is zero only up to the two cap 2-surface integrals, not identically as the text says. The sign of `(γ·D)² = −D·D − (q/2ħc)σ:F` was not rechecked. |
| Theorem 8.1 Branch B (`h_u`-projected) | ❌ (a) The Eckart velocity `u_J = J_D/(cρ_prop)` has slices orthogonal to it only if `u_J ∧ du_J = 0` (Frobenius); with a spatial current (magnetic field, spin–orbit) it fails, so "`∇_{4,u}u = 0` on integrable slices" is a hypothesis, not a property (section 7 of `first-principles.md`, in geometric algebra: `v ∧ ∇∧v = 0`). (b) `h·∇∇ρ_u·h` equals the slice Hessian only for hyperplane slices (zero extrinsic curvature); otherwise `D_aD_bρ + K_ab (u·∇ρ)`. (c) "positive-definite slice Hessian" should read "real-symmetric": the metric is positive definite, the Hessian has the usual mixed signature at critical points; the real spectral theorem still excludes Segre types II–IV. (d) "uniquely selects" is again the classification. |
| Lemma 8.2 (CCJ family) | ✅ in four dimensions with `η = diag(−1,1,1,1)`: `inc₄(φη) = −2(∇∇φ − □φ η)`, its divergence vanishes identically, and `I:(∇∇s − □s η) = −3□s` (`wolfram/checks/lovelock_dyadic_identities.wls`, exact). The general-`d` form `−(d−2)[∇∇φ − □φ I]` follows from the same computation and agrees with the 3D check. The classification itself is elementary: a divergence-free combination `a∇∇s + b□s I` has `b = −a`. |
| Theorem 8.2 (1) tangential traction shift | ❌ Not rechecked; depends on the Weingarten term as in Theorem 3. |
| Theorem 8.2 (2) regional energy shift `ΔE = 4ξ ∮ 𝒥·n` | ✅ The contraction `u·[∇∇s − □s η]·u = h:∇∇s` is right, so the energy-density shift is `−ξ(ħ²/m) h:∇∇s = 4ξ ∇_u·𝒥`. ❌ "unique open domains whose energy is free of the anomaly" overstates: net zero flux `∮𝒥·n = 0` suffices, not the pointwise condition. |
| Theorem 8.2 (3) trace pinning, `ξ_d = (d−2)/(4(d−1))` | ✅ `ξ₄ = 1/6`, `ξ₃ = 1/8` and `4ξ₃ = 1/2` (Lean: `FirstPrinciples.yamabe_virial_agree`); the trace of the shift `+3ξ(ħ²/m)□s` (Wolfram). ❌ the on-shell trace of the "minimal" stress as written (`−(ħ²/2m)□s + mc² s`) was not reproduced: evaluating `−(ħ²/m)(D*ψ̄·Dψ) − 2mc²ρ_S` with `D·Dψ = (mc/ħ)²ψ` gives `−(ħ²/2m)□s − mc² s`. The pinning of `ξ` (cancel the `□s` term) is unaffected; the mass term's sign is. |
| The coincidence `α = ½` (virial pin) `= 4ξ₃` (3D conformal) | ✅ as arithmetic and as two independent derivations; why the two criteria agree is not explained in the text. A remark to explore, not a claim. |
| Table 8.5 (candidate sieve) | ✅ as a summary; the `ρ_prop` row's "intrinsic `u_J`-projected hydrodynamic action" is ❌: unverified, and it is the one open competitor (`first-principles.md`, section 5). |

Net: Part VIII adds a correct and checked CCJ/Beltrami classification in 4D and a consistent spacetime table, and it
repeats the two structural caveats of Part II (the representative is a choice; "unique" means "classified"). It also
contains one real gap (Eckart slices) that the geometric-algebra form states directly.
