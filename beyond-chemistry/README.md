# beyond-chemistry (sequestered)

Exploratory code for open subsystems outside the chemical Lagrangian (Standard Model sectors, condensate lattices, spacetime critical points). Nothing here is part of the library.

Rules:
- Not built by CMake, not part of the C API (`include/QTAIM.h`), not in the amalgamation, not in any ctest label.
- No library file includes or links anything from this directory.
- Code here is Wolfram Language 15 or ISO C17 and is standalone. A file states what it needs at the top.
- Results shown on the site name this directory as their source and are marked exploratory.
- Generalizing any of this into the library needs the maintainer's decision.

Contents:
- `figures/abrikosov_graph.wls`: molecular graph (maxima, saddles, minima, bond paths, dividing lines) of the density |phi|^2 of an Abelian-Higgs vortex lattice. Writes `site/figures/std-model/abrikosov-graph.svg`.
- `checks/spinor_identities.wls`: numerical checks of the Fierz identities, the chiral-state identities, the spacetime-algebra identities and the Maxwell field invariant used on the Standard Model page. Standalone.
- `figures/critical_lines_3d.wls`: three-dimensional view of the same lattice showing the critical lines and the bond and dividing sheets. Writes `site/figures/std-model/critical-lines-3d.png`.
