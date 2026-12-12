# Independent review: `qa-q007-h2plus-bond-point` ("H₂⁺: Is There a Bond Point at Infinite Separation?")

## Verdict: passed

Passed on 2026-12-04 for the revised page, sha256 `2ce50fe5976a5080a5bd9bfbedea8b2caa8ef797d15537a90c5f9bd1ae0943c5`,
built from `page.tpl` sha256 `ae37ddb78f6ff949a2b49427cffda378df8ed7564717c1f2eb332a0c6dddba98` and the unchanged
`data.json`. The first round asked for changes (R1 to R8, below); the re-review of the diff is recorded here.

## Re-review of the revision

Scope: the difference from the first reviewed copies (`build/handoff/q007/reviewed.html`, `page.tpl.reviewed`) only.

- Applying R1 to R8 and the caption change of optional item 4 to `page.tpl.reviewed` gives the current `page.tpl` in
  every line but one, line 153 (section 8, the added proof of X′ < 0). A scratch run of the generator on the current
  template reproduces the live page byte for byte. The three SVG figures are unchanged.
- The revised page parses as XML; no `!`, backtick, bold `mathvariant` or configured forbidden string outside the SVGs.

The added proof, line by line:

| Step | Verdict |
|---|---|
| Radial equation is that of Fact 2 with 2R replaced by (Z_A+Z_B)R | correct |
| Borrowed facts: positive ground state, E < 0, product X(ξ)Y(η), X decaying. A positive product gives Y with no zero, so by Sturm–Liouville −A is the lowest eigenvalue of the Y equation | correct, and the borrowing is stated |
| With α_j = Z_j/(Z_A+Z_B), Σα_j = 1, so Ĥ = Σ_j (−½α_j∇² − Z_j/r_j) | correct (Z_A, Z_B > 0) |
| One centre ground energy −Z_j²/(2α_j) = −Z_j(Z_A+Z_B)/2; the sum bounds E from below by −(Z_A+Z_B)²/2 | correct |
| p² = −ER²/2 gives p ≤ (Z_A+Z_B)R/2 | correct |
| The trial quotient for −A gains ∫(Z_A−Z_B)Rη cosh² pη / ∫cosh² pη, which vanishes by oddness; the rest is unchanged, so −A < 2p − p² | correct, sign of the operator checked |
| q(1) = A + (Z_A+Z_B)R − p² > (Z_A+Z_B)R − 2p ≥ 0 | correct |
| Fact 2, steps 1 and 2, then give X′ < 0 for ξ > 1 and at ξ = 1 | correct |
| Given the minimum of Y at η_b: the whole hyperboloid is the interatomic surface, the bond point is its point on the axis, B is a maximum (the minimum forces Y′(1) > 0) | correct |

The proof agrees with the numerical checks of section 2. The sections below describe the first round: "required
changes" there are now applied, optional items 1 and 4 are applied, and items 2, 3 and 5 remain optional.

## First round

- Date: 2026-12-04. Reviewer: an agent that did not write the page.
- QTAIM HEAD `11083e4` (the page is untracked, `build/handoff` is not tracked). rfwb HEAD `6af3420`; the page cites no
  rfwb result.
- sha256 (first round) of `site/articles/qa-q007-h2plus-bond-point.html`: `87e2b28fdc12a47ff03fe1d70059ba470ed5df6ab1a801d15fe35fd44ecc899c`
- sha256 (first round) of `build/handoff/q007/data.json`: `db6b2d657a494945daf46c2f6a97209536dd96a8d2a13196d9b27cda736d884d`
- sha256 (first round) of `build/handoff/q007/page.tpl`: `bc0369d2781e9b34550f8b5f7f240bec5865846d6d84d02b7aa894b8d3f8019f`
- The page, generator, data and figures were not edited, and `compute.py`, `figs.py` and `page.py` were not run in place.
  A scratch copy of `page.py`, writing only to scratch, rendered the template with all required replacements applied:
  each old text matches once and the patched template passes the generator's own checks.

