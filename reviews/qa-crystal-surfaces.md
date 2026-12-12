# Review: qa-crystal-surfaces

**Verdict: passed.** (4 December 2026, third pass.) Passed page `site/articles/qa-crystal-surfaces.html`, sha256
`0a6434a7c8ac4d82f6d3788bde3461c35b6094b56a82eb580560ee114743304d` (untracked). The reviewer did not write the page
and did not edit it.

## Third pass: the differences only

Compared with `build/handoff/qa-crystal/reviewed2/` (sha256 `3842d71b...`). The only changes in the page text are S1,
S2 and recommendations 1 to 3 of the second pass, each as intended; the SVG figures in the page are unchanged.
`page.py`, run with its outputs redirected to scratch, reproduces the page and `data.json` byte for byte. The fragment
parses inside a wrapper element; no "!" or backticks. Recommendation 4 (turn the view of Figure 2) was not done and
does not block; the example offered under recommendation 1 is not on the page, which states the point without it.
Bader's 1990 book record remains unverified by me. The 1000 and 500 px renders were made on the second-pass page and
not repeated (text changes only).

---

# Record of the second pass

Page sha256 `3842d71be921a0ed9347ed14aa29b9bba46d14349a3ce6ebb84b04a915d671ab`. R1 to R6 and the recommendations of the
first pass were applied; the condition C argument held and both examples reproduced. Verdict then: changes required
(S1, S2), now resolved.

## Second pass: required changes (resolved)

### S1. "Cells computed below" now includes the counterexamples

Section 5 computes a ring line with one basin round it, and a basin that is not a polyhedron. Both sentences below
were meant for lithium hydride (the first follows my own first-pass wording). Replace

    In the cells computed below several basins meet along each edge and at each corner.

with

    In the lithium hydride cells computed below several basins meet along each edge and at each corner.

and in section 1 replace

    In the example computed here they are curved cells

with

    In the lithium hydride densities computed here they are curved cells

### S2. Where the tolerance differences are largest

The numbers are right (largest difference 3.3×10⁻⁹ bohr, largest fraction 0.00278 %), but the parenthesis is not. The
largest fraction is at the width 8.4×10⁻⁶; the two smallest widths (2.2×10⁻⁶ and 6.2×10⁻⁷) are identical at the two
tolerances. In `page.py` (the `toltext` line) delete

     (the largest fraction at the smallest widths)

## Second pass: recommended

1. Section 5, after "no edge is free.": add " The argument concerns ring lines on the rim of a surface. A ring line at
   which no surface arrives, lying inside a single basin, is not excluded by A, B and C." I computed one:
   ρ = 4 + cos x + cos y + cos z − 0.8 exp{12 [cos(x−1.5) + cos(y−1.2) + cos(z−1) − 3]} has per cell 1 maximum,
   3 bond, 4 ring and 2 cage points; every bond path ends at two different copies, and all 36 sampled uphill paths round
   the ring point (1.679, 1.376, 1.165) end at one copy of the maximum, with no bond point among them. If the example
   itself goes on the page, put it in `counter.py`.
2. Section 5: replace "in the plane in which ρ rises" with "on the surface of points flowing out of it, along which ρ
   rises" (the circle has to lie on that surface, to which the plane is only tangent).
3. Section 1: replace "Both lithium hydride densities computed here satisfy it." with "Both lithium
   hydride densities whose cells are traced here satisfy it." Condition C was not examined for the compression series.
4. Figure 2: the new bond point and a back-face bond point project almost on top of each other; turn the view a few
   degrees.

## Second pass: what was checked

**Diff** against `build/handoff/qa-crystal/reviewed/` (page text, `axis.py`, `cells.py`, `figs.py`, new `counter.py`).
`page.py`, run with its two outputs redirected to scratch, reproduces the page and `data.json` byte for byte.

**Condition C argument.** Sound, for ring lines on the rim of a surface. Under B the circle on the outflowing surface
meets finitely many connecting orbits to bond points; the basin is constant between them; transversality makes the two
sides of each follow the two halves of that bond path; under C these are different copies, so one mark is impossible
and any mark forces two arcs and two marks. Cases tried against it: the same copy of a bond point reached twice (two
sheets, the basin changes and changes back); halves reaching two copies of one nucleus (counted as different, and the
basins around are then different copies); no mark at all (not on a rim; this is recommendation 1). The use of B is
essential and stated. Necessity of C is correctly left open.

**Flap example** (my `ex.py`, `ce.py`, `ce3.py`; SciPy DOP853, own Newton search): counts (1,4,5,2); the only looped
bond path is that of (1.697, 1.394, 0); both its halves reach one copy; one planar descent of that saddle ends at the
new minimum; the ring point (1.524, 1.216, 0) has one arc and one basin; the other ring lines have two or four basins.
The reduction of B to the plane is valid for this sum of a planar function and cos z. The function is positive.

**Bubble example:** counts (2,4,3,1), all nondegenerate; all 8 bond-path halves reach maxima, every pair different;
ring edges end at the cage; 90 surface paths of (1.234, 0.969, 0.799) reach one cage copy; my own incidence gives
V, E, F = 8, 12, 7 (χ = 3) and 1, 0, 1. Tangency not tested, as the page says.

**"Can a surface be terminated?"** Correct as stated: the free edge is allowed by A and B and excluded by C.

**Spike text.** κs/g = 1.003, anisotropy 5×10⁻⁵, half-angles 2.7×10⁻⁵ (spread 0.2 %) and 7.6×10⁻⁶ (0.1 %), rows 0.33
to 0.84 bohr, bracket below 0.01 %, last entry 6.2×10⁻⁷: all agree with `axis.json`, `spike.json` and my first-pass
values. The argument that the tip is a cone is sound for the isotropic cage.

