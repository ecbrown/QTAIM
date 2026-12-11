# Review record: spacetime basin balances

Updated 8 December 2026. Page: `site/articles/research-spacetime-basin-balances.html`.

**Status: in review.** This record pins the current source and numerical artifacts. It is not an independent scientific review and does not authorize a status change. The page remains `in-review` in `site.json`.

## Source-author checks

- The article fragment parsed under `xml.etree.ElementTree` when wrapped in a root element. The source scan also found no raw exclamation mark, backtick outside `<code>`, `mathvariant="bold"`, or prohibited surface wording. These are author checks only; `build_site.py` was not run.
- The recorded RFwB Wolfram checks report `all_pass: true`, and the C17 free-Dirac oracle reports its local equation/continuity residuals and cap integrals. These are source-authored calculations, not independent verification.
- The QTAIM article source SHA-256 is `afd33f3331a510eec92a714062f35ac554130e35e3dadcd08de7d9f21caadba1`.

## Pinned RFwB artifacts

The numerical sources and outputs are in the RFwB worktree `/home/ecbrown/src/rfwb-spacetime-basin-balance` (branch `work/spacetime-basin-balance`, based at `d2fd1bb`). The hashes below identify the current working-tree files; they are not a released or independently reviewed dataset.

| Path relative to RFwB checkout | SHA-256 |
|---|---|
| `tools/research/spacetime_basin_balance/check.wls` | `81f6ddc3f2d2c1777af9f4e8eab6b8f83cc825c7104236e62c540c6fb129901f` |
| `tools/research/spacetime_basin_balance/wall_enclosure.wls` | `08a82986032351d57887bfdb292a6ad194d9692ac7c8eae361395939c8d80e92` |
| `tools/research/spacetime_basin_balance/free_dirac_oracle.c` | `2ba2ddd955c7d01bfabe49854db068c9fda1928fbb8e84f647fcb945529e8472` |
| `build/spacetime_basin_balance/check.json` | `509866bfa2803185af67f3fd9fb1ee0d96edc8bad9d3ca7e32985abe63d0a1ac` |
| `build/wall_enclosure.log` | `2d5a94abb7ea96c5fde19678f0c9b6a7c1a825a79167bb4cebac234aac9e349b` |
| `tools/research/spacetime_basin_balance/build/free_dirac_oracle.log` | `6c1a65d9b481d6d8ef1a008a71f0f2514312798634775301dc40633ac9998398` |
| `tools/research/spacetime_basin_balance/h2plus_dirac_time.c` | `5b7d5ada43db8df536d5537143c2a92d4efb7286a864de80458f23b90032b974` |
| `build/spacetime_basin_balance/h2plus_dirac_tube_12.json` | `dd531f614534cc95c7b47582e1b8e889c97876f74fbedec9375245d4595e8d30` |
| `tools/research/spacetime_basin_balance/finite_nucleus_h2pd.c` | `606cdfe077f0fa37a4cb10586866726370212f963219abb0ea68490cb9a99442` |
| `tools/research/spacetime_basin_balance/finite_nucleus_benchmark.md` | `c5babe2efee76d4438619fc5011b2d1a5de76924c72f95a5560b85258566c318` |
| `build/finite_nucleus/finite_nucleus_lihe_h2pd.json` | `a16161f6459ff0b37c78f722f6892388a48e39d3ecfa00e88c999a35d6a38e98` |
| `build/finite_nucleus/finite_nucleus_lihe_h2pd_fine.json` | `a353cca4aa1328720b6e796751386575844d4b89026b043297b2408add74472a` |
| `tools/research/spacetime_basin_balance/README.md` | `dc7dc8928c78a60b82180d4e7296fb120ad162ffb8183874eded79e670cc56ea` |
| `build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/combined_relaxed_grounded_p26.json` | `6717a7faee60350b9828ba8480e83734b0285f8d65785fece5406ae6f85fa2ca` |
| `build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/witt_grounded_audit.json` | `191567775a7230468ef75ff910e01391fbf116d5829b780c5edb5d8465e5791c` |

The [independently reviewed HD⁺ ground-state comparison](hdp-ground-state.md)
covers the stationary energy and pair moments. It does not review the
moving-basin claims here.

## Independent verification still required

- Re-derive the cap, side, relative-current, and source signs, including the observer/cap transformation caveat and the stress-energy channel conventions.
- Independently reproduce the exact free-Dirac density jets and verify the whole-box endpoint signs, positive radial curvature, unique branch, and speed bound with an independently checked enclosure method. The C17 quadrature and Wolfram interval output are author calculations.
- Recompute the molecular integrations and their truncation and quadrature errors independently. The H₂⁺ result is a bounded finite-basis segment; the LiHe local trace reuses the existing solver state and does not validate the full basin population.
- Check the cited page claims and the model limits against the source records. No self-consistent electron–field–nuclear calculation, whole-molecule convergence result, or complete ℒ<sub>chem</sub>/𝒢<sub>chem</sub> evaluation is established here.

Until those checks are completed and recorded by a reviewer who did not author the page, the page and this record remain in review.
