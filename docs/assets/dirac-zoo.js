(() => {
  "use strict";

  const NS = "http://www.w3.org/2000/svg";
  const list = document.getElementById("case-list");
  const count = document.getElementById("case-count");
  const search = document.getElementById("case-search");
  const filter = document.getElementById("case-filter");
  const detail = document.getElementById("case-detail");
  const graph = document.getElementById("molecular-graph");
  const tbody = document.getElementById("basin-properties");
  const provenance = document.getElementById("case-provenance");
  const bundleLink = document.getElementById("download-data");
  let cases = [];
  let activeCase = null;

  const symbols = ["", "H", "He", "Li", "Be", "B", "C", "N", "O", "F", "Ne", "Na", "Mg", "Al", "Si", "P", "S", "Cl", "Ar", "K", "Ca", "Sc", "Ti", "V", "Cr", "Mn", "Fe", "Co", "Ni", "Cu", "Zn", "Ga", "Ge", "As", "Se", "Br", "Kr", "Rb", "Sr", "Y", "Zr", "Nb", "Mo", "Tc", "Ru", "Rh", "Pd", "Ag", "Cd", "In", "Sn", "Sb", "Te", "I", "Xe", "Cs", "Ba", "La", "Ce", "Pr", "Nd", "Pm", "Sm", "Eu", "Gd", "Tb", "Dy", "Ho", "Er", "Tm", "Yb", "Lu", "Hf", "Ta", "W", "Re", "Os", "Ir", "Pt", "Au", "Hg", "Tl", "Pb", "Bi", "Po", "At", "Rn", "Fr", "Ra", "Ac", "Th", "Pa", "U", "Np", "Pu", "Am", "Cm", "Bk", "Cf", "Es", "Fm", "Md", "No", "Lr", "Rf", "Db", "Sg", "Bh", "Hs", "Mt", "Ds", "Rg", "Cn", "Nh", "Fl", "Mc", "Lv", "Ts", "Og"];

  function text(value) {
    if (value === null || value === undefined || value === "") return "not recorded";
    return String(value);
  }

  function number(value, digits = 8) {
    if (typeof value !== "number" || Number.isFinite(value) === false) return "not recorded";
    return value.toPrecision(digits);
  }

  function make(tag, content, className) {
    const node = document.createElement(tag);
    if (className) node.className = className;
    node.textContent = content;
    return node;
  }

  function statusText(record) {
    const aim = record.analysis ? record.analysis.status : "not analysed with this library";
    return `Inventory ${text(record.inventory_status)} · WFX ${text(record.wfx.status)} · AIM ${aim}`;
  }

  function drawList() {
    const query = search.value.trim().toLocaleLowerCase();
    const mode = filter.value;
    const selected = cases.filter((record) => {
      const haystack = [record.case, record.label, record.input, record.molecule, record.source].join(" ").toLocaleLowerCase();
      if (query && haystack.includes(query) === false) return false;
      if (mode === "analysed" && record.analysis === null) return false;
      if (mode === "wfx" && record.wfx.status !== "exported") return false;
      return true;
    });
    list.replaceChildren();
    for (const record of selected) {
      const row = document.createElement("li");
      row.id = `case-${record.case}`;
      const link = document.createElement("a");
      link.href = `#case-${record.case}`;
      link.appendChild(make("span", `${record.case} · ${record.label}`));
      link.appendChild(make("span", statusText(record), "case-state"));
      link.addEventListener("click", (event) => {
        event.preventDefault();
        selectCase(record, true);
      });
      row.appendChild(link);
      if (activeCase && activeCase.case === record.case) row.setAttribute("aria-current", "true");
      list.appendChild(row);
    }
    count.textContent = `${selected.length} of ${cases.length} cases`;
  }

  function cpGraphSource(analysis) {
    const original = analysis.topology;
    if (original && original.search_flags === 0 && original.euler === 1) {
      return { topology: original, label: "default topology search" };
    }
    const alternatives = analysis.topology_alternatives || [];
    const complete = alternatives.filter((item) => item.topology.search_flags === 0 && item.topology.euler === 1);
    if (complete.length) {
      complete.sort((a, b) => {
        const am = a.topology.requested_box_margin_bohr || 0;
        const bm = b.topology.requested_box_margin_bohr || 0;
        if (am !== bm) return bm - am;
        return (a.topology.density_floor || 0) - (b.topology.density_floor || 0);
      });
      const chosen = complete[0].topology;
      const params = [];
      if (chosen.density_floor !== null && chosen.density_floor !== undefined) params.push(`density floor ${chosen.density_floor}`);
      if (chosen.requested_box_margin_bohr !== null && chosen.requested_box_margin_bohr !== undefined) params.push(`box margin ${chosen.requested_box_margin_bohr} bohr`);
      return { topology: chosen, label: `alternate search (${params.join(", ")})` };
    }
    return { topology: original, label: "default search candidates" };
  }

  function addDefinition(term, value) {
    provenance.appendChild(make("dt", term));
    provenance.appendChild(make("dd", value));
  }

  function basinLabel(basin, atoms) {
    if (!Array.isArray(basin.center_bohr) || atoms.length === 0) return `Basin ${basin.index}`;
    let best = null;
    let bestDistance = Infinity;
    for (const atom of atoms) {
      const dx = basin.center_bohr[0] - atom.xyz[0];
      const dy = basin.center_bohr[1] - atom.xyz[1];
      const dz = basin.center_bohr[2] - atom.xyz[2];
      const distance = Math.hypot(dx, dy, dz);
      if (distance < bestDistance) {
        bestDistance = distance;
        best = atom;
      }
    }
    return best && bestDistance < 1e-5 ? `${best.symbol} · basin ${basin.index}` : `Basin ${basin.index}`;
  }

  function drawBasins(record) {
    tbody.replaceChildren();
    const analysis = record.analysis;
    if (analysis === null || analysis.basins.length === 0) {
      const row = document.createElement("tr");
      const cell = document.createElement("td");
      cell.colSpan = 6;
      cell.textContent = "No basin values are available for this case.";
      row.appendChild(cell);
      tbody.appendChild(row);
      return;
    }
    const atoms = (analysis.coordinates_bohr || []).map((xyz, i) => ({
      xyz,
      symbol: symbols[Math.round((analysis.nuclear_charges || [])[i])] || `Z${Math.round((analysis.nuclear_charges || [])[i] || 0)}`
    }));
    for (const basin of analysis.basins) {
      const row = document.createElement("tr");
      const values = [
        basinLabel(basin, atoms),
        number(basin.population_e),
        number(basin.charge_e),
        number(basin.G_hartree),
        number(basin.K_hartree),
        number(basin.L_hartree)
      ];
      values.forEach((value, i) => {
        const cell = document.createElement("td");
        cell.textContent = value;
        if (i > 0) cell.className = "num";
        row.appendChild(cell);
      });
      tbody.appendChild(row);
    }
  }

  function subtract(a, b) { return [a[0] - b[0], a[1] - b[1], a[2] - b[2]]; }
  function dot(a, b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
  function scale(a, s) { return [a[0] * s, a[1] * s, a[2] * s]; }
  function unit(a) {
    const length = Math.hypot(a[0], a[1], a[2]);
    return length > 1e-12 ? scale(a, 1 / length) : [1, 0, 0];
  }
  function cross(a, b) {
    return [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]];
  }

  function axesFor(points) {
    if (points.length < 2) return [[1, 0, 0], [0, 1, 0]];
    const mean = [0, 0, 0];
    for (const point of points) for (let i = 0; i < 3; i += 1) mean[i] += point[i] / points.length;
    const centered = points.map((point) => subtract(point, mean));
    const covariance = [[0, 0, 0], [0, 0, 0], [0, 0, 0]];
    for (const point of centered) {
      for (let i = 0; i < 3; i += 1) for (let j = 0; j < 3; j += 1) covariance[i][j] += point[i] * point[j];
    }
    const multiply = (v) => covariance.map((row) => dot(row, v));
    let first = unit([0.73, 0.51, 0.37]);
    for (let i = 0; i < 32; i += 1) first = unit(multiply(first));
    let second = [0, 0, 0];
    let largest = 0;
    for (const point of centered) {
      const residual = subtract(point, scale(first, dot(point, first)));
      const magnitude = dot(residual, residual);
      if (magnitude > largest) {
        largest = magnitude;
        second = residual;
      }
    }
    if (largest < 1e-10) {
      const helper = Math.abs(first[2]) < 0.8 ? [0, 0, 1] : [0, 1, 0];
      second = cross(first, helper);
    }
    return [first, unit(second)];
  }

  function svgElement(tag, attributes, content) {
    const node = document.createElementNS(NS, tag);
    Object.entries(attributes).forEach(([key, value]) => node.setAttribute(key, String(value)));
    if (content !== undefined) node.textContent = content;
    return node;
  }

  function drawGraph(record) {
    const caption = document.getElementById("graph-caption");
    caption.textContent = "";
    graph.replaceChildren();
    const analysis = record.analysis;
    if (analysis === null) {
      graph.appendChild(svgElement("text", { x: 360, y: 160, "text-anchor": "middle", fill: "#59666d", "font-size": 17 }, "AIM topology is not available for this case"));
      caption.textContent = "No AIM graph is available because this case has no AIM replay.";
      return;
    }
    const atoms = (analysis.nuclear_charges || []).map((z, i) => ({
      z: Math.round(z),
      symbol: symbols[Math.round(z)] || `Z${Math.round(z)}`,
      xyz: (analysis.coordinates_bohr || [])[i] || [0, 0, 0]
    }));
    const graphSource = cpGraphSource(analysis);
    const topology = graphSource.topology || {};
    const paths = topology.bond_paths || [];
    const cps = topology.critical_points || [];
    const coords = atoms.map((atom) => atom.xyz);
    for (const cp of cps) coords.push(cp.xyz_bohr);
    for (const bond of paths) for (const half of bond.halves || []) for (const point of half.xyz_bohr || []) coords.push(point);
    if (coords.length === 0) {
      graph.appendChild(svgElement("text", { x: 360, y: 160, "text-anchor": "middle", fill: "#59666d", "font-size": 17 }, "No molecular coordinates are recorded"));
      caption.textContent = "No AIM graph is available because this replay has no recorded molecular coordinates.";
      return;
    }
    const center = [0, 0, 0];
    if (atoms.length) for (const atom of atoms) for (let i = 0; i < 3; i += 1) center[i] += atom.xyz[i] / atoms.length;
    const axes = axesFor(atoms.map((atom) => atom.xyz));
    const raw = coords.map((point) => {
      const delta = subtract(point, center);
      return [dot(delta, axes[0]), dot(delta, axes[1])];
    });
    let xmin = Math.min(...raw.map((point) => point[0]));
    let xmax = Math.max(...raw.map((point) => point[0]));
    let ymin = Math.min(...raw.map((point) => point[1]));
    let ymax = Math.max(...raw.map((point) => point[1]));
    if (xmax - xmin < 1) { xmin -= 0.5; xmax += 0.5; }
    if (ymax - ymin < 1) { ymin -= 0.5; ymax += 0.5; }
    const factor = Math.min(580 / (xmax - xmin), 210 / (ymax - ymin));
    const project = (point) => {
      const delta = subtract(point, center);
      return [360 + (dot(delta, axes[0]) - (xmin + xmax) / 2) * factor,
        160 - (dot(delta, axes[1]) - (ymin + ymax) / 2) * factor];
    };
    for (const bond of paths) {
      for (const half of bond.halves || []) {
        const points = (half.xyz_bohr || []).map(project).map((point) => `${point[0]},${point[1]}`).join(" ");
        if (points) graph.appendChild(svgElement("polyline", { points, fill: "none", stroke: "#18232a", "stroke-width": 2.6, "stroke-linecap": "round", "stroke-linejoin": "round" }));
      }
    }
    for (const atom of atoms) {
      const [x, y] = project(atom.xyz);
      const color = atom.symbol === "O" ? "#b8342a" : atom.symbol === "N" ? "#2459a6" : atom.symbol === "H" ? "#f2f2ed" : "#6a3fb0";
      const radius = Math.max(9, Math.min(18, 7 + Math.sqrt(atom.z) * 0.85));
      graph.appendChild(svgElement("circle", { cx: x, cy: y, r: radius, fill: color, stroke: "#18232a", "stroke-width": 1.5 }));
      graph.appendChild(svgElement("text", { x, y: y - radius - 7, "text-anchor": "middle", fill: "#18232a", "font-size": 14, "font-weight": 600 }, atom.symbol));
    }
    for (const cp of cps) {
      if (cp.type === "attractor") {
        const nuclear = atoms.some((atom) => Math.hypot(...subtract(atom.xyz, cp.xyz_bohr)) < 0.03);
        if (nuclear) continue;
      }
      const [x, y] = project(cp.xyz_bohr);
      const color = cp.type === "bond" ? "#b8342a" : cp.type === "ring" ? "#0d7a83" : cp.type === "cage" ? "#9a5b12" : "#6a3fb0";
      if (cp.type === "bond") {
        graph.appendChild(svgElement("rect", { x: x - 5, y: y - 5, width: 10, height: 10, fill: color, stroke: "#fffefa", "stroke-width": 1 }));
      } else if (cp.type === "ring") {
        graph.appendChild(svgElement("polygon", { points: `${x},${y - 6} ${x + 6},${y} ${x},${y + 6} ${x - 6},${y}`, fill: color, stroke: "#fffefa", "stroke-width": 1 }));
      } else if (cp.type === "cage") {
        graph.appendChild(svgElement("polygon", { points: `${x},${y - 6} ${x + 6},${y + 5} ${x - 6},${y + 5}`, fill: color, stroke: "#fffefa", "stroke-width": 1 }));
      } else {
        graph.appendChild(svgElement("circle", { cx: x, cy: y, r: 5, fill: color, stroke: "#fffefa", "stroke-width": 1 }));
      }
    }
    const sourceLabel = svgElement("text", { x: 16, y: 302, fill: "#59666d", "font-size": 12 }, `Graph uses ${graphSource.label}`);
    graph.appendChild(sourceLabel);
    if (cps.length === 0 && paths.length === 0) {
      caption.textContent = `No AIM critical points or bond paths are recorded; ${atoms.length} nuclei are shown for context · ${graphSource.label}.`;
    } else {
      caption.textContent = `${atoms.length} nuclei, ${cps.length} search candidates, ${paths.length} bond paths · ${graphSource.label}. Coordinates projected along the two leading molecular axes.`;
    }
  }

  function renderFiles(record) {
    const box = document.getElementById("case-files");
    box.replaceChildren();
    const analysis = record.analysis;
    const archiveMembers = analysis && analysis.archive_members ? analysis.archive_members : {};
    const wfxMember = record.wfx.archive_member;
    if (wfxMember) box.appendChild(make("p", `WFX archive member: ${wfxMember}`));
    const executedInput = record.wfx.executed_input
      ? record.wfx.executed_input.archive_member
      : archiveMembers.executed_input;
    if (executedInput) {
      box.appendChild(make("p", `Effective DIRAC WFX-export deck (aim.inp): ${executedInput}`));
    }
    if (archiveMembers.aim_hdf5) {
      box.appendChild(make("p", `HDF5 archive member: ${archiveMembers.aim_hdf5}`));
    }
    if (archiveMembers.aim_json) {
      box.appendChild(make("p", `JSON archive member: ${archiveMembers.aim_json}`));
    }
    for (const source of record.source_archive_members || []) {
      const kind = source.includes("/source/input-") ? "Source template archive member" :
        source.includes("/source/molecule-") ? "Source geometry archive member" : "Source archive member";
      box.appendChild(make("p", `${kind}: ${source}`));
    }
    if (analysis && analysis.topology_alternatives) {
      for (const [i, alternative] of analysis.topology_alternatives.entries()) {
        const top = alternative.topology;
        const margin = top.requested_box_margin_bohr === null ? "default box" : `box margin ${top.requested_box_margin_bohr} bohr`;
        const floor = top.density_floor === null ? "default floor" : `density floor ${top.density_floor}`;
        const counts = (top.counts_nbrc || []).join(" / ");
        const h5 = alternative.archive_members.aim_hdf5;
        box.appendChild(make("p", `Alternative ${i + 1}: flags ${text(top.search_flags)}, N/B/R/C ${counts}, Euler ${text(top.euler)}, ${floor}, ${margin}${h5 ? ` · HDF5 ${h5}` : ""}`));
      }
    }
  }

  function renderProvenance(record) {
    provenance.replaceChildren();
    addDefinition("Case", record.case);
    addDefinition("Molecule", record.label);
    addDefinition("Source", record.source || "no source recorded");
    addDefinition("Source input", record.input || record.input_reference || "no local input recorded");
    addDefinition("Geometry", record.molecule || record.molecule_reference || "no geometry recorded");
    addDefinition("Inventory status", text(record.inventory_status));
    addDefinition("Native DIRAC", `${text(record.native.status)}${record.native.hamiltonian ? ` · ${record.native.hamiltonian}` : ""}`);
    addDefinition("WFX", `${text(record.wfx.status)}${record.wfx.sha256 ? ` · SHA-256 ${record.wfx.sha256}` : ""}`);
    const analysis = record.analysis;
    if (analysis) {
      addDefinition("Density", text(analysis.density));
      addDefinition("Hamiltonian", text(analysis.hamiltonian));
      addDefinition("Electron count", number(analysis.electron_count));
      addDefinition("Replay library SHA-256", text(analysis.library_sha256));
      addDefinition("Replay workers", text(analysis.library_workers));
      addDefinition("Topology status and flags", `${text(analysis.topology.status)} · ${text(analysis.topology.search_flags)}`);
      addDefinition("Topology N/B/R/C and Euler", `${(analysis.topology.counts_nbrc || []).join(" / ")} · ${text(analysis.topology.euler)}`);
      addDefinition("Raw population closure", `${number(analysis.raw_closure_e)} e`);
      addDefinition("Raw sum of L", `${number(analysis.raw_sum_L_hartree)} Ha`);
      addDefinition("AIM wall time", `${number(analysis.wall_s, 6)} s`);
    } else {
      addDefinition("Current AIM replay", "not available for the selected library build");
      if (record.input_resolution) addDefinition("Input resolution", record.input_resolution);
      if (record.inventory_reason) addDefinition("Why not ready", record.inventory_reason);
    }
  }

  function warningsFor(record, graphSource) {
    const notes = [];
    if (record.analysis === null) notes.push("No AIM replay is present for this case and the selected library build.");
    else {
      const topology = record.analysis.topology || {};
      if (topology.search_flags !== 0) notes.push(`The default topology search returned flags ${text(topology.search_flags)}.`);
      if (topology.euler !== 1) notes.push(`The default Euler sum is ${text(topology.euler)}; treat this as a search diagnostic.`);
      if (graphSource.label !== "default topology search") notes.push(`The displayed graph uses ${graphSource.label}; the default search remains recorded separately.`);
      if (record.analysis.basin_flags !== 0) notes.push(`Basin integration flags are ${text(record.analysis.basin_flags)}.`);
      if (record.analysis.basins.some((basin) => basin.converged === false)) notes.push("At least one basin did not meet its convergence condition.");
      notes.push(`Raw population closure is ${number(record.analysis.raw_closure_e)} electrons. The sum is reported without closure correction.`);
    }
    if (record.wfx.status !== "exported") notes.push(`WFX status: ${text(record.wfx.status)}.`);
    return notes.join(" ");
  }

  function selectCase(record, scroll) {
    activeCase = record;
    document.getElementById("case-title").textContent = `Case ${record.case} · ${record.label}`;
    document.getElementById("case-summary").textContent = statusText(record);
    const graphSource = record.analysis ? cpGraphSource(record.analysis) : { topology: {}, label: "no AIM graph" };
    document.getElementById("case-warning").textContent = warningsFor(record, graphSource);
    drawGraph(record);
    drawBasins(record);
    renderProvenance(record);
    renderFiles(record);
    drawList();
    if (scroll) {
      history.replaceState(null, "", `#case-${record.case}`);
      detail.scrollIntoView({ behavior: "smooth", block: "start" });
    }
  }

  search.addEventListener("input", drawList);
  filter.addEventListener("change", drawList);

  fetch("data/cases.json")
    .then((response) => {
      if (response.ok === false) throw new Error(`HTTP ${response.status}`);
      return response.json();
    })
    .then((documentData) => {
      cases = documentData.cases || [];
      bundleLink.href = `${window.QTAIM_DIRAC_DATA || ""}dirac-zoo-data.zip`;
      drawList();
      const match = window.location.hash.match(/^#case-(\d{3})$/);
      const selected = match ? cases.find((record) => record.case === match[1]) : null;
      selectCase(selected || cases[0], false);
    })
    .catch((error) => {
      count.textContent = `The case data could not be loaded: ${error.message}`;
      document.getElementById("case-warning").textContent = "Build or stage the DIRAC Zoo data bundle to populate this page.";
    });
})();
