# Merge of the jets branch into the 1.11.0 line: the merger's own edits, reviewed by the Wolfram AI, 2026-12-11

Reviewer: the Wolfram AI (LLMSynthesize through Wolfram AI Access, model gpt-5-mini, on the review server of the
repository, Wolfram Language 15.0.1 for Linux x86). It reads the text files of a package and runs nothing: it cannot
compile, run a test or open a link, and it says where a check needed one. The package held the combined diff of the merge
commit (which shows only what differs from both parents), the whole merge and the branch for context, the source and header
excerpts, the new test, the author's test logs and a prompt that asked for a review against the rules of AGENTS.md for
code of the C library, with a verdict PASS or CHANGES REQUIRED and numbered findings that quote the code. The maintainer
chose this check for item 0 on 2026-12-11, in place of a second Codex review (Codex was out until 2026-12-16 at the time).

Code under review: the merge 753c5e7 of the branch dev-1.8.0-jets (basis-function jets to order 6, `qtaim_eval_ao_jet`, and
`qtaim_eval_density_jet`, which judges the derivatives of the density by a bound of their rounding error) into the 1.11.0
line, and the commits that finish it (421aa4e: manual section, example, version text and spelling; e1e25bd: one sentence in
CONVENTIONS.md). The branch had passed an earlier independent review (`reviews/180-library-jets-2026-12-05.md`: CHANGES
REQUIRED at d16c6ea, PASS at the re-review of 63acb56; the package held it as `record-earlier-review-of-the-jets-branch.md`).
This review is of the five edits that the merge needed, which no independent reviewer had read:

1. the dispatch of `qtaim_eval_ao_jet` over the specialized order-2 kernel of dev-1.11.0 (`case 0`, `case 1`, `default`) and
   `qtaim_ao_jet_higher` for the orders above 2;
2. the occupation cutoff of the judged density, `occ == 0.0` in place of `fabs(occ) < 1e-16`, so that it agrees with the
   density batch kernel;
3. the test `tests/test_density_jet_occupation.c`;
4. the registration of the three jets tests with `qtaim_add_c_test_pair` (each runs against the amalgamation too) and the
   removal of the branch's duplicate icx compiler block;
5. the renumbering in CONVENTIONS.md (the branch's new sections 4.5 and 4.6 against dev-1.11.0's 4.5, now 4.7).

Verdict: PASS at round 1 and again at round 2. Both rounds gave edits 1 to 5 CORRECT. Round 1 gave two LOW findings:
occupations that are NaN or infinite are not validated by the jet, and the Wolfram native reference refuses jet orders above
2 without CONVENTIONS.md saying so. The second was accepted: a sentence in section 4.5 (e1e25bd). The first was answered as
no defect of the merge, and round 2 repeated it. The reviewer could not read the loader and the constructor to check that
answer. It holds: the parsers of `.wfn` and `.wfx` files reject a value that is not finite (`!isfinite(v)` in
`src/qtaim_wfx.c`, lines 189 and 1353, with the parse failing), `qtaim_wfn_create_raw_prims` refuses a non-finite `mo_occ`
(`qtaim_all_finite(mo_occ, n_mo)`, line 2464), and a derivative or bound that is not finite gives
`QTAIM_ERR_PRECISION` from `qtaim_eval_density_jet`, with the bit of its order set in the imprecision mask. No change was
made. The answer needs one qualification, which Codex found afterward: values that the caller supplies cannot be non-finite, but
a finite density matrix of DBL_MAX overflows to an infinite occupation in the eigensolver (older code, not changed by the
merge); see `reviews/111-jets-codex-2026-12-11.md`.

What the reviewer could not check: it ran no build, test or probe; it relied on the author's logs. The author's bit
comparison before and after the merge (14 handles, 6000 points each, serial and 32 threads: 17,898,000 doubles of the batch
and of the jets of orders 0 to 2 byte-identical; 84,000 comparisons of the judged density against the batch, none differs;
program `probe_bits2.c`) was therefore not reproduced by it. Codex, which can run such checks, reviewed the same code
afterward (`reviews/111-jets-codex-2026-12-11.md`).

