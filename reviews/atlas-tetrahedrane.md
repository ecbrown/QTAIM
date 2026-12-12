# Independent review: `atlas-tetrahedrane` and the home-page molecular graphs

- **Verdict, atlas page (`atlas-tetrahedrane`): passed** (re-review of the changes below).
- **Verdict, home-page molecular graphs section: passed** (same re-review). The section is still not gated by
  `site.json`: any docs build from the current template publishes it.
- **Reviewer:** an AI reviewer agent (Claude), independent of the author. Not a human review.
- **Pages:** `site/articles/atlas-tetrahedrane.html` with `site/figures/atlas-tetrahedrane/`; the new section of
  `site/index.template.html` (uncommitted diff) with `site/assets/home-graphs/`.
- **Generators and data:** `build/handoff/atlas-tetrahedrane/` (git-ignored). QTAIM `master` at `ae8c276`, pages
  uncommitted; rfwb preview build at `6af3420`; reference data in `rfwb-wp9-tetrahedrane` at `09aedbb`. `master`
  advanced to `bdf04fd` during the review (other pages); the files reviewed here did not change.

## Re-review of the applied changes

Scope: the diff against `build/handoff/atlas-tetrahedrane/reviewed/`, touch gestures, and "Face the slice". The rest of
the record below is the first review and was not repeated.

- **Diff.** U1 to U8 and V1 to V9 are applied as written. `viewer.js` is byte-identical to the reviewer's tested
  patch. `water.js` differs only in `extent` (3.47 to 4.6). `viewer.css`, both home SVGs and the figure files are
  unchanged. `tetrahedrane.topo.json` differs only in `angles` (`reangle.py` merges just those). The article differs
  only in the style block, the viewer's `data-view` and `data-zoom`, and the angle table, which now reads 79.89, 79.95,
  79.53 and 132.15, 132.11, 132.39, equal to the reviewer's values. The article and the home section parse as XML,
  with no `!` or backticks. Preview build in a temporary worktree: 65 pages, 0 problems.
- **Touch** (headless Chromium emulation at 390 px; both home viewers and the article viewer; no physical phone or
  Safari). Vertical swipes scroll the page and leave the model unchanged. Horizontal swipes turn it without scrolling,
  including after pinches and cancelled scrolls; a sideways start followed by a vertical move also tilts. Horizontal,
  diagonal and vertical pinches act on the model without page scroll or page zoom, and a spread then a squeeze returns
  to the starting size. Jittered taps pick 22 tetrahedrane points on a 121-tap grid and all 5 water points. Both tilt
  buttons work. No console errors or failed loads.
- **"Face the slice"** at 1000 and 390 px: both water slices are inside the canvas with margin. In the tetrahedrane
  mirror plane x = y the contours are whole, and only the faint pane rectangle runs past the top and bottom of the
  canvas. In the other two tetrahedrane planes the outer contours end at the edges of the computed slice rectangle, not
  at the canvas, as the home note allows ("as far as each plane reaches them").
- **Not blocking:** the outermost water contour is interrupted at the top edge of the slice rectangle, because the
  computed plane stops at z = 3.4 bohr (`topo.py`, water `plane` extents; 3.7 should close it, not tried).
- **Remaining before publishing:** register the page in `site.json` and set its review status (recommended item 1).
  The other recommended items stay optional.

## First review: verdict and findings

The first verdict, on the versions kept in `reviewed/`, now resolved:

- Changes required. No topological error was found. One numerical error: the 0.6 bohr column of the
  bond-path angle table is off by 0.03 and 0.02 degrees (U8). The other required changes are usability and clarity
  faults of the viewer and layout (U1 to U7). Each item has replacement text or code. The viewer and style replacements
  were tried on a scratch copy of the preview build; the U8 code was tried against the author's tracer; the U7 prose
  was not rendered. No page was edited.
- **The home section is not gated by `site.json`:** any docs build from the current template publishes it, whatever
  this verdict says. Hold the build, or the template change, until the required changes are in.

## Verified independently (own PySCF code)

