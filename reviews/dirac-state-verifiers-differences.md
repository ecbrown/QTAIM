<!-- This is the account of the differences from the Python verifiers that rounds 3 and 4 of the review read, copied from the review
package. The tables that it cites (`results/` of the package) are `build/review-packages/state-verifiers-wl/results/` and the receipts
are `build/state-wl-2026-12-12/out/`; Git ignores `build/`. -->

# Differences between the Wolfram verifiers and the Python verifiers

The baseline is the run of the Python verifiers (`dirac_cosci_state.py`, `dirac_mp2_state.py`, `dirac_ccsdg_lambda_state.py`) over the archived DIRAC 1.11 cases: 79 COSCI jobs (73 states; six F states have two checkpoints), 10 MP2 cases and 13 CCSDG cases. The Wolfram verifiers ran over the same files and the same checkpoint-to-WFX pairs. Each receipt has two verdicts. The strict verdict applies the rule of the Python verifiers; the default verdict is the rule stated at the head of `QTAIMDirac.wl`. The tables are in `results/`.

## 1. Verdicts under the strict rule

| route | jobs | strict verdict equals the baseline verdict | strict verdicts | baseline verdicts |
|---|---|---|---|---|
| COSCI | 79 | 79 of 79 | PASS 79 | PASS 79 |
| MP2 | 10 | 10 of 10 | PASS 4, FAIL 1, UNSUPPORTED 2, NOT-RUN 3 | PASS 4, FAIL 1, UNSUPPORTED 2, NOT-RUN 3 |
| CCSDG | 13 | 13 of 13 | UNSUPPORTED 12, PASS 1 | UNSUPPORTED 12, PASS 1 |

Two MP2 cases are bound to their checkpoint only by the directory they share (the baseline marks them "inferred"): MP2.FH.rx.7e6ffaaa, MP2.F2.rx.b62fec24. One of them passes, one is unsupported. Three MP2 cases are NOT-RUN because the native checkpoint of the export was not kept.

## 2. The matrix difference

- COSCI: the largest elementwise difference of the WFX matrix from the native matrix was compared with the baseline value in 79 cases; the two values are identical in 79 of them.
- MP2: the largest elementwise difference of the WFX matrix from the native matrix was compared with the baseline value in 5 cases; the two values are identical in 4 of them; the other differs by 1.31e-25 (MP2.FH.rx.85e3bb6b), because the baseline value of such a case is the number that its error message prints, with six digits.
- CCSDG: the largest elementwise difference of the WFX matrix from the native matrix was compared with the baseline value in 1 cases; the two values are identical in 1 of them.

## 3. Controls

