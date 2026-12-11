# Independent Review: `bg-eigenvalues-inertia` ("Eigenvalues, Quadratic Forms and Sylvester's Law of Inertia")

- **Verdict:** **changes required** (R1 to R4; the proof of Sylvester's law is complete and every checked number reproduces)
- **Reviewer:** an AI reviewer agent (Claude) that did not write the page. This is not a human peer review.
- **Date:** 2026-12-04
- **Page:** `site/articles/bg-eigenvalues-inertia.html` (untracked), sha256 `9c3e8d3a61c215f4c38662d99aff05320da85ff04b0a64e4c61f16f1340304e0`
- **Template (the Find strings are anchored to it):** `build/handoff/bg-math/bg-eigenvalues-inertia.tpl`, sha256 `690710a8847be449901f0faad79bf2149d3bda76ef90604092850c4fe702440f`
- **Repository HEAD:** `657935b` at the start, `782f499` at the end (page hash unchanged); rfwb `6af3420`.
- **Method:** own re-derivation; own cyclopropane code (RHF/cc-pVTZ with PySCF 2.15.1 for the orbitals, own density derivatives, Newton iteration, finite differences, pivots from leading minors); at most 4 threads. `p2.py` was read but not run.

## Required changes

Text is given against `build/handoff/bg-math/bg-eigenvalues-inertia.tpl`; regenerate with `render.py`.

### R1. "Preserved only by orthogonal changes" is false; "smooth invertible" is too weak

Counterexample to the second statement of the box: H = diag(1, -1) and M with rows (cosh t, sinh t), (sinh t, cosh t) give M^T H M = H, and M is not orthogonal. Counterexample to the first: x = u^3 is smooth and invertible, yet its derivative vanishes at u = 0 and the new Hessian there is zero whatever H was.

Find:
```text
At a critical point, a smooth invertible change of coordinates transforms the Hessian by congruence, so $(\omega,\sigma)$ is the same in all of them. Eigenvalues, trace and Laplacian are preserved only by orthogonal changes.
```
Replace:
```text
At a critical point, a change of coordinates with continuous second derivatives and an invertible matrix of first derivatives transforms the Hessian by congruence, so $(\omega,\sigma)$ is the same before and after. Orthogonal changes also preserve the eigenvalues and the trace of the Hessian; other changes in general do not.
```

### R2. The hydrogen maximum is not at the hydrogen nucleus

The listed point (2.7265, 0, 1.6934) is correct, but the proton is at (2.7448, 0, 1.7212): the stated C-H length is 2.047 bohr and the maximum lies 0.033 bohr from the proton. The carbon maxima are within 3e-6 bohr of their nuclei.

Find:
```text
('maximum at H', 'h', 3)
```
Replace:
```text
('maximum near H', 'h', 3)
```

Find:
```text
This is not a proof that no other critical points exist.
```
Replace:
```text
This is not a proof that no other critical points exist. The maximum belonging to a hydrogen does not sit on the proton: in this density it lies ⟦f(math.dist(D['p2']['cps']['h']['xyz'], D['p2']['H'][0]),3)⟧ bohr from it, toward the carbon.
```

### R3. The rotated frame is never defined

The table caption says "rotated and skewed frames as defined above"; only the skewed one is. Its pivots (-0.17314, 0.53570, -0.48664) depend on the rotation (`p2.py`: 0.7 radian about (1, 2, 3)).

Find:
```text
take the molecular axes, a rotated frame, and skewed axes
```
Replace:
```text
take the molecular axes, a frame turned from them by 0.7 radian about the direction (1, 2, 3), and skewed axes
```

### R4. The trace step uses an unstated fact

With A = Q Lambda Q^T the argument needs Q Q^T = I, but only Q^T Q = I has been given.

Find:
```text
and $AQ=Q\Lambda$. Therefore
```
Replace:
```text
and $AQ=Q\Lambda$. Perpendicular unit vectors are independent (dot a vanishing combination with each of them), so the $n$ columns span everything: every vector is some $Q\mathbf{y}$, and $QQ^{\mathrm{T}}Q\mathbf{y}=Q\mathbf{y}$; hence $QQ^{\mathrm{T}}=I$ as well and $A=Q\Lambda Q^{\mathrm{T}}$. Therefore
```

## What was re-derived (correct)

- Taylor form of the Hessian; the counting lemma by induction, and its use for dimension.
- The eigenvalue example; the spectral theorem by maximising on the sphere, including invariance of the orthogonal complement.
- Congruence under linear and curved changes at a critical point, with the surviving first-derivative term elsewhere.
- Sylvester's law: all eight steps, including the count of equations against unknowns and the use of invertibility.
- Completing the square, the triangular map and the pivot signs.
- Section 10: determinant, eigenvalues -1 - 2 sqrt 2, -1, -1 + 2 sqrt 2, eigenvectors, pivots -1, 3, -7/3, det = 7.
- Exercises 1 to 5: correct.

## Numbers

Reproduced: energy -117.101111; all five critical points (positions, density, eigenvalues) to the digits shown; a random-start search found 9 points of signature -1 and one of +1 away from the nuclear maxima; matrix M; H and M^T H M; eigenvalues, pivots, traces, determinants of the three frames; det H = 0.045137 recovered from each; cylindrical coordinates at the bond point (largest difference 6.1e-8) and away from it (finite difference 0.02696, J^T H J 0.06889, second sum -0.04193); one sign change on the segment, between 0.4840 and 0.4845 bohr; finite differences in the three frames agree with M^T H M to 1.6e-6. Counts 9 - 9 + 1 = 1. The script hash recorded in `p2.json` matches `p2.py`.

## Figures, markup, house rules

- Whole page parses with `xml.etree.ElementTree`; no `!`, raw backtick, `mathvariant="bold"`, curly quotation or duplicate id; SVG colours are `#rrggbb` or `none`; the three inline SVGs equal the files in `site/figures/bg-eigenvalues-inertia/`. Neutral-question lede. No statement about the library.
- The two quadratic forms in the first figure were checked: eigenvectors, zero lines and signs agree. The eigenvector arrows in the cyclopropane figure match the caption.
- Preview build in a scratch copy: 81 pages, 0 problems. At 1000 and 500 px: no page-level overflow; the two wide tables scroll inside their wrappers at 500 px; figures legible apart from one crowded label (below).

## Citations

Sylvester, Phil. Mag. 4, 138 (1852) confirmed against Crossref. Bader chapter 2 confirmed against the table of contents of a local text.

**Open:** Horn and Johnson: Open Library lists Cambridge editions dated 2012 without an edition label; "2nd ed., 2013" is neither confirmed nor refuted.

## Recommended, not blocking

- Figure `eig-c3h6`: the label "C" of the lower right carbon is crossed by a bond path at both widths; move it clear in the `.tex` file.
- Section 4, step 1: `(extreme value theorem)` to `(the extreme value theorem, here on a sphere in $n$ dimensions, used without proof)`.
- Section 4, step 4: after `Hence $A\mathbf{v}=\lambda\mathbf{v}$` give the reason: the part of Av perpendicular to v is perpendicular to Av itself, so its length is zero.
- Section 8: add `If $A_{11}$ and the rest of its row are zero, the pivot is simply zero.`
- Curved coordinates: replace `the $\varphi\varphi$ entries are` and the following "and" so that it reads "the $\varphi\varphi$ entry is [first number] by finite differences and [second number] from $J^{\mathrm{T}}HJ$. The first minus the second is the second sum of section 6"; the s-phi entries differ at that point as well, which is worth saying.
- Define "molecular graph" in the figure caption or drop the term.
- Provenance points into `build/`, which git ignores.
- This page depends on `bg-div-grad-curl` going live.
