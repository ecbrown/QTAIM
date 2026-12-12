# Review by the Wolfram AI (LLMSynthesize through Wolfram AI Access, model gpt-5.4)
Run 2026-12-12T13:38:26 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 52 s.
Inlined files and SHA-256:
```
./PROMPT.md  66646282e01b79bbe7b91101b8f8f0809fbbf3821a960d9632d6580c4485f91f
./PAGE-TEXT-source.txt  3ad2f13799233e9f74f497f3ed0458a2ca08faf2975bfcb8072c0777c51db937
```


F1. **Severity: error**  
**Text:** “`T_K(R)=\int_{r>R}-\tfrac12\psi\Delta\psi\,dV=-e^{-2R}\bigl(R^2-R-\tfrac12\bigr).`”  
For hydrogen \(1s\), with \(\psi=e^{-r}/\sqrt\pi\) and \(\Delta\psi=(1-2/r)\psi\), one gets
\[
T_K(R)=\int_R^\infty \left(-\tfrac12\psi\Delta\psi\right)4\pi r^2\,dr
= -2\int_R^\infty e^{-2r}(r^2-2r)\,dr
= e^{-2R}\Bigl(\tfrac12R^2-\tfrac12R-\tfrac14\Bigr),
\]
not the displayed value. The page’s formula is larger by a factor \(2\) in magnitude.

F2. **Severity: error**  
**Text:** “`The second is negative for R>(1+\sqrt3)/2\approx1.366 bohr.`”  
Using the correct expression
\[
T_K(R)=e^{-2R}\Bigl(\tfrac12R^2-\tfrac12R-\tfrac14\Bigr),
\]
the sign change is at \(R^2-R-\tfrac12=0\), so \(T_K(R)\) is **positive** for \(R>(1+\sqrt3)/2\), not negative. Even with the page’s own displayed formula \(T_K=-e^{-2R}(R^2-R-\tfrac12)\), the stated negativity threshold would follow; but that formula is wrong. So the sign conclusion for the physical example is reversed.

F3. **Severity: error**  
**Text:** “`Their difference is -2R^2e^{-2R}, which is -\tfrac14\oint\nabla\rho\cdot\mathbf{n}\,dS`”  
From the correct integrals,
\[
T_K-T_G = -R^2e^{-2R},
\]
not \(-2R^2e^{-2R}\). The surface term check agrees with \(-R^2e^{-2R}\), since on \(r=R\),
\[
\rho=e^{-2R}/\pi,\qquad \nabla\rho\cdot \mathbf n = 2\rho,
\]
so
\[
-\tfrac14\oint \nabla\rho\cdot\mathbf n\,dS
= -\tfrac14(2\rho)(4\pi R^2)
= -R^2e^{-2R}.
\]

F4. **Severity: overclaim**  
**Text:** “`!claim FP-05 | exact | Hydrogen 1s: the Laplacian form gives negative regional kinetic energy ... evidence: WL:wolfram/checks/lovelock_dyadic_identities.wls`”  
I cannot run the Wolfram script, but the filename “`lovelock_dyadic_identities.wls`” does not obviously match a hydrogen \(1s\) radial integration check. Since the displayed formulas in section 5.2 are incorrect, the status “exact” is not justified as presented.

F5. **Severity: gap**  
**Text:** “`Theorem 1 ... If T_\alpha(x)\ge0 at every point x of every twice-differentiable ψ, then α=0.`” and K2’s framing in section 5 as a theorem about **regional** kinetic energy.  
The proof of Theorem 1 establishes a **pointwise** statement, not a regional one. To pass from “nonnegative integral over every region” to “nonnegative at every point” one needs an additional localization argument and a continuity/measurability hypothesis on \(T_\alpha\) not stated in the theorem. As written, the theorem proves what it says, but it is stronger than K2 and the link from regional nonnegativity to the pointwise hypothesis is not supplied.

