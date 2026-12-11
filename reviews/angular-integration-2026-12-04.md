# Review: libqtaim basin integration (angular branch and 1.7.0 release tree)

## Second review, 2026-12-04: 816973b and the release tree c282411 (1.7.0)

**Verdict: the basin integrator passes; no finding of the first review or of this one blocks 1.7.0 (c282411). The items
below belong in the release documentation.** The release as a whole also rests on the critical-point and loader
reviews and on a green ctest, none of which is covered here; the full test suite and the Wolfram tests were not run.
On the original question, 816973b alone fixes the separated-fragment blocker and the NaN attractors, but it still loses
`converged = 0` in the whole-molecule entry points (finding 6), so a 1.6.1 cut there would keep that defect; c282411
repairs it. Break criterion: QTAIM_OK with `converged = 1` and a population or closure error well above tolerance
(over 5e-4 e at tol_N 5e-5), or a call that does not return. None was found. This section supersedes the verdict on
f0a9f4e below. `src/qtaim_basin.c` is identical in 816973b and c282411.

Run conditions: every 816973b run in the tables below was serial, on a loaded machine (load 30 to 45); times are
indicative only. The c282411 reruns used OpenMP.

### Rerun on c282411, and determinism

- He2 at 34 and 500 bohr, a chain of four He, He2 with one atom omitted or displaced 0.7 bohr, a compact third atom or
  a compact atom of the triple omitted, and one IQA basin at 34 bohr: the same N (7 decimals), `converged` and
  unresolved counts as on 816973b.
- 1 against 3 OpenMP threads: N bit-identical, and unresolved counts, ray counts and estimates equal as printed, for
  He2 34 bohr (`converged = 1`), He2 with an omitted atom (1015 unresolved), with a displaced one (706, 1796) and with
  a compact atom omitted (1, 1).
- Real molecules with atoms more than 6 bohr from a ray origin (where the new step law acts): water dimer 6-31G**,
  donor H atoms 0.3996177 and 0.3382821 (first review, f0a9f4e: 0.3996178, 0.3382825); two waters 13 bohr apart,
  6-31+G* (diffuse), H atoms 0.4076397 and 0.4098169; all `converged = 1`. Heavy atoms of these were not finished.

### Findings of the first review

| first-review finding | 816973b | c282411 | blocks 1.7.0 |
|---|---|---|---|
| 1 blocker, far fragments counted twice (He2) | fixed | fixed (`qtaim_integrate_basins`: OK, N = 2, 2 at 34 bohr) | no |
| 2 missing attractor undetectable, false header sentence | fixed: `converged = 0` when an ascent ends on the missing maximum; sentence replaced | same; `qtaim_integrate_density_basins` finds the Li2 midpoint basin (N 1.0534843, closure 8.7e-6) | no; document that detection is sampled, above 1e-8 density and 0.5 bohr |
| 3 LiF/6-31G* tail maximum given to Li | flagged (`converged = 0`) | flagged; whole-molecule calls return QTAIM_ERR_CONVERGE (run on LiH, same mechanism); density basins give it its own basin (Li 2.0527107, F 9.9467370, tail 0.0005498, closure -2.5e-6) | no; release note |
| 4 `max_rays` does not bound the first mesh | not fixed | not fixed (He2, tol 1e-8, `max_rays` 1: 2610 rays) | no; header should say the first mesh is always evaluated in full |
| 5 NaN target attractor hang, NaN other attractor | fixed: NaN, +-inf, over 1e6 and duplicate attractors, and NaN, inf, zero or huge ray directions, give QTAIM_ERR_ARG at once. Minor, document: a direction of length 3 is accepted and gives N = 0.00589 for 0.159155 (the header asks for a unit vector) | NaN target and other: QTAIM_ERR_ARG | no |
| 6 `converged` lost in other entry points | not fixed (`qtaim_integrate_single_atom` passes NULL; `_basins_tol` returns OK) | fixed for `qtaim_integrate_basins`, `_sym`, `_flat`, `_tol`, zero-ODE names: QTAIM_ERR_CONVERGE with outputs written (LiH checked for the first and `_flat`; others read) | no. Document: `_atom_adaptive` and `_attractor_basin` return QTAIM_OK with `converged = 0` (silent if the report is NULL); `qtaim_ray_basin_integrals` reports no unresolved flag; `qtaim_basin_error` has no `converged` |
| 7 `converged` ignores radial panels and segment overflow | overflow fixed; radial panels not | same; only density basins also test `n_unconverged_panels` | no; document or one-line fix. Not seen in any `converged = 1` run printed here |
| 7 break list of 24 overflows silently (code reading) | not fixed | not fixed | no; document |
| 8 L(Omega) has no angular estimate | not fixed | not fixed | no; document |
| 9 single ray near tangency, 4e-4 e/sr | not retested | not retested | no; document |
| 10 `volume` has no estimate | not fixed | not fixed | no; document |
| 11 attractor list unchecked | duplicates rejected; a non-maximum is accepted (vacuum point: N = 0, `converged = 1`, others unchanged) | same | no |
| 12 `(n_theta + 3) / 4`, `(n_phi + 31) / 32` overflow | not fixed (huge values ran as a small mesh; still undefined behaviour) | not fixed | no; trivial fix |
| 13 no flat or Wolfram binding, version, native parity | not fixed | flat and FFI bindings, version 1.7.0, native unresolved flag present (read, not run) | no |

