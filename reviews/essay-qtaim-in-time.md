# Independent Review: `essay-qtaim-in-time` ("What does QTAIM look like when the electron density moves?")

- **Reviewer:** an AI reviewer agent (Claude), independent of the page's author. Not a human review.
- **Page:** `site/articles/essay-qtaim-in-time.html`; assets `site/assets/essay-qtaim-in-time/`
- **Generator and data:** `build/handoff/anim-h2p/` (`compute2.py`, `pop.py`, `an.py`, `an.json`, `render3.py`, `page.py`)
- **rfwb commit:** none (origin `qtaim`; PySCF research script). QTAIM `master` at `6739b05`, page uncommitted.
- **Verdict:** **passed.** Page sha256 `ddb1525a8e163a9a41d3f805d6eb6a5949b1dd819956ccbc55c37ebcdee5642a`. E17 and E18 are applied (fifth re-review, below).

## Re-review (changed items only)

Compared `build/handoff/anim-h2p/before-review.html` with the regenerated page, and viewed the new media.

- E1, E3: applied in the earlier wording ("inner pair destroyed", "outer pair born"). With the bullet now saying
  "toward full swing", they agree with section 4. Accepted.
- E2, E4 to E9: applied. Quoted exact values agree with `exact_pops.log` and with the reviewer's runs, except below.
- E10: applied; mp4 (96 frames, h264 yuv420p) frame 44 and GIF frame 50 show the cyan inner surface on top.
  `poster.png` equals the new `frame0.png`.
- XML parse and guardrail string checks pass.
- **E11 (required). The exact destruction value 0.9970 is wrong; it is 0.9972.** The fault is in the reviewer's own
  helper `both.py`, copied into the generator folder: its `axis_pts` discards critical points within 0.001 bohr of a
  proton, so `exact_run.log` (0.99701) loses the inner saddle before it reaches the nucleus. At cos = 0.9971 the
  saddle is still there, at z = -0.99956. The condition that the one-sided axial slope at the nucleus vanishes gives
  0.997172 (bases 14 x 8, 18 x 10, 22 x 12), as does the bisection in `exact.py`, which can be re-run for provenance.
  In `page.py` and the page, replace both occurrences of `0.9970` (section 5 table, exact row; first bullet) with
  `0.9972`. The other quoted values are unaffected.
- Not blocking: the exact values are typed into `page.py`; reading them from a data file would match the site rule
  better.

The sections below are the first review, of the earlier page.

## Method

Own scripts, two backends through the same code: (a) PySCF core Hamiltonian, aug-cc-pVQZ; (b) a non-Gaussian
variational solution in prolate spheroidal coordinates, `exp(-p(xi-1)) L_m(2p(xi-1)) P_n(eta)`, 14 x 8 per parity.
(b) gives E_g = -0.60263421, E_u = -0.16753439 (the known H2+ values at R = 2), unchanged between 10 x 6 and 18 x 10.
Surfaces were traced with an adaptive integrator; populations are line integrals with separate quadrature.

## Blocking findings