| item | page | reviewer |
|---|---|---|
| tetrahedrane E / hartree | −153.656264 | −153.65626371 (re-optimised from a perturbed start) |
| −V/T; C–C; C–H / bohr | 2.000200; 2.7600; 2.0042 | 2.000200; 2.7600; 2.0042; coordinates agree to 7e-9 |
| internal stability; basis functions | stable; 148 | stable; 148 |
| water E; geometry | (viewer) | −76.05957882; O–H 1.7802 bohr, 106.51°; coordinates agree to 3e-8 |
| tetrahedrane critical points | 8, 10, 4, 1; sum 1 | 8, 10, 4, 1; 8 − 10 + 4 − 1 = 1 (22536 Newton starts) |
| water critical points | 3, 2, 0, 0; sum 1 | 3, 2, 0, 0; 1 |
| positions, ρ, ∇²ρ, eigenvalues, ε (table, viewer readouts) | | agree to the printed digits |
| maxima off nuclei: H, C | 0.0338, 3.4e-6 | 0.0338, 3.38e-6 |
| C–C / C–C angle at 0.1, 0.3, 0.6 bohr | 79.89, 79.95, **79.50**° | 79.89, 79.95, **79.53**° (U8) |
| C–C / C–H angle | 132.15, 132.11, **132.41**° | 132.15, 132.11, **132.39**° (U8) |
| C–C path length; bond point off line; out of face plane | 2.7914; 0.1527; 0.0882 | 2.7914; 0.1527; 0.0882 |
| N(H), N(C) | 0.8900, 6.1101 | 0.89004, 6.10996: own ray bisection from the H maximum with PySCF, 32 x 10 rays, C by difference; no libqtaim |
| G(H), G(C) / hartree | 0.5665, 37.8400 | 0.5665, 37.8399 (same method) |
| 6-31G** interval record | 23 points | 23; own PySCF density at the recorded positions, Newton shift 2e-9 bohr, signatures 8/10/4/1 |
| libqtaim 1.5.0 finder on def2-TZVP | 8, 10, 0, 1; −3 | same, on the reviewer's own WFX export |
| first-run and second-run counts, seeds, leftovers (34 of 35 and 1) | | agree with the author's JSON files (not re-run) |
| Multiwfn carbon range 6.0250 to 6.0796 | | agrees with the stored file |

The own basin integration uses the azimuth sector 30 to 90 degrees about the C–H axis (bounded by two mirror planes),
times six. Its uncertainty is about 2e-4 electron, set by the ascent step: with steps up to 0.25 bohr it gave
N(H) = 0.8898 (40 x 12 rays, unchanged at 24 x 8 rays and at 160 radial points); with steps up to 0.08 bohr, 0.89004. It
confirms the page's populations to that level, not to its 2e-6 grid-to-grid change.

`page.py` fills the tabulated values from the computed JSON files; the constants typed into its prose (8 bohr box
margin, 1500 iterations, library version 1.5.0) match the scripts.

Not independently repeated: volumes, atomic L, the critic2 difference (8.3e-5) and the all-atom comparison
(1.1e-6, 3.8e-3). These were checked only against the author's JSON files.

