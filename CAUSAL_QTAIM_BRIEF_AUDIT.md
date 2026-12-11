# Audit of the proposed causal-QTAIM research brief

**Status:** internal research audit; not a passed site review.  
**Scope:** claims in the Gemini brief supplied on 2026-12-03, checked against the current repository and the cited primary literature.  
**Decision:** retain the research question; do not publish the brief's strong theorem, uniqueness, or causation claims as established results.

## Finding in one paragraph

The brief identifies a real gap: QTAIM's equal-time subsystem accounting does not by itself explain or predict a reaction outcome. The strongest defensible next study is to test whether the time-integrated current through a moving QTAIM interatomic surface predicts charge-resolved fragmentation in finite-mass H₂⁺/HD⁺ under controlled isotope and field changes. The exact moving-boundary continuity equation is a balance law, not a causal law. Mori–Zwanzig, QED microcausality, full counting statistics, and stress balance offer useful tools, but the brief jumps from those frameworks to QTAIM-specific theorems without supplying the required projection, operator algebra, state, boundary terms, or data. No “WOW” result or Phys. Rev.-level prediction is established by the brief alone.

## Claim audit

| Brief claim | Assessment | Defensible statement |
|---|---|---|
| Equal-time additivity does not establish causation. | **Sound diagnosis.** | Additivity is an accounting identity. A causal or predictive claim needs a defined intervention, time-dependent observable, and independent outcome. |
| Rival partitions are mathematically disqualified; fuzzy weights violate microcausality and cause non-Hermitian heating. | **Unsupported and overbroad.** | Compare partitions against a stated task and criterion. For the usual QTAIM kinetic-energy densities, \(K(\Omega)-G(\Omega)=-(\hbar^2/4m)\oint_{\partial\Omega}\nabla\rho\cdot\mathbf n\,dS\); a zero-flux basin makes these integrated forms agree. A nonzero surface term is not, by itself, evidence of probability leakage, non-Hermitian dynamics, or heating. Those require a separately defined subsystem generator and domain. Overlapping weights alone do not prove a violation of relativistic microcausality. |
| Worldline parameters or De Donder–Weyl polymomenta remove action-boundary ambiguity. | **Not established.** | A reformulation can reorganize boundary terms. It removes an ambiguity only if a derivation states the action, allowed variations, boundary data, and resulting observables and proves equivalence. Reparameterizing a worldline does not automatically eliminate surface terms. |
| The on-shell Dirac Lagrangian can vanish. | **True for common symmetrized first-order conventions; implication overstated.** | A vanishing on-shell Lagrangian density does not imply vanishing stress-energy, conserved charges, or boundary contributions. These follow from the chosen action and its variations. |
| Static scalar QTAIM summaries discard phase/current information. | **Sound but incomplete.** | Basin populations and critical-point scalars alone do not determine a general time-dependent state. Time-dependent QTAIM can retain current, stress, and moving-surface information; those observables still require a specified state and equations of motion. |
| A 0D bond critical point can change while the 2D IAS remains smooth. | **Possible, not universal.** | A particular topology-change calculation may show this. Do not assume every BCP catastrophe leaves the IAS smooth; establish regularity for the density family being studied. |
| Off-equilibrium virial use can contaminate atomic energies. | **Valid caution, phrased too broadly.** | Apply a regional virial shortcut only under its derived stationarity and boundary assumptions. Report direct energy partitions separately from virial estimates; do not infer generic “steric sign flips” without a defined example. |
| Instantaneous Coulomb interaction in nonrelativistic chemistry is acausal. | **Model limitation, not a demonstrated molecular signaling effect.** | A Schrödinger–Coulomb model is not a relativistic microcausality theory. In QED, causal response is determined by the full gauge-invariant field theory; the Coulomb-gauge instantaneous term cannot be interpreted in isolation. |
| Any QTAIM basin admits an exact Mori–Zwanzig equation with an A→B→A memory echo, basin friction, and FDT. | **Framework plausible; QTAIM-specific consequences are unproved.** | Mori–Zwanzig gives an exact projected equation after specifying the microscopic generator, projection, state/inner product, and relevant observables. If the basin and projector depend on the evolving density, their time dependence adds terms that must be derived. A fluctuation–dissipation relation requires its own assumptions. Neither a delocalization index \(\delta(A,B)\) nor an IAS excursion is already a memory kernel. |
| FFLUX is the strict Markovian/adiabatic limit of QTAIM Mori–Zwanzig dynamics. | **Unsupported.** | The cited FFLUX work trains Gaussian-process models on QTAIM/QCT atomic energies and multipole moments. No exact derivation from a Mori–Zwanzig kernel is established in those sources. State this as a future comparison, not a recovered limit. |
| Disjoint QTAIM indicators alone establish intramolecular light-cone microcausality and a new cavity-QED portal. | **Unsupported.** | Microcausality is a statement about commutators of local observables at spacelike separation. Disjoint basin interiors do not establish a finite separation between neighboring basins, define a gauge-invariant local algebra, or prove cancellation of Coulomb and transverse-photon terms. Vacuum correlations outside the light cone do not by themselves allow signaling. Derive the observable algebra and response function before proposing a QTAIM-specific theorem. |
| A delocalization index determines regional entanglement through FCS. | **Too strong.** | FCS can encode entanglement in specific settings, notably noninteracting fermions/Gaussian states. For a correlated molecular state, a single pair index is not the full number distribution or reduced density operator. Compute the full regional counting statistics or restrict the theorem to a proved state class. |
| IAS stress traction directly causes nuclear momentum change or precedes branching. | **Incomplete balance and unproved causation.** | Derive the complete matter-plus-field momentum balance, including volume forces, nuclear terms, electromagnetic stress, and moving-boundary transport. An electronic IAS traction is one candidate descriptor, not generally the total nuclear force. Predictive lead time or transfer entropy is not proof of physical causation. |
| The reported AUC 0.949 vs. 0.805 demonstrates a causal lead at a bifurcation. | **Unverified.** | The brief gives no paper, dataset, split protocol, confidence interval, or code, and a scoped search did not identify a matching source. Omit the numbers until they are traceable and independently reproduced. |
| The five SC/Pauli/MC/PF/DCB labels form a nested universal \(\mathcal L_{\rm chem}\) ladder. | **Useful proposed organizing scheme, not canonical or strictly nested.** | Relativistic matter, quantized photons, and quantum nuclear motion are partly independent modeling choices and can be combined in different ways. Map each label to the repository's established rung definitions and name active Hamiltonian terms; do not silently substitute this taxonomy for the existing climb. |

