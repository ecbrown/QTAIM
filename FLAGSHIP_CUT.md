# A moving AIM surface in H₂⁺ and HD⁺

**AIM studies 1.9.0 · Flagship pilot · December 2026**

How does a moving interatomic surface record transport when the electron obeys
the Dirac equation and the nuclear separation is a quantum coordinate? We replay
the same driven experiment for H₂⁺ and HD⁺. Each ion supplies its own state,
electron density, and moving surface. The comparison connects cap changes,
currents, surface sweep, and local equation sources on the same trajectory.
In this experiment the sweep of the top boundary accounts for about 35%
of its relative outward electron transport in both ions. Omitting the
sweep leaves a discrepancy near \(4\times10^{-3}\) electron per ion.

The state is multicomponent. The partition uses the relativistic one-electron
marginal, while the standard MC-QTAIM construction weights and sums the
one-particle densities of the quantum species. The contribution here is a
paired, reproducible moving-region calculation with a four-component Dirac
electron, a quantum nuclear coordinate, and one reciprocal quantized spatial
mode. Relativistic AIM basin definitions and relativistic density topology
have their own established literature. [MC-QTAIM foundations](https://arxiv.org/abs/2204.09604)
· [Relativistic AIM basin definitions](https://pubmed.ncbi.nlm.nih.gov/40626476/)

## The two calculations

Both ions use seven nuclear separations from 1.8 to 2.4 bohr, a nonrelativistic
directed radial nuclear kinetic operator, and six bound and six positive-energy
Dirac box spinors per site. The field retains three occupation levels in the
\(\mathrm{TM}_{E10}\) mode. Neighboring radial sites couple through overlaps
in the common nuclear center-of-mass frame. The pulse has frequencies 0.435
and 0.798 atomic units, amplitude 0.025 per component, and duration 100 atomic
time units. The step is 0.025. The local moving patch is replayed from time
45 to 45.5.

Writing \(\psi_{in}\) for the spinor at site \(i\) and field occupation \(n\),
with the nuclear quadrature weight absorbed into its amplitude, the surface
selector and electron number current are
\[
 \rho(\mathbf r,t)=\sum_{i,n}\psi_{in}^{\dagger}\psi_{in},\qquad
 \mathbf j(\mathbf r,t)
   =c\sum_{i,n}\psi_{in}^{\dagger}\boldsymbol{\alpha}\psi_{in}.
\]
The zero-flux equation \(\nabla\rho\cdot\mathbf n=0\) selects the
instantaneous top surface. Its velocity \(v_n\) enters the relative
current as \(\mathbf j\cdot\mathbf n-\rho v_n\).

For a density \(f\), current \(\mathbf F\), and source \(s\), integrate
\(\partial_t f+\partial_a F^a=s\). Spatial integration by parts uses
\(u=1\) and \(dv=\partial_a F^a\,d^3r\). The volume term containing
\(\partial_a u\) is zero and the outward term is
\(\int_{\partial\Omega}n_a F^a\,dS\). The moving cap derivative gives
\[
 \frac{d}{dt}\int_{\Omega(t)} f\,d^3r
    =\int_{\Omega(t)}\partial_t f\,d^3r+
      \int_{\partial\Omega(t)}f v_n\,dS .
\]
Substituting the local equation gives the time-integrated balance
\[
 \left[\int_{\Omega(t)}f\,d^3r\right]_{t_0}^{t_1}
 +\int_{t_0}^{t_1}\!\int_{\partial\Omega(t)}
       (\mathbf F\cdot\mathbf n-fv_n)\,dS\,dt
 =\int_{t_0}^{t_1}\!\int_{\Omega(t)}s\,d^3r\,dt .
\]
The archived calculation gives both caps, ordinary top flux, signed top
sweep, fixed floor flux, and fixed cylinder flux. These terms are reported
before any source correction.

## Comparison

| Observable on the driven moving patch | H₂⁺ | HD⁺ |
| --- | ---: | ---: |
| Axial displacement of the zero-flux surface, bohr | −0.0412733 | −0.0410270 |
| Ordinary outward top current, electron | +0.00750988 | +0.00741726 |
| Outward top sweep, electron | +0.00398019 | +0.00395060 |
| Raw charge balance, electron | −7.81192e−5 | −7.89218e−5 |
| Charge remainder including the separately evaluated spectral source, electron | −6.10e−10 | −5.74e−10 |
| Raw clamped electronic energy balance, hartree | +1.52483e−4 | +1.51916e−4 |
| Clamped electronic energy remainder including its spectral source, hartree | −3.23e−11 | −1.53e−11 |
| Terminal positive-energy box occupation | 3.04197e−4 | 3.07410e−4 |

The table uses eight radial panels. The displacement is measured in the nuclear
center-of-mass frame of each ion. Reflection fixes the undriven H₂⁺ symmetry
plane. The drive moves the electron surface in this replay.

The measured top sweep contributes 34.64% and 34.75% of the relative
outward charge through that face. A replay that keeps the same current,
caps, and source while omitting the moving-surface term gives remainders
\(-0.00398019\) and \(-0.00395060\) electron. This compares two balances
on exactly the same trajectories. It demonstrates how much transport
the static-surface form would miss in this driven multicomponent
relativistic-electron calculation. The sweep follows from moving-domain
kinematics. The paired measurement and executable balance are the result.

The distinctly larger raw balances show the effect of the projected
equation source. The reported electronic energy includes the static
nuclear Coulomb potential in the clamped operator. It is a regional
electronic contribution. The full action has additional nuclear,
electromagnetic and interaction terms.

### Axial momentum and operator sensitivity

On the sixteen-panel HD⁺ rule, the axial cap change plus relative outward
flux is \(-0.04372351\) atomic units. Evaluating the spatial Dirac operator
directly changes the integrated spectral source by
\(-4.69846\times10^{-8}\) atomic units. The spatial-operator remainder is
\(+2.81\times10^{-10}\) atomic units. For H₂⁺ the spatial-operator
remainder is \(-1.99\times10^{-10}\) on twelve panels.

Define \(D=H_{\rm spatial}\psi-H_{\rm spectral}\psi\) and
\(q=i\partial_t\psi-H\psi\). The change in \(q\) is \(-D\).
For \(w=p_z\psi=-i\partial_z\psi\), the product rule gives
\[
 [p_z,H_{\rm spatial}]\psi
   =-i\partial_z(V\psi)+iV\partial_z\psi
   =-i(\partial_z V)\psi.
\]
This term contributes the force density \(-\rho\,\partial_z V\).
The difference of the remaining sources is
\[
 -\operatorname{Im}\big[(p_z\psi)^\dagger D+\psi^\dagger p_zD\big].
\]
The magnitude bound obtained by applying Cauchy–Schwarz at the HD⁺
quadrature nodes and integrating there is \(5.55\times10^{-7}\) atomic
units. The signed correction is smaller because contributions cancel
across the region. The reported momentum is the clamped canonical
axial component.

### Refinement and interpretation

Keeping five nuclear sites and four bound spinors, adding four
positive-energy box spinors raises end-of-pulse box occupation from
\(1.2455\times10^{-4}\) to \(2.8341\times10^{-4}\) in H₂⁺ and from
\(1.5211\times10^{-4}\) to \(2.8541\times10^{-4}\) in HD⁺. The local
field-and-drive charge source changes by about 3% for both ions.
Asymptotic ionization requires escape from both nuclei and independent
estimates of the surviving bound fragment channels.

Holding the 1.8–2.4-bohr nuclear domain fixed and halving the spacing
from 0.10 to 0.05 bohr changes the six-spinor joint ground energies by
2.46 and 1.81 millihartree. The continuum coverage, the nuclear lattice,
and the integration of the local balance have distinct errors that
must each be checked before interpreting a difference as an isotope yield.

The transverse mode has only \(E_z\) and \(B_\phi\). Its axial momentum
density vanishes and the axial stress flux through the top and floor
cancels by symmetry. The vacuum-subtracted Maxwell energy of that
mode was also checked on the archived moving graph. Its raw regional
remainder is about \(-3\times10^{-13}\) hartree for each ion on this pulse.

## Replay and flagship-followup

The archive contains the frozen operators, sampled complex spinor
coefficients and rates, radial links, moving surface and signed balance
reports. The public replayer starts from the frozen Hamiltonian's
ground state and propagates both systems with a separate sparse direct
Cayley solve. It checks the sampled states and terminal box occupation.
The supplied regional reports record the native spinor and spatial
quadratures. Regenerating those quadratures from a new spline basis is
a separate calculation.

The [flagship-followup](FLAGSHIP_FOLLOWUP.md) carries asymptotic channel
verification, nuclear rotations and recoil, multimode and longitudinal
electromagnetic fields, the full moving action and stress, and their
Lengyel spacetime presentation.
