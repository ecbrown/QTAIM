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
  part in the refinement), the output of H2+ aug-cc-pVQZ differs at 1e-16 in the last digits of the two tail basins, and the
  three-Gaussian toy of the slow tests (a near-bifurcation model) differs in its populations: the central basin from 0.010062825 to
  0.01005146 electrons, each outer atom by +5.9e-6, the sum by +4.6e-7, the rays of the central basin from 11366 to 6600; the law
  that the exact cases follow, N = 0.58023 sqrt(delta), would give 0.010050 for this file, which suggests but does not prove that
  the new value is nearer the truth, and which of the checks of the port moves it was not isolated. The output of the port at
  the merge and of the final tip are identical for all eight inputs, and so are the outputs of two libraries from the same
  sources with the floor and without it (`reviews/111-ray-port-stiff-floor-check-2026-12-12.md`);
- AddressSanitizer and UndefinedBehaviorSanitizer on five cases of `test_basin_exact.c` (no maximum, a planar pair at two scales,
  an unequal pair, the planar pitchfork): no report.

Verdict: the Wolfram AI gave PASS at round 1 and at round 2 (all seven items correct each time; round 2, with the completed logs and the toy, gave four remarks of severity LOW that ask for nothing: the explanations for the oxygen of H2O, the tails of H2+ and the toy suffice; the floor is supported by the A/B check; it suggests, as optional, logs that would isolate which sub-change moves the toy, and a regression for a true stall). Round 1: (all seven items correct; the one finding is of severity LOW and asks for nothing: it
points out that the removal of the stall rule is justified by the counters of the thirteen cases and suggests, if desired, one
regression that forces a true stall). Its list of what it could not check is: the alignment of `(double *)(v + 1)` on all target
ABIs, the determinism of OpenMP runs by thread count, and the three logs that were incomplete in the package of round 1 (the rest
of the slow suite, the comparison for H2+ and the toy, the second timing of the slow toy tests). Round 1 was therefore made
without the comparison for the toy, which is the one population that the port changes beyond the oxygen of H2O; round 2 was
made with it. The author's answers to the
first two are that the size of a structure is a multiple of its alignment, which is 8 here because it holds doubles and
pointers, so that `(double *)(v + 1)` is aligned for doubles (the arrays follow the structure in one `malloc`), and that the cases `no_maximum`, `unequal_pair_0.012`, `planar_pair_0.015625` and
`planar_pitchfork_0.001` of `test_basin_exact.c`, run with 1, 3 and 32 threads with every N and L printed as a hexadecimal float,
gave identical output at every thread count. The logs were completed after round 1 and were sent in round 2.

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

## Round 2 (the logs completed; model gpt-5.4)

### Report as received

Run 2026-12-12T01:38:17 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 16 s.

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
- “`*ln_rho += 3.0 * log(v->unit);`” / “`for (int q = 0; q < 3; ++q) g[q] *= v->unit;`”
- “`if (status == QTAIM_OK && unit < 1.0) { for (int q = 0; q < 3; ++q) tot->dip[q] *= unit; tot->vol *= unit * unit * unit; }`”

CONVERGED: CORRECT
- “`c.tol_L = QTAIM_L_SLACK * t->L;`”
- “`if (sa != sb && *n >= QTAIM_LINE_NBREAK) ln->n_unresolved += 1;`”
- “`rep->converged = converged && n_unresolved == 0 && total->err_N <= t->N && total->err_L <= c.tol_L &&`”

