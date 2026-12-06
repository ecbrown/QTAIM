/* page-sections.js: the sections of the page, each filled from the module when it
 * comes into view. MIT. */
(function () {
"use strict";
const Q = window.QTOY, $ = id => document.getElementById(id);
const MERIDIAN = [-3, 3, -2.4, 2.4];
/* one slot of the module per section that keeps a state between calls; "scratch" is loaded and used within one step */
const SLOT = { gauss: 0, slater: 1, gaussHf: 2, slaterHf: 3, field: 4, moving: 6, axial: 7, cross: 8, scratch: 9, quantum: 10, iso: 11, change: 12, coupling: 13 };
const NAMES = { "-3": "maximum", "-1": "bond point", "1": "ring point", "3": "cage point" };
const typeName = p => ((p.flags & 2) ? "degenerate point" : NAMES[p.sig] + ((p.flags & 1) ? " (cusp)" : "")) + ((p.flags & 4) ? ", below the floor: uncertified" : "");
Q.typeName = typeName;
/* the floor on J0 of a list of critical points, as the module holds it */
Q.floorText = r => "J₀ = " + Q.sci(r.floor, 0);
const OBS = ["N", "M", "Q"], ATOMS = ["A", "B"];
const num = Q.num, sci = Q.sci, full = Q.full;
/* what the sections found, for the summary after them */
const found = {}, listeners = [];
const note = (key, value) => { found[key] = value; listeners.forEach(f => f()); };

/* three of a slot's settings as a vector, as the module holds them */
const vector = (slot, a, b, c) => "(" + [a, b, c].map(k => Q.plain(slot.get(k))).join(", ") + ")";
Q.probeText = slot => (u, v) => {
  const p = slot.probe(u, v);
  return "u " + Q.fixed(u, 3) + ", v " + Q.fixed(v, 3) + ": J₀ " + num(p[0], 8) + ", |∇J₀| " + num(p[5], 4) +
    (p[1] !== 0 && Number.isFinite(p[1]) ? ", ΔJ₀ " + sci(p[1], 4) : "") +
    (Math.hypot(p[9], p[10], p[11]) > 0 ? ", |j| " + num(Math.hypot(p[9], p[10], p[11]), 3) : "");
};
/* the standard drawing of a state: log J0, gradient paths, nuclei */
function baseSpec(slot, ext, nu, nv) {
  const f = slot.frame();
  return { kind: "seq", grid: slot.grid(0, ext, nu, nv), contours: Q.contourLevels, nuclei: [f.A, f.B] };
}

/* ---------------------------------------------------------------- the model's constants */
function constants() {
  const host = Q.clear($("w-model-constants"));
  const n = Q.ex.w_tiny_numbers(), o = Q.out(n);
  Q.table(host, "Constants of the C toy, as its code holds them", ["Constant", "Value"], [
    ["speed of light c (atomic units)", Q.plain(o[3])], ["electron |g|", Q.plain(o[4])],
    ["proton mass / electron mass", Q.plain(o[5])], ["deuteron mass / electron mass", Q.plain(o[7])],
    ["proton moment, nuclear magnetons", Q.plain(o[6])], ["contact-response factor η", Q.plain(o[8])]], [1]);
}

/* ---------------------------------------------------------------- two test states */
function states() {
  const host = Q.clear($("w-states"));
  const pair = Q.el("div", { class: "toy-pair" });
  host.appendChild(pair);
  const slots = [new Q.Slot(SLOT.gauss).load("pair-gauss"), new Q.Slot(SLOT.slater).load("pair-slater")];
  const maps = [];
  const rows = [[], [], [], [], [], [], [], [], []];
  slots.forEach((s, k) => {
    s.build();
    const name = k ? "Slater pair" : "Gaussian pair";
    const m = new Q.Map(pair, { ext: MERIDIAN, caption: name + ": log₁₀ J₀ and gradient paths", probe: Q.probeText(s) });
    const spec = baseSpec(s, MERIDIAN, 150, 120);
    spec.streams = s.streams(0, MERIDIAN, 0.24); spec.streamName = "paths of ∇J₀";
    m.show(spec);
    maps.push(m);
    const f = s.frame(), i = s.info();
    rows[0].push(s.get("ra0.kind") === 0 ? "Gaussian" : "Slater, point nuclei");
    rows[1].push(num(s.get("ra0.expo"), 4));
    rows[2].push(num(s.get("w_a_re"), 4) + ", " + num(s.get("w_b_re"), 4));
    rows[3].push(num(s.get("R"), 6) + " bohr");
    rows[4].push("(" + Array.from(f.eu, x => Q.fixed(x, 4)).join(", ") + ")");
    rows[5].push("(" + Array.from(f.origin, x => Q.fixed(x, 4)).join(", ") + ")");
    rows[6].push(s.get("c_infinite") ? "infinite" : num(s.get("c"), 12));
    rows[7].push(full(i.N0 + i.dN));
    rows[8].push(sci(s.call("w_symmetry")[0]));
    const b = Q.el("button", { type: "button", text: "Open the " + name + " in the explorer" });
    b.addEventListener("click", () => Q.openExplorer(k ? "pair-slater" : "pair-gauss"));
    m.legend.parentNode.appendChild(Q.el("div", { class: "toy-buttons" }, [b]));
  });
  const labels = ["functions", "exponent", "weights w_A, w_B", "separation R", "axis, A to B", "midpoint", "speed of light c", "normalisation 𝒩", "largest relative variation of J₀ around the axis"];
  Q.table(host, "The two test states, computed in this page", ["Setting", "Gaussian pair", "Slater pair"], rows.map((r, i) => [labels[i], r[0], r[1]]), [1, 2]);
  const pop = slots[1].call("w_populations");
  Q.status(host, "Slater pair: integral of J₀ minus 1, by quadrature in prolate spheroidal coordinates: " + sci(pop[14]) + ".");
}

/* ---------------------------------------------------------------- critical points */
function cps() {
  const host = Q.clear($("w-cps"));
  [[SLOT.gauss, "pair-gauss", "Gaussian pair"], [SLOT.slater, "pair-slater", "Slater pair"]].forEach(([k, id, name]) => {
    const s = new Q.Slot(k).load(id); s.build();
    const r = s.findCps(false);
    Q.table(host, name, ["Type", "u", "distance from the axis", "J₀", "Hessian eigenvalues"], r.list.map(p =>
      [typeName(p), num(p.u, 12), sci(Math.hypot(p.v, p.w)), num(p.J0, 8), (p.flags & 1) ? "none at a cusp" : Array.from(p.eig, e => num(e, 4)).join(", ")]), [1, 2, 3]);
    Q.status(host, "Over the listed points at or above the floor " + Q.floorText(r) + ": n, b, r, c = " + r.count.join(", ") + "; n − b + r − c = " + r.ph + ". Listed below the floor, uncertified: " + r.below + ".");
    note("cps" + k, r.count.join(", ") + (r.below ? " (and " + r.below + " below the floor, uncertified)" : ""));
  });
}

/* ---------------------------------------------------------------- the exact surface */
function surfaces() {
  const host = Q.clear($("w-surface"));
  const pair = Q.el("div", { class: "toy-pair" });
  host.appendChild(pair);
  const rows = [], labels = ["largest |n·∇J₀| / |∇J₀| on the exact surface, 30 points", "fixed-step path from the bond point: largest distance from the exact surface (bohr)", "this page's adaptive tracer: largest distance (bohr)", "bond point, u from Newton's method", "exact surface on the axis, u", "maxima and bond point found against the exact ones (bohr)"];
  const cols = [];
  [[SLOT.gauss, "pair-gauss", "Gaussian pair"], [SLOT.slater, "pair-slater", "Slater pair"]].forEach(([k, id, name]) => {
    const s = new Q.Slot(k).load(id); s.build();
    const c = s.findCps(false), sf = s.surfaces(8, 0), chk = s.call("w_surface_checks");
    const m = new Q.Map(pair, { ext: MERIDIAN, caption: name + ": exact surface under the traced one", probe: Q.probeText(s) });
    const spec = baseSpec(s, MERIDIAN, 150, 120);
    spec.exact = s.exactCurve(2.4, 200); spec.cuts = sf.cuts; spec.bonds = sf.bonds; spec.cps = c.list;
    m.show(spec);
    cols.push([sci(chk[0]), sci(chk[1]), sci(sf.worst), num(chk[2], 15), num(chk[3], 15), sci(Math.max(chk[6], chk[7]))]);
  });
  labels.forEach((l, i) => rows.push([l, cols[0][i], cols[1][i]]));
  Q.table(host, "The traced surfaces against the exact ones", ["Check", "Gaussian pair", "Slater pair"], rows, [1, 2]);
  const s = new Q.Slot(SLOT.gauss), chk = s.call("w_surface_checks");
  Q.status(host, "Gaussian pair, roots of g′ from the reference (maximum, bond point, maximum): u = " + [chk[4], chk[3], chk[5]].map(x => num(x, 17)).join(", ") + ".");
}

/* ---------------------------------------------------------------- basins */
const GRID = [-2.975, 2.975, -2.375, 2.375], NU = 120, NV = 96, MARGIN = 0.05;
function* basins() {
  const host = Q.clear($("w-basins"));
  const pair = Q.el("div", { class: "toy-pair" });
  host.appendChild(pair);
  const tableHost = Q.el("div");
  host.appendChild(tableHost);
  const results = [];
  for (const [k, id, name] of [[SLOT.gauss, "pair-gauss", "Gaussian pair"], [SLOT.slater, "pair-slater", "Slater pair"]]) {
    const s = new Q.Slot(k).load(id); s.build();
    const c = s.findCps(false), f = s.frame();
    const m = new Q.Map(pair, { ext: GRID, caption: name + ": basins by steepest ascent" });
    const labels = new Float64Array(NU * NV).fill(NaN);
    const spec = { kind: "labels", grid: { v: labels, nu: NU, nv: NV, lo: 0, hi: 2, ext: GRID }, exact: s.exactCurve(2.4, 200), cps: c.list, nuclei: [f.A, f.B] };
    let far = 0, agree = 0, none = 0;
    for (let j = 0; j < NV; j++) {
      const n = Q.ex.w_basin_row(k, j, NU, NV, GRID[0], GRID[1], GRID[2], GRID[3], MARGIN), o = Q.out(n);
      labels.set(o.subarray(0, NU), j * NU);
      far += o[NU]; agree += o[NU + 1]; none += o[NU + 2];
      if (j % 6 === 5 || j === NV - 1) m.show(spec);
      yield;
    }
    results.push([name, String(NU * NV), String(far), String(agree), String(none)]);
    note("basins" + k, { far, agree });
  }
  Q.table(tableHost, "Points of the map whose ascent ends at the maximum on their side of the exact surface; points closer to it than " + MARGIN + " bohr are left out", ["State", "Grid points", "Farther than the margin", "Ascent agrees with the exact side", "Reached no maximum"], results, [1, 2, 3, 4]);
}

/* an isosurface, the exact surface and the nuclei, for the rotatable view */
function iso3d(s, level, cut, alpha, step) {
  const n = Q.ex.w_isosurface(s.k, level, step || 0.12, -3.0, 3.0, 2.1, cut ? 1 : 0), o = Q.out(n), items = [];
  for (let i = 0; i < o[0]; i++) {
    const t = o.subarray(1 + 10 * i, 11 + 10 * i);
    items.push({ tri: t.subarray(0, 9), color: t[9] === 1 ? "blue" : t[9] === 2 ? "orange" : "muted", alpha });
  }
  return items;
}
Q.iso3d = iso3d;
function revolved(curve, vmax, cut, color, alpha) {
  const pts = [];
  for (let i = 0; i < curve.length; i += 2) if (curve[i + 1] >= 0 && curve[i + 1] <= vmax) pts.push([curve[i], curve[i + 1]]);
  const items = [], na = cut ? 24 : 48, a0 = cut ? Math.PI : 0, a1 = 2 * Math.PI;
  const P = (p, a) => [p[0], p[1] * Math.cos(a), p[1] * Math.sin(a)];
  for (let j = 0; j < na; j++) for (let i = 0; i + 1 < pts.length; i += 2) {
    const q = Math.min(i + 2, pts.length - 1), a = a0 + (a1 - a0) * j / na, b = a0 + (a1 - a0) * (j + 1) / na;
    items.push({ tri: [...P(pts[i], a), ...P(pts[q], a), ...P(pts[q], b)], color, alpha }, { tri: [...P(pts[i], a), ...P(pts[q], b), ...P(pts[i], b)], color, alpha });
  }
  return items;
}
Q.sceneBasics = function (s, cps, bonds) {
  const items = [], f = s.frame(), nu = s.nuclei();
  nu.forEach((n, i) => items.push({ point: n, sig: -3, name: i ? "B" : "A" }));
  (cps || []).forEach(p => { if (p.sig !== -3) items.push({ point: [p.u, p.v, p.w], sig: p.sig, flags: p.flags }); });
  (bonds || []).forEach(b => items.push({ line: b, color: "ink", width: 2 }));
  return items;
};
function basins3d() {
  const host = Q.clear($("w-basins3d"));
  const controls = Q.el("div", { class: "toy-controls" });
  host.appendChild(controls);
  const view = new Q.View3D(host, "Isosurfaces of J0 coloured by basin, cut in half, with the exact interatomic surface", 0.7);
  const note = Q.status(host, "");
  const state = { which: "pair-slater", outer: 0.02, inner: 0.065, cut: true, surface: true };
  let sceneCache = null;
  const draw = () => {
    Q.job(() => {
      const s = new Q.Slot(SLOT.iso).load(state.which); s.build();
      const c = s.findCps(false), sf = s.surfaces(8, 0);
      let items = iso3d(s, state.outer, state.cut, 0.3).concat(iso3d(s, state.inner, state.cut, 1));
      const curve = s.exactCurve(1.9, 40);
      if (state.surface && curve) items = items.concat(revolved(curve, 1.9, false, "violet", 0.45));
      items = items.concat(Q.sceneBasics(s, c.list, sf.bonds));
      sceneCache = items;
      view.show(items, 2.9);
      Q.say(note, items.length + " pieces drawn. Blue: basin A; orange: basin B; violet: the exact surface.");
    }, "basins in three dimensions");
  };
  Q.select(controls, "State", [["pair-slater", "Slater pair"], ["pair-gauss", "Gaussian pair"]], state.which, v => { state.which = v; draw(); });
  const levels = x => num(x, 3);
  Q.slider(controls, "Outer isosurface J₀", 0.004, 0.06, 0.001, state.outer, v => { state.outer = v; }, levels, draw);
  Q.slider(controls, "Inner isosurface J₀", 0.03, 0.25, 0.005, state.inner, v => { state.inner = v; }, levels, draw);
  Q.check(controls, "Cut in half", true, v => { state.cut = v; draw(); });
  Q.check(controls, "Exact surface", true, v => { state.surface = v; draw(); });
  draw();
}

/* ---------------------------------------------------------------- populations */
function populations() {
  const host = Q.clear($("w-populations"));
  const rows = [], closure = [];
  [[SLOT.gauss, "pair-gauss", "Gaussian"], [SLOT.slater, "pair-slater", "Slater"]].forEach(([k, id, name]) => {
    const s = new Q.Slot(k).load(id); s.build();
    const o = s.call("w_populations");
    if (o[0] !== 0) return;
    for (let a = 0; a < 2; a++) for (let q = 0; q < 3; q++) rows.push([name, ATOMS[a], OBS[q], full(o[1 + 2 * q + a]), sci(o[7 + 2 * q + a], 2)]);
    closure.push(name + " pair: N_A + N_B − 1 is " + sci(o[13]) + " from the exact values and " + sci(o[14]) + " from the quadrature; surface used at u = " + num(o[15], 15) + ", exact " + num(o[16], 15) + ".");
  });
  Q.table(host, "Atomic populations and moments: exact values (the reference), and the quadrature of the toy's J₀ up to the surface through its own bond point", ["Pair", "Atom", "Quantity", "Exact value", "Quadrature − exact"], rows, [3, 4]);
  closure.forEach(t => Q.status(host, t));
}

/* ---------------------------------------------------------------- the tiny change */
function tinyNumbers() {
  const host = Q.clear($("w-tiny-numbers"));
  const o = Q.out(Q.ex.w_tiny_numbers());
  Q.table(host, "The size of the test perturbation", ["Quantity", "Value"], [["ε, from the C toy's contact-response formula", full(o[0])], ["hydrogen 1s contact energy, aligned spins (moments opposed), fixed proton (hartree)", full(o[1])], ["contact energy + ε", sci(o[2], 3)]], [1]);
}
function tinyExact() {
  const host = Q.clear($("w-tiny-exact"));
  const controls = Q.el("div", { class: "toy-controls" });
  host.appendChild(controls);
  const out = Q.el("div", { class: "prose-sec" });
  host.appendChild(out);
  const fill = k => {
    Q.clear(out);
    const rows = [], pointRows = [[], [], [], [], []], notes = [];
    [[SLOT.gaussHf, "pair-gauss-change", "Gaussian"], [SLOT.slaterHf, "pair-slater-change", "Slater"]].forEach(([n, id, name]) => {
      const s = new Q.Slot(n).load(id); s.set("coupling_log10", k); s.build();
      const o = s.call("w_gatea");
      if (o[0] !== 0) { notes.push(name + " pair: no surface of this kind at this coupling."); return; }
      for (let a = 0; a < 2; a++) for (let q = 0; q < 3; q++) { const i = 2 * q + a; rows.push([name, ATOMS[a], OBS[q], full(o[18 + i]), sci(o[24 + i], 9), sci(o[30 + i], 9), sci(o[36 + i], 9)]); }
      notes.push(name + " pair: exact ΔN_A + ΔN_B = " + sci(o[62]) + ".");
      pointRows[0].push(full(o[2])); pointRows[1].push(full(o[58])); pointRows[2].push(sci(o[60])); pointRows[3].push(full(o[3])); pointRows[4].push(full(o[59]));
    });
    Q.table(out, "Exact changes at " + (k ? "10" + ["", "¹", "²", "³", "⁴", "⁵"][k] + " times" : "") + " physical strength (reference)", ["Pair", "Atom", "Quantity", "Exact change", "Fixed region", "Swept region", "First order"], rows, [3, 4, 5, 6]);
    const labels = ["exact shift of the surface on the axis (bohr)", "toy: shift of its bond point", "relative difference", "exact first-order shift", "toy: −∂ₙΔJ₀ / Hₙₙ at the unperturbed bond point"];
    if (pointRows[0].length === 2) Q.table(out, "The surface moves: the toy's own bond point beside the exact reference", ["Quantity", "Gaussian pair", "Slater pair"], labels.map((l, i) => [l, pointRows[i][0], pointRows[i][1]]), [1, 2]);
    notes.forEach(t => Q.status(out, t));
  };
  Q.slider(controls, "Coupling multiplied by 10 to the power", 0, 5, 1, 0, v => fill(v), v => String(v));
  fill(0);
}
function* tinyMethods() {
  const host = Q.clear($("w-tiny-methods"));
  const wait = Q.status(host, "Running the quadratures.");
  const results = [];
  for (const [n, id, name] of [[SLOT.gaussHf, "pair-gauss-change", "Gaussian"], [SLOT.slaterHf, "pair-slater-change", "Slater"]]) {
    const s = new Q.Slot(n).load(id); s.build();
    results.push([name, s.call("w_methods")]);
    yield;
  }
  wait.remove();
  const names = { 1: "1: difference of two integrals", 2: "2: change density + first-order shift", 3: "3: change density + second-order shift" };
  results.forEach(([name, o]) => {
    if (o[0] !== 0) return;
    const nm = o[1], rows = [], values = [];
    for (let m = 0; m < nm; m++) {
      const q = o.subarray(2 + 10 * m, 12 + 10 * m), label = (name === "Slater" && q[0] === 3) ? "3: change density + exact shift" : names[q[0]];
      for (let k = 0; k < 3; k++) rows.push([label, OBS[k] + "_A", sci(q[4 + k]), sci(q[7 + k])]);
      values.push([label, q.subarray(1, 4)]);
    }
    const end = 2 + 10 * nm + 3;
    const three = (m, at) => o.subarray(2 + 10 * m + at, 2 + 10 * m + at + 3);
    note("methods" + name, { best: Math.max(...three(nm - 1, 4)), full: Math.max(...three(0, 4)), estimate: Math.min(...three(0, 7)) });
    Q.table(host, name + " pair: relative error of the change at physical strength, beside the usual estimate from two quadrature orders", ["Method", "Quantity", "Error of the change", "Estimate from two orders"], rows, [2, 3]);
    Q.table(host, name + " pair: the change itself, toy beside exact", ["Quantity", "Exact (reference)"].concat(values.map(v => "toy, method " + v[0][0])), [0, 1, 2].map(k => ["Δ" + OBS[k] + "_A", full(o[end + k])].concat(values.map(v => full(v[1][k])))), [1, 2, 3, 4]);
  });
}
function tinyMap() {
  const host = Q.clear($("w-tiny-map"));
  const controls = Q.el("div", { class: "toy-controls" });
  host.appendChild(controls);
  const s = new Q.Slot(SLOT.change).load("pair-gauss-change"); s.build();
  const c = s.findCps(false), sf = s.surfaces(8, 0);
  const m = new Q.Map(host, { ext: MERIDIAN, caption: "Gaussian pair: the change of J₀ made by the perturbation, formed without subtracting two densities", probe: Q.probeText(s) });
  const draw = what => {
    const grid = s.grid(what, MERIDIAN, 180, 144);
    const span = Math.max(Math.abs(grid.lo), Math.abs(grid.hi));
    m.show({ kind: "div", grid, span, scaleName: what === 2 ? "ΔJ₀" : "ΔJ₀ / J₀", cuts: sf.cuts, cps: c.list, nuclei: [s.frame().A, s.frame().B] });
  };
  Q.select(controls, "Shown", [["2", "ΔJ₀"], ["3", "ΔJ₀ / J₀"]], "2", v => draw(Number(v)));
  draw(2);
}
function tinyCoupling() {
  const host = Q.clear($("w-tiny-coupling"));
  const controls = Q.el("div", { class: "toy-controls" });
  host.appendChild(controls);
  const exactPlot = new Q.Plot(host, { caption: "The exact change divided by the coupling approaches first order: |change / (factor × first order) − 1|", logx: true, logy: true, xlabel: "coupling, in units of ε", ylabel: "departure from first order" });
  const toyPlot = new Q.Plot(host, { caption: "The toy's difference of two integrations: relative error of the change", logx: true, logy: true, xlabel: "coupling, in units of ε", ylabel: "relative error" });
  const colors = ["blue", "orange", "aqua"];
  let which = "pair-gauss-change", toy = null, token = 0;
  const exact = () => {
    const s = new Q.Slot(SLOT.coupling).load(which); s.build();
    const o = s.call("w_coupling");
    const x = [], y = [[], [], []];
    for (let k = 0; k <= 5; k++) { const r = o.subarray(1 + 5 * k, 6 + 5 * k); x.push(r[0]); for (let q = 0; q < 3; q++) y[q].push(r[2 + q]); }
    exactPlot.show(y.map((v, q) => ({ name: OBS[q] + "_A", x, y: v, color: colors[q], marks: true })));
  };
  const quadrature = () => {
    const mine = ++token;
    Q.job(function* () {
      const x = [], y = [[], [], []];
      for (let k = 0; k <= 5; k++) {
        const s = new Q.Slot(SLOT.coupling).load(which); s.build();
        const o = s.call("w_coupling_quadrature", k);
        if (mine !== token) return;
        x.push(Math.pow(10, k));
        for (let q = 0; q < 3; q++) y[q].push(o[0] === 0 ? o[1 + q] : NaN);
        toyPlot.show(y.map((v, q) => ({ name: OBS[q] + "_A", x: x.slice(), y: v.slice(), color: colors[q], marks: true })));
        yield;
      }
    }, "coupling quadratures");
  };
  Q.select(controls, "State", [["pair-gauss-change", "Gaussian pair"], ["pair-slater-change", "Slater pair"]], which, v => { which = v; exact(); quadrature(); });
  exact();
  quadrature();
}

/* ---------------------------------------------------------------- derivatives */
function* derivatives() {
  const host = Q.clear($("w-jets"));
  const cases = [["Gaussian pair, closed form", "pair-gauss", null], ["Slater pair, differences", "pair-slater", null], ["Magnetic field, differences", "pair-gauss", { b_x: 0.3, b_y: -0.2, b_z: 0.5 }]];
  const colors = ["blue", "orange", "aqua"], series = [], rows = [];
  let magnetic = "";
  for (let i = 0; i < cases.length; i++) {
    const [name, id, set] = cases[i];
    const s = new Q.Slot(SLOT.scratch).load(id);
    for (const k in set || {}) s.set(k, set[k]);
    if (set) magnetic = vector(s, "b_x", "b_y", "b_z");
    s.build();
    const err = [0, 0, 0, 0, 0, 0, 0];
    let nrel = NaN;
    for (let p = 0; p < 3; p++) {
      const o = s.call("w_jet_errors", p);
      for (let n = 0; n <= 6; n++) err[n] = Math.max(err[n], o[1 + n]);
      if (o[0] === 0) nrel = Number.isNaN(nrel) ? Math.abs(o[15]) : Math.max(nrel, Math.abs(o[15]));
    }
    series.push({ name, x: [0, 1, 2, 3, 4, 5, 6], y: err, color: colors[i], marks: true });
    note("jets" + i, Math.max(...err));
    rows.push([name].concat(err.map(e => sci(e, 1))).concat([Number.isNaN(nrel) ? "" : sci(nrel, 1)]));
    yield;
  }
  const plot = new Q.Plot(host, { caption: "Toy derivatives of J₀: largest difference from the reference at each order, divided by the largest derivative of that order, over three points", logy: true, xlabel: "order of derivative", ylabel: "relative difference", xstep: 1 });
  plot.show(series);
  Q.table(host, "The same figures by order; order 0 of the difference checks compares with a second evaluation of J₀ without Taylor arithmetic", ["Reference", "0", "1", "2", "3", "4", "5", "6"], rows.map(r => r.slice(0, 8)), [1, 2, 3, 4, 5, 6, 7]);
  Q.status(host, "The magnetic-field case is the Gaussian pair with the field b = " + magnetic + " switched on.");
  Q.status(host, "The closed form of the Gaussian pair also gives its own normalisation 𝒩; relative to the toy's it differs by " + rows[0][8] + ".");
  const timing = [];
  const s = new Q.Slot(SLOT.scratch).load("pair-gauss"); s.build();
  for (const order of [-1, 1, 2, 3, 4, 5, 6]) {
    /* bounded, so that a browser with a frozen clock cannot run on */
    const most = order < 0 ? 51200 : order < 4 ? 12800 : 3200;
    let count = 200, ms = 0;
    for (;;) {
      const t0 = performance.now(); Q.ex.w_jet_repeat(SLOT.scratch, order, count); ms = performance.now() - t0;
      if (ms > 25 || count >= most) break;
      count *= 4;
    }
    timing.push([order < 0 ? "J₀ alone" : "all derivatives to order " + order, num(1000 * ms / count, 3)]);
    yield;
  }
  Q.table(host, "Cost of one evaluation of the Gaussian pair in this browser", ["Evaluation", "Microseconds"], timing, [1]);
}

/* ---------------------------------------------------------------- the static electric field */
function* field() {
  const host = Q.clear($("w-field"));
  const s = new Q.Slot(SLOT.field).load("pair-field"); s.build();
  const eq = s.call("w_field_equivalence");
  Q.table(host, "The Gaussian pair in the tilted field E = " + vector(s, "E_x", "E_y", "E_z") + " with p = " + Q.plain(s.get("e_polar")) + " and q = " + Q.plain(s.get("e_transfer")) + ", against the shifted and reweighted pair written as its own state", ["Check", "Value"], [["largest relative difference of the two densities", sci(eq[1])], ["tilted field: largest |n·∇J₀| / |∇J₀| on the shifted plane", sci(eq[2])]], [1]);
  const controls = Q.el("div", { class: "toy-controls" });
  host.appendChild(controls);
  const views = Q.el("div", { class: "toy-pair" });
  host.appendChild(views);
  const m = new Q.Map(views, { ext: MERIDIAN, caption: "Field along the axis: J₀, the traced surface and the exact plane", probe: Q.probeText(s) });
  const plot = new Q.Plot(views, { caption: "Gaussian pair: population of atom A against the field along the axis", xlabel: "field along the axis (atomic units)", ylabel: "population of atom A", aspect: 0.8, format: x => num(x, 12) });
  const note_ = Q.status(host, ""), dotNote = Q.status(host, "");
  const xs = [], exact = [], dots = [];
  let apart = 0;
  let current = null;
  const redraw = () => plot.show([{ name: "exact (reference on the shifted pair)", x: xs.slice(), y: exact.slice(), color: "violet" }, { name: "quadrature of the field-dressed density", x: dots.map(d => d[0]).concat(current ? [current[0]] : []), y: dots.map(d => d[1]).concat(current ? [current[1]] : []), color: "ink", line: false, marks: true }].filter(q => q.x.length));
  const show = f => {
    const o = s.call("w_field_point", f);
    if (o[0] !== 0) { Q.say(note_, "No exact surface at this field."); return; }
    current = [f, o[2]];
    const c = s.findCps(false), sf = s.surfaces(8, 0), spec = baseSpec(s, MERIDIAN, 140, 112);
    spec.exact = s.exactCurve(2.4, 100); spec.cuts = sf.cuts; spec.bonds = sf.bonds; spec.cps = c.list;
    m.show(spec);
    Q.say(note_, "Field " + num(f, 3) + " along the axis, p = " + Q.plain(s.get("e_polar")) + ", q = " + Q.plain(s.get("e_transfer")) + ": exact N_A " + full(o[1]) + ", quadrature " + full(o[2]) + ", difference " + sci(o[5]) + "; bond point u " + num(o[3], 12) + ", exact " + num(o[4], 12) + ".");
    redraw();
  };
  Q.slider(controls, "Field along the axis (atomic units)", -0.1, 0.1, 0.005, 0.03, v => show(v), v => num(v, 3));
  show(0.03);
  yield;
  for (let i = 0; i <= 20; i++) {
    const f = (i - 10) / 100, p = new Q.Slot(SLOT.scratch).load("pair-gauss"), o = p.call("w_field_point", f);
    xs.push(f); exact.push(o[0] === 0 ? o[1] : NaN);
    if (i === 2 || i === 6 || i === 14 || i === 18) { dots.push([f, o[2]]); apart = Math.max(apart, Math.abs(o[5])); Q.say(dotNote, "Largest difference between the quadrature at the field strengths shown as dots and the exact value: " + sci(apart) + "."); }
    if (i % 4 === 0 || i === 20) redraw();
    yield;
  }
}

/* ---------------------------------------------------------------- magnetic field and current */
function bfield() {
  const host = Q.clear($("w-bfield"));
  const controls = Q.el("div", { class: "toy-controls" });
  host.appendChild(controls);
  const pair = Q.el("div", { class: "toy-pair" });
  host.appendChild(pair);
  const tableHost = Q.el("div");
  const axial = new Q.Slot(SLOT.axial).load("pair-axial-b"), cross = new Q.Slot(SLOT.cross).load("pair-cross-b");
  const am = new Q.Map(pair, { ext: [-2.2, 2.2, -2.2, 2.2], caption: "Field along the axis: current j in the midplane", probe: Q.probeText(axial) });
  const cm = new Q.Map(pair, { ext: [-2.6, 2.6, -2.2, 2.2], caption: "Field across the axis: j in a plane through the axis", probe: Q.probeText(cross) });
  host.appendChild(tableHost);
  const draw = b => {
    axial.load("pair-axial-b"); axial.set("b_z", b); axial.build(); Q.ex.w_plane(axial.k, 2, 0);
    cross.load("pair-cross-b"); cross.set("b_x", b); cross.build(); Q.ex.w_plane(cross.k, 0, 90);
    const a = { kind: "seq", grid: axial.grid(0, am.ext, 120, 120), contours: Q.contourLevels, streams: b ? axial.streams(1, am.ext, 0.22) : [], streamName: "streamlines of j", streamColor: Q.theme().aqua, xlabel: "x (bohr)", ylabel: "y (bohr)" };
    am.show(a);
    const c = cross.findCps(false), sf = cross.surfaces(8, 0);
    cm.show({ kind: "seq", grid: cross.grid(0, cm.ext, 130, 110), contours: Q.contourLevels, streams: b ? cross.streams(1, cm.ext, 0.22) : [], streamName: "streamlines of j", streamColor: Q.theme().aqua, cuts: sf.cuts, cps: c.list, nuclei: [cross.frame().A, cross.frame().B], xlabel: "z (bohr)", ylabel: "y (bohr)" });
    const o1 = axial.call("w_current_stats"), o2 = cross.call("w_current_stats");
    Q.clear(tableHost);
    Q.table(tableHost, "The current at field " + num(b, 3) + " (the toy is not an eigenstate of any Hamiltonian, so its current need not be solenoidal)", ["Check", "Value"], [["field along the axis: largest part of j away from or along the axis / largest |j|, 64 points", sci(o1[1])], ["field along the axis: max |div j| / max |∂j|", sci(o1[0])], ["field across the axis: max |div j| / max |∂j|", sci(o2[0])], ["field across the axis, midplane: largest |n·∇J₀| / |∇J₀|", sci(o2[2])], ["field across the axis, midplane: largest |j| across the plane", sci(o2[3])], ["field across the axis, midplane: largest |j| within the plane", sci(o2[4])]], [1]);
  };
  Q.slider(controls, "Magnetic field b", 0, 0.8, 0.02, 0.3, () => {}, v => num(v, 3), v => draw(v));
  draw(0.3);
}

/* ---------------------------------------------------------------- the moving density */
function moving() {
  const host = Q.clear($("w-moving"));
  const controls = Q.el("div", { class: "toy-controls" });
  host.appendChild(controls);
  const s = new Q.Slot(SLOT.moving).load("pair-moving"); s.build();
  Q.status(controls, "Gaussian pair on the axis n = " + vector(s, "d0.ux", "d0.uy", "d0.uz") + " about the origin, moved with amplitude h = " + Q.plain(s.get("d0.amp")) + " bohr.");
  const m = new Q.Map(host, { ext: MERIDIAN, caption: "J₀(r, t), its critical points, the instantaneous dividing surface and the static surface carried by the motion", probe: Q.probeText(s) });
  const stats = Q.el("div", { class: "prose-sec" });
  host.appendChild(stats);
  const state = { t: 0.4, playing: false, carried: true, found: false };
  const frame = full => {
    s.build(); Q.ex.w_time(s.k, state.t);
    let c;
    if (!state.found || full) { c = s.findCps(state.found); state.found = true; } else c = s.trackCps();
    const sf = s.surfaces(8, state.carried ? 2 : 0), nu = s.nuclei();
    const spec = { kind: "seq", grid: s.grid(0, MERIDIAN, full ? 150 : 110, full ? 120 : 88), contours: Q.contourLevels, cuts: sf.cuts, bonds: sf.bonds, carried: sf.carried, cps: c.list, nuclei: nu };
    m.show(spec);
    if (full) {
      const o = s.call("w_moving_stats", state.t);
      Q.clear(stats);
      Q.table(stats, "At t = " + num(state.t, 4) + " (a dash: zero over zero at this time)", ["Check", "Value"], [["static current: max |div j| / max |∂j|", sci(o[0])], ["continuity: max |∂J₀/∂t + div j| / max |∂J₀/∂t| at 64 points", sci(o[1])], ["integral of J₀ minus 1 (quadrature)", sci(o[2])], ["carried surface: largest |n·∇J₀| / |∇J₀| of J₀(t) on it, 0.3 to 2 bohr from the axis", sf.carried.length ? num(sf.carried[0].residual, 3) : "—"], ["carried surface crosses the axis at u; nearest bond point of J₀(t) at u (bohr)", sf.carried.length ? num(sf.carried[0].cross, 6) + "; " + num(sf.carried[0].bond, 6) : "—"], ["critical points", c.count.join(", ") + " (n, b, r, c), n − b + r − c = " + c.ph]], [1]);
    }
  };
  const time = Q.slider(controls, "Time t (one period is 2π)", 0, 6.2831853, 0.02, 0.4, v => { state.t = v; state.playing = false; play.textContent = "Play"; frame(false); }, v => Q.fixed(v, 2), v => { state.t = v; frame(true); });
  const row = Q.el("div", { class: "toy-buttons" });
  controls.appendChild(row);
  let last = 0;
  const tick = now => {
    if (!state.playing) return;
    if (now - last > 60) { state.t = (state.t + 0.1) % 6.2831853; time.set(state.t.toFixed(2)); frame(false); last = performance.now(); }
    requestAnimationFrame(tick);
  };
  const play = Q.button(row, "Play", () => {
    state.playing = !state.playing; play.textContent = state.playing ? "Pause" : "Play";
    if (state.playing) requestAnimationFrame(tick); else frame(true);
  });
  Q.check(controls, "Show the static surface carried by the motion", true, v => { state.carried = v; frame(!state.playing); });
  frame(true);
  const three = Q.el("div");
  host.appendChild(three);
  Q.job(() => {
    const p = new Q.Slot(SLOT.scratch).load("pair-moving"); p.build();
    let still = 0, continuity = 0, charge = 0;
    for (const t of [0.4, 1.3, 2.9]) {
      const o = p.call("w_moving_stats", t);
      still = o[0]; continuity = Math.max(continuity, o[1]); charge = Math.max(charge, Math.abs(o[2]));
    }
    Q.table(three, "The same checks at t = 0.4, 1.3 and 2.9", ["Check", "Value"], [["static current: max |div j| / max |∂j|", sci(still)], ["continuity at the three times: max |∂J₀/∂t + div j| / max |∂J₀/∂t| at 64 points", sci(continuity)], ["integral of J₀ minus 1 at the three times (quadrature)", sci(charge)]], [1]);
  }, "moving checks");
  const snaps = Q.el("div", { class: "toy-quad" });
  host.appendChild(snaps);
  [0, 1, 2, 3].forEach(i => {
    Q.job(() => {
      const p = new Q.Slot(SLOT.scratch).load("pair-moving"); p.build();
      const t = i * 1.0471975511965976;
      Q.ex.w_time(p.k, t);
      const mm = new Q.Map(snaps, { ext: MERIDIAN, caption: "t = " + ["0", "π/3", "2π/3", "π"][i] });
      const spec = baseSpec(p, MERIDIAN, 100, 80), c = p.findCps(false);
      spec.cps = c.list; spec.cuts = p.surfaces(8, 0).cuts;
      mm.show(spec);
    }, "snapshot");
  });
}

/* ---------------------------------------------------------------- what the checks show */
function summary() {
  const host = Q.clear($("w-summary"));
  const list = Q.el("ul");
  host.appendChild(list);
  const items = [Q.el("li"), Q.el("li"), Q.el("li")];
  items.forEach(i => list.appendChild(i));
  const wait = "computed in the sections above when they come into view";
  const draw = () => {
    const b = k => found["basins" + k], m = n => found["methods" + n];
    Q.say(items[0], "Both test states: maxima, bond, ring and cage points " + (found.cps0 ? found.cps0 + " (Gaussian) and " + found.cps1 + " (Slater)" : wait) + "; their interatomic surfaces are known in closed form; basins by steepest ascent agree with them at " + (b(0) && b(1) ? b(0).agree + " of " + b(0).far + " and " + b(1).agree + " of " + b(1).far + " grid points beyond the margin" : "the points beyond the margin, " + wait) + " (Critical points, Basins).");
    Q.say(items[1], "A change of the atomic properties many orders of magnitude smaller than the properties: integrating the change of the density and moving the surface to second order gives it to " + (m("Gaussian") && m("Slater") ? sci(Math.max(m("Gaussian").best, m("Slater").best)) + " of its size at worst" : "an accuracy " + wait) + ". Subtracting two complete integrations is limited by rounding" + (m("Gaussian") ? ": at worst " + sci(Math.max(m("Gaussian").full, m("Slater") ? m("Slater").full : 0)) + " of the change, while the difference of two quadrature orders can read as low as " + sci(Math.min(m("Gaussian").estimate, m("Slater") ? m("Slater").estimate : Infinity)) : "") + " (A tiny change).");
    Q.say(items[2], "Taylor arithmetic gives the derivatives of J₀ up to sixth order: against the closed form of the Gaussian pair, largest relative difference " + (found.jets0 !== undefined ? sci(found.jets0) : wait) + "; against central differences, whose own error is larger, " + (found.jets1 !== undefined && found.jets2 !== undefined ? sci(Math.max(found.jets1, found.jets2)) : wait) + " (Derivatives).");
  };
  listeners.push(draw);
  draw();
}

/* ---------------------------------------------------------------- the point nucleus at finite c */
function cusp() {
  const host = Q.clear($("w-cusp"));
  const n = Q.ex.w_cusp_jump(), o = Q.out(n);
  Q.table(host, "The Slater test pair's weights and exponent, on the z axis about the origin, at the toy's speed of light: J\u2080 at 10\u207b\u00b9\u00b2 bohr from nucleus A", ["Approached", "J\u2080 relative to that from between the nuclei, minus 1"], [["from beyond A", sci(o[0], 6)], ["from the side", sci(o[1], 6)]], [1]);
}

/* ---------------------------------------------------------------- quantum nuclei */
function quantum() {
  const host = Q.clear($("w-quantum"));
  const controls = Q.el("div", { class: "toy-controls" });
  host.appendChild(controls);
  const s = new Q.Slot(SLOT.quantum).load("pair-gauss"); s.build();
  const o0 = Q.out(Q.ex.w_tiny_numbers());
  const state = { masses: "h2", ka: 0.1, ke: 0.1, la: 3.26, lb: 3.26, field: 4 };
  const masses = () => state.masses === "h2" ? [o0[5], o0[5]] : state.masses === "hd" ? [o0[5], o0[7]] : state.masses === "inf" ? [0, 0] : [Math.pow(10, state.la), Math.pow(10, state.lb)];
  const pair = Q.el("div", { class: "toy-pair" });
  host.appendChild(pair);
  const ext = [-2.6, 2.6, -2.1, 2.1];
  const m = new Q.Map(pair, { ext, caption: "A field of the quantum-nuclei setting, log₁₀" });
  const plot = new Q.Plot(pair, { caption: "Along the axis, from each field's own origin", logy: true, xlabel: "u (bohr)", ylabel: "density", aspect: 0.8, floor: 1e-6 });
  const note = Q.status(host, "");
  const names = ["clamped J₀ at R₀", "electron about the nuclear midpoint", "electron about the centre of mass", "nucleus A about the centre of mass", "nucleus B about the centre of mass", "mass-weighted Γ (MC) about the centre of mass"];
  const draw = () => {
    const mm = masses();
    const o = s.call("w_quantum_build", mm[0], mm[1], state.ka, state.ke);
    const refused = [0, 1, 2, 3, 4].filter(f => o[f] !== 0).map(f => names[f + 1]);
    const n = Q.ex.w_quantum_grid(s.k, state.field, ext[0], ext[1], ext[2], ext[3], 130, 105), g = Q.out(n);
    const grid = { v: g.subarray(0, n - 2), nu: 130, nv: 105, lo: g[n - 2], hi: g[n - 1], ext };
    m.show({ kind: "seq", grid, contours: Q.contourLevels, scaleName: "log₁₀ " + names[state.field + 1] });
    const k = Q.ex.w_quantum_profile(s.k, -3, 3, 241), p = Q.out(k);
    const x = [], y = [[], [], [], []];
    for (let i = 0; i < 241; i++) { x.push(p[7 * i]); [1, 2, 3, 6].forEach((c, j) => y[j].push(p[7 * i + c])); }
    plot.show([[0, "clamped", "violet"], [1, "midpoint", "blue"], [2, "centre of mass", "aqua"], [3, "Γ_MC", "orange"]].map(([j, name, color]) => ({ name, x, y: y[j], color })));
    Q.say(note, "For the Gaussian test pair. Masses (electron masses) " + (mm[0] ? num(mm[0], 7) : "infinite") + " and " + (mm[1] ? num(mm[1], 7) : "infinite") + "; widths of R along and across the axis " + num(o[5], 4) + " and " + num(o[6], 4) + " bohr; normalisation Z " + num(o[7], 10) + (refused.length ? ". Refused by the toy (a point): " + refused.join(", ") + "." : "."));
  };
  Q.select(controls, "Nuclear masses", [["h2", "two protons"], ["hd", "proton and deuteron"], ["inf", "both infinitely heavy"], ["own", "the sliders below"]], state.masses, v => { state.masses = v; draw(); });
  Q.slider(controls, "Mass of A, log₁₀ electron masses", 0, 6, 0.02, state.la, v => { state.la = v; if (state.masses === "own") draw(); }, v => Q.fixed(v, 2));
  Q.slider(controls, "Mass of B, log₁₀ electron masses", 0, 6, 0.02, state.lb, v => { state.lb = v; if (state.masses === "own") draw(); }, v => Q.fixed(v, 2));
  Q.slider(controls, "Force constant along the axis (hartree per bohr²)", 0.01, 2, 0.01, state.ka, v => { state.ka = v; draw(); }, v => Q.fixed(v, 2));
  Q.slider(controls, "Force constant across the axis", 0.01, 2, 0.01, state.ke, v => { state.ke = v; draw(); }, v => Q.fixed(v, 2));
  Q.select(controls, "Mapped field", names.map((n, i) => [String(i - 1), n]), String(state.field), v => { state.field = Number(v); draw(); });
  draw();
}

/* ---------------------------------------------------------------- start */
Q.ready.then(() => {
  document.documentElement.classList.add("toy-running");
  constants();
  [["w-states", states], ["w-cps", cps], ["w-surface", surfaces], ["w-basins", basins], ["w-basins3d", basins3d],
   ["w-populations", populations], ["w-tiny-numbers", tinyNumbers], ["w-tiny-exact", tinyExact], ["w-tiny-methods", tinyMethods],
   ["w-tiny-map", tinyMap], ["w-tiny-coupling", tinyCoupling], ["w-jets", derivatives], ["w-field", field], ["w-bfield", bfield],
   ["w-moving", moving], ["w-quantum", quantum], ["w-summary", summary], ["w-cusp", cusp]].forEach(([id, fn]) => Q.whenSeen($(id), fn, id));
}).catch(e => {
  Q.errors.push("the module did not load: " + e.message);
  document.querySelectorAll(".toy-app").forEach(h => { h.textContent = "The WebAssembly module did not load: " + e.message; });
});
})();
