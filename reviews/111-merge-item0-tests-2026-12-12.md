# Item 0 (merge-item0): the tests before the merge into dev-1.11.0, 2026-12-12

What was run, on what, and what was not run again. The library tip that the full runs tested is 65fb42f; the merges after it are named
with the files they change. Times are wall seconds on a machine at a load of 30 to 230 on 32 cores.

## The library at 65fb42f

- A clean build at the project's flags (`-Wall -Wextra -Wpedantic -Werror -Werror=vla`), GCC 16.2.1: 0 warnings; clang 23.1.5
  compiles the amalgamation at the same flags without a diagnostic.
- The full CTest suite on a fresh build, `ctest -j 4` on all processors, 116 tests (80 quick and 36 slow; 51 of them against the
  amalgamation): **116 of 116 pass**, 5179 s. It includes the thirteenth case of `tests/test_basin_exact.c`, the near-bifurcation model at
  ten times the lengths: **pass**, N = 0.0010041 against the reference 0.0010050, `converged = 1` (441 s; its amalgamated twin 390 s).
  At the merge of the port it had failed (N = 0.0025695, `converged = 0`); the floor of 3e-7 bohr on the lateral tolerance of the
  exponential steps (1486ca1) repairs it. See `reviews/111-ray-port-wolfram-ai-2026-12-11.md`.
- The same cases with 1, 3 and 32 threads (`no_maximum`, `unequal_pair_0.012`, `planar_pair_0.015625`, `planar_pitchfork_0.001`), every
  N and L printed as a hexadecimal float: identical output.
- AddressSanitizer and UndefinedBehaviorSanitizer, with leak checking: five cases of `test_basin_exact.c`, `test_cps_guards_c`,
  `test_cps_regions_scale_c`, `test_batch_alloc_c` and `test_cps_c`: no report.
- The manual check (`qtaim_manual_check`): passes (the overfull box at lines 312 to 330 and the font warnings are as before).
- Whole-molecule results with and without the floor: byte-identical for eight inputs
  (`reviews/111-ray-port-stiff-floor-check-2026-12-12.md`).
- The Wolfram tests, through `run_review_guarded.sh` (one seat each): `TestQTAIMNative.wls` passes (50 minutes);
  **`TestQTAIMCallingC.wls` passes** (108 minutes; "Stack 3 WL15 ForeignFunctionLoad <-> C17 parity verified across s..i (Keith 1..84),
  MD 1e, Crystals, G_{4,4,0}/Dyadics, Zero-ODE, & v1.5.0 L_chem Summit"), on a library built from this tip.

## The toy, after the merge of the toyweb follow-ups (65dc5aa, plain merge; `git log -1 -- dev/toylc` is ceb34c0)

- The toy's own tests (`dev/toylc`, standalone CMake project): 12 of 12 pass, including `toylc_guards` (16 checks).
- The tool test of the checking programs, `dev/toyweb/test_check_tools.sh`: 62 of 62 cases go the way they should.
  `check_article.c` finds libexpat as the default `-lexpat`: the header `/usr/include/expat.h` and the library
  `/usr/lib/libexpat.so` of the system; `EXPAT_CFLAGS` and `EXPAT_LIBS` name other places (`dev/toyweb/README.md`).
- `sha256sum -c` of the 24 lines of `site/assets/research-toy-lchem/PROVENANCE.txt`: 24 OK.
- `dev/toyweb/check.sh smoke` (headless Chrome 159): the module of a fresh build equals the committed one byte for byte (310958 bytes,
  sha256 f6686abe...), the article passes `check_article`, the page gives 11365 values in 46 cases with 0 outside their guard
  (largest relative difference 4.54e-16), the stack check and its overflow trap hold (largest use 285616 of 1048576 bytes), 213
  controls moved, 0 errors in the page; 207 s on two processors, 395 s in all.
- The toy post (`dev/toynb/ToyPost.wl`, with the maintainer's sentence once): `BuildToyPost.wls` evaluates 37 input cells,
  `VerifyToyPost.wls` replays them in a fresh kernel and reproduces the 32 saved outputs exactly, with no message.

## What ran before the fifth merge, and what ran after it

The full CTest, the Wolfram native and calling tests, the toy's tests, the smoke check, the toy post and the floor check above ran before
the fifth merge of dev-1.11.0 (b5530c1, below), on a library whose `src` and `include` are those of the tip that was merged. After it
only the tests named below ran, and these cheap checks of the toy and the manual: `git log -1 -- dev/toylc` is still ceb34c0; the
tool test passes (62 of 62); `sha256sum -c` of `PROVENANCE.txt` gives 24 OK; `check_article` accepts the article; `qtaim_manual_check`
passes (the overfull boxes of the PDF at the lines 312 to 330, 546 to 570 and 622 to 630 of its LaTeX source are typesetting remarks);
and the automatic merge of `wolfram/QTAIM.wl` and `wolfram/QTAIMC.wl` adds dev's lines (243 and 91) and removes none of the
jets lines.

## The fifth merge of dev-1.11.0 (b5530c1, 150 commits: the cartoon-seeded search, Lean, site pages, records)

Three conflicts, in `src/qtaim_internal.h` and `src/qtaim_cps.c`, resolved by keeping both sides: the prototypes; the refusal of a scratch
whose byte size wraps, now applied to dev's count `QTAIM_CPS_NCALL(src) + 1`; and dev's `ext->n_eval +=` after the region report. The guard
tests take a scratch of two doubles, because `qtaim_cps_jet` now counts its calls in the one after the source's. Not run again, by
decision of the coordinator: the full CTest and the Wolfram calling test, which run once on dev after the bindings branch lands. Run on
the merged tree: GCC and clang build with no diagnostic; the quick suite with GCC (156 tests, library and amalgamation): 156 of 156,
121 s; the tests named cartoon, cps, critical, regions or batch (82 with the twins): 82 of 82 with GCC and 82 of 82 with clang;
under the sanitizers, nine tests (eight cartoon tests and the critical-point test) and the three short tests above: no report.

## Reviews of the code of item 0

The Wolfram AI (gpt-5-mini for the early rounds, gpt-5.4 later) passed the regions, the jets merge, the batch evaluators and the port;
Codex passed the jets merge, found six defects in the region report (repaired) and one in the zero-flux solver (repaired), and could not
review the rest: its quota ends on 2026-12-18 at 22:23. The records are `reviews/111-*.md`.
