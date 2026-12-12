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

## Realignment (2026-12-11)

- **Status:** full review pending: Gemini, after 2026-12-12 20:48 CST. The realignment was made by Claude (Sonnet 5.5) and has had no independent review. The page status in `site.json` is left for the coordinator to set at the merge.
- **Page:** `site/articles/research-certified-critical-points.html`, sha256 `1bc5731a1ede91d1bb9847c325a46dc54166360580704b7226044d888332f1ab`. Before the realignment (commit `56981f8`): `78039952159f5a6eecb0b3aef4a1e843cecf2e27fc937d5d446808f63923b8c1`.
- **Class:** framing, because the opening is rewritten as one neutral question that places the page in the argument (the calculation supplies the fields; the action gives balance laws for every region; a selector, the selector postulate, chooses the atoms; the atomic properties follow). It is therefore not eligible for the quick diff check.
- **Changes:**
  - Opening: one neutral question (what interval-Newton certificates and the library's `certified` flag each establish about the critical points of the electron density), then one sentence: the critical points and gradient paths of the selector field, here the electron density, form the molecular graph of the atoms, so a missing critical point changes the graph. The scope sentences that followed are unchanged.
  - Headings: `Theorem 1:` and `Theorem 2:` moved after the names, as `(Theorem 1)` and `(Theorem 2)`, in the contents and the section headings. The contents entry of section 3 now matches its heading (it said `Certified benchmark results on seven ab initio densities`; the heading says separate research-code results on seven stored densities).
  - Terms: QTAIM became AIM (title, heading, footer) and `whole-space QTAIM application` became `whole-space application to atoms in molecules`.
- **Numbers:** None added or changed. (Method: the numeric tokens of the visible text, including formulas and figure text, of the base page and the new page were compared.)
- **Self-checks:** Preview build (`python3 tools/build_site.py --preview`) reports 0 problems; the source parses as XML (the build checks it and its list of forbidden terms). No raw backtick or mathvariant added, no exclamation mark added, every contents anchor resolves, and every link into the glossary (`#selector`, `#determination`) resolves. American spelling: none of the usual British forms left (`labelled`, `centre`, `towards`, `normalisation`). The visible text was read word by word against the base commit.
- **Independent review before the pause:** none was run for this page.
- **For the reviewer:**
  - The new sentence about the molecular graph (the Poincare-Hopf discussion in section 1 supports it).
