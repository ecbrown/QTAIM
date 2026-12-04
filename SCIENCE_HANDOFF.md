# QTAIM science and code conformity handoff

## Quick-win status update (2026-12-03)

The summit radiative correction findings below describe the original audit snapshot, not the current implementation. The
Bethe-log table now uses the published Korobov–Hilico–Karr values at the retained nodes from 0 through 7 bohr, and
QED-enabled requests above that published range are rejected. The fixed-nucleus electronic $\mathcal{O}(\alpha^3)$
leading radiative contact coefficient is now $\frac{4\alpha^3}{3}(2\ln c-\beta_{nr}(R)+19/30)$; the duplicate $-1/5$ was removed.
The unsupported $\alpha^4$ term was removed from `E_QED_tot` rather than represented as a validated correction.
Reference-value checks and C/Wolfram parity checks cover multiple table nodes.

This is still a partial leading-order result: the finite-nuclear-mass $\mathcal{O}(\alpha^3 m_e/M)$ terms in the
published molecular-ion Hamiltonian and all higher radiative orders are omitted. Linear interpolation error is not
bounded by these knot checks. The finite variational basis also does not impose or certify the Kato cusp. Keep the
summit labeled as a model and do not claim complete molecular QED or cusp-exactness.

This is a static audit of the repository at `e42b91dc3d1b744b4cce1d45b1307de13cd7b49f`. It compares scientific statements in `AGENTS.md`, `CONVENTIONS.md`, `HANDOFF.md`, and the site articles with the C and Wolfram implementations. No builds, tests, external research-code runs, or numerical calculations were performed for this audit.

**Reading the findings:** “Direct mismatch” means the implemented formula or data visibly conflicts with its stated contract or a cited primary result. “Derived” means the counterexample follows algebraically from the code and stated model. “Needs reproduction” means a numerical result or provenance still requires an independent run. These findings are a triage record, not a replacement for the site's independent mathematics, data, and citation review.

## Summary

The orbital density derivatives in the ordinary real-orbital path are internally consistent: C and native Wolfram Language use the same expressions for density, gradient, Hessian, positive kinetic density `G`, Laplacian kinetic density `K`, and `K - G = -∇²ρ/4` (`src/QTAIM.c:1110–1147`, `wolfram/QTAIM.wl:492–529`). That is a useful base, but C/WL agreement only checks two implementations against each other; shared formulas can share the same error.

The larger scientific contracts are not supported by the audited implementation. In particular, critical-point “certification” is based on finite point samples; basin solvers return finite-grid or finite-radius estimates; symmetry checks density at two points before projecting other observables; restored EDF density has no corresponding physical kinetic model; localization/delocalization indices are not computed; and the relativistic horizon API mostly selects metadata and exposes isolated kernels. At the audit snapshot, the H₂⁺/HD⁺ summit also had an incorrect Bethe-log table and α³ coefficient, plus response and partition calculations whose closure is imposed algebraically.

Keep the ordinary QTAIM core and the research extensions clearly separated. Until the blockers below have independent reference tests, describe the affected features as approximations or experimental models, and do not use internal closure or C/WL parity as evidence of scientific correctness.

## Findings

### 1. Critical-point certification and topology completeness

**Direct mismatch — “certified” is stronger than the algorithm proves.** `qtaim_refine_and_certify_cp` samples the Hessian on a 3×3×3 point stencil, takes the largest sampled norm, multiplies it by `1.25`, and uses that value in a Krawczyk-style radius test (`src/QTAIM.c:1378–1410`). A finite set of point samples is not an enclosure of the Hessian over the whole box, and the calculation has no outward-rounded interval arithmetic or established derivative bound. The native WL implementation repeats the same 27-point sampling and factor (`wolfram/QTAIM.wl:563–579`). This can be a useful local heuristic, but it does not certify a root in the interval-analysis sense. The search then accepts candidates without requiring `cand.certified`, merges points closer than `10⁻³` bohr, and starts only from nuclear centers, selected internuclear fractions, and one centroid (`src/QTAIM.c:1450–1516`). It therefore proves neither root uniqueness in each returned box nor exhaustive critical-point discovery.

**Derived — nuclear-only attractor assumptions miss admissible density topology.** A simple constructed positive GTO density, `ρ = |φ_s|² + |φ_px|²` with normalized `s` and `p_x` orbitals on one center, has a bond critical point at the nucleus and two off-nuclear density maxima at `x = ±1/(2√a)`. This is an admissible one-particle density fixture, not a claim about a ground-state atom. With one nucleus the search has one seed, while the basin-attractor routine returns the nuclear center directly (`src/QTAIM.c:1461–1471`, `src/QTAIM.c:1838–1845`). The code needs either supported non-nuclear attractor handling or an explicit unsupported-topology result.