### Attacks on the ray probing (816973b; tol_N 5e-5, mesh 24 x 48, max_rays 400000 unless stated)

Densities marked synthetic are superposed atomic orbitals in `.wfn` files (He 6-31G, scaled copies, single diffuse
Gaussians), so the electron total is exact.

| case (synthetic) | result |
|---|---|
| He2 at 8, 34, 50, 80, 150, 500, 5000, 20000, 200000 bohr | N = 2.0000000 each, `converged = 1` |
| same with IQA at 8, 34, 150, 5000, 20000 | N = 2; E_IQA -2.855014 to -2.855338, a range of 3.2e-4 hartree (8 bohr: -2.855160), inside tol_E 3e-3 |
| diffuse He (x0.5) with compact He (x3), 4 to 40 bohr; plus a third atom off the line, 10 to 35 | closure at most 7e-7 |
| He with an added diffuse pair (exponent 0.01, 0.002, 0.0003) beside He; He beside a lone diffuse pair | closure at most 1.5e-5 |
| six He at random, and rigidly rotated and moved | 12.0000000 both |
| chains of 4 and 8 He (10 bohr spacing); atoms 0 and 5 of 12 (12 bohr) | N = 2.0000000, `converged = 1` |
| end atom of 30 He over 290 bohr (first mesh) | N = 2.0000000, `converged = 0`, 30 unresolved rays (probes exhausted: honest, conservative) |
| 12 He cages with off-centre guest: compact, diffuse, equal; all 13 atoms | closure 1e-7, -6.2e-6, 1e-7; all `converged = 1` |
| IQA, diffuse with compact (pair at 8; two atoms of the triple at 10) | pair closure under 1e-6; N within 2e-6 of the runs without IQA; one basin `converged = 0` at max_rays 1e5 |
| listed vacuum attractor at 200 and 1e6 bohr | N = 0 for it, others 2.0000000 |

Missing or displaced list entries (first mesh):

| case | N returned | `converged` |
|---|---|---|
| He2 8, 34, 500 bohr, second atom omitted | 3.1637, 2.0005, 2.0000 | 0, 0, 0 |
| He2, second attractor displaced 0.4 / 0.7 bohr | 2.0000000 / 2.0000 | 1 (correct) / 0 |
| compact third atom (x10, x30) omitted | target 2.0245, 2.0000 | 0, 0; for x30 by a single unresolved ray in each of the two basins: detection at the margin of the sampling |
| diffuse-compact triple, compact or middle atom omitted | 2.0491, 4.0687 | 0 |
| H2O, one H omitted (O basin) | 9.5861 | 0 |
| LiF, F omitted (Li basin) | 11.9995 | 0; 615 s against about 60 s for a complete list |

