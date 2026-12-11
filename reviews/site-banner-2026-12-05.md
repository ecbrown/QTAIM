# Independent review: audit-banner item on the horizon hub (commit 18959b0)

Date: 2026-12-05. Branch `dev-site-banner`, commit `18959b0` (signed, no attribution lines), parent `a449dff` (published
master). Page `research-lchem-subsystem-horizons`. The reviewer wrote neither the page nor the change.

## Verdict: PASS

## Checked

- Diff: two files only. One banner item added in `site/audit-notices.json` (valid JSON), one paragraph appended to
  `reviews/research-lchem-subsystem-horizons.md`. No article, manifest or figure change.
- Builds of `a449dff` and `18959b0`: 78 pages, 0 problems each; only the hub page differs. A fresh build of `a449dff`
  equals the published hub page byte for byte.
- Mathematics: for the symmetrised first-order Dirac Lagrangian density the row of a variation is
  (i/2)(ψ̄γ^μδψ − δψ̄γ^μψ). With δψ = εψ, ε real, it is (i/2)ε(ψ̄γ^μψ − ψ̄γ^μψ) = 0; the mass and potential terms carry
  no derivatives. So that Lagrangian does not give −¼∇ of the Dirac densities in Γ_chem. This agrees with
  `lean/JET_MAPPING.md` C2 and C13 (`Jet.dirac_amplitude_row`).
- The item describes the published text correctly (section 1, the formula −¼∇Γ_chem) and claims nothing about the
  nuclear terms.

## Optional wording (not required)

"Symmetric Dirac density" can be read as a probability density, next to "Dirac densities" in the same sentence. If
wanted, replace "the amplitude row of the symmetric Dirac density vanishes identically" by "the amplitude row of the
symmetrized first-order Dirac Lagrangian density vanishes identically". It occurs once in the banner file and once in
the record. This PASS covers the commit with or without that exact replacement.

## For the maintainer

The published Deep-Dive III (`research-horizon-noether-spacetime`) still says that amplitude rescaling enforces zero
flux of Γ_chem on the moving wall. Its banner does not say that the row vanishes for Dirac matter, nor that the
variation enforces nothing. The draft on `dev-site-horizons` rewrites that bullet.

## Not checked

The rest of either page; the other banner items.
