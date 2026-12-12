# 1.8.0 brief: the maintainer's messages, verbatim

Typed on 2026-12-05 (US Central) in the thread of the 1.7.1 fix job, copied here from its log. Words are unchanged.
The job adds its answers, the decisions taken, open questions and the state of the prototypes below.

**08:21**

> what is happening now

**08:24**

> whats next

**08:25**

> accept, we need to close out 1.7.1 and then move on development of 1.8.0 which is centered on cubature-based algorithms (like johnson)

**08:28**

> we can forget about mac and windows to close out 1.7.1

**08:32**

> yes do all the things left to close out 1.7.1.    yes hcubature and pcubature and i wonder if a mix of both.  you can add these to the project since i think their licenses match, and maybe there is something even better.  this might make it easier for you to use symmetry since you only have to integrate over symmetry unique.

**08:33**

> symmetry-unique areas of spacetime

**08:52**

> thinking ahead for 1.8.0 which should not affect 1.7.1:   for development of 1.8.0 forget about mac and nuc, we can bring them in later they are too slow. i think we want to knock the hell out of Full CI H2+ using all its symmetry and balanced parallel tasks.  Remember that we want space and spacetime. Also remember that cost of rho and its derivatives evaluation increases on going to larger systems so accept some overhead in the tiny systems.  e.g. AuH and Au2 will change the game.  Also you may need some screening because basis functions too far away dont contribute (like schwarz).

**09:05**

> i think we need an hp-adaptive method.  Its parallelism must be at the fine grain so that long tasks are always running in parallel, not sequestering unused processors

**09:08**

> that of course applies to 1.8.0 series, not the 1.7.1 that we are closing out

**09:14**

> when we have correct numbers on website and code for 1.7.1 we have a lot more latitude to take it slow on 1.8.0 development

**09:57**

> The purpose of 1.8.0 (not 1.7.1) is to develop a heavily parallelized hp-adaptive integration technique that can establish the integrates properties of an open system in spacetime.  Start immediately at H2+ Full CI in the fullest L_chem in an electromagnetic field.  Use symmetry to the optimal.  Set aside all other except getting C to work, set aside all other tests for things that are not focused on this one topic.  Questions for me so that I know we are aligned?   We need to turn on everything in L_chem and show that we can do this.  Use symmetry to your advantage, but keep in mind we will be going to HD+, LiH, AuH, AuAu, etc. etc. etc. at later steps.  If you are stranding work to one parallel thread you are doing it wrong.  that should never happen except at the tail end where one just happens to finish last.  remember beta spheres and also remember that H may lose its easy beta sphere.  this is top wrung of the ladder.  it proves the premise with all terms albeit some small.   Now in your questions to me, maybe we should start by finding the integration technique that works best for our toy model, starting point mimicking H2+ full L_chem plus electromagnetic field, full Dirac-Maxwell QTAIM.  If we can not nail this problem then we have to pack it up and go home.  Use adviser to the fullest.

**10:04**

> 1.7.1 must go out, we are planning for 1.8.0.  we need webpages and code insync for 1.7.1

**10:15**

> for 1.8.0 we need full monte, if you need a new solver then do it.  We need everything on for L_chem and dirac-maxwell qtaim for H2+    this is the whole spacetime quantum particles relativistic very tip top of the ladder, off the ladder if you will.  Yes you will use all resources of this 32-thread machine.  we will work sequentially by task, we have to focus all our attention in getting the result and going multiple thought-threads hurts that.  Yes we write our own based on the peculiarities of this project and MIT.  The electric field should be applicable in principle to something that destroys all symmetry.  You can go incrementally with symmetry, e.g. integrating over just a line or plane to get started. these are baby steps toward whole megillah L_chem for H2+ in 1.8.0, with HD+ as our stretch goal.  nailed means demonstrating the full Dirac-Maxwell impact of each term on QTAIM, so if you have to go down in precision, that is what has to be done.  I assume you will be able to reduce tolerance when we apply this to, e.g. routine wavefunctions that come out of the static BO picture.  Now ask me more questions about 1.8.0

**10:15**

> electric meaning electromagnetic field

**10:19**

> 1. all, and the breit/gaunt hyperfine the whole damned megillah.   2. sounds awesome.    3.  quantum from the start, do as you recommend   4. you do both, our lean showed that sometimes J0 is not enough but J0 will be default i think since it leads straight to bader.

**10:23**

> 5. default 6. whatever shows all terms, i expect some terms are small so you gotta figure out what demonstrates that it was computed with no doubt to a reviewer   7. default 8. totals i don't know you figure it out parititions agree  9.  WHOLE 32 of this machine, correct only here.  Keep an eye out for NVIDIA opportunities but i expect them to be small due to precision issues.

**10:26**