## First study worth doing

Use finite-mass H₂⁺ and HD⁺ as the primary pair, with the clamped-nucleus symmetric H₂⁺ calculation as a control. Fix the definition of the physical-space IAS before computing: for example, the basin surface from the electron density conditioned on nuclear coordinates, reported separately from a nuclear-marginal density or a multicomponent \(\Gamma\) field. For each propagated state, evaluate

\[
\frac{dN_A}{dt}=-\oint_{\partial\Omega_A(t)}
  (\mathbf j_e-\rho_e\mathbf v_S)\cdot\mathbf n_A\,dS,
\]

with the surface-sweep term, and compare its time integral against independently calculated asymptotic channels \(\mathrm{H^0+D^+}\), \(\mathrm{H^++D^0}\), and ionization. Apply isotope and longitudinal-field interventions; reserve transverse fields and optimal control for later. Keep total energy, dipole, and nuclear outgoing flux as prediction baselines. Use held-out mass/field cases to ask whether the QTAIM term contributes predictive information beyond those baselines. This tests QTAIM's value without asserting that the partition causes the reaction.

This is still a candidate research contribution. Published work already includes non-BO isotope-sensitive MC-QTAIM and full three-particle H₂⁺ time-dependent dynamics. The novelty to test is their validated connection to moving-basin balances and charge-resolved fragment probabilities, not either ingredient alone.