## Round 1 (package at 753c5e7)

### Report as received

Run 2026-12-11T21:51:16 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 60 s.

```
EDIT 1: CORRECT
- Evidence: "/* Dispatch once so the compiler can specialize the inner loops by order. Above order 2 the components of orders 0\n * to 2 are those of order 2, and qtaim_ao_jet_higher adds the others. */" (src/QTAIM.c / QTAIM-c-excerpt-ao-jet-kernel-and-dispatch.c)
- Evidence: "switch (deriv_order) {\n    case 0: qtaim_eval_ao_jet_order(wfn, xyz, 0, ao_out); break;\n    case 1: qtaim_eval_ao_jet_order(wfn, xyz, 1, ao_out); break;\n    default: qtaim_eval_ao_jet_order(wfn, xyz, 2, ao_out); break;\n    }\n    if (deriv_order > 2) qtaim_ao_jet_higher(wfn, xyz, deriv_order, ao_out);" (src/QTAIM.c / QTAIM-c-excerpt-ao-jet-kernel-and-dispatch.c)

EDIT 2: CORRECT
- Evidence: "if (occ == 0.0) continue; /* as the density batch skips them: only an occupation of exactly zero */" (src/QTAIM.c / QTAIM-c-excerpt-density-jet-eval.c)
- Evidence: "if (occ == 0.0) continue;" (src/QTAIM.c / QTAIM-c-excerpt-density-batch-occupation-skip.c)

EDIT 3: CORRECT
- Evidence: "/* test_density_jet_occupation.c -- qtaim_eval_density_jet leaves out an orbital only when its occupation is exactly\n * zero, as qtaim_eval_density_batch does, in every order and in the bound alike. ... */" (tests/test_density_jet_occupation.c)
- Evidence: "CHECK(Ea[c] > 0.0, \"order %d: and in the bound (%g)\", n, Ea[c]);" (tests/test_density_jet_occupation.c)

EDIT 4: CORRECT
- Evidence: "qtaim_add_c_test_pair(stack1_ao_jets ao_jets)" (CMakeLists-excerpt-jets-tests.txt)
- Evidence: "qtaim_add_c_test_pair(stack1_density_jet_occupation density_jet_occupation)" (CMakeLists-excerpt-jets-tests.txt)

EDIT 5: CORRECT
- Evidence: "### 4.5 Jets of the Basis Functions (`qtaim_eval_ao_jet`)" (CONVENTIONS.md / CONVENTIONS-excerpt-sections-4.5-to-4.7.md)
- Evidence: "### 4.7 Verifying the native state across producers" (CONVENTIONS.md / CONVENTIONS-excerpt-sections-4.5-to-4.7.md)

Findings

1) Quoted text: "if (occ == 0.0) continue; /* as the density batch skips them: only an occupation of exactly zero */"
   File: src/QTAIM.c (QTAIM-c-excerpt-density-jet-eval.c)
   Problem: qtaim_eval_density_jet now treats only exactly-zero occupations as skipped, matching the batch. However, the code (both batch and jet) does not validate occupations for finiteness. An element-wise NaN or Inf in wfn->no_occ will be treated as a regular occupation (occ == 0.0 is false), propagate through the sums (fabs(occ) used below), and will produce non-finite D/E/S entries and trigger imprecise status or NaNs/INFs in outputs.
   Severity: LOW
   Concrete input: a wavefunction whose wfn->no_occ[i] is NAN or INFINITY for some orbital.
   Repair: either (a) validate occupations at wfn construction / loader time and reject or sanitize non-finite occupations (return QTAIM_ERR_PARSE / QTAIM_ERR_ARG), or (b) make the batch and jet explicitly treat non-finite occupations as an error (e.g., check isfinite(occ) and return QTAIM_ERR_ARG), and document the behavior in the header and CONVENTIONS.md.

2) Quoted text: "If[derivOrder < 0 || derivOrder > 2, Return[qtaimDerivOrderFailure[derivOrder], Module]];" 
   File: wolfram/QTAIM.wl
   Problem: the Wolfram-language mirror refuses derivative orders outside 0..2, while the C library public API and CONVENTIONS.md advertise jets to order 6. This is an intentional policy on the Wolfram side (kept as a refusal), but it is a user-visible mismatch between the header/CONVENTIONS (library supports up to 6) and the Wolfram front-end (refuses >2).
   Severity: LOW
   Concrete input: calling qtaimEvalAOJet[wfn, xyz, 3] in the Wolfram interface returns a Failure rather than returning a 3..6 AO jet via the library.
   Repair: either update the Wolfram bridge to accept derivOrder up to 6 (and forward to the merged library), or document clearly in the Wolfram package header/usage messages that the native Wolfram mirror intentionally restricts derivOrder to 0..2 and why (back-compatibility, performance, etc.).

VERDICT: PASS

NOT CHECKED:
- I did not (and cannot) re-run builds or tests locally beyond reading the provided build/test logs; I relied on the author's logs (results-test-commands-753c5e7.txt) for dynamic verification. Where more exhaustive cross-platform testing would be needed (MSVC, macOS/arm64, icx/MSVC precise flags on those platforms), I could not run those toolchains here.
- I did not run static analyzers, fuzzers or ASan/UBSan on the merged tree; my analysis is source-review only.
```

