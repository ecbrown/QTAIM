# Visual coverage of Bader’s List of Symbols

The 162 rows follow the printed order and alias groupings in the [computational inventory](BADER_SYMBOL_COVERAGE.md). Each row names a view or an operator demonstration. This is a design map. Implementation and numerical verification are recorded in the computational inventory and research benchmarks.

The [graphics map](AIM_GRAPHICS_MAP.md) contains the notation extensions, rendering conventions, and dyadic and geometric-algebra correspondence.

## Coordinates

| Symbol | Printed role | Visual representation |
| --- | --- | --- |
| `r` | Spatial evaluation point | Cursor and coordinate ruler in the chosen molecular frame |
| `r_c` | Located density critical point | Point marker at the certified location with a Hessian glyph |
| `x` | Joint coordinates including electron spin labels | Linked particle-coordinate slices with a spin selector |
| `r_j` | Spatial coordinate assigned to electron `j` | Select particle j and display its coordinate marker in a stated conditional slice |
| `r_Ω` | Point relative to a chosen nuclear origin | Atom-centered origin and displacement arrow to the point |
| `dτ` | One-electron volume measure | Small volume cell with its Jacobian and units |
| `∇` | Spatial derivative operator on the density field | Apply the derivative to a field and display directional arrows |
| `R^Q` | Space of nuclear geometries | Geometry-coordinate sweep or a two-coordinate section of the configuration space |
| `X` | One molecular geometry | Jointly move and label the nuclei in a selectable molecular geometry |
| `X_α` | Position of nucleus `α` | Nuclear marker with an index and coordinate readout |
| `X_c` | Geometry-space catastrophe location | Mark the topology event on a geometry sweep and show the before and after fields |
| `X_b` | Geometry-space bifurcation location | Trace the two branches and mark where they split |
| `∇_X` | Derivative with respect to nuclear geometry | Variation arrows in geometry space and the induced derivative of a chosen observable |
| `∫dτ′` | Marginalization over the other electrons | Animate a slice turning into a marginal by integrating out the indicated coordinates |
| `∮dS(Ω,r)` | Integral over an atomic boundary | Oriented surface patches with signed quadrature contributions and a running integral |

## Vectors and dyadics

| Symbol | Printed role | Visual representation |
| --- | --- | --- |
| `i, j, k` | Cartesian basis directions | Axis triad with the units and handedness of the model frame |
| `A` | A three-component vector | Arrow anchored at the field sample with scale and components |
| `A·B` | Vector inner product | Project one arrow onto the other and show the signed scalar |
| `A×B` | Vector cross product | Oriented parallelogram and its right-hand normal |
| `AB` | Rank-two dyadic | Show the map taking a test arrow to a second arrow and offer a matrix view |

## Charge density and related quantities

| Symbol | Printed role | Visual representation |
| --- | --- | --- |
| `ρ(r;X), ρ(r)` | Electron density, with geometry explicit or implicit | Density slice, iso-levels or optical depth with an independent geometry selector |
| `ρ_b` | Density at a bond critical point | Bond critical point marker with its density readout |
| `ρ_r` | Density at a ring critical point | Ring critical point marker with its density readout |
| `ρ^α(r)` | Alpha-spin density | Spin-up density slice or volume with spin channel labeled |
| `∇ρ(r)` | Density gradient | Gradient arrows and gradient-ascent streamlines on labeled sections |
| `s` | Parameter along a density-gradient path | Arclength or path parameter cursor on the traced curve |
| `n(r)` | Unit normal to a surface | Outward normal glyph and directed tangent patch |
| `λ_i` | Hessian eigenvalue at a critical point | Signed principal-curvature bars at the critical point |
| `u_i` | Hessian eigenvector at a critical point | Principal directions through the critical point with eigenvector sign convention |
| `σ` | Critical-point signature | Triplet of Hessian signs beside the critical point |
| `ω` | Critical-point rank | Count nonzero curvatures with stated numerical tolerance |
| `ε` | Ellipticity at a bond point | Cross-section ellipse with the two transverse curvatures and scalar ellipticity |
| `∇²ρ(r)` | Density Laplacian | Signed Laplacian slice with its zero contour |
| `α_b` | Angle associated with a bond path | Arc between bond-path tangents at the specified location |
| `α_e` | Angle from the nuclear geometry | Arc between nuclear-position vectors at the vertex |
| `R_b` | Bond-path length | Highlight the traced path and accumulate length along it |
| `R_e` | Equilibrium internuclear distance | Ruler between the equilibrium positions on an energy-versus-separation plot |
| `n` | Bond order | Bond annotation with the named order convention and a numerical readout |
| `Ψ(x,t)`, `Ψ(x,X,t)` | Time-dependent many-electron state, with nuclear geometry explicit when needed. | Time-scrub a chosen marginal or slice and show phase where meaningful |
| `ψ(x)`, `ψ(x;X)` | Stationary many-electron state, optionally parameterized by geometry. | Show stationary marginal, slice or signed amplitude with the conditioning declared |

