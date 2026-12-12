# Independent Review: `research-spacetime-cp-tests`

- **Verdict:** **passed** (2026-12-04, after R1 to R12 were applied; see section 7). It covers `site/articles/research-spacetime-cp-tests.html` with SHA-256 `40a8757a4726d8761c1529ad029d655fb0c9aaaa6ddc11d93b19f242b009a869`. The items listed as not reproduced in section 3 remain not reproduced. The page, the entry and the library were not edited by the reviewer; nothing was committed.
- **First round:** changes required (R1 to R11, then R12): wording, scope, citation or consistency fixes; no central number or classification failed.
- **Page:** `site/articles/research-spacetime-cp-tests.html` (generator `build/handoff/spacetime-tests/page.py`; entry `build/handoff/entries/research-spacetime-cp-tests.json`). SHA-256 of the first-round HTML: `6bfbb4293b4dfab45a14dd17e037ca7b23165fb0e7a26889eee8713883b76ca6`.
- **Reviewer:** an AI reviewer agent (Claude) that did not write the page. 2026-12-04.
- **Repository state:** `b57497d` plus the uncommitted tree; amalgamation SHA-256 `27ea65a5a632...` (matches the page). No rfwb commit applies; the numbers come from `build/handoff/spacetime-tests/`.
- **Reviewer scripts and runs:** `/tmp/claude-1000/s/316675546563/scratchpad/rev-st/` (`own/`, `dirac/`, `kr/`, `lib/`, `nr/`, `web/`; session scratch, not durable). The author's scripts were read first, for the method. **Obtained before the page text or any author result file was opened** (recorded in `own/values_h2p.txt`): the own nonrelativistic solver values, DIRAC runs with the reviewer's own bases bA to bD under default linear-dependence thresholds and the bB speed-of-light series, and the dyall.v3z Kr/Xe spinor energies (first without, later with `.DOSSSS`), with its radial scan and nuclear anisotropies without `.DOSSSS`. **Obtained after reading the page:** everything else, including all replicas of the page's bases, the section 5 quantities, the Z series, the hole points, the controls, the classifier and the tight-threshold reruns of bC and bD.

## 1. Independent codes used

- **Own nonrelativistic H2+ solver** (prolate spheroidal, Legendre in η, Laguerre-Galerkin in ξ; no Gaussians). Converged under basis size: E_g = −1.1026342144941, E_u = −0.6675343922021; node z = −1.0177383306; c²ρ = 0.00789611; c²∂x²ρ = −0.885794 (c = 137.035999084).
- **DIRAC** (`/home/ecbrown/src/dirac/build_ecbrown`), four-component, with spinors read from the HDF5 checkpoint and evaluated by the reviewer's own Cartesian Gaussian code (norm of the two H2+ states 1 to 1e-14). H2+ used `.ONESYS`; two zero-charge centres with one diffuse s function each were added to force C1. Kr and Xe used Dirac-Coulomb with `.DOSSSS`. To get the page's H2+ exponents the reviewer executed the source text of the author's `hbasis` and `dense_basis` functions (`dirac_h2.py`); the Kr/Xe cc-pVTZ-DK list repeats the author's selection rule, and dyall v2z and v3z are DIRAC's library sets (s to f as supplied). Nothing else of the author's code was run, apart from reading `test_vectors.json` into the reviewer's classifier check.
- Library check: own C driver compiled against `build/amalgamation/QTAIM.c`; expected inertia recomputed with an 80-digit Jacobi diagonalisation in `decimal`.

A note on DIRAC for later users: its default linear-dependence thresholds (1e-6 large, 1e-8 small) remove functions from the ratio-1.8 dense set and give ∂x²ρ = −3.36e-5 at the lifted point. With `.LINDEP 1.0D-11 1.0D-13` DIRAC gives −4.677e-5 (page −4.678e-5).

**How far the transverse curvature is independently established.** Its sign, and (4, 0), are robust: every basis and the exact leading-order solution agree. Its magnitude was reproduced in DIRAC only with the author's exponents. Blind runs with the reviewer's own bases gave −4.1e-5 to −8.1e-5; with tight thresholds the two largest (bC, bD) agree with each other at −4.95e-5 and still differ from the exact −4.715e-5 by 5 per cent. The magnitude therefore rests on the Gaussian-free solution (R10).

