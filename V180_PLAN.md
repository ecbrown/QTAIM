# libqtaim 1.8.0: battle plan

Written 2026-12-05. This is the current plan. [V180_BRIEF.md](V180_BRIEF.md) is the record of the maintainer's own words
and holds superseded answers; where they differ, this file wins until the maintainer says otherwise.

## Goal

A heavily parallel hp-adaptive integrator for the integrated properties of open systems in space and spacetime, proved
on H2+ with every Dirac-Maxwell term of L_chem on, in an electromagnetic field. QED and the cavity mode are an
optional labelled layer after the three gates (maintainer: "layer"). Stretch: HD+. The H2
series (H2, HD, D2) is 1.9.0 (maintainer, 2026-12-05). "If we can not nail this problem then we have to pack it up and go home": the gates
below say what nailing means.

## What 1.8.0 ships

- **libqtaim gets the validated integrator and the analytic jets to sixth order**, each after independent review, as
  additive exports (a breaking change would bump the major version).
- **Solvers and results are research code and reviewed pages.** An unsolved research step never holds a library release.
- **Release criteria (maintainer, 2026-12-05):** the integrator as proven at gate A, the derivatives to sixth order and
  the noise-atom flag, each reviewed, plus the Mac, Windows and Wolfram runs; moving surfaces and gates B, C do not
  hold it. Before a release, run the optional Lean build (lean/optional-tetra/build.sh) so headline 15 has a current
  passing run. The release itself still gets a final go.
- Mac, Windows NUC and the native Wolfram mirror are set aside during development and return as release gates.
- A draft site page once gate A passes, published only after an independent review.

## Standing rules (learned in 1.7.1)

- Symmetry only where proven for the thing integrated; never detected from geometry or samples.
- Every reference shares no code with what it checks.
- No decision at rounding level; results identical for any thread count; platform differences are guarded.
- No success status for anything unresolved; closure and L(Omega) reported as computed.
- Agreement with 1.7.1 on real molecules and the known-fault cases.
- Benchmark numbers are read from the papers when a step starts, never recalled.
- Commensurate QTAIM: as high a treatment within L_chem as other groups corroborate. The atoms at a level come only
  after that level is matched, on quantities that test the density (contact values at the nuclei, hyperfine,
  polarizabilities), not energies alone. Every atomic number names the highest order it includes. The weak
  interaction and anything else outside L_chem stay out; nuclear structure and moments, and the electron's measured
  magnetic moment, are inputs.
