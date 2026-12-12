# Review: research-lih-rocksalt

**Verdict: passed.** (4 December 2026, after the changes below were applied. The first pass said "changes required".)

Passed page: `site/articles/research-lih-rocksalt.html`, sha256
`dafdaeb5fee21f7fd3744f9d1130c75306ba8c8c0a6fe916a5fff94440cdd979` (untracked; repository HEAD ab4bfc6; preview built
with rfwb 6af3420, 0 problems). First pass reviewed sha256 `91c9711d144afc70a80d4dd1b14efe2e66876a274ab82d90f9eb504214a36266`,
kept with its generator in `build/handoff/lih-solid/reviewed/`. The reviewer did not write the page.

## Second pass: the differences only

Compared `page.py`, `figs.py`, the page text and the plane figure's TikZ source with the reviewed copies.

- R1 to R6 are applied, as are recommendations 1 to 5. `data.json` equals the one I regenerated in the first pass.
- One difference from my text, and the page is right: N(Li) at k=6 prints 2.1446 (run value 2.1446489). My 2.1447 in
  R4 was a rounding error.
- Gatti 2005: the new sentence and reference agree with the passage and Fig. 2 caption I read.
- arXiv:2203.15472: authors, title, neural-network quantum Monte Carlo, grid Bader analysis and charges of ±0.67
  agree with its text and Supplementary Note 6.
- The new sentences on Binnie (zero-point correction), Paier's Table IV (CP2K and GAUSSIAN values), K(Ω), the closure
  sums, the withdrawn model crystals and unpublished scripts agree with their sources.
- Figure 2: the cage-point legend entry is gone and nothing else in its TikZ source changed. The page XML parses; no
  `!`, backticks, bold `mathvariant`, `rgb(` or private paths; links unchanged.
- `site.json` still has no entry for the slug, and the entry file says `awaiting_review`; I changed neither.

## Further checks recorded

- Re-derivations: with G = ½∑|∇ψ|² and K = −¼∑(ψ*∇²ψ + c.c.), ∇²|ψ|² = ψ*∇²ψ + c.c. + 2|∇ψ|² gives
  K − G = −¼∇²ρ, so L(Ω) = K(Ω) − G(Ω). T³ has Euler characteristic 0, so n − b + r − c = 0. Conventional-cell
  Wyckoff multiplicities divided by 4 give the per-primitive-cell counts (24 → 6, 48 → 12, 8 → 2, 32 → 8). Li–H paths
  have length a/2 = 3.8588 and H–H paths a/√2 = 5.4572 bohr; V cell = a³/4 = 114.9195 bohr³.
- The fit's conversion 29421.0157 GPa per hartree/bohr³ agrees with E_h/a_0³ from CODATA values.
- Notation: L(Ω) is set as a plain italic `<mi>L</mi>`, not calligraphic, as on `lchem` and `bo-spine`.
- Surface corroboration: critic2's own grid integral of ∇²ρ over each atom (−4 L) reaches 9e-5 for Yu–Trinkle at
  n=256; it is not monotonic over the four grids.
- Regeneration: the current `page.py`, run into scratch, reproduces the passed page and `data.json` byte for byte.
- The 500 px render was made on the first-pass page and not repeated (the changes are text, one table column fewer
  and one legend entry fewer).
- Figure labels are 9.5 to 12 bp in the TikZ sources; at 335 px display width they come to roughly 4 to 6 px, smallest
  in Figure 3. `reviews/figures-tikz-2026-12-04.md` classes its small-label finding (8.6 at 700 px) as recommended,
  not blocking; the same class is used here. Larger Figure 3 labels or stacked panels are recommended.
- Open minor item: the Binnie title in the reference list omits the paper's subtitle ("benchmarks from quantum Monte
  Carlo and quantum chemistry").
- Self-containedness: the method, basis pruning, reference density and tables are stated on the page; scripts and
  wavefunctions are unpublished, and the page now says so.
- Reviewer scripts: `/run/media/ecbrown/ssd4t/ecbrown/scratch/lih/review-scripts/`; texts read:
  `.../scratch/lih/lit-review/`. The critic2 outputs are in `review-scripts/out/`.

The sections below are the record of the first pass. Their "required" items are now resolved.

## First pass: required changes (resolved)

### R1. Prior report of H–H bond paths in crystalline LiH is missing

C. Gatti, "Chemical bonding in crystals: new directions", Z. Kristallogr. 220, 399–457 (2005), Fig. 2 and the adjoining
text, shows bond paths joining the hydride ions of crystalline LiH in addition to the Li–H paths. I read that passage
(copy: `/run/media/ecbrown/ssd4t/ecbrown/scratch/lih/lit-review/gatti2005.txt`). The page presents its H–H paths with
no reference to this.

