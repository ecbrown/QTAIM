# Site and library backlog (maintainer request of 2026-12-04)

Standing orders: commit and publish incrementally; no broken code; adaptive integration over fixed step; molecular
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
Q&A: [ ] Electron Localization Function; [~] Why do bonds form (Feynman, Slater, Ruedenberg vs virial);
[~] What is a functional group; [ ] HD+ equal atoms under BO, unequal without
Essays: [ ] simple laws, much variety; [ ] Bader and Woodward-Hoffmann (check dates against primary papers; orbital
vs state correlation diagrams); [ ] simplest-first addendum: light molecules and quantum effects;
[ ] Open quantum atoms and transferable force fields
Background: [ ] integrating out a variable; [ ] completing the square; [ ] div grad curl, Stokes-Green-Gauss;
[ ] geometric algebra primer; [ ] calculus of variations, Euler-Lagrange, action; [ ] "Old Testament" (Bader 1990;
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
[~] essay-variations-first (drafted, needs review)

## E. Interrupted work to resume
[~] Au4 SA-GASSCF (running, 12 processes); [ ] library spinor branch: rebase on master, one-sweep integrator;
[ ] SA-GASSCF gradient: solver fix, coupled-perturbed stage 1b; [ ] transfer pilot rerun (eclipsed methyls)
