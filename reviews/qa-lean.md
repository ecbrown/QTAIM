# Independent Review: `qa-lean` ("Can Everything Here Be Proven with Lean?"), Round 2

**Verdict: changes required** (2026-12-04, re-review). R1 to R6 of round 1 are all applied. The page is now out of date
against `lean/`, and part 4 presents 14 supporting statements in a way `lean/STANDARD.md` 1.1, rule 2, does not
allow. Not to be marked `passed`.

| File | sha256 reviewed |
|---|---|
| `site/articles/qa-lean.html` | `4780de121d45c77d7cc85494de236b2110cc980ebde29e2eb03f4a2a278a277f` |
| `build/handoff/qa-lean/page.tpl` | `93f74fd55db344cb82b8547a8bd8d0348b0f485bb1238bec9649de0bc1e3c9f2` |
| `build/handoff/qa-lean/page.py` | `ef0c96fae375215ebb4c79e4311c7f4a14ee929b26889e3959ad7fc5c8a38c9f` |
| `build/handoff/entries/qa-lean.json` | `47b4b85554c25fd07027bd6d4290b74100e265492bbb164039dd5105bc37e058` |
| `lean/approvals.json` | `30ff5d4158c55f39fed7cbf273bcfaf4bcb8036c8fa2526920c2f74d45c16132` |
| `lean/ledger.json` | `56938d11e4062c518486fbdde298b0d34e102cb9fa98a47067626cf95851b538` |
| `lean/axioms.txt` | `630a1432185660813372c921f4b75c91f9107241cb69d3fc40e4f859df1f1117` |

## 1. Findings

| No. | Page says | Current state (ledger, `HEADLINES.md`, sources) |
|---|---|---|
| F1 | part 1: "none has been approved yet" | False. `Open.dirac_charge_balance_box` is approved; its ledger hash `3d3fc49e...924f` equals the key in `approvals.json`; toolchain and Mathlib revision match. |
| F2 | part 7 table: five of the 14 shown statements are "headline" | False. All 14 are now supporting (`headline: null`). The generator, run today to scratch, prints "supporting" for all 14. |
| F3 | part 7: "all 173 theorems" | The ledger and `axioms.txt` now have 1962. |
| F4 | part 5: further statements "on regions, selectors of atoms, the squared Dirac equation and dyadics ... are likewise proposed" | One headline is approved; the project now has 126 modules and many more groups. |
| F5 | 4.2: the chain-rule step "is not part of these files" | False for the project: `CoreHessianChange.lean` (`hessianMatrix_comp_of_critical`, `criticalType_comp`). |
| F6 | parts 1, 3, 4: "Lean accepts a proof/each proof" of statements that are not approved, with their code in part 4 | Under the standard "proved" means a statement checked by Lean; only approved headlines may be cited on the site as proved, and supporting statements never on their own. "Under review" labels do not change that all 14 shown are supporting. |
| F7 | entry `card` and the page's `description`: "statements checked by Lean and proposed for approval" | Same as F2 and F6. |

Checked and still right: the only change a fresh run of `page.py` makes to the page is F2 and F3, so every Lean block is
still verbatim from the sources; the ledger marks exactly one declaration `citable`; the Mathlib revision is unchanged,
so the Mathlib searches of part 6 were not repeated; part 3's rows on C code, physics and definitions remain true.

## 2. Required: restrict the page to the approved statement

This is the change that satisfies the standard. The alternative in section 4 needs the maintainer's explicit exception
to rule 2; no agent can grant it. Each "Old" string occurs exactly once in the named file. With all applied (to scratch
copies) the generator runs, the page parses under `xml.etree.ElementTree`, has no `!` or backtick, and renders at 1000
and 500 px with no horizontal overflow of the page (the three code blocks scroll at 500 px). The small example of L3
was compiled against the pinned Mathlib. The code of the new part 4 is cut from `lean/QtaimProofs/OpenRegion.lean` by
the generator.

Entry card, `build/handoff/entries/qa-lean.json`. Replace the value of `card` by:

```
What a proof assistant checks, which kinds of claim about atoms in molecules it can reach, one approved statement on the particle number of a Dirac field in a box, and what it leaves open.
```

### L1 (`build/handoff/qa-lean/page.tpl`)

Old:

````
content="What a proof assistant checks, which kinds of claim about atoms in molecules it can reach, a few statements about QTAIM that Lean accepts and that are proposed for approval, and what they leave open."
````

New:

````
content="What a proof assistant checks, which kinds of claim about atoms in molecules it can reach, one approved statement on the particle number of a Dirac field in a box, and what it leaves open."
````

### L2 (`build/handoff/qa-lean/page.tpl`)

Old:

````
Part 4 shows a few statements of the quantum theory of atoms in molecules (QTAIM) for which Lean accepts a proof. They are under review: under the proof standard of the project, a statement is presented here as proved only after its words, its Lean form and its definitions have been approved, and none has been approved yet. No knowledge of Lean is assumed.
````

New:

````
Under the proof standard of the project, a statement is presented here as proved only after its words, its Lean form and its definitions have been approved. One statement used in the quantum theory of atoms in molecules (QTAIM) has been approved so far: a balance of the particle number of a Dirac field in a rectangular box. Part 4 shows it. No knowledge of Lean is assumed.
````

### L3 (`build/handoff/qa-lean/page.tpl`)

Old:

````
<p>A theorem reads as: its name, then the objects it speaks about and the hypotheses it assumes, each in brackets, then a colon, the conclusion, and after the sign := the proof. Here is a complete one. The symbol Δ is the Laplacian, ∇ the gradient, ‖·‖ the length of a vector, ℝ the real numbers, E a finite-dimensional real vector space with a scalar product, and ContDiffAt ℝ 2 ψ x says that ψ is twice continuously differentiable near the point x. The notation (x : E) says that x is of type E, and E → ℝ is the type of real functions on E. A function is applied by writing its argument after it, so ψ x is the value of ψ at x; this binds more tightly than the arithmetic signs, so ψ x ^ 2 is the square of that value. The expression fun y =&gt; ψ y ^ 2 is the function that sends y to the square of ψ y.</p>
  @@toy@@
  <p>The two lines after := by are the proof: rewrite the Laplacian of the square with an earlier theorem, then let the algebra tactic ring finish. If a step were wrong, the file would fail to compile.</p>
````

New:

