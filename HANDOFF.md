# QTAIM handoff

This file collects the project's earlier handoff notes as ten parts, merged on 2026-12-11. Current status is in [STATE.md](STATE.md), not here. Each part keeps its source text, with heading levels lowered by one and links between the former files pointed at the matching part. The files as they were before the merge are saved in `/home/ecbrown/src/.backup/QTAIM-handoffs-2026-12-11/`.

## Contents

| Part | Source | Notes |
| --- | --- | --- |
| [1. 1.11.0 campaign checkpoint](#part-1-1110-campaign-checkpoint) | `CHECKPOINT_1_11_0.md` in `QTAIM-1100` | Latest checkpoint, 2026-12-10. The 1.11.0 campaign was paused. |
| [2. Code audit and performance](#part-2-code-audit-and-performance) | `PERFORMANCE_HANDOFF.md` | Includes the 1.10.0 molecular-density baseline log. |
| [3. Science and code conformity](#part-3-science-and-code-conformity) | `SCIENCE_HANDOFF.md` | Audit at `e42b91d`, update 2026-12-03, later sections to 2026-12-10. |
| [4. Field response](#part-4-field-response) | `FIELD_RESPONSE_HANDOFF.md` | Field rung, H2+ dissociation and the publication target. |
| [5. H2+ and HD+ finite-mass response](#part-5-h2-and-hd-finite-mass-response) | `MASS_RESPONSE_HANDOFF.md` | Fixed-R study, review passed (2026-12-03); tagged-H refinement added later. |
| [6. Multicomponent QTAIM and RDMs](#part-6-multicomponent-qtaim-and-rdms) | `MULTICOMPONENT_HANDOFF.md` | Multicomponent field and RDM contract, with the natural-atom sections. |
| [7. H2+ dissociation control and the internuclear plane](#part-7-h2-dissociation-control-and-the-internuclear-plane) | `IAS_CONTROL_HANDOFF.md` | 2026-12-03 and 04, labelled not reviewed. |
| [8. IAS optimal-control audit](#part-8-ias-optimal-control-audit) | `IAS_OPTIMAL_CONTROL_HANDOFF.md` | 2026-12-03, labelled unreviewed. |
| [9. Open-atom Mori-Zwanzig](#part-9-open-atom-mori-zwanzig) | `OPEN_ATOM_MORI_ZWANZIG_HANDOFF.md` | Paused on 2026-12-03. |
| [10. Architecture and earlier checkpoints](#part-10-architecture-and-earlier-checkpoints) | previous `HANDOFF.md` | v1.4.0 architecture and earlier checkpoints, marked historical. |
| [11. Unified AIM in the chemical geometric algebra](#part-11-unified-aim-in-the-chemical-geometric-algebra) | this file, 2026-12-11 | Item 5 of 1.11.0: the maintainer's definitions; the agent's proposals, unreviewed. |

---

## Part 1: 1.11.0 campaign checkpoint

**AIM 1.11.0 campaign checkpoint**

*Copied on 2026-12-11 from `/home/ecbrown/src/QTAIM-1100/CHECKPOINT_1_11_0.md`, written on 2026-12-10 and untracked there. Its relative paths and its "main checkout" refer to that worktree.*

Checkpoint created 2026-12-10. The user paused work because of the remaining
session limit and asked to resume later. This is a pause, not a completed 1.11.0
campaign. The user says Claude and/or Gemini will join next; provide them this
file and `V111_PLAN.md` as starting context.

### Release boundary

The user clarified that **1.10.0 is the natural-atom and IAS release**. Its
release notes describe the natural-flow/Biegler–König basin integrator, explicit
ray entry points, and reviewed IAS examples. Use `RELEASE_1_10.md` as the
release record. Do not frame 1.10.0 as only an integrator release.

### 1.11.0 objective

Rerun DIRAC tests and numbered examples; export WFX files for the actual native
solver states; analyze eligible WFX files with AIM; verify and archive results
in HDF5; repair campaign blockers. Preserve the selected root, symmetry,
density kind, Hamiltonian, geometry, native checkpoint and input/output
provenance. A WFX is only called the requested state when its density is
checked against that solver state.

### Workspace and source state

- Checkout: `/home/ecbrown/src/QTAIM-1100`, branch `dev-1.11.0`.
- HEAD at checkpoint: `20c0302` (`Verify selected DIRAC CCSDG Lambda density against its native matrix`).
- Uncommitted main-checkout changes: `CMakeLists.txt`, `wolfram/QTAIMC.wl`, new `wolfram/TestQTAIMDensityBasinsFlowSym.wls`, and `V111_PLAN.md`; the new `CHECKPOINT_1_11_0.md` is also untracked. Preserve them. The code changes are an additive Wolfram FFI wrapper and focused C1-versus-MAXIMAL test, copied from `/home/ecbrown/src/QTAIM-1100-wl-bk-sym-flow`; the focused test passed there. Native Wolfram integration remains ray cubature, so do not claim WL BK parity. No commit or push was made for this work.
- `V111_PLAN.md` is the broader scientific/campaign record. `HANDOFF.md`, `SCIENCE_HANDOFF.md`, and `PERFORMANCE_HANDOFF.md` retain project-wide context.

### Replay already in flight

At the pause, a seven-object configured WFX/AIM queue was already running. It
finished naturally while this checkpoint was being written. PID `1450061` and
child PID `1450866` have exited. All seven replay jobs returned 0. No separate
post-run validation was performed, so a zero process return is not yet an
accepted archive result.

- The last live-process sample showed queue PID `1450061` and child PID
  `1450866` processing the second methane WFX, hash
  `2e8d95a4baac8ed968921e1d0164d19e51b3eb312dac1e4dc3f8f3ddf283a035`.
- Queue input:
  `/home/ecbrown/src/QTAIM-1100/build/dirac-campaign-1.11/configured-ordinary-replay-batch-3/luna-handoff-ready`.
- AIM output:
  `/home/ecbrown/src/QTAIM-1100/build/dirac-campaign-1.11/configured/wfx-aim/b6084f6dce30a237f7270289ec81ec32681fa2140888d90409bfb6311a9a1a8c/objects/`.
- It used one replay at a time with 32 AIM workers and no OMP/BLAS caps. Its
  private temporary directory is
  `/home/ecbrown/src/QTAIM-1100/build/state-identity-tmp`.
- All seven objects have `result.json`, `aim.json`, and `aim.h5` in the output
  root. Completion order and hash-named directories were H projection
  `552cbbcb0151b326ec5e13cde649a8c1304f6bd564b3397c37c2cabf4e7dc77b`
  (0.4 s), C projection
  `2ba2be5204cf2b0ddb125ec9bbc52660eeafbb5cebadec5bc32ecb6954b019c0` (0.6 s),
  first methane
  `ba5079251dd598987ff0abcbcadbcf5e49fe706f689eeca7252f9984d323fa23` (56.6 s),
  second methane
  `2e8d95a4baac8ed968921e1d0164d19e51b3eb312dac1e4dc3f8f3ddf283a035`
  (207.1 s), and X2C H/O/O
  `3b73958c650f7d233f3127edfabedc099490baee3c5c0c430a0515a9a8634efc`,
  `5164e7102746280cf21a61086e6c24aba3097ede0c4b1db82286cd62574d1c62`, and
  `3599a5ec2c404facf5ce9bd93e03d8bc36ed448e9993d12e2876de0f76ab6df8`
  (0.3/0.4/0.4 s). The topology-flagged LL methane was excluded. Inspect the
  outputs and validate each HDF5 archive before updating any coverage ledger.

### Established evidence and open gates

- Fresh numbered cases 001, 004–007, and 012–015 have verified archives. Cases
  002–003 are artificial X₂ inputs whose topology remains unresolved; 008–010
  lack recoverable exact decks; 011 still needs its selected N₂ RELCCSD density.
- The selected 4C H₂O₂ CCSDG Lambda root-1 density was checked against its
  native matrix and archived. Its 32-worker BK integration passed raw closure
  at the recorded tolerance. This is the unrelaxed Lambda density, not an
  orbital-relaxed gradient density.
- Selected native COSCI archives include 41 C/N/F roots and six O₂ roots;
  three MP2 natural-orbital states are also matrix-verified and archived.
- The LL-RHF methane WFX `54ec8fbd…13ca81` is a valid local critical-point
  diagnostic, not a completed molecular graph or accepted basin result. Its
  search finds four nonnuclear attractors, and the current bond-path tracer
  fails to terminate eight BCP trace halves at an attractor. Do not promote its
  topology as complete.
- The M05 near-axial diagnostic is in
  `build/dirac-campaign-1.11/m05-ring-diagnostic/`. A high-precision local
  unfolding found nearly rank-deficient Hessians and does not resolve global
  topology or justify a stationary-ring claim.
- Additional isolated review work is preserved under build/staging paths. The
  PBE typed-archive implementation is in
  `/home/ecbrown/src/QTAIM-1.11-ks-pbe-v3-stage`; focused tests passed, while
  full numbered capture verification awaits fresh native-output provenance.
  The Be selected-state and numbered-026 PuO₂ run plans are explicitly
  nonexecuted. Do not treat staging plans as completed results.

### Resume sequence

1. The queue has exited. Validate all seven expected AIM/HDF5 results before
   changing the ledger. Do not rerun them unless validation identifies a
   specific missing or invalid artifact.
2. Review the uncommitted Wolfram wrapper diff and its provenance before any
   commit. Keep the native-WL parity statement precise.
3. Continue from `V111_PLAN.md`, keeping configured tests separate from
   numbered examples and preserving failed/unresolved evidence.
4. Use Claude/Gemini as independent reviewers when the user brings them in.
   Ask for claim-by-claim checks against the saved source, native solver state,
   WFX, and HDF5 artifacts.

No 1.11.0 changes were committed, tagged, pushed, or published at this pause.

---

## Part 2: Code audit and performance

**QTAIM code audit and performance handoff**

*Merged on 2026-12-11 from `PERFORMANCE_HANDOFF.md` on `dev-1.11.0`.*

### Molecular density baseline for 1.10.0

The [1.10.0 development plan](V110_PLAN.md) targets WFN/WFX density,
topology, and basin analysis. The current Gaussian AO evaluator walks the
full list of primitives at each point. Basin log-density rescaling avoids
tail underflow, and its relative exponent cutoff serves that numerical
purpose. Geometry SCF already uses the screened direct J/K API. Its
integral screening operates on a different workload from evaluating a
loaded wavefunction.

[Benchmark the native density batch API](tools/bench_density_batch.py)
with a reference and a candidate Release library and the same WFN/WFX
fixtures. The harness compares density-only, gradient, and second-order
outputs on the same point lists, records individual timing samples, and
reports absolute errors and bitwise agreement. The first change limits
construction of the 1D Gaussian jets to the derivative order requested by
the evaluator. Spatial-error budgeting for distant shells is specified
in the development plan.

On the local 32-thread OpenMP Release build, a 262,148-point run on
LiH WFN, tetrahedrane WFX, and separated He₂ WFN returned bit-identical
density, gradient, Hessian, Laplacian, G and K values against 1.9.0.
For tetrahedrane the nine-sample medians went from 169 to 157 ms for
density and from 245 to 224 ms for density and gradient. Second-order
timing was 364 versus 362 ms. The light He₂ cases were mixed.
[Recorded point-batch timings](build/qtaim-1100/density-baseline/comparison-final.json)

#### Steepest-ascent basin bracketing

For a ray with one observed exit, predict a tighter crossing bracket from
two completed rays on the same meridian or the attractor bisector. If the
prediction fails, try early bisections with a looser ascent tolerance.
Confirm proposed endpoints with the existing fine ascent tolerance before
using them. Keep the coarse probes, transverse-gradient and dip searches,
and first fine midpoint. A ray with multiple observed owner changes uses
the general crossing search. Bracket history is private to each meridian
in C17 and native Wolfram Language.

On the same water WFN, using the 32-thread Release build and requested
population tolerance of \(5\times10^{-5}\) electron, wall times were
43.76 and 43.84 s before and 35.45 and 34.20 s after. Both versions used
28,676 rays. The largest observed change was \(3.0\times10^{-10}\)
electron per basin. For LiH/def2-TZVP at \(10^{-6}\), all three basins
converged, including the rear nonnuclear basin, with a maximum population
difference of \(1.5\times10^{-8}\) electron from the independently
traced meridian. These checks cover the sampled geometries. The angular
quadrature and the Gaussian evaluator each retain their own controls.
[Benchmark outputs](build/qtaim-1100/basin-brackets/)

#### OpenMP basin load balancing

Integration entry points should let a single calculation use the full CPU
allocation available to the caller. Schedule independent basins, cells, or
rays against that allocation and keep their reductions in a fixed order.
For adaptive methods, measure utilization through the last refinement
batch as well as total throughput. The density-basin API currently advances
one basin at a time. A shared work queue across basins is the next place to
look when one basin has too few independent meridians to fill the team.

Meridians vary widely in the amount of adaptive refinement they require.
OpenMP workers take the next available meridian and reuse their scratch
space. The integration still adds completed meridians in the original
index order. The separated He₂ fixture returned bit-identical complete
basin and diagnostic arrays with the serial executor and with 4 and 24
OpenMP workers. This check used the same input and convergence settings.

#### Spinor density evaluation in basin tracing

A native stack sample on the archived four-component H₂O₂ case repeatedly
landed in the log-density evaluation during basin ownership tracing. Its
242 primitives and 72 real spinor channels contain 50 percent exact zero
coefficients. The NF₃ case has 512 primitives and 136 channels with 62.5
percent exact zeros. The basin field indexes sparse orbital coefficients
once and skips the exact zero products in each log-density evaluation.
It retains the original order of every nonzero product. Fifty thousand
log densities and gradients were bit-identical before and after the
change on each input. All eleven reported quantities were also
bit-identical on twelve H₂O₂ test rays. A three-repeat ray run took about
70 seconds before and 60 seconds after under concurrent machine load.
This measures a small ray sample. Completed molecular wall times remain
to be measured.

Packing each sparse coefficient next to its AO index keeps the existing
order of the contracted sums. The production C17 A/B replay returned
bit-identical log densities and gradients across 163,456 sampled points
in four archived inputs. On four public-entry-point rays per input,
three alternating repeats gave identical status codes and all eleven
reported values. The sums of per-ray median CPU times fell from
9.02 to 7.82 seconds for H₂O₂, 6.20 to 5.71 for NF₃, and 13.14 to
10.38 for UF₆. The very short water sample took 0.163 and 0.167 seconds.
These are sampled ray timings. The original full native and
amalgamated density-basin suites both reached their 5400-second
limits under the active host load. The angular-bound test passed in
the packed build. A/B digests and times are in
`logdensity-packed-benchmark/production-result.json` and
`logdensity-packed-benchmark/production-ray-repeat-result.json`.
An end-to-end A/B of the translated water state `4256670c2dba`
returned identical complete integration records, including every
per-basin value, reported error and ray count. Raw charge closure was
\(+1.73\times10^{-7}\) electrons in both builds. Sequential wall times
on the shared host were 381 seconds for the reference and 467 for the
packed build. The point and ray speedups for sparse spinors do not
establish a speedup for this scalar water case. Both reports are in
`fresh-calibration/production-packed-water-ab/`.

#### Fine ascent on archived WFX inputs

The early DIRAC replays spent nearly all their wall time in basin
integration. The completed four-component H₂O₂ result used 43,696 rays
and took 32,716 seconds on the earlier four-thread run. Its raw
population residual was \(-2.34\times10^{-8}\) electron. A comparison
with Multiwfn and critic2 must match individual basin properties as well
as total population. Multiwfn at 0.04 bohr took 44.7 seconds on 32
threads for the reconstructed scalar density, but individual H₂O₂
populations differed by about \(1.56\times10^{-3}\) electron.

For a ray with one observed owner change, Dormand–Prince 5(4) can
propose a tighter bracket after the independent first fine midpoint.
The original fine ascent must enter a capture ball at both endpoints
before the proposed bracket is accepted. A strictly captured third
owner provides another sample for the general crossing search. An
unresolved confirmation or insufficient tightening leaves the general
search in control. The scan, path-minimum diagnostic, and re-entry search retain
their original ascent. C17 and native Wolfram Language use the same
checks. The C evaluator also keeps the four AO value and gradient
components adjacent without changing the order of accumulation for any
component. Whole-molecule calls prepare the density evaluator and the
capture balls once for the full critical-point list and reuse them at
each basin origin. [Dormand–Prince method](https://doi.org/10.1016/0771-050X(80)90013-3)

In a sampled benchmark with 20 rays per system, the guarded calculation
kept the original crossing signatures and convergence diagnostics on
all 80 rays. Every reported value matched exactly on 77 rays. The
largest population difference on the other three NF₃ rays was
\(4.6\times10^{-11}\) electron per steradian. Summed worker CPU time
fell by factors of 1.70 for H₂O₂, 1.60 for NF₃, 1.58 for UF₆, and
1.28 for pyrimidine. These times measure the ray kernel under concurrent
load. An earlier guarded UF₆ sample with the full critical-point list
matched all quantities on 12 rays. A complete guarded water test also
matched all three basin populations, \(G\), \(K\), \(L\), ray counts, and
the raw closure exactly at the same \(5\times10^{-5}\)-electron tolerance.
Its two wall times were taken under different machine loads.

Two sampled H₂O₂ oxygen meridians with production predictor history
used 88 rays each and resolved all sampled crossings. Their rays took
2.38 million and 2.30 million log-density gradient calls. Strict
ownership checks accounted for 57–59% of those evaluations. Proposals
and the looser bracket searches accounted for most of the remainder.

Time both the ray sample and the full calculation. For the latter,
archive the library hash, worker allocation, critical-point list, raw
populations, dipoles, kinetic and Lagrangian terms, and convergence
reports. The retired legacy DIRAC processes lacked per-batch
integration telemetry. Fresh replays report CPU time and work in
flight even while the completed-item count is stationary.

A separate experimental build used adaptive Dormand–Prince steps for
fine owner checks while retaining the historical path-minimum scan and
fallback. It completed all four H₂O₂ basins in 2736.6 seconds at the
requested \(5\times10^{-5}\)-electron tolerance. All four basin reports
converged. The raw residual was \(-2.15\times10^{-8}\) electron. That
run had up to 32 workers sharing the machine with other jobs. The
timing describes the complete replay on that allocation. The
experimental build and the guarded library are distinct.

The research outward-descent pilot determined the same four H₂O₂ basin
populations to within \(3.79\times10^{-5}\) electron per basin of that
fresh ray replay. The four descent integrations took 513.5 seconds
with concurrent jobs on the same machine. The raw population residual
was \(-9.32\times10^{-5}\) electron. Launch spheres and their orientation
were chosen near the bond critical points, and the angular cubature
resolved directions toward the saddle. The target here was the charge
estimate only. The output keeps the dipole and kinetic-form estimates,
including raw \(L=K-G\) on the reconstructed real spinor channels.
The sampled launches and finite density cutoff characterize this
research run. Check coverage and convergence on other WFX inputs
before using the method for the full corpus.

A sufficient covering condition for the outward coordinates is a ball
strictly inside the basin, with strictly inward gradient ascent on its
boundary and with that boundary above the density cutoff. Every point in
the basin outside the ball eventually enters it under ascent, since its
ascent trajectory converges to the attractor in the ball. An ascent
trajectory can enter only once, by the strict inward condition. Reversing
the trajectory then gives exactly one launch point on the sphere. Along
normalized descent \(d\rho/ds=-|\nabla\rho|\), so a stream meets the
cutoff at most once. One way to certify a launch ball is to enclose a
unique stationary maximum and prove the Hessian of \(\rho\) is negative
definite throughout the ball. For a sphere centered at a computed center
\(c\), a uniform \(D^2\rho\preceq-\lambda I\) gives
\[
\mathbf n\cdot\nabla\rho(c+\beta\mathbf n)
=\mathbf n\cdot\nabla\rho(c)+\int_0^\beta
  \mathbf n^T D^2\rho(c+s\mathbf n)\mathbf n\,ds
\leq |\nabla\rho(c)|-\beta\lambda .
\]
If this is negative, ascent remains in the ball. Bounded gradient ascent
accumulates only at stationary points, so uniqueness makes the ball lie
inside the stated basin. The current pilot checks transversality by
sampling and omits a uniform Hessian bound.

For nonnegative density, bound the charge in the cutoff sublevel set by
\(\rho_c\operatorname{vol}(B)+\int_{B^c}\rho\), with \(B\) a box that
contains all primitive centers. For each orbital, the triangle
inequality in \(L^2(B^c)\) gives
\(\|\psi_i\|\le\sum_\mu |c_{i\mu}|\|g_\mu\|\) after expanding the
contractions. Bound each exterior primitive integral by the sum of its
three separable slab integrals. After scaling to unit exponent, write
\(M_k(s)=\int_s^\infty t^k e^{-t^2}\,dt\). For \(k\ge2\), integrating
by parts with \(u=t^{k-1}\), \(dv=t e^{-t^2}\,dt\),
\(du=(k-1)t^{k-2}\,dt\), and \(v=-e^{-t^2}/2\) gives
\[
M_k(s)=\left[-\frac12t^{k-1}e^{-t^2}\right]_s^\infty
       +\frac{k-1}{2}M_{k-2}(s).
\]
The two starting moments are \(\sqrt{\pi}\operatorname{erfc}(s)/2\)
and \(e^{-s^2}/2\). Summing the orbital bounds with their occupations
and bounding separate core terms in absolute value gives the second
term. At \(\rho_c=10^{-10}\), numerical evaluations of these analytic
bounds give omitted charges of at most \(5.38\times10^{-7}\) for H₂O₂,
\(1.50\times10^{-6}\) for NF₃, \(6.37\times10^{-6}\) for UF₆, and
\(1.10\times10^{-6}\) electrons for pyrimidine after rounding up.
These are bounds on charge missed by the density cutoff.
The full-basin error also depends on angular quadrature and launch
coverage. The WFX digests and separate box terms are in the calibration
artifact `natural-pilot/wfx-cutoff-mass-bound.json`. The reproducible
research driver is in `rfwb` commit `8b10e31`.

Recalibration starts from the archived wavefunctions. The staged inputs
contain 47 distinct DIRAC densities from 48 exports, 28 Dalton WFX
files, and four distinct OpenMolcas WFX files. The two NF₃ DIRAC exports
have identical spinor reconstruction arrays. Check fresh results by
matching basins to attractors and refining the requested observables
per basin. Compare independent methods on the same density and report
raw residuals and all coverage flags.

For the pyrimidine radical-cation WFX from the Dalton vibrational
example, the primitive basis is closed under reflection in the molecular
plane and a perpendicular plane. For each of the 104 canonical orbitals,
the signed permutation of the primitive basis gives
\(\phi_i(Qx)=p_i\phi_i(x)\) with \(p_i=\pm1\). The archived state 1-RDM
has zero entries between opposite parities. Substitution into
\(\rho(x)=\sum_{ij}\gamma_{ij}\phi_i(x)\phi_j(x)\) therefore gives
\(\rho(Qx)=\rho(x)\) for either reflection. The gradient flow carries
each basin into the corresponding reflected basin. The experimental
quadrature uses half of the launch sphere for the molecular plane
reflection and seven representatives for the ten basins. Scalar
integrals carry across the reflection and dipoles transform as
vectors. Keep the wavefunction digest, primitive and orbital checks,
and state 1-RDM check with every projected result. The first nitrogen
basin gave 8.337841290899 electrons on the hemisphere and 8.337841561626
on the full sphere. The difference was \(2.71\times10^{-7}\) electrons.
The runs took 75.17 and 160.72 wall seconds on a shared host. The two
kinetic integrals changed by at most \(4.11\times10^{-7}\) hartree, and
the omitted normal dipole component was \(-5.31\times10^{-7}\) electron
bohr in the full-sphere calculation. Each angular charge estimate was
below \(5\times10^{-5}\) electrons.

The projected pyrimidine run finished all ten basins in 1458 wall
seconds, with a raw population residual of \(-4.50\times10^{-4}\)
electrons. The sum of the angular charge estimates was
\(4.12\times10^{-4}\) electrons. For a carbon basin, rotating the polar
chart by 117.51 degrees and tightening its charge target from
\(5\times10^{-5}\) to \(2.5\times10^{-5}\) changed the integrated
population by \(-2.09\times10^{-6}\) electrons. Matched Multiwfn grids
at 0.04 and 0.025 bohr differed from the first descent result on that
carbon by \(2.17\times10^{-3}\) and \(1.60\times10^{-3}\) electrons.
Across all matched basins the largest differences were
\(2.35\times10^{-3}\) and \(2.63\times10^{-3}\) electrons. These
comparisons use raw populations matched by the positions of the
attractors. Critic2 at 100 radial by 150 angular Gauss–Legendre points
matched all ten basin populations within \(6.76\times10^{-4}\)
electrons in 2207 wall seconds on the same archived state. Its raw
population residual was \(-2.30\times10^{-4}\) electrons. Its largest
magnitude of a basin Laplacian integral was \(3.43\times10^{-2}\).
The run data and the external transcript digests are in
`natural-pilot/pyrimidine-fresh-comparison.json`.

The OpenMolcas archived one-electron WFX at an internuclear distance of
37.79 bohr has density 0.297902 at one nucleus and
\(1.48\times10^{-104}\) at the other. The search found one maximum at
its default floor and at floors of \(10^{-14}\) and \(10^{-20}\), with
zero flags. The whole-basin API reported the missing nuclear attractor.
Calling the explicit-attractor API on the listed maximum integrated
one electron with a raw residual of \(-6.74\times10^{-14}\) electron.
Keep the missing-nucleus flag as a statement of the resolved topology.
The narrower result and floor sweep are in
`fresh-calibration/openmolcas-localized-one-attractor.json`.

An exact-kernel experiment reused one-dimensional Gaussian jets with
identical centers, exponents, axis and powers. Every tested AO jet
matched bit for bit. Reuse accelerated AO construction, and its estimated
effect on the full density Hessian for NF₃ and UF₆ was only about 3%.
Packing the nonzero orbital coefficients, then vectorizing across the
AO derivative components while retaining each sum's coefficient order,
gave full density, gradient, Hessian, and kinetic evaluations 2.78 times
as fast for H₂O₂, 3.28 for NF₃, 4.83 for UF₆, and 1.69 for pyrimidine
on the host CPU. The 16,409 sampled points agreed bit for bit with the
original evaluator built with the same CPU and contraction flags.
The point benchmark was single-process CPU time. It omits adaptive
angular decisions and thread scheduling. Data are in
`natural-pilot/ao-jet-reuse-verification.json` and
`natural-pilot/ao-projection-reuse-verification.json`.

The packed projection preserved all values, angular errors, and stream
counts on the full NF₃ nitrogen basin. CPU time fell from 6714 to 2159
seconds and wall time from 1058 to 632 seconds on the shared host.
The four-basin descent completed at a raw population residual of
\(-3.58\times10^{-6}\) electrons. The Multiwfn 0.04-bohr grid still
differs from the descent nitrogen population by \(1.28\times10^{-3}\)
electrons. The same-state comparison therefore separates convergence
of the integrators from throughput.

#### Positive-density cage endpoints in outward descent

The old UF₆ exterior calculation required every stream to cross the
density cutoff of \(10^{-10}\). Direct traces showed that some streams
end within \(1.5\times10^{-9}\) bohr of a cage minimum at density
\(5.42\times10^{-8}\). In one direction sample, 12 of 18 exterior
streams reached the 12,000-step attempt limit. This termination rule
also failed on sampled fluorine directions. A smoother positive
normalization of the descent field reduced work per failed stream, and
still required a second endpoint condition.

In a ball with a uniform Hessian bound \(H_\rho\succeq\lambda I\)
and centre \(c\), write \(x=c+rn\) on the sphere. Then
\[
 n\cdot\nabla\rho(x)
 =n\cdot\nabla\rho(c)+\int_0^r n^T H_\rho(c+sn)n\,ds
 \ge -\lVert\nabla\rho(c)\rVert+\lambda r.
\]
If the last expression is positive, downhill trajectories entering the
ball stay inside it. In the unnormalized descent parameter,
\(\dot x=-\nabla\rho\) and \(\dot J=-(\Delta\rho)J\).
A uniform \(\Delta\rho\ge\kappa>0\) therefore gives
\(J(s)\le J(0)e^{-\kappa s}\). Integrating the exponential gives a
remaining tube volume of at most \(J(0)/\kappa\). To use that bound
from the normalized field \(-\nabla\rho/(|\nabla\rho|+\varepsilon\rho)\),
first multiply its transported Jacobian by
\(|\nabla\rho|+\varepsilon\rho\). Multiply the resulting volume bound
by the supremum of the absolute value of each integrand in the ball.

The UF₆ research prototype encloses each finite-Gaussian orbital and
its derivatives by interval arithmetic. It verified the inward
condition and positive Hessian on balls around all 16 cage points.
For the exterior basin, all 1568 streams completed in the initial
angular mesh, including 1344 streams that reached a cage. After
setup, integration took 10.65 seconds on the shared host. The first
fluorine basin finished in 90.7 seconds with 3136 streams and zero
failures. Its embedded angular charge error was
\(1.97\times10^{-5}\) electrons.

The whole certified union contains at most
\(1.86\times10^{-18}\) electrons for the MPFR prototype's chosen
radii, using the ball volumes and enclosed densities. A trajectory
that enters a certified ball can omit at most the part of that
union it subsequently crosses. This geometric bound avoids using
the numerically transported Jacobian. The portable C17 research
runner uses circumscribed cube volumes and a bounded exponential
evaluation. Its own UF₆ exterior replay certified 16 balls, reported
a union bound of \(3.55\times10^{-18}\) electrons, and reproduced the
1568-stream pass in 12.0 seconds after setup. Its Gaussian controls
distinguish a minimum from a saddle. An MPFR cross-check on 7509
arguments tested the portable exponential enclosure. Entry uses
the numerical trajectory; its state error is estimated separately.

The first exterior mesh estimated a population of
\(3.43\times10^{-7}\) electrons with embedded angular error
\(3.54\times10^{-9}\) electrons. At 256 patches, the same chart
gave \(6.57\times10^{-7}\) electrons with estimated error
\(8.97\times10^{-8}\) electrons and still zero stream failures.
The preliminary embedded estimate missed angular structure. The
global omitted-cutoff bound at \(10^{-10}\) also exceeds the
exterior population. Treat cross-chart agreement and the cutoff
as separate checks before using that population. Certificates,
traces, and experimental drivers are under
`natural-pilot/flow-probe/` in the run directory.

Two 320-patch exterior charts gave \(6.06\times10^{-7}\) and
\(4.86\times10^{-7}\) electrons. Both exhausted the angular budget
with zero failed streams. The directional audit locates a dominant
sampled peak in a panel whose streams split between a cage and the
cutoff. Retracing at ODE tolerances \(5\times10^{-11}\) and
\(5\times10^{-13}\) preserves the peak, and lowering the density
cutoff from \(10^{-10}\) to \(10^{-12}\) changes its directional
contribution by about 0.14%. At the tightest ODE tolerance, a
\(10^{-6}\) shift in the polar chart parameter lowers the contribution
from \(3.01\times10^{-2}\) to \(7.77\times10^{-4}\) and changes the
destination from the density cutoff to a cage. This is angular
structure in the sampled flow across an endpoint transition.
The results are in `natural-pilot/flow-probe/angular-audit/`.

At the same meridian, bisection brackets the change of destination
within \(1.53\times10^{-11}\) in the polar chart coordinate. On a
local window of half-width \(2\times10^{-6}\), segmented Gauss
quadrature gives \(5.0010\times10^{-8}\) electrons per unit azimuth
for the sampled part outside the inner strip. Four- and eight-point
rules on the same panels differ by \(6.1\times10^{-14}\) there.
The 128-point uniform midpoint rule gives \(3.6716\times10^{-8}\)
on the same window and misses part of the peak. Two nearby meridians
reproduce the segmented estimate within \(9\times10^{-11}\).
These are local slice integrals. The excluded strip of half-width
\(9.77\times10^{-10}\), the rest of the sphere and the density cutoff
still require separate treatment. The sampled trajectories do not
isolate an asymptotic exponent from a particular stationary point.
Across the sampled 0.08-radian azimuth window, six- and twelve-point
rules integrate the same truncated part to \(4.01789\times10^{-9}\)
and \(4.01487\times10^{-9}\) electrons. The omitted inner strip and
the remaining azimuths still require separate treatment. See
`natural-pilot/flow-probe/angular-audit/uf6-rank2-sampled-band.json`.

The reconstructed UF₆ spinor expansion has 424 occupied-basis
primitives and 166 nonzero weighted real channels. Under each of the
eight coordinate sign operations, its weighted channels match the
original channels up to permutation and individual channel signs,
before and after overlap normalization. For such an operation \(Q\),
the contraction
\(\rho(x)=\sum_j w_j u_j(x)^2\) and the scalar contractions
\(\sum_j w_j|\nabla u_j|^2\) and \(\sum_j w_j u_j\Delta u_j\)
are invariant. This proof applies to those scalar fields and their
basin integrals. The three axes retain distinct results. General
Cartesian axis permutations failed the exact channel test.

The spinor replay's \(10^{-7}\)-bohr matching tolerance gives a
unique action of those eight operations on all 21 searched UF₆
attractors and their moment origins. There are eight basin orbits.
Seven representatives lie in at least one fixed plane. The eighth
represents all eight exterior attractors and uses the full launch
sphere. All 21 launch spheres passed the sampled transversality and
density-floor checks. The group checks are in
`uf6-reconstructed-reflection-audit.json` and the replay records
are under `fresh-calibration/outward-spinor-orbits/`.

For the archived four-component O₂ state `f3902e30b1ed`, computing
one representative and reflecting its partner used 3920 streams
versus 7840 for the two full spheres. The largest population change
was \(2.63\times10^{-10}\) electrons per basin, the largest change
in either kinetic integral \(8.86\times10^{-10}\) hartree, and the
largest change in longitudinal dipole \(1.18\times10^{-9}\)
electron bohr. The raw charge residual was \(-4.06\times10^{-8}\)
electrons. Basin integration took 19.6 seconds on the shared host
versus 54.7 seconds for the earlier full-sphere calculation. These
timings are for the archived O₂ replay and include the difference
in numerical stream evolution between the two drivers.

Using all individual coordinate mirrors that fix a representative
narrows the UF₆ plan to one octant, six quarter spheres, and one
full exterior launch sphere. Twelve spherical Gaussian controls
cover the three quarter-sphere orientations and both signs of all
octant poles. Their maximum scalar integral error was
\(8.46\times10^{-12}\) in atomic units. All four earlier full- and
half-sphere controls reproduced bit for bit. The archived O₂
quarter-sphere replay used 2352 streams, compared with 3920 for the
hemisphere runner and 7840 across the two full spheres. Every
population agreed with the full-sphere result within
\(4.3\times10^{-10}\) electrons. The UF₆ central octant completed
with zero failed streams and population \(1.8553966178\times10^{-4}\)
electrons, within \(7.2\times10^{-12}\) electrons of the earlier
full sphere. The remaining UF₆ orbits and their independent
angular checks are still open. See
`natural-pilot/outward-reflection-sector-verification.json` and
`fresh-calibration/outward-spinor-sectors/`.

The archived neutral UF₆ export `9eb4d8eb417e` has 86 explicit
electrons. Its input uses the ECP60MDF uranium potential and the WFX
carries no restored core density. The six axial nonnuclear maxima
lie 0.58589851 bohr from U, with density about 6.40966 electrons/bohr³.
Eight exterior maxima, near the cube corners with coordinate
magnitudes 6.26045 bohr, have densities near
\(6.12\times10^{-8}\) electrons/bohr³. Independent Multiwfn grid
analysis of the same density resolves these groups. These are
observations about the explicit-electron density of that model.
A matched-geometry 146-electron X2C SCF comparison using the
DIRAC tutorial's all-electron Dyall v2z basis is under
`fresh-calibration/uf6-all-electron-control/`. This is a test of
survival across the ECP and all-electron models. The model change
also changes the basis.

The independent atomic-start SCF for that comparison converged
to \(-28636.591729930500\) hartree and exported an all-electron
146-electron WFX. Its nuclei match the archived geometry within
\(2.7\times10^{-9}\) bohr. On the six axial windows from
0.40 to 0.75 bohr and eight diagonal windows from 9.8 to
12.0 bohr the sampled radial gradient is strictly negative.
None of the 14 original ECP maxima persists at its location in
this control. Starting Newton at the six inner ECP maxima leads
to bond-type saddles about 1.57 bohr away. Refinement from each
exterior seed fails to converge. The independently reconstructed
DIRAC density agrees with the C density at all 14 seed positions
within \(7.3\times10^{-16}\) relative. This is a matched-model
comparison at the specified geometry and basis. The full
all-electron critical-point search used a 24-bohr box margin and a
density floor of \(10^{-12}\) electrons per cubic bohr. It returned
seven nuclear attractors and six U–F bond critical points, with no
additional critical points, Euler sum 1 and zero failed local tests.
See `fresh-calibration/uf6-all-electron-atomic-start/archive-maxima-control.json`
and `fresh-calibration/uf6-all-electron-atomic-start/topology-24/topology.json`.

#### Difficult OpenMolcas and low-rank topology examples

For the OpenMolcas state `87f675aec9e3`, the first carbon basin
exhausted the old angular mesh with zero failed streams, population
5.71493620 electrons, and estimated angular charge error
\(6.04\times10^{-3}\) electrons. Rotating its chart, changing the
chart saddle, and refining the two polar caps gave population
5.70785334 electrons with estimated angular charge error
\(4.97\times10^{-5}\) and zero failed streams. The earlier population
moved by \(7.08\times10^{-3}\) electrons, so the old mesh is unsuitable
for a population claim on this basin. The second carbon basin and
an independent whole-state result remain open. See
`fresh-calibration/outward-refinement-isolated/`.

An instrumented topology replay recorded the rank-two candidates
behind the warnings on the Dalton exports `0ba821146d82`,
`a4c1357088f4`, and `333754ae9f84`, and the DIRAC export
`7f9d3a33438c`. In each run, candidates at many azimuths have
the same cylindrical radius and axial coordinate to the shown
precision. The first two states give radius 1.15787030 bohr and
\(z=-6.01971110\) bohr. The other two give
\((r,z)=(3.22488769,3.92045674)\) and
\((4.87981366,5.87205388)\) bohr. These observations are consistent
with a stationary circle in each state. They provide a concrete
target for an axial symmetry proof and classification of the
normal Hessian. The original warnings are retained. See
`fresh-calibration/degenerate-topology-audit/`.

Exact rational Gaussian-product coefficients verify continuous axial
rotation for the two LiH exports `0ba821146d82` and `a4c1357088f4`.
The generator \(x\partial_y-y\partial_x\) vanishes termwise after
grouping equal Gaussian factors in both the density and \(G\).
The Laplacian identity then gives the same invariance for \(K\).
The corresponding test left nonzero polynomial coefficients for the
other Dalton and DIRAC cases, so the reduction was applied only to
these LiH exports.

The meridional interval check encloses a strictly convex disc of
radius \(10^{-4}\) bohr at the LiH circle. The outward derivative of
the density on its boundary is at least \(8.14\times10^{-12}\)
in atomic units. Rotating the disc yields a trapped torus with a
charge bound of \(1.81\times10^{-14}\) electrons. The axial outward
driver completed both basins of both exports with zero failed streams.
At the tighter tolerance it used 672 streams per export, with
125 trapped endings in the Li basin. The whole-space population
calculated analytically from the Gaussian expansion is 4 to within
\(4\times10^{-15}\) electrons. The tight replay's raw population
residual of \(-3.80\times10^{-5}\) electrons exceeds the summed
angular estimates of \(3.04\times10^{-6}\). Lowering the density
cutoff to \(10^{-14}\) and reversing the polar charts gives the same
residual to \(1.3\times10^{-9}\) electrons. Halving the launch radii
changes the residual to \(-2.95\times10^{-5}\) electrons. The
verified torus resolves trajectory termination. Angular and launch
dependence remain open, and these results are outside the accepted
archive recalibration count. See `fresh-calibration/outward-axial-torus/`,
`outward-axial-radius-control/`, and `outward-axial-tail-control/`
within the calibration directory.

For `0ba821146d82`, tightening only the angular target from
\(5\times10^{-6}\) to \(10^{-9}\) electrons reduced the raw
closure residual to \(-3.44\times10^{-8}\) electrons at the same
\(2\times10^{-9}\) trajectory tolerance and \(10^{-14}\) density
cutoff. Tightening only the trajectory tolerance to
\(2\times10^{-11}\) left the coarse-angular residual at
\(-3.80\times10^{-5}\) electrons. With both refinements, the two
launch radii agree within \(9.92\times10^{-8}\) electrons per
basin and give raw residuals \(-7.58\times10^{-8}\) and
\(+2.34\times10^{-8}\) electrons. The residuals exceed the
embedded estimates and the cutoff and torus bounds. The large
earlier discrepancy was predominantly angular, concentrated in
the Li basin. Experiment reports are under
`fresh-calibration/outward-axial-{angular,step,resolution}-control/`
and `fresh-calibration/outward-axial-resolution-small-sphere/`.
The other LiH export, `a4c1357088f4`, gives the same populations at
both tested launch radii to the precision recorded in the JSON.
Both inputs have completed replays, with raw residuals larger than
the embedded estimates. The archive index also records five new
explicit-attractor controls, two with a missing positive-nucleus
attractor and three with only one positive nucleus. Whole-density
integration under the one-attractor assumption checks normalization
and leaves the topology question open.

The same endpoint failure reproduced on the Dalton HNO state whose
WFX digest starts with `27f4507e1fd6`. The cutoff-only replay failed
all 3920 streams in its active first-basin mesh. The cage-aware replay
completed all four basins with zero failures after independently
verifying three cage neighborhoods. The first basin took 68.7 seconds
after setup. The four populations sum to 13.999659718 electrons
without closure adjustment, a residual of \(-3.40\times10^{-4}\)
electrons. Its magnitude exceeds the summed embedded angular errors
of \(1.57\times10^{-4}\) electrons. The calculation is archived under
`fresh-calibration/outward-cage-retry/`.

For the related HNO state `da6d1e02cfde`, the explicit cage-aware
pilot still exhausted its step budget on two of 96 probe directions.
Both ended about \(0.017\)–\(0.019\) bohr from the same certified
minimum, whose smallest Hessian eigenvalue is
\(5.54\times10^{-11}\) and whose largest is
\(3.54\times10^{-7}\). The transported log-Jacobians were already
below \(-31000\). An experimental backward-Euler position solver
with step doubling advanced both directions into the certified
ball, giving 96 completed streams. The 94 directions completed by
both solvers kept the same endpoint classes and charge integrands
bit for bit. A later full-basin mesh still found failed directions,
all of which bypassed the spatial trigger for the implicit phase.
In the first four such records, the endpoint was 0.24–1.74 bohr
from the closest minimum and the density remained within 0.63%
of that minimum. These streams had log-Jacobians below \(-30000\).
The trace supports following the flat trough before using the
certified cage, with geometry advancement and omitted quantities
judged separately. Probe outputs are in the angular audit directory.

The second-order TR-BDF2 prototype uses the density trigger, accepts
only decreasing transported log-Jacobians in that phase, and keeps
the certified endpoint requirement. On all 13 recorded trouble
directions, it reached a cage at both \(2\times10^{-8}\) and
\(2\times10^{-10}\) ODE tolerances. The maximum step counts were
1426 and 3062. The 26 targeted runs took 7.1 CPU seconds in aggregate
on the shared host. The earlier first-order candidate had used over
1246 CPU seconds with that set still unfinished when it was retired.
These times are for the targeted directions. Whole-state angular
convergence is a separate test.

The fixed density window also excluded streams close to a ring
critical point at density \(8.15\times10^{-9}\), about 2.2% above
the cage density. The research option `--stiff-cage-flow` instead
switches when the transported Jacobian is numerically zero and still
shrinking. It resumes the explicit method from the last accepted
state if the implicit phase stalls or a cutoff crossing needs to
be located. This option completed 86 targeted integrations across
43 directions and two step tolerances, including those that the
density window excluded. All four exact Gaussian controls reproduced
their previous values with the new library when using the existing
explicit entry point.

The first whole state, `da6d1e02cfde`, subsequently completed all
four basins with zero failed streams in 963.5 seconds over the basin
integrations on the shared host. The raw charge residual was
\(-1.70\times10^{-3}\) electrons, compared with
\(1.55\times10^{-4}\) summed embedded angular estimates and an
omitted-cutoff bound of \(3.27\times10^{-6}\) electrons. Endpoint
completion and the accuracy of the angular integration remain
separate. Its angular refinement is under
`fresh-calibration/outward-hno-angular-refinement/`.

The HNO exports `da6d1e02cfde` and `da9834bfe17f` align under a
rotation and translation to within \(6.7\times10^{-16}\) bohr in
nuclear geometry. Their two shallow cage points differ by up to
0.00841 bohr after alignment. The matched fields therefore merit
separate integration records. See
`fresh-calibration/rotated-hno-jet-comparison.json`.

The four-attractor full-sphere replay of `da9834bfe17f` completed
without failed streams and gave raw charge residual
\(-1.69837\times10^{-3}\) electrons. The archived 55 orbitals and
selected 1-RDM preserve reflection in its \(x=0\) plane. The first
hemisphere basin differed by \(8.74\times10^{-6}\) electrons from
its full-sphere counterpart, inside both embedded charge estimates.
It reported zero normal dipole by symmetry and zero failed streams.
The corresponding orbital parity check for the rotated
`da6d1e02cfde` state rejects reflection in \(y=0\) on the exported
coefficients. The hemisphere report and the tighter whole-state
replay are under `fresh-calibration/outward-plane-test/` and
`fresh-calibration/outward-plane-refinement/`.

#### Translation check and closure on two Dalton water states

The two CI-unrelaxed exports `4256670c2dba` and `fe66c86b1e7e`
have the same molecular geometry after translation. The C density
agrees to \(1.03\times10^{-10}\) on 259 translated test points.
Under the same dual-pole chart and tolerances the largest per-basin
charge difference between the two exports is
\(6.28\times10^{-7}\) electrons. Each integrated charge sum is low
by about \(1.32\times10^{-4}\) electrons. The summed angular error
estimates are about \(1.45\times10^{-5}\), and the omitted-cutoff
charge bound for the first export is \(5.24\times10^{-9}\) electrons
at the \(10^{-12}\) cutoff. Translation agreement alone therefore
leaves the charge residual unexplained. An independent analytic
Gaussian-overlap calculation on the archived orbital coefficients
and selected 1-RDM gives the nominal total charges of both waters,
the relaxed water control and the HNO control to
\(3.6\times10^{-15}\) electrons. See
`fresh-calibration/archived-wfx-analytic-norm.json`,
`fresh-calibration/translated-water-jet-comparison.json`,
`outward-refinement/` and `outward-refinement-matched/`.

On `4256670c2dba`, lowering the ODE tolerance from
\(5\times10^{-9}\) to \(5\times10^{-11}\) with the same angular target
left the raw charge residual at \(-1.32\times10^{-4}\) electrons.
Changing only the azimuth offset at the original ODE and angular
tolerances reduced its magnitude to \(2.60\times10^{-5}\). Tightening
only the angular target from \(5\times10^{-6}\) to \(5\times10^{-8}\)
gave a residual of \(-5.03\times10^{-8}\), with a summed embedded
error of \(1.50\times10^{-7}\). These controls isolate the dominant
error in the coarse angular integration. The tighter outward
integration took 59.2 seconds over the three basins on the shared host.
The independent ray integration used 210.3 seconds end to end and
gave raw closure \(+1.73\times10^{-7}\). Matched basin populations
agree within \(1.11\times10^{-7}\) electrons and the largest difference
in either kinetic form was \(1.78\times10^{-7}\) hartree. Compare
`outward-refinement-isolated/` with `translated-water-ray-reference/`.

Increasing only the initial dual-pole chart from 128 patches to
512 and 2048 at the coarse tolerance left the raw residual near
\(-1.32\times10^{-4}\) in both trials. The wider starting grid
alone leaves this angular feature unresolved.

On the same scalar density, Multiwfn at 0.04 and 0.02 bohr reported
oxygen populations of 8.8256260 and 8.8256698 electrons. Critic2
Yu–Trinkle on a 260 × 300 × 270 grid reported 8.8250901. Critic2 ray
integration at the located density maxima gave 8.8207687 for
oxygen, within \(1.3\times10^{-6}\) electrons of the refined AIM
result. Its individual hydrogen results at the same radial and
angular order were 0.5822002 and 0.5805797 electrons, with a raw
three-basin residual of \(-1.65\times10^{-2}\) electrons. The
exported density has exact reflection exchanging the two H
attractors. If the three basins exhaust the density, the analytic
ten-electron norm and the Critic2 oxygen result imply
0.5896157 electrons per H. This is a separate symmetry check. The
comparison retains the direct integrated values. See
`external-critic2-translated-water/translated-water-external-comparison.json`
and `fresh-calibration/water-hydrogen-exact-exchange.json`.

At the same positive-y H maximum used by Critic2, the AIM diagnostic
found multiple resolved radial intervals in 10 of 1856 directions.
The equal-area subset has a later-segment contribution estimate of
\(6.48\times10^{-6}\) electrons. The sample demonstrates why one
radial exit per direction is insufficient for this basin. The
sample's estimated contribution is far smaller than the observed
Critic2 hydrogen discrepancy. The full list of sampled re-entries is
in `logdensity-packed-benchmark/translated-water-reentry.json`.

For the distinct STO-3G water export `0e5740dd6909`, the default
topology floor leaves a below-floor warning. At
\(10^{-12}\) electrons/bohr³, both 24- and 32-bohr search margins
give the same \((n,b,r,c)=(3,2,1,1)\), with no search flags. The
off-centre ring and cage have densities
\(3.92\times10^{-12}\) and \(3.15\times10^{-12}\), respectively.
The local classification and the two-width agreement describe
these points in the exported density. The original warning stays
in the default-floor record. The topology-only replay exposes this
check through `--rho-floor`. Reports are in
`fresh-calibration/topology-low-floor/`.
Using that topology and a separate \(10^{-14}\) integration cutoff,
the outward run completed all three basins with zero failed streams
and a raw charge residual of \(+1.07\times10^{-8}\) electrons.
The recorded basin integrations took 24.1 seconds in total.

#### The DIRAC X₂ archived topology controls

The synthetic 16-electron, \(Z=77\) per centre 4C-DC export pair gives
the same axial structure at the precision of the archive. Independent
direct-spinor density evaluation agrees with the C evaluator at the
midpoint density of \(4.90\times10^{-287}\). The midpoint has
vanishing computed gradient and signature \((3,-1)\); its density is
below the default CP-search floor. An axial scan followed by local
refinement finds six maxima and five saddles in each export, including
the midpoint and four near-nuclear maxima. Each point passes the
sampled local test. The scan does not search the whole three-dimensional
domain. A trace using a density-relative gradient threshold advances
out of the midpoint but reaches the near-nuclear off-centre maxima,
which the nucleus-only terminus interface cannot report. See
`fresh-calibration/x2-midpoint-field.json` for the brackets, the two
direct density evaluations and the baseline and experimental paths.

Both X₂ exports also pass exact coefficient-level reflection through
the midpoint plane in the normalized real spinor reconstruction.
This reflection exchanges the two nuclear positions, gives zero
normal density gradient on the plane and gives equal integrals of
the 16-electron density on either side. The resulting eight electrons
per half-space include every basin in that half-space. Separate
nuclear and nonnuclear basin populations, and the full
three-dimensional critical set, still require verification. See
`fresh-calibration/x2-spinor-reflection-audit.json`.

#### Cross-seeded water-cation topology controls

The rotated and translated nine-electron DIRAC water-cation exports
`602e1bf04017` and `95ea96151061` gave different incomplete automated
critical-point lists. With a density floor of \(10^{-12}\) and box
margins of 24 and 32 bohr, the Euler sums ranged from \(-3\) to 0.
Taking both automated lists as seed sources, mapping seeds between
coordinate frames, and reflecting about both coordinate planes gave
27 inputs per state. Refinement against each state's own density
passed all sampled local checks and found six maxima, ten bond-type
saddles, eight ring-type saddles and three minima in each state, for
Euler sum 1. Each of the three additional maxima has density below
\(4.4\times10^{-10}\) electrons/bohr³. The original search warnings
are preserved. Seed coverage changes the result on these exports.
Global completeness and basin convergence still need verification.
See `fresh-calibration/water-cation-cross-seeded-cps.json` and
`fresh-calibration/outward-water-cation-seeded/`.

In a separate per-export seeding experiment, six geometry-frame
half-axes from the centroid combined with reflections of each
export's own search candidates recovered all 27 locally checked
reference points for both orientations. The methods were combined
because either alone recovered only 25 of 27 for `602e1bf04017`.
All extra seeds were refined against the supplied density. The
probe is `fresh-calibration/water-cation-frame-seed-probe.json`.

The C search now tries those seeds when its refinements are still
finding points or the Euler sum differs from 1. It derives the
frame from the longest nuclear pair and the largest transverse
centre displacement. The directions guide seed placement and
each image is independently refined. The recovery round leaves
time for the remaining refinement rounds to check for more points.
With a \(10^{-12}\) density floor and 24- and 32-bohr margins, all
four normal-entry-point replays returned 27 locally checked points,
zero flags and Euler sum 1. The points match the cross-seeded
reference within \(2.5\times 10^{-13}\) bohr. The results are in
`fresh-calibration/topology-frame-benchmark/frame-early/`.

For the OpenMolcas export `2f85208e90b6`, both rotated carbon
charts completed with no failed streams and embedded errors below
\(5\times10^{-5}\) electrons. The eight matched basin reports
sum to 29.73875855 electrons against 30. The residual
\(-0.26124145\) electrons is roughly 880 times the summed
embedded charge estimates. Each basin record includes its source,
build digest and chart. A zero stream-failure count and small
embedded errors do not establish volume coverage on this state.
See `fresh-calibration/outward-openmolcas-assembled/`.

An independent volume integral on `2f85208e90b6` used three
scrambled Sobol samples of 65,536 points in a normalized
atom-centred Gaussian mixture. Each point was classified by
ascent to a tested capture ball with mirror guards disabled.
The raw total ranged from 29.97945317 to 29.99953409
electrons and no sample was assigned a fallback owner. The
first carbon had 6.09601–6.10057 electrons, compared with
5.87570 in the outward run. The second carbon had
5.80635–5.80797 electrons, compared with 5.78391. The
scramble range measures repeatability at this sample size.

Critic2's Yu–Trinkle grid, at 258 × 240 × 164 points, gave
30.02163745 electrons, with 11.88267892 in the two carbon
basins combined. The outward sum for that pair is
11.65960897 electrons. The coarse grid and ascent volume
estimator assign different portions to the two carbons. Both
show a much larger combined population than the outward
calculation. Critic2's bisection path encountered unbracketed
ray limits on this WFX; the Yu–Trinkle grid is the successful
independent control.

Projecting 131,072 weight-bearing volume points back by ascent
found about 0.315 electrons of exterior first-carbon charge
within \(10^{-6}\) radian of azimuth \(\pi\) in the original
launch chart. For the points in that strip the central 99.8%
weighted range of the polar cosine was 0.5236969335–0.5236969518.
The numerical projection does not resolve angular widths below
its trajectory and crossing tolerances. It shows how very
narrow launch regions can be missed by both embedded quadrature
rules even when all sampled streams finish and raw integrated
\(L(\Omega)\) is near zero. See
`fresh-calibration/openmolcas-importance-audit/coverage-comparison.json`
and `fresh-calibration/external-openmolcas-2f852/critic2-yt.out`.

The volume points compressed into the narrow first-carbon
strip are physically spread out. Their central 80% spans
about 2.27 bohr perpendicular to the molecular plane.
In the ordinary outward mesh, 79 final panels had fewer
than seven distinct polar nodes at machine precision.
A hybrid calculation retained the outward result away from
229 panels selected around the strip. It integrated the
disjoint volumes of those panels directly, using the radial
direction inside the launch sphere and the ascent crossing
direction outside it. The outward estimate in the selected
panels was 0.09696036 electrons. Two independent samples of
131,072 points gave 0.32971565 and 0.33562656 electrons in
the same panels. Substituting the measured charge in those
panels alone gives first-carbon populations of 6.10843 and
6.11434 electrons, against 6.11300 and 6.11175 for the two
direct whole-basin controls. No electron-count rescaling is
used. Closure and population tolerances on the full archive,
and convergence of the other observables in the hybrid
scheme, remain open. See
`fresh-calibration/openmolcas-importance-audit/hybrid-panel-comparison.json`.
Selecting the coarsest angular sector with the largest
volume–outward disagreement also recovers the channel.
Selection used the first scramble and verification used the
second. The outward sector contains 0.34559 electrons by
ordinary quadrature and 0.57694 electrons by the independent
volume replay. Replacing this single sector gives a first-carbon
population of 6.10702 electrons. Focusing the azimuth mesh
without replacing a sector gave 5.87569 electrons, agreeing
with the ordinary outward result. See
`fresh-calibration/openmolcas-importance-audit/hybrid-coarse-sector-comparison.json`.
For the second carbon, the same fixed 8 × 16 sector grid and
first-scramble selection found a separate discrepancy. The outward
sector gave 0.23217 electrons and the held-out volume estimate gave
0.26121. Its hybrid population is 5.81294 electrons against 5.78390
from outward quadrature. Retaining the other six basins and using
both carbon replacements gives raw totals of 29.99508 and 29.99911
electrons on the selection and held-out samples, respectively. The
raw outward total was 29.73876. The held-out residual is still
larger than the original requested charge tolerance. This combined
check does not establish the accuracy of each basin or the kinetic
integrals. See
`fresh-calibration/openmolcas-importance-audit/two-carbon-sector-replay.json`.

Multiwfn mixed-grid integration with exact boundary refinement at
0.065 bohr completed in 171 seconds on the shared host. Its raw
total, before Multiwfn's atomic-charge normalization, is 30.00018608
electrons. The two carbon populations are 6.09557926 and 5.82601851.
The grid also assigns 0.00068798 electrons to an extra attractor.
Using its reported location as a seed in the analytic WFX density
recovers the existing C–C saddle with two negative and one positive
Hessian eigenvalues and a \(3.3\times10^{-16}\) gradient norm. The
extra grid basin is not confirmed as a density attractor. The first
0.025-bohr run crashed after the scripted exit code was consumed as
an atom index at the unexpected unattributed-attractor prompt. The
prompt-aware driver preserves the extra basin for inspection and
exits after the population table. See
`fresh-calibration/external-openmolcas-2f852/`.

A repeat with the same input and executable digests, grid spacing,
mixed mode and thread count reported 64.98075242 raw electrons.
The extra grid attractor's sphere radius was 6.859 bohr in this
repeat and zero in the first. The underlying code reads a different
radial threshold variable from the one it sets for unmatched
attractors. It also reads the trust radius before assigning it when
the first eligible shell fails. An isolated reference build fixes
both initializations. The replay records trust radii and checks raw
closure when the caller specifies a tolerance. The unstable upstream
mixed-grid results are retained as diagnostics. See
`fresh-calibration/external-openmolcas-2f852/multiwfn-0.065-driver-check/run.json`
and `multiwfn-trust-radius-control/trust-radius-initialization.patch`
within the same directory.

The separate full-volume calculation also evaluates the two kinetic
forms and the dipole on the same points as the charge. For an
integrand \(f\), add the integral of \(f\) over the launch ball
to the sampled integral of \(f(\mathbf{1}_{\Omega}-\mathbf{1}_{\rm ball})\).
Every sample is traced even when it lies in the ball. A different
owner therefore contributes a signed correction. In four independent
131,072-point scrambles, all points reached a tested capture ball.
The first-carbon \(G\) ranges from 37.14698 to 37.16193 hartree with
the sphere control, against outward 37.00394. Without the control
the sampled range was 37.15293–37.24224. The first-carbon raw
\(K-G\) ranges from \(-0.00573\) to \(+0.00251\) hartree with
the control. The sampled spread remains too large for a precise
kinetic or Lagrangian claim. Sphere orders 36 and 48 differ by at
most \(7.7\times10^{-8}\) hartree in either kinetic form. See
`fresh-calibration/openmolcas-importance-audit/core-control-17.json`.

On the separate OpenMolcas export `87f675aec9e3`, Multiwfn's
0.065-bohr mixed grid gave a raw 30.00014414 electrons. Its extra
grid attractor was assigned 0.29358870 electrons. All 125 point
refinements from a 0.20-bohr cube centered on the reported cluster
position led to the existing C–C critical point, with Hessian
eigenvalues \((-0.56735,-0.35816,+0.009352)\). The raw grid charge
remains in a separate row of the comparison. See
`fresh-calibration/external-openmolcas-87f675/coarse-grid-candidate-check.json`.

##### Cartesian volume control

The pilot integrates along Cartesian columns. It classifies finite
line probes by ascent to the listed capture balls, refines observed
ownership changes, and leaves the final crossing brackets out of
the assigned sum. Tensor quadrature in the transverse directions
integrates the resulting line values. Dipoles and both kinetic
forms are integrated on the same line intervals as charge. A
two-centre fixture of equal s Gaussians splits at the perpendicular
bisector. Both the crossing and parallel-column orientations
agreed with its exact per-basin charge and kinetic integrals to
within \(2.6\times10^{-8}\) in atomic units. The largest
unassigned charge was \(8.2\times10^{-10}\) electrons. See
`fresh-calibration/openmolcas-importance-audit/cartesian-gaussian-check.json`.

The exterior Gaussian moments bound the charge beyond the 7-bohr
padded box for `2f85208e90b6` by \(7.73\times10^{-8}\) electrons.
The corresponding bounds on absolute omitted \(G\) and \(K\) are
\(2.70\times10^{-7}\) and \(4.95\times10^{-7}\) hartree. These
estimates use triangle bounds on each orbital and its derivatives,
with ordinary double-precision Gaussian moments. A whole-box
separable contraction of the same tensor quadrature gives a charge
residual of \(+0.0248730\) electrons at transverse order two,
\(+1.82\times10^{-6}\) at order six, and \(-6.75\times10^{-9}\)
at order ten, for columns along \(x\). Those residuals measure the
smooth quadrature over the box. They do not test each basin or
exclude unseen crossings between line probes. Both half spaces are
integrated because the exact orbital-parity check failed on the
two OpenMolcas exports. See
`fresh-calibration/openmolcas-importance-audit/2f852-cartesian-mesh-calibration.json`.

In the physical sub-box spanning the previously compressed part of
the C–C region, the first Cartesian replay assigns 1.75332 and
1.57142 electrons to the two carbon basins. A further
\(2.91\times10^{-7}\) electrons fell in unresolved intervals,
and the raw sub-box quadrature is 3.32473 electrons. The two
independent volume samples gave 1.75590–1.75643 and
1.55130–1.56354 electrons in the same box. The initial Cartesian
comparison is sensitive to the transverse mesh, especially for
the second carbon. These are sub-box results. See
`fresh-calibration/openmolcas-importance-audit/cartesian-local-x2.json`
and `cartesian-local-sobol-comparison.json` in that directory.

The isolated Multiwfn build with the two trust-radius initializations
reproduced the 30.00018608-electron total and the zero radius for the
extra basin. Its two carbon populations were 6.09557937 and 5.82601855
electrons, with 0.00068794 in the separate grid basin. Critic2's
refined Yu–Trinkle grid of 386 × 360 × 246 points returned
30.0002486 electrons and carbon populations of 5.92519470 and
5.96431290. Charge closure agrees at this scale. The carbon split
does not. The Critic2 transcript records nine warnings about missing
atomic reference density data. This run integrates the explicit WFX
density grid. Keep both populations and the program-specific diagnostics
in the comparison. See `fresh-calibration/external-openmolcas-2f852/`.
The 0.025-bohr Multiwfn replay finished after 2,925 seconds with
30.00022442 raw electrons. Its extra grid basin grew to 0.04478624
electrons as the first carbon basin decreased to 6.05113164. The
first-carbon-plus-extra sum is 6.09591789 electrons. All 125 analytic
refinements near the finer grid candidate again locate the existing
C–C saddle. Preserve the separate populations in the comparison.
See `fine-grid-candidate-check.json` in the same directory.

##### Direct growth of the C–C interatomic surface

The local chart starts in the negative Hessian eigenspace of the C–C
saddle. Ascent supplies the independent test of which carbon owns either
side. Descent along the surface gives it as a graph \(x(r,\theta)\)
over the transverse plane. Use \(\log r\) as the integration variable
while the inward radial component of \(\nabla\rho\) stays negative.
Resample the angular coordinates after each radial step because the
original equally spaced launches bunch as they move away from the
saddle. On both OpenMolcas states all 1,024 initial trajectories
reached projected radius 3.5 bohr. Independent ascents at
\(\pm10^{-6}\) bohr identified the two carbons on all 294 sampled
pairs per state for the smaller launch ring. For the remeshed chart,
the larger resolution reduced the maximum sampled normalized
\(\lvert\nabla\rho\cdot n\rvert/\lvert\nabla\rho\rvert\)
from \(1.14\times10^{-4}\) to \(1.06\times10^{-5}\).

On the same Cartesian sub-box at transverse orders two, four and
six, splitting each column at the chart reproduces the separate
ownership-trace integral to within \(1.5\times10^{-7}\) electrons per
carbon and \(1.1\times10^{-7}\) hartree in either kinetic form.
The trace assigns about \(3\times10^{-7}\) electrons to unresolved
bracket intervals. At order six the chart gives 1.74615717 and
1.56558451 electrons, respectively. For the finer chart at that
order, construction and integration took 33.8 seconds, compared with
1,224 seconds for repeating the ownership trace along every column.
These shared-host times apply to the same sub-box and quadrature
order. The two chart resolutions differ by less than
\(1.1\times10^{-9}\) electrons at fixed transverse order. The
tracked kernel reproduced its earlier build bit for bit with one
and 32 OpenMP workers and returned the exact plane in a Gaussian
test. Extending the method requires locating and intersecting the
other interatomic surfaces and covering chart boundaries. See
`fresh-calibration/openmolcas-importance-audit/2f852-ias-chart-integral-512-513-5e-05.json`
and `cartesian-local-x6.json` in the same directory.

The Cartesian runner can also use a chart only to propose a shorter
crossing bracket. It independently traces the two new endpoints
before accepting them. Competing or rejected predictions use the
ordinary bracket. On the fourth-order sub-box replay it accepted
all 10,080 proposed brackets, reduced ownership probes from
360,737 to 209,456, and reduced wall time from 620.1 to 188.8
seconds, including 5.1 seconds to build the charts. Both carbon
populations changed by less than \(6\times10^{-9}\) electrons.
The kernel returns the exact Gaussian plane along any of the three
coordinate axes. A deliberately displaced proposed plane was
rejected on every test column and returned the same integrals
as the direct fallback. See
`fresh-calibration/openmolcas-importance-audit/cartesian-local-x4-atlas.json`
and `cartesian-graph-bracket-validation.json` in that directory.

The two completed whole-box Cartesian baselines give raw assigned
totals of 30.02487242 and 30.01664562 electrons at transverse order
two. The separate smooth-field tensor calculation explains those
total errors to within the measured unassigned intervals, about
\(6\times10^{-7}\) electrons. A smooth partition of unity reduces the
cross-axis primary-carbon difference only to 0.01536 electrons.
Whole-molecule accuracy still needs angular and ownership
refinement even after accounting for smooth-field quadrature error.

The chart-assisted whole-box replays preserve the order-two results
while shortening the ownership pass. Along x, 6,960 columns and
1,578,985 probes took 1,049.9 s, versus 1,996.6 s for the direct
pass, a 1.90-fold speedup. Along y, 7,760 columns and 1,555,612
probes took 1,072.3 s, versus 1,866.8 s, a 1.74-fold speedup.
Across the seven per-basin channels the largest absolute change was
below 1.72e-8 in the reported atomic units. The assigned totals
changed by 5.57e-8 electrons. The smooth whole-box quadrature
defects remained +0.0248730 and +0.0166462 electrons, so this chart
shortens surface bracketing but does not repair the under-resolved
transverse quadrature. The
x atlas completed all four saddle charts; only three of seven
y charts reached the six-bohr radius. These runs do not establish
that same-owner intervals hide no unprobed crossings. See
`fresh-calibration/openmolcas-importance-audit/cartesian-x2-atlas.json`
and `cartesian-y2-atlas.json` in that directory.

##### Weak water-cation attractors

The spherical launches on the three exterior maxima of each cation
failed the runner's 0.15 minimum sampled transverse cosine. An
ellipsoid with semiaxes proportional to the inverse square roots of
the eigenvalues of \(-H_\rho\) raises the minimum sampled cosine to
0.70–0.91. The core uses the determinant of the launch map for its
volume element. For the exterior streams, the initial flux is the
descent velocity dotted into the corresponding cofactor-transformed
area vector. Five independent representative integrations used
6,272 streams apiece with zero stream failures. The second lateral
basin on `95ea96151061` is related by exact coefficient-level
reflection. The individual exterior estimates are still sensitive
to the launch radius and the shape of the chart.

Along exact ascent the density increases toward the attractor.
Every point in these three basins therefore has density at most
the largest of their maxima, \(4.39\times10^{-10}\) electrons per
cubic bohr. For their union, multiply that density by the
7.5-bohr padded box volume and add the analytic exterior tail
bound. The resulting upper estimate is \(2.04\times10^{-6}\)
electrons for either state. The three primary basins are short
of the total by \(7.78\times10^{-5}\) and \(8.11\times10^{-5}\)
electrons. The omitted exterior basins cannot account for that
deficit. Both upper estimates and the raw ellipsoid replays are in
`fresh-calibration/openmolcas-importance-audit/ellipsoid-*.json`.

The independent Cartesian replay of DIRAC cation `95ea96151061`
along y gives 8.98750384 assigned electrons in the 7.5-bohr padded
box, with 3.24e-8 electrons unassigned and a whole-box quadrature
total of 8.98750387 against 9 electrons. The charge deficit therefore
comes from the coarse order-two transverse quadrature at this
resolution, not from the unresolved intervals or the bounded weak
basins. The two IAS charts stop at radius 0.987 bohr and cover 684 of
2,640 columns; their per-basin values are not yet converged. See
`fresh-calibration/openmolcas-importance-audit/water-95ea96-cartesian-y2-atlas.json`.

A smooth tensor sweep on the same DIRAC cation box reduces the total
charge residual from -0.0124961 electrons at transverse order two to
1.22e-5 at order four, 6.02e-8 at order six, and -4.21e-8 at orders
20–24. The analytic whole-box exterior bound is 1.32e-7 electrons.
This confirms that the order-two total deficit is a quadrature error.
At outer order 24 with inner order eight, the integrated G and K
values are 56.4231968 and 56.4162872 hartree, respectively. Their
0.00691-hartree mismatch is far above the exterior bounds, so the
kinetic integrals are not yet validated. Raising the inner order on
the y columns to 12, 16, 20, and 24 reduces G-K to 1.86e-4,
4.73e-6, 2.85e-7, and 1.84e-7 hartree. The order-24 charge
residual remains -3.51e-8 electrons, within the tail bound. This
whole-space result identifies a cusp-sensitive inner quadrature
requirement; it does not establish per-basin convergence. See
`fresh-calibration/openmolcas-importance-audit/water-95ea96-tensor-order-sweep.json`
and `water-95ea96-tensor-order-sweep-high.json`, plus
`water-95ea96-inner-order-sweep.json`.

The full per-basin Cartesian y replay completed with 23,760 columns,
93 candidate marks per column, transverse order six, and inner order
20. It took 1,931.6 seconds wall time. The raw assigned total was
9.000000037684 electrons, with an unassigned in-box population of
3.23e-8 electrons; the smooth whole-box quadrature gave
9.000000069970 electrons. The nuclear basin populations were
8.745724487 for O and 0.127137740 for each H. The three listed outer
maxima together contribute only about 7.0e-8 electrons. Relative to
the outward-flow result, each H basin is higher by 3.856e-5 electrons
and O by 3.95e-6; this accounts for the outward result's 8.1e-5
electron deficit. The discrepancy is in the primary basin estimates,
not the omitted outer maxima.

This is a strong charge and population cross-check, not a certified
atomic split: the replay recorded 11,310 unresolved same-owner
intervals, and each of its two saddle charts covered 6,110 of 23,760
columns before stopping at radius 0.987 bohr. Its oxygen K-G is still
0.0407 hartree, so the kinetic and Lagrangian results are not
converged. The raw result is in
`fresh-calibration/openmolcas-importance-audit/water-95ea96-cartesian-y2-order6-inner20.json`.

##### BK natural-flow default and explicit ray fallback (2026-12-09)

Biegler–König natural-flow coordinates are now the official whole-molecule
basin integrator on `dev-1.10.0`. The basin remains the density-gradient
basin; the beta sphere and reverse-gradient trajectories parameterize its
exterior, and the flow Jacobian supplies the volume element. The public
default entry points are `qtaim_integrate_density_basins()` and
`qtaim_integrate_attractor_basin()`. Their flat forms use the same path.
`src/qtaim_basin_flow.c` is linked into shared, static, and amalgamated
builds, and its `_flow` API exposes raw BK results directly.

The default wrapper retries a molecule with the former saddle-limited ray
cubature when BK reports an unconverged basin and the critical-point search
has Euler count 1 without a Poincaré–Hopf mismatch, truncation, or source
failure. It preserves other search diagnostics, including degenerate zeros
and density at the search-box face. A successful retry carries
`QTAIM_DBAS_FLOW_FALLBACK`; the explicit `_flow` API never falls back. The
compatibility methods are named `_ray`. BK-only results retain raw
populations, moments, G, K, and L; fields that path does not compute are NaN.
Neither path forces electron-count closure.

The first built-in H2+ calculation used the 32-thread OpenMP context at R = 2
bohr. It found two nuclear maxima, Euler count 1, and two converged BK basins:
N = 0.500010417415 electrons each, raw total 1.000020834831 electrons, and
closure residual +2.083e-5 electrons. The initial direct `_flow` run took
0.196 seconds. The embedded
N error estimate was 9.541e-5 electrons per basin at requested tolerance
2e-4; this is an angular estimate, not an independent accuracy certificate.
Using the same default call and tolerance, OpenMP configured for all 32 local
workers took 0.197145 seconds wall and 3.772096 seconds aggregate CPU; the
serial backend took 1.467413 seconds wall and 1.465110 seconds CPU. The raw
basin populations, sum, closure residual, and embedded errors were identical
between the two calls. This is a controlled first timing pair, not a broad
scaling benchmark.
On the existing Li2 and H2O tests, BK returned the established populations
within their current tolerances.

The near-pitchfork three-Gaussian controls expose a singular angular chart
near a highly anisotropic bond saddle. Astra's independent review measured a
transverse-to-axial curvature ratio of about 903 and traced the divergence of
the angular-weighted flow integrand toward the axis. Increasing patch count
does not resolve that chart economically. The default now detects a broad
population of failed streams and falls back explicitly. For
`toy_nna_0.0003.wfn`, the fallback returned (0.772780863601, 0.772780863601,
0.0100627599064) electrons, matching the independent cylindrical Gaussian
reference (0.772786743037, 0.772786743037, 0.010051354188) within test
tolerances. `toy_nna_0.002.wfn` also took the flagged fallback and returned
the central population 0.0259758723526 electrons. These model densities have
occupation sum 3 but integrate to about 1.55562484 electrons; their raw
closure residual is therefore retained and is not a basin-integration defect.

For LiF RHF/6-31G**, the search returns three attractors with Euler count 1
and warning flags 68 (`DEGENERATE_POINTS | DENSITY_AT_BOX`). The BK beta-sphere
launch checks pass, but some outward streams approach a degenerate ring of
density minima near R = 2.06687, z = -2.33912 bohr, and others approach the
small tail attractor's stationary cage. Both densities remain above the
1e-12 cutoff, so the streams cannot complete the flow chart. The integrator
now marks a trajectory unresolved once its flow speed becomes negligible
above cutoff, allowing the default wrapper to retry with the ray method while
preserving the search warnings. The flagged retry returned N = 2.05271374441,
9.94673608053, and 0.000549831897 electrons, with raw closure residual
-3.43e-7 electrons. This is the archived ray result, not a claim that the
native BK chart resolves the degenerate stationary set.

For LiF, the three reported basins are two nuclear basins and one basin
centered at a separately listed non-nuclear rank-three maximum. It is a
non-nuclear AIM atom for this supplied WFN. Search flags 68 record other
rank-deficient stationary points and density on the sampled search-box face;
they do not demote this maximum. Independent searches at box margins/floors
12 bohr/1e-10, 20/1e-12, and 30/1e-14 remove the density-at-box flag (68 to 4)
without changing the NNA coordinates, Hessian, critical-point counts, or
Euler count. Its maximum Hessian eigenvalue in the local check is
-1.59649e-7; it passes the sampled contraction check. The residual flag 4 is
for other rank-deficient zeros that are excluded from the list. This supports
the NNA as a basin of the supplied density; exhaustive topology and basis or
physical robustness remain separate questions. The BK failure is separate:
reverse-flow streams approach stationary sets above the density cutoff, so
the flow chart remains incomplete and the default uses the explicitly flagged
ray result.

The terminal sets are now identified. In LiF, status-8 streams reach an
inner stationary ring at cylindrical (R,z) = (2.0668737,-2.33911865) bohr,
an outer ring at (8.4103609,-1.90776032) bohr, or an axial cage at z =
-5.21722651 bohr. Their densities are 1.2405973e-5, 6.80828e-9, and
2.08654e-7, all above the 1e-12 cutoff. The rings have positive normal
curvatures and numerically zero azimuthal curvature. Ordinary step-size
adaptation cannot carry these trajectories through an attracting stationary
set; the flow chart needs a trapping-tube treatment there.

The beta-core radial integral now uses embedded GK15/G7 quadrature. It starts
with seven geometric panels, bisects the panel with the largest scaled error,
and repeats until the radial target is met or the exposed panel budget is
exhausted. `max_radial_panels` defaults to 1024 and can be set from 7 to 8192;
exhaustion returns unconverged. The public BK result carries separate radial,
angular, and combined embedded estimates. The aggregate radial estimate is
checked against one quarter of the requested tolerance; if needed, the radial
target is tightened and the current angular mesh is reevaluated. Non-nuclear
basins start with 32 polar by 8 azimuthal patches, after which both angular
directions refine from their embedded estimates.

This fixed LiH RHF/6-31G* tail case now converges natively at the regression's
requested 0.000005-electron tolerance, without ray fallback. The
rear non-nuclear basin is 8.84090754561e-5 electrons; its estimated radial
and angular errors are 5.44e-21 and 7.86e-7 electrons. The whole-molecule
closure residual is -2.94076619e-5 electrons. The result agrees with the
independent ray reference near 8.841e-5 electrons and with Astra's separate
polar-grid and reversed-chart checks. The LiF run still takes the flagged
fallback, with the same archived three-basin populations and raw closure.
These cases validate this update on the sampled densities; they do not certify
all NNA angular charts, beta-sphere coverage, trajectory error, or cutoff
tails. The complete `test_density_basins_c` regression passed on the configured
32-worker context. LiH/def2-TZVP, with its smaller 1.712e-5-electron NNA,
passed through the explicitly flagged ray fallback; native BK convergence for
that diffuse case remains open.

A direct LiH/def2-TZVP `_flow` diagnostic at tolerance 2e-6, 4096 angular
patches, and 1024 radial panels passed all sampled launch checks but returned
`QTAIM_ERR_CONVERGE`. It had 5,600 failed streams out of 10,976 for each
nuclear basin and 5,207 out of 12,544 for the non-nuclear basin. The radial
error estimates were tiny; the angular estimates and failed trajectories
dominated. The early stop at 128 or 256 patches is the broad-failure guard,
not radial-panel exhaustion. Astra's 24-direction meridional check traced
all 16 tested directions from each attractor into the same isolated axial
cage at z = -8.152694 bohr and cylindrical radius 1.0154065e-9 bohr. Its
density is 1.015 times the cutoff; its Hessian eigenvalues are about
(4.18e-11, 4.18e-11, 1.71e-7), a stiffness ratio near 4,100. Those streams
exhausted the trace limit with log-Jacobians from -20,000 to -26,000. The
fallback remains necessary for this density with the present chart. The NNA
is still a basin of the supplied WFN; BK has not integrated its full region.

Historical research runs remain useful as timing and failure records, not as
validation of the new library path. On H2O2, the outward pilot took 513.5
seconds and had raw charge residual -9.32e-5 electrons; the earlier ray replay
took 2,736.6 seconds and had residual -2.15e-8 electrons. On DIRAC water
cation `95ea96151061`, the three primary basins sum to about 8.9999189
electrons, a deficit of about 8.1e-5 electrons. Three weak outer maxima have
launch spheres that fail the sampled outward-gradient check. The recorded
density-tail bound does not bound angular or launch-coverage error.

The independent runs do not yet certify the basin split. Critic2's
Yu–Trinkle grid gave total populations 9.00876698 and 8.99973353 electrons
on the 386 × 360 × 246 and 473 × 546 × 501 grids, respectively. Its
oxygen population moved from 8.79366672 to 8.75397810; each hydrogen
moved from 0.10755013 to 0.12287771. Multiwfn's 0.025-bohr grid gave a
total of 8.99998168, with oxygen 8.76258066 and hydrogens 0.11871920 and
0.11868183. These are not matched, converged basin references. The
high-order Cartesian replay closes the whole-box charge to 9.00000004
electrons and assigns only about 7.0e-8 electrons to the three outer
maxima, but its per-basin split is not certified: it retains 11,310
unresolved same-owner intervals and incomplete saddle charts.

##### Biegler–König natural-coordinate delivery checklist

**Implemented as the 1.10.0 development default**

- [x] Add the context-based C17 flow integrator, analytic density derivatives,
  adaptive angular patches, adaptive embedded GK15/G7 beta-core panels,
  radial/angular error estimates, and evolved flow Jacobian.
- [x] Route default whole-molecule and single-basin basin APIs through BK.
- [x] Keep the previous ray cubature under explicit `_ray` entry points and
  flag any default fallback in the basin report.
- [x] Build shared, static, and amalgamated targets with the new module.
- [x] Run H2+ at R = 2 bohr with all 32 local CPUs and retain the raw closure
  residual and basin error estimates.
- [x] Preserve unconverged BK-only data through the explicit `_flow` API; do
  not normalize atomic populations or force closure.
- [x] Contract BK launch and angular work for the exactly certified one-centre
  s-only spherical-density case.

**Next scientific and performance work**

- [ ] Replace the near-saddle polar chart with a singularity-resolving local
  transverse chart. Keep the explicit fallback until the native chart passes
  the independent three-Gaussian reference without it.
- [ ] Replace sampled beta-sphere preflight with a coverage certificate, or
  report a defensible upper bound for every unlaunched region. The DIRAC water
  cation has three weak outer maxima whose launch spheres fail the sample test.
- [ ] Resolve angular destination changes directly. Astra's UF6 basin-10
  review showed that an embedded angular estimate can miss substantial
  structure; bracket stream transitions and inspect the opposite polar cap
  with a tilted chart.
- [ ] Independently converge beta-core radial quadrature, flow-step tolerance,
  density cutoff, and tail contribution across difficult WFN/WFX cases; the
  API reports separate embedded radial/angular estimates and exposes finite
  budgets, but these tests do not bound trajectory and cutoff errors.
- [ ] Obtain matched per-basin references on identical WFN/WFX inputs,
  topology, symmetry, and density cutoffs. Refine Multiwfn and Critic2 until
  each population stabilizes; whole-molecule closure alone is not validation.
- [ ] Compare curved asymmetric basins, weak non-nuclear attractors, and a
  relativistic WFX for N, moments, G, K, and raw L.
- [ ] Benchmark BK and fallback paths at matched per-basin accuracy, recording
  wall and CPU time, memory, compiler, and OpenMP thread count.
- [ ] Bring JSON/HDF5 serialization, Wolfram parity, and user-facing examples
  into the 1.10.0 development stack.

The BK default is implemented and callable now. Independent per-basin
validation, difficult-saddle native charts, and external code comparisons
remain open before a release or a passed site review.

##### Exact one-centre spherical BK reduction (2026-12-10)

The native BK path now certifies a deliberately narrow spherical case: one
nucleus, every Gaussian basis term s-type and exactly co-centred there, and
every EDF term (if present) also s-type and co-centred. The nuclear attractor
and moment origin must equal that centre. This proves the scalar density and
its gradient-flow integrand are rotation invariant independent of the MO
coefficients; nuclear geometry alone is not used as evidence. The launch
preflight uses one representative direction, and the basin quadrature uses
one streamline multiplied by 4π. The dipole about the centre and the angular
estimate are zero by this exact symmetry. The branch retains the radial error
and stream failure state; it does not force charge closure.

The focused four-native-thread regression constructs a normalized one-Gaussian
He-like density (\(\alpha=0.8\), occupation 2) and checks N, G, and K against
analytic integrals truncated at the requested density cutoff. At the same
compiler settings, thread count, WFN, and tolerances, the pre-change full
angular path at `4c4f966` used 4,704 streams, 89,376 flow steps, and 64 patches;
the spherical path used 1 stream, 19 steps, and 1 reduced patch. N/G/K changed
by at most 1.8×10⁻¹⁵ in their reported units. Adding unused p basis functions
to the same density deliberately fails the conservative certificate and
retains the angular path. This is a synthetic one-centre work-count
comparison, not a molecular timing result or a certificate of topology
completeness or cutoff-tail error.

##### Whole-space Gaussian controls

Independent Gaussian moment recurrences give 30.00000000000023
and 30.00000000000034 electrons for the two scalar OpenMolcas
states. Gradient and Laplacian kinetic forms give the same total
on each state, 186.88414914553 and 186.87698317817 hartree.
For the 4C uranium export with a ghost centre, two wide searches
report the same single attractor. The Gaussian integral is
91.99999999999152 electrons against 91.99999999971598 from
explicit-attractor rays. The native contraction of the two
nonrelativistic kinetic forms on the spinor channels agrees with
the ray calculation within \(7\times10^{-10}\) hartree. This is
a whole-space control, with the one-basin interpretation conditional
on the reported topology. The analytic contraction took 0.041 s
after 405.3 s of spinor reconstruction. The recorded ray calculation
took 2,744 s including its setup. See
`fresh-calibration/whole-space-oracles/`.
Contracting the original large- and small-component WFX arrays
separately reproduced those charge and kinetic values exactly at
the displayed precision. That replay took 205 seconds including
parsing, with 0.13 seconds in the contraction.

The octahedral X₆ teaching density in [flagship-followup](FLAGSHIP_FOLLOWUP.md)
provides an analytic rank-zero control. The point evaluator returned
exactly zero gradient and Hessian at the centre at the transition.
The search previously discarded this result when the Newton system
had no step. It now reports one degenerate stationary point, and
point refinement returns rank zero with the local test unset. The
automated search still produces eight surrounding candidates that
fail their local tests at the threshold. On either side it matches
all analytic critical points in the tested cases, including all 27
at \(a=1.5001\). See
`fresh-calibration/x6-octahedral-control/verification-rank-zero.json`.

### Summit OpenMP update (2026-12-03)

`qtaim_solve_prolate_channel` now precomputes basis values at the 48×48 quadrature nodes and uses OpenMP across
independent matrix rows. Each matrix element retains the same fixed quadrature summation order. The C suite compared
the complete H₂⁺ summit result at one and 22 OpenMP threads bit for bit. A temporary end-to-end driver measured the
QED-flagged H₂⁺ call at R = 2 bohr in the current CMake build, whose compiler flags contain no optimization option.
After one warm-up call per thread count, the median of three two-call samples was 350.954 ms/call at one thread and
150.346 ms/call at 22 threads (2.33×). The individual samples were 346.829, 350.954, 363.354 ms and 161.136, 150.346,
147.969 ms, respectively. Treat this as a local baseline only; measure channel assembly and repeat end-to-end timings
with an optimized Release build and matched outputs before making broader performance claims.

The audit findings below describe the C17 implementation at baseline commit `e42b91d` on `master`; they are a historical source and mathematical review, not a description of every current code path. The dated Summit OpenMP update above records the work since that baseline. Read [AGENTS.md](AGENTS.md), [CONVENTIONS.md](CONVENTIONS.md), and [HANDOFF.md](#part-10-architecture-and-earlier-checkpoints) before changing numerical or public API contracts. The audit ran no builds or tests, and suggested speedups remain unmeasured unless explicitly stated.

### Start here

1. Fix the Hermite workspace bounds and propagate worker and solver failures. Establish a small trusted reference set before tuning the affected paths.
2. Measure an optimized, out-of-source C build by phase. Keep the native and FFI Wolfram suite as a separate parity check.
3. Measure two local wins first. Skip unused derivative and field work, then share basin setup across representative atoms.
4. Address scaling by workload. Prioritize Hermite preparation and field contraction for imported wavefunctions. Prioritize bounded J/K construction for geometry SCF.

Preserve the public C ABI, C17 portability, and fixed summation order across serial and threaded execution. Use checked heap scratch or fixed bounded workspaces under the no-VLA rule. Keep raw per-atom results and closure residuals. [Project rules](AGENTS.md#the-c-library-rules-for-code-as-it-arrives) · [Numerical conventions](CONVENTIONS.md#2-the-seven-enshrined-architectural-principles)

### Correctness blockers

#### Integral workspace and Boys accuracy

The four-center ERI kernel passes the total angular momentum of a quartet into a Hermite recurrence sized for primitive pairs. Four supported `g` primitives already exceed its storage. The raw primitive constructor also accepts explicit exponents without checking them against the separate per-axis recurrence limits. Check dimensions and size products before writing outputs. Use reusable scratch sized for the actual recurrence order, or return the existing range error at the boundary of implemented support. Keep the small dense integral path for reference comparisons. [ERI call](src/qtaim_ints_md.c#L213) · [Hermite recurrence](src/QTAIM.c#L234) · [Raw exponent import](src/qtaim_wfx.c#L319)

The Boys kernel switches to the complete-gamma asymptote at `T >= 62`. The omitted incomplete-gamma tail gives about `1.83e-12` relative error at order 16 and `1.97e-8` at order 24 at the switch itself. Order 24 is reachable by supported `i`-shell quartets once their workspace is fixed. Choose the switch by order and error target, and compare across regime boundaries against an independent high-precision reference. [Boys kernel](src/qtaim_internal.h#L142) · [Reference](https://doi.org/10.1063/5.0062444)

#### Failure handling and SCF

Density, Maxwell, and basin ray workers can return early when scratch allocation fails while the public call reports success. A skipped ray can leave a zeroed partial contribution that is then reduced. Allocate checked scratch before dispatch or aggregate reliable worker status. Check size products too. The zero-ODE grid uses wide point counts but narrows indices in its neighbor search and stencil. [Density worker](src/QTAIM.c#L1208) · [Maxwell worker](src/QTAIM.c#L1746) · [Ray worker](src/QTAIM.c#L2183) · [Grid dimensions](src/qtaim_zero_ode.c#L977) · [Neighbor indices](src/qtaim_zero_ode.c#L1191)

Geometry SCF can return a wavefunction after skipping the iterative solve on allocation failure or exhausting its iteration budget. Several integral and eigensolver return values are also ignored. Propagate errors and require a density or appropriate orbital residual in addition to the energy delta. Verify the mixed closed/open-shell path independently. Its exchange energy uses `-<D,K[Do]>/4` for the additional spin term, where the common-orbital determinant contraction requires `-<Do,K[Do]>/4`, with `D = 2 Pc + Po` and `Do = Po`. [SCF workspace and loop](src/qtaim_wfx.c#L1279) · [Energy expression](src/qtaim_wfx.c#L1304) · [Open-shell reference](https://doi.org/10.1103/RevModPhys.32.179)

#### Consistent density and numerical status

The active 2-RDM setter updates the AO 1-RDM used for Maxwell fields, while density and kinetic jets retain the original orbital coefficients and occupations. Build both representations from the same validated 1-RDM and publish the replacement only after all required preparation succeeds. A cached natural orbital factorization can preserve the fast point evaluator. Validate against direct AO contraction with a non-diagonal 1-RDM. In the exact cumulant path, propagate allocation and eigensolver failures that would otherwise silently omit modes. [RDM setter](src/QTAIM.c#L811) · [Maxwell contraction](src/QTAIM.c#L528) · [Density jets](src/QTAIM.c#L1110) · [Active mode solve](src/QTAIM.c#L944)

Keep the accuracy status of topology and basin estimates visible. The critical point code samples 27 Hessians, which does not establish a whole-box interval bound, and the search (a sampled multistart, with no completeness guarantee) lists points with a false `certified` flag and counts them in its report. Ray search can treat an unresolved boundary as unbounded. Zero-ODE ownership also falls back to the nearest attractor. Report or count these cases separately when judging performance and agreement. [Critical point calculation](src/QTAIM.c#L1378) · [Search](src/qtaim_cps.c) · [Ray boundary](src/QTAIM.c#L2123) · [Zero-ODE fallback](src/qtaim_zero_ode.c#L1241)

### Performance work by workload

| Workload | Current cost | Candidate change |
| --- | --- | --- |
| Imported wavefunctions | Hermite preparation scans a growing center list twice. With mostly distinct products, comparison count can grow as `O(P^4)` in expanded primitive terms. Even the dummy SCF basis goes through full wavefunction construction. | Build a deterministic primitive-pair-to-center index and reuse basis-dependent preparation across density updates. Keep basis-only preparation separate from Maxwell preparation. Preserve or explicitly validate center grouping behavior. [Pair enumeration](src/QTAIM.c#L466) · [Repeated lookup](src/QTAIM.c#L541) · [SCF seed](src/qtaim_wfx.c#L1230) |
| Density jets and fields | The AO loop evaluates derivative work for outputs the caller did not request. The Maxwell kernel accumulates potential and all cumulant modes even for an electric-field-only request. Dense RHF mode matrices also scale as `O(n_occ^2 n_AO^2)` and are copied during installation. | Use requested-output kernels and reuse Gaussian work by center and exponent. Preserve each retained accumulation order. Keep the exact rank-one or rank-two RHF mode factors and contract them in bounded batches. [AO jets](src/QTAIM.c#L1039) · [Field loop](src/QTAIM.c#L1637) · [RHF modes](src/QTAIM.c#L762) |
| ERIs and geometry SCF | The dense ERI tensor costs `8 n_AO^4` bytes, or 0.8 GB at 100 AOs and 12.8 GB at 200 AOs. Each Fock build scans it serially. ERI generation already uses eightfold symmetry, but the triangular loop gives the first contiguous worker ranges more quartets. | Reuse shell-pair recurrence data and schedule by quartet count. Keep the full tensor API for small reference cases. Build J/K directly in fixed-order blocks for larger jobs. Compare with screening disabled before introducing bounded Schwarz screening. [ERI worker](src/qtaim_ints_md.c#L260) · [Fock build](src/qtaim_wfx.c#L1291) · [Direct SCF reference](https://doi.org/10.1002/jcc.540100111) |
| Molecular ray basins | Attractor and quadrature setup repeats for each representative atom. A ray can start up to 31 ownership traces, followed by density and optional field work at its radial nodes. | Share attractors, quadrature, and angular directions across a basin call. Schedule independent ray blocks by index and keep the existing ordered fold. Validate unresolved boundaries and geometry assumptions before changing the search. [Boundary search](src/QTAIM.c#L2123) · [Ray evaluation](src/QTAIM.c#L2183) · [Setup and fold](src/QTAIM.c#L2255) |
| Zero-ODE basins and IQA | Becke weights use a serial `O(P A^2)` loop for `P` points and `A` atoms, recomputing shared pair distances. Grid storage is about 125 bytes per point, plus about 40 bytes per point for IQA staging. The IAS solver recomputes unchanged normal equations after rejected damping trials. | Cache atom-pair distances and parallelize independent weights. Process the original grid with its owner array to remove per-atom rescans and coordinate and weight copies. Keep each atom's existing reduction order. Cache the IAS Gram matrix and right-hand side until the Jacobian changes. [Grid allocation](src/qtaim_zero_ode.c#L977) · [Weights](src/qtaim_zero_ode.c#L1048) · [IQA staging](src/qtaim_zero_ode.c#L1278) · [IAS iterations](src/qtaim_zero_ode.c#L488) |
| Crystals | Cell integration ignores `ctx` and traces rays serially. The density kernel truncates active images at 512. Setup also repeats phase-independent Gaussian integrals at each k point. | Size image storage from checked geometry or reject unsupported input explicitly. Verify translation and inversion invariance. Then schedule indexed rays in parallel and reuse real-space integrals across the k mesh. [Image limit](src/qtaim_sym_crystal.c#L1032) · [Cell integration](src/qtaim_sym_crystal.c#L1554) · [K-point setup](src/qtaim_sym_crystal.c#L746) |
| H₂⁺/HD⁺ summit | Each call assembles four 80×80 channels on 48² nodes, about 30 million point and matrix-entry updates before eigensolves and response. Basis values are now reused across matrix rows, with OpenMP across rows and a fixed per-element quadrature order. | Benchmark channel assembly and end-to-end calls with matching outputs. Then evaluate reuse of geometry data across the four channels and improve the eigensolve path. Keep the axial Stark energy correction and independent closure validation on the correctness track. [Assembly](src/qtaim_h2p_lchem.c#L208) · [Channel calls](src/qtaim_h2p_lchem.c#L393) · [Stark energy](src/qtaim_h2p_lchem.c#L845) |

### Benchmark and acceptance criteria

The saved local CTest run took about 26 minutes. The modular and amalgamated C suites took 214 and 216 seconds, respectively. The generated Ninja compile flags lacked optimization. These are historical suite timings, not current kernel measurements. If the ignored build tree is missing, create a fresh out-of-source Release baseline. [Recorded durations, if present](build/Testing/Temporary/LastTest.log) · [Generated flags, if present](build/build.ninja)

- Record compiler, optimization and floating-point flags, BLAS tier, thread count, input size, median wall time, and peak resident memory. Use the same optimized flags between revisions. Keep unchanged floating-point semantics during the first performance comparisons.
- Separate WFX load and Hermite setup, density and Maxwell throughput, ERI and Fock builds, basin ownership, and quadrature. For crystals separate cold setup from repeated evaluation. For the summit separate channel assembly and solve from fixed-geometry response sweeps. Record kernel calls and ownership fallbacks where they explain time or accuracy.
- Use a symmetric H₂⁺ case, curved H₂O basins, a larger asymmetric imported wavefunction, high angular momentum integral fixtures, and BCC Li and LiH models. Include an off-diagonal 1-RDM, grid refinement, and short and long batches. Exercise both internal and external linear algebra at sizes that actually reach each dispatch path.
- Compare time at matched accuracy. Check per-atom `N`, `G`, `K`, and raw `L`, field or flux identities, boundary residuals, and SCF or eigensolver residuals as applicable. Total closure can hide compensating atomic errors. Use independent references for numerical accuracy and C/WL comparison for stack parity.
- Check bitwise agreement across the execution backends for the same build and algorithm. If a deliberate optimization changes grouping, compare its numerical error with an independent reference and keep its new summation order fixed across workers. Use memory safety checks for the high angular momentum and resource failure cases before relying on their timings.

---

## Part 3: Science and code conformity

**QTAIM science and code conformity handoff**

*Merged on 2026-12-11 from the main checkout's `SCIENCE_HANDOFF.md`. Its first four sections, from "Dirac, spacetime, and the chemical Lagrangian" through "Natural AIM basins and a shaped BK launch", had not been committed before.*

### Dirac, spacetime, and the chemical Lagrangian

Use the [Dirac–Maxwell roadmap](DIRAC_MAXWELL_ROADMAP.md) for the reviewed pointwise \(J^0\) surface
derivation, the moving-surface algorithm, and the evidence checklist. It records the RFwB
research worktree and distinguishes the proved identities and bounded research tests from the
remaining full molecular \(\mathcal L_{\rm chem}/\mathcal G_{\rm chem}\) calculation.

The [1.9.0 flagship cut](FLAGSHIP_CUT.md) freezes the paired Dirac-electron,
quantum-radial H₂⁺/HD⁺ replay. Its ship criteria cover the frozen model,
moving-region balances, report and independent replay. The remaining
full-action, continuum and atlas work is [flagship-followup](FLAGSHIP_FOLLOWUP.md).

### Mathematical exposition

Use Bader (1990), Chapter 8 as the model for the order of an argument. Define the functional,
domain, variation class and boundary conditions before varying it. Carry the bulk, surface and
time-endpoint terms until an explicit equation shows which term cancels or survives.
Show the intermediate algebra. For integration by parts, identify \(u\), \(dv\) or their
multidimensional counterparts, calculate the derivatives and display the boundary term. For a
completed square, show the cross term and the residual constant or operator and state any
positivity or invertibility assumption. Keep this mathematical work in the publication text.

Put optional help for the author in a separate, collapsible working note that can sit alongside the
draft. Use it for prompts, alternative approaches and editorial comments. Leave it out of the
publication source and generated site. See the [worked Dirac variation](DIRAC_MAXWELL_ROADMAP.md#variations-through-every-order).

### Transferability

**Working definition.** Register the same AIM subsystem across specified comparator
environments and follow its relaxed state and boundary. For the three-body ion, the
foundational object is a joint region in the nine particle-position coordinates, followed
over one common time. Derive its matter operators, side terms, caps, and couplings from
\(\mathcal L_{\rm chem}\) in a declared reduction and compare the same operators in
\(\mathcal G_{\rm chem}\). A specified regional observable or action response is transferable
to a stated tolerance when its registered change lies within that tolerance. Report the
change on the reference region and the contribution from the region swept by the surface.
Resolve the response by order along smooth branches. This definition compares the complete
action data at the requested level, including the field, source, and boundary conventions.
[Joint formulation](manual/transferability.adoc#sec-joint-transfer-foundation)

The locked first quantum system is field-free, nonrelativistic point-Coulomb H₂⁺/HD⁺,
with one electron and two quantum \(+1\) nuclei. Use the internal \(J=0,\ v=0\) ground
states, the quoted finite masses, and the same molecular midpoint registration. H₂⁺
uses exchange-even spatial states paired with the proton spin singlet. In HD⁺ the H
and D labels are distinguishable. The basis-refined energies are \(-0.59713906308066\)
and \(-0.59789796861036\) hartree. Independent product quadrature checks the unit joint
norm to \(1.2\times10^{-14}\) on the archived states. The refined states give sampled
electron–nucleus cusp-slope defects below \(10^{-9}\,\mathrm{bohr}^{-1}\). The local
joint saddles lie at \(R=1.936124\) and \(1.944226\) bohr, respectively, with five
Cartesian symmetry null directions and normal signs \((-,-,-,+)\). The HD⁺
mass-conormal surface tangent has \(\partial z/\partial R\simeq-9.57505\times10^{-5}\)
at that saddle. Use these local checks before continuing a global surface or a driven
history. [State verification](build/transferability-joint/state-verification.json)
· [Critical configurations](build/transferability-joint/critical-orbits.json)
· [Surface tangents](build/transferability-joint/joint-surface-tangents.json)

A first common-time check uses the field-free HT⁺ state with one percent population in
the first vibration and the rest in the ground vibration, with a declared coherent
phase. The local collinear saddle moves over one 18.44 fs period. Its separation ranges
from 1.91553 to 1.98573 bohr. The derivative from the joint Hessian continuation agrees
with centered re-solves to \(7.7\times10^{-9}\) bohr per radian of beat phase. Scope:
local time-dependent critical configurations. A moving joint dividing surface and a
regional action response require continuation and integration beyond this local track.
[HT⁺ time-dependent joint saddle](build/transferability-isotope-matrix/time_dependent_local_joint.json)

The first conditional spatial benchmark is the tagged H basin in H₂⁺ → HD⁺ at two bohr.
The tagged proton, charges
and separation stay fixed. Changing only the neighbor's nuclear mass changes the tagged
electron population by about \(-3.40872\times10^{-4}\,e\). Density response on the fixed
midplane region accounts for 43.6% and movement of the interatomic surface for 56.4%.
First order in the specified inverse-mass path accounts for 99.7%. Reproduce this observable
by conditioning the three-body state and retracing the spatial electron surface. A claim
of least relaxation requires a specified cost and a comparison of
admissible boundaries. [Definition and derivation](manual/transferability.adoc#sec-basin-response)
· [Isotope benchmark](#tagged-h-transferability-refinement)

Use [the transferability experiment](manual/transferability.adoc) for this topic. Progress reports
should identify the comparator set, the geometry and electron number held fixed, the observables
matched in the receiver, the support and strength of the compensating potential, and the energy
and changes elsewhere under that constraint. Keep equilibrium similarity and the cost of
preparing the receiving state as individually measured quantities.

The isotope study tests when transferability predicts a measurable response and how the
prediction depends on isotope, environment and observable. Hold the chemical sites and
comparison protocol fixed, then compare H, D and T. Use H→D first and treat D→T and H→T
as additional comparisons. The corresponding exchange free energies add along this
sequence when computed at the same temperature, standard state and equilibrium spin
convention. Closure tests consistency. The relevance test asks whether mapped basin
responses and local correction costs explain the size and direction of isotope preferences
across comparators, including ones excluded when choosing the observables or fitting the
correction. A small exchange free energy alone permits local redistribution and cancellation.

For a held-out ion test at two bohr, keep the left H and replace its neighbor by T. The
H₂⁺/HD⁺ expansion uses the right inverse-mass step \(t=1\) for H→D and predicts
\(\Delta N_{\mathrm H}=-4.52892\times10^{-4}\,e\) at first order for H→T
(\(t=1.33260\)). Through third order it predicts \(-4.54713\times10^{-4}\,e\).
The predictions were fixed before the direct HT⁺ solve and IAS retrace. The direct result
is \(-4.54840239\times10^{-4}\,e\), with a refined-basis spread of \(2.2\times10^{-11}\,e\).
The third-order error is \(1.27\times10^{-7}\,e\), 15.3 times smaller than the first-order
error. The rotating H/D/T holdouts each score two mixed pairs. Cubic response improves
all six predictions. The worst remaining error is \(2.27\times10^{-6}\,e\), with T
tagged and H held out. The fixed-R signed cycle HT−HD−DT is \(+2.22\times10^{-7}\,e\).
This resolves pair dependence beyond a common additive inverse-mass response.
[Direct matrix](build/transferability-isotope-matrix/matrix.json)
· [Rotating response scores](build/transferability-isotope-matrix/rotating-coupled-holdout.json)

The proposed minimal two-site test set uses H and D to calibrate, a third isotope to hold
out, and an empty option on each site. The factorial matrix has 16 ordered entries and
10 exchange orbits. Maintain one electron in the displayed matrix. The six fully occupied
orbits are molecular cations, the three singly occupied orbits are neutral atoms, and the
double-empty orbit is the free-electron threshold. For a fixed total charge of \(+1\),
read the neutral atomic edges with the companion bare nucleus included as a dissociation
channel. An isolated singly occupied \(+1\) cell has zero electrons. The vacancy fold changes
particle sector and uses exact hydrogenic energies, checked by independent radial
diagonalization. The free continuum is checked with a sequence of finite boxes.
[Matrix and vacancy derivation](manual/transferability.adoc#sec-isotope-matrix-holdout)
· [Vacancy checks](build/transferability-isotope-matrix/vacancy-holdout.json)

The two-orbital model uses exact atomic diagonal energies and one hopping fitted to
the retained mixed pair. It predicts the sign of all six held-out changes and differs
from the conditional Coulomb AIM populations by at most \(2.56\times10^{-6}\,e\).
The occupied-site changes are small because the isotope bias is small compared with
the fitted coupling. Removing the right orbital gives unit occupation at the left
site and tests a different, much larger change. [Held-out two-site model](build/transferability-isotope-matrix/two-site-model.json)

Then follow the same observables across separation for the mixed ions with the
homonuclear controls. Report where a declared tolerance is crossed, where the
linear-response error grows, and any topology change that affects the comparison.
Compare the separated-fragment populations independently of the IAS near dissociation.
[Mass-response coefficients](build/transferability-ion-exact/mass-series-N50.json)

The first test is a fixed-coordinate one-electron three-well chain. Select the donor central
AIM interval and compare it with nearby intervals of equal donor population. Change the two outer
wells together, then change just one. In both comparisons, a nearby cut beats the natural donor
cut on the population-only release cost. The differences are \(7.92\times10^{-5}\) and
\(6.74\times10^{-4}\) hartree on the 1601-node grid. The ranking persisted under both refinements.
The [tester](build/transferability-three-well/tester.py) and [numerical archive](build/transferability-three-well/results.json)
record the model, trial cuts, populations, constraint multipliers, variational energies, and
reflection checks. Run the script with a Python environment containing NumPy and SciPy.
The [exact lattice check](build/transferability-three-well/lattice-shim-spillover.json)
also shows that restoring the center population can leave different populations at the ends.

The two receivers can be tuned to equal ground-state energy with the donor and its cuts held fixed.
Tuning the symmetric wells to 1.8324 percent deeper matches the one-end 3 percent shift within
\(8.44\times10^{-13}\) hartree on the 1601-node grid. The one-sided receiver then has 0.01220 fewer
electrons in the central donor interval and a \(7.592\times10^{-4}\)-hartree larger constrained
release energy. The costs and rankings refer to the specified one-electron model and population
constraint.

The molecular comparators follow the central methylene in propane, pentane, heptane, and nonane.
The alkane sequence separates the first change of nearest neighbors from later changes at the chain
ends. An isoelectronic remote ether substitution tests a heterogeneous environment. In the
action-level extension compare complete release histories, including the work of the compensating
potential and energy flux across the moving interatomic surface. Equivalence of minimum
relaxation with the AIM boundary across these comparison classes is open.

For the later Au–Ag substitution test, set up the two reciprocal vacancy paths. On the
Au side compare the pure Au host, the same host with one Au vacancy, and that host with
Ag at the vacancy. On the Ag side compare the three reciprocal states. Use matched
periodic and electronic-state conventions and distinguish frozen-site electronic response
from relaxation of the neighbors. Compare Ag in pure Ag with Ag in Au, and Au in pure Au
with Au in Ag. The paired substitution reaction conserves both element counts and its
energy is the sum of the reciprocal substitution energies. Keep bulk reservoir terms in
each vacancy and insertion leg, and retain the site-resolved AIM response at each step.

Use [separated-atom limits and isotope cycles](manual/transferability.adoc#sec-transferability-cycles)
as a second experimental route. Record the charge and state of each asymptotic product, and
compare the local basin limits as well as the whole-molecule thermochemistry. Along the alkane
series, propane plus heptane to two pentanes and pentane plus nonane to two heptanes compare
successive chain increments. Check their energy differences before calling them isoenergetic.
An exchange between two tagged isotope sites is the difference between their isotope effects
on dissociation. Its standard Gibbs energy gives the equilibrium isotope preference, which
can be compared with the difference of mass integrals of tagged nuclear kinetic energy.

For this stage take H→D as the forward change at a tagged site. For transfer of deuterium
from environment \(B\) to \(A\), the reaction is \(A_H+B_D\to A_D+B_H\). Define
\(s_X=G^\circ(X_D)-G^\circ(X_H)\), so that \(\Delta G^\circ_{A\leftarrow B}=s_A-s_B\).
A negative value favors transfer to \(A\) in the standard-state comparison. The reverse
exchange has the opposite Gibbs energy and reciprocal equilibrium constant. Keep this signed
exchange quantity separate from the energy released when a local constraint is removed.

Use H₂ + D₂ ⇌ 2HD as the first neutral cycle. Table 3 of the
[adiabatic partition-function study](https://doi.org/10.1021/acs.jpca.1c06468) gives a forward
ground-state energy difference of \(+54.930431\ \mathrm{cm}^{-1}\) by subtraction of the three
published thresholds. The same study's tabulated internal partition functions, with
translational masses and the ground-state factor included, give \(K=3.2645\) and
\(\Delta G^\circ=-2.9511\ \mathrm{kJ\,mol^{-1}}\) at 300 K for the forward reaction.
These [reference-data calculations](build/transferability-hydrogen-cycle/published-adiabatic-equilibrium.json)
anchor the molecular benchmark. Compare the independently computed partition-function ratio
with the dissociation cycle and the
[hydrogen exchange data](https://nvlpubs.nist.gov/nistpubs/jres/041/5/v41.n05.a03.pdf#page=17)
with declared temperature, standard state, spin populations and site multiplicity. The
H₂⁺/HD⁺ comparison gives a separate ion test with charge-resolved dissociation channels and the
[fixed-R isotope baseline](#part-5-h2-and-hd-finite-mass-response). Compare each added term in the chemical
Lagrangian through both isotope legs and their difference, with a regional kinetic-energy
readout and the complement. Agreement of global differences and regional sums is a closure
check. Regional transferability is tested with the registered basin response and release cost.

For the isotope square, label the two nuclear sites. The horizontal leg substitutes D for H
at site 2 and the vertical leg substitutes at site 1. The opposite corners HH and DD are
the reactants. The other two corners HD and DH are the two labelings of the same product
species. The exchange compares the substitutions at site 2 with H or D already at site 1,
\(\Delta G^\circ_{\mathrm{ex}}=(G^\circ_{HD}-G^\circ_{HH})-(G^\circ_{DD}-G^\circ_{DH})\).
Dissociation connects each pair of corners to the common four separated atoms, \(2\mathrm H+2\mathrm D\).
Every additive isolated-atom contribution cancels in the double difference.
All four corners have the same point-charge, clamped-nuclei BO electronic curve and density
at matched geometry. A shared harmonic force constant \(k\) still gives isotope-dependent
zero-point energies \(\frac{\hbar}{2}\sqrt{k(1/m_1+1/m_2)}\). Concavity of the square root
makes two HD zero-point energies exceed the sum for HH and DD when the masses differ.
For the measured equilibrium constant, use the physical species' rovibrational sums and
nuclear-spin statistics, with a single consistent standard state. For two dissimilar chemical
environments, compare isotope substitutions within each environment before taking their
difference.

An all-particle explicitly correlated Gaussian (ECG) calculation is a route to the neutral
cycle without clamping either nucleus. Remove the center of mass, keep the two electrons and
both nuclei in the internal wavefunction, and change the nuclear masses across the isotope
square. Use each species' allowed spin and rotation sectors, and converge the double
difference of the three internal ground-state energies with consistent atomic thresholds.
The finite-temperature comparison additionally needs the populated rovibrational levels,
translational partition factors and nuclear-spin weights. To compare AIM regions, compute
the same body-fixed density for each isotope, separating the comparison at fixed internuclear
separation from the comparison after averaging over the nuclear state. Start from the
[three-particle HD⁺ perimetric and ECG cross-check](site/assets/hdp-ground-state/hdp-perimetric-ecg.json).
Published [all-particle ECG rotational calculations](https://doi.org/10.1103/PhysRevA.88.032513)
establish the diatomic method. The
[four-particle exponential calculations](https://doi.org/10.1039/D6CP01863G)
give independent isotopologue energies and leading relativistic and QED increments for
comparison. The neutral ECG transferability calculation remains a separate deliverable.

The [action existence proof](manual/transferability.adoc#sec-action-transfer-existence) gives
exact transferability for symmetry-related complete actions and a local bound under regular
symmetry breaking. The [coupled-perturbed derivation](manual/transferability.adoc#sec-coupled-perturbed-isotope)
solves the ground-state mass response on the orthogonal complement of the state, retains the
IAS displacement, and gives the mixed response of the stationary action. For an ECG basis
that includes [explicit coalescence factors](manual/transferability.adoc#sec-isotope-ecg-cusps),
differentiate the mass-dependent cusp coefficients and overlaps along the isotope path.

The [particle-count test](manual/transferability.adoc#sec-minimum-particle-counts) distinguishes
the first two-nucleus AIM graph from density topology and the first neutral isotope pair.
An exact two-particle hydrogen superposition has nonnuclear basins on an equal-time slice
and a nondegenerate critical event of its relative-coordinate density in space and time.
The three-particle H₂⁺/HD⁺ comparison already measures the change in the same tagged H basin
when its neighbor changes mass. The fourth particle opens the neutral, electron-pair rung.

### Natural AIM basins and a shaped BK launch

For a fixed scalar density, the basin of an attractor consists of the points whose
gradient-ascent paths converge to that attractor. A smooth stationary attractor belongs to
its basin by its constant path. At a nondegenerate three-dimensional bond critical point,
the local stable manifold of ascent is tangent to the two negative Hessian directions.
Following descent from nearby points on that manifold traces the surface outward. The two
unstable ascent branches form a bond path when they reach distinct attractors. Establishing
that adjacency is a separate global flow calculation. See [Bader's flow description](https://chemistry.mcmaster.ca/aim/aim_2.html).

[BasinBoundaryFlux.lean](lean/QtaimProofs/BasinBoundaryFlux.lean) proves that a tame
flow preserves the frontier of its basin. At any differentiable patch of the
frontier it gives pointwise \(\nabla J^0\cdot n=0\) for an electron-sector density.
It also gives a Morse \(J^0\) partition indexed by all peaks, including nonnuclear
maxima. [TwoCentreBoundary.lean](lean/QtaimProofs/TwoCentreBoundary.lean) identifies
both full attracting basins in the positive two-centre model as open half-spaces.
Their common frontier is exactly the stable set of the central saddle, and the
normal derivative of the model vanishes there. An actual wavefunction density
still requires a proof of the relevant topology and surface regularity.

A positive smooth radius \(R(\omega)\) about an attractor \(a\) defines a star-shaped core
with boundary \(X(\omega)=a+R(\omega)\omega\). Convexity is unnecessary. The core uses the
ordinary radial quadrature \(\int_0^{R(\omega)} h(a+r\omega)r^2\,dr\), so extra distance
in open directions can be integrated without following an ODE. The exterior calculation
uses the same reverse density-gradient paths as for a sphere. For a positively oriented
orthonormal tangent frame \(t_1,t_2\) of the unit sphere, let \(d_i=D_{t_i}R\). Then
\(D_{t_i}X=Rt_i+d_i\omega\) and
\[
(Rt_1+d_1\omega)\times(Rt_2+d_2\omega)
=R^2\omega-R(d_1t_1+d_2t_2).
\]
The launch weight per solid angle is \(v(X)\cdot(R^2\omega-R\nabla_{S^2}R)\), where
\(v=-\nabla\rho/(|\nabla\rho|+\epsilon\rho)\) is the reverse velocity used by BK.
It reduces to the existing spherical factor for constant \(R\). The launch condition
is strict inward ascent through the entire deformed surface. In particular, the test
uses the tilted normal, including the angular derivatives of \(R\).

In a smooth field, a compact core with only the intended stationary point inside and a
strictly inward ascent field on its boundary lies in the target basin. An ascent path
in the core stays there. Its density increases at rate \(|\nabla\rho|^2\), which has
finite time integral because density is bounded on the core. The gradient is uniformly
continuous along such a path, so its norm tends to zero. Every accumulation point is
therefore stationary, and uniqueness gives convergence. A point in the target basin
outside the core eventually enters by convergence, and the strict inward condition
gives exactly one crossing. These are continuum chart conditions. For a nucleus where
the smoothness assumption fails, the attraction proof requires a cusp-specific argument.

[BKNaturalFlow.lean](lean/QtaimProofs/BKNaturalFlow.lean) checks the constant-path inclusion,
the reverse-flow divergence used in BK, the sign of the launch weight, the deformed
launch determinant and the radial core determinant.
[BKChartCrossing.lean](lean/QtaimProofs/BKChartCrossing.lean) proves a unique crossing of
a continuous signed core level for an exterior basin trajectory, given that the attractor
lies inside and the trajectory stays strictly inside after it crosses.
[BKChartCrossingStrict.lean](lean/QtaimProofs/BKChartCrossingStrict.lean) derives
that last condition from the strict inward derivative on the boundary.
[BKCoreBasin.lean](lean/QtaimProofs/BKCoreBasin.lean) proves that an inward compact core
with a unique stationary point lies in that point's basin. Certifying these hypotheses
on real densities and validating the full numerical change of variables remain open.
The current BK sphere uses sampled launch checks.

One way to grow a shaped core is to lower the density level of the connected
high-density region surrounding the attractor. At a regular level its outward
normal is \(-\nabla\rho/|\nabla\rho|\), making the reverse flux strictly positive by
construction. Check that the surface still has one radius per ray, excludes other
stationary points, and retains a positive lower bound on the reverse normal speed.
A global density level can be conservative in some directions. A smooth multipole
radius can extend those directions further while satisfying the same full-surface
test. An ellipsoid is a simple first control. Implementation and timing remain open.
In a paired comparison, let the shaped core contain the certified spherical control.
Every outer trajectory then starts at or beyond its spherical crossing along the
same reverse flow. Compare wall time, density derivative evaluations and basin
properties at matched tolerances. A shorter traced segment may still need more
angular samples if the shaped coordinates vary rapidly.

### Quick-win status update (2026-12-03)

The summit radiative correction findings below describe the original audit snapshot, not the current implementation. The
Bethe-log table now uses the published Korobov–Hilico–Karr values at the retained nodes from 0 through 7 bohr, and
QED-enabled requests above that published range are rejected. The fixed-nucleus electronic $\mathcal{O}(\alpha^3)$
leading radiative contact coefficient is now $\frac{4\alpha^3}{3}(2\ln c-\beta_{nr}(R)+19/30)$; the duplicate $-1/5$ was removed.
The unsupported $\alpha^4$ term was removed from `E_QED_tot` rather than represented as a validated correction.
Reference-value checks and C/Wolfram parity checks cover multiple table nodes.

This is still a partial leading-order result: the finite-nuclear-mass $\mathcal{O}(\alpha^3 m_e/M)$ terms in the
published molecular-ion Hamiltonian and all higher radiative orders are omitted. Linear interpolation error is not
bounded by these knot checks. The finite variational basis also does not impose or certify the Kato cusp. Keep the
summit labeled as a model and do not claim complete molecular QED or cusp-exactness.

This is a static audit of the repository at `e42b91dc3d1b744b4cce1d45b1307de13cd7b49f`. It compares scientific statements in `AGENTS.md`, `CONVENTIONS.md`, `HANDOFF.md`, and the site articles with the C and Wolfram implementations. No builds, tests, external research-code runs, or numerical calculations were performed for this audit.

**Reading the findings:** “Direct mismatch” means the implemented formula or data visibly conflicts with its stated contract or a cited primary result. “Derived” means the counterexample follows algebraically from the code and stated model. “Needs reproduction” means a numerical result or provenance still requires an independent run. These findings are a triage record, not a replacement for the site's independent mathematics, data, and citation review.

### Summary

The orbital density derivatives in the ordinary real-orbital path are internally consistent: C and native Wolfram Language use the same expressions for density, gradient, Hessian, positive kinetic density `G`, Laplacian kinetic density `K`, and `K - G = -∇²ρ/4` (`src/QTAIM.c:1110–1147`, `wolfram/QTAIM.wl:492–529`). That is a useful base, but C/WL agreement only checks two implementations against each other; shared formulas can share the same error.

The larger scientific contracts are not supported by the audited implementation. In particular, critical-point “certification” is based on finite point samples; basin solvers return finite-grid or finite-radius estimates; symmetry checks density at two points before projecting other observables; restored EDF density has no corresponding physical kinetic model; localization/delocalization indices are not computed; and the relativistic horizon API mostly selects metadata and exposes isolated kernels. At the audit snapshot, the H₂⁺/HD⁺ summit also had an incorrect Bethe-log table and α³ coefficient, plus response and partition calculations whose closure is imposed algebraically.

Keep the ordinary QTAIM core and the research extensions clearly separated. Until the blockers below have independent reference tests, describe the affected features as approximations or experimental models, and do not use internal closure or C/WL parity as evidence of scientific correctness.

### Findings

#### 1. Critical-point certification and topology completeness

**Direct mismatch — “certified” is stronger than the algorithm proves.** `qtaim_refine_and_certify_cp` samples the Hessian on a 3×3×3 point stencil, takes the largest sampled norm, multiplies it by `1.25`, and uses that value in a Krawczyk-style radius test (`src/QTAIM.c:1378–1410`). A finite set of point samples is not an enclosure of the Hessian over the whole box, and the calculation has no outward-rounded interval arithmetic or established derivative bound. The native WL implementation repeats the same 27-point sampling and factor (`wolfram/QTAIM.wl:563–579`). This can be a useful local heuristic, but it does not certify a root in the interval-analysis sense. The search then accepts candidates without requiring `cand.certified`, merges points closer than `10⁻³` bohr, and starts only from nuclear centers, selected internuclear fractions, and one centroid (`src/QTAIM.c:1450–1516`). It therefore proves neither root uniqueness in each returned box nor exhaustive critical-point discovery.

**Derived — nuclear-only attractor assumptions miss admissible density topology.** A simple constructed positive GTO density, `ρ = |φ_s|² + |φ_px|²` with normalized `s` and `p_x` orbitals on one center, has a bond critical point at the nucleus and two off-nuclear density maxima at `x = ±1/(2√a)`. This is an admissible one-particle density fixture, not a claim about a ground-state atom. With one nucleus the search has one seed, while the basin-attractor routine returns the nuclear center directly (`src/QTAIM.c:1461–1471`, `src/QTAIM.c:1838–1845`). The code needs either supported non-nuclear attractor handling or an explicit unsupported-topology result.

**Recommendation:** rename the present result a *local heuristic certificate* until a box-wide interval enclosure and root-exclusion procedure exist. Return completeness/status separately from CP type. Add adversarial fixtures with closely spaced roots, degenerate roots, non-nuclear attractors, and roots away from the current seed set. Keep Morse-sum checks diagnostic; matching the expected Euler sum does not prove the individual points are complete or correctly located.

#### 2. Zero-ODE solvers are discrete or bounded estimates, not exact basin solutions

**Update (branch `zfix`):** the grid/DAG classifier described below failed per-atom convergence and was removed; `qtaim_integrate_basins_zero_ode` now returns the ray integrator's properties, with `V_IQA` from a Becke grid assigned point by point with steepest ascent. Open: the ray integrator's `V_IQA` leaves vacuum regions of polyatomics uncovered (H2O RHF/6-31G*: sum of `E_IQA` -74.81 to -74.87 against SCF -76.0091). The bounded-ball statements about the 2D IAS solver still apply.

**Direct mismatch — finite spherical closure omits the infinite tail.** The 2D IAS solver integrates the IAS patch and a spherical cap at a finite `r_ball`, then reports their flux sum as the basin charge (`src/qtaim_zero_ode.c:669–718`). This closes the boundary of `Ω_A ∩ B_R`; it does not include the positive density outside that finite sphere. The API accepts a finite radius and documents a bounded-ball computation (`include/QTAIM.h:475–505`). The statement that this cap “cancels all multipole tails identically” in `CONVENTIONS.md:193` is not established by the code: Gauss flux through this finite closed surface gives charge inside the truncated region. A Gaussian density already supplies a simple counterexample: a finite hemisphere excludes a strictly positive tail.

**Direct mismatch — the 3D method is a graph/grid classifier.** `qtaim_integrate_basins_zero_ode` evaluates a finite multi-center quadrature grid, sorts its vertices by density, assigns ownership through neighbor propagation, and finally assigns unresolved vertices to the nearest attractor (`src/qtaim_zero_ode.c:977–995`, `src/qtaim_zero_ode.c:1169–1249`). That is a discrete basin estimator; it is not an exact solution of the continuous Liouville PDE or proof that each vertex follows a steepest-ascent characteristic. The fallback means some points can be assigned without a resolved gradient path. The conventional ray path also returns the nearest nuclear attractor on stagnation or iteration exhaustion (`src/QTAIM.c:1989–2003`, `src/QTAIM.c:2105–2120`).

**Wording correction:** along the stated ascent flow `ṙ = ∇ρ`, `dρ/dt = |∇ρ|² ≥ 0`. A descending-`ρ` sweep can propagate ownership *backward from attractors*; describe that orientation explicitly rather than saying `ρ` decreases along ascent trajectories (`CONVENTIONS.md:192`, `src/qtaim_zero_ode.c:1169–1175`).

**Recommendation:** publish the domain/radius, grid resolution, boundary residual, number of unresolved/fallback assignments, and an outer-tail estimate. Call the DAG result a discrete estimator. Establish convergence against an independent ray or reference integration on asymmetric and curved basins, not just symmetric mirror cases.

#### 3. Symmetry projection is not validated for the observables it copies

**Direct mismatch — the symmetry detector samples only two density values.** `qtaim_check_mol_op` tests density invariance at two off-axis points (`src/qtaim_sym_crystal.c:60–81`), then the symmetry basin routine copies `G`, `K`, `V_IQA`, and other scalars from representative atoms (`src/qtaim_sym_crystal.c:232–260`). It does not verify invariance of the AO 1-RDM, the 2-RDM/cumulant modes, or kinetic density.

**Derived — identical density does not imply identical kinetic density.** In a Cartesian GTO basis `f_j = x^j exp(-a r²)`, the symmetric off-diagonal perturbation `δP₀₃ = δP₃₀ = ε`, `δP₁₂ = δP₂₁ = -ε` leaves point density unchanged because `f₀f₃ = f₁f₂`, while changing `G` by an odd function proportional to `-2ε x exp(-2a r²)`. For a positive 1-RDM with interior occupations, sufficiently small `ε` preserves positivity. Thus density invariance alone cannot justify projection of every kinetic or IQA scalar.

**Direct mismatch — `C1` is not a full no-shortcut reference.** `QTAIM_SYM_C1` bypasses atom-orbit reduction, but wavefunction construction still caches mirror planes (`src/QTAIM.c:598–604`), and the shared attractor and ray routines still mirror-project attractors and block paths across those planes (`src/QTAIM.c:1831–1845`, `src/QTAIM.c:1893–1910`, `src/QTAIM.c:1953–1968`). Therefore maximal-symmetry versus C1 comparisons do not independently test all mirror shortcuts.

**Recommendation:** validate the full transformed RDMs and the invariance of each projected observable, or restrict projection to quantities proven from density symmetry. Make C1 disable cached mirrors and attractor projection as well as atom-orbit reduction. Add the constructed 1-RDM fixture and a parity-broken density fixture.

#### 4. EDF restoration mixes a density correction with physical kinetic observables

**Direct mismatch.** EDF primitives are added to `ρ`, its derivatives, and Hessian, but contribute `G_EDF = 0` and `K_EDF = -∇²ρ_EDF/4` solely to preserve the Bader identity (`src/QTAIM.c:1151–1191`). The wavefunction electron count is computed from MO occupations before EDF terms are loaded, and `qtaim_wfn_set_edf_primitives` does not add the EDF integral to `nelec` (`src/qtaim_wfx.c:366–368`, `src/qtaim_wfx.c:816–838`, `src/qtaim_wfx.c:98–136`).

The EDF may restore core density for topology and electrostatics, but it does not provide core orbitals or a core 1-/2-RDM from which physical `G`, `K`, localization, and IQA can be derived. For example, a normalized Gaussian core density has a nonzero kinetic energy if represented by its square-root orbital, while the EDF path's integrated `K` from `-∇²ρ/4` is zero over all space. The identity still holds algebraically; that does not make the kinetic values physical.

**Recommendation:** distinguish “density restored” from “kinetic/core properties available.” Carry the core electron count and a consistent core model, or mark `G`, `K`, energy, and indices unavailable for EDF contributions. Test population closure against valence plus integrated core charge.

#### 5. Localization, delocalization, and IQA status values are not honest

**Direct mismatch — localization index is hard-coded.** Both basin implementations set `lambda_loc` to zero for a one-electron system and otherwise to the basin population; `qtaim_integrate_basins_sym` fills `delta_pair_out` with zeros (`src/QTAIM.c:2340–2343`, `src/qtaim_zero_ode.c:1314–1323`, `src/qtaim_sym_crystal.c:274–280`). These are not calculations from the 2-RDM. For one electron, `ρ₂ = 0` and `ρ_xc(r,r′) = -ρ(r)ρ(r′)`, so the standard indices are `λ_A = N_A²` and `δ_AB = 2 N_A N_B`. A symmetric two-basin one-electron fixture therefore has `λ_A = λ_B = 1/4` and `δ_AB = 1/2`, while the current output is zero. The stated index sum rule in `CONVENTIONS.md:80` is not enough to infer correct individual indices.

**Direct mismatch — unavailable energy is populated as if computed.** When `compute_iqa == 0`, the potential accumulator remains zero but the code still returns `E_IQA = G + V_IQA = G` (`src/QTAIM.c:2230–2236`, `src/QTAIM.c:2339–2343`; same pattern in `src/qtaim_zero_ode.c:1278–1322`). The result struct has no availability flag. Also, `dV_surf` is documented as a Maxwell surface flux but set to literal zero by both paths (`include/QTAIM.h:146–150`, `src/QTAIM.c:2340–2343`, `src/qtaim_zero_ode.c:1317–1322`), although the documented punctured-Green identity defines this term as an actual boundary integral (`site/articles/bg-punctured-greens.html:79–110`).

**Recommendation:** implement the RDM-based indices, or remove/mark these fields unavailable. Add an explicit availability/status field for IQA and surface terms; never encode “not requested” as a physical zero. Check `λ_A + ½Σ_B≠A δ_AB = N_A` using an independently computed 2-RDM reference.

#### 6. H₂⁺/HD⁺ summit science at the audit snapshot

The Bethe-log and duplicate-constant findings in this section were fixed by the 2026-12-03 update above. Remaining
limitations include the missing finite-mass α³ recoil terms, omitted higher radiative corrections, unbounded linear
interpolation error between published table nodes, and a finite basis with no cusp enforcement. The `α⁴` formula
discussed below has been removed from the returned QED total pending an independent derivation.

##### Bethe logarithm and radiative corrections

**Direct mismatch against primary data.** `qtaim_bethe_lnk0` labels its values as the Korobov H₂⁺ ground-state Bethe logarithm (`src/qtaim_h2p_lchem.c:112–129`), but at `R=0.50, 1.00, 1.40, 2.00 bohr` it returns `3.8421100, 3.3522750, 3.1494120, 3.0125646`. Korobov, Hilico, and Karr's nonrelativistic table gives `3.215803070, 3.062912414, 3.027454949, 3.012508830` at those separations ([supplemental Table I](https://theor.jinr.ru/~korobov/papers/rel_Bethe_log_Supplemental.pdf)). The errors are particularly large below equilibrium and cannot be covered by piecewise linear interpolation.

The leading `α³` coefficient also subtracts an extra `0.20`: the implementation uses `19/30 - 0.20` (`src/qtaim_h2p_lchem.c:791–799`), but the cited one-loop expression is `5/6 - 1/5 = 19/30` ([Korobov et al., Eq. 6](https://doi.org/10.1088/0953-4075/37/14/012)). The implemented `α⁴` coefficient does not match that paper's one-loop expression `4π(139/128 - ln 2/2) + 5π/48`; the paper separately lists a two-loop `α⁴` term and higher relativistic terms (same source, Eqs. 6–8). `src/qtaim_h2p_lchem.c:799` includes neither a documented derivation nor the separately listed two-loop term. The implemented and native WL coefficients match each other, but that parity does not resolve the mismatch (`wolfram/QTAIM.wl:2588–2596`).

**Recommendation:** replace the table from a named, unit-consistent source; implement interpolation with a declared error bound; derive every radiative coefficient with the correct perturbative order and state approximation; and add reference-value checks at multiple `R`, including the united-atom and dissociation limits. Do not label the sum “radiative QED” without listing omitted orders and terms.

##### Cusp and moving zero-flux surface

**Direct mismatch — cusp exactness is not enforced or checked.** The solver uses a finite 80-function Laguerre–Legendre prolate basis (`src/qtaim_h2p_lchem.c:20–24`, `src/qtaim_h2p_lchem.c:132–156`, `src/qtaim_h2p_lchem.c:208–254`) and diagonalizes a variational generalized eigenproblem (`src/qtaim_h2p_lchem.c:294–344`). There is no cusp constraint or residual check at either nucleus. Kato's condition applies to the spherical average of the exact Coulomb eigenfunction; a low energy error does not certify contact density or cusp satisfaction ([Kato, 1957](https://doi.org/10.1002/cpa.3160100201)). Call the basis cusp-capable only if the relevant derivative condition is imposed or independently measured.

**Derived — IAS displacement omits surface slope.** The code computes a pointwise displacement ratio `-ρ₁,η / ρ₀,ηη` (with coordinate factors) at each fixed `ξ` (`src/qtaim_h2p_lchem.c:565–596`). For an IAS represented as `η=h(ξ)`, the prolate metric gives the zero-flux condition `(1-η²)ρ_η - (ξ²-1)h′ρ_ξ = 0`. Linearizing around the symmetric surface `η=0` yields `ρ₁,η + hρ₀,ηη - (ξ²-1)h′ρ₀,ξ = 0`. The implemented local ratio omits the `h′ρ₀,ξ` term except at special points/cases, so it does not establish the zero-flux condition for the displaced full surface. The BCP displacement can still be a local approximation.

**Recommendation:** solve the coupled surface equation for `h(ξ)` and verify the residual along the whole surface; independently integrate populations without defining one as `1-N_other`.

##### Field response, corrections, and built-in closure

**Direct mismatch — transverse-field density is absent.** `F_x` produces `π_u` coefficients that enter only `sum_cpi2` and the overall normalization (`src/qtaim_h2p_lchem.c:534–539`). The BCP, density, contact, IAS, and population expressions later use only `σ_g` and `σ_u` channels (`src/qtaim_h2p_lchem.c:541–626`). The first-order `σ_g × π_u` density response is therefore absent from those outputs; second-order normalization alone is not a complete second-order state/density response. The all-flags HD⁺ test sets `F_x`, but checks only gross closure and a few nonzero outputs (`tests/test_qtaim_c.c:650–693`).

**Direct mismatch — some checks are true by construction.** `N1 = 1 - N2` (`src/qtaim_h2p_lchem.c:614–615`) and `E_IQA_atom2 = E_total_max - E_IQA_atom1` (`:810–814`) make the corresponding closure assertions in the test tautological (`tests/test_qtaim_c.c:677–681`). They do not validate the basin integration or atomic energy partition. The Breit–Pauli `p⁴` identity uses the field-free `E0_bo` and `Vne0_bo` while the expectation integrals can use the field-mixed state (`src/qtaim_h2p_lchem.c:635–697`); `p⁴ψ = 4(E−V)²ψ` requires the same eigenstate and Hamiltonian. Treat this correction as unverified for mixed states.

**Scope mismatch.** The non-BO shift uses a hard-coded `R`-dependent factor and a second-order `g/u` mixing model (`src/qtaim_h2p_lchem.c:518–532`), not a coupled electron–nuclear eigenproblem. The “cavity QED” block is a two-electronic-state by three-photon-state 6×6 truncation (`:757–788`) and silently leaves zero output if diagonalization fails (`:784–788`). `beta_zzz` is independent of `omega` (`:738–755`), so it is a static expression rather than a demonstrated frequency-dependent SHG response. These may be useful models, but their domains, convergence, and errors are not established by the single combined test at `R=2`.

**Recommendation:** describe this module as a fixed-`R`, finite-basis perturbative model until each term has provenance, validity bounds, and independent convergence tests. Add one-flag-at-a-time tests, state and eigenpair residuals, non-tautological atom integrations, `F_x` density/parity checks, `λ_cav→0` and electronic/photon basis convergence, and resonance/damping checks.

#### 7. The advertised relativistic horizon is not an integrated implementation

**Direct mismatch — AUTO chooses metadata, not the advertised physics path.** `qtaim_resolve_horizon_lambda_c` selects `0` or `1/c`, and `qtaim_wfn_from_sector_plugin` stores the choice as wavefunction metadata (`src/qtaim_ga44_plugin.c:415–428`, `:496–511`). The Erf Coulomb and curvature-weight routines are isolated public functions (`:431–474`); no core basin, IQA, or Maxwell integration consumes `horizon_lambda_c`. The ordinary field path remains Coulombic. Thus `CONVENTIONS.md:181`'s claim that AUTO activates a Compton skin and Erf-Maxwell on relativistic/non-BO plugins is not borne out by the reachable C data flow.

**Direct mismatch — the returned “osmotic density” is one current component.** `qtaim_dirac_polar_mth` assigns `gamma_osm_out = J^0` and returns `σ`, `ω`, and a rotor (`src/qtaim_ga44_plugin.c:352–412`). That is not the convention's mass-weighted electron+nuclear body-frame density for a general many-body non-BO state (`CONVENTIONS.md:197`). `J^0` can also vanish at nodes, so it is not strictly positive everywhere. When `hypot(σ,ω) ≤ 10⁻³⁰`, the routine fabricates the identity rotor and returns success (`:397–410`), despite the polar rotor being undefined there; a nonzero null even spinor can have nonzero current with `ψψ̃=0`.

**Derived — the curvature formula is not a probability for all API inputs.** For positive `lambda_c`, the public weight is `½ erfc(s/(√2 λ)) + λH exp[-s²/(2λ²)]/√(2π)` (`src/qtaim_ga44_plugin.c:463–474`). It has no `[0,1]` guard or restricted curvature domain; at `s=0`, choosing `λH=2` gives `1.298…`. It is therefore not, over the public input domain, a positive bounded POVM weight. The cited unique-continuation theorem only says that under its operator/subspace hypotheses a state cannot vanish on a nonempty open set ([Bär & Strohmaier](https://arxiv.org/abs/math-ph/0004002)); it does not establish a Compton collar norm, a `λ_C²` kinetic estimate, or positivity of this scalar curvature expansion.

**Recommendation:** either implement and verify the actual positive effect and its use in basin/field integrals, or label these functions as isolated approximations. Make nodes and undefined polar decomposition explicit errors/statuses. Separate theorem statements from model assumptions and derived scaling claims.

#### 8. Documentation, availability, and validation need a common scientific status

`CONVENTIONS.md` and `HANDOFF.md` describe the library as having certified critical points, exact mirror shortcuts, global zero-ODE topology, all-geometry IQA closure, cusp-exact H₂⁺ ETOs, full 15-rung non-BO/QED physics, and activated Compton POVMs. Several of those claims exceed what the corresponding code path establishes (findings above). Site articles then present several of the same claims as numerical conclusions. The tests mostly check C/WL parity or closures computed by construction; for example the summit has one combined pair of flag settings at one geometry (`tests/test_qtaim_c.c:641–693`). These are useful smoke/parity checks, not independent scientific validation.

The usual Born–Oppenheimer real-orbital density-jet identities are supported by direct algebra in both languages. The separate `E_virial = -G` value is explicitly an equilibrium regional estimate in the public struct (`include/QTAIM.h:143–148`); keep it distinct from independently integrated `E_IQA` and state the stationary-geometry/eigenstate assumptions whenever comparing it with total BO energy.

### Recommended next steps

1. **Complete the H₂⁺/HD⁺ radiative model.** Derive and independently validate the finite-mass α³ terms, higher-order terms, and interpolation error; retain the current output's partial fixed-nucleus scope until then.
2. **Fix scientific availability semantics.** Do not return `lambda_loc`, `delta_pair`, `dV_surf`, or `E_IQA` as physical values when they are placeholders or not requested. Add explicit status/availability before further consumers depend on them.
3. **Bound the claim of topology and basin accuracy.** Implement real interval certification and search completeness, or report heuristic candidates and discrete/bounded basin estimates with error/status data. Include non-nuclear-attractor and finite-tail cases.
4. **Make symmetry independently testable.** Verify the full input density matrices and each projected observable; make C1 remove every mirror shortcut; compare atom-resolved values, not only sums.
5. **Define EDF/core semantics.** Track restored core population and either supply a consistent kinetic/RDM model or mark affected observables unavailable.
6. **Narrow horizon and summit claims to the actual model.** Document which Hamiltonian, state, truncation, frequency, field order, and perturbative terms each flag implements. Keep experimental derivations out of “orthodox QTAIM” guarantees until independently reviewed.
7. **Add independent science tests before changing review status.** Use analytic fixtures (single Gaussian, one-electron two-basin density, symmetry-preserving density with asymmetric kinetic density), and independent references (critic2/Multiwfn for standard topology and basins; published H₂⁺ values for the summit). Check convergence and residuals, not just C/WL parity or imposed closure.

### Unresolved questions

- I did not inspect the external research-code tree referenced by `HANDOFF.md`; some coefficients may have derivations or validation there that are absent from this repository. Such provenance would not change the source-level formula mismatches above but could explain intent and define the valid scope.
- I did not execute any fixtures or independently recompute published summit values. The Bethe-log table and QED coefficient comparisons are direct source/formula comparisons; current output errors and downstream observable impact still need measured confirmation.
- The exact scientific meaning intended for `lambda_loc`, `dV_surf`, and the beyond-BO `E_IQA_atom*` outputs is not sufficiently defined in their public comments. The recommendations assume the conventions and field names currently present.

### Primary references

- K. Korobov, L. Hilico, and J.-Ph. Karr, *Calculation of the relativistic Bethe logarithm in the two-center problem*, supplemental nonrelativistic Bethe-log table: [PDF](https://theor.jinr.ru/~korobov/papers/rel_Bethe_log_Supplemental.pdf).
- V. I. Korobov and Z.-X. Zhong, *Bethe logarithm for the H₂⁺ and HD⁺ molecular ions*, finite-mass $\mathcal{O}(\alpha^3)$ Hamiltonian and rovibrational results: [PDF](https://theor.jinr.ru/~korobov/papers/Bethe_log_H2_HD_PRA12.pdf).
- V. I. Korobov et al., *Relativistic and QED corrections to the 2pσᵤ(v=1) state of H₂⁺*, leading α³ and α⁴ expressions: [DOI](https://doi.org/10.1088/0953-4075/37/14/012).
- K. Pachucki and J. Komasa, *Excitation energy of ⁹Be*, leading QED formula and α⁴ approximation: [DOI](https://doi.org/10.1103/PhysRevA.73.052502).
- T. Kato, *On the eigenfunctions of many-particle systems in quantum mechanics*, Coulomb cusp theorem: [DOI](https://doi.org/10.1002/cpa.3160100201).
- R. F. W. Bader et al., *Electron Delocalization and the Fermi Hole*, QTAIM electron localization/delocalization indices: [DOI](https://doi.org/10.1021/ja953563x).
- C. Bär and A. Strohmaier, *Semi-Bounded Restrictions of Dirac Type Operators and the Unique Continuation Property*: [arXiv](https://arxiv.org/abs/math-ph/0004002).

---

## Part 4: Field response

**Fixed-axis static-field QTAIM rung**

*Merged on 2026-12-11 from the main checkout's `FIELD_RESPONSE_HANDOFF.md`. These sections had not been committed before: "State-space PMP gradient versus IAS representation", "Candidate fixed-R BO boundary identities and limits", "What an IAS adds, and what it cannot add" and "Publication-level target", with their subsections.*

This is the agreed next waypoint after the zero-field finite-mass baseline. The first field comparison keeps the
molecular axis fixed in the body frame. A field-dressed rotational state in the laboratory frame is a separate later
problem because it also changes the molecular orientation distribution.

### Physical comparison

For a total charge distribution with dipole operator $\boldsymbol{\mu}=\sum_a q_a\mathbf{r}_a$, use the uniform-field
Hamiltonian

$$
H(\mathbf{F}) = H(\mathbf{0}) - \mathbf{F}\cdot\boldsymbol{\mu}.
$$

In atomic units, the electronic term for one electron is $+\mathbf{F}\cdot\mathbf{r}_e$; fixed nuclear charges add the
constant $-\sum_A Z_A\mathbf{F}\cdot\mathbf{R}_A$. Solve the field-dressed state for each nonzero field. Adding the
energy term to a field-free density does not calculate the Stark response.

Use the same isotope, nuclear masses, geometry, orientation, state/sector, and normalization at $\mathbf{F}$ and zero
field, and report $\Delta_{\mathbf{F}}X=X(\mathbf{F})-X(\mathbf{0})$. At minimum, $X$ includes the density, its critical
points and Hessian signatures, zero-flux IAS, basin populations and multipoles, kinetic densities $G$ and $K$, and
integrated $L(\Omega)$ when its numerical evaluation is validated. Also report energy and total dipole, but do not use
energy-only changes as evidence for a density response. For nonlinear response, include both $+\mathbf{F}$ and
$-\mathbf{F}$ and separate the odd/even parts.

For a moving basin $\Omega_A(\mathbf{F})$, use the exact population split

$$
\begin{aligned}
N_A(\mathbf{F})-N_A(\mathbf{0}) ={}&
\int_{\Omega_A(\mathbf{0})}[\rho_{\mathbf{F}}-\rho_{\mathbf{0}}]dV \\
&+\int_{\Omega_A(\mathbf{F})\setminus\Omega_A(\mathbf{0})}\rho_{\mathbf{F}}dV
-\int_{\Omega_A(\mathbf{0})\setminus\Omega_A(\mathbf{F})}\rho_{\mathbf{F}}dV.
\end{aligned}
$$

The first term is the density response on the reference basin; the last two are the moving-boundary contribution. The
IAS at each field must satisfy $\nabla\rho_{\mathbf{F}}\cdot\mathbf{n}_{\mathbf{F}}=0$. Report the raw population
closure and an independent zero-flux residual; do not impose closure.

### Orientation and expected symmetry controls

Let $\hat{\mathbf{R}}$ be the internuclear-axis unit vector. The dyadic presentation uses

$$
\mathbf{F}_{\parallel}=(\mathbf{F}\cdot\hat{\mathbf{R}})\hat{\mathbf{R}},\qquad
\mathbf{F}_{\perp}=\mathbf{F}-\mathbf{F}_{\parallel}.
$$

The equivalent geometric-algebra presentation uses the same vectors, with the scalar $\mathbf{F}\cdot\hat{\mathbf{R}}$
for the axial component and the bivector $\mathbf{F}\wedge\hat{\mathbf{R}}$ for the oriented transverse plane. Its
magnitude equals $|\mathbf{F}_{\perp}|$. These are two notations for one Hamiltonian and one computed state, not two
field terms to add together.

For fixed-nucleus H$_2^+$ aligned with $z$, zero-field exchange symmetry makes the two basin populations equal. A
longitudinal field breaks the $z\mapsto-z$ symmetry; a transverse field preserves reflection through the midplane, so
equal basin populations and a midplane IAS remain symmetry controls even though the density and BCP can polarize
transversely. These are symmetry predictions for this fixed-axis model; numerical results must still locate the BCP and
IAS from the field-dressed density. For finite-mass HD$^+$, the zero-field mass asymmetry can already make the basins
unequal; field effects are measured relative to that HD$^+$ baseline and may reinforce or oppose its asymmetry.

In strict clamped-nucleus $\mathcal{L}_{\mathrm{BO}}$, H$_2^+$ and HD$^+$ have the same electronic Hamiltonian at the
same fixed geometry and field: isotope masses do not enter that electronic solve. Any difference attributed to mass
requires an explicitly finite-mass or nuclear-motion model. In a quantum-nuclear calculation, state whether the
reported density is fixed-$R$ conditional, rovibrationally averaged in a molecule-fixed frame, or laboratory-frame.

### Classical nuclei, quantum nuclei, and spin statistics

| Model | H$_2^+$ | HD$^+$ |
|---|---|---|
| Fixed classical nuclei | No nuclear spin-statistics constraint is applied. The BO electronic field depends on charges and geometry, not isotope mass. | Same BO field at matched geometry; H/D labels do not change the clamped electronic Hamiltonian. |
| Quantum nuclei | The two protons are identical spin-$1/2$ fermions. Spatial exchange symmetry is coupled to nuclear spin and rotation; the electric interaction is spin-independent at this level and does not erase the sector label. | H and D are distinguishable, so there is no H\u2013D exchange restriction. Hyperfine spin labels matter only when spin-dependent interactions or resolved channels are included. |

The phrase “proton versus deuteron spin statistics” needs a system definition: comparing identical-proton and
identical-deuteron exchange statistics requires H$_2^+$ and D$_2^+$; HD$^+$ contains one of each and has no exchange
between them. Do not model an HD$^+$ spin channel as an identical-particle exchange sector. The H$_2^+$ coupling of
proton exchange, nuclear spin, and rotation is discussed by Schiller et al. [PRA 95, 043411 (2017)](https://doi.org/10.1103/PhysRevA.95.043411).

For HD$^+$, the permanent dipole of the isotopically asymmetric ion and its nonadiabatic origin are treated in the
primary literature, including [Bishop and Cheung, PRA 31, 22 (1985)](https://doi.org/10.1103/PhysRevA.31.22) and
[Bishop and Cheung, PRA 60, 3604 (1999)](https://doi.org/10.1103/PhysRevA.60.3604). Nonadiabatic electric
polarizabilities of hydrogen molecular ions have been calculated from the three-body Schr\u00f6dinger equation by
[Puchalski, Komasa, and Pachucki (2014)](https://arxiv.org/abs/1407.1973). These establish relevant response
observables, not the QTAIM basin/IAS response proposed here.

### Triple-stack implementation and publication gates

- C17 must evaluate the field-dressed density jets and recompute critical points, IAS, and basins. Keep the electric
  field as a Hamiltonian/state parameter; do not append it as a synthetic density component.
- Native Wolfram Language must implement the same fixed-axis equations and result schema. The WL+C bridge must call the
  same C state and expose the field vector, gauge/origin convention, and state protocol.
- Parallelize independent field strengths, signs, orientations, and spatial points with OpenMP. Keep reductions in a
  fixed order and avoid nested parallel pools.
- Compare longitudinal and transverse fields at matched magnitudes, include $+F/-F$, verify the zero-field limit, and
  report basis, field-step, and grid/surface convergence. A C/WL match is parity evidence, not an independent reference.
- Explain one result twice: dyadics make the Cartesian response tensor and component accounting direct; $G$ makes the
  rotation/reflection geometry explicit. Include the exact vector/dyadic-to-multivector map so readers can verify that
  the two views agree.

### Follow-on: connect H₂⁺ bond formation and dissociation to the IAS

Before optimizing a field, establish the one-coordinate H₂⁺ reference: scan the fixed-axis, field-free electronic
state over internuclear separation $R$, from the bonded region toward the $\mathrm{H}+\mathrm{H}^+$ threshold
$E_\infty=-1/2\ E_h$. At every $R$, record the energy and $-dE/dR$ alongside the density topology: all critical
points and their Hessian signatures, $\rho_{\mathrm{BCP}}$ and its Hessian eigenvalues, both basin populations, and
the IAS geometry. This lets the study test how the molecular graph and basin partition track energetic binding.
Do not assume the BCP disappears at a finite $R$: the symmetric finite-$R$ solution can approach a degenerate
zero-density limit as $R\to\infty$. Test the topology and the symmetry-adapted versus localized dissociation limits.

Evaluate the electronic stress traction on the IAS as a candidate mechanical diagnostic, not as a preselected
definition of an optimal field. With local IAS unit normal $\mathbf n$, report the traction
$\mathbf t=\boldsymbol\sigma\mathbf n$, its normal component $t_n=\mathbf n\cdot\boldsymbol\sigma\mathbf n$,
and its tangential component. Also report the integrated axial transmission
$F_{\mathrm{IAS},\parallel}=\int_{\mathrm{IAS}}\hat{\mathbf R}\cdot\mathbf t\,dS$ and the surface virial
$W_{\mathrm{IAS}}=\int_{\mathrm{IAS}}\mathbf r\cdot\mathbf t\,dS$. Compare these with the potential-curve force,
well depth, BCP measures, and basin response across $R$. A pointwise maximum of $t_n$ is not itself a dissociation
objective; stress-tensor surface terms enter subsystem force and virial balances, while the zero-flux IAS is defined
by $\nabla\rho\cdot\mathbf n=0$.

For a nonzero uniform dc field, treat the fixed-$R$ electronic state as a Stark resonance and track both its real
energy and ionization width, $\mathcal E_{\mathrm{res}}=E_{\mathrm{res}}-i\Gamma_{\mathrm{ion}}/2$. A finite-basis
real eigenvalue alone can hide field ionization. For QTAIM, use a real, positive localized resonance density and
document the inner-region normalization and absorber/box convergence; do not treat an arbitrary complex resonance
amplitude as a density field.

The selected first meaning of “optimal field” is a static barrier-suppression threshold, not pulse yield. For each
orientation, construct the total field-coupled nuclear curve from the resonance real part, internuclear repulsion, and
all nuclear field-coupling terms, with the origin and center-of-mass convention stated. Define the candidate threshold
as the smallest $|F|$ at which the molecular minimum is no longer separated from the selected dissociation channel by
a positive barrier. Track $\Gamma_{\mathrm{ion}}(R,F)$ over the same region and report the field/barrier/width curve;
do not name a single “optimal” value until an acceptable ionization width or lifetime has been specified. This is a
static threshold definition, not a finite-time dissociation yield. Pulse yield needs nuclear dynamics and a stated
pulse duration and target yield. Use a field scan or constrained scalar optimization for the static threshold;
Pontryagin's maximum principle belongs only after a time-dependent control problem has an explicit objective, state
equations, and field constraints.

The stress/force connection follows Bader's subsystem mechanics treatment
([J. Chem. Phys. 73, 2871 (1980)](https://doi.org/10.1063/1.440457)); integrated QTAIM surface properties have
been tested against bond energies by Platts
([Phys. Chem. Chem. Phys. 7, 3805 (2005)](https://doi.org/10.1039/B510993K)). Static-field H₂⁺ calculations
already treat the electronic levels as complex resonances and compute their ionization widths
([Tsogbayar and Horbatsch, J. Phys. B 46, 085004 (2013)](https://doi.org/10.1088/0953-4075/46/8/085004)).
These sources motivate observables and numerical treatment; they do not establish a universal stress-based
dissociation criterion.

### Demonstrate a topology–reaction link before using an optimizer

An optimizer cannot establish that a QTAIM observable predicts chemistry. For H₂⁺, define the outcome as the nuclear
probability flux through a stated large-$R$ surface into the $\mathrm{H}(1s)+\mathrm{H}^+$ channel by time $T$;
track electron ionization as a separate channel so ionization loss is not counted as dissociation. Along the same
calculations, record the conditional electronic QTAIM observables as functions of $R$ and time: the BCP and its
Hessian eigenvalues, $\rho_{\mathrm{BCP}}$, graph connectivity, basin charge transfer, and integrated IAS traction
and virial. Compare their ability to predict dissociation across field strength, orientation, and initial nuclear
state. A bond path alone is not a reaction rate or a complete definition of a chemical bond (Bader makes this
distinction explicitly in [J. Phys. Chem. A 113, 10391 (2009)](https://doi.org/10.1021/jp906341r)); in the symmetric
H₂⁺ dissociation limit, test whether its BCP becomes asymptotically degenerate rather than assuming a finite-$R$
topology change.

If nuclear motion is represented by a wavepacket $\chi(R,t)$, keep the conditional topology record
$T[\rho_e(\mathbf r\mid R,t)]$ distinct from topology of the nuclear-averaged density. A nuclear-weighted diagnostic
$\int |\chi(R,t)|^2 T[\rho_e(\cdot\mid R,t)]\,dR$ is also distinct from
$T[\int |\chi(R,t)|^2\rho_e(\cdot\mid R,t)\,dR]$; topology is nonlinear, so these operations need not agree.

The repository already has a distinct pulse-control result: `h2p-driven` checks moving-QTAIM-surface Reynolds
continuity, while `h2p-laser` / `research-moving-surface-control` use peak-capped, fixed-fluence Pontryagin controls
to steer electron localization through the transition-charge part of $\mu_{gu}(R)$. Their reviewed objectives are
electron localization and basin transfer, not maximum nuclear dissociation yield and not an IAS-stress criterion;
reuse their adjoint and moving-surface machinery rather than claiming that result answers the new objective.

For the new pulse question, the clean first objective is maximize an outgoing nuclear-channel probability
$P_{\mathrm{diss}}(T)$ for an explicitly prepared initial state, subject to separate constraints on electron ionization,
fluence, peak field, pulse duration, and bandwidth. Define dissociation by an asymptotic channel projection or
outgoing nuclear flux through $R_{\mathrm{out}}$ with recrossing handled; do not equate upper-surface population with
dissociation yield. Keep $P_{\mathrm{ion}}$ as a separate loss channel. “Unrestricted by an existing experiment” still
needs a bounded admissible field set: without amplitude, duration, and spectral/fluence limits, there is no unique
physical maximizer. The H₂⁺ two-surface nuclear-wavepacket model is the efficient first level; it cannot guarantee
nonionization unless ionization is included through additional channels or a separately validated width model.

Use PMP/adjoint propagation first for this open-loop waveform problem. It gives necessary conditions and a practical
gradient, not a guarantee of the global optimum; use multiple starts and report convergence across control
parameterizations. HJB would answer the stronger feedback question “what field is best from each state?”, but a value
function over the full electron–nuclear state is not a practical first computation; any reduced state needs its own
validation. Neither method proves a topology–reaction link.

For the first causal test, do not put an IAS reward into the optimizer. Optimize $P_{\mathrm{diss}}$ under the same
ionization/fluence/peak/bandwidth constraints, then record the moving-surface basin-transfer rate
$-\int_{S_{AB}(t)}(\mathbf j_e-\rho_e\mathbf u_S)\cdot\mathbf n_A\,dS$, the basin populations, BCP descriptors, and
IAS traction as outputs across optimized and matched control pulses. A basin-transfer flux is the more direct first
IAS quantity because the Reynolds identity connects it to $\dot N_A$; stress traction is a secondary mechanical
diagnostic and requires the full time-dependent force balance. Test predictive value across a pulse family before
adding an IAS term as a multiobjective target, which would otherwise make the claimed relation partly self-fulfilling.
Critical-point creation or loss can make topology observables nonsmooth, so gradient-based optimization must be
checked across those events or use smooth, validated descriptors there. A 1D collinear H₂⁺ calculation using
time-dependent surface flux separates dissociation and dissociative-ionization channels, but its soft-core model is
not the 3D Coulomb/QTAIM result required here ([Yue and Madsen, arXiv:1410.1916](https://arxiv.org/abs/1410.1916)).

### State-space PMP gradient versus IAS representation

The answer to “does the optimal field from the wavefunction equal the field from IAS properties?” is conditional.
For a fixed-$R$, field-free H₂⁺ two-state model, the *same* Pontryagin gradient can be rewritten as an integral on
the fixed internuclear plane, provided that the IAS integrand is the state–costate transition density and the
bulk transition-dipole/spectral-gap factor is retained. This is an exact boundary representation of the same
functional derivative, not an independent control law based on the ordinary QTAIM density or stress.

In atomic units, let $H=H_0+\epsilon(t)D$, with $D=-z$, and let the real normalized BO states be
$\psi_g,\psi_u$, with $\psi_g>0$ and $\partial_z\psi_u>0$ on $z=0$. Write
$\Psi=\chi_g\psi_g+\chi_u\psi_u$ and $\Lambda=\xi_g\psi_g+\xi_u\psi_u$, where $\Lambda$ is the PMP costate.
For the fluence-penalized terminal objective
$J=\Phi[\Psi(T)]-(\alpha/2)\int\epsilon(t)^2dt$, the open-loop gradient is

$$
\frac{\delta J}{\delta\epsilon(t)}=\frac{2}{\hbar}\,\operatorname{Im}\langle\Lambda(t)|D|\Psi(t)\rangle-\alpha\epsilon(t).
$$

The off-diagonal dipole matrix element gives
$\langle\Lambda|D|\Psi\rangle=\int dR\,D_{gu}(R)(\xi_g^*\chi_u+\xi_u^*\chi_g)$. Green's identity on
$z>0$ gives the Herring relation $\Delta E_{ug}s_{gu}=(1/2)\int_{z=0}\psi_g\partial_z\psi_u\,dS$. Therefore

$$
\langle\Lambda|D|\Psi\rangle=
\int dR\,\frac{D_{gu}(R)}{2s_{gu}(R)\Delta E_{ug}(R)}\int_{z=0}\partial_z(\Lambda^*\Psi)\,dS.
$$

Thus a wavefunction-and-costate implementation and this complete fixed-plane boundary implementation produce the
same PMP field (up to numerical error). The surface object is $\partial_z(\Lambda^*\Psi)$, a generally complex
transition density, and its multiplier $D_{gu}/(s_{gu}\Delta E_{ug})$ is bulk/spectral information. Replacing it
with $\rho=|\Psi|^2$, BCP descriptors, basin charge, or stress generally changes the control problem. An HJB policy
can depend on a reduced set of IAS observables only after that set is shown to be sufficient for the value gradient.

The identity is restricted to the fixed symmetry plane and field-free $g/u$ basis; a driven QTAIM surface moves and
need not be that plane. It also does not make a two-state field physically nonionizing: ionization is absent from
that truncated Hilbert space. Before using this in code, preserve the sign convention. With the Hamiltonian above,
$D_{gu}=\langle\psi_g|-z|\psi_u\rangle$, and $J_z$ positive from A ($z<0$) to B ($z>0$), direct differentiation
of $P_u=|c_u|^2$ gives

$$
\dot P_u=-\frac{2\epsilon D_{gu}}{\hbar}\operatorname{Im}(c_g^*c_u)
=-\frac{\epsilon D_{gu}}{s_{gu}\Delta E_{ug}}\int_{z=0}J_z\,dS.
$$

Any alternate plus sign must state the alternate definition of $D_{gu}$, the field coupling, or the surface normal.
This equation is a local population-transfer identity; it is not the global PMP gradient unless the chosen terminal
objective makes the PMP costate equal to the corresponding projector action.

This is a one-way reduction. For clamped nuclei, a specified $\Psi_{\mathrm{chem}}(t)$ fixes $\rho_e(\mathbf r,t)$;
when two nuclear attractors and a regular basin separatrix exist, the selected QTAIM IAS follows from that density
and the basin assignment. At a degenerate critical point or after an attractor changes, the two-basin IAS may be
ambiguous or absent. The reverse map is not unique: $\psi_g$ and $e^{ikz}\psi_g$ have the same instantaneous
density and IAS but different current and kinetic energy. No collection of ordinary IAS geometry, density, charge,
or stress descriptors reconstructs the full complex state or its correlations. For quantum nuclei, a surface from
$\rho_e(\mathbf r\mid R,t)$ at fixed $R$ is distinct from a surface from the nuclear-averaged $\rho_e(\mathbf r,t)$;
the density choice must be stated before claiming that $\Psi_{\mathrm{chem}}$ determines “the IAS.”

#### The same question at the full $L_{\mathrm{chem}}$ rung

For a transferability comparison, apply the same physical field history to the two
registered states. For a regional observable \(Q\), compare the field-induced changes
\([Q_B[F]-Q_B[0]]-[Q_A[F]-Q_A[0]]\) on their separately relaxed regions. At weak
drive the Fourier-resolved version is the difference between the two response functions.
Use a common physical frequency, polarization, envelope, frame and time caps. Treat any
physical radiation or exterior flux as part of the balance. In a charged ion, account
for center-of-mass acceleration before interpreting internal rearrangement.

Test gauge covariance at a fixed field history. For the same electric and magnetic fields,
compare the gauge-related states, mechanical currents, regional operators and caps. Repeat
that check separately from changes in frequency or field strength, which probe different
physical responses. For this isotope matrix, homonuclear ground-manifold rovibrational
electric-dipole selection rules give a control on the weak heteronuclear dipole response.
Use the selected \(J\) and parity sectors explicitly and include the swept-region term in
any susceptibility of a moving basin. [Molecular-ion selection rules](https://www.exphy.hhu.de/fileadmin/redaktion/Fakultaeten/Mathematisch-Naturwissenschaftliche_Fakultaet/Physik/AG_Schiller/documents/Schiller_Precision_spectroscopy_of_molecular_hydrogen_ions_-_an_introduction_2023.pdf#page=15)

For non-BO H$_2^+$, let $X=(\mathbf r_e,\mathbf R_1,\mathbf R_2,\text{spin})$ denote the complete matter
coordinates. A specified pure $\Psi_{\mathrm{chem}}(X,t)$ determines its electron 1-RDM and therefore its
diagonal electron density, but it does not select which real-space field defines the IAS. One may use the
nuclear-marginal electron density $\rho_e(\mathbf r,t)$, a molecule-fixed conditional density
$\rho_e(\mathbf r\mid\mathbf R,t)$, or a specified multicomponent field such as $\Gamma_{\mathrm{MC}}$;
these are different fields and can produce different basin partitions. The density, frame, conditioning, and
attractor labels are part of the IAS definition. For a regular density gradient flow with the chosen nuclear
attractors, the zero-flux separatrix is then determined by that field. At a critical-point degeneracy or topology
change, a two-basin IAS may cease to be regular or cease to exist. This is the QTAIM construction from the selected
density, not a surface defined directly by the full configuration-space wavefunction ([Bader, 2001](https://doi.org/10.1007/s002140000233)).

The reverse remains non-injective if “IAS data” means surface fields, local derivatives, stresses, currents, or
integrals, even when those are evaluated for every $L_{\mathrm{chem}}$ rung. They are boundary traces of reduced
fields and discard information about the state in the interiors of the basins and in the correlated nuclear
coordinates. For example, in a clamped-nuclei one-electron model, $\psi$ and $e^{if(\mathbf r)}\psi$ have the same
full position density and hence the same density-defined IAS, but generally different phase/current and kinetic
information. Taking $f$ smooth and zero in a neighborhood of the IAS also leaves any finite-order local boundary
jets unchanged at that instant. A time history under a specified Hamiltonian is a separate inverse-observability
problem; no general injectivity result for the IAS record is assumed here.

There is a precise stronger object that does encode a pure state: the full off-diagonal three-particle kernel
$\Gamma_{epp}^{(3)}(X;X',t)=\Psi_{\mathrm{chem}}(X,t)\Psi_{\mathrm{chem}}^*(X',t)$, including spin and all electron/proton
coordinates, determines the state up to its physically irrelevant global phase. Its diagonal
$\Gamma_{epp}^{(3)}(X;X,t)$ is only a joint position probability; its contractions and the one-body densities lose
correlation information. If the cavity photon is itself part of the quantum state, the matter-only three-particle
kernel is insufficient to recover matter–photon entanglement; the full matter-plus-photon density operator is
needed. This distinction follows the repository's RDM contract: the diagonal of the full three-particle density is
the joint probability, while lower RDMs are contractions ([`HANDOFF.md`](#part-10-architecture-and-earlier-checkpoints)).

Consequently, do not add “the IAS contribution of rung $k$” to the “IAS contribution of rung $k+1$” as if the
surface were a linear observable. Each rung changes the Hamiltonian/model and thus the solved state; form the chosen
density from that rung's full state, recompute its IAS, and report differences such as
$\Delta S_k=S[\rho_k]-S[\rho_{\mathrm{BO}}]$ with topology and convergence diagnostics. The current public
`qtaim_h2p_lchem_result` struct exposes selected energies, response properties, populations, and BCP descriptors,
not $\Psi_{\mathrm{chem}}(t)$, an RDM kernel, or an IAS mesh ([`include/QTAIM.h`](include/QTAIM.h#L804)). The current
non-BO handoff also states that general multicomponent $\Gamma$-basin topology is not yet implemented
([`HANDOFF.md`](#part-10-architecture-and-earlier-checkpoints)). Treat full-state time propagation,
particle-resolved RDM construction, and the declared density-to-IAS map as implementation requirements, not as
capabilities already supplied by the summit model.

### Candidate fixed-$R$ BO boundary identities and limits

There is a useful exact two-state identity to derive and review independently. Use the current body-frame convention
with nuclei at $z=0$ and $z=R$, so the symmetry plane is $z=R/2$. For real, normalized field-free BO eigenfunctions
$\psi_g$ (even) and $\psi_u$ (odd) at the same fixed $R$, choose phases so $\psi_g>0$ and
$\partial_z\psi_u>0$ on that plane, and define $s_{gu}=\int_{z>R/2}\psi_g\psi_u\,d^3r$. Green's identity over
$z>R/2$ gives

$$
\Delta E_{ug}(R)s_{gu}(R)=\frac{\hbar^2}{2m_e}\int_{z=R/2}\psi_g\,\partial_z\psi_u\,dS.
$$

Because $\sigma_{zz}^{(u)}=-\hbar^2|\partial_z\psi_u|^2/(2m_e)$ on the odd state's nodal plane, this can be
rewritten as a boundary integral involving $\sqrt{\rho_g[-\sigma_{zz}^{(u)}]}$. It is a spectral-gap identity
within this stationary, symmetric, clamped-geometry pair. The boundary integrand depends on both states and the
half-space transition overlap; it is not a ground-state-only topological law. Confirm the stress convention, normal
orientation, normalization, signs, and asymptotic limit in an independent derivation before using the formula in a
public page.

For the fixed-$R$ two-state superposition $\Psi=c_g(t)\psi_g+c_u(t)\psi_u$ driven by the electronic interaction
$+eF(t)z$, the plane current and upper-state population rate obey

$$
\mathcal J_S=\int_{z=R/2}J_z\,dS=\frac{2\Delta E_{ug}s_{gu}}{\hbar}\,\mathrm{Im}(c_g^*c_u),
\qquad
\dot P_u=-\frac{eFz_{gu}}{\Delta E_{ug}s_{gu}}\mathcal J_S,
$$

with the displayed signs for the stated phase and axis conventions. This makes a local feedback law worth testing in
the two-state toy model. It does not make that law globally optimal or nonionizing: a pulse objective, amplitude and
fluence bounds, omitted electronic channels, ionization, and nuclear propagation must be included for those claims.
At moving $R$, the state is a nuclear wavepacket on coupled surfaces, so the fixed-$R$ identities alone do not
specify an optimal pulse.

Keep four other claims out of a writeup until separately established: (1) the integrated IAS traction accounts for
100% of a force difference; (2) a detector's fragment asymmetry equals an instantaneous QTAIM basin population;
(3) the IAS becomes an impenetrable surface as fragments separate; and (4) a finite-field BCP/IAS annihilation occurs
at a universal localization threshold. QTAIM zero flux constrains $\nabla\rho\cdot\mathbf n$, not the probability
current; a moving basin has both current and boundary-sweep terms. A published H₂⁺ pump–probe experiment observes
CEP-dependent proton-emission asymmetry and infers electron localization with dynamical simulations, which is a
useful reaction observable but not a direct measurement of QTAIM basin charge ([Kling et al., Nat. Commun. 8,
15849 (2017)](https://doi.org/10.1038/ncomms15849)). Claims about stress-eigenvector “cardioids” or direct diffraction
readout of stress have no established evidence in the reviewed sources and should be omitted.

### HD⁺ tests whether the surface mechanics generalizes beyond a symmetry plane

The same QTAIM zero-flux condition applies to a curved IAS: use the pointwise normal $\mathbf n(\mathbf r)$ and
integrate $\boldsymbol\sigma(\mathbf r)\mathbf n(\mathbf r)$ over the actual surface. For a field-dressed BO state,
include the external-field volume force in the subsystem balance. For finite-mass HD⁺, the conditional electron
factor from the full electron–nuclear state generally obeys an equation containing an electron–nuclear coupling
operator generated by nuclear kinetic energy. Derive and include its source terms in the local stress/virial balance;
until then, report the electronic traction as a conditional diagnostic, not as the total interatomic force. This is
the exact-factorization structure used for coupled electron–nuclear dynamics (Abedi, Maitra, and Gross,
[Phys. Rev. Lett. 105, 123002 (2010)](https://doi.org/10.1103/PhysRevLett.105.123002)); the isotope dependence of
these couplings has been studied for hydrogen molecular ions ([Curchod et al., PCCP 19, 227 (2017)](https://doi.org/10.1039/C6CP08539C)).

Under cylindrical symmetry, an HD⁺ surface can be represented by its meridional profile and rotated about the
molecular axis, but an axis-only density cut cannot determine that profile. A transverse field can break axial
symmetry and require a full 3D IAS calculation.

For the two-center QTAIM comparison, define the density in a molecule-fixed frame, preferably as the fixed-$R$
conditional density $\rho_e(\mathbf r\mid\mathbf R)$ from the electron–nuclear state. A $J=0$ laboratory-frame
orientational average is rotationally invariant and no longer retains a distinguished internuclear axis for the same
two-center basin analysis. Also, the IAS's intersection with the internuclear axis determines only one point on the
surface: a shifted intersection does not by itself demonstrate curvature. Establish curvature by tracing the
zero-flux locus in the full meridional density $\rho_e(\varpi,z\mid R)$ and checking the residual away from the axis.

The comparison separates the sources of asymmetry: field-free clamped-nucleus H₂⁺ has a planar IAS by inversion
symmetry; finite-mass field-free HD⁺ has no exchange symmetry enforcing that plane, so its conditional IAS may be
displaced and curved; and a longitudinal field can produce an asymmetric IAS for H₂⁺ as well. Treat curvature as a
testable prediction, not an assumption: verify it from the full density, since the axial intercept alone cannot decide
it. Compare HD⁺ field response with its own zero-field baseline, and compare its mass-driven surface shape with the
field-driven H₂⁺ surface. The zero-flux equation itself does not change, but the surface geometry, local normals, and
mechanical integrals do. If the nuclear wavefunction is quantum mechanical, state whether the topology is for a
molecule-fixed fixed-$R$ conditional $\rho_{e\mid\mathbf R}$, a body-frame average, or a later all-particle
$\Gamma_{\mathrm{MC}}$; these densities do not define the same basins.

This follows Bader's geometry-independent subsystem mechanics ([J. Chem. Phys. 73, 2871 (1980)](https://doi.org/10.1063/1.440457)). For the control distinction, see the quantum-control PMP tutorial by Boscain, Sigalotti, and Sugny ([PRX Quantum 2, 030203 (2021)](https://doi.org/10.1103/PRXQuantum.2.030203)) and the quantum-feedback HJB derivation by Gough, Belavkin, and Smolyanov ([J. Opt. B 7, S237 (2005)](https://doi.org/10.1088/1464-4266/7/10/006)).

### What an IAS adds, and what it cannot add

The information-loss concern is correct. The map from a state to a chosen scalar density, then to its gradient-flow
topology and IAS, is many-to-one. An IAS is not a reconstruction of the state and is not an independent observable.
For example, at one instant let a normalized state be transformed as

$$\Psi'(X)=e^{if(X)}\Psi(X),$$

where $f$ is smooth and supported strictly inside one basin, away from the IAS. Then $|\Psi'|^2=|\Psi|^2$ everywhere:
the density topology, basin partition, IAS geometry, and every density-only quantity on that surface are identical.
Yet the local phase gradient changes the probability current and kinetic energy. This is a direct counterexample to
recovering full dynamics from the IAS. It need not be a stationary eigenstate of the original Hamiltonian; the point
is the non-injectivity of the instantaneous state-to-IAS map.

There is a restricted ground-state qualification: for a fixed nondegenerate electronic ground-state problem, the
full exact density determines the external potential up to a constant, and hence the ground state in principle
(Hohenberg and Kohn, [Phys. Rev. 136, B864 (1964)](https://doi.org/10.1103/PhysRev.136.B864)). That theorem concerns
the full density, not its IAS. For time-dependent systems, the Runge–Gross mapping uses the density history together
with a fixed initial state and regularity assumptions; an instantaneous density or IAS alone does not determine the
current or state (Runge and Gross, [Phys. Rev. Lett. 52, 997 (1984)](https://doi.org/10.1103/PhysRevLett.52.997)).

The IAS has a narrower, concrete value: it is the boundary of a density-defined open subsystem. Its geometry makes
basin populations, multipoles, volumes, kinetic-energy partitions, L(Ω), and virial energy partitions reproducible
and comparable. The zero-flux condition is $\nabla\rho\cdot\mathbf n=0$; it does not imply zero probability-current
flux. For a moving basin, population change includes both particle current relative to the surface and the sweep of
the moving boundary. A surface stress integral may expose where mechanical exchange is localized, but its usefulness
depends on the stress definition, a correct force balance, and numerical convergence.

For H₂⁺ dissociation, treat IAS quantities as derived diagnostics unless they pass an explicit test: derive a balance
law with a distinct boundary term, or demonstrate stable, out-of-sample predictive value for a specified dissociation
outcome relative to ordinary low-dimensional molecular descriptors and control parameters. This would provide a
useful reduction or spatial explanation, not information beyond the full state. The clamped symmetric H₂⁺ midplane is
fixed by symmetry, so its location alone cannot explain dissociation. Basin-resolved charge, current relative to the
moving boundary, stress traction, or topology changes could still provide a useful spatial account, but must be
computed and validated.
Do not say that a detector directly measures an IAS quantity; fragment counts are observables from which models may
infer localization, while QTAIM basins are computed from a chosen density. This framing follows the role of
zero-flux basins in QTAIM subsystem mechanics (Bader, [J. Chem. Phys. 73, 2871 (1980)](https://doi.org/10.1063/1.440457)).

#### Controlled two-electron test: neutral H₂ and HeH⁺ at singlet full CI

Use clamped-nuclei, nonrelativistic singlet full configuration interaction for both systems. Each has two electrons,
so this controls electron count and spin while contrasting inversion symmetry in H₂ with heteronuclear polarization
and a curved IAS in HeH⁺. Full CI is exact only within its selected one-electron basis; require basis convergence
for energies, densities, BCP/IAS geometry, basin integrals, and stress derivatives before calling the comparison
numerically converged.

The source tree already contains a pure-ETO H₂ FCI scan, 131 geometries over 0.60–7.00 bohr, and a HeH⁺ FCI scan,
86 geometries over 0.80–5.00 bohr:

- RFwB tools/research/h2_bo_eto.py: FCI correlation and basin pair probabilities through homolytic H₂ dissociation.
- RFwB tools/research/hehp_bo_eto.py: FCI charge-polarized HeH⁺, its curved IAS, and surface correction across the
  compressed-to-bonded region and toward He + H⁺.
- RFwB tools/research/iqa_lchem.py: a separate PySCF FCI route with static-field support and 1-/2-RDM outputs.

These implementations use different basis constructions and should not be treated as one controlled data set until
their basis errors are compared. The generated JSON/scene artifacts were not present in the current RFwB build tree
when this handoff was updated; regenerate or locate the committed-provenance outputs before quoting numerical values.

Treat H₂ as the symmetry control: inversion fixes the midplane IAS and equal basin populations, so surface position
cannot explain its FCI correlation-driven change from a bonded state to separated H atoms. Use the 2-RDM basin pair
probabilities and delocalization alongside surface and volume terms to ask what the IAS partition makes easier to
interpret. Treat HeH⁺ as the asymmetry case: compare the curved-surface population, normal traction, and exact
subsystem energy terms with the BO force $-dE/dR$, tracking any topology change rather than presuming one. In both
systems, the IAS must be recomputed from the FCI density at each geometry.

This is a stronger first check than using HeH²⁺ as a ground-state bond example. The HeH²⁺ $1s\sigma$ ground-state
curve is repulsive; its bound $2p\sigma$ vibrational state is excited and decays to the repulsive state (Ben-Itzhak
et al., [Phys. Rev. A 49, 1774 (1994)](https://doi.org/10.1103/PhysRevA.49.1774)). Keep HeH²⁺ for a later
excited-state/topology study with its lifetime and decay channel modeled explicitly.

The eventual reaction-level test should propagate a stated nuclear wavepacket on converged electronic BO surfaces,
with the field coupling and dissociation observable defined independently. Compare an IAS-based reduced account
(for example, basin charge transfer or integrated traction) against ordinary low-dimensional global descriptors.
Call the IAS useful if it provides a derived balance law or a robust compact predictor; do not describe it as
independent information beyond the full FCI state.

### Existing research prototypes and release gates

RFwB already has the relevant prototypes: `tools/research/rscan_h2p.py` scans the BO H₂⁺ density and basin properties
over $R$ and a small set of axial fields; `tools/research/ias_h2p.py` traces the curved meridional IAS and checks
its stress-traction force integral against the basin-volume Ehrenfest force; `tools/research/field_h2p.py` computes
the fixed-$R$ field response. Audit these results before writing a duplicate calculation. The archived
`build/papers/rscan-h2p-2026-11-30/h2p_rscan.json` has 54 records (18 $R$ values × 3 fields) and reaches only 10
bohr. A fresh Gaussian-basis run at RFwB commit `6af3420`, saved as
`build/papers/rscan-h2p-dissociation-audit-2026-12-03/h2p_rscan.json`, covers all 57 requested grid points (19 $R$
values from 1 to 12 bohr × 3 axial fields). It has complete basin-property payloads for 37 points; 14 report a
topology-coverage failure, and 6 stop during basin analysis/integration. Thus the missing grid endpoint is resolved,
but the dissociation scan is not yet topology-complete. A diagnostic recomputation of all 14 rejected points found
one or more extra axial $(3,-3)$ points outside the nuclear interval in every case, at $\rho=1.14\times10^{-10}$
to $1.67\times10^{-9}$ au, just above the configured $10^{-10}$ au topology floor. Each case still has a bond point
between the nuclei, with $\rho_{\mathrm{BCP}}$ from $2.02\times10^{-7}$ to $2.38\times10^{-2}$ au; the basin
preparation fails first on an adjacent nuclear/tail-attractor pair. This strongly implicates the known diffuse-Gaussian
tail extrema, rather than loss of the molecular bond point. Test basis/floor sensitivity while keeping the raw results.
Do not interpret these as physical topology changes, nor raise the floor without a reported charge-error bound.
As a basis-sensitivity check, the stored optimized Slater exponents from the earlier STO scan were evaluated with the
current axial-census code at these same 14 $(R,F)$ points. All 14 had exactly two nuclear attractors, no off-molecule
tail attractor, and an intervening BCP; the BCP locations/densities agree closely with the Gaussian results. The
archived full STO scan at RFwB commit `6c7dda9` contains all 57 rows, zero topology-coverage failures, and 50 full
basin-property payloads; its 7 remaining rows fail angular quadrature at larger $R$. This supports a Gaussian-tail
artifact diagnosis for the topology misses, while leaving high-$R$ basin integration unresolved.
The 6 remaining incomplete rows (R=7 bohr at F=0 and 0.001; R=8 bohr at F=0 and 0.001; R=10 and 12 bohr at
F=0) fail in `rfwb_integrate_volume_axial` with status 7, reported as iterative-solver/adaptive-integrator
nonconvergence. Keep the affected volume-derived properties missing until that integration is made reliable.

The finite-basis real-field eigenvectors from `field_h2p.py` are useful for weak-field density response, but they do
not provide Stark-resonance ionization widths. They cannot establish the selected static barrier-suppression threshold
by themselves. `ias_h2p.py` demonstrates the general curved-surface traction calculation at its sampled geometry;
the next review should extend the force/topology comparison across $R$, then to finite-mass HD⁺ and transverse-field
surfaces. Keep the research prototype separate from the production C17/WL/WL+C contract until it is independently
validated.

The production QTAIM package already has `qtaim_ias_gauss_maxwell_zero_ode` in C17, native-WL
`qtaimIASGaussMaxwellZeroODE`, and WL+C `qtaimCIASGaussMaxwellZeroODE` wrappers. They solve bounded 2D zero-flux
IAS patches and report area/zero-flux diagnostics. Reuse this surface representation; the missing production capability
for the proposed mechanics comparison is electronic quantum-stress traction and virial integrated over the actual
curved IAS, with its local normal and quadrature exposed consistently in all three stacks. The existing `G` stress
routine is Maxwell stress, not the electronic Bader stress, so keep those tensors separate.

### Publication-level target: a causal QTAIM account of full-`L_chem` dissociation

The central question is not whether finite nuclear mass changes a basin. Multi-component QTAIM already extends
real-space basin analysis to quantum nuclei, and published non-BO studies report isotope-dependent topological and
atomic-property changes. Nor is full three-particle H$_2^+$ laser dynamics alone new: a full-dimensional
three-particle time-dependent Schrödinger calculation with a time-dependent surface-flux method has been published.
The candidate contribution is the missing connection between a specified full electron–nuclear `L_chem` state,
time-dependent QTAIM subsystem balances, and charge-resolved dissociation outcomes. Treat this as a candidate gap,
not a novelty claim, until the literature review is complete. Relevant primary sources include Goli and Shahbazian's
[non-BO MC-QTAIM isotope study](https://doi.org/10.1016/j.comptc.2014.07.019), their [MC-QTAIM framework
preprint](https://arxiv.org/abs/2109.15008), and Zhu's [full-dimensional H$_2^+$ dissociative-ionization
calculation](https://doi.org/10.1103/PhysRevA.102.053109).

The working hypothesis is that, for a stated initial state and controlled mass/field changes, the time-integrated
electron transfer across a moving QTAIM IAS will provide a converged subsystem account of the asymptotic fragment
charge branch. It must be tested; neither a curved IAS nor a stress sign by itself establishes that claim. For the
electron marginal density $\rho_e(\mathbf r,t)$, define the time-dependent IAS from that density and its basin
assignment. Continuity gives the exact moving-boundary identity

$$
\frac{dN_A}{dt}=-\int_{\partial\Omega_A(t)}
\left(\mathbf j_e-\rho_e\mathbf v_S\right)\cdot\mathbf n_A\,dS,
$$

where $\mathbf n_A$ is outward from basin $A$ and $\mathbf v_S$ is the IAS velocity. This is an accounting law,
not a claim that the IAS physically causes dissociation. A causal interpretation needs controlled interventions in
the Hamiltonian (at minimum isotope mass and applied field), an independently computed asymptotic nuclear/fragment
channel probability, and a predictive relation that holds for withheld field and isotope cases. Track ionization as
a separate channel. A detector measures fragment outcomes, not an IAS; the QTAIM quantities are calculated from the
state selected by the model.

For the one-electron HD$^+$ test, calculate the asymptotic channel probabilities
$P_{\mathrm{H^0+D^+}}$, $P_{\mathrm{H^++D^0}}$, and $P_{\mathrm{ion}}$ by channel projection or converged outgoing
flux, independently of the QTAIM integration. In the nonionizing, well-separated limit, the nuclear-marginal
electron population of the H basin is expected to approach $P_{\mathrm{H^0+D^+}}$ (and that of D to approach
$P_{\mathrm{H^++D^0}}$), up to quantified residual overlap and any excited neutral channels. This gives a sharp
closure test: compare the independently obtained branch probability with the initial basin population plus the
time integral of the relative-current boundary term. For field-free H$_2^+$ from a symmetric initial state, equal
branching is a symmetry control; HD$^+$ and controlled fields supply the symmetry-breaking interventions. The
asymptotic mapping is a testable limit, not an assumption to impose at finite separation.

Because the project climbs cumulatively from $\mathcal L_{\mathrm{BO}}$ to $\mathcal L_{\mathrm{chem}}$, solve the state
and recompute its QTAIM partition at every rung; do not add surface changes as though topology were a linear operator.
For a chosen scalar or field-derived outcome $X$, report both successive-rung changes and non-additive contrasts.
For example,

$$
\Delta_{\mathrm{isotope}\times F}X=
[X(\mathrm{HD^+},F)-X(\mathrm{HD^+},0)]-
[X(\mathrm{H_2^+},F)-X(\mathrm{H_2^+},0)]
$$

tests whether the field response differs between the isotopologues. This contrast includes mass, exchange-symmetry,
and heteronuclear effects; it is not a pure mass effect. If separating those mechanisms is needed, add a clearly
labeled equal-charge, distinguishable-nucleus control and an exchange-symmetry control rather than attributing the
whole contrast to mass alone.

Use finite-mass H$_2^+$ and HD$^+$ as the primary dynamical pair. The neutral H$_2$/HeH$^+$ singlet FCI calculation
above remains a useful clamped-BO control: H$_2$ tests the symmetry-pinned planar IAS, while HeH$^+$ tests a polar
curved IAS. It cannot carry the full-`L_chem` headline. For the primary pair, specify whether the QTAIM field is the
nuclear-marginal electron density, a body-fixed conditional electron density at fixed nuclear configuration, or
the declared multicomponent $\Gamma_{\mathrm{MC}}$; compute and report these as distinct analyses if more than one is retained.
Do not infer a physical-space IAS directly from the diagonal of the full three-particle density without stating the
coordinate space, measure, metric, and basin rule.

“Full `L_chem`” must name the terms actually present in the propagated Hamiltonian and state. The current H$_2^+$
summit model is not that calculation: it is a fixed-nucleus finite variational model, and its reported radiative
contact term omits recoil and higher radiative orders. The current public interface also does not expose a
time-dependent full state, particle-resolved three-RDMs, or a moving IAS mesh. Build the claim rung by rung, state
which terms are active, and do not label a truncated model “full.” Any new C17 implementation must remain
thread-safe and reentrant: state is call/context-owned, there is no mutable global state, parallel OpenMP kernels do
independent work, and reductions preserve a fixed accumulation order. Mirror validated mathematics in native WL and
WL+C before presenting the capability as part of QTAIM.

**Research-code status, 2026-12-03:** the RFwB prototype `tools/research/driven_h2p.py` contains a finite-basis,
clamped-nuclei H$_2^+$ TDSE, complex state evolution, instantaneous QTAIM IAS/current/surface-velocity evaluation,
and continuity/Reynolds closure gates. The companion `tools/research/h2p_mori_kernel.py` now computes one exploratory
fixed-reference $R=2$ basin-population Mori kernel and reconstructs its equilibrium $q$ autocorrelation. Its
handoff is `/home/ecbrown/src/rfwb-open-atom-mori/docs/status/handoff-2026-12-03-open-atom-mori.md`. The
direct-spectral/Volterra reconstruction residual is $1.93\times10^{-5}$, but the surface-current versus $i[H,q]$
operator residual is still $0.170$ in the Kubo–Mori-weighted norm ($0.818$ unweighted; $8.5\times10^{-6}$ in the
g/u block). The lowest g/u pair contributes $93.35\%$ of q covariance but only $23.07\%$ of the commutator-force
norm squared. A 48-state spectral cutoff recovers $99.888\%$ of q covariance and gives a q-correlation RMS difference
of $8.63\times10^{-4}$, while its kernel remains $35.4\%$ RMS from the full 63-state kernel. This is a spectral
cutoff result in one basis, not basis convergence; it shows that q-correlation agreement alone does not establish
kernel convergence. These diagnostics do not establish a validated boundary-current interpretation.

The scalar kernel is for the equilibrium basin-population autocorrelation and does not by itself predict response to a
longitudinal electric field, which couples to the total dipole. A direct finite-basis $q$–dipole retarded
cross-susceptibility has been computed and checked against full retained-space CF4 propagation for two weak Gaussian
pulses. The relative RMS discrepancies are about $9.3\times10^{-7}$ at both tested field amplitudes, and the direct
response amplitude halves with the field. A joint Mori projection on $(q,\delta\mu_z)$ reconstructs its equilibrium
q–dipole response to $1.55\times10^{-5}$ relative RMS; the matrix correlation reconstruction error is
$1.48\times10^{-5}$ relative to the covariance norm. A 48-state cutoff retains $99.9835\%$ of the joint
covariance and gives a $6.72\times10^{-4}$ relative RMS difference in direct response, yet its kernel differs by
$49.4\%$ RMS from the 63-state kernel; the two-state joint covariance is rank-deficient. These same-basis active-space
checks do not establish basis convergence or validate the QTAIM boundary-current interpretation. Next resolve the
finite-basis current/commutator residual and its basis dependence, then broaden the vector-kernel cutoff study.
Derive the state-dependent moving-projector terms before adding nuclear dynamics. The production C17/WL/WL+C
capability remains a later, validated transfer.

For a publication-level result, require all of the following:

1. Independently derived moving-IAS kinematics and particle-current balance, including the surface-sweep term.
2. Converged three-body dynamics and QTAIM surface/basin integrals, with population and probability-current closure
   reported raw.
3. Separate asymptotic charge-resolved dissociation and ionization probabilities.
4. Isotope and field interventions, plus held-out cases showing whether the QTAIM boundary term adds predictive or
   mechanistic value beyond total energy, dipole, and nuclear-channel flux.
5. Term-by-term `L_chem` accounting with no topology or stress relation assumed in advance.

Use QTAIM as the atom partition in the central claim. Other descriptors may serve as prediction baselines; do not
make blanket negative claims about other partitioning methods without an explicit comparison and criterion.
After the mathematics and data pass independent review, prepare paired site explanations with a shared headline:
one in dyadic notation and one in $G_{4,4,0}$, including the explicit map between their objects. Keep the numerical
capability in the portable C17/native-WL/WL+C stack.

---

## Part 5: H2+ and HD+ finite-mass response

**H₂⁺ / HD⁺ finite-mass response handoff**

*Merged on 2026-12-11 from the main checkout's `MASS_RESPONSE_HANDOFF.md`. Its section "Tagged H transferability refinement" had not been committed before.*

Date: 2026-12-03
Status: fixed-R electron-density study is computed; independent mathematics/data/citation review passed; production site build succeeded (56 pages, zero problems); the writeup and figure were verified live with HTTP 200 on both configured mirrors. The next science rung is the H₂⁺ dissociation baseline, followed by field-dressed states and multicomponent Γ/RDM implementation.

- Custom-domain mirror: https://ericcbrown.com/QTAIM/hdp-mass-ramp/
- GitHub Pages mirror: https://ecbrown.github.io/QTAIM/hdp-mass-ramp/

### Question and result

At the same clamped geometry, H₂⁺ and HD⁺ have the same electronic Coulomb operator because both nuclei have charge +1. At finite mass, the nuclear kinetic operator carries the isotope masses. The systems therefore acquire different non-BO states even though no new electron-interaction term has been appended to the clamped-nucleus electronic Hamiltonian.

The RFwB study at fixed internuclear separation R = 2 bohr conditions the J = 0 full three-body state on that R and normalizes the body-frame electron density over the electron coordinate. It scales each physical nuclear mass as M_A(λ) = M_A/λ, with λ = 0 the shared clamped BO reference and λ = 1 the CODATA 2018 H/D masses. H₂⁺ is the identical-proton inversion-symmetry control. H and D are distinguishable; for HD⁺, midpoint inversion swaps unequal masses and does not preserve the finite-mass kinetic operator. This is not a vibrationally averaged density or a laboratory-frame rotational average.

With H at z = −1 bohr and D at z = +1 bohr, the physical-mass endpoint gives:

- HD⁺: N_D − N_H = +6.814425650 × 10⁻⁴ e.
- BCP / IAS axis shift: z = −4.131127374 × 10⁻⁴ bohr, toward H and expanding the D side.
- Reference-plane density contribution: +2.969483375 × 10⁻⁴ e.
- Moving-IAS contribution: +3.846830172 × 10⁻⁴ e.
- Direct-minus-split residual: −1.888 × 10⁻⁷ e; raw population closure: −1.990 × 10⁻⁶ e.
- H₂⁺ stays symmetric to roundoff, with |N_right − N_left| ≤ 1.12 × 10⁻¹⁶ e and z_BCP = 0.

The separate fixed-R, frozen-orbital DBOC control changes energy but leaves ρ, populations, BCP, and IAS unchanged. Do not add the DBOC scalar a second time to the full three-body state.

### Tagged H transferability refinement

For H₂⁺ → HD⁺, retain the left H nucleus and replace only its neighbor. The fixed-R
tagged electron population changes from exactly one half by reflection symmetry to
0.49965912799 in the refined calculation. The new IAS trace reaches 20 bohr. The
direct left and right integrals close to about 5 × 10⁻¹⁶ e, and the signed swept
region agrees between cylindrical and prolate integration. The baseline results above
used an IAS held flat beyond transverse radius 3.6 bohr and a different quadrature.
These checks measure convergence of the conditional perimetric states. An interval
bound on the continuum eigenfunction remains open.

The [manual derivation](manual/transferability.adoc#sec-minimum-particle-counts) gives
the exact exchange symmetry and the first three Taylor contributions for the specified
inverse-mass path. The [local research archive](build/transferability-ion-exact/)
holds the state vectors, scripts, normalization and closure checks, surface samples,
and coupled-perturbed coefficients.

### Scope limits

- The plotted topology is for the fixed-R conditional electron density ρ_{e|R}. It is not the MC-QTAIM Γ field and it is not the full electron one-particle marginal.
- For HD⁺, the planned nonrelativistic multicomponent field is Γ_MC(r) = ρ_e^(1)(r) + (m_e/M_H)ρ_H^(1)(r) + (m_e/M_D)ρ_D^(1)(r), with all one-particle marginals in a common frame. For H₂⁺, both identical-proton marginals contribute, with nuclear-spin / exchange sectors explicit.
- The H₂⁺ electron–proton–proton 3-RDM Γ_epp^(3) and HD⁺ electron–hydrogen–deuteron 3-RDM Γ_eHD^(3) must support validated contractions and separate results for 3D Γ-basin topology and joint internal-coordinate 3-RDM topology.
- Raw volume-integrated L(Ω) is not interpreted. Electron–nuclear cusps prevent the current generic Hessian quadrature from agreeing with the independent IAS surface-flux residual. A cusp-aware integration is required before claiming an L_BO + L_mass result.
- The C17 summit API already accepts weak axial and transverse field parameters, but its perturbative model is not a replacement for a general field-dressed state solution. The chosen first field protocol is a fixed molecular body frame, comparing longitudinal and transverse fields with the same field-free state.

### Numerical audit and artifacts

The workflow uses 11 nonzero λ samples and compares the solver-selected basis with +4 radial and +2 angular functions at every sample for both isotopologues. The run uses 22 worker processes with BLAS/OpenMP at one thread per worker. The generated mass-ramp JSON carries source hashes; the small website assets include the cumulative plots, density map, IAS traces, basis-difference plot, and CSV tables.

Research source and generated full data are in the RFwB worktree `work/hdp-mass-ramp`:

- `tools/research/hdp_mass_ramp_r2.py`
- `docs/status/hdp-mass-ramp-r2-handoff.md`
- `build/papers/hdp-mass-ramp-r2/` (ignored generated output)

The QTAIM site draft is `site/articles/hdp-mass-ramp.html`; its review record is `reviews/hdp-mass-ramp.md`. It presents the same physical result once in Cartesian dyadic form and once in Geometric Algebra G. The article and its data figures publish through both configured QTAIM mirrors after the independent review gate passes.

### Next implementation sequence

1. Validate and publish the fixed-R ρ result while keeping the L(Ω) limitation visible.
2. Add a particle-resolved one-body density-jet contract and mass-weighted Γ construction to C17, native Wolfram Language, and the WL+C bridge.
3. Expose full H₂⁺ epp and HD⁺ eHD 3-RDM contractions, topology, exchange / spin-sector metadata, and independent normalization checks.
4. Build the fixed-axis longitudinal/transverse field-dressed states and recompute QTAIM critical points, basins, surfaces, populations, and L only after the L integrator is validated.

---

## Part 6: Multicomponent QTAIM and RDMs

**Multicomponent QTAIM and RDM implementation handoff**

*Merged on 2026-12-11 from `MULTICOMPONENT_HANDOFF.md` on `dev-1.11.0`, combined with the main checkout's uncommitted edits to it.*

This note defines the scientific and software boundary for adding quantum nuclei and particle-resolved reduced density matrices (RDMs) to QTAIM. Read it with `AGENTS.md`, `CONVENTIONS.md`, and `HANDOFF.md` before changing the public API, the native Wolfram reference, or the Wolfram-to-C bridge.

### The evolving natural atom and natural interatomic surface

Use one shared time and specify the topology field \(f_k\), the spatial metric \(g\), the volume measure, and the state. For \(k\) joint particles on an unreduced slice, let \(X=(\mathbf x_1,\ldots,\mathbf x_k)\) and \(d=3k\). A regular natural atom \(\Omega_A(t)\) has dimension \(d\), and a regular natural IAS \(S_{A|B}(t)\) has dimension \(d-1\). Their histories add one dimension. The atom history includes the initial and final caps and its moving interfaces.

| View | Atom on a slice | IAS on a slice | Atom history | IAS history |
| --- | ---: | ---: | ---: | ---: |
| One-particle or physical-space field | 3 | 2 | \(3+1\) | \(2+1\) |
| Joint pair | 6 | 5 | \(6+1\) | \(5+1\) |
| Joint triple | 9 | 8 | \(9+1\) | \(8+1\) |

A physical-space marginal uses the first row independently of the number of particles in its parent state. Coordinates reduced by translation, rotation, or exchange carry their own measure and domain. A normalized unreduced state of an isolated molecule needs a specified center-of-mass state. Preserve the field, state, and coordinate representation in every slice, projection, or animation.

Start a calculation from the attractors and the verified edges between them. Build each edge from a density saddle and the two ascent branches from its positive-curvature eigenspace. Retain the other critical-point classes, their connectivity, boundary terminations, and unresolved candidates with the graph. In 3D this includes ring and cage points, which matter when descending through the basin or across an IAS. In the joint views the corresponding index and connectivity data carry the geometry beyond the molecular graph. Across time, continue regular branches and record where the spatial Hessian becomes singular or an endpoint changes. The existing sampled search and bond tracer are described in the [C interface](include/QTAIM.h). Their count and local tests are diagnostics. A proof of completeness requires covering the declared search domain and accounting for its exterior or boundary.

On a regular time slice the volume chart uses descent from a launch surface with \(d-1\) labels and one trajectory parameter. At a nondegenerate density saddle with one positive and \(d-1\) negative curvatures, ascent has a \((d-1)\)-dimensional stable manifold. Reversing the trajectories gives the IAS chart from the saddle. A small launch sphere on that manifold supplies \(d-2\) angular labels, and descent supplies one trajectory parameter. In 3D this is radiation from the bond critical point with a circle of initial directions. In 9D the launch sphere is \(S^7\). The negative Hessian eigenspace gives the tangent plane at the saddle. At finite radius on a curved IAS, the launch must follow the stable manifold. Use several charts where faces meet, a chart loses transversality, or symmetry creates critical sets. [Bader's gradient-trajectory construction](https://www.chemistry.mcmaster.ca/aim/aim_2.html)

#### Finding bond-saddle directions from an attractor

For a smooth density, write \(f(r,n)=\rho(a+rn)\) for attractor \(a\), radius \(r>0\), and direction \(n\) on the unit sphere. A spherical-harmonic expansion of \(f(r,\cdot)\) can seed angular stationary branches. For any tangent variation \(\delta n\) with \(n\cdot\delta n=0\), the chain rule gives \(\delta_n f=r\,\nabla\rho\cdot\delta n\). The radial derivative is \(f_r=n\cdot\nabla\rho\). Thus

\[
 \nabla_{S^2}f=r(I-nn^{\mathsf T})\nabla\rho,\qquad
 \nabla\rho=n f_r+\frac1r\nabla_{S^2}f .
\]

An angular stationary point is a full density critical point precisely where its radial derivative also vanishes. Along a smooth angular ridge, let \(\theta(r)\) be local angular coordinates with \(f_\theta=0\) and angular Hessian \(B=f_{\theta\theta}\prec0\). Then

\[
 \theta'(r)=-B^{-1}f_{\theta r},\qquad
 \frac{d}{dr}f(r,\theta(r))=f_r,\qquad
 \frac{d^2}{dr^2}f(r,\theta(r))=f_{rr}-f_{r\theta} B^{-1} f_{\theta r}.
\]

At a radial zero, positive reduced curvature gives one positive and two negative curvatures in the full Hessian. The two bond-path directions are the signs of its unique positive-curvature eigenvector. Trace both branches uphill to identify their attractors. A local multipole truncation proposes directions. A complete count needs coverage of all relevant angular branches and their bifurcations or a separate domain-wide root count. On a site with threefold symmetry, \(\lvert m\rvert=3\) is the first allowed nonzero azimuthal harmonic. It can seed a triplet of directions related by rotation. Pair searches can run without a distance cutoff, while a separate density search covers hollow regions and off-nuclear attractors. Verified field symmetry allows projection of equivalent results.

The same derivative split holds on \(S^{d-1}\) with the declared spatial metric in orthonormal linear coordinates. The ridge Hessian then has \(d-1\) angular directions. In three dimensions the Cerjan–Miller and Baker saddle searches are useful refinement alternatives when applied to \(-\rho\). Their index-one energy saddle corresponds to one positive density curvature. The two uphill density traces still give the graph endpoints. [Cerjan–Miller](https://doi.org/10.1063/1.442352) · [Baker](https://doi.org/10.1002/jcc.540070402)

#### The spacetime Jacobian and moving flux

Write a time-preserving volume chart as \(\Phi(t,\xi)=(t,X(t,\xi))\), using the same time units in the domain and image. Its differential is

\[
D\Phi =
\begin{pmatrix}
  1 & 0 \\
  \partial_t X & D_\xi X
\end{pmatrix},
\qquad
\det D\Phi=\det D_\xi X .
\]

Expansion by the first row gives the determinant. For a nonconstant volume density, include its ratio between image and domain in the change of measure. The time column still enters the side geometry. For an IAS given by \(F(t,X)=0\), with interior \(F<0\), differentiate \(F(t,X_S(t))=0\) along a boundary path to get

\[
\partial_t F+d_XF(\partial_t X_S)=0,
\qquad
n=\frac{\nabla_g F}{\lVert\nabla_g F\rVert_g},
\qquad
u_n=-\frac{\partial_t F}{\lVert\nabla_g F\rVert_g}.
\]

For a density \(p\) with physical current \(\mathscr J\), source \(s\), and fixed spatial volume measure, integrate \(\partial_t p+\operatorname{div}\mathscr J=s\) over the moving atom. Motion of the side adds \(pu_n\) to the rate of the cap integral. The divergence theorem gives the outward current term. Together they give

\[
Q(t_1)-Q(t_0)
+\int_{t_0}^{t_1}\!\int_{\partial\Omega_A(t)}
  (\mathscr J\cdot n-pu_n)\,dS\,dt
=\int_{t_0}^{t_1}\!\int_{\Omega_A(t)}s\,dV\,dt ,
\qquad Q(t)=\int_{\Omega_A(t)}p\,dV .
\]

Include each side patch and every finite-domain boundary in the surface integral. In general coordinates use the declared measure and corresponding flux form. The slice rule \(\nabla_g f_k\cdot n=0\) specifies the partition. Evaluate the physical side flux, cap changes, and sources separately. A flow whose evolution parameter also moves the time coordinate has its own vector field and volume form. Its log Jacobian evolves by the divergence in that full volume form.

#### Critical events and the \(4\times4\) Hessian

Use \(\tau=ct\) for space and time in the same units. A physical-space critical event in \((\tau,\mathbf x)\) uses a \(4\times4\) Hessian. In a declared frame or foliation, \(J^0\) or the normal component of the physical current can supply the topology scalar. A joint field uses all time–particle and interparticle blocks of its \(7\times7\) or \(10\times10\) Hessian.

The existing C and Wolfram \(4\times4\) inertia routines classify a supplied matrix, with an undetermined sign where the numerical test cannot resolve curvature. A spacetime search still needs time and mixed derivatives from the evolving state and a search or continuation step to locate the events. There are five nondegenerate Hessian types. Including every Hessian rank gives \(\sum_{r=0}^{4}(r+1)=15\) inertia classes, since for each rank \(r\) the positive count can be any of \(0,\ldots,r\). Degenerate critical geometry depends on more than the inertia.

Let \(X_\star(\tau)\) be a branch with \(\partial_X f_k=0\) and invertible spatial Hessian \(A=\partial_X^2 f_k\). Differentiating the slice critical-point equation and the critical value yields

\[
0=b+A X_\star',\qquad b=\partial_X\partial_\tau f_k,\qquad
\frac{d}{d\tau}f_k(\tau,X_\star)=\partial_\tau f_k .
\]

The branch reaches a spacetime critical event when \(\partial_\tau f_k=0\). At that event complete the square in the Hessian quadratic form, with variations \(u\) in time and \(v\) in space:

\[
 f_{\tau\tau}u^2+2u b^\mathsf{T}v+v^\mathsf{T}Av
 =(v+A^{-1}bu)^\mathsf{T}A(v+A^{-1}bu)
  +(f_{\tau\tau}-b^\mathsf{T}A^{-1}b)u^2 .
\]

The sign of \(f_{\tau\tau}-b^\mathsf{T}A^{-1}b\), the second derivative of the critical value along the branch, adds the time direction to the inertia of the spatial block. Report the inertia of the real quadratic form and the coordinate and frame conventions. A zero Schur complement calls for higher variation along the branch. A singular spatial block calls for a local degeneracy or bifurcation analysis. In a stationary field, a nondegenerate slice critical point persists as a critical line with a time null direction. [Haynsworth's inertia formula](https://doi.org/10.1016/0024-3795(68)90050-5)

For example, take a translating Gaussian with a varying peak \(f=\exp[a\tau^2/2-(X-V\tau)^\mathsf{T}K(X-V\tau)/2]\) and \(K\) positive definite. At \((0,0)\), \(A=-K\), \(b=KV\), and \(f_{\tau\tau}=a-V^\mathsf{T}KV\). Completing the square cancels the translation term and leaves time curvature \(a\). When \(a=0\), the translating peak is a critical line, despite the negative time diagonal at a fixed \(X\) for \(V\ne0\).

#### Frame orientation, quantities, and geometric export

Store a reference point, oriented frame, and time continuation for each volume or IAS patch. At a regular IAS the outward normal selects the side. A 3D IAS still has an in-plane angle, the yaw of the frame. In higher dimensions keep the rotation of the whole tangent frame. When curvature is repeated, carry the eigenspace and a frame transport rule. Changing the frame rotates vector and tensor components and leaves scalar integrals unchanged. Pull back density, current, kinetic densities, stress, traction, and volume or area form to the same chart. Across states, a chart correspondence is valid on the common patches with the declared alignment and measure.

In Lengyel's physical-spacetime PGA, a critical event is a homogeneous point \(P\). For independent ideal directions \(u_1,\ldots,u_k\), the blade \(P\wedge u_1\wedge\cdots\wedge u_k\) gives the affine tangent \(k\)-flat through that event. This encodes the tangent geometry of every Hessian signature. Store the Hessian or its curvature data with the blades. A straight connection uses \(P_1\wedge P_2\), and a curved path uses an oriented parametric curve or an ordered set of segments. Record whether the curve traces the slice critical set or follows a specified gradient or current field, and evaluate its causal character from its tangent and the spacetime metric. The joint \(9+1\) geometry requires a higher-dimensional exterior representation or a declared projection to physical spacetime. [Lengyel's projective spacetime algebra](https://terathon.com/blog/relativistic-inertia.html)

Use this convention for new derivations, solvers, and graphics. The implementation status below identifies the paths available today.

### Current status

- The production `qtaim_wfn` topology, critical-point, and basin routines operate on the electronic one-particle density. The C API has an electronic active-space 2-RDM path; it does not have proton/electron mixed RDMs, a three-particle RDM, or a general MC-QTAIM Gamma-basin pipeline.
- `qtaim_dirac_polar_mth` returns the electron-sector density `Gamma_e = J_e^0 = psi† psi >= 0`. It may vanish at nodes. It is not a mass-weighted electron-plus-nuclear density.
- The optional `qtaim_sector_plugin.eval_osmotic_ga44` callback is provider-defined and is not connected to QTAIM critical-point or basin analysis. Compton/Erf helpers and horizon metadata are likewise not an active basin path.
- The separate `rfwb` research solver stores the full three-body variational coefficients and exposes the midpoint electron marginal and a center-of-mass mass-weighted Gamma. Its current accelerated API returns Gamma component **values** for `order == -1`, and total Gamma jets for orders 0–2. It does not expose species-resolved derivative jets or pair-/three-body RDM factors for QTAIM.

### Keep these mathematical objects distinct

For a nonrelativistic multicomponent state in a common body-frame coordinate, define the species number-density marginals `rho_s^(1)(r)` and

```text
Gamma_MC(r) = sum_s (m_e / m_s) rho_s^(1)(r) >= 0.
```

This is the scalar field whose three-dimensional zero-flux basins define the MC-QTAIM partition. The mass factors are part of this field definition. `Gamma_MC` is nonnegative; it is not guaranteed strictly positive. The electron density `rho_e(r)` and `Gamma_MC(r)` are distinct fields at finite masses and must be labeled by state, frame, and normalization.

For the full non-Born–Oppenheimer three-particle states, distinguish the two RDM hierarchies:

- **H2+ (`e,p,p`):** `gamma_e^(1)` and `gamma_p^(1)` have traces 1 and 2; `Gamma_ep^(2)` is the electron–proton pair RDM and `Gamma_pp^(2)` the ordered proton-pair RDM; `Gamma_epp^(3)` is the full three-particle RDM. In ordered particle-counting normalization, their traces are 2, 2, and 2, respectively, for `Gamma_ep^(2)`, `Gamma_pp^(2)`, and `Gamma_epp^(3)`. The normalized joint probability `|Psi(r_e,r_p1,r_p2)|^2` instead integrates to 1. The proton coordinates obey the spatial exchange condition selected jointly with nuclear spin and rotation.
- **HD+ (`e,H,D`):** `gamma_e^(1)`, `gamma_H^(1)`, and `gamma_D^(1)` have trace 1; `Gamma_eH^(2)`, `Gamma_eD^(2)`, and `Gamma_HD^(2)` are pair RDMs; `Gamma_eHD^(3)` is the full mixed-species three-body RDM. Each mixed-species RDM has trace 1 in particle-counting normalization here. H and D are distinguishable; there is no H–D exchange constraint.
- **Neutral H2 isotopologues (`e,e,X,Y`; `X,Y` in H, D, T):** the Wave 4 series is H2, HD, D2, HT, DT, and T2, with two electrons and both nuclei quantum. Keep `Gamma_ee^(2)`, the electron–nucleus pair blocks (`Gamma_eH^(2)`, `Gamma_eD^(2)`, or `Gamma_eT^(2)`), and the nuclear pair block distinct. The all-particle species-resolved four-body RDM may be denoted `Gamma_eeXY^(4)`; it is not a conventional electronic 4-RDM, since there are only two electrons. The normalized joint probability `|Psi(r_e1,r_e2,R_X,R_Y)|^2` integrates to 1; its equal-time Cartesian domain has 12 spatial dimensions, and a common-time field has 13 dimensions. For H2, D2, and T2, nuclear exchange symmetry is coupled to nuclear spin and rotation; mixed-isotope pairs are distinguishable. The H–H channel has electron–proton and proton–proton RDMs, while the D/T channels retain their corresponding electron–deuteron/triton blocks.

For the three-particle ions, the normalized diagonal of the full 3-RDM is a probability on nine Cartesian particle-position coordinates at a chosen time. Evolution on a common foliation gives nine joint spatial coordinates and one shared time. Contracting a coordinate yields a pair RDM, and further contractions yield the species one-body marginals. `Gamma_MC` depends on the one-body marginals. The pair and three-body RDMs retain correlations.

State the RDM normalization convention in every API and data file. Under particle-counting normalization, one-body traces are `N_s`, same-species two-body traces are `N_s (N_s - 1)`, and mixed-species two-body traces are `N_s N_t`. A unit-normalized joint probability is a different but related convention. For H2+, the proton 1-RDM has trace 2 and an ordered proton–proton 2-RDM has trace 2; an unordered-pair probability can instead be normalized to 1. Never silently compare these conventions.

`Gamma_MC` depends on one-body marginals. Pair and three-body RDMs encode correlations that explain and enrich the result; they are not extra additive terms in `Gamma_MC`. Ordinary QTAIM topology is the topology of a three-dimensional one-body field. Topology of the full joint density is a separate configuration-space problem. For a three-particle scalar state, after center-of-mass and rotational reduction one can use the three interparticle distances as internal coordinates, together with the triangle domain, the correct internal-coordinate measure, boundary conditions, and an explicitly derived critical-point interpretation. H2+ additionally identifies configurations under proton exchange; HD+ does not identify H and D. A low-rank or natural-function “factor” decomposition of a 3-RDM must name its representation and is not a unique physical topology on its own.

The clamped mass-only HD+ model uses fixed nuclear parameters. The fixed-R transferability benchmark instead conditions a full quantum three-body state on the prescribed separation and analyzes its resulting three-dimensional electron density. The full joint calculation retains separation and both nuclear coordinates before any symmetry reduction. It defines its joint surface with an explicit metric, probability measure and exchange convention. Use the [joint transferability formulation](manual/transferability.adoc#sec-joint-transfer-foundation) for the action and moving-boundary comparisons.

For systems with identical particles, label species and exchange sectors explicitly. H2+ contains two identical fermionic protons; spatial exchange symmetry is coupled to nuclear spin and rotation. HD+ contains distinguishable H and D nuclei. In a spin-free, equal-mass Coulomb model, removing the proton-identical-particle label does not change the nodeless symmetric ground-state spatial solution. That is a useful null control. An exchange-odd state is a different state/sector and must include its spin and angular-momentum assumptions; it is not a density term added to the ground state.

### Implementation contract across the three stacks

1. **C17 public API:** add an explicit multicomponent state/field handle and a separate result type. Do not encode `Gamma_MC` as a fictitious electron `qtaim_wfn`, and do not reuse `qtaim_atom_result.N`, `q`, `G`, `K`, or `L` with electron meanings. Expose species labels, masses, particle counts, exchange/statistics metadata, coordinate frame, RDM order/normalization, and per-component values. Keep existing electron APIs stable.
2. **Topology and basin properties:** derive critical points and zero-flux surfaces from `Gamma_MC`; integrate each species' property density over those same basins. Report raw component and total populations, `L_s`, their raw sum, and an independently evaluated Gamma surface-flux residual. Never infer one basin population from closure. Implement a separate joint-configuration topology entry point for the full three-body density; it must report the coordinate chart, measure, exchange constraints, and domain boundaries.
3. **Native Wolfram Language:** implement both topology paths and the same result schema natively, with exact/arbitrary-precision evaluation where practical. Make RDM contractions, traces, permutation symmetry, and the `rho -> Gamma_MC` mass limit inspectable.
4. **WL+C bridge:** bind both topology paths through `ForeignFunctionLoad`; compare C/native-WL results on the same state, coordinate chart, and RDM convention. The bridge must not reinterpret C-only callbacks or hide the field source.
5. **Parallel execution:** parallelize independent point, tensor, and quadrature kernels with OpenMP. Keep component accumulation and reductions in a fixed documented order for serial/threaded reproducibility. Avoid nested parallel regions in the electronic/nuclear solver and QTAIM integrator.

### Validation gates before plots or publication

- RDM traces and all contraction identities hold at the stated normalization.
- Same-species permutation symmetry/antisymmetry and H2+ nuclear-spin/rotational exchange selection are enforced; HD+ uses distinguishable H and D labels.
- Joint-density critical points/topology are invariantly reported with their internal-coordinate chart, measure, exchange quotient, singular/collision boundaries, and convergence checks; do not present grid-cell extrema as certified critical points.
- Component density jets sum to the total Gamma jets in one frame and coordinate convention.
- `integral Gamma_MC = sum_s (m_e/m_s) N_s` and the raw basin-population closure are reported, not forced.
- Each component's basin `L_s` is compared against its own surface flux on the Gamma-defined boundary; the raw total is reported even when numerical cancellation remains.
- The infinite-nuclear-mass / clamped limit recovers the appropriately normalized electron-field analysis; equal-mass labeled and physical exchange-even ground states agree as a null control.
- Basis, quadrature, surface, and thread-count convergence are shown. C/WL parity is a cross-implementation check, not an independent science reference.
- A page review is not marked passed until an independent derivation, numerical provenance audit, and citation audit are recorded.

### Ordered result set

1. Use the fixed-R=2 bohr conditional HD+ finite-mass result as a spatial benchmark. Label the clamped control and the conditional electron density from the three-body state explicitly.
2. For full non-BO `J = 0, v = 0` H2+ and HD+, show the 3D topology of `Gamma_MC`, each particle-resolved one-body contribution, and pair-correlation maps derived by contracting the 3-RDM.
3. Also report the topology of `Gamma_epp^(3)` for H2+ and `Gamma_eHD^(3)` for HD+ in a declared internal-coordinate representation. These are distinct configuration-space results, not extra 3D QTAIM basins. Apply the H2+ proton-exchange condition and the distinguishable H/D coordinates in HD+.
4. Add the equal-mass labeled/exchange-even null control, then any exchange-odd sector only as a separately specified state with valid spin/rotational quantum numbers.
5. **Wave 4:** extend the same isotope-controlled strategy to neutral H2, HD, D2, HT, DT, and T2. Compute the species-resolved pair RDMs and contractions, then the full all-particle four-body joint density and its 12D equal-time topology (13D with one shared time), with a separate 3D marginal QTAIM analysis. Preserve isotope-specific masses, nuclear spin/statistics, and exchange conditions; report normalization and contraction residuals. This is not the conventional electronic 4-RDM. Keep the H4^3+ tetrahedral/Td project in Wave 5.

For a 3-RDM “factor” or low-rank component, report whether it is a contraction, a symmetry/permutation component, or a numerical decomposition (including its basis and normalization). Only the complete state-derived density and its well-defined marginals have a direct physical interpretation; an arbitrary decomposition factor's topology is representation-dependent.

Primary references for the definitions and exchange constraints:

- [Gharabaghi and Shahbazian, “Incorporating nuclear vibrational energies into the ‘atom in molecules’ analysis: An analytical study” (2016)](https://arxiv.org/pdf/1611.04608), especially the MC-QTAIM mass-weighted Gamma and species one-particle densities.
- [Goli and Shahbazian, “The Two-Component Quantum Theory of Atoms in Molecules (TC-QTAIM)” (2013)](https://arxiv.org/abs/1310.5086), on second-order RDMs and particle localization/delocalization.
- [Schiller et al., “Quantum state preparation of homonuclear molecular ions enabled via a cold buffer gas” (Phys. Rev. A 95, 043411 (2017))](https://doi.org/10.1103/PhysRevA.95.043411), on H2+ proton exchange, nuclear spin, and rotational sectors.

---

## Part 7: H2+ dissociation control and the internuclear plane

**H₂⁺ dissociation control and the internuclear plane: handoff**

*Merged on 2026-12-11 from `IAS_CONTROL_HANDOFF.md`, untracked in the main checkout until then. Its opening states its authorship and review status.*

Written by Claude (Claude Code) on 2026-12-03, for Codex or any other agent to resume. Repository `HEAD` was
`20ba34e`. `FIELD_RESPONSE_HANDOFF.md` already had uncommitted changes, which this session did not edit. It was
changed again by other work during this session (modified 13:27 on 2026-12-03) and now has its own sections on pulse
control and on the fixed-`R` boundary identities. Read its current text; where its plan and the next steps below differ,
settle that with the maintainer. Claude did not check its new citations or run results.
Nothing was committed or pushed. This session left this file untracked and added a two-line pointer to it in
`AGENTS.md` (not requested explicitly; revert it if the maintainer prefers).

Read this with [FIELD_RESPONSE_HANDOFF.md](#part-4-field-response), which sets the observables, the release gates and
the requirement to show a topology–reaction link before using an optimizer.

### The maintainer's questions

1. For clamped-nucleus BO H₂⁺, is the optimal non-ionizing pulse that promotes dissociation related to properties of
   the interatomic surface (IAS) as a function of `R`? Is there a topological manifestation, beyond the whole-system
   one, in a simple laboratory experiment? The maintainer pasted a Gemini answer claiming yes, for review.
2. Is there an ideal applied field (Pontryagin and/or HJB, not restricted by known experiments) that maximizes
   dissociation and is also tied to an IAS term?
3. Is the optimal dissociation control determined from the wavefunction the same as, or different from, one determined
   from IAS properties? The maintainer then asked for the numerical test of this to be set up and run.
4. For `ℒ_chem` and H₂⁺: does a time-dependent `Ψ_chem` uniquely determine the IAS? Does the IAS with all `ℒ_chem`
   terms uniquely determine `Ψ_chem`?
5. The same two questions with all particles quantum.

### Short answers given to the maintainer

- **Question 1:** much of the fixed-`R` algebra is right, but no distinctly topological laboratory effect is shown. In
  clamped symmetric H₂⁺ the field-free IAS is the mirror plane, so the results are symmetry-plane and half-space
  results. "Optimal pulse" is undefined without an objective, field constraints and nuclear dynamics.
- **Question 2:** conditionally yes. In the two-state model with moving nuclei the Pontryagin field has an exact
  mirror-plane integral of the state and costate together. It is not a law in `ρ` alone, and the plane is not the IAS of
  the driven density.

The full pasted Gemini answer is in `build/handoff/ias-control-2026-12-03/gemini-answer.md` (ignored by Git, local to
this machine). It is the text under review, not a source.

- **Question 4:** `Ψ_chem(t)` fixes the IAS where one exists (regime, density and frame specified), many-to-one. The
  converse fails at one instant even with all terms; from a time history it holds up to global phase in the fixed-`R`
  two-state model and is open in full space.

- **Question 5:** with `e, p, p` all quantum, `Ψ_chem` alone selects no IAS. A frame, an axis rule and a field must be
  added; with identical protons and an unoriented axis the one-body fields are always mirror-even. The converse is no,
  even for a full time history.

### The second handoff on the same questions

[IAS_OPTIMAL_CONTROL_HANDOFF.md](#part-8-ias-optimal-control-audit) appeared during this session. Claude did not write or
edit it. It records its author as Gemini, in an Antigravity CLI session whose model selector read "Claude Sonnet 5.5",
so do not count it as a review by a different model. Its blindness to this work was not established.

Compared by reading it, without running its script (which uses a different radial method, shooting):

- Its plane identity for the state–costate coherence is the same as the one below. Its `D = −z`, `ε` correspond to a
  different sign convention for the field.
- Its energies at `R = 8`, and its `T_g` at `R` = 3, 6 and 8, agree with this session's output to about four digits.
- Its loser-side threshold populations at `R` = 3, 6 and 8 (0.083, 0.011, 0.0018) agree with
  `(1 − asymmetry)/2` from this session's threshold (0.083, 0.0107, 0.0018).
- It states that a π pulse gives yield near 1; this file treats unit-yield degeneracy as not proven.
- It adds material not covered here: the `κ`-window analysis of the nuclear maximum, a charge-asymmetry objective
  written as time-integrated plane flux, and a field-amplitude scale estimate. Claude did not check those.

The maintainer may want the two files merged. Neither has been reviewed.

### Status of each kind of statement below

- **Computed:** exact prolate-spheroidal solution of clamped H₂⁺ (Legendre and Laguerre bases), at selected `R`.
- **Derived:** algebra from that model. Not independently re-derived and not reviewed.
- **Not computed (Questions 1–2):** nothing for HD⁺ at that stage. Two-state H₂⁺ and HD⁺ tests were run later; see below.
- **Unverified:** no primary source was read for it.

None of this meets the site's review gate. It is one agent's check with its own solver.

Validation of that solver, at `R` = 2, 3, 4.8, 6, 8, 10, 12 and 15 bohr unless stated: the Green identity reproduces
`ΔE` to the seven printed digits; the force balance matches the finite-difference force to better than `1e-9`
hartree/bohr; at `R` = 2, 4.8, 8 and 15 the relative nuclear-cusp residual is below `4e-9` and the threshold agrees
between basis sizes 28 and 40.

### Reproducing the numbers

The scripts are in `build/handoff/ias-control-2026-12-03/` (ignored by Git, so local to this machine):
`h2p_check.py`, `h2p_check2.py` and their `.out` files. They need Python with NumPy only (run with NumPy 2.5.4); each
output was regenerated from these copies. They are research checks in Python: moving them into tracked tests or
examples needs the maintainer's approval (`CONVENTIONS.md`).

- `h2p_check.py`: g and u states, midplane integrals, Green identity, proton force balance, asymptotic ratios,
  nuclear-maximum threshold, and some characteristic `R` values.
- `h2p_check2.py`: nuclear cusp residual, basis sizes 28 and 40, half-space asymmetry at threshold, H/D 1s gap.

### Setup and notation (atomic units)

Protons at `z = ∓R/2`; `S` is the plane `z = 0`; basin B is `z > 0`. `ψ_g` is 1σ_g, `ψ_u` is the first odd σ state
(1σ_u, also written 2pσ_u; Gemini wrote 2σ_u⁺), with `ψ_u > 0` for `z > 0`. `E_g`, `E_u` are electronic energies and
`ΔE = E_u − E_g`. `F(t)` is the applied field along `z`. `s_gu = ∫_B ψ_g ψ_u dV` (tends to 1/2). `z_gu = <ψ_g|z|ψ_u>` (tends to `R/2`). The electron's field
coupling is `+F(t) z`. `T_g`, `T_u` are the integrals of the electronic stress `σ_zz` over `S` (`𝒯` in the replies).
With the normal `n = +z`, `T` is `F_IAS,∥` of `FIELD_RESPONSE_HANDOFF.md`, and it is the electronic stress force on
basin B, whose outward normal is `−z`. Below, `τ` is the final time, and `Φ_B` is the force on proton B.

### Question 1: what holds

Computed or derived, for the field-free fixed-`R` states:

- On `S`: `σ_zz(g) = (1/4) ∂_z²ρ_g` and `σ_zz(u) = −(1/2)|∂_zψ_u|²`. The integrals satisfy `T_g > 0` and `T_u < 0` at
  every sampled `R`. A positive value at the BCP alone would not fix the sign of the integral.
- Force on proton B: `Φ_B = −T + 1/R² + 2 ∫_B ρ f_z dV`, with `f_z = −(z + R/2)/r_A³`. It agrees with `−d(E_state + 1/R)/dR`.
  The last two terms are called "the bracket" below.
- Green identity: `∫_S ψ_g ∂_zψ_u dS = 2 s_gu ΔE`. It is exact, but needs the volume integral `s_gu` and both states.
- Gemini's `ΔE = 11.84 eV` at `R = 2` is confirmed. The H and D reduced-mass 1s gap is 3.700 meV.

### Question 1: what is overstated or wrong

Each item names the Gemini claim being judged.

| R (bohr) | traction share of Φ_B(g) − Φ_B(u) | 2T_g/ΔE | ∫_S ρ_g dS/ΔE | T_g / [(2/e) R e^−R] |
|---|---|---|---|---|
| 2.0 | 70% | 0.061 | 0.737 | 0.066 |
| 3.0 | 78% | 0.240 | 0.914 | 0.229 |
| 4.8 | 82% | 0.491 | 1.208 | 0.465 |
| 8.0 | 87% | 0.751 | 1.313 | 0.754 |
| 15.0 | 93% | 0.872 | 1.159 | 0.888 |

- "100% of the force jump comes from the traction flip" and "purely ground-state IAS integrals" are large-`R` limits
  only. At `R = 2` the bracket carries 30% of `Φ_B(g) − Φ_B(u)`.
- Claim: the BCP and midplane IAS persist in symmetric single-photon dissociation. On the pure u state `S` is a nodal sheet (`ρ ∝ z²`) of degenerate critical points with no (3,−1) BCP, so
  the claim needs a g component.
- Claim: the optimal field is locked to the probability current through `z = 0`. Midplane flux of a two-state superposition is `2 s_gu ΔE Im(c_g* c_u)`, so this is
  the two-level dipole rate equation rewritten. It is taken on `z = 0`, which stops being the IAS of the
  driven density, and it controls u population at fixed `R`, not dissociation yield.
- Claim: left/right proton asymmetry is a subsystem, topological readout rather than a whole-system one. The half-space asymmetry `N_B − N_A = 4 s_gu Re(c_g* c_u)` tends to `<z>/(R/2)`, a whole-system dipole. At large
  separation any reasonable atomic partition gives the same fragment populations.
- Claim: the BCP and IAS vanish once `|c_minor/c_major|` falls below about `e^−R`. The nuclear maximum on the depleted proton is lost at a finite amplitude ratio, but not with `e^−R` scaling. Values
  are for real, same-sign amplitudes and localized states `(ψ_g ± ψ_u)/√2`. The ratio to `e^−R` depends partly on that
  definition of "localized"; the asymmetry does not.

| R (bohr) | threshold c_minor/c_major | ratio to e^−R | half-space asymmetry at threshold |
|---|---|---|---|
| 2.0 | 0.2836 | 2.1 | 0.715 |
| 4.8 | 0.0875 | 10.6 | 0.946 |
| 8.0 | 0.0107 | 31.9 | 0.9964 |
| 15.0 | 3.28e-5 | 107 | 0.999995 |

Unverified, or only roughly checked:

- Elliptical or bicircular pulses make next-generation (NG-)QTAIM stress-eigenvector trajectories, "cardioids", whose
  handedness reverses with carrier-envelope phase and which transfer recoil momentum: no source read.
- X-ray or electron diffraction can image the u-state midplane density trough on H₂⁺: feasibility and distinctness not examined.
- In HD⁺ the isotope shift curves the IAS and an "IAS relaxation time" steers slow fragments: no calculation supports the mechanism.
- The HD⁺ avoided crossing is at `R_c ≈ 12.5` bohr, and electron transfer freezes at `R_loc ≈ 8–15` bohr: proxies chosen here give 11.77 (clamped `ΔE` = 3.7 meV) and 7.05 (`ΔE` equals
  the recession speed at 1 eV kinetic energy release). The proxies are not Gemini's definitions and refute neither.

### Question 2: optimal control (derived, not computed)

Model: `Ψ = χ_g(R,t) ψ_g + χ_u(R,t) ψ_u`, `H = H0 + F(t) z`, with nuclear motion on both surfaces. Maximize
`J = <Ψ(τ)|P_D|Ψ(τ)> − (α/2) ∫ F² dt`, where `P_D` projects onto separated fragments. This two-state model has no
ionization channel, so it cannot enforce "non-ionizing". Clamped nuclei alone cannot dissociate.

- Some bound or cost on `F` is needed. The expectation that many unbounded fields approach unit yield, so that none is
  singled out, is not proven.
- PMP: `i ∂_t λ = H λ`, `λ(τ) = P_D Ψ(τ)`, and `F* = (2/α) Im<λ|z|Ψ>`. With `|F| ≤ F0` and no penalty,
  `F* = F0 sgn Im<λ|z|Ψ>`, apart from possible singular arcs.
- Plane form, from the Green identity and the parity of ψ_g and ψ_u:
  `F*(t) = (2/α) ∫dR [z_gu/(2 s_gu ΔE)] Im ∫_S ∂_z(λ*Ψ) dS`.
  The surface term is the normal gradient of the state–costate transition density. The weight is not a surface
  quantity. It is exact only inside the {g,u} manifold; no such form is expected outside it.
- Replacing `λ` by `P_u Ψ(t)` gives midplane-current local control: u population never decreases, but the field is not
  generally optimal. For a u-population objective it equals the PMP expression at `t = τ`.
- The zero-flux surface is a functional of `|Ψ|²`, while `F*` depends on `λ` relative to `Ψ`. When
  `Re(χ_g* χ_u) ≠ 0`, `∇ρ·n ≠ 0` on `z = 0` and the IAS leaves the plane.
- HJB gives the same field along an optimal trajectory, with `λ = ∂V/∂Ψ*`, as feedback on the full electron–nuclear
  state. IAS quantities alone are not a sufficient state; a reduced state would need validation.
- Starting in a pure g state, `F = 0` is stationary, so a numerical search needs a seed. By inversion symmetry `F` and
  `−F` give equal yield for a parity-definite initial state and a parity-even objective.
- IAS term in the objective: midplane `σ_zz` has no g–u cross term, so
  `T(t) = ∫dR [|χ_g|² T_g(R) + |χ_u|² T_u(R)]`. Rewarding `−∫₀^τ T dt` puts this operator into the costate equation as a
  source. That ties the field to IAS traction by construction. It is a different objective from yield, because it
  omits the bracket.

### Question 3: control from the wavefunction against control from IAS properties (derived)

Read "same" as: a law `F = K(IAS properties)` reproduces `F* = K(Ψ, t)` across initial states. For one known initial
state `F*(t)` is a function of time and the comparison is vacuous. Answer: different in general; the same only when the
IAS quantities, plus whatever is added to them, carry the whole state.

- Fixed `R`, density-type properties (`ρ`, zero-flux surface, `σ_ij`, `G`, `K`): they see the coherence only through
  `Re(c_g* c_u)`, so `Ψ` and `Ψ*` share them. The field depends on `Im(c_g* c_u)`; for a u-population objective near
  the final time the two need opposite fields.
- Fixed `R`, adding plane current: the asymmetry or plane density slope (`Re c_g* c_u`), `∫_S J_z dS`
  (`Im c_g* c_u`) and traction (`T = T_g + P_u (T_u − T_g)`) fix the state up to a global phase. A relabelling of the
  state, on the fixed plane, with no dissociation.
- Moving nuclei: multiplying `χ_g` and `χ_u` by `e^{ikR}` leaves every electronic plane quantity unchanged at every
  `R` but changes the nuclear momentum and the later yield. Electronic IAS properties alone cannot determine the
  optimal control in general. Adding nuclear density and flux at every `R` restores the state in polar form.
- Agreement requires that `Im<∂V/∂Ψ*|z|Ψ>` factor through the chosen properties and that they evolve in closed form.
- Open: whether an IAS law is nearly optimal for realistically prepared wavepackets. That is the numerical test.

### Question 4: `Ψ_chem` and the IAS (derived, not computed, not reviewed)

Definitions used. The regimes and surface rules are those of the research code's `spec/chemical-lagrangian.md`.
"IAS" is the separatrix between the two nuclear basins, not any zero-flux surface (any surface built from gradient
paths has zero flux). "IAS with all `ℒ_chem` terms" is that surface plus the value of each Lagrangian-density term on
it.

#### `Ψ_chem(t)` to IAS: single-valued where an IAS exists, and many-to-one

| Regime | Verdict |
|---|---|
| Clamped nuclei `ℒ_BO`, with or without given external fields | Yes: `Ψ(t)` fixes `ρ(·,t)`, and so the separatrix, instant by instant |
| Quantum nuclei | Only after choosing a body frame and a density (conditional `ρ_e` at fixed `R`, an average, or `Γ_MC`); these give different surfaces. A lab-frame `J = 0` state has no molecular structure. See Question 5 |
| Dirac (no-pair Dirac–Coulomb–Breit) | The spec says the action selects no surface; basins of `Γ_e = ψ†ψ` are a convention |
| Quantized field (Pauli–Fierz) | Subsystem principle not derived in the spec |

Existence is not guaranteed: a pure u state has a nodal sheet of degenerate critical points and no (3,−1) BCP, and a
sufficiently localized state has one nuclear attractor and no two-basin IAS. The surface can appear or vanish in time.

#### IAS with all `ℒ_chem` terms to `Ψ_chem`: no, except possibly from a time history

- **Geometry alone: no.** For example, every clamped H₂⁺ state with `z`-symmetric density and two basins has the
  midplane.
- **Basin integrals: no.** They are finitely many numbers, and `L(Ω) = 0` for every zero-flux basin.
- **One instant, all terms: no, even if known in all space.** For a real Hamiltonian, `ρ`, `|∇Ψ|²`, the potential term
  and the on-shell time term `Re(Ψ* HΨ)` are identical for `Ψ` and `Ψ*`, which generally differ and evolve
  differently. This covers `ℒ_BO` and the field-free multicomponent case. A second counterexample, not needing a real
  Hamiltonian for the spatial terms: multiply `Ψ` by `e^{iθ(r)}` with `θ` supported away from the surface; the surface
  and every spatial term on it are unchanged. On shell the total clamped density is `−¼∇²ρ`, which carries nothing
  beyond `ρ`.
- **Never recovered:** a constant global phase, since every term is U(1) invariant; for spin-independent `H`, a
  uniform spin rotation, since the terms sum over spin.
- **Time history, two-state manifold, fixed `R`:** on `z = 0`, `ρ` gives `|c_g|²` and the gradient term then gives
  `|c_u|²`. In the projected two-state dynamics with a known `F ≠ 0`, the time term on the plane is
  `ψ_g² [E_g |c_g|² + F z_gu Re(c_g* c_u)]`, giving the real coherence, and `d|c_g|²/dt` gives the imaginary one. So the
  history fixes the state up to global phase, wherever those coefficients are non-zero. At `F = 0` the fixed-plane
  values are constant and do not fix the relative phase; the oscillating position of the true moving IAS does, through
  `Re(c_g* c_u)`. In the unprojected TDSE `F z` vanishes on `z = 0`, so the fixed-plane time term loses that
  information: the model matters. The imaginary coherence is never a single-instant term of `ℒ_chem`; it enters
  through current, surface velocity or a time derivative (compare the Question 3 chart).
- **Time history, full space, one clamped electron with a general spinor: no** (correction made while answering
  Question 5). `c σ_g ↑ + d π_+1 ↓` and `c σ_g ↑ + d π_-1 ↓`, with their time factors, have identical spin-summed
  `ρ`, gradient, potential and time terms everywhere for all `t`. They are not related by a uniform spin rotation, and
  for small `d` the two-basin IAS exists.
- **Time history, full space, one spatial function (fixed product spin state): open.** Whether the terms on the moving IAS over a time interval,
  with `H` known, continue uniquely off the surface is a unique-continuation question. No theorem was checked here.
  Even if unique, stability of the reconstruction would be a separate matter.
- **Quantum nuclei:** see Question 5.

This agrees with the one-way reduction at the end of the demonstrate-a-link section of `FIELD_RESPONSE_HANDOFF.md`. Two
refinements: its `e^{ikz}` example changes the kinetic term, so it does not by itself cover "all terms" (`Ψ` against
`Ψ*` does); and its statement that no collection of descriptors reconstructs the state holds for one instant, while
the two-state history above is a counterexample inside that model.

### Question 5: all particles quantum (derived, not computed, not reviewed)

Nonrelativistic `e, p, p` (the spec's multicomponent reduction). The three-dimensional field is
`Γ_MC(r) = Σ_s (m_e/m_s) ρ_s(r) ≥ 0`, with zero-flux surfaces of `∇Γ_MC`. Topology of the joint density in
configuration space is a different object. Read with `MULTICOMPONENT_HANDOFF.md`. Photons (Pauli–Fierz) are not
included: the spec derives no subsystem principle for them.

#### `Ψ_chem(t)` to IAS: not from `Ψ_chem` alone

- In the laboratory frame, even after removing the centre of mass, an isolated `J = 0` state has spherical one-body
  densities and so no two-centre surface. With a centre-of-mass wavepacket, `Γ_MC` also depends on that packet.
- A molecular graph needs added conventions: origin (nuclear midpoint or total centre of mass), axis rule, and field
  (`Γ_MC`, or an electron marginal). Given these, `Ψ_chem(t)` fixes the field and any separatrix, many-to-one.
- With the axis along the instantaneous internuclear vector and the origin at the nuclear midpoint, the proton density
  is supported on the axis (a line measure), so `Γ_MC` is not a smooth three-dimensional field. With the origin at the
  total centre of mass, electron recoil gives it a transverse scale of order `r_⊥ m_e/(2 m_p + m_e)`. Whether `Γ_MC`
  has two nuclear attractors has to be computed; clamped cusps do not carry over.
- Identical protons: exchanging them reverses an internuclear axis and leaves the spin-summed `|Ψ|²` unchanged. Every
  one-body density in a frame with an unoriented axis is therefore even in `z`, at all times and in any applied field.
  Where two mirror-image attractors exist, the IAS is the midplane for every such state: the map is constant.
- Left/right localization survives only if the axis is oriented by something external, such as the laboratory field.
  The statement in `FIELD_RESPONSE_HANDOFF.md` that a longitudinal field makes the H₂⁺ IAS asymmetric is a fixed-axis
  statement in that sense.
- HD⁺: H and D give an intrinsic axis direction, so its surface need not be a plane.

#### IAS with all `ℒ_chem` terms to `Ψ_chem`: no

"Terms on the IAS" here means each configuration-space term reduced, species by species, to a field of that particle's
position in the chosen frame, by integrating over the other particles and summing spins.

- **Never recovered:** global phase; electron and nuclear spin orientation; the relative phase between para and ortho
  components, whose spin-summed cross term vanishes for spin-independent `H`; the centre-of-mass state, for internal
  reductions; and `M`. For `J ≥ 1`, integrating over orientation makes body-frame densities independent of `M`, and
  field-free states of different `M` are degenerate, so their whole time histories coincide.
- **One instant:** field-free `H` is real, and the reduced terms agree for `Ψ` and `Ψ*`.
- **Correlation:** one-body fields do not fix `Γ_ep^(2)`, `Γ_pp^(2)` or `Γ_epp^(3)`.
- **Time history beyond the exact degeneracies above, for example within fixed spin and `J = 0`:** open. As counting
  only, not proof: the internal `J = 0` state has three spatial variables and time; body-frame one-body fields have two
  and time, and surface data one and time.
- The clamped two-state "yes" of Question 4 does not carry over. `R`-resolved plane quantities are conditional,
  electron–proton pair objects; one-body fields give only their integrals over `R`. Whether histories of those
  integrals can be inverted is open.
- With hyperfine terms (nuclear moments are inside `ℒ_chem`) spin no longer decouples; the exact spin arguments above
  assume a spin-independent `H`.

Link to the numerical test: its `R`-integrated plane descriptors are such surface integrals in a frame whose axis is
fixed in the laboratory and oriented along the field.

### Test results: control from plane descriptors (computed 2026-12-03, one agent, not reviewed)

Files: `build/handoff/ias-control-2026-12-03/qc/` (ignored by Git). Aligned `J = 0` two-surface H₂⁺, 600 au, yield =
one minus the projection on bound vibrational states, objective `J = P − (α/2)∫F² dt`, no ionization channel. Surfaces
agree with the research code's Slater data to about `3e-7`; in `surfaces.py` the velocity check is coded with the wrong
sign (the identity is `<g|∂_z|u> = +ΔE z_gu`; magnitudes agree). Discrete adjoint gradients match finite differences
(the `Tdot` gain was checked separately). Grid `N = 384`, `dt = 0.6`; individual optima change by at most `5e-5` on a
fine grid. Laws are linear in descriptor deviations with free time-dependent gains, trained on 25 displaced and boosted
v=0 states, tested on 16 held-out ones and 6 of other kinds. Every law stopped at the 500-iteration cap: lower bounds.

Held-out mean `J`, with the fraction of the gap between one common pulse and each state's own optimum:

| information used | α = 10 | α = 20 |
|---|---|---|
| own optimum (full state) | 0.465 (1) | 0.225 (1) |
| common pulse (none) | 0.269 (0) | 0.049 (0) |
| plane asymmetry, flux, traction | 0.406 (0.70) | 0.161 (0.64) |
| plus nuclear part of d(traction)/dt | 0.410 (0.72) | 0.175 (0.71) |
| dipole, dipole rate, u population | 0.394 (0.64) | 0.171 (0.69) |
| plane flux only | 0.373 (0.54) | 0.120 (0.40) |
| asymmetry and traction | 0.346 (0.40) | 0.110 (0.34) |
| traction only | 0.300 (0.16) | 0.086 (0.21) |
| nuclear <R>, <p_R> | 0.362 (0.48) | 0.117 (0.38) |
| initial-state labels (linear, quadratic) | 0.407 (0.71) | 0.162 (0.64) |

- No advantage of plane descriptors over whole-system dipole descriptors is shown; they are nearly the same coherences
  with different `R` weights. These are fixed-plane quantities, not the moving zero-flux surface.
- The labels law knows the initial state and recovers about 0.7, so the remaining gap includes the law class.
- Initial states `k = ±5` have equal plane values at `t = 0`; swapping their optimal fields drops yield from
  0.78–0.84 to 0.06–0.21 at α = 10.
- With one v=0 state, yield rose from 0.94 (α = 3) to 0.999 (α = 0.03); peak fields 0.04–0.07 au.

### HeH²⁺, HeH⁺ and H₂ (computed, not reviewed)

- Clamped HeH²⁺, exact: the 1sσ ground state has one basin at sampled `R` = 0.5–8 bohr. The 2pσ state is separated by
  a nodal hyperboloid, with no (3,−1) point. In a separable eigenstate a separating surface is `η = const`.
- HeH⁺ singlet FCI, uncontracted aug-cc-pVQZ plus tight s (`two/`): H-basin population 0.0525, 0.0433, 0.0116 at
  `R` = 1.463, 2, 3; the research Slater FCI (`docs/hehp-bo`) gives 0.0505, 0.0443, 0.0119, and still has a BCP and an H
  basin at `R` = 5. Prefer the Slater data for the proton maximum. Delocalization index 0.100, 0.083, 0.023.
- H₂ index at 1.4 bohr: 0.8500 here, 0.8499 in `docs/h2-bo`. The first values from `two.py` integrated only the φ = 0
  half-plane and are wrong; `two2.py` corrects this (orthonormality residual up to `3e-4`).

### Claude's reading of the second research brief pasted from Gemini (not reviewed)

- Zero flux of `∇ρ` does not stop leakage from a region; current `j·n` carries probability across it.
- Disjointness and idempotency, used for microcausality and counting statistics, hold for any sharp cells.
- The bifurcation benchmark (`rfwb docs/concordance/Chapters/ch16.tex`) is Born–Oppenheimer STO-3G trajectories, 32
  held out. On a BO surface a delocalization index and its rate are functions of nuclear positions and velocities; the
  quoted baseline is one bond-length difference and its rate, not full phase space, so no electronic lead is shown.
  Rough standard errors of the AUCs 0.805 and 0.949 are 0.08 and 0.04. Source code outside the chapter was not located.

### Sharp basin boundary: spectrum of δ and the Compton scale (computed or derived, one agent, not reviewed)

Scripts: `sharp.py`, `two/spec.py`, `dirac_edge.py` in `build/handoff/ias-control-2026-12-03/`. Atomic units. `S` below
is the boundary; nothing here is specific to zero flux. Prior work has not been searched.

- `δ(A,B) = 2 Var(N_A) = (2/π) ∫₀^∞ Im χ_AA dω` for fixed basins at zero temperature.
- Schrödinger short time: `Var[N_A(t) − N_A(0)] ≈ √(t/π) ∮_S ρ dS` (one particle; checked on a 1D oscillator). The
  first moment of the fluctuation spectrum is infinite for a sharp boundary.
- H₂ singlet FCI, uncontracted aug-cc-pVTZ plus tight s, midplane: δ = 0.850 at 1.4 bohr; the lowest ¹Σu⁺ state carries
  13, 20, 34, 54, 60, 56, 45% at `R` = 1, 1.4, 2, 3, 4, 5, 6; 13–27% of δ lies outside the orbital basis. The
  quadruple-zeta convergence run was pending; HeH⁺ spectra in triple zeta are not converged.
- Free 1D Dirac motion normal to a sharp boundary, density `ρ_S` at rest: negative-energy weight of the step is
  `α/(2π)` per unit `ρ_S` (matches quadrature); short-time variance is `c t ρ_S` unprojected and `c t ρ_S/2` no-pair,
  going over to `√(t/π) ρ_S` for `t ≫ ħ/mc²`. The no-pair first moment still diverges, as `(c/2π) ρ_S ln Λ`.
- Hence, to leading order and for a density slowly varying on `λ_C`, `δ_no-pair ≈ δ − (α/π) ∮ρ dS`: about 0.0018 for H₂
  at 1.4 bohr (`∮ρ dS = 0.762`). A Gaussian smearing of width `λ_C` is a different regulator (about 0.0044). This is a
  one-particle statement, not a QED vacuum calculation.

### Four-component screen of the sharp-edge term (DIRAC fork, 2026-12-03, one agent, not reviewed)

Files: `build/handoff/ias-control-2026-12-03/dirac/` (inputs, outputs, `screen.py`; WFX files not copied). Closed-shell
Hartree–Fock, uncontracted `dyall.v3z`, Dirac–Coulomb against Lévy-Leblond (`.NONREL`) at one fixed `R` each. IAS and
basin quantities from the exported `.wfx`, large and small components. Total charge by quadrature within `1.1e-5` of
`N`; LiH quadrature refinement changes `δ` by `1e-7`; `dyall.v2z` to `v3z` changes `δ` and `∮ρ dS` by at most 1.4%.

| | R (bohr) | q(H) DC / NR | δ DC / NR | ∮ρ dS DC / NR | (α/π)∮ρ / δ (DC) |
|---|---|---|---|---|---|
| LiH | 3.0154 | −0.909 / −0.909 | 0.2027 / 0.2027 | 0.2382 / 0.2382 | 0.27% |
| AgH | 3.0576 | −0.306 / −0.373 | 1.082 / 1.048 | 0.727 / 0.721 | 0.16% |
| AuH | 2.8796 | −0.046 / −0.265 | 1.158 / 1.155 | 0.849 / 0.854 | 0.17% |

- The no-pair edge term `(α/π)∮ρ dS` does not grow relative to `δ` from LiH to AuH: both scale with the valence surface.
  This screen does not support a heavy-element route for that term in these hydrides.
- It uses the free-Dirac, slowly-varying-density formula of the section above; it was not checked against the
  negative-energy states of these runs. `δ` here is a single-determinant value.
- Relativity changes q(H) of AuH by 0.22 e at fixed `R`, far more than the edge term changes any quantity.
- Nonrelativistic AgH and AuH SCF stopped at 50 iterations with DIRAC's "acceptable" convergence. PySCF RHF with the
  same uncontracted basis and Gaussian nuclei gives −5198.183131411 and −17865.309936413, matching DIRAC to better
  than `1e-7` hartree (`nrchk.py`; point nuclei give 0.05 and 0.61 hartree lower).

### HD⁺ / H₂⁺ early-prediction test of the moving surface (computed 2026-12-03, one agent, not reviewed)

Files: `build/handoff/ias-control-2026-12-03/hdp/`; the rule in `RULE.txt` was written before the ensemble was run.

- Question: does the moving QTAIM surface, early in a driven dissociation, predict the final fragment electron asymmetry
  better than the fixed midplane?
- Model: aligned `J = 0`, two states, the mass-asymmetry coupling and adiabatic corrections from the research code's
  reviewed coupled channels (asymptote `−(1/4)(1/M_H − 1/M_D)`, half the 3.700 meV H/D gap), nuclear dipole about the
  centre of mass, absorber. Ground energies differ from the exact non-adiabatic H₂⁺ and HD⁺ values by `5e-7` and
  `3e-7` hartree. Halving `dt` changes outcomes by under `2e-4`.
- Density: conditional on `R`, axis oriented H to D. The surface table was built by steepest ascent. It changes by about
  `1e-3` under grid refinement, which is not its accuracy: against a gradient-line integrator it sits up to about 2% low
  at `R = 2` (less at larger `R`), and in cells with one nuclear maximum it can miss the exact value ±1. The
  gradient-line integrator fails for nodal and near-pure-u cells. A rerun with single-basin cells set to ±1
  (`table_ws2.json`, `fit3.log`) leaves the registered verdict unchanged.
- At fixed `R` every surface quantity in `{g,u}` is a function of the plane ones, so the test is whether one nonlinear
  compression predicts better than another.
- Ensemble: 1500 random two-pulse fields per isotope; kernel ridge on `(x, dx/dt)` plus pulse parameters; 1000 train,
  500 test. rms difference between surface and plane asymmetry 0.02–0.03 for `t` = 250–500 au.

Held-out `R²` at `t = 400` / `450` au:

| predictor (two scalars) | H₂⁺→H₂⁺ | HD⁺→HD⁺ | H₂⁺→HD⁺ | HD⁺→H₂⁺ |
|---|---|---|---|---|
| moving surface | 0.60 / 0.72 | 0.66 / 0.69 | 0.44 / 0.55 | 0.48 / 0.67 |
| plane z=0 | 0.78 / 0.84 | 0.74 / 0.84 | 0.56 / 0.78 | 0.66 / 0.81 |
| plane z=0.3 | 0.77 / 0.84 | 0.77 / 0.84 | 0.57 / 0.79 | 0.68 / 0.81 |
| dipole | 0.91 / 0.95 | 0.80 / 0.92 | 0.71 / 0.90 | 0.82 / 0.92 |

- **Verdict by the rule: not shown.** The surface is worse than the plane at 400–450 in all four settings. It is ahead by
  more than 0.05 only at `t = 350` for H₂⁺→HD⁺ (+0.16), not across the required times and settings.
- Exploratory: surface plus plane (four scalars) scores 0.99 / 0.95 / 0.90 / 0.94 at `t = 450`, but dipole plus plane
  does about as well at `t = 450` (0.97 / 0.94 / 0.91 / 0.93). At `t = 500` and 600, however, surface plus plane tops
  every plane-level set tried in all four settings (0.999 at 600, against at most 0.997 same-isotope and about 0.98 in
  transfer), and its margin over dipole plus plane at 500 has bootstrap intervals above zero. This is post hoc. It may
  be that surface minus plane isolates asymmetry still inside the exchange region; a plane split into inner and outer
  `R` is the control. The `t = 350` margins over dipole plus plane come from that fit failing, not from a surface gain.
- Control for the exploratory line (rerun): the plane asymmetry split into inner and outer parts at `R = 5` bohr, a
  plane-only set of four scalars with rates, scores 0.991 / 0.974 / 0.908 / 0.942 at `t = 450` and 0.998 / 0.993 /
  0.978 / 0.985 at `t = 500`, matching or beating surface plus plane. The surface was acting as an `R` window.
- Scope: a two-state model with these pulses. A surface effect needing more electronic states is untested.

### Transfer test: literature check (search agent, not read in full here)

Verdict reported: partly covered. Transfer of integrated QTAIM atomic multipoles to reconstruct molecular potentials is
established; no held-out potential-error test against a stated criterion was seen, and key full texts were inaccessible.
Read before any claim of novelty: Whitehead et al., J. Comput. Chem. 24, 512 (2003), doi 10.1002/jcc.10240 [abstract];
Breneman, doi 10.1007/978-1-4615-3700-7_21 [record]; Matta, doi 10.1021/jp012397e [record]; Popelier, Devereux and
Rafat, doi 10.1107/S0108767304016228 [abstract]. Woińska and Dominiak, doi 10.1021/jp204010v
[abstract]: reported as finding that Hirshfeld atoms transfer better than AIM atoms, with AIM improving at higher rank. The pilot
calculation was not run.

### QTAIM transfer pilot (computed 2026-12-03, one agent, not reviewed): NO-GO

Files: `build/handoff/ias-control-2026-12-03/xfer/`; `PROTOCOL.txt` was written before any potential error.
PBE0/def2-SVP; 17 training and 8 held-out straight-chain molecules; 33 atom types (element plus bonded tree to depth 2),
all covered. Basins by ray bisection (`aim.py`), checked on H₂CO against a Linux build of critic2 to under 0.001 e after
shortening the gradient-path step; Multiwfn's grid charges did not converge (0.035 e spread).

Held-out mean RMS potential error, 2.0 × Bondi shell, kcal/mol per unit charge (threshold 1.0):

| rank | truncation (own) | transfer | total (primary) | total, neutralised | multipoles fitted to potentials |
|---|---|---|---|---|---|
| 0 | 5.24 | 7.22 | 10.88 | 5.60 | 0.67 |
| 2 | 0.98 | 7.25 | 7.84 | 1.55 | 0.26 |
| 4 | 0.80 | 7.24 | 7.88 | 1.43 | not run |

- **Primary: 7.88, NO-GO.** Neutralised (secondary) 1.43, also above threshold.
- Integration loses charge: molecules' own net charge is −0.006 to +0.017 e (held-out). Removing it from every source
  molecule (`leakfix/`) gives rank-4 truncation 0.09, primary 7.34, neutralised 1.43: verdict unchanged.
- The failure is transfer. Transferred net charge is +0.02 to +0.22 e. Per-atom charge errors are only about 0.01 e rms.
- Diagnosis (post hoc): the depth-2 type of a middle CH₂ merges group charges of 0.002 (pentane), −0.009 (pentanol),
  0.056 (pentanal) and 0.071 (pentanamide). Alkane CH₂ groups are near neutral within their own molecules.
- The fitted control uses the same types; its rank-1 and rank-2 normal matrices are ill-conditioned (about 1e18, ridge
  applied). Rank 0, 33 well-conditioned charges, passes the threshold.
- Scope: this typing rule, one level of theory, one conformer family. Deeper typing or charge-neutral groups were not
  tested and would need a new protocol.

#### Exploratory follow-up: transfer charge as bond fluxes (after the verdict; not a pass)

`xfer/leakfix/flux.py`, `flux.log`. On the same eight, no longer blind, molecules with leak-corrected sources: the charge
on one side of each bond (acyclic molecules only) is averaged over a bond type that sees each end and its other
neighbours, then antisymmetrized, so total charge is conserved by construction. Higher moments as in the pilot.

- Mean total error, 2.0 shell: 0.73 (rank 4), 0.95 (rank 2), 5.4 (charges only); 1.54 at 1.4. Amides 1.16 and 1.27.
- It does not beat the fitted control (0.67 charges only, 0.26 rank 2). Per-atom charge error rose to 0.023.
- The bond type sees no farther than the atom type, so the gain comes from conservation. A bond with identical ends gets
  zero flux, which forces mid-chain CH₂ groups to be neutral relative to each other; the polar-family residual is
  consistent with that, so the cause stated above (type view) is incomplete.
- This is a bond-charge-increment scheme on Bader charges; such schemes are long used in force fields, and no search was
  made. Deeper bond types had no training coverage.

### libqtaim 1.5.0 basin integrators against a reference (2026-12-03, one agent)

`build/handoff/ias-control-2026-12-03/libt/`. H₂CO, PBE0/def2-TZVP `.wfn`; reference is critic2 bisection (120×180).

- `qtaim_integrate_basins`: max population error 0.0007 / 0.0001 / 0.0002 at grids (24,48,60) / (48,96,100) /
  (72,144,140); 12 / 47 / 111 s on 8 threads.
- `qtaim_integrate_basins_zero_ode`: errors 0.05–0.08 e that do not shrink with the grid, `|L(Ω)|` about 0.05; total
  population and dipole come out nearly exact while the partition is wrong. Needs the maintainer's attention.
- Butanol, def2-SVP: `qtaim_integrate_basins` summed population error −0.0049 at (24,48,60), +0.0015 at (36,72,80),
  grid-to-grid change up to 0.0044 e; 120 / 278 s.
- The atom result carries charge and dipole only, no higher multipoles. Molecular-graph algorithms were not benchmarked.

### SA-GASSCF nuclear gradients (started 2026-12-03)

Isolated tree `~/src/dirac-sagrad` (local branch `ecbrown-sagrad`, uncommitted); spec `SAGRAD_SPEC.md`, log
`SAGRAD_LOG.md`. A background agent was given stage 1 only (state-averaged energy gradient, 4c and Lévy-Leblond).
X2C and state-specific gradients are later stages. Au4 all-electron X2C runs are in the session scratchpad.

### Au4 relativistic QTAIM (started 2026-12-03)

Runs in the session scratchpad `au4/` (regular tetrahedron, edge 2.75 Å, `dyall.v2z`): X2C PBE (no AMFI,
fractional t2 occupation), then queued `queue.sh`: SA-GASSCF(4,4), 70 states, `.NOZVEC`, 2-RDM export, X2C then
4c Dirac–Coulomb. Library work in the isolated copy `~/src/QTAIM-au4` (branch `au4-spinor`), spec
`AU4_SPINOR_SPEC.md`, log `AU4_SPINOR_LOG.md`. In Td the Au–Au surfaces are mirror planes with 79 electrons per wedge.

### Note for `OPEN_ATOM_MORI_ZWANZIG_HANDOFF.md` (Claude, 2026-12-03; derived, not checked against that calculation)

For a sharp basin, the Kubo–Mori norm of the current is `(q̇, q̇)_β = β⁻¹<[q†,[H,q]]> = β⁻¹ ∫ρ_β |∇Θ|² d³r`,
which is infinite in a complete basis; at zero temperature it is the infinite first moment of the section above
(`sharp.py`). So `K(0) = (F,F)/(q,q)` should keep growing with basis completeness (roughly as the square root of the
energy cutoff for a free-particle edge), and the 35–49% kernel changes between state cutoffs and the large unweighted
current/commutator residual are what one would expect. Suggested test: track `K(0)` against the cutoff; compare a
basin smeared over a stated width `w`, for which it should converge as `∮ρ dS / w`.

### Xe / Rn / Og fluorides, four-component (computed 2026-12-03, one agent, not reviewed)

Files `build/handoff/ias-control-2026-12-03/ng4c/`. PBE, `dyall.v2z`, 4c Dirac–Coulomb, three-point symmetric
stretches, no dispersion, counterpoise or frequencies. QTAIM (independent Python evaluator, large + small components)
at the grid point nearest each EF2 minimum.

| | E-F min (A) EF2 / EF4 | reaction energy per bond, kcal/mol, EF2 / EF4 | q(E) EF2 | rho_b | lap rho_b | delta(F) | E HOMO (au) |
|---|---|---|---|---|---|---|---|
| Xe | 2.08 / 2.04 | -12.5 / -11.5 | +1.067 | 0.099 | +0.215 | 1.039 | -0.283 |
| Rn | 2.18 / 2.13 | -22.1 / -20.8 | +1.182 | 0.089 | +0.269 | 0.965 | -0.244 |
| Og | 2.28 / 2.23 | -42.8 / -42.6 | +1.376 | 0.078 | +0.331 | 0.837 | -0.196 |

X2C without two-electron spin-orbit gave Og energies within 2 kcal/mol and XeF2/OgF2 charges within 0.002 of these.
EF4 QTAIM in four components is pending the library integrator work. Small-gap flags appear at the longer bonds.

### Terminal methyls in all-anti n-alkanes (computed 2026-12-03, one agent, not reviewed)

Files `build/handoff/ias-control-2026-12-03/alkane/` (PROTOCOL.txt written first; me.py, an.py, an.log, hf.log).
C2-C12 idealised all-anti geometry with staggered methyls, PBE0/def2-SVP; HF/def2-TZVP check at C6, C8, C10. Ray
basins for the methyl atoms (first crossing only), Python evaluator, Kohn-Sham delta for PBE0.

| n | C...C (A) | delta(Me,Me) | -delta/2R, kcal/mol | Coulomb, ranks 0-4, kcal/mol |
|---|---|---|---|---|
| 4 | 3.89 | 2.3e-2 | -0.99 | +0.23 |
| 5 | 5.06 | 4.3e-3 | -0.14 | +0.099 |
| 6 | 6.38 | 1.1e-3 | -0.029 | +0.023 (HF +0.027) |
| 7 | 7.59 | 3.5e-4 | -0.0076 | +0.021 |
| 8 | 8.89 | 9.7e-5 | -0.0018 | +0.0054 (HF +0.0072) |
| 10 | 11.41 | 8.9e-6 | -0.00013 | +0.0027 (HF +0.0034) |
| 12 | 13.94 | 8.5e-7 | -0.00001 | +0.0019 |

delta falls by about 0.30 per CH2 from C7. Coulomb has an odd/even zig-zag and a 1/R group-charge term
(q = -0.0135 PBE0, -0.0167 HF). Methyl q, dipole, volume are fixed from C3 within about 0.001.
Noise: butane overlap sum rule 4.4e-4, net charge +0.003 e; 32x64 to 48x96 rays changes delta <0.05%, Coulomb 4e-4.

**Defect found in the transfer pilot:** `xfer/geom.py` starts some methyls eclipsed; the optimised alkane3-7
geometries keep them (one end always, both ends for even n). The pilot's NO-GO needs a rerun with staggered methyls
before it is relied on (other families share the builder; check them).

### Au4 SA-GASSCF X2C is NOT usable (checked 2026-12-04 06:25)

The X2C PBE solution is tetrahedral (density invariant under C3 and a diagonal mirror to 1e-10; 8 exact valence
doublets, active G3/2 pair exactly degenerate). The average-of-configuration HF restarted from it, which the
SA-GASSCF(4 e, 8 spinors, 70 states) reproduces without a single orbital step, has no exact valence doublet at all
and splits the G3/2 pair by 2.3e-4 Eh: it converged to a symmetry-broken solution. Do not use those states or levels.
Next: rerun the AOC SCF from the PBE orbitals with orbital (overlap) selection so symmetry is kept, verify the
doublets, then the CI; apply the same degeneracy test to the running 4c job before using it.

### Next steps

Nothing below is requested yet. None of the tests run here has shown predictive or measurable value for the zero-flux
surface in H₂⁺ or HD⁺.

1. Transfer test: the pilot above is NO-GO at depth-2 typing. Before any further run, obtain and read the four sources above. If a gap remains, fix an absolute potential-error criterion,
   multipole-rank convergence and a bond-increment baseline in writing before computing; check polyatomic basin
   integration (accuracy caveats in `SCIENCE_HANDOFF.md`) on one molecule first.
2. Any further H₂⁺/HD⁺ surface test needs more than two electronic states; do not build it without a request.
3. Merge this file with `IAS_OPTIMAL_CONTROL_HANDOFF.md` and reconcile with `CAUSAL_QTAIM_BRIEF_AUDIT.md` and the
   publication target in `FIELD_RESPONSE_HANDOFF.md`, which other sessions own.
4. Quadruple-zeta spectrum (finished): H₂ shares agree with triple zeta to about 0.01 for the first state; the weight
   outside the basis falls from 0.15 to 0.12 of δ at 1.4 bohr. HeH⁺ δ = 0.100 at 1.463 bohr.

---

## Part 8: IAS optimal-control audit

**H₂⁺ IAS / optimal-control handoff (audit of a Gemini answer, plus a Pontryagin/HJB analysis)**

*Merged on 2026-12-11 from `IAS_OPTIMAL_CONTROL_HANDOFF.md`, untracked in the main checkout until then. Part 7 discusses it. Its opening states its authorship and review status.*

Date: 2026-12-03
Repository state when written: HEAD `20ba34e` ("Clarify conditional stress balance for HD+"); `FIELD_RESPONSE_HANDOFF.md` was already modified and is not part of this work. Nothing in this handoff is committed.

Status: analytic derivations plus scratch numerical checks, including a first two-surface optimal-control comparison (Part 4), a uniqueness analysis with numerical checks (Part 5), and the same uniqueness questions repeated per quantum particle (Part 6, analytic only), added later the same day. **No code in the library, no site page and no review record was touched.** Everything below is unreviewed; treat it as a proposal to be checked, not as a result.

### Authorship and provenance (read first)

- The user labels the author of this handoff as **Gemini**, so that is how it is recorded here. The session ran in the Antigravity (`agy`) CLI; its model selector read "Claude Sonnet 5.5 (High)". Do not treat either label as an independent reviewer: this is one agent session.
- The text under audit is a separate answer the user obtained from Gemini (the "Gemini answer" below). It is reproduced only in summary. The user's original question was:
  > H₂⁺ in the clamped BO model has an IAS (the internuclear plane) with a stress tensor and integrated properties. For dissociation of the two nuclei, is the optimal non-ionizing pulse related to IAS properties as a function of the dissociation coordinate? Is there a topological manifestation, in addition to a whole-system one, in a simple laboratory experiment?
- The user then asked: is there an ideal (Pontryagin and/or HJB) field, not restricted by known experiments, that maximizes dissociation and is tied to an IAS term? Section 3 answers that.

### Assumptions and conventions

- Atomic units. Clamped nuclei at z = ∓R/2 (A at −R/2, B at +R/2). Electronic energy E excludes 1/R. IAS S_AB = {z = 0} for the g and u states. N_B = ∫_{z>0}ρ.
- ψ_g = 1σ_g (even, nodeless). ψ_u = 1σ_u (the Gemini answer calls it "2σ_u⁺"; it is the lowest ungerade state, odd, positive for z > 0 here).
- s_gu(R) ≡ ∫_{z>0} ψ_g ψ_u d³r. Herring identity: ΔE_ug = (ħ²/2m s_gu) ∬_{z=0} ψ_g ∂_zψ_u dS, i.e. ∬ψ_g∂_zψ_u dS = 2m s_gu ΔE/ħ².
- Stress tensor as in the Gemini answer: σ_ij = (ħ²/4m)[ψ*∂_i∂_jψ + ψ∂_i∂_jψ* − ∂_iψ*∂_jψ − ∂_iψ∂_jψ*]. Check the sign convention against `CONVENTIONS.md` before any reuse. With this convention, on z = 0: σ_zz^g = (ħ²/4m)∂_z²ρ_g and σ_zz^u = −G_u = −(ħ²/2m)(∂_zψ_u)².
- T_zz(R) ≡ ∬_{z=0} σ_zz dS.
- Control model: H = H₀ + ε(t)D̂ with D̂ = −z for the electron; a two-surface BO ansatz Ψ = χ_gψ_g + χ_uψ_u. The g–u derivative coupling ⟨ψ_g|∂_Rψ_u⟩ vanishes by parity in H₂⁺ (not in HD⁺).
- "Non-ionizing" means the electronic space is truncated to g and u. Vertical IP at R = 2 is about 30 eV against a 0.4351 E_h = 11.84 eV gap (from the exact run).

### Part 1: What was checked in the Gemini answer

#### 1.1 Verified correct

- σ_zz^g and σ_zz^u on z = 0 (re-derived by hand).
- The "IAS formula" for ΔE is Herring's 1962 surface formula. Numerically it reproduces the exact gap: R = 8, Herring 0.00396489 vs exact 0.00396437 (agreement to about 1e-4 or better at R = 3–8).
- ΔE_ug ≈ (4/e) R e^{−R} (R = 8: 0.003949 vs exact 0.003964).
- The two-state probability-flux identity ∬J_z dS = (2 s_gu ΔE/ħ) Im(c_g* c_u), giving dP_u/dt = (2 D_gu 𝓔/ħ) Im(c_g* c_u). This is the textbook form. The "IAS flux locking" is a rewrite of it.
- The local-control form (E ∝ Im(c_g* c_u)) is standard (Tannor/Kosloff local control).

#### 1.2 Wrong, overstated, or unsupported

- "ħω_opt ~ 2a₀ T_zz^g" and "~(ħ²/m a₀)∬ρ_g dS" hold only to leading order in R with O(1/R) corrections; the corrections are large in the bond-softening region. From the exact run:

| R | ΔE (exact) | s_gu | T^g | T^u | (2/e)Re^{−R} | ∬ρ_g dS |
|---|---|---|---|---|---|---|
| 3 | 0.209478 | 0.45126 | 0.0251286 | −0.094303 | 0.109894 | 0.191441 |
| 4 | 0.100534 | 0.46932 | 0.019394 | −0.0410795 | 0.0539036 | 0.109868 |
| 6 | 0.0213252 | 0.491088 | 0.00663034 | −0.00797613 | 0.0109426 | 0.0278606 |
| 8 | 0.00396437 | 0.498292 | 0.00148787 | −0.00151448 | 0.00197456 | 0.00520401 |

  Ratios: 2T^g/ΔE = 0.24, 0.39, 0.62, 0.75 at R = 3, 4, 6, 8; −T^u/(ΔE/2) = 0.90, 0.82, 0.75, 0.76; ∬ρ_g/ΔE = 0.91, 1.09, 1.31, 1.31. T^g = −T^u fails at moderate R (R = 4: 0.019 vs −0.041).
  I derived the exact form T^g = ∬(V−E)ρ dS + ½∬|∇_⊥ψ|² dS with V−E ≈ ½ − 3/R on the plane, which explains the slow convergence.
- "100 % of the force jump is IAS traction": at R = 8, (T^g − T^u)/(−ΔE′) ≈ 0.86 using ΔE′ = ΔE(1/R − 1) from the asymptotic form. This was not recomputed with a numerical derivative of the exact ΔE.
- ψ_g∂_zψ_u is a cross-state transition-flux density, not an IAS property of either state. The "purely ground-state IAS" form appears only after the leading-order replacement.
- For the u state, ρ_u = 0 on the whole midplane. There is no (3,−1) BCP and the "IAS" is a degenerate nodal plane.
- Every identity is a Green/Gauss rewrite of bulk ΔE and D_gu; the Gemini answer concedes this in its Section 3 opening, which undercuts its opening "yes".
- Unsupported (no computation or citation, contrary to the repo rule "numbers come only from computations"): R_loc ≈ 8–15 a₀ (a simple adiabaticity estimate gives about 7.5–9), the NG-QTAIM cardioid trajectories "reversing one-to-one with CEP", the XFEL midplane-trough signature (linear polarization along z forces σ_xz = σ_yz = 0), and basin-population-equals-detector-asymmetry. The clamped-BO model has no Ṙ and no KER, so the freeze-out argument leaves the model.

#### 1.3 The S_AB → ∅ catastrophe: mechanism real, threshold wrong (my derivation, unreviewed)

- On the axis, with κ ≡ (λ − R²E/2 − R)/R (λ the η-separation constant), nucleus A's slope toward B for a state c_gψ_g + c_uψ_u is −[c_g(1+κ_g)ψ_gA + c_u(1+κ_u)ψ_uA], where ψ_A = X(1)Y(−1).
- With t = c_u/c_g, A loses its local ρ-maximum for t > t₁ = t₀(1+κ_g)/(1+κ_u), t₀ = ψ_gA/|ψ_uA|, while ψ_A > 0 for t < t₀. The (3,−1) BCP merges into the nucleus at t₁. The window exists whenever κ_u > κ_g.
- Exact values: κ_g = −0.180657, −0.107727, −0.0396935, −0.0179903 and κ_u = 0.0654608, 0.00648516, −0.0160567, −0.0136616 at R = 3, 4, 6, 8; ψ_gA = 0.395268, 0.378288, 0.385426, 0.394747; ψ_uA = −0.455717, −0.436042, −0.410192, −0.40153.
- Basis-independent threshold, the loser-side population P_L = ½ − 2 s_gu t/(1+t²) evaluated at t₁ (hand-computed from the numbers above): P_L,crit ≈ 0.083, 0.046, 0.011, 0.0018 at R = 3, 4, 6, 8. It tracks about 0.65·R·e^{−R}. The Gemini answer's |c_L/c_R| ≲ e^{−R} implies P_L ~ e^{−2R}, about 10⁴ times too small at R = 8. Its threshold comes from LCAO, where the neighbor tail carries no Kato cusp.
- The window t₁ < t < t₀ is only about 0.4 % wide in t at R = 8.

### Part 2: Numerical method and its limits

- Script: `/home/ecbrown/.gemini/antigravity-cli/brain/0379f07f-e1e3-4b91-9c82-0173c97aa37f/scratch/h2plus_check.py` (Python; a throwaway outside the library, since the repo forbids extra languages in library code, bindings, tests and examples). Run it with the venv in the same `scratch/v`.
- Method: prolate-spheroidal separation. η-equation: −d/dη[(1−η²)Y′] + (R²E/2)η²Y = λY, solved in a Legendre basis (NL = 60). ξ-equation: d/dξ[(ξ²−1)X′] + [2Rξ + (R²E/2)ξ² − λ]X = 0, solved by DOP853 shooting (rtol 1e-12) with brentq on E. Norms by trapezoid on a 6000 × 801 grid; the tail is cut where |X| rises to 10× its running minimum.
- Exact electronic energies E_g, E_u: R = 3: −0.910896, −0.701418; R = 4: −0.796085, −0.695551; R = 6: −0.678636, −0.657311; R = 8: −0.62757, −0.623606. R = 2: E_g = −1.10263, E_u = −0.667534 (gap 0.4351).
- **Not done:** no independent check against published Bates–Ledsham–Stewart tables beyond the (4/e)Re^{−R} asymptote and the 11.84 eV gap; Y′(0) uses a central difference with h = 1e-6; the tail-cut heuristic needs a convergence test; the first runs produced garbage where the cut misfired, fixed by the running-minimum rule. Treat the numbers as about 4 digits until cross-checked.

### Part 3: Pontryagin / HJB analysis (analytic; first numerical test in Part 4)

#### 3.1 Problem definition

Without a penalty or bound, "maximize dissociation" is trivial: a π pulse puts v = 0 on 1σ_u, which is repulsive except for a very shallow well near R ≈ 12, so yield is about 1. A cost is required:

- (P2) minimum fluence: J = P_diss(T) − (α/2)∫ε²dt, or bounded |ε| ≤ ε_m.
- (P3) maximum charge-asymmetric dissociation: J = N_B(T) − N_A(T) = ⟨sgn z⟩.

#### 3.2 PMP stationarity

With iħΨ̇ = (H₀ + εD̂)Ψ, costate iħΛ̇ = (H₀ + εD̂)Λ and Λ(T) = ∂Φ/∂Ψ*:

- δJ/δε(t) = (2/ħ) Im⟨Λ|D̂|Ψ⟩ − αε.
- Penalized: ε* = (2/αħ) S(t), S(t) ≡ Im⟨Λ|D̂|Ψ⟩. Bounded: ε* = ε_m sgn S, with possible singular arcs S ≡ 0.
- Derivation of the sign: δΨ(T) = −(i/ħ)∫δε U(T,t)D̂Ψ dt, so δΦ = 2Re⟨Λ(T)|δΨ(T)⟩ = (2/ħ)∫δε Im⟨Λ|D̂|Ψ⟩ dt. The overall sign depends on the D̂ convention; re-derive before coding.

#### 3.3 Exact IAS representation (two-surface model; the claim to check hardest)

With Λ = ξ_gψ_g + ξ_uψ_u and Ψ = χ_gψ_g + χ_uψ_u (coefficients depend on R), ⟨Λ|D̂|Ψ⟩ = ∫dR D_gu(R) Σ_±(R), Σ_± = ξ_g*χ_u + ξ_u*χ_g.

On z = 0 (ψ_u = ∂_zψ_g = 0): ∂_z(Λ*Ψ) = Σ_± ψ_g∂_zψ_u. Using Herring:

  Σ_± = (ħ²/(2m s_gu ΔE)) ∬_{z=0} ∂_z(Λ*Ψ) dS,

so S(t) = Im ∫dR D_gu(R) (ħ²/(2m s_gu ΔE)) ∬_{S_AB} ∂_z(Λ*Ψ) dS. The weight D_gu/(s_gu ΔE) is bulk. The IAS carries only the coherence factor. The normal derivative of the mutual density ρ_ΛΨ = Λ*Ψ is the failure of the zero-flux condition for the state–costate transition density.

The probability flux uses the antisymmetric combination ξ_g*χ_u − ξ_u*χ_g (J_z = (ħ/2mi)(ξ_g*χ_u − ξ_u*χ_g)ψ_g∂_zψ_u), while S needs the symmetric one. They coincide only when Λ = P_uΨ (then ξ_g = 0 and both reduce to Im(χ_u*χ_g)).

#### 3.4 HJB and local control

- HJB feedback: ε = (2/αħ) Im⟨δV/δΨ*|D̂|Ψ⟩, with Λ = δV/δΨ*. PMP is its characteristic. HJB on the Hilbert space is infinite-dimensional; it has closed forms only on reduced models (bounded two-level, bang-bang as in Boscain–Mason; a mixed quantum–classical (R, P, Bloch) model is finite-dimensional but numerical).
- Local control (and the Gemini "E_opt ∝ IAS flux") is the myopic HJB truncation V ≈ terminal cost, Λ = P_uΨ. It is not the optimum: it neglects the future-cost part of V.
- The Hamiltonian-side nuclear-force costate involves ∂_RΔE = −(T_u − T_g) + bracket terms; the bracket is not negligible (about 14 % at R = 8).

#### 3.5 IAS-defined objective (P3)

- N_B(T) − N_A(T) = 4∫dR s_gu(R) Re(χ_g*χ_u)(T). Terminal costate Λ(T) = Θ̂Ψ with ξ_g = 2s_guχ_u, ξ_u = 2s_guχ_g.
- Fixed-plane continuity gives N_B(T) = ½ − ∫₀ᵀ Φ_IAS dt, so J is a time-integrated IAS flux and δJ/δε(t) = −∫_t^T δΦ_IAS(t′)/δε(t) dt′.
- s_gu is 0.451, 0.469, 0.491, 0.498 at R = 3, 4, 6, 8: the weight is nearly flat.
- Late-time localization needs ε ≳ ε_c(R) ≈ ΔE/R (two-level, assuming D_gu ≈ R/2, which was **not** verified here): about 3.6 × 10⁻³ a.u. at R = 6 and 5.0 × 10⁻⁴ a.u. at R = 8. The exchange splitting, an IAS-scale quantity, sets the field amplitude that re-opens the IAS "shutter". This is a scale estimate, not a solved optimum.

#### 3.6 Answer in one paragraph

A Pontryagin-optimal field exists and is explicit. It has an exact IAS representation (3.3), but that representation is dual to the bulk coherence and the bulk dipole, so it is not independently necessary for plain dissociation yield. The IAS enters the cost itself only for localization/asymmetry objectives (3.5). The Gemini "IAS-locked field" is the zeroth-order HJB truncation, not the optimum.

### Risks and open scientific issues

- 3.3 and 3.5 hold only on the fixed plane z = 0. A driven state has a moving zero-flux surface S_AB(t); the identities do not extend to it.
- g–u derivative coupling vanishes for H₂⁺ by parity, but diagonal BO/adiabatic corrections and rotation-induced Σ–Π coupling (transverse fields) are omitted.
- The two-surface truncation excludes πu, excited σ states and ionization. Strong fields beyond ε_c may violate "non-ionizing".
- The optimum depends on the cost and is not unique (landscape traps in the finite-dimensional reduced model are likely to be absent; not shown).
- The κ-window derivation and the P_L,crit values are mine and have no independent derivation or reference.

### Requested next steps for Codex

1. **Independent derivation checks (blind first if possible, with only the definitions above):**
   - the Σ_± identity (3.3) and the sign of ε*;
   - the κ-window condition (1.3) and the P_L formula; confirm with a direct critical-point search of ρ for ψ = c_gψ_g + c_uψ_u in 3D (axis plus off-axis), including the nucleus-versus-cusp competition.
2. **Cross-check the exact solver** against Bates–Ledsham–Stewart energies, and rerun the table in 1.2 with a convergence study (NL, ξ_max, grid). Replace the hand-computed (T^g − T^u)/(−ΔE′) with a numerical derivative of the exact ΔE.
3. **Two-surface control calculation** (a first pass is done, see Part 4; remaining: convergence, independent re-implementation, more starting guesses). Original spec: exact E_g, E_u, D_gu(R), s_gu(R); solve P2 and P3 by Krotov or GRAPE with BO nuclear wavepackets. Verify S(t) against the bulk ⟨Λ|D̂|Ψ⟩ to about 1e-4; compare ε*, local control and a chirped ω = ΔE(R(t)) field per unit fluence; test whether ε* tracks Φ_IAS or ∂_zρ_ΛΨ; test ε_c(R) scaling at R = 6–10 with the exact D_gu.
4. Only after the above pass: decide whether any of this belongs in the C17 + WL15 triple stack and the site. Library and tests stay C17/WL15; Python is scratch only.

### Constraints that apply (from `AGENTS.md`)

- Nothing outward without an explicit go: no push, tag, release or upload.
- Commits are signed with no AI attribution or co-author trailers.
- Numbers on site pages come only from computations with provenance. Nothing in the Gemini answer's lab-signature section (1.2) may be published.
- Notation: calligraphic ℒ for Lagrangian densities, upright L for integrated Lagrangians, `BO` downstairs. A fixed-R mass-only model has no nuclear RDM.
- The review gate applies before any page reaches `passed`.

### Part 4: Same or different? State-wavefunction optimum vs IAS-property fields (added 2026-12-03, afternoon)

Question asked: is the optimal dissociation control determined from the state wavefunction the same as the one determined from IAS properties?

#### 4.1 Analytic answer (three cases)

- (a) **Same field**, if the IAS data are the state–costate transition density: S(t) = Im∫dR D_gu (ħ²/2m s_gu ΔE)∬_{z=0}∂_z(Λ*Ψ)dS (Part 3.3). It needs Λ, a backward propagation of the full wavefunction, plus the bulk D_gu(R).
- (b) **Different (suboptimal) field**, if only IAS properties of Ψ(t) are used (flux Φ_IAS ∝ Im(χ_g*χ_u), traction): that is local control, the HJB truncation Λ = P_uΨ. By Herring, "IAS-flux locking" and the bulk-coherence local-control field are the same function pointwise in R.
- (c) **Frequency only**, if only static R-dependent IAS properties are used: ħω(R) = ΔE(R) = (ħ²/2m s_gu)∬ψ_g∂_zψ_u dS gives the chirp but not amplitude, phase or timing.

#### 4.2 Numerical test (scratch Python, outside the library; first pass)

Files in `/home/ecbrown/.gemini/antigravity-cli/brain/0379f07f-e1e3-4b91-9c82-0173c97aa37f/scratch/`: `surfaces.py` (exact surfaces; output `surfaces.npy`, `surf_out.txt`), `control.py` (propagation, GRAPE/PMP, local control, chirp; output `control_out.txt`, `control_results.json`, `eps_opt_lam*.npy`), `ias_check.py`, and `h2plus_check.py` (the exact solver they import). Run with the `v/` venv; set `OMP_NUM_THREADS=1` for `control.py`.

Model:
- Exact clamped-nucleus surfaces V_g, V_u (total, including 1/R), μ_gu = ⟨ψ_g|z|ψ_u⟩, s_gu, the plane integral F(R) = ∬ψ_g∂_zψ_u dS and ΔE, on 18 R points in 0.8–14 (cubic splines; beyond 14 the surfaces use −2.25/R⁴ shifted to match and μ = μ(14) + (R−14)/2). Surface check: V_g(2) = −0.602634, V_u(2) = −0.167534; ⟨ψ_g|ψ_g⟩ = 1.0000002; **max |F/(2 s_gu ΔE) − 1| = 7.1 × 10⁻⁴** over the grid (Herring identity, plane integral vs gap).
- μ_gu is below R/2 at large R: 6.9765 at R = 14, 3.9259 at R = 8 (about 2 % low at R = 8). The ε_c ≈ ΔE/R estimate in Part 3.5 used R/2.
- 1D nuclear grid R ∈ [0.8, 40], N = 1536, reduced mass 918.076, Strang split operator, Δt = 0.5, T = 800 a.u., piecewise-constant control per step, H = [[V_g, −εμ],[−εμ, V_u]] + T_R, bound |ε| ≤ 0.1 a.u. Initial state: the v = 0 level of V_g (E₀ = −0.597399, i.e. D₀ = 0.0974 E_h, ⟨R⟩ = 2.0633).
- Yield P = population at R > 10 at T. Fluence F = ∫ε²dt. Objective J = P − λF. Field-free yield 7 × 10⁻¹².
- PMP/GRAPE uses the exact discrete adjoint of the split-operator step (central differences for dP/dε), L-BFGS-B, 120 iterations, started from the best-J chirp pulse. Fields compared at the same λ:
  - **PMP optimum** (state + costate).
  - **Chirp, IAS-static**: Gaussian envelope (τ ∈ 5…120, A ∈ 0.002…0.08, t₀ = 150), instantaneous frequency ΔE(R_c(t)) along the classical trajectory on V_u.
  - **Local control, state-only coherence (= IAS flux)**: ε = −k∫μ Im(χ_u*χ_g)dR, clipped, seeded with ε = 10⁻³ for six steps; k ∈ {0.003…1}, clip ∈ {0.02, 0.05, 0.1}.

Results (J = P − λF):

| λ | J PMP | (F, P) PMP | J best chirp | J best local control |
|---|---|---|---|---|
| 0.1 | 0.9676 | (0.2815, 0.9957) | 0.8509 | 0.5421 |
| 0.3 | 0.9170 | (0.2335, 0.9870) | 0.7605 | 0.5068 |
| 1.0 | 0.7990 | (0.1492, 0.9483) | 0.5500 | 0.3881 |
| 3.0 | 0.5705 | (0.0921, 0.8467) | 0.3640 | 0.0488 |
| 10.0 | 0.1700 | (0.0344, 0.5135) | 0.0604 | −0.0000 |

For example at λ = 1 the PMP field gives P = 0.948 at F = 0.149, against P = 0.714 at F = 0.164 for the best chirp.

Implementation checks of the PMP/IAS representation (these validate the code and the Part 3.3 identity, not the physics):
- At the optimum, ε* = S/λ holds to 0.3–2.8 % on interior (non-bound) samples; no samples were at the bound. The unpenalized gradient/(2Δt) agrees with the costate S(t) to 0.3–0.4 %.
- S computed from the plane integral and Herring (S_IAS = −Im∫μ Σ_± F/(2 s_gu ΔE)dR) vs the bulk ⟨Λ|D̂|Ψ⟩: relative difference 2.0–2.6 × 10⁻⁵ at λ = 0.1, 1, 10 (R ≤ 14, log-interpolated F and ΔE). So the Part 3.3 representation is numerically exact to the Herring residual.
- The mutual-flux combination ∫μ Im(ξ_g*χ_u − ξ_u*χ_g) differs strongly from S: correlation with S is −0.02, −0.02, −0.22, −0.41 and −0.82 at λ = 0.1, 0.3, 1, 3, 10, and the relative L2 difference |S − S_flux|/|S| runs from 2.7 (λ = 10) up to 2 × 10³ (λ = 0.1). The IAS flux of the true costate is **not** the switching function; the density-gradient form ∂_z(Λ*Ψ) is.

**Correction after a solver fix (same day).** The first surface grid used a root-finder shooting range ξ_max = 12, which was too short at small R (see 5.3). Regenerating `surfaces.npy` with ξ_max = 40 changed V_u by 2.2 × 10⁻² at R = 0.8, 3.5 × 10⁻³ at R = 1.0, 1.2 × 10⁻⁵ at R = 1.5 and by ≤ 2 × 10⁻⁸ at R ≥ 2 (V_g by ≤ 6.5 × 10⁻⁵). The whole control comparison was rerun on the corrected surfaces (`control_out.txt`; the first run is kept as `control_out_xmax12.txt`, `surfaces_xmax12.npy`). The table above is from the first run; the rerun differs by at most 4 × 10⁻⁴ in J: J_PMP = 0.9675, 0.9170, 0.7991, 0.5705, 0.1700; best chirp 0.8509, 0.7605, 0.5501, 0.3640, 0.0604; best local control 0.5421, 0.5069, 0.3882, 0.0492, 0.0000 at λ = 0.1, 0.3, 1, 3, 10 (λ = 1: F = 0.1490, P = 0.9481). The PMP check |ε − S/λ|/|ε| in the rerun is 0.3–2.8 %, the S_IAS vs S_bulk difference is 2.0–2.6 × 10⁻⁵, and the correlations of S with S_flux are unchanged to 3 digits (−0.02, −0.02, −0.22, −0.41, −0.82). The conclusions in 4.3 stand.

#### 4.3 What this supports and what it does not

Supports (for this model, one run each):
- The exact state+costate IAS representation reproduces the PMP field (case a).
- The state-only IAS-flux field (local control, case b) and the static-chirp field (case c) are both clearly worse than the PMP optimum at every λ tested, and local control is worst. This is consistent with the Part 3 expectation that the IAS data of Ψ alone carry no future-cost information.

Does **not** show:
- That the PMP optimum is global: it was started from the best chirp, L-BFGS ran 120 iterations, and only one starting guess was used per λ.
- That the baselines are best-possible members of their families (coarse grids in τ, A, k, clip; fixed t₀ = 150; chirp from the classical trajectory only).
- Convergence in Δt (0.5), grid (1536 points to R = 40), surface interpolation (18 points; large-R spline behavior of V_g, V_u, μ, s_gu), the yield window (R_c = 10, T = 800), or the bound.
- Anything beyond the g–u two-surface truncation: no ionization, no πu, no rotation, no HD⁺ (where the g–u derivative coupling is nonzero).

#### 4.4 Handoff requests specific to Part 4

1. Independently re-implement the propagator and the discrete adjoint; check the gradient against finite differences of J for a handful of control samples.
2. Convergence study: Δt = 0.25, N = 3072 with R_max = 60, more R points (especially 8–14), T = 1200, R_c = 8 and 12, and several random and structured starting guesses per λ. Report whether the PMP optimum changes and whether any baseline improves.
3. Tune the local-control family (state-dependent gain, delayed seeding, Lyapunov variant) and the chirp family (t₀, pulse area and chirp rate) before concluding the ordering PMP > chirp > local control.
4. Cross-check the Part 3.3 identity and the S vs S_flux difference with an exact derivation, blind first. Include the sign of D̂ and the Σ_± versus mutual-flux distinction.
5. Decide whether this belongs in the C17 / WL15 stack. Nothing here is library-ready.

### Part 5: Does Ψ_chem determine the IAS, and do the IAS plus ℒ_chem determine Ψ_chem? (added 2026-12-03, late afternoon)

Scope: H₂⁺ in the clamped limit (one electron, parametric R), with remarks on the full ℒ_chem state. ℒ_chem is read as the repo's Dirac–Maxwell ledger (`reviews/lchem.md`). "IAS with all ℒ_chem terms" was analysed under three readings: (R1) the IAS plus integrated basin terms (N, L(Ω), K, G, V, multipoles); (R2) the IAS plus the local fields of all terms restricted to the surface (Cauchy-type data); (R3) the IAS plus ℒ_chem as the equations of motion (the Hamiltonian). "Unique" means up to global phase and gauge. All of this is analytic except the two checks in 5.3.

#### 5.1 Q1: does Ψ_chem(t) determine IAS(t)? Yes, as a map, with caveats

- IAS(t) = separatrix of ∇ρ(·,t) (or of Γ_MC at finite mass, or Γ_e = ψ†ψ in the relativistic electron sector). It is a functional of a one-body marginal of |Ψ_chem|², and is invariant under phase and gauge.
- The normal velocity u_n follows from differentiating ∇ρ·n = 0 in time with ∂_tρ = −∇·j. So Ψ(t) plus ℒ_chem fixes both IAS(t) and u_n(t).
- Caveats:
  1. Nodal or degenerate ρ. For 1σ_u, ρ_u = 0 on the whole midplane, so the surface is a non-isolated minimum set and is not determined by an isolated BCP.
  2. The surface depends on which field defines it. At finite mass, ρ_e and Γ_MC give different surfaces (see `MASS_RESPONSE_HANDOFF.md`).
  3. The Reynolds condition (j − ρu_S)·n = 0 alone does not select a surface, since every material surface satisfies it. The instantaneous ∇ρ·n = 0 condition is what defines it.

#### 5.2 Q2: do the IAS and ℒ_chem determine Ψ_chem? No in general; one exact positive case

| Data | Determines Ψ? |
|---|---|
| IAS geometry only | No |
| IAS + finite regional integrals (R1) | No |
| IAS + H, stationary nodeless one-electron (R3) | Yes (Neumann argument below) |
| IAS + local fields on S, known H (R2) | Yes up to global phase, in principle; ill-posed |
| IAS(t) + H, time-dependent | No (needs j) |
| Full Ψ_chem (finite-mass nuclei, spin, photons, many-body) | No |

- **(R1) No.** All σ_g and σ_u states, for every R and any parametric vibrational weighting, share the flat midplane z = 0. A finite list of regional integrals cannot fix an infinite-dimensional state. Time-reversal partners (Ψ and Ψ*; πu m = ±1) share ρ, IAS, σ, G and K; they differ only in current-odd terms, which matter only when A or B is present.
- **(R3) Yes for stationary, nodeless, one-electron states.** For real ψ > 0, ∇ρ·n = 0 implies ∂_nψ = 0 on S. Then ψ restricted to each basin is a positive Neumann eigenfunction of H on that basin, hence its lowest, and unique up to scale. Self-consistency requires the two basin Neumann ground energies to be equal, which is how the IAS fixes E.
  - Check: ψ_g restricted to z > 0 is the lowest Neumann state; ψ_u is the lowest Dirichlet state.
  - Ground states give ψ = √ρ already, so the IAS adds nothing there.
  - Excited g states are higher Neumann states of the same plane, so the plane alone does not name the state. The full critical-point graph is also needed.
- **(R2) Yes for one electron with known H, up to global phase, in principle.** The data ρ|_S, ∂_nρ|_S (= 0 on the IAS) and j|_S give Ψ|_S and ∂_nΨ|_S. Unique continuation then fixes Ψ off the surface. The problem is severely ill-posed (logarithmic stability) and the data must be compatible.
  - At nodes the phase is undefined, so second-order terms are needed; σ_zz = −G supplies |∂_nψ| on the u-state nodal plane.
  - Stationary case: expected from Jerison–Kenig for Coulomb potentials (1/r ∈ L^{3/2}_loc in 3D); this was recalled, not checked.
  - Time-dependent case: needs Cauchy data on S(t) over a time window. This is an expectation only; I did not verify the unique-continuation theorem for it.
- **Time-dependent, IAS plus H only: no.** ∂_nρ = 0 carries no phase information and Ψ is complex. This agrees with Part 4: the IAS data of Ψ alone cannot reproduce the PMP field without the costate.
- **Full Ψ_chem: no.** The IAS is a 2D slice of a one-body marginal and cannot fix a joint nuclear wavepacket, spin sector or photon state. At best multicomponent Runge–Gross-type results need all species densities plus an initial state. I did not construct an explicit HD⁺ counterexample.

#### 5.3 Numerical checks (scratch Python, outside the library)

Files in `/home/ecbrown/.gemini/antigravity-cli/brain/0379f07f-e1e3-4b91-9c82-0173c97aa37f/scratch/`: `neumann_check.py` and `tr_check.py` (run with the `v/` venv).

**Neumann/Dirichlet half-space test (independent of separation of variables).**
- Method: Rayleigh–Ritz on the half-space η ∈ [0,1], with basis e^{−αx}L_p(2αx)·P_q(2η−1), α = R/2, P = 26, Q = 12 (351 functions after orthogonalization), exact polynomial-times-exponential quadrature. The Neumann boundary condition is natural (not imposed); the Dirichlet case uses Q_q − Q_q(0).
- Results (electronic energies):

| R | E_Neumann (var.) − E_g (exact) | E_Dirichlet (var.) − E_u (exact) | max\|∂_ηψ\|/max\|ψ\| on plane |
|---|---|---|---|
| 2 | −5.6 × 10⁻¹² | −1.9 × 10⁻⁸ | 3.2 × 10⁻⁴ |
| 4 | +5.2 × 10⁻¹² | +3.8 × 10⁻¹² | 1.1 × 10⁻³ |
| 8 | +1.7 × 10⁻¹¹ | +1.7 × 10⁻¹¹ | 4.8 × 10⁻³ |

- The variational Neumann ground energy equals E_g (so ψ_g|z>0 is the lowest Neumann state) and the Dirichlet one equals E_u, both to about 1e-11 except one small outlier. The R = 2 Dirichlet value lies 1.9 × 10⁻⁸ below the "exact" E_u, which a variational bound cannot do; this points to the exact shooting solver at R = 2, not to the half-space test, and was not resolved.
- Natural-boundary residual on the plane ≤ 0.5 %, as a ratio of maxima (basis truncation).
- **R = 2 outlier resolved.** The 1.9 × 10⁻⁸ discrepancy was the exact solver's shooting range, not the half-space test. Re-solving E_u(R = 2) with ξ_max = 25, 30 (ODE rtol 1e-13, start offset 1e-8, Legendre basis 60 or 90, DOP853 or Radau) gives −0.6675343922 in every case, equal to the half-space variational value; E_g = −1.1026342145 in every case. With ξ_max = 12 the root was −0.6675343736. At smaller R the same truncation is far larger (E_u error 1.2 × 10⁻⁵ at R = 1.5, 3.5 × 10⁻³ at 1.0, 2.2 × 10⁻² at 0.8; E_g error 6.5 × 10⁻⁵ at 0.8). `h2plus_check.py` now uses ξ_max = 40 in the root finder; Part 2 numbers (R ≥ 3) are not affected at the digits quoted.

**Time-reversal-partner test (symbolic, field-free).**
- ψ = (x ± iy)(e^{−r_A} − e^{−r_B})e^{−(x²+y²)/3} at R = 2, evaluated at one point: ρ, σ_ij, G and K are identical for the two partners (differences exactly 0.0); j(+) = −j(−) exactly, e.g. j(+) = (0.01379, 0.02429, 0) and j(−) = (−0.01379, −0.02429, 0).
- Not tested: the A and B coupling terms, a finite-field state, or HD⁺.

**Plane-shift (Neumann-bracketing) test: done.** For a cut z = z₀, let Ω^± be z ≷ z₀ and E_N^± the lowest Neumann eigenvalue of H on Ω^±. Rayleigh–Ritz in prolate-spheroidal coordinates (Ω^± ⇔ η ≷ 2z₀/(Rξ); 25 × 15 basis; `plane_shift.py`). Bracketing says E_g ≥ min(E_N^+, E_N^-) for every cut, with equality iff ∂_nψ_g = 0 on the cut. Results:
- R = 4 (E_g = −0.7960848837): z₀ = ±0.06 gives min = −0.7985015693, E_g − min = +2.4 × 10⁻³; z₀ = ±0.5 gives +2.6 × 10⁻²; z₀ = ±1.5 gives +1.1 × 10⁻¹. At z₀ = 0, E_N^± = −0.7960848825 (E_g − min = −1.2 × 10⁻⁹, a variational excess), E_N^+ − E_N^- = 3 × 10⁻¹⁴.
- R = 8 (E_g = −0.6275703886): z₀ = ±0.12 gives +3.9 × 10⁻⁴; ±1.0 gives +6.9 × 10⁻³; ±3.0 gives +1.2 × 10⁻¹. At z₀ = 0, E_g − min = −1.7 × 10⁻¹¹ and E_N^+ − E_N^- = 1.7 × 10⁻¹⁴.
- The sign of E_N^+ − E_N^- flips only at z₀ = 0, and min(E_N^+, E_N^-) is largest there, equal to E_g.
- So the IAS is the cut that maximizes min(E_N^A, E_N^B), and the two basin energies are equal exactly there. This is the numerical form of "the IAS fixes E". Tested for the planar cuts z = z₀ only, not for curved cuts.

#### 5.4 Handoff requests specific to Part 5

1. Blind derivation checks: the Neumann argument (positivity, ground-state property, equal-energy self-consistency), and the unique-continuation claims for the stationary and the time-dependent Cauchy problem, stating the exact hypotheses.
2. (Done: plane-shift test, above.) Extend it to curved cuts: show that no curved cut gives a larger min(E_N^A, E_N^B) than the planar IAS.
3. (Done: the R = 2 E_u mismatch was the ξ_max = 12 truncation.) Rerun the Part 2 table (R = 3–8) with ξ_max = 40 as a convergence check.
4. Construct an explicit H₂⁺ / HD⁺ nonBO example of two distinct Ψ_chem with the same Γ(r,t) and IAS (or show none exists in a stated sector).
5. State which definition of IAS(t) (instantaneous gradient vs Reynolds material surface) the site and library will use, and keep the other out of any "uniqueness" statement.

### Part 6: The Part 5 questions repeated for every quantum particle of H₂⁺ (added 2026-12-03, evening; analytic only)

Question: for each quantum constituent of H₂⁺ in the full non-BO ℒ_chem description, (Q1) does the state determine that species' IAS, and (Q2) do the species' IAS plus ℒ_chem determine the state? Species: the electron (nonrelativistic Pauli and relativistic Dirac), the two protons (identical fermions, spatial exchange tied to nuclear spin and rotation), the nuclear spins, the photon/Maxwell field, and the joint three-body state. Notation as in `MULTICOMPONENT_HANDOFF.md`: ρ_s^(1) species marginals, Γ_MC = Σ_s (m_e/m_s)ρ_s^(1) ≥ 0, Γ_e = ψ†ψ. This part is analytic. **No new numerical check was run;** the only numerical support is Part 5 (electron, clamped limit) and the HD⁺ numbers already in `MASS_RESPONSE_HANDOFF.md`.

#### 6.0 A frame is required for any species IAS

H₂⁺ is translation- and rotation-invariant. For a total-momentum eigenstate, one-body marginals in the laboratory frame are uniform, and for J = 0 every body-fixed marginal averaged over orientation is isotropic about the center of mass. So a lab-frame "IAS" does not exist. All species IAS below mean body-fixed (internuclear-axis) conditional or marginal densities, as in `MASS_RESPONSE_HANDOFF.md`. The map from Ψ to these densities integrates out the orientation (and other coordinates), so it is many-to-one even before any IAS is taken.

#### 6.1 Per-species answers

| Species | Field defining its IAS | Q1: state → IAS | Q2: IAS + ℒ_chem → state |
|---|---|---|---|
| Electron (Pauli) | ρ_e(r) or conditional ρ_{e∣R}; Γ_MC at finite mass | Yes, as a functional of the body-frame marginal. In H₂⁺ the g state is exchange-symmetric, so the surface is the flat midplane at any mass (z_BCP = 0 to roundoff per `MASS_RESPONSE_HANDOFF.md`); it carries no mass information. | Clamped limit: yes for stationary nodeless states (Part 5, Neumann). Finite mass: not established; see below. |
| Electron (Dirac) | Γ_e = ψ†ψ (plus the Compton skin) | Yes. Nodes of Γ_e give degenerate surfaces. | The 16 bilinear covariants determine a Dirac spinor pointwise up to a phase (Crawford; Takabayasi–Hestenes). The IAS alone does not; the full local covariants do pointwise, but on S only they give the spinor on S, and continuation off S is the Part 5 (R2) problem. |
| Proton(s) | ρ_p^(1) (trace 2, identical, no A/B labels); for HD⁺, ρ_H and ρ_D separately | Yes in the body frame. In the BO-product limit the nuclear marginal is χ(R)²; v = 0 is one nodeless basin, so the IAS is empty. | No. The IAS (midplane between the proton peaks) leaves vibration, rotation and the nuclear-spin sector undetermined. In the exchange-odd sector ρ vanishes on the exchange surface, so the IAS is a degenerate nodal set (like 1σ_u). |
| Nuclear spin (I = ½ each) | None of its own: a scalar density is spin-blind. Spin/magnetization densities exist but define no IAS in the repo's scalar sense. | The IAS depends on spin only through the exchange symmetry of the spatial part (ortho/para, J parity). | No. The spin sector is not visible to the IAS beyond the nodal-plane effect above. |
| Photon / Maxwell field | None. Photons have no position-space probability density. | Not applicable. The longitudinal Coulomb field is fixed by the matter charge densities (Poisson), so it adds no independent data; the transverse radiation field affects the matter IAS only through dynamics (retardation, back-reaction, O(α)). | No. The transverse radiation-field state is independent of the matter IAS. The field enters the ℒ_chem terms on S through the Maxwell-stress flux. |
| Joint (e, p, p) state | Zero-flux hypersurface Σ of |Ψ|² in configuration space | Yes. | Stationary nodeless one-state case: yes, in configuration space (Neumann argument below). Time-dependent: needs Cauchy data on Σ(t). |

- **Why the electron Q2 result does not carry over to finite mass.** In the exact-factorization form Ψ = χ(R)Φ_R(r), Φ_R obeys an equation containing ∂_RΦ terms (non-adiabatic coupling), not a Schrödinger problem in r at fixed R. So the Part 5 Neumann argument is established only in the clamped limit. I did not derive a finite-mass Neumann statement for Φ_R.
- **Why the joint-space case works.** For a nodeless real stationary Ψ (lowest state in its symmetry sector), ∇_q|Ψ|²·n = 0 on Σ gives ∂_nΨ = 0 there, so Ψ restricted to each side is the lowest Neumann eigenfunction of the full H_chem (all species' kinetic terms) on that side, unique up to scale, and the two sides' energies are equal. Per-species 3D IAS data are not enough, because ∂_nρ_s = 0 for a marginal does not imply ∂_nΨ = 0 for the joint state (the marginal sums over the other coordinates). It carries over only when Σ is a cylinder over a 3D surface, as it is for the BO-product state where Σ ⊇ {z = 0} × R.
- **Identical protons.** Full antisymmetry (spatial ⊗ spin) selects the exchange-even spatial sector for nuclear-spin singlets (para, even J) and exchange-odd for triplets (ortho, odd J). In the exchange-odd sector ρ_joint = 0 on the exchange surface, so the nodeless-Neumann argument holds only within the fundamental domain with Dirichlet data on that surface.
- **Multicomponent Hohenberg–Kohn.** Species-density theorems need external potentials; a self-bound molecule has none. I did not verify any multicomponent theorem that fixes Ψ from species densities for Coulomb-bound systems in a body frame. Open.

#### 6.2 What is established and what is not

- Established (analytic): the frame requirement (6.0); electron IAS flatness for the H₂⁺ g state by exchange symmetry (cited from `MASS_RESPONSE_HANDOFF.md`, which reports it computed); the joint-space Neumann argument for a nodeless real stationary state; the cylinder condition.
- Established numerically (earlier, clamped limit only): Part 5.3 (Neumann/Dirichlet test, time-reversal partners) and the plane-shift test.
- Not established: any finite-mass electron Q2 statement; any species-resolved numerical test; the Dirac-sector claims beyond the cited bilinear-covariant theorem; the multicomponent uniqueness theorem; the photon-sector statements beyond standard facts.

#### 6.3 Handoff requests specific to Part 6

1. Blind derivation checks: the joint-space Neumann argument (positivity of the lowest state in the stated sector, cylinder condition, equal-energy self-consistency), and the claim that ∂_nρ_s = 0 for a marginal does not give ∂_nΨ = 0.
2. Compute the J = 0 non-BO H₂⁺ and HD⁺ states (the `rfwb` research solver stores the full three-body coefficients) and test the joint-space bracketing: for cuts z = z₀ applied at all R, check that min(E_N^+, E_N^-) is maximal at the zero-flux hypersurface of |Ψ|²; for HD⁺ the optimal cut is expected to shift with mass (compare with the −4.13 × 10⁻⁴ bohr BCP shift in `MASS_RESPONSE_HANDOFF.md`).
3. Compute and compare the species IAS for the same state: ρ_{e|R}, ρ_e, ρ_p (body frame), and Γ_MC. Report which differ and by how much.
4. Test the exact-factorization electronic equation for a real stationary H₂⁺ J = 0 state: determine whether Φ_R satisfies a Neumann relation on the midplane and what replaces the Schrödinger eigenproblem.
5. State explicitly in the site and library which frame (Eckart, internuclear axis, or the research code's midpoint-electron convention) every species IAS uses.

### Part 7: Is the IAS information-reducing with no value beyond QTAIM? (added 2026-12-03, evening; assessment plus one new check)

The maintainer's concern: the IAS is a many-to-one function of the state, so it may have no value beyond existing inside QTAIM. Assessment for H₂⁺ (one electron, clamped), from Parts 4–6 and one new numerical check.

#### 7.1 What supports the concern (all from this handoff)

- The IAS does not determine the state (Parts 5 and 6; example: Ψ and Ψe^{iκz} share ρ and the IAS at t = 0).
- The IAS representation of the optimal-control switching function (Part 3.3) is an exact rewrite of a bulk quantity via Herring, verified to 2 × 10⁻⁵; it adds no information. IAS-only fields (local control, static chirp) did worse than the PMP optimum at every penalty tested (Part 4).
- The Gemini answer's lab-signature claims were unsupported or quantitatively wrong (Part 1).
- For homonuclear H₂⁺ the IAS is the bisecting plane by symmetry, identical to a Voronoi cut. H₂⁺ therefore cannot show any advantage of the IAS over a trivial partition.

#### 7.2 What does have content (one electron, ground state, planar cuts only)

- **Variational characterization independent of QTAIM.** By Neumann bracketing, E_g ≥ min(E_N^A, E_N^B) for every cut, with equality only on the zero-flux plane (Part 5.3, R = 4 and 8). The IAS is the cut that maximizes the smaller basin Neumann ground energy, i.e. the optimal decoupling cut.
- **The cusp slope equals the integrated IAS traction.** Shape derivative (Hadamard) of the Neumann energy with ∂_nψ = 0 on the IAS gives dE_N^±/dz₀ = ∓ T_zz^g / N(Ω_B), with T_zz^g = ∬(V − E)ρ dS + ½∬|∇_⊥ψ|² dS (the Part 1.2 form) and N(Ω_B) = ½. So a cut misplaced by δ costs |δ|·T_zz^g/N(Ω_B) = 2|δ|T_zz^g in the Neumann lower bound. Numerical check (`slope_check.py`; (E_g − E_N^+)/z₀ and (E_N^- − E_g)/z₀ at z₀ = 0.005):
  - R = 4: 0.038914 and 0.038671 (mean 0.038793) vs 2T_zz^g = 0.038788.
  - R = 8: 0.002987 and 0.002964 (mean 0.002976) vs 2T_zz^g = 0.002976.
  - The two one-sided slopes converge to 2T_zz^g as z₀ → 0 (z₀ = 0.02, 0.01, 0.005).
  So the IAS normal stress has a definite meaning beyond QTAIM bookkeeping: the stiffness with which the optimal partition is selected.
- **Discrete classification.** The existence or loss of the IAS in a driven state is a sharp event with a computed threshold, P_L,crit ≈ 0.083, 0.046, 0.011, 0.0018 at R = 3, 4, 6, 8 (Part 1.3). This is a compressed order parameter, but the same threshold can be computed from Ψ directly.
- **Cheap, size-extensive partition for many-electron systems.** This is where the usual value claim lives. It cannot be tested on H₂⁺ and was not tested here.

#### 7.3 What would test the value claim

1. Use a case where the IAS differs from a trivial cut: a one-electron heteronuclear system (HeH²⁺ clamped, Z = 2 and 1). The IAS is curved there. Test whether it is the maximin cut among all cuts (not only planes), and whether the cusp-slope identity ∓T_zz/N generalizes to a curved surface (∬ over S of the normal stress).
2. For an N-electron system, test whether IAS-derived subsystem energies give a tighter bound or a more transferable quantity than Voronoi, Hirshfeld or fixed-plane partitions.
3. Define a sufficiency test: a task (a bound, a transferable property, a response) where an IAS-derived quantity predicts the answer with less information than Ψ, and compare against alternative partitions.

#### 7.4 Limits

Everything in 7.2 is one electron, the ground state, and planar cuts, with variational (not exact) half-space energies of about 1e-9 accuracy. The Hadamard formula is quoted from memory and is supported here only by the two numerical checks above. Nothing has been reviewed.

---

## Part 9: Open-atom Mori-Zwanzig

**Open-atom Mori–Zwanzig / QTAIM handoff**

*Merged on 2026-12-11 from `OPEN_ATOM_MORI_ZWANZIG_HANDOFF.md`, untracked in the main checkout until then.*

**Date:** 2026-12-03  
**Status:** research goal paused; no calculation is running.  
**Scope:** Direction 1, testing whether QTAIM-defined atomic observables support a useful open-system memory model. The Au₂₀/thiol/STM message was sent in the wrong window and is on hold; it is outside this handoff.

### Objective

Develop a defensible path from QTAIM's spatially defined open atoms to a reduced dynamical model under the full chemical Lagrangian. The first question is narrow: can a Mori projection built from an explicit basin observable and its conjugate response reconstruct a reference correlation or response, and does that reduction later predict a chemical outcome better than standard baselines?

Keep three claims separate:

1. **Formal identity:** Mori–Zwanzig gives an exact projected equation once the microscopic generator, state or ensemble, inner product, resolved observables, and projector are specified.
2. **QTAIM-specific calculation:** the basin makes the population/current observable spatially concrete. Its surface-current representation and finite-basis error must be validated independently.
3. **Chemical usefulness:** a memory model matters only if it predicts held-out response or fragmentation better than energy, dipole, and nuclear-flux baselines.

The exact identity and the continuity equation are not themselves new QTAIM causal laws. A moving IAS, a delocalization index, or an `A → B → A` interpretation does not automatically supply the memory kernel. FFLUX is not established as the Markovian limit of Mori dynamics; treat it as a separate static IQA force-field comparator. AOC remains a proposed transferable-subsystems engine whose atoms are QTAIM atoms.

### Current rung and numerical status

The exploratory research calculation is clamped-nuclei H₂⁺ at fixed `R = 2 bohr`, in a field-free, finite-basis canonical ensemble. The reference basin is the symmetry half-space and

```text
q = N_A − 1/2
```

The scalar Mori kernel reconstructs its same-basis equilibrium autocorrelation. A joint `(q, μ_z)` projection also reconstructs the direct finite-basis q–dipole response and passes a weak-field comparison against retained-space CF4 propagation. These are internal consistency checks, not basis convergence, independent wavefunction validation, or a chemical prediction.

Key diagnostics recorded in the current handoff and audit:

- Scalar direct-spectral/Volterra autocorrelation maximum residual: `1.933e−5`.
- Surface-current versus represented `i[H,q]` relative residual: `0.818` unweighted and `0.170` in the Kubo–Mori-weighted norm. This remains a material unresolved mismatch.
- The 48-state cutoff retains `99.888%` of scalar q covariance, yet its kernel differs from the 63-state result by `35.4%` RMS. Covariance or correlation agreement alone does not establish kernel convergence.
- Joint `(q, μ_z)` response reconstruction error: `1.55e−5` relative RMS; the direct response versus weak-field CF4 check is about `9.3e−7` relative RMS in the same finite model.
- The 48-state joint projection retains `99.9835%` of covariance and closely tracks the response, while its kernel differs by `49.4%` RMS from the 63-state kernel. The two-state joint covariance is rank-deficient.

All cutoffs above are active-state truncations inside one finite basis, not a basis-convergence sequence. A q-only projection also is not a field-response model: a longitudinal electric field couples to the total dipole, so the resolved observable set must include `μ_z` for that question.

### First work on resume

Resolve and characterize the current/commutator mismatch before adding moving basins or more degrees of freedom:

1. Verify operator sign, units, normalization, basin orientation, and the current convention at the matrix-element level.
2. Vary basis size/quality, electronic-state coverage, and surface quadrature independently. Do not describe an active-state cutoff as basis convergence.
3. Compare the independently integrated surface-current matrix with the projected commutator, including both raw and Kubo-weighted residuals. In a truncated basis, `Π[H, Θ]Π` need not equal `[ΠHΠ, ΠΘΠ]`; diagnose that projection defect rather than forcing equality.
4. Inspect which transitions dominate the residual and the scalar/vector kernels. Establish convergence of the kernel itself and of the target response, not just the q covariance.
5. Obtain independent mathematical and numerical review before interpreting the finite-basis surface current as a validated QTAIM memory channel.

Only after this fixed-reference rung is understood:

6. Derive moving-IAS kinematics, Reynolds transport, and time-dependent/nonlinear projector terms, including the surface-sweep term. Do not reuse the stationary equilibrium FDT unchanged for driven dynamics.
7. Add nuclear `R, P` variables and finite-mass H₂⁺/HD⁺ only after declaring whether the IAS comes from a conditional electronic density, a marginal density, or a multicomponent field. Compare QTAIM flux integrals with independently computed charge-resolved fragments, keeping ionization separate.
8. Test out-of-sample prediction against energy, dipole, and nuclear-flux baselines. Only a demonstrated predictive increment supports a chemical-impact claim.

### Implementation and performance boundary

The present Mori work is a Python research prototype in the separate RFwB worktree. It is not a QTAIM library capability. Do not port it into the library until the observable, equations, numerical convergence, and independent validation are settled.

Any capability that is promoted into QTAIM must follow the repository contract: portable C17, reentrant and thread-safe state, OpenMP over pure kernels, deterministic fixed-order reductions, and matching native Wolfram Language and WL+C behavior. Use the user's available cores for independent work when useful, while avoiding nested OpenMP/BLAS oversubscription; preserve serial/threaded numerical agreement. Keep exploratory implementations in the research worktree.

### Site and publication status

The research article `research-ga-graphics-reconstruction` has been narrowed to describe moving-basin MZ as a proposal and to remove the unsupported FFLUX-limit implication. Its manifest is `awaiting_review`; the edited source has not passed the independent mathematics, data, and citation review required by `AGENTS.md`. The existing `docs/` output is older than that source. Do not mark the article passed, rebuild for release, publish, push, or upload until the review and explicit authorization requirements are met.

The long-term goal is to implement justified QTAIM capabilities and publish reviewed explanations. The immediate status is paused; this handoff records what to resume and does not authorize outward publication.

### Primary working files

- Repository claim audit and derivations: [CAUSAL_QTAIM_BRIEF_AUDIT.md](CAUSAL_QTAIM_BRIEF_AUDIT.md), especially “What Direction 1 could credibly become” and “Required derivations before claiming a theorem.”
- Repository status summary: [HANDOFF.md](#part-10-architecture-and-earlier-checkpoints), current implementation update.
- Field and dissociation context: [FIELD_RESPONSE_HANDOFF.md](#part-4-field-response) and [IAS_CONTROL_HANDOFF.md](#part-7-h2-dissociation-control-and-the-internuclear-plane).
- Exploratory H₂⁺/HD⁺ finite-mass context for a later rung: [MASS_RESPONSE_HANDOFF.md](#part-5-h2-and-hd-finite-mass-response).
- Research implementation and run record: [`h2p_mori_kernel.py`](/home/ecbrown/src/rfwb-open-atom-mori/tools/research/h2p_mori_kernel.py) and [detailed calculation handoff](/home/ecbrown/src/rfwb-open-atom-mori/docs/status/handoff-2026-12-03-open-atom-mori.md).
- The research script currently pins BLAS/OpenMP to one thread for its recorded run. Revisit parallel execution only with a measured plan that avoids oversubscription and checks numerical agreement; no computation was launched while writing this handoff.
- Primary framework sources: Zwanzig, *J. Chem. Phys.* **33**, 1338 (1960), [doi:10.1063/1.1731409](https://doi.org/10.1063/1.1731409); Mori, *Prog. Theor. Phys.* **33**, 423 (1965), [doi:10.1143/PTP.33.423](https://doi.org/10.1143/PTP.33.423). See the audit for the QTAIM-specific assumptions and additional prior art.

### Worktree note

At handoff time, the repository already had modifications in `AGENTS.md`, `FIELD_RESPONSE_HANDOFF.md`, `HANDOFF.md`, `reviews/research-ga-graphics-reconstruction.md`, `site.json`, and `site/articles/research-ga-graphics-reconstruction.html`, plus untracked `CAUSAL_QTAIM_BRIEF_AUDIT.md`, `IAS_CONTROL_HANDOFF.md`, and `IAS_OPTIMAL_CONTROL_HANDOFF.md`. Those changes were present before this file was written; preserve them and inspect their diffs before editing or cleaning the tree.

---

## Part 10: Architecture and earlier checkpoints

**`QTAIM` Architecture, Zero-ODE Solvers, & Dirac–Maxwell Subsystem Horizon Handoff**

*Merged on 2026-12-11 from the previous `HANDOFF.md`. `AGENTS.md` asks agents to read this part with `CONVENTIONS.md` before changing public structs, the `G_{4,4,0}` algebra or zero-flux horizon articles. Its own text marks the v1.4.0 and v1.5.0 sections as historical. The four Mori-Zwanzig bullets in its first section had not been committed before.*

### Current implementation update (2026-12-03)

- The open-atom Direction 1 study now has a separate RFwB research worktree and an exploratory fixed-reference H₂⁺ Mori kernel at `R = 2 bohr`. The scalar kernel reconstructs the direct finite-basis equilibrium q autocorrelation to `1.93e-5`; the surface-current/`i[H,q]` mismatch is `0.170` in the Kubo–Mori-weighted norm (`0.818` unweighted), so the boundary-current interpretation is not yet converged. A spectral cutoff recovers `99.888%` of q covariance with 48 states but still has a `35.4%` scalar-kernel RMS difference from all 63 states. A joint (q, μ_z) vector Mori projection reconstructs the q–dipole response with `1.55e-5` relative RMS error; the direct response agrees with full retained-space CF4 propagation at about `9.3e-7` relative RMS for weak pulses in this same basis. These are consistency checks, not basis convergence or external validation. See [CAUSAL_QTAIM_BRIEF_AUDIT.md](CAUSAL_QTAIM_BRIEF_AUDIT.md), [FIELD_RESPONSE_HANDOFF.md](#part-4-field-response), and the detailed research handoff in `/home/ecbrown/src/rfwb-open-atom-mori/docs/status/handoff-2026-12-03-open-atom-mori.md`. No moving-IAS or C17/WL/WL+C capability or dissociation predictor exists.
- A joint active-state cutoff check finds that the 48-state projection preserves nearly all (q, μ_z) covariance and closely reproduces the direct response, while its memory kernel remains substantially different; the 2-state joint covariance is singular. This reinforces that a useful resolved state must converge the kernel itself. The article’s manifest remains `awaiting_review`; it has not been rebuilt or republished.
- The draft research article reflects the exploratory calculation and cites existing molecular-junction memory-kernel work. It has not been independently reviewed since these updates.
- For the FFLUX/AOC question, Mori–Zwanzig is a candidate exact framework for dynamics after choosing atom-level observables; it does not establish FFLUX as its Markovian limit. FFLUX currently learns QTAIM atomic energies and multipoles from geometry. AOC remains the planned transferable-subsystems engine, and its atoms remain Bader QTAIM atoms. See the RFwB `spec/open-atoms.md` §7.1 and the causal audit.
- The H₂⁺/HD⁺ summit is a finite variational model. `E_QED_tot` includes only the fixed-nucleus electronic leading
  O(α³) Bethe-log radiative contact term. The published table is interpolated on 0–7 bohr and QED requests above
  7 bohr are rejected; finite-mass recoil terms and higher radiative orders are omitted. See
  [SCIENCE_HANDOFF.md](#part-3-science-and-code-conformity) for the derivation, sources, and remaining limits.
- Channel assembly reuses basis values at quadrature nodes and uses OpenMP across independent matrix rows. Each matrix
  element keeps a fixed quadrature accumulation order. Serial and threaded H₂⁺ results compare bit for bit. See
  [PERFORMANCE_HANDOFF.md](#part-2-code-audit-and-performance); a preliminary local default-build sample measured 2.33× at 22
  threads, while an optimized Release-build benchmark remains to be done.
- `cmake --build build -j 22` succeeded. All eight CTests passed, including modular and amalgamated C, native Wolfram,
  C/Wolfram FFI parity, evaluated notebook replay, and examples. The site builder produced 55 pages in 8 sections with
  zero problems.
- The v1.4.0 architecture and v1.5.0 checkpoint below are historical notes. Recheck Git and hosted-site state before
  resuming work. The configured website mirror is `site.local.json`; `tools/upload.py --go` also publishes staged data,
  so use its `sync_tree` helper for a site-only mirror when data publication is not requested.

### 1. Repository & Triple-Stack ABI Status (`v1.4.0`)

- **Canonical Repository:** `/home/ecbrown/src/QTAIM` (`https://github.com/ecbrown/QTAIM.git`)
- **Live Site (`55` pages across `8` sections):** `https://ericcbrown.com/QTAIM/`
- **ABI Version:** `1.4.0` (`QTAIM_VERSION_MAJOR = 1`, `QTAIM_VERSION_MINOR = 4`, `QTAIM_VERSION_PATCH = 0` in `include/qtaim/qtaim.h`, `CONVENTIONS.md`, `wolfram/QTAIM.wl`, and amalgamated `dist/QTAIM.{h,c}`).
- **Triple-Stack Parity (`8/8` CTests Passing):**
  1. **Stack 1 — Pure ISO C17 (`libqtaim` + `dist/QTAIM.{h,c}`):** Zero `_Complex`, zero VLAs (`-Werror=vla`), bit-deterministic 4-backend linear algebra (`Internal` Double-Double `2xIEEE754`, `OpenBLAS`, `BLIS`, `MKL`), 256-blade West-Coast `G_{4,4,0}` multivector engine (`src/qtaim_ga44.c`), and the Zero-ODE variational IAS surface solver (`src/qtaim_zero_ode.c`).
  2. **Stack 2 — Native Wolfram Language 15 (`wolfram/QTAIM.wl`):** Pure WL15 implementation of all critical-point, 3D punctured-Maxwell `IQA`, `G_{4,4,0}`, and the Zero-ODE IAS algorithm (`qtaimIASGaussMaxwellZeroODE`). The multistart critical-point search (`src/qtaim_cps.c`) has no native mirror; Stack 3 calls it through `qtaimCSearchCriticalPoints`, and the basins of the searched maxima through `qtaimCIntegrateDensityBasins`. The basin ray and angular rules (`src/qtaim_basin.c`), including the basin of a given maximum (`qtaimIntegrateAttractorBasin`), are mirrored natively.
  3. **Stack 3 — WL15 Calling C17 FFI (`LibraryLink` / `ForeignFunctionLoad`) & Pre-Evaluated Out-of-Source Notebook:** `build/notebooks/QTAIM_TripleStack.nb` (never committed to git; built and replayed by CTest `stack3_evaluated_notebook_replay`).

---

### 2. Newly Promoted Zero-ODE Subsystem APIs (`v1.4.0`)

Alongside steepest-ascent ODE ray bisection (`qtaim_integrate_basins`), `v1.4.0` promoted one **zero-ODE** surface solver for the linear first-order Liouville PDE `<grad rho, grad Theta_A>_0 = 0`:

1. **2D Bounded-Ball Chebyshev–Fourier IAS Collocation + Gauss–Maxwell Surface Flux (`qtaim_ias_gauss_maxwell_zero_ode` / `qtaimIASGaussMaxwellZeroODE`):**
   - Solves `((grad rho . n_out) / (|grad rho| |n_out|)) * rho^0.15 = 0` on `S_{A|B} cap B_{R_ball}(R_A)` via damped analytical-Hessian Gauss–Newton collocation (`K_tau = 12` Chebyshev x `M_phi = 12` Fourier modes).
   - Short-circuits in `0` iterations on symmetric `Pin(4,4)` mirror pairs (`H2+` `Q(H) = +0.50000000000000 e^-`).
   - Closes `partial(Omega_A cap B_{R_ball})` with the exact spherical cap on `S_{R_ball}(R_A)` so all `1/r^(l+2)` multipole tails cancel analytically, yielding `Q(Omega_A) = (1/(4 pi)) oint E_tot . n_out dS` via analytical Boys–Hermite electric-field evaluation (`H2O` `Q(O) = -1.166288 e^-`, error `1.85e-4 e^-`, `0` ODEs, `0` 3D grid points).
2. **`qtaim_integrate_basins_zero_ode` / `qtaimIntegrateBasinsZeroODE` is no longer zero-ODE:**
   - The one-neighbour decreasing-density DAG released in `v1.4.0` did not converge per atom (H2O RHF/6-31G* `N(O)` = 9.17366 at `(22,40,56)`, 9.09832 at `(48,96,100)`; ray integrator 9.16592), although totals closed.
   - Both names now return the ray integrator's `N`, `G`, `K`, `L` and take only `V_IQA` from a Becke grid assigned point by point with steepest ascent. Per-atom `V_IQA` depends on the vacuum convention; the ray integrator's `V_IQA` leaves vacuum regions of polyatomics uncovered (open defect). Anything quoting the old DAG numbers, including the `qa-h2o-lcao-zero-ode` page, needs recomputation.

---

### 3. Multicomponent density, RDM, and horizon status

- **Nonrelativistic MC-QTAIM:** `Gamma_MC(r) = sum_s (m_e/m_s) rho_s^(1)(r)` combines species one-body number-density marginals in a common body-frame coordinate. It is nonnegative, not necessarily strictly positive. The current QTAIM topology/basin API still accepts electron `qtaim_wfn` objects; it does not implement general multicomponent Gamma basins.
- **Relativistic electron sector:** `Gamma_e = J_e^0 = psi_e^dagger psi_e >= 0` is the electron-sector density returned by `qtaim_dirac_polar_mth`. It is not the all-particle `Gamma_MC` and may vanish at nodes. The horizon selector stores metadata; the optional Compton/Erf kernels are not consumed by core basin/IQA routines.
- **RDM hierarchy:** use species- and order-labeled `gamma_s^(1)`, `Gamma_st^(2)`, `Gamma_epp^(3)` for full non-BO H2+, and `Gamma_eHD^(3)` for full non-BO HD+. Their diagonal is the joint coordinate probability; lower RDMs are contractions. For ordered particle-counting normalization, `Tr Gamma_epp^(3) = 2`, while the corresponding unit-normalized joint probability integrates to 1; `Tr Gamma_eHD^(3) = 1`. State which convention is used. `Gamma_MC` depends on the one-body marginals; pair and three-body RDMs retain correlations.
- **Two distinct topologies:** the first is ordinary 3D critical-point and zero-flux basin topology of `Gamma_MC`. The full three-body density has joint-coordinate topology; after center-of-mass and rotational reduction its scalar internal-coordinate representation uses the three interparticle distances, their triangle domain, and the correct internal-coordinate measure. H2+ also has proton-exchange symmetry; HD+ has no H-D exchange symmetry. Any numerical factorization of a 3-RDM must name its convention and is not itself a unique physical topology. A fixed-R mass-only model has no quantum nuclear coordinates, so its plot must not be labeled as a proton 3-RDM result.
- **H$_2^+$ and HD$^+$:** proton exchange statistics in H$_2^+$ couples spatial exchange symmetry to nuclear spin and rotational state. H and D in HD$^+$ are distinguishable. For a spin-free Coulomb Hamiltonian, an equal-mass labeled control has the same symmetric ground-state spatial density as the physical exchange-even state; compare exchange-odd sectors only as separately labeled states, not as an added density term.
- **Future `Gamma_{i,j}` / `Gamma_i^mu` notation:** the Schwinger–Noether flux-traction matrix and Compton horizon are research proposals, not implemented ABI or zero-flux contracts. Orbital/spinor RDM matrix elements remain `rho_pq` and are not spatial species marginals.

---

### 4. Six Newly Published Live Articles (`55/55` Site Build)

1. **Q&A Companion (`qa-h2o-lcao-zero-ode`):**
   - `https://ericcbrown.com/QTAIM/qa-h2o-lcao-zero-ode/` — *How do I locate the oxygen atom in H2O from a Gaussian LCAO-MO wavefunction in `{dyadic, G}`—and can I get its properties without tracing ODE paths?*
2. **Five-Paper Dirac–Maxwell Subsystem Horizon Suite (`group: "lchem_horizons"`):**
   - **Summary & Synthesis Hub (`research-lchem-subsystem-horizons`):** `https://ericcbrown.com/QTAIM/research-lchem-subsystem-horizons/`
   - **Deep-Dive I (`research-horizon-ehrenfest-stress`):** `https://ericcbrown.com/QTAIM/research-horizon-ehrenfest-stress/`
   - **Deep-Dive II (`research-horizon-elf-orbital-fock`):** `https://ericcbrown.com/QTAIM/research-horizon-elf-orbital-fock/`
   - **Deep-Dive III (`research-horizon-noether-spacetime`):** `https://ericcbrown.com/QTAIM/research-horizon-noether-spacetime/`
   - **Deep-Dive IV (`research-horizon-dirac-compton-surface`):** `https://ericcbrown.com/QTAIM/research-horizon-dirac-compton-surface/`

---

### 5. Five Synchronized Quantum Chemistry Host Forks (`libqtaim` `v1.4.0`, Branch `ecbrown`)

All five quantum chemistry host codes are synced to amalgamated `dist/QTAIM.{h,c}` `v1.4.0`, incrementally rebuilt locally, GPG-signed (`verified == true`), and pushed on branch `ecbrown`:

| Host Code | Local Path | Remote Fork(s) (`ecbrown` branch) | Verified Commit SHA | Built Target(s) |
| :--- | :--- | :--- | :---: | :--- |
| **PySCF** | `/home/ecbrown/src/pyscf` | `https://github.com/ecbrown/pyscf/tree/ecbrown` | `df054950be` | `pyscf/lib/libqtaim.so` |
| **CP2K** | `/home/ecbrown/src/cp2k` | `https://github.com/ecbrown/cp2k/tree/ecbrown` | `9ddb5fd762` | `bin/cp2k.psmp` |
| **OpenMolcas** | `/home/ecbrown/src/OpenMolcas` | `https://github.com/ecbrown/OpenMolcas/tree/ecbrown` (`100%` 7-bit ASCII + LGPL v2.1 header) | `9fa6c7cbf7` | `rasscf.exe`, `rassi.exe` |
| **Dalton** | `/home/ecbrown/src/dalton` | `https://github.com/ecbrown/dalton/tree/ecbrown` | `7609081232` | `dalton.x` |
| **DIRAC** | `/home/ecbrown/src/dirac` | `https://github.com/ecbrown/dirac/tree/ecbrown` & `https://gitlab.com/ecbrown/dirac/-/tree/ecbrown` (`28,881` commits; `:stieltjes` `.gitmodules` fixed & 9 deleted `>100 MiB` `.out` blobs stripped) | `6b68ebe284` | `dirac.x` |

---

### 6. Exact Verification & Reproduction Commands

```bash
# 1. Build out-of-source C17 + WL15 + evaluated .nb targets and run all 8 Triple-Stack CTests
cmake --build /home/ecbrown/src/QTAIM/build -j 22
OMP_NUM_THREADS=22 OMP_DYNAMIC=FALSE ctest --test-dir /home/ecbrown/src/QTAIM/build -j 1 --output-on-failure

# 2. Run standalone WL15 L_chem {dyadic, G} horizon interrogation verifier (respecting 4-seat cap)
/home/ecbrown/src/QTAIM/wolfram/run_seat_guarded_wolfram.sh \
  /usr/local/bin/wolfram \
  /home/ecbrown/src/QTAIM/wolfram/InterrogateHorizonsLChem.wls \
  /home/ecbrown/src/QTAIM

# 3. Rebuild all static site pages
python3 /home/ecbrown/src/QTAIM/tools/build_site.py --rfwb /home/ecbrown/src/rfwb
```

For a site-only local mirror, load `site_host.local_dir` from ignored `site.local.json` and call
`tools.upload.sync_tree("docs", site_host.local_dir)`. `tools/upload.py --go` also publishes staged data to the data
host; only run it when that separate upload is explicitly requested. Pushing `master` publishes the committed `docs/`
tree through GitHub Pages; both actions require the maintainer's explicit authorization.

---

### 7. Historical v1.5.0 checkpoint (2026-12-02)

An earlier session stopped with the v1.5.0 implementation, site review, push, and deployment still in progress. Its
“uncommitted” and “not done” statements are obsolete after the 2026-12-03 update above. The old private session handoff
is intentionally not required to resume this repository; use `SCIENCE_HANDOFF.md` and `PERFORMANCE_HANDOFF.md`.

---

## Part 11: Unified AIM in the chemical geometric algebra

*Written 2026-12-11 for item 5 of [STATE.md](STATE.md). The aim and the definitions are the maintainer's; the
interpretation and the formal proposals are the agent's and unreviewed. Nothing here enters `CONVENTIONS.md`, the ABI
or the site before it is derived and reviewed. The work starts after the numerical items, 1 to 4.*

### The aim

QTAIM is to take over all AIM in electronic structure theory, in one computational and theoretical framework, and to
give orthodox QTAIM as the maintainer defines it. Every object is expressed naturally in its Clifford algebra, not in
disconnected dyadics; some quantities exist only in that language (`CONVENTIONS.md` §6.4).

### 𝒢_chem = 𝒢_0 ⊞ 𝒢_AIM

- **𝒢_chem** = 𝒢_{4+M_F,4+M_F,0|M_B,M_B} is the algebra of ℒ_chem. Born–Oppenheimer, relativistic, quantum-field,
  fermion and boson calculations all fit in it.
- **𝒢_0** is the calculation: what a quantum chemistry program produces, its states, fields and densities. The
  program knows nothing of AIM, and 𝒢_0 exists whether AIM is done or not. A many-body state (CI, Fock) is 𝒢_0.
- **𝒢_AIM** is AIM done on that calculation: the selector, the interatomic surfaces and basins, the subsystem
  observables and balance laws. It defines open systems, subsystems and atoms in molecules. The AIM analysis of a
  state is 𝒢_0 ⊞ 𝒢_AIM.
- **Hypothesis (maintainer):** one 𝒢_AIM, perhaps defined as a cohomology, applies to every 𝒢_0 in ℒ_chem regardless
  of its character; perhaps its elements are operators rather than vectors.
- **Idea (maintainer):** products such as A ∧ B ∧ C or A ∨ B ∨ C may lead straight to ρ or J0, replacing a sum of
  coefficients times basis functions. A Slater determinant already is φ₁ ∧ φ₂ ∧ φ₃, and its ρ (or J0, for spinors)
  depends only on that blade: Σ P_μν χ_μ χ_ν is the blade's projector written out in a basis.

Open: the connective ⊞, and whether 𝒢_AIM is literally a cohomology.

### Physical sense

AIM takes three things from a calculation: a field that cuts space (ρ; J0 for Dirac electrons; Γ_MC for several kinds
of particle), property densities, and local balance laws (continuity, and force as the divergence of stress). The
balance laws come from the symmetries of ℒ_chem, not from the method: they hold exactly for exact states and are
diagnostics for approximate ones (the virial ratio, L(Ω)). That is why one integrator already reads WFX files from
any
program. Schwinger's principle for an open system is likewise a statement about the Lagrangian, but its Dirac–Maxwell
form has still to be derived (below).

### Mathematical sense

The calculation supplies the forms: fields and densities. 𝒢_AIM supplies the regions, the boundaries, the selector
and
the pairing ∫_Ω. So 𝒢_AIM is a construction applied to 𝒢_0, not an independent factor: one function, any calculation.
Its engine is the fundamental theorem of geometric calculus, the "one geometric calculus identity and a chosen
closure" of the `research-lagrangian-ga44` figure: ∫_Ω d³x ∇M = ∮_∂Ω d²x nM.

**Why a cohomology fits.** The library already reports the example. K − G = −(ħ²/4m)∇²ρ is a pure divergence, and its
integral over Ω is the boundary flux L(Ω) = −(ħ²/4m)∮ ∇ρ·n dS. On ℝ³ every density is a divergence, so an atomic
value
means something only relative to ∂Ω. The zero-flux surface removes that ∇ρ-type boundary term through one grade, the
scalar part ⟨n∇ρ⟩₀ = n·∇ρ = 0. Demanding all of nM = 0 would force M = 0, since n is invertible (a finding of
`research-ga-multivector-stress`). The selector is an input: other grades give that page's other surfaces, S, A, M
and C.

*Proposal (agent):* atomic properties are classes in the relative cohomology H³(Ω, ∂Ω), paired with the basins. The
exact sequence of the pair (space, surfaces) then plays the role of the open-system balance law: what crosses S is
what changes inside. The critical-point rule n − b + r − c = 1 (0 in a crystal cell) is already a homology statement.

### Operators rather than vectors

Everything AIM does to a calculation acts on it.

- **Basins are projectors.** Multiplication by a basin's indicator θ_A gives θ_A θ_B = δ_AB θ_A and Σ_A θ_A = 1, a
  resolution of the identity on the calculation's fields, and N(Ω_A) = Tr(γ θ_A). In the many-body sector N̂_A =
  ∫_Ω_A ψ†ψ = Σ_pq S_pq(Ω_A) a_p† a_q is built from the Fock generators. Fuzzy partitions such as Hirshfeld's sum to
  1 but are not idempotent; QTAIM's basins are.
- **The selector is a grade projection** of nM.
- **The boundary operator ∂ and the derivative ∇** are linked by the fundamental theorem. Cohomology is the kernel of
  a square-zero operator modulo its image, so the operator reading and the cohomology reading are two sides of one
  structure.

In a Clifford algebra a state is an element of a minimal left ideal, a spinor, and an operator acts on it by
multiplication; both live in one algebra and differ by role. That matches the maintainer's split: the many-body state
is 𝒢_0, and the Fock generators and the N̂_A built from them, acting on it, are its AIM analysis.

*Prior art:* algebraic quantum field theory (Haag and Kastler; Haag, *Local Quantum Physics*, 1992) attaches an
algebra of operators to each region and treats states as separate functionals, so one net of algebras serves every
state. QTAIM differs in one way: its regions are chosen by the state itself, through the zero flux of its own field,
so 𝒢_AIM would be a net that depends on the state.

### ⊞ or ⊠

`CONVENTIONS.md` §6 writes 𝒢_chem ≅ 𝒢_{4,4,0} ⊗̂ 𝒢_{M_F,M_F,0} ⊗̂ W. The Clifford algebra of a direct sum of
generating spaces is the graded tensor product of their algebras, so ⊞ on generators means ⊠ on algebras. In the
maintainer's layered sense 𝒢_AIM depends on 𝒢_0, and neither symbol is literally right; the notation belongs to this
item. ⊠ next to 𝒢_AIM appears nowhere in this repository's text, current or past.

### Where the role split and the generator split differ

`CONVENTIONS.md` §6.1 splits by generators; the maintainer splits by role. g₀–g₃ carry the calculation's ψ and F
(𝒢_0). The Witt pair g₄, g₅ carries subsystem objects, the virial dilation D_vir and the basin dipoles D_A (𝒢_AIM).
The 𝒢_{3,3} block mixes the two: it carries the calculation's Hessian and stress as well as atomic quadrupoles. The
passed page `research-ga-multivector-stress` defines 𝒢_0 as the spacetime algebra 𝒢_{1,3,0} and files the Fock
algebra 𝒢_{2,2,0} under 𝒢_AIM; under the maintainer's split the many-body state is 𝒢_0, and only its AIM analysis
brings in 𝒢_AIM.

### What geometric algebra adds

- **Distinct square roots of −1.** In F = E + icB the i is the pseudoscalar I; in the Dirac equation it is the
  bivector Iσ₃ = γ₂γ₁ (Hestenes). Complex arithmetic merges them; Clifford algebra keeps them apart. - **The boundary
  condition becomes a choice of grade** (the J0 surface, the modulus surface, the scalar-density surface and the
  Gordon surface; codes A, M, S, C on the research pages); dyadic AIM can only pose n·∇ρ. - **Spin–orbit torque at
  the surface.** The antisymmetric surface stress survives as a spin flux, an open-atom spin–orbit torque that a
  symmetric Belinfante dyadic sets to zero. - **Positivity.** |ψψ̃| stays ≥ 0 inside Klein horizons, where its
  grade-0 part goes negative. - **The limit.** For what a dyadic represents correctly, 𝒢 adds nothing; the B_M
  bijection is lossless. It adds what dyadics cannot hold and makes hidden choices explicit. The same page's split
  verdict records what 𝒢_chem cannot rescue: an indefinite action, or a surface that the free-boundary conditions
  exclude (stated in "Is the action stationary under variations of the J0 surface?").

### Maintainer feedback (2026-12-11)

- On the distinct square roots of −1: yes, as in Hestenes.
- On the boundary condition as a choice of grade: flex on this. We derive J0; go back to ℒ_chem and nail the boundary
  condition down rather than choose a grade.
- On the spin–orbit torque at the surface: precisely what is meant; it must be in the mix for this to work.
- On positivity: explain it, keeping ψ̄ψ and ψ†ψ straight.
- On the limit of what geometric algebra adds: correct.
- First, second and higher variations of L are problematic: perhaps not unique, perhaps chosen; perhaps they must be
  made explicit by geometric algebra.
- After the numerical items, get the theory straight. The agent is to choose what 𝒢_AIM is and make it formal.

### The agent's answers

**The boundary condition is not yet derived for Dirac–Maxwell.** Even Bader's case rests on a representative of ℒ.
For a stationary state the gradient (G-type) form of the Schrödinger Lagrangian, Eρ − (ħ²/2m)|∇ψ|² − Vρ, equals
−(ħ²/4m)∇²ρ on shell: a pure divergence, so L(Ω) is the surface term −(ħ²/4m)∮ ∇ρ·n dS. The principle yields the
net-flux condition L(Ω) = 0, which is what makes K(Ω) = G(Ω); the pointwise n·∇ρ = 0 is a strengthening, chosen
(lean/POSTULATES.md, E1). The Laplacian (K-type) form, which differs from it by a divergence, vanishes on shell and
selects nothing. The first-order Dirac Lagrangian ψ̄(iħcγ^μ∂_μ − mc²)ψ also vanishes on shell, in its one-sided and
its symmetrized forms alike, so L(Ω) = 0 holds for every region and the first variation selects no surface. A surface
condition then has to come from other variations or from stated principles: the passed page research-dirac-surfaces
finds that β-weighted amplitude changes, and elimination of the small component, select P·n = 0. (A squared Dirac
Lagrangian is not a representative of the same class: it is a different Lagrangian with extra solutions.) That is the
non-uniqueness the maintainer names, and it is where the grade choices S, A, M and C come from. Geometric algebra
makes it explicit: adding ∇·B to ℒ adds the boundary term n·B on ∂Ω, and each grade of nM is a separate condition, so
fixing the representative is fixing which grade must vanish. The task is to derive the representative from principles
stated in advance (gauge invariance, Lorentz covariance in the nuclear rest frame, a Hermitian generator, and a
nonrelativistic limit that returns n·∇ρ = 0), not to choose it.

**The spin–orbit torque is the same question in another place.** The Belinfante tensor is the canonical tensor plus a
divergence, the spin superpotential: global charges agree, regional fluxes differ. The asymmetric canonical tensor
with its spin flux is the representative that keeps orbital-to-spin conversion visible at a surface; a symmetrized
one hides it. So the boundary condition and the torque ask one thing: which representative of ℒ modulo divergences
governs open systems.

**Positivity, ψ̄ψ against ψ†ψ.** In Hestenes's form ψ is an even multivector, ψ = ρ^(1/2) e^(Iβ/2) R:

- ψψ̃ = ρ e^(Iβ) = ρ cos β + I ρ sin β. Its grade 0 is ψ̄ψ = ρ cos β, the Lorentz scalar, which is |ψ_L|² − |ψ_S|²
  and turns negative where the small component dominates (|β| > π/2). Its grade 4 is the pseudoscalar ρ sin β.
- J = ψγ₀ψ̃ = ρ Rγ₀R̃ is future-pointing, timelike or null. Its time component in the nuclear frame is J0 = γ₀·J =
  ψ†ψ = |ψ_L|² + |ψ_S|² ≥ 0, the density the library uses.
- |ψψ̃| = ρ = |J| is the invariant modulus, ≥ 0, and J0 = ρ cosh η ≥ ρ ≥ |ψ̄ψ|, with η the rapidity of the current in
  the nuclear frame. Where J is null, ρ = 0 while J0 > 0: the null rings of a single 2p1/2 electron, which a closed
  Kramers pair lifts.

So the positive candidates are J0 (frame-dependent) and ρ (invariant, vanishing on null rings); ψ̄ψ is not a density.
For several electrons the sums of these positive quantities stay positive.

**Variations.** The first variation gives the equations of motion and the boundary flux; the second gives the
stability of the surface, an operator on its normal displacements that involves normal derivatives of the selecting
field and the curvature of the surface; higher variations continue the expansion. Geometric algebra keeps them
explicit, because the boundary term at each order is a multivector n·(…) or n∧(…) of definite grade: which condition
holds becomes which grade vanishes at which order, stated rather than chosen silently.

### A proposed formal definition of 𝒢_AIM (agent, 2026-12-11)

Asked to choose, the agent proposes this definition to work from; it is not established.

- **From 𝒢_0:** the fields of the calculation on space M as 𝒢-valued forms Ω^•(M; 𝒢) (multivector fields contracted
  with oriented volume elements), and a selector V: a scalar field φ_V built from them (by default J0 = ψ†ψ in the
  nuclear frame), with its boundary condition derived from ℒ_chem as above.
- **The cover:** the basins {Ω_A} of the gradient flow of φ_V cover M, and the nerve N_V of that cover records which
  basins meet: pairs on interatomic surfaces, triples on lines, quadruples at points. It is the Morse–Smale complex
  of φ_V, and it depends on the state.
- **Definition:** 𝒢_AIM(V) is the Čech complex C^•(N_V) of the cover with its coboundary δ, acting on the
  calculation's forms through the double complex K^(p,q) = C^p(N_V) ⊠ Ω^q(M; 𝒢), with total differential D = δ +
  (−1)^p ∇. The AIM analysis of a state is the total complex Tot^n = ⊞_(p+q=n) K^(p,q), so 𝒢_0 ⊞ 𝒢_AIM reads
  literally: ⊠ builds the double complex and ⊞ the total complex.
- **What it gives:** p = 0 holds per-atom data (populations, energies); p = 1 per-surface data (fluxes, tractions,
  the spin flux); p = 2 the lines and p = 3 the points. D² = 0 carries the open-system balance (what crosses a
  surface is what changes inside, antisymmetric between neighbors). Atomic properties are D-cohomology classes paired
  with the basins, and additivity over atoms is the augmentation map. The basin projectors θ_A are the p = 0
  idempotents, so the operator reading holds. Any 𝒢_0 can be put in, so one 𝒢_AIM serves every calculation, and the
  state enters only through its cover.
- **To test:** that the boundary condition derived from ℒ_chem makes the p = 0 integrals independent of the
  representative of ℒ modulo divergences (the cohomology statement); that the moving-surface balance, with the flux
  j·n − J0 v_n, is time-dependent D-closedness; and that the nonrelativistic limit returns Bader's L(Ω) = 0.

References: Bott and Tu, *Differential Forms in Algebraic Topology* (1982), Chapter II, for the Čech–de Rham complex;
Hestenes and Sobczyk, *Clifford Algebra to Geometric Calculus* (1984), for the fundamental theorem.

### The boundary in four settings (agent's derivation, 2026-12-11, unreviewed)

Asked for {Bader boundary, ℒ_chem boundary} × {dyadic, 𝒢_chem} and whether the basins are ever unique, the agent
derived each case independently. Two questions per case: does the action force the selector (field and condition),
and given the selector, is the partition unique?

**Bader boundary, dyadic.** For a stationary state, ℒ_G = Eρ − (ħ²/2m)∇ψ*·∇ψ − Vρ and ℒ_K = Eρ + (ħ²/4m)(ψ*∇²ψ +
ψ∇²ψ*) − Vρ differ by the divergence −(ħ²/4m)∇²ρ. On shell ℒ_K = 0 and ℒ_G = −(ħ²/4m)∇²ρ, so L_K(Ω) = 0 for every
region and L_G(Ω) = −(ħ²/4m)∮ ∇ρ·n dS. The selector is not forced: the stated action identity requires only that the
variation of the net flux vanish (zero net flux, which is the condition for K(Ω) = G(Ω), is an additional
restriction; E1), and zero net flux is met by many regions (bulge a surface outward in one place and inward in
another until the fluxes cancel); the pointwise n·∇ρ = 0 still admits a cone of gradient lines from a nucleus. Three
choices make the atom: the ℒ_G representative, the pointwise strengthening, and one attractor inside with none on the
surface. Given them, and with coverage and a complete flow, the partition is unique up to measure zero: a surface
with n·∇ρ = 0 is a union of gradient lines, which no trajectory crosses; every point of Ω ascends to a maximum in its
closure, which can only be M, up to the measure-zero stable manifolds of saddles; and a point of M's basin outside Ω
would have to cross ∂Ω to reach M.

**Bader boundary, 𝒢_chem.** ∫_Ω d³x ∇(∇ρ) = ∮ d²x n∇ρ and ∇∇ρ = ∇²ρ + ∇∧∇ρ = ∇²ρ, so ∮ n∧∇ρ = 0 identically on every
closed surface: grade 2 carries no condition, and n∇ρ = 0 in every grade would give ∇ρ = n(n∇ρ) = 0, true only at
critical points. The selector is not forced (the same three choices, visible as grade 0); the partition is the same
and unique given them, with balls excised at the nuclear cusps.

**ℒ_chem boundary, dyadic.** The one-sided and symmetrized Dirac Lagrangians differ by (iħc/2)∂_μ(ψ̄γ^μψ), zero by
continuity for any solution, and ℒ_D = 0 pointwise on shell, so L_D(Ω) = 0 for every region. On shell ℒ_EM =
−F_μνF^μν/16π = (E² − B²)/8π, gauge invariant and a bulk density; Maxwell's equations rewrite it as
−(1/8π)∂_μ(F^{μν}A_ν) + J·A/2c, gauge-dependent terms. With the field taken as given, the matter action omits the
Maxwell term and L(Ω) vanishes for every region; with the field dynamical, L(Ω) gains the volume integral of (E² −
B²)/8π, which no region of positive volume makes zero where that integrand is positive and integrable. The Bader
route yields no boundary condition: a scalar field (J0, ψ̄ψ, |J|) has to be chosen, and dyadic calculus has no
criterion for the choice. Given a gradient selector, the partition is unique if the field is Morse, to be checked:
ψ̄ψ changes sign and makes a nucleus a minimum in some states, and |J| vanishes on null rings.

**ℒ_chem boundary, 𝒢_chem.** With ℒ = ⟨ħc∇ψIγ₃ψ̃ − qAψγ₀ψ̃ − mc²ψψ̃⟩, a real amplitude change ψ → e^ε ψ gives ℒ →
e^(2ε)[ℒ + ħc⟨(∇ε) I ψγ₃ψ̃⟩]. ψγ₃ψ̃ = ρs is a vector, so I ρs is a trivector and its product with the vector ∇ε has
no scalar part: ℒ → e^(2ε)ℒ, zero on shell at every order, and real-amplitude changes select no surface. Other
variations do: the passed page research-dirac-surfaces finds P·n = 0 from β-weighted changes and from eliminating the
small component (not re-derived here). In the field sector F² = E² − B² + 2I E·B: grade 0 is the bulk Lagrangian, and
grade 4, the Pontryagin density, is a total divergence, a gauge-dependent surface term that dyadic AIM does not see.
The selector is not forced; stated criteria single one out (the criteria C1–C7 give the J0 surface on the passed page
research-oneelec-surfaces). The partition is unique for a Morse gradient selector (A, S or M); C is not a gradient
flow, and research-dirac-transport shows where its surfaces stop being integrable.

**Conclusion.** The regional-value and flux criteria tested here do not by themselves determine the basins: their
values or conditions depend on the admitted representatives, and the first-order Dirac matter Lagrangian vanishes on
its solutions. No general impossibility theorem for boundary selection from the full Dirac–Maxwell action is
established. The basins are unique only conditionally, for Bader given three stated choices and for ℒ_chem given a
chosen selector, coverage and a complete flow, up to measure zero. Geometric algebra creates no uniqueness, but it
states each choice as a grade and brings out the grade-4 Maxwell term. This agrees with E1 and E2 of
lean/POSTULATES.md, reached independently.

The books cited in this part are cited from memory; verify them before any site use.

### Can the determination be unique? (agent, 2026-12-11, unreviewed)

The maintainer asked whether THE unique determination can be found. The agent's answer: not from the action, but from
one physical principle stated as a postulate.

Three routes fail. The action alone fixes no boundary term, since the freedom is the divergences. Bader's reason does
not carry over: his surface exists because the Schrödinger kinetic energy has two natural densities, K and G,
differing by a divergence, whereas for a stationary Dirac state the one-sided and symmetrized kinetic densities
differ by −(iħ/2)∇·j = 0, so every region already has a well-defined kinetic energy and no surface is needed (Bader's
surface returns only after the small component is eliminated, which reintroduces second derivatives). And asking
every regional property to be independent of its representative overdetermines: populations with an ambiguous current
pair need P·n = 0, kinetic-type terms need ∇J0·n = 0, and generically no surface meets both.

One route succeeds: fix the selector by physics. J0 = ψ†ψ is the electron number density, whose charge −J0 is the
electron source in Maxwell's equations (lean/POSTULATES.md E6); it is positive and conserved, and its gradient needs
the spatial metric of a named nuclear-rest-frame slice. This identifies the field; it does not derive the
gradient-basin rule or select the frame. Candidate postulate (now E9): atoms are the gradient-flow basins of that
number density in the nuclear rest frame. Given the state, with coverage and a complete flow, that partition is
unique up to measure zero; under the stated component-convergence assumptions the gradients converge and the
zero-flux relations pass to the limit c → ∞, but convergence of the basin partitions is not proved. Of the candidate
surfaces only the J0 surface uses the electron number density that enters the Maxwell source: ψ̄ψ (the scalar-density
surface) and |J| (the modulus surface) source nothing, and P·n (the Gordon surface) is not the gradient of a density.
To prove before adopting it: uniqueness of the frame (fixed nuclei; moving nuclei need the relational frame), Morse
genericity of J0 and its behavior at nuclear cusps, and whether Schwinger's action with a moving lateral surface
reproduces this partition or merely tolerates it. Adopting it would turn the J0 default (E2, approved 2026-12-04 as a
default, not a law) into a postulate with a stated reason: the maintainer's decision.

### The AIM story retold (maintainer and agent, 2026-12-11)

After E9 and the Lean results in lean/QtaimProofs/SelectorDetermination.lean, the maintainer asked whether the AIM
story is really about selectors, with the action not really, and AIM after the selector. The agent's outline, in the
order of the layered design approved on 2026-12-04:

1. The calculation (𝒢_0): any program's state and fields, with nothing yet about atoms.
2. The action gives balance, not boundaries: field equations and, by Noether, balance laws for charge, momentum
   (through the stress) and energy that hold for every region. They say what crosses a surface, not where it is
   (proved for the criteria tested: on a fixed region an added constant density sets L(Ω) at will, and the
   first-order Dirac matter Lagrangian passes every region).
3. The selector is where atoms come from: the electron number density n = ψ†ψ, whose charge sources Maxwell's
   equations, in the nuclear rest frame (E9); its gradient flow cuts space into basins, unique up to measure zero
   under the stated hypotheses (proved). Bader's zero-flux atoms are this partition for ρ: the idea was right, the
   action was not what fixed it.
4. AIM is what is computed on the atoms: populations, energies, multipoles, L(Ω), the molecular graph (the critical
   points and gradient paths of the selector field), and the layer-0 balance laws on the selected regions (fluxes and
   tractions through interatomic surfaces, moving surfaces); 𝒢_AIM acting on 𝒢_0.

This reframes the first task below: the Schwinger–Dirac–Maxwell connection supplies the balance laws and generators
on a moving surface; it no longer has to pick the surface. Retelling order: this record; AGENTS.md "What QTAIM is"
(wording proposed to the maintainer); the site story and the manual after the independent review and the maintainer's
approval of the headline statements.

### First task: the Schwinger–Dirac–Maxwell connection

After the numerical items, start with the question the roadmap opens with
([DIRAC_MAXWELL_ROADMAP.md](DIRAC_MAXWELL_ROADMAP.md#the-central-aim-question)): what Schwinger's action principle
gives for the Dirac–Maxwell Lagrangian on a region whose lateral surface moves. Work it in geometric algebra, and
show
there how the surface it selects can differ from Bader's J0 zero-flux surface and from the other grade choices (S, A,
M and C), and when they coincide. Derive it rather than assume it; prove the identities in Lean and check them in
Wolfram Language and C before any claim reaches the site.


### Is the action stationary under variations of the J0 surface? (2026-12-11)

The maintainer asked whether the action is stationary when the surface defined by J0 is varied, and whether a "no"
would contradict the use of the action principle. With the fields held at their solution, moving the boundary outward
by a normal displacement dn changes the regional Lagrangian, the integral of the density over the region at one time,
by the surface integral of the Lagrangian density times dn. It changes the regional action by the time integral of
that. This is the shape derivative.

For the Dirac matter action with minimal coupling the density vanishes pointwise on solutions, in the first-order and
the symmetrized forms (Bridge.lagrangian_zero_of_diracAt). The shape derivative is zero for every surface: the action
is stationary under variations of the J0 surface, and of any other, so it selects nothing.

For the full Dirac-Maxwell action the matter part still vanishes, and the field term (E^2 - B^2)/8 pi remains on the
surface. Suppose E^2 > B^2 on the surface itself, except on a set of zero area. Then every continuous normal
displacement of one sign that is not identically zero changes the action at first order, so the surface is not
stationary. A displacement that changes sign can have zero first variation. The statement is therefore that some
displacement changes the action, not that every one does. A hypothesis on the volume does not suffice: a surface has
zero volume. For example, E = (|x|^2 - R^2) x with B = 0 has E^2 > 0 almost everywhere, yet the field vanishes on the
sphere |x| = R. Whether E^2 > B^2 holds on a given molecule's J0 surface, except on a set of zero area, is a property
of that molecule's fields, and it is not shown here. A criterion with no solutions selects
nothing; this is not a contradiction specific to J0.

Adding a divergence to the Lagrangian density changes the field equations not at all but changes the density on the
surface, hence the shape derivative (proved for constants on a fixed region: exists_const_regional_value). Surface
stationarity is therefore not a property of the physics until a representative is chosen; Bader's derivation of zero
flux rests on his choice.

If the surface is itself an unknown, varied with the fields (a free-boundary problem), the natural conditions depend
on the class of variations.
- **Free field values on the surface.** The conditions are n_mu p^mu = 0 for each field, with p^mu the momentum
  conjugate to the field, and L = 0 on the surface. L = 0 is one equation for the one unknown function that places
  the surface.
  - For the Dirac field, n_mu p^mu = 0 reads psi-bar gamma.n = 0. That forces psi = 0 on the surface, so no surface
    through a region where J0 > 0 qualifies (concordance/lchem-to-selector.md, section 5.3; unreviewed).
- **Variations that carry the fields along with the surface.** The first variation is minus the surface integral of
  n_mu T^mu_nu V^nu, and the condition is n_mu T^mu_nu = 0. Where also n.p = 0, this reduces to L = 0, since
  n_mu T^mu_nu = (n.p) d_nu phi - n_nu L.
  - For the Maxwell field alone, the stress is invertible wherever the field is not null, so T.n = 0 has no solution
    there (ibid.).

Counting equations does not prove that no surface exists. The earlier wording, "three or four equations,
overdetermined", was only a count and is withdrawn (Codex review of the selector and action pages, 2026-12-11).

Conclusion: the action principle fixes the fields and gives balance laws for every region, the J0 basins included;
asked to choose the region, the matter action accepts all surfaces, and the full action accepts none on which
E^2 > B^2. The selector postulate fills that gap, and the surface law makes it precise. To prove in Lean, as part of
the surface law:
- (a) Where E^2 - B^2 > 0 on a surface, except on a set of zero area, every continuous normal displacement of one
  sign that is not identically zero has a nonzero first variation of the full regional action, so the surface is not
  stationary. This is the shape derivative; do it first for star-shaped regions.
- (b) The natural conditions of the free-boundary problem with free field values on the surface: n.p = 0 for each
  field and L = 0 on the surface, and for the Dirac field psi = 0 there.

### What the variational derivation of the atom gets right, and what the action cannot do (2026-12-11)


The maintainer had attributed the difficulty with the variational derivation of the atomic boundary to its use of the
clamped-nucleus Lagrangian, L_BO. The results of this part show that the difficulty is larger. In order of weight:

- **The action was asked to select the region, and it cannot.** The principle of stationary action fixes the fields.
  The value of the action over a region, and its change when the region is deformed, depend on the representative
  Lagrangian density: adding a divergence leaves every field equation unchanged and changes both. Proved for
  constants on a fixed region of finite positive volume (exists_const_regional_value): a suitable added constant sets
  the regional value to any number without changing the field variations. The variational derivation obtains the
  zero-flux condition from one representative, the form whose regional integral is -(1/4) times the flux of grad rho;
  another valid representative gives another condition. The zero-flux condition is therefore an input of that choice,
  not a consequence of the principle.

- **Zero flux cannot serve as the definition.** A pointwise zero-flux condition is necessary on a basin boundary and
  not sufficient: a region with zero flux at every boundary point can hold a maximum on its boundary
  (pointwise_flux_zero_boundary_peak), and zero net flux allows many regions (netFlux_zero_not_unique), both in a
  periodic one-dimensional model. What fixes the atom is the basin structure, invariance under the gradient flow with
  an attractor and almost-everywhere coverage: the determination theorem (mem_iff_mem_basin, ae_unique).

- **The clamped-nucleus setting hid the problem.** There the electromagnetic field is a given potential and the
  Maxwell term never appears. With the field dynamical (L_chem) the matter part of the Lagrangian vanishes on
  solutions (Bridge.lagrangian_zero_of_diracAt), so the matter action is stationary under every deformation of every
  region, and the Maxwell term (E^2 - B^2)/8 pi makes the full regional action stationary under no deformation
  wherever E^2 > B^2 on the surface (argued from the shape derivative; to be proved in Lean). Leaving the
  clamped-nucleus setting does not repair the derivation; it shows that it never selected.

- **The density was a choice that the nonrelativistic setting did not expose.** For Dirac-Maxwell one must say which
  density defines the basins and in which frame. The selector postulate states it: the electron number density J0 in
  the rest frame of the nuclei, a plug-in with that default, motivated by its role as the Maxwell source and not
  derived from the action.

What the derivation gets right stands. The partition itself is correct: atoms as attractors with their basins, which
the selector framework gives exactly for the nonrelativistic density, and which the topological definition (attractor
and basin) stated independently of the variational argument. The idea that atoms are open systems obeying balance
laws is also correct: the regional virial and force theorems and L(Omega) as a closure check hold on the basins as
consequences. What fails is the claim that the action principle picks the atoms. In short: the right idea, the wrong
way. The selector postulate, with the determination theorem and the surface law (whose first part, covariance forcing
the gradient, is proved), takes the place of the variational selection; the action keeps its role as the source of
balance laws for every region.

For the site: an essay may present this as a scientific assessment of the variational derivation in the literature,
without the history of the field (see the orthodoxy-essay tone in the project notes).

### Is integrating the Lagrangian density to obtain L(Omega) a problem? (2026-12-11)


The maintainer asked whether the step from the Lagrangian density to the atomic Lagrangian, L(Omega) as the integral
of the density over the region, is itself a flaw. It is not; the integral is well defined. What fails is what is
integrated and what is concluded from it.

For a stationary Schrodinger state the Lagrangian density in the form used by the variational derivation is, on
solutions, a total divergence, -(hbar^2/4m) times the Laplacian of rho. Its integral over a region is a surface flux:
L(Omega) = -(hbar^2/4m) times the integral of grad rho . n over the boundary. The technical points are sound: the
cusp at a nucleus is integrable and the flux through a small sphere about it vanishes as the sphere shrinks (the
punctured basin); the integral converges over outer basins of infinite volume because rho decays exponentially; the
surface passes through bond critical points without harm.

- **The integrand is a divergence, so L(Omega) depends only on the boundary.** That makes L(Omega) = 0 a clean
  closure check, and it is why the value cannot select the boundary: zero net flux holds for many regions
  (netFlux_zero_not_unique). The derivation therefore imposes the pointwise condition grad rho . n = 0, which does
  not follow from the integral.

- **The integrand depends on the representative.** Adding a divergence div K leaves the physics unchanged and adds
  the flux of K to L(Omega), a different flux and a different zero set. The zero-flux condition comes from one
  representative (exists_const_regional_value proves the constant case on a fixed region). The site's commentary on
  Anderson and Ayers concerns the same divergence freedom.

- **In the relativistic theory the integral carries no information.** The first-order Dirac Lagrangian vanishes
  pointwise on solutions (Bridge.lagrangian_zero_of_diracAt), so L(Omega) = 0 for every region. A zero-flux condition
  for J0 appears only with a particular second-order representative and under narrow conditions (a smooth eigenstate
  in a static scalar potential, a held regular surface, real-amplitude variations).

- **For time-dependent states the density on solutions is not a pure divergence,** the regional action has volume
  terms, and the flux reading is lost.

What survives: L(Omega) computed and reported for each atom is a sound numerical diagnostic, close to zero exactly
when the computed surface is close to a zero-flux surface, and the library keeps it in that role (closure and
L(Omega) reported as computed). What fails is reading the integrated value as the criterion that defines the atom; it
checks a boundary chosen by other means, which the selector postulate and the determination theorem supply.

### The surface law: statement and plan (2026-12-11)


The maintainer asked for a universal law saying what the surface condition must be. Target approved by the maintainer
("do that theorem"); its exact Lean wording goes to the maintainer before it is recorded. Draft headline: suppose an
atomic boundary condition is (a) local and first order, depending at each boundary point only on a scalar density f,
its gradient and the surface normal there; (b) covariant under rotations and reflections; and (c) determining, so
that for every admissible state the regions it bounds are fixed up to a set of zero volume. Then the condition is
grad f . n = 0: the boundaries are zero-flux surfaces of the gradient flow of f and the atoms are its basins. Under
the Maxwell-source principle, f = J0. Limits stated with it: first order and a single scalar are assumptions
(conditions using curvature or several fields are outside the theorem), and the Maxwell-source principle stays a
postulate.

The parts, in order:

1. **Covariance (proved, lean/QtaimProofs/SurfaceLaw.lean).** A rule built from f and grad f alone, covariant under
   rotations and reflections, gives a multiple of grad f with a factor depending only on f and |grad f|; its flux
   condition is the zero-flux condition of the gradient (covariant_parallel, covariant_factor_radial,
   flux_iff_of_parallel).

2. **Angle reduction.** A covariant scalar condition F(f, grad f, n) on a unit normal n depends only on f, |grad f|
   and the angle between n and grad f: two reflections carry any pair (grad f, n) to any other pair with the same
   lengths and the same angle (reflect grad f onto grad f'; then reflect across the hyperplane orthogonal to the
   difference of the images of n, which fixes grad f'). So a first-order covariant boundary condition can only
   prescribe that angle, as a function of f and |grad f|.

3. **Rigidity.** Every prescribed angle other than a right angle fails requirement (c): the level surfaces (n
   parallel to grad f) come in a continuous family f = c, and surfaces at any other fixed angle also admit continuous
   families, so neither fixes the region. The level-surface case is easy; the general angle is the hard step. With
   part 2 this leaves the right angle, grad f . n = 0.

4. **Conserved currents excluded.** A divergence-free flow (the current of a stationary state) preserves volume and
   has no basin of positive volume (Egorov's theorem with volume preservation); 2.0's AimLiouvilleFlow may contain
   it.

5. **The Maxwell source forces f = J0.** For minimally coupled Dirac-Maxwell theory the field equation for the scalar
   potential has -J0 as the electron source; the Maxwell-source principle then picks J0.

6. **No surface stationarity of the full action** where E^2 > B^2 on the surface, and **the conditions of the free
   boundary**: n.p = 0 and L = 0, with psi = 0 for the Dirac field. See "Is the action stationary under variations of
   the J0 surface?".

Then the combined statement for the maintainer's approval and an independent review.

**Rigidity (part 3) answered, 2026-12-11** (a consultation with Fable; the answer, with proofs, numerics and a Lean
skeleton, is in `build/review-packages/fable-rigidity/`, which git ignores). Level surfaces fail determination: for f
= exp(−|x|²) two balls about the peak both satisfy the condition and differ in volume. A constant angle 0 < α < π/2
fails too: for every radially decreasing f the regions |x| < r₀ exp(tan α · ϑ), with ϑ the polar angle, form a
continuum satisfying the two-sided condition. An angle depending on f and |∇f| changes nothing, provided it is
continuous. On a compact C¹ boundary free of critical points every angle in (0, π/2] is vacuous, the right angle
included, so atomic boundaries have corners, critical points or unbounded parts. "Determining" must be stated as
uniqueness over regions that contain the peak, have no other peak in their closure, and have a boundary C¹ off a set
of zero area; read literally, the draft clause fails even for zero flux. The right angle is determining under the
determination theorem's hypotheses through a bridge lemma that Lean still lacks: pointwise zero flux on a piecewise
C¹ boundary of a regular open region implies that no gradient path enters or leaves it
(`Invariant.fderiv_boundary_eq_zero` is the converse). Recommended combined statement: among local, first-order,
covariant, two-sided conditions prescribing one continuously varying angle, the right angle is the only one under
which a peak has at most one atom, and under it the atom is the basin. For the free boundary: the shape derivative on
star-shaped regions is ∫ L R² η dσ, so not all variations are stationary and no one-signed one is; for the Maxwell
field alone the stress tensor is invertible wherever the field is not null, so the traction-free condition is
impossible there; for the total Dirac-Maxwell stress only a necessary condition is shown. Next in Lean: the two
counterexamples, the bridge lemma and the combined statement, for the maintainer's approval.

### The terms of ℒ_chem that the derivation leaves out (2026-12-11)

The maintainer's reading, and the point of the whole program: the variational derivation of the atom omits the terms
of ℒ_chem beyond the Schrödinger Lagrangian with prescribed potentials, and the field section of Bader (1990),
chapter 8, which draws on Keith's work with Bader, puts them in only in part, with wrong results. The derivation that
is said to give the atom works only in a setting where the field is not part of the theory. The equations below are
from the chapter 8 rederivation (`concordance/bader-1990-ch08.md`, sections 4.7, 5.4 and 5.8, on the rederivation
branch).

1. **What is left out.** In (8.209)–(8.217) and (8.226) the potentials A and φ are given functions, the action has no
   field term, only Ψ is varied, and the nuclei are fixed. ℒ_chem adds the field's own Lagrangian density
   −F_μνF^μν/16π (Gaussian units), the dynamical field's coupling to the matter current, the kinetic terms of the
   nuclei, and the Dirac form of the electron term.

2. **Why it matters.** With prescribed real potentials in the Schrödinger theory the on-shell Lagrangian density is
   still a pure divergence, (8.214), so the zero-flux argument looks self-contained. Put the omitted terms back and
   the route closes. The Dirac matter Lagrangian density vanishes on solutions, so the matter action is stationary
   under every deformation of every region (proved in Lean: `Bridge.lagrangian_zero_of_diracAt`,
   `Action.regional_action_derivative_of_vanishing`). The on-shell regional action is then the field term, the
   integral of (E² − B²)/8π over the region. Where E² > B² on the surface, the surface is not stationary (argued
   above; part of the surface-law program). Varying the surface together with the fields, with their values on it
   free, gives n·p = 0 and ℒ = 0 there, and for the Dirac field ψ = 0 on the surface. With the full theory the action
   selects no surface on which E² > B², and no surface through a region where J⁰ > 0.

3. **What partial inclusion does.** Section 8.5 puts the external field into the Hamiltonian but keeps the field-free
   virial partition of the energy, E(Ω) = −T(Ω), in (8.249). That partition assumes a potential homogeneous of degree
   −1. In a uniform field the virial theorem gains the field's term: for hydrogen, 2T = ⟨1/r⟩ + 𝓔⟨z⟩, so the sum of
   E(Ω) over the atoms is −T while ⟨Ĥ⟩ = −T − 9𝓔² at second order. The second equality of (8.250) fails; the research
   code's list of verified errata records the same (rfwb `docs/concordance/ERRATA.md`, item 2). Section 8.5 points
   for these applications to Keith and Bader (1993) and Bader and Keith (1993), J. Chem. Phys. 99, 3669 and 3683;
   whether the same partial inclusion carries into those papers is to be checked when the maintainer supplies them.
   The signs of the energy denominators in (8.265)–(8.268) are separate slips, not consequences of the omission.

   The same failure appears in a molecule. The setting is H₂⁺ at R = 2 bohr with clamped nuclei, for the Dirac
   electron (c = 137.035999084) and for its Pauli limit. The source is rfwb `tools/research/h2pd/METHODS.md`, section
   9.3, with `data/REDUCED.txt`, on branch `work/h2p-spectroscopy` at 034bc5b; the result is parked in
   `concordance/h2p-stark-epr.md`.
   - The sum of E(Ω) = −T(Ω) over the two atoms shifts by +0.40046 F² along the axis and +1.50263 F² across it
     (Pauli limit +0.40059 and +1.50269). The exact shifts are −2.53884 F² and −0.87879 F². The sign is wrong in both
     orientations, as for hydrogen (+27/4 F² against −9/4 F²).
   - The cause is the virial identity S = (3/2)α − (R/2) dα/dR: the field's virial, minus the virial of the force
     that holds the nuclei, which the proviso of (8.250) excludes. With dα/dR from a sixth-order scan, the identity
     reproduces the measured shifts to 2e-7 along the axis, and across it to 2e-8 (Dirac) and 4e-7 (Pauli).
   - In the Pauli limit the polarizabilities, 5.07764898353 and 1.75764861793, agree with the published values to
     4e-12. The Dirac values are 5.0776867 and 1.7575887.
   - The direct partition E·N(Ω) gives the exact shift for any one-electron eigenstate, so it tests nothing.
   - Relaxed nuclei were not computed.
   - Review: the Wolfram AI read it three times ("holds with corrections"; the corrections are applied). Codex has not
     reviewed it yet; its quota resets on 2026-12-18 at 22:23.

4. **How it goes with ℒ_chem.** The calculation supplies the matter and electromagnetic fields. The action gives
   balance laws for every region, with the Maxwell stress and the Poynting flux in them (proved for boxes in Lean:
   `Maxwell.force_balance_box`, `Maxwell.poynting_box`, `DiracStress.total_force_box`). The atoms come from the
   selector postulate (J0 in the rest frame of the nuclei) and the determination theorem, not from the action. The
   energy of an atom in a field carries the external field's virial term and its share of the field energy, computed
   on the selector's basins and reported as computed.

5. **The general case is time- and field-dependent, and there it is the selector** (maintainer's reading,
   2026-12-11). In ℒ_chem the fields depend on time and are dynamical, and the nuclei move. The setting of the field
   section and of the response work it draws on (prescribed potentials, stationary states, the field-free virial
   partition) does not hold there, and its route to the atom does not extend: the action selects no surface (item 2)
   and the energy partition fails (item 3). What carries over, as the chapter 8 rederivation (section 6.5) shows, is
   gauge covariance, the balance laws with the Lorentz force and the Maxwell stress, and the kinematics of moving
   regions. What defines the atom is the selector postulate at each instant, J0 in the rest frame of the nuclei, with
   the determination theorem fixing the basins up to sets of zero volume where its hypotheses hold. The action then
   gives the transport across the moving boundaries of these basins, current across a moving zero-flux surface
   included. Open: the frame of the selector when the nuclei move (the glossary entry on the rest frame of the
   nuclei), and the determination theorem for a gradient flow that depends on time, applied at each instant.

6. **Which flux is missing: the field's, not the matter current's.** The field section keeps the flux of the matter
   current through the atomic surface. The atomic momentum (8.230) carries the flux of the current J and of ρA
   through the boundary; the force on the electrons of the atom (8.239) carries the flux of the quantum stress σ and
   the magnetic surface terms in AJ + JA and ρAA, which the text calls the "mechanical and magnetic pressures acting
   on the atom's surface" (8.240)–(8.241). The rederivation finds these hold for every region; in a magnetic field
   the current crosses the zero-flux surface point by point, and these terms account for it. What is missing is the
   flux of the electromagnetic field itself. With A and φ prescribed and no field term in the action, there is no
   Maxwell stress across the boundary, no Poynting flux of field energy through it, and no field momentum or field
   energy inside the atom. The force on the electrons is balanced by nothing on the field side, and the energy of the
   atom has no share of the field energy, which is where the energy partition of (8.249)–(8.250) fails. With ℒ_chem
   the field term supplies them: the change of the matter and field momentum of a region equals the flux of the
   quantum stress plus the Maxwell stress, and its energy balance gains the Poynting flux (proved for boxes in Lean:
   `DiracStress.total_force_box`, `Maxwell.force_balance_box`, `Maxwell.poynting_box`). The current flux is itself a
   balance law: with the Laplacian representative it is the whole first variation of the action over any region. It
   says how charge, momentum and energy cross a boundary, not which boundary is the atom's; that is the selector's
   part.

7. **The term itself.** The term of ℒ_chem that ℒ_BO lacks, and on which both failures turn, is the field's own
   Lagrangian density (Gaussian units):

   ℒ_field = −F_μνF^μν/16π = (E² − B²)/8π

   In full, ℒ_chem = ψ̄(iħcγ^μD_μ − mc²)ψ − F_μνF^μν/16π + (nuclear terms), with D_μ = ∂_μ − (ie/ħc)A_μ for electrons
   of charge −e; the nuclear terms are their kinetic terms and their coupling to A_μ. The Lagrangian of chapter 8 in a
   field, (8.209)–(8.210) with (8.226), is (iħ/2)(Ψ*Ψ̇ − ΨΨ̇*) − Σ_i (1/2m)|π̂_iΨ|² − (V̂ − eφ)|Ψ|², with π̂ = p̂ +
   (e/c)A, A and φ given functions, the nuclei fixed at X_α, and no field term.

   On shell the Dirac matter density vanishes, so the regional action of ℒ_chem is S(Ω) = ∫dt ∫_Ω (E² − B²)/8π d³r,
   and a displacement δn of the boundary changes it by δS = ∫dt ∮_∂Ω (E² − B²)/8π δn dS: nonzero for every displacement of one
   sign supported where E² > B² (a displacement that changes sign can leave it unchanged), so no surface is stationary. ℒ_BO has no such term; its on-shell density is the nonrelativistic remainder −(ħ²/4m)∇²ρ,
   whose integral is by Gauss's theorem the net flux ∮∇ρ·n dS, the source of the zero-flux condition. That remainder is
   absent in the Dirac theory. The zero-flux condition therefore rests on a feature of ℒ_BO, and the term ℒ_chem adds
   overrules it. The same term carries the field's stress and energy flux, T_ij = (1/4π)[E_iE_j + B_iB_j − ½δ_ij(E² +
   B²)] and S = (c/4π)E×B; without them the force on the atom in a field is balanced by nothing on the field side and
   its energy has no share of the field energy, which is why E(Ω) = −T(Ω) fails at (8.250).

This is the thread the site's action and selector pages and the manual's selector-first retelling carry.

## Part 12: The 1.12 series plan (`1.12.0` -> `1.12.1` -> `1.12.2` -> `1.12.3`)

*Schedule updated 2026-12-13 (maintainer):*
- **`1.12.0` (`dev-1.12.0`):** `QTAIM-WFX-3.0` static/pulsed EM fields & response RDMs, 4c pair density & Coulomb+Gaunt+Breit IQA (`1e/2e` split, adaptive KD compression, `BK`/kinetic closures), `multipole_approx_density` / `superbasin_maximum`, `MC-QTAIM` prototype (`src/qtaim_mc.c`), `RUN_SERIAL` CTest stabilization, and cross-compiler/cross-OS build fixes (`gcc`, `clang`, `icx`, `MinGW64`, `tcc`, `zig`, `C++17` headers).
- **`1.12.1`:** DIRAC QTAIM integration & test suite (`qtaim_asym_density`, `qtaim_restart`, `qtaim_kitchen_sink`, `test_dirac_wfx.py`, `uo2_native_4c_iqa`), aesthetic Standard + Molecule-Specific `.QTAIM` output with host/timing, and templated DIRAC Zoo updates.
- **`1.12.2`:** Performance, bug-hunting, and algorithmic optimization track (`UO2` `prep+BK`/Pass 2 speedups, `LiH` natural flow, guide tuning) + moved-back Part 12 items (`1`–`19` below not already landed in `1.12.0`), running independently alongside `dev-1.13.0` (`MC-QTAIM` + DIRAC spectroscopy) and `dev-1.14.0` (`Elk`).
- **`1.12.3`:** Cross-architecture (`x86_64`, `ARM64`, `RISC-V`), SIMD, `-O3`, full platform runtime CTests, `BuildEvaluatedNotebook.wls` non-`build/` path policy, and CMake cross-`g++` / `zig` wrapper fixes.
- **End of `1.12.*` series:** Five-host `QTAIM.{h,c}` amalgamation sync (`PySCF`, `CP2K`, `OpenMolcas`, `Dalton`, `DIRAC`) once `1.12.1`–`1.12.3` complete.

Originally adopted by the maintainer on 2026-12-11 ("add those recommendations to 1.12") from an independent review of the
candidate plan by the Wolfram AI (LLMSynthesize through Wolfram AI Access; the record and its inputs are in
`build/review-packages/plan-1.12/`, which git ignores). Remaining non-DIRAC items below move back to `1.12.2+` / `1.13.0+`; best first, items 1, 2 and 3 can run in parallel.

1. **State identification beyond DIRAC.** OpenMolcas, Dalton, LSDalton, PySCF and CP2K first, then the rest of the
   order in STATE.md and QC_INTEGRATION_ROADMAP.md, in parallel by program. Each verifier writes a receipt and checks
   the density against the native solver state at independent probes (the roadmap's evidence chain). Which programs
   already have archived cases and forks decides the schedule beyond the first five.

2. **Speed of the Wolfram reference.** Compile the hot loops with parallelization inside one kernel; parallel
   subkernels would use license seats. Settle it with a benchmark that shows the speedup and unchanged results.
   Add native Wolfram mirrors of the two critical-point search drivers, the exact search and the cartoon-seeded
   search; 1.11.0 reaches both only through the bridge (maintainer, 2026-12-12).

3. **Atom-centered densities beyond the seeded search.** Surface brackets for basin integration in the bit-identical
   form (the cartoon predicts the bisection path, the full density checks the interval's ends, exact bisection
   resumes), and a public density-approximation interface. The exact density stays the check, and nothing claims
   completeness. Test the weak cases: tetrahedrane, Li2's non-nuclear attractor and further non-nuclear attractors.
   Also include the Standard Model / low-energy EFT test cases (`site/articles/std-model.html`, `lean/QtaimProofs/NonAbelianGauge.lean`): Abelian-Higgs vortex lattice on T^3, pionic/kaonic Klein-Gordon atoms, electroweak Higgs doublet, muonic atoms with finite nuclear charge (unpunctured R^3), Z^0 parity violation, and spacetime critical points / dividing IAS worldsheets.
   - **L_SM standing & barriers:** Higgs doublet (`H in C^2`) and spin-0 Klein-Gordon mesons/nuclei derive cleanly on a static slice (Green); 1st-order chiral SM fermions fail `M1` (`FP-26`) and break `rho_prop` (`rho_S = rho_P = 0` on chiral states, so `rho_prop` is not valid in general across `L_SM`, and even inside `L_chem` has codimension-2 conical creases on null-current loci); dynamical Yang-Mills fields fail `M1`/`M2`/`M3` (`FP-32`/`FP-33`/`FP-43`); non-singlet color/weak charges are not gauge-invariant on open basins; QCD confinement inverts `M5` into closed MIT-bag boundaries.
   - **L_SM regional action (outside derivation, unreviewed):** `concordance/lsm-regional-action.md` (Higgs SM-1 Green on a static slice with alpha pinned to 0 by K2; chiral fermions SM-2; singlet-only populations SM-3; Yang-Mills/theta SM-4; MIT bag and Z0 reductions; standing table). New Lean in `lean/QtaimProofs/NonAbelianGauge.lean`: `pauli_pv_amplitude_cancels`, `chiral_proper_density_vanishes` (built, not approved).
   - **Guardrails:** No narrative Wilson-Weinberg SM matching claims for `L_chem`; no Compton/no-pair `Lambda_+` density smoothing (finite nuclear charge removes the cusp); keep 4-component `grad J^0 . n = 0` separated from 2-component Pauli derivations (`FP-39`).

4. **The Bader (1990) concordance.** Chapter 8 first (`concordance/bader-1990-ch08.md`), then outward to the chapter
   5 material it relies on and to section 8.5. A master document in the repository; a manual chapter after its
   independent review; site pages only after a passed review. Allow several verdict tags per item (many are both
   "added hypothesis" and "depends on a choice"). Commit the numerical checks in Wolfram Language (the sign check of
   (8.265)). The H₂⁺ Stark and EPR experiment of 2026-12-11 is the molecular case of the hydrogen check of section 8.5.
   It is parked in `concordance/h2p-stark-epr.md`, with its results, their provenance in the research code, the state
   of its review, and the steps to resume it. Also to consider here (added 2026-12-12 at the maintainer's request):
   Gemini's derivation that the zero-flux condition is a uniqueness theorem of an action principle (a Lovelock-style
   jet-bundle argument for the phase-torsor selector, applied to J⁰·n = 0 through local 1-body scaling of the 1-RDM),
   archived with the agent's findings in `concordance/gemini-selector-zero-flux.md`. It is Gemini's text and
   unreviewed. Findings: Lemma 4's parity step is invalid as written, Step 1's claim that no divergence term exists is
   false in general (∇²ρ), the pointwise flux rests on local scaling (a strong hypothesis), and its J⁰ notation
   clashes with ours. Needs a blind review (Codex after 2026-12-18, the Wolfram AI meanwhile) and a nodal-surface test
   case before any claim. Lean status (searched 2026-12-12, source only): nothing for Gemini's derivation itself (the
   selector action, its four lemmas, local 1-body scaling). Related and proved: `SurfaceLaw.covariant_parallel`,
   `flux_iff_of_parallel`, `CovariantCondition.exists_factor_angle`, `SurfaceLawVariable` (no continuous angle other than
   a right angle determines the atom), `volume_basin_eq_zero`, `not_partition_of_stationary_current`,
   `hasDerivAt_diracAction_timeComponent`, `OpenAtom.hasDerivAt_actionK_on_solution`. If the review keeps it, start Lean
   with the corrected parity lemma over the covariance machinery, then a 1-RDM local-scaling statement; Part I's
   Bianchi-closure chain is a large new development and Lemma 1 needs Mathlib's Haar uniqueness. Same list recorded in
   `concordance/gemini-selector-zero-flux.md` and the Candidate bullet of `bader-1990-ch08.md` section 6.2.
   Second Gemini text, the coordinate-free dyadic version in seven parts (pasted 2026-12-12), scrutinised and recorded in
   `concordance/lovelock-dyadic-selector.md`: its Part II is a classification of the 1-body variation classes (phase gives
   J·n, real scaling gives the flux of ∇ρ, translation gives a stress traction) and not a derivation of the zero-flux
   condition, because Q1 (no bare second-order jets) removes the Laplacian representative by definition and Q4 is the
   conclusion; Lemma 4.2's closed form was wrong (corrected, exact check); Theorem 5's conflict catastrophe has the wrong
   dimension for the RCP stable manifold; Lemma 1.1 needs a stronger A1. New Lean: `lean/QtaimProofs/SelectorUniqueness.lean`
   (the parity lemma, the kinetic coefficients, the critical-point classes by I₁, I₂, I₃, the J⁰ flux equivalence, and the
   spacetime fact that a real scaling leaves no boundary term in the first-order Dirac action). Exact check:
   `wolfram/checks/lovelock_dyadic_identities.wls`. The page idea and follow-up work are in that file (sections 5 and 7), and
   the spacetime version in its section 6.
   Part VIII (the 4D Lorentzian dyadics and CCJ stress rigidity) is scrutinised in section 8 of that file (the CCJ
   identities checked exactly in four dimensions; the Eckart-slice integrability and the representative choice flagged).
   The page draft "First Principles" (postulates P1 to P5, a 15-step chain tagged Lean/checked/argued/recalled, the marks
   M1 to M5 and the competitor table, the geometric-algebra section) is `concordance/first-principles.md`, status in review;
   its new Lean is `lean/QtaimProofs/FirstPrinciples.lean` (the Leibniz step, the amplitude and phase channels, the
   virial/Yamabe agreement).
   Proposal, 2026-12-12: three core axioms for QTAIM in ℒ_chem (space and spacetime, with electromagnetism): (1) the law
   (ℒ_chem, gauge covariant), (2) subsystems are regions of a named slice and the kinetic energy of every region is
   nonnegative, (3) an atom is a region closed under its own local complexified deformations, with one attractor. New: the
   gradient representative follows from regional positivity (`FirstPrinciples.positivity_forces_gradient_representative`,
   Lean, standard axioms), replacing the register's "the representative is a choice" for the one-variable family; the full
   family is open. Wording, mapping to register entries and the Lean list are in `concordance/core-axioms.md`; for the
   maintainer's approval, nothing in `lean/POSTULATES.md` is changed. Update: the positivity step is now proved in any finite dimension for one orbital
   (`lean/QtaimProofs/FirstPrinciplesND.lean`, `positivity_forces_gradient_representative_nd`); register wording for the
   maintainer's line-by-line approval is `lean/POSTULATES_CORE_PROPOSAL.md` (entries K1 to K3, the mapping of existing entries,
   the Lean behind each consequence).
   **The First Principles page (2026-12-12, in review):** `site/articles/first-principles.html`, generated from
   `site/first-principles/source.txt` by `tools/build_first_principles.py` (registered in `site.json`, section Reference, status
   `in-review`; the preview build has 0 problems; nothing published). It derives the three axioms' consequences with full
   mathematics, six TikZ figures (`site/figures/first-principles/`), the Lean statements quoted from the source files at build
   time, 31 tagged claims (`site/first-principles/claims.json`) and a section 11 ledger. New Lean:
   `FirstPrinciples.lean`, `FirstPrinciplesND.lean` (positivity forces the gradient kinetic density in any dimension),
   `SelectorUniqueness.lean`; new exact checks in `wolfram/checks/lovelock_dyadic_identities.wls` (including the hydrogen regional
   kinetic energies). Correction recorded: K3 is closure under the amplitude channel only; the phase channel measures the allowed
   current (`lean/POSTULATES_CORE_PROPOSAL.md` updated). Records: `reviews/first-principles.md` and the Wolfram AI blind pass
   `reviews/first-principles-claims-wolfram-ai.md`. **K1 to K3 approved by the maintainer on 2026-12-12 and entered in the register (`lean/POSTULATES.md` version 1.6, section K, 55 entries).** Open:
   the full-page review, Codex re-read after 2026-12-18.
   Update (later 2026-12-12): the page now has the relation to Bader's chapter 8 (section 2.1), the field's own dynamics and the
   limit to Bader's setting (section 4.4, FP-32 to FP-35), the full integration by parts, links to the rest of the site, and section 13 on
   revising it; `CONVENTIONS.md` section 6 item 8 and `AGENTS.md` point to it. Admissible selectors in the code: design in
   `concordance/admissible-selectors.md`, registry data in `site/first-principles/selectors.json` (checked by the page builder); the registry
   is now in the C library (`src/qtaim_selector.c`, `qtaim_selector_*` in `QTAIM.h`, tests `stack1_selector*` and `selector_registry_generated`);
   the `_sel` entry points, the Dirac candidate evaluators and the Wolfram mirror remain.

5. **Ports from the research code** (the delocalization and localization indices, the spinor evaluators, the
   noise-atom flag, two saved worktree patches): only what is finished, validated against Multiwfn and critic2, and
   reviewed (AGENTS.md); the rest waits.

6. **The remaining Python tools** (37 files, about 15,500 lines): ported to C17 or Wolfram Language as background
   work, chosen by impact, each with a parity test.

7. **The open-system integrator** (dev-1.8.0-open) and dev/integrator: only after findings F1 to F4, and F5 and F6,
   are fixed with tests that reproduce each counterexample, and an independent recheck passes on more than the toy
   model it pins.

8. **The chemical geometric algebra beyond the surface law** (HANDOFF Part 11): moved back into 1.11.0 by the
   maintainer on 2026-12-11 ("add it to 1.11 and get crackin"), with the Lean steps of the chapter 8 concordance that
   were only argued; internal research until derived and reviewed.
9. **The 72-molecule utility benchmark** stays iceboxed (maintainer).

Added 2026-12-12 at the maintainer's request (wording from an outside assistant's review of the First Principles page;
the statements about the code are to be checked against the repository before work starts):

10. **Correlated 2-RDM chemistry: off-equilibrium barriers, covalency delta(A,B), and dispersion.** The First Principles
    page restricts K2 and K3 to one-body slice densities (rho, G, j), and its Theorem 1 (the positivity theorem that pins the
    kinetic density to the gradient form) is proved only for a single real orbital (FP-06, section 11.1 of the page).
    Working chemistry lives away from equilibrium (transition states, steric compression, post-transition-state
    bifurcations), where the nuclear Hellmann-Feynman forces F_A are not zero and Bader's virial shortcut
    E(Omega_A) = -T(Omega_A) no longer holds, so two-body Interacting Quantum Atoms (IQA) and the delocalization index
    delta(A,B) are required. Work: extend Theorem 1 to natural-orbital one-body density matrices,
    rho(r) = sum_i n_i |phi_i(r)|^2 (this is also the open many-orbital step recorded on the page), and implement the exact
    delta(A,B) and surface-closed IQA in libqtaim. Maintainer's note: the single highest-value chemical upgrade remaining.
    Related item 5 (ports of the delocalization and localization indices from the research code).
11. **Intrinsic body-frame non-Born-Oppenheimer chemistry (L_chem^MC).** For an isolated unclamped molecule (H2+,
    tunneling malonaldehyde, proton-coupled electron transfer) the exact laboratory-frame density is translationally
    invariant: a constant with no critical points. The multicomponent condition grad(Gamma_MC) . n = 0 is currently derived
    only when the heavy nuclei are clamped or trapped in laboratory coordinates (Table 8.1 of the Bader concordance to be
    checked). Open: the intrinsic body-frame variational reduction, and the practical question of when a delocalized proton
    gets its own basin versus a coupled rho_e, rho_p (NEO-type) description. On the First Principles page Gamma_MC is a Red
    diagnostic with best case Green, because its marks are open, not because it fails.
12. **Wet, warm, open-bath chemistry (T > 0, solvation, electrochemistry).** Bench chemistry is a mixed thermal or
    grand-canonical state rho = sum_w p_w |Psi_w><Psi_w| at constant temperature and electrode chemical potential, in a
    fluctuating solvent, not a zero-temperature pure eigenstate in vacuum. Work: state K1 to K3 directly on the
    Schwinger-Keldysh or von Neumann density-matrix action, so that K2 and K3 hold for ensemble and open-bath one-body
    density matrices. This closes the gap between gas-phase quantum mechanics and solution and electrochemical
    thermodynamics. Related item 7 (the open-system integrator).
13. **Dynamical cavity QED and topological edge cases in the software.** Polaritonic cavity chemistry (L_chem^PF) sits on
    the Yellow moving-boundary Maxwell anomaly of FP-43 on the First Principles page, where (E^2 - B^2)/8 pi is not zero.
    Separately, real chemical species still meet algorithmic refusals (QTAIM_ERR_UNSUPPORTED, QTAIM_ERR_CONVERGE) or
    uncertified critical-point completeness: electrides and solvated electrons with non-nuclear attractors, cage and ring
    multicenter complexes without direct pairwise bond paths, and non-star-shaped crescent anions. Related item 3 (the weak
    cases: tetrahedrane, Li2's non-nuclear attractor, further non-nuclear attractors).

The 1.11 series backlog, moved to 1.12.0 on 2026-12-12 when 1.11.1 was cut (maintainer: "move 1.11 series backlog to 1.12").
Items 14 to 18 are the five open items that STATE.md carried under "Focus: 1.11.1".

14. **Re-read and republish the 20 pages still in review.** Codex re-reads after its quota returns on 2026-12-18 22:23
    everything only the Wolfram AI read; then set the statuses, rebuild `docs/` and re-record the study bundle
    (`build_site.py --rfwb`, `import_reviewed_site.py`). The 20: five climb pages (their wording is in the research code's
    scene data), qa-particles-in-g, qa-h2o-lcao-zero-ode, qa-why-bonds-form (recomputation), lchem-ga44-showcase and
    lagrangian-ga44 (numbers without archive or not reproduced), basin-balances, open-system-definitions, neumann-poisson
    (timings), the five audit-notice pages, elf-orbital-fock, toy-lchem. Wording points from the re-reads: the
    second-variation title, card and label say "stable" unqualified; the dirac-surfaces label says "proof"; the lagrangian
    and showcase titles differ from their headings; about 15 pages carry stale "(page currently in review)" notes.
15. **Platform runs.** The full suites on the NUC (Windows: MSVC, clang-cl, MinGW, icx, and `zig cc` if wanted) at the
    release head, which 1.11.1 shipped without; and the Mac full suite at the release head. The NUC was very slow in
    1.11.1 (a test that takes 3 minutes on Linux had run 2 hours); find the cause before the next full run.
16. **Deferred items** (stopped 2026-12-12; partial work on their worktree branches in `.claude/worktrees/agent-*`): the
    test profile, coverage map and purpose review; item 4's four critical-point findings, basin review findings 1, 4, 6,
    performance and batching, and the native Wolfram check that a listed attractor is a maximum; the chemical
    geometric-algebra 𝒢_chem U9 to U13 in Lean; the manual retold selector first with README and CONVENTIONS section 6;
    the register 2.0 reconciliation (E1, E2, E6) and nine glossary terms.
17. **Item 3's decisions:** the verdict change of case d1a8a477 (B3LYP now UNSUPPORTED), the packer half of the KS-PBE
    staging patch (Python; the packer cannot read v3 receipts until then), a captured DIRAC PBE case, and the DIRAC
    routes without a verifier (LUCIAREL, KR-MCSCF, KRCI-GASCIP, LUCITA, Z-vector).
18. **Queue:** the natural-flow integrator fails on LiH (the default falls back to rays); isolate the cause of the
    three-Gaussian toy's basin change in the ray port; a resume gradient that scales with length; a forced-stall test; an
    all-DBL_MAX density matrix gives an infinite occupation with OK; a Windows macro gate; the README's 1.7.0 "Still open";
    a checker warning for blocks without their own assumes; the research code's AGM clamp, the flagship `findings.pdf`, the
    one-electron page generator, and the two unmerged research branches (gl24-nodes, oneelec-scorecard).
19. **Guide (`qtaim_ctx_set_basin_guide`) unit-view & cutoff notes (2026-12-12):** in `src/qtaim_basin.c`, the ray guide
    follows length-unit rescaling through a nested `guide_view`; revisit if centers are closer than ~1 bohr. In BK
    natural-flow (`src/qtaim_basin_flow.c`), `qtaim_flow_guide_prerefine` pre-splits angular patches cleanly (speeding up
    all-electron `uo2_x2c_dyallv2z.wfn` `nao=415` by 8.1% at `lmax=2`, `max_dN=0`), while small `<250` AO bases pay guide
    overhead; `lmax>=6` is needed for on-center $I_h$ symmetry, and `crystals` (`qtaim_crystal_*`) are not yet wired to a
    periodic $\mathbb{T}^3$ cartoon.