## Functionals

| Symbol | Printed role | Visual representation |
| --- | --- | --- |
| `𝓕[Ψ]` | Schrödinger energy functional | Energy versus a specified trial-state direction with the local slope marked |
| `𝓖[Ψ]` | Normalization-constrained Schrödinger energy functional | Plot energy and the normalization constraint under the same state variation |
| `𝓔[Ψ]` | Energy functional for a stationary state | Compare energy around the stationary input and mark the tangent |
| `𝓖[Ψ, Ω]` | Constrained atomic functional | Atomic functional trace with normalization and boundary terms displayed |
| `𝓔[Ψ, Ω]` | Stationary-state energy assigned to an atom | Basin energy trace under a declared state and basin variation |
| `𝓗[Ψ, Ω]` | Hamiltonian energy assigned to an atom | Regional Hamiltonian term stack and its response to a chosen perturbation |
| `𝓦₁₂[Ψ]` | Time-integrated action | Accumulate the Lagrange integral across a time interval with endpoints marked |
| `𝓛[Ψ,t]` | Time-dependent Lagrange integral | Plot the instantaneous integrated Lagrange quantity against time |
| `𝓗[Ψ]` | Hamiltonian energy integral | Plot the integrated Hamiltonian quantity and its separate terms |
| `𝓦₁₂[Ψ, Ω]` | Atomic action | Worldtube cut with the cap, lateral surface and regional action ledger |
| `𝓛[Ψ, Ω, t]` | Time-dependent atomic Lagrange integral | Time trace of integrated Lagrangian from the selected atomic region |
| `𝓦₁₂[Ψ, A, φ]` | Action with external electromagnetic fields | Time-integrated action with separate field controls and their contribution |
| `𝓛[Ψ, A, φ, t]` | Time-dependent Lagrange integral with external fields | Trace the field-dependent Lagrange integral while varying one field input |

## Operators

| Symbol | Printed role | Visual representation |
| --- | --- | --- |
| `Ŵ₁₂` | Action-integral operator | Show a trial history and the corresponding action or action matrix element |
| `Ĺ[t]` | Time-dependent Lagrange-function operator | Select a state, apply the operator and show the specified time slice or matrix element |
| `q̂` | Generalized-coordinate operator | Highlight the chosen coordinate and show its action on the state |
| `r̂` | Electronic position operator | Show Cartesian position multiplying the state and its resulting moments |
| `p̂` | Momentum operator | Compare a selected component acting in position and momentum representations |
| `π̂` | Momentum with magnetic vector potential | Show the response to gauge-covariant momentum along a chosen direction |
| `F̂(t)` | Generator of an infinitesimal unitary change | Animate a small unitary change of the state and plot its tangent at the origin |
| `Ĥ` | Hamiltonian operator | Show H acting on the state and expose the eigenstate residual or matrix element |
| `Ĥₑ` | Electronic Hamiltonian | Display electronic H acting at fixed declared nuclear geometry |
| `F̂κ` | Force operator for particle κ | Arrow for the force expectation on particle κ with a component breakdown |
| `T̂` | Electronic kinetic-energy operator | Apply the kinetic differential operator and compare its energy matrix element |
| `T̂π` | Kinetic-energy operator in a magnetic field | Compare a gauge-covariant kinetic expectation as the physical field changes |
| `Û` | Unitary transformation operator | Show a state before and after the unitary map with a norm check |
| `V̂` | Potential-energy operator | Show the potential acting on a state and the corresponding expectation |
| `V̂ₑₙ` | Electron–nuclear potential operator | Link electron–nucleus pairs with a potential scale and plot the action on a slice |
| `V̂ₑₑ` | Electron–electron potential operator | Link electron–electron pairs with a separation control and a pair-conditioned view |
| `V̂ₙₙ` | Nuclear–nuclear potential operator | Link nuclear pairs with an energy-versus-separation curve |

