# Site and library backlog (maintainer request of 2026-12-04)

Standing orders: static diagrams carrying mathematics are rendered with LuaLaTeX/TikZ (maintainer, 2026-12-04);
commit and publish incrementally; no broken code; adaptive integration over fixed step; molecular
graphs and diagrams on pages; show steps; connect every page to QTAIM and L_chem; comport with CONVENTIONS.md.
A page is published only after independent review (AGENTS.md). Status: [ ] open, [~] in progress, [x] published.

## A. Corrections to live pages and code (first)
- [~] zero-ODE basin routine: fixed in c35c7c9 (library); water page text being revised; then review
- [ ] ray IQA tail hole (compute_iqa=1, about 1.2 Eh on H2O); CP2K bridge uses it
- [ ] summit routine qtaim_h2p_lchem_max: reported wrong atomic surface and closure imposed in code; summit pages
- [ ] scalar ray integrator takes only the first surface crossing (LiH H basin)
- [~] AIMPAC spelling (wfx-standard, CONVENTIONS.md)
- [ ] CP2K: sync (584b6c14c5, local), full relink and regression; trajectory with movies, time-dependent QTAIM

## B. Site-wide
- [ ] title case on all titles; nav "IQA" -> "Atoms"; drop "followed by the organized roadmap to L_chem"
- [ ] define L_chem on home page: the chemical Lagrangian, the equations that govern how chemistry works
- [ ] complete "Reading order across the spine" sections
- [ ] new sections: SE (StackExchange-style answers, published on this site only) and Gallery (molecular graphs)
- [ ] add diagrams to pages with few or none

## C. Pages in progress
- [~] qa-h2o-lcao-zero-ode (two mirror-plane graphs in 3D); research-bader-keith (worked examples): review
- [~] qa-alkane-methyls: rerun with all crossings done; regenerate, re-review
- [ ] research-ga-graphics-reconstruction: awaiting review (another session's edit)

## D. New and incomplete articles
Q&A: [ ] Is the stress tensor on an interatomic surface meaningful? (requested 2026-12-04; after the audit)
  Force density fixes only div sigma; show sigma + c(grad grad rho - I lap rho): pointwise traction and eigenvalues
  change, net atomic force unchanged, virial unchanged on zero-flux atoms (tr = -2 lap rho; show steps); not every
  divergence-free addition covered; which stress (kinetic/Ehrenfest vs two-body or Maxwell); basis-set force theorem;
  sigma.n = 0 surfaces and nonsingular stress; molecular graphs with traction maps computed and checked.
Q&A: [ ] Relativistic quantum mechanics in light versus heavy molecules, contrasted (requested 2026-12-04; after the
  audit): sizes of scalar, spin-orbit, picture-change, Breit/Gaunt and QED effects; computed pairs (H2 vs Au2,
  H2O vs a heavy analogue, Xe/Rn/Og fluorides); what changes in rho, the graph, atomic properties and surfaces.
Q&A: [ ] Which commonly used electronic-structure techniques violate QTAIM? (requested 2026-12-04; after the audit)
  Separate geometry (holds for any smooth density) from theorems and from the density itself; computed example per row:
  ECP/pseudopotential vs all-electron on a heavy atom, PAW, semiempirical, 2c picture change, Gaussian tails, ONIOM,
  Kohn-Sham kinetic energy and virial atoms, MP2/CC relaxed vs unrelaxed, EOM-CC, incomplete basis, broken symmetry
  (Au4), non-BO, 4c, currents. Rival atom partitions out of scope.
Q&A: [ ] Electron Localization Function; [~] Why do bonds form (Feynman, Slater, Ruedenberg vs virial);
[~] What is a functional group; [ ] HD+ equal atoms under BO, unequal without
Essays: [ ] Approaches outside orthodox QTAIM: why attractive, and where they fall short (requested 2026-12-04; after the
  audit). This project is orthodox QTAIM. Neutral question title; state each approach (other atom partitions, other
  fields: ELF, electrostatic, virial/stress surfaces, fuzzy atoms, orbital-based bonding analyses, NCI) in its own best
  form; judge against stated criteria (variational open-system principle, observables, basis dependence, additivity);
  computed comparisons; no caricature, quote no one.
Atlas: [~] annotated molecular graph of tetrahedrane; rotatable tetrahedrane and water graphs with gradient paths and
  plane slices on the home page (requested 2026-12-04).
Essays: [ ] QTAIM in time (requested 2026-12-04; after the audit): a simple system with temporal QTAIM behaviour,
  starting from H2+ in a g/u superposition (moving bond point and surface, atomic population, current through the moving
  wall), then driven, vibrating and bond-breaking cases; movies and animated GIFs. Draft animation build/handoff/anim-h2p/h2p-superposition.gif (render2.py): 3 -> 5 -> 3 axial critical
  points near full localization, stable in aug-cc-pVTZ/QZ/5Z; population less reliable in 4 of 96 frames (folded surface). Link the existing h2p-driven, h2p-tunnelling, h2p-vibration, h2p-laser pages.
Essays: [ ] Do we need subsystems when we have the whole wavefunction? (requested 2026-12-04; after the audit; neutral
  question title, the essay argues the refutation) Purpose of subsystems; what the whole state does not hand over;
  realistic chances; how big a fragment before an atom or functional group has its local view: H2+, H2, small
  molecules, n-alkanes (own methyl study), polar and conjugated and charged cases, peptides and proteins; separate
  transferability of density-local properties, long-range electrostatics, delocalization, response; computed size
  convergence with error bars; molecular graphs.
Essays: [ ] Are critical points particles? (requested 2026-12-04; after the audit) Whether CPs behave like composites of
  protons/neutrons/electrons; creation and annihilation in pairs (catastrophes) vs particle pair processes; spacetime
  meaning (4D critical points, inertia invariant) beyond markers of location; many molecular graphs; show the work;
  include the basis-set 'ghost' points found in LiH and what makes a point physical.
Essays: [ ] simple laws, much variety; [~] Bader and Woodward-Hoffmann (draft written; anchor paper per maintainer: Bader 1962, Can. J. Chem. 40, 1164; full text still to be obtained and read before review) (check dates against primary papers; orbital
vs state correlation diagrams); [ ] simplest-first addendum: light molecules and quantum effects;
[ ] Open quantum atoms and transferable force fields
Background: [x] integrating out a variable; [x] completing the square; [ ] div grad curl, Stokes-Green-Gauss;
[ ] geometric algebra primer; [x] calculus of variations, Euler-Lagrange, action; [ ] "Old Testament" (Bader 1990;
cover art is copyrighted: needs permission); [ ] gauge invariance of zero-flux atoms in magnetic fields
SE: [ ] chemistry.stackexchange 196215, H-O-O in H2O2 vs F-O-O in O2F2 (ELF, Laplacian)
Research: [~] what is the connection of DMRG methods to QTAIM (requested 2026-12-04; next free writer; block2 0.5.4
installed in the PySCF env and checked against full CI on N2/STO-3G);
[~] alternative definitions of an open system suited to L_chem (requested 2026-12-04); [ ] certified critical points: explosion video/diagrams with all CPs in view; [ ] ELF analysis of
superheavy noble-gas halides (paper); [ ] key article: everywhere QTAIM.c computes in geometric algebra
Ladder: [ ] H2+ and HD+ first, dyadic and GA, with and without electromagnetic fields at each rung;
[ ] spherical-harmonic/Cartesian Gaussians for polyatomic IQA
Triple stack: [ ] C, FFI, WL15 parity for everything added

Library: [~] native integrals engine up to production quality (INTEGRALS_SPEC.md)

Goal (2026-12-04): take readers from Calc I to Dirac-Maxwell QTAIM. Route and gaps: essay-variations-first, section 6:
[ ] div-grad-curl and integral theorems; [ ] GA primer; [ ] Maxwell from the action; [ ] Dirac from its Lagrangian;
[ ] exercises with answers on every step; [ ] a Learning Path page linking the route in order
[x] essay-variations-first

Experiments: [ ] Au4 field-response benchmark, planar rhombus and tetrahedron (AU4_FIELD_BENCHMARK.md; after repairs)

Figures: [~] (approved 2026-12-04, in progress) redraw figures whose labels show raw math in TikZ/LuaLaTeX -> committed SVG (126 labels, 22 pages of
  205 inline SVGs, plus 2 canvas labels; some in the research tree); pilot build/handoff/tikz-pilot/. Fix audited
  content at the same time, not before.

## E. Interrupted work to resume
[~] Au4 SA-GASSCF (running, 12 processes); [ ] library spinor branch: rebase on master, one-sweep integrator
with arbitrary groups and group pairs (ONE_SWEEP_SPEC.md);
[ ] SA-GASSCF gradient: solver fix, coupled-perturbed stage 1b; [ ] transfer pilot rerun (eclipsed methyls)

## F. Decisions of 2026-12-04
- Flagship after the repairs: superheavy noble-gas fluorides; first step OgF4 square and tetrahedral frequencies.
- Provenance in the local repository ~/src/qtaim-provenance (no remote).
- Tag a release when the repair phase passes (local tag; pushing it needs a further go). CP2K stays local.

## G. Later: move to a QTAIM home (maintainer, 2026-12-04; only after things work under ecbrown; nothing moved yet)
Public lookups 2026-12-04 (ownership not confirmed): github.com/qtaim exists (user account, created 2013, repos aimpac
and aimpacpg); ecbrown/aimpac exists (public); no github.com/aimpac; qtaim.org is registered (created 2010, expires
2027-12-11, registrar Tucows, name servers turbify.com), resolves and redirects to https.
To do when asked: confirm account and domain access; choose organization or user account; transfer rather than copy the
repository (keeps issues, redirects); update site.json url, GitHub links (footer, README, AGENTS.md), host-fork remotes,
upload targets and data host; point qtaim.org DNS (GitHub Pages with CNAME, or the current server); keep old addresses
redirecting; re-verify every page over HTTPS.

## Library: spacetime critical points

[ ] Spacetime critical-point locators for molecules, crystals and disordered periodic cells (requested 2026-12-04).
Specification: SPACETIME_CP_SPEC.md. First: fix the rank threshold of qtaim_spacetime_sylvester_4d.

## Background: mathematics pages (listed 2026-12-04, not yet ordered by the maintainer)

[ ] 1 gradient, divergence, curl; Gauss, Green, Stokes (requested)  [ ] 2 curvilinear coordinates and Jacobians
[ ] 3 delta functions and cusps  [ ] 4 eigenvalues, quadratic forms, Sylvester inertia  [ ] 5 basis sets and the
generalized eigenproblem  [ ] 6 tensor products, determinants, antisymmetry  [ ] 7 gradient dynamical systems and basins
[ ] 8 Euler characteristic, Poincare-Hopf, Morse theory, torus  [ ] 9 bifurcations and catastrophes  [ ] 10 Reynolds
transport and continuity  [ ] 11 Gaussian integrals, Boys, McMurchie-Davidson  [ ] 12 adaptive quadrature and errors
[ ] 13 Newton and certified roots  [ ] 14 Poisson, multipoles, Green's functions  [ ] 15 group theory and double groups
[ ] 16 Fourier, lattices, Bloch  [ ] 17 geometric algebra primer (requested)  [ ] 18 four-vectors and Lorentz invariants
[ ] 19 Maxwell from an action  [ ] 20 Dirac from its Lagrangian  [ ] 21 correlation functions and cumulants
[ ] 22 projection operators and Mori-Zwanzig
Ordered 2026-12-04: write all of them, in batches, each reviewed before publishing. Batches: A = 1, 4, 7 (writing);
B = 8, 10, 17; C = 2, 3, 12, 14; D = 5, 6, 11, 13; E = 15, 16, 18; F = 19, 20, 21, 22.

## Comparison with natural bond orbital (NBO) analysis (requested 2026-12-04)

[ ] Part of the orthodox-approaches work. Strongest case for NBO first; then testable differences: atoms as spatial
regions; dependence of donor-acceptor and steric energies on the orthogonalisation; built-in Lewis structures
(electrides, non-nuclear maxima); deletion energies against interacting quantum atoms; ethane barrier, hydrogen
bonds, H...H contacts. Literature map and the authors' replies first; needs the NBO program for fair numbers.

## Calculus I series (ordered 2026-12-04)

[ ] Three pages for a chemistry student, interactive sliders: sums; derivatives; fundamental theorem (writing).

## Q&A candidate (suggested 2026-12-04)

[~] (approved 2026-12-04: add Lean in lean/ and the Q&A) Can everything on this site be proven with Lean? Sort claims into: mathematics provable in principle (with the state
of Mathlib checked), certified computation, correctness of code, and physics that no proof assistant can establish.
Include one small real proof if one is made. Lean in the repository would need approval under the language rule.

## Lean (approved 2026-12-04)

[ ] Provenance ledger (ours vs upstream), gap map, new proofs: squared-Dirac identity, Dirac continuity, surface term.
[ ] Add one line to AGENTS.md and CONVENTIONS.md allowing Lean in lean/ only (after the 1.6.0 merge).

[ ] Lean checker defeats and headline wording (reviews/lean-proofs-2026-12-04.md): fixes sent 2026-12-04.
[ ] CONVENTIONS section 6: state w_i . w^j = delta_ij; C test near tests/test_qtaim_c.c:473 should compare full multivectors.

[ ] "lets rip with lean and postulates" (2026-12-04): core QTAIM and Dirac-Maxwell proof streams in private copies; selector stream continuing.

[ ] Essay: Why do molecules react? Conrotatory and disrotatory ring opening of cyclopropane (cation, anion, neutral);
which QTAIM properties are concordant with the pathways (requested 2026-12-04; writing).

## Quaestiones (rehabilitation started 2026-12-04)

[ ] Q7 H2+ bond point at infinite separation (writing). [ ] Q21 with Q80, boundary laws and selectors (writing).
[ ] Next candidates: Q48 certification; Q71 and Q88 moving surfaces; Q14 and Q79 ring closure. Each re-derived by a separate
agent before publishing.

[ ] Lean Dirac rung 3 (coupled stress and Noether identities) and rung 4 (J0 basin partition, S3): ordered "go"
2026-12-04.

[ ] "as much lean as possible in parallel" (2026-12-04): streams core, dirac, dirac-stress, basins, open-atom, indices,
certify, integrals, topology. Merge in one pass, one independent review, short headline sheet.

## 1.6.1 order (approved 2026-12-04)

[ ] 1 integration fix (branch angular)  [ ] 2 review and merge it with cpfinder  [ ] 3 validate indices and property engine
on the merged code  [ ] 4 spinor port  [ ] 5 release 1.6.1 after all tests.

## Solid gold (decided 2026-12-04, "when we get there")

[~] (go ahead 2026-12-04) fcc Au with Elk (all-electron FP-LAPW, spin-orbit) analysed with critic2 (build for Linux); Quantum ESPRESSO as an
independent check. After the rock-salt LiH solid-state page.

## Approved 2026-12-04 ("yes")
[x] GitHub release page for v1.6.0 with known issues.  [ ] C-only build check, test labels, required/optional README.
[ ] GitHub Actions for the C core (after the former).  [ ] Self-host the fonts.
[ ] Quaestiones after Q7 and Q21: Q48 certification, then Q71 and Q88 moving surfaces.
Later: Wolfram-Lean link (after the Lean merge).

[ ] "close those gaps" (2026-12-04): Lean streams basin-integrals, real-densities, cusps, many-body.

## Release authorisation (2026-12-04)
The maintainer said yes to: release 1.6.1 while away, only if all tests pass and its independent reviews pass (integration
fix, critical-point fix, loader fixes). Otherwise prepare and wait. No theorem or postulate approvals, no definition changes.
[ ] Approved ("ok"): add the separated-fragment population bug to the README and v1.6.0 release warnings once the
integration review or a reproduction confirms it.

[~] Essay: are critical points particles? Includes (2026-12-04) whether critical points have mass: no energy-momentum of
their own; velocity H v = -grad(d rho/dt) diverges at births and deaths; atoms carry integrals that need not form a
four-vector. Writing.

2026-12-04: source move to a tracked folder and Hugo trial: no changes yet (maintainer). [~] Self-host KaTeX and three.js: approved.

2026-12-04: loader two-component policy kept (maintainer yes); PySCF scratch left in place; caveman and separated-fragment warnings published.

[~] Q&A: what happens to a molecule's atoms when you heat it? (H2+ at several temperatures; requested 2026-12-04; writing)

[~] Q&A: do interatomic surfaces in a crystal end, or squeeze between atoms? (LiH cells; requested 2026-12-04; writing;
publishes only after the LiH page passes)

2026-12-04: maintainer: release the next version as 1.7.0 (same conditions: all tests and independent reviews pass).
Then sync the five host programs again ("yes sync them again").
Indices, property engine and spinors are not in it.

[~] Toy spacetime model (requested 2026-12-04): few continuous parameters (Z, q, m, M, amplitudes), closed-form jets,
all spatial and spacetime critical point and basin types, C17 module with TOY_MODEL.md, interactive page. Writing.

- [ ] Performance: adaptive basin integration is far slower in hosts (CP2K water QTAIM 14 s to 913 s; Dalton B2- up
  to 25 min). Profile after 1.7.0; also return a per-atom convergence report from the symmetric call.

[~] Heating Q&A: section "which atoms take part in a transition up and down" (transition densities, H2+ and HeH+), added
after the current review, then re-checked (requested 2026-12-04).

## Maintainer decisions, 2026-12-04 ("default" to the six recommendations)

1. Lean library: do not publish yet (after verification, second merge and headline review).
2. Lean ledger files stay untracked.
3. Animation page: replace the media after re-check; no notice.
4. The toy-model integrator test bed becomes a required release check once reviewed (not for 1.7.0).
5. Server no-cache rule extended to scripts and styles.
[ ] 6. Clean up raw notation on the older research-code (rfwb) pages, for example h2p-ab; after the 1.7.0 release.

## Maintainer approved 2026-12-04 ("yes" to the two projector questions)
[~] Lean: settle whether the default mean-field no-pair projector leaves a nonzero local balance source. Running.
[ ] After 1.7.0: written design for reporting the per-atom finite-basis/projection source next to L(Omega) (it needs the
    Hamiltonian, which a wavefunction file does not carry); never force closure.

[~] Coverage page: what of L_chem is covered (library, theory, Lean, pages), updated as pieces land (2026-12-04).

2026-12-04: maintainer on the raw-primitive stack overflow (occupied l > 6): "fix now"; 1.7.0 full run restarts on the fix.

[~] Reaction essay: add the cyclopropyl radical opening to allyl radical, conrotatory and disrotatory (maintainer
suggestion 2026-12-04, worded "cyclopropenyl"; allyl is C3H5, so read as cyclopropyl).

[ ] macOS: wolfram/run_seat_guarded_wolfram.sh uses "pgrep -xc"; BSD pgrep has no -c, so the seat guard likely does
nothing there (found by reading; confirm on the maintainer Mac). find_program may also miss /Applications/Wolfram.app.

## Maintainer, 2026-12-04: 1.7.0 ships with the toy-model findings listed as known faults ("A")
[ ] At release: add to README and release notes of 1.7.0 (documentation only, after the test run ends): non-nuclear
    basin swallowed near a pitchfork yet converged; nuclei closer than 0.3 bohr wrong yet converged; L(basin) without
    error control; critical-point search can miss faint bond points, sometimes without a flag.
[ ] 1.7.1: fix them with the toy test bed (toy/repro) as the test; also loader R1, macOS and Windows seat guard.

## Maintainer, 2026-12-04: gradient-path integrator prototype and integrator shootout ("ok that has to be done")
[~] Second basin integrator in gradient-path coordinates, plus shootout (libqtaim rays, paths, independent tracer,
    critic2, Multiwfn) on toy exact cases and real molecules. Plug-in integrators with a named default only after it wins
    on measured error against time with no silent failures. Running; not in 1.7.0.

2026-12-04: maintainer "A" on the overflow review: fix invalid raw-primitive exponents before 1.7.0; full run again.

## Parking lot

- 2026-12-04: Research question "Can Dirac-Maxwell QTAIM explain why Au is solid but Hg is liquid, maybe using
  simulation and QTAIM?" Prior art noted: Calvo, Pahl, Wormit, Schwerdtfeger 2013 (relativity lowers Hg melting by about
  105 K); no QTAIM account found in two searches. Idea: speed of light as a dial, dimers to clusters to solids to MD.
  Not started.

