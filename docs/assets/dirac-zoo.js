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
  const ascentTracesToggle = document.getElementById("scene-ascent-traces");
  const cpsToggle = document.getElementById("scene-cps");
  const planeToggle = document.getElementById("scene-plane-visible");
  const planeAxis = document.getElementById("scene-plane-axis");
  const planeOffset = document.getElementById("scene-plane-offset");
  const planePosition = document.getElementById("scene-plane-position");
  const iasControls = document.getElementById("ias-controls");
  const symmetryPlaneControls = document.getElementById("symmetry-plane-controls");
  const fieldPlaneControls = document.getElementById("field-plane-controls");
  const fieldPlaneReadout = document.getElementById("field-plane-readout");
  const panModeButton = document.getElementById("scene-pan-mode");
  const featuredO2Link = document.getElementById("featured-o2-link");
  let cases = [];
  let activeCase = null;
  let scene = null;
  let sceneDataNotice = "The optional scene-record sidecar has not been checked.";
  let view = { azimuth: 34, elevation: 18, zoom: 1, panX: 0, panY: 0 };
  let sceneExtent = 2;
  let screenCriticalPoints = [];
  let screenCenters = [];
  let selectedCriticalPoint = null;
  let drag = null;
  const activePointers = new Map();
  let pinch = null;
  let panMode = false;
  let hoveredCriticalPoint = null;
  let screenFieldBuckets = Object.create(null);
  let contoursMounted = false;
  let sceneResizeObserver = null;
  let sceneCatalogueSha = null;
  let sceneIndexVerified = false;
  let supplementIssue = "";
  let sceneSelectionRevision = 0;
  const sceneDetailCache = new Map();
  const sceneDetailRequests = new Map();
  const sceneDetailMessages = new Map();
  let oxygenSupplementPromise = null;
  let oxygenSupplementIssue = "";
  const criticalPointTbody = document.getElementById("critical-point-properties");
  const criticalPointCaption = document.getElementById("critical-point-caption");

  const symbols = ["", "H", "He", "Li", "Be", "B", "C", "N", "O", "F", "Ne", "Na", "Mg", "Al", "Si", "P", "S", "Cl", "Ar", "K", "Ca", "Sc", "Ti", "V", "Cr", "Mn", "Fe", "Co", "Ni", "Cu", "Zn", "Ga", "Ge", "As", "Se", "Br", "Kr", "Rb", "Sr", "Y", "Zr", "Nb", "Mo", "Tc", "Ru", "Rh", "Pd", "Ag", "Cd", "In", "Sn", "Sb", "Te", "I", "Xe", "Cs", "Ba", "La", "Ce", "Pr", "Nd", "Pm", "Sm", "Eu", "Gd", "Tb", "Dy", "Ho", "Er", "Tm", "Yb", "Lu", "Hf", "Ta", "W", "Re", "Os", "Ir", "Pt", "Au", "Hg", "Tl", "Pb", "Bi", "Po", "At", "Rn", "Fr", "Ra", "Ac", "Th", "Pa", "U", "Np", "Pu", "Am", "Cm", "Bk", "Cf", "Es", "Fm", "Md", "No", "Lr", "Rf", "Db", "Sg", "Bh", "Hs", "Mt", "Ds", "Rg", "Cn", "Nh", "Fl", "Mc", "Lv", "Ts", "Og"];
  const OXYGEN_SUPPLEMENT_SHA256 = "c5bdde3c51b606c83654d24d1fff350558afdbbaebaa58e5fe32bec4b02633df";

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
    if (record.analysis && record.analysis.supplement) aim = `archived ${record.analysis.supplement.method} replay supplement · not recomputed with QTAIM 1.10.0`;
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
      const saddle = point3(bond && bond.saddle_xyz_bohr) ? bond.saddle_xyz_bohr : null;
      for (const half of Array.isArray(bond.halves) ? bond.halves : []) {
        if (Array.isArray(half.xyz_bohr) && half.xyz_bohr.length > 1 && half.xyz_bohr.every(point3)) {
          const startMatchesSaddle = saddle && Math.hypot(...subtract(half.xyz_bohr[0], saddle)) <= 1e-6;
          paths.push({ points: half.xyz_bohr, directionVerified: Boolean(startMatchesSaddle) });
        }
      }
    }
    const ascentTraces = [];
    const traceRecords = record.ascent_traces && Array.isArray(record.ascent_traces.traces) ? record.ascent_traces.traces : [];
    for (const trace of traceRecords) {
      const rawPoints = trace && Array.isArray(trace.vertices_xyz_bohr) ? trace.vertices_xyz_bohr : [];
      if (rawPoints.length < 3 || !rawPoints.every(point3) || !point3(trace.seed_xyz_bohr) || !point3(trace.target_xyz_bohr)) continue;
      const startsAtSeed = Math.hypot(...subtract(rawPoints[0], trace.seed_xyz_bohr)) <= 1e-6;
      const endsAtTarget = Math.hypot(...subtract(rawPoints[rawPoints.length - 1], trace.target_xyz_bohr)) <= 1e-6;
      const trajectoryPoints = rawPoints.slice(0, -1);
      ascentTraces.push({ label: trace.id || "supplemental ascent trace", points: trajectoryPoints, directionVerified: startsAtSeed && endsAtTarget, orientation: trace.orientation || "", visible: startsAtSeed && endsAtTarget });
    }
    const iasRecord = record.ias && typeof record.ias === "object" ? record.ias : null;
    const ias = [];
    const iasWfxMatches = Boolean(iasRecord && record.wfx && iasRecord.wfx_sha256 && iasRecord.wfx_sha256 === record.wfx.sha256);
    for (const patch of iasRecord && Array.isArray(iasRecord.patches) ? iasRecord.patches : []) {
      if (!patch || !Array.isArray(patch.vertices_bohr) || !patch.vertices_bohr.every(point3)) continue;
      const triangles = (Array.isArray(patch.triangles) ? patch.triangles : []).filter((triangle) => Array.isArray(triangle) && triangle.length === 3 && triangle.every((i) => Number.isInteger(i) && i >= 0 && i < patch.vertices_bohr.length));
      if (!triangles.length) continue;
      const patchWfxMatches = Boolean(iasWfxMatches && patch.diagnostics && patch.diagnostics.wfx_sha256 === record.wfx.sha256);
      const defaultVisible = patchWfxMatches && iasRecord.status === "patch_available";
      ias.push({ label: patch.label || "IAS patch", vertices: patch.vertices_bohr, triangles, diagnostics: patch.diagnostics, values: patch.values, visible: defaultVisible, colorIndex: ias.length, provenanceMatchesWfx: patchWfxMatches });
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
      const signed = plane.signed === true;
      fieldPlanes.push({ label: plane.label || "Sampled plane", center: plane.center_bohr, axes: plane.axes, uRange: plane.u_range_bohr, vRange: plane.v_range_bohr, shape: [nv, nu], field: plane.field || "recorded field", unit: plane.unit || "", wfxSha: plane.wfx_sha256 || "", signed, grid, min, max, visible: false });
    }
    const allPoints = [];
    const geometryPoints = [];
    const auxiliaryPoints = [];
    atoms.forEach((atom) => { allPoints.push(atom.xyz); geometryPoints.push(atom.xyz); });
    cps.forEach((cp) => { allPoints.push(cp.xyz_bohr); geometryPoints.push(cp.xyz_bohr); });
    paths.forEach((path) => path.points.forEach((point) => { allPoints.push(point); geometryPoints.push(point); }));
    ascentTraces.forEach((trace) => trace.points.forEach((point) => { allPoints.push(point); geometryPoints.push(point); }));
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
      atoms, cps, paths, ascentTraces, ias, fieldPlanes, symmetryPlanes, symmetryPlaneFamilies, center, extent: sceneExtent, geometrySource,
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
  function fieldColor(value, min, max, signed = false) {
    if (signed && min < 0 && max > 0) {
      const neutral = [246, 246, 242];
      const endpoint = value < 0 ? [39, 104, 180] : [184, 48, 52];
      const bound = value < 0 ? min : max;
      const fraction = Math.max(0, Math.min(1, Math.abs(value / bound)));
      const rgb = endpoint.map((channel, i) => Math.round(channel + (neutral[i] - channel) * (value < 0 ? 1 - fraction : fraction)));
      return `rgb(${rgb[0]},${rgb[1]},${rgb[2]})`;
    }
    const t = max > min ? Math.max(0, Math.min(1, (value - min) / (max - min))) : 0.5;
    const red = Math.round(30 + 210 * t);
    const green = Math.round(132 + 38 * (1 - Math.abs(2 * t - 1)));
    const blue = Math.round(232 - 204 * t);
    return "rgb(" + red + "," + green + "," + blue + ")";
  }
  function addDirectionalArrow(primitives, pathPoints, project, lineColor, haloColor, fraction = 0.62) {
    if (!Array.isArray(pathPoints) || pathPoints.length < 4) return;
    const tipIndex = Math.max(2, Math.min(pathPoints.length - 1, Math.floor(pathPoints.length * fraction)));
    const back = project(pathPoints[tipIndex - 1]);
    const tip = project(pathPoints[tipIndex]);
    const dx = tip[0] - back[0], dy = tip[1] - back[1];
    const length = Math.hypot(dx, dy);
    if (length <= 1.5) return;
    const ux = dx / length, uy = dy / length, px = -uy, py = ux;
    const makeArrow = (arrowLength, halfWidth) => [
      [tip[0], tip[1], tip[2]],
      [tip[0] - ux * arrowLength + px * halfWidth, tip[1] - uy * arrowLength + py * halfWidth, tip[2]],
      [tip[0] - ux * arrowLength - px * halfWidth, tip[1] - uy * arrowLength - py * halfWidth, tip[2]]
    ];
    primitives.push({ kind: "arrow", points: makeArrow(10, 5.2), depth: tip[2], options: { fill: haloColor, alpha: 1 } });
    primitives.push({ kind: "arrow", points: makeArrow(7, 3.2), depth: tip[2], options: { fill: lineColor, alpha: 1 } });
  }
  function makeProjector(scene, width, height, scaleFactor) {
    const az = view.azimuth * Math.PI / 180, el = view.elevation * Math.PI / 180;
    const ca = Math.cos(az), sa = Math.sin(az), ce = Math.cos(el), se = Math.sin(el);
    return (scenePoint) => {
      const dx = scenePoint[0] - scene.center[0], dy = scenePoint[1] - scene.center[1], dz = scenePoint[2] - scene.center[2];
      const sx = -dx * sa + dy * ca;
      const depth = dx * ca + dy * sa;
      const up = dz * ce - depth * se;
      return [width / 2 + view.panX + sx * scaleFactor, height / 2 - 27 + view.panY - up * scaleFactor, depth * ce + dz * se];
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
    const scaleFactor = view.zoom * Math.min(width, Math.max(120, height - 64)) * 0.42 / sceneExtent;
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
        addPrimitive(primitives, "face", [a.xyz, b.xyz, c.xyz, d.xyz], { fill: fieldColor(avg, plane.min, plane.max, plane.signed), alpha: plane.signed ? 0.48 : 0.66 }, project);
      }
    }
    const iasColors = ["#866ee8", "#a351c3", "#df8c24", "#2b8f82", "#456ec0"];
    for (const patch of scene.ias) {
      if (!patch.visible) continue;
      for (const triangle of patch.triangles) addPrimitive(primitives, "face", triangle.map((i) => patch.vertices[i]), { fill: iasColors[patch.colorIndex % iasColors.length], alpha: 0.27 }, project);
    }
    if (bondsToggle.checked) {
      const pathHalo = styles.backgroundColor || "#ffffff";
      for (const path of scene.paths) {
        for (let i = 1; i < path.points.length; i += 1) {
          addPrimitive(primitives, "line", [path.points[i - 1], path.points[i]], { stroke: pathHalo, width: 5.6, alpha: 1 }, project);
          addPrimitive(primitives, "line", [path.points[i - 1], path.points[i]], { stroke: foreground, width: 2.5, alpha: 1 }, project);
        }
        if (path.directionVerified) addDirectionalArrow(primitives, path.points, project, foreground, pathHalo);
      }
    }
    if (ascentTracesToggle.checked) {
      const pathHalo = styles.backgroundColor || "#ffffff";
      const ascentColor = getComputedStyle(document.documentElement).getPropertyValue("--target").trim() || "#b3680d";
      for (const trace of scene.ascentTraces) {
        if (!trace.visible || !trace.directionVerified) continue;
        addPrimitive(primitives, "line", trace.points, { stroke: pathHalo, width: 5.8, alpha: 1, dash: [6, 4] }, project);
        addPrimitive(primitives, "line", trace.points, { stroke: ascentColor, width: 2.7, alpha: 1, dash: [6, 4] }, project);
        addDirectionalArrow(primitives, trace.points, project, ascentColor, pathHalo, 0.62);
      }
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
      if (primitive.kind === "face" || primitive.kind === "arrow") {
        sceneCtx.closePath();
        sceneCtx.fillStyle = options.fill;
        sceneCtx.fill();
      } else {
        sceneCtx.strokeStyle = options.stroke;
        sceneCtx.lineWidth = options.width;
        sceneCtx.setLineDash(Array.isArray(options.dash) ? options.dash : []);
        sceneCtx.stroke();
      }
    }
    sceneCtx.setLineDash([]);
    sceneCtx.globalAlpha = 1;
    const atomPoints = scene.atoms.map((atom) => ({ atom, point: project(atom.xyz) }));
    atomPoints.sort((a, b) => a.point[2] - b.point[2]);
    if (atomsToggle.checked) for (const entry of atomPoints) {
      const color = pointColor(entry.atom.symbol), p = entry.point;
      const radius = 8.5 * Math.max(0.82, Math.min(1.24, scaleFactor / 65));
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
    drawOrientation(width, height, scaleFactor, foreground, styles.backgroundColor || "#ffffff");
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
  function drawOrientation(width, height, scaleFactor, foreground, background) {
    const azimuth = view.azimuth * Math.PI / 180;
    const elevation = view.elevation * Math.PI / 180;
    const ca = Math.cos(azimuth), sa = Math.sin(azimuth);
    const ce = Math.cos(elevation), se = Math.sin(elevation);
    const ox = 40, oy = height - 24, length = 25;
    const panelX = 11, panelY = height - 72;
    sceneCtx.globalAlpha = 0.88;
    sceneCtx.fillStyle = background;
    sceneCtx.fillRect(panelX, panelY, 94, 60);
    sceneCtx.globalAlpha = 1;
    sceneCtx.strokeStyle = "rgba(110,125,140,0.38)";
    sceneCtx.lineWidth = 1;
    sceneCtx.strokeRect(panelX + 0.5, panelY + 0.5, 93, 59);

    const axes = [
      { vector: [1, 0, 0], label: "x", color: "#c7473f" },
      { vector: [0, 1, 0], label: "y", color: "#238448" },
      { vector: [0, 0, 1], label: "z", color: "#3265b4" }
    ];
    for (const axis of axes) {
      const [x, y, z] = axis.vector;
      const sx = -x * sa + y * ca;
      const depth = x * ca + y * sa;
      const up = z * ce - depth * se;
      const ex = ox + sx * length, ey = oy - up * length;
      const angle = Math.atan2(ey - oy, ex - ox);
      sceneCtx.beginPath();
      sceneCtx.moveTo(ox, oy);
      sceneCtx.lineTo(ex, ey);
      sceneCtx.strokeStyle = axis.color;
      sceneCtx.lineWidth = 2.2;
      sceneCtx.stroke();
      sceneCtx.beginPath();
      sceneCtx.moveTo(ex, ey);
      sceneCtx.lineTo(ex - 5 * Math.cos(angle - 0.48), ey - 5 * Math.sin(angle - 0.48));
      sceneCtx.lineTo(ex - 5 * Math.cos(angle + 0.48), ey - 5 * Math.sin(angle + 0.48));
      sceneCtx.closePath();
      sceneCtx.fillStyle = axis.color;
      sceneCtx.fill();
      sceneCtx.fillStyle = foreground;
      sceneCtx.font = "600 11px Inter, system-ui, sans-serif";
      sceneCtx.textAlign = "center";
      sceneCtx.textBaseline = "middle";
      sceneCtx.fillText(axis.label, ex + (sx >= 0 ? 6 : -6), ey + (up >= 0 ? -5 : 6));
    }

    const maxBarPixels = Math.max(36, Math.min(72, width - 138));
    const rawBohr = maxBarPixels / scaleFactor;
    const exponent = Math.floor(Math.log10(rawBohr));
    const mantissa = rawBohr / Math.pow(10, exponent);
    const niceMantissa = mantissa >= 5 ? 5 : mantissa >= 2 ? 2 : 1;
    const bohr = niceMantissa * Math.pow(10, exponent);
    const barPixels = Math.min(maxBarPixels, bohr * scaleFactor);
    const barX = width - barPixels - 17, barY = height - 25;
    sceneCtx.strokeStyle = foreground;
    sceneCtx.lineWidth = 2;
    sceneCtx.beginPath();
    sceneCtx.moveTo(barX, barY);
    sceneCtx.lineTo(barX + barPixels, barY);
    sceneCtx.moveTo(barX, barY - 4);
    sceneCtx.lineTo(barX, barY + 4);
    sceneCtx.moveTo(barX + barPixels, barY - 4);
    sceneCtx.lineTo(barX + barPixels, barY + 4);
    sceneCtx.stroke();
    sceneCtx.font = "500 11px Inter, system-ui, sans-serif";
    sceneCtx.textAlign = "center";
    sceneCtx.textBaseline = "bottom";
    sceneCtx.fillText(Number(bohr.toPrecision(2)) + " bohr", barX + barPixels / 2, barY - 6);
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
      const diagnostics = patch.diagnostics || {};
      const radius = Number.isFinite(diagnostics.radius_bohr) ? ` · radius ${number(diagnostics.radius_bohr, 4)} bohr` : "";
      const provenance = patch.provenanceMatchesWfx ? " · WFX-matched recorded patch" : " · WFX provenance mismatch; not enabled by default";
      label.appendChild(document.createTextNode(patch.label + " · " + patch.triangles.length + " triangles" + radius + " · finite sampled patch, not a full closed IAS" + provenance + (values ? " · " + values : "")));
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
      const valueText = number(plane.min, 7) + " to " + number(plane.max, 7) + (plane.unit ? " " + plane.unit : "") + (plane.signed ? " · signed: blue < 0, light = 0, red > 0" : "");
      label.appendChild(box);
      label.appendChild(document.createTextNode(plane.label + " · " + plane.field + " · " + valueText));
      fieldPlaneControls.appendChild(label);
    }
    const provenanceText = scene.fieldPlanes.map((plane) => plane.wfxSha ? plane.label + " WFX SHA-256 " + plane.wfxSha : "").filter(Boolean).join(" · ");
    fieldPlaneReadout.textContent = provenanceText || "Hover over a sampled grid point to read the archived field value.";
  }
  function renderScene(record, graphSource) {
    scene = makeScene(record, graphSource);
    view = { azimuth: 34, elevation: 18, zoom: 1, panX: 0, panY: 0 };
    drag = null;
    pinch = null;
    activePointers.clear();
    selectedCriticalPoint = null;
    hoveredCriticalPoint = null;
    ascentTracesToggle.disabled = scene.ascentTraces.length === 0;
    ascentTracesToggle.checked = scene.ascentTraces.some((trace) => trace.visible && trace.directionVerified);
    const pathDescription = scene.paths.length ? scene.paths.length + " archived bond-path halves with arrows from each bond critical point outward. " : "";
    const traceDescription = scene.ascentTraces.length ? scene.ascentTraces.length + " supplemental dashed density-ascent traces with arrows from seed to attractor. " : "";
    graph.setAttribute("aria-label", "Rotatable three-dimensional molecular scene for case " + record.case + ", " + record.label + ". " + pathDescription + traceDescription + "Drag to rotate, Shift-drag to pan, use arrow keys to rotate, Shift+arrow or W A S D to pan, plus and minus to zoom, and 0 to reset.");
    renderPatchControls();
    renderSymmetryControls();
    renderFieldPlaneControls();
    setSceneRange();
    const pieces = ["Case " + record.case + " · " + record.label, "geometry: " + scene.geometrySource];
    if (scene.geometryNote) pieces.push("geometry status: " + scene.geometryNote);
    if (scene.atoms.length) pieces.push(scene.atoms.length + " recorded molecular centers");
    if (scene.paths.length) pieces.push(scene.paths.length + " archived bond-path halves; arrows follow stored BCP-outward steepest-ascent order where verified");
    if (scene.ascentTraces.length) pieces.push(scene.ascentTraces.length + " supplemental sampled off-axis density-ascent trajectories; dashed arrows run from verified seeds to attractors");
    else if (oxygenSupplementIssue && record.case === "001") pieces.push(oxygenSupplementIssue);
    pieces.push("geometry-only connectivity: none inferred");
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
      graph.closest("figure").querySelector("figcaption").textContent = "" + scene.atoms.length + " recorded molecular centers, " + scene.paths.length + " archived bond-path halves, " + scene.ascentTraces.length + " supplemental sampled ascent trajectories, and " + scene.cps.length + " critical points · " + graphSource.label + ". Bond-path arrows follow stored order outward from each bond critical point; dashed supplemental arrows run from recorded off-axis seeds to density attractors. No geometry-only connectivity is inferred.";
    } else {
      graph.closest("figure").querySelector("figcaption").textContent = "This case has no exact spatial coordinates in the available record. Its inventory, provenance, and archived analysis status remain available below.";
    }
    sceneReadout.textContent = scene.cps.length ? "Point at or select a recorded critical point to read its values." : "No critical-point coordinates are present in the selected topology.";
    drawScene();
  }
  function resetView() {
    view = { azimuth: 34, elevation: 18, zoom: 1, panX: 0, panY: 0 };
    selectedCriticalPoint = null;
    hoveredCriticalPoint = null;
    drawScene();
  }
  function setPanMode(enabled) {
    panMode = enabled;
    panModeButton.setAttribute("aria-pressed", panMode ? "true" : "false");
    panModeButton.textContent = "Pan mode: " + (panMode ? "on" : "off");
    graph.classList.toggle("pan-mode", panMode);
  }
  function clampZoom(value) {
    return Math.max(0.55, Math.min(4, value));
  }
  function attachSceneControls() {
    [atomsToggle, bondsToggle, ascentTracesToggle, cpsToggle].forEach((control) => control.addEventListener("change", drawScene));
    planeToggle.addEventListener("change", drawScene);
    planeAxis.addEventListener("change", updatePlanePosition);
    planeOffset.addEventListener("input", updatePlanePosition);
    panModeButton.addEventListener("click", () => setPanMode(!panMode));
    featuredO2Link.addEventListener("click", (event) => {
      event.preventDefault();
      const record = cases.find((item) => item.case === "001");
      if (record) selectCase(record, true);
    });
    document.getElementById("scene-tilt-up").addEventListener("click", () => { view.elevation = Math.min(88, view.elevation + 10); drawScene(); });
    document.getElementById("scene-tilt-down").addEventListener("click", () => { view.elevation = Math.max(-88, view.elevation - 10); drawScene(); });
    document.getElementById("scene-zoom-in").addEventListener("click", () => { view.zoom = clampZoom(view.zoom * 1.2); drawScene(); });
    document.getElementById("scene-zoom-out").addEventListener("click", () => { view.zoom = clampZoom(view.zoom / 1.2); drawScene(); });
    document.getElementById("scene-reset").addEventListener("click", resetView);
    function beginDrag(pointerId, point, mode) {
      drag = {
        pointerId, x: point.x, y: point.y,
        azimuth: view.azimuth, elevation: view.elevation,
        panX: view.panX, panY: view.panY, moved: false, mode
      };
    }
    function beginPinch() {
      const ids = Array.from(activePointers.keys()).slice(0, 2);
      if (ids.length < 2) { pinch = null; return; }
      const a = activePointers.get(ids[0]), b = activePointers.get(ids[1]);
      pinch = {
        ids,
        midX: (a.x + b.x) / 2,
        midY: (a.y + b.y) / 2,
        distance: Math.max(1, Math.hypot(a.x - b.x, a.y - b.y)),
        zoom: view.zoom, panX: view.panX, panY: view.panY
      };
      drag = null;
    }
    graph.addEventListener("pointerdown", (event) => {
      if (event.pointerType === "mouse" && event.button !== 0) return;
      event.preventDefault();
      activePointers.set(event.pointerId, { x: event.clientX, y: event.clientY });
      graph.focus();
      if (graph.setPointerCapture) graph.setPointerCapture(event.pointerId);
      if (activePointers.size > 1) { beginPinch(); return; }
      beginDrag(event.pointerId, activePointers.get(event.pointerId), panMode || event.shiftKey ? "pan" : "rotate");
    });
    graph.addEventListener("pointermove", (event) => {
      if (activePointers.has(event.pointerId)) activePointers.set(event.pointerId, { x: event.clientX, y: event.clientY });
      if (pinch && pinch.ids.every((id) => activePointers.has(id))) {
        const a = activePointers.get(pinch.ids[0]), b = activePointers.get(pinch.ids[1]);
        const midpointX = (a.x + b.x) / 2, midpointY = (a.y + b.y) / 2;
        const distance = Math.max(1, Math.hypot(a.x - b.x, a.y - b.y));
        view.panX = pinch.panX + midpointX - pinch.midX;
        view.panY = pinch.panY + midpointY - pinch.midY;
        view.zoom = clampZoom(pinch.zoom * distance / pinch.distance);
        drawScene();
      } else if (drag && drag.pointerId === event.pointerId) {
        const dx = event.clientX - drag.x, dy = event.clientY - drag.y;
        if (Math.hypot(dx, dy) > 3) drag.moved = true;
        if (drag.mode === "pan") {
          view.panX = drag.panX + dx;
          view.panY = drag.panY + dy;
        } else {
          view.azimuth = drag.azimuth - dx * 0.5;
          view.elevation = Math.max(-88, Math.min(88, drag.elevation + dy * 0.5));
        }
        drawScene();
      } else {
        const rect = graph.getBoundingClientRect();
        updatePointerReadouts(event.clientX - rect.left, event.clientY - rect.top);
      }
    });
    function finishPointer(event, cancelled) {
      const wasClick = !cancelled && drag && drag.pointerId === event.pointerId && drag.mode === "rotate" && !drag.moved;
      activePointers.delete(event.pointerId);
      drag = null;
      pinch = null;
      if (wasClick) {
        const rect = graph.getBoundingClientRect();
        const cp = closestCriticalPoint(event.clientX - rect.left, event.clientY - rect.top);
        if (cp) { selectedCriticalPoint = cp; sceneReadout.textContent = criticalPointText(cp); drawScene(); }
      }
      if (activePointers.size > 1) beginPinch();
      else if (activePointers.size === 1) {
        const [pointerId, point] = activePointers.entries().next().value;
        beginDrag(pointerId, point, panMode ? "pan" : "rotate");
      }
    }
    graph.addEventListener("pointerup", (event) => finishPointer(event, false));
    graph.addEventListener("pointercancel", (event) => finishPointer(event, true));
    graph.addEventListener("wheel", (event) => {
      event.preventDefault();
      view.zoom = clampZoom(view.zoom * Math.exp(-event.deltaY * 0.001));
      drawScene();
    }, { passive: false });
    graph.addEventListener("keydown", (event) => {
      const rotation = { ArrowLeft: [-8, 0], ArrowRight: [8, 0], ArrowUp: [0, -8], ArrowDown: [0, 8] }[event.key];
      if (rotation) {
        event.preventDefault();
        if (event.shiftKey) { view.panX += rotation[0] * 3.5; view.panY += rotation[1] * 3.5; }
        else { view.azimuth += rotation[0]; view.elevation = Math.max(-88, Math.min(88, view.elevation + rotation[1])); }
        drawScene();
      } else if (["w", "a", "s", "d"].includes(event.key.toLowerCase())) {
        const pan = { w: [0, -28], a: [-28, 0], s: [0, 28], d: [28, 0] }[event.key.toLowerCase()];
        event.preventDefault(); view.panX += pan[0]; view.panY += pan[1]; drawScene();
      } else if (event.key === "+" || event.key === "=") {
        event.preventDefault(); view.zoom = clampZoom(view.zoom * 1.2); drawScene();
      } else if (event.key === "-") {
        event.preventDefault(); view.zoom = clampZoom(view.zoom / 1.2); drawScene();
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

  const preferredColorScheme = window.matchMedia ? window.matchMedia("(prefers-color-scheme: dark)") : null;
  if (preferredColorScheme) {
    if (preferredColorScheme.addEventListener) preferredColorScheme.addEventListener("change", drawScene);
    else if (preferredColorScheme.addListener) preferredColorScheme.addListener(drawScene);
  }
  if (window.MutationObserver) {
    new MutationObserver(drawScene).observe(document.documentElement, { attributes: true, attributeFilter: ["data-theme", "class", "style"] });
  }

  function renderFiles(record) {
    const box = document.getElementById("case-files");
    box.replaceChildren();
    const analysis = record.analysis;
    const archiveMembers = analysis && analysis.archive_members ? analysis.archive_members : {};
    if (record.oxygenSupplement) {
      box.appendChild(make("p", `Verified same-origin O₂ supplement asset: site/assets/dirac-zoo-oxygen.json · SHA-256 ${OXYGEN_SUPPLEMENT_SHA256}`));
      box.appendChild(make("p", "The supplement adds one signed full-spatial-density-Laplacian plane and six separately styled sampled off-axis density-gradient traces, all bound to the case WFX SHA-256."));
      const linkLine = document.createElement("p");
      const link = document.createElement("a");
      link.href = "../../assets/dirac-zoo-oxygen.json";
      link.textContent = "Download the raw O₂ Laplacian plane and ascent-trace JSON";
      linkLine.appendChild(link);
      box.appendChild(linkLine);
    }
    if (analysis && analysis.supplement) {
      const supplement = analysis.supplement;
      box.appendChild(make("p", `Archived analysis supplement; these source replay files are not members of the frozen 1.10.0 ZIP.`));
      box.appendChild(make("p", `Source replay WFX SHA-256: ${text(supplement.wfx_sha256)}`));
      box.appendChild(make("p", `Source result.json SHA-256: ${text(supplement.result_sha256)}`));
      box.appendChild(make("p", `Source aim.json SHA-256: ${text(supplement.aim_json_sha256)}`));
      box.appendChild(make("p", `Source aim.h5 SHA-256: ${text(supplement.aim_hdf5_sha256)}`));
    }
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
    if (record.oxygenSupplement) {
      const supplement = record.oxygenSupplement;
      const source = supplement.property_provenance || {};
      const field = source.field || {};
      const method = source.method || {};
      const traceProvenance = supplement.ascent_traces && supplement.ascent_traces.provenance ? supplement.ascent_traces.provenance : {};
      addDefinition("Verified oxygen supplement asset", `site/assets/dirac-zoo-oxygen.json · SHA-256 ${OXYGEN_SUPPLEMENT_SHA256}`);
      addDefinition("Laplacian field and scope", `${supplement.property_plane.field} · ${supplement.property_plane.unit} · ${source.quantity && source.quantity.display_interpretation ? source.quantity.display_interpretation : "sampled scalar field"}`);
      addDefinition("Laplacian source method", `${text(field.hamiltonian)} · ${text(method.api)} · ${text(method.derivative)}`);
      addDefinition("Ascent-trace field and method", `${text(supplement.ascent_traces.field)} · ${text(supplement.ascent_traces.provenance && supplement.ascent_traces.provenance.trajectory_method)}`);
      addDefinition("O₂ supplement WFX binding", `${text(supplement.wfx_sha256)} · QTAIM source ${text(traceProvenance.qtaim_source_commit)} · library SHA-256 ${text(traceProvenance.qtaim_library_sha256)}`);
    }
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
      if (analysis.supplement) {
        const supplement = analysis.supplement;
        addDefinition("AIM record", "independently verified archived supplement; not recomputed with the 1.10.0 release library");
        addDefinition("Electronic method", text(supplement.method));
        addDefinition("Archived source", `${text(supplement.source)} · ${text(supplement.input)} · ${text(supplement.geometry)}`);
        addDefinition("Archived QTAIM library revision", `${text(supplement.library_commit)} · SHA-256 ${text(supplement.library_sha256)}`);
        addDefinition("Archived replay artifact hashes", `result.json ${text(supplement.result_sha256)} · aim.json ${text(supplement.aim_json_sha256)} · aim.h5 ${text(supplement.aim_hdf5_sha256)}`);
        addDefinition("Archive status", "supplement is displayed from a separately audited replay object; its JSON/HDF5 artifacts are not in the frozen release ZIP");
      }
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
    if (record.case === "001" && oxygenSupplementIssue) notes.push(oxygenSupplementIssue);
    if (record.case === "001" && record.oxygenSupplement) notes.push("The additional signed scalar layer is the full three-dimensional Laplacian of J_e^0 sampled on u1-u2; it is not the two-dimensional Laplacian of the plotted plane. The six dashed off-axis trajectories are sampled density-gradient ascents bound to this case's WFX; they are distinct from the archived BCP bond paths and do not assign basin boundaries.");
    if (record.case === "012" && supplementIssue) notes.push(supplementIssue);
    if (record.analysis && record.analysis.supplement) {
      notes.push("This is a separately audited archived PBE 4C-DC replay of the full J0 = rho_L + rho_S density; it is not a QTAIM 1.10.0 rerun. The recorded search found 5 attractors and 4 bond critical points with flags 0 and Euler 1; this is a search outcome, not an exhaustive topology certificate. Basin values and the raw electron closure are shown as computed. No IAS patch is available for methane.");
    } else if (record.analysis === null) {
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
    if (record.case === "001" && !record.oxygenSupplement && !oxygenSupplementIssue) loadOxygenSupplement(record, revision);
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
      if (record.case === "001") {
        const selector = container.querySelector(".dzc-plane-select");
        const preferredPlane = record.oxygenSupplement && record.oxygenSupplement.property_plane
          ? record.oxygenSupplement.property_plane.label
          : "u2-u3";
        if (selector && Array.from(selector.options).some((option) => option.value === preferredPlane) && selector.value !== preferredPlane) {
          selector.value = preferredPlane;
          selector.dispatchEvent(new Event("change", { bubbles: true }));
        }
      }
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
  function appendOxygenSupplementPlane(record) {
    const plane = record && record.oxygenSupplement && record.oxygenSupplement.property_plane;
    if (!plane) return;
    const planes = Array.isArray(record.planes) ? record.planes : [];
    if (planes.some((item) => item && item.label === plane.label && item.wfx_sha256 === plane.wfx_sha256)) return;
    record.planes = planes.concat([plane]);
  }
  async function fetchOxygenSupplement(record) {
    if (!window.crypto || !window.crypto.subtle || !window.TextEncoder) throw new Error("this browser cannot verify the supplement SHA-256");
    const response = await fetch("../../assets/dirac-zoo-oxygen.json");
    if (!response.ok) throw new Error("HTTP " + response.status);
    const raw = await response.text();
    if (await catalogueSha256(raw) !== OXYGEN_SUPPLEMENT_SHA256) throw new Error("asset SHA-256 mismatch");
    const payload = JSON.parse(raw);
    const plane = payload.property_plane;
    const traces = payload.ascent_traces;
    const rows = plane && Array.isArray(plane.shape) ? Math.round(plane.shape[0]) : 0;
    const columns = plane && Array.isArray(plane.shape) ? Math.round(plane.shape[1]) : 0;
    if (payload.schema !== "qtaim.dirac-zoo-oxygen-supplement.v1" || payload.case !== "001") throw new Error("supplement schema or case ID mismatch");
    if (!record.wfx || payload.wfx_sha256 !== record.wfx.sha256) throw new Error("supplement WFX does not match the catalogue record");
    if (!plane || plane.wfx_sha256 !== record.wfx.sha256 || plane.signed !== true) throw new Error("property-plane WFX or signed-field binding mismatch");
    if (rows < 2 || columns < 2 || !Array.isArray(plane.values) || plane.values.length !== rows * columns || !plane.values.every((value) => typeof value === "number" && Number.isFinite(value))) throw new Error("property-plane dimensions or scalar values are invalid");
    if (!Array.isArray(plane.axes) || plane.axes.length !== 2 || !plane.axes.every(point3) || !point3(plane.center_bohr)) throw new Error("property-plane axes or center are invalid");
    if (!Array.isArray(plane.u_range_bohr) || plane.u_range_bohr.length !== 2 || !plane.u_range_bohr.every(Number.isFinite) || !(plane.u_range_bohr[1] > plane.u_range_bohr[0])) throw new Error("property-plane u range is invalid");
    if (!Array.isArray(plane.v_range_bohr) || plane.v_range_bohr.length !== 2 || !plane.v_range_bohr.every(Number.isFinite) || !(plane.v_range_bohr[1] > plane.v_range_bohr[0])) throw new Error("property-plane v range is invalid");
    if (!traces || traces.schema !== "qtaim.dirac-zoo.off-axis-ascent-sample.v1" || traces.case !== "001" || !Array.isArray(traces.traces) || traces.traces.length !== 6 || !traces.provenance || traces.provenance.wfx_sha256 !== record.wfx.sha256) throw new Error("ascent-trace schema or WFX binding mismatch");
    for (const trace of traces.traces) {
      const points = trace && trace.vertices_xyz_bohr;
      if (!Array.isArray(points) || points.length < 3 || !points.every(point3) || !point3(trace.seed_xyz_bohr) || !point3(trace.target_xyz_bohr)) throw new Error("trace coordinates failed validation");
      if (Math.hypot(...subtract(points[0], trace.seed_xyz_bohr)) > 1e-6 || Math.hypot(...subtract(points[points.length - 1], trace.target_xyz_bohr)) > 1e-6) throw new Error("trace direction endpoints failed validation");
    }
    return payload;
  }
  async function loadOxygenSupplement(record, revision) {
    if (!oxygenSupplementPromise) oxygenSupplementPromise = fetchOxygenSupplement(record);
    try {
      const payload = await oxygenSupplementPromise;
      record.oxygenSupplement = payload;
      record.ascent_traces = payload.ascent_traces;
      appendOxygenSupplementPlane(record);
      oxygenSupplementIssue = "";
      if (activeCase && activeCase.case === "001" && revision === sceneSelectionRevision) renderSelectedCase(record);
    } catch (error) {
      oxygenSupplementIssue = "The optional oxygen property-plane and ascent-trace asset is not displayed because verification failed: " + error.message + ". The original density planes, paths, and IAS remain available.";
      if (activeCase && activeCase.case === "001" && revision === sceneSelectionRevision) renderSelectedCase(record);
    }
  }
  async function applyEmbeddedSupplement() {
    const element = document.getElementById("dirac-zoo-aim-supplement-012");
    if (!element) return;
    try {
      const expected = element.getAttribute("data-sha256");
      if (!/^[0-9a-f]{64}$/.test(expected || "")) throw new Error("no valid pinned digest");
      const raw = element.textContent.trim();
      if (await catalogueSha256(raw) !== expected) throw new Error("pinned digest mismatch");
      const supplement = JSON.parse(raw);
      const record = cases.find((item) => item.case === "012");
      const analysis = supplement.analysis;
      const metadata = analysis && analysis.supplement;
      if (supplement.schema !== "aim.dirac-zoo.archived-supplement.v1" || supplement.case !== "012" || !record || record.analysis !== null || !record.wfx || record.wfx.sha256 !== supplement.wfx_sha256 || !analysis || !metadata || metadata.wfx_sha256 !== supplement.wfx_sha256 || !/^[0-9a-f]{64}$/.test(metadata.result_sha256 || "") || !/^[0-9a-f]{64}$/.test(metadata.aim_json_sha256 || "") || !/^[0-9a-f]{64}$/.test(metadata.aim_hdf5_sha256 || "")) throw new Error("schema, case ID, artifact hash, or WFX binding mismatch");
      record.analysis = analysis;
    } catch (error) {
      supplementIssue = "The optional case 012 archived analysis supplement failed its integrity check and is not displayed: " + error.message + ". The published catalogue and matching scalar planes remain available.";
    }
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
    appendOxygenSupplementPlane(record);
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
    await applyEmbeddedSupplement();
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
