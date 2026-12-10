# QTAIM code audit and performance handoff

## Molecular density baseline for 1.10.0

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
[Recorded point-batch timings](build/density-baseline/comparison-final.json)

### Steepest-ascent basin bracketing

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
[Benchmark outputs](build/basin-brackets/)

### OpenMP basin load balancing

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

### Spinor density evaluation in basin tracing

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

### Fine ascent on archived WFX inputs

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

### Positive-density cage endpoints in outward descent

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

### Difficult OpenMolcas and low-rank topology examples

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

### Translation check and closure on two Dalton water states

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

### The DIRAC X₂ archived topology controls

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

### Cross-seeded water-cation topology controls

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

#### Cartesian volume control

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

#### Direct growth of the C–C interatomic surface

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

#### Weak water-cation attractors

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

#### BK natural-flow default and explicit ray fallback (2026-12-09)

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

#### Biegler–König natural-coordinate delivery checklist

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

#### Exact one-centre spherical BK reduction (2026-12-10)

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

#### Whole-space Gaussian controls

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

## Summit OpenMP update (2026-12-03)

`qtaim_solve_prolate_channel` now precomputes basis values at the 48×48 quadrature nodes and uses OpenMP across
independent matrix rows. Each matrix element retains the same fixed quadrature summation order. The C suite compared
the complete H₂⁺ summit result at one and 22 OpenMP threads bit for bit. A temporary end-to-end driver measured the
QED-flagged H₂⁺ call at R = 2 bohr in the current CMake build, whose compiler flags contain no optimization option.
After one warm-up call per thread count, the median of three two-call samples was 350.954 ms/call at one thread and
150.346 ms/call at 22 threads (2.33×). The individual samples were 346.829, 350.954, 363.354 ms and 161.136, 150.346,
147.969 ms, respectively. Treat this as a local baseline only; measure channel assembly and repeat end-to-end timings
with an optimized Release build and matched outputs before making broader performance claims.

The audit findings below describe the C17 implementation at baseline commit `e42b91d` on `master`; they are a historical source and mathematical review, not a description of every current code path. The dated Summit OpenMP update above records the work since that baseline. Read [AGENTS.md](AGENTS.md), [CONVENTIONS.md](CONVENTIONS.md), and [HANDOFF.md](HANDOFF.md) before changing numerical or public API contracts. The audit ran no builds or tests, and suggested speedups remain unmeasured unless explicitly stated.

## Start here

1. Fix the Hermite workspace bounds and propagate worker and solver failures. Establish a small trusted reference set before tuning the affected paths.
2. Measure an optimized, out-of-source C build by phase. Keep the native and FFI Wolfram suite as a separate parity check.
3. Measure two local wins first. Skip unused derivative and field work, then share basin setup across representative atoms.
4. Address scaling by workload. Prioritize Hermite preparation and field contraction for imported wavefunctions. Prioritize bounded J/K construction for geometry SCF.

