#!/usr/bin/env python3
"""Package a DIRAC WFX AIM replay as a qtaim.result.v1 JSON/HDF5 pair."""

from __future__ import annotations

from datetime import datetime, timezone
import argparse
import hashlib
import json
import math
from pathlib import Path
import subprocess
from typing import Any, Sequence

import qtaim_result_io as rio


ROOT = Path(__file__).resolve().parents[1]


def file_sha256(path: Path) -> str:
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def finite(value: Any, where: str) -> float:
    if isinstance(value, bool) or not isinstance(value, (int, float)):
        raise ValueError(f"{where} must be numeric")
    result = float(value)
    if not math.isfinite(result):
        raise ValueError(f"{where} must be finite")
    return result


def vector(values: Any, width: int, where: str) -> list[float]:
    if not isinstance(values, list) or len(values) != width:
        raise ValueError(f"{where} must have {width} entries")
    return [finite(value, f"{where}[{index}]") for index, value in enumerate(values)]


def rows(values: Any, width: int, where: str) -> list[list[float]]:
    if not isinstance(values, list):
        raise ValueError(f"{where} must be an array")
    return [vector(row, width, f"{where}[{index}]") for index, row in enumerate(values)]


def flattened(matrix: Sequence[Sequence[float]]) -> list[float]:
    return [float(value) for row in matrix for value in row]


def available(value: float, unit: str, description: str | None = None) -> dict[str, Any]:
    result: dict[str, Any] = {"unit": unit, "status": "available", "value": finite(value, "quantity")}
    if description:
        result["description"] = description
    return result


def unavailable(unit: str, reason: str) -> dict[str, Any]:
    return {"unit": unit, "status": "indeterminate", "value": None, "reason": reason}


def not_computed(unit: str, reason: str) -> dict[str, Any]:
    return {"unit": unit, "status": "not_computed", "value": None, "reason": reason}


