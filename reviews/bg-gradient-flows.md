# Independent Review: `bg-gradient-flows` ("Gradient Flows: Bond Paths, Interatomic Surfaces and Basins")

- **Verdict:** **changes required** (R1 to R4; the model and all checked lithium-dimer numbers reproduce)
- **Reviewer:** an AI reviewer agent (Claude) that did not write the page. This is not a human peer review.
- **Date:** 2026-12-04
- **Page:** `site/articles/bg-gradient-flows.html` (untracked), sha256 `2d6c7f164542b19a228334e47959e1097596774c1ac186f16d6f4e2e08c61aaf`
- **Template (the Find strings are anchored to it):** `build/handoff/bg-math/bg-gradient-flows.tpl`, sha256 `2e381d16cf1929885c541adf1af2c7c6df7c24fd6e131de0983959013f2fcdbc`
- **Repository HEAD:** `657935b` at the start, `782f499` at the end (page hash unchanged); rfwb `6af3420`.
- **Method:** own re-derivation; own Li2 code (RHF with PySCF 2.15.1 for the orbitals, own density derivatives, axis scan with bisection, Newton iteration, adaptive Runge-Kutta from scipy for the surface and the two-side test); at most 4 threads. `p3.py` was read but not run; the 1116-seed meridian search was not repeated (its count 31 x 36 was checked).

## Required changes

Text is given against `build/handoff/bg-math/bg-gradient-flows.tpl`; regenerate with `render.py`.

### R1. "They too are attractors" is false for half of the far points

Each far pair is one maximum and one point of signature -1, as the sentence before says.

Find:
```text
there is also a pair of extrema far out on the axis
```
Replace:
```text
there is also a pair of critical points far out on the axis
```

Find:
```text
and they too are attractors away from any nucleus; nothing here suggests that the exact density has them.
```
Replace:
```text
and the extra attractors too lie away from any nucleus; nothing here suggests that the exact density has them.
```

Also in the table head, find `Further axial extrema beyond Li (z; ρ)` and replace with `Further axial critical points beyond Li (z; ρ)`.

### R2. Bond path and molecular graph differ from the cited source

Bader (1990), sections 2.4.2 and 7.4 (checked in a local text of the book): the line from a (3, -1) point to the two attractors is an atomic interaction line, called a bond path when the arrangement is a bound energy minimum; the molecular graph is the union of the closures of those lines. It does not collect all critical points: ring and cage points are not part of it.

Find:
```text
the unstable set of a (3, −1) point, its two uphill trajectories together with the point, when they end at two attractors; the point is then called a bond critical point.
```
Replace:
```text
the unstable set of a (3, −1) point, its two uphill trajectories together with the point, when they end at two different attractors; the point is then called a bond critical point. Bader reserves the name bond path for a molecule at an energy minimum in a bound state and calls the same line an atomic interaction line otherwise; this page uses the one name for both.
```

Find:
```text
<p><b>Molecular graph:</b> all attractors, critical points and bond paths.</p>
```
Replace:
```text
<p><b>Molecular graph:</b> the bond paths taken together, with the attractors at their ends.</p>
```

### R3. Section 4 needs more smoothness than the page assumes

Section 2 assumes two continuous derivatives. The remainders of order delta squared (gradient) and delta cubed need a third: f = -x^2/2 + |x|^(5/2) has two continuous derivatives and a gradient remainder of order |x|^(3/2).

Find:
```text
Put $\mathbf{r}=\mathbf{p}+\boldsymbol{\delta}$. Taylor's theorem gives
```
Replace:
```text
From here on let $f$ have continuous third derivatives near $\mathbf{p}$. Put $\mathbf{r}=\mathbf{p}+\boldsymbol{\delta}$. Taylor's theorem gives
```

### R4. The existence of a limit point is used but never given

The box "a bounded trajectory tends to exactly one critical point" needs at least one limit point, and step 6 needs it again on the shell.

