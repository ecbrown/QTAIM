# Independent Review: `essay-critical-points-particles` ("Are Critical Points Particles?")

- **Reviewer:** an AI reviewer agent (Claude), independent of the page's author. Not a human review.
- **Date:** 2026-12-04
- **Page:** `site/articles/essay-critical-points-particles.html`
- **Verdict:** **passed**, for sha256 `ee01ac9807f240def458b4a3b8191bb8f19337cda2178121e01ef586fae07a69`. The changes
  required at the first round (E1 to E8 below) have been applied and checked. Two wording points remain as
  recommendations; neither blocks.
- **Current copy:** **passed**, sha256 `26ff0144a45bba7eb959d8078944a69e3f3c18e87740c6855308093289bd84f0` (see "Check of
  the regeneration" at the end).
- **First round:** changes required, for sha256 `179f961e124285e4fdbb295a76aaa22a2183f2828fb7e127bf4e513c047bf47d`. The
  section "What Is the Area of a Spacetime Interatomic Surface?" was added while that round was under way and is covered
  by it. Earlier copies: `build/handoff/essay-cps/before-ias/` and `build/handoff/essay-cps/reviewed/`.
- **Generator:** `build/handoff/essay-cps/page.py` and the scripts it names, with `basis.py`, `hcnfine.py`, `ias.py`,
  `ias_extra.py`, `ias_fig.py`.
- **rfwb commit:** none (PySCF research scripts). QTAIM `master` at `3e963a0`, page uncommitted.

## Re-review (changed items)

Compared the visible text (MathML flattened) of the two hashes, and viewed the two figures whose SVG changed.

| item | state |
|---|---|
| E1 register entry E5 | applied as written |
| E2 wall covector | applied in an earlier wording of this record, which keeps "in this repository's conventions" and adds that the symbol there is ν_μ and that only N_μ dS is needed where γ_S is undefined. Accurate; accepted |
| E3 five-component d functions | applied in the Figure 1 caption and the limits section; `basis.py` computes the water difference |
| E4 HCN/HNC switch | applied. The new `hcnfine.py` (DOP853) bisects to 74.443906 to 74.443938 degrees, the reviewer's bracket; the page quotes 74.443 and 74.445, closest approach 0.164 and within 0.05 bohr. Figure 6 regenerated and viewed |
| E5 basis limit of the boost table | applied in an earlier wording ("those two rows are not converged"). The numbers agree with the reviewer's (the aug-cc-pVTZ lower value 8.049e-4 is correctly printed as 8.0e-4). Accepted; see recommendation 1 |
| E6 folds and conflicts | applied as written |
| E7 window width | applied |
| E8 exact surface speeds | applied. `ias.py` now samples finely; 0.84, 3.08, 3.46, 3.38 agree with the reviewer's re-sampling, and the quoted differences (7e-4 between radii, 5e-3 with 6000 points) agree with `ias_speed.log` |
| other changes | "Bader" now cited at the molecular graph; "0.03 per cent" became "0.02 per cent at most" (the radius-3 difference is 0.0198%); Figure 8 SVG regenerated, looks unchanged |

The new HTML parses in a wrapper element; the house-rule string scans pass.

### Recommendations (not blocking)

1. After "so those two rows are not converged" (section 7) add: "In the exact solution both maxima at this instant are
   cusps at the protons, where H<sub>zz</sub> does not exist, so these two rows describe the Gaussian basis only and a
   larger basis will not converge them to a finite shift of a smooth maximum." (Evidence under E5.)
2. Section 9: "in this repository's conventions" points a site reader to a file the page does not show; the clause can go.

The sections below are the first-round record. Its "page" values refer to the first-round hash.

The page was not edited. No Gaussian program was used. The C library was not used, so the 1.6.0 search caveat does not
affect these checks. All recomputation used the reviewer's own PySCF/SciPy scripts, with at most two threads.

## First round: required changes (all since applied)

Numbers in the replacements are the reviewer's. They must enter the page through the generator's computations, not be
typed in.

### E1. Register entry E5 is not a draft (section 9)

`lean/POSTULATES.md` is version 1.0 and every entry, E5 included, is approved. Replace

> Following this project’s draft register of postulates (entry E5), the stress tensor is a plug-in of every such statement, with the symmetrised tensor as the default; the numbers above use a symmetrised form.

with

> In this project’s register of postulates (version 1.0, entry E5, approved) the stress tensor is a plug-in, named in each result, with the symmetrised tensor as the default. This is an agreed definition, not a derived result. The numbers above use a symmetrised form.

### E2. Name of the wall covector (section 9, step 1)

The repository's covector is written in `AGENTS.md` as `ν_{A,μ} = −η_{μν} N_A^ν = γ_S(−u_n/c, n_A)`; there `N^ν` is a
different object (a vector, with the opposite sign after lowering). The page's `N_μ` has the right components and the
right sign in Gauss's theorem, but "as in this repository's conventions" attributes to the repository a symbol it does
not use, and points a reader of the site to a file the page does not show. Drop the pointer. Replace

> N<sub>μ</sub> is the outward covector of the wall, γ<sub>S</sub>(−u<sub>n</sub>/c, 𝐧) for a wall moving with normal speed u<sub>n</sub>, as in this repository’s conventions, with dS the matching element:

with

> N<sub>μ</sub> is the outward covector of the wall, γ<sub>S</sub>(−u<sub>n</sub>/c, 𝐧) for a wall moving with normal speed u<sub>n</sub>, with dS the matching element:

### E3. The basis uses spherical d functions (Figure 1, scans, limits)

`mol.cart` is false in every 6-31G(d) run. The conventional 6-31G(d) basis has six Cartesian d functions. At the same
geometry water is −76.00934 here and −76.01075 with `cart=True`; all heavy-atom energies in the table differ in this
way. In the Figure 1 caption replace "in the 6-31G(d) basis." with "in the 6-31G(d) basis with five-component
(spherical) d functions." In "How the Numbers Were Made, and Their Limits", add to the first bullet:

> All 6-31G(d) calculations use five-component d functions, PySCF’s default, so energies differ from those of the conventional six-component basis (for water at the same geometry, by 1.4 millihartree).

### E4. The HCN/HNC switch angle and the closest-approach distances are wrong (section 8, Figure 6)

`graph.ascend` is a fixed-step RK2 integrator (h = 0.03). Near the switch the path passes a saddle closely and this is
not accurate enough. With DOP853 (rtol 1e-11, repeated at 1e-12; start 1e-5 bohr from the bond point; bond points
re-converged by Newton; H distance optimised as on the page, agreeing with the page's values) the path still ends at
**carbon** at θ = 74.440918° and 74.443891°, and ends at nitrogen from θ = 74.443938°. The page's bracket
74.440 to 74.441 lies entirely on the carbon side. The closest distance of the hydrogen bond point's path to the C–N
bond point is 0.164 bohr at 74.375° (page 0.159), 0.072 and 0.065 bohr at the page's bracket ends (page 0.034), 0.029
at 74.44375°, and 0.018 and 0.013 at 74.443891° and 74.443938°. It tends to zero from both sides, roughly as the 0.3
power of the distance in angle, as expected for passage by that saddle. The conflict-mechanism reading is therefore
supported.

The switch also depends on the optimised H distance: `hcnfine.py` uses `xatol` = 1e-5 bohr, and at θ = 74.4440°
changing r by +1e-5 bohr moves the end from nitrogen back to carbon (at 74.4438° the end stays at carbon for r ± 1e-5).
So three decimals are the most the page should quote. At 74.443° (carbon) and 74.445° (nitrogen) the closest distance
is 0.046 bohr on each side. Replace

> The bond path from hydrogen ends at carbon below θ = 74.440° and at nitrogen above θ = 74.441°.

with

> The bond path from hydrogen ends at carbon below θ = 74.443° and at nitrogen above θ = 74.445°.

and replace "within 0.159 bohr at θ = 74.375° and 0.034 bohr at the ends of the bracket." with
"within 0.164 bohr at θ = 74.375° and within 0.05 bohr at the ends of the bracket."

In `hcnfine.py` use an adaptive integrator for the paths, re-run the bisection, and regenerate Figure 6 (two of its
panels are at the old bracket ends) and anything that reads `hcn.json`. The counts, the 1.432 bohr separation, the
absence of a ring point and the table of sampled ranges are confirmed.

### E5. The spatial-boost table is not converged in the basis (section 7, step 4)

The table reproduces exactly in aug-cc-pVQZ, but it needs its limit stated. The basis orbitals do not satisfy
continuity pointwise: at the lower maximum ∂ρ/∂t = 0.0599 and −∇·j = 0.154 (at the saddle 0.0194 and 0.0185).

| | sum per β, lower maximum | saddle (tilt, mixing, sum) | upper maximum |
|---|---|---|---|
| aug-cc-pVTZ | 8.05e-4 | −7.42e-4, +9.1e-5, −6.51e-4 | −1.33e-4 |
| cc-pVQZ | 5.54e-4 | −8.18e-4, +8.1e-5, −7.37e-4 | −9.3e-5 |
| aug-cc-pVQZ (page) | 5.38e-4 | −8.15e-4, +7.7e-5, −7.38e-4 | −9.0e-5 |
| aug-cc-pV5Z | 2.78e-4 | −7.97e-4, −1.3e-5, −8.10e-4 | −4.7e-5 |
| exact orbitals | not defined at a cusp | −7.77e-4, −3.4e-5, −8.11e-4 | not defined at a cusp |

(Exact saddle: z = −0.44645, H_zz = 0.17932, ∂ρ/∂t = 0.019083, ∂j_z/∂z = −0.000841.) Add after the table:

> The two maximum rows describe the Gaussian basis only. In the exact solution both maxima at this instant are cusps at the protons, where H<sub>zz</sub> does not exist. The sums per β at the lower and upper maxima are 8.1 × 10<sup>−4</sup> and −1.3 × 10<sup>−4</sup> in aug-cc-pVTZ, 5.4 × 10<sup>−4</sup> and −9.0 × 10<sup>−5</sup> in aug-cc-pVQZ, and 2.8 × 10<sup>−4</sup> and −4.7 × 10<sup>−5</sup> in aug-cc-pV5Z, falling as |H<sub>zz</sub>| there grows. The Gaussian orbitals also miss the continuity equation badly there: at the lower maximum ∂ρ/∂t is 0.060 while −∇·𝐣 is 0.154. At the saddle, which is smooth, the exact prolate-spheroidal orbitals give a tilt term of −7.8 × 10<sup>−4</sup>, a mixing term of −3.4 × 10<sup>−5</sup> and a sum of −8.1 × 10<sup>−4</sup> per β: the sum is near the table’s, but the small mixing term has the opposite sign.

Cusp check (exact orbitals, t = T/8, one-sided axial slopes of ρ): at z = −1, +0.125 below and −0.118 above; at
z = +1, +0.691 below and −0.725 above (taken 0.001 bohr from the nucleus). |H_zz| at the Gaussian maxima: lower 1.18,
1.89, 4.46 and upper 7.09, 11.29, 26.30 in aug-cc-pVTZ, aug-cc-pVQZ and aug-cc-pV5Z.

The qualitative conclusion (spatial critical points depend on the slicing) is unaffected.

### E6. Folds are not the only changes of the spatial graph (section 12)

The HCN example changes the graph with no fold. Replace

> Folds are where the spatial graph changes. They are generically not spacetime critical points, since ∂ρ/∂t need not vanish there.

with

> Folds are where spatial critical points appear or disappear; a conflict, as in the hydrogen example, changes the connections without one. Folds are generically not spacetime critical points, since ∂ρ/∂t need not vanish there.

### E7. Rounding of the window width (section 4, small)

`page.py` prints the means over the two newborn points. In VQZ they reach |v| = c at 5.947e-6 and 5.978e-6 au,
0.001631 and 0.001637 bohr from the fold (exact: 8.75e-6 and 8.73e-6 au, 0.002398 and 0.002394 bohr). Replace "|v|
exceeds c for the first" with "|v| exceeds c for about the first", and "while each point is within 0.00163 bohr" with
"while each point is within about 0.00163 bohr".

### E8. The exact-orbital surface speeds are under-sampled (section 13, second speed table)

`ias.py` compares every fifth point of a 1500-point profile. The largest speed in the exact solution sits in a narrow
region near (x, z) = (0.009, −1.030), which this misses; hence the page's data have a smaller maximum inside radius 3
than inside radius 1, which cannot be. Re-sampled (the author's exact evaluator and tracer, tolerance 1e-10, 6000 and
20000 point profiles, every second or sixth point; radii 1 and 3 agree to 0.006):

| Δt (au) | page, exact | re-sampled |
|---|---|---|
| 1e-2 | 0.84 | 0.84 |
| 1e-3 | 3.06 | 3.07 to 3.08 |
| 1e-4 | 3.39 | 3.45 to 3.46 |
| 1e-5 | 3.31 | 3.38 |

Sample finely in `ias.py` (and for the rows at larger Δt, not re-sampled here), regenerate the column, and replace
"the largest sampled speed anywhere on the surface inside the cylinder stays below 3.5 atomic units." with
"the largest sampled speed anywhere on the surface inside the cylinder is about 3.5 atomic units, far below c." The
conclusion that no spacelike patch was found in the exact samples stands.

## Confirmed

| item | method | result |
|---|---|---|
| A point has no four-momentum; mass undefined, not massless | re-derived | correct. Integrable densities over a shrinking ball vanish; the contrast with a photon's nonzero null momentum is right |
| Velocity formula, fold normal form, window estimates Δt = ωs/(2c²\|C″\|), \|Δz\| = ωs/(c\|C″\|) | re-derived | correct |
| H₂⁺ fold and speed table, VQZ and exact | own analytic C(z); own separated exact solution (E = −1.10263421449, −0.66753439189) | all rows agree; zero tracking in t agrees; folds −1.45658 / 0.969191 and −1.41927 / 0.971209; window 5.96e-6 au, 1.44e-22 s (exact 8.74e-6, 2.1e-22 s); c²Δt² − Δz² < 0; bond-point v = 0.219802 |
| Boost transformation, displacement equations (raw MathML) | re-derived | correct, including β/c and βc in the primed derivatives |
| Boost tables | own analytic derivatives | spatial table reproduced (limit: E5). Event shifts +0.004307, −0.004065, 0 reproduced; midpoint t = 3.6104. Dirac column matches `case3.json` (time component, au) and the spacetime test cases page |
| Half-H₂⁺ stress | own prolate-spheroidal quadrature and midplane integral | Π_zz(bond point) −0.044669, surface integral −0.015978, ∫Π_zz 0.140460, transverse 0.230645, population 0.5, ratio 1.496e-5; ∫¼∂²_zρ over the half vanishes; components sum to 2T |
| Not a four-vector | re-derived | P′^z c = −γβ∫(T⁰⁰ + T^zz) correct |
| Role of clamped nuclei | virial identity ∫Π_zz = ∫ρ z ∂_zV for exact states | correctly stated: the whole-space value is 0.28092 = twice the half. In the basis ∫ρ z ∂_zV = 0.28322 (0.8% basis error) |
| Gauss identity and signs in section 9 | re-derived | correct |
| 14 molecular graphs, 226 points | own search, all 14: grid seeds at 0.35 bohr plus nuclei and midpoints, density floor 1e-6, on SCF densities recomputed at the stored geometries | every count agrees; Poincaré–Hopf 1; energies and gradients agree. A search, not a completeness proof |
| Cyclopropane annihilation | own CASSCF(2,2) and one-dimensional roots on the symmetry axis | occupations and energies agree; fold at 69.8820°, inside 69.880–69.883; separations agree to 2e-4 bohr, square-root law and opposite curvatures confirmed. The reviewer's CASSCF thresholds were looser than the page's (energy 1e-10, gradient 1e-5), and the convergence assertion was waived at 60° |
| Surface area and c∫A dt (aug-cc-pVQZ) | own saddle finder and LSODA traces, 10 and 16 point rules per part | 6304.37 and 56230.34; profile table agrees; saddle birth at \|cos ωt\| = 0.987491, fold z = −0.963638; window 3.1e-7 au, 8.5e-5 bohr; axis speeds agree |
| c∫A dt, exact orbitals, radius 1 | own separated solution and own tracer, 8 and 12 point rules per part | 6303.81 and 6304.31 (page: 6303.81 at 8, 6304.32 at 16); saddle event at \|cos ωt\| = 0.997172, axis positions −1.000 and −1.0366 |
| Induced 3-volume element, sign for \|v_n\| > c, four-gradient zero-flux condition | re-derived | correct |
| Poincaré–Hopf signs, adjacent-type folds, Sylvester statement, scorecard | re-derived | correct |
| Reference records | Crossref queries for Bader–Nguyen-Dang–Tal, Collard–Hall, Berry–Dennis, Rohrlich, 't Hooft, Nielsen–Olesen, Skyrme, Mermin, Ji; INSPIRE for Polyakov and Bogomolny; web searches for Milnor, Streater–Wightman, Bader 1990 | bibliographic data agree (Bader: catalogues give Clarendon Press, Oxford University Press, 1990) |
| Particle, hadron and defect claims | web searches (abstracts and secondary pages only) and standard theory | Ji: abstract-level support for a decomposition of the nucleon mass in which the quark-mass term is one part; the size of that part was not seen in the results. Bogomolny-type bounds and the finite-energy monopole core: supported by lecture notes and later papers. Milnor treats Poincaré–Hopf; Streater–Wightman is cited for local commutativity. Berry–Dennis: abstract lists speed statistics of moving dislocations. No direct search support was found for the Skyrme, Nielsen–Olesen and Mermin sentences beyond their records; they agree with standard knowledge. No primary text was read. All entries are tagged `[record]` |
| Figures 1 to 8 | rendered from `site/figures/` and viewed | agree with captions; Figure 6 (hydrogen transfer) needed regeneration (E4, done) |
| Self-containedness | read through | the argument can be followed from the page, with links to the time essay and the spacetime test cases for the state and the Dirac column; see E2 and the notes below |
| House rules | `ElementTree` parse of the fragment in a wrapper element; string scans | parses; no `!`, backtick, `mathvariant` or non-hex SVG colour; no `[read]`; no Lean result cited; links are only to site pages (both linked essays/research pages have passed review); no quotation of a person or chat link; neutral tone |

## Not independently checked

- c∫A dt for exact orbitals at radius 3 (the radius-1 value was reproduced).
- The largest off-axis normal speeds in aug-cc-pVQZ and the jump volumes (the axis speeds and axis gaps were checked:
  0.170 and 0.037 bohr). The exact speeds were re-sampled with the author's evaluator, not an independent one (E8).

## Not blocking

- "In the H₂⁺ film" (section 8) relies on the linked time essay; "In the H₂⁺ superposition" would stand alone.
- The entry card (`build/handoff/entries/essay-critical-points-particles.json`) says "a critical point that briefly
  outruns light". It is accurate for the model computed, but "in a nonrelativistic model, a critical point whose speed
  briefly exceeds that of light" is plainer.
- Some numbers in the prose of `page.py` are typed (for example "61 sampled times"); that one agrees with the data.

## Web sources consulted

- https://eprints.soton.ac.uk/29374/1/PA456_2059.pdf (listed by the search; direct download returned a web page, not the PDF)
- https://www.scilit.net/publications/526c9da1edc680204929b27ea9863bd4
- https://encyclopediaofmath.org/wiki/Poincaré–Hopf_theorem
- https://arxiv.org/pdf/hep-th/9707220
- https://academic.oup.com/book/53229
- https://www.arxiv.org/abs/hep-ph/9410274
- https://maths.dur.ac.uk/users/P.E.Dorey/SOLITONS_2025_26/notes/Chapter4.pdf
- https://arxiv.org/pdf/1007.1567
- https://arxiv.org/pdf/hep-ph/0008098

## Check of the regeneration of 14:35:38 (after commit `f5136bd`)

- **Compared:** the page at HEAD `f5136bd` (sha256 `ee01ac98...`, the copy passed above) with the working copy
  (sha256 `26ff0144a45bba7eb959d8078944a69e3f3c18e87740c6855308093289bd84f0`), whole file, embedded SVG included.
- **Difference:** one paragraph, the basis-limit text under the spatial-boost table (section 7). Nine values are
  printed with one more significant figure. No words, other numbers, mathematics or figures changed.

| value | new text | reviewer's data |
|---|---|---|
| sum per β, lower / upper maximum, aug-cc-pVTZ | 8.05e-4 / −1.33e-4 | 8.05e-4 / −1.33e-4 |
| same, aug-cc-pVQZ | 5.38e-4 / −9.01e-5 | 5.38e-4 / −9.01e-5 |
| same, aug-cc-pV5Z | 2.78e-4 / −4.71e-5 | 2.78e-4 / −4.71e-5 |
| exact saddle: tilt, mixing, sum | −7.77e-4, −3.42e-5, −8.11e-4 | −7.766e-4, −3.424e-5, −8.108e-4 |

- **Verdict:** **passed** for `26ff0144...`. The two recommendations above still stand and do not block.

## Correction after the review (2026-12-11)

The accessibility description (aria-label) of Figure 7, the tube in spacetime, named the fourteen-molecule gallery instead. The figure and its visible caption were right; only the description changed, as the maintainer approved. No statement, number or citation of the page changed.

## Realignment (2026-12-11)

The 1.11.0 realignment tells every page of the site in the same four steps: the calculation supplies the fields; the action gives balance laws that hold for every region and does not choose the regions; the selector postulate (the electron number density J0 in the rest frame of the nuclei) fixes the atoms; the atomic properties, closure and L(Omega) among them, are reported as computed. This section records what changed on this page after the verdict above. That verdict applies to the earlier text.

- **Truncation.** Commit `afe6d04` (2026-12-06, "standardize surface terminology") cut this page's source from 4344 to 1031 lines. Sections 3 to 8, the heading of section 9 and Figures 1 to 6 were lost, so that section 2 ran into the paragraphs of section 9. The text still cited sections 4, 7 and 9 and Figures 1, 4, 5 and 6, and the 1.10.0 page (and the copy of `dev-1.11.0`) had the same gap. The passed text of this record is sha256 `26ff0144a45bba7eb959d8078944a69e3f3c18e87740c6855308093289bd84f0` (commit `c29b42b`); the truncated source was sha256 `332038b072c3e5b469d1bd0d237247b99d15f430b0e8fda00a1efd2d4334e0e7`.
- **Restoration** (commit `4ca8357`, sha256 `0448e0491b315ba650785d0e1fd3d5b859ae5a5e5e0e391254cda6b5bf99719e`). Sections 3 to 9 and Figures 1 to 6 were put back from `c29b42b`. The surface terminology of `afe6d04` ("wall" became "surface", with Figure 7's drawing regenerated) and the corrected description of Figure 7 (`1dab563`) were kept. The text of the restored page differs from the passed text only in those words.
- **Changes:** A paragraph in section 2 places the field in the four steps: the field comes from the calculation; the selector postulate takes J0 in the rest frame of the nuclei; the atoms are the basins of its gradient flow, fixed up to a set of zero volume under the hypotheses of the determination theorem; the same rule applied to the nonrelativistic density gives Bader's atoms; the action gives balance laws for every region and does not choose the regions (glossary links).
- The opening of section 9 now says that in Bader's theory an atom is a basin of the gradient flow of the density, bounded by interatomic surfaces; a bullet of section 12 says that the selector postulate takes the rest frame of the nuclei; section 13 says that the surface is the boundary of a basin of the density at each instant; the register entry for the stress tensor is named before its code.
- AIM replaces QTAIM for the method (title suffix, section 3, section 6, the link to the essay on AIM in time, footer); QTAIM stays only for the C library in section 14. American spelling (behavior, localized, neighborhood, optimized, percent, signaling, symmetrized, relabeling); one body question became a statement; the heading "The Scorecard" became "Critical Points and Particles Compared".
- **First review round** (Codex, model gpt-6-astra at ultra effort, 2026-12-11): CHANGES REQUIRED, three findings, all applied. (1) Section 4: "an equal mixture of the two lowest states" became "an equal superposition", because the displayed density contains the interference term. (2) Section 10: the sentences "There an integer labels how a field with its own action winds ..." were reworded (topological labels are integer winding numbers in some models; energy and core size depend on the dynamics) and the next paragraph's opening became "A critical point of rho also has an integer label and can be created or destroyed in a pair." (3) Section 12: "relabelling" became "relabeling". The reviewer also found the numbers, references and the four-step paragraph correct and could not verify the drawings or the orbital calculations. A second round could not run: the Codex account reached its usage limit (available again on 2026-12-16).
- **sha256:** before this realignment `332038b072c3e5b469d1bd0d237247b99d15f430b0e8fda00a1efd2d4334e0e7`; after `589537451fc58cf79ed62c85426405e02a8950be819ef6f1fa91948febb2815e`.
- Self-checks before submission: the preview build reports 0 problems; no pinned drawing was edited; American spelling (an en_US and en_GB dictionary comparison and a stem search); no "wall"; no quotation; the numeric tokens that differ are labels only (the superscript 0 of J0 in the new paragraph of section 2).
- Full review: see the next section. The page's status is left for the merge.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Reviewer:** the Wolfram AI (`LLMSynthesize` with model gpt-5-mini through Wolfram AI Access), a model of a different family from the page's author. It reads the inlined text of the package (the new page, the diff, the old page, the earlier record, the register, the Lean statements, the glossary and a guard report of mechanical checks), and its output is not infallible: each finding was judged and is listed below with its disposition.
- **Rounds:** 1. **Final verdict:** PASS (no blocking finding). **sha256 of the page the final round read:** `589537451fc58cf79ed62c85426405e02a8950be819ef6f1fa91948febb2815e`.
- **Findings and dispositions:**
  - Round 1, finding 1 (NOTE): section 4 reads "an equal superposition"; it suggested "an equal coherent superposition", as the earlier Codex round had. **Rejected.** A superposition of two stationary states is a state vector, and the page displays it (the density with the interference term, and in the time essay the state itself); "coherent" would be redundant, and the same wording would have to change on the linked time essay. The earlier error was "mixture", which is corrected.
  - Round 1, finding 2 (NOTE): the reworded section 10 on topological defects limits the claim to some models and to the dynamics, as the earlier round required, and agrees with Mermin and Bogomolny. **No change.** Confirms the applied wording.
  - Round 1, finding 3 (NOTE): "relabeling" is American, applied in section 12. **No change.** Confirms the applied wording.
  - Round 1, finding 4 (NOTE): the one numeric-token difference (0: 68 to 69) is the superscript of J0 in the new paragraph, not a value. **No change.** Agrees with the mechanical comparison.
  - Round 1, finding 5 (NOTE): it re-derived H v = -grad d rho/dt, the speed of a newborn critical point near a fold (divergent as the birth is approached) and the Dirac flow bound |n.j| <= c J0, and found them correct. **No change.** These passages are the restored, previously reviewed text.
  - Round 1, finding 6 (NOTE): the fourteen references agree with standard records, with high confidence; it did not check page ranges beyond those printed. **No change.** No error found; provenance tags unchanged.
  - Round 1, finding 7 (NOTE): the statements that the action gives balance laws for every region and does not choose them, and that the selector postulate and the determination theorem fix the atoms under stated hypotheses, are correctly qualified and agree with the register and the Lean statements. **No change.** Confirms the new paragraph of section 2.
  - Round 1, finding 8 (NOTE): repeats finding 1 as an editorial preference. **Rejected.** As for finding 1.
- The reviewer could not reproduce the orbital calculations, critical-point searches or integrals behind the restored sections 3 to 9 (the package holds no orbitals or code); it took the review of 2026-12-04 and the first Codex round, which are on record above, as established for them.
- **What the reviewer could not check:** it cannot open links or run commands, so it did not follow links, build the page, open the drawings (elided in its package) or run the Lean proofs (it saw statement excerpts); it checks numbers only against the data in the package, which holds the page's own text and no archived calculations. The guard report supplied the mechanical checks (XML, build, links, spelling, joined words).

**Change after review (2026-12-12, maintainer: the bonds of the molecular-graph figure should show up better):** the
bond paths of the gallery of fourteen molecular graphs are drawn at 1.8 bp instead of 0.9 bp
(`site/figures/essay-critical-points-particles/cps-gallery.tex`, rebuilt with LuaLaTeX and pdftocairo through
`tools/build_figures.py`). No coordinate, count, label or text changed.
