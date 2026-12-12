# Bader (1990), chapter 8, rederived: where the variational derivation of the atom goes off the rails, and how it should go

Groundwork for the 1.12.0 concordance with R. F. W. Bader, *Atoms in Molecules: A Quantum Theory* (Oxford, 1990),
chapter 8, "The action principle for a quantum subsystem" (pp. 352–426).

Status: an internal research document, not a passed site review. Every step was rederived by hand from the printed
equations and read against the page images of the scan. Two groups of claims were also checked by Wolfram Language
scripts: the sign in (8.265), in exact arithmetic (`bader-1990-ch08-eq8265-sign.wls`, committed beside this document),
and the dyadic terms of section 8.4, symbolically (`wolfram/checks/bader1990_ch08_dyadic_terms.wls`, section 4.6). The
hydrogen test of the energy partition (section 4.7) is checked in exact arithmetic in the companion document
`concordance/lchem-to-selector.md`, section 6, with `concordance/lchem-to-selector-hydrogen-stark.wls`. The identities
behind the first variation were derived by hand and agree with the Lean statements cited. The review status is in
section 10.

## 1. Summary

### 1.1 Where the argument goes off the rails

Best first. The four points the project's analysis names are confirmed against the text, the fourth with a
correction. The fifth and the following are additions found in the walk.

1. **The representative of the Lagrangian density: (8.100), (8.104)–(8.105), (8.112).** The density of (8.100) is the
   gradient form. On a solution it equals a Laplacian of the density, so its regional value is a boundary flux. A
   representative that differs by a divergence has the same field equations and a different regional value. The
   Laplacian form vanishes on shell, and then the first variation over every family of regions is the flux of the
   generator current alone, with no condition on the surface. The zero-flux condition is a consequence of the
   choice, not of Schwinger's principle. Bader names the choice himself: on shell the density is "the difference
   between the two kinetic energy expressions" (p. 377).
2. **The regional integral is a boundary flux, so zero net flux does not fix the region: (8.112)–(8.113) and the
   paragraph of p. 379.** Requiring the atomic action to vanish for every time interval gives zero net flux at each
   time: one number, not a condition at each point. The assertion that the action of the open system must vanish "as it
   must for the total system" (p. 379) rests on a property of the chosen representative plus decay at infinity, not on
   a demand of the principle. A fixed interval can satisfy it at all times (a Lean example, section 5.2).
3. **The surface condition is imposed, not derived: (8.114)–(8.117), (8.134)–(8.135).** The text says so: the
   condition "amounts to imposing the variational constraint" (p. 380). Only its net-flux consequence is used, so
   the atomic statements (8.136)–(8.148) are statements about constrained families of regions. The conclusions that
   the derivation is "applicable only to a region of space bounded by a zero-flux surface" (p. 397), and that the
   principle "applies uniquely" to such regions and "defines an atom" (p. 402), do not follow.
4. **The setting hides the Maxwell term: (8.209)–(8.217), (8.226).** The potentials **A** and φ are given functions,
   the action (8.210) has no field term, and the nuclei sit at fixed positions **X**_α. Confirmed, with a correction:
   within the Schrödinger theory the omission is harmless (the identity (8.214) holds for any real prescribed
   potentials), so clamping is not the cause of the failure. It hides what happens when the field is dynamical
   (sections 5.4 and 5.9).
5. **In the chapter's own algebra the constraint is vacuous for the force law and reduces to zero net flux for the
   virial theorem.** For the translation generator the constraint (8.170)–(8.171) is an identity for every closed
   surface. For the scaling generator it demands only that the net flux vanish. Bader states the condition correctly
   himself: "an atomic volume for which the integral of ∇²ρ(r) vanishes" (p. 401), and the unnumbered equation of
   p. 400 is the virial theorem of every region. The pointwise condition is used by none of the atomic theorems; it
   enters only through the topological definition of the atom (section 5.5).
6. **A free displacement of the surface is in general not stationary.** With the fields fixed at their solution, displacing
   the surface changes the on-shell atomic action by the flux of the Laplacian of the density times the displacement.
   The zero-flux surface is therefore stationary under a free displacement only where ∇²ρ vanishes on it, which zero flux
   does not imply. The derivation avoids this by tying the displacement to the field variation through the constraint
   (section 5.6).
7. **The summary claims of section 8.4.5 and of section 8.6 go beyond what was shown:** "applies uniquely"
   (p. 402); additivity "ensured" by the zero-flux condition (p. 424), when any partition into disjoint regions is
   additive; atomic properties that are not "arbitrarily imposed definitions" (p. 416), when the mode of integration
   and the symmetrization are definitions (register entry E4, atomic observables as stated regional integrals).
8. **Two statements in section 8.5 are wrong as printed.** The second equality of (8.250), that the atomic energies
   add to the energy of the molecule, fails in a uniform field (hydrogen is a counterexample). The energy
   denominators in (8.265), (8.267) and (8.268) have the wrong sign. Misprints and slips are listed in section 9.

### 1.2 The corrected structure

1. **Schwinger's principle gives balance laws for every region, with flux terms.** For any region and any family of
   regions, the first variation of the stationary functional G = ∫[½|∇ψ|² + (V − E)|ψ|²] of a Schrödinger state (minus
   its stationary regional Lagrangian) is the flux of the generator current plus one quarter of the variation of the net
   flux of ∇ρ (Lean: `OpenAtom.variation_eq_current_add_net_flux`). For the Laplacian representative the second term is absent. For the
   first-order Dirac Lagrangian the density vanishes on shell and the boundary current is all that remains.
   Continuity, the Ehrenfest force law, the virial theorem and the hypervirial theorem hold for every moving region,
   with the surface terms kept: equation (8.141) and section 3.
2. **The atom is fixed by the selector postulate and the determination theorem.** The atoms are the basins of the
   selector field: the electron number density J⁰ = ψ†ψ in the rest frame of the nuclei for a Dirac–Maxwell system
   (the selector postulate, E9), the electron density ρ in the nonrelativistic limit. An open region that no gradient
   path enters or leaves, containing a peak and no other peak in its closure, equals the basin up to a set of measure
   zero when the field is tame and the basins of peaks cover space almost everywhere (Lean:
   `Determination.mem_iff_mem_basin`, `ae_unique`).
3. **Bader's atomic theorems then hold on the basins as consequences**, each with the hypotheses it needs
   (section 6.3): continuity and the force law for any region; the virial theorem and K(Ω) = G(Ω) when the net flux
   vanishes, which a basin guarantees; the atomic variation principle for families of basins.
4. **Section 8.5 gets the same treatment** (section 6.5). Gauge covariance, the balance of momentum and the
   moving-basin kinematics of the response carry over to Dirac–Maxwell. The on-shell identity (8.214), the atomic
   energy sum rule (8.250) and the sum-over-states formulas (8.265)–(8.270) do not.

### 1.3 What is proved, argued and open

- **Proved in Lean**, under the hypotheses of each statement (section 7 gives names and register entries): the
  structure of the first variation for any family of regions and for equivalent representatives; the on-shell value
  of the Lagrangian for one particle; the criteria that fail to determine the atom; the determination theorem and
  coverage by basins; zero flux on regular patches of a basin boundary; the force and virial identities on boxes;
  K = G and L(Ω) = 0 over invariant regions as volume integrals; Dirac balance laws on boxes; the time-dependent first
  variation of the action of the Laplacian representative over moving and deforming regions, on a solution, with no
  net-flux term, and the vanishing of the first variation under a displacement alone (one particle, no vector potential).
- **Argued**, derived by hand here or in HANDOFF Part 11 and not formalized: the many-electron reduction of the
  on-shell Lagrangian; the vacuousness of the constraint for translations and its form for scalings; the free
  displacement of the surface for the gradient representative of a particular density; the Maxwell term of the full action
  on shell; the sign error in (8.265); the failure of (8.250).
- **Open**: surface forms of the force and virial theorems on an actual curved basin (the Lean statements are volume
  integrals or boxes); the variation over basins that move with a time-dependent state; basins with point nuclei in
  the variational statements; stationarity of the full Dirac–Maxwell regional action as a Lean theorem; the response
  of open-shell and spin–orbit states to a magnetic field; moving nuclei.

## 2. Conventions

### 2.1 Citation form and the page map

Equations are cited as "(8.xxx), p. N (PDF M)": Bader's number, the printed page, and the page of the full scan
`/home/ecbrown/src/rfwb/bibliography/Bader_1990_AtomsInMolecules_AQuantumTheory.pdf` (446 pages; its title page is dated 1994
and its imprint page is absent, so page checks refer to this scan). The scan
interchanges the two pages of each spread, so the map is not a constant offset. Checked against the page headers
for every page of the chapter:

- pp. 352–426: an odd printed page p is PDF p + 12; an even printed page p is PDF p + 14 (p. 377 is PDF 389, p. 378 is
  PDF 392);
- pp. 147–161, cited from chapter 5: an odd p is PDF p + 10; an even p is PDF p + 12 (p. 158 is PDF 170).

The text extracts in `/home/ecbrown/src/rfwb/bibliography/ReferenceSlices/Bader_1990/` (`bader_aim_ch08a…`, `ch08b…`,
`ch08c…`) label their pages "Source PDF p. N" with the same numbers. Where the OCR garbled an equation, the page
image was read.

### 2.2 Verdicts

Each step is marked with one or more of four verdicts. Many carry two, for example "holds with an added hypothesis" and
"depends on a choice".

- **Holds as stated.** The rederivation reproduces the printed equation in the setting the text states.
- **Holds with an added hypothesis.** True, but needs a condition the text does not state. The condition is named.
- **Depends on a choice.** True, but only for one choice among several that give the same field equations. The choice
  is named: the representative Lagrangian density, the form of the variation, the boundary treatment, the
  clamped-nucleus setting, or the mode of integration.
- **Does not follow.** The conclusion is not implied by the premises. The reason is given.

Hypotheses named in the walk:

- **H-decay**: the wave function and its first derivatives decay fast enough that surface terms at infinity vanish.
- **H-reg**: the region has a piecewise smooth boundary and the fields are smooth enough for the divergence theorem.
  At a nucleus the density has a cusp, and the flux through a small sphere about it vanishes as its radius shrinks
  (the punctured region).
- **H-net**: the net flux of ∇ρ through the boundary vanishes, that is, ∫_Ω ∇²ρ dr = 0.
- **H-family**: for each trial function of the class there is a region of the stated kind, deformable continuously into
  the region of the state, and the first variation of its net flux vanishes, as in (8.117).
- **H-time**: the zero-flux surface of ρ(r, t) deforms continuously through the interval (no change of topology).
- **H-stat**: a stationary state in time-independent fields.
- **H-real**: the potentials **A** and φ are real and prescribed, not dynamical.
- **H-part**: the regions partition space up to a set of measure zero (register entry S3, basins cover space).

### 2.3 Notation

The density ρ is normalized to N, as in the book. Bader's atomic Lagrangian integral carries a factor 1/N because it
is built from the effective one-electron density: (8.112) reads ℒ⁰[Ψ, Ω, t] = −(ħ²/4mN) ∫_Ω ∇²ρ dr. The project's L(Ω)
is N times this value,

    L(Ω) = −(ħ²/4m) ∫_Ω ∇²ρ dr = −(ħ²/4m) ∮ ∇ρ·n dS,

whose volume form is the left side of Bader's (5.88a), L(φ, Ω) = −(ħ²/4m)∫_{Ω(φ)}∇²ρ′_φ dτ, which he sets to zero as the
variational constraint (p. 158, PDF 170); the second equality is the divergence theorem. Following the project, calligraphic ℒ denotes a Lagrangian density
and upright L an integrated regional Lagrangian. In rederivations "atomic units" means ħ = m = 1. K and G are the two
kinetic energy densities of (5.46)–(5.49) (p. 147, PDF 157), with K − G = −(ħ²/4m)∇²ρ. The register is
`lean/POSTULATES.md`; its entries are named with the code in parentheses. Lean names are given from the namespace
below `QtaimProofs`.

## 3. Six facts used throughout

The walk (section 4) refers to these by label. Each is rederived here once, with the Lean statement that carries it
where one exists. Derivations are in atomic units unless a printed equation is being checked.

### T1. The on-shell value of the Lagrangian density

For the density (8.100), and for (8.209) with real prescribed potentials, write
ℒ_G = (iħ/2)(Ψ*Ψ̇ − Ψ̇*Ψ) − (1/2m) Σ_i |π_iΨ|² − ṼΨ*Ψ, with π_i = −iħ∇_i − (e/c)**A**(r_i) and Ṽ the whole potential
energy including eφ. On a solution of iħΨ̇ = ĤΨ the first term equals ½[Ψ*(Σπ_i²/2m)Ψ + c.c.] + ṼΨ*Ψ. For each particle
Ψ*(π²Ψ) = |πΨ|² − iħ∇·(Ψ*πΨ), and for real **A** Im(Ψ*πΨ) = −(ħ/2)∇(Ψ*Ψ). Collecting terms,

    ℒ_G⁰ = (ħ/2m) Σ_i ∇_i·Im(Ψ*π_iΨ) = −(ħ²/4m) Σ_i ∇_i²(Ψ*Ψ).

The vector potential and the scalar potential drop out. Integrating over all electrons but one, only the term of the
kept electron survives, because the others integrate to surface terms at infinity (H-decay):
ℒ⁰(r, t) = −(ħ²/4mN) ∇²ρ(r, t).

The **Laplacian representative** ℒ_K = ℒ_G + (ħ²/4m) Σ_i ∇_i²(Ψ*Ψ) = (iħ/2)(Ψ*Ψ̇ − Ψ̇*Ψ) + (ħ²/4m) Σ_i (Ψ*∇_i²Ψ +
Ψ∇_i²Ψ*) − V̂Ψ*Ψ (the expanded form is for **A** = 0; with a vector potential the second-order terms carry π_i²) differs from
ℒ_G by a divergence in configuration space, so it has the same Euler–Lagrange equations,
and it vanishes on shell. The family ℒ_λ = ℒ_G + λ(ħ²/4m) Σ_i ∇_i²(Ψ*Ψ) has ℒ_λ⁰ = −(1 − λ)(ħ²/4m) Σ_i ∇_i²(Ψ*Ψ).

*Lean.* For one particle without a vector potential: `OpenAtom.lagDens_on_solution` (the time-dependent density is
−¼∇²ρ), `OpenAtom.gDens_on_solution` (stationary), `OpenAtom.regional_equivalent_lagrangian` (adding (λ/4)∇²ρ makes
the regional value ((λ − 1)/4) times the flux of ∇ρ, zero at λ = 1). The kinetic identity K − G = −¼∇²ρ is
`kineticK_sub_kineticG` (module `KineticIdentity`) and, with a vector potential and gauge invariance,
`Core.ckineticK_sub_ckineticG`. For the first-order Dirac Lagrangian, `Bridge.lagrangian_zero_of_diracAt`: the density
vanishes on every set where the Dirac equation holds. The many-electron reduction and the vector-potential case of the
on-shell value are derived above and are not in Lean.

### T2. The first variation over any family of regions

Take one particle, a stationary solution ψ = u + iv of −½∇²ψ + Wψ = 0 (W = V − E real), the trial family
ψ_s = ψ + s(α + iβ), and regions Ω_s whose boundary at s = 0 moves with normal velocity v_n. Let
G(s) = ∫_{Ω_s}[½|∇ψ_s|² + W|ψ_s|²] dr and N(s) = ∫_{Ω_s} ∇²ρ_s dr = ∮ ∇ρ_s·n dS. Then

    dG/ds (0) = ∮ j_gen·n dS + ¼ N′(0),    j_gen = ½(α∇u − u∇α + β∇v − v∇β).

Rederivation. (i) On shell ½|∇ψ|² + W|ψ|² = ¼∇²ρ, since ∇²ρ = 2|∇ψ|² + 4W|ψ|² there. (ii) The part of the integrand
linear in s is ∇·(α∇u + β∇v), by the equation. (iii) The boundary motion adds the value of the integrand, ¼∇²ρ,
times v_n. So dG/ds = ∮(α∇u + β∇v)·n dS + ¼ ∮ ∇²ρ v_n dS. (iv) The identity α∇u + β∇v = j_gen + ¼∇δρ, with
δρ = 2(uα + vβ), and the transport formula N′(0) = ∮∇δρ·n dS + ∮∇²ρ v_n dS give the result.

*Consequences.* For the equivalent functional G_λ = G − (λ/4)N, dG_λ/ds = ∮ j_gen·n dS + ((1 − λ)/4) N′(0). At λ = 1
the first variation is the current flux for every family of regions, with no condition on the surface. For any
λ ≠ 1 the current flux alone results exactly when N′(0) = 0, the constraint (8.117). Generators for which N′(0) = 0
holds automatically: a uniform translation of state and region together (N is constant), a phase change (ρ does not
change). For the scaling ψ_s(x) = ζ^{3/2} ψ(ζx), Ω_s = Ω/ζ, ζ = e^s: N(s) = ζ² N(0), so N′(0) = 2N(0), which
vanishes exactly when the net flux of the region vanishes. For Ψ(ζx), the family that (8.186) uses once the factor
ζ^{3/2} is dropped (section 5.5), N(s) = ζ⁻¹N(0) and N′(0) = −N(0); it too vanishes exactly when the net flux does.

*Lean.* `OpenAtom.variation_eq_current_add_net_flux` (smooth images of boxes; fields C³, family C²; the stationary
equation on the unvaried region), with `OpenAtom.hasDerivAt_Gval`, `hasDerivAt_Nval`, `Nval_eq_flux`,
`gLin_on_solution`; `OpenAtom.variation_is_current_iff` (the first variation is the current flux exactly when N′(0)
vanishes); `OpenAtom.variation_is_current_of_zero_flux_family`; `OpenAtom.variation_equivalent_functional`
(representatives, coefficient (1 − λ)/4). The time-dependent action: `OpenAtom.hasDerivAt_action` and
`OpenAtom.surfTerm_eq_current_net_flux` (the surface term is minus the flux of the generator current, minus the
generator carried by the moving boundary, minus a quarter of the variation of the net flux). The time-dependent form
for the Laplacian representative is proved for one particle without a vector potential (module `OpenAtomLaplacian`).
`OpenAtom.lagK_eq_residuals`: ℒ_K = ½(uR_u + vR_v), with R_u and R_v the residuals of the real and imaginary parts of the
Schrödinger equation, so ℒ_K vanishes where the equation holds. `OpenAtom.hasDerivAt_actionK_on_solution`: on shell, for
any smooth trial variation and any moving and deforming image of a box, the first variation is the change of the content
of the generator between the two times, minus the time integral of the flux of the generator current, minus the generator
carried by the moving boundary. There is no term in the net flux of ∇ρ, and no condition on the family of regions. *Not
shown:* the converse (a vanishing first variation for every variation gives the field equations), many electrons, a
vector potential, and basins that move with the state. The many-electron form is the same computation with the effective
one-electron densities (argued). Translation and scaling are computed above, not in Lean.

### T3. A free displacement of the surface

Set α = β = 0 in T2: with the fields held at their solution, dG/ds = ¼ ∮ ∇²ρ v_n dS. In the time-dependent form the
on-shell regional action changes by the boundary integral of ℒ⁰ times the displacement, which for ℒ_G is
−¼ ∮ ∇²ρ v_n dS (atomic units). Stationarity under every displacement therefore requires ∇²ρ = 0 at every point of the
surface. In one dimension the zero-flux point between two maxima is a minimum of ρ, where generically ρ″ > 0, so the
condition fails in general (it can hold at a degenerate minimum, for example ρ ∝ e^{x⁴ − x⁶} at x = 0). For a representative whose on-shell value is zero (ℒ_K, the first-order Dirac density) every surface is
stationary and the displacement selects nothing.

