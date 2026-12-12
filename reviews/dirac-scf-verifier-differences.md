<!-- This is the account of the differences from the Python tool that rounds 3 and 4 of the review read, copied from the review package.
The tables that it cites (`results/` of the package) are `build/review-packages/scf-verifier-wl/results/`; the receipts are
`build/state-wl-2026-12-12/scf/`; Git ignores `build/`. The clause table is `dirac-scf-verifier-parity.md` in this directory. -->

# Differences between the Wolfram SCF verifier and the Python tool

The baseline is the run of `tools/verify_dirac_scf_reference.py` over the eight archived DIRAC SCF references (SCF.B, BrH, H,
H2O three times, O2 twice) and over nine captured analysis cases of the AIM replay (`SCF-CAPTURE`). The Wolfram verifier
(`VerifyDiracSCFReference.wls`, package `QTAIMDiracSCF.wl`) ran over the same files with the same arguments, using libqtaim
for the check, and compared each receipt with the Python receipt field by field. The tables are in `results/`:
`compare-scf.csv` (one row per case) and `differences-scf.csv` (every field that differs, with its class).

## 1. Verdicts

| set | cases | Wolfram verdict | Python | same |
|---|---|---|---|---|
| archived SCF references | 8 | PASS 8 | receipt 8 | 8 of 8, with 0 unexpected differences |
| captured cases, 4C-DC, Hartree-Fock-type | 5 | PASS 5 | receipt 5 | 5 of 5, with 0 unexpected differences |
| captured cases, 2C-X2C | 3 | UNSUPPORTED 3 | refused | the same message: "unsupported Hamiltonian/picture '2C-X2C'; requires native 4C-DC" |
| captured case d1a8a477 (`.DFT` and B3LYP) | 1 | UNSUPPORTED | receipt | differs by design, see section 4 |

The 13 receipts agree in the identity fields, the SHA-256 of the four native datasets, the capture binding and the verdict of
each check. The whole run took 19.6 seconds.

The Python tool has no verdict classes: it verifies, or it raises `VerificationError` with a message. The classes NOT-RUN,
UNSUPPORTED and FAIL of the Wolfram verifier are an addition to each refusal, so what is compared is the decision (verified or
refused) and the message. `dirac-scf-verifier-parity.md` lists every clause of the staged Python tool, in the order it runs, with the clause, the
class and the test of the Wolfram verifier, and says where they differ. `results/` holds the receipts of SCF.B and SCF.BrH from
both tools, so that the schema and the fields can be read directly.

## 2. Numbers

A field that both receipts hold and that differs is classed as noise (a difference of the last bits of a sum), roundoff (the
same, with an absolute value above 1e-12 because the entries are large), not comparable (the quantity is defined differently,
section 3) or by design (the verifier names itself). 154 fields differ: 28 noise, 1 roundoff, 60 not comparable, 65 by design.

- Noise: the largest absolute difference is 9.1e-13, in the largest elementwise difference of the small-component primitive
  1-RDM of O2 (one unit of roundoff at its largest entry, 5e3); the largest relative Frobenius difference is 7.6e-17.
- Roundoff: SCF.BrH, large-component 1-RDM, largest elementwise difference 2.18e-11 here and 1.46e-11 in the Python receipt, a
  difference of 7.3e-12. The entries of that matrix reach 8.0e4, where one unit of roundoff is 1.46e-11, so the two values are
  1.5 and 1 units. The relative Frobenius difference of the same matrix is below 1e-16.

## 3. Fields that are not comparable, and fields that differ by design

The Python tool draws 64 random probe points for the density (with a seed) and random Kramers phases for the gauge check. The
Wolfram verifier uses fixed ones, so that no receipt depends on a random number generator: the first 64 points of a Kronecker
sequence in a box that extends 2.5 bohr beyond the atoms (plus the four offsets at each atom and three points about the
midpoint of the first two atoms, which the Python tool also uses), and phases pi (2 frac(k g) - 1) with g the golden-ratio
conjugate, applied as the same check of the WFX against itself. The six fields that depend on those choices (the largest
density difference and its scaled value; the largest and the relative Frobenius difference of the phase gauge, large and small)
are not comparable between the two receipts. In the Wolfram receipts the relative Frobenius difference of the phase gauge is
at most 2.2e-16 (in the Python receipts at most 4.4e-16), its largest elementwise difference reaches 9.5e-7 for the small
component of BrH, whose entries reach 4.9e9, and the scaled density difference is at most 1.6e-5 (Python: 1.8e-5). The bound for
a pass is 1e-12 for the relative Frobenius differences and 1 for the scaled density difference. A few of these values agree to
15 digits (the scaled density difference of one H2O case is 1.26341273955636e-5 here and 1.2634127395563611e-5 there): the
maximum over the probes falls at one of the points that the two tools share, the offsets at the atoms.

In the receipts of both tools the field `energy_dataset` has a leading slash (`/result/wavefunctions/scf/energy`) and the fields
`orbital_dataset`, `occupation_dataset`, `eigenvalue_dataset` and `c1_mo_map_dataset` have none
(`result/wavefunctions/scf/mobasis/...`); the Wolfram receipts reproduce the Python form, and no difference is recorded in them.

