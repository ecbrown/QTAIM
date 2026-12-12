# Independent Review: `glossary` ("Glossary")

- **Reviewer:** an AI reviewer (OpenAI Codex, model gpt-6-astra at ultra reasoning effort), independent of the page's
  author (Claude). Not a human review.
- **Date:** 2026-12-11
- **Page:** `site/articles/glossary.html`
- **Verdict:** **passed**, for sha256 `291819a24b2d2ccdd4b28b45d8184d20058b3c5b2798b093dea7e31b26908370`.
- **First round:** changes required (18 findings), for sha256 `1e81e1ce9f8ef6c29752a4d5516b113b257537d2b007144b6e35f49582e50324`.
- **Second round:** 16 of 18 resolved, for sha256 `86777491029948de2d4ec38899f6d08f99978a76981d9c312c267a309774c394` with the gallery figure corrected; findings 2 and 14 open.
- **Third and fourth rounds:** finding 2 resolved, then finding 14; no other change; passed.

## Scope

The site's gate: the page's mathematics re-derived, its numbers checked against the data, its citations checked, and
the writing rules of AGENTS.md applied. Supporting material given to the reviewer: the argon calculation (PySCF script,
the libqtaim evaluation program and its output), the TikZ sources of all six figures, the two source pages of the
reused figures with an existing review record, the register of postulates with the annotations and the Lean module on
the determination of atoms, and the library header.

## Findings of the first round and their resolution

1. Figures: the argon figure is a stand-in SVG in the source, swapped by the build for the compiled TikZ (checked);
   the fourteen-molecule figure was the worldtube drawing, mislabeled in its source page, and is now the compiled
   gallery. Resolved.
2. H2+ caption: basis, stretched vertical scale, cylindrical radius of the area, and the break at the appearance of
   the defining saddle, from the source page's Figure 8; the transport formula limited to regular boundary motion.
   Resolved in the third round.
3. Structure changes: by degenerate critical points or by reconnection of gradient paths. Resolved.
4. Non-nuclear attractors as atoms; bond paths to attractors; multipole origins. Resolved.
5. The selector as a flow; a different field can give a different partition. Resolved.
6. The constant-shift argument's hypotheses (fixed region of finite positive volume, integrable density) and limits.
   Resolved.
7. The stress formula for exact stationary nonrelativistic states. Resolved.
8. Nonrelativistic current and kinetic energy densities without a vector potential; the equilibrium Coulombic virial
   theorem, an estimate for approximate wavefunctions. Resolved.
9. Conventions: real basis functions, J0 for many electrons, time-reversal invariance for Kramers pairs, nuclear
   repulsion in the potential energy surface. Resolved.
10. Pair-density normalization. Resolved.
11. Relaxed and unrelaxed densities by method. Resolved.
12. Maxima of the negative Laplacian and their association with electron pairs. Resolved.
13. Lipschitz uniqueness of gradient paths; the separatrices in the toy caption. Resolved.
14. The Poincare-Hopf relation as a check: hypotheses including the inward gradient on large spheres; a mismatch
    flags an incomplete or inconsistent inventory. Resolved in the fourth round.
15. The worldtube's caps; the operation of the proposed algebra marked as not yet defined (the maintainer kept the
    notation). Resolved.
