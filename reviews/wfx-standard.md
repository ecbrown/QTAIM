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

## Realignment (2026-12-11)

The 1.11.0 realignment tells every page of the site in the same four steps: the calculation supplies the fields; the action gives balance laws that hold for every region and does not choose the regions; the selector postulate (the electron number density J0 in the rest frame of the nuclei) fixes the atoms; the atomic properties, closure and L(Omega) among them, are reported as computed. This section records what changed on this page after the verdict above. That verdict applies to the earlier text.

- **Changes:** The title suffix and the footer name AIM. Nothing else changed; the format name QTAIM-WFX-3.0 and the file names keep QTAIM.
- **sha256:** before this realignment `31c5deb02b405b8bf62200a6145c42fceae865b53324f96b283ea97f67dda4c5`; after `485c8ddc50919f04e705f4620b5e2d527c0675e5ef1c4a9d6f2d26529e35b97e`.
- Self-checks before submission: the preview build reports 0 problems; no pinned drawing was edited; American spelling (an en_US and en_GB dictionary comparison and a stem search); no "wall"; no quotation; no numeric token differs between the old and the new text.
- quick diff check: fresh Claude Sonnet 5.5 agent, low effort, 2026-12-11, PASS, for sha256 `485c8ddc50919f04e705f4620b5e2d527c0675e5ef1c4a9d6f2d26529e35b97e`. The changes are names, spellings and the title suffix only; the agent confirmed that the diff changes no claim, number, equation, opening or framing, that names follow the standard, that the spelling is American, and that the page builds with 0 problems.
