# Review: libqtaim branch `cpfinder` (head 0424895 on 11083e4)

Independent code and numerics review, 2026-12-04. The reviewer did not write the code. The worktree was read only;
both commits were exported with `git archive` and built separately (gcc, Release). Nothing was committed or pushed. Uncommitted changes
appeared in the worktree by 13:57 (not made by this review); everything below is about 0424895 only.

## Verdict: changes required

The new search held up against every attempt to break it. The verdict rests on one narrow defect (M1): the refinement
routine this branch touched does not meet its new contract and disagrees with its Wolfram mirror. M3 is a condition on
the release itself. No high-severity defect was found.

## Medium

### M1. `qtaim_refine_and_certify_cp` keeps absolute thresholds

`src/QTAIM.c` still uses `qtaim_inv3x3` (fails for |det H| < 1e-24) inside the Newton loop and the local test,
`max_eig > 1e-12` for the rank and `rho > 1e-12` for the flag. These three floors were already in 11083e4. What the
branch adds is a header contract for `QTAIM_OK` (Newton step below 1e-8 bohr), a convergence test described as
"independent of the density's magnitude" beside them, and a new `10^-12` floor on the rank in the Wolfram mirror.
CONVENTIONS.md Principle 6 asks for thresholds that scale with the matrix. Two s Gaussians (alpha 0.5 and 0.45, occupation 2, default floor 1e-10):

| R (bohr) | bond point z, rho (search: rc 0, passed 1) | refine at that point | refine from z + 0.05 | zero-flux ODE |
|---|---|---|---|---|
| 9.0 | 4.394166, 3.0e-9 | rc 0, passed 1 | rc 0 | rc 0 |
| 9.4 | 4.588333, 5.3e-10 | rc 0, **passed 0** | **rc -6** | **rc -6** |
| 9.6 | 4.685436, 2.2e-10 | rc 0, **passed 0** | **rc -6** | **rc -6** |

- **Parity fails.** At R = 10 (rho 3.4e-11, below the default floor), occupation 2,
  seed z = 4.7368 (+0.05 likewise): native `qtaimCertifyCriticalPoint`
  returns status 0, z = 4.879674, rank 3, type 2, passed 1; C returns -6 at the seed, passed 0. Executed with
  `/usr/local/bin/wolfram`. At R = 9.4, above the floor, from z = 4.6383: native status 0, z = 4.588333, passed 1; C -6.
  The mirror uses `LinearSolve`, with no determinant floor.
- **Success with a non-point.** Occupations 2e-9, R = 8, refine at the bond point the search returns: `QTAIM_OK` with
  rank 0, type degenerate. The search calls the same point a rank 3 bond point that passes the test.
- 1.6.0 was worse on these inputs (`QTAIM_OK` at unconverged points, e.g. z = 4.4526 instead of 4.5883 at R = 9.4, and
  a zero-ODE result built on z = 4.7). The new status is more honest, but a real point is still not reached.

Fix: use `qtaim_newton_step3` (or a scaled inverse) in the loop and the local test, drop the absolute floors in C and
Wolfram, and add this case to `test_cps.c` and the Stack 3 suite.

Reproducer (link `libqtaim`):

```c
#include "QTAIM.h"
#include <stdio.h>
int main(void){
    double Z[2]={1,1}, x[6]={0,0,0, 0,0,9.4}, al[2]={0.5,0.45}, co[2]={1,1}, C[4]={1,0,0,1}, oc[2]={2,2};
    int32_t at[2]={0,1}, l[2]={0,0}, np[2]={1,1};
    qtaim_wfn *w = qtaim_wfn_create_gto(2,Z,x,2,at,l,np,al,co,0,1,2,oc,C);
    qtaim_cp cps[16], q; qtaim_cp_search_report r;
    int rc = qtaim_search_critical_points(NULL,w,NULL,16,cps,&r);
    printf("search %d, %d points\n", rc, r.n_written);
    for (int i = 0; i < r.n_written; ++i) {
        if (cps[i].signature != -1) continue;
        rc = qtaim_refine_and_certify_cp(w, cps[i].xyz, 1e-4, &q);
        printf("z %.6f rho %.2e passed %d; refine at it: %d passed %d\n", cps[i].xyz[2], cps[i].rho,
               cps[i].local_test_passed, rc, q.local_test_passed);
        double s[3] = {0, 0, cps[i].xyz[2] + 0.05};
        printf("refine from +0.05: %d\n", qtaim_refine_and_certify_cp(w, s, 1e-4, &q));
    }
    return 0;
}
```

### M2. Cost of `qtaim_find_critical_points` rose by one to two orders of magnitude

