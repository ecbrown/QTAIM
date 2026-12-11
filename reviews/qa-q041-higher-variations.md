# Independent review: qa-q041-higher-variations

- **Page:** site/articles/qa-q041-higher-variations.html (slug: qa-q041-higher-variations)
- **Reviewed HTML SHA-256:** 1ac4690a7a628859826012f6ec5d06f714ff85ed938e0def2419281c1135cd4e
- **Verdict:** **passed**, within the explicitly stated fixed-region, real-amplitude scope and the two toy variational examples.
- **Reviewer scope:** independent algebraic re-derivation of the displayed identity and path derivatives, independent derivation of the specified two-orbital determinant energy, exact stationary-phase derivative check, and markup/link checks. The existing Dirac action-ordering premises were checked against the reviewed record reviews/research-dirac-surfaces.md and its held-surface derivation; this review does not reopen that study's unrelated calculations.

## Claim checks

1. **Fixed-region identity.** For the stated component-gradient ordering, a stationary Dirac eigenstate in a static scalar potential, and real w, the local product rule is
   \[
   a_g[w\psi]=c^2\Gamma_e|\nabla w|^2+c^2w\nabla w\cdot\nabla\Gamma_e+\frac{c^2}{2}w^2\nabla^2\Gamma_e.
   \]
   Integrating the last term by parts cancels the cross term and leaves
   \[
   \mathcal A_g[w\psi;\Omega]=c^2\int_\Omega\Gamma_e|\nabla w|^2\,dV+
   \frac{c^2}{2}\oint_{\partial\Omega}w^2\partial_n\Gamma_e\,dS.
   \]
   This matches the fixed-region component-gradient result in the reviewed Dirac study. The page correctly defines the density as \(\Gamma_e=J_e^0=\psi^\dagger\psi\ge0\), and limits the claim to this action ordering and variation.

2. **Straight and curved amplitude paths.** On the fixed region, \(w=1+\epsilon f\) gives first derivative \(c^2\oint f\,\partial_n\Gamma_e\,dS\); arbitrary smooth real boundary traces imply pointwise zero flux at a regular boundary. On that surface the exact difference is \(c^2\epsilon^2\int\Gamma_e|\nabla f|^2dV\), so the second derivative is twice that coefficient and all straight-path derivatives of order at least three vanish. The page correctly says the quadratic form is semidefinite. For \(w=1+\epsilon f+\epsilon^2g/2\), expansion gives the cubic coefficient \(c^2\int\Gamma_e\nabla f\cdot\nabla g\,dV\), the quartic coefficient \(c^2\int\Gamma_e|\nabla g|^2dV/4\), and third path derivative six times the cubic coefficient. This is path curvature through the Hessian, not a nonzero third functional derivative. The moving-surface discussion does not infer shape derivatives from the fixed-region identity.

3. **Cubic fold example.** For \(V=Fq\), \(F\ne0\), the stated phase has \(\partial_p\Phi=q-q_t+p^2/(2mF)\), \(\partial_p^2\Phi=p/(mF)\), and \(\partial_p^3\Phi=1/(mF)\). At \(q=q_t=E/F\), \(p=0\) is the degenerate stationary point with nonzero cubic derivative. The cubic Fourier phase reduces by rescaling to the Airy integral, as stated.

4. **Quartic H2 example.** I independently expanded the determinant with \(\phi_\alpha=g\cos\theta+u\sin\theta\) and \(\phi_\beta=g\cos\theta-u\sin\theta\), using normalized orthogonal gerade/ungerade canonical RHF orbitals. For opposite spins the energy is the sum of the two one-body expectations plus \((\phi_\alpha^2|\phi_\beta^2)\); parity removes the odd mixed Coulomb terms. With \(x=\sin^2\theta\), the linear coefficient is
   \[
   2[(h_{uu}-h_{gg})+J_{gu}-J_{gg}-2K_{gu}]
   =2[(\epsilon_u-\epsilon_g)-J_{gu}-K_{gu}]=2\Delta,
   \]
   using the closed-shell RHF Fock eigenvalues \(\epsilon_g=h_{gg}+J_{gg}\) and \(\epsilon_u=h_{uu}+2J_{gu}-K_{gu}\). The quadratic coefficient is \(J_{gg}+J_{uu}-2J_{gu}+4K_{gu}=(g^2-u^2|g^2-u^2)+4K_{gu}=D\). The Coulomb bilinear is nonnegative; its two contributions cannot both vanish for normalized orthogonal g and u, so D is strictly positive. Thus the stated polynomial is exact in this determinant family. At \(\Delta=0\), \(E-E_{\rm RHF}=D\sin^4\theta=D\theta^4+O(\theta^6)\); the energy is even under \(\theta\mapsto-\theta\). The page explicitly limits this result to the ansatz, rather than the exact molecular ground state.

## Markup and scope checks

- The article fragment parses as XML when wrapped in the build's article-source root.
- Zero exclamation marks, raw backticks, and mathvariant="bold"; no SVG blocks are present.
- Its local links resolve to research-dirac-surfaces and research-second-variation; both entries are currently marked passed in site.json.
- The page distinguishes the fixed-surface identity from moving-surface variations and from the fold and molecular examples. It makes no general higher-order Dirac response claim.

This verdict is for the recorded page hash and these scoped claims. It is not a fresh review of the linked studies, a general theorem for complex/spinor variations, a moving-boundary calculation, or a claim about the exact H2 ground state.