## Classical mechanics

| Symbol | Printed role | Visual representation |
| --- | --- | --- |
| `q` | Position coordinate | Mark the selected configuration coordinate on a trajectory |
| `q̇` | Velocity associated with a coordinate | Velocity arrow and signed component trace on that trajectory |
| `p` | Momentum coordinate | Plot canonical momentum against its conjugate coordinate |
| `W₁₂` | Action accumulated between two configurations | Highlight trajectory endpoints and accumulate action over the displayed path |
| `L(q,q̇,t)` | Classical Lagrangian as a function of configuration, velocity, and time | Show the Lagrangian along the trajectory and separate its model terms |
| `H(p,q,t)` | Classical Hamiltonian as a function of momentum, configuration, and time | Display energy contours in a selected phase-plane slice |
| `G(p,q)` | Generator of an infinitesimal canonical transformation | Animate the phase-space displacement induced by the named generator |
| `{F,G}` | Poisson bracket of two classical functions | Plot the signed rate generated by the bracket along a selected flow |

## Property and energy densities

| Symbol | Printed role | Visual representation |
| --- | --- | --- |
| `α(r)` | polarizability density | Signed spatial response slice with field direction labeled |
| `Γ⁽¹⁾(r,r′)` | first-order density matrix | Fix one argument or show a two-coordinate slice with amplitude and phase |
| `Γ⁽²⁾(r₁,r₂)` | diagonal element of the second-order density matrix | Fix one particle and plot the conditional diagonal pair field |
| `ρ(r₁,r₂)` | pair density | Particle-pair selector with a conditional spatial map and normalization |
| `E_e(r)` | electronic energy density | Signed local electronic-energy slice using the stated partition convention |
| `F(r)` | Ehrenfest force density | Force-density glyphs and a magnitude slice with a regional integral |
| `G(r)` | kinetic-energy density | Kinetic-energy density slice or volume using Bader’s G convention |
| `G_⊥(r_c)` | component perpendicular to the bond path at `r_c` | Transverse kinetic contribution in the local bond tangent frame |
| `G_∥(r_c)` | component parallel to the bond path at `r_c` | Longitudinal kinetic contribution along the local bond tangent |
| `j(r)` | vector current density | Current arrows and instantaneous streamlines with a signed flux readout |
| `δ_ψ j(r)` | infinitesimal current change from variation in `ψ` | Difference-current glyphs for the specified state variation |
| `j_G(r)` | current density for generator `G` | Select the generator and draw its induced current arrows |
| `j_B(r)` | current density in a magnetic field | Current arrows over the same slice as the declared magnetic field |
| `J_F(r)` | current density for property `F` | Property-current glyphs with the property and sign convention labeled |
| `J_F^d(r)` | diamagnetic current density for property `F` | Isolate the diamagnetic part in a matched current comparison |
| `K(r)` | kinetic-energy density | Kinetic-energy density slice with a matched G and K comparison |
| `ℒ(Ψ,∇Ψ,Ψ̇,t)` | many-particle Lagrange density | Configuration-space slice with fixed spectator coordinates and time |
| `ℒ⁰(r,t)` | Lagrange density at the point of variation | Local Lagrange-density value and change at the point where the state is varied |
| `m(r)` | magnetization density | Magnetization arrows with a component scale |
| `ρ_A(r)` | density for property `A` | Scalar or vector property field with the chosen A labeled |
| `σ(r)` | quantum-mechanical stress tensor | Principal-stress glyph and face traction on a chosen oriented patch |
| `Tr σ(r)` | trace of the stress tensor | Signed scalar trace on the same cut as the tensor glyphs |
| `v(r)` | virial density | Signed virial-density slice and its volume integral |