16. The calling workflow, not the library, rejects a mismatched state. Resolved.
17. Full titles of two references. Resolved.
18. A neutral opening question (the maintainer's choice). Resolved.

## Checked and found correct (reviewer's list, abridged)

The kinetic energy densities and their difference, L(Omega) by Gauss's theorem, the regional virial relation with the
surface term; density normalization and occupation bounds; the Reynolds transport sign; Hessian rank and signature,
the four critical-point types, ellipticity, the Poincare-Hopf values 1 and 0; the space-time algebra's metric; the
nonnegativity and distinction of Gamma_MC and Gamma_e; the determination entry's hypotheses and the peak-maximum
distinction; the library statements against the header. Argon: sign changes at 0.054374, 0.204294, 0.346006,
0.951055 and 1.453343 bohr, matching every caption value; the TikZ curve and bands match the data. Li2 at 5.051 bohr,
RHF/def2-TZVP, the midpoint maximum and three basins; the toy function's maxima and separators at x = -1 and 1; the six
H2+ profiles; all fourteen gallery tuples, each with n - b + r - c = 1. Citations: authors, journals, volumes, pages and
years of all eight references; American spelling, names rather than codes, boundary terminology, no quotations, no
exclamation marks, XML parsing, unique identifiers, SVG colors.

## Not verified

The argon energy and program version beyond the recorded scripts and output (PySCF was not available to the
reviewer); regeneration of the Li2, gallery and H2+ calculations, which rest on their source pages' reviews; passage-
level attribution to the three books, which were not available; a fresh Lean build.

## Change after review (2026-12-11)

The caption of the Li2 gallery figure said "the molecule has three basins". Its source, Gradient Flows: Bond Paths,
reports 3 attractors and 2 bond points among the points found and says that a grid search is not a proof that nothing
was missed. The caption now says that the three attractors found give three basins and that the search does not prove
that nothing was missed. Found by the Codex review of the selector page; no number changed.

The entry "Punctured basin" said that the inner spherical boundary contributes a flux "until the limit ε → 0 is shown
to remove it", while the article it summarizes, Punctured Basins and Green's Identities, finds a nonzero limit. The
entry now says that the inner boundary is retained until its flux limit has been evaluated, and that the limit need not
vanish (wording from the Codex review of that article, 2026-12-11). No number changed.

The entry "Determination of the atoms" said "as proved in Lean" for the whole statement. For 1.11.0 only the 17
recorded headlines may be called proved in Lean (lean/approvals.json). The basin identification it states is headline
33, not yet recorded, while the uniqueness up to a set of zero volume is the recorded headline 15
(Determination.ae_unique). The entry now says that Lean checks the proofs and that the uniqueness is an approved
headline. No number changed.

The entry on the action's value over a region labeled two statements "Proved:". The added-constant statement is the
recorded headline 18 (Determination.exists_const_regional_value) and keeps the label. The vanishing of the first-order
Dirac matter Lagrangian on solutions (Bridge.lagrangian_zero_of_diracAt, headline 19, with the regional zero of
headline 23) is not recorded, so the entry now says that Lean checks its proof and that it is not yet an approved
headline. Found by the question pages' review, 2026-12-11. No number changed.

## Change at the site merge (2026-12-12): the entry "Madelung–Takabayasi–Hestenes decomposition"

Pages use the abbreviation MTH (the ladder table of `qa-particles-in-g`, `research-beyond-dyadics-ga44`, `research-lagrangian-ga44`, `research-oneelec-surfaces`), which neither McQuarrie (2008) nor Bader (1990) defines, so the glossary had no entry for it (raised by the readers of `qa-particles-in-g`, whose ladder table uses it). The entry is new, in part 2 after "Space-time algebra", with an index entry and three references.

- **What it says:** Madelung's amplitude-and-phase form of a Schrödinger wavefunction, and its relativistic counterpart for an even element ψ of the space-time algebra: ψψ̃ = σ + ωI with I = γ₀γ₁γ₂γ₃ and I² = −1, ρ₀ = (σ² + ω²)^½, β = atan2(ω, σ), ψψ̃ = ρ₀e^{Iβ}, and, where ρ₀ > 0, ψ = ρ₀^½e^{Iβ/2}R with R a rotor. The note "In this project" names `qtaim_dirac_polar_mth`, says that it returns σ, ω, ρ₀, β, R, the number four-current and Γe = J⁰ = ψ†ψ, that ρ₀ ≤ Γe because ρ₀ is the length of the four-current, that the selector postulate uses Γe and the other bilinears are not adopted, and that the angle and rotor are undefined where ρ₀ = 0 (the function returns β = 0 and R = 1 there).
- **Source of the definitions:** the expansion of the abbreviation is in `wolfram/QTAIM.wl` (usage string of `qtaimDiracPolarMTH`: "Madelung-Takabayasi-Hestenes 4c polar decomposition"). The definitions follow the code that the library and the Wolfram reference share: `src/qtaim_ga44_plugin.c`, `qtaim_dirac_polar_mth` (ψψ̃ = σ + I₄ω with ω = −⟨ψψ̃I₄⟩₀, ρ₀ = hypot(σ, ω), β = atan2(ω, σ) for ρ₀ > 0 and 0 otherwise, R = ρ₀^(−½)(cos β/2 − I₄ sin β/2)ψ, the identity rotor for ρ₀ ≤ 10⁻³⁰, Γe = ⟨γ₀J⟩₀ with J = ψγ₀ψ̃), `wolfram/QTAIM.wl` lines 2561 to 2590, `include/QTAIM.h` (the comment before `qtaim_dirac_polar_mth`) and `CONVENTIONS.md` section 6 (Γe = J⁰ ≥ 0, not the mass-weighted Γ_MC). The factorization ψ = ρ₀^½e^{Iβ/2}R follows from R = ρ₀^(−½)e^{−Iβ/2}ψ, for which RR̃ = 1 because I commutes with even elements and Ĩ = I; ρ₀ ≤ Γe follows from J·J = ρ₀² = (J⁰)² − |J|², with J the spatial part of the four-current in the units of J⁰ (the Fierz identity, as stated on `research-beyond-dyadics-ga44`). The entry says nothing on the signs of the spatial components of the four-current: the correspondence between the stored spatial coefficients and the column current of the spinor is an open question for the maintainer.
- **References, checked against the publishers' records (Crossref and the Oxford Academic page of the supplement, 2026-12-12):** E. Madelung, Z. Phys. 40, 322 (1927), pages 322 to 326; T. Takabayasi, Prog. Theor. Phys. Suppl. 4, 1 (1957), pages 1 to 80 (the page range is that of the publisher's citation line; the DOI is 10.1143/PTPS.4.2); J. Yvon, J. Phys. Radium 1, 18 (1940), pages 18 to 24. Hestenes (1966) was already in the list. None of the three was read in full for this entry: they are cited for the names and the forms they introduced, as the pages that use the abbreviation cite them (the same Takabayasi record on four pages).
- **Review:** the entry is read by a focused pass (the section "Focused read of the sweep commits (2026-12-12)" below). `review.status` is not changed here; the status of the page for the new entry follows that read.