CPU seconds, serial context, loaded machine (ratios are more meaningful than the values):

| system | 1.6.0 | head | note |
|---|---|---|---|
| water dimer 6-31G* | 0.02 | 0.75 | same 11 points |
| benzene 6-31G* | 1.22 | 8.4 | same 25 points |
| cubane 6-31G* | 2.30 | 17.3 | same 43 points |
| Li8 PBE/6-31G* | 0.09 | 23.0 | 1.6.0: 51 points, sum -3; head: 55 points, sum 1 |
| LiH (test data) | <0.01 | 0.27 | 1.6.0: 3 points, sum 1; head: 7 points, sum 1 |

Coronene STO-3G took 389 s wall on one thread. All-electron Au4 (972 primitives) did not finish in
either version (1.6.0: 160 s serial; head: 150 s serial, 570 s on three threads), so head is unverified on it; the
independent search found (4,6,4,1). The extra points justify extra work, but host bridges (CP2K,
DIRAC, Dalton, OpenMolcas, PySCF) call this entry point, and the release notes should say so. When the sum is not 1,
six rounds run with doubling batches (63000 x ceil(natom/4) box seeds in all); this was not timed on a large molecule.

### M3. Release metadata and behaviour changes

- The branch still says 1.6.0 (releases bump in their own commit): confirm the version in the merged tree.
- A patch release would add four exports and three public structs, and change statuses:
  `qtaim_refine_and_certify_cp`, `qtaim_certify_cp_flat` and `qtaim_spacetime_sylvester_4d` can now return -6.
  `qtaim_find_critical_points` counts all points found even when it returns fewer. Maintainer's call: 1.7.0, or 1.6.1
  with these listed.
- Host forks (read only, not rebuilt or run): `pyscf/qtaim/bridge.py` `refine_cp` raises on any nonzero rc, so
  non-convergence now raises where it returned a dictionary. Dalton still prints "Certified" and prints
  `krawczyk_radius`, now -1 when the test fails.

## Low

- **L1, inertia without error bounds.** `diag(-0.25,-0.25,0.18,1e-13)` through `qtaim_spacetime_sylvester_4d`: 1.6.0
  gave rank 3, head gives rank 4 with `QTAIM_OK`. The header documents that noise above 64 eps is taken for curvature,
  but callers of the 4D routine cannot pass error bounds. `eig_tol` is now relative to the equilibrated matrix. "Removes
  the dependence on the units of each coordinate" overstates the case without bounds (the author's own test shows
  x0 = c t undetermined where t is decided).
- **L2, status.** `QTAIM_OK` can carry `STILL_FINDING`, `LOCAL_TEST_FAILED`, `DEGENERATE_POINTS` or `DENSITY_AT_BOX`.
  This is documented, but `qtaim_find_critical_points` discards the flags. `DENSITY_AT_BOX` appeared for Li2, Li4, Na4,
  Li8 and Mg2 at the default margin; margin 22 gave the same point counts for Li2, Li4, Mg2 and Na4.
- **L3, NaN from a density source** is treated as "below floor" or "unconverged", never as `SOURCE_FAILED`. With rho
  NaN everywhere the search returns -6 with only the Poincare-Hopf flag and 0 seeds. A NaN centre coordinate among
  eight was accepted with rc 0.
- **L4, header.** The anonymous union is not C99 (`-std=c99 -pedantic-errors` rejects `QTAIM.h`), and a positional
  brace initializer of `qtaim_cp` now draws `-Wmissing-braces`. C11, C17, C++17 and C++20 compile and run.
- **L5, by reading only.** `qtaimSymmetricInertia` has no argument checks, and it selects zero rows after
  symmetrizing where C selects them before, so a purely antisymmetric input would be reported differently.

## What was tried and passed