## 2. Derivations (re-derived)

| claim | result |
|---|---|
| Stationary state: time row zero, rank at most 3; 1σu midplane rank 1 | correct |
| Rotating σ + π: ∂tρ = −ω ∂φρ, helical worldline, tangent in the kernel; nodal sheet (2, +2) | correct |
| ρ = A + X cos ωt, ∂tρ = −ωX sin ωt; spacetime CPs need sin ωt = 0 or X = 0; X odd under inversion | correct |
| X real for equal M_J | true and exact, but the stated reason is incomplete (R1). A meridian reflection reverses M_J; it must be combined with time reversal. That antiunitary operation preserves M_J, so X(x, y, z) = X*(x, −y, z), and axial symmetry then makes X real everywhere. DIRAC: max Im X / max X about 1e-9, at the level of the symmetry-breaking ghost functions |
| Lifted node: ρ = \|∇φ\|²/4c² + higher order on the large-component zero surface; its transverse curvature along the surface equals ∂x²ρ at the CP to leading order | correct (envelope argument). ∂z²ρ ≈ 2a², ∂t²ρ ≈ ω²ψg², both O(1); ∂x²ρ is O(1/c²) and negative; (4, 0) |
| Fierz J·J = (ψ̄ψ)² + (ψ̄iγ⁵ψ)² | correct (also checked on random spinors, 9e-16) |
| Leading-order J⁰, ψ̄ψ, ψ̄iγ⁵ψ, J·J, √(J·J); signatures (4, 0), (4, +4), (4, −2); negative width 1/c; zeros at τ = ±a/2cb; zero sheets rank 2, +2 | correct |
| Scalar-field CPs map covariantly with unchanged signature; J⁰ boosted CPs are those of γ(J⁰ − βn·J), first-order shift βH⁻¹∇(n·J) | correct |
| Gordon estimate of the transverse shift, +β/2c in y | correct, sign included |
| Kr+/Xe+: angular form F0 + (F2 + C2 cos ωt)P2; linearity makes four corners sufficient; cross term ∝ r² at the nucleus; (3, −3) worldline | correct. The conclusion holds on the sampled radial grid and radius range, as the page says |
| Relative tolerance depends on the time unit; absolute Jacobi stop makes the result depend on overall scale | correct (`src/QTAIM.c` lines 1613 and 1277) |

## 3. Numbers recomputed

