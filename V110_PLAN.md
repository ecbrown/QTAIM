# AIM 1.10.0

The 1.10.0 branch starts at the signed 1.9.0 cut, commit 9149f08.
Its first release target is reliable analysis of ordinary molecular WFN
and WFX files, with the same numerical contract for the library, the
Wolfram stacks, and the viewer.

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

The H₂⁺/HD⁺ moving-action study continues in
[flagship-followup](FLAGSHIP_FOLLOWUP.md).
