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
