# Windows test of the 1.7.0 release candidate (record fixed to ee3c990)

Date: 2026-12-04. Subject: commit ee3c990 (`ee3c990ac5ec3a73f67b2f3561bfee822decc9b3`), branch `release-1.6.1`
(unpushed). Later commits of the branch: 1d7947f (C tests run here, both toolchains) and c26b096, its HEAD at the time
of writing (MSVC build and C tests, below). Wolfram was run on ee3c990 only. Earlier candidate: bf5aa9a. Nothing was
committed or pushed by this test.

Status of this record: final (19:56). Nothing is still running; what was not run is listed at the end.

## Verdict

| toolchain | build (Release, OpenMP, unmodified sources) | quick C tests | slow C tests (incl. density basins) | Wolfram |
|---|---|---|---|---|
| MSVC 19.50.35729 (supported compiler) | ee3c990 and 1d7947f build, no warning or error line under `/W4 /WX` | 9/9 at ee3c990 and 1d7947f | algorithm tests 2/2 at ee3c990; density basins 2/2 at 1d7947f (they fail at ee3c990 on a test bug) | ee3c990: 6 of 6 scripts exit 0 (five tests and the notebook build) |
| MinGW: MSYS2 ucrt64 gcc 15.2.0 (reported separately) | ee3c990 and 1d7947f build, no warning or error line under `-Werror` | 9/9 at ee3c990 and 1d7947f | 4/4 at 1d7947f: all 13 C tests passed on that commit | not run with this toolchain |

The README's conditional sentence on MSVC and MinGW is supported for the builds and the C tests. For ee3c990 itself the
two density-basins tests fail with the MSVC build, and `stack1_density_basins` with a Linux build, because of the test
bug fixed in ee93bfe (the MinGW slow tests were not run on ee3c990).

## MSVC at ee3c990, full export, own build (`qtaim-win\ee`)

- Build clean. `include/QTAIM.h` and the amalgamated header compile with `cl /W4 /WX` as C17 and as C++17.
  `qtaim.dll` exports 122 names and imports `VCOMP140.DLL`, `VCRUNTIME140.dll`, `KERNEL32.dll` and the UCRT.
