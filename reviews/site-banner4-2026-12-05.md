# Independent review: two audit-banner items on Deep-Dive III (commit bcbdda2)

Date: 2026-12-05. Branch `dev-site-banner4`, commit `bcbdda2` (signed, no attribution lines), parent `24e11d7`
(published master). Page `research-horizon-noether-spacetime`. The reviewer wrote neither the page nor the change.

## Verdict: CHANGES REQUIRED (one phrase in the banner item, one in the record)

**"Only non-negative" is not true of the density named.** The Maxwell field part (E² + B²)/8π is non-negative. The
Belinfante energy density of Dirac matter is not: for the free field (c = m = 1), the superposition of two
positive-energy plane waves, p = 5 and p = 3 along z with relative amplitude −1.306, has
T⁰⁰ = Re ψ†i∂_tψ = −0.276 where ψ†ψ = 0.099 (`~/.cache/qtaim-site-review/banner4/t00.py`). What the midway point shows is
only that the sum is not strictly positive. The record states the claim without any restriction.

| File | Replace | By |
| --- | --- | --- |
| `site/audit-notices.json` | `It is only non-negative: midway between two clamped protons with no electron the electric and magnetic fields vanish, and the sum with them.` | `It need not be positive there: midway between two clamped protons with no electron the electric and magnetic fields vanish, and the sum with them.` |
| `reviews/research-horizon-noether-spacetime.md` | `density is only non-negative (midway between two clamped protons with no electron, E = B = 0 and there is no matter)` | `density need not be strictly positive (midway between two clamped protons with no electron, E = B = 0 and there is no matter, so it vanishes)` |

Each string occurs once. With exactly these two replacements and nothing else changed against `bcbdda2`, this verdict
becomes PASS on a re-diff. Expected files: `~/.cache/qtaim-site-review/banner4/expected-*`.

## Checked

- Diff: two files only; two banner items appended to the page's list, one paragraph to its record; JSON valid.
- Builds of `24e11d7` and `bcbdda2`: 78 pages, 0 problems each; only this page differs. A fresh build of master equals
  the published page.
- Both items quote the published text correctly.
- The second item and its record sentence are correct: G_M − K_M = ¼∂_a(M^ab ∂_bρ) for real symmetric M, so
  G_M(Ω) − K_M(Ω) = ¼∮(M·∇ρ)·n dS, and any region with zero net flux has the equality.

## Not checked

The rest of the page and the other banner items.