> lift pin

**10:29**

> why do we assume that an IAS will be straight at full megillah, can it be wavy or more than a smooth warped plane?

**10:32**

> right, subsystems arent always shaped like jelly beans.  they can have texture!

**10:35**

> how long until 1.7.1 ready to publish?  checklist please

**10:38**

> Perhaps in general IAS is a nonlinear, density-defined separatrix generalized to L_chem Dirac-Maxwell QTAIM.

**10:41**

> you are exactly right its flow and its critical set

**10:41**

> now we need to get toy model up to scratch with this thinking, and we think now about how to get subsystem properties in this view.

**10:50**

> Adopt this as the plan for 1.8.0.  I want Lagrangian structures.  Move forward with 1.8.0 now, with 1.7.1 in background, or ask me more questions

**10:50**

> i want lagrangian structures and zero flux

**10:59**

> i would think this whole problem could be determined from some massive DVR (or alternative) of a toy model problem.

**10:59**

> it might not be applicable when DVR grows too large but is is the comprehensive solution for H2+

**11:02**

> ok you the boss

**11:02**

> what is the smallest model that turns on all effects like pauli exclusion and nuclear spin effects?

**11:05**

> as long as our 1 e acts under the same calculus as 2e then i think we keep h2 in 1.9.0

**11:05**

> i take that back if we have nuclear pauli we must have electron pauli.  lets do H2 series also

**11:08**

> reversal again, move h2 to 1.9.0

**11:08**

> ahh ok you can do that.  CORRECTED AGAIN:  H2 series is part of 1.8.0

**11:14**

> Q: Can toy model express  {Mu, H, D, T} x {Mu, H, D, T} x {c 0 through inf) x {m 0 through inf) ?

**11:19**

> Q: Can toy model express all Z as well? like, all periodic table L_chem?

**11:20**

> Q: is toy model four times differentiable?  is it integrable?


## Toy-model questions, answered in the main thread (2026-12-05)
- Species, c, m: the existing toy (branch toy) takes any charges and masses, but a nuclear mass only rescales orbitals;
  no spin, no three-body motion, no speed of light (c only as a space-time metric constant). The planned H2+ solver can,
  within limits: c cannot go to 0; the lowest level dives into the negative continuum (estimate for hydrogen nuclei:
  c near 1 at large separation, near 2 at the united atom; not computed; do not rely on "Z/c about 1.7"). m = 0: no
  bound state.
- All Z: no. Existing toy: Slater 1s, 2s, 2p and Gaussian s, p; 8 centres, 24 orbitals; no d/f, antisymmetry,
  correlation, spin or relativity.
- Differentiable: Gaussians and smoothed Slaters infinitely; point-nucleus Slaters have a cusp at the nucleus; code
  jets go to third spatial order. Integrable: total N and G closed form except for smoothed Slaters and some two-centre
  pairs; basin integrals closed only in special cases; the gradient flow is not integrable in the dynamical sense.

---

## Appended by the fix job (2026-12-05, about 11:30): answers, decisions, prototypes, open questions, next steps

### Decisions taken

- **Purpose.** A heavily parallel hp-adaptive integrator for the integrated properties of open systems in space and
  spacetime. First target: H2+ with every L_chem term on (the 15 rungs of `qtaim_h2p_lchem_max`, plus the Breit/Gaunt
  type electron-nucleus terms and hyperfine) in an electromagnetic field, full Dirac-Maxwell QTAIM. HD+ is the stretch
  goal. The H2 series (H2, HD, D2) is also in 1.8.0, after the H2+ machinery works.
- **Order.** 1.7.1 ships first. 1.8.0 runs as sequential tasks, C only, on the local branch `dev-1.8.0` (worktree
  `/home/ecbrown/src/QTAIM-180`), with prototypes outside the library build. No Mac or NUC for now; the Wolfram mirror
  waits until a method wins.
- **Licence.** Our own MIT code, from the published rules. S. G. Johnson's C `cubature` is GPL-2.0-or-later (partly
  from HIntLib and GSL), so it cannot go into the library; his HCubature.jl is MIT and can serve as a reference.
- **Solvers, in order.**
  1. Clamped-nuclei four-component Dirac H2+ in static uniform E and B of arbitrary direction, finite nuclei.
  2. Time-dependent classical fields: periodic drive first, weak fields, E and B at general angles.
  3. Quantum nuclei: "quantum from the start". Partition first the electron density conditioned on R, then the
     mass-weighted multicomponent density.
  4. Cavity and QED.

  A large DVR (or equivalent) is the comprehensive H2+ solver and also gives the references for totals. For the H2 series
  the route is that of the precision H2 literature (non-adiabatic explicitly correlated wavefunctions with corrections,
  or clamped-nuclei Dirac-Coulomb-Breit with nuclear corrections), and every result states which.
