# Dirac-Maxwell QTAIM across L_chem: roadmap

Goal (confirmed 2026-12-04): QTAIM for Dirac electrons, the full Maxwell field and quantum nuclei, for general
molecules and solids. Born-Oppenheimer QTAIM is one corner of it.

## The central AIM question

**What does the action generate when the AIM surface itself moves?**

Schwinger is the starting point. In his quantum action principle, the
variation of the action generates an infinitesimal transformation. When
the boundary states on the two spacelike end surfaces vary, their generators
come from field quantities on those surfaces. The open AIM problem is to
derive what the variation gives when the region also has a moving lateral
surface. [Schwinger, *The Theory of Quantized Fields. I*](https://journals.aps.org/pr/abstract/10.1103/PhysRev.82.914)

**Bader picks the surface. Schwinger tells us to vary the action and keep the
boundary term. Noether connects symmetries to the currents we track.
Hestenes gives us the real algebra, and Lengyel gives us the geometry to
draw it.**

For the electron-sector example, the instantaneous AIM surface satisfies
\(\nabla J^0\cdot n=0\). Its outward number flux density is
\(\mathbf j\cdot n-J^0v_n\), where \(v_n\) is the outward normal speed
of the surface. The first relation selects the surface. The second measures
transport relative to it. Vary the fields and the domain, carry the two
time caps and the moving side surface through the same derivation, and track
how the sweep, relative flux, and any sources enter the balance.
[Worked moving-surface action control](#action-variation-with-a-moving-wall)

## Critical path to the flagship

The [1.9.0 flagship cut](FLAGSHIP_CUT.md) freezes the H₂⁺ to HD⁺
joint Dirac-electron pilot with verified replays. The completion
criteria below guide [flagship-followup](FLAGSHIP_FOLLOWUP.md).
New scientific results pass through independent review and the
signed release process.

| Order | Workstream | Current evidence | Evidence that closes it |
| --- | --- | --- | --- |
| 1 | Anchor the clamped H₂⁺ result | A clean extraction verifies all 29 archive files and reassembles the 65-knot direct number balance with residual \(-2.82\times10^{-12}\) electrons. The separated prolate reference and Lengyel and Witt controls are available. [Archive](build/flagship-moving-atom/h2plus-relaxed/README.md) | Independently review the original quadratures, declared model and scalar-energy refinement. Tie the moving-surface and traction figures to the same provenance. |
| 2 | Close quantum-nuclear stress on the directed surfaces | On the H₂⁺ symmetry plane, the three matched patches have \(0.235\%\) traction spread over the 9.5-bohr spectator sphere. The HD⁺ surfaces and tractions are bound to their respective composite states. The maximum sampled normalized normal derivative is \(6.25\times10^{-8}\) on the refined rule. The bounded stationary proton ledger has a raw remainder at most \(0.031\%\) of the IAS traction, whose magnitude changes by \(0.91\%\) across the two matching radii. [Stationary HD⁺ tests](#matched-domain-check-of-the-hd-rare-configurations) | Close both species' moving balances and bound the wavefunction-matching error. Test whether a specified physical coupling or deformation distinguishes local shear conventions on the curved HD⁺ surface. [Sharper shear test](#a-sharper-test-for-aim-shear) |
| 3 | Close the coupled relativistic H₂⁺ cavity rung | Independent real evolution reproduces the two-orbital, eight-mode trajectory. Doubling the transverse modes moves the sampled surface by at most \(1.05\times10^{-8}\) bohr and leaves \(-2.12\times10^{-9}\) hartree in the kinetic \(cP_z\) balance with separately measured projection terms. The expanded dynamics cover two through ten active orbitals. [Common projected step](#energy-preserving-step-from-the-common-projected-hamiltonian) · [Orbital and mode refinement](#orbital-and-transverse-mode-refinement) | Verify moving-surface balances in the expanded orbital space. Complete the molecular surface variation and bound the scalar cutoff, field-space truncation, quadrature, and projection contributions. |
| 4 | Verify driven HD⁺ charge transfer by two routes | At half the propagation step, the two endpoint routes agree within \(7.42\times10^{-9}\) electrons. Refining six near-cut histories leaves a reversed-pulse remainder of \(-7.54\times10^{-11}\) electron with the history's sampled cap. The separately integrated cap shifts the remainder by \(+5.56\times10^{-9}\) electron. [Half-step comparison](#half-step-moving-hd-balance) | Bound the terminal-cap and propagation errors at matched faces. Include molecular ionization and the H₂⁺ exchange control. Project the same regional stress in dyadic and \(\mathcal G_{\rm chem}\) form. |
| 5 | Compute the full coupled \(\mathcal L_{\rm chem}\) for H₂⁺ and HD⁺ | The joint replay uses each ion's own moving AIM patch for charge, clamped electronic energy, and canonical axial momentum. Independent box-state and radial refinements resolve sizable basis and domain sensitivity. The fixed-domain radial spacing check spans seven to thirteen sites. [Joint refinement](#independent-refinements-of-the-joint-replay) | Enlarge the nuclear, electronic continuum, and field spaces. Close moving AIM charge, energy, and momentum of the full action, and verify the asymptotic channel yields independently on each final joint trajectory. [Completion criteria](#full-coupled-calculation-for-both-ions) |
| 6 | Archive and publish the finished ion series | The current site release and teaching plates are available. [Visual crosswalk](AIM_GRAPHICS_MAP.md) | Package the final states, surfaces, caps, fluxes and sources with an executable replay. Deliver the [Lengyel graphics and spacetime atlas](#lengyel-graphics-and-spacetime-atlas-for-the-molecular-ions), pass independent scientific reviews, build and verify the public exports, then sign and push the code and site updates. |

After the ion series, run neutral H₂, HD and the other hydrogen isotopomers
against the direct four-body nonadiabatic James–Coolidge reference. Carry
the leading mass-dependent Breit–Pauli correction as a separately tested
relativistic rung. Keep the next two-electron transfer to HeH⁺, the growing
ECG active-space checks, and the FHF⁻ benchmark downstream.
[Four-body neutral reference](https://pubs.rsc.org/en/content/articlelanding/2018/cp/c7cp06516g) ·
[Direct finite-mass relativistic H₂ reference](https://users.fuw.edu.pl/~krp/papers/naREL23v10.pdf)

The [full completion checklist](#completion-checklist) also tracks the
standard Bader coverage, independent integration comparisons, language
parity and site reader paths.

The flagship is complete when a clean replay reproduces the reviewed
full coupled \(\mathcal L_{\rm chem}\) calculation for both H₂⁺ and HD⁺,
including the H₂⁺ symmetry control, the HD⁺ curved-surface comparison
and the driven channel balances at their declared error bounds. The
Lengyel atlas must show the same evidence, and the signed code and
website updates must be published.
The immediate numerical dependency is to bound the state error in the
HD⁺ moving-surface momentum balance. The short-separation proton ledger
now replays at finite basis size, including an independent Coulomb
integral. Its force, traction and local basis defect remain sensitive to
the rotational basis.
[Moving HD⁺ axial momentum](#axial-nuclear-momentum-on-the-moving-hd-patch) ·
[Refined proton ledger](#retraced-short-separation-proton-balance-in-refined-states)

### Full coupled calculation for both ions

- [ ] Derive and implement one time-dependent action for both ions with
  the physical masses, appropriate nuclear spin and exchange sectors,
  relativistic electronic dynamics, and mobile quantum nuclei. Declare
  the nuclear kinetic and relativistic terms, the charge distributions,
  the scalar and transverse electromagnetic degrees of freedom, and
  the field boundary conditions and self-interaction convention.
- [ ] Solve the matter and field equations from that action with
  reciprocal coupling. Check electromagnetic constraints, the shared
  clamped prolate limit, the nonrelativistic finite-mass perimetric
  limit, and H₂⁺ exchange symmetry. Quantify the effect of refinement
  in the matter basis, field modes, time step, and outer domain.
- [ ] Trace the chosen moving AIM surface from each coupled state.
  Evaluate \(\mathcal L_{\rm chem}\), the integrated regional action,
  and the number, energy, and momentum ledgers from that same state
  and geometry. Archive both caps, all side faces, sweep, particle and
  field fluxes, material traction, and every source and projection
  term. Compare the dyadic and \(\mathcal G_{\rm chem}\) contractions
  on the same faces.
- [ ] Verify the driven bound, charge-resolved dissociation, and
  molecular ionization outcomes using outgoing currents and
  independent channel projections on those trajectories. Use
  symmetry-related pulses for H₂⁺ and a matched two-sign run for HD⁺.

#### First coupled test with electronic continuum channels

Use a radial nuclear lattice with a refinable set of rotational
channels. At each separation include bound and positive-energy
four-spinor electronic box states that cover the pulse-accessible
ionization range. Couple those states to one spatially resolved
transverse mode in a truncated photon basis. Use overlaps of spinors
evaluated at the same physical coordinates for neighboring nuclear
sites. These overlaps carry the electronic-basis dependence into the
nuclear kinetic operator. Keep the exchange sector for H₂⁺ and resolve
the two nuclei separately in HD⁺. Declare the treatment of the motion
of the charged center of mass in the imposed field.

Archive a joint-basis and operator manifest for both ions. Record the
electronic energies and signed neighbor overlaps, spatial-mode
couplings, transition densities and physical current matrices,
continuum coverage, and the projection prescription. Derive the
electronic and nuclear mode couplings from the same action, retaining
the nuclear mechanical current and its quadratic vector-potential
term. A field-dependent no-pair projection enters the field variation.
For a length-gauge check, compute the projected dipole-squared
operator and the square of the projected dipole separately. The
clamped \(R=2\) dipole and current comparison is the first entry in
this operator check. [Direct Dirac transition](#joint-quantum-nuclear-and-photon-dipole-calculation)

The first joint propagation is a short matched pulse in each isotope.
Reconstruct the electronic one-particle marginal in the declared frame
and trace its moving AIM surface. Compare independently integrated cap
populations with the direct physical current and surface sweep on
every face. Apply the unprojected operators to the reconstructed
state to measure the omitted-space source. Report that source, the raw
balance, the balance including the source, and their changes under
refinement. Use the H₂⁺ symmetry plane in the undriven control and
reflect the whole driven trajectory when comparing opposite pulses.
The fixed-\(R\) conditional AIM surfaces give a separate observable.
Their joint-space balance also includes the nuclear current across
the separation-dependent face.

For the reaction test, use nuclear separation and electron escape
relative to both outgoing nuclei. Resolve the neutral-plus-ion
channels with atomic bound-state projectors in the departing nuclear
frames, including excited neutral channels that carry population.
Compare time-integrated fluxes against independent photon-inclusive
endpoint channel projections. Check extraction surfaces, propagation
time, electronic continuum resolution and the residual unassigned
probability. Use the full-dimensional nonrelativistic H₂⁺
surface-flux calculation as an independent comparison in its own
Hamiltonian and pulse limit. [Zhu, Phys. Rev. A 102, 053109](https://journals.aps.org/pra/abstract/10.1103/PhysRevA.102.053109)

##### Radial kinetic links in the moving electronic basis

Let \(\Phi_i a_i\) be the four-spinor field reconstructed from the
electronic coefficients \(a_i\) at the nuclear separation \(R_i\).
Evaluate both fields in common electronic coordinates measured from
the nuclear center of mass. Define \(G_i=\Phi_i^\dagger\Phi_i\) and
\(S_{i,i+1}=\Phi_i^\dagger\Phi_{i+1}\), with the products integrated over
the stated electronic domain. In HD⁺ the electronic midpoint shifts with
separation in this frame. Fix a reproducible phase at each separation
and retain the complex sign of the link.

On a uniform radial lattice with coefficient vectors weighted by the
square root of the spacing \(h\), a link contributes
\[
 \frac{\|\Phi_{i+1}a_{i+1}-\Phi_i a_i\|^2}{2\mu h^2}
 =
 \frac{a_i^\dagger G_i a_i+a_{i+1}^\dagger G_{i+1}a_{i+1}
 -2\operatorname{Re}(a_i^\dagger S_{i,i+1}a_{i+1})}{2\mu h^2}.
\]
The cross term fixes the sign of the off-diagonal kinetic block.
On the equal-separation \(R=2\) H₂⁺ control the overlap equals the
on-site Gram matrix, and the pointwise spinor difference reproduces the
expanded quadratic form within \(2.0\times10^{-16}\) before the kinetic
prefactor. The same bounded quadrature gives diagonal entries of
\(Pz^2P-(PzP)^2\) of \(0.00871\) and \(2.03835\) bohr² in the
Gram-normalized even and odd spinors, respectively. This difference
measures dipole coupling to states outside the retained pair.
[Radial-link implementation](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/dirac_radial_links.c)
· [Equal-separation control](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/H2p-r2-r2-q10-c10.json)

On the \(2.00\)-to-\(2.05\) bohr link, reflection makes the H₂⁺
cross-parity entries zero. The ordered HD⁺ link has off-diagonal
entries \(+0.00382278\) and \(-0.00371224\) in the anchored phase
convention. At the half-spacing the entries are \(+0.00190681\)
and \(-0.00187923\), with the electronic integration also refined.
The direct and expanded quadratic forms differ by less than
\(9.2\times10^{-16}\) on these three links. These operators cover
the first two clamped states. Propagation with continuum channels
requires additional states and links.
[H₂⁺ link](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/H2p-r2-r2.05-q10-c10.json)
· [HD⁺ link](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/HDp-r2-r2.05-q10-c10.json)
· [HD⁺ half-spacing check](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/HDp-r2-r2.025-q14-c12.json)

##### Spatial-mode coupling on the directed nuclear lattice

Use the TM mode whose axial profile is constant along the nuclear
axis. At both nuclei write \(a=A_z/c\). For nuclear mass
\(M_N=m_1+m_2\), reduced mass \(\mu=m_1m_2/M_N\), and
\(\eta=(m_2-m_1)/M_N\), the momenta on the axis are
\(p_1=(m_1/M_N)P_N-p_R\) and \(p_2=(m_2/M_N)P_N+p_R\).
Expanding the two minimal kinetic squares and collecting the terms gives
\[
\begin{aligned}
 \frac{(p_1-a)^2}{2m_1}+\frac{(p_2-a)^2}{2m_2}
 &=\frac{P_N^2}{2M_N}+\frac{p_R^2}{2\mu}
   -\frac{2aP_N}{M_N}+\frac{\eta a p_R}{\mu}+\frac{a^2}{2\mu}\\
 &=\frac{(P_N-2a)^2}{2M_N}+\frac{(p_R+\eta a)^2}{2\mu}.
\end{aligned}
\]
In the second line the quadratic terms add using
\(4\mu/M_N+\eta^2=1\). The directed pilot sets the canonical
nuclear center-of-mass momentum to zero and keeps its
\(2a^2/M_N\) energy. A radial link uses the matrix
\(-S_{i,i+1}\otimes \exp(i\eta h a)/(2\mu h^2)\). Expanding the
exponential gives the term linear in the vector potential and its
quadratic partner. The reverse link is the adjoint. The electronic
coupling uses the directly integrated four-spinor matrix of
\(c\alpha_z u_z(\rho)\), where \(u_z\) is the normalized cavity mode.
The pilot treats rotations and full center-of-mass recoil separately
from this finite radial check.

Select electronic box states by counting eigenvalues below a
specified energy above the free-electron threshold. Integrate
neighbor overlaps over the union of the two finite electronic boxes,
extending each state by zero beyond its own ellipsoidal boundary.
Archive the count, energies, phase anchors, electronic Gram matrices,
field-mode matrix elements and complex links. The short pulse measures
positive-energy electronic box population and its transition
balance. The physical ionization channel additionally requires
outgoing electron flux and asymptotic separation from both nuclei.
[Box-state matrix assembly](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/dirac_radial_links.c)
· [Joint Coulomb-gauge pulse replay](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/diatomic_dirac_mode_replay.py)

For the \(2.00\)-to-\(2.025\) bohr link, the first box roots above
\(0.12\) hartree have energies near \(0.124\) and \(0.130\) hartree.
The links include two bound states, these two positive-energy states
and a three-level photon space. A two-color test drives the even-to-odd
bound transition and the subsequent transition to an accessible
positive-energy box state. At time step \(0.05\), the final
positive-energy populations are \(3.4287\times10^{-4}\) for H₂⁺ and
\(3.4410\times10^{-4}\) for HD⁺. Halving the step from \(0.10\) changes
these populations by \(4.10\times10^{-6}\) and \(2.55\times10^{-6}\),
respectively. These shifts are comparable to or greater than the
isotope difference. The positive-energy population remainder is
at most \(3.28\times10^{-17}\) and the pulse-work energy remainder
is below \(8.4\times10^{-15}\) hartree on the finer step. The result
tests the joint propagation and its finite box-state population
ledger. A physically resolved nuclear wavepacket and asymptotic
electron and fragment channels require a larger radial and
electronic space.
[H₂⁺ pulse replay](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/H2p-r2-r2.025-two-color-dt.05.json)
· [HD⁺ pulse replay](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/HDp-r2-r2.025-two-color-dt.05.json)

##### Moving AIM balance from those joint states

Let \(\psi_{in}(\mathbf x,t)\) be the reconstructed electronic
four-spinor at radial station \(i\) and photon occupation \(n\).
The archived coefficients include the square root of the radial
quadrature weight. The electron marginal and current are
\[
 \rho_e(\mathbf x,t)=\sum_{i,n}\psi_{in}^\dagger\psi_{in},\qquad
 \mathbf j_e(\mathbf x,t)=
 c\sum_{i,n}\psi_{in}^\dagger\boldsymbol\alpha\psi_{in}.
\]
Evaluate every spinor in the same physical frame before taking the
two traces. Use analytic spinor derivatives to find the axial saddle,
trace the regular zero-flux graph, and measure its normal motion.
Integrate the relative top flux and the fixed floor and cylinder
currents on the bounded patch. Compute the two time caps directly.

For the electronic equation check, apply each clamped Dirac
Hamiltonian \(H_{D,i}\) by multiplying its basis spinors by their
eigenenergies. In
\(i\dot\psi_{in}=H_{D,i}\psi_{in}+\delta_{in}\), subtract the
adjoint equation after contracting both with the state. The
Hermitian scalar and mass terms cancel locally. The first-order
Dirac gradient gives the divergence of the current, leaving
\[
 \partial_t\rho_e+\nabla\cdot\mathbf j_e
 =2\operatorname{Im}\sum_{i,n}\psi_{in}^\dagger\delta_{in}.
\]
Integrate the left side from the time and spatial spinor jets and
the right side from the clamped electronic operator and the archived
amplitude rates. The source measures the departure from the clamped
electronic equation in this projected joint trajectory. Its
decomposition into the nuclear, field, and omitted-space terms of
the full action remains open.

Over atomic time 45–45.5 the axial intersection moves by
\(-0.05079\) bohr for H₂⁺ and \(-0.05076\) bohr for HD⁺ in their
respective nuclear-center-of-mass frames. On the eight-panel rule
the outward top sweeps are \(+0.00483191\) and \(+0.00482829\)
electron. The raw cap-plus-relative-flux remainders are
\(-1.04553\times10^{-4}\) and \(-1.04620\times10^{-4}\) electron.
The remainder with the measured continuity source is at most
\(1.77\times10^{-11}\) electron. Substituting the independently
evaluated electronic-equation source gives remainders of
\(+1.32\times10^{-9}\) and \(+1.34\times10^{-9}\) electron.
The raw sources remain resolved at this projected basis size.
[H₂⁺ marginal balance](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/marginal-wall/H2p-45-45.5-p8.json)
· [HD⁺ marginal balance](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/marginal-wall/HDp-45-45.5-p8.json)
· [Native evaluator](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/dirac_joint_wall.c)

Extending the radial lattice to five sites from 1.9 to 2.3 bohr
gives initial energies of \(-0.58706\) and \(-0.59072\) hartree
and final positive-energy box populations of \(1.2470\times10^{-4}\)
and \(1.5256\times10^{-4}\). The endpoint populations move by more
under this change of radial domain and spacing than they differ
between ions. With the same cylinder and time interval, the
raw remainders are about \(-1.88\times10^{-4}\) and
\(-1.87\times10^{-4}\) electron. The separated projected nuclear
sources on this rule are \(+9.02\times10^{-6}\) and
\(+7.59\times10^{-6}\) electron. The projected field and driven
dipole contributions are \(-1.97\times10^{-4}\) and
\(-1.95\times10^{-4}\) electron. The field and drive are the larger
source for this patch and pulse. This makes electronic-channel
refinement a direct test of the dominant contribution.
Halving the time step from 0.05 to 0.025 reduces the absolute
remainder with the separated sources from \(2.31\times10^{-7}\)
to \(5.93\times10^{-8}\) electron for H₂⁺, and from
\(2.41\times10^{-7}\) to \(6.14\times10^{-8}\) electron for HD⁺.
The much larger signed field and drive source remains on both
steps. This distinguishes the time-step check from the need to
expand electronic channels.
[Five-site H₂⁺ trajectory](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/five-nuclear-sites/H2p-two-color-dt.05.json)
· [Five-site HD⁺ trajectory](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/five-nuclear-sites/HDp-two-color-dt.05.json)
· [Finer-step H₂⁺ source balance](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/five-nuclear-sites/marginal-wall/H2p-45-45.5-p8-separated-dt.025.json)
· [Finer-step HD⁺ source balance](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/five-nuclear-sites/marginal-wall/HDp-45-45.5-p8-separated-dt.025.json)

At the same five nuclear sites and 0.025 time step, add the next
two bound electronic states and keep the same two positive-energy
box states. The absolute field-and-drive source falls by 54.0%
for H₂⁺ and 54.1% for HD⁺. The corresponding raw cap-plus-flux
remainders fall by 56.0% and 55.8%, to \(8.28\times10^{-5}\)
and \(8.27\times10^{-5}\) electron in magnitude. The electronic
equation source reduces both remainders below \(2.08\times10^{-9}\)
electron. The underlying projection source remains appreciable.
At fixed six-state basis, the banded and dense Cayley propagations
agree to \(1.91\times10^{-13}\) in their original spinor
coefficients over all 4,000 steps. The banded propagation and
state export take about 1.7 seconds per isotope on the calculation
host with the existing thread settings.
[Expanded H₂⁺ balance](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/five-nuclear-six-electronic/marginal-wall/H2p-45-45.5-p8-banded.json)
· [Expanded HD⁺ balance](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/five-nuclear-six-electronic/marginal-wall/HDp-45-45.5-p8-banded.json)
· [Surface and source figure](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/five-nuclear-six-electronic/marginal-wall/joint-surface-source-comparison.pdf)
· [Dense and banded comparison](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/five-nuclear-six-electronic/dense-banded-comparison.json)

##### Clamped electronic energy on the same moving surface

At each radial station take the static clamped operator
\(H_i=-i v^a\partial_a+W_i\), with \(v^a=c\alpha^a\) and Hermitian
\(W_i\) containing the finite-nucleus electrostatic potential and the
rest-subtracted Dirac mass term. For each photon occupation define
\(w_{in}=H_i\psi_{in}\),
\(q_{in}=i\partial_t\psi_{in}-H_i\psi_{in}\), and
\(q^w_{in}=i\partial_t w_{in}-H_iw_{in}\). Time independence of
\(H_i\) gives \(q^w_{in}=H_iq_{in}\).
In one station and photon sector, suppress the subscripts and take
the real part of the polarized density \(e=\operatorname{Re}(\psi^\dagger w)\)
and current \(j_E^a=\operatorname{Re}(\psi^\dagger v^a w)\).
Before taking the real part the time derivative is
\[
 \begin{aligned}
 \partial_t(\psi^\dagger w)
 &=i(H_i\psi)^\dagger w-i\psi^\dagger H_iw
   +i q^\dagger w-i\psi^\dagger q^w\\
 &=-\partial_a(\psi^\dagger v^a w)
   +i q^\dagger w-i\psi^\dagger q^w.
 \end{aligned}
\]
The two \(W_i\) terms cancel because \(W_i^\dagger=W_i\). The two
spatial terms give
\(- (\partial_a\psi^\dagger)v^a w-\psi^\dagger v^a\partial_a w\).
Taking real parts gives
\[
 \partial_t e+\partial_a j_E^a
   =\operatorname{Im}(w^\dagger q+\psi^\dagger q^w).
\]
Sum over \(i,n\) after evaluating the fields in the same chart.
Integrating the moving cap derivative gives
\(\frac{d}{dt}\int_{\Omega(t)}e=\int_{\Omega(t)}\partial_t e+
\int_{\partial\Omega(t)}v_n e\).
Integrating the divergence gives a boundary term with outward
normal \(n_a\). Thus the reported cap change combines with
\(\int dt\int_{\partial\Omega(t)}(n_a j_E^a-v_n e)\).
The normal velocity vanishes on the floor and cylinder.

Use spectral actions \(\epsilon_k a_k\), \(\epsilon_k^2 a_k\),
and \(\epsilon_k\dot a_k\) to build the equation source.
Separately compute \(\partial_t e\) and \(\partial_a j_E^a\)
from the analytic spinor jets. The Wolfram check exercises the
polarized identity on an exact spatially varying spinor and
potential, and checks the companion axial-momentum force
\(-\rho\partial_z W_i\) for a scalar electrostatic potential.
This energy assigns the clamped Coulomb potential to the electron.
The regional energy of the full action additionally needs the
nuclear kinetic, electromagnetic, and interaction terms.
[Exact polarized identities](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/radial-continuum-refinement/polarized-exact-checks.json)

For the six-state replay from time 45 to 45.5, the two raw energy
remainders are \(+1.74392\times10^{-4}\) and
\(+1.73158\times10^{-4}\) hartree. The directly evaluated
equation sources leave \(-1.36\times10^{-9}\) and
\(-1.01\times10^{-9}\) hartree. The two calculations retain
the same measured surfaces, time caps and outward surface normals as
the electron number balance above.
[H₂⁺ energy replay](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/radial-continuum-refinement/marginal-wall/H2p-reference-energy.json)
· [HD⁺ energy replay](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/radial-continuum-refinement/marginal-wall/HDp-reference-energy.json)

##### Clamped electronic axial momentum on the same moving surface

Use the polarized current with \(w=p_z\psi\) and
\(p_z=-i\partial_z\), leaving the AIM surface defined by the electron
number density. In the fixed electronic chart at one station,
\[
 \begin{aligned}
 q^w &= i\partial_t(p_z\psi)-H_i(p_z\psi)
       =p_z q + [p_z,H_i]\psi,\\
 [p_z,H_i]\psi
     &=-i\partial_z(W_i\psi)+i W_i\partial_z\psi
       =-i(\partial_z W_i)\psi.
 \end{aligned}
\]
For scalar nuclear potential \(V_i\), the last term contributes
\(\operatorname{Im}[-i(\partial_z V_i)\psi^\dagger\psi]
=-\rho\partial_z V_i\). Integrate this force independently with
the Gaussian-nucleus potential gradients. Calculate the remaining
defect terms from the amplitude rates and spectral actions.
Calculate \(\partial_t\operatorname{Re}(\psi^\dagger p_z\psi)\)
and the divergence of its polarized current from the first time
derivatives and second spatial derivatives of the spinors. The
same moving cap identity supplies the surface sweep. Here the flux is
the current of clamped canonical axial momentum. The gauge-covariant
matter tensor, moving quantum-nuclear stress, and Maxwell momentum
are needed for the full-action comparison.

On seven nuclear sites with twelve electronic states, the two raw
axial momentum imbalances are \(-0.042613\) and \(-0.043723\)
atomic units. The static nuclear impulse contributes \(-0.043512\)
and \(-0.044616\) atomic units. The remaining clamped-equation
defect contributes \(+8.9970\times10^{-4}\) and
\(+8.9253\times10^{-4}\) atomic units. After accounting for both,
the regional remainders are \(-4.85\times10^{-8}\) and
\(+6.18\times10^{-8}\) atomic units on the eight-panel rule.
At twelve panels the H₂⁺ raw impulse changes by
\(5.22\times10^{-10}\) atomic units. The HD⁺ raw impulse changes
by \(5.28\times10^{-8}\), and its source-corrected remainder
changes sign to \(-3.51\times10^{-8}\) atomic units. From twelve
to sixteen panels the HD⁺ raw impulse changes by
\(9.21\times10^{-9}\) atomic units. At sixteen panels the
direct-jet remainder is \(+2.81\times10^{-10}\) atomic units,
and the clamped-equation remainder is \(-4.67\times10^{-8}\).
The two local source routes need an operator-error bound on
this patch, in addition to the spatial quadrature check.
[H₂⁺ same-state ledgers](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/radial-continuum-refinement/radial-seven-full-twelve/H2p-observables.json)
· [HD⁺ same-state ledgers](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/radial-continuum-refinement/radial-seven-full-twelve/HDp-observables.json)
· [Twelve-panel HD⁺ check](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/radial-continuum-refinement/radial-seven-full-twelve/HDp-observables-p12.json)
· [Sixteen-panel HD⁺ check](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/radial-continuum-refinement/radial-seven-full-twelve/HDp-observables-p16.json)

##### Independent refinements of the joint replay

Keep five radial sites and four bound spinors per site. Increasing
the positive-energy box spinors from two to six raises the
end-of-pulse occupation from \(1.2455\times10^{-4}\) to
\(2.8341\times10^{-4}\) in H₂⁺ and from
\(1.5211\times10^{-4}\) to \(2.8541\times10^{-4}\) in HD⁺.
On the time 45–45.5 patch, the field-and-drive source magnitudes
change by only 3.3% and 3.2%. Continuum coverage and the local
charge continuity defect are distinct accuracy criteria.
[H₂⁺ six-box-state pulse](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/radial-continuum-refinement/radial-five-continuum-six/H2p-trajectory.json)
· [HD⁺ six-box-state pulse](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/radial-continuum-refinement/radial-five-continuum-six/HDp-trajectory.json)

At six electronic states in the 1.8–2.4 bohr nuclear domain, reducing
the spacing from 0.10 to 0.05 bohr changes the joint ground energies
by \(+2.46\times10^{-3}\) and \(+1.81\times10^{-3}\) hartree.
The raw charge remainder changes from \(-7.145\times10^{-5}\)
to \(-7.698\times10^{-5}\) electron in H₂⁺, and from
\(-7.146\times10^{-5}\) to \(-7.693\times10^{-5}\) electron
in HD⁺. Both the radial spacing and the extent must be refined
before establishing a physical isotope difference.
[H₂⁺ half-spacing ledgers](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/radial-continuum-refinement/radial-thirteen-reference-six/H2p-observables.json)
· [HD⁺ half-spacing ledgers](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/radial-continuum-refinement/radial-thirteen-reference-six/HDp-observables.json)

For the original five-site, six-spinor calculation, raising the
photon occupation basis from three to five levels changes raw
charge and clamped electronic energy by less than
\(3\times10^{-16}\) in their respective atomic units. The
clamped axial momentum changes by less than \(1.2\times10^{-14}\)
atomic units. This check keeps the one spatial mode and the same
pulse. Convergence in the number and geometry of spatial
electromagnetic modes is a separate test.
[Five-level H₂⁺ ledger](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/radial-continuum-refinement/photon-five/H2p-observables.json)
· [Five-level HD⁺ ledger](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/radial-continuum-refinement/photon-five/HDp-observables.json)

The Cayley system is block tridiagonal in radial station. The
block solve eliminates one station at a time and then substitutes
backward, with pivoting inside each station. On the two seven-site,
twelve-channel operators its complex solutions agree with the
band-storage direct solve to \(4.10\times10^{-15}\) in six test
steps. Across the archived 4,000-step six-channel pulses the
original spinor coefficients agree within \(1.60\times10^{-13}\)
after one constant phase alignment. The comparison and CPU
reference use the same operators.
[One-step comparisons](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/radial-continuum-refinement/final-radial-block-step-comparison.json)
· [Full-trajectory comparisons](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/dirac-radial-links/radial-continuum-refinement/block-validation/archived-banded-comparison.json)

### A sharper test for AIM shear

**What physical operation would distinguish two stress conventions that predict the same basin force and different shear on the HD⁺ surface?**

You can add a divergence-free term to the stress while preserving the local force density and the net force through a closed basin. On a curved AIM surface, such a term can change the pointwise shear by a multiple of the curvature term. [Quantum stress ambiguity](https://arxiv.org/abs/cond-mat/0112041) · [Wave 7 curvature derivation](V180_PLAN.md#curvature-and-kinetic-shear-on-an-aim-surface)

The reflection-symmetric H₂⁺ plane gives zero shear for any stress that respects the reflection. **HD⁺ is where the distinction matters.** Can a specified physical deformation or coupling pick out a definite shear response there? If it can, that response belongs at the center of the monograph. If the shear changes with convention while the full balance agrees, the full balance is the stronger physical result.

Use the concrete improvement \(D_f(v)=(\Delta f)v-(v\cdot\nabla)\nabla f\)
for smooth \(f\). Commuting the spatial derivatives gives
\(\operatorname{div}D_f=0\), so the net force through a closed boundary is
unchanged. On the surface selected by \(n\cdot\nabla f=0\), its tangential
traction is \(P_\Sigma D_f(n)=S(\nabla_\Sigma f)\). In the manufactured
unit-sphere example \(f=z(3-r^2)/2\), the improvement has zero net force
over the sphere and changes the shear at \((1,0,0)\) by \(\mathbf e_z\).
An open polar cap \(z\ge1/2\) has a nonzero integrated traction change.
[Exact force and shear control](build/flagship-moving-atom/directed-plane/aim-shear-improvement-control.json)

- [ ] Specify the experimentally meaningful deformation or coupling and
  its change to the whole action, including boundary and edge terms. On
  the same curved HD⁺ state, compare the predicted measurable response and
  the closed-basin balance under both stress conventions.

### A held-back pulse test for the moving AIM surface

**Does the early transport through the moving AIM surface predict how a
new pulse changes the measured H versus D fragment ratio?**

Use the declared HD⁺ initial state and two-component pulse. Vary the delay
of the second component while holding its shape, amplitude, and carrier
phase at its center fixed. Reserve at least one delay for a test. Record
the selected delay, prediction rule, early observation window, and
acceptance bounds before examining its outgoing populations. Use the
same early-time information for the two forecasts and stop collecting
predictor data before the late fragment separation. One forecast uses the
signed relative current through the moving AIM surface. The comparison
uses the molecular dipole and state populations over that same window.
Keep current and surface sweep available separately.

The endpoint is the signed asymmetry
\[
 \frac{N_{\mathrm{H+D^+}}-N_{\mathrm{H^++D}}}
      {N_{\mathrm{H+D^+}}+N_{\mathrm{H^++D}}}.
\]
Report both yields, the asymmetry, surviving bound matter, and electronic
escape under a common normalization. Obtain the fragment populations
from independent outgoing state projection. Use pulse reversal in H₂⁺
to test channel labels and signs. Compare the forecasts against the
measured numerical sensitivity to time step, radial cutoff, and surface
quadrature. A failed prediction is part of the result.
[Driven channel reference](#charge-resolved-dissociation-reference)

### Four tests of what the moving AIM surface tells us

#### Same surface, opposite transport

**Which signed quantities are needed to predict transport when the
instantaneous AIM surface is the same?** Use the field-free, real
\(J=0/J=1\) HD⁺ pair at phases \(\pm\pi/2\). The conditional density
depends on the cosine of phase, so its gradient selects the same surface.
The current and the phase derivative of the density depend on the sine,
so the current and normal surface speed reverse. In the bounded electron
chart the two order-7 outward relative rates are
\(-9.23806\times10^{-10}\) and \(+9.23806\times10^{-10}\) electron per
steradian per atomic time. Their sum is zero on all three quadrature
orders. The separate current and sweep terms reverse sign as well.
Show both cases side by side and use the pair to validate the inputs of
the held-back pulse forecast.
[Direct phase-conjugate flux replay](build/flagship-moving-atom/hdp-directed-graph/hd-aim-phase-conjugate-flux-replay.json)

#### Finite alignment and isotope effects

**Which H₂⁺/HD⁺ differences survive the alignment that an experiment
actually prepares?** Use the directed calculation and an equal-mass
exchange control to anchor a set of specified orientation distributions.
For each distribution, evaluate the oriented basins and average their
populations and fluxes in a common laboratory frame. Separately construct
the AIM partition of the orientation-averaged density. Compare the
surfaces, surviving fragment signal, and loss of identifiable basins as
alignment weakens. Record the orientation weights and normalization with
the state and identify the procedure corresponding to the measurement.

#### When the fragment charge stops responding

**How late can an external perturbation still change which nucleus
retains the electron?** Apply a weak probe of specified shape and
duration at successive delays after the primary HD⁺ pulse. Use both
probe signs and at least two amplitudes to resolve the linear response
of the fragment asymmetry. Report it against delay and the distribution
of nuclear separations. Compare it with the unprobed relative flux and
repeat with larger exterior cuts and refined propagation. Define the
end of measurable charge exchange by a declared sensitivity bound on
the response.

#### A balance through basin disappearance

**How is charge assigned across a genuine topology change of the AIM
partition?** Follow a driven molecular state to an event where an
attractor and its interatomic critical point cease to define a basin.
Verify the change in critical points independently of the surface trace.
Integrate the one-sided caps, relative currents, and sources on both
sides. Track the combined region through a shrinking spacetime
neighborhood of the event and record any finite transfer that remains.
Refine the neighborhood and time step, then show where the disappearing
basin's charge goes in the combined balance. Use the same event for the
spacetime view and the numerical replay.

### Three matched comparisons across the flagship

#### Joint effect of quantum nuclear motion and relativity

For each ion and observable \(X\), compute clamped and finite-mass
results at both nonrelativistic and relativistic levels. Use the same
physical masses, external driving, reference geometry, and reporting
frame wherever the comparison permits. For a local density or surface
observable, start with a finite-mass state conditioned at the same
internuclear separation used in the clamped calculation. Report the
four raw results and their difference of differences,
\[
 \Delta_{\rm mix} X =
 (X_{\rm finite,rel}-X_{\rm finite,nr})
 -(X_{\rm clamped,rel}-X_{\rm clamped,nr}).
\]
Start with an independently benchmarked leading spin-independent
relativistic energy correction for H₂⁺ and HD⁺. Then compute the state
response needed for basin charge, traction, and fragment yields. In an
averaged observable, evaluate the clamped relativistic correction over
the same nuclear separation distribution as a separate control. Retain
the recoil terms and numerical uncertainty at the declared order.
Label that order in the result and keep the coupled relativistic
moving-surface calculation on the critical path.
[Three-body leading relativistic energy reference](https://doi.org/10.1103/PhysRevA.74.052506) ·
[Three-body relativistic state-response reference](https://doi.org/10.1088/1361-6455/50/2/025104)

The separated atomic \(1s\) fragment provides a recoil sign control. In
electron atomic units let \(\epsilon=m_e/M\) and \(\mu=1/(1+\epsilon)\).
Direct radial integration gives \(\langle p^4\rangle=5\mu^4\) and
\(\langle\delta(\mathbf r)\rangle=\mu^3/\pi\). For the radial gradient,
the orbit–orbit tensor contributes \(2/r\) along the radial direction.
Its expectation between gradients is \(2\mu^3\). In the binding
energy divided by \(\alpha^2\), the electron mass-velocity, electron
Darwin, and orbit–orbit terms are therefore
\(-5\mu^4/8\), \(\mu^3/2\), and \(-\epsilon\mu^3\). Their coefficients
linear in \(\epsilon\) are \(5/2\), \(-3/2\), and \(-1\). The sum cancels
and reproduces the clamped Dirac coefficient \(-1/8\) through this
order. The control applies to the separated point-charge fragment.
[Exact Wolfram fragment check](build/flagship-moving-atom/relativistic-mass-comparison/atomic-1s-breit-pauli.json)

##### First molecular energy comparison

Evaluate the point-charge Breit–Pauli correction on the normalized
finite-mass \(J=0,v=0\) perimetric states. For each particle momentum
\(p_a\), integrate the weak quadratic form
\(\langle p_a^4\rangle=\langle p_a^2\psi,p_a^2\psi\rangle\). Use the
three pair radii to differentiate \(\psi\), carry each electron–nucleus
contact from the wavefunction on the corresponding coalescence line,
and integrate the electron–nuclear and internuclear orbit–orbit terms
against the same state. In the volume quadrature, order the three
positive perimetric coordinates and write the largest, middle, and
smallest as \(t,ts,tsq\). The determinant is \(t^2s\); multiplying it by
\(Rr_Hr_D\) cancels the radii in the singular quadratic forms at the
coalescences. At order 15 the raw norm differs from one by less than
\(1.5\times10^{-9}\) and each electron \(\langle p^4\rangle\) differs from
the published tabulation by less than \(8\times10^{-9}\) in atomic units.
[H₂⁺ operator values](build/flagship-moving-atom/relativistic-mass-comparison/h2plus-molecular-breit-pauli.json) ·
[HD⁺ operator values](build/flagship-moving-atom/relativistic-mass-comparison/hdplus-molecular-breit-pauli.json) ·
[Published operator tables](https://doi.org/10.1103/PhysRevA.74.052506)

The independent clamped calculation uses separation in prolate
coordinates and resolves each Coulomb corner with two triangular
integration panels. At \(R=2\) bohr, its electronic correction is
\(-0.1383329939\,\alpha^2 E_h\) for either isotope. The C summit call
with only the electronic relativistic term enabled differs from this
by \(1.47\times10^{-10}\,E_h\). Next average the independent clamped
correction over the actual \(R\) distribution of each finite-mass
state. The two radial averages use the original, unscaled probability
weights and retain their raw norm errors.

| Difference in the leading relativistic correction (hartree) | H₂⁺ | HD⁺ |
| --- | ---: | ---: |
| Finite-mass state minus clamped \(R=2\) bohr | \(+7.833\times10^{-8}\) | \(+6.673\times10^{-8}\) |
| Clamped with the same \(R\) distribution minus clamped \(R=2\) bohr | \(+8.159\times10^{-8}\) | \(+6.920\times10^{-8}\) |
| Finite-mass state minus clamped with the same \(R\) distribution | \(-3.265\times10^{-9}\) | \(-2.469\times10^{-9}\) |

In the last row, the change in the electronic expectation and the
explicit recoil have opposite signs. The four raw energies and both
individual contributions are retained in the replay. The finite-state
order-11 to order-15 angular changes are at most
\(2.10\times10^{-12}\,E_h\). The two radial averaging rules change the
clamped mean by at most \(5.18\times10^{-12}\,E_h\). At the same
order-8 radial rule, increasing the clamped basis from 36 to 48 and
refining the Coulomb quadrature changes it by less than
\(4.8\times10^{-17}\,E_h\). The matched-rule
finite-basis comparison includes the N=54 to N=60 H₂⁺ change and the
N=48 to N=54 HD⁺ change. Reconstructing the omitted H₂⁺ integration
sectors by exchange symmetry agrees with direct integration over all
six sectors. This is a
spin-averaged energy comparison at order \(\alpha^2\) for point nuclei.
The relativistic wavefunction response remains to be computed for
the surface, traction, and fragment-yield comparisons.
[Clamped correction and nuclear-distribution quadratures](build/flagship-moving-atom/relativistic-mass-comparison/clamped-molecular-breit-pauli.json) ·
[Independent clamped refinement](build/flagship-moving-atom/relativistic-mass-comparison/clamped-molecular-breit-pauli-refined.json) ·
[Four-model energy replay](build/flagship-moving-atom/relativistic-mass-comparison/h2plus-hdplus-mixed-relativistic-energy.json) ·
[Explicit exchange reconstruction control](build/flagship-moving-atom/relativistic-mass-comparison/h2plus-breit-pauli-reflection-control.json)

##### Relativistic density, current, and the moving AIM surface

Use the same effective action for the electron density, electron current,
and state response at each declared relativistic order. For the first
response, write \(H=H_0+\alpha^2 W\) and
\(\psi=\psi_0+\alpha^2\psi_1\). Project the first-order equation onto
the tangent space of the unit-normalized state,
\[
 (H_0-E_0)\psi_1=-(W-\langle W\rangle_0)\psi_0,
 \qquad \langle\psi_0,\psi_1\rangle=0.
\]
The finite-mass HD⁺ response pilot assembles the same Breit–Pauli weak
forms as the energy calculation. It removes the ground-state direction
in the overlap metric and checks the residual of the projected equation.
Use H₂⁺ exchange symmetry to test the axial critical point, then refine
the HD⁺ response in the same physical coordinates.
[Finite-mass Sternheimer pilot](build/flagship-moving-atom/relativistic-mass-comparison/hdplus-N42-breit-pauli-response.json)

The H₂⁺ fixed-separation axial shift is zero by exchange symmetry and
the computed shift is below \(1.2\times10^{-17}\) bohr. The HD⁺ linear
equation residual is below \(2.0\times10^{-15}\) relative on the three
rules tested. Nevertheless the conditional axis shift at \(R=2\) bohr,
including the electron density operator below, is
\(+1.06\times10^{-5}\), \(-1.36\times10^{-5}\), and
\(-8.48\times10^{-6}\) bohr at basis orders 42, 48, and 54. The value and
sign remain unresolved. To test the Coulomb singularity separately,
write \(\psi_1=\psi_{\rm regular}+(U-\langle U\rangle)\psi_0\), where
\(U\) carries the analytic \(1/r\) poles. For an electron and nucleus
of charge \(Z\), reduced mass \(\mu\), and nuclear mass \(M\), equate
the contact coefficients in the response equation. The mass-velocity
and Darwin terms give
\(\pi Z[-\mu(1+M^{-3})+(1+\chi M^{-2})/2]\psi_0\delta(r)\), with
\(\chi=1\) for a proton and \(0\) for a deuteron. Since
\(\Delta(1/r)=-4\pi\delta(r)\), the corresponding pole in \(U\) has
coefficient \(Z\mu[\mu(1+M^{-3})-(1+\chi M^{-2})/2]/2\).
Adding the analytic poles still leaves opposite signs at orders 42
and 48. With a finer order-29 source quadrature, the same two bases
give \(-3.71\times10^{-7}\) and \(+1.40\times10^{-7}\) bohr at
\(R=2\) bohr. Thus source quadrature accounts for much of the earlier
shift. It changes the local response even where the global energy and
linear equation residual agree closely. The order-27 scaled Duffy rule
gives −3.05×10⁻⁷ and −9.64×10⁻⁸ bohr for orders 42 and 48 at the
same separation. The scaled pair agrees on the sign, with a factor-of-three
spread in magnitude. The unscaled refinement still gives opposite signs,
so the geometry shift remains unresolved across quadrature families.
[H₂⁺ reflection control](build/flagship-moving-atom/relativistic-mass-comparison/h2plus-N30-relativistic-charge-axis.json) ·
[HD⁺ order-54 response](build/flagship-moving-atom/relativistic-mass-comparison/hdplus-N54-relativistic-charge-axis.json) ·
[Analytic-pole comparison, order 42](build/flagship-moving-atom/relativistic-mass-comparison/hdplus-N42-pole-subtracted-axis.json) ·
[Analytic-pole comparison, order 48](build/flagship-moving-atom/relativistic-mass-comparison/hdplus-N48-pole-subtracted-axis.json) ·
[Finer source quadrature, order-42 basis](build/flagship-moving-atom/relativistic-mass-comparison/hdplus-N42-q29-relativistic-charge-axis.json) ·
[Finer source quadrature, order-48 basis](build/flagship-moving-atom/relativistic-mass-comparison/hdplus-N48-q29-relativistic-charge-axis.json) ·
[Scaled source, order-42 basis](build/flagship-moving-atom/relativistic-mass-comparison/hdplus-N42-scaled-q27-charge-axis.json) ·
[Scaled source, order-48 basis](build/flagship-moving-atom/relativistic-mass-comparison/hdplus-N48-scaled-q27-charge-axis.json)

Transform the density operator at the same order. In the spin-averaged
electron sector, the leading inverse Foldy–Wouthuysen transformation
gives an upper component \((1-p_e^2/(8c^2))\psi\) and a lower component
\((\boldsymbol\sigma\cdot p_e)/(2c)\,\psi\). Squaring each component,
the second-order terms are
\[\frac{\operatorname{Re}(\psi^*\Delta_e\psi)+|\nabla_e\psi|^2}{4c^2}
  =\frac{\Delta_e|\psi|^2}{8c^2}.\]
Use this electron operator contribution and the state response as
separate entries, then test their combined density. Check the dilute
and near-contact limits against the matched one-center result. For the
physical nucleus, refine the near-contact representation at fixed
nuclear size and carry that sensitivity into the reported surface shift.
Label the species and the position operator used for conditional
densities. For a clamped hydrogenic \(1s\) state, the exact radial
response and the electron density operator reproduce the expansion of
the Dirac density. The check includes the separate contact contribution
to the response equation and first-order normalization.
[Foldy–Wouthuysen transformation](https://doi.org/10.1103/PhysRev.78.29) ·
[Exact one-center density check](build/flagship-moving-atom/relativistic-mass-comparison/atomic-1s-dirac-density-check.json)

The fixed molecular midplane gives a separate volume-integrated
observable at the same separation. Integrating the transformed
density term over the D half-space gives
\(-\tfrac18\int_{z=0}\partial_z\rho_0\,dS\), in units of \(\alpha^2\).
The H-side operator contribution is its opposite. Integrate the state
response directly on each side and divide by the fixed-R electronic
norm, including the first variation of that norm. At \(R=2\) bohr the
order-29 source with the order-42 basis gives a change of
\(+1.007935\times10^{-7}\) electron in the D-minus-H population. The
order-48 basis gives \(+1.007945\times10^{-7}\) electron. This checks
one integral of the local density over a fixed partition. The moving
AIM surface requires its own shape and transport checks.
[Fixed-midplane response, order-42 basis](build/flagship-moving-atom/relativistic-mass-comparison/hdplus-N42-q29-relativistic-midplane.json) ·
[Fixed-midplane response, order-48 basis](build/flagship-moving-atom/relativistic-mass-comparison/hdplus-N48-q29-relativistic-midplane.json)

For a spin-averaged electron in zero vector potential, take the
probability current from the mass-velocity term in atomic units as
\[
 \mathbf j_{\rm mv}=\frac{\alpha^2}{4}\operatorname{Im}
      \big[\psi^*\nabla\Delta\psi-(\nabla\psi^*)\Delta\psi\big].
\]
Its divergence retains \(\alpha^2\operatorname{Im}(\psi^*\Delta^2\psi)/4\):
the mixed gradient terms cancel and \(|\Delta\psi|^2\) is real. Vary the
electric Darwin term of the spin-averaged action. The density term
\(\alpha^2\Delta\rho/8\) comes from integrating the scalar-potential
variation twice by parts. The vector-potential variation gives the
polarization current \(-\alpha^2\partial_t\nabla\rho/8\), whose
divergence cancels the density term's time derivative. In an exact
two-mode moving-interval calculation, these currents and the relative
sweep reproduce the independently integrated cap change. A separate
coupled two-coordinate test varies the gauged orbit–orbit term with
respect to each particle's vector potential and checks the two resulting
currents against the local continuity equation.
[Exact moving-interval current check](build/flagship-moving-atom/relativistic-mass-comparison/breit-pauli-moving-current-check.json) ·
[Exact orbit–orbit action check](build/flagship-moving-atom/relativistic-mass-comparison/orbit-orbit-current-check.json)

On the archived rotational HD⁺ packet at \(R=2\) bohr and fixed body
orientation, take the bounded electron region above the curved AIM
surface \(z=h(s,t)\). Here \(0.02\le s\le0.12002179\) bohr and the top
is \(z=0.15\) bohr. Write \(q=\Delta_e\rho_0/8\) and
\(\mathbf j=-\nabla_e\partial_t\rho_0/8\), with the common \(\alpha^2\)
factor suppressed. Differentiating the moving lower limit gives
\[
 \frac{d}{dt}\int_{\Omega(t)}q\,dV
 =\int_{\Omega(t)}\partial_t q\,dV
 -\int q(s,h(s,t),t)\,\partial_t h(s,t)\,2\pi s\,ds.
\]
On the lower surface the outward oriented area element is
\((\partial_s h\,\mathbf e_s-\mathbf e_z)\,2\pi s\,ds\). Thus the
last term in the cap derivative is the negative of the outward sweep.
For each endpoint, integration of \(\nabla_e\cdot(\nabla_e\rho_0/8)\)
over the volume gives the separate cap check
\(\int_{\partial\Omega}\partial_n\rho_0\,dS/8\).

Over the independently traced endpoint phases \(\pi/2\pm0.002\), the
time-averaged outward relative polarization flux is
\(-2.89368803\times10^{-7}\) in the archived packet normalization,
per atomic time and divided by \(\alpha^2\). The directly integrated cap
rate has the opposite sign. On quadrature orders 14, 20, and 28 the raw
balance remainder is below \(1.1\times10^{-20}\) in the same units.
Quadratic and cubic surface histories through the same caps agree at that
scale. Using the central time alone leaves a remainder of
\(-1.95\times10^{-13}\). Separately, the direct electron mass-velocity
current through the same patch at central time balances its instantaneous
volume rate to \(5.22\times10^{-17}\) in absolute value at order 20.
Both calculations use the archived nonrelativistic state and surface.
[Direct polarization cap and flux ledger](build/flagship-moving-atom/relativistic-mass-comparison/hd-molecular-polarization-balance.json) ·
[Direct mass-velocity ledger](build/flagship-moving-atom/relativistic-mass-comparison/hd-molecular-mass-velocity-flux.json)

For the molecular orbit–orbit term, let \(\mathbf x\) be the electron
position relative to the nuclear center of mass and
\(\mathbf w=\mathbf r_D-\mathbf r_H\). For each physical pair
\(i,j\), set \(K_{ab}(\mathbf r)=\delta_{ab}/r+r_ar_b/r^3\) and
\(\lambda_{ij}=-Z_iZ_j/(2m_i m_j)\) in atomic units, with the
\(\alpha^2\) factor suppressed. The gauged term
\(\lambda_{ij}\operatorname{Re}[(\mathbf p_i\psi)^*\cdot K\mathbf p_j\psi]\)
gives \(\mathbf j_i=\lambda_{ij}K\,\operatorname{Im}(\psi^*\nabla_j\psi)\)
and the corresponding \(\mathbf j_j\) by interchange. For the density
rate from the ungauged Hamiltonian, use
\(W_{ij}\psi=-\lambda_{ij}K_{ab}\partial_{i,a}\partial_{j,b}\psi\).
In its divergence form the differentiated kernel drops out because
\(\partial_a(\delta_{ab}/r)=-r_b/r^3\) and
\(\partial_a(r_a r_b/r^3)=r_b/r^3\) off contact. In the divergence of
the two currents the gradient products also cancel under the imaginary
part because \(K\) is real and symmetric. The surviving Hessian
terms give \(-2\operatorname{Im}(\psi^*W_{ij}\psi)\).
[Molecular orbit–orbit operator, Eq. (3)](https://theor.jinr.ru/~korobov/papers/BPrelcor_PRA06.pdf)

The currents in the internal coordinates are
\(\mathbf j_x=\mathbf j_e-(m_H\mathbf j_H+m_D\mathbf j_D)/(m_H+m_D)\)
and \(\mathbf j_w=\mathbf j_D-\mathbf j_H\). The current
\(\mathbf j_w\) contributes \(\int_{\Omega}\nabla_w\cdot\mathbf j_w\,d^3x\)
to the balance on the fixed-\(\mathbf w\) slice. At the central time on
the same curved patch, the three-pair integrated density rate,
outward \(\mathbf j_x\) flux, and spectator divergence are
\(+1.75068\times10^{-10}\), \(-2.34364\times10^{-10}\), and
\(+5.92953\times10^{-11}\), in the same packet and rate units.
The angular part supplies \(5.42915\times10^{-11}\), or \(91.6\%\)
of the spectator divergence. The total raw residual is below
\(10^{-21}\) at quadrature orders 14, 20, and 28. At order 28,
a five-point derivative of the independently integrated spectator
current agrees within \(1.1\times10^{-20}\). This is the
instantaneous action-induced rate on the common initial state.
[Three-pair orbit–orbit surface ledger](build/flagship-moving-atom/relativistic-mass-comparison/hd-molecular-orbit-orbit-balance.json)

Apply the same conditional balance to the mass–velocity term
\(W_i=-\Delta_i^2/(8m_i^3)\) for the electron, proton, and deuteron.
In internal coordinates
\(\nabla_i=A_i\nabla_x+B_i\nabla_w\), with
\((A_e,B_e)=(1,0)\), \((A_H,B_H)=(-c_D,-1)\), and
\((A_D,B_D)=(-c_H,1)\), where
\(c_D=m_H/(m_H+m_D)\) and \(c_H=m_D/(m_H+m_D)\).
The contribution to the two currents is \((A_i\mathbf j_i,B_i\mathbf j_i)\),
where
\[
 \mathbf j_i=\frac{1}{4m_i^3}\operatorname{Im}
  [\psi^*\nabla_i\Delta_i\psi-(\nabla_i\psi^*)\Delta_i\psi].
\]
In its divergence the two terms with \(\nabla_i\psi^*\cdot
\nabla_i\Delta_i\psi\) cancel and \(|\Delta_i\psi|^2\) has zero imaginary
part. The surviving term is
\(\operatorname{Im}(\psi^*\Delta_i^2\psi)/(4m_i^3)\), opposite the
density rate from \(W_i\). The C17 replay independently integrates the
four \(\mathbf x\) faces, the analytic divergence in \(\mathbf w\), and
the action-induced quartic volume rate. At order 28 the proton and
deuteron outward currents through the AIM face are
\(-1.80672\times10^{-14}\) and \(+4.52312\times10^{-15}\) in the same
coefficient units. Their raw balances are below \(7\times10^{-28}\)
at orders 14, 20, and 28. Recomputing the electron term agrees with
the earlier independent face and volume integrals within
\(1.6\times10^{-16}\) at order 20.
[Three-particle mass–velocity ledger](build/flagship-moving-atom/relativistic-mass-comparison/hd-three-particle-mass-velocity-balance.json)

The common initial-state calculation sets \(\psi_1(t_0)=0\) at the
central phase and switches on the leading spin-independent terms.
The local first-order fixed-domain density rate at that instant is
\(2\operatorname{Im}(\psi_0^*W\psi_0)+\partial_t q\). Real scalar
contact terms have zero imaginary contribution. On the prescribed
moving nonrelativistic surface the integrated cap derivative is
that rate summed over the region minus the outward sweep of \(q\).
Combining the order-28 mass–velocity, orbit–orbit, and polarization
terms gives the cap derivative \(+2.43095612\times10^{-7}\), the
outward relative current \(-2.43154112\times10^{-7}\), and the
spectator divergence \(+5.84999556\times10^{-11}\) in the same units.
The raw sum is \(-1.51\times10^{-17}\). This is an instantaneous
first variation at a common initial state. The finite-time cap check
of the combined terms requires a propagated wavefunction response
and its corrected AIM surface.

Solve the projected Breit–Pauli equation for **both** rotational
eigenstates in the actual archived packet. This uses the original
Hamiltonian and overlap matrices with dimensions 7,115 for \(J=0\)
and 11,200 for \(J=1\). In the \(J=1\) weak form the state is
\(\hat z\cdot(uF+vG)\). The orientation integral of
\((\hat z\cdot A)(\hat z\cdot B)\) is \(A\cdot B/3\) with normalized
rotation measure. Differentiate the vector prefactors as well as
the scalar Sturmian functions before taking this average. The projected
source and separately integrated expectations of the operators give the
same energy coefficients. The order-42 source gives tangent equation
residuals \(4.0\times10^{-16}\) and \(3.1\times10^{-14}\) relative for
\(J=0\) and \(J=1\). The two energy shifts increase the rotational gap by
\(7.35917\times10^{-9}\) hartree. The one-electron fourth momentum moment
and the two contact densities for each state independently agree with
the published three-body values. [Rotational response and quadrature ledger](build/flagship-moving-atom/relativistic-mass-comparison/hd-rotational-breit-pauli-response.json) · [Three-body reference, Table V](https://theor.jinr.ru/~korobov/papers/BPrelcor_PRA06.pdf)

Propagate the dressed \(J=0,1\) superposition by its corrected gap and
trace the conditional electron-density surface at \(R=2\) bohr. The
first-order density includes both dressed amplitudes, their interference,
and the transformed electron density operator. The central axis shifts
by \(-1.59113\times10^{-7}\) bohr. The displacement at the outer radius
\(s=0.12002179\) bohr is \(-1.55949\times10^{-7}\) bohr. These fixed-basis
displacements agree within \(3\times10^{-13}\) bohr across the scaled
order-36 and order-42 rules and the unscaled order-30 quadrature. The
central axis velocity changes by \(-1.51323\times10^{-11}\) bohr per
atomic time, about \(9.4\%\) of the unperturbed speed. Over the same
\(20.016\)-atomic-time cap interval the direct first-order correction to
the average cap rate is \(-4.95093\times10^{-11}\) in the conditional
packet normalization. Each cap uses its own retraced surface. This
fixed-\(R\) electron-density selector is distinct from the
mass-weighted all-particle surface used for the earlier current ledgers.
The finite-time flux comparison must use this electron surface with
its own sweep, spectator divergence, and computed pointwise Galerkin
defect. The source quadratures were refined at fixed rotational basis.
[Retraced electron surface and integrated caps](build/flagship-moving-atom/relativistic-mass-comparison/hd-rotational-relativistic-electron-caps.json)

The finite-time ledger on this corrected electron surface includes the
local Galerkin source. Define
\(\mathscr R=H\psi-i\partial_t\psi\), evaluated by applying the differential
Hamiltonian on the same dressed packet used for the caps. Then
\(\partial_t\rho_{\rm Schr}=2\operatorname{Im}(\psi^*H\psi)
-2\operatorname{Im}(\psi^*\mathscr R)\). In the first term the
Hamiltonian currents give minus the divergences in both \(\mathbf x\)
and \(\mathbf w\). The polarization density and current obey their
separate continuity identity. For the moving electron region
\(\Omega(t)\) at \(\mathbf w=\mathbf w_0\), differentiation of the
lower limit \(h(s,t)\) contributes
\(-\int 2\pi s\,\rho(s,h(s,t),t)\,\partial_t h(s,t)\,ds\).
Integrating the \(\mathbf x\) divergence by parts over \(\Omega(t)\)
gives \(+\int_{\partial\Omega}\mathbf j_x\cdot n\,dS\) on the left
of the balance. The two terms therefore give
\[
 \frac{d}{dt}\int_{\Omega(t)}\rho\,d^3x
 +\int_{\partial\Omega(t)}(\mathbf j_x-\rho\mathbf v_\Sigma)\cdot n\,dS
 +\int_{\Omega(t)}\nabla_w\cdot\mathbf j_w\,d^3x
 =-2\int_{\Omega(t)}\operatorname{Im}(\psi^*\mathscr R)\,d^3x.
\]
Use independent traced caps for the first term. For the side and sweep,
interpolate the independently traced central and intermediate
surfaces in time. A held-back time agrees with the interpolated
surface within \(6.1\times10^{-16}\) bohr in the archived tests.

For the original rotational basis the cap-rate correction is
\(-4.95093019\times10^{-11}\) and the time-integrated current and
source terms give \(-4.95093019\times10^{-11}\) as an average rate.
At the finest rule their raw difference is
\(-6.36\times10^{-20}\), in the conditional packet normalization per
atomic time. The three finer spatial rules and a half perturbation step
give residuals below \(6\times10^{-19}\) in absolute value.
The local Galerkin source itself contributes
\(-1.56850\times10^{-7}\) to the first-order average rate, about 3,200
times the cap-rate correction. It is canceled mainly by the
first-order outward relative current. The \(J=0\) and \(J=1\) pieces
of that source are \(-1.16381\times10^{-7}\) and
\(-4.04686\times10^{-8}\).

Enlarging only \(J=0\) changes the integrated source to
\(+2.22217\times10^{-8}\) at basis order 42 and
\(-9.13037\times10^{-8}\) at order 48 with scaled source quadrature.
Order 48 with unscaled source quadrature gives
\(-6.95520\times10^{-8}\). The directly integrated cap-rate
corrections across these cases span \(-4.96680\times10^{-11}\) to
\(-4.94540\times10^{-11}\), in the same units.
Thus the finite-basis transport identity is verified and the
source-free relativistic current remains unresolved. Resolve the local
state defect for both rotational sectors before interpreting these currents
as the physical transport prediction.
[Finite-time caps, currents, and Galerkin source](build/flagship-moving-atom/relativistic-mass-comparison/hd-relativistic-electron-finite-balance.json)

##### Coalescence terms in both rotational responses

Separate the singular pair terms before solving for the smooth remainder.
For a pair with Coulomb charge product \(q_iq_j=P\), reduced mass \(\mu\),
and isotropic cusp \(f(r)=f(0)(1+\mu P r+\cdots)\), write the lift as
\(U(r)=e^{-\kappa r}(C/r+B\log(r/a_0))\). The pole coefficient equates
the delta functions in \(Wf+(H_0-E)Uf\). From
\(\Delta(1/r)=-4\pi\delta\), the kinetic action of the lift contributes
\(+2\pi C f(0)\delta/\mu\). The remaining isotropic terms in
\(Wf+(H_0-E)Uf\) at order \(r^{-2}\) are
\[
 \left(-\frac{\mu P^2}{m_i m_j}+CP-\frac{B}{2\mu}\right)\frac{f(0)}{r^2}.
\]
The first term comes from contracting the transverse kernel with the
cusp Hessian. The second comes from differentiating the product \(Uf\)
and the third from \(\Delta\log r=1/r^2\) off contact. This gives
\(B=2\mu(CP-\mu P^2/(m_i m_j))\). The one-center infinite-nuclear-mass
limit gives \(C=Z/4\) and \(B=-Z^2/2\), matching the atomic response.
[Prior transformed Breit–Pauli response for the two-center problem](https://arxiv.org/abs/1304.4543)

For the independent differential projection, integrate over the
exterior of a ball of radius \(\delta\) about the coalescence.
Integration by parts of the kinetic term gives
\[
 \int_{r>\delta} T\left(-\frac{\Delta(Uf)}{2\mu}\right)
 =\frac{1}{2\mu}\int_{r>\delta}\nabla T\cdot\nabla(Uf)
 -\frac{1}{2\mu}\int_{r=\delta} T\,\partial_n(Uf)\,dS.
\]
The normal on the inner sphere points toward the contact.
Its last integral contributes \(-2\pi C T(0)f(0)/\mu\) in the limit.
Adding the analytic delta contribution restores the weak form.
The logarithmic term has a vanishing sphere contribution.
Squaring the Duffy coordinate that approaches the pair contact
resolves the logarithmic endpoint in both projections. In the original
order-42 rule the weak and differential projections of the lift onto
the ground state gave approximately \(-7.5\times10^{-6}\) and
\(+7.5\times10^{-6}\) in the energy coefficient. With the squared
coordinate both fall below \(3.1\times10^{-10}\) in absolute value.

Include the lifted wavefunctions and their analytic derivatives in
both rotational states, retrace the conditional electron surface,
and evaluate the same finite-time ledger. On the original rotational
bases, the \(1/r\) lift alone reduces the integrated defect from
\(-1.56850\times10^{-7}\) to \(-6.96\times10^{-10}\).
The pole and isotropic logarithm with the squared rule give a defect
of about \(+1.97\times10^{-10}\), an improvement by roughly 800.
The cap-rate correction is \(-4.94612\times10^{-11}\) in the same
conditional normalization per atomic time. The integrated defect
still exceeds that correction by about a factor of four.
For the first nonspherical terms, let \(k=\mu P\),
\(\mathbf a\) be the coefficient of \(\mathbf r\) in the regular part
of the unperturbed wavefunction, and
\(\mathbf y=\mathbf r_\ell-(m_i\mathbf r_i+m_j\mathbf r_j)/(m_i+m_j)\)
be the spectator coordinate. With
\(S_3=m_i^{-3}+m_j^{-3}\) and
\(G=(-m_i^{-2}+m_j^{-2})/(m_i+m_j)\), the local \(l=1\) lift is
\[
 -\left(C+\frac{\mu k S_3}{2}\right)\hat r\cdot\mathbf a
 -\mu k G\,\hat r\cdot\nabla_y f(0,\mathbf y).
\]
The first part cancels the inverse-square coefficient of the \(p\)-wave
cusp. The second cancels the mixed derivative of the spherical cusp
and spectator gradient. Both cancellations were checked symbolically.
In the molecular implementation the two coefficients are evaluated
at fixed \(\mathbf y\). Exactly one perimetric coordinate varies at
coalescence, so the two frozen Sturmian directions can be contracted
before integration. For the regular angular coefficient, differentiate
the prefactors and the two distances that are nonzero at contact.
Independent paired directional samples of the amplitude verify the resulting
angular coefficient to \(2.6\times10^{-11}\) in wavefunction units.
Away from contact the angular continuation uses the local Sturmian
exponential and a cutoff \([|\mathbf y|^2/(|\mathbf y|^2+r^2)]^2\),
which approaches one at a pair contact with nonzero spectator distance.

The full angular lift gives a cap-rate correction of
\(-4.94616\times10^{-11}\). At screening \(\kappa=1\) bohr\(^{-1}\)
the integrated Galerkin defect falls by another factor of 16 to
\(+1.21888\times10^{-11}\). Its \(J=0\) and \(J=1\) contributions
are \(-1.59935\times10^{-11}\) and \(+2.81824\times10^{-11}\).
The outward relative current is \(-6.40281\times10^{-12}\).
The radial and angular spectator divergences are
\(+2.26194\times10^{-11}\) and \(+4.54339\times10^{-11}\).
The raw balance closes below \(7\times10^{-19}\) for the weak and
differential projections, angular quadrature orders 34–48,
and the half perturbation step. All rates use the conditional
packet normalization per atomic time.

Changing the screening from 0 to 2 bohr\(^{-1}\) leaves the cap-rate
correction within \(2\times10^{-16}\) of the order-42 result, while
the sum of the outward relative currents over all four faces ranges
from \(-1.19737\times10^{-11}\) to \(+1.84099\times10^{-13}\).
The interatomic face alone gives a negative correction throughout.
The residual source varies with the screening.
[Pole and logarithm finite-time balance](build/flagship-moving-atom/relativistic-mass-comparison/hd-contact-enriched-finite-balance.json)
· [Nonspherical contact and finite-time current checks](build/flagship-moving-atom/relativistic-mass-comparison/hd-angular-contact-finite-balance.json)

##### Rotational basis refinement of the HD⁺ current

Assemble the perimetric Hamiltonian and overlap from the exact
rational operator polynomials and one-dimensional Sturmian moments.
At the original basis sizes the relative Frobenius differences from
the archived Hamiltonians are \(4.02\times10^{-15}\) for \(J=0\)
and \(2.29\times10^{-14}\) for \(J=1\). The overlap differences are
below \(1.4\times10^{-16}\). Enlarge both rotational bases at the
same nonlinear scales. At \((N_{J=0},N_{J=1})=(54,49)\) the
dimensions are 23,276 and 35,210 and the nonrelativistic energies are
\(-0.5978979686103563\) and \(-0.5976981281936452\) hartree. Both
are within \(1.5\times10^{-12}\) hartree of Table III of the
independent three-body reference. The refined solve uses the archived
CODATA 2018 masses.
The enlarged matrix packets include residuals for both eigenpairs.
[Published three-body energies, Table III](https://theor.jinr.ru/~korobov/papers/BPrelcor_PRA06.pdf#page=2)

Use the complete nonspherical contact response on each enlarged
state and preserve the original physical cap times. The \(J=0\)
and \(J=1\) phases are aligned on their common Sturmian basis so
that the molecular orientation and preparation agree across the
refinements. The pinned \(J=1\) response system at dimension 35,210
is positive definite after removal of the ground-state direction.
A symmetric Cholesky factorization yields a relative tangent
residual below \(3\times10^{-14}\) for source quadrature order 42
and \(\kappa=1\) bohr\(^{-1}\).

| Basis orders \(N_{J=0},N_{J=1}\) | Cap-rate correction | All four faces, outward relative current | Interatomic face, outward relative current | Integrated Galerkin defect |
| --- | ---: | ---: | ---: | ---: |
| \(42,39\) | \(-4.94638\times10^{-11}\) | \(-1.86432\times10^{-11}\) | \(-7.70099\times10^{-13}\) | \(+4.17162\times10^{-13}\) |
| \(48,44\) | \(-4.94639\times10^{-11}\) | \(-1.71048\times10^{-11}\) | \(-7.95817\times10^{-13}\) | \(+2.01127\times10^{-12}\) |
| \(54,49\) | \(-4.94639\times10^{-11}\) | \(-1.75434\times10^{-11}\) | \(-7.81303\times10^{-13}\) | \(+1.57638\times10^{-12}\) |

These rates include the physical \(\alpha^2\) factor in the conditional
packet normalization per atomic time. The interatomic value includes
its own surface sweep. On the largest basis, the 0–2 bohr\(^{-1}\)
screening tests give \(-7.86619\times10^{-13}\) to
\(-7.75902\times10^{-13}\) through that face and
\(-1.86033\times10^{-11}\) to \(-1.64876\times10^{-11}\) over all
four faces. Both corrections are negative across the enlarged
bases and screening values tested. Raising source quadrature
order 42 to 48 at \(\kappa=1\) changes the interatomic number current
by about \(5.0\times10^{-19}\). The differential source projection
and half perturbation step reproduce the same interatomic current
to \(3\times10^{-19}\). The raw balances retain the Galerkin term
and close to \(1.1\times10^{-18}\) across these runs. This test concerns the bounded, fixed-\(R\)
electron-density surface.
[Refined rotational states and finite-time currents](build/flagship-moving-atom/relativistic-mass-comparison/hd-rotational-basis-finite-balance.json)

Obtain the current by coupling the same effective action to the
electromagnetic potential and varying that coupling. Verify the local
continuity equation with the same density and declared sources. On
one propagated state, trace the corrected AIM surface, compare its
normal speed with a phase-displaced or time-displaced trace, and integrate
both time caps, the outward relative current, and sources. Repeat at
two resolutions and compare with the clamped Dirac control at matched
conditions. Keep the density operator, current, and surface sweep
individually inspectable in the replay.

#### Electron and all-particle surface selectors

On the same finite-mass state and in the same frame, trace the surfaces
selected by the electron density and by
\(\Gamma_{\rm MC}=\sum_s(m_e/m_s)\rho_s^{(1)}\) in the nonrelativistic
model. With a common orientation and outer cutoff, independently
integrate the signed charge and momentum between the surfaces. Verify
that this region accounts for the differences in the two cap and flux
ledgers. Record any topology change when a matching basin ceases to
exist. On the driven trajectory, compare both partitions with the same
independent outgoing fragment projection. Keep relativistic electron
density \(J_e^0\) species-labeled in the corresponding comparison.

#### Transfer between the two molecular ions

Fit a reduced dynamics model on H₂⁺ using a declared set of preparations
and symmetry-related pulses. Compare a model that uses instantaneous
subsystem quantities with one that also uses the past relative flux
through the AIM surface. Freeze all fitted parameters before changing
the nuclear masses and exchange constraints to those of HD⁺. Evaluate
both models on the same held-out HD⁺ inputs against independently
projected fragment yields and the regional balance. Report which
predictions transfer and the error from changing the retained history
window. Use the same input interval and observables for both models.

## Lengyel graphics and spacetime atlas for the molecular ions

- [ ] **H₂⁺ symmetry and HD⁺ curvature.** Reflect the symmetric H₂⁺ reference in its
  interatomic plane with a flector. Show the exchanged basins, signed normals,
  density-Hessian directions, and projected stress. Show the intermediate pose
  for a pair of hinged mirrors and a pair of parallel mirrors, yielding a rotor
  of twice the angle and a translator of twice the spacing. Apply the same
  display transforms to HD⁺ and compute its curved surface, species densities,
  and traction from the verified HD⁺ state. Label the geometry controls and
  the physical isotope comparison. [Lengyel’s flectors](https://rigidgeometricalgebra.org/wiki/index.php?title=Flectors)
  - [x] Preview the single, hinged, and parallel mirror transformations in
    the browser and verify them in Lengyel's native Wolfram implementation.
    [Ion atlas preview](build/flagship-moving-atom/visuals/ion-atlas/index.html) ·
    [Native comparison](build/flagship-moving-atom/visuals/ion-atlas/flector-check.json)
- [ ] **One selectable moving face.** Link a bond path, its critical point and
  adjoining basins to a selectable oriented face. Open with the archived
  H₂⁺ electron surface. Show the tangential \(\nabla J^0\), current crossing,
  surface speed, and signed relative flux \(\mathbf j\cdot n-J^0v_n\). Replay
  the 17.6% inward sweep contribution along with both time caps, every side
  face, the source, and raw residual. Show the curved HD⁺ face and its cap
  changes and fluxes from the verified isotope calculation. Let the reader
  select electron density, species densities, the mass-weighted field, and
  a joint-density view with its conditioning event labeled.
  [H₂⁺ archived moving-patch replay](#first-moving-patch-replay)
  - [x] Preview the three short-separation HD⁺ proton meridians and the signed
    finite-basis axial momentum ledger. The browser, TikZ plate, and text
    edition use the same state-checked trace and independent force integral.
    [HD⁺ proton preview](build/flagship-moving-atom/visuals/ion-atlas/index.html#proton) ·
    [TikZ plate](build/flagship-moving-atom/visuals/ion-atlas/ion-atlas-plate.pdf)
- [ ] **Spacetime motor and observer views.** Compose a rotation, Lorentz boost,
  and spacetime translation for the relativistic archive. Transform the
  original worldtube, caps, current, and directed surface together, then
  verify the same \(\int_W J^\mu d\Sigma_\mu\) through the same geometric
  face and compare stress projections in both frames. Show tilted simultaneity
  slices. Give the reader a separate action to recompute the partition from
  the observer's density and spatial slices. Label which model supplies each
  view. [Projective spacetime mapping](AIM_GRAPHICS_MAP.md#projective-spacetime) · [Lengyel’s relativistic quaternions](https://terathon.com/blog/relativistic-quaternions.html)
- [ ] **Topology, punctures, and operators.** Track persistent critical points
  as curves and persistent bond paths as sheets. Show verified events where
  objects appear, disappear, or reconnect, with a view for isolated rank-four
  spacetime critical points. Use elliptic-umbilic and swallowtail examples to
  teach higher-order spatial degeneracies. Show the shared flux cancel when
  adjoining basins are merged and draw the outward normal into a nuclear
  puncture. On a selected patch, resolve traction into normal and shear,
  shift the torque origin, and use the oscillator fixture to show momentum
  transport at zero particle flux. Pair a nucleus-centered rotation with a
  conformal dilation of scale \(s\) and show the \(s^{-3}\) density scaling
  that preserves population. Display bulk and boundary responses to state or
  domain variations through the established orders. Give physical time and
  variation amplitude independent controls. [Lengyel’s conformal poster](https://projectivegeometricalgebra.org/confgeomalg.pdf) · [Bader et al., Quantum Topology](https://doi.org/10.1002/ijch.198000003)
- [ ] **Common data and reader formats.** Index all 162 Bader symbol rows and
  show the same oriented face in TikZ, the browser, a spacetime section, and
  a plain-text replay. Provide synchronized spatial views from 0D to 3D,
  reviewed stills, video, and the signed balance. Include an optional ECG
  basis overlay with the corresponding convergence history. Bind each view
  to one AIM object with the archived state, time, geometry, frame, signs,
  units, and error bounds. Verify shared quantities across the paper,
  browser, side-by-side video, volumetric, and text views, each with its
  declared reduction and synchronization. Offer named choices for sections,
  projections, and marginals when each has a defined physical meaning.
  [Object-to-medium mapping](AIM_GRAPHICS_MAP.md#one-aim-object-across-media) · [Bader visual crosswalk](BADER_VISUAL_COVERAGE.md)
- [ ] **Real algebra end-to-end.** Test the conjecture that real operator
  algebra supplies the full AIM calculation, ECGs supply basis data where
  converged, and Lengyel's algebra supplies the geometric representations.
  Use dyadic results as independent comparisons for all stress components
  and signed balances through scientific review.
  [Witt stress encoding and test](AIM_GRAPHICS_MAP.md#real-algebra-from-state-to-atlas)

The screw motor is a reusable teaching control for the rigid geometry. A
rotation about a line and translation along it commute. In the ideal helical
crystal example, three applications of a \(120^\circ\) rotation and rise
\(a/3\) give translation by \(a\), with the marked traction arrow back in its
initial orientation. Compute one basin under the declared screw symmetry and
project the copies. Color that basin, mark the traction patch, and draw the
patch's off-axis helical trace. Mark the intermediate animation frames as
interpolated poses and the stops as symmetry-equivalent states. For a later
molecular torsion example, align the fragment with the motor and retrace
its interatomic surface from the resulting electronic
state. [Lengyel’s screw construction](https://terathon.com/blog/symmetries-pga.html)

## Research priorities

1. **Establish a common numerical benchmark.** Compare QTAIM, Multiwfn, and critic2 on the same water and
   LiH wavefunctions. Preserve the raw critical-point, population, kinetic, and convergence results.
   C17, native Wolfram Language, and WL+C parity checks cover implementation agreement.
2. **Use moving atomic basins as the common interface.** The state provider supplies analytic density jets,
   current, stress, and sources with the frame and conventions declared. The integrator supplies the slice
   basins, physical surface velocity, and the signed balance on each face. Start the molecular demonstration
   with H₂⁺ symmetry and HD⁺ finite-mass controls. Check an HD⁺ rotational transition independently before
   interpreting moving-basin transport in a dissociation calculation. Resolve outgoing channels independently
   of the basin integration.
3. **Join the chemical Lagrangian sectors on the same state.** Add the projected Dirac, quantum-nuclear,
   and Maxwell terms with their current and stress definitions. Evaluate the matched dyadic and
   \(\mathcal G_{\rm chem}\) operators using that state and the same geometry and quadrature. Use the
   resulting term-by-term balances and independent molecular convergence checks as the evidence for a
   full-\(\mathcal L_{\rm chem}\) result.

### Flagship comparison and benchmark order

1. **H₂⁺ → HD⁺.** Verify quantum-proton stress through the H₂⁺
   symmetry plane, with independently computed cap change, traction,
   and Coulomb force. Then use the HD⁺ interatomic surface to measure
   what changes when the nuclear masses differ and the surface can move.
2. **H₂ → HD → HeH⁺.** Repeat the symmetry-to-isotope comparison for
   neutral H₂ and HD with both electrons and both nuclei in the calculation.
   Use HeH⁺ as the next two-electron benchmark, with unequal nuclear charges.
3. **Lead with one reproducible moving-atom result.** Archive the
   state, boundary, cap changes, fluxes, and sources together. Include
   the frame, sign conventions, quadrature, input hashes, and an
   executable balance replay.
4. **Use cusp-conditioned ECGs as the shared correlated-matter primitive.**
   Establish the clamped and finite-mass cases on H₂⁺ and HD⁺ before
   moving to the two-electron ladder. Keep the separable two-center
   prolate calculation and the three-body perimetric calculation as
   independent references.
5. **Build the paired visual tracks.** Carry the dyadic and
   geometric-algebra descriptions through one geometry, notation,
   and signed observable. Map every row of Bader’s symbol table to a
   static or dynamic representation, including the effect of each
   operator. Mark additional spacetime and multicomponent symbols and
   give each a rendering primitive.
   [Graphics map](AIM_GRAPHICS_MAP.md)
   · [Bader visual crosswalk](BADER_VISUAL_COVERAGE.md)

### Candidate benchmark with classical fluorine and a quantum proton

Use gas-phase bifluoride, \(\mathrm{FHF^-}\), for first tests of the
electronic–protonic action with two classical nuclei. Fix the F–F
separation near equilibrium and at a stretched geometry. The equilibrium
reference is a strongly anharmonic, symmetric single well, and the
stretched reference at \(2.66\) Å tests a delocalized doublet and its
tunnelling splitting. A static symmetry-plane density and a transfer
probability are distinct observables. For dynamics specify a localized
packet, bias or drive, and archive the proton population change and
directed flux. Keep neutral \(\mathrm{F+HF}\) exchange as an open-shell
reactive-scattering problem with separately defined channels and
electronic surfaces.
[FHF⁻ potential and spectra](https://pubs.acs.org/doi/10.1021/jp3123677) ·
[NEO and Fourier-grid stretched reference](https://par.nsf.gov/servlets/purl/10274762#page=10) ·
[Neutral F + HF exchange](https://pmc.ncbi.nlm.nih.gov/articles/PMC387942/)

The all-electron single-proton wavefunction has 21 active particles with
classical fluorines. Use a small correlated electronic subspace for the
ECG test and check its proton density, gap and asymptotic fragment
energies against broader electron–proton correlation. Use NEO–CCSD or
multicomponent CI as the joint-state rival. The published CASSCF
comparison for FHF⁻ found significant density errors even with a large
electronic active space. A proton grid on a converged electronic
potential provides a separate proton-sector reference.
[Multicomponent CASSCF/CC density comparison](https://pubs.acs.org/doi/10.1021/acs.jctc.0c01191) ·
[All-electron NEO-DFT setup](https://neo-6ada1e.gitlab.io/NEO-DFT/FHF/)

Build the nonrelativistic \(\mathcal L_{\rm chem}\) model from the same
electron–proton Hamiltonian, fluorine trajectories and couplings for
every comparison for which they are available. For prescribed classical
trajectories keep the force and work terms explicit. For dynamical
fluorine nuclei include their kinetic action and derive the forces by
variation. Include the current or source terms associated with a
nonlocal projection or pseudopotential when used. Carry the resulting
densities, currents and stress flux through \(\mathcal G_{\rm chem}\)
on a common oriented region. In a Lengyel spacetime chart draw the
fluorine worldlines, a proton-density slice and the directed surface
swept by the dividing plane. With \(J_p=(c\rho_p,\mathbf j_p)\) the
worldtube blade returns \(\mathbf j_p\cdot n-\rho_p v_n\) per
unit spatial area and time after the corresponding \(c\)-normalization.
The plot shares signs with the regional ledger.

### When to change the correlated-matter representation

Set the target error from the decision the calculation supports. For the
bifluoride pilot, keep the equilibrium and stretched F–F geometries fixed
between methods. Compare the H/D gap, proton density at the dividing
surface, species populations, and, for the driven case, the integrated
relative flux and its direct population check. Add the force and stress
terms when assessing the regional action. Use absolute error at a
symmetry-imposed zero. Report the density, flux and stress convergence
separately from the total energy.

Record the basis count \(K\), retained overlap rank, active particle
count, matrix build time, solve time, peak memory and the change in each
target observable under basis and cusp or tail refinement. Track the
part of the calculation that consumes the time. A dense calculation
stores \(K^2\) entries per matrix and evaluates \(K(K+1)/2\) distinct
real-symmetric matrix elements. The 14,000-function LiH and LiH⁻ study
illustrates the scale for six or seven active particles. Direct
antisymmetrizer sums grow steeply with the number of identical
particles. Use available spin and spatial symmetry before assessing
that cost.
[Seven-particle calculation](https://sergiybubin.org/docs/publications/nasiri_mp_120_e2065375_2022.pdf) ·
[ECG method and costs](https://doi.org/10.1103/RevModPhys.85.693)

| Observed limitation | Test or change that addresses it |
| --- | --- |
| Stable energy and unstable contact, stress or distant amplitude | Compare a cusp-conditioned or asymptotically matched state. Retain the analytic Gaussian kernels in the part of the state where they converge. Use a converged proton grid or independent inner equation as a local check. |
| Nearly dependent functions and changing density when the overlap threshold changes | Use the spectrum of the normalized overlap to inspect the retained rank. Target additional functions at the deficient geometry or coordinate. Compare to a multicomponent orbital expansion if rank growth stalls. |
| Joint electron–proton basis optimization or exchange sums dominate | Compare NEO–CCSD for predominantly single-reference correlation and multicomponent CI or DMRG for competing configurations. Include the proton position and transverse motion in the active space, and converge electron–proton excitations against the density. |
| Extended environment dominates the number of quantum coordinates | Embed the converged electron–proton active region. Keep selected light nuclei quantum and the remaining environment classical or mean-field, with their forces and work in the regional ledger. |
| Proton transfer couples a few electronic states or outgoing channels | Use coupled electronic channels and a grid or scattering representation for proton motion. Preserve derivative couplings and count absorber or exterior flux in the balance. |

Use \(\mathcal L_{\rm chem}\), \(\mathcal G_{\rm chem}\) and the same oriented
Lengyel face data to compare the physical outputs wherever the models
share them. A grid on a prescribed electronic surface benchmarks proton
motion within that surface. A joint matter solver is needed to check
joint electronic and protonic traction. Record the Hamiltonian and
boundary terms for every switch.
[All-particle DMRG](https://pubmed.ncbi.nlm.nih.gov/32486651/) ·
[Multicomponent CCSD gradients and proton density](https://pmc.ncbi.nlm.nih.gov/articles/PMC13564356/)

### Shared matter representation

An explicitly correlated Gaussian has a quadratic form in the active
particle coordinates, with off-diagonal blocks for joint correlations.
Apply the spatial and exchange projectors for the modeled species to
the matter expansion. Treat cusp conditioning as part of the matter
representation, with the coalescence condition supplied by the model
Hamiltonian. For a point-Coulomb Schrödinger model, report the pair
cusp residual and test contact and stress separately from energy.

Use the same density, current, stress, and balance interfaces for
three choices of active coordinates.

| Nuclear treatment | State calculation |
| --- | --- |
| Clamped | Fix the nuclear positions as parameters. Refine the electronic expansion independently of the number of clamped geometries. |
| Selected quantum nuclei | Include the chosen nuclei in the joint expansion, with their physical masses and kinetic operators. The other nuclei may remain clamped or enter through a specified embedding. |
| Fully coupled matter | Include every nucleus in the joint expansion, with exchange and spin sectors declared. |

For a normalized three-dimensional Gaussian nuclear packet proportional
to \(\exp[-|\mathbf R-\mathbf R_0|^2/(2\sigma^2)]\), the free nuclear
kinetic expectation is \(3\hbar^2/(4M\sigma^2)\). The clamped calculation
therefore enters through a fixed coordinate in the Hamiltonian. A
heavy-mass convergence test should compare conditional electron
observables at the same geometry through the mass ramp and permit
separate refinement of the electronic basis and finite-mass nuclear
packet. The absolute orientation, the center-of-mass prescription,
and conditional versus marginalized densities must be recorded.

Keep the specialized solvers in the benchmark pipeline. At fixed \(R\)
the one-electron point-Coulomb Schrödinger equation separates in prolate
spheroidal coordinates. Refine that solution to the precision needed
for the clamped energy, density derivatives, and basin check. At
physical nuclear masses the coupled three-body Hamiltonian requires
the independent perimetric solution, including its basis and
quadrature error. Prolate charts also give an independent integration
route on shared geometries. A chart agreement checks quadrature, and
a comparison between independently solved states checks the matter
representation.

The first clamped test at \(R=2\) bohr independently solves the radial
and angular prolate equations by matching their separation
eigenvalues. The shared H₂⁺/HD⁺ energy is
\(-0.6026342144948\) hartree, within \(3.5\times10^{-11}\) hartree of
the archived mass-ramp endpoint. At the final quadrature, a matched
Gaussian pilot with the correct spherical-average Coulomb cusp reduces
the energy error from \(192\) to \(68.6\) microhartree. Its axial
midpoint density curvature still differs from the separated reference
by \(9.84\%\), so the clamped density-derivative gate stays open.
[Clamped benchmark output](build/flagship-moving-atom/ecg-primitives/clamped-prolate-gaussian.json)
· [Replay source](build/flagship-moving-atom/ecg-primitives/clamped_prolate_gaussian.py)

Lean checks the Cartesian completed-square identity, positivity of the
remaining exponent after eliminating a coordinate, and the displaced
Gaussian form at a fixed nuclear coordinate. These statements concern
the algebra of the primitive and leave accuracy of specific expansions
to the numerical benchmarks.
[Lean prototype](build/flagship-moving-atom/ecg-primitives/ECGPrimitive.lean)

The Gaussian expansion supplies the matter state for
\(\mathcal L_{\rm chem}\). Derive its current and stress from the same
matter action and retain the electromagnetic field action and its
coupling explicitly in the joined calculation. For larger systems the
same representation can support embedded correlated subproblems.
A twelve-water benchmark could promote selected protons to active
coordinates. A uranocene benchmark would first require a defined
relativistic electronic active space and core model. Both are later
scale tests.
[ECG review](https://doi.org/10.1103/RevModPhys.85.693)
· [Selected quantum nuclei in water clusters](https://doi.org/10.1021/acs.jctc.6c01732)

### Exporting matter fields and subsystems

At a fixed time, the matter provider supplies a declared scalar field
and its derivatives. In the unconditioned Gaussian case, integrating
the spectator coordinates in each primitive pair gives Gaussian
terms in ordinary space. The total density includes cross terms,
whose weights may have either sign. Cusp factors and angular
projections can instead be evaluated through the same interface.
The atomic basin \(\Omega_A\) is the set of initial positions whose
gradient-ascent paths end at its attractor. The IAS is determined
from the full field by \(\nabla\Gamma\cdot n=0\).
An exact midplane follows from reflection symmetry for H₂⁺. An
HD⁺ surface requires tracing the separatrix of the field in the
chosen frame.

For each Gaussian density term, write the exponent in homogeneous
coordinates \(\bar{\mathbf r}=(\mathbf r,1)^T\). For its center \(m\)
and positive precision matrix \(D\),
\[
 (\mathbf r-m)^T D(\mathbf r-m)=
 \bar{\mathbf r}^{\,T}
 \begin{pmatrix}D&-Dm\\-m^TD&m^TDm\end{pmatrix}
 \bar{\mathbf r}.
\]
The matrix transforms by \(K\mapsto H^{-T}KH^{-1}\) under a
homogeneous scene transformation \(H\). Lengyel's rigid
projective geometry can represent scene points, bond segments,
planes, and the local tangent planes of a curved IAS. The
Gaussian matrix is the scalar field term's exponent. A tessellated
IAS for general viewers can carry its source, normals, coverage, and
zero-flux residual alongside it.
[Lengyel's rigid and conformal geometric algebras](https://projectivegeometricalgebra.org/)

Give matter a translucent rendering by accumulating column density
along each ray. For an arbitrary region \(\Omega(t)\) with indicator
\(\chi_{\Omega(t)}\), use
\[
 \alpha_{\Omega}(r,t)=1-\exp\!\left[-\kappa
   \int_r \chi_{\Omega(t)}(\mathbf x)\,\rho(\mathbf x,t)\,ds\right].
\]
For an unrestricted unconditioned Gaussian term, or a ray segment
bounded by an independently located intersection, the integral can
be computed by completing the square in the ray parameter and
using error functions. Accumulate all signed primitive-pair terms
before converting to opacity. The region mask can describe one
basin, a union of basins, a punctured region, or a time slice of a
moving subsystem. Draw the IAS and sample its flux from the same
geometry. If a display softens the mask at an edge, retain the
original indicator for populations and balance integrals.
[Absorption model for direct volume rendering](https://www.osti.gov/servlets/purl/10116963)

A manufactured odd two-center state tests the signed accumulation on
full and clipped rays. The analytic column agrees with direct
quadrature to \(1.2\times10^{-16}\) in the fixture, and its nodal
plane has zero column density for a viewing ray contained in the
plane. Dropping negative pair terms makes the node visible as a
spurious opaque cloud.
[Ray test](build/flagship-moving-atom/ecg-primitives/gaussian-subsystem-ray.json)

#### Current lines and moving boundaries

Export the density and orientation-conditioned current from the same
time-dependent state, with units, species, frame, and conditioning
explicit. In a field-free nonrelativistic sector, the current comes
from the imaginary part of the state times its spatial derivative,
contracted over spectator coordinates. For real ECG primitives
\(g_i\), the current contains the antisymmetric pairs
\(\operatorname{Im}(c_i^*c_j)(g_i\nabla g_j-g_j\nabla g_i)\) for
\(i<j\). The pair amplitudes and phases carry different information.
For a Dirac sector, export its Dirac current from the spinor instead.

The density-gradient paths identify atoms and bond paths. Instantaneous
current streamlines follow \(d\mathbf x/ds=\mathbf j(\mathbf x,t_0)\)
at a stated time \(t_0\). For a time-dependent source-free continuity
law, probability-flow traces follow
\(d\mathbf x/dt=\mathbf j(\mathbf x,t)/\rho(\mathbf x,t)\) wherever
\(\rho>0\). End those traces where the velocity ceases to be resolved
near a node. If density is conditioned on a moving chart or projected
state, archive its source term alongside the current and label those
flow traces accordingly.

For a moving subsystem, give the surface its laboratory-frame normal
velocity \(v_n\). A face color can show the signed outward relative
flux \(j_n-\rho v_n\), where \(j_n=\mathbf j\cdot\mathbf n\). The
particle balance is
\[
 N(t_1)-N(t_0)
 +\int_{t_0}^{t_1}\!\int_{\partial\Omega(t)}
 (j_n-\rho v_n)\,dS\,dt
 =\int_{t_0}^{t_1}\!\int_{\Omega(t)} s\,dV\,dt .
\]
Keep the ordinary current and sweep terms independently accessible.
An instantaneous zero normal density gradient can coexist with a
nonzero current or a moving boundary. The four-dimensional description
uses the directed current flux through the entire worldtube, including
the two signed time caps. Export the surfaces at actual time knots,
their correspondence or explicit topology changes, and the measured
balance on each slab. The same construction can display energy flux
\(\mathbf S\cdot\mathbf n-u v_n\) and momentum traction relative to the
surface \(\mathbf T\mathbf n-\mathbf p v_n\), with the signs of the
selected action and stress convention declared.

### First moving-patch replay

The relaxed electron calculation for clamped H₂⁺ supplies the first
replay. Across 65 saved knots the top rises 0.0619865 bohr on axis and
0.0739447 bohr at the cylinder edge. Its outward electron flux includes
both the ordinary current and the sweep of the AIM boundary. In the
13-panel direct number balance these are \(-0.0136581\) and
\(-0.00291382\) electrons. The sweep supplies \(17.6\%\) of the total
inward flux through the top face. The density-gradient condition
\(\nabla J^0\cdot\mathbf n=0\) defines the instantaneous surface, while
the number balance uses the relative current
\((\mathbf j-J^0\mathbf v_{\rm wall})\cdot\mathbf n\).
The cap gains \(0.00652215\) electrons and
the residual after the measured continuity source is
\(-2.82\times10^{-12}\) electrons. The separate 26-panel number route
has a residual of \(-3.14\times10^{-14}\) electrons. The archive
also replays the energy, axial momentum, and axial angular momentum
ledgers from their stored terms. The quantum-proton symmetry-plane
calculation and the HD⁺ interatomic surface are separate stages of
the flagship comparison.
[Moving H₂⁺ archive and replay](build/flagship-moving-atom/h2plus-relaxed/README.md)

The separate LiH timing probe measures analytic density and gradient
sampling on a million-point grid. OpenCL ran on the server RTX 3060,
the Intel NUC, the M1 Max, and the 8 GB M2 mini. Both Macs also ran
the Metal kernel. Its
results document portability for batch sampling. The moving H₂⁺
archive is reproducible with the CPU replay command.
[LiH accelerator probe and method](build/gpu-quick-test/README.md)
· [Wave 9 GPU assessment](V180_PLAN.md#wave-9-gpu)

### Published multicomponent baseline

MC-QTAIM already treats quantum nuclei and analyzes coherent
non-Born–Oppenheimer wavefunctions. A meaningful baseline fixes
the state, masses, frame, and observable before comparing
critical-point data, species populations, kinetic energies, and
localization indices. The flagship adds explicit tests of how
particle and stress balances evolve on a moving zero-flux region.
[MC-QTAIM foundations](https://arxiv.org/abs/2204.09604)
· [Coherent malonaldehyde study](https://pubs.rsc.org/en/content/articlelanding/2023/cp/d2cp05499j)

The first matched test reproduces the positive-particle sector
of the Hartree-product \([6s:1s]\) calculation for all five masses
listed in Goli and Shahbazian’s Table 10. Each orbital has the
single Gaussian exponent and center spacing printed in Table 1.
Reflection gives each basin one positive particle on average.
If \(p\) is the smaller half-space probability for each Gaussian,
the independent particle occupations give variance \(2p(1-p)\),
localization \(1-2p(1-p)\), and delocalization \(4p(1-p)\).
All five pairs agree at four displayed decimals. The summed
positive-particle kinetic energy \(3\alpha/m\) also agrees within
the printed precision of the exponent and energies. This tests
the common stationary index convention on the reference model.
[Tables 1 and 10 in the primary calculation](https://arxiv.org/pdf/1310.5086)
· [Executable comparison data](build/flagship-moving-atom/mc-qtaim-baseline/hartree-positive-particle-indices.json)

### Completion checklist

- [x] Recover the pointwise \(J^0\) boundary proof and document the action representative, its
  variation class, and the scope of the result.
- [x] Run QTAIM, Multiwfn, and critic2 on the same water and LiH wavefunctions. Record the individual
  basin values, raw closure and convergence status.
- [x] Explain the dominant water per-atom discrepancy with a common-mask trajectory-step control.
- [ ] Reconcile the refined LiH per-basin values. Include the rear nonnuclear attractor, the finite
  integration box and the hydrogen-basin reentry found by direct surface tracing.
  - [x] Match the targeted LiH grazing-ray calculation across native C, native Wolfram, and
    the C bridge, and verify the ordinary all-attractor C calculation against the independent reference.
- [ ] Demonstrate a molecular moving IAS in which the integrated relative current accounts for
  the final charge branch independently obtained from the propagated state. Use H₂⁺ as the
  symmetry control and HD⁺ as the finite-mass case. Verify the actual HD⁺ rotational transition
  and transition density before extending to charge-resolved dissociation.
- [ ] Verify the full coupled \(\mathcal L_{\rm chem}\) calculation for H₂⁺ and HD⁺,
  with a term-by-term action and balance ledger. Compare the dyadic and \(\mathcal G_{\rm chem}\)
  regional operators using a common state and geometry.
  [Flagship completion criteria](#full-coupled-calculation-for-both-ions)
  - [x] Benchmark the electron momentum change, face traction, and prescribed nuclear force
    on the moving finite-nucleus H₂⁺ patch by independent boundary and volume routes.
  - [x] Benchmark the clamped H₂⁺ longitudinal electric cross stress with the free-space
    Coulomb kernel. Compare outward face traction with independent volume integrals of
    the two cross-force densities at stated spatial and temporal resolutions.
  - [x] Integrate Dirac matter and eight transverse modes on the exact relaxed molecular surface.
    Verify the signed charge, energy, momentum, torque, and regional transverse action.
    Reconstruct all four local traction components in the Witt representation on both caps
    and the three lateral face types. [Relaxed H₂⁺ benchmark](#orbital-relaxation-on-the-grounded-moving-patch)
  - [x] Recompute the grounded longitudinal and mixed Maxwell terms on the same relaxed
    H₂⁺ trajectory. Verify the longitudinal electron field with direct Coulomb quadrature
    and verify the local traction in the grounded Witt representation.
  - [x] Check conditional scalar image-energy transport on the archived prescribed-nucleus
    H₂⁺ trajectory. Independently compute fixed-surface density transport and surface sweep and
    compare with the cap change. Include the local crossing and scalar face terms in the
    regional energy ledger. [Scalar transport](#conditional-electron-self-image-traction-and-the-regional-action)
  - [ ] Evolve the matter and field with a common scalar and transverse boundary condition.
    For the grounded-cylinder benchmark, vary the Dirichlet Coulomb action with its
    boundary reaction terms and check the resulting cap, face, source, and wall ledgers.
  - [ ] Starting with one transverse mode of clamped H₂⁺, evolve the molecular spinor and
    electromagnetic field together. Derive the orbital backreaction and the current that
    drives the field by varying the same action. Check the Maxwell constraints and the
    combined energy and momentum on the same moving region, including field cap momentum,
    field traction, and the force holding the nuclei fixed. Repeat with more field modes
    to establish the convergence of the quantities reported.
  - [ ] Make the nuclei quantum mechanical. Compare H₂⁺ and HD⁺ with the physical masses
    in a common frame. Check their reduced densities, forces, and particle currents from
    the same coupled state. Repeat the balance across a verified interatomic surface with
    independent channel-population checks. Resolve finite charge size and nuclear motion
    explicitly in the comparison.
    - [x] Compare the archived HD⁺ ground-state energy and pair moments against published all-particle ECG data.
    - [x] Save exchange-even quantum-nuclear H₂⁺ wavefunctions at matched masses and
      check the ground and first vibrational energies against independent calculations.
    - [ ] Bring the local reflection-paired ECG density and derivatives to convergence against the
      perimetric calculation and test the body-conditioned interatomic surface.
    - [ ] Run the clamped and finite-mass ECG cases through the same observable
      interface. Verify a shared clamped H₂⁺/HD⁺ limit at matched geometry against
      the separated prolate solution. Verify the
      isotope-dependent density jets, IAS, currents, and nuclear stress at
      physical masses against the independent perimetric reference. Record basis
      and cusp refinement and package the input states and raw balance terms.
  - [ ] Test a charge-resolved prediction for driven HD⁺ dissociation. Specify the initial
    state and the field pulse before comparing outcomes. Independently extract the outgoing
    \(\mathrm H+\mathrm D^+\) and \(\mathrm H^++\mathrm D\) probabilities by channel
    projection and by the moving-basin balance. The latter includes initial basin
    populations, relative interatomic current, outer channel flux, and any sources.
    Track surviving bound populations and ionization. Test the H₂⁺ control under conditions
    with the required exchange symmetry, or compare symmetry-related pulse pairs.
    Refine propagation, cutoff and surface handling before interpreting agreement.
  - [ ] Compare the regional stress and action-derived operators in dyadic and
    \(\mathcal G_{\rm chem}\) form on the same driven dissociation trajectory.
  - [ ] Set and evaluate the [held-back pulse test](#a-held-back-pulse-test-for-the-moving-aim-surface)
    against an early dipole and population forecast and independently projected fragment yields.
  - [ ] Replay the [opposite-phase pair](#same-surface-opposite-transport) side by side and test
    the signed inputs to the forecast. The bounded electronic flux control is computed.
  - [ ] Compare oriented-basin averages with the partition of the averaged density in the
    [finite-alignment test](#finite-alignment-and-isotope-effects).
  - [ ] Measure [late charge sensitivity](#when-the-fragment-charge-stops-responding)
    with signed weak probes and independently projected fragment yields.
  - [ ] Carry the combined particle balance through a verified
    [basin disappearance](#a-balance-through-basin-disappearance) and archive its spacetime replay.
  - [ ] Resolve the [mixed nuclear-motion and relativistic contribution](#joint-effect-of-quantum-nuclear-motion-and-relativity)
    on the matched four-model comparison, starting with independent energy anchors and proceeding to the AIM state response.
  - [ ] Verify the [relativistic density and current from the same action](#relativistic-density-current-and-the-moving-aim-surface)
    and replay the continuity balance on the corrected moving AIM surface.
    - [x] On the archived HD⁺ patch, close the electron mass-velocity current against its instantaneous
      volume rate and the polarization current plus sweep against the independently traced and integrated caps.
    - [x] Close the instantaneous molecular orbit–orbit balance on the same patch, resolving
      each particle pair and the radial and angular spectator terms.
    - [x] Close the nuclear mass-velocity terms and assemble the common initial-state first-order
      balance with the Darwin polarization and orbit–orbit currents.
    - [x] Solve both archived rotational state responses, propagate their corrected eigenphases,
      and integrate the caps of the retraced fixed-\(R\) electron surface.
    - [x] Integrate the relative currents, spectator terms, and state defect on the same corrected electron surface.
      Verify its direct caps under geometry, time, and perturbation-step refinement.
    - [x] Include the analytic pole and isotropic logarithm in both rotational responses
      and verify the contact source by two projections.
    - [x] Include the leading nonspherical contact and spectator derivatives in both
      rotational responses and measure the resulting current and residual source.
    - [x] Enlarge both rotational sectors and check the sign of the conditional
      interatomic and full-boundary currents under basis, quadrature, and screening changes.
    - [ ] Bound the remaining pointwise response defect and compare the refined
      electron and all-particle surfaces.
  - [ ] Compare the [electron and all-particle surface selectors](#electron-and-all-particle-surface-selectors)
    on the same state and verify the balance in the region between them.
  - [ ] Test [H₂⁺ to HD⁺ transfer of the reduced subsystem dynamics](#transfer-between-the-two-molecular-ions)
    with frozen fitted parameters and matched history controls.
- [ ] Keep C17, native WL15, and WL+C parity through the maintainer's review of that policy.
  Use independent references to verify physics and numerical accuracy.
- [ ] Repeat the molecular symmetry-to-isotope benchmark for neutral H₂ and HD,
  then extend the two-electron comparison to HeH⁺.
- [ ] Verify that the flagship moving-atom archive reproduces each reported raw balance
  from the packaged state, boundary, cap, flux, and source data.
  - [x] Replay the stored quadratures of the clamped H₂⁺ moving reference with a standalone command.
- [x] Inventory all 162 printed rows in Bader (1990), *List of Symbols*, and map current support in
  the [computational coverage ledger](BADER_SYMBOL_COVERAGE.md).
- [x] Give each printed Bader row a visual representation or operator
  demonstration in the [visual crosswalk](BADER_VISUAL_COVERAGE.md). Record
  extensions with their graphics primitives in the [graphics map](AIM_GRAPHICS_MAP.md).
- [ ] Develop and verify the paired dyadic and geometric-algebra graphic
  primitives and outputs for the flagship reader paths. Link 2D cuts, 3D
  scenes, and spacetime views to one source geometry and state.
  - [x] Compile the rigid and conformal TikZ reference plate and the analytic
    virial example. Render a replay-backed H₂⁺ moving-surface video and verify
    its archive, timing, and signs.
  - [ ] Connect the remaining views and browser controls to verified
    computed inputs, with readable stills and text fallbacks.
- [ ] Close the implementation and independent validation gaps in Bader’s symbol ledger. For
  each quantity record its printed definition, units, input state, boundary convention, public
  implementation and an independent reference. For operators record their action or matrix
  elements. For coordinates and other notation record the input or representation. Start with
  Bader's definitions in their original regime. Derive extensions as separate results.
- [x] Rebuild the entire site around four reader paths: Foundations, Spacetime, Benchmarks,
  and Library. Lead with the verified stationary \(J^0\) proof, give full-rank spacetime
  critical points and higher-order spatial degeneracies their own treatment, and use moving
  basin balances to connect to the full \(\mathcal L_{\rm chem}\) and \(\mathcal G_{\rm chem}\)
  program. Keep the assumptions, proof sources, benchmark scope, and implementation status by
  each claim. Remove superseded promotions and unsupported claims from the reading paths.
  Preserve reviewed URLs and review records. Verify the entire local preview, including
  working papers, and the passed-only public candidate against the independent review gate.
- [x] Publish and verify the 78-article baseline on GitHub Pages, Caddy, Gemini, and Gopher.
  [Signed website release](https://github.com/ecbrown/QTAIM/commit/ebb6b0ee446622b1e6cfd1836aa0f441369c202a)
- [ ] Finish the ion series with a comprehensive website update. Rewrite What’s New around
  the independently reviewed H₂⁺/HD⁺ results and their scope, verify the generated public
  site and protocol exports, then sign and push the final code, sources, and webpages.

### Editorial scope of the spacetime results

- A critical point of a fixed 3D density, a point along a time-parametrized spatial critical curve,
  an isolated 4D critical point of a named density, and a change of slice topology are distinct.
  The [reviewed molecular tests](site/articles/research-spacetime-cp-tests.html) include rank-four
  critical events in prepared four-component H₂⁺ states and the rank-deficient stationary and
  rotating controls. The [reviewed model](site/articles/research-toy-spacetime.html) gives all
  five full-rank signatures and higher-order spatial degeneracies, including an elliptic umbilic
  and a swallowtail. The model examples and the known axial molecular events do not establish
  a count of all critical points for a general evolving molecule.
- A whole-domain spacetime locator needs analytic jets, interval enclosures, fold searches,
  and a far-field exclusion argument. A classifier of supplied Hessians addresses only the
  inertia step. Keep the full locator, moving-boundary transport, and operator equivalence
  visible as separate parts of the algorithm.

### Bader symbol coverage

The [primary checklist](BADER_SYMBOL_COVERAGE.md) follows the *List of Symbols* on Bader's printed
pp. xiv–xviii. The local scan orders these pages as PDF pages 8, 7, 10, 9 and 12. Check the symbol with its definition and
normalization in the cited equation. The same glyph can name different quantities in different
parts of the book. Track the original clamped-nucleus theory first, then give any extension its
own definition, state, and benchmark.

1. Start with static topology, (N(\Omega)\), charges, moments and (G,K,L). Require raw per-basin outcomes,
   uncertainty or convergence flags, and comparison from the same wavefunction. In the first water run,
   the QTAIM and critic2 oxygen populations differ by about \(3.7\times10^{-5}\) electron. The finest
   Multiwfn value differs from QTAIM by about \(3.36\times10^{-3}\) electron despite close molecular
   population closure. Retain the disagreement in the [Multiwfn report](build/goal-integrator-benchmark/multiwfn/REPORT.md)
   and the [critic2 report](build/goal-integrator-benchmark/critic2/REPORT.md).
2. Implement or validate the pointwise current and stress, generator-dependent property densities,
   and their surface and volume integrals. Compare independently evaluated regional balance routes.
3. Treat the pair density, pair Coulomb integrals, charge covariance, and full \(P_n\) distribution
   as separate outputs. Specify which order of reduced density or wavefunction input each needs.
4. Test electric and magnetic response with state response, basin motion, and gauges declared.
   Separate the baseline finite-geometry derivatives from true time derivatives and from spacetime
   changes of topology. Apply the moving-basin flux test before using the observables in a full
   relativistic matter, nuclear and field calculation.

The water control reran the Multiwfn boundary paths on the same 0.04-bohr
voxel grid with the original basin and boundary masks restored bit for bit.
Changing only the maximum RK4 step from 0.25 to 0.05 bohr changes the
oxygen population from 9.1692764258 to 9.1661048146 electron. On the finer
0.02-bohr grid the same step change removes 97.3% of the discrepancy with
QTAIM. The analytically integrated WFN norm differs from 10 by less than
\(9\times10^{-10}\) electron.
[Identical-mask control](build/goal-integrator-benchmark/refinement-20261208/water_common_mask/transcript.out)

The default LiH Multiwfn box excludes \(2.51686\times10^{-4}\) electron
in the analytic Gaussian integral and ends before a rear nonnuclear
attractor at \(z=-5.75563\) bohr. With larger padding, stock Multiwfn finds
the third basin and completes all three population and kinetic integrals.
Its small basin population, \(1.71213\times10^{-5}\) electron, agrees with
the native all-attractor result at the displayed precision. The two main
basins retain a numerical spread; direct IAS tracing also finds rays that
leave and reenter the hydrogen basin.
[Water and LiH refinements](build/goal-integrator-benchmark/refinement-20261208/REPORT.md)

The native LiH discrepancy is concentrated at grazing rays. An
independent folded-meridian trace found a missed pair of crossings near
3.64 and 3.77 bohr from H. The C ray scan now searches for transverse
gradient reversals within the coarse intervals and uses a finer ascent
to classify the resulting candidates. With all three attractors present,
the public C integrator at requested \(10^{-7}\)-electron tolerance
gives \(N_H=1.89746089072\) versus the independent
\(1.89746088047\). The H discrepancy falls from \(7.09\times10^{-6}\)
to \(1.03\times10^{-8}\) electron, and the H ray count falls from
55,980 to 6,090 in these runs. The \(10^{-8}\) case has a residual
just above \(10^{-8}\) electron against the external H reference.
Extremely grazing constructed rays still test a resolution limit.
The final matched 36-ray nonaxial water control uses 5.77 ms per ray for
the original kernel and 14.95 ms for the corrected kernel, a 2.59-fold
increase, with all 432 calls successful. A separate matched control
restored the original capture-ball tolerance while retaining the finer
crossing confirmation. This saved 13.75% CPU on 216 paired water calls
with identical output and reproduced the full \(10^{-7}\) LiH JSON
byte for byte. Both timings concern public single-ray calls.
All 20 final CTest cases passed, covering the C implementations, native
Wolfram, the C bridge, and the evaluated notebook replay. On the targeted
LiH ray, native Wolfram and bridged C populations differ by
\(5.55\times10^{-17}\) electron per steradian. The independent split
integration is within \(8.3\times10^{-8}\) electron per steradian of
both. The deliberately near-tangent ownership limits and measured water
cost remain in the report.
[Native grazing-ray diagnosis and raw refinement](build/goal-integrator-benchmark/refinement-20261208/lih_fix_native/REPORT.md)
· [Wolfram bridge comparison](build/goal-integrator-benchmark/refinement-20261208/lih_fix_native/ctest-final-bridge-detail.log)

## Maintainer decisions (2026-12-04)

1. Atomic surface for a Dirac electron: examine which regional action and variations yield a surface condition.
   The outcome for the first-order action and the proof for the component-gradient representative are recorded below.
2. Field: all of it. Order: static A and B, then dynamic classical fields, then quantised photons.
3. QTAIM itself is always the priority; comparisons with other methods are secondary.
4. The four-component spinor code (branch au4-spinor, uncommitted in ~/src/QTAIM-au4) is wanted.

## Gaps

| Gap | State |
|---|---|
| Atom for a Dirac electron | approved nuclear-frame \(J^0\) selector. Molecular basin construction and its convergence remain open |
| Spinor wavefunctions in the library | ~4400 lines on au4-spinor, unreviewed, not on 1.6.0; backed up in provenance |
| 4c noble-gas fluorides (au4-scratch/ng4c, Dirac-Coulomb PBE) | results exist, unreviewed; central atoms not converged to 1e-4 e |
| A, B, currents, transverse fields; gauge invariance page | missing in released library |
| Atomic observables for magnetic, Breit and time-dependent fields | partial |
| Localization and delocalization indices | missing in the library (placeholders); ordered 2026-12-04, branch indices |
| Quantum nuclei beyond H2+/HD+ | missing |
| QED beyond the fixed-nucleus leading Bethe-log contact term | missing |
| Au4 symmetry-adapted multireference wavefunction | failing |
| Foundation: critical-point search, integration convergence, honest status flags | being repaired |

Defaults approved 2026-12-04 (lean/POSTULATES.md): mean-field no-pair projector; Dirac-Coulomb-Breit with classical
fields first; weak interaction outside; finite nuclei, point nuclei as a limit.

## Selector architecture (approved 2026-12-04)

Layer 0: balance laws for any region. Layer 1: a selector V with properties S1-S6 (lean/POSTULATES.md). Layer 2:
instances; J0 in the nuclear frame is the default, not a law. Lean states theorems at layer 0 or 1; the library takes
the flow as an input in the target interface; every result names its selector.

Approved 2026-12-04: atoms of the J0 default are labelled by the maxima of J0; the stress tensor is a plug-in with the
symmetrised tensor as default.

## From the spatial selector to a spacetime calculation

[The reviewed Dirac surfaces derivation](site/articles/research-dirac-surfaces.html) gives a pointwise proof
for the **component-gradient ordering** \(A_g\) of the stationary Dirac least-squares action. Take a smooth
Dirac eigenstate in a static scalar potential in the declared nuclear frame and hold a regular surface fixed.
Removing the mass and spin
divergences gives, on real amplitude variations \(w\psi\),
\[
A_g[w\psi] = c^2\int_\Omega J^0 |\nabla w|^2\,dV
             +\frac{c^2}{2}\int_{\partial\Omega}w^2\partial_n J^0\,dS .
\]
For \(w=1+\epsilon f\), the first variation is \(c^2\int_{\partial\Omega} f\partial_n J^0\,dS\).
Arbitrary smooth boundary traces of \(f\) and continuity of the normal derivative make this vanish
for every amplitude variation exactly when \(\partial_n J^0=0\) pointwise. An interior
variation supported where \(J^0\) has nonzero mass can enforce first-order normalization while
preserving that boundary trace. The literal least-squares action
contains only the displayed volume term. First-order Dirac real-amplitude variation also gives zero on
every surface. The component-gradient representative and held-surface test are part of the proof's premises.
[Independent review](reviews/research-dirac-surfaces.md). The symbolic divergence and on-shell identities
are checked in RFwB commit `c4344e0`, `tools/research/dirac_second/check_rows.wls`.

<a id="action-variation-with-a-moving-wall"></a>

### Action variation with a moving AIM surface

For a piecewise smooth spacetime region \(W\) with two caps and a lateral
surface, start with \(\int_W \mathcal L(X,\partial X)\,d^4x\). Write
\(p_A^\mu=\partial\mathcal L/\partial(\partial_\mu X^A)\). Let
\(\delta X\) be the variation at fixed coordinates and let \(\xi\) move
the boundary. To integrate the derivative variation by parts, put
\(u=p_A^\mu\) and \(dv=\partial_\mu(\delta X^A)\,d^4x\). Expanding
\(\partial_\mu(p_A^\mu\delta X^A)\) leaves the boundary term
\(p_A^\mu\delta X^A d\Sigma_\mu\) and the bulk term
\(-\partial_\mu p_A^\mu\,\delta X^A\). The domain displacement adds
\(\mathcal L\xi^\mu d\Sigma_\mu\). Thus the boundary variation, written
in terms of the change \(\Delta X=\delta X+\xi^\nu\partial_\nu X\)
following the boundary, is
\[
 \int_{\partial W}\left[p_A^\mu\Delta X^A+
 \bigl(\mathcal L\delta^\mu_\nu-p_A^\mu\partial_\nu X^A\bigr)
 \xi^\nu\right]d\Sigma_\mu.
\]
Here \(d\Sigma_\mu\) is oriented outward on each face, including the
initial cap. Any separately specified surface term requires its own
variation. This formula keeps the field generator and displacement
contribution explicit while the selector specifies the allowed \(\xi\).

Test both terms in a real \(1+1\)-dimensional Dirac fixture in units
\(c=\hbar=m=1\). Use two free plane waves with
\((k,E)=(0,1),(3/4,5/4)\), spinors \((1,0),(1,1/3)\), and amplitudes
1 and \(1/2\). The density has a moving extremum at \(h=t/3\), and its
relative number flux on that surface is \(-7/27\). With the phase operator
\(J(r,s)=(-s,r)\), the first-order kinetic term is
\(X^\mathsf{T}A^\mu J\partial_\mu X\), where \(A^0\) is the identity and
\(A^z\) is the real Dirac velocity matrix on both components. The phase
variation \(\delta X=\lambda JX\) gives
\(p_A^\mu\delta X^A=-\lambda J^\mu\), since \(J^2=-1\). The outward top
covector in this example is \((-\dot h,1)\,dt\), so this surface term
weights the relative current \(j-\dot h J^0\).

Translate the trial field by \(\epsilon t(1-t)/5\), carry its selector
surface by the same displacement, and rotate it by the local real phase
\(\epsilon(1/5+t/3+z/2)\). The caps stay fixed while their fields vary.
Add a declared constant \(1/8\) to the control Lagrangian to resolve a
nonzero geometric volume contribution. The direct bulk derivative agrees
with the sum of both caps, the floor, and the moving top to displayed
precision. On the top, the phase term is \(0.11666667\), and the
displacement term is \(0.00601852\). Both first and second action
differences converge under halving. [Real moving-Dirac action control](build/flagship-moving-atom/h2plus-common-action/moving-dirac-action-control.json)

### Variations through every order

**Bader reference.** R. F. W. Bader, *Atoms in Molecules: A Quantum Theory* (1990), Chapter 8,
“The Action Principle for a Quantum Subsystem,” printed pp. 352–422. The local copy is
`../rfwb/bibliography/Bader_1990_AtomsInMolecules_AQuantumTheory.pdf`. Sections 8.3.2–8.3.5 set up
the regional action before varying it, separate bulk, spatial boundary and time-endpoint contributions,
and use a basin following the trial density, as specified in Eqs. (8.114)–(8.117). Equations
(8.137)–(8.142) account for both current through the surface and motion of the surface. Sections 8.4
and 8.5 then give observable and external-field applications. Use this order of exposition for our
derivations. In the result below, \(A_g\) first tests amplitude stationarity on a fixed Dirac surface.
The trial-dependent surface defines a second variational problem, treated separately.

The local calculation behind the exact identity is the product rule. On the eigenstate,
the component-gradient action density is \(a_g[\psi]=(c^2/2)\Delta J^0\). In this representative,
the term that can produce a derivative of a real multiplier is \(c^2|\nabla(w\psi)|^2\).
The first-derivative term that remains from the scalar potential contributes only \(w^2\) times its
old value, since \(\psi^\dagger\alpha_i\psi\) is real. Therefore
\[
a_g[w\psi]=c^2 J^0|\nabla w|^2+c^2 w\nabla w\cdot\nabla J^0
              +\tfrac{c^2}{2}w^2\Delta J^0.
\]
To integrate the last term by parts, take \(u=w^2\) and the vector field
\(\mathbf v=\nabla J^0\), so \(\nabla u=2w\nabla w\) and \(\nabla\cdot\mathbf v=\Delta J^0\).
Then
\[
\frac{c^2}{2}\int_\Omega w^2\Delta J^0\,dV
 =\frac{c^2}{2}\int_{\partial\Omega}w^2\partial_nJ^0\,dS
  -c^2\int_\Omega w\nabla w\cdot\nabla J^0\,dV.
\]
The last volume integral cancels the cross term in \(a_g[w\psi]\), leaving the exact identity above.

Let \(w(\varepsilon)=1+\varepsilon f\) on the fixed region. The gradient term is quadratic in
\(\varepsilon\). The first variation is the surface term above. If that term vanishes for every smooth
\(f\), one can choose its trace to have one sign and be supported where \(\partial_nJ^0\) has a
strict sign, so \(\partial_nJ^0=0\) everywhere on the regular surface. Conversely that pointwise
condition kills every first variation in this class. At such a surface,
\[
A_g[(1+\varepsilon f)\psi;\Omega]-A_g[\psi;\Omega]
  =\varepsilon^2 c^2\int_\Omega J^0 |\nabla f|^2\,dV.
\]
The second derivative is twice the coefficient on the right. The polarized second variation on
amplitudes \(f,g\) is \(2c^2\int_\Omega J^0\nabla f\cdot\nabla g\,dV\). All higher functional
derivatives with respect to real amplitude vanish. The exact identity gives a global minimum in the
fixed-region real-amplitude class. Directions with zero weighted gradient leave the value unchanged.

For a smooth curved amplitude path write \(f_k=\left.\partial_\varepsilon^k w\right|_0\).
For \(n\ge 2\), differentiating the same exact identity gives
\[
A_g^{(n)}(0)=c^2\sum_{k=1}^{n-1}{n\choose k}
 \int_\Omega J^0\,\nabla f_k\cdot\nabla f_{n-k}\,dV.
\]
If the first nonzero weighted gradient occurs at order \(m\), the first nonzero derivative of the
action is at order \(2m\), with coefficient in the Taylor series
\(c^2\int J^0|\nabla f_m|^2/(m!)^2\). A smooth flat path, for instance
\(w=1+e^{-1/\varepsilon^2}f\) continued at zero by \(w=1\), can have all Taylor derivatives of the
action vanish while the exact action differs away from zero.

On a smooth family \(\Omega_\varepsilon\) that follows the trial selector, the condition is
\(\partial_{n_\varepsilon}(w^2J^0)=0\). Substituting
\(w^2\partial_{n_\varepsilon}J^0=-2wJ^0\partial_{n_\varepsilon}w\) in the exact identity and applying
the divergence theorem gives
\[
A_g[w\psi;\Omega_\varepsilon]
 =-c^2\int_{\Omega_\varepsilon}w\,\nabla\cdot(J^0\nabla w)\,dV.
\]
For a straight amplitude path, the first derivative is
\(-c^2\int_{\partial\Omega}J^0\partial_n f\,dS\), which is generically nonzero. For the second,
let \(h\) be the first outward normal displacement per unit \(\varepsilon\). The transport rule gives
\[
A_g''(0)=-2c^2\left[\int_\Omega f\,\nabla\cdot(J^0\nabla f)\,dV
    +\int_{\partial\Omega}h\,\nabla\cdot(J^0\nabla f)\,dS\right].
\]
If \(w''(0)=g\), add \(-c^2\int_{\partial\Omega}J^0\partial_n g\,dS\). These identities use a
differentiable family of regular surfaces and all moving boundary components. For an independently
displaced boundary with the spinor unchanged, the first shape derivative is instead
\((c^2/2)\int_{\partial\Omega}h\,\Delta J^0\,dS\). The [Dirac derivation](site/articles/research-dirac-surfaces.html)
examines additional action representatives and supplies explicit examples with surface motion.

<details>
<summary>Author’s working notes</summary>

> Keep two parameters distinct in a spacetime draft. \(\varepsilon\) varies the trial state or its
> region. \(t\) advances the physical state and determines the current and surface sweep.
>
> When comparing with Bader’s Eq. (8.137), write out the time-endpoint terms of each action before
> matching the surface terms. The positive second variation above is a statement about \(A_g\) on
> the fixed-region amplitude class.

</details>

[Postulates E2 and E6](lean/POSTULATES.md) give the implementation decision. On each slice in the
declared frame, use \(\Gamma_e=J_e^0\) and assign points to attractors of \(F=\nabla J_e^0\).
On a regular basin boundary surface, invariance under the spatial ascent flow implies tangency. The spatial flow parameter
is independent of physical time. The Lean limit result
preserves zero flux under convergence hypotheses on the gradients, points and normals
([Bridges.lean](lean/QtaimProofs/Bridges.lean)). Convergence of a molecular basin is a separate calculation.

1. For a graph \(z=h(x,y,t)\) on a regular patch, use
   \(F_z-F_\parallel\cdot\nabla_{xy}h=0\), with the field evaluated on the graph. Solve along
   characteristics or continue the full discrete surface residual. For \(w=\partial_t h\), differentiate
   the residual and solve
   \[
   F_\parallel\cdot\nabla_{xy}w -
   (\partial_z F_z-\partial_z F_\parallel\cdot\nabla_{xy}h)w
   =\partial_t F_z-\partial_t F_\parallel\cdot\nabla_{xy}h.
   \]
   Use consistent boundary data and rechart where the graph fails. When continuing from a nondegenerate tracked
   critical point, get its velocity from \(H\dot x_c=-\partial_t\nabla J_e^0\). Seed a local
   separatrix patch using the saddle's stable directions. Stop smooth continuation at unresolved topology
   events and recover the slice basins on both sides. The [critical-point spec](SPACETIME_CP_SPEC.md) tracks
   those events separately from an isolated extremum of the full space-time scalar.
2. The side's directed conormal per \(dt\,dS\) is \((-u_n,\mathbf n)\) with \(x^0=t\),
   \(u_n=w/\sqrt{1+|\nabla_{xy}h|^2}\) for an upward normal. For each channel with
   \(\partial_t q+\nabla\cdot \mathbf j=s\), report the two cap integrals, current and sweep over the
   side, and the volume source. Their raw residual is
   \[
   \int_{\Omega(t_1)}q-\int_{\Omega(t_0)}q
   +\int_{t_0}^{t_1}\!\int_{\partial\Omega(t)}
     (\mathbf j\cdot\mathbf n-u_n q)\,dS\,dt
   -\int_{t_0}^{t_1}\!\int_{\Omega(t)}s\,dV\,dt .
   \]
   Include any exterior truncation boundary. For energy and momentum use \(q=T^{0\nu}\) and
   \(j^i=T^{i\nu}\). Name the tensor, the frame, the sources, and the terms active in the model.
3. Reuse the same geometry and quadrature for the dyadic and spacetime-algebra outputs. Check all
   four components of the Maxwell traction with the raised conormal \(\nu^\sharp=(-u_n,-\mathbf n)\)
   in \((+,-,-,-)\) and the map \(-F_{\rm EM}\nu^\sharp F_{\rm EM}/(8\pi)\) in Gaussian units
   with \(c=1\). Carry a separate action ledger for \(L_{\rm chem}(\Omega(t))\), the spatial integral
   of the named \(\mathcal L_{\rm chem}\) representative. Energy, action, and kinetic \(G\) have
   different definitions. Use \(\mathcal G_{\rm chem}\) for the larger operator algebra.

The RFwB worktree `rfwb-spacetime-basin-balance` has an executable Wolfram check for a curved
moving \(J^0\) surface of an exact free Dirac solution, a graph chart with nonzero tangential selector,
and a separately sourced Maxwell field on the same moving region. Its checks include the
particle and energy balance, surface-sweep and source terms, gauge covariance, and the four-component
Maxwell traction map in the spacetime subalgebra of \(\mathcal G_{4,4,0}\). These examples cover
local surface geometry and balance on a finite region. Molecular continuation, the coupled
electron–field–nuclear problem, and the fermionic and bosonic factors of \(\mathcal G_{\rm chem}\)
need their own numerical evidence.

### Second-order continuation of a regular molecular surface

On a meridian graph \(z=h(r,t)\), let \(s=h_r\), \(v=h_t\), and \(a=h_{tt}\). Start from
\(F_z=sF_r\) on the surface. Differentiating once at fixed \(r\) gives
\[
F_{z,t}+vF_{z,z}=s_t F_r+s(F_{r,t}+vF_{r,z}).
\]
For any field component \(f(r,h(r,t),t)\), its first total time derivative is \(f_t+vf_z\).
Differentiate the two terms explicitly to obtain \(f_{tt}+vf_{tz}+af_z+vf_{zt}+v^2f_{zz}\).
Write \(B(f)=f_{tt}+2vf_{zt}+v^2f_{zz}\). Differentiating the product \(sF_r\) a second time
gives one \(s_{tt}F_r\) term, two equal cross terms, and \(s[B(F_r)+aF_{r,z}]\). Thus
\[
a_r=\frac{B(F_z)-sB(F_r)+a(F_{z,z}-sF_{r,z})-2s_t(F_{r,t}+vF_{r,z})}{F_r}.
\]
At the regular axial saddle \(F_z=0\), seed \(v=-F_{z,t}/F_{z,z}\) and \(a=-B(F_z)/F_{z,z}\).
The C driver evaluates \(B\) from analytic spinor derivatives through third spatial order and
the exact two-state time dependence. At phase \(\pi/3\) in clamped H₂⁺, the graph acceleration
changes from \(-0.04362577\) on axis to \(-0.06547305\) at \(r=0.65\) bohr, in bohr per squared
atomic time. Centered differences of the independently traced first-order surface velocities
agree within \(9.45\times10^{-9}\) at four radii. Symmetry projects the reflected phase within the half cycle, and
an optional direct comparison agrees within \(2.55\times10^{-12}\) in the reported coordinates
and their time derivatives. These are physical-time graph derivatives on a regular patch.
An amplitude or shape variation of the action uses a separate trial parameter \(\varepsilon\).
[C driver](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/h2plus_wall_acceleration.c)

The [amplitude-driven tracer](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/molecular_amplitude_wall.c)
accepts the complex orbital amplitudes and their time derivatives from a propagator.
For \(\psi=a_g(t)\psi_g+a_u(t)\psi_u\), it constructs \(\dot\psi\) with
\(\dot a_g,\dot a_u\), then forms
\(\partial_i\partial_t J^0=
2\operatorname{Re}[(\partial_i\psi)^\dagger\dot\psi+
\psi^\dagger\partial_i\dot\psi]\).
On real H₂⁺ orbitals with analytic test amplitudes, the surface velocity agrees with
centered differences within \(1.19\times10^{-9}\) bohr per atomic unit of time.
The time-dependent common phase changes the reported surface and velocity by at most
\(5.6\times10^{-17}\) in atomic units. The legacy order-8 driver emits byte-identical
results with the shared tracer. The new input path reports whether a regular
surface chart exists for each time in a supplied trajectory.

### Second shape variation with a trial-dependent selector

Let \(\Sigma\) be a regular zero-flux surface of \(\rho_0=J^0\), with outward normal \(n\),
shape operator \(S=\nabla_\Sigma n\), and \(\tau=\nabla_\Sigma\rho_0\). This convention gives
positive curvature for an outward sphere. At fixed physical time take
\(\rho_\varepsilon=\rho_0+\varepsilon\rho_1+\varepsilon^2\rho_2/2+O(\varepsilon^3)\).
Write the surface as \(X_\varepsilon=X+d n\) with
\(d=\varepsilon h_1+\varepsilon^2h_2/2+O(\varepsilon^3)\). A tangent vector \(v\) is mapped to
\((I+dS)v+(\nabla_\Sigma d\cdot v)n\). Orthogonality to all these mapped tangents gives the
unnormalized normal \(n-(I+dS)^{-1}\nabla_\Sigma d\).
Expand the inverse to first order in \(d\) and normalize. This gives
\[
n_\varepsilon=n-\varepsilon\nabla_\Sigma h_1+
\frac{\varepsilon^2}{2}
\left[-\nabla_\Sigma h_2+2h_1 S\nabla_\Sigma h_1-|\nabla_\Sigma h_1|^2n\right]+O(\varepsilon^3).
\]
Expanding the gradient at the moved point also gives a term \(h_1D^2\rho_0\,n\) at first order.
Differentiate \(n\cdot\nabla\rho_0=0\) along an arbitrary tangent \(v\).
The two terms are \((Sv)\cdot\tau+v\cdot D^2\rho_0\,n=0\), so the tangential projection of
\(D^2\rho_0\,n\) is \(-S\tau\). The two products involving this projection and the normal
curvature term add. With \(\mathcal T h=\tau\cdot\nabla_\Sigma h-\rho_{0,nn}h\),
\[
\begin{aligned}
\mathcal T h_1&=\rho_{1,n},\\
\mathcal T h_2&=\rho_{2,n}+2h_1\rho_{1,nn}
 -2\nabla_\Sigma\rho_1\cdot\nabla_\Sigma h_1
 +h_1^2\rho_{0,nnn}+4h_1\,\tau\cdot S\nabla_\Sigma h_1 .
\end{aligned}
\]
Solve these in order along the tangential selector with boundary data in a regular chart.
For the amplitude variation \(w_\varepsilon=1+\varepsilon f+\varepsilon^2g/2\), use
\(\rho_1=2f\rho_0\) and \(\rho_2=2(g+f^2)\rho_0\).

For population, integrate the added normal layer with volume factor
\(\det(I+sS)=1+s\,\operatorname{tr}S+O(s^2)\), where \(s\) is signed distance along \(n\).
Integrate from \(s=0\) to \(s=d\). The linear term in the layer is \(\rho_0d\).
The other terms through second order are \(\varepsilon\rho_1d\) and
\((\rho_{0,n}+\rho_0\operatorname{tr}S)d^2/2\). Differentiation gives
\[
N''=\int_\Omega\rho_2\,dV+
\int_\Sigma[2\rho_1h_1+\rho_0h_2+(\operatorname{tr}S)\rho_0h_1^2]\,dS
\]
on a zero-flux reference surface. The last term is the curvature contribution to the swept volume.
An [independent spherical check](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/zero_flux_shape_second.wls)
evaluates the moved normal directly and obtains a residual of order \(\varepsilon^3\).
Omitting the shape-operator term leaves a residual of order \(\varepsilon^2\). Direct
integration over the curved trial region gives the same exact first and second
population derivatives as the normal-layer formulas.

## Evidence and remaining integration work

The experiments below live in the isolated RFwB worktree `rfwb-spacetime-basin-balance`.
Results name the selector, state, basis, approximation, and extent of integration.

**Next molecular calculation.** Use the same four-component clamped H₂⁺ superposition as the capped
patch, on a short interval where the chosen interatomic surface stays regular. Independently
integrate the two endpoint basins and the relative current through the intervening surfaces.
For each finite exterior cutoff, retain its flux in the ledger. Increase the cutoff and refine
the geometry and quadrature independently before interpreting the result as a whole-basin balance.
Use the reflected geometry and a stationary state as controls before moving to HD⁺.

The first [finite-sphere diagnostic](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/h2plus_dirac_basin_R2_q8.json)
uses a 2-bohr sphere, basis and quadrature order 8, and a short interval on the regular branch.
The direct population change is \(+7.134\times10^{-3}\) electron. The signed terms are
\(-6.967\times10^{-3}\) for interatomic current, \(-1.884\times10^{-3}\) for surface sweep and
\(+1.715\times10^{-3}\) for exterior current. The raw residual is \(-1.66\times10^{-6}\) electron.
Gradient-ascent checks on both sides of the interatomic surface reproduce the expected endpoint
basin labels for the sampled points. The exterior term is still significant. Increase the spatial
cutoff and vary the basis and quadrature separately.

The [panelized 12-bohr run](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/h2plus_dirac_basin_R12_b12_q12_sym.json)
uses basis order 12 and a regular-branch interval from \(t=2.4068593111\) to \(2.4568593111\).
The directly integrated left-basin population changes from \(0.2377769233\) to \(0.2473132733\).
The signed outer-cap current is \(1.02\times10^{-12}\) electron and the raw balance residual is
\(-3.14\times10^{-10}\) electron. At the same cutoff the q8→q12 change in each endpoint
population is below \(2.42\times10^{-7}\) electron. At fixed q8 the 10→12 bohr cutoff change is
about \(1.08\times10^{-7}\) electron per endpoint. Ascent probes on both sides reached the two
expected nuclear attractors. This is a finite-cutoff, fixed-basis calculation with sampled
chart and basin checks. Basis convergence and continuation through topology events remain open.

**Stress calculation in parallel.** Start from the symmetric Dirac matter tensor evaluated on a
supplied spinor and its covariant first derivatives. Compute the matter and Maxwell tensors under
one metric and coordinate convention, then contract their sum with the same directed surface
conormal. The existing `qtaim_maxwell_faraday_stress44` result is the force-on-matter spatial stress
\(\sigma_{ij}\). With \(x^0=ct\) and metric \((+,-,-,-)\), the momentum equation is
\(\partial_t g_i+\partial_j T_{\rm EM}^{ji}=-f_i\), with \(\mathbf g=\mathbf S/c^2\)
and \(\mathbf f\) the Lorentz force density on matter. The traction convention gives
\(\partial_j\sigma_{ij}=f_i+\partial_t g_i\), so the spatial momentum-flux entries are
\(T_{\rm EM}^{ij}=-\sigma_{ij}\). The two spatial metric factors in index lowering cancel.
A direct C check with \(c=1\),
\(\mathbf E=(1,0,0)\) and \(\mathbf B=0\) returns \(8\pi\,\mathrm{diag}(\sigma)=(1,-1,-1)\).
Establish this interface on prescribed states and fields before testing an interacting molecular
momentum balance.

The [Wolfram stress prototype](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/dirac_maxwell_stress.wls)
passes 21 checks with Dirac and Maxwell sectors and directed tractions reported separately and
summed. Fixtures cover moving and rest free spinors, gauge-rephased covariant jets, the released
C electromagnetic sign convention, and a tilted moving graph. The fixtures prescribe the
two sectors and leave dynamical molecular stress balance for a coupled calculation.

### Moving H₂⁺ patch with independent volume and boundary balances

The finite-nucleus order-12 even–odd superposition uses the zero-flux top and fixed floor
and cylinder at \(z=-0.8\) and \(r=0.65\) bohr. Integrate from phase \(\pi/3\) for 0.25
atomic units of time. The [boundary calculation](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/molecular_stress_ledger.c)
integrates the two caps and all three side faces. The [volume calculation](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/molecular_stress_divergence.c)
uses analytic spinor jets to differentiate the symmetric stress and integrates the resulting
local residual through the patch. Both use the same chart and state. On 26 radial panels with
Gauss orders 4 in space and 8 in time, the raw results are

| Balance residual | Caps and sides | Strong volume |
|---|---:|---:|
| Electron number | \(+5.2845141\times10^{-10}\) | \(+5.2847784\times10^{-10}\) |
| Energy (hartree) | \(+9.9218627\times10^{-6}\) | \(+9.9228072\times10^{-6}\) |
| Energy minus rest energy (hartree) | \(-1.8549150\times10^{-9}\) | \(-1.9063566\times10^{-9}\) |
| \(cp_z\) (hartree) | \(-1.8599778\times10^{-7}\) | \(-1.8608324\times10^{-7}\) |

For the energy comparison, multiply the number equation by the rest energy \(c^2\) in
atomic units. Subtract it from the full matter energy equation. The cap integrand becomes
\(T^{00}-c^2J^0\) and the physical spatial energy flux becomes \(cT^{i0}-c^2j^i\).
The scalar phase that removes rest energy from the spinor derivative shifts only the time
derivative half of the symmetric spatial flux. Subtract the remaining \(c^2j^i/2\) after
rephasing. Integrated residuals then satisfy \(R_E=c^2R_N+R_{E-\mathrm{rest}}\), with
the direct boundary evaluation agreeing to within \(2.8\times10^{-14}\) hartree.
The two axial momentum residuals differ by \(8.55\times10^{-11}\) hartree, and the two
integrated prescribed force terms agree to \(2.3\times10^{-15}\) hartree. Use the raw
residuals when comparing finite-basis and quadrature convergence.
At fixed panel rules, the direct volume \(cp_z\) residual is
\(-1.07\times10^{-6}\), \(-1.86\times10^{-7}\), and \(+2.37\times10^{-8}\)
hartree at orders 8, 12, and 16. The Lorentz impulse differs by less than
\(8\times10^{-9}\) hartree over these three volume runs.
At order 16, the boundary residual is \(+2.38\times10^{-8}\) hartree and
the boundary and volume results differ by \(1.21\times10^{-10}\) hartree.
The [result packer](tools/pack_worldtube_result.py) matches the state and panel metadata
before exporting the full signed ledger to JSON and optional HDF5.

For the combined classical balance, the [exact moving-ball fixture](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/total_momentum_ledger.wls)
computes each matter and field four-momentum balance independently, including the force
holding a prescribed nucleus fixed. All 24 checks pass. Dropping the holding support leaves
the exact spatial residual \(-1591/7680\) in the fixture's units. The next molecular test uses
the same H₂⁺ patch to integrate the electric cross stress from the electron and nuclear
charge densities and compare its traction with the corresponding force density. Nuclear
mechanical momentum and transverse fields require subsequent coupled state calculations.

At the start slice of the H₂⁺ patch, the [longitudinal cross-stress test](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/molecular_coulomb_cross_stress.c)
evaluates the electron Coulomb field using axisymmetric multipoles from the molecular
spinor density. It integrates the three outward face tractions separately. The finer
rule gives a cross traction of \(+0.04901548764\) hartree/bohr and an electron–nuclear
force of \(-0.04901545602\) hartree/bohr. The reciprocal force density involves the
nuclear charge in this patch. That Gaussian tail underflows at the sampled points.
The raw residual falls from \(-6.42\times10^{-7}\) to
\(+3.16\times10^{-8}\) hartree/bohr under source-grid refinement. This is an
instantaneous longitudinal traction test.

The [interval calculation](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/molecular_coulomb_cross_stress_interval.json)
uses the same moving patch for the full 0.25-a.u. span. Its longitudinal field
contribution has \(T^{0z}=0\) in the clamped nuclear frame because the selected
electric fields have zero magnetic field. The spatial traction still changes
as the surface moves. In \(cp_z\) units, the integrated force is
\(-1.855444918050918\) hartree, equal to the independently integrated matter-ledger
source at the reported precision. The cross traction is \(+1.855446048749851\)
hartree and the raw cross residual is \(+1.13\times10^{-6}\) hartree.
The combined matter and longitudinal cross residual is \(+9.45\times10^{-7}\)
hartree. Refining the time quadrature changes the cross traction by
\(1.10\times10^{-15}\) hartree·atomic-time/bohr before multiplying by \(c\).
In the [spatial refinement](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/molecular_coulomb_cross_stress_spatial_refinement.json),
the time nodes and moving geometry stay fixed. Reducing the source radial
panel width to 0.05 bohr and increasing the radial rule to order 8 and the
multipole limit to 60 brings the longitudinal cross residual to
\(-4.63\times10^{-8}\) hartree in \(cp_z\) units. The combined raw residual
is then \(-2.32\times10^{-7}\) hartree. Refining only the source panel width
has little effect. Transverse field momentum and nuclear mechanics are
separate calculations.

For the longitudinal cross energy with prescribed, time-independent
\(\phi_N\), write \(u_\times=\mathbf E_N\cdot\mathbf E_e/(4\pi)\).
In the spatial integration by parts take \(u=\phi_N\) and
\(\mathbf v=\mathbf E_e/(4\pi)\). Their derivatives are
\(\nabla u=-\mathbf E_N\) and \(\nabla\cdot\mathbf v=\rho_e\). Then
\[
u_\times=\phi_N\rho_e-\nabla\cdot(\phi_N\mathbf E_e/(4\pi)).
\]
For \(s_e=\partial_t\rho_e+\nabla\cdot\mathbf j_e\), the product rule gives
\(\partial_t(\phi_N\rho_e)+\nabla\cdot(\phi_N\mathbf j_e)
=\phi_N s_e-\mathbf j_e\cdot\mathbf E_N\). Differentiate the spatial
divergence term in \(u_\times\) to obtain the longitudinal cross flux
\(\mathbf S_\times=\phi_N(\mathbf j_e+\partial_t\mathbf E_e/(4\pi))\).
Thus the moving-domain flux is \(\mathbf S_\times\cdot n-v_nu_\times\),
and the sources are \(-\mathbf j_e\cdot\mathbf E_N+\phi_N s_e\).
This energy representative uses a longitudinal bookkeeping flux. The
transverse Poynting flux must be evaluated with the stated modal fields.
An exact manufactured moving graph checks the local identity, time caps,
all lateral faces, both charge-force terms in the cross traction and
nonzero surface sweep and continuity-defect contributions.
[Exact moving longitudinal energy and force audit](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/longitudinal_cross_moving_energy_exact_wl.json)

The first run on the archived seeded eight-mode state evaluates the
longitudinal and mixed terms on the same moving patch. At four time points
per quadrature panel, the mixed energy and \(cP_z\) residuals are
\(-2.66\times10^{-9}\) and \(+1.01\times10^{-8}\) hartree. The pure
longitudinal cross-energy balance using the Maxwell-compatible current has
a raw residual of \(+9.68\times10^{-9}\) hartree. The physical orbital-current
representative with the continuity defect retained has a residual of
\(+7.13\times10^{-6}\) hartree. The pure longitudinal cross-force and
traction sum to \(-4.72\times10^{-5}\) hartree/bohr. This screening run
uses a 0.4-bohr source panel and angular multipoles through degree 18.
The longitudinal force comparison still requires spatial and field refinement.
[Matched eight-mode longitudinal screening calculation](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/molecular_cavity_longitudinal_multimode_coarse.json)

The panel interpolation of the electronic multipoles has a direct-field
spot check at seven points. Its maximum scaled field and time-derivative
difference is \(1.54\times10^{-9}\) on the 0.1-bohr source panels and
\(4.88\times10^{-11}\) at 0.05 bohr with the same angular cutoff.
This check controls the interpolation inside the field evaluator.
The direct gauge energy and axial longitudinal force balances on the
moving patch separately require convergence of the source multipoles and
the regional volume and face integration.
[Panel interpolation control and screening calculation](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/molecular_cavity_longitudinal_multimode_coarse_panelinterp.json)

The refined eight-mode interval uses the same seed and patch, with 26
radial panels and fourth-order spatial Gauss integration. At longitudinal
cutoff \(\ell=60\), the residual in axial Coulomb impulse is
\(-4.63\times10^{-8}\) hartree in \(cP_z\) units. The independent
actual-current gauge energy residual is \(-2.26\times10^{-9}\) hartree.
The mixed longitudinal–transverse residuals are
\(+2.82\times10^{-16}\) hartree in energy and \(+1.27\times10^{-12}\)
hartree in \(cP_z\). The comparison retains the assigned and omitted
current sources at their computed values.
[Refined eight-mode longitudinal and mixed interval](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/molecular_cavity_longitudinal_multimode_GL8_panelinterp.json)

At the shared GL8 rule the matter Coulomb work and independent orbital
current calculation agree within \(5.2\times10^{-18}\) hartree. The
matter Coulomb force and independently integrated electron force agree
within \(2.3\times10^{-16}\) hartree in \(cP_z\) units. Both comparisons
use the same archived state and physical patch. The retained transverse
current projection leaves recorded omissions of \(8.75\times10^{-8}\)
hartree in work and \(5.86\times10^{-6}\) hartree in axial impulse.
[Matched matter and field source reconciliation](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/molecular_cavity_longitudinal_multimode_source_reconciliation.json)

For a diagnostic of the pure longitudinal force, let \(F_o\), \(F_p\),
and \(F_G\) denote the integrated axial pair force using the orbital
charge, the angularly projected charge, and the charge from the actual
discrete field divergence. Expand \(\partial_i T_\times^{iz}\) with
the product rule. Differentiating the trace term gives
\((E_{N,i}\partial_z E_{e,i}+E_{e,i}\partial_z E_{N,i})/(4\pi)\).
The two off-diagonal products give the Gauss force and the terms
\(-(E_{N,i}\partial_i E_{e,z}+E_{e,i}\partial_i E_{N,z})/(4\pi)\).
The nuclear field is a gradient, so its differentiated cross terms
cancel. The remaining curl volume term is
\(K=\int E_{N,\rho}(\partial_z E_{e,\rho}-\partial_\rho E_{e,z})/(4\pi)\,dV\).
With the outward traction \(\Phi\), the diagnostic identity is
\[
\Phi+F_o=(\Phi+F_G-K)+(F_p-F_G)+(F_o-F_p)+K.
\]
The discrete field derivatives differentiate the weights and nodes of
the radial Gauss rule. A fourth-order field-difference check agrees to
\(2.8\times10^{-12}\) or better on the basic molecular controls.
On three \(\ell=60\) slices the Gauss-and-curl residual on the finer
patch is at most \(4.2\times10^{-15}\) hartree/bohr. The orbital-force
residual of \(1.1\)–\(1.6\times10^{-9}\) hartree/bohr comes almost
entirely from the angular charge representation.
[Exact sloping-face control](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/molecular_coulomb_traction_defect_exact.json)
· [Three molecular slices](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/molecular_coulomb_traction_defect.json)

At fixed radial source quadrature, 128 angular nodes give an axial
impulse residual of \(+2.18\times10^{-8}\) hartree at \(\ell=84\) and
\(+1.2634\times10^{-8}\) hartree at \(\ell=96\). The 17- to 33-sample
time integration changes the last residual by \(1.19\times10^{-15}\)
hartree. At \(\ell=60\), the 33-sample Simpson integration of the
boundary and force terms reproduces the archived GL8 residual within
\(2.9\times10^{-15}\) hartree. Holding \(\ell=60\) while increasing
the angular nodes changes the three-slice force residual, so the
spherical cutoff and angular sampling both need to be reported.
[Angular source and patch controls](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/molecular_coulomb_traction_defect_angular.json)
· [Higher-angular-resolution impulse](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/molecular_coulomb_traction_defect_interval.json)

The complete longitudinal and mixed field ledger at \(\ell=96\) and
128 angular nodes reproduces the independently integrated axial impulse
residual within \(1.43\times10^{-15}\) hartree. Its actual-current gauge
energy residual is \(+1.16\times10^{-10}\) hartree. The mixed residuals
are \(+2.83\times10^{-16}\) hartree in energy and
\(-2.43\times10^{-13}\) hartree in \(cP_z\). This comparison uses the
same frozen eight-mode state, fourth-order temporal Gauss integration
between trajectory knots, and the stated clamped-nucleus patch.
[Matched higher-angular longitudinal and mixed ledger](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/molecular_cavity_longitudinal_multimode_L96_A128_GL4.json)

### Grounded scalar field in the transverse cavity

The transverse modes impose the conducting boundary at radius 16 bohr
and \(z=\pm16\) bohr. The earlier scalar solution uses a free-space
kernel. To impose a grounded scalar trace on the same frozen source,
solve \(\nabla^2h=0\) inside the cylinder with \(h=\phi_{\rm free}\)
on its boundary, then set \(\phi_D=\phi_{\rm free}-h\). On the side,
the separated modes use \(I_0(k\rho)\sin[k(z+16)]\); the endcap modes
use a radial \(J_0\) with zero rim trace and a hyperbolic sine in \(z\).
Subtract a regular harmonic polynomial through degree three that
matches the two corner values and the axial curvature of the fitted
side trace. The same subtraction makes the radial Laplacian of the
endcap remainder small at the rim by the harmonic equation at the corner.
The closed-form cylindrical test agrees in potential within
\(2\times10^{-16}\) hartree per charge on the interior probes.

For the real H₂⁺ source, the 96-mode correction lowers the maximum
sampled total tangential electric field on the side from
\(1.50\times10^{-3}\) to \(1.80\times10^{-10}\) atomic units.
On the molecular patch it changes the Coulomb cross traction by
\(+7.11\times10^{-7}\) to \(+8.73\times10^{-7}\) hartree/bohr over
the three archived time slices. Independently integrated changes in
the pair-force density cancel those shifts to \(3.5\times10^{-14}\)
hartree/bohr on the 26-panel rule. These are frozen orbital and surface
comparisons. A coupled calculation feeds the correction back into the
Hamiltonian from the same grounded action.
[Grounded-cylinder field and patch comparison](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_coulomb_dirichlet.json)

The enclosing cylinder is a separate surface from the moving AIM patch.
Integrating the total scalar-field Maxwell stress on its side and caps
changes the outward axial traction by \(+6.14\times10^{-5}\) to
\(+7.62\times10^{-5}\) hartree/bohr on the three slices. Integration
of the continuous electron charge against \(\nabla h\) gives its
reaction force in the interior. For each spherical nuclear Gaussian,
the harmonic mean-value property gives the charge times \(\nabla h\)
at the center, with the tail outside the inscribed nuclear-centered ball
negligible. The net volume reaction cancels the computed change
in enclosing traction within \(7.2\times10^{-12}\) hartree/bohr.
Under reflection across the midplane, the pure even and pure odd
contributions cancel in the axial traction. Twice the even–odd
interference integral on the upper side and cap recovers the full-wall
traction within \(4.1\times10^{-20}\) hartree/bohr in the three samples.
This enclosing-wall result uses continuous frozen charge densities.
The quantum one-electron image term follows the conditional reaction
prescription rather than a product of one-body charge averages.
[Enclosing-wall traction and independent volume reaction](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_coulomb_dirichlet.json)

The first-order electron–nuclear correction on the free even and odd
spinors is \(q_e(\phi_N^D-\phi_N^{\rm free})=+h_N\) for \(q_e=-1\).
Identical nuclei make \(h_N\) even under inversion, which removes
the off-diagonal g/u entry by symmetry. The common constant
\(h_N(0)=0.115057\) hartree cancels in the gap of normalized states.
Subtracting this constant before quadrature gives a gap shift of
\(-5.07199\times10^{-5}\) hartree at the 12-bohr cutoff. Doubling
the spatial panel count from 48 to 96 changes this centered result by
\(8.34\times10^{-14}\) hartree. Raw norms and uncentered shifts are
retained. Electron self-reaction and orbital relaxation require separate
terms in the grounded action.
[First-order reaction shifts and orbital norms](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_coulomb_dirichlet.json)

The two centered diagonal shifts now enter the matter Hamiltonian in the
16-mode C evolution. The free and shifted runs start with the same g/u
amplitudes and transverse seed and advance by 0.25 atomic time. The
electron–nuclear correction changes the final phase of \(C_g^*C_u\) by
\(+1.2680\times10^{-5}\) rad. The corresponding change in g population
is \(-5.30\times10^{-12}\), and the seeded TE coordinate changes by
\(-9.93\times10^{-13}\) bohr\(^{-1}\). An independent DOP853 integrator
using the exported matrices recovers the phase difference within
\(2.7\times10^{-15}\) rad. The maximum C energy excursion in this
projected Hamiltonian is \(2.6\times10^{-15}\) hartree. In a separate
control, adding a common 0.05-hartree offset to both orbitals leaves the
relative phase within \(1.7\times10^{-15}\) rad of the unshifted run.
The projected equations keep the clamped nuclei and the same frozen orbitals.
[C propagation and independent time-integration audit](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_projected_evolution_audit.json)

For the conditional one-electron self-image energy, solve the cylinder
Dirichlet problem for a unit source at \(Q\) and subtract the free-space
singularity. With \(G_D(P,Q)=|P-Q|^{-1}-h_Q(P)\), the quadratic action
gives the conditional diagonal energy \(U_{\rm img}(Q)=-h_Q(Q)/2\).
Differentiate both arguments on the diagonal. Green reciprocity makes the
two gradients equal at \(P=Q\), so the factor of one half cancels when
computing \(-\nabla_Q U_{\rm img}\). Off-axis sources require azimuthal
modes even though the resulting diagonal is axisymmetric. On the
cutoff-12 free orbitals, the centered image shift in the gap is
\(-1.96112\times10^{-4}\) hartree. Interpolation refinement changes it
by \(1.04\times10^{-8}\) hartree, and the tested source-series refinement
changes it by \(3.5\times10^{-10}\) hartree. The combined centered
image and electron–nuclear correction shifts the projected gap by
\(-2.46832\times10^{-4}\) hartree and the 16-mode final g/u phase by
\(+6.1708\times10^{-5}\) rad over the same 0.25 atomic-time window. An
independent integration of the projected equations agrees in the relative
phase shift to \(1.8\times10^{-15}\) rad.
[Conditional image solver and orbital contraction](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/cylinder_green_reaction_orbitals_final.json)
· [Combined projected evolution and independent audit](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/evolution_audit.json)

On the regular AIM surface from the nuclear-only reaction run, all 65
trajectory knots still admit the sampled graph. Against the matched free
trajectory, the largest differences at the sampled radii are
\(8.43\times10^{-6}\) bohr in height and \(3.54\times10^{-5}\)
bohr per atomic time in graph velocity. The population flux uses the
current and motion of this shifted surface. Including the electron image
term gives 65 regular knots again, with maximum sampled changes of
\(4.10\times10^{-5}\) bohr and \(1.72\times10^{-4}\) bohr per atomic time.
[Matched free and nuclear-reaction surface traces](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_nuclear_projection_wall_audit.json)
· [Combined reaction surface trace](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/wall_comparison.json)

On the eight-mode moving patch the Ward calculation uses the local
effective scalar energy \(U=h_N+U_{\rm img}\), with its common center
value subtracted. The density and geometric conormal come from the
corresponding shifted trajectory. The frozen-orbital propagation uses
\(PUP\), where \(P\) projects onto the even and odd free orbitals. Its
local Dirac residual therefore contains
\(R_U=(PUP-U)\psi\), distinct from the transverse projection and the
time interpolant. In the number balance \(2\operatorname{Im}(\psi^\dagger
U\psi)=0\) pointwise, because \(U\) is real. Writing out the remaining
two terms gives
\[
 2\operatorname{Im}(\psi^\dagger PUP\psi)
 = 2(\delta E_u-\delta E_g)\operatorname{Im}(C_g^* C_u\,\psi_g^\dagger\psi_u).
\]
The integral of this scalar projection source over the moving patch is
\(-2.04943\times10^{-6}\) electron. Multiplying by \(c^2\) reproduces the
difference between the full and rest-subtracted scalar Ward sources to
\(1.4\times10^{-17}\) hartree across the two quadratures. The 13-panel
cap-plus-lateral balance with all off-shell terms gives residuals
\(-5.04\times10^{-8}\) hartree for energy and \(+1.75\times10^{-9}\)
hartree for \(cP_z\). The pointwise divergence formulation integrates
to a remainder below \(2.4\times10^{-15}\) hartree. These are balances
of projected Dirac matter in the specified local potential. The effective
image term does not supply a Maxwell stress by itself. Orbital relaxation
and a shared regional field-and-matter action remain to be evaluated.
[Local scalar values and derivatives](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_nuclear_and_image_scalar.json)
· [Eight-mode moving matter ledger](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/ward_p13_s4_final.json)

### The scalar cross action on the moving patch

At each time let \(\phi_N\) and \(\phi_e\) denote the scalar fields of
the nuclear and electronic charges with the same boundary condition, and
let \(\mathbf E_s=-\nabla\phi_s\). The cross field action density is
\(\mathbf E_e\cdot\mathbf E_N/(4\pi)\). Its two source terms are
\(-\rho_e\phi_N\) and \(-\rho_N\phi_e\). To eliminate the field on a
spatial slice, use \(u=\phi_N\) and \(\mathbf v=\mathbf E_e\). Then
\(\nabla u=-\mathbf E_N\), \(\nabla\cdot\mathbf v=4\pi\rho_e\), and
\[
\frac{1}{4\pi}\int_{\Omega(t)}\mathbf E_e\cdot\mathbf E_N\,dV
 =\int_{\Omega(t)}\rho_e\phi_N\,dV
  -\frac{1}{4\pi}\int_{\partial\Omega(t)}\phi_N\mathbf E_e\cdot\mathbf n\,dS .
\]
Interchanging electron and nucleus gives the second route. Averaging
their right-hand sides and adding the two source terms yields
\[
L_{\Omega,\mathrm{cross}}=-\frac12\int_{\Omega(t)}(\rho_e\phi_N+\rho_N\phi_e)\,dV
-\frac{1}{8\pi}\int_{\partial\Omega(t)}
 (\phi_N\mathbf E_e+\phi_e\mathbf E_N)\cdot\mathbf n\,dS .
\]
The conductor sets the potential to zero on the enclosing wall. A moving
AIM patch inside it generally retains the face term. This integration by
parts is spatial at each time. The sweep belongs to the energy and
momentum balances over time.

For the same scalar-shifted state, the free-space field control on the
13-panel patch agrees between the raw and reduced cross action within
\(2.0\times10^{-10}\) hartree atomic time. A cache of the free-space
spinor products reproduces the separately assembled Coulomb potential,
electric field, and its time derivative on the longitudinal test points
within \(1.6\times10^{-15}\) in their atomic units. The cache keeps the
time-independent products and evaluates their density-matrix weights
and time derivatives along the same trajectory as the moving patch.
[Free-space cross-action and cache control](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/maxwell_Free_same_state_p13_GL4.json)

For the grounded version, solve the conductor trace separately for the
nuclear charge, the two diagonal electron densities, and the real and
imaginary orbital products. Recombine the four electronic fields using
\(|C_g|^2\), \(|C_u|^2\), \(2\operatorname{Re}(C_g^*C_u)\), and
\(-2\operatorname{Im}(C_g^*C_u)\), with the electron charge already in
each field. Differentiating these weights gives the harmonic part of
\(\dot{\mathbf E}_e\) in \(\mathbf j_L=-\dot{\mathbf E}_e/(4\pi)\).
The maximum sampled conductor potential residual for an individual
channel is \(3.2\times10^{-11}\) hartree per unit charge. The full
moving-patch calculation uses fresh Dirichlet fields at all time nodes.
At 26 radial panels, the net cross traction with the Dirichlet field
changes from the free-field control by \(+1.98\times10^{-7}\) hartree
atomic time per bohr. The independent volume force changes by the
opposite amount to within \(8.3\times10^{-15}\) in those units.
The grounded direct and reduced cross actions agree within
\(1.9\times10^{-10}\) hartree atomic time.
[Harmonic field basis and validation](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/harmonics_used.validation.json)
· [Grounded moving Maxwell ledger](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/maxwell_Dirichlet_same_state_p26_GL4.json)

The matched regional ledger adds the retained transverse stress,
the grounded Coulomb cross and mixed stresses, and Dirac matter from the
same shifted state and moving boundary. The independently integrated
nuclear exchange agrees between the matter and cross-field routes within
\(6.7\times10^{-16}\) hartree in axial impulse and \(8.7\times10^{-18}\)
hartree in work at the two spatial resolutions. Refining the patch from
13 to 26 radial panels reduces the energy residual after explicit sources
from \(-5.04\times10^{-8}\) to \(-6.03\times10^{-10}\) hartree. At 26
panels the rest-subtracted energy residual is \(-1.41\times10^{-11}\)
hartree and the \(cP_z\) residual is \(+1.26\times10^{-8}\) hartree. The
last residual is dominated by the longitudinal force/traction comparison.
An equivalent energy route puts
\(\phi_N(\mathbf j_e-\mathbf j_L)\cdot\mathbf n\) on the lateral faces
and keeps \(\phi_N(\partial_t\rho_e+\nabla\cdot\mathbf j_e)\) in the
volume. In the regional energy ledger the conditional electron image work
appears explicitly on matter. The axial ledger below pairs its impulse
with the corresponding conditional electrostatic traction.
[Combined matter and field balance at 26 panels](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/combined_grounded_patch_p26_GL4.json)

### Conditional electron self-image traction and the regional action

For a conditional charge at \(Q\), set
\(\mathbf E_D=\mathbf E_0+q\nabla_P h_Q\). Subtract the free point-charge
Cauchy stress \(\sigma[\mathbf E_0]\) before taking the point limit.
The remaining tensor is linear in the singular field near \(Q\), plus
a regular quadratic term. Its distributional divergence is
\(q^2\delta_Q\nabla_P h_Q(P)|_{P=Q}\). The result follows by integrating
first outside a small sphere around \(Q\). The cross term on that sphere
gives the charge times the regular electric field at its center. Twelve
direct face integrations on the three sampled H₂⁺ patch shapes agree
with the enclosed axial force within \(1.12\times10^{-19}\) hartree/bohr.
The fixtures include a charge that passes from outside to inside as the
top face moves. Separate cylinder-wall tests compare the conductor traction
with the opposite point image force at axial and off-axis positions.
[Conditional patch face tests](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/conditional_point_patch_stress.json)
· [Whole-cylinder point traction and plane control](../rfwb-conditional-wall-stress/tools/research/conditional_wall_stress/conditional_wall_stress.md)

The molecular expectation integrates the conditional charge force
against the electron density inside the same moving region. It uses a
separate analytic observation derivative of the cavity Green function.
The matter calculation uses the gradient of the effective diagonal
energy. At 26 panels the independent net outward conditional \(cP_z\)
flux is \(+7.03238\times10^{-5}\) hartree. It cancels the matter image
source within \(4.9\times10^{-18}\) hartree. The remaining axial
residual of the combined retained sectors is \(1.26\times10^{-8}\)
hartree. The conditional molecular calculation gives the net traction.
[Molecular conditional traction and combined axial balance](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/combined_grounded_patch_conditional_p26_GL4.json)

On the enclosing cylinder, the even orbital densities give zero axial
conditional traction by reflection. The real g/u interference contributes
a wall traction matrix element of \(+1.566869042\times10^{-4}\)
hartree/bohr from direct endcap mode orthogonality. The opposing image
force from the derivative of the reciprocal Green diagonal agrees within
\(1.31\times10^{-12}\) hartree/bohr. Contracting with the real g/u
interference along the same shifted trajectory gives a conductor impulse
of \(-1.77052\times10^{-5}\) hartree atomic time per bohr. The sum with
the independent electron impulse is \(-1.47\times10^{-13}\) in those
units.
[Whole-cylinder molecular conditional impulse](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/conditional_wall_time_contraction.json)

The finite-part conditional field energy on the same region also has a
face term. With \(u=\phi\) and \(\mathbf v=\mathbf E\), use
\(\nabla u=-\mathbf E\) and \(\nabla\cdot\mathbf v=4\pi\rho\) in
each of the grounded and free field integrals, and subtract them before
taking the point limit:
\[
\Delta U_{\rm field,\Omega}=
 \tfrac12 q\,\Delta\phi(Q)\,\mathbf 1_\Omega(Q)
 -\tfrac1{8\pi}\int_{\partial\Omega}
       (\phi_D\mathbf E_D-\phi_0\mathbf E_0)\cdot\mathbf n\,dS.
\]
Adding the change in the charge-coupling action reverses the sign of the
localized image energy and retains the same face term. A Dirac evolution
using the eliminated image operator already carries this localized
action. Recovering the regional field-and-charge action also requires the
face term. In six axial point cases, the direct volume integral agrees
with the reduced expression within \(8.2\times10^{-18}\) hartree.
The molecular expectation of the conditional energy faces and energy
transport is a separate calculation.
[Conditional electric energy and scalar action tests](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/conditional_patch_point_energy.json)

For the archived eight-mode scalar-shifted trajectory with frozen g/u
orbitals, evaluating the molecular expectation of the face integral gives
\(-B_\Omega=6.44569\times10^{-4}\) hartree initially and
\(8.31488\times10^{-4}\) hartree at the final cap. The coarse and refined
evaluations differ by about \(2.5\times10^{-9}\) hartree or less at the two
endpoints. The refinement covers the orbital source and the moving patch;
an axial point fixture checks the separate conditional kernel. The evolving
face term now has a 65-knot frozen-state history. Its endpoints differ by
\(-1.8691880\times10^{-4}\) hartree. On a separate three-node time rule, the
fixed-geometry density-rate contribution is
\(-1.0377730\times10^{-4}\) hartree and the moving-geometry face contribution
is \(-8.313800\times10^{-5}\) hartree. Their sum differs from the endpoint
change by \(-3.51\times10^{-9}\) hartree. The face history uses the frozen
scalar-shifted trajectory. The relaxed evaluation and independent
molecular field-energy sweep remain open.
Integrating the uncentered face action \(-B_\Omega\) on that frozen
history gives \(+1.841785972526\times10^{-4}\) hartree atomic time.
The three-node Simpson result differs by \(+6.52\times10^{-11}\)
in the same units. This time-refinement comparison uses a fixed
source-space and face quadrature.
[Molecular conditional energy faces and controls](../rfwb-conditional-molecular-face-energy/build/research/conditional_molecular_face_energy/results/summary.json)
· [65-knot frozen-state scalar-face history and three-node rate split](../rfwb-conditional-molecular-face-energy/build/research/conditional_molecular_face_energy/results/molecular_B_time_history.json)
· [Face action versus time quadrature](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/frozen_conditional_face_action_time_quadrature.json)

#### Conditional energy as the source crosses a face

Let \(K(P,Q)=(|E_D(P;Q)|^2-|E_0(P;Q)|^2)/(8\pi)\) and define
\(M_\Omega(Q)=\int_\Omega K(P,Q)\,dP\). Write
\(E_D=E_0+E_{\rm reaction}\) before expanding the squares. Away from the
conductor the reaction field is smooth in the two points, so the integrand
is bounded locally by \(C(1+|P-Q|^{-2})\). Its integral within a ball of
radius \(\epsilon\) about \(Q\) is \(O(\epsilon)\). To compare two nearby
positions of \(Q\), remove a small ball containing both singularities, use
continuity on the remainder, then let the ball shrink. This shows that
\(M_\Omega(Q)\) is continuous across a smooth internal face. The finite-part
identity above gives \(B_\Omega(Q)=U_{\rm img}(Q)\mathbf 1_\Omega(Q)-M_\Omega(Q)\).
Thus the face integral has a jump of \(U_{\rm img}\) when the source enters
the region. The local image term carries the same jump.

For an ensemble density \(n(Q,t)\), write an overbar for the expectation over
\(Q\). Since \(\partial_t\mathbf 1_\Omega=v_n\delta_{\partial\Omega}\),
differentiate the mean face integral at fixed \(n\) to obtain
\[
 \left.\frac{d\overline{B_\Omega}}{dt}\right|_n
   =\int_{\partial\Omega} v_n\big[n U_{\rm img}-\overline K\big],dS.
\]
The top sweep of the physical field energy uses only \(v_n\overline K\).
The face derivative has the additional term \(v_n nU_{\rm img}\).

For the change of source density on a fixed region, put
\(\partial_t n=S_N-\nabla_Q\cdot\mathbf j_N\). In integration by parts,
take \(u=B_\Omega\) and \(\mathbf v=\mathbf j_N\). On the smooth pieces
\(\nabla_Q\cdot(u\mathbf v)=\mathbf v\cdot\nabla_Q u+u\nabla_Q\cdot\mathbf v\).
Apply this inside and outside \(\Omega\), using opposite normals on their
shared face. The two internal face terms leave minus the jump times the
outward current. On the complete source domain \(D\) this gives
\[
 \left.\frac{d\overline{B_\Omega}}{dt}\right|_\Omega
   =\int_D \left(S_N B_\Omega+\mathbf j_N\cdot\nabla_Q^{\rm pw} B_\Omega\right)dQ
    -\int_{\partial\Omega} U_{\rm img}\mathbf j_N\cdot n_\Omega\,dS
    -\int_{\partial D} B_\Omega\mathbf j_N\cdot n_D\,dS.
\]
Here the superscript \({\rm pw}\) means differentiate on each side of the
face. With both contributions present the jump term is the local image
energy times minus the current relative to the moving boundary. It cancels
the same term in \(d\overline{U_{\rm img}\mathbf 1_\Omega}/dt\). If the
operator uses the centered potential \(U_{\rm img}-U_*\), the corresponding
face representative is \(B_\Omega-U_*\mathbf 1_\Omega\).

For a unit charge at height \(a>0\) above a grounded plane, integrate the
field kernel over the two coordinates parallel to the plane. The image
self term gives \(1/[8(z+a)^2]\). The tangential Fourier transform of the
Coulomb potential is \(2\pi e^{-k|z-a|}/k\). In the field product the
tangential and normal parts have relative factor
\(1+\operatorname{sgn}(z-a)\), leaving the radial Fourier integral
\(\int_0^\infty k e^{-k(|z-a|+z+a)}dk=1/(|z-a|+z+a)^2\).
The net plane kernel is
\(1/[8(z+a)^2]-\mathbf1_{z>a}/(4z^2)\). The raw C17 calculation contracts
the two electric fields in real space and integrates both caps and the
source and sweep rates. Its cap-change residual is
\(-4.34\times10^{-18}\) hartree. At the midpoint the field sweep per unit
height is \(-0.01669125\) hartree/bohr, and the face derivative is
\(-0.05027304\) hartree/bohr after the
\(-0.06696429\) hartree/bohr contact contribution. The control supplies
the surface-crossing check for the cylindrical molecular calculation.
[Direct grounded-plane energy and face check](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/conditional_plane_energy_contact_raw.json)
· [Exact Wolfram identities](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/conditional_plane_energy_contact_exact.json)
· [Raw C and exact comparison](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/conditional_plane_energy_contact_agreement.json)

For the direct ensemble kernel near the moving face, an observation-centered
ball makes the free–reaction cross term easier to integrate. In such a ball
put \(\mathbf u=Q-P\) and \(\mathbf F(Q)=q n(Q)E_{\rm reaction}(P,Q)\).
The cross integrand is \(-\mathbf u\cdot\mathbf F(P+\mathbf u)/(4\pi|\mathbf u|^3)\).
Subtract \(\mathbf F(P)\) inside this ball. Its integral is zero by oddness,
and the remaining singularity has order \(1/|\mathbf u|\). For a smoother
quadrature also subtract \((\nabla_Q\mathbf F)(P)\mathbf u\). On a ball of
radius \(\ell\), the integral of \(u_i u_j/|\mathbf u|^3\) is
\(2\pi\ell^2\delta_{ij}/3\). Restore the resulting cross contribution
\(-\ell^2\operatorname{tr}\nabla_Q\mathbf F(P)/6\) analytically. The ball must
lie in the source integration domain. The fixed-geometry source term can
use the same subtraction with \(\partial_t n\) in place of \(n\).

The direct Fourier evaluation must keep the opposite angular derivatives
of the free and reaction potentials. With \(\theta=\phi_P-\phi_Q\),
write the \(m>0\) sectors as \(2G_m\cos m\theta\) and
\(2h_m\cos m\theta\). Since the free field is \(-\nabla_P G\) and the
reaction field is \(+\nabla_P h\), their azimuthal components are
\(+2mG_m\sin m\theta/r_P\) and \(-2mh_m\sin m\theta/r_P\).
The angular average of their product is therefore
\(-2m^2G_mh_m/r_P^2\). Direct full-angle integration of radial,
azimuthal, and axial products on a source ring confirms this sign and
agrees with the Fourier contraction within \(9.7\times10^{-20}\) in
atomic units. With the corrected sign, the frozen row-32 scalar top
sweep changes from \(-1.463\times10^{-6}\) to
\(-3.114\times10^{-6}\) hartree per atomic time. The refined direct
quadrature gives \(-3.115\times10^{-6}\), leaving
\(3.47\times10^{-9}\) hartree per atomic time against the pinned local
contact and independently displaced face derivative.
[Angular sign control](build/flagship-moving-atom/h2plus-common-action/scalar-image/azimuth-match-frozen-16.json) ·
[Refined frozen midpoint](build/flagship-moving-atom/h2plus-common-action/scalar-image/azimuth-match-frozen-24-rule1.json)

For the relaxed real H₂⁺ replay, write the cross expectation at each
observation point as
\[
 \overline{\mathbf E_0\cdot\mathbf E_R}(P)=
 \overline{\mathbf E_0}(P)\cdot\mathbf E_R(P,P)
 +\int n(Q)\mathbf E_0(P,Q)\cdot
    [\mathbf E_R(P,Q)-\mathbf E_R(P,P)]\,dQ .
\]
The C multipole field gives the first term independently. In the second,
the subtracted reaction field is \(O(|P-Q|)\), reducing the free-field
singularity from \(1/|P-Q|^2\) to \(1/|P-Q|\). Evaluate the square
of the reaction field directly. On the true traced top at the initial,
middle and final knots, the 16-node/source-rule-0 and 24-node/source-rule-1
spatial calculations give three-knot Simpson sweeps of
\(-7.796803\times10^{-7}\) and \(-7.796570\times10^{-7}\) hartree.
The refined midpoint rate is \(-3.118663\times10^{-6}\) hartree per
atomic time. With the local uncentered crossing term, this gives a
predicted fixed-density face shape derivative of about
\(-3.32702\times10^{-4}\) hartree per atomic time. The independently
displaced face at \(\delta t=1/1024\) agrees within
\(4.43\times10^{-10}\) hartree per atomic time.
[Relaxed regular sweep, 16 nodes](build/flagship-moving-atom/h2plus-common-action/scalar-image/relaxed-conditional-K-sweep-16-rule0.json) ·
[Relaxed regular sweep, 24 nodes](build/flagship-moving-atom/h2plus-common-action/scalar-image/relaxed-conditional-K-sweep-24-rule1.json) ·
[Independent midpoint face displacement](build/flagship-moving-atom/h2plus-common-action/scalar-image/relaxed-B-shape-midpoint-d1024.json)

Over the interval, the reduced conditional field-energy cap change is
\(-1.04189666\times10^{-6}\) hartree. Holding the surface fixed and
contracting the signed \(\partial_t n\) gives integrated transport
\(-2.62270923\times10^{-7}\) hartree. Adding the independently integrated
top sweep leaves a raw residual of \(+3.12\times10^{-11}\) hartree.
This comparison uses cap energies from the scalar face reduction and a
three-knot time rule for the regular terms. For the local part of the
face-action derivative, directly integrate the fixed-surface rate and the
top crossing at nine knots. Its cap-change comparison leaves
\(+7.60\times10^{-12}\) hartree. Add the conditional field energy to the
regional cap, the localized relative image-energy flux to the lateral
flux, and the independently integrated face derivative to the boundary
balance. Replace the matter image work with the localized continuity
source. The combined residuals are \(-5.80\times10^{-10}\) hartree for
energy and \(+9.53\times10^{-12}\) for rest-subtracted energy. These
values refer to the archived prescribed-nucleus, two-dressed-orbital,
eight-mode model. [Scalar transport and augmented regional balances](build/flagship-moving-atom/h2plus-common-action/scalar-image/relaxed-conditional-energy-transport.json)

### Orbital relaxation on the grounded moving patch

The first relaxation step uses the static nuclear and conditional image
potential to mix each target with same-parity finite-nucleus Dirac
orbitals through axial level \(k=5\). The C replay re-solves and phase-aligns
the bare orbitals, normalizes their mixtures with the full overlap matrix,
and recomputes the eight retained transverse mode matrix elements. Three
runs use the same seed and time interval: frozen orbitals with first-order
energies, frozen orbitals with second-order energies, and relaxed orbitals
with those same second-order energies. The maximum sampled graph-height
shift from the first run is \(5.85\times10^{-8}\) bohr for the energy-only
change and \(4.31\times10^{-5}\) bohr with orbital relaxation. All 65 saved
times have regular surfaces. An independent DOP853 trajectory agrees with
the C RK4 states within \(1.39\times10^{-13}\). Wolfram verifies the
second-order contraction, overlap normalization, parity, and matter
equation at each saved time.
[Trajectory and surface comparison](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/audit_p13.json)
· [Wolfram response and Hamiltonian audit](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/audit_wolfram_p13.json)

The direct signed integral of \(\partial_t J^0+\nabla\cdot\mathbf j\)
over the moving patch changes from \(-2.037\times10^{-6}\) to
\(-1.162\times10^{-6}\) electron, a 43% reduction in magnitude. The cap
and lateral fluxes, with an explicit sweep term, reproduce this nonzero
volume source. Refinement from 8 to 13 radial panels reduces the relaxed
balance residual from \(6.9\times10^{-11}\) to \(2.8\times10^{-12}\)
electron. These runs use clamped nuclei, a static first-order orbital
response and eight dynamical transverse modes. The grounded longitudinal
field and the regional action and stress still need evaluation on these
same relaxed fields and moving surfaces.
[Relaxed surface and charge-balance quadrature](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/run_p13_relaxed_wall.json)
· [Reproduction manifest](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/verification.json)

Extending the static response through \(k=9\) changes the relaxed surface
height by up to \(6.93\times10^{-6}\) bohr relative to \(k=5\). The
signed patch source becomes \(-9.79\times10^{-7}\) electron, with a
\(2.82\times10^{-12}\)-electron balance residual at 13 radial panels.
The highest two contributing orbitals have cutoff norms of about 0.950
and 0.838 at the 12-bohr response quadrature, respectively. Keep the
\(k=5\) result as the reference for the matched field replay while the
radial dependence of the higher response states is resolved.
[Order-9 response and cutoff refinement](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k9/response_combined_k9.json)
· [Order-9 trajectory and charge audit](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k9/audit.json)
· [Order-9 Wolfram Hamiltonian check](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k9/audit_wolfram.json)

Using the same dressed spinors, the matter Ward integration recomputes the
mode matrix elements and agrees with the saved Hamiltonian derivative to
\(2.3\times10^{-16}\) hartree at the knots. The linear momentum, energy,
and angular momentum use the same cap and face quadratures. For the angular
column, differentiate \(xT^{\mu y}-yT^{\mu x}\) before setting \(y=0\).
The product derivatives are \(T^{xy}-T^{yx}=0\), so the meridian divergence
is \(r\partial_\mu T^{\mu y}\). The integrated angular Lorentz source agrees
with the separate Pauli-current contraction to rounding. Wolfram verifies
the axial angular Ward identity with an exact polynomial spinor and field.
[Exact off-shell Ward and axial angular checks](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/dirac_offshell_ward.json)

At 26 radial panels, the balance residuals after the explicit matter
sources are \(-6.04\times10^{-10}\) hartree for energy,
\(-1.69\times10^{-11}\) hartree for \(cP_z\), and
\(-1.37\times10^{-11}\) hartree bohr for \(cL_z\). The separate direct
volume divergence agrees with the corresponding Lorentz and off-shell
sources within \(2.4\times10^{-15}\) for energy and
\(5.4\times10^{-18}\) for angular momentum in their respective units.
The grounded scalar field basis has also been tabulated for these same
dressed orbitals, including both diagonal densities and the real and
imaginary interference channels. Cap, lateral, and source integrals of
the longitudinal and mixed Maxwell stresses on the relaxed patch are
separate calculations.
[Dressed matter Ward ledger at 13 radial panels](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/ward_relaxed_p13_angular_GL4.json)
· [Dressed matter Ward ledger at 26 radial panels](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/ward_relaxed_p26_angular_GL4.json)
· [Dressed grounded field basis](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/relaxed_grounded_basis_harmonics.validation.json)

The separate transverse Maxwell integrator uses the same relaxed spinors,
amplitudes and moving faces. Its projected-source balance at 26 radial
panels closes within \(3.0\times10^{-16}\) hartree for energy,
\(9.6\times10^{-16}\) hartree for \(cP_z\), and
\(1.7\times10^{-15}\) hartree bohr for \(cL_z\). The regional angular
momentum source from the orbital charge and current is
\(+1.091\times10^{-5}\) hartree bohr. The retained modal projection gives
\(+2.617\times10^{-9}\) hartree bohr, so the projection difference must
remain explicit in the combined ledger. After accounting for it and the
other explicit sources the combined angular residual is
\(-1.37\times10^{-11}\) hartree bohr. The independent direct and
integration-by-parts transverse field actions differ by
\(5.8\times10^{-20}\) hartree atomic time in the GL4 calculation.
[Matched matter and transverse Maxwell balance](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/combined_relaxed_matter_transverse_p26.json)
· [Transverse quadrature and action](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/transverse_relaxed_p26_GL4.json)

For both caps, the top, the floor and the cylinder, Wolfram reconstructs
the Dirac tensor from the four-spinor and its derivatives and the transverse
Maxwell tensor from \(F^{\mu\nu}\). The \(\mathcal G_{4,4,0}\) spin lift
acts on the Witt vector carrying the metric-raised conormal. Its vacuum
commutator recovers all four components of the traction on each sample.
The largest scaled ordinary-to-Witt discrepancy is
\(6.4\times10^{-14}\). Transforming the conormal and tensor by a boost
gives the transformed flux within \(4.1\times10^{-13}\), scaled. The
local test covers the matter and transverse field sectors.
[Raw relaxed face samples and native Wolfram contractions](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/witt_audit.json)

For the part of the image energy supported at the electron, write
\(U=U_{\rm img}(\mathbf r)-U_{\rm img}(0)\) and use
\(\partial_t n+\nabla\cdot \mathbf j_N=S_N\). Multiplying by \(U\) and
expanding \(\nabla\cdot(U\mathbf j_N)=U\nabla\cdot\mathbf j_N+\mathbf j_N\cdot\nabla U\)
gives \(\partial_t(Un)+\nabla\cdot(U\mathbf j_N)=US_N+\mathbf j_N\cdot\nabla U\).
Integrate this equation over the moving patch. The outward top term
contains \(U\mathbf j_N\cdot n_\Omega-U n u_n\). The integrated
\(\mathbf j_N\cdot\nabla U\) term is the negative of the matter image work.
The volume source \(\int U S_N\,dV\,dt\) is \(+5.27\times10^{-11}\)
hartree. The independently evaluated caps, face and sweep terms give
residuals \(1.28\times10^{-16}\) and \(2.76\times10^{-19}\) hartree at
13 and 26 radial panels. The nonlocal conditional image field also
carries its own face term, evaluated separately.
[Localized centered image-energy transport](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/ward_relaxed_p26_image_transport.json)

The first full grounded and mixed field integration on the relaxed path
was diagnostic. The independent nuclear work and force agree with the
matter integral, while the longitudinal field axial momentum has a
residual of \(+0.2259\) hartree. The two scalar cross-action reductions
disagree by \(2.62\times10^{-3}\) hartree atomic time. The initial adapter
adds the nuclear harmonic row to the electron and electron time-derivative
fields and omits the floor from the scalar action face integral. The next
comparison uses corrected harmonic weights and all three faces, with the
free electron field validated independently at common points before
assessing the integrated balance.
[First full grounded integration and failed balance diagnostic](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/combined_relaxed_grounded_p13.json)

An independent axial check explains the dominant field error. Center
spherical coordinates at the observation point \(z_0\), put \(s\) for
the distance and \(u\) for the polar cosine. For the signed electron
density \(\rho_e\), the free-space potential is
\(2\pi\int ds\,s\int du\,\rho_e\), and the axial field is
\(-2\pi\int ds\int du\,u\rho_e\), evaluated at
\((s\sqrt{1-u^2},z_0+su)\). The spherical measure cancels the Coulomb
singularity before sampling. At the three tested times and axial points,
the old multipole result misses \(+0.53\) to \(+0.71\) hartree per unit
charge. It had reused the outermost panel in every exterior radial sum.
After accumulating each exterior panel once, the maximum differences
are \(1.09\times10^{-7}\) hartree per unit charge in the potential and
\(2.91\times10^{-7}\) in the axial field in atomic units. Direct quadrature
changes those comparisons by at most \(2.71\times10^{-9}\) between its
two resolutions.
[Before the exterior sum correction](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/direct_free_axis_field_control_before_suffix_fix.json)
· [Corrected field against direct Coulomb integration](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/direct_free_axis_field_control.json)

At 26 radial panels, the corrected longitudinal and mixed field energy
balances have residuals of \(-7.91\times10^{-15}\) and
\(+2.82\times10^{-16}\) hartree. With the matched Dirac matter and transverse
field contributions, the signed energy residual is \(-6.04\times10^{-10}\)
hartree, or \(-1.41\times10^{-11}\) hartree after subtracting the rest-energy
balance. The axial momentum residual in \(cP_z\) units is
\(+1.26\times10^{-8}\) hartree. The two scalar cross-action routes differ by
\(-1.82\times10^{-10}\) hartree atomic time. The local Witt reconstruction
also passes on the matched caps and lateral faces with the corrected grounded
fields. The conditional image field energy flux remains an open term in the
action and balance ledger for this clamped-nucleus model.
[Corrected combined balance](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/combined_relaxed_grounded_p26.json)
· [Grounded native Wolfram/Witt traction audit](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/witt_grounded_audit.json)

The mixed longitudinal–transverse axial torque has a separate direct-volume
check at 13 radial panels. The moving boundary and actual-charge Lorentz
source differ by \(-1.21\times10^{-12}\) hartree bohr. The finer integral of
the directly differentiated stress differs from the moving-boundary result
by \(-2.64\times10^{-12}\) hartree bohr. The audit checks the four time-dependent
density-matrix weights, face orientations, and vanishing coefficient of the
mode-acceleration defect in the axial mixed divergence.
[Mixed angular-momentum ledger](../rfwb-spatial-g-longitudinal/build/molecular-longitudinal-witt8/molecular_relaxed_axisymmetric_mixed_angular_current.json)
· [Wolfram audit](../rfwb-spatial-g-longitudinal/build/molecular-longitudinal-witt8/molecular_relaxed_axisymmetric_mixed_angular_current_wl.json)

The independent conditional electrostatic traction now uses the exact same
relaxed density, caps, and patch as the 26-panel matter calculation. The
outward conditional \(cP_z\) flux is \(+7.029803892484038\times10^{-5}\)
hartree, opposite the matter image impulse to \(4.88\times10^{-18}\)
hartree. Including this traction and removing the corresponding explicit
matter source leaves a signed combined axial residual of
\(+1.26\times10^{-8}\) hartree. The separate conditional field-energy
transport remains open.
[Independent conditional traction](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/relaxed_conditional_axial_traction_p26.json)
· [Matched axial balance including conditional traction](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/combined_relaxed_grounded_conditional_p26.json)

The relaxed molecular Ward output also gives the centered scalar-face
contact without a nonlocal quadrature. The ordinary current terms on the
top, floor, and cylinder enter with their signs reversed. The outward
moving-surface sweep enters with its sign reversed as well. At 26 radial
panels the top shape contact is \(-7.80120\times10^{-8}\) hartree and the
sum of source-current contacts is \(+3.03574\times10^{-7}\) hartree, giving
\(+2.25562\times10^{-7}\) hartree in total. The GL4 and GL8 results differ by
\(1.43\times10^{-21}\) hartree. Subtracting the contact and bulk source from
the localized cap change leaves \(+2.76\times10^{-19}\) hartree. These
values use \(B_\Omega-U_*\mathbf1_\Omega\) and give its contact only. The
regular nonlocal energy term still requires the cylindrical kernel.
To restore the uncentered representative, subtract the rest-subtracted
energy flux from the full matter energy flux to get \(c^2\) times the
relative number flux. The integrated number flux is \(-0.0065233074\),
with a raw number balance residual of \(-3.14\times10^{-14}\).
The independent image diagonal at the cavity origin gives
\(U_*=-0.02877145609\) hartree. The contact shift \(-U_*\Phi_N\) is
\(-1.87685052312\times10^{-4}\) hartree. The resulting uncentered
contact is \(-1.87459490793\times10^{-4}\) hartree. Restoring
\(U_*\Delta N\) on the caps and \(U_*\int S_N\) in the source leaves
a local residual \(+9.03\times10^{-16}\) hartree. This constant
contribution follows the same number balance in both representatives.
[Relaxed molecular centered contact and traction](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/combined_relaxed_grounded_conditional_and_contact_p26.json)

The matched axial angular subtotal uses the 65-knot response, 26 radial
panels, fourth-order spatial quadrature, and eighth-order time quadrature.
It includes Dirac matter, the retained transverse field, and mixed Maxwell
stress using the corrected grounded harmonics. The cap change in \(cL_z\) is
\(+0.1276431327\) hartree bohr. The raw cap-plus-face balance is
\(-3.1296802932\times10^{-5}\) hartree bohr. The separate volume ledger
differs by \(-1.63\times10^{-11}\) hartree bohr. The axisymmetric conditional
electrostatic sector has zero axial torque. The measured off-shell matter
term and actual-to-projected transverse current difference remain explicit.
[Matched axial angular balance and signs](../rfwb-spatial-g-longitudinal/build/molecular-longitudinal-witt8/molecular_relaxed_axisymmetric_angular_subtotal.json)

#### Energy-preserving step from the common projected Hamiltonian

For a fixed positive overlap matrix \(S\) and an affine matter matrix
\(H(a)=H_0+\sum_m a_m F_m\) with Hermitian \(F_m\), write the classical
mode energy as \(\tfrac12\sum_m(p_m^2+\omega_m^2a_m^2)\) in mass-normalized
coordinates. The continuous action uses the electronic derivative term
\(\tfrac i2(C^\dagger S\dot C-\dot C^\dagger SC)\), the interaction
\(-C^\dagger H(a)C\), and the oscillator Lagrangian
\(\tfrac12\sum_m(\dot a_m^2-\omega_m^2a_m^2)\). Treat \(C,C^\dagger\) as
independent variations and fix the endpoints. For the term
\(-\tfrac i2\int \delta\dot C^\dagger SC\,dt\), take
\(u=\delta C^\dagger\), \(v=SC\), so \(dv=S\dot C\,dt\).
The endpoint term \(-\tfrac i2[\delta C^\dagger SC]\) vanishes and the
volume term adds a second \(\tfrac i2\delta C^\dagger S\dot C\).
The coefficient of \(\delta C^\dagger\) then gives
\(iS\dot C=H(a)C\). For the oscillator term use
\(u=\delta a_m\), \(v=\dot a_m\) in
\(\int\delta\dot a_m\dot a_m\,dt\).
Its endpoint term \([\delta a_m\dot a_m]\) vanishes. The remaining
coefficient gives
\(\ddot a_m+\omega_m^2a_m=-C^\dagger F_m C\).
Thus the same matrix supplies the orbital perturbation and the
source of the corresponding mode.

For the two ends of a discrete step, bars denote arithmetic means.
The Cayley matter update and the mode update are
\[
 iS\Delta C=\Delta t H(\bar a)\bar C,\qquad
 \Delta a_m=\Delta t\bar p_m,\qquad
 \Delta p_m=-\Delta t\left(\omega_m^2\bar a_m+
       \frac{C_0^\dagger F_m C_0+C_1^\dagger F_m C_1}{2}\right).
\]
For the electronic norm the difference is
\(2\operatorname{Re}(\bar C^\dagger S\Delta C)=0\), since the update leaves
the real form \(\bar C^\dagger H(\bar a)\bar C\) multiplied by \(-i\).
To compute the electronic energy difference, add and subtract the two
endpoint matter forms evaluated at \(H(\bar a)\). Their difference is
\(2\operatorname{Re}(\bar C^\dagger H(\bar a)\Delta C)\), which vanishes
because \(H(\bar a)S^{-1}H(\bar a)\) is Hermitian. The two
remaining endpoint terms give \(\sum_m\Delta a_m\bar f_m\), with
\(\bar f_m\) the endpoint average on the mode right-hand side. The field
energy difference is
\(\sum_m(\bar p_m\Delta p_m+\omega_m^2\bar a_m\Delta a_m)
=-\sum_m\Delta a_m\bar f_m\). The cancellation requires solving the
coupled step to its stated residual. Evaluating the quadratic source on
\(\bar C\) omits \(\Delta C^\dagger F_m\Delta C/4\) for each mode.

For a model with a symmetric quadratic scalar-density energy
\(\tfrac12 n^\mathsf T Vn\) and \(n_\alpha=C^\dagger N_\alpha C\), its
difference is \((V\bar n)^\mathsf T\Delta n\). Since
\(\Delta n_\alpha=2\operatorname{Re}(\bar C^\dagger N_\alpha\Delta C)\),
include \(\sum_\alpha(V\bar n)_\alpha N_\alpha\) in \(H(\bar a)\)
using the endpoint average of \(n\). The same cancellation follows.
The scalar energy used in a molecule still needs its physical pair
contraction or its correctly reduced one-body image term. This
discrete check establishes the whole-domain conservation identity.
The moving patch still needs its own cap, face, and off-shell source
evaluations.
[Exact complex coupled step and scalar-density companion](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/projected_electron_mode_discrete_energy_exact.json)

An isolated three-state clamped H₂⁺ calculation couples the matter
coefficients to the TE_O12 and TE_E11 oscillators through the same
projected action. The maximum whole-cavity energy excursion decreases
from \(2.69\times10^{-9}\) to \(8.42\times10^{-11}\) hartree when the RK4
step count doubles from 256 to 512. The action power identity agrees
to \(6.36\times10^{-16}\) hartree per atomic time. Reversing the
oscillator source gives an error of \(9.81\times10^{-4}\) hartree per
atomic time. The prescribed scalar response is omitted in this pilot.
[Reciprocal two-mode calculation](../rfwb-relaxed-coupled-rung/build/spacetime_basin_balance/relaxed_basis_coupled_action_two_mode_rk4.json)

For the archived grounded two-orbital and eight-mode H₂⁺ model, store each
matter amplitude as a pair of real numbers, collected into \(X=(r,s)\).
With real symmetric \(A(a)\) and real skew-symmetric \(B(a)\), set
\[
 K(a)=\begin{pmatrix}A&-B\\B&A\end{pmatrix},\qquad
 J=\begin{pmatrix}0&I\\-I&0\end{pmatrix}.
\]
The real matter Lagrangian is
\(-X^\mathsf{T}J\dot X-X^\mathsf{T}K(a)X\). In the variation of
\(-\int X^\mathsf{T}J\,\delta\dot X\,dt\), take
\(u=-X^\mathsf{T}J\), \(dv=\delta\dot X\,dt\), and use the fixed
endpoints to remove \([-X^\mathsf{T}J\delta X]\). The bulk term is
\(\dot X^\mathsf{T}J\delta X=-\delta X^\mathsf{T}J\dot X\), which
adds to the explicit \(-\delta X^\mathsf{T}J\dot X\). Together with the
energy variation \(-2\delta X^\mathsf{T}KX\), this gives
\(\dot X=JK(a)X\). The same quadratic form determines each mode source
\(X^\mathsf{T}(\partial K/\partial a_m)X\). Three TM modes have nonzero
skew blocks in the archived phase convention.

The real evolution reproduces the archived matter rates within
\(3.33\times10^{-16}\). Independent DOP853 propagation reproduces the
65 saved matter amplitudes within \(3.78\times10^{-15}\), the mode
coordinates within \(3.52\times10^{-15}\), and the mode velocities
within \(1.44\times10^{-13}\), in their archived units. The maximum
instantaneous power residual is \(1.66\times10^{-15}\) hartree per
atomic time. Reversing the field source changes it to
\(1.05\times10^{-3}\). The real discrete energy-preserving step shows
the expected second-order trajectory refinement. The model includes the
fixed projected grounded scalar contribution and prescribed nuclei.
[Real reciprocal power and trajectory verification](build/flagship-moving-atom/h2plus-common-action/real-action-eight-mode-check.json)

### Whole-cavity clamping support

The force on each prescribed finite-Gaussian nucleus includes the free
electron attraction, electron and nuclear harmonic reactions, direct
nuclear repulsion, and the retained transverse electric field. At the
first knot, a direct Duffy quadrature over the electron density yields
free-electron forces \(+0.14075614\) and \(-0.04137480\) hartree/bohr
on the left and right nuclei. The separate field-average route differs
by up to \(7.23\times10^{-6}\) hartree/bohr at longitudinal multipole
cutoff 96. At cutoff 256 this difference falls below
\(1.8\times10^{-6}\) hartree/bohr, with a larger difference at cutoff
384. The support impulse uses the stable direct density contraction.
On the 0.25 atomic-time interval,
the support impulses from the direct contraction and the other field
terms are \(+0.02851942\) and \(-0.05093389\) hartree atomic time per
bohr. The nuclei are fixed, so this support does zero work. These forces
apply to the whole cavity. Both nuclear centers lie outside the local
moving patch used above.
[Integrated clamping support and independent knot comparisons](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/nuclear_support_integrated.json)
· [Independent multipole force resolution check](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/nuclear_support_L384_GL768.json)

For the scalar action, integrate \(|\nabla\phi_D|^2\) by parts with
\(u=\phi_D\) and \(\mathbf v=\nabla\phi_D\). Their boundary product
\(\phi_D\,\partial_n\phi_D\) vanishes, and the remaining integral
is \(-\int\phi_D\nabla^2\phi_D=4\pi\int\rho\phi_D\). The on-shell
scalar action is therefore \(-\tfrac12\int\rho\phi_D\). For a
variation \(\delta\rho\), the corresponding \(\delta\phi_D\) also
has zero boundary trace. Applying the same integration by parts in
both orders shows \(\int\rho\,\delta\phi_D=\int\delta\rho\,\phi_D\).
Both terms in the variation contribute, so the equation of motion
receives the full potential \(\phi_D\). The exact image-force control
keeps the finite boundary reaction term after the free point self
energy is separated. For a grounded plane and charge \(q\) at height
\(a\), \(q\phi_{\rm image}/2=-q^2/(4a)\) differentiates to the direct
image force \(-q^2/(4a^2)\). A distinct-particle reaction term enters
once per pair after the two ordered entries in the quadratic form
are combined.
[Exact grounded scalar action and image-force checks](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/grounded_coulomb_action_exact.json)

### Axial work of the grounded conductor

Keep the charge configuration fixed and translate the grounded cylinder
by \(\varepsilon\) in the positive axial direction. Write \(v_n=\hat z\cdot n\)
for the normal boundary displacement per unit \(\varepsilon\).
Differentiating the Dirichlet condition at the displaced boundary gives
\(\dot\phi=-v_n\partial_n\phi\) there. Since the charge is held fixed,
\(\nabla^2\dot\phi=0\) in the interior, where the dot denotes this shape
derivative. Integrate by parts with \(u=\dot\phi\),
\(\mathbf v=\nabla\phi\), and then with \(u=\phi\),
\(\mathbf v=\nabla\dot\phi\). Subtract the two identities to eliminate
the common interior term \(\int\nabla\phi\cdot\nabla\dot\phi\). With
\(\nabla^2\phi=-4\pi\rho\) and \(\phi=0\) on the wall, the result is
\[
-4\pi\int_D\rho\dot\phi\,dV
  =\int_{\partial D}
     (\dot\phi\,\partial_n\phi-\phi\,\partial_n\dot\phi)\,dS
  =-\int_{\partial D} v_n(\partial_n\phi)^2\,dS .
\]
Consequently the derivative of \(U_D=\tfrac12\int_D\rho\phi\,dV\)
is \(+\tfrac1{8\pi}\int_{\partial D}v_nE_n^2\,dS\). The axial
matter-to-conductor force from the scalar Maxwell stress has the opposite
sign. The side wall has \(v_n=0\) in this variation. For a conditional point
electron, subtract its free self energy before taking the derivative.
The subtracted energy is independent of wall position. Then average the
resulting traction over the electronic position distribution.

For each disk eigenmode \(\psi_\nu\) with eigenvalue \(k_\nu^2\), the
upper cap's outward electric coefficient from a charge \(q\) at \(Q\) is
\(4\pi q\,\overline{\psi_\nu(Q_\perp)}
 \sinh[k_\nu(H+z_Q)]/\sinh(2k_\nu H)\).
The lower cap uses \(H-z_Q\), where \(H\) is the cylinder half-length.
Disk orthonormality reduces the surface integral to a sum of squared
coefficients. The two fixed nuclear fields enter once. The
electron–nuclear cross term uses the average electron field, and the
electron self term uses the average of the squared conditional field.
Reflection of the hydrogen pair and a point electron at
\((r,z)=(0.63,-0.4)\) bohr reverses the signed work derivative. For the
two reflected configurations, a finite difference of the independently
constructed boundary harmonic lift agrees with cap pressure within
\(8.9\times10^{-13}\) hartree/bohr.
[Disk pressure and harmonic-lift comparison](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/grounded-cavity-wall-support-q0.json)

On the fixed conductor, the axial Maxwell impulse on the relaxed
65-knot trajectory is \(+1.7340803\times10^{-5}\) in atomic momentum
units. The scalar electron–nuclear and conditional electron self terms
give \(+3.4583476\times10^{-5}\) and \(-1.7709548\times10^{-5}\),
respectively. Reflection cancels the pure nuclear axial impulse. The
eight transverse modes add \(+4.0199338\times10^{-7}\) and the mixed term
adds \(+6.4881815\times10^{-8}\). At the conducting faces the normal
traction is \((|B_t|^2-|E_n|^2)/(8\pi)\), and the mixed part is
\(-E_{{\rm scalar},n}E_{{\rm transverse},n}/(4\pi)\). The force holding
the conductor fixed opposes the Maxwell force and does zero work.
Joint refinement of the electronic source rule and the scalar disk
modes changes the total impulse by \(4.32\times10^{-12}\).
[Grounded-conductor impulse and refinement](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/grounded-cavity-maxwell-support-summary.json)

### Axial momentum on the same relaxed trajectory

Independent integration of the relaxed electron density around each
finite Gaussian nucleus gives a total nuclear clamp impulse of
\(-0.02241427734\) in atomic momentum units. The axial impulse on the
conductor has the opposite sign from the force holding it fixed, giving
a combined external support impulse of \(-0.02243161814\).
[Matched nuclear and conductor supports](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/relaxed-cavity-combined-support.json)

For the longitudinal–transverse field cap, write the axial integrand as
\(-rB_\phi\,\partial_r\phi_D/2\) after azimuthal integration. Integrate
by parts with \(u=rB_\phi\) and \(dv=\partial_r\phi_D\,dr\).
The boundary product vanishes at the grounded side and the axis.
The remaining term is \(\phi_D\,\partial_r(rB_\phi)/2\).
For a TM mode with axial profile \(Z\), this derivative is proportional
to \(rJ_0(k_r r)Z(z)\). In the disk eigenbasis the scalar cap integral
therefore needs the solution \(W\) of
\[
(-\partial_z^2+k_r^2)W=Z,\qquad W(-H)=W(H)=0.
\]
Since \(Z''=-k_z^2Z\), subtract the two homogeneous endcap lifts from
\(Z\) and divide by \(k_r^2+k_z^2\). Direct quadrature of the split
one-dimensional Green integral verifies this expression. The changes
of the transverse and mixed cap momenta in \(cP_z\) units are
\(-8.40125\times10^{-5}\) and \(+2.75193\times10^{-4}\) hartree.

The Dirac cap uses the same four-component state and time derivatives.
It integrates the symmetric tensor on nested cylinders out to
12 bohr, where the stored orbital norm is 0.999999998. The symmetric
matter change is \(-3.07514533\) hartree in \(cP_z\) units. Adding the
field-cap changes and subtracting the measured external impulse leaves
\(-1.01495\times10^{-3}\) hartree. Using the kinetic momentum operator
gives a raw remainder of \(-8.78403\times10^{-4}\) hartree. These
residuals measure the discrepancy to be explained by the projected
model and its field equations.
[Whole-cavity axial momentum diagnostic](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/relaxed-cavity-axial-momentum.json)

To evaluate the Dirac part of that discrepancy directly, let
\(K_z=-i\partial_z+A_z\) and
\(\delta=i\partial_t\widetilde\psi-(H-c^2)\widetilde\psi\),
where \(\widetilde\psi\) omits the rest-energy phase. In
\(d\langle K_z\rangle/dt\), differentiating the ket adds
\(-i\langle K_z\widetilde\psi,\delta\rangle\). Differentiating
the bra adds its conjugate, giving the source
\(2\operatorname{Im}\langle K_z\widetilde\psi,\delta\rangle\).
The cap calculation integrates this source in the same cylinder.
A free plane spinor gives zero, and a known real amplitude rate
gives the predicted signed momentum source. On the molecular trajectory
the direct source impulse in \(cP_z\) units is
\(-9.15654\times10^{-4}\) hartree. Inserting it in the kinetic ledger
leaves \(+3.72504\times10^{-5}\) hartree. The remaining terms include
the coupling to the projected Maxwell current and the outer-cutoff
and scalar-field approximations.
[Direct momentum source and nested integration checks](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/relaxed-cavity-axial-momentum-projection.json)

In Gaussian units the fields retained by the evolution satisfy
\(c\nabla\times B-\partial_t E=4\pi J_{\rm eff}\).
Use \(E=E_L+E_T\) and the evolved oscillator equations to obtain
\(J_{\rm eff}=J_{\rm retained}-\partial_t E_L/(4\pi)\).
The modal current enters the magnetic impulse as a direct mode
overlap. The longitudinal time-current impulse follows from the same
split Green integral as the mixed cap, with the signed charge rate
in place of the charge. This calculation gives
\(+3.72516\times10^{-5}\) hartree for the integrated difference of
the transverse Lorentz forces from the physical electron current and
the effective field current. With both projection terms included at
order 24 on the 12-bohr cylinder, the kinetic \(cP_z\) balance leaves
\(-1.25\times10^{-9}\) hartree. The separate Dirac force, electrostatic
force and effective-current Maxwell balances give remainders of
\(-9.43\times10^{-10}\), \(-1.88\times10^{-10}\) and
\(-1.22\times10^{-10}\) hartree, respectively. These calculations
use independently evaluated sources and forces. Refinement of the
retained orbital and field spaces is required for a continuum claim.
[Momentum with independent Dirac and Maxwell projection terms](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/relaxed-cavity-axial-momentum-force.json)

The symmetric matter tensor has a separate endpoint correction.
Substitute \(i\partial_t\widetilde\psi=(H-c^2)\widetilde\psi+\delta\)
in \(T^{0z}\). The parallel Clifford product gives the kinetic term.
For \(j\ne z\), put \(A=-i\alpha_z\alpha_j\). Since \(A\) is Hermitian,
add the conjugate of \(\widetilde\psi^\dagger A\partial_j\widetilde\psi\)
to obtain \(\partial_j(\widetilde\psi^\dagger A\widetilde\psi)\).
Integrating the divergence gives the side contribution
\(\tfrac c4\int_{\partial D}\widetilde\psi^\dagger A\widetilde\psi\,n_j\,dS\).
The volume contribution is
\(\tfrac12\operatorname{Re}\int_D\widetilde\psi^\dagger\alpha_z\delta\,dV\).
Their measured cap changes at 12 bohr are \(-1.36543\times10^{-4}\)
and \(-1.16\times10^{-15}\) hartree, respectively. They reproduce the
measured symmetric-minus-kinetic change within \(1.12\times10^{-14}\)
hartree. The symmetric-tensor momentum balance with the independently
integrated terms also leaves \(-1.25\times10^{-9}\) hartree on this rule.
[Symmetric matter tensor and side integrals](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/relaxed-cavity-axial-momentum-tensor.json)

### Orbital and transverse-mode refinement

The same dressed pair and seed were replayed with the first sixteen
transverse modes in the nested cavity basis. The maximum sampled
surface displacement relative to eight modes was
\(1.05\times10^{-8}\) bohr. The sixteen-mode regional charge remainder
after the directly integrated continuity source was
\(-2.82\times10^{-12}\) electrons. The raw whole-cavity kinetic
\(cP_z\) remainder was \(-9.26\times10^{-4}\) hartree. The separately
integrated Dirac projection impulse was \(-9.16\times10^{-4}\) hartree
and the Maxwell current-projection contribution was
\(-1.07\times10^{-5}\) hartree. Including both terms gives a kinetic
remainder of \(-2.12\times10^{-9}\) hartree on the finest evaluated
rule. The independently integrated symmetric-tensor cap and side
terms reproduce its difference from the kinetic cap within
\(1.40\times10^{-14}\) hartree. The symmetric \(cP_z\) remainder on
that rule is also \(-2.12\times10^{-9}\) hartree.
[Matched charge comparison](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/mode16/charge-comparison.json)
· [Sixteen-mode axial momentum](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/mode16/axial-momentum.json)

At eight modes, deriving the dressed pair from ten bare orbitals
instead of six changed the magnitude of the Dirac projection impulse
from \(9.16\times10^{-4}\) to \(8.25\times10^{-4}\) hartree. The
kinetic \(cP_z\) remainder with both projection terms was
\(-2.03\times10^{-9}\) hartree for the expanded dressing. Both
propagations retain just the dressed pair as active orbitals.
[Ten-orbital dressing and matched momentum](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k9/axial-momentum.json)

A second calculation retained two, four, six, or ten active orbitals
with the same initial dressed pair. With sixteen modes and the scalar
potential integrated to 12 bohr, six to ten active orbitals changed the
phase-aligned trajectory by up to \(1.91\times10^{-7}\) in state norm.
At ten orbitals, eight to sixteen modes changed it by up to
\(7.28\times10^{-8}\). Extending the scalar integration cutoff from
10 to 12 bohr changed it by up to \(2.62\times10^{-7}\). For this
seed, the scalar cutoff therefore warrants further refinement. The
finite cutoff limits the scope of this comparison to the centered
cavity model.
[Expanded trajectory and numerical checks](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/active-orbital-ladder/evolution.json)
· [Convergence figure](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/active-orbital-ladder/active-cavity-convergence.pdf)

At fixed sixteen modes, the two- and ten-active-orbital trajectories
support a regular moving graph at all 65 saved times. At four matched
radii the largest height change is \(2.80\times10^{-7}\) bohr and the
largest axial speed change is \(1.54\times10^{-6}\) bohr per atomic
time. An integrated number comparison on these trajectories is separate
from the sampled graph check.
[Matched orbital surface comparison](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/active-orbital-ladder/wall-orbital-comparison.json)

### Longitudinal field stress with quantum nuclei

With quantum nuclei, the distinct-particle longitudinal stress products
require the pair density. For two labeled particles \(a,b\), condition
the instantaneous electric fields on their coordinates \(Q_a,Q_b\).
Averaging the classical cross tensor over the diagonal pair density
gives \(\langle E_a^i E_b^j\rangle\). Its divergence is the negative
pair-force density \(-\langle\rho_a E_b^j+\rho_b E_a^j\rangle\).
The product of mean fields supplies only the product-of-marginals term.
An exact two-position control holds both one-body marginals fixed.
For charges of opposite sign at signed distances 1/2 and 3/2 bohr
from the plane, the correlated same-side mixture has zero outward axial
traction and the correlated opposite-side mixture has 1/4 hartree/bohr.
The product of marginal distributions gives 1/8 hartree/bohr for both.
Direct plane integration and the independent force on charges inside the
half-space give opposite values in each case. The fixture fixes the pair
contraction and sign for the finite-mass molecular calculation.
[Exact correlated Coulomb plane traction](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/correlated_coulomb_pair_traction_exact.json)

The saved finite-mass HD⁺ perimetric states now quantify the size of
this distinction for the Coulomb energy. In the common internal COM
frame, integrate \(1/r_{eH}\), \(1/r_{eD}\), and \(1/R_{HD}\) directly
from the pair-coordinate distribution. For \(J=0\), the two attractive
electron–nuclear matrix elements have magnitudes 0.843714 and
0.844139 hartree. Integrating the products of the independently evaluated
one-body marginals gives 0.633289 and 0.819109 hartree. The resulting
pair corrections to the signed energies are \(-0.210425\) and
\(-0.025030\) hartree. The same test for \(J=1,M=0\) retains the
marginal quadrupoles. Their contributions to the product integrals
are 0.011625 and 0.007956 hartree in magnitude. The final perimetric
order change in the direct Coulomb integrals is below
\(5\times10^{-15}\) hartree within these archived wavefunctions.
The last marginal-product refinement changes results by up to
\(1.30\times10^{-4}\) hartree and the raw marginal norm errors stay at
or below \(2.03\times10^{-6}\). An independent Coulomb virial check
gives \(V-2E=+8.23\times10^{-11}\) hartree for \(J=0\) and
\(+2.52\times10^{-10}\) hartree for \(J=1\). These are scalar pair contractions.
The corresponding local field product and stress are the next
contractions of the finite-mass pair data.
[Finite-mass HD⁺ pair Coulomb energies and COM marginal controls](../rfwb-hdp-pair-check/build/spacetime_basin_balance/hdp-electrostatic-pairs.json)

### Quantum-nuclear H₂⁺ ground-state anchor

Matched-mass perimetric calculations with an even proton-exchange basis
recover the nonrelativistic \(J=0,v=0\) energy within
\(+2.61\times10^{-13}\) hartree of Karr and Hilico and
\(+2.63\times10^{-13}\) hartree of Frolov's independent exponential basis.
The CODATA 2018 rerun gives \(-0.5971390630804011\) hartree and reproduces
the archived value within \(3.33\times10^{-16}\) hartree. Its coefficient
vector has unit overlap norm and zero measured odd exchange component.
For para-H₂⁺ the even spatial wavefunction is paired with the proton spin
singlet. The archive includes the three mass conventions and the matching
reference for each comparison.
[Archived states and energy comparison](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/nonbo-vectors-h2p-anchor/report.json)
· [Karr and Hilico](https://doi.org/10.1088/0953-4075/39/8/024)
· [Frolov](https://doi.org/10.1140/epjd/e2018-80470-y)

In the directed molecular frame, combine reflection in the midpoint plane
with proton exchange to restore the directed bond. For a coherent pair of
exchange-even, \(J=0\) vibration states, the electron density and the sum
of the proton densities are even in the axial coordinate. Where their
derivatives exist, the midpoint plane has zero normal density gradient.
The corresponding axial number current is odd and vanishes on the plane.
The axial momentum flux through the plane is a different observable.
Its normal-normal stress is even and can be nonzero. A half-space
momentum benchmark can therefore compare an independently differentiated
cap with the outward stress through the symmetry plane and the force
integrated over the half-space.

For the separate fixed laboratory plane in internal COM coordinates,
an isotropic \(J=0\) state permits an exact orientation reduction of
the force quadrature. At a fixed internal configuration take the
proton's position \(\mathbf q\) as the polar axis. The azimuthal
components of its force average to zero over a circle, and integrating
\(\cos\theta\sin\theta\) from 0 to \(\pi/2\), with solid-angle
normalization \(1/(4\pi)\), gives
\(\langle 1_{(O\mathbf q)_z>0}(O\mathbf F)_z\rangle
=\mathbf q\cdot\mathbf F/(4|\mathbf q|)\). The Coulomb terms still
require resolving their coalescences. Isotropy also holds for a
scalar \(J=0\) state of HD⁺, so this fixed-plane control cannot
determine the body-conditioned isotope shift of the interatomic surface.

The stationary \(v=0\) H₂⁺ fixed-plane calculation gives a one-proton
normal stress of \(+4.0356653\times10^{-5}\) and an independently
integrated regional Coulomb force of \(-4.0356934\times10^{-5}\) in
atomic units. The positive half-space has an outward normal directed
toward negative \(z\), so its outward traction is the negative of
the quoted stress. The real, stationary wavefunction has zero normal
number flux and zero momentum cap rate. The signed momentum remainder
at order 192 is \(+2.82\times10^{-10}\). The order-160 remainder is
\(+3.39\times10^{-10}\), and the integrated order-192 norm differs
from one by \(1.01\times10^{-10}\). This control uses a fixed
internal-COM lab plane.
[H₂⁺ fixed-plane traction and independently integrated Coulomb force](../rfwb-nuclear-stress/build/research/nuclear-stress/h2p-v0-stationary-convergence.json)

In a coherent \(v=0/v=1\) pair, the same fixed-plane control compares
a nonzero momentum cap rate, normal traction, and independently integrated
electron–proton and proton–proton forces. At phase zero their signed
remainder is \(+2.21\times10^{-10}\) atomic units. At phase \(\pi/2\)
it is \(+1.70\times10^{-10}\). Both phases give a half-space population
of \(0.500000000000006\) per proton and vanishing normal number flux to
the reported precision.
[Coherent quantum-proton fixed-plane control](../rfwb-nuclear-stress/build/research/nuclear-stress/h2p-v0v1-rotred-64-192.json)

For the body-conditioned comparison, write the lab-frame vector
momentum balance in internal coordinates \(X^A\) as
\(\partial_t p_i+\partial_A\Pi_i{}^A=f_i\), with the coordinate
volume factor included in \(p_i,\Pi_i{}^A,f_i\). For the unit bond
axis \(e_i(X,t)\), the two product rules give
\[
\begin{aligned}
 \partial_t(e_i p_i)&=e_i\partial_t p_i+p_i\partial_t e_i,\\
 \partial_A(e_i\Pi_i{}^A)&=e_i\partial_A\Pi_i{}^A+
                              \Pi_i{}^A\partial_A e_i.
\end{aligned}
\]
The axial source therefore includes both \(p_i\partial_t e_i\) and
\(\Pi_i{}^A\partial_A e_i\), in addition to \(e_i f_i\).
For the COM selector \(\xi=\mathbf q\cdot\mathbf e>0\),
the conormal also contains
\(\partial_A\xi=\mathbf e\cdot\partial_A\mathbf q+
                    \mathbf q\cdot\partial_A\mathbf e\).
An exact sphere test uses orientation flux \(K_i=\nabla_{S^2}e_i\).
Its projected flux \(\sum_i e_iK_i\) vanishes, while
\(\sum_i e_i\,\mathrm{div}_{S^2}K_i=-2\) and
\(\sum_i(\nabla_{S^2}e_i)\cdot K_i=2\).
The cancellation is lost if the orientation derivative is dropped.
[Exact bond-axis projection check](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/conditioned_momentum_orientation_exact.json)

A stationary two-vector Gaussian control checks the signed numerical
rotating-plane ledger with a positive kinetic matrix and unequal
masses. The independent force and orientation terms for the second
species are \(-0.29048262\) and \(+0.28472499\) in atomic units. The
outward conormal traction is \(-0.00575763\), with a raw difference
of \(-6.51\times10^{-17}\) at the refined quadrature. The molecular
calculation replaces the Gaussian with the archived scalar wavefunction.
[Rotating-plane control](build/flagship-moving-atom/directed-plane/manufactured.json)

For the archived exchange-even \(v=0\) basis with \(N=36\), the
directed internal-COM symmetry plane has a one-proton outward traction of
\(-1.08941761\times10^{-15}\) in atomic units. Direct cylindrical
integration eliminates the spectator axial coordinate. A second
integration uses the two electron–proton distances and eliminates their
normalized difference. The two chart integrals differ by less than
\(8\times10^{-26}\) in the reported refinements. Both evaluate the same
archived scalar wavefunction and include axis derivatives of the selector.

The small traction has a geometric explanation. Let \(\mathbf x\) be
the electron displacement from the nuclear midpoint and orient the
internuclear vector from proton 1 to proton 2. At the directed COM
plane a proton must satisfy \(\pm R/2-(m_e/M_T)x_z=0\). At ordinary
electronic distances this selects near-coalescent nuclear configurations.
The fixed-plane control averages a different set of nuclear
configurations. At the same masses, the tractions for \(N=42,48,54,60\)
are \(-2.06\times10^{-17}\), \(-5.51\times10^{-19}\),
\(-7.82\times10^{-22}\), and \(-3.18\times10^{-23}\) atomic units. The
Ritz energy changes by about \(2.63\times10^{-13}\) hartree across
\(N=36\) to \(N=60\). This continued traction variation reflects
the unresolved coalescence tail.
[Two direct coarea calculations of the molecular traction](build/flagship-moving-atom/directed-plane/h2-directed-traction-crosscheck.json)
· [Basis refinement at matched masses](build/flagship-moving-atom/directed-plane/h2-directed-basis-convergence.json)
· [Higher-order basis sequence](build/flagship-moving-atom/directed-plane/h2-directed-higher-basis.json)

The rare-side cap makes the local eigenfunction error measurable.
For \(W=(H-E)\Psi\) and real stationary \(\Psi\), the local
momentum equation contains \(\Psi D_iW-WD_i\Psi\), where \(D_i\)
is the constant-coefficient spatial derivative for the proton
momentum component. To integrate the axial projection, apply
integration by parts with \(u=e_i\Psi\) and \(dv=D_iW\,dX\).
The boundary contribution is the outward flux of \(e_i\Psi W D_i\).
Differentiating \(u\) gives \((D_i e_i)\Psi+e_iD_i\Psi\). The
remaining volume term, including the second part of the local source,
is \(-\int W[(D_i e_i)\Psi+2e_iD_i\Psi]\,dX\).
Evaluating these expressions from the archived wavefunction changes
the order-14 momentum remainder for the rare cap from
\(+1.13\times10^{-13}\) to \(+4.13\times10^{-19}\) atomic units.
The Coulomb force, traction, and basis-defect terms are all computed
directly. The basis defect accounts for the observed force discrepancy
in this cap. Basis convergence requires direct resolution of the
coalescence region.
[Rare-cap force and local eigenfunction defect](build/flagship-moving-atom/directed-plane/h2-v0-rare-cap-basis-defect.json)

For the predominantly occupied cap of the same archived state, the
order-14 prolate calculation gives an axis-orientation source of
\(+3.86233913\times10^{-5}\) atomic units. Integrating the electron–proton
and proton–proton forces in pair-aligned coordinates gives a net force
of \(-3.86234489\times10^{-5}\). In those coordinates the inverse-square
poles cancel against radial Jacobians. With the direct traction the raw
stationary residual is \(+5.75\times10^{-11}\). The same prolate
quadrature used for orientation gives a poorly resolved direct force,
which remains in the raw record.
[Direct H₂⁺ orientation and traction](build/flagship-moving-atom/directed-plane/h2-v0.json)
· [Independent pair-aligned H₂⁺ force](build/flagship-moving-atom/directed-plane/h2-v0-pair-aligned-force.json)

For the repulsive proton pair, the scalar radial singular terms are
\(-f'(0)/(\mu_{pp}R)+f(0)/R\). Canceling their coefficient gives
\(f'(0)=\mu_{pp}f(0)\), with \(\mu_{pp}=m_p/2=918.0763\) in
electron mass units. At four spectator points the \(N=60\)
wavefunction gives signed logarithmic slopes between \(-524\)
and \(-515\) per bohr. The same four amplitude probes agree within
\(6.58\times10^{-5}\) relatively between \(N=54\) and \(N=60\) at
\(R=0.7\) bohr. These samples motivate an inner solve matched to the
archived outer state at that separation.
[Direct cusp and matching traces](build/flagship-moving-atom/directed-plane/h2-tail-matching.json)

In an inner radial control write \(f=g\,w\), with
\(g={}_0F_1(2,2\mu_{pp}R)\) normalized at the outer endpoint.
This factor solves the pure repulsive equation and gives the exact
contact slope when \(w'(0)=0\). The localized functions for \(w\)
take the form
\((1-(R/b)^2)(1+\lambda R)e^{-\lambda R}\).
The endpoint window and the last two factors have zero first
derivative at contact. The \(1+\lambda R\) derivative at zero
is \(\lambda\), and the exponential derivative is \(-\lambda\),
so they cancel explicitly. With a manufactured regular potential
and an independent analytic reference, eight broad polynomials
in \(w\) give a 20.0% maximum relative amplitude error below
0.01 bohr. Adding six localized functions cuts the error to
0.664%. Fourteen broad polynomials give 19.7%. This is the
short-range flexibility principle behind EPR-II, applied here
to the quantum proton pair coordinate.
[Numerical cusp enrichment control](build/flagship-moving-atom/directed-plane/cusp-enrichment-control.json)
· [EPR-II core flexibility in the ORCA manual](https://orca-manual.mpi-muelheim.mpg.de/contents/spectroscopyproperties/epr.html)

On the same radial control, a geometric sequence over
\(8\) to \(1000\,\mathrm{bohr}^{-1}\) reduces the maximum contact-band
amplitude error to \(6.08\times10^{-5}\) with 12 local functions
and \(2.91\times10^{-8}\) with 18. The 24-function case reaches
\(1.25\times10^{-11}\) after the singular-value calculation discards
one dependent direction in the combined polynomial and local basis.
[Refined local exponent sequence](build/flagship-moving-atom/directed-plane/cusp-enrichment-tight-sequence.json)

The molecular inner solve keeps the same repulsive factor and resolves
the remaining \(R\) dependence with local polynomial elements. The
electron–proton Coulomb potential still acts in both electron radial
and angular coordinates. The solve is matched in value to the
archived \(N=60\) state at \(R=0.7\) bohr. The relative mismatch in
the independently evaluated outer radial derivative falls from
\(3.21\%\) to \(1.82\%\) in the first two grids. The molecular
contact amplitude and the directed-plane traction require further grid
and matching checks.
[Molecular inner solve with local radial elements](build/flagship-moving-atom/directed-plane/h2-inner-local-elements.json)

The two matching tests keep the same local radial and electron orders
through \(R=0.7\) bohr and extend one solve to a boundary at
\(R=1.0\) bohr. Both use analytic spectral differentiation at the
same surface quadrature nodes. The signed one-proton traction is
\(-4.06888\times10^{-64}\) or \(-4.20067\times10^{-64}\) atomic
units at the two matching radii, a 3.24% spread relative to the
first result. At the held-out \(R=0.7\) shell the outer-state
amplitude and radial derivative differ from the extended inner
solution by 2.19% and 2.19% over the sampled spectator points.
The derivative mismatch at the \(R=1.0\) boundary and the
remaining grid sensitivity preclude a final physical value.
[Signed traction at common nodes](build/flagship-moving-atom/directed-plane/h2-inner-traction-radius-check.json)
· [Held-out shell checks](build/flagship-moving-atom/directed-plane/h2-inner-match-shells.json)

On each saved inner state the cylindrical and prolate coarea
quadratures can be restricted to exactly the same spectator
sphere. At radius 9.5 bohr and order 13 the signed traction
agrees to approximately \(4\times10^{-13}\) relatively between
the charts. The 3.24% spread between matching radii instead
measures the current sensitivity to the wavefunction.
[Two charts on the same cusp-resolved patches](build/flagship-moving-atom/directed-plane/h2-inner-traction-independent-charts.json)

Adding the \(0.85\)-bohr matching radius broadens the spread. On
the same order-16 prolate nodes the three tractions for radii
\(0.70,\ 0.85,\ 1.00\) bohr are
\((-4.069,-5.018,-4.201)\times10^{-64}\) atomic units. The largest
magnitude exceeds the smallest by \(23.3\%\). The \(0.85\)-bohr
solution has a \(2.34\%\) outer radial derivative mismatch. Thus
the earlier two-radius spread understates the observed dependence
on matching, and the physical traction is still provisional.
[Three matching radii at common nodes](build/flagship-moving-atom/directed-plane/h2-inner-traction-three-radii.json)

An independent variational discretization uses \(u=rR\Psi=h v\),
where \(h=R\,{}_0F_1(2;2\mu_{pp} R)\) and any constant
normalization of \(h\) gives the same weak equation. For another
radial factor \(w\), expand \((hv)'(hw)'\) into
\(h^2 v'w'+hh'(vw)'+h'^2vw\). Integrating the middle term by
parts with \(U=hh'\), \(dV=(vw)'dR\) gives
\([hh'vw]_0^b-\int[(h')^2+hh'']vw\,dR\).
The terms in \((h')^2\) cancel, and \(h''=2\mu_{pp}h/R\)
cancels the repulsive Coulomb potential in the weak volume term.
The boundary term vanishes for the zero trace of the test at
the matching radius \(b\) and the regular solution at \(R=0\).
The remaining \(R\) stiffness uses \(h^2\) as its quadrature
weight. Even angular channels follow from proton exchange.

At the refined variational order the signed common-node
tractions are \((-4.222,-4.553,-4.136)\times10^{-64}\) atomic
units for the same three radii. Their magnitudes span \(10.1\%\)
relative to the smallest. At fixed radius \(0.85\) bohr the two
weak grids differ by \(1.25\%\) in traction. The three refined
patches have scaled linear residuals of order \(10^{-15}\) and
contact slope defects at most \(1.68\times10^{-9}\) relative
to the Kato coefficient. The outer derivative mismatches range
from \(1.47\%\) to \(3.35\%\). Further radial, angular and
matching checks remain necessary for a physical value.
[Weak solve and archive writer](build/flagship-moving-atom/directed-plane/h2_inner_weak_patch.py)
· [Comparison across the refined weak patches](build/flagship-moving-atom/directed-plane/h2-weak-traction-refined-radii.json)

At fixed matching radius \(0.85\) bohr, raising the electron
radial degree from 42 to 58 shifts the signed traction by
\(3.68\%\). Raising the angular channel count from 7 to 11
changes it by \(0.19\%\). Increasing the nuclear element degree
and count changes it by \(0.042\%\). A larger electron box with
its degree adjusted changes the result by \(0.78\%\).
The held-out strong residual is typically far higher than the
linear residual away from the proton–proton cusp: for the
42-degree \(0.85\)-bohr patch its ratio to the norm of the
differential terms is \(0.175\) at \(R=0.314\) bohr.
At the same \(0.85\)-bohr matching radius, resolving the
electron radial direction with local elements and splitting
the Coulomb integral at the focus reduces the matching
derivative mismatch to \(0.0560\%\). The weighted first
derivative jumps at the electron element joins reach \(0.55\%\)
in that pilot. Check the signed traction and refine the
local elements before assigning uncertainty to the resulting
boundary observable.
[One-variable traction changes](build/flagship-moving-atom/directed-plane/h2-weak-traction-variable-audit.json)
· [Held-out equation residuals](build/flagship-moving-atom/directed-plane/h2-weak-heldout-variable-audit.json)
· [Local electron elements](build/flagship-moving-atom/directed-plane/h2-weak-match085-electron-elements.json)

Using the same split electron-element basis at all three matching
radii gives signed tractions
\((-4.34249,-4.33884,-4.33230)\times10^{-64}\) atomic units at
\(R=0.70,0.85,1.00\) bohr. Their magnitude spread is \(0.235\%\).
The independent integration uses spectator polar coordinates
\((r,\eta)\), with \(R=r\eta/d\),
\(d=m_p/m_e+1/2\), and face measure
\(4r^2R^2\,dr\,d\eta/(|a|d)\).
Split the quadrature at electron and nuclear element joins.
The weak-Hessian interface contributions follow from the
one-sided derivative jumps of the continuous trial state.
The sum of electron-join terms is at most
\(1.86\times10^{-11}\) of the regular traction, and the nuclear
terms at most \(1.85\times10^{-7}\), across these three states.
These checks isolate the former matching-radius spread to
the approximation used for the electronic radial coordinate.
Further refinement of the local electronic basis and the
outer data is still required before quoting a final uncertainty.
[Polar quadrature with interface terms](build/flagship-moving-atom/directed-plane/h2-electron-elements-polar-traction.json)

Increasing the local electronic polynomial degree from 6 to 8
at fixed (R_{
m match}=0.85) bohr shifts the traction by
(0.000629%) on the same 9.5-bohr spectator sphere. The stable
local radial discretization leaves outer-state and matching-radius
sensitivity as distinct tests.
[Degree-8 H₂⁺ traction](build/flagship-moving-atom/directed-plane/h2-electron-elements-p8-polar-traction.json)

An exact even-state oscillator fixture checks the signs before that
molecular contraction. Superpose the ground and second excited states
with equal amplitudes and relative phase \(e^{-2it}\). In units
\(m=\hbar=\omega=1\), the half-space \(z>0\) contains population \(1/2\)
and momentum \(-\sin(2t)/\sqrt{2\pi}\). With the outward normal pointing
toward negative \(z\), the normal flux is \(-\Pi(0,t)\), where
\(\Pi=|\partial_z\psi|^2-\partial_z^2 n/4\). The independently integrated
force is \(-\int_0^\infty z n\,dz\). The exact calculations check that
the cap rate plus outward flux equals this force, with the number flux
zero throughout.
[Exact reflection-even half-space momentum control](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/reflect_even_halfspace_ward_exact.json)

The first two \(J=0\) exchange-even molecular vibrations are now archived
in the same perimetric basis. At the production masses their gap is
\(0.0099833839971\) hartree, for a beat period of \(629.3643\) atomic time
units. The equal-amplitude superposition has
\(\langle R(t)\rangle=(R_{00}+R_{11})/2+R_{01}\cos[(E_1-E_0)t]\)
with \(R_{01}=0.2292363\) bohr in the saved phase convention. Its mean
separation ranges from \(1.9022832\) to \(2.3607558\) bohr. At the mass
used in the independent free-complement calculation, the \(v=1\) energy
differs by \(+1.63\times10^{-11}\) hartree. The finite-time scalar
observable now has matched state inputs for the regional momentum test.
[Paired coefficient archives and coherent control](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/nonbo-vectors-h2p-anchor/h2p_vibronic_coherent_control.json)
· [Hijikata, Nakashima, and Nakatsuji, Table III](https://www.qcri.or.jp/lab/wp-content/uploads/2011/07/p360.pdf#page=6)

The direct internuclear momentum follows from differentiating at fixed
electronic Jacobi vector \(\mathbf x\). Write
\(\mathbf u=\mathbf x+\mathbf R/2\), \(\mathbf v=\mathbf x-\mathbf R/2\),
and \(r_1=|\mathbf u|\), \(r_2=|\mathbf v|\). Then
\[
 \partial_R\big|_{\mathbf x}=\partial_R\big|_{r_1,r_2}
 +\tfrac12(\hat{\mathbf R}\cdot\hat{\mathbf u})\partial_{r_1}
 -\tfrac12(\hat{\mathbf R}\cdot\hat{\mathbf v})\partial_{r_2}.
\]
Using the law of cosines and multiplying by \(r_1r_2R\) cancels the
directional-cosine denominators before quadrature. In radial integration
by parts, \(u=\psi_0\psi_1\) and the weight is \(v=R^2\).
The boundary term is \([R^2\psi_0\psi_1]_0^\infty=0\). Since \(v'=2R\),
the symmetrized first derivative gives
\(p_{R,01}=-i\langle0|(\partial_R|_{\mathbf x}+1/R)|1\rangle\).
Direct contraction gives \(p_{R,01}=-2.10106750745\,i\) in atomic units.
The symmetrized derivative and the divergence form differ by
\(4.45\times10^{-15}\) at the finest quadrature. The rate
\(p_{R,01}/\mu_R\), with \(\mu_R=M_p/2\), agrees with
\(-i(E_1-E_0)R_{01}\) within \(4.74\times10^{-12}\) bohr per atomic time.
This checks the whole internal radial current before using the states
in a regional momentum ledger.
[Direct H₂⁺ vibrational radial current](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/nonbo-vectors-h2p-anchor/h2p_vibrational_radial_current.json)

The first electronic relativistic correction on these finite-mass states
uses the electron momentum in the internal COM frame. At fixed
\(\mathbf R\) the electron Laplacian of a scalar \(J=0\) state is
\[
 \nabla_{\mathbf x}^2\psi =
 \psi_{r_1r_1}+\frac{2\psi_{r_1}}{r_1}
 +\psi_{r_2r_2}+\frac{2\psi_{r_2}}{r_2}
 +2\,\frac{r_1^2+r_2^2-R^2}{2r_1r_2}\,\psi_{r_1r_2}.
\]
The momentum fourth moment is the squared norm of this Laplacian.
The independent check differentiates a function of both distances in
Cartesian coordinates and confirms the mixed term. For the normalized
one-center exponential \(e^{-\mu r}(\mu^3/\pi)^{1/2}\), the result is
\(\langle p_e^4\rangle=5\mu^4\) and
\(\langle\delta^3(\mathbf r)\rangle=\mu^3/\pi\).
The electronic coefficient \(-\langle p_e^4\rangle/8+
\pi\langle\delta^3(\mathbf r)\rangle/2\) at \(\mu=1\) is
\(-1/8\), the \(c^{-2}\) coefficient of the point-nucleus Dirac \(1s\)
energy. The molecular test must establish its own contact convergence
and include recoil terms for a full spin-independent comparison.
[Exact Laplacian, mass-velocity, and Darwin checks](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/electron_laplacian_relativistic_reference_exact.json)

### HD⁺ perimetric and ECG comparison

For \((v,J)=(0,0)\), compute \(\langle r\rangle\), \(\langle r^2\rangle\),
and \(\langle r^{-1}\rangle\) for each of the three pairs. The calculation
uses the saved perimetric eigenvector with its raw overlap norm and
independent 44- and 56-node Gauss–Laguerre contractions. All six published
first and second moments round to the values in Bubin, Bednarz and
Adamowicz's ECG calculation. The perimetric electron–proton mean square
distance exceeds the electron–deuteron one by \(2.72033\times10^{-3}\)
bohr². Solving the perimetric
problem with those masses shifts its energy by \(+1.3213\times10^{-12}\)
hartree. The energy is then \(-0.597897968605317\) hartree, about
\(1.05\times10^{-10}\) hartree below the printed ECG result.
[Computed comparison with the two nuclear mass conventions](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/hdp_perimetric_vs_published_ecg.json)
· [Bubin, Bednarz and Adamowicz, Table I](https://sergiybubin.org/docs/publications/bubin_jcp_122_041102_2005.pdf#page=3)

For a local all-particle ECG expansion, let \(B=A_i+A_j\) be the pair
exponent matrix and let \(w_s\) map the internal coordinates to the position
of species \(s\) relative to the total COM. The primitive pair contributes
its overlap times a normalized Gaussian whose width is
\(d_s=w_s^T B^{-1}w_s\) and whose radial profile is
\((\pi d_s)^{-3/2}\exp(-r^2/d_s)\). In two internal coordinates,
keep \(r=u x+v y\) for a single Cartesian component and substitute
\(y=(r-u x)/v\). If the exponent becomes \(P x^2+2Qxr+S r^2\), write it as
\(P(x+Qr/P)^2+(S-Q^2/P)r^2\) before integrating \(x\).
The coordinate delta contributes \(1/|v|\), and
\(S-Q^2/P=1/d_s\). In the pair moments the coordinate map is
\(w_s-w_{s'}\). These calculations provide the same one-body and
pair comparisons for higher particle counts, once the wave function is
available with its exchange projection. A pointwise comparison of the
HD⁺ densities and their derivatives is still needed, followed by the
comparison of the body-relative interatomic surfaces and transport.
[Exact Gaussian marginal and pair-moment identities](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/ecg_com_density_exact_wolfram.json)
· [General all-particle ECG approach for rotationless states](https://sergiybubin.org/docs/publications/bubin_cpl_647_122_2016.pdf)

A local projected floating ECG pilot makes the nuclear shell explicit
through centers along a common axis and averages the rotation exactly up
to the relative-angle quadrature. Closing the trial basis under H↔D
reflection at the nuclear midpoint removes a large artificial isotope
asymmetry. With 64 functions, the reflected basis gives
\(\langle r_{eH}\rangle-\langle r_{eD}\rangle=+7.2174\times10^{-4}\) bohr,
versus \(+7.0958\times10^{-4}\) bohr in the perimetric archive. The local
variational energy is still \(9.17\times10^{-3}\) hartree high and the
mean nuclear separation is about \(0.087\) bohr too large. Independent
COM density and derivative evaluation reproduces the ECG pair contractions
within \(1.2\times10^{-13}\) in atomic units. The pointwise COM derivatives
still differ from the perimetric solution and require basis refinement.
[Local reflection-paired ECG basis and overlap checks](../rfwb-hdp-ecg-independent/build/hdp-ecg-independent/hdp_ecg_midpoint_n64.json)
· [Independent local ECG density and directly differentiated perimetric comparison](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/hdp_ecg_midpoint_n64_com.json)

At 128 functions the energy error falls to \(7.07\) millihartree and the
mean nuclear separation to \(2.12974\) bohr. The maximum electron
radial first- and second-derivative differences across the common
perimetric probes fall to \(3.40\times10^{-4}\,\mathrm{bohr}^{-4}\)
and \(6.32\times10^{-3}\,\mathrm{bohr}^{-5}\), while the deuteron
radial second-derivative difference remains \(0.329\,\mathrm{bohr}^{-5}\).
[Reflection-paired basis refinement](../rfwb-hdp-ecg-independent/build/hdp-ecg-independent/hdp_ecg_midpoint_n128.json)
· [Order-128 COM marginal and jet comparison](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/hdp_ecg_midpoint_n128_com.json)

Optimizing the 24 selected reflected blocks with a larger parameter budget
gives the upper bound \(-0.595454766009\) hartree, 2.443 millihartree above
the perimetric ground state. The independent equal-mass reflection control
gives a mean electron pair-distance difference of \(4.0\times10^{-15}\) bohr.
On the physical HD⁺ state at relative-angle quadrature order 192, the
maximum differences of the COM mass-weighted field and its first two
radial derivatives are \(3.64\times10^{-4}\,\mathrm{bohr}^{-3}\),
\(2.80\times10^{-4}\,\mathrm{bohr}^{-4}\), and
\(2.92\times10^{-3}\,\mathrm{bohr}^{-5}\) at the common analytic probes.
The deuteron second-derivative difference is
\(4.73\times10^{-2}\,\mathrm{bohr}^{-5}\). The lower-energy 66-block
calculation gives a larger mass-weighted second-derivative difference of
\(8.06\times10^{-3}\,\mathrm{bohr}^{-5}\). Both need observable-specific
basis convergence before they can supply independent basin geometry.
[Selected 24-block COM jets](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/hdp_ecg_top24_refined_com.json)
· [66-block COM jets](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/hdp_ecg_b66_com.json)
· [Equal-mass reflection audit](../rfwb-hdp-ecg-independent/build/hdp-ecg-independent/hdp_ecg_midpoint_n128_top24_converged_reflection_control.json)

With a transverse field, write the mixed cap densities as
\(u_{LT}=\mathbf E_L\cdot\mathbf E_T/(4\pi)\) and
\(\mathbf p_{LT}=\mathbf E_L\times\mathbf B_T/(4\pi)\) in \(c\mathbf P\)
units. Use the Maxwell-compatible currents
\(\mathbf j_L=-\partial_t\mathbf E_L/(4\pi)\) and
\(\mathbf j_T=(c\nabla\times\mathbf B_T-\partial_t\mathbf E_T)/(4\pi)\).
The mixed energy balance uses work density
\(-\mathbf j_L\cdot\mathbf E_T-\mathbf j_T\cdot\mathbf E_L\). The mixed
momentum balance uses source density
\(-c\rho_L\mathbf E_T-\mathbf j_L\times\mathbf B_T\). Its moving boundary
carries the sweep of \(\mathbf p_{LT}\). The same manufactured graph
checks the energy and all three momentum components with nonzero mixed
cap momentum. In a projected molecular calculation the difference
between the Maxwell-compatible source and the orbital source remains
an explicit ledger term.

### Coupled transverse-mode surface test

The [one-mode calculation](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/molecular_transverse_mode.json)
uses the order-10 H₂⁺ spinors and one axisymmetric toroidal Maxwell mode in a
conducting cylindrical cavity. With its explicitly normalized mode profile
\(\mathbf u\), write the vector potential in kinetic-momentum units as
\(a(t)\mathbf u\). The projected matter Hamiltonian is
\(H_0+aF\), where
\(F_{ij}=c\langle\psi_i,\boldsymbol\alpha\cdot\mathbf u\,\psi_j\rangle\).
The field oscillator is sourced by the same matrix element
\(-\langle F\rangle\). Independent mode normalization and direct 3D current
quadrature check the axial reduction. The mode coupling that changes reflection
parity is \(F_{gu}=-0.0236629684\) in the stated basis and mode convention.
The two selected diagonal elements and the transition element for the
reflection-even control mode are zero within \(3.2\times10^{-17}\).

With a coherent equal-population initial state and zero transverse amplitude
and velocity, the coupled run conserves the reduced total energy within
\(3.45\times10^{-15}\) hartree. The field gains \(5.30\times10^{-10}\)
hartree during the 0.25-a.u. interval. The [trajectory-driven surface comparison](../rfwb-spacetime-basin-balance/build/molecular-amplitude-wall/one_mode_comparison.json)
finds all 17 supplied time slices regular on the sampled patch. Relative to
free g/u propagation from the same initial state, the computed maximum shift
is \(4.68\times10^{-11}\) bohr and the maximum velocity change is
\(4.25\times10^{-10}\) bohr per atomic unit of time. The raw local number
continuity defect remains about \(7.24\times10^{-7}\) at the sampled surface
points, including the uncoupled control on the same order-10 basis.
The regional coupled balance must include the projection source, and the
mode and orbital bases must be refined before interpreting the surface shift.

For the regional number calculation, let \(H_0\) be the local static Dirac
operator and \(V_T=ca\boldsymbol\alpha\cdot\mathbf u\). Expand
\(\psi=\sum_i C_i\varphi_i\) in the two time-independent spinors. Multiplying
\(i\partial_t\psi=(H_0+V_T)\psi+r\) on the left by \(\psi^\dagger\) and
taking twice the imaginary part gives
\(\partial_t J^0+\nabla\cdot\mathbf j=2\operatorname{Im}(\psi^\dagger r)\).
The local Hermitian terms, including \(V_T\), contribute zero to that pointwise
imaginary part. Split \(r\) into
\(\sum_i E_i C_i\varphi_i-H_0\psi\),
\(a\sum_{ij}\varphi_iF_{ij}C_j-V_T\psi\), and the residual of the trajectory
interpolant relative to the projected ODE.
The [regional number driver](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/molecular_projected_charge.c)
integrates each source separately from the cap population and face currents.
It also evaluates the strong volume residual directly and reconstructs the
mode amplitude independently from the retarded response to \(-\langle F\rangle\).
The [coupled patch results](../rfwb-spacetime-basin-balance/build/molecular-amplitude-wall/projected_charge.json)
use 26 radial panels and order 4 in each coordinate and each time-knot
interval. The raw cap-plus-face balance is \(-6.86608\times10^{-10}\)
electron. The independent strong volume residual differs by
\(3.15\times10^{-14}\) electron. Static-basis, transverse projection and
interpolation sources are \(-6.95562\times10^{-10}\),
\(+7.73972\times10^{-12}\) and \(+1.24593\times10^{-12}\) electron,
respectively. Their sum agrees with the full moving balance to the same
\(3.15\times10^{-14}\) electron. Dropping the transverse projection term
would increase the discrepancy to \(7.71\times10^{-12}\) electron.
The reconstructed oscillator endpoint agrees with the propagated
amplitude and velocity within \(6.7\times10^{-18}\) in amplitude and
\(2.3\times10^{-16}\) in amplitude per atomic unit of time.
The [65-knot check](../rfwb-spacetime-basin-balance/build/molecular-amplitude-wall/projected_charge_65knots.json)
uses the identical propagated state at every shared knot. It reduces the
integrated interpolation source to \(5.28\times10^{-15}\) electron while
changing the transverse projection source by only \(1.22\times10^{-19}\)
electron from the 17-knot order-4 time rule. In that check the cap and face
balance, minus the two equation-of-motion sources, is
\(-2.58\times10^{-14}\) electron before including the interpolation source.

### Coupled matter stress and the projected field

For \(x^0=ct\), the symmetric Dirac matter tensor satisfies
\(\partial_\mu T^{\mu\nu}=F^{\nu\lambda}J_\lambda/c+C^\nu\).
The source \(C^\nu\) is linear in the local Dirac residual and its first
covariant derivative. In atomic units write \(r=i\partial_t\psi-H\psi\),
\(R_E=\gamma^0r\), and \(\bar R_E=r^\dagger\). Applying the
full local Hamiltonian computes \(r\) independently of the projected ODE.
Differentiating \(r\) requires the second spacetime jets of the spinor and
the first field derivatives. A Wolfram polynomial calculation verifies the
off-shell identity exactly and detects both a reversed force sign and an
omitted source term. [Exact Ward check](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/dirac_offshell_ward.json)

The 65-knot matter calculation integrates the cap and face stresses,
the directly differentiated tensor in the volume, and the Lorentz and
off-shell sources independently. The raw boundary-minus-Lorentz terms for
energy and \(cp_z\) are \(-1.29214\times10^{-5}\) and
\(+5.93905\times10^{-7}\) hartree. With the off-shell sources included,
the respective residuals are \(-5.94\times10^{-10}\) and
\(-1.71\times10^{-11}\) hartree. The full volume derivative agrees with
the volume source to within \(2.4\times10^{-15}\) hartree in these components.
The direct rest-subtracted energy uses the rest-shifted scalar derivative
and subtracts the remaining half of the symmetric rest-energy flux.
It gives an off-shell source of \(-4.35\times10^{-9}\) hartree and a
boundary residual of \(-1.41\times10^{-11}\) hartree.
[Matter stress results](../rfwb-spacetime-basin-balance/build/molecular-amplitude-wall/cavity_matter_rest_ward.json)

The independent field integration checks \(T^{00}\) and \(T^{0z}\) for
all 65 moving-patch slices. The retained transverse mode has a maximum
regional energy of \(2.42\times10^{-15}\) hartree and maximum
\(|cp_z|\) of \(3.87\times10^{-17}\) hartree in the zero-seed run.
At the three source checkpoints, the retained mode accounts for
\(1.26\) to \(1.88\times10^{-6}\) of the raw electric-current norm
squared. The remainder includes longitudinal current as well as omitted
transverse modes. A field momentum balance across the moving faces must
include the projected current and measure the omitted-source contribution.
[Regional mode stress and source audit](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/molecular_cavity_field_patch_wl_check.json)

The seeded one-mode run starts with \(a=10^{-3}\) inverse bohr and
\(\dot a=0\). The whole-cavity mode energy rises by
\(1.5631\times10^{-5}\) hartree with a reduced total energy drift of
\(9.33\times10^{-15}\) hartree. Within the moving patch, the transverse
force terms alone contribute \(+1.3295\times10^{-7}\) hartree to matter
energy and \(+6.1566\times10^{-7}\) hartree to \(cp_z\).
The rest-subtracted matter energy and axial momentum sums close within
\(1.41\times10^{-11}\) and \(1.71\times10^{-11}\) hartree once the local
off-shell source is included. The field calculation must use the same
seed and geometry before combining the regional matter and field ledgers.
[Seeded mode propagation](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/molecular_transverse_mode_seeded_a1e-3_65knots.json)
· [Seeded matter balance](../rfwb-spacetime-basin-balance/build/molecular-amplitude-wall/cavity_matter_seeded_ward.json)

The seeded action ledger integrates the time derivative, spatial derivative,
rest-shifted mass, scalar coupling and transverse coupling of the Dirac
field separately. The direct matter action equals the integral of
\(\operatorname{Re}(\psi^\dagger r)\) within \(5.3\times10^{-19}\)
hartree·atomic-time. For the field, take the two vector factors as
\(\mathbf u\) and \(\nabla\times\mathbf u\).
The product rule gives
\[
 \nabla\cdot[\mathbf u\times(\nabla\times\mathbf u)] =
 |\nabla\times\mathbf u|^2 -
 \mathbf u\cdot(\nabla\times\nabla\times\mathbf u).
\]
For the cavity mode the second term on the right is \(k^2|\mathbf u|^2\).
Integrating the divergence gives the outward flux of
\(\mathbf u\times(\nabla\times\mathbf u)\) on the moving top,
floor and cylinder on each time slice. Thus the magnetic action
uses the mode mass term in the volume and keeps that surface term.
The direct and face-reduced transverse field actions agree within
\(5.94\times10^{-20}\) hartree·atomic-time. The prescribed nuclear
electric field's \(|\mathbf E_N|^2/(8\pi)\) action is recorded separately.
These are coupled Dirac and retained transverse action terms with an
external scalar background.
[Seeded action ledger](../rfwb-spacetime-basin-balance/build/molecular-amplitude-wall/cavity_seeded_action_ledger.json)
· [Exact mode identity](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/molecular_cavity_action_identity.wls)

### Matched regional matter and transverse field transport

Let \(B_M\) and \(B_F\) be the cap changes plus all outward relative fluxes
of matter and of the retained field. Let \(S_N\) be the work or force from
the external nuclear Coulomb field, \(S_T\) that from the transverse field
acting on the full orbital current, and \(S_P\) the same contraction with
the retained mode's projected current. For each ledger component the
matter and projected field equations are
\[
 B_M = S_N+S_T+C_{\rm EOM},\qquad B_F=-S_P.
\]
Adding and subtracting the displayed sources leaves
\[
 B_M+B_F-S_N-C_{\rm EOM}=S_T-S_P.
\]
Thus the combined ledger retains the omitted local field work or impulse
\(S_T-S_P\) separately from the matter projection defect. With \(x^0=ct\),
the normal energy flux is \(cT^{i0}n_i\) and the sweep subtracts
\(T^{00}v_n\). The same time-coordinate conversion applies to the momentum
normal flux. Matter and field independently integrate \(S_T\) on the same
archived trajectory, and the raw differences are \(-2.45\times10^{-14}\)
hartree for energy and \(-9.51\times10^{-14}\) hartree for \(cp_z\).

| Seeded moving-patch term (hartree) | Rest-subtracted energy | \(cp_z\) |
|---|---:|---:|
| Field cap and faces plus projected-current source | \(-4.18\times10^{-19}\) | \(+6.24\times10^{-17}\) |
| Combined residual before the omitted field source | \(+1.32938\times10^{-7}\) | \(+6.15643\times10^{-7}\) |
| Omitted local field work or impulse | \(+1.32952\times10^{-7}\) | \(+6.15660\times10^{-7}\) |
| Combined residual after the omitted field source | \(-1.41\times10^{-11}\) | \(-1.72\times10^{-11}\) |

The separate matter calculation evaluates the static-basis, transverse
orbital-projection and trajectory-interpolation contributions to
\(C_{\rm EOM}\) from their local spinor residuals and derivatives.
In the seeded \(cp_z\) equation, the transverse orbital-projection term is
\(-6.15657\times10^{-7}\) hartree. Its near cancellation with the
omitted field impulse is specific to this reduced state and both terms
are kept in the ledger. The field audit refines the time rule while holding
geometry fixed. The coupled result preserves the external nuclear Coulomb
source and the single retained transverse mode. A common longitudinal
field, additional transverse modes and quantum nuclear mechanical stress
are further requirements for the molecular total.
[Seeded combined ledger](build/molecular-cavity-results/seeded.ODnuVl/inline.json)
· [Independent field audit](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/molecular_cavity_field_balance_wl_check.json)

On the same seeded one-mode state, the direct tensor and Witt encodings
agree on the sampled \(4\times4\) matter and field tensors and their
contractions with the moving conormal. Across five faces, retaining the
contribution of each tensor row gives the same integrated energy and
axial-momentum tractions. The largest pointwise representation discrepancy
is \(4.9\times10^{-14}\) in atomic units. The reconstructed caps and
boundary balances agree with the separate combined ledger within
\(4.1\times10^{-12}\) hartree. This comparison covers matter and one
retained TE mode. The longitudinal electric cross stress and nuclear
mechanical stress remain outside this tensor comparison.
[Tensor and face inputs](../rfwb-spacetime-basin-balance/build/molecular-cavity-witt/molecular_cavity_witt_tensor_seeded.json)
· [Independent Witt audit](../rfwb-spacetime-basin-balance/build/molecular-cavity-witt/molecular_cavity_witt_tensor_seeded_wl.json)

The next transverse calculation retains four TE and four TM modes in a
perfectly conducting cylinder of radius 16 bohr and length 32 bohr. The two
finite-nucleus electronic orbitals remain fixed. For the reconstructed field,
use the total \(\mathbf E=-\sum_m\dot a_m\mathbf u_m\) and
\(\mathbf B=c\sum_m a_m\nabla\times\mathbf u_m\) in every quadratic
contraction. Mode orthogonality holds over the cavity; it does not remove
the interference terms over the AIM patch. The condition at the conductor
is zero tangential \(\mathbf A\). The TM modes can have a nonzero normal
cap component. In the integration by parts with \(\chi\) and \(\mathbf u_m\),
the divergence term vanishes and the wall term is
\(\int_{\partial V}\chi\,\mathbf u_m\cdot n\,dS\). The gradient projection
therefore vanishes for zero-trace \(\chi\).

At the final synchronized cap of the seeded trajectory, the transverse
field energy on the moving left patch is \(5.44499\times10^{-8}\) hartree.
The mode-diagonal value is \(6.16963\times10^{-8}\) hartree. Interference lowers
it by \(7.24644\times10^{-9}\) hartree, or 11.7% of the mode-diagonal value.
The axial \(cp_z\) is \(-7.19396\times10^{-9}\) hartree, with an interference
term of \(-5.90223\times10^{-11}\) hartree. Doubling the spatial panels changes
each of these total cap values by less than \(6.2\times10^{-19}\) hartree.
The matched one-mode calculation recovers the earlier field-energy and
momentum caps. Reconstruction from the raw 65-knot trajectory recovers the
eight-mode cap and gives \(4.02814\times10^{-7}\) hartree and zero axial
momentum at the initial cap. An independent Wolfram calculation using
cylindrical derivatives reproduces the C energy, axial momentum and source
densities at four sampled points, with a largest absolute difference of
\(3.31\times10^{-23}\) in atomic units. In these observables the TE–TM
terms vanish pointwise by orthogonality and direction. The cap interference
comes from pairs within each family. These checks resolve a regional interference
effect at one mode cutoff. Convergence requires increasing the number of
field modes and independently enlarging the orbital basis.
[Mode audit and trajectory metadata](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/molecular_transverse_multimode.json)
· [Spatial cap refinement](../rfwb-spacetime-basin-balance/build/molecular-amplitude-wall/cavity_multimode_patch_cap.json)
· [Direct trajectory caps and input hashes](../rfwb-spacetime-basin-balance/build/molecular-amplitude-wall/cavity_multimode_direct_time_caps.json)
· [Wolfram field and source audit](../rfwb-spacetime-basin-balance/build/molecular-amplitude-wall/cavity_multimode_local_wl_check.json)

With the same seed, phase, and two electronic orbitals, the final patch
field energies for 2, 4, 8, and 16 nested modes are respectively
\(5.90407,\,5.43990,\,5.44499,\,5.39890\) in units of \(10^{-8}\) hartree.
The 8-to-16 step lowers the patch energy by \(4.61\times10^{-10}\) hartree
(0.85%) and raises \(cp_z\) by \(4.93\times10^{-11}\) hartree. The final
even-state population decreases by \(3.90\times10^{-8}\) at that step. The
patch energy varies nonmonotonically across the four cutoffs, and the
whole-cavity field energy changes by \(2.04\times10^{-7}\) hartree from 8 to
16 modes. Treat these as measured truncation differences for this seed and
time interval. Further cutoffs and additional active orbitals remain open.
At fixed eight modes, refining the two orbitals from electronic order 10
to 12 changes the final even-state population by \(-5.9\times10^{-15}\)
and the final matter energy by \(-1.45\times10^{-12}\) hartree. The largest
form-factor change is comparable to the quadrature sensitivity. This tests
resolution within the two active orbitals.
[Nested-mode evolution](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/molecular_transverse_multimode_convergence.json)
· [Regional cap ladder](../rfwb-spacetime-basin-balance/build/molecular-amplitude-wall/cavity_multimode_cap_ladder_batch.json)
· [Higher electronic order](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/molecular_transverse_multimode_convergence_basis12.json)
· [Higher-order regional caps](../rfwb-spacetime-basin-balance/build/molecular-amplitude-wall/cavity_multimode_cap_ladder_basis12.json)

On the whole seeded moving patch interval, independently reconstruct the
field caps, outward tractions and projected source work and force. At the
finer time rule the eight-mode field balances give raw residuals of
\(+3.02\times10^{-16}\) hartree for energy and \(-9.53\times10^{-16}\)
hartree for \(cp_z\). Using the full two-orbital current and charge in that
same transverse field changes the integrated energy work and axial force
by \(+8.75\times10^{-8}\) and \(+5.86\times10^{-6}\) hartree, respectively.
The axial entry includes \(c\rho E_z\) and \((\mathbf j\times\mathbf B)_z\).
These are separate source terms for the next combined matter and field
balance. The retained transverse field uses a projected current and still
lacks the common longitudinal and nuclear mechanical contributions.
[Eight-mode cap-to-cap field balance](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/molecular_cavity_multimode_balance_seeded.json)
· [Wolfram cap and source audit](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/molecular_cavity_multimode_balance_wl_check.json)

The same patch gives a retained-field action of
\(-5.28475\times10^{-8}\) hartree atomic time. The cross terms between
modes contribute \(+3.19921\times10^{-10}\) hartree atomic time. To
check the magnetic term, put \(\mathbf a=\mathbf A/c\), so
\(\mathbf B=c\nabla\times\mathbf a\), and use
\[
\nabla\cdot(\mathbf a\times\mathbf B)
=\mathbf B\cdot(\nabla\times\mathbf a)
-\mathbf a\cdot(\nabla\times\mathbf B).
\]
At each fixed time the integral of \(B^2\) is the volume integral of
\(c\,\mathbf a\cdot\nabla\times\mathbf B\) plus the outward surface
integral of \(c(\mathbf a\times\mathbf B)\cdot n\). In the field action
this gives a bulk contribution of \(-8.06530\times10^{-11}\) and an
outward term of \(-5.27668\times10^{-8}\) hartree atomic time. Their sum
agrees with the direct action to \(5.81\times10^{-20}\) hartree atomic time.
[Eight-mode field action](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/molecular_cavity_multimode_balance_seeded_action.json)
· [Wolfram magnetic integration-by-parts audit](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/molecular_cavity_multimode_action_wl_check.json)

The matched eight-mode Dirac and field ledgers now use the same 65-knot
trajectory and independently integrate the caps, tractions and sources.
Their cap-edge traces differ by at most \(5.13\times10^{-11}\) bohr.
Transverse work and axial impulse from the two routes agree within
\(3.31\times10^{-22}\) and \(5.43\times10^{-20}\) hartree. Before accounting
for the omitted Maxwell source, the combined rest-subtracted energy and
\(cp_z\) residuals are \(+8.75\times10^{-8}\) and \(+5.86\times10^{-6}\)
hartree. After accounting for that source the raw residuals are
\(-1.41\times10^{-11}\) and \(-1.70\times10^{-11}\) hartree. The full
energy residual is \(-6.01\times10^{-10}\) hartree. With the same spatial
order, doubling the radial panels from 13 to 26 lowers the magnitude of
the independent Dirac boundary residual in energy from
\(5.04\times10^{-8}\) to \(6.01\times10^{-10}\) hartree. The strong
divergence and local force plus equation-of-motion source agree within
\(2.4\times10^{-15}\) hartree.

The integrated Dirac action is \(+1.52764\times10^{-8}\) hartree atomic
time. Its sum with the retained transverse field action is
\(-3.75711\times10^{-8}\) hartree atomic time. This paired calculation
keeps the prescribed nuclear Coulomb work and the omitted field source
explicit. Dynamical nuclear stress and the common longitudinal field are
outside the retained pair. The canonical JSON envelope and its optional
HDF5 array representation round-trip byte for byte.
[Dirac spatial refinement](../rfwb-spacetime-basin-balance/build/molecular-stress-ledger/molecular_cavity_multimode_matter_ward_p13_s4.json)
· [Combined eight-mode results](build/molecular-cavity-results/eight-mode-seeded/inline.json)
· [HDF5-backed result](build/molecular-cavity-results/eight-mode-seeded/packed.json)

The same 65-knot eight-mode state now has an independent ordinary tensor
and Witt comparison for the full local \(4\times4\) tensor and the
time-integrated face-row contractions. The maximum local discrepancy is
\(5.69\times10^{-14}\) in atomic units. Integrated face-row differences
are at most \(2.23\times10^{-16}\), and the cap and face totals match the
combined energy and \(cp_z\) ledger within \(9.95\times10^{-13}\) hartree.
Mode interference contributes as much as \(1.31\times10^{-7}\) hartree
to an integrated face component. The audit detects the wrong sign on the
moving-top sweep and incorrect lowering of the second index. This is a
same-state comparison for the Dirac and retained transverse field sectors.
[Eight-mode ordinary tensor and Witt ledger](../rfwb-spacetime-basin-balance/build/molecular-cavity-witt8/molecular_cavity_multimode_witt_tensor_seeded.json)
· [Independent eight-mode Wolfram checks](../rfwb-spacetime-basin-balance/build/molecular-cavity-witt8/molecular_cavity_multimode_witt_tensor_seeded_wl.json)

The same five archived state and conormal samples now include the
free-space longitudinal Coulomb cross tensor and the longitudinal–transverse
cross tensor at angular cutoff \(\ell=96\), alongside the retained
matter and transverse tensors. Wolfram separately reconstructs the
ordinary C tensor entries within \(4.45\times10^{-16}\), decodes the
Witt operator within \(5.37\times10^{-14}\), and reproduces its directed
conormal contraction within \(5.24\times10^{-14}\). Independent geometry
evaluation changes the moving conormal by \(1.72\times10^{-10}\).
Reversed sweep and incorrect lowered-index controls produce order-one
differences. The longitudinal self contributions remain separate in
this local comparison. The integrated field ledger and the new grounded
scalar calculation give distinct convergence checks.
[Longitudinal ordinary and Witt tensor samples](../rfwb-spatial-g-longitudinal/build/molecular-longitudinal-witt8/molecular_longitudinal_witt_samples_wl.json)

On the archived axisymmetric H₂⁺ trajectory, the azimuthal integral of
a symmetric tensor has four independent entries. Rotation sets the two
transverse diagonal integrals equal and cancels the integrated Cartesian
transverse momenta. The initial and final cap momenta from the combined
matter and eight transverse modes agree with the earlier oriented cap
fluxes. The local azimuthal momentum contributes
\(cL_z=\int_\Omega r T^{0\phi}\,dV\), with \(\phi\) the unit azimuthal
direction. The two cap values are approximately \(0.45919\) and
\(0.58712\) hartree bohr. Wolfram verifies the ordinary/Witt contractions,
including the reversed conormal on the initial cap.
[Axisymmetric cap tensors and independent Witt audit](../rfwb-spatial-g-longitudinal/build/molecular-longitudinal-witt8/molecular_axisymmetric_cap_tensor_wl.json)

For a symmetric stress tensor the axial angular current is
\(xT^{\mu y}-yT^{\mu x}=rT^{\mu\phi}\). Inserting the upper graph
conormal gives \(r[c(T^{z\phi}-h_rT^{r\phi})-h_tT^{0\phi}]\) per
projected area and time. On the archived trajectory with matter and
eight transverse modes, the cap change is \(+0.12793060\) hartree bohr
and the sum of the moving top, floor, and side fluxes is
\(-0.12792565\) hartree bohr. The residual against independent integrated
Lorentz, off-shell, and modal-current torques is
\(-1.37\times10^{-11}\) hartree bohr. On that same archived geometry, a
separate C integration of the mixed longitudinal/transverse Maxwell
stress gives a signed torque of \(-1.05963\times10^{-5}\) hartree bohr
and a balance residual of magnitude \(1.21\times10^{-12}\) hartree bohr.
Evaluation on the grounded relaxed trajectory is open.
[Moving angular-current C integration](../rfwb-spatial-g-longitudinal/build/molecular-longitudinal-witt8/molecular_axisymmetric_angular_current.json)
· [Independent Wolfram angular-current audit](../rfwb-spatial-g-longitudinal/build/molecular-longitudinal-witt8/molecular_axisymmetric_angular_current_wl.json)
· [Mixed Maxwell angular-current C integration](../rfwb-spatial-g-longitudinal/build/molecular-longitudinal-witt8/molecular_axisymmetric_mixed_angular_current.json)
· [Mixed Maxwell angular-current Wolfram audit](../rfwb-spatial-g-longitudinal/build/molecular-longitudinal-witt8/molecular_axisymmetric_mixed_angular_current_wl.json)

| Step | Verified research result | Integration still needed |
|---|---|---|
| Spatial surface and spacetime tube | The reviewed held-surface derivation, free-Dirac Wolfram/C17 balance, and manufactured graph-velocity check. The four-component finite-nucleus H₂⁺ superposition closes an independently integrated capped patch balance with current through the IAS, floor, and cylinder and with the IAS sweep. | Whole-basin and far-field convergence on finite-nucleus molecular states. Track topology events and rebuild the surface after a change. |
| Critical point events | Analytic-jet pseudo-arclength continuation recovers a manufactured loop missed by the sampled time slices. The clamped H₂⁺ prolate calculation separately recovers a smooth fold and an axial point-nucleus cusp event. | Error-controlled, exhaustive search beyond those examples, then the periodic and disordered cases. |
| Classical field | Separate Dirac and Maxwell checks and gauge and observer tests. The output distinguishes physical charge flux from surface motion, and computes Maxwell traction with the actual directed conormal. | One self-consistent, three-dimensional molecular calculation with transverse fields and external-source ledgers. For a positive-energy projector, derive the continuity source and field variation from the same action. |
| Finite nuclear mass | The COM/internal dipole identity, saved ab initio HD⁺ \(J=0,1\) states, the resulting \(M=0\) dipole and E1 rate, and signed channel flux in the two-surface BO H₂⁺ model. The computed rate \(6.6975314\times10^{-3}\,\mathrm{s}^{-1}\) matches the six significant figures in Olivares Pilón and Baye, Table 4. | Compute the HD⁺ transition RDM and verify its dipole contraction. Build a propagated quantum-nuclear state and its IAS, with independent dissociation and ionization channels. |
| \(\mathcal G_{\rm chem}\) operators | Exact small-system checks of the Witt encoding, fermionic RDM contractions, Weyl and Fock photon moments, and a joint matter–field moment. A seeded molecular patch gives matching direct and Witt matter-plus-TE traction. | Include the Coulomb cross stress, quantum nuclei and mixed operators on the same molecular state and boundary. |

For a projection \(P\) held fixed in time, evolving a state in its range with \(PHP\) gives a contribution
\(-2\,\mathrm{Im}[\psi^\dagger(1-P)H\psi]/\hbar\) to the local number equation with the bare Dirac current.
It can integrate to a nonzero contribution on a basin. A finite-mode exact reference verifies this and
shows why a spatially dependent gauge change must also transform \(P\). The current that couples to
Maxwell must be derived by varying the declared projected action with respect to the field. A time-dependent
projector needs consistent range transport and its own contribution to the balance.

The [three-site projected-action check](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/projected_action_source.wls)
tests that contribution by varying the Peierls link phases. Let \(r=i\dot\psi-H\psi\) with
\(Pr=0\). For a link \(\ell\) the action current adds \(-2\,\Re[r^\dagger P_\ell\psi]\)
to \(\langle\partial_\ell H\rangle\). Time integration by parts moves the derivative off
the variation of the spinor, and \(Pr=0\) removes its in-range variation. An adjoint
cross-sector Sylvester solve reuses one result for every link. An independent central
difference of the weak action checks the derivative, and a gauge transformation tests the
action and range transport under one convention.

In this discrete circuit the action-derived source reduces the measured energy drift to
\(2.74\times10^{-10}\) on the finer step size. The kernel-current control drifts by
\(2.54\times10^{-2}\), even though both satisfy the charge and Gauss checks to about
\(4.1\times10^{-10}\). Their current difference is a cycle current invisible to the
discrete divergence. The circuit uses a phase convention in which
\(E=\dot\theta+B^T V\). With the continuum identification \(\theta=A, V=\varphi\)
this is opposite to the usual physical electric-field convention. The calculation supports
the choice of source for this model and leaves the continuum projector and molecular
field–matter propagation open.

An independent five-node, one-electron action check uses a softened
Coulomb kernel. The Hartree self term is \(+0.7475697033\) hartree and
the exchange term is its exact negative. The electron–nuclear energy
survives at \(-2.6832773956\) hartree. The separation force matches the
derivative of the reoptimized energy within \(3\times10^{-16}\)
hartree/bohr. Including the field variation of the positive projector
reduces the probe Ward residual from \(1.77\times10^{-6}\) to
\(8.29\times10^{-13}\). This check isolates self-interaction and projector
response in the finite-matrix model.
[Wolfram action and projector audit](../rfwb-spacetime-basin-balance/build/research/spacetime_basin_balance/chemical_self_interaction_projector_audit.json)

## One C analysis pipeline for imported wavefunctions and spinors

Keep the existing C17 WFN and WFX loaders and preserve the source format, state, units,
nuclear model, and pair-density status. The normal scalar path begins with the analytic
electron density, gradient, and Hessian. A spinor provider begins with analytic spinor
derivatives in a declared frame. With spinor jet entries \(\psi_i\) and \(\psi_{ij}\),

\[
  J^0=\psi^\dagger\psi,\qquad
  \partial_i J^0=2\,\mathrm{Re}(\psi^\dagger\psi_i),\qquad
  \partial_{ij}J^0=2\,\mathrm{Re}(\psi_i^\dagger\psi_j+\psi^\dagger\psi_{ij}).
\]

Pass either scalar jet to the same spatial critical-point implementation through
\(\texttt{qtaim\_density\_source}\). Record the search status and its coverage assumptions.
The current search samples its local contraction test and leaves rigorous interval
exclusion and a complete-domain proof open. The physical current remains a separately
supplied observable. A time-dependent provider must supply temporal and mixed derivatives
from the state model.

A C17 manufactured four-component Gaussian fixture now supplies this jet through the
public callback. Its value and all spatial derivatives agree with the closed form at an
off-origin probe. The shared search finds the one rank-three attractor at the origin.
A QTAIM-WFX-3.0 H₂⁺ control runs through the WFN adapter and reports two attractors and
one bond critical point. The spinor fixture tests the adapter and shared search on a
prescribed field. A four-component molecular input remains the next provider test.

For basin integration, reuse the C geometry and quadrature with explicit selector and
integrand providers. Treat density nodes and failed traces explicitly. The WFN orbital
kinetic densities and IQA energy require their own data, as do Dirac matter stress and
Maxwell traction. Compare the same standard WFN/WFX files against critic2 and Multiwfn,
refining quadrature and reporting atom-resolved values and raw closure. Include correlated
inputs to catch representation mismatches and keep the native Wolfram and Wolfram–C
checks aligned with the C field and format contract.

### Molecular progress and the nuclear-focus test

The [molecular C adapter](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/molecular_j0_search.c)
now sends analytic four-component H₂⁺ jets through the same C search. In the finite bond box
\([-0.85,0.85]^3\) it reproduces three axial controls, including the coherent saddle
\(z=-0.284499097773429\) bohr at phase \(\pi/3\). The Hessian error drops by a factor of about
four when the finite-difference step is halved, on and off the axis. The output retains the
Euler \(-1\) and density-on-boundary flags of this saddle-only box. Its physical current is a
separate output.

The [axial spacetime driver](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/h2plus_dirac_axial_events.c)
locates the midpoint event at \(t=3.6102889667\) atomic units. Its Hessian has rank four and
signature \(-2\) with respect to \((ct,x,y,z)\). The left outer fold at \(z\approx-1.4192191\)
bohr has \(J^0_t\approx8.9113\times10^{-3}\) in atomic units. A neighboring earlier slice
contains a peak and a saddle with opposite axial curvatures. Orders 8, 12, and 16 reproduce
these two features, and doubling the axial panel count at order 12 retains them.
Nuclear reflection maps \((z,\theta)\) to \((-z,\pi-\theta)\) on the half cycle. The routine
uses the independent half-axis representatives and retains a direct scan for verification.

The [focus audit](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/h2plus_focus_audit.c)
computes the large-component endpoint derivatives from the actual spline coefficients.
At order 12, the forbidden \(|\mathbf q|\) coefficients relative to the large-component
values are \(-1.00423\) and \(-0.99609\) bohr\(^{-1}\) for the even and odd states.
The small component involves derivatives of the large component, and the resulting
\(J^0\) has two different one-sided focal limits. Work near a focus therefore needs Cartesian
regularity in the state solve and resolution on the nuclear length scale before a whole-box
search. A symbolic check in
[the focus test](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/focus_regularity.wls)
independently equates the odd-radius coefficient conditions to forbidden directional powers
through degree four. The inner candidates in the axial scan remain provisional.

The [constrained solve](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/h2plus_constrained_focus.c)
enforces those conditions in the trial space. At spline order 8 it reduces the sampled H₂⁺ one-sided
density discrepancy to at most \(1.2\times10^{-15}\) in atomic units. The
[Cartesian evaluator](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/h2plus_focus_cartesian_jet.c)
then evaluates the density, gradient, and Hessian directly at a focus. Its local analytic checks pass.
The physical one-center check, however, has exact \(H_{ii}/J^0=-294676.6\ \mathrm{bohr}^{-2}\) for a
0.8414 fm Gaussian proton. On the first core-refined mesh the constrained solve gives transverse and
axial ratios \(-358283\) and \(-357863\). The finer mesh gives \(+217520\) and \(+524300\).
The two computed energies agree within \(3\times10^{-16}\) hartree. Focal curvature and critical-point
classification therefore still require a nucleus-centered trial space verified against the radial jets.

The first [nucleus-centered C solve](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/gaussian_dirac_core.c)
uses the energy and Gaussian charge as inputs. Set \(x=r/r_{\rm rms}\), \(y=x^2\), \(P/r=U(y)\), and
\(Q/r=xH(y)\). Define \(A=r_{\rm rms}(E+2c^2-V)/c\) and \(B=r_{\rm rms}(V-E)/c\).
Differentiating \(P=rU\) in the first radial equation cancels its \(P/r\) term. Differentiating
\(Q=rxH\) in the second and moving \(-Q/r\) to the left gives the coefficient 3. The resulting
regular equations are \(2U_y=AH\) and \(3H+2yH_y=BU\).
The numerical solve factors out the small scale \(A(0)B(0)/6\) from the variation of \(U\) and
solves for both radial components at off-origin nodes. With \(U(0)=1\), the density ratio is
\(U^2+yH^2\), so its Cartesian Hessian ratio is \(2[2U_y(0)+H(0)^2]/r_{\rm rms}^2\).
The order-32 solve over four RMS radii gives \(-294676.6242924226\ \mathrm{bohr}^{-2}\).
The [independent Wolfram series check](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/gaussian_dirac_core_check.wls)
gives relative errors \(5.28\times10^{-13}\) in the Hessian and \(1.40\times10^{-10}\) in the
quartic density coefficient. This solves the regular atomic core at a supplied energy.
For an isolated Gaussian deuteron with an RMS charge radius of \(2.12778\) fm, the same procedure
uses its independently shot energy \(-0.5000066555181665\) hartree and recovers the radial Hessian
ratio \(-73782.2192056203\ \mathrm{bohr}^{-2}\) to \(3.31\times10^{-13}\) relative error.
Coupling its regular radial functions and the nonspherical local channels to the outer
molecular trial space remains open.

The [enriched Schur-pencil test](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/h2plus_core_enrichment.c)
now couples a smooth \(s_{1/2}\) core and the outer basis in one atomic eigensolve. It includes the
cutoff derivative in the kinetic and small-component norm blocks and gives the local radial
coefficients independent variational freedom. For a single Gaussian proton, spline order 12
and three local radial modes give relative focal Hessian error \(2.05\times10^{-4}\) and
maximum relative radial equation residual \(1.32\times10^{-3}\) on the inner interval.
The energy agrees with independent shooting within the shooting tolerance \(10^{-12}\) hartree.
The Hessian error grows to \(6.73\%\) when the order-8 trial is enlarged from three to six local
radial modes at four RMS radii. The local representation needs conditioning and regular
nonspherical channels before the molecular-gradient and curvature tests.

The first [molecular enriched pencil](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/h2plus_core_molecular.c)
now solves both parities of clamped H₂⁺ at \(R=2\) bohr with local \(s_{1/2},p_{1/2},p_{3/2}\)
channels. The opposite focus is reconstructed by exact inversion symmetry. At outer order 12,
the finite even- and odd-state axial gradients at focus A are \(+0.10927\) and \(-0.09218\) in
atomic units. The physical upper-equation residuals inside the core reach \(2.93\%\) and \(2.20\%\).
Reducing the cutoff from four to two RMS radii shifts the gradients by about \(6\%\). An extra
free \(p\)-radial mode shifts them by about \(3\%\) and reduces the core residual. These checks
support a regular two-center calculation with finite focal jets. They leave quantitative focal
curvature and its anisotropy unresolved.

For clamped HD⁺ at \(R=2\) bohr, the conventional order-12 prolate solve gives the lowest two
energies \(-1.1026415802109564\) and \(-0.6675527711877665\) hartree. Its ground-state one-sided
\(J^0\) discrepancies at the proton and deuteron are \(3.22\times10^{-7}\) and \(9.61\times10^{-7}\).
The [first unequal-core solve](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/hdplus_core_molecular_b6_r4_s2_p1_q8.json)
uses the full order-6 pencil, Gaussian RMS radii 0.8414 and 2.12778 fm, and no nuclear-exchange
projection. The ground energy \(-1.102641570027604\) hartree agrees with its conventional
same-order value to \(3.6\times10^{-15}\) hartree. Direct axial density gradients are
\(+0.10879\) at H and \(-0.11741\) at D in atomic units. The sampled physical core equation
residuals are \(3.63\%\) and \(3.38\%\), respectively. This is a charge-radius calculation with
fixed nuclear positions. It supplies two distinct finite focal jets, while their quantitative
convergence and recoil remain open.
At outer order 8, adding a second free \(p\)-radial mode reduces those residuals to \(1.49\%\)
and \(2.50\%\), and changes the axial gradients to \(+0.11210\) and \(-0.12024\). In the order-6
enriched comparison, replacing one Gaussian proton charge radius with the deuteron radius
changes the electronic energy by \(+5.9923133\times10^{-10}\) hartree. An
[independent two-center Slater-basis Dirac calculation](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/hdplus_core_sto_rkb_reference.json)
uses the same overlap for the two Hamiltonians and evaluates the shift from cross-matrix
elements. It gives \(+5.9922905\times10^{-10}\) hartree on the finer of two quadrature grids.
The agreement covers the charge-radius energy shift under clamped nuclei.
At order 12 with two free \(p\)-radial modes, the [enriched ground-state run](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/hdplus_core_molecular_b12_r4_s2_p2_q8.json)
gives \(-1.1026415802109597\) hartree and physical core residuals \(1.69\%\) and \(2.56\%\).
The transverse Hessian at H is \(-61806.81\) and at D is \(-15419.37\) in atomic units.
Increasing outer order barely changes these values from the order-8 calculation at the same
inner resolution. The nonvanishing pointwise residual calls for a larger inner space and an
independent derivative benchmark before either Hessian is used for focal topology.

At 12 bohr and quadrature order 12, basis orders 8, 12, and 16 give a directly integrated
left-region change of \(0.00953635\) electron and raw balance residuals between
\(-3.55\times10^{-10}\) and \(-1.31\times10^{-10}\) electron. The basis-order shifts are smaller
than the observed quadrature sensitivity. These are finite-ball estimates from the discrete
states. The [HD⁺ transition-current check](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/transition_current.py)
uses saved three-body states and the analytic internal kinetic metric. Across electron, H,
and D, five Gaussian dipole probes and their unweighted limit satisfy the independent weak
continuity check to a largest raw residual of \(6.17\times10^{-12}\) atomic units.

The [HD⁺ moving-cap calculation](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/transition_caps.py)
uses those saved \(J=0,1\) states to evaluate the physical positive half-space in the
center-of-mass frame along the \(M=0\) quantization axis. For phase offsets \(\pm0.1\),
the electron median lies at \(\pm0.0178207\) bohr and moves at
\(3.56129\times10^{-5}\) bohr per atomic unit of time at the central phase. The finest
rule gives a worst fixed-plane current residual of \(6.52\times10^{-9}\) and a worst
moving-rate check of \(1.95\times10^{-7}\) in atomic units. The shifted plane has an
integrated electron normal-density gradient of \(+7.26\times10^{-4}\) in atomic units
and fails the planar IAS criterion. The positive cap moves with an axis fixed in space. The
negative half-space is not independently integrated.

The mass-weighted three-body COM density uses the same saved rotational
states and the three individual one-particle marginals. The order-96
projection gives species normalization errors below \(2.9\times10^{-6}\)
and transition first-moment errors below \(2.9\times10^{-6}\) bohr.
The earlier marginal interpolation gave two central-phase axial peaks, at
\(z\simeq\pm0.146\) bohr with order 80 and \(\pm0.101\) bohr with order 96.
Direct differentiation under the species marginal integrals gives a local
maximum at the COM for phase \(\pi/2\). Its axial and transverse curvatures
are approximately \(-0.08812\) and \(-0.19289\) in \(\mathrm{bohr}^{-5}\).
The sampled axial slopes point back toward the COM through \(|z|=0.2\) bohr,
including both earlier candidate peak neighborhoods. Increasing the
spectator-radius quadrature from 64 to 96 changes the sampled axial slopes
by at most \(3.50\times10^{-6}\,\mathrm{bohr}^{-4}\). At phase
\(\pi/2-0.1\) the direct derivative brackets a nearby maximum between 0 and
0.05 bohr. Refined radial samples narrow this bracket to
\([0.035,0.0375]\) bohr. The phase \(\pi/2+0.1\) reflects this bracket. The global
critical-point count and the full multicomponent IAS are open.
[Three-body COM marginal calculation](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/gamma-mc-hdp-motion-inner-dense-hi.json)
· [Direct COM marginal derivatives and root brackets](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/gamma-mc-hdp-axis-derivatives-final.json)

For these saved \(J\leq1\) states, the space-fixed COM field has the
angular form \(F(r,c)=A_0(r)+cA_1(r)+P_2(c)A_2(r)\), where \(c=z/r\).
Off the axis, a critical ring must satisfy \(F_r=0\) and
\(A_1+3cA_2=0\). Its azimuthal Hessian eigenvalue is zero by rotational
invariance. Direct samples at three nearby phases give a central maximum
or a displaced axial maximum and supply no candidate saddle sign bracket
on the checked inner and outer radii. The tail probes extend to 8 bohr.
This finite-sample result motivates checking a body-relative description
for a regular interatomic surface, with the orientation conditioning and
current transformation specified before making basin claims.
[Topology report and radial refinement](../rfwb-nuclear-stress/build/research/nuclear-stress/GAMMA_MC_TOPOLOGY.md)
· [Order-128 direct symmetry-reduced jets](../rfwb-nuclear-stress/build/research/nuclear-stress/gamma-mc-critical-direct-p128.json)
· [Direct outer probes](../rfwb-nuclear-stress/build/research/nuclear-stress/gamma-mc-critical-direct-p128-tail.json)

The orientation-conditioned calculation fixes the internuclear axis
\(\hat{\mathbf R}=+\hat z\) and retains quantum fluctuations of its length.
It pushes the Jacobi currents through the same linear COM coordinate maps
used for the species densities and divides by the orientation posterior.
The orientation-sphere divergence and the derivative of the posterior
therefore both enter the conditional continuity equation. The highest
reported radial and axial integration gives raw species traces within
\(1.8\times10^{-4}\) of one across the three tested states. The axial
profile has an internuclear minimum candidate. The direct transverse tests
show logarithmic curvature in the finite-basis field. The zero-flux surface
still requires a direct trace.
[Body-conditioned densities, Jacobi currents and orientation terms](../rfwb-hdp-pair-check/build/spacetime_basin_balance/hdp-body-conditioned-gamma.json)

For orientation conditioning that leaves a single separation variable,
an electron–nucleus cusp can contribute a model term proportional to
\(\sqrt{\rho^2+\kappa^2 s^2}\), where \(s=R-R_0\) measures the
displacement from coalescence at the queried axial point. Directly
integrating from \(-\delta\) to \(+\delta\) gives
\[
\delta\sqrt{\rho^2+\kappa^2\delta^2}
+\frac{\rho^2}{\kappa}\operatorname{arsinh}(\kappa\delta/\rho).
\]
The coefficient of \(\rho^2\log(\rho/\ell)\) in this integral is
\(-1/\kappa\). A negative probability cusp slope therefore gives a
positive coefficient of the logarithmic term in the conditional density.
The local wave function at the coalescence and the conditional measure
determine the magnitude.

In the saved HD⁺ fields, the H-conditioned coordinate intersects both
the electron–H and electron–D coalescences near \(R=0.5\) bohr. Using both
finite-basis slopes gives ground-state transverse-curvature slope
\(-0.50420\) against \(\log(1/\rho)\). The two integration orders give
\(-0.50359\) and \(-0.50356\). For the \(J=1,M=0\) state, the finite-basis
prediction is \(-0.75081\) while the corresponding exact Coulomb cusp
comparison using the stored contact amplitude gives \(-4.20476\).
This difference limits the physical interpretation of the archived basis.
The electron contribution shows no resolved logarithmic slope at these
probes. The separate deuteron calculation extends the chart by evaluating
the archived expansion in logarithmic scale. For the negative-axis
candidate the deuteron constraint requires \(x_z\gtrsim1832\) bohr.
An electron–deuteron coalescence would instead give
\(q_{D,z}=c_D(1-m_e/M_T)R\ge0\). The finite-basis ground-state
deuteron contribution is of order \(10^{-3365}\,\mathrm{bohr}^{-3}\).
In the tested neighborhood, the coefficientwise bounds on the
largest second-derivative terms are below
\(2.40\times10^{-3276}\,\mathrm{bohr}^{-5}\).
These bounds are for the archived expansion in this chart. A
regular-Hessian saddle classification does not apply to the computed
logarithmic field.
[Species and pair contributions to the transverse cusp](../rfwb-hdp-pair-check/build/spacetime_basin_balance/hdp-body-conditioned-cusp.json)
· [Log-scale deuteron tail and finite-basis bounds](../rfwb-hdp-deuteron-tail/build/hdp_deuteron_tail/hdp-deuteron-tail.json)

The cusp-split finite-basis \(J=0\) trace puts the HD⁺ axial
intersection at \(-0.3336088343\) bohr in the directed internal-COM
chart, compared with the exchange plane \(z=0\) for H₂⁺. At
\(\rho=10^{-3}\) bohr the HD⁺ surface bends another
\(-4.65\times10^{-7}\) bohr. The order-24 gradient evaluated on
the order-20 graph leaves a normalized normal derivative of
\(4.35\times10^{-7}\) at that radius. At \(\rho=0.12\) bohr the
surface has bent \(-1.1461\times10^{-4}\) bohr and the corresponding
normalized derivative is \(1.47\times10^{-10}\). The residual
at the inner start \(2\times10^{-7}\) bohr is
\(2.73\times10^{-4}\), where the gradient norm is small.

In the same bounded radial patch the archived-state HD⁺ proton has
outward axial traction \(-3.069\times10^{-13}\) atomic units. The
two tested integration orders differ by \(8.3\times10^{-22}\).
The H₂⁺ values from the \(N=36\) archive are about
\(-1.010\times10^{-15}\) per proton on the matching radial patch.
These are boundary integrals for the saved states. A quantitative
isotope comparison requires the rare-configuration basis checks
and the HD⁺ volume balance. The deuteron integral is clipped in
the finite chart, with its tail discussed above.
[Cusp-split local HD⁺ trace](build/flagship-moving-atom/hdp-directed-graph/j0-order16.json)
· [Refined tracer through 0.12 bohr](build/flagship-moving-atom/hdp-directed-graph/j0-order20-wide.json)
· [Matched local surface traction](build/flagship-moving-atom/directed-plane/h2-hd-local-traction.json)

The first regional ledger uses the upper side of the traced surface
through the nuclear coordinate support of its finite chart. The
pair-aligned Coulomb quadrature and the prolate volume quadrature
give an H probability of \(6.5593\times10^{-14}\), with a relative
difference of \(2.31\times10^{-9}\) between charts at order 8.
The direct order-12 surface traction is
\(-3.06925\times10^{-13}\) atomic units. The raw H residual is
\(+3.24\times10^{-11}\) before including the two basis-defect terms
and \(+1.76\times10^{-13}\) after their independent evaluation.
The corresponding residual for D with the basis-defect terms is
\(-3.02\times10^{-8}\) at order 8. The chart tails and the physical
short-range wavefunctions still require refinement.
[Stationary regional balance pilot](build/flagship-moving-atom/directed-plane/hd-j0-regional-ledger-pilot.json)

An integration-by-parts calculation evaluates the orientation
source with first derivatives in pair-aligned coordinates. If
\(B_i{}^B=G^{AB}\partial_A e_i\), the second-derivative term is
\(-\tfrac14\int_\Omega B_i{}^B\partial_B(D_i\rho)\).
Integrating with \(u=B_i{}^B\) and \(dv=\partial_B(D_i\rho)\,dX\)
gives outward flux \(-\tfrac14\int_{\partial\Omega}
n_B B_i{}^B D_i\rho\) and the volume term
\(+\tfrac14\int_\Omega (\partial_B B_i{}^B)D_i\rho\).
Here \(\partial_B B_i{}^B=-2(m_H^{-1}+m_D^{-1})e_i/R^2\).
The H orientation term from the independent order-8 routes
differs by \(2.60\times10^{-21}\) atomic units. Using order 12
for the pair-aligned force and weak orientation terms, the raw
physical residual for D is \(-4.03\times10^{-11}\) atomic units.
The directly computed basis-defect term for D still changes
with quadrature, and the ledger keeps that residual separately.
[Regional balance with the independent orientation route](build/flagship-moving-atom/directed-plane/hd-j0-regional-ledger.json)

### Matched-domain check of the HD⁺ rare configurations

Use (mathbf R=mathbf u-mathbf v), from H toward D, and
(mathbf x=c_Dmathbf u+c_Hmathbf v) for the electron relative to the
nuclear center of mass, with (c_H=m_D/(m_H+m_D)) and
(c_D=m_H/(m_H+m_D)). Then (q_{H,z}=A x_z-c_H R)
and (q_{D,z}=A x_z+c_D R), where (A=-m_e/(m_e+m_H+m_D)).
On (F=q_z-h(q_perp)=0) the polar chart takes
(r=|mathbf x|), (chi=x_z/r), and
[
 R=rac{h(|A|rsqrt{1-chi^2})-Archi}{B},
 qquad B=-c_H	ext{ for H},quad B=c_D	ext{ for D}.
]
The (delta(F)) integral over (R) gives (1/|B|)
and leaves the angle-integrated measure (4r^2R^2,dr,dchi/|B|).
The independent cylindrical chart uses
(4x_perp R^2,dx_perp,dx_z/|B|).
The HD⁺ H face samples (0.49785le Rle0.50314) bohr on the
9.5-bohr spectator sphere. The formal D solutions all have negative
(R) there. On the same sphere the H₂⁺ plane samples
(0le Rle0.0051724) bohr.

A finite difference of the defining function in the original internal
vectors found a radial sign error in the old curved-surface conormal.
In the meridian with (u_perp>0), (q_x=Au_perp<0). Therefore
(d q_perp=-d q_x+h,d e_{R,x}), where (d e_{R,x}=(du_x-dv_x)/R)
on the meridian. Substitution into (dF=d(qcdot e_R)-h',d q_perp)
gives (+h'operatorname{coeff}) for the transverse fixed-axis
part and ((Au_perp-h'h)/R) for the orientation part. The
analytic conormal differs from the finite difference by
(8.1	imes10^{-12}) in the tested sample. The old surface and
orientation boundary artifacts record the earlier conormal.
[Corrected archived-state surface](build/flagship-moving-atom/directed-plane/hd-j0-surface-squared-signed.json) ·
[Corrected weak orientation](build/flagship-moving-atom/directed-plane/hd-j0-orientation-weak-signed.json) ·
[Corrected regional ledger](build/flagship-moving-atom/directed-plane/hd-j0-regional-ledger-signed.json)

All three split local solutions give negative H traction at matching
radii (0.70,0.85,1.00) bohr, with values
((-5.146	imes10^{-21},-8.928	imes10^{-23},-1.134	imes10^{-22}))
a.u. The order-8 and order-12 integrations agree within (9	imes10^{-14})
relatively for each patch. At (R_{
m match}=1.00) bohr,
the polar and cylindrical regular contractions agree within
(8.6	imes10^{-11}) relatively at order 12. The associated numerical
join term adds (6.7	imes10^{-7}) of the regular magnitude.
On the same spectator sphere the original perimetric state gives
(-3.0693	imes10^{-13}) a.u. The resulting spread is dominated by
the short-range wavefunction. Extending the match to 1.12 and 1.25 bohr
gives ((-1.08557,-1.01181)	imes10^{-22}) a.u. The magnitudes of the
three outermost calculations span (12.1%) relative to the smallest.
Their outer radial derivative mismatches are (0.861%,0.578%,1.060%),
respectively, so that diagnostic alone does not control traction.
Increasing the local electron degree from 6 to 8 at the 1.00-bohr match
changes the signed traction by \(0.00148\%\). The curved-surface
magnitude remains provisional.
[Degree-8 HD⁺ control](build/flagship-moving-atom/directed-plane/hd-weak-graph-traction-100-p8.json) ·
[Match 1.12](build/flagship-moving-atom/directed-plane/hd-weak-graph-traction-112.json) ·
[Match 1.25](build/flagship-moving-atom/directed-plane/hd-weak-graph-traction-125.json)

[Match 0.70](build/flagship-moving-atom/directed-plane/hd-weak-graph-traction-070.json) ·
[Match 0.85](build/flagship-moving-atom/directed-plane/hd-weak-graph-traction-085.json) ·
[Two charts at match 1.00](build/flagship-moving-atom/directed-plane/hd-weak-graph-traction-two-charts.json) ·
[Outer state on the same sphere](build/flagship-moving-atom/directed-plane/hd-perimetric-graph-traction-same-sphere.json) ·
[Isotope teaching plate](build/flagship-moving-atom/visuals/isotope-wall-support.pdf)

### Separate the boundary data from the inner radial calculation

Recompute the unprojected HD⁺ ground state at the production masses
with perimetric cutoffs \((N,N_x)=(42,17),(48,20),(54,20)\). Align the
phase on \(R=2\) bohr. The \(N=36\) to \(N=54\) energy difference is
\(3.72\times10^{-12}\) hartree. The electronic shell norm of the
wavefunction on \(R=0.50\) bohr, near the proton crossing, falls from
\(5.199\times10^{-7}\) to \(1.966\times10^{-10}\), a factor of 2645.
The signed overlap with the original shell there is negative.
A separate extended-precision Sturmian recurrence and sum reproduce
the samples of each expansion. For the \(N=54\) probes at \(R=0.50\)
bohr the largest difference from float64 is \(4.69\times10^{-7}\)
relative. Resolving the nuclear tail therefore requires an independent
inner calculation even when the energy is accurate.
[Shell comparison](build/flagship-moving-atom/directed-plane/hd-shared-shell-amplitudes.json) ·
[Precision control](build/flagship-moving-atom/directed-plane/hd-shell-precision-control.json) ·
[Teaching figure](build/flagship-moving-atom/visuals/hd-tail-amplitudes.pdf)

Hold the traced \(N=36\) graph fixed and use the \(N=54\) wavefunction
and energy as the patch's outer data. The state and graph hashes are
recorded separately. At matches \(1.00,1.12,1.25\) bohr the tractions
are \((-1.13220,-1.08621,-1.01166)\times10^{-22}\) a.u., changing by
at most \(0.17\%\) from the corresponding \(N=36\) matched results.
The three matched values still span \(11.9\%\) relative to the smallest
magnitude. The improvement in the outer basis cannot account for
that spread. This test holds the graph fixed and leaves the change in
the graph under basis refinement to a separate calculation.
[Match 1.00](build/flagship-moving-atom/directed-plane/hd-weak-graph-N54-match100.json) ·
[Match 1.12](build/flagship-moving-atom/directed-plane/hd-weak-graph-N54-match112.json) ·
[Match 1.25](build/flagship-moving-atom/directed-plane/hd-weak-graph-N54-match125.json)

A second radial trial space uses
\(h_d=h_0\exp[-d(R^2-R_{\rm match}^2)]\),
\(h_0=R\,{}_0F_1(2;2\mu_{HD}R)\). The factor is one at the match
and has zero logarithmic derivative at contact. It therefore preserves
the physical boundary trace and the nuclear cusp. To factor the weak
radial gradient, expand
\[
 (h_d f)'(h_d v)' = h_d^2 f'v' + h_d h_d'(fv)' +(h_d')^2 fv .
\]
With \(U=h_d h_d'\) and \(dV=(fv)'\,dR\), integrate the middle term to obtain
\([h_dh_d'fv]_0^{R_{\rm match}}-\int[(h_d')^2+h_d h_d'']fv\,dR\).
Regularity at contact and the zero test trace at the match kill the endpoint term.
The retained smooth potential is
\[
 \frac{1}{R}-\frac{h_d''}{2\mu_{HD}h_d}
 =\frac{3d+2dR\,g_0'/g_0-2d^2R^2}{\mu_{HD}},
 \qquad g_0={}_0F_1(2;2\mu_{HD}R).
\]
The expression was checked against the reconstructed factor derivatives
to \(5.0\times10^{-14}\) absolute at six radii. At the same polynomial
orders and \(N=54\) exterior, \(d=20\,a_0^{-2}\) reduces the endpoint
match spread from \(11.9\%\) to \(2.65\%\). The two endpoint estimates
are \((-1.09265,-1.06449)\times10^{-22}\) a.u. on the fixed IAS
and 9.5-bohr spectator sphere. This is still a sensitivity test.
[Factored match 1.00](build/flagship-moving-atom/directed-plane/hd-weak-graph-N54-d20-match100.json) ·
[Factored match 1.25](build/flagship-moving-atom/directed-plane/hd-weak-graph-N54-d20-match125.json)

Increase the nuclear polynomial degree from 7 to 8 and the panel count
from 29 to 35 while retaining \(d=20\,a_0^{-2}\). The two tractions
are \((-1.092343,-1.064462)\times10^{-22}\) a.u., a \(2.62\%\) spread.
The changes at each fixed match are \(0.0281\%\) and \(0.00246\%\),
respectively. At order 12 the two ratios of traction to integrated
surface density are \(-0.02358423\) and \(-0.02358492\) in atomic
units, with a relative difference of \(0.0029\%\). The ratios diagnose
the local stress while the surface-density integral retains the
absolute population sensitivity. The diagnostic uses both terms of
the actual stress and keeps the finite-element interface contribution.
[Refined match 1.00](build/flagship-moving-atom/directed-plane/hd-weak-graph-defect-N54-d20-Rp8-match100.json) ·
[Refined match 1.25](build/flagship-moving-atom/directed-plane/hd-weak-graph-defect-N54-d20-Rp8-match125.json)

On common shells from \(0.48\) to \(0.52\) bohr, normalizing each
wavefunction to its own shell norm leaves an \(L^2\) shape difference below
\(7\times10^{-9}\). The ratio of the raw norms is \(0.9871414\) over
those shells and \(0.9871437\) at \(R=1.00\) bohr. Squaring the norm
ratio at \(R=1.00\) predicts the actual traction ratio within
\(2.43\times10^{-5}\) relative. The absolute amplitude discrepancy is
already present in the overlap between the two radial patches.
[Common-shell overlap](build/flagship-moving-atom/directed-plane/hd-inner-patch-shell-overlap.json)

The matched 13-channel calculations at \(R_{\rm match}=1.00,1.25\)
bohr give \((-1.10367,-1.09372)\times10^{-22}\) a.u. at degree 7
on the \(N=36\) traced surface. The magnitude spread is \(0.911\%\),
down from \(2.62\%\) in the finer radial, 9-channel comparison.
Tracing the IAS independently with the \(N=54\) perimetric state
shifts the axial intersection by \(-7.33\times10^{-7}\) bohr. On
that retraced surface the same patches give
\((-1.10377,-1.09382)\times10^{-22}\) a.u., a relative change of
\(0.0091\%\) or less for each state over the same 9.5-bohr spectator
sphere. This comparison tests sensitivity to the traced geometry;
self-consistent reconstruction of the surface from the composite
inner and outer wavefunction remains a separate test.
[Thirteen-channel match 1.00](build/flagship-moving-atom/directed-plane/hd-weak-graph-defect-N54-d20-a13-match100.json) ·
[Match 1.25](build/flagship-moving-atom/directed-plane/hd-weak-graph-defect-N54-d20-a13-match125.json) ·
[Retraced meridian](build/flagship-moving-atom/hdp-directed-graph/j0-N54-order20-local.json) ·
[Retraced match 1.00](build/flagship-moving-atom/directed-plane/hd-weak-graph-N54-retraced-a13-match100.json) ·
[Retraced match 1.25](build/flagship-moving-atom/directed-plane/hd-weak-graph-N54-retraced-a13-match125.json)

For both 13-channel inner patches, form the composite with the \(N=54\)
outer state, matching their phases. Use a quintic splice over the final
\(0.12\) bohr before each matching radius and over spectator radii
\(9.5\) to \(10.0\) bohr. The audited \(0.0018\)-bohr surface patch
contains the entire 9.5-bohr spectator sphere. Root the composite axis and
evaluate its direct gradients at nine common radii on the inherited
\(N=54\) meridian, including after recentering at the new root.
The new axial shifts are \(-1.92\times10^{-11}\) and \(+9.91\times10^{-8}\)
bohr for the two matches at order 20. The recentered relative normal
derivative is at most \(3.1\times10^{-8}\) at order 20 and
\(5.13\times10^{-6}\) at the independent order-24 check. This tests the
recentered shape at the sampled radii.
[Composite audit at match 1.00](build/flagship-moving-atom/hdp-directed-graph/j0-composite-geometry-audit-match100.json) ·
[Composite audit at match 1.25](build/flagship-moving-atom/hdp-directed-graph/j0-composite-geometry-audit-match125.json)

Solve the 42-panel linearized meridian correction from the composite
gradient at order 24 and check the resulting spline with direct order-28
gradients at ten off-knot radii. The maximum sampled normalized normal
derivatives are \(6.247\times10^{-8}\) and \(6.249\times10^{-8}\) for
matching radii 1.00 and 1.25 bohr. The targeted order-12 axial proton
tractions are \((-1.103774,-1.093800)\times10^{-22}\) a.u. on the same
9.5-bohr spectator sphere. The two coarea quadratures agree to about
\(5.9\times10^{-10}\) relative within each state. The traction spread
between the states is about \(0.91\%\).
[Corrected graphs, match 1.00](build/flagship-moving-atom/hdp-directed-graph/j0-composite-corrected-match100.json) ·
[Match 1.25](build/flagship-moving-atom/hdp-directed-graph/j0-composite-corrected-match125.json) ·
[Tractions, match 1.00](build/flagship-moving-atom/directed-plane/hd-weak-graph-composite-a13-match100.json) ·
[Match 1.25](build/flagship-moving-atom/directed-plane/hd-weak-graph-composite-a13-match125.json)

On the retained proton side, integrate the electron–proton and
internuclear forces and the rotating-axis source, including its IAS and
outer-sphere boundary terms. Add the directly integrated axial traction
on the outer sphere. The stationary cap has zero time derivative. With
order-10 volume quadrature the raw signed remainders are
\(-3.37\times10^{-26}\) and \(-8.58\times10^{-27}\) a.u., or
\(0.031\%\) and \(0.0078\%\) of the respective IAS traction magnitudes.
The geometric support of this bounded IAS eliminates the deuteron IAS
term on this sphere. The deuteron balance below includes both artificial
cutoff faces.
[Proton balances, match 1.00](build/flagship-moving-atom/directed-plane/hd-composite-H-balance-a13-match100.json) ·
[Match 1.25](build/flagship-moving-atom/directed-plane/hd-composite-H-balance-a13-match125.json) ·
[Jacobi spectator check](build/flagship-moving-atom/directed-plane/hd-composite-H-balance-a13-spectator-match100.json)

At match 1.00 and order 8, the independent Jacobi spectator integration
changes the proton population by \(6.45\times10^{-7}\) and the
internuclear force by \(6.19\times10^{-7}\), each relative to its
pair-centered value.

The legacy Sturmian evaluator truncates the Laguerre argument at 140.
Individual basis functions can retain amplitude beyond that argument.
The unclipped recurrence agrees with the SciPy polynomial evaluation to
\(5.0\times10^{-14}\) in absolute value over the sampled interval. At
the ten held-out radii, the largest change from the unclipped evaluation
in the normalized order-28 surface residual is \(2.72\times10^{-12}\).
[Composite jet and surface checks](build/flagship-moving-atom/directed-plane/hd-composite-laguerre-jet-check-match100.json)

The separation tail of the \(N=54\) exterior state can be integrated over
the whole spectator space. Let \(x=r_H+r_D-R\), \(y=R(1+\eta)\),
\(z=R(1-\eta)\), and \(w=2\beta(R-R_0)\), where
\(\eta=(r_H-r_D)/R\). After extracting the squared exponential, the
measure \(4R^2r_Hr_D\,dR\,d[(r_H+r_D)/2] \,d\eta\) leaves a
polynomial. Gauss–Laguerre in \(\alpha x,w\) and Gauss–Legendre in
\(\eta\) integrate this polynomial. The population past \(R_0=12\)
bohr is \(7.12\times10^{-21}\), and the internuclear force tail is
bounded by that population divided by \(R_0^2\), or
\(4.95\times10^{-23}\) a.u. Applying the three-dimensional Hardy
inequality at fixed \(R\) about the deuteron gives an integrated
electron–deuteron force bound of \(8.96\times10^{-19}\) a.u. These
bounds apply to the archived finite expansion. The calculation treats
the 9.5-bohr spectator sphere as a separate boundary.
[Separation-tail quadratures](build/flagship-moving-atom/directed-plane/hd-perimetric-separation-tail-N54.json)

For the stationary deuteron, the whole retained spectator sphere lies on
the positive side of the IAS over the declared separation range. The
vertical nuclear-separation face has no transverse normal. On the
spectator sphere the orientation part of the transverse conormal is
proportional to \(c_D/m_H-c_H/m_D=0\), with
\(c_D=m_H/(m_H+m_D)\) and \(c_H=m_D/(m_H+m_D)\). The mechanical
traction on the spectator sphere survives. With separation cutoff at
12 bohr and the unclipped outer state, the order-8 match-1.00 calculation
gives electronic and internuclear forces of \(-0.24484090901\) and
\(+0.24484263676\) a.u. The body-axis source is about
\(-1.728464\times10^{-6}\) a.u. and the outer-sphere traction is
\(-7.185217\times10^{-10}\) a.u. Its raw remainder is
\(+1.47\times10^{-12}\) a.u. The order-8 match-1.25 pilot retains
a remainder of \(+2.81\times10^{-9}\) a.u. under legacy clipping.
Raising the rule to order 16 changes the match-1.00 unclipped remainder
to \(+5.84\times10^{-13}\) a.u. Under the same legacy evaluator, the
order-12 remainder is \(+5.86\times10^{-13}\) a.u. at either separation
cutoff (12 or 14 bohr) for match 1.00. It is \(+2.81\times10^{-9}\)
a.u. for match 1.25 at 12 bohr. The observed remainder is sensitive to
the matched wavefunction after quadrature and cutoff refinement.
[Unclipped deuteron balance, match 1.00](build/flagship-moving-atom/directed-plane/hd-composite-D-balance-unclipped-a13-match100-R12.json) ·
[Clipped comparison, match 1.25](build/flagship-moving-atom/directed-plane/hd-composite-D-balance-a13-match125-R12.json)

A direct difference on the shared short-range domain gives
\(+2.8059590\times10^{-9}\) a.u. at order 9, matching the difference
of the original full-domain ledgers within \(3\times10^{-17}\) a.u.
The wider splice at \(1.13\le R\le1.25\) bohr accounts for about
75% of the difference. The two wavefunctions share the exterior beyond
that splice. The independent weak-equation diagnostic separates the
regular and interface contributions. At order 10 it gives a change of
\(+2.396\times10^{-9}\) a.u., leaving \(4.10\times10^{-10}\) a.u. against
the directly integrated force-balance change. An alternate angular rule
uses the electron–nucleus distance \(d\) within each hemisphere adjacent
to its nucleus. With electron radius \(r\) and nuclear displacement \(a\),
the magnitude of the direction-cosine measure is \(d\,dd/(ra)\), which
cancels the angular Coulomb pole at coalescence. In this chart orders 7
and 10 give \(+2.8105717\times10^{-9}\) and \(+2.8070922\times10^{-9}\)
a.u. The order-10 result differs from the direct force-balance change by
\(1.13\times10^{-12}\) a.u., within the observed \(3.48\times10^{-12}\)
order-7 to order-10 shift. The source estimate refers to the two
stationary composite wavefunctions and their shared exterior.
[Localized raw balance difference](build/flagship-moving-atom/directed-plane/hd-composite-D-splice-delta-match125-100.json) ·
[Direction-cosine rule](build/flagship-moving-atom/directed-plane/hd-composite-D-splice-defect-match125-100.json) ·
[Focus-distance rule](build/flagship-moving-atom/directed-plane/hd-composite-D-splice-defect-match125-100-focus.json)

The coherent HD⁺ \(J=0/J=1,M=0\) wavepacket displaces the surface's
axial intersection. For equal amplitudes let
\(\Gamma_\varphi=\Gamma_{00}+\Gamma_{11}+2\cos\varphi\,\Gamma_{01}\).
The common factor from orientation conditioning cancels in the
root condition and its phase derivative. Differentiating
\(\partial_z\Gamma_\varphi(0,z_*)=0\) gives
\[
 \frac{d z_*}{dt} =
 (E_1-E_0)\,
 \frac{2\sin\varphi\,\partial_z\Gamma_{01}}
      {\partial_z^2\Gamma_\varphi}.
\]
The second axial derivative retains the contact terms from
\(d^2|u_z|/dz^2\) and \(d^2|v_z|/dz^2\) in the pair radii. At
\(\varphi=\pi/2\), order 20 gives \(z_*=-0.3338541720\) bohr and
axis speed \(-1.38856\times10^{-8}\) bohr per atomic time.
Phase-differenced roots agree with the analytic phase derivative
to \(1.58\times10^{-10}\) bohr per radian at the smaller phase step.
The traced meridian extends to \(\rho=0.12\) bohr. At that radius,
order 16 gives a surface speed of \(-1.43902\times10^{-8}\) bohr per atomic
time, differing from order 12 by \(1.96\times10^{-13}\) in the same
units. Retracing the surfaces at two displaced phases checks the
analytic meridian tangent to a maximum relative difference of
\(6.68\times10^{-4}\) at the archived radii. This checks the surface motion
for the finite-basis state used in the trace. The probability balance
still requires the independent cap change, relative current and
orientation source.
[Analytic axial surface speed and independent phase checks](build/flagship-moving-atom/hdp-directed-graph/hd-rotational-axis-motion.json)
· [Order-16 meridian](build/flagship-moving-atom/hdp-directed-graph/hd-rotational-meridian-order16.json)
· [Phase-offset trace check](build/flagship-moving-atom/hdp-directed-graph/hd-rotational-meridian-phase-check.json)

The same rotational packet now has a local probability check in the
fixed-orientation charts. Let \(u=\mathbf r_e-\mathbf r_H\),
\(v=\mathbf r_e-\mathbf r_D\), \(\mathbf e=(u-v)/R\), and
\(q=b_u u+b_v v\) for the selected species. The configuration-space
current induces
\[
 j_q=b_u j_u+b_v j_v,\qquad j_R=\mathbf e\cdot(j_u-j_v),
 \qquad j_{\mathbf e}=\frac{(I-\mathbf e\mathbf e^T)(j_u-j_v)}{R}.
\]
The volume factor is \(R^2/|b_u+b_v|^3\).
The divergence at a fixed orientation includes the source of
probability from its neighboring orientations. Crossing the radial
coordinate contributes \(R^{-2}\partial_R(R^2 j_R)\).
At \(\varphi=\pi/2\), if \(W_i=(H-E_i)f_i\) for the archived real
eigenvectors, the local continuity source is \(f_0W_1-f_1W_0\).
Five-point differences of all three currents yield a largest absolute
residual of \(9.81\times10^{-12}\) across three configurations for each
species, or at most \(7.61\times10^{-6}\) relative to the largest term
at each sample. The checks are local and off contact. The regional
calculation will integrate the orientation term alongside the
independently measured cap change and moving-face relative flux.
[HD⁺ probability transport check](build/flagship-moving-atom/hdp-directed-graph/hd-rotational-local-probability.json)

The first regional pilot integrates the cap rate, moving IAS, four
other types of chart face, orientation divergence, and basis defect
for each species. The integration uses a finite spectator cylinder
and explicit lower and upper \(R\) faces. Converting the orientation
derivative from fixed spectator position to fixed species position
changes both the bulk orientation term and the transverse face
currents. The pilot retains both ledgers. At order 3 the residuals in
the fixed-species chart are \(2.35\times10^{-10}\) for the electron,
\(5.99\times10^{-16}\) for the proton and \(2.12\times10^{-9}\) for
the deuteron, in probability per steradian per atomic time. In the
proton channel the residual is comparable to its small flux terms.
This first calculation uses the differential cap rate. Refinement
and direct differences of independently traced cap populations are
required for the regional benchmark.
[Finite moving-region pilot](build/flagship-moving-atom/hdp-directed-graph/hd-regional-probability-pilot.json)

For the electron patch at order 5, independently tracing the two
surfaces at \(\varphi=\pi/2\pm0.002\) and integrating the densities
on their respective domains gives a cap rate of
\(-2.50703806\times10^{-7}\) probability per steradian per atomic
time. The differential cap formula gives
\(-2.50703973\times10^{-7}\) in the same units. Using the
time-differenced cap with the central face and orientation fluxes
leaves a raw residual of \(-1.57\times10^{-10}\). These data are for a
bounded point-Coulomb patch and the finite-basis rotational packet.
[Phase-displaced surfaces](build/flagship-moving-atom/hdp-directed-graph/hd-rotational-phase-caps-order16.json)
· [Direct cap and current ledger](build/flagship-moving-atom/hdp-directed-graph/hd-regional-probability-cap-refinement.json)

For the nuclear sectors, the same independently traced caps give
order-7 fixed-species raw residuals of \(+6.53\times10^{-17}\) for H
and \(+7.69\times10^{-11}\) for D in probability per steradian per atomic
time. The fixed-spectator and fixed-species proton residuals still differ
by \(5.36\times10^{-17}\) on this rule. The stationary composite and
the finite-basis rotational packet use different state archives. The
rotational result requires its own crossover and source checks.
[Moving proton caps](build/flagship-moving-atom/hdp-directed-graph/hd-regional-probability-caps-proton_H.json) ·
[Moving deuteron caps](build/flagship-moving-atom/hdp-directed-graph/hd-regional-probability-caps-deuteron_D.json)

If the measured field has a differentiable remainder and the leading
form \(\Gamma=F(z)+A(z)\rho^2\log(\rho/\ell)+B(z)\rho^2+o(\rho^2)\),
with \(F'(z_*)=0\), \(F''(z_*)>0\), and \(A(z_*)>0\), an infinite
transverse curvature is compatible with a local zero-flux graph. Insert
\(h=z_*+k\rho^2+o(\rho^2)\) into
\(\Gamma_z-h'\Gamma_\rho=0\). The coefficient of
\(\rho^2\log(\rho/\ell)\) is \(A'(z_*)-4kA(z_*)\), so a candidate
branch has \(k=A'(z_*)/[4A(z_*)]\). To see why the bounded branch is
selected, set \(s=-\log(\rho/\ell)\), \(y=h-z_*\). The leading
homogeneous equation is \(dy/ds=\lambda y/s\) with
\(\lambda=F''(z_*)/[2A(z_*)]>0\). Its solution is \(C s^\lambda\).
Thus the leading unbounded homogeneous contribution must have \(C=0\).
The explicit manufactured-field check permits a log singularity and has
an exact quadratic zero-flux surface. Applying this branch condition to HD⁺
requires measuring the leading coefficient by species and controlling the
remainder.
[Exact conditional cusp integral and manufactured zero-flux surface](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/conditioned_cusp_wall_exact.json)

The first finite-radius correction comes from writing
\(h-z_*=\rho^2 u(s)\), so \(dh/d\rho=\rho(2u-du/ds)\). In the truncated
logarithmic profile, divide the normal derivative by \(\rho^2\). The terms
that persist at large \(s\) are
\[
 F''u-A's+B'-(2u-u')(-2As+A+2B),
\]
with the field coefficients evaluated at \(z_*\) and \(u'=du/ds\). Put
\(u=k+c/s\). The term proportional to \(s\) gives the same \(k\) as above.
The constant term is \(F''k+B'+4Ac-2k(A+2B)\). Setting it to zero gives
\[
 c=\frac{2k(A+2B)-F''k-B'}{4A}.
\]
For the truncated profile the remaining divided normal residual at order
\(1/s\) is \((F''-4B)c/s\). A fit of \(\Gamma_\rho/\rho\) against \(s\)
gives the slope \(-2A\) and intercept \(A+2B\). This supplies a finite-radius
initial condition once the derivatives with respect to \(z\) and the
neglected terms are resolved.
[Exact inverse-log correction and residual check](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/conditioned_cusp_wall_inverse_log_exact.json)

The order-20 finite-basis HD⁺ calculation now checks the
near-axis graph with independently traced seeds through
\(\rho=2\times10^{-5}\) bohr. For \(J=0\), the traced
\((z-z_*)/\rho^2=-11.2449\ \mathrm{bohr}^{-1}\) is within
\(0.94\%\) of the local coefficient \(-11.1405\ \mathrm{bohr}^{-1}\).
The coherent \(\varphi=\pi/2\) trace instead gives
\(-7.3731\ \mathrm{bohr}^{-1}\) at this radius, while its
finite-basis local coefficient is
\(+9.4193\ \mathrm{bohr}^{-1}\). Small sampled zero-flux
residuals apply to the traced curves, while the coherent
branch coefficient is unresolved. The exact-Coulomb cusp
comparator uses archived contact amplitudes and changes the
predicted coherent coefficient's sign.
[Full-jet cusp and traced seeds](../rfwb-hdp-pair-check/build/spacetime_basin_balance/hdp-body-conditioned-cusp.json)

An independent first-jet implementation agrees with the full-jet
gradient samples to \(5.1\times10^{-19}\ \mathrm{bohr}^{-4}\).
For \(\rho\le10^{-6}\) bohr its fitted logarithmic slopes are
within \(0.23\%\), \(0.95\%\), and \(0.73\%\) of the analytic
contact slopes for \(J=0\), \(J=1\), and the coherent state,
respectively. For the coherent state the first inverse-log term
changes the predicted \((z-z_*)/\rho^2\) at
\(\rho=2\times10^{-5}\) bohr from \(+9.4193\) to
\(-5.79\ \mathrm{bohr}^{-1}\). The traced value is
\(-7.3731\ \mathrm{bohr}^{-1}\). This recovers the sign but
leaves about \(1.58\ \mathrm{bohr}^{-1}\) between the
asymptotic approximation and the traced graph.
[Order-12 inner log window](../rfwb-hdp-pair-check/build/spacetime_basin_balance/hdp-body-conditioned-cusp-firstjet-inner-L12.json)
· [Order-20 inner log window](../rfwb-hdp-pair-check/build/spacetime_basin_balance/hdp-body-conditioned-cusp-firstjet-inner-L20.json)

An existence and uniqueness condition makes the limiting trace
well-posed. In a neighborhood of \(z_*\), assume \(F\) is three times and
\(A,B\) twice continuously differentiable. Write the remainder as \(R\)
and require \(R_z,R_{zz}=o(\rho^2)\) and \(R_\rho,R_{\rho z}=o(\rho)\)
uniformly there. Put \(y=h-z_*\) and \(\rho=\ell e^{-s}\). The graph equation
then gives
\[
 \frac{dy}{ds}=
 \frac{F'(z_*+y)-\rho^2 s A'(z_*+y)+\rho^2B'(z_*+y)+R_z}
 {2s A(z_*+y)-A(z_*+y)-2B(z_*+y)-R_\rho/\rho}
 =\frac{\lambda}{s} y+f(s,y).
\]
The denominator is positive at sufficiently large \(s\) for small \(y\).
The uniform remainder estimates give \(|f(s,0)|\le C\rho^2\) and
\(|\partial_y f(s,y)|\le C(s^{-2}+|y|/s+\rho^2)\). Multiply by
\(s^{-\lambda}\), use the product rule, and integrate from \(s\) to
infinity to obtain the bounded-branch equation
\[
 y(s)=-\int_s^\infty(s/\tau)^\lambda f(\tau,y(\tau))\,d\tau.
\]
On a ball with \(\sup_{s\ge S}|y(s)|/\rho(s)^2\) bounded, use
\((s/\tau)^\lambda\le1\) and
\(\int_s^\infty\rho(\tau)^2d\tau=\rho(s)^2/2\). The integral maps the
ball to itself for a sufficiently large radius, and its derivative bound
makes it a contraction when \(S\) is sufficiently large. For uniqueness
among all branches approaching \(z_*\), the difference of any two
solutions obeys a linear equation with coefficient
\(\lambda/s+\partial_y f\) averaged between them. This is at least
\(\lambda/(2s)\) at sufficiently large \(s\). A nonzero difference would
then grow at least as \(s^{\lambda/2}\), so two such branches coincide.
The uniform remainder bounds are additional data requirements for
application to HD⁺.

The three-body states also give a moving half-space whose position is set
by the mass-weighted field itself. Let \(N_+(s,t)=\int_{z>s}\Gamma_{MC}\,d^3r\)
and choose \(s(t)\) so that \(N_+\) is half the full field integral. The
derivative with respect to \(s\) is minus the plane integral of
\(\Gamma_{MC}\). The fixed-plane time derivative is the mass-weighted
species current into the half-space. Differentiating the selected value
gives the plane speed as that current divided by its surface density
integral. The order-128 calculation gives \(s=\pm0.0089314993\) bohr at
phase offsets \(\pm0.05\). It resolves the total field median from the
electron median, which is \(\pm0.0089217274\) bohr, and tests the individual
species contributions to the current and sweep. At those offsets the
weighted moving current and the independently differenced cap rate agree
within \(1.5\times10^{-10}\) atomic units. This region uses a median
population criterion. A zero-flux \(\Gamma_{MC}\) interatomic surface is a
separate geometric calculation.
[Three-body mass-weighted moving-region transport](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/gamma-mc-hdp-moving-region.json)

### Axial nuclear momentum on the moving HD⁺ patch

Use the bounded rotational packet, outward convention, and axial
laboratory direction. In the \((u,v)\) Cartesian chart, let \(D=-\partial_{u_z}\)
for H or \(D=-\partial_{v_z}\) for D, and let \(G\) be the inverse-mass
metric. Define \(W=(H-i\partial_t)\psi\), the basis defect of the packet.
With \(g=\operatorname{Im}(\psi^*D\psi)\), the mechanical flux is
\[
 T=\tfrac12\operatorname{Re}\{(D\psi)^*G\nabla\psi-\psi^*G\nabla D\psi\}.
\]
Taking its divergence, the terms involving \(\nabla D\psi\) and
\(G\nabla\psi\) cancel in the real part because \(G\) is real and
symmetric. The two surviving Laplacian terms cancel the kinetic terms
from \(\partial_t g\). The potential leaves \(-|\psi|^2DV\) and the
equation defect leaves \(\operatorname{Re}(\psi^*DW-W^*D\psi)\).
To integrate the defect, take the factor \(\psi^*\) and differentiate
the other factor \(W\) along \(D=d\cdot\nabla\), with \(d\) constant.
On a smooth bounded region \(U\), the integration by parts is
\[
 \int_U\operatorname{Re}(\psi^*DW)
 =\int_{\partial U}\operatorname{Re}(\psi^*W)d\cdot n
  -\int_U\operatorname{Re}((D\psi)^*W).
\]
Thus the volume source is \(-2\operatorname{Re}(W^*D\psi)\) and the
flux is \(T-\operatorname{Re}(\psi^*W)d\). In the fixed-orientation
chart also retain the orientation divergence of this corrected flux.
For the moving graph \(q_z=h\), use the outward relative flux with
the \(+g\,\partial_t h\) contribution in the graph measure. The
independent cap rate comes from direct integrations on the two
phase-displaced surfaces and is compared with the analytic fixed-surface
rate and sweep. The exact Wolfram moving-graph calculation checks the
strong balance, the integration by parts and the sweep sign. Separate
Cartesian and orientation-chart differentiation checks use the archived
HD⁺ state pair.
[Exact moving-graph check](build/flagship-moving-atom/hdp-directed-graph/hd-moving-momentum-control.json) ·
[Conditional chart check](build/flagship-moving-atom/hdp-directed-graph/hd-regional-momentum-chart-check.json)

Evaluate the Coulomb force a second way. At a fixed nuclear orientation
and separation, center the spectator integration on the selected nucleus.
Let \(d\) be the electron–nucleus distance and \(t\) its direction cosine.
The electron force is \(t/d^2\) along the axis and the Jacobian contributes
\(d^2\,dd\,dt\). Integrate the resulting bounded electronic force and the
internuclear term separately over the clipped chart. For D, the order-8
force is \(-2.36920\times10^{-5}\) hartree per bohr per steradian. Combining
it with the order-3 direct axial orientation derivative and the measured
caps reduces the raw residual to \(+6.66\times10^{-8}\) in the same units.
The co-rotating orientation derivative at order 3, with the order-12
independent force, leaves \(+3.27\times10^{-8}\) hartree per bohr per
steradian, about \(0.14\%\) of the net Coulomb force. The order-5 direct
orientation calculation combined with the same force leaves
\(-7.87\times10^{-9}\) in those units.
The rotational proton region still needs convergence of the integrated
basis-defect source. Its stationary short-range splice estimate uses a
different state and cannot be transferred to this packet.
[Momentum replay with independently integrated force](build/flagship-moving-atom/hdp-directed-graph/hd-regional-momentum-separate-force.json)

The enlarged \(J=1\) states are archived at orders 39, 44 and 49
with the reference state hash and original mass convention.
An off-contact probe at \(R=0.5009\) bohr and electronic cylindrical
radius \(10^{-4}\) bohr at the proton's axial coordinate gives
axial proton momentum densities \(-5.41\times10^{-12}\) on the
original state and \(+2.50\times10^{-13}\), \(-8.14\times10^{-13}\),
and \(+5.38\times10^{-14}\) after the three \(J=1\) refinements.
The \(J=0\) state is held fixed for this probe. The sign changes in
this small-amplitude region make the retraced, integrated proton
balance the relevant convergence test.
[Refined rotational state for the proton ledger](build/flagship-moving-atom/hdp-directed-graph/hdj1-N49-Nx20.npz)
· [Short-separation state probes](build/flagship-moving-atom/hdp-directed-graph/hd-proton-short-separation-state-probes.json)

The retained spectator cylinder has radius and half-height 11 bohr and
\(0.1\le R\le8\) bohr. Write \(q_{s,z}=A_s x_z+B_sR\). The least gap
\(q_{D,z}-h\) is bounded below by
\(0.1 B_D-11|A_D|-\max h>0.3652\) bohr over this cylinder and the central
graph. The D calculation therefore measures an exterior- and
orientation-bounded balance with zero IAS contribution. The H graph
intersects the cylinder only over the separation band from about
\(0.49787\) to \(0.50387\) bohr. The proton's small moving cap rate tests
that short-separation part of the rotational state directly. The two
independently traced caps have the same momentum density at each fixed
coordinate because their phase offsets are symmetric. Directly integrating
their signed geometric difference
gives \(-2.2141652\times10^{-20}\) hartree per bohr per steradian at order
12, within \(7.6\times10^{-27}\) of the analytic sweep rate at order 5.
[Direct signed cap difference](build/flagship-moving-atom/hdp-directed-graph/hd-regional-momentum-cap-slab.json)

For the proton's short-separation source, use \(q=(r_H+r_D-R)/2\) and
\(t=(r_H-r_D)/R\), with \(X=q+R/2\). At fixed \(R\), the spectator
coordinates satisfy
\[
 s^2=q(q+R)(1-t^2),\qquad z=\tfrac12(c_D-c_H)R+Xt.
\]
Differentiating gives \(s\,\partial_q s=X(1-t^2)\),
\(s\,\partial_t s=-tq(q+R)\), \(\partial_q z=t\), and
\(\partial_t z=X\). The determinant with the cylindrical factor \(s\)
is \(X^2(1-t^2)+t^2q(q+R)=r_Hr_D\). This measure cancels each single
electron–nucleus denominator in the corresponding piece of the volume
defect. An independent integration in the cylinder gives geometric
measure \(17.60459224\) in the same normalization. The order-5 prolate
rule gives \(17.60147430\); its source and orientation defect reduce
the replayed proton residual to \(-3.60\times10^{-15}\) hartree per
bohr per steradian with the order-12 Coulomb force. This is about 1.05%
of that force. At order 8 the prolate defect correction changes by
\(6.37\times10^{-17}\) and agrees within \(2.72\times10^{-17}\) with the
order-12 nucleus-centered result. A second force calculation integrates
\(R\) last by setting the upper bound directly from the IAS at each
electron–proton distance and inclination. It agrees with the original
force within \(1.89\times10^{-17}\) at its first order. Both comparisons
use the archived \(J=0/J=1\) packet. A larger, phase-aligned \(J=1\) basis
then tests the state dependence using its own traced surface and caps.
[Prolate source](build/flagship-moving-atom/hdp-directed-graph/hd-regional-momentum-proton-prolate-defect.json) ·
[Independent cylindrical measure](build/flagship-moving-atom/hdp-directed-graph/hd-regional-momentum-proton-volume-reference.json) ·
[Alternate Coulomb force](build/flagship-moving-atom/hdp-directed-graph/hd-regional-momentum-proton-force-R-last.json) ·
[Combined archived-state replay](build/flagship-moving-atom/hdp-directed-graph/hd-regional-momentum-hybrid-replay.json)

#### Retraced short-separation proton balance in refined states

Retrace the conditional mass-weighted surface for each refined
rotational packet and each time cap. The C17 trace gives the archived
order-12 axial root to \(9\times10^{-14}\) bohr on the original states.
For the order-49 \(J=1\) packet with the original \(J=0\) state,
orders 20 and 28 give central axial positions \(-0.33385923765\)
and \(-0.33385923854\) bohr. Integrate the momentum balance with the
same spectator cylinder and the cap-dependent prolate acceptance
intervals. The angular clip uses a bound on \(h_s/s\) to ensure a
monotone intersection on the accepted interval. A separate finite
difference of the complete Cartesian flux checks the local momentum
identity, and a rigid-rotation stencil checks the analytic orientation
derivative at off-contact configurations.

For the independent Coulomb integral, take \(d=r_H\) and let \(t\)
be the electron–proton direction cosine. Then
\(x_z=dt-c_H R\) and \(s=d\sqrt{1-t^2}\).
At fixed \(d,t\), the graph cuts the separation at
\[
 R_*(d,t)=\frac{h(|A_H|s)-A_H dt}{B_H-c_H A_H},
\]
with the electronic cylinder supplying the remaining endpoints.
The separate polar measure is \(d^2R^2/\pi\). Multiplying by
the force factor \(t/d^2-1/R^2\) leaves \((tR^2-d^2)/\pi\).
This evaluates the near-contact force and its internuclear
contribution directly in a second chart.

With \(J=1\) fixed at order 49, the prolate Coulomb force changes
from \(-3.31419\times10^{-14}\) on the original \(J=0\) state to
\(-3.76786\times10^{-16}\), \(-3.61636\times10^{-18}\), and
\(-3.09837\times10^{-19}\) as the \(J=0\) basis goes through orders
42, 48, and 54. At the last rung the independent proton-centered
force is \(-3.09837444\times10^{-19}\), within \(8.6\times10^{-25}\)
of the prolate integral. In a clean C17 replay, the signed cap rate is
\(-2.15008\times10^{-26}\) and the raw momentum-balance remainder is
\(2.84\times10^{-22}\). At the same basis pair, the cap rate plus
surface sweep agrees with the direct volume integral of
\(\partial_t g_{H,z}\) to \(7.7\times10^{-35}\).

Enlarging both states to orders \(J=0,N=60\) and \(J=1,N=54\) changes
the prolate force to \(-3.34751\times10^{-20}\). The proton-centered
force is \(-3.34760\times10^{-20}\), with an absolute difference of
\(9.21\times10^{-25}\). Substituting the latter directly in the ledger
gives a raw remainder of \(1.94\times10^{-23}\). Raising the prolate
rule from order 8 to 10 moves its force by \(9.24\times10^{-26}\).
At order 10, the raw remainder with the independently integrated force
is \(1.28\times10^{-23}\), and the cap-plus-sweep comparison agrees to
\(4.94\times10^{-36}\). The explicit local Galerkin source is
\(-7.05\times10^{-20}\). The rates, force and remainder use the same
conditional packet normalization per steradian.
The two force charts and the moving-cap check establish the integrated
finite-basis replay. The change through the last pair and the size of
the local basis-defect source require a further state-error check for
the short-separation momentum balance.
[Refined moving proton momentum ledger](build/flagship-moving-atom/hdp-directed-graph/hd-proton-moving-refined-balance.json)

The crossed basis test retraces the surface for each pairing and holds
one rotational packet fixed at a time. The prolate Coulomb forces are
in atomic units per steradian.

| \(J=0\) order | \(J=1\) order 49 | \(J=1\) order 54 |
| --- | ---: | ---: |
| 54 | \(-3.09837\times10^{-19}\) | \(-3.79132\times10^{-20}\) |
| 60 | \(-3.05399\times10^{-19}\) | \(-3.34751\times10^{-20}\) |
| 63 | \(-3.05196\times10^{-19}\) | |

At fixed \(J=1,N=49\), the last two successive changes from enlarging
\(J=0\) are 1.43% and 0.066%. The order-60 proton-centered result,
\(-3.05399243\times10^{-19}\), agrees to \(7.42\times10^{-25}\)
with the prolate integral. With either of the matched \(J=0\) states,
enlarging \(J=1\) from order 49 to 54 cuts the force magnitude by a
factor of eight to nine. At \(J=1,N=54\), changing \(J=0\) from order
54 to 60 still moves the force by 11.7%. The source from the local
Galerkin defect remains larger than the signal on these pairs.
At \(N_0=N_1=54\) the separate proton-centered force is
\(-3.79142030\times10^{-20}\), an absolute difference of
\(1.03\times10^{-24}\) from the prolate result.

At fixed \(J=0,N=60\), taking \(J=1\) to order 60 gives a prolate
force of \(-3.21190\times10^{-22}\) and an independent proton-centered
force of \(-3.21345\times10^{-22}\), with a net balance remainder of
\(+2.76\times10^{-25}\) using the latter. Relative to \(J=1,N=54\)
with the same ground state, the independently computed force magnitude
falls by a factor of 104 while the maximum height change over the
three sampled meridians is \(6.30\times10^{-14}\) bohr. The local
Galerkin source is \(-1.74\times10^{-22}\), about 54% of the force
magnitude. Resolving the rare-configuration momentum requires state
refinement even after the sampled geometry stabilizes.

Extending only the rotational state to order 63 reduces the independent
force to \(-2.58119\times10^{-22}\) atomic units per steradian.
Changing the ground state from order 60 to 63 at this fixed rotational
order then gives \(-5.59932\times10^{-23}\), a factor of 4.61 smaller.
The two force charts agree within \(1.28\times10^{-25}\) on the
63/63 pair, and the raw remainder with the proton-centered force is
\(+3.72\times10^{-25}\). The signed basis-defect source on that pair
is \(-9.73\times10^{-23}\) and the corrected interatomic traction
also changes sign. The sampled geometry can be used for the replay
while the physical rare-configuration force remains basis-sensitive.

With the second polynomial extent held at 26, raising the \(J=0\)
state alone from order 63 to 66 gives an independently integrated
force of \(-4.12636\times10^{-23}\) atomic units per steradian.
Raising the \(J=1\) state alone gives \(-3.21691\times10^{-23}\).
Thus both single-state refinements still move the observable. On
648 off-contact configurations from \(R=0.1003\) to \(0.50\) bohr,
rerunning the order-66 states with an alternate spectral shift changes
the unweighted sum of absolute density differences relative to the
reference density sum by 0.415%. Comparing the order-63 and order-66
pairs in the same check gives 28.3%. The density comparison is a
pointwise solver check on the sampled support.

Enlarging both states to order 66 gives a proton-centered force of
\(-1.74395\times10^{-23}\) atomic units per steradian. A second spectral
shift gives \(-1.74341\times10^{-23}\) on the same matrices, a 0.031%
change. The signed local basis-defect source is
\(-5.23\times10^{-23}\), still larger in magnitude than the force.
For the \(J=1\) state, refining the shifted linear solves with
long-double products against the separate \(H\) and \(S\) matrices
reduces the relative eigen residual below \(4.70\times10^{-16}\).
Holding the \(J=0\) state fixed, the two refined shifts agree on the
sampled density to \(2.41\times10^{-6}\) by the same relative
absolute-difference measure. The basis ladder remains the larger
uncertainty in the short-separation force.

Splitting the order-63 to order-66 change into their common region and
the thin region between their surfaces tests whether that force
sensitivity comes from the state or the surface. On the order-8 rule,
the common-region change is \(+3.85537\times10^{-23}\) atomic units
per steradian. Subtracting the independent order-10 endpoint forces
gives \(+3.85537\times10^{-23}\), with an absolute difference of
\(2.41\times10^{-31}\). The integrated absolute force between the
traced surfaces is \(5.28\times10^{-35}\) in the same units. The
force-weighted Cauchy–Schwarz bound for the two archived states on
the order-8 rule is \(7.77\times10^{-23}\). This comparison isolates
state dependence over the stated finite phase window and bounded
domain. The exact-state error remains open.
[Force difference and replay](../rfwb-hdp-pair-check/build/hdp-proton-state-error/README.md)
· [Order-8 quadrature result](../rfwb-hdp-pair-check/build/hdp-proton-state-error/N63x26-to-N66x26-q8.json)

With both rotational states at order 69, the independent
proton-centered force is \(-1.72685\times10^{-23}\) at secondary
extent 26 and at secondary extent 29. The extent change moves the
force by \(2.80\times10^{-29}\) atomic units per steradian. At fixed
extent 26, raising the order from 66 to 69 moves it by about \(0.98\%\).
At order 69 and extent 29, inserting the independently computed force
in the moving balance gives a raw residual of about
\(-1.21\times10^{-26}\) after the measured defect source is retained.
The defect source is \(9.79\times10^{-24}\) in magnitude. The
force-weighted distance bound between the order-66 and order-69
packets remains \(1.32\times10^{-23}\), so the small signed force
change does not establish an exact-state error bound.
[Order-69 force](../rfwb-hdp-pair-check/build/hdp-proton-state-error/N69x29-force.json)
· [Order-69 moving balance](../rfwb-hdp-pair-check/build/hdp-proton-state-error/N69x29-balance.json)
· [Force-weighted comparison](../rfwb-hdp-pair-check/build/hdp-proton-state-error/N66x26-to-N69x29.json)

To refine the orientation derivative near contact, rotate both \(x\) and
the nuclear unit axis \(e\). Let \(\Omega_i e=\hat e_i\) for the two
tangent directions at the north orientation. The chain rule gives
\[
 \left.\partial_{e_i} F_i\right|_x
   =\left.\partial_{\theta}F_i(e^{\theta\Omega_i}x,e^{\theta\Omega_i}e)\right|_0
    -(\Omega_i x)\cdot\nabla_x F_i.
\]
At fixed nuclear separation, \(\nabla_x\cdot(\Omega_i x)=0\). Integrating
the last term by parts yields a spectator-face integral with integrand
\(F_i(\Omega_i x)\cdot n_x\). Subtract it from the rotating volume
derivative, and retain the projection derivative \(-2F_z\). All pair
distances stay fixed under the rotation, so the orientation stencil
no longer displaces a node through an electron–nucleus contact. An exact
cylinder example checks the nonzero face correction. In the \(J=1,M=0\)
state the polarization axis enters linearly in \(u_zF+v_zG\), so its
first rotation derivative uses the corresponding transverse components.
Differentiate the laboratory momentum direction and the transverse
current projection in the same product rule. At three phases the
analytic derivative agrees with the independent rigid rotations on
off-contact configurations within \(1.1\times10^{-14}\) at tilt step
\(10^{-3}\).
[Orientation integration by parts](build/flagship-moving-atom/hdp-directed-graph/hd-orientation-momentum-control.json) ·
[Analytic rotation check](build/flagship-moving-atom/hdp-directed-graph/hd-momentum-orientation-analytic-control.json)

### Finite-mass nuclear momentum across a fixed COM plane

For the same three-body HD⁺ rotational state pair, let
\(\mathbf q_s=\mathbf r_s-\mathbf R_{\rm CM}\) and let
\(\boldsymbol\pi_s=\mathbf p_s-(m_s/M)\mathbf P\) be the internal
species momentum. For the fixed half-space \(q_{s,z}>0\), integrate the
symmetrized mechanical flux and the local Coulomb force to compare their
sum with the rate of the nuclear momentum in that half-space. The flux
uses analytic perimetric state derivatives. Separate Jacobi-radii
quadrature gives the force. The nuclear species balances at relative
phases 0 and \(\pi/2\) have residuals below \(8.7\times10^{-11}\)
hartree/bohr at quadrature order 192. The full-space Coulomb-force
transition matrix elements also agree with the independent
\(-m_s(\Delta E)^2\langle1|q_{s,z}|0\rangle\) check within
\(1.2\times10^{-10}\) hartree/bohr. This is a fixed internal COM-plane
benchmark for the proton and deuteron mechanical sectors. A moving AIM
surface also needs the sweep and the remaining stress sectors.
[Finite-mass species stress and force refinement](../rfwb-nuclear-stress/build/research/nuclear-stress/REPORT.md)

For a graph \(z=h(x,y,t)\) bounding the retained region above it, the
outward normal area element is \((\partial_x h,\partial_y h,-1)\,dx\,dy\).
The axial flux therefore contributes
\(\Pi_{zz}-\partial_x h\,\Pi_{xz}-\partial_y h\,\Pi_{yz}\) to the rate
in that region. The moving limit contributes \(-\partial_t h\,g_z\).
The first moving control uses the \(\Gamma_{MC}\) population median plane
at relative phase \(\pi/2\). Its speed is \(3.57\times10^{-5}\) bohr per
atomic time. Independent endpoint cap integrals give proton and deuteron
momentum rates of \(-5.67\times10^{-6}\) and \(+1.134\times10^{-5}\)
hartree/bohr. At order 128 the respective raw balance residuals are
\(+2.59\times10^{-7}\) and \(+2.54\times10^{-7}\) hartree/bohr. They
differ from the same-order fixed-plane residuals by at most
\(3.2\times10^{-9}\) hartree/bohr. At order 192, the respective raw
moving residuals fall to \(+1.57\times10^{-9}\) and
\(-3.12\times10^{-9}\) hartree/bohr for that phase step. Reducing the
phase half-step from 0.02 to 0.005 lowers their magnitudes to
\(1.27\times10^{-10}\) and \(1.68\times10^{-10}\) hartree/bohr. This tests the moving term for the
population median. The existence and regularity of a zero-flux IAS in
these COM states needs a topology check.
[Moving mass-weighted median and independent cap momenta](../rfwb-nuclear-stress/build/research/nuclear-stress/MOVING_MEDIAN.md)
· [Order-192 moving refinement](../rfwb-nuclear-stress/build/research/nuclear-stress/moving-median-order192.json)
· [Smaller-step moving refinement](../rfwb-nuclear-stress/build/research/nuclear-stress/moving-median-order192-phase005.json)

### Charge-resolved dissociation reference

The [aligned two-state driver](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/isotope_channel_balance.py)
uses the existing even and odd Born–Oppenheimer potential and mass-correction tables.
It propagates the two localized amplitudes on the internuclear-distance grid in both
isotopes, with one specified dipole pulse and a sign-reversed control. It estimates
outgoing populations by removing the bound eigenstates at the final time and
measuring the exterior localized amplitudes and the remote absorber loss.

Independently, use the spatial cut projector \(P\) for the larger separation and
the localized electronic channel projector \(Q\). They commute. The change of
\(PQ\) follows from
\[
i[H,PQ]=\frac{i}{2}\{[H,P],Q\}+\frac{i}{2}\{P,[H,Q]\}.
\]
In the first term, \([H,P]\) retains the matrix links crossing the radial cut.
The second term carries interchannel conversion, including half of a mixed channel
link that crosses the same cut. With an absorber \(-i\eta\), include
\(-\{\eta,PQ\}\) as the exterior loss. For a Crank–Nicolson step with
\(\bar\psi=(\psi_{n+1}+\psi_n)/2\), expand the initial and final quadratic forms
about \(\bar\psi\). Their equal second-order terms cancel, leaving
\(2\operatorname{Re}\langle\bar\psi,PQ(\psi_{n+1}-\psi_n)\rangle\).
Inserting the midpoint evolution gives exactly the discrete current, conversion,
and loss terms evaluated at \(\bar\psi\). No flux or probability is fitted to
close the ledger. This is a radial reference for the eventual moving AIM transport
comparison. It contains two electronic states and a prescribed field.

To connect the radial reference to an electronic AIM partition, define a regional
overlap matrix on each nuclear slice,
\[
M_{ij}(R,t)=\int_{\Omega(R,t)}\varphi_i^*(\mathbf r;R)\varphi_j(\mathbf r;R)
\,d^3r.
\]
In the reduced electronic space \(0\le M\le I\). A sharp region in coordinate space
need not give a projector after truncation. The right half-plane for field-free
even and odd orbitals has diagonal entries \(1/2\) and off-diagonal overlap
\(s_{gu}(R)\). Use it as a fixed-surface control. A moving AIM surface requires the
overlap and its boundary-motion contribution evaluated on the trace itself.
With an exterior nuclear cut \(P\), set \(Q_n=P M(R,t_n)\) on the radial grid.
Write \(\bar Q=(Q_{n+1}+Q_n)/2\), \(\delta Q=Q_{n+1}-Q_n\), and
\(\delta\psi=\psi_{n+1}-\psi_n\). Expanding both regional expectations about
\(\bar\psi\) gives
\[
\Delta\langle Q\rangle
=2\operatorname{Re}\langle\bar\psi,\bar Q\delta\psi\rangle
+\langle\bar\psi,\delta Q\bar\psi\rangle
+\frac14\langle\delta\psi,\delta Q\delta\psi\rangle .
\]
The first term uses the same discrete transport, conversion, and sink operators as
the fixed-region reference, with \(M\) included in the contractions. The last two
terms carry the change in the regional operator. Compare them with a direct
surface-sweep integral and refine the discrete time step independently of the
surface reconstruction.

For the endpoint comparison, let \(B\) project onto the declared bound
states and write \(\psi=\psi_b+\psi_{\rm out}\), with
\(\psi_b=B\psi\) and \(\psi_{\rm out}=(I-B)\psi\). With \(Q=PM\), expand
the measured endpoint population before subtracting bound probability:
\[
\langle\psi,Q\psi\rangle
=\langle\psi_b,Q\psi_b\rangle
+\langle\psi_{\rm out},Q\psi_{\rm out}\rangle
+2\operatorname{Re}\langle\psi_b,Q\psi_{\rm out}\rangle .
\]
Orthogonality gives \(\langle\psi_b,\psi_{\rm out}\rangle=0\). The cut
and basin overlap enter the cross term, so carry it when comparing the
integrated flux ledger with the projected outgoing population. Apply the
same absorber accounting on both routes.

On the 1,800-a.u. positive-pulse HD⁺ trajectory, the localized-channel
flux ledger with endpoint bound subtraction agrees with the direct
outgoing projection to \(1.40\times10^{-14}\) electron or better across
the three radial cuts. The largest omitted cross term would be
\(3.79\times10^{-8}\) electron. At the farthest cut the two projected
populations are 0.24758047 and 0.22144404 in this finite-difference run.
[Bound subtraction and outgoing projection on the same trajectory](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_outgoing_bound_subtraction.json)

The [Wolfram midpoint check](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/projected_moving_region_step.wls)
evaluates the two endpoint populations independently on a finite model with
positive, nonprojective overlaps and a complex absorber. All six exact checks
pass. The residual becomes nonzero if either the regional-motion cross term
or the absorber is dropped.

The [fixed-midplane control](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/isotope_midplane_balance.json)
integrates the right electronic half-space at fixed nuclear midpoint on the
propagated radial trajectory. It reports nuclear cut current, the bare
Born–Oppenheimer electronic current, local finite-mass conversion, radial
link conversion and absorber loss individually. The largest raw residual
across the runs and cuts is \(6.51\times10^{-14}\) in probability.
In the finest positive-pulse HD⁺ run, the full right-half-space population
changes by \(-0.0131676\). The bare electronic term is \(+0.0375525\),
while the radial-link term is \(-0.0507404\). The electronic term alone
would give the wrong sign for the half-space population change.
Beyond the approximately 18-bohr nuclear cut, the integrated fixed-plane
balance and the localized right channel in that same run differ by
\(4.32\times10^{-14}\). There the near-separated electronic orbitals have
\(s_{gu}\) close to \(1/2\).
The [conditional slices](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/isotope_midplane_and_slices.json)
store \(p_u=|u|^2/(|g|^2+|u|^2)\), \(g^*u/(|g|^2+|u|^2)\) and their
fixed-\(R\) time derivatives from the propagated state. These inputs allow
the moving-surface driver to evaluate density and surface motion at the same
time without fitting their derivatives to the channel yields.

The moving electronic AIM slab uses ten nuclear grid sites between the radial faces at 1.899375 and
2.146875 bohr during \(t=100\) to \(100.25\) atomic units of the positive
pulse. At each site it traces the regular right-side electronic AIM surface
of the conditional two-orbital density. The local region is within each
fixed-\(R\) electronic slice. Integrating across the radial slab requires
both radial faces and the coupling terms between slices.
[Moving-slab results](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_moving_slab.json)

The slab driver computes the regional overlap at the time caps and integrates an independent
normal-velocity surface sweep inside each step. Splitting each radial hopping
term symmetrically includes both the physical cut flux and conversion due to
the change of the electronic overlap across the link. The direct matrix
expectation agrees with that split to \(1.74\times10^{-18}\) electron or better.
As the time step decreases from 0.125 to 0.0625 atomic units, the absolute
residual using direct sweep quadrature falls from \(1.82\times10^{-6}\) to
\(4.56\times10^{-7}\) electron. At the finer step, the right-side population
increases by \(0.0158994\) electron and the separately integrated sweep
contributes \(+0.00720081\). The fixed-midplane control gives \(+0.00883978\)
electron over the same interval, with the sweep identically zero.
These are early-time, bounded-slab results from aligned two-state dynamics.
The full dissociation balance remains open.
[Slab driver](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/isotope_moving_region.py)

At a time step of 0.03125 atomic units, the sweep residual falls further
to \(1.14\times10^{-7}\) electron. The direct electronic flux calculation on
the same surface integrates
\((g\nabla u-u\nabla g)\cdot n\) over the interatomic surface and the outer cap.
For each fixed \(R\) the real-orbital Schrödinger equation gives the divergence
\(-2(E_u-E_g)gu\). Integrating this quantity over the electronic region
provides the independent Green check. With the original surface grid, the
direct BO flux changes the integrated transfer by \(+7.32\times10^{-8}\)
electron relative to the projected BO term. The small combined direct
residual of \(4.10\times10^{-8}\) electron includes a partial cancellation
between this change and the sweep error.
[Fine-time and direct-current result](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_moving_slab_dt003125.json)

Keeping the same trajectory and increasing the electronic trace grid from
1,800 to 7,200 points reduces the worst slice Green check from
\(1.39\times10^{-6}\) to \(5.10\times10^{-8}\) in the orbital-current
integral. The correct reflection relation uses a difference for the
off-diagonal overlap because \(u\) is odd. Its residual is
\(1.18\times10^{-14}\) or below on the refined grid.
With both the direct electronic current and direct sweep, the regional
residual is \(7.03\times10^{-8}\) electron on that grid.
[Surface refinement](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_moving_slab_n7200.json)

Doubling to 14,400 trace points brings the largest slice Green residual
to \(1.92\times10^{-8}\) in the orbital-current integral. The direct sweep
changes by \(7.41\times10^{-10}\) electron between the two finest grids.
The regional residual with direct electronic current and sweep is
\(7.17\times10^{-8}\) electron, while the direct matrix identity closes
to \(6.6\times10^{-17}\) electron. The surface sweep accounts for 45.3%
of the measured population increase in this slab.
[Finest surface calculation](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_moving_slab_n14400.json)

The same geometry code gives regular controls near \(R=6\) and 8 bohr
at later times, with orbital-current Green residuals below
\(3\times10^{-9}\). In the strong odd-orbital mixture at
\(R=3.99075\) bohr and \(t=250\) atomic units, it still locates an axial
saddle. The graph-based sweep derivative then grows to \(10^8\) while the
independent overlap derivative stays of order \(10^{-1}\). The driver
rejects this inconsistent derivative. Continuing the time interval needs
a surface parameterization that can pass through meridian chart folds,
with topology changes tested separately.
[Far-slice and chart-conditioning checks](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_aim_far_and_conditioning_slices.json)

Arclength tracing recovers a regular meridian through this case and its
neighbors. It integrates the normal sweep from displaced curves and checks
it against finite differences of separately integrated overlap volumes.
For the slab with radial faces at 3.953625 and 4.027875 bohr and times
249.875 to 250.125 atomic units, both endpoint and midpoint geometry also
cover the neighboring sites needed for radial flux. At \(\Delta t=0.0625\)
the population changes by \(7.25380\times10^{-5}\) electron and the measured
normal sweep contributes \(3.87231\times10^{-8}\) electron. With both the
direct electronic current and direct sweep the raw balance residual is
\(-1.20\times10^{-12}\) electron. Halving the time step from 0.125 changes
the population change by \(1.63\times10^{-7}\) electron, distinct from the
much smaller balance residual. The region here is a conditional electronic
AIM basin of the aligned two-surface HD⁺ model. The implementation still
requires the arclength curve to be monotone in the prolate coordinate used
for volume integration. At \(R=3.74325\) bohr the coarse arc reached the
tail but its two derivative evaluations disagreed. Halving the maximum
arclength step to \(2.5\times10^{-4}\) bohr reduces their scaled discrepancy
from \(1.20\times10^{-3}\) to \(1.15\times10^{-4}\). Halving again reduces
it to \(7.89\times10^{-6}\), with the same acceptance criterion.

Tripling the radial resolution from 2,399 to 7,199 nodes preserves both
physical slab faces. With the same finer arclength step and time step
\(0.0625\), this changes the population gain by \(-1.81\times10^{-6}\)
electron. On the refined radial
grid, halving the time step again changes the gain by \(3.85\times10^{-8}\)
electron. The finest run gives a gain of \(7.07713\times10^{-5}\) electron,
a sweep of \(3.99834\times10^{-8}\) electron and a raw current-and-sweep
balance residual of \(+6.25\times10^{-13}\) electron. Report the radial and
time refinement shifts separately from the balance residual.
[Arclength transport and refinement](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_high_u_moving_arc_slab.json)
· [Same arclength step on the coarse radial grid](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_high_u_moving_arc_coarse_radial_ds00025.json)
· [Matched radial faces and finer time step](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_high_u_moving_arc_matched_ds00025.json)
· [Nested arclength-step control](../rfwb-spacetime-basin-balance/build/spacetime_basin_balance/hdp_aim_matrix/trajectory_slices/arc_R3.74325_ds000125.json)

The finer arclength step also carries the wider slab, with 20 radial cells
between 3.755625 and 4.250625 bohr over \(t=249.75\) to \(250.25\). At
\(\Delta t=0.0625\) the population gains \(9.36467\times10^{-4}\) electron,
the normal sweep contributes \(5.90967\times10^{-7}\) electron, and the
independent surface-current and sweep residual is \(-9.53\times10^{-11}\)
electron. All 198 archived midpoint and final geometry samples use arc
derivatives where the graph-derivative check fails. This test crosses a
previously rejected interval in the projected model. The moving whole-basin
transport to the asymptotic fragment channels remains open.
[Wider HD⁺ arclength transport](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_high_u_moving_arc_wide_ds00025.json)

For transport, only the directional shape derivative along the actual
coefficient velocities \((\dot p,\dot q)\) is needed. Trace the reference
curve and the two displaced curves at \((p,q)\pm h(\dot p,\dot q)\), then
compare the normal sweep with the volume-overlap difference. At \(h=0.01\)
atomic units this recovers the wide-slab population change and electronic
surface transfer. Its integrated sweep differs from the separate
\(p\)- and \(q\)-derivative calculation by \(2.20\times10^{-12}\) electron.
[Directional arclength transport](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_high_u_moving_arc_wide_directional.json)

Moving-basin transport also closes on the two finite slabs around the
fragment-channel cuts. Near \(R=8\) bohr and \(t=500\) atomic units, the
balance residual is \(+2.47\times10^{-12}\) electron, and the normal sweep
contributes \(+6.25\times10^{-8}\) electron. Near \(R=12\) bohr and
\(t=800\), those terms are \(+9.97\times10^{-16}\) and
\(-9.23\times10^{-11}\) electron. For each reported conditional slice, form
the difference between the right-basin overlap matrix and the projector onto
\((g+u)/\sqrt{2}\) in the same two-orbital basis. Its operator norm bounds
the population difference for any normalized electronic state in that
slice. The largest recorded norm is \(3.38\times10^{-3}\) near 8 bohr and
\(4.96\times10^{-5}\) near 12 bohr. These finite-time slab controls leave the
dissociation history, bound subtraction and ionization channels to be
integrated on a common trajectory.
[Moving and fixed-midplane channel-cut comparisons](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_moving_channel_cut_comparison.json)

At the final dissociation time, a moving-slab control near 18 bohr gives a
raw residual of \(+7.46\times10^{-21}\) electron over the last 0.25 atomic
units. The maximum overlap-to-projector difference is
\(4.46\times10^{-7}\) across all 54 orbital conditions evaluated in the
finer time rule. The slab population changes by
\(-3.55\times10^{-10}\) electron over that interval. The small residual
refers to this late-time window.
[Final-time moving AIM cut near 18 bohr](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_channel_cut18_directional.json)

At the same endpoint, keep the AIM surface from the full propagated state
and evaluate the bound and outgoing projections on it. The outgoing slab
populations from the AIM overlap and localized projector differ by
\(+4.62\times10^{-15}\) electron. In the AIM overlap the interference term
is \(+3.40\times10^{-10}\) electron, and the bound-only term is
\(+2.30\times10^{-12}\) electron. The interference therefore dominates
the actual bound-subtraction correction in this late slab.
[Bound subtraction on the final moving AIM slab](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_channel_cut18_bound_endpoint.json)

For a full-history radial-cut check, retain the bilinear flux coefficient
at each of the two adjacent radial sites for every midpoint step. In the
even and odd basis let \(S\) be the real symmetric matrix representing
that coefficient. With the overlap \(M\) and localized fragment projector
\(P_{\rm right}\), the correction to the nuclear crossing term is
\(\operatorname{tr}[S(M-P_{\rm right})]\). Since \(0\le M\le I\) also gives
\(\|M-P_{\rm right}\|_{\rm op}\le1\), the missing-data correction per site
and step is bounded in magnitude by the nuclear norm \(\|S\|_*\).
The full 1,800-a.u. trajectory reproduces the existing localized-channel
crossing totals at the three cuts within \(2.3\times10^{-15}\) electron.
The 1%–99% intervals of the absolute coefficient weight are approximately
400–577, 585–777, and 858–1079 atomic units at the 8-, 12-, and 18-bohr
cuts. These intervals prioritize surface evaluation. Endpoint shape terms,
electronic transfer through the IAS and absorber contributions remain
distinct from nuclear crossing.
[Full-history cut moments and conditional states](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_aim_cut_trajectory_2399.json)

The first moving-overlap integration across the sampled full history gives
corrections to the localized nuclear crossing term of
\(-2.536\times10^{-5}\), \(+4.199\times10^{-7}\), and
\(+2.691\times10^{-8}\) electron near the 8-, 12-, and 18-bohr cuts.
These numbers use supported intervals. The respective absolute bounds
for the remaining unmeasured contribution are
\(1.916\times10^{-4}\), \(1.169\times10^{-3}\), and
\(2.476\times10^{-4}\) electron; they exclude interpolation error within
the supported intervals. Among 4,215 attempted traces there are 63
failures to reach the outer tail. Many have an axial curvature much
larger than the transverse curvature. Near 18 bohr at \(t=832\), for
example, the prolate derivatives at the saddle are approximately
\(\rho_\xi=-2.6\times10^{-14}\) and
\(\rho_{\eta\eta}=2.1\times10^{-6}\). The trace cutoff is a numerical
failure. The missing terms stay visible in the flux comparison.
[Validated geometry and all failed samples](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_aim_cut_geometry_sparse.json)
· [History-integrated crossing corrections and missing-support bounds](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_cut_full_history_moving_10au.json)

The implicit graph march recovers all 63 failed conditional surfaces.
It uses long-double density derivatives and a local coordinate residual
as well as the term-scaled residual at a rounded root bracket. The
largest coordinate residual is \(1.11\times10^{-16}\), and the maximum
Green residual is \(9.43\times10^{-10}\) hartree across recovered slices.
On the original 2,399-site trajectory, the updated corrections to the
three localized crossing totals are \(-2.5554\times10^{-5}\),
\(+3.9276\times10^{-7}\), and \(+2.6912\times10^{-8}\) electron.
The remaining missing-support bounds are \(1.41\times10^{-13}\),
\(3.93\times10^{-13}\), and \(6.05\times10^{-13}\) electron. The
observed common-support spatial quadrature changes are \(6.40\times10^{-8}\),
\(6.80\times10^{-8}\), and \(7.15\times10^{-8}\) electron. The first
two corrections exceed their observed spatial changes, and the outer
correction remains below that resolution. These figures concern the
nuclear crossing term. Whole-basin agreement still requires the
electronic relative current, sweep, and source terms on this history,
and a repeat on the finer matched propagation.
[The 63 recovered slices](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_aim_cut_failed_implicit_all_geometry.json)
· [Cross-checked history after recovery](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_cut_full_history_moving_recovered_crosscheck.json)

On the same 2,399-site radial grid at a 0.0625-a.u. step, the reversed
pulse gives an AIM correction of \(+3.45168\times10^{-5}\) electron to
right-fragment nuclear crossing at the 8.012625-bohr cut. The matched
positive-pulse correction is \(-2.56509\times10^{-5}\) electron.
At the reversed pulse's 12.022125- and 18.011625-bohr cuts the corrections
are \(-3.81\times10^{-8}\) and \(+2.54\times10^{-8}\) electron, both
smaller than the observed spatial quadrature changes of
\(7.80\times10^{-8}\) and \(8.20\times10^{-8}\) electron. The implicit
march recovers all 55 rejected arclength traces, with a largest Green
residual of \(9.43\times10^{-10}\) hartree on those recoveries.
For the three cuts, the missing-support correction bounds are at most
\(4.02\times10^{-13}\) electron. The nested time-interpolation
differences measure sensitivity on common support. Completing the
charge balance also requires the electronic relative current, sweep,
and absorber terms throughout the exterior.
[Reversed-pulse crossing and replay](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp-reversed-cut-check/README.md)
· [Matched positive-pulse cut result](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_aim_cut_transport_2399_dt00625_cut8_arc_fallback.json)

The 7,199-site trajectory at a 0.0625-a.u. time step uses the same three
cut faces and six independently computed exact-radius orbital pairs.
All 4,242 attempted traces pass, with a maximum absolute orbital Green
residual of \(9.38\times10^{-10}\) hartree. The corrections near 8, 12,
and 18 bohr are \(+1.1720\times10^{-6}\), \(+4.5171\times10^{-7}\),
and \(+2.4964\times10^{-8}\) electron. The respective maximum missing
contributions are \(1.51\times10^{-12}\), \(1.15\times10^{-12}\), and
\(2.90\times10^{-13}\) electron. The 8-bohr sign changes between the
two propagation resolutions. At that cut, symmetric contraction of the
shared time steps attributes \(-2.12\times10^{-5}\) electron of the
change to the altered nuclear cut moments and \(+4.79\times10^{-5}\)
to the altered overlaps. The substep covariance adds
\(+3.60\times10^{-10}\) electron. Time spacing, radial spacing,
conditional states, and the two sample radii change together in this
comparison. The 18-bohr correction remains smaller than the observed
spatial quadrature change.
[7,199-site history and missing-support bounds](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_cut_full_history_moving_7199_10au.json)
· [Moment–overlap decomposition](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_aim_cut_refinement_decomposition.json)

On the 2,399-site grid, halving the propagation step to 0.0625 a.u.
keeps the two orbitals and the 8.012625-bohr cut at the original radii.
The correction is \(-2.56509\times10^{-5}\) electron, a change of
\(-9.68\times10^{-8}\) electron. With the same 0.0625-a.u. step, the
7,199-site result is \(+1.17201\times10^{-6}\) electron. Thus the sign
change survives when the time step is held fixed. The controlled time
shift has the same order as the observed spatial and temporal-sampling
changes in overlap integration. The radial refinement comparison also
changes the two radial sample positions around the fixed face. At the
common time step, the moment and overlap changes on their shared support
contribute \(-2.125\times10^{-5}\) and \(+4.807\times10^{-5}\) electron,
respectively. At the fine time step, running the implicit solver for
every selected slice changes the result by \(1.36\times10^{-12}\)
electron relative to arclength with implicit fallback.
[Fixed-grid time-step and matched tracing control near 8 bohr](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_aim_cut_transport_2399_dt00625_cut8_arc_fallback.json)
· [Fixed-time change split into moment and overlap terms](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_aim_cut_refinement_fixed_dt_cut8.json)

The 11,999-site run keeps the same 0.0625-a.u. step and the same face.
It gives \(+3.91076\times10^{-6}\) electron, with both neighboring
site terms positive. There are 1,363 successful arclength traces and
five implicit recoveries, and the unmeasured correction is bounded by
\(2.65\times10^{-12}\) electron. The sign is positive on both refined
grids. The 7,199-to-11,999 change of \(+2.739\times10^{-6}\) electron
still exceeds the measured time-sampling and overlap-quadrature
changes. On common time support the moment change contributes
\(-4.00\times10^{-7}\) and the overlap change contributes
\(+3.139\times10^{-6}\) electron. The larger pointwise arclength Green
defect is reported separately. Weighted by the sampled radial density
and imaginary coherence, its absolute integrated contribution across
the two sites is approximately \(5.95\times10^{-11}\) electron on
supported intervals.
[11,999-site matched-face control](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_aim_cut_transport_11999_dt00625_cut8_arc_fallback.json)
· [Moment and overlap changes at fixed time step](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_aim_cut_refinement_7199_to_11999_cut8.json)
· [Weighted Green discrepancy on sampled support](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_aim_cut_11999_weighted_green_control.json)

At the same face and time step, the 16,799-site correction is
\(+4.66771\times10^{-6}\) electron. Its 1,365 successful arclength
traces and five implicit recoveries leave a missing-support bound of
\(9.41\times10^{-14}\) electron. A fit linear in \(h^2\), using the
7,199- and 11,999-site results, predicts the fourth grid within
\(2.40\times10^{-9}\) electron. The extrapolated symmetric correction
is \(5.4513\times10^{-6}\) electron from the first refined pair and
\(5.4562\times10^{-6}\) from the second. The comparable fit discrepancy
is smaller than the approximately \(6.2\times10^{-8}\) electron nested
overlap-quadrature shift. Consequently the extrapolations support the
positive sign at this fixed time step, with precision limited by the
tested overlap rules and any remaining propagation error.
[Fourth matched radial grid](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_aim_cut_transport_16799_dt00625_cut8_arc_fallback.json)
· [Fixed-time radial refinement and empirical extrapolations](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_aim_cut8_fixed_dt_radial_convergence.json)

For the simultaneous electronic balance, let \(z_\pm\) be the two-state
amplitude at one radial site at the endpoints of a Cayley step and
\(M_\pm\) the overlaps there. Put bars on arithmetic midpoints and write
\(\delta z=z_+-z_-\), \(\delta M=M_+-M_-\). Adding and subtracting the
endpoint quadratic forms at fixed \(\bar M\) gives
\[
\begin{aligned}
\delta(z^\dagger Mz)
  &= z_+^\dagger\bar M z_+ -z_-^\dagger\bar M z_-\\
  &\quad+\tfrac12(z_+^\dagger\delta M z_++z_-^\dagger\delta M z_-)\\
  &= 2\operatorname{Re}(\bar z^\dagger\bar M\,\delta z)
     +\bar z^\dagger\delta M\bar z
     +\tfrac14\delta z^\dagger\delta M\delta z.
\end{aligned}
\]
In the first difference the two mixed terms add and the constant and
quadratic terms cancel. In the endpoint average the mixed terms cancel
and the last quadratic term survives. An exact rational Wolfram control
checks the nonzero last term, the onsite commutator sign, and the
reduction of the bare electronic diagonal term to the inward Green flux.
The decomposition provides a stepwise check of the modeled surface
sweep. It still needs comparison against geometric sweep and physical
current on the complete molecular history.
[Exact midpoint overlap and Green sign checks](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_moving_overlap_discrete_identity.json)

The local sampled electronic history contracts the endpoint density
matrices with the measured overlap on both radial sites at each face.
At the 8-bohr face on the 7,199-site trajectory, the shared intervals
span 240–1,800 a.u. The two-site sweep is \(+4.2332\times10^{-6}\)
electron and the bare BO surface-plus-cap transfer is
\(-2.6928\times10^{-5}\) electron. The independent \(W\) surface and
cap integration agrees with the projected BO commutator within
\(6.47\times10^{-12}\) electron. The sampled endpoint decomposition
closes arithmetically near \(10^{-19}\) electron across both grids.
This arithmetic closure follows the displayed product identity. The
physical \(W\) comparison is separate. The local conditional remainder
still contains contributions from radial links and the driven model.
The whole exterior charge balance requires the remaining radial sites,
an independently evaluated drive and link decomposition, and control of
the geometry interpolation between evaluated times.
[2,399-site local electronic history](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_aim_cut_electronic_local_history_2399.json)
· [7,199-site local electronic history](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_aim_cut_electronic_local_history_7199.json)

### The cut current and the exterior-cell balance

Use the inner and outer Cayley midpoint amplitudes \(l,r\), their
overlap matrices \(M_L,M_R\), and the block \(B=H_{R,L}\) of the
Hamiltonian across one face. The derivative of \(r^\dagger M_Rr\)
at fixed \(M_R\) is \(2\operatorname{Re}(r^\dagger M_R\dot r)\).
Inserting \(\dot r=-iBl\) gives the contribution from this link to
the outer cell, \(A_R=2\operatorname{Im}(r^\dagger M_R B l)\).
Inserting \(\dot l=-iB^\dagger r\) gives
\(A_L=-2\operatorname{Im}(r^\dagger B M_L l)\) for the inner cell.
Write \(I=(A_R-A_L)/2\) for symmetric crossing and
\(S=(A_R+A_L)/2\) for the other link term. Then the two cells receive
\(-I+S\) and \(I+S\). Summing cells over the whole exterior selects
\(I+S\) at the entrance face and \(2S\) on interior links. With
constant identity overlap, Hermiticity makes \(S=0\). A constant
localized channel projector need not commute with the skew part of
\(B\), so the single-cell correction survives even at fixed overlap.
An exact two-cell Wolfram check compares these terms with direct
cell derivatives.
[Exact signed link allocation](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/isotope_cayley_link_allocation_exact.json)

The independently reconstructed Cayley amplitudes over 399.625–577 a.u.
give an exterior link contribution of 0.21126830 electron for the
localized channel. The archived symmetric current on that window gives
0.21125939 electron. Their difference, \(+8.91\times10^{-6}\) electron,
is the allocated skew contribution. Over the full 7,199-site history,
the AIM correction to symmetric crossing is \(+1.1720\times10^{-6}\)
electron, while the correction to the actual exterior entrance link is
\(+1.4345\times10^{-7}\) electron. At 11,999 sites these are
\(+3.9108\times10^{-6}\) and \(+3.3108\times10^{-6}\) electron.
The local Cayley replay also resolves the electric driving term, BO
Green current, finite-mass model terms, moving overlap, and the two
adjacent radial links. Those checks apply to the local stencil. The
whole exterior needs all interior \(2S\), onsite, and sweep terms on
the same grid and consistent boundary convention.
[Focused direct Cayley replay and both crossing conventions](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_aim_cut_local_cayley_8bohr_399p625_577p0_verified.json)

The whole radial exterior also has a fixed localized-channel control on
the 2,399-site trajectory. Over 14,400 Cayley steps the right-channel
population increases by \(0.22148657028\) electron. The entrance term
\(I+S\) is \(0.21854542135\), the sum of interior \(2S\) terms is
\(0.00086801606\), and the BO gap and local conversion give
\(0.00206932123\) and \(0.00000381164\) electron. The absorber accounts
for a loss of \(2.13\times10^{-12}\) electron. The raw residual is
\(1.40\times10^{-14}\) electron. The identity mask drops interior
\(2S\) exactly and checks entrance plus absorber accounting independently.
The geometry archive supplies moving AIM overlaps only near the
diagnostic cuts. A whole-exterior moving AIM calculation still requires
overlaps and sweep across its interior support.
[Full fixed exterior replay and link-resolved source](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_aim_cut_outer_fixed_mask_2399.json)
· [7,199-site full-history entrance link](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_aim_cut_link_allocation_7199_dt00625_cut8.json)
· [11,999-site full-history entrance link](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_aim_cut_link_allocation_11999_dt00625_cut8.json)
· [16,799-site full-history entrance link](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_aim_cut_link_allocation_16799_dt00625_cut8.json)

On the 2,399-site radial grid, a C17 block Cayley replay now carries the
moving-overlap balance over the whole radial exterior beyond
18.011625 bohr. It covers both pulse signs over 28,800 steps. The
independently propagated exterior endpoint amplitudes agree with the
archived banded solve after a global phase alignment to about
\(2.0\times10^{-13}\) in relative norm. The moving mask interpolates
the traced surfaces and uses the dense exact-site endpoint geometry.
On unmeasured support the method extends the fragment projector
\(P\). Writing \(E=M-P\) there and zero on measured support,
\(\|E\|_{\mathrm{op}}\le1\). Sum
\(\operatorname{tr}(\bar E\,\delta\rho+\delta E\,\bar\rho)
=\delta\operatorname{tr}(E\rho)\) over the steps. Moving the
first term to the other side bounds the missing sweep by the two
uncovered cap probabilities plus the weighted trace norm of
\(\delta\rho\). This bound is below \(2.10\times10^{-10}\) electron
for each sign. The spatial and time interpolation changes are
measured separately on the covered region.

With its dense endpoint geometry the signed sweep over the trajectory,
including the quadratic term, is \(-3.60274\times10^{-7}\) electron for the positive pulse and
\(-4.22933\times10^{-7}\) for the reversal. Thinning the time samples
from 20 to 40 atomic time changes these by \(1.10\times10^{-8}\) and
\(1.42\times10^{-8}\) electron. With direct orbital surface-plus-cap
current substituted for the BO term on common support, the remainders are
\(-2.61\times10^{-9}\) and \(+3.33\times10^{-10}\) electron. The
arithmetic remainders using the projected BO term are
\(+3.45\times10^{-14}\) and \(+3.96\times10^{-14}\) electron.
Independent signed normal sweeps on 102 sampled conditions per pulse
agree with displaced overlap volumes to \(4.27\times10^{-12}\) and
\(1.11\times10^{-11}\) in inverse atomic time at the finer shape
step. The full sampled direct normal integral is
\(+1.96\times10^{-8}\) and \(-1.09\times10^{-8}\) electron for the
positive and reversed pulses. Its displaced-volume derivative agrees
within \(2.61\times10^{-12}\) electron for each sign. Using the
direct normal integral and direct orbital current on common support
gives remainders \(-3.83\times10^{-7}\) and \(-4.12\times10^{-7}\)
electron with the dense endpoint rule. Using the history's overlap rule
at the endpoint reduces those remainders to \(+2.01\times10^{-8}\)
and \(+4.08\times10^{-8}\) electron. Thus a change of overlap rule
between the history and endpoint affects the cap-difference sweep.
Using a time-independent 28,800-knot orbital midpoint reference and
retaining the AIM-minus-midpoint difference changes the two dense-cap
sweeps by \(+2.29\times10^{-8}\) and \(+2.30\times10^{-8}\)
electron. The remainders with direct sweep and current are then
\(-3.60\times10^{-7}\) and \(-3.89\times10^{-7}\) electron.
Direct integration of the signed strip between the midpoint and the AIM
meridian reduces the combined direct-current and direct-normal-sweep
remainders on the 20-atomic-time geometry lattice to
\(+6.92\times10^{-9}\) and \(-2.09\times10^{-8}\) electron with the dense
endpoint. The direct sweep is sensitive to time sampling. At
\(R=20.004\) bohr in the positive-pulse run, the minority localized
population reaches \(5.56\times10^{-7}\) on the native time lattice.
The sampled \(\dot M_{gg}\) changes from \(-4.25\times10^{-4}\) to
\(+3.90\times10^{-5}\) per atomic time between \(t=1009.875\) and \(1010\).
At the first point the normal sweep and displaced-volume derivative
agree within \(1.60\times10^{-7}\) per atomic time at the finest
shape displacement. Both the 10- and 20-atomic-time sampling intervals
are much wider than this event. A native-time scan archives the
fragment-population minima as candidate intervals for adaptive direct
sweep quadrature. The molecular ionization channel remains open.
[Localization and signed sweep figure](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp-exterior-history/hdp-sweep-event.pdf)

The adaptive state replay resolves the localization windows on the
native Cayley trajectory and interpolates the two electronic amplitudes
between steps using their endpoint time derivatives. The wider pass
uses 23 positive-pulse and 21 reversed-pulse windows. The strongest
three per sign are repeated with 1/256 atomic time in the central
interval. With 20-atomic-time geometry outside the windows, the direct
normal sweeps are \(+3.00571\times10^{-8}\) and
\(-3.27222\times10^{-8}\) electron, respectively. Halving the exterior
geometry spacing changes them by \(-5.46\times10^{-9}\) and
\(+4.92\times10^{-9}\) electron. The dense windows give the same
normal and displaced-volume integrals within \(6.0\times10^{-13}\)
electron on the first geometry rule.

Independent signed-strip differences on the original 13 windows for
each sign give the integrated cap-difference sweep to
\(2.82\times10^{-11}\) and \(1.10\times10^{-11}\) electron of the
direct normal integrals on those same windows. Inserting both the
adaptive sweep and measured orbital current into the whole exterior
ledger gives remainders of \(-3.51\times10^{-9}\) and
\(+9.47\times10^{-10}\) electron on the 20-atomic-time base geometry.
These residuals lie within the observed 10-to-20 atomic-time changes.
The calculation keeps the same aligned Hamiltonian and nuclear
propagation lattice. Radial and propagation refinement of the whole
moving history and molecular ionization remain separate.
[Adaptive sweep figure](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp-exterior-history/hdp-adaptive-sweep.pdf)
· [Adaptive replay data](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp-exterior-history/adaptive-sweep-summary.json)

The 7,199-site propagation keeps the 18.011625-bohr face, the
0.0625-atomic-time step, and the prescribed pulse. The localized
right-fragment yields including the localized absorber change from
0.22185155 to 0.21532819 electron for the positive pulse and from
0.25398920 to 0.25974756 for its reversal. The independent C exterior
amplitudes agree with the archived banded solve within
\(1.30\times10^{-13}\) in relative norm after global-phase alignment.
The positive-pulse near-localization event at \(R=20.004\) bohr
moves from \(t=1009.875\) to \(972.0625\) atomic time at the same
spectator radius, with a different minority population. The
localization windows are selected anew for the refined radial state.
The moving-surface ledger on this radial grid remains in refinement.
[Matched-radius propagation](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp-exterior-history/refined-radial/projected-radial-comparison.json)

The independent 7,199-site endpoint calculation now covers all 5,089
exterior cells for each pulse sign. It traces 427 radial nodes and
interpolates the overlap matrices between them. In the distant reversed
tail the first implicit step needed an ordered prolate grid, and the
angular Legendre sums needed higher precision near the axis. Converting
the Legendre coefficients in binary128 to a polynomial in \(\eta\)
recovered the failed terminal traces. The outgoing AIM charge including
the localized absorber is 0.2153281961 and 0.2597475599 electron for the
positive and reversed pulse, respectively. Doubling the spacing between
the sampled endpoint surfaces changes each result by less than
\(10^{-15}\) electron on this state. The separate absorber correction
bound is \(2.05\times10^{-9}\) electron per sign.
[Positive terminal cap](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp-exterior-history/refined-radial/positive-7199.endpoint-s1.json)
· [Reversed terminal cap](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp-exterior-history/refined-radial/reversed-7199.endpoint-recovered-s1.json)

The moving history now extends to the terminal radial cell for both
pulses. With 20-atomic-time geometry outside the adaptive windows and
refinement to 1/4096 atomic time near the sharpest reversed-pulse event,
the normal sweeps are \(+3.35702\times10^{-8}\) and
\(-3.64733\times10^{-8}\) electron. The displaced-volume sweeps differ
from the normal sweeps by \(6.53\times10^{-13}\) and
\(1.74\times10^{-12}\) electron in magnitude. At the sharp event
itself the normal sweep and the integrated signed change of the strip
between surfaces give \(-2.55515\times10^{-10}\) and
\(-2.53305\times10^{-10}\) electron. The raw balances with direct
current and adaptive sweep leave \(-6.14\times10^{-9}\) and
\(+3.94\times10^{-9}\) electron, respectively. A 10-atomic-time
geometry pass gives normal sweeps of \(+2.66559\times10^{-8}\) and
\(-2.96028\times10^{-8}\) electron. The raw direct-current remainders
are \(-1.85\times10^{-9}\) and \(-2.10\times10^{-10}\) electron. All
4,380 added geometry knots per pulse passed the surface, strip and
normal-sweep evaluations.
[Extended signed balances](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp-exterior-history/refined-radial/extended-summary.json)
· [10-atomic-time balance](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp-exterior-history/refined-radial/stride10-summary.json)

#### Half-step moving HD⁺ balance

Halving the nuclear propagation step to 0.03125 atomic time changes
the outgoing AIM numbers at the same exterior face to 0.2154278145
and 0.2598710434 electron. The changes are \(+9.96\times10^{-5}\) and
\(+1.23\times10^{-4}\) electron. The independent C replay of the new
exterior states agrees with the banded calculation within
\(1.90\times10^{-13}\) in relative norm. On each new trajectory the AIM
and localized-projection endpoint numbers differ by less than
\(7.42\times10^{-9}\) electron.
[Matched half-step endpoint and independent replay](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp-exterior-history/refined-radial/half-step-endpoint.json)

The completed moving histories include 33 positive-pulse and 31
reversed-pulse adaptive windows. The direct normal sweeps are
\(+3.00027\times10^{-8}\) and \(-3.25506\times10^{-8}\) electron.
Replacing the projected current and overlap sweep with the independently
integrated current and normal sweep leaves \(-5.70\times10^{-10}\) and
\(+8.27\times10^{-9}\) electron. The displaced-volume derivative
gives the same remainders within \(7.74\times10^{-13}\) electron.
In the reversed pulse, the change in the remainder relative to the
coarser propagation is \(+8.48\times10^{-9}\) electron. A replay
that retains the history's sampled terminal overlap through the
last interval changes the reversed-pulse remainder by
\(-5.56\times10^{-9}\) electron. The 34–41 bohr band accounts for
\(5.36\times10^{-9}\) electron of the original overlap-minus-normal
sweep difference and contributes less than \(3\times10^{-18}\)
with the sampled terminal overlap. The 18–20 bohr band contributes
\(+2.27\times10^{-9}\) in either replay. The cap-representation
diagnostic leaves the independently integrated terminal cap as the
reference and identifies the final history interval and near-cut
sampling as distinct sources of disagreement.
[Both half-step moving balances and provenance](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp-exterior-history/refined-radial/half-step-moving-summary.json)
· [Reversed-pulse radial discrepancy](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp-exterior-history/refined-radial/halfstep-local-diagnose/reversed-sites.tsv)
· [Matched-history terminal diagnostic](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp-exterior-history/refined-radial/halfstep-local-diagnose/reversed-unanchored.json)

Adding 2.5-atomic-time samples at six near-cut radii to the existing
adaptive knots changes the reversed normal sweep to
\(-2.97655\times10^{-8}\) electron. The normal sweep in the refined
windows agrees with direct signed strip integration to
\(1.73\times10^{-11}\) electron. With the matched history cap, the
normal and displaced-volume remainders are
\(-7.54\times10^{-11}\) and \(-8.53\times10^{-11}\) electron.
With the separately integrated cap they are
\(+5.48\times10^{-9}\) and \(+5.47\times10^{-9}\) electron. The
two cap representations differ by \(5.56\times10^{-9}\) electron
on the same trajectory. Both cap values and the sensitivity are
archived.
[Refined sweep and both terminal choices](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp-exterior-history/refined-radial/halfstep-local-diagnose/reversed-terminal-and-sweep-sensitivity.json)

Direct contraction of the archived bound and outgoing amplitudes on the
same terminal AIM surface reconstructs the full moving-overlap cap to
within \(1.5\times10^{-14}\) electron. The positive and reversed
interference terms are \(-1.95\times10^{-9}\) and
\(-9.38\times10^{-10}\) electron, respectively. After bound and
interference subtraction, adding the separately integrated localized
right absorber gives outgoing AIM numbers of \(0.2218515563\) and
\(0.2539892022\) electron, with absorber correction bounds carried
separately.
[Whole-exterior calculation and replay](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp-exterior-history/README.md)
· [Signed terms](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp-exterior-history/signed-exterior-summary.json)

At \(t=1800\), 99.98% of the outgoing probability lies beyond 30 bohr,
the last knot of the original electronic potential tables. Its 1%–99%
radial interval is about 32.26–38.94 bohr. The independently accumulated
absorbed probability is \(5.15\times10^{-12}\) electron. This identifies
the missing electronic geometry for a meaningful endpoint projection.
The available terminal overlaps near 18 bohr cover only
\(9.46\times10^{-8}\) of the outgoing probability. Their correction of
\(3.11\times10^{-15}\) electron cannot be extrapolated to the full
outgoing state.
[Terminal bound and outgoing amplitudes](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_aim_cut_trajectory_2399_with_endpoint.json)
· [Terminal overlap support and missing-probability bound](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_terminal_aim_local_control.json)

An independent prolate two-centre solver extends the clamped electronic
states to 45 bohr and supplies the exact radial sites of the endpoint
projection. Among 1,091 attempted sites, 1,084 arclength traces reach the
outer tail and supply an overlap. The seven failed sites remain explicit
in the report. At the 18.011625-bohr cut, valid sites account for 0.467994
electron of the 0.469025-electron outgoing probability (99.78%). On
those sites the AIM overlap shifts the localized right-fragment number by
\(+6.29\times10^{-9}\) electron. Doubling the overlap grid from 7,200 to
14,400 changes the same contribution by \(1.89\times10^{-8}\) electron.
Consequently the supported correction is below the measured spatial
resolution. The unsupported probability bounds the omitted endpoint
correction by \(1.03\times10^{-3}\) electron. These stationary overlaps do
not require any asymptotic surface-speed derivative.
The 37.131-bohr sample alone accounts for \(0.00103019\) electron of
the missing support. Its explicit trace reaches only \(\xi=1.00000131\),
with saddle derivatives \(\rho_\xi=-6.85\times10^{-21}\) and
\(\rho_{\eta\eta}=2.83\times10^{-14}\).
At five independent anchors from 32.25525 to 38.93775 bohr, increasing to
28,800 nodes again reduces the offset from 0.5 by a factor of four,
to between \(3.53\times10^{-9}\) and \(3.58\times10^{-9}\) in the first
diagonal overlap. This agrees with second-order spatial quadrature
error as the dominant contribution at these anchors.
[Independent prolate solver checks](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_prolate_asymptotic/independent_prolate_summary.json)
· [Exact-site terminal overlap ledger](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_terminal_geometry_full2399/comparison.json)
· [28,800-node anchor refinement](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_terminal_geometry_full2399/control_n28800_openmp.json)
· [Stalled endpoint traces](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_terminal_geometry_full2399/arc_stiff_diagnostics.json)

An implicit graph march with long-double density derivatives recovers all
seven failed slices. At 37.131 bohr the Green residual is
\(-5.83\times10^{-16}\) hartree, and refining the graph at fixed overlap
quadrature changes its overlap entries by at most \(2.23\times10^{-16}\).
Five regular overlapping controls agree with the arclength method within
\(1.34\times10^{-15}\) in the overlap entries. An additional 201 exact
sites extend the terminal calculation to 49.97625 bohr, with Green
residuals no larger than \(6.11\times10^{-15}\) hartree. Together the
methods cover 1,292 distinct sites beyond the 18.011625-bohr cut, leaving
\(1.08\times10^{-10}\) electron of the outgoing probability uncovered.
The AIM right-fragment correction on this support is
\(+6.29\times10^{-9}\) electron, below the measured nested spatial
quadrature change of \(1.89\times10^{-8}\). The endpoint comparison uses
the 2,399-site trajectory, with no radial interpolation, and retains
its separate absorber correction bound of \(5.15\times10^{-12}\) electron.
[Implicit recovery and regular controls](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_terminal_geometry_full2399/implicit_recovery_final.json)
· [Extended endpoint overlap comparison](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_terminal_geometry_full2399/comparison_extended.json)

A third overlap rule uses 28,800 knots throughout the 1,292-site
endpoint. The implicit solver passes at 1,290 sites. The two outer sites
with failed implicit brackets pass the independent arclength trace, with
Green residuals smaller than \(4.8\times10^{-15}\) hartree. The
right-fragment correction falls from \(+6.2937\times10^{-9}\) to
\(+1.5732\times10^{-9}\) electron, a factor of about four. The latest
same-support quadrature change is \(4.7205\times10^{-9}\) electron.
Together with the previous grid doubling, this makes second-order
overlap quadrature the observed limit on resolving the endpoint
correction. The uncovered outgoing probability remains
\(1.0843\times10^{-10}\) electron.
[Full 28,800-knot endpoint comparison with arclength fallback records](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_terminal_geometry_full2399/comparison_n28800.json)

The reversed pulse also has a 28,800-knot endpoint at the 18.011625-bohr
cut. The full propagated state selects the surface and the projected
outgoing state supplies its population. The implicit solver passes at
1,276 sites, and the arclength solver recovers the remaining 16. The
AIM correction to the right-fragment projector is
\(+1.81\times10^{-9}\) electron on the covered support. The nested
spatial change is \(5.42\times10^{-9}\) electron, the uncovered
outgoing probability is \(1.08\times10^{-10}\) electron, and total
absorbed probability bounds the separate absorber correction by
\(5.17\times10^{-12}\) electron. At the same 2,399-site grid and
0.0625-a.u. step, the localized outgoing pairs are
\((0.24803013,0.22185155)\) for the positive pulse and
\((0.21596521,0.25398920)\) for its reversal. The endpoint overlap
check and the nuclear crossing history constrain different parts of the
whole moving-exterior balance.
[Reversed endpoint overlap comparison](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp-reversed-cut-check/endpoint-balance.json)
· [Matched bound-subtracted projections](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp-reversed-cut-check/matched-projections.json)

The high-resolution trace workspaces now live on the heap. On the default
OpenMP worker stacks at 28,800 knots, all five arclength controls return
identical overlaps and Green residuals, and all twelve implicit controls
complete. The previous OpenMP stack exhaustion no longer limits this run.
[Arclength controls](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_terminal_geometry_full2399/control_n28800_default_stack.json)
· [Implicit controls](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_terminal_geometry_full2399/implicit_n28800_default_stack.json)

The axial saddle test now retains scale invariance at low density. Once
\(\rho_\xi<0\) and \(\rho_{\eta\eta}>0\) hold at the saddle, both terms in
\(2\rho_\xi-(1-\eta^2)\rho_{\eta\eta}\) have the same negative sign.
The trajectory slope depends on a ratio of derivatives. A common positive
density rescaling cancels out of that ratio. The former absolute cutoff
rejected a control scaled by \(10^{-16}\). With the saddle signs and
finite derivative ratios, it returns the same saddle coordinate and
agrees in the rescaled overlap within \(6.56\times10^{-15}\).
[Unscaled control](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_saddle_scale_control/new_reference.json)
· [Rescaled control](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_saddle_scale_control/new_scaled.json)

The first refined dissociation reference uses a sparse shift-invert
operator for the bound and outgoing projection. A separate banded
\(LDL^{\mathsf T}\) inertia count just above and below the threshold
checks the bound-state count. At 2,399 sites the 23-state projection
repeats the direct band eigensolver results, and refinement to 7,199
sites at \(\Delta t=0.0625\) keeps the same count. Near the 18-bohr cut
the outgoing pair is \((0.25475,0.21533)\) for the positive pulse and
\((0.21040,0.25975)\) for its reversal. The change under radial and time
refinement needs to be carried into comparisons with the moving surface.
[Refined finite-difference channel projectors](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_dissociation_refined_projectors.json)

At 9,599 sites and \(\Delta t=0.03125\), the positive-pulse pair is
\((0.255181,0.215120)\), and the reversed pair is
\((0.210233,0.260142)\). An independent 8,192-point Fourier propagation
at the same time step gives exterior plus absorbed populations
\((0.255618,0.214765)\) and \((0.209934,0.260523)\), respectively.
The two references agree on which branch is favored for each pulse. The
largest difference between the reported pairs is \(4.38\times10^{-4}\)
electron. The Fourier report uses its exterior populations directly.
[Finer finite-difference projectors](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_dissociation_fine_time_projectors.json)
· [Independent Fourier refinement](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_dissociation_fourier_refinement.json)

For a separated-fragment control, propagate atomic hydrogen with its
physical electron–proton reduced mass and the same pulse. At a flux face
near 80 bohr the net outgoing probability changes from 0.1814726 to
0.1813944 at \(\ell_{\max}=10\) and 12 with \(\Delta t=0.25\).
Halving the time step at \(\ell_{\max}=10\) gives 0.1805895. The raw
norm residual is at most \(2.41\times10^{-13}\) in the angular series,
and the raw regional balance residual is at most \(2.86\times10^{-15}\).
The surviving bound and signed outgoing components are computed
separately. Assigning a precision atomic yield requires further time
refinement. The molecular ionization channel remains open.
[Separated atomic hydrogen continuum control](../rfwb-finite-core-dissociation/build/atomic-hydrogen-pulse/refinement_summary.md)

The full-history cut export repeats on the threefold-refined radial grid
with the same physical cut faces. At the 18.011625-bohr face the net
localized right-channel crossing changes from 0.22144326 on the 2,399-site,
0.125-a.u. lattice to 0.21532756 on the 7,199-site, 0.0625-a.u. lattice.
At both resolutions the bilinear cut moments reconstruct the direct
localized-channel crossing at each step within \(2.8\times10^{-19}\)
electron. The arithmetic and propagation refinements give separate scales
for the moving-basin comparison.
[Matched-cut refined trajectory and endpoint](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_aim_cut_trajectory_7199_matched_with_endpoint.json)

The transport driver now obtains the initial ground eigenpair from the same
sparse band Hamiltonian. The shift-invert eigensolver targets the eigenvalue
nearest a shift below a Gershgorin lower bound. On the 2,399-site control
the ground energy differs from the earlier banded eigensolver by
\(1.11\times10^{-16}\) hartree and the eigenvectors, aligned by global sign,
differ by \(2.57\times10^{-14}\) in norm. The two fixed-plane population
changes agree to \(6.94\times10^{-18}\) electron.
[Ground-solver comparison](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/hdp_ground_solver_comparison.json)

In the 1800-a.u. runs, the worst raw channel balance residual is
\(3.21\times10^{-14}\). That check holds even on the 599-point grid,
whose HD⁺ free kinetic band ends at \(0.167\) hartree, below the nominal
\(0.342\)-hartree excess of one high-frequency photon. At a fixed time step
of 0.125 a.u., refining from 1199 to 2399 points reverses the HD⁺ branch preference.
The independent [Fourier/Strang driver](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/isotope_channel_spectral.py)
gives \((0.25559,0.21475)\) for \((\mathrm H+\mathrm D^+,\mathrm H^++\mathrm D)\)
with the specified pulse, and \((0.20992,0.26049)\) with its sign reversed.
The two Fourier rules differ by at most \(9.2\times10^{-5}\) in the reported
positive-pulse channel probabilities. The sign-reversed H₂⁺ control exchanges
the two channel populations. The finest finite-difference and Fourier HD⁺
results agree on the preferred branch for each pulse sign, and still differ
by up to 0.0081 in individual yields. Use the Fourier result as a reference
within the aligned two-state model. It leaves the full moving AIM check open.

## Common action for fermionic and bosonic matter

Choose the charges, masses, kinetic models, and statistics, and fix a field convention.
For \(\mathbf E=-\nabla\phi-\dot{\mathbf A}/c\) define
\(D_t=\partial_t+iq_s\phi/\hbar\) and
\(\boldsymbol\Pi_s=-i\hbar\nabla-q_s\mathbf A/c\). The time derivative term is
\(i\hbar[\chi_s^\dagger D_t\chi_s-(D_t\chi_s)^\dagger\chi_s]/2\).
For a Dirac species subtract the Hermitian spatial Dirac kinetic term and the rest mass
term. For a nonrelativistic species subtract
\((\boldsymbol\Pi_s\chi_s)^\dagger(\boldsymbol\Pi_s\chi_s)/(2m_s)\).
Spin and statistics are declared for each actual species. The same gauge derivative
works for a Schrödinger boson. Add the Gaussian-units field term
\((|\mathbf E|^2-|\mathbf B|^2)/(8\pi)\) and whatever additional interactions the model
declares. Vary the scalar potential to get minus the charge density, and vary
\(\mathbf A\) to get the electric current divided by \(c\). In the Schrödinger term,
vary both factors of \(\boldsymbol\Pi_s\chi_s\) to get the symmetrized mechanical current.
The [Wolfram source test](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/chemical_action_source.wls)
checks both charges and currents and their gauge transformation using exact arithmetic.

In Coulomb gauge, keep the scalar-dependent terms on a region \(\Omega\). Apply integration
by parts to \(u=\phi\), \(\mathbf v=\nabla\phi\). The volume term is
\(-\phi\Delta\phi/(8\pi)\), and the surface term is
\(\phi\partial_n\phi/(8\pi)\). On \(-\Delta\phi=4\pi\rho_q\) the volume piece combines with
\(-\rho_q\phi\) to give \(-\rho_q\phi/2\). The electric cross term uses
\(u=\phi,\ \mathbf v=\dot{\mathbf A}\). Its volume term vanishes by Coulomb gauge and
its surface term is \(+\phi\dot{\mathbf A}\cdot n/(4\pi c)\).
The source test independently integrates each term on a finite box where both surface
terms are nonzero. A whole-space pair Hamiltonian follows when the corresponding outer
flux vanishes, with the chosen self-interaction convention. For a regional balance keep
these terms and the moving-surface element. For a field-dependent no-pair projector,
vary the projector with the field as in the projected-action calculation above.

The [H₂⁺ action driver](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/molecular_action_source_ledger.c)
evaluates the Dirac terms, prescribed Gaussian nuclear field, and top, floor, and cylinder
terms on the same patch geometry in an order-10 two-state basis. At quadrature order 16,
the field action is \(0.0796867989258\) in atomic units. The all-face integration-by-parts
identity differs from the direct field integral by \(2.81\times10^{-12}\) atomic units
of action. The direct scalar-potential variation differs from the electron-density
contraction by \(-4.38\times10^{-14}\) in the declared test-function normalization.
The nuclei lie outside the patch and their sampled Gaussian densities underflow.
Their potential and electric field enter throughout the patch.

## Operator construction at fixed mode resolution

Choose a finite set of fermion modes \((f_i,f_i^\dagger)\) and boson modes
\((b_j,b_j^\dagger)\), including mobile nuclei of the corresponding species and transverse
photons where required by the regulator. The fermion Witt pairs obey
\(\{f_i,f_j^\dagger\}=\delta_{ij}\); the boson operators obey
\([b_i,b_j^\dagger]=\delta_{ij}\). Use one stated ordering across fermionic species.
Even observables have the same physical contractions under an equivalent ordering.
The auxiliary spacetime Witt factors encode the coefficient tensors with the physical
metric restored in the contraction. Physical fermion parity is the parity of the
matter operators.

For a finite polynomial observable, move the creation operators to the left and
apply the canonical relations at each interchange. The contraction term shortens the
word, and the reordered term has fewer inversions, so the reduction terminates.
For \(M_F\) fermion modes, the result spans at most \(4^{M_F}\) normal monomials.
In ordinary Fock space \(\prod_i(1-f_i^\dagger f_i)\) projects onto the vacuum.
Multiplying this projector by any ordered creation string on the left and any
annihilation string on the right produces a matrix unit between occupation states.
The algebra therefore spans all \(2^{M_F}\)-dimensional Fock matrices and the
normal form is faithful. For the boson Weyl algebra use \(b^\dagger=z\) and
\(b=\partial_z\) on polynomials. If a normal form \(\sum_\nu P_\nu(z)\partial^\nu\)
annihilates every polynomial, apply it coefficientwise to the formal
\(\exp(z\cdot t)\). Dividing by that series gives \(\sum_\nu P_\nu(z)t^\nu=0\),
so every coefficient vanishes. This gives a faithful operator construction for any
finite polynomial at the chosen mode resolution.

Taking a joint state expectation contracts its moments with the normal-form
coefficients. Computing a moving regional observable additionally evaluates its
coefficients on the same region and retains their time derivative.
The state supplies the moments needed by the observable and by its time evolution.
For a two-body Hamiltonian, the commutator with a two-body observable can expose a
three-body moment. Interacting matter and fields can expose joint moments even
when their separate marginals are known. A finite photon matrix requires a cutoff
check for the particular products sampled. Exact CCR on a finite-dimensional
space would give a trace-zero commutator equal to the nonzero trace of the identity.
The algebraic construction isolates the remaining physical work of solving the
coupled state, imposing the field constraints, and controlling the regulator and
spatial limits.

### Joint quantum-nuclear and photon dipole calculation

The aligned two-surface model supplies a quantum radial coordinate \(R\)
and a localized electronic channel at each \(R\). Take the pulse
operator \(D=\partial H_{\rm matter}/\partial F\) from that same
Hamiltonian. Use it to couple one transverse photon oscillator of
frequency \(\omega\) and coupling \(g\). The dimensionless oscillator
amplitudes act on the same joint state as the matter operators. In
atomic units write
\[
 H(F)=H_{\rm matter}+F D+
 \omega(b^\dagger+gD/\omega)(b+gD/\omega).
\]
Here \(D\) commutes with the photon operators. Multiplying out gives
\(\omega b^\dagger b+gD(b+b^\dagger)+g^2D^2/\omega\).
The square is nonnegative for \(\omega>0\); the dipole-squared term
and the interaction use the same retained \(D\). This implements a
long-wavelength one-mode model with nonrelativistic electronic
surfaces. It adds a dynamical quantum field to the finite-mass
calculation. A Dirac state, spatial Maxwell stress, and an electronic
continuum still need to be included for the full flagship.

With treatment of the boundary absorber deferred, vary
\[
 S=\int dt\,\left[\tfrac i2
 \big(\Psi^\dagger\dot\Psi-\dot\Psi^\dagger\Psi\big)
 -\Psi^\dagger H(F)\Psi\right].
\]
For variation with respect to the bra, take \(v=\delta\Psi^\dagger\)
and \(u=\Psi\). Integrating \(\dot v u\) gives
\[
 \int_{t_a}^{t_b}\!\delta\dot\Psi^\dagger\Psi\,dt
 =[\delta\Psi^\dagger\Psi]_{t_a}^{t_b}
  -\int_{t_a}^{t_b}\!\delta\Psi^\dagger\dot\Psi\,dt .
\]
Fix the endpoint variations and combine the two kinetic terms to get
\(i\dot\Psi=H(F)\Psi\). The numerical exterior uses a separate
\(-iW\) absorber. With \(n_\gamma\) retained photon levels and the top
occupation projector \(P_{\rm top}\), multiplication of the truncated
ladder matrices gives
\([b,b^\dagger]=1-n_\gamma P_{\rm top}\). Hence the mode expectation
obeys
\[
 \frac{d\langle b\rangle}{dt}
 =-i\omega\langle b\rangle-ig\langle D\rangle
  +ig n_\gamma\langle DP_{\rm top}\rangle-\langle Wb+bW\rangle .
\]
Evaluate the dipole moment, finite photon-space term, and absorber
term directly from the propagated state. Compare their integrals with
the mode expectation difference between archived endpoints. In the
equal-mass control the combined operation that exchanges the two
electronic channels and sends \(b\mapsto-b\) preserves the undriven
Hamiltonian and sends \(D\mapsto-D\). When the initial dressed state is
even, reflection therefore supplies the reversed-pulse trajectory.
[Joint-state propagator](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/isotope_quantized_dipole.py)
· [Exact finite-matrix checks](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/isotope_quantized_dipole_checks.wls)

The first full-pulse HD⁺ pilot uses 599 radial sites and three photon
levels. The mode expectation difference and its integrated right-hand
side agree within \(3.07\times10^{-16}\). The raw energy remainder
after pulse work and absorber energy change is
\(-5.58\times10^{-14}\) hartree. With coupling set to zero, the
archived two-surface solver independently reproduces the fragment
populations and radial currents at the three matched cuts within
\(2.24\times10^{-17}\) probability. At this radial spacing the
finite-difference kinetic band is narrower than the excess energy
from the high-frequency pulse component. Use this run as an action
and implementation check. Fragment yields require the finer lattice.
[Full-pulse HD⁺ pilot](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/joint-quantized-dipole/HDp-sign1-ph3-g0.0004.json)
· [Decoupled comparison](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/joint-quantized-dipole/zero-coupling-comparison.json)
· [Wolfram exact algebra result](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/joint-quantized-dipole/exact-algebra.json)

At 1,199 radial sites the first three-photon-level full-pulse runs
for both ions reach the exterior. The largest mode-equation
remainder is \(8.57\times10^{-16}\) and the largest energy remainder
after pulse work and absorption is \(1.29\times10^{-13}\) hartree.
The H₂⁺ discrete reflection and pulse sign identities hold exactly
for the assembled operators. The HD⁺ five-photon-level coarse
trajectory's photon-reduced density gives a resolved electronic
surface at 23 sampled separation-time pairs. Those are conditional
surface and current checks. A moving regional balance requires the
intervening surface motion and all faces.
[Finer H₂⁺ run](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/joint-quantized-dipole/H2p-sign1-n1199-ph3-g0.0004.json)
· [Finer HD⁺ run](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/joint-quantized-dipole/HDp-sign1-n1199-ph3-g0.0004.json)
· [Photon-reduced conditional surfaces](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/joint-quantized-dipole/HDp-ph5-surfaces.json)

The relativistic transition check uses finite-Gaussian clamped H₂⁺
at \(R=2\) bohr. The coordinate commutator gives
\(\langle g|c\alpha_z|u\rangle=i(E_g-E_u)\langle g|z|u\rangle\).
The operator on the left is integrated directly from both components
of the two Dirac spinors. After fixing the relative phase by making
\(\langle g|z|u\rangle\) positive, the two sides agree to
\(1.83\times10^{-10}\) in atomic units. The measured transition
moment is \(1.04993349\) bohr and the gap is \(0.43508881\) hartree.
[Direct Dirac transition moments](../rfwb-spacetime-basin-balance/build/papers/spacetime-basin-balance/joint-quantized-dipole/dirac-R2-b8-q10-H2p.json)

The [molecular Witt comparison](../rfwb-spacetime-basin-balance/build/molecular-witt-ledger/molecular_witt_ledger_wl.json)
uses the full symmetric Dirac tensor on the order-12 H₂⁺ patch, with all
four cap and traction components. The C calculation integrates row-resolved
mixed-tensor moments with the actual face conormals. The Wolfram calculation
contracts their Witt encodings in the four-mode exterior representation using
the physical metric. All 15 checks pass. The largest difference in integrated
face vectors is \(1.60\times10^{-12}\) hartree and the two regional residual
vectors agree within \(1.72\times10^{-12}\) hartree. The controls detect both
an omitted index lowering and a reversed temporal term in the moving conormal.
This comparison covers the matter tensor and the prescribed Lorentz source
on the bounded patch.

## Projective spacetime replay

The physical even spacetime algebra maps exactly to Lengyel's opposite-signature
projective algebra. The current and stress contract with the same oriented faces as
in the Witt ledger. The native Wolfram replay checks the boost, rotation and translation
on all 32 exterior basis blades and reproduces 100 archived stress-flux components
at five cavity samples. A pair of uniform electromagnetic fields illustrates how the
signed orientation can differ while the full stress-energy tensor stays identical.
The calculation uses a supplied finite-cavity state and stress tensor.
[Derivation and replays](AIM_GRAPHICS_MAP.md#projective-spacetime) ·
[Teaching plates](build/flagship-moving-atom/visuals/lengyel-spacetime-bridge.pdf)

## Exactness and symmetry

Prefer exact algebra, closed-form integrals, and controlled single-center or few-body
references before finite-basis, quadrature, screening, and correlation approximations.
Record the first approximation needed by each observable and compare with the
previous rung where available. Inventory the one- and two-electron kernels against
libcint, Libint2, and the relevant OpenMolcas and Dalton backends. The state, basis,
operator, normalization, coordinate conventions, and derivative order must agree.
Use Bader's printed quantities as the regional acceptance tests.

Enumerate symmetry representatives of basis integrals, states, critical events,
and integration faces. Establish that the symmetry acts on the actual fields and
state, the operator, and the boundary and its motion. Transform the tensor, current,
area element, and orientation together. Use independent duplicate evaluation to
test a new projection. Subsequent calculations evaluate only the representatives.

## Order toward the goal (maintainer, 2026-12-04: "great plan")

1. Ship 1.7.0.
2. Review and merge the spinor code (after the indices and property engine, the order agreed earlier).
3. Currents and magnetic fields in the library.
4. The mean-field projector question (running in Lean).
5. Quantum nuclei beyond two-proton systems.

A coverage page on the site shows what is and is not done, and is updated as pieces land.
