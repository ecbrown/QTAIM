# Final gate: 1d7947f (documentation after ee93bfe)

**Verdict on 1d7947f: CHANGES REQUIRED FOR RELEASE (F1 only, wording). Everything else passes.**

## Required

- **F1, "a listed point that is no maximum gives converged = 0" is false as a general statement.** Measured with the
  ee3c990 library (same code):

  | case, `qtaim_integrate_attractor_basin` | converged |
  |---|---|
  | single s density, one listed point 0.3 bohr off the maximum | 1 (N = 1.0000000) |
  | two s densities 4 bohr apart, both listed, the first point 0.3 bohr off its maximum | 1 for both basins |
  | vacuum point listed beside the two maxima | 0 |

  A ball is refused only where a sample ascent is given to *another* listed point. Ascents that end on an unlisted
  maximum within 0.5 bohr of the listed point are given to that point, and the ball passes. The populations in the two
  accepted cases are right; the statement about the flag is not. My E3 above ("the same holds for any listed centre
  that has no maximum") generalized from the ghost and proton cases and was too broad; the new wording follows it.
  Suggested replacements:
  - `include/QTAIM.h`, tolerance notes ("A listed point that is no maximum leaves every basin ..."): "A listed point
    that is no maximum is not reliably detected. Where ascents from its capture ball go to another listed point, every
    basin of the call gets converged = 0; a point that only misses its maximum (0.3 bohr in a test) is accepted with
    converged = 1. Listed beside the maxima, a point in the vacuum gets no electrons."
  - `include/QTAIM.h`, capture-ball paragraph: replace "which includes every listed centre at which the density has no
    maximum (...)" with "as happens at a counterpoise ghost atom or a proton inside the density of a heavy neighbour;
    the check does not establish that every listed point is a maximum".
  - `include/QTAIM.h`, whole-molecule paragraph: "or the capture ball of some nucleus or ghost centre cannot be
    verified (as at a counterpoise ghost atom without a density maximum; ...)".
  - `README.md`: "The same -6 now comes from a listed centre without a density maximum whose neighbourhood ascends to
    another centre, such as ...", and for `qtaim_integrate_attractor_basin` "a list with such a point does the same";
    drop "any listed centre at which the density has no maximum" and "a point that is no maximum".

## Checked and found right

- **No code change from ee93bfe:** nothing differs in `src`, `tests`, `wolfram`, `cmake`, `tools`, `examples`,
  `CMakeLists.txt` or `CONVENTIONS.md`; `include/QTAIM.h` is identical after comments are removed, and compiles as C17
  and C++17 with `-pedantic -Werror`. The other changed files are the merged site pages (not reviewed).
- **Small-basin wording (E2):** all numbers, entry points and qualifications in the header and README agree with the
  measurements above.
- **Ghost-centre -6 (E3):** the ghost and proton statements, "also where its population is not affected", and "one
  ball clears `converged` for the whole call" agree with the measurements and the code, apart from F1.
- **Coordinate bound:** listed among newly refused input; the Wolfram limitation is stated.
- **Windows sentence:** agrees with `reviews/windows-1.7.0.md` as fixed to ee3c990 (both toolchains built without
  warnings, 9 of 9 quick tests; slow C and Wolfram tests not recorded). The library code is unchanged since ee3c990.

---

# Review of release-1.6.1, commits ee3c990 and ee93bfe (capture balls, coordinate bound, writer, MinGW, gates)

**Verdict on ee3c990: CHANGES REQUIRED FOR RELEASE (E1, E2 and E3).**

**Verdict on ee93bfe (test source only, appeared during this review): CHANGES REQUIRED FOR RELEASE (E2 and E3, wording only).**

E1 (the commit's own test failed) is closed by ee93bfe. E2 is that the README lists the small-basin error as fixed in
words that measured counterexamples contradict; E3 that a new -6 is not announced. No change to library code is required. The capture-ball
fix works on both committed pitchfork models through all three entry points and leaves ordinary results unchanged.

Reviewed from `git archive` of ee3c990 against e00150a. Nothing committed or pushed.

## Required

- **E1 (closed in ee93bfe), `test_density_basins` fails at ee3c990, both targets** (run here: 871 s; the release suite `r161/full4`, read only, shows
  the same two failures). `test_pitchfork` expects `sum_N = 1.5556248` for both models; `toy_nna_0.002.wfn` has a
  different central coefficient and integrates to 1.5575830 (computed from the file; the library gives 1.5575804).
  Give each model its own sum. With that one change I ran the rest, skipping the parts that had already passed: the
  0.002 model through all three entries, the three tail-basin files and the three separated-helium files all PASS.
  Together with the first run, every part of the test has passed once. ee93bfe puts the same two sums (1.5556248,
  1.5575830) into the test, and a run of the committed ee93bfe (`r161/db5`, read only) passes both density-basin
  targets.
- **E2, "no longer swallowed and reported converged" is too strong** (README, "Fixed"; the header's "sliver").
  Counterexamples, all on rescaled or detuned versions of the committed three-Gaussian model:

  | model | entry | central N | reference | converged (estimate) |
  |---|---|---|---|---|
  | delta 2.5e-4, lengths x 3.5, axis 27.5 degrees from every fixed direction, outer maxima 7 bohr away; saddles 0.0364 bohr | atom_adaptive and attractor_basin | 0.010067 | 0.009175 | 1 (5.6e-6) |
  | the same, axis along z (control) | attractor_basin | 0.009188 | 0.009175 | 1 |
  | the rotated one | density_basins | 0.009188 | 0.009175 | 1 |
  | delta 3e-5, saddles 0.0036 bohr | attractor_basin | 0.003389 | 0.003178 | 1 (8.9e-6) |
  | delta 3e-6, saddles 0.0011 bohr | attractor_basin and density_basins | 0.002296 | 0.001005 | 1 (1.2e-5) |
  | delta 3e-6, lengths x 10, saddles 0.0114 bohr | attractor_basin | 0.002323 | 0.001005 | 1 (6.9e-6) |

  Reference: an independent integration written for this review (Python; the interatomic surface traced in the
  meridian plane from the saddle, the density integrated in z in closed form and in r by quadrature; two step sizes
  agree to all digits shown). It agrees with the library to 1.3e-5 or better at delta 2e-3 and 3e-4, and in the control.
  Populations do not depend on the length scale.
  - The first is the sampling defeated: a saddle at 0.91 of the radius, off every sample direction, with the other
    maxima beyond the 6 bohr reach. The ball passes unreduced and the basin is 10 percent (about 18 tolerances, about 160 times the reported estimate) too large.
    `qtaim_integrate_density_basins` is right because it knows the saddle.
  - The rows at delta 3e-5 and 3e-6 are not the capture ball: at delta 3e-6 the fitted radius is 0.000156 bohr
    (0.000114 with the saddle bound), well inside the saddle distance, and both give the same wrong number. Nor is it
    an absolute length: ten times larger, the error stays. The cause was not established (by reading, an ascent that
    runs out of steps is given to the nearest maximum without a flag).
  - The README does say "The check is sampled, not a proof", and the header admits a "sliver". Neither prepares a
    reader for these sizes, and the second kind is not a sampling matter at all. Whether the parent has it too is
    masked there by the larger capture-ball error.
  - Minimum fix: reword. For example: "much reduced, not removed: the sampled check can miss a saddle when only
    `qtaim_integrate_atom_adaptive` or `_attractor_basin` is used, and very near a bifurcation a
    basin can still be reported converged while too large (a three-Gaussian model: 7 percent with its saddles 0.0036
    bohr from the maximum, 2.3 times with 0.0011 bohr)." Put the latter under
    "Still open" and correct the header paragraph the same way.
- **E3, say that centres without a density maximum now give -6** (README behaviour changes and header). H2 with a counterpoise ghost:
  `qtaim_integrate_basins` returned 0 at e00150a and returns -6 at ee3c990; `atom_adaptive` reports converged 0 on
  *every* atom, also where N is unchanged to all printed digits (ghost without basis). The same holds for any listed
  centre that has no maximum (a proton inside a heavy neighbour's density: there the new N, 0 against 0.0009, is the
  better one). This is defensible, but neither the README's behaviour changes nor the header's list of reasons for -6
  names it. One failing ball anywhere clears `converged` for every basin of the call.

## Checked and found right

- **Close nuclei** (two unequal s Gaussians, lengths scaled to separations 0.12, 0.044, 0.012 bohr; reference 0.983589,
  scale-free, and both commits give it at separation 2): at 0.12 both commits report converged populations wrong by
  0.009 (`atom_adaptive` and `density_basins`); at 0.044 and 0.012 `density_basins` does the same and `atom_adaptive`
  reports converged 0. ee3c990 changes these numbers by at most 1e-4. The README's retained warning and the header's
  "not helped by it" therefore still hold. The 0.89 electron figure itself (a Slater-type toy model) was not rerun
  through the public entries.
- **Far coordinates:** H2 moved to 9e5 bohr gives the same critical-point count and ray population as at the origin;
  beyond 1e6 the constructor returns NULL.
- **Pitchfork models:** delta 3e-4: 0.0100615 (density and attractor basin; all three in `test_density_basins`),
  e00150a gave 0.033872. delta 2e-3: 0.025973 through all three. Before the pitchfork (delta -1e-4) the nuclear ball
  on the vanished maximum cannot be verified and `converged` is 0.
- **Unchanged elsewhere:** On five test molecules (He2, LiH, H2O, Li2, H2CO) rays with IQA, density basins and one
  adaptive atom basin print identically in hexadecimal at e00150a and ee3c990. On the test molecules every nuclear ball keeps 0.04 and
  no ball fails. The one change of radius is in `qtaim_integrate_density_basins` on H2O, whose H balls go from 0.04 to
  0.0294 under the saddle bound (so "balls that pass keep their radius" holds for the other two entries only); the
  results are nevertheless bit-identical.
- **Cost:** the fit itself takes at most 0.07 s on the 8-atom test molecules, and density-basin and atom-basin times
  on the five molecules agree to within 10 percent.
  It is repeated on every call, including each `qtaim_ray_basin_integrals`, and grows as atoms x (26 + 2 neighbours
  within 6 bohr). On the pitchfork model, where balls shrink, a call costs about 10 times more (10 s to 115 s CPU for
  density basins).
- **Coordinates:** the raw and GTO constructors and both loaders refuse |x| > 1e6 per component; the caveman, EDF and
  sector-plugin paths go through them or use accepted atom positions; the attractor list was already bounded. The
  header wording matches.
- **WFX3 writer:** the huge-occupation case is clean under ASan and UBSan; in-range occupations convert as before.
- **H2+ gates:** the loose 3e-3 gates on both default calls are back. The release suite (read only) passes both
  `test_qtaim_c` targets and all five Wolfram tests, among them `stack3_wolfram_calling_c` with the new ray gate and the
  rewritten H2+ and curved-IAS gates of e00150a (its only failures are E1).
- `test_angular_bounds` passes under ASan and UBSan with leak detection; a 150 s fuzz run (about 4,000 seeds) found
  nothing. The 500,222-number comparison against 4398155 is again byte-identical.
- **MinGW:** `QTAIM_INTERNAL` now carries no visibility on `_WIN32` and Cygwin; other platforms unchanged. By reading;
  no MinGW compiler here.
- **Wolfram mirror, by reading:** `fitCaptureWL` matches the C routine (directions, reach, shrunk ball, reduction,
  count) and is applied by the ray, atom and attractor-list entries and through them by the whole-molecule one. The new
  ray gate's axis value agrees with C (1.345e-8 < 2e-8). Not run by this reviewer; passed in the release suite.
- **README, other new sentences:** H2O 1.2e-3 hartree agrees with the measurement below; the MSVC and MinGW sentence
  now claims no result.

## Recommended

- The Wolfram mirror and bridge do not apply the 1e6 bohr bound; the README's list of newly refused input omits it.

## Not done

Full test suite and Wolfram execution by this reviewer, MinGW, MSVC, Apple clang, the core-hole model (timed out on
e00150a and ee3c990).

---

# Review of release-1.6.1: constructor bounds, commits 3e67c78, 4b5dc3d, merge bf5aa9a, and e00150a

**Verdict on bf5aa9a (containing 4b5dc3d), the commits assigned: CHANGES REQUIRED (C3 and C4).**

**Verdict on e00150a: PASS** (C3, C4 and the Wolfram gate W are closed there).

Neither verdict extends to the uncommitted edits in the worktree at the end of this check: they touch the integrator
and the public header, so the bit-identity result and the check of the README's toy-model statements would not carry
over to them. One open item for the coordinator: the README sentence that the library and tests compile with MSVC
19.50 has no record at a fixed commit that this reviewer found (`reviews/windows-1.7.0.md` is a draft recording that
bf5aa9a did not build). Wolfram tests were read, not run.

## Re-check of e00150a (diff from bf5aa9a read; nine commits)

- **C3 closed.** 46341, 65536 and 65537 contracted s shells return NULL under ASan and UBSan; the header sentence now
  matches; `test_angular_bounds` covers it and passes in both targets (Release) and under ASan with leak detection.
- **C4 closed.** The README now says the accuracy is lower than 1.6.0 where 1.6.0 was right, whatever the mesh, with
  5e-4 against 9e-8 and 6e-6 at tol_E 3e-4: all four numbers agree with the measurements below.
- **W closed.** The Wolfram and C gates now call the adaptive routine with tol_E 3e-4 and gate at 5e-5 (measured
  through the C ABI: 5.7e-6, converged). In `tests/test_qtaim_c.c` neither `qtaim_integrate_basins` nor
  `qtaim_integrate_basins_zero_ode` is now gated on the H2+ energy (population gates remain); the replacement tests a
  different entry point. Recommended: a loose gate on each at the documented tolerance.
- The Wolfram bridge now returns `Failure` when the cumulant setter refuses (by reading).
- The Windows and Apple fixes in `src/` (renamed `far`, OpenMP loop index, two `memset`s, `-fno-vectorize` for one
  test file, `fopen` in binary mode, seat guard counting with `wc`) read as behaviour-neutral. The release build of
  e00150a reproduces the 500,222 numbers of 4398155 byte for byte.
- The relaxed curved-IAS parity gate (iteration counts bounded, seven differences gated) was read, not run: all the
  keys it compares are returned by both the native and the C17 routine. No finished Wolfram run on bf5aa9a or e00150a
  was found in the release suite logs (the run on 3e67c78 failed at the old H2+ gate).
- The header compiles as C17 (gcc, clang) and C++17 with `-pedantic -Werror`.
- README platform sentences: the Apple clang build and seat-guard fixes agree with findings B1 and B3 of
  `reviews/macos-1.7.0.md` and the CMake and script changes (not run on macOS here). The MSVC sentence is unverified
  (see above); a Windows build of the final commit should be recorded before the tag.
- The full test suite was not run by this reviewer.
- **Not reviewed:** uncommitted changes in `/home/ecbrown/src/QTAIM-161` (`README.md`, `include/QTAIM.h`,
  `src/QTAIM.c`, `src/qtaim_basin.c`, `src/qtaim_internal.h`, `tests/test_density_basins.c`, two Wolfram files and two
  new data files).

---

# Review of 4b5dc3d and bf5aa9a

**Verdict on bf5aa9a (which contains 4b5dc3d): CHANGES REQUIRED FOR RELEASE (two small ones, C3 and C4).** C1 and C2
of the first review are closed and numbers for valid input are unchanged. What remains: a new header sentence is false
and the GTO constructor overflows the heap where it says it refuses (C3), and the new README sentence on the H2+
interaction energy suggests a finer mesh would help, which it does not (C4). The widened Wolfram gate should be
replaced (W below), but does not by itself block.

Later commits are covered in the section above.

## Required

- **C3, count cap missing in `qtaim_wfn_create_gto`.** `include/QTAIM.h` now says "At most 46340 primitives and
  orbitals (QTAIM_ERR_RANGE). qtaim_wfn_create_gto applies the same rules and returns NULL." Only the raw constructor
  has the cap. With 65536 contracted s shells `(size_t)(nao * nao)` wraps to 0 and the constructor writes past the
  allocation (ASan: heap-buffer-overflow, `src/QTAIM.c:740`, allocation at line 683; the parent does the same). Fix:
  return NULL if `nao > 46340` or `n_no > 46340` (and bound the running `nao` sum), or delete the claim and list it.
- **C4, README, "On a coarse mesh of H2+ the sum is 5e-4 hartree from the exact value".** The value is the same at
  (n_theta, n_phi, n_rad) = (10,16,20), (24,48,40) and (32,32,48): -0.491467601564, error +4.97e-4. The mesh arguments
  do not control it; tol_E = 3e-3 is fixed in these entry points. Say "whatever the mesh arguments", and that 1.6.0
  returned this case to 9e-8.

## W: the Wolfram FFI gate "C17 H2+ 3D IQA closure", 3e-4 to 6e-4

Checked through the C ABI with the same model and arguments (the Wolfram test itself was not run). Exact energy of the
model -0.4919650417507121.

| build | error of the sum at mesh (10,16,20) |
|---|---|
| 7db1f3b (introduced the 3e-4 gate) | +5.3e-8 |
| v1.6.0 | -9.0e-8 |
| 888aa81 (first integrator commit after 1.6.0) | +4.97e-4 |
| f0a9f4e, 816973b, 7d89e79, 4398155, 4b5dc3d | +4.97e-4, same digits |

| `qtaim_integrate_atom_adaptive`, 4b5dc3d, twice atom 0 | error | angular estimate (two atoms) | CPU per atom |
|---|---|---|---|
| tol_E 3e-3 | +4.97e-4 | 1.23e-3 | 3.2 s |
| tol_E 1e-3 | -1.4e-5 | 3.5e-4 | 4.5 s |
| tol_E 3e-4 and 1e-4 | -5.7e-6 | 6.6e-5 | 5.4 to 5.9 s |

- The author's account holds: the gate was set before the rewrite in 888aa81, which changed the value; the error is
  within what tol_E = 3e-3 per atom promises; tighter tolerance gives 6e-6. The "estimate 6.2e-4" in the new comment
  is per atom; for the total it is 1.23e-3.
- It is a real loss of delivered accuracy for this call: about 5000 times on H2+ against 1.6.0, at 1.6.0's own
  arguments, with `QTAIM_OK`. Users must be told (C4). It is not evidence of a general loss: 1.6.0 was grossly wrong
  on other molecules (see the molecule comparison below).
- **Loosening is not the right remedy.** Asking for the accuracy is cheap. Recommended: keep the OpenMP against
  OSThreads identity as it is, and gate the energy on the adaptive call with the original 3e-4 or tighter, for example
  `Total[Table[qtaimCIntegrateAtomAdaptive[specH2p, a, 10, 16, 5.*^-5, 1.*^-3, 400000, 1, 2, 4]["EIQA"], {a, 0, 1}]]`
  against the exact value with 5e-5.
- The C test has the same weakness unchanged: `tests/test_qtaim_c.c` gates `qtaim_integrate_basins(32,32,48)` at 5e-4
  and passes at 4.974e-4, a margin of 2.6e-6. Treat it the same way.

Molecule comparison, `qtaim_integrate_basins(24,48,40)` with IQA, error of the sum against the reference energy used
by the tests:

| file | v1.6.0 | bf5aa9a sources |
|---|---|---|
| `lih_rhf_631gs.wfn` | +6.7e-4, return 0, 601 s | -1.3e-4, return -6 (tail maximum), 185 s |
| `h2o_rhf_631gs.wfn` | no result within 900 s (loaded machine) | +1.2e-3, return 0, 874 s |

So the new integrator is not worse everywhere, but H2O at the default tolerance is only good to about 1e-3 hartree,
which the C4 sentence should leave a reader expecting for molecules too.

## Re-check of the first review's findings (4b5dc3d)

- **Wolfram parity of 4b5dc3d, by reading:** the new guards precede the general definitions and use the same exponent
  range [1e-30, 1e30] and finiteness as the C constructors. The native mirror does not check `cumulantModes`; at
  bf5aa9a the bridge silently dropped refused modes (see Recommended; fixed in e00150a).
- **C1 closed.** NaN, negative, zero, infinite, 1e31 and 1e-31 alpha give NULL with -1 from the raw constructor; the
  GTO constructor, the EDF setter and the loaders apply the same range (code and `test_angular_bounds`). 1e-30 and 1e30
  are accepted with finite one-electron integrals.
- **C2 closed** in the header ("A negative lx, ly or lz") and the README.
- **R1 closed.** NaN and Inf occupations and coefficients are refused with -1; no silent zero field.
- **R2 documented, and the sentence holds:** about 20,000 random 1-RDMs of eight kinds (up to 25 orbitals) with one
  empty high orbital, and 6,000 with two, never refused it in the first, second or last position.
- **R3 closed** (`RESOURCE_LOCK`). The `CONVENTIONS.md` row and the "could overflow" wording are fixed.
- 46340 cap on the raw constructor works (see C3 for GTO).
- **No behaviour change for valid input:** the 500,222 hexadecimal numbers are byte-identical between 4398155 and
  4b5dc3d (`src/` is the same in bf5aa9a). Newly refused inputs are exponents outside [1e-30, 1e30] and non-finite
  numbers.
- **Tests and fuzzing:** `test_angular_bounds` (both targets), loader and inertia tests pass. The fuzzer, extended to
  invalid exponents, non-finite and huge numbers, coordinates up to 1e308 and a GTO path, ran about 24,000 further
  logged seeds under ASan and UBSan with no memory error. Two things it did find, neither a memory error:
  - `qtaim_wfn_write_wfx3` converts a huge finite occupation or electron count to `int` (undefined behaviour,
    `src/qtaim_wfx.c:1335-1343`; older);
  - one seed with a nucleus at x = 1e308 (finite, so accepted) did not return from a critical-point or basin call
    within 80 s (not checked on the parent; not a memory report).

## README and release-note statements added in bf5aa9a

- **Toy-model findings:** reproduced with the reproducers and test beds of branch QTAIM-toy (69bcfbd) built against
  the bf5aa9a sources. The integrator test bed calls the internal cubature and mirrors the public rules; the public
  entry is not called. Non-nuclear basin: 0.033870 electron with the library rule against 0.010062 with a capture
  radius of 1.14e-3 bohr, both reported converged with closure near 1e-6. True as worded.
  Nuclei: closure errors 0.31, 0.63 and 0.89 electron at separations 0.12, 0.044 and 0.012 bohr, reported converged
  (separations between 0.12 and 0.3 were not sampled). Search: six smooth bond points of density 1.3e-8 to 2.2e-5
  missed in five random models, two of the calls with return 0 and no flag; Slater cusps unlisted with -6. True as
  worded.
- **macOS:** agrees with `reviews/macos-1.7.0.md` (not re-run here; that run tested 3e67c78). `QTAIM_ENABLE_OPENMP`
  exists and the seat guard is unchanged since 1.6.0. One finding of that report is omitted: the Wolfram FFI test also
  fails on macOS at the heteronuclear Zero-ODE iteration-count equality (its B5), which these commits do not change.
  Recommended to add.
- "none against Multiwfn; 1.7.0 adds none against either": the only critic2 comparison found in the tests is the
  formaldehyde one. True.
- "Interaction energies of `.wfn` files with fractional occupations are refused": confirmed (-8).
- Sylvester inertia: 502 pairs rescaled by up to 1e20 with a time-unit factor, both determined, no rank difference.
- "no longer goes out of bounds on high angular momentum or on invalid Gaussian exponents": true for the raw
  constructor.

## Recommended

- **Wolfram bridge, by reading:** `withCWfn` ignores the return of `qtaim_wfn_set_cumulant_modes`. Non-finite
  `cumulantModes` are not in `specNumbersQ`, so the C setter now refuses them and the bridge goes on without them,
  silently. Check the code and return `Failure`.
- The writers' handling of total-7/8 handles is now documented; no further action needed.

## Not done

Full test suite, any Wolfram execution, libcint provider build, Windows, macOS.

---

# First review, of 3e67c78 (superseded by the sections above)

**Verdict: CHANGES REQUIRED FOR RELEASE (two small ones, C1 and C2).** The angular-momentum fix itself is sound on
every public path checked, and numbers for valid input are bit-identical to the parent. What blocks 1.7.0 is the same
public constructor: an invalid Gaussian exponent alpha is accepted and causes out-of-bounds access (older than this
commit), while this commit removes the README's only warning about that constructor and uses wording that reads as if
negative alpha were refused. R1-R3 below and the minor items are recommended, not required.

Reviewed 2026-12-04 from `git archive` copies of 3e67c78 and its parent 4398155. Nothing was committed or pushed, and
the worktree was not touched.

## What was checked

### Bound against the fixed-size tables (by reading)

- A density-carrying pair has total at most 12. `E[7][7][14]` needs lx, ly, lz <= 6. `qtaim_hermite_coulomb_R0` gets
  `L_top <= 13 = QTAIM_MAX_LPAIR`, so `F`, `Rz`, `Ryz`, `Rx`, `R0[680]` and the 560-entry shift tables are in range.
- Primitives of total 7 or 8 are skipped in both loops of `qtaim_wfn_rebuild_hermite`. AO jets and the log-density
  evaluate any power without tables.
- Integral engine: `QINTS_LMAX 8`, quartet order 32, kinetic table sized for l + 2. The libcint provider refuses l > 8,
  its work buffers are allocated from the actual Cartesian counts, and the local libcint headers give `ANG_MAX 15`,
  32 Rys roots (read only; the plugin was not built).
- Exponent sums: each of lx, ly, lz is tested against 8 before the sum is formed, so the sum cannot overflow.
- Occupations: the test is `occ != 0.0`, after any 1-RDM diagonalisation. Negative, 1e-300 and NaN occupations on a
  total-7 primitive are refused; -0.0 is accepted.
- Paths: raw constructor; `.wfn`/`.wfx` loaders (types 1..84, explicit block refused above 6); GTO constructor
  (l <= 6); EDF setter (type <= 84); cumulant, RHF, 1e and active 2-RDM setters (the `act_mo_idx` / `inact_mo_idx`
  defaults in the new check match those in the build loop); the third-party shell repair only rewrites to d or f;
  the sector-plugin constructor returns a handle made by these constructors. No `_flat` entry builds a handle or takes
  lx, ly, lz: they take an existing handle or none.

### Sanitizers (ASan + UBSan, `-fno-sanitize-recover=all`)

- Positive control on the parent: (7,0,0) is a stack overflow in `qtaim_md_1d_gen`; (4,3,0) is out of bounds in
  `Rz`; an unused (8,0,0) overflows in the Boys vector on field evaluation. On 3e67c78 the first two are refused with
  -8 and the third runs clean.
- Fuzzer control: the same fuzzer built on the parent aborts almost at once (index 15 of `double[15][15]`).
- Random fuzz of the raw constructor (explicit and Keith types, totals 0..8 and beyond, extreme and negative
  exponents lx, ly, lz, odd occupations, optional 1-RDM, both `check_unit_mos` values) followed by random setters in
  random order, evaluations, integrals, writers with reload, and occasional critical-point and basin calls: about
  25,000 logged seeds on the C17 modules and 5,700 on the amalgamation (about 9,000 accepted handles carried a
  primitive above 6), plus an earlier shorter run; the runs were ended by time limits. No report apart from a context my harness did not free. Exponents
  alpha were kept positive and finite here; see C1.
- l = 7 and 8 through S, T, V, dense ERI, J/K, 2c, 3c, DF (including mixed s / l = 8 orbital and auxiliary bases):
  clean; S and T diagonals agree with the analytic values to 1e-15.
- `test_angular_bounds` passes in both CTest targets (Release) and under ASan with leak detection, modules and
  amalgamation.

### No behaviour change for valid input

Release builds of both commits, 500,222 numbers printed in hexadecimal floating point: density to second derivatives,
G, K, Maxwell fields with IQA, S/T/V, GTO spherical and Cartesian l = 0..6, all 84 Keith types and the explicit form,
a 1-RDM override, RHF and active 2-RDM setters, the 11 wavefunction files in `tests/data`, critical points for the
small ones and for caveman H2, and some basin integrations. The two outputs are identical byte for byte.

### Header and Wolfram

- The header compiles as C17 (gcc and clang, `-pedantic -Werror`) and C++17 (g++).
- Wolfram, by reading only (no kernel was run): both new `/;` definitions precede the general ones and return
  `Failure` for shells outside 0..6. The native mirror has no raw-primitive or file path, so nothing else needs the
  bound. `QTAIMIntsC.wl` still passes the NULL handle on for such shells, as before this commit.

## Required before release

- **C1, validate alpha in `qtaim_wfn_create_raw_prims`** (older than this commit, same on the parent).
  - `alpha = NaN`: heap buffer overflow *inside the constructor* (it never returns), through its overlap call into
    `qints_create_shells` (`while (sh->alpha[k] != t->alpha) ++k;`, `src/qtaim_ints_md.c:335`), with either value of
    `check_unit_mos`.
  - `alpha < 0` on two centres: the constructor returns a handle with status 0, and `qtaim_md_int1e` then reads outside
    the Boys table (`src/qtaim_ints_md.c:109`).
  - `alpha = 0` or infinite: NaN fields.
  The loaders already require a positive finite alpha. One test in `qtaim_finalize_raw_prim_wfn` closes it (check the
  GTO constructor's `prim_exponents` at the same time; not tested here). Listing it under "Still open" in the README
  is the minimum alternative.
- **C2, wording (README, `include/QTAIM.h`).** "negative exponents are refused" and "A negative exponent gives
  QTAIM_ERR_ARG" mean lx, ly, lz. The header calls `prim_exponents` "Gaussian exponents", and a negative alpha is
  accepted (C1). Write "a negative lx, ly or lz".

## Recommended

- **R1, silent zero fields on non-finite input.** With a primitive of total 7 present, a NaN or Inf coefficient in an
  *empty* orbital (on that primitive or on another one) puts NaN into `dm1_ao` rows of the high primitive. The new
  guard in the Hermite rebuild then refuses, the constructor still returns a handle with `QTAIM_OK`, and
  `qtaim_eval_maxwell_fields_batch(..., punctured = -1)` returns `QTAIM_OK` with `phi_e = 0` and zero electronic
  field (`phi_tot` 1.345 instead of -4.698 in the test case). IQA requests are refused. The parent overflowed here.
  Not required because finite input of ordinary size cannot reach it (by reading): the constructor's exact-zero test
  keeps the high rows of `dm1_ao` exactly zero, and both setters check vectors and matrices before storing them.
  Fix: refuse non-finite `mo_occ`, `mo_prim_coeffs` and 1-RDM in the raw constructor with `QTAIM_ERR_ARG`.
- **R2, false refusal with a 1-RDM override.** An empty orbital on a total-7 primitive whose 1-RDM row and column are
  exactly zero is refused with -8 in most trials when it is neither one of the first two nor the last orbital (3 to 7
  other orbitals, 100 random matrices per rank). `qtaim_dsyev` does not keep the zero eigenvalue exact
  (|occ| c_high^2 up to 5e-16), and the test is `occ != 0.0`. First, second or last position is always accepted. This
  is safe but contradicts what a caller would expect from "accepted only where every such orbital has a zero
  coefficient". Fix: take exactly-zero rows out of the diagonalisation, or say in the header that with
  `rdm1_mo_optional` the condition applies to the computed natural orbitals and may fail by rounding.
- **R3, test file race.** `stack1_angular_bounds` and `stack1_angular_bounds_amalgamated` both write, read and remove
  `test_angular_bounds.wfx` in the build directory. Under `ctest -j` one can read the other's l = 7 file (by reading;
  not reproduced). Give each target its own file name or a `RESOURCE_LOCK`.

Minor:

- A handle with unused total-7/8 primitives writes wide-WFN and WFX3 files with return 0 that the loader then refuses
  (-5). The parent did the same; now that such handles are documented, say so or refuse in the writers.
- The `l >= 7` row of the table in `CONVENTIONS.md` (explicit block "above i shells") now reads against the new
  sentence below it, since the loader refuses those blocks.
- "Before 1.7.0 such input overflowed the stack" is slightly broad: some of it (for example a total-7 primitive used
  for density evaluation only) did not.

## Also older than this commit

- By reading, not run: `(size_t)(n_prims * n_prims)` in the same function overflows `int32_t` above 46340 primitives
  (the loaders cap the count; the raw constructor does not). `qtaim_lxyz_to_keith_type` can overflow `int32_t` for
  very large arguments.

## Not done

Full test suite (running elsewhere; here only `test_angular_bounds` in both targets, the loader and inertia tests),
Wolfram execution, libcint provider build, Windows and macOS.
