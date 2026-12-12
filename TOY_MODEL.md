# TOY_MODEL.md: a few-parameter model density

A closed-form, time-dependent density with a handful of continuous parameters. It exists to show the kinds of
critical points, catastrophes and basins that molecular calculations show, to scan them quickly, and to test topology
searches and basin integrators against answers that are known.

**It is a model. Nothing computed from it is a molecular result.** Preset names such as `h2plus-swing`, `h3-ring` or
`h4-cage` describe an analogy of shape.

## Files

| File | Content |
|---|---|
| `toy/qtaim_toy.h`, `toy/qtaim_toy.c` | the model, analytic jets, inertia, spatial, spacetime and fold searches, gradient paths, spacetime flows, closed-form integrals, text form |
| `toy/qtaim_toy_presets.c` | named parameter sets |
| `toy/toy_scan.c` | command line: reports, type coverage, catastrophes, flows, timings, export |
| `toy/toy_testbed.c`, `toy/toy_field.h` | the model behind `qtaim_basin_field`: reference suite, random scan, reproducers |
| `toy/CMakeLists.txt` | targets; included by one `add_subdirectory(toy)` line |
| `toy/repro/` | reproducers of the findings below |
| `toy/toy_cps.c` | the model behind `qtaim_search_critical_points_source` (built where `src/qtaim_cps.c` exists) |
| `tests/test_toy.c` | CTest `stack1_toy_model` |

The module is separate from `libqtaim`: it is not in `include/QTAIM.h`, the amalgamation or the Wolfram bindings. It
is C17 with no variable-length arrays, no complex type, no allocation in the model and no mutable global state. It is
single threaded and deterministic; a scan can run independent models concurrently.

## The model

    rho(r, t) = sum_g w_g |psi_g(r, t)|^2
    psi_g     = sum_{modes k in g} exp(-i E_k t) sum_i c_ki phi_i(r - R_c(i)(t))

* Centres: charge `Z`, mass `M` (`HUGE_VAL`: clamped), mean position `R0`, optional motion
  `R(t) = R0 + amp sin(omega t + phase)`, finite-nucleus length `smooth`.
* Particle: mass `m`, charge `q`. Reduced mass `mu = m M / (m + M)`, length `a = 1 / (mu |q| Z)`, hydrogenic levels
  `-mu q^2 Z^2 / (2 n^2)`.
* Functions: Slater 1s, hydrogenic 2s and 2p, Gaussian s and p. The inverse length of a function is `scale / a`
  (Gaussian exponent `(scale / a)^2`). `smooth = b` replaces the Slater radius by `sqrt(r^2 + b^2)`.
* Modes: complex coefficients (two real arrays) with a state energy. Modes of one group add coherently; groups add
  with weights `w_g >= 0`.
* `G = (1/2m) sum w |grad psi|^2`, `K = -(1/2m) sum w Re psi* lap psi`.

Units: hbar = 1, Coulomb constant 1. With `m = 1`, `|q| = 1` these are Hartree atomic units. Only the product `|q| Z`
enters a length.

### What is exact and what is not

* **Exact:** one centre, point nucleus (`smooth = 0`), hydrogenic functions at `scale = 1` with energies
  `qtoy_level`, in any superposition: an exact solution of the one-centre Schroedinger equation with reduced mass `mu`.
  (`G` and `K` as returned use `1/m`; multiply by `m / mu` for the relative coordinate.)
* **Model only:** several centres, Gaussians, other scales, finite-nucleus smoothing, prescribed motion. These are not
  solutions. State energies, total energies, the virial theorem, the continuity equation and a conserved particle
  number mean nothing there. Motion carries no electron translation factors.
* **Exact for every parameter set,** because they are statements about the function `rho`: its critical points,
  zero-flux surfaces and basins, and `K - G = -(1/4m) lap rho`, hence `L(basin) = 0` and `int K = int G` on every
  basin. These identities test an integrator, not physics.

### Independent dimensionless parameters