**Rest.** Section, figure and contents numbering is consistent; the Zou–Bader entry is gone and Iversen is titled and
cited. No "!", backticks, bold `mathvariant`, `rgb(` or private paths; the fragment parses inside a wrapper. Preview
built from a scratch copy with 0 problems; the three new figures viewed at 1000 and 500 px, legible. Bader's 1990 book
record remains unverified by me.

---

# Record of the first pass

Page sha256 `21690af6170a71e4b869f410f265c42d6008a74d842f3e3f9cf1a5d3aea8f6a0` (copy in
`build/handoff/qa-crystal/reviewed/`). Verdict then: changes required. Its required items are resolved.

The LiH cell counts, face types, widths, spike table and compression series reproduce. Two general topological
statements are false under the stated conditions, and the spike half-angles and the quoted value of `κs/g` are biased
by an error in `axis.py`.

## First pass: required changes (resolved)

Page strings below are quoted from the raw HTML. Apply them in `build/handoff/qa-crystal/page.py` and regenerate.

### R1. Cone half-angles and `κs/g` (numerical error)

`axis.py` measures the distance `s` from the nominal point (1/4,1/4,1/4). The cage of the computed density is at
`0.2499997768 (1,1,1)` in units of `a`, 2.98×10⁻⁶ bohr short of it. The integral starts at `s = 1e-4`, where that
offset adds about 0.030 to it. With the nominal tip, minus with the true cage, ∫(κ/g − 1/s) ds over 1e-4 to 0.02 is
+0.03015. Both half-angles are therefore 3 % low, ten times the quoted spreads.

| quantity | page | with the true cage (my adaptive `quad`) |
|---|---|---|
| half-angle toward (1,1,−2) | 2.6×10⁻⁵ | 2.72×10⁻⁵ (rows 0.33 to 0.84 bohr: 2.711 to 2.719) |
| half-angle toward (−1,−1,2) | 7.4×10⁻⁶ | 7.64×10⁻⁶ (7.633 to 7.646) |
| κs/g at s = 0.001 bohr | 1.006 | 1.0029 |

Direct confirmation, with no thin-tube extrapolation from far rows: bisection with my own integrator at 0.01 bohr from
the true cage gives half-widths 2.7949×10⁻⁷ and 7.865×10⁻⁸. The corrected angles predict 2.7958×10⁻⁷ and
7.864×10⁻⁸. At 0.05 bohr: measured 1.57320×10⁻⁶ and 4.4230×10⁻⁷, predicted 1.57325×10⁻⁶ and 4.4255×10⁻⁷.

Generator fix in `axis.py`: after the `assert abs(R['first_cage_on_diagonal'] - tip) < 2e-3` line add

```python
c = tip * d
for _ in range(6):
    o = D(c[None], 2); c = c - np.linalg.solve(o['hess'][0], o['grad'][0])
assert np.linalg.norm(c - (c @ d) * d) < 1e-9
tip = float(c @ d)
```

then rerun `axis.py` and `page.py`. Expected text: 1.003, 2.7×10⁻⁵, 7.6×10⁻⁶, spreads 0.3 % and 0.2 %.

Replace, in the paragraph beginning "Does the spike end",

    At a nondegenerate cage point of this symmetry

with

    At a cage point whose Hessian is a multiple of the unit matrix, as the symmetry of this site requires (the computed density departs from that by 5 parts in 10<sup>5</sup>),

replace "between 0.3 and 0.8 bohr from the cage" with "between 0.33 and 0.84 bohr from the cage" (in `page.py`, print
two decimals), and replace

    On this evidence the tip is a cone, an extraordinarily narrow one.

with

    That the tip is a cone also follows without the numbers: near an isotropic cage point the gradient paths can be smoothly straightened into rays, and the basin is an open set that contains the axis, so it contains a cone of nonzero angle. The computation supplies the size of that angle, which is extraordinarily small.

### R2. The explanation of the accuracy of the smallest widths is wrong

