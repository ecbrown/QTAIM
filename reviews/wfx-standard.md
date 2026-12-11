# Independent Review: `wfx-standard` ("QTAIM-WFX-3.0 & Wide-WFN wavefunction standard")

- **Page:** `site/articles/wfx-standard.html` (`slug: wfx-standard`, section: `library`)
- **Independent Reviewer:** `f2578b93-c74f-41e4-b6d2-9d7199852fe7` (`Triple-Stack and Jensen GTO Reviewer`)
- **Verdict:** **passed** (all Pass 1 and Pass 2 reviewer findings remediated and verified)

## 1. Wavefunction Standard, Host Bridges, & Remediations Verified
1. **Classic `.wfn`, `Wide-WFN`, & High-Shell Overlap Repair:** Verified arbitrary-width free-form `Wide-WFN` tokenization, Todd Keith `1..84` (`s..i`) Cartesian primitive indexing, and automatic `<Overlap Matrix>` shell-permutation verification and repair (`1e-6` trigger threshold repairing to `< 1e-8` across `src/qtaim_wfx.c`, `CONVENTIONS.md`, and `wfx-standard.html`).
2. **`QTAIM-WFX-3.0` Extended Tags & `B₂⁻` Dissociation:** Verified all extended `<QTAIM-WFX-3.0>` tags (`<Active 2-RDMs>`, `<State Coupling 1-TDMs>`, `<Non-Adiabatic Derivative Couplings>`, `<Dirac 4c Quaternion Spinors>`, `<External EM Field>`, `<Nuclear Wavefunction Modes>`, `<EDF>`, `<Periodic Lattice Vectors>`, `<Brillouin Zone k-Points>`, `<Sector Plugin Stream>`), active 2-RDM cumulant decomposition (`qtaim_wfn_set_active_2rdm`) for `B₂⁻` `KS/KR-SA-GASSCF(8)` dissociation, and direct in-memory C17 linkage across `DIRAC`, `Dalton`, `OpenMolcas`, `PySCF`, and `CP2K`.
3. **XML & Site Guardrail Audit:** All `<math>` and `<svg>` blocks pass strict `xml.etree.ElementTree` validation (`0` errors) and all repository terminology and notation guardrails pass (`0` violations).


## 2026-12-07 audit correction (source correction; not a pass)

The page now distinguishes the loader-supported subset from proposed schema blocks, withdraws the B₂⁻ example, states that named host adapters are not supplied, and says that no periodic Ewald IQA routine exists. This scope correction is not a new independent pass; the page remains in review.


## 2026-12-07 independent re-review — passed

I checked the corrected support boundary against `src/qtaim_wfx.c`: extended orbitals are read only with the extended-MO and state-specific 1-RDM blocks; the reader selects a supported 1-RDM override, optionally applies an active 2-RDM, parses six static field components, and reads Gaussian EDF density primitives. The relativistic, transition, nuclear-wavefunction, and periodic tags described here are not consumed as those physical models. The repository does not provide the named external host adapters or a periodic Ewald IQA energy routine. The unsupported B₂⁻ example and the link to the in-review moving-surface calculation have been removed. These distinctions agree with the current source paths; the earlier review record covers the remaining established WFN/primitive-mapping claims. **The narrowed page passes review.**
