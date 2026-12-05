/* toy-explorer.js: controls and canvases of the toy-model explorer. Uses toy.js and presets.js. MIT licence. */
(function () {
"use strict";
const Toy = window.ToyModel, DATA = window.TOY_PRESETS, app = document.getElementById("toy-app");
if (!Toy || !DATA || !app) return;

const css = (name, fallback) => getComputedStyle(document.documentElement).getPropertyValue(name).trim() || fallback;
const TYPE = { "-3": ["(3,−3)", "#6a3fb0", "circle"], "-1": ["(3,−1)", "#1a8f4c", "square"],
               "1": ["(3,+1)", "#d08a2e", "diamond"], "3": ["(3,+3)", "#c2352b", "triangle"] };
const ST = { "-4": "#6a3fb0", "-2": "#2459a6", "0": "#1a8f4c", "2": "#d08a2e", "4": "#c2352b" };
const BASIN = ["#cdbdf0", "#bfd7f5", "#c3e8cf", "#f6ddb4", "#f4c4bf", "#c5e9ea", "#e5e3b5", "#f0cbe3"];
const minus = s => String(s).replace(/-/g, "−");
const fmt = (v, d) => Math.abs(v) < 1e-9 ? (0).toFixed(d === undefined ? 3 : d) : minus(Math.abs(v) >= 1e4 || (v !== 0 && Math.abs(v) < 1e-3) ? v.toExponential(2) : v.toFixed(d === undefined ? 3 : d));
const sigText = s => s > 0 ? "+" + s : minus(s);

/* [preset, time as a fraction of the window, plane, offset, what it shows, controls] */
const SHOW = [
  ["(4,−4)", "umbilic", 0, "z", 0, "At t = 0 the three maxima are maxima in time as well."],
  ["(4,−2)", "h2plus-smooth", 0.25, "y", 0, "A quarter period on, the midpoint of the H₂⁺ swing is a spacetime point."],
  ["(4, 0)", "umbilic", 0, "z", 0, "At t = 0 the central ring point is a maximum in time."],
  ["(4,+2)", "cage-minimum", 0, "z", 0, "At t = 0 the central cage point is a maximum in time."],
  ["(4,+4)", "cage-minimum", 0.5, "z", 0, "Half a period on, the central cage point is a minimum in time as well."],
  ["Isolated Zero", "node-event", 0, "y", 0, "At t = 0 the density vanishes at two points on the axis: (4,+4) zeros."],
  ["Birth and Death", "h2plus-smooth", 0.024, "y", 0, "Just before a pair of a maximum and a bond point dies near the lower proton."],
  ["Non-nuclear Maximum", "nna-birth", 0.167, "y", 0, "Two maxima beyond the centres exist for part of the period."],
  ["Bond Path Switch", "path-switch", 0.25, "z", 0, "The third centre swings, and its bond path changes partner."],
  ["Umbilic", "umbilic", 0.28575, "z", 0, "Both in-plane curvatures of the central point vanish together."],
  ["Swallowtail", "swallowtail", 0.98, "y", 0, "Just after the swallowtail time: a maximum and a bond point have separated on the side of the upper centres."],
  ["Cage", "h4-cage", 0.25, "z", 0, "Four maxima, six bond points, four rings and a cage."],
  ["Rotation", "hyd-rotating", 0.2, "z", 0, "A control: the density only turns, and no spacetime point has rank 4."]
];

const SLIDERS = [
  ["sep", "Centre Separation Factor", 0.4, 2.5, 0.01, 1],
  ["zr", "Charge Factor Of Centre 1", 0.5, 2, 0.01, 1],
  ["ex", "Inverse Length Factor Of All Functions", 0.6, 1.6, 0.01, 1],
  ["amp", "Amplitude Factor Of The Second Energy", 0, 2.5, 0.01, 1],
  ["ph", "Phase Of The Second Energy (radians)", -3.15, 3.15, 0.01, 0],
  ["b", "Finite-Nucleus Length Added", 0, 0.6, 0.01, 0],
  ["m", "Particle Mass m (log10)", -1, 2.4, 0.01, 0],
  ["q", "Particle Charge |q|", 0.5, 3, 0.01, 1],
  ["Z", "Charge Factor Of All Centres", 0.5, 6, 0.01, 1],
  ["M", "Nuclear Mass M (log10, top end clamped)", 0, 6, 0.01, 6]
];

const state = { preset: "h2plus-smooth", frac: 0.18, plane: "y", offset: 0, axis: "z", reduced: false, probe: [0.4, 0.3] };
SLIDERS.forEach(s => { state[s[0]] = s[5]; });

function el(tag, attrs, children) {
  const e = document.createElement(tag);
  for (const k in attrs || {}) { if (k === "text") e.textContent = attrs[k]; else e.setAttribute(k, attrs[k]); }
  (children || []).forEach(c => e.appendChild(c));
  return e;
}

const preset = () => DATA.presets.find(p => p.name === state.preset);

/* the model of the preset with the controls applied; with reduced lengths the centres move with the length 1/(mu |q| Z),
 * so that mass, charge and Z only set the units */
function model() {
  const md = JSON.parse(JSON.stringify(preset().model));
  const base = preset().model, aBase = Toy.lengthOf(base, 0);
  md.m = base.m * Math.pow(10, state.m);
  md.q = base.q * state.q;
  md.center.forEach((c, i) => {
    c.Z *= state.Z * (i === 1 ? state.zr : 1);
    if (state.M < 5.999) c.M = Math.pow(10, state.M);
    c.smooth += state.b;
  });
  /* centre 0 sets the unit of length */
  const f = state.reduced ? Toy.lengthOf(md, 0) / aBase : 1;
  const en = state.reduced ? Math.pow(aBase / Toy.lengthOf(md, 0), 2) * base.m / md.m : 1;
  md.center.forEach(c => {
    c.R0 = c.R0.map(v => v * state.sep * f); c.amp = c.amp.map(v => v * state.sep * f); c.smooth *= f; c.omega *= en;
  });
  md.orbital.forEach(o => { o[3] *= state.ex; });
  md.mode.forEach((k, n) => {
    const second = n > 0 && k.E !== md.mode[0].E;
    if (second) {
      const cs = Math.cos(state.ph), sn = Math.sin(state.ph);
      k.c = k.c.map(([i, re, im]) => [i, state.amp * (re * cs - im * sn), state.amp * (re * sn + im * cs)]);
    }
    k.E *= en;
  });
  return { md, span: (preset().t1 - preset().t0) / en };
}

app.textContent = "";
const controls = el("div", { class: "toy-controls" });
const showRow = el("div", { class: "toy-buttons", role: "group", "aria-label": "Show me one type" });
const note = el("p", { class: "toy-note", "aria-live": "polite" });
SHOW.forEach(s => {
  const b = el("button", { type: "button", text: s[0] });
  b.addEventListener("click", () => {
    SLIDERS.forEach(x => { state[x[0]] = x[5]; });
    state.preset = s[1]; state.frac = s[2]; state.plane = s[3]; state.offset = s[4]; note.textContent = s[5]; sync(); schedule(true);
  });
  showRow.appendChild(b);
});
const select = el("select", { id: "toy-preset" });
DATA.presets.forEach(p => select.appendChild(el("option", { value: p.name, text: p.name })));
select.addEventListener("change", () => { state.preset = select.value; SLIDERS.forEach(x => { state[x[0]] = x[5]; }); note.textContent = preset().about; sync(); schedule(true); });
controls.appendChild(el("label", { for: "toy-preset", text: "Preset" }));
controls.appendChild(select);
const inputs = {};
function slider(key, label, min, max, step, host) {
  const out = el("output", {}), input = el("input", { type: "range", id: "toy-" + key, min, max, step });
  input.addEventListener("input", () => {
    state[key] = Number(input.value); out.textContent = fmt(state[key], key === "frac" ? 4 : 2);
    schedule(key !== "frac" && key !== "offset");
  });
  host.appendChild(el("div", { class: "toy-slider" }, [el("label", { for: "toy-" + key, text: label }), input, out]));
  inputs[key] = [input, out, key];
}
const main = el("div", {}), more = el("details", {}, [el("summary", { text: "Model Parameters" })]);
slider("frac", "Time (fraction of the window)", 0, 1, 0.0005, main);
SLIDERS.forEach(s => slider(s[0], s[1], s[2], s[3], s[4], more));
const reduced = el("input", { type: "checkbox", id: "toy-reduced" });
reduced.addEventListener("change", () => { state.reduced = reduced.checked; schedule(true); });
more.appendChild(el("div", { class: "toy-check" }, [reduced, el("label", { for: "toy-reduced", text: "Hold positions fixed in units of the length 1/(μ|q|Z), which shows the scaling collapse" })]));
const reset = el("button", { type: "button", text: "Reset Parameters" });
reset.addEventListener("click", () => { SLIDERS.forEach(x => { state[x[0]] = x[5]; }); sync(); schedule(true); });
more.appendChild(reset);
function radio(key, label, options) {
  const sel = el("select", { id: "toy-" + key });
  options.forEach(o => sel.appendChild(el("option", { value: o[0], text: o[1] })));
  sel.addEventListener("change", () => { state[key] = sel.value; schedule(key === "axis"); });
  inputs[key] = [sel, null, key];
  return el("span", { class: "toy-select" }, [el("label", { for: "toy-" + key, text: label }), sel]);
}
const planeRow = el("div", { class: "toy-row" }, [
  radio("plane", "Slice Plane", [["z", "x y"], ["y", "x z"], ["x", "y z"]]),
  radio("axis", "Space-Time View Coordinate", [["z", "z"], ["x", "x"], ["y", "y"]])]);
slider("offset", "Plane Offset", -2, 2, 0.01, main);
controls.appendChild(main); controls.appendChild(planeRow); controls.appendChild(more);

const slice = el("canvas", { width: 520, height: 520, tabindex: 0, role: "img", "aria-label": "Spatial slice with basins, critical points and bond paths. Arrow keys move the probe." });
const zt = el("canvas", { width: 520, height: 520, tabindex: 0, role: "img", "aria-label": "Critical points against time. Left and right arrow keys change the time." });
const probeText = el("p", { class: "toy-note", "aria-live": "polite" }), summary = el("p", { class: "toy-note", "aria-live": "polite" });
const table = el("div", { class: "tablewrap" }), stTable = el("div", { class: "tablewrap" });
app.appendChild(showRow); app.appendChild(note); app.appendChild(controls);
app.appendChild(el("div", { class: "toy-views" }, [
  el("figure", {}, [el("figcaption", { text: "Slice: basins of steepest ascent (colours), critical points, bond paths" }), slice, probeText]),
  el("figure", {}, [el("figcaption", { text: "Space-time: critical points against time; rings mark spacetime points" }), zt, el("p", { class: "toy-note", text: "Click or drag here to set the time." })])]));
app.appendChild(summary); app.appendChild(table); app.appendChild(stTable);

function sync() {
  select.value = state.preset; reduced.checked = state.reduced;
  for (const k in inputs) { const [i, o, key] = inputs[k]; i.value = state[key]; if (o) o.textContent = fmt(state[key], key === "frac" ? 4 : 2); }
}

let view = null, timer = 0, ztTimer = 0, ztData = null, generation = 0;
const planeAxes = () => state.plane === "z" ? [0, 1, 2] : (state.plane === "y" ? [0, 2, 1] : [1, 2, 0]);

function compute() {
  const { md, span } = model(), s = Toy.searchDefault(md);
  s.t0 = preset().t0; s.t1 = s.t0 + span;
  const t = s.t0 + state.frac * span, cps = Toy.findCPs(md, s, t, { nGrid: 6 });
  const half = Math.max(...[0, 1, 2].map(k => Math.max(Math.abs(s.lo[k]), Math.abs(s.hi[k])))) * 0.72;
  view = { md, s, t, cps, half, regular: cps.filter(c => !(c.flags & Toy.DEGEN)) };
  view.paths = Toy.bondPaths(md, t, view.regular);
}

function point(a, b) {
  const [i, j, k] = planeAxes(), x = [0, 0, 0];
  x[i] = a; x[j] = b; x[k] = state.offset * view.half / 2;
  return x;
}
const toPx = (x, w) => { const [i, j] = planeAxes(); return [(x[i] / view.half + 1) * w / 2, (1 - x[j] / view.half) * w / 2]; };

function marker(g, x, y, shape, color, r) {
  g.beginPath();
  if (shape === "circle") g.arc(x, y, r, 0, 2 * Math.PI);
  else if (shape === "square") g.rect(x - r, y - r, 2 * r, 2 * r);
  else if (shape === "diamond") { g.moveTo(x, y - 1.3 * r); g.lineTo(x + 1.3 * r, y); g.lineTo(x, y + 1.3 * r); g.lineTo(x - 1.3 * r, y); g.closePath(); }
  else { g.moveTo(x, y - 1.3 * r); g.lineTo(x + 1.2 * r, y + r); g.lineTo(x - 1.2 * r, y + r); g.closePath(); }
  g.fillStyle = color; g.fill(); g.lineWidth = 1.5; g.strokeStyle = "#ffffff"; g.stroke();
}

function drawSlice(cells) {
  const g = slice.getContext("2d"), w = slice.width, d = w / cells;
  g.fillStyle = "#ffffff"; g.fillRect(0, 0, w, w);
  const rho = new Float64Array(cells * cells);
  for (let b = 0; b < cells; ++b) for (let a = 0; a < cells; ++a) {
    const x = point(view.half * (2 * (a + 0.5) / cells - 1), view.half * (1 - 2 * (b + 0.5) / cells));
    rho[b * cells + a] = Toy.evaluate(view.md, x, view.t, false).rho;
    const k = Toy.ascend(view.md, view.t, x, view.regular);
    g.fillStyle = k < 0 ? "#e9ecef" : BASIN[view.regular.slice(0, k).filter(c => c.sig === -3).length % BASIN.length];
    g.fillRect(a * d, b * d, d + 0.6, d + 0.6);
  }
  /* contours at half decades, marked where neighbouring cells fall in different bands */
  const band = v => Math.floor(2 * Math.log10(Math.max(v, 1e-30)));
  g.fillStyle = "rgba(24,32,42,0.35)";
  for (let b = 0; b + 1 < cells; ++b) for (let a = 0; a + 1 < cells; ++a) {
    const v = band(rho[b * cells + a]);
    if (v > -12 && (band(rho[b * cells + a + 1]) !== v || band(rho[(b + 1) * cells + a]) !== v)) g.fillRect((a + 0.75) * d, (b + 0.75) * d, d / 2, d / 2);
  }
  g.strokeStyle = "#18202a"; g.lineWidth = 2;
  view.paths.forEach(p => { g.beginPath(); p.forEach((x, n) => { const q = toPx(x, w); if (n) g.lineTo(q[0], q[1]); else g.moveTo(q[0], q[1]); }); g.stroke(); });
  view.md.center.forEach(c => { const q = toPx(Toy.motion(c, view.t).R, w); g.beginPath(); g.arc(q[0], q[1], 9, 0, 2 * Math.PI); g.strokeStyle = "#18202a"; g.lineWidth = 1.5; g.stroke(); });
  const k = planeAxes()[2], level = state.offset * view.half / 2;
  view.regular.forEach(c => {
    const q = toPx(c.x, w), near = Math.abs(c.x[k] - level) < 0.1 * view.half;
    g.globalAlpha = near ? 1 : 0.35; marker(g, q[0], q[1], TYPE[c.sig][2], TYPE[c.sig][1], 5.5); g.globalAlpha = 1;
  });
  const q = toPx(point(state.probe[0] * view.half, state.probe[1] * view.half), w);
  g.strokeStyle = "#000000"; g.lineWidth = 1.5; g.beginPath(); g.moveTo(q[0] - 8, q[1]); g.lineTo(q[0] + 8, q[1]); g.moveTo(q[0], q[1] - 8); g.lineTo(q[0], q[1] + 8); g.stroke();
}

function probe() {
  if (!view) return;
  const x = point(state.probe[0] * view.half, state.probe[1] * view.half), j = Toy.evaluate(view.md, x, view.t, true);
  const path = [x.slice()], k = Toy.ascend(view.md, view.t, x, view.regular, path);
  probeText.textContent = "Probe (" + x.map(v => fmt(v, 2)).join(", ") + "): ρ " + fmt(j.rho) + ", |∇ρ| " + fmt(Math.hypot(...j.g)) +
    ", ∂ρ/∂t " + fmt(j.rt) + "; ascends to " + (k < 0 ? "no listed maximum" : "the maximum at (" + view.regular[k].x.map(v => fmt(v, 2)).join(", ") + ")") + ".";
}

function tables() {
  const ph = Toy.poincareHopf(view.cps), c = ph.counts, deg = view.cps.length - view.regular.length;
  summary.textContent = "t = " + fmt(view.t, 4) + ": n " + c[0] + ", b " + c[1] + ", r " + c[2] + ", c " + c[3] + "; n − b + r − c = " + minus(ph.sum) +
    (deg ? "; samples of degenerate sets: " + deg : "") + ". Found by a sampled search, which can miss points.";
  const rows = view.regular.slice(0, 40).map(p => "<tr><td>" + TYPE[p.sig][0] + (p.flags & Toy.CUSP ? " cusp" : "") + (p.flags & Toy.NODE ? " zero" : "") +
    "</td><td class=\"num\">" + p.x.map(v => fmt(v, 3)).join(", ") + "</td><td class=\"num\">" + fmt(p.rho, 4) + "</td></tr>").join("");
  table.innerHTML = "<table><caption>Spatial critical points at this time</caption><thead><tr><th>Type</th><th class=\"num\">Position</th><th class=\"num\">Density</th></tr></thead><tbody>" + rows + "</tbody></table>";
}

function drawZT() {
  const g = zt.getContext("2d"), w = zt.width, ax = { x: 0, y: 1, z: 2 }[state.axis], half = view.half, s = view.s;
  const X = t => 40 + (w - 50) * (t - s.t0) / (s.t1 - s.t0), Y = v => (w - 30) / 2 * (1 - v / half) + 5;
  g.fillStyle = "#ffffff"; g.fillRect(0, 0, w, w);
  g.strokeStyle = "#c6ced6"; g.lineWidth = 1; g.strokeRect(40, 5, w - 50, w - 30);
  g.fillStyle = "#18202a"; g.font = "13px sans-serif";
  g.fillText(state.axis, 8, 18); g.fillText(fmt(half, 1), 4, 34); g.fillText(fmt(-half, 1), 4, w - 28); g.fillText("time", w / 2, w - 8);
  g.fillText(fmt(s.t0, 1), 40, w - 8); g.fillText(fmt(s.t1, 1), w - 50, w - 8);
  if (ztData) {
    ztData.slices.forEach(([t, list]) => list.forEach(c => { if (c.flags & Toy.DEGEN) return; g.fillStyle = TYPE[c.sig][1]; g.fillRect(X(t) - 1.7, Y(c.x[ax]) - 1.7, 3.4, 3.4); }));
    ztData.st.forEach(c => { if (c.flags & Toy.DEGEN) return; g.beginPath(); g.arc(X(c.t), Y(c.x[ax]), 7, 0, 2 * Math.PI); g.strokeStyle = ST[c.sig]; g.lineWidth = 2.5; g.stroke(); });
  }
  g.strokeStyle = "#18202a"; g.lineWidth = 1; g.beginPath(); g.moveTo(X(view.t), 5); g.lineTo(X(view.t), w - 25); g.stroke();
}

function stRows() {
  const list = ztData.st.filter(c => !(c.flags & Toy.DEGEN)).sort((a, b) => a.t - b.t), deg = ztData.st.length - list.length;
  const rows = list.slice(0, 40).map(c => "<tr><td>(4," + (c.sig === 0 ? " 0" : sigText(c.sig)) + ")" + (c.flags & Toy.NODE ? " zero" : "") + "</td><td class=\"num\">" + fmt(c.t, 4) +
    "</td><td class=\"num\">" + c.x.map(v => fmt(v, 3)).join(", ") + "</td><td class=\"num\">" + fmt(c.rho, 4) + "</td></tr>").join("");
  stTable.innerHTML = "<table><caption>Spacetime critical points of rank 4 found in the window: " + list.length + (deg ? "; samples of lower rank: " + deg : "") +
    "</caption><thead><tr><th>Type</th><th class=\"num\">Time</th><th class=\"num\">Position</th><th class=\"num\">Density</th></tr></thead><tbody>" + rows + "</tbody></table>";
}

/* the space-time view is computed one time sample at a time, so that the page stays responsive */
function startZT() {
  const gen = ++generation, N = 72, data = { slices: [], st: [] };
  const { md, span } = model(), s = Toy.searchDefault(md);
  s.t0 = preset().t0; s.t1 = s.t0 + span;
  ztData = data; stTable.textContent = "Searching space-time.";
  let k = 0;
  function step() {
    if (gen !== generation) return;
    const t = s.t0 + span * k / N, cps = Toy.findCPs(md, s, t, { nGrid: 4, quick: true });
    data.slices.push([t, cps]);
    Toy.spacetimeFrom(md, s, cps, t, data.st);
    if (k % 6 === 0) drawZT();
    if (++k < N) ztTimer = setTimeout(step, 0); else { drawZT(); stRows(); }
  }
  step();
}

function schedule(rebuild) {
  clearTimeout(timer);
  if (rebuild) { ++generation; clearTimeout(ztTimer); ztData = null; }
  timer = setTimeout(() => {
    compute(); drawSlice(48); drawZT(); tables(); probe();
    timer = setTimeout(() => { drawSlice(104); if (!ztData) startZT(); }, 220);
  }, 30);
}

function pointer(canvas, act) {
  let down = false;
  const at = ev => { const r = canvas.getBoundingClientRect(); act((ev.clientX - r.left) / r.width, (ev.clientY - r.top) / r.height); };
  canvas.addEventListener("pointerdown", ev => { down = true; canvas.setPointerCapture(ev.pointerId); canvas.focus(); at(ev); });
  canvas.addEventListener("pointermove", ev => { if (down) at(ev); });
  canvas.addEventListener("pointerup", () => { down = false; });
  canvas.addEventListener("pointercancel", () => { down = false; });
}
let redraw = 0;
function moveProbe(a, b) {
  state.probe = [Math.max(-1, Math.min(1, a)), Math.max(-1, Math.min(1, b))];
  probe(); clearTimeout(redraw); redraw = setTimeout(() => drawSlice(104), 120);
}
function setTime(f) {
  state.frac = Math.max(0, Math.min(1, f)); sync(); compute(); drawSlice(40); drawZT(); tables(); probe();
  clearTimeout(redraw); redraw = setTimeout(() => drawSlice(104), 200);
}
pointer(slice, (u, v) => moveProbe(2 * u - 1, 1 - 2 * v));
pointer(zt, u => setTime((u * zt.width - 40) / (zt.width - 50)));
slice.addEventListener("keydown", ev => {
  const d = { ArrowLeft: [-1, 0], ArrowRight: [1, 0], ArrowUp: [0, 1], ArrowDown: [0, -1] }[ev.key];
  if (!d) return;
  ev.preventDefault(); const h = ev.shiftKey ? 0.1 : 0.02; moveProbe(state.probe[0] + h * d[0], state.probe[1] + h * d[1]);
});
zt.addEventListener("keydown", ev => {
  const d = { ArrowLeft: -1, ArrowRight: 1 }[ev.key];
  if (!d) return;
  ev.preventDefault(); setTime(state.frac + d * (ev.shiftKey ? 0.05 : 0.002));
});

note.textContent = preset().about;
sync(); schedule(true);
})();