## Lean headlines, maintainer direction 2026-12-04 ("i am worried about 7 i would not drop but demote. do the right thing,
accept the rest")

Demote 7 to supporting and try a version whose Maxwell hypothesis has content; follow the advice on the others (fold 2,
replace 9, restate 15, H2 real density and J0 partition as candidates). A direction for the proposal, not an approval.
[~] lean/HEADLINE_PROPOSAL.md being written; then wording review; then maintainer approval.

2026-12-04 (Windows NUC): 1.7.0 candidate bf5aa9a does not compile with MSVC (variable "far", OpenMP 2.0 loop index,
/WX C4701). Release blocked until fixed; full run again.
2026-12-04, maintainer "yes": push the release branch to GitHub so its CI runs before anything reaches master.
2026-12-04 Mac final: fails calling_c (H2+ gate B4; iteration-count parity B5), AppleClang crash on test_ints (B1), two
OpenMP runtimes abort Wolfram (B2), seat guard inert (B3). B1, B3, B5 and a better B4 bundled with the MSVC fix; B2
documented.

2026-12-04, maintainer "A": 1.7.0 keeps the default tolerances; release notes state the accuracy change (H2+ IQA 5e-4
against 9e-8 in 1.6.0 at the same arguments; tighter tolerance gives 6e-6).
[ ] 1.7.1: choose the default energy tolerance from work-precision measurements (integrator shootout).

