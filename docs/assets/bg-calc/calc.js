/* Sliders of the three Calculus I pages. The numeric functions come first and do not touch the page, so that node
   can load this file and compare them with the page generator. Each element with data-lab gets its own widget.
   Nothing is fetched and nothing moves by itself. */
(function () {
  "use strict";
  function P(r) { return 4 * r * r * Math.exp(-2 * r); }
  function dP(r) { return 8 * r * (1 - r) * Math.exp(-2 * r); }
  function N(r) { return 1 - Math.exp(-2 * r) * (1 + 2 * r + 2 * r * r); }
  function riemann(b, n, rule) {
    var h = b / n, s = rule === "left" ? 0 : rule === "right" ? 1 : 0.5, total = 0, i;
    for (i = 0; i < n; i++) total += P((i + s) * h);
    return total * h;
  }
  function fmt(x, d) {
    var t = x.toFixed(d);
    if (+t === 0) t = t.replace("-", "");
    return t.replace("-", "−");
  }
  var math = { P: P, dP: dP, N: N, riemann: riemann, fmt: fmt };
  if (typeof module !== "undefined" && module.exports) { module.exports = math; return; }
  window.CalcLab = math;

  var NS = "http://www.w3.org/2000/svg", serial = 0;
  function el(tag, attrs, text) {
    var e = document.createElement(tag), k;
    for (k in attrs) e.setAttribute(k, attrs[k]);
    if (text !== undefined) e.textContent = text;
    return e;
  }
  function sv(parent, tag, attrs, text) {
    var e = document.createElementNS(NS, tag), k;
    for (k in attrs) e.setAttribute(k, attrs[k]);
    if (text !== undefined) e.textContent = text;
    if (parent) parent.appendChild(e);
    return e;
  }

  /* A plot with fixed pixel size chosen from the width of its container, so that text keeps its size on a phone. */
  function Plot(stage, label) {
    this.svg = sv(null, "svg", { "class": "cl-plot", role: "img", "aria-label": label });
    this.id = "cl-clip-" + (++serial);
    stage.appendChild(this.svg);
  }
  Plot.prototype.start = function (height, xr, yr, xticks, yticks, xlabel, ylabel) {
    var w = Math.max(260, Math.round(this.svg.parentNode.clientWidth || 600)), s = this.svg, self = this;
    while (s.firstChild) s.removeChild(s.firstChild);
    s.setAttribute("viewBox", "0 0 " + w + " " + height);
    s.setAttribute("width", w);
    s.setAttribute("height", height);
    var box = { l: 46, r: w - 12, t: 24, b: height - 40 };
    this.box = box; this.xr = xr; this.yr = yr;
    this.X = function (v) { return box.l + (v - xr[0]) / (xr[1] - xr[0]) * (box.r - box.l); };
    this.Y = function (v) { return box.b - (v - yr[0]) / (yr[1] - yr[0]) * (box.b - box.t); };
    xticks.forEach(function (v) {
      sv(s, "line", { "class": "cl-grid", x1: self.X(v), x2: self.X(v), y1: box.t, y2: box.b });
      sv(s, "text", { "class": "cl-tick", x: self.X(v), y: box.b + 15, "text-anchor": "middle" }, String(v));
    });
    yticks.forEach(function (v) {
      sv(s, "line", { "class": v === 0 ? "cl-axis" : "cl-grid", x1: box.l, x2: box.r, y1: self.Y(v), y2: self.Y(v) });
      sv(s, "text", { "class": "cl-tick", x: box.l - 6, y: self.Y(v) + 4, "text-anchor": "end" }, String(v).replace("-", "−"));
    });
    sv(s, "text", { "class": "cl-label", x: (box.l + box.r) / 2, y: height - 6, "text-anchor": "middle" }, xlabel);
    sv(s, "text", { "class": "cl-label", x: 4, y: 14 }, ylabel);
    var clip = sv(sv(s, "defs", {}), "clipPath", { id: this.id });
    sv(clip, "rect", { x: box.l, y: box.t, width: box.r - box.l, height: box.b - box.t });
    this.g = sv(s, "g", { "clip-path": "url(#" + this.id + ")" });
  };
  Plot.prototype.d = function (f, a, b) {
    var out = "", i, x, M = 240;
    for (i = 0; i <= M; i++) {
      x = a + (b - a) * i / M;
      out += (i ? " L" : "M") + this.X(x).toFixed(2) + " " + this.Y(f(x)).toFixed(2);
    }
    return out;
  };
  Plot.prototype.curve = function (f, a, b, cls) { sv(this.g, "path", { "class": cls, d: this.d(f, a, b) }); };
  Plot.prototype.area = function (f, a, b, cls) {
    sv(this.g, "path", { "class": cls, d: this.d(f, a, b) + " L" + this.X(b) + " " + this.Y(0) + " L" + this.X(a) + " " + this.Y(0) + " Z" });
  };
  Plot.prototype.line = function (x1, y1, x2, y2, cls) {
    sv(this.g, "line", { "class": cls, x1: this.X(x1), y1: this.Y(y1), x2: this.X(x2), y2: this.Y(y2) });
  };
  Plot.prototype.dot = function (x, y, cls) { sv(this.g, "circle", { "class": cls, cx: this.X(x), cy: this.Y(y), r: 5 }); };
  /* Pressing or dragging on the plot sets a value; the sliders below do the same from the keyboard. */
  Plot.prototype.drag = function (set) {
    var self = this, down = false, start = null;
    function go(ev) {
      var b = self.svg.getBoundingClientRect(), v = self.svg.viewBox.baseVal;
      var px = (ev.clientX - b.left) * v.width / b.width;
      set(self.xr[0] + (px - self.box.l) / (self.box.r - self.box.l) * (self.xr[1] - self.xr[0]));
    }
    this.svg.classList.add("cl-drag");
    function begin(ev) {
      down = true;
      if (self.svg.setPointerCapture) self.svg.setPointerCapture(ev.pointerId);
      go(ev);
    }
    /* A finger may only be scrolling past: wait for a sideways drag, or for a tap that the browser did not cancel. */
    this.svg.addEventListener("pointerdown", function (ev) {
      if (ev.pointerType === "touch") start = { x: ev.clientX, y: ev.clientY };
      else begin(ev);
    });
    this.svg.addEventListener("pointermove", function (ev) {
      if (down) go(ev);
      else if (start) {
        var dx = Math.abs(ev.clientX - start.x), dy = Math.abs(ev.clientY - start.y);
        if (dx > 8 && dx > 1.5 * dy) { start = null; begin(ev); }
      }
    });
    this.svg.addEventListener("pointerup", function (ev) {
      if (start && Math.abs(ev.clientX - start.x) <= 8 && Math.abs(ev.clientY - start.y) <= 8) go(ev);
      start = null; down = false;
    });
    this.svg.addEventListener("pointercancel", function () { start = null; down = false; });
  };

  function slider(parent, text, min, max, step, value) {
    var id = "cl-in-" + (++serial), row = el("div", { "class": "cl-row" });
    var lab = el("label", { "for": id }, text), out = el("span", { "class": "cl-value", "aria-hidden": "true" });
    var input = el("input", { type: "range", id: id, min: min, max: max, step: step });
    input.value = value;
    row.appendChild(lab); row.appendChild(out); row.appendChild(input); parent.appendChild(row);
    return {
      input: input,
      get: function () { return parseFloat(input.value); },
      set: function (v) { input.value = Math.min(max, Math.max(min, v)); },
      show: function (t) { out.textContent = t; input.setAttribute("aria-valuetext", t); }
    };
  }
  function button(parent, text, action) {
    var b = el("button", { type: "button", "class": "cl-button" }, text);
    b.addEventListener("click", action);
    parent.appendChild(b);
    return b;
  }
  function readout(parent, items) {
    var dl = el("dl", { "class": "cl-readout", role: "status", "aria-live": "polite", "aria-atomic": "true" }), map = {};
    items.forEach(function (it) {
      var d = el("div", {}), dd = el("dd", { "data-out": it[0] });
      d.appendChild(el("dt", {}, it[1])); d.appendChild(dd); dl.appendChild(d); map[it[0]] = dd;
    });
    parent.appendChild(dl);
    return function (values) { Object.keys(values).forEach(function (k) { map[k].textContent = values[k]; }); };
  }
  function range(a, b, step) { var o = [], v; for (v = a; v <= b + 1e-9; v += step) o.push(Math.round(v * 100) / 100); return o; }

  /* ---------- page 1: rectangles ---------- */
  function sums(root) {
    var stage = el("div", { "class": "cl-stage" }), controls = el("div", { "class": "cl-controls" });
    root.appendChild(stage);
    var plot = new Plot(stage, "Rectangles under the radial density of hydrogen; the numbers are listed below the plot");
    root.appendChild(controls);
    var rule = "mid", zoom;
    var group = el("fieldset", { "class": "cl-choice" });
    group.appendChild(el("legend", {}, "Height of each rectangle taken at the"));
    var name = "cl-rule-" + (++serial);
    [["left", "left edge"], ["mid", "midpoint"], ["right", "right edge"]].forEach(function (o) {
      var lab = el("label", {}), r = el("input", { type: "radio", name: name, value: o[0] });
      r.checked = o[0] === rule;
      r.addEventListener("change", function () { rule = o[0]; draw(); });
      lab.appendChild(r); lab.appendChild(document.createTextNode(" " + o[1])); group.appendChild(lab);
    });
    controls.appendChild(group);
    var n = slider(controls, "Number of slices n", 1, 200, 1, 10);
    var b = slider(controls, "Cutoff distance b (bohr)", 0.5, 10, 0.5, 10);
    var bar = el("div", { "class": "cl-buttons" });
    controls.appendChild(bar);
    button(bar, "Halve n", function () { n.set(Math.max(1, Math.floor(n.get() / 2))); draw(); });
    button(bar, "Double n", function () { n.set(2 * n.get()); draw(); });
    var zl = el("label", { "class": "cl-check" });
    zoom = el("input", { type: "checkbox" });
    zl.appendChild(zoom); zl.appendChild(document.createTextNode(" Stretch the axis to the cutoff"));
    bar.appendChild(zl);
    var show = readout(root, [["h", "Slice width b/n (bohr)"], ["sum", "Sum of the rectangles"], ["area", "Area from 0 to b"],
      ["err", "Sum minus area"], ["beyond", "Remaining beyond b, out of one electron"]]);
    function draw() {
      var k = Math.round(n.get()), end = b.get(), h = end / k, xmax = zoom.checked ? end : 10, i, x, y;
      var s = rule === "left" ? 0 : rule === "right" ? 1 : 0.5;
      n.show(String(k)); b.show(fmt(end, 1) + " bohr");
      var ticks = xmax > 5 ? range(0, xmax, xmax > 8 ? 2 : 1) : range(0, xmax, xmax > 2 ? 1 : xmax > 1 ? 0.5 : 0.25);
      plot.start(280, [0, xmax], [0, 0.6], ticks, [0, 0.2, 0.4, 0.6], "distance r from the proton (bohr)", "P(r), electrons per bohr");
      plot.svg.style.cursor = zoom.checked ? "default" : "";
      for (i = 0; i < k; i++) {
        x = i * h; y = P((i + s) * h);
        sv(plot.g, "rect", { "class": k > 80 ? "cl-bar cl-thin" : "cl-bar", x: plot.X(x), y: plot.Y(y), width: plot.X(x + h) - plot.X(x), height: Math.max(0, plot.Y(0) - plot.Y(y)) });
        if (k <= 40) plot.dot((i + s) * h, y, "cl-sample");
      }
      plot.curve(P, 0, xmax, "cl-curve");
      plot.line(end, 0, end, 0.6, "cl-mark");
      var total = riemann(end, k, rule);
      show({ h: fmt(h, 4), sum: fmt(total, 6), area: fmt(N(end), 7), err: fmt(total - N(end), 6), beyond: fmt(1 - N(end), 7) });
    }
    n.input.addEventListener("input", draw);
    b.input.addEventListener("input", draw);
    zoom.addEventListener("change", draw);
    plot.drag(function (v) { if (zoom.checked) return; b.set(Math.round(v * 2) / 2); draw(); });
    return draw;
  }

  /* ---------- page 2: secant and tangent ---------- */
  function slope(root) {
    var stage = el("div", { "class": "cl-stage" }), controls = el("div", { "class": "cl-controls" });
    root.appendChild(stage);
    var top = new Plot(stage, "Radial density with a secant line and the tangent line at the chosen distance");
    var low = new Plot(stage, "The slope of the radial density at every distance, with a dot at the chosen distance");
    root.appendChild(controls);
    var r = slider(controls, "Distance r (bohr)", 0, 5, 0.01, 0.5);
    var k = slider(controls, "Step h for the secant (right is smaller)", 0, 30, 1, 0);
    var bar = el("div", { "class": "cl-buttons" });
    controls.appendChild(bar);
    button(bar, "Go to r = 0.5", function () { r.set(0.5); draw(); });
    button(bar, "Go to r = 1", function () { r.set(1); draw(); });
    var show = readout(root, [["h", "Step h (bohr)"], ["p", "Height P(r)"], ["sec", "Secant slope (orange, dashed)"],
      ["tan", "Tangent slope P′(r) (violet)"], ["dir", "At this distance the curve is"]]);
    function draw() {
      var x = r.get(), h = k.get() === 3 ? 0.5 : Math.pow(10, -k.get() / 10), y = P(x), q = (P(x + h) - y) / h, m = dP(x);
      var hs = fmt(h, h >= 0.1 ? 3 : h >= 0.01 ? 4 : 5);
      r.show(fmt(x, 2) + " bohr"); k.show("h = " + hs);
      top.start(270, [0, 6], [0, 0.8], range(0, 6, 1), [0, 0.2, 0.4, 0.6, 0.8], "distance r (bohr)", "P(r)");
      top.curve(P, 0, 6, "cl-curve");
      top.line(x - 3, y - 3 * q, x + 3, y + 3 * q, "cl-secant");
      top.line(x - 0.8, y - 0.8 * m, x + 0.8, y + 0.8 * m, "cl-tangent");
      top.dot(x + h, P(x + h), "cl-dot2");
      top.dot(x, y, "cl-dot");
      low.start(210, [0, 6], [-0.5, 1], range(0, 6, 1), [-0.5, 0, 0.5, 1], "distance r (bohr)", "slope P′(r)");
      low.curve(dP, 0, 6, "cl-curve2");
      low.line(x, -0.5, x, 1, "cl-mark");
      low.dot(x, m, "cl-dot");
      var dir = Math.abs(m) < 5e-7 ? "level" : m > 0 ? "rising" : "falling";
      show({ h: hs, p: fmt(y, 6), sec: fmt(q, 6), tan: fmt(m, 6), dir: dir });
    }
    r.input.addEventListener("input", draw);
    k.input.addEventListener("input", draw);
    [top, low].forEach(function (p) { p.drag(function (v) { r.set(Math.round(v * 100) / 100); draw(); }); });
    return draw;
  }

  /* ---------- page 3: area and running total ---------- */
  function total(root) {
    var stage = el("div", { "class": "cl-stage" }), controls = el("div", { "class": "cl-controls" });
    root.appendChild(stage);
    var top = new Plot(stage, "Radial density with the area from the proton out to the chosen distance shaded");
    var low = new Plot(stage, "The running total of electrons within each distance, with a tangent line at the chosen distance");
    root.appendChild(controls);
    var r = slider(controls, "Distance r (bohr)", 0, 8, 0.01, 1);
    var bar = el("div", { "class": "cl-buttons" });
    controls.appendChild(bar);
    [["About half (r = 1.34)", 1.34], ["About nine tenths (r = 2.66)", 2.66], ["About ninety-nine hundredths (r = 4.20)", 4.2]].forEach(function (o) {
      button(bar, o[0], function () { r.set(o[1]); draw(); });
    });
    var show = readout(root, [["n", "Shaded area N(r): electrons within r"], ["p", "Height P(r), which is the slope of N"], ["out", "Electrons beyond r"]]);
    function draw() {
      var x = r.get(), y = N(x), m = P(x);
      r.show(fmt(x, 2) + " bohr");
      top.start(230, [0, 8], [0, 0.6], range(0, 8, 1), [0, 0.2, 0.4, 0.6], "distance r (bohr)", "P(r)");
      if (x > 0) top.area(P, 0, x, "cl-area");
      top.curve(P, 0, 8, "cl-curve");
      top.line(x, 0, x, m, "cl-tangent");
      top.dot(x, m, "cl-dot");
      low.start(230, [0, 8], [0, 1.2], range(0, 8, 1), [0, 0.5, 1], "distance r (bohr)", "N(r)");
      low.line(0, 1, 8, 1, "cl-mark");
      low.curve(N, 0, 8, "cl-curve2");
      low.line(x - 0.9, y - 0.9 * m, x + 0.9, y + 0.9 * m, "cl-tangent");
      low.dot(x, y, "cl-dot");
      show({ n: fmt(y, 6), p: fmt(m, 6), out: fmt(1 - y, 6) });
    }
    r.input.addEventListener("input", draw);
    [top, low].forEach(function (p) { p.drag(function (v) { r.set(Math.round(v * 100) / 100); draw(); }); });
    return draw;
  }

  var kinds = { sums: sums, slope: slope, total: total }, redraw = [];
  Array.prototype.forEach.call(document.querySelectorAll("[data-lab]"), function (root) {
    var make = kinds[root.getAttribute("data-lab")];
    if (!make) return;
    while (root.firstChild) root.removeChild(root.firstChild);
    root.classList.add("cl-on");
    var draw = make(root);
    draw();
    redraw.push(draw);
  });
  var lastWidth = window.innerWidth, queued = false;
  window.addEventListener("resize", function () {
    if (queued || window.innerWidth === lastWidth) return;
    queued = true;
    window.requestAnimationFrame(function () {
      queued = false;
      lastWidth = window.innerWidth;
      redraw.forEach(function (d) { d(); });
    });
  });
})();
