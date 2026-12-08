/* scene-render.js: the web back end of rfwb's neutral scene (spec/scene-format.md).
 *
 * resolve(scene, viewId, param) turns a scene's objects into drawable primitives in the view's coordinates:
 * polylines, polygons, points and arrows. The derived constructions are computed here, independently of the
 * Python back end (tools/research/scene.py):
 *   - a quadric (4x4 matrix) cut by the meridian half-plane, solved for s at each t, never via eigenvectors;
 *   - the region between two meridian curves (the crescent);
 *   - a magnified shift (a line from a base point toward its target, scaled by `magnify`);
 *   - a weighted point (x, y, z, w) placed at (x, y, z)/w, or drawn as a direction when w = 0.
 * Both back ends resolve the same file; tools/research/scene.py compares the results (the agreement test).
 * Runs in a browser (window.RfwbScene) and under node (module.exports).
 */
(function (root) {
  "use strict";

  function meridianMap(frame) {
    // X = o + t u + s v; P is 4x3, mapping (t, s, 1) to homogeneous (x, y, z, 1)
    const o = frame.origin, u = frame.axis, v = frame.normal;
    return [[u[0], v[0], o[0]], [u[1], v[1], o[1]], [u[2], v[2], o[2]], [0, 0, 1]];
  }

  function toMeridian(frame, x) {
    const d = [x[0] - frame.origin[0], x[1] - frame.origin[1], x[2] - frame.origin[2]];
    const t = d[0] * frame.axis[0] + d[1] * frame.axis[1] + d[2] * frame.axis[2];
    const s = d[0] * frame.normal[0] + d[1] * frame.normal[1] + d[2] * frame.normal[2];
    return [t, s];
  }

  function quadricMeridian(Q, frame, tValues) {
    const P = meridianMap(frame);
    // M = P^T Q P (3x3)
    const QP = Q.map(row => [0, 1, 2].map(j => row.reduce((acc, q, k) => acc + q * P[k][j], 0)));
    const M = [0, 1, 2].map(i => [0, 1, 2].map(j => P.reduce((acc, row, k) => acc + row[i] * QP[k][j], 0)));
    const out = [];
    for (const t of tValues) {
      const a = M[1][1], b = 2 * (M[0][1] * t + M[1][2]), c = M[0][0] * t * t + 2 * M[0][2] * t + M[2][2];
      const disc = b * b - 4 * a * c;
      if (disc < 0 || a === 0) continue;
      const r1 = (-b + Math.sqrt(disc)) / (2 * a), r2 = (-b - Math.sqrt(disc)) / (2 * a);
      const s = Math.max(r1, r2);
      if (s >= 0) out.push([t, s]);
    }
    return out;
  }

  function linspace(a, b, n) { const r = []; for (let i = 0; i < n; i++) r.push(a + (b - a) * i / (n - 1)); return r; }

  function matches(obj, param) {
    if (!obj.param) return true;
    return Object.entries(obj.param).every(([k, v]) => param[k] === v);
  }

  function resolve(scene, viewId, param) {
    const view = scene.views.find(v => v.id === viewId);
    const frame = scene.frame;
    const byId = Object.fromEntries(scene.objects.map(o => [o.id, o]));
    const prims = [];
    for (const obj of scene.objects) {
      if (!view.layers.includes(obj.layer) || !matches(obj, param)) continue;
      const base = { id: obj.id, role: obj.role, layer: obj.layer, label: obj.label || null };
      if (obj.type === "point") {
        const w = obj.pga[3];
        prims.push(Object.assign(base, { kind: "point", at: toMeridian(frame, [obj.pga[0] / w, obj.pga[1] / w, obj.pga[2] / w]) }));
      } else if (obj.type === "weighted-point") {
        const w = obj.pga[3];
        if (Math.abs(w) < 1e-12) prims.push(Object.assign(base, { kind: "direction", dir: toMeridian({ origin: [0, 0, 0], axis: frame.axis, normal: frame.normal }, obj.pga.slice(0, 3)), weight: w }));
        else prims.push(Object.assign(base, { kind: "point", at: toMeridian(frame, [obj.pga[0] / w, obj.pga[1] / w, obj.pga[2] / w]), weight: w }));
      } else if (obj.type === "meridian-curve") {
        prims.push(Object.assign(base, { kind: "polyline", points: obj.points_ts }));
      } else if (obj.type === "quadric") {
        const d = obj.draw;
        const c = toMeridian(frame, d.centre);
        prims.push(Object.assign(base, { kind: "polyline", points: quadricMeridian(obj.matrix, frame, linspace(c[0] - d.half_width, c[0] + d.half_width, d.samples)) }));
      } else if (obj.type === "region-between") {
        const a = byId[obj.curves[0]].points_ts, b = byId[obj.curves[1]].points_ts;
        const n = Math.min(a.length, b.length, obj.max_points || 1e9);
        prims.push(Object.assign(base, { kind: "polygon", points: a.slice(0, n).concat(b.slice(0, n).reverse()) }));
      } else if (obj.type === "shift") {
        const p = toMeridian(frame, obj.from), q = toMeridian(frame, obj.to), k = obj.magnify;
        prims.push(Object.assign(base, { kind: "arrow", from: p, to: [p[0] + k * (q[0] - p[0]), p[1] + k * (q[1] - p[1])], magnify: k }));
      } else if (obj.type === "field-arrow") {
        const p = toMeridian(frame, obj.at);
        prims.push(Object.assign(base, { kind: "arrow", from: p, to: [p[0] + obj.length * Math.sign(obj.value || 0), p[1]], value: obj.value }));
      }
    }
    return prims;
  }

  const api = { resolve, quadricMeridian, toMeridian, linspace };
  if (typeof module !== "undefined" && module.exports) module.exports = api;
  else root.RfwbScene = api;
})(typeof window !== "undefined" ? window : this);