F6. **Severity: wording**  
**Text:** “`K2 asks that the kinetic energy of every region be nonnegative. Consider the family T_\alpha=G+\alpha\,\Delta\rho. ... !thm Theorem 1 (nonnegativity fixes the representative)`”  
This presentation suggests Theorem 1 directly derives from K2. In fact the theorem assumes pointwise nonnegativity “`at every point x`”, which is stronger than “every region”. The page should either state the localization step or rephrase to avoid conflating the two.

F7. **Severity: gap**  
**Text:** “`Any local, gauge-invariant, isotropic, real divergence shift of the kinetic density, of second order in the amplitude, is αΔρ in a stationary state.`”  
This argument omits hypotheses needed to exclude additional second-order gauge-invariant divergences built from spinor structure, external fields, or higher field content. The sentence “`the current j has divergence -∂_tρ, zero in a stationary state; spin curls have zero divergence`” is suggestive, but not a classification proof. As an `arg` claim it needs sharper hypotheses (“scalar amplitude only”, “one real orbital”, etc.) to match what is actually argued.

F8. **Severity: wording**  
**Text:** “`Closure under the amplitude rescaling is ∇ρ·n=0 at every boundary point, and a covariant boundary rule built from one scalar and its gradient can be nothing else.`”  
The second clause is too strong relative to section 7.1. What is shown there is that such a vector rule is parallel to \(\nabla\rho\), and when the proportionality factor is nonzero the flux condition is equivalent. At points where that factor vanishes, the rule may become vacuous. So “`can be nothing else`” overstates the proved content.

F9. **Severity: gap**  
**Text:** “`the phase channel: δψ=-i\,α(\mathbf r,t)\,\psi, a local gauge rotation of ψ alone`”  
A local change of phase of \(\psi\) **alone** is not a gauge transformation unless \(A\) is transformed too. The page later treats it correctly as producing the current channel, but this sentence is conceptually misleading: as written, it conflates a field variation used in the variational calculus with an actual gauge transformation of the full gauge-coupled system.

F10. **Severity: wording**  
**Text:** “`A local change of phase is a gauge transformation: it measures the current crossing the boundary`”  
Same issue as F9, now in axiom K3. A local phase change of matter alone is not literally a gauge transformation; it is the variation whose boundary term is the current. Since the page’s core correction in section 6.3 depends on keeping these notions straight, this wording should be fixed.

F11. **Severity: gap**  
**Text:** “`The displayed first variation follows from the integration by parts above ... Extension to N electrons: the deformation acts on one coordinate, the Hamiltonian of the other N-1 electrons and the pair interaction commute with it, and the boundary term has the same form with ρ the one-electron density`”  
This \(N\)-electron extension is plausible but not fully argued. In particular, one needs the exact integration-by-parts identity on configuration space and then the reduction to a one-electron boundary term. The page admits regularity is needed, but as written the claim’s statement is broader than the argument shown.

F12. **Severity: gap**  
**Text:** “`Conversely, if the term is zero for every smooth ε supported near a regular boundary point and a time, the fundamental lemma of the calculus of variations gives ∇ρ·n=0 there.`”  
To infer pointwise vanishing on the boundary from vanishing of the boundary integral, one needs a boundary version of the fundamental lemma on the surface patch and time interval, with explicit regularity assumptions on \(\partial\Omega\) and the integrand. FP-10 only proves the algebraic pointwise implication “\(\varepsilon d=0\) for all \(\varepsilon\) iff \(d=0\)”, not the integral lemma itself.

F13. **Severity: wording**  
**Text:** “`At a point-nucleus the density has a cusp: the flux of ∇ρ through a small sphere around the nucleus goes to zero with its radius (the punctured region), so isolated nuclei inside Ω add nothing.`”  
This is plausible for Coulomb cusps, but as written it silently assumes the Kato cusp behavior and enough regularity away from the nucleus. Since nuclei are central to the application, this should be stated as a hypothesis or cited as recalled literature, not left implicit.