The computed density keeps the threefold axis far better than the page says: the offset |∇ρ⊥|/κ on the nominal
diagonal is below 10⁻¹² bohr at every table row. What limits the last rows is the bisection bracket. My values with
brackets near 0.05 %: 2.2154×10⁻⁶ and 6.225×10⁻⁷ at 3.28 bohr (page 2.235 and 6.258, both inside the page's bracket),
7.698×10⁻⁶ and 2.164×10⁻⁶ at 3.17 bohr. The smallest entry prints as 6.2×10⁻⁷, not 6.3×10⁻⁷.

In `cells.spike` replace `(hi - lo > 1e-7 + 1e-4 * lo)` with `(hi - lo > 1e-4 * lo)`, rerun `series.py spike`, and
replace in the page

    for the widths below 10<sup>−4</sup> bohr its half-width is at most 3.0×10<sup>−8</sup> bohr.

with (generated from the new brackets)

    the brackets are narrower than 0.01 % of the width.

and delete

     The computed density carries its symmetry only to finite accuracy, so entries near or below 10<sup>−6</sup> bohr should be read as orders of magnitude.

Check after the rerun that the two tolerances still give identical brackets; if not, change that sentence to what the
run shows.

### R3. "It does not end alone" and "Several basins meet along an edge" are false under A and B

Section 4 itself allows a flap inside a single basin. Such a flap can have a free edge. Explicit example, computed:
h(x,y) = cos x + cos y − 0.8 exp{12 [cos(x−1.4) + cos(y−1.1) − 2]} has per cell one maximum, three saddles and two
minima. Both ascending paths of the new saddle (1.697, 1.394) end at the same copy of the maximum (0,0); its two descending paths
end at the new minimum and at the old one (π, π). All 24
sampled ascents around the new minimum (1.524, 1.216) end at that maximum too (one exceptional path runs to the new
saddle). The three-dimensional density ρ = const + h(x,y) + cos z is a product, with nondegenerate critical points and
no saddle-to-saddle path of the forbidden kinds. The surface of the bond point (new saddle, z = 0) ends along the ring
line through (new minimum, z = 0), where no other surface arrives and only one basin is present.

Replace

    <li><strong>Which atoms meet.</strong> Several basins meet along an edge and several at a corner. The numbers are set by the density; there is no rule such as the three films along a soap-foam edge.</li>

with

    <li><strong>Which atoms meet.</strong> In the cells computed below several basins meet along each edge and at each corner. The numbers are set by the density; there is no rule such as the three films along a soap-foam edge, and the two conditions do not even require a second basin at an edge.</li>

and replace the whole paragraph "So the answer to “where does a surface end” is: ... it does not occur in the example
below." with

    <p>So the answer to “where does a surface end” is: on its rim, made of ring lines and cage points. In the cells computed below every edge is shared with other surfaces. Conditions A and B do not require that. A surface whose two bond-path halves reach the same copy of one maximum is a flap inside a single basin, and it can have a free edge along a ring line where no other surface arrives. A surface can also have no ring point at all and close on a single cage point. Neither occurs in the examples below.</p>

### R4. V − E + F = 2 does not follow from A and B: counterexample

The page leaves this open. It can be settled. For
ρ = 4 + cos x + cos y + cos z + 0.8 exp{12 [cos(x−1.5) + cos(y−1.2) + cos(z−1) − 3]} (my `ce.py`, `ce2.py`) there are
per cell 2 maxima, 4 bond, 3 ring and 1 cage point, all nondegenerate (sum 0). Every bond-path half ends at a maximum
and every ring edge half at the cage, so no forbidden saddle-to-saddle path exists (tangency of two surfaces was not
tested numerically). All 24 sampled surface paths of the new bond point (1.234, 0.969, 0.799) end at one copy of the
cage: its surface closes on that single point and encloses the new maximum (1.368, 1.081, 0.895). The new basin has
V = 1, E = 0, F = 1. The surrounding basin has the six faces of a cube and this inner face: V = 8, E = 12, F = 7,
V − E + F = 3. A generic birth of a maximum and bond point inside a basin should produce this form (an argument, not
computed beyond this case).

If the numbers go on the page, move the computation into the generator (house rule on numbers). Replace

    Conditions A and B make the open basin a ball, but no proof that they alone make its closure one was found or is given here. For example, if both bond-path halves of a bond point led to the same copy of one nucleus, its surface would be a flap inside a single basin. So V − E + F = 2 is counted below, not assumed.

with

    The open basin is a ball already under condition A, but conditions A and B do not make its closure one. A periodic example is ρ = 4 + cos x + cos y + cos z + 0.8 exp{12 [cos(x − 1.5) + cos(y − 1.2) + cos(z − 1) − 3]}. Computed, it has per cell 2 maxima, 4 bond, 3 ring and 1 cage point, all nondegenerate, with every bond-path half ending at a maximum and every ring-line half at the cage. The surface of one bond point closes on a single copy of the cage point and encloses the second maximum. That inner basin has V = 1, E = 0, F = 1; the surrounding basin has the six faces of a cube and this inner surface, V = 8, E = 12, F = 7, so V − E + F = 3. The relation is therefore counted below, not assumed.

and in section 12 replace

    <li>No general proof that V − E + F = 2 for every basin of a Morse–Smale periodic density is given or cited here.</li>

with

    <li>V − E + F = 2 does not follow from conditions A and B (section 4). No further condition that guarantees it is given here.</li>

### R5. The short answer states more than A and B give

Replace

    Each surface belongs to one bond critical point, and its rim consists of lines that belong to ring critical points, joined at cage critical points. The atomic basins are finite curved cells that fill space: faces, edges and corners.

with

    Each surface belongs to one bond critical point, and its rim consists of lines that belong to ring critical points, joined at cage critical points, or, in a case the conditions allow, of a single cage point. The atomic basins have finite extent and fill space. In the example computed here they are curved cells with faces, edges and corners, but the two conditions alone do not make every basin such a polyhedron (section 4).

### R6. Section 2 states the bond path unconditionally

Replace

    The two uphill paths that leave the bond critical point across the surface run to two maxima and form the <em>bond path</em>.

with

    The two uphill paths that leave the bond critical point across the surface form the <em>bond path</em> when each runs to a maximum, as it does under the conditions of section 4. The two ends are usually, but not necessarily, different atoms.

## First pass: recommended (applied)

1. Section 3: "no surface runs off to infinity" is nowhere argued, and it holds under A alone. After "however thin it
   becomes." add: " Its extent is also finite: ρ rises along an uphill path, so once the path has climbed out of the
   neighbourhood of a critical point it cannot return to that point or to any periodic copy of it, and away from such
   neighbourhoods the slope is bounded below. Every gradient path therefore has bounded length."
2. Section 3: delete "A topological definition of the Wigner–Seitz cell is the subject of a paper by Zou and Bader,
   listed as a record. " and its reference. It uses an undefined term and supports nothing.
3. Section 4: B also forbids an uphill path from a bond point to a ring point. A concrete way symmetry can force a
   violation: a bond point and a ring point adjacent on a threefold axis, with ρ rising along the axis from the bond
   point, are joined by the axis itself. Neither LiH density has such a pair on (100), (110) or (111).
4. Section 6: the 192 surface paths do not test B. Replace "All 24 edge halves and all 192 sampled surface paths
   reached cage points, and" with "All 24 edge halves and all 192 sampled surface paths reached cage points, all 24
   bond-path halves reach nuclei, and", and replace "This is consistent with condition B; sampling cannot prove it."
   with "With nondegenerate critical points a forbidden saddle-to-saddle path would be one of those edge or bond-path
   halves, so this is consistent with condition B. Numerical traces cannot prove it, and tangency of two surfaces was
   not tested."
5. Section 9: replace "(a ring and a cage point together, or a bond and a ring point)" with "(a ring and a cage point
   together, a bond and a ring point, or a maximum and a bond point)"; section 10 relies on the third. Replace "At all
   six no critical point is born or destroyed:" with "The counts are the same at all six:".