**Recommendation:** rename the present result a *local heuristic certificate* until a box-wide interval enclosure and root-exclusion procedure exist. Return completeness/status separately from CP type. Add adversarial fixtures with closely spaced roots, degenerate roots, non-nuclear attractors, and roots away from the current seed set. Keep Morse-sum checks diagnostic; matching the expected Euler sum does not prove the individual points are complete or correctly located.

### 2. Zero-ODE solvers are discrete or bounded estimates, not exact basin solutions

**Update (branch `zfix`):** the grid/DAG classifier described below failed per-atom convergence and was removed; `qtaim_integrate_basins_zero_ode` now returns the ray integrator's properties, with `V_IQA` from a Becke grid assigned point by point with steepest ascent. Open: the ray integrator's `V_IQA` leaves vacuum regions of polyatomics uncovered (H2O RHF/6-31G*: sum of `E_IQA` -74.81 to -74.87 against SCF -76.0091). The bounded-ball statements about the 2D IAS solver still apply.

**Direct mismatch — finite spherical closure omits the infinite tail.** The 2D IAS solver integrates the IAS patch and a spherical cap at a finite `r_ball`, then reports their flux sum as the basin charge (`src/qtaim_zero_ode.c:669–718`). This closes the boundary of `Ω_A ∩ B_R`; it does not include the positive density outside that finite sphere. The API accepts a finite radius and documents a bounded-ball computation (`include/QTAIM.h:475–505`). The statement that this cap “cancels all multipole tails identically” in `CONVENTIONS.md:193` is not established by the code: Gauss flux through this finite closed surface gives charge inside the truncated region. A Gaussian density already supplies a simple counterexample: a finite hemisphere excludes a strictly positive tail.

**Direct mismatch — the 3D method is a graph/grid classifier.** `qtaim_integrate_basins_zero_ode` evaluates a finite multi-center quadrature grid, sorts its vertices by density, assigns ownership through neighbor propagation, and finally assigns unresolved vertices to the nearest attractor (`src/qtaim_zero_ode.c:977–995`, `src/qtaim_zero_ode.c:1169–1249`). That is a discrete basin estimator; it is not an exact solution of the continuous Liouville PDE or proof that each vertex follows a steepest-ascent characteristic. The fallback means some points can be assigned without a resolved gradient path. The conventional ray path also returns the nearest nuclear attractor on stagnation or iteration exhaustion (`src/QTAIM.c:1989–2003`, `src/QTAIM.c:2105–2120`).

**Wording correction:** along the stated ascent flow `ṙ = ∇ρ`, `dρ/dt = |∇ρ|² ≥ 0`. A descending-`ρ` sweep can propagate ownership *backward from attractors*; describe that orientation explicitly rather than saying `ρ` decreases along ascent trajectories (`CONVENTIONS.md:192`, `src/qtaim_zero_ode.c:1169–1175`).

**Recommendation:** publish the domain/radius, grid resolution, boundary residual, number of unresolved/fallback assignments, and an outer-tail estimate. Call the DAG result a discrete estimator. Establish convergence against an independent ray or reference integration on asymmetric and curved basins, not just symmetric mirror cases.

### 3. Symmetry projection is not validated for the observables it copies

**Direct mismatch — the symmetry detector samples only two density values.** `qtaim_check_mol_op` tests density invariance at two off-axis points (`src/qtaim_sym_crystal.c:60–81`), then the symmetry basin routine copies `G`, `K`, `V_IQA`, and other scalars from representative atoms (`src/qtaim_sym_crystal.c:232–260`). It does not verify invariance of the AO 1-RDM, the 2-RDM/cumulant modes, or kinetic density.

**Derived — identical density does not imply identical kinetic density.** In a Cartesian GTO basis `f_j = x^j exp(-a r²)`, the symmetric off-diagonal perturbation `δP₀₃ = δP₃₀ = ε`, `δP₁₂ = δP₂₁ = -ε` leaves point density unchanged because `f₀f₃ = f₁f₂`, while changing `G` by an odd function proportional to `-2ε x exp(-2a r²)`. For a positive 1-RDM with interior occupations, sufficiently small `ε` preserves positivity. Thus density invariance alone cannot justify projection of every kinetic or IQA scalar.