F14. **Severity: gap**  
**Text:** “`In a stationary state carrying a current (a magnetic field, a ring current), ∇·j=0 but j crosses surfaces on which ∇ρ·n=0.`”  
This is physically plausible, but no actual example is given. Since this sentence is important for the correction of K3, a concrete counterexample or at least a precise “can happen” statement would strengthen it. As written, it is an unsupported generic assertion.

F15. **Severity: overclaim**  
**Text:** “`section 7 shows that the form of the boundary condition is forced`”  
Section 7 only forces the form under restricted hypotheses: one scalar and its gradient, covariance/isotropy, continuity in the angle theorem, and tame-flow assumptions. It does not exclude all possible boundary constructions. The page itself later acknowledges “`Uniqueness of the density among all scalar fields is not proved`” and “`the one open competitor is ρ_prop`”. So “`forced`” in the lede and section summaries overstates what is established.

F16. **Severity: overclaim**  
**Text:** “`the density, its gradient and the zero-flux boundary follow, with full mathematics`”  
Not all key steps are proved “with full mathematics”: FP-07, FP-09, FP-17, FP-21, FP-27, FP-29, FP-31 are argued or recalled; section 10.6 is explicitly open on the geometric-algebra side. This prose overstates the proved status.

F17. **Severity: wording**  
**Text:** “`A conserved current cannot partition space. A basin of a divergence-free tame flow has zero volume, so the basins of such a flow do not partition space.`”  
This should be phrased more carefully. What is ruled out is partition into **attracting basins of positive volume** for a divergence-free flow. Divergence-free flows certainly admit invariant-set decompositions and foliations. The current wording is broader than the likely intended theorem.

F18. **Severity: gap**  
**Text:** “`A trajectory of the gradient flow that starts on ∂Ω therefore stays on ∂Ω (uniqueness for ordinary differential equations), and a trajectory that starts inside cannot reach ∂Ω in finite time: Ω is invariant under the flow. {pt}`”  
This standard ODE argument needs regularity of \(\nabla\rho\) at least locally Lipschitz near the boundary, and one must address what happens at critical points on the boundary. Since this is a key step toward identifying closed regions with basins, the missing hypotheses matter.

F19. **Severity: error**  
**Text:** “`the degree is -sgn I_3(H)`” and the table entries  
\[
(3,-3)\mapsto +1,\quad (3,-1)\mapsto -1,\quad (3,+1)\mapsto +1,\quad (3,+3)\mapsto -1.
\]
For the vector field \(-\nabla\rho\), the degree at a nondegenerate critical point is \(\operatorname{sgn}\det D(-\nabla\rho)=\operatorname{sgn}\det(-H)= -\operatorname{sgn}\det H\) in dimension 3, so this formula is correct. However, the label “`attractor (nucleus or non-nuclear)`” for the \(---\) Hessian type refers to a **maximum of \(\rho\)**, hence an attractor of the ascent flow \(+\nabla\rho\), not of \(-\nabla\rho\). The table mixes conventions: the stated degree uses \(-\nabla\rho/\lvert\nabla\rho\rvert\), while the prose elsewhere speaks of gradient lines that “`ascend to the centres`”. The sign convention should be unified.

F20. **Severity: wording**  
**Text:** “`Gradient lines ascend to the centres`” and “`with the degree of -∇ρ/|∇ρ|`”  
These are inconsistent flow conventions. The page should say explicitly whether “basin”, “attractor”, and degree are taken for \(+\nabla\rho\) or \(-\nabla\rho\), and then translate consistently.

F21. **Severity: gap**  
**Text:** “`The pointwise virial trace is -\tfrac12\,\mathrm{tr}\,\boldsymbol\sigma_\alpha=G+(\tfrac12-\alpha)\,\nabla\cdot\mathbf{F}`”  
I cannot check the cited Wolfram computation, but no derivation is given on the page, and this is the key identity behind the “virial pin”. Since FP-21 is only `arg`, that is acceptable, but the surrounding prose presents the pinning as settled. It should be made clearer that the trace formula itself is not machine-checked here from the displayed family.