## Required changes

The HTML is generated, so the replacements are written against `build/handoff/q007/page.tpl`. Rebuild with `page.py`
afterwards (and `figs.py` is not needed). Each old text occurs once in the template.

### R1. Section 7: the range of κ is wrong, and the continuity sentence overreaches

For κ ≥ e^R the point z = ½ ln(1/κ) is at or beyond proton A, not between the protons. At fixed finite R every
0 ≤ κ < e^(−R) gives no bond point, so the answer is continuous at κ = 0 there; the discontinuity is only in the large-R
answer.

Old:

```
which lies between the protons exactly when $\kappa&gt;e^{-R}$. Any fixed admixture, however small, passes that test once $R$ is large enough. The pure atom $\psi=a$ ($\kappa=0$) has one maximum and no bond point. So “is there a bond point” is not continuous in the state.
```

New:

```
which lies between the protons exactly when $e^{-R}&lt;\kappa&lt;e^{R}$. Any fixed positive $\kappa$, however small, passes that test once $R$ is large enough. The pure atom $\psi=a$ ($\kappa=0$) has one maximum and no bond point. At a fixed finite $R$ every $\kappa$ below $e^{-R}$ gives no bond point either, but that window closes as $R$ grows. So the answer at large $R$ is not continuous in the state: it differs between $\kappa=0$ and any fixed $\kappa&gt;0$.
```

### R2. Section 11: the "Laplacian identity" check is empty

With the section 4 formulas, λ∥ + 2λ⊥ = ρ_b (8p²/R² − 16/R) = −4ρ_b (E + 4/R) for any A, because p² = −ER²/2. Its
agreement to 60 digits is algebra. The real test is a finite difference Laplacian of the solved ψ; the author's
`fd_z`, `fd_perp` and this review (relative agreement 2 × 10⁻⁷ or better, double precision) supply it.

Old:

```
, and the Laplacian identity holds to the working precision.
```

New:

```
. The sum $\lambda_\parallel+2\lambda_\perp$ of those formulas equals $-4\rho_b(E+4/R)$ by algebra, so the finite differences are the test of both.
```

### R3. Section 4: name the standard facts the proof rests on

"Proved" is justified only given the unique positive ground state and its separation, which the page asserts without
saying that they are borrowed. "−A is the lowest eigenvalue" also needs its reason (Y has no zero).

Old:

```
The ground state is positive and factorizes, $\psi=X(\xi)\,Y(\eta)$, where
```

New:

```
The proof uses standard facts about ground states that are not derived here: the ground state is unique and can be taken positive, so it shares the symmetries of the two protons (rotation about the axis and reflection in the midplane), it has $E&lt;0$, and, since Schrödinger's equation separates in these coordinates, it is a product, $\psi=X(\xi)\,Y(\eta)$, where
```

Old:

```
The number $-A$ is the lowest eigenvalue of the second equation, so no trial function $T$ gives less than $-A$ in
```

New:

```
Write the second equation as $-\big((1-\eta^2)Y'\big)'-p^2\eta^2Y=-A\,Y$. A number on the right for which a bounded solution exists is called an eigenvalue. By the Sturm–Liouville theorem a solution with no zero belongs to the lowest one, and $Y&gt;0$. The lowest eigenvalue is also the smallest value of a certain quotient over all smooth trial functions $T$, so no $T$ gives less than $-A$ in
```

### R4. Section 9: the clamped density is not exactly a conditional density

It is the Born–Oppenheimer approximation to one. The site's own `hdp-mass-ramp` page measures the difference
(N_D − N_H of 6.8 × 10⁻⁴ at R = 2, where the clamped density gives zero).

Old:

```
The density in this page is, in that setting, a conditional density: the electron's distribution given the nuclear separation and orientation.
```

New:

```
The counterpart there of the density on this page is a conditional density: the electron's distribution given the nuclear separation and orientation. The clamped density is the Born–Oppenheimer approximation to it, not the same function.
```

