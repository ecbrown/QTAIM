# flagship-followup

The flagship cut freezes the H₂⁺ and HD⁺ pilot with a four-component Dirac
electron, nonrelativistic quantum nuclear separation, and one reciprocal
quantized transverse mode. Its measured AIM region, contributions to the
balance, and numerical checks are preserved with the replay.

## Complete the action on the moving subsystem

- [ ] Compare the electron-marginal wall with the mass-weighted MC-QTAIM
  wall on matched multicomponent states. Pair that with a nonrelativistic
  electronic control and a clamped-nucleus relativistic control under the
  same pulse. Report changes in the geometry, cap populations and each
  signed flux so the relativistic, nuclear and wall-selector effects can
  be compared separately.
- [ ] Resolve nuclear separation over the dissociation range. Refine spatial
  spacing and extent independently, then add rotations, exchange sectors and
  center-of-mass recoil.
- [ ] Resolve the continuum down to the relevant thresholds and separate
  H + D⁺, H⁺ + D, and three-body ionization using flux and independent
  asymptotic channel projections. Include H₂⁺ exchange and a nonrelativistic
  reference in the same pulse and Hamiltonian limit.
- [ ] Extend the reciprocal electromagnetic calculation to converged
  transverse modes and the longitudinal field. Carry projected mode sources,
  finite-mass nuclear stress, and field and matter interaction terms on the
  very same states and moving AIM surface.
- [ ] Report raw charge, energy, and momentum remainders with explicit bounds
  on time propagation, surface, spatial operators, and basis truncation.
  Give the regional stress in tensor and geometric-algebra form.
- [ ] Extend the executable replay, archive the converged trajectories and
  channel estimators, and update the Lengyel spacetime atlas and reviewed
  public editions.

The [1.9.0 pilot report](FLAGSHIP_CUT.md) gives the frozen baseline.

## Follow electronic states through relativistic dissociation

- [ ] Use the fixed-nucleus H₂⁺ and HD⁺ electronic results as one-electron
  controls. Establish a multiroot benchmark on LiH by stretching through the
  published ionic–covalent avoided crossing to the separated fragments.
  Reproduce its nonrelativistic state character and energy ordering before
  comparing matched spin-free, X2C with spin–orbit, and four-component
  Dirac–Coulomb calculations. [LiH benchmark](https://doi.org/10.1038/s41467-026-73527-w)
- [ ] Select the relevant states and follow their identities by wavefunction
  overlaps and fragment character, with a subspace comparison near
  degeneracies. Export an explicitly labeled state-specific electronic
  1-RDM and evaluate \(J_I^0=J_{I,L}^0+J_{I,S}^0\) for every four-component
  root \(I\). Preserve the ensemble as a separate control. Keep
  expectation-value densities and response-relaxed densities distinct.
- [ ] Report each root's energy, critical points and Hessian signatures,
  interatomic surface and zero-flux residual, atomic electron populations,
  and the character of the separated fragments. Refine geometry sampling,
  active space, basis, and basin accuracy around the crossing. Record the
  X2C density operator and use its picture-change correction where available.
- [ ] Extend the same protocol to a heavy diatomic whose separated-atom
  multiplets provide a documented spin–orbit benchmark. Screen AuH first
  for a tractable manifold and relevant competing channels. Compare fragment
  splittings and thresholds with independent references before claiming
  a relativistic change in channel assignment. Existing work supplies
  relativistic basin and heavy-atom comparison points.
  [Relativistic basin definition](https://doi.org/10.1063/5.0268552) ·
  [Heavy-atom AIM benchmarks](https://doi.org/10.1002/jcc.70538)
- [ ] Archive one replayable gallery that aligns the potential curves, root
  identity, basin populations, and IAS snapshots at the same geometries.
  Label separation \(R\) as a geometry coordinate. Time-dependent transfer
  and flux require a propagated state and the moving-boundary balance above.

## Synthetic X₂–X₅ controls for terms added to the BO model

Use fixed geometries and one adjustable term at a time to teach and test
\(G(\lambda)=G_{\rm BO}+\lambda G_2\). Solve the same model at each
\(\lambda\). Record the state, density, critical points, basin surfaces and
populations. For a force supplied by the model, carry its source in the
momentum balance. In the Lengyel graphics, align the critical-point and
surface views at common values of \(\lambda\). Use physical time for
frames from a propagated state.

| Model | Change to isolate |
| --- | --- |
| X₂ | Move one zero-flux plane. For the solved one-electron double well, a force of 0.04 a.u. along \(+z\) moves the plane from 0 to \(-0.335\) bohr and changes the right-basin population from 0.500 to 0.776 electrons. |
| X₃ | Break equivalence of two bonds and follow the central basin. |
| X₄ | Compare a planar ring with a distorted geometry, or use a tetrahedral cage as the one-cage control. |
| X₅ | Merge two cage critical points and their intervening ring critical point at fixed trigonal-bipyramidal geometry. |

In the X₅ teaching density, put three unit-weight isotropic Gaussians
on an equilateral triangle of circumradius 1 bohr in \(z=0\). Put
two Gaussians of common weight \(w\) at \(z=\pm h\), where \(h=1.15\)
bohr. Set all exponents to \(\alpha=8\) bohr⁻² and normalize the sum
to one electron. On the symmetry axis, \(w=0.70\) gives two cage
critical points at \(z=\pm0.08438\) bohr and a ring critical point
at the origin. At \(w=1.30\) the origin is a single cage critical
point. The axial Hessian eigenvalue vanishes at
\[
w_* = \frac{3e^{\alpha(h^2-R^2)}}{2(2\alpha h^2-1)}
      = 0.98192992,\qquad R=1\ \mathrm{bohr}.
\]
Both transverse curvatures and the axial quartic coefficient are
positive there. This result follows from the analytic Gaussian
density and its Hessian along the axis. A global three-dimensional
critical-point inventory and a physical perturbation producing the
same transition remain open.

- [ ] Reproduce a published relativistic topology change at matched
  geometry and converged density resolution. Then test whether an
  independently specified term in the moving-subsystem model predicts
  a transition and a measurable change in subsystem transfer, with
  uncertainty and separate nuclear and relativistic controls.
  Bader and coauthors established molecular topology bifurcations.
  Anderson and coauthors found relativistically induced bond paths in a
  gold–benzenedithiol complex. [Bader et al.](https://doi.org/10.1002/ijch.198000003)
  · [Anderson et al.](https://doi.org/10.1002/chem.201804464)
