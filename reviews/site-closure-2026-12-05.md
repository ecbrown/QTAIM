# Independent check: the corrected closure warning (dev-banner-closure 9e94f0e)

Date: 2026-12-05. `9e94f0e` (signed), parent master `1099399`. The reviewer wrote none of it.

## Verdict: PASS with one replacement

The facts are right. The item's opening words are not: `dV_surf` is not a residual, and nothing in the item shows a
residual being forced any more. In `site/audit-notices.json` replace

- old: `Residuals are not reported unforced everywhere: the atom results return dV_surf, the interatomic Maxwell surface flux, as zero without computing it.`
- new: `Not every reported value is computed: the atom results return dV_surf, the interatomic Maxwell surface flux, as zero without computing it.`

Built with it: 78 pages, 0 problems; `docs/` changes only the conventions page and the manifest. Applied exactly, it
passes.

## Checked

| Statement | Check |
| --- | --- |
| summit computes both populations independently | `src/qtaim_h2p_lchem.c`: `N1`, `N2` come from the two sides of the surface; NaN otherwise. Surface since `0f66d01` (in v1.6.0); 1.5.0 had `N1 = 1.0 - N2` |
| N1 + N2 − 1 = −1.6e-13 to −1.7e-13, with and without axial field | re-run on the 1.7.1 sources (R = 2 bohr): −1.61e-13 field free, −1.74e-13 at F = 0.01, −1.71e-13 at 0.02; H₂⁺ at R = 4: −2.9e-13. Agrees with `lchem_171.json` |
| atom results return `dV_surf` as zero | `src/QTAIM.c` (`ar_out->dV_surf = 0.0`); README 1.7.1: "is returned as zero and is not a result" |

## Record sentence (append after the new paragraph)

> Reviewed independently on 2026-12-05 (reviews/site-closure-2026-12-05.md) and passed with that review's wording. The
> review covers this item only.

## Not checked

Other routines for forced values; the rest of the banner list.
