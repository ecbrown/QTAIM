# Review record: the Wolfram verifier of a native DIRAC SCF reference

- **Status:** Wolfram AI review (gpt-5.4 through Wolfram AI Access, four rounds, 2026-12-12): REJECT, REJECT, ACCEPT WITH CHANGES,
  ACCEPT; the last round found the earlier findings resolved and required no change. The record is not a site review: nothing here
  is a page whose `review.status` becomes `passed`. Codex did not read this work (its quota ends 2026-12-18 22:23). The author's
  own checks are not a review.
- **Files and SHA-256:**
  - `wolfram/QTAIMDiracSCF.wl`: `9edb53078000c22db514d466069f66ba3f795ec79b8d6fa7cdea515666e48e03`
  - `wolfram/verifiers/VerifyDiracSCFReference.wls`: `df63948157030b2d2fcc0152ba81dc15ff5d2d9ad89086e5b6088e631e9c6369`
  - `wolfram/verifiers/RunDiracSCFCampaign.wls`: `48ee753122694865e0d30585537ce64169bab58c16fdeeca46b190440e600851`
  - `wolfram/TestQTAIMDiracSCF.wls`: `a7f8c84944ce48eb7f385182dbaf286950bcd616e3df3c12b83e2930c20777a4`

  Each receipt of the run records the SHA-256 of `VerifyDiracSCFReference.wls`, `QTAIMDiracSCF.wl` and `QTAIMDirac.wl` (the
  digests above, and `89596a3b823accbb0393cbdff72b6dc4074151358d092682e1b39240a55fc2c8` for the last); the 13 receipts of the
  campaign and the one of the command-line run carry them. The package of round 4 held these files except `QTAIMDiracSCF.wl`
  (`13e4cf8dbe328f8a2032d468829631a89a5955371c1af211b3ef3bf45bdef194`), whose header sentence about the clause table was changed
  afterwards to name the committed file `dirac-scf-verifier-parity.md`; no code changed.
- **Author:** an AI agent (Claude), 2026-12-12, from `dev-1.11.0`; the verifier was written on branch
  `worktree-agent-af2b4f10cb8ad9f8a` and merged by fast-forward into `worktree-agent-a29f3f00b0c5b1d2c`.
- **Review package:** `build/review-packages/scf-verifier-wl/` (Git ignores it): the sources, the Python tool and its staged form
  with the typed Kohn-Sham PBE logic, the clause table `parity.md`, the result tables of the run, the receipts of both tools for
  two cases, and `differences.md`. The clause table and the account are committed in this directory as
  `dirac-scf-verifier-parity.md` and `dirac-scf-verifier-differences.md`. The four review outputs are `build/review-packages/scf-verifier-wl-review-1.md` to `-4.md`.
- **Data:** the eight archived DIRAC SCF references and nine captured analysis cases of `build/state-baseline-2026-12-11/`, in the
  manifest `build/state-wl-2026-12-12/manifest.json`; receipts and tables in `build/state-wl-2026-12-12/scf/`.

## What the verifier claims

`VerifyDiracSCFReference.wls` (package `wolfram/QTAIMDiracSCF.wl`) reads a DIRAC checkpoint and a WFX file for a Kramers-restricted
four-component SCF reference, unfolds the checkpoint's contracted, symmetry-folded basis onto the primitives of the WFX (a port of
DIRAC's basis helper: the HERMIT order, the Cartesian-to-spherical matrices, the unfolding of shells), runs `qtaim_state_check_scf`
of libqtaim through the bridge and its native Wolfram version, requires the two reports to agree, and writes a receipt in the schema
of `tools/verify_dirac_scf_reference.py` (v2; v3 for a typed Kohn-Sham PBE reference). It runs the clauses of that tool, with the
typed logic of the staging patch of 2026-12-11 (never applied to the tool), in that tool's order; `parity.md` lists each place where its behavior differs.
The verdict is NOT-RUN, UNSUPPORTED, FAIL or PASS. The Python tool has no classes (it verifies or raises a message), so the decision
and the message are what is compared with it. The probe points and the Kramers phases are fixed, not random.

The comparison tests the state through gauge-invariant quantities (pair occupations and energies, the primitive 1-RDMs of the large
and small components, the density at probe points). It is an implementation check, not an independent derivation of the SCF state.