## What Direction 1 could credibly become

The useful core is a **QTAIM-resolved generalized Langevin equation**, not a claim that QTAIM automatically supplies a new FDT. For a specified microscopic generator and a stationary inner product, choose a vector of relevant observables such as

\[
\mathbf A(t)=\big(N_A(t),\,\Phi_{AB}(t),\,R(t),\,P_R(t)\big),
\qquad
\Phi_{AB}(t)=-\int_{S_{AB}(t)}(\mathbf j_e-\rho_e\mathbf v_S)\cdot\mathbf n_A\,dS .
\]

An appropriate linear Mori projection then yields an exact equation of the schematic form

\[
\dot{\mathbf A}(t)=\mathbf \Omega\mathbf A(t)
-\int_0^t\mathbf K(\tau)\mathbf A(t-\tau)\,d\tau
+\mathbf F(t),
\]

with convention-dependent signs and matrices. Here \(\mathbf F(t)\) is the orthogonal/projected force and \(\mathbf K\) is fixed by the same projection; the equation is not predictive until the projected dynamics or kernel is evaluated. Under equilibrium Mori assumptions, a second fluctuation–dissipation relation connects the kernel to a projected-force correlation. It is not an automatic consequence of defining QTAIM basins, and the equilibrium relation cannot simply be carried into a strong-field dissociation pulse.

The clean first theorem uses a **fixed reference basin**. Let \(H_0\) be the clamped-nuclei, field-free electronic Hamiltonian at a specified \(R\), and let \(\Omega_A^0\) be a basin of one of its stationary QTAIM densities. For one-electron H₂⁺ define \(q=\delta\hat N_A^0=\hat N_A^0-\langle\hat N_A^0\rangle_\beta\), with \(\hat N_A^0=\int_{\Omega_A^0}\hat\rho(\mathbf r)\,d^3r\). At the inversion-symmetric reference, \(\langle\hat N_A^0\rangle_\beta=1/2\) and \(q=(\hat N_A^0-\hat N_B^0)/2\). The bound-state flux at infinity vanishes, so local continuity gives \(\dot q=i\mathcal Lq=-\int_{\partial\Omega_A^0}\hat{\mathbf j}\cdot\mathbf n_A\,dS\). This is an operator identity for a fixed spatial region; the reference surface is QTAIM by construction, but current through it need not vanish for a general evolving state.

For a canonical equilibrium state \(\hat\rho_\beta=e^{-\beta H_0}/Z\), use the Kubo–Mori product \((X,Y)_\beta=\beta^{-1}\int_0^\beta\mathrm{Tr}[\hat\rho_\beta e^{\lambda H_0}X^\dagger e^{-\lambda H_0}Y]d\lambda\), and define \(\mathcal P X=q(q,X)_\beta/(q,q)_\beta\), \(\mathcal Q=1-\mathcal P\). At finite temperature, define \(\Omega_A^0\) from the same equilibrium one-electron density \(\mathrm{Tr}(\hat\rho_\beta\hat\rho(\mathbf r))\); a ground-state basin and a finite-temperature Mori product must not be mixed without a stated limit. For a zero-temperature target, check the \(\beta\to\infty\) limit of the Kubo covariance explicitly: its conventional \(1/\beta\) normalization may make raw covariances vanish, so use any common rescaling consistently in the projection and kernel ratios. With \(i\mathcal L X=(i/\hbar)[H_0,X]\), the projected force is \(F=\mathcal Q i\mathcal Lq\). For field-free H₂⁺, time reversal makes \(q\) even and \(i\mathcal Lq\) odd, so \(\mathcal P i\mathcal Lq=0\): here the initial Mori force is the raw fixed-IAS current. Under the stationary Mori construction,