### R5. Section 2: Schrödinger's equation, V, E, the ground state and ∇² are used but never introduced

Old:

```
where $r_A$ and $r_B$ are the distances to the two protons. A <b>critical point</b>
```

New:

```
where $r_A$ and $r_B$ are the distances to the two protons, and $\nabla^2$, the Laplacian, is the sum of the second derivatives in $x$, $y$ and $z$. A <b>stationary state</b>, or eigenstate, with energy $E$ solves Schrödinger's equation $\hat H\psi=E\psi$, that is $-\tfrac12\nabla^2\psi+V\psi=E\psi$ with the potential energy $V=-1/r_A-1/r_B$. Its density does not change in time. The <b>ground state</b> is the one with the lowest $E$. A <b>critical point</b>
```

### R6. Section 3: the letters of the count are undefined

Old:

```
Two maxima and one bond point satisfy the count $n-b+r-c=1$.
```

New:

```
The Poincaré–Hopf count for a molecule is $n-b+r-c=1$, where $n$, $b$, $r$ and $c$ are the numbers of nuclear maxima, bond points, ring points and cage points; here $2-1+0-0=1$.
```

### R7. Section 8: the boxed statement needs its status

It is a leading order argument tested numerically, set beside two statements the page calls exact. At finite R the
criterion is not k < 2Z_B (this review finds a bond point at Z_A = 1.99, R = 6, where k = 2.07).

Old:

```
there is one atom and no bond path.</p></div>
```

New:

```
there is one atom and no bond path.</p></div>
  <p>The box is a leading order result at large $R$, not a proof at a stated finite $R$: it replaces the tail of the far atom by its limiting form. The two tables below compare it with the exact two centre solution.</p>
```

### R8. Words used without a gloss

Old (section 4):

```
as the point where the bond point becomes classically forbidden.
```

New:

```
as the point where the bond point becomes classically forbidden, meaning that the potential energy $V$ there exceeds the energy $E$.
```

Old (section 4, Fact 3):

```
So each proton is a maximum, with a cusp.
```

New:

```
So each proton is a maximum, with a cusp: a sharp peak where the slope does not tend to zero. It counts as a maximum of the molecular graph although $\nabla\rho$ is not defined there.
```

Old (section 5, inside the `table(...)` caption string):

```
'Limits of the exact solution, obtained by Richardson extrapolation in 1/R.'
```

New:

```
'Limits of the exact solution, obtained by Richardson extrapolation: a polynomial in 1/R is fitted to the values at several large R and read off at 1/R = 0.'
```

Old (section 6):

```
and the variance of the count is
```

New:

```
and the variance of the count, the average squared departure from its mean, is
```

Old (section 7):

```
Let $\psi_u$ be the lowest odd state, positive near A,
```

New:

```
Let $\psi_u$ be the lowest odd state (one that changes sign under reflection in the midplane), positive near A,
```

## Optional improvements (not conditions of passing)

1. **Section 8, X′ < 0 can be proved, not just checked.** Splitting the kinetic energy in the ratio Z_A : Z_B gives
   E ≥ −(Z_A+Z_B)²/2, so p ≤ (Z_A+Z_B)R/2. The term (Z_A−Z_B)Rη integrates to zero against cosh² pη, so
   A > p² − 2p still holds, and q(1) = A + (Z_A+Z_B)R − p² > (Z_A+Z_B)R − 2p ≥ 0.
   Old: `Provided $X'&lt;0$ (checked numerically for the cases below), the interatomic surface`
   New: `Here $X'&lt;0$ again: Fact 2 goes through with $2R$ replaced by $(Z_A+Z_B)R$, because $E\ge-(Z_A+Z_B)^2/2$ gives $p\le(Z_A+Z_B)R/2$, and the extra term $(Z_A-Z_B)R\,\eta$ averages to zero over the even trial function, so $A&gt;p^2-2p$ as before. Therefore the interatomic surface`
