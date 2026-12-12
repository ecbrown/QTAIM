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
