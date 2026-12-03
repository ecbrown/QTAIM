# H₂⁺ / HD⁺ finite-mass response handoff

Date: 2026-12-03
Status: fixed-R electron-density study is computed; independent mathematics/data/citation review passed; production site build succeeded (56 pages, zero problems); the writeup and figure were verified live with HTTP 200 on both configured mirrors. The next science rung is the H₂⁺ dissociation baseline, followed by field-dressed states and multicomponent Γ/RDM implementation.

- Custom-domain mirror: https://ericcbrown.com/QTAIM/hdp-mass-ramp/
- GitHub Pages mirror: https://ecbrown.github.io/QTAIM/hdp-mass-ramp/

## Question and result

At the same clamped geometry, H₂⁺ and HD⁺ have the same electronic Coulomb operator because both nuclei have charge +1. At finite mass, the nuclear kinetic operator carries the isotope masses. The systems therefore acquire different non-BO states even though no new electron-interaction term has been appended to the clamped-nucleus electronic Hamiltonian.

The RFwB study at fixed internuclear separation R = 2 bohr conditions the J = 0 full three-body state on that R and normalizes the body-frame electron density over the electron coordinate. It scales each physical nuclear mass as M_A(λ) = M_A/λ, with λ = 0 the shared clamped BO reference and λ = 1 the CODATA 2018 H/D masses. H₂⁺ is the identical-proton inversion-symmetry control. H and D are distinguishable; for HD⁺, midpoint inversion swaps unequal masses and does not preserve the finite-mass kinetic operator. This is not a vibrationally averaged density or a laboratory-frame rotational average.

With H at z = −1 bohr and D at z = +1 bohr, the physical-mass endpoint gives:

- HD⁺: N_D − N_H = +6.814425650 × 10⁻⁴ e.
- BCP / IAS axis shift: z = −4.131127374 × 10⁻⁴ bohr, toward H and expanding the D side.
- Reference-plane density contribution: +2.969483375 × 10⁻⁴ e.
- Moving-IAS contribution: +3.846830172 × 10⁻⁴ e.
- Direct-minus-split residual: −1.888 × 10⁻⁷ e; raw population closure: −1.990 × 10⁻⁶ e.
- H₂⁺ stays symmetric to roundoff, with |N_right − N_left| ≤ 1.12 × 10⁻¹⁶ e and z_BCP = 0.

The separate fixed-R, frozen-orbital DBOC control changes energy but leaves ρ, populations, BCP, and IAS unchanged. Do not add the DBOC scalar a second time to the full three-body state.

## Scope limits

- The plotted topology is for the fixed-R conditional electron density ρ_{e|R}. It is not the MC-QTAIM Γ field and it is not the full electron one-particle marginal.
- For HD⁺, the planned nonrelativistic multicomponent field is Γ_MC(r) = ρ_e^(1)(r) + (m_e/M_H)ρ_H^(1)(r) + (m_e/M_D)ρ_D^(1)(r), with all one-particle marginals in a common frame. For H₂⁺, both identical-proton marginals contribute, with nuclear-spin / exchange sectors explicit.
- The H₂⁺ electron–proton–proton 3-RDM Γ_epp^(3) and HD⁺ electron–hydrogen–deuteron 3-RDM Γ_eHD^(3) must support validated contractions and separate results for 3D Γ-basin topology and joint internal-coordinate 3-RDM topology.
- Raw volume-integrated L(Ω) is not interpreted. Electron–nuclear cusps prevent the current generic Hessian quadrature from agreeing with the independent IAS surface-flux residual. A cusp-aware integration is required before claiming an L_BO + L_mass result.
- The C17 summit API already accepts weak axial and transverse field parameters, but its perturbative model is not a replacement for a general field-dressed state solution. The chosen first field protocol is a fixed molecular body frame, comparing longitudinal and transverse fields with the same field-free state.

## Numerical audit and artifacts

The workflow uses 11 nonzero λ samples and compares the solver-selected basis with +4 radial and +2 angular functions at every sample for both isotopologues. The run uses 22 worker processes with BLAS/OpenMP at one thread per worker. The generated mass-ramp JSON carries source hashes; the small website assets include the cumulative plots, density map, IAS traces, basis-difference plot, and CSV tables.

Research source and generated full data are in the RFwB worktree `work/hdp-mass-ramp`:

- `tools/research/hdp_mass_ramp_r2.py`
- `docs/status/hdp-mass-ramp-r2-handoff.md`
- `build/papers/hdp-mass-ramp-r2/` (ignored generated output)

The QTAIM site draft is `site/articles/hdp-mass-ramp.html`; its review record is `reviews/hdp-mass-ramp.md`. It presents the same physical result once in Cartesian dyadic form and once in Geometric Algebra G. The article and its data figures publish through both configured QTAIM mirrors after the independent review gate passes.

## Next implementation sequence

1. Validate and publish the fixed-R ρ result while keeping the L(Ω) limitation visible.
2. Add a particle-resolved one-body density-jet contract and mass-weighted Γ construction to C17, native Wolfram Language, and the WL+C bridge.
3. Expose full H₂⁺ epp and HD⁺ eHD 3-RDM contractions, topology, exchange / spin-sector metadata, and independent normalization checks.
4. Build the fixed-axis longitudinal/transverse field-dressed states and recompute QTAIM critical points, basins, surfaces, populations, and L only after the L integrator is validated.
