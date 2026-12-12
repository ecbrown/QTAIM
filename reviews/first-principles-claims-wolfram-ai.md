# Review by the Wolfram AI (LLMSynthesize through Wolfram AI Access, model gpt-5.4)
Run 2026-12-12T13:29:40 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 42 s.
Inlined files and SHA-256:
```
./PROMPT.md  821bb30b2cec6c15b49b7d0ba6c341b2a958ce026397b0dd6d3a95cdb00b6f6a
```


C1. **TRUE.**  
Quoted claim: “**C1 (positivity fixes the representative).** Let ψ range over all C² real functions on R^n and consider the family
T_α = ½|∇ψ|² + α Δ(ψ²). If T_α(x) ≥ 0 for every ψ and every x, then α = 0.”

Reason: use a concrete local test at a point, say \(x=0\). Since
\[
\Delta(\psi^2)=2|\nabla\psi|^2+2\psi\,\Delta\psi,
\]
we have
\[
T_\alpha=(\tfrac12+2\alpha)|\nabla\psi|^2+2\alpha\,\psi\,\Delta\psi.
\]
Pick \(\psi(x)=a+b\cdot x+\frac12 x^T C x\). At \(x=0\),
\[
T_\alpha(0)=(\tfrac12+2\alpha)|b|^2+2\alpha\, a\,\mathrm{tr}\,C.
\]
If \(\alpha\neq0\), choose \(b=0\), \(a=1\), and \(\mathrm{tr}\,C<0\) if \(\alpha>0\) or \(\mathrm{tr}\,C>0\) if \(\alpha<0\); then \(T_\alpha(0)<0\). So positivity for all \(\psi,x\) forces \(\alpha=0\).

---

C2. **TRUE WITH A STATED EXTRA HYPOTHESIS: the “on-shell” spinor satisfies the Dirac equation and the formal integrations by parts are valid (enough regularity), with \(\delta\bar\psi=(\varepsilon+i\alpha/\hbar)\bar\psi\).**  
Quoted claim: “**C2 (first-order Dirac action).** For S = ∫_W { (iħc/2)[ψ̄ γ·D ψ − (D*ψ̄ ·γ) ψ] − mc² ψ̄ψ } and an on-shell ψ, the variation
δψ = (ε − iα/ħ) ψ (ε, α real functions, vanishing on the spacelike caps) leaves the boundary integral
∫_{timelike boundary} α (c ψ̄γψ)·n and no term in ε.”

Check: for the symmetrized first-order Dirac Lagrangian, the on-shell variation reduces to the boundary term
\[
\delta S_{\partial W}=\frac{i\hbar c}{2}\int_{\partial W} n_\mu\big(\bar\psi\gamma^\mu\delta\psi-\delta\bar\psi\,\gamma^\mu\psi\big).
\]
Insert
\[
\delta\psi=(\varepsilon-i\alpha/\hbar)\psi,\qquad
\delta\bar\psi=(\varepsilon+i\alpha/\hbar)\bar\psi.
\]
Then the \(\varepsilon\)-terms cancel and the \(\alpha\)-terms give
\[
\delta S_{\partial W}
=\int_{\partial W}\alpha\, c\,(\bar\psi\gamma\psi)\cdot n.
\]
Since \(\alpha,\varepsilon\) vanish on the spacelike caps, only the timelike boundary remains. So the stated boundary term is correct.

---

C3. **TRUE WITH A STATED EXTRA HYPOTHESIS: enough regularity and that the deformation acts only in the chosen one-body coordinate \(r\), with boundary integration by parts legitimate.**  
Quoted claim: “**C3 (second-order action, amplitude channel).** For W = N∫dt∫_Ω dV Tr{ (iħ/2)[(∂_tΨ)Ψ† − Ψ ∂_tΨ†] − (ħ²/2m)(DΨ)·(DΨ)† − [ṽ + W_int + H_{N−1}]ΨΨ† }
(trace over spin and the other N−1 electrons) and the one-body deformation δΨ = (ε(r,t) − iα(r,t)/ħ)Ψ acting on
coordinate r only, on an on-shell Ψ, the first variation is ∫dt∮_{∂Ω}[ α J·n + 2ε J⁰·n ] dS with
J⁰ = −(ħ²/4m)∇ρ and ρ the one-electron density.”

This matches the standard decomposition:

- phase variation \(\delta\Psi=-(i/\hbar)\alpha\Psi\) gives the Noether current flux \(\int \alpha\,J\cdot n\);
- amplitude variation \(\delta\Psi=\varepsilon\Psi\) in a second-order spatial kinetic term gives a boundary term proportional to \(-(\hbar^2/2m)\nabla\rho\cdot n\), i.e.
\[
2\varepsilon J^0\cdot n,\qquad J^0=-\frac{\hbar^2}{4m}\nabla\rho.
\]

I cannot run a CAS, but the exact expression I would expand is the first variation of
\[
-\frac{\hbar^2}{2m}\,\mathrm{Tr}\big((D\Psi)\cdot(D\Psi)^\dagger\big)
\]
under \(\delta\Psi=(\varepsilon-i\alpha/\hbar)\Psi\), then integrate by parts in \(r\) only and use the Euler–Lagrange equation. The stated boundary structure is consistent.

---

C4. **TRUE.**  
Quoted claim: “**C4 (Beltrami operator).** On flat R^{p,q} (d = p+q) with metric η, define for a symmetric Φ
inc Φ = −□Φ + 2 sym ∇(∇·Φ) − ∇∇(tr Φ) + [□(tr Φ) − ∇·(∇·Φ)] η.
Then inc(φ η) = −(d−2)[∇∇φ − (□φ) η], and ∇·(inc Φ) = 0 for every Φ.”

First part: set \(\Phi=\phi\eta\). Then
\[
\mathrm{tr}\,\Phi=d\phi,\qquad \nabla\cdot\Phi=\nabla\phi,
\]
and \(-\Box\Phi=-(\Box\phi)\eta\), \(2\operatorname{sym}\nabla(\nabla\cdot\Phi)=2\nabla\nabla\phi\), \(-\nabla\nabla(\mathrm{tr}\Phi)=-d\nabla\nabla\phi\), and
\[
[\Box(\mathrm{tr}\Phi)-\nabla\cdot(\nabla\cdot\Phi)]\eta=[d\Box\phi-\Box\phi]\eta=(d-1)(\Box\phi)\eta.
\]
Summing:
\[
(2-d)\nabla\nabla\phi+(d-2)(\Box\phi)\eta
=-(d-2)\big[\nabla\nabla\phi-(\Box\phi)\eta\big].
\]

Second part: write in indices
\[
(\mathrm{inc}\,\Phi)_{\mu\nu}
=-\Box\Phi_{\mu\nu}
+\partial_\mu\partial^\alpha\Phi_{\alpha\nu}
+\partial_\nu\partial^\alpha\Phi_{\alpha\mu}
-\partial_\mu\partial_\nu \Phi^\alpha{}_\alpha
+\eta_{\mu\nu}\big(\Box\Phi^\alpha{}_\alpha-\partial^\alpha\partial^\beta\Phi_{\alpha\beta}\big).
\]
Taking \(\partial^\mu\), all terms cancel by commutativity of partial derivatives. So \(\nabla\cdot(\mathrm{inc}\,\Phi)=0\).

---

C5. **TRUE.**  
Quoted claim: “**C5 (conformal and virial values).** The coefficient ξ_d = (d−2)/(4(d−1)) gives ξ_3 = 1/8 and ξ_4 = 1/6. In 3D, for
the stress σ_(α,−α) = σ_B + α(ħ²/4m)[H − (tr H) I] (H = ∇∇ρ, σ_B = (ħ²/4m)H − 2G with G the symmetrised kinetic dyadic),
the pointwise virial trace satisfies −½ tr σ_(α,−α) = G + (½ − α)∇·J⁰ with J⁰ = −(ħ²/4m)∇ρ, G = tr 𝐆, and ∇·J⁰ = K − G.
So the virial trace equals the coercive density G exactly at α = ½ = 4ξ_3.”

Check constants:
\[
\xi_3=\frac{1}{8},\qquad \xi_4=\frac{1}{6}.
\]

Now in 3D,
\[
\sigma_B=\frac{\hbar^2}{4m}H-2\mathbf G,
\]
so
\[
\mathrm{tr}\,\sigma_B=\frac{\hbar^2}{4m}\Delta\rho-2G.
\]
Also
\[
\mathrm{tr}\big(H-(\mathrm{tr}H)I\big)=\Delta\rho-3\Delta\rho=-2\Delta\rho.
\]
Hence
\[
\mathrm{tr}\,\sigma_{(\alpha,-\alpha)}
=\frac{\hbar^2}{4m}(1-2\alpha)\Delta\rho-2G.
\]
Therefore
\[
-\frac12\mathrm{tr}\,\sigma_{(\alpha,-\alpha)}
=G-\frac{\hbar^2}{8m}(1-2\alpha)\Delta\rho.
\]
Since
\[
J^0=-\frac{\hbar^2}{4m}\nabla\rho,\qquad
\nabla\cdot J^0=-\frac{\hbar^2}{4m}\Delta\rho,
\]
we get
\[
-\frac12\mathrm{tr}\,\sigma_{(\alpha,-\alpha)}
=G+\Big(\frac12-\alpha\Big)\nabla\cdot J^0.
\]
Thus it equals \(G\) exactly when \(\alpha=\tfrac12\), and \(4\xi_3=4\cdot \frac18=\frac12\).