- **Independent search.** Own C evaluator from a Python parse of `.wfx`/`.wfn` (rho, gradient, Hessian agree with the
  library to about 1e-14 on H2O), candidates from grid cells where all three gradient components change sign (0.3 bohr
  within 3 bohr of the nuclei, 0.7 bohr out to 12), different Newton damping. New Gaussian 16 wavefunctions at
  unoptimized model geometries. Positions matched to 2e-4 bohr with equal signature:

  | system | (n,b,r,c) | system | (n,b,r,c) |
  |---|---|---|---|
  | water dimer | 6,5,0,0 | (H2O)6 | 18,21,5,1 (*) |
  | formic acid dimer | 10,11,2,0 | diborane | 8,8,1,0 |
  | Li2 (non-nuclear attractor) | 3,2,0,0 | Li4 | 6,7,2,0 |
  | Na4 | 4,4,1,0 | Li8 | 12,22,16,5 |
  | Mg2 | 2,1,0,0 | He2 | 2,1,0,0 |
  | cubane | 16,20,6,1 | prismane | 12,15,5,1 |
  | [1.1.1]propellane | 11,13,3,0 | adamantane (STO-3G) | 26,28,4,1 |
  | B6H6(2-) | 12,18,8,1 | P4 | 4,6,4,1 |
  | cyclopropane | 9,9,1,0 | benzene | 12,12,1,0 |
  | benzene dimer (STO-3G) | 24,28,7,2 | coronene (STO-3G) | 36,42,7,0 |
  | C18 ring (STO-3G) | 36,36,1,0 | ferrocene (PBE/STO-3G) | 21,30,12,2 |
  | SF6 | 7,6,0,0 | XeF4 (ECP + EDF) | 5,4,0,0 |
  | I2 (ECP + EDF) | 2,1,0,0 | F2, HCN, CO2, Ne | as expected, sum 1 |

  (*) The library found one O-H bond point that the independent grid missed; the independent evaluator confirms it
  (gradient at rounding of the printed coordinates, signature -1). Every case had Poincare-Hopf sum 1 in the library.
  Both searches are sampled; agreement is evidence, not a proof of completeness.
- **Frames, order, scale.** Through `qtaim_search_critical_points_source`: LiH (30 random rotations with
  translations), P4 (6), Li4 (8), H2CO (5), Mg2 (5), each also with permuted centres and the density scaled by 2^-60
  and 2^40 (floor with it): 79 runs, and B6H6(2-) with two permutations of its centres: no point gained, lost or changed.
- **Degenerate and near-degenerate.** A spherical shell of maxima ends in -6 with degenerate zeros flagged and no
  blow-up. Just beyond a Gaussian pitchfork (maxima at +-6.5e-5 bohr) the answer is -6, not a silent merge; from
  +-1.3e-4 bohr the three points are found, with the local-test flag for the closest. (Points under 1e-4 bohr apart are
  merged by construction.)
- **Determinism.** Serial, NULL context and a custom executor running irregular chunks in reverse order gave
  bit-identical points and report; the branch's serial/OS-thread/OpenMP test passes.
- **Failure handling.** Callback failure at ten different call counts, with negative and positive codes: documented
  status and report, `cps_out` untouched.
- **Sanitizers.** ASan+UBSan (gcc and clang) on `test_cps.c`, `test_inertia.c` and the fault harness, built from the C17
  modules: no library finding (the only report was a leak in the harness). TSan (gcc, OS threads) on `test_cps.c` and
  the harness: no warning. Allocation failure was not injected.
- **ABI.** `sizeof`, alignment and every offset of the 1.6.0 public structs are unchanged; the only addition inside one is
  the alias `qtaim_cp.local_test_passed` at offset 92. Exports are a superset (four new symbols).
- **C17.** The build is warning free with `-Wpedantic -Werror=vla -Werror`; no VLA, `_Complex`, `threads.h` or mutable
  file-scope state in the new files.
- **Inertia.** Against exact rational inertia (characteristic polynomial and Descartes): 4000 exactly singular graded
  integer matrices, 1258 graded full-rank and 4000 wide-range matrices, each with no error bounds and with zero bounds,
  and 12000 perturbations within given bounds: no wrongly decided sign.
- **Wolfram.** Native against FFI `qtaim(C)SymmetricInertia`: 3000 random cases, identical. Certification agrees at
  ordinary density (R = 8, occupation 2) and fails parity as in M1. `qtaimCSearchCriticalPoints` was called on the R = 9
  case (status 0, (2,1,0,0), sum 1) and with room for one point (status -3, 3 found, 1 returned).

## Not run

- The full CTest suite: stopped at the coordinator's instruction (the merged tree runs it once).
  `stack1_conventions_and_determinism` passed; `test_cps_c` run directly passed; `test_cps.c` and `test_inertia.c`
  passed in the sanitizer builds. The amalgamated tests and both Wolfram suites were not run here.
- Rotations of any system with more than five centres (Na4, formic acid dimer, tetrahedrane, Li8 and B6H6 rotations
  were queued and stopped), so frame independence with more than 8 neighbours per centre was tested only by the
  permutations of B6H6.
- The six-round cost when the sum is not 1, on a large molecule. A completed search on all-electron Au4.
- Host forks were read, not built. The search binding had only the two calls above.
- icx, MSVC, macOS, BSD, Windows. critic2 and Multiwfn comparisons. Allocation-failure injection.
