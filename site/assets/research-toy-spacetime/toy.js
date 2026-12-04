/* toy.js: the toy density model of toy/qtaim_toy.c in plain JavaScript, with its critical-point searches, and the
 * explorer of the page. A model, not a molecular calculation. MIT licence. */
(function (root) {
"use strict";

const I2 = [[0, 0], [1, 1], [2, 2], [0, 1], [0, 2], [1, 2]];
const S2 = [[0, 3, 4], [3, 1, 5], [4, 5, 2]];
const I3 = [[0, 0, 0], [1, 1, 1], [2, 2, 2], [0, 0, 1], [0, 0, 2], [0, 1, 1], [1, 1, 2], [0, 2, 2], [1, 2, 2], [0, 1, 2]];
const S3 = [[[0, 3, 4], [3, 5, 9], [4, 9, 7]], [[3, 5, 9], [5, 1, 6], [9, 6, 8]], [[4, 9, 7], [9, 6, 8], [7, 8, 2]]];
const NODE = 1, CUSP = 2, DEGEN = 4;
const EPS = 2.220446049250313e-16;

/* centre mass 0 stands for a clamped nucleus */
const reducedMass = (md, c) => md.center[c].M > 0 ? md.m * md.center[c].M / (md.m + md.center[c].M) : md.m;
const lengthOf = (md, c) => 1 / (reducedMass(md, c) * Math.abs(md.q) * md.center[c].Z);
const orbitalLength = (md, o) => { const a = lengthOf(md, o[0]) / o[3]; return (o[1] === 1 || o[1] === 2) ? 2 * a : a; };
const extent = md => Math.min(...md.orbital.map(o => orbitalLength(md, o)));
const longest = md => Math.max(...md.orbital.map(o => orbitalLength(md, o)));

function motion(c, t) {
  const s = Math.sin(c.omega * t + c.phase), co = Math.cos(c.omega * t + c.phase);
  return { R: [0, 1, 2].map(k => c.R0[k] + c.amp[k] * s), V: [0, 1, 2].map(k => c.amp[k] * c.omega * co),
           A: [0, 1, 2].map(k => -c.amp[k] * c.omega * c.omega * s) };
}

function radial(md, o, s) {
  const invA = o[3] / lengthOf(md, o[0]), kind = o[1];
  if (kind >= 3) {
    const al = invA * invA;
    let N = Math.pow(2 * al / Math.PI, 0.75);
    if (kind === 4) N *= 2 * Math.sqrt(al);
    const g = N * Math.exp(-al * s);
    return [g, -al * g, al * al * g];
  }
  const r = Math.sqrt(s);
  let h0, h1, h2;
  if (kind === 0) {
    const v = Math.sqrt(invA * invA * invA / Math.PI) * Math.exp(-invA * r);
    h0 = v; h1 = -invA * v; h2 = invA * invA * v;
  } else if (kind === 1) {
    const k = 0.5 * invA, e = Math.pow(invA, 1.5) / (4 * Math.sqrt(2 * Math.PI)) * Math.exp(-k * r);
    h0 = e * (2 - 2 * k * r); h1 = e * (-4 * k + 2 * k * k * r); h2 = e * (6 * k * k - 2 * k * k * k * r);
  } else {
    const k = 0.5 * invA, v = Math.pow(invA, 2.5) / (4 * Math.sqrt(2 * Math.PI)) * Math.exp(-k * r);
    h0 = v; h1 = -k * v; h2 = k * k * v;
  }
  const ir = 1 / r;
  return [h0, 0.5 * h1 * ir, 0.25 * (h2 - h1 * ir) * ir * ir];
}

/* value, gradient and Hessian of one function: [v, x, y, z, xx, yy, zz, xy, xz, yz] */
function orbital(md, o, d, s) {
  const g = radial(md, o, s), S = new Array(10);
  S[0] = g[0];
  for (let i = 0; i < 3; ++i) S[1 + i] = 2 * d[i] * g[1];
  for (let k = 0; k < 6; ++k) {
    const i = I2[k][0], j = I2[k][1];
    S[4 + k] = (i === j ? 2 * g[1] : 0) + 4 * d[i] * d[j] * g[2];
  }
  if (o[1] !== 2 && o[1] !== 4) return S;
  const a = o[2], P = d[a], O = new Array(10);
  O[0] = P * S[0];
  for (let i = 0; i < 3; ++i) O[1 + i] = (i === a ? S[0] : 0) + P * S[1 + i];
  for (let k = 0; k < 6; ++k) {
    const i = I2[k][0], j = I2[k][1];
    O[4 + k] = (i === a ? S[1 + j] : 0) + (j === a ? S[1 + i] : 0) + P * S[4 + k];
  }
  return O;
}

/* rho, gradient, Hessian and, with withTime, d/dt rho, d2/dt2 rho and d/dt grad */
function evaluate(md, x, t, withTime) {
  const mo = md.center.map(c => motion(c, t));
  const j = { rho: 0, g: [0, 0, 0], h: [0, 0, 0, 0, 0, 0], rt: 0, rtt: 0, gt: [0, 0, 0], absRho: 0,
              absH: [0, 0, 0, 0, 0, 0], absT: [0, 0, 0, 0, 0], atCusp: false };
  const aos = md.orbital.map(o => {
    const c = o[0], m = mo[c], ct = md.center[c];
    let d = [x[0] - m.R[0], x[1] - m.R[1], x[2] - m.R[2]];
    const b = o[1] < 3 ? ct.smooth : 0;
    let s = d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + b * b;
    if (o[1] < 3) {
      const f = 1e-10 * lengthOf(md, c) / o[3];
      if (s < f * f) { s = f * f; d = [f, 0, 0]; j.atCusp = true; }
    }
    const S = orbital(md, o, d, s), T = [0, 0, 0, 0];
    let tt = 0;
    if (withTime && ct.omega !== 0 && (ct.amp[0] || ct.amp[1] || ct.amp[2])) {
      const v = m.V;
      T[0] = -(v[0] * S[1] + v[1] * S[2] + v[2] * S[3]);
      for (let k = 0; k < 3; ++k) T[1 + k] = -(v[0] * S[4 + S2[0][k]] + v[1] * S[4 + S2[1][k]] + v[2] * S[4 + S2[2][k]]);
      tt = -(m.A[0] * S[1] + m.A[1] * S[2] + m.A[2] * S[3]);
      for (let p = 0; p < 3; ++p) for (let q = 0; q < 3; ++q) tt += v[p] * v[q] * S[4 + S2[p][q]];
    }
    return { S, T, tt };
  });
  const n = md.orbital.length;
  for (let g = 0; g < md.weight.length; ++g) {
    const w = md.weight[g];
    if (w === 0) continue;
    const C = new Array(n);
    for (let i = 0; i < n; ++i) C[i] = [0, 0, 0, 0, 0, 0];
    for (const mk of md.mode) {
      if (mk.g !== g) continue;
      const E = mk.E, co = Math.cos(E * t), si = Math.sin(E * t);
      for (const [i, re0, im0] of mk.c) {
        const re = re0 * co + im0 * si, im = im0 * co - re0 * si, c = C[i];
        c[0] += re; c[1] += im; c[2] += E * im; c[3] -= E * re; c[4] -= E * E * re; c[5] -= E * E * im;
      }
    }
    const pr = new Array(10).fill(0), pi = new Array(10).fill(0), qr = [0, 0, 0, 0], qi = [0, 0, 0, 0];
    const ab = new Array(10).fill(0), abt = [0, 0, 0, 0];
    let rr = 0, ri = 0, abtt = 0;
    for (let i = 0; i < n; ++i) {
      const c = C[i], a = aos[i];
      if (!(c[0] || c[1] || c[2] || c[3])) continue;
      const c0 = Math.abs(c[0]) + Math.abs(c[1]), c1 = Math.abs(c[2]) + Math.abs(c[3]);
      for (let k = 0; k < 10; ++k) { pr[k] += c[0] * a.S[k]; pi[k] += c[1] * a.S[k]; ab[k] += c0 * Math.abs(a.S[k]); }
      if (withTime) {
        for (let k = 0; k < 4; ++k) {
          qr[k] += c[2] * a.S[k] + c[0] * a.T[k]; qi[k] += c[3] * a.S[k] + c[1] * a.T[k];
          abt[k] += c1 * Math.abs(a.S[k]) + c0 * Math.abs(a.T[k]);
        }
        rr += c[4] * a.S[0] + 2 * c[2] * a.T[0] + c[0] * a.tt;
        ri += c[5] * a.S[0] + 2 * c[3] * a.T[0] + c[1] * a.tt;
        abtt += (Math.abs(c[4]) + Math.abs(c[5])) * Math.abs(a.S[0]) + 2 * c1 * Math.abs(a.T[0]) + c0 * Math.abs(a.tt);
      }
    }
    j.rho += w * (pr[0] * pr[0] + pi[0] * pi[0]);
    j.absRho += w * ab[0] * ab[0];
    for (let a = 0; a < 3; ++a) j.g[a] += 2 * w * (pr[0] * pr[1 + a] + pi[0] * pi[1 + a]);
    for (let k = 0; k < 6; ++k) {
      const a = 1 + I2[k][0], b = 1 + I2[k][1];
      j.h[k] += 2 * w * (pr[a] * pr[b] + pi[a] * pi[b] + pr[0] * pr[4 + k] + pi[0] * pi[4 + k]);
      j.absH[k] += 2 * w * (ab[a] * ab[b] + ab[0] * ab[4 + k]);
    }
    if (withTime) {
      j.rt += 2 * w * (pr[0] * qr[0] + pi[0] * qi[0]);
      j.absT[0] += 2 * w * ab[0] * abt[0];
      j.rtt += 2 * w * (qr[0] * qr[0] + qi[0] * qi[0] + pr[0] * rr + pi[0] * ri);
      j.absT[1] += 2 * w * (abt[0] * abt[0] + ab[0] * abtt);
      for (let a = 0; a < 3; ++a) {
        const k = 1 + a;
        j.gt[a] += 2 * w * (qr[0] * pr[k] + qi[0] * pi[k] + pr[0] * qr[k] + pi[0] * qi[k]);
        j.absT[2 + a] += 2 * w * (abt[0] * ab[k] + ab[0] * abt[k]);
      }
    }
  }
  return j;
}

function eig(n, Ain) {
  const A = Ain.slice(), U = new Array(n * n).fill(0);
  for (let i = 0; i < n; ++i) U[i * n + i] = 1;
  for (let sweep = 0; sweep < 60; ++sweep) {
    let off = 0, diag = 0;
    for (let p = 0; p < n; ++p) { diag += Math.abs(A[p * n + p]); for (let q = p + 1; q < n; ++q) off += Math.abs(A[p * n + q]); }
    if (off <= 1e-300 || off <= 1e-18 * diag) break;
    for (let p = 0; p < n; ++p) for (let q = p + 1; q < n; ++q) {
      const apq = A[p * n + q];
      if (apq === 0) continue;
      const th = (A[q * n + q] - A[p * n + p]) / (2 * apq);
      const tn = (th >= 0 ? 1 : -1) / (Math.abs(th) + Math.hypot(1, th)), c = 1 / Math.hypot(1, tn), s = tn * c;
      for (let k = 0; k < n; ++k) { const a = A[k * n + p], b = A[k * n + q]; A[k * n + p] = c * a - s * b; A[k * n + q] = s * a + c * b; }
      for (let k = 0; k < n; ++k) { const a = A[p * n + k], b = A[q * n + k]; A[p * n + k] = c * a - s * b; A[q * n + k] = s * a + c * b; }
      for (let k = 0; k < n; ++k) { const a = U[k * n + p], b = U[k * n + q]; U[k * n + p] = c * a - s * b; U[k * n + q] = s * a + c * b; }
    }
  }
  const order = [...Array(n).keys()].sort((a, b) => A[a * n + a] - A[b * n + b]);
  return { w: order.map(i => A[i * n + i]), V: [...Array(n * n).keys()].map(m => U[Math.floor(m / n) * n + order[m % n]]) };
}

function inertia(n, Ain, abs, rtol) {
  const E = abs.map(v => 64 * EPS * v), A = Ain.map((v, i) => Math.abs(v) <= E[i] ? 0 : v), D = new Array(n).fill(1);
  for (let it = 0; it < 12; ++it) {
    const f = D.map((d, i) => {
      let m = 0;
      for (let k = 0; k < n; ++k) m = Math.max(m, d * Math.max(Math.abs(A[i * n + k]), E[i * n + k]) * D[k]);
      return m > 0 ? 1 / Math.sqrt(m) : 1;
    });
    for (let i = 0; i < n; ++i) D[i] *= f[i];
  }
  const S = A.map((v, m) => D[Math.floor(m / n)] * v * D[m % n]), norm = Math.max(...S.map(Math.abs)), e = eig(n, S);
  let pos = 0, neg = 0;
  for (let m = 0; m < n; ++m) {
    let bound = 0;
    for (let i = 0; i < n; ++i) for (let k = 0; k < n; ++k) bound += Math.abs(e.V[i * n + m] * e.V[k * n + m]) * D[i] * E[i * n + k] * D[k];
    const thr = Math.max(bound, rtol * norm);
    if (e.w[m] > thr) ++pos; else if (e.w[m] < -thr) ++neg;
  }
  return [pos, neg];
}

function matrix(j, dim) {
  const H = new Array(dim * dim).fill(0), B = new Array(dim * dim).fill(0);
  for (let a = 0; a < 3; ++a) for (let b = 0; b < 3; ++b) { H[a * dim + b] = j.h[S2[a][b]]; B[a * dim + b] = j.absH[S2[a][b]]; }
  if (dim === 4) {
    for (let a = 0; a < 3; ++a) { H[4 * a + 3] = H[12 + a] = j.gt[a]; B[4 * a + 3] = B[12 + a] = j.absT[2 + a]; }
    H[15] = j.rtt; B[15] = j.absT[1];
  }
  return [H, B];
}

function energyScale(md) {
  const E = md.mode.map(m => m.E);
  return Math.max(Math.max(...E) - Math.min(...E), ...md.center.map(c => Math.abs(c.omega)));
}

function searchDefault(md) {
  const margin = 2.5 * longest(md), lo = [0, 1, 2].map(k => Math.min(...md.center.map(c => c.R0[k] - Math.abs(c.amp[k]))) - margin);
  const hi = [0, 1, 2].map(k => Math.max(...md.center.map(c => c.R0[k] + Math.abs(c.amp[k]))) + margin);
  const w = energyScale(md), l = extent(md);
  return { lo, hi, nGrid: 7, t0: 0, t1: w > 0 ? 2 * Math.PI / w : 1, rtol: 1e-7, floor: 1e-9 / (l * l * l) };
}

function classify(md, s, dim, x) {
  const j = evaluate(md, x, x[3], true), [H, B] = matrix(j, dim), [p, n] = inertia(dim, H, B, s.rtol);
  let flags = 0;
  if (j.rho <= 1e-18 * j.absRho && j.absRho >= s.floor) flags |= NODE;
  if (p + n < dim) flags |= DEGEN;
  return { x: x.slice(0, 3), t: x[3], rho: j.rho, rank: p + n, sig: p - n, flags, center: -1 };
}

function nearNucleus(md, t, x, tol) {
  return md.orbital.some(o => {
    if (o[1] >= 3 || md.center[o[0]].smooth > 0) return false;
    const R = motion(md.center[o[0]], t).R;
    return Math.hypot(x[0] - R[0], x[1] - R[1], x[2] - R[2]) < tol;
  });
}

function newton(md, s, dim, x) {
  const L = extent(md), W = energyScale(md), T = W > 0 ? 1 / W : 1, sc = [L, L, L, T];
  let prev = Infinity, small = 0;
  for (let it = 0; it < 40; ++it) {
    const j = evaluate(md, x, x[3], dim === 4);
    if (j.atCusp) return null;
    const H = matrix(j, dim)[0], g = [j.g[0], j.g[1], j.g[2], j.rt];
    let big = 0;
    for (let a = 0; a < dim; ++a) { g[a] *= sc[a]; for (let b = 0; b < dim; ++b) { H[a * dim + b] *= sc[a] * sc[b]; big = Math.max(big, Math.abs(H[a * dim + b])); } }
    if (!(big > 0)) return null;
    const e = eig(dim, H), step = [0, 0, 0, 0];
    for (let k = 0; k < dim; ++k) {
      if (Math.abs(e.w[k]) <= 1e-11 * big) continue;
      let p = 0;
      for (let a = 0; a < dim; ++a) p += e.V[a * dim + k] * g[a];
      for (let a = 0; a < dim; ++a) step[a] -= e.V[a * dim + k] * p / e.w[k];
    }
    let len = 0, gn = 0;
    for (let a = 0; a < dim; ++a) { len += step[a] * step[a]; gn += g[a] * g[a]; }
    len = Math.sqrt(len); gn = Math.sqrt(gn);
    const f = len > 0.35 ? 0.35 / len : 1;
    for (let a = 0; a < dim; ++a) x[a] += f * step[a] * sc[a];
    for (let k = 0; k < 3; ++k) if (!(x[k] >= s.lo[k] && x[k] <= s.hi[k])) return null;
    if (dim === 4 && (x[3] < s.t0 - (s.t1 - s.t0) || x[3] > s.t1 + (s.t1 - s.t0))) return null;
    if (len < 1e-9 && gn <= 1e-7 * big) {
      if (++small >= 2 || len < 1e-13 || len >= prev) return nearNucleus(md, x[3], x, 1e-6 * L) ? null : classify(md, s, dim, x);
    }
    prev = len;
  }
  return null;
}

function keep(md, s, dim, c, list, max) {
  if (!c || (!(c.flags & NODE) && c.rho < s.floor) || list.length >= max) return;
  const L = extent(md), W = energyScale(md);
  for (const o of list) {
    const tol = ((c.flags | o.flags) & DEGEN) ? 0.15 : 2e-5;
    if (Math.hypot(c.x[0] - o.x[0], c.x[1] - o.x[1], c.x[2] - o.x[2]) > tol * L) continue;
    if (dim === 4 && Math.abs(c.t - o.t) * (W > 0 ? W : 1) > tol) continue;
    return;
  }
  list.push(c);
}

function cuspKind(md, c, t) {
  if (md.center[c].smooth > 0 || !md.orbital.some(o => o[0] === c && o[1] < 2)) return null;
  const R = motion(md.center[c], t).R, e = 1e-6 * lengthOf(md, c), j0 = evaluate(md, R, t, false), gs = [0, 0, 0];
  let sum = 0;
  for (let k = 0; k < 3; ++k) {
    const x = R.slice();
    x[k] = R[k] + e; const p = evaluate(md, x, t, false).rho;
    x[k] = R[k] - e; const m = evaluate(md, x, t, false).rho;
    gs[k] = (p - m) / (2 * e); sum += (p + m - 2 * j0.rho) / (2 * e);
  }
  const slope = sum / 3, g = Math.hypot(...gs), scale = j0.absRho / lengthOf(md, c);
  if (!(Math.abs(slope) > 1e-4 * scale) || !(g < Math.abs(slope))) return null;
  return { x: R, t, rho: j0.rho, rank: 3, sig: slope < 0 ? -3 : 3, flags: CUSP, center: c };
}

function seeds(md, s, t, nGrid) {
  const R = md.center.map(c => motion(c, t).R), nc = R.length, out = [];
  for (let a = 0; a < nc; ++a) for (let b = a; b < nc; ++b) {
    for (const w of a === b ? [0.5] : [0.5, 0.15, 0.85]) out.push([0, 1, 2].map(k => w * R[a][k] + (1 - w) * R[b][k] + (a === b ? 0.05 * extent(md) : 0)));
  }
  for (let m = 1; m < (1 << nc); ++m) {
    const set = R.filter((r, a) => m & (1 << a));
    if (set.length > 2) out.push([0, 1, 2].map(k => set.reduce((u, r) => u + r[k], 0) / set.length));
  }
  const off = [0.4871, 0.5093, 0.4967];
  for (let iz = 0; iz < nGrid; ++iz) for (let iy = 0; iy < nGrid; ++iy) for (let ix = 0; ix < nGrid; ++ix) {
    out.push([ix, iy, iz].map((i, k) => s.lo[k] + (s.hi[k] - s.lo[k]) * (i + off[k]) / nGrid));
  }
  return out;
}

function findCPs(md, s, t, opt) {
  const o = opt || {}, list = [], max = 120;
  md.center.forEach((c, i) => { const q = cuspKind(md, i, t); if (q && q.rho >= s.floor) list.push(q); });
  for (const x of seeds(md, s, t, o.nGrid || s.nGrid)) keep(md, s, 3, newton(md, s, 3, [x[0], x[1], x[2], t]), list, max);
  const L = extent(md), dist = o.quick ? [0.08, 0.45] : [0.03, 0.2, 0.9];
  for (let i = 0; i < list.length && i < 60; ++i) {
    if (list[i].flags) continue;
    const e = eig(3, matrix(evaluate(md, list[i].x, t, false), 3)[0]);
    for (let a = 0; a < 3; ++a) for (const d of dist) for (const sign of [1, -1]) {
      keep(md, s, 3, newton(md, s, 3, [0, 1, 2].map(q => list[i].x[q] + sign * d * L * e.V[3 * q + a]).concat(t)), list, max);
    }
  }
  return list;
}

/* zeros of (grad rho, d rho/dt) seeded from the spatial points of one time sample */
function spacetimeFrom(md, s, slice, t, list) {
  for (const c of slice) {
    if (c.flags & CUSP) continue;
    const q = newton(md, s, 4, [c.x[0], c.x[1], c.x[2], t]);
    const span = s.t1 - s.t0;
    if (q && q.t >= s.t0 - 1e-9 * span && q.t < s.t1 - 1e-9 * span) keep(md, s, 4, q, list, 80);
  }
}

function poincareHopf(cps) {
  const c = [0, 0, 0, 0];
  for (const p of cps) {
    if (p.flags & DEGEN || (p.flags & CUSP && p.sig !== -3)) continue;
    ++c[(p.sig + 3) / 2];
  }
  return { counts: c, sum: c[0] - c[1] + c[2] - c[3] };
}

function unitGradient(md, x, t) {
  const j = evaluate(md, x, t, false), n = Math.hypot(...j.g);
  return { u: n > 0 ? j.g.map(v => v / n) : [0, 0, 0], rho: j.rho };
}

function ascend(md, t, x0, cps, path) {
  const L = extent(md), maxima = cps.map((c, i) => [c, i]).filter(([c]) => c.sig === -3 && !(c.flags & DEGEN));
  let x = x0.slice(), h = 0.15 * L, cur = unitGradient(md, x, t);
  for (let step = 0; step < 300; ++step) {
    let near = Infinity, found = -1;
    for (const [c, i] of maxima) { const d = Math.hypot(x[0] - c.x[0], x[1] - c.x[1], x[2] - c.x[2]); if (d < near) { near = d; found = i; } }
    if (near < 0.08 * L) { if (path) path.push(cps[found].x.slice()); return found; }
    const sl = Math.min(h, Math.max(0.5 * near, 0.02 * L));
    const m = unitGradient(md, x.map((v, k) => v + 0.5 * sl * cur.u[k]), t);
    const y = x.map((v, k) => v + sl * m.u[k]), ny = unitGradient(md, y, t);
    const turn = 1 - (ny.u[0] * cur.u[0] + ny.u[1] * cur.u[1] + ny.u[2] * cur.u[2]);
    if ((ny.rho < cur.rho || turn > 0.08) && sl > 1e-3 * L) { h = 0.5 * sl; continue; }
    if (ny.rho < cur.rho) return -1;
    x = y; cur = ny; if (path) path.push(x.slice());
    h = turn < 0.02 ? Math.min(1.7 * sl, 0.5 * Math.max(L, 0.2 * near)) : sl;
  }
  return -1;
}

function bondPaths(md, t, cps) {
  const L = extent(md), out = [];
  cps.forEach(c => {
    if (c.sig !== -1 || c.flags) return;
    const e = eig(3, matrix(evaluate(md, c.x, t, false), 3)[0]);
    for (const sign of [1, -1]) {
      const x = [0, 1, 2].map(k => c.x[k] + sign * 2e-3 * L * e.V[3 * k + 2]), path = [c.x.slice(), x.slice()];
      ascend(md, t, x, cps, path);
      out.push(path);
    }
  });
  return out;
}

const Toy = { evaluate, findCPs, searchDefault, spacetimeFrom, poincareHopf, ascend, bondPaths, newton, extent, lengthOf, motion, NODE, CUSP, DEGEN };
root.ToyModel = Toy;
if (typeof module !== "undefined" && module.exports) module.exports = Toy;
})(typeof window !== "undefined" ? window : globalThis);
