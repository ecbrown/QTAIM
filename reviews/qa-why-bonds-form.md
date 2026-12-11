# Independent Review: `qa-why-bonds-form` ("Why Do Chemical Bonds Form?")

**Verdict: changes required** (2026-12-04). The derivations are correct and nearly every number reproduces. Required:
a neutral-question lede (R1), one false sentence on the virial residual (R2), one grid value quoted as a minimum (R3),
a reference inconsistency behind the integral-identity numbers (R4), library results from a superseded release with a
graph statement that 1.7.0 does not reproduce (R5, R7), one claim false for two table rows (R6), and last-digit errors
of the Berlin quadrature (R11). R8 to R10 are wording; R10 is required.

| File | sha256 reviewed |
|---|---|
| `site/articles/qa-why-bonds-form.html` | `59c64f6f0f09cfdb220c5655ed1b9ef0c1b9cd382808744b2f23746322a20e21` |
| `build/handoff/entries/qa-why-bonds-form.json` | `6a6df08e05039dd34101b713179b5f405c96d2aac06a6eb4ead9bf2cc2a377e4` |
| `build/handoff/bonds-fg-2026-12-04/bonds.py` | `e2fc85a72de41e295e1817dec40e3269f633e9faba7bd6831a136ac16e2be543` |
| `build/handoff/bonds-fg-2026-12-04/maps.py` | `8a0456be93882cd0a35f6a7fdaae2879355049501e3a32726f1218551c26d4d7` |
| `build/handoff/bonds-fg-2026-12-04/page1.py` | `51c3cb89587676885b7c3fcd2e68869f87fb780bde42a72f637f1a9beb9091ac` |
| `build/handoff/bonds-fg-2026-12-04/text1.py` | `7ba6098d8fbfc2d915808be370bdca4ba9eeaea404efa79513039b35f846d22b` |
| `build/handoff/bonds-fg-2026-12-04/common.py` | `60cbcd8f729906b791c8c9042c1553eefd201261ef3ecf2290951c365f00a344` |
| `site/assets/qa-why-bonds-form/h2p-fix.png` | `89599cf3eafa73e5ddfb1d4dc1eb94dbdad2752f66989fb5b546f042399b09b0` |
| `site/assets/qa-why-bonds-form/h2p-opt.png` | `59085fdec05c5f101fb40d7648a40e01f5771018678729f54ada1491a7a629c2` |
| `site/assets/qa-why-bonds-form/h2p-big.png` | `c0108b60e7a1750eed38f9fc88c284f7541be3212ebe860a11be2d3f7cb99428` |
| `site/assets/qa-why-bonds-form/h2-fix.png` | `57842d485da79dfaa126f442cfad7892fab536ce5b8e4652acdd979e1699af9c` |
| `site/assets/qa-why-bonds-form/h2-opt.png` | `61ae535157be3545c19916fb067abf8f3548ce47844fcaf4f7e05e01aaf9c5e1` |
| `site/assets/qa-why-bonds-form/h2-big.png` | `0467e7e6a4a3af310ae5465e66dac04a4308cc66c027089cc5cdb8fb54bba458` |

## 1. What was checked and agrees