| quantity | reviewer | page |
|---|---|---|
| H2+ lifted point, DIRAC, aQZ, aQZ+t, a5Z+t, dense 2.5 (∂x²ρ) | −1.082e-6, −8.043e-5, −1.037e-4, −6.691e-5; z and ρ agree | −1.08e-6, −8.04e-5, −1.04e-4, −6.69e-5 |
| The same, aTZ+t: E_g, z, ρ, ∂x²ρ | −1.1024297, −1.017275, 4.2794e-7, −3.63e-4 | −1.1024287, −1.017293, 4.2776e-7, −3.61e-4: a small difference (1e-6 in E_g, 0.5 per cent in ∂x²ρ), cause not identified; sign and type agree |
| dense 2.0: E_g, z, ρ, ∂x², ∂z², ∂t² | −1.1026415, −1.017694, 4.2057e-7, −4.649e-5, 0.063146, 0.037909 | agrees |
| dense 1.8 (tight thresholds) | E −1.1026415/−0.6675528, ω 0.435089, ρ 4.2059e-7, −4.677e-5, 0.063142 | agrees |
| exact NR leading order | z −1.017738, ρ 4.2048e-7, ∂x²ρ −4.715e-5 | −1.017738, 4.2048e-7, −4.716e-5 (−4.72e-5) |
| c series, dense 2.0 (∂x²ρ c²) | −0.8730, −0.8712, −0.8707, −0.8700 | −0.8727, −0.8709, −0.8704, −0.8703; exact is −0.8858 (R2) |
| Reviewer's own even-tempered DIRAC bases (blind, default thresholds) | (4, 0) in all; ρ 4.204e-7 to 4.214e-7; ∂x²ρ −4.1e-5 to −8.1e-5; bC and bD with tight thresholds −4.95e-5 | consistent in sign and ρ; see section 1 on the magnitude |
| Author's ratio-1.8 exponents, DIRAC default thresholds | ∂x²ρ −3.36e-5 | −4.68e-5 (recovered with tight thresholds) |
| Former nodal surface at x = 3 | 1.741e-9 | 1.74e-9 |
| Outer maximum; quarter-period midpoint; upper maximum (finite differences) | agrees; agrees; −5.33e4 | −5.35e4 (difference is finite-difference noise) |
| ψ̄ψ point and zeros; √(J·J) | −1.017632, −4.2064e-7, 4.706e-5; −1.021297, −1.013999; −4.685e-5, −0.037907 | agrees |
| Zeros of J·J (x = 0, 0.5, 1.5); smallest J·J/(J⁰)² at t = 0 on 141648 points | agrees; 0.97723 | agrees; 0.9772 |
| Boost slopes: upper z, x; node z, x; outer z, x; midpoint z, x | 0.0047328, 0.0019596; −0.0047105, 0.0037938; −0.0040494, 0.0036483; 0, 0.0036486 | agrees (upper x: the page's second dense value 0.00196) |
| D = A − \|X\| (coarser 301 × 601 grid); D/A at the node | min D 2.2e-12 at the outer edge; 2.100e-6 | 1.8e-12; 2.10e-6 |
| Continuity at t = 2 | 1.407e-3 on 6.66e-2 at the lifted point; −3.84e-3 on 6.75e-2 at z = −1.011 | first agrees; second omitted (R7) |
| Z = 10, 30, 54, 80 axial points, signatures, scaled minima, E_g/Z² | agree; counts inside the unresolved window differ with basis, as expected | agrees |
| Controls (own PySCF script): ω; four rotating CPs; bond point and maximum of 1σg | 0.67442; (0.0182, ±0.9825) 0.0988; −2.6819, 0.00103; 0.3204, 0.0562; 0.0987, 0.9830 | agrees |
| Kr, Xe neutral energies, dyall v2z spd and cc-pVTZ-DK spd (DIRAC) | −2788.813, −2788.850, −7446.876, −7446.894 | agrees |
| Splittings (cm⁻¹) | 5841.0, 5937.5, 11432.4, 11518.0 | 5841, 5937, 11432, 11518 |
| Monotonic radius; max ∂r ln ρ; anisotropic/spherical slope | 9.56/11.30/11.00/11.80; −1.58/−1.63/−1.56/−1.60; 0.380/0.378/0.374/0.368 | agrees |
| Nuclear ∂x²ρ and anisotropies, all four rows | agree (the Xe cc-pVTZ-DK static value agrees as the p3/2 hole part, 10743; my full sum carries roundoff in the neutral part) | agrees |
| Larger basis, full uncontracted dyall.v3z (DIRAC, not on the page) | splittings 5955 and 11573 (+10.9 %, +9.8 %); no radial CP found (monotone to 11.8 and 13.3 bohr); Xe nuclear anisotropy −2.63e5 / −1.09e4 / +2.41e5 | see R4, R5 |
| Hole density, all 14 outer points/rings: radius, angle, density, signature, both bases | agrees | agrees |
| NIST ASD, fetched by the reviewer | Kr II ²P°1/2 5370.10 (L12196 on the J = 3/2 row), Xe II 10537.01 (L6925); periods 6.2115 and 3.1656 fs | agrees |
| Classifier, 108 matrices, all nine tolerances, both coordinates; scale probes; diag example | identical counts (104/107/106/104/104/92/90/84/57; 94/108/108/94/89/78/71/35/35); 14 and 4 failures all too low in rank; the 1e-14 case is cured by scaling by 1e9; probes and diag example reproduced | agrees |

**Not independently reproduced:** the 100c row of the speed-of-light series; the shifts at finite β = 0.1 and 0.5 and the signatures of the boosted fields (only the linear slopes were recomputed; the author's boosted matrices went through the classifier check); the second-basis (ratio 1.8) run of the Z series; the total counts of hole-density points including the inner ones (10, 10, 13, 15); the relative residuals quoted for sections 2, 3.1, 3.3 and 5 (evaluator, finite-difference, reality and covariance checks of the author's code); the numerical X = 0 search (confirmed analytically in the nonrelativistic limit only, where X = 0 is the midplane and the single solution is the midpoint at cos ωt = 0); the off-axis t = 0 searches for ρ and ψ̄ψ; the 5.4e-6 angular-form residual (DIRAC orbitals give 1e-15).

## 4. Prior art and citations

- Two further web searches by the reviewer found no definition of 4 × 4 spacetime critical points of ρ(r, t). The page words this as a statement about searches and makes no novelty claim. The log in `literature.md` has the stated 51 queries.
- Crossref records match for: Bader, Nguyen-Dang, Tal (both); Nye and Berry; Bialynicki-Birula et al. 2000 and 2017; Lu et al.; Gomes; Keith and Bader; Burnus et al.; Eickerling et al.; Anderson et al. 2019; Cioslowski and Karwowski; Goulielmakis et al.; Volkov et al.; Kobayashi et al. (both); Timmers et al.; Kraus et al.; Saloman; Hansen and Persson. arXiv 2601.07193 matches.
- Read in the arXiv text by the reviewer: Bialynicki-Birula 2017 (vorticity of the Dirac current has no singularities), Xu et al. (time-ordered BCPs), Kobayashi et al. DBr+ (0.328 eV; g about 0.1 is a lower limit, R6), Volkov et al. (3.1 ± 0.1 fs). Not rechecked: the content of Nye and Berry, Eickerling, Cioslowski and Karwowski, Gomes, Keith and Bader; the Br2+, CH3Br+ and NO periods beyond the author's log. Bader 1990 not rechecked. Tags are `[record]`; none claims `[read]`. Crossref lists two container titles for Cioslowski and Karwowski: the series (Mathematical and Computational Chemistry) and the book (Fundamentals of Molecular Similarity); the page gives only the series (R11).

## 5. Mechanics and house rules

Self-containedness: the page defines its states, symbols and bases well enough to be read alone; it leans on the essay only for context and the first H2+ examples, and relies on nothing from the audited page. The exception is the pointer into `build/` (R8). It links to no chat or private page and quotes no one. A search of the prose strings in `page.py` found no typed-in computed result; literature values come from `literature.json`. The raw HTML contains no `!` at all. All five figures in `fig/` were inspected as PNG: they agree with the tables, apart from the caption in R9. The figures embedded in the page were not rendered in a browser.

The article fragment parses under `xml.etree.ElementTree` when wrapped in a root element, as other fragments do; no `!` in text, no backticks, no `mathvariant="bold"`; SVG colours are `#rrggbb` or `none`; no missing or duplicate ids; local links resolve. The opening is a neutral question. `Γ_e ≥ 0` is used as `AGENTS.md` requires. The audit notice on the linked certified-critical-points page exists (`site/audit-notices.json`, added at build). One reference leads into the ignored `build/` tree (R8).

Process, not a page defect: `NOTES.md` records that the author twice stopped jobs with `pgrep -f ... | xargs kill`; `AGENTS.md` requires killing by PID. The reviewer killed no process.

## 6. Required edits (old text → new text; apply in `page.py` and regenerate)

Every number added by R2 to R10 must be generated by a script and formatted into `page.py`, not typed in from this record.

- **R1 (section 3.1).** "Axial symmetry and the reflection symmetry of the meridian planes allow one relative phase that makes X real everywhere." → "Both states have the same M<sub>J</sub>, so X does not depend on the azimuth. Reflection in a meridian plane combined with time reversal is an antiunitary symmetry that preserves M<sub>J</sub>; with phases chosen to respect it, X is real in that plane and therefore everywhere."
- **R2 (section 3.3).** After "returning the nonrelativistic node." add, inside the same paragraph: " For the transverse entry the dense set used in this series levels off near ∂<sub>x</sub><sup>2</sup>ρ c<sup>2</sup> = −0.870, while the exact nonrelativistic orbitals give −0.886: a basis error of about 2 per cent that raising c does not remove." (Compute both in the script.)
- **R3 (section 3.2).** "The essay gives the nonrelativistic node at z = −1.0114; that is its contracted aug-cc-pVQZ value." → "The essay gives the nonrelativistic node at z = −1.011, its contracted aug-cc-pVQZ value (−1.0114 to one more digit)." The essay prints −1.011, not −1.0114.
- **R4 (section 6.1).** "The wavepacket does reach the nucleus, as a small oscillating anisotropy of the curvature there." → "The wavepacket does reach the nucleus, as a small oscillating anisotropy of the curvature there. Its size is basis dependent and not converged: in Xe<sup>+</sup> the two bases differ by a factor of about three or more in the anisotropy at t = 0 and at half a period (second table below), and the isotropic curvature differs by more than a factor of two in both ions. The signature (3, −3) is the same in both." The reviewer's third basis (dyall.v3z) lies near the cc-pVTZ-DK Xe anisotropies, so the dyall v2z spd Xe values are the outliers.
- **R5 (section 6.2).** "The frozen-orbital splittings are 8.5 to 10.6 per cent high." → "In the two bases used here, which have not been shown to be converged, the frozen-orbital splittings are 8.5 to 10.6 per cent high." If a larger basis is added from a script, note that the reviewer's full dyall.v3z DIRAC run gives 10.9 per cent (Kr) and 9.8 per cent (Xe), so the quoted range is not a bound.
- **R6 (section 6.4).** "with an estimated degree of coherence of about 0.1" → "with a degree of coherence estimated at about 0.1, which they take as a lower limit just after ionization".
- **R7 (section 3.4, continuity).** "at a point between the protons, where ∂ρ/∂t = −5.2 × 10<sup>−3</sup>." → "at the point (0.5, 0.3, 0.2) bohr between the protons, where ∂ρ/∂t = −5.2 × 10<sup>−3</sup>. At z = −1.011 on the axis, close to the lifted point, the residual is larger, 3.9 × 10<sup>−3</sup> where ∂ρ/∂t = 6.8 × 10<sup>−2</sup>." (Both values are already in `extra.json`.)
- **R8 (section 8).** "are saved as test vectors in <code>build/handoff/spacetime-tests/test_vectors.json</code> for later C tests." → "are saved as test vectors with the research scripts, for later C tests; that file is not part of this site." (Alternatively publish the file with the page and link it.)
- **R9 (figure caption, section 5.1).** "Right: in time at the point replacing the node; the proper density reaches zero on both sides, and beyond those instants it coincides with the magnitude of ψ̄ψ." → "Right: in time at the point replacing the node. There the proper density equals the magnitude of ψ̄ψ to within the line width at all the times shown, and falls from its value at t = 0 to nearly zero near t = ±0.0047 atomic units; the exact zeros of J·J lie about 2 × 10<sup>−5</sup> bohr away along the axis (section 5.2)." (Reviewer: at z = −1.017694 the minimum of √(J·J) is 3.9 × 10<sup>−9</sup>, not zero.)
- **R10 (section 3.2).** "The two finest dense sets agree closely with the value obtained from exact prolate spheroidal orbitals through the formula above, which uses no Gaussian basis:" → "The two finest dense sets come within about 1.5 per cent of the value obtained from exact prolate spheroidal orbitals through the formula above, which uses no Gaussian basis. That comparison, rather than the agreement of two Gaussian sets with each other, is the evidence for the size of this entry:" (keep the two numbers that follow). Gaussian sets can agree with each other and still be off (section 1).
- **R11 (references).** "J. Cioslowski, J. Karwowski, in Mathematical and Computational Chemistry (Springer, 2001), p. 101" → "J. Cioslowski, J. Karwowski, in Fundamentals of Molecular Similarity, Mathematical and Computational Chemistry (Springer, 2001), p. 101".
- **R12 (section 10, only after R1 to R11 are checked).** "The mathematics and numbers on this page have not yet been independently reviewed." → "An independent review re-derived the mathematics and recomputed the main numbers, the four-component ones with a second code (for H<sub>2</sub><sup>+</sup> the magnitude of the transverse curvature was reproduced there only with the same exponents, and was checked against a solution without Gaussians); it did not reproduce the total counts of hole-density critical points or the seeded off-axis searches."

Optional: in the leading-order equation of section 3.2 say that φ is real (as at t = 0). A sentence reporting the DIRAC cross-check would strengthen sections 3 and 6, with its numbers taken from a script kept with the research files, not typed from this record.

## 7. Re-check of the applied edits (diff only)

- The saved first-round copy (`build/handoff/spacetime-tests/research-spacetime-cp-tests.reviewed.html`) has the SHA-256 reviewed above. The text diff against the regenerated page consists of R1 to R12 and nothing else; the five embedded SVG figures are byte-identical. The `page.py` diff matches, with the new numbers computed from the data files and guarded by assertions.
- New numbers agree with section 3: 1.5 per cent (R10); −0.870 against −0.886, about 2 per cent (R2); −1.011 and −1.0114 (R3); the point (0.5, 0.3, 0.2) and 3.9e-3 on 6.8e-2 at z = −1.011 (R7); ±0.0047 and 2e-5 bohr (R9).
- The fragment still parses as XML when wrapped; no `!`, backtick or `mathvariant="bold"`.
- Render check: the fragment in the head and styles of a built research page, headless Chromium at 500 px: document scroll width equals the viewport (500), and no element outside a scrolling wrapper or SVG extends past it. Wide tables scroll inside their wrappers. Two portions of the screenshot were viewed; this is not a visual inspection of the whole page, and `build_site.py` itself was not run.
- The optional suggestions were not applied; they are not conditions of the verdict.

## 8. Subsequent implementation and page provenance (2026-12-07)

The passed verdict above is scoped to the reviewed HTML hash in section 7 and the repository state recorded at the time. It does not cover the current section 8 wording or the subsequent C inertia implementation in `src/qtaim_inertia.c`. The pre-repair classifier tables remain on the page as historical outcomes for the cited amalgamation hash; they are not current-tree results. The page now separates that historical record from the present supplied-matrix classifier scope. This change has not received a new independent site or science review.

Current-tree execution evidence:

- `OMP_NUM_THREADS=32 ./build/goal-inertia/test_inertia_c` passed: 144 of 216 stored Hessians were decided correctly; 72 had undetermined eigenvalues, four short of the independent rank in total. The C test also covers subnormal matrices, zero and nonzero error bounds, `DBL_MAX` matrices and a near-maximum asymmetric input.
- `wolfram/run_seat_guarded_wolfram.sh /usr/local/bin/WolframKernel build/goal-inertia/wl_inertia_probe.wls` passed. It checked native-WL/C parity for subnormal and near-maximum matrices, including error bounds, and rank/signature parity for the 4D wrapper at subnormal and near-maximum scales.
- `wolfram/run_seat_guarded_wolfram.sh /usr/local/bin/WolframKernel wolfram/TestQTAIMCallingC.wls /home/ecbrown/src/QTAIM /home/ecbrown/src/QTAIM/build/goal-inertia/libqtaim.so` completed with `PASS: Stack 3 WL15 ForeignFunctionLoad <-> C17 parity verified ...`.

The preserved 108-matrix fixture was also fed to a driver compiled from `build/handoff/spacetime-tests/sylv.c` and linked against the current `build/goal-inertia/libqtaim.so`. This is a replay of stored expected signatures, not an independent re-analysis of the Hessians. The former summary compared only the returned rank/signature and did not account for `QTAIM_ERR_CONVERGE`; counting only `QTAIM_OK` results with the stored expected pair, both t and x0=ct coordinates give 72 correct decisions and 36 undetermined at the default tolerance; 74 correct, 32 undetermined and 2 incorrect decisions at 1e-14; 74 correct and 34 undetermined at 1e-12; 72 correct and 36 undetermined at 1e-10; 70 correct and 38 undetermined at 1e-8, 1e-6 and 1e-5; 69 correct and 39 undetermined at 1e-4; and 68 correct and 40 undetermined at 1e-3. The two incorrect decided outputs at 1e-14 are `rotating sigma+pi, non-nodal spatial CP 1` and `... CP 4`: each returns (4, -2), while the stored expected pair is (3, -3), in both coordinate scalings. This discrepancy has not been independently checked against the original state jets; the old page tables remain historical and no scientific conclusion is drawn from this replay.

## Realignment (2026-12-11)

**Full review: Wolfram AI, in the section "Full review (2026-12-11)" below.** The maintainer approved it on 2026-12-11 in place of the earlier plan to wait for Gemini; Codex ran out of quota on 2026-12-11 and returns at 2026-12-18 22:23; where a Codex review was run before that, it is recorded in a section of this record. The verdict and the status recorded above this section refer to the page before this realignment. The status is left for the coordinator to set at merge.

Changes: The opening keeps its question and adds that the critical points of the selector field give the molecular graph, that the page takes them in spacetime for J0 of the selector postulate (in the rest frame of the nuclei) and for two other fields built from the same state, and it links the glossary entries. The Limits bullet on J0, the scalar density and J.J now says that the selector postulate takes J0 in the rest frame of the nuclei, that the page computes no basin of any of the three fields, and that a partition from either of the other two lies outside the postulate; it replaces the sentence "not settled here". The heading of section 3.3 is a statement. "QTAIM in time" became "AIM in time" (the essay's link text). British spellings corrected (analogs, center, diagonalization, orthogonalization, parametrized, symmetrized, percent). Unchanged by the realignment as first made: every number, table, equation, figure and citation. The edits that the reviews recorded below led to followed this realignment and are listed there with their dispositions; the comparison with the page at 56981f8 in the first bullet below is made on the final page.

- **Author's self-checks (not a review):** the page parses as XML; the preview build reports 0 problems; a word diff against the page at 56981f8; a scan for British spellings and forbidden strings. Comparison with the page at 56981f8: numeric tokens removed: none; numeric tokens added:   none; <svg> spans: identical (5); <script> spans: identical (0); <style> spans: identical (0); <code> spans: identical (5); <math> spans: identical (12); XML parse: ok; forbidden strings: none.
- **sha256 of the realigned page:** `0aa10f7e3c83f0644e0bcdcb03ea013dcc7b792d7e09d117b7840458902305b4`.
- **Review package (page, diff, sources, prompt, runner), ready to run; session scratch, not durable:** `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/package/research-spacetime-cp-tests/`.
- **For site.json (the coordinator owns it):** None: the title and the card agree with the realigned text.
- **Generator:** The earlier record names a generator (build/handoff/spacetime-tests/page.py, entry build/handoff/entries/research-spacetime-cp-tests.json). The page now differs from its output; the next regeneration would undo these edits unless they are made there too.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

**Rounds: 3. Final verdict: PASS.** Round 3 reported no blocking finding. The status is left for the coordinator to set at merge.

The final round read the page with sha256 `0aa10f7e3c83f0644e0bcdcb03ea013dcc7b792d7e09d117b7840458902305b4`: its text with the large SVG blocks replaced by markers (as `new-page.html`, sha256 `b9ae7470f315a6a83eefc4228164bbed4703ee3672fb518ba204d2229f49061f`), the word diff against the page at 56981f8, the site rules, the glossary, the register of postulates, the determination theorem, the standards table, the page's earlier review record and the text of the pages it links to. The review outputs are in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai-out/`. The final round used prompt version 2 (the first prompt plus item 7: what the package lacks is a limit of the review, listed under what could not be checked, and not a finding against the page; the linked pages are given with their MathML flattened to text). Round 1 ran under the first prompt; rounds 2 and 3 ran under version 2. The blocking finding of round 2 was a real inconsistency of the page and was applied.

Findings and dispositions:

- **Round 1: CHANGES REQUIRED.**
  1. BLOCKING. The footer reads "QTAIM · Research"; the site convention is AIM for the method. *Disposition:* Applied: "AIM · Research". The build already rewrites this footer in the built page, but the source was wrong, and no other page of the twelve had it.
  2. ADVISORY. Point to the scripts and data behind "All numbers are from PySCF integrals and research scripts". *Disposition:* Rejected. The replacement offered is the sentence unchanged; section 8 already says that the test vectors and saved results are kept with the research scripts and that the file is not part of this site (item R8 of the earlier review), and no public path exists to cite.
  3. ADVISORY. Add the register code E9 after "selector postulate". *Disposition:* Rejected. The site rule is names, not codes; the glossary link carries the cross-reference.
- **Round 2: CHANGES REQUIRED.**
  1. BLOCKING. The opening says each case comes with a 4 x 4 matrix that a classifier can be tested against, while section 8 says that the file of matrices is not part of the site. *Disposition:* Applied. The sentence was in the page before the realignment, and it promised more than the site serves. It now reads: "Each case below comes with its derivation and its numbers; the 4 x 4 matrices that a classifier can be tested against are saved with the research scripts and are not part of this site." Section 8 already says the same of the file.
  2. ADVISORY. The sentence "The selector postulate takes J0 in the rest frame of the nuclei, and the basins of that field are the atoms" omits the hypotheses of the determination theorem. *Disposition:* Rejected. The sentence states the postulate, which says that the atoms are the basins; the hypotheses belong to the determination theorem, which says that the basins are fixed up to a set of zero volume. This page computes no basin, and the glossary link in the opening gives both. The text offered cites the register and the Lean file, which a public page does not.
  3. ADVISORY. The historical block cites src/QTAIM.c, line 1613, and the saved matrices; say that they are not served on the site. *Disposition:* Rejected. The text is unchanged by the realignment, section 8 already says that the file of matrices is not part of the site, and the library source is in the repository.
  4. ADVISORY. State where the residuals of the continuity check come from (basis, script) and that they are not served. *Disposition:* Rejected. The numbers and the sentence are unchanged by the realignment; the basis table of the page defines the dense basis (dense s, p, ratio 1.8, used below; the text of the reviewer gives ratio 2.0, which the table lists as another set), and section 1 says that all numbers come from PySCF integrals and research scripts.
  5. ADVISORY. Restate c = 137.03600 in the sentence that compares the width 1/c = 0.0072974 bohr with the computed 0.0072975. *Disposition:* Rejected. The value of c is stated in section 3, as the reviewer says, and the realignment changes no number.
- **Round 3: PASS.**
  1. ADVISORY. Replace "(src/QTAIM.c, line 1613)" by "(as implemented in the amalgamated source src/QTAIM.c)", because the line number cannot be checked and may go stale. *Disposition:* Not applied. The line number belongs to the historical block of section 8, which describes only the earlier amalgamation named by the SHA-256 prefix 27ea65a5a632 in the same block, so it cannot go stale; the text is unchanged by the realignment, and a page that passed a round is changed afterwards only for an error.
  2. ADVISORY. The same for "(src/QTAIM.c, line 1277)". *Disposition:* Not applied, for the same reason.
  3. ADVISORY. The sentence that the matrices, expected values, tolerances and results are saved as test vectors with the research scripts should say that the file is not part of the site. *Disposition:* Nothing to apply: the replacement offered is the sentence as it stands, and the sentence already says "that file is not part of this site".

What the reviewer could not check: it cannot open links or run commands, and it checks numbers only against the data in the package. Its own list for the final round:
- The actual test-vector file(s) (for example the stored 108‑matrix fixture and any test_vectors.json) and their contents: not provided in the inlined package, so I could not open or verify the matrices, expected signatures, tolerances and the precise stored results that the page summarises.
- The implementation files named in the page (src/QTAIM.c, any current-tree C files referenced by line numbers): not included in the package; I could not open them to confirm the cited line numbers or the exact behaviour asserted for jacobi/diagonalization tolerances.
- Any research scripts and PySCF integrals that produced the numerical tables and that would allow re-running or re-checking the computational steps (basis files, input decks, integrals): the page says these are saved with the research scripts and not part of the site; I could not run or inspect them.
- The saved matrices used in the historical classifier run and the current-tree C test fixtures mentioned in record.md: not included, so I could not independently re-run the classifier on those exact inputs.
- External web resources cited with live links (for example the NIST ASD retrieval pages under section 6): I could not open those URLs from the package; I therefore could not verify the fetch date or the live content beyond the record's statement.
- Binary or build artifacts and any referenced local execution logs (for example the build outputs and Wolfram checks described in record.md): not provided for independent review.

The reviewer's own account of what it checked in the final round (reported as given; the author did not verify it):
- Mathematics: re-derived and rechecked where the page shows the derivation; the key analytic claims (stationary state time-row zero and rank ≤ 3; rotating σ+π helical tangent in kernel; lifted-node leading-order ρ ~ |∇φ|²/4c²; Fierz identity;
- Numbers: the page's main numerical values (H₂⁺ energies and ω, lifted ρ and transverse curvature, c-series, Kr⁺/Xe⁺ splittings, classifier counts and tolerances) agree with the independent-review numbers reported in record.md where that file lists them;
- Citations and links: internal anchors referenced in the page (for example ../glossary/#selector and ../essay-qtaim-in-time/) exist in glossary-text.html and linked/essay-qtaim-in-time.html and support the sentences that cite them;
- Writing rules: the page follows the stated rules in standards.md and AGENTS-sections.md in all material respects: American English, opening as a neutral question, use of "atoms in molecules" (AIM) for the method, "QTAIM" used only for the library reference, no rhetorical questions, and no pr...
- Message fit: the page fits the site message: the calculation supplies fields; the action supplies balance laws but does not pick regions; the selector postulate and determination theorem are stated consistently with the register;

Run of the final round: Run 2026-12-11T20:46:13 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 96 s.
