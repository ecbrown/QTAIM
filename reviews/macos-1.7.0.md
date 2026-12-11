# macOS test of the 1.7.0 release candidate (3e67c78)

Date: 2026-12-04. Subject: commit 3e67c78, branch `release-1.6.1` (unpushed), exported with `git archive`. No source
file was changed, nothing was committed or pushed. The branch moved during the run (4b5dc3d, bf5aa9a); those commits
were not tested, and are mentioned only where they bear on a finding.

## Verdict

**3e67c78 does not pass on this Mac.**

- `stack3_wolfram_calling_c` fails in every configuration (B4: not macOS-specific, the Linux release suite shows the
  same line; 4b5dc3d widens that gate). Behind it, one further assertion fails on macOS (B5), which 4b5dc3d does not
  change.
- An AppleClang Release build of the whole tree fails (B1), and an OpenMP build with MacPorts libomp aborts the
  Wolfram kernel (B2). Both reproduce at v1.6.0.
- Every C test that could be built passed (12 of 13 with AppleClang plus libomp, 13 of 13 with clang 20), and the
  compared numbers agree with Linux to rounding.

## Machine

M1 Max (10 cores, 64 GB), macOS 27.2.1; AppleClang 21.0.0 (clang-2100.4.1.1); MacPorts CMake 3.31.12, Ninja,
libomp 21.1.7, OpenBLAS 0.3.34, clang 20.1.8; Wolfram 15.0.1 (Professional, 4 processes; the licence activates over
ssh, and no seat refusal occurred). Everything lives in `~/qtaim-mac` (source `src/`, logs beside the build
directories). The power source changed between AC and battery during the run (lowest charge seen 94 %); the builds
and suites ran under `caffeinate -i`.

## Builds (Release, Ninja, `PATH=/opt/local/bin:...`, BLAS tier 1 = MacPorts OpenBLAS)

| directory | compiler | OpenMP | result |
|---|---|---|---|
| `build` (primary) | AppleClang 21 | MacPorts libomp | `test_ints.c` crashes the compiler (B1); notebook step aborts (B2) |
| `build-noomp` | AppleClang 21 | off | `test_ints.c` crashes the compiler; notebook builds |
| `build-llvm20` | MacPorts clang 20 | MacPorts libomp | complete; Wolfram off |
| `build-womp` | AppleClang 21 | Wolfram's bundled libomp | library and notebook build (diagnostic) |
| `build-default` | AppleClang 21 | no hints given | configure only: OpenMP is not found, silently off |
| `build-nofma` | AppleClang 21 | off, `-ffp-contract=off` | library only (diagnostic for B5) |

OpenMP flags of the primary build:
`-DOpenMP_C_FLAGS="-Xclang -fopenmp -isystem /opt/local/include/libomp" -DOpenMP_C_LIB_NAMES=omp
-DOpenMP_omp_LIBRARY=/opt/local/lib/libomp/libomp.dylib`. A first attempt with `-I` instead of `-isystem` failed under
`-Wpedantic -Werror` on four C23 enumerator diagnostics inside MacPorts' `omp.h` (`build-attempt1.log`).

## ctest

`ctest -N` in `build`: 18 tests, the five Wolfram tests among them. They run (kernel output in the logs,
`stack2_wolfram_native` 255 s).

Primary build, `-L quick -j3` (15.7 s): 8 of 9 passed; `stack1_integrals` Not Run (no binary, B1).

Primary build, whole suite, `-j3 --resource-spec-file ctest_resources.json` (706 s): 13 passed, 4 failed, 1 Not Run.

| test | result |
|---|---|
| quick label except integrals (8) | passed |
| `stack1_c17_algorithms_and_crystals` | passed, 461 s |
| `stack1_amalgamated_internal_mathlib` | passed, 462 s |
| `stack1_density_basins` / `_amalgamated` | passed, 297 s / 233 s |
| `stack1_integrals` | **Not Run** (B1) |
| `stack2_wolfram_native` | passed, 255 s |
| `stack3_wolfram_calling_c`, `_example`, `_integrals` | **failed**, kernel abort (B2) |
| `stack3_evaluated_notebook_replay` | **failed**: the notebook was never written (B2) |

