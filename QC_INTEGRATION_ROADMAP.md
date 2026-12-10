# Quantum chemistry integrations for AIM

Develop each integration on the maintainer's `qtaim` branch, with the official solver repository as `origin`.
Keep the official Git history so later upstream changes can be merged and checked against the same native-state controls.

| Solver | First qualification | Export and state evidence |
| --- | --- | --- |
| [NWChem](https://github.com/nwchemgit/nwchem) | All-electron water SCF, followed by a separate ECP case. | Start with [AIMFILE](https://github.com/nwchemgit/nwchem/wiki/Properties). Check WFX against the matching native density and record whether an ECP export includes electron-density functions for its removed core. |
| [Octopus](https://gitlab.com/octopus-code/octopus) | One field-driven molecule with a moving interatomic surface. | Save time-resolved native density and current, the initial state and driving field, the grid and boundaries, and the current convention. Archive the moving surface, cap terms, fluxes and sources with the integrated balance. |
| [ChronusQ](https://github.com/xsligroup/chronusq_public) | Compare a matched four-component molecular state with DIRAC. | Export the native spinor 1-RDM or equivalent natural spinors. Check component order, large and small components, normalized trace, picture change where applicable, and pointwise \(J_e^0\). |
| [CNEO PySCF](https://github.com/theorychemyang/pyscf) | A shared-proton control with independently checked electronic and proton densities. | Export a WFX for the electronic sector and bind it to the native, separately normalized nuclear density matrices and their bases. Preserve species and isotope labels, masses, and the precise weighting used to construct the AIM field. |
| [Quantum ESPRESSO](https://gitlab.com/QEF/q-e) | fcc Au compared with an all-electron Elk calculation at matched lattice and functional settings. | Preserve the native plane-wave or reconstructed PAW density with the cell, k-point weights, occupations, cutoffs, density convention and core treatment. Report grid refinement and each field's normalization. |
| [Psi4](https://github.com/psi4/psi4) | A molecular coupled-cluster state with an independently evaluated native density. | Export WFX from the chosen native 1-RDM or its natural orbitals and occupations. Preserve its relaxation convention, orbital ordering and metric. Check it against the solver's pointwise density. |

## Two ways to run AIM

- **Standalone and archival.** Write [QTAIM-WFX-3.0](CONVENTIONS.md) when the native representation can be
  expressed faithfully. Store the solver input, native checkpoint, state identity and exported field together.
  For real-space and plane-wave solvers, preserve the native numerical field with its mesh, units and boundary
  conditions. Report any Gaussian WFX conversion separately with measured representation errors.
- **In process.** Link the solver to the [C17 ABI](include/QTAIM.h) through shared or static libqtaim, or build the
  generated C17 amalgamation in the host. Gaussian and spinor adapters can pass supported native data directly to
  `qtaim_wfn_create_gto` or `qtaim_wfn_create_raw_prims` and run the C analysis without file or Python I/O.
  `qtaim_wfn_write_wfx3` can serialize a compatible handle. A native numerical density can supply the
  `qtaim_density_source` callback for molecular critical-point search. Qualify periodic grids, basin integration
  and spacetime observables against their own boundary and field requirements.

## State verification

1. Record the solver revision, Hamiltonian, method, geometry, basis and core model. Identify the actual solver
   state, including the root, symmetry, or declared ensemble and weights. Label transition and response densities
   by their endpoints or perturbations. For a dissociation series, track roots between geometries by overlap.
2. Preserve the native 1-RDM, natural orbitals and occupations, or native field and the data needed to reconstruct
   it. Check particle counts and trace in the appropriate metric. For spinor or multicomponent observables, check
   the component or species contributions and conventions individually.
3. Compare native and AIM density values at independent probes. Check derivatives and currents when the intended
   observable requires them. Where both integrations exist, use the same solver state to check the WFX and direct
   C routes against each other and against the native probes.
4. Bind the checkpoint, field, state identity, AIM library, and checks by digest. Store the raw topology, basin
   convergence, population residual and other computed observables in the AIM JSON or HDF5 result.

These are qualification targets. Each solver and state class earns coverage when its native-state and AIM evidence
passes these checks.