## 2026-12-04, maintainer (stepping away): "yes get it done, i have to step away, approve all"
Taken as: go ahead with all three proposals (certified box search 3D and 4D; adaptive-tree integrator in the shootout;
parallel from the start) and carry on with approved work. NOT applied to: Lean headline or register approvals (not yet
shown in final form; STANDARD.md), failed reviews or failing tests for 1.7.0, anything not yet asked.
[~] Certified box search (branch boxsearch). [~] Tree integrator (branch pathint).
2026-12-04: maintainer said "approve lean headlines". Not recorded in approvals.json: the reworded statements do not exist
yet (13 of 15 old wordings need change, 1 replacement). Asked: approve the final proposal when ready, or statement 8 now.
2026-12-04: capture-radius NNA fault independently confirmed through public qtaim_integrate_density_basins; maintainer "A":
fix before 1.7.0.
2026-12-04: maintainer: "approve E6" (current-pair plug-in, wording as shown in chat). To be written into POSTULATES.md
after the live Lean verification exits, with the approval of statement 8.
2026-12-04: maintainer: "approve H1-H8" (wording as shown in chat). P1-P3 not approved (projector stream unmerged). Write
into POSTULATES.md with E6 as version 1.1 after the live verification exits.

## Maintainer rules, 2026-12-04 (evening)
1. Backups: handled by kopia.
2. Release: fix and rerun without asking for memory-safety, build, test and documentation failures; ask if numbers or the
   public interface change, or a known fault must ship.
3. No platform exception for faults 1.6.0 already had.
4. PySCF in the 1.7.0 sync: push if all else passes, the thread-dependent KRGASSCF symmetry failure stated in the commit
   message; tolerance unchanged.