## Author's checks (not independent)

### Tests

`TestQTAIMDiracSCF.wls` has eight cases, registered as `stack3_wolfram_dirac_scf_<case>`: `unfold` (the HERMIT order; the
Cartesian-to-spherical matrices for l = 2 and 3 against the real solid harmonics written out by hand and against their closed form;
the unfolding of contracted shells into primitives, Cartesian and spherical; the alignment of the geometry), `typing` (the `.DFT`
directive and the native Kohn-Sham output, from synthetic text), `receipt` (the JSON writer against the text of Python's
`json.dumps`: key order, escapes, doubles), `verify` (a small SCF reference written by the test, the receipt key for key, the
agreement rules of the two stacks on synthetic reports, an open-shell case), `refusals` (each clause with its class and message),
`wfxreader` and `ckreader` (the readers of the WFX and of the checkpoint and its input files, one fault in each fixture, UTF-8, the
separators of `str.splitlines`, the characters that `str.rstrip` removes, the capture result) and `kspbe` (the typed reference).
All eight pass in fresh kernels on the final files; the eleven registered DIRAC tests (three state cases and eight SCF cases) pass
through `ctest` and `wolfram/run_seat_guarded_wolfram.sh` in 49 seconds.

The command-line script was run as its own process: SCF.B verified, exit 0, its receipt byte for byte the campaign's; an X2C case
refused with exit 2 and no receipt; no arguments printed the usage line, exit 1. A copy of the package with the old `trimRight`
(ASCII white space only) fails the new fixture of `ckreader`, so that the test detects the gap that round 3 named.

### The campaign over the archived cases

| set | cases | Wolfram verdict | against the Python receipts |
|---|---|---|---|
| archived SCF references (B, BrH, H, H2O three times, O2 twice) | 8 | PASS 8 | 0 unexpected differences |
| captured cases, 4C-DC | 5 | PASS 5 | 0 unexpected differences |
| captured cases, 2C-X2C | 3 | UNSUPPORTED 3 | Python's message: "unsupported Hamiltonian/picture '2C-X2C'; requires native 4C-DC" |
| captured case d1a8a477 (`.DFT` and B3LYP) | 1 | UNSUPPORTED | differs by design: the typed logic refuses a functional that is not PBE ("only PBE is supported"); the unpatched Python tool accepted it as a generic SCF reference |

The 13 receipts agree with the Python receipts in the identity fields, the SHA-256 of the four native datasets, the capture binding
and the verdict of each check. The 154 fields that differ are 65 by design (the verifier record, the basis helper, the library), 60
not comparable (the probe points and the phases are fixed here and random there), 28 noise and 1 roundoff. The largest noise
difference is 9.1e-13 (the largest elementwise difference of the small-component 1-RDM of O2, one unit of roundoff at its largest
entry); the roundoff row is SCF.BrH, large-component 1-RDM, 2.18e-11 here and 1.46e-11 in the Python receipt, a difference of 7.3e-12
for entries up to 8.0e4, where one unit of roundoff is 1.46e-11 (relative Frobenius difference below 1e-16). The 17 cases took 19.6
seconds. The receipt-identity check of the packer (`tools/pack_dirac_wfx_aim.py`, after the packer half of the staging patch)
accepts all 13 PASS receipts. Before the change of the next section it refused case 2ba2be52, for the Wolfram and the Python receipt
alike ("integer SCF reference has inconsistent native occupations").

## After the review: decisions of the maintainer and two changes (2026-12-12)

- **Maintainer, 2026-12-12: accepted** the verdict change of case d1a8a477 (`.DFT` and B3LYP): UNSUPPORTED, where the unpatched Python
  tool accepted it as a generic SCF reference.
- **Maintainer, 2026-12-12: accepted** that the packer half of the Kohn-Sham PBE staging patch be applied to the Python packer
  (`tools/pack_dirac_wfx_aim.py`, `tools/qtaim_result_io.py`, `tools/test_pack_dirac_wfx_aim_scf_reference.py`). The packer reads
  the typed receipts of schema v3. The packer tests (18 for the SCF reference) and the 9 tests of the Python verifiers pass.