### Regression against f0a9f4e (real molecules, nucleus attractors)

| molecule | N old and new | `converged` old to new |
|---|---|---|
| H2O 6-31G*, 3 atoms | equal to 7 decimals, same ray counts; sequential times under load 303 s new, 322 s old | 1 to 1 |
| Na2, one atom | equal | 1 to 1 |
| LiH 6-31G* | equal | 1 to 0: real maximum at z = -4.752 bohr, rho 6.4e-6, holding 8.8e-5 e |
| LiF 6-31G* | within 4e-7 | 1 to 0: tail maximum, 5.5e-4 e |
| Li2, one atom | equal | 1 to 0: non-nuclear maximum omitted, correct |

On c282411: `qtaim_integrate_density_basins` on LiH 6-31G* gives 2.0943065, 1.9056060, 0.0000884, closure 9.6e-7, all
converged. Both headers compile as C17 (gcc, clang) and C++17 (g++, clang++) with `-Werror`; `qtaim_basin.c` passes
`-Werror=vla`; the c282411 static library built without warnings.

### Release notes wanted

- Behaviour change: LiH and LiF at 6-31G* (basis-set maxima behind Li) now report `converged = 0`, and
  `qtaim_integrate_basins*` return QTAIM_ERR_CONVERGE with results written. Use `qtaim_integrate_density_basins`.
  Callers that treat any nonzero status as no result must change (`examples/example_h2_iqa.c` ignores the status).
- A list with a missing atom can cost about ten times a complete one before reporting `converged = 0`.
- Very extended systems (the 290 bohr chain) can exhaust the 512 probes of a ray and report `converged = 0`.

### Not done

Full ctest and Wolfram tests; sanitizers; the OS-thread backend; regression on H2CO, ethane, tetrahedrane, diborane and
the heavy atoms of the water dimers (stopped unfinished for time), so how often diffuse or larger bases turn ordinary molecules into
`converged = 0` is not surveyed (water 6-31G* stays 1); a rotated copy of the cages; MSVC, icx, other systems. Scripts and logs:
`/tmp/claude-1000/s/316675546563/scratchpad/angrev2/` (not durable).

---

# First review (f0a9f4e)

Independent code and numerics review, 2026-12-04. Reviewer did not write the code.

**Verdict: not yet.** On the cases tested, populations are accurate and deterministic where the partition is right.
The library reports success for partitions that are grossly wrong (defects 1 to 3), and one statement in the public
header is false (defect 2).

Note: uncommitted edits to five files appeared in the worktree at 13:03 (not by this reviewer). Everything below is
about f0a9f4e. The release build used for the numbers gives hex-identical results on 44 ethane rays to a build from
`git archive f0a9f4e`; the later sanitizer builds are from that archive. The uncommitted edits are not reviewed. By the end of the review the branch head had moved to 816973b
("no ray claims space beyond where its owner is known"); that commit is not reviewed either.

## Defects

### Blocker

1. **Far fragments are counted twice, silently.** Without IQA (the default, and the only mode of
   `qtaim_integrate_attractor_basin`), `qtaim_ray_segments` stops probing ownership at the first probe beyond 4 bohr
   with rho < 1e-10; a ray still inside then runs to infinity, through whatever lies beyond. He...He at 34.0 bohr
   (6-31G): N = 4.000000005 for **each** atom (4 electrons in all), L = -8e-10, angular estimate 6.5e-7, QTAIM_OK,
   converged = 1. With compute_iqa = 1: 2.000000002. Single ray towards the partner: 2159.7 e/sr against 0.159155.
   Onset between R = 10 bohr (correct) and R = 12 bohr (269 e/sr). The same break is in 11083e4, so it is not new.

### Major