## Change at the site merge (2026-12-12), follow-up after the focused read of the new entry

- **Findings applied** (gpt-5.4 read of the entry; see the section "Focused read of the sweep commits (2026-12-12)" below): (1) the sentence that "the other bilinears are the fields of the scalar-density and modulus surfaces, which the site compares with the zero-flux surface of Γe" was not supported by the code excerpts and was imprecise: it now says that σ = ψ̄ψ is the field of the scalar-density surface and ρ₀, the invariant modulus of the four-current, the field of the modulus surface, that the selector page compares both with the zero-flux surface of Γe, and that the postulate adopts neither (the selector page lists the six fields and their order; σ = ρ₀ cos β and ρ₀ = |J| are the relations it gives); (2) "Where ρ₀ = 0 ... the function returns β = 0 and R = 1" was inexact for the rotor, which the code sets to the identity where ρ₀ ≤ 10⁻³⁰: the entry now says that β is set to 0 there and the identity rotor is returned where ρ₀ ≤ 10⁻³⁰; (3) Madelung's equations are for "a density and a velocity field". The reader's finding that the entry "runs into unrelated material" came from the review package, whose excerpt of the entry was cut at a fixed length; the page's entry ends where the record says. Mathematica's two-argument ArcTan[x, y] is the angle of the point (x, y), so ArcTan[σ, ω] equals the C function's atan2(ω, σ).

## Cross-page sweep (2026-12-12), item 8, second follow-up: ρ₀ = |J| stated in the entry

- **Why:** round 2 of the focused read (model gpt-5.4) found that the entry identified ρ₀ with the modulus of the four-current only by cross-reference to the selector page, which writes that field as |J|.
- **Changed:** the paragraph "In this project" now says that the library returns the number four-current J = ψγ₀ψ̃, and that with the factorization above J·J = (J⁰)² − |𝐉|² = ρ₀², so ρ₀ = |J| is the Minkowski modulus of the four-current and ρ₀ ≤ Γ_e at every point; the scalar-density surface and the modulus surface are named by their fields σ = ψ̄ψ and ρ₀ = |J|.
- **Check of the identity:** J = ψγ₀ψ̃ with ψ = ρ₀^{1/2} e^{Iβ/2} R and ψ̃ψ = ψψ̃ = ρ₀ e^{Iβ} gives J·J = ρ₀ ψ e^{−Iβ} ψ̃ = ρ₀² (γ₀ anticommutes with I; I commutes with the even elements e^{Iβ/2} and R). A scratch program (not committed) that calls the library's `qtaim_dirac_polar_mth` on 200000 random even spinors gives max |J·J − ρ₀²| = 2.5 × 10⁻¹⁴ (at most 1.2 × 10⁻¹⁵ relative to (J⁰)²), no case with ρ₀ > J⁰, σ = ρ₀ cos β and ω = ρ₀ sin β to 10⁻¹³. The existing test of the function (`tests/test_ga44.c`) checks only the Klein-horizon spinor, so the identity itself is not a committed test; adding one is a code change and is listed for the maintainer, not made here.
- **Not changed (reader advisories):** the notation `atan2(ω, σ)` (Wolfram Language `ArcTan[σ, ω]` is the same angle; the entry uses the C notation) and the historical wording (the entry cites the originals).