| Item | How | Result |
|---|---|---|
| Hellmann-Feynman steps and force formula, Berlin f and force, coordinate scaling, virial relations, integral forms, power-law signs, density split, scaled-family energy | by hand | correct |
| Energy table, 6 rows, all columns | own code: exact Slater 1s formulas for H2+, a different 22-Gaussian 1s for H2, PySCF 2.15.0 for aug-cc-pVTZ, own minimisation | agrees to the printed digits (H2+ optimised E: -0.58651 with exact 1s against -0.58650 with the page's 16 Gaussians) |
| Force table | own five-point slopes and own prolate-spheroidal quadrature of the field | agrees within 1e-4 |
| Four corners, two paths, interference table | exact Slater formulas | agrees |
| Sign changes of Delta T, Delta V; H2 minimum of Delta T | own root finding | 2.702, 3.664, 1.840, 2.380; -0.12992 at 2.903. "3.67" should read 3.66 (see R3) |
| N(H), G(H), T/2, first moments | own quadrature over the half space z > 0 | agree |
| Basins, bond-point density and Laplacian, forces at the nucleus | libqtaim 1.7.0 built from tag v1.7.0, on the page's wfn files | N, G, rho, Laplacian, moments, forces agree |
| Exponent curve (below 1 at long range, united-atom limits) | own minimisation down to R = 0.1 | agrees |
| Bader 1990, section 7.5 | local copy | the H2 sequence of part 4 and the Feynman proposal are there; section 6.3 concerns atomic energies |
| Citations (Feynman, Slater, Berlin, Ruedenberg 1962, Feinberg and Ruedenberg, Schmidt et al., Nordholm and Bacskay, Levine and Head-Gordon) | Crossref records; abstracts of the 2014 and 2020 articles | volume, page and year correct; the two summaries in part 7 match the abstracts. Hellmann's book has no record checked here |
| Page mechanics | `xml.etree.ElementTree`; preview build of a tree copy; Chromium at 1000 and 500 px | parses; no "!", backtick or `mathvariant`; SVG colours are `#rrggbb` or `none`; headings are title-cased by the build; no page overflow; five wide tables scroll at 500 px |

## 2. Required changes (generators in `build/handoff/bonds-fg-2026-12-04/`; then rerun)

Each "Old" string occurs exactly once in the named file. The generators were not run after editing.

### R1 (`text1.py`)

The lede states the answer and asks nothing; openings are neutral questions.

Old:

````
<p class="lede">A bond forms because the molecule has a lower energy than the separated atoms, and the nuclei are pulled together until the force on them vanishes. Two exact theorems describe that state: the force on a nucleus is the classical electric force of the nuclei and of the electron density (Hellmann and Feynman), and the kinetic and potential energies are fixed by the energy curve and its slope (the virial theorem in the form Slater gave it). A third line of work, developed by Klaus Ruedenberg, asks how the variation principle arrives at the lower energy, and finds in H₂⁺ and H₂ that sharing an electron between atoms lowers its kinetic energy and thereby lets the orbitals contract. These answer different questions. This page derives the two theorems, computes everything for H₂⁺ and H₂, and states what each argument can and cannot decide.</p>
````

New:

````
<p class="lede">A molecule exists where its energy has a minimum below that of the separated atoms, and there the force on every nucleus vanishes. The Hellmann–Feynman theorem and the virial theorem in the form Slater gave it hold exactly for that state, and Klaus Ruedenberg’s analysis asks how the variation principle arrives at the lower energy. What does each of the three decide about why a bond forms, and what do they give for H₂⁺ and H₂?</p>
````

### R2 (`text1.py`)

False as written. Residual over R = 0.8 to 20: H2+ from -0.0102 to +0.0001; H2 from -0.0210 to -0.0008; two free atoms -0.0010. At the minima -0.0009 and -0.0040. The generator should compute the quoted values from bonds.json rather than type them.

Old:

````
is small and nearly constant for the large basis (the same residual is present in the free atom), and is large when the exponent is frozen.
````

New:

````
is small for the large basis at these minima (the free hydrogen atom in that basis already leaves −0.0005, and the residual changes with R, reaching −0.010 in H₂⁺ and −0.021 in H₂ at R = 0.8 bohr), and is large when the exponent is frozen.
````

### R6 (`text1.py`)

False for two of the six rows: G(H) = 0.191 against 0.25 (H2+, zeta = 1) and 0.408 against 0.5 (H2).

Old:

````
Forming the bond raises the kinetic energy of each atom at equilibrium and leaves the population of each atom unchanged by symmetry; what changes is how the density is arranged inside the basin.
````

New:

````
With the scaled and the large basis, each atom has a higher kinetic energy at equilibrium than in the separated system (with frozen orbitals it is lower); the population of each atom is unchanged by symmetry, and what changes is how the density is arranged inside the basin.
````

### R7a (`text1.py`)

The maxima of a Gaussian density need not sit on the nuclei; own search along the axis.

Old:

````
In both molecules the density has two maxima at the nuclei and one bond critical point between them;
````

New:

````
In both molecules the density has a maximum at or close to each nucleus (0.027 and 0.029 bohr inside the protons in the large-basis H₂⁺ and H₂, less than 0.0005 bohr in the 1s models) and one bond critical point between them;
````

### R8 (`text1.py`)

The optimised model misses by more (-0.0863, -0.0642) than the frozen one (-0.0553, -0.0595).

Old:

````
With frozen 1s orbitals at their own energy minimum the electrostatic force is still far from zero: that density is not good enough for the theorem, although its energy curve has a minimum there.
````

New:

````
With 1s orbitals, frozen or optimised, the electrostatic force at the model’s own energy minimum is still far from zero: those densities are not good enough for the theorem, although the energy curves have minima there.
````

### R9 (`text1.py`)

A proposal in 1939, as Bader (7.5.2) also words it.

Old:

````
and Feynman’s paper explained that same long-range force as each nucleus being drawn toward its own distorted electron cloud.
````

New:

````
and Feynman’s paper proposed that the same long-range force is each nucleus being drawn toward its own distorted electron cloud.
````

### R10 (`page1.py`)

Sign and units undefined; the values are -integral of (z-Z) rho, as in the header.

Old:

````
'atomic first moment, z of the right atom'
````

New:

````
'atomic first moment −∫(z − Z) ρ dτ of the right atom, atomic units'
````

### R4 (`maps.py`)

The reference atom (16 Gaussians at zeta = 1) has T = 0.5000015 but -E = 0.4999991; the difference 2.4e-6 per atom, times 18 bohr, is the whole mismatch the page prints. Use the virial value of the reference atom.

Old:

````
return s['T']-B['atom'][k]['T']
````

New:

````
return s['T']+B['atom'][k]['E']
````

### R3 (`page1.py`, `text1.py`): the minimum of Delta T in H2+

"Delta T reaches its minimum -0.0635 hartree near R = 4.25 bohr" is the lowest point of the plotting grid (spacing
0.25 bohr). The minimum is **-0.0636 at R = 4.34**. Replace `ext(rows,k)` by a bounded minimisation of
`solve(R, sys, 'big')['T'] - atom T`, and compute the sign changes by root finding instead of linear interpolation
(expected: 2.70, 3.66, 1.84, 2.38; minima -0.0636 at 4.34 and -0.1299 at 2.90).

### R4, expected values

After the change in `maps.py`, rerun it. Expected: H2+ left side -0.17329, quadrature -0.17329; H2 -0.21161 and
-0.21161 (check: own run with the exact Slater atom gives -0.173297 and -0.173297). Rows `intV` use their own reference
and are not printed.

### R5 (`common.py`, `maps.py`, `page1.py`, `text1.py`): rerun the library results with 1.7.0

The page cites libqtaim 1.5.0; the release is 1.7.0, which fixes faults of earlier releases in the critical-point search
and the loader.

- `common.py`: load `libqtaim.so.1.7.0`. In `maps.py`, pass `None` as the last argument of
  `qtaim_eval_maxwell_fields_batch` (`u.ctypes.data` makes 1.7.0 return -8 for the three H2 files, whose occupations are
  fractional, and leaves the output arrays unset; the script stores `rc` and does not test it). Assert `r == 0`.
- Replace "1.5.0" by the version the script reads, in the table caption (`page1.py`) and the computation note
  (`text1.py`).
- Table values that change (basins 48 x 96 x 100, as the script): L(H) = 1.2e-9, 4.4e-8, -1.0e-7, -4.3e-8, -8.2e-8,
  -3.7e-8; sum N(Omega) - N = -1.1e-7, -4.4e-8, -5.1e-7, 4.1e-9, 1.1e-7, -8.5e-8 (rows in table order). All other
  entries of the two libqtaim tables are unchanged. `qtaim_integrate_basins` returned 0 for all six.

### R7 (`page1.py`, caption of the libqtaim table): the graph statement

"Every case has two (3,-3) points, one (3,-1) point, no ring or cage, and one bond path" does not hold under 1.7.0.
On the same files:

| file | (3,-3), (3,-1), (3,+1), (3,+3) | additional points, all on the axis |
|---|---|---|
| the four 1s models | 2, 1, 0, 0 | none |
| H2+ large | 4, 1, 0, 0 | maxima at z = +-8.35, rho = 6.4e-10 |
| H2 large | 2, 1, 2, 2 | cages at +-8.79, rho = 1.8e-10; rings at +-9.64, rho = 3.1e-10 |

Gradient and eigenvalues of these points were rechecked with the library's density evaluation. They belong to the tail
of the Gaussian basis; for H2+ the counts give n - b + r - c = 3, so that list is also incomplete. New caption
sentence (counts from the script, not typed):

```
The four 1s densities have two (3,−3) points and one (3,−1) point. The large-basis densities have in addition points of density below 1 × 10⁻⁹ about 8 to 10 bohr from the midpoint, artefacts of the tail of the Gaussian basis (two further maxima in H₂⁺, where the list found is incomplete; two ring and two cage points in H₂). Every case has one bond path between the nuclear maxima.
```

The statement under the H2 maps ("two atoms joined by one bond path") remains true of the part of the graph shown.

### R11 (`maps.py`): the Berlin partition

The point-wise split `f > 0` on an atom-centred grid is not converged in the last printed digit. With a
prolate-spheroidal quadrature whose intervals end on f = 0 (stable to 1e-6 under refinement), on the page's own
wavefunctions:

| row | binding | antibinding | net, molecule | electrons, molecule / atoms | net, atoms |
|---|---|---|---|---|---|
| H2+ zeta = 1 | 0.2943 | -0.1887 | -0.0553 | 0.647 / 0.584 | -0.0906 |
| H2+ optimised | **0.4520** | **-0.2891** | -0.0863 | 0.647 / 0.595 | -0.1541 |
| H2+ large | 0.4918 | **-0.2434** | -0.0017 | 0.724 / 0.595 (check 3rd digit: 0.7235) | -0.1549 |
| H2 zeta = 1 | **0.6884** | **-0.3885** | -0.0595 | 1.290 / 1.203 | -0.1266 |
| H2 optimised | **0.9728** | -0.5482 | -0.0642 | 1.295 / 1.210 | -0.2224 |
| H2 large | **1.0175** | -0.5154 | -0.0052 (-0.00525) | **1.345 / 1.210** | -0.2371 |

Integrate each region up to its boundary and print what the generator gets.

## 3. Optional

- Entry title: "Why Do Chemical Bonds Form?" (the cards use Title Case).
- Part 9, fourth item, covers H2, for which the page shows no comparison at one separation. At R = 1.430 bohr, frozen
  orbitals give Delta T = -0.168, Delta V = +0.059, optimised ones +0.148 and -0.296 (own values); the generator could
  add this sentence.
- At 500 px the 900-unit figures are scaled to about half and their labels are hard to read; two stacked panels or
  larger type would help.
- The lede now removed said the page "computes everything for H2+ and H2"; parts 5 and 6 treat H2+ only.
