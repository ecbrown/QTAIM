# Gemini's variational-uniqueness derivation: phase-torsor selector and the zero-flux boundary

*Recorded 2026-12-12 at the maintainer's request, for item 4 of the 1.12.0 plan (HANDOFF.md, Part 12), the Bader (1990) concordance.*

**Status: unreviewed.** Superseded in part by `lovelock-dyadic-selector.md` (Gemini's second, coordinate-free text, with the Lean and the checks). The text below is Gemini's, pasted by the maintainer as a role prompt. Its "Current Task" was left as a placeholder, so it holds claims, not a worked proof. No one has independently checked it. It is internal research until derived and reviewed (AGENTS.md). Nothing in it may enter the manual or the site before a passed review.

## Findings of the agent that recorded it (Antigravity, 2026-12-12; not a review)

1. **Lemma 4 (parity).** "V_i ↦ −V_i = +V_i" is not a valid step. Parity forces an odd-rank concomitant to vanish only if the reflection acts as −1 on it and the construction is stated; the lemma as written is unproven, and B_i = C_i = D_iμ = 0 rests on it.
2. **Lemma 1 (Weil).** The appeal to Weil's converse is loose. What matters is compactness of the fiber and a translation-invariant probability measure, not the absence of one on T𝕋.
3. **Step 1 (divergence ambiguity).** The claim that no divergence term can be built from (ρ, g) is false in general: ∇²ρ is a legitimate scalar whose flux through a surface is the very ambiguity (G versus K) the step claims to remove. The elimination needs an argument, not "even rank".
4. **Step 2 (pointwise flux).** For real, time-reversal-invariant states J ≡ 0, so the α term is trivial and the pointwise zero flux comes only from the ε term. That needs local 1-body scaling, which is guardrail 1 itself; the hypothesis is strong and should be stated as such.
5. **Notation.** The text writes J⁰ = −(ħ²/4m)∇ρ, which conflicts with this repository's J⁰ (the density component of the 4-current, AGENTS.md notation guardrails). Rename before use.
6. **Overlap.** It overlaps HANDOFF Part 11 (unified AIM in the chemical geometric algebra) and the Bader chapter 8 concordance (`concordance/bader-1990-ch08.md`), where Bader's own variational derivation of the zero-flux condition lives.

## Next steps

- Blind review of Lemma 4 and Step 1 (Codex after 2026-12-18 22:23; the Wolfram AI meanwhile).
- Nonzero test: H₂⁺ or LiH, with an interatomic nodal surface, to check that pointwise ∇ρ·n = 0 follows from local scaling and not from the stronger ∇ψ·n = 0.
- Compare with Bader chapter 8 and section 8.5.

## Gemini's text (verbatim summary of the pasted prompt)

**Role.** A mathematical physicist, variational analyst and quantum chemical topologist, turning postulated selection rules (phase-torsor Selector Theory, and QTAIM's zero-flux condition J⁰(r)·n(r) = 0) into uniqueness theorems from δS = 0.

### Part I: Lovelock-style jet-bundle uniqueness engine

Setup: smooth n-dimensional base (B, g_ij), n ≥ 2, base Lagrangian L₀(b, ḃ); principal U(1)-bundle π: P → B, fiber 𝕋 = ℝ/2πℤ, phase χ, connection ω = dχ − A_i db^i, curvature F_ij = ∂_iA_j − ∂_jA_i.

Axioms for S_tot = ∫(L₀ + ℒ_sel) dt:
- **A1 (compact torsor probability):** initial selector data over each b form a homogeneous U(1)-torsor with a translation-invariant probability measure ν_b.
- **A2 (minimal derivative order):** E(S_tot) = 0 is a non-degenerate first-order flow on the selector sector and at most second-order in b(t).
- **A3 (reparametrization invariance, rest regularity):** S_sel is invariant under orientation-preserving reparametrizations, and ℒ_sel is C¹ across zero velocity.
- **A4 (Lovelock–Utiyama 0-jet naturality, gauge covariance):** ℒ_sel is a local concomitant of the dynamical variables and (g_ij, A_i), covariant under unoriented Diff(B) (including J = −I), invariant under χ ↦ χ + α(b), A_i ↦ A_i + ∂_iα.
- **A5 (neutral decoupling):** a neutral selector state exists with no backreaction on E_b(L₀).

Proof chain:
1. **Lemma 1 (Weil–Helmholtz–Darboux):** a scalar ℒ(t, χ, χ̇) either has ∂²ℒ/∂χ̇² ≠ 0 (Cauchy space T𝕋, non-compact, no invariant finite measure) or is affine in χ̇ (Helmholtz cancels χ̇); a conjugate charge q_χ ∈ ℝ is mandatory.
2. **Lemma 2 (Euler homogeneity, presymplectic reduction):** by A3, ℒ_sel dt = θ + dW with θ = Φ dχ + Ω_i db^i; the variation is governed by ϖ = dθ.
3. **Lemma 3 (Utiyama coframe, Bianchi closure):** in the coframe {dq_χ, ω, db^i}, ϖ = μ dq_χ∧ω + C_i dq_χ∧db^i + B_i db^i∧ω + ½F̃_ij db^i∧db^j, with dϖ = 0 giving ∂_{q_χ}B_i = D_iμ, D_[iB_j] = 0, ∂_{q_χ}F̃_ij = −μF_ij + 2D_[iC_j].
4. **Lemma 4 (Lovelock tensor-parity elimination):** in normal and Fock–Schwinger coordinates the arguments (q_χ, δ_kl, F_kl) have even rank; under J = −I rank-1 covectors flip sign ("V_i ↦ −V_i = +V_i"), forcing B_i = C_i = D_iμ = 0.
5. **Main theorem:** with Q_χ(q_χ) = ∫μ du (μ ≠ 0 by A2, F⁽⁰⁾ = 0 by A5), S_tot = ∫[L₀(b, ḃ) + Q_χ(χ̇ − A_i ḃ^i)] dt up to a boundary term. Its stationarity gives parallel phase transport, charge conservation, the Lorentz reaction −Q_χF_ij ḃ^j, and, with Gleason/Busch and Haar (ν_b = dχ/2π), Born-probability preservation along histories.

### Part II: QTAIM's zero-flux boundary

**Notation guardrail (Gemini's).** Do not equate J⁰·n = 0 with J^μ n_μ = 0 for the 4-current; the latter reduces to J·n = 0 and holds trivially for real time-reversal-invariant states. QTAIM's boundary vector is J⁰(r) := −(ħ²/4m)∇ρ(r), so J⁰·n = 0 ⇔ ∇ρ·n = 0. (See finding 5: this notation conflicts with the repository's.)

**Step 1 (eliminating the Anderson–Ayers / Cioslowski–Karwowski divergence ambiguity).** Shifting ℒ by α(ħ²/4m)∇²ρ interpolates between G = (ħ²/2m)|Dψ|² and K = −(ħ²/2m)Re(ψ*D²ψ) without changing bulk equations but changing the boundary flux. Imposing 1-jet Sobolev locality on H¹(Ω), U(1) gauge invariance, sesquilinearity, kinetic coercivity (T ≥ 0) and O(3) parity: (1) any 0-jet divergence C^i(ρ, g) vanishes (even-rank arguments, J = −I); (2) any 1-jet Pauli spin-curl C = ∇×(ψ†σψ) has zero flux across a closed boundary (Stokes); (3) coercivity removes the on-shell-vanishing 4-component Dirac Lagrangian in favour of coercive reductions (SR-ZORA, modified Dirac). So G and J⁰ = −(ħ²/4m)∇ρ are uniquely selected.

**Step 2 (pointwise zero flux).** Varying the 1-jet open-subsystem action W_G[Ω] about an on-shell state under local multiplicative ℂ^× deformations δψ = (ε(r,t) − (i/ħ)α(r,t))ψ leaves
δW_G|on-shell = ∫dt ∮_{∂Ω} [α (J·n) + 2ε (J⁰·n)] dS,
and demanding this vanish for all smooth α, ε gives J·n = 0 and pointwise J⁰·n = 0.

**Three guardrails.**
1. *Exact variation class (1-body multiplicative).* Unrestricted δψ on ∂Ω forces ∇ψ·n = 0 (too strong; fails on nodal interatomic surfaces where ψ = 0, ∇ψ·n ≠ 0, yet ∇ρ·n = 0). A constant ε₀ gives only the net flux ∮J⁰·n = 0 (too weak; Cassam-Chenaï / Shahbazian). Local scaling γ₁(r; r′) ↦ e^{ε(r)+ε(r′)}γ₁(r; r′) is the necessary and sufficient hypothesis.
2. *1-RDM domain.* Formulate correlated N-electron proofs on the 1-RDM kinetic functional G[γ₁] = (ħ²/2m)[D_r·D*_{r′}γ₁(r; r′)]_{r′=r}, so that 3N-space variations do not bring 2-RDM pair-density gradients ∇₁ρ₂ into ∂Ω.
3. *On-shell subsystem selection.* State J⁰·n = 0 as an on-shell open-subsystem domain-selection theorem for a given γ₁, avoiding the off-shell moving-boundary non-differentiability of Nasertayoob–Shahbazian across nuclear catastrophes, and admitting non-nuclear attractors.

**Working instructions (Gemini's).** Argue in the order Definitions → Axioms → Lemmas → Main Theorem → Proof → Sharpness / Counterexample Audit; keep every axiom non-circular and say what happens when any single axiom is dropped; keep all three QTAIM guardrails.

## Lean status (searched 2026-12-12, source only; nothing built)

Nothing in `lean/QtaimProofs` covers this derivation (the selector action, its four lemmas, local 1-body scaling). Related and proved: `SurfaceLaw.covariant_parallel`, `SurfaceLaw.flux_iff_of_parallel`, `SurfaceLaw.CovariantCondition.exists_factor_angle`, `SurfaceLawVariable` (no continuous angle other than a right angle determines the atom), `SurfaceLaw.volume_basin_eq_zero`, `SurfaceLaw.not_partition_of_stationary_current`, `SurfaceLaw.hasDerivAt_diracAction_timeComponent`, `OpenAtom.hasDerivAt_actionK_on_solution`. If the review keeps the derivation: first the corrected parity lemma over the covariance machinery, then a 1-RDM local-scaling statement. Part I's Bianchi-closure chain is a large new development, and Lemma 1 needs Mathlib's Haar uniqueness.