F22. **Severity: wording**  
**Text:** “`The one free number α is fixed in either of two ways, and they agree.`”  
Given FP-21 is `arg` and explicitly says “`Why the two criteria agree is not explained`”, this prose should be softened. “Fixed” and “they agree” sound stronger than the evidential status.

F23. **Severity: gap**  
**Text:** “`The first-order Dirac action has an empty amplitude channel ... The only condition the first-order action can impose is J·n=0 from the phase channel.`”  
This is true for the specific local rescaling variation \(\delta\psi=(\varepsilon-\frac{i}{\hbar}\alpha)\psi\), but “the only condition the first-order action can impose” is too broad: with more general boundary variations on spinors one gets other boundary conditions (e.g. MIT-bag-type conditions). The page means “within the chosen amplitude/phase class”, and should say so.

F24. **Severity: wording**  
**Text:** “`The only condition the first-order action can impose is J·n=0 from the phase channel.`”  
See F23. This is an over-broad statement unless restricted to the deformation class of K3.

F25. **Severity: wording**  
**Text:** “`Reverse Cauchy–Schwarz for future timelike vectors: u·v≥1`”  
This is correct for unit future timelike vectors in signature \((+,-,-,-)\), but the hypotheses “unit” and “same time orientation” are essential and should be stated right there, since the argument is later used to compare \(\rho_u\) and \(\rho_{\mathrm{prop}}\).

F26. **Severity: gap**  
**Text:** “`ρ_u=γρ_prop, γ=u·v≥1, γ=1 iff u=v.`”  
This follows once \(J=\rho_{\mathrm{prop}}cv\) with \(v\cdot v=1\) future timelike and \(u\) is also unit future timelike. The page should explicitly note the null case \(J\cdot J=0\): then \(\rho_{\mathrm{prop}}=0\) and \(v\) is not defined by normalization. The statement as written silently excludes that case.

F27. **Severity: wording**  
**Text:** “`The frame-free positive density ρ_prop is not excluded; it is the open competitor FP-25.`”  
This is fair, but it weakens the stronger earlier prose that the page “derives the density”. The answer in section 2 should better match the later open status of \(\rho_{\mathrm{prop}}\).

F28. **Severity: error**  
**Text:** “`J=\psi\gamma_0\tilde\psi,\qquad \psi\tilde\psi=\rho\,e^{i\beta},\qquad J\cdot J=\rho^2`” and the derivation  
The displayed geometric-algebra derivation of \(J^2=\rho^2\) is standard in Hestenes conventions and appears algebraically consistent **provided** \(i\) is the spacetime pseudoscalar, commuting with even multivectors and anticommuting with vectors, so \(\gamma_0 e^{i\beta}\gamma_0=e^{-i\beta}\). However, the page identifies this \(\rho\) with “`ρ=ρ_prop`” while earlier \(\rho_{\mathrm{prop}}=\frac1c\sqrt{J\cdot J}\). Since in the same section one writes \(J^\mu=c\,\bar\psi\gamma^\mu\psi\), the vector \(J\) carries a factor of \(c\), so \(J\cdot J=c^2\rho_{\mathrm{prop}}^2\), not \(\rho_{\mathrm{prop}}^2\). There is a normalization inconsistency between the matrix and GA conventions.

F29. **Severity: wording**  
**Text:** “`Here ρ=ρ_prop`”  
Because of the \(c\)-normalization issue in F28, this identification is at least ambiguous and likely wrong as written. The page should specify whether the GA current is \(J\) or \(J/c\).

F30. **Severity: overclaim**  
**Text:** “`The page proves that, given them, the density, its gradient and the zero-flux boundary follow`”  
Given FP-25 and the discussion of \(\rho_{\mathrm{prop}}\), the page does not prove uniqueness of **the density** among all scalar selectors in spacetime. It proves a conditional derivation on a named slice and leaves a frame-free competitor open.

