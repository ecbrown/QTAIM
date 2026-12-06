/* page-core.js: loads the WebAssembly module of the toy and draws what it computes. All numbers shown come from the
 * module (the toy of this page, written in C); this script moves settings in, schedules the work and draws. MIT. */
(function () {
"use strict";
const Q = window.QTOY = { errors: [] };
window.addEventListener("error", e => Q.errors.push(String(e.message)));
window.addEventListener("unhandledrejection", e => Q.errors.push("promise: " + (e.reason && e.reason.message || e.reason)));

/* ---------------------------------------------------------------- the module */
function bytes(b64) {
  const s = atob(b64), a = new Uint8Array(s.length);
  for (let i = 0; i < s.length; i++) a[i] = s.charCodeAt(i);
  return a;
}
let module_ = null;
Q.instantiate = function () {
  if (WebAssembly.Module.imports(module_).length !== 0) throw new Error("the module imports something");
  return new WebAssembly.Instance(module_, {}).exports;
};
Q.ready = (async function () {
  module_ = await WebAssembly.compile(bytes(window.TOYLC_WASM.base64));
  Q.ex = Q.instantiate();
  Q.keys = {};
  for (let i = 0; i < Q.ex.w_key_count(); i++) Q.keys[Q.str(Q.ex.w_key_name(i))] = i;
  Q.presets = [];
  for (let i = 0; i < Q.ex.w_preset_count(); i++)
    Q.presets.push({ i, id: Q.str(Q.ex.w_preset_id(i)), title: Q.str(Q.ex.w_preset_title(i)) });
  return Q.ex;
})();
Q.str = function (p, ex) {
  const m = new Uint8Array((ex || Q.ex).memory.buffer);
  let e = p;
  while (m[e]) e++;
  return new TextDecoder().decode(m.subarray(p, e));
};
Q.out = function (n) { return new Float64Array(Q.ex.memory.buffer, Q.ex.tw_buffer_ptr(), n).slice(); };

/* a slot of the module: one set of settings and its state */
Q.Slot = function (k) { this.k = k; };
const S = Q.Slot.prototype;
S.load = function (id) { Q.ex.w_load(this.k, Q.presets.find(p => p.id === id).i); return this; };
S.set = function (name, v) { Q.ex.w_set(this.k, Q.keys[name], v); return this; };
S.get = function (name) { return Q.ex.w_get(this.k, Q.keys[name]); };
S.build = function () { return Q.ex.w_build(this.k); };
S.message = function () { return Q.str(Q.ex.w_message(this.k)); };
S.info = function () {
  const o = Q.out(Q.ex.w_info(this.k));
  return { status: o[0], built: o[1] === 1, normFlags: o[2], estimate: o[3], N0: o[4], dN: o[5], nPrim: o[6], axial: o[7], family: o[8] === 0, c: o[9], eps: [o[10], o[11]], nDrive: o[12], t: o[13] };
};
S.frame = function () {
  Q.ex.w_plane_info(this.k);
  const o = Q.out(18);
  return { origin: o.slice(0, 3), eu: o.slice(3, 6), ev: o.slice(6, 9), en: o.slice(9, 12), A: o.slice(12, 15), B: o.slice(15, 18) };
};
/* the nuclei's positions in the plane's coordinates (a moving deformation carries the density, not these) */
S.nuclei = function () { const f = this.frame(); return [f.A, f.B]; };
S.grid = function (what, ext, nu, nv) {
  const n = Q.ex.w_grid(this.k, what, ext[0], ext[1], ext[2], ext[3], nu, nv);
  if (!n) return null;
  const o = Q.out(n);
  return { v: o.subarray(0, n - 2), nu, nv, lo: o[n - 2], hi: o[n - 1], ext };
};
S.probe = function (u, v, w) { Q.ex.w_probe(this.k, u, v, w || 0); return Q.out(22); };
S.streams = function (field, ext, sep) {
  const n = Q.ex.w_streams(this.k, field, ext[0], ext[1], ext[2], ext[3], sep), o = Q.out(n), lines = [];
  for (let i = 0; i < n && o[i] > 0;) { const m = o[i++]; lines.push(o.subarray(i, i + 2 * m)); i += 2 * m; }
  return lines;
};
/* nine values, then fourteen per point (tw.h): count and ph are taken over the points at or above the toy's floor on J0,
 * below is the number listed under it (flag 4), and full says that the list could hold no more */
function readCps(n) {
  const o = Q.out(n), list = [];
  for (let k = 0; k < o[0]; k++) {
    const p = o.subarray(9 + 14 * k, 23 + 14 * k);
    list.push({ sig: p[0], x: p.slice(1, 4), u: p[4], v: p[5], w: p[6], J0: p[7], eig: p.slice(8, 11), rank: p[11], flags: p[12], nucleus: p[13] });
  }
  return { list, count: o.slice(1, 5), ph: o[5], below: o[6], floor: o[7], full: o[8] === 1 };
}
S.findCps = function (previous) { return readCps(Q.ex.w_find_cps(this.k, previous ? 1 : 0)); };
S.trackCps = function () { return readCps(Q.ex.w_track_cps(this.k)); };
S.surfaces = function (rays, flags) {
  const n = Q.ex.w_surfaces(this.k, rays, flags), o = Q.out(n);
  const r = { bonds: [], fans: [], cuts: [], carried: [], worst: -1 };
  for (let i = 0; i < n && o[i] !== 0;) {
    const t = o[i];
    if (t === 1) { const m = o[i + 2]; r.bonds.push(o.subarray(i + 3, i + 3 + 3 * m)); i += 3 + 3 * m; }
    else if (t === 2) { const k = o[i + 2], m = o[i + 3]; r.fans.push({ rays: k, m, p: o.subarray(i + 4, i + 4 + 3 * k * m) }); i += 4 + 3 * k * m; }
    else if (t === 3) { const m = o[i + 3]; r.cuts.push({ inPlane: o[i + 2] === 1, s: o.subarray(i + 4, i + 4 + 4 * m) }); i += 4 + 4 * m; }
    else if (t === 4) { r.worst = o[i + 1]; i += 3; }
    else if (t === 5) { const m = o[i + 1]; r.carried.push({ residual: o[i + 2], cross: o[i + 3], bond: o[i + 4], p: o.subarray(i + 5, i + 5 + 2 * m) }); i += 5 + 2 * m; }
    else break;
  }
  return r;
};
S.exactCurve = function (vmax, n) { const k = Q.ex.w_exact_curve(this.k, vmax, n); return k ? Q.out(k) : null; };
S.familyWhy = function () { return Q.str(Q.ex.w_family_why(this.k)); };
S.call = function (name, ...args) { const n = Q.ex[name](this.k, ...args); return Q.out(Math.max(n, 1)); };

/* ---------------------------------------------------------------- formatting */
const MINUS = "−";
function minus(s) { return s.replace(/-/g, MINUS); }
Q.num = function (x, digits) {
  if (Number.isNaN(x)) return "—";
  if (!Number.isFinite(x)) return x > 0 ? "∞" : MINUS + "∞";
  const d = digits === undefined ? 6 : digits;
  if (x === 0) return "0";
  const a = Math.abs(x);
  if (a >= 1e5 || a < 1e-3) return Q.sci(x, Math.max(d - 1, 1));
  return minus(x.toPrecision(d));
};
Q.sci = function (x, digits) {
  if (Number.isNaN(x)) return "—";
  if (!Number.isFinite(x)) return x > 0 ? "∞" : MINUS + "∞";
  if (x === 0) return "0";
  const [m, e] = x.toExponential(digits === undefined ? 2 : digits).split("e");
  return minus(m) + "×10" + sup(e);
};
const SUPS = { "0": "⁰", "1": "¹", "2": "²", "3": "³", "4": "⁴", "5": "⁵", "6": "⁶", "7": "⁷", "8": "⁸", "9": "⁹", "-": "⁻", "+": "" };
function sup(e) { return e.split("").map(c => SUPS[c]).join(""); }
Q.fixed = function (x, d) { return Number.isFinite(x) ? minus(x.toFixed(d)) : Q.num(x); };
Q.plain = x => minus(String(x));
Q.full = x => Number.isFinite(x) ? minus(x.toPrecision(17)) : Q.num(x);

/* ---------------------------------------------------------------- the page */
/* text with the downstairs labels of N_A, w_B, Γ_MC set as subscripts; options of menus hold plain text */
const LABEL = /_(MC|chem|[ABLSX])(?![A-Za-z0-9])/g;
Q.say = function (e, s) {
  e.textContent = "";
  if (e.tagName === "OPTION") { e.textContent = s; return e; }
  let last = 0, m;
  LABEL.lastIndex = 0;
  while ((m = LABEL.exec(s))) {
    e.appendChild(document.createTextNode(s.slice(last, m.index)));
    const sub = document.createElement("sub"); sub.textContent = m[1]; e.appendChild(sub);
    last = LABEL.lastIndex;
  }
  e.appendChild(document.createTextNode(s.slice(last)));
  return e;
};
Q.el = function (tag, attrs, children) {
  const e = document.createElement(tag);
  for (const k in attrs || {}) { if (k === "text") Q.say(e, attrs[k]); else e.setAttribute(k, attrs[k]); }
  (children || []).forEach(c => e.appendChild(typeof c === "string" ? document.createTextNode(c) : c));
  return e;
};
Q.table = function (host, caption, head, rows, numeric) {
  const t = Q.el("table"), tr = Q.el("tr");
  if (caption) t.appendChild(Q.el("caption", { text: caption }));
  head.forEach((h, i) => tr.appendChild(Q.el("th", { text: h, class: numeric && numeric.includes(i) ? "num" : "" })));
  t.appendChild(Q.el("thead", {}, [tr]));
  const body = Q.el("tbody");
  rows.forEach(r => {
    const x = Q.el("tr");
    r.forEach((c, i) => {
      const td = Q.el("td", { class: numeric && numeric.includes(i) ? "num" : "" });
      if (c instanceof Node) td.appendChild(c); else Q.say(td, c);
      x.appendChild(td);
    });
    body.appendChild(x);
  });
  t.appendChild(body);
  const w = Q.el("div", { class: "tablewrap" }, [t]);
  host.appendChild(w);
  return w;
};
Q.clear = function (e) { while (e.firstChild) e.removeChild(e.firstChild); return e; };
Q.status = function (host, text) { const p = Q.el("p", { class: "toy-note", "aria-live": "polite", text }); host.appendChild(p); return p; };

/* work in slices: jobs run one at a time between frames; a job may be a generator that yields to the page */
const queue = [];
let running = false;
Q.job = function (fn, name) { queue.push({ fn, name }); pump(); };
/* whether no job is waiting or running and nothing else announced work (busyElsewhere) */
Q.busyElsewhere = [];
Q.settled = () => !running && queue.length === 0 && !Q.busyElsewhere.some(f => f());
Q.whenSettled = function (fn) { const poll = () => Q.settled() ? fn() : setTimeout(poll, 30); setTimeout(poll, 0); };
function pump() {
  if (running) return;
  const j = queue.shift();
  if (!j) return;
  running = true;
  const done = () => { running = false; setTimeout(pump, 0); };
  const fail = e => { console.error(j.name, e); Q.errors.push((j.name || "job") + ": " + e.message); done(); };
  setTimeout(() => {
    try {
      const r = j.fn();
      if (r && typeof r.next === "function") {
        const step = () => {
          try {
            const t0 = performance.now();
            let s;
            do s = r.next(); while (!s.done && performance.now() - t0 < 40);
            if (s.done) done(); else setTimeout(step, 0);
          } catch (e) { fail(e); }
        };
        step();
      } else done();
    } catch (e) { fail(e); }
  }, 0);
}
Q.eager = /[?&](selftest|eager)\b/.test(location.search);
Q.whenSeen = function (elem, fn, name) {
  if (Q.eager || !("IntersectionObserver" in window)) { Q.job(fn, name); return; }
  const o = new IntersectionObserver(es => { if (es.some(e => e.isIntersecting)) { o.disconnect(); Q.job(fn, name); } }, { rootMargin: "700px" });
  o.observe(elem);
};

/* ---------------------------------------------------------------- colours */
Q.css = function (name, fallback) { return getComputedStyle(document.documentElement).getPropertyValue(name).trim() || fallback; };
Q.dark = function () {
  const t = document.documentElement.getAttribute("data-theme");
  return t ? t === "dark" : window.matchMedia("(prefers-color-scheme: dark)").matches;
};
Q.theme = function () {
  const d = Q.dark();
  return {
    dark: d, surface: Q.css("--surface", d ? "#161d24" : "#ffffff"), ink: Q.css("--fg", d ? "#e3e9ef" : "#18202a"),
    muted: Q.css("--muted", d ? "#98a3ae" : "#56626e"), rule: Q.css("--rule", d ? "#2a333c" : "#d5dce3"),
    blue: d ? "#338ced" : "#257de0", orange: d ? "#e76624" : "#f47230", aqua: d ? "#00a888" : "#00b894",
    violet: d ? "#9887ef" : "#6a4ce2", yellow: d ? "#d28e05" : "#f2a600", red: d ? "#eb6263" : "#ec4647",
    seq: d ? ["#161d24", "#142a42", "#113256", "#0e3d7e", "#0f4a96", "#1757ac", "#1b64be", "#2370cd"]
           : ["#ffffff", "#eaf3fe", "#d9eafd", "#cce3fd", "#b6d5f8", "#9dc8f7", "#84b9f3", "#6aabf1"],
    mid: d ? "#383838" : "#efefef"
  };
};
Q.hex = h => [1, 3, 5].map(i => parseInt(h.slice(i, i + 2), 16));
Q.ramp = function (stops) {
  const c = stops.map(Q.hex), lut = [];
  for (let i = 0; i < 256; i++) {
    const x = i / 255 * (c.length - 1), k = Math.min(Math.floor(x), c.length - 2), f = x - k;
    lut.push([0, 1, 2].map(j => Math.round(c[k][j] + f * (c[k + 1][j] - c[k][j]))));
  }
  return lut;
};

/* a canvas that keeps its size in device pixels and redraws when the theme or width changes */
Q.canvas = function (host, aspect, label, draw) {
  const c = Q.el("canvas", { role: "img", "aria-label": label });
  host.appendChild(c);
  const o = { c, draw: null };
  o.paint = function () {
    const w = Math.max(220, Math.round(c.parentNode.clientWidth || 440)), h = Math.round(w * aspect);
    const r = Math.min(window.devicePixelRatio || 1, 2);
    if (c.width !== Math.round(w * r) || c.height !== Math.round(h * r)) { c.width = Math.round(w * r); c.height = Math.round(h * r); }
    c.style.width = w + "px"; c.style.height = h + "px";
    const g = c.getContext("2d");
    g.setTransform(r, 0, 0, r, 0, 0);
    g.clearRect(0, 0, w, h);
    if (o.draw) o.draw(g, w, h);
  };
  o.draw = draw;
  Q.canvases.push(o);
  return o;
};
Q.canvases = [];
let resizeTimer = 0;
const repaintAll = () => { clearTimeout(resizeTimer); resizeTimer = setTimeout(() => Q.canvases.forEach(o => o.paint()), 120); };
window.addEventListener("resize", repaintAll);
window.matchMedia("(prefers-color-scheme: dark)").addEventListener("change", repaintAll);
new MutationObserver(repaintAll).observe(document.documentElement, { attributes: true, attributeFilter: ["data-theme"] });

/* ---------------------------------------------------------------- maps of the plane through the nuclei */
/* spec: {grid, kind: "seq" | "div" | "labels", span (half range of a diverging map), contours, streams, cuts, exact,
 * carried, bonds, cps, nuclei, labels ([label grid]), title} */
Q.Map = function (host, opts) {
  const self = this;
  this.ext = opts.ext;
  this.spec = null;
  const ext = opts.ext, aspect = (ext[3] - ext[2]) / (ext[1] - ext[0]);
  const fig = Q.el("figure", { class: "toy-map" });
  if (opts.caption) fig.appendChild(Q.el("figcaption", { text: opts.caption }));
  const wrap = Q.el("div", { class: "toy-canvas" });
  fig.appendChild(wrap);
  host.appendChild(fig);
  const pad = { l: 38, r: 6, t: 6, b: 30 };
  this.canvas = Q.canvas(wrap, aspect * 0.92 + 0.06, opts.label || opts.caption || "Map of a plane through the nuclei", (g, w, h) => self.render(g, w, h));
  this.tip = Q.el("p", { class: "toy-note toy-tip", "aria-live": "polite", text: opts.probe ? "Point at the map to read values." : "" });
  this.legend = Q.el("p", { class: "toy-legend" });
  fig.appendChild(this.legend);
  if (opts.probe) fig.appendChild(this.tip);
  const c = this.canvas.c;
  const where = ev => {
    const b = c.getBoundingClientRect(), x = ev.clientX - b.left, y = ev.clientY - b.top, bx = self.box;
    if (!bx || x < bx.l || x > bx.r || y < bx.t || y > bx.b) return null;
    return [ext[0] + (x - bx.l) / (bx.r - bx.l) * (ext[1] - ext[0]), ext[2] + (bx.b - y) / (bx.b - bx.t) * (ext[3] - ext[2])];
  };
  if (opts.probe) {
    c.tabIndex = 0;
    let cursor = [0, 0.5];
    const read = p => { self.cursor = p; Q.say(self.tip, opts.probe(p[0], p[1])); self.canvas.paint(); };
    c.addEventListener("pointermove", ev => { const p = where(ev); if (p) { cursor = p; read(p); } });
    c.addEventListener("click", ev => { const p = where(ev); if (p && opts.click) opts.click(p[0], p[1]); });
    c.addEventListener("keydown", ev => {
      const d = { ArrowLeft: [-0.1, 0], ArrowRight: [0.1, 0], ArrowUp: [0, 0.1], ArrowDown: [0, -0.1] }[ev.key];
      if (d) { cursor = [cursor[0] + d[0], cursor[1] + d[1]]; read(cursor); ev.preventDefault(); }
    });
  }
  this.pad = pad;
};
Q.Map.prototype.show = function (spec) { this.spec = spec; this.canvas.paint(); this.key(spec); };
Q.Map.prototype.key = function (s) {
  Q.clear(this.legend);
  if (!s) return;
  const t = Q.theme(), items = [];
  const sw = (color, text, kind) => items.push(Q.el("span", { class: "toy-key" }, [Q.el("i", { class: kind || "line", style: "--k:" + color }), Q.el("span", { text })]));
  if (s.cuts && s.cuts.length) sw(t.orange, "traced dividing surface");
  if (s.exact) sw(t.violet, "exact surface", "band");
  if (s.carried && s.carried.length) sw(t.aqua, "static surface carried by the motion");
  if (s.bonds && s.bonds.length) sw(t.ink, "bond path");
  if (s.streams && s.streams.length) sw(s.streamColor || t.muted, s.streamName || "gradient paths");
  if (s.cps) {
    const has = sig => s.cps.some(p => p.sig === sig);
    if (has(-3)) sw(t.ink, "maximum", "dot");
    if (has(-1)) sw(t.aqua, "bond point", "sq");
    if (has(1)) sw(t.yellow, "ring point", "dia");
    if (has(3)) sw(t.red, "cage point", "tri");
    const inside = p => p.u >= this.ext[0] && p.u <= this.ext[1] && p.v >= this.ext[2] && p.v <= this.ext[3];
    if (s.cps.some(p => (p.flags & 4) && inside(p))) sw(t.muted, "hollow: below the floor on J₀, uncertified", "ring");
  }
  if (s.kind === "labels") { sw(t.blue, "basin A by ascent", "sq"); sw(t.orange, "basin B by ascent", "sq"); }
  if (s.grid && s.kind === "seq") items.push(Q.el("span", { class: "toy-key" }, [Q.el("i", { class: "ramp", style: "--a:" + t.seq[0] + ";--b:" + t.seq[3] + ";--c:" + t.seq[7] }), Q.el("span", { text: (s.scaleName || "log₁₀ J₀") + " from " + Q.fixed(Math.max(s.grid.lo, s.floor === undefined ? -6 : s.floor), 1) + " to " + Q.fixed(s.grid.hi, 1) })]));
  if (s.grid && s.kind === "div") items.push(Q.el("span", { class: "toy-key" }, [Q.el("i", { class: "ramp", style: "--a:" + t.blue + ";--b:" + t.mid + ";--c:" + t.red }), Q.el("span", { text: (s.scaleName || "value") + " between ±" + Q.sci(s.span, 2) })]));
  items.forEach(i => this.legend.appendChild(i));
};
Q.marker = function (g, x, y, sig, flags, t, r) {
  g.lineWidth = 2; g.strokeStyle = t.surface;
  g.beginPath();
  if (flags & 2) { g.arc(x, y, r, 0, 7); g.fillStyle = t.muted; }
  else if (sig === -3) { g.arc(x, y, r, 0, 7); g.fillStyle = t.ink; }
  else if (sig === -1) { g.rect(x - r, y - r, 2 * r, 2 * r); g.fillStyle = t.aqua; }
  else if (sig === 1) { g.moveTo(x, y - 1.35 * r); g.lineTo(x + 1.35 * r, y); g.lineTo(x, y + 1.35 * r); g.lineTo(x - 1.35 * r, y); g.closePath(); g.fillStyle = t.yellow; }
  else { g.moveTo(x, y - 1.3 * r); g.lineTo(x + 1.2 * r, y + r); g.lineTo(x - 1.2 * r, y + r); g.closePath(); g.fillStyle = t.red; }
  /* below the floor on J0 (flag 4), uncertified: the shape in outline only */
  if (flags & 4) { g.strokeStyle = g.fillStyle; g.fillStyle = t.surface; g.fill(); g.stroke(); return; }
  g.stroke(); g.fill();
};
Q.Map.prototype.render = function (g, w, h) {
  const s = this.spec, t = Q.theme(), ext = this.ext, pad = this.pad;
  const sx = (w - pad.l - pad.r) / (ext[1] - ext[0]), sy = (h - pad.t - pad.b) / (ext[3] - ext[2]), k = Math.min(sx, sy);
  const bw = k * (ext[1] - ext[0]), bh = k * (ext[3] - ext[2]);
  const bx = { l: pad.l + (w - pad.l - pad.r - bw) / 2, t: pad.t };
  bx.r = bx.l + bw; bx.b = bx.t + bh; this.box = bx;
  const X = u => bx.l + (u - ext[0]) * k, Y = v => bx.b - (v - ext[2]) * k;
  g.fillStyle = t.surface; g.fillRect(bx.l, bx.t, bw, bh);
  if (!s) { g.fillStyle = t.muted; g.font = "13px sans-serif"; g.fillText("nothing to draw", bx.l + 10, bx.t + 20); return; }
  g.save(); g.beginPath(); g.rect(bx.l, bx.t, bw, bh); g.clip();
  if (s.grid) {
    const { v, nu, nv } = s.grid;
    const img = document.createElement("canvas"); img.width = nu; img.height = nv;
    const ig = img.getContext("2d"), d = ig.createImageData(nu, nv);
    const lut = Q.ramp(s.kind === "div" ? [t.blue, t.mid, t.red] : t.seq);
    const lo = s.floor === undefined ? -6 : s.floor, bottom = Math.max(s.grid.lo, lo), top = Math.max(s.grid.hi, bottom + 1e-9);
    const A = Q.hex(t.blue), B = Q.hex(t.orange), S0 = Q.hex(t.surface), G = Q.hex(t.muted);
    for (let j = 0; j < nv; j++) for (let i = 0; i < nu; i++) {
      const q = v[(nv - 1 - j) * nu + i], p = 4 * (j * nu + i);
      let c;
      if (s.kind === "labels") c = (q === 1 ? A : q === 2 ? B : G).map((a, m) => Math.round(S0[m] + 0.45 * (a - S0[m])));
      else if (!Number.isFinite(q)) c = G;
      else if (s.kind === "div") c = lut[Math.max(0, Math.min(255, Math.round(127.5 + 127.5 * q / (s.span || 1))))];
      else c = lut[Math.max(0, Math.min(255, Math.round(255 * (q - bottom) / (top - bottom))))];
      d.data[p] = c[0]; d.data[p + 1] = c[1]; d.data[p + 2] = c[2]; d.data[p + 3] = 255;
    }
    ig.putImageData(d, 0, 0);
    g.imageSmoothingEnabled = s.kind !== "labels";
    const du = (s.grid.ext[1] - s.grid.ext[0]) / (nu - 1), dv = (s.grid.ext[3] - s.grid.ext[2]) / (nv - 1);
    g.drawImage(img, X(s.grid.ext[0] - du / 2), Y(s.grid.ext[3] + dv / 2), k * du * nu, k * dv * nv);
    if (s.contours) contour(g, s.grid, s.contours, X, Y, t.ink, 0.22);
  }
  const line = (pts, stride, color, width, alpha) => {
    g.strokeStyle = color; g.lineWidth = width; g.globalAlpha = alpha === undefined ? 1 : alpha; g.lineJoin = "round"; g.lineCap = "round";
    g.beginPath();
    for (let i = 0; i < pts.length; i += stride) i ? g.lineTo(X(pts[i]), Y(pts[i + 1])) : g.moveTo(X(pts[i]), Y(pts[i + 1]));
    g.stroke(); g.globalAlpha = 1;
  };
  if (s.streams) for (const l of s.streams) {
    line(l, 2, s.streamColor || t.ink, 0.9, 0.45);
    const m = Math.floor(l.length / 4) * 2;
    if (m + 3 < l.length) {
      const a = Math.atan2(Y(l[m + 3]) - Y(l[m + 1]), X(l[m + 2]) - X(l[m]));
      g.globalAlpha = 0.6; g.fillStyle = s.streamColor || t.ink; g.beginPath();
      g.moveTo(X(l[m]) + 5 * Math.cos(a), Y(l[m + 1]) + 5 * Math.sin(a));
      g.lineTo(X(l[m]) + 3.2 * Math.cos(a + 2.5), Y(l[m + 1]) + 3.2 * Math.sin(a + 2.5));
      g.lineTo(X(l[m]) + 3.2 * Math.cos(a - 2.5), Y(l[m + 1]) + 3.2 * Math.sin(a - 2.5));
      g.fill(); g.globalAlpha = 1;
    }
  }
  if (s.exact) line(s.exact, 2, t.violet, 7, 0.55);
  if (s.carried) s.carried.forEach(c => line(c.p, 2, t.aqua, 2.2));
  if (s.cuts) for (const c of s.cuts) {
    g.strokeStyle = t.orange; g.lineWidth = 2; g.lineCap = "round"; g.beginPath();
    for (let i = 0; i < c.s.length; i += 4) { g.moveTo(X(c.s[i]), Y(c.s[i + 1])); g.lineTo(X(c.s[i + 2]), Y(c.s[i + 3])); }
    g.stroke();
  }
  if (s.bonds) s.bonds.forEach(b => line(b, 3, t.ink, 1.6));
  if (s.nuclei) for (const n of s.nuclei) { g.fillStyle = t.surface; g.beginPath(); g.arc(X(n[0]), Y(n[1]), 2.2, 0, 7); g.fill(); }
  if (s.cps) for (const p of s.cps) {
    const off = Math.abs(p.w) > 0.02;
    g.globalAlpha = off ? 0.45 : 1;
    Q.marker(g, X(p.u), Y(p.v), p.sig, p.flags, t, 4.6);
    g.globalAlpha = 1;
  }
  if (s.nuclei) s.nuclei.forEach((n, i) => { g.fillStyle = t.ink; g.font = "600 12px sans-serif"; g.fillText(i ? "B" : "A", X(n[0]) + 6, Y(n[1]) - 7); });
  if (this.cursor) { g.strokeStyle = t.ink; g.globalAlpha = 0.5; g.lineWidth = 1; g.beginPath(); const x = X(this.cursor[0]), y = Y(this.cursor[1]); g.moveTo(x - 7, y); g.lineTo(x + 7, y); g.moveTo(x, y - 7); g.lineTo(x, y + 7); g.stroke(); g.globalAlpha = 1; }
  g.restore();
  axes(g, bx, ext, X, Y, t, s.xlabel || "u (bohr)", s.ylabel || "v (bohr)");
};
function axes(g, bx, ext, X, Y, t, xl, yl) {
  g.strokeStyle = t.rule; g.lineWidth = 1; g.strokeRect(bx.l + 0.5, bx.t + 0.5, bx.r - bx.l - 1, bx.b - bx.t - 1);
  g.fillStyle = t.muted; g.font = "11px sans-serif"; g.textAlign = "center";
  for (let u = Math.ceil(ext[0]); u <= ext[1] + 1e-9; u++) g.fillText(Q.plain(u), X(u), bx.b + 13);
  g.textAlign = "right";
  for (let v = Math.ceil(ext[2]); v <= ext[3] + 1e-9; v++) g.fillText(Q.plain(v), bx.l - 4, Y(v) + 4);
  g.textAlign = "center"; g.fillText(xl, (bx.l + bx.r) / 2, bx.b + 26);
  g.save(); g.translate(bx.l - 28, (bx.t + bx.b) / 2); g.rotate(-Math.PI / 2); g.fillText(yl, 0, 0); g.restore();
  g.textAlign = "left";
}
/* marching squares: lines of constant value on a grid */
function contour(g, grid, levels, X, Y, color, alpha) {
  const { v, nu, nv, ext } = grid, du = (ext[1] - ext[0]) / (nu - 1), dv = (ext[3] - ext[2]) / (nv - 1);
  g.strokeStyle = color; g.globalAlpha = alpha; g.lineWidth = 0.8; g.beginPath();
  for (const L of levels) for (let j = 0; j < nv - 1; j++) for (let i = 0; i < nu - 1; i++) {
    const c = [v[j * nu + i], v[j * nu + i + 1], v[(j + 1) * nu + i + 1], v[(j + 1) * nu + i]];
    const pts = [], corner = [[0, 0], [1, 0], [1, 1], [0, 1]];
    for (let e = 0; e < 4; e++) {
      const a = c[e], b = c[(e + 1) % 4];
      if ((a > L) !== (b > L)) {
        const f = (L - a) / (b - a), p = corner[e], q = corner[(e + 1) % 4];
        pts.push([ext[0] + du * (i + p[0] + f * (q[0] - p[0])), ext[2] + dv * (j + p[1] + f * (q[1] - p[1]))]);
      }
    }
    for (let m = 0; m + 1 < pts.length; m += 2) { g.moveTo(X(pts[m][0]), Y(pts[m][1])); g.lineTo(X(pts[m + 1][0]), Y(pts[m + 1][1])); }
  }
  g.stroke(); g.globalAlpha = 1;
}
Q.contourLevels = (() => { const a = []; for (let x = -6; x <= 1.5; x += 0.25) a.push(x); return a; })();

/* ---------------------------------------------------------------- a rotatable view in three dimensions */
/* items: {tri: [u v w x3], color, alpha}, {line: [u v w ...], color, width}, {point: [u v w], sig, flags} */
Q.View3D = function (host, label, aspect) {
  const self = this;
  this.items = []; this.yaw = -0.65; this.pitch = 0.42; this.zoom = 1; this.span = 3;
  const fig = Q.el("figure", { class: "toy-3d" });
  const wrap = Q.el("div", { class: "toy-canvas" });
  fig.appendChild(wrap);
  fig.appendChild(Q.el("figcaption", { text: "Drag to turn; arrow keys also turn; plus and minus zoom." }));
  host.appendChild(fig);
  this.canvas = Q.canvas(wrap, aspect || 0.72, label, (g, w, h) => self.render(g, w, h));
  const c = this.canvas.c; c.tabIndex = 0; c.style.touchAction = "none"; c.style.cursor = "grab";
  let last = null, pending = false;
  const redraw = () => { if (!pending) { pending = true; requestAnimationFrame(() => { pending = false; self.canvas.paint(); }); } };
  c.addEventListener("pointerdown", e => { last = [e.clientX, e.clientY]; c.setPointerCapture(e.pointerId); });
  c.addEventListener("pointermove", e => { if (!last) return; self.yaw += (e.clientX - last[0]) * 0.01; self.pitch = Math.max(-1.5, Math.min(1.5, self.pitch + (e.clientY - last[1]) * 0.01)); last = [e.clientX, e.clientY]; redraw(); });
  c.addEventListener("pointerup", () => { last = null; });
  c.addEventListener("keydown", e => {
    const k = { ArrowLeft: () => self.yaw -= 0.15, ArrowRight: () => self.yaw += 0.15, ArrowUp: () => self.pitch -= 0.15, ArrowDown: () => self.pitch += 0.15, "+": () => self.zoom *= 1.15, "=": () => self.zoom *= 1.15, "-": () => self.zoom /= 1.15 }[e.key];
    if (k) { k(); redraw(); e.preventDefault(); }
  });
};
Q.View3D.prototype.show = function (items, span) { this.items = items; if (span) this.span = span; this.canvas.paint(); };
Q.View3D.prototype.render = function (g, w, h) {
  const t = Q.theme(), cy = Math.cos(this.yaw), sy = Math.sin(this.yaw), cp = Math.cos(this.pitch), sp = Math.sin(this.pitch);
  const k = Math.min(w, h) / (2 * this.span) * this.zoom, cx = w / 2, cz = h / 2;
  /* u to the right, v up, w toward the viewer before turning */
  const proj = (u, v, ww) => {
    const x = cy * u + sy * ww, z = -sy * u + cy * ww, y = cp * v - sp * z, d = sp * v + cp * z;
    return [cx + k * x, cz - k * y, d];
  };
  g.fillStyle = t.surface; g.fillRect(0, 0, w, h);
  const draw = [];
  for (const it of this.items) {
    if (it.tri) {
      const a = proj(it.tri[0], it.tri[1], it.tri[2]), b = proj(it.tri[3], it.tri[4], it.tri[5]), c = proj(it.tri[6], it.tri[7], it.tri[8]);
      const e1 = [it.tri[3] - it.tri[0], it.tri[4] - it.tri[1], it.tri[5] - it.tri[2]], e2 = [it.tri[6] - it.tri[0], it.tri[7] - it.tri[1], it.tri[8] - it.tri[2]];
      const n = [e1[1] * e2[2] - e1[2] * e2[1], e1[2] * e2[0] - e1[0] * e2[2], e1[0] * e2[1] - e1[1] * e2[0]];
      const nx = cy * n[0] + sy * n[2], nz = -sy * n[0] + cy * n[2], ny = cp * n[1] - sp * nz, nd = sp * n[1] + cp * nz;
      const len = Math.hypot(nx, ny, nd) || 1, light = 0.55 + 0.45 * Math.abs((0.3 * nx + 0.5 * ny + 0.8 * nd) / len);
      draw.push({ z: (a[2] + b[2] + c[2]) / 3, f: () => { const col = Q.hex(t[it.color]).map(x => Math.round(x * light)); g.globalAlpha = it.alpha; g.fillStyle = "rgb(" + col.join(",") + ")"; g.beginPath(); g.moveTo(a[0], a[1]); g.lineTo(b[0], b[1]); g.lineTo(c[0], c[1]); g.closePath(); g.fill(); if (it.alpha > 0.9) { g.strokeStyle = g.fillStyle; g.lineWidth = 0.6; g.stroke(); } g.globalAlpha = 1; } });
    } else if (it.line) {
      const p = it.line;
      for (let i = 0; i + 5 < p.length; i += 3) {
        const a = proj(p[i], p[i + 1], p[i + 2]), b = proj(p[i + 3], p[i + 4], p[i + 5]);
        draw.push({ z: (a[2] + b[2]) / 2 + 0.01, f: () => { g.strokeStyle = t[it.color]; g.lineWidth = it.width; g.globalAlpha = it.alpha || 1; g.beginPath(); g.moveTo(a[0], a[1]); g.lineTo(b[0], b[1]); g.stroke(); g.globalAlpha = 1; } });
      }
    } else {
      const a = proj(it.point[0], it.point[1], it.point[2]);
      draw.push({ z: a[2] + 0.05, f: () => { Q.marker(g, a[0], a[1], it.sig, it.flags || 0, t, 5); if (it.name) { g.fillStyle = t.ink; g.font = "600 12px sans-serif"; g.fillText(it.name, a[0] + 7, a[1] - 8); } } });
    }
  }
  draw.sort((a, b) => a.z - b.z);
  for (const d of draw) d.f();
};
/* a fan of paths as triangles */
Q.fanItems = function (fan, color, alpha) {
  const out = [], { rays, m, p } = fan;
  for (let i = 0; i < rays; i++) {
    const a = 3 * m * i, b = 3 * m * ((i + 1) % rays);
    for (let j = 0; j + 1 < m; j += 2) {
      const j1 = Math.min(j + 2, m - 1);
      const P = (base, jj) => [p[base + 3 * jj], p[base + 3 * jj + 1], p[base + 3 * jj + 2]];
      const q = P(a, j), r = P(a, j1), s = P(b, j1), u = P(b, j);
      out.push({ tri: [...q, ...r, ...s], color, alpha }, { tri: [...q, ...s, ...u], color, alpha });
    }
  }
  return out;
};

/* ---------------------------------------------------------------- line plots */
/* series: [{name, x, y, color, marks (bool), line (bool)}]; opts: {logx, logy, xlabel, ylabel, label} */
Q.Plot = function (host, opts) {
  const self = this;
  this.o = opts; this.series = [];
  const fig = Q.el("figure", { class: "toy-plot" });
  if (opts.caption) fig.appendChild(Q.el("figcaption", { text: opts.caption }));
  const wrap = Q.el("div", { class: "toy-canvas" });
  fig.appendChild(wrap);
  this.legend = Q.el("p", { class: "toy-legend" });
  this.tip = Q.el("p", { class: "toy-note toy-tip", "aria-live": "polite", text: "Point at the plot to read values." });
  fig.appendChild(this.legend); fig.appendChild(this.tip);
  host.appendChild(fig);
  this.canvas = Q.canvas(wrap, opts.aspect || 0.56, opts.label || opts.caption, (g, w, h) => self.render(g, w, h));
  this.canvas.c.addEventListener("pointermove", ev => {
    if (!self.box) return;
    const b = self.canvas.c.getBoundingClientRect(), x = ev.clientX - b.left;
    let best = null;
    self.series.forEach(s => s.x.forEach((xx, i) => { const d = Math.abs(self.X(xx) - x); if (Number.isFinite(s.y[i]) && (!best || d < best.d)) best = { d, x: xx }; }));
    if (!best) return;
    self.cross = best.x;
    Q.say(self.tip, opts.xlabel + " " + Q.num(best.x, 4) + ": " + self.series.map(s => { const i = s.x.indexOf(best.x); return i < 0 ? null : s.name + " " + (opts.format || Q.num)(s.y[i]); }).filter(Boolean).join("; "));
    self.canvas.paint();
  });
};
Q.Plot.prototype.show = function (series) {
  this.series = series;
  const t = Q.theme();
  Q.clear(this.legend);
  if (series.length > 1) series.forEach(s => this.legend.appendChild(Q.el("span", { class: "toy-key" }, [Q.el("i", { class: s.line === false ? "dot" : "line", style: "--k:" + t[s.color] }), Q.el("span", { text: s.name })])));
  this.canvas.paint();
};
Q.Plot.prototype.render = function (g, w, h) {
  const t = Q.theme(), o = this.o, pad = { l: 62, r: 22, t: 8, b: 32 };
  const tx = v => o.logx ? Math.log10(v) : v, ty = v => o.logy ? Math.log10(Math.max(v, o.floor || 1e-18)) : v;
  let x0 = Infinity, x1 = -Infinity, y0 = Infinity, y1 = -Infinity;
  this.series.forEach(s => s.x.forEach((x, i) => { if (!Number.isFinite(s.y[i])) return; x0 = Math.min(x0, tx(x)); x1 = Math.max(x1, tx(x)); y0 = Math.min(y0, ty(s.y[i])); y1 = Math.max(y1, ty(s.y[i])); }));
  if (!(x1 >= x0)) return;
  if (o.logy) { y0 = Math.floor(y0); y1 = Math.ceil(y1); if (y1 === y0) y1++; } else { const m = 0.06 * (y1 - y0 || 1); y0 -= m; y1 += m; }
  if (x1 === x0) x1 += 1;
  const box = { l: pad.l, r: w - pad.r, t: pad.t, b: h - pad.b };
  const X = v => box.l + (tx(v) - x0) / (x1 - x0) * (box.r - box.l), Y = v => box.b - (ty(v) - y0) / (y1 - y0) * (box.b - box.t);
  this.X = X; this.box = box;
  g.fillStyle = t.surface; g.fillRect(0, 0, w, h);
  g.font = "11px sans-serif"; g.lineWidth = 1;
  const yt = [], xt = [];
  if (o.logy) { const step = Math.max(1, Math.ceil((y1 - y0) / 6)); for (let e = y0; e <= y1; e += step) yt.push(e); }
  else { const s = nice((y1 - y0) / 5); for (let v = Math.ceil(y0 / s) * s; v <= y1; v += s) yt.push(v); }
  if (o.logx) for (let e = Math.ceil(x0 - 1e-9); e <= x1 + 1e-9; e++) xt.push(e);
  else { const s = o.xstep || nice((x1 - x0) / 6); for (let v = Math.ceil(x0 / s - 1e-9) * s; v <= x1 + 1e-9; v += s) xt.push(v); }
  g.strokeStyle = t.rule; g.fillStyle = t.muted; g.textAlign = "right";
  yt.forEach(v => { const y = box.b - (v - y0) / (y1 - y0) * (box.b - box.t); g.beginPath(); g.moveTo(box.l, y); g.lineTo(box.r, y); g.stroke(); g.fillText(o.logy ? "10" + sup(String(v)) : tick(v), box.l - 5, y + 4); });
  g.textAlign = "center";
  xt.forEach(v => { const x = box.l + (v - x0) / (x1 - x0) * (box.r - box.l); g.beginPath(); g.moveTo(x, box.t); g.lineTo(x, box.b); g.stroke(); g.fillText(o.logx ? "10" + sup(String(v)) : tick(v), x, box.b + 14); });
  g.fillText(o.xlabel, (box.l + box.r) / 2, h - 3);
  g.save(); g.translate(11, (box.t + box.b) / 2); g.rotate(-Math.PI / 2); g.fillText(o.ylabel, 0, 0); g.restore();
  g.textAlign = "left";
  for (const s of this.series) {
    const col = t[s.color];
    if (s.line !== false) { g.strokeStyle = col; g.lineWidth = 2; g.lineJoin = "round"; g.beginPath(); let on = false; s.x.forEach((x, i) => { if (!Number.isFinite(s.y[i])) { on = false; return; } on ? g.lineTo(X(x), Y(s.y[i])) : g.moveTo(X(x), Y(s.y[i])); on = true; }); g.stroke(); }
    if (s.marks) s.x.forEach((x, i) => { if (!Number.isFinite(s.y[i])) return; g.fillStyle = col; g.strokeStyle = t.surface; g.lineWidth = 2; g.beginPath(); g.arc(X(x), Y(s.y[i]), 4, 0, 7); g.stroke(); g.fill(); });
  }
  if (this.cross !== undefined) { g.strokeStyle = t.muted; g.lineWidth = 1; g.beginPath(); g.moveTo(X(this.cross), box.t); g.lineTo(X(this.cross), box.b); g.stroke(); }
};
const tick = v => Q.plain(Math.abs(v) < 1e-12 ? 0 : Number(v.toPrecision(6)));
function nice(s) { const p = Math.pow(10, Math.floor(Math.log10(s))); const m = s / p; return (m > 5 ? 10 : m > 2 ? 5 : m > 1 ? 2 : 1) * p; }

/* ---------------------------------------------------------------- controls */
Q.slider = function (host, label, min, max, step, value, onInput, format, onChange) {
  const id = "tw-" + (++Q.serial);
  const out = Q.el("output", { text: (format || Q.num)(value) });
  const input = Q.el("input", { type: "range", id, min, max, step, value });
  input.value = value;
  input.addEventListener("input", () => { const v = Number(input.value); out.textContent = (format || Q.num)(v); onInput(v); });
  if (onChange) input.addEventListener("change", () => onChange(Number(input.value)));
  const row = Q.el("div", { class: "toy-slider" }, [Q.el("label", { for: id, text: label }), input, out]);
  host.appendChild(row);
  return { row, input, set: v => { input.value = v; out.textContent = (format || Q.num)(v); } };
};
Q.serial = 0;
Q.select = function (host, label, options, value, onChange) {
  const id = "tw-" + (++Q.serial), sel = Q.el("select", { id });
  options.forEach(o => sel.appendChild(Q.el("option", { value: o[0], text: o[1] })));
  sel.value = value;
  sel.addEventListener("change", () => onChange(sel.value));
  const row = Q.el("span", { class: "toy-select" }, [Q.el("label", { for: id, text: label }), sel]);
  host.appendChild(row);
  return sel;
};
Q.check = function (host, label, value, onChange) {
  const id = "tw-" + (++Q.serial), c = Q.el("input", { type: "checkbox", id });
  c.checked = value;
  c.addEventListener("change", () => onChange(c.checked));
  host.appendChild(Q.el("span", { class: "toy-check" }, [c, Q.el("label", { for: id, text: label })]));
  return c;
};
Q.button = function (host, text, onClick) {
  const b = Q.el("button", { type: "button", text });
  b.addEventListener("click", onClick);
  host.appendChild(b);
  return b;
};
})();
