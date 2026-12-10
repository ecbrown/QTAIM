# AIM 1.10.0

This release focuses on molecular density and basin integration from
WFN and WFX. It adds a natural-flow integrator and retains the ray
cubature used by earlier versions.

## Basin integration

- The default C whole-molecule and individual-basin functions launch
  reverse-gradient trajectories from a beta core and transport the
  volume Jacobian. The core uses adaptive Gauss–Kronrod quadrature.
- Use `qtaim_integrate_density_basins_flow` to request the BK result
  directly and inspect its convergence diagnostics. Use the explicit
  `_ray` entry points for the earlier cubature. The default reports
  `QTAIM_DBAS_FLOW_FALLBACK` when it returns the ray result.
- Basin results report the integrated populations, kinetic quantities,
  and raw closure residual. Search and convergence diagnostics remain
  visible in the result.
- The ray path now reuses confirmed crossing brackets and packs sparse
  spinor coefficients in their original contraction order. The batch
  evaluator computes only the derivative orders requested by the caller.

## Archives and examples

Validated DIRAC samples can be replayed from their archived expanded
spinor WFX. The packer writes the result manifest and optional HDF5
arrays, including available molecular graph, basin, and state provenance.
The [DIRAC Zoo](https://ecbrown.github.io/QTAIM/zoo/dirac/) illustrates
the reviewed cases with interactive molecular graphs and density contours.
The oxygen example brings together its archived bond path, six sampled
off-axis steepest-ascent curves, a finite interatomic-surface patch, and
signed Laplacian contours on a sampled density plane.
Individual wavefunctions are available from the
[Linden WFX collection](https://ftp.lindenscientific.com/pub/wfx/).

## Limits and development

The BK error estimates describe completed streams. Difficult saddles,
diffuse tails, and nonnuclear attractors can require further topology
and integration checks. The Wolfram native ray implementation remains
an independent reference. The Wolfram C bridge exposes the BK default
and the explicit `qtaimCIntegrateAttractorBasinRay` call. The ray call
lets the two implementations be compared with the same algorithm.

The broader DIRAC capture campaign, difficult basin charts, and matched
external benchmarks continue on [the 1.11 development branch](https://github.com/ecbrown/QTAIM/tree/dev-1.11.0).
