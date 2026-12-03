# Fixed-axis static-field QTAIM rung

This is the agreed next waypoint after the zero-field finite-mass baseline. The first field comparison keeps the
molecular axis fixed in the body frame. A field-dressed rotational state in the laboratory frame is a separate later
problem because it also changes the molecular orientation distribution.

## Physical comparison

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

## Orientation and expected symmetry controls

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

## Classical nuclei, quantum nuclei, and spin statistics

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

## Triple-stack implementation and publication gates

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

## Follow-on: connect H₂⁺ bond formation and dissociation to the IAS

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

## Demonstrate a topology–reaction link before using an optimizer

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

Only after this correlation study should time-dependent field optimization begin. An open-loop pulse problem can use
PMP/adjoint propagation for a fixed initial state and objective such as dissociation yield with fluence and ionization
penalties. HJB is the natural route to a state-feedback policy through its value function, but direct gridding of the
full electron–nuclear wavefunction state is computationally impractical (a dimensionality-based inference); a reduced
state would first need validation. Both
methods require a defined objective and dynamics, and neither supplies the topology–reaction correlation. Critical-point
creation or loss can also make topology observables nonsmooth, so any gradient-based controller must be checked across
those events or use smooth, validated descriptors there. A 1D collinear H₂⁺ calculation using time-dependent surface
flux demonstrates how to separate dissociation and dissociative-ionization channels, but its soft-core model is not
the 3D Coulomb/QTAIM result required here ([Gong et al., arXiv:1410.1916](https://arxiv.org/abs/1410.1916)).

## HD⁺ tests whether the surface mechanics generalizes beyond a symmetry plane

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

The comparison separates the sources of asymmetry: field-free clamped-nucleus H₂⁺ has a planar IAS by inversion
symmetry; finite-mass field-free HD⁺ can acquire a displaced and curved IAS from its non-BO mass asymmetry; and a
longitudinal field can produce an asymmetric IAS for H₂⁺ as well. Verify curvature from the full density rather than
assuming it. Compare HD⁺ field response with its own zero-field baseline, and compare its mass-driven curvature with
the field-driven H₂⁺ curvature. The zero-flux equation itself does not change, but the surface geometry, local normals,
and mechanical integrals do. If the nuclear wavefunction is quantum mechanical, state whether the topology is for a
fixed-$R$ conditional $\rho_{e\mid R}$, a body-frame average, or a later all-particle $\Gamma_{\mathrm{MC}}$; these
fields do not define the same basins.

This follows Bader's geometry-independent subsystem mechanics ([J. Chem. Phys. 73, 2871 (1980)](https://doi.org/10.1063/1.440457)). For the control distinction, see the quantum-control PMP tutorial by Boscain, Sigalotti, and Sugny ([PRX Quantum 2, 030203 (2021)](https://doi.org/10.1103/PRXQuantum.2.030203)) and the quantum-feedback HJB derivation by Gough, Belavkin, and Smolyanov ([J. Opt. B 7, S237 (2005)](https://doi.org/10.1088/1464-4266/7/10/006)).

## Existing research prototypes and release gates

RFwB already has the relevant prototypes: `tools/research/rscan_h2p.py` scans the BO H₂⁺ density and basin properties
over $R$ and a small set of axial fields; `tools/research/ias_h2p.py` traces the curved meridional IAS and checks
its stress-traction force integral against the basin-volume Ehrenfest force; `tools/research/field_h2p.py` computes
the fixed-$R$ field response. Audit these results before writing a duplicate calculation. The present `rscan_h2p.py`
source configures 19 $R$ values through 12 bohr, while the matching `build/papers/rscan-h2p-2026-11-30/h2p_rscan.json`
contains 54 records (18 $R$ values × 3 fields) and reaches only 10 bohr. Reconcile or complete that output before
calling the dissociation scan complete; it also records topology-coverage gaps that must stay visible.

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