## Atomic properties

| Symbol | Printed role | Visual representation |
| --- | --- | --- |
| `α_b(Ω)` | Basin share of an atom's polarizability | Basin-bulk polarizability contribution and its field-direction dependence |
| `α_s(Ω)` | Surface share of an atom's polarizability | IAS polarizability contribution colored on the face |
| `A(Ω\|Ω′)` | Interatomic-surface contribution to a change in an atomic property, assigned to a bond | Signed shared-interface contribution linked to the two basin labels |
| `D₂(Ω,Ω)` | Mean electron-pair count within one basin | Within-basin pair count with its pair-density control |
| `E_e(Ω)` | Electronic energy assigned to a basin | Energy readout attached to the basin with the same energy convention |
| `F(Ω)` | Ehrenfest force on the basin | Basin force arrow with a component and units selector |
| `F_α(Ω)` | Force from nucleus α on electronic charge in the basin | Arrow at the basin showing the contribution of the selected nucleus |
| `F(Ω,Ω)` | Electron-correlation quantity associated with the basin | Within-basin correlation readout with a selected pair reference |
| `G(Ω)` | Bader's `G` kinetic-energy integral for the basin | Integral of G over the highlighted basin and a spatial G slice |
| `K(Ω)` | Bader's `K` kinetic-energy integral for the basin | Integral of K over the same basin with the matched K slice |
| `L(Ω)` | Integrated atomic Lagrangian | Regional Lagrangian readout with its raw closure and the matched basin |
| `l(Ω)` | Fraction of electrons localized in the basin, expressed as a percent | Percentage localization with a marked basin and denominator |
| `Λ( N̄, Ω)` | Fluctuation of the basin electron population about its mean | Distribution of deviations from the mean basin population |
| `M(Ω)` | First moment of the basin charge distribution | First-moment arrow anchored at the declared origin |
| `N(Ω)` | Mean number of electrons in the basin | Population readout with raw-integral convergence and region overlay |
| `P_n(Ω)` | Probability that the basin contains exactly `n` electrons | Discrete probability bars for integer electron populations |
| `Q_zz(Ω)` | `zz` component of the basin quadrupole tensor | Quadrupole principal directions and the named zz component |
| `q(Ω)` | Net charge assigned to the atom | Signed charge legend and basin annotation with units |
| `r_b(Ω)` | Bonded radius | Nuclear-origin ruler to the boundary along the bonded direction |
| `r_n(Ω)` | Non-bonded radius | Nuclear-origin ruler along the stated nonbonded direction |
| `S(Ω), S(Ω,r)` | Atomic surface notation | Boundary surface with outward normal and an optional point probe |
| `S(Ω\|Ω′)` | Interatomic surface separating a pair of atoms | Shared IAS mesh with labels on both sides |
| `T(Ω)` | Average electronic kinetic energy of the basin | Regional kinetic energy with the chosen density convention |
| `T_π(Ω)` | Average electronic kinetic energy in a magnetic field | Regional magnetic-field kinetic energy and a matched field-free comparison when available |
| `V_ee(Ω,Ω)` | Electron–electron repulsion within one basin | Within-basin repulsion with a pair marginal or separation plot |
| `V_ee(Ω,Ω′)` | Electron–electron repulsion between two basins | Interbasin coupling graph with the pair energy displayed on selection |
| `V_en(Ω), V_a(Ω)` | Aliases for basin electron–nuclear attraction | Nucleus-to-basin attribution arrows with the attraction integral |
| `V_en⁰(Ω), V_a⁰(Ω)` | Aliases for attraction between the basin's electrons and its own nucleus | Own-nucleus attribution and a labeled electron-density projection |
| `V_nn(Ω)` | Nuclear–nuclear repulsion assigned to the atomic property | Nuclear-pair energy and its declared allocation to the basin |
| \(v(\Omega)\) | Volume assigned to the atomic region | Volume readout from the closed geometric region at the declared cutoff |
| \(\mathcal V(\Omega)\) | Virial associated with one atom | Atomic virial ledger with separately displayed bulk and surface terms |
| \(\mathcal V_b(\Omega)\) | Basin contribution to the atomic virial | Signed interior virial-density slice or volume with its regional integral |
| \(\mathcal V_S(\Omega)\) | Surface contribution to the atomic virial | Signed surface virial on the IAS plus any enclosing faces |
| \(\mathcal V(\Omega,\mathbf B,\phi)\) | Atomic virial with magnetic and scalar-potential fields present | Repeat bulk and surface virial views under the specified fields |
| \(\chi_b(\Omega)\) | Basin part of an atom's magnetic susceptibility | Basin contribution to the susceptibility tensor under a field-direction selector |
| \(\chi_S(\Omega)\) | Surface part of an atom's magnetic susceptibility | Surface contribution to susceptibility on the matching boundary |

