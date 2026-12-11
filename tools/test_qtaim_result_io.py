"""Small regression checks for strict JSON and the optional HDF5 array path."""

from __future__ import annotations

import copy
import hashlib
import tempfile
import unittest
from pathlib import Path

import qtaim_result_io as rio


def sample_document() -> dict:
    return {
        "schema": "qtaim.result.v1",
        "provenance": {
            "input_sha256": "a" * 64,
            "input_uri": "fixture.wfx",
            "producer": {"name": "test-fixture", "version": "1.0"},
        },
        "selection": {
            "field": "electron_density",
            "selector": "grid:small-1",
            "frame": {"id": "molecular_cartesian"},
            "units": {"coordinate": "bohr", "time": "atomic_time"},
        },
        "quantities": {
            "electron_count": {"unit": "electron", "status": "available", "value": 2.0},
            "density": {"unit": "electron/bohr^3", "status": "available", "array": "rho"},
            "unavailable_example": {
                "unit": "hartree", "status": "not_computed", "value": None, "reason": "not requested",
            },
        },
        "arrays": {
            "rho": rio.inline_array([1.0, 0.5, 0.25, 0.125], [2, 2], "electron/bohr^3"),
        },
        "metadata": {"note": "round-trip fixture", "iteration": 3},
    }