````
<p>A theorem reads as: its name, then the objects it speaks about and the hypotheses it assumes, each in brackets, then a colon, the conclusion, and after the sign := the proof. Here is a small one, written for this explanation; it is not one of the project’s statements. The symbol ℝ means the real numbers, and the notation (x y : ℝ) says that x and y are two of them.</p>
  <pre class="lean"><code>theorem sum_of_squares_nonneg (x y : ℝ) : 0 ≤ x ^ 2 + y ^ 2 := by
  have hx : 0 ≤ x ^ 2 := sq_nonneg x
  exact add_nonneg hx (sq_nonneg y)</code></pre>
  <p>The two lines after := by are the proof: record that the square of x is not negative, by an earlier theorem, then add the same fact for y. A function is applied by writing its argument after it, so sq_nonneg x is the earlier theorem applied to x. If a step were wrong, the file would fail to compile.</p>
````

### L4 (`build/handoff/qa-lean/page.tpl`)

Old:

````
<tr><td>Pure mathematics</td><td>@@m_kg@@ is a multiple of the Laplacian of @@m_rho@@. The numbers of positive and negative eigenvalues of a symmetric matrix survive a linear change of coordinates. Take a smooth density in three dimensions with finitely many critical points, all nondegenerate, whose gradient points inward everywhere on every sufficiently large sphere, and let <math><mi>n</mi></math>, <math><mi>b</mi></math>, <math><mi>r</mi></math> and <math><mi>c</mi></math> count its maxima, its saddles with two negative curvatures, its saddles with one negative curvature and its minima. Then @@m_ph@@.</td><td>Yes in principle.</td><td>A proof, and the supporting theory in a library. For the first two Lean accepts a proof, shown below and not yet approved; for the third the supporting theorem was not found in Mathlib (part 6).</td></tr>
      <tr><td>Deduction from postulates</td><td>The first-order Dirac Lagrangian density vanishes where the Dirac equation holds. A subsystem virial theorem follows from the Schrödinger equation and a boundary condition.</td><td>Yes, as an implication.</td><td>The postulates enter as hypotheses. The proof says nothing about whether they hold. For the first example Lean accepts a proof, shown below and not yet approved; the second has none here.</td></tr>
      <tr><td>Computed number</td><td>The electron population of one atom in one molecule at one level of theory.</td><td>Not by the proofs here.</td><td>Output of floating-point arithmetic is not a theorem. A proof would need rigorous error bounds for the quadrature and the surfaces, checked in Lean. Without that, the evidence is convergence tests and comparison with independent programs.</td></tr>
      <tr><td>Correctness of C code</td><td>A routine of the C library returns the critical points of the density it is given.</td><td>Not by these proofs.</td><td>A proof about real numbers is not a proof about a C program. One would need a formal meaning for the C used, floating-point behaviour included, and a proof that the code meets a specification. Nothing of this kind has been done here; the code is tested.</td></tr>
````

New:

````
<tr><td>Pure mathematics</td><td>@@m_kg@@ is a multiple of the Laplacian of @@m_rho@@. The numbers of positive and negative eigenvalues of a symmetric matrix survive a linear change of coordinates. Take a smooth density in three dimensions with finitely many critical points, all nondegenerate, whose gradient points inward everywhere on every sufficiently large sphere, and let <math><mi>n</mi></math>, <math><mi>b</mi></math>, <math><mi>r</mi></math> and <math><mi>c</mi></math> count its maxima, its saddles with two negative curvatures, its saddles with one negative curvature and its minima. Then @@m_ph@@.</td><td>Yes in principle.</td><td>A proof, and the supporting theory in a library. None of the three is presented here as proved. For the third the supporting theorem was not found in Mathlib (part 6).</td></tr>
      <tr><td>Deduction from postulates</td><td>The particle number of a Dirac field in a box changes by the flux through its faces. A subsystem virial theorem follows from the Schrödinger equation and a boundary condition.</td><td>Yes, as an implication.</td><td>The postulates enter as hypotheses. The proof says nothing about whether they hold. The first example is the approved statement of part 4; the second is not presented here as proved.</td></tr>
      <tr><td>Computed number</td><td>The electron population of one atom in one molecule at one level of theory.</td><td>Not by the statement shown here.</td><td>Output of floating-point arithmetic is not a theorem. A proof would need rigorous error bounds for the quadrature and the surfaces, checked in Lean. Without that, the evidence is convergence tests and comparison with independent programs.</td></tr>
      <tr><td>Correctness of C code</td><td>A routine of the C library returns the critical points of the density it is given.</td><td>Not by a proof about real numbers.</td><td>A proof about real numbers is not a proof about a C program. One would need a formal meaning for the C used, floating-point behaviour included, and a proof that the code meets a specification. Nothing of this kind has been done here; the code is tested.</td></tr>
````

### L5 (`build/handoff/qa-lean/page.tpl`)

Old:

````
<section class="prose-sec">
  <h2>4. Statements Under Review</h2>
  <p>The files are in the directory <code>lean/</code> of the repository, separate from the library. The statements below are copied from the compiled files by the script that writes this page. Proofs are omitted; they are in the files. Lean accepts each proof; whether the words and definitions say what is meant is what the review and approval are for. The state of each is listed in part 7. Only some are headline statements, the ones that can be approved and then cited on the site. The others are supporting statements: they can pass review, but are not approved or cited on their own.</p>
  <p>Some further notation recurs in the code. A line beginning variable declares objects once for the statements that follow it. In it, Type* means any collection; the entries in square brackets list the structure assumed of it (NormedAddCommGroup and InnerProductSpace ℝ E make E a real vector space with a scalar product, FiniteDimensional gives it finite dimension, Fintype says that a set of labels is finite, and DecidableEq, a technical condition, that two labels can be told apart). Curly brackets around a declaration mark objects that Lean infers from the others. The word def begins a definition, and noncomputable says that no executable program is asked of it. Several arguments follow a function in turn: n i is the occupation with label i, and ψ i x the value of orbital i at the point x. The sign ∑ i is a sum over all labels i, ∀ means for every, ∈ means belonging to, ℕ is the natural numbers, and {i | 0 &lt; hH.eigenvalues i} is the set of labels i whose eigenvalue is positive; hH.eigenvalues names the eigenvalues of the matrix that the hypothesis hH declares symmetric. Between two corners, a ≤ b holds coordinate by coordinate. In ((q * A μ : ℝ) : ℂ) the real number q times A μ is regarded as a complex number.</p>

  <h3>4.1 The Two Kinetic Energy Densities Differ by a Laplacian</h3>
  <p>For real orbitals with occupations, in atomic units and without a vector potential:</p>
  @@eq_density@@
  @@eq_kg@@
  @@a_defs@@
  @@a_thm@@
  <p>Plain reading: take any finite list of real functions on a finite-dimensional space with a scalar product, with any real occupations. At every point where all of them are twice continuously differentiable, @@m_kg@@ equals minus one quarter of the Laplacian of the density. No wave equation is assumed: the identity is calculus. It does not cover complex orbitals or a magnetic field.</p>

  <h3>4.2 Rank and Signature of a Critical Point</h3>
  <p>At a critical point of the density the matrix of second derivatives @@m_H@@, the Hessian, is classified by @@m_type@@: the number of nonzero eigenvalues and the number of positive ones minus the number of negative ones (see <a href="../bg-critical-points/">critical points</a>). Mathlib contains Sylvester’s law of inertia, both the existence of a diagonal form and the uniqueness of the numbers of positive and negative entries. The work added here connects that law to the eigenvalues of a matrix.</p>
  @@eq_rank@@
  <p>In the code, Matrix m m ℝ is a square real matrix, IsHermitian means symmetric for a real matrix, Pᵀ is the transpose, IsUnit P.det says that the determinant is not zero, eigenvalues lists the eigenvalues, ncard counts the elements of a set, toQuadraticForm' is the function that sends a vector x to x·Hx, sigPos and sigNeg are Mathlib’s two indices (the largest dimensions of subspaces on which that function is positive, or negative), and ∧ means and.</p>
  @@b_defs@@
  @@b_thm@@
  <p>Plain reading: for a real symmetric matrix of any finite size, the two indices that Mathlib attaches to its quadratic form are the numbers of positive and negative eigenvalues; the rank is their sum; and replacing the matrix by P<sup>T</sup>HP with P invertible changes none of them. This is why the type of a critical point does not depend on the axes chosen. That a change of coordinates acts on the Hessian at a critical point in exactly this way is the chain rule, which is not part of these files. The statement is about exact real numbers: deciding in floating-point arithmetic whether a small eigenvalue is zero is a separate matter.</p>

  <h3>4.3 Zero Flux on the Faces of a Box</h3>
  @@eq_box@@
  <p>Mathlib has the divergence theorem on rectangular boxes. Applied to the gradient of a function it gives the following.</p>
  <p>In the code, Fin (n + 1) → ℝ is a point with n + 1 real coordinates, Icc a b the box between the corners a and b, fderiv the derivative, Pi.single i 1 the unit vector along coordinate i, ∫ x in Icc a b the integral over the box, and ContDiff ℝ 2 f says that f is twice continuously differentiable. A face is itself a box with one coordinate fewer: a ∘ i.succAbove deletes coordinate i from the corner a, and i.insertNth (b i) y puts the value of b back in that place to give a point of the face. WithLp.toLp 2 and ofLp pass between a list of coordinates and the same point of Euclidean space, and Prop marks a statement.</p>
  @@c_defs@@
  @@c_thm@@
  <p>Plain reading: for a twice continuously differentiable function, the integral of its Laplacian over a box equals the total flux of its gradient through the faces; if the normal derivative vanishes on every face, the integral is zero. The third statement checks that the Laplacian written with coordinates is Mathlib’s Laplacian, and the fourth combines this with 4.1: under zero flux on the faces, the integral of @@m_kg@@ over the box vanishes, so the integrals of K and G over the box agree. A file also contains a check that the flux hypothesis can be met by a function that is not constant, the cosine between 0 and π.</p>
  <div class="callout warm"><b>A box is not an atomic basin</b><p>The faces of a box are flat and chosen in advance. The boundary of an atom in QTAIM is determined by the density itself, is in general curved, and in an isolated molecule generally reaches to infinity. Nothing here constructs such a region or integrates over it. The hypothesis of continuous second derivatives everywhere also excludes the cusp of an exact density at a point nucleus.</p></div>

  <h3>4.4 The First-Order Dirac Lagrangian Vanishes on Solutions</h3>
  <p>Here ħ = c = 1, the charge is q and the mass m. With @@m_bar@@:</p>
  @@eq_dirac@@
  <p>In the code, ℂ is the complex numbers and I the imaginary unit; d labels spacetime directions and s spinor components; dψ μ stands for the value of the derivative of ψ in direction μ, and φ, dφ for a row spinor and its derivatives. The sign *ᵥ is a matrix times a column, ᵥ* a row times a matrix, ⬝ᵥ the sum of products of components without complex conjugation, • multiplication by a number, star complex conjugation and ᴴ the conjugate transpose.</p>
  @@d_defs@@
  @@d_thm@@
  <p>Plain reading: at one point, regard the spinor, its derivatives and the potential as given numbers. The Lagrangian density equals half the sum of the left sides of the two field equations, each contracted with the other spinor, so it is zero when both hold. If the matrices satisfy @@m_cond@@ and the potential, charge and mass are real, the adjoint equation follows from the equation for ψ, and the equation for ψ alone is enough. A file also checks that the condition on the matrices is met by an example in one time and one space dimension. The result is algebra: it assumes no particular representation, and it does not say that solutions exist. It also does not decide how an atom should be bounded in a relativistic theory. By contrast, the nonrelativistic combination in 4.1 is a Laplacian, which need not vanish at a point.</p>
</section>
````

New:

````
<section class="prose-sec">
  <h2>4. The Approved Statement</h2>
  <p>The files are in the directory <code>lean/</code> of the repository, separate from the library. The code below is copied from a source file by the script that writes this page; the proof is omitted. The statement was approved on 4 December 2026. Its approved words are: for a once continuously differentiable Dirac field obeying the equation in a box at time t, the integral of ψ<sup>†</sup>ψ over the box changes at minus the outward flux of c ψ<sup>†</sup>αψ.</p>

  <h3>4.1 The Balance in a Box</h3>
  <p>The field ψ has finitely many complex components and depends on the time t and on a point x of a space of any finite dimension, here written with n + 1 coordinates. The matrices α<sub>k</sub> and β are constant, φ and A<sub>k</sub> are real potentials, c is a real number, and the equation is that of a particle of charge −1 in atomic units:</p>
  @@eq_dirac@@
  @@eq_box@@
  <p>Here B is a rectangular box at rest and <b>n</b> the outward unit normal on its faces.</p>

  <h3>4.2 The Statement in Lean</h3>
  <p>A line beginning variable declares objects once for the statements that follow it; the files declare these in this order. Type* means any collection, Fintype says that a set of labels is finite, and DecidableEq, a technical condition, that two labels can be told apart. Curly brackets around a declaration mark objects that Lean infers from the others. ℕ is the natural numbers, ℝ the real and ℂ the complex numbers, and I the imaginary unit. Fin (n + 1) → ℝ is a point of space and ℝ × (Fin (n + 1) → ℝ) a pair of a time and a point. NormedAddCommGroup F and NormedSpace ℝ F say that F is a real vector space with a length. The word def begins a definition, noncomputable says that no executable program is asked of it, and Prop marks a statement. fderiv ℝ f p is the derivative of f at p, applied to the direction written after it; (1, 0) is the direction of time and (0, Pi.single i 1) that of coordinate i. A matrix times a column is *ᵥ, ⬝ᵥ is the sum of products of components, star is complex conjugation, so star (ψ p) ⬝ᵥ ψ p is ψ<sup>†</sup>ψ, .re takes the real part, ᴴ is the conjugate transpose, • multiplication by a number, and (A k p : ℂ) the real number A k p regarded as complex. The sum ∑ k runs over all coordinates.</p>
  @@defs@@
  <p>In the theorem, Icc a b is the box between the corners a and b, with a ≤ b coordinate by coordinate, and ∈ means belonging to. ContDiff ℝ 1 ψ says that ψ is once continuously differentiable, on all of spacetime, and ∀ means for every. boxFlux adds, for each coordinate, the integral over the face at b minus the integral over the face at a: a ∘ i.succAbove deletes coordinate i from the corner a, and i.insertNth (b i) y puts the value of b back in that place. HasDerivAt f d t says that the function f has the derivative d at t, and fun τ =&gt; introduces a function of τ.</p>
  @@thm@@
  <p>Plain reading: take Hermitian matrices α<sub>k</sub> and β, real potentials, and a field ψ that is once continuously differentiable. If ψ obeys the equation at every point of the box at the time t, then the integral of ψ<sup>†</sup>ψ over the box is differentiable at t, and its derivative is minus the sum of the fluxes of c ψ<sup>†</sup>αψ through the faces. No relation among the matrices beyond Hermiticity is used, and no regularity of the potentials is assumed.</p>
  <div class="callout warm"><b>A box is not an atomic basin</b><p>The faces of a box are flat and chosen in advance. The boundary of an atom in QTAIM is determined by the density itself, is in general curved, and in an isolated molecule generally reaches to infinity. The statement says nothing about such a region. The hypothesis of a continuously differentiable field everywhere also excludes the singular behaviour of a Dirac field at a point nucleus.</p></div>
</section>
````

### L6 (`build/handoff/qa-lean/page.tpl`)

Old:

````
<section class="prose-sec">
  <h2>5. What These Statements Leave Open</h2>
  <ul>
    <li>No statement about atomic basins, zero-flux surfaces of a density, bond paths or the molecular graph.</li>
    <li>No existence of wavefunctions, densities or critical points, and no property of any particular molecule.</li>
    <li>No computed number, and nothing about the C library or its Wolfram Language counterpart.</li>
    <li>No physics: neither the Schrödinger nor the Dirac equation is shown to describe anything.</li>
    <li>Nothing about the other pages of this site. A page is not checked by Lean because some identity on it is.</li>
    <li>The project contains further statements, on regions, selectors of atoms, the squared Dirac equation and dyadics, listed in <code>lean/HEADLINES.md</code>; they are likewise proposed, and this page does not present them.</li>
  </ul>
</section>
````

New:

````
<section class="prose-sec">
  <h2>5. What the Statement Leaves Open</h2>
  <ul>
    <li>Curved or moving regions, atomic basins, zero-flux surfaces of a density, bond paths and the molecular graph.</li>
    <li>Point nuclei, and the existence of solutions of the equation.</li>
    <li>Any computed number, and anything about the C library or its Wolfram Language counterpart.</li>
    <li>Physics: the Dirac equation is assumed, not shown to describe anything.</li>
    <li>The other pages of this site. A page is not checked by Lean because some identity on it is.</li>
    <li>The other statements of the project. Those proposed for approval are listed in <code>lean/HEADLINES.md</code>; this page does not present them as proved.</li>
  </ul>
</section>
````

### L7 (`build/handoff/qa-lean/page.tpl`)

Old:

````
<td>Nothing missing for 4.2.</td>
````

New:

````
<td>Both parts of the law were found.</td>
````

### L8 (`build/handoff/qa-lean/page.tpl`)

Old:

````
No proof of the theorem, and none in another Lean project turned up in the web search. The relation among the critical points of a molecule would rest on it or on Morse theory, which the search of Mathlib did not find either.
````

New:

````
No proof of the theorem, and none in another Lean project turned up in the web search. The usual routes to the relation among the critical points of a molecule are this theorem and Morse theory, which the search of Mathlib did not find either.
````

### L9 (`build/handoff/qa-lean/page.tpl`)

Old:

````
<p>A statement is proposed until an independent review passes it, and approved only by the maintainer; headline statements are those the site would cite once approved. The states of the statements shown above, as recorded when this page was written:</p>
  <div class="tablewrap"><table><thead><tr><th>Statement</th><th>Class</th><th>State</th></tr></thead><tbody>@@status_rows@@</tbody></table></div>
  <p>The project is pinned to the toolchain <code>@@toolchain@@</code> and to Mathlib release v4.36.0. With Lean’s build tool, lake, installed, the following command, run in <code>lean/</code>, fetches the compiled Mathlib, checks every module (elaboration, a replay by Lean’s kernel and an audit of axioms) and compares the recorded files.</p>
  <pre class="lean"><code>lake env lean --run Check.lean --verify</code></pre>
  <p>The recorded axiom listing covers all @@n_theorems@@ theorems of the project; the lines for the @@n_axioms@@ theorems named on this page are below. None depends on sorryAx or on an axiom added by this project.</p>
  @@axioms@@
````

New:

````
<p>A statement is proposed until an independent review passes it, and approved only by the maintainer. Only an approved headline statement, one of the few the site is meant to cite, is presented here as proved. When this page was written the project listed @@n_headline@@ headline statements, of which one was approved and the others were proposed:</p>
  <div class="tablewrap"><table><thead><tr><th>Statement</th><th>Class</th><th>State</th></tr></thead><tbody>@@status_rows@@</tbody></table></div>
  <p>The approval is recorded against a hash of the statement and the definitions it uses; if either changes, it lapses. The project is pinned to the toolchain <code>@@toolchain@@</code> and to Mathlib release v4.36.0. With Lean’s build tool, lake, installed, the following command, run in <code>lean/</code>, fetches the compiled Mathlib, checks every module (elaboration, a replay by Lean’s kernel and an audit of axioms) and compares the recorded files.</p>
  <pre class="lean"><code>lake env lean --run Check.lean --verify</code></pre>
  <p>The recorded line for the axioms used by the approved statement is below. It does not depend on sorryAx or on an axiom added by this project.</p>
  @@axioms@@
````

### G1 (`build/handoff/qa-lean/page.py`)

Old:

````
eq_box = eq("Result 4.3, for a rectangular box B",
    nab, rho, mo("⋅"), mi("𝐧"), mo("="), mn("0"), "<mtext>\u00a0on\u00a0</mtext>", mo("∂"), mi("B"), mo("⟹"),
    sub(mo("∫"), mi("B")), lap, rho, mi("d"), mi("V"), mo("="), mn("0"))
gam = sup(mi("γ"), mi("μ"))
dmu = sub(mo("∂"), mi("μ"))
Amu = sub(mi("A"), mi("μ"))
bar = '<mover><mi>ψ</mi><mo>¯</mo></mover>'
eq_dirac = (eq("The symmetrised first-order Lagrangian density, summed over <math><mi>μ</mi></math>",
    sub(mi("ℒ"), mi("D")), mo("="), frac(mi("i"), mn("2")),
    par(row(bar, gam, dmu, psi, mo("−"), dmu, bar, gam, psi)), mo("−"),
    mi("q"), bar, gam, Amu, psi, mo("−"), mi("m"), bar, psi)
  + eq("The field equation and its adjoint",
    par(row(mi("i"), gam, par(row(dmu, mo("+"), mi("i"), mi("q"), Amu)), mo("−"), mi("m"))), psi, mo("="), mn("0"), mo(","),
    mo("−"), mi("i"), dmu, bar, gam, mo("−"), mi("q"), Amu, bar, gam, mo("−"), mi("m"), bar, mo("="), mn("0")))
````

New:

````
eq_dirac = eq("The field equation", mi("i"), sub(mo("∂"), mi("t")), psi, mo("="),
    "<mrow><mo>[</mo><munder><mo>∑</mo><mi>k</mi></munder><msub><mi>α</mi><mi>k</mi></msub><mrow><mo>(</mo><mo>−</mo><mi>i</mi><mi>c</mi><msub><mo>∂</mo><mi>k</mi></msub><mo>+</mo><msub><mi>A</mi><mi>k</mi></msub><mo>)</mo></mrow><mo>+</mo><mi>β</mi><msup><mi>c</mi><mn>2</mn></msup><mo>−</mo><mi>φ</mi><mo>]</mo></mrow>", psi)
eq_box = eq("The balance",
    "<mfrac><mi>d</mi><mrow><mi>d</mi><mi>t</mi></mrow></mfrac><msub><mo>∫</mo><mi>B</mi></msub><msup><mi>ψ</mi><mo>†</mo></msup><mi>ψ</mi><mi>d</mi><mi>V</mi><mo>=</mo><mo>−</mo><msub><mo>∮</mo><mrow><mo>∂</mo><mi>B</mi></mrow></msub><mi>c</mi><msup><mi>ψ</mi><mo>†</mo></msup><mi>𝛂</mi><mi>ψ</mi><mo>⋅</mo><mi>𝐧</mi><mi>d</mi><mi>S</mi>")
````

### G2 (`build/handoff/qa-lean/page.py`)

Old:

````
SHOWN = ["kineticK_sub_kineticG", "sigPos_eq_numPos", "sigNeg_eq_numNeg", "rank_eq_numPos_add_numNeg",
         "type_invariant_under_congruence", "integral_lap_eq_flux", "integral_lap_eq_zero", "lap_eq_laplacian",
         "integral_kineticK_eq_integral_kineticG", "diracLagrangian_eq_half", "diracLagrangian_eq_zero",
         "adjointOp_diracBar", "diracLagrangian_eq_zero_of_dirac", "kinetic_identity_one_orbital"]
recorded = open(os.path.join(L, "axioms.txt"), encoding="utf-8").read()
# one entry may run over several lines
entries = {m.group(1): " ".join(m.group(0).split()) for m in re.finditer(r"'([^\n]+?)' depends on axioms: \[[^\]]*\]", recorded)}
axioms = "\n".join(entries["QtaimProofs." + n] for n in SHOWN)
ledger = json.load(open(os.path.join(L, "ledger.json"), encoding="utf-8"))
decls = {d["name"]: d for d in ledger["declarations"]}


def status(n):
    d = decls["QtaimProofs." + n]
    kind = "headline" if d["headline"] is not None else "supporting"
    return f"<tr><td><code>{n}</code></td><td>{kind}</td><td>{d['approvalState']}</td></tr>"


assert not any(decls["QtaimProofs." + n]["approvalState"] == "approved" for n in SHOWN), "reword the page: something is approved"
status_rows = "".join(status(n) for n in SHOWN)
n_theorems = str(sum(1 for d in ledger["declarations"] if d["kind"] == "theorem"))
manifest = open(os.path.join(L, "lake-manifest.json"), encoding="utf-8").read()
commit = re.search(r'"rev": "([0-9a-f]{40})",\s*"name": "mathlib"', manifest) or re.search(r'"name": "mathlib",[^}]*?"rev": "([0-9a-f]{40})"', manifest)
assert commit, "no Mathlib revision in the manifest"
commit = commit.group(1)
assert commit.startswith("fc4f59e5"), commit
toolchain = open(os.path.join(L, "lean-toolchain"), encoding="utf-8").read().strip()
n_axioms = len(SHOWN)
assert all(ln.endswith("[propext, Classical.choice, Quot.sound]") for ln in axioms.splitlines())
````

New:

````
SHOWN = ["Open.dirac_charge_balance_box"]
recorded = open(os.path.join(L, "axioms.txt"), encoding="utf-8").read()
# one entry may run over several lines
entries = {m.group(1): " ".join(m.group(0).split()) for m in re.finditer(r"'([^\n]+?)' depends on axioms: \[[^\]]*\]", recorded)}
axioms = "\n".join(entries["QtaimProofs." + n] for n in SHOWN)
ledger = json.load(open(os.path.join(L, "ledger.json"), encoding="utf-8"))
decls = {d["name"]: d for d in ledger["declarations"]}