*Lean.* `OpenAtom.hasDerivAt_Gval` with α = β = 0 gives the first statement; `Action.regional_action_derivative_of_vanishing`
gives the Dirac statement (the motion of the region contributes no term). For the Laplacian representative of the
Schrödinger density, `OpenAtom.actionK_displacement_stationary`: with the state held at a solution and only the family
of regions varied (α = β = 0), the action has derivative zero at s = 0 for every smooth family of images of a box (one
particle, no vector potential; it says nothing about second variations or the gradient representative, and does not
prefer any region). That ∇²ρ does not vanish on a zero-flux surface of any particular density is a property of the
density, argued here, not a theorem.

### T4. Regions invariant under the gradient flow

Let Ω be a region that the gradient flow of ρ neither enters nor leaves: a basin, or a union of basins. Under the
integrability stated in each theorem, ∫_Ω ∇²ρ dr = 0, so L(Ω) = 0 and K(Ω) = G(Ω). At a regular patch of the
boundary, ∇ρ·n = 0 pointwise, because the field is tangent to an invariant surface. Zero flux alone does not identify
a basin: for ρ = 2 + cos x on the line, [0, π] has ρ′ = 0 at both ends and holds the maximum at 0 on its
boundary, and the intervals [−π, π] and [1/10, π − 1/10] both have zero net flux while only the first is the closure
of a basin.

*Lean.* `BasinInt.setIntegral_laplacian_eq_zero`, `basin_integral_laplacian` (volume integrals over invariant
regions and basins), `BasinInt.setIntegral_kineticK_eq_kineticG` (K and G with a vector potential),
`BasinInt.Invariant.fderiv_boundary_eq_zero`, `basin_boundary_gradient_flux_zero`, `j0_basin_boundary_flux_zero`
(pointwise zero flux at a regular patch; a defining function for the patch is a hypothesis),
`Determination.pointwise_flux_zero_boundary_peak`, `Determination.netFlux_zero_not_unique`. The surface form of these
volume identities on an actual curved basin is open (`lean/GAPS.md`).

### T5. Balance for any moving region

For a one-electron operator F̂ without explicit time dependence (otherwise ⟨∂_tF̂⟩_Ω is added), its property density ρ_F and
current J_F as in (8.138)–(8.140), and any region Ω(t)
whose boundary moves with normal velocity v_n,

    dF(Ω, t)/dt = ½{(i/ħ)⟨[Ĥ, F̂]⟩_Ω + c.c.} + ∮ [ρ_F v_n − ½(J_F·n + c.c.)] dS.

Rederivation. From iħΨ̇ = ĤΨ, ∂_t(Ψ*F̂Ψ) = (i/ħ)Ψ*[Ĥ, F̂]Ψ + (i/ħ)[(ĤΨ)*(F̂Ψ) − Ψ*Ĥ(F̂Ψ)]. For a Hamiltonian whose
kinetic part is −(ħ²/2m)Σ∇_i² and whose potential is real and multiplicative, the second bracket is a divergence;
integrated over the other electrons it is −∇·J_F with J_F as in (8.140). Adding the transport formula for a region
whose boundary moves, d/dt ∫_Ω ρ_F = ∫_Ω ∂_tρ_F + ∮ ρ_F v_n dS, gives the result. No condition on Ω was used.

*Lean.* `OpenAtom.total_derivative_at_time` (a time derivative plus a divergence over a moving smooth image of a
box), `OpenAtom.Line.balance_moving_interval`, `Open.dirac_charge_balance_translating_box` (Dirac, uniformly
translating box). The cases F̂ = p̂, r·p̂ for one particle are `Core.local_ehrenfest`, `Core.box_ehrenfest`,
`Core.local_virial`, `Core.box_virial`; F̂ = 1 is the continuity equation; for many particles on boxes `ManyBody.schroedinger_marginal_continuity`,
`ManyBody.schroedinger_marginal_force`, `ManyBody.schroedinger_virial_box`, and for all-electron Dirac
`ManyBody.dirac_population_box`, `ManyBody.dirac_force_box`. The general-F̂ form is argued here, not stated in Lean.

### T6. The force and virial laws of any region

In atomic units, one particle, with the stress σ_kl = ¼∂_k∂_lρ − Re(∂_kψ*∂_lψ), which is Bader's (8.173) (rederived:
(8.173) is (ħ²/4m)∂_k∂_lρ − (ħ²/m)Re(∂_kΨ*∂_lΨ) per electron):

    ∂_t j_k = −ρ ∂_kV + ∂_l σ_kl,        ∂_t (x·j) = 2G − ¼∇²ρ − ρ x·∇V + ∇·(x·σ).

Integrated over any region with T5, the first is the force law (8.175) for that region. For a stationary state the
second gives, for every region,

    ∫_Ω (2G − ρ x·∇V) dr = ¼ ∮ ∇ρ·n dS − ∮ x·σ·n dS.

In Bader's notation, with V_b = −∫ρ x·∇V, V_s = ∮ x·σ·n and (time-dependent case) V_p = −m∫r·∂J/∂t, this is
−2G(Ω) = V_b + V_s + V_p − (ħ²/4m)∫_Ω∇²ρ. With K(Ω) = G(Ω) − (ħ²/4m)∫_Ω∇²ρ it reads

    −2K(Ω) = V_b + V_s + V_p + (ħ²/4m) ∫_Ω ∇²ρ dr,

which is the unnumbered equation on p. 400 (PDF 414) between (8.192) and (8.193).

A second identity is used in section 5.5. For every region with a smooth closed boundary,
∮ [n_k ∇²ρ − n·∇(∂_kρ)] dS = ∫_Ω [∂_k∇²ρ − ∇·∇∂_kρ] dr = 0.

*Lean.* `Core.local_ehrenfest`, `Core.local_virial`, `Core.box_ehrenfest`, `Core.box_virial`, `Core.box_force_stationary`,
`Core.box_virial_stationary`, `Core.stationary_local_force`, `Core.stationary_local_virial`, `Core.force_commutator`
(one particle, boxes); `OpenAtom.virial_image` (the displayed identity on a smooth image of a box, given the local
identity), `OpenAtom.virial_moving_image`; `Cusps.point_box_force`, `Cusps.point_box_virial` (a box containing point
nuclei, stationary); `ManyBody.schroedinger_pair_force`. Not in Lean: the surface forms on a curved basin.

## 4. The walk, in the order of the chapter

### 4.1 Section 8.1: state vectors, unitary and canonical transformations (pp. 352–368)

This section is standard material. Each group was rederived to the order needed; none enters the argument about the
atom except through the generators of (8.33)–(8.38) and the classical analogy of (8.62)–(8.70).

- **Opening, p. 352 (PDF 366).** The chapter's program is "the introduction of a particular type of operator through
  its identification with the variation of the state function and a variation of the surface bounding the atomic
  subsystem", and "It is through this principle that one is able to extend the predictions of quantum mechanics to the
  properties of a subsystem". *Depends on a choice (the form of the variation).* Balance laws for a subsystem need no
  principle beyond the Heisenberg equation and hold for every region (T5). The extension to a particular subsystem
  rests on the constraint (8.114)–(8.117) (sections 5.3 and 5.5).
- **(8.1)–(8.9), pp. 353–354 (PDF 365, 368).** Linearity, Hermitian conjugate, Hermitian operators, eigenvalue
  equation, orthonormality. *Holds as stated.* Added hypothesis: for unbounded operators a stated self-adjoint domain
  (states in a Hilbert space with a self-adjoint Hamiltonian, B1, on a stated domain, F2).
- **(8.10)–(8.14), p. 355 (PDF 367).** Expansion in eigenvectors, ⟨Q⟩ = Σ|c_i|²ω_i, probability |⟨ω_i|Ψ⟩|². *Holds as
  stated* for a discrete spectrum and a normalized state (the Born rule, B2).
- **(8.15), p. 356 (PDF 370).** [q_i, p_j] = iħδ_ij, [q_i, q_j] = [p_i, p_j] = 0. *Holds as stated*; it is an input of the
  Schrödinger representation, which (8.93) later recovers from the principle.
- **(8.16)–(8.26), pp. 357–358 (PDF 369, 372).** Representations, transformation function, completeness (8.21),
  continuous spectra (8.22)–(8.24), coordinate representation (8.25)–(8.26). *Holds as stated*; continuous spectra
  use generalized eigenvectors.
- **(8.27)–(8.32), pp. 359–360 (PDF 371, 374).** Unitary operators leave eigenvalues, expectation values and norms
  unchanged. *Holds as stated*: for example ⟨Ψ′|A′|Ψ′⟩ = ⟨UΨ|UAU⁻¹|UΨ⟩ = ⟨Ψ|A|Ψ⟩.
- **(8.33)–(8.38), p. 360 (PDF 374).** U = 1 − (iε/ħ)G, U⁻¹ = 1 + (iε/ħ)G; A′ = A + (iε/ħ)[A, G]; Schwinger's
  δA = A − A′ = (i/ħ)[F, A]; δ|a⟩ = |a′⟩ − |a⟩ = −(i/ħ)F|a⟩. *Holds as stated*, to first order in ε. The sign
  convention δA = A − A′ is the opposite of δ|a⟩ = |a′⟩ − |a⟩; the book uses it consistently.
- **(8.39)–(8.42), p. 361 (PDF 373).** Change of a transformation function under generators acting on its two bases: δ⟨α|γ⟩ =
  (i/ħ)⟨α|F_α − F_γ|γ⟩ (8.41). *Holds as stated*, from (8.37)–(8.38).
- **(8.43)–(8.54), pp. 362–364 (PDF 376, 375, 378).** Hamilton's principle; variation with end-point terms (8.46)–(8.48);
  Euler equation (8.49)–(8.50); Hamiltonian by Legendre transform (8.51)–(8.52); H = T + V (8.53). *Holds as stated.*
  Added hypothesis for (8.53): T a homogeneous quadratic function of the velocities and V independent of them.
- **(8.55)–(8.58), p. 365 (PDF 377).** Independent variation of p and q gives Hamilton's equations. *Holds as stated.*
- **(8.59)–(8.63), p. 366 (PDF 380).** Generating function F = Σq_iP_i + εG: δp_i = −ε∂G/∂q_i, δq_i = ε∂G/∂p_i;
  G = H, ε = dt gives the equations of motion. *Holds as stated.* Rederived: p_i = ∂F/∂q_i = P_i + ε∂G/∂q_i and
  Q_i = ∂F/∂P_i = q_i + ε∂G/∂P_i, with P_i replaced by p_i in the term already of order ε.
- **(8.64)–(8.67), p. 367 (PDF 379).** Poisson brackets, {q, p} = 1, dF/dt = {F, H}, the correspondence
  {F, G} ↔ (−i/ħ)[F, G]. *Holds as stated*; the correspondence is an analogy at this point, and the text uses it only
  to say that constants of the motion generate transformations that leave H unchanged.
- **(8.68)–(8.70), p. 368 (PDF 382).** Angular-momentum brackets; δA = ε{A, G}. *Holds as stated.* Rederived:
  δA = Σ(∂A/∂q δq + ∂A/∂p δp) = εΣ[(∂A/∂q)(∂G/∂p) − (∂A/∂p)(∂G/∂q)].

### 4.2 Section 8.2: the quantum action principle (pp. 369–376)

- **(8.71)–(8.77), pp. 369–370 (PDF 381, 384).** The transformation function is a matrix element of U₁₂⁻¹ = U₁₂† (8.71);
  δU₁₂⁻¹ changes it (8.72); δW₁₂ = −iħU₁₂δU₁₂⁻¹ (unnumbered, p. 370) is Hermitian, because unitarity gives δU U† = −U δU†,
  and gives δU₁₂⁻¹ = (i/ħ)U₁₂⁻¹δW₁₂ (8.73); hence δ⟨α₂t₂|β₁t₁⟩ = (i/ħ)⟨…|δW₁₂|…⟩ (8.74); the multiplicative law gives (8.75)
  and the additive law δW₁₃ = δW₁₂ + δW₂₃ (8.76). *Holds as stated.* **(8.77)**, W₁₂ = ∫ℒ[t]dt, "the basic assumption made by
  Schwinger" (p. 370): *depends on a choice (the form of the action; register entries B4, the action principle, and B5,
  Schwinger's form for a region).* The additive law (8.76) leads to an integral over time of a Hermitian operator; that this
  operator is a local function of the fields and their first derivatives is assumed.
- **(8.78)–(8.79), p. 371 (PDF 383).** The quantum action principle δ⟨q₂t₂|q₁t₁⟩ = (i/ħ)⟨q₂t₂|δW₁₂|q₁t₁⟩, and the
  operator principle δW₁₂ = F(t₂) − F(t₁). *Holds as stated* as a postulate (B4); (8.79) follows from (8.78) by
  comparing with (8.41)–(8.42).
- **(8.80)–(8.89), pp. 371–373 (PDF 383, 386, 385).** Generalized variation with end-point and time variations;
  Δq = δq + q̇δt (8.84); H = (∂ℒ/∂q̇)q̇ − ℒ (8.86); generator F(t) = (∂ℒ/∂q̇)Δq − Hδt (8.87);
  δW₁₂ = ∫{∂ℒ/∂q − d(∂ℒ/∂q̇)/dt}δq dt + F(t₂) − F(t₁) (8.88); equation of motion and (8.79) (8.89). *Holds as
  stated.* Rederived: (∂ℒ/∂q̇)δq + ℒδt = (∂ℒ/∂q̇)Δq − ((∂ℒ/∂q̇)q̇ − ℒ)δt. The operator calculus assumes an ordering of
  the operators in ℒ, which is itself a choice for operators that do not commute (compare register entry E4).
- **(8.90)–(8.95), pp. 374–375 (PDF 388, 387).** A purely temporal change gives Heisenberg's equation
  Ȧ = (i/ħ)[H, A] (8.91); a purely spatial change gives [q_r, q_s] = 0 (8.93a), [p_r, q_s] = −iħδ_rs (8.93b),
  [p_r, p_s] = 0 (8.93c). *Holds as a postulate of Schwinger's scheme:* the relations are required of the end-point
  generator, which is to displace q and leave p unchanged. The printed step of (8.95) is loose: it takes δq_r = εq_r, a
  dilation, for which the first commutator gives −εp_s, and then argues on states with p_s|Ψ⟩ = 0. A translation with
  constant increments δq_r leaves p unchanged without that argument.
- **(8.96)–(8.98), pp. 375–376 (PDF 387, 390).** δℒ[t] = dF/dt (8.97) and δℒ[t] = (i/ħ)[H, F] + ∂F/∂t (8.98).
  *Holds as stated.*
- **Closing paragraph, p. 376 (PDF 390).** The next sections will show that the action of a subsystem "recovers the
  primary result of Schwinger's principle", the change of action determined by generators at the two time
  end-points "with no contributions from the intervening times". *Does not follow as worded*: the atomic result
  (8.137) has a time-integrated surface term in addition to the end-point generators. See (8.137) and (8.143) below.

### 4.3 Section 8.3.1 and 8.3.2: the Lagrangian and its integral over an atom (pp. 376–380)

- **(8.99)–(8.100), p. 376 (PDF 390).** The action as the time integral of ℒ[Ψ, t] = ∫dτ L, and the density
  L = (iħ/2)(Ψ*Ψ̇ − Ψ̇*Ψ) − (ħ²/2m)Σ_i ∇_iΨ*·∇_iΨ − V̂Ψ*Ψ. *Depends on a choice (the representative Lagrangian
  density).* The text justifies it by showing that its variation gives Schrödinger's equations (pp. 376–377). That
  criterion does not single it out: a density that differs by a divergence gives the same equations (T1, T2; Lean
  `OpenAtom.variation_equivalent_functional`, and `Determination.hasDerivAt_add_const_iff` for the constant case).
- **(8.101)–(8.103), p. 377 (PDF 389).** Schrödinger's equations; the first variation (8.102) with its surface term;
  the functional derivative (8.103). *Holds as stated.* *Holds with an added hypothesis* for the surface term of
  (8.102): H-decay (the text: the natural boundary condition ∇Ψ·n = 0 at infinity, or δΨ = 0 there). Rederived:
  varying Ψ* in (8.100) gives (iħ/2)Ψ̇ − V̂Ψ + (ħ²/2m)∇²Ψ + (iħ/2)Ψ̇ = 0. The reduction to one electron is exact
  because only the kept electron has a finite surface (p. 382).
- **(8.104)–(8.105), p. 378 (PDF 392).** On a solution L⁰ = −(ħ²/4m)Σ_i{Ψ*∇_i²Ψ + Ψ∇_i²Ψ* + 2∇_iΨ*·∇_iΨ} =
  −(ħ²/4m)Σ_i∇_i²(Ψ*Ψ). *Holds as stated* (T1). *Depends on a choice (the representative):* the text says the
  density "reduces to the difference between the two kinetic energy expressions" (p. 377), which is the statement
  that ℒ_G⁰ = K − G in the notation of (5.49).
- **(8.106), p. 378 (PDF 392).** ℒ⁰[Ψ, t] = 0. *Holds with an added hypothesis:* H-decay (Gauss in each coordinate and
  vanishing at infinity).
- **(8.107), p. 378 (PDF 392).** ℒ⁰(r, t) = ∫dτ′L⁰ = −(ħ²/4mN)∇²ρ(r, t). *Holds with an added hypothesis:* H-decay, which
  removes the terms of the other electrons. The factor 1/N comes from ∫dτ′∇₁²(Ψ*Ψ) = ∇²ρ/N.
- **(8.108)–(8.109), p. 378 (PDF 392).** The Lagrangian integral over all space is the flux of ∇ρ at infinity, which
  is zero; so the action of the closed system vanishes "because of the zero-flux surface condition that ∇ρ·n = 0 at
  every point on the boundary". *Holds with an added hypothesis* (H-decay), and *depends on a choice* (the
  representative: for ℒ_K the density vanishes at every point, not only at infinity). The condition (8.109) at
  infinity is a decay property of ρ, not the selection of a surface. The next sentence says "It is this property that is
  common to the corresponding Lagrangian and action integrals for a quantum subsystem"; it is the premise of the next
  step.
- **(8.110)–(8.111), p. 379 (PDF 391).** The atomic Lagrangian integral ℒ[Ψ, Ω, t] = ∫_Ω dr ∫dτ′ L and the atomic
  action. *Depends on a choice (the mode of integration:* one electron over Ω, the others over all space, with the
  symmetrization of the integrand; register entry E4). The text says as much on p. 387 and p. 411.
- **(8.112), p. 379 (PDF 391).** ℒ⁰[Ψ, Ω, t] = −(ħ²/4mN)∫_Ω∇²ρ dr = −(ħ²/4mN)∮ ∇ρ·n dS. *Holds with an added hypothesis:*
  H-reg. It *depends on a choice (the representative)*. Lean: `OpenAtom.regional_lagrangian` (smooth images of
  boxes), `Cusps.Singular.box_gauss` (boxes with point singularities inside), `BasinInt.basin_integral_laplacian`
  (the volume form over a basin). At a nucleus the flux through a small sphere is O(ε²) and the Laplacian is O(1/r),
  integrable in three dimensions, so a basin containing a nucleus is treated as a punctured region.
- **p. 379, first two paragraphs after (8.112).** "Since the zero-flux boundary condition (eqn (8.109)) is also
  satisfied by an atom ... the atomic action and Lagrangian integrals vanish as they do for a total closed
  system." *Holds with an added hypothesis:* a region bounded by a zero-flux surface (pointwise zero flux gives zero
  net flux), with H-reg. That the action over the total system vanishes "as the result of" its vanishing over each
  atom *holds with an added hypothesis:* H-part (additivity of the integral over disjoint regions).
- **(8.113), p. 379 (PDF 391).** W[Ψ, Ω] = −(ħ²/4mN)∫dt∮dS ∇ρ·n = 0 for any interval, because the zero flux "is
  continuously maintained" as the surface evolves. *Holds with an added hypothesis:* H-time. At a change of
  topology of ρ (a bifurcation) the surface does not deform continuously.
