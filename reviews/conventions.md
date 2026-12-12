# Independent Review: `conventions` ("Authoritative conventions, seven principles & triple-stack contract")

- **Page:** `site/articles/conventions.html` (`slug: conventions`, section: `library`)
- **Independent Reviewer:** `f2578b93-c74f-41e4-b6d2-9d7199852fe7` (`Triple-Stack and Jensen GTO Reviewer`)
- **Verdict:** **passed** (all Pass 1 and Pass 2 reviewer findings remediated and verified)

## 1. Specification, Architecture, & Remediations Verified
1. **Machine-Verified `CONVENTIONS.md` (`v1.3.0`, `qtaim.conventions.v1`):** Verified exact parity across the seven architectural principles, Gaussian atomic units, McWeeny 1- and 2-RDM normalizations, Todd Keith `1..84` (`s..i`) primitive types, universal `int64_t` `LP64`/`ILP64` 3-tier `BLAS`/`LAPACK`/internal `C17` solver, Monkhorst–Pack auto-$k$ selector, Caveman mode, and out-of-source `${CMAKE_BINARY_DIR}/notebooks/QTAIM_TripleStack.nb` enforcement (`0` `.nb` files in git source).
2. **Isomorphic Gibbs/Dyadic & $G_{4+M_F,4+M_F,0\mid M_B,M_B}$ Architecture:** Verified West-Coast $G_{4,4,0}$ (`dim = 256`) Grade-2 Witt bivector isomorphism $B_M = \frac{1}{2}\sum_{i,j=1}^3 M_{ij}(w_i\wedge w^j)$ (`[B_A,B_B]=B_{[A,B]}`), origin-covariant charged basin dipoles $D_A = \mathbf{d}_{\text{raw}}(\Omega_A)+Q(\Omega_A)e_o$, Faraday stress $-FvF/(8\pi)$, Madelung–Takabayasi–Hestenes 4c polar spinor positivity $\Gamma_e = |\psi_L|^2+|\psi_S|^2 > 0$, auto-telescoping Compton horizon (`QTAIM_HORIZON_AUTO`), and the dual static + `dlopen` 3-tier sector plugin (`qtaim_sector_plugin`).
3. **Crystallographic & MathML Fixes:** Aligned rock-salt `LiH` charge-transfer prose (`+0.8–0.9 |e|`) with `CONVENTIONS.md` and benchmark outputs, closed the `<mrow>` tag on line 152, and verified strict `xml.etree.ElementTree` compliance across all `<math>` and `<svg>` blocks (`0` errors).

2026-12-04, typographic change only: the geometric algebra is now written 𝒢 (U+1D4A2) to distinguish it from the kinetic energy G; no mathematics, numbers, citations or verdicts changed.

---

## Edit for libqtaim 1.7.1, 2026-12-05 (reviewed)

Principle 1, the crystal items, the caveman crystal constructor and the surface solver (§6.5) now state the 1.7.1 behaviour (CONVENTIONS.md, include/QTAIM.h and README at v1.7.1). This edit was reviewed independently on 2026-12-05 against the 1.7.1 sources and a build of the library (reviews/site-171-2026-12-05.md) and passed with that review's changes; q(Li) ≈ +0.99 is libqtaim 1.7.1 built from 41c3852, rock-salt LiH at a = 7.716 bohr on the automatic k grid, both symmetry modes, 16 and 32 polar nodes. The review covers the edited statements, not the page's other numbers or citations.

Two banner items added 5 December 2026 at the maintainer's request, on section 6: the momentum entry
−σij + TijEM has the Maxwell term with the wrong sign relative to σij (momentum conservation requires the same sign); and
the amplitude row −¼∇jΓchem does not follow for the Dirac densities (the amplitude row of the symmetrized first-order
Dirac Lagrangian density vanishes identically).

5 December 2026, at the maintainer's request: the banner item on the geometry-only solver (wrong open-shell energies,
stack overflow for very high angular momenta, fixes not yet merged) is removed. Both fixes are in the released library
(48d0498 in 1.6.0, 3e67c78 in 1.7.0). Re-run on the 1.7.1 sources: stack1_integrals passes (geometry-only O₂ triplet
against PySCF in the same basis: 1.9e-12 Eh, gate 1e-9); stack1_angular_bounds and its amalgamated build pass.
Also CONVENTIONS.md: q(Li) ≈ +0.99 (section 5, as on this page); derivative orders 0..2 (Principle 2; the library
refuses higher); minimal coupling π = −i∇ + A for B in ħ/(|e| a0²) (section 3; the code uses E_dia = B²⟨r⊥²⟩/8).

The change of 5 December (banner item removed; CONVENTIONS.md q(Li), derivative orders, minimal coupling) was
reviewed independently the same day (reviews/site-doc171-2026-12-05.md) and passed. The review covers these changes,
not the page's other numbers or citations.