Preserve the public C ABI, C17 portability, and fixed summation order across serial and threaded execution. Use checked heap scratch or fixed bounded workspaces under the no-VLA rule. Keep raw per-atom results and closure residuals. [Project rules](AGENTS.md#the-c-library-rules-for-code-as-it-arrives) · [Numerical conventions](CONVENTIONS.md#2-the-seven-enshrined-architectural-principles)

## Correctness blockers

### Integral workspace and Boys accuracy

The four-center ERI kernel passes the total angular momentum of a quartet into a Hermite recurrence sized for primitive pairs. Four supported `g` primitives already exceed its storage. The raw primitive constructor also accepts explicit exponents without checking them against the separate per-axis recurrence limits. Check dimensions and size products before writing outputs. Use reusable scratch sized for the actual recurrence order, or return the existing range error at the boundary of implemented support. Keep the small dense integral path for reference comparisons. [ERI call](src/qtaim_ints_md.c#L213) · [Hermite recurrence](src/QTAIM.c#L234) · [Raw exponent import](src/qtaim_wfx.c#L319)

The Boys kernel switches to the complete-gamma asymptote at `T >= 62`. The omitted incomplete-gamma tail gives about `1.83e-12` relative error at order 16 and `1.97e-8` at order 24 at the switch itself. Order 24 is reachable by supported `i`-shell quartets once their workspace is fixed. Choose the switch by order and error target, and compare across regime boundaries against an independent high-precision reference. [Boys kernel](src/qtaim_internal.h#L142) · [Reference](https://doi.org/10.1063/5.0062444)

### Failure handling and SCF

Density, Maxwell, and basin ray workers can return early when scratch allocation fails while the public call reports success. A skipped ray can leave a zeroed partial contribution that is then reduced. Allocate checked scratch before dispatch or aggregate reliable worker status. Check size products too. The zero-ODE grid uses wide point counts but narrows indices in its neighbor search and stencil. [Density worker](src/QTAIM.c#L1208) · [Maxwell worker](src/QTAIM.c#L1746) · [Ray worker](src/QTAIM.c#L2183) · [Grid dimensions](src/qtaim_zero_ode.c#L977) · [Neighbor indices](src/qtaim_zero_ode.c#L1191)

Geometry SCF can return a wavefunction after skipping the iterative solve on allocation failure or exhausting its iteration budget. Several integral and eigensolver return values are also ignored. Propagate errors and require a density or appropriate orbital residual in addition to the energy delta. Verify the mixed closed/open-shell path independently. Its exchange energy uses `-<D,K[Do]>/4` for the additional spin term, where the common-orbital determinant contraction requires `-<Do,K[Do]>/4`, with `D = 2 Pc + Po` and `Do = Po`. [SCF workspace and loop](src/qtaim_wfx.c#L1279) · [Energy expression](src/qtaim_wfx.c#L1304) · [Open-shell reference](https://doi.org/10.1103/RevModPhys.32.179)

### Consistent density and numerical status

The active 2-RDM setter updates the AO 1-RDM used for Maxwell fields, while density and kinetic jets retain the original orbital coefficients and occupations. Build both representations from the same validated 1-RDM and publish the replacement only after all required preparation succeeds. A cached natural orbital factorization can preserve the fast point evaluator. Validate against direct AO contraction with a non-diagonal 1-RDM. In the exact cumulant path, propagate allocation and eigensolver failures that would otherwise silently omit modes. [RDM setter](src/QTAIM.c#L811) · [Maxwell contraction](src/QTAIM.c#L528) · [Density jets](src/QTAIM.c#L1110) · [Active mode solve](src/QTAIM.c#L944)

Keep the accuracy status of topology and basin estimates visible. The critical point code samples 27 Hessians, which does not establish a whole-box interval bound, and the search (a sampled multistart, with no completeness guarantee) lists points with a false `certified` flag and counts them in its report. Ray search can treat an unresolved boundary as unbounded. Zero-ODE ownership also falls back to the nearest attractor. Report or count these cases separately when judging performance and agreement. [Critical point calculation](src/QTAIM.c#L1378) · [Search](src/qtaim_cps.c) · [Ray boundary](src/QTAIM.c#L2123) · [Zero-ODE fallback](src/qtaim_zero_ode.c#L1241)

## Performance work by workload

| Workload | Current cost | Candidate change |
| --- | --- | --- |
| Imported wavefunctions | Hermite preparation scans a growing center list twice. With mostly distinct products, comparison count can grow as `O(P^4)` in expanded primitive terms. Even the dummy SCF basis goes through full wavefunction construction. | Build a deterministic primitive-pair-to-center index and reuse basis-dependent preparation across density updates. Keep basis-only preparation separate from Maxwell preparation. Preserve or explicitly validate center grouping behavior. [Pair enumeration](src/QTAIM.c#L466) · [Repeated lookup](src/QTAIM.c#L541) · [SCF seed](src/qtaim_wfx.c#L1230) |
| Density jets and fields | The AO loop evaluates derivative work for outputs the caller did not request. The Maxwell kernel accumulates potential and all cumulant modes even for an electric-field-only request. Dense RHF mode matrices also scale as `O(n_occ^2 n_AO^2)` and are copied during installation. | Use requested-output kernels and reuse Gaussian work by center and exponent. Preserve each retained accumulation order. Keep the exact rank-one or rank-two RHF mode factors and contract them in bounded batches. [AO jets](src/QTAIM.c#L1039) · [Field loop](src/QTAIM.c#L1637) · [RHF modes](src/QTAIM.c#L762) |
| ERIs and geometry SCF | The dense ERI tensor costs `8 n_AO^4` bytes, or 0.8 GB at 100 AOs and 12.8 GB at 200 AOs. Each Fock build scans it serially. ERI generation already uses eightfold symmetry, but the triangular loop gives the first contiguous worker ranges more quartets. | Reuse shell-pair recurrence data and schedule by quartet count. Keep the full tensor API for small reference cases. Build J/K directly in fixed-order blocks for larger jobs. Compare with screening disabled before introducing bounded Schwarz screening. [ERI worker](src/qtaim_ints_md.c#L260) · [Fock build](src/qtaim_wfx.c#L1291) · [Direct SCF reference](https://doi.org/10.1002/jcc.540100111) |
| Molecular ray basins | Attractor and quadrature setup repeats for each representative atom. A ray can start up to 31 ownership traces, followed by density and optional field work at its radial nodes. | Share attractors, quadrature, and angular directions across a basin call. Schedule independent ray blocks by index and keep the existing ordered fold. Validate unresolved boundaries and geometry assumptions before changing the search. [Boundary search](src/QTAIM.c#L2123) · [Ray evaluation](src/QTAIM.c#L2183) · [Setup and fold](src/QTAIM.c#L2255) |
| Zero-ODE basins and IQA | Becke weights use a serial `O(P A^2)` loop for `P` points and `A` atoms, recomputing shared pair distances. Grid storage is about 125 bytes per point, plus about 40 bytes per point for IQA staging. The IAS solver recomputes unchanged normal equations after rejected damping trials. | Cache atom-pair distances and parallelize independent weights. Process the original grid with its owner array to remove per-atom rescans and coordinate and weight copies. Keep each atom's existing reduction order. Cache the IAS Gram matrix and right-hand side until the Jacobian changes. [Grid allocation](src/qtaim_zero_ode.c#L977) · [Weights](src/qtaim_zero_ode.c#L1048) · [IQA staging](src/qtaim_zero_ode.c#L1278) · [IAS iterations](src/qtaim_zero_ode.c#L488) |
| Crystals | Cell integration ignores `ctx` and traces rays serially. The density kernel truncates active images at 512. Setup also repeats phase-independent Gaussian integrals at each k point. | Size image storage from checked geometry or reject unsupported input explicitly. Verify translation and inversion invariance. Then schedule indexed rays in parallel and reuse real-space integrals across the k mesh. [Image limit](src/qtaim_sym_crystal.c#L1032) · [Cell integration](src/qtaim_sym_crystal.c#L1554) · [K-point setup](src/qtaim_sym_crystal.c#L746) |
| H₂⁺/HD⁺ summit | Each call assembles four 80×80 channels on 48² nodes, about 30 million point and matrix-entry updates before eigensolves and response. Basis values are now reused across matrix rows, with OpenMP across rows and a fixed per-element quadrature order. | Benchmark channel assembly and end-to-end calls with matching outputs. Then evaluate reuse of geometry data across the four channels and improve the eigensolve path. Keep the axial Stark energy correction and independent closure validation on the correctness track. [Assembly](src/qtaim_h2p_lchem.c#L208) · [Channel calls](src/qtaim_h2p_lchem.c#L393) · [Stark energy](src/qtaim_h2p_lchem.c#L845) |

## Benchmark and acceptance criteria

The saved local CTest run took about 26 minutes. The modular and amalgamated C suites took 214 and 216 seconds, respectively. The generated Ninja compile flags lacked optimization. These are historical suite timings, not current kernel measurements. If the ignored build tree is missing, create a fresh out-of-source Release baseline. [Recorded durations, if present](build/Testing/Temporary/LastTest.log) · [Generated flags, if present](build/build.ninja)

- Record compiler, optimization and floating-point flags, BLAS tier, thread count, input size, median wall time, and peak resident memory. Use the same optimized flags between revisions. Keep unchanged floating-point semantics during the first performance comparisons.
- Separate WFX load and Hermite setup, density and Maxwell throughput, ERI and Fock builds, basin ownership, and quadrature. For crystals separate cold setup from repeated evaluation. For the summit separate channel assembly and solve from fixed-geometry response sweeps. Record kernel calls and ownership fallbacks where they explain time or accuracy.
- Use a symmetric H₂⁺ case, curved H₂O basins, a larger asymmetric imported wavefunction, high angular momentum integral fixtures, and BCC Li and LiH models. Include an off-diagonal 1-RDM, grid refinement, and short and long batches. Exercise both internal and external linear algebra at sizes that actually reach each dispatch path.
- Compare time at matched accuracy. Check per-atom `N`, `G`, `K`, and raw `L`, field or flux identities, boundary residuals, and SCF or eigensolver residuals as applicable. Total closure can hide compensating atomic errors. Use independent references for numerical accuracy and C/WL comparison for stack parity.
- Check bitwise agreement across the execution backends for the same build and algorithm. If a deliberate optimization changes grouping, compare its numerical error with an independent reference and keep its new summation order fixed across workers. Use memory safety checks for the high angular momentum and resource failure cases before relying on their timings.
