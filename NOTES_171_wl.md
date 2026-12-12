# 1.7.1: closing the Wolfram gaps (branch `fix171-wl`, from `v1.7.0`)

## Status at the merge into 1.11.0

The bindings of Part 1 are in `wolfram/QTAIMC.wl`. What changed at the merge:

- The atom and error records of `qtaim_integrate_basins_sym` and `_tol` are read as FFI records (`qtaim_atom_result`,
  `qtaim_basin_error`), so the platform ABI sets the layout and nothing assumes a little-endian byte order. Export 2
  below would still give a flat form.
- C1 below was fixed in 1.7.1 (`8b87f47`): `qtaim_integrate_basins_sym` integrates every atom whatever `sym_mode` and
  `unfold_full_orbit` are, and `n_unique_computed_out` is the number of atoms. The test asserts that contract.
- C2: `dV_surf` is still the placeholder 0 and `lambda_loc` is now NaN (see `qtaim_atom_result` in `include/QTAIM.h`);
  the bridge returns neither. The header gives `delta_pair_out` of `qtaim_integrate_basins_sym` no size and does not allow
  NULL; C 1.11.0 writes `n_atoms^2` zeros there, so the bridge supplies that buffer and returns none of it.
- Every thread default of the bridge is `$ProcessorCount` (the maintainer's decision, made in this merge for the older
  calls as well as the new ones), and every call that makes a context checks it (`newCtx`): a backend that C refuses
  gives a Failure and no call with a NULL context. The calls that took a spec, `qtaimCIntegrateDensityBasinsFlowSym`
  included, take a handle.
- The tests are `wolfram/TestQTAIMCallingCFiles.wls`, registered as `stack3_wolfram_files_handles`; the big calling
  test no longer reads them.

## Part 1: FFI bridge (`wolfram/QTAIMC.wl`)

No C export was added and no C file was edited.

Added:

- Wavefunction handles: `qtaimCLoadWfn` (`.wfn`, Wide-WFN, `.wfx`), `qtaimCCreateWfn`, `qtaimCDestroyWfn`,
  `qtaimCWithWfn`. Every `qtaimC*` call that took a spec also takes a handle.
- Information and pair density: `qtaimCWfnInfo`, `qtaimCXCInfo`, `qtaimCSetRHFExchangeCumulant`,
  `qtaimCSet1eExactCumulant`, `qtaimCSetCumulantModes`, `qtaimCSetActive2RDM`, `qtaimCSetXCMetadata`.
- Writers: `qtaimCWriteWideWfn`, `qtaimCWriteWFX3`.
- Bond paths: `qtaimCTraceBondPath`.
- Basins: `qtaimCIntegrateBasinsSym`, `qtaimCIntegrateBasinsTol`.
- Certification and refinement were already bound (`qtaimCCertifyCriticalPoint` calls `qtaim_certify_cp_flat`, which
  is `qtaim_refine_and_certify_cp` with flat output); it now takes handles too.
- Refusals: the bridge now returns `Failure` when `qtaim_wfn_create_gto` returns NULL (before, the NULL handle went
  on into the next call), and checks array shapes that C has to trust (spec arrays, points, seed, direction,
  attractors, active 2-RDM sizes and reference-orbital rows).
- Tests: `wolfram/TestQTAIMCallingCFiles.wls` (see the status above).

Exports that would be needed for a clean binding (not added; maintainer's call):

1. An accessor for the nuclei of a handle (charges and coordinates). A loaded file's geometry is now read back through
   a temporary Wide-WFN: coordinates are exact, charges have 10 decimals.
2. Flat forms of `qtaim_integrate_basins_sym` and `qtaim_integrate_basins_tol`. The bridge reads
   `qtaim_atom_result` and `qtaim_basin_error` as FFI records laid out by the platform ABI (in the branch as first
   committed, by position in 19 and 4 eight-byte slots, which assumed a 64-bit little-endian ABI). The `_sym` decoding
   is tested bit for bit against `qtaim_integrate_basins_flat`.

Public exports the bridge does not bind: linear algebra (`qtaim_dgemm`, `_dsyev`, `_hermitian_eig`, `_quat_eig`,
`_cholesky_solve`), `qtaim_eval_ao_jet`, `qtaim_md_int2e_full`, raw-primitive, caveman, sector-plugin and EDF
constructors (`qtaim_wfn_create_raw_prims`, `_from_caveman`, `_from_sector_plugin`, `_set_edf_primitives`),
`qtaim_wfn_load_wfx` (covered by `_load_file`), the struct forms of calls bound through their flat forms,
`qtaim_find_critical_points` and `qtaim_search_critical_points_source`, the `mv44` operations,
`qtaim_compton_povm_weight`, `qtaim_resolve_horizon_lambda_c`, the context queries and custom executor,
`qtaim_has_openmp`, `qtaim_select_kgrid_auto`, `qtaim_crystal_from_caveman` and `_eval_density_batch`. The integral
engine is bound in `QTAIMIntsC.wl`.

## Findings

### C1 (wrong results, serious): maximal symmetry copies atoms that are not equivalent

`qtaim_check_mol_op` (`src/qtaim_sym_crystal.c:31`) accepts an operation if the nuclei map onto each other and the
density agrees at two points near the centroid, to `1e-10 (1 + rho)`. Where the density there is below about 1e-10
the test passes for any density. `qtaim_integrate_basins` (and `_flat`, `_zero_ode`, which use
`QTAIM_SYM_MAXIMAL`) then copies one atom onto the other.

Reproduction (v1.7.0, through the FFI): two protons 20 bohr apart, one s Gaussian of exponent 0.65 on each, one
electron entirely on the first (`noC = {{1, 0}}`), `qtaimCIntegrateBasinsSym[spec, 10, 16, 20, 0, mode, 1, 2, 4]`:

| mode | status | N | sum N - N_el | unique atoms |
| --- | --- | --- | --- | --- |
| 1 (maximal, the default) | 0 | {1.0000000000000002, 1.0000000000000002} | +1.0000000000000004 | 1 |
| 0 (C1) | 0 | {1.0000000000000002, 8.6e-59} | 2.2e-16 | 2 |

The call returns `QTAIM_OK`. The same two-point test defines the mirror planes that guard the ascents
(`qtaim_wfn_detect_mirror_planes`; natively `detectMirrorPlanesWL`, which mirrors it) and the mirror disk of the
zero-ODE surface solver; whether those give wrong numbers on such a density has not been tested. Not fixed here
(`src/qtaim_sym_crystal.c` is outside this branch's task).

### C2 (placeholder outputs)

`qtaim_integrate_basins_sym` fills `delta_pair_out` with zeros (`src/qtaim_sym_crystal.c:277`), and every
`qtaim_atom_result` has `dV_surf = 0` and `lambda_loc = N` (0 for one electron) (`src/QTAIM.c:2129-2130`), whatever
the pair density. The header describes them as a surface flux and a 2-RDM localization index. The new bridge calls do
not return them. (The flat rows carry the two values in columns 13 and 14; the bridge never returned those.)

### Bond paths, C and Wolfram

- Both orient the starting eigenvector by atom 2 minus atom 1. For a bond perpendicular to that axis the meaning of
  `direction_sign` is left to the eigensolver.
- `direction_sign = 0` meant `+1` in C and "start at the bond point" natively; one atom made the native routine
  index a second one. (Native side: see Part 2.)