- Several threads at once, each owning its files (maintainer: "i think this problem is pretty well scoped.  i think you
  can go in multiple threadss"). A phase starts on its own once the gate before it passes independent review, stopping
  for failures, physics choices, approvals and anything public. Report cost as flow evaluations, integrand evaluations
  and idle time of threads.

## Machine

22 of 32 threads (the rest are reserved for the Windows VM). The maintainer wants the VM and that reservation left
alone; do not propose changing them. "Windows" in the maintainer's requests means the NUC.

## Phases

Status: [x] done, [~] reported but not reviewed, [ ] not started.

### P0. 1.7.1 released and everything in sync (now)
- [x] Symmetry shortcuts off; Li2 and ethane faults fixed
- [x] Independent review; its blocking findings fixed and committed (0e98112)
- [x] Full test run at 0e98112 passed 19/19; reviewer's check found two more faults (eigensolver, crystal constructors)
- [x] Fixes through review (eigensolvers, crystal constructors, zero-ODE ring pairs), full suite 20/20, CI green
- [x] 1.7.1 released 2026-12-05: master c3e2aa9, tag v1.7.1 on ba9399b, release page, 1.7.0 and 1.6.0 warnings, manifest
- [▶] PySCF, CP2K, OpenMolcas, Dalton, DIRAC; the site pages on old symmetry behaviour; H2+ page reruns (new job)
- [x] ericcbrown.com/QTAIM updated to 1.7.1 (upload.py --go: 4 files, 87 URLs checked, 0 problems)

**Gate:** published, CI green, hosts and pages in sync.

### P1. Planar toy: find the integration technique
Worktree `/home/ecbrown/src/QTAIM-180`, branch `dev-1.8.0`, prototype `dev/hp/hp2d.c` (outside the library build).
- [~] Separatrix traced once and held as a quintic curve; panels split where rays graze it (0a46166 on dev-1.8.0;
  independent review CHANGES REQUIRED, reviews/180-planar-prototype-2026-12-05.md: crossing pairs silently dropped near
  grazing; with exact quintic roots it reaches rounding on all three toys in under 1 s, so the technique holds)
- [~] Surface fluxes and the divergence-theorem balance (same review: a 1e-12 line flux never finishes; the balance is
  blind to errors in the surface; decisions at rounding level; no error estimate or status)
- [ ] Per-term responses (fixed region plus surface shift), each with a balance residual
- [ ] Seams where three basins meet; a spiralling flow that is not a gradient
- [ ] Quadrature bake-off inside the resolved panels: own MIT hcubature (Genz-Malik) and pcubature (nested
  Clenshaw-Curtis) from the published rules, a mix, Gauss-Kronrod, and anything better
- [ ] Fine-grained pure tasks, refined per round in id order; no thread idle except at the tail
- [ ] Spheres around maxima, radius where the density falls in every direction; handle an H that has none
- [ ] Independent review

- [x] Gate A test problem and exact reference: independent review PASS (reviews/180-gatea-reference-2026-12-05.md;
  findings fixed at adc80b4, re-check PASS) (dev-1.8.0-toy adc80b4; first version 03244f9: hyperfine contact dial, change in N_A about
  -2.8e-8; the toy's own quadratures meet all three demonstrations to better than 2e-8 relative; a rounding floor near
  1e-8 of the change limits the difference method, which error estimates must include). The integrator has not run it

- [x] ★ Gate A passed: the demonstrations on all five presets are confirmed by independent review
  (reviews/180-gatea-integrator-2026-12-05.md; integrator 386e362)
- [~] Integrator fixes required before P2 builds on it: response estimates omit two fixed quadratures (high, beyond
  gate states); an axis-breaking perturbation returns ok; pin to toy b30cb62; then re-review
  Done at 470650b (2026-12-05): gate A within 1e-6 (true error and estimate) on all five presets. Follow-ups done at
  a5ff82f (toy pinned 5004a72): in re-review. Far from the origin (30 bohr+) integrations report unresolved: kept as
  honest output (main); the library port integrates each atom in a frame centred on it, validated on translated cases.

**Gate A, tiny term** (judged on density-built atomic changes such as populations, which do not depend on how the
interaction is written): a hyperfine-sized perturbation with an exact answer; each of the three demonstrations gives the
effect to 1e-6 of its own size, with error estimates that cover the true error. Also on one unequal-weight state per
family (offset plane, curved hyperboloid): the first presets all have a flat midplane (review finding 1).

### P2. Planar time dependence
- [ ] A moving separatrix with exact velocity, as zero flux at every instant and as Lagrangian (finite-time) structures
  of the electron current's velocity j/rho (a region carried by it keeps its electrons); compare the two; handle nodes
- [ ] The moving-region balance (layer 0, every surface term) closes

**Gate:** both definitions reproduce the exact moving toy.

### P3. Three dimensions
- [ ] Axisymmetric first, then no symmetry (a field in a general direction must be possible)
- [ ] Surfaces held as objects: folds, seams, textured shapes
- [ ] Critical set certified first, cross-checked by independent ascents (a missed saddle is a missing surface)
- [ ] Symmetry projection: group supplied by the solver, fundamental domain, one atom per orbit, only independent
  components; controls with a symmetric frame and an asymmetric state refuse or fall back
  - [x] DIRAC WFX bond paths: check signed Cartesian operations against the weighted replay channels, trace a
    representative branch, and record each projected branch in the HDF5 companion manifest. Archived O₂
    required one trace for its two branches and agreed with C1 to \(2.36\times10^{-16}\) bohr. An unequal-weight
    Gaussian pair with symmetric centers kept both traces.
  - [ ] Use certified operations in critical-point seeding and native BK angular domains. Report each basin orbit,
    its stabilizer, and actual trajectory counts. Compare per-basin populations, moments, kinetic forms, closure,
    and wall time against C1 at matched accuracy and worker counts.
    DIRAC uranyl 016 (`10d24069b…`) passes reflections of x and y and their product on the archived state.
    These fix the three reported attractors and allow a quarter-sphere launch for each independent U, O+, and O− basin.
    The verified full-domain baseline used 32 workers and 34,496 streams. The replay took 4,444.31 s, including
    46.29 s through the first topology report. The three BK basins met the integration test at the requested
    \(5\times10^{-5}\) electron tolerance, with raw population residual \(-1.137\times10^{-6}\) electrons.
    Keep search flag 64 with the result because the sampled box face carries density at or above the search floor.
    An exact rational check finds a nonzero axial Lie derivative in the isolated highest-exponent Gaussian group
    of the uranyl 016 and uranium 018 WFX expansions. Exact continuous axial projection fails for the exported
    decimal \(J_e^0\), \(G\), and \(K\) fields. The verified coordinate mirrors still apply.
  - [x] Native BK one-centre s-only reduction: the analytic Gaussian control goes from 4,704 streams to one,
    with N, G and K agreeing with the full-domain result to at most \(1.8\times10^{-15}\) in their reported units.
  - [x] The combined development build uses the native symmetry modes through DIRAC replay. On the same archived
    hydrogen WFX, the certified mode used 392 streams and C1 used 5,488. At the same settings and 32-worker ceiling,
    the populations differed by \(1.11\times10^{-15}\) electrons and the kinetic forms by at most
    \(3.89\times10^{-16}\) hartree. Both HDF5 packages passed validation.
  - [x] The configured DIRAC CTest capture and numbered example archives pin the verified projection build for
    upcoming standalone replays. New HDF5 packages bind the selected library hash. The numbered resume can retain
    verified converged packages from the older build and records which library produced each result.
  - [x] The selected native build reports each orbit representative, operation, angular sector and actual work.
    On the archived DIRAC helium dimer, BK integrated one of two equivalent basins and projected the other.
    At the same settings and 32-worker ceiling, it evaluated 1,176 streams compared with 12,544 in C1.
    The maximum per-basin difference was \(3.00\times10^{-10}\) electrons for population and
    \(7.07\times10^{-10}\) hartree across \(G\), \(K\), and \(L\). The projected HDF5 package passed validation.
    The asymmetric H₂⁺ control used its two supported perpendicular mirrors and retained one electronic basin
    at H2, with the missing-attractor diagnostic for the bare H1 nucleus.
  - [x] The native BK angular domain uses an octant when all three certified mirrors fix a basin. A central
    Gaussian fixture agreed with its analytic integrals and C1 control. The archived DIRAC hydrogen case used
    all three mirrors and retained its validated basin values in the HDF5 package.
  - [x] Equivalent-basin projection uses certified signed permutations of axes. On DIRAC methane case 012,
    three half-turns permute the four hydrogens. The replay integrated one carbon and one hydrogen basin and
    projected the other three. It used 98,784 streams versus 117,600 on the earlier full-domain replay, with
    per-basin population and kinetic-form differences under \(2\times10^{-15}\) in their respective units.
    The HDF5 package records all three representative-to-target operations and passed validation.
  - [ ] Apply the full stabilizer to angular domains. Add a critical-point search over a fundamental domain with
    explicit fixed-set searches.
    The methane carbon basin has a four-operation sign-flip stabilizer. The exact pivot signs give a quarter
    sphere and the group forces all three dipole components to vanish. The first reduced-domain replay used
    38,024 streams overall. Its carbon population moved by \(8.06\times10^{-5}\) electrons relative to the
    full-angular-domain comparison at the requested \(5\times10^{-5}\) electron tolerance. The tighter
    replay used \(2.5\times10^{-5}\) electrons for the carbon sector and retained the requested tolerance on
    the hydrogen representative. The verified HDF5 used 43,512 streams versus 117,600 in the earlier
    full-domain replay. The maximum population difference was \(2.02\times10^{-5}\) electrons and raw closure
    was \(+5.50\times10^{-6}\) electrons. The two DIRAC archives now pin this build for new replays.
    For angular integration, use the stabilizer of the basin's launch center and moment origin. A finite
    stabilizer of order \(m\) gives a spherical Dirichlet cell of area \(4\pi/m\). Unfold scalars by \(m\)
    and unfold moments with the group average in their tensor representation. For critical points, search
    the interior and every boundary stratum, then verify the full gradient before expanding each orbit.
    Check the angular cell against \(1\), \(z^2\), and \((x^3-3xy^2)^2\) for a threefold rotation, which
    tests area and angular coverage independently.
  - [x] Uranyl projection case 019 exported a distinct WFX (`a59378c0…`). Its normalized field bytes and fresh
    critical-point data matched the verified case 016 exactly. Replay reused the basin rows and finished in
    46.88 s, compared with 4,444.31 s for the original full-domain replay. Each HDF5 package retains its own
    WFX digest. The 019 manifest also binds the source result, manifest and HDF5 hashes.
  - [ ] For moving or coupled states, certify the symmetry of each requested field and time slice or spacetime
    domain. Apply the correct polar, axial, and tensor transformations before projecting currents or traction.
- [x] Library jets (dev-1.8.0-jets 63acb56 from v1.7.1): orders 3-6 with the precision flag, icx deterministic (pragma
  and CMake flag), Wolfram refusal of negative orders; passed re-review 2026-12-05 (reviews/180-library-jets); MSVC,
  Windows icx, macOS and the slow C tests wait for the release runs
- [~] Library: critical-point sum documented as that of the region rho >= rho_floor, with a region-reporting call and flag
  (maintainer, 2026-12-05): dev-1.8.0-regions 6da36a2, awaiting review; its Wolfram binding is still to do
- [~] Library: noise-only atom and its surface neighbours reported unconverged: fix172-noise-atom ff787a3, in review
  queue (maintainer, 2026-12-05)
- [~] H2+ Dirac solver track 1: steps 1-2 passed review (911a8c1, 5b092c5); corrections f435a60 and step 3, static
  fields (38a58e5, 94400bb), awaiting review
  Interim 2026-12-05 (job's report; uncommitted, unreviewed; paper values read through a fetch model): fixed-nucleus
  Dirac H2+/Th2/U2 energies agree with literature to 5e-14..9e-13 (Th2 Fermi 8e-11, above Mironova, unexplained);
  c=inf to 1e-15; NR polarizability to 12 digits; Dirac g factor to 2e-9..6e-9. Not yet: spurious-state count, c^-2/c^-4
  slopes, finite protons, J0 derivative tests; E/B any direction not implemented (axial terms untested).
- [~] H2+ min-max identification (theory note rfwb work/h2pd-theory 07c3eb0): published theorem covers Z_A+Z_B <= 124
  without fields; derived bounds for Th2/U2 and boxed static fields; awaiting a mathematics review
- [x] Second-variation page published (a5c4e7e) after review
- [~] Dirac surfaces page (dev-site-dirac2 781b74b; publication approved once reviewed): the second variation of the Dirac
  action, surfaces selected by other action forms (prior art: qa-q021 section 8, JET_MAPPING C3, Zapata-Escobar and Maldonado)
- [▶] TlH and AuH surface-charge test (rfwb work/tlh-walls; maintainer 2026-12-05)
- [ ] Research paper on methodology: the H2+ Dirac solver, after its reviewed results; fulsome explanation of the first
  and second variations of its min-max principle (maintainer, confirmed)
- [x] Interactive toy web page published on both sites (1bbe183)
- [x] Lean gate B certificate for the toy's Gaussian sum (dev-1.8.0-lean a0c9318; independent review PASS 2026-12-05,
  reviews/180-lean-gateb-2026-12-05.md): exactly 11 critical points on all of R^3 for preset tetra, each within 1e-5,
  nondegenerate, types 4/5/2/0, standard axioms only; completeness only in the optional build (inputs watched,
  0aebac0). Not Lean statements: no symmetry (paper argument) and the seam (open). Headline 15 approved by the maintainer
  (hash 09f52458..., standard 1.2) and recorded in dev-1.8.0-lean 779f6df; its entry awaits the reviewer's check.
- [~] Toy walkthrough as a draft Wolfram Community notebook (built, evaluated, 80/80 checks against the C toy;
  independent review queued) (maintainer, 2026-12-05): self-contained pure Wolfram,
  evaluated, saved as build/notebooks/QTAIM_ToyLChem.nb; C-toy agreement checks separate (dev-1.8.0-nb, dev/toynb,
  pinned at toy 1f54a0e); AI-assistance disclosure per community.wolfram.com/guidelines; independent review, then the
  maintainer's review; the maintainer posts it (maintainer: "after independent review and my review")
- [ ] Screening of far basis functions in the evaluator (overhead on tiny systems accepted; AuH and Au2 later)
- [ ] H2+ L_chem toy with a dial per 1.8.0 term, plus a Gaussian-sum variant for a Lean certificate (branch
  dev-1.8.0-toy, dev/toylc; dials, not solved states; unequal masses from the start). Finished at b30cb62:
  every 1.8.0 dial except QED and cavity, offset and curved presets, quantum nuclei (Gamma_MC), Gaussian-sum variant;
  unreviewed apart from gate A. Maintainer ("default"): the flag bound with its 1e-250 underflow floor is accepted; the
  sharper figure is shown beside it labelled as an estimate that can be exceeded; the library keeps CODATA 2018 c
  (benchmarks pass each paper's value); the toy's nuclear distribution G N/Z stays.
  Phase 2 flows follow j/J0; where a toy state has a current source it is reported and no conservation is claimed

**Gate B, first surface:** a 3D toy with no symmetry and a seam, to a stated tolerance, identical across thread counts,
no thread idle except at the tail; parallel throughput at least 90% of what independent copies achieve on this machine
(about 8 times one thread within today's core limit).

### P4. H2+ in static fields (research code)
The new solver is written in C; the existing Python three-body code serves only as an independent check. Track 1
starts once 1.7.1's test run and re-check are over (independent until gate C).
- [ ] Track 1: Dirac electron with fixed nuclei; E and B in any direction; finite nuclei (DVR in prolate spheroidal
  coordinates)
- [ ] Track 2: nonrelativistic moving nuclei, the separation a coordinate from day one, infinite mass first. The
  research code `rfwb-h2/tools/research/nonbo3.py` already solves the field-free three-body problem (Python; its
  benchmarks not rerun for this plan)
- [ ] Define the state of a charged ion that can move: in a static E field its centre of mass accelerates and separates;
  in B it stays coupled to the internal motion
- [ ] J0 zero-flux boundary (default, leads to Bader); the Schwinger-derived boundary added once derived ("no surface
  selected" is an allowed outcome); results do not wait for it
- [ ] Partition the electron density conditioned on R, then the mass-weighted Gamma_MC (kept distinct from Gamma_e)
- [ ] Two frames once nuclei move, both reported: the mass-weighted Gamma_MC about the total centre of mass (the MC-QTAIM
  convention of Goli and Shahbazian, cited as its originators; foundations arXiv 2204.09604), and the electron density
  about the nuclear midpoint. Gate C does not depend on MC-QTAIM numbers
- [ ] Selector interface per lean S1-S6; every result names its selector

**Gate C, solver (reproductions of published numbers only):** fixed-nuclei four-component H2+ values reproduced and c to
infinity gives the nonrelativistic result; published three-body H2+ values reproduced with moving nuclei; energies in both to 1e-10 relative,
and at least one published density-sensitive quantity (such as a hyperfine or polarizability value) to 1e-6 or its
published precision; no spurious
states; small-component balance holds with B on. Then each static ledger term, shown three ways.

**After gate C, marked new:** relativity with moving nuclei order by order (as the precision theory of H2+ does), then,
if wanted, a joint relativistic three-body solve (needs a positive-energy projector, which the infinite-mass test cannot
check; nothing published found; a direct grid in a general field has six spatial coordinates plus spins).

### P5. Time-dependent classical fields
- [ ] Periodic drive first, weak fields, E and B at general angles; surfaces both ways

**Gate:** moving-surface balances close over the whole cycle.

### P6. The remaining Dirac-Maxwell terms
- [ ] Hyperfine (contact and dipolar; the electron's magnetic moment as measured), recoil, Breit and Gaunt
  electron-nucleus, rotational magnetism, nonlinear and magneto-optics
- [ ] Replace the library summit's NaN and uncited-coefficient rungs
- [ ] HD+ (stretch)

**Gate:** every Dirac-Maxwell ledger row shown three ways, with its null test and independent reference.

### QED layer (optional, after the gates; does not gate 1.8.0)
- [ ] Radiative QED and the cavity mode, as high as published results corroborate (H2+ theory reaches m alpha^8, the top
  orders from fixed nuclei or estimates: arXiv 2107.14497, 2506.22164, 2011.02779)
- [ ] Each atomic number names the highest order it includes; a term that enters only the energy says so

## Lean track (maintainer: "Lets get lean proofs in 1.8.0")
Proofs support the plan's boxes; they are not new gates and not part of libqtaim. Lean proves identities; that an input
meets the hypotheses, and that the C code implements them, stay "tested", and no number is labelled proved. A proof that
does not close goes to GAPS.md and the claim stays tested. Approvals lapse when a statement or its definitions change;
new definitions go beside old ones; toolchain pinned; the three listed axioms only (no sorry, no native_decide). New
statements are supporting; making one a headline, or adding a register hypothesis, is the maintainer's.

| Plan box | Already proved | New, at most one per phase |
|---|---|---|
| Critical set (gate B) | Certify.Certificate.sound (headline 12, spherical Gaussians); Poincare-Hopf (11); symmetric critical points and Hessians (TopologySymmetry) | Gaussian-sum 3D test beside the manufactured flow, dyadic parameters; build and check one certificate for a no-symmetry case with a seam early |
| Basins and closure | almost every point in a maximum's basin (9); basins disjoint and measurable (BasinsFlow) | none |
| Spheres (P1) | dominant cusp attracts (CuspsFlow) | a ball with the flow pointing inward is kept by it and lies in the basin |
| Responses, moving regions (P1, P2) | transport of a flow-carried set, volume form (BasinInt Reynolds); box images (OpenAtom); Dirac charge balance (1, approved) | parameter derivative of a region integral as fixed-region plus boundary-shift part |
| Symmetry projection (P3) | translated basins (BasinInt) | basins map under an isometry the flow commutes with; companion: a symmetry-fixed plane is invariant, not necessarily a separatrix |
| L(Omega) null test | K - G identity (8) | none |

All 15 headline statements are approved by the maintainer (14 committed: lean-proofs d87145a, dev-1.8.0 b21d834; the
census: dev-1.8.0-lean 779f6df, not pushed).

Lean job finished (dev-1.8.0-lean 901d871, check passed, unreviewed): spheres, symmetry and moving-region proofs; the
Dirac boundary analysis (lean/JET_MAPPING.md section 5: the first-order action alone selects no region, but not every
term vanishing on solutions leaves regions unconstrained); JetRows and the mapping (polymomenta do not remove the
ambiguity; the page's surface-speed formula has a counterexample). To bring to the maintainer after the independent review:
discussing the spin-corrected Dirac row beside J0, the wording of "no surface is selected", register entries for the
ambiguity restrictions, the virial dilation weight, and the page corrections (drafting already approved).
The proofs are on the local branch lean-proofs and on dev-1.8.0, not pushed.

## Term ledger

Every term is shown three ways: difference of two full integrations; fixed-region integral plus surface shift; coupling
scaled by powers of ten with a clean slope of the expected order down to physical strength.

| Term (library rung) | In the library today | Phase | What it does to the symmetry of clamped H2+ | Null test | Independent reference |
|---|---|---|---|---|---|
| Born-Oppenheimer base | model | P4 | D-infinity-h with time reversal | N_A = N_B = 1/2; L = 0 | separable spheroidal solution |
| Axial E (E_PAR) | model | P4 | inversion lost (C-infinity-v) | shift of N_A odd in F | independent finite-field and perturbation results |
| Transverse E (E_PERP) | no BCP values; no populations if both E | P4 | C2v; a general tilt leaves one mirror | N_A = N_B for a transverse field | perturbation theory |
| Static B (B_STATIC) | diamagnetic part without IQA | P4 | time reversal alone lost; mirrors survive only combined with it | N_A = N_B; gauge-origin independence | published H2+ in B |
| Periodic drive (E_OMEGA) | model | P5 | periodic time; space-time symmetries | cycle averages | independent propagation or Floquet |
| Adiabatic and three-body (MASS_DBOC, NUCLEI_3B) | NaN (DBOC; HD+ g/u mixing) | P4 | rotations and nuclear exchange (ortho/para); lost for HD+ | infinite mass recovers clamped | published three-body H2+, HD+ |
| Finite nuclear size (FINITE_SIZE) | model | P4 | none | radius to zero recovers point nuclei | leading contact formula |
| Dirac (DIRAC) | Breit-Pauli, perturbative | P4 | double group; Kramers pairs | c to infinity, slope c^-2 | published two-centre Dirac values |
| Dirac in B (DIRAC_B) | uncited coefficient | P4/P6 | as B | B to zero | published bound-electron g factors |
| Moments and hyperfine (MOMENTS) | contact and quadrupole in the summit model | P6 | nuclear spins; multiplets (Wigner-Eckart) | moments to zero, linear | published H2+ hyperfine; H atom limit |
| Rotational magnetism (ROT_MAG) | uncited coefficient | P6 | rotational multiplets | J = 0 | published values |
| Recoil; Breit, Gaunt electron-nucleus (DIRAC_NUC) | uncited coefficient | P6 | as Dirac | infinite mass | two-body pre-BO results |
| Nonlinear and magneto-optics (MIXED_OPT) | model | P5/P6 | set by field directions | parity-forbidden orders vanish | independent response calculation |
| Cavity (CAVITY) | model | QED layer | mode polarization, as a field | coupling squared slope | weak-coupling perturbation |
| QED (QED_LAMB) | alpha^3 contact term only, R <= 7 bohr | QED layer | none | order-by-order scaling | published H2+ and HD+ QED |

Symmetry entries are a starting list: each configuration's group is derived and tested when the step starts.

## 1.9.0: the H2 series, at least as good as anyone, then new
The released scope for 1.9.0 is the [H₂⁺/HD⁺ flagship pilot](FLAGSHIP_CUT.md).
The complete moving action and independent continuum channels are tracked
as [flagship-followup](FLAGSHIP_FOLLOWUP.md). The neutral series below is
the next scientific ladder. Each step reproduces a published number before
the next is attempted, and gives densities and QTAIM atoms.
- [ ] Reproduce published MC-QTAIM atoms at their level of theory (their muonic hydrogen molecules, PCCP 2014, doi
  10.1039/C3CP55162H), then show what the exact wavefunction changes
- [ ] Two particles: variational no-pair Dirac-Coulomb-Breit with a quantum nucleus (Ferenc and Matyus,
  arXiv 2301.13477); then H2+ from 1.8.0
- [ ] H2 step 1: all four quantum, nonrelativistic
- [ ] Wave 4 scope addition: extend the all-quantum H2 calculation to H2, HD, D2, HT, DT, and T2, retaining two electrons and quantum nuclei throughout. Save electron–electron, electron–nucleus, and nucleus–nucleus pair RDMs, their contractions, and the full species-resolved four-particle joint density. This is not an electronic 4-RDM: H2 has only two electrons. Its all-particle equal-time density has 12 spatial coordinates (13 dimensions with one shared time); keep that topology distinct from 3D marginal QTAIM. Apply each isotope's nuclear spin, statistics, and exchange constraints. The H4^3+ Td project stays in Wave 5.
- [ ] H2 step 2: variational no-pair Dirac-Coulomb-Breit, protons fixed (Jeszenszki and Matyus, arXiv 2211.14180,
  2110.06647)
- [ ] H2 step 3: relativistic corrections matched order by order, then (QED layer) the QED ones, all four quantum (Puchalski, Komasa, Czachorowski, Pachucki,
  arXiv 1812.02980). Their roughly 1 MHz total also uses two higher orders computed with fixed nuclei, the highest one
  estimated; **for this benchmark they are included**
- [ ] H2 step 4 (new, may fail): variational relativity with all four particles quantum (4^4 = 256 spinor components)

## Wave 6: Scaling

Extend the AIM viewer and analysis from H₂⁺ to proteins. Use the same density inputs and result format across the benchmark ladder of H₂⁺, a water cluster, a capped peptide, and crambin. Retain the state or density model, analysis scope, units, and convergence reports with the viewer data. [Lengyel graphics and spacetime atlas](DIRAC_MAXWELL_ROADMAP.md#lengyel-graphics-and-spacetime-atlas-for-the-molecular-ions)

- [ ] Build a protein view that opens from chain to residue to atom. Display computed critical points and bond paths over the structure. Load density cuts, basin surfaces, and atomic properties for a selected region. Group atomic basin populations and other additive properties by residue so each aggregate can be traced back to the atoms.
- [ ] Run the capped peptide through libqtaim, Multiwfn, and critic2 with the same wavefunction. Compare critical-point locations and classifications, bond-path endpoints, and individual basin populations. Record refinement results, missing or unresolved topology, and raw population closure.
- [ ] Use crambin for the first whole-protein benchmark. Measure import, field evaluation, topology search, basin integration, and viewer load time and peak memory. Show a buried water and its AIM contacts to surrounding residues, with point values and converged basin properties where available. Document the chosen geometry, protonation, hydration, and density model. [All-electron crambin DFT study](https://doi.org/10.1039/C5SC03447G) · [Experimental crambin density study](https://pmc.ncbi.nlm.nih.gov/articles/PMC16211/)
- [ ] Carry the spacetime viewer from the H₂⁺/HD⁺ benchmark to a selected active-site event when a time-dependent model supplies the needed fields. Display the moving boundary, cap changes, particle flux, and stress where computed. Record the modeled region and its environment alongside the replay.

## Wave 7: The Monograph

Tell **the story of \(G_{\rm AIM}\)** from the state and the modeled
terms of \(\mathcal L_{\rm chem}\) to the geometry and balances of open
subsystems. For each worked system, evaluate the relevant local fields,
find their critical points, paths, and zero-flux surfaces, then integrate
what resides in a subsystem and what crosses its boundary. Follow the
same subsystem into spacetime by tracking its worldtube, its two time
caps, and the flux relative to its moving surface. Keep the condition
that selects the boundary distinct from the balance law for transport
across it.

Write the AIM monograph exclusively in **real geometric algebra**. Use the
Hestenes–Doran–Lasenby formulation for the physics and Lengyel's East Coast
projective conventions for the geometry and figures. Represent quantum phase
as a real algebraic action. Express stress and other operators with their
full action on vectors and oriented faces. Use ECG expansions for the state
and its illustrations where validated, with the same computed object carried
into paper, screen, video, and volumetric views. [Geometric-algebra program](AIM_GRAPHICS_MAP.md#real-algebra-from-state-to-atlas) · [Object-to-medium mapping](AIM_GRAPHICS_MAP.md#one-aim-object-across-media)

Use the H₂⁺ → HD⁺ flagship as the first worked comparison. Develop the
variations, open-subsystem balances, spacetime geometry, and physical checks
from the action in this notation. Show the intermediate calculus steps.
Keep the dyadic and other independent benchmark calculations in the research
and verification records. [Central AIM question](DIRAC_MAXWELL_ROADMAP.md#the-central-aim-question) · [Flagship roadmap](DIRAC_MAXWELL_ROADMAP.md#critical-path-to-the-flagship)

Use static H₂⁺ polarization to introduce the moving-boundary calculation.
Draw the reference and perturbed interatomic surfaces on a common density
slice, separate the population change on the reference basin from the
population swept by the perturbed surface, and give the cubic response
its own scale. Use the Dalton LiH example to show how a field-free graph
and an exported linear-response density become a spatial figure. A cubic
response tensor supplies a distinct observable. For later chapters, carry
molecular graphs, oriented surface patches, fluxes, and sources across
paper, browser, and animation using the same geometry and field data.
Label the model, field sector, projection, and available validation on
each figure.

### The bulk theory and the AIM partition

Begin with the bulk algebra \(G_0\), the Hamiltonian, the state, and the
spatial fields. With a specified selector, those fields determine the
basins. In the sharp electronic partition, the same fermion algebra
factors over the basins by a graded tensor product, and each atomic
state is the restriction of the molecular state to its basin algebra.
Use \(G_{\rm AIM}=G_0\boxplus\Delta G_{\rm AIM}\) to denote the bulk theory
with the basin partition and its oriented boundary data. Explain what
\(\boxplus\) records before assigning it any algebraic properties.

Prove the boundary equivalence first at fixed geometry. For a smooth
four-dimensional worldtube \(W\), give its lateral surface and both time caps their
induced orientations. Write the regional action as
\(S_W[\ell,b]=\int_W\ell-\int_{\partial W}b\), with bulk form \(\ell\)
and boundary form \(b\). Write \(i\) for boundary inclusion. Under
\((\ell,b)\mapsto(\ell+d\alpha,b+i^*\alpha)\), Stokes gives
\(\int_W d\alpha=\int_{\partial W}i^*\alpha\), so the paired action agrees.
Use the relative differential \(D(\alpha,\beta)=(d\alpha,i^*\alpha-d\beta)\)
to state precisely which changes of representatives are identified.
Across a shared interatomic face, the same trace enters the two basin
integrals with opposite orientations and cancels upon assembly. Keep
exterior faces and time caps explicit. Use the bulk and boundary forms
as dual descriptions of the directed multivector integrals.
[Relative variational formulation](https://doi.org/10.1103/PhysRevD.103.025011)

Apply the argument to the action boundary terms and specify separately
what equivalence is admissible for current and stress. State the basin
selector and the variation class before discussing stationarity. A
cancellation on assembly follows from orientation. Stationarity under
surface motion requires the first variation of the chosen regional action.

### Variational Mechanics

Develop the static ground-state stress principle from Rayleigh–Ritz in
real geometric algebra. Fix a lower-bounded Hamiltonian \(\hat H_0\) and
its admissible normalized states. Specify a static symmetric tensor source
\(h\) and its coupling to the stress operator \(\hat T\), written as an
operator-valued action on a vector. For a trial state \(\Psi\), let
\(\tau_\Psi(v)=\langle\hat T(v)\rangle_\Psi\). The signed source work is
\(\langle h,\tau\rangle=\int\sum_a h(e_a)\cdot\tau(e_a)\,dV\), using any
local spatial orthonormal frame \(\{e_a\}\). For an affine coupling and
sources that preserve the lower bound, define
\[
 F[\tau]=\inf_{\|\Psi\|=1,\,\tau_\Psi=\tau}\langle\hat H_0\rangle_\Psi,
 \qquad
 E_0[h]=\inf_\tau\{F[\tau]+\langle h,\tau\rangle\}.
\]
Group the Rayleigh–Ritz trials by their stress. Each group has the same
source work, so its inner infimum acts on \(\langle\hat H_0\rangle_\Psi\)
alone. At zero source, a ground state, when it exists, supplies a minimizing
stress. A practical stress formulation requires a characterization of the
realizable stresses and an evaluable \(F\). Present the moving-subsystem
action separately, with its two time caps and lateral surface variation.
[Density constrained-search precedent](https://arxiv.org/abs/1506.07740) · [Moving-surface action](DIRAC_MAXWELL_ROADMAP.md#action-variation-with-a-moving-wall)

Test what this minimum can determine on the AIM surface. For displacement
\(u\), define \(L_u(v)=(v\cdot\nabla)u\) and the strain
\(\varepsilon(u)=(L_u+L_u^\dagger)/2\). For a smooth symmetric stress
improvement \(D\), the product rule gives
\(\nabla\cdot[D(u)]=(\operatorname{div}D)\cdot u+
\sum_a D(e_a)\cdot\varepsilon(u)(e_a)\). Integrate the divergence and
retain the boundary term,
\[
 \int_\Omega\!\sum_a D(e_a)\cdot\varepsilon(u)(e_a)\,dV
 =\int_{\partial\Omega}u\cdot D(n)\,dS
  -\int_\Omega u\cdot\operatorname{div}D\,dV .
\]
For \(\operatorname{div}D=0\), the volume term vanishes. The two surface
terms on a shared IAS cancel for a smooth common displacement and a
common stress improvement because the outward normals are opposite.
Use the H₂⁺ reflection plane as a control. On curved HD⁺, compare the
predicted energy response under both conventions for a specified interface
or spatial-curvature coupling. Retain the boundary and support terms of
that coupling in the variation. [Quantum stress and metric coupling](https://arxiv.org/abs/cond-mat/0112041) · [Flagship shear test](DIRAC_MAXWELL_ROADMAP.md#a-sharper-test-for-aim-shear)

### Curvature and kinetic shear on an AIM surface

The flagship's [sharper shear test](DIRAC_MAXWELL_ROADMAP.md#a-sharper-test-for-aim-shear) asks whether a physical coupling or deformation can distinguish the local stress conventions on the HD⁺ surface.

Bader obtains the force per unit area on an AIM surface element by applying
the quantum stress to its outward normal. Chapter 8 then integrates that
surface force in the atomic Ehrenfest law. Goli and Shahbazian extended the
regional force laws to two-component QTAIM and evaluated nuclear stress in
a model with quantum nuclei. [Bader 1990, Eqs. (8.173)–(8.175)](../rfwb/bibliography/ReferenceSlices/Bader_1990/bader_aim_ch08b_atomic_variation_virial.txt#L861) · [Goli and Shahbazian 2013](https://doi.org/10.1007/s00214-013-1362-8)

For a declared stress convention, the traction \(\mathbf t=T(n)\) on one
oriented face has a normal part \(\mathbf t_\perp=(\mathbf t\cdot n)n\)
and a shear part \(\mathbf t_\parallel=P_\Sigma\mathbf t\). Both describe
momentum transmitted across that face. The split specifies the direction
of the transmitted momentum. The zero-flux condition on the selector
provides the surface geometry used in both calculations.

Use this as a worked example of how the real \(\mathcal G_{\rm chem}\)
formulation can reduce a specific observable while retaining the stress
operator's full action. Let \(n\) be the outward unit normal of a smooth
spatial AIM surface \(\Sigma\), let \(P_\Sigma v=v-(v\cdot n)n\), and
write \(S(a)=(a\cdot\nabla)n\) for tangent \(a\). This convention gives
positive principal curvatures for an outward sphere. For a real \(C^2\)
selector \(f\), define \(H_f(v)=(v\cdot\nabla)\nabla f\). Along a surface
with \(n\cdot\nabla f=0\), tangential differentiation gives
\[
 0=(a\cdot\nabla)(n\cdot\nabla f)
  =S(a)\cdot\nabla_\Sigma f+a\cdot H_f(n).
\]
The tangent symmetry of \(S\) and the symmetry of \(H_f\) give
\(P_\Sigma H_f(n)=-S(\nabla_\Sigma f)\). In \(\mathcal G_{3,0,0}\),
the turning bivector is \(B(a)=S(a)\wedge n\). Differentiating \(n^2=1\)
gives \(S(a)\cdot n=0\), so \(B(a)=S(a)n\), \(B(a)n=S(a)\), and
\(nB(a)=-S(a)\). Hence \(S(a)=\tfrac12[B(a),n]\).
[Shape-variation derivation](DIRAC_MAXWELL_ROADMAP.md#second-shape-variation-with-a-trial-dependent-selector) · [Hestenes on shape in geometric calculus](https://davidhestenes.net/geocalc/pdf/Shape%20in%20GC-2012.pdf)

For a smooth, real, nodeless one-electron Schrödinger orbital with
\(\rho=\psi^2\), the outward kinetic momentum-flux convention gives the
linear action
\[
 \Pi(v)=\frac{\hbar^2}{m}\nabla\psi\,(\nabla\psi\cdot v)
         -\frac{\hbar^2}{4m}H_\rho(v).
\]
Since \(0=\partial_n\rho=2\psi\partial_n\psi\) on the selected surface,
\(\partial_n\psi=0\) and
\(P_\Sigma\Pi(n)=\hbar^2 S(\nabla_\Sigma\rho)/(4m)\). The flat stationary
H₂⁺ exchange plane has zero shear for this stress. Its normal traction
still uses \(n\cdot H_\rho(n)\). Keep the stress convention and outward
orientation fixed in every comparison. [Ichikawa et al., Eq. (1), with the outward flux sign](https://arxiv.org/pdf/1006.1264#page=2)

For HD⁺ with the nonrelativistic mass-weighted field
\(\Gamma_{\rm MC}=\sum_s(m_e/m_s)\rho_s^{(1)}\), the density-Hessian
part of the species kinetic flux has tangential traction
\(\hbar^2 S(\nabla_\Sigma\Gamma_{\rm MC})/(4m_e)\) on a smooth zero-flux
surface of that field. The species derivative-product terms require the
state and can supply additional shear. Lead the H₂⁺ → HD⁺ comparison with
the curvature relation. Check it against direct contraction on a curved
one-electron control, then report the Hessian and derivative-product
contributions separately on HD⁺. Establish where the smooth calculation
applies and treat any cusp or element interface in its appropriate limit.
The example uses the stated nonrelativistic flux. A Dirac–Maxwell extension
requires its own derivation.

The exact control uses a stationary spherical section with
\(\rho=3+z(3-r^2)/14\) near the unit sphere. At \((1,0,0)\), the
outward shear is \(\mathbf e_z/28\) in units \(\hbar^2/m=1\). The direct
orbital contraction gives the same vector and reverses sign with the normal.
An independent flat fixture has zero shear and finite axial traction.
[Exact flat and curved checks](build/flagship-moving-atom/directed-plane/monograph-shear-controls.json)

## Wave 8: Balanced Equations

### Transferability across chemical environments

**How does an AIM atom change when it is moved to a similar chemical environment?** Transport a reference atom's density
and basin into the target frame by rigid alignment. Use that transported atom as the baseline and learn the difference
from a direct target calculation. Describe the change in environment using neighbor geometry, the local electric field
and its gradient, and the charge state of the system. Respect rotational and permutation symmetry in the representation.

With both fields in the same frame, the basin population change separates into density deformation on the transported
basin \(\widetilde\Omega_S\) and the subsequent change to the target basin \(\Omega_T\).
\[
N_T-N_S =
\int_{\widetilde\Omega_S}(\rho_T-\widetilde\rho_S)\,d^3r
+\int_{\Omega_T\setminus\widetilde\Omega_S}\rho_T\,d^3r
-\int_{\widetilde\Omega_S\setminus\Omega_T}\rho_T\,d^3r.
\]
Use these terms as separate reference targets. Record the accompanying changes in IQA intra-atomic and interatomic
energies. For the density model, recompute the zero-flux surface from the corrected density and compare it with the
reference surface.

- [ ] Compare rigid multipole transfer, an environment-dependent multipole correction, and a density correction with a
  recomputed AIM surface. Hold out entire chemical environments. Compare basin-population and IQA-energy errors where
  the methods provide common outputs, and compare reconstructed surface geometry with the direct target calculation.
  Use the same held-out environments for all three.
- [ ] Fit a symmetry-aware Gaussian process as the first residual model. Calibrate its uncertainty on held-out
  environments and request a fresh electronic-structure calculation when the target lies outside the validated range.
  For systems with appreciable long-range charge transfer, test a coupled charge response that preserves the total
  electron number while allowing atomic populations to change.

[FFLUX atomic energies and multipoles](https://doi.org/10.1021/acs.jctc.2c00731) · [IQA transfer between systems](https://doi.org/10.1002/jcc.70523) · [Δ-machine learning](https://doi.org/10.1021/acs.jctc.5b00099) · [Symmetry-adapted density learning](https://arxiv.org/abs/1809.05349) · [Learned charge equilibration](https://doi.org/10.1038/s41467-020-20427-2)

### Transferability through isotope exchange

**Can AIM observables tell when atoms have changed molecular partners?**
Use the isolated bimolecular exchange
\[
  \mathrm{H}_2+\mathrm{D}_2\longrightarrow 2\,\mathrm{HD}.
\]
This neutral reaction conserves two protons, two deuterons, and four electrons
while changing the molecular pairing. At matched clamped geometries, all four
nuclear charges are \(+1\), so isotope relabeling leaves the Born–Oppenheimer
electronic density and its AIM partition invariant. Use this as the electronic
control. Put the isotope dependence into the nuclear dynamics and then test
the joint electron–nuclear state for effects beyond that control.
[Full-dimensional reactive H₄ surface](https://doi.org/10.1021/acs.jctc.3c01379)

- [ ] After the neutral H₂/HD/D₂ references, use the state-resolved
  \(\mathrm H+\mathrm D_2\to\mathrm{HD}+\mathrm D\) scattering benchmark
  as the intermediate exchange test. Specify the prepared rotational and
  vibrational states and the collision energy for each comparison.
  [State-to-state scattering benchmark](https://doi.org/10.1063/1.476060)
- [ ] For the four-center reaction, follow electron sharing between AIM
  basins using pair delocalization indices. Group H–H, D–D, and H–D
  contributions so exchange of identical nuclei leaves the observables
  invariant. For the joint state, record the signed relative electron,
  proton, and deuteron fluxes through the moving AIM surfaces and replay
  the species balances.
- [ ] Freeze two predictions before running held-out collision energies or
  initial rovibrational states. Compare instantaneous AIM observables with
  the same observables plus the history of relative surface flux. Judge
  both against independent outgoing \(2\,\mathrm{HD}\) channel projection.
  Include encounters that return to the reactant channel after transient
  H–D sharing. Keep direct exchange, atom-mediated exchange, and open
  breakup channels distinct when interpreting the yield.
  [Direct-exchange experimental limits](https://doi.org/10.1063/1.439001)

## Wave 9: GPU

Put OpenCL behind the existing batch evaluator first. Keep the wavefunction,
orbital occupations and reusable basis data resident across batches. Use the
same WFN/WFX ingestion and requested-output contract as the C evaluator,
including effective-core density terms and kinetic quantities when requested.
Select the device and precision by its capabilities and the requested
observable. Preserve the CPU reference for validation and small batches.
[Density and AO jets](src/QTAIM.c#L1202) · [Batch contract](src/QTAIM.c#L1379)

### Measured case and hardware

The LiH WFN probe evaluates density and analytic gradient at one million
Cartesian points, including both nuclei. The warm medians include coordinate
transfer, dispatch, and output retrieval. The server was running research
jobs. CPU references differ across hosts, so compare each device to its
paired baseline. [Probe and raw reports](build/gpu-quick-test/README.md)

| Host and precision | CPU | OpenCL | Metal |
| --- | ---: | ---: | ---: |
| Server RTX 3060, FP64 | 97.3 ms matched C | 22.0 ms | — |
| Server Intel UHD 770, FP32 | 97.3 ms FP64 matched C | 10.7 ms | — |
| Intel NUC, FP64 | 251.2 ms matched C | 44.1 ms | — |
| M1 Max, FP32 | 35.0 ms FP64 matched C | 7.2 ms | 10.0 ms |
| M2 mini, FP32 | 39.8 ms FP64 matched C | 8.4 ms | 7.4 ms |

On the RTX 3060, that is about 4.4× against the matched 32-thread kernel.
The maximum absolute differences are \(3.55\times10^{-15}\) in density
and \(1.42\times10^{-14}\) in a gradient component. The Intel NUC's
gradient difference is also \(1.42\times10^{-14}\). On the M1 Max and
M2 mini the CPU is faster at 4,096 points. The Apple GPU gradient
differences reach about \(10^{-5}\) in the million-point test. Use FP32
for viewer fields and test it as a preliminary sampler if the CPU verifies
candidate features. Require measured FP64 accuracy for numerical basins,
currents, and stress. Query FP64 support on the active driver. OpenCL is
deprecated on macOS, where Metal is the maintained native route. Keep the
same fixtures and precision tests for both Apple backends.
[FP64 in the OpenCL C specification](https://registry.khronos.org/OpenCL/specs/unified/html/OpenCL_C.html)
· [Apple OpenCL guidance](https://developer.apple.com/opencl/)

### Four-component uranyl probe (2026-12-10)

DIRAC case 016 uses the archived four-component Dirac–Coulomb WFX `10d24069b…`. The evaluator contracts
1,835 Cartesian primitives into 358 real channels to obtain \(J_e^0 = \rho_L + \rho_S\) and its analytic gradient.
The RTX 3060 reuses primitive values and gradients within 1,024-point tiles and contracts the nonzero orbital
coefficients in FP64. OpenCL times are warm medians of five calls and include coordinate upload, completion,
and output readback. The native C timings used the 32-thread evaluator at low scheduling priority while the
separate 32-worker uranyl basin integration was active.

| Points | RTX 3060 OpenCL FP64 | Native C during integration |
| ---: | ---: | ---: |
| 4,096 | 229 ms | 1.85 s |
| 16,384 | 914 ms | 3.32 s |

At 16,384 points, the largest absolute density difference was \(2.79\times10^{-9}\ e/a_0^3\). The largest
relative density difference above \(6.26\times10^{-6}\ e/a_0^3\) was \(2.72\times10^{-15}\). The largest absolute
gradient-component difference was \(5.72\times10^{-6}\ e/a_0^4\). These measurements cover point evaluation.
To decide where to use OpenCL, compare against the optimized CPU with matched scheduling and the same point
batches, screening, and refinement tolerances. Measure transfers, setup, ownership, and adaptive integration
through to the same per-basin accuracy. Include the single-point and small-batch calls that can dominate a
trajectory.
[OpenCL report](build/gpu-quick-test/uranyl/benchmark.json) · [Native C report](build/gpu-quick-test/uranyl/cpu-report.json)
· [Density slice](build/gpu-quick-test/uranyl/uranyl-density-preview.png)

### Code assessment and experiment order

| Priority | Code and potential benefit | First comparison |
| --- | --- | --- |
| 1 | **Batched WFN/WFX orbital and density jets.** Each point reads the same immutable wavefunction. Fuse primitive evaluation and occupied-orbital contractions on small molecules. Tile point and AO blocks for large contractions. Specialize by requested derivative order and preserve EDF terms. The LiH result already demonstrates speedup for this shape. | Run LiH, a WFX with EDF terms, and a larger water cluster at identical point lists. Compare \(\rho\), gradient, Hessian, \(G\), \(K\), and these fields in near-nuclear, stationary, and tail regions. [C contraction](src/QTAIM.c#L1242) |
| 2 | **Fixed-node AIM quadrature and spacetime spinor contractions.** Cache static spinor jets at the fixed floor nodes across time. Tile the moving cap and cylindrical nodes after tracing each surface. Offload the spinor and current contractions in large FP64 batches and return ordered per-panel contributions. The present adaptive surface tracer repeatedly requests individual points. Build and time the CPU node cache and batch layer first. | Replay the H₂⁺/HD⁺ caps, current, sweep, and source terms a term at a time. Then measure GPU time from the same cached node list, including upload and reduction. [Joint native evaluator](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/dirac_joint_wall.c) · [Moving patch](DIRAC_MAXWELL_ROADMAP.md#moving-aim-balance-from-those-joint-states) |
| 3 | **Electrostatic field batches and large IQA contractions.** The zero-ODE callers already form full quadrature-point batches. Upload compact Hermite center and pair data once. Specialize electric-field-only calls before comparing to OpenCL. Keep per-basin contributions visible through the reduction. | Match \(\mathbf E\), integrated fluxes, and per-atom IQA terms at the same nodes. Measure scaling with both point count and pair-data footprint. [Maxwell batch](src/QTAIM.c#L1581) · [IQA quadrature callers](src/qtaim_zero_ode.c#L647) |
| Later | **Direct Fock builds and ECG pair tiles.** Group screened, symmetry-unique shell quartets by angular momentum and accumulate directly into blocked J/K outputs. For ECGs, batch existing projected pair-density evaluations and test small SPD factorizations separately from contraction. Reuse symmetry-projected pairs. | Compare to native McMurchie–Davidson, libcint/libint2, and the CPU ECG reference at the same precision and screening. Time the full SCF or ECG observable, including the retained-pair selection and reductions. [ERI shell entry](src/qtaim_ints_md.c#L789) · [ECG projections](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/ecg_com_density.py#L83) |

Budget temporary memory by tile. A fully materialized FP64 AO jet array
would use 80 GB for one million points, 1,000 AOs, and ten jet components.
Keep a small reusable buffer and read back the requested field components
or ordered quadrature contributions. This applies on the 12 GB RTX 3060
and on the 8 GB M2 mini, where GPU allocations share system memory.

Keep adaptive topology, root refinement, certification, and the small joint
Cayley solve on the CPU initially. An adaptive point frontier can use the
batch evaluator when enough independent points are ready. The flagship's
radial-block solver already replaces the propagation bottleneck with
nearest-neighbor elimination. Its remaining high-work phase is sampling and
integrating the moving surface, where a fixed-node batch has a measurable
target. [Radial solver](../rfwb-spacetime-basin-balance/tools/research/spacetime_basin_balance/diatomic_dirac_mode_replay.py#L121)

- [ ] Measure cold setup, transfers, steady-state throughput, peak memory,
  and end-to-end time against optimized C using the available processors.
  Determine the batch crossover on each host and report the fallback rate.
- [ ] Check raw per-basin and per-face terms with stable ordered reduction.
  Keep interval certification and cancellation-sensitive checks on the
  independent CPU path. Measure the accepted per-observable error before
  enabling accelerator dispatch in scientific runs.
- [ ] Reuse the tested device buffers and batched ABI across molecular,
  periodic, and viewer point sampling as each fixture passes.

## Open questions, in order (maintainer: "Default", 2026-12-05)
1. Gate A is judged on density-built atomic changes; how hyperfine shares split between atoms waits for P6.
2. Which field to partition once nuclei move: the toy computes both candidates; decided in P4.
3. The Schwinger boundary: taken up by the Lean job after its three proofs; blocks nothing.
4. QED's effect on the density: after gate C.

## Mapping document: Schwinger-Bader in rho and the jet (polymomentum) form
Written by the Lean job after its Schwinger boundary analysis, then independently reviewed. Term by term, each line
marked proved, derived or proposed. "Jet approach" means the polymomentum Gamma world-tube formulation of the horizon
articles. Order: reproduce Bader exactly for a stationary Schroedinger atom (Lean where it closes), then time dependence,
then Dirac. Test, do not assume, that polymomenta remove the boundary ambiguity. Where the two rules choose different
surfaces report both; J0 stays the default unless the maintainer approves a change. Geometric-algebra and tensor forms
side by side.

lean/JET_MAPPING.md on dev-1.8.0-lean, reviewed (reviews/180-lean-words-2026-12-05.md): section 3 test holds; text
changes re-reviewed PASS (24cc8a7); section 8 confirmed; page corrections being drafted (dev-site-horizons),
publishing waits for the maintainer's OK. Open choices for the maintainer
after it: spin-corrected Dirac row beside J0; which linear part an added density is asked to equal; register entries
for the ambiguity restrictions; the virial dilation weight. Once the independent review confirms it, draft corrections to
the two horizon pages it does not support; publishing them waits for the maintainer's OK (maintainer: "default").

## Higher derivatives (maintainer, 2026-12-05)
Analytic jets to fourth, fifth and sixth order: first in the toy (its generator), then in the library on a 1.8.0 branch as
qtaim_eval_ao_jet with deriv_order up to 6 (today 0 to 2; additive, component order defined in CONVENTIONS.md), checked
against independent finite differences, with the rounding loss at tight cores measured. Report the accuracy honestly
and flag points that lose more than half their digits; use higher precision only if the integrator needs it there. If it is
needed: our own double-double in C (MIT, error-free transforms with fma, built without fast-math) in the library;
arbitrary precision (mpmath, or MPFR/Arb ball arithmetic) only in research code as an independent reference.
Ships in libqtaim 1.8.0 after independent review. The flag is set by the guaranteed first-order bound, with the
sharper estimate reported beside it (maintainer, 2026-12-05). The same branch fixes CONVENTIONS section 3 (B in
hbar/(|e| a0^2) with pi = -i grad + A in those units, as the code computes) and Principle 2's derivative orders. The library extension starts from a branch off the 1.7.1 release
commit; the 1.8.0 branches are then rebased onto the tag (main owns integration).

## Analytic jets document (the other "jets": density derivatives)
How we compute the density and its derivatives analytically: basis-function jets (Gaussians, smoothed Slaters), the
density, gradient, Hessian, third derivatives, G and K by the product rule, the log density used in ascents, the
four-component toy (small component from kinetic balance, J0, j, time derivatives, gauge phases), screening and cost,
what each derivative feeds (ascents, surface curvature, surface integrals), and the checks against independent finite
differences. Library: src/QTAIM.c (qtaim_eval_ao_jet, qtaim_eval_density_batch); toy: dev/toylc. Written by the toy
job after its current dial, then independently reviewed.

## Ideas waiting for gate A
New 1.8.0 additions go here, not into the plan, until gate A passes (maintainer, 2026-12-05).
- Causal / generalized-Langevin QTAIM (Mori-Zwanzig on basin population and surface flux): test whether it predicts
  H2+/HD+ fragmentation under isotope and field changes better than energy, dipole and flux baselines; see
  CAUSAL_QTAIM_BRIEF_AUDIT.md and OPEN_ATOM_MORI_ZWANZIG_HANDOFF.md (surface current vs commutator mismatch first)

## GPU trial: local Lean prover (maintainer approved, 2026-12-05)
Goedel-Prover-V2-8B (Apache-2.0; mradermacher Q4_K_M copy, sha256 checked) on the RTX 3060 through a private Ollama.
About 20 lemmas the project already proves, proof bodies stripped, statements untouched; compared with Lean's own
automatic tactics in the same time. Kept only if it proves some they cannot. Model output is compiled sandboxed, without
network; nothing enters the project without Check.lean.
Result (stopped by the maintainer, 2026-12-05, halfway through the sample): easy control statements 5/5 by the model
(automation 2/5). Project lemmas: model 0 of 10 tried (and 0 of 3 pilot); automation 0 of those same 10, 1 of all 20.
Not kept.

## Outreach
After gate C, main drafts an email to Goli and Shahbazian with the H2+ results; the maintainer sends it.

## Independent review queue (standing 1.8.0 reviewer)
1. Gate A reference, re-derived by a third method. 2. dev/hp/hp2d.c at 0a46166. 3. The words of the new Lean statements.
Until reviewed, the reference and the new proofs show as [~].

## Needs the maintainer
Nothing now.

## Parked or superseded

- Superseded as the next work: the order in DIRAC_MAXWELL_ROADMAP.md (spinor merge, currents in the library, projector
  question) and the ladder-page plan; H2+ rungs are redone on the new solver, and the ladder notice stays until then.
- Parked, not dropped: au4-spinor review; the causal full-L_chem dissociation study (FIELD_RESPONSE_HANDOFF.md);
  proof-based symmetry for outside wavefunctions (2a14ecc); NVIDIA (watch; precision limits it); LiH, AuH, Au2 after
  1.8.0.