- **p. 379, the paragraph "One may imagine an open system with an arbitrarily defined surface …".** The paragraph
  concludes that vanishing for all intervals "demands that the open system be defined by a surface that itself
  evolves with time in a manner determined by a property of the open system, this property being one of a zero flux
  in ∇ρ at every point on its surface". *Does not follow.*
  - Vanishing of the regional action for every interval is, for a family continuous in time, vanishing of the net
    flux at every time: one condition per time, not one per surface point (Lean, one dimension:
    `OpenAtom.Line.regional_lagrangian_zero_iff_net_flux`, with `Line.regional_lagrangian`).
  - The requirement that it vanish "as it must for the total system" is a property of the chosen representative and
    of decay at infinity, not a demand of the principle. For ℒ_K every region has action zero (T1; Lean
    `OpenAtom.regional_equivalent_lagrangian` at λ = 1, `Determination.regional_value_zero_of_vanishing`).
  - A family of fixed regions can meet the requirement at all times: for the free solution sin x e^{−it/2} on the line,
    every interval of length π has zero integrated Lagrangian at every time, while the interval beginning at π/4 has
    ρ′ = 1 at both ends (Lean: `OpenAtom.Line.net_flux_does_not_select`). Nothing about such an interval is
    determined by a property of the state.
  - Bader's remark that a net flux "would arise" for an arbitrary surface as the state changes is true of most
    surfaces. It does not exclude the surfaces for which it does not.
- **p. 379–380, last paragraph of 8.3.2 (PDF 391, 394).** The vanishing of the atomic action for all intervals "may be
  taken as the quantum definition of an atom", and is "a direct consequence of the topological definition of an atom
  as the union of an attractor and its basin". The consequence *holds as stated* in one direction (a basin has zero
  flux at each boundary point, so L(Ω) = 0; T4). As a definition it *depends on a choice* and *does not determine the
  region*: zero net flux holds for regions that contain no attractor and for regions that hold one on the boundary
  (T4; Lean `Determination.netFlux_zero_not_unique`, `Determination.pointwise_flux_zero_boundary_peak`). The pointwise
  condition, one attractor inside and none on the surface, is the topological definition (register entry E1), not
  a consequence of the action.

### 4.4 Sections 8.3.3 and 8.3.4: the constrained variation and the closed system (pp. 380–384)

- **Conditions 1 and 2, p. 380 (PDF 394).** The variation is taken for a trial function Φ = Ψ + δΨ such that (1) Φ and its
  first and second derivatives vanish at infinity, and (2) there is a region Ω(Φ, t) "bounded by a zero-flux surface in ∇ρ_Φ"
  (8.114), with ρ_Φ = N∫dτ′Φ*Φ (8.115), "continuously deformable into the region Ω(t) = Ω(Ψ, t)". *Holds with an added
  hypothesis (H-family)* and *depends on a choice (the form of the variation).* Condition (1) restricts the trial class
  (H-decay). Condition (2) asks that every admissible trial density have a zero-flux surface connected to that of the state.
  That is a hypothesis about the trial class, not a consequence of the principle: near a degenerate critical point a small δΨ
  can change the topology of the gradient field. Lean: `OpenAtom.variation_is_current_of_zero_flux_family` takes the family
  with zero pulled-back flux as a hypothesis (the annotation records "no existence of a family satisfying a boundary
  condition").
- **(8.116)–(8.117), p. 380.** The text: "Requiring the fulfilment of condition (2) amounts to imposing the variational
  constraint that the divergence of ∇ρ_Φ integrate to zero", I_Φ = ∫_{Ω(Φ,t)} ∇²ρ_Φ dr = 0 for all admissible Φ and all
  t (8.116), "which implies" δI_Ψ = 0 (8.117). *Holds with an added hypothesis (H-family):* (8.116) follows from
  (8.114) by Gauss' theorem (H-reg), and (8.117) from (8.116) by differentiating along the family. "Amounts to" is not
  an equivalence. (8.114) is strictly stronger than (8.116)–(8.117), and only the latter is used afterwards (in
  (8.134)–(8.135): "the sum of variations of the integrand and surface must equal zero"). The variational
  derivation therefore rests on a net-flux constraint. Lean: `OpenAtom.variation_is_current_iff`.
- **p. 380–381.** To impose the constraint "one must vary the surface of the subsystem", which "necessarily leads to the
  relaxation of the usual variational constraint that the δΨ vanish" at the boundaries and the time end-points.
  The quotation matches the page. That moving the surface necessarily relaxes the end-point variations does not follow: a
  joint translation of state and region by a smooth function of time with support strictly inside the interval moves the
  boundary and leaves δΨ = 0 at both end-points; relaxing the end-point variations is the choice of Schwinger's generalized
  principle. *Depends on a choice (the form of
  the variation):* the shift of the surface, δ_ΨS(Ω, r), is "as conditioned by the continuous variation in the
  admissible trial function" (p. 385). It is slaved to δΨ by the constraint, not varied independently (T3,
  section 5.6).
- **(8.118), p. 381 (PDF 393).** The variation of the atomic action in five groups: the bulk Euler–Lagrange terms; the
  surface term from integrating the kinetic term by parts; the Lagrangian density times the normal shift δ_ΨS; the
  term from the motion of the surface in time; the end-point terms including ℒδt. *Holds as stated.* Rederived:
  −(ħ²/2m)∇Ψ*·∇δΨ = −(ħ²/2m)∇·(δΨ∇Ψ*) + (ħ²/2m)δΨ∇²Ψ*; and for a region whose boundary moves,
  d/dt ∫_Ω f = ∫_Ω ∂_t f + ∮ f ∂S/∂t, so integrating (iħ/2)Ψ*δΨ̇ by parts in time produces
  −(iħ/2)(∂S/∂t)Ψ*δΨ and the end-point term (iħ/2)∫Ψ*δΨ (the identity (8.121)). The "+ c.c." after the third term
  is the shift due to δΨ*, so that δS = δ_ΨS + δ_Ψ*S. *Depends on a choice (the representative):* the density that
  multiplies δ_ΨS is the off-shell ℒ_G. Lean: `OpenAtom.hasDerivAt_action`.
- **(8.119)–(8.121), p. 382 (PDF 396).** Surface terms of the other electrons vanish (H-decay); the time derivative of an
  integral over a time-dependent region. *Holds as stated.*
- **(8.122), p. 383 (PDF 395).** δW₁₂[Ψ] = {(iħ/2)∫dτΨ*δΨ + c.c. + ℒ[Ψ, t]δt}|_{t₁}^{t₂} for the closed system on shell.
  *Holds as stated* (H-decay).
- **(8.123), p. 383 (PDF 395).** ℋ[Ψ] = ½∫dτ(Ψ*ĤΨ + (ĤΨ)*Ψ) = (iħ/2)∫dτ(Ψ*Ψ̇ − Ψ̇*Ψ) − ℒ[Ψ, t] − (ħ²/4m)∫dτ∇²ρ. *Holds as
  stated*, reading the last integral as ∫dτ Σ_i ∇_i²(Ψ*Ψ), which vanishes for the closed system (H-decay). *Depends
  on a choice (the representative):* the Legendre transform of ℒ_G is the G-form of the energy, and it differs from
  the K-form, ½(Ψ*ĤΨ + c.c.), by exactly this divergence. Over a region the two differ by the net flux.
- **(8.124)–(8.127), pp. 383–384 (PDF 395, 398).** The generators of temporal and spatial changes; for δΨ = −(i/ħ)F̂Ψ,
  δW₁₂ = ½{∫dτ[Ψ*F̂Ψ + (F̂Ψ)*Ψ]}|_{t₁}^{t₂} (8.125); δℒ[Ψ, t] = ½{d⟨F̂⟩/dt + c.c.} (8.126); and Heisenberg's equation
  (8.127). *Holds as stated.* Rederived from (8.122): (iħ/2)(−i/ħ)∫Ψ*F̂Ψ + c.c.
- **(8.128)–(8.132), p. 384 (PDF 398).** A stationary state. *Holds as stated* apart from a misprint: (8.128) prints
  exp(iEt/ħ) where exp(−iEt/ħ) is meant; the page image was read at 260 dpi, and the same sign is printed in δΨ below
  (8.129). With the corrected sign, (iħ/2)(Ψ*Ψ̇ − Ψ̇*Ψ) = E|ψ|² and (8.129) ℒ[Ψ, t] = −⟨Ψ, Ψ⟩(ℰ[ψ] − E) follows. (8.130)
  holds at ℰ[ψ] = E. (8.131)–(8.132), the hypervirial theorem, *hold with an added hypothesis:* ψ is an eigenfunction
  and F̂ is in the domain of the commutator.

### 4.5 Sections 8.3.5 and 8.3.6: the atomic principle and examples of generators (pp. 384–393)

- **p. 385 (PDF 397).** "the Lagrangian integral vanishes when Schrödinger's equation is satisfied" (shown in (8.108)), which
  is the case at the point of variation, and "there is no loss in generality to simply set the Lagrangian integral at the two
  time end-points equal to zero". *Holds with an added hypothesis:* H-net at the end-point times. For a region whose net flux
  is not zero, ℒ⁰[Ψ, Ω, t]δt does not vanish.
- **(8.133), p. 385 (PDF 397).** On shell, the variation of the atomic action is the second and fourth groups of
  (8.118), the term −(ħ²/4mN)∮∇²ρ δ_ΨS (+ c.c.), and the end-point terms. *Holds as stated* (from (8.118) and T1).
  *Depends on a choice (the representative):* with ℒ_K the term in ∇²ρ is absent. Lean:
  `OpenAtom.surfTerm_eq_current_net_flux` (the surface term contains minus a quarter of the variation of the net flux).
- **(8.134)–(8.135), pp. 385–386 (PDF 397, 400).** The variation of the Laplacian integral including its surface,
  δ_Ψ{(ħ²/4mN)∫_Ω∇²ρ dr} = (ħ²/4mN)∫_Ω δ_Ψ{∇²ρ} dr + (ħ²/4mN)∮∇²ρ δ_ΨS dS (8.134); under the constraint (8.117) the shift
  term is replaced, −(ħ²/4mN)∮∇²ρ δ_ΨS dS = (ħ²/4m)∮∫dτ′{(∇Ψ*)δΨ + Ψ*δ∇Ψ}·n dS (8.135). *Holds with an added
  hypothesis (H-family).* Rederived: ∫_Ω δ_Ψ∇²ρ dr = N∮∫dτ′{(∇Ψ*)δΨ + Ψ*∇δΨ}·n dS, and (8.117) says the volume and
  shift contributions cancel. The remark that "the imposition of the constraint does not affect the Euler–Lagrange
  equations" (p. 386) *holds*: the term added is a surface term. This is the step at which the representative enters. The
  term removed is the ¼N′(0) of T2, so the constraint converts the variation of ℒ_G into the variation of ℒ_K by
  hand. *Depends on a choice (the form of the variation).* (8.135) carries "+ c.c." on its right side only; the left
  side is read with the same convention as the third term of (8.118).
- **(8.136), p. 386 (PDF 400).** δW = −(ħ²/4m){∫dt∮dS∫dτ′[(∇Ψ*)δΨ − Ψ*∇(δΨ)]·n + c.c.} − (iħ/2)∫dt∮dS ∫dτ′(∂S/∂t)Ψ*δΨ
  + c.c. + the end-point term. *Holds with an added hypothesis (H-family).* Rederived: −(ħ²/2m)A + (ħ²/4m)(A + B) =
  −(ħ²/4m)(A − B), with A = (∇Ψ*)δΨ and B = Ψ*∇δΨ. The text: the variation of the surface "together with the
  restriction that the subsystem be an atom bounded by a zero-flux surface causes the quantum mechanical current
  density to appear in the variation". *Holds with a correction:* what is used is the net-flux constraint, not the
  zero-flux surface. With ℒ_K the current appears for every region (T2).
- **(8.137)–(8.140), p. 387 (PDF 399).** For δΨ = −(i/ħ)F̂Ψ, ΔW = F(Ω, t₂) − F(Ω, t₁) − ∫dt∮dS{(∂S/∂t)ρ_F −
  ½(J_F·n + c.c.)}, with the atomic average F(Ω, t) (8.138), the property density ρ_F (8.139) and the current J_F
  (8.140). *Holds with an added hypothesis (H-family).* Rederived by substituting δΨ in (8.136) and in the end-point
  and surface-motion terms, which give F(Ω, t)/N, ½J_F·n/N and (∂S/∂t)ρ_F/N; hence ΔW = NδW (p. 387). The
  definitions (8.138)–(8.140) *depend on a choice (the mode of integration and the symmetrization; register entry
  E4).* The text says that "the modes of integration used in the definition of the atomic functionals … are those which
  yield atomic averages of an associated effective single-particle density" (p. 387), and on p. 411 that "the mode of
  integration of the variational functional determines the definition of the average value of an atomic property".
- **(8.141)–(8.142), p. 388 (PDF 402).** dF(Ω, t)/dt = ½{(i/ħ)⟨[Ĥ, F̂]⟩_Ω + c.c.} + ∮dS{(∂S/∂t)ρ_F − ½(J_F·n + c.c.)}.
  *Holds as stated*, for every region and every time-independent one-electron F̂ (T5). No constraint is used.
- **pp. 388–389 and the caption of Fig. 8.2 (PDF 402, 401).** The text compares (8.137) with (8.142) and concludes that
  "both equations are equivalent expressions of the principle of stationary action". The caption says that there is
  "no contribution to δW₁₂ from the interior of the space-time volume swept out … or from the time-like surface".
  *Does not follow as worded; holds in a modified sense.* Subtracting (8.142) from (8.137) shows that the
  action variation equals the interior commutator average integrated over time, (8.143). This is an identity
  between a statement valid for constrained families, (8.137), and one valid for every region, (8.142). It does not
  restore the end-point-only form of (8.79): (8.137) contains a time-integrated surface term, and the caption is
  true only after (8.142) has been used to remove it.
- **(8.143)–(8.145), p. 390 (PDF 404).** ΔW = ∫dt ½{(i/ħ)⟨[Ĥ, F̂]⟩_Ω + c.c.} (8.143); the total system (8.144);
  the infinitesimal interval δℒ[Ψ, Ω, t] = ½{(i/ħ)⟨[Ĥ, F̂]⟩_Ω + c.c.} (8.145). *Holds with an added hypothesis
  (H-family).* The factors of N are carried inconsistently: (8.143) is N-weighted, (8.145) per electron; with
  ΔW = NδW (p. 387) they agree.
- **(8.146)–(8.148), p. 390.** Stationary forms: ℒ[ψ, Ω] = −⟨ψ, ψ⟩_Ω(ℰ[ψ, Ω] − E) (8.146), and (8.147)–(8.148), the last
  identical to (5.100) (p. 161, PDF 171), which says it "applies only to regions of space bounded by surfaces which
  satisfy the variational constraint of exhibiting a zero-flux". *Holds with an added hypothesis (H-family, H-stat).*
  Lean: `OpenAtom.variation_is_current_iff` for any family; `BasinInt.hasDerivAt_G_over_atoms` for families of basins
  of the trial density (stationary one-particle state; continuity of the family in the volume integral is assumed).
- **p. 390 (last paragraph) and p. 391 (first paragraph) (PDF 404, 403).** "The derivation … yields Schrödinger's equation
  of motion for the total system, identifies the observables of quantum mechanics with the variations of the state
  function, defines their average values, and gives their equations of motion", and (8.143), (8.145) "enable one to
  obtain a quantum mechanical description of the properties of any region of space bounded by a surface of zero flux".
  *Holds* for the equation of motion (the bulk terms of (8.118)) and for the equations of motion of averages (T5).
  "Defines their average values" *depends on a choice (the mode of integration, E4).* The last statement *holds as
  stated and understates:* the balance laws of T5 and T6 hold for every region; only the variational form needs the
  constraint.
- **(8.149), p. 391 (PDF 403).** δℒ[Ψ, Ω, t] = (1/2N){dF(Ω)/dt − ∮dS[(∂S/∂t)ρ_F − ½(J_F·n + c.c.)]} as printed.
  *Does not follow as printed:* (8.141) and (8.145) give 1/N where the page has 1/(2N); the extra ½ remains for N = 1, so it
  is not a matter of N bookkeeping (section 9).
- **(8.150)–(8.154), pp. 391–392 (PDF 403, 406).** U = e^{−iF/ħ}; for F = ε·p, r′ = UrU⁻¹ = r − ε (8.152); the
  parametrized form (8.153)–(8.154). *Holds as stated.* Rederived: UrU⁻¹ = r − (i/ħ)[ε·p, r] = r − ε.
- **(8.155)–(8.158), p. 392 (PDF 406).** The virial operator 𝒱 = ½(r·p + p·r) = r·p − (3i/2)ħ; U(ε) = e^{(i/ħ)ε𝒱} (8.156);
  ∂_εr(ε) = r(ε) (8.157), r(ε) = r e^ε = rζ (8.158). *Holds as stated.* The remark that using r·p instead of 𝒱 "is
  permissible, since the difference … is simply the constant term" *holds with an added hypothesis (H-net):* the constant is
  a real multiple of Ψ and changes the norm, which changes ℒ[Ψ, Ω] by 3ε times ℒ⁰[Ψ, Ω], zero only when the net flux
  vanishes. It does not change the commutator average.
- **(8.159)–(8.162), p. 393 (PDF 405).** U(ε)Ψ(r, τ′) = ζ^{3/2}Ψ(ζr, τ′) (8.159), with ζ = e^ε (p. 392). *Holds as stated* at ε = 0,
  where the result is used; (8.161) prints (3/2)ζ^{1/2} where the derivative of ζ^{3/2} is (3/2)ζ^{3/2} (section 9). Rederived: with X = ζ^{3/2}Ψ(ζr), (r·∇ + 3/2)X = ∂_εX, and (ħ/i)∂_εX = (r·p − 3iħ/2)X = 𝒱X.

### 4.6 Section 8.4: force, virial and the summary of the atomic principle (pp. 393–403)

- **(8.163)–(8.165), pp. 393–394 (PDF 405, 408).** Ψ_ε(r, τ′, t) = (1 − (i/ħ)ε·p̂)Ψ(r, τ′, t) = Ψ(r − ε, τ′, t) (8.163); the
  atomic principle for F̂ = ε·p̂, ε·∇_εℒ[Ψ_ε, Ω]|₀ = ½ε·{(i/ħ)⟨[Ĥ, p̂]⟩_Ω + c.c.} (8.165). *Holds as stated* for a state
  translated together with its region, for every region (see (8.170)–(8.171)).
- **(8.166)–(8.169), pp. 394–395 (PDF 408, 407).** The explicit variation, with the surface shift δS = ε·n; the dyadic
  identity (8.167)–(8.168); the result (8.169). *Holds as stated.* The structure was checked: the term
  −(ħ²/4mN)∮∇²ρ n dS is ℒ⁰δS with δS = ε·n; the potential term gives the force density; the kinetic terms give σ
  together with the Laplacian term. The end result is confirmed through T6 and (8.172), and the dyadic terms of (8.166)–(8.169)
  agree term by term in a symbolic check in Wolfram Language (`wolfram/checks/bader1990_ch08_dyadic_terms.wls`: 23 PASS and
  6 FAIL as printed, with all four negative controls rejected, as reported by its author and reproduced in a rerun through the
  seat guard for this document; the failures are in (8.171) as added to (8.169), (8.187), (8.188), (8.189), (8.190) and
  (8.192), and are listed in section 9).
- **(8.170)–(8.171), p. 395 (PDF 407).** The constraint for this generator. *Holds as stated, and the constraint is an
  identity.* The left side of (8.171) is (ħ²/4m)ε·∮[n∇²ρ − n·∇∇ρ]dS, which vanishes for every closed surface (T6, second
  identity); equivalently, translating state and region together leaves the net flux unchanged. It is not used as a
  condition on Ω. Added to (8.169) it needs the factor 1/N for the integrands to combine into the printed stress (section 9);
  since its left side vanishes identically for every closed surface, any other multiplier gives the same integrated (8.172).