\[
\dot q(t)+\int_0^t K(\tau)q(t-\tau)\,d\tau=F(t),\qquad
F(t)=e^{\mathcal Q i\mathcal L\mathcal Q t}F,\qquad
K(t)=\frac{(F(t),F)_\beta}{(q,q)_\beta}.
\]

This is Mori's equilibrium generalized Langevin equation and second fluctuation–dissipation identity, specialized to the QTAIM-defined number operator and its zero reversible-frequency term. The force is a deterministic operator under orthogonal dynamics; calling it “noise” does not make it a stochastic process. This exact identity is not evidence that the kernel has a uniquely “covalent” cause or that the reduced variable is predictive for a chemical observable.

The numerical realization must distinguish an autocorrelation benchmark from a field-response benchmark. At fixed \(R\), form \(N^A_{mn}=\langle\phi_m|\Theta_{\Omega_A^0}|\phi_n\rangle\) and \(q=N^A-\tfrac12I\). Independently integrate the basis current through the fixed IAS and compare it with the commutator matrix from the represented Hamiltonian. A truncated one-particle basis projector \(\Pi\) does not generally make \(\Pi[H,\Theta]\Pi\) identical to \([\Pi H\Pi,\Pi\Theta\Pi]\); report this residual and its basis convergence instead of expecting exact finite-rank equality. Then compute the q-projected kernel and use it to reconstruct the equilibrium q autocorrelation, comparing against independent full-space propagation.

A q-only kernel does **not** by itself predict response to a physical longitudinal electric field: that perturbation couples to the total dipole \(\hat\mu_z\), not exactly to \(q\). An exploratory finite-basis fixed-reference H₂⁺ computation reconstructs the q autocorrelation from its Mori kernel, with a maximum direct-spectral/Volterra residual of 1.93×10⁻⁵ over the sampled interval. This is a finite-dimensional self-consistency check, not an independent full-space propagation or basis-convergence result. The surface-current/commutator relative residual is 0.818 in the unweighted Frobenius norm and 0.170 in the Kubo–Mori-weighted norm; the g/u block residual is 8.5×10⁻⁶. The lowest g/u pair contributes 93.35% of the q Kubo covariance, but only 23.07% of the projected-force norm squared. In the same 63-state basis, a 48-state spectral cutoff recovers 99.888% of q covariance and gives a q-correlation RMS difference of 8.63×10⁻⁴, while its kernel remains 35.4% RMS from the full retained-space kernel. This spectral truncation is not basis convergence; it shows that q-correlation convergence alone cannot certify the kernel. A direct finite-basis retarded cross-susceptibility \(\chi_{q\mu}(t)\) has been computed and checked against weak-pulse CF4 propagation at about 9.3×10⁻⁷ relative RMS. A joint \((q,\delta\hat\mu_z)\) Mori kernel now reconstructs the direct q–dipole response to 1.55×10⁻⁵ relative RMS, with force orthogonality at 8.3×10⁻¹⁵ and covariance condition number 109.5. These are same-basis consistency checks, not basis convergence or independent wavefunction validation. Remaining gates include current/commutator and basis/state convergence, vector-kernel spectral sensitivity, and moving-projector terms. After perturbation, \(\Omega_A^0\) remains the reference surface; the moving-IAS theorem is a later extension.

There is relevant prior art in molecular charge transport: exact Nakajima–Zwanzig–Mori memory kernels have been calculated for molecular-junction state populations and tunneling current. Thus the novelty cannot be “Mori memory in charge transfer.” The candidate distinction is the current through a QTAIM-defined real-space boundary, its relation to the moving zero-flux surface, and demonstrated value for chemical fragment branching.

QTAIM contributes a physically specific definition of the transfer observable. For a density obeying continuity, \(\dot N_A=\Phi_{AB}\) (with all basin boundary pieces included). This gives an exact kinematic channel through which atom-resolved population changes enter a reduced model. The research hypothesis is that the projected correlation of this channel has a reproducible memory structure relevant to charge transfer and later fragment branching. It is **not** established that a trajectory which crosses the IAS and returns is the kernel, or that the static delocalization index \(\delta(A,B)\) is its amplitude.