2. **A missing attractor is undetectable by the means the header names.** `include/QTAIM.h` says "only the sum of the
   populations shows it". The sum cannot show it: every ascent is assigned to some listed attractor, so the listed
   basins always cover space. Li2 (`tests/data/li2_rhf_def2tzvp.wfn`) with the midpoint maximum omitted:
   N = 3.000000030 for each Li, sum 6.00000006, L = -1e-8, angular estimate 3e-6, converged = 1 (tol 1e-3, first mesh;
   correct values 2.4733 and 1.0535). Closure, L(Omega) and the estimate all pass. The call also took 190 to 280 s for 3780 rays,
   several times the usual cost (loaded machine, so only indicative).
3. **Same effect with a maximum the caller is unlikely to know of.** LiF, RHF/6-31G* (spherical, generated here), has a
   basis-set density maximum at (0, 0, -7.097) bohr behind Li, rho = 3.6e-6; `qtaim_find_critical_points` does not
   report it (Multiwfn does). `qtaim_integrate_atom_adaptive` gives its 0.00055 e to Li: N(Li) = 2.0532594, estimate
   1.9e-5. With the three maxima listed: Li 2.0527107, extra basin 0.0005498; own integrator for Li 2.0527139.
   Not a cubature error, but the report cannot be read as covering it.
4. **max_rays does not bound the work.** The first mesh is evaluated in full and its size grows as tol_N falls.
   Water H, tol_N = 1e-8, max_rays = 1: 84952 rays, 21 min on one loaded thread, converged = 0 (correctly). Even at
   loose tolerance the first mesh is 2600 to 3800 rays. The header says only "0: first mesh only".
5. **Non-finite attractor coordinates are accepted.** NaN in the target attractor: no return within 150 s with
   max_rays = 0 (a normal call: 8 s); the radial rule bisects to full depth on NaN. NaN in another attractor of He2:
   QTAIM_OK, N = 4.0000095 for one He, converged = 1.
6. **Non-convergence is lost in the other entry points** (read from the code; as before this branch):
   `qtaim_integrate_single_atom` passes a NULL report and `qtaim_integrate_basins_tol` copies only the radial fields,
   so a basin with converged = 0 returns QTAIM_OK with nothing saying so. The header should state that
   QTAIM_OK does not mean converged.

### Minor

7. `converged` ignores unconverged radial panels and ray-segment overflow (He...He above: 45 unconverged panels,
   converged = 1). Overflow of the 24-entry break list is dropped with no flag (code reading; not triggered).
8. L(Omega) is not controlled by the angular rule and the report has no angular estimate for it. Water O, RHF/6-31G*,
   tol_N 5e-5: L = -2.33e-5 hartree with radial_error_L 1.5e-6 and angular_error_N 1.9e-5 e; at tol 1e-6 (54071 rays,
   converged = 0) L = -7.5e-7. So it is angular discretization, 15 times the only L estimate reported. 11083e4 gives
   -3.16e-5 on the same atom (not new).
9. Single rays near tangency can be wrong by up to 4e-4 e/sr. Ethane C near direction a = (0.868975608, 0.167748370,
   -0.465555450), offsets towards (0.868975595, 0.167747511, -0.465555784): library minus own is 4.1e-4 at -1e-4 rad,
   1.6e-4 at -1e-5, 2.2e-4 at 0, -2.8e-5 at 3e-5, 2e-6 at 3e-4, below 3e-8 at 1e-3 and 1e-2 (own unchanged under
   ascent tolerance 1e-9 and 1e-10 at a). Probable cause, not proved: owners from probes at the loose tolerance 1.2e-4
   bracket the bisection. The width across is below 2e-3 rad; the length along the grazing curve was not measured. For
   a length of order 1 rad this is below 1e-6 e (an estimate).
10. `volume` has no estimate and converges slowly: LiF Li 25.206 at tol 5e-5, 25.247 at 1e-6.
11. Attractor list unchecked for duplicates or non-maxima: a duplicated target gives its copy N = 8e-7, converged = 1.
12. `(n_theta + 3) / 4` and `(n_phi + 31) / 32` overflow for values near INT32_MAX (code reading).
13. New public function has no flat or Wolfram binding (`wolfram/QTAIMC.wl`), the version stays 1.6.0, and the native
    Wolfram reference is not at parity (stated in CONVENTIONS.md).

