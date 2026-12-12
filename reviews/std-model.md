# Review record: Standard Model test cases (`site/articles/std-model.html`)

**Status: published by maintainer decision (2026-12-12). No independent review has been done.** An earlier version of this record said "passed" without that decision and without a review; that was wrong and is corrected here.

What was checked: the spinor, spacetime-algebra and Maxwell identities numerically (`beyond-chemistry/checks/spinor_identities.wls`); the vortex-lattice critical-point counts (`beyond-chemistry/figures/abrikosov_graph.wls`: 2 maxima, 3 saddles, 1 minimum per cell); the Lean theorems (`lake build QtaimProofs`, `Check.lean --verify`: no sorry). What is argued: the field-theory statement for each sector and the graphs of the sectors other than the vortex lattice, which are not computed.

The sector content is the same as sections 3 to 9 of `essay-outside-lchem`, which were read by the Wolfram AI in four rounds (see `reviews/essay-outside-lchem.md`). The molecular-graph figure, the geometric-algebra section and the checks table were not read by a reviewer. A human or independent reading is still wanted.

Added later the same day: the spacetime figure (`beyond-chemistry/figures/spacetime_graph.wls`; fold at x = 0.762, t = 0.571, a = 1.257 found numerically; four-gradient events of an oscillating attractor) and section 9 on the topology of critical sets. Section 9 states standard Morse, Morse-Bott and catastrophe results without rederiving them; the hydrogenic 2p and 2s examples follow from the radial densities. None of it has been read by a reviewer.
