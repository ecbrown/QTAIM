# Code review of the 1.11.0 code since v1.10.0 (2026-12-11)

`/code-review high`, run by the maintainer on 2026-12-11 against `dev-1.11.0`. Ten findings, most severe first.
The review ran without a separate verification pass. "Spot check" records what was checked against `v1.10.0`
afterwards; unchecked findings remain reviewer claims. `/ultrareview` could not run on this range: the diff since
`v1.10.0` is 15,039 changed lines, and the code alone is about 8,500, over its 8,000-line limit.

## Findings that change results relative to 1.10

2. **`src/qtaim_wfx.c:1187` — the default loader can drop the pair density.** When the preferred 1-RDM is
   `ZVEC_RELAXED`, or the `<2RDM Block>` ordinal differs from the chosen `<RDM Block>` ordinal, the pair density is
   marked unavailable and `no_exchange` set, with `QTAIM_OK` returned. IQA and exchange outputs then change or
   disappear without an error. Spot check: the new `state == wfx_state` gate is present; the default-load path is not
   fully traced.
3. **`src/qtaim_wfx.c:577` — `qtaim_wfx_select_rdm` is strict for ordinary loads.** A `<RDM Block>` header that is not
   exactly `<ordinal> <kind>` on its own line now fails the whole load with `QTAIM_ERR_PARSE`, including headers with
   an extra dimension token that 1.10 accepted. Spot check: several `QTAIM_ERR_PARSE` returns are not limited to
   explicit state selection (`want_state`).
5. **`src/QTAIM.c:1279` and `:1976` — the occupation cutoff changed for every caller.** `fabs(occ) < 1e-16` became
   `occ == 0.0` in the density and log-density paths, so occupations of order 1e-17 and below now enter ρ, ∇ρ, G and
   K. Results shift in the last digits relative to 1.10, and the Wolfram reference was not changed to match.
   Spot check: confirmed in both places.

## Symmetry and honest output

4. **`src/qtaim_basin_flow.c:1177` — projected partner basins look like independent results.** They copy the
   representative's N, G, K, L, convergence and error estimates, and are summed into `sum_N`, `sum_L`, `max_abs_L` and
   `n_unconverged_basins`. In symmetry mode the population sum is then not an independent closure check.
1. **`src/qtaim_wfx.c:114` — a failed `qtaim_wfn_set_edf_primitives` leaves a stale symmetry certificate.** The EDF
   terms are cleared before the inputs are validated, and an error return skips the mirror and signed-permutation
   detection. A later MAXIMAL-symmetry integration can copy basin results onto attractors that no longer match.
6. **`src/qtaim_sym_crystal.c:676` — symmetry detection reruns on every Hermite rebuild.** One WFX load rebuilds
   several times, so large files repeat up to 48 signed-permutation proofs per rebuild, even when symmetry is never
   requested.

## The state-identity tools

7. **`tools/verify_dirac_scf_reference.py` and `tools/pack_dirac_wfx_aim.py` — numerical checks in Python.** The
   verifier rebuilds orbitals, 1-RDMs, density probes and phase-gauge checks in NumPy, and the packer re-diagonalises
   the COSCI spectrum. `AGENTS.md` says numerical analysis uses the C17 library and the Wolfram reference and bridge.
   This needs a maintainer decision: port the checks, or approve and record an exception in `CONVENTIONS.md`.
   Spot check: the packer does not re-diagonalise; it rebuilds the matrix from a recorded eigensystem and checks the
   residual. Decision (2026-12-11): port the checks to C and Wolfram.
8. **`tools/verify_dirac_scf_reference.py:178` — the basis helper runs in-process.** `--basis-helper` executes an
   arbitrary file with `exec_module` and prepends its `utils` directory to `sys.path`, which can shadow later imports.
9. **`tools/pack_dirac_wfx_aim.py:1144` — null or missing COSCI provenance fields raise `TypeError`.** Callers handle
   only `ValueError`, so malformed input produces a traceback instead of the strict-gate message.
10. **`tools/pack_dirac_wfx_aim.py:73` — `str.isdecimal()` accepts non-ASCII digits** in `--exact-state` selectors,
    which are later compared with ASCII identity strings.