def make_result(replay_path: Path) -> dict[str, Any]:
    replay_bytes = replay_path.read_bytes()
    replay = json.loads(replay_bytes)
    wfx_path = Path(replay["wfx"]).resolve(strict=True)
    actual_wfx_sha = file_sha256(wfx_path)
    if actual_wfx_sha != replay.get("wfx_sha256"):
        raise ValueError("WFX digest does not match the replay record")

    metadata = replay
    topology = metadata["topology"]
    basin_result = metadata.get("basin_integration")
    if basin_result is not None and not isinstance(basin_result, dict):
        raise ValueError("basin_integration must be an object when present")

    nuclei = rows(metadata["coordinates_bohr"], 3, "coordinates_bohr")
    charges = [finite(value, f"nuclear_charges[{index}]")
               for index, value in enumerate(metadata["nuclear_charges"])]
    if len(nuclei) != len(charges):
        raise ValueError("nuclear coordinate and charge counts differ")

    critical_points = rows(topology["critical_points_flat14"], 14, "critical_points_flat14")
    basins = basin_result["basins"] if basin_result is not None else []

    arrays: dict[str, Any] = {}
    quantities: dict[str, Any] = {}

    def store(name: str, values: Sequence[float], shape: Sequence[int], unit: str,
              description: str | None = None) -> None:
        arrays[name] = rio.inline_array(values, shape, unit, description)
        quantities[name] = {"unit": unit, "status": "available", "array": name}

    store("nuclear_coordinates", flattened(nuclei), [len(nuclei), 3], "bohr",
          "Nuclear coordinates in the Cartesian molecular frame.")
    store("nuclear_charges", charges, [len(charges)], "elementary_charge",
          "Nuclear charges associated with the WFX centers.")

    cp_coordinates = [point[:3] for point in critical_points]
    store("critical_point_coordinates", flattened(cp_coordinates), [len(critical_points), 3], "bohr")
    store("critical_point_density", [point[3] for point in critical_points],
          [len(critical_points)], "electron/bohr^3")
    store("critical_point_gradient_norm", [point[4] for point in critical_points],
          [len(critical_points)], "electron/bohr^4")
    store("critical_point_hessian_eigenvalues", flattened([point[5:8] for point in critical_points]),
          [len(critical_points), 3], "electron/bohr^5",
          "Ascending Hessian eigenvalues for each listed critical point.")
    store("critical_point_laplacian", [point[8] for point in critical_points],
          [len(critical_points)], "electron/bohr^5")
    store("critical_point_test_radius", [point[9] for point in critical_points],
          [len(critical_points)], "bohr",
          "Reported radius estimate for the sampled local contraction test; this is not a proof radius.")

    basin_properties = {
        "basin_population": ("population_e", "electron"),
        "basin_charge": ("charge_e", "elementary_charge"),
        "basin_dipole": ("dipole_e_bohr", "elementary_charge*bohr"),
        "basin_G": ("G_hartree", "hartree"),
        "basin_K": ("K_hartree", "hartree"),
        "basin_L": ("L_hartree", "hartree"),
        "basin_radial_population_error": ("radial_error_e", "electron"),
        "basin_radial_L_error": ("radial_error_L_hartree", "hartree"),
    }
    for quantity, (field, unit) in basin_properties.items():
        if basin_result is None:
            quantities[quantity] = not_computed(unit, "The WFX replay stopped after critical-point search.")
            continue
        values = [basin[field] for basin in basins]
        if field == "dipole_e_bohr":
            parsed = rows(values, 3, field)
            store(quantity, flattened(parsed), [len(parsed), 3], unit)
        else:
            parsed_values = [finite(value, f"{field}[{index}]")
                             for index, value in enumerate(values)]
            store(quantity, parsed_values, [len(parsed_values)], unit)

    angular_errors = [basin.get("angular_error_e") for basin in basins]
    if basin_result is None:
        quantities["basin_angular_population_error"] = not_computed(
            "electron", "The WFX replay stopped after critical-point search.")
    elif all(value is not None and math.isfinite(float(value)) for value in angular_errors):
        store("basin_angular_population_error", [float(value) for value in angular_errors],
              [len(angular_errors)], "electron")
    else:
        quantities["basin_angular_population_error"] = unavailable(
            "electron", "At least one basin has no finite embedded angular-error estimate.")

    quantities.update({
        "electron_count": available(metadata["n_electrons"], "electron"),
        "critical_point_count": available(len(critical_points), "count"),
        "euler_sum": available(topology["euler"], "count"),
        "basin_count": (available(len(basins), "count") if basin_result is not None else
                        not_computed("count", "The WFX replay stopped after critical-point search.")),
    })
    for name, field, unit, description in (
        ("raw_population_sum", "population_sum_e", "electron", "Unnormalized sum of integrated basin populations."),
        ("raw_population_residual", "raw_closure_e", "electron", "Population sum minus the wavefunction electron count."),
        ("raw_sum_L", "raw_sum_L_hartree", "hartree", "Unnormalized sum of basin Lagrangians."),
    ):
        value = basin_result.get(field) if basin_result is not None else None
        if basin_result is None:
            quantities[name] = not_computed(unit, "The WFX replay stopped after critical-point search.")
        else:
            quantities[name] = (available(value, unit, description) if value is not None else
                                unavailable(unit, f"The replay did not report {field}."))

    cp_records = []
    for index, point in enumerate(critical_points):
        cp_records.append({
            "index": index,
            "rank": int(point[10]),
            "signature": int(point[11]),
            "type": int(point[12]),
            "local_test_passed": bool(point[13]),
        })

    bond_paths = []
    for path_index, bond in enumerate(topology.get("bond_paths", [])):
        halves = []
        for half_index, half in enumerate(bond.get("halves", [])):
            path_xyz = rows(half.get("xyz_bohr", []), 3, "bond path coordinates")
            name = f"bond_path_{path_index + 1:03d}_half_{half_index + 1:02d}_coordinates"
            if path_xyz:
                store(name, flattened(path_xyz), [len(path_xyz), 3], "bohr")
            halves.append({
                "half": half_index + 1,
                "endpoint_atom_index": int(half["endpoint_atom_index"]),
                "length_or_status": int(half["length_or_status"]),
                "coordinate_array": name if path_xyz else None,
                "coordinate_count": len(path_xyz),
            })
        bond_paths.append({"saddle_xyz_bohr": vector(bond["saddle_xyz_bohr"], 3, "bond saddle"),
                           "halves": halves})

    counts = topology["counts_nbrc"]
    if len(counts) != 4:
        raise ValueError("counts_nbrc must have four entries")
    geometry = {"nuclear_attractors": int(counts[0]), "bond_critical_points": int(counts[1]),
                "ring_critical_points": int(counts[2]), "cage_critical_points": int(counts[3])}
    basin_audit = [{
        "center_bohr": basin["center_bohr"], "converged": bool(basin["converged"]),
        "rays": int(basin["rays"]), "unconverged_panels": int(basin["unconverged_panels"]),
        "angular_error_e": basin.get("angular_error_e"),
        "radial_error_e": basin["radial_error_e"],
        "radial_error_L_hartree": basin["radial_error_L_hartree"],
    } for basin in basins] if basin_result is not None else []

    basin_metadata = ({
        "status": int(basin_result["status"]),
        "flags": int(basin_result["flags"]),
        "starting_grid": basin_result["starting_grid"],
        "tolerance_e": basin_result["tolerance_e"],
        "maximum_rays_per_basin": basin_result["maximum_rays_per_basin"],
        "n_non_nuclear": int(basin_result["n_non_nuclear"]),
        "n_unconverged": int(basin_result["n_unconverged"]),
        "basin_audit": basin_audit,
    } if basin_result is not None else {
        "status": "not_computed",
        "reason": "This replay was requested in topology-only mode.",
        "basin_audit": [],
    })

    try:
        commit = subprocess.check_output(["git", "-C", str(ROOT), "rev-parse", "HEAD"], text=True).strip()
    except (OSError, subprocess.CalledProcessError):
        commit = "unknown"

    return {
        "schema": rio.SCHEMA_ID,
        "created_utc": datetime.now(timezone.utc).isoformat(),
        "provenance": {
            "input_uri": str(wfx_path),
            "input_sha256": actual_wfx_sha,
            "producer": {
                "name": "qtaim_dirac_wfx_aim_packer",
                "version": "1",
                "source_sha256": file_sha256(Path(__file__).resolve()),
            },
        },
        "selection": {
            "field": metadata["density"],
            "selector": "Density-gradient critical points and basins from the archived DIRAC WFX state.",
            "frame": {"id": "molecular_cartesian_bohr",
                      "description": "Cartesian frame and coordinates as recorded in the DIRAC WFX."},
            "units": {"coordinate": "bohr", "density": "electron/bohr^3", "population": "electron",
                      "energy": "hartree", "dipole": "elementary_charge*bohr"},
        },
        "quantities": quantities,
        "arrays": arrays,
        "metadata": {
            "hamiltonian": metadata.get("hamiltonian"),
            "wfx_title": metadata.get("input_title"),
            "wfx_electrons": metadata.get("wfx_electrons"),
            "n_raw_primitives": metadata.get("n_raw_primitives"),
            "qtaim_library": metadata.get("qtaim_library"),
            "qtaim_library_sha256": metadata.get("library_sha256"),
            "qtaim_worker_ceiling": metadata.get("qtaim_worker_ceiling"),
            "probe_max_abs_delta": metadata.get("probe_max_abs_delta"),
            "qtaim_commit": commit,
            "replay_result_uri": str(replay_path.resolve()),
            "replay_result_sha256": hashlib.sha256(replay_bytes).hexdigest(),
            "topology": {
                "status": int(topology["status"]),
                "search_flags": int(topology["search_flags"]),
                "counts_nbrc": geometry,
                "euler": int(topology["euler"]),
                "failed_local_tests": int(topology["failed_local_tests"]),
                "density_floor": topology["density_floor"],
                "requested_box_margin_bohr": topology.get("requested_box_margin_bohr"),
                "sampled_box_face_density_max": topology.get("sampled_box_face_density_max"),
                "critical_points": cp_records,
                "bond_paths": bond_paths,
            },
            "basin_integration": basin_metadata,
        },
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("replay_result", type=Path, help="complete result.json from replay_wfx.py")
    parser.add_argument("output", type=Path, help="packed qtaim.result.v1 JSON manifest")
    parser.add_argument("--hdf5", help="sibling HDF5 filename; defaults to OUTPUT stem plus .h5")
    args = parser.parse_args()
    document = make_result(args.replay_result.resolve(strict=True))
    hdf5_name = args.hdf5 or f"{args.output.stem}.h5"
    packed = rio.pack_hdf5(document, args.output, hdf5_name)
    rio.validate_hdf5(packed, args.output)
    print(f"packed {len(packed['arrays'])} arrays in {args.output.with_name(hdf5_name)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