2026-12-04 16:55: maintainer "yes": pause gold-solid and reaction-essay calculations until 1.7.0 ships. SIGSTOP ended the
jobs instead of suspending them; their agents were asked to stop and wait. [ ] Tell them to resume after the release.
2026-12-04: maintainer: "i think we just want the radical". Essay scope: cyclopropyl radical only; cation and anion data
kept, no more computed. Still paused until 1.7.0.
2026-12-04: recorded: approvals.json statement 8; POSTULATES.md 1.1 (E6, H1-H8), 49 entries, sha-256 8d77c959...
2026-12-04 17:08: release-1.7.0 pushed (ee3c990, 43 signed commits, no private paths); C core workflow started (run
47444213150). Linux full suite, NUC (MSVC, MinGW), Mac and review of ee3c990 running.
[ ] Ask maintainer: coordinates beyond 1e6 bohr now refused (interface tightening).
2026-12-04 17:37: full run on ee3c990: both density-basins tests failed; test bug (second pitchfork model compared with the
first model's electron count: exact 1.5575830, library 1.5575804). Test-only fix; those two tests rerun.
2026-12-04: final review: wording changes E2, E3 (documentation only). Remaining silent cases of the small-basin fault:
saddle off sample directions (+10%), saddles 0.0036 and 0.0011 bohr from the maximum; asked maintainer whether to ship.
2026-12-04: 1d7947f (documentation only) pushed to release-1.7.0; GitHub checks and wording re-check running. Awaiting
maintainer "yes to all": ship with three listed small-basin cases, not wait for NUC slow tests, 1e6 bohr, SciPy BSD.
2026-12-04: Lean headline proposal in place (lean/HEADLINE_PROPOSAL.md, 14 entries; live verify passed: 126 modules,
statement 8 approved, 0 lapsed). Wording review launched. Open maintainer questions: E6 tag on statement 8 (outside the
hash), F3 tagging and C2 departure on 1-4, E6 departure on nonrelativistic population statements, entry 14 atoms
labelled by nuclei against the E2 default.
2026-12-04 20:02: 1.7.0 merged to master (1e29ca4); resumed gold and radical essay; started reviews: math batch A, held
drafts and qa-lean, certified box search.

## libqtaim 1.7.0 released 2026-12-04 (~20:05)
Merge 1e29ca4 on master, signed tag v1.7.0, GitHub release, master CI 5/5, site manifest 782f499; fresh clone of the
tag builds and passes quick tests. Host sync started.
[ ] README Windows sentence: update with the NUC's final record (docs-only commit).
[ ] 1.7.1: small-basin cases, close nuclei and scale dependence, speed, default energy tolerance, loader R1, remaining
    documented items.

## 2026-12-04 20:27: maintainer "we need to stop all the bullshit and get it synced with the best code"
Stopped: gold solid, radical essay, held-draft reviews, box-search review, math background fixes, NUC tester. Their
files are kept; nothing is committed from them. Only the host sync runs, onto released 1.7.0, with tighter energy
tolerance in host adapters.

## 1.7.1, first item (maintainer "yes", 2026-12-04): close the Wolfram gaps
[ ] FFI: load .wfn/.wfx files, set pair density / exchange data, bond-path tracing, symmetry-projected basin calls
    (1.7.0: 66 of 113 operations reachable, counting integrals and treating _flat as the same operation).
[ ] Native: critical-point search, hence native density basins; mirror the 1e6 bohr coordinate refusal; run the slow
    multi-attractor angular parity.
[ ] Then the other 1.7.1 items.

## 2026-12-04, maintainer: "so everyone converge on a correct 1.7.1"
Fixes only (no new C exports). Started: fix171-basin (integrator silent faults, scale freedom), fix171-cps (search
silent misses), fix171-wl (Wolfram gaps), fix171-misc (placeholders, remaining documented faults, default tolerance).
Then: one integration branch release-1.7.1, independent reviews, Linux full suite, Mac, NUC, GitHub CI before master,
then hosts. Open maintainer decisions: scope of indices/box search (1.8.0), placeholder behaviour, default tolerance.
2026-12-04: maintainer: "we are syncing everyone up dog and qc programs": 1.7.1 convergence includes all five quantum
chemistry hosts (CP2K, OpenMolcas, DIRAC, Dalton, PySCF) and the Mac and Windows machines.

## GOAL (maintainer, 2026-12-04 ~20:40): "bring all project assets to 1.7.1 fucking figure it out at approve. i want it all"
Reading: delegated authority for 1.7.1 decisions (numbers, interface, placeholders, defaults, new exports if needed) and
for releasing and syncing once tests and independent reviews pass. Not used for: Lean headline or register approvals,
shipping over a failed review or test.
Assets: C library and amalgamation; Wolfram native and FFI; tests; README/CONVENTIONS/release; site pages and numbers;
five QC hosts; Mac and Windows; GitHub release.
Plan: fix branches (basin, cps, wl, misc+indices) -> release-1.7.1 integration -> independent reviews -> Linux full
suite, Mac, NUC, GitHub CI -> tag and release -> site recompute and publish -> host sync. Spinors and the property
engine: include only if they pass review; otherwise stated as not in 1.7.1. Paused research (gold, radical essay, page
reviews) resumes when the integration phase leaves room.

2026-12-04 ~20:36: symmetry-reuse fault confirmed in 1.6.0 and 1.7.0 (two-point symmetry probe); warning published; fix
assigned to fix171-misc; hosts told to compute all atoms. [ ] 1.7.1 must fix.
- [ ] qtaim_check_mol_op two-point symmetry probe: asymmetric densities copied across atoms with QTAIM_OK.

## 2026-12-04: maintainer: "we did some very sensitive studies that could have been biased"
[~] Bias audit of every small-difference study (mass response, field response, IAS control, Au4, superposition, IQA,
    spacetime pages) against every known fault: reviews/bias-audit-2026-12-04.md. Interim on first affected result.

## 2026-12-04 ~21:50: maintainer: "shut everything down except that HD+ with the steepest ascent integraton"
Stopped: host sync, all four 1.7.1 fix agents, site inventory, status window server and updater, leftover test processes.
Preserved on disk: 171-basin: commits=1 uncommitted=5; 171-cps: commits=0 uncommitted=2; 171-wl: commits=1 uncommitted=9; 171-misc: commits=0 uncommitted=5; 
Hosts: cp2k uncommitted=4; dalton uncommitted=0; pyscf uncommitted=6; dirac uncommitted=0; OpenMolcas uncommitted=0; 
Only running: HD+ early-prediction rebuild (bias audit). The public symmetry/mirror warning stands; no fix is released.
To resume 1.7.1: the fix171-* worktrees and NOTES_171_*.md.
HD+ bias-audit agent also stopped (maintainer: "shut all the agents down"). Nothing running.

## 2026-12-04 ~22:05: maintainer chose one job: the HD+ retest ("need the HD+ retest")
Retest of the HD+/H2+ early-prediction study with an accurate surface table; record reviews/hdp-early-prediction-retest.md.
Everything else parked (narrow 1.7.1 symmetry fix proposed, not started).
HD+ retest stopped at the maintainer request ("stop this then"), before any result. Nothing running.

## 2026-12-04 ~22:15: maintainer: "we need to fix the symmetry bug, not disable it"
One job: finish the proven-invariance symmetry fix (worktree QTAIM-171-misc, branch fix171-sym). Then: independent review,
tests on Linux, Mac, NUC and GitHub, release 1.7.1 with only this fix, update the five programs. Everything else parked.
2026-12-04: maintainer: "add the axial symmetry too": proven cylindrical symmetry for linear molecules (one meridian,
exact azimuthal averages), branch fix171-axial on top of fix171-sym, same agent after the fix is committed. Goes into
1.7.1 only if reviewed in time; otherwise the next release. The symmetry fix does not wait for it.
2026-12-04: maintainer: "overruled. get this symmetry fix right": axial symmetry cancelled; the job is only the symmetry fix,
with a rigorous tolerance bound, all consumers (including the critical-point search), adversarial tests; then an
independent review before anything ships.
2026-12-04: maintainer: "fix to the highest degree of symmetry that the molecule has!" ("overruled" meant: not less symmetry).
Scope now: find, prove and use the full point group (all finite groups and C-inf-v/D-inf-h, any orientation): atom
orbits, site-symmetry ray reuse, axial meridian, mirror planes, critical points; never an unproven operation.

## 2026-12-04 ~22:15: maintainer: "we need to turn off symmetry until we can do it right"
1.7.1 = symmetry shortcuts off everywhere (no mirror planes, MAXIMAL integrates every atom, no zero-ODE mirror
shortcut, crystals only by construction, Wolfram the same). Branch fix171-symoff from v1.7.0. Proof-based work kept on
fix171-sym as WIP for later. Then: independent review, Linux/Mac/NUC/GitHub, release 1.7.1, README warning updated,
five programs updated. The ladder plan waits for the maintainer.

## 2026-12-05 ~01:45: symmetry-off fix committed on fix171-symoff; two blockers found, fixes decided
Commits (signed, not pushed): 8b87f47 fix, 03f1cfb version 1.7.1, 6c9601e README; WIP proof-based work 2a14ecc on
fix171-sym. Reproducers correct; symmetric molecules match v1.7.0 within tolerance (most bitwise); 1.4x to 2.4x slower.
Full Linux suite 15/19. The 4 failures are two faults that the mirror guard had hidden:
1. Ethane ray check 0.6168839 vs 0.616753 +- 2e-5 (independent ascent 0.616746): a coarse probe (1.2e-4) used as a
   bracket end misplaces a crossing. Decided: confirm every bracket end of a recorded crossing at the fine tolerance and
   re-resolve when one flips. Test not loosened.
2. Li2 one-attractor-per-nucleus calls time out (5400 s): an ascent that ends on the unlisted midpoint maximum was
   given to the nucleus nearest the stopping point (rounding). Decided: diagnose first; then give such a point to the
   nucleus nearest its starting point (sharing by distance, the header contract kept: shared among nuclei, -6), plus an
   early exit only if the loop is driven by unresolved rays. LiH/LiF re-diffed; the rule written into the header.
Decided under the 1.7.1 goal; same agent continues (prototype first, separate commits, Wolfram native mirrored,
README table of slowdowns). Then one full suite, then the independent review.

## 2026-12-05 ~07:22: maintainer: integrator speed-up, after the 1.7.1 release
Approved to start once 1.7.1 is released; nothing starts before that. Target: the ownership walks (profile of one water
hydrogen on 1.7.0: about 95% of run time without IQA, about 73% with IQA). Ideas, none tested: stop a walk once the owner
is certain (larger proven arrival regions, e.g. density above the highest bond point), coarser walks far from
boundaries, bracket crossings no tighter than needed, start probes near neighbouring crossings, reuse results.
Each must be proven safe or checked against 1.7.1 numbers and the known-fault cases (the symmetry lesson).

## 2026-12-05 ~07:27: maintainer's integrator method, first item of the speed-up (after 1.7.1)
"a sphere around each maximum ... spherical polar, then outside ... steepest ascent searches for which region of space a
starting point belonged, determined by whether trajectory went inside of one of the spheres". Today the capture balls are
0.008 to 0.04 bohr and the rays are not split at a sphere. Radius options: a fraction of the nearest bond point distance
(heuristic), or the largest radius with the density falling along every direction from the maximum (then any ascent that
enters must end there; sample it, perhaps prove it with bounds). Outside the spheres keep bisected ray crossings.
Measure first how much of each walk is the final climb.

## 2026-12-05 ~07:29: maintainer: "yes do option 2" (sphere radius from monotone density)
Taken as the radius method for the speed-up, which stays after the 1.7.1 release unless the maintainer says now.
Design: R_A = largest radius with (x - x_A).grad rho < 0 for 0 < |x - x_A| <= R_A about each listed maximum x_A. An
ascent that enters a sphere ends at x_A: stop there; probes inside need no walk. Inside: spherical-polar quadrature on
its own. Outside: rays from R_A with bisected crossings as now. A sampled check can miss a saddle (the capture check
does, see QTAIM.h), and a big sphere makes that costlier: aim for a bound on the radial derivative from the Gaussian
expansion, shrink R_A to what the bound holds for. Accept only with numbers agreeing with 1.7.1 (known-fault cases and
toy models included), and measured speed-up.

## 2026-12-05 ~07:34: maintainer: finding different rounding is useful, "that should be guarded and protected"
1.7.1 platform tests (Mac, NUC): compare the numbers with Linux for the same molecules (Li2 included), report every
difference beyond rounding. After 1.7.1: the curved IAS solver stops on a cost change of 1e-13, at rounding level
(Apple arm64: 8 steps against 5, found by the Wolfram comparison, 71d7490 loosened only the step-count check): make the
rule independent of rounding; add a cross-platform result comparison to CI (today quick C tests, each platform alone);
do not stop copying new integrator work into Wolfram before that comparison covers it.

## 2026-12-05 ~08:29: maintainer (typed in the fix job's view): "accept, we need to close out 1.7.1 and then move on
development of 1.8.0 which is centered on cubature-based algorithms (like johnson)"
The LiH residual of the ray fix is accepted for 1.7.1 (README commit f487f71; library code = 930c943, Linux 19/19).
Running: independent review of v1.7.0..f487f71 (report reviews/fix171-symoff-2026-12-05.md) and the Mac and NUC tests
by the fix job; the job also offered a merge branch with master's README commits reconciled. Release only after review
and Mac, NUC, GitHub CI pass. Not yet confirmed for 1.7.1: the 1.7.0 release-fix rule.
1.8.0 notes: S. G. Johnson's cubature C code is GPL-2+ (github.com/stevengj/cubature), so it cannot go into MIT
libqtaim; write our own from the published methods, and apply cubature where basin boundaries are already resolved.
Asked: is that the "Johnson" meant, and does 1.8.0 start in the research code or on a branch here.

## 2026-12-05 ~08:30: maintainer (typed in the fix job's view, 08:28): "we can forget about mac and windows to
close out 1.7.1". Confirmation asked in the main chat (changes the release gate). Mac and NUC runs not started. GitHub CI
(macOS AppleClang, Windows MSVC and clang-cl, quick tests) would still cover builds there. The fix job is preparing a
local merge branch from master (README commits 562049a, 20c7eb8 reconciled); no push, tag or release.

## 2026-12-05 ~08:35: maintainer (typed in the fix job's view, 08:32): "yes do all the things left to close out
1.7.1.    yes hcubature and pcubature and i wonder if a mix of both.  you can add these to the project since i think
their licenses match, and maybe there is something even better.  this might make it easier for you to use symmetry since
you only have to integrate over symmetry unique."
The fix job releases 1.7.1 (fast-forward master to cbce1be, site manifest, push, CI, tag, GitHub release) only after the
independent review passes; main forwards the verdict. Host programs, symmetry site pages and H2+ reruns stay with main.
1.8.0: the C cubature package is GPL-2.0-or-later (cannot go into MIT libqtaim); HCubature.jl is MIT; plan a C17
implementation from the published rules. Symmetry-unique regions only where the symmetry is proven.

## 2026-12-05 ~09:30: 1.7.1 on hold: the independent review (verdict pending) has blocking findings
A: qtaim_ias_gauss_maxwell_zero_ode gives an arbitrary result with QTAIM_OK for a pair with a density maximum between
them (Li2; new in 1.7.1, mirror disk off): decided to refuse with a non-OK status. D: crystals at small lattice
constants are not cubic although the new check passes; cause being pinned down before any choice is put to the
maintainer. B, C: false statements in README (also public 1.6.0/1.7.0 warning text) and header. Release only after
fixes, a full suite at the final commit, delta review and green CI.

## 2026-12-05 ~09:53: crystal fault (review finding D) pinned and decided
Cause: the 512-image cap and the [-5,5]^3 lattice index box, not conditioning. Pre-existing in 1.6.0 and 1.7.0, C1 too.
1.7.1 refuses cells whose lattice sums would be cut (exact integer test; default cells unchanged bit for bit): BCC below
about 6.22 bohr, rock salt below about 7.62 (default 7.716). Lifting the cuts instead (heap arrays) offered to the
maintainer as an override. The 1.6.0/1.7.0 warning gets a line on crystals. The LiH rock-salt and crystal-surface pages
do not use the library's model crystals.

## 2026-12-05 ~10:02: correction to the crystal entry above
6.22 and 7.62 bohr are NOT the cut-off constants (only a five-shell sufficient bound; the image-count test refuses more
cells than the box test). Use neither in public text. The fix job is scanning for the real values (1.6.0/1.7.0 cuts;
1.7.1 refusal) and checking an accepted cell (BCC a = 6.30, nk 3) with spread 1.3e-10 before anything claims cubic by
construction. A (Li2 pair-surface guard) works in scratch on all three cases. The maintainer sent the fix job a 1.8.0
brief (H2+ full L_chem in a field, hp-adaptive, fine-grained parallel, C only); no 1.8.0 code until its questions are
answered.

## 2026-12-05 ~10:09: crystal numbers and calls
Sums cut below a = 5.1855 bohr (BCC Li) and 6.3509 (rock-salt LiH); 1.7.1 refuses from 5.7283 and 7.1377 (count test
kept as specified; tighter test goes with the offered "lift"). Defaults sit 15% and 8% above (the 1.2% told earlier was
wrong). Accepted cells: cubic to about 1e-10, cause being probed; wording claims only what is tested; octants go off for
metals only if degenerate levels turn out unevenly filled (maintainer's choice then). Hosts: PySCF (bcc_li, rocksalt,
from_caveman) and CP2K (from_caveman) bind model crystals: list the refusal at their sync.

## 2026-12-05 ~10:50: 1.8.0 started (maintainer, in the fix job's view); CPU shield found
Per the fix job: the maintainer told it to start 1.8.0 now, 1.7.1 in the background. Worktree ~/src/QTAIM-180, local
branch dev-1.8.0 from f487f71, C only, prototypes outside the library build, nothing pushed. Adopted plan: a selector
flow with its critical set and integrands (lean S layers); two toy models (manufactured flow with exact references;
H2+-like density under a true gradient flow); volume, surface and response integrals each with its balance residual;
tiny terms shown three ways; planar, then axisymmetric, then no symmetry, then time; zero flux at every instant and
Lagrangian structures. 1.7.1: fixes A, D and header text ready in scratch, applied after the review's final report.
CPU shield (user.slice AllowedCPUs=8-15,18-31): runs here get 22 of 32 threads, 4 of 8 P-cores; the earlier answer on
core use missed this.

## 2026-12-05 ~11:23: maintainer: "ok i think i was on the wrong thread" (the 1.8.0 talk was in the fix job's view)
Their messages there are copied verbatim into V180_BRIEF.md (the job appends answers, decisions, prototype state).
1.7.1 review verdict: CHANGES REQUIRED (reviews/fix171-symoff-2026-12-05.md); sent to the fix job: findings 1 to 5 and
two items of 8 before release; 6, 7 and the rest follow. GitHub still at 1.7.0; nothing pushed.

## 2026-12-05 ~11:28: final review of v1.7.0..f487f71: CHANGES REQUIRED; fixes committed as 0e98112
Running: full suite at 0e98112 (fix job, one test at a time) and the same reviewer's delta check of f487f71..0e98112.
The review confirms the published 1.7.0 warning (a C1 or single-atom call can return wrong atoms with QTAIM_OK).
Release notes must say macOS and Windows were only checked by GitHub CI (maintainer dropped the machine runs).
Not blocking, open: a full 2048-place probe list leaves a single ray off by 0.018 to 0.05 per steradian with QTAIM_OK.
Test fault: test_qtaim_c and its amalgamated twin write the same files in one build directory, so the suite cannot
safely run tests side by side (fix after 1.7.1).

## 2026-12-05 ~11:37: maintainer: "all default", "full tilt symmetry considerations. do not calculate what you
can project.  figure it out.", "also why no complete four-particle?  we need that". 1.8.0 inputs, recorded with a design
in V180_BRIEF.md. 1.7.1 review fixes committed 0e98112; full suite and delta review running.

## 2026-12-05 ~11:54: maintainer: "1. default 2. default 3. default": H2 series to 1.9.0; H2+ solver with quantum
nuclei from day one (infinite mass first); J0 results need not wait for the Schwinger-derived boundary. V180_PLAN.md
updated.

## 2026-12-05 ~12:01: maintainer: QTAIM commensurate with the highest treatment other groups corroborate within
L_chem; "i mean not doing weak force, etc" (QED stays). V180_PLAN.md updated: QED beyond leading order where published.

## 2026-12-05 ~12:05: maintainer: "layer": QED and cavity mode an optional layer after the 1.8.0 gates.

## 2026-12-05 ~12:14: 1.7.1 delta review: CHANGES REQUIRED (eigensolver, crystal constructors); both fixed in
code before release; a51458e and the 0e98112 suite superseded. Proposed to the maintainer: from here only faults new in
1.7.1 and false statements block; older faults are listed with their measured case. CI temporary branch: unanswered.

## 2026-12-05 ~12:14: maintainer "yes": CI runs on a temporary GitHub branch before master moves (1.7.1).

## 2026-12-05 ~12:24: maintainer: "Lets get lean proofs in 1.8.0": Lean track added to V180_PLAN.md. Running
Lean's check to verify headline wording before recording approvals 2 to 12. lean/ is untracked except STANDARD.md.

## 2026-12-05 ~12:27: maintainer: "commit them, approve any outstanding. update the toy model to encompass 1.8.0
L_chem ... for purposes of getting H2+". Lean on local branch lean-proofs c9bd776 (master untouched). Approvals after
the check. Toy: design questions asked before building.

## 2026-12-05 ~12:30: maintainer "all default, except start now and add lean proofs to 1.8.0": toy job started
(QTAIM-180-toy, dev-1.8.0-toy); Lean on dev-1.8.0 bf6d5bf. Lean --verify still running before approvals.

## 2026-12-05 ~12:32: maintainer: "by the way start those proofs NOW. default on these 3." Lean job on
dev-1.8.0-lean (private .lake copy, downloads blocked); toy job told the order and gate A's pass mark.

## 2026-12-05 ~12:34: 1.7.1 eigensolver fix: derived thresholds; default BCC crystal changes at rounding level
(<= 3.5e-15 relative, reconstruction 2e-13 -> 2e-15); accepted by main under the goal; rock salt bit-identical.

## 2026-12-05 ~12:37: maintainer: "i dont think i want you changing the vm, i meant windows nuc". The CPU
reservation and VM stay as they are (nothing was changed). Removed from V180_PLAN.md.

## 2026-12-05 ~12:42: Lean headlines 2 to 14 approvals recorded in lean/approvals.json (14 approved); Check.lean
regeneration running; then commit to lean-proofs and dev-1.8.0.

## 2026-12-05 ~12:43: maintainer "Default": open-question ladder adopted (V180_PLAN.md).

## 2026-12-05 ~12:52: maintainer "all default": two moving-nuclei frames; MC-QTAIM numbers in 1.9.0; outreach
after gate C (draft only; maintainer sends).

## 2026-12-05 ~12:54: 1.7.1 fix committed (01071f5; message being amended: main, not the maintainer, accepted the
BCC rounding change). Second delta review started. Full suite pending at the same tree.