- **(8.172)–(8.175), pp. 395–396 (PDF 407, 410).** (8.172) ε·∇_εℒ = ε·(1/N){m∫_Ω∂J/∂t dr − ∮σ·n dS}; (8.173) the stress
  tensor σ(r) = (Nħ²/4m)∫dτ′{∇(∇Ψ*)Ψ + Ψ*∇(∇Ψ) − ∇Ψ*∇Ψ − ∇Ψ∇Ψ*}; (8.174) ε·½{(i/ħ)⟨[Ĥ, p̂]⟩_Ω + c.c.} =
  ε·⟨−∇V̂⟩_Ω = ε·F(Ω, t)/N; (8.175) F(Ω, t) = m∫_Ω ∂J/∂t dr − ∮σ·n dS. *Holds as stated, for every region* (T6: the integral
  of the differential law (8.179)). Lean: `Core.local_ehrenfest`, `Core.box_ehrenfest`, `Core.box_force_stationary`,
  `ManyBody.schroedinger_marginal_force`.
- **(8.176)–(8.178), p. 396 (PDF 410).** The energy–momentum tensor W_μν = Ψ_μ(∂ℒ/∂Ψ_ν) + c.c. − δ_μνℒ (8.176); its
  divergence equations (8.177); the differential force law (8.178), obtained earlier by Pauli and Epstein (p. 397).
  *Holds as stated.* *Depends on a choice (the tensor; register entry E5, the stress tensor plug-in):* in atomic units,
  for one particle, the spatial part of the canonical tensor of ℒ_G on shell differs from Bader's σ by the
  identically conserved term ¼(δ_kl∇²ρ − ∂_k∂_lρ), whose flux through every closed surface is zero (T6). The
  integrated force therefore does not depend on the choice here. This is argued; for one particle the stress is
  `Core.stress`.
- **(8.179)–(8.182), p. 397 (PDF 409).** F(r, t) = m∂J/∂t − ∇·σ (8.179); F(Ω, t) = ∫_Ω F dr (8.180); the force on the electron
  at r from the nuclei and the other electrons (8.181)–(8.182), expressed through the diagonal two-density matrix.
  (8.179)–(8.181) *hold as stated*; the integration over the other electrons uses H-decay, and the normalization of Γ⁽²⁾ is
  that of (E1.3), N(N − 1)/2 pairs. (8.182) *does not follow as printed:* with F̂_{e1e2} as in (8.181) and the positive pair
  density, averaging gives +2∫dr₂F̂_{e1e2}Γ⁽²⁾, and the page prints −2 (section 9). Lean: `ManyBody.schroedinger_marginal_force`,
  `ManyBody.schroedinger_pair_force` (the pair force against the pair density).
- **(8.183), p. 397 (PDF 409).** The text: the variational derivation of (8.175) "is applicable only to a region of space
  bounded by a zero-flux surface in ∇ρ(r), i.e. to an open system whose Lagrangian integral vanishes at the point of
  variation", and (8.183) "may be regarded as a quantum mechanical definition of an atom in a molecule". *Does not
  follow.* By (8.170)–(8.171) the derivation uses no condition on the region. The law (8.175) is the integral of the
  local law (8.179) over any region. As a definition it would not distinguish one region from another.
- **(8.184)–(8.185), p. 398 (PDF 412).** For a stationary state F(Ω) = −∮σ·n dS, so "the effect of the environment on an open
  quantum system Ω is determined by just the flux in the forces across the boundary". The second statement *holds with an
  added hypothesis (H-stat), for every region.* (8.184) *does not follow as printed:* (8.147) with F̂ = ε·p̂ and (8.174) give
  ε·∇_εℰ = −(ε·F/N)/⟨ψ,ψ⟩_Ω, and the page prints the positive form (section 9).
- **(8.186)–(8.192), pp. 398–400 (PDF 412, 411, 414).** The virial from F̂ = −ε r·p̂: the scaled state (8.186); the
  variation with δS = −εr·n (8.187); its rearrangement (8.188); the constraint for this generator (8.189); the result
  after adding it (8.190); the commutator N∂_εℒ = −2T_K(Ω) − V_b(Ω) (8.191); V_b(Ω) (8.192). *Holds with an added
  hypothesis: H-net.* The constraint (8.189) is, for the family Ψ(ζr) that the text uses, δI = −εN(0) (section 5.5),
  which vanishes exactly when the net flux of the region vanishes. The dyadic terms of (8.187)–(8.188) agree with a
  term-by-term symbolic check in Wolfram Language (`wolfram/checks/bader1990_ch08_dyadic_terms.wls`) except for the slips of
  section 9: the coefficient of the last term of (8.187), and the placement of N in (8.189), (8.190) and (8.192). With
  those corrected, (8.188) to (8.192) agree; (8.190) is N∂_εℒ, as (8.191) is.
- **Unnumbered equation, p. 400 (PDF 414), between (8.192) and (8.193).** −2T_K(Ω) = V_b(Ω) + V_s(Ω) + V_p(Ω) +
  (ħ²/4m)∫_Ω∇²ρ dr. *Holds as stated, for every region* (T6). It is the virial theorem of an arbitrary region.
- **(8.193)–(8.195), p. 400.** −2T_K(Ω) = V_b + V_s + V_p, with V_s = ∮r·σ·n dS (8.194) and V_p = −m∫_Ω r·∂J/∂t dr (8.195). *Holds
  with an added hypothesis: H-net.* The text says the last term "vanishes because of the zero-flux surface
  condition"; only its integral is needed.
- **(8.196), pp. 400–401 (PDF 414, 413).** The total virial is independent of the origin. *Holds as stated*, and for every
  region: it follows from the force law (8.175). Shifting the origin by **a** changes V_b + V_s + V_p by
  **a**·[F(Ω) − m∫_Ω∂J/∂t + ∮σ·n], which is zero.
- **(8.197)–(8.201), p. 401 (PDF 413).** r·F = m r·∂J/∂t − r·(∇·σ); ∇·(r·σ) = Tr σ + r·(∇·σ) (8.198); Tr σ = −K − G =
  −2K − (ħ²/4m)∇²ρ = −2G + (ħ²/4m)∇²ρ (8.199); ∫_Ω Tr σ = −2T(Ω) (8.200); −2G = r·F + ∇·(r·σ) − m r·∂J/∂t −
  (ħ²/4m)∇²ρ (8.201). *Holds as stated.* (8.200) *holds with an added hypothesis (H-net):* in general
  ∫_Ω Tr σ = −K(Ω) − G(Ω). The sentence after (8.201), "an atomic volume for which the integral of ∇²ρ(r) vanishes",
  states the right condition.
- **(8.202), p. 402 (PDF 416).** dN(Ω)/dt = −∮dS{(J·n + c.c.) − (∂S/∂t)ρ} as printed, without the factor ½ before (J·n +
  c.c.) that (8.141) has. *Holds with a correction:* with the ½, as (8.141) with F̂ = 1 gives it, the equation holds for
  every region (T5); for the real current J of (8.140) the printed form counts the flux twice (read on the page image). In
  variational form F̂ = εN̂ is a phase change, which leaves ρ and ℒ unchanged, so the constraint holds trivially. Lean:
  `OpenAtom.total_derivative_at_time`; `Open.dirac_charge_balance_translating_box` (Dirac).
- **Summary, section 8.4.5, pp. 402–403 (PDF 416, 415).** "It has been shown that this principle, which is a variational
  principle, applies uniquely to a connected region of real space bounded by a surface of zero flux in ∇ρ(r). Thus, the
  principle of stationary action defines an atom as being a bounded region of space, the variational properties of
  which … are identical to those obtained for the total system." *Does not follow.* What was shown is that the
  atomic variational statements hold for a family of regions that obeys the constraint (8.117). That is a sufficient
  condition and not a unique one: zero net flux holds for many regions (`Determination.netFlux_zero_not_unique`;
  `OpenAtom.variation_is_current_iff` is an equivalence with a net-flux condition, not a pointwise one), and for ℒ_K
  every region has these properties. "A single variational principle serves to describe the properties of a total
  system and of an atom within the system" *holds* as a statement about balance laws. The three relations that p. 403
  calls the basis of atomic mechanics, continuity, force and virial, *hold as stated* (the virial with H-net).

### 4.7 Section 8.5: atoms in an electromagnetic field (pp. 403–422)

#### Gauge, Lagrangian and the point of variation (8.5.1 and 8.5.2, pp. 403–409)

- **(8.203)–(8.208), pp. 403–404 (PDF 415, 418).** **E** = −(1/c)∂**A**/∂t − ∇φ; **B** = ∇×**A**; the gauge change
  **A**′ = **A** + ∇χ, φ′ = φ − (1/c)∂χ/∂t; Ψ′ = e^{ieχ/ħc}Ψ (8.207); π̂ = p̂ − (e/c)**A** (8.208) for a particle of
  charge e. *Holds as stated* (Gaussian units). Rederived: π̂′Ψ′ = e^{ieχ/ħc}(p̂ + (e/c)∇χ − (e/c)**A** − (e/c)∇χ)Ψ.
  The transverse gauge ∇·**A** = 0 gives **p̂**·**A** = **A**·**p̂** (the contracted product; the components do not commute in
  general, [p_i, A_j] = −iħ∂_iA_j). Lean for the Dirac case: `Gauge.diracOp_gauge_pointwise`.
- **(8.209)–(8.210), p. 404 (PDF 418).** The Lagrangian density with prescribed potentials,
  ℒ(Ψ, ∇Ψ, Ψ̇, **A**, φ) = ℒ(Ψ, ∇Ψ, Ψ̇) + (iħe/2mc)Σ_i{∇_iΨ*·**A**(r_i)Ψ − **A**(r_i)Ψ*·∇_iΨ} − (e²/2mc²)Σ_i A²(r_i)Ψ*Ψ −
  Σ_j e_jφ(r_j)Ψ*Ψ, and the action (8.210). *Holds as stated* (it is (8.100) with the canonical momentum replaced by π̂
  in the kinetic term and φ added; checked by expanding −(1/2m)|π̂Ψ|²). *Depends on a choice (the clamped-nucleus setting and the
  boundary treatment, H-real):* **A** and φ are given functions, not dynamical variables, and the action contains no
  field term.
- **(8.211)–(8.213), p. 405 (PDF 417).** The Euler–Lagrange equation iħΨ̇ = (1/2m)Σ_i((ħ/i)∇_i − (e/c)**A**)²Ψ + (V̂ + Σe_jφ)Ψ; the
  split Ĥ⁰ + Ĥⁱ with Ĥⁱ = −(e/2mc)Σ(p̂_i·**A** + **A**·p̂_i) + (e²/2mc²)ΣA² + Σe_jφ. *Holds as stated* (H-real).
- **(8.214), p. 405 (PDF 417).** On a solution of (8.211), L⁰ = Σ_i{(−ħ²/4m)(Ψ*∇_i²Ψ + Ψ∇_i²Ψ*) − (ħ²/2m)∇_iΨ*·∇_iΨ} =
  −(ħ²/4m)Σ_i∇_i²(Ψ*Ψ), so that, as in the field-free case, the consequences of the net-flux constraint enter. *Holds
  as stated* with H-real (T1: the vector and scalar potentials drop out of the on-shell value for real prescribed
  potentials; checked above, not in Lean). *Depends on a choice (the representative and the prescribed-field
  setting):* the statement uses ℒ_G and fields that are not varied.
- **(8.215)–(8.217), p. 406 (PDF 420).** The atomic Lagrangian and action in the field, and ℒ⁰[Ψ, Ω, **A**, φ, t] =
  −(ħ²/4mN)∮∇ρ·n dS. *Holds as stated* with H-real and H-reg.
- **8.5.2, (8.218), pp. 406–407 (PDF 420, 419).** The constrained variation of the atomic action in the field: the
  second group has the covariant gradient (∇Ψ* + (ie/ħc)**A**Ψ*)δΨ·n. *Holds with an added hypothesis (H-family),*
  and *depends on a choice (the form of the variation):* the constraint of (8.116)–(8.117) is carried over
  unchanged, since it involves only ∇²ρ. The text states that the equations of motion "are assumed from this point
  on (they are in any case implied by the principle of stationary action, eqn (8.79))" (p. 407).
- **(8.219)–(8.221), p. 408 (PDF 422).** The current in the field j_B = j − (e/mc)ρ′**A** (8.220) enters the surface term;
  for δΨ = −(i/ħ)F̂Ψ, ΔW = F(Ω, t₂) − F(Ω, t₁) − ∫dt∮dS{(∂S/∂t)ρ_F − [J_F^d·n + ½(J_F·n + c.c.)]} (8.221), with the
  diamagnetic part J_F^d = −(e/mc)ρ_F**A** (8.222, at the top of p. 409). *Holds with an added hypothesis (H-family,
  H-real).* Rederived: the kinetic part of (ĤΨ)*(F̂Ψ) − Ψ*Ĥ(F̂Ψ) with Ĥ ∋ π̂²/2m is iħ times the divergence of (ħ/2mi)[Ψ*∇(F̂Ψ) −
  (∇Ψ*)F̂Ψ] − (e/mc)**A**Ψ*F̂Ψ. The paramagnetic and diamagnetic parts are separately gauge dependent; their sum is gauge
  invariant.
- **(8.223)–(8.224), p. 409 (PDF 421).** The Heisenberg-type balance in the field, and ΔW = ∫dt½{(i/ħ)⟨[Ĥ, F̂]⟩_Ω + c.c.}.
  (8.223) *holds as stated, for every region* (T5 with the diamagnetic current); (8.224) *holds with an added hypothesis
  (H-family).*
- **p. 409.** "Thus, the definition of an atom as a region of space bounded by a zero-flux surface … persists when the
  system is in the presence of an electromagnetic field and the charge density is correspondingly perturbed."
  *Holds with an added hypothesis:* that the perturbed density has a zero-flux basin partition (H-part, H-time).
  The balance laws persist for every region.

#### Force, virial and energy in a field (8.5.3, pp. 410–416)

- **(8.225)–(8.228), p. 410 (PDF 424).** The atomic principle in the field; the Hamiltonian
  Ĥ = Σ{π̂_i²/2m − Σ_αZ_αe²/|X_α − r_i| − eφ(r_i)} + Σ_{i<j}e²/|r_i − r_j| + Σ_{α<β}Z_αZ_βe²/|X_α − X_β| + Σ_αZ_αeφ(X_α)
  (8.226), π̂_i = p̂_i + (e/c)**A**(r_i) (8.227), for electrons of charge −e and nuclei of charge Z_αe; the alternative
  form of the variation (8.228). *Holds as stated*, and *depends on a choice (the clamped-nucleus setting):* the
  nuclear positions **X**_α are fixed parameters, and the nuclear terms are constants. (8.228) is written for a general
  charge e; "the charge must be replaced by −e" for electrons (p. 410).
- **(8.229)–(8.230), p. 411 (PDF 423).** m(i/ħ)[Ĥ, r̂] = π̂ (8.229); the atomic average of the momentum π(Ω) =
  m∫_Ω r ∂ρ/∂t dr + ½m∮dS{J_r·n + c.c. − (e/mc)ρ_r**A**·n} (8.230). (8.229) *holds as stated* (rederived:
  m(i/ħ)[π̂²/2m, r̂] = π̂). (8.230) *holds for every region apart from its diamagnetic term, which has two open points.* The sign:
  for electrons, π̂ = p̂ + (e/c)**A** and the diamagnetic term reads +(e/mc)ρ**A**; I read the sign printed in (8.230) as
  the general-charge convention of (8.228) and did not settle whether it is an oversight. The factor: (8.221) to (8.223) and
  (8.228) as printed, with the charge e of (8.228), give −2(e/mc)ρ_r**A**·n inside the braces for F̂ = m r̂, and (8.230) has half of
  that. The two agree if the cc of (8.230) is read as acting on the whole bracket, J_r·n − (e/mc)ρ_r**A**·n; the page prints the cc
  before the diamagnetic term. Not settled (section 9).
- **(8.231)–(8.238), pp. 411–412 (PDF 423, 426).** (i/ħ)[Ĥ, π̂] = (i/ħ)[V̂ − eφ, p̂] + (i/2mħ)[π̂², π̂] (8.231); the first
  commutator −∇V̂ + e∇φ (8.232); the second, −(e/2mc){π̂×**B** − **B**×π̂} (8.233), evaluated in (8.234)–(8.237) from [π̂_y²,
  π̂_x] = iħ(e/c){π̂_yB_z + B_zπ̂_y} (8.235) and [π̂_z², π̂_x] = −iħ(e/c){π̂_zB_y + B_yπ̂_z} (8.236), which sum to [π̂²,
  π̂_x] = −iħ(e/c){(**B**×π̂)_x − (π̂×**B**)_x} (8.237); the force on the electrons in Ω, F(Ω, **B**, φ, t) = ⟨−∇V̂⟩_Ω +
  ⟨e∇φ⟩_Ω − (e/4mc){⟨π̂×**B** − **B**×π̂⟩_Ω + c.c.} (8.238). *Holds as stated* (the Lorentz force of the electron
  convention) for the commutator force; for a time-dependent **A** the operator π̂ depends on time and dπ̂/dt has the further
  term (e/c)∂_t**A**, which (8.238) does not contain. Rederived: (i/ħ)[f, p̂] = −∇f; and [π̂_y, π̂_x] = iħ(e/c)B_z for π̂ = p̂ + (e/c)**A**.
- **(8.239)–(8.241), p. 413 (PDF 425).** F(Ω, **B**, φ, t) = m⟨∂J_π/∂t⟩_Ω − ∮σ·n dS + (e/c)∮dS[{**A**J + J**A**} +
  (e/mc)ρ**AA**]·n (8.239); for a stationary state in uniform fields the interior force is "generated in [its]
  entirety by the mechanical and magnetic pressures acting on the atom's surface" (8.240)–(8.241). *Holds with an
  added hypothesis (H-stat)* for (8.240)–(8.241), and *for every region.* The signs are those of the electron convention.
  Rederived: the kinetic stress built from π̂ = p̂ + (e/c)**A** is −(1/m)Re[(π̂_kΨ)*(π̂_lΨ)], whose expansion gives, besides
  the term of σ built from ∇, the cross term −(e/c)(A_kj_l + j_kA_l) and the diamagnetic term −(e²/mc²)ρA_kA_l; minus the
  flux of these is the pair of extra surface terms of (8.239). The split into σ and the explicit **A** terms is gauge
  dependent; the sum is gauge invariant. Lean for Dirac–Maxwell on boxes: `DiracStress.matter_force_box`,
  `DiracStress.total_force_box`.
- **(8.242)–(8.246), p. 414 (PDF 428).** The commutators of the virial generator r̂·π̂: (i/2mħ)[π̂², r̂]·π̂ = π̂²/m = 2T̂_π (8.243);
  (i/ħ)[V̂ − eφ, r̂·π̂] = −r̂·∇V̂ + e r̂·∇φ (8.244); the magnetic term (8.245); the sum (8.246) = 2T_π(Ω) + 𝒱_b(Ω) +
  𝒱_φ(Ω) + 𝒱_B(Ω). *Holds as stated.*
- **(8.247)–(8.248), p. 415 (PDF 427).** The alternative expression (8.247) and the virial theorem in the field
  −2T_π(Ω) = 𝒱(Ω, **B**, φ) = 𝒱_b + 𝒱_φ + 𝒱_B + 𝒱_π̇ + 𝒱_s + 𝒱_s^B (8.248). *Holds with an added hypothesis: H-net.* The
  text: "the first of the terms in the first surface integral vanishes because of the zero-flux surface condition
  defining the atom". That term is −(ħ²/4m)∮∇ρ·n dS (the page prints the minus sign), the net flux, and only its vanishing is used.
