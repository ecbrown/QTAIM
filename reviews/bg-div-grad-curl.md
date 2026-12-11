# Independent Review: `bg-div-grad-curl` ("Gradient, Divergence, Curl and the Theorems of Gauss, Green and Stokes")

- **Verdict:** **changes required** (R1 to R6; the mathematics of the derivations and every checked number reproduce)
- **Reviewer:** an AI reviewer agent (Claude) that did not write the page. This is not a human peer review.
- **Date:** 2026-12-04
- **Page:** `site/articles/bg-div-grad-curl.html` (untracked), sha256 `b9cf70907865cd73f27be07679a05c6515ea843d03231465e40aae547939766c`
- **Template (the Find strings are anchored to it):** `build/handoff/bg-math/bg-div-grad-curl.tpl`, sha256 `03ddcbc8b0c0aee965bd2e063a3d70a86d0fa1cd0cbb6bfa8d2276492f13fc2c`
- **Repository HEAD:** `657935b` at the start, `782f499` at the end (page hash unchanged); rfwb `6af3420`.
- **Method:** own re-derivation; own H2+ code (spheroidal Rayleigh-Ritz, Laguerre times even Legendre, sizes 14x9 to 20x12, quadrature in spheroidal coordinates, not the author's quadrature about proton A); Gaussian-basis rows with PySCF 2.15.1 and own quadrature; at most 4 threads. `p1.py` was read but not run.

## Required changes

The page is generated, so the text below is given against `build/handoff/bg-math/bg-div-grad-curl.tpl`; regenerate with `render.py`.

### R1. Zero flux does not define an atom

Section 7 says an atom is a region with zero flux on its boundary. The condition is necessary only: two neighbouring atoms taken together have such a boundary too (Bader 1990, section 2.4.1, says so of any linked group of atoms), and the line x = 2 in `bg-gradient-flows`, exercise 4, has zero flux without separating basins. The cone and half space of section 8 are a different case: their walls pass through the nucleus, where the gradient of the exact density is undefined, and Bader's section 2.4.1 excludes such surfaces. Section 8 must say so.

Find:
```text
In it an atom is a region $\Omega$ of space on whose boundary $\nabla\rho\cdot\mathbf{n}=0$ at every point. Such a boundary is called a zero-flux surface. By Gauss's theorem the region has
```
Replace:
```text
In it the boundary of an atom, a region $\Omega$ of space, satisfies $\nabla\rho\cdot\mathbf{n}=0$ at every point. Such a boundary is called a zero-flux surface. The condition is necessary but does not by itself single out atoms: many regions that are not atoms satisfy it too. By Gauss's theorem any region with such a boundary has
```

Find:
```text
A cone with its apex at the nucleus, or the half space $z>0$, is one: $\nabla\rho$ is radial and lies in the wall.
```
Replace:
```text
On the wall of a cone with its apex at the nucleus, or of the half space $z>0$, $\nabla\rho$ is radial and lies in the wall, so the flux vanishes at every point except the nucleus itself, where $\nabla\rho$ is undefined. These regions are not atoms: the surfaces that bound atoms do not pass through a nucleus.
```

### R2. Stokes's theorem is stated without its orientation convention

The sign of the line integral depends on the direction of travel. The proof uses the upward normal and, through Green's theorem, the counterclockwise direction, but neither the pairing nor the smoothness needed (g_xy appears) is stated.

Find:
```text
<div class="eq-box"><span class="eq-label">Stokes's theorem</span>$$\oint_{\partial S}\mathbf{F}\cdot d\mathbf{r}=\int_S(\nabla\times\mathbf{F})\cdot\mathbf{n}\,dS .$$</div>
```
Replace:
```text
<div class="eq-box"><span class="eq-label">Stokes's theorem</span>$$\oint_{\partial S}\mathbf{F}\cdot d\mathbf{r}=\int_S(\nabla\times\mathbf{F})\cdot\mathbf{n}\,dS .$$</div>
  <p>The normal $\mathbf{n}$ and the direction of travel along $\partial S$ are paired by the right-hand rule: with $\mathbf{n}$ pointing up, the boundary is run counterclockwise as seen from above. The field needs continuous first derivatives and $g$ continuous second derivatives. Surfaces glued from such pieces, with the pairing kept consistent across each shared edge, obey the same formula.</p>
```

### R3. Gauss's theorem: hypothesis missing, and "all regions on this page are of this kind" is not so

Section 9 and the half-space examples are unbounded, and section 4 itself uses a singular field.

Find:
```text
Adding the three results proves Gauss's theorem for a box, with the divergence $\nabla\cdot\mathbf{F}$ as integrand:
```
Replace:
```text
Adding the three results proves Gauss's theorem for a box and a field with continuous first derivatives on it and on its faces, with the divergence $\nabla\cdot\mathbf{F}$ as integrand:
```

Find:
```text
All regions on this page are of this kind.
```
Replace:
```text
The bounded regions on this page are of this kind, once any point where the field is singular has been cut out. For an unbounded region, such as a half space, apply the theorem inside a large ball and let its radius grow: no term from far away remains when the flux through the distant cap tends to zero, as it does for the rapidly decaying functions used here.
```

### R4. Atomic units

The electron's charge is negative; its magnitude is 1. V = -1/r also needs Coulomb's constant set to 1 (`CONVENTIONS.md` section 3).

Find:
```text
in which the electron mass, its charge and Planck's constant divided by $2\pi$ equal 1
```
Replace:
```text
in which the electron mass, the size of its charge, Planck's constant divided by $2\pi$ and Coulomb's constant equal 1
```

### R5. Hermiticity: decay alone is not enough

The surface of a large sphere grows as r squared, so the integrand has to fall faster than that.

Find:
```text
for normalisable functions that decay with their gradients, the right side vanishes
```
Replace:
```text
for normalisable functions that, together with their gradients, fall off fast enough that the flux through a large sphere tends to zero, the right side vanishes
```

### R6. The spheroidal table shows unconverged figures without saying so

The energy is converged, the local integrals are not to the same degree. In the page's basis the force is 0.0131776762 from the volume integral and 0.0131776743 from the stress; the difference is the whole midpoint-origin residual (res_A - res_mid = -(R/2)(F_vol - F_stress)). The reviewer's code reproduces the page's values at 15x10, and with larger sums (20x12) the volume force goes to 0.0131776743, the midpoint volume term from 0.6020582551 to 0.6020582571, the midpoint residual to 2.7e-11, and the volume integral on the ball a = 1 from -0.6710141843 to -0.6710141898. The values on the page are honest "as computed"; the reader needs to be told their accuracy. No new number is needed.

Find:
```text
It is converged: the electronic energy
```
Replace:
```text
Its energy is converged: the electronic energy
```

Find:
```text
The two origins give different volume and surface terms, and both close the identity.
```
Replace:
```text
The two origins give different volume and surface terms, and both close the identity, to the accuracy of the expansion. The energy is converged far more tightly than these local integrals: the force from the volume integral and from the stress still differ near the ninth decimal, which accounts for the larger of the two residuals. The last two figures of the volume integral for the force, of the volume term about the midpoint and of the volume integrals of $\nabla^2\rho$ on the balls should not be taken as converged.
```

## What was re-derived (all correct, apart from the points above)

- Section 1: mean-value-theorem chain rule and equality of mixed derivatives. Section 2: steepest ascent, level surfaces, line integral of a gradient.
- Sections 3 to 6: surface element, box and graph-region Gauss, the field r-hat/r^2 (divergence zero, flux 4 pi), both Green identities, Green's theorem signs, the graph proof of Stokes line by line, curl grad = 0, div curl = 0, the angle field.
- Section 7: Green's second identity applied to the kinetic operator; K - G = -(1/4) flux of grad rho; K = integral of (E - V) rho for real V; stress divergence, force balance sign, trace, regional virial identity, behaviour under a change of origin.
- Section 8: Schrodinger equation, Laplacian, both sides of Gauss with the punctured nucleus, L(1) = 2/e^2 = 0.270671, every term of the virial balance on the ball and the half space.
- Exercises 1 to 6: correct.

## Numbers

| Item | Page | Reviewer |
|---|---|---|
| Electronic energy, R = 2 | -1.102634214495 | -1.10263421449478 (16x10) |
| N, G, K on the half space | 0.5000000000, 0.3010291286 | 0.5000000000, 0.3010291286 |
| Force, stress on the midplane | 0.0131776743 | 0.0131776743 |
| Force, volume integral | 0.0131776762 | 0.0131776762 at 15x10; 0.0131776743 at 20x12 (R6) |
| L(Omega), balls 0.5, 1, 1.5 | 0.11601907, 0.16775355, 0.14838148 | 0.11601906, 0.16775355, 0.14838148 (16x10) |
| cc-pVDZ, cc-pVQZ, aug-cc-pV5Z: E | -1.10026467, -1.10252058, -1.10262227 | same |
| force residual | -1.9e-2, -5.1e-3, 7.7e-5 | -1.90e-2, -5.07e-3, 7.71e-5 |
| virial residual, midpoint | -3.6e-3, -1.4e-3, -4.6e-4 | -3.58e-3, -1.44e-3, -4.63e-4 |
| virial residual, origin A | 1.5e-2, 3.6e-3, -5.4e-4 | 1.54e-2, 3.63e-3, -5.40e-4 |

The script hash recorded in `p1.json` matches `p1.py`.

Also reproduced: the pointwise Schrodinger residual 7.5e-7 (7.53e-7 with the same test points; 3.6e-7 to 8.6e-7 with others) and the ball virial residuals -2.6e-9, -1.5e-9, -1.8e-9.

## Figures, markup, house rules

- Whole page parses with `xml.etree.ElementTree`; no `!`, raw backtick, `mathvariant="bold"`, curly quotation or duplicate id; SVG colours are `#rrggbb` or `none`; the three inline SVGs equal the files in `site/figures/bg-div-grad-curl/`. Script capital L (U+2112) for the Lagrangian density and upright L for its integral. The lede is a neutral question. No statement about the library.
- Preview build in a scratch copy with the three entries added: 81 pages, 0 problems (the build title-cases "The Hydrogen Atom"). Headless chromium at 1000 and 500 px: no page-level horizontal overflow; the Gaussian table scrolls inside its wrapper at 500 px. All three figures are legible at both widths.

## Citations

Bates, Ledsham and Stewart 246, 215 (1953) confirmed against OpenAlex; Schey 4th ed. (Norton, 2005) against Open Library; Bader chapters 5 and 6 against the table of contents of a local text of the book.

**Open:** Green (1828) was not checked.

## Recommended, not blocking

- `Hydrogen states with a phase $e^{i\varphi}$ are a physical case of the warning at the end of section 6; Schey treats the geometry of such fields.`: the second clause attributes content to a book checked only as a record. Replace the sentence with `Hydrogen states with a phase $e^{i\varphi}$ are a physical case of the warning at the end of section 6.`
- `so the cusp at the nucleus does no harm.` Replace with `so the sharp tip (cusp) of the density at the nucleus does no harm.`
- Say once in section 9 that the electronic energy leaves out the repulsion of the two protons.
- The curve of L against a has a kink at a = 2, where the sphere passes through proton B; add that to the caption.
- At 500 px entries such as -5.6 x 10^-16 break over three lines; wrap the output of `sci` in `<span style="white-space:nowrap">`.
- Provenance points into `build/`, which git ignores; a reader cannot reach `p1.py` or `p1.json`.
- Pages `bg-eigenvalues-inertia` and `bg-gradient-flows` name this one as a prerequisite, so it has to go live first or with them.