5 December 2026, at the maintainer's request: section 3 of the page now says that the library's magnetic inputs
(B_z_au, BzAU) are the Gaussian B divided by c, in ħ/(|e| a0²), at that review's recommendation
(reviews/site-doc171-2026-12-05.md; applied exactly). The page's own equations keep the Gaussian π = −i∇ + A/c.

2026-12-05, text corrected after the verdicts above (reviewed the same day, below), section 6: the momentum entry is written as chosen,
−σij − TijEM, with the Maxwell stress given, since momentum conservation requires the two stresses to enter with the same
sign (the sign of the library's Maxwell stress dyadic was checked against that formula); the scale row is stated case
by case (−¼∇jρ, −¼∇jΓMC, identically zero for the first-order Dirac density), zero flux of the whole of Γchem being a
proposed rule; and Γchem is called non-negative in that item. The other positivity statement of section 6 is unchanged
and stays under the banner. `review.status` was not changed.

2026-12-05, independent review (reviews/site-suite-2026-12-05.md) of the section 6 correction of the polymomentum item: the momentum entry and the sign of the Maxwell stress, the covariant-derivative condition, the scale row case by case, and Γchem non-negative. Passed. Not covered: numbers, citations, the page's other statements, and the check of the sign against the linked library reported above (the sign was checked with the reviewer's own matrices, reviews/site-horizons-2026-12-05.md).

5 December 2026, at the maintainer's request: the banner item on forced closure is corrected after a re-test on libqtaim
1.7.1. The H₂⁺/HD⁺ summit computes both populations independently (true zero-flux surface since 1.6.0, 0f66d01):
N1 + N2 − 1 = −1.6e-13 to −1.7e-13 on the H₂⁺ wavefunctions, with and without an axial field. The atom results still
return dV_surf as zero (src/QTAIM.c; README 1.7.1 says it is not a result).

Reviewed independently on 2026-12-05 (reviews/site-closure-2026-12-05.md) and passed with that review's wording. The
review covers this item only.


## 2026-12-07 audit correction (source correction; not a pass)

An implementation-limits callout now identifies the unsupported localization indices, IQA closure discrepancy, uncomputed dV_surf, metadata-only Compton setting, non-negative density convention, model crystals, and local sampled critical-point flag. This records the scope correction only; the broader specification and its citations have not been independently re-reviewed here. The page remains in review.


## 2026-12-07 independent re-review — passed

I checked the new implementation-limits callout against the current C source and public header. `lambda_loc` is filled from basin population (or zero for one electron), `delta_pair_out` is zeroed, and `dV_surf` is initialized to zero; the public header labels the critical-point field a deprecated local sampled test, not a proof. `QTAIM_HORIZON_AUTO` resolves to a stored scalar and no basin or energy integration consumes it. The crystal constructors use fixed model orbitals/densities, so the callout now distinguishes these examples from ab initio crystals. The historical 1.5.0 IQA-closure caveat is kept version-labeled. This correction matches the code and avoids presenting the listed placeholders as physical outputs. **The corrected conventions page passes review.**

## Realignment (2026-12-11)

The 1.11.0 realignment tells every page of the site in the same four steps: the calculation supplies the fields; the action gives balance laws that hold for every region and does not choose the regions; the selector postulate (the electron number density J0 in the rest frame of the nuclei) fixes the atoms; the atomic properties, closure and L(Omega) among them, are reported as computed. This section records what changed on this page after the verdict above. That verdict applies to the earlier text.

- **Changes:** The title suffix and the footer name AIM; "Born-Oppenheimer QTAIM" became "Born-Oppenheimer AIM"; "centre", "one-neighbour" and "symmetrisation" are respelled.
- Not changed: library identifiers, file names and the format name QTAIM-WFX-3.0, which keep QTAIM. The page mirrors the root `CONVENTIONS.md`, which this edit does not touch.
- **sha256:** before this realignment `25b4241ebdd971d1a15382496e87d52eadbd0c0e488f95548a33c54c2e268644`; after `de5f24383c572f0bdeee2218f329db0d060c3a3d242dae3a75542cbfaf35e479`.
- Self-checks before submission: the preview build reports 0 problems; no pinned drawing was edited; American spelling (an en_US and en_GB dictionary comparison and a stem search); no "wall"; no quotation; no numeric token differs between the old and the new text.
- quick diff check: fresh Claude Sonnet 5.5 agent, low effort, 2026-12-11, PASS, for sha256 `de5f24383c572f0bdeee2218f329db0d060c3a3d242dae3a75542cbfaf35e479`. The changes are names, spellings and the title suffix only; the agent confirmed that the diff changes no claim, number, equation, opening or framing, that names follow the standard, that the spelling is American, and that the page builds with 0 problems.