**libqtaim rerun** (read-only, reviewer's own WFX export). Tetrahedrane with 1.5.0, symmetry routine, 24 x 48:
ΣN − N = 3.84e-3, ΣL = −2.59e-3, ΣG − T = 3.49e-3, N = 6.11096 and 0.89000, volumes 87.91 and 44.15, matching the page's
coarse row and its change column. The tetrahedrane 48 x 96 run was stopped unfinished on a heavily loaded machine, so the
fine row and the final volumes and L rest on the author's JSON. Water with 1.5.0 at 48 x 96 agrees with the author's
stored N(O) = 9.25696 (closure 4e-7).

**Viewer data against the computed field.** All 28 critical points and their readout values agree. Bond-path
vertices lie within 0.025 bohr of retraced paths. Largest vertex distances from paths retraced uphill from the far end:
gradient curves 0.023 bohr (water 0.010), apart from one curve ending at the cage point, 0.21 bohr from its retraced
path where retracing is sensitive; mirror-plane paths 0.013; red traces 0.037. The coordinates are stored to 0.01 bohr
and the polylines decimated. Chord directions follow the gradient (99th percentile about 5 degrees). Surface rays end at
saddles or at the floor; for the carbon–carbon surface, a 2429-point grid in one such mirror plane gives 656 points
flowing to the bond point and exactly the same 656 covered by the drawn triangles. Contour vertices lie within 0.01 bohr
of their level. x = y is a mirror plane (ρ equal to 6e-14); water's two slices are its mirror planes. Both home SVGs are
byte-identical to the figure copies, and the three article figures are inlined unchanged.

**References** (checked on the web): Bader, Clarendon/Oxford University Press 1990: correct. Maier, Pfriem, Schäfer,
Matusch, Angew. Chem. Int. Ed. Engl. 17, 520–521 (1978), "Tetra-tert-butyltetrahedrane": correct (Crossref,
10.1002/anie.197805201). Sun et al., J. Chem. Phys. 153, 024109 (2020): correct (Crossref, 10.1063/5.0006074).
A search found no report of isolated parent C4H4 tetrahedrane (not exhaustive).
The `[record]` tags follow the use on other pages of the site, and these record checks support them.

**House rules and build.** The article fragment, the new home section and both built `<main>` elements parse with
ElementTree. Whole built pages and the template do not, because of the unescaped `&` in the Google Fonts link, which
predates this change. No `!`, backticks, `mathvariant`, `rgb(` or duplicate ids in the article; SVG colours are
hexadecimal. Opening is a neutral question; nobody is quoted. Preview build in a detached temporary worktree with a
temporary `site.json` entry: 64 pages, 0 problems. At 1000 and 390 px the document does not scroll sideways, the
console is empty and nothing fails to load. The only external requests are the site's existing Google Fonts; the new
section and viewer add none. In headless Chromium, mouse drag, Ctrl-wheel zoom, plain-wheel page scroll, hover, tap,
arrow/plus/minus keys, two-finger gestures, Tab focus (visible outline), every checkbox and button, auto-turn, dark theme and the no-script
fallback work, subject to the faults below.

## Required changes (first review; all applied)

- **U1. Bond points are half hidden.** Several green points show as crescents or "C" shapes (C–H and C–C), at both
  widths: long decimated segments are depth-sorted over their own point and its white casing erases it. Apply V1.
- **U2. Touch.** A vertical swipe scrolls the page and also turns the molecule; tilting is possible only by starting
  sideways; two fingers neither zoom the page nor the model, they only turn it erratically; and a tap whose finger moves
  a few pixels picks nothing (30 slightly jittered taps over a grid picked no point; after the fix the same taps picked
  8 different points). Apply V3 to V7 and V9.
- **U3. "Labels" does nothing for bond, ring and cage points below 450 px**, including the article viewer, which opens
  with labels on and whose names the table uses. Apply V2. With all 23 names then shown on a phone, the present view
  (azimuth 14, tilt 17) piles them up around C1 and hides ring points, so also, in `page.py`, replace
  `data-view="14,17" data-layers="points,labels"` with `data-view="20,2" data-zoom="1.35" data-layers="points,labels"`
  (`data-zoom` needs V3). At 390 px the new view separates the names; at 1000 px all 23 points can be hovered.
- **U4. Water is clipped.** Curves run off the canvas, and "Face the slice" cuts the top of the contours. In
  `site/assets/home-graphs/water.js` replace `"extent":3.47,` with `"extent":4.6,`; in `data.py`, after the line that
  sets `out['extent']`, add `    if name == 'water': out['extent'] = 4.6`.
- **U5. The three article figures are 240 px wide on a 390 px phone** (default `figure` margins), with labels near
  4 px. With U6, in `page.py` (then regenerate) replace

  `.atlas-fig svg { max-width: 760px; } .tablewrap th, .tablewrap td { padding: 5px 8px; }`

  with

  `.atlas-fig { margin-left: 0; margin-right: 0; overflow-x: auto; grid-template-columns: minmax(0, 1fr); } .atlas-fig svg { max-width: 760px; min-width: 620px; } .tablewrap th, .tablewrap td { padding: 5px 8px; } .tablewrap th.num { white-space: normal; }`

  Viewed at 390 px: the drawing is 620 px and scrolls sideways inside its box; the caption stays at the box width.
- **U6. At 1000 px the atomic-property table is cut off** (1147 px in 918: last column hidden, caption cut), and the
  table before it scrolls slightly (936 px). Fixed by the style in U5; all six tables then fit at 1000 px. On phones
  they still scroll, as elsewhere on the site.
- **U7. The home section does not say what the lines are.** Curves are blue, red or teal (teal is also the key's
  "surface bounding a hydrogen"), and slices add red lines and unlabelled contour levels. In
  `site/index.template.html` replace

  `add a plane slice to see the density contours.`

  with

  `add a plane slice to see the density contours. Drag sideways or use the arrow keys to turn, and point at or tap a critical point to read its values. The thin curves around the atoms are gradient paths, blue from carbon, red from oxygen, teal from hydrogen. In the slices, grey lines are contours of the density at 0.001, 0.002, 0.004, 0.008, 0.02, 0.04, 0.08, 0.14, 0.2, 0.26, 0.32, 0.4, 0.8, 2 and 8 atomic units (as far as each plane reaches them); in mirror planes, blue lines are gradient paths and red lines are traces of surfaces through saddle points.`

- **U8. The 0.6 bohr angles are wrong in the second decimal** (79.50 and 132.41; correct 79.53 and 132.39). `topo.py`
  interpolates linearly between path vertices 0.07 bohr apart there. In `topo.py` replace

```
                        n = int(np.argmax(d < rad)); s = (d[n - 1] - rad) / (d[n - 1] - d[n])
                        x = q[n - 1] + s * (q[n] - q[n - 1]); t.append((x - A) / np.linalg.norm(x - A))
```

  with

```
                        n = int(np.argmax(d < rad)); m = slice(n - 2, n + 2)
                        x = sum(q[m][a] * np.prod([(rad - d[m][c]) / (d[m][a] - d[m][c]) for c in range(4) if c != a]) for a in range(4))
                        t.append((x - A) / np.linalg.norm(x - A))
```

  then rerun `topo.py tetrahedrane` and `page.py`. With the author's tracer on the unrounded paths this gives 79.89,
  79.95, 79.53 and 132.15, 132.11, 132.39, equal to the reviewer's independent values. (Applying it to the rounded paths
  stored in `tetrahedrane.topo.json` spoils the 0.1 bohr column, so rerun the tracer.)