`build-llvm20`, whole C suite, `-j3`: **13 of 13 passed**, including `stack1_integrals` (4.0 s).
AppleClang, `test_ints.c` alone compiled with `-fno-vectorize` and linked to the primary library: all gates passed.

Wolfram tests without a second OpenMP runtime:

| test | `build-noomp` | `build-womp` |
|---|---|---|
| `stack2_wolfram_native` | passed, 260 s | not repeated |
| `stack3_evaluated_notebook_replay` | passed, 57 to 63 s | passed, 56 to 59 s |
| `stack3_wolfram_example` | passed | passed |
| `stack3_wolfram_integrals` | passed | passed |
| `stack3_wolfram_calling_c` | **failed**, 1432 s (B4) | **failed**, 1585 s (B4) |

Several ctest invocations ran side by side at times (so `LastTest.log` in those two directories is mixed; use the
`wolf*.log` files). The resource file caps kernels only within one invocation; at most about three kernels of this
test ran at once.

## Findings

### B4. `stack3_wolfram_calling_c` fails at 3e67c78 (all platforms)

```
FAIL: C17 H2+ 3D IQA closure via WL15 FFI: {-0.4914676015640296, -1.2150608186267675*^-8}
```

The reference in the test, -0.4919650417507121, is the analytic energy of that one-electron model (recomputed here:
-0.49196504175071213801...). The test's own call gives -0.49196513221907967 with the v1.6.0 library (error 9e-8) and
-0.4914676015640296 with 3e67c78 (error 5.0e-4); the gate was 3e-4. Both measured on the Mac without OpenMP; changing
the three mesh arguments (10,16,20 / 20,32,40 / 32,64,60) changes neither value. `include/QTAIM.h` states
tol_E = 3e-3 for these entry points. The Linux release suite (`r161/full2`, read only) failed on the same line after
37 min. 4b5dc3d widens the gate to 6e-4 with a comment that the deviation lies inside the reported angular estimate
(6.2e-4); that estimate was not rechecked here. The change of value against 1.6.0 is nevertheless a loss of delivered
accuracy for this call. The commit that introduced it was not bisected.

### B5. The heteronuclear Zero-ODE IAS assertion fails on macOS

Because the script exits at the first failure, the rest of it was run separately (preamble, the H2+ case and
everything after the B4 assertion, verbatim; `~/qtaim-mac/eiqa/tail_all.wls`, with `assertTrue` made non-fatal), on
`build-womp` and `build-noomp`. Exactly one assertion fails:

```
iasPolWL: mirrorExact 0, nIters 5, QNet 0.7184470124661746
iasPolC : mirrorExact 0, nIters 8, QNet 0.7184470124661753
FAIL: WL15 <-> C17 heteronuclear curved Zero-ODE IAS parity diff=6.661338147750939e-16
```

The gate requires equal iteration counts. The same case through the C ABI (`~/qtaim-mac/ias.c`): Linux gcc 5
iterations; Mac AppleClang (with and without OpenMP) and clang 20: 8; Mac AppleClang with `-ffp-contract=off`: 5.
So fused multiply-add changes where the Levenberg-Marquardt loop of `src/qtaim_zero_ode.c` stops (its test
`fabs(cost - cost_try) < 1e-13 * (1 + cost)` is at rounding level); the results agree (QNet to a few 1e-15, flux
2.1e-10 absolute, 5.4e-10 relative). With v1.6.0 on the Mac the native count is 5 and the library's 8 (measured),
and the v1.6.0 test has the same equality, so this is old. On Linux only the C side was measured; its release suite
stopped at B4, before this assertion. It is still present at bf5aa9a (assertion unchanged, `qtaim_zero_ode.c` unchanged). Remedies (not applied):
drop the equality of `nIters` from the gate, or build with `-ffp-contract=off`.