## Cross-page sweep (2026-12-12), item 11: the proof-status rule (67 approved statements)

- **The rule:** the maintainer approved the remaining Lean statements, so all 67 headlines are recorded in `lean/approvals.json`. "Proved in Lean" is used for exactly those 67 theorems and "Lean checks the proof" for every other Lean statement. The page changed in three entries.
- **Changed in the page:**
  - Entry "Principle of stationary action", callout "In this project": "Lean also checks the proof that the first-order Dirac matter Lagrangian vanishes on its solutions, so every region gives zero; that statement is not yet an approved headline." now reads "It is also proved in Lean that the first-order Dirac matter Lagrangian vanishes on its solutions, so every region gives zero." The statement is `Bridge.lagrangian_zero_of_diracAt` (headline 19: on any set of spacetime points where the Dirac equation holds, the integral of the symmetrized first-order Lagrangian density is zero, for any measure, which is "every region gives zero"). The regional statement in natural units, `Open.dirac_regional_lagrangian_zero` (45), and the pointwise statements `diracLagrangian_eq_zero_of_dirac` (53) and `diracLagrangian_eq_zero` (52) are also among the 67, so the switch does not depend on which of them the sentence is read as. The sentence "Proved: ... a suitable added constant sets the regional value to any number ..." is not changed: it states `Determination.exists_const_regional_value` (18), `Determination.divg_linearField` (34) and `Determination.hasDerivAt_add_const_iff` (35), all among the 67, and it does not use the word Lean.
  - Entry "Determination of the atoms": "What the selector rule fixes. Lean checks the proofs (lean/QtaimProofs/SelectorDetermination.lean), and the statement that two such regions agree except on a set of zero volume is an approved headline (Determination.ae_unique)." now reads "What the selector rule fixes, as proved in Lean (lean/QtaimProofs/SelectorDetermination.lean). The statement that two such regions agree except on a set of zero volume is the headline statement Determination.ae_unique." Every statement of the entry is among the 67: the agreement of two regions (`Determination.ae_unique`, 15), the coincidence of an invariant open region with the basin (`Determination.ae_mem_iff_mem_basin`, 33), the tested criterion of regional value (`Determination.exists_const_regional_value`, 18) and the periodic model with zero net flux with and without a maximum (`Determination.netFlux_zero_not_unique`, 20). The file `SelectorDetermination.lean` also holds four supporting lemmas that are not among the 67 (`traj_eq_flow`, `disjoint_basin`, `hasDerivAt_cosDensity`, `deriv_cosDensity`); the entry makes no claim about them, and "as proved in Lean (file)" is said of the entry's statements and not of the file.
  - Entry "Lean proof, headline statement": "A statement proved in the Lean proof assistant with the Mathlib library, under a standard that forbids unproved steps and added axioms. A headline statement is one whose wording the maintainer approves; the others support it." now reads "A Lean proof is a proof that the Lean proof assistant checks, with the Mathlib library, under a standard that forbids unproved steps and added axioms. A headline statement is a statement with such a proof whose wording the maintainer has approved, with the approval recorded. The project calls only a headline statement proved in Lean. For any other statement in the Lean files, which supports the headline statements, it says that Lean checks the proof." The first sentence defined a Lean proof as a statement proved in Lean, which under the rule would have made every statement with a Lean proof a headline statement; it now defines the proof, and the second and third sentences give the two wordings.
- **Not changed:** the entry on the Madelung-Takabayasi-Hestenes decomposition (edited earlier today); the sentence "The proofs assume a continuously differentiable field, which a cusp is not" (entry "Attractor"), which says nothing about the standing of a statement; the index links to the entry (`#lean`).
- **Review:** these edits are read by a focused pass (the section "Focused read of the sweep commits (2026-12-12)" below). The status in `site.json` is not changed.

## Focused read of the sweep commits (2026-12-12)