### Viewer replacements (`site/assets/home-graphs/viewer.js`)

V1 and V2 answer U1 and U3. V3 to V7 and V9 answer U2 and belong together (V7 uses the state added by V3). V8 is
recommended, not required: today the arrow keys turn the front of the molecule opposite to the arrow, unlike dragging.
After all nine: a vertical swipe leaves the model unchanged while the page scrolls; horizontal, diagonal and vertical
pinches zoom the model both ways without zooming the page; keys, mouse, buttons and checkboxes still work (rerun on the
final V1 to V9 text); no console
errors (headless Chromium emulation; no physical phone or Safari tested).

**V1** (bond polylines are subdivided, so bond points are no longer half hidden by their own path). Old:

```
    D.bonds.forEach(function (b) { line(null, decode(b, sc), "bond"); });
```

New:

```
    function fine(pts) {
      var out = [pts[0]], i, k, n;
      for (i = 1; i < pts.length; i++) {
        var a = pts[i - 1], b = pts[i];
        n = Math.max(1, Math.ceil(Math.hypot(b[0] - a[0], b[1] - a[1], b[2] - a[2]) / 0.12));
        for (k = 1; k <= n; k++) out.push([a[0] + (b[0] - a[0]) * k / n, a[1] + (b[1] - a[1]) * k / n, a[2] + (b[2] - a[2]) * k / n]);
      }
      return out;
    }
    D.bonds.forEach(function (b) { line(null, fine(decode(b, sc)), "bond"); });
```

**V2** ("Labels" works on narrow screens; delete the line). Old:

```
        if (w < 450 && c.k !== "max") return;
```

New:

(nothing; delete the line)

**V3** (state for a per-figure initial zoom and a selected point). Old:

```
    var az = hm ? +hm[1] : def[0], tilt = hm ? +hm[2] : def[1], zoom = 1;
```

New:

```
    var zoom0 = +(root.getAttribute("data-zoom") || 1);
    var az = hm ? +hm[1] : def[0], tilt = hm ? +hm[2] : def[1], zoom = zoom0, picked = null;
```

**V4** (tilt buttons for touch). Old:

```
    button("Zoom in", function () { setZoom(zoom * 1.2); });
```

New:

```
    button("Tilt up", function () { rotate(0, 10); });
    button("Tilt down", function () { rotate(0, -10); });
    button("Zoom in", function () { setZoom(zoom * 1.2); });
```

**V5** (Reset honours them). Old:

```
    button("Reset", function () { az = def[0]; tilt = def[1]; zoom = 1; stop(); ask(); });
```