## 2026-12-05 ~12:56: maintainer "default": solver in C (research code), gate B and gate C pass marks set.

## 2026-12-05 ~12:58: Lean: all 14 headline statements approved; committed lean-proofs d87145a, dev-1.8.0
b21d834. Check passed. Not published.

## 2026-12-05 ~13:07: maintainer "all default": 1.8.0 Lagrangian structures follow j/rho; draft page after
gate A.

## 2026-12-05 ~13:09: 1.8.0 gate A toy and exact reference committed (dev-1.8.0-toy 03244f9). Gate A not yet
run with the integrator.

## 2026-12-05 ~13:09: maintainer "default": Schwinger-Bader to jet mapping document (V180_PLAN.md), by the Lean
job after its Schwinger analysis.

## 2026-12-05 ~13:10: maintainer wants a document on the analytic density jets ("THE OTHER ONE"); assigned to
the toy job after its current dial.

## 2026-12-05 ~13:12: maintainer "all default": helper builds the gate A integrator after 1.7.1; PySCF push
with the old thread-dependent failure stated (HOST_SYNC_SPEC.md).

## 2026-12-05 ~13:14: maintainer: fourth derivatives, maybe sixth. Assigned to the toy job (toy, then library
jets on a 1.8.0 branch), with the analytic jets document.

## 2026-12-05 ~13:15: maintainer "default": jets to sixth order ship in libqtaim 1.8.0 after review; flag
half-digit loss.

## 2026-12-05 ~13:18: maintainer "default": host and site sync job right after the 1.7.1 release (one job,
sequential); gate A integrator by the 1.7.1 helper.

## 2026-12-05 ~13:25: maintainer: multiple threads for 1.8.0. New: gate A integrator (dev-1.8.0-int), standing
1.8.0 reviewer. After 1.7.1's suite and delta: solver track 1 (research code), library jets from the release commit.

## 2026-12-05 ~13:49: maintainer "1. default 2. default 3. default 4. yes": extra warnings on 1.7.0 and 1.6.0
release pages; 1.8.0 flag by bound with estimate beside; CONVENTIONS to follow the code (1.8.0); GPU Lean prover trial
approved with download of Goedel-Prover-V2-8B.Q4_K_M.gguf (mradermacher).

## 2026-12-05 ~13:56: maintainer "default": ship 1.7.1 with the documented single-ray fault; add the rock-salt
a > 12.70 bohr warning to the 1.6.0 and 1.7.0 release pages. Release follows the text verdict and a green CI run.

## 2026-12-05 ~13:59: Lean job's draft lean/JET_MAPPING.md (unreviewed, dev-1.8.0-lean 49d6b09): polymomenta do
not remove the boundary ambiguity; section 8 lists eight statements on research-lchem-subsystem-horizons and
research-horizon-noether-spacetime that it does not support. Both pages carry 4 December audit banners covering only some
(page 2's banner lacks its strictly-positive and uniqueness claims). Queued for the 1.8.0 reviewer; page corrections
asked of the maintainer.

## 2026-12-05 ~14:01: maintainer "default": after the mapping passes review, draft corrections to the two horizon
pages; publication waits for an explicit OK.

## 2026-12-05 ~14:01: 1.7.1 text review of 82ff08c: code PASS; one false clause in the commit message (being
amended). Also on the published 1.7.0 page, "1.6.0 does not build with MinGW" was never tried (reviews/windows-1.7.0.md);
corrected with the approved page edit (release fix rule).

## 2026-12-05 ~14:06: gate A reference review PASS; gate A strengthened with unequal-weight states (all first
presets had a flat midplane). Findings 1-8 sent to the toy job; integrator told.

## 2026-12-05 ~14:15: 1.7.1 final text review of f573a78: code PASS; two false statements (rock-salt density
bound; "every unjoined pair returns -8", but pairs with no saddle give -6). Fixing under the release fix rule, new
temporary branch ci-1.7.1b, CI rerun, reviewer confirmation, then release.

## 2026-12-05 ~14:31: maintainer "fix it": 1.7.1 takes fix A (the zero-ODE fallback accepts only a bond point;
ring points refused with -6) on top of 708f3c1, with test, full suite, CI and review; then release.

## 2026-12-05 ~14:31: planar prototype hp2d (0a46166) review CHANGES REQUIRED (technique holds with exact
crossings). Withdrew the "today's per-point ascent did not finish" comparison from the plan until re-measured.

## 2026-12-05 ~14:33: toy adc80b4: static E, B and drive dials; gate A review fixes with offset/curved presets.

## 2026-12-05 ~14:46: Lean words/mapping review: text changes only; section 3 (ambiguity test) re-derived and
holds. Section 8 item 5 misquotes the pages (they write grad Gamma_chem); fix before drafting page corrections.

## 2026-12-05 ~15:08: gate A re-check PASS (adc80b4). New low finding (refga_at refuses large 4 alpha d^2) and a
warning: the chosen "guaranteed" flag bound is exceeded up to about 2x; sent to the toy job to make it a true bound.
Gitea set up on the desktop (separate repo ~/src/gitea).

## 2026-12-05 ~15:23: toy finished at b30cb62 (all 1.8.0 dials but QED/cavity; corrected flag bound). Queued for
review; Lean job resumed for the gate B Gaussian-sum certificate. Four toy questions put to the maintainer.

## 2026-12-05 ~15:36: 1.7.1 released. Started: host/site sync job, web page job (both sites; wasm tools
installed), H2+ Dirac solver track 1, library jets. Item 4 review: toy jets 4-6 PASS; flag documents need changes.

## 2026-12-05 ~15:36: gate A integrator 386e362 meets the mark in its own run; review started.

## 2026-12-05 ~15:37: maintainer "defaults": ericcbrown.com/QTAIM uploaded (1.7.1, verified); precision flag
option A.

## 2026-12-05 ~15:38: Lean re-review PASS; horizon page corrections being drafted on dev-site-horizons; four
choices put to the maintainer (spin-corrected Dirac row, convention for added terms, assumptions vs register, virial
weight).

## 2026-12-05 ~15:39: maintainer "default" on the four horizon page choices; virial weight check queued for the
reviewer.

## 2026-12-05 ~16:10: GATE A confirmed by independent review (integrator 386e362). Response-estimate faults
(high, outside gate states) and axis-breaking perturbation being fixed before P2. Backups to Gitea refreshed.

## 2026-12-05 ~16:13: virial weight verdict: w = 3/2 for the dilation row (page's -1/4 is dilation plus
rescaling); draft being updated; publication waits for the maintainer.

## 2026-12-05 ~16:14: horizon page corrections drafted (dev-site-horizons 03e89c2; momentum sign also fixed,
hub retitled; virial update coming). Independent site reviewer started. Same positivity/universality claims found on
research-horizon-dirac-compton-surface, research-horizon-ehrenfest-stress and research-lagrangian-ga44; asked whether to
draft those too.

## 2026-12-05 ~16:14: maintainer "ok publish the virial update": a virial-only commit (dev-site-virial) is being
prepared, checked independently, then published to both sites.

## 2026-12-05 ~16:17: maintainer "yes make a page for Essays": essay on the table method (dev-site-essay-table);
site review, then publication on the maintainer's OK.

## 2026-12-05 ~16:24: research page on the second variation (dev-site-second): table method, ladder to zero-flux
surfaces, where variations end (fixed quadratic action; Weyl tube formula), when higher orders matter. Virial-only
commit ad11b39 sent to the site reviewer. Corrected flag bound PASSED review; library flag (option A) started.
Horizon draft to be rebased on the virial commit after publication.

## 2026-12-05 ~16:30: maintainer confirmed the second-variation page decides whether Bader's surface is a stable
stationary choice.

## 2026-12-05 ~16:35: virial row correction PUBLISHED (master a449dff; GitHub Pages and ericcbrown.com, 87 URLs
checked). Banner warning for the adjacent Dirac amplitude claim still awaiting the maintainer. Toy reference fix b30cb62
passed review.

## 2026-12-05 ~16:36: precision flag: option A flags the gradient at every critical point; criterion and
signature put to the maintainer. Wolfram silent order-2 fallback for higher orders being fixed.

## 2026-12-05 ~16:38: maintainer "default": flag criterion A (1e-3 bohr), single point; banner warning 18959b0
sent for check, then publish.

## 2026-12-05 ~16:41: amplitude-row warning PUBLISHED on the horizon hub (master ae58c99, both sites verified).
Toy dials review: text changes only. Asked: also warn on Deep-Dive III (it still says rescaling enforces zero flux).

## 2026-12-05 ~16:43: maintainer "default": Deep-Dive III banner (587fa0a, in check), Lean gate B choices, three
more pages to draft.

## 2026-12-05 ~16:45: maintainer shut down the local model; GPU prover trial not kept (project lemmas: model 0/10
tried, automation 0 of the same 10 and 1/20; easy controls: model 5/5, automation 2/5). 18 GB of trial files on ssd4t await a deletion decision.