## Numerics

References and tools: own C ray integrator (own `.wfn` reader and evaluator, step-doubling RK4 ascent, ownership
sampled every 0.02 to 0.04 bohr, Gauss-Legendre radial); Multiwfn 3.8dev rebuilt with the water-0004 patch,
`MW_HSIZE=0.03` (never the default), menu 17, 1, 1, grid, 7, 2, 1. Wavefunctions made with PySCF 2.15 (no Gaussian):
water dimer, cyclopropane, tetrahedrane, diborane (all RHF 6-31G* or 6-31G**, spherical), LiF, He2.

### Single rays, library against own, random directions

| system, atom | rays | rms difference, e/sr | above 5e-5 |
|---|---|---|---|
| cyclopropane C | 100 | 1.8e-7 | 0 |
| diborane bridging H | 100 | 1.1e-7 | 0 |
| tetrahedrane H | 100 | 1.3e-7 | 0 |
| tetrahedrane C | 100 | 6.9e-6 (own rays then started at the density maximum, not the nucleus) | 0 |
| water dimer donor O | 100 | 2.0e-5 (same) | 0 |
| water dimer hydrogen-bonded H | 80 | 4.0e-7 | 0 |
| water dimer acceptor O | 60 | 2.6e-7 | 0 |
| ethane test rays (C) | 2 | 1.1e-5 and 8e-6 from the test's values | 0 |

One-dimensional direction sweeps (160 points over 0.6 rad, the largest second differences bisected 12 times) on
ethane C, dimer hydrogen-bonded H, tetrahedrane C, diborane bridging H and cyclopropane C, about 10 to 20 great circles
each: every large step shrank under bisection as a square-root onset does, except the one of defect 9.

### Whole basins and estimate honesty (tol_N = 5e-5 unless stated)

| quantity | true error (reference) | reported angular estimate | error / estimate |
|---|---|---|---|
| ethane C, tol 1e-3 | 2.35e-5 (5.8646445) | 5.1e-4 | 0.05 |
| ethane C, tol 5e-5 (81233 rays, L = 7.2e-7) | below 1e-7 (5.8646445) | 4.7e-5 | below 0.01 |
| ethane H, tol 1e-3 | below 1e-7 (1.0451183) | 2.2e-5 | below 0.01 |
| water O, 104.52 deg | 6.8e-6 (9.166213, water-0004, itself 5e-7) | 1.9e-5 | 0.36 |
| LiF Li, three maxima | 3.2e-6 (own, 64 nodes in theta; its convergence not shown, so indicative) | 4.5e-6 | (0.7) |
| LiF Li | 3.8e-6 (library at tol 1e-6) | 1.9e-5 | 0.2 |
| water H (other geometry), tol 5e-4 | 1.5e-8 (library at tol 1e-8) | 5.8e-5 | below 0.01 |
| LiF closure | 6.3e-6 | 2.4e-5 (sum) | 0.26 |
| water dimer closure (atoms 4, 5 equal by symmetry) | 1.4e-6 | 4.7e-5 (sum) | 0.03 |

In no population with a correct partition did the error exceed angular_error_N; the largest ratio against a reference
whose accuracy is established was 0.36. L(Omega) is different (defect 8).
They are still not bounds: defects 1 to 3 give errors of 2 e, 0.53 e and 5.5e-4 e beside estimates of 6.5e-7, 3e-6
and 1.9e-5. Estimates are often unrelated to the tolerance asked: tol 1e-2, 1e-3, 2e-4 give bit-identical first-mesh
results for LiF Li. IQA energies were checked only on He...He.

### Rotation and relabelling (general rotation plus translation, new SCF)

| basin | N, reference frame | N, rotated or permuted |
|---|---|---|
| LiF Li / F | 2.0532594 / 9.9467343 | 2.0532595 / 9.9467342 |
| water dimer free donor H | 0.39961777 | 0.39961780 (rotated), 0.39961777 (permuted) |
| water dimer donor O | 9.27652106 | 9.27652106 (permuted only) |
| cyclopropane H | 0.9900034 | 0.9900029 |

