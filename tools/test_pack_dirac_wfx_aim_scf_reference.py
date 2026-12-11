"""Opt-in archive transport for root-free native DIRAC SCF references."""

from __future__ import annotations

import hashlib
import json
from pathlib import Path
import sys
import tempfile
import unittest


TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))
import pack_dirac_wfx_aim as packer
import qtaim_result_io as rio


def digest(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


class ScfReferenceIdentityTests(unittest.TestCase):
    def setUp(self) -> None:
        self.temporary = tempfile.TemporaryDirectory(prefix="qtaim-scf-identity-")
        self.root = Path(self.temporary.name)
        self.wfx = self.root / "selected.wfx"
        self.checkpoint = self.root / "CHECKPOINT.h5"
        self.input = self.root / "dhf.inp"
        self.molecule = self.root / "molecule.mol"
        self.capture = self.root / "capture.json"
        self.receipt = self.root / "scf-verification.json"
        self.replay = self.root / "replay.json"
        self.wfx.write_text(
            """<Relativistic Hamiltonian>
 4C-DC  1.37035999177E+02
</Relativistic Hamiltonian>
<Kramers Symmetry Mode>
 KR
</Kramers Symmetry Mode>
<State Ensemble Metadata>
 1
 1  0  1  1.000000000000000E+00  -2.800000000000000E+00  4C-DHF_AOC
</State Ensemble Metadata>
<Number of Electrons>
 2
</Number of Electrons>
<State Specific 1-RDMs>
<RDM Block>
 1  CI_UNRELAXED
</RDM Block>
</State Specific 1-RDMs>
""", encoding="utf-8")
        self.checkpoint.write_bytes(b"synthetic native checkpoint")
        self.input.write_text("**WAVE FUNCTIONS\n.HF\n.OPEN SHELL\n", encoding="utf-8")
        self.molecule.write_text("He fixture\n", encoding="utf-8")
        wfx_sha, checkpoint_sha = digest(self.wfx), digest(self.checkpoint)
        self.capture.write_text(json.dumps({
            "status": "captured",
            "output_checkpoint_lineage": {"after_invocation": {"sha256": checkpoint_sha}},
            "wfx": [{"sha256": wfx_sha}],
        }), encoding="utf-8")
        self.write_receipt("SCF_AOC_REFERENCE")
        self.replay.write_text(json.dumps({
            "input_title": "AOC SCF fixture",
            "wfx": str(self.wfx),
            "wfx_sha256": wfx_sha,
            "density": "native relativistic electron density",
            "wfx_electrons": 2,
            "n_electrons": 2.0,
            "coordinates_bohr": [[0.0, 0.0, 0.0]],
            "nuclear_charges": [2.0],
            "hamiltonian": "4C-DC",
            "topology": {
                "status": 0, "search_flags": 0, "counts_nbrc": [1, 0, 0, 0],
                "euler": 1, "failed_local_tests": 0, "density_floor": 1.0e-10,
                "critical_points_flat14": [], "bond_paths": [],
            },
        }), encoding="utf-8")

    def tearDown(self) -> None:
        self.temporary.cleanup()

    def write_receipt(self, reference_kind: str) -> None:
        self.capture.write_text(json.dumps({
            "status": "captured",
            "output_checkpoint_lineage": {"after_invocation": {"sha256": digest(self.checkpoint)}},
            "wfx": [{"sha256": digest(self.wfx)}],
        }), encoding="utf-8")
        self.receipt.write_text(json.dumps({
            "schema": "dirac.scf-native-wfx-verification.v1",
            "verified": True,
            "claim_scope": "ordinary DIRAC SCF reference; no resolved COSCI root is asserted",
            "identity": {
                "reference_kind": reference_kind, "source_program": "DIRAC_SCF",
                "root": None, "symmetry": None, "hamiltonian": "4C-DC", "kramers_mode": "KR",
                "native_scf": {
                    "energy_hartree": -2.8, "electron_count": 2, "electron_kramers_pairs": 2,
                    "positronic_kramers_pairs_excluded": 2,
                    "occupation_mode": "average_of_configuration",
                    "fractional_pair_occupations": [1.0],
                    "dataset_sha256": {
                        "orbitals_C1_sha256": "a" * 64, "occupations_C1_sha256": "b" * 64,
                        "eigenvalues_C1_sha256": "c" * 64, "mo_index_C1_sha256": "d" * 64,
                    },
                },
                "wfx": {
                    "path": str(self.wfx), "sha256": digest(self.wfx), "ordinal": 1,
                    "container_density_kind": "CI_UNRELAXED", "ensemble_label": "4C-DHF_AOC",
                    "hamiltonian": "4C-DC", "kramers_mode": "KR",
                },
            },
            "sources": {
                "checkpoint": {"path": str(self.checkpoint), "sha256": digest(self.checkpoint)},
                "input": {"path": str(self.input), "sha256": digest(self.input)},
                "molecule": {"path": str(self.molecule), "sha256": digest(self.molecule)},
                "capture_result": {
                    "path": str(self.capture), "sha256": digest(self.capture),
                    "checkpoint_digest_bound": True, "wfx_digest_bound": True,
                },
                "basis_helper": {"path": "optional-external-helper.py", "sha256": "e" * 64},
            },
            "checks": {
                "embedded_input_and_molecule_match": True,
                "hamiltonian_picture": "4C-DC without picture change",
                "native_wfx_energy_abs_difference_hartree": 0.0,
                "native_to_wfx_pair_occupations": {"max_scaled_difference": 0.0},
                "native_to_wfx_pair_eigenvalues": {"max_scaled_difference": 0.0},
                "native_to_wfx_large_primitive_1rdm": {"relative_frobenius_difference": 1.0e-16},
                "native_to_wfx_small_primitive_1rdm": {"relative_frobenius_difference": 1.0e-16},
                "kramers_phase_rdm_invariance_large": {"relative_frobenius_difference": 1.0e-16},
                "kramers_phase_rdm_invariance_small": {"relative_frobenius_difference": 1.0e-16},
                "native_to_wfx_total_density_probes": {"max_scaled_difference": 1.0e-8},
                "density_probe_count": 8,
            },
        }), encoding="utf-8")

    def pack(self) -> dict:
        return packer.make_result(self.replay, scf_reference_receipt=self.receipt)

    def test_scf_aoc_identity_has_no_native_root_and_round_trips_in_hdf5(self) -> None:
        try:
            import h5py  # noqa: F401
        except ImportError:
            self.skipTest("optional h5py dependency is not installed")
        document = self.pack()
        identity = document["metadata"]["state_identity"]
        self.assertEqual(identity["schema"], "qtaim.state_identity.v2")
        self.assertEqual(identity["reference_kind"], "SCF_AOC_REFERENCE")
        self.assertNotIn("native_state", identity)
        self.assertNotIn("root", identity)
        self.assertNotIn("symmetry", identity)
        self.assertNotIn("state_1rdm", document["metadata"])
        self.assertEqual(identity["wfx"]["container_density_kind"], "CI_UNRELAXED")
        self.assertEqual(identity["source"]["checkpoint_sha256"], digest(self.checkpoint))
        rio.validate_document(document)

        with tempfile.TemporaryDirectory(prefix="qtaim-scf-hdf5-") as tmp:
            manifest = Path(tmp) / "scf.json"
            packed = rio.pack_hdf5(document, manifest, "scf.h5")
            rio.validate_hdf5(packed, manifest)

    def test_default_generic_archive_does_not_gain_state_identity(self) -> None:
        document = packer.make_result(self.replay)
        self.assertNotIn("state_identity", document["metadata"])
        rio.validate_document(document)

    def test_wfx_or_checkpoint_capture_mismatch_fails_closed(self) -> None:
        receipt = json.loads(self.receipt.read_text(encoding="utf-8"))
        receipt["sources"]["checkpoint"]["sha256"] = "0" * 64
        self.receipt.write_text(json.dumps(receipt), encoding="utf-8")
        with self.assertRaisesRegex(ValueError, "checkpoint source file SHA-256"):
            self.pack()

    def test_scf_aoc_cannot_be_relabelled_as_integer_scf(self) -> None:
        document = self.pack()
        document["metadata"]["state_identity"]["reference_kind"] = "SCF_REFERENCE"
        with self.assertRaisesRegex(rio.ResultFormatError, "integer SCF identity"):
            rio.validate_document(document)

    def test_native_electron_count_must_match_archived_quantity(self) -> None:
        document = self.pack()
        document["quantities"]["electron_count"]["value"] = 4.0
        with self.assertRaisesRegex(rio.ResultFormatError, "electron count"):
            rio.validate_document(document)

    def test_selected_root_metadata_cannot_be_mixed_with_scf_reference(self) -> None:
        replay = json.loads(self.replay.read_text(encoding="utf-8"))
        replay["state_1rdm"] = {"wfx_state": 1, "root": 1, "kind": "CI_UNRELAXED"}
        self.replay.write_text(json.dumps(replay), encoding="utf-8")
        with self.assertRaisesRegex(ValueError, "selected correlated-state"):
            self.pack()

    def test_capture_must_bind_both_native_artifacts(self) -> None:
        self.write_receipt("SCF_AOC_REFERENCE")
        capture = json.loads(self.capture.read_text(encoding="utf-8"))
        capture["wfx"] = [{"sha256": "f" * 64}]
        self.capture.write_text(json.dumps(capture), encoding="utf-8")
        receipt = json.loads(self.receipt.read_text(encoding="utf-8"))
        receipt["sources"]["capture_result"]["sha256"] = digest(self.capture)
        self.receipt.write_text(json.dumps(receipt), encoding="utf-8")
        with self.assertRaisesRegex(ValueError, "capture result artifacts differ"):
            self.pack()

    def test_v2_receipt_transports_verifier_schema_name_and_digest(self) -> None:
        receipt = json.loads(self.receipt.read_text(encoding="utf-8"))
        receipt["schema"] = "dirac.scf-native-wfx-verification.v2"
        receipt["verifier"] = {
            "schema": "qtaim.dirac-scf-native-wfx-verifier.v1",
            "basename": "verify_dirac_scf_reference.py",
            "sha256": "f" * 64,
        }
        self.receipt.write_text(json.dumps(receipt), encoding="utf-8")

        document = self.pack()
        source = document["metadata"]["state_identity"]["source"]
        self.assertEqual(source["verification_receipt_schema"],
                         "dirac.scf-native-wfx-verification.v2")
        self.assertEqual(source["verifier_schema"], "qtaim.dirac-scf-native-wfx-verifier.v1")
        self.assertEqual(source["verifier_basename"], "verify_dirac_scf_reference.py")
        self.assertEqual(source["verifier_sha256"], "f" * 64)
        rio.validate_document(document)

    def test_v2_receipt_requires_verifier_identity(self) -> None:
        receipt = json.loads(self.receipt.read_text(encoding="utf-8"))
        receipt["schema"] = "dirac.scf-native-wfx-verification.v2"
        self.receipt.write_text(json.dumps(receipt), encoding="utf-8")
        with self.assertRaisesRegex(ValueError, "invalid verifier identity"):
            self.pack()

    def test_legacy_receipt_can_carry_optional_verifier_identity(self) -> None:
        receipt = json.loads(self.receipt.read_text(encoding="utf-8"))
        receipt["verifier"] = {
            "schema": "qtaim.dirac-scf-native-wfx-verifier.v1",
            "basename": "verify_dirac_scf_reference.py",
            "sha256": "e" * 64,
        }
        self.receipt.write_text(json.dumps(receipt), encoding="utf-8")
        document = self.pack()
        source = document["metadata"]["state_identity"]["source"]
        self.assertEqual(source["verification_receipt_schema"],
                         "dirac.scf-native-wfx-verification.v1")
        self.assertEqual(source["verifier_sha256"], "e" * 64)
        rio.validate_document(document)

    def test_wfx_reserved_state_markers_are_case_insensitive(self) -> None:
        with self.wfx.open("a", encoding="utf-8") as stream:
            stream.write("\n<cOsCi TrDm DeNsItY PrOvEnAnCe>synthetic</cOsCi TrDm DeNsItY PrOvEnAnCe>\n")
        with self.assertRaisesRegex(ValueError, "ordinal-1 CI_UNRELAXED SCF container"):
            packer._scf_wfx_headers(self.wfx)

    def test_state_validator_rejects_partial_verifier_identity(self) -> None:
        receipt = json.loads(self.receipt.read_text(encoding="utf-8"))
        receipt["schema"] = "dirac.scf-native-wfx-verification.v2"
        receipt["verifier"] = {
            "schema": "qtaim.dirac-scf-native-wfx-verifier.v1",
            "basename": "verify_dirac_scf_reference.py",
            "sha256": "f" * 64,
        }
        self.receipt.write_text(json.dumps(receipt), encoding="utf-8")
        document = self.pack()
        del document["metadata"]["state_identity"]["source"]["verifier_sha256"]
        with self.assertRaisesRegex(rio.ResultFormatError, "verifier identity must be complete"):
            rio.validate_document(document)


if __name__ == "__main__":
    unittest.main()
