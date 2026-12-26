/* study-views.js: drawing helpers shared by the study pages (a web back end of the neutral scene, spec/scene-format.md).
 *
 *   StudyViews.classic(S, viewId, param, host, opts)   Bader's picture: the meridian half-plane and its mirror (SVG)
 *   new StudyViews.Space(host, S, viewId)              the same, revolved about the axis (three.js r128; WebGL)
 *     .build(param, show)                             show = {iso: Set of contour values, surface, paths}
 *   StudyViews.mini(title, unit, series, opts)         a small line plot against a parameter (SVG), returns a <div>
 *   StudyViews.graph(S, viewId, param, host, opts)     Bader's molecular graph, annotated (SVG)
 *   new StudyViews.Space(host, S, "graph").build(param, {graph: true, context: "space", surface, iso})
 *                                                     the molecular graph in 3D, with the surface and envelope
 *
 * Geometry comes from StudyScene.resolve (scene-render.js), so these draw exactly the primitives the agreement test
 * checks; mirroring (2D) and revolving (3D) happen after resolve. Colours are the page's CSS tokens.
 */
(function (root) {
  "use strict";
  const NS = "http://www.w3.org/2000/svg";
  function el(tag, attrs = {}, parent) { const n = document.createElementNS(NS, tag); for (const [k, v] of Object.entries(attrs)) n.setAttribute(k, v); if (parent) parent.appendChild(n); return n; }
  function text(parent, x, y, s, attrs = {}) { const t = el("text", Object.assign({ x, y, "font-size": 12, fill: "var(--muted)", "font-family": "var(--mono)" }, attrs), parent); t.textContent = s; return t; }
  function cssColour(name) { return getComputedStyle(document.documentElement).getPropertyValue(name).trim(); }
  /* text with _x and ^x (or _{xy}) set as sub- and superscript tspans, shifted in user units (portable, unlike baseline-shift) */
  function rich(parent, x, y, s, attrs = {}) {
    const a = Object.assign({ x, y, "font-size": 12, fill: "var(--muted)", "font-family": "var(--mono)" }, attrs);
    const t = el("text", a, parent), fs = +a["font-size"];
    const re = /([_^])(\{[^}]*\}|[A-Za-z0-9])/g;
    let last = 0, cur = 0, m;
    const push = (str, off, small) => {
      const sp = el("tspan", { dy: (off - cur).toFixed(2) }, t);
      if (small) sp.setAttribute("font-size", (fs * 0.72).toFixed(1));
      sp.textContent = str; cur = off;
    };
    while ((m = re.exec(s))) {
      if (m.index > last) push(s.slice(last, m.index), 0, false);
      push(m[2].replace(/[{}]/g, ""), m[1] === "_" ? 0.3 * fs : -0.42 * fs, true);
      last = re.lastIndex;
    }
    if (last < s.length) push(s.slice(last), 0, false);
    return t;
  }

  function niceTicks(lo, hi, n = 4) {
    const span = hi - lo || Math.abs(hi) || 1, mag = 10 ** Math.floor(Math.log10(span / n));
    const step = [1, 2, 2.5, 5, 10].map(m => m * mag).find(st => span / st <= n) || 10 * mag;
    const out = [];
    for (let v = Math.ceil(lo / step) * step; v <= hi + 1e-9 * span; v += step) out.push(+v.toPrecision(12));
    return out;
  }
  function fmtTick(v, step) {
    const a = Math.abs(v);
    if (a === 0) return "0";
    if (a >= 1e4 || (a < 1e-3 && (!step || step < 1e-4))) return v.toExponential(step ? Math.max(1, Math.min(4, Math.round(Math.log10(a / step)))) : 1).replace("-", "−");
    const digits = step ? Math.max(0, Math.min(8, Math.ceil(-Math.log10(step) - 1e-9))) : 3;
    return v.toFixed(digits).replace("-", "−");
  }

  /* a small line plot: series = [{name, colour, points: [[x, y], ...], dash}], opts = {xlabel, xticks, marker, logx} */
  function mini(title, unit, series, opts = {}) {
    const long = title.length > 34 && unit, W = 290, H = long ? 188 : 178, pad = { l: 52, r: 10, t: long ? 34 : 24, b: 30 };
    const pts = series.flatMap(sr => sr.points.filter(p => Number.isFinite(p[1])));
    const xs = pts.map(p => p[0]), ys = pts.map(p => p[1]);
    let xlo = opts.xlo !== undefined ? opts.xlo : Math.min(...xs), xhi = opts.xhi !== undefined ? opts.xhi : Math.max(...xs);
    let ylo = Math.min(...ys), yhi = Math.max(...ys);
    const span = yhi - ylo, scale = Math.max(Math.abs(ylo), Math.abs(yhi), 1e-12);
    if (span < 1e-9 * scale) { ylo -= 1e-6 * scale; yhi += 1e-6 * scale; }
    const padY = (yhi - ylo) * 0.1; ylo -= padY; yhi += padY;
    const X = x => pad.l + (x - xlo) / (xhi - xlo || 1) * (W - pad.l - pad.r), Y = y => pad.t + (yhi - y) / (yhi - ylo) * (H - pad.t - pad.b);
    const svg = el("svg", { viewBox: `0 0 ${W} ${H}`, role: "img", "aria-label": title });
    rich(svg, 4, 14, title, { "font-size": 11.5, fill: "var(--fg)", "font-family": "var(--body)", "font-weight": 600 });
    if (unit) text(svg, W - 4, long ? 28 : 14, unit, { "text-anchor": "end", "font-size": 10.5 });   // a long title pushes the unit to a second line
    const yt = niceTicks(ylo, yhi, 4), ystep = yt.length > 1 ? yt[1] - yt[0] : 0;
    for (const v of yt) { el("line", { x1: pad.l, y1: Y(v), x2: W - pad.r, y2: Y(v), stroke: "var(--rule)" }, svg); text(svg, pad.l - 5, Y(v) + 3.5, fmtTick(v, ystep), { "text-anchor": "end", "font-size": 10 }); }
    const xt = opts.xticks || niceTicks(xlo, xhi, 5), xstep = xt.length > 1 ? xt[1] - xt[0] : 0;
    for (const v of xt) { el("line", { x1: X(v), y1: pad.t, x2: X(v), y2: H - pad.b, stroke: "var(--rule)" }, svg); text(svg, X(v), H - pad.b + 13, fmtTick(v, xstep), { "text-anchor": "middle", "font-size": 10 }); }
    text(svg, (pad.l + W - pad.r) / 2, H - 3, opts.xlabel || "", { "text-anchor": "middle", "font-size": 10.5 });
    if (opts.marker !== undefined) el("line", { x1: X(opts.marker), y1: pad.t, x2: X(opts.marker), y2: H - pad.b, stroke: "var(--target)", "stroke-width": 1.4, "stroke-dasharray": "3 3" }, svg);
    for (const ref of opts.refs || []) {                 // reference lines from the data, e.g. R* (solid, labelled)
      if (!(ref.x >= xlo && ref.x <= xhi)) continue;
      el("line", { x1: X(ref.x), y1: pad.t, x2: X(ref.x), y2: H - pad.b, stroke: ref.colour || "var(--charge)", "stroke-width": 1.2 }, svg);
      rich(svg, X(ref.x) + 3, pad.t + 10 + (ref.dy || 0), ref.label, { "font-size": 10, fill: ref.colour || "var(--charge)" });   // dy: a lower row when two references sit close
    }
    for (const sr of series) {
      const ok = sr.points.filter(p => Number.isFinite(p[1]));
      if (!ok.length) continue;
      el("path", { d: "M" + ok.map(p => `${X(p[0]).toFixed(1)} ${Y(p[1]).toFixed(1)}`).join(" L"), fill: "none", stroke: sr.colour, "stroke-width": 1.8, "stroke-dasharray": sr.dash || "none" }, svg);
      for (const p of ok) if (ok.length <= 30 || p[0] === opts.marker) el("circle", { cx: X(p[0]), cy: Y(p[1]), r: p[0] === opts.marker ? 3.6 : 1.7, fill: sr.colour }, svg);
    }
    if (series.length > 1) {
      let lx = pad.l + 4;
      for (const sr of series) {
        el("line", { x1: lx, y1: pad.t + 8, x2: lx + 14, y2: pad.t + 8, stroke: sr.colour, "stroke-width": 2, "stroke-dasharray": sr.dash || "none" }, svg);
        rich(svg, lx + 17, pad.t + 11.5, sr.name, { "font-size": 10.5, fill: "var(--fg)", "font-family": "var(--body)" });
        lx += 26 + 6.4 * sr.name.length;
      }
    }
    const box = document.createElement("div"); box.className = "mini"; box.appendChild(svg);
    return box;
  }

  /* Bader's picture in a plane through the axis: half-plane primitives and their mirror. opts.bounds overrides
     the view's bounds (pages may follow the internuclear distance). Returns the bond point primitive, if any. */
  function classic(S, viewId, param, host, opts = {}) {
    const view = S.views.find(v => v.id === viewId);
    const b = opts.bounds || view.bounds, W = opts.width || 560, K = W / (b.t[1] - b.t[0]), H = (b.s[1] - b.s[0]) * K;
    const X = t => (t - b.t[0]) * K, Y = s => (b.s[1] - s) * K;
    const svg = el("svg", { viewBox: `0 0 ${W} ${H.toFixed(1)}`, role: "img", "aria-label": "Contours of the density, gradient paths, bond path, interatomic surface and critical points in a plane through the bond" });
    const prims = StudyScene.resolve(S, viewId, param);
    const line = (pts, sgn) => "M" + pts.map(p => `${X(p[0]).toFixed(1)} ${Y(sgn * p[1]).toFixed(1)}`).join(" L");
    const style = { "gradient-path": ["var(--path)", 0.75, 0.8], contour: ["var(--base)", 1.05, 0.9], surface: ["var(--fg)", 2.6, 1], "bond-path": ["var(--fg)", 2.6, 1] };
    for (const role of ["gradient-path", "contour", "surface", "bond-path"])
      for (const p of prims.filter(q => q.kind === "polyline" && q.role === role))
        for (const sgn of [1, -1]) el("path", { d: line(p.points, sgn), fill: "none", stroke: style[role][0], "stroke-width": style[role][1], "stroke-opacity": style[role][2], "stroke-linejoin": "round" }, svg);
    let bcp = null;
    for (const p of prims.filter(q => q.kind === "point")) {
      const cx = X(p.at[0]), cy = Y(p.at[1]);
      if (p.role === "cp-attractor") el("circle", { cx, cy, r: 4.4, fill: "var(--fg)" }, svg);
      else if (p.role === "cp-bond") { el("rect", { x: cx - 4.5, y: cy - 4.5, width: 9, height: 9, fill: "var(--charge)" }, svg); bcp = p; }
      else if (p.role === "nucleus") text(svg, cx, cy + 26, p.label, { "text-anchor": "middle", "font-size": 17, fill: "var(--fg)", "font-family": "var(--display)", "font-weight": 600 });
    }
    const yb = H - 14;
    el("line", { x1: 12, y1: yb, x2: 12 + K, y2: yb, stroke: "var(--muted)", "stroke-width": 2 }, svg);
    text(svg, 12 + K / 2, yb - 6, "1 bohr", { "text-anchor": "middle", "font-size": 11 });
    if (opts.field) {
      const d = Math.sign(opts.field), x0 = W - 92, y0 = 22;
      el("line", { x1: x0, y1: y0, x2: x0 + d * 56, y2: y0, stroke: "var(--field)", "stroke-width": 2.5 }, svg);
      el("path", { d: `M${x0 + d * 56} ${y0} l${-d * 9} -5 l0 10 Z`, fill: "var(--field)" }, svg);
      text(svg, x0 + d * 28, y0 - 7, `F = ${opts.field}`, { "text-anchor": "middle", "font-size": 11, fill: "var(--field)" });
    }
    host.innerHTML = ""; host.appendChild(svg);
    return { bcp, prims };
  }


  /* Bader's molecular graph (the 'graph' view, spec/scene-format.md): the nuclei and their (3,-3) attractors, the bond
     critical point, and the bond path drawn in two halves coloured by the basin that holds them. Numbers come from
     the objects' props and opts.atoms. opts = {bounds, width, field, atoms: [{N, q}], ghost: [t, s] of a reference
     bond point (drawn hollow, with the shift), atomColours, caption}. Returns {bcp, prims}. */
  function graph(S, viewId, param, host, opts = {}) {
    const view = S.views.find(v => v.id === viewId);
    const b = opts.bounds || view.bounds, W = opts.width || 560, K = W / (b.t[1] - b.t[0]);
    const H = 250, yA = 118;
    const X = t => (t - b.t[0]) * K, Y = s => yA - s * K;
    const svg = el("svg", { viewBox: `0 0 ${W} ${H}`, role: "img", "aria-label": "Molecular graph: the nuclei, the bond path coloured by basin, and the bond critical point, with their properties" });
    const prims = StudyScene.resolve(S, viewId, param);
    const byId = Object.fromEntries(S.objects.map(o => [o.id, o]));
    const cols = opts.atomColours || ["var(--atom)", "var(--cm)"];
    const nuc = prims.filter(p => p.role === "nucleus").sort((a, c) => a.at[0] - c.at[0]);
    let bcp = prims.find(p => p.role === "graph-bcp");
    const path = prims.find(p => p.role === "graph-bond-path");
    if (bcp && opts.bcpShift) bcp = Object.assign({}, bcp, { at: [bcp.at[0] + opts.bcpShift, bcp.at[1]] });   // a declared display shift
    const fmt = (v, d) => (v < 0 ? "−" : "") + Math.abs(v).toFixed(d);
    const sfmt = (v, d) => (v < 0 ? "−" : "+") + Math.abs(v).toFixed(d);
    el("line", { x1: 0, y1: yA, x2: W, y2: yA, stroke: "var(--rule)", "stroke-dasharray": "2 5" }, svg);   // the axis
    if (path && bcp) {                                   // the bond path, split at the bond point into its two halves
      const pts = path.points, tb = bcp.at[0];
      let i = 0; for (let k = 1; k < pts.length; k++) if (Math.abs(pts[k][0] - tb) < Math.abs(pts[i][0] - tb)) i = k;
      const halves = [pts.slice(0, i + 1).concat([bcp.at]), [bcp.at].concat(pts.slice(i))].map(h => h.slice().sort((a, c) => a[0] - c[0]));
      halves.forEach((h, k) => el("path", { d: "M" + h.map(q => `${X(q[0]).toFixed(1)} ${Y(q[1]).toFixed(1)}`).join(" L"), fill: "none",
        stroke: cols[k], "stroke-width": 7, "stroke-linecap": "round", "stroke-opacity": 0.9 }, svg));
    }
    nuc.forEach((p, k) => {                              // nuclei: discs in the atom's colour, the element inside
      const cx = X(p.at[0]);
      el("circle", { cx, cy: yA, r: 17, fill: cols[k], stroke: "var(--surface)", "stroke-width": 2.5 }, svg);
      text(svg, cx, yA + 5.5, p.label, { "text-anchor": "middle", "font-size": 16, fill: "#ffffff", "font-family": "var(--display)", "font-weight": 700 });
      const a = (opts.atoms || [])[k];
      if (a) {
        text(svg, cx, yA + 40, `q ${sfmt(a.q, 4)}`, { "text-anchor": "middle", "font-size": 12, fill: cols[k] });
        text(svg, cx, yA + 55, `N ${fmt(a.N, 4)}`, { "text-anchor": "middle", "font-size": 12, fill: cols[k] });
      }
    });
    for (const p of prims.filter(q => q.role === "graph-attractor")) {   // an attractor off its nucleus (a Gaussian basis)
      if (nuc.some(n => Math.abs(n.at[0] - p.at[0]) < 0.02)) continue;
      el("circle", { cx: X(p.at[0]), cy: Y(p.at[1]), r: 4, fill: "var(--fg)" }, svg);
    }
    if (opts.ghost && bcp && Math.abs(opts.ghost[0] - bcp.at[0]) * K > 0.6) {   // the reference bond point, and the shift
      const gx = X(opts.ghost[0]);
      el("rect", { x: gx - 5.5, y: yA - 5.5, width: 11, height: 11, fill: "none", stroke: "var(--muted)", "stroke-width": 1.4, "stroke-dasharray": "2 2" }, svg);
      const d = (bcp.at[0] - opts.ghost[0]) / (opts.deltaScale || 1);   // a magnified display shift is labelled with its true value
      text(svg, (gx + X(bcp.at[0])) / 2, yA + 28, `Δ ${sfmt(d, 4)}`, { "text-anchor": "middle", "font-size": 11, fill: "var(--charge)" });
    }
    if (bcp) {                                           // the bond critical point, and what Bader reads off it
      const cx = X(bcp.at[0]), pr = (byId[bcp.id] || {}).props || {};
      el("rect", { x: cx - 6.5, y: yA - 6.5, width: 13, height: 13, fill: "var(--charge)", stroke: "var(--surface)", "stroke-width": 2 }, svg);
      el("line", { x1: cx, y1: yA - 12, x2: cx, y2: yA - 34, stroke: "var(--charge)", "stroke-width": 1 }, svg);
      const lines = [];
      if (Number.isFinite(pr.rho)) lines.push(`ρ_b ${pr.rho.toPrecision(5)}`);
      if (Number.isFinite(pr.laplacian)) lines.push(`∇²ρ_b ${fmt(pr.laplacian, pr.laplacian !== 0 && Math.abs(pr.laplacian) < 1e-2 ? 6 : 4)}`);
      if (pr.ellipticity !== undefined && pr.ellipticity !== null) lines.push(`ε ${Math.abs(pr.ellipticity) < 5e-5 ? "0" : pr.ellipticity.toFixed(4)}`);
      lines.forEach((ln, i) => rich(svg, cx, yA - 40 - 16 * (lines.length - 1 - i), ln, { "text-anchor": "middle", "font-size": 12.5, fill: "var(--fg)" }));
      const tTrue = opts.bcpShift && opts.ghost ? opts.ghost[0] + opts.bcpShift / (opts.deltaScale || 1) : bcp.at[0];
      const rb = opts.bcpShift && nuc.length === 2 ? [tTrue - nuc[0].at[0], nuc[1].at[0] - tTrue]
        : path ? ((byId[path.id] || {}).props || {}).bonded_radius : null;
      if (rb && nuc.length === 2) {                      // the bonded radii, as dimension lines
        const yd = yA + 82;
        [[nuc[0].at[0], bcp.at[0], rb[0]], [bcp.at[0], nuc[1].at[0], rb[1]]].forEach(([t0, t1, v], k) => {
          const x0 = X(t0), x1 = X(t1);
          el("line", { x1: x0 + 2, y1: yd, x2: x1 - 2, y2: yd, stroke: cols[k], "stroke-width": 1.4 }, svg);
          for (const xx of [x0 + 2, x1 - 2]) el("line", { x1: xx, y1: yd - 5, x2: xx, y2: yd + 5, stroke: cols[k], "stroke-width": 1.4 }, svg);
          rich(svg, (x0 + x1) / 2, yd + 17, `r_b ${v.toFixed(4)}`, { "text-anchor": "middle", "font-size": 11.5, fill: cols[k] });
        });
      }
    }
    if (opts.field) {
      const d = Math.sign(opts.field), x0 = W - 84, y0 = 24;
      el("line", { x1: x0, y1: y0, x2: x0 + d * 50, y2: y0, stroke: "var(--field)", "stroke-width": 2.5 }, svg);
      el("path", { d: `M${x0 + d * 50} ${y0} l${-d * 9} -5 l0 10 Z`, fill: "var(--field)" }, svg);
      text(svg, x0 + d * 25, y0 - 8, `F = ${opts.field}`, { "text-anchor": "middle", "font-size": 11, fill: "var(--field)" });
    }
    el("line", { x1: 12, y1: H - 12, x2: 12 + K, y2: H - 12, stroke: "var(--muted)", "stroke-width": 2 }, svg);
    text(svg, 12 + K / 2, H - 18, "1 bohr", { "text-anchor": "middle", "font-size": 11 });
    if (opts.caption) text(svg, W - 8, H - 12, opts.caption, { "text-anchor": "end", "font-size": 11 });
    host.innerHTML = ""; host.appendChild(svg);
    return { bcp, prims };
  }

  /* the same picture revolved about the axis, drawn on demand with three.js */
  class Space {
    constructor(host, S, viewId, opts = {}) {
      this.host = host; this.S = S; this.viewId = viewId; this.ok = false;
      const fail = msg => { host.innerHTML = `<div class="msg">${msg}</div>`; };
      if (!root.THREE) { fail("The 3D view needs three.js, which did not load. The 2D picture shows the same curves."); return; }
      let renderer;
      try { renderer = new THREE.WebGLRenderer({ antialias: true, alpha: true }); }
      catch (e) { fail("The 3D view needs WebGL, which this browser did not provide. The 2D picture shows the same curves."); return; }
      renderer.setPixelRatio(Math.min(root.devicePixelRatio || 1, 2));
      host.appendChild(renderer.domElement);
      this.byId = Object.fromEntries(S.objects.map(o => [o.id, o]));
      this.renderer = renderer;
      this.scene = new THREE.Scene();
      this.camera = new THREE.PerspectiveCamera(30, 4 / 3, 0.1, 600);
      this.camera.position.set(0, 0, opts.cameraZ || 17);
      this.scene.add(new THREE.AmbientLight(0xffffff, 0.6));
      const sun = new THREE.DirectionalLight(0xffffff, 0.75); sun.position.set(5, 8, 12); this.scene.add(sun);
      this.group = new THREE.Group(); this.scene.add(this.group);
      const eu = opts.euler || [0.42, -0.62, 0.0];
      this.group.quaternion.setFromEuler(new THREE.Euler(eu[0], eu[1], eu[2], "XYZ"));
      this.content = new THREE.Group(); this.group.add(this.content);
      this.labels = [];                        // HTML labels, placed on projected points each frame
      this.nuclei = [];
      const pointers = new Map(); let pinch = null; this.active = false;
      host.addEventListener("pointerdown", e => { pointers.set(e.pointerId, [e.clientX, e.clientY]); this.active = true; try { host.setPointerCapture(e.pointerId); } catch (_) { /* synthetic */ } });
      host.addEventListener("pointerleave", () => { if (!pointers.size) this.active = false; });
      host.addEventListener("pointermove", e => {
        if (!pointers.has(e.pointerId)) return;
        const prev = pointers.get(e.pointerId); pointers.set(e.pointerId, [e.clientX, e.clientY]);
        if (pointers.size === 2) { const [pa, pb] = [...pointers.values()], dist = Math.hypot(pa[0] - pb[0], pa[1] - pb[1]); if (pinch) this.zoom(pinch / dist); pinch = dist; return; }
        const q = new THREE.Quaternion().setFromEuler(new THREE.Euler((e.clientY - prev[1]) * 0.01, (e.clientX - prev[0]) * 0.01, 0, "XYZ"));
        this.group.quaternion.premultiply(q); this.frame();
      });
      const up = e => { pointers.delete(e.pointerId); pinch = null; };
      host.addEventListener("pointerup", up); host.addEventListener("pointercancel", up);
      host.addEventListener("wheel", e => { if (!(this.active || e.ctrlKey || e.metaKey)) return; e.preventDefault(); this.zoom(e.deltaY > 0 ? 1.08 : 1 / 1.08); }, { passive: false });
      new ResizeObserver(() => { const w = host.clientWidth, h = host.clientHeight; if (!w || !h) return; renderer.setSize(w, h, false); this.camera.aspect = w / h; this.camera.updateProjectionMatrix(); this.frame(); }).observe(host);
      this.ok = true;
    }
    zoom(k) { this.camera.position.z = Math.min(120, Math.max(4, this.camera.position.z * k)); this.frame(); }
    dispose() {
      if (!this.ok) return;
      const c = this.content;
      while (c.children.length) { const o = c.children.pop(); if (o.geometry) o.geometry.dispose(); if (o.material) o.material.dispose(); }
      this.renderer.dispose(); if (this.renderer.forceContextLoss) this.renderer.forceContextLoss();
      this.host.innerHTML = ""; this.ok = false;
    }
    frame() {
      if (!this.ok) return;
      this.renderer.render(this.scene, this.camera);
      const w = this.host.clientWidth, h = this.host.clientHeight;
      while (this.labels.length < this.nuclei.length) { const s = document.createElement("span"); s.className = "lab"; this.host.appendChild(s); this.labels.push(s); }
      this.labels.forEach((el_, k) => {
        const n = this.nuclei[k];
        el_.hidden = !n;
        if (!n) return;
        const v = n.pos.clone().applyMatrix4(this.content.matrixWorld).project(this.camera);
        if (n.html) el_.innerHTML = n.html; else el_.textContent = n.label;
        el_.className = "lab" + (n.cls ? " " + n.cls : "");
        el_.style.left = `${(v.x + 1) / 2 * w}px`; el_.style.top = `${(1 - v.y) / 2 * h}px`;
      });
    }
    build(param, show) {
      if (!this.ok) return;
      const c = this.content, byId = this.byId;
      while (c.children.length) { const o = c.children.pop(); if (o.geometry) o.geometry.dispose(); if (o.material) o.material.dispose(); }
      let prims = StudyScene.resolve(this.S, this.viewId, param);
      if (show.context) prims = prims.concat(StudyScene.resolve(this.S, show.context, param).filter(q => q.role === "contour" || q.role === "surface"));
      const col = name => new THREE.Color(cssColour(name) || "#888888");
      const isoColour = { 0.001: "--iso1", 0.02: "--iso2", 0.08: "--iso3", 0.2: "--iso4" }, isoOpacity = { 0.001: 0.16, 0.02: 0.22, 0.08: 0.32, 0.2: 0.55 };
      const lathe = (pts, colour, opacity, order) => {
        if (pts.length < 2) return;
        const m = new THREE.Mesh(new THREE.LatheGeometry(pts.map(p => new THREE.Vector2(Math.max(p[1], 1e-6), p[0])), 96),
          new THREE.MeshPhongMaterial({ color: colour, transparent: true, opacity, side: THREE.DoubleSide, depthWrite: false, shininess: 40 }));
        m.rotation.z = -Math.PI / 2; m.renderOrder = order; c.add(m);
      };
      for (const p of prims.filter(q => q.kind === "polyline" && q.role === "contour")) {
        const v = byId[p.id].value;
        if (show.iso.has(v)) lathe(p.points, col(isoColour[v] || "--iso2"), show.isoOpacity || isoOpacity[v] || 0.2, 10 - Math.log10(v));
      }
      const clipValue = show.clipValue || 0.001;
      const env = prims.filter(q => q.kind === "polyline" && q.role === "contour" && byId[q.id].value === clipValue).flatMap(q => q.points);
      let inside = () => true;
      if (env.length) {
        const tMin = Math.min(...env.map(q => q[0])), tMax = Math.max(...env.map(q => q[0])), sMax = Math.max(...env.map(q => q[1]));
        inside = q => ((q[0] - (tMin + tMax) / 2) / ((tMax - tMin) / 2)) ** 2 + (q[1] / sMax) ** 2 <= 1.0;
      }
      const clip = pts => { const out = []; for (const q of pts) { if (!inside(q)) break; out.push(q); } return out; };
      if (show.surface) for (const p of prims.filter(q => q.kind === "polyline" && q.role === "surface")) lathe(clip(p.points), col("--ias"), 0.38, 20);
      if (show.turning) for (const p of prims.filter(q => q.kind === "polyline" && q.role === "turning-surface")) {   // V = E, per state
        const st = ((byId[p.id] || {}).props || {}).state;
        if (show.turning.has(st)) lathe(p.points, col(st === "u" ? "--turn-u" : "--turn-g"), st === "u" ? 0.14 : 0.24, st === "u" ? 12 : 14);
      }
      if (show.paths) {
        const pos = [];
        for (const p of prims.filter(q => q.kind === "polyline" && q.role === "gradient-path")) {
          const n = byId[p.id].azimuths || 8, pts = clip(p.points);
          for (let k = 0; k < n; k++) {
            const phi = 2 * Math.PI * k / n, cs = Math.cos(phi), sn = Math.sin(phi);
            for (let i = 0; i + 1 < pts.length; i++) { const [t0, s0] = pts[i], [t1, s1] = pts[i + 1]; pos.push(t0, s0 * cs, s0 * sn, t1, s1 * cs, s1 * sn); }
          }
        }
        const g = new THREE.BufferGeometry(); g.setAttribute("position", new THREE.Float32BufferAttribute(pos, 3));
        c.add(new THREE.LineSegments(g, new THREE.LineBasicMaterial({ color: col("--path"), transparent: true, opacity: 0.55 })));
      }
      let tmin = Infinity, tmax = -Infinity;
      for (const p of prims.filter(q => q.kind === "polyline" && q.role === "bond-path")) {
        const t0 = p.points[0][0], t1 = p.points[p.points.length - 1][0];
        const m = new THREE.Mesh(new THREE.CylinderGeometry(0.03, 0.03, Math.abs(t1 - t0), 16), new THREE.MeshPhongMaterial({ color: col("--fg") }));
        m.rotation.z = -Math.PI / 2; m.position.x = (t0 + t1) / 2; c.add(m);
      }
      this.nuclei = [];
      if (show.graph) {                          // the molecular graph: atom-coloured nuclei, the bond path by basin, the bond point
        const ac = (show.atomColours || ["--atom", "--cm"]).map(col);
        const nuc = prims.filter(q => q.role === "nucleus").sort((a, b_) => a.at[0] - b_.at[0]);
        const bcp = prims.find(q => q.role === "graph-bcp"), gp = prims.find(q => q.role === "graph-bond-path");
        const tube = (t0, t1, colour) => {
          if (Math.abs(t1 - t0) < 1e-6) return;
          const m = new THREE.Mesh(new THREE.CylinderGeometry(0.055, 0.055, Math.abs(t1 - t0), 24), new THREE.MeshPhongMaterial({ color: colour, shininess: 70 }));
          m.rotation.z = -Math.PI / 2; m.position.x = (t0 + t1) / 2; m.renderOrder = 30; c.add(m);
        };
        if (gp && bcp) { const ts = gp.points.map(q => q[0]); tube(Math.min(...ts), bcp.at[0], ac[0]); tube(bcp.at[0], Math.max(...ts), ac[1]); }
        nuc.forEach((p, k) => {
          const m = new THREE.Mesh(new THREE.SphereGeometry(0.2, 40, 28), new THREE.MeshPhongMaterial({ color: ac[k] || col("--fg"), shininess: 90, specular: 0x333333 }));
          m.position.set(p.at[0], 0, 0); m.renderOrder = 31; c.add(m);
          this.nuclei.push({ pos: new THREE.Vector3(p.at[0], 0.36, 0), label: p.label, cls: "nuc" });
          tmin = Math.min(tmin, p.at[0]); tmax = Math.max(tmax, p.at[0]);
        });
        if (bcp) {
          const m = new THREE.Mesh(new THREE.BoxGeometry(0.16, 0.16, 0.16), new THREE.MeshPhongMaterial({ color: col("--charge"), shininess: 60 }));
          m.position.set(bcp.at[0], 0, 0); m.rotation.set(0.6, 0.6, 0); m.renderOrder = 32; c.add(m);
          if (show.bcpLabel) this.nuclei.push({ pos: new THREE.Vector3(bcp.at[0], -0.22, 0), label: show.bcpLabel, html: show.bcpHtml, cls: "bcp" });
        }
      }
      for (const p of prims.filter(q => q.kind === "point" && !show.graph)) {
        if (p.role === "nucleus") {
          const m = new THREE.Mesh(new THREE.SphereGeometry(0.11, 32, 20), new THREE.MeshPhongMaterial({ color: col("--fg"), shininess: 60 }));
          m.position.set(p.at[0], 0, 0); c.add(m); this.nuclei.push({ pos: new THREE.Vector3(p.at[0], 0, 0), label: p.label });
          tmin = Math.min(tmin, p.at[0]); tmax = Math.max(tmax, p.at[0]);
        } else if (p.role === "cp-bond") {
          const m = new THREE.Mesh(new THREE.SphereGeometry(0.065, 24, 16), new THREE.MeshPhongMaterial({ color: col("--charge") }));
          m.position.set(p.at[0], 0, 0); c.add(m);
        }
      }
      if (Number.isFinite(tmin)) c.position.x = -(tmin + tmax) / 2;
      if (show.field) c.add(new THREE.ArrowHelper(new THREE.Vector3(Math.sign(show.field), 0, 0), new THREE.Vector3((tmin + tmax) / 2 - Math.sign(show.field) * 0.6, 3.0, 0), 1.2, col("--field").getHex(), 0.3, 0.16));
      this.group.updateMatrixWorld(true);
      this.frame();
    }
  }

  root.StudyViews = { classic, graph, Space, mini, niceTicks, fmtTick, el, text, rich, cssColour };
})(typeof window !== "undefined" ? window : this);
