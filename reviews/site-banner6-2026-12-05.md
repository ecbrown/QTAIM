# Independent check: zero-flux warnings on three pages (dev-site-banner6 d5b40ef)

Date: 2026-12-05. `d5b40ef` = `ef78112` plus one commit (the second Anderson-Ayers item and its record paragraph);
base `2b638b6`; both signed. The reviewer wrote none of it.

## Verdict: PASS

| Page | Item against the page and the mathematics |
| --- | --- |
| `qa-h2o-lcao-zero-ode` | the page does say Schwinger's regional action principle "selects" an oxygen subsystem bounded by walls with ∇ρ·n = 0, and labels the section 2 equation a "Schwinger boundary-variation equivalence"; ⟨∇ρ ∇Θ⟩₀ = 0 with ∇Θ = −nδ is ∇ρ·n = 0 on the wall |
| `commentary-cioslowski-dirac` | introduction, figure and caption derive and "select" ∇ρ·n = 0 from K − G = −¼∇²ρ; the identity gives K(Ω) − G(Ω) = −¼∮∇ρ·n dS, a net condition |
| `commentary-anderson-ayers-divergence` | item 1: the page says amplitude variation "gives" ∮∇ρ·n dS = 0; it gives a boundary term in that flux. Item 2: J[S] = ∫(∇ρ·n)² dS vanishes exactly where ∇ρ·n = 0, and uniqueness through a bond saddle is false: water's molecular plane is a mirror plane, so ∇ρ is tangent to it, and it passes through both O–H bond saddles. The replaced clause (surfaces of revolution) is gone |

The three record paragraphs agree with the items. Trial merge into master `14c8f3a`: clean; build 78 pages,
0 problems; `docs/` changes only the three pages and the manifest.

## Record sentence (append after each page's new paragraph)

> Reviewed independently on 2026-12-05 (reviews/site-banner6-2026-12-05.md): passed. The review covers the banner
> item(s) of that date, not the page's other statements, numbers or citations.

## For the later text fixes (not blocking)

- The Anderson-Ayers card in `site.json`, shown on an index without a banner, still says least-flux geometry and the
  other three resolutions "fix Bader's atoms uniquely".
- Anderson-Ayers also says the symmetries "single out" the ∇ρ direction; the item does not mention it.
- The Cioslowski-Karwowski figure also says the osmotic gradient flux "vanishes only on S_AB".

## Not checked

The pages' other statements, numbers and citations.