PARTITION AND ORIGIN (QTAIM.c): CORRECT
- “`else if (qtaim_basin_owner(&in_unit, x, 3e-7, scratch, NULL, NULL, NULL) == fd->target) {`”
- “`for (int q = 0; q < 3; ++q) fd.origin[q] = maximum[q];`” / “`fd.origin_Z = 0.0;`”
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
1. “`H2O 6-31G*: the hydrogens identical; the oxygen differs: the population by 3.5e-8 ... because the bound on K - G now takes part in the refinement.`”  
File: `conflict-resolutions.md`  
The explanation for the H2O oxygen difference is sufficient on the supplied evidence. The code now includes `K - G` in panel and cell refinement, and the comparison log shows exactly the expected signature of “more refinement, same converged call”: oxygen only, “`rays=21596`” to “`rays=22076`”, with `conv=1` in both outputs and a much smaller `L` drift. Severity: LOW. Concrete input/call: `compare_basins h2o_rhf_631gs.wfn 32 both`, comparing `c07005f` with final tip as shown in `results-comparison-with-the-integrator-before-the-port.txt`. Repair: none required; if desired, an extra confirming log would compare the final tip against a build with only the `L`-driven refinement disabled.  
2. “`H2+ aug-cc-pVQZ: the atoms identical; the two tail basins (3.7e-8 electrons each) differ in the last digits, by 1.7e-16 in N.`”  
File: `conflict-resolutions.md`  
This explanation is enough in practice: the differing quantities are at the level of the last binary digits of two tiny tail basins, while the molecular summary line is unchanged in `sumN`, `closure`, `rc`, `flags`, `unconv`, and `maxL`. Nothing in the logs suggests a material algorithmic shift rather than harmless rounding in a numerically negligible partition of the tail. Severity: LOW. Concrete input/call: `compare_basins h2p_augccpvqz.wfn 32 basins`, with basin 2 and 3 `N` changing from “`0x1.416637b6...p-25`” to “`0x1.416637ce...p-25`”. Repair: none required; if desired, add a note that this is only last-digit movement in 10^-25-electron basins.  
3. “`The three-Gaussian toy ... the central basin moves from 0.010062825 to 0.01005146 ... The central basin has no independent value in the files. The exact cases of tests/test_basin_exact.c for the near-bifurcation family give N = 0.58023 sqrt(delta) as delta falls ... it suggests that the port's value is nearer the truth than the value before the port, and does not prove it.`”  
File: `conflict-resolutions.md`  
This is sufficient for PASS because it is careful and true: it does not overclaim proof, and the rest of the package narrows the cause materially. The code change most specific to this family is the strengthened capture-ball verification (“`the principal axes of the maximum`” and listed-maximum check), the toy differs already at 679aef8, and “`results-floor-ab-check.txt`” shows the floor is not the cause because “`toy_nna_0.0003.wfn: IDENTICAL to the no-floor output`”. Severity: LOW. Concrete input/call: `compare_basins toy_nna_0.0003.wfn 32 both`, plus the exact pitchfork cases in `results-exact-cases-final-tip.txt` and the floor A/B check. Repair: none required; the strongest extra log, if wanted, would isolate which capture-ball/maximum-check subchange moves the toy by toggling them separately, but it is not necessary to justify the present text.  
4. “`With the floor the port passes it (N = 0.0010041, converged = 1), and every variant that was tried agrees on that figure (C, D).`” / “`toy_nna_0.0003.wfn: IDENTICAL to the no-floor output`” / “`h2o_rhf_631gs.wfn: IDENTICAL to the no-floor output`”  
Files: `prompt.md`, `results-x10-diagnosis.txt`, `results-floor-ab-check.txt`  
The floor is supported as a repair, not merely a way to pass one case, for the reviewed evidence set. The diagnosis shows a concrete mechanism at 3e-9 (3000 stiff steps exhausted in a long flat region), the same correct `N` is recovered both by the chosen floor and by independent design change D, and whole-molecule A/B output is byte-identical on all eight supplied inputs, so no logged ordinary-result difference is caused by the floor. Severity: LOW. Concrete input/call: `pitchfork_3e-6_x10` exact case, plus the eight `compare_basins` A/B comparisons in `results-floor-ab-check.txt`. Repair: none required; a broader stall-specific regression outside the thirteen exact cases would strengthen, but is not needed for the present claims.

VERDICT: PASS
NOT CHECKED: I could not compile or run the code myself, so I could not independently verify execution, ABI alignment of “`(double *)(v + 1)`” on all target platforms, or produce additional toggle logs beyond the supplied `results-*.txt`.
```

## Maintainer's decision (2026-12-12)

The maintainer accepted the port's number changes ("accept all changes"): the H2O oxygen population by 3.5e-8 and its
L(Omega) from -5.4e-7 to +1.7e-8 hartree; the H2+ aug-cc-pVQZ tail basins by 1e-16 in N; and the three-Gaussian toy
(toy_nna_0.0003.wfn), central basin 0.010062825 to 0.01005146 and each outer atom +5.9e-6. The toy change is most
likely from the port's stronger capture-ball checks; its cause was not isolated, and isolating it remains open.