F31. **Severity: gap**  
**Text:** “`Matter and electromagnetic fields obey the stationary action of L_chem ... nuclei as stated. In space, on a named slice at rest, the same statement for the Pauli–Schrödinger reduction`”  
K1 is not fully well posed as an axiom in this page alone: “`nuclei as stated`” points to unstated details, and the class of admissible fields/regularity is not specified. Since later proofs need differentiability, cusp behavior, and on-shell integration by parts, these hidden assumptions should be stated with K1–K3 or in section 3.

F32. **Severity: gap**  
**Text:** “`A subsystem is a region Ω of a named slice. Its action and its observables are the regional integrals of local densities of the slice.`”  
K2 assumes enough locality for all observables of interest, but for many-electron systems some standard quantities are not one-point local densities on physical space. Since the page later restricts itself mainly to one-body densities, K2 should say that explicitly.

F33. **Severity: gap**  
**Text:** “`Ω is an atom when it is closed, open, and its closure contains exactly one attractor of the positive density ρ=ψ†ψ.`”  
This definition hides substantial assumptions: smoothness/tameness of \(\rho\), isolated nondegenerate attractors, exclusion of plateaus, behavior at nuclei, and what “open” means precisely in the time-dependent or spacetime setting. The later basin results use tame/Morse-type hypotheses not stated in K3.

F34. **Severity: wording**  
**Text:** “`A local phase is a gauge transformation ... a constant phase leaves the net flux, which vanishes for a stationary state.`”  
A constant phase does not “leave the net flux”; rather, the associated boundary term is proportional to the net current flux, which vanishes by continuity in a stationary state. The wording is sloppy at a key definitional point.

F35. **Severity: overclaim**  
**Text:** “`draws the consequences`”, “`the atoms partition space`”, “`their critical points obey n-b+r-c=1`”  
These conclusions require extra hypotheses: tame flow, attracting peaks, inward-pointing condition at infinity, nondegenerate critical points, and treatment of nuclei as punctures. The page often states these later, but the early summary presents them too unconditionally.

F36. **Severity: status/evidence gap**  
**Text:** “`!claim FP-04 | lean | Local Ehrenfest force and virial laws, and their regional forms ... evidence: Lean:local_ehrenfest ... Lean:local_virial ... Lean:box_ehrenfest ...`”  
The statement includes “`and integrate over a box (and, with cusps, a point-nucleus box) to the regional laws.`” The evidence listed includes a box theorem but nothing in the citation obviously mentions the point-nucleus cusp case. I cannot inspect the Lean files, so the status “lean” for the cusp extension is not obviously justified by the named evidence.

F37. **Severity: status/evidence gap**  
**Text:** “`!claim FP-10 | lean | The amplitude-channel boundary term vanishes for every local scaling exactly when the normal derivative of the density is zero ... This is the pointwise step of the fundamental lemma; the integration step is the standard lemma.`”  
The claim as worded sounds like the full variational equivalence, but the evidence names only the pointwise algebraic theorem. The integral/fundamental-lemma step is not supported by the cited Lean theorem.

F38. **Severity: status/evidence gap**  
**Text:** “`!claim FP-15 | lean | A conserved current cannot partition space`”  
The wording is broad, while the evidence names theorems about “`volume_basin_eq_zero`” and “`not_partition_of_stationary_current`”. These likely concern a specific notion of basin for a tame stationary current, not every conceivable partition associated with a conserved current. The claim text should match the narrower theorem names.

F39. **Severity: status/evidence gap**  
**Text:** “`!claim FP-18 | lean | A region no solution crosses, with one peak in its closure, is the basin of that peak ... The basin itself meets the hypotheses when the peaks are attracting, so they are not vacuous.`”  
The evidence theorem names suggest almost-everywhere uniqueness and a specific “atom determined” statement, but the claim text bundles several substantive assertions, including nonvacuity. Without seeing the Lean theorem statements, the status “lean” for the full wording is not obvious.

