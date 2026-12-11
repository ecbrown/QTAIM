# Independent review: audit-banner item on Deep-Dive III (commit 587fa0a)

Date: 2026-12-05. Branch `dev-site-banner3`, commit `587fa0a` (signed, no attribution lines), parent `ae58c99`
(published master). Page `research-horizon-noether-spacetime`. The reviewer wrote neither the page nor the change.

## Verdict: PASS

## Checked

- Diff: two files only. One banner item added to the page's list in `site/audit-notices.json` (valid JSON), one
  paragraph appended to `reviews/research-horizon-noether-spacetime.md`.
- Builds of `ae58c99` and `587fa0a`: 78 pages, 0 problems each; only this page differs. A fresh build of `ae58c99`
  equals the published page byte for byte.
- The item quotes the published text correctly (section 1: amplitude rescaling "enforcing" zero flux of Γ_chem and
  K = G).
- "The variation does not enforce it": the first variation of a regional action is an identity for any wall, with the
  wall flux of the row left in it; setting that flux to zero at each point is a further condition.
- Dirac row: with δψ = εψ, ε real, (i/2)ψ̄γ^μ(εψ) − (i/2)(εψ̄)γ^μψ = 0, so the symmetrized first-order Dirac
  Lagrangian density has no amplitude row.

## For the maintainer (published on this page, not in its banner; the draft rewrites the last two)

- "J^μ = (cΓ_chem, j)" and the moving-region balance with j − Γ_chem u_S use the mass-weighted Γ_chem where a conserved
  current of one density is meant.
- The Belinfante sum is called "strictly positive" across bare-proton voids. It vanishes at the midpoint of two clamped
  protons with no electron.
- The metric flux condition is said to restore G_M = K_M "uniquely". Any region with zero net flux of M∇ρ has the
  equality.

## Not checked

The rest of the page; its numbers; the other banner items.