6. References: add the title to Iversen et al.: “Experimental evidence for the existence of non-nuclear maxima in the
   electron-density distribution of metallic beryllium. A comparative study of the maximum entropy method and the
   multipole refinement method”, and cite it in section 10. In the Gatti tag add "Fig. 2 (LiH)", which section 7 uses.
7. Figure 1: two back-corner spikes are drawn without a cage diamond (the near-side cutoff in `cell_figure`); draw all
   eight, or say so. Figure 2: the colour boundaries between faces are visibly straighter than the traced edges
   (coarse ray mesh); add that to the caption. At 500 px the labels "(3, −3)" and so on wrap in the first table.

## First pass: what was checked

My scripts and logs: `scratch/lih/review-scripts/cs/`. They use the LiH page's
density evaluator (reviewed with that page) and nothing of this page's tracing or counting code: own Newton search,
batched adaptive DOP853 with no forced step acceptance, own incidence construction.

**Cells** (`topo.py`, both densities at 4.084 Å). Counts (2,12,12,2) and (2,12,20,10). All 24 bond-path halves end at
maxima, each bond at two distinct images; all 24 and 40 edge halves end at cages; three basins surround every ring.
Each of the 36 and 60 transitions on the ring circles was bisected and its orbit passes closest to the expected bond
translate (worst distance 0.10 and 0.21 bohr between stored step points; weak eigenvalue ratios in the flat region).
All 120 sampled surface paths per density end at cages. Every edge borders two faces of the basin and every face has
one closed rim.

| basin | V | E | F | χ | faces (across, edges) |
|---|---|---|---|---|---|
| ref. Li | 8 | 12 | 6 | 2 | 6 H (4) |
| ref. H | 8 | 24 | 18 | 2 | 6 Li (4), 12 H (2) |
| pob Li | 8 | 12 | 6 | 2 | 6 H (4) |
| pob H | 32 | 48 | 18 | 2 | 6 Li (4), 12 H (6) |

Corner degrees, 8 basins (4 Li, 4 H) at each reference cage, two neighbouring Li basins sharing exactly two corners and
no edge in the reference density and nothing in pob, new pob cages bordering 1 Li and 3 H, central pob cages and new pob
edges bordering H only: all as stated. My first pob search missed two cages (Morse sum 2); the rerun with more seeds
gave the page's counts.

**Lengths.** 5.457 = a/√2, 3.859 = a/2, 3.342 = √3a/4. u = 0.181450 gives width 1.4964. Smallest sampled Li radius
(37 directions) 1.6203, at the Li–H bond point. Volumes 24.92 and 90.00 match the LiH page's data.

**Spike.** Rows at 1.50, 2.51, 2.84, 3.17 and 3.28 bohr re-bisected, both directions; all agree with the page within
the combined brackets. See R1 and R2.

**Compression series.** Roots of the axial slope on (100), (110), (111) at all six lattice constants for both families,
and full searches at 3.90 and 4.21 Å for both (counts as stated). Every u, width and x in the table reproduces. The
volume changes −12.9 % and +9.5 % are fairly rounded.

**General statements that held.** Disjoint decomposition and finiteness under A; open sink basin a ball; the Morse
relations; rim, edge and corner statements for Morse–Smale flows (apart from R3 and R5); every two-dimensional piece of
basin boundary belongs to a bond point, and a face between different maxima requires a bond path; structural stability
between failures of A or B; surfaces do not cross. The H₂ and linear-molecule remarks are correct.

**Citations.** Gatti 2005 `[read]`, checked in the retrieved text: Morse relations and bounds, points at infinity acting
as cages, finite basins in perfect crystals, Fig. 1 (LiI, modified from Martín Pendás et al.), Table 2, Fig. 2 (LiH
anion–anion paths), non-nuclear maxima and Al, Cu, Fe. Luaña et al. IV `[read]`, checked in the author manuscript: faces,
edges, vertices and Euler's relation. Crossref records agree for Gatti, Luaña IV, Martín Pendás 1997, Zou–Bader, Smale,
Bader–Nguyen-Dang–Tal, Luaña 2003 (alkali metals) and Iversen (DOI 10.1107/S0108768194010360). I did not verify a
record for Bader's 1990 book (the query was rate-limited).

**House rules.** Neutral lede; no "!", backticks, bold `mathvariant`, `rgb(` or private paths in the text or source;
Title Case headings; the fragment parses with `xml.etree.ElementTree` inside a wrapper element. Preview with the entry
added to a scratch copy of `site.json`: 0 problems. Rendered at 1000 and 500 px and viewed; figures and tables are
legible at both widths (items in recommendation 7).

## Realignment (2026-12-11)

