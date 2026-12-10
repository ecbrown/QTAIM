# AIM 1.11 development

The 1.10 release concentrates on the validated integrator changes.
The development branch carries the remaining numerical and software
work. It retains the full DIRAC goal of rerunning configured tests and
numbered examples, exporting the intended electronic state, analyzing
the WFX, and archiving the verified AIM result in HDF5.

## DIRAC campaign

The DIRAC campaign was stopped for the 1.10.0 cut on 2026-12-10. The stopped
runs include the X₂ case 003 BK probe, the magnetic FDE replay, the older
configured-test queue, and the two UF₆ replays. The campaign workspace retains
the saved inputs, logs, and completed archives for 1.11 development.

- Resume exact-state captures and basin replays, preserving
  source hashes, selected root, symmetry, Hamiltonian, and checkpoint
  lineage. Track the 210 configured tests and 254 numbered examples
  independently.
- Finish the COSCI, coupled-cluster, and EOM selected-state routes.
  Qualify any right-state density separately from a left/right response
  density. Track unsuccessful exports and topology-only results as
  incomplete.
- Continue PuO₂ and the sequential numbered run. Finish the topology
  and basin evidence for the X₂ examples and Pu 025. Add cases to the
  Zoo when their figures and provenance pass review.

The existing captures, receipts, and process controls are in the
`rfwb-dirac-examples` campaign workspace. The broader C integration
changes remain in the `codex/dirac-aim-integration` worktree for
reviewed integration.

## Integration and interoperability

- Validate exact spherical, axial, reflection, and permutation
  reductions and qualify difficult saddle charts and launch coverage.
- Compare per-basin populations and kinetic quantities with Multiwfn
  and critic2 at matched accuracy. Extend optional screening to
  derivative and topology validation before using it for basin decisions.
- Finish multiprogram state and archive qualification. Continue the
  full spacetime, transferability, and GPU milestones in their own
  research tracks.
