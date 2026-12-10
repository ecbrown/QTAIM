(() => {
  "use strict";

  const list = document.getElementById("case-list");
  const count = document.getElementById("case-count");
  const search = document.getElementById("case-search");
  const filter = document.getElementById("case-filter");
  const detail = document.getElementById("case-detail");
  const graph = document.getElementById("molecular-graph");
  const tbody = document.getElementById("basin-properties");
  const provenance = document.getElementById("case-provenance");
  const bundleLink = document.getElementById("download-data");
  const sceneStatus = document.getElementById("scene-status");
  const sceneReadout = document.getElementById("scene-readout");
  const sceneCtx = graph.getContext("2d");
  const atomsToggle = document.getElementById("scene-atoms");
  const bondsToggle = document.getElementById("scene-bonds");
  const cpsToggle = document.getElementById("scene-cps");
  const planeToggle = document.getElementById("scene-plane-visible");
  const planeAxis = document.getElementById("scene-plane-axis");
  const planeOffset = document.getElementById("scene-plane-offset");
  const planePosition = document.getElementById("scene-plane-position");
  const iasControls = document.getElementById("ias-controls");
  const symmetryPlaneControls = document.getElementById("symmetry-plane-controls");
  const fieldPlaneControls = document.getElementById("field-plane-controls");
  const fieldPlaneReadout = document.getElementById("field-plane-readout");
  let cases = [];
  let activeCase = null;
  let scene = null;
  let sceneDataNotice = "The optional scene-record sidecar has not been checked.";
  let view = { azimuth: 34, elevation: 18, zoom: 1 };
  let sceneExtent = 2;
  let screenCriticalPoints = [];
  let screenCenters = [];
  let selectedCriticalPoint = null;
  let drag = null;
  let hoveredCriticalPoint = null;
  let screenFieldBuckets = Object.create(null);
  let contoursMounted = false;
  let sceneResizeObserver = null;
  let sceneCatalogueSha = null;
  let sceneIndexVerified = false;
  let sceneSelectionRevision = 0;
  const sceneDetailCache = new Map();
  const sceneDetailRequests = new Map();
  const sceneDetailMessages = new Map();
  const criticalPointTbody = document.getElementById("critical-point-properties");
  const criticalPointCaption = document.getElementById("critical-point-caption");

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
    let aim = record.analysis ? record.analysis.status : "not analysed with this library";
    if (!record.analysis && record.topology_status) {
      const summary = [record.topology_status.status, record.topology_status.search_flags !== undefined ? "flags " + record.topology_status.search_flags : "", record.topology_status.euler !== undefined ? "Euler " + record.topology_status.euler : ""].filter((part) => part !== undefined && part !== null && String(part).trim()).join(" · ");
      aim = "topology-only record" + (summary ? " · " + summary : "");
    }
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
    const original = analysis && analysis.topology ? analysis.topology : {};
    if (original && original.search_flags === 0 && original.euler === 1) {
      return { topology: original, label: "default topology search" };
    }
    const alternatives = analysis && Array.isArray(analysis.topology_alternatives) ? analysis.topology_alternatives : [];
    const complete = alternatives.filter((item) => item && item.topology && item.topology.search_flags === 0 && item.topology.euler === 1);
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

  function graphSourceForRecord(record) {
    if (record.analysis) return cpGraphSource(record.analysis);
    const stored = record.topology_only;
    if (stored && stored.topology && typeof stored.topology === "object") return { topology: stored.topology, label: "topology-only archived WFX record", record: stored };
    return { topology: {}, label: "no AIM graph" };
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
    if (analysis === null || !Array.isArray(analysis.basins) || analysis.basins.length === 0) {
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

  function drawCriticalPoints(record, graphSource) {
    criticalPointTbody.replaceChildren();
    const topology = graphSource.topology || {};
    const points = Array.isArray(topology.critical_points) ? topology.critical_points : [];
    criticalPointCaption.textContent = `Recorded critical-point values · ${graphSource.label} · search flags ${text(topology.search_flags)} · Euler ${text(topology.euler)}`;
    if (points.length === 0) {
      const row = document.createElement("tr");
      const cell = document.createElement("td");
      cell.colSpan = 7;
      cell.textContent = record.analysis === null && !record.topology_only ? "No critical-point records are available for this case." : "No critical-point values are present in the selected topology record.";
      row.appendChild(cell);
      criticalPointTbody.appendChild(row);
      return;
    }
    for (const point of points) {
      const row = document.createElement("tr");
      const xyz = Array.isArray(point.xyz_bohr) ? point.xyz_bohr : [];
      const values = [point.type || "not recorded", number(xyz[0]), number(xyz[1]), number(xyz[2]), number(point.density), text(point.rank), text(point.signature)];
      values.forEach((value, i) => {
        const cell = document.createElement("td");
        cell.textContent = value;
        if (i > 0) cell.className = "num";
        row.appendChild(cell);
      });
      criticalPointTbody.appendChild(row);
    }
  }

  function subtract(a, b) { return [a[0] - b[0], a[1] - b[1], a[2] - b[2]]; }
  function add(a, b) { return [a[0] + b[0], a[1] + b[1], a[2] + b[2]]; }
  function scale(a, factor) { return [a[0] * factor, a[1] * factor, a[2] * factor]; }
  function dot(a, b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
  function cross(a, b) { return [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]; }
  function unit(a) {
    const length = Math.hypot(a[0], a[1], a[2]);
    return length > 1e-12 ? scale(a, 1 / length) : [1, 0, 0];
  }
  function point3(value) {
    return Array.isArray(value) && value.length >= 3 && value.slice(0, 3).every((n) => typeof n === "number" && Number.isFinite(n));
  }
  function geometryStatusText(value) {
    if (typeof value === "string") return value;
    if (!value || typeof value !== "object") return "";
    return [value.status, value.detail, value.reason, value.source].filter((part) => typeof part === "string" && part.trim()).join(" · ");
  }
  function geometrySourceText(source) {
    if (typeof source === "string") return source;
    if (!source || typeof source !== "object") return "";
    const kind = typeof source.kind === "string" ? source.kind.replace(/_/g, " ") : "recorded source";
    const parts = [kind, source.path, source.format, source.units ? "source units " + source.units : "", source.sha256 ? "SHA-256 " + source.sha256 : ""];
    return parts.filter((part) => typeof part === "string" && part.trim()).join(" · ");
  }
  function geometrySourceLabel(source) {
    if (typeof source === "string") return source;
    if (!source || typeof source !== "object") return "";
    const kind = typeof source.kind === "string" ? source.kind.replace(/_/g, " ") : "recorded source";
    return [kind, source.path, source.format, source.units ? "source units " + source.units : ""].filter((part) => typeof part === "string" && part.trim()).join(" · ");
  }
  function valueSummary(value) {
    if (typeof value === "number" && Number.isFinite(value)) return number(value, 7);
    if (typeof value === "string") return value;
    if (!value || typeof value !== "object") return "";
    return Object.keys(value).filter((key) => {
      const item = value[key];
      return (typeof item === "number" && Number.isFinite(item)) || typeof item === "string";
    }).map((key) => key + " " + (typeof value[key] === "number" ? number(value[key], 7) : value[key])).join(" · ");
  }
  function pointColor(symbol) {
    const palette = { H: ["#ffffff", "#a4afbb"], C: ["#9da8b4", "#3d4652"], N: ["#8eb8ff", "#2459a6"], O: ["#ff9b89", "#9c2418"], F: ["#8de8a7", "#238448"], S: ["#f7dc83", "#a17413"], Cl: ["#9ae3a0", "#268341"] };
    return palette[symbol] || ["#d5b6ff", "#6840a2"];
  }
  function positionOnPlane(plane, u, v) {
    return add(plane.center_bohr || plane.center, add(scale(plane.axes[0], u), scale(plane.axes[1], v)));
  }
  function makeScene(record, graphSource) {
    const analysis = record.analysis || null;
    const sourceGeometry = record.geometry && Array.isArray(record.geometry.atoms) ? record.geometry : null;
    let atoms = [];
    let geometrySource = "no exact coordinates recorded";
    let geometrySourceDetails = "";
    if (sourceGeometry) {
      atoms = sourceGeometry.atoms.filter((atom) => atom && point3(atom.xyz_bohr)).map((atom) => {
        const charge = Number.isFinite(atom.nuclear_charge) ? atom.nuclear_charge : null;
        const z = charge === null ? 0 : Math.round(charge);
        return { symbol: atom.symbol || symbols[z] || (z ? "Z" + z : "?"), charge, xyz: atom.xyz_bohr };
      });
      if (atoms.length) {
        geometrySource = geometrySourceLabel(sourceGeometry.source) || "recorded scene geometry";
        geometrySourceDetails = geometrySourceText(sourceGeometry.source);
      }
    }
    if (!atoms.length && analysis && Array.isArray(analysis.coordinates_bohr)) {
      atoms = analysis.coordinates_bohr.map((xyz, i) => {
        if (!point3(xyz)) return null;
        const charge = Number.isFinite((analysis.nuclear_charges || [])[i]) ? (analysis.nuclear_charges || [])[i] : null;
        const z = charge === null ? 0 : Math.round(charge);
        return { symbol: symbols[z] || (z ? "Z" + z : "?"), charge, xyz };
      }).filter(Boolean);
      if (atoms.length) geometrySource = "archived AIM analysis coordinates";
    }
    const topology = graphSource.topology || {};
    const cps = (Array.isArray(topology.critical_points) ? topology.critical_points : []).filter((cp) => cp && point3(cp.xyz_bohr));
    const paths = [];
    for (const bond of Array.isArray(topology.bond_paths) ? topology.bond_paths : []) {
      for (const half of Array.isArray(bond.halves) ? bond.halves : []) {
        if (Array.isArray(half.xyz_bohr) && half.xyz_bohr.length > 1 && half.xyz_bohr.every(point3)) paths.push(half.xyz_bohr);
      }
    }
    const iasRecord = record.ias && typeof record.ias === "object" ? record.ias : null;
    const ias = [];
    for (const patch of iasRecord && Array.isArray(iasRecord.patches) ? iasRecord.patches : []) {
      if (!patch || !Array.isArray(patch.vertices_bohr) || !patch.vertices_bohr.every(point3)) continue;
      const triangles = (Array.isArray(patch.triangles) ? patch.triangles : []).filter((triangle) => Array.isArray(triangle) && triangle.length === 3 && triangle.every((i) => Number.isInteger(i) && i >= 0 && i < patch.vertices_bohr.length));
      if (!triangles.length) continue;
      ias.push({ label: patch.label || "IAS patch", vertices: patch.vertices_bohr, triangles, diagnostics: patch.diagnostics, values: patch.values, visible: false, colorIndex: ias.length });
    }
    const symmetryPlanes = [];
    for (const plane of Array.isArray(record.symmetry_planes) ? record.symmetry_planes : []) {
      if (!plane || !point3(plane.center_bohr) || !point3(plane.normal)) continue;
      const normal = unit(plane.normal);
      if (Math.hypot(normal[0], normal[1], normal[2]) < 1e-12) continue;
      const helper = Math.abs(normal[2]) < 0.85 ? [0, 0, 1] : [0, 1, 0];
      const axisU = unit(cross(normal, helper));
      const axisV = unit(cross(normal, axisU));
      const densityEvidence = plane.density_evidence && typeof plane.density_evidence === "object" ? plane.density_evidence : null;
      const rawRadius = densityEvidence && Number.isFinite(densityEvidence.radius_bohr) ? densityEvidence.radius_bohr : plane.radius_bohr;
      const radius = Number.isFinite(rawRadius) && rawRadius > 0 ? rawRadius : null;
      symmetryPlanes.push({ label: plane.label || plane.id || "Recorded geometry-reflection plane", center: plane.center_bohr, normal, axisU, axisV, kind: plane.kind || "recorded symmetry plane", geometryEvidence: plane.evidence || null, densityEvidence, radius, visible: false });
    }
    const symmetryPlaneFamilies = Array.isArray(record.symmetry_plane_families) ? record.symmetry_plane_families : [];
    const fieldPlanes = [];
    for (const plane of Array.isArray(record.planes) ? record.planes : []) {
      if (!plane || !point3(plane.center_bohr) || !Array.isArray(plane.axes) || plane.axes.length !== 2 || !plane.axes.every(point3)) continue;
      if (!Array.isArray(plane.shape) || plane.shape.length !== 2) continue;
      const nv = Math.round(plane.shape[0]), nu = Math.round(plane.shape[1]);
      if (nv < 2 || nu < 2 || !Array.isArray(plane.values) || plane.values.length !== nv * nu || !plane.values.every((value) => typeof value === "number" && Number.isFinite(value))) continue;
      if (!Array.isArray(plane.u_range_bohr) || !Array.isArray(plane.v_range_bohr) || plane.u_range_bohr.length !== 2 || plane.v_range_bohr.length !== 2) continue;
      const values = plane.values;
      const min = Math.min.apply(null, values), max = Math.max.apply(null, values);
      const grid = [];
      for (let j = 0; j < nv; j += 1) {
        const v = plane.v_range_bohr[0] + (plane.v_range_bohr[1] - plane.v_range_bohr[0]) * j / (nv - 1);
        const row = [];
        for (let i = 0; i < nu; i += 1) {
          const u = plane.u_range_bohr[0] + (plane.u_range_bohr[1] - plane.u_range_bohr[0]) * i / (nu - 1);
          row.push({ xyz: positionOnPlane(plane, u, v), value: values[j * nu + i], u, v, label: plane.label || "Sampled plane", field: plane.field || "recorded field", unit: plane.unit || "", wfxSha: plane.wfx_sha256 || "" });
        }
        grid.push(row);
      }
      fieldPlanes.push({ label: plane.label || "Sampled plane", center: plane.center_bohr, axes: plane.axes, uRange: plane.u_range_bohr, vRange: plane.v_range_bohr, shape: [nv, nu], field: plane.field || "recorded field", unit: plane.unit || "", wfxSha: plane.wfx_sha256 || "", grid, min, max, visible: false });
    }
    const allPoints = [];
    const geometryPoints = [];
    const auxiliaryPoints = [];
    atoms.forEach((atom) => { allPoints.push(atom.xyz); geometryPoints.push(atom.xyz); });
    cps.forEach((cp) => { allPoints.push(cp.xyz_bohr); geometryPoints.push(cp.xyz_bohr); });
    paths.forEach((path) => path.forEach((point) => { allPoints.push(point); geometryPoints.push(point); }));
    ias.forEach((patch) => patch.vertices.forEach((point) => { allPoints.push(point); auxiliaryPoints.push(point); }));
    symmetryPlanes.forEach((plane) => {
      allPoints.push(plane.center); auxiliaryPoints.push(plane.center);
      if (plane.radius) {
        const boundary = [add(plane.center, scale(plane.axisU, plane.radius)), add(plane.center, scale(plane.axisU, -plane.radius)), add(plane.center, scale(plane.axisV, plane.radius)), add(plane.center, scale(plane.axisV, -plane.radius))];
        boundary.forEach((point) => { allPoints.push(point); auxiliaryPoints.push(point); });
      }
    });
    fieldPlanes.forEach((plane) => plane.grid.forEach((row) => row.forEach((sample) => allPoints.push(sample.xyz))));
    const center = [0, 0, 0];
    const centerPoints = atoms.length ? atoms.map((atom) => atom.xyz) : (geometryPoints.length ? geometryPoints : (auxiliaryPoints.length ? auxiliaryPoints : allPoints));
    if (centerPoints.length) centerPoints.forEach((point) => { for (let i = 0; i < 3; i += 1) center[i] += point[i] / centerPoints.length; });
    let extent = 0;
    const framePoints = geometryPoints.length ? geometryPoints : (auxiliaryPoints.length ? auxiliaryPoints : allPoints);
    framePoints.forEach((point) => { extent = Math.max(extent, Math.hypot(point[0] - center[0], point[1] - center[1], point[2] - center[2])); });
    sceneExtent = Math.max(1.5, extent * 1.12);
    return {
      atoms, cps, paths, ias, fieldPlanes, symmetryPlanes, symmetryPlaneFamilies, center, extent: sceneExtent, geometrySource,
      geometrySourceDetails,
      geometryNote: geometryStatusText(record.geometry_status),
      iasRecord, iasStatus: geometryStatusText(iasRecord && { status: iasRecord.status, detail: iasRecord.detail }),
      fieldPlaneStatus: geometryStatusText(record.planes_status), graphLabel: graphSource.label,
      symmetryPlanesStatus: geometryStatusText(record.symmetry_planes_status),
      topology, analysis
    };
  }
  function addPrimitive(primitives, kind, points, options, project) {
    const projected = points.map(project);
    const depth = projected.reduce((sum, point) => sum + point[2], 0) / projected.length;
    primitives.push({ kind, points: projected, depth, options });
  }
  function fieldColor(value, min, max) {
    const t = max > min ? Math.max(0, Math.min(1, (value - min) / (max - min))) : 0.5;
    const red = Math.round(30 + 210 * t);
    const green = Math.round(132 + 38 * (1 - Math.abs(2 * t - 1)));
    const blue = Math.round(232 - 204 * t);
    return "rgb(" + red + "," + green + "," + blue + ")";
  }
  function makeProjector(scene, width, height, scaleFactor) {
    const az = view.azimuth * Math.PI / 180, el = view.elevation * Math.PI / 180;
    const ca = Math.cos(az), sa = Math.sin(az), ce = Math.cos(el), se = Math.sin(el);
    return (scenePoint) => {
      const dx = scenePoint[0] - scene.center[0], dy = scenePoint[1] - scene.center[1], dz = scenePoint[2] - scene.center[2];
      const sx = -dx * sa + dy * ca;
      const depth = dx * ca + dy * sa;
      const up = dz * ce - depth * se;
      return [width / 2 + sx * scaleFactor, height / 2 - up * scaleFactor, depth * ce + dz * se];
    };
  }
  function registerFieldSample(sample, projected) {
    const bucketSize = 24;
    const key = Math.floor(projected[0] / bucketSize) + "," + Math.floor(projected[1] / bucketSize);
    if (!screenFieldBuckets[key]) screenFieldBuckets[key] = [];
    screenFieldBuckets[key].push({ sample, x: projected[0], y: projected[1] });
  }
  function drawScene() {
    if (!sceneCtx) return;
    const width = graph.clientWidth;
    const height = graph.clientHeight;
    if (!width || !height) return;
    const ratio = Math.min(2, window.devicePixelRatio || 1);
    if (graph.width !== Math.round(width * ratio) || graph.height !== Math.round(height * ratio)) {
      graph.width = Math.round(width * ratio);
      graph.height = Math.round(height * ratio);
    }
    sceneCtx.setTransform(ratio, 0, 0, ratio, 0, 0);
    const styles = getComputedStyle(graph);
    sceneCtx.fillStyle = styles.backgroundColor || "#ffffff";
    sceneCtx.fillRect(0, 0, width, height);
    screenCriticalPoints = [];
    screenCenters = [];
    screenFieldBuckets = Object.create(null);
    const foreground = getComputedStyle(document.body).color || "#18232a";
    if (!scene) return;
    const scaleFactor = view.zoom * Math.min(width, height) * 0.42 / sceneExtent;
    const project = makeProjector(scene, width, height, scaleFactor);
    const primitives = [];
    if (planeToggle.checked) {
      const axisIndex = { x: 0, y: 1, z: 2 }[planeAxis.value] || 0;
      const offset = Number(planeOffset.value) || 0;
      const side = sceneExtent * 1.03;
      const at = (u, v) => {
        const point = scene.center.slice();
        point[axisIndex] += offset;
        if (axisIndex === 0) { point[1] += u; point[2] += v; }
        else if (axisIndex === 1) { point[0] += u; point[2] += v; }
        else { point[0] += u; point[1] += v; }
        return point;
      };
      const tiles = 8;
      for (let i = 0; i < tiles; i += 1) for (let j = 0; j < tiles; j += 1) {
        const u0 = -side + 2 * side * i / tiles, u1 = -side + 2 * side * (i + 1) / tiles;
        const v0 = -side + 2 * side * j / tiles, v1 = -side + 2 * side * (j + 1) / tiles;
        addPrimitive(primitives, "face", [at(u0, v0), at(u1, v0), at(u1, v1), at(u0, v1)], { fill: "#6689bf", alpha: 0.075 }, project);
      }
      const divisions = 8;
      for (let i = 0; i <= divisions; i += 1) {
        const q = -side + 2 * side * i / divisions;
        addPrimitive(primitives, "line", [at(q, -side), at(q, side)], { stroke: "#6689bf", width: 0.7, alpha: 0.34 }, project);
        addPrimitive(primitives, "line", [at(-side, q), at(side, q)], { stroke: "#6689bf", width: 0.7, alpha: 0.34 }, project);
      }
    }
    for (const plane of scene.symmetryPlanes) {
      if (!plane.visible) continue;
      const radius = plane.radius && plane.radius > 0 ? plane.radius : sceneExtent * 0.82;
      if (plane.radius && plane.radius > 0) {
        const sectors = 24;
        for (let i = 0; i < sectors; i += 1) {
          const angleA = 2 * Math.PI * i / sectors, angleB = 2 * Math.PI * (i + 1) / sectors;
          const a = add(plane.center, add(scale(plane.axisU, radius * Math.cos(angleA)), scale(plane.axisV, radius * Math.sin(angleA))));
          const b = add(plane.center, add(scale(plane.axisU, radius * Math.cos(angleB)), scale(plane.axisV, radius * Math.sin(angleB))));
          addPrimitive(primitives, "face", [plane.center, a, b], { fill: "#c58b2f", alpha: 0.09 }, project);
        }
        for (let ring = 1; ring <= 4; ring += 1) {
          const r = radius * ring / 4;
          for (let i = 0; i < sectors; i += 1) {
            const angleA = 2 * Math.PI * i / sectors, angleB = 2 * Math.PI * (i + 1) / sectors;
            const a = add(plane.center, add(scale(plane.axisU, r * Math.cos(angleA)), scale(plane.axisV, r * Math.sin(angleA))));
            const b = add(plane.center, add(scale(plane.axisU, r * Math.cos(angleB)), scale(plane.axisV, r * Math.sin(angleB))));
            if (ring === 4 || i % 4 === 0) addPrimitive(primitives, "line", [a, b], { stroke: "#a66d12", width: ring === 4 ? 1.1 : 0.7, alpha: 0.62 }, project);
          }
        }
      } else {
        const side = radius;
        const divisions = 8;
        for (let i = 0; i <= divisions; i += 1) {
          const offset = -side + 2 * side * i / divisions;
          addPrimitive(primitives, "line", [add(plane.center, add(scale(plane.axisU, offset), scale(plane.axisV, -side))), add(plane.center, add(scale(plane.axisU, offset), scale(plane.axisV, side)))], { stroke: "#a66d12", width: 0.7, alpha: 0.48 }, project);
          addPrimitive(primitives, "line", [add(plane.center, add(scale(plane.axisU, -side), scale(plane.axisV, offset))), add(plane.center, add(scale(plane.axisU, side), scale(plane.axisV, offset)))], { stroke: "#a66d12", width: 0.7, alpha: 0.48 }, project);
        }
      }
    }
    for (const plane of scene.fieldPlanes) {
      if (!plane.visible) continue;
      const [nv, nu] = plane.shape;
      for (let j = 0; j < nv; j += 1) for (let i = 0; i < nu; i += 1) registerFieldSample(plane.grid[j][i], project(plane.grid[j][i].xyz));
      const drawStep = Math.max(1, Math.ceil(Math.max(nv, nu) / 48));
      for (let j = 0; j + 1 < nv; j += drawStep) for (let i = 0; i + 1 < nu; i += drawStep) {
        const j1 = Math.min(nv - 1, j + drawStep), i1 = Math.min(nu - 1, i + drawStep);
        const a = plane.grid[j][i], b = plane.grid[j][i1], c = plane.grid[j1][i1], d = plane.grid[j1][i];
        const avg = (a.value + b.value + c.value + d.value) / 4;
        addPrimitive(primitives, "face", [a.xyz, b.xyz, c.xyz, d.xyz], { fill: fieldColor(avg, plane.min, plane.max), alpha: 0.66 }, project);
      }
    }
    const iasColors = ["#d8574b", "#a351c3", "#df8c24", "#2b8f82", "#456ec0"];
    for (const patch of scene.ias) {
      if (!patch.visible) continue;
      for (const triangle of patch.triangles) addPrimitive(primitives, "face", triangle.map((i) => patch.vertices[i]), { fill: iasColors[patch.colorIndex % iasColors.length], alpha: 0.27 }, project);
    }
    if (bondsToggle.checked) {
      for (const path of scene.paths) for (let i = 1; i < path.length; i += 1) addPrimitive(primitives, "line", [path[i - 1], path[i]], { stroke: foreground, width: 2.2, alpha: 0.92 }, project);
    }
    primitives.sort((a, b) => a.depth - b.depth);
    sceneCtx.lineJoin = "round";
    sceneCtx.lineCap = "round";
    for (const primitive of primitives) {
      const options = primitive.options, points = primitive.points;
      sceneCtx.globalAlpha = options.alpha === undefined ? 1 : options.alpha;
      sceneCtx.beginPath();
      sceneCtx.moveTo(points[0][0], points[0][1]);
      for (let i = 1; i < points.length; i += 1) sceneCtx.lineTo(points[i][0], points[i][1]);
      if (primitive.kind === "face") {
        sceneCtx.closePath();
        sceneCtx.fillStyle = options.fill;
        sceneCtx.fill();
      } else {
        sceneCtx.strokeStyle = options.stroke;
        sceneCtx.lineWidth = options.width;
        sceneCtx.stroke();
      }
    }
    sceneCtx.globalAlpha = 1;
    const atomPoints = scene.atoms.map((atom) => ({ atom, point: project(atom.xyz) }));
    atomPoints.sort((a, b) => a.point[2] - b.point[2]);
    if (atomsToggle.checked) for (const entry of atomPoints) {
      const color = pointColor(entry.atom.symbol), p = entry.point;
      const chargeMagnitude = Number.isFinite(entry.atom.charge) ? Math.abs(entry.atom.charge) : 1;
      const radius = Math.max(5.5, Math.min(13, 4.8 + Math.sqrt(chargeMagnitude) * 1.15)) * Math.max(0.82, Math.min(1.24, scaleFactor / 65));
      const gradient = sceneCtx.createRadialGradient(p[0] - radius * 0.32, p[1] - radius * 0.34, radius * 0.08, p[0], p[1], radius);
      gradient.addColorStop(0, color[0]);
      gradient.addColorStop(1, color[1]);
      sceneCtx.beginPath();
      sceneCtx.arc(p[0], p[1], radius, 0, Math.PI * 2);
      sceneCtx.fillStyle = gradient;
      sceneCtx.fill();
      sceneCtx.strokeStyle = "rgba(24,35,42,0.65)";
      sceneCtx.lineWidth = 0.8;
      sceneCtx.stroke();
      sceneCtx.fillStyle = foreground;
      sceneCtx.font = "600 12px Inter, sans-serif";
      sceneCtx.textAlign = "center";
      sceneCtx.fillText(entry.atom.symbol, p[0], p[1] - radius - 4);
      screenCenters.push({ x: p[0], y: p[1], radius: radius + 5, atom: entry.atom });
    }
    if (cpsToggle.checked) for (const cp of scene.cps) {
      const p = project(cp.xyz_bohr), type = cp.type || "critical point";
      const colors = { bond: "#bd382d", ring: "#14807c", cage: "#a16b16", attractor: "#6941a0" };
      const radius = 5.2;
      sceneCtx.beginPath();
      if (type === "bond") sceneCtx.rect(p[0] - radius, p[1] - radius, radius * 2, radius * 2);
      else if (type === "ring") { sceneCtx.moveTo(p[0], p[1] - radius); sceneCtx.lineTo(p[0] + radius, p[1]); sceneCtx.lineTo(p[0], p[1] + radius); sceneCtx.lineTo(p[0] - radius, p[1]); sceneCtx.closePath(); }
      else if (type === "cage") { sceneCtx.moveTo(p[0], p[1] - radius); sceneCtx.lineTo(p[0] + radius, p[1] + radius); sceneCtx.lineTo(p[0] - radius, p[1] + radius); sceneCtx.closePath(); }
      else sceneCtx.arc(p[0], p[1], radius, 0, Math.PI * 2);
      sceneCtx.fillStyle = colors[type] || "#6941a0";
      sceneCtx.fill();
      sceneCtx.strokeStyle = "#fffefa";
      sceneCtx.lineWidth = 1.1;
      sceneCtx.stroke();
      if (cp === selectedCriticalPoint || cp === hoveredCriticalPoint) {
        sceneCtx.beginPath(); sceneCtx.arc(p[0], p[1], radius + 4, 0, Math.PI * 2);
        sceneCtx.strokeStyle = "#18232a"; sceneCtx.lineWidth = 1.3; sceneCtx.stroke();
      }
      screenCriticalPoints.push({ x: p[0], y: p[1], radius: radius + 5, cp });
    }
  }
  function closestCriticalPoint(x, y) {
    let closest = null, best = 18 * 18;
    for (const item of screenCriticalPoints) {
      const distance = (item.x - x) * (item.x - x) + (item.y - y) * (item.y - y);
      if (distance < best) { best = distance; closest = item.cp; }
    }
    return closest;
  }
  function closestCenter(x, y) {
    let closest = null, best = 18 * 18;
    for (const item of screenCenters) {
      const distance = (item.x - x) * (item.x - x) + (item.y - y) * (item.y - y);
      if (distance < best) { best = distance; closest = item.atom; }
    }
    return closest;
  }
  function closestFieldSample(x, y) {
    const bucketSize = 24, bx = Math.floor(x / bucketSize), by = Math.floor(y / bucketSize);
    let closest = null, best = 18 * 18;
    for (let dx = -1; dx <= 1; dx += 1) for (let dy = -1; dy <= 1; dy += 1) {
      const bucket = screenFieldBuckets[(bx + dx) + "," + (by + dy)] || [];
      for (const item of bucket) {
        const distance = (item.x - x) * (item.x - x) + (item.y - y) * (item.y - y);
        if (distance < best) { best = distance; closest = item.sample; }
      }
    }
    return closest;
  }
  function criticalPointText(cp) {
    const xyz = cp.xyz_bohr || [];
    const pieces = ["Critical point · " + (cp.type || "type not recorded")];
    if (typeof cp.density === "number" && Number.isFinite(cp.density)) pieces.push("ρ " + number(cp.density, 8) + " e bohr⁻³");
    if (point3(xyz)) pieces.push("(x, y, z) = (" + xyz.map((value) => number(value, 7)).join(", ") + ") bohr");
    if (cp.rank !== undefined && cp.rank !== null) pieces.push("rank " + cp.rank);
    if (cp.signature !== undefined && cp.signature !== null) pieces.push("signature " + cp.signature);
    return pieces.join(" · ");
  }
  function updatePointerReadouts(x, y) {
    const cp = closestCriticalPoint(x, y);
    if (cp !== hoveredCriticalPoint) {
      hoveredCriticalPoint = cp;
      if (cp) sceneReadout.textContent = criticalPointText(cp);
      drawScene();
    }
    if (!cp && !selectedCriticalPoint) {
      const center = closestCenter(x, y);
      sceneReadout.textContent = center
        ? "Recorded center · " + center.symbol + " · charge " + (Number.isFinite(center.charge) ? number(center.charge, 8) + " e" : "not recorded") + " · (x, y, z) = (" + center.xyz.map((value) => number(value, 7)).join(", ") + ") bohr. The source record does not classify this center as a nucleus or embedding site."
        : "Point at or select a recorded critical point or center to read its stored values.";
    }
    const sample = closestFieldSample(x, y);
    if (sample) {
      fieldPlaneReadout.textContent = sample.label + " · " + sample.field + " = " + number(sample.value, 9) + (sample.unit ? " " + sample.unit : "") + " · nearest grid sample at (x, y, z) = (" + sample.xyz.map((value) => number(value, 6)).join(", ") + ") bohr · u " + number(sample.u, 6) + " bohr, v " + number(sample.v, 6) + " bohr" + (sample.wfxSha ? " · WFX SHA-256 " + sample.wfxSha : "");
    } else if (!scene || !scene.fieldPlanes.some((plane) => plane.visible)) {
      fieldPlaneReadout.textContent = "No sampled scalar-plane value is available at this scene position.";
    } else {
      fieldPlaneReadout.textContent = "Move onto a visible sampled grid to read its recorded value; unsampled orientations have no values.";
    }
  }
  function updatePlanePosition() {
    const index = { x: 0, y: 1, z: 2 }[planeAxis.value] || 0;
    const offset = Number(planeOffset.value) || 0;
    const coordinate = (scene ? scene.center[index] : 0) + offset;
    planePosition.textContent = planeAxis.value + " = " + coordinate.toFixed(2) + " bohr";
    drawScene();
  }
  function setSceneRange() {
    const range = scene ? sceneExtent : 2;
    planeOffset.min = String(-range);
    planeOffset.max = String(range);
    planeOffset.step = String(Math.max(0.005, range / 300));
    planeOffset.value = "0";
    updatePlanePosition();
  }
  function renderPatchControls() {
    iasControls.replaceChildren();
    if (!scene || !scene.ias.length) {
      const span = document.createElement("span");
      let details = scene && scene.iasStatus ? scene.iasStatus : "No computed IAS mesh is recorded for this case.";
      if (scene && scene.iasRecord && Array.isArray(scene.iasRecord.patches) && scene.iasRecord.patches.length && !scene.ias.length) details += " No patch has a valid triangle mesh.";
      if (scene && !scene.iasRecord && sceneDataNotice) details += " " + sceneDataNotice;
      span.textContent = details;
      iasControls.appendChild(span);
      return;
    }
    for (const patch of scene.ias) {
      const label = document.createElement("label"), box = document.createElement("input");
      box.type = "checkbox"; box.checked = patch.visible;
      box.addEventListener("change", () => { patch.visible = box.checked; drawScene(); });
      const values = valueSummary(patch.values);
      label.appendChild(box);
      label.appendChild(document.createTextNode(patch.label + " · " + patch.triangles.length + " triangles" + (values ? " · " + values : "")));
      iasControls.appendChild(label);
    }
  }
  function renderSymmetryControls() {
    symmetryPlaneControls.replaceChildren();
    if (!scene || (!scene.symmetryPlanes.length && !scene.symmetryPlaneFamilies.length)) {
      const span = document.createElement("span");
      span.textContent = scene && scene.symmetryPlanesStatus ? scene.symmetryPlanesStatus : "No explicitly recorded symmetry plane or plane family is available for this case.";
      symmetryPlaneControls.appendChild(span);
      return;
    }
    for (const plane of scene.symmetryPlanes) {
      const label = document.createElement("label"), box = document.createElement("input");
      box.type = "checkbox"; box.checked = plane.visible;
      box.addEventListener("change", () => { plane.visible = box.checked; drawScene(); });
      const geometryStatus = plane.geometryEvidence && plane.geometryEvidence.status ? "geometry " + plane.geometryEvidence.status : "geometry evidence not recorded";
      const densityStatus = plane.densityEvidence && plane.densityEvidence.status ? " · density " + plane.densityEvidence.status : "";
      const spanText = plane.radius ? " · sampled disk radius " + number(plane.radius, 5) + " bohr" : " · orientation footprint is view-scaled";
      label.appendChild(box);
      label.appendChild(document.createTextNode("Show reflection plane: " + plane.label + " · " + geometryStatus + densityStatus + spanText));
      symmetryPlaneControls.appendChild(label);
    }
    for (const family of scene.symmetryPlaneFamilies) {
      const span = document.createElement("span");
      const axis = Array.isArray(family.axis_direction) ? " · axis direction (" + family.axis_direction.map((value) => number(value, 5)).join(", ") + ")" : "";
      const point = Array.isArray(family.axis_point_bohr) ? " through (" + family.axis_point_bohr.map((value) => number(value, 5)).join(", ") + ") bohr" : "";
      span.textContent = "Recorded plane family: " + (family.label || family.family || "symmetry-plane family") + axis + point + " · no single member plane is drawn.";
      symmetryPlaneControls.appendChild(span);
    }
  }
  function renderFieldPlaneControls() {
    fieldPlaneControls.replaceChildren();
    if (!scene || !scene.fieldPlanes.length) {
      const span = document.createElement("span");
      span.textContent = scene && scene.fieldPlaneStatus ? scene.fieldPlaneStatus : "No sampled scalar planes are recorded for this case.";
      fieldPlaneControls.appendChild(span);
      if (sceneDataNotice && (!scene || !scene.fieldPlaneStatus)) fieldPlaneReadout.textContent = sceneDataNotice;
      return;
    }
    for (const plane of scene.fieldPlanes) {
      const label = document.createElement("label"), box = document.createElement("input");
      box.type = "checkbox"; box.checked = plane.visible;
      box.addEventListener("change", () => { plane.visible = box.checked; drawScene(); });
      const valueText = number(plane.min, 7) + " to " + number(plane.max, 7) + (plane.unit ? " " + plane.unit : "");
      label.appendChild(box);
      label.appendChild(document.createTextNode(plane.label + " · " + plane.field + " · " + valueText));
      fieldPlaneControls.appendChild(label);
    }
    const provenanceText = scene.fieldPlanes.map((plane) => plane.wfxSha ? plane.label + " WFX SHA-256 " + plane.wfxSha : "").filter(Boolean).join(" · ");
    fieldPlaneReadout.textContent = provenanceText || "Hover over a sampled grid point to read the archived field value.";
  }
  function renderScene(record, graphSource) {
    scene = makeScene(record, graphSource);
    view = { azimuth: 34, elevation: 18, zoom: 1 };
    selectedCriticalPoint = null;
    hoveredCriticalPoint = null;
    graph.setAttribute("aria-label", "Rotatable three-dimensional molecular scene for case " + record.case + ", " + record.label + ". Drag to rotate, use arrow keys to rotate, plus and minus to zoom, and 0 to reset.");
    renderPatchControls();
    renderSymmetryControls();
    renderFieldPlaneControls();
    setSceneRange();
    const pieces = ["Case " + record.case + " · " + record.label, "geometry: " + scene.geometrySource];
    if (scene.geometryNote) pieces.push("geometry status: " + scene.geometryNote);
    if (scene.atoms.length) pieces.push(scene.atoms.length + " recorded molecular centers");
    if (scene.paths.length) pieces.push(scene.paths.length + " archived bond-path branches");
    if (scene.cps.length) pieces.push(scene.cps.length + " recorded critical points");
    if (scene.ias.length) pieces.push(scene.ias.length + " drawable computed IAS mesh patches");
    else pieces.push("IAS: " + (scene.iasStatus || "no computed mesh recorded"));
    if (scene.symmetryPlanes.length) pieces.push(scene.symmetryPlanes.length + " recorded geometry-reflection planes");
    if (scene.symmetryPlaneFamilies.length) pieces.push(scene.symmetryPlaneFamilies.length + " recorded symmetry-plane families");
    if (scene.fieldPlanes.length) pieces.push(scene.fieldPlanes.length + " sampled scalar planes");
    else if (scene.fieldPlaneStatus) pieces.push("scalar planes: " + scene.fieldPlaneStatus);
    if (!scene.atoms.length && !scene.cps.length && !scene.paths.length && !scene.ias.length && !scene.fieldPlanes.length) pieces.push("No exact spatial coordinates are available, so no structure is drawn.");
    if ((!scene.ias.length || !scene.fieldPlanes.length) && sceneDataNotice) pieces.push(sceneDataNotice);
    if (sceneDetailMessages.has(record.case)) pieces.push(sceneDetailMessages.get(record.case));
    sceneStatus.textContent = pieces.join(" · ");
    if (scene.atoms.length || scene.cps.length || scene.paths.length || scene.ias.length || scene.fieldPlanes.length) {
      graph.closest("figure").querySelector("figcaption").textContent = "" + scene.atoms.length + " recorded molecular centers, " + scene.paths.length + " archived bond-path branches, and " + scene.cps.length + " critical points · " + graphSource.label + ". Only recorded coordinates and mesh samples are drawn.";
    } else {
      graph.closest("figure").querySelector("figcaption").textContent = "This case has no exact spatial coordinates in the available record. Its inventory, provenance, and archived analysis status remain available below.";
    }
    sceneReadout.textContent = scene.cps.length ? "Point at or select a recorded critical point to read its values." : "No critical-point coordinates are present in the selected topology.";
    drawScene();
  }
  function resetView() {
    view = { azimuth: 34, elevation: 18, zoom: 1 };
    selectedCriticalPoint = null;
    hoveredCriticalPoint = null;
    drawScene();
  }
  function attachSceneControls() {
    [atomsToggle, bondsToggle, cpsToggle].forEach((control) => control.addEventListener("change", drawScene));
    planeToggle.addEventListener("change", drawScene);
    planeAxis.addEventListener("change", updatePlanePosition);
    planeOffset.addEventListener("input", updatePlanePosition);
    document.getElementById("scene-tilt-up").addEventListener("click", () => { view.elevation = Math.min(88, view.elevation + 10); drawScene(); });
    document.getElementById("scene-tilt-down").addEventListener("click", () => { view.elevation = Math.max(-88, view.elevation - 10); drawScene(); });
    document.getElementById("scene-zoom-in").addEventListener("click", () => { view.zoom = Math.min(4, view.zoom * 1.2); drawScene(); });
    document.getElementById("scene-zoom-out").addEventListener("click", () => { view.zoom = Math.max(0.55, view.zoom / 1.2); drawScene(); });
    document.getElementById("scene-reset").addEventListener("click", resetView);
    graph.addEventListener("pointerdown", (event) => {
      drag = { x: event.clientX, y: event.clientY, azimuth: view.azimuth, elevation: view.elevation, moved: false };
      graph.focus();
      if (graph.setPointerCapture) graph.setPointerCapture(event.pointerId);
    });
    graph.addEventListener("pointermove", (event) => {
      if (drag) {
        const dx = event.clientX - drag.x, dy = event.clientY - drag.y;
        if (Math.abs(dx) + Math.abs(dy) > 3) drag.moved = true;
        view.azimuth = drag.azimuth - dx * 0.5;
        view.elevation = Math.max(-88, Math.min(88, drag.elevation + dy * 0.5));
        drawScene();
      } else {
        const rect = graph.getBoundingClientRect();
        updatePointerReadouts(event.clientX - rect.left, event.clientY - rect.top);
      }
    });
    graph.addEventListener("pointerup", (event) => {
      if (!drag) return;
      const wasClick = !drag.moved;
      drag = null;
      if (wasClick) {
        const rect = graph.getBoundingClientRect();
        const cp = closestCriticalPoint(event.clientX - rect.left, event.clientY - rect.top);
        if (cp) { selectedCriticalPoint = cp; sceneReadout.textContent = criticalPointText(cp); drawScene(); }
      }
    });
    graph.addEventListener("pointercancel", () => { drag = null; });
    graph.addEventListener("wheel", (event) => {
      event.preventDefault();
      view.zoom = Math.max(0.55, Math.min(4, view.zoom * Math.exp(-event.deltaY * 0.001)));
      drawScene();
    }, { passive: false });
    graph.addEventListener("keydown", (event) => {
      const rotation = { ArrowLeft: [-8, 0], ArrowRight: [8, 0], ArrowUp: [0, -8], ArrowDown: [0, 8] }[event.key];
      if (rotation) {
        event.preventDefault(); view.azimuth += rotation[0]; view.elevation = Math.max(-88, Math.min(88, view.elevation + rotation[1])); drawScene();
      } else if (event.key === "+" || event.key === "=") {
        event.preventDefault(); view.zoom = Math.min(4, view.zoom * 1.2); drawScene();
      } else if (event.key === "-") {
        event.preventDefault(); view.zoom = Math.max(0.55, view.zoom / 1.2); drawScene();
      } else if (event.key === "0" || event.key === "Home") {
        event.preventDefault(); resetView();
      }
    });
    window.addEventListener("resize", drawScene);
    if (window.ResizeObserver) {
      sceneResizeObserver = new window.ResizeObserver(drawScene);
      sceneResizeObserver.observe(graph);
    }
  }
  attachSceneControls();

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
    addDefinition("Scene coordinate source", scene ? scene.geometrySource : "not available");
    if (scene && scene.geometrySourceDetails) addDefinition("Geometry source provenance", scene.geometrySourceDetails);
    if (scene && scene.geometryNote) addDefinition("Geometry status", scene.geometryNote);
    if (scene && scene.iasStatus) addDefinition("IAS mesh status", scene.iasStatus);
    if (record.planes_status) addDefinition("Sampled scalar-plane status", geometryStatusText(record.planes_status));
    if (Array.isArray(record.planes)) record.planes.forEach((plane, i) => {
      const source = [plane.label || "Sampled plane", plane.field || "recorded field", plane.unit || "", plane.wfx_sha256 ? "WFX SHA-256 " + plane.wfx_sha256 : ""].filter(Boolean).join(" · ");
      addDefinition("Scalar plane " + (i + 1), source);
    });
    if (record.symmetry_planes_status) addDefinition("Symmetry-plane status", geometryStatusText(record.symmetry_planes_status));
    if (Array.isArray(record.symmetry_planes)) record.symmetry_planes.forEach((plane, i) => {
      const geometryEvidence = plane.evidence && plane.evidence.status ? "geometry " + plane.evidence.status : "geometry evidence not recorded";
      const densityEvidence = plane.density_evidence && plane.density_evidence.status ? " · density " + plane.density_evidence.status : "";
      const source = plane.density_evidence && plane.density_evidence.wfx_sha256 ? " · WFX SHA-256 " + plane.density_evidence.wfx_sha256 : "";
      addDefinition("Recorded reflection plane " + (i + 1), [plane.label || plane.id || "unlabelled plane", geometryEvidence + densityEvidence + source].filter(Boolean).join(" · "));
    });
    if (Array.isArray(record.symmetry_plane_families)) record.symmetry_plane_families.forEach((family, i) => {
      const status = family.evidence && family.evidence.status ? " · " + family.evidence.status : "";
      addDefinition("Recorded plane family " + (i + 1), (family.label || family.family || "plane family") + status);
    });
    if (record.sample_provenance) addDefinition("Sample provenance", valueSummary(record.sample_provenance) || geometryStatusText(record.sample_provenance));
    if (record.detail_file) {
      addDefinition("Scene detail record", record.detail_file + " · SHA-256 " + text(record.detail_sha256));
      addDefinition("Scene detail verification", sceneDetailCache.has(record.case) ? "detail hash and catalogue binding verified on selection" : sceneDetailMessages.get(record.case) || "detail is loaded when this case is selected");
    }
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
      if (record.topology_status && !record.topology_only) {
        const status = record.topology_status;
        addDefinition("Archived topology-only index status", [status.status, status.search_flags !== undefined ? "search flags " + status.search_flags : "", status.euler !== undefined ? "Euler " + status.euler : ""].filter((part) => part !== undefined && part !== null && String(part).trim()).join(" · "));
      }
      if (record.input_resolution) addDefinition("Input resolution", record.input_resolution);
      if (record.inventory_reason) addDefinition("Why not ready", record.inventory_reason);
      if (record.topology_only) {
        addDefinition("Stored topology-only status", text(record.topology_only.status));
        addDefinition("Topology-only WFX SHA-256", text(record.topology_only.wfx_sha256));
        addDefinition("Topology-only library SHA-256", text(record.topology_only.library_sha256));
        addDefinition("Archived topology-only field selector", text(record.topology_only.density_field));
      }
    }
  }

  function warningsFor(record, graphSource) {
    const notes = [];
    if (record.analysis === null) {
      notes.push("No AIM basin replay is present for this case and the selected library build.");
      if (record.topology_status && !record.topology_only) {
        const status = record.topology_status;
        const fields = [status.status, status.search_flags !== undefined ? `search flags ${status.search_flags}` : "", status.euler !== undefined ? `Euler ${status.euler}` : ""].filter((part) => part !== undefined && part !== null && String(part).trim());
        notes.push(`An archived topology-only record is available (${fields.join(" · ")}); it contains no basin values.`);
      }
      if (record.topology_only) notes.push("A separate topology-only record is available and is shown without basin values.");
    }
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

  function renderSelectedCase(record) {
    document.getElementById("case-title").textContent = `Case ${record.case} · ${record.label}`;
    document.getElementById("case-summary").textContent = statusText(record);
    const graphSource = graphSourceForRecord(record);
    document.getElementById("case-warning").textContent = warningsFor(record, graphSource);
    renderScene(record, graphSource);
    renderContours(record, graphSource);
    drawBasins(record);
    drawCriticalPoints(record, graphSource);
    renderProvenance(record);
    renderFiles(record);
  }

  function selectCase(record, scroll) {
    activeCase = record;
    const revision = ++sceneSelectionRevision;
    renderSelectedCase(record);
    drawList();
    if (scroll) {
      history.replaceState(null, "", `#case-${record.case}`);
      detail.scrollIntoView({ behavior: "smooth", block: "start" });
    }
    if (sceneIndexVerified && record.detail_file) {
      if (sceneDetailCache.has(record.case)) {
        mergeCaseDetail(record, sceneDetailCache.get(record.case));
        renderSelectedCase(record);
      } else {
        sceneDetailMessages.set(record.case, "Loading the selected case's verified archived geometry, topology, meshes, and sampled planes.");
        sceneStatus.textContent += " · " + sceneDetailMessages.get(record.case);
        loadCaseDetail(record, revision);
      }
    }
  }

  function renderContours(record, graphSource) {
    const container = document.getElementById("dirac-zoo-contours");
    const api = window.DiracZooContours;
    if (!container) return;
    if (!api || typeof api.mount !== "function" || typeof api.update !== "function") {
      container.textContent = "The archived 2D contour viewer is unavailable in this build. The case inventory, topology table, and 3D scene remain available.";
      return;
    }
    const options = {
      geometry: record.geometry || null,
      geometry_status: record.geometry_status || null,
      ias: record.ias || null,
      topology: graphSource.topology || {},
      topology_label: graphSource.label,
      basins: record.analysis && Array.isArray(record.analysis.basins) ? record.analysis.basins : [],
      planes: Array.isArray(record.planes) ? record.planes : [],
      planes_status: record.planes_status || null,
      sample_provenance: record.sample_provenance || null,
      symmetry_planes: Array.isArray(record.plane_symmetry_annotations) ? record.plane_symmetry_annotations : [],
      spatial_symmetry_planes: Array.isArray(record.symmetry_planes) ? record.symmetry_planes : [],
      symmetry_plane_families: Array.isArray(record.symmetry_plane_families) ? record.symmetry_plane_families : [],
      symmetry_planes_status: record.symmetry_planes_status || null
    };
    try {
      if (contoursMounted) api.update(container, record, options);
      else { api.mount(container, record, options); contoursMounted = true; }
    } catch (error) {
      container.textContent = "The archived 2D contour view could not render this case: " + error.message + ". The 3D scene and recorded values remain available.";
    }
  }

  search.addEventListener("input", drawList);
  filter.addEventListener("change", drawList);

  async function catalogueSha256(raw) {
    if (!window.crypto || !window.crypto.subtle || !window.TextEncoder) return null;
    const digest = await window.crypto.subtle.digest("SHA-256", new window.TextEncoder().encode(raw));
    return Array.from(new Uint8Array(digest)).map((byte) => byte.toString(16).padStart(2, "0")).join("");
  }
  function mergeSceneRecords(documentData) {
    const records = new Map(cases.map((record) => [record.case, record]));
    const allowed = ["geometry", "geometry_status", "ias", "planes_status", "detail_file", "detail_sha256", "planes", "sample_provenance", "symmetry_planes", "symmetry_planes_status", "symmetry_plane_families", "plane_symmetry_annotations", "topology_only", "topology_status"];
    for (const source of documentData.cases) {
      const target = records.get(source.case);
      if (!target) continue;
      for (const key of allowed) if (Object.prototype.hasOwnProperty.call(source, key)) target[key] = source[key];
    }
  }
  function mergeCaseDetail(record, detailData) {
    const allowed = ["ias", "planes", "planes_status", "sample_provenance", "topology_only", "symmetry_planes", "symmetry_planes_status", "symmetry_plane_families", "plane_symmetry_annotations"];
    for (const key of allowed) if (Object.prototype.hasOwnProperty.call(detailData, key)) record[key] = detailData[key];
  }
  async function fetchCaseDetail(record) {
    if (typeof record.detail_file !== "string" || !/^scenes\/[A-Za-z0-9._/-]+\.json$/.test(record.detail_file) || record.detail_file.split("/").some((part) => part === ".." || part === "." || part === "")) throw new Error("invalid detail filename");
    if (typeof record.detail_sha256 !== "string" || !/^[0-9a-f]{64}$/.test(record.detail_sha256)) throw new Error("missing detail hash");
    if (!window.crypto || !window.crypto.subtle || !window.TextEncoder) throw new Error("this browser cannot verify the detail hash");
    const response = await fetch("data/" + record.detail_file);
    if (response.ok === false) throw new Error("HTTP " + response.status);
    const raw = await response.text();
    if (await catalogueSha256(raw) !== record.detail_sha256) throw new Error("detail SHA-256 mismatch");
    const detailData = JSON.parse(raw);
    if (detailData.schema !== "aim.dirac-zoo.scene.v1" || detailData.case !== record.case || detailData.catalogue_sha256 !== sceneCatalogueSha) throw new Error("detail schema, case ID, or catalogue hash mismatch");
    return detailData;
  }
  async function loadCaseDetail(record, revision) {
    try {
      let detailData = sceneDetailCache.get(record.case);
      if (!detailData) {
        let pending = sceneDetailRequests.get(record.case);
        if (!pending) {
          pending = fetchCaseDetail(record);
          sceneDetailRequests.set(record.case, pending);
        }
        try { detailData = await pending; }
        finally { if (sceneDetailRequests.get(record.case) === pending) sceneDetailRequests.delete(record.case); }
        sceneDetailCache.set(record.case, detailData);
      }
      mergeCaseDetail(record, detailData);
      sceneDetailMessages.delete(record.case);
      if (activeCase && activeCase.case === record.case && revision === sceneSelectionRevision) renderSelectedCase(record);
    } catch (error) {
      sceneDetailMessages.set(record.case, "Case detail was not loaded: " + error.message + "; the verified index and published analysis remain available.");
      if (activeCase && activeCase.case === record.case && revision === sceneSelectionRevision) renderSelectedCase(record);
    }
  }
  async function loadCatalogue() {
    const response = await fetch("data/cases.json");
    if (response.ok === false) throw new Error("HTTP " + response.status);
    const raw = await response.text();
    const documentData = JSON.parse(raw);
    cases = Array.isArray(documentData.cases) ? documentData.cases : [];
    const sidecarResponse = await fetch("data/scenes.json").catch(() => null);
    if (!sidecarResponse || sidecarResponse.ok === false) {
      sceneDataNotice = "Optional geometry, IAS, scalar-plane, symmetry-plane, and topology-only records are unavailable; archived analysis data are shown.";
    } else {
      try {
        const sidecar = await sidecarResponse.json();
        const digest = await catalogueSha256(raw);
        if (digest === null) {
          sceneDataNotice = "Optional scene records were not used because this browser cannot verify their catalogue hash; archived analysis data are shown.";
        } else if (sidecar.schema !== "aim.dirac-zoo.scenes.v1" || sidecar.catalogue_sha256 !== digest || !Array.isArray(sidecar.cases)) {
          sceneDataNotice = "Optional scene records failed schema or catalogue-hash verification; archived analysis data are shown.";
        } else {
          const sceneIds = sidecar.cases.map((record) => record.case);
          const caseIds = cases.map((record) => record.case);
          if (sceneIds.length !== caseIds.length || new Set(sceneIds).size !== sceneIds.length || caseIds.some((id) => sceneIds.includes(id) === false)) {
            sceneDataNotice = "Optional scene index does not account for this catalogue; archived analysis data are shown.";
          } else {
            mergeSceneRecords(sidecar);
            sceneCatalogueSha = digest;
            sceneIndexVerified = true;
            sceneDataNotice = "Optional scene index verified against the published catalogue; case detail is checked when selected.";
          }
        }
      } catch (error) {
        sceneDataNotice = "Optional scene records could not be read; archived analysis data are shown.";
      }
    }
    bundleLink.href = (window.QTAIM_DIRAC_DATA || "") + "dirac-zoo-data.zip";
    drawList();
    const match = window.location.hash.match(/^#case-(\d{3})$/);
    const selected = match ? cases.find((record) => record.case === match[1]) : null;
    if (!cases.length) throw new Error("the catalogue contains no cases");
    selectCase(selected || cases[0], false);
  }
  loadCatalogue().catch((error) => {
      count.textContent = `The case data could not be loaded: ${error.message}`;
      document.getElementById("case-warning").textContent = "Build or stage the DIRAC Zoo data bundle to populate this page.";
    });
})();