- **Atoms.** J0 zero flux (default; leads to Bader) and the Schwinger-derived boundary, both. For moving surfaces, both
  zero flux at every instant and Lagrangian (finite-time) structures.
- **Interface.** The integrator takes a selector flow (the lean S layers), its critical set and the integrands; the
  density is one plug-in. Non-gradient flows are supported (the spin-corrected selector is one).
- **Properties.**
  - Volume integrals.
  - Surface integrals: current through the surface, L(Omega) as a flux.
  - Responses per term: a fixed-region integral of the change plus a surface-shift term.

  Each is reported with its layer-0 balance residual.
- **Tiny terms** are shown three ways:
  - the difference of two full integrations;
  - the fixed-region-plus-shift formula;
  - the coupling scaled by powers of ten, with a clean linear slope down to physical strength.
- **"Nailed"** means the full Dirac-Maxwell impact of each term on QTAIM, shown beyond doubt to a reviewer; precision may
  be lowered where needed.
- **Parallelism.** Fine-grained pure tasks keyed by id, with refinement decided per round in id order. Results do not
  depend on scheduling, and no work is stranded on one thread except at the tail.
- **Machine.** The maintainer wants all 32 threads. User processes get 22: the CPU shield reserves P-cores 0-7 and
  E-cores 16-17 for the KVM Windows 11 VM (`/etc/systemd/system/user.slice.d/99-cpu-shield.conf`, the `system.slice`
  counterpart and a `set-property` drop-in). Lifting it needs sudo and is the maintainer's call: until reboot,
  `sudo systemctl set-property --runtime user.slice AllowedCPUs=0-31`. NVIDIA: watch for openings, expect precision limits.

### Answers given to the questions above

- **Why not assume a straight or smooth IAS.** In general the IAS is a separatrix (stable manifold) of the selector flow.
  It can fold and be re-entrant (one ray of ethane already crosses three times), meet other surfaces along seams at ring
  and cage points, and change topology with fields or time. The Schwinger boundary need not be a gradient separatrix at
  all. So: find and certify the critical set first, hold the surface as an object, and refine at seams, folds and
  grazing directions.
- **Smallest model with every effect.** H2+ has nuclear Pauli exclusion (ortho/para) and nuclear spin (hyperfine,
  spin-rotation), but no electron Pauli exclusion, correlation or electron-electron Breit/Gaunt; H2 is the smallest with
  those.