- **(8.249)–(8.250), pp. 415–416 (PDF 427, 430).** The energy of an atom in the field is *defined* as
  E(Ω) = T_π(Ω) + 𝒱(Ω, **B**, φ) = −T_π(Ω) (8.249), and "yields the average value for the total system when summed over
  all the atoms", E_e = Σ_Ω E(Ω) = ⟨Ĥ⟩ (8.250), the second equality assuming "that no external mechanical forces act
  on the nuclei". The first equality of (8.249) *depends on a choice (a definition):* the average electronic
  potential energy is set equal to the virial of the forces over the basin, which is the potential energy only for a
  potential homogeneous of degree −1. The second equality of (8.250) **does not follow.** The virial theorem of the
  whole system with a potential Σ_k U_k of homogeneity degrees n_k gives 2T = Σ_k n_kU_k. For hydrogen in a uniform
  field 𝓔 (atomic units, Ĥ = p̂²/2 − 1/r + 𝓔z, the nucleus at the origin), 2T = ⟨1/r⟩ + 𝓔⟨z⟩, so
  ⟨Ĥ⟩ = T − ⟨1/r⟩ + 𝓔⟨z⟩ = −T + 2𝓔⟨z⟩. With ⟨z⟩ = −(9/2)𝓔 to first order (the polarizability of hydrogen),
  ⟨Ĥ⟩ = −T − 9𝓔² to second order, while Σ_Ω E(Ω) = −T. The atom is neutral, the net force on the proton is zero, and
  the stated proviso holds. The research code's list of verified errata (rfwb `docs/concordance/ERRATA.md`, item 2)
  records the same failure. The companion document (`concordance/lchem-to-selector.md`, section 6) derives the polarizability
  and the energy through second order and checks them in exact arithmetic (`concordance/lchem-to-selector-hydrogen-stark.wls`).

#### Polarizability and susceptibility (8.5.4, pp. 416–422)

- **(8.251), p. 416 (PDF 430).** The force density F(r, t) = N∫dτ′Ψ*(−∇₁V̂)Ψ. *Holds as stated*, a definition by the same
  mode of integration. The statement that the definition of atomic properties "and its consequences are a result of
  the existence of the atomic principle of stationary action, as opposed to being the result of necessary, but
  otherwise arbitrarily imposed definitions" (p. 416) *does not follow:* additivity follows from H-part and the
  single-electron recipe, and the recipe, with its symmetrization, is a definition (register entry E4).
- **(8.252)–(8.258), pp. 417–418 (PDF 429, 432).** The expansion of the dipole moment and of the state in powers of the
  field (8.252)–(8.254); the first-order density ρ⁽¹⁾ (8.255); μ⁽¹⁾ = −e∫rρ⁽¹⁾dr·𝓔 = α·𝓔 (8.256)–(8.257); the polarizability
  density α(r) = −erρ⁽¹⁾(r) (8.258). *Holds as stated* (definitions and the first-order expansion of N∫dτ′Ψ*Ψ).
- **(8.259)–(8.260), p. 418 (PDF 432).** The atomic dipole in the field is that of the perturbed basin Ω₀ + δΩ; to first
  order α(Ω) = α_b(Ω) + α_s(Ω), with the basin term α_b = ∫_Ω α(r)dr and the surface term α_s = −e∫_{δΩ} rρ⁽⁰⁾dr·𝓔⁻¹.
  *Holds with an added hypothesis:* the boundary is displaced smoothly to first order and ρ⁽⁰⁾ is smooth across it
  (H-reg). The transport formula gives the surface term as the integral of rρ⁽⁰⁾ times the normal displacement.
  The displacement is fixed by the requirement that the surface remain a zero-flux surface of the perturbed density;
  it is a property of the selector, not of the action.
- **(8.261), p. 419 (PDF 431).** The surface terms cancel on summing over atoms, since δS(Ω|Ω′) = −δS(Ω′|Ω), and
  α = Σα_b(Ω). *Holds with an added hypothesis:* H-part and continuity of ρ across the shared surface.
- **(8.262)–(8.264), p. 419 (PDF 431).** The density operator ρ̂(r), the density as ⟨0|ρ̂|0⟩, the transition density
  ρ_{0k} = ⟨0|ρ̂|k⟩. *Holds as stated.*
- **(8.265)–(8.270), p. 420 (PDF 434).** ρ⁽¹⁾(r) = 2Σ′_k D_{0k}ρ_{0k}(r)/(E₀ − E_k) (8.265), with D_{0k} = −e∫rρ_{0k}dr
  (8.266), and the resulting α(r) (8.267), the polarization susceptibility α(r′, r″) (8.268), α(r′) = ∫dr″α(r′, r″)
  (8.269), α_b(Ω) = ∫_Ω dr′∫dr″α(r′, r″) (8.270). (8.266), (8.269) and (8.270) *hold as stated.* (8.265), (8.267) and
  (8.268) **do not follow as printed: the sign of the energy denominator.** With the interaction −μ·𝓔 and
  μ = −eΣr, second-order perturbation theory gives, for a real eigenbasis and a nondegenerate reference state, ρ⁽¹⁾ =
  2Σ′_k D_{0k}ρ_{0k}/(E_k − E₀) (in general ρ⁽¹⁾_j = 2 Re Σ′_k ρ_{0k}D_{k0,j}/(E_k − E₀)). With the printed
  denominator the polarizability ∫α(r)dr = 2Σ′_k D_{0k}²/(E₀ − E_k) is negative. An exact check for an electron in a
  one-dimensional harmonic well (ħ = m = e = ω = 1; `bader-1990-ch08-eq8265-sign.wls`, Wolfram Language) compares the
  sum over states with the exact first-order density e ρ₀′/ω² of the displaced well. With (E_k − E₀) the two agree and
  α = +1; with the printed form the density has the opposite sign and α = −1. The statement that D_{0k} is independent of the origin because the zero-order states are orthogonal *holds as
  stated.*
- **(8.271)–(8.278), pp. 420–422 (PDF 434, 433, 436).** The magnetic dipole m = (1/2c)∫r×J dr (8.271), the density
  m(r) (8.272), the expansion in **B** (8.273), the magnetization density χ(r) (8.274)–(8.276) with the field-induced
  current (8.275), the atomic basin term χ_b(Ω) (8.277) and χ = Σχ_b (8.278). (8.275) *does not follow as printed:* its
  second product Ψ⁽⁰⁾*∇Ψ⁽¹⁾ should be Ψ⁽⁰⁾∇Ψ⁽¹⁾*, as in (8.276); the rest *holds as stated* (section 9). Rederived:
  the diamagnetic term of (8.276), −(e²/4mc²)ρ⁽⁰⁾(r·r**I** − **rr**), is (1/2c)**r**×(−(e²/mc)ρ**A**)/**B** for
  **A** = ½**B**×**r**; the paramagnetic term has the coefficient of (8.276) for a real Ψ⁽⁰⁾ and a purely imaginary Ψ⁽¹⁾. The
  statement that the surface contribution vanishes for a magnetic field, "since Ψ⁽¹⁾ is purely imaginary" (p. 422),
  *holds with an added hypothesis:* a real zero-order state and a time-reversal-odd perturbation, so ρ⁽¹⁾ =
  2N Re∫Ψ⁽⁰⁾Ψ⁽¹⁾ = 0. Open-shell and spin–orbit states were not examined (open items, section 8 below).

### 4.8 Section 8.6 (pp. 422–425)

- **pp. 422–424 and (8.279)–(8.280) (PDF 436, 435, 438).** Dirac's transformation function, Feynman's sum over paths
  ⟨q₂t₂|q₁t₁⟩ = (1/N)∫exp{(i/ħ)∫L dt}δq(t) (8.279), the path integral, and Schwinger's principle restated (8.280). *Holds as stated* at
  the level of the formal path integral (the measure and the normalization are formal), and (8.280) is (8.78).
- **(8.281)–(8.286), pp. 424–425 (PDF 438, 437).** δW₁₃ = δW₁₂ + δW₂₃ (8.281); the partition {Ω_i(t)} "afforded by the
  zero-flux boundary condition" (8.282) "ensures the spatially additive property of the action" (8.283) and of its variation
  (8.284), with W[Ω] = ∫ℒ[Ω(t)]dt (8.285), and the decomposition (8.286) of the variation of the transformation function into a sum
  over atoms. (8.281) *holds as stated.* (8.283)–(8.286) *hold with an added hypothesis:* H-part. The zero-flux condition is not
  what makes the action additive: any partition of space into disjoint regions integrated by the same recipe is additive
  (Lean for basins: `BasinInt.hasSum_basin_integral`, `Cusps.integral_eq_sum_atoms`). The condition ensures that the pieces
  are invariant regions, so each has the properties of section 6.3. The "projection of the Lagrangian function operator on to
  the subsystem" is the same symmetrized recipe (E4) applied to ℒ.
- **p. 424.** The closing claim that finding atoms within quantum mechanics "is what Schwinger's principle makes possible"
  *does not follow.* The principle supplies the balance laws; the atoms come from the selector (section 6.2).
- **p. 425.** The remark that the open systems satisfying (8.282) "can assume many forms, from individual atoms to linked
  grouping of atoms … up to the total system" *holds* (a union of basins is again invariant; Lean
  `BasinInt.invariant_iUnion`).

## 5. Where the argument goes off the rails

Each point below names the equations, says what the text claims, what follows, and whether the project's analysis is
confirmed, corrected or extended.

### 5.1 The representative of the Lagrangian density (confirmed; made exact)

*Equations:* (8.100), (8.104)–(8.105), (8.107), (8.112), (8.133)–(8.135).

The text chooses the gradient form of the kinetic term, (8.100), and notes that on shell it gives "the difference
between the two kinetic energy expressions" (p. 377). That difference is −(ħ²/4m)∇²ρ, so the regional Lagrangian is a
boundary flux (8.112). The justification offered for (8.100), that it yields Schrödinger's equations, does not
distinguish it from its equivalents.

By T2 the first variation over any family of regions is the generator-current flux plus ((1 − λ)/4) times the
variation of the net flux, for the representative ℒ_G + λ(ħ²/4m)Σ∇_i²(Ψ*Ψ). Within this family the condition on the
region is the same for every λ ≠ 1 (the net flux is stationary) and absent at λ = 1. So the project's wording "another
valid representative gives another condition" is exact for other divergences (the divergence of a field K adds the
flux of K to the regional value and its variation to the condition; the constant case is proved, `Determination.exists_const_regional_value`),
and for the Laplacian family the statement is "the same condition, or none".

The gradient form is natural because it contains only first derivatives, which is the form for which the natural
boundary condition (5.62) is stated. That is a convention. For the first-order Dirac density the on-shell value is zero
at every point (`Bridge.lagrangian_zero_of_diracAt`), so every region has regional action zero and the first
variation is the boundary-current flux for every region (`Action.regional_action_identity_box`, proved for boxes): the
Dirac density is a K-type representative. A second-order representative is a different Lagrangian with extra solutions (HANDOFF Part 11).

### 5.2 The regional integral is a boundary flux, so zero net flux does not fix the region (confirmed; extended)

*Equations:* (8.112), (8.113), the paragraph of p. 379, and the last paragraph of 8.3.2.

Bader writes "net flux" himself: an arbitrarily defined surface "whose Lagrangian integral might vanish at some time t
because of the vanishing in the net flux" (p. 379). The step from "vanishes for all intervals" to "zero flux at every point of the surface"
does not follow, for three independent reasons.

1. For a family continuous in time the demand is zero net flux at each time (`OpenAtom.Line.regional_lagrangian_zero_iff_net_flux`).
2. Fixed regions satisfy it. For the free solution sin x e^{−it/2} on the line, every interval of length π has zero
   integrated Lagrangian at every time, and the interval beginning at π/4 has ρ′ = 1 at both ends
   (`OpenAtom.Line.net_flux_does_not_select`). The demand therefore does not force the surface to evolve with the state.
3. For the periodic density 2 + cos x, [−π, π], the closure of the basin of the maximum at 0, and [1/10, π − 1/10], which
   contains no maximum, both have zero net flux (`Determination.netFlux_zero_not_unique`).

The converse also fails, so the pointwise condition does not define the atom either: [0, π] has ρ′ = 0 at both ends and
holds the maximum on its boundary (`Determination.pointwise_flux_zero_boundary_peak`). What fixes the atom is the
basin structure: invariance under the gradient flow with an attractor inside and coverage almost everywhere (the
determination theorem, section 6.2). Extension of the project's analysis: the constraint that the variation actually
uses is again the net flux (section 5.3).

### 5.3 The surface condition is imposed, not derived (confirmed; sharpened)

*Equations:* (8.114)–(8.117), (8.134)–(8.135), and the claims of pp. 397 and 402.

The text says it is imposed. In chapter 8: "amounts to imposing the variational constraint" (p. 380). In chapter 5,
which chapter 8 repeats: for an arbitrary region "further progress … is not possible", and the result is obtained
"when the subsystem Ω is restricted to one which satisfies a particular variational constraint"; "the topological
definition of an atom implies the zero-flux surface condition" (p. 158, PDF 170); and (5.100) "applies only to regions
of space bounded by surfaces which satisfy the variational constraint" (p. 161, PDF 171). The constraint is introduced
to define the class of regions to which the variational statements apply. That is a legitimate definition, and
the basins are admissible for it: for a stationary state, families of basins of the trial density meet the
condition (`BasinInt.hasDerivAt_G_over_atoms`, with the continuity of the family assumed).

What does not follow is the reading of this as a selection: p. 397 ("applicable only to a region … bounded by a
zero-flux surface"), p. 402 ("applies uniquely", "defines an atom"), and (8.183) ("a quantum mechanical definition of
an atom"). Three points sharpen the project's analysis.

- Only the net-flux consequence (8.116)–(8.117) of the condition is used. By `OpenAtom.variation_is_current_iff` the
  atomic statement holds exactly when the first variation of the net flux vanishes.
- The class of admissible trial functions is itself restricted by hypothesis: each trial density must have a zero-flux
  surface deformable into that of the state (H-family). The Lean statement takes the family as a hypothesis.
- The constraint is the device that converts the variation of ℒ_G into the variation of ℒ_K (T2). Choosing ℒ_K needs
  no constraint.

### 5.4 The setting hides the Maxwell term (confirmed, with a correction)

*Equations:* (8.209)–(8.217), (8.226), (8.250).

Confirmed: the potentials **A** and φ of (8.209) are given functions, the action (8.210) has no field term, the
variation is taken only with respect to Ψ, and the nuclei sit at fixed **X**_α (8.226). Correction: within the
Schrödinger theory this omission does no harm. For real prescribed potentials the on-shell density is −(ħ²/4m)Σ∇²(Ψ*Ψ)
(T1, (8.214)), so the nonrelativistic setting is a case where the density is a pure divergence for any such
potentials. The difficulty is therefore larger than the clamped-nucleus Lagrangian, and clamping is not its cause. What
the setting hides is what the representative does when the field is dynamical.

- The first-order Dirac matter density vanishes on shell, so the matter action is stationary under every
  deformation of every region, and the motion of the region contributes no term (proved in Lean:
  `Bridge.lagrangian_zero_of_diracAt`, `Action.regional_action_derivative_of_vanishing`).
- With the Maxwell field dynamical the on-shell regional action of the electron–Maxwell system is the integral of the field
  term; nuclear and prescribed-source terms add their own on-shell density (for dynamical nuclei −(ħ²/4M_s)∇²n_s, for clamped
  sources −ρ_nφ + **J**_n·**A**/c), which is not zero in general and is left out of what follows. In Gaussian
  units ℒ_EM = −F_μνF^μν/16π = (E² − B²)/8π on shell, a bulk density. The shape derivative of the field term is the surface
  integral of (E² − B²)/8π times the displacement. It is nonzero for every displacement of one sign that is supported where
  E² > B²; a displacement that changes sign can leave it unchanged. Stationarity needs the complete on-shell density to vanish
  for every displacement, and where the other terms vanish on the surface that requires E² = B² at every point of the
  surface (for a star-shaped surface this is the first-variation formula of the Fable consultation,
  `build/review-packages/fable-rigidity/ANSWER.md`, section 8, Proposition 8.1). So no such surface on which E² > B² at
  some point is stationary. This is argued from the shape
  derivative (HANDOFF Part 11 and the consultation); it is not yet a Lean theorem.
- If the surface is varied together with the fields (a free-boundary problem), the natural boundary condition is the
  vanishing of the normal energy–momentum flux, T^μ_ν n_μ = 0, for the tensor of the coordinate variation, which is the
  canonical one; the symmetric stress used next differs from it by a Belinfante term, and that the free-boundary conditions of the
  full action imply the symmetric condition depends on the admissible boundary variations and is not shown here. For the
  Maxwell field alone the symmetric stress tensor is invertible wherever the field is not null, so this condition has no
  solution there. For the total Dirac–Maxwell
  stress only a necessary condition is shown, that the determinant of the stress vanishes on the surface. Both
  statements are argued, from the consultation, section 8, Propositions 8.2 and 8.3, and are not proved here.
- What is proved at this layer is balance, not selection: `Maxwell.force_balance_box`, `Maxwell.poynting_box`,
  `DiracStress.total_force_box`.

With moving nuclei the Lagrangian has nuclear kinetic terms and the relevant field is the mass-weighted multicomponent
density; the frame of the nuclei enters the selector postulate (E9). Both lie outside chapter 8.

### 5.5 The constraint is vacuous for the force law and net-flux-only for the virial theorem (extension)

*Equations:* (8.170)–(8.172), (8.189)–(8.193), the unnumbered equation of p. 400, the sentence after (8.201), (8.247).

- **Translation.** For ρ_ε(r) = ρ(r − ε) the region of zero flux is Ω + ε. The left side of (8.171) is
  (ħ²/4m)ε·∮[n∇²ρ − n·∇∇ρ]dS. Both terms equal ∫_Ω ∂_k∇²ρ dr, so the sum vanishes for every closed surface (T6). Equation
  (8.169) is already (8.172). The force law is the integral of the local law over any region.
- **Scaling.** For ψ_ε = ζ^{3/2}ψ(ζx) the density is ζ³ρ(ζx), the zero-flux region scales to Ω/ζ, and N(ε) = ζ²N(0), so
  the value of the constraint is 2εN(0). The family used in (8.187) to (8.189) is Ψ(ζr), the factor ζ^{3/2} being dropped on
  p. 398: the density is ρ(ζx), the region again Ω/ζ, and N(ε) = ζ⁻¹N(0), so the constraint (8.189) is −εN(0) = 0. Either
  way it says that the net flux vanishes.
- **Bader's own statements.** The unnumbered equation of p. 400 is the virial theorem of an arbitrary region, with
  the term (ħ²/4m)∫_Ω∇²ρ. The sentence after (8.201) applies the theorem to "an atomic volume for which the integral of
  ∇²ρ(r) vanishes". In (8.247) the term that "vanishes because of the zero-flux surface condition" is the net flux.

So no atomic theorem of the chapter uses the pointwise condition. It enters only through the topological definition of the
atom, which is what makes the region invariant, and through the response of the surface in section 8.5.4. This
corrects the sentence on p. 397 and the summary on p. 402, and it refines the project's wording that the theorems
"hold on the basins as consequences, each with the hypotheses it needs": the force law needs none, the virial theorem
needs zero net flux, and the atomic variation principle needs the constraint for the family at hand.

### 5.6 A free displacement of the surface is in general not stationary (extension)

*Equations:* (8.118), (8.133)–(8.135).

The third group of (8.118) is ∮ℒ δ_ΨS dS. If the shift δ_ΨS were independent of δΨ, stationarity under it would require
the on-shell density, ∝ ∇²ρ, to vanish on the surface (T3). A zero-flux surface has no reason to satisfy this. In one
dimension it fails: the zero-flux point between two maxima is a minimum, where generically ρ″ > 0. So the zero-flux
surface is in general not a stationary point of its own atomic action under a free displacement; it is one only where ∇²ρ
vanishes on it (a degenerate minimum can do this). The derivation avoids this by
tying the shift to the variation of the field through (8.117) ("as conditioned by the continuous variation in the
admissible trial function", p. 385). This is the form of the variation on which the result depends (verdict *depends
on a choice*). It is argued here and by `OpenAtom.hasDerivAt_Gval`, not stated as a theorem about zero-flux surfaces.

