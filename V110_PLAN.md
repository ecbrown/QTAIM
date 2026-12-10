# AIM 1.10.0

The 1.10.0 branch starts at the signed 1.9.0 cut, commit 9149f08.
Its first release target is reliable analysis of ordinary molecular WFN
and WFX files, with the same numerical contract for the library, the
Wolfram stacks, and the viewer.

The [1.10.0 release notes](RELEASE_1_10.md) record the released scope.
The remaining work below is tracked in
[1.11 development](https://github.com/ecbrown/QTAIM/tree/dev-1.11.0).

The whole-molecule basin APIs now use Biegler–König natural-flow coordinates
by default. The explicit `_flow` entry point exposes BK-only raw results; the
default wrapper uses the legacy saddle-limited ray cubature only as an
explicitly flagged fallback when a topologically complete BK run fails.
Singular near-saddle charts, launch coverage, and independent per-basin
validation remain active 1.10.0 work.

## Release scope checkpoint

The DIRAC cut adds a verified route from a saved expanded spinor WFX
to an AIM archive with critical points, bond paths, basin properties
and the raw population residual. Captures preserve the solver and
selected-state identity where verified. The visualization repair also
corrects the mixed density Hessian entries, Laplacian and signed-density
diagnostic. Both corrected electron-density CTest fixtures passed.
[DIRAC patch and regression evidence](../rfwb-dirac-examples/build/dirac-ctest-repairs/exact-pending-replay-scan-20261210/visual-fix/release-candidate-20261210/receipt.json)

At the 2026-12-10 checkpoint, 58 of 210 configured DIRAC tests and 22
of 254 numbered examples have verified AIM results. The configured
ledger has 70 tests with analysis pending, 74 with unresolved export
and eight with verified absence of a molecular state. Exact exports
for additional correlated states and integration of the remaining
archives continue in the DIRAC campaign.
[DIRAC release evidence](../rfwb-dirac-examples/build/dirac-ctest-repairs/release-1.10-dirac-scope-58-20261210.json) ·
[Configured tests](../rfwb-dirac-examples/build/dirac-ctest-repairs/coverage-dirac-58-with-primary-visual-grid-aim.json) ·
[Numbered examples](../rfwb-dirac-examples/build/dirac-ctest-repairs/coverage-numbered-22-with-pu025-local-cp-and-cube-face-bounds.json)

### Remaining 1.10 validation

- Qualify the default BK flow integrator and its flagged ray fallback on
  matched per-basin references from Multiwfn and critic2. Include
  asymmetric basins, diffuse tails and nonnuclear attractors. Report
  accuracy and wall time at matched tolerances.
- Exercise the final WFN/WFX loader on high angular momentum, fractional
  occupations and effective-core densities. Keep density-only screening
  opt-in until derivative, topology and basin results pass independent
  error checks.
- Run the C modular and amalgamated suites, the Wolfram native and C bridge
  checks, and a WFN/WFX-to-viewer replay against the same release build.
  Verify the JSON and optional HDF5 round trips and review the public
  examples and release notes against those outputs.

### Related tracks

The other host integrations need native solver-state qualification and
regression runs against the final AIM library. OpenMolcas has verified
restricted SCF export. Dalton needs response-density coverage beyond
its existing controls. PySCF has verified molecular WFX round trips.
COLUMBUS has root-specific water controls. The CP2K trajectory and
periodic density route and the Elk all-electron crystal replay still
need dedicated evidence. These efforts retain their own run records.
[Host acceptance and coverage](../QTAIM/HOST_SYNC_SPEC.md)

The isotope transferability study, full spacetime action, and GPU
acceleration have separate evidence and milestones. A GPU timing claim
requires an end-to-end comparison at matched accuracy.

## Molecular WFN and WFX work

1. **Read the wavefunction faithfully.** Exercise both formats with
   diffuse functions, high angular momentum, fractional occupations, and
   WFX effective-core density. Record what each file supplies before
   comparing electron counts or properties that require pair density.
2. **Compute analytic point fields efficiently.** Measure density-only,
   density plus gradient, and the Hessian and kinetic quantities separately.
   Start with the full evaluator as the reference. Add optional spatial
   screening with an explicit error budget and check it on small or
   cancellation-dominated fields.
3. **Find and verify the molecular graph.** Compare critical points,
   classifications, bond-path endpoints, and ambiguous or unresolved
   cases. Include tails, non-nuclear attractors, and near-degenerate points.
4. **Compare atomic properties at converged tolerances.** Run the same
   input file through libqtaim, Multiwfn and critic2 where their outputs
   agree in definition. Record each basin population, kinetic terms,
   raw Lagrangian, and the total population defect at successive
   quadrature levels.
5. **Measure end-to-end cost.** Time import, point fields, topology,
   basin integration and viewer load separately. Compare the OpenCL point
   evaluator against the tuned CPU baseline and match per-observable
   accuracy.

## Distance screening

For a Gaussian derivative, expand the polynomial prefactor and bound
each degree-\(k\) monomial in absolute value by \(r^k\), where \(r\)
is distance from the primitive center. For a tile whose nearest point
is distance \(d\) away, the maximum of \(r^k e^{-\alpha r^2}\) on
\(r\ge d\) is at \(r=\max(d,\sqrt{k/(2\alpha)})\) for \(k>0\).
For \(k=0\) it is at \(d\). Accumulate the omitted primitive bounds
through the contraction and orbital coefficients separately for each
requested jet component. For an orbital with computed part
\(\widetilde\psi\) and omission bound \(E\), the density contribution's
absolute error is bounded by
\[
 \big|\,|\psi|^2-|\widetilde\psi|^2\,\big|\le 2|\widetilde\psi|E+E^2 .
\]
Use the corresponding product bounds for the gradient and Hessian.
Compare absolute and relative point errors, topology decisions, and
raw per-atom integration residuals at matched tolerances.

The first implementation step avoids constructing derivative orders
that the point evaluator was never asked to return. It retains the
full Gaussian expansion for the unscreened reference.

The [adjustable scalar-density prototype](../rfwb-spacetime-basin-balance/tools/research/qtaim_density_screen/README.md)
has a tetrahedrane WFX result. At a \(10^{-11}\) contracted-AO budget
it skipped 54.9% of primitive evaluations on 262,156 points, and the
largest absolute density difference was \(2.02\times10^{-11}\)
electrons per bohr³. At \(10^{-14}\) the largest difference was
\(6.74\times10^{-15}\), with 49.0% of primitive evaluations skipped.
The knob is available in the research driver. Extend the study to
derivatives before setting a cutoff for topology or basin integration.
[Tetrahedrane cutoff sweep](../rfwb-spacetime-basin-balance/build/qtaim-density-screen/tetrahedrane_rhf_def2tzvp-sweep.jsonl)

### Multiwfn and critic2 screening controls

| Program | Molecular WFN/WFX screening | Benchmark settings |
| --- | --- | --- |
| AIM | The research prototype bounds the absolute omission error in each contracted AO and propagates it to density. | Budget zero for the full expansion, then sweep the budget. |
| Multiwfn 3.8 | `expcutoff` in `settings.ini` screens the Gaussian exponent argument, \(-\alpha r^2\). The shipped molecular setting is \(-40\). | Pass each settings file with `-set`. Use `expcutoff=1` to disable orbital exponent screening, \(-40\) for stock, and \(\ln(10^{-12})\) for the nominal critic2 threshold. Check that each selected analysis route honors the setting. |
| critic2 1.2.1005 | The source constant `rprim_thres=1d-12` sets each Gaussian's maximum radius \(\sqrt{-\ln(10^{-12})/\alpha}\). It also sets ranges for effective-core density functions. | Pin the stock revision and record its threshold. A cutoff sweep requires separately labeled reference builds. |

[Multiwfn real-space functions](https://web.mit.edu/multiwfn_v3.3.8/Manual_3.3.8.pdf#page=24) ·
[critic2 cutoff constant](https://github.com/aoterodelaroza/critic2/blob/21e0d4451d5db4518b83eb65c75c61c0cf64b076/src/wfn_private%40proc.F90#L170) ·
[critic2 Gaussian ranges](https://github.com/aoterodelaroza/critic2/blob/21e0d4451d5db4518b83eb65c75c61c0cf64b076/src/wfn_private%40proc.F90#L3718-L3756)

A bare exponent cutoff controls only the exponential factor. Match runs
by observed absolute and relative errors in density, gradient and Hessian
on the same Cartesian points. Include bond regions and diffuse tails,
where small absolute errors can have large relative effects. Record which
density components are loaded, including any effective-core density.
Converge the critical-point search and basin quadrature separately with
their controls fixed during each evaluator cutoff sweep.

On the [tetrahedrane WFX fixture](tests/data/tetrahedrane_rhf_def2tzvp.wfx),
Multiwfn 3.8 (2026-01-07) at `expcutoff=-27.63102111592855` and stock
critic2 at `21e0d445` printed identical density and Laplacian at
\((0.72,0.31,0.45)\), \((12,0,0)\), and \((19,0,0)\) bohr. The run
used Multiwfn's main menu option 1 with bohr input and critic2's
`MOLECULE` with a 25 Å border, `LOAD` on the same WFX, and
`UNITS BOHR` with `POINT`. At 12 bohr, the matched density was
\(2.095998831\times10^{-12}\) electrons per bohr³, versus
\(2.095998909\times10^{-12}\) with Multiwfn screening disabled. At
19 bohr, both matched settings gave zero. Multiwfn's stock \(-40\)
gave \(1.098749916\times10^{-29}\), and its disabled setting gave
\(1.097815682\times10^{-29}\). These are point checks on one
all-electron fixture. The topology and basin cutoff sweeps remain open.

The H₂⁺/HD⁺ moving-action study continues in
[flagship-followup](FLAGSHIP_FOLLOWUP.md).
