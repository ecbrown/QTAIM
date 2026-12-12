# Independent check of twelve mathematical claims (blind pass)

You are an independent mathematical reviewer. Below are twelve claims from a derivation of the zero-flux atom of
quantum chemistry, stated with their conventions. For each claim give a verdict: TRUE, TRUE WITH A STATED EXTRA
HYPOTHESIS (name it), or FALSE (give the first wrong step and, if you can, a counterexample). Prefer a concrete test
case with nonzero terms over a general argument. Do not assume any claim is correct because it is stated. Number your
findings C1 to C12, quote the exact text each finding concerns, and finish with a short list of hidden assumptions
that you think the whole chain relies on. You cannot run commands; say so where a check would need a computer algebra
system, and give the exact expression you would evaluate.

## Conventions
Atomic-style notation: ħ, m kept explicit. ψ real or complex, C^2 on R^n (n ≥ 1). G = (ħ²/2m)|Dψ|² with D = ∇ − iqA/ħc.
ρ = |ψ|². For real ψ without A: G = (ħ²/2m)|∇ψ|², K = −(ħ²/2m) ψ Δψ. Flat Minkowski space for the spacetime claims.

## The claims

**C1 (positivity fixes the representative).** Let ψ range over all C² real functions on R^n and consider the family
T_α = ½|∇ψ|² + α Δ(ψ²). If T_α(x) ≥ 0 for every ψ and every x, then α = 0.

**C2 (first-order Dirac action).** For S = ∫_W { (iħc/2)[ψ̄ γ·D ψ − (D*ψ̄ ·γ) ψ] − mc² ψ̄ψ } and an on-shell ψ, the variation
δψ = (ε − iα/ħ) ψ (ε, α real functions, vanishing on the spacelike caps) leaves the boundary integral
∫_{timelike boundary} α (c ψ̄γψ)·n and no term in ε.

**C3 (second-order action, amplitude channel).** For W = N∫dt∫_Ω dV Tr{ (iħ/2)[(∂_tΨ)Ψ† − Ψ ∂_tΨ†] − (ħ²/2m)(DΨ)·(DΨ)† − [ṽ + W_int + H_{N−1}]ΨΨ† }
(trace over spin and the other N−1 electrons) and the one-body deformation δΨ = (ε(r,t) − iα(r,t)/ħ)Ψ acting on
coordinate r only, on an on-shell Ψ, the first variation is ∫dt∮_{∂Ω}[ α J·n + 2ε J⁰·n ] dS with
J⁰ = −(ħ²/4m)∇ρ and ρ the one-electron density.

**C4 (Beltrami operator).** On flat R^{p,q} (d = p+q) with metric η, define for a symmetric Φ
inc Φ = −□Φ + 2 sym ∇(∇·Φ) − ∇∇(tr Φ) + [□(tr Φ) − ∇·(∇·Φ)] η.
Then inc(φ η) = −(d−2)[∇∇φ − (□φ) η], and ∇·(inc Φ) = 0 for every Φ.

**C5 (conformal and virial values).** The coefficient ξ_d = (d−2)/(4(d−1)) gives ξ_3 = 1/8 and ξ_4 = 1/6. In 3D, for
the stress σ_(α,−α) = σ_B + α(ħ²/4m)[H − (tr H) I] (H = ∇∇ρ, σ_B = (ħ²/4m)H − 2G with G the symmetrised kinetic dyadic),
the pointwise virial trace satisfies −½ tr σ_(α,−α) = G + (½ − α)∇·J⁰ with J⁰ = −(ħ²/4m)∇ρ, G = tr 𝐆, and ∇·J⁰ = K − G.
So the virial trace equals the coercive density G exactly at α = ½ = 4ξ_3.

**C6 (Poincaré–Hopf for the density).** Let ρ be C³ on R³, ∇ρ pointing inward at infinity, with finitely many
non-degenerate critical points. Then n_(3,−3) − n_(3,−1) + n_(3,+1) − n_(3,+3) = 1 (maxima, saddles of one positive Hessian
eigenvalue, saddles of two, minima). On the 3-torus the same sum is 0. At a Kato nucleus (cusp) the index of −∇ρ/|∇ρ| is +1.

**C7 (Hessian classes).** For a real symmetric 3×3 matrix with invariants I1 = tr, I2 = ½[(tr)² − tr(H²)], I3 = det: all three
eigenvalues are negative iff I1 < 0, I2 > 0, I3 < 0; all positive iff I1 > 0, I2 > 0, I3 > 0.

**C8 (kinetic identity).** For real orbitals ψ_i with occupations n_i, G = ½ Σ n_i|∇ψ_i|², K = −½ Σ n_i ψ_i Δψ_i, ρ = Σ n_i ψ_i²:
K − G = −¼ Δρ.

**C9 (Sylvester closed form).** Let H be a real symmetric 2×2 matrix with trace τ and determinant δ, T symmetric 2×2, λ a
number such that λ − μ_i − μ_j ≠ 0 for the eigenvalues μ_i of H. The solution W of λW − HW − WH = −T is
W = −[(λ² − 3τλ + 2τ² + 2δ)T + (λ − 2τ)(HT + TH) + 2HTH] / [(λ − τ)(λ² − 2τλ + 4δ)].

**C10 (Eckart slices).** For a unit timelike vector field v (Dirac current J = ρ v), hypersurfaces orthogonal to v exist
locally iff v ∧ dv = 0 (Frobenius). If J has a nonzero spatial part with nonzero curl in the rest frame of the nuclei, this
generally fails.

**C11 (Gordon current).** The Dirac current splits as J^μ = (convection) + (magnetisation) with magnetisation
= (ħ/2m)∂_ν(ψ̄σ^{μν}ψ). Its flux through a closed spatial 2-surface vanishes identically (Stokes). Its flux through the timelike
boundary of a spacetime tube W⁴ equals the difference of the two cap 2-surface integrals of the antisymmetric tensor, and is
not zero in general.

**C12 (Takabayasi).** For a Dirac spinor, J_μJ^μ = c²(ψ̄ψ)² + c²(ψ̄iγ5ψ)² (mostly-minus signature), J·J5 = 0, and the invariant
ρ_prop = (1/c)√(J·J) = √((ψ̄ψ)² + (ψ̄iγ5ψ)²) ≥ 0 with J = ρ_prop c v for a unit timelike v.