The angular frame follows the molecule, so rotation mainly tests the evaluator and the frame choice. No rotated heavy
atom of a polyatomic molecule finished.

### Against Multiwfn (grid 4, step 0.03)

| basin | libqtaim | Multiwfn | difference |
|---|---|---|---|
| LiF Li | 2.0532594 | 2.0530985 | 1.6e-4 |
| dimer donor O / acceptor O | 9.2765211 / 9.2428125 | 9.2767635 / 9.2433551 | -2.4e-4 / -5.4e-4 |
| dimer H: free, bonded, acceptor's | 0.3996178 / 0.3382825 / 0.3713824 | 0.3995392 / 0.3379986 / 0.3711746 | 0.8e-4 to 2.8e-4 |
| tetrahedrane H | 0.8837976 | 0.8837197 | 7.8e-5 |
| cyclopropane H | 0.9900034 | 0.9897580 (six H span 1.8e-4) | 2.5e-4 |

The differences are comparable to Multiwfn's own change from grid 3 to grid 4 (somewhat larger for the acceptor O,
5.4e-4 against 4.0e-4, and the bonded H, 2.8e-4 against 2.3e-4). Its tetrahedrane carbons are not equal as symmetry
requires (6.094 to 6.131), so they are no reference.

Non-nuclear attractor, second case: `dilithium.wfx` (rfwb, Bader set) with three listed maxima gives N = 2.4136187 (Li)
and 1.1727655 (midpoint), closure 3e-6, L = 3.5e-7 and -9e-7.

## Build, determinism, safety

- Release build with gcc 16, no warnings; ctest 5/5 passed (2772 s on a loaded machine, two cores).
- Li2 test output: q(Li) = 0.526738, N(midpoint) = 1.053476, closure 4.3e-7, L -4.4e-7 and -4.9e-7.
- Bit-identical N, L and estimate: serial, OpenMP (2, 3, 4 threads) and OS threads (2, 4) on a first mesh (water H,
  3780 rays); serial, OpenMP 4 and OS threads 4 on a refined run (LiF Li at 1e-6, 7830 rays).
- ASan+UBSan (gcc, leak detection) clean: 44 single rays each on ethane C (including the multi-segment test rays) and
  a water-dimer H; He2 with two listed attractors; LiF Li at 1e-6 with refinement (hex-identical to release). TSan
  (OS-thread backend, 3 threads) clean on He2 only. A Li2 attractor basin under ASan did not finish in 180 s and is
  not counted. No polyatomic whole basin ran under a sanitizer.
- `QTAIM.h` compiles with `-Wall -Wextra -Wpedantic -Werror` as C17 and C++17 (gcc, clang). `qtaim_basin.c` compiles
  with clang `-Wvla -Wshadow -Werror`; no VLAs, no mutable file-scope or function-static state; callbacks and
  per-thread scratch keep it reentrant. Internal symbols are not exported.
- Not tested: MSVC, icx, macOS, BSD, Windows; the custom executor; IQA accuracy; molecules built to have nearly
  degenerate surfaces or very thin basins (only what the molecules above contain, and the LiF outer maximum); an
  independent whole-basin integrator for non-axisymmetric basins (per-ray comparison, closure and Multiwfn instead);
  closure of cyclopropane and tetrahedrane (carbon runs not finished on the loaded machine).

## Suggested repairs

1. End the tail probe only when the ray is receding from every nucleus and attractor (or always probe).
2. Flag ascents that stall on a maximum no listed attractor owns (converged = 0 or a status), and correct the header.
3. Validate finiteness and distinctness of the attractors.
4. State the real meaning of max_rays and of QTAIM_OK; carry converged into every entry point.
5. Add regression tests for items 1 and 2.

Reproduction scripts are in the session scratchpad (`/tmp/claude-1000/s/316675546563/scratchpad/ang/`), which is not
durable.