New:

```
    button("Reset", function () { az = def[0]; tilt = def[1]; zoom = zoom0; picked = null; stop(); ask(); });
```

**V6** (ring around the selected point). Old:

```
      ctx.globalAlpha = 1;
      ctx.font =
```

New:

```
      ctx.globalAlpha = 1;
      screenCps.forEach(function (t) {
        if (t[3] !== picked) return;
        ctx.beginPath(); ctx.arc(t[0], t[1], t[2] + 3, 0, 2 * Math.PI);
        ctx.lineWidth = 2.5; ctx.strokeStyle = theme.cm; ctx.stroke();
      });
      ctx.font =
```

**V7** (touch: a vertical swipe scrolls without turning the molecule; two fingers zoom; larger tap tolerance; nearest point is picked. Replaces the whole block from `var drag` up to the `wheel` listener). Old:

```
    var drag = null, moved = 0;
    function pick(ev) {
      var b = cv.getBoundingClientRect(), x = ev.clientX - b.left, y = ev.clientY - b.top, best = null;
      screenCps.forEach(function (t) {
        if ((t[3].k === "max" || show.points) && Math.hypot(x - t[0], y - t[1]) < t[2] + 4 && (!best || t[4] > best[4])) best = t;
      });
      if (best) readout.textContent = best[3].id + ", " + best[3].t + " (atomic units)";
      return best;
    }
    cv.addEventListener("pointerdown", function (ev) { drag = [ev.clientX, ev.clientY]; moved = 0; stop(); cv.setPointerCapture(ev.pointerId); });
    cv.addEventListener("pointerup", function (ev) { if (moved < 6) pick(ev); drag = null; });
    cv.addEventListener("pointercancel", function () { drag = null; });
    cv.addEventListener("pointermove", function (ev) {
      if (!drag) { if (ev.pointerType === "mouse" && pick(ev)) stop(); return; }
      var dx = ev.clientX - drag[0], dy = ev.clientY - drag[1];
      moved += Math.abs(dx) + Math.abs(dy); drag = [ev.clientX, ev.clientY];
      rotate(-dx * 0.45, dy * 0.45);
    });
```

New:

```
    var drag = null, moved = 0, fingers = {}, span = 0, locked = false;
    function pick(ev) {
      var b = cv.getBoundingClientRect(), x = ev.clientX - b.left, y = ev.clientY - b.top, best = null;
      var slack = ev.pointerType === "touch" ? 12 : 4;
      screenCps.forEach(function (t) {
        if (!(t[3].k === "max" || show.points)) return;
        var q = Math.hypot(x - t[0], y - t[1]);
        if (q < t[2] + slack && (!best || q < best[0])) best = [q, t];
      });
      if (best) { picked = best[1][3]; readout.textContent = picked.id + ", " + picked.t + " (atomic units)"; ask(); }
      return best;
    }
    function gap() {
      var k = Object.keys(fingers);
      return k.length < 2 ? 0 : Math.hypot(fingers[k[0]][0] - fingers[k[1]][0], fingers[k[0]][1] - fingers[k[1]][1]);
    }
    cv.addEventListener("pointerdown", function (ev) {
      fingers[ev.pointerId] = [ev.clientX, ev.clientY]; cv.setPointerCapture(ev.pointerId);
      if (Object.keys(fingers).length > 1) { drag = null; moved = 99; span = gap(); stop(); return; }
      drag = [ev.clientX, ev.clientY, ev.clientX, ev.clientY]; moved = 0; locked = ev.pointerType !== "touch";
      if (locked) stop();
    });
    function release(ev) { delete fingers[ev.pointerId]; drag = null; span = 0; }
    cv.addEventListener("pointerup", function (ev) { if (drag && moved < 12) { stop(); pick(ev); } release(ev); });
    cv.addEventListener("pointercancel", release);
    cv.addEventListener("pointermove", function (ev) {
      if (fingers[ev.pointerId]) fingers[ev.pointerId] = [ev.clientX, ev.clientY];
      if (span) { var g = gap(); if (g) { setZoom(zoom * g / span); span = g; } return; }
      if (!drag) { if (ev.pointerType === "mouse" && pick(ev)) stop(); return; }
      var dx = ev.clientX - drag[0], dy = ev.clientY - drag[1];
      moved = Math.max(moved, Math.hypot(ev.clientX - drag[2], ev.clientY - drag[3]));
      if (!locked) {
        var tx = Math.abs(ev.clientX - drag[2]), ty = Math.abs(ev.clientY - drag[3]);
        if (tx < 10 || tx < ty) return;
        locked = true;
      }
      drag[0] = ev.clientX; drag[1] = ev.clientY;
      rotate(-dx * 0.45, dy * 0.45);
    });
```