## 2026-12-05 ~16:48: Deep-Dive III banner PUBLISHED (master 24e11d7, both sites verified). Reviewer: two more
claims on that page are not in its banner ("strictly positive" across proton voids; G_M = K_M "uniquely"); asked the
maintainer. Horizon draft head d7dcddd sent to reviewer. Local model shut down (18 GB trial files kept on ssd4t).
Host sync interim: DIRAC follow-up 33f81345b (energies depend on noise-level coefficients, contrary to the first commit);
Dalton asym test moved 8 mHa/atom and is noise dependent, not to be pushed; root cause asked.

## 2026-12-05 ~16:59: maintainer "default": 1.7.1 release notes gained the Wolfram high-order fault (verified by
running released code); Deep-Dive III two more banner lines bcbdda2 (in check). Table-method essay drafted
(dev-site-essay-table bea5854, pending review). Jets precision flag queued for review. IQA noise finding: library, asked.
Lean generator committed (rfwb work/lean-tetra-gen).

## 2026-12-05 ~17:01: maintainer "default": noise-maximum limit added to the 1.7.1 release notes; Dalton/DIRAC
tests compare stable quantities, push Dalton (sync job told); library flag for 1.8.0 given to the jets job. Three-page
drafts ready (dev-site-suite a5d1ec9); wording made consistent per main; publish horizons before the suite.

## 2026-12-05 ~17:06: Belinfante/uniqueness warnings PUBLISHED (master ad5289d, both sites). Horizon verdict:
changes with exact strings, sent to the drafting job. Programs: PySCF, OpenMolcas, Dalton, DIRAC pushed; CP2K testing.
Interactive toy web page built (dev-1.8.0-web 0437862), queued for review. Asked maintainer: publish horizons after
re-diff; keep review passed with record; warnings on conventions and qa-zero-flux.

## 2026-12-05 ~17:08: maintainer "default" (publish horizons after re-diff; keep passed with record; banners on
conventions and qa-zero-flux = dev-site-banner5 b09ca23, in check) and "approve the toy page" (publish after independent
review; Community-post reference being removed first).

## 2026-12-05 ~17:08: maintainer "default": noise-atom flag covers surface-sharing atoms too (job told).

## 2026-12-05 ~17:14: PUBLISHED, both sites verified: conventions and qa-zero-flux warnings (320ed32) and the
horizon page corrections (2d98213). Toy all-settings critical points: far-tail points depend on seeds/box (PH -1..0);
sent to the toy job and reviewer.

## 2026-12-05 ~17:16: maintainer "default": publish dev-site-171 once reviewed. Gate B Lean certificate PASS.

## 2026-12-05 ~17:18: toy web page new head 8f9ae81 (stands alone). Earlier commit 0437862's message mentions the
Community post. Asked maintainer: publish only the page files as a new commit (dev toy sources stay private until 1.8.0).
[2026-12-11: the toy source was made public by the maintainer's decision; it is in dev/toylc.]

## 2026-12-05 ~17:20: maintainer "default": 1.8.0 release criteria; five-page corrections publish after review;
toy page publishes as page only (dev-site-toy-page being prepared). "approve gate b lean statement": census approved,
record being written by the Lean job; headline weakest-assumption probe queued with the reviewer.

## 2026-12-05 ~17:21: census approval NOT recorded (tooling admits no optional-build headline; Lean job also
declines to record from a relayed message). Options put to the maintainer.

## 2026-12-05 ~17:22: "ok i saw it approve." = census approved after reading, way A; Lean job building it;
amendment 1.2 wording shown to the maintainer.

## 2026-12-05 ~17:22: "default, approve": standard 1.2 wording accepted and census approved; record pending hash.

## 2026-12-05 ~17:31: dev-site-171 PUBLISHED (master 10a641b, both sites verified). Reviewer notes: CONVENTIONS.md
section 5 has the same two LiH errors; the conventions banner item on caveman open-shell energies and integral overflow
looks outdated (fixed by 1.6.0/1.7.0; not re-run). Asked the maintainer.

## 2026-12-05 ~17:37: doc fix 0be0e8e (CONVENTIONS.md three sentences; fixed geometry-solver banner removed; tests
pass) sent for review. Toy far-tail points real (quad); floor marking to follow, toy page review waits.

## 2026-12-05 ~17:39: suite corrections ready (dev-site-suite 603e345, six pages incl. hub zero-traction text),
sent to review. Asked maintainer: include the hub change; warnings and fixes for qa-h2o-lcao-zero-ode,
commentary-cioslowski-dirac, commentary-anderson-ayers-divergence (same zero-flux claim).

## 2026-12-05 ~17:43: maintainer "default": 1.7.1 notes gained the far-tail maxima (verified); hub change
approved; three more warnings and fixes (drafting job); Keith 5.4/5.6 and coverage Q&A updates and DIRAC fix plus public
GitHub push (sync job); library investigation queued.

## 2026-12-05 ~17:49: maintainer "default": CONVENTIONS sentence (dev-doc-coupling, in check); 1.7.1 notes updated
with explanation and workaround; nodal reporting approved for 1.8.0.

## 2026-12-05 ~17:53: musl COPYRIGHT downloaded (6204 bytes, sha256 f9bc4423...; git.musl-libc.org v1.2.5) for
the toy page. Jets review: changes required (icx fp-model; small items); asked maintainer about a 1.7.1 note for icx.

## 2026-12-05 ~18:00: maintainer "default": 1.7.1 notes gained the icx fp-model limit (verified on v1.7.1:
default 879/3237 of 5000 differ, precise 0/0, gcc 0/0); essay, second variation and zero-flux text fixes publish after
review. Icx speed question withdrawn ("nevermind").

## 2026-12-05 ~18:00: web job reports wasi-libc carries musl 1.2.6; its COPYRIGHT (wasi-libc 2e6fb9d8, 6196
bytes, sha256 b870108e...) differs from the approved v1.2.5 file by one contributor name. The job fetched wasi-libc files
without prior approval (told to stop). Asked the maintainer which ships.

## 2026-12-05 ~18:01: maintainer "default": toy page ships musl 1.2.6 COPYRIGHT (wasi-libc 2e6fb9d8) and the
cbrt.c Sun notice.

## 2026-12-05 ~18:02: DIRAC energy fix pushed (2d1668076, GitLab/Gitea/public GitHub). Zero-flux text fixes
2bbcd51 to review (Anderson-Ayers headline conclusion changes); bo-spine and lchem carry the same claim (asked).

## 2026-12-05 ~18:03: maintainer "default": A-A headline change publishes after review; bo-spine and lchem
warnings and fixes (drafting job).

## 2026-12-05 ~18:10: banner7 2bbd4ec (bo-spine, lchem) to review. Drafting job's sweep: same claim also on h2p-bo,
hehp-bo, h2p-sta (research-code pages), bg-rdm-cumulant, and build_site.py's intro callout and landing card; three
borderline. Asked the maintainer.

## 2026-12-05 ~18:11: maintainer "default": warnings and fixes for h2p-bo, hehp-bo, h2p-sta, bg-rdm-cumulant and
the front page. H2+ solver committed (rfwb 911a8c1), queued for review; asked maintainer about downloading 8 arXiv PDFs.

## 2026-12-05 ~18:12: maintainer "yes": eight arXiv PDFs downloaded to ~/.cache/qtaim-180/papers-h2pd (sizes
match; sha256 recorded in this session) for the H2+ solver review.

## 2026-12-05 ~18:17: six corrected pages PUBLISHED (master 74e188c, both sites byte-identical to docs). Asked
maintainer: Deep-Dives I and IV keep passed with record and join the re-check; h2-bo and a few further zero-flux phrases.

## 2026-12-05 ~18:18: reviewer corrections: census probe sentence holds for lowering only (fixed in record; Lean
job told); icx fix choice goes to the maintainer; jets review recorded in reviews/180-library-jets-2026-12-05.md.

## 2026-12-05 ~18:18: maintainer "default": DD I/IV status recorded and pushed; h2-bo and phrases added to the
drafting job. icx fix approach and census wording correction put to the maintainer.

## 2026-12-05 ~18:21: PUBLISHED: Deep-Dive I banner correction (dfc98ab) and BO-spine/L_chem warnings (cc3ed3b).
Banner8 new head 62ea6ef to review. Codex claims h2p-lchem-max.html (rfwb-ladder): left alone.

## 2026-12-05 ~18:24: banner8 PUBLISHED (master 1099399, seven pages, both sites byte-identical). Solver 5b092c5:
first J0-only published check (E1 to 1.1e-12), unreviewed. Reviewer checking A-A section 1 uniqueness for spinors.

## 2026-12-05 ~18:26: sync job final: DIRAC E_tot fix published (2d1668076; public h2p.out header includes host
name and kernel string, judged acceptable by the job); warning-print fix 42cf4cc0d unpushed; older restart bug (N = 0).
Keith/coverage drafts dev-site-171-summit 2e344ae to review. Stale conventions "imposes closure" warning. Asked maintainer.

## 2026-12-05 ~18:27: DIRAC 42cf4cc0d pushed (gitlab, gitea, github); restart bug with the sync job. Closure
warning: re-test shows summit part stale but dV_surf still zero (README documents it); replacement dev-banner-closure
9e94f0e to review; asked maintainer replace vs retire.

## 2026-12-05 ~18:28: maintainer "default": replace the closure warning (9e94f0e), publish after review.

## 2026-12-05 ~18:33: PUBLISHED: zero-flux text fixes (3b823a7; A-A uniqueness restricted to one-component) and
closure warning replacement (00d138e), both sites verified.

## 2026-12-05 ~18:35: A-A follow-up PUBLISHED (43d518e, both sites): two uniqueness statements scoped; the earlier
publication had applied the reviewer's draft strings before its verdict (process fixed). DIRAC restart push approved.

## 2026-12-05 ~18:35: toy page ready (dev-site-toy-page cff1f07) sent to site review; unrecorded toy commits queued
with the 1.8.0 reviewer.

## 2026-12-05 ~18:36: jets fixes committed (dev-1.8.0-jets bcff4cb), queued for re-review; noise-atom slow test
passed, commit pending.

## 2026-12-05 ~18:37: drafting job flags spinor gaps: hub section 3 uniqueness (published, "derived"), bo-spine
"unique atomic kinetic energy" box, A-A section 1 stress uniqueness. Sent to reviewer; asked maintainer re warnings.

## 2026-12-05 ~18:38: maintainer "default": spin-gap warnings and fixes approved.

## 2026-12-05 ~18:45: spinor warnings PUBLISHED (13e59cf, both sites). Three more spots with the same kinetic-energy
wording sent to the drafting job; publication asked.

## 2026-12-05 ~18:46: maintainer "default": three kinetic-energy spots publish with the rewrites after review.

## 2026-12-05 ~18:49: DIRAC restart bug fixed and pushed (343b8f147; gitlab, gitea, github). Public
h2p.mol title says 20 bohr for 20 angstrom (asked).

## 2026-12-05 ~18:50: DIRAC test title fixed and pushed (67958f716; gitlab, gitea, github; test passes).