The staged proof should be:

1. **Clamped, equilibrium fixed-reference theorem:** choose a stationary H₂⁺ state at fixed \(R\), form the basin-number matrix, independently validate its commutator against the surface-current matrix, and derive the projected-current kernel with a stated quantum equilibrium inner product. The q autocorrelation, direct \(\chi_{q\mu}\), and a joint \((q,\mu_z)\) finite-basis Mori projection now have exploratory implementations. Resolve basis/state convergence and the current/commutator residual before interpreting the fixed-basin result physically.
2. **Moving-IAS extension:** let the basin follow the evolving density, include the surface-sweep term, and derive the time-dependent/nonlinear projection terms. Do not use the fixed-basin FDT unchanged. A research-stage TDSE prototype exists, but no moving-IAS MZ kernel has been computed.
3. **Finite-mass dynamics:** use H₂⁺ and HD⁺ with a declared conditional or marginal density, compute the relative-current integral, and compare it with independently projected charge-resolved fragment channels, keeping ionization separate.
4. **Only then test reduction:** assess whether a short-memory/Markov model predicts held-out responses or branching better than energy, dipole, and nuclear-flux baselines. Treat FFLUX as a static IQA force-field comparator, not as a known endpoint of the derivation.

A publishable theorem would state its Hamiltonian, ensemble/state, projector, observable set, and boundary regularity assumptions, then prove the memory/noise identity under those assumptions. The subsequent computation would establish whether the QTAIM-defined variables make that theorem chemically useful.

The new joint-kernel cutoff check reinforces the convergence warning: a 48-state model preserves almost all joint covariance and closely tracks the direct q–dipole response, while the kernel itself remains far from the 63-state result. The two-state joint projection is rank-deficient. These are active-space diagnostics within one finite basis, not basis convergence.

## Required derivations before claiming a theorem

1. Specify the many-body state, density used to define \(\Omega_A(t)\), and whether the boundary is conditional, marginal, or multicomponent.
2. Derive surface kinematics and the Reynolds transport balance, including sources if the chosen density is not conserved.
3. Derive the full momentum balance before interpreting an electronic stress integral as a nuclear force.
4. For Mori–Zwanzig, define the projector and inner product, derive all time-dependent-projector terms, and calculate the memory and noise kernels. State the assumptions behind any FDT.
5. For relativistic claims, define gauge-invariant observables and prove the relevant commutator/response statement from the field theory.
6. For an FCS result, state the Hamiltonian/state class and calculate the full counting statistics; do not infer entropy from \(\delta\) alone.
7. Compare against complete, cited prior art and report reproducible calculations with convergence and uncertainty.

## Repository action taken / action still needed

- The “coming” site card that promised FFLUX as a recovered Markovian limit has been rewritten as a question about whether such a relation can be derived and tested.
- The source for `research-ga-graphics-reconstruction` now describes the moving-basin MZ construction as a proposal, removes the unsupported FFLUX-limit implication, and sets its manifest status to `awaiting_review`. The old `docs/` output remains the previously built version; the revised article is not cleared for publication until independently reviewed and rebuilt.
- The research prototype [driven_h2p.py](/home/ecbrown/src/rfwb-open-atom-mori/tools/research/driven_h2p.py:4) propagates a finite-basis, clamped-nuclei H₂⁺ TDSE and evaluates its instantaneous IAS, current and surface velocity. The companion [h2p_mori_kernel.py](/home/ecbrown/src/rfwb-open-atom-mori/tools/research/h2p_mori_kernel.py:1) computes fixed-reference scalar and joint (q, μ_z) Mori kernels, direct q–dipole response, and weak-pulse consistency comparisons. Its handoff is [handoff-2026-12-03-open-atom-mori.md](/home/ecbrown/src/rfwb-open-atom-mori/docs/status/handoff-2026-12-03-open-atom-mori.md:1). This remains an exploratory finite-basis calculation, not a moving-IAS or full finite-mass L_chem result. The full current/commutator discrepancy is 0.170 in the projection's Kubo metric; basis convergence is not established.
- The next numerical gap for Direction 1 is to resolve the current/commutator residual, establish basis/state convergence, and measure spectral-cutoff sensitivity of the vector kernel. Only after the moving-projector terms are derived should the model add nuclear R/P variables and test dissociation prediction. The H₂/HeH⁺ static FCI scans remain control calculations, not evidence for the memory relation.
- No C capability is justified by the brief alone. Any later production implementation remains C17, reentrant, thread-safe, and mirrored in native WL and WL+C after independent mathematical and numerical validation.

