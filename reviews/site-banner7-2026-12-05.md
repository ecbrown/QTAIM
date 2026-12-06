# Independent check: zero-flux warnings on bo-spine and lchem (dev-site-banner7 2bbd4ec)

Date: 2026-12-05. `2bbd4ec` (signed), base `95d7f28`; trial merge with master `9b95ce8`. The reviewer wrote none of it.

## Verdict: PASS

| Item | Against the page and the mathematics |
| --- | --- |
| bo-spine 1 | the introduction does say the boundary is found directly from Schwinger's principle and that atoms are "dictated" by it; the section 2 identity L(Ω) = K − G = −¼∮∇ρ·n dS holds for any region |
| bo-spine 2 | section 3 says the generators make following ∇ρ partition space "canonically" and defers the argument |
| lchem 1 | section 3, Track B: the nuclear terms "producing" the mass-weighted zero-flux law; summed over species on a common region they give the net flux −¼∮∇Γ·n dS only |
| lchem 2 | section 3, Track C says four-component selection "is derived"; the cited commentary calls whether a four-component second-order action selects ψ†ψ or \|J\| "a live research question" |

The two record paragraphs agree with the items. Merge with `9b95ce8` is clean; build 78 pages, 0 problems; `docs/`
changes only the two pages and the manifest.

## Record sentence (append after each new paragraph)

> Reviewed independently on 2026-12-05 (reviews/site-banner7-2026-12-05.md): passed. The review covers the banner items
> of that date, not the page's other statements, numbers or citations.

## For the text fixes (not blocking)

The bo-spine card, on an index without a banner, says the zero-flux boundaries "follow step by step from Schwinger's
action principle".

## Not checked

The pages' other statements, numbers and citations.
