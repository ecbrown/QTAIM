/* Rotatable molecular graphs on a 2D canvas. The scene files beside this one hold critical points, gradient paths,
   interatomic surfaces and density contours computed from Hartree-Fock wavefunctions; this file only decodes,
   projects and draws them. Each element with data-qgraph gets its own independent viewer. */
(function () {
  "use strict";
  var EL = { C: ["#8c96a3", "#2c333d"], H: ["#ffffff", "#8e9aa8"], O: ["#ff8a7a", "#9c2418"] };
  var CP = { bond: ["#7ff0bd", "#067a4d"], ring: ["#ffd48a", "#b3660a"], cage: ["#d7b8ff", "#6430b8"] };
  var LAYERS = [["points", "Critical points"], ["curves", "Gradient curves"], ["surfXH", "Surfaces around H"], ["surfCC", "Surfaces between C"], ["labels", "Labels"]];
  var reduce = window.matchMedia ? window.matchMedia("(prefers-reduced-motion: reduce)") : { matches: true };

  function decode(a, s) {
    var out = [], x = 0, y = 0, z = 0, i;
    for (i = 0; i < a.length; i += 3) { x += a[i]; y += a[i + 1]; z += a[i + 2]; out.push([x / s, y / s, z / s]); }
    return out;
  }
  function el(tag, cls, text) {
    var e = document.createElement(tag);
    if (cls) e.className = cls;
    if (text) e.textContent = text;
    return e;
  }

  function Viewer(root) {
    var D = window.QTAIM_GRAPHS && window.QTAIM_GRAPHS[root.getAttribute("data-qgraph")];
    var cv = document.createElement("canvas");
    if (!D || !cv.getContext) return;
    var ctx = cv.getContext("2d"), sc = D.scale;
    var opt = (root.getAttribute("data-layers") || "points,curves,surfaces").split(",");
    var show = {};
    var hasCC = D.sheets.some(function (s) { return s.t === "CC"; });
    var layers = LAYERS.filter(function (l) { return l[0] !== "surfCC" || hasCC; });
    LAYERS.forEach(function (l) { show[l[0]] = opt.indexOf(l[0]) >= 0; });
    D.planes.forEach(function (p) { show["plane-" + p.id] = opt.indexOf("plane-" + p.id) >= 0; });
    var def = (root.getAttribute("data-view") || "24,18").split(",").map(Number);
    var hm = /view=(-?[\d.]+),(-?[\d.]+)/.exec(location.hash);
    var lm = /layers=([A-Za-z0-9,-]+)/.exec(location.hash);
    if (lm) Object.keys(show).forEach(function (k) { show[k] = lm[1].split(",").indexOf(k) >= 0; });
    var zoom0 = +(root.getAttribute("data-zoom") || 1);
    var az = hm ? +hm[1] : def[0], tilt = hm ? +hm[2] : def[1], zoom = zoom0, picked = null;
    var spinning = !hm && !reduce.matches, visible = true, last = 0, queued = false, screenCps = [];

    var centre = [0, 0, 0];
    D.nuclei.forEach(function (n) { n.p.forEach(function (v, k) { centre[k] += v / D.nuclei.length; }); });
    var extent = D.extent;

    var prims = [];
    function line(layer, pts, style) {
      for (var i = 1; i < pts.length; i++) prims.push({ l: layer, v: [pts[i - 1], pts[i]], s: style, f: i / pts.length, end: i === pts.length - 1 });
    }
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
    D.curves.forEach(function (c) { line("curves", decode(c.p, sc), "curve" + c.el); });
    D.sheets.forEach(function (s) {
      var rays = s.r.map(function (r) { return decode(r, sc); }), n = rays.length, j, k;
      for (j = 0; j < n; j++) {
        var a = rays[j], b = rays[(j + 1) % n];
        for (k = 0; k + 1 < a.length; k++) prims.push({ l: "surf" + s.t, v: [a[k], a[k + 1], b[k + 1], b[k]], s: "sheet" + s.t });
        if (j % 4 === 0) line("surf" + s.t, a, "rib" + s.t);
      }
      line("surf" + s.t, rays.concat([rays[0]]).map(function (r) { return r[r.length - 1]; }), "rim" + s.t);
    });
    D.planes.forEach(function (p) {
      var key = "plane-" + p.id, q = p.quad, n = 9, i, j;
      function at(u, v) {
        return [0, 1, 2].map(function (k) {
          return (1 - u) * (1 - v) * q[0][k] + u * (1 - v) * q[1][k] + u * v * q[2][k] + (1 - u) * v * q[3][k];
        });
      }
      for (i = 0; i < n; i++) for (j = 0; j < n; j++)
        prims.push({ l: key, v: [at(i / n, j / n), at((i + 1) / n, j / n), at((i + 1) / n, (j + 1) / n), at(i / n, (j + 1) / n)], s: "pane" });
      [[0, 0, 1, 0], [1, 0, 1, 1], [1, 1, 0, 1], [0, 1, 0, 0]].forEach(function (e) {
        var pts = [], k;
        for (k = 0; k <= n; k++) pts.push(at(e[0] + (e[2] - e[0]) * k / n, e[1] + (e[3] - e[1]) * k / n));
        line(key, pts, "frame");
      });
      p.contours.forEach(function (c) { line(key, decode(c[1], sc), c[0] === 0.001 ? "outer" : "contour"); });
      p.paths.forEach(function (c) { line(key, decode(c, sc), "inplane"); });
      p.seps.forEach(function (c) { line(key, decode(c, sc), "sep"); });
    });
    D.cps.forEach(function (c) { prims.push({ l: c.k === "max" ? null : "points", v: [c.p], s: "cp", cp: c }); });

    /* ---------- page elements ---------- */
    var fallback = root.querySelector(".qg-fallback");
    var stage = el("div", "qg-stage");
    cv.tabIndex = 0;
    cv.setAttribute("role", "img");
    cv.setAttribute("aria-label", root.getAttribute("data-label") + ". Drag, or use the arrow keys, to rotate; plus and minus zoom; 0 resets.");
    var readout = el("div", "qg-readout", D.summary + " Point at or tap a critical point to read its values.");
    readout.setAttribute("aria-live", "polite");
    var bar = el("div", "qg-bar");
    function toggle(key, text) {
      var lab = el("label", "qg-chip"), box = document.createElement("input");
      box.type = "checkbox"; box.checked = show[key];
      box.addEventListener("change", function () { show[key] = box.checked; if (box.checked && key.indexOf("plane-") === 0) lastPlane = key.slice(6); ask(); });
      lab.appendChild(box); lab.appendChild(document.createTextNode(text)); bar.appendChild(lab);
    }
    layers.forEach(function (l) { toggle(l[0], l[1]); });
    D.planes.forEach(function (p) { toggle("plane-" + p.id, "Slice: " + p.title); });
    function button(text, fn) { var b = el("button", "qg-chip", text); b.type = "button"; b.addEventListener("click", fn); bar.appendChild(b); return b; }
    var lastPlane = D.planes[0].id;
    var spinBtn = button("", function () { spinning = !spinning; label(); ask(); });
    function label() { spinBtn.textContent = spinning ? "Stop turning" : "Turn"; spinBtn.setAttribute("aria-pressed", spinning ? "true" : "false"); }
    label();
    button("Tilt up", function () { rotate(0, 10); });
    button("Tilt down", function () { rotate(0, -10); });
    button("Zoom in", function () { setZoom(zoom * 1.2); });
    button("Zoom out", function () { setZoom(zoom / 1.2); });
    button("Face the slice", function () {
      var p = D.planes.filter(function (x) { return x.id === lastPlane; })[0];
      var q = p.quad, a = [0, 1, 2].map(function (k) { return q[1][k] - q[0][k]; }), b = [0, 1, 2].map(function (k) { return q[3][k] - q[0][k]; });
      var n = [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]];
      var m = Math.hypot(n[0], n[1], n[2]), s = (n[0] + n[1] * 0.3 + n[2] * 0.1) < 0 ? -1 : 1;
      tilt = Math.asin(s * n[2] / m) * 180 / Math.PI; az = Math.atan2(s * n[1], s * n[0]) * 180 / Math.PI;
      show["plane-" + p.id] = true;
      Array.prototype.forEach.call(bar.querySelectorAll("label"), function (l) { if (l.textContent === "Slice: " + p.title) l.firstChild.checked = true; });
      stop(); ask();
    });
    button("Reset", function () { az = def[0]; tilt = def[1]; zoom = zoom0; picked = null; stop(); ask(); });
    stage.appendChild(cv);
    root.insertBefore(stage, root.firstChild);
    stage.appendChild(readout);
    root.insertBefore(bar, stage.nextSibling);
    if (fallback) fallback.hidden = true;

    function stop() { spinning = false; label(); }
    function setZoom(z) { zoom = Math.max(0.5, Math.min(4, z)); stop(); ask(); }
    function rotate(dx, dy) { az += dx; tilt = Math.max(-90, Math.min(90, tilt + dy)); stop(); ask(); }

    /* ---------- drawing ---------- */
    var theme = {};
    function readTheme() {
      var s = getComputedStyle(root);
      function v(n, d) { return s.getPropertyValue(n).trim() || d; }
      theme = { fg: v("--fg", "#18202a"), muted: v("--muted", "#56626e"), surface: v("--surface", "#ffffff"), cm: v("--cm", "#2459a6"),
        atom: v("--atom", "#6a3fb0"), charge: v("--charge", "#b8342a"), diff: v("--diff", "#0d7a83"), target: v("--target", "#b3680d") };
    }
    var sprites = {};
    function sprite(c1, c2) {
      var k = c1 + c2;
      if (!sprites[k]) {
        var s = document.createElement("canvas"); s.width = s.height = 64;
        var g = s.getContext("2d"), gr = g.createRadialGradient(23, 21, 2, 32, 32, 31);
        gr.addColorStop(0, c1); gr.addColorStop(1, c2);
        g.fillStyle = gr; g.beginPath(); g.arc(32, 32, 31, 0, 2 * Math.PI); g.fill();
        sprites[k] = s;
      }
      return sprites[k];
    }
    function draw() {
      var w = cv.clientWidth, h = Math.round(Math.min(w * 0.92, 520)), r = Math.min(2, window.devicePixelRatio || 1);
      if (!w) return;
      if (cv.width !== Math.round(w * r) || cv.height !== Math.round(h * r)) { cv.width = Math.round(w * r); cv.height = Math.round(h * r); cv.style.height = h + "px"; }
      ctx.setTransform(r, 0, 0, r, 0, 0);
      ctx.clearRect(0, 0, w, h);
      var A = az * Math.PI / 180, E = tilt * Math.PI / 180, ca = Math.cos(A), sa = Math.sin(A), ce = Math.cos(E), se = Math.sin(E);
      var S = zoom * Math.min(w, h) / (2 * extent), far = 22;
      function proj(p) {
        var x = p[0] - centre[0], y = p[1] - centre[1], z = p[2] - centre[2];
        var u = -x * sa + y * ca, d = x * ca + y * sa;
        var up = z * ce - d * se, dep = d * ce + z * se, f = far / (far - dep);
        return [w / 2 + S * u * f, h / 2 - S * up * f, dep, f];
      }
      var list = [];
      prims.forEach(function (q) {
        if (q.l && !show[q.l]) return;
        var s = q.v.map(proj), d = 0, i;
        for (i = 0; i < s.length; i++) d += s[i][2];
        d /= s.length;
        if (q.cp) d += q.cp.k === "max" ? 0.3 : 0.2;
        else if (q.s === "bond") d += 0.05;
        else if (s.length === 2) d += 0.012;
        list.push([d, q, s]);
      });
      list.sort(function (a, b) { return a[0] - b[0]; });
      var unit = Math.max(0.68, Math.min(1.35, S / 60));
      screenCps = [];
      ctx.lineCap = "round"; ctx.lineJoin = "round";
      list.forEach(function (it) {
        var q = it[1], s = it[2], near = Math.max(0, Math.min(1, 0.5 + it[0] / (2 * extent)));
        if (q.cp) {
          var c = q.cp, isMax = c.k === "max";
          var col = isMax ? EL[c.el] : CP[c.k];
          var rad = (isMax ? { C: 12, H: 8.5, O: 15 }[c.el] : 6) * unit * s[0][3];
          if (isMax && !show.points) rad *= 0.8;
          ctx.globalAlpha = 1;
          ctx.drawImage(sprite(col[0], col[1]), s[0][0] - rad, s[0][1] - rad, 2 * rad, 2 * rad);
          screenCps.push([s[0][0], s[0][1], Math.max(rad, 9), c, it[0]]);
          return;
        }
        ctx.beginPath(); ctx.moveTo(s[0][0], s[0][1]);
        for (var i = 1; i < s.length; i++) ctx.lineTo(s[i][0], s[i][1]);
        var k = q.s;
        if (s.length > 2) {
          ctx.closePath();
          if (k === "pane") { ctx.fillStyle = theme.cm; ctx.globalAlpha = 0.045; }
          else {
            var ax = s[1][0] - s[0][0], ay = s[1][1] - s[0][1], bx = s[3][0] - s[0][0], by = s[3][1] - s[0][1];
            var flat = Math.min(1, Math.abs(ax * by - ay * bx) / (Math.hypot(ax, ay) * Math.hypot(bx, by) + 1e-6));
            ctx.fillStyle = k === "sheetCC" ? theme.atom : theme.diff; ctx.globalAlpha = 0.055 + 0.11 * (1 - flat);
          }
          ctx.fill(); return;
        }
        if (k === "bond") {
          ctx.globalAlpha = 1;
          ctx.strokeStyle = theme.surface; ctx.lineWidth = 7.4 * unit * s[0][3]; ctx.lineCap = "butt"; ctx.stroke(); ctx.lineCap = "round";
          ctx.strokeStyle = theme.fg; ctx.lineWidth = 3.9 * unit * s[0][3]; ctx.stroke(); return;
        }
        var color = theme.muted, width = 0.8, alpha = 0.5;
        if (k.indexOf("curve") === 0) {
          color = k === "curveH" ? theme.diff : k === "curveO" ? theme.charge : theme.cm;
          width = 0.95; alpha = (0.18 + 0.62 * near) * (1 - 0.7 * q.f * q.f);
        } else if (k.indexOf("rib") === 0) { color = k === "ribCC" ? theme.atom : theme.diff; width = 0.7; alpha = 0.18 + 0.35 * near; }
        else if (k.indexOf("rim") === 0) { color = k === "rimCC" ? theme.atom : theme.diff; width = 1.2; alpha = 0.7; }
        else if (k === "frame") { color = theme.cm; width = 1; alpha = 0.45; }
        else if (k === "contour") { color = theme.muted; width = 0.85; alpha = 0.8; }
        else if (k === "outer") { color = theme.fg; width = 1.25; alpha = 0.8; }
        else if (k === "inplane") { color = theme.cm; width = 0.9; alpha = 0.62; }
        else if (k === "sep") { color = theme.charge; width = 1.7; alpha = 0.95; }
        ctx.strokeStyle = color; ctx.lineWidth = width * unit; ctx.globalAlpha = alpha; ctx.stroke();
      });
      ctx.globalAlpha = 1;
      screenCps.forEach(function (t) {
        if (t[3] !== picked) return;
        ctx.beginPath(); ctx.arc(t[0], t[1], t[2] + 3, 0, 2 * Math.PI);
        ctx.lineWidth = 2.5; ctx.strokeStyle = theme.cm; ctx.stroke();
      });
      ctx.font = "600 " + (w < 450 ? 10 : Math.round(11 + 2 * unit)) + "px Inter, system-ui, sans-serif";
      ctx.textBaseline = "middle";
      screenCps.forEach(function (t) {
        var c = t[3];
        if (!(show.labels || (c.k === "max" && c.el !== "H"))) return;
        if (c.k !== "max" && !show.points) return;
        ctx.lineWidth = 3.5; ctx.strokeStyle = theme.surface; ctx.fillStyle = theme.fg;
        ctx.strokeText(c.id, t[0] + t[2] * 0.8, t[1] - t[2] * 0.8);
        ctx.fillText(c.id, t[0] + t[2] * 0.8, t[1] - t[2] * 0.8);
      });
    }
    function tick(now) {
      queued = false;
      if (spinning && visible) { if (last) az += Math.min(50, now - last) * 0.008; last = now; }
      else last = 0;
      draw();
      if (spinning && visible) ask();
    }
    function ask() { if (!queued) { queued = true; window.requestAnimationFrame(tick); } }

    /* ---------- input ---------- */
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
    cv.addEventListener("wheel", function (ev) {
      if (!ev.ctrlKey) return;
      ev.preventDefault(); setZoom(zoom * Math.exp(-ev.deltaY * 0.0012));
    }, { passive: false });
    cv.addEventListener("keydown", function (ev) {
      var m = { ArrowLeft: [7, 0], ArrowRight: [-7, 0], ArrowUp: [0, -7], ArrowDown: [0, 7] }[ev.key];
      if (m) rotate(m[0], m[1]);
      else if (ev.key === "+" || ev.key === "=") setZoom(zoom * 1.2);
      else if (ev.key === "-") setZoom(zoom / 1.2);
      else if (ev.key === "0") { az = def[0]; tilt = def[1]; zoom = zoom0; picked = null; stop(); ask(); }
      else return;
      ev.preventDefault();
    });
    function retheme() { readTheme(); ask(); }
    if (window.matchMedia) {
      var dark = window.matchMedia("(prefers-color-scheme: dark)");
      if (dark.addEventListener) dark.addEventListener("change", retheme);
    }
    if (window.MutationObserver) new MutationObserver(retheme).observe(document.documentElement, { attributes: true, attributeFilter: ["data-theme", "class", "style"] });
    if (window.IntersectionObserver) new IntersectionObserver(function (e) { visible = e[0].isIntersecting; if (visible) ask(); }).observe(cv);
    if (window.ResizeObserver) new ResizeObserver(ask).observe(stage); else window.addEventListener("resize", ask);
    readTheme(); draw(); ask();
  }
  Array.prototype.forEach.call(document.querySelectorAll("[data-qgraph]"), Viewer);
})();