### B1. AppleClang 21 segfaults on `tests/test_ints.c` at -O2 and -O3

`cc: error: unable to execute command: Segmentation fault: 11`. The crash is in LLVM's loop vectorizer
(`llvm::VPTransformState::get` from `VPIRPhi::execute`, `LoopVectorizePass` on `main`). On the single file: -O0 and
-O1 pass, -O2 and -O3 crash, with or without OpenMP; -O3 `-fno-vectorize` passes; clang 20 -O3 passes. v1.6.0's file
crashes it too. A compiler bug, but the test is part of `all`, so `cmake --build` of a Release AppleClang tree fails.
Possible remedies (not applied): `-fno-vectorize` for that file under AppleClang, a loop pragma, or splitting `main`.

### B2. OpenMP builds with another libomp abort the Wolfram kernel

`OMP: Error #15: Initializing libomp.dylib, but found libomp.dylib already initialized.` then `Abort trap: 6`.
Wolfram ships its own `libomp.dylib` (`Wolfram.app/Contents/SystemFiles/Libraries/MacOSX-ARM64/`); a `libqtaim`
linked to another copy puts two runtimes in one process. This also breaks the `all` target (the evaluated notebook).
v1.6.0 built the same way fails `stack3_wolfram_example` with the same message. What worked: OpenMP off, or linking to
Wolfram's copy. `KMP_DUPLICATE_LIB_OK` was not tried; the runtime calls it unsafe. A default AppleClang configure
finds no OpenMP and so avoids B2, not B1.

### B3. The Wolfram seat guard does nothing on macOS (suspicion confirmed)

`wolfram/run_seat_guarded_wolfram.sh` uses `pgrep -xc`. BSD pgrep exits 2 with its usage text, then
`line 11: [: : integer expected`. The `while` condition is false, so the kernel starts at once: the script never waits,
and every Wolfram invocation prints these lines. It fails no test. `n=$(pgrep -x WolframKernel | wc -l)` gave the
right count (2) and works in `[ "$n" -ge 4 ]` (checked with `/bin/bash` 3.2; the guard itself ran under MacPorts
bash 5.3.20, first on the `PATH`).

### Warnings and headers

No compiler warnings in any suite build (`-Werror` on). Linker warnings only: `ignoring duplicate libraries: '-lm'`
and `'-ldl', '-lm'`, and with clang 20 `building for macOS-18.0, but linking with dylib ... built for newer version
27.0` (that toolchain's deployment target). `include/QTAIM.h` passes `-Wall -Wextra -Wpedantic -Werror` as C17 and
C++17 with AppleClang and clang 20 (and gcc/g++ on Linux); the amalgamated header does with AppleClang.

## Numbers against Linux

A small program over the public API (`~/qtaim-mac/cmp.c`): critical-point search and
`qtaim_integrate_density_basins` (24 x 48, tol 5e-5) for `h2o_rhf_631gs`, `lih_rhf_631gs`, `lih_rhf_def2tzvp`.

- The three Mac builds (primary, noomp, llvm20) give byte-identical output.
- Against the same commit on Linux (gcc 16.2.1, OpenMP, Wolfram off): return codes, counts, types, Euler sums and
  status flags are equal. Largest absolute differences: critical-point coordinates 1.8e-15 bohr, rho 1.1e-16, Hessian
  eigenvalues 1.8e-15, basin N 1.1e-16, basin G and L 1.4e-14, sum of N and closure residual 0.

## Left on the Mac

`~/qtaim-mac` (347 MB). No process of these tests is still running. Outside that directory, written by
macOS or the tools: crash reports `~/Library/Logs/DiagnosticReports/{clang,WolframKernel}-2026-12-04-1[56]*.ips`, two
compiler-crash reproducer pairs `/var/folders/f4/ly5s3x6d71nbtyjv8cmp4g_m0000gn/T/test_ints-{9e2693,ce3b7c}.{c,sh}`
from the first two builds (later runs set `TMPDIR` inside `~/qtaim-mac`), and the Wolfram kernel's caches. Nothing was installed or reconfigured.
