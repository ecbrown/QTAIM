"""Focused checks for CP2K trajectory pairing, explicit masses, and momentum."""

from __future__ import annotations

import json
import tempfile
import unittest
from pathlib import Path

import cp2k_xyz_trajectory as adapter
import qtaim_result_io as rio


class CP2KTrajectoryTest(unittest.TestCase):
    def _inputs(self, root: Path, mismatch: bool = False) -> tuple[Path, Path, Path, Path]:
        positions = root / "pos.xyz"
        velocities = root / "vel.xyz"
        mass_map = root / "masses.json"
        cp2k_input = root / "md.inp"
        positions.write_text(
            "2\n i = 0, time = 0.000, E = 0.0\n"
            "Ar36 5.0 5.0 5.0\nAr40 9.0 5.0 5.0\n"
            "2\n i = 1, time = 0.500, E = 0.0\n"
            "Ar36 5.1 5.0 5.0\nAr40 8.9 5.0 5.0\n",
            encoding="utf-8",
        )
        second_step = 2 if mismatch else 1
        velocities.write_text(
            "2\n i = 0, time = 0.000, E = 0.0\n"
            "Ar36 0.004 0.0 0.0\nAr40 -0.0036 0.0 0.0\n"
            f"2\n i = {second_step}, time = 0.500, E = 0.0\n"
            "Ar36 0.004 0.0 0.0\nAr40 -0.0036 0.0 0.0\n",
            encoding="utf-8",
        )
        mass_map.write_text(json.dumps({"particles": [
            {"index": 1, "label": "Ar36", "kind": "Ar36", "mass_u": 36.0},
            {"index": 2, "label": "Ar40", "kind": "Ar40", "mass_u": 40.0},
        ]}), encoding="utf-8")
        cp2k_input.write_text(
            "&FORCE_EVAL\n &SUBSYS\n"
            "  &KIND Ar36\n   ELEMENT Ar\n   MASS 36.0\n  &END KIND\n"
            "  &KIND Ar40\n   ELEMENT Ar\n   MASS 40.0\n  &END KIND\n"
            " &END SUBSYS\n&END FORCE_EVAL\n",
            encoding="utf-8",
        )
        return positions, velocities, mass_map, cp2k_input

    def test_explicit_isotope_mass_overrides_and_cp2k_momentum_units(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            paths = self._inputs(Path(directory))
            result = adapter.make_result(*paths)
            self.assertEqual(result["arrays"]["nuclear_mass"]["data"], [36.0, 40.0])
            self.assertAlmostEqual(result["arrays"]["nuclear_momentum"]["data"][0], 0.144)
            self.assertAlmostEqual(result["arrays"]["nuclear_momentum"]["data"][3], -0.144)
            self.assertAlmostEqual(result["arrays"]["nuclear_position"]["data"][0], 5.0 * adapter.ANGSTROM_TO_BOHR)
            self.assertEqual(result["arrays"]["nuclear_velocity"]["unit"], "bohr/au_time")

    def test_rejects_position_velocity_step_mismatch(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            paths = self._inputs(Path(directory), mismatch=True)
            with self.assertRaisesRegex(adapter.TrajectoryError, "frame 1 mismatch"):
                adapter.make_result(*paths)

    def test_rejects_mass_override_that_disagrees_with_cp2k_input(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            paths = list(self._inputs(Path(directory)))
            mass_map = json.loads(paths[2].read_text(encoding="utf-8"))
            mass_map["particles"][0]["mass_u"] = 40.0
            paths[2].write_text(json.dumps(mass_map), encoding="utf-8")
            with self.assertRaisesRegex(adapter.TrajectoryError, "disagrees with CP2K"):
                adapter.make_result(*paths)

    def test_native_fist_table_supplies_cp2k_resolved_masses_without_defaults(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            positions, velocities, _, _ = self._inputs(root)
            output = root / "md.out"
            output.write_text(
                "MODULE FIST: ATOMIC COORDINATES IN ANGSTROM\n\n"
                "  Atom Kind Name            X             Y             Z       q(eff)     Mass\n"
                "     1    1 Ar36         5.000000      5.000000      5.000000   0.0000  39.9480\n"
                "     2    2 Ar40         9.000000      5.000000      5.000000   0.0000  39.9480\n\n",
                encoding="utf-8",
            )
            result = adapter.make_result(positions, velocities, None, output_path=output)
            self.assertEqual(result["arrays"]["nuclear_mass"]["data"], [39.948, 39.948])
            self.assertEqual(result["metadata"]["mass_source"], "native CP2K FIST atom mass table")

    def test_native_quickstep_table_binds_element_labels_by_order(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            positions, velocities, _, _ = self._inputs(root)
            positions.write_text(positions.read_text(encoding="utf-8").replace("Ar36", "Ar").replace("Ar40", "Ar"),
                                 encoding="utf-8")
            velocities.write_text(velocities.read_text(encoding="utf-8").replace("Ar36", "Ar").replace("Ar40", "Ar"),
                                  encoding="utf-8")
            output = root / "md.out"
            output.write_text(
                "MODULE QUICKSTEP: ATOMIC COORDINATES IN ANGSTROM\n\n"
                "  Atom Kind Element          X             Y             Z       Z(eff)     Mass\n"
                "     1    1 Ar               5.000000      5.000000      5.000000  18.0000  36.0000\n"
                "     2    2 Ar               9.000000      5.000000      5.000000  18.0000  40.0000\n\n",
                encoding="utf-8",
            )
            result = adapter.make_result(positions, velocities, None, output_path=output)
            self.assertEqual(result["arrays"]["nuclear_mass"]["data"], [36.0, 40.0])
            self.assertEqual(result["metadata"]["mass_source"], "native CP2K QUICKSTEP atom mass table")

    def test_equal_printed_times_are_allowed_with_increasing_steps(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            positions, velocities, mass_map, cp2k_input = self._inputs(root)
            positions.write_text(positions.read_text(encoding="utf-8").replace("time = 0.500", "time = 0.000"),
                                 encoding="utf-8")
            velocities.write_text(velocities.read_text(encoding="utf-8").replace("time = 0.500", "time = 0.000"),
                                  encoding="utf-8")
            result = adapter.make_result(positions, velocities, mass_map, cp2k_input)
            self.assertEqual(result["arrays"]["simulation_time"]["data"], [0.0, 0.0])

    def test_aim_result_is_sha_bound_by_step_and_checks_available_time(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            paths = self._inputs(root)
            aim_path = root / "aim.json"
            rio.write_json({
                "schema": rio.SCHEMA_ID,
                "created_utc": "2026-12-10T00:00:00+00:00",
                "provenance": {"input_sha256": "a" * 64,
                               "producer": {"name": "fixture", "version": "1"}},
                "selection": {"field": "electron_density", "selector": "fixture",
                              "frame": {"id": "cp2k_step_0"}, "units": {"time": "fs"}},
                "quantities": {"electron_count": {"status": "available", "unit": "electron", "value": 2.0}},
                "arrays": {},
                "metadata": {"cp2k_step": 0, "cp2k_time_fs": 0.0},
            }, aim_path)
            result = adapter.make_result(*paths, aim_results=[f"0={aim_path}"])
            binding = result["metadata"]["aim_result_bindings"][0]
            self.assertEqual(binding["step"], 0)
            self.assertEqual(len(binding["sha256"]), 64)
            self.assertIn("geometry identity is not inferred", binding["binding"])


if __name__ == "__main__":
    unittest.main()
