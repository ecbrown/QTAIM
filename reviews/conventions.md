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

2026-12-05, text corrected after the verdicts above (reviewed the same day, below), section 6: the momentum entry is written as chosen,
−σij − TijEM, with the Maxwell stress given, since momentum conservation requires the two stresses to enter with the same
sign (the sign of the library's Maxwell stress dyadic was checked against that formula); the scale row is stated case
by case (−¼∇jρ, −¼∇jΓMC, identically zero for the first-order Dirac density), zero flux of the whole of Γchem being a
proposed rule; and Γchem is called non-negative in that item. The other positivity statement of section 6 is unchanged
and stays under the banner. `review.status` was not changed.

2026-12-05, independent review (reviews/site-suite-2026-12-05.md) of the section 6 correction of the polymomentum item: the momentum entry and the sign of the Maxwell stress, the covariant-derivative condition, the scale row case by case, and Γchem non-negative. Passed. Not covered: numbers, citations and the page's other statements.