## 2026-12-05 ~18:50: noise-atom flag committed (fix172-noise-atom ff787a3), queued for review.

## 2026-12-05 ~19:01: Keith 5.1/5.4/5.6 and coverage page PUBLISHED (3c68757, sources and docs identical to the
review target, both sites verified). Published records cite dated review reports that are untracked.

## 2026-12-05 ~19:02: maintainer "default": Dirac second-variation research started (second-variation job); 11
cited 5 December review reports committed and pushed (559d777); yesterday's cited reports (audit, Lean) left out.

## 2026-12-05 ~19:03: integrator report at 470650b: gate A within 1e-6 on all five presets (for re-review); open:
far-from-origin builds disagree with status ok. Main decided: volume rounding floor, toy normalisation fix, bind
declarations, 3 threads, test the -9 window. Re-review after the new head.

## 2026-12-05 ~19:04: second-variation page finished (dev-site-second 2b85612, rfwb dccf9fb), to site review;
Dirac second variation started. Flag: bg-calculus-of-variations section 4 imprecise (asked maintainer).

## 2026-12-05 ~19:05: maintainer "default": bg-calculus-of-variations warning and fix (drafting job).

## 2026-12-05 ~19:07: text round dev-site-zeroflux2 31bf12e to review. Asked maintainer: qa-zero-flux lede and
h2p-field kinetic wording too.

## 2026-12-05 ~19:07: maintainer "default": qa-zero-flux lede and h2p-field wording corrections approved.

## 2026-12-05 ~19:09: maintainer "approve" (census headline 15, hash 09f52458...): recorded in dev-1.8.0-lean
approvals.json; Check.lean regenerating before commit. Lean final report: head 4039992.

## 2026-12-05 ~19:12: text round ca2038c (rfwb fa0640c) to review; h2p-field has one more zero-flux selection claim
(asked).

## 2026-12-05 ~19:13: banner10 769fee7 (bg-calculus-of-variations) to review. Asked maintainer: h2p-field
selection claim; bg-calculus section 5 and index card.

## 2026-12-05 ~19:13: maintainer "default": h2p-field and bg-calculus section 5 + card fixes approved.

## 2026-12-05 ~19:17: H2+ solver steps 1-2 passed independent review (J0 matches Tsogbayar's published wave
function at 32 points); corrections sent; jets native-test warning relayed.

## 2026-12-05 ~19:20: maintainer "follow the theory lead": theory job started (min-max identification for the H2+
solver; Esteban-Lewin-Sere 2003.04004/2003.04051); asked to download those two PDFs (385 KB, 501 KB).

## 2026-12-05 ~19:20: maintainer "default": arXiv 2003.04004 and 2003.04051 downloaded to
~/.cache/qtaim-180/papers-theory for the theory job.

## 2026-12-05 ~19:22: Dirac second variation first findings (rfwb work/dirac-second aaf3758, unreviewed): eliminated
action boundary identity confirmed (36/36); field = Gordon polarisation density; c->inf reduces to Bader only for
spin-uniform states (2p1/2: new wall r = 6 bohr, J0 r = 2). Next: J0 wall from a least-squares ordering (on paper).

## 2026-12-05 ~19:22: drafting job final: text round d0c98b5 + rfwb 664abe9 (needs rfwb main fast-forward at
publication; asked), sent to reviewer with its open points.

## 2026-12-05 ~19:23: maintainer "default": fast-forward rfwb main to 664abe9 at the rewrites' publication.

## 2026-12-05 ~19:28: dev-1.8.0-jets 63acb56 (one-line native-test fix, passes) sent to reviewer. Asked the
maintainer (default yes): TlH test of the two walls' atomic charges with the DIRAC fork; unanswered.

## 2026-12-05 ~19:35: banner10 (calculus natural condition) published as 92d318e, live on both sites. Maintainer
"yes" to the TlH wall-charge test; the Bader-vs-Dirac wall question called "almost what this is all about". Toy page:
reviewer PASS with changes; publication waits on the maintainer's "passed" decision (asking). Solver f435a60 addresses
the review; step 3 coming.

## 2026-12-05 ~19:36: TlH wall-charge job started (rfwb work/tlh-walls; predictions first). Toy page "passed"
question put to the maintainer (default yes). Reviewer asked for the AI-review line and musl version strings.

## 2026-12-05 ~19:37: maintainer "default": publish the toy page as passed with the stated scope. Waiting for the
reviewer's two strings and rebuilt target; publish as one new commit on both sites.

## 2026-12-05 ~19:37: Lean census approval recorded (dev-1.8.0-lean 779f6df, signed, not pushed; Check.lean
passed, 15/15 headlines approved); sent to the reviewer.

## 2026-12-05 ~19:38: toy stack use cut (dev-1.8.0-toy e14cdfe, new TOYLC_ENOMEM; not pushed); queued for the
reviewer. The page being published keeps its reviewed module.

## 2026-12-05 ~19:41: toy page published (1bbe183) on both sites; live self-test passes on ericcbrown.com (11365
values in 46 cases). Web build script's musl line fixed (dev-1.8.0-web 9a5b7bd, not pushed). Jets 63acb56 passed
re-review.

## 2026-12-05 ~19:42: region call committed (dev-1.8.0-regions 6da36a2, not pushed), queued for review after the
noise-atom fix; Wolfram binding to do.

## 2026-12-05 ~19:43: second-variation job correction relayed to the TlH job: at finite c a closed-shell wall
difference is also from the small component and orbital weights, not only spin-orbit (closed 2s: 1.999946748 vs
1.999960061 bohr). Told the maintainer, correcting the earlier wording.

## 2026-12-05 ~19:54: zero-flux text round published (947195a; rfwb main 664abe9, local), ericcbrown.com
verified (19 files), Pages watch running. Includes a physics correction beyond the zero-flux wording (lchem page:
second-order kinetic operator is a ZORA property only). Open: the page title "Bader's atoms from Schwinger's action
principle" and its short forms (asked maintainer to retitle); rfwb h2p-lchem-max.html says the regional variation
"selects" the density: mend before it is ever published. Toy e14cdfe: re-pinning the web page needs page-check.js to
re-create its stack view in each case (toy job's finding).

## 2026-12-05 ~19:56: site reviewer's queue reordered: the 1.7.1 numbers-and-citations re-check of the four
horizon pages comes next.

## 2026-12-05 ~19:59: maintainer "default": retitle approved. dev-site-retitle 369e572 + rfwb work/retitle
cf789ad (coverage generator data updated; backup data.json.before-retitle) sent for review; publish after PASS
(rfwb main fast-forward to cf789ad with it).

## 2026-12-05 ~20:01: second-variation job found prior art (verified): the G wall is the "spin-corrected" rule
on qa-q021-boundary-laws section 8 (with the 2p1/2 6-vs-2 result), lean/POSTULATES S (S3 open) and JET_MAPPING C3 (row
of delta psi = r gamma^0 psi). Told the maintainer and corrected "the Dirac action picks no wall" (only the amplitude row
vanishes). TlH job told to cite and use G = (grad J0 + 2s)/4 as a check.

## 2026-12-05 ~20:07: integrator follow-ups done (dev-1.8.0-int a5ff82f), sent to reviewer with priority.
Decision (main): far-from-origin "unresolved" kept; library port to recentre per atom. Maintainer asked whether TlH
tells the same as AuH: answered (expected contrast, untested); asked to add AuH (default yes).

## 2026-12-05 ~20:08: theory lead result (rfwb work/h2pd-theory 07c3eb0, unreviewed): ESL I Theorem 4 covers
field-free Z_A+Z_B <= 124 (identification, upper bounds, no spurious states); derived two-centre bound covers Th2/U2 at
R = 2/Z; box theorem for static fields below a bound. Corrects the review's erratum suggestion. Queued for math review.

## 2026-12-05 ~20:08: maintainer "default": AuH added to the TlH job as contrast (prediction first).

## 2026-12-05 ~20:10: maintainer eager to close 1.7.1: horizon numbers/citations re-check given to a new
independent reviewer in parallel; site reviewer takes the retitle right after its second-variation verdict.

## 2026-12-05 ~20:13: second-variation job finished (second-variation page dev-site-second 2b85612; Dirac walls
page dev-site-dirac2 781b74b; both awaiting review). Finding (unreviewed): H2+ j_z=3/2 state in a field, 0.0898
electron changes atoms between the walls as c -> inf (degenerate real states at c = inf give Bader's). Collect a
download list (open copies) for the Dirac page review; ask Lean rule 5 amendment and Dirac page publication.

## 2026-12-05 ~20:14: prior art Zapata-Escobar and Maldonado (JCP 163, 024310; 164, 024114) restricted in CONICET
(abstracts only); told TlH job and site reviewer. Asked maintainer: Lean rule 5 amendment; publish Dirac walls page after
review; download Herbst-Simon (238 kB, Caltech); copies of the two JCP papers if available.

## 2026-12-05 ~20:15: second-variation page PASS with changes (reviews/site-second-2026-12-05.md; target svpub 80
pages on 947195a). Asked the reviewer to check its citations (and mark or derive the many-electron statements) after the
retitle; then publish.

## 2026-12-05 ~20:16: maintainer "default": proof standard 1.3 committed (dev-1.8.0-lean 9473e97); Dirac walls
page publication approved after review; Herbst-Simon downloaded (~/.cache/qtaim-180/papers-hs, 238383 bytes).

## 2026-12-05 ~20:17: rename published (850956a; rfwb main cf789ad), ericcbrown.com verified (14 files), Pages
watch running. Left rfwb docs/concordance ch05 line 243 (describes the book chapter). 1.7.1 now waits only for the
horizon numbers/citations re-check.

## 2026-12-05 ~20:20: second-variation page published (a5c4e7e), review passed with the citation and
many-electron checks (reviews/site-second-2026-12-05.md; not checked: Wolfram code line by line, cited works beyond
those named, Bader's book, browsers). Follow-up before any regeneration: rfwb work/second-variation page.py and
check_end.wls (8 digits) must take in the review's 12 strings; do it together with the Dirac page's review changes.

## 2026-12-05 ~20:25: library list for the maintainer in LIBRARY_LIST.md (site reviewer + horizon re-check
lists, Crossref-checked). Found: commentary-cioslowski-dirac cited JCTC 10, 4830 with the wrong authors; fix on
dev-site-pilme ea69abe, sent for review. Asked: finish the horizon re-check now with honest marking (default) or wait;
publish the citation fix after review (default).

## 2026-12-05 ~20:25: maintainer "default": finish the horizon re-check now with marks (update after library);
publish the author fix after review. Relayed.

## 2026-12-05 ~20:27: citation fix published (bfd1a70), ericcbrown.com verified; Pages watch running.

## 2026-12-05 ~20:29: TlH milestone 1 (evaluator 89/91 on one-electron cases; no TlH numbers). Finding from code
reading (main corroborated: pga_run_qtaim_impl builds large-component natural orbitals only): the DIRAC fork's .QTAIM
analyses rho_L, not J0 = rho_L + rho_S. Asked the job to confirm by a run; told the maintainer.

## 2026-12-05 ~20:34: table essay published (ecdf295; rfwb main 572ec03, merge of work/essay-table, local),
ericcbrown.com verified (4 files). Notebook next (review dev-1.8.0-nb 9e0f552); Dirac page waits for the library copies.