- **Page:** `site/articles/qa-crystal-surfaces.html`, sha256 `35ea514ebb9e514d62a92280419af84c6628e1fcfe2dca358135747ae9ea5db6`. Before this realignment (commit 56981f8): `0a6434a7c8ac4d82f6d3788bde3461c35b6094b56a82eb580560ee114743304d`.
- **Verdict:** full review done by the Wolfram AI on 2026-12-11, final verdict PASS (see below); second read (see below): PASS; Codex full review (see below): PASS. The verdict above holds for the text before the realignment only.
- **Class:** content and framing. The opening was rewritten and framing was added. The page therefore needs a full review and does not qualify for the quick diff check that is reserved for changes of names, terms, spellings or links only.
- **Reviewer:** the Wolfram AI (model gpt-5-mini through Wolfram AI Access, `LLMSynthesize`), approved by the maintainer on 2026-12-11 in place of the Codex review that the usage limit blocked (every `codex exec` run stopped at once with "You've hit your usage limit" until 2026-12-16). It is a different model family from the author and it is not infallible; each of its findings was judged, as listed below.
- **What changed:** The lede opens with a neutral question (where does an interatomic surface between two atoms in a crystal stop?). Section 2 starts from the calculation, the gradient flow and the selector (J0 for Dirac electrons; Bader's atoms for the nonrelativistic density used here). It names the determination theorem (glossary link), states it in its general form with its hypotheses (a gradient field that is continuously differentiable, bounded and Lipschitz, whose paths end at a maximum from almost every point; an open region that no gradient path enters or leaves, with one maximum and no other maximum in its closure), cites the approved headline statement `Determination.ae_unique` for two such regions, and says that the theorem applies to a nondegenerate periodic density: its first and second derivatives are bounded because they are continuous and periodic, so the gradient is continuously differentiable, bounded and Lipschitz, and section 3 gives paths that end at a maximum from almost every point. Three questions in the body became statements, and a quoted question in section 4 became 'the question where a surface ends'. The page-local conditions A, B and C are named nondegeneracy, transversality and distinct ends, with the letter in parentheses at the definition. American spelling (neighborhood, neighboring, neighbors, centers, color, gray, labeled); the link text names the AIM partition page; title and footer read AIM.
- **Numbers:** compared token by token with commit 56981f8. Digit tokens added: 0 x1, 3 x1. Removed: none. The added tokens are the superscript 0 of J0 and one cross reference to section 3; none was removed. The four SVG blocks and three of the four tables are identical to the baseline; the first table differs in one cell only, the description of the maximum ('nuclear or non-nuclear'). Everything else, including every value from a computation, is unchanged.
- **Data:** site/assets/qa-crystal-surfaces/data.json holds the numbers of this page; none changed, and the file was not recomputed.
- **Checks made by the author, not an independent review:** the file parses with `xml.etree.ElementTree` inside the builder's wrapper, with no bold `mathvariant`, exclamation mark or backtick; the preview build reports 0 problems; spelling, the word "wall" and the use of "QTAIM" were scanned, and the page was compared with commit 56981f8 for words, digits or punctuation that a lost trailing space of an edit would have joined to the next word or to an inline tag (none found; the matches left are superscripts and file names, and, where a footer still has two adjacent spans, the same spans as in the baseline). Claims about the register, the Lean files and the notes were compared with lean/POSTULATES.md, lean/QtaimProofs/SelectorDetermination.lean, lean/QtaimProofs/Bridges.lean and HANDOFF.md Part 11: Selector postulate (E9) and the nonrelativistic case.
- **Not done:** the reviewer cannot open links or run commands, and it checks numbers only against the data in the package; see the full review below for what that left unchecked.
- **Status:** left to the coordinator, who owns site.json. The final round of the Wolfram AI review passed with no blocking finding; the focused second read of the flagged items passed (see below). The Codex full review (see below): PASS. The numbers of the page are those of the earlier reviewed text and of its data file; the realignment adds none.

### Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 2. **Final verdict:** PASS, no blocking finding.
- **What the final round read:** `new.html` (the page source with its figure blocks replaced by a placeholder; sha256 `7f29a0dd44a41e2008d6fcf95fe594b7fe6b28adcaeeb0460f0ce3fceab87b68`; the omitted blocks are byte-identical to commit 56981f8) and `new.rendered.txt` (the text edition; sha256 `512632eae996ce062a9e37e4e4d1fdae288afea212fd375517ac0628bf60d77d`), with the word diff against commit 56981f8.
- **Committed page:** sha256 `35ea514ebb9e514d62a92280419af84c6628e1fcfe2dca358135747ae9ea5db6`. After the final round one passage was changed: the sentence on the determination theorem in section 2 now states the theorem with its hypotheses and cites the approved headline statement `Determination.ae_unique` (second read, below). The rest of the page is the page the final round read. After that the page was changed again, in answer to the Codex review (below).
- **Round 1** (verdict FAIL; one finding called blocking, one minor):
  1. Blocking, section 2: the page states the selector postulate without the determination theorem and its proof status. Applied in a modified form: section 2 now says that the determination theorem (glossary link) fixes the basins up to a set of zero volume for a bounded, Lipschitz gradient field whose paths end at a maximum from almost every point, that a smooth periodic density has a bounded, Lipschitz gradient, and that section 3 shows the last condition for a nondegenerate periodic density. The reviewer's replacement was not used: its list of hypotheses (regularity, positivity, decay, tameness) is the one of the statement for J0 of a density that vanishes at infinity, which a periodic density does not, and it adds a remark on moving nuclei that this page does not discuss.
  2. Minor, section 4: quotation marks around 'where does a surface end'. Applied: the sentence now reads 'the question where a surface ends'.
- **Round 2** (verdict PASS; no findings; one earlier submission of this round returned a service error and no review text, and is not counted):
  1. No finding. The reviewer found that the page's statement of the hypotheses of the determination theorem matches the glossary entry, the Lean files and the register, and that the numbers on the page are those of the data file.
- **What the reviewer could not check:** It cannot open links or run commands. It had the data file of the page (data.json), which holds the computed numbers, and confirmed that the realignment changed none of them; it did not re-run the critical-point searches or recompute any value, and it did not audit the bibliography against the primary papers. It read the Lean statements as inlined text and did not run them.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items:** verdict PASS. Two reads. The first (second1) failed on one finding called blocking and one minor; I applied the blocking one and the first part of the minor one to the page, and the re-run (second2) read the changed page and passed with no findings.
  - **Flagged items (from the former Gemini recheck note):** The realignment added to section 2 a statement that the determination theorem applies to a nondegenerate periodic density: the gradient of a smooth periodic density is bounded and Lipschitz, and section 3 gives paths that end at a maximum from almost every point. This connection between the hypotheses of the theorem and the periodic case is not in the register, so the recheck covers it. The page states the general form of the theorem, with coverage by maxima as a hypothesis, as the glossary entry does; in Lean (ae_mem_iff_mem_basin) the set of points for which coverage holds is arbitrary, and section 3 of the page shows coverage by maxima for a nondegenerate periodic density.
  - **What the last read took:** `new.html` (the page source, figure blocks replaced by a placeholder where the page has figures; sha256 `c8f5b64fb124570bb321c4ffb7c5e1de9ac06a2c43833e0a6ddb5075fb463e64`) and `new.rendered.txt` (the text edition; sha256 `1aef04987af7951041be1134bc200c67ea747c79a0cff9a75729b3d3cc9dd66d`). The page the last read took was the committed page at that time; it was changed afterwards, in answer to the Codex review (below).
  - **Earlier read (second1; verdict FAIL):**
    1. Blocking, section 2: the sentence 'The determination theorem ... fixes those basins up to a set of zero volume for a bounded, Lipschitz gradient field whose paths end at a maximum from almost every point' omits the hypotheses of the cited Lean theorems: an open region that no gradient path enters or leaves, that contains the designated maximum, and that has no other peak in its closure. Applied: the passage now states the theorem in the general form of the glossary entry (for a gradient field that is continuously differentiable, bounded and Lipschitz, and whose paths end at a maximum from almost every point, an open region that no gradient path enters or leaves and that contains one maximum and no other maximum in its closure coincides with the basin of that maximum except on a set of zero volume), and it says that two such regions agree except on a set of zero volume, which is the approved headline statement Determination.ae_unique, proved in Lean. The reviewer's longer replacement was not copied.
    2. Minor, section 2: the clause 'A smooth periodic density has a bounded, Lipschitz gradient' needs its argument, and 'maximum' should be tied to the 'peaks' of the formal statements. Applied in part: the clause now gives the reason (bounded first and second derivatives, because each is continuous and periodic, so the gradient is continuously differentiable, bounded and Lipschitz). Rejected: the parenthetical about peaks. The general form of the theorem takes any set of points for which coverage holds, here the maxima; peaks occur only in the statement for J0, which this page does not use.
  - **Findings of the last read (second2; verdict PASS):**
    None.
  - **What the reader could not check:** It did not run Lean or any code, did not open links or papers, and did not re-derive or re-run the numerical computations of the page; it relied on the inlined texts. It checked the claims on a smooth periodic density by standard arguments (continuity and periodicity give bounded derivatives; a bounded Hessian gives a Lipschitz gradient).

### Full review (2026-12-11): Codex gpt-6-astra ultra

- **Runs:** 2. **Final verdict:** PASS. Three minor findings of the second run were applied after it.
- **What the last run read:** `page/new.html` (the page source; sha256 `4e655430c86311dfb2df700650f7fff946a21dbc7968fb1f78b0a218c2da3617`) with the word diff against commit 56981f8, the review record of the page with the outcomes of later reviews removed, the Lean tree, the notes (HANDOFF.md, STATE.md, AGENTS.md) and the pages linked from this page, as of dev-1.11.0. The committed page has sha256 `35ea514ebb9e514d62a92280419af84c6628e1fcfe2dca358135747ae9ea5db6`. The page was changed after the last run: the three minor findings of the second run were applied (condition A, the molecular sum, the spikes); they were not reviewed again.
- **Run 1 (first run)** (verdict CHANGES REQUIRED; 3 blocking, 5 minor):
  1. Blocking: Section 2, 'two such regions agree except on a set of zero volume': the uniqueness theorem requires the two regions to contain the same maximum; the name should follow its description in parentheses. Applied: 'Two such regions that contain the same maximum agree except on a set of zero volume; this uniqueness statement is an approved headline, proved in Lean (Determination.ae_unique).'
  2. Blocking: Section 10, 'In a conflict transversality fails: a path momentarily joins two saddles': a transverse path from a ring point to a bond point is allowed, and tangency is omitted. Applied in my own wording, which also covers the forbidden connection from a bond point up to a ring point: the critical points stay nondegenerate; a path that the dimension count forbids momentarily joins two saddles (two bond points, two ring points, or a bond point and a ring point reached uphill from it), or two surfaces touch without crossing; a path that climbs from a ring point to a bond point is allowed and is not a conflict.
  3. Blocking: Sections 1, 2 and 4: a flap with the same basin on both sides does not separate two atoms, so it is a zero-flux surface and not an interatomic surface. Applied in the three places: the surface of a bond critical point is a zero-flux surface, and an interatomic surface when its two bond-path halves reach different maxima; a flap separates no two atoms; with distinct ends every surface separates two different basins.
  4. Minor: Section 3, the argument that a gradient path has bounded length is incomplete (monotonic density does not exclude revisiting a neighborhood; a uniform bound is needed). Applied, with the Morse estimate (the gradient magnitude is bounded below by a constant times the square root of the difference of the density near a nondegenerate critical point, and by a positive constant elsewhere) integrated over the density values.
  5. Minor: Sections 4 and 5: finite sampling is turned into categorical conclusions. Applied: the example is called a numerical illustration, the sampled paths 'indicate' the closure, and the completeness of the search, the closure of the whole surface and transversality are said not to be established.
  6. Minor: Section 9: the width equation is a linearized equation; the cone needs exact symmetry; for unequal eigenvalues the power is the ratio. Applied in part: the equation is called the linearized equation for an infinitesimally thin tube and its use on measured widths an estimate; the cone is said to assume the exact site symmetry, with the power of s the ratio of the second derivatives otherwise; the angle is an estimate.
  7. Minor: Section 2 table and section 6: maxima need not be nuclei. Applied: 'maximum (nuclear or non-nuclear)' and 'joins their maxima'.
  8. Minor: 'simply' and 'discs'. Applied.
- **Run 2 (re-run after the changes)** (verdict PASS; 3 minor):
  1. Minor, section 3, condition A: it should retain the smoothness used in section 2 and say that exact nonrelativistic densities for point nuclei have cusps that need separate treatment. Applied after the run.
  2. Minor, section 3, 'In a molecule the sum is 1 instead': the molecular relation needs its conditions at an enclosing sphere (finitely many nondegenerate critical points inside a sphere on which the gradient points strictly inward). Applied after the run.
  3. Minor, section 9, 'A quadrature or a picture on a grid cannot see these spikes': too absolute. Applied after the run: 'must resolve the small transverse widths to represent these spikes accurately'.
  4. The run confirmed that the eight changes of the first run are correct and complete. It also noted that the record said that all four tables are identical to the baseline; three are, and the first changes in the cell on maxima; the record was corrected.
- **What it re-derived (last run):** Twenty-seven items: finite extent and space-filling of basins; the selector and the determination theorem (both inclusions; the common maximum of the uniqueness statement; the tame-field hypotheses for a smooth periodic density); the four kinds of critical point; zero flux of a stable manifold; finiteness of the critical set and of the path length (the Morse estimate); the topology of a basin; the Morse relation on the three-torus; transversality and the rim; the two analytic examples (the critical points, the planar reduction, the flap and the bag, the counts V - E + F); the argument with exactly one mark; the faces between basins; the rock-salt totals and distances; the width equation and the cone; structural stability and the changes of faces; non-nuclear maxima and critical circles.
- **Numbers (last run):** Every number compared with data.json and recomputed: critical-point inventories (alternating sums zero), basin counts (all Euler sums two), face and edge totals (24 and 36; 24 and 60), distances (5.4571966344, 3.3418367951 and 3.8588207465 bohr), the ten spike rows (width reductions 585457 and 1331005), the bracket and tolerance widths, the cage anisotropy and the ratio kappa s / g, the four cone estimates, the 42 compression entries and the volume changes. No mismatch. The linked LiH page supplies the settings, basin volumes and nearest-face distance; the retained data do not hold the original sampled paths. The only added digits are the zero of J0 and one section reference.
- **Citations (last run):** Determination.ae_mem_iff_mem_basin and Determination.ae_unique (headline 15) opened; the tame-field definition checked; the page's one 'proved in Lean' claim complies with the rule; 386 fragment references and all slugs and anchors resolve; for the cell-closure result the introduction and Theorem 1 of the paper by Abbondandolo and Majer on Morse-Smale CW structures were also consulted; the references to Bader, Smale and Bader, Nguyen-Dang and Tal agree with their records; no established error was found in the Gatti, Luana, alkaline-metal and Iversen entries.
- **What the reviewer could not check:** The electronic-structure calculations, the source files and their hashes, the completeness of the critical-point search, global transversality and full closure of the analytic examples (the independent searches and traces reproduce the evidence but do not prove them); a replay of Lean; the primary texts of the literature claims (two '[read]' attestations, the metals, the LiI shapes).

## Cross-page sweep (2026-12-12), item 11: the proof-status rule (67 approved statements)

- **The rule applied:** "proved in Lean" is used of exactly the 67 theorems recorded in `lean/approvals.json`, and "Lean checks the proof" of every other Lean statement. The one Lean name this page cites, `Determination.ae_unique`, is among the 67.
- **Changed in the page** (section 2, "The Words Used Here"): "this uniqueness statement is an approved headline, proved in Lean (Determination.ae_unique)" now reads "this uniqueness statement is proved in Lean (Determination.ae_unique)". The earlier wording was true; the label "approved headline" is not defined on this page, and the other question pages now say "proved in Lean" alone, so the edit makes the pages agree. The statement and its hypotheses (a gradient field that is continuously differentiable, bounded and Lipschitz, whose paths end at a maximum from almost every point; two open invariant regions that contain the same maximum and no other maximum in their closures) are unchanged.
- **Not changed:** the sentence before it ("... coincides with the basin of that maximum except on a set of zero volume"), which does not say that it is proved in Lean. The other uses of "proved" on the page ("not proved for these densities", "cannot prove it") concern the computed densities, not Lean.
- **Review:** these edits are read by a focused pass (the section "Focused read of the sweep commits (2026-12-12)" below). The status in `site.json` is not changed.

## Focused read of the sweep commits (2026-12-12)

- **Reader:** Wolfram AI, gpt-5.4 through Wolfram AI Access (LLMSynthesize, review server, Wolfram Language 15.0.1), 2026-12-12; one package for each group of sweeps. Packages and reports: `build/review-packages/sweep-2026-12-12/` (git-ignored; folders `round1` to `round4`, `reports`). No package carried a personal name, an e-mail address, a home path, the approvals file or `STATE.md` (scan: 0 hits). Codex was not called (quota until 2026-12-18 22:23).
- **Scope:** the change of each sweep in its context (word-level difference of the page text), the passages of the whole site on the same subject (coverage lists), and the rule the change must meet. This is not a full read of the page: the earlier reads in this record stand for the text that these changes did not touch. A round counts as read only for the text of its package.
- **Commits read:** 5005a99 (sweep 11: the proof-status rule).
- **Rounds and findings:**
  - **Package P6 (sweep 11: the proof-status rule of 1.11.0, 67 approved statements), one round (run 02:21): CHANGES REQUIRED, two blocking findings, both on the selector page, and four advisories.** The reader found every new "proved in Lean" on the changed pages to be a statement among the 67 (names only, from `lean/approvals.json`), every statement not among them left at "Lean checks the proof", no window of the whole site (audit of all pages) in which a statement among the 67 is still called supporting or not approved or one outside them is called proved, the counts and lists consistent (22 approved statements in the first table of the action page and in the selector page's list, 14 others on the selector page; 14 statements in the table of the Lean page), and no changed sentence stronger than the plain words, assumptions and limits of its statement. No finding on this page.
- **Final state:** no blocking finding is open on the text that these commits changed, apart from the follow-up wording after the proof-status read where it is named above, which was not read again. The status in `site.json` follows the table that the maintainer accepted (`reviews/site-merge-2026-12-12.md`).
- **sha256 of the page after the last commit read:** `f81f77692bb6a9ef643b6e361943fb9af95a55343a38cfd302814fcfedf9e80b`.
- **sha256 of the prompt of each round:** P6: `6440ba0ac4ba310e0a6b4ebc5cb57c34bc7534f6ca1bf7a0ede7ad1a454708a0`.
- **Could not check:** The reader could not run code, open links or read files that the package did not inline. The reader could not run Lean, the site builder or the audit scripts, and could not open files that the package did not inline (the page sources, `lean/approvals.json`, `lean/annotations.txt`, `lean/axioms.txt`); it recounted the selector table from the changes and the preparers' tables, not from the page.

## Full review (2026-12-12): Wolfram AI gpt-5.4

- **Reader and text:** Wolfram AI, gpt-5.4 (review server), 2026-12-12; readable text sha256 `67a1aef9e8d2d6158c57199af135e7af1192f322a641c8b86170d89e1de1f154`; page source sha256 `f81f77692bb6a9ef643b6e361943fb9af95a55343a38cfd302814fcfedf9e80b`. The package held the page text, the glossary text, `DATA-data.json` (reduced copy of the page's data file), the list of the 67 approved Lean names, the Lean standard and the Lean headline words, the rules and the register; no sources; no earlier review. It is the first read of the whole current text, including the three edits made after Codex run 2 and the proof-status edit of the sweep of 2026-12-12.
- **Verdict as returned:** CHANGES REQUIRED (4 findings, 1 marked blocking). **Re-derived:** the Morse classification and the zero flux of basin boundaries, the Poincare-Hopf counts on the three-torus (n - b + r - c = 0) and in a molecule (= 1), the dimension counts of section 4, "no bond path, no face", the width formula (1/2 - 2u) sqrt(2) a, the Euler arithmetic and the cone law, and the one citation as proved in Lean (`Determination.ae_unique`, among the approved names): correct; the claim that a surface can close on a single cage point without a ring point could not be re-derived from the text (the page gives it as an allowed case with a numerical illustration). **Numbers:** the counterexample counts, the LiH reference counts and distances, the spike tables, the tolerance comparison, the anisotropy and the cone angles, and the six-row series tables agree with the data; not traceable in the package: the basin volumes 24.92 and 90.00 bohr^3, the distances 1.620, 3.342 and 3.859 bohr, the sample counts 72, 16, 192 and 144, and the sentence on adjacent bond and ring pairs on the axes (the Codex review of 2026-12-11 recorded that it compared the distances 3.342 and 3.859 with the data file, that the basin volumes and the nearest-face distance come from the linked LiH page, and that the original sampled paths are not retained). **Citations:** the proof-status wording and the tags only. **Not checked:** figures, links, the bibliography.
- **Findings and dispositions:** 1. [minor] the counts sentence of section 10 ("the first keeps ... and the second ..."). Rejected: the finding itself finds the sentence numerically fine and asks for no replacement; "the first" and "the second" are the two densities named before it, in order; the replacement drops "pruned at 0.15", which separates the series from the reference density; the counts equal the data at all six lattice constants. | 2. [minor] the table row at 4.084. Rejected: it names no disagreement (the row equals the data to the printed digits); the author compared all 42 entries of the table with the full data file (`site/assets/qa-crystal-surfaces/data.json`) and every one agrees. | 3. [minor] "With exactly one mark, the single remaining arc would have to reach two different maxima." Rejected: the two sentences before it state that the maximum does not change between marks and switches to the other end of the bond path at a mark. | 4. [blocking] the heading is a rhetorical question. Rejected: it is the registered title, and changing it is the maintainer's decision; the page opens with one neutral question in the first sentence of its lede, and no question follows it in the body.
- **Focused read** (gpt-5.4, readable text sha256 `67a1aef9e8d2d6158c57199af135e7af1192f322a641c8b86170d89e1de1f154`; page source sha256 `f81f77692bb6a9ef643b6e361943fb9af95a55343a38cfd302814fcfedf9e80b`, no edit): PASS. The reader confirmed all four rejections (R1 to R4 hold), re-checked the series counts, the 4.084 row, the one-mark argument and the opening against the rules, and found no finding.
- **Author checks:** no edit was made (one wording edit for finding 1 was tried and reverted before the read; the page equals the page that the full review read, byte for byte).
- **Status:** passed (the last read of the current text has no blocking finding). The heading question stays the maintainer's decision on titles.