1. **The exact solution differs materially from the page's account of the inner pair.** Going from |cos wt| = 0.9
   toward 1: aug-cc-pVQZ goes 3 to 5 at 0.96919 (outer maximum and saddle appear) and 5 to 3 at 0.98749 (weak
   proton's maximum and inner saddle vanish). Exact: 0.97121 and **0.99717** (aug-cc-pV5Z: 0.9705, 0.9926). The
   Gaussian bases have no nuclear cusp. The film, made in aug-cc-pVQZ, shows three points at |cos wt| = 0.99518 where
   the exact solution has five (by the transition values, 12 of the 96 frame times have five points exactly, 8 in the
   film). The page gives no exact value and does not say this.
2. **Section 3: "They are evaluated separately here" is false** and contradicts the paragraph under the table
   (the sweep is dN/dt minus the volume term).
3. **Reynolds table: the six decimals are basis values.** Exact at t = 1.880: dN/dt -0.146202 against -0.147008 (0.5%),
   sweep -0.031338 against -0.032177 (2.6%), checked with two time steps. The "difference" column (2e-6 there) measures
   only continuity within the basis, not the error against the exact solution.
4. **Film: the colours are wrong in the half period with cos wt < 0 and five points.** `render3.py` paints the surfaces
   in list order, so where they coincide the orange (outer saddle) surface is drawn over the cyan inner surface; the
   outer part of the inner surface appears orange (frame 44, compare frame 3).
5. **Sections 4 and 5 use opposite directions without saying so.** Section 4 narrates the approach to full swing (a
   pair appears, then a different one disappears); the section 5 headers "pair born" (0.9875) and "pair destroyed"
   (0.9692), and its first bullet, are right only for the swing leaving full amplitude. A reader will take the labels
   as reversed.

## Derivation

- psi = (g exp(-i E_g t) + u exp(-i E_u t))/sqrt2, so |psi|^2 = (g^2 + u^2)/2 + g u cos wt, w = E_u - E_g.
- psi* grad psi = [g grad g + u grad u + g grad u exp(-i w t) + u grad g exp(+i w t)]/2; the imaginary part is
  j = (sin wt)(u grad g - g grad u)/2.
- del2 g = 2(V - E_g) g and likewise for u, so u del2 g - g del2 u = 2 w g u. Hence div j = w g u sin wt = -drho/dt.
- For a moving region, dN/dt = volume integral of drho/dt + surface integral of rho v_n; with continuity the first
  term is minus the outward flux of j.

## Verified

| Item | Result |
|---|---|
| psi, rho, j, `u del2 g - g del2 u = 2 w gu`, continuity, Reynolds transport, signs | re-derived, correct |
| Axial points at cos = 0, 0.9, 0.98, 0.9995 (VQZ) | reproduced; same count and types in the exact solution (nuclear maxima are cusps) |
| Sequence 3, 5, 3 and VQZ transitions 0.96919, 0.98749 | reproduced (labels wrong, finding 1) |
| Exact axial points at cos = 0.98 | -1.662, -1.191, -1.000 (nuclear cusp), -0.913, +1.000 |
| Off-axis critical points, rings | none found. Meridian half-plane grid on both gradient components, clean with no unresolved cells: aug-cc-pVQZ at cos = 0, 0.9, 0.97, 0.972, 0.98, 0.9866, 0.995, 0.998, 0.9995, -0.98; exact at cos = 0, 0.9, 0.97, 0.972, 0.98, 0.9866, 0.995. Exact at 0.998 and 0.9995 left 5 and 39 flagged cells that did not refine to a root (inconclusive); aug-cc-pVQZ at +-0.99999 likewise. Density along the near-nodal valley of g+u at 0.999 and 0.99999, both backends, decreases monotonically away from the axis (x to 7 bohr). Exact at cos < 0 was not run (mirror symmetry). A search, not a proof |
| Population range 0.0310 to 0.9690 | frame values reproduced; this is the range over frame times. Limit at cos = 1: 0.96916 above the node (exact 0.96915) |
| Populations at cos = 0.95694, 0.99518, 0.99946, -0.0327 (VQZ) | 0.95797, 0.96797, 0.96903, 0.48256; agree |
| Five-point rows (VQZ) 0.9866 and 0.9739 | 0.034093 / 0.000066 / 0.034159 and 0.036757 / 0.000682 / 0.037439; agree |
| Same, exact | 0.9866: 0.03411 / 0.00005 / 0.03416. 0.9739: 0.03678 / 0.00066 / 0.03743 |
| Exact solution at cos = 0.99518 (film shows three points) | five points confirmed; weak side 0.03204, weak proton's basin 0.000001 |
| Exact populations above the surface at cos = 0.95694, 0.99946, -0.0327 | 0.95797, 0.96902, 0.48251 (VQZ 0.95797, 0.96903, 0.48256) |
| Exact N at cos = 0.68359 | 0.850957 (VQZ 0.851019, page 0.85102) |
| Reynolds row t = 1.880 (VQZ) | dN/dt -0.147008, volume -0.114831, sweep -0.032177, minus flux -0.114828; agree |
| Same row, exact | dN/dt -0.146202, volume -0.114864, sweep -0.031338; volume and minus flux agree to about 1e-11 |
| Period 14.44 au = 0.349 fs | correct (exact 14.441) |
| Other Reynolds rows, TZ and 5Z table rows, half-period sum | compared with `an.json` / `page.py` only, not recomputed |
| Film | 96 frames, h264 yuv420p 1100 x 640; GIF 96 frames. Frames 0, 3, 4, 24, 44, 47 viewed: counts, population readout, orange only with five points agree; colours fail in frame 44 (finding 4). `five-point.png` shows five |
| XML parse (wrapped in one root); no `!`, backtick, `mathvariant`, `rgb(`; SVG colours `#rrggbb` | pass |
| Links and assets | four `h2p-*` pages are `passed` in `site.json`; assets exist. Full site build not run (entry not yet in `site.json`) |
| Citation | Bader 1990, tagged `[record]`; bibliographic record only |

## Required edits

Make them in `build/handoff/anim-h2p/page.py` and regenerate. So that the exact numbers have provenance, add an exact
prolate spheroidal computation to `build/handoff/anim-h2p/` (the reviewer's copy is `exact.py` and `both.py` in the
session scratchpad `rev6/`, which is not durable) and re-run it there.

The exact values quoted below are for comparison. The page's numbers must come from the author's own exact run, passed
through `an.json`.

**E1. Section 5 table header.** Replace
`<th class="num">pair born at |cos ωt|</th><th class="num">pair destroyed at |cos ωt|</th>`
with
`<th class="num">weak proton’s maximum present below |cos ωt|</th><th class="num">outer pair present above |cos ωt|</th>`
(the values stay in their columns).

**E2. Section 5 table,** add a last row "exact (prolate spheroidal)" with E_g, E_u, the two transition values and the
points at 0.98 (reviewer: −0.602634, −0.167534, 0.9972, 0.9712; −1.66, −1.19, −1.00, −0.91, 1.00).

**E3. Section 5, first bullet.** Replace the whole bullet with:
"All three bases and an exact prolate spheroidal solution of the two orbitals give the same sequence of three, five
and three critical points toward full swing. Where the outer pair appears is nearly converged (0.969 to 0.971 in
|cos ωt|; exact 0.9712). Where the weak proton’s maximum and the inner saddle vanish is not: the Gaussian bases, which
have no nuclear cusp, give 0.983 to 0.993, and the exact value is 0.9972. The film therefore shows three points at
|cos ωt| = 0.9952, where the exact solution still has five."

**E4. Section 1, after "... is 14.44 atomic units, 0.349 fs."** add:
"The film and the figures are computed in the aug-cc-pVQZ basis; section 5 says where this differs from the exact
solution."

**E5. Section 3.** Replace "They are evaluated separately here, and the first is also computed from the current as an
independent route." with "The volume term is computed from ∂ρ/∂t and, as a second route, from the flux of the current;
the sweep is obtained by subtracting the volume term from a numerical dN/dt."

**E6. Section 3, definition of the region.** Replace "Take Ω(t) as the region beyond the surface of the saddle
nearest the midplane." with "Take Ω(t) as the region on the upper side (the side the density moves to when
cos ωt &gt; 0) of the surface of the saddle nearest the midplane."
In section 1 replace "the population beyond the inner surface" with "the population above the inner surface".

**E7. Section 3, range.** Replace "The population runs from 0.0310 to 0.9690" with "Over the 96 frame times the
population runs from 0.0310 to 0.9690".

**E8. Section 4, after the five-point table** add (from the author's exact run):
"These are aug-cc-pVQZ values. The exact solution gives 0.0341, 0.00005 and 0.0342 at +0.9866, and 0.0368, 0.00066 and
0.0374 at +0.9739. In the exact solution the maxima at the protons are cusps at ±1 bohr."

**E9. Section 3, under the Reynolds table** add: "The table is in the aug-cc-pVQZ basis; its last column tests
continuity within that basis only. The exact solution at t = 1.880 gives dN/dt = −0.1462 and a wall sweep of −0.0313."
(again from the author's exact run).

**E10. `render3.py`.** Draw the inner (cyan) surface after the others, for example iterate
`sorted(enumerate(surfs), key=lambda p: p[0]==main)`; re-render `png/`, the mp4, the GIF, `poster.png` and
`five-point.png`.

## Optional

- `site/assets/essay-qtaim-in-time/symmetric.png` is not referenced by the page.
- `an.py` writes the energies E into `an.json` as typed constants; take them from the computation.

A re-review of the regenerated page is needed before `review.status` may become `passed`.

## Second re-review: new section 5, "Critical points in space and time", and renumbering

Reviewer: the same AI reviewer agent. Scope: the diff against `build/handoff/anim-h2p/before-st.html`, `st.py`,
`st2.py`, `st.json`, `spacetime.tex`. E11 is applied (no `0.9970` remains).

### Derivation, step by step

1. rho = (g^2 + u^2)/2 + g u cos wt, so drho/dt = -w g u sin wt. Zero if sin wt = 0 or g u = 0.
2. If sin wt = 0, grad rho = 0 is then the only condition.
3. On u = 0 (midplane): grad rho = g (grad g + cos wt grad u). By symmetry dg/dz = 0 and the in-plane derivatives of u
   vanish. Axial part g cos wt du/dz = 0 needs cos wt = 0; in-plane part g grad g = 0 needs the axis. Given the stated
   assumptions on g and u, only the midpoint at quarter periods remains.
4. d2rho/dt2 = -w^2 g u cos wt; grad drho/dt = -w sin wt grad(g u). At the midpoint, T/4: the z-t block
   [[rho_zz, b], [b, 0]] has determinant -b^2 < 0; x and y do not couple.
5. Node: rho = |psi|^2 with psi = 0 has Hessian 2 Re(d psi* d psi), rank at most 2, positive: across the surface
   grad(g+u), and time. Two real conditions in four dimensions give generically two-dimensional zero sets.
6. d/dt grad rho(r_c(t), t) = H v + grad drho/dt = 0, so H v = -grad drho/dt.

### Checks (own code, aug-cc-pVQZ)

| Item | Result |
|---|---|
| Midpoint, T/4 | rho 0.049338; eigenvalues -0.128184 (twice), -0.011383, +0.257885; (4,-2); agrees |
| Occupied proton, t = 0 | z 0.998846, rho 0.389120; -13.2546 (twice), -13.2365, -0.036829; (4,-4); agrees |
| Non-nuclear maximum, t = 0 | z -1.859156, rho 0.003165; -0.009457, -0.005855 (twice), +0.006185; (4,-2); agrees |
| Node on the axis | z -1.011434; nonzero eigenvalues 0.04871 (normal), 0.03673 (time); rank 2; agrees |
| Velocity | formula 0.2198018, finite difference of the tracked saddle 0.2198018; agrees |
| Figure | rendered: markers at the right times, heights and classes, mirrored at T/2 |
| Rank and signature invariance | correct at a critical point (Hessian transforms by congruence) for an invertible change of coordinates (E14) |
| Lorentz caveat | appropriate |
| Tail assumption | the page's statement is wrong (E13). Basis: u keeps the sign of z; midplane dg/dx < 0 and du/dz > 0 to 10 bohr; g changes sign at 9.53 bohr in the midplane and is negative in places from 7.24 bohr from the centre, max abs(g) there 2.3e-5. The author's `st2.py` itself prints min g = -1.09e-6 within 10 bohr. Exact: g > 0, dg/dx < 0, du/dz > 0 in the midplane to 10 bohr |
| Renumbering, cross-references, links | sections 5 to 7 and "section 6" correct; `research-certified-critical-points` is `passed` |
| XML (one root), no `!`, backtick, `mathvariant`, `rgb(`; SVG ids unique | pass |

### Required edits (in `page.py`, then regenerate)

- **E12 (wrong statement).** "At t = T/2 the first two reappear mirrored." The first two table rows include the
  quarter-period saddle. Replace with "At t = T/2 the two maxima reappear mirrored."
- **E13 (wrong statement).** Replace the whole second bullet of section 5 ("The list in steps 2 and 3 assumes ...") with:
  "The list in steps 2 and 3 assumes that u vanishes only on the midplane with ∂u/∂z not zero there, and that g does
  not vanish and falls steadily away from the axis; step 2 also rests on the search for spatial critical points. In the
  aug-cc-pVQZ basis g changes sign in the far tail, beyond about 7 bohr from the centre (at 9.5 bohr in the midplane),
  where |g| is of order 10<sup>−5</sup> or less. On the midplane circle where this happens g = u = 0, so ρ = 0 at all
  times: an artefact set of spacetime critical points that the list leaves out."
  (Add the 7 and 9.5 bohr computation to `st2.py` for provenance.)
- **E14.** Replace "under any smooth change of coordinates, including" with "under any smooth change of coordinates
  with a smooth inverse, including".
- **E15.** Replace "The instants of section 4, where a pair of spatial critical points appears or vanishes, are those
  where the spatial Hessian H becomes singular." with "In this basis the instants of section 4, where a pair of spatial
  critical points appears or vanishes, are those where the spatial Hessian H becomes singular; in the exact solution
  the destruction takes place at a proton’s cusp, where H does not exist."

Not blocking: the legend entry "(4, −2)" in the figure is oddly spaced.

## Third re-review: zigzagging inner-surface curves (reported by another agent after the pass)

Reviewer: the same AI reviewer agent. **The fault is real, and the earlier reviews missed it** (frames 0 and 47 were
viewed only at reduced size).

### Independent check (own LSODA trace, aug-cc-pVQZ, against `frames3.pkl`)

| Item | Result |
|---|---|
| Which curves | of all stored surfaces in the 96 frames, only the inner surface of frames 0, 47, 48, 95 (abs(cos wt) = 0.99946) reverses direction (737 to 745 times). The accurate curves have no reversal |
| Size | stored minus accurate z: about -0.018 to +0.018 bohr (about 3 px peak to peak in the 1100 px film), from the axis outward. The stored curve also stops at x = 4.2 bohr, its 900 points spent on the zigzag |
| Other frames sampled (1 to 4, 24, 44, 46, 49) | stored and accurate curves agree within 0.0003 bohr in view |
| Film, GIF, poster | **wrong**: a ragged, thickened cyan line, visible when enlarged in mp4 frames 0 and 47, GIF frame 0 and `poster.png`; the neighbouring frames are smooth |
| `five-point.png` (frame 3), page SVG figures | not affected |
| Population, frames 0 and 95 | accurate 0.9690256; page data 0.9690258 and 0.9690257 |
| Population, frames 47 and 48 | accurate 0.0309744; page data 0.0309745 |
| "0.0310 to 0.9690" | unaffected: the error is below 2e-7, because the density in the valley along the node is nearly zero |
| Half-period sum, "4 x 10^-7" | its maximum is at frame 1 and is the same without the four frames |
| Reynolds rows (frames 3, 12, 24, 40, 51, 72), five-point table, sections 5 and 6 | no use of the faulty curves (section 5 uses no surfaces); no published number changes at the printed precision |

The other agent's area difference (over 0.01 bohr^2) concerns a quantity this page does not publish; its value was not
rechecked.

### Cause

`surface()` in `compute2.py` is a fixed-step midpoint trace of the normalised gradient. In the narrow valley along the
node the step overshoots from one wall to the other. `pop.py` calls the same function.

### E16 (required)

1. In `build/handoff/anim-h2p/compute2.py` replace `surface()` with an adaptive, stiff-capable trace (tested here at
   cos wt = +-0.99946, 0.99518, 0, 0.9999, all saddles: no reversals, reaches x = 8):

       def surface(c,zb,xmax=6.0,h=0.015):
           from scipy.integrate import solve_ivp
           def f(l,p):
               d=rho_grad(P(np.array([abs(p[0])]),np.array([p[1]])),c)[1][0]; v=-np.array([d[0],d[2]]); return v/np.linalg.norm(v)
           ev=lambda l,p:p[0]-xmax; ev.terminal=True
           sol=solve_ivp(f,(0,4*xmax+8),[2e-4,zb],method='LSODA',rtol=1e-9,atol=1e-11,events=ev,dense_output=True,max_step=0.25)
           L=sol.t[-1]; p=sol.sol(np.linspace(0,L,int(L/h)+2)).T
           return np.vstack([[0,zb],p])

2. Re-run in order `compute2.py`, `an.py`, `pop.py`, `render3.py`, `page.py` (and anything `page.py` reads that depends
   on them). Take every number from the new `an.json`; the printed populations should not change, and the half-period
   figure must be whatever the new run gives.
3. Re-render and replace `h2p-superposition.mp4`, `h2p-superposition.gif`, `poster.png` (new `frame0.png`), and
   `five-point.png` from the new frame 3 (expected to look the same). If the timeline SVG is regenerated, its curves
   should be unchanged. `symmetric.png` is unreferenced; remove it or regenerate it too.
4. No change to the page's wording is required. A short re-check of frames 0, 47, 48, 95, the poster, the GIF and any
   changed number is needed before the status returns to `passed`; if the page is already published, replace these
   media there as well.

## Fourth re-review: E16 applied

Reviewer: the same AI reviewer agent. Page sha256 `9f34e2d085ce2b67005e2251db562c4e2f2cb249f7847d4e6f1fa5bac4a9f70d`. Compared with `build/handoff/anim-h2p/before-e16/`.

| Item | Result |
|---|---|
| `compute2.py` | `surface()` replaced as required; `an.py`, `pop.py`, `render3.py`, `page.py` unchanged |
| `frames3.pkl` | no stored curve in any frame reverses direction; all reach x = 6; frames 0, 47, 48, 95 included |
| mp4 (96 frames), GIF (96 frames) | frames 0, 47, 48, 95 viewed enlarged: smooth |
| `poster.png`, `five-point.png`, `symmetric.png` | equal the new `frame0.png`, `png/f003.png`, `png/f024.png`; poster viewed |
| Page changes | six sixth-decimal cells in the Reynolds table; both SVG figures identical |
| New dN/dt and sweep cells | converged: tracing and sampling at spacing 0.012 and 0.003 round to the printed values |
| Population range, five-point table | unchanged at printed precision (0.030974 to 0.969026) |
| Flux column | **not converged in the printed last digit, in all six rows** (author's finding confirmed and extended) |
| Half-period statement | **false as worded** (missed in earlier reviews): the maximum is 4.37e-7, which is not within 4e-7 |

Flux, midpoint sampling at spacing 0.012 / 0.006 / 0.003 / 0.0015 (converges quadratically):

| t | 0.012 (printed) | 0.006 | 0.003 | 0.0015 | volume term |
|---|---|---|---|---|---|
| 0.527 | -0.02487391 | -0.02487346 | -0.02487335 | -0.02487332 | -0.02494126 |
| 1.880 | -0.11482951 | -0.11482826 | -0.11482795 | -0.11482787 | -0.11483112 |
| 3.686 | -0.18233101 | -0.18232925 | -0.18232881 | -0.18232870 | -0.18263209 |
| 6.092 | -0.06099807 | -0.06099723 | -0.06099702 | -0.06099696 | -0.06081343 |

t = 7.747 and 10.906 mirror 0.527 and 3.686 with the opposite sign. The t = 1.880 limit also agrees with the reviewer's
separate quadrature in the first review (-0.11482784).

**Decision: it must be fixed.** The table prints six decimals and a difference between two of them; at t = 1.880 that
difference is printed as 2 x 10^-6 and is 3 x 10^-6.

### Required edits

- **E17.** In `build/handoff/anim-h2p/pop.py`, in the Reynolds-row loop, replace `fl=-flux_j(c,sn,s)` with
  `fl=-flux_j(c,sn,surface(c,z,xmax=8.0,h=0.0015))`; re-run `pop.py` (after `an.py`) and `page.py`. Expected flux
  cells, in row order: -0.024873, -0.114828, -0.182329, -0.060997, +0.024873, +0.182329. Expected differences:
  7 x 10^-5, 3 x 10^-6, 3 x 10^-4, 2 x 10^-4, 7 x 10^-5, 3 x 10^-4 (only the second changes). All other numbers and the
  media stay as they are.
- **E18.** In `page.py` replace "and values half a period apart add to one electron within {sci(d['sym'])}." so that
  the page reads "and values half a period apart add to one electron within 5 × 10<sup>−7</sup>." (an upper bound; the
  computed maximum is 4.4 x 10^-7). Better, compute the bound by rounding `d['sym']` up.

## Fifth re-review: E17 and E18

Reviewer: the same AI reviewer agent. Page sha256 `ddb1525a8e163a9a41d3f805d6eb6a5949b1dd819956ccbc55c37ebcdee5642a`. Replacing, in the 9f34e2d0 page, the six flux cells, the one
difference cell (2 to 3 x 10^-6) and "within 4 x 10^-7" (to 5 x 10^-7) gives this page byte for byte. The values are
those E17 expected. `pop.py` differs only as E17 required; `page.py` adds `sci_up`, which rounds the bound up. The page
parses as XML. Media file times are those of the E16 render. **Passed.**

## Realignment (2026-12-11)

The 1.11.0 realignment tells every page of the site in the same four steps: the calculation supplies the fields; the action gives balance laws that hold for every region and does not choose the regions; the selector postulate (the electron number density J0 in the rest frame of the nuclei) fixes the atoms; the atomic properties, closure and L(Omega) among them, are reported as computed. This section records what changed on this page after the verdict above. That verdict applies to the earlier text.

- **Changes:** Section 3 no longer says that the zero-flux condition is "imposed" at each instant: the atoms are the basins of the gradient flow of the instantaneous density (the selector), the balance law holds for any moving region, and the selector supplies the surface that bounds this one. Section 7 is reworded in the same terms.
- The lede says "superposition" where it said "mixture" (a statistical mixture would have no interference term).
- AIM replaces QTAIM for the method (title, eyebrow, heading, section 7, footer); "artefact", "centre", "relabelling" and "tunnelling" are respelled; the first use of "selector" links to the glossary.
- **sha256:** before this realignment `8e5a8f1fb0b0c2ed94ba0fc4d4fe5120487fc4cb0e8ef117f2f98274e8d889dc`; after `a8e8b220db52811f09a2de2995312cf308fb641085cb39bcd80bf4a28143578d`.
- Self-checks before submission: the preview build reports 0 problems; no pinned drawing was edited; American spelling (an en_US and en_GB dictionary comparison and a stem search); no "wall"; no quotation; no numeric token differs between the old and the new text.
- Full review: see the next section. The page's status is left for the merge.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Reviewer:** the Wolfram AI (`LLMSynthesize` with model gpt-5-mini through Wolfram AI Access), a model of a different family from the page's author. It reads the inlined text of the package (the new page, the diff, the old page, the earlier record, the register, the Lean statements, the glossary and a guard report of mechanical checks), and its output is not infallible: each finding was judged and is listed below with its disposition.
- **Rounds:** 1. **Final verdict:** PASS (no blocking finding). **sha256 of the page the final round read:** `a8e8b220db52811f09a2de2995312cf308fb641085cb39bcd80bf4a28143578d`.
- **Findings and dispositions:**
  - Round 1, finding 1 (NOTE): "equal superposition" is the right description of the state of section 2, better than "mixture"; it suggested an optional comma. **No change.** The comma is a matter of taste.
  - Round 1, finding 2 (NOTE): the new first sentence of section 3 (the atoms are the basins of the gradient flow of the instantaneous density, so each interatomic surface obeys the zero-flux condition) is accurate and agrees with the register and the glossary; optional punctuation. **No change.** Confirms the wording.
  - Round 1, finding 3 (NOTE): it re-derived the continuity equation and the Reynolds transport identity of section 3; optionally name the continuity equation in the sentence on the first term. **Rejected.** The continuity equation is derived in section 2, and the sentence already says "by continuity".
  - Round 1, finding 4 (NOTE): the velocity formula H v = -grad d rho/dt and its value are consistent with the time derivatives of section 5. **No change.** Unchanged text; confirmed.
  - Round 1, finding 5 (NOTE): section 7 fits the four steps and attributes atomhood to the selector, not the action; it suggested naming the selector postulate by file name. **Rejected.** The first use of the selector links to the glossary; a repository path in the prose would break the rule of names, not codes.
  - Round 1, finding 6 (NOTE): the provenance sentence (PySCF and a research script, not the QTAIM C library) is correct and QTAIM names only the library; it suggested adding the PySCF version. **Rejected.** The sentence is unchanged and the version is not part of this change or of the package.
  - Round 1, finding 7 (NOTE): the one reference (Bader 1990) is correct. **No change.** Confirmed.
  - Round 1, finding 8 (NOTE): the caveat on the basis artifact (the sign change of g in the far tail) is clear and cautious. **No change.** Unchanged apart from American spelling; confirmed.
  - Round 1, finding 9 (NOTE): the American spellings and the AIM naming follow the rules. **No change.** Confirmed.
  - Round 1, finding 10 (NOTE): the sentence "The balance law below holds for any moving region, and the selector supplies the surface that bounds this one" is consistent with the register; it offered an optional elaboration. **Rejected.** The sentence is already specific; the elaboration repeats it.
- The reviewer re-derived the state, the density, the current, the continuity equation, the Reynolds identity and the velocity formula; it could not recompute the numerical tables, which rest on the reviews already recorded above.
- **What the reviewer could not check:** it cannot open links or run commands, so it did not follow links, build the page, open the drawings (elided in its package) or run the Lean proofs (it saw statement excerpts); it checks numbers only against the data in the package, which holds the page's own text and no archived calculations. The guard report supplied the mechanical checks (XML, build, links, spelling, joined words).