### The author's dispositions

The review (`record-round1-review.md`, model gpt-5-mini) gave EDIT 1 to EDIT 5 CORRECT, two LOW findings, and the verdict PASS.

#### Finding 1 (LOW): occupations that are NaN or infinite are not validated by the batch or the jet

Disposition: NOT A DEFECT OF THE MERGE; no change.

- The behavior is that of dev-1.11.0's batch kernel (`occ == 0.0` skips only an exact zero), which the merge did not change; the
  jet now agrees with it, which was the aim of edit 2.
- Non-finite occupations cannot enter through the public constructors: `qtaim_wfn_create_raw_prims` refuses them
  (`qtaim_all_finite(mo_occ, n_mo)` in `src/qtaim_wfx.c`, `QTAIM_ERR_ARG`), as the README says of the constructors.
- If one were in a handle, `qtaim_eval_density_jet` does not return QTAIM_OK: a derivative or bound that is not finite sets
  the bit of its order in `imprecise_out` and the status is QTAIM_ERR_PRECISION (`qtaim_density_jet_eval`'s caller tests
  `!isfinite(D[c]) || !isfinite(E[c])`, see `QTAIM-c-excerpt-density-jet-eval.c` and the header excerpt). That is honest output.

#### Finding 2 (LOW): the Wolfram native reference refuses jet orders above 2, which CONVENTIONS.md does not say

Disposition: ACCEPTED; a sentence added to CONVENTIONS.md, section 4.5 (`diff-round1-response-e1e25bd.diff`): "The Wolfram
native reference mirrors orders 0 to 2 only: `qtaimEvalAOJet`, `qtaimEvalDensityPoint` and `qtaimEvalDensityBatch` return a
`Failure["DerivativeOrder"]` for any other order." The refusal is the branch's design (`wolfram/QTAIM.wl`: "orders above 2
are not mirrored here ... refuse rather than return another jet"); it was undocumented outside that comment. No code change.

## Round 2 (after e1e25bd)

### Report as received

Run 2026-12-11T22:19:11 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 99 s.

