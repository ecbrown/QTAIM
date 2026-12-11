# Independent review: the virial-only correction of the horizon hub (commit ad11b39)

Date: 2026-12-05. Branch `dev-site-virial`, commit `ad11b39`, parent `c3e2aa9` (master). Page
`research-lchem-subsystem-horizons`. The reviewer wrote neither the page nor the change.

## Verdict on `f388a57`: PASS

Re-check, 2026-12-05, of `c3e2aa9..f388a57` (`548888d`, the amended change, and `f388a57`; both signed, no
attribution lines).

- Article and record are byte for byte the expected files: exactly the three replacements asked for below.
- Banner, `site.json` and figures are unchanged since `ad11b39`. `f388a57` adds only
  `reviews/180-virial-weight-2026-12-05.md`, identical to the copy in the main worktree.
- Four files differ from master: that review, the hub record, the hub article (one line) and the audit banner.
- Build of `f388a57`: 78 pages, 0 problems; it differs from the build of master in the hub page only.
- The scope now stated (one non-relativistic particle, real potential, no vector potential, stationary state) is the
  scope of the symbolic derivation below, so the clause holds as written.

The PASS covers the virial clause, the banner note, the record entry and the added review file. It does not cover the
rest of the page. Still open from the list below, not blocking: σ undefined on the page; the banner note's wording;
the amplitude-row claim for Dirac matter in the same list item, not named in the published banner; the unclosed
`<meta>`.

The record may add, and this PASS covers adding it: "The corrected virial row (commit `548888d`) was re-derived
independently and passed on 2026-12-05. That check covers the clause, the banner note and this entry, not the rest of
the page."

## First verdict, on `ad11b39`: CHANGES REQUIRED (one scope phrase and one pronoun; nothing else blocks)

**Path to PASS.** With exactly the three string replacements below, and nothing else changed against `ad11b39`, this
verdict becomes PASS on a re-diff, with no new derivation. Expected files:
`~/.cache/qtaim-site-review/virial/expected.html` and `expected-record.md`.

| File | Replace | By |
| --- | --- | --- |
| article | `of one non-relativistic particle on a stationary state,` | `of one non-relativistic particle in a real potential, without a vector potential, on a stationary state,` |
| article | `(its divergence is` | `(the row's divergence is` |
| record | `for one non-relativistic particle on a stationary state,` | `for one non-relativistic particle in a real potential, without a vector potential, on a stationary state,` |

Each string occurs once.

## Required

1. **The new sentence is missing a hypothesis: no vector potential.** The page says "for the norm-preserving dilation
   of one non-relativistic particle on a stationary state ... its divergence is 2G − ρ r·∇V, with V the potential".
   With a static magnetic field this is false. Reproducer (exact): H = (p + A)²/2 + r²/2, A = (B/2)(−y, x, 0),
   ψ ∝ exp(−Ω(x² + y²)/2 − z²/2), Ω = √(1 + B²/4), E = Ω + 1/2. Over all space
   ∫(2G − ρ r·∇V) = B²/√(4 + B²) (0.4472 at B = 1) with the covariant G, and half that with G = |∇ψ|²/2. A divergence
   of a decaying row would integrate to zero. The page is about external (E, B) fields, so the omission matters.
   The line of `lean/JET_MAPPING.md` behind the sentence carries the hypothesis (section 0: real potential, no vector
   potential). The wording suggested in `reviews/180-virial-weight-2026-12-05.md` left it out.

   Part of the same edit: in "up to an identically divergence-free term (its divergence is 2G − ...)", "its" reads as
   the divergence-free term's, whose divergence is zero. Write "the row's divergence".

## Recommended in the same edit (not blocking)

2. σ is not defined on this page (the former row used it undefined too), and the sign of the new divergence depends on
   it. After "−r·σ + ¼∇ρ" add: σ_ij = ¼∂_i∂_jρ − Re(∂_iψ*∂_jψ). This agrees with the definition in Deep-Dive I
   (real one-electron case) and with ∂_jσ_ij = ρ∂_iV.
3. The record entry cites `reviews/180-virial-weight-2026-12-05.md`, which is not in the commit (untracked in the main
   worktree). Commit it with the change. (Other committed records also cite uncommitted files.)