def status(n):
    d = decls["QtaimProofs." + n]
    return f"<tr><td><code>{n}</code></td><td>headline</td><td>{d['approvalState']}</td></tr>"


assert all(decls["QtaimProofs." + n]["citable"] for n in SHOWN), "reword the page: a shown statement is not citable"
assert sum(1 for d in ledger["declarations"] if d["citable"]) == 1, "reword the page: the approved set changed"
status_rows = "".join(status(n) for n in SHOWN)
n_headline = str(sum(1 for d in ledger["declarations"] if d["headline"] is not None))
manifest = open(os.path.join(L, "lake-manifest.json"), encoding="utf-8").read()
commit = re.search(r'"rev": "([0-9a-f]{40})",\s*"name": "mathlib"', manifest) or re.search(r'"name": "mathlib",[^}]*?"rev": "([0-9a-f]{40})"', manifest)
assert commit, "no Mathlib revision in the manifest"
commit = commit.group(1)
assert commit.startswith("fc4f59e5"), commit
toolchain = open(os.path.join(L, "lean-toolchain"), encoding="utf-8").read().strip()
assert all(ln.endswith("[propext, Classical.choice, Quot.sound]") for ln in axioms.splitlines())
````

### G3 (`build/handoff/qa-lean/page.py`)

Old:

````
blocks = {
 "toy": code(decl("KineticIdentity", "kinetic_identity_one_orbital", whole=True)),
 "a_defs": code(variables("KineticIdentity"), decl("KineticIdentity", "density", True),
                decl("KineticIdentity", "kineticG", True), decl("KineticIdentity", "kineticK", True)),
 "a_thm": code(decl("KineticIdentity", "kineticK_sub_kineticG")),
 "b_defs": code(variables("Inertia"), decl("Inertia", "numPos", True), decl("Inertia", "numNeg", True)),
 "b_thm": code(decl("Inertia", "sigPos_eq_numPos"), decl("Inertia", "sigNeg_eq_numNeg"),
               decl("Inertia", "rank_eq_numPos_add_numNeg"), decl("Inertia", "type_invariant_under_congruence")),
 "c_defs": code(variables("BoxFlux"), decl("BoxFlux", "partialD", True), decl("BoxFlux", "lap", True),
                "def ZeroFluxOnFaces" + src("BoxFlux").split("def ZeroFluxOnFaces")[1].split("\n\n")[0]),
 "c_thm": code(decl("BoxFlux", "integral_lap_eq_flux"), decl("BoxFlux", "integral_lap_eq_zero"),
               decl("BoxFlux", "lap_eq_laplacian"), decl("BoxFlux", "integral_kineticK_eq_integral_kineticG")),
 "d_defs": code(variables("Dirac"), decl("Dirac", "diracOp", True), decl("Dirac", "adjointOp", True),
                decl("Dirac", "diracLagrangian", True), decl("Dirac", "diracBar", True)),
 "d_thm": code(decl("Dirac", "diracLagrangian_eq_half"), decl("Dirac", "diracLagrangian_eq_zero"),
               decl("Dirac", "adjointOp_diracBar"), decl("Dirac", "diracLagrangian_eq_zero_of_dirac")),
 "axioms": code(axioms),
 "n_axioms": str(n_axioms), "status_rows": status_rows, "n_theorems": n_theorems, "commit": commit, "toolchain": toolchain,
 "eq_density": eq_density, "eq_kg": eq_kg, "eq_rank": eq_rank, "eq_box": eq_box, "eq_dirac": eq_dirac,
 "m_rho": M(rho), "m_kg": M(mi("K"), mo("−"), mi("G")), "m_H": M(mi("H")),
 "m_type": M(par(row(mi("rank"), mo(","), mi("signature")))),
 "m_ph": M(mi("n"), mo("−"), mi("b"), mo("+"), mi("r"), mo("−"), mi("c"), mo("="), mn("1")),
 "m_bar": M(bar, mo("="), sup(psi, mo("†")), sup(mi("γ"), mn("0"))),
 "m_cond": M(sup(par(gam), mo("†")), sup(mi("γ"), mn("0")), mo("="), sup(mi("γ"), mn("0")), gam),
}
````

New:

````
blocks = {
 "defs": code("variable {n : ℕ}", decl("OpenRegion", "dt", True), decl("OpenRegion", "dx", True),
              decl("OpenRegion", "boxFlux", True), "variable {s : Type*} [Fintype s]",
              decl("OpenRegion", "density", True), decl("OpenRegion", "current", True),
              decl("OpenRegion", "DiracAt", True), "variable [DecidableEq s]"),
 "thm": code(decl("OpenRegion", "dirac_charge_balance_box")),
 "axioms": code(axioms),
 "status_rows": status_rows, "n_headline": n_headline, "commit": commit, "toolchain": toolchain,
 "eq_box": eq_box, "eq_dirac": eq_dirac,
 "m_rho": M(rho), "m_kg": M(mi("K"), mo("−"), mi("G")),
 "m_ph": M(mi("n"), mo("−"), mi("b"), mo("+"), mi("r"), mo("−"), mi("c"), mo("="), mn("1")),
}
````

## 3. Build and axioms

VERIFY_PLACEHOLDER

## 4. Only if the maintainer grants an exception to rule 2

Keeping the present part 4 then still needs the following in `page.tpl`, and a rerun of `page.py` (which corrects F2 and
F3 by itself). Without the exception these do not make the page passable.

### E1 (part 1)

Old:

```
and none has been approved yet.
```

New:

```
and so far one statement has been approved, a balance of the particle number of a Dirac field in a box, which this page does not show.
```

### E2 (part 4, intro)

Old:

```
Only some are headline statements, the ones that can be approved and then cited on the site. The others are supporting statements: they can pass review, but are not approved or cited on their own.
```

New:

```
Headline statements are the ones that can be approved and then cited on the site; none of the statements shown below is one. They are supporting statements, which are not approved or cited on their own.
```

### E3 (4.2)

Old:

```
That a change of coordinates acts on the Hessian at a critical point in exactly this way is the chain rule, which is not part of these files.
```

New:

```
That a change of coordinates acts on the Hessian at a critical point in exactly this way is the chain rule; the project has statements on that step too, which this page does not show.
```

### E4 (4.3 callout)

Old:

```
Nothing here constructs such a region or integrates over it.
```

New:

```
None of the statements shown here constructs such a region or integrates over it.
```

### E5 (part 5, last item)

Old:

```
The project contains further statements, on regions, selectors of atoms, the squared Dirac equation and dyadics, listed in <code>lean/HEADLINES.md</code>; they are likewise proposed, and this page does not present them.
```

New:

```
The project contains many further statements. Its headline statements are listed in <code>lean/HEADLINES.md</code>; one is approved and the others are proposed, and this page presents none of them.
```

## 5. Notes for the Maintainer

- `lean/` is still untracked, so a reader cannot obtain the files the page names.
- The proposal's open questions on the approved statement (an E6 tag outside the hash, its departure from C2) do not
  change the page's text; the register tags are not shown.
- `lean/CiteCheck.lean` (a proposal, not wired in) would only list this page as "read by hand": it carries no
  `data-lean-proved` mark. If the mark is adopted, put `data-lean-proved="QtaimProofs.Open.dirac_charge_balance_box"`
  on the heading section of part 4.
- The line in `AGENTS.md` and `CONVENTIONS.md` allowing Lean in `lean/` only is still open in `SITE_BACKLOG.md`.

---

# Round 1 (superseded, kept as record)


**Verdict: changes required** (2026-12-04). The proofs pass: they build, depend only on the three standard axioms, and their statements say what the page's plain readings say. The page needs the six changes R1–R6 in section 1. No change to any `.lean` file is required.

- **Page:** `site/articles/qa-lean.html` (unpublished, not in `site.json`); generator `build/handoff/qa-lean/page.py` and `page.tpl`.
- **Method:** read every `.lean` file, the generator and the template; searched the pinned Mathlib source; fetched the cited web sources (summaries from a fetch tool; the arXiv title and authors also from the arXiv API). Neither the page nor the proofs were edited.

## 1. Required changes (exact text, in `build/handoff/qa-lean/page.tpl`; then rerun `page.py`)

### R1. Poincaré–Hopf row (part 3): hypothesis missing, symbols undefined

As "pure mathematics" the claim is false without a condition at large distance, and `n`, `b`, `r`, `c` are never defined on the page. (`bg-critical-points` states the outward-decay condition.)

Old:

```
For an isolated molecule whose critical points are all nondegenerate, their numbers by type satisfy @@m_ph@@.
```

New:

```
Take a smooth density in three dimensions with finitely many critical points, all nondegenerate, whose gradient points inward everywhere on every sufficiently large sphere, and let <math><mi>n</mi></math>, <math><mi>b</mi></math>, <math><mi>r</mi></math> and <math><mi>c</mi></math> count its maxima, its saddles with two negative curvatures, its saddles with one negative curvature and its minima. Then @@m_ph@@.
```

### R2. Self-containedness (parts 2 and 4): much of the Lean shown is never explained

Part 1 says "No knowledge of Lean is assumed", but `(x : T)`, `E → ℝ`, application by juxtaposition (`ψ x`, `ψ i x`) and `fun x =>` appear from the first block in part 2, and `variable`, `Type*`, the square and curly brackets, `Fintype`, `DecidableEq`, `def`, `noncomputable`, `∀`, `∈`, `ℕ`, set braces, `hH.eigenvalues`, `a ≤ b` for corners and the cast `(… : ℝ) : ℂ` are not explained. Two insertions.

R2a, part 2. Old:

```
twice continuously differentiable at the point x.</p>
```

New:

```
twice continuously differentiable at the point x. The notation (x : E) says that x is of type E, and E → ℝ is the type of real functions on E. A function is applied by writing its argument after it, so ψ x is the value of ψ at x; this binds more tightly than the arithmetic signs, so ψ x ^ 2 is the square of that value. The expression fun y =&gt; ψ y ^ 2 is the function that sends y to the square of ψ y.</p>
```

R2b, part 4. Old:

```
Proofs are omitted; they are in the files.</p>
```

New:

```
Proofs are omitted; they are in the files.</p>
  <p>Some further notation recurs in the code. A line beginning variable declares objects once for the statements that follow it. In it, Type* means any collection; the entries in square brackets list the structure assumed of it (NormedAddCommGroup and InnerProductSpace ℝ E make E a real vector space with a scalar product, FiniteDimensional gives it finite dimension, Fintype says that a set of labels is finite, and DecidableEq, a technical condition, that two labels can be told apart). Curly brackets around a declaration mark objects that Lean infers from the others. The word def begins a definition, and noncomputable says that no executable program is asked of it. Several arguments follow a function in turn: n i is the occupation with label i, and ψ i x the value of orbital i at the point x. The sign ∑ i is a sum over all labels i, ∀ means for every, ∈ means belonging to, ℕ is the natural numbers, and {i | 0 &lt; hH.eigenvalues i} is the set of labels i whose eigenvalue is positive; hH.eigenvalues names the eigenvalues of the matrix that the hypothesis hH declares symmetric. Between two corners, a ≤ b holds coordinate by coordinate. In ((q * A μ : ℝ) : ℂ) the real number q times A μ is regarded as a complex number.</p>
```

### R3. Callout in 4.3: atomic boundaries are not always curved

Interatomic surfaces fixed by a mirror plane are flat (any homonuclear diatomic; `CONVENTIONS.md` also lists the crystal cases).

Old:

```
The boundary of an atom in QTAIM is curved, is determined by the density itself and generally reaches to infinity.
```

New:

```
The boundary of an atom in QTAIM is determined by the density itself, is in general curved, and in an isolated molecule generally reaches to infinity.
```

### R4. Reference: the arXiv title is truncated

The arXiv record (API, v1) gives a longer title. Authors and number are correct.

Old:

```
Stokes’ Theorem for Smooth Singular Cubes in Lean 4, <a
```

New:

```
Stokes’ Theorem for Smooth Singular Cubes in Lean 4: True Pullback, Bridges to mathlib4, and Chain-Level d<sup>2</sup>=0, <a
```

### R5. Part 2: the three axioms belong to Lean, not to Mathlib

`propext`, `Classical.choice` and `Quot.sound` are declared in Lean's core.

Old:

```
Three are standard in Mathlib:
```

New:

```
Three are standard in Lean and used throughout Mathlib:
```

### R6. References: file-name rule contradicts the Physlib path

Old:

```
File names in part 6 are relative to its directory <code>Mathlib/</code>, apart from <code>docs/1000.yaml</code>.
```

New:

```
Mathlib file names in part 6 are relative to its directory <code>Mathlib/</code>, apart from <code>docs/1000.yaml</code>.
```