**V8** (arrow keys move the front of the molecule in the arrow direction, as dragging does; today they move it the opposite way). Old:

```
      var m = { ArrowLeft: [-7, 0], ArrowRight: [7, 0], ArrowUp: [0, 7], ArrowDown: [0, -7] }[ev.key];
```

New:

```
      var m = { ArrowLeft: [7, 0], ArrowRight: [-7, 0], ArrowUp: [0, -7], ArrowDown: [0, 7] }[ev.key];
```

**V9** (key 0 honours the initial zoom). Old:

```
      else if (ev.key === "0") { az = def[0]; tilt = def[1]; zoom = 1; stop(); ask(); }
```

New:

```
      else if (ev.key === "0") { az = def[0]; tilt = def[1]; zoom = zoom0; picked = null; stop(); ask(); }
```

## Recommended, not blocking

0. **A clearer opening view of tetrahedrane on the home page.** In the still view at azimuth 14, tilt 17 (first frame,
   Reset, and the whole view under reduced motion; otherwise the model turns) the closest pair of points is 0.11 bohr
   apart on screen. At azimuth 20, tilt 2 it is 0.37. In `site/index.template.html` replace
   `data-view="14,17" data-layers="points,surfCC"` with `data-view="20,2" data-layers="points,surfCC"`.
1. **Register the page.** `site.json` has no `atlas-tetrahedrane` entry, so no build includes it. Add it in section
   `background`, origin `qtaim`, source `site/articles/atlas-tetrahedrane.html`, review record
   `reviews/atlas-tetrahedrane.md`, and set `passed` only after re-review. The home section is not gated by `site.json`:
   any docs build from the current template publishes it. Once the atlas is live, link it from the home note.
2. **Figures** (after item 1, because `build_site.py` exits if `figures.json` names a page that `site.json` lacks) are not in `site/figures/figures.json`, so `tools/build_figures.py` cannot rebuild them; their generator
   is only in the ignored `build/` folder. Add the five entries. The figure leaders in the mirror-plane drawing are
   long and cross each other (b4, c1); shorter leaders would read better. Bond paths in the static figures show slight
   polygon corners (every second or eighth traced vertex).
3. **References for tools used but not cited** (records checked on Crossref). Append inside the list in `page.py`:
   `<li>F. Weigend and R. Ahlrichs, <i>Phys. Chem. Chem. Phys.</i> <b>7</b>, 3297 (2005), def2 basis sets <span class="tag">[record]</span>.</li>`
   `<li>L.-P. Wang and C. Song, <i>J. Chem. Phys.</i> <b>144</b>, 214108 (2016), geomeTRIC <span class="tag">[record]</span>.</li>`
   `<li>A. Otero-de-la-Roza, E. R. Johnson and V. Luaña, <i>Comput. Phys. Commun.</i> <b>185</b>, 1007 (2014), critic2 <span class="tag">[record]</span>.</li>`
   `<li>T. Lu and F. Chen, <i>J. Comput. Chem.</i> <b>33</b>, 580 (2012), Multiwfn <span class="tag">[record]</span>.</li>`
4. **Provenance of the 6-31G\*\* comparison.** After "an earlier interval-arithmetic enumeration of that wavefunction"
   insert ` (research code commit 09aedbb; wavefunction file SHA-256 beginning 5ddaf3d1)`.
5. **libqtaim 1.6.0 has the same finder shortfall** (8, 10, 0, 1; sum −3 on this wavefunction). Replace
   "The critical-point finder of libqtaim 1.5.0 (qtaim_find_critical_points) returned" with
   "The critical-point finder (qtaim_find_critical_points) of libqtaim 1.5.0, and likewise of 1.6.0, returned". This
   is also a library defect worth an issue of its own.
6. "Drawn to ρ = 0.001": traced curves and rays keep the first step past the floor and end near ρ = 0.00084 to 0.0009.
   Harmless at display scale; clipping the last segment would make the caption exact.