In section 5, replace

    without a claim about an energetic H–H interaction.</p>

with

    without a claim about an energetic H–H interaction. Such anion–anion paths in crystalline LiH have been reported before: Gatti’s review of chemical bonding in crystals shows them in the (001) plane, in addition to the Li–H paths (its Fig. 2). The passage read gives no densities at those points, so no numerical comparison is made.</p>

In the reference list, insert before the Bader entry:

    <li>C. Gatti, “Chemical bonding in crystals: new directions”, Z. Kristallogr. 220, 399–457 (2005) <span class="tag">[read]</span> (Fig. 2 and the passage on anion–anion bond paths in LiH).</li>

### R2. Figure 2 legend lists a cage point that the plane does not contain

The (001) plane holds no cage point (they sit at (1/4, 1/4, 1/4)). The legend entry "cage point" is a white circle,
the same symbol the figure uses for the H nuclei, so a reader will take the H nuclei for cages. In
`build/handoff/lih-solid/figs.py`, function `plane_figure`, delete the legend item `, ('dot', 'white', 'cage point')`,
then rerun `figs.py pbe_qz_k4_a4.0840 plane` and `page.py`.

### R3. Author order of the basis-set reference is wrong

Crossref record of doi 10.1002/jcc.26013. Replace

    D. Vilela Oliveira, M. F. Peintinger, J. Laun and T. Bredow, J. Comput. Chem. 40, 2364 (2019)

with

    D. Vilela Oliveira, J. Laun, M. F. Peintinger and T. Bredow, J. Comput. Chem. 40, 2364 (2019)

### R4. k-mesh convergence of the reference basis is understated

N(Li) in the reference basis is 2.14282 at k=4 and 2.14465 at k=6 (a change five times that of pob-TZVP-rev2 over the
same step), and there is no k=8 run in that basis. Section 1 quotes 2.1428 and section 11 does not mention this.
ρ at the H–H bond point also moves from 0.009365 to 0.009434 and at the cage from 0.006605 to 0.006740.

In section 1, replace

    The quadrature error is orders of magnitude smaller than the basis dependence.

with

    The quadrature error is orders of magnitude smaller than the basis dependence. The reference value also depends on the k mesh in the third decimal: N(Li) is 2.1428 at k=4 and 2.1447 at k=6, and no k=8 calculation was made in that basis.

(Resolved: the page prints 2.1446, which is correct; the 2.1447 above was my rounding error.)

In section 11, insert before `<li>HF energies oscillate`:

    <li>In the reference basis N(Li) rises by 0.0018 from k=4 to k=6, and no k=8 calculation was made in that basis; the later decimals quoted for the k=4 density are properties of that mesh.</li>

### R5. Section 6: say what the closure sums test, and that K is derived

In `basins.py`, K(Ω) is computed as G(Ω) + L(Ω). The sums ∑N, ∑V, ∑G (and ∑L, which vanishes over a periodic cell)
close for any partition that fills the cell.

Replace

    in a crystal no isodensity cut is needed.</p>

with

    in a crystal no isodensity cut is needed. K(Ω) in the table is obtained as G(Ω) + L(Ω), not by a separate integration. The sums over both atoms close for any partition that fills the cell, so they test the quadrature, not the surfaces; the tests of the surfaces are L(Ω) of each atom and the critic2 comparison of section 8.</p>

### R6. Dangling reference and uneven digits

- Section 6: replace `sampled on the same 200 random rays` with `sampled on 200 random rays per atom` (no 200 rays are
  introduced earlier).
- Section 1: replace `charges +0.857 and −0.8572.` with `charges +0.8572 and −0.8572.`

## Recommended (not required)

1. Section 2 table: the column "HF k=6" is empty in every row. Remove it (`page.py`, the HF k tuple and header).
2. Section 10: state what the withdrawn crystals are, matching `site/audit-notices.json`. Replace
   `Those model crystals are not used or compared here.` with
   `Those model crystals have hand-chosen Gaussian exponents and on-site energies; they are not ab initio solutions, their charges and critical-point counts say nothing about LiH, and they are not used or compared here.`
3. Section 11: one literature number can be quoted. Replace the last item with
   `<li>No comparable all-electron mean-field QTAIM charges for crystalline LiH were verified against a primary text. A neural-network quantum Monte Carlo preprint (X. Li, Z. Li and J. Chen, arXiv:2203.15472) reports Bader charges of ±0.67 from a grid analysis; method and density differ from this page, and the difference is not explained.</li>`
   and add the matching reference tagged `[read]` (copy: `.../scratch/lih/lit-review/arxiv2203.15472.txt`).