F40. **Severity: status/evidence gap**  
**Text:** “`!claim FP-20 | exact | The Beltrami identity, in three Euclidean and four Lorentzian dimensions ... evidence: WL:wolfram/checks/lovelock_dyadic_identities.wls`”  
I cannot run the script. The claim includes both Euclidean and Lorentzian signatures and a general-\(d\) remark. The single script filename suggests it may check identities, but from the page alone the exact scope is not verifiable. This is acceptable only if the repository record is meant to be consulted; on this page alone the “exact” status is not independently clear.

F41. **Severity: status/evidence gap**  
**Text:** “`!claim FP-24 | exact | The closed form of the surface curvature at a bond critical point ... evidence: WL:wolfram/checks/lovelock_dyadic_identities.wls`”  
Again, I cannot run the symbolic check. Since the claim concerns a nontrivial matrix identity unrelated in name to Lovelock/Beltrami identities, the evidence does not obviously prove the statement as worded from the page alone.

F42. **Severity: status/evidence gap**  
**Text:** “`!claim FP-26 | lean | In the first-order Dirac action the amplitude channel leaves no boundary term ... (The ε cancellation in the full spinor expression is the displayed line; the Lean theorem is its algebraic core.)`”  
The claim text is about the full first-order Dirac boundary term; the evidence is explicitly only “`its algebraic core`”. So the `lean` status overstates what Lean proves relative to the full claim wording.

F43. **Severity: overclaim**  
**Text:** “`the form of the boundary condition is forced`” and “`the only odd-parity vector from the 1-jet is ∇ρ`”  
This is true only within a narrow one-scalar, one-gradient, isotropic, local setup. The page should consistently say “forced within this class” to avoid claiming a universal uniqueness theorem it does not have.

F44. **Severity: skeptical-objection gap**  
**Text:** central claim as summarized in the lede and section 2.  
A skeptical expert’s strongest objection is: **the derivation is slice-dependent and does not exclude the positive Lorentz-invariant competitor \(\rho_{\mathrm{prop}}\)**. The page acknowledges this in section 9 and 10, but the early summary still reads as though the selector has been uniquely derived. This objection is only partly answered.

F45. **Severity: skeptical-objection gap**  
**Text:** K2/K3 central use.  
A second strong objection is: **K2 and K3 are tailored to recover the desired answer**—positivity of every regional kinetic energy selects \(G\), and the chosen deformation class in K3 selects \(\nabla\rho\cdot n=0\). The page does answer this partly by making the axioms explicit and recording earlier overreach, but it does not fully justify why these are the uniquely natural axioms rather than post hoc choices.

F46. **Severity: skeptical-objection gap**  
**Text:** sections 6–7 and 10.  
A third strong objection is: **the phase channel and current-carrying states show the original closure idea fails, and the corrected axiom may no longer support all later claims**. The page does answer the immediate objection correctly—pointwise phase closure is too strong—but some rhetoric still suggests a stronger “closed under their own deformations” story than is actually retained after the correction.

## Verdict

Not yet publishable as an in-review reference page in its present form. The most serious problem is the **hydrogen regional-energy example in section 5.2**, where the displayed \(T_K\), its sign conclusion, and the difference \(T_K-T_G\) are wrong. Second, the page repeatedly **overstates conditional or partial results as “forced”, “the only”, or fully derived**, despite several key steps being only argued and despite the open \(\rho_{\mathrm{prop}}\) competitor. Third, the axioms and main theorems need **clearer hypotheses and tighter status/evidence matching**, especially for localization from regional to pointwise nonnegativity, the boundary fundamental-lemma step, cusp/nuclear regularity, and the exact scope of the Lean-backed claims. If those three issues are fixed, the page could become a valuable in-review reference.