2. Section 5: λ∥ ≈ 2ρ_b and λ⊥ ≈ −4ρ_b/R appear in the box without a step. They follow from d ln φ_A/dr = −1 + 1/R at
   the midpoint, and across the axis from r − R/2 ≈ s²/R as in section 3.
3. Section 6: "The pair of numbers (graph, populations)" should read "The pair (graph, populations)".
4. Section 7 figure caption: the dashed curve is sampled and its lowest point at the node is about 10^(−11.4), while
   the floor of 10^(−14) is where the purple curve is clipped beyond z of about 7.6.
   Old: `which falls to zero at its node (the plot stops at 10<sup>−14</sup>) and rises again to a peak at B.`
   New: `which falls to zero at its node (the sampled curve stops short of it) and rises again to a peak at B. Values below 10<sup>−14</sup> are drawn at 10<sup>−14</sup>.`
5. The page says its code and data are not public. Before publication, consider moving `h2c.py`, `compute.py` and
   `data.json` to a tracked place, so the numbers have inspectable provenance.

## 1. Derivations re-derived

| Item | Verdict |
|---|---|
| LCAO: only critical point away from nuclei is the midpoint; ρ_b; ρ_b cosh² z; λ∥ = 2ρ_b; λ⊥ = −4ρ_b/R; ∇²ρ_b sign change at 4; nuclear maxima; surface and populations | correct |
| LCAO gap (4/3) R e^(−R) from 2(K − JS)/(1 − S²) | correct |
| Separated equations, also for unequal charges (A at η = −1) | correct |
| Fact 1: (1−η²)Y′ integral, 0 < A < p², Y′ < 0 on (−1,0), end slope | correct, given Y > 0 and even |
| Fact 2: sign argument given q(1) > 0 and decay of X | correct |
| E ≥ −2 by two mass-2 hydrogenic operators, so p ≤ R | correct |
| Trial function cosh pη: quotient, both integrals, (x cosh x − sinh x)/(x + sinh x) < x, A > p² − 2p, q(1) > 2R − 2p ≥ 0 | correct; needs −A lowest (R3) |
| Fact 3: no critical point off the axis or beyond the protons, one on the segment, nuclear maxima, midpoint curvatures | correct |
| ∇²ρ_b = −4ρ_b (E + 4/R) | correct |
| Holstein–Herring: χ equation, ln χ, χ(mid) = 2e^(−1/2), ρ_b ≈ (8/πe) e^(−R), λ ratios | correct |
| Gap by the midplane flux (not shown on the page): ΔE = 2∮φ∂φ over the midplane = 4R e^(−R−1) | agrees with the quoted formula |
| Two-state matrix, N_A, order of limits | correct |
| Unequal charges: downward parabola, at most one turning point and it is a minimum; hyperboloid surface | correct |
| Coulomb function e^(−ks) M(Z_B/k, 1, k(s−r)): substitution gives Kummer's equation; expansion; k < 2Z_B; equation for s*; a root exists for ½ < a < 1 | correct as a large-R limit |
| Threshold ratio 2, independent route: large-p estimate of A gives p² − A − (Z_A−Z_B)R ≈ R(2Z_B − Z_A) at leading order | agrees |
| HD⁺ atomic gap ½(μ_D − μ_H) and N_D = ½(1 + gap/√(gap² + ω₀²)) | correct as a two-state estimate |
| κ admixture range | wrong (R1) |

**Hunt for gaps in the exact proof.** Apart from the borrowed facts of R3 none was found. A numerical scan with this
review's solver at 90 separations from R = 0.02 to 40 satisfied 0 < A < p², A > p² − 2p, p ≤ R, q(1) > 0, Y′ < 0 on the
negative half and X′ < 0 where X is resolved. E + 4/R changed sign once on 0.05 ≤ R ≤ 30; the page does not claim a
proof of uniqueness.

## 2. Numbers