## 2026-12-05 ~20:45: Community notebook passed review; spin-condition fix applied (dev-1.8.0-nb cdb0578;
build/notebooks/QTAIM_ToyLChem.nb updated; previous copy .before-spin-fix.nb). Maintainer fills the [Author] line and
posts. H2+ solver step 3 done (94400bb; unreviewed, queued). Asked: download 8 PDFs (3.6 MB) for the solver; add a
toy-page link line to the notebook.

## 2026-12-05 ~20:46: maintainer "default": eight PDFs downloaded (~/.cache/qtaim-180/papers-h2pd-fields,
3606524 bytes; given to the reviewer); notebook line linking the toy page added, rebuilding.

## 2026-12-05 ~20:50: maintainer offered agy (Gemini 4 Carbon High) as a reviewer. Started it (plan mode,
sandbox, no shell) on the theory note: copy in ~/.cache/qtaim-180/agy-theory (THEORY.md, METHODS.md, h2pd.h and the
three public papers as text; no personal data). Report to agy-theory/report.md.

## 2026-12-05 ~20:54: CONFIRMED by runs (TlH job): DIRAC fork .QTAIM analyses rho_L, not J0: TlH q(Tl) +1.023 vs
J0 +0.483; sum N 81.4603 of 82 (= DIRAC rho_L integral); Tl80+ 1s sum 0.9033. Fork unchanged (67958f716). PySCF host
already merges large and small primitives (correct). Also (by reading, run pending): .WFX/META record CODATA c under
.CVALUE. Asked maintainer: fix to full density, review, push (default yes).

## 2026-12-05 ~20:54: maintainer "default": DIRAC .QTAIM full-density fix (+ check the .WFX speed-of-light
record), review, push to its public copies. START when the horizon re-check publishes (1.7.1 closes).

## 2026-12-05: theory note review PASS (reviews/180-h2pd-theory); before adopting its METHODS wording, add -2c^2 < E < 0 to replacement 11.2.

## 2026-12-05: TlH/AuH PAUSED by maintainer. rfwb-tlh-walls d2dd26b plus 3 uncommitted files; no processes left. No wall tables yet. Resume note: the axis scan loses the bond saddle when the zero lands on the split line x = 0 (split cells off-centre, rerun); check radial-scan flags; AuH, LiH runs and diatomic basis refinement remain. Resume with a fresh small agent.

## 2026-12-05: maintainer: Dirac walls page review moved to agy (Gemini 4 Carbon High): copy ~/.cache/qtaim-180/agy-dirac (page, check scripts, prior-art files, abstracts). Claude reviewer told to stop it. Checks rerun locally in agy-dirac/rerun (rfwb worktree at 9350669). Publication was approved once it passes.

## 2026-12-05: maintainer: research reviews go to agy. Running: solver, Lean, toy commits (~/.cache/qtaim-180/agy-research/*/report.md), theory and Dirac page. Claude 1.8.0 reviewer keeps release items only. Notebook final: dev-1.8.0-nb 0f5309c, build/notebooks/QTAIM_ToyLChem.nb. Ask: toy page says C source not yet public while the notebook publishes Wolfram source for the same model. [2026-12-11: the C source was made public by the maintainer's decision; it is in dev/toylc, and the toy page and the draft post say where.]

## 2026-12-05: Claude release reviewer stopped (scratch kept in ~/.cache/qtaim-180/review). agy reviewing noise ff787a3, regions 9a207ae, integrator a5ff82f (~/.cache/qtaim-180/agy-release/*/report.md); main reruns tests. Retire the toy builder when its slow tests end; main reads the logs. Upcoming coding (DIRAC fix after 1.7.1, library port, Wolfram versions): agy with accept-edits, main builds and tests; no change to agy permissions.

## 2026-12-05: Dirac page checks rerun locally at rfwb 9350669: 150/150 pass; results differ from committed only in commit id, page.py hash and timestamps. Several agy headless runs ended with no report (read_file permission auto-denied, or delegation); retried toy, Dirac page, solver.

## 2026-12-05 ~21:05: STATE FOR RESUMING
- Claude jobs: horizon re-check a053bee2e9dff5b25 (keep; closes 1.7.1, publish its corrections after verdict); toy builder
  a2514c362de8f7035 (retire when region density + noise slow tests end; read logs).
- agy runs (~/.cache/qtaim-180/{agy-theory,agy-dirac,agy-research/{solver,lean,toy},agy-release/{noise,regions,integrator}}/report.md);
  treat verdicts as data; check each report is non-empty.
- Queued: DIRAC .QTAIM full-density fix after 1.7.1 (agy accept-edits, main builds/tests; push after review approved);
  integrator library port, Wolfram versions, Mac/Windows runs; final go before tagging 1.8.0.
- Waiting on maintainer: library visit (LIBRARY_LIST.md), notebook post.

## 2026-12-05: agy solver, toy (twice) and Lean runs gave no review (read_file auto-denied; Lean ended early). Asked maintainer to add a read_file allow rule for ~/.cache/qtaim-180.

## 2026-12-05: added agy permissions.allow read_file(/home/ecbrown/.cache/qtaim-180) on maintainer instruction (backup settings.json.before-read-rule). Read test passed. Retried solver, toy, Lean.

## 2026-12-05: maintainer decisions (1.8.0 reviews)
- A Gemini (agy) review counts as the independent review for the noise flag, region call and integrator: main checks
  Gemini's results and reruns the tests; the release record names Gemini as the reviewer.
- Empty or shallow Gemini report: retry up to three times. Then (default kept) one small fresh Claude reviewer, integrator
  only; the others wait.
- Integrator port and Wolfram versions start after 1.7.1 closes and those reviews are back; agy writes, main builds and tests.

## 2026-12-05: Gemini theory review done (reviews/180-h2pd-theory-gemini-2026-12-05.md). Core results hold; five wording
fixes queued with the H2+ METHODS wording (add -2c^2 < E < 0). No Fable needed. Other seven Gemini reviews pending.

## 2026-12-05: Gemini noise-flag review = FAIL (reviews/180-noise-flag-gemini-2026-12-05.md). Finding 3 confirmed: single
atom with a node at the nucleus (H 2p) is wrongly "not converged" (1.7.1: converged). Fix, re-review, rerun slow tests.

## 2026-12-05: Gemini Lean review = FAIL on the checking machinery, statements sound (reviews/180-lean-gemini-2026-12-05.md).
Findings 1, 2, 5 to be reproduced by experiment after 1.7.1; finding 3 is for the maintainer. Noise-flag fixes: Gemini
editing QTAIM-172-noise (bd9u2fpip), then main builds and tests.

## 2026-12-05 ~22:00: 1.7.1 horizon corrections PUBLISHED (89d3fea on master, pushed; GitHub Pages and ericcbrown.com
match, 0 mismatches; Deep-Dive II notices added). Remaining 1.7.1 items for the maintainer: library visit (marked
attributions), commit the re-check scripts (~/.cache/qtaim-horizon-recheck: hz_apply.py etc., needs maintainer's go),
0.4134 kept (could print 0.413), moving-surface page says "half-period" (window is 8-92 percent).
Gemini reviews: theory (holds, wording fixes queued), Lean (statements sound, checker hardening queued, Fable repro after
1.7.1), noise/regions/integrator/solver all FAIL with fixes by Gemini in progress (agy-fix-noise, -regions, -integrator,
-solver; reports in ~/.cache/qtaim-180/agy-fix-*/report.md). Still out: toy page and Dirac page reviews.

## 2026-12-05: Dirac walls page. Gemini review FAIL; Fable adjudication (~/.cache/qtaim-180/agy-dirac/adjudication.md)
confirmed C1-C4, partly C5 and normalisation. Eleven corrections applied to the page (QTAIM-dirac2 a1e8552, unpublished);
Gemini porting them into rfwb-dirac2 page.py (agy-fix-diracpage) with a second pass (credits, expected-not-shown, neutral
title). Maintainer: text-only normalisation fix (state the norms, no renormalised numbers). Then regenerate, compare with
the page, fresh independent review, publish only when passed.

## 2026-12-05: Lean checker findings reproduced by a Fable agent (~/.cache/qtaim-180/agy-research/lean/reproduction.md):
1 REPRODUCED (swapping fields w and alpha of GModel leaves the census hash unchanged although the statement means another
function; fix: one line in statementText listing structure field names; lapses approvals of headlines 12-15, the
maintainer must re-approve them), 2 REPRODUCED (forbiddenWords misses optional-tetra/*.lean and delimiter-glued words;
fix: ASCII-only words, scan optional sources), 5 PARTLY (latent: no present source uses the missed import forms).
Nothing applied; any fix changes the optional fingerprint, so optional-tetra/build.sh must be rerun.

## 2026-12-05: Lean checker patch verified by a Fable agent (agy-fix-lean/verification.md) and committed on dev-1.8.0-lean.
Verified: compiles on Lean 4.36.0; field swap now changes the hash; planted words found in all three source trees;
imports plain-form only; 0 false positives on 175 sources. Two further bypasses it found are closed in the commit
('\n'initialize and #evalIO-style glued # commands). Lapse set: headlines 12, 13, 14, 15 (maintainer re-approves; nothing
recorded). TO DO: rerun optional-tetra/build.sh and regenerate ledger.json, STATEMENTS.md, HEADLINES.md (Check.lean --verify
fails until then).

## 2026-12-05 ~23:50: Dirac walls page PUBLISHED (1bc64ea on master, pushed; GitHub Pages and ericcbrown.com match). Record
reviews/research-dirac-walls.md with the three Gemini rounds and the adjudication in reviews/research-dirac-walls-appendix/.
agy now allowed: cmake, ctest, cc, make, taskset, nice, python3, wolframscript (absolute path only; not on PATH), git read-only
subcommands. In --sandbox agy cannot use git inside a git worktree (the .git file points outside): use a standalone clone.

## 2026-12-06: integrator PASS by Codex (reviews/180-integrator-codex-2026-12-05.md; builds and runs, ASan/UBSan probe, bifurcation
critical value 3.3696e-4, refusals above it, no valid response refused below). Region branch 15/15 incl. slow tests, committed
(Codex review with a real nodal model running). Noise flag: Codex found single-atom sub-threshold atom reported converged;
Gemini round 2 running; after it, drop the n_atoms guard (nuclear-neighbourhood maximum test makes it unnecessary).
Open: library port API (additive qtaim_open_* ? asked maintainer).

## 2026-12-06: ICEBOX (maintainer): the many-molecule utility study (72 molecules, electrostatic potential and polarizability/C6 against
five partitions). Kept for later: ~/.cache/qtaim-180/ext-ias/ (four external reviews, protocol/PROTOCOL.txt draft, codex3-report.md
referee review with verdict REWRITE and exact edits). Nothing computed, nothing committed. Resume only on the maintainer's word:
next step would be a v2 with the Codex edits, then a Fable statistics pass, then lock and commit before any computation.
Still active: heavy-hydride walls (charges in; c-series, PbH at minimum, per-wall closure), the maximin question, DIRAC J0 fix, 1.8.0 library work.