### 5.7 Claims that go beyond what was shown (extension)

- p. 379, "the quantum definition of an atom": a definition that does not fix the region (section 5.2).
- p. 376 and Fig. 8.2 (p. 389): "no contributions from the intervening times", "or from the time-like surface":
  (8.137) has a time-integrated surface term, removed only by (8.142).
- p. 397 and p. 402: sections 5.3 and 5.5.
- p. 416: atomic properties as "a result of the existence of the atomic principle of stationary action". The mode of
  integration and the symmetrization are definitions (atomic observables as stated regional integrals, E4), and additivity is
  a property of any partition.
- p. 424: additivity "ensured" by the zero-flux condition. It is ensured by the partition (H-part).
- p. 424: "this is what Schwinger's principle makes possible". The principle gives balance laws; the atoms come from
  the selector.

### 5.8 Errors in section 8.5 outside the main argument

The second equality of (8.250) fails in a uniform field (hydrogen; section 4.7). The energy denominators of (8.265),
(8.267) and (8.268) have the wrong sign (checked in exact arithmetic). Section 9 lists the misprints and slips, and
section 5.9 sorts these errors by cause.

### 5.9 The terms of ℒ_chem: omitted, partially included, and slips

ℒ_chem is the Lagrangian density of relativistic electrons, the electromagnetic field and, where included, quantum
nuclei; ℒ_BO is its clamped-nucleus special case. Chapter 8 is built on a nonrelativistic form of ℒ_BO. Measured
against ℒ_chem, its treatment of the field has three kinds of defect.

1. **Omitted: the terms of ℒ_chem beyond the Schrödinger Lagrangian with prescribed potentials, (8.209)–(8.217) and
   (8.226).** The potentials **A** and φ are prescribed functions. The action (8.210) has no Maxwell term and is varied
   only with respect to Ψ. The nuclei sit at fixed positions, so no nuclear kinetic term appears. ℒ_chem adds the
   field's own density −F_μνF^μν/16π (Gaussian units), the coupling of the dynamical field to the matter current, the
   kinetic terms of the nuclei and the Dirac form of the electron term. For the nonrelativistic electron the omission
   is harmless for the on-shell identity (8.214), which holds for any real prescribed potentials (section 5.4). What it
   hides is the dynamical field. With the field term of ℒ_chem the on-shell density of the electron–Maxwell
   action is the field density (E² − B²)/8π; nuclear terms and prescribed sources add their own on-shell density (for dynamical
   nuclei −(ħ²/4M_s)∇²n_s, for clamped sources −ρ_nφ + **J**_n·**A**/c). A surface is stationary under every displacement only
   if the complete on-shell density vanishes on it, and where the added terms vanish on the surface only if E² = B² at every
   one of its points, so no such surface on which E² > B² at some point is stationary, and for the symmetric Maxwell stress
   alone the free boundary has no solution where the field is not null (section 5.4). This is argued from the shape derivative (HANDOFF Part 11 and
   the Fable consultation); it is not yet a Lean theorem. The flux the field section lacks is the field's own. With **A** and
   φ prescribed there is no Maxwell stress or Poynting flux across the atomic boundary and no field momentum or field
   energy inside the atom, so the force on the electrons is balanced by nothing on the field side and the atomic energy
   has no share of the field energy. The flux of the matter current that the section does keep, in (8.230) and (8.239),
   is a balance law and does not select the boundary (section 6.1).
2. **Partially included, and wrong: the external field in the energy, (8.226) and (8.238)–(8.250).** The external field is
   included where it enters the Hamiltonian, the force and the virial: π̂ carries **A** (8.227); the electric and the
   magnetic force enter the force law (8.238)–(8.241); the virials of the external electric force, 𝒱_φ(Ω), and of the
   magnetic force, 𝒱_B(Ω), enter the virial theorem (8.246)–(8.248). The energy is not treated in the same way.
   Equation (8.249) takes the total virial for the potential energy, E(Ω) = T_π(Ω) + 𝒱(Ω, **B**, φ) = −T_π(Ω), and (8.250)
   asserts that the atomic energies sum to ⟨Ĥ⟩. For a uniform electric field, with the origin of the virial at the
   zero of the potential, the virial of the external force is minus the external potential energy U_ext, 𝒱_φ = −U_ext.
   So (8.249) puts −U_ext where the energy needs +U_ext, and it counts the magnetic virial, which is not an energy. For an
   electric field alone the two differ by 2U_ext. Hydrogen in a uniform field has ⟨Ĥ⟩ = −T + 2U_ext = −T − 9𝓔² (section 4.7), and the research
   code's list of verified errata records the same failure (rfwb `docs/concordance/ERRATA.md`, item 2). The field's own
   energy does not appear at all. Section 8.5 points to other papers "for the application of these ideas" (p. 422): Laidig
   and Bader 1990 (J. Chem. Phys. 93, 7213), Keith and Bader 1993 (J. Chem. Phys. 99, 3669) and Bader and Keith 1993
   (J. Chem. Phys. 99, 3683). Whether the same partial inclusion carries into those papers is unchecked: for the two
   1993 papers only the abstracts are local, and the 1990 paper was not read for this document.
3. **Slips not caused by the omission: (8.265), (8.267) and (8.268).** The energy denominators have the wrong sign
   (section 4.7; exact check in `bader-1990-ch08-eq8265-sign.wls`). They would be wrong for any Lagrangian. The misprint
   in (8.128), the factors of N and the sign convention of e in (8.230) are of the same kind (section 9).

Section 6.5 says how each should go under ℒ_chem.

## 6. How it should go

### 6.1 Layer 0: Schwinger's principle gives balance laws for every region, with flux terms

Schwinger's principle applied to a region Ω(t) gives, for any smooth family of regions and for the Laplacian family of
representatives ℒ_λ, the field equations (the bulk terms), the generators at the two time end-points, and surface
terms through the time-like boundary. Within that family the surface terms have the same form for every representative; only a
term proportional to the variation of the net flux depends on the representative. A general divergence added to the density
adds the variation of its boundary flux and can change the end-point generators (section 5.1).

- **Gradient representative ℒ_G.** The surface term is minus the flux of the generator current, minus the generator
  carried by the moving boundary, minus a quarter (atomic units) of the variation of the net flux of ∇ρ:
  `OpenAtom.surfTerm_eq_current_net_flux`, `OpenAtom.hasDerivAt_action`; stationary form
  `OpenAtom.variation_eq_current_add_net_flux`.
- **Laplacian representative ℒ_K.** The last term is absent for every family of regions (`OpenAtom.variation_equivalent_functional`
  at λ = 1, stationary; the time-dependent form is proved for one particle without a vector potential:
  `OpenAtom.hasDerivAt_actionK_on_solution`, `OpenAtom.lagK_eq_residuals`).
- **First-order Dirac density.** The surface term is the flux of the boundary current (iħc/2)(ψ̄γ^μη − η̄γ^μψ), and the
  motion of the region contributes nothing (`Action.regional_action_identity_box`,
  `Action.regional_action_derivative_of_vanishing`; boxes, no Maxwell dynamics).

The balance laws themselves do not need the action's surface term. For every moving region the population, the
momentum, the virial and any property density with a local balance obey (8.141) (T5, T6). They come from the local
conservation laws, which are the Noether identities of translation, dilation and phase, together with the transport
theorem for a moving region. Lean: `OpenAtom.total_derivative_at_time`; `Core.local_ehrenfest`, `Core.local_virial`,
`Core.box_ehrenfest`, `Core.box_virial`; `ManyBody.schroedinger_marginal_force`, `ManyBody.schroedinger_virial_box`;
`Open.dirac_charge_balance_translating_box`; `DiracStress.matter_force_box`, `DiracStress.total_force_box`. The
stress and the current pair are named plug-ins (E5, E6): a balance statement names them.

What is conditional is the atomic variational statement (8.143)–(8.148): for ℒ_G it needs the constraint (8.117), and
equality of the variation of the regional action to the end-point generators additionally needs the time-integrated surface
term of (8.137) to vanish.

### 6.2 Layer 1: the selector postulate and the determination theorem fix the atom

The atoms of a Dirac–Maxwell system are the ascent basins of the positive electron number density J⁰ = ψ†ψ on a
named nuclear-rest-frame slice, labeled by its maxima, nuclear or not (the selector postulate, E9; the Dirac atom is
given by a selector, E2). The postulate is motivated by the role of J⁰ in the Maxwell source (D1, E6) and does not
derive the gradient-basin choice. In the nonrelativistic limit the field is the electron density ρ and the basins are
Bader's atoms. Chapter 8 contains no counterpart of this step.

- **Determination.** For a tame field (continuously differentiable, bounded, Lipschitz), an open region that no solution
  enters or leaves, containing a point a and no other peak in its closure, has this property: a point that ascends to
  some peak lies in the region exactly when it lies in the basin of a (`Determination.mem_iff_mem_basin`). With coverage almost everywhere, the region
  and the basin agree almost everywhere, and two such regions agree with each other (`Determination.ae_mem_iff_mem_basin`,
  `Determination.ae_unique`). The basin itself meets the hypotheses when the peaks are attracting
  (`Determination.basin_meets_hypotheses`), so the hypotheses are not vacuous. For J⁰: `Determination.j0_atom_determined`,
  `Determination.j0_selector_atom_determined`.
- **Coverage.** `Basins.ae_basin_peak`, `Basins.ae_basin_max_of_morse`, `Basins.j0_partition`, `BasinInt.j0_allPeak_partition`;
  with point singularities `Cusps.atom_partition`.
- **Zero flux as a property of the basin.** At a regular patch of a basin boundary ∇ρ·n = 0, because the gradient field is
  tangent to an invariant surface (`BasinInt.Invariant.fderiv_boundary_eq_zero`, `BasinInt.basin_boundary_gradient_flux_zero`,
  `BasinInt.j0_basin_boundary_flux_zero`). The condition is not a separate rule. Given a selector field, the *form* of the
  condition is fixed by covariance: a boundary rule built at each point from one scalar field and its gradient and
  covariant under rotations and reflections is a multiple of the gradient, so its flux condition is the zero-flux
  condition of the gradient wherever the multiplier is nonzero (`SurfaceLaw.covariant_parallel`,
  `SurfaceLaw.flux_iff_of_parallel`, which assumes a nonzero factor). That explains the form of
  the condition and does not choose the field. The full surface law, that no other local first-order covariant
  condition determines the atoms, is a stated target (HANDOFF Part 11, "The surface law: statement and plan"). Proved in
  Lean: the covariance part; the angle reduction (`SurfaceLaw.CovariantCondition.exists_factor_angle`: a covariant condition
  on the normal prescribes only the angle to the gradient); the exclusion of conserved currents (`SurfaceLaw.volume_basin_eq_zero`,
  `SurfaceLaw.not_partition_of_stationary_current`: a divergence-free tame flow has no basin of positive volume); and the
  matter side of the Maxwell source (`SurfaceLaw.hasDerivAt_diracAction_timeComponent`: the Dirac action's variation with
  respect to the time component of the potential has the source −qψ†ψ). Argued: the rigidity of angles other than a right
  angle (HANDOFF Part 11, "Rigidity (part 3) answered"), and the absence of surface stationarity for the full action. The
  choice of J⁰ as the field is the selector postulate.
- **The nonrelativistic limit.** If ∇J⁰ converges locally uniformly to the gradient of the limiting density, zero flux
  passes to the limit at moving points (`Select.zero_flux_limit_moving`, `Select.decayingState_locally_uniform`). The
  convergence is assumed, and the convergence of basins is not proved.
- **Limits.** That any molecular density meets the hypotheses is not shown; point nuclei give cusps that a tame field
  excludes. That a region bounded by a surface of zero flux is invariant is not shown (the converse of
  `Invariant.fderiv_boundary_eq_zero`), and zero flux alone does not identify a complete basin containing one interior attractor (section 5.2). No general
  impossibility theorem for boundary selection from the full Dirac–Maxwell action is established. The frame is named; its
  uniqueness and moving nuclei are open.
- **Candidate, not part of the argument: a Lovelock-style uniqueness theorem (Gemini; unreviewed).** A derivation
  proposed for 1.12.0 (full text, with the findings below, in `gemini-selector-zero-flux.md`) would turn the selector
  postulate and the zero-flux condition into uniqueness statements of an action principle. Part I: five axioms (compact
  torsor probability, minimal derivative order, reparametrization invariance, 0-jet naturality, neutral decoupling) and a
  four-lemma chain give a unique coupled action, ∫[L₀ + Q_χ(χ̇ − A_i ḃ^i)] dt, for the phase-torsor selector. Part II:
  imposing 1-jet locality on H¹(Ω), gauge invariance, sesquilinearity, coercivity and parity is claimed to remove the
  divergence ambiguity between the gradient and Laplacian kinetic densities (item 1 of section 1.1); then a variation of
  the open-subsystem action under local multiplicative scalings of the 1-body density matrix, δψ = (ε − iα/ħ)ψ, is
  claimed to give the pointwise condition ∇ρ·n = 0. Three guardrails: the variation class is the local 1-body scaling
  (unrestricted δψ forces ∇ψ·n = 0, which fails on nodal surfaces; a constant ε gives only net flux), the proof lives on
  the 1-RDM functional, and the statement is an on-shell selection of a domain, not off-shell moving-boundary dynamics.
  *Findings of the recording agent, not a review:* (a) the parity step of Lemma 4 is invalid as written; the project's
  own covariance result (`SurfaceLaw.covariant_parallel`, above) is the proved form of the argument and should be the
  model; (b) the claim that no divergence term can be built from (ρ, g) is false in general, since ∇²ρ is one, and it
  is exactly the ambiguity of section 5.1, so Step 1 does not yet remove it; (c) the pointwise flux rests on the local
  scaling hypothesis, which is the strong hypothesis (H-net is the weak one), and the α term is trivial for real
  states; (d) Lemma 1's use of Weil's converse is loose; (e) its J⁰ means −(ħ²/4m)∇ρ, whereas here J⁰ = ψ†ψ. Verdict
  for now: **depends on a choice** (the variation class), and **does not follow** as stated at Step 1. It changes none
  of the statements of this section until it is derived and independently reviewed.
  *Second text (coordinate-free dyadic, 2026-12-12):* `lovelock-dyadic-selector.md` supersedes parts of the findings above.
  Lemma 4 in that text is right (an O(n)-equivariant vector of a scalar and the curvature dyadic vanishes; Lean:
  `SelectorUniqueness.isotropic_vector_eq_zero`, generalising `SurfaceLaw.covariant_at_zero`). The divergence ambiguity of
  (b) is removed there by the axiom Q1 (no bare second-order jets), which is a choice, and the pointwise flux of (c) is the
  amplitude-scaling channel of a classification of variation classes, not a derivation. In the first-order Dirac action the
  amplitude channel leaves no boundary term (`dirac_amplitude_boundary_term_vanishes`), so item 5 of section 8 stands.

### 6.3 Layer 2: Bader's theorems on the basins, with the hypotheses each needs

- **Population balance, (8.202).** Any moving region (T5). On a basin the surface velocity is that of the basin of the
  selector at each time. Lean: `OpenAtom.total_derivative_at_time` (smooth moving images of boxes),
  `Open.dirac_charge_balance_translating_box` (Dirac, a uniformly translating box). For a rigidly translating basin only a
  transport identity for a fixed integrand is proved (`BasinInt.hasDerivAt_translating_basin`: a volume integral at one
  time). *Open:* the surface form for a basin, and basins of a general time-dependent selector (the carried-region theorem
  is shown only for rigid translation).
- **Ehrenfest force, (8.175), (8.185), (8.241).** Any region; the force on the electrons of a region is F(Ω) = ∫_Ω ∂_tp dr − ∮σ·n dS for a fixed region, and
  dP_Ω/dt − ∮(σ·n + p v_n)dS for a moving one, with the stress named (E5). Hypotheses: H-reg and
  H-decay. Lean: `Core.box_ehrenfest`, `Core.box_force_stationary`, `Cusps.point_box_force` (box with point
  nuclei), `ManyBody.schroedinger_marginal_force`, `ManyBody.schroedinger_pair_force`. *Open:* the surface integral on an actual
  curved basin.
- **Virial theorem, (8.193), (8.248).** For every region, −2K(Ω) = V_b + V_s + V_p + (ħ²/4m)∫_Ω∇²ρ (T6). For a
  basin the last term vanishes: H-net, supplied by invariance. Lean: `BasinInt.setIntegral_virial` (volume form over an
  invariant region, the surface virial kept as a volume integral), `OpenAtom.virial_image`, `OpenAtom.virial_image_zero_flux`,
  `OpenAtom.schroedinger_virial_zero_flux`, `Core.box_virial_stationary`, `Cusps.point_box_virial`. *Open:* the surface
  virial on a curved basin (`lean/GAPS.md`: "Bader's atomic virial theorem on a zero-flux basin").
- **L(Ω) = 0 and K(Ω) = G(Ω), (8.106)–(8.113), (5.53).** Any region invariant under the gradient flow, under the
  integrability stated: `BasinInt.basin_integral_laplacian`, `BasinInt.setIntegral_kineticK_eq_kineticG` (with a vector
  potential), `Cusps.box_integral_ckineticK_eq_ckineticG` (a box with point nuclei and zero flux on its faces).
  For a basin containing a nucleus the statement is open: the Lean result is for a punctured box and the flux through its
  outer faces (`Cusps.Singular.tendsto_punctured_flux`), under singularity bounds and with no singularity on a face.
- **Atomic variation principle, (8.143)–(8.148), (5.100).** For a stationary state, families of basins of the trial
  density, with continuity of the integral of the divergence of the generator current over the family assumed, for tame trial fields
  (`BasinInt.hasDerivAt_G_over_atoms`, a volume form); for any family the equivalence with a
  net-flux condition (`OpenAtom.variation_is_current_iff`). *Open:* the time-dependent form over basins that move with a
  time-dependent state (`OpenAtom.hasDerivAt_action` is for given smooth images of boxes).
- **Hypervirial theorem, (5.102), (8.131)–(8.132).** For an eigenstate, the interior commutator average equals the flux of
  the property current through the boundary of any region (T5 with ∂_t = 0). Not stated in Lean in this generality.
- **Additivity.** Atomic properties add over a partition (`BasinInt.hasSum_basin_integral`, `Cusps.integral_eq_sum_atoms`)
  once coverage holds (`Basins.ae_basin_max_of_morse`).

### 6.4 What the action and L(Ω) are for