By design: the `verifier` record (the script and the package digests), `sources.basis_helper` (this package, not DIRAC's helper)
and `qtaim_wolfram` (the library identity).

## 4. The typed Kohn-Sham PBE logic and the case that differs

A staging patch of 2026-12-11, which was never applied to the Python tool, types the reference: Hartree-Fock-type SCF, average
of configuration or Kohn-Sham PBE. The Wolfram verifier follows it, with one change: each refusal has a verdict. An input with a
`.DFT` directive that names a functional other than PBE is UNSUPPORTED, as is a PBE input without the captured native output
and a native output that does not show exactly one Kohn-Sham PBE calculation with unit PBEx and PBEC weights and one total
energy. Case d1a8a477 has `.DFT` followed by B3LYP on the next line; the unpatched Python tool accepted it as a generic SCF
reference, and the typed logic refuses it ("unsupported DIRAC DFT functional 'B3LYP'; only PBE is supported"). Its capture
result also lacks the native-output provenance.

Limits: no archived case is a Kohn-Sham PBE reference, so the parser of the native output and the receipts of schema v3 are
exercised only by synthetic fixtures; no real DIRAC output has met them. The headers of `QTAIMDiracSCF.wl` and
`VerifyDiracSCFReference.wls` say so, and the typed Kohn-Sham PBE support is unvalidated until a real case is captured. The packer (`tools/pack_dirac_wfx_aim.py`) accepted
only schema v1 and v2 when this account was read by the review; the packer half of the staging patch has been applied since, and the
packer reads the typed receipts. Case 2ba2be52 was refused by the packer, for the Wolfram and for the Python receipt alike
("integer SCF reference has inconsistent native occupations"), because its deck says `.OPEN SHEL`, which DIRAC reads as `.OPEN SHELL`
(it compares seven characters of a keyword), and both tools typed it as an integer reference while its occupations are fractional.
Both tools and the packer now read the seven characters; the case is `SCF_AOC_REFERENCE`, and all 13 receipts pass the packer's check
(see the record, last section).

## 5a. Where the verifier was weaker than the Python tool, and what was done

The first clause table (`dirac-scf-verifier-parity.md`) listed places where the Wolfram verifier accepted a malformed file that the Python tool
refuses, and the review asked for them to be closed. They are closed in `QTAIMDiracSCF.wl` and each has a fixture in
`TestQTAIMDiracSCF.wls` (the new cases `wfxreader` and `ckreader`, and the cases `refusals`, `typing` and `receipt`): a geometry
whose length is not a multiple of 3 is refused (it was truncated); the WFX, the input, the molecule and the native output must be
valid UTF-8; an embedded input that is not a vector of text is refused (a two-dimensional text was flattened); the shapes of the
native occupation, energy and map arrays are compared, not their flattened lengths; the lines of the input and molecule are split
where Python's `str.splitlines` splits them; `n_fsym` is tested in Python's order. What remains different is listed in `dirac-scf-verifier-parity.md`:
the Wolfram classes, the fixed probes and phases, a stricter reader of tags and numbers (it refuses what Python accepts, never the
reverse), the refusal of NaN in a native coefficient (Python passes it, because comparisons with NaN are false), and, since round 3 of the
review, `trimRight` removes what Python's `str.rstrip()` removes (the characters whose `isspace()` is true: \x1c to \x1f, \x85,
\xa0, \u2000 to \u200a, \u2028, \u2029, \u3000 as well as the ASCII ones), tested by a supplied input whose lines end in \x1f,
\xa0 and \u3000 (a copy of the package with the old `trimRight` fails that test) and by a trailing `x`, which is a difference.
The rows of `dirac-scf-verifier-parity.md` that no test makes are the command-line messages, the basis-helper
loader (it has no Wolfram counterpart), the phase-gauge refusal (no input can reach it: a rotation of the pairs leaves the 1-RDM
unchanged) and the internal shape asserts (unreachable); the typed Kohn-Sham PBE rows run on synthetic fixtures only.

## 5. How the two stacks are compared

The verifier requires the native Wolfram check and libqtaim's `qtaim_state_check_scf` to give the same report. Integers (the
four verdicts `occupations_match`, `energies_match`, `rdm_match` and `density_match`, and the counts) must be equal; a real must agree to 1e-10 plus 1e-10 of its value, except for three fields. The
largest elementwise difference of each primitive 1-RDM is the roundoff of sums of 4 times the number of pairs products, and the
two stacks sum in different orders: the floor is 16 pair counts times the machine epsilon times the largest diagonal entry of the
1-RDM (which is positive semidefinite, so no entry is larger), at least 1e-10. For BrH the largest entries are 8e4 (large) and
4.9e9 (small), where one unit of roundoff is 1.5e-11 and 9.5e-7. The absolute density difference carries no scale in the report
and is not compared; its scaled form, which divides by the tolerance at each probe, agrees to 1e-3. These floors are the
author's, not published bounds of the Python tool; the bounds against which the verdicts are decided are the published ones.
A floor cannot hide a disagreement about a verdict, because the verdicts are the integers that must be equal: if the two stacks
decided a tolerance differently, an integer would differ and the agreement clause would fail. The reals are the numbers behind
the verdicts, and the floors only say how far two sums taken in a different order may differ. The test case `verify` checks the
rules on synthetic reports (a verdict that differs, a real beyond its floor, a missing key).