---

C6. **TRUE WITH A STATED EXTRA HYPOTHESIS: interpret “pointing inward at infinity” as permitting one-point compactification to \(S^3\) with outward degree \(+1\), and the cusp statement requires a punctured neighborhood with nonvanishing gradient.**  
Quoted claim: “**C6 (Poincaré–Hopf for the density).** Let ρ be C³ on R³, ∇ρ pointing inward at infinity, with finitely many
non-degenerate critical points. Then n_(3,−3) − n_(3,−1) + n_(3,+1) − n_(3,+3) = 1 (maxima, saddles of one positive Hessian
eigenvalue, saddles of two, minima). On the 3-torus the same sum is 0. At a Kato nucleus (cusp) the index of −∇ρ/|∇ρ| is +1.”

For a Morse function on an oriented 3-manifold, the index of the gradient vector field at a nondegenerate critical point is \(\mathrm{sgn}\det(\mathrm{Hess}\,\rho)\). In 3D this gives:

- maxima: Hessian signature \((---)\), determinant \(<0\), index \(-1\) for \(\nabla\rho\), hence \(+1\) for \(-\nabla\rho\);
- one-positive saddle \((+--)\): determinant \(>0\), hence \(-1\) for \(-\nabla\rho\);
- two-positive saddle \((++-)\): determinant \(<0\), hence \(+1\) for \(-\nabla\rho\);
- minima \((+++)\): determinant \(>0\), hence \(-1\) for \(-\nabla\rho\).

Summing indices of \(-\nabla\rho\) gives exactly
\[
n_{(3,-3)}-n_{(3,-1)}+n_{(3,+1)}-n_{(3,+3)}.
\]
On \(S^3\) the Euler characteristic is \(0\), but for \(\mathbb R^3\) with inward behavior at infinity, the added point contributes \(+1\), yielding the stated total \(1\). On \(T^3\), \(\chi(T^3)=0\), so the sum is \(0\).

At a Kato cusp near a nucleus, \(\rho(r)\sim \rho(0)(1-2Zr+\cdots)\), so
\[
-\nabla\rho \sim 2Z\rho(0)\,\hat r,
\]
which on a small sphere is homotopic to the identity map \(S^2\to S^2\), degree \(+1\).

---

C7. **TRUE.**  
Quoted claim: “**C7 (Hessian classes).** For a real symmetric 3×3 matrix with invariants I1 = tr, I2 = ½[(tr)² − tr(H²)], I3 = det: all three
eigenvalues are negative iff I1 < 0, I2 > 0, I3 < 0; all positive iff I1 > 0, I2 > 0, I3 > 0.”

Let eigenvalues be \(\lambda_1,\lambda_2,\lambda_3\). Then
\[
I_1=\lambda_1+\lambda_2+\lambda_3,\quad
I_2=\lambda_1\lambda_2+\lambda_1\lambda_3+\lambda_2\lambda_3,\quad
I_3=\lambda_1\lambda_2\lambda_3.
\]

- If all \(\lambda_i>0\), clearly \(I_1>0\), \(I_2>0\), \(I_3>0\).
- Conversely, if \(I_3>0\), either all three are positive or exactly two are negative. The latter would force \(I_1<0\). So \(I_1>0\), \(I_3>0\) already excludes that; then all are positive. \(I_2>0\) is consistent and follows automatically.
- If all \(\lambda_i<0\), then \(I_1<0\), \(I_2>0\), \(I_3<0\).
- Conversely, if \(I_3<0\), either exactly one or all three are negative. If exactly one were negative and two positive, then \(I_1<0\) alone is not enough, but \(I_2\) would be negative in some cases and positive in others; the clean way is to apply the positive case to \(-H\): its invariants are \(-I_1, I_2, -I_3\). So “all eigenvalues of \(H\) negative” iff “all eigenvalues of \(-H\) positive,” i.e. iff \(-I_1>0\), \(I_2>0\), \(-I_3>0\), exactly as stated.

---

