# Independent Review: `research-toy-spacetime`

- **Verdict:** **passed** (2026-12-04, second round, section 6). It covers `site/articles/research-toy-spacetime.html` with SHA-256 `0d7b1989888b177bf95558ba9c0fa88f28fd8b5a93f0ab8514ed61d02b4736e7`, `presets.js` `08fd3e83a671...`, `toy-explorer.js` `3d521f017044...`, `toy.js` `394f3a3f9d53...` (unchanged), `toy-trajectory.svg` `5aab104b7e79...`. The items listed as not reproduced in section 3 remain not reproduced. The page, assets and library were not edited by the reviewer; nothing was committed or pushed.
- **First round:** not passed: changes required (R1 to R13) on SHA-256 `b54f8e76...`, kept in `build/handoff/research-toy-spacetime/reviewed-b54f8e76/`. Sections 1 to 5 describe that version.
- **Open item (not blocking):** Thom (1975), cited only for the names of the catastrophes, was not found in rfwb `spec/` and was not checked against a source. It carries `[record]`, read in earlier reviews as a bibliographic record whose content was not consulted.
- **First-round page:** `site/articles/research-toy-spacetime.html`, SHA-256 `b54f8e76fb260554bd177003aa4769b1743a602d526f5698bf186049e318c710`. Assets: `toy.js` `394f3a3f9d53...`, `toy-explorer.js` `264ed0d4f07a...`, `presets.js` `ead84e665acf...`; figures `toy-trajectory.svg` `fa10dd584c13...`, `toy-umbilic.svg` `40326e936326...`. All are byte-identical to branch `toy` at `d20f87e` (`/home/ecbrown/src/QTAIM-toy`).
- **Reviewer:** an AI reviewer agent (Claude) that did not write the page. 2026-12-04. No rfwb commit applies; the numbers come from `build/handoff/research-toy-spacetime/data/` and the `toy` branch.
- **Not edited:** the page, assets, entry, generators and worktree. Nothing was committed or pushed.
- **Reviewer scripts** (session scratch, not durable): `/tmp/claude-1000/s/316675546563/scratchpad/revtoy/` (`ev.py`, an independent evaluator by truncated Taylor series in x, y, z, t in pure Python, with the presets transcribed from the C source; `t1.py` to `t8.py`; `h.js`, `j.js`, `c.js`, `k.js`, `cc.c`, `web/touch.js`; `web/cdp.js`, headless Chromium; builds of `d20f87e` and of `719b6ac` plus `toy/`).

## 1. Mathematics

| Claim | Result |
|---|---|
| Exact versus model: one centre, point nucleus, hydrogenic functions at factor 1 with energies E_n is exact; several centres, Gaussians, other factors, smoothing and prescribed motion are not solutions; critical points, basins and `L = 0` are statements about the given function | correct |
| `K - G = -(1/4m) lap rho`, hence `L = 0` and `int K = int G` on a zero-flux basin | correct; a bounded-gradient cusp contributes no flux |
| Zero of rho: rank equals signature, in space and space-time | correct (minimum of a nonnegative function) |
| Zero rank at most 2 per coherent group (1 if real), 2n for n groups | correct: `H = 2 sum w (Re da psi Re db psi + Im da psi Im db psi)` |
| Stationary density: no spacetime rank 4 | correct |
| Rigid rotation: no spacetime rank 4 | correct: `v.grad4 rho = 0` identically with `v_t = 1`; differentiating, `H v = 0` where `grad4 rho = 0` |
| Two energies, vanishing oscillating part: no (4,±4) | correct for fixed centres: `rho_tt = -omega^2 (rho - mean) = 0`, and a definite matrix has no zero diagonal entry |
| Turning instants of a real two-energy model; all five 4D signatures | correct |
| No smooth (3,−3) point at a point nucleus | **false as written** (R3) |
| Subharmonicity for positive unsmoothed 1s combinations beyond `2/zeta_i` | correct: `lap psi^2 = 2 abs(grad psi)^2 + 2 psi lap psi > 0` |
| s-only one-centre critical sets are spheres of rank 1; rank 0 "not found" | **false**; two counterexamples (R4) |
| Euclidean flow: unstable directions equal positive eigenvalues for every c; only (4,−4) attracts | correct (Sylvester; nondegenerate points) |
| Lorentzian flow: (4,−4) is a saddle; eigenvalues can be complex | correct; "so the paths spiral" overreaches (R11) |
| Dimensionless parameters | scaling correct; the list is redundant and omits motion phases (R10) |

