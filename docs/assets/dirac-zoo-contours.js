(() => {
  "use strict";

  const SVG_NS = "http://www.w3.org/2000/svg";
  const COLORS = [
    "#313695", "#3e64ac", "#4c8fbd", "#6bb7a6", "#93ce85", "#c2df62",
    "#e8e34d", "#f7c844", "#f49b38", "#e76b35", "#cc3f3f", "#9e2a55",
    "#702c70", "#482878", "#3b1f59", "#261447"
  ];
  const PATCH_COLORS = ["#bc3f33", "#8d4dac", "#1c827b", "#c17d19", "#3f65ad"];
  const WIDTH = 760;
  const HEIGHT = 550;
  const PLOT = { left: 76, right: 24, top: 22, bottom: 66 };
  const states = new WeakMap();

  function element(name, content, className) {
    const node = document.createElement(name);
    if (className) node.className = className;
    if (content !== undefined && content !== null) node.textContent = String(content);
    return node;
  }

  function svgElement(name, attrs) {
    const node = document.createElementNS(SVG_NS, name);
    Object.keys(attrs || {}).forEach((key) => node.setAttribute(key, String(attrs[key])));
    return node;
  }

  function isFinitePoint(point) {
    return Array.isArray(point) && point.length >= 3 && point.slice(0, 3).every((value) => Number.isFinite(value));
  }

  function dot(a, b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
  function subtract(a, b) { return [a[0] - b[0], a[1] - b[1], a[2] - b[2]]; }
  function cross(a, b) { return [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]; }
  function norm(a) { return Math.hypot(a[0], a[1], a[2]); }

  function validPlane(plane) {
    if (!plane || !isFinitePoint(plane.center_bohr) || !Array.isArray(plane.axes) || plane.axes.length !== 2 || !plane.axes.every(isFinitePoint)) return false;
    if (!Array.isArray(plane.shape) || plane.shape.length !== 2) return false;
    const rows = Math.round(plane.shape[0]);
    const columns = Math.round(plane.shape[1]);
    if (rows < 2 || columns < 2 || !Array.isArray(plane.values) || plane.values.length !== rows * columns) return false;
    if (!plane.values.every((value) => typeof value === "number" && Number.isFinite(value))) return false;
    const u = plane.u_range_bohr;
    const v = plane.v_range_bohr;
    return Array.isArray(u) && u.length === 2 && u.every(Number.isFinite) && u[1] > u[0]
      && Array.isArray(v) && v.length === 2 && v.every(Number.isFinite) && v[1] > v[0];
  }

  function planeRows(plane) { return Math.round(plane.shape[0]); }
  function planeColumns(plane) { return Math.round(plane.shape[1]); }
  function planeValue(plane, row, column) { return plane.values[row * planeColumns(plane) + column]; }

  // Water is drawn with the oxygen above the hydrogens. The signs of a plane's axes come from the symmetry analysis
  // and carry no meaning; where the maximum of a water plane's lower half is more than twice that of its upper half
  // (the oxygen below the center line), v is reversed, which reverses the second axis and the order of the rows.
  // The plane, its samples and everything drawn on it are unchanged.
  function isWater(caseRecord) { return /^h2o\b/i.test(String((caseRecord && caseRecord.label) || "")); }

  function uprightPlane(plane) {
    const rows = planeRows(plane);
    const columns = planeColumns(plane);
    let below = -Infinity;
    let above = -Infinity;
    for (let row = 0; row < rows; row += 1) {
      if (2 * row === rows - 1) continue;
      for (let column = 0; column < columns; column += 1) {
        const value = planeValue(plane, row, column);
        if (2 * row < rows - 1) below = Math.max(below, value);
        else above = Math.max(above, value);
      }
    }
    if (!(below > 2 * above)) return plane;
    const values = [];
    for (let row = rows - 1; row >= 0; row -= 1) {
      for (let column = 0; column < columns; column += 1) values.push(planeValue(plane, row, column));
    }
    return Object.assign({}, plane, {
      axes: [plane.axes[0], plane.axes[1].map((component) => -component)],
      v_range_bohr: [-plane.v_range_bohr[1], -plane.v_range_bohr[0]],
      values,
      v_reversed: true
    });
  }

  function interpolate(a, b, valueA, valueB, level) {
    const denominator = valueB - valueA;
    const fraction = denominator === 0 ? 0.5 : Math.max(0, Math.min(1, (level - valueA) / denominator));
    return [a[0] + fraction * (b[0] - a[0]), a[1] + fraction * (b[1] - a[1])];
  }

  // Returns cell segments in plane coordinates. Ambiguous 5/10 cells use the
  // bilinear cell-center value, with a fixed tie rule, so identical inputs
  // always produce identical contour topology.
  function marchingSquares(plane, level) {
    if (!validPlane(plane) || !Number.isFinite(level)) return [];
    const rows = planeRows(plane);
    const columns = planeColumns(plane);
    const du = (plane.u_range_bohr[1] - plane.u_range_bohr[0]) / (columns - 1);
    const dv = (plane.v_range_bohr[1] - plane.v_range_bohr[0]) / (rows - 1);
    const segments = [];
    for (let row = 0; row < rows - 1; row += 1) {
      const v0 = plane.v_range_bohr[0] + row * dv;
      const v1 = v0 + dv;
      for (let column = 0; column < columns - 1; column += 1) {
        const u0 = plane.u_range_bohr[0] + column * du;
        const u1 = u0 + du;
        const points = [[u0, v0], [u1, v0], [u1, v1], [u0, v1]];
        const values = [
          planeValue(plane, row, column),
          planeValue(plane, row, column + 1),
          planeValue(plane, row + 1, column + 1),
          planeValue(plane, row + 1, column)
        ];
        let code = 0;
        for (let corner = 0; corner < 4; corner += 1) if (values[corner] >= level) code |= 1 << corner;
        if (code === 0 || code === 15) continue;
        const edges = [
          [0, 1], [1, 2], [3, 2], [0, 3]
        ];
        const crossings = [];
        for (let edge = 0; edge < 4; edge += 1) {
          const [first, second] = edges[edge];
          if ((values[first] >= level) !== (values[second] >= level)) {
            crossings[edge] = interpolate(points[first], points[second], values[first], values[second], level);
          }
        }
        const present = [0, 1, 2, 3].filter((edge) => crossings[edge]);
        if (present.length === 2) {
          segments.push([crossings[present[0]], crossings[present[1]]]);
        } else if (present.length === 4) {
          const centerValue = (values[0] + values[1] + values[2] + values[3]) / 4;
          const centerHigh = centerValue > level || (centerValue === level && code === 5);
          const adjacentLowCorners = centerHigh === (code === 5);
          if (adjacentLowCorners) {
            segments.push([crossings[0], crossings[1]], [crossings[2], crossings[3]]);
          } else {
            segments.push([crossings[3], crossings[0]], [crossings[1], crossings[2]]);
          }
        }
      }
    }
    return segments;
  }

  function formatNumber(value, digits = 4) {
    if (!Number.isFinite(value)) return "not recorded";
    if (value === 0) return "0";
    const magnitude = Math.abs(value);
    return magnitude < 0.001 || magnitude >= 10000 ? value.toExponential(Math.max(1, digits - 1)) : value.toPrecision(digits);
  }

  function valueExtent(values) {
    let min = Infinity, max = -Infinity;
    for (const value of values) {
      if (value < min) min = value;
      if (value > max) max = value;
    }
    return { min, max };
  }

  function makeLevels(plane) {
    const extent = valueExtent(plane.values);
    const min = extent.min;
    const max = extent.max;
    if (!(max > min)) return [];
    if (plane.signed === true) {
      const levels = [];
      for (const sign of [-1, 1]) {
        const magnitude = sign < 0 ? -min : max;
        if (!(magnitude > 0)) continue;
        const smallest = plane.values.reduce((lowest, value) => {
          const absolute = value * sign;
          return absolute > 0 ? Math.min(lowest, absolute) : lowest;
        }, Infinity);
        const edge = Math.max(0, sign < 0 ? -max : min);
        const high = edge + (magnitude - edge) * 0.5;
        const low = Math.max(smallest, magnitude * 1e-6);
        const count = high > low ? 6 : 1;
        for (let i = 0; i < count; i += 1) {
          const fraction = count === 1 ? 0 : i / (count - 1);
          levels.push(sign * high * Math.pow(low / high, fraction));
        }
      }
      if (min < 0 && max > 0) levels.push(0);
      return levels.filter((level) => level > min && level < max).sort((a, b) => a - b);
    }
    if (!(max > 0)) return [];
    const positiveMin = plane.values.reduce((lowest, value) => value > 0 && value < lowest ? value : lowest, Infinity);
    const low = Math.max(Number.isFinite(positiveMin) ? positiveMin : max * 1e-6, max * 1e-6);
    const high = max * 0.5;
    if (!(high > low)) return [min + (max - min) * 0.5];
    const count = 15;
    const levels = [];
    for (let i = 0; i < count; i += 1) {
      const fraction = i / (count - 1);
      const value = high * Math.pow(low / high, fraction);
      if (value > min && value < max) levels.push(value);
    }
    return levels;
  }

  function projectPlanePoint(plane, point) {
    const delta = subtract(point, plane.center_bohr);
    const normal = cross(plane.axes[0], plane.axes[1]);
    const distance = dot(delta, normal);
    const u = dot(delta, plane.axes[0]);
    const v = dot(delta, plane.axes[1]);
    return { u, v, distance };
  }

  function gridTolerance(plane) {
    const du = (plane.u_range_bohr[1] - plane.u_range_bohr[0]) / (planeColumns(plane) - 1);
    const dv = (plane.v_range_bohr[1] - plane.v_range_bohr[0]) / (planeRows(plane) - 1);
    return Math.max(1e-6, Math.min(Math.abs(du), Math.abs(dv)) * 0.01);
  }

  function withinBounds(plane, uv, tolerance = 1e-8) {
    return uv.u >= plane.u_range_bohr[0] - tolerance && uv.u <= plane.u_range_bohr[1] + tolerance
      && uv.v >= plane.v_range_bohr[0] - tolerance && uv.v <= plane.v_range_bohr[1] + tolerance;
  }

  function cpType(cp) {
    const type = typeof cp.type === "string" && cp.type.trim() ? cp.type.trim() : "critical point";
    return type;
  }

  function attractorType(cp) { return cpType(cp).toLocaleLowerCase().includes("attractor"); }

  function findBasinForAttractor(cp, basins) {
    if (!Array.isArray(basins) || !isFinitePoint(cp.xyz_bohr)) return null;
    let best = null;
    let bestDistance = Infinity;
    for (const basin of basins) {
      if (!basin || !isFinitePoint(basin.center_bohr)) continue;
      const distance = norm(subtract(cp.xyz_bohr, basin.center_bohr));
      if (distance < bestDistance) { bestDistance = distance; best = basin; }
    }
    return bestDistance <= 0.02 ? best : null;
  }

  function onPlaneCriticalPoints(plane, topology, basins) {
    const points = topology && Array.isArray(topology.critical_points) ? topology.critical_points : [];
    const tolerance = gridTolerance(plane);
    const projected = [];
    let offPlane = 0;
    for (const cp of points) {
      if (!cp || !isFinitePoint(cp.xyz_bohr)) continue;
      const uv = projectPlanePoint(plane, cp.xyz_bohr);
      if (Math.abs(uv.distance) > tolerance || !withinBounds(plane, uv)) { offPlane += 1; continue; }
      const basin = attractorType(cp) ? findBasinForAttractor(cp, basins) : null;
      projected.push({ cp, uv, basin });
    }
    return { points: projected, offPlane, tolerance };
  }

  function planeSymmetryRows(options) {
    return Array.isArray(options.symmetry_planes) ? options.symmetry_planes : [];
  }

  function findPlaneSymmetry(plane, options) {
    const rows = planeSymmetryRows(options);
    return rows.find((row) => row && (row.plane === plane.label || row.sample_plane === plane.label || row.id === plane.label)) || null;
  }

  function evidenceSourceText(source) {
    if (typeof source === "string" && source.trim()) return source.trim();
    if (!source || typeof source !== "object") return "";
    const path = typeof source.path === "string" && source.path.trim() ? source.path.trim() : "";
    const kind = typeof source.kind === "string" && source.kind.trim() ? source.kind.trim() : "";
    const digest = typeof source.sha256 === "string" && source.sha256.trim() ? source.sha256.trim() : "";
    const pieces = [];
    if (path) pieces.push(path);
    else if (kind) pieces.push(kind);
    if (digest) pieces.push(`SHA-256 ${digest}`);
    return pieces.join(" · ");
  }

  function hasPositiveSymmetryEvidence(item) {
    if (!item || typeof item !== "object") return false;
    const status = typeof item.status === "string" ? item.status.toLocaleLowerCase() : "";
    return ["demonstrated_within_tolerance", "member_of_demonstrated_family", "sampled_agreement_within_tolerance"].includes(status);
  }

  function evidenceLabels(plane, options) {
    const row = findPlaneSymmetry(plane, options);
    if (!row) return [];
    const labels = [];
    for (const [key, display] of [["geometry", "Nuclear-geometry reflection"], ["density", "Sampled-density reflection"]]) {
      const evidence = row[key];
      if (hasPositiveSymmetryEvidence(evidence)) {
        const status = evidence.status.toLocaleLowerCase();
        let qualifier = "";
        if (key === "geometry" && status === "demonstrated_within_tolerance") qualifier = "demonstrated within tolerance";
        else if (key === "geometry" && status === "member_of_demonstrated_family") qualifier = "member of a demonstrated family";
        else if (key === "density" && status === "sampled_agreement_within_tolerance") qualifier = "agrees within tolerance on paired samples";
        const pieces = [qualifier ? `${display} ${qualifier}` : display];
        if (typeof evidence.label === "string" && evidence.label.trim()) pieces.push(evidence.label.trim());
        labels.push(pieces.join(" · "));
      }
    }
    return labels;
  }

  function appendSymmetryDetails(details, plane, options) {
    const row = findPlaneSymmetry(plane, options);
    if (!row) return;
    for (const key of ["geometry", "density"]) {
      const evidence = row[key];
      if (!hasPositiveSymmetryEvidence(evidence)) continue;
      const kind = key === "geometry" ? "Nuclear-geometry" : "Sampled-density";
      const source = evidenceSourceText(evidence.source);
      if (source) details.push(`${kind} reflection evidence source: ${source}.`);
      if (typeof evidence.detail === "string" && evidence.detail.trim()) details.push(`${kind} reflection evidence: ${evidence.detail.trim()}`);
    }
  }

  function clipSegmentToPlaneBounds(a, b, plane) {
    let t0 = 0, t1 = 1;
    const dx = b[0] - a[0], dy = b[1] - a[1];
    const bounds = [
      [a[0], dx, plane.u_range_bohr[0], plane.u_range_bohr[1]],
      [a[1], dy, plane.v_range_bohr[0], plane.v_range_bohr[1]]
    ];
    for (const [origin, delta, min, max] of bounds) {
      if (Math.abs(delta) < 1e-14) {
        if (origin < min || origin > max) return null;
        continue;
      }
      let enter = (min - origin) / delta;
      let leave = (max - origin) / delta;
      if (enter > leave) [enter, leave] = [leave, enter];
      t0 = Math.max(t0, enter);
      t1 = Math.min(t1, leave);
      if (t0 > t1) return null;
    }
    return [
      [Math.max(plane.u_range_bohr[0], Math.min(plane.u_range_bohr[1], a[0] + t0 * dx)), Math.max(plane.v_range_bohr[0], Math.min(plane.v_range_bohr[1], a[1] + t0 * dy))],
      [Math.max(plane.u_range_bohr[0], Math.min(plane.u_range_bohr[1], a[0] + t1 * dx)), Math.max(plane.v_range_bohr[0], Math.min(plane.v_range_bohr[1], a[1] + t1 * dy))]
    ];
  }

  function clipPolygonToPlaneBounds(polygon, plane) {
    let output = polygon.map((point) => [point[0], point[1]]);
    const clips = [
      { inside: (p) => p[0] >= plane.u_range_bohr[0], intersect: (a, b) => [plane.u_range_bohr[0], a[1] + (b[1] - a[1]) * (plane.u_range_bohr[0] - a[0]) / (b[0] - a[0])] },
      { inside: (p) => p[0] <= plane.u_range_bohr[1], intersect: (a, b) => [plane.u_range_bohr[1], a[1] + (b[1] - a[1]) * (plane.u_range_bohr[1] - a[0]) / (b[0] - a[0])] },
      { inside: (p) => p[1] >= plane.v_range_bohr[0], intersect: (a, b) => [a[0] + (b[0] - a[0]) * (plane.v_range_bohr[0] - a[1]) / (b[1] - a[1]), plane.v_range_bohr[0]] },
      { inside: (p) => p[1] <= plane.v_range_bohr[1], intersect: (a, b) => [a[0] + (b[0] - a[0]) * (plane.v_range_bohr[1] - a[1]) / (b[1] - a[1]), plane.v_range_bohr[1]] }
    ];
    for (const clip of clips) {
      const input = output;
      output = [];
      if (!input.length) break;
      let previous = input[input.length - 1];
      let previousInside = clip.inside(previous);
      for (const current of input) {
        const currentInside = clip.inside(current);
        if (currentInside !== previousInside) output.push(clip.intersect(previous, current));
        if (currentInside) output.push(current);
        previous = current;
        previousInside = currentInside;
      }
    }
    const deduplicated = [];
    for (const point of output) {
      if (!deduplicated.length || Math.hypot(point[0] - deduplicated[deduplicated.length - 1][0], point[1] - deduplicated[deduplicated.length - 1][1]) > 1e-10) deduplicated.push(point);
    }
    if (deduplicated.length > 2 && Math.hypot(deduplicated[0][0] - deduplicated[deduplicated.length - 1][0], deduplicated[0][1] - deduplicated[deduplicated.length - 1][1]) <= 1e-10) deduplicated.pop();
    return deduplicated;
  }

  function polygonArea(polygon) {
    let area = 0;
    for (let i = 0; i < polygon.length; i += 1) {
      const next = (i + 1) % polygon.length;
      area += polygon[i][0] * polygon[next][1] - polygon[next][0] * polygon[i][1];
    }
    return Math.abs(area) * 0.5;
  }

  function unprojectPlanePoint(plane, uv) {
    return [
      plane.center_bohr[0] + uv[0] * plane.axes[0][0] + uv[1] * plane.axes[1][0],
      plane.center_bohr[1] + uv[0] * plane.axes[0][1] + uv[1] * plane.axes[1][1],
      plane.center_bohr[2] + uv[0] * plane.axes[0][2] + uv[1] * plane.axes[1][2]
    ];
  }

  function pointKey3d(point, tolerance) {
    return point.slice(0, 3).map((value) => Math.round(value / tolerance)).join(",");
  }

  function undirectedEdgeKey(pointA, pointB, tolerance) {
    const keyA = pointKey3d(pointA, tolerance);
    const keyB = pointKey3d(pointB, tolerance);
    return keyA < keyB ? keyA + "|" + keyB : keyB + "|" + keyA;
  }

  function traceIasPlane(plane, iasRecord) {
    const patches = iasRecord && Array.isArray(iasRecord.patches) ? iasRecord.patches : [];
    const normalRaw = cross(plane.axes[0], plane.axes[1]);
    const normalLength = norm(normalRaw);
    if (!(normalLength > 0)) return [];
    const normal = normalRaw.map((value) => value / normalLength);
    const output = [];
    const eps = 1e-8;
    for (const [patchIndex, patch] of patches.entries()) {
      if (!patch || !Array.isArray(patch.vertices_bohr) || !Array.isArray(patch.triangles)) continue;
      const transverse = [];
      const seenTransverse = new Set();
      const coplanarPolygons = [];
      const coplanarEdges = new Map();
      for (const triangle of patch.triangles) {
        if (!Array.isArray(triangle) || triangle.length !== 3 || triangle.some((index) => !Number.isInteger(index) || index < 0 || index >= patch.vertices_bohr.length)) continue;
        const vertices = triangle.map((index) => patch.vertices_bohr[index]);
        if (!vertices.every(isFinitePoint)) continue;
        const distances = vertices.map((point) => dot(subtract(point, plane.center_bohr), normal));
        if (distances.every((distance) => Math.abs(distance) <= eps)) {
          const projected = vertices.map((point) => {
            const uv = projectPlanePoint(plane, point);
            return [uv.u, uv.v];
          });
          const clipped = clipPolygonToPlaneBounds(projected, plane);
          if (clipped.length < 3 || polygonArea(clipped) <= eps * eps) continue;
          coplanarPolygons.push(clipped);
          for (let edge = 0; edge < clipped.length; edge += 1) {
            const a = clipped[edge], b = clipped[(edge + 1) % clipped.length];
            if (Math.hypot(a[0] - b[0], a[1] - b[1]) <= eps) continue;
            const worldA = unprojectPlanePoint(plane, a);
            const worldB = unprojectPlanePoint(plane, b);
            const key = undirectedEdgeKey(worldA, worldB, eps);
            const existing = coplanarEdges.get(key);
            if (existing) existing.count += 1;
            else coplanarEdges.set(key, { count: 1, uv: [a, b], world: [worldA, worldB] });
          }
          continue;
        }

        const hits = [];
        const pushUnique = (point) => {
          if (!hits.some((other) => norm(subtract(point, other)) <= eps)) hits.push(point);
        };
        for (let edge = 0; edge < 3; edge += 1) {
          const next = (edge + 1) % 3;
          const da = distances[edge], db = distances[next];
          if (Math.abs(da) <= eps && Math.abs(db) <= eps) {
            pushUnique(vertices[edge]); pushUnique(vertices[next]);
          } else if (Math.abs(da) <= eps) {
            pushUnique(vertices[edge]);
          } else if (Math.abs(db) <= eps) {
            pushUnique(vertices[next]);
          } else if ((da < 0 && db > 0) || (da > 0 && db < 0)) {
            const fraction = da / (da - db);
            pushUnique([
              vertices[edge][0] + fraction * (vertices[next][0] - vertices[edge][0]),
              vertices[edge][1] + fraction * (vertices[next][1] - vertices[edge][1]),
              vertices[edge][2] + fraction * (vertices[next][2] - vertices[edge][2])
            ]);
          }
        }
        if (hits.length < 2) continue;
        const first = projectPlanePoint(plane, hits[0]);
        const second = projectPlanePoint(plane, hits[1]);
        const clipped = clipSegmentToPlaneBounds([first.u, first.v], [second.u, second.v], plane);
        if (!clipped || Math.hypot(clipped[1][0] - clipped[0][0], clipped[1][1] - clipped[0][1]) <= eps) continue;
        const worldA = unprojectPlanePoint(plane, clipped[0]);
        const worldB = unprojectPlanePoint(plane, clipped[1]);
        const key = undirectedEdgeKey(worldA, worldB, eps);
        if (!seenTransverse.has(key)) {
          seenTransverse.add(key);
          transverse.push(clipped);
        }
      }
      const label = patch.label || "Computed IAS patch";
      const boundarySegments = Array.from(coplanarEdges.values()).filter((edge) => edge.count === 1).map((edge) => edge.uv);
      if (coplanarPolygons.length) output.push({ kind: "coplanar", label, colorIndex: patchIndex, polygons: coplanarPolygons, boundarySegments });
      if (transverse.length) output.push({ kind: "transverse", label, colorIndex: patchIndex, segments: transverse });
    }
    return output;
  }

  function plotBox(plane) {
    const availableWidth = WIDTH - PLOT.left - PLOT.right;
    const availableHeight = HEIGHT - PLOT.top - PLOT.bottom;
    const spanU = plane.u_range_bohr[1] - plane.u_range_bohr[0];
    const spanV = plane.v_range_bohr[1] - plane.v_range_bohr[0];
    const pixelsPerBohr = Math.min(availableWidth / spanU, availableHeight / spanV);
    const width = spanU * pixelsPerBohr;
    const height = spanV * pixelsPerBohr;
    const left = PLOT.left + (availableWidth - width) / 2;
    const top = PLOT.top + (availableHeight - height) / 2;
    return { left, top, right: left + width, bottom: top + height, width, height, pixelsPerBohr };
  }

  function plotCoordinates(plane, u, v) {
    const box = plotBox(plane);
    const x = box.left + (u - plane.u_range_bohr[0]) / (plane.u_range_bohr[1] - plane.u_range_bohr[0]) * box.width;
    const y = box.top + (plane.v_range_bohr[1] - v) / (plane.v_range_bohr[1] - plane.v_range_bohr[0]) * box.height;
    return [x, y];
  }

  function pathForSegments(plane, segments) {
    return segments.map((segment) => {
      const a = plotCoordinates(plane, segment[0][0], segment[0][1]);
      const b = plotCoordinates(plane, segment[1][0], segment[1][1]);
      return `M${a[0].toFixed(2)},${a[1].toFixed(2)}L${b[0].toFixed(2)},${b[1].toFixed(2)}`;
    }).join("");
  }

  function pathForPolygons(plane, polygons) {
    return polygons.map((polygon) => {
      if (polygon.length < 3) return "";
      const first = plotCoordinates(plane, polygon[0][0], polygon[0][1]);
      const rest = polygon.slice(1).map((point) => plotCoordinates(plane, point[0], point[1]));
      return `M${first[0].toFixed(2)},${first[1].toFixed(2)}` + rest.map((point) => `L${point[0].toFixed(2)},${point[1].toFixed(2)}`).join("") + "Z";
    }).join("");
  }

  function addAxes(svg, plane) {
    const box = plotBox(plane);
    const { left, right, top, bottom } = box;
    svg.appendChild(svgElement("rect", { x: left, y: top, width: right - left, height: bottom - top, fill: "#fff", stroke: "#6b7785", "stroke-width": 1 }));
    const ticks = 4;
    for (let i = 0; i <= ticks; i += 1) {
      const fraction = i / ticks;
      const u = plane.u_range_bohr[0] + fraction * (plane.u_range_bohr[1] - plane.u_range_bohr[0]);
      const x = left + fraction * (right - left);
      svg.appendChild(svgElement("line", { x1: x, y1: top, x2: x, y2: bottom, stroke: i === 0 || i === ticks ? "#6b7785" : "#e0e5ea", "stroke-width": 1 }));
      const label = svgElement("text", { x, y: bottom + 21, "text-anchor": "middle", "font-size": 12, fill: "#354354" });
      label.textContent = formatNumber(u, 3);
      svg.appendChild(label);
      const v = plane.v_range_bohr[1] - fraction * (plane.v_range_bohr[1] - plane.v_range_bohr[0]);
      const y = top + fraction * (bottom - top);
      svg.appendChild(svgElement("line", { x1: left, y1: y, x2: right, y2: y, stroke: i === 0 || i === ticks ? "#6b7785" : "#e0e5ea", "stroke-width": 1 }));
      const yLabel = svgElement("text", { x: left - 10, y: y + 4, "text-anchor": "end", "font-size": 12, fill: "#354354" });
      yLabel.textContent = formatNumber(v, 3);
      svg.appendChild(yLabel);
    }
    const uLabel = svgElement("text", { x: (left + right) / 2, y: HEIGHT - 13, "text-anchor": "middle", "font-size": 14, fill: "#18202a" });
    uLabel.textContent = "u (bohr)";
    svg.appendChild(uLabel);
    const vLabelX = Math.max(18, left - 52);
    const vLabel = svgElement("text", { x: vLabelX, y: (top + bottom) / 2, "text-anchor": "middle", "font-size": 14, fill: "#18202a", transform: `rotate(-90 ${vLabelX} ${(top + bottom) / 2})` });
    vLabel.textContent = "v (bohr)";
    svg.appendChild(vLabel);
  }

  function addLegendEntry(legend, color, label, dashed = false) {
    const item = element("li");
    const swatch = element("span", "", "dzc-swatch" + (dashed ? " dzc-dashed" : ""));
    swatch.style.backgroundColor = dashed ? "transparent" : color;
    if (dashed) swatch.style.color = color;
    swatch.setAttribute("aria-hidden", "true");
    item.append(swatch, element("span", label));
    legend.appendChild(item);
  }

  function fieldLabel(plane) {
    if (plane && typeof plane.field === "string" && plane.field.trim()) return plane.field.trim();
    if (plane && typeof plane.density_selector === "string" && plane.density_selector.trim()) return plane.density_selector.trim();
    return "Recorded scalar field";
  }

  function sampleProvenance(plane, options) {
    if (plane && plane.sample_provenance && typeof plane.sample_provenance === "object") return plane.sample_provenance;
    if (options && options.sample_provenance && typeof options.sample_provenance === "object") return options.sample_provenance;
    return {};
  }

  function appendSampleProvenance(details, plane, options) {
    const provenance = sampleProvenance(plane, options);
    const selector = plane.density_selector || provenance.density_selector;
    details.push(`Hamiltonian used for this plane: ${provenance.hamiltonian || "not recorded in sample provenance"}.`);
    details.push(`Density selector: ${selector || "not recorded in sample provenance"}.`);
    details.push(`Density source: ${provenance.density_source || "not recorded in sample provenance"}.`);
    details.push(`Picture-change note: ${provenance.picture_change_note || "no picture-change note is recorded for this plane"}`);
    if (typeof provenance.x2c_picture_change_probe_block_present === "boolean") {
      details.push(`Archived X2C picture-change probe block: ${provenance.x2c_picture_change_probe_block_present ? "present" : "absent"}; probe samples are not substituted for this plane.`);
    }
  }

  function appendContourPaths(svg, plane, levels) {
    const label = fieldLabel(plane);
    levels.forEach((level, index) => {
      const segments = marchingSquares(plane, level);
      if (!segments.length) return;
      const style = contourStyle(plane, level, index);
      const path = svgElement("path", {
        d: pathForSegments(plane, segments),
        fill: "none",
        stroke: style.color,
        "stroke-dasharray": style.dashed ? "5 3" : "none",
        "stroke-width": plane.signed === true && level === 0 ? 2.3 : (index % 3 === 0 ? 1.8 : 1.25),
        "stroke-linecap": "round",
        "stroke-linejoin": "round",
        "vector-effect": "non-scaling-stroke",
        "aria-label": `${label} contour at ${formatNumber(level)} ${plane.unit || ""}`,
        "data-scalar-level": level
      });
      path.appendChild(svgElement("title")).textContent = `${label} = ${formatNumber(level)} ${plane.unit || ""}`;
      svg.appendChild(path);
    });
  }

  function contourStyle(plane, level, index) {
    if (plane.signed !== true) return { color: COLORS[index % COLORS.length], dashed: false };
    if (level < 0) return { color: "#245ca6", dashed: true };
    if (level > 0) return { color: "#ad441b", dashed: false };
    return { color: "#18202a", dashed: false };
  }

  function appendIas(svg, plane, iasTraces, legend, details) {
    iasTraces.forEach((trace, index) => {
      const color = PATCH_COLORS[(trace.colorIndex === undefined ? index : trace.colorIndex) % PATCH_COLORS.length];
      if (trace.kind === "coplanar") {
        const area = svgElement("path", {
          d: pathForPolygons(plane, trace.polygons),
          fill: color, "fill-opacity": 0.18, "fill-rule": "nonzero", stroke: "none",
          "aria-label": `${trace.label} bounded coplanar IAS mesh area`
        });
        area.appendChild(svgElement("title")).textContent = `${trace.label} · bounded coplanar mesh area`;
        svg.appendChild(area);
        if (trace.boundarySegments.length) {
          const outline = svgElement("path", {
            d: pathForSegments(plane, trace.boundarySegments),
            fill: "none", stroke: color, "stroke-width": 2.4,
            "stroke-linecap": "round", "stroke-linejoin": "round",
            "vector-effect": "non-scaling-stroke", "aria-label": `${trace.label} coplanar IAS boundary`
          });
          outline.appendChild(svgElement("title")).textContent = `${trace.label} · boundary of coplanar recorded mesh area`;
          svg.appendChild(outline);
        }
        const areaSwatch = element("li");
        const swatch = element("span", "", "dzc-swatch dzc-area-swatch");
        swatch.style.backgroundColor = color;
        swatch.style.color = color;
        swatch.setAttribute("aria-hidden", "true");
        areaSwatch.append(swatch, element("span", `${trace.label} · bounded coplanar IAS area`));
        legend.appendChild(areaSwatch);
        details.push(`${trace.label}: translucent area and solid outline show the bounded coplanar part of the recorded IAS mesh triangles. This is distinct from a transverse mesh-plane trace and is not an inferred basin fill.`);
      } else {
        const path = svgElement("path", {
          d: pathForSegments(plane, trace.segments),
          fill: "none", stroke: color, "stroke-width": 2.2,
          "stroke-dasharray": "6 4", "stroke-linecap": "round",
          "vector-effect": "non-scaling-stroke", "aria-label": `${trace.label} transverse IAS intersection trace`
        });
        path.appendChild(svgElement("title")).textContent = `${trace.label} · transverse mesh-plane intersection`;
        svg.appendChild(path);
        addLegendEntry(legend, color, `${trace.label} · transverse IAS mesh trace`, true);
        details.push(`${trace.label}: dashed line shows the transverse intersection of the recorded IAS mesh triangles with this sampled plane.`);
      }
    });
  }

  function markerColor(type) {
    const value = type.toLocaleLowerCase();
    if (value.includes("attractor")) return "#202b39";
    if (value.includes("bond")) return "#c34435";
    if (value.includes("ring")) return "#286ba3";
    if (value.includes("cage")) return "#7a4a9b";
    return "#36495d";
  }

  function appendCriticalPoints(svg, plane, topology, basins, details) {
    const result = onPlaneCriticalPoints(plane, topology, basins);
    result.points.forEach(({ cp, uv, basin }, index) => {
      const [x, y] = plotCoordinates(plane, uv.u, uv.v);
      const type = cpType(cp);
      const color = markerColor(type);
      const density = `${formatNumber(cp.density)} e bohr⁻³`;
      const group = svgElement("g", { "aria-label": `${type}, density ${density}${basin ? `, basin ${basin.index}` : ""}` });
      group.appendChild(svgElement("circle", { cx: x, cy: y, r: 5.4, fill: "#fff", stroke: color, "stroke-width": 2.4 }));
      group.appendChild(svgElement("circle", { cx: x, cy: y, r: 1.8, fill: color }));
      const labelParts = [type, `ρ ${formatNumber(cp.density)}`];
      if (basin && basin.index !== undefined) labelParts.push(`Basin ${basin.index}`);
      const label = labelParts.join(" · ");
      const offsetY = (index % 2 === 0) ? -9 : 17;
      const labelNode = svgElement("text", { x: x + 7, y: y + offsetY, "font-size": 11, "font-weight": 600, fill: color, "paint-order": "stroke", stroke: "#fff", "stroke-width": 3, "stroke-linejoin": "round" });
      labelNode.textContent = label;
      group.appendChild(labelNode);
      group.appendChild(svgElement("title")).textContent = `${type}; archived density ${density}${basin ? `; basin ${basin.index}` : ""}`;
      svg.appendChild(group);
      details.push(`${type}: archived density ${density} at u=${formatNumber(uv.u, 5)}, v=${formatNumber(uv.v, 5)} bohr${basin ? `; Basin ${basin.index} is matched to this attractor by its archived center` : ""}.`);
    });
    return result;
  }

  function renderSvg(state, plane, planeIndex, options) {
    const label = fieldLabel(plane);
    const svg = svgElement("svg", {
      class: "dzc-svg", viewBox: `0 0 ${WIDTH} ${HEIGHT}`, role: "img", tabindex: "0",
      "aria-describedby": `${state.id}-readout`,
      "aria-label": `Reference slice ${plane.label || "sampled plane"}; contours of ${label} in ${plane.unit || "recorded units"}`
    });
    const title = svgElement("title");
    title.textContent = `Reference slice · ${plane.label || `plane ${planeIndex + 1}`}`;
    svg.appendChild(title);
    const description = svgElement("desc");
    description.textContent = `Contours are interpolated from the archived row-major scalar samples. Axes are plane coordinates u and v in bohr. Markers identify archived critical points that lie on this plane; no basin interior is inferred.`;
    svg.appendChild(description);
    addAxes(svg, plane);

    const legend = element("ul", undefined, "dzc-legend");
    legend.setAttribute("aria-label", `Contour levels for ${label}; every numeric level uses ${plane.unit || "the recorded unit"}.`);
    const levels = makeLevels(plane);
    appendContourPaths(svg, plane, levels);
    levels.forEach((level, index) => {
      const style = contourStyle(plane, level, index);
      addLegendEntry(legend, style.color, formatNumber(level), style.dashed);
    });

    const details = [
      `Slice label: ${plane.label || `plane ${planeIndex + 1}`} (sampled reference slice).`,
      `Field: ${label}; unit: ${plane.unit || "not recorded"}.`,
      plane.v_reversed
        ? `Archived grid: ${planeRows(plane)} rows × ${planeColumns(plane)} columns; the rows are shown in reverse order, `
          + "with the second axis reversed, so that the oxygen is on top."
        : `Archived grid: ${planeRows(plane)} rows × ${planeColumns(plane)} columns; values are shown in their recorded row-major order.`
    ];
    appendSampleProvenance(details, plane, options);
    const ias = traceIasPlane(plane, options.ias);
    appendIas(svg, plane, ias, legend, details);

    const cpResult = appendCriticalPoints(svg, plane, options.topology, options.basins, details);
    if (cpResult.points.length === 0) {
      details.push("No archived critical-point coordinate lies within the plane tolerance and sampled range.");
    } else {
      details.push(`${cpResult.points.length} archived critical point(s) are shown on this slice; points outside the plane or sample bounds are omitted.`);
    }

    const symmetry = evidenceLabels(plane, options);
    symmetry.forEach((label) => details.push(`Plane-specific symmetry evidence: ${label}.`));
    appendSymmetryDetails(details, plane, options);

    const figure = element("figure", undefined, "dzc-figure");
    figure.appendChild(svg);
    figure.appendChild(element("figcaption", `Reference slice · ${plane.label || `plane ${planeIndex + 1}`} · ${label} (${plane.unit || "unit not recorded"}).`, "dzc-caption"));

    const evidence = element("div", undefined, "dzc-evidence");
    if (symmetry.length) {
      evidence.textContent = symmetry.join(" · ");
    } else {
      evidence.textContent = "Reference slice; no density or nuclear-geometry reflection evidence is recorded for this plane.";
    }

    const list = element("ul", undefined, "dzc-details");
    list.setAttribute("aria-label", "Plain-text contour annotations");
    details.forEach((detail) => list.appendChild(element("li", detail)));

    const extent = valueExtent(plane.values);
    state.status.textContent = `${plane.label || `Plane ${planeIndex + 1}`} · ${planeRows(plane)}×${planeColumns(plane)} samples · ${label} ${formatNumber(extent.min)}–${formatNumber(extent.max)} ${plane.unit || ""}.`;
    state.readout.textContent = "Move over the plot to read the nearest archived sample; use the plain-text annotations below for archived critical points and contour levels.";
    state.legend.replaceChildren(...Array.from(legend.children));
    state.legend.setAttribute("aria-label", legend.getAttribute("aria-label"));
    state.figure.replaceChildren(figure);
    state.evidence.replaceChildren(evidence);
    state.details.replaceChildren(list);

    svg.addEventListener("pointermove", (event) => {
      const rect = svg.getBoundingClientRect();
      if (!rect.width || !rect.height) return;
      let px, py;
      const matrix = svg.getScreenCTM && svg.getScreenCTM();
      if (matrix && svg.createSVGPoint) {
        const point = svg.createSVGPoint();
        point.x = event.clientX;
        point.y = event.clientY;
        const local = point.matrixTransform(matrix.inverse());
        px = local.x;
        py = local.y;
      } else {
        px = (event.clientX - rect.left) * WIDTH / rect.width;
        py = (event.clientY - rect.top) * HEIGHT / rect.height;
      }
      const box = plotBox(plane);
      const fractionU = (px - box.left) / box.width;
      const fractionV = 1 - (py - box.top) / box.height;
      if (fractionU < 0 || fractionU > 1 || fractionV < 0 || fractionV > 1) return;
      const column = Math.round(fractionU * (planeColumns(plane) - 1));
      const row = Math.round(fractionV * (planeRows(plane) - 1));
      const u = plane.u_range_bohr[0] + column * (plane.u_range_bohr[1] - plane.u_range_bohr[0]) / (planeColumns(plane) - 1);
      const v = plane.v_range_bohr[0] + row * (plane.v_range_bohr[1] - plane.v_range_bohr[0]) / (planeRows(plane) - 1);
      state.readout.textContent = `Nearest archived sample: row ${row + 1}, column ${column + 1}; u=${formatNumber(u, 5)} bohr, v=${formatNumber(v, 5)} bohr; ${label}=${formatNumber(planeValue(plane, row, column))} ${plane.unit || ""}.`;
    });
    svg.addEventListener("pointerleave", () => {
      state.readout.textContent = "Move over the plot to read the nearest archived sample; use the plain-text annotations below for archived critical points and contour levels.";
    });
    return svg;
  }

  function normalizedOptions(caseRecord, options) {
    const record = caseRecord && typeof caseRecord === "object" ? caseRecord : {};
    const supplied = options && typeof options === "object" ? options : {};
    const analysis = record.analysis && typeof record.analysis === "object" ? record.analysis : {};
    return {
      planes: Array.isArray(supplied.planes) ? supplied.planes : (Array.isArray(record.planes) ? record.planes : []),
      topology: supplied.topology || (analysis.topology && typeof analysis.topology === "object" ? analysis.topology : (record.topology_only && record.topology_only.topology) || {}),
      basins: Array.isArray(supplied.basins) ? supplied.basins : (Array.isArray(analysis.basins) ? analysis.basins : []),
      geometry: supplied.geometry || record.geometry || null,
      ias: supplied.ias || record.ias || null,
      symmetry_planes: Array.isArray(supplied.symmetry_planes) ? supplied.symmetry_planes : (Array.isArray(supplied.plane_symmetry_annotations) ? supplied.plane_symmetry_annotations : (Array.isArray(record.plane_symmetry_annotations) ? record.plane_symmetry_annotations : [])),
      sample_provenance: supplied.sample_provenance || record.sample_provenance || null,
      planes_status: supplied.planes_status || record.planes_status || null,
      case_id: record.case || supplied.case_id || ""
    };
  }

  function resolveContainer(container) {
    if (typeof container === "string") return document.getElementById(container.replace(/^#/, ""));
    return container && typeof container.replaceChildren === "function" ? container : null;
  }

  function renderState(state, caseRecord, options) {
    const previousLabel = state.selectedLabel;
    state.caseRecord = caseRecord || {};
    state.options = normalizedOptions(caseRecord, options);
    const planes = state.options.planes.filter(validPlane)
      .map((plane) => (isWater(caseRecord) ? uprightPlane(plane) : plane));
    state.planes = planes;
    if (!planes.length) {
      state.selectedLabel = "";
      state.selector.replaceChildren();
      state.selector.disabled = true;
      state.selector.hidden = true;
      const status = state.options.planes_status;
      const detail = status && [status.status, status.detail].filter((part) => typeof part === "string" && part.trim()).join(" · ");
      state.status.textContent = detail || "No valid sampled scalar plane is available for this case.";
      state.figure.replaceChildren();
      state.legend.replaceChildren();
      state.evidence.replaceChildren(element("p", "No contour is drawn because this case has no validated sampled plane record."));
      state.details.replaceChildren();
      state.readout.textContent = "No sampled plane is available.";
      return;
    }
    state.selector.hidden = false;
    state.selector.disabled = planes.length < 2;
    state.selector.replaceChildren(...planes.map((plane, index) => {
      const option = element("option", plane.label || `Plane ${index + 1}`);
      option.value = plane.label || String(index);
      return option;
    }));
    let planeIndex = planes.findIndex((plane, index) => (plane.label || String(index)) === previousLabel);
    if (planeIndex < 0) planeIndex = 0;
    state.selectedLabel = planes[planeIndex].label || String(planeIndex);
    state.selector.value = state.selectedLabel;
    state.selector.onchange = () => {
      state.selectedLabel = state.selector.value;
      drawSelectedPlane(state);
    };
    drawSelectedPlane(state);
  }

  function drawSelectedPlane(state) {
    const index = Math.max(0, state.planes.findIndex((plane, planeIndex) => (plane.label || String(planeIndex)) === state.selectedLabel));
    const plane = state.planes[index];
    if (plane) renderSvg(state, plane, index, state.options);
  }

  function mount(container, caseRecord, options) {
    const target = resolveContainer(container);
    if (!target) return null;
    if (states.has(target)) return update(target, caseRecord, options);
    const id = target.id || `dirac-zoo-contours-${Math.random().toString(36).slice(2)}`;
    const root = element("section", undefined, "dzc-root");
    root.setAttribute("aria-label", "Two-dimensional DIRAC Zoo scalar-plane contours");
    const head = element("div", undefined, "dzc-head");
    head.appendChild(element("h3", "Two-dimensional contour view"));
    const selector = element("select", undefined, "dzc-plane-select");
    selector.setAttribute("aria-label", "Sampled plane");
    head.appendChild(selector);
    const status = element("p", "", "dzc-status");
    status.setAttribute("role", "status");
    status.setAttribute("aria-live", "polite");
    const figure = element("div");
    const legend = element("ul", undefined, "dzc-legend");
    const evidence = element("div");
    const details = element("div");
    const readout = element("p", "", "dzc-readout");
    readout.id = `${id}-readout`;
    readout.setAttribute("role", "status");
    readout.setAttribute("aria-live", "polite");
    root.append(head, status, figure, legend, evidence, details, readout);
    target.replaceChildren(root);
    const state = { target, root, selector, status, figure, legend, evidence, details, readout, id, selectedLabel: "", planes: [], caseRecord: null, options: null };
    states.set(target, state);
    renderState(state, caseRecord, options);
    return state;
  }

  function update(container, caseRecord, options) {
    const target = resolveContainer(container);
    if (!target) return null;
    const state = states.get(target);
    if (!state) return mount(target, caseRecord, options);
    renderState(state, caseRecord, options);
    return state;
  }

  function destroy(container) {
    const target = resolveContainer(container);
    if (!target) return;
    const state = states.get(target);
    if (!state) return;
    target.replaceChildren();
    states.delete(target);
  }

  window.DiracZooContours = Object.freeze({ mount, update, destroy, marchingSquares, traceIasPlane, plotBox });
})();