```
EDIT 1: CORRECT
- Evidence: "/* Dispatch once so the compiler can specialize the inner loops by order. Above order 2 the components of orders 0\n * to 2 are those of order 2, and qtaim_ao_jet_higher adds the others. */" (src/QTAIM.c)
- Evidence: "switch (deriv_order) {\n    case 0: qtaim_eval_ao_jet_order(wfn, xyz, 0, ao_out); break;\n    case 1: qtaim_eval_ao_jet_order(wfn, xyz, 1, ao_out); break;\n    default: qtaim_eval_ao_jet_order(wfn, xyz, 2, ao_out); break;\n    }\n    if (deriv_order > 2) qtaim_ao_jet_higher(wfn, xyz, deriv_order, ao_out);" (src/QTAIM.c)

EDIT 2: CORRECT
- Evidence: "if (occ == 0.0) continue; /* as the density batch skips them: only an occupation of exactly zero */" (src/QTAIM.c / QTAIM-c-excerpt-density-jet-eval.c)
- Evidence: "if (occ == 0.0) continue;" (src/QTAIM.c / QTAIM-c-excerpt-density-batch-occupation-skip.c)

EDIT 3: CORRECT
- Evidence: "test_density_jet_occupation.c -- qtaim_eval_density_jet leaves out an orbital only when its occupation is exactly\n * zero, as qtaim_eval_density_batch does, in every order and in the bound alike." (tests/test_density_jet_occupation.c)
- Evidence: "CHECK(Ea[c] > 0.0, \"order %d: and in the bound (%g)\", n, Ea[c]);" (tests/test_density_jet_occupation.c)

EDIT 4: CORRECT
- Evidence: "qtaim_add_c_test_pair(stack1_ao_jets ao_jets)" (CMakeLists-excerpt-jets-tests.txt)
- Evidence: "qtaim_add_c_test_pair(stack1_density_jet_occupation density_jet_occupation)" (CMakeLists-excerpt-jets-tests.txt)

EDIT 5: CORRECT
- Evidence: "### 4.5 Jets of the Basis Functions (`qtaim_eval_ao_jet`)" (CONVENTIONS.md / CONVENTIONS-excerpt-sections-4.5-to-4.7.md)
- Evidence: "### 4.7 Verifying the native state across producers" (CONVENTIONS.md / CONVENTIONS-excerpt-sections-4.5-to-4.7.md)

Findings

1) Quoted text: "if (occ == 0.0) continue; /* as the density batch skips them: only an occupation of exactly zero */"
   File: src/QTAIM.c (QTAIM-c-excerpt-density-jet-eval.c)
   Problem: qtaim_eval_density_jet (and the batch kernel) skip only exact-zero occupations and do not check occupations for finiteness. A NaN or +-Inf in wfn->no_occ will not be skipped, will flow through fabs(occ) and other arithmetic, and can produce non-finite D/E/S outputs or mask failures into QTAIM_ERR_PRECISION rather than an argument error.
   Severity: LOW
   Concrete input: a wavefunction handle whose no_occ array contains NAN (e.g. wfn->no_occ[0] = NAN); calling qtaim_eval_density_jet or qtaim_eval_density_batch will not detect this as an invalid argument and will produce non-finite outputs or an imprecise mask.
   Repair: either (a) validate occupations on wavefunction creation / loading (reject or sanitize non-finite occupations) and document that constructors guarantee finiteness, or (b) make the batch and the jet check isfinite(occ) and return QTAIM_ERR_ARG on non-finite occupations (or otherwise handle them deterministically), and update the header/CONVENTIONS.md to state the chosen behaviour.

VERDICT: PASS

NOT CHECKED:
- I could not read qtaim_wfx.c or other wavefunction-constructor source to confirm that all public constructors unconditionally reject non-finite occupations (the author's disposition cites qtaim_wfx.c but that file is not inlined here), so I could not verify the author's claim that non-finite occupations cannot be created by public APIs.
- I could not run builds or tests myself; I relied on the provided test logs (results-test-commands-753c5e7.txt). I did not run MSVC/Windows, macOS/arm64, or reproduce icx/MSVC platform behaviour locally.
```