## 2. Numbers

| Quantity | Reviewer | Page |
|---|---|---|
| Six rows of the spacetime-type table (own evaluator, own Newton and Jacobi) | all positions, densities and eigenvalues agree to the printed digits | |
| `node-point` isolated zeros | z = ±1.02400, eigenvalues 0.3936, 0.3936, 0.5572 | consistent |
| `node-event` zero, rank 4 | 0.0025062, 0.39357, 0.39357, 0.55716 | agrees |
| H2+ analogue: fold, cusp event (own axis root finding) | 0.9874244 (at abs(z) = 1.5793, beyond a proton), 0.9973357 | 0.98742, 0.99734: numbers agree, **sentence wrong** (R1) |
| Exact values 0.9712, 0.997172 | found in `essay-qtaim-in-time` and its record | agree |
| `hyd-1s2pz` folds | 2.170099, 6.207482, 10.547679, 14.585062; abs(z) 2.813930 | agree |
| Umbilic | t = 4.488812, f_xxx = 0.39658 = −f_xyy, f_zz = −0.38232 | agrees |
| Swallowtail (own four-variable Newton) | z 1.1653413, t 15.337448, z3 0.9477627, amplitude −0.4588554, rho 2.70e-4, transverse/rho −4.000, unfolding Jacobian nonsingular; f5/rho −1528.6 (differenced f4) | agrees; "−1529.0" is a false decimal (R9) |
| Pitchfork-pair fold distance | R = 1.493175 | 1.4932 |
| Closed-form ball populations | 0.134483998, 0.411289090 (own quadrature) | agree |
| Coverage table, flow table, Euclidean basin counts, swallowtail log (rebuilt `toy_scan` at `d20f87e`) | identical to the data files | |
| C tests | 674 checks, 0 failures | agrees |
| JavaScript against the reviewer's series: 8 random points per preset, all 15 presets, value, gradient, Hessian, time derivatives | largest difference 4.6e-16 of the term scale | consistent with 2.5e-16 |
| Critical-point search at `719b6ac` (rebuilt, the five random reproducers) | six bond points missed; success (sum 1) in four cases; all six listed when seeded. Cases 89 and 95 carry flag 32, `QTAIM_CPS_BELOW_FLOOR_ZEROS` (zeros below the density floor discarded), which is not an unfinished-search flag and is excluded from the SILENT mask (`toy_cps.c:150-152`); the missed points lie above the floor of 1e-8 | agrees, with the flag to be named (R7); the 216-case totals were checked against `cps.log` only |
| `nna-capture-radius` with the capture radius set to 1.14e-3 | N = 0.0100622, converged | 0.01006 (author's log, used in R5) |
| The three close pairs rerun with rays on the nearest nucleus (`nearest_origin 1`) | closure 5.6e-7, −3.6e-6, −1.0e-6; abs(L) up to 3.4e-3, 5.0e-2, 1.68 | used in R5 |
| JavaScript against a fresh `toy_scan export` through the author's `check.js` | 1350 values, 2.49e-16; 82 points, none missed, mislabelled or added | agrees |
| "First found in": ring in `h4-cage`, cage in `umbilic`, although `h3-ring` and `h4-cage` come earlier | the scan samples t/T = 0, 0.173, 0.346, 0.519; `h3-ring` has no ring and `h4-cage` no cage then | consistent |
| Integrator reproducers (rebuilt): `scaled-m1-q1-Z20`, `random-1-19-gauss-s`, `nna-capture-radius` | closure 0.315 and abs(L) 59.7; closure 3.20e-5, abs(L) 6.8e-5; N = 0.0338698 converged | agree |

**Not reproduced:** the speed table; the full integrator scans, hence the family table, its flag counts and times; the computed N column of the shells table (only the closed-form balls); the fold-lost basin populations (only the fold distance); the 216-case search totals; the capture-radius run at the second distance from the pitchfork (0.03455, 0.02598).

### Library statements checked in source

| Statement | Source |
|---|---|
| Release 1.6.0 (`v1.6.0`, an ancestor of `816973b`) has neither `qtaim_basin_cubature` nor `qtaim_integrate_attractor_basin` | `git grep` and header at `v1.6.0` |
| At `816973b` (version macros 1.6) `qtaim_integrate_attractor_basin` is public and `qtaim_basin_cubature` is **internal** | `include/QTAIM.h:705`, `src/qtaim_internal.h:262` |
| Capture radius 0.12 × nearest attractor distance, held in [0.008, 0.04]; last nucleus within 0.3 bohr (`< 0.09`) | `src/QTAIM.c:2318-2324` at `816973b`; `toy/toy_testbed.c` copies both |
| `converged` uses N (and E), not L; radial panels share an L tolerance | `src/qtaim_basin.c:1039`, `:572` |
| Estimates do not bound the surface position (lateral ascent tolerance 3e-7 bohr per step) | `include/QTAIM.h:650-652` |
| `719b6ac` is untagged, follows `v1.6.0`; its version macros read 1.7.0 | `include/QTAIM.h:42-44` |
| The same capture clamp (0.12 ×, 0.008 to 0.04) is **present in release 1.6.0**, on its nuclear attractor list. It was not tested there; nothing in this review says 1.6.0 is or is not affected | `src/QTAIM.c:1951-1953` at `v1.6.0` |
| The integrator was not modified: `git diff 816973b d20f87e -- src include` is empty | diff |
| A radial panel is accepted only if its N, **L** and E errors meet their shares; otherwise it is halved, and at maximum depth counted in `n_unconverged_panels` | `src/qtaim_basin.c:572-598` |
| `converged` covers the angular estimates and unresolved rays; `n_unconverged_panels` is reported separately | `include/QTAIM.h:668-673`, `src/qtaim_basin.c:1100-1102` |

## 3. Explorer, build, house rules

- Headless Chromium on a one-page build made with `tools/build_site.py`'s `build_page` into scratch: no exceptions; every request local (page, three scripts, fonts); no `fetch`, XHR, import or remote URL in the scripts. At 360 px the document width is 360 (wide tables scroll in their wrappers).
- Keyboard: arrow keys move time and probe. A mouse click (1200 px) and an emulated touch (360 px) at three quarters of the time canvas set t/T = 0.7445; touch and mouse moved the probe at 360 px. No physical device was used. Buttons: all 13 ran. The scaling collapse behaves as described (charge factor 2: positions halved, densities times 8).
- Without JavaScript the `noscript` sentence shows; the figures and tables are static.
- Preset notes were checked against the searches. One is wrong (R2).
- Title Case: the `h1` to `h3` headings conform. Script ℒ: the page names no Lagrangian density; only the integrated L(Ω) appears, upright in text.
- Neutral question as lede; no "!"; the fragment parses with `ElementTree` when wrapped in one root; no `mathvariant="bold"`; no raw backticks.
- Citations: see the open item above. Both site links point to passed pages.

Not blocking: both canvases set `touch-action: none`, so on a phone a swipe that starts on them cannot scroll the page (`pan-y` on the time canvas would help); for `umbilic`, `cage-minimum` and `h4-cage` the default space-time coordinate z hides in-plane structure; after "(4,+4)" and "Isolated Zero" the spacetime table takes several seconds. Cite `d20f87e` rather than `a210ba9` if the notes are meant (the code is the same).

## 4. Required changes (exact text; apply in `page.py` / `summarize.py` and the asset source, then rebuild)

### R1. Section 6: two different saddles are merged into one

Between abs(cos) 0.98742 and 0.99734 there are five axis points. At 0.98742 a **new** non-nuclear maximum and saddle appear in a fold outside the protons (z = ∓1.58). At 0.99734 the **original** bond point between the protons runs into the cusp of the nearer proton.

Replace `Its saddle is born or dies in a fold at |cos ωt| = 0.98742 and runs into a proton cusp at |cos ωt| = 0.99734.` with

> Toward full swing, a non-nuclear maximum and a second bond point are born together in a fold beyond one proton at |cos ωt| = 0.98742, and at |cos ωt| = 0.99734 the bond point between the protons runs into the cusp of that proton, which then is no longer a maximum: three, five and three critical points. Away from full swing the events run in reverse.

### R2. `toy-explorer.js`, button "(4, 0)"

At the centre of `umbilic`, t = 0, the time eigenvalue is ρ_tt = −0.0374. Replace `At t = 0 the central ring point is a minimum in time.` with

> At t = 0 the central ring point is a maximum in time.

### R3. Section 4, point nucleus

A Gaussian centre carries a smooth (3,−3) maximum at its nucleus (a single Gaussian s function), and so does a Slater centre whose cusp terms cancel: for ψ = (e^(−r) − e^(−2r)/2)/√π, ρ = (1/4 − r²/2 + r³/2 + ...)/π, Hessian −I/π. On this model both the C and the JavaScript spatial searches list **no point at all** (the cusp test sees no cusp and the Newton search discards points on a Slater centre).

Replace the row `<tr><td>A smooth (3,−3) point at a point nucleus</td><td>the density has a cusp there; it is reported as its own class, without a Hessian</td></tr>` with

> `<tr><td>A smooth (3,−3) point at the centre of an unsmoothed Slater function where the density has a cusp</td><td>the density behaves there as ρ<sub>0</sub> + g·d + s|d| with s ≠ 0; a cusp maximum is reported as its own class, without a Hessian</td></tr>`

and add after the table

> `<p>Smooth maxima at a centre do occur with Gaussian functions, and also with Slater functions whose cusp terms cancel, as in ψ = (e<sup>−r</sup> − e<sup>−2r</sup>/2)/√π. The searches of this model do not list such a point on a Slater centre.</p>`

(Or fix the searches in both codes and drop the last sentence.)

### R4. Section 4, rank 0

(a) The exact superposition (1s + 2s)/√2 with the energies E_n has ∂ρ/∂r = ∂²ρ/∂r² = 0 at r = 3.859014, t = 3.177763: a sphere of rank 0. (b) `cage-minimum` with the second amplitude doubled has gradient and Hessian zero at the centre at t = 4.978609 (ρ = 0.0450, ∂³ρ/∂x∂y∂z = 0.116): an isolated rank-0 point (∂⁴ρ/∂x⁴ = 0.0148 ≠ 0, so the axes are not critical lines), reachable with the sliders.

Replace the row `<tr><td>An isolated critical point in a one-centre density of s functions only</td><td>the density is spherical: apart from the nucleus its critical sets are spheres of rank 1</td></tr>` with

> `<tr><td>An isolated critical point away from the nucleus in a one-centre density of s functions only</td><td>the density is spherical: away from the nucleus its critical sets are whole spheres, of rank 1 where ∂<sup>2</sup>ρ/∂r<sup>2</sup> ≠ 0 and of rank 0 where it vanishes too</td></tr>`

Replace `<p>Not found, without a proof that it cannot occur: a critical set of rank 0.</p>` with

> `<p>Rank 0 does occur, although the sampled scan counted none. In the exact superposition (1s + 2s)/√2 on one centre two critical spheres merge at r = 3.859014, t = 3.177763, and there the whole sphere has rank 0. In <code>cage-minimum</code> with the amplitude of the second energy doubled, the Hessian at the centre vanishes at t = 4.978609, an isolated point of rank 0.</p>`

(These numbers are the reviewer's; under the page's provenance rule the author should regenerate them into `data/`.)

Also in the two-energy row replace `where the oscillating part of a two-energy density vanishes` with `where the oscillating part of a two-energy density on fixed centres vanishes`.

### R5. Section 8: two rows of the family table need their scope

The "exact scaling" row shows closure 0.89, abs(L) 420 and three flags beyond tolerance with no explanation, which reads as a general failure. The pitchfork row shows no flag beyond tolerance although the copied caller rule changed the small basin's N by up to 0.024 (closure cannot see it), and "A basin born in the pitchfork above, by contrast, vanishes continuously" rests on smaller-radius runs that the page does not show. Commit `d20f87e` removed the section "Faults Found, For The Integrator Owners" that carried both explanations; `summarize.py` still computes its two tables (`cap`, `scale_rows`). The removal may be deliberate, so only the scoping below is required. The wording is past tense and tied to the commit, so a later fix does not falsify it.

**Required (a).** Replace `The integrator is that of commit 816973b of the library, with a requested tolerance of 10<sup>−5</sup> electrons; it was not modified.` with

> The integrator is that of development commit 816973b of the library, which follows release 1.6.0 and is not itself a release; it was not modified. The test bed called its internal cubature and copied two caller rules of <code>qtaim_integrate_attractor_basin</code> (capture radius and ray origin); the public function takes a wavefunction and was not called. The requested tolerance was 10<sup>−5</sup> electrons per basin, and a closure error counts as beyond tolerance only above that figure times the number of basins. Flag columns count cases.

In the first paragraph of section 8 replace `The basin integrator of the library sees a density only through callbacks, so the model plugs in directly.` with

> The cubature inside the library's basin integrator sees a density only through callbacks, so a test program built with the library sources can supply the model.

**Required (b).** After the paragraph of (a) add

> `<p>The large entries of the exact-scaling row come from pairs of nuclei 0.12, 0.044 and 0.012 bohr apart, scaled or muonic separations far below those of ordinary molecules, run with the copied ray-origin rule (the last nucleus within 0.3 bohr). In the two pitchfork cases nearest the bifurcation the population of the new basin depended on the capture radius (0.03455 and 0.03387 with the copied rule, 0.02598 and 0.01006 with a tenth of the saddle distance), a transfer between basins that closure and the flags of this table do not see.</p>`

and replace `A basin born in the pitchfork above, by contrast, vanishes continuously.` with

> With the smaller capture radius, the basin born in the pitchfork vanishes continuously.

**Required (c).** In the same added paragraph, before `In the two pitchfork cases`, insert

> In the case with |L| = 420 hartree the integrator reported convergence of its angular estimates while also counting 900 unconverged radial panels.

(Reviewer rerun of `scaled-m1-q1-Z54`: `converged 1`, `unconverged 900` on that basin. The test bed reads only `converged`.)

**Optional**, if a fuller account is wanted; add after (b):

> `<p>With rays started on the nearest nucleus the three close pairs closed within 4 × 10<sup>−6</sup>. At 0.12 and 0.044 bohr the basin populations were within about 2 × 10<sup>−5</sup> of the unscaled values; at 0.012 bohr 1.1 × 10<sup>−2</sup> electrons were still assigned to the wrong basin. |L| remained up to 3.4 × 10<sup>−3</sup>, 5.0 × 10<sup>−2</sup> and 1.7 hartree.</p>`

### R6. Section 8, L(Ω) and the random scan

The L paragraph states library behaviour in the present tense with no version beside it. Replace `<b>L(Ω) is not part of the convergence decision.</b> The radial panels are refined on L as well as on N, but the rule over the directions and the converged flag look at N (and the energy) only.` with

> `<b>L(Ω) was not part of the convergence decision.</b> At commit 816973b the radial panels were refined on L as well as on N, but the rule over the directions and the converged flag looked at N (and the energy) only.`

The L threshold is not the bare radial estimate, and the largest value comes from a case the notes say not to rely on (`random-1-14`, attractor list unconfirmed). Replace `17 basins have |L| beyond the radial estimate, the largest among converged cases 6.6 × 10<sup>−4</sup> hartree;` with

> 17 basins have |L| beyond the radial estimate plus 10<sup>−5</sup> (more for compact functions), the largest among converged cases with a confirmed attractor list 4.2 × 10<sup>−4</sup> hartree (6.6 × 10<sup>−4</sup> in one whose list is not confirmed);

In the family table the same 6.6 × 10<sup>−4</sup> may stay if the paragraph above is in.

### R7. Section 8, "next release"

Replace `The search of the next library release (commit 719b6ac) also takes a density callback.` with

> The critical-point search at the untagged commit 719b6ac, which follows release 1.6.0 and whose version macros already read 1.7.0, also takes a density callback.

Also replace `in 4 cases the search returned success with a sum of 1 and no flag of an unfinished search while such a point was missing` with

> in 4 cases the search returned success with a sum of 1 and no flag of an unfinished or truncated search while such a point was missing (two of the four carried the flag for zeros discarded below the density floor, which these points were above)

### R8. Section 7

`22-thread machine` is not this host (an i9-14900K with 32 logical processors; 22 is what a restricted process sees). Replace `on a 22-thread machine with a load average of 39.23` with

> on a machine with 32 logical processors, under a load average of 39.23

### R9. Section 3

Replace `f<sup>(5)</sup>/ρ = −1529.0` with `f<sup>(5)</sup>/ρ = −1529`.

### R10. Section 1, parameters

Only the product of exponent factor and μZ enters a function on a clamped or moving centre, so listing both is redundant. Replace `the ratios μ<sub>a</sub>Z<sub>a</sub>/(μ<sub>0</sub>Z<sub>0</sub>), the exponent factors,` with

> the inverse length of each function times a<sub>0</sub> (its factor times μ<sub>a</sub>Z<sub>a</sub>/(μ<sub>0</sub>Z<sub>0</sub>)),

and `and the motion amplitudes and frequencies.` with `and the motion amplitudes, frequencies and phases.`

### R11. Section 5

Replace `and eigenvalues can be complex, so the paths spiral and basins in the sense of QTAIM are not available.` with

> and eigenvalues can be complex, so that paths can spiral; basins in the sense of QTAIM are not available.

### R12. House style

- Section 6 table: `(the H2+ swing)` to `(the H<sub>2</sub><sup>+</sup> swing)`; `Schroedinger` to `Schrödinger`.
- The same strings reach the explorer as plain text: in `presets.js` (from `qtaim_toy_presets.c`) use `(the H₂⁺ swing)` and `Schrödinger`; in the `toy-explorer.js` note of button "(4,−2)" replace `the midpoint of the H2+ swing` with `the midpoint of the H₂⁺ swing`.
- Optional (passed pages are mixed, and the build title-cases only headings): Title Case table headers such as `First Found In`, `Cannot Occur`, `Complex Pair For Some c`.

### R13. Section 8, tense of statements about unreleased code

- `since a sphere of maxima is outside the integrator contract` to `since a sphere of maxima was outside the integrator contract at that commit`
- `it reports no convergence` to `it reported no convergence`
- `as its documentation of surface positions allows` to `as the header at that commit allowed for surface positions`
- `so they are points the search can resolve and its own seeding did not reach` to `so at that commit the search could resolve them and its own seeding did not reach them`

## 5. Outside the page (for the author of branch `toy`)

- `toy/repro/scaled-m206.768-q1-Z1-nearest-origin.toy` has `nearest_origin 0` in its header, so `toy_testbed repro` reruns the uncorrected case (closure 0.89), not the one `TOY_MODEL.md` item 3 describes. With `nearest_origin 1` it gives that item's result.

## 6. Second round: SHA-256 `0d7b1989...` (branch `toy` at `40eb11c`)

- The page and the four listed assets are byte-identical to `40eb11c`. The text diff against `b54f8e76` contains only the changes for R1 to R13 (R3 by text; the searches are unchanged), including the optional paragraph of R5, and the cited commit, now `c88edb3`. The section "Faults Found" was not restored (the author reports it had been lost by accident); the required scoping of R5 covers what the table needs.
- Script changes are the two preset strings, the "(4,−2)" and "(4, 0)" notes; both scripts pass `node --check`. The figure change is its `aria-label`. The page parses; no "!".
- The rank-0, cancelled-cusp and 900-panel numbers now have the author's own records (`data/reviewchecks.txt`, `data/repro-Z54.txt`); they agree with the reviewer's.
- `c88edb3` / `40eb11c` also rename a local variable in `toy_testbed.c` and set `nearest_origin 1` in the mislabelled reproducer (section 5).
- **Library statements with the 1.7.0 release imminent:** every statement of a fault or of a result is in the past tense or tied to `816973b` or `719b6ac`. The remaining present-tense description of library code (the cubature takes its density through callbacks and is internal) also holds on `release-1.6.1` at `ee93bfe`, as read in `src/qtaim_internal.h:356`; nothing was run there. No statement depends on the capture-radius behaviour persisting.

Recommended, not required (applying exactly these keeps the verdict; record the new SHA-256):

- In the list of references of section 8, `at that commit` comes before the commit is named (wording from R13). Replace `since a sphere of maxima was outside the integrator contract at that commit` with `since a sphere of maxima was outside the integrator contract at the commit tested (816973b)`.
- Under "What Passed", `while the integrator converges;` to `while the integrator converged;`, and `the cubature frame follows the attractors` to `the cubature frame followed the attractors`.
- `toy/qtaim_toy_presets.c` still has `H2+` and `Schroedinger`, so a fresh export would undo the two string changes in `presets.js`.

Follow-up (main session): applied the three recommended exact replacements of section 6; new page sha256 8c0b013be101b81bd9c91b2bb0e8347f20d4d4b586f14156ba7f424fed1645f5.

## Realignment (2026-12-11)

**Quick diff check: fresh Claude Sonnet 5.5 agent, low effort, 2026-12-11, PASS.** The realignment of this page is mechanical (names, terms and spellings only; no claim, number, equation, opening or framing changed), so it gets a quick check and not a full review. The agent was given only the old page, the new page, the word diff, the Writing and The site sections of AGENTS.md, the glossary and the standards table, and it confirmed four things: the diff changes no claim, number, equation, opening or framing; names follow the standard; spelling is American; the build log ends with 0 problems and the page parses as XML. The status is left for the coordinator to set at merge.

Changes: British spellings became American (center and centers 38 times, Colors, colored, Analogs); "space-time" became "spacetime" (five places, including a section heading and a table header); "QTAIM" became "AIM" in the title, one sentence, two link texts ("AIM in time") and the footer; "wall times" became "elapsed times" (the checker marked this as a term change, accepted as mechanical because it replaces a timing term in a sentence about run times); the aria-label of one inline SVG changed from "coloured" to "colored". The opening, every number, equation, table and citation are unchanged.

- **Author's self-checks:** the page parses as XML; the preview build reports 0 problems; comparison with the page at 56981f8: numeric tokens removed: none; numeric tokens added:   none; <svg> spans: 2 -> 2; removed 1, added 1; <script> spans: identical (3); <style> spans: identical (1); <code> spans: identical (34); <math> spans: identical (4); XML parse: ok; forbidden strings: none.
- **sha256 of the realigned page (the copy the agent checked):** `b30d7d3bca33d8b60abecb7bf2cb0ddcec07ae70e5f12699284083e7adab2b63`.
- **Not changed:** the page scripts still contain British spellings in interface strings: toy-explorer.js (11 lines: "Centre", "centres", "neighbouring", "colours", "licence"), presets.js (1 long line: "centre", "centres") and toy.js (2 lines: "licence", "centre"), all under site/assets/research-toy-spacetime; the earlier record pins their hashes, so they were reported and left. The inline SVG edit above changes bytes whose hash the earlier record may pin.
- **Generator:** the page and its assets come from the research code (branch toy; build/handoff/research-toy-spacetime). The next export would undo these edits unless they are made there too.
- **For site.json:** the title is in Title Case ("A Few-Parameter Model That Shows The Critical Points Of A Moving Density"); the page links elsewhere cite it in sentence case.