Independent solver written for this review: Rayleigh–Ritz in Laguerre functions (radial) and normalized Legendre
polynomials (angular) in double precision, matched in A; for midpoint and near-nucleus values, Y by power series from
both ends in 50-digit decimal arithmetic. It does not share code with `h2c.py`. One thread, `nice -n 10`.

| Page item | Result |
|---|---|
| Exact table, R = 1 to 20 (E, ρ_b, λ⊥, λ∥, ∇²ρ_b, N), curvatures by finite differences of ψ | reproduced |
| LCAO ρ_b column | reproduced |
| Laplacian sign change | 5.842938 (page 5.8429; `h2p-tunnelling` prints 5.8429) |
| ρ_b e^R limit | own values R = 30 to 60, 4-point Richardson 0.936783; 8/(πe) = 0.936797 |
| λ∥/ρ_b, Rλ⊥/ρ_b limits | 2.000, −4.000 |
| Gap | own R = 10, 15, 20: ratio to 4R e^(−R−1)(1 + 1/(2R) − 25/(8R²)) = 0.99569, 0.99894, 0.99959. Double precision is unreliable for the gap from R = 30; there the page's rows R = 30 to 60 were compared with the same series (relative differences 1.1 × 10⁻⁴ falling to 1.3 × 10⁻⁵), and a 4-point Richardson of those rows gives 1.47152 (4/e = 1.47152) |
| Swapping state table (gap, period, N, node) at R = 2, 6, 10, 20 | reproduced |
| Travelling point at R = 10, seven rows, position, ρ and both curvatures | reproduced (last rows need exact derivatives; double precision differences are noisy) |
| One interior minimum and no interior maximum on the segment, R = 6, 10, 20, 41 further values of cos ωt in [−0.999, 0.999] | confirmed; the outer axis pieces were not rescanned |
| Near-equal charges table | reproduced |
| X′ < 0 for unequal charges | q(1) = A + (Z_A+Z_B)R − p² > 0 for Z_A = 1.2, 1.5, 1.8, 1.95, 2.2 at R = 6, 10, 20, 30, which suffices by the Fact 2 argument; direct sign of X′ confirmed on 1 ≤ ξ ≤ 1 + 15/p. Double precision sign tests of X′ or Y′(1) break down at large p and large ξ, so q(1) and p² − A − (Z_A−Z_B)R are the tests relied on |
| Order of limits table | reproduced (R = 30 with the series gap) |
| Unequal charges: s*, extrapolated distances, R = 10 and 20 table | reproduced; s* by own decimal Kummer series: 1.228271, 0.453306, 0.123713 (and 0.02630 at Z_A = 1.95) |
| Threshold scan Z_A = 1.99, 2.0, 2.01, 2.05, 2.2, R = 0.2 to 15, by the sign of p² − A − (Z_A−Z_B)R | 1.99: bond point from about R = 6; 2.0 and above: none in the range. Z_A = 1.5 has none at R = 0.2 and 0.5, consistent with the page's "large R" |
| HD⁺: 1.3598 × 10⁻⁴ hartree, 29.84 cm⁻¹, R = 11.77, five table rows | reproduced; masses read from `wolfram/QTAIM.wl` |
| Section 3 check size 2.3 × 10⁻⁷; section 11 values 5.5 × 10⁻¹⁴, 2.5 × 10⁻²⁴; Coulomb finite difference residual | agree with `data.json`; the author's second Galerkin code was not rerun |
| 24.19 as | correct |

**Literature check of the asymptotics.** The expansion J = ½(E_g − E_u) = 2R e^(−R−1)(j₀ + j₁/R + j₂/R² + …) with the
leading coefficient attributed to Holstein and Herring was read in arXiv:1406.1905 (text and Table I, which lists exact
coefficients of Čížek et al. with magnitudes 1, 0.5, 3.125, …). Hence E_u − E_g = (4/e) R e^(−R) (1 + 1/(2R) −
25/(8R²) − …), matching page and numbers. Damburg and Propin (1968) itself was not read. The midpoint density limit
8/(πe) was checked by derivation and numerics only; no published statement of it was located or sought beyond that.