4. Section 2: Paier's Table IV gives −8.064545 for CP2K and −8.064543 for GAUSSIAN; the page quotes the former without
   saying so. Binnie and coworkers correct their calculated bulk values for zero-point energy before comparing with
   their experimental row.
5. The page's research code and wavefunctions are in ignored or off-repository places; `data.json` is the only
   published provenance. Say so, or publish the scripts.

## Independent checks

My evaluator contracts the saved full-mesh density matrices with PySCF 2.15.0 `pbc_eval_gto`; it uses none of
`density.py`, `blochao.c`, natural orbitals or time-reversal reduction. Scripts and outputs:
`/run/media/ecbrown/ssd4t/ecbrown/scratch/lih/review-scripts/`.

| Item | Result |
|---|---|
| Electrons, kinetic energy, min eig S (reference) | 4.000000000000005; 8.029826459777727 Ha; 3.9276e-5. Match |
| Author's n=128 cube against my evaluator, 6004 points | largest difference 1.3e-10. Match |
| Periodic local extrema on the 96–256 cubes | 2 maxima (Li, H), 2 minima (cages, 0.0066049) on each; no non-nuclear maximum |
| Newton at six orbit representatives (positions, ρ, Hessian) | all match section 4; Li–H point 1.62034 / 2.23848 bohr |
| 400 random Newton starts | 345 converged to 12 bond, 12 ring, 2 cage points and nothing else (maxima are not reached from random starts; see the cube test) |
| pob-TZVP-rev2 k=6 body diagonal | the three points reproduced (0.007766, 0.007621, 0.007378) |
| critic2 rerun (author's Linux build in `.../scratch/lih/critic2-build/src/critic2`; the one under `~/src/critic2/build` is not a Linux binary) on the four cubes | all populations and volumes of the section 8 table reproduced; counts 2, 12, 12, 2, Morse sum 0; H–H bond paths found |
| Extrapolation of ΔN(H) to zero spacing | Yu–Trinkle: within 7e-5 of zero (linear or quadratic fits). Henkelman: scattered, within 6e-4. Supports "approaches the same populations" |
| Poincaré–Hopf, 23 densities | sum 0; each has 6 Li–H and 6 H–H bond paths; no missing symmetry images |
| Closure over 18 basin files | 3.1e-5, 0.00410 bohr³, 2.2e-5 Ha, 1.4e-5 Ha, as stated |
| L(Ω), reference level 2 | Li 2.8e-6, H −8.2e-7 (read from the run file; not re-integrated by me) |
| Basis range and k mesh | N(Li) 2.09874 to 2.14649 at PBE k=4, spread 0.048; k changes as listed |
| Birch–Murnaghan fits, refitted by a different parametrisation from the raw SCF files | all five a0, B0, B0′, rms reproduced |
| `collect.py` against `all.json`; `page.py` rerun into scratch | identical; page and `data.json` regenerate byte for byte |
| Overestimate by quadrature nodes on body diagonals (section 6, no saved run found) | arithmetic with Lebedev weights and the saved radii gives about +20 % (194) and +9 % (434) in V(Li); "grossly" is fair |

### Own cubes for four further densities

The page's critic2 check covers only the reference density. I wrote my own cubes (my evaluator, cubic symmetry used to
fill the grid) and integrated them with critic2 Yu–Trinkle. N(Li):

| density (k=4 unless stated) | page | n=128 | n=192 | difference at 128, 192 | linear extrapolation minus page |
|---|---|---|---|---|---|
| PBE pob-TZVP-rev2 (low end of range) | 2.09874 | 2.09939 | 2.09913 | 6.5e-4, 3.9e-4 | −1.3e-4 |
| PBE def2-QZVP pruned 0.15 (high end) | 2.14649 | 2.14742 | 2.14709 | 9.3e-4, 6.0e-4 | −0.6e-4 |
| PBE def2-QZVP pruned 0.10, k=6 | 2.14465 | 2.14551 | 2.14519 | 8.6e-4, 5.4e-4 | −1.0e-4 |
| HF def2-QZVP pruned 0.10 | 2.10776 | 2.10849 | 2.10821 | 7.2e-4, 4.5e-4 | −1.1e-4 |

(Reference density for comparison: 8.4e-4 at 128, 5.3e-4 at 192.) Both ends of the basis range, the k=6 shift and the
HF value are confirmed to about 1e-4.


Not repeated by me: the SCF runs, the density-fitting runs, the ray-method basin integrals, the Lebedev and
star-shapedness runs (their saved files agree with the page). The mathematics on the page (periodic density, G,
Poincaré–Hopf on T³, L = K − G, Gaussian cusp remark, virial caveat) is correct as stated.

## Density-fitting caveats

