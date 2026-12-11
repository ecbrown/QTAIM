# AIM graphics in the flagship

Each item connects a scientific definition, a geometric object or an operation on a test input, and a view. Use the same state, geometry, direction, frame, and time for the dyadic and geometric-algebra views. Compare signed components and replayed integrals where the views purport to represent the same observable. For notation and computed support, see the [Bader visual crosswalk](BADER_VISUAL_COVERAGE.md) and [computational inventory](BADER_SYMBOL_COVERAGE.md).

The [H₂⁺ and HD⁺ atlas checklist](DIRAC_MAXWELL_ROADMAP.md#lengyel-graphics-and-spacetime-atlas-for-the-molecular-ions) records the graphics required for the flagship release.

The [1.9.0 cut](FLAGSHIP_CUT.md) pairs the two measured moving surfaces
with a box-basis sensitivity view. The plotted surface is the
electron-marginal zero-flux graph. Use atomic time along the horizontal
axis for the shared clock, and label box occupation as a finite-basis
observable. The geometric-algebra atlas of the complete action is part
of [flagship-followup](FLAGSHIP_FOLLOWUP.md).

## One AIM object across media

Define the AIM object once. Its definition identifies the state and field,
geometry and orientation, physical frame and time, units, and measured
quantities with their numerical coverage. Each medium selects a view of that
object and declares the operation that produces it. An interatomic surface
has intrinsic spatial dimension two. It can be drawn as a curve in a 2D
section, a surface in a volume, or a three-dimensional worldtube in
spacetime. Those views share the object's identity and keep their own
projection and sampling settings.

| If the medium is… | Show the H₂⁺ moving interatomic surface as… |
| --- | --- |
| A computer screen | A selectable meridional section with the archived time, radius, outward normal, and local sweep readout. |
| Paper | Labeled sections at selected archived times, an oriented face, and the signed balance over the stated interval. Use the same data and units as the screen. |
| Video | An ordered sequence on the physical time knots, with a declared playback rate and fixed quantitative scales. Mark interpolated frames. |
| Side-by-side video | Synchronized views with the same displayed physical time and selection for a common-frame comparison. In an observer comparison, identify corresponding events and label each observer's time. |
| A volumetric display | The oriented surface revolved from the axisymmetric section, with any density opacity transfer and clipping settings declared. Keep number and flux measurements bound to the original field and domain. |
| A 2D plane or a 1D profile | A specified section or projection. Label its direction, coordinates, and measured quantity. A projection or line integral has its own units. |
| Plain text | The same named object, the selected coordinates and time, and a readable signed balance with units. |

Verify a shared quantity at the same selected event, face, and field across
the applicable outputs. The browser, TikZ data, and plain text in the
[ion atlas preview](build/flagship-moving-atom/visuals/ion-atlas/index.html)
are generated from the same checked archive. The
[atlas data](build/flagship-moving-atom/visuals/ion-atlas/ion-atlas-data.json)
records its objects and rendering operations.

### Choices for a 2D view of spacetime

Choose the operation before choosing screen, paper, or video. Carry the
axes, frame, held coordinates or integrated measure, and units with the
result. Different reductions answer different questions about the same
object.

| Reduction | What it shows |
| --- | --- |
| Constant-time spatial section | At a chosen \(t\), intersect the surface with a specified plane. Offer axial, transverse, oblique, and translated cuts when the data cover them. An observer can choose their own simultaneity slice. |
| Spacetime section | Keep \((z,ct)\) at specified transverse coordinates, or take a section along a specified path. Follow the crossing events and time caps there. |
| Surface coordinates | Flatten a parameterized piece of the surface to a pair of intrinsic coordinates. Color it by normal flux or traction. Carry the metric or area factor for any integral and label seams and distortion. |
| Projection | Map \((x,y,z,ct)\) to two axes, for example \((z,ct)\). Offer views along the bond axis and across it. Include depth, density, or the hidden-coordinate range when distinct events overlap. |
| Marginal or face integral | Integrate specified variables with the declared measure. A transverse-integrated current gives transport through a section, with units set by that integration. Distinguish signed integral, unsigned magnitude, and maximum. |
| Contours, vectors, and volume rendering | On an available field, choose level sets, signed color, arrows, streamlines, or opacity. Display the value and scale encoded by each channel. A boundary, an isodensity contour, and a streamline have different definitions. |
| Synchronized sections | Step through a family of cuts in physical time, show a filmstrip, play synchronized panels, or overlay selected times with distinguishable marks. Label common time or event correspondence in each panel. |
| Quantitative trace | Follow a selected critical point, surface intersection, or balance term as a function of time. Keep physical \(t\) horizontal for a time series and \(ct\) vertical for a spacetime diagram. |

For the moving H₂⁺ surface, offer at least a constant-time meridional section
and an axial spacetime section. Distinguish boosting those same events from
intersecting the worldtube with a new observer's constant-time plane. Use a
different view for the integrated face balance.

### IAS views on a rectangle or square

Offer both a Cartesian view of the surface and a rectangular map of a selected
quantity on it. Use the same IAS, time, units, orientation, and color scale
when the views appear together.

- **Cartesian view.** With polar angle \(\theta\) from the positive \(z\) axis
  and azimuth \(\phi\) from the positive \(x\) axis, set
  \(u=\cos\theta\) and convert each surface sample to
  \(\mathbf r=r(\sqrt{1-u^2}\cos\phi,\sqrt{1-u^2}\sin\phi,u)\).
  For the ordinary \(xy\) view, keep the first two coordinates. For an
  oblique orthographic view, choose orthonormal horizontal and vertical
  viewing directions \(\mathbf e_X,\mathbf e_Y\) and plot
  \(X=(\mathbf r-\mathbf o)\cdot\mathbf e_X\) and
  \(Y=(\mathbf r-\mathbf o)\cdot\mathbf e_Y\). A perspective camera divides
  both view coordinates by positive camera depth and scales by focal length.
  For a local view centered at a nondegenerate bond critical point, the two
  negative Hessian directions span the IAS tangent plane. Label the camera or
  projection and mask uncovered pixels. Use depth, separate panels, or
  selectable layers when distinct parts of the IAS project to the same point.
- **Rectangular map.** Color a sampled IAS patch \(\mathbf R(a,b)\) by the
  selected value at each surface point. Affinely scale both chart intervals
  to \([0,1]\) for a square while retaining the original labels and units.
  For a saddle centered IAS chart use the outward radial coordinate of the
  saved chart and its azimuth, with a marked periodic seam and a separate
  value at the center where azimuth is undefined. When the IAS is a single
  radial graph over a patch of directions, \((\phi,\cos\theta)\) is also an
  option. It has uniform solid angle per unit chart area. The physical area
  element for any such map is
  \(dA=|\partial_a\mathbf R\times\partial_b\mathbf R|\,da\,db\).
  Use that factor for integrated flux and traction and use multiple patches
  where one chart fails. Store the inverse lookup to the original surface
  and mask points outside the chart coverage.

The Legendre factor \(P_2(\cos\theta)=(3\cos^2\theta-1)/2\) describes an
axisymmetric quadrupolar component of a radial shape or field. Evaluate it
with the original angular coordinate even when the result is displayed on
Cartesian axes or a square grid. Gauss–Legendre quadrature in
\(u=\cos\theta\) integrates against \(du\) for the solid angle measure.
If resampling those nodes for a heat map, label the actual coordinates and
retain the original quadrature weights for integrals.

## Geometry and media

| Form | What the TikZ diagram carries | Web view and fallback |
| --- | --- | --- |
| Rigid point, line, plane, and ideal direction | Labeled point and direction, joined line, and oriented plane patch | Critical-point probes, bond paths, selectable planes, and bounded sections. Provide coordinates and a still. |
| Join, meet, expansion, projection | The input objects and the constructed result, with any right angle marked | Keep a single scene while highlighting inputs and result. Give each association or intersection in text. |
| Rigid motor and plane reflection | Original and transformed shapes, the axis or plane, and the direction of motion | Scrub the transformation or compare the two endpoints. Use the same geometry under the dyadic and algebraic transforms. |
| Conformal flats and rounds | Flat and round point, line, plane, point pair, circle, and sphere with their center, carrier, or normal when needed | Use sampled overlays for depth and picking. Provide a flat vector projection, a labeled section, and the radii or coordinates. |
| Density, derivatives, and spread | A specified slice, contours, and local principal directions, with a scale | Start with a 2D cut. Offer a ray integral or a volume view with its opacity scale and field label. Preserve a readable still and numeric legend. |
| Stationary topology and IAS | Attractors, paths, faces, normals, and the normal density-gradient check | Rotate the surface or change the slice. Give the critical points, curve coordinates and the surface coverage and residual. |
| Current and flux | Draw gradient paths and current lines as separate objects. Mark the outward face and sign. | Offer signed face colors, a current field, and a chart of flux by face. Provide the time, units, and numerical balance in text. |
| Relative energy and momentum transport | Energy-flow arrow, oriented normal, traction, and sweep contribution | Select quantity, face, and component in the same geometry. Keep scale fixed across frames and report the term-by-term ledger. |
| Moving subsystem or puncture | Directed time caps and side faces, inward/outward normals, and labeled cuts | Scrub the actual time knots. Offer section and worldtube views with the same clipping mask. Provide the full MP4, still, and data table. |
| Operators and variations | Input state or domain, infinitesimal direction, output and observable change | Select the input and operation. Show the transformed state next to a scalar or field difference. Give the perturbation, scope, and expected readout. |

Export the data needed to evaluate the chosen view. Use a scalar field, vector samples or coefficients, an oriented mesh or analytic geometry, and the time knots and correspondence as appropriate. Include state hashes, units, frame, selector field, projection, outward sign, and numerical coverage. For a clipped view, record the exact geometry used by the integral. A volume’s optical scale belongs to the view, while the population is computed from the original field and region. Mesh approximations carry their convergence or residual. Use signed scales for signed quantities.

The [AIM geometry plates](build/flagship-moving-atom/visuals/aim-geometry-forms-0d-to-4d.pdf) preserve the overview on page 1 and show the same 16 concepts in 0D through 4D on pages 2–6. They mark forms that have no meaningful representation in the stated dimension and label cuts, projections, and scalar readouts. The [H₂⁺ moving-boundary video](build/flagship-moving-atom/visuals/h2plus-moving-ias.mp4) animates the archived section and plots the whole-interval ledger alongside it. Its still and [replay](build/flagship-moving-atom/h2plus-relaxed/README.md) provide a noninteractive route. [Lengyel’s projective poster](https://projectivegeometricalgebra.org/projgeomalg.pdf) · [Lengyel’s conformal poster](https://projectivegeometricalgebra.org/confgeomalg.pdf)

The [synchronized H₂⁺ video](build/flagship-moving-atom/visuals/h2plus-synchronized-spacetime.mp4) gives all four spatial views one physical clock. The 0D readout traces the surface's axial intersection in time. The 1D panel follows the density along the surface radius. The 2D panel shows a meridional cut. The 3D panel revolves that same axisymmetric surface and projects it from a fixed camera. All frames use the same 65 verified archive times. [Frame still](build/flagship-moving-atom/visuals/h2plus-synchronized-spacetime.png)

The [traction example](build/flagship-moving-atom/visuals/traction-at-a-cut.pdf) draws \(\mathbf T\mathbf n\) on an oriented cut and resolves the arrow into normal and shear parts. The [animated oscillator](build/flagship-moving-atom/visuals/traction-at-a-cut.mp4) then shows an exact state in which axial momentum flux changes sign while particle flux through the cut stays zero. The arrow on the oscillator plot depicts the signed axial momentum component, with its drawn length scaled for visibility. The volume force and half-space balance were checked independently. [Numerical replay check](build/flagship-moving-atom/visuals/traction-at-a-cut-check.json)

A [basis demonstration](build/flagship-moving-atom/visuals/see-the-basis.pdf) compares the signed contributions in a localized Gaussian basis with a single odd symmetry-adapted function. Both expansions represent the same normalized state and give the same nodal plane and density, verified at each displayed sample. A rendered field can reveal a feature of the state. An optional basis overlay can explain how a particular expansion produces it. A calculation that changes with basis truncation calls for a separate convergence view on common coordinates. [Normalization and invariance check](build/flagship-moving-atom/visuals/see-the-basis-check.json)

Plot physical time \(t\) horizontally when showing a position or observable as a function of time. In a spacetime diagram, label vertical \(ct\) and the horizontal spatial coordinate explicitly. A variation parameter or animation scrubber has its own label.

## Real algebra from state to atlas

This is the scientific and visual program for [Wave 7: The Monograph](V180_PLAN.md#wave-7-the-monograph), whose exposition is exclusively in real geometric algebra.

The flagship conjecture is that the Hestenes–Doran–Lasenby real spacetime
formalism and its \(\mathcal G_{\rm chem}\) operator extension can supply
the AIM calculation, with Lengyel's algebra rendering the geometric
results. ECG pairs can supply state and matrix-element data for the
validated models. Their graphic overlays identify the chosen expansion
and retain cross terms whenever they affect the observable. A basis change
can change the overlay while preserving the converged observable.

An arbitrary stress retains its full linear action. In the real Witt
extension take \(p_a p_b+p_b p_a=q^a q^b+q^b q^a=0\) and
\(q^b p_c+p_c q^b=\delta^b_c\). Set
\(B(T)=T^a{}_b(p_aq^b-q^bp_a)/2\). Expanding
\([p_aq^b,p_c]=p_a(\delta^b_c-p_cq^b)-p_cp_aq^b=\delta^b_c p_a\)
gives \([B(T),p_c]=T^a{}_c p_a\). The identity covers all sixteen
coefficients, including the trace and nonsymmetric part. The exact replay
checks every matrix unit on every basis direction. On a moving face it also
checks a nonsymmetric fixture against Lengyel's exterior flux in two frames,
both face orientations, and both source metric signatures.
[Exact replay](build/flagship-moving-atom/visuals/lengyel-spacetime-check.json)

The remaining test is end-to-end. Derive and evaluate each physical term in
the declared H₂⁺ and HD⁺ actions, then reproduce the measured signed balance
and its error bounds through the real operator and graphics pipeline. Keep
the dyadic results as independent comparisons through that test. Published
relativistic ECG calculations supply a kinetic-balance reference for selected
no-pair models. [Kinetic balance for explicitly correlated functions](https://arxiv.org/abs/1507.08556)

## Projective spacetime

The [Lengyel spacetime plates](build/flagship-moving-atom/visuals/lengyel-spacetime-bridge.pdf)
draw a moving surface, its two time caps, the signed momentum contributions at a sampled point,
and the distinction between a density-defined spatial surface and a surface carrying zero current.
The electromagnetic plate uses equal stress-energy tensors with opposite signed
\(\mathbf E\cdot\mathbf B\). The graphics can keep the same traction arrows and show the two
orientations separately.

Lengyel views use the East Coast spacetime signature \((-+++)\), with
the fifth projective basis direction null. Display \((ct,x,y,z)\) in
that order when showing the metric. The archived dyadic and operator
calculations specify their source signature. Use the verified even
algebra and oriented-face maps when converting their results.
[Lengyel’s spacetime metric](https://terathon.com/blog/relativistic-quaternions.html)

Use real blades and real coefficients for the rendered operators. A rotation
uses a real unit spatial bivector \(B\) with \(B^2=-1\) in
\(\cos(\theta/2)+B\sin(\theta/2)\) under its declared orientation.
A unit time–space boost bivector squares to \(+1\) and uses hyperbolic
functions. An archived quantum phase can be stored as two real components.
Its phase operation must reproduce \(I(a,b)=(-b,a)\) and preserve the
archived current and stress when translated into the real algebra.

For Doran and Lasenby's West Coast source, the real map on an even multivector is
\(C(A_{2k})=(-1)^k A'_{2k}\). Use ordinary coordinate identification for physical
vectors. For example, \(\psi\gamma_0\widetilde\psi\) and
\(C(\psi)e_0\widetilde{C(\psi)}\) have the same four coordinates. To convert
a mapped even rotor \(R'\) to Lengyel's native motion operator, use
\(\operatorname{Comp}(gR')\), with \(g\) applied blade by blade to the physical sector.
The mapped rotor under ordinary multiplication has action \(\Lambda\). Metric conjugation gives
\(g\Lambda g=\Lambda^{-\mathsf T}\). Complement conjugates the exterior lift
of the inverse transpose back to the exterior lift of \(\Lambda\), since \(\det\Lambda=1\).
The homogeneous coordinate is fixed by the linear map. A native translation then sends the
weight-one event to its translated event and fixes weight-zero tangents.

For a face \(W=U_1\wedge U_2\wedge U_3\wedge P\), extract the signed top-grade
coefficient of \(J\wedge W\). The same operation applied to every tensor row gives the
directed momentum and energy fluxes. The spatial dyadic, the physical spacetime variables,
and the Witt or operator coefficients can share the face geometry. The single projective
multivector has 32 real components. The larger \(\mathcal G_{
m chem}\) operator algebra
can instead supply the coefficients before the expectation value.

The [exact Python replay](build/flagship-moving-atom/visuals/replay_lengyel_spacetime.py)
checks all 64 ordered even basis products, current coordinates, boost covariance,
orientation reversal, a noncommuting coefficient example, and the stress comparison
for the two electromagnetic fields. It reconstructs tangents from the face geometry in
the [copied source archive](build/flagship-moving-atom/visuals/lengyel-cavity-source.json)
and compares 100 stress-flux components.
The [Wolfram replay](build/flagship-moving-atom/visuals/replay_lengyel_native.wls)
uses [Lengyel's pinned package](https://github.com/EricLengyel/Geometric-Algebra/blob/473a8010f4cd539ddc95640510e940096ef08531/Packages/SpacetimeAlgebra.wl)
to check all 32 exterior blades under a composed boost, rotation and translation, and
reprojects the same 100 components. Run from the visuals directory.

```sh
python replay_lengyel_spacetime.py
LENGYEL_SPACETIME_PACKAGE=/absolute/path/to/SpacetimeAlgebra.wl \
  WolframKernel -noprompt -script "$PWD/replay_lengyel_native.wls"
lualatex -halt-on-error lengyel-spacetime-bridge.tex
```

[Exact replay results](build/flagship-moving-atom/visuals/lengyel-spacetime-check.json) ·
[Native replay results](build/flagship-moving-atom/visuals/lengyel-spacetime-native-check.json) ·
[Doran and Lasenby, §§5.1, 5.3, 8.2](../rfwb/bibliography/Doran_Lasenby_2003_GeometricAlgebraForPhysicists.pdf) ·
[Lengyel, Relativistic Quaternions](https://terathon.com/blog/relativistic-quaternions.html)

The [isotope surface plate](build/flagship-moving-atom/visuals/isotope-wall-support.pdf)
plots the actual nuclear separations sampled by the H₂⁺ symmetry plane and the HD⁺
proton face on a common spectator sphere. The ordinate ranges are labeled separately
so the near-contact H₂⁺ band and the HD⁺ band near half a bohr can both be read.
[Matched-domain calculation](DIRAC_MAXWELL_ROADMAP.md#matched-domain-check-of-the-hd-rare-configurations)

The [HD⁺ tail figure](build/flagship-moving-atom/visuals/hd-tail-amplitudes.pdf)
compares four basis sizes on the same nuclear shells. It shows where the energy has
settled while the amplitude relevant to the proton's face still changes by orders
of magnitude. [Numerical shell audit](DIRAC_MAXWELL_ROADMAP.md#separate-the-boundary-data-from-the-inner-radial-calculation)

The [ECG teaching plates](build/flagship-moving-atom/visuals/ecg-correlation.pdf)
show how a cross term tilts the Gaussian, how completing the square gives a marginal,
and how classical trajectories enter the quantum Hamiltonian without adding quantum
coordinates. The scaling example counts the electrons and quantum nuclei in a
published all-particle benchmark. The bifluoride plate shows schematic proton
slices, fluorine worldlines and the signed flux through a moving dividing surface.

## Extensions to Bader’s printed notation

The printed symbols, their meanings, and their alias rows stay in the [Bader crosswalk](BADER_VISUAL_COVERAGE.md). Reuse \(j\), \(n\), \(\sigma\), \(\Omega\), and the regional and total observables when the original definitions apply. Qualify sector, order, and integration domain whenever they change the meaning.

| Extension | Definition or role | Graphics primitive |
| --- | --- | --- |
| \(J_e^\mu,\ \Gamma_e=J_e^0\) | Electron-sector Dirac current and its nonnegative density component in the declared frame | Density opacity and spatial-current arrows. On a time cut, report components and units together. |
| \(\Gamma_{\rm MC}=\sum_s(m_e/m_s)\rho_s^{(1)}\) | Nonrelativistic mass-weighted sum of species marginals | Linked per-species slices and combined density, with the chosen IAS shown once. |
| \(v_n\) | Normal velocity of the moving face | Normal sweep arrow. Where a balance uses \(j_n-\rho v_n\), render both directed contributions with a shared scale. |
| \(\nu_\mu\) | Spacetime conormal with the stated metric and direction | Oriented face glyph in a spacetime section and component readout. |
| \(\Omega(t),\ \partial\Omega(t)\) | Time-dependent spatial region and boundary | Clipped region, moving mesh, and the two oriented caps with the intervening worldtube. |
| \(\Gamma_{st}^{(2)},\,\Gamma_{epp}^{(3)},\,\Gamma_{eHD}^{(3)}\) | Species- and order-labeled reduced density matrices | Fixed-argument or conditional sections with explicit particle selectors and a separate 3D marginal view. |
| \(\mathcal L_{\rm chem},\,\mathcal G_{\rm chem}\) | Chemical action density and the corresponding geometric-algebra representation in the declared model | Shared geometry and a toggled formula plus term-resolved data. Display evidence for equality of the regional action or directed flux at a common boundary. |
| \(\Gamma_i^\mu\) | Proposed polymomentum flux-traction matrix in the conventions | Research view selecting a field component and an oriented spacetime face. Record the scope before assigning numerical arrows. |

For graphics, the rigid and conformal algebras supply object and transformation primitives. For physical balances, the spacetime and Witt representations use the conventions of the chemical action. For example, an oriented current diagram can read either the component contraction \(J^\mu\nu_\mu\) with its measure or the directed current form \(\iota_J\epsilon\) on the corresponding oriented worldtube element. The renderer takes that element’s coordinates and orientation from the same source in both views.

## Show an operator in action

For the virial example, use the Hermitian dilation generator
\[
 \hat D=\tfrac12(\hat{\mathbf r}\cdot\hat{\mathbf p}+
                \hat{\mathbf p}\cdot\hat{\mathbf r}).
\]
For the hydrogen \(1s\) state, \(e^{-i\lambda\hat D/\hbar}\) produces
\(\psi_\lambda(\mathbf r)=e^{-3\lambda/2}\psi_0(e^{-\lambda}\mathbf r)\).
Positive \(\lambda\) expands the density and preserves its total population. Show the expanded spatial contours, then plot \(T(\lambda)=e^{-2\lambda}/2\), \(V(\lambda)=-e^{-\lambda}\), and \(E(\lambda)=T(\lambda)+V(\lambda)\) in atomic units. The kinetic and potential slopes cancel at \(\lambda=0\). On a fixed ball the population decreases as the density expands. On a co-expanding ball the moving boundary restores exactly that population. Put the regional bulk and boundary variations on a separate ledger from the global energy slopes.
[Virial demonstration in TikZ](build/flagship-moving-atom/visuals/virial-in-action.pdf) · [Independent radial quadrature](build/flagship-moving-atom/visuals/virial-in-action-check.json)

## Show a subsystem variation in 0D through 4D

Specify the reference state \(\Psi\), a variation \(\eta\) of the state, the reference region \(\Omega\), and a smooth spatial displacement \(w\) of its boundary. A variation can use either or both inputs. Write \(\Psi_\varepsilon=\Psi+\varepsilon\eta+O(\varepsilon^2)\) and \(T_\varepsilon(\mathbf r)=\mathbf r+\varepsilon w(\mathbf r)+O(\varepsilon^2)\), so that \(\Omega_\varepsilon=T_\varepsilon(\Omega)\). The variation parameter \(\varepsilon\) here labels this operation. A physical time sequence uses a separate \(t\).

Pull the perturbed volume integral back onto \(\Omega\). Differentiating its field and Jacobian gives
\[
 \left.\frac{d}{d\varepsilon}\int_{\Omega_\varepsilon} f_\varepsilon\,dV\right|_0
 =\int_\Omega(\delta f+w\!\cdot\!\nabla f+f\nabla\!\cdot w)\,dV.
\]
The last two terms give \(\nabla\cdot(fw)\) by the product rule. The divergence theorem turns their integral into \(\int_{\partial\Omega}f\,w\cdot n\,dS\). This supplies a bulk change and a directed boundary change for the same diagram.

| View | What it shows |
| --- | --- |
| 0D | A point sample or a scalar readout such as \(N(\Omega)\), \(\delta N\), or a first-variation residual. |
| 1D | A line probe, the response along a normal, or an observable trace in the variation parameter. |
| 2D | A labeled section with the reference and perturbed interface, signed \(\delta f\), and the in-plane component of the displacement. |
| 3D | Both surfaces, directed \(w\cdot n\), a difference field inside the basin, and an inspectable slice through the volume. |
| 4D | A physical spacetime worldtube shown through sections or projection with the time caps and side flux. For a family of physical evolutions, select \(\varepsilon\) in a separate control. |

Report the class of allowed variations and the conditions at the boundary with each result. For higher variations, show the measured coefficients or one-sided derivatives where the selected class allows them. A smooth first-order display does not establish a higher-order stationarity claim.
