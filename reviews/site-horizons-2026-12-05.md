# Independent review: the horizon page corrections (dev-site-horizons d7dcddd)

Date: 2026-12-05. Head `d7dcddd17bd8ca1dbd7cfcc5727ed81176f1cb55` (signed, not pushed), compared with published master.
Mapping: `lean/JET_MAPPING.md` at `dev-1.8.0-lean` `24cc8a7` (later commits change one phrase of it). Pages
`research-lchem-subsystem-horizons` (hub) and `research-horizon-noether-spacetime` (Deep-Dive III). The reviewer wrote
neither page nor any of the changes. The draft's own "not corrected" list is not in the repository; I used the wording
of the task (hub section 2 / scorecard row 7 zero traction; related claims on other pages).

## Re-diff of `ec08824` (2026-12-05): PASS, both pages

`163ffdf` merges master `ad5289d` into the draft; `ec08824` applies the changes asked for below. Both signed.

- Hub banner: the draft list minus the "not yet reviewed" item plus the five items, verbatim. Deep-Dive III banner: the
  draft list minus its "not yet reviewed" item; the three items published since `ae58c99` are not carried, rightly,
  their record paragraphs are. No other list changed.
- `site.json` and the Deep-Dive III article and `.tex` differ from `163ffdf` by exactly the replacements; the SVG is
  rebuilt (arrow and label only) and both hashes match. Hub article unchanged since `d7dcddd`. Both record paragraphs
  appended verbatim; no line of master's records is lost.
- Build: 78 pages, 0 problems; committed `docs/` equals master's; the fresh build differs from master's build in the
  manifest, the research index and the two horizon pages. Mechanics as below; 383 and 125 `<math>` elements. The
  rebuilt figure was rendered: the arrow now rises with the normal.

The PASS covers the corrections of 5 December with these banners, not the pages' numbers or citations. It extends to
a further merge of master that brings in `b09ca23` (if published), keeping its three banner items and two record
paragraphs, since the drafts do not change those two pages.

## First verdict, on `d7dcddd`

### Verdicts

| Page | Corrected statements | Page verdict |
| --- | --- | --- |
| Hub | all re-derived and correct | **CHANGES REQUIRED**: known-wrong or unsupported statements remain with no warning |
| Deep-Dive III | all re-derived and correct | **CHANGES REQUIRED**: a false card sentence, a wrong arrow in the figure, one stale banner item after the merge |

Each becomes PASS on a re-diff, with no new derivation, when the changes under "Path to PASS" are made and nothing else
changes beyond the merge of master. That PASS would cover the corrections, not the pages' numbers or citations.

## Findings, hub (ranked)

