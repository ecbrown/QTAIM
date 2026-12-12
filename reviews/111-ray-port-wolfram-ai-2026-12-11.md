# The port of the ray-integrator rewrite (fix171-basin) into the 1.11.0 integrator: review by the Wolfram AI, 2026-12-11

Reviewer: the Wolfram AI (LLMSynthesize through Wolfram AI Access, on the review server of the repository, Wolfram Language
15.0.1 for Linux x86; model gpt-5.4). It reads the text files of a package and runs nothing. The package held the diff of the
port against the integrator it was merged into, the diff of the two commits that follow it, the integrator file in full, the
functions of `src/QTAIM.c` that the port changed, the header documentation, the test and its registration, the logs of the
author's runs, the author's account of what was taken, kept and changed (`conflict-resolutions.md`), and a prompt that asked
for a review against the rules of AGENTS.md for code of the C library, item by item, with a verdict PASS or CHANGES REQUIRED
and numbered findings that quote the code. The maintainer chose this check for item 0 on 2026-12-11. A review by Codex, which
can run code, was planned for the port and could not be made: its quota ended on 2026-12-11 (runs exit with "try again at
Dec 18th, 2026 10:23 PM"). The port has therefore had one reader that runs nothing, besides the author's runs below.

Code under review: the commit f8d8a0f of the maintainer (branch fix171-basin, 2026-12-04, on the 1.7.0 release), which rewrote
the ray integrator of the basins for cases that it got wrong, ported by hand into the 1.11.0 integrator, which had moved by about
630 lines (merge 679aef8; the merge of dev-1.11.0 into the branch afterward, d1449d5, touches none of the files). What it does:
an ascent that the unit-speed rule cannot finish, beside a nearly degenerate pair of critical points, is carried on by exponential
steps of the linearized gradient field (`qtaim_ascent_stiff`); a listed attractor has to be a maximum, and the capture balls are
also sampled along its principal axes; where two nuclei or attractors are closer than 1 bohr, the integrator works in a unit of
length (`qtaim_basin_view`); `converged` also requires the radial estimates and the bound on the integral of K - G to be met. No
public declaration is added or changed (the header text changes); internal: the field `unit` of `qtaim_basin_field` and
`qtaim_basin_view_create`, `_destroy` and `_field`.

The thirteenth case. The test `tests/test_basin_exact.c` has thirteen cases (a planar pair of Gaussians at three scales, unequal
pairs at four distances, a planar pitchfork and five near-bifurcation models of three Gaussians, each with an independent
reference). At the merge the last, the near-bifurcation model at ten times the lengths (saddles 0.011 bohr from the maximum, the
reference 0.0010050), had not finished, and when it did it failed: N = 0.0025695 and `converged = 0`, with 13029 of 13785 rays
unresolved. The diagnosis (`results-x10-diagnosis.txt` in the package) is that dev-1.11.0's lateral tolerance of 3e-9 bohr, which
the port passed to the exponential steps, makes them 1e-3 to 3e-3 bohr long along a bond path where |grad ln rho| stays below
1e-3 for a bohr, so that 3000 steps end before a capture ball; the branch itself, whose tolerance was 3e-7, passes the case. The
repair, commit 1486ca1, is a floor of 3e-7 bohr on the lateral tolerance of the exponential steps. With it the case gives
N = 0.0010041 (reference 0.0010050), `converged = 1`, in the library as built for the test, and in every variant that was
tried; the unit-speed rule and `QTAIM_BOUNDARY_TOL` are as in dev-1.11.0. The cost of the stiff routine falls with it: the slow toy
test pitchfork_0.002 takes 585 CPU seconds (the integrator before the port 363, the port as merged 2878). The rule that the merge
had for a stalled exponential path, which returned the nearest attractor unflagged, never fires at the floor in any of the
thirteen cases, and is removed (f13b001).

Results of the author's runs at the final tip (65fb42f unless said otherwise; details in the package and in the logs named):
- a clean build at the project's flags (`-Wall -Wextra -Wpedantic -Werror -Werror=vla`): 0 warnings; clang 23.1.5 compiles the
  amalgamation at the same flags without a diagnostic;
- all thirteen cases of `test_basin_exact.c`, each also against the amalgamation (26 tests), pass through CTest;
- the full CTest suite (80 quick and 36 slow tests, each test of the library also against the amalgamation) on a fresh build of
  the library tip 65fb42f: 116 of 116 tests passed, 0 failed in 5179 s wall. The merges after it (dev-1.11.0 and the toyweb follow-ups) change no file of
  `src`, `include`, `tests` or `CMakeLists.txt`; the tests that read documents (the conventions, the judged density, the header
  as C++17) were run again at the merged tip: 7 of 7. The thirteenth case passed in 441 s (its twin in 390 s), with N = 0.0010041;
- the comparison with the integrator before the port on whole molecules (every number as a hexadecimal float): LiH in two bases,
  LiF, Li2 and He2 identical; the hydrogens of H2O identical, the oxygen differs (population by 3.5e-8; the fault of the
  integrator before the port, L(O) = -5.4e-7, is now +1.7e-8 hartree, with 480 more rays, because the bound on K - G now takes
  part in the refinement), the output of H2+ aug-cc-pVQZ differs at 1e-16 in the last digits of the two tail basins; the output
  of the port at the merge and of the final tip are identical for both, which shows that the floor changes nothing there;
- AddressSanitizer and UndefinedBehaviorSanitizer on five cases of `test_basin_exact.c` (no maximum, a planar pair at two scales,
  an unequal pair, the planar pitchfork): no report.

Verdict: the Wolfram AI gave PASS at round 1 (all seven items correct; the one finding is of severity LOW and asks for nothing: it
points out that the removal of the stall rule is justified by the counters of the thirteen cases and suggests, if desired, one
regression that forces a true stall). Its list of what it could not check is: the alignment of `(double *)(v + 1)` on all target
ABIs, the determinism of OpenMP runs by thread count, and the three logs that were incomplete in the package of round 1 (the rest
of the slow suite, the comparison for H2+ and the toy, the second timing of the slow toy tests). The author's answers to the
first two are that the size of a structure is a multiple of its alignment, which is 8 here because it holds doubles and
pointers, so that `(double *)(v + 1)` is aligned for doubles (the arrays follow the structure in one `malloc`), and that the cases `no_maximum`, `unequal_pair_0.012`, `planar_pair_0.015625` and
`planar_pitchfork_0.001` of `test_basin_exact.c`, run with 1, 3 and 32 threads with every N and L printed as a hexadecimal float,
gave identical output at every thread count; the logs were completed afterward.

Deferred, by the author: resuming the unit-speed rule from a gradient below the absolute 0.02 (it is not invariant under a
change of the length scale, which is what the thirteenth case shows; at 1e-6 it passes the case at 3e-9 in the same time); a test
that forces a true stall of the exponential steps (the counters read 0 for all thirteen cases); the 1.7.0 "Still open" items in
README.md on a small basin of a non-nuclear maximum, which the ray entries now repair in the cases above.

## Round 1 (package at the final tip 65fb42f; model gpt-5.4)

### Report as received

Run 2026-12-11T23:26:03 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 19 s.

```
LEGS AND STIFF ASCENT: CORRECT
- “`for (int leg = 0;; ++leg) {`” / “`int32_t owner = qtaim_ascent_stopped(fd, pt_in, cur, d_stop, lat_tol, leg + 1 < QTAIM_ASCENT_LEGS, scratch,`”
- “`if (lat_tol < QTAIM_STIFF_TOL) lat_tol = QTAIM_STIFF_TOL;`”
- “`if (unresolved_out) *unresolved_out = 1; return qtaim_nearest_attractor(fd, cur, NULL);`”

LISTED MAXIMUM AND CAPTURE BALLS: CORRECT
- “`int maximum = qtaim_listed_maximum(fd, a, 0.5 * r, scratch, &top[3 * a], axes);`”
- “`if (d2 < 1e-12) maximum = 0;`”
- “`for (int k = 0; k < 6; ++k) { ... if (!qtaim_capture_sample(fd, cap, tmp, a, r, v, scratch)) return 0; }`”

UNIT OF LENGTH (VIEW): CORRECT
- “`return d2_min < 1.0 ? sqrt(d2_min) : 1.0;`”
- “`*ln_rho += 3.0 * log(v->unit); for (int q = 0; q < 3; ++q) g[q] *= v->unit;`”
- “`if (status == QTAIM_OK && unit < 1.0) { for (int q = 0; q < 3; ++q) tot->dip[q] *= unit; tot->vol *= unit * unit * unit; }`”

CONVERGED: CORRECT
- “`c.tol_L = QTAIM_L_SLACK * t->L;`”
- “`if (sa != sb && *n >= QTAIM_LINE_NBREAK) ln->n_unresolved += 1;`”
- “`rep->converged = converged && n_unresolved == 0 && total->err_N <= t->N && total->err_L <= c.tol_L &&`”

PARTITION AND ORIGIN (QTAIM.c): CORRECT
- “`else if (qtaim_basin_owner(&in_unit, x, 3e-7, scratch, NULL, NULL, NULL) == fd->target) {`”
- “`for (int q = 0; q < 3; ++q) fd.origin[q] = maximum[q]; fd.origin_Z = 0.0;`”
- “`status = qtaim_basin_integrate(ctx, wfn, &fd, nucleus >= 0 ? &wfn->atom_xyz[3 * nucleus] : NULL,`”

TESTS: CORRECT
- “`qtaim_add_c_test_pair(stack1_basin_exact basin_exact CASES ... pitchfork_3e-6_x10)`”
- “`CHECK(rep.converged && fabs(r.N - exact) < 3e-5, ... )`”
- “`CHECK(rc == QTAIM_OK && !rep.converged, "bad list %d, basin %d: rc=%d N=%.7f converged=%d"`”

DOCUMENTATION: CORRECT
- “`A listed point is checked to be a maximum (below).`”
- “`whose lateral tolerance is 3e-7 bohr at the finest.`”
- “`converged; /* 1: the angular and radial estimates met tol_N, the bound on int (K - G) above ... */`”

Findings:
1. “`QCOUNT owner=816897 ... surface=0 unresolved=0`” and “`surface=0 unresolved=0`” for all listed exact cases in section E.  
File: `results-x10-diagnosis.txt`  
I found no defect in the removal of the stalled-surface rule for the reviewed evidence set: the only supplied counter data show that, with the floor in place, the removed path is not taken on any of the thirteen exact cases. Severity: LOW. Concrete input/call: `test_basin_exact.c` cases, especially `pitchfork_3e-6`, `pitchfork_3e-6_x10`, under the final-tip behavior. Repair: none required; if desired, add one dedicated regression that forces a true stall outside the current thirteen-case set and checks that the caller now sees `converged = 0`.

VERDICT: PASS
NOT CHECKED: I could not compile or run the code myself; I therefore could not independently verify C object alignment of “`(double *)(v + 1)`” on all target ABIs, thread-count determinism in actual OpenMP runs, or the three incomplete logs the prompt says arrive in a later round (the unfinished slow-suite remainder, the missing comparison entries for H2+ aug-cc-pVQZ and the toy, and the second slow-toy timing).
```