## 3. Citations

Bibliographic records were checked by web search or Crossref; no text was read for them, matching the `[record]` tags.
`rfwb/spec/` was not the source; of these works `rfwb/bibliography/` lists by file name only Bader (1990).

| Reference | Record |
|---|---|
| Bader 1990, Oxford University Press | confirmed |
| Jaffé, Z. Phys. 87, 535 (1934) | confirmed |
| Bates, Ledsham, Stewart, Phil. Trans. R. Soc. A 246, 215 (1953) | confirmed |
| Kato, Commun. Pure Appl. Math. 10, 151 (1957) | confirmed |
| Holstein, J. Phys. Chem. 56, 832 (1952) | confirmed |
| Herring, Rev. Mod. Phys. 34, 631 (1962) | confirmed |
| Damburg, Propin, J. Phys. B 1, 681 (1968) | confirmed |
| Jona-Lasinio, Martinelli, Scoppola, Commun. Math. Phys. 80, 223 (1981) | confirmed |
| Simon, J. Funct. Anal. 63, 123 (1985) | confirmed |
| Bunker, Moss, Chem. Phys. Lett. 316, 266 (2000) | confirmed; title and search summaries support ortho–para g/u mixing |

## 4. House rules, markup, links, copying

- The page parses with `xml.etree.ElementTree`. No `!`, no backticks, no `mathvariant="bold"`, no `var(` or `rgb(`;
  SVG paints are `#rrggbb` or `none`; 133 ids, none duplicated, no dangling fragment reference; each figure has an
  `aria-label`. Calligraphic ℒ_BO is used.
