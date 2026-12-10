#!/usr/bin/env python3
"""Bind CP2K XMOL positions and velocities to explicit per-particle masses.

CP2K emits legacy XMOL frames as ``natoms`` / ``i = N, time = T`` / atom
rows. For extended XYZ it emits ``Step=N Time=T``. Native CP2K trajectory
comments record time in fs; coordinates default to angstrom and velocities
default to bohr/au_time. No element masses are inferred.

Example::

    python tools/cp2k_xyz_trajectory.py md-pos-1.xyz md-vel-1.xyz md-motion.json \\
      --mass-map masses.json --cp2k-input md.inp --hdf5 md-motion-arrays.h5

``masses.json`` has one entry per trajectory particle, in order::

    {"particles": [
      {"index": 1, "label": "Ar36", "kind": "Ar36", "mass_u": 36.0},
      {"index": 2, "label": "Ar40", "kind": "Ar40", "mass_u": 40.0}
    ]}

Use either a CP2K input with explicit ``&KIND ... MASS`` overrides and a mass
map, or a CP2K output containing its native FIST/QS atomic-coordinate mass
table. CP2K prints those table masses to 0.0001 u. A mass map can also be
supplied with the output table to check each particle explicitly. All source
file SHA-256 values are recorded. The adapter rejects atom-order mismatches,
duplicate/restarted frame IDs, and position/velocity step or time mismatches.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import math
import re
import sys
from datetime import datetime, timezone
from pathlib import Path
from typing import Any, Sequence

from qtaim_result_io import SCHEMA_ID, ResultFormatError, inline_array, pack_hdf5, read_json, validate_hdf5, write_json


ANGSTROM_TO_BOHR = 1.8897261254578281
FS_TO_ATOMIC_TIME = 41.34137333518211
NUMBER = r"[-+]?(?:\d+(?:\.\d*)?|\.\d+)(?:[EeDd][-+]?\d+)?"
LEGACY_FRAME_RE = re.compile(rf"^\s*i\s*=\s*(\d+)\s*,\s*time\s*=\s*({NUMBER})(?:\s*,.*)?$", re.I)
EXT_STEP_RE = re.compile(r"(?:^|\s)Step=(\d+)(?:\s|$)", re.I)
EXT_TIME_RE = re.compile(rf"(?:^|\s)Time=({NUMBER})(?:\s|$)", re.I)


class TrajectoryError(ValueError):
    """Invalid, ambiguous, or unbound CP2K trajectory data."""


def _sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(block)
    return digest.hexdigest()


def _file_identity(path: Path) -> tuple[int, int, int, int]:
    stat = path.stat()
    return stat.st_dev, stat.st_ino, stat.st_size, stat.st_mtime_ns


def _number(token: str, where: str) -> float:
    try:
        value = float(token.replace("D", "E").replace("d", "e"))
    except ValueError as exc:
        raise TrajectoryError(f"{where} is not numeric: {token!r}") from exc
    if not math.isfinite(value):
        raise TrajectoryError(f"{where} must be finite")
    return value


def _frame_id(comment: str, path: Path, frame_index: int) -> tuple[int, float]:
    legacy = LEGACY_FRAME_RE.fullmatch(comment)
    if legacy:
        return int(legacy.group(1)), _number(legacy.group(2), f"{path} frame {frame_index} time")
    step, time = EXT_STEP_RE.search(comment), EXT_TIME_RE.search(comment)
    if step and time:
        return int(step.group(1)), _number(time.group(1), f"{path} frame {frame_index} time")
    raise TrajectoryError(
        f"{path} frame {frame_index} comment must contain CP2K 'i = <step>, time = <fs>' "
        "or EXTXYZ 'Step=<step> Time=<fs>'"
    )


def read_xyz(path: Path) -> list[dict[str, Any]]:
    """Read strict multi-frame CP2K XMOL / EXTXYZ atomic-coordinate rows."""
    try:
        lines = path.read_text(encoding="utf-8").splitlines()
    except (OSError, UnicodeDecodeError) as exc:
        raise TrajectoryError(f"cannot read UTF-8 trajectory {path}: {exc}") from exc
    frames: list[dict[str, Any]] = []
    offset = 0
    while offset < len(lines):
        if not lines[offset].strip():
            offset += 1
            continue
        try:
            natoms = int(lines[offset].strip())
        except ValueError as exc:
            raise TrajectoryError(f"{path} line {offset + 1}: expected atom count") from exc
        if natoms < 1:
            raise TrajectoryError(f"{path} line {offset + 1}: atom count must be positive")
        if offset + natoms + 1 >= len(lines):
            raise TrajectoryError(f"{path} line {offset + 1}: truncated XYZ frame")
        step, time_fs = _frame_id(lines[offset + 1], path, len(frames))
        labels: list[str] = []
        vectors: list[list[float]] = []
        for atom_index in range(natoms):
            line_number = offset + 3 + atom_index
            fields = lines[offset + 2 + atom_index].split()
            if len(fields) != 4:
                raise TrajectoryError(f"{path} line {line_number}: expected label and exactly three values")
            labels.append(fields[0])
            vectors.append([_number(item, f"{path} line {line_number}") for item in fields[1:]])
        frames.append({"step": step, "time_fs": time_fs, "labels": labels, "vectors": vectors})
        offset += natoms + 2
    if not frames:
        raise TrajectoryError(f"{path} contains no XYZ frames")
    seen: set[int] = set()
    for index, frame in enumerate(frames):
        step = frame["step"]
        if step in seen:
            raise TrajectoryError(f"{path} contains duplicate MD step {step}; restart/append ambiguity")
        seen.add(step)
        if index:
            previous = frames[index - 1]
            step_delta = step - previous["step"]
            time_delta = frame["time_fs"] - previous["time_fs"]
            if step_delta <= 0 or time_delta < 0:
                raise TrajectoryError(f"{path} frame IDs are not increasing or time decreases; restart ambiguity")
    return frames


def _parse_explicit_kind_masses(path: Path) -> dict[str, float]:
    """Read explicit MASS values from CP2K &KIND sections; never use element defaults."""
    try:
        lines = path.read_text(encoding="utf-8").splitlines()
    except (OSError, UnicodeDecodeError) as exc:
        raise TrajectoryError(f"cannot read CP2K input {path}: {exc}") from exc
    kind: str | None = None
    masses: dict[str, float] = {}
    for line_number, raw in enumerate(lines, 1):
        line = raw.split("!", 1)[0].strip()
        if not line:
            continue
        match = re.match(r"^&KIND\s+(\S+)", line, re.I)
        if match:
            if kind is not None:
                raise TrajectoryError(f"{path} line {line_number}: nested &KIND sections are unsupported")
            kind = match.group(1).strip('"\'')
            if kind in masses:
                raise TrajectoryError(f"{path}: repeated &KIND {kind!r}")
            masses[kind] = math.nan
            continue
        if re.match(r"^&END(?:\s+KIND)?\s*$", line, re.I) and kind is not None:
            kind = None
            continue
        if kind is not None:
            mass = re.match(rf"^MASS\s+({NUMBER})(?:\s|$)", line, re.I)
            if mass:
                if math.isfinite(masses[kind]):
                    raise TrajectoryError(f"{path}: &KIND {kind!r} has repeated MASS")
                value = _number(mass.group(1), f"{path} &KIND {kind} MASS")
                if value <= 0:
                    raise TrajectoryError(f"{path} &KIND {kind} MASS must be positive")
                masses[kind] = value
    if kind is not None:
        raise TrajectoryError(f"{path}: unterminated &KIND {kind!r}")
    return {name: value for name, value in masses.items() if math.isfinite(value)}


def _parse_fist_output_masses(path: Path, labels: list[str]) -> list[dict[str, Any]]:
    """Read the CP2K FIST/QS atomic-coordinate mass table in particle order."""
    try:
        lines = path.read_text(encoding="utf-8").splitlines()
    except (OSError, UnicodeDecodeError) as exc:
        raise TrajectoryError(f"cannot read CP2K output {path}: {exc}") from exc
    tables: list[list[dict[str, Any]]] = []
    index = 0
    while index < len(lines):
        if "ATOMIC COORDINATES IN" not in lines[index].upper() or not lines[index].lstrip().upper().startswith("MODULE "):
            index += 1
            continue
        module = lines[index].strip().split(":", 1)[0].removeprefix("MODULE ").strip()
        header = index + 1
        while header < len(lines) and header <= index + 5 and not (
            ("ATOM KIND NAME" in lines[header].upper() or "ATOM KIND ELEMENT" in lines[header].upper())
            and "MASS" in lines[header].upper()
        ):
            header += 1
        if header >= len(lines) or header > index + 5:
            index += 1
            continue
        rows: list[dict[str, Any]] = []
        cursor = header + 1
        while cursor < len(lines) and lines[cursor].strip():
            fields = lines[cursor].split()
            if not fields or not fields[0].isdigit():
                break
            if len(fields) < 8 or not fields[1].isdigit():
                raise TrajectoryError(f"{path} line {cursor + 1}: malformed CP2K atomic mass row")
            rows.append({"index": int(fields[0]), "kind_id": int(fields[1]), "label": fields[2],
                         "mass_u": _number(fields[-1], f"{path} line {cursor + 1} mass")})
            cursor += 1
        if rows:
            for row in rows:
                row["module"] = module
            tables.append(rows)
        index = max(cursor, index + 1)
    if not tables:
        raise TrajectoryError(f"{path} has no native CP2K FIST/QS 'Atom Kind ... Mass' coordinate table")
    expected = tables[0]
    if len(expected) != len(labels):
        raise TrajectoryError(f"CP2K mass table has {len(expected)} particles; trajectory has {len(labels)}")
    for particle_index, (row, label) in enumerate(zip(expected, labels, strict=True), 1):
        if row["index"] != particle_index or row["label"] != label or row["mass_u"] <= 0:
            raise TrajectoryError(
                f"CP2K mass table particle {particle_index} does not bind to trajectory label {label!r}"
            )
    for other in tables[1:]:
        if other != expected:
            raise TrajectoryError(f"{path} contains inconsistent repeated CP2K mass tables")
    return expected


def _read_mass_map(path: Path | None, input_path: Path | None, output_path: Path | None,
                   labels: list[str]) -> list[dict[str, Any]]:
    output_particles = _parse_fist_output_masses(output_path, labels) if output_path else None
    input_masses = _parse_explicit_kind_masses(input_path) if input_path else None
    if path is None:
        if output_particles is None:
            raise TrajectoryError("provide --mass-map with --cp2k-input, or provide --cp2k-output")
        return [{"index": row["index"], "label": row["label"], "kind": row["kind_id"],
                 "mass_u": row["mass_u"], "mass_source": f"native CP2K {row['module']} atom mass table"}
                for row in output_particles]
    try:
        data = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, UnicodeDecodeError, json.JSONDecodeError) as exc:
        raise TrajectoryError(f"cannot read mass map {path}: {exc}") from exc
    if not isinstance(data, dict) or set(data) != {"particles"} or not isinstance(data["particles"], list):
        raise TrajectoryError("mass map must be an object containing only a particles array")
    if len(data["particles"]) != len(labels):
        raise TrajectoryError(f"mass map has {len(data['particles'])} particles; trajectory has {len(labels)}")
    particles = []
    required = {"index", "label", "mass_u"}
    for index, (atom, trajectory_label) in enumerate(zip(data["particles"], labels, strict=True), 1):
        if not isinstance(atom, dict) or set(atom) not in (required, required | {"kind"}):
            raise TrajectoryError(f"mass map particle {index} must contain index, label, mass_u, and optional kind")
        if atom["index"] != index or isinstance(atom["index"], bool):
            raise TrajectoryError(f"mass map particle {index} has incorrect index/order")
        if atom["label"] != trajectory_label or not isinstance(atom["label"], str):
            raise TrajectoryError(
                f"mass map particle {index} label {atom['label']!r} does not match trajectory label {trajectory_label!r}"
            )
        mass_u = atom["mass_u"]
        if isinstance(mass_u, bool) or not isinstance(mass_u, (int, float)) or not math.isfinite(mass_u) or mass_u <= 0:
            raise TrajectoryError(f"mass map particle {index} mass_u must be a positive finite number")
        kind = atom.get("kind")
        if input_masses is not None:
            if not isinstance(kind, str) or not kind:
                raise TrajectoryError(f"mass map particle {index} needs a CP2K KIND name for --cp2k-input")
            if kind not in input_masses:
                raise TrajectoryError(
                    f"CP2K input has no explicit &KIND {kind} MASS; element-derived defaults are not accepted"
                )
            if not math.isclose(float(mass_u), input_masses[kind], rel_tol=1e-12, abs_tol=0.0):
                raise TrajectoryError(
                    f"mass map particle {index} mass {mass_u} u disagrees with CP2K &KIND "
                    f"{kind} MASS {input_masses[kind]} u"
                )
        if output_particles is not None:
            row = output_particles[index - 1]
            if kind is not None and str(row["kind_id"]) != str(kind):
                raise TrajectoryError(f"mass map particle {index} kind id does not match CP2K output")
            if not math.isclose(float(mass_u), row["mass_u"], rel_tol=0.0, abs_tol=5.1e-5):
                raise TrajectoryError(f"mass map particle {index} mass does not match CP2K output")
        particle = {"index": index, "label": trajectory_label, "kind": kind, "mass_u": float(mass_u)}
        if output_particles is not None:
            particle["mass_source"] = f"native CP2K {output_particles[index - 1]['module']} atom mass table"
        particles.append(particle)
    return particles


def _position_factor(unit: str) -> float:
    choices = {"angstrom": ANGSTROM_TO_BOHR, "bohr": 1.0}
    try:
        return choices[unit]
    except KeyError as exc:
        raise TrajectoryError(f"unsupported position unit {unit!r}; use angstrom or bohr") from exc


def _velocity_factor(unit: str) -> float:
    choices = {
        "bohr/au_time": 1.0,
        "angstrom/au_time": ANGSTROM_TO_BOHR,
        "bohr/fs": 1.0 / FS_TO_ATOMIC_TIME,
        "angstrom/fs": ANGSTROM_TO_BOHR / FS_TO_ATOMIC_TIME,
    }
    try:
        return choices[unit]
    except KeyError as exc:
        raise TrajectoryError(
            f"unsupported velocity unit {unit!r}; use bohr/au_time, angstrom/au_time, bohr/fs, or angstrom/fs"
        ) from exc


def _read_aim_reference(spec: str, expected_times: dict[int, float]) -> dict[str, Any]:
    if "=" not in spec:
        raise TrajectoryError("--aim-result must have STEP=PATH form")
    step_text, path_text = spec.split("=", 1)
    try:
        step = int(step_text)
    except ValueError as exc:
        raise TrajectoryError(f"invalid --aim-result step {step_text!r}") from exc
    if step not in expected_times:
        raise TrajectoryError(f"AIM result step {step} is not present in the paired trajectory")
    path = Path(path_text)
    source_identity = _file_identity(path)
    document = read_json(path)
    if any("storage" in array for array in document["arrays"].values()):
        validate_hdf5(document, path)
    metadata = document.get("metadata", {})
    for key in ("cp2k_step", "cp2k_md_step", "md_step"):
        if key in metadata and metadata[key] != step:
            raise TrajectoryError(f"AIM result {path} metadata {key}={metadata[key]!r} disagrees with mapped step {step}")
    time_key = next((key for key in ("cp2k_time_fs", "time_fs", "simulation_time_fs", "md_time_fs")
                     if key in metadata), None)
    aim_time_fs = None
    if time_key is not None:
        aim_time_fs = _number(str(metadata[time_key]), f"AIM result {path} metadata {time_key}")
        if not math.isclose(aim_time_fs, expected_times[step], rel_tol=0.0, abs_tol=5.1e-4):
            raise TrajectoryError(f"AIM result {path} time {aim_time_fs} fs disagrees with trajectory step {step}")
    digest = _sha256(path)
    if _file_identity(path) != source_identity:
        raise TrajectoryError(f"AIM result changed while being archived: {path}")
    return {"step": step, "path": str(path), "sha256": digest,
            "binding": ("externally declared by MD step; reported time checked; geometry identity is not inferred"
                        if time_key else "externally declared by MD step; geometry identity is not inferred"),
            "time_metadata_key": time_key, "time_fs": aim_time_fs,
            "selection_frame_id": document["selection"]["frame"]["id"]}


def make_result(position_path: Path, velocity_path: Path, mass_map_path: Path | None,
                input_path: Path | None = None, output_path: Path | None = None,
                *, position_unit: str = "angstrom", velocity_unit: str = "bohr/au_time",
                aim_results: Sequence[str] = ()) -> dict[str, Any]:
    source_files = {"positions": position_path, "velocities": velocity_path}
    for role, path in (("mass_map", mass_map_path), ("cp2k_input", input_path), ("cp2k_output", output_path)):
        if path is not None:
            source_files[role] = path
    source_identities = {role: _file_identity(path) for role, path in source_files.items()}
    positions, velocities = read_xyz(position_path), read_xyz(velocity_path)
    if len(positions) != len(velocities):
        raise TrajectoryError("position and velocity trajectories have different frame counts")
    for index, (pos, vel) in enumerate(zip(positions, velocities, strict=True)):
        if pos["step"] != vel["step"] or not math.isclose(pos["time_fs"], vel["time_fs"], rel_tol=0.0, abs_tol=1e-9):
            raise TrajectoryError(
                f"position/velocity frame {index} mismatch: position step/time={pos['step']}/{pos['time_fs']} fs, "
                f"velocity={vel['step']}/{vel['time_fs']} fs"
            )
        if pos["labels"] != vel["labels"]:
            raise TrajectoryError(f"position/velocity frame {index} atom labels/order differ")
        if index and pos["labels"] != positions[0]["labels"]:
            raise TrajectoryError(f"position frame {index} atom labels/order differ from the first frame")
    labels = positions[0]["labels"]
    particles = _read_mass_map(mass_map_path, input_path, output_path, labels)
    pos_factor, vel_factor = _position_factor(position_unit), _velocity_factor(velocity_unit)
    natom, nframe = len(labels), len(positions)
    pos_values = [component * pos_factor for frame in positions for vector in frame["vectors"] for component in vector]
    vel_values = [component * vel_factor for frame in velocities for vector in frame["vectors"] for component in vector]
    mass_values = [atom["mass_u"] for atom in particles]
    momentum_values = [mass_values[atom] * vel_values[(frame * natom + atom) * 3 + axis]
                       for frame in range(nframe) for atom in range(natom) for axis in range(3)]
    steps = [float(frame["step"]) for frame in positions]
    times = [float(frame["time_fs"]) for frame in positions]

    arrays = {
        "nuclear_position": inline_array(pos_values, [nframe, natom, 3], "bohr",
                                           "CP2K nuclear positions; row order follows CP2K atom output."),
        "nuclear_velocity": inline_array(vel_values, [nframe, natom, 3], "bohr/au_time",
                                           "CP2K nuclear velocities; not an electronic current or boundary speed."),
        "nuclear_mass": inline_array(mass_values, [natom], "u", "Explicit CP2K per-particle simulation masses."),
        "nuclear_momentum": inline_array(momentum_values, [nframe, natom, 3], "u*bohr/au_time",
                                           "Nuclear momentum p_i=m_i v_i from explicit simulation masses."),
        "cp2k_md_step": inline_array(steps, [nframe], "MD_step"),
        "simulation_time": inline_array(times, [nframe], "fs"),
    }
    quantities = {name: {"status": "available", "array": name, "unit": descriptor["unit"]}
                  for name, descriptor in arrays.items()}
    expected_times = {frame["step"]: frame["time_fs"] for frame in positions}
    aim_bindings = [_read_aim_reference(spec, expected_times) for spec in aim_results]
    aim_steps = [binding["step"] for binding in aim_bindings]
    if len(aim_steps) != len(set(aim_steps)):
        raise TrajectoryError("duplicate --aim-result mapping for an MD step")
    source_hashes = {role: {"file": path.name, "sha256": _sha256(path)}
                     for role, path in source_files.items()}
    for role, path in source_files.items():
        if _file_identity(path) != source_identities[role]:
            raise TrajectoryError(f"CP2K source changed while being archived: {path}")
    combined = hashlib.sha256()
    for name in sorted(source_hashes):
        combined.update(name.encode("utf-8") + b"\0" + source_hashes[name]["sha256"].encode("ascii") + b"\n")
    return {
        "schema": SCHEMA_ID,
        "created_utc": datetime.now(timezone.utc).isoformat(),
        "provenance": {
            "input_sha256": combined.hexdigest(),
            "producer": {"name": "cp2k_xyz_trajectory", "version": "1",
                         "source_sha256": _sha256(Path(__file__))},
        },
        "selection": {
            "field": "nuclear_positions_velocities_momenta",
            "selector": "CP2K Cartesian nuclear MD trajectory",
            "frame": {"id": "cp2k_md_trajectory",
                      "description": "Nuclear trajectory in CP2K atom order; no electronic-current or moving-boundary-speed data."},
            "units": {"position": "bohr", "velocity": "bohr/au_time", "mass": "u",
                      "momentum": "u*bohr/au_time", "time": "fs", "step": "MD_step"},
        },
        "quantities": quantities,
        "arrays": arrays,
        "metadata": {
            "scope": "nuclear_motion_only",
            "data_domain": "nuclear_positions_velocities_masses_and_momenta",
            "electronic_current": "not represented",
            "boundary_speed": "not represented",
            "source_hashes_sha256": source_hashes,
            "cp2k_source": "CP2K legacy XMOL/XYZ or EXTXYZ output; comment time is fs",
            "mass_source": ("explicit &KIND MASS values" if input_path else
                            particles[0]["mass_source"]),
            "cp2k_output_mass_table_precision_u": 0.0001 if output_path else None,
            "input_position_unit": position_unit,
            "input_velocity_unit": velocity_unit,
            "atom_order": [{"index": atom["index"], "label": atom["label"], "kind": atom["kind"],
                            "mass_u": atom["mass_u"]} for atom in particles],
            "frames": [{"index": index, "step": frame["step"], "time_fs": frame["time_fs"]}
                       for index, frame in enumerate(positions)],
            "aim_result_bindings": aim_bindings,
        },
    }


def _build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("positions", type=Path, help="CP2K position XMOL/XYZ trajectory")
    parser.add_argument("velocities", type=Path, help="CP2K velocity XMOL/XYZ trajectory")
    parser.add_argument("output", type=Path, help="output qtaim.result.v1 JSON manifest")
    parser.add_argument("--mass-map", type=Path, help="explicit per-particle masses JSON; required with --cp2k-input")
    mass_source = parser.add_mutually_exclusive_group(required=True)
    mass_source.add_argument("--cp2k-input", type=Path,
                             help="CP2K input with explicit &KIND MASS overrides matching the mass map")
    mass_source.add_argument("--cp2k-output", type=Path,
                             help="CP2K output with native FIST/QS 'Atom Kind ... Mass' table (printed precision 0.0001 u)")
    parser.add_argument("--position-unit", choices=("angstrom", "bohr"), default="angstrom",
                        help="input coordinate unit (CP2K TRAJECTORY default: angstrom)")
    parser.add_argument("--velocity-unit", choices=("bohr/au_time", "angstrom/au_time", "bohr/fs", "angstrom/fs"),
                        default="bohr/au_time", help="input velocity unit (CP2K VELOCITIES default: bohr/au_time)")
    parser.add_argument("--aim-result", action="append", default=[], metavar="STEP=PATH",
                        help="bind an AIM result by MD step and store its SHA-256; repeat as needed")
    parser.add_argument("--hdf5", metavar="SIBLING.h5", help="write arrays to optional HDF5 sidecar")
    parser.add_argument("--force", action="store_true", help="replace an existing JSON output")
    return parser


def main(argv: Sequence[str] | None = None) -> int:
    parser = _build_parser()
    args = parser.parse_args(argv)
    try:
        result = make_result(args.positions, args.velocities, args.mass_map, args.cp2k_input, args.cp2k_output,
                             position_unit=args.position_unit, velocity_unit=args.velocity_unit,
                             aim_results=args.aim_result)
        inputs = [args.positions, args.velocities, args.mass_map, args.cp2k_input, args.cp2k_output]
        inputs.extend(Path(reference["path"]) for reference in result["metadata"]["aim_result_bindings"])
        if any(path is not None and path.resolve() == args.output.resolve() for path in inputs):
            raise TrajectoryError("the output manifest must have a different path from every source file")
        if args.hdf5:
            if args.output.resolve() == (args.output.parent / args.hdf5).resolve():
                raise TrajectoryError("the HDF5 sidecar must have a different path from the manifest")
            pack_hdf5(result, args.output, args.hdf5, overwrite=args.force)
            print(f"wrote qtaim.result.v1 manifest {args.output} and HDF5 sidecar {args.hdf5}")
        else:
            write_json(result, args.output, overwrite=args.force)
            print(f"wrote qtaim.result.v1 trajectory archive {args.output}")
        return 0
    except (OSError, ResultFormatError, RuntimeError, TrajectoryError) as exc:
        parser.exit(2, f"error: {exc}\n")
    return 2


if __name__ == "__main__":
    sys.exit(main())