Find:
```text
A <b>limit point</b> $\mathbf{p}$ is a point it comes arbitrarily close to again and again as $s\to\infty$.
```
Replace:
```text
A <b>limit point</b> $\mathbf{p}$ is a point it comes arbitrarily close to again and again as $s\to\infty$. There is at least one, because infinitely many points in a bounded region of space accumulate somewhere (the Bolzano–Weierstrass theorem, used without proof).
```

## What was re-derived (correct, apart from the points above)

- The logistic-type example; f increases along gradient trajectories; no closed orbits; the shell and ball arguments of section 3; the exponential estimate near a nondegenerate maximum.
- Stable and unstable dimensions in the four-row table; openness of a basin; zero flux on a separatrix surface and the condition at infinity.
- Section 8: gradient, critical points, Hessian values -4, 6, -24, f(1) = -11/12, f(2) = 4/3, partial fractions 1/4, -1/3, 1/12, the first integral and the strip -1 < x < 1.
- Exercises 1 to 5: correct.

## Numbers

Reproduced: def2-TZVP midpoint density and eigenvalues, bond point z = 0.66430 with its values, lithium maximum; difference 0.000351; the surface heights at x = 0.5 to 5 (0.70873, 0.84281, 1.34520, 1.86499, 2.28123, 2.68075); at all six, the outer side ends at Li and the inner side at the midpoint; energies, midpoint eigenvalues and bond-point positions of all six bases; the far pairs in cc-pVTZ (18.43, 19.55) and cc-pVQZ (21.81, 23.07) with their densities and signs, transverse curvature included, and none up to 25 bohr in the other four; the column "change with coarser settings" (fixed-step Runge-Kutta at both settings, all six rows). The script hash recorded in `p3.json` matches `p3.py`.

## Figures, markup, house rules

- Whole page parses with `xml.etree.ElementTree`; no `!`, raw backtick, `mathvariant="bold"`, curly quotation or duplicate id; SVG colours are `#rrggbb` or `none`; the three inline SVGs equal the files in `site/figures/bg-gradient-flows/`. Neutral-question lede. No statement about the library; no population is claimed.
- Preview build in a scratch copy: 81 pages, 0 problems. At 1000 and 500 px: no page-level overflow; two tables scroll inside their wrappers at 500 px. The three figures are legible and their arrows point uphill.

## Citations

Cao, Gatti, MacDougall and Bader 141, 380 (1987) confirmed against Crossref; its title is "On the presence of non-nuclear attractors in the charge distributions of Li and Na clusters". Perko 3rd ed. (Springer, 2001) confirmed against Open Library. Bader chapters 2 and 3 confirmed against the book's table of contents.

**Open:** Gatti, Fantucci and Pacchioni 72, 433 (1987) matches the reference list in a local text of Bader's book; it was not found online.

## Recommended, not blocking

- Section 6: `An attractor of this flow is a maximum $\mathbf{p}$.` to `The attractors considered here are the nondegenerate maxima $\mathbf{p}$ of $f$.`
- Atom: `an attractor at a nucleus together with its basin.` to `an attractor at a nucleus (in an approximate density, possibly just beside it) together with its basin.` In the cyclopropane density of the previous page the hydrogen maxima are 0.033 bohr from the protons.
- At a point nucleus the trajectory reaches the tip at a finite s, not as s tends to infinity; "stable set" should be read to include that.
- Section 9: `in which each wave function is a sum of fixed Gaussian functions` to `in which the density is built from one-electron wave functions, each a sum of fixed Gaussian functions` (this page's prerequisites do not introduce wave functions).
- Further reading: `Non-nuclear attractors in small lithium clusters` to `Non-nuclear attractors in small lithium and sodium clusters`.
- Provenance points into `build/`, which git ignores.
- This page depends on `bg-div-grad-curl` and `bg-eigenvalues-inertia` going live.