**Direct mismatch — `C1` is not a full no-shortcut reference.** `QTAIM_SYM_C1` bypasses atom-orbit reduction, but wavefunction construction still caches mirror planes (`src/QTAIM.c:598–604`), and the shared attractor and ray routines still mirror-project attractors and block paths across those planes (`src/QTAIM.c:1831–1845`, `src/QTAIM.c:1893–1910`, `src/QTAIM.c:1953–1968`). Therefore maximal-symmetry versus C1 comparisons do not independently test all mirror shortcuts.

**Recommendation:** validate the full transformed RDMs and the invariance of each projected observable, or restrict projection to quantities proven from density symmetry. Make C1 disable cached mirrors and attractor projection as well as atom-orbit reduction. Add the constructed 1-RDM fixture and a parity-broken density fixture.

### 4. EDF restoration mixes a density correction with physical kinetic observables

**Direct mismatch.** EDF primitives are added to `ρ`, its derivatives, and Hessian, but contribute `G_EDF = 0` and `K_EDF = -∇²ρ_EDF/4` solely to preserve the Bader identity (`src/QTAIM.c:1151–1191`). The wavefunction electron count is computed from MO occupations before EDF terms are loaded, and `qtaim_wfn_set_edf_primitives` does not add the EDF integral to `nelec` (`src/qtaim_wfx.c:366–368`, `src/qtaim_wfx.c:816–838`, `src/qtaim_wfx.c:98–136`).

The EDF may restore core density for topology and electrostatics, but it does not provide core orbitals or a core 1-/2-RDM from which physical `G`, `K`, localization, and IQA can be derived. For example, a normalized Gaussian core density has a nonzero kinetic energy if represented by its square-root orbital, while the EDF path's integrated `K` from `-∇²ρ/4` is zero over all space. The identity still holds algebraically; that does not make the kinetic values physical.

**Recommendation:** distinguish “density restored” from “kinetic/core properties available.” Carry the core electron count and a consistent core model, or mark `G`, `K`, energy, and indices unavailable for EDF contributions. Test population closure against valence plus integrated core charge.

### 5. Localization, delocalization, and IQA status values are not honest

**Direct mismatch — localization index is hard-coded.** Both basin implementations set `lambda_loc` to zero for a one-electron system and otherwise to the basin population; `qtaim_integrate_basins_sym` fills `delta_pair_out` with zeros (`src/QTAIM.c:2340–2343`, `src/qtaim_zero_ode.c:1314–1323`, `src/qtaim_sym_crystal.c:274–280`). These are not calculations from the 2-RDM. For one electron, `ρ₂ = 0` and `ρ_xc(r,r′) = -ρ(r)ρ(r′)`, so the standard indices are `λ_A = N_A²` and `δ_AB = 2 N_A N_B`. A symmetric two-basin one-electron fixture therefore has `λ_A = λ_B = 1/4` and `δ_AB = 1/2`, while the current output is zero. The stated index sum rule in `CONVENTIONS.md:80` is not enough to infer correct individual indices.

**Direct mismatch — unavailable energy is populated as if computed.** When `compute_iqa == 0`, the potential accumulator remains zero but the code still returns `E_IQA = G + V_IQA = G` (`src/QTAIM.c:2230–2236`, `src/QTAIM.c:2339–2343`; same pattern in `src/qtaim_zero_ode.c:1278–1322`). The result struct has no availability flag. Also, `dV_surf` is documented as a Maxwell surface flux but set to literal zero by both paths (`include/QTAIM.h:146–150`, `src/QTAIM.c:2340–2343`, `src/qtaim_zero_ode.c:1317–1322`), although the documented punctured-Green identity defines this term as an actual boundary integral (`site/articles/bg-punctured-greens.html:79–110`).

**Recommendation:** implement the RDM-based indices, or remove/mark these fields unavailable. Add an explicit availability/status field for IQA and surface terms; never encode “not requested” as a physical zero. Check `λ_A + ½Σ_B≠A δ_AB = N_A` using an independently computed 2-RDM reference.

### 6. H₂⁺/HD⁺ summit science at the audit snapshot

The Bethe-log and duplicate-constant findings in this section were fixed by the 2026-12-03 update above. Remaining
limitations include the missing finite-mass α³ recoil terms, omitted higher radiative corrections, unbounded linear
interpolation error between published table nodes, and a finite basis with no cusp enforcement. The `α⁴` formula
discussed below has been removed from the returned QED total pending an independent derivation.