The action supplies the field equations, the generators and, through the Noether identities, the balance laws. It does
not choose the region. L(Ω) is reported for each atom as computed (the library's rule: never forced to zero). It is a
net flux. A surface near a zero-flux surface has L(Ω) near zero, so a nonzero value signals an error in the surface or
in the integration. The converse is weaker: the net flux can vanish for a surface that is not a zero-flux surface
(section 5.2), so a small L(Ω) does not certify the surface, and it complements and does not replace an independent
pointwise zero-flux residual.

### 6.5 Section 8.5 treated the same way

**What carries over to Dirac–Maxwell.**

- *Gauge covariance, (8.205)–(8.208).* The Dirac equation and the symmetrized first-order density are covariant under the
  gauge change, with the covariant derivative replacing π̂ (`Gauge.diracOp_gauge_pointwise`,
  `Gauge.diracLagrangian_gauge_pointwise`; C1, D2). Observables built from J^μ are gauge invariant.
- *Balance in the field, (8.223), (8.239)–(8.241).* On a box at rest the momentum of the matter changes by the Lorentz
  force from the given potentials minus the flux of the stress (`DiracStress.matter_force_box`), and when the momentum is
  static the force equals the flux (`DiracStress.matter_static_traction`). With the Maxwell field as a dynamical
  system the momentum of matter and field together changes by minus the force on the external sources minus the flux of
  Π^sym − T (`DiracStress.total_force_box`, `DiracStress.total_force_box_static_charge`; `Maxwell.force_balance_box`,
  `Maxwell.poynting_box`). The Maxwell stress T joins the matter stress at the boundary. Curved and moving regions are
  open (F4).
- *Population and current, (8.202), (8.220).* The electron charge source ρ_ch = −ψ†ψ, J_ch = −cψ†αψ (in units of e) is conserved
  (`Maxwell.electron_source_continuity`; the current pair, E6) and the population of a uniformly translating box obeys the balance
  (`Open.dirac_charge_balance_translating_box`). The Gordon decomposition (Lean module `DiracGordon`) splits the Dirac current into a convective
  and a spin-magnetization current; this replaces the paramagnetic–diamagnetic split of (8.220), which belongs to the
  second-order nonrelativistic form.
- *The atomic variational statement, (8.219)–(8.221).* For ψ a solution, the first variation of the regional Dirac action is
  the flux of the boundary current for every box, and the motion of the region contributes nothing
  (`Action.regional_action_identity_box`). This is the Dirac analog of (8.219)–(8.221) with no constraint.
- *The response kinematics, (8.259)–(8.261).* The moving-basin split is exact: N_A(F) − N_A(0) = ∫_{Ω_A(0)}[ρ_F − ρ₀] +
  ∫_{Ω_A(F)∖Ω_A(0)}ρ_F − ∫_{Ω_A(0)∖Ω_A(F)}ρ_F (HANDOFF Part 4), with the selector of the perturbed state fixing the
  displacement of the surface. Additivity follows from the cancellation of the displacements of a shared surface.

**What does not carry over.**

- *The on-shell identity (8.214) and any zero-flux condition derived from it.* The first-order Dirac density vanishes on
  shell; with a dynamical field the on-shell density is the Maxwell term (E² − B²)/8π plus any nuclear and source terms (section 5.4). A zero-flux condition
  for J⁰ appears only with a particular second-order representative under narrow conditions (HANDOFF Part 11), which
  I have not re-derived.
- *The atomic energy sum rule, (8.249)–(8.250).* It fails in a uniform field (section 4.7). For Dirac–Maxwell an
  atomic energy needs the energy balance with a named energy-momentum plug-in (`DiracStress.matter_energy_box`,
  `DiracStress.total_energy_canonical`, `DiracStress.total_energy_symmetric`; E5); the virial relation does not define it.
- *The sum over states, (8.265)–(8.270).* It is the response of a nonrelativistic state to a static Hermitian perturbation. In
  Dirac–Maxwell the response includes the back-reaction of the dynamical field, negative-energy states unless a stated
  projector is used (C2); radiative corrections need separately specified effective terms or a quantized field (D4: the library
  has one leading contact term at present). None of this is in Lean.
- *The clamped-nucleus proviso of (8.250).* With moving nuclei the nuclear stress enters the balance, and the frame is
  part of the selector postulate.
- *The magnetic statement of p. 422.* "ρ⁽¹⁾ vanishes" rests on a real zero-order state and a time-reversal-odd
  perturbation. For a state that is not time-reversal invariant (open shell, spin–orbit) it is open.
- *The many-electron Dirac operator.* Unprojected Dirac–Coulomb operators are pathological (C2). `ManyBody.dirac_force_box`
  and `ManyBody.dirac_population_box` are for the unprojected all-electron equation under domination hypotheses, with the
  canonical tensor; the no-pair case needs a stated projector and an existing mean-field solution (H4, open).

**How each omission should be repaired under ℒ_chem** (section 5.9).

- *The field term in the action.* Add the field's own term, −F_μνF^μν/16π in Gaussian units, with the potentials
  dynamical, to the minimally coupled matter term and, where the nuclei move, the nuclear terms. Varying the
  potentials gives Maxwell's equations with the matter four-current as source (D1). The prescribed **A** and φ of
  (8.209) become the applied part of the potentials, and the field of the molecule's own charges is dynamical. The
  regional action on shell is then the field density integrated over the region (plus the nuclear and source terms, section
  5.4), which does not establish atomic selection. The action supplies the field equations and the balance laws, as before.
- *The balance laws with the Maxwell stress.* The Lean results on boxes at rest give the form; curved and moving
  regions are open. The momentum of the matter changes by the Lorentz force of the potentials minus the flux of the
  matter stress (`DiracStress.matter_force_box`; with static momentum, `DiracStress.matter_static_traction`). The
  momentum of matter and field together changes by minus the force on the external (nuclear) charge minus the flux of
  Π^sym − T through the boundary (`DiracStress.total_force_box`, `DiracStress.total_force_box_static_charge`), with T the
  Maxwell stress (`Maxwell.force_balance_box`, `Maxwell.static_force_box`). The traction on an interatomic surface is then
  the matter stress plus the Maxwell stress. Bader's (8.175) and (8.241) carry the electrostatic forces in the volume
  force density of (8.181)–(8.182) and keep only the kinetic stress on the surface. Both write the same momentum
  balance, and which part is written as a surface flux is the choice of stress (E5).
- *The atomic energy in a field.* The energy of a region comes from the energy balance and not from the virial
  relation: the matter energy (`DiracStress.matter_energy_box`, `DiracStress.total_energy_canonical`,
  `DiracStress.total_energy_symmetric`) plus the field energy (E² + B²)/8π, with the Poynting flux through the surface
  (`Maxwell.poynting_box`), and with the energy–momentum plug-in named (E5). If the virial route is kept for the kinetic
  part, the theorem carries the external-field virial term 𝒱_φ(Ω) with its own coefficient, the magnetic virial is not
  counted as an energy, and the energy contains the external potential energy U_ext(Ω) itself. For the whole system
  with Coulomb (degree −1) and uniform-field (degree +1) potentials and no magnetic field, 2T = −V_C + U_ext, so
  E = T + V_C + U_ext = −T + 2U_ext. The term 2U_ext, and the field energy where the field is part of the system, belong
  in E(Ω) and in the sum over atoms.
- *The selector fixes the atoms.* In the field-dressed state the atoms are the basins of the selector field of that
  state: J⁰ = ψ†ψ in the rest frame of the nuclei (the selector postulate, E9), and ρ in the nonrelativistic limit. The
  displacement of an interatomic surface under the field is a property of the selector of the perturbed state, as in
  (8.259), not of the action. The atomic dipole and polarizability follow the moving-basin split above, and additivity
  follows from the cancellation of the displacements of a shared surface (H-part).

### 6.6 The corrected derivation in order

1. State the field equations from the action, for a named representative.
2. Derive the local conservation laws and the balance of a moving region: continuity, force, virial, hypervirial,
   with the stress and current plug-ins named. These hold for every region (section 6.1).
3. Name the selector (E9) and prove the determination and coverage (section 6.2).
4. On the basins: pointwise zero flux at regular boundary points, L(Ω) = 0, K(Ω) = G(Ω), the virial theorem, the force
   law, and the atomic variation principle for continuous families (section 6.3), each with the hypotheses listed there.
5. Report L(Ω) and the closure of the populations as computed.

## 7. Cross-reference: the project results relied on

Names are under the namespace `QtaimProofs`; the register entries are those of `lean/annotations.txt`
(declaration level where it gives one, otherwise the module's list, marked "module"). The status words are
**proved** (in Lean, under the hypotheses of the statement, scope in parentheses), **argued** (derived by hand here or
in HANDOFF Part 11, not formalized) and **open**. Where a row says "smooth images of boxes", the integrals are written on a
reference box with the signed Jacobian determinant as weight; they equal integrals over the image set when the map is injective
with a nonnegative Jacobian (the "not" lines of `lean/annotations.txt`).

Register entries used, by name:

| Code | Entry |
|---|---|
| A1, A3 | flat Minkowski space; constants, masses and charges take measured values |
| B1, F2 | states are vectors in a Hilbert space with a self-adjoint Hamiltonian; the Hamiltonian is self-adjoint on a stated domain |
| B2, B3 | Born-rule meaning of expectation values and densities; electrons are fermions |
| B4, B5 | dynamics follow from a stationary action; Schwinger's form of the action principle applies to a region |
| C1, C2, C3 | the electron is a four-component Dirac spinor minimally coupled; a stated projector for many electrons; a stated truncation of the electron–electron interaction |
| C4, C5, C6 | nuclei are particles or fields of stated charge, mass and spin; nuclear charge distributions are given; clamped nuclei, where used, are named |
| D1, D2 | classical fields obey Maxwell's equations with the matter four-current as source; a gauge is chosen and observables shown independent of it |
| E1 | Schrödinger regime: the gradient representative is chosen, and an atom is a region bounded by surfaces with ∇ρ·n = 0 containing one attractor |
| E2, E3 | the atom of a Dirac system is given by a selector (default J⁰); attractors not at nuclei have basins of their own |
| E4, E5, E6 | atomic observables are the stated regional integrals (symmetrization named); the stress tensor is a plug-in; the current pair is a plug-in |
| D4 | radiative corrections enter only as stated terms (at present one leading fixed-nucleus contact term) |
| E9 | the selector postulate, motivated by the Maxwell source |
| F5 | gradient-flow facts: stable manifolds, finitely many nondegenerate critical points |
| H4 | a self-consistent no-pair mean-field solution exists |
| F1, F3, F4, F6 | differentiability and decay as stated; solutions exist with the assumed regularity; basin boundaries regular enough for the divergence theorem; nondegenerate critical points |
| S2, S3, S5 | selector requirements: regularity and singular set; basins cover space without overlap almost everywhere; the limit c → ∞ |
| H1, H2, H8 | many-body hypotheses: fields bounded to differentiate under the integral; smooth solutions exist; the configuration density is symmetric in the other particles |

### 7.1 Variation and regional action (one particle, scalar potential unless stated)

| Result | Lean name | Register | Status |
|---|---|---|---|
| First variation over any family of regions is the current flux plus a quarter of the variation of the net flux | `OpenAtom.variation_eq_current_add_net_flux` | B4, B5, C6, E1, F1, F3 | proved (smooth images of boxes; stationary state; fields C³) |
| The first variation is the current flux exactly when the net-flux variation vanishes; zero-flux families satisfy it | `OpenAtom.variation_is_current_iff`, `OpenAtom.variation_is_current_of_zero_flux_family` | module: B4, B5, C6, E1, F1, F3, F4 | proved (the family is a hypothesis) |
| Equivalent representatives, coefficient (1 − λ)/4 | `OpenAtom.variation_equivalent_functional` | module: as above | proved (the Laplacian family only) |
| On-shell density and regional value; added Laplacian multiple | `OpenAtom.gDens_on_solution`, `lagDens_on_solution`, `regional_lagrangian`, `regional_lagrangian_zero_of_zero_flux`, `regional_equivalent_lagrangian` | module: as above | proved (one particle); many electrons and vector potential: argued |
| Time-dependent first variation; surface term contains the net-flux variation | `OpenAtom.hasDerivAt_action`, `OpenAtom.surfTerm_eq_current_net_flux` | module: as above | proved (smooth images of boxes); the Laplacian representative in the next row |
| Time-dependent first variation for the Laplacian representative on a solution, with no net-flux term; a displacement of the region alone has derivative zero | `OpenAtom.hasDerivAt_actionK_on_solution`, `OpenAtom.lagK_eq_residuals`, `OpenAtom.actionK_displacement_stationary` | module `OpenAtomLaplacian`: B4, B5, C6, E1, F1, F3, F4 | proved (one particle, no vector potential, smooth images of boxes; not shown: the converse, many electrons, a vector potential, basins that move with the state) |
| Regional action of a solution | `OpenAtom.regional_action`, `OpenAtom.regional_action_zero_of_zero_flux` | module: B4, E1, F1, F3, F4 | proved |
| Zero net flux does not select (free wave on the line); vanishing iff zero net flux | `OpenAtom.Line.net_flux_does_not_select`, `OpenAtom.Line.regional_lagrangian_zero_iff_net_flux`, `OpenAtom.Line.balance_moving_interval` | B4, B5, C6, E1, F1, F3 | proved (one dimension) |
| K − G = −¼∇²ρ, and with a vector potential, gauge invariant | `kineticK_sub_kineticG` (module `KineticIdentity`); `Core.ckineticK_sub_ckineticG` | F1; C1, E4, F1 | proved |
| Variation over families of basins | `BasinInt.hasDerivAt_G_over_atoms` | C6, E1, E4, F1, F3 | proved (stationary; family continuity assumed); time-dependent over basins: **open** |
| N′ = 0 for translation, N′ = 2N for ζ^{3/2}Ψ(ζr) and −N for Ψ(ζr); the many-electron on-shell reduction; the free-displacement derivative for a zero-flux surface | — | — | argued (section 3, T1–T3) |

### 7.2 Criteria that do not determine the atom

| Result | Lean name | Register | Status |
|---|---|---|---|
| A constant is a divergence; the regional value of a fixed region can be set to any number | `Determination.exists_const_regional_value`, `hasDerivAt_add_const_iff`, `divg_linearField` | B4 | proved (fixed region of finite positive volume; not basins of infinite volume or moving regions) |
| Zero net flux is not unique; zero pointwise flux with a maximum on the boundary | `Determination.netFlux_zero_not_unique`, `pointwise_flux_zero_boundary_peak` | E1 | proved (periodic one-dimensional model) |
| A vanishing density gives regional value zero; the first-order Dirac density vanishes on solutions | `Determination.regional_value_zero_of_vanishing`; `Bridge.lagrangian_zero_of_diracAt` | B4; B4, C1, F1, F3 | proved |
| First variation of the Dirac regional action is the boundary-current flux; the motion of the region contributes nothing | `Action.regional_action_identity_box`, `Action.regional_action_derivative_of_vanishing`, `Action.linearised_eq_divergence`, `Action.dirac_stationary_add_divergence_iff` | B4, C1, F1, F3 | proved (boxes; no Maxwell dynamics) |
| The Maxwell term (E² − B²)/8π of the full action on shell: a surface is stationary only if E² = B² at each of its points; the free boundary has no solution where the Maxwell field alone is not null, and only a necessary condition is shown for the total stress | — | — | argued (HANDOFF Part 11; Fable consultation, section 8); to be proved |

### 7.3 Determination and coverage

| Result | Lean name | Register | Status |
|---|---|---|---|
| For a tame field, an open region that no solution enters or leaves, with a peak inside and no other peak in its closure, agrees with the basin for the points that ascend to a peak; with almost-everywhere coverage by the basins of peaks it agrees with the basin up to a set of zero volume and two such regions agree (peaks need not be maxima; under Morse nondegeneracy they are) | `Determination.mem_iff_mem_basin`, `ae_mem_iff_mem_basin`, `ae_unique` | F1 (and S3) | proved |
| The basin meets the hypotheses | `Determination.basin_meets_hypotheses` | F1, F6 | proved |
| The J⁰ atom is determined | `Determination.j0_atom_determined`, `j0_selector_atom_determined` | E2, F1, S2, S3 | proved |
| Coverage by basins | `Basins.ae_basin_peak`, `Basins.ae_basin_max_of_morse`, `Basins.j0_partition`, `BasinInt.j0_allPeak_partition` | F1, S3; F1, F6, S3; B2, C1, E2, F1; B2, C1, E2, F1, F6, S3 | proved (separate regimes: general peaks, Morse maxima, J⁰ with every peak as a label) |
| Zero flux on a regular patch of a basin boundary | `BasinInt.Invariant.fderiv_boundary_eq_zero`, `BasinInt.basin_boundary_gradient_flux_zero`, `BasinInt.j0_basin_boundary_flux_zero` | E1, F1; E1, F1; B2, C1, E1, E2, F1 | proved (a defining function for the patch is assumed) |
| Covariance forces the gradient; the flux condition is the zero-flux condition | `SurfaceLaw.covariant_parallel`, `SurfaceLaw.covariant_factor_radial`, `SurfaceLaw.flux_iff_of_parallel` | none | proved |
| A covariant condition on the normal prescribes only the angle to the gradient | `SurfaceLaw.CovariantCondition.exists_factor_angle`, `SurfaceLaw.exists_isometry_of_gram_eq` | none | proved (reflections used; fails in dimensions 1 and 2 with rotations alone) |
| A divergence-free tame flow has no basin of positive volume; a tame stationary Dirac current cannot provide an almost-everywhere covering partition into countably many attraction basins | `SurfaceLaw.volume_basin_eq_zero`, `SurfaceLaw.not_partition_of_divg_eq_zero`, `SurfaceLaw.not_partition_of_stationary_current`; in differential form `SurfaceLaw.jac_flow_eq_one` (module `SurfaceLawJacobian`) | F1, F5; F1, F5, S3; C1, E6, F1, F5, S3; module SurfaceLawJacobian: F1, F5 | proved (tame fields; positive dimension; countable label type for the partition statement; for the differential form the family of maps is a hypothesis) |
| The Dirac action's variation with respect to the time component of the potential has the source −qψ†ψ | `SurfaceLaw.hasDerivAt_diracAction_timeComponent`, `SurfaceLaw.diracCurrent_time_eq` | B4, C1, F1; B2, C1 | proved (matter side only; no action for the electromagnetic field is formalized) |
| Zero flux passes to the limit c → ∞ | `Select.zero_flux_limit_moving`, `Select.decayingState_locally_uniform` | E1, E2, F1, S5; S5 | proved (convergence of gradients assumed; not of basins) |
| Atoms at point singularities; additivity | `Cusps.atom_partition`, `Cusps.integral_eq_sum_atoms` | C4, E3, F1, F6 | proved (departs from the finite-nuclei default) |
| The selector postulate and the J⁰ default | the register entries E9 and E2 | — | definitions, approved as stated; not derived |

### 7.4 Balance laws of regions

| Result | Lean name | Register | Status |
|---|---|---|---|
| Transport over a moving region | `OpenAtom.total_derivative_at_time`; `OpenAtom.Line.balance_moving_interval` | B4, B5, C6, E1, F1, F3, F4; B4, B5, C6, E1, F1, F3 | proved |
| Local and box Ehrenfest and virial identities | `Core.local_ehrenfest`, `Core.local_virial`, `Core.box_ehrenfest`, `Core.box_virial`, `Core.box_force_stationary`, `Core.box_virial_stationary`, `Core.stationary_local_force`, `Core.stationary_local_virial`, `Core.force_commutator`, `Core.stress` | C6, E4, F1, F3 | proved (one particle; boxes at rest) |
| Virial of an image of a box, with and without zero pulled-back flux | `OpenAtom.virial_image`, `virial_image_zero_flux`, `virial_moving_image`; `OpenAtom.schroedinger_virial_zero_flux`, `schroedinger_virial_moving` | E1, E4, F1, F3; C6, E1, E4, F1, F3 | proved (the local identity is a hypothesis of the first group, discharged in the second) |
| Boxes with point nuclei inside | `Cusps.point_box_force`, `Cusps.point_box_virial`, `Cusps.box_ckineticK_sub_ckineticG`, `Cusps.box_integral_ckineticK_eq_ckineticG`, `Cusps.Singular.box_gauss`, `Cusps.Singular.tendsto_punctured_flux` | C4, C6, E4, F1, F3; C1, C4, E4, F1; C4, F1 | proved (stationary; departs from the finite-nuclei default) |
| Many particles on boxes | `ManyBody.schroedinger_marginal_continuity`, `schroedinger_marginal_force`, `schroedinger_virial_box`, `schroedinger_pair_force`, `dirac_marginal_continuity`, `dirac_population_box`, `dirac_force_box` | B3, C1, C3, E4, E5, F1, F3, F4, H1, H2 (H8; E6 for the Dirac continuity and population) | proved (boxes at rest; canonical tensor for Dirac; unprojected) |
| Integrals over basins: Laplacian zero, K = G, virial as a volume integral, additivity, unions, translating basin | `BasinInt.setIntegral_laplacian_eq_zero`, `basin_integral_laplacian`, `hasSum_basin_integral`, `invariant_iUnion` (F1, E1); `setIntegral_kineticK_eq_kineticG`, `setIntegral_virial` (C6, E1, E4, F1, F3); `hasDerivAt_translating_basin` (F1) | as listed | proved (volume forms; no surface form) |
| Surface forms of the force and virial on a curved basin; the atomic variation principle over basins that move with a time-dependent state; basins of a time-dependent density as carried regions | — | — | **open** (`lean/GAPS.md`) |

### 7.5 Dirac–Maxwell balance and gauge

| Result | Lean name | Register | Status |
|---|---|---|---|
| Energy and momentum balance of the Maxwell field in a box; the electron source is conserved | `Maxwell.poynting_box`, `Maxwell.force_balance_box`, `Maxwell.static_force_box`; `Maxwell.electron_source_continuity` | A3, D1, F1; A3, D1, E6, F1 | proved (boxes at rest) |
| Matter momentum, energy, virial in a box; total momentum with the field | `DiracStress.matter_force_box`, `matter_static_traction`, `matter_energy_box`, `matter_virial_box`, `total_energy_canonical`, `total_energy_symmetric`, `total_force_box` | A3, C1, D1, E4, E6, F1 (`total_force_box` also B2, E5) | proved (one c-number Dirac field; no projector, departs from C2; `matter_force_box` uses the canonical matter momentum and `total_force_box` the symmetrized one; the two energy theorems are local identities) |
| Total force with a prescribed external charge; free external sources restrict nothing | `DiracStress.total_force_box_static_charge`, `coupled_with_free_sources`, `external_source_continuity` | A3, B2, C1, C5, D1, E4, E5, E6, F1, F3 | proved |
| Population of a translating box | `Open.dirac_charge_balance_translating_box` | E6, F1, F3 | proved |
| Gauge covariance of the Dirac equation and density | `Gauge.diracOp_gauge_pointwise`, `Gauge.diracLagrangian_gauge_pointwise` | C1, D2, F1 | proved (pointwise) |
| Gordon decomposition of the Dirac current | module `DiracGordon` | A1, C1, F1 | proved |

## 8. Open items and what could not be settled

**Open in Lean** (also section 1.3): surface forms of the force and virial theorems on a curved basin; the atomic variation
principle over basins that move with a time-dependent state; point nuclei in the variational statements; stationarity
of the full Dirac–Maxwell regional action; the free-boundary overdetermination; the response of open-shell and
spin–orbit states to a magnetic field.

**Candidate for review:** Gemini's Lovelock-style uniqueness derivation of the selector action and the zero-flux
condition (section 6.2, last item; `gemini-selector-zero-flux.md`). Needs a blind review of Lemma 4 and Step 1, and a
nodal-surface test (H₂⁺ or LiH) that pointwise ∇ρ·n = 0 follows from local 1-body scaling and not from ∇ψ·n = 0.

**Parked, not reviewed:** the molecular case of the failure of (8.250) and of the response of an open-shell state to a field,
H₂⁺ in a static field, is in `concordance/h2p-stark-epr.md`. It is not part of this document.

**Not settled in this document:**

1. The sign convention for the charge in (8.230), p. 411: general charge, as in (8.228), or the electron charge of
   (8.226)–(8.227). The sign printed matches the first. It may be an oversight. The factor of the term is a second point
   (section 9).
2. The dyadic terms of (8.166)–(8.173) and (8.186)–(8.192) were checked one by one in a symbolic check in Wolfram Language
   (`wolfram/checks/bader1990_ch08_dyadic_terms.wls`: 23 PASS and 6 FAIL as printed, with all four negative controls
   rejected; reproduced in a rerun through the seat guard for this document, 4 s). The six failures are the slips of section 9
   and not defects of the argument; the check was typed from the page images.
3. Equation-to-page assignments for equations that straddle a page break were taken from the text extracts. The
   transcription check of section 10 compared the walk with the page images; the one wrong page it found, a remark of
   p. 425 that was cited as p. 424, is corrected.
4. The free-displacement statement for the gradient representative of a particular density (that ∇²ρ does not vanish on
   its zero-flux surface) is argued. The time-dependent first variation for the Laplacian representative is proved for one
   particle without a vector potential (`OpenAtom.hasDerivAt_actionK_on_solution`). Not shown: the converse, many
   electrons, a vector potential, and basins that move with the state.
5. The second-order Dirac representative that gives a zero-flux condition for J⁰ was not re-derived; the statement is
   quoted from HANDOFF Part 11.
6. Whether the translation and scaling values of the net-flux variation (T2) should be stated in Lean as part of the
   surface law is a proposal for the maintainer.

## 9. Misprints and slips found in the walk

| Where | What |
|---|---|
| (8.128) and δΨ below (8.129), p. 384 (PDF 398) | exp(iEt/ħ) is printed where exp(−iEt/ħ) is meant (read at 260 dpi) |
| (8.123), p. 383 (PDF 395) | "∫dτ∇²ρ(r)" is to be read as ∫dτ Σ_i∇_i²(Ψ*Ψ); it vanishes for the closed system |
| (8.265), (8.267), (8.268), p. 420 (PDF 434) | the energy denominator E₀ − E_k gives a negative polarizability; it should be E_k − E₀ (exact check, section 4.7) |
| (8.141), (8.143), (8.145), (8.149), (8.228) | factors of N are carried inconsistently; consistent with ΔW = NδW (p. 387) |
| (8.149), p. 391 (PDF 403) | the factor is 1/(2N) where (8.141) and (8.145) give 1/N: δℒ = N⁻¹{dF/dt − ∮dS[(∂S/∂t)ρ_F − ½(J_F·n + c.c.)]}; the extra ½ remains for N = 1 (read on the page image) |
| (8.161), p. 393 (PDF 405) | (3/2)ζ^{1/2}Ψ should be (3/2)ζ^{3/2}Ψ, because dζ/dε = ζ for the ζ = e^ε of (8.158) (for ζ = 1 + ε, which p. 398 writes for the first-order statement, the exponent would be right, but (8.159) to (8.160) are exact in ε); the difference vanishes at ε = 0, where the result is used (read on the page image) |
| (8.182), p. 397 (PDF 409) | the sign of the pair-force term: with F̂_{e1e2} as in (8.181) (repulsive, positive) and Γ⁽²⁾ the positive pair density of (E1.3), averaging ΣF̂_{e1ej} gives +2∫dr₂F̂_{e1e2}Γ⁽²⁾, and (8.182) prints −2 (read on the page image) |
| (8.184), p. 398 (PDF 412) | the sign: (8.147) with F̂ = ε·p̂ and (8.174) give ε·∇_εℰ = −(ε·F/N)/⟨ψ,ψ⟩_Ω, and (8.184) prints the positive form (read on the page image) |
| (8.275), p. 421 (PDF 433) | the second product Ψ⁽⁰⁾*∇Ψ⁽¹⁾ should be Ψ⁽⁰⁾∇Ψ⁽¹⁾*, as in (8.276): for a real Ψ⁽⁰⁾ and an imaginary Ψ⁽¹⁾ the printed form gives a sum of gradient products where the current needs the difference (read on the page image) |
| (8.202), p. 402 (PDF 416) | the factor ½ before (J·n + c.c.) is missing: (8.141) with F̂ = 1 (T5) gives −∮dS{½(J·n + c.c.) − (∂S/∂t)ρ}; for the real current of (8.140) the printed form counts the flux twice (read on the page image) |
| (8.187), p. 399 (PDF 411) | the last term is printed −(ħ²/2m)∇Ψ*·∇Ψ; differentiating (8.100) along Ψ(ζr) gives −(ħ²/m)∇Ψ*·∇Ψ, because the gradient of the scaled coordinate contributes a second factor. A genuine slip: (8.188) follows only from the corrected form |
| (8.171), p. 395 (PDF 407); (8.189), (8.190), p. 399 (PDF 411); (8.191), (8.192), p. 400 (PDF 414) | N bookkeeping. (8.171) carries N where (8.169) does not, so it needs the factor 1/N before it is added to (8.169) for the integrands to combine into the printed stress of (8.172); the unscaled sum differs from (8.172) by the identically divergence-free term (1 − 1/N)(ħ²/4m)(δ_klΔρ − ∂_k∂_lρ), whose flux through a closed surface vanishes, so the integrated equation is unaffected. The first term of (8.189) lacks N. (8.190) is N∂_εℒ, as (8.191) is, and its first term is then −m∫r·∂J/∂t without 1/N. (8.192) lacks N on 𝒱_b. Checked against the page images |
| the line before (8.186), p. 398 (PDF 412) | (1 + (i/ħ)εr·p̂)Ψ = ζ^{3/2}Ψ(ζr) holds only without the factor ζ^{3/2}: the operator gives Ψ(ζr) to first order. The dropped constant changes ℒ by 3ε times ℒ⁰ (the remark after (8.158), section 4.5) |
| (8.135), p. 386 (PDF 400) | "+ c.c." appears on the right side only |
| (8.230), p. 411 (PDF 423) | the sign of the diamagnetic term follows the general charge of (8.228), not the electron charge of (8.226) (open items, section 8 above, item 1); and the term is halved: (8.221) and (8.222) as printed give −2(e/mc)ρ_r**A**·n inside the braces for F̂ = m r̂, where (8.230) prints −(e/mc)ρ_r**A**·n inside ½m{…} (not settled: the ½ or the term may be misplaced, or the cc may be meant to act on the whole bracket, which the typesetting does not show) |
| p. 376 and the caption of Fig. 8.2, p. 389 | "no contributions from the intervening times", "or from the time-like surface": see (8.137) and (8.142) |
| (8.250), p. 416 (PDF 430) | the second equality fails in a uniform field (section 4.7) |

## 10. Independent review

The review checks every rederivation in sections 3 to 5, every attribution to Bader against the text extracts, and every
statement about the project's results against the Lean files, `lean/annotations.txt`, `lean/POSTULATES.md`,
`lean/GAPS.md` and HANDOFF Part 11.

Review note: the Wolfram AI (gpt-5-mini through Wolfram AI Access, on the review server) reviewed this document in five
rounds, as text only. It saw the chapter 8 and chapter 5 extracts, the registers, the cited Lean modules and, in the later
rounds, the author's transcription of the page images of pp. 395 and 398 to 400. In these rounds it saw no page image (the
transcription check below did), and it ran neither Lean nor the Wolfram Language scripts. Round 1, FAIL: its four blocking findings were errors in Bader's text that
this document itself reports ((8.250), (8.265), p. 379, the constraint of (8.114)–(8.117)), misread as defects of the
document, and none was accepted; its style note on the long closing quotation of p. 424 was applied. Rounds 2 and 3 used a
reworded prompt that put 21 specific claims to the reviewer, first with section 5.9 and the repairs of section 6.5 added,
then on the text as committed: PASS, no finding, 21 of 21 claims correct each time. Round 4 put 26 claims on the text as
revised after round 3: the sentences on the shape derivative and the free boundary, reworded on the maintainer's correction
from the consultation on the surface law; the time-dependent variation of the Laplacian representative, marked proved with
the Lean names of module `OpenAtomLaplacian`; the scaling values of section 5.5; and the new slips of section 9, read against
the page images of pp. 395, 398, 399 and 400. Result: PASS, 26 of 26 claims correct, no finding. Since then the text has
changed only where the merged dev-1.11.0 or a check of the Lean names required it: the status of module `OpenAtomLaplacian`
and of the dyadic check script, the module-qualified name `kineticK_sub_kineticG`, and the new module `SurfaceLawJacobian`.
Round 5 was a focused read of the sentence about the field's missing flux (section 5.9, item 1), of the corrections that came
from the Lean and Wolfram results, and of the attributions to Bader against the author's transcription of pp. 411, 413, 415
and 416. It put ten claims: PASS, 10 of 10 correct, no finding. After that read the paragraph at the top (two scripts, not
one) and section 4.7 (a pointer to the exact check of the companion document) were corrected; neither changes a claim.

Transcription check (2026-12-11): Wolfram AI, gpt-5.4, page images. The model read 81 page images of the chapter (printed pp.
352 to 425 and seven pages of chapter 5), 284 items of the walk, of the table of slips and of the full-page readings, each
against my transcription of the page: 205 matched, 71 were reported as mismatches, 8 were not on the pages given. gpt-5-mini
took the image but the service refused it for the token rate limit that the other reviews on the server had used up, so
gpt-5.4 read the pages. Twelve items that I had altered on purpose (a sign, an equation number, a year, a word) served as
controls: gpt-5.4 found 8 of the 11 valid ones, gpt-5.2 found all 11 but also reported many of the other items, and gpt-4.1
found about 8 with many further reports. A match from the model is therefore weak evidence, and a mismatch is a pointer. I
opened the page images for the reports that claimed a different symbol, sign, factor, index, number, word or equation number
in something that the document states (28 pages in all); the reports that only concerned typing or abbreviation (hats,
tildes, arguments, indices written for one particle, limits of integrals, a quotation that stops before the end of the
sentence), or equations that the document does not use, were not opened. Fourteen reports were real and are corrected here:
(8.202) is printed without the factor ½ before (J·n + c.c.), the one correction that changes a verdict (it held "as stated"
before and is now a slip in section 9); the transformation (8.156) is U(ε) = e^{(i/ħ)ε𝒱} and not the same with r·p; (8.71) to
(8.73) concern U₁₂⁻¹, and the definition of δW₁₂ has no number; (8.281) has δ on each term; the remark on the forms of open
systems is on p. 425 and was cited as p. 424; (8.234) to (8.237) evaluate [π̂², π̂_x] by the commutators (8.235) and (8.236)
and not from [π̂_x, π̂_y]; the second basis of (8.41) is γ; (8.135) prints Ψ*δ∇Ψ; one quotation on p. 380 and one on p. 385
were not verbatim; (8.159) and (8.163) use τ′ and have no t in (8.159); (8.222) is at the top of p. 409; and (5.88a) is the
trial-density form L(φ, Ω) set to zero, not the surface integral. The other reports were misreadings by the model, which I
settled on the page image (for example τ′ read as r′ in the line before (8.186), E_e read as E_c in (8.250), and the factors
N of (8.187) to (8.192), which p. 399 prints as section 9 states), or differences of typing. After the corrections
the changed items were read again (19 jobs, 60 items), with the same kind of remaining reports.

Codex review (2026-12-11): Codex (gpt-6-astra, reasoning effort ultra, read-only) read a scratch copy of the package: the
document and its companion, the scans and page images, my transcriptions and the transcription-check output, the Lean library
with its annotations and registers, HANDOFF Part 11, the consultation, and the Wolfram scripts with their output. It
re-derived the verdicts, checked the attributions against the pages and the Lean citations against the source. Verdict:
CHANGES REQUIRED, 31 blocking findings and 3 non-blocking. I checked each against its evidence, on the page image where it
concerned a printed equation (pp. 375, 390, 397, 398, 421, 423 and 425), in the annotations and the Lean statements where it
concerned a citation, and by my own derivation where it concerned the mathematics, and I applied all of them. Six errors of
the book are new in section 9: the factor of (8.149), the exponent of ζ in (8.161), the sign of the pair-force term of
(8.182), the sign of (8.184), the conjugation in (8.275), and the factor of the diamagnetic term in (8.230), which is not
settled. Walk verdicts that changed: (8.93) to (8.95) (a loose argument), pp. 380 to 381 (the relaxation of the end-point
variations does not follow), (8.149), (8.182), (8.184) and (8.275). Other changes: the on-shell density of the full action
includes the nuclear and source terms; the quarter of the variation of the net flux has a plus sign for the stationary
functional G and a minus sign for the action; the Laplacian family restricts the statement about representatives; T5 needs an
operator without explicit time dependence, and (8.238) is the commutator force only; zero flux alone does not identify a
basin; the equivalence of the flux conditions under covariance needs a nonzero multiplier; the determination statements carry
their hypotheses; the failure of (8.171) is a pointwise bookkeeping slip with no effect on the integrated (8.172); the Lean
citations are narrowed (translating basin, punctured box, stationary current, signed-Jacobian integrals) and the register
cells follow the declarations; three attributions are corrected ((8.247), (8.279), (8.286)); and the charge source is written
ρ_ch, J_ch. The findings on style were applied in part: the order of section 9, the list of section 8 and the title were not
changed. Codex has not read the revised text: its quota is exhausted until 2026-12-18 22:23, so a second pass cannot run before then.
The Wolfram AI read it (next paragraph).

Focused read of the revised text (2026-12-11): Wolfram AI, gpt-5.4, text only, the first reader of the text that the transcription check and the
Codex review changed. Two requests, each with the changes since the second read shown word by word. The first (12 claims) took the seven printed
errors of sections 4.5 to 4.7 and 9 ((8.202), (8.149), (8.161), (8.182), (8.184), (8.275), (8.230)), their listing in sections 9 and 10, the changed
verdicts of (8.90) to (8.95), pp. 380 to 381 and (8.169) to (8.172), and the other changes of sections 4.1 to 4.8; it had my readings of the printed
equations on pp. 374, 375, 380, 381, 388, 390 to 394, 396 to 398, 402, 407 to 409 and 421 (a new file), the earlier transcriptions of pp. 395, 398 to 400, 411, 413, 415
and 416, the consultation, and the dyadic check with its output. The second (12 claims) took the narrowed claims about the full action and the free
boundary (sections 1.1, 5.4, 5.6, 5.9, 6.2, 6.4, 6.5), the Lean citations that the Codex review corrected, and the register cells of the changed rows
of section 7; it had the statements (up to `:=`, no proofs) of 49 Lean theorems, the annotations of the cited names, `POSTULATES.md`, `GAPS.md`,
HANDOFF Part 11 and the consultation. Result: 12 of 12 claims correct and no finding in the first, 12 of 12 and no finding in the second, VERDICT:
PASS in both. A third request gave the model twelve derivations from the transcribed equations without the document's conclusions (three of them
controls whose printed equation is right) and six readings of Lean statements. It derived the corrections of (8.202), (8.149), (8.161), (8.182),
(8.184) and the factor of the diamagnetic term of (8.230) from the transcribed printed forms, found the three controls consistent, and read the Lean
statements as this document does (the plus and the minus quarter, the translating basin without a surface term, the existence statement, the
punctured box, the hypotheses of the two surface-law results). It missed the conjugation of (8.275): its own algebra for the first-order current was
wrong, and I rederived by hand that for a real Ψ⁽⁰⁾ and an imaginary Ψ⁽¹⁾ the printed combination is a gradient where the current needs the
difference. It could not show from the transcription that the difference in the unscaled (8.171) is divergence free, which the first request did. A
fourth request gave it the page images of twelve pages and asked for the printed equations behind the seven items and the equations that they are
compared with, without my transcription and without hints: its readings of (8.149) (prefactor 1/(2N)), (8.161) (exponent 1/2), (8.182) (−2), (8.184) (positive), (8.202) (no factor ½), (8.275), (8.276) and (8.221) to (8.223)
agree with mine; it read (8.229) with [Ĥ, r̂²] and dropped the r of the first term of (8.230), and on p. 411 I confirmed that my transcription is right.
The limits are those of the earlier rounds. The model's recall of subtle errors is weak (8 of 11 planted changes in the control experiment of the
transcription check, and the miss in (8.275) above); it checked the transcriptions only for agreement with the document, not against the scans; it saw
Lean statements and annotations, not the Lean sources; and the blind readings of the page images test my transcription, but the model's own misreadings
show that they are not a second reading of the full pages. After the read I changed three places, which no reader has seen: the row of (8.161) in
section 9 says that the exponent would be right for ζ = 1 + ε (p. 398), but (8.159) and (8.160) are exact in ε with ζ = e^ε; the item of (8.230) in
section 4.7 no longer says "holds as stated" next to an open point, and records that the difference of the factor disappears if the cc is read as
acting on the whole bracket (p. 410 prints (8.228) with the diamagnetic term outside the ½, as (8.221); p. 411 prints the cc before the diamagnetic
term); and the row of (8.230) in section 9 says so.

Latest reviews (2026-12-11): Wolfram AI second read PASS; Codex CHANGES REQUIRED (34 findings), applied; Wolfram AI focused read of the revised text (gpt-5.4, text only, with a blind round and a blind reading of the page images) PASS, no finding; Codex has not read the revised text (quota until 2026-12-18 22:23).