- The forbidden strings configured in the `CONVENTIONS.md` JSON block (`claude.ai`, the maintainer's first name, `DMN`, `Proper IQA`) are absent from the page. The curly-quoted phrases are the
  page's own wording of the question, not quotations of a person. The opening is a neutral question. The site was not
  built for this review.
- Links: `bg-critical-points`, `h2p-tunnelling`, `h2p-r`, `hdp-mass-ramp`, `h2p-nonbo`, `qa-rhf-dissociation` are slugs
  in `site.json`, and `questions` is a section. `h2p-tunnelling` and `h2p-r` link texts match their headings in `docs/`;
  the cross-page claims (5.8429 in a Slater basis; graph persisting at every R; 29.84 cm⁻¹) are there.
- Figures were rendered and inspected; they agree with the text (see optional item 4).
- Bader text: the page's prose (math removed) was compared with the local OCR of the 1990 book by word n-grams. No
  seven-word run is shared; the one six-word run is the book's title in the reference list. OCR errors limit this test.
- Self-containedness: adequate after R3, R5, R6 and R8.

## Realignment (2026-12-11)

- **Page:** `site/articles/qa-q007-h2plus-bond-point.html`, sha256 `525cf6d426b13ce057899d7e1576567c4a712691728a207add8f32393d15275d`. Before this realignment (commit 56981f8): `3299459f5f9796db6142d102b2f799e00309a8593b75ef19c9554a41a7800a69`.
- **Verdict:** full review done by the Wolfram AI on 2026-12-11, final verdict PASS (see below). The verdict above holds for the text before the realignment only (the first lines above name the page text that was reviewed, sha256 `2ce50fe5976a5080a5bd9bfbedea8b2caa8ef797d15537a90c5f9bd1ae0943c5`; the page at 56981f8 had changed since, so the earlier verdict does not cover that hash exactly either).
- **Class:** content and framing. The opening was rewritten and framing was added. The page therefore needs a full review and does not qualify for the quick diff check that is reserved for changes of names, terms, spellings or links only.
- **Reviewer:** the Wolfram AI (model gpt-5-mini through Wolfram AI Access, `LLMSynthesize`), approved by the maintainer on 2026-12-11 in place of the Codex review that the usage limit blocked (every `codex exec` run stopped at once with "You've hit your usage limit" until 2026-12-16). It is a different model family from the author and it is not infallible; each of its findings was judged, as listed below.
- **What changed:** The lede opens with a neutral question (does the electron density of H2+ still have a bond critical point when the protons are infinitely far apart?). Section 2 says that rho is the selector field of this nonrelativistic one-electron model, that its basins are the atoms, that the populations are integrals over the basins, and that J0 is the Dirac counterpart. American spelling (behavior, center, tunneling), including the link text to the page on tunneling; two headings that were a question or colloquial are plain headings. Title and footer read AIM. Mathematics, tables and figures are unchanged.
- **Numbers:** compared token by token with commit 56981f8. Digit tokens added: 0 x1. Removed: none. The added token is the superscript 0 of J0. SVG blocks (three figures) are identical to the baseline, and one table caption changed (spelling). Everything else, including every value from a computation, is unchanged.
- **Data:** The numbers come from research code whose data are not in the repository (the page says so in its section 11); the check made here is that no number changed.
- **Checks made by the author, not an independent review:** the file parses with `xml.etree.ElementTree` inside the builder's wrapper, with no bold `mathvariant`, exclamation mark or backtick; the preview build reports 0 problems; spelling, the word "wall" and the use of "QTAIM" were scanned, and the page was compared with commit 56981f8 for words, digits or punctuation that a lost trailing space of an edit would have joined to the next word or to an inline tag (none found; the matches left are superscripts and file names, and, where a footer still has two adjacent spans, the same spans as in the baseline). Claims about the register, the Lean files and the notes were compared with lean/POSTULATES.md, lean/QtaimProofs/SelectorDetermination.lean, lean/QtaimProofs/Bridges.lean and HANDOFF.md Part 11: Selector postulate (E9) and the nonrelativistic case.
- **Not done:** the reviewer cannot open links or run commands, and it checks numbers only against the data in the package; see the full review below for what that left unchecked.
- **Status:** left to the coordinator, who owns site.json. The final round of the Wolfram AI review passed with no blocking finding. The numbers of the page are those of the earlier reviewed text; the realignment adds none.

### Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 1. **Final verdict:** PASS, no blocking finding.
- **What the final round read:** `new.html` (the page source with its figure blocks replaced by a placeholder; sha256 `46a8ae122f2f8a9226feddae9bd6859b6fc385beedface72ceff451b538dfc7e`; the omitted blocks are byte-identical to commit 56981f8) and `new.rendered.txt` (the text edition; sha256 `9894a57a0ac894cf155ba52d623861bba24ebc01cc13c9ba417f6c8452261ec2`), with the word diff against commit 56981f8.
- **Committed page:** sha256 `525cf6d426b13ce057899d7e1576567c4a712691728a207add8f32393d15275d`. Edits followed the final round: the quotation marks around mentioned phrases were replaced by italics and the heading of section 6 lost its quotation marks (findings 1 to 4 of round 1); no claim, number or equation changed, and the join check was run on the result. The page that the final round read is the page at commit 34fbfad (sha256 `09b0539754d06e4f25647f16d903f2919b1bbf8b0c57432b0afc689b8f3f2b22`); the `new.html` named above is that page with its figure blocks replaced by a placeholder. The committed page differs from it by eight lines (seven with italics, one heading).
- **Round 1** (verdict PASS; five minor findings):
  1. Minor, heading of section 6: quotation marks around 'At Infinite Separation'. Applied: the heading now reads 'What Infinite Separation Can Mean'.
  2. Minor, section 7: quotation marks around 'H and H+ far apart'. Applied in a different form: the phrase is italic. The marks enclose a phrase that the page mentions and discusses, not a quotation of anyone, but italics satisfy the rule under either reading; the other quoted phrases of the body (in section 6, in section 8 'on A' and 'on B', in section 9 and in section 10) were changed the same way.
  3. Minor, section 6: quotation marks around 'one bond point'. Applied: italic.
  4. Minor, section 6: quotation marks around 'atom at A' and 'atom at B'. Applied: italic.
  5. Minor, section 7: the limitation 'the rest of space was not searched for further critical points of the time dependent density' should be signposted. Rejected: the sentence already states the limitation in plain words, it is unchanged from the text that the earlier record reviewed, and the proposed parenthetical '(axis-only search)' repeats it.
- **What the reviewer could not check:** It cannot open links or run commands, and it checks numbers only against the data in the package. The numbers of this page (the tables of the exact H2+ solution, the extrapolations and the localized states) come from research code and data outside the repository (the page says so in its section 11), so it could confirm only that the realignment changed no number; it recomputed no value and did not run the Lean files.

## Full review (2026-12-12): Wolfram AI gpt-5.4

- **Reader and text:** Wolfram AI, gpt-5.4 (review server), 2026-12-12; readable text sha256 `55528f132ec50167a6acbf4e99a09a65ffac6b09f4aba5e62986fa3dd0a78356`; page source sha256 `525cf6d426b13ce057899d7e1576567c4a712691728a207add8f32393d15275d`. The package held the page text, the glossary text, `DATA-data.json` (reduced copy of the data of the research code), the rules and the register; no sources and no Lean statements (the page makes no Lean claim); no earlier review. It is the first read of the current text: the eight lines changed after the earlier read (seven quotation-mark-to-italic edits and the heading of section 6) are part of the text it read.
- **Verdict as returned:** CHANGES REQUIRED (1 finding, marked blocking). **Re-derived:** sections 2 to 10 (the LCAO formulas, the Laplacian rho_b (2 - 8/R), the unique midpoint critical point, the zero-flux midplane, N = 1/2, the separated equations in prolate spheroidal coordinates, the midpoint curvatures, the Laplacian identity, the asymptotics, the two-state formulas and the limits): correct except the one step of finding 1. **Numbers:** every table of sections 4, 5, 7, 8 and 9 and the Laplacian sign-change separations agree with the data; two prose values (2.3 x 10^-7 in section 4 and 2.5 x 10^-24 in section 11) could not be traced in the summarized data. **Citations:** only the tags (all record); no source inlined. **Not checked:** links, figures, the Holstein-Herring derivation of the gap, bibliographic data.
- **Numbers traced by the author in the full data file** (`build/handoff/q007/data.json`, which the page names as its source): the largest relative difference of a curvature in the two-orbital checks is 2.2739e-7 (`lcao_checks`), which the page prints as 2.3 x 10^-7; the largest difference between the exact formulas and finite differences is 2.4632e-24 (`exact`, `fd_perp`, R = 1), which the page prints as 2.5 x 10^-24.
- **Findings and dispositions:** 1. [blocking] "Hence A - p^2 t^2 changes sign there, which gives 0 < A < p^2": the range of t^2 on the interval is needed. Applied: the sentence now reads "Hence A - p^2 t^2 takes both signs on (-1, 0). There 0 < t^2 < 1, so a positive value requires A > 0 and a negative value requires A < p^2, which gives 0 < A < p^2." (p^2 = -E R^2 / 2 is positive because E < 0, as the page states.) The new numerals are inside MathML, so the numeric tokens of the visible text are unchanged.
- **Focused read** (gpt-5.4, readable text sha256 `48fa4a02678e3898035d2504841f6698bdad9c350b0b80addc88605eb607e49c`; page source sha256 `ad8a17ec8120958aa50576e8049dddd14832030684134d7dda1695d396c6a988`): PASS. Item 1 correct; no rejections; no findings.
- **Author checks:** the guard reports no numeric token removed or added, XML well formed, no exclamation mark, backtick, curly quotation mark or bold `mathvariant`; the regex list of "British" spellings holds "behavior" and "rises", which are American.
- **Status:** passed (the last read of the current text has no blocking finding). Not read by any reader: the source of the Holstein-Herring asymptotics (Damburg and Propin, 1968; record tag).
