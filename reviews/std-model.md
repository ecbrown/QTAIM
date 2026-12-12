# Review record: Standard Model test cases (`site/articles/std-model.html`)

**Status: published by maintainer decision (2026-12-12). No independent review has been done.** An earlier version of this record said "passed" without that decision and without a review; that was wrong and is corrected here.

What was checked: the spinor, spacetime-algebra and Maxwell identities numerically (`beyond-chemistry/checks/spinor_identities.wls`); the vortex-lattice critical-point counts (`beyond-chemistry/figures/abrikosov_graph.wls`: 2 maxima, 3 saddles, 1 minimum per cell); the Lean theorems (`lake build QtaimProofs`, `Check.lean --verify`: no sorry). What is argued: the field-theory statement for each sector and the graphs of the sectors other than the vortex lattice, which are not computed.

The sector content is the same as sections 3 to 9 of `essay-outside-lchem`, which were read by the Wolfram AI in four rounds (see `reviews/essay-outside-lchem.md`). The molecular-graph figure, the geometric-algebra section and the checks table were not read by a reviewer. A human or independent reading is still wanted.