## Total properties

| Symbol | Printed role | Visual representation |
| --- | --- | --- |
| \(\alpha\) | Polarizability tensor | Induced dipole-direction glyph or polarizability tensor ellipsoid |
| \(\mathbf A\) | Electromagnetic vector potential | Vector-potential slice with explicit gauge and basis |
| \(\mathbf B\) | Magnetic field vector | Magnetic-field arrows or field lines with a signed component cut |
| \(\mathcal E\) | Electric field vector | Electric-field arrows or field lines and a signed component cut |
| \(e\) | Elementary charge | Charge-scale readout with symbol and units |
| \(\phi\) | Electromagnetic scalar potential | Potential contours or a signed scalar slice with gauge/reference level |
| \(D_e\) | Molecular dissociation energy | Dissociation curve with minimum and separated-fragment asymptote |
| \(E\) | Total energy | Energy trend versus the chosen time, geometry or perturbation coordinate |
| \(E_e\) | Total electronic energy | Electronic energy trace with the declared separation of terms |
| \(E_n\) | Total nuclear energy | Nuclear energy trace with the declared separation of terms |
| \(F_\alpha\) | Hellmann–Feynman force on nucleus \(\alpha\) | Force arrow on the selected nucleus and its components |
| \(F_{\alpha e}\) | Electronic part of the force on nucleus \(\alpha\) | Electronic force contribution on the selected nucleus |
| \(F_{\alpha n}\) | Nuclear part of the force on nucleus \(\alpha\) | Nuclear contribution to the same force arrow |
| \(F_{e\alpha}\) | Force on electrons due to nucleus \(\alpha\) | Reaction force on the electrons from the selected nucleus |
| \(m\) | Electron mass | Mass annotation and a mass-ramp comparison using the same model |
| \(\mathbf m\) | Magnetic dipole moment | Magnetic moment vector in the declared frame and origin convention |
| \(N\) | Total electron count | Total electron count with integrated density and raw closure |
| \(T\) | Average kinetic energy | Total kinetic energy with the terms and the density convention |
| \(T_\parallel\) | Kinetic-energy component along a selected axis | Kinetic projection along the selected axis with component readout |
| \(T_\perp\) | Kinetic-energy component perpendicular to a selected axis | Complementary transverse kinetic projection with the same axis |
| \(V_e\) | Electronic potential energy | Electronic potential-energy trace or breakdown into pair classes |
| \(\boldsymbol\mu\) | Electric dipole moment vector | Electric dipole vector anchored at the stated origin |
| \(\chi\) | Magnetic susceptibility | Susceptibility component readout or directional response surface |
| \(W_{\mu\nu}\) | Energy–momentum tensor component | Signed spacetime tensor component on a cut and its directed traction |
| \(Z\) | Nuclear charge | Nuclear marker with numeric charge readout and, where relevant, charge distribution |
