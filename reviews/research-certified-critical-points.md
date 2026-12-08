# Independent Review: `research-certified-critical-points` ("Certified critical-point theorems in 3D space and 4D spacetime: whole-space Krawczyk completeness and invariant (4, σ) catastrophes")

- **Page:** `site/articles/research-certified-critical-points.html` (`slug: research-certified-critical-points`, section: `research`)
- **Independent Reviewer:** `b7b2004c-3d8d-4fb9-bb48-9a33337ab7c3` (`Research Papers Independent Reviewer`)
- **Verdict:** **passed** (all reviewer findings remediated and verified)

## 1. Theorems, Benchmarks, & Remediations Verified
1. **Whole-space $\mathbb{R}^3$ Krawczyk & far-field completeness:** Verified primitive-rescaled gradient $\mathbf{f}_{O_X}(\mathbf{x})$ (distinguishing per-box carrier nucleus $\mathbf{O}_X$ from primary box center $\mathbf{O}_B$), all 7 certificate rows (`177,017` unit assertions, `35,140` PySCF 4th-derivative checks), enclosure width $\le 1.05\times 10^{-12}\text{ bohr}$ (`bicyclopentane.json`: $1.0408\times 10^{-12}\text{ bohr}$), `Shell box tests` column header, and $\mathrm{Li_2}$ $(3,+3)$ zero at $2.7\times 10^{16}\text{ bohr}$.
2. **Diffeomorphism- and Lorentz-invariant $4\times 4$ spacetime $(4,\sigma)$ classification:** Remediated congruence invariance $J H J^T$ ($\det J \neq 0$) to cover both Lorentz boosts ($O(1,3)$ on $|J|$) and Galilean/unit diffeomorphisms on Born–Huang $\rho(\mathbf{x}, t)$, and stated Newton worldline rootfinding for the 9 $\mathrm{H_4^{3+}}$ spacetime critical points ($t = 0$, $93.096$, $166.293\text{ a.u.}$).
3. **Citations & Markup:** Updated Moore (1966) tag to `[record]`, added Moore (1977) `[record]`, fixed `.tablewrap` CSS class, and verified strict `ElementTree` XML validity (`0` errors).


## 2026-12-07 audit correction (source correction; not a pass)

The page now distinguishes separate research-code interval results for seven stored densities from libqtaim’s local sampled flag, and states that the LiH library graph misses four points. The interval results and full mathematical claims were not independently re-reviewed in this correction; the page remains in review.
