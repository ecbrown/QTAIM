# L_SM regional action under K1 to K3 (derivation supplied by an outside AI assistant; unreviewed)

Status: recorded for 1.12.0 item 3. The Lean statements below were built (`lake build QtaimProofs.NonAbelianGauge`, zero errors) and are **not** in `lean/approvals.json`; they read "Lean checks the proof" until the maintainer approves them. The field-theory claims are argued, not proved.

Conventions: signature (+,-,-,-); slice density rho_u = u_mu J^mu / c; scalar rho_S; proper density rho_prop; marks M1 to M5; axioms K1 to K3.

## 1. K1 for L_SM
G_SM = SU(3)_c x SU(2)_L x U(1)_Y. L_SM^(alpha) = L_YM + L_ferm (Hermitian-symmetrized) + L_Higgs^(alpha) + L_Yuk + L_theta, with the divergence term alpha Box(H^dagger H) in the Higgs sector. Integration by parts over a worldtube gives the boundary flux B_SM^mu = B_Higgs + B_ferm - B_YM + B_theta. Yukawa terms have no derivatives and add no flux; L_theta is a total divergence and changes the regional action only by a boundary term.

On shell: (L_ferm + L_Yuk) = 0 pointwise. What remains is (1/2) sum_k (E_k^2 - B_k^2) + (1/2 + alpha) Box rho_H + lambda (rho_H^2 - v^4/4) + Yukawa source terms + d_mu K_CS^mu, with rho_H = H^dagger H.

## 2. Four results
- **SM-1 Higgs doublet.** K2 on the slice pins alpha = 0 (FP-06 on C^2). With alpha = 0, a local real rescaling delta H = eps H cancels every SU(2)_L x U(1)_Y potential (Lean: `nonabelian_scaling_channel`), leaving the boundary integrand -eps (grad rho_H . n + v_n d_t rho_H). On a fixed boundary or in a stationary state, closure for every eps is grad(H^dagger H) . n = 0. Needs localized sources or T^3 for Morse critical points.
- **SM-2 Chiral fermions.** The first-order amplitude channel is empty (FP-26), and for chiral states gamma_5 psi = s psi, rho_S = rho_P = 0, so rho_prop = 0 everywhere (Lean: `chiral_proper_density_vanishes`), while rho_u = psi^dagger psi stays positive. Consequence for the project: rho_prop is not valid in general across L_SM, and inside L_chem it has creases on null-current loci.
- **SM-3 Gauge-invariant populations.** Non-singlet color and weak currents obey covariant, not ordinary, continuity; their regional integrals are not gauge invariant. Only G_SM singlets (baryon, lepton number, and electromagnetic charge after symmetry breaking) give basin populations.
- **SM-4 Yang-Mills and theta.** The on-shell gauge density (E^2 - B^2)/2 is not zero, so the FP-32, FP-33, FP-43 obstructions hold for all three gauge factors.

## 3. Reduction to chemistry
- Confinement below Lambda_QCD: free-boundary variation closes the first-order current channel into the MIT bag condition, which inverts M5 (closed color-singlet hadrons, finite-size nuclei).
- Z0 exchange below M_Z: the two-component Pauli contact term has the amplitude boundary term (i/2)(<psi, sigma delta psi> - <sigma delta psi, psi>), which vanishes for delta psi = eps psi (Lean: `pauli_pv_amplitude_cancels`). The zero-flux surface of rho is unchanged and the parity-violating energy shift is additive over atoms.

## 4. Standing table
| Sector | Order | M1 | M2 | M3 | M4 | M5 | Standing |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Higgs doublet (sourced, static slice) | 2 | yes | yes | yes | yes | yes | Green |
| Chiral fermions + Yukawa | 1 | no (FP-26) | open | yes | rho_u yes, rho_prop no | no | fails M1 |
| Yang-Mills + theta | 2 | no (FP-33) | no (FP-32, FP-43) | no | n/a | n/a | field sector, not a selector |
| Confined QCD hadrons | 1 | MIT bag | vacuum pressure | yes | isolated bags | no | closed, inverts M5 |
| Pauli matter + Z0 contact term | 2 | yes | yes | yes | yes | yes | Green |

## 5. Guardrails
Do not claim L_chem was derived by an explicit matching calculation from L_SM. Do not claim the no-pair projector or a proper-time cutoff smooths the density at the Compton scale. Do not claim the first-order four-component Dirac action selects a zero-flux surface (FP-26, FP-39).

## 6. Lean added
`lean/QtaimProofs/NonAbelianGauge.lean`: `nonabelian_gauge_cancels`, `nonabelian_scaling_channel`, `nonabelian_gauge_preserves_density`, `nonabelian_gauge_channel` (approved), and `pauli_pv_amplitude_cancels`, `chiral_proper_density_vanishes` (built, not yet approved). The proposal put the chiral theorem in `SelectorUniqueness.lean`; it is in `NonAbelianGauge.lean` instead, with the other inner-product-space results.
