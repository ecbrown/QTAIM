# The floor on the lateral tolerance of the exponential steps: the whole-molecule results do not change, 2026-12-12

The coordinator asked, on 2026-12-12, to confirm that the floor of 3e-7 bohr on the lateral tolerance of the exponential steps
of the ray integrator (`QTAIM_STIFF_TOL`, commit 1486ca1), which changes a numerical path, leaves the whole-molecule results
unchanged, by a rerun of the comparisons that the message of the merge of the port reports (LiH in 6-31G* and def2-TZVP, H2O),
with and without the floor, as hexadecimal floats; and to report the differences, if a number moved.

Method. Two libraries from the same sources, the tip of the library (the files of `src`, `include`, `tests`, `CMakeLists.txt` of
the branch merge-item0 after the merge of dev-1.11.0 and of the toyweb follow-ups), RelWithDebInfo, GCC 16.2.1, system BLAS:
A as committed, with `#define QTAIM_STIFF_TOL 3e-7`; B with that one line set to `0.0`, so that the steps keep the tolerance of
their caller, 3e-9 bohr, as at the merge of the port. The same driver (`compare_basins.c` of the package of the review of the
port: `qtaim_integrate_atom_adaptive` for every atom, then `qtaim_integrate_density_basins_ray`, 32 threads), every number printed
as a hexadecimal float (population, L, G, K, volume, dipole, ray counts, error estimates); the two output files compared byte for
byte. A is the output `final` and B the output `nofloor` below.

Second evidence, not of one build: the output of the library as merged in the port (679aef8: no floor, and the rule for a stalled
path that f13b001 later removed) was kept from the first comparison with the integrator before the port; it is compared with A in
the last column.

| Input | File | Numbers printed | B (no floor) against A (floor) | the port as merged (679aef8) against A | CPU s, A | CPU s, B |
|---|---|---|---|---|---|---|
| LiH RHF/6-31G* | `lih_rhf_631gs.wfn` | 59 | identical | identical | 615 | 859 |
| LiH RHF/def2-TZVP | `lih_rhf_def2tzvp.wfn` | 59 | identical | identical | 997 | 1247 |
| H2O RHF/6-31G* | `h2o_rhf_631gs.wfn` | 70 | identical | identical | 2267 | 2624 |
| LiF RHF/6-31G(d) | `lif_rhf_631gd.wfn` | 59 | identical | identical | 1500 | 1900 |
| Li2 RHF/def2-TZVP | `li2_rhf_def2tzvp.wfn` | 59 | identical | identical | 1129 | 1135 |
| He2 at 8 bohr, 6-31G | `he2_8bohr_631g.wfn` | 48 | identical | identical | 13 | 11 |
| H2+ aug-cc-pVQZ | `h2p_augccpvqz.wfn` | 70 | identical | identical | 878 | 925 |
| the three-Gaussian toy, delta 0.0003 | `toy_nna_0.0003.wfn` | 70 | identical | identical | 1220 | 3878 |

The CPU columns are the user time of one run of each build, made at different times on a machine at a load of 30 to 230 on 32 cores;
they differ between runs by that load. Only the difference of the toy (3.2 times) is larger than the noise, and it agrees with the
cost measurements of the port (`results-cost-of-the-stiff-routine.txt` of the package of the review).

Result: no number moves. For every input that has been run, the output without the floor is byte for byte that with the floor,
and the output of the port as merged equals that of the final tip. The floor therefore changes the cost of the exponential
steps, and the paths of the exact cases of `tests/test_basin_exact.c` (where the thirteenth case, the near-bifurcation model at ten
times the lengths, needs it: without it, `converged = 0` and 13029 of 13785 rays unresolved), and no result of the whole
molecules that were compared. CPU seconds are those of the table (user time of the driver on a machine at a load of 30 to 230;
the toy run, every atom and the basins call, took 848 before the port, 3878 without the floor and 1220 with it).

What this does not cover: a molecule whose ascents run a long way through a flat region, as those of the thirteenth case do. For
such inputs the exact cases of `tests/test_basin_exact.c` are the evidence, and they agree with their independent references
with the floor, to the digits of their tests; each is in the full CTest run of the library tip (116 of 116 pass). The floor says
that a path that the exponential steps carry is followed to 3e-7 bohr and not to 3e-9; the unit-speed rule and the placement of
every surface by bisection are as they were.