- Slow label, `-j 3`, with one Wolfram kernel running beside it (2746 s):
  `stack1_c17_algorithms_and_crystals` passed (2746 s), `stack1_amalgamated_internal_mathlib` passed (2717 s),
  `stack1_density_basins` (1083 s) and `stack1_density_basins_amalgamated` (1474 s) FAILED:
  `FAIL: toy_nna_0.002.wfn central basin N=0.0259731 sum=1.5575804`. The release author identified a test bug (one
  model's electron count applied to both pitchfork models), fixed in ee93bfe; the cases after that line did not run. A
  Linux build of ee3c990 made here fails with the same line (N=0.0259732, the same sum).
- Wolfram (`ee3c990` scripts, MSVC DLL, one kernel): `TestQTAIMNative` exit 0 (811 s), `TestQTAIMInts` exit 0 (91 s),
  `example_h2_triplestack` exit 0 (236 s), `BuildEvaluatedNotebook` exit 0 (517 s), `VerifyEvaluatedNotebook` exit 0
  (579 s), `TestQTAIMCallingC` (C parity through `ForeignFunctionLoad`) exit 0 with its PASS line (6830 s); standard
  error empty. `QTAIM_SLOW_PARITY` was not set. The MSVC DLL loads into the kernel without an OpenMP runtime conflict.
- Numbers against a Linux build of ee3c990 (water, LiH 6-31G* and def2-TZVP; critical points and density basins,
  17 digits; Linux tier 1, Windows tier 3): all return codes, counts, types, Euler sums and flags equal; largest
  absolute difference 1.8e-15 (a critical-point coordinate), basin N 6e-17, G and L 1.1e-16, dipole components 2.2e-16.

## Machine

NUC, Windows 10.0.26300.9974, 8 logical CPUs (Intel mobile), mains powered, no battery; AC "sleep after" is 0.
Visual Studio 2026 Community, MSVC toolset 14.50.35717 (cl 19.50.35729), CMake 4.3.2, Ninja 1.12.1. MSYS2 ucrt64:
gcc 15.2.0 (Rev8), CMake 4.2.1, Ninja 1.13.2 (installed by the maintainer during the day). No clang-cl component was
found. Wolfram 15.0.1 Professional, licence limit 2 kernels; one kernel was run at a time. Both toolchains used linear
algebra tier 3 (built-in); OpenMP is `/openmp` (2.0, `VCOMP140.DLL`) under MSVC and `-fopenmp` (4.5) under gcc.
Everything is under `%USERPROFILE%\qtaim-win`; nothing was installed or reconfigured by this test.

## Quick tests at ee3c990: provenance

These runs were made by the release author in `qtaim-win\fix` (source `src5`, builds `build5` and `build5g`, logs
`logs\{configure5,build5,quick5,configure5g,build5g,quick5g}.log`, 17:08 to 17:20). Checked here from those logs and
caches, not repeated in this section:

- the 65 files of `src5` have the same SHA-256 as in `git archive ee3c990`; they are `CMakeLists.txt`, `README.md`,
  `CONVENTIONS.md` and every file of `include`, `src`, `tests`, `tools`, `examples`, `cmake` and `wolfram` (the export
  is a subset of the repository);
- `CMakeCache.txt`: Release, `QTAIM_ENABLE_OPENMP=ON`, `QTAIM_ENABLE_WOLFRAM=OFF`; compiler flags are the defaults
  (MSVC `/DWIN32 /D_WINDOWS`, gcc none), so no workaround was in use;
- both build logs end at step 57/57 with no line matching a warning or error; gcc's configure shows two CMake
  `FindBLAS` warnings;
- MSVC: 9 of 9 quick tests passed (217 s with `-j 3`), including `stack1_integrals`;
- MinGW: 9 of 9 quick tests passed (184 s with `-j 3`).

## MSVC at 1d7947f, full export, own build (`qtaim-win\rc`)

Among the build inputs (`CMakeLists.txt`, `src`, `include`, `tests`, `wolfram`, `tools`, `examples`, `cmake`), 1d7947f
differs from ee3c990 only in `tests/test_density_basins.c` and comment lines of `include/QTAIM.h` (preprocessed header
identical under gcc); the rest of the range is `README.md`, `site.json`, `site/` and `reviews/`. Unmodified sources, Release, OpenMP:

- build: exit 0, no warning or error line;
- quick label: 9/9 passed;
- `stack1_density_basins` (1652 s) and `stack1_density_basins_amalgamated` (1625 s): 2/2 passed, `-j 2`, with one
  Wolfram kernel beside them.

Together with the two slow algorithm tests that passed on ee3c990 (library code unchanged), every C test of the suite
has passed with MSVC; no single commit was run through all thirteen in one pass. c26b096 changes only the README and
comment lines of the header (checked: preprocessed header identical) and was not built here.

## MinGW at 1d7947f, full export, own build (`qtaim-win\rc\build-mingw`)

MSYS2 ucrt64 gcc 15.2.0 and CMake 4.2.1, Release, `-fopenmp`, unmodified sources:

- build: exit 0, no warning or error line;
- quick label, `-j 3`: 9/9 passed (68 s);
- slow label, `-j 3`, with one Wolfram kernel beside it: 4/4 passed (3574 s):
  `stack1_c17_algorithms_and_crystals` 2814 s, `stack1_amalgamated_internal_mathlib` 2734 s,
  `stack1_density_basins` 2162 s, `stack1_density_basins_amalgamated` 1411 s;
- the water and LiH numbers differ from the Linux ee3c990 build by at most 1.8e-15, as the MSVC ones do.

## Earlier candidate bf5aa9a

Unmodified, it did not build with either toolchain:

1. `src/qtaim_basin.c:396`: a local variable `far`, which `windows.h` defines as an empty macro (both compilers; more
   than 100 cascade errors under MSVC; the amalgamation the same).
2. `src/qtaim_h2p_lchem.c:299` (MSVC): C3015 for `#pragma omp parallel for` followed by `for (int i = 0; ...)`;
   `/openmp:llvm` and `/openmp:experimental` refuse a three-line reproducer too.
3. MSVC C4701 under `/WX`: `src/QTAIM.c:2527` and `tests/test_qtaim_c.c:840`.
4. gcc `-Werror=attributes`: hidden ELF visibility on a PE target (`QTAIM_INTERNAL`).

v1.6.0 does not build with this MSVC either (the same C3015; C4334 in `qtaim_ga44_plugin.c`; C4456 at
`tests/test_qtaim_c.c:686`; C4996 in `tests/ints_reference.h`). MinGW on v1.6.0 was not tried.

Diagnostic builds of bf5aa9a (forced include undefining `far`/`near`; MSVC also `/wd4701` and a one-loop edit in a
copy under `qtaim-win\diag-src`; gcc `-Wno-attributes`) then showed one further fault with both toolchains:
`stack1_integrals` failed with `FAIL: reference block J` (8 of 9 quick tests passed). `tests/test_ints.c` repositioned
an LF-only file opened in text mode with `ftell`/`fseek`; with a CRLF copy of the data every gate passed. On those
diagnostic builds, before they were stopped as obsolete: `stack1_density_basins` passed with MSVC (2137 s, under
load), and the Wolfram native, integrals, example and notebook-build scripts exited 0 with the MSVC DLL (1388, 114,
210 and 731 s). These are not evidence for ee3c990.

## Running things over SSH

A process started with `Start-Process` or `cmd /c start` was gone after the SSH session closed, so long runs were held
in an open session. No task or service was created. (The first heartbeat script was started with a process-scope
`-ExecutionPolicy Bypass`; no setting was changed.) A heartbeat therefore does not cover the whole day; no sign of the
machine sleeping was seen during the held sessions.

## CMake and Wolfram on Windows

A default configure does not find the kernel (`WOLFRAM_CLI-NOTFOUND`), so no Wolfram test is registered; the CMake
Wolfram tests and the notebook target call a bash script. The `.wls` files are run here directly with
`wolfram.exe -noprompt -script`.

## Not run

- Wolfram on 1d7947f or c26b096 (the `wolfram` and `src` files are those of ee3c990), and Wolfram with a MinGW DLL.
- Any test of c26b096: only `README.md` and comment lines of `include/QTAIM.h` differ from 1d7947f (preprocessed header
  identical under gcc).
- All thirteen C tests in a single pass with MSVC on one commit.
- The CMake and ctest route for the Wolfram tests, which Windows cannot run (bash script).
- The opt-in slow Wolfram parity (`QTAIM_SLOW_PARITY=1`), the libcint provider, clang-cl and icx.

## Left on the NUC

`%USERPROFILE%\qtaim-win` (about 915 MB, including the release author's `fix` directory). No process started by this
test was still running at 19:55. Outside that directory only what the tools write themselves (Wolfram kernel caches).