class ResultIOTest(unittest.TestCase):
    def test_state_identity_round_trips_through_json_and_hdf5_root_attributes(self) -> None:
        try:
            import h5py  # noqa: F401
        except ImportError:
            self.skipTest("optional h5py dependency is not installed")

        document = sample_document()
        document["metadata"].update({
            "density_representation": "selected_spinor_1rdm",
            "state_1rdm": {
                "wfx_state": 1, "root": 1, "symmetry": 17,
                "kind": "COSCI_GOSCIP_UNRELAXED",
            },
            "cosci_trdm_density": {
                "source_program": "PAMGOS", "density_kind": "COSCI_GOSCIP_UNRELAXED",
                "state_root": 1, "state_symmetry": 17, "wfx_state": 1,
                "symmetry_label": "1u", "source_wfx_sha256": "a" * 64,
            },
            "state_identity": {
                "schema": "qtaim.state_identity.v1",
                "native_state": {
                    "root": 1, "symmetry_index": 17, "symmetry_index_role": "source_symmetry_index",
                    "wfx_ordinal": 1, "density_kind": "COSCI_GOSCIP_UNRELAXED",
                },
                "wfx": {
                    "sha256": "a" * 64, "container_1rdm_kind": "CI_UNRELAXED",
                    "kramers_1rdm_kind": "COSCI_GOSCIP_UNRELAXED", "ensemble_label": "COSCI_1u_R1",
                },
                "source": {
                    "program": "PAMGOS", "artifact_kind": "PAMGOS_COSCI_HDF5",
                    "checkpoint_basename": "F-cosci.h5", "checkpoint_sha256": "b" * 64,
                    "checkpoint_file_sha256_verified": True,
                    "receipt": {
                        "kind": "PAMGOS_COSCI_ROOT_MANIFEST", "sha256": "c" * 64,
                        "checkpoint_sha256": "b" * 64,
                        "selected_record": {
                            "source_root": 1, "source_symmetry_index": 17, "source_symmetry_label": "1u",
                            "wfx_sha256": "a" * 64, "wfx_source_program": "PAMGOS",
                            "ci_vector_record_sha256": "d" * 64,
                            "determinant_record_sha256": "e" * 64,
                            "hdf5_active_dm1_record_sha256": "f" * 64,
                            "mdtriv_file_sha256": "0" * 64,
                        },
                    },
                    "native_1rdm_comparison": {
                        "dimension": 20, "max_abs_difference": 0.0,
                        "absolute_tolerance": 1.0e-12, "wfx_ordinal": 1,
                    },
                },
            },
        })
        rio.validate_document(document)

        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            manifest = root / "state.json"
            packed = rio.pack_hdf5(document, manifest, "state.h5")
            rio.validate_hdf5(packed, manifest)
            with h5py.File(root / "state.h5", "r+") as h5:
                self.assertEqual(h5.attrs["qtaim_state_identity_sha256"],
                                 hashlib.sha256(h5.attrs["qtaim_state_identity_json"].encode("utf-8")).hexdigest())
                h5.attrs["qtaim_state_identity_json"] = "{}"
            with self.assertRaisesRegex(rio.ResultFormatError, "state identity attributes"):
                rio.validate_hdf5(packed, manifest)

    def test_json_read_write_and_hdf5_round_trip(self) -> None:
        try:
            import h5py  # noqa: F401
        except ImportError:
            self.skipTest("optional h5py dependency is not installed")

        original = sample_document()
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            inline_path = root / "inline.json"
            packed_path = root / "packed.json"
            restored_path = root / "restored.json"
            rio.write_json(original, inline_path)
            loaded = rio.read_json(inline_path)
            self.assertEqual(loaded, original)

            packed = rio.pack_hdf5(loaded, packed_path, "arrays.h5")
            rio.validate_hdf5(packed, packed_path)
            restored = rio.unpack_hdf5(rio.read_json(packed_path), packed_path)
            rio.write_json(restored, restored_path)
            self.assertEqual(rio.read_json(restored_path), original)
            self.assertEqual(packed["metadata"], original["metadata"])
            self.assertEqual(packed["arrays"]["rho"]["storage"], {
                "format": "hdf5", "file": "arrays.h5", "dataset": "/arrays/rho",
            })

    def test_rejects_non_json_nonfinite_and_bad_array_shape(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            bad = Path(tmp) / "bad.json"
            bad.write_text('{"not_json": NaN}', encoding="utf-8")
            with self.assertRaises(rio.ResultFormatError):
                rio.read_json(bad)
        document = sample_document()
        document["arrays"]["rho"]["data"] = [1.0]
        with self.assertRaises(rio.ResultFormatError):
            rio.validate_document(document)

    def test_force_does_not_replace_existing_hdf5_generation(self) -> None:
        try:
            import h5py  # noqa: F401
        except ImportError:
            self.skipTest("optional h5py dependency is not installed")

        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            manifest = root / "result.json"
            sidecar = root / "arrays.h5"
            first = sample_document()
            rio.pack_hdf5(first, manifest, sidecar.name)
            hdf5_before = hashlib.sha256(sidecar.read_bytes()).hexdigest()
            manifest_before = manifest.read_bytes()

            second = sample_document()
            second["metadata"]["note"] = "new generation"
            with self.assertRaises(FileExistsError):
                rio.pack_hdf5(second, manifest, sidecar.name, overwrite=True)

            self.assertEqual(hashlib.sha256(sidecar.read_bytes()).hexdigest(), hdf5_before)
            self.assertEqual(manifest.read_bytes(), manifest_before)

    def test_failed_manifest_commit_removes_only_new_sidecar(self) -> None:
        try:
            import h5py  # noqa: F401
        except ImportError:
            self.skipTest("optional h5py dependency is not installed")

        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            blocked_manifest = root / "manifest-is-a-directory"
            blocked_manifest.mkdir()
            sidecar = root / "fresh-arrays.h5"
            with self.assertRaises(OSError):
                rio.pack_hdf5(sample_document(), blocked_manifest, sidecar.name, overwrite=True)
            self.assertTrue(blocked_manifest.is_dir())
            self.assertFalse(sidecar.exists())

    def test_hdf5_external_link_is_rejected(self) -> None:
        try:
            import h5py
            import numpy as np
        except ImportError:
            self.skipTest("optional h5py dependency is not installed")

        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            target = root / "target.h5"
            sidecar = root / "arrays.h5"
            manifest = root / "result.json"
            document = copy.deepcopy(sample_document())
            descriptor = document["arrays"]["rho"]
            values = descriptor.pop("data")
            descriptor["storage"] = {"format": "hdf5", "file": sidecar.name,
                                      "dataset": "/arrays/rho"}
            rio.write_json(document, manifest)

            data = np.asarray(values, dtype=np.dtype("<f8")).reshape((2, 2), order="C")
            with h5py.File(target, "w") as h5:
                dataset = h5.create_dataset("/arrays/rho", data=data, dtype=np.dtype("<f8"))
                dataset.attrs["unit"] = descriptor["unit"]
                dataset.attrs["order"] = "row-major"
                dataset.attrs["sha256"] = descriptor["sha256"]
            with h5py.File(sidecar, "w") as h5:
                h5["arrays"] = h5py.ExternalLink(target.name, "/arrays")

            with self.assertRaisesRegex(rio.ResultFormatError, "external or soft links"):
                rio.validate_hdf5(rio.read_json(manifest), manifest)


if __name__ == "__main__":
    unittest.main()