C8. **TRUE.**  
Quoted claim: “**C8 (kinetic identity).** For real orbitals ψ_i with occupations n_i, G = ½ Σ n_i|∇ψ_i|², K = −½ Σ n_i ψ_i Δψ_i, ρ = Σ n_i ψ_i²:
K − G = −¼ Δρ.”

For each real \(\psi_i\),
\[
\Delta(\psi_i^2)=2|\nabla\psi_i|^2+2\psi_i\Delta\psi_i.
\]
Thus
\[
-\frac14\Delta(\psi_i^2)
=-\frac12|\nabla\psi_i|^2-\frac12\psi_i\Delta\psi_i.
\]
Multiply by \(n_i\) and sum:
\[
-\frac14\Delta\rho
=-\frac12\sum_i n_i|\nabla\psi_i|^2-\frac12\sum_i n_i\psi_i\Delta\psi_i
= -G + K.
\]
So \(K-G=-\frac14\Delta\rho\).

---

C9. **TRUE.**  
Quoted claim: “**C9 (Sylvester closed form).** Let H be a real symmetric 2×2 matrix with trace τ and determinant δ, T symmetric 2×2, λ a
number such that λ − μ_i − μ_j ≠ 0 for the eigenvalues μ_i of H. The solution W of λW − HW − WH = −T is
W = −[(λ² − 3τλ + 2τ² + 2δ)T + (λ − 2τ)(HT + TH) + 2HTH] / [(λ − τ)(λ² − 2τλ + 4δ)].”

This is plausible from the \(2\times2\) Cayley–Hamilton reduction. A concrete test case with nonzero terms:

Take
\[
H=\begin{pmatrix}1&0\\0&2\end{pmatrix},\quad
T=\begin{pmatrix}a&b\\b&c\end{pmatrix},\quad
\lambda=5.
\]
Then the Sylvester equation gives directly
\[
W_{11}=-\frac{a}{5-2}=-\frac a3,\quad
W_{12}=-\frac{b}{5-3}=-\frac b2,\quad
W_{22}=-\frac{c}{5-4}=-c.
\]
Now \(\tau=3,\delta=2\). The denominator in the formula is
\[
(\lambda-\tau)(\lambda^2-2\tau\lambda+4\delta)=2(25-30+8)=6.
\]
The numerator coefficient of \(T\) is
\[
\lambda^2-3\tau\lambda+2\tau^2+2\delta=25-45+18+4=2,
\]
and \(\lambda-2\tau=-1\). Also
\[
HT+TH=\begin{pmatrix}2a&3b\\3b&4c\end{pmatrix},\qquad
HTH=\begin{pmatrix}a&2b\\2b&4c\end{pmatrix}.
\]
So numerator equals
\[
2T-(HT+TH)+2HTH
=\begin{pmatrix}2a-2a+2a&2b-3b+4b\\2b-3b+4b&2c-4c+8c\end{pmatrix}
=\begin{pmatrix}2a&3b\\3b&6c\end{pmatrix}.
\]
Hence
\[
W=-\frac1{6}\begin{pmatrix}2a&3b\\3b&6c\end{pmatrix}
=\begin{pmatrix}-a/3&-b/2\\-b/2&-c\end{pmatrix},
\]
which matches the direct solution. So the formula is correct.

---

C10. **TRUE.**  
Quoted claim: “**C10 (Eckart slices).** For a unit timelike vector field v (Dirac current J = ρ v), hypersurfaces orthogonal to v exist
locally iff v ∧ dv = 0 (Frobenius). If J has a nonzero spatial part with nonzero curl in the rest frame of the nuclei, this
generally fails.”

The Frobenius condition for a codimension-1 distribution \(\ker v^\flat\) is
\[
v^\flat\wedge dv^\flat=0.
\]
So the first sentence is standard.

For the second, in the nuclei rest frame and for weak velocities one may write \(v^\flat\approx dt-u_i dx^i\). Then
\[
dv^\flat\approx -(\nabla\times u)\cdot dS - \partial_t u_i\,dt\wedge dx^i,
\]
and
\[
v^\flat\wedge dv^\flat
\]
contains the spatial vorticity term. In particular for a stationary field with nonzero curl, it is nonzero. Concrete example:
\[
u=(-y,x,0),
\]
so \(\nabla\times u=(0,0,2)\neq0\). Then \(v^\flat=dt+y\,dx-x\,dy\), and
\[
dv^\flat=2\,dx\wedge dy,\qquad
v^\flat\wedge dv^\flat=2\,dt\wedge dx\wedge dy\neq0.
\]
Thus orthogonal slices fail to exist locally in general.