With centre 0 as the unit (length `a0`, energy `mu0 q^2 Z0^2`, time its inverse), `m`, `|q|`, `Z0` and `M0` are pure
scale. What remains: positions `R_c / a0` (3N - 6 for N >= 3 non-collinear centres, 1 for two); the inverse length of
each function times `a0` (its `scale` times `mu_c Z_c / (mu0 Z0)`); `smooth / a0`; the complex coefficients (one overall phase per group is
irrelevant); weights; energy differences within a group; motion amplitudes, frequencies and phases. A nuclear mass
enters only through `mu_c` and, if chosen, the frequency `qtoy_vibration_frequency(spring, M)`.

## Build and run

    cmake -B build/cm -DCMAKE_BUILD_TYPE=Release -DQTAIM_ENABLE_WOLFRAM=OFF
    cmake --build build/cm --target toy_scan test_toy_c toy_testbed
    build/cm/toy/test_toy_c
    build/cm/toy/toy_scan list
    build/cm/toy/toy_scan report h2plus-smooth 3
    build/cm/toy/toy_scan coverage 150 1
    build/cm/toy/toy_scan showcase
    build/cm/toy/toy_scan swallowtail 20000
    build/cm/toy/toy_scan umbilic
    build/cm/toy/toy_scan flow
    build/cm/toy/toy_scan speed
    build/cm/toy/toy_testbed -j 3 -o DIR exact
    build/cm/toy/toy_testbed -j 3 -o DIR random 30 1
    build/cm/toy/toy_testbed -o DIR model 1 19     # writes random case 19 of seed 1 as a file
    build/cm/toy/toy_testbed repro DIR/case.toy
    build/cm/toy/toy_cps -j 3 -o DIR 120 1

## Searches and their limits

Spatial points: damped Newton iteration with a pseudo-inverse from centres, pair and subset centroids, a grid, and
seeds along the eigenvectors of every point found; point-nucleus cusps are classified analytically. Spacetime points:
Newton on `(grad rho, d rho/dt)`. Folds: Newton on `(grad rho, H v, |v| = 1)`, seeded where two time samples do not
correspond. Rank: entries within their roundoff bound are zeroed, the matrix is equilibrated on the larger of entry
and bound, and each eigenvalue is judged against its own bound and `rtol`.

All of this is sampled. Nothing is certified and completeness is not claimed. Degenerate sets are reported as samples
with their rank, not as points.

## Types: where each is found

Presets that show each rank-4 signature (`toy_scan showcase`):

| Type | Preset, time |
|---|---|
| (4,-4), (4,-2), (4,0) | `umbilic`, t = 0 |
| (4,+2) | `cage-minimum`, t = 0, centre |
| (4,+4), rho > 0 | `cage-minimum`, t = T/2, centre |
| (4,+4), rho = 0, isolated | `node-event`, t = 0 |
| (3,-3) smooth, (3,-1) | `h2-bond` |
| (3,+1) | `h3-ring` |
| (3,+3), rho > 0 | `h4-cage` |
| (3,+3), rho = 0, isolated | `node-point` |
| cusp maximum (separate class) | `h2plus-swing`, `hyd-1s2pz` |
| non-nuclear maximum, born and dying | `nna-birth`, `hyd-1s2pz` (exact solution) |
| folds of all three pairs | `h2plus-smooth`, `h3-ring`, `h4-cage` |
| bond path changing partner (by way of a ring point) | `path-switch` |
| elliptic umbilic, forced by three-fold symmetry | `umbilic` |
| swallowtail | `swallowtail` (parameters found by `toy_scan swallowtail`) |
| rigid rotation, spherical surfaces (controls) | `hyd-rotating`, `hyd-shells` |

## Speed

One thread, loaded machine (load average about 40): a jet with first derivatives 0.35 to 1 microsecond, with
third derivatives 0.5 to 1.4; all spatial critical points at one time 3 to 30 ms; all spacetime points of one period
0.05 to 0.6 s; the fold search of one period 0.3 to 6 s (`toy_scan speed`). A basin integration takes seconds, up to
minutes for diffuse p models.

## What cannot occur

* A zero of `rho` has rank equal to signature (it is a minimum).
* One coherent group: a zero has rank <= 2 in space and space-time (<= 1 for a real wavefunction); n groups: <= 2n.
  So an isolated spatial zero needs 2 groups (one of them complex) or more, and an isolated spacetime zero likewise.
