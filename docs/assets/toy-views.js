/* toy-views.js: drawing helpers for the exact toy pages (spec/approach.md §2.1, toys beside the terms).
 *
 *   ToyViews.graph1d(host, d, opts)   the one-dimensional molecular graph: V(x) with the classically forbidden
 *                                     regions, rho(x), its attractors (maxima), its boundary points (minima with
 *                                     rho > 0: zero flux, the 1D bond points), nodes (rho = 0), walls and nuclei,
 *                                     the bond path coloured by subsystem, and each subsystem's population
 *   ToyViews.lchem(host, avail)       the terms of L_chem, with the ones this toy's dimension cannot carry greyed out
 *   ToyViews.eq(tex), ToyViews.fill(id, head, parts)   KaTeX (MathML) equations, as on the H2+/HD+ pages
 *
 * Plots use RfwbViews.mini (rfwb-views.js). Colours are the page's CSS tokens.
 */
(function (root) {
  "use strict";
  const V = root.RfwbViews;
  const el = V.el, text = V.text, rich = V.rich;
  const SUB = ["var(--atom)", "var(--cm)", "var(--target)", "var(--diff)", "var(--charge)", "var(--iso2)"];

  function eq(tex) {
    const d = document.createElement("div"); d.className = "eq";
    if (root.katex) {
      try { d.innerHTML = katex.renderToString(tex, { output: "mathml", displayMode: true, throwOnError: false })
        .replace(/<mi mathvariant="script"([^>]*)>L<\/mi>/g, '<mi mathvariant="normal"$1>ℒ</mi>'); return d; } catch (e) { /* show the source */ }
    }
    d.classList.add("raw"); d.textContent = tex; return d;
  }
  function fill(id, head, parts) {
    const box = document.getElementById(id); box.innerHTML = "";
    const h = document.createElement("div"); h.className = "ch"; h.innerHTML = head; box.appendChild(h);
    for (const part of parts) box.appendChild(typeof part === "object" ? eq(part.tex) : Object.assign(document.createElement("p"), { innerHTML: part }));
  }

  /* d = {x, rho, V, E, cps: [{x, kind, rho}], walls, nuclei, nodes, pops, xlo, xhi, vlo, vhi, rhoLabel, vLabel} */
  function graph1d(host, d, opts = {}) {
    const W = opts.width || 560, H = opts.height || 300, padL = 14, padR = 14, top1 = 22, h1 = 92, top2 = 140, h2 = 96, yAxis = top2 + h2 + 18;
    const xlo = d.xlo ?? Math.min(...d.x), xhi = d.xhi ?? Math.max(...d.x);
    const X = x => padL + (x - xlo) / (xhi - xlo) * (W - padL - padR);
    const svg = el("svg", { viewBox: `0 0 ${W} ${H}`, role: "img", "aria-label": opts.aria || "One-dimensional molecular graph: potential, density, attractors and boundary points" });
    // the potential and the energy, with the classically forbidden regions shaded
    if (d.V) {
      const vs = d.V.filter(Number.isFinite), vlo = d.vlo ?? Math.min(...vs, d.E ?? Infinity), vhi = d.vhi ?? Math.max(...vs);
      const YV = v => top1 + h1 - (Math.min(Math.max(v, vlo), vhi) - vlo) / ((vhi - vlo) || 1) * h1;
      if (Number.isFinite(d.E)) {
        let start = null;
        d.x.forEach((x, i) => {
          const f = d.V[i] > d.E;
          if (f && start === null) start = x;
          if ((!f || i === d.x.length - 1) && start !== null) {
            el("rect", { x: X(start), y: top1 - 4, width: Math.max(1, X(x) - X(start)), height: yAxis - top1 + 4, fill: "var(--chip)", "fill-opacity": 0.75 }, svg);
            start = null;
          }
        });
      }
      el("path", { d: "M" + d.x.map((x, i) => `${X(x).toFixed(1)} ${YV(d.V[i]).toFixed(1)}`).join(" L"), fill: "none", stroke: "var(--muted)", "stroke-width": 1.6 }, svg);
      if (Number.isFinite(d.E)) {
        el("line", { x1: padL, y1: YV(d.E), x2: W - padR, y2: YV(d.E), stroke: "var(--target)", "stroke-width": 1.4, "stroke-dasharray": "5 3" }, svg);
        text(svg, W - padR, YV(d.E) - 5, `E = ${d.E.toFixed(6)}`, { "text-anchor": "end", "font-size": 10.5, fill: "var(--target)" });
      }
      text(svg, padL, top1 - 8, d.vLabel || "V(x), and E (shaded: classically forbidden, V > E)", { "font-size": 10.5 });
    }
    // the density
    const rmax = Math.max(...d.rho.filter(Number.isFinite)), YR = r => top2 + h2 - r / (rmax || 1) * h2;
    el("path", { d: "M" + d.x.map((x, i) => `${X(x).toFixed(1)} ${YR(d.rho[i]).toFixed(1)}`).join(" L"), fill: "none", stroke: "var(--fg)", "stroke-width": 1.8 }, svg);
    text(svg, padL, top2 - 6, d.rhoLabel || "ρ(x)", { "font-size": 10.5 });
    // the molecular graph on its own axis: the bond path coloured by subsystem, attractors, boundary points, nodes
    el("line", { x1: padL, y1: yAxis, x2: W - padR, y2: yAxis, stroke: "var(--rule)" }, svg);
    const bounds = [xlo, ...(d.cps || []).filter(c => c.kind === "minimum").map(c => c.x).sort((a, b) => a - b), xhi];
    for (let k = 0; k + 1 < bounds.length; k++) {
      el("line", { x1: X(bounds[k]), y1: yAxis, x2: X(bounds[k + 1]), y2: yAxis, stroke: SUB[k % SUB.length], "stroke-width": 6, "stroke-opacity": 0.85 }, svg);
      if (d.pops && d.pops[k] !== undefined) text(svg, (X(bounds[k]) + X(bounds[k + 1])) / 2, yAxis + 22, `N ${d.pops[k].toFixed(4)}`, { "text-anchor": "middle", "font-size": 11.5, fill: SUB[k % SUB.length] });
    }
    for (const c of d.cps || []) {
      const cx = X(c.x);
      el("line", { x1: cx, y1: YR(c.rho), x2: cx, y2: yAxis, stroke: "var(--rule)", "stroke-dasharray": "2 3" }, svg);
      if (c.kind === "maximum") el("circle", { cx, cy: yAxis, r: 6.5, fill: "var(--fg)", stroke: "var(--surface)", "stroke-width": 2 }, svg);
      else {
        el("rect", { x: cx - 6, y: yAxis - 6, width: 12, height: 12, fill: "var(--charge)", stroke: "var(--surface)", "stroke-width": 2 }, svg);
        rich(svg, cx, yAxis - 14, `ρ_b ${c.rho.toPrecision(4)}`, { "text-anchor": "middle", "font-size": 10.5, fill: "var(--charge)" });
      }
    }
    for (const x of d.nodes || []) {
      if (x < xlo || x > xhi) continue;
      el("rect", { x: X(x) - 5, y: yAxis - 5, width: 10, height: 10, fill: "var(--surface)", stroke: "var(--muted)", "stroke-width": 1.6 }, svg);
    }
    for (const x of d.walls || []) el("line", { x1: X(x), y1: top1 - 4, x2: X(x), y2: yAxis + 8, stroke: "var(--fg)", "stroke-width": 3 }, svg);
    for (const x of d.nuclei || []) {
      el("circle", { cx: X(x), cy: yAxis, r: 11, fill: "none", stroke: "var(--fg)", "stroke-width": 1.6 }, svg);
      text(svg, X(x), yAxis + 36, "nucleus", { "text-anchor": "middle", "font-size": 10 });
    }
    // the scale
    const step = (xhi - xlo) > 20 ? 10 : (xhi - xlo) > 6 ? 1 : 0.5;
    el("line", { x1: W - padR - step / (xhi - xlo) * (W - padL - padR), y1: H - 8, x2: W - padR, y2: H - 8, stroke: "var(--muted)", "stroke-width": 2 }, svg);
    text(svg, W - padR, H - 13, `${step} bohr`, { "text-anchor": "end", "font-size": 10 });
    host.innerHTML = ""; host.appendChild(svg);
    return svg;
  }

  /* the terms of L_chem (approach.md §2.1); avail[id] = {state: "here" | "possible" | "absent", why} */
  const TERMS = [
    ["reference", "Coulomb with clamped nuclei: Bader 1990"], ["e_par", "static E along the bond"], ["e_perp", "static E across the bond"],
    ["b", "static B"], ["e_omega", "E(ω), the dipole approximation"], ["mass", "finite nuclear masses"], ["nuclei", "quantum nuclei"],
    ["size", "finite nuclear size"], ["dirac", "Dirac electron"], ["moments", "nuclear moments"], ["cavity", "quantized field"]];
  const DEFAULT_1D = {
    reference: { state: "absent", why: "Maxwell in one dimension gives a linear potential |x|, not 1/r; the toy's potential is imposed" },
    e_perp: { state: "absent", why: "one dimension has no direction across" },
    b: { state: "absent", why: "B = ∇×A needs two dimensions; in one, A is pure gauge" },
    mass: { state: "absent", why: "no nuclei to move here" }, nuclei: { state: "absent", why: "no nuclei to move here" },
    size: { state: "absent", why: "no nuclei here" },
    dirac: { state: "possible", why: "the 1D Dirac equation exists but has no spin (and hard walls give Klein's paradox)" },
    moments: { state: "absent", why: "nuclear moments need spins" }, cavity: { state: "absent", why: "no transverse field in one dimension" },
    e_par: { state: "possible", why: "a uniform field along the line" }, e_omega: { state: "possible", why: "a field oscillating along the line" },
  };
  function lchem(host, avail) {
    const a = Object.assign({}, DEFAULT_1D, avail || {});
    host.innerHTML = "";
    const ul = document.createElement("ul"); ul.className = "terms";
    for (const [id, name] of TERMS) {
      const t = a[id] || { state: "absent", why: "" };
      const li = document.createElement("li"); li.className = t.state;
      li.innerHTML = `<span class="tm">${t.state === "here" ? "●" : t.state === "possible" ? "○" : "—"}</span><span><b></b><span class="why"></span></span>`;
      li.querySelector("b").textContent = name; li.querySelector(".why").textContent = t.why ? ` · ${t.why}` : "";
      ul.appendChild(li);
    }
    host.appendChild(ul);
  }

  root.ToyViews = { graph1d, lchem, eq, fill, M: tex => ({ tex }) };
})(typeof window !== "undefined" ? window : this);