## 2. Build and axioms

| check | result |
|---|---|
| toolchain | Lean 4.36.0, as pinned; Mathlib checkout HEAD equals the manifest revision `fc4f59e5…` |
| `LEAN_NUM_THREADS=2 nice -n 10 lake build` | success, 5976 jobs, replayed from existing outputs in about 1.5 s; nothing in Mathlib compiled |
| each of the four proof files re-elaborated with `lake env lean` | exit 0, no messages |
| `AxiomsCheck.lean` re-run | identical to `axioms.txt`; all 22 named theorems list exactly `propext`, `Classical.choice`, `Quot.sound` |
| search for `sorry`, `admit`, `axiom`, `native_decide`; also `unsafe`, `implemented_by`, `extern`, `opaque`, `set_option`, `macro`, `syntax`, `elab` | no hits in the project's sources |

The three `example`s are not in the axiom list; they elaborate without warning and the source search covers them. No separate replay of the compiled environment by an external checker was run.

## 3. Statements

- **K − G.** `G = ½Σn|∇ψ|²`, `K = −½Σn ψΔψ`, `K − G = −¼Δρ`: signs and factors agree with `CONVENTIONS.md` (`π = −i∇` without a vector potential). `ContDiffAt ℝ 2` for every orbital excludes the junk-value case of `fderiv` and `Δ`. No hidden strengthening; occupations are arbitrary reals. The name `kinetic_identity_one_orbital` and the quoted two-line proof match.
- **Signature.** Mathlib's `sigPos` is the maximal dimension of a positive-definite subspace and `sigNeg Q = sigPos (−Q)`, as the page says. `sigPos_eq_numPos`, `sigNeg_eq_numNeg` and `rank_eq_numPos_add_numNeg` are correctly named and not trivialised by `numPos`/`numNeg`. The congruence is `PᵀHP` with `det P` a unit. The hypothesis `hH'` is redundant (it follows from `hH`) but harmless.
- **Box.** The flux formula has the outward sign (face `b` minus face `a`). `ZeroFluxOnFaces` is a condition on the density, not on each orbital. `a ≤ b` admits degenerate boxes, harmlessly. `lap_eq_laplacian` ties the coordinate Laplacian to Mathlib's. The cosine example shows the hypothesis is satisfiable by a non-constant function. Global `C²` is stated on the page, cusps included.
- **Dirac.** `(iγ^μ(∂_μ + iqA_μ) − m)ψ`, the adjoint equation and the symmetrised density have consistent signs, and, reading `A_μ` as the lower-index `(φ, −𝐀)` of the `(+,−,−,−)` metric, with `q = −1` agree with `π = −i∇ + 𝐀/c` in natural units. The Lean statements themselves contract only `γ^μ` with `A_μ`, so no metric signature enters them. `∂ψ̄` is taken as `(∂ψ)†γ⁰`, that is, constant `γ⁰`. No Clifford relations are assumed. The matrix condition is met by the 1+1 example (rechecked by hand), so it is not vacuous.

## 4. Mathlib claims, citations, house rules, wiring

- **Cited Mathlib paths** all exist. Sylvester existence and uniqueness are where stated. The `DifferentialForm/Basic.lean` TODO says forms on manifolds are not defined yet. `docs/1000.yaml` lists Poincaré–Hopf (and Stokes) with no declaration. Text searches found no Euler–Lagrange theorem, no stable-manifold theorem, no Morse theory (the hits are Morse–Sard remarks and Morse polynomials) and no integration of forms on manifolds (one remark about future use). Two web searches found no Lean proof of Poincaré–Hopf; this is weak negative evidence, as the page says.
- **Web sources:** arXiv:2605.01028 (title, authors, abstract); Physlib `EulerLagrange.lean`, read from `master` through the fetch summary (time trajectories, smooth data, no `sorry`); commit `5fc5dfb1` exists and was `HEAD` that day; the lean-lang.org problem page (maps, set-level, states the missing framework). Bader 1990 was not re-read.
- **Replacements:** each Old text of section 1 occurs exactly once in `page.tpl`; with all six applied (in memory, output redirected) the generator's checks and XML parse succeed.
- **Page mechanics:** parses under `xml.etree.ElementTree`; no `!`, raw backtick, `mathvariant` or `<svg>`; the three internal links point to existing articles; the generator run with its output redirected reproduces the page byte for byte; every Lean block is verbatim from `lean/` (the command block in part 7 is prose).
- **`lean/README.md`:** its theorem table, stated assumptions and limits agree with the files; its search command, as run here, gives no output.
- **Wiring:** no reference to Lean or Lake in the library build, sources, headers, Wolfram files, tests or tools. `lean/.gitignore` excludes `.lake`.

## 5. Optional, and notes for the maintainer

- 4.3 plain reading: "the integrals of @@m_kg@@ vanish" would read better as "the integral of @@m_kg@@ over the box vanishes", with "so the integrals of K and G over the box agree" kept.
- 4.4 plain reading: "half the sum of the two field equations" is more exactly "half the sum of the left sides of the two field equations".
- Part 2: `ContDiffAt ℝ 2 ψ x` means twice continuously differentiable on a neighbourhood of `x`; "near the point x" is more exact than "at the point x".
- The header comment of `BoxFlux.lean` also calls a basin boundary "curved"; adjust when the file is next edited.
- Part 7 could say that `lake` is Lean's build tool.
- `lean/` is untracked: a reader cannot obtain it until it is committed and pushed, and the page gives no link to it. Add one at publication.
- The line in `AGENTS.md` and `CONVENTIONS.md` allowing Lean in `lean/` only is still open in `SITE_BACKLOG.md`.
- The entry `build/handoff/entries/qa-lean.json` (`awaiting_review`) is not yet in `site.json`. Do not mark the page `passed` until R1–R6 are made and confirmed.

## 6. Note of 2026-12-04, later: the proof standard

`lean/STANDARD.md` 1.1 was adopted after the page was written. It allows only **approved headline** statements to be cited on the site as proved, and supporting statements never on their own. At this review none is approved, while part 4 of the page prints supporting statements as proved (for example `sigPos_eq_numPos` and `lap_eq_laplacian`). R1–R6 are therefore not sufficient for `passed`: the page also needs the maintainer's approvals and a restriction to approved headlines, or an explicit exception. The "22 named theorems" of part 7 also refers to the project before the newer modules (see `reviews/lean-proofs-2026-12-04.md`).