* Stationary or rigidly rotating density: no spacetime point of rank 4.
* Two energies on fixed centres: where the oscillating part vanishes, `d2 rho/dt2 = 0`, so no (4,-4) or (4,+4) there.
* No smooth (3,-3) at the centre of an unsmoothed Slater function where the density has a cusp (it is reported as a
  cusp maximum). Smooth maxima at a centre do occur with Gaussians, and with Slater functions whose cusp terms cancel,
  as in `psi = (exp(-r) - exp(-2r)/2)/sqrt(pi)`. The searches of this model list no point in that case (known gap).
* Squares of positive combinations of unsmoothed 1s Slaters: no maximum farther than `2 / zeta_i` from every nucleus
  (there `psi` is subharmonic).
* One centre, s functions only: no isolated critical point away from the nucleus. The critical sets there are whole
  spheres, of rank 1 where `d2 rho/dr2 != 0` and of rank 0 where it vanishes too.

Rank 0 does occur, although the sampled scan counted none: in the exact superposition `(1s + 2s)/sqrt(2)` two critical
spheres merge at r = 3.859014, t = 3.177763; in `cage-minimum` with the amplitude of the second energy doubled the
Hessian at the centre vanishes at t = 4.978609, an isolated point.

## Space-time basins

A gradient flow in `(x, y, z, t)` needs a metric. `qtoy_flow4_rhs` offers `diag(1, 1, 1, c^2)` and
`diag(1, 1, 1, -c^2)` as named choices. Euclidean: a gradient system; the number of unstable directions is the number of
positive eigenvalues for every `c`, only (4,-4) points attract, basin shapes depend on `c`. Lorentzian: `rho` is not
monotonic along paths, a (4,-4) point is a saddle, eigenvalues can be complex, so
that paths can spiral; basins in the sense of QTAIM are not available.

## Integrator test bed

`toy_testbed` mirrors the attractor, capture-radius and ray-origin rules of `qtaim_integrate_attractor_basin` and calls
`qtaim_basin_cubature` with `tol_N = 1e-5`. A **flag** means: the integrator reports `converged` and the true error
exceeds `radial_error_N + angular_error_N` (plus the stated uncertainty of the reference); "beyond tolerance" means it
also exceeds the requested tolerance. The header of the integrator states that its estimates do not bound the surface
position error, so a flag within tolerance is expected behaviour of the estimate, not by itself a fault. Failing cases
are written as `.toy` files, which `toy_testbed repro` reads back. The attractor list comes from the model's own search;
a case whose spatial Poincare-Hopf sum is not 1 is marked, and its closure is not judged.

## Findings for the integrator owners (basin integrator of development commit 816973b)

816973b follows release 1.6.0 and is not itself a release. Measured with `toy_testbed` through its internal
`qtaim_basin_cubature` with `tol_N = 1e-5` per basin, copying two caller rules of `qtaim_integrate_attractor_basin`
(capture radius and ray origin; the public function takes a wavefunction and was not called). Nothing in the integrator
was changed. Everything below describes that commit; release 1.6.0 and later commits were not tested. Reproducers are in `toy/repro/`; run `toy_testbed repro FILE`. All numbers are electrons or
hartree of the model.

1. **Capture radius swallows a small non-nuclear basin; reported converged.** `toy/repro/nna-capture-radius.toy`.
   The copied radius came from the spacing of the attractors alone (clamped to 0.008..0.04 bohr). Just after a pitchfork
   the two bond points lay closer to the new maximum than that. Saddles at 0.029 bohr: N = 0.03455 against 0.02598 with a
   capture radius of a tenth of the saddle distance. Saddles at 0.0114 bohr: 0.03387 against 0.01006. Both runs said
   converged, with an estimate of about 4e-6 and closure of 2e-6 to 3e-6: closure could not see it, because the
   neighbours lost exactly what the small basin gains. With the small radius `N / sqrt(delta)` is 0.5834, 0.5809,
   0.5809 over a factor of 33 in delta, as a pitchfork requires.
2. **Ray origin on the wrong nucleus when two nuclei are within 0.3 bohr.** The copied rule took the last nucleus within
   0.3 bohr of the attractor. Pair of 1s densities scaled to separations 0.12, 0.044 and 0.012 bohr
   (`scaled-m1-q1-Z20.toy`, `scaled-m1-q1-Z54.toy`, `scaled-m206.768-q1-Z1.toy`): closure errors 0.31, 0.63 and 0.89,
   |L| up to 420, converged (in that case the report also counted 900 unconverged radial panels, which the test bed does
   not read). Such separations occur in muonic or exotic systems, not in ordinary molecules.
