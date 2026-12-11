#!/usr/bin/env python3
"""Verify and replay the frozen H₂⁺ and HD⁺ joint pilot from its public data."""

import argparse
import hashlib
import json
from math import fsum, isclose
from pathlib import Path

import numpy as np
from scipy.linalg import eigh
from scipy.sparse import csc_matrix, eye
from scipy.sparse.linalg import splu


def verify_manifest(root, manifest):
    for name, expected in manifest["files"].items():
        path = (root / name).resolve()
        if not path.is_relative_to(root):
            raise ValueError(f"manifest path is outside the archive: {name}")
        with path.open("rb") as stream:
            actual = hashlib.file_digest(stream, "sha256").hexdigest()
        if actual != expected:
            raise ValueError(f"SHA-256 mismatch: {name}")


def replay_case(directory, options):
    with np.load(directory / "operators.npz") as matrices:
        static = matrices["static_hamiltonian"]
        drive = matrices["dipole"]
        box = matrices["positive_energy_box_projector"]
        reconstruction = matrices["original_coefficient_map"]
    with np.load(directory / "reference.npz") as snapshot:
        steps = snapshot["step_indices"]
        expected = snapshot["original_spinor_coefficients"]
    pulse = options["pulse"]
    dt, duration = pulse["dt_au"], pulse["end_au"]
    count = round(duration / dt)
    if steps[0] != 0 or steps[-1] != count or np.any(np.diff(steps) <= 0):
        raise ValueError("sampled steps must increase from the initial state to the end of the pulse")
    for name, matrix in (("static Hamiltonian", static), ("dipole", drive), ("box projector", box)):
        if np.max(abs(matrix - matrix.conj().T)) > 1e-11:
            raise ArithmeticError(f"{name} fails the Hermiticity check")
    if np.max(abs(box @ box - box)) > 1e-11:
        raise ArithmeticError("box projection is not idempotent")

    values, vectors = eigh(static, subset_by_index=[0, 0])
    state = vectors[:, 0]
    h0, dipole = csc_matrix(static), csc_matrix(drive)
    identity = eye(len(state), format="csc", dtype=complex)
    first = reconstruction @ state.reshape(expected.shape[1:])
    phase = np.vdot(first, expected[0])
    state *= phase / abs(phase)
    error = 0.0
    norm_error = 0.0
    sample = 0
    for step in range(count + 1):
        if step == steps[sample]:
            computed = reconstruction @ state.reshape(expected.shape[1:])
            error = max(error, float(np.max(abs(computed - expected[sample]))))
            sample += 1
        norm_error = max(norm_error, abs(np.vdot(state, state).real - 1))
        if step == count:
            break
        time = (step + .5) * dt
        amplitude = pulse["strength_per_component_au"] * np.sin(np.pi * time / duration)**2 * sum(
            np.cos(omega * (time - duration / 2)) for omega in pulse["frequencies_au"]
        )
        midpoint = .5j * dt * (h0 + amplitude * dipole)
        state = splu(identity + midpoint).solve(state - midpoint @ state)

    observed = {
        "initial_energy_Ha": float(values[0]),
        "end_energy_Ha": float(np.vdot(state, static @ state).real),
        "end_positive_box_population": float(np.vdot(state, box @ state).real),
    }
    differences = {key: value - options[key] for key, value in observed.items()}
    # Allow for independent eigensolver phases, sparse pivoting, and accumulated roundoff.
    if error > 1e-9 or norm_error > 1e-9 or max(map(abs, differences.values())) > 1e-9:
        raise ArithmeticError(f"replay differs from the archived sample: {error:.5g}, {differences}")
    return {**observed, "difference_from_archive": differences,
            "max_sampled_spinor_coefficient_difference": error,
            "max_norm_remainder": float(norm_error), "steps": count, "verified_samples": len(steps)}


def verify_regional_balances(directory):
    def check(value, expected, name):
        if not isclose(value, expected, rel_tol=0, abs_tol=1e-13):
            raise ArithmeticError(f"{directory.name} {name} differs from its archived ledger")

    results = {}
    for report in sorted(directory.glob("*p[0-9]*.json")):
        data = json.loads(report.read_text())
        kinds = ("ledger", "clamped_electronic_energy_ledger_Ha", "clamped_electronic_axial_momentum_ledger_au")
        for kind in kinds:
            ledger = data[kind]
            outward = (ledger[key] for key in ("ordinary_top", "sweep", "floor", "cylinder"))
            residual = fsum((ledger["cap_end"], -ledger["cap_start"], *outward))
            check(residual, ledger["raw_remainder"], f"{report.name} {kind} raw balance")
            for key, value in ledger.items():
                if key.startswith("remainder_with_"):
                    source = key.removeprefix("remainder_with_")
                    if source == "separated_sources":
                        correction = ledger["nuclear_projection_source"] + ledger["field_and_drive_projection_source"]
                    else:
                        correction = ledger[source]
                    check(residual - correction, value, f"{report.name} {kind} {source}")
        results[report.name] = len(kinds)
    field = json.loads((directory / "transverse-maxwell.json").read_text())
    field_raw = fsum((field["cap_end_Ha"], -field["cap_start_Ha"], field["ordinary_top_Ha"],
                      field["sweep_Ha"], field["floor_Ha"], field["cylinder_Ha"]))
    field_residual = field_raw - field["projected_matter_source_Ha"]
    if not isclose(field_residual, field["remainder_with_projected_matter_source_Ha"], rel_tol=0, abs_tol=1e-24):
        raise ArithmeticError(f"{directory.name} transverse Maxwell balance differs from its archived ledger")
    results["transverse-maxwell.json"] = 1
    return results


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("archive", nargs="?", type=Path, default=Path(__file__).resolve().parent)
    cli.add_argument("--verify-only", action="store_true", help="verify file hashes without time propagation")
    args = cli.parse_args()
    root = args.archive.resolve()
    manifest = json.loads((root / "manifest.json").read_text())
    if manifest["schema"] != "aim-flagship-pilot-v1":
        cli.error("unsupported archive schema")
    verify_manifest(root, manifest)
    summary = {"verified_files": len(manifest["files"])}
    summary["verified_regional_ledgers"] = {
        ion: verify_regional_balances(root / ion) for ion in manifest["cases"]
    }
    if not args.verify_only:
        summary["replays"] = {
            ion: replay_case(root / ion, options) for ion, options in manifest["cases"].items()
        }
    print(json.dumps(summary, indent=2, allow_nan=False))


if __name__ == "__main__":
    main()