4. Banner: the note is rendered inside the box headed "... reports the problems below on this page. They are not yet
   corrected or independently confirmed. Please do not rely on these statements meanwhile." The item says "not an open
   problem", so it reads correctly but awkwardly. Add "on a stationary state" to it.

## Re-derivation (my own, symbolic, arbitrary u, v, V with ψ = u + iv; Wolfram)

With the rows taken from ℒ = Re(iψ*∂_tψ) − ½|∇ψ|² − Vρ on a stationary state, δψ = −(r·∇ + w)ψ, F = row + ℒ r,
σ as above, A_kl = ¼(x_k∂_lρ − x_l∂_kρ), and the Schrödinger equation imposed with all its derivatives:

- ∂_lσ_kl = ρ∂_kV;
- F_l = −x_kσ_kl + ((w − 1)/2)∂_lρ + ∂_kA_kl, with ∂_k∂_l A_kl = 0 identically;
- ∇·F = 2G − ρ r·∇V + ((2w − 3)/4)∇²ρ: at w = 3/2 it is 2G − ρ r·∇V, at w = 1/2 it is 2K − ρ r·∇V;
- F(1/2) − F(3/2) = −½∇ρ, twice the amplitude row;
- the dilated region's population scales with exponent 3 − 2w.

All residuals are exactly zero. These agree with V1 to V3 and with the weight verdict. Dirac: the w terms of
(i/2)(ψ†α^l δψ − δψ†α^l ψ) cancel because α^l is Hermitian, and ℒ_D vanishes on solutions, so "no such gradient
term arises from either" holds. "Through a zero-flux surface the gradient term carries nothing" holds; the term
∂_kA_kl need not vanish pointwise there, and the sentence does not claim it does.

## Nothing else changed

- Source diff: 3 files. One article line (the virial clause only; token diff), one banner item appended, one paragraph
  appended to the record. `site.json`, figures and `review.status` are untouched.
- `git archive` builds of parent and commit: 78 pages, 0 problems each. The two built sites differ in one file, the hub
  page, in two lines (banner item, virial clause). The parent build equals the committed `docs/` except `manifest.json`.
- The new text parses (ElementTree, once `<meta>` is closed), `<math>` elements 248 → 254, no bold variant, no `!` or
  backtick in text. Banner and clause were rendered in headless Chromium and read correctly.

## Already wrong before this commit (not introduced; the maintainer should know before publishing it alone)

- The same list item still says the amplitude row gives −¼∇Γ_chem, where Γ_chem contains the Dirac densities. For the
  first-order Dirac density that row vanishes (`JET_MAPPING.md` C2, C13), so it now stands beside the new Dirac remark.
  The published banner does not list it. The draft on `dev-site-horizons` corrects it.
- The source does not parse as it stands when wrapped in a root element and given to `xml.etree.ElementTree`
  (unclosed `<meta>`, "mismatched tag: line 392"), against the rule in `AGENTS.md`. This is site-wide: 28 of the 56
  articles on master have an unclosed `<meta>`; with it closed, all but `research-jensen-gto-vs-eto` parse.
- The 2026-12-02 record counts 227 `<math>` elements. That is the page at `3c50e53`. Commit `e42b91d` ("work in
  progress, not built or deployed") later changed it (233 lines added, 99 removed; 248 elements) without touching the
  record.

## Record and status

This review covers the virial clause, the banner note and the new record entry only. It is no endorsement of `passed`
for the page; that question is answered in the review of the horizon pages. After the fix, the record entry should
add: "The corrected virial row (commit <hash>) was re-derived independently and passed on 2026-12-05. That check covers
the clause, the banner note and this entry, not the rest of the page."

## Not checked

The rest of the page and its numbers and citations; time-dependent states; more than one particle; the form of the row
with a vector potential (only that the stated divergence fails); anything in Bader's own text.

## Reproducers

`~/.cache/qtaim-site-review/virial-check/virial.wls` (`wolfram -script`), `~/.cache/qtaim-site-review/chardiff.py`,
`~/.cache/qtaim-site-review/mech.py`, builds in `~/.cache/qtaim-site-review/{base,virial}-export/`.