1. **The zero-traction conclusion does not follow** (section 2, "Rank 3": "so ker σ = {0} and no 2D zero-traction
   surface exists anywhere"; scorecard row 7 "No 2D surface exists"; the suite callout "block full 3×3 stress
   surfaces"). det σ ≠ 0 at the O–O midpoint excludes a wall through that point only. A zero-traction wall needs
   det σ = 0 on the wall (`JET_MAPPING` T7), one equation, whose zero set is generically a surface where it is not
   empty; the further condition, normal along the null direction, makes the rule overdetermined in general, but no
   computation shows that it fails everywhere in H₂O₂. Read as a disqualification of the rule (row 7, Figure 1) it is
   false: for ψ = e^(−r), σ·r̂ ≡ 0, so every sphere about the hydrogen nucleus has zero traction (`rows.wls`). The
   reviewed page `qa-q021-boundary-laws` states the condition correctly.
2. **Statements the audit of 4 December finds wrong stand on the hub without a hub warning.** I did not recompute
   these numbers; the audit (`reviews/audit-2026-12-04.md`) asks for the hub to be changed in each case.
   - Scorecard row 9, "HeH⁺ L = −0.2316 Ha": audit −0.2189 (Deep-Dive I item 3, "also in the figure and hub row").
     Deep-Dive I's banner says it; the hub's does not.
   - "O(λ_C²) ∼ 5.7×10⁻⁷ Ha" (section 3), "ΔL ∝ λ_C²" (row 1), "O(λ_C²) kinetic collar" (Figure 1): a
     one-dimensional line integral about a planar cut (Deep-Dive IV item 2).
   - Row 2 "cures 0.3427 a.u. len–vel gap", Figure 1 "(q^tr = 0; length == velocity gauge)": no surface with
     j·n = 0 was computed, and the planar gap is about 0.348 (Deep-Dive III items 2 and 3: remove from the hub).
   - Section 3: "explain how an open atom survives every term added" (the claim that Deep-Dive IV item 5 of the audit
     finds unsupported: most listed terms have no computation).
3. **Figure 1 and the verdict column contradict the corrected framing.** "5 Valid Auxiliary ... Horizons", "Exact for
   targeted physics", "Tier II: Valid ..." stand beside a lede that now calls the five "proposed". For the transition
   current and the exchange-correlation force no surface was computed. The Tier III footer "Fail existence,
   Hermiticity, or ℒ_chem survival" is not shown for the stress rule (item 1).
4. Recommended, the paragraph having been edited: section 4 still says every entry is "verified numerically by
   `wolfram/InterrogateHorizonsLChem.wls` and `libqtaim v1.5.0`". I read the script: it checks ELF ≡ 1 on a model H₂⁺
   density, the Witt round trip of a typed-in H₂O₂ stress (line 48), two symbolic identities, a constructed Klein
   spinor and a sum of two weights, and none of the table's computed benchmarks. The banner says as much; the sentence
   should not say the opposite.

Not blocking:

- "proposed here to combine Dirac electrons and positrons ... It is non-negative": with positrons in a quantized
  field, ψ†ψ is a charge density. Say the electron sector.
- "static magnetic fields ... and rigid Coriolis rotations satisfy exact first-order surface locking" needs a
  non-degenerate real ground state (`JET_MAPPING` R4).
- "(derived)" is not defined on either page. One line would do: argued, not machine-checked.
- The covariant derivative ∇ + i𝐀/c in the new σ sentence is that of an electron.
- The block "Y·n = 0 ⟺ (∇J⁰ + 2𝐬)·n = 0" holds on stationary states; the prose says it, the block does not.
- The multicomponent row −¼∇Γ_MC holds for kinetic terms in inertial coordinates; body-fixed coordinates add cross
  terms, which "the common region and frame are choices" does not say.
- "we state every candidate subsystem boundary condition" (eleven were chosen); "Masterpiece" in the meta description.

## Findings, Deep-Dive III (ranked)

1. **The card in `site.json` ends "—work in practice."** and is shown on the research index, which has no banner. The
   page's own banner says the transition-current surface was never computed.
2. **The figure's arrow is not the vector it names.** It is labelled N_A^μ = γ_S(+u_n/c, n_A) on a worldline moving
   toward +z, and is drawn from (236,150) to (292,168), that is toward decreasing ct. A vector Minkowski-orthogonal to
   a worldline of slope dz/d(ct) = 0.5 there has (Δz, Δct) ∝ (1, 0.5): to (292,122). Not introduced by this draft.
3. Merge: master `24e11d7` carries the banner item of `587fa0a`, and `bcbdda2` (not yet published) adds two more.
   All three describe text this draft removes.
4. Not blocking: the section 2 heading still says the three horizons "solve specialized problems"; the meta
   description says "reconciling length and velocity gauges" (the banner covers the substance).

## What was re-derived (all correct unless noted)

| Statement | Page label | Mapping line, its label | My check |
| --- | --- | --- | --- |
| Γ_chem ≥ 0, can vanish | asserted | M1 proposed | agrees; positrons note above |
| Γ_i^j = Re(∂_jψ*∂_iψ) = −σ_ij + ¼∂∂ρ; Γ_i^0 = c Im(ψ*∂_iψ) | derived | T1, T2 proved | symbolic |
| −(Γ + δℒ) = σ + ¼(δ∇²ρ − ∂∂ρ), last term divergence-free | derived | T3 proved | symbolic |
| Γ^mom := −σ − T^Maxwell | chosen | T5 proposed | consistent with momentum balance |
| Maxwell stress enters with the sign of σ | derived | not in the mapping | symbolic balance ∂_t g = ∂σ + qρE + q g×B |
| plain-gradient σ needs 𝐀 = 0, else ∇ + i𝐀/c | derived | not in the mapping | symbolic: plain σ fails the balance when 𝐀 ≠ 0 |
| space part of −(1/8π)⟨F n F⟩₁ is the Maxwell stress on n | derived | not in the mapping | explicit 4×4 matrices, 100 random fields |
| translation row of the Maxwell field not gauge invariant; Belinfante a choice | derived | T6 derived | by hand |
| amplitude row (Schrödinger), multicomponent, zero flux a choice, L = 0, K = G | derived | S3, M2, S6, S7, S12 | symbolic / by hand |
| Dirac amplitude row vanishes; whole-Γ_chem wall is a proposal | derived / proposed | C2 proved, C13 proposed | explicit matrices |
| row of δψ = rβψ; −2c𝐘 = ∇J⁰ + 2𝐬 with the page's ε order and sign | derived | C3 derived | explicit matrices, 200 random states (6e−16; with −2𝐬, ≥ 0.3) |
| the two Dirac rules differ also in the non-relativistic limit | derived | C8 (Z = 1); C12 not examined | 2p1/2: spheres at 2 and 6 bohr; matches the table of `qa-q021` |
| virial row, with its scope | none | V1 to V3 derived | symbolic; passed in `site-virial-2026-12-05.md`, unchanged here |
| basins of all maxima cover almost every point | derived | S13 (`Basins.ae_basin_max_of_morse`) | hypotheses match the Lean statement |
| u_n at the bond saddle | derived | B9 derived | by hand; numeric 0.2406310728 against 0.2406310729 |
| u_n along the gradient line | derived | B10 derived | numeric, see below |
| transport equation, same as the moving-surface study | derived | from B10 | by hand; signs agree with that page |
| counterexample, "density of a Schrödinger state in a translating potential" | derived | B8 proved (kinematic) | boosted state solves the equation exactly; stronger than the mapping and true |
| rows change with a divergence; (λ/4)∇²ρ; invariance; ρe^(−4λV); moving walls; pointwise choice | derived | A1, A4 to A9 | A6 symbolic, others by hand |
| first-order Dirac: no surface; two readings; D = ∂J example | derived | D1, D2, D2b, D3 | by hand; D3 "twice the volume" with explicit matrices |
| phase current (cρ, 𝐣) and balance, Schrödinger and Dirac | derived | B1 to B4, C4, C6 | continuity symbolic; rest by hand |
| metric flux identity; wall not unique | derived | R2 derived | by hand |
| Belinfante: field energy ≥ 0, sum can vanish | asserted | not in the mapping | by hand and matrices |

Wall-speed test (`wallspeed.c`): a two-centre field with moving, anisotropic Gaussians; the moving basin boundary was
located by bisection on which maximum the ascent line reaches. u_n from the moving wall / from the page's integral /
the level-set quotient: 0.13935984 / 0.13935984 / 0.0678; 0.41673184 / 0.41673184 / 0.2210; 0.48561345 / 0.48561345 /
0.1450; 0.09834872 / 0.09834872 / 0.0011; 0.45452753 / 0.45452753 / 0.1788.

**Positivity, retitle, banners.** No strictly positive density is claimed on either page. The new hub title is a
neutral question and "inevitably prevail" is gone from the sources (the published `docs/` keeps it until rebuilt). The
banner items the draft removes (strict positivity; "uniquely defines"; the amplitude row) are rightly removed: no such
statement remains on the hub. The items kept remain true on both pages: the scorecard script, 3.66025 for 3.6619,
HD⁺ 0.500058, B₂⁻ for one spin; the planar transition numbers and the uncomputed transition surface. The virial note
reads correctly. "(derived)" labels agree with the mapping or are weaker than it, except the Maxwell sign and the
𝐀 condition, which the mapping does not carry and which I derived.

## Related claims on other pages (for the maintainer; not part of these verdicts)

- `conventions` section 6, which hub section 1 cites: Γ_chem(x) > 0; row 0 "giving −¼∇Γ_chem"; momentum
  "−σ_ij + T^EM_ij", the opposite Maxwell sign to the corrected hub and not what momentum balance gives. Its banner
  covers only positivity.
- `qa-zero-flux` (no banner): says that testing translations, dilations and other generators leads to patchwise zero
  flux of ρ, and cites the hub. The corrected hub says the rows do not single it out and the pointwise rule is a choice.
- Deep-Dive I section 1, "two mathematical theorems eliminate σ·n = 0 immediately": finding 1 again; its banner is
  silent. Deep-Dive IV "survives every ... extension intact" (its banner covers this in part).

## review.status and the records

Neither page's `passed` rests on a record that covers its text. The records of 2026-12-02 reviewed both pages at
`3c50e53` (227 and 98 `<math>` elements). `e42b91d` ("work in progress, not built or deployed") then changed both
(272 lines added, 117 removed) without touching either record, and the audit of 4 December found wrong numbers on both
and does not bear out the hub record's "all 11 scorecard benchmark values". My review covers the mathematics of the
5 December corrections and the two figures, not numbers against data (the scorecard script is outside the repository)
or citations (unchanged by these corrections, not re-checked). So the gate of `AGENTS.md` is not met for either page
as a whole. Keeping `passed`, so that a corrected page stays online under its banner, is the maintainer's decision; the
record must then say that it is that and not a completed gate. My verdicts on the corrections do not depend on it.

The paragraphs may go into the fix commit; they become true when its re-diff passes. Record paragraph, hub (383
`<math>` elements at `d7dcddd`):

> 2026-12-05, independent review of the corrections of 5 December (`reviews/site-horizons-2026-12-05.md`), against
> `lean/JET_MAPPING.md` at 24cc8a7 and the reviewer's own derivations: amplitude, translation, phase and virial rows;
> momentum entry, Maxwell sign and the covariant-derivative condition; wall speeds and the translating counterexample;
> the basin statement; the Dirac amplitude and spin-corrected rows; the assumptions for the static wall; the two
> readings of the first-order Dirac action; the moving-region balance. Passed with the banner items of that review.
> Not covered: numbers against data, citations, and claims these corrections did not change. The verdict of
> 2026-12-02 reviewed the page at 3c50e53; e42b91d changed it afterwards without a record, and the audit of 4 December
> does not bear out that all eleven scorecard values were verified. `review.status` `passed` keeps the page online
> under its audit banner by the maintainer's decision; it does not record a completed review of numbers and citations.

Record paragraph, Deep-Dive III (125 `<math>` elements at `d7dcddd`):

> 2026-12-05, independent review of the corrections of 5 December (`reviews/site-horizons-2026-12-05.md`): the
> amplitude row and zero flux, the phase current and moving-region balance with its figure, the contraction with the
> 4-normal, the atom as a choice, the metric flux identity and the non-uniqueness of its wall, and the sign of the field
> energy. Passed. Not covered: numbers against data (the banner lists the planar transition numbers as wrong; 6.79e-11
> and 0.4134 were only matched to the moving-surface page) and citations. The verdict of 2026-12-02 reviewed the page
> at 3c50e53; e42b91d changed it afterwards without a record. `review.status` `passed` keeps the page online under its
> audit banner by the maintainer's decision; it does not record a completed review of numbers and citations.

## Path to PASS

Merge master and delete, in `site/audit-notices.json`, the Deep-Dive III item added by `587fa0a` and, if `bcbdda2` is
published by then, its two items. Keep their record paragraphs.

Hub, `site/audit-notices.json`: delete the item beginning "The corrections of 5 December 2026" and append:

1. `Section 2, scorecard row 7 and Figure 1 infer from a nonzero det σ at one point of H₂O₂ that no zero-traction surface exists. That excludes one only through that point; for the hydrogen ground state, for example, every sphere about the nucleus has zero traction.`
2. `The scorecard's electrostatic-cut value L = −0.2316 hartree for HeH⁺ is wrong; the audit finds −0.2189 hartree.`
3. `The Compton-collar value 5.7 × 10⁻⁷ hartree and its quadratic scaling in the Compton length (section 3, scorecard, Figure 1) come from a one-dimensional line integral, not from the atomic surface.`
4. `No zero-flux surface of the transition current was computed, so the transition chromophore of the scorecard and Figure 1 is not demonstrated; the planar-cut gap quoted as 0.3427 a.u. should read about 0.348.`
5. `Figure 1 and the scorecard call the five auxiliary rules valid and exact; for the transition current and the exchange–correlation force no surface was computed. The statement of section 3 that an open atom survives every added term is not established.`

Correcting the text instead of adding an item is as good, but then I need to read that text.

Deep-Dive III:

1. `site.json`: `—work in practice.` to `—are proposed to work.` (occurs once).
2. Article SVG: `<line x1="236" y1="150" x2="292" y2="168"` to `... y2="122"`; `<text x="298" y="172"` to
   `<text x="298" y="120"`. The `.tex`: `(236,150) -- (292,168)` to `(236,150) -- (292,122)`; label 5 at `{298,120}`.
   Rebuild the SVG and both hashes in `figures.json`.
3. `site/audit-notices.json`: delete the item beginning "The corrections of 5 December 2026".

Both records: append the paragraphs above.

## Mechanics

- `git archive` build of `d7dcddd`: 78 pages, 0 problems. Its committed `docs/` equals master's at `ae58c99`. The fresh
  build differs from the master build in the manifest, the research index and the two horizon pages.
- Both article sources parse (the draft closes `<meta>`): 383 and 125 `<math>` elements, no bold variant, no `!` or
  backtick in text. Both inline SVG and `.tex` hashes match `figures.json`; the TikZ SVGs use hex colours only. Built
  figures rendered and read. Relative links on both pages resolve.
- The merges of the virial fix leave no "under check" banner item or "virial row unchanged" sentence.

## Not checked

Numbers against data (H₂O₂, HeH⁺, B₂⁻, Li₂, HD⁺, the Compton and transition values, 6.79e−11 and 0.4134 beyond
agreement with the moving-surface page); citations and their [read]/[record] tags; claims not touched by these
corrections other than those listed (the 𝔰𝔭𝔦𝔫(4,4) and 𝔬𝔰𝔭 statements, Witt isomorphisms, Keldysh average,
Bär–Strohmaier, Furry projection, the two-RDM, ELF and Witt-subspace claims); time-dependent or many-body forms beyond
the rows named; Deep-Dives I, II and IV as pages.

## Reproducers

In `~/.cache/qtaim-site-review/`: `horizon-check/rows.wls` (`wolfram -script`), `horizon-check/dirac.py`
(`python3 -I`), `horizon-check/wallspeed.c` (`gcc -O2 -std=c17 ... -lm`), `mml2txt.py`, `mech.py`, `svgcheck.py`,
build trees `hz-d7dcddd/` and `banner3-ae58c99/`.