- **The cause of the refusal of 2ba2be52 was not in the packer.** Its deck says `.OPEN SHEL`. DIRAC compares the first seven characters
  of a keyword (`src/dirac/dirrdn.F`, the table entry `.OPEN S`), so that the directive is the open-shell directive, and the native
  occupations are fractional (2/3 of three pairs), but both verifiers and the packer looked for the exact text `.OPEN SHELL`: they
  typed the reference as an integer one, and the packer then refused the fractional occupations. The three places now test for
  `.OPEN S` (`tools/verify_dirac_scf_reference.py`, `wolfram/QTAIMDiracSCF.wl`, `tools/pack_dirac_wfx_aim.py`), with a fixture in
  `verify` (the Wolfram verifier) and in the packer tests. The case is now `SCF_AOC_REFERENCE` with the occupation mode
  `average_of_configuration`, in the Wolfram receipt and in the receipt of the changed Python tool, which replaces the baseline
  receipt of that case in the comparison (`build/state-wl-2026-12-12/python-2ba2be52.receipt.json`); the other twelve receipts are
  unchanged. This typing change came after round 4 of the review and was not reviewed.

## Review (Wolfram AI, gpt-5.4, through Wolfram AI Access, 2026-12-12)

| round | verdict | what it required | what changed |
|---|---|---|---|
| 1 | REJECT | a clause-by-clause parity table against the whole staged Python tool; a narrower parity claim on the refusal classes; an explanation of the dataset path fields of the receipt; the typed Kohn-Sham PBE support marked unvalidated; a justification of the agreement floors; receipts in the package | `parity.md` and the staged tool were added; the text says that the Python tool has no classes, so the decision and the message are compared; the leading slash of `energy_dataset` is the Python tool's own form (receipts of both tools in the package); the headers say that the typed logic has run on synthetic fixtures only; the verdicts are integers that must be equal, so that a floor on a real field cannot hide a disagreement about a verdict |
| 2 | REJECT | the admitted weaker clauses closed in code with tests (a geometry of bad length, no UTF-8 check, a flattened two-dimensional text); a header sentence that is true; tests of the malformed WFX blocks, the unreadable capture result and the NaN coefficient | six fixes (geometry, UTF-8, vector text, shapes, line separators, the order of one test), the header, and the new cases `wfxreader` and `ckreader`; a fixture where the 1-RDMs agree and the density at the probes does not; `parity.md` rewritten (58 rows) |
| 3 | ACCEPT WITH CHANGES | the last admitted gap closed and tested: Python's `rstrip` removes more than the ASCII white space | `trimRight` removes the characters whose `isspace()` is true; fixtures in `ckreader`; the old function fails them |
| 4 | ACCEPT | none | none |

Round 4 on the final files found the findings of rounds 2 and 3 resolved; the parity of the readers, the clauses and the receipt
fields with the staged tool consistent, with every difference disclosed (the classes, the fixed probes and phases, a stricter reader
of tags and numbers that refuses what Python accepts and never the reverse, the refusal of a NaN coefficient that Python passes);
the typing narrow (a hybrid or another functional is not typed as PBE, and a Hartree-Fock reference is not typed as Kohn-Sham); the
agreement floors justified; the results supporting `differences.md`; no value forced, smoothed or filled in. The reviewer could
not run the code and said that it could not fully verify the clause parity and the basis helper beyond the inlined material (it
found no new blocking defect there).

## Not checked

- The typed Kohn-Sham PBE logic has run on synthetic fixtures only: no archived case is a PBE reference, and no real DIRAC output has
  met the parser of the native output. It is unvalidated until a real case is captured, which needs a DIRAC run.
- A typed receipt written by the Wolfram verifier has not been read by the packer: its tests use receipts of the Python staged tool,
  and the receipt of the synthetic fixture of `kspbe` cannot be packed because its source files are gone.
- The rows of `parity.md` that no test makes: the command-line messages (run by hand), the basis-helper loader (no Wolfram
  counterpart), the phase-gauge refusal (no input can reach it: a rotation of the pairs leaves the 1-RDM unchanged) and the
  internal shape asserts (unreachable).
- The basis helper was checked by its tests against the real solid harmonics written out by hand, against their closed form and
  against the unfoldings of DIRAC's own helper (the one the Python tool loads) for the test shells; the review did not read that helper's source.
- Only 4C-DC, Kramers-restricted SCF references are supported, as in the Python tool: a 2C-X2C reference is refused.