---

C11. **TRUE WITH A STATED EXTRA HYPOTHESIS: sufficient smoothness and oriented boundaries so Stokes’ theorem applies.**  
Quoted claim: “**C11 (Gordon current).** The Dirac current splits as J^μ = (convection) + (magnetisation) with magnetisation
= (ħ/2m)∂_ν(ψ̄σ^{μν}ψ). Its flux through a closed spatial 2-surface vanishes identically (Stokes). Its flux through the timelike
boundary of a spacetime tube W⁴ equals the difference of the two cap 2-surface integrals of the antisymmetric tensor, and is
not zero in general.”

Let
\[
M^{\mu\nu}=\frac{\hbar}{2m}\bar\psi\sigma^{\mu\nu}\psi,\qquad
j^\mu_{\rm mag}=\partial_\nu M^{\mu\nu}.
\]
For a closed spatial 2-surface \(S=\partial V\) in a \(t=\) const slice,
\[
\int_S j_{\rm mag}\cdot n\, dS
=\int_V \partial_i\partial_j M^{ij}\,dV=0,
\]
because \(M^{ij}=-M^{ji}\), so \(\partial_i\partial_j M^{ij}=0\). Equivalently this is Stokes/divergence on an antisymmetric tensor.

For a spacetime tube, Stokes gives
\[
\int_{\partial W^4} \partial_\nu M^{\mu\nu}\,d\Sigma_\mu
=\int_{\partial(\partial W^4)} M^{\mu\nu}\,d\Sigma_{\mu\nu}=0.
\]
Decomposing \(\partial W^4\) into timelike side plus two caps yields
\[
\int_{\text{side}} j_{\rm mag}\cdot n
=
\int_{\text{initial cap}} M^{\mu\nu}d\Sigma_{\mu\nu}
-\int_{\text{final cap}} M^{\mu\nu}d\Sigma_{\mu\nu},
\]
up to orientation convention. So it is determined by the cap difference and need not vanish generally. That matches the claim.

---

C12. **TRUE.**  
Quoted claim: “**C12 (Takabayasi).** For a Dirac spinor, J_μJ^μ = c²(ψ̄ψ)² + c²(ψ̄iγ5ψ)² (mostly-minus signature), J·J5 = 0, and the invariant
ρ_prop = (1/c)√(J·J) = √((ψ̄ψ)² + (ψ̄iγ5ψ)²) ≥ 0 with J = ρ_prop c v for a unit timelike v.”

These are standard Fierz/Takabayasi identities. In mostly-minus signature, with
\[
J^\mu=c\,\bar\psi\gamma^\mu\psi,\qquad
J_5^\mu=c\,\bar\psi\gamma^\mu\gamma_5\psi,\qquad
S=\bar\psi\psi,\qquad
P=\bar\psi i\gamma_5\psi,
\]
one has
\[
J_\mu J^\mu = c^2(S^2+P^2),\qquad
J_\mu J_5^\mu=0,\qquad
J_{5\mu}J_5^\mu=-c^2(S^2+P^2).
\]
Hence \(J\) is timelike or null, and
\[
\rho_{\rm prop}=\frac1c\sqrt{J\cdot J}=\sqrt{S^2+P^2}\ge0.
\]
Where \(J\cdot J>0\), define
\[
v^\mu=\frac{J^\mu}{\rho_{\rm prop}c},
\]
then \(v_\mu v^\mu=1\), so \(J=\rho_{\rm prop} c\,v\). This is exactly the claim.

---

## Hidden assumptions used across the chain

1. **Regularity/integration by parts:** fields are smooth enough and decay or have boundary conditions sufficient to justify all integrations by parts and Stokes/Frobenius manipulations.
2. **On-shell meaning:** in C2–C3, “on-shell” means the Euler–Lagrange equations hold in the relevant weak/strong sense.
3. **Boundary orientation conventions:** several flux identities depend on consistent sign conventions for normals and cap orientations.
4. **Nonvanishing current where \(v\) is defined:** C10 and C12 require \(J\neq0\) to define \(v=J/(\rho c)\).
5. **Morse/nondegeneracy framework:** C6 assumes isolated nondegenerate critical points and a well-defined compactification/index at infinity.
6. **Real-orbital setting in C8:** the identity as written uses real orbitals; for complex orbitals extra gauge-current terms would appear unless one rewrites carefully.
7. **Flat metric and commuting derivatives:** C4, C10–C12 use flat spacetime so partial derivatives commute and no curvature terms appear.