#### Bethe logarithm and radiative corrections

**Direct mismatch against primary data.** `qtaim_bethe_lnk0` labels its values as the Korobov H₂⁺ ground-state Bethe logarithm (`src/qtaim_h2p_lchem.c:112–129`), but at `R=0.50, 1.00, 1.40, 2.00 bohr` it returns `3.8421100, 3.3522750, 3.1494120, 3.0125646`. Korobov, Hilico, and Karr's nonrelativistic table gives `3.215803070, 3.062912414, 3.027454949, 3.012508830` at those separations ([supplemental Table I](https://theor.jinr.ru/~korobov/papers/rel_Bethe_log_Supplemental.pdf)). The errors are particularly large below equilibrium and cannot be covered by piecewise linear interpolation.

The leading `α³` coefficient also subtracts an extra `0.20`: the implementation uses `19/30 - 0.20` (`src/qtaim_h2p_lchem.c:791–799`), but the cited one-loop expression is `5/6 - 1/5 = 19/30` ([Korobov et al., Eq. 6](https://doi.org/10.1088/0953-4075/37/14/012)). The implemented `α⁴` coefficient does not match that paper's one-loop expression `4π(139/128 - ln 2/2) + 5π/48`; the paper separately lists a two-loop `α⁴` term and higher relativistic terms (same source, Eqs. 6–8). `src/qtaim_h2p_lchem.c:799` includes neither a documented derivation nor the separately listed two-loop term. The implemented and native WL coefficients match each other, but that parity does not resolve the mismatch (`wolfram/QTAIM.wl:2588–2596`).

**Recommendation:** replace the table from a named, unit-consistent source; implement interpolation with a declared error bound; derive every radiative coefficient with the correct perturbative order and state approximation; and add reference-value checks at multiple `R`, including the united-atom and dissociation limits. Do not label the sum “radiative QED” without listing omitted orders and terms.

#### Cusp and moving zero-flux surface

**Direct mismatch — cusp exactness is not enforced or checked.** The solver uses a finite 80-function Laguerre–Legendre prolate basis (`src/qtaim_h2p_lchem.c:20–24`, `src/qtaim_h2p_lchem.c:132–156`, `src/qtaim_h2p_lchem.c:208–254`) and diagonalizes a variational generalized eigenproblem (`src/qtaim_h2p_lchem.c:294–344`). There is no cusp constraint or residual check at either nucleus. Kato's condition applies to the spherical average of the exact Coulomb eigenfunction; a low energy error does not certify contact density or cusp satisfaction ([Kato, 1957](https://doi.org/10.1002/cpa.3160100201)). Call the basis cusp-capable only if the relevant derivative condition is imposed or independently measured.

**Derived — IAS displacement omits surface slope.** The code computes a pointwise displacement ratio `-ρ₁,η / ρ₀,ηη` (with coordinate factors) at each fixed `ξ` (`src/qtaim_h2p_lchem.c:565–596`). For an IAS represented as `η=h(ξ)`, the prolate metric gives the zero-flux condition `(1-η²)ρ_η - (ξ²-1)h′ρ_ξ = 0`. Linearizing around the symmetric wall `η=0` yields `ρ₁,η + hρ₀,ηη - (ξ²-1)h′ρ₀,ξ = 0`. The implemented local ratio omits the `h′ρ₀,ξ` term except at special points/cases, so it does not establish the zero-flux condition for the displaced full surface. The BCP displacement can still be a local approximation.

**Recommendation:** solve the coupled surface equation for `h(ξ)` and verify the residual along the whole wall; independently integrate populations without defining one as `1-N_other`.

#### Field response, corrections, and built-in closure

**Direct mismatch — transverse-field density is absent.** `F_x` produces `π_u` coefficients that enter only `sum_cpi2` and the overall normalization (`src/qtaim_h2p_lchem.c:534–539`). The BCP, density, contact, IAS, and population expressions later use only `σ_g` and `σ_u` channels (`src/qtaim_h2p_lchem.c:541–626`). The first-order `σ_g × π_u` density response is therefore absent from those outputs; second-order normalization alone is not a complete second-order state/density response. The all-flags HD⁺ test sets `F_x`, but checks only gross closure and a few nonzero outputs (`tests/test_qtaim_c.c:650–693`).

**Direct mismatch — some checks are true by construction.** `N1 = 1 - N2` (`src/qtaim_h2p_lchem.c:614–615`) and `E_IQA_atom2 = E_total_max - E_IQA_atom1` (`:810–814`) make the corresponding closure assertions in the test tautological (`tests/test_qtaim_c.c:677–681`). They do not validate the basin integration or atomic energy partition. The Breit–Pauli `p⁴` identity uses the field-free `E0_bo` and `Vne0_bo` while the expectation integrals can use the field-mixed state (`src/qtaim_h2p_lchem.c:635–697`); `p⁴ψ = 4(E−V)²ψ` requires the same eigenstate and Hamiltonian. Treat this correction as unverified for mixed states.

**Scope mismatch.** The non-BO shift uses a hard-coded `R`-dependent factor and a second-order `g/u` mixing model (`src/qtaim_h2p_lchem.c:518–532`), not a coupled electron–nuclear eigenproblem. The “cavity QED” block is a two-electronic-state by three-photon-state 6×6 truncation (`:757–788`) and silently leaves zero output if diagonalization fails (`:784–788`). `beta_zzz` is independent of `omega` (`:738–755`), so it is a static expression rather than a demonstrated frequency-dependent SHG response. These may be useful models, but their domains, convergence, and errors are not established by the single combined test at `R=2`.

**Recommendation:** describe this module as a fixed-`R`, finite-basis perturbative model until each term has provenance, validity bounds, and independent convergence tests. Add one-flag-at-a-time tests, state and eigenpair residuals, non-tautological atom integrations, `F_x` density/parity checks, `λ_cav→0` and electronic/photon basis convergence, and resonance/damping checks.

### 7. The advertised relativistic horizon is not an integrated implementation

**Direct mismatch — AUTO chooses metadata, not the advertised physics path.** `qtaim_resolve_horizon_lambda_c` selects `0` or `1/c`, and `qtaim_wfn_from_sector_plugin` stores the choice as wavefunction metadata (`src/qtaim_ga44_plugin.c:415–428`, `:496–511`). The Erf Coulomb and curvature-weight routines are isolated public functions (`:431–474`); no core basin, IQA, or Maxwell integration consumes `horizon_lambda_c`. The ordinary field path remains Coulombic. Thus `CONVENTIONS.md:181`'s claim that AUTO activates a Compton skin and Erf-Maxwell on relativistic/non-BO plugins is not borne out by the reachable C data flow.

**Direct mismatch — the returned “osmotic density” is one current component.** `qtaim_dirac_polar_mth` assigns `gamma_osm_out = J^0` and returns `σ`, `ω`, and a rotor (`src/qtaim_ga44_plugin.c:352–412`). That is not the convention's mass-weighted electron+nuclear body-frame density for a general many-body non-BO state (`CONVENTIONS.md:197`). `J^0` can also vanish at nodes, so it is not strictly positive everywhere. When `hypot(σ,ω) ≤ 10⁻³⁰`, the routine fabricates the identity rotor and returns success (`:397–410`), despite the polar rotor being undefined there; a nonzero null even spinor can have nonzero current with `ψψ̃=0`.

**Derived — the curvature formula is not a probability for all API inputs.** For positive `lambda_c`, the public weight is `½ erfc(s/(√2 λ)) + λH exp[-s²/(2λ²)]/√(2π)` (`src/qtaim_ga44_plugin.c:463–474`). It has no `[0,1]` guard or restricted curvature domain; at `s=0`, choosing `λH=2` gives `1.298…`. It is therefore not, over the public input domain, a positive bounded POVM weight. The cited unique-continuation theorem only says that under its operator/subspace hypotheses a state cannot vanish on a nonempty open set ([Bär & Strohmaier](https://arxiv.org/abs/math-ph/0004002)); it does not establish a Compton collar norm, a `λ_C²` kinetic estimate, or positivity of this scalar curvature expansion.

**Recommendation:** either implement and verify the actual positive effect and its use in basin/field integrals, or label these functions as isolated approximations. Make nodes and undefined polar decomposition explicit errors/statuses. Separate theorem statements from model assumptions and derived scaling claims.

### 8. Documentation, availability, and validation need a common scientific status

`CONVENTIONS.md` and `HANDOFF.md` describe the library as having certified critical points, exact mirror shortcuts, global zero-ODE topology, all-geometry IQA closure, cusp-exact H₂⁺ ETOs, full 15-rung non-BO/QED physics, and activated Compton POVMs. Several of those claims exceed what the corresponding code path establishes (findings above). Site articles then present several of the same claims as numerical conclusions. The tests mostly check C/WL parity or closures computed by construction; for example the summit has one combined pair of flag settings at one geometry (`tests/test_qtaim_c.c:641–693`). These are useful smoke/parity checks, not independent scientific validation.

The usual Born–Oppenheimer real-orbital density-jet identities are supported by direct algebra in both languages. The separate `E_virial = -G` value is explicitly an equilibrium regional estimate in the public struct (`include/QTAIM.h:143–148`); keep it distinct from independently integrated `E_IQA` and state the stationary-geometry/eigenstate assumptions whenever comparing it with total BO energy.

## Recommended next steps

1. **Complete the H₂⁺/HD⁺ radiative model.** Derive and independently validate the finite-mass α³ terms, higher-order terms, and interpolation error; retain the current output's partial fixed-nucleus scope until then.
2. **Fix scientific availability semantics.** Do not return `lambda_loc`, `delta_pair`, `dV_surf`, or `E_IQA` as physical values when they are placeholders or not requested. Add explicit status/availability before further consumers depend on them.
3. **Bound the claim of topology and basin accuracy.** Implement real interval certification and search completeness, or report heuristic candidates and discrete/bounded basin estimates with error/status data. Include non-nuclear-attractor and finite-tail cases.
4. **Make symmetry independently testable.** Verify the full input density matrices and each projected observable; make C1 remove every mirror shortcut; compare atom-resolved values, not only sums.
5. **Define EDF/core semantics.** Track restored core population and either supply a consistent kinetic/RDM model or mark affected observables unavailable.
6. **Narrow horizon and summit claims to the actual model.** Document which Hamiltonian, state, truncation, frequency, field order, and perturbative terms each flag implements. Keep experimental derivations out of “orthodox QTAIM” guarantees until independently reviewed.
7. **Add independent science tests before changing review status.** Use analytic fixtures (single Gaussian, one-electron two-basin density, symmetry-preserving density with asymmetric kinetic density), and independent references (critic2/Multiwfn for standard topology and basins; published H₂⁺ values for the summit). Check convergence and residuals, not just C/WL parity or imposed closure.

## Unresolved questions

- I did not inspect the external research-code tree referenced by `HANDOFF.md`; some coefficients may have derivations or validation there that are absent from this repository. Such provenance would not change the source-level formula mismatches above but could explain intent and define the valid scope.
- I did not execute any fixtures or independently recompute published summit values. The Bethe-log table and QED coefficient comparisons are direct source/formula comparisons; current output errors and downstream observable impact still need measured confirmation.
- The exact scientific meaning intended for `lambda_loc`, `dV_surf`, and the beyond-BO `E_IQA_atom*` outputs is not sufficiently defined in their public comments. The recommendations assume the conventions and field names currently present.

## Primary references

- K. Korobov, L. Hilico, and J.-Ph. Karr, *Calculation of the relativistic Bethe logarithm in the two-center problem*, supplemental nonrelativistic Bethe-log table: [PDF](https://theor.jinr.ru/~korobov/papers/rel_Bethe_log_Supplemental.pdf).
- V. I. Korobov and Z.-X. Zhong, *Bethe logarithm for the H₂⁺ and HD⁺ molecular ions*, finite-mass $\mathcal{O}(\alpha^3)$ Hamiltonian and rovibrational results: [PDF](https://theor.jinr.ru/~korobov/papers/Bethe_log_H2_HD_PRA12.pdf).
- V. I. Korobov et al., *Relativistic and QED corrections to the 2pσᵤ(v=1) state of H₂⁺*, leading α³ and α⁴ expressions: [DOI](https://doi.org/10.1088/0953-4075/37/14/012).
- K. Pachucki and J. Komasa, *Excitation energy of ⁹Be*, leading QED formula and α⁴ approximation: [DOI](https://doi.org/10.1103/PhysRevA.73.052502).
- T. Kato, *On the eigenfunctions of many-particle systems in quantum mechanics*, Coulomb cusp theorem: [DOI](https://doi.org/10.1002/cpa.3160100201).
- R. F. W. Bader et al., *Electron Delocalization and the Fermi Hole*, QTAIM electron localization/delocalization indices: [DOI](https://doi.org/10.1021/ja953563x).
- C. Bär and A. Strohmaier, *Semi-Bounded Restrictions of Dirac Type Operators and the Unique Continuation Property*: [arXiv](https://arxiv.org/abs/math-ph/0004002).