- COSCI crossed states: 901 controls (every other state of the checkpoint, as a deliberately wrong source); 895 rejected, the baseline 895; the rejection status differs in 0. The 6 that are accepted (the matrix is within the tolerance of the claimed state) are those of three H3 states whose native energies agree to 2e-13 hartree (the baseline's reading of the checkpoint) and whose matrices agree to 2e-14: a degenerate manifold, so the matrix does not tell its roots apart. COSCI.H3.s2r1.0225acc3 against 1:2 (2.220446049250313e-14); COSCI.H3.s2r1.0225acc3 against 2:2 (0.); COSCI.H3.s1r2.5324ae8c against 2:1 (2.220446049250313e-14); COSCI.H3.s1r2.5324ae8c against 2:2 (2.220446049250313e-14); COSCI.H3.s2r2.77cfb515 against 1:2 (2.220446049250313e-14); COSCI.H3.s2r2.77cfb515 against 2:1 (0.).
- A WFX against the checkpoint of another state (wrong-checkpoint controls). The columns are the route, the baseline classification, the classification under the strict rule, and the classification under the default rule:

Under the strict rule the classification of all 198 controls equals the baseline. Under the default rule 27 CCSDG controls change class: the Python verifier refused them before it compared anything (the WFX is of the newer export, or the checkpoint predates the export flags, and its layout checks refused it), the default rule reads those forms, so the control reaches the matrix comparison and is rejected there, with the verdict FAIL and the clause `matrix_within_tolerance` failing. No wrong-checkpoint control is accepted under either rule. (The six crossed-state controls of COSCI that are accepted are listed above.)

| route | baseline | strict | default | count |
|---|---|---|---|---|
| CCSDG | rejected-numerical | rejected-numerical | rejected-numerical | 1 |
| CCSDG | rejected-unrelated-grounds | rejected-unrelated-grounds | rejected-numerical | 27 |
| CCSDG | rejected-unrelated-grounds | rejected-unrelated-grounds | rejected-unrelated-grounds | 128 |
| MP2 | rejected-numerical | rejected-numerical | rejected-numerical | 13 |
| MP2 | rejected-unrelated-grounds | rejected-unrelated-grounds | rejected-unrelated-grounds | 29 |


## 4. Cases whose default verdict differs from the strict verdict

- MP2.FH.rx.85e3bb6b: FAIL to PASS-LIMITED; clauses: provenance_c1_map_equals_native:unrecorded.
- CCSDG.HHe.r1.0da7407d: UNSUPPORTED to PASS-LIMITED; clauses: wfx_model_is_4c_dhf:limit; wfx_basis_order:limit; native_export_flags:unrecorded.
- CCSDG.CO.r1.0e3b4ec1: UNSUPPORTED to PASS-LIMITED; clauses: wfx_model_is_4c_dhf:limit; native_export_flags:unrecorded.
- CCSDG.CO.r1.1ae27cdf: UNSUPPORTED to PASS-LIMITED; clauses: native_export_flags:unrecorded.
- CCSDG.F2.r1.1f4e1972: UNSUPPORTED to PASS-LIMITED; clauses: wfx_model_is_4c_dhf:limit; wfx_basis_order:limit; native_export_flags:unrecorded.
- CCSDG.F2.r1.26dd39b3: UNSUPPORTED to PASS-LIMITED; clauses: wfx_model_is_4c_dhf:limit; wfx_basis_order:limit; native_export_flags:unrecorded.
- CCSDG.ClF.r1.3350942d: UNSUPPORTED to PASS-LIMITED; clauses: native_density_basis_text:limit; native_export_flags:unrecorded.
- CCSDG.CO.r1.4cc1fb61: UNSUPPORTED to PASS-LIMITED; clauses: native_export_flags:unrecorded.
- CCSDG.H2O.r1.5659cb78: UNSUPPORTED to PASS-LIMITED; clauses: wfx_model_is_4c_dhf:limit; wfx_basis_order:limit; native_export_flags:unrecorded.
- CCSDG.F2.r1.5f1ca096: UNSUPPORTED to PASS-LIMITED; clauses: wfx_model_is_4c_dhf:limit; wfx_basis_order:limit; native_export_flags:unrecorded.
- CCSDG.H2O2.r1.87c8ea8e: UNSUPPORTED to PASS-LIMITED; clauses: native_export_flags:unrecorded.
- CCSDG.F2.r1.8c48052f: UNSUPPORTED to PASS-LIMITED; clauses: wfx_model_is_4c_dhf:limit; wfx_basis_order:limit; native_export_flags:unrecorded.
- CCSDG.F2.r1.cae9bea8: UNSUPPORTED to PASS-LIMITED; clauses: wfx_model_is_4c_dhf:limit; wfx_basis_order:limit; native_export_flags:unrecorded.

The baseline FAIL of MP2.FH.rx.85e3bb6b is a provenance failure, not a numerical one: its message prints a maximum absolute difference of 4.33681e-19, far below the tolerance of 1e-15. The Python verifier tests the matrix and the WFX provenance map in one condition and raises the same message when either fails; the baseline classified every such message as FAIL (see `python/baseline-classification.md`). Here the matrix clause passes and the map clause is `unrecorded`, because the older export lists no `c1_column_to_native_mo`.

### What PASS-LIMITED means, clause by clause

A limited clause is a statement about how a file was produced or labeled. The clauses that compare the matrices, their Hermiticity and trace, the convergence and the rejection of the SCF reference are never limited: `qtaimDiracVerdict` turns any other clause with the status limit or unrecorded into a failure, and a test checks that. In all 13 limited receipts the matrix clause passes (largest difference below 1e-17) and, for CCSDG, the SCF reference of the same trace is rejected.

| limited clause | status | cases | what the Python verifier did | what the Wolfram verifier does | what stays unverified | evidence in the receipt |
|---|---|---|---|---|---|---|
| `provenance_c1_map_equals_native` | unrecorded | 1 | MP2: raised the failure of the matrix comparison | compares the matrix under the native map `mo_index_C1` of the checkpoint | that the export itself used that map | the whole matrix agrees under the native map (4.3e-19); another column order would not unless the density were invariant under it |
| `native_export_flags` | unrecorded | 12 | CCSDG: refused a checkpoint without the `lambda_export_*` flags | records the flags as absent and still tests convergence, the rms residuals, the tolerances and the iteration count against the WFX provenance | that the export was requested and refined as the flags would record | the converged amplitude and Lambda equations, the provenance clauses, and the matrix agreement |
| `wfx_model_is_4c_dhf` | limit | 8 | CCSDG: refused a model tag other than 4C-DHF | reads the newer export (model tag CCSDG, a JSON provenance, also for two-component, spin-free and Levy-Leblond files) and the X2C-SCF tag of the older provenance | that the tag means what the older tag meant | the JSON provenance map equals the native `mo_index_C1`; the matrix agrees |
| `wfx_basis_order` | limit | 7 | CCSDG: refused a basis order other than the three lines of the older export | reads the single-line order of the newer export | that the order is the one the older export wrote | the matrix agrees in the spinor order that the WFX gives |
| `native_density_basis_text` | limit | 1 | CCSDG: refused a density_basis text that differs from the expected | accepts a text that differs only in white space (ClF) | nothing beyond the label | the matrix agrees |

The COSCI extension is not part of the parity with the Python module. The clause `wfx_provenance_names_requested_state` has `in_strict` false, because `dirac_cosci_state.py` does not read the provenance block, so the strict verdict ignores it: a WFX without the block is PASS-LIMITED by default and PASS under the strict rule, and a WFX whose block names another state (with a matrix that agrees) is FAIL by default and PASS under the strict rule. No archived COSCI case lacks the block or names another state, so the 79 default verdicts equal the 79 strict verdicts.

## 5. What stays refused

- MP2.H2O.rx.9815d1a0: the native density is complex (nz = 2); only the scalar layout is read.
- MP2.F2.rx.b62fec24: two irreps and no native `mo_index_C1`; the map is not guessed.
- MP2.F2.rx.5bdab75b, MP2.FH.rx.581b3f72, MP2.FH.rx.9d419ace: NOT-RUN, no native checkpoint was kept.

## 6. What the matrix comparison does not show

It tests that the matrix in the WFX is the native state's matrix in the WFX spinor order. It does not test that the spinors in the WFX (the primitives and coefficients) are the native spinors. The Python verifiers did not test that either. The SCF verifier tests the orbitals of an SCF reference.
