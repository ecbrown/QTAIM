# AIM 1.11 development

1.10.0 is the natural-atom and IAS release, including the validated
integrator changes. See [RELEASE_1_10.md](RELEASE_1_10.md) for the shipped
scope and [HANDOFF.md, Part 1](HANDOFF.md#part-1-1110-campaign-checkpoint)
for the current resume point. The development branch carries the remaining numerical and
software work. It retains the full DIRAC goal of rerunning configured tests and
numbered examples, exporting the intended electronic state, analyzing
the WFX, and archiving the verified AIM result in HDF5.

## Electronic state identity

- Select the WFX state ordinal and density kind explicitly for verified
  analysis. Record the native root and symmetry separately, with the
  solver, Hamiltonian, geometry, and checkpoint provenance.
- Bind the native state, WFX, replay result, and AIM JSON/HDF5 archive
  with digests. Verify the selected density against native data. Exercise
  two roots in the same symmetry sector and require the check to reject
  a swapped export.
- For a dissociation scan, record the overlap or state-character evidence
  linking successive geometries. If the solver resolves only a degenerate
  subspace, record the subspace and the selected component or ensemble.

The first static regression uses fluorine COSCI roots 1 and 2 in symmetry
sector 17 (`1u`). Both standalone WFX files carry ordinal 1. Each exported
spinor 1-RDM agrees with its native checkpoint matrix entry for entry. The
strict packer rejects crossed root requests and HDF5 sidecars.

Use `tools/pack_dirac_wfx_aim.py --exact-state KIND:ROOT:SYMMETRY:WFX_ORDINAL`
to require state identity at packing time. The COSCI route takes its native
root manifest through `--state-source-receipt`. For LUCIAREL, use
`--state-checkpoint` when the native checkpoint is stored separately from the
replay. The AIM manifest and its HDF5 sidecar store the same identity,
including the native root, WFX ordinal, density kind, and source digests.

For an ordinary four-component SCF density, use
`tools/pack_dirac_wfx_aim.py --scf-reference-receipt` with a receipt from
`tools/verify_dirac_scf_reference.py`. The verifier requires an explicit
`--basis-helper` path to DIRAC's `dirac_to_expanded_wfx.py` and writes a v2
receipt identifying its schema, basename, and SHA-256. The JSON/HDF5 identity
records the occupation type (`SCF_REFERENCE` or `SCF_AOC_REFERENCE`), WFX
container, and native checkpoint, input, geometry, and capture digests. The
packer accepts legacy v1 receipts and transports optional verifier identity
fields when present. Normal packing and generic validation do not import the
optional verifier, basis helper, or solver.

For an unrelaxed DIRAC MP2 density, run
`python tools/dirac_mp2_state.py CHECKPOINT WFX`. The verifier maps the
native correlated 1-RDM into the WFX spinor basis and checks its matrix
against the selected WFX block. The three fresh MP2 natural-orbital tests
pass this comparison and have validated AIM HDF5 archives.

Use `python tools/dirac_ccsdg_lambda_state.py CHECKPOINT WFX` for the
selected unrelaxed CCSDG Lambda root. For H₂O₂, the exported 76-by-76
electron-sector matrix agrees with the native matrix within
\(5.21\times10^{-18}\), with trace 18. Substituting the SCF reference
matrix preserves the trace and fails the comparison by about 0.0344.
The verifier records the input digests and the explicit native and
exported matrix conventions.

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

The resumed campaign keeps a fresh-run ledger and leaves the earlier
coverage snapshot available for comparison. The first fresh numbered
replay is case 001, O₂. The WFX and native checkpoint carry the 4C-DHF
average-of-configuration reference used by `.RESOLVE`. The BK replay
integrated one of the two symmetry-related basins and passed HDF5
validation with raw population residual \(+3.38\times10^{-9}\)
electrons.

A separate native run from the original case 001 deck produced the
six resolved 4C-DC COSCI spinor 1-RDMs. All six selected WFX files
match their native checkpoint matrices and have individually verified
AIM archives. The two \(0_g\) roots differ by \(0.09447\,E_h\) in
energy and by \(4.0\times10^{-8}\) electrons per bohr³ in \(J_e^0\)
at their bond critical point. Both archives retain their explicit
small-component contributions. These replays used the hash-pinned
campaign library with full-spinor field construction and BK symmetry.

Fresh native DFT-COSCI captures for C, N, and F reproduce the official
energy checks. The 15 C, 20 N, and 6 F selected WFX densities agree
with their native spinor 1-RDMs within the matrix verifier's tolerance.
All 41 roots have strict AIM JSON/HDF5 archives. Crossed C and F roots
in the same symmetry sector fail matrix verification. The N root 1 WFX
also fails comparison with the F checkpoint's root 1 in the same
symmetry sector. These are state-identity and replay checks for the
tested Hamiltonians and densities.

The configured `dipole` test passed its native DIRAC reference checks
for BrH on 32 MPI ranks. The capture ties the executed binary, deck,
geometry, native checkpoint, and WFX to the archived AIM calculation.
Recombining the two basin dipoles and their charge-position terms gives
\(0.38930127\,e\,a_0\) along the bond, compared with the native DIRAC
value of \(0.38930442\,e\,a_0\). The raw population residual was
\(+1.58\times10^{-6}\) electrons.

The configured water `nqcc` test passed its native energy and quadrupole
checks. Its fresh BK replay archives three basins, with raw population
residual \(-2.11\times10^{-5}\) electrons at a \(2.5\times10^{-5}\)
electron tolerance. The campaign audit checks that residual in addition
to HDF5 integrity, topology, and basin convergence.

The Be KR-MCSCF retry recovered the selected 2C-X2C natural-spinor
density for native root 1 in irrep 1. The energy passed the configured
reference filter and the native gradient met its convergence tolerance.
The AIM HDF5 archive verifies four electrons with raw residual
\(+3.80\times10^{-8}\) electrons.

Cases 002 and 003 reproduce their original artificial X₂ WFX files
byte for byte. Their indexed graph and local certificates are available
for the unresolved topology search. A valid diagnostic HDF5 package,
small global residual, and Euler sum of one can all coexist with missed
critical points in this test. Keep these cases pending independent
topology review before accepting their basin integrals.

Cases 012–014 have fresh WFX, native checkpoints, and verified AIM
archives for four-component PBE methane, hydrogen, and carbon. The
methane topology has five nuclear attractors and four bond paths, with
raw population residual \(+5.50\times10^{-6}\) electrons. Numbered
entries 008–010 remain unresolved because their documentation gives
aliases, placeholders, or filenames without the corresponding input
decks. Case 011 requires a selected RELCCSD density for N₂.
Case 015 reuses the verified basin quadrature from case 012 after an
exact normalized-field match and a fresh topology check. Its archive
retains the projection invocation's own WFX and checkpoint lineage.

Both native water `basis_contraction` variants have separate verified
AIM archives. Their raw population residuals are each about
\(+8.81\times10^{-6}\) electrons. The four-component water
visualization test also passed with residual \(-1.57\times10^{-5}\)
electrons. The native `geo_opt_symm_xyz` methane result remains pending
because its final gradient exceeds its tolerance and its energy differs
from the DIRAC test reference. With the same executable, input, and
recorded OpenMP and MKL settings, the one-rank run passes the native
reference filter. Its final gradient norm is \(4.05\times10^{-6}\),
below the \(10^{-4}\) convergence threshold. Its AIM topology is under
review.

The selected four-component H₂O₂ CCSDG Lambda replay recovered four
nuclear attractors and three bond paths. BK integrated two symmetry
representatives and reconstructed all four basins. The 32-worker replay
took 274 seconds and passed with a raw population residual of
\(-4.50\times10^{-5}\) electrons at a \(5\times10^{-5}\) tolerance. The
HDF5 archive stores the unrelaxed Lambda density from the companion
native run. An orbital-relaxed gradient density requires separate
evidence.

The Minnesota-functional HF topology remains pending. Independent
sampling of the saved M05 field gives a meridional saddle at cylindrical
coordinates \((r,z)=(5.745708,-6.375912)\,a_0\), with relative azimuthal
density variation below \(7\times10^{-13}\) across 32 sampled angles.
This supports a near-axial stationary structure. Establishing a
stationary ring requires an exact rotational-symmetry certificate. The
campaign retains the isolated critical points and holds basin
integration while the degenerate search results are unresolved, even
when the Euler count is one.

## Integration and interoperability

- Validate exact spherical, axial, reflection, and permutation
  reductions and qualify difficult saddle charts and launch coverage.
- Compare per-basin populations and kinetic quantities with Multiwfn
  and critic2 at matched accuracy. Extend optional screening to
  derivative and topology validation before using it for basin decisions.
- Finish multiprogram state and archive qualification. Continue the
  full spacetime, transferability, and GPU milestones in their own
  research tracks.