7. Without scripts, the water fallback image shows no surfaces although its caption describes two, and its curves fill
   the frame; add the surfaces or the sentence "The still image shows gradient curves only." to the `alt` text.
8. The generators write into `site/`: make the U4 change in `data.py` too, or regeneration undoes it.
9. Control chips are 23 px tall at 390 px, small for fingers. Consider adding to `viewer.css` (not tried)
   `@media (pointer: coarse) { .qg-chip { padding: 8px 12px; } }`.
10. Viewer readouts mix a true minus sign in "(3, −3)" with hyphens in "∇²ρ = -2.768". In `data.py`, after the line
    `if c['kind'] == 'bond': t += ...`, add `        t = t.replace('-', '−')` and regenerate (not tried).
11. At 390 px the new home section runs from about 830 to 2470 px, all of it ahead of "Start here". Consider placing it
    after `{{START_HERE}}`, or showing only one model on phones.

---

## Edit for libqtaim 1.7.1, 2026-12-05 (reviewed)

Section 6 now says that the symmetry-projected mode and the first-exit rule belong to libqtaim 1.5.0. No number on the page changed. This edit was reviewed independently on 2026-12-05 against the 1.7.1 sources and a build of the library (reviews/site-171-2026-12-05.md) and passed with that review's changes. The review covers the edited statements, not the page's numbers or citations.

## Realignment (2026-12-11)

- **Status:** full review by the Wolfram AI done on 2026-12-11 (section "Full review (2026-12-11)" below).
- **Page after the realignment:** `site/articles/atlas-tetrahedrane.html`, sha256 `d54ef5ad8cf36f7bff7aba2cc450bba4cdabf53bf8dea47c32e2556266b75fd6`.
- **Class:** content and framing (one sentence added to the lede; one sentence of section 5 rewritten).
- **What changed:** Lede: one sentence added (the electron density is the nonrelativistic case of the selector field, its maxima and their basins are the atoms, and section 6 reports the atomic properties of those basins, with the closure and L(Omega), as computed; pointer to the glossary). Section 5, first sentence: "Each atom is the basin of a maximum, and the interatomic surfaces that bound it are made of the gradient paths that end at its bond points." American spelling (optimized, center, Gray, neighboring) and "labeled" in the aria-label of the annotated graph (an svg attribute, the only change inside a figure). No table value, number or equation changed. Title: AIM.
- **Self-checks:** The preview build reports 0 problems. A guard script compared the page with its earlier text: svg, script and style blocks and every math block are identical except as listed under What changed; no number was removed and none was added except the reference to section 6; the page parses as XML; there is no exclamation mark, backtick, bold MathML attribute or quotation mark in the visible text; spelling is American; every ../slug/ link resolves to a page registered in site.json and every glossary anchor exists. These checks are the realigning agent's own and are not an independent review.
- **Codex findings received:** none.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 1. **Final verdict:** PASS (no blocking finding; no finding at all).
- **Page read by the final round:** `site/articles/atlas-tetrahedrane.html`, sha256 `d54ef5ad8cf36f7bff7aba2cc450bba4cdabf53bf8dea47c32e2556266b75fd6`.
- **What the reviewer saw:** a text rendering of the page with the mathematics as LaTeX, the text diff against the earlier page, this record, the glossary with its anchor ids, a script-resolved list of the page's links, the register of postulates and the rules, the Lean statements where the page cites them, and slim computed data. It saw no HTML, figures or links.
- **What it could not check:** links (resolved by a script instead), figures, numbers that have no data in the package, books such as Bader (1990), and anything that needs running a command. It is a different model family from the other reviewers and is not infallible; every finding below was judged by the realigning agent.
- **Findings and dispositions:**
  - Round 1: No findings. The reviewer reported re-deriving the Poincare-Hopf count of section 2, the ellipticity definition of section 3 and the closure and L values of section 6, checked the counts and Hessian eigenvalues against the critical-point and basin data, and found the new lede sentence and the section 5 sentence consistent with the register and the glossary. Nothing to apply. The reviewer could not check the bond-path angle and bond-path length tables of section 4 (the data file they come from, tetrahedrane.topo.json, is 2 MB and was not in its package), the figures and the interactive viewer, or anything that needs running libqtaim or PySCF. The realignment changed no equation, table or number on this page, so no Gemini recheck is requested.
