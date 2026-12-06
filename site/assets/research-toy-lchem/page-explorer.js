/* page-explorer.js: every setting of the C toy, with the map of a plane, critical points, dividing surfaces, a view in
 * three dimensions, the motion, a designated perturbation and, where one exists, the exact reference beside the toy. MIT. */
(function () {
"use strict";
const Q = window.QTOY, num = Q.num, sci = Q.sci, full = Q.full;
const K = 5, DEG = [-180, 180, 1];
const host = document.getElementById("w-explorer");
if (!host) return;

/* ---- the settings, as [kind, key, label, ...]; kinds: s slider, l logarithmic slider (log10 value), c checkbox,
 * m menu */
const fx = d => v => Q.fixed(v, d);
const S = (key, label, lo, hi, step, d) => ["s", key, label, lo, hi, step, d === undefined ? 3 : d];
const L = (key, label, lo, hi) => ["l", key, label, lo, hi];
const C = (key, label) => ["c", key, label];
const M = (key, label, options) => ["m", key, label, options];
const KINDS = [["0", "Gaussian"], ["1", "Slater"]];
const radial = n => {
  const N = n.toUpperCase(), items = [M("n_rad_" + n, "Functions on " + N, [["1", "one"], ["2", "two"], ["3", "three"], ["4", "four"], ["5", "five"], ["6", "six"]])];
  for (let k = 0; k < 6; k++) {
    const p = "r" + n + k + ".", name = N + (k + 1);
    items.push(M(p + "kind", "Kind of " + name, KINDS), L(p + "expo", "Exponent or inverse length of " + name, -0.7, 0.9), S(p + "coef", "Coefficient of " + name, -1.5, 1.5, 0.01, 2));
    items.slice(-3).forEach(i => { i.when = s => s.get("n_rad_" + n) > k; });
  }
  return items;
};
const driveItems = m => {
  const p = "d" + m + ".";
  const items = [M(p + "kind", "Mode " + (m + 1) + ": kind", [["1", "shift"], ["2", "strain"], ["3", "twist"], ["4", "rigid rotation"]]),
    S(p + "amp", "amplitude", -0.8, 0.8, 0.01, 2), S(p + "omega", "frequency ω", 0, 3, 0.01, 2), S(p + "phase", "phase", -3.15, 3.15, 0.01, 2),
    S(p + "width", "width", 0.3, 4, 0.05, 2), C(p + "uniform", "uniform (no width)"),
    S(p + "cx", "centre x", -1.5, 1.5, 0.05, 2), S(p + "cy", "centre y", -1.5, 1.5, 0.05, 2), S(p + "cz", "centre z", -1.5, 1.5, 0.05, 2),
    S(p + "ux", "u: x", -1, 1, 0.01, 2), S(p + "uy", "u: y", -1, 1, 0.01, 2), S(p + "uz", "u: z", -1, 1, 0.01, 2)];
  ["sxx", "syy", "szz", "sxy", "sxz", "syz"].forEach(c => { const i = S(p + c, "strain S " + c.slice(1), -1, 1, 0.01, 2); i.when = s => s.get(p + "kind") === 2; items.push(i); });
  items.forEach(i => { const w = i.when; i.when = s => s.get("n_drive") > m && (!w || w(s)); });
  return items;
};
const GROUPS = [
  ["Functions and weights", false, [...radial("a"), ...radial("b"), S("w_a_re", "Weight w_A, real part", -1.5, 1.5, 0.01, 2), S("w_a_im", "Weight w_A, imaginary part", -1.5, 1.5, 0.01, 2), S("w_b_re", "Weight w_B, real part", -1.5, 1.5, 0.01, 2), S("w_b_im", "Weight w_B, imaginary part", -1.5, 1.5, 0.01, 2)]],
  ["Geometry", false, [S("R", "Separation R (bohr)", 0.4, 5, 0.01, 2), S("axis_theta", "Axis: angle from z (degrees)", 0, 180, 1, 0), S("axis_phi", "Axis: angle around z (degrees)", -180, 180, 1, 0), S("mid_x", "Midpoint x", -1, 1, 0.01, 2), S("mid_y", "Midpoint y", -1, 1, 0.01, 2), S("mid_z", "Midpoint z", -1, 1, 0.01, 2)]],
  ["Spinor, speed of light, nuclear size", false, [S("spin_theta", "Spin: angle from z (degrees)", 0, 180, 1, 0), S("spin_phi", "Spin: angle around z (degrees)", -180, 180, 1, 0), C("c_infinite", "c infinite (no small component)"), L("c", "Speed of light c (when finite)", 0, 2.3), S("smooth_a", "Smoothing length of nucleus A (Slater)", 0, 0.6, 0.01, 2), S("smooth_b", "Smoothing length of nucleus B", 0, 0.6, 0.01, 2)]],
  ["Contact response (the test perturbation)", true, [S("moment_a", "Moment of nucleus A along z (nuclear magnetons)", -3, 3, 0.05, 2), S("moment_b", "Moment of nucleus B", -3, 3, 0.05, 2), S("coupling_log10", "Coupling multiplied by 10 to the power", 0, 7, 1, 0)]],
  ["Static electric field", true, [S("E_x", "Field E_x (atomic units)", -0.12, 0.12, 0.002), S("E_y", "Field E_y", -0.12, 0.12, 0.002), S("E_z", "Field E_z", -0.12, 0.12, 0.002), S("e_polar", "Polarisation coefficient", -2, 3, 0.05, 2), S("e_transfer", "Transfer coefficient", -2, 2, 0.05, 2), S("nl2", "Nonlinear response (E·d)²", 0, 20, 0.1, 1), S("nl3", "Nonlinear response (E·d)³", 0, 20, 0.1, 1)]],
  ["Magnetic field and rotation", true, [S("b_x", "Magnetic field b_x", -1, 1, 0.01, 2), S("b_y", "Magnetic field b_y", -1, 1, 0.01, 2), S("b_z", "Magnetic field b_z", -1, 1, 0.01, 2), S("b_dia", "Diamagnetic contraction", 0, 1, 0.05, 2), S("b_o_x", "Gauge origin x", -2, 2, 0.1, 1), S("b_o_y", "Gauge origin y", -2, 2, 0.1, 1), S("b_o_z", "Gauge origin z", -2, 2, 0.1, 1), S("rot_x", "Rotation ω_x", -0.3, 0.3, 0.005), S("rot_y", "Rotation ω_y", -0.3, 0.3, 0.005), S("rot_z", "Rotation ω_z", -0.3, 0.3, 0.005), S("rot_o_x", "Rotation origin x", -2, 2, 0.1, 1), S("rot_o_y", "Rotation origin y", -2, 2, 0.1, 1), S("rot_o_z", "Rotation origin z", -2, 2, 0.1, 1)]],
  ["Distortions of each centre's functions", false, [S("quad_a", "Nuclear quadrupole on A", -0.2, 0.2, 0.005), S("quad_theta_a", "its axis: angle from z", 0, 180, 1, 0), S("quad_phi_a", "its axis: angle around z", ...DEG, 0), S("quad_b", "Nuclear quadrupole on B", -0.2, 0.2, 0.005), S("quad_theta_b", "its axis: angle from z", 0, 180, 1, 0), S("quad_phi_b", "its axis: angle around z", ...DEG, 0), S("dip_a", "Spin-dipolar hyperfine on A", -0.2, 0.2, 0.005), S("dip_theta_a", "its moment: angle from z", 0, 180, 1, 0), S("dip_phi_a", "its moment: angle around z", ...DEG, 0), S("dip_b", "Spin-dipolar hyperfine on B", -0.2, 0.2, 0.005), S("dip_theta_b", "its moment: angle from z", 0, 180, 1, 0), S("dip_phi_b", "its moment: angle around z", ...DEG, 0), S("mo_spin", "Magneto-optic, spin term (needs E and b)", -3, 3, 0.05, 2), S("mo_phase", "Magneto-optic, phase term", -3, 3, 0.05, 2)]],
  ["Vector potentials of the nuclei and moving nuclei", false, [S("vp_moment_a", "Moment of A in the vector potential (nuclear magnetons)", 0, 6, 0.05, 2), S("vp_theta_a", "its angle from z", 0, 180, 1, 0), S("vp_phi_a", "its angle around z", ...DEG, 0), S("vp_moment_b", "Moment of B in the vector potential", 0, 6, 0.05, 2), S("vp_theta_b", "its angle from z", 0, 180, 1, 0), S("vp_phi_b", "its angle around z", ...DEG, 0), S("vp_smooth", "Smoothing length of the potentials", 0, 0.6, 0.01, 2), S("v_a_x", "Velocity of A: x", -0.3, 0.3, 0.005), S("v_a_y", "Velocity of A: y", -0.3, 0.3, 0.005), S("v_a_z", "Velocity of A: z", -0.3, 0.3, 0.005), S("v_b_x", "Velocity of B: x", -0.3, 0.3, 0.005), S("v_b_y", "Velocity of B: y", -0.3, 0.3, 0.005), S("v_b_z", "Velocity of B: z", -0.3, 0.3, 0.005), S("gaunt", "Gaunt-like potential", 0, 2, 0.05, 2), S("breit", "Breit-like potential", 0, 2, 0.05, 2), S("etf", "Translation factor", 0, 2, 0.05, 2)]],
  ["Periodic motion (a moving deformation)", false, [M("n_drive", "Modes", [["0", "none"], ["1", "one"], ["2", "two"], ["3", "three"], ["4", "four"]]), ...driveItems(0), ...driveItems(1), ...driveItems(2), ...driveItems(3)]],
];

let slot = null, built = false;
const view = { preset: "pair-gauss-change", mode: 0, angle: 0, quantity: "0", t: 0, playing: false, delta: 0,
  paths: true, current: false, surface: true, bonds: true, points: true, exact: true, basins: false,
  fans: true, iso: true, level: 0.05 };
const controls = [];
let root, map, view3d, info, cpHost, refHost, timeRow, timeSlider, playButton, modeSelect, angleSlider, status;

function build() {
  built = true;
  Q.clear(host);
  slot = new Q.Slot(K);
  const top = Q.el("div", { class: "toy-controls" });
  host.appendChild(top);
  const row = Q.el("div", { class: "toy-row" });
  top.appendChild(row);
  const presetSelect = Q.select(row, "Start from", Q.presets.map(p => [p.id, p.title]), view.preset, v => load(v));
  view.presetSelect = presetSelect;
  Q.button(row, "Reset these settings", () => load(view.preset));
  const deltas = [];
  for (let g = 0; g < 13; g++) { const t = Q.str(Q.ex.w_delta_name(g)); deltas.push([String(g), g ? t : "the contact response (default)"]); }
  view.deltaSelect = Q.select(row, "Perturbation Δ", deltas, "0", v => { view.delta = Number(v); Q.ex.w_set_delta(K, view.delta); update(true); });
  const groups = Q.el("div", { class: "toy-groups" });
  top.appendChild(groups);
  GROUPS.forEach(([title, open, items]) => {
    const d = Q.el("details", {}, [Q.el("summary", { text: title })]);
    if (open) d.open = false;
    groups.appendChild(d);
    items.forEach(it => controls.push(control(d, it)));
  });
  const plane = Q.el("div", { class: "toy-row" });
  host.appendChild(plane);
  modeSelect = Q.select(plane, "Plane", [["0", "through both nuclei"], ["1", "through the nuclei and the first bond point"], ["2", "across the axis at the midpoint"]], "0", v => { view.mode = Number(v); update(true); });
  Q.select(plane, "Map", [["0", "log₁₀ J₀"], ["2", "ΔJ₀"], ["3", "ΔJ₀ / J₀"], ["4", "j along u"], ["5", "j along v"], ["6", "j out of the plane"], ["7", "log₁₀ |j|"], ["8", "continuity source"], ["9", "∂J₀/∂t"], ["10", "small-component share of J₀"], ["11", "|∇J₀|"], ["basins", "basins by ascent"]], view.quantity, v => { view.quantity = v; update(true); });
  angleSlider = Q.slider(host, "Plane turned about the axis (degrees)", 0, 180, 1, 0, v => { view.angle = v; update(false); }, v => Q.fixed(v, 0), () => update(true));
  const overlays = Q.el("div", { class: "toy-row" });
  host.appendChild(overlays);
  [["paths", "gradient paths"], ["current", "current streamlines"], ["surface", "dividing surfaces"], ["bonds", "bond paths"], ["points", "critical points"], ["exact", "exact surface"], ["fans", "surfaces in 3D"], ["iso", "isosurface in 3D"]]
    .forEach(([k, label]) => Q.check(overlays, label, view[k], v => { view[k] = v; update(true); }));
  timeRow = Q.el("div", { class: "toy-controls" });
  host.appendChild(timeRow);
  timeSlider = Q.slider(timeRow, "Time t", 0, 1, 0.001, 0, v => { view.t = v * period(); view.playing = false; playButton.textContent = "Play"; update(false); }, v => Q.fixed(v * period(), 2), () => update(true));
  const tr = Q.el("div", { class: "toy-buttons" });
  timeRow.appendChild(tr);
  playButton = Q.button(tr, "Play", () => {
    view.playing = !view.playing; playButton.textContent = view.playing ? "Pause" : "Play";
    if (view.playing) tick(); else update(true);
  });
  status = Q.status(host, "");
  const views = Q.el("div", { class: "toy-pair" });
  host.appendChild(views);
  map = new Q.Map(views, { ext: [-3, 3, -2.6, 2.6], caption: "The chosen plane", probe: (u, v) => Q.probeText(slot)(u, v) });
  view3d = new Q.View3D(views, "The nuclei, critical points, bond paths, dividing surfaces and an isosurface", 0.82);
  const level = Q.slider(host, "Isosurface J₀ in 3D", -3, -0.3, 0.02, Math.log10(view.level), v => { view.level = Math.pow(10, v); }, v => num(Math.pow(10, v), 3), () => update(true));
  info = Q.el("div", { class: "prose-sec" }); cpHost = Q.el("div"); refHost = Q.el("div", { class: "prose-sec" });
  host.appendChild(info); host.appendChild(cpHost); host.appendChild(refHost);
  load(view.preset);
}

function control(parent, item) {
  const [kind, key, label] = item;
  let c;
  const changed = full_ => { slot.set(key, c.value()); refresh(); update(full_); };
  if (kind === "s" || kind === "l") {
    const log = kind === "l", lo = item[3], hi = item[4], step = log ? 0.005 : item[5];
    const show = v => log ? num(Math.pow(10, v), 4) : Q.fixed(v, item[6]);
    const s = Q.slider(parent, label, lo, hi, step, 0, () => changed(false), show, () => changed(true));
    c = { row: s.row, value: () => log ? Math.pow(10, Number(s.input.value)) : Number(s.input.value), set: v => s.set(log ? Math.log10(v) : v) };
  } else if (kind === "c") {
    const wrap = Q.el("div"); parent.appendChild(wrap);
    const b = Q.check(wrap, label, false, () => changed(true));
    c = { row: wrap, value: () => b.checked ? 1 : 0, set: v => { b.checked = v !== 0; } };
  } else {
    const wrap = Q.el("div"); parent.appendChild(wrap);
    const m = Q.select(wrap, label, item[3], item[3][0][0], () => changed(true));
    c = { row: wrap, value: () => Number(m.value), set: v => { m.value = String(v); } };
  }
  c.key = key; c.when = item.when;
  return c;
}
function refresh() { controls.forEach(c => { c.row.hidden = c.when ? !c.when(slot) : false; }); }
function sync() { controls.forEach(c => c.set(slot.get(c.key))); refresh(); }

function load(id) {
  view.preset = id;
  slot.load(id);
  view.delta = 0; view.deltaSelect.value = "0"; view.presetSelect.value = id;
  view.t = 0; view.playing = false; playButton.textContent = "Play";
  view.mode = 0; modeSelect.value = "0"; view.angle = 0; angleSlider.set(0);
  Q.ex.w_set_norm_order(K, 16);
  sync();
  update(true);
}

/* the period of the first mode, or of one turn */
function period() { const w = slot && slot.get("n_drive") > 0 ? Math.abs(slot.get("d0.omega")) : 0; return w > 0 ? 6.283185307179586 / w : 6.283185307179586; }

let pending = null, busy = false, token = 0;
Q.busyElsewhere.push(() => busy || pending !== null);
function update(fullQuality) {
  pending = pending === true || fullQuality === true;
  if (busy) return;
  busy = true;
  requestAnimationFrame(() => setTimeout(() => {
    const q = pending; pending = null;
    try { draw(q); } catch (e) { status.textContent = "Drawing failed: " + e.message; Q.errors.push("explorer: " + e.message); console.error(e); }
    busy = false;
    if (pending !== null) update(pending);
  }, 0));
}
function tick() {
  if (!view.playing) return;
  view.t = (view.t + period() / 60) % period();
  timeSlider.set(view.t / period());
  if (!busy) update(false);
  setTimeout(() => requestAnimationFrame(tick), 70);
}

function draw(fullQuality) {
  const mine = ++token;
  const heavy = slot.get("c_infinite") === 0 && (slot.get("vp_moment_a") > 0 || slot.get("vp_moment_b") > 0 || ((slot.get("gaunt") > 0 || slot.get("breit") > 0) && Math.hypot(slot.get("v_a_x"), slot.get("v_a_y"), slot.get("v_a_z"), slot.get("v_b_x"), slot.get("v_b_y"), slot.get("v_b_z")) > 0)) || view.delta > 0;
  if (heavy && !fullQuality) { status.textContent = "These settings need a quadrature for the normalisation: drawn when the slider is released."; return; }
  const t0 = performance.now();
  slot.build();
  Q.ex.w_time(K, view.t);
  const inf = slot.info();
  timeRow.hidden = inf.nDrive === 0;
  if (!inf.built) { status.textContent = slot.message(); map.show(null); view3d.show([]); Q.clear(info); Q.clear(cpHost); Q.clear(refHost); return; }
  Q.ex.w_plane(K, view.mode, view.angle);
  let cps = (inf.nDrive > 0 && !fullQuality) ? slot.trackCps() : slot.findCps(inf.nDrive > 0);
  if (!cps.list.length) cps = slot.findCps(false);
  if (view.mode === 1) { Q.ex.w_plane(K, 1, view.angle); cps = slot.trackCps(); }
  const ext = view.mode === 2 ? [-2.6, 2.6, -2.6, 2.6] : [-3, 3, -2.6, 2.6];
  map.ext = ext;
  const f = slot.frame(), nuclei = view.mode === 2 ? null : slot.nuclei();
  const sf = slot.surfaces(fullQuality && view.fans ? 40 : 8, fullQuality && view.fans ? 1 : 0);
  const exact = view.exact && inf.family && view.mode !== 2 ? slot.exactCurve(2.6, 160) : null;
  const spec = { cuts: view.surface ? sf.cuts : null, bonds: view.bonds && view.mode !== 2 ? sf.bonds : null, cps: view.points ? cps.list : null, exact, nuclei };
  const nu = fullQuality ? 150 : 96, nv = fullQuality ? 130 : 84;
  if (view.quantity === "basins") {
    spec.kind = "labels";
    const labels = new Float64Array(96 * 84).fill(NaN);
    spec.grid = { v: labels, nu: 96, nv: 84, lo: 0, hi: 2, ext };
    map.show(spec);
    if (fullQuality) Q.job(function* () {
      for (let j = 0; j < 84; j++) {
        if (mine !== token) return;
        const n = Q.ex.w_basin_row(K, j, 96, 84, ext[0], ext[1], ext[2], ext[3], 0.05);
        labels.set(Q.out(n).subarray(0, 96), j * 96);
        if (j % 7 === 6 || j === 83) map.show(spec);
        yield;
      }
    }, "explorer basins");
  } else {
    const what = Number(view.quantity), grid = slot.grid(what, ext, nu, nv);
    spec.grid = grid;
    if (what === 0 || what === 7) { spec.kind = "seq"; spec.contours = Q.contourLevels; spec.scaleName = what === 7 ? "log₁₀ |j|" : "log₁₀ J₀"; }
    else if (what === 10 || what === 11) { spec.kind = "seq"; spec.floor = grid.lo; spec.scaleName = what === 10 ? "small-component share" : "|∇J₀|"; }
    else { spec.kind = "div"; spec.span = Math.max(Math.abs(grid.lo), Math.abs(grid.hi)) || 1; spec.scaleName = "the quantity"; }
    if (fullQuality && view.paths) { spec.streams = slot.streams(0, ext, 0.24); spec.streamName = "paths of ∇J₀"; }
    if (fullQuality && view.current) { const j = slot.streams(1, ext, 0.24); spec.streams = (spec.streams || []).concat(j); spec.streamName = view.paths ? "paths of ∇J₀ and of j" : "streamlines of j"; }
    spec.xlabel = view.mode === 2 ? "u (bohr, across the axis)" : "u (bohr)";
    map.show(spec);
  }
  if (!fullQuality) { status.textContent = slot.message() || ""; return; }
  /* three dimensions */
  const items = Q.sceneBasics(slot, cps.list, view.bonds ? sf.bonds : null);
  if (view.fans) sf.fans.forEach(fan => items.push(...Q.fanItems(fan, "orange", 0.5)));
  if (view.iso && view.level > 0) items.push(...Q.iso3d(slot, view.level, true, 0.35, 0.15));
  view3d.show(items, 2.9);
  report(inf, cps, sf, performance.now() - t0);
}

function report(inf, cps, sf, ms) {
  const floor = Q.floorText(cps);
  status.textContent = (slot.message() ? slot.message() + " " : "") + "Computed in " + Math.round(ms) + " ms." +
    (cps.below ? " Points listed below the floor " + floor + ": " + cps.below + ", uncertified: marked in the table, and drawn hollow where a view reaches them; the seeds do not search that tail systematically, so further points may exist there." : "") +
    (cps.ph !== 1 ? " The Poincaré–Hopf sum over the listed points at or above the floor differs from 1: points there are missing, spurious or degenerate, or the region where J₀ reaches the floor is not a ball." : "") +
    (cps.full ? " The list is full, so further points may have been dropped." : "");
  Q.clear(info); Q.clear(cpHost); Q.clear(refHost);
  const norm = ["closed form", "supplied", "none (N = 1)", "quadrature"][inf.normFlags] || "";
  Q.table(info, "State", ["Quantity", "Value"], [["normalisation 𝒩", full(inf.N0 + inf.dN) + " (" + norm + (inf.normFlags === 3 ? ", its own estimate " + sci(inf.estimate) : "") + ")"], ["primitives", String(inf.nPrim)], ["contact response ε_A, ε_B", sci(inf.eps[0], 12) + ", " + sci(inf.eps[1], 12)], ["critical points at or above the floor " + floor + ": n, b, r, c (numerical, not certified)", cps.count.join(", ") + "; n − b + r − c = " + cps.ph], ["points listed below that floor, uncertified", String(cps.below)]], [1]);
  Q.table(cpHost, "Critical points of J₀ listed, in the plane's coordinates (numerical; no list is claimed complete)", ["Type", "u", "v", "w", "J₀", "eigenvalues"], cps.list.map(p => [Q.typeName(p), num(p.u, 8), num(p.v, 8), num(p.w, 3), num(p.J0, 8), (p.flags & 1) ? "cusp" : Array.from(p.eig, e => num(e, 4)).join(", ")]), [1, 2, 3, 4]);
  if (!inf.family) { Q.status(refHost, "No exact reference for these settings: " + slot.familyWhy() + "."); return; }
  if (sf.worst >= 0) Q.status(refHost, "Exact reference: the traced surfaces stay within " + sci(sf.worst) + " bohr of the exact surface near the nuclei.");
  if (inf.eps[0] !== 0 || inf.eps[1] !== 0) {
    const o = slot.call("w_gatea");
    if (o[0] === 0) {
      Q.table(refHost, "The change made by the contact response, exact (reference)", ["Quantity", "Atom A", "Atom B"], [0, 1, 2].map(q => ["Δ" + "NMQ"[q], full(o[18 + 2 * q]), full(o[19 + 2 * q])]), [1, 2]);
      Q.table(refHost, "The toy beside it: the shift of the surface on the axis", ["Quantity", "Value"], [["exact", full(o[2])], ["toy's bond point", full(o[58])], ["relative difference", sci(o[60])]], [1]);
      const b = Q.el("div", { class: "toy-buttons" });
      refHost.appendChild(b);
      const out = Q.el("div");
      refHost.appendChild(out);
      Q.button(b, "Follow the change by fixed quadratures (about a second)", () => {
        Q.clear(out); Q.status(out, "Running the quadratures.");
        Q.job(() => {
          const m = slot.call("w_methods");
          Q.clear(out);
          if (m[0] !== 0) { Q.status(out, "No result for these settings."); return; }
          const rows = [], nm = m[1];
          for (let i = 0; i < nm; i++) { const r = m.subarray(2 + 10 * i, 12 + 10 * i); for (let k = 0; k < 3; k++) rows.push(["method " + r[0], "Δ" + "NMQ"[k] + "_A", full(r[1 + k]), sci(r[4 + k])]); }
          Q.table(out, "The toy's changes of atom A by fixed quadratures", ["Method", "Quantity", "Value", "Relative error"], rows, [2, 3]);
        }, "explorer methods");
      });
    }
  } else {
    const o = slot.call("w_populations");
    if (o[0] === 0) Q.table(refHost, "Atomic populations and moments: exact (reference) and the toy by quadrature", ["Quantity", "Exact, A", "Exact, B", "Quadrature − exact, A", "B"], [0, 1, 2].map(q => ["NMQ"[q], full(o[1 + 2 * q]), full(o[2 + 2 * q]), sci(o[7 + 2 * q]), sci(o[8 + 2 * q])]), [1, 2, 3, 4]);
  }
}

Q.openExplorer = function (id) {
  const open = () => { if (!built) build(); load(id); };
  Q.ready.then(() => { Q.job(open, "explorer"); document.getElementById("s-explorer").scrollIntoView({ behavior: "smooth" }); });
};
Q.ready.then(() => Q.whenSeen(host, () => { if (!built) build(); }, "explorer"));
})();
