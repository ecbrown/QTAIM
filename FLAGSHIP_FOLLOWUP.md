# flagship-followup

The flagship cut freezes the H₂⁺ and HD⁺ pilot with a four-component Dirac
electron, nonrelativistic quantum nuclear separation, and one reciprocal
quantized transverse mode. Its measured AIM region, contributions to the
balance, and numerical checks are preserved with the replay.

## Complete the action on the moving subsystem

- [ ] Compare the electron-marginal surface with the mass-weighted MC-QTAIM
  surface on matched multicomponent states. Pair that with a nonrelativistic
  electronic control and a clamped-nucleus relativistic control under the
  same pulse. Report changes in the geometry, cap populations and each
  signed flux so the relativistic, nuclear and surface-selector effects can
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

## Synthetic geometry controls for terms added to the BO model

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
| X₆ | Use an octahedron to make all three central curvatures vanish together. Track the six attractors, twelve bond-type saddles, eight ring-type saddles and central cage that resolve beyond that threshold. |
| X₇ | Use a pentagonal bipyramid to get a fifth-order equatorial saddle. Follow its five ring-type saddles as their orientation changes by 36 degrees across the threshold. |
| X₈ | Separate the three symmetry-breaking directions in a Gaussian cube. Split one direction at a time to obtain 1, 3, 9 and 27 stationary points. |
| X₁₂ and X₂₀ | Compare dual icosahedral and dodecahedral shells. The sampled class counts are \((12,30,20,1)\) and \((20,30,12,1)\). |
| X₁₃ | Insert a central attractor in the icosahedral shell. Twelve radial bond paths connect it to the outer attractors, and the single cage resolves into 20 cage critical points. |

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

In the X₆ control, place six equal Gaussians at the octahedral vertices
\(\pm R\hat{\mathbf e}_i\) and vary \(a=\alpha R^2\) at fixed \(R\).
The central Hessian divided by the central density is
\(2\alpha(2a/3-1)I\), so it vanishes at \(a=3/2\).
Writing \(x_i\) for spatial coordinates, the first nonzero correction
to \(\rho/\rho(0)\) at the threshold is
\(-\alpha^2\sum_{i<j}x_i^2x_j^2\). This quartic vanishes on the
coordinate axes, where the leading correction is
\(-\alpha^3 x_i^6/15\). This is a different degeneracy from the
one with a single soft direction in the X₅ model.

At a critical point all nonzero coordinates have equal absolute
value because \(\sinh(y)/y\) strictly increases with positive \(y\).
For \(m\) nonzero coordinates, put \(s=2a|x_i|/R\). The stationary
equation is
\[
(3-m)+m\cosh s-2a\frac{\sinh s}{s}=0.
\]
Its constant term is \(3-2a\), and its coefficient of \(s^{2k}\)
is \((m-2a/(2k+1))/(2k)!\) for \(k\ge1\). For \(0<a\le3/2\)
there are no positive roots. For \(3/2<a<5/2\), each \(m=1,2,3\)
gives exactly one positive root. The positive-power part increases
strictly when all nonconstant coefficients are positive. For \(m=1\),
divide by \(s^2\) to get a negative inverse-square term, a constant,
and positive increasing powers. The sign patterns of the Hessian
give the three off-centre classes in the table, with multiplicities
\(6,12,8\). The central point becomes a cage after the threshold.
These are critical points of a synthetic density at fixed centres.

For X₇, place five equal Gaussians at the vertices of a regular pentagon
of circumradius 1 bohr and a Gaussian of weight \(w\) at each of
\(z=\pm1\) bohr. Set the common exponent to 2 bohr⁻². At \(w=5/2\)
the normalized central Hessian has eigenvalues \((0,0,4)\) in
bohr⁻². In the equatorial plane both the quadratic and quartic
terms vanish. The leading change in \(\rho/\rho(0)\) there is
\((4/15)r^5\cos(5\theta)\) in atomic units. It has five uphill
and five downhill sectors. The gradient winds four times clockwise
on a positive loop, giving local degree \(-4\). At \(w=2.499\)
the centre is a cage and the five nearby ring-type saddles lie
between the pentagon vertices, \(0.08023\) bohr from the axis.
At \(w=2.501\) the centre is bond-type and the five ring-type
saddles lie toward the vertices, \(0.09012\) bohr from the axis.
The angular change is 36 degrees. The counts here describe the
verified neighbourhood of the central point.

The X₈ Gaussian model at \((\pm R,\pm R,\pm R)\) factors into
three independent one-dimensional sums. With independent
Cartesian exponents \(\alpha_i\), each derivative vanishes at
\(x_i=R\tanh(2\alpha_iR x_i)\). Each factor goes from one to
three stationary points as \(\alpha_iR^2\) passes \(1/2\). The
three-dimensional counts multiply. Once all three have split,
the class counts are \((8,12,6,1)\).

For X₁₃, put twelve unit-weight Gaussians on the vertices of a
regular icosahedron with circumradius 1 bohr. Add a weight-\(w\)
Gaussian at the origin. Set the common exponent to 5 bohr⁻².
The central Hessian changes sign at
\(w_*=12e^{-5}(10/3-1)=0.18866252\). At \(0.96w_*\) the
sampled counts are \((12,30,20,1)\), and at \(1.04w_*\) they
are \((13,42,50,20)\). The central attractor connects to the
twelve outer attractors along symmetry axes. Gradient signs
were checked on both halves of each path. The 20 cage points
were matched to the 20 triangular face directions. The
additional connectivity is a property of this synthetic
density family.

- [ ] Reproduce a published relativistic topology change at matched
  geometry and converged density resolution. Then test whether an
  independently specified term in the moving-subsystem model predicts
  a transition and a measurable change in subsystem transfer, with
  uncertainty and separate nuclear and relativistic controls.
  Bader and coauthors established molecular topology bifurcations.
  Anderson and coauthors found relativistically induced bond paths in a
  gold–benzenedithiol complex. [Bader et al.](https://doi.org/10.1002/ijch.198000003)
  · [Anderson et al.](https://doi.org/10.1002/chem.201804464)