- **{Mu, H, D, T}^2 x c x m.** The family solver can express it. c is limited from below by the dive of the 1s level
  into the negative continuum, which the solver must compute rather than assume. (The job's chat answer gave "Z/c about
  1.7"; that was wrong: Z of about 170 at physical c is Z/c of about 1.24. For hydrogen-sized nuclei the dive lies near
  c = 1 at large separation and near c = 2 at the united atom, per main's estimate.) Below the dive only QED applies. m to infinity is clamped
  nuclei. Binding of very light or unequal pairs must be tested and reported, not assumed.
- **All Z.** One electron and two nuclei of any charge, up to the supercritical limit (about 137 for a point nucleus,
  about 170 finite, the sum near the united atom). The Dirac point-nucleus singularity r^(2(gamma-1)) is handled by the
  cusp patches. The periodic table needs many-electron sources; the integrator takes them the same way.
- **Differentiability and integrability.**
  - The planar toy flow is analytic, and its integrand is smooth except at its two cusps, which polar patches handle.
  - The toy is integrable both ways: finite integrals, and trajectories in closed form.
  - The physical H2+ density has Kato cusps (nonrelativistic) or a weak r^(2(gamma-1)) singularity (Dirac, point
    nuclei), and is integrable.

### State of the prototype (`/home/ecbrown/src/QTAIM-180/dev/hp/hp2d.c`, uncommitted)

- **Toy.** A planar manufactured flow: a double well pushed through a shear. Its separatrix,
  x1 = 0.6 sin(2 x2) + 0.15 x2^2, is crossed several times by some rays from the attractor. The exact region integral,
  5.559086694646639, comes from iterated quadrature in x.
- **Method S.** The separatrix is traced once from the saddle by the reversed flow and held as a quintic Hermite curve
  in arclength (points, tangents and second derivatives from the flow's Jacobian); each ray is intersected with it, and
  the angular panels break at every angle where a ray touches the curve, folds and inflections alike, found on the
  curve itself.

  | requested | error | flow evaluations (all in the one trace) | integrand evaluations |
  |---|---|---|---|
  | 1e-6 | +1.6e-8 | 18k | 37k |
  | 1e-8 | -1.1e-11 | 20k | 101k |
  | 1e-10 | -1.3e-12 | 29k | 552k |
  | 1e-12 | +1.2e-13 | 63k | 1.3M |

  Under a second in all. The traced curve is within 2e-13 of the exact separatrix. An earlier floor near 1e-10 came from
  pieces of the curve that a grazing ray crosses twice between their ends; such pieces are now searched inside. The
  reference closes against the analytic total to 2e-15.
- **Method B.** Owners by forward trajectories along each ray, as libqtaim 1.7 does. It did not finish 1e-6 in 15 minutes.
- **Not yet:**
  - surface (line) integrals and responses with balance residuals;
  - seams where three basins meet;
  - a spiralling (non-gradient) flow;
  - time dependence;
  - parallel scheduling;
  - the gradient toy;
  - the DVR solver.

### Open questions for the maintainer

1. DVR electron grid: prolate spheroidal (cusp-exact, natural for H2+ and HD+) with a separate grid for the nuclear
   separation, or Cartesian (uniform for symmetry-free fields)? The job will take prolate spheroidal unless told
   otherwise ("you the boss").
2. The CPU shield: lift it or not (it affects the Windows VM)?
3. The H2 series: is "every term on, some as computed corrections to the density" acceptable for 1.8.0, given that no
   complete four-body Dirac-Maxwell treatment exists?

### Next steps (sequential)

1. 1.7.1:
   - review fixes committed as `0e98112`;
   - full suite at that commit (running);
   - delta review by the same reviewer;
   - re-merge, CI on the exact commit, tag, release, site manifest.
2. Planar prototype:
   - quintic separatrix;
   - surface (line) integrals and responses with balance residuals;
   - seams where three basins meet;
   - a spiralling (non-gradient) flow;
   - deterministic fine-grained parallel tasks.
3. Planar time dependence: a moving separatrix with exact velocity, under both zero flux at every instant and
   Lagrangian structures.
4. Axisymmetric 3D, then no symmetry; the H2+-like gradient toy with cusps and smeared nuclei.
5. The H2+ DVR solver, starting with clamped Dirac in static fields.

## Questions asked in the main thread (2026-12-05), answers pending
1 DVR grid (recommended: prolate spheroidal). 2 Where the solver lives (recommended: research code; the integrator
comes into libqtaim once validated). 3 QED depth (recommended: leading order, alpha^3, higher orders named as omitted).
4 H2 series with some terms as computed corrections, each labelled (recommended: yes). 5 CPU shield (maintainer's sudo;
recommended: lift only while the VM is off). 6 Lean headlines 2 to 14 (advice: approve 2 to 12, fix 13, hold 14).

## Maintainer in the main thread (2026-12-05, about 11:32)
> all default, new requirement:  full tilt symmetry considerations. do not calculate what you can project.  figure it out.
> also why no complete four-particle?  we need that

### "all default" (to main's six questions)
1 DVR grid prolate spheroidal. 2 Solver in research code; only the finished integrator comes into libqtaim (dev/ holds
integrator prototypes). 3 QED at leading order (alpha^3), higher orders named as omitted. 4 H2 terms as computed
corrections: superseded by "why no complete four-particle? we need that". 5 CPU shield lifted only while the VM is off
(VM off at 11:30; the maintainer's sudo). 6 Lean: approve headlines 2 to 12 as reviewed, fix 13, hold 14; recording
waits for the per-statement review and hash check (HEADLINES.md shows 13 proposed, 0 reviewed).

### Symmetry requirement: design (1.8.0 only; proven for the thing integrated, or not used)
- Source: the solver supplies the group by construction (symmetry-adapted basis, state labelled by irrep). It is the
  group of the state, not of the Hamiltonian or nuclei. The integrator never detects symmetry. Outside wavefunctions:
  a coefficient proof (parked 2a14ecc) or nothing.
- Configuration rules, derived and tested, not remembered: E polar, B axial, time reversal flips B and currents; an
  operation can keep rho and not the flow or j. Periodic drives add space-time symmetries; identical nuclei and
  electrons go by permutation irreps; degenerate sets by one reduced quantity per multiplet (Wigner-Eckart).
- Interface: the group is an input beside the flow, critical set and integrands; each operation states how each
  integrand transforms (scalar, polar or axial vector, tensor, sign under time reversal).
- Compute the fundamental domain only: critical points, separatrix and cubature there; axial symmetry is a meridian with
  the azimuth analytic; a periodic drive one time cell. One atom per orbit; an atom's site group reduces its own basin.
- Project: components fixed by the site group are not computed (zero components reported as zero by symmetry, naming the
  operation; equal ones once). Responses forbidden by parity or irrep are not computed and serve as null tests.
- Guards: a symmetry-fixed plane is zero-flux but not necessarily a separatrix (Li2 midpoint maximum). "By construction"
  needs an exact test (crystal lesson). Every projected result must equal an unprojected run that shares no symmetry
  code. Controls with a symmetric frame and an asymmetric state must refuse or fall back.
- Toys: symmetric variants of the manufactured flow with exact references. Lean candidate: a flow commuting with an
  isometry maps basins to basins and transforms integrals by the representation.

### Complete four-particle treatment (H2 series): requirement
No exact one exists: QED does not conserve particle number, and the unrestricted four-particle Dirac-Coulomb(-Breit)
operator needs a no-pair restriction. Route: all four particles quantum and correlated; (a) every term through a stated
order in alpha, including its effect on density and atoms (state of the art: direct four-body leading QED, H2
dissociation energy to about 1 MHz); (b) variational no-pair Dirac-Coulomb-Breit for all four particles as a research
target (published variationally for H2 with fixed nuclei, and all-quantum only for two-body systems, as far as found),
checked against (a); QED stays perturbative; proton and deuteron size and moments are measured inputs.
Sources: arXiv 2211.14180, 2103.04923, 2301.13477, 1812.02980, 1909.01985.

> wdym it is a research goal, like for us that we can do, or no one has solved it?  if we can solve it then we need to
> solve it for H2 at least as whoever else did

H2 requirement (1.8.0): at least match the best published results, then go further, with densities and QTAIM atoms at
each step. Nothing found (searched through 2026) solves all four particles with variational relativity.
1. All four particles quantum, nonrelativistic: match the published non-adiabatic H2 energies.
2. Variational no-pair Dirac-Coulomb-Breit, protons fixed (Jeszenszki and Matyus, arXiv 2211.14180; 2110.06647; R = 1.4
   bohr, below 1 ppb).
3. Relativistic and QED corrections with all four quantum (Puchalski, Komasa, Czachorowski, Pachucki, arXiv 1812.02980:
   dissociation energy to about 1 MHz).
4. New: variational relativity with all four quantum (two-body version published: Ferenc and Matyus, arXiv 2301.13477).

## Maintainer in the main thread (2026-12-05, about 11:55)
> 1. default 2. default 3. default
(1: the H2 series moves to 1.9.0, requirement unchanged. 2: the H2+ solver has quantum nuclei from day one, first tested
at infinite nuclear mass. 3: results go ahead with the J0 zero-flux boundary; the Schwinger-derived boundary is added
once derived.)

## Maintainer in the main thread (2026-12-05, about 12:00)
> can you knock H2+ out of the park?
Answer corrected main's earlier recommendation 2: gate C holds only reproductions of published numbers (fixed-nuclei
Dirac; nonrelativistic moving nuclei); the joint relativistic three-body solve is a labelled step after the gates. The
maintainer may veto. Sources: arXiv 2107.14497, 2204.07087, 1304.4543.

## Maintainer in the main thread (2026-12-05, about 12:05)
> i think it would be good to go up to as high treatment as we can find corroborating other groups within L_chem, the
> purpose of this is to flex a commensurate QTAIM, right?
> i thought we are not doing QED
Main replied: yes to commensurate QTAIM, corroborated on density-sensitive quantities, not energies alone. QED had been
included ("all" to a list with the QED Lamb shift; "default" to leading order). Asked: take QED out (recommended; also
the cavity mode), with magnetic moments as measured inputs, or keep it. Plan unchanged until answered.
Highest published (read 2026-12-05): arXiv 2107.14497 (through m alpha^8 with QED, higher orders adiabatic), 2506.22164
(second-order relativistic m alpha^6, full three-body), 2011.02779 (hyperfine), 2204.07087 (clamped Dirac, 20 digits),
1407.1973 (three-body polarizabilities).
> i mean not doing weak force, etc
QED stays, now as high as other groups corroborate (replaces "leading order"); weak force and the like are outside
L_chem. V180_PLAN.md updated.

## Maintainer in the main thread (2026-12-05, about 12:10)
> wait what happens if we omit QED althogether?  do we still get L_chem good enough to cover the principal effects of the
> chemistry periodic chart ?
Main: yes. QED trims relativistic effects in heavy-atom molecules by about 1% (arXiv 2411.08213); H2 D0 36118 cm^-1,
relativity -0.53, leading QED -0.19 (arXiv 1812.02980); chemical accuracy about 350 cm^-1. Recommended: QED (and the
cavity mode) as an optional layer after the gates, electron magnetic moment as a measured input. Choice asked: layer
(recommended), drop, or keep. V180_PLAN.md unchanged until answered.
> layer
QED and the cavity mode are an optional labelled layer after the three gates; 1.8.0 is Dirac-Maxwell QTAIM; electron
magnetic moment as measured. V180_PLAN.md updated.

## Maintainer in the main thread (2026-12-05, about 12:25)
> Lets get lean proofs in 1.8.0
A Lean track was added to V180_PLAN.md (supports the boxes; not a gate; not in libqtaim).

## Maintainer in the main thread (2026-12-05, about 12:28)
> commit them, approve any outstanding.  update the toy model to encompass 1.8.0 L_chem as we have limited it for
> purposes of getting H2+.  Questions for me about that and anything else?
Lean committed on branch lean-proofs (c9bd776). Approvals recorded once Lean's check passes. Toy design questions asked.
> all default, except start now and add lean proofs to 1.8.0
Toy build started (branch dev-1.8.0-toy); Lean proofs cherry-picked onto dev-1.8.0 (bf6d5bf); not published.
> by the way start those proofs NOW.   default on these 3.
(1: toy builds gate A's needs first. 2: gate A pass mark 1e-6 of the effect by all three ways, error estimates covering
the true error. 3: new additions wait on a list until gate A passes.) Lean proofs job started on dev-1.8.0-lean.

## Maintainer in the main thread (2026-12-05, about 12:45)
> do you understand how all this is lift beyond L_BO?
> when do you want to start on open questions?  now or wait for previous results and go in a ladder?
Main proposed a ladder: settle now that gate A is judged on density-built atomic changes (form independent); quantum
nuclei field probed by the toy, decided at P4; Schwinger boundary theory next in the Lean job's slot after its three
proofs; QED density after gate C. Awaiting answer.
Headline approvals 2 to 14 recorded (maintainer: "approve any outstanding"); Lean regeneration running.
> Default
(The ladder for the open questions; headline 13's wording left as it is.)
> checklist for 1.8.0 i think we have to link with MC-QTAIM folks somewhere
Added to P4 as a corroboration link; no outreach without the maintainer's explicit go.
> all default
(Both body frames reported; MC-QTAIM numbers move to 1.9.0, definition and citation in 1.8.0; email to Goli and
Shahbazian drafted after gate C, sent by the maintainer.)
> default
(Solver in C in the research code, Python only as independent check; gate B parallel pass mark 90% of independent-copy
throughput; gate C energies to 1e-10 and one density-sensitive published quantity to 1e-6 or its precision.)
> all default
(Lagrangian structures follow the electron current j/rho and are compared with instantaneous zero-flux atoms; a draft
1.8.0 page after gate A, published after review.)
> Soon we will need a mapping document between Schwinger-Bader in rho and our jet approach i think, Questions for me?
Questions asked (meaning of "jet approach", order, who and when, notation, audience); recommended: polymomentum
Gamma worldtube formulation; stationary Schroedinger first; the Lean job writes it after its Schwinger analysis.
> default
(Mapping document: Gamma world-tube formulation; Schroedinger-stationary first; the Lean job after its Schwinger
analysis, then review; report both where rules differ, J0 default; both notations.)
> we also need a document that shows how we do the analytical jets, THE OTHER ONE!
(Analytic density-derivative jets: document assigned to the toy job; V180_PLAN.md.)
> all default
(Gate A integrator: the 1.7.1 helper after the release. PySCF 1.7.1 push with its old failure stated.)
> i think fourth derivatives should be implemented while you are here, maybe even sixth derivatives
(Toy first, then the library's qtaim_eval_ao_jet up to order 6 on a 1.8.0 branch; assigned to the toy job with the
analytic jets document.)
> and fifth of course
> default
(Higher derivatives ship in libqtaim 1.8.0 after review; flag points losing more than half their digits; higher
precision only where the integrator needs it.)
> sometimes i think we need decnumber or whatever that arbitrary precisions library is
Main: not decNumber (decimal; ICU or GPL license). Library: own double-double if needed; arbitrary precision for
references in research code. QD's LBNL license mentions a commercial-use caveat, so not vendored.
> default
(After the 1.7.1 release: one new job for the five hosts and site pages, sequentially.)
> i think this problem is pretty well scoped.  i think you can go in multiple threadss
(Main: gate A integrator started now as a new job; standing 1.8.0 reviewer; solver track 1 and the library jets after
1.7.1's run and re-check; phases advance on their own after review.)
> 1. default 2. default 3. default 4. yes
(1.7.0 and 1.6.0 release pages also warn about the eigensolver and crystal-constructor faults. 1.8.0 derivative flag:
the guaranteed bound sets it, the sharper estimate shown beside it. Magnetic units: documents follow the code, no
numbers change. GPU: download Goedel-Prover-V2-8B.Q4_K_M.gguf and run the Lean prover trial.)
> default
(Ship 1.7.1 with the new full-probe-list single-ray fault, documented. The 1.6.0 and 1.7.0 release pages also warn about
rock-salt LiH above 12.70 bohr.)
> default
(Once the reviewer confirms the mapping, draft corrections to the two horizon pages; publishing waits for an explicit OK.)
> is toy model amenable to a wolfram notebook, with a full demo walkthrough?  evaluated of course and saved.
(New job: dev-1.8.0-nb; evaluated notebook at build/notebooks/QTAIM_ToyLChem.nb.)
> i think the toy model of this i want to write as a wolfram community notebook
(The notebook job now writes a self-contained draft Community post; the maintainer edits and posts.)
> 1. default 2. after independent review and my review.
(Community post: no unpublished research; posted by the maintainer after an independent review and their own.)
> default
(Flag floor accepted; estimate shown beside, labelled exceedable; library keeps CODATA 2018 c; toy nuclear
distribution kept.)
> 1. both, we keep them in sync  2. yes 3. default
(Web homologue on both sites; lld, wasi-libc, wasi-compiler-rt installed; public after gate A, independent review and
the maintainer's review.)
> Curious question:  does a "linear combination" of toy models ever represent real molecule?  does it form a complete basis, i guess
> defaults
(ericcbrown.com copy updated to 1.7.1. Precision flag: option A, carried through to the density.)
> default
(Horizon page corrections: show the spin-corrected Dirac row beside J0; both readings for added terms; assumptions on the
page only; virial weight unchanged, marked under check, reviewer checks it.)
> ok publish the virial update.
(Virial-only change from master, independently checked, then published to both sites.)
> i think we need a Research page employing the Tabular Method and the Second Variation.  We've only done the first.
> at the end of the second variation i think we need to show it might be the end of the road in terms of variations if that is in fact true, as i remember a Weyl formula or something
> it begs the question that if the second variation is so important then why not higher orders still, and whether they need such a full exposition as the first and second.
> second-variation page:  YES determine that about bader surface being stable stationary choice
> default
(Accuracy flag: criterion A with a 1e-3 bohr length; single-point function. Add the banner warning about the Dirac
amplitude row.)
> default
(Deep-Dive III banner warning; Lean gate B: tree optional but watched, TOY_LC points at the new statements, generator into
research code, 1e-5 enough; draft corrections to the three other pages.)
> Note this topic to another Research paper on methodology.  i am bullish that this is going to work.  you can get your
> results before that. first and second, fulsome explanation.  good work!
(About the H2+ Dirac solver. Queued: a methodology Research paper after its results. "First and second": taken as the
first and second variations of the solver's min-max principle, to be confirmed.)
> default
(Methodology paper: "first and second" = first and second variations. Add the Wolfram fault to the 1.7.1 release notes.
Add the two more banner lines on Deep-Dive III, after review.)
> default
(Library: flag an atom whose own maximum is below about 1e-8 as unconverged, in 1.8.0, and add the limit to the 1.7.1
release notes. Dalton and DIRAC tests: compare only the stable numbers, tolerances unchanged, push Dalton.)
> default
(Publish the horizon corrections after the re-check, Maxwell sign and new hub title included; keep review "passed" with
the record saying numbers and citations were not re-checked, and queue that check; warnings on the conventions page and
the zero-flux Q&A, with drafted fixes.)
> approve the toy page
(Interactive toy web page: publish to both sites once its independent review passes.)
> default
(The library also flags, as unconverged, the atoms that share a surface with a noise-only atom.)
> default
(Publish the pages about the old symmetry shortcuts, dev-site-171, to both sites once their review passes.)
> default
(Release 1.8.0 once the integrator as proven at gate A, the derivatives and the noise-atom flag pass review and the Mac,
Windows and Wolfram runs, without waiting for the research gates. Publish the five-page corrections after review. Show
the gate B Lean statement. Toy page: publish the page only, one new commit; toy source stays private until 1.8.0.)
[2026-12-11: the toy source was made public by the maintainer's decision; it is in dev/toylc.]
> approve gate b lean statement
(Approval of Certify.Tetra.census; the statement text was shown in chat right after this message.)
> ok i saw it approve.
(After the census statement was shown in chat. Read as: approve it, by way A (headline from the optional build, tied to
its last passing run). Amendment wording shown for confirmation.)
> default, approve
(Standard 1.2 wording accepted; census approval confirmed. Record in approvals.json once the hash exists and the hashed
text is the one shown.)
> default
(Include the hub zero-traction fix; warnings and fixes for three more pages; add the far-tail maxima to the 1.7.1 notes and
investigate for 1.8.0; DIRAC: keep the noisy total energy out, fix the wrong printed energy; push DIRAC to its public
GitHub copy; update the Keith page sections and the coverage Q&A.)
> default
(Add the CONVENTIONS.md sentence on the A/c equations, after review. 1.8.0: document the three-region critical-point sum
and add a region-reporting function; no 1.7.2. Add the explanation and workaround to the 1.7.1 notes.)
> default
(Download musl's COPYRIGHT for the toy page; keep the private file names, checksums and commit numbers in its provenance.)
[2026-12-11: those sources, with their file names, were made public by the maintainer's decision; PROVENANCE.txt says so.]
> default
(Add the icx behaviour to the 1.7.1 notes; publish the table essay, second-variation page and zero-flux text fixes once
each passes review.)
> default
(Toy page licences: ship musl 1.2.6's COPYRIGHT from the matching wasi-libc source, with the Sun maths notice from the same
commit.)
> default
(Publish the Anderson-Ayers headline change with the zero-flux fixes after review; warning lines and fixes for bo-spine and
lchem.)
> default
(Warnings and fixes for the further zero-flux claims, new front-page wording included.)
> yes
(Download eight arXiv papers for the solver review.)
> default
(Deep-Dives I and IV keep "review passed" with a record and join the numbers re-check; add h2-bo and the further zero-flux
phrases to the warnings and fixes.)
> default
(Intel compiler fix for 1.8.0: in the build script and inside the library source, after a test run.)
> default
(Push the DIRAC follow-up; fix the DIRAC restart bug; retire the stale closure warning after re-test and review; keep the
coverage page's Lean column dated 4 December; leave DIRAC's public history.)
> default
(Replace the stale closure warning with the accurate dV_surf line.)
> default
(Push the DIRAC restart fix to all three copies once its tests pass.)
> default
(Warnings and fixes for the three spin-gap claims once the reviewer confirms, publishing each after review.)
> default
(Publish the three kinetic-energy wording corrections with the other rewrites after review.)
> default
(Fix the DIRAC test title: 20 angstrom, not bohr, and push.)
> i guess a question from second variation: if baders are saddles what are ours?
> default
(Start a research job on the second variation of the Dirac action; commit the cited review reports, local path removed.)
> default
(Warning line and fix for the calculus-of-variations background page's natural boundary condition, publishing after
review.)
> default
(Correct the qa-zero-flux lede and the h2p-field kinetic wording, publishing after review.)
> approve
(Approval of headline 15, QtaimProofs.Certify.Tetra.census, hash 09f52458..., statement and words fields as shown.)
> deafult
(Fix the h2p-field selection claim and the calculus page's section 5 and index card, publishing after review.)
> follow the theory lead
(The two-centre min-max identification for the H2+ solver.)
> default
(Download arXiv 2003.04004 and 2003.04051 for the theory job.)
> default
(Fast-forward rfwb main to the zero-flux wording branch, 664abe9, when the rewrites publish.)
> yes
(TlH test of the two walls' atomic charges with the DIRAC fork; a new research job.)
> i really like the second variation bader vs dirac idea.  its almost what this is all about
> default
(Publish the toy density page with review "passed", knowing the AI review did not check the interface code, the
critical-point search, basin maps and isosurfaces, most computed figures independently, later toy code changes, other
browsers than headless Chrome, or any cited paper in full; the page says the reviews were by AI agents.)
> default
(Rename the page "Bader's atoms from Schwinger's action principle" to "... and ...", with the links and table entries
that quote it, published after review.)
> would TlH tell us the same as AuH
> default
(Add AuH to the TlH job as the contrast case.)
> bro i am eager for 1.7.1 to finish so i can dedicate to 1.8.0
> default
(Keep the four-page numbers-and-citations re-check in 1.7.1; do not close 1.7.1 early.)
> default
(Proof standard rule 5: add "except headlines of the optional build, which its own script reproduces"; publish the Dirac
walls page once it passes review; download Herbst and Simon 1978 from Caltech's author library.)
> i need a list of articles to get from the library tomorrow
(Answered with LIBRARY_LIST.md.)
> default
(Finish 1.7.1 now, marking the sentences that depend on the library works as not yet verified, to be updated after the
library visit; publish the JCTC 10, 4830 author fix after review.)
> default
(Download the eight literature PDFs for the H2+ solver checks; add a notebook line linking the published toy page.)
> i have agy gemini 4 carbon high if you want another reviewer
> default
(Fix the DIRAC fork's .QTAIM to analyze the full four-component density, as the PySCF host does; review it; push it to
the fork's public copies; start after 1.7.1 closes.)
> default
(The notebook publishing Wolfram source while the toy page says the C source is not yet public is intended.)
[2026-12-11: the C source was made public by the maintainer's decision (dev/toylc); the toy page and the draft post now say where it is.]
> default
(Move the noise-flag, region and integrator reviews to agy; retire the toy builder after its tests; upcoming coding to agy.)
> default
(Let the Claude horizon re-check finish; the maintainer then compacts.)
> do it / no you add it
(Add the read_file allow rule for ~/.cache/qtaim-180 to agy settings.)