The page's table agrees with `dftest.json`: the universal JK set lowers the quadruple-zeta HF energy by 8.2 mHa and
raises T by 50 mHa; the even-tempered set agrees with a larger one to 2.4e-5 Ha (HF) and 1.8e-6 Ha (PBE) at k=2.
The check was made at k=2 and for the reference basis only; the 52-function set (smallest overlap eigenvalue 2e-6) was
not separately tested. HF differences from Paier's value also contain this fitting error, at the 1e-5 level.

## Citations

| Source | Checked |
|---|---|
| arXiv:0908.1340 | fetched; 4.084 Å, −8.064545 (CP2K column), a0 4.105 Å, B0 32.34 GPa confirmed |
| arXiv:1007.3687 | fetched; Table I "Experiment 4.061(1)" confirmed; no temperature or isotope found there |
| arXiv:cond-mat/0609189 | fetched; PW91, PAW, frozen core, a = 4.02 Å (their experimental value 4.09 Å) |
| PBE, def2, PySCF, critic2, Yu–Trinkle, Henkelman records | Crossref agrees on volume, page and year |
| pob-rev2 record | author order was wrong (R3, resolved) |
| Bader 1990 | book record, not checked |

## Literature on QTAIM of crystalline LiH

- Gatti 2005 (read): H–H bond paths in LiH (R1).
- arXiv:2203.15472 (read): Bader charges ±0.67 from quantum Monte Carlo densities on a grid.
- arXiv:2505.04256 (read): Bader charges ±0.72 for LiH at 250 GPa, not comparable.
- Search snippets only, not verified and not to be cited: other statements of hydride–hydride bond points in solid
  LiH; The RSC and ResearchGate pages refused automated fetches.
- I found no source for the full set (2, 12, 12, 2), for basin volumes, or contradicting this page.

## libqtaim statement and withdrawn model crystals

Confirmed in `include/QTAIM.h` section 9 and `src/qtaim_sym_crystal.c`: three constructors, all build model densities;
`qtaim_crystal_from_caveman` picks BCC Li for one atom and rock-salt LiH otherwise. No host input path for a periodic
Gaussian density exists (the plugin table returns a molecular `qtaim_wfn`). Outside this page: the header still calls
these "self-consistent" constructors, against the audit notice.

## House rules, XML, rendering

- XML parses (head, body, whole file, inline SVG); no `!`, no backticks, no `mathvariant="bold"`, no `rgb(`; SVG
  colours are six-digit hex; no duplicate ids; links are relative; no external requests; no private paths in the page,
  figures or `data.json`. The opening is a neutral question; nobody is quoted.
- Preview built in a scratch copy with `build/handoff/entries/research-lih-rocksalt.json`: 0 problems. `site.json` has
  no entry for the slug yet.
- At a 500 px window (485 px client) the document does not overflow. Wide tables scroll inside their wrappers; their
  captions scroll with them and are cut off until scrolled. Figures scale to 335 px and their labels, Figure 3's
  especially, are very small. Both follow the site styles and do not block.

2026-12-05: references to the spine page follow its new title, "Bader's atoms and Schwinger's action principle".
Checked independently (reviews/site-retitle-2026-12-05.md).

## Realignment (2026-12-11)

**Quick diff check: fresh Claude Sonnet 5.5 agent, low effort, 2026-12-11, PASS.** The realignment of this page is mechanical (names, terms and spellings only; no claim, number, equation, opening or framing changed), so it gets a quick check and not a full review. The agent was given only the old page, the new page, the word diff, the Writing and The site sections of AGENTS.md, the glossary and the standards table, and it confirmed four things: the diff changes no claim, number, equation, opening or framing; names follow the standard; spelling is American; the build log ends with 0 problems and the page parses as XML. The status is left for the coordinator to set at merge.

Changes: "QTAIM" became "AIM" in the title, the h1, two sentences of the text and the footer ("libqtaim" is the library and stays); British spellings became American (analyzed, canceling, centered, neighboring, neighbors, optimized, unsymmetrized). Fifteen hunks in all; the opening, every number, equation, table, figure and citation are unchanged.

- **Author's self-checks:** the page parses as XML; the preview build reports 0 problems; comparison with the page at 56981f8: numeric tokens removed: none; numeric tokens added:   none; <svg> spans: identical (3); <script> spans: identical (0); <style> spans: identical (0); <code> spans: identical (2); <math> spans: identical (7); XML parse: ok; forbidden strings: none.
- **sha256 of the realigned page (the copy the agent checked):** `9675c861083aa8bfbe4b765a946c76267c2d85479add2a238cdaa4c7a497c5e3`.
- **Generator:** the earlier record names the research-code generator (page.py, figs.py in build/handoff/lih-solid). The page now differs from its output; the next regeneration would undo these edits unless they are made there too.
- **For site.json:** none; the title and the card agree with the page.