- **Reader:** Wolfram AI, gpt-5.4 through Wolfram AI Access (LLMSynthesize, review server, Wolfram Language 15.0.1), 2026-12-12; one package for each group of sweeps. Packages and reports: `build/review-packages/sweep-2026-12-12/` (git-ignored; folders `round1` to `round4`, `reports`). No package carried a personal name, an e-mail address, a home path, the approvals file or `STATE.md` (scan: 0 hits). Codex was not called (quota until 2026-12-18 22:23).
- **Scope:** the change of each sweep in its context (word-level difference of the page text), the passages of the whole site on the same subject (coverage lists), and the rule the change must meet. This is not a full read of the page: the earlier reads in this record stand for the text that these changes did not touch. A round counts as read only for the text of its package.
- **Commits read:** eebb0f2, 25028e3 and 7f348e6 (sweep 8: the entry Madelung–Takabayasi–Hestenes decomposition, its index entry and three references); 5005a99 (sweep 11: the proof-status rule).
- **Rounds and findings:**
  - **Package P4 (sweep 8), three rounds.**
  - P4, round 1 (run 01:10): CHANGES REQUIRED. Two blocking findings: the sentence that the other bilinears are the fields of the scalar-density and modulus surfaces was not supported by the code excerpts, and "where ρ₀ = 0 ... returns β = 0 and R = 1" is inexact for the rotor. Both applied in 25028e3 (the scalar σ and the modulus ρ₀ are named as the fields of those surfaces; β is set to 0 where ρ₀ = 0 and the identity rotor is returned where ρ₀ ≤ 10⁻³⁰). Advisories: the notation atan2(ω, σ) against ArcTan[σ, ω] (no change: Wolfram Language ArcTan[x, y] is the angle of the point (x, y)); "a density and a velocity" (applied: "a velocity field"); the eponymous names (no change, the originals are cited).
  - P4, round 2 (run 01:20): CHANGES REQUIRED. One blocking finding: ρ₀ was identified with the modulus of the four-current only through the selector page, which writes |J|. Applied in 7f348e6: the entry states J = ψγ₀ψ̃ and J·J = (J⁰)² − |𝐉|² = ρ₀², so ρ₀ = |J|. The identity was also checked with the library function on 200000 random even spinors: max |J·J − ρ₀²| = 2.5 × 10⁻¹⁴, no case with ρ₀ > J⁰ (a scratch program; the existing test checks only the Klein-horizon spinor, so the identity is not a committed test). The 10⁻³⁰ rotor condition and the other statements were CONFIRMED.
  - P4, round 3 (run 01:24): PASS. ρ₀ = |J| is supported in the entry; one advisory on the notation atan2 (no change).
  - **Package P6 (sweep 11: the proof-status rule of 1.11.0, 67 approved statements), one round (run 02:21): CHANGES REQUIRED, two blocking findings, both on the selector page, and four advisories.** The reader found every new "proved in Lean" on the changed pages to be a statement among the 67 (names only, from `lean/approvals.json`), every statement not among them left at "Lean checks the proof", no window of the whole site (audit of all pages) in which a statement among the 67 is still called supporting or not approved or one outside them is called proved, the counts and lists consistent (22 approved statements in the first table of the action page and in the selector page's list, 14 others on the selector page; 14 statements in the table of the Lean page), and no changed sentence stronger than the plain words, assumptions and limits of its statement. Advisories on this page: "as proved in Lean" attached to the file path of the determination statements read as if every statement of the file were approved (applied: "in statements proved in Lean"); the retained term "headline statement" (no change: the glossary defines it, and the pages say proved in Lean of such a statement).
- **Final state:** no blocking finding is open on the text that these commits changed, apart from the follow-up wording after the proof-status read where it is named above, which was not read again. The status in `site.json` follows the table that the maintainer accepted (`reviews/site-merge-2026-12-12.md`).
- **sha256 of the page after the last commit read:** `c5582cda15f139fa9116c10a8995e05412a8397aea2bc8c39228824dd6238d80`.
- **sha256 of the prompt of each round:** P4: `710231db4ebadcb4ff4cb1b2f477205287d36b78e5a6e6b08c37cc2885b8a31f`, `e0be79e016fb9b242e27c4e1edfd74832323c06b48b56736b67f857aa6c20435`, `2853f55d1f6d5323770e4ee5a632c9a27af85359c860a058f71f5c1cc3c9c3fb`; P6: `6440ba0ac4ba310e0a6b4ebc5cb57c34bc7534f6ca1bf7a0ede7ad1a454708a0`.
- **Could not check:** The reader could not run code, open links or read files that the package did not inline. The reader could not check the Wolfram Language argument convention of ArcTan[x, y] or the original papers of Madelung, Yvon and Takabayasi. The reader could not run Lean, the site builder or the audit scripts, and could not open files that the package did not inline (the page sources, `lean/approvals.json`, `lean/annotations.txt`, `lean/axioms.txt`); it recounted the selector table from the changes and the preparers' tables, not from the page.

## Full review (2026-12-12): Wolfram AI gpt-5.4

- **Reader and text:** Wolfram AI, gpt-5.4 (review server), 2026-12-12; readable text sha256 `e7d6d11d47711c7845d9c8796a5fcab6ba0fe8cf301f86c778f5db65a3b1fece`; page source sha256 `c5582cda15f139fa9116c10a8995e05412a8397aea2bc8c39228824dd6238d80`. The package held the page text (the whole page), the approved Lean names and the headline statements in words, the proof standard, the rules and the register; no data files, no sources, no earlier review.
- **Verdict as returned:** CHANGES REQUIRED (3 findings, 3 marked blocking). **Re-derived:** the normalizations of the one-particle and pair densities, the nonrelativistic current and continuity equation, K − G = −(ħ²/4m)∇²ρ, L(Ω) as the volume and surface integral, the Reynolds balance law, the Madelung–Takabayasi–Hestenes identities (ψψ̃ = σ + ωI = ρ₀e^{Iβ}, ρ₀ = (σ² + ω²)^½, J·J = ρ₀²) and the Poincaré–Hopf relation n − b + r − c = 1 under the stated hypotheses; the proof-status wording against the approved lists and the selector and determination wording against the register. **Numbers:** none traced (no data files): the shell ranges K, L and M of argon, the PySCF version, the Li₂ distance, the radius of the H₂⁺ figure, the counts of the fourteen molecules. **Citations:** no clear bibliographic error in the references (Bader 1990; Blanco, Martín Pendás and Francisco 2005; Fradera, Austen and Bader 1999; Hestenes 1966; Löwdin 1955; Madelung 1927; McQuarrie 2008; Schwinger 1951; Shi and Boyd 1988; Takabayasi 1957; Yvon 1940), from the reader's general knowledge; no sources for claim-to-source matching. **Not checked:** the figures, the links, the numbers above, the books, whether the cited Lean path exists (it does).
- **Findings and dispositions:**
  1. [blocking] The opening question "What do the terms used on this site mean?" is called a rhetorical question in the body. Rejected: it is the page's opening question, which the rule requires to be neutral; it is the only question in the body apart from a cited page title.
  2. [blocking] "the headline statement Determination.ae_unique": a Lean name used alone. Applied (marginal): the name now follows the description in parentheses, "the headline statement (Determination.ae_unique)", as the rule allows for a code; the reader's replacement dropped the identifier, which is how the statement is found, and was not used. No id, number or other text changed.
  3. [blocking] The Lean file path "lean/QtaimProofs/SelectorDetermination.lean" is not an approved theorem name. Rejected: it is a file location after "in statements proved in Lean", written the same way in the rules; each statement of the entry is among the 67 (ae_unique, ae_mem_iff_mem_basin, exists_const_regional_value, netFlux_zero_not_unique); the file exists.
- **Edits and guard:** one edit (finding 2), parentheses only; no numeric token removed or added, protected blocks identical (6), XML well-formed, no exclamation mark, no backtick, no British spelling (the guard's three hits are the American "colored", "neighborhood" and "neighboring", present before the edit), no anchor id changed. The sha256 after the edit is `dc92b98ae1e628e84bbe420d457f69f723be6f0fdee7d5fc1c8fc64d8d251dd9`. Not raised by this reader and unchanged: the determination entry states the basin identification for "maximum" and then says that a peak need not be a maximum (the open point of the earlier record on the wording between the glossary and the Lean sources).
- **Focused read** (gpt-5.4, readable text sha256 `48f19fb2c04d5aeb61dabfecf87e3f13335b376bdd5432b89cb78e437043ec10`; page source sha256 `dc92b98ae1e628e84bbe420d457f69f723be6f0fdee7d5fc1c8fc64d8d251dd9`): PASS. The item is correct; both rejections hold; no findings.
- **Status:** passed (the last read of the current text has no blocking finding; the package of the full read held the whole page text, so the four edits of 2026-12-11 and the new entry on the decomposition were in the text that was read).

**Change after review (2026-12-12, maintainer: the bonds of the molecular-graph figure should show up better):** the
bond paths of the fourteen molecular graphs (the entry "Molecular graph") are drawn at 1.8 bp instead of 0.9 bp
(`site/figures/essay-critical-points-particles/cps-gallery.tex`, rebuilt with LuaLaTeX and pdftocairo through
`tools/build_figures.py`). No coordinate, count, label or text changed.