## Primary references checked

- R. Zwanzig, “Ensemble Method in the Theory of Irreversibility,” *J. Chem. Phys.* **33**, 1338 (1960), [doi:10.1063/1.1731409](https://doi.org/10.1063/1.1731409).
- H. Mori, “Transport, Collective Motion, and Brownian Motion,” *Prog. Theor. Phys.* **33**, 423 (1965), [doi:10.1143/PTP.33.423](https://doi.org/10.1143/PTP.33.423). Equations (3.10)–(3.12) give the exact projected-force equation and second fluctuation–dissipation identity; §4 defines the quantum canonical/Kubo product.
- Bader's zero-flux kinetic-energy relation is reproduced with derivation in “The Quantum Theory of Atoms in Molecules: From Solid State to DNA and Drug Design,” [chapter excerpt](https://www.nzdr.ru/data/media/biblio/kolxoz/P/PQm/Matta%20C.F.%2C%20Boyd%20R.J.%20%28eds.%29%20The%20quantum%20theory%20of%20atoms%20and%20molecules%20%28Wiley-VCH%2C%202007%29%28ISBN%203527307486%29%28568s%29_PQm_.pdf#page=83); see also R. F. W. Bader, *Pure Appl. Chem.* **60**, 145 (1988), [article PDF](https://www.degruyterbrill.com/document/doi/10.1351/pac198860020145/pdf#page=8).
- I. Klich and L. Levitov, “Many-Body Entanglement: a New Application of the Full Counting Statistics,” [arXiv:0901.3391](https://arxiv.org/abs/0901.3391); the stated relation is for noninteracting fermion systems.
- A. Stokes et al., “Detection of quantum-vacuum field correlations outside the light cone,” *Nat. Commun.* **13**, 5564 (2022), [article](https://www.nature.com/articles/s41467-022-31081-1).
- M. E. N. Bane et al., “Gaussian Process Regression Models for Predicting Atomic Energies and Multipole Moments,” *J. Chem. Theory Comput.* **19**, 820 (2023), [doi:10.1021/acs.jctc.2c00731](https://doi.org/10.1021/acs.jctc.2c00731).
- G. Zhu, “Dissociative ionization of H₂⁺ by intense laser pulses: full-dimensional time-dependent calculations,” *Phys. Rev. A* **102**, 053109 (2020), [doi:10.1103/PhysRevA.102.053109](https://doi.org/10.1103/PhysRevA.102.053109).
- A. Goli and B. Shahbazian, non-Born–Oppenheimer MC-QTAIM isotope study, *Comput. Theor. Chem.* (2015), [doi:10.1016/j.comptc.2014.07.019](https://doi.org/10.1016/j.comptc.2014.07.019).
- X. Dan, M. Xu, Y. Yan, and Q. Shi, “Generalized master equation for charge transport in a molecular junction: Exact memory kernels and their high order expansion,” *J. Chem. Phys.* **156**, 134114 (2022), [doi:10.1063/5.0086663](https://doi.org/10.1063/5.0086663).