3. **Absolute length scales remain with the origin corrected.** Separation 0.012 bohr
   (`scaled-m206.768-q1-Z1-nearest-origin.toy`): 1.1e-2 electrons moved between the two basins, closure 1e-6,
   |L| 1.7, converged; the capture floor of 0.008 bohr exceeded half the separation. Separations 0.044 to 0.12 bohr:
   errors of 1e-5 to 2e-5 against estimates near 1e-6, consistent with the absolute lateral tolerance of 3e-7 bohr.
4. **L(basin) was not part of the convergence decision.** Radial panels were refined on L as well as N, but the angular
   rule and `converged` considered N (and E) only. In converged random cases with a confirmed attractor list (Poincare-Hopf
   sum 1): `random-1-23-gauss-sp.toy` |L| = 4.2e-4 with int G off by 6.8e-4 of 6.0; `random-1-19-gauss-s.toy` 6.8e-5;
   `random-1-17-gauss-sp.toy` 4.2e-5; `random-1-25-gauss-s.toy` 1.7e-5; radial estimates below 1e-6. Larger values
   occurred in cases whose attractor list is not confirmed (`random-1-14-gauss-sp.toy` 6.6e-4,
   `shells-node-eps0.03.toy` 2e-4); do not rely on those two alone.
5. **Estimates are not bounds.** Many closure or symmetry errors exceeded `radial + angular` estimates by small factors
   while staying within the requested tolerance, as the header at that commit allowed for surface positions.
6. **Cost near degeneracy.** Hydrogenic shells with a 2p admixture of 0.001 (a nearly degenerate sphere of maxima) do
   not converge within the ray limit, and say so, after several hundred seconds.

The random scan (30 cases, 85 basins, 53 minutes of integration: the integrator set the pace, not the density) had no
closure error beyond the requested tolerance, 5 beyond the estimate, one case reported as not converged, and 8 cases
whose attractor list the model's own search could not confirm (sum not 1).

No case was built specifically for grazing rays; the randomized and small-basin cases meet them only incidentally.

Passed: equal fractions of 2, 3 and 4 equivalent centres with and without mirror planes; rigid motions, including a
shift by thousands of bohr (the cubature frame follows the attractors, so this tests equivariance, not accuracy);
separated fragments from 8 to 100 bohr; spherical zero-flux surfaces, where the nuclear basin approaches the closed-form
ball as 0.035 eps^2 (incoherent shells) and 0.153 eps^2 (nodal sphere) down to errors near 1e-5.

## Findings for the critical-point search owners (commit 719b6ac)

719b6ac is untagged, follows release 1.6.0, and its version macros already read 1.7.0. `toy_cps` builds only on a tree that has `src/qtaim_cps.c`; it was run on an export of 719b6ac with `toy/` copied in.

`toy_cps`, `qtaim_search_critical_points_source`, default options, density floor 1e-8. Reference: the model's own
search on a 21^3 seed grid plus eigenvector seeds, and counts forced by symmetry.

* Point-nucleus Slater cusps were not listed (221 of the 227 missed points). A cusp is not a zero of the gradient, and
  the result said so (Poincare-Hopf mismatch). Reproducer: `cps-pair-slater-d1.8.toy`.
* Six smooth bond points of density 1e-8 to 2e-5 were missed in five random Gaussian s and p models; in four of those
  cases the call returned success with a sum of 1 and no flag for an unfinished search (the missing points are
  compensated in the sum, and the cases hold nodal or degenerate sets; two of the four carried the flag for zeros
  discarded below the density floor, which these points were above). Reproducers: `cps-random-1-{23,53,89,95,116}-gauss-sp.toy`,
  rerun with `toy_cps repro FILE`. Each of the six, handed back as `extra_seed_xyz`, was then listed as (3,-1) (6 of 6): at
  that commit these were misses of the seeding, not disagreements of classification. No point was missed near the folds sampled (offsets down to 1e-6 of the period),
  apart from the cusps.
