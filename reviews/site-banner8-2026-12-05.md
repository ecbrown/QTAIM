# Independent check: zero-flux warnings on four pages (dev-site-banner8 d27b4a1)

Date: 2026-12-05. `d27b4a1` (signed), base `95d7f28`; trial merge with master `dfc98ab` and `dev-site-banner7`
`2bbd4ec`. Three of the pages are built from the research code (`rfwb` `6af3420`). The reviewer wrote none of it.

## Verdict: PASS

| Page | Item against the page |
| --- | --- |
| `h2p-bo` | section 1 does say the regional principle with translations, dilations and Noether symmetries "identif[ies]" the pointwise surface |
| `hehp-bo` | section 2 says the generators "single out" the curved zero-flux surface |
| `h2p-sta` | the introduction says Schwinger's regional variation "singles out" ∇ρ·n = 0 from the on-shell −¼∇²ρ, a net flux |
| `bg-rdm-cumulant` | the introduction says ℒchem "selects proper open subsystems" |

The record paragraphs agree with the items. Merges are clean; build 78 pages, 0 problems; the banners show on the
built pages.

## Record sentence (append after each new paragraph)

> Reviewed independently on 2026-12-05 (reviews/site-banner8-2026-12-05.md): passed. The review covers the banner item
> of that date, not the page's other statements, numbers or citations.

## The three borderline passages: no banner needed

- `bg-schrodinger-dirac` section 11: "∇ρ·n = 0 is the surface condition under which the regional action principle
  closes". True as a sufficient condition; "the" invites reading it as selected. Worth rewording in the text fixes, for
  example "Zero flux on every patch, the condition chosen for an atom, is one under which the regional action principle
  closes, with G and K agreeing on the basin."
- `qa-electron-localization-function`: "The zero-flux action principle of QTAIM does not select ELF surfaces." The
  negative statement is right.
- The `bg-calculus-of-variations` card ("how the variation of an open region leads to Bader's zero-flux atom"): the page
  states that the condition constrains the regions and is not produced by free variations. Acceptable.

## For the text fixes (not blocking)

`h2p-sta` repeats the claim outside its introduction: "no second-order G − K divergence to select zero-flux basins" and
"Unlike Schrödinger's G − K = ¼∇²ρ, the standard 4c Lagrangian singles out no boundary".

## Not checked

The pages' other statements, numbers and citations; the research-code pages' scripts.

## Replacement head 62ea6ef (on dfc98ab): PASS with one replacement

The four items and records above are unchanged. Additions: `h2-bo` (section 1 does say the variation "identif[ies]"
the midplane surface; the midplane has zero flux by symmetry): right. `introduction` (heading and callout say the
boundaries come from or follow from Schwinger's principle): right. `bg-schrodinger-dirac` (section 11 and the table of
section 13): right, except "That surface term is the flux of ∇ρ through the whole wall". The surface term of section
11 is that of any variation; only for the amplitude variation is it a multiple of the net flux. In
`site/audit-notices.json` replace

- old: `That surface term is the flux of ∇ρ through the whole wall; zero flux on every patch is a condition that defines the atom.`
- new: `For a uniform change of amplitude that surface term is, up to a constant factor, the flux of ∇ρ through the whole wall; zero flux on every patch is a condition that defines the atom.`

Merged with `cc3ed3b` and with this replacement: clean, build 78 pages, 0 problems (`~/.cache/qtaim-site-review/mc8b/`).
Applied exactly, the head passes. Record sentence as above, for all seven records.
