/* Rotatable 3D molecular graph of H2O. Draws only the polylines and surface meshes in mg-data.js
   (computed with libqtaim); this file does projection and painter's-order drawing, no physics. */
(function () {
  "use strict";
  var D = window.QTAIM_H2O_MG, cv = document.getElementById("mg3d");
  if (!D || !cv) return;
  var ctx = cv.getContext("2d"), H = D.window[0], Z0 = D.window[1], Z1 = D.window[2];
  var start = { az: 52, el: 20 };
  var m = /view=(-?[\d.]+),(-?[\d.]+)/.exec(location.hash);
  var view = m ? { az: +m[1], el: +m[2] } : { az: start.az, el: start.el };
  var zoom = 1, prims = [];
  var show = { M: true, P: true, S: true, G: true, C: true };

  function poly(group, pts, col, wd, alpha, dash) {
    for (var i = 1; i < pts.length; i++)
      prims.push({ g: group, v: [pts[i - 1], pts[i]], c: col, w: wd, a: alpha, d: dash && (i % 2 === 0) });
  }
  function face(group, v, fill, alpha) { prims.push({ g: group, v: v, f: fill, a: alpha }); }
  function planeTiles(kind) {
    var nu = 12, nz = 10, i, j;
    function p(u, z) { return kind === "M" ? [0, u, z] : [u, 0, z]; }
    for (i = 0; i < nu; i++) for (j = 0; j < nz; j++) {
      var u0 = -H + 2 * H * i / nu, u1 = -H + 2 * H * (i + 1) / nu;
      var z0 = Z0 + (Z1 - Z0) * j / nz, z1 = Z0 + (Z1 - Z0) * (j + 1) / nz;
      face([kind], [p(u0, z0), p(u1, z0), p(u1, z1), p(u0, z1)], kind === "M" ? "#7fa8dd" : "#b79be0", 0.09);
    }
    [[-H, Z0, H, Z0], [H, Z0, H, Z1], [H, Z1, -H, Z1], [-H, Z1, -H, Z0]].forEach(function (e) {
      var q = [], k;
      for (k = 0; k <= 12; k++) q.push(p(e[0] + (e[2] - e[0]) * k / 12, e[1] + (e[3] - e[1]) * k / 12));
      poly([kind], q, kind === "M" ? "#3b72c0" : "#7a55b8", 1, 0.8);
    });
    D.planes[kind].contours.forEach(function (c) { poly([kind, "C"], c[1], "#8795a6", c[0] === 0.001 ? 1.3 : 0.7, 0.75); });
    D.planes[kind].paths.forEach(function (q) { poly([kind, "G"], q, kind === "M" ? "#3b82d6" : "#9a6fe0", 0.8, 0.7); });
  }
  planeTiles("M"); planeTiles("P");
  D.sheets.forEach(function (s) {
    var n = s.length, j, k;
    for (j = 0; j < n; j++) for (k = 0; k + 1 < s[j].length; k++)
      face(["S"], [s[j][k], s[j][k + 1], s[(j + 1) % n][k + 1], s[(j + 1) % n][k]], "#d8574b", 0.2);
    for (j = 0; j < n; j += 4) poly(["S"], s[j], "#b8342a", 0.7, 0.55);
    poly(["S"], s.map(function (q) { return q[q.length - 1]; }).concat([s[0][s[0].length - 1]]), "#b8342a", 1.2, 0.8);
  });
  D.traces.forEach(function (q) { poly(["S"], q, "#e0291b", 2.6, 1); });
  D.bonds.forEach(function (q) { poly([], q, null, 3.6, 1); });
  D.bcp.forEach(function (p) { prims.push({ g: [], v: [p], r: 5, f: "#0d9a63", a: 1 }); });
  D.att.forEach(function (p, i) { prims.push({ g: [], v: [p], r: i ? 6 : 10, f: "#8257c9", a: 1, t: ["O", "H1", "H2"][i] }); });

  function draw() {
    var w = cv.clientWidth, h = Math.round(w * 0.74), r = window.devicePixelRatio || 1;
    if (cv.width !== Math.round(w * r) || cv.height !== Math.round(h * r)) {
      cv.width = Math.round(w * r); cv.height = Math.round(h * r); cv.style.height = h + "px";
    }
    ctx.setTransform(r, 0, 0, r, 0, 0);
    ctx.clearRect(0, 0, w, h);
    var a = view.az * Math.PI / 180, e = view.el * Math.PI / 180;
    var ca = Math.cos(a), sa = Math.sin(a), ce = Math.cos(e), se = Math.sin(e);
    var S = zoom * Math.min(w / 9.4, h / 7.2), zc = 0.5 * (Z0 + Z1);
    /* az = 90 deg looks down the +x axis at the molecular plane; el tilts toward a view from above */
    function proj(p) {
      var x = p[0], y = p[1], z = p[2] - zc;
      var sx = y * sa - x * ca, depth = x * sa + y * ca;
      return [w / 2 + S * sx, h / 2 - S * (z * ce - depth * se), depth * ce + z * se];
    }
    var fg = getComputedStyle(document.body).color;
    var list = [];
    prims.forEach(function (q) {
      if (!q.g.every(function (k) { return show[k]; })) return;
      var s = q.v.map(proj), d = 0;
      s.forEach(function (t) { d += t[2]; });
      d /= s.length;
      if (!q.f) d += 0.03;
      if (q.c === null || q.r) d += 0.06;
      list.push({ q: q, s: s, d: d });
    });
    list.sort(function (u, v) { return u.d - v.d; });
    list.forEach(function (it) {
      var q = it.q, s = it.s, i;
      if (q.d) return;
      ctx.globalAlpha = q.a;
      ctx.beginPath();
      if (q.r) {
        ctx.arc(s[0][0], s[0][1], q.r * zoom, 0, 2 * Math.PI);
        ctx.fillStyle = q.f; ctx.fill();
        if (q.t) { ctx.fillStyle = fg; ctx.font = "600 14px Inter, sans-serif"; ctx.fillText(q.t, s[0][0] + 11, s[0][1] - 8); }
        return;
      }
      ctx.moveTo(s[0][0], s[0][1]);
      for (i = 1; i < s.length; i++) ctx.lineTo(s[i][0], s[i][1]);
      if (q.f) { ctx.closePath(); ctx.fillStyle = q.f; ctx.fill(); }
      else { ctx.strokeStyle = q.c === null ? fg : q.c; ctx.lineWidth = q.w; ctx.lineCap = "round"; ctx.stroke(); }
    });
    ctx.globalAlpha = 1;
  }
  var drag = null;
  cv.addEventListener("pointerdown", function (ev) { drag = [ev.clientX, ev.clientY]; cv.setPointerCapture(ev.pointerId); });
  cv.addEventListener("pointerup", function () { drag = null; });
  cv.addEventListener("pointercancel", function () { drag = null; });
  cv.addEventListener("pointermove", function (ev) {
    if (!drag) return;
    view.az -= (ev.clientX - drag[0]) * 0.5;
    view.el = Math.max(-89, Math.min(89, view.el + (ev.clientY - drag[1]) * 0.5));
    drag = [ev.clientX, ev.clientY]; draw();
  });
  cv.addEventListener("wheel", function (ev) {
    ev.preventDefault(); zoom = Math.max(0.5, Math.min(3, zoom * Math.exp(-ev.deltaY * 0.001))); draw();
  }, { passive: false });
  cv.addEventListener("keydown", function (ev) {
    var k = { ArrowLeft: [8, 0], ArrowRight: [-8, 0], ArrowUp: [0, 8], ArrowDown: [0, -8] }[ev.key];
    if (!k) return;
    ev.preventDefault(); view.az += k[0]; view.el = Math.max(-89, Math.min(89, view.el + k[1])); draw();
  });
  Array.prototype.forEach.call(document.querySelectorAll("[data-mg]"), function (b) {
    b.addEventListener("change", function () { show[b.getAttribute("data-mg")] = b.checked; draw(); });
  });
  Array.prototype.forEach.call(document.querySelectorAll("[data-mgview]"), function (b) {
    b.addEventListener("click", function () {
      var v = b.getAttribute("data-mgview").split(","); view = { az: +v[0], el: +v[1] }; zoom = 1; draw();
    });
  });
  window.addEventListener("resize", draw);
  draw();
})();
