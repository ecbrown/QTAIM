# Independent review: `qa-q048-certifying-critical-points`

- **Page:** `site/articles/qa-q048-certifying-critical-points.html`
- **Reviewed HTML SHA-256:** `2b723bea72781a84c3a590f4432dfff812de5143edb0387657c86dd3c6061f5b`
- **Verdict:** **passed** for the article’s local interval example, distinction between local and global claims, and description of the current critical-point APIs.
- **Reviewed:** 2026-12-07

## Mathematical and numerical checks

The manufactured example is correctly identified as one-dimensional and not a molecular density. On $X=[7/5,3/2]$,

\[
 f(x)=x^2-2,\qquad f(X)=[-1/25,1/4],\qquad m=29/20,\qquad
 f(m)=41/400,\qquad f'(m)=29/10,\qquad y=10/29.
\]

The derivative enclosure is $f'(X)=[14/5,3]$, hence $1-yf'(X)=[-1/29,1/29]$. With $X-m=[-1/20,1/20]$, the product enclosure is $[-1/580,1/580]$, and

\[
 m-yf(m)=1641/1160,\qquad
 K(X)=[1639/1160,1643/1160]\subset(1624/1160,1740/1160)=\operatorname{int}X.
\]

The interval derivative also bounds $|g'|\leq1/29<1$ for $g(x)=x-yf(x)$. Thus $g$ maps $X$ into itself and is a contraction; its unique fixed point is the unique zero of $f$ in $X$. Squaring the positive rational endpoints confirms they bracket $\sqrt2$. The stated Hessian enclosure $\rho''(X)=[14/5,3]$ is positive, so the one-dimensional Morse index is zero. The article explicitly requires outward-rounded enclosures for a computer proof and keeps this exact-rational example separate from molecular certification.

The exposition correctly separates (1) Hessian classification of an established nondegenerate point, (2) a validated one-box root proof, and (3) exhaustive coverage. Its discussion correctly identifies unresolved boxes, shared boundaries, nonsmooth nuclear neighborhoods, finite-domain tails, and degeneracy as separate obligations. The Poincaré–Hopf sum is presented as a consistency count of found points, not a completeness proof; omitting oppositely signed pairs can leave it unchanged.

## Current implementation and API scope

The current C implementation agrees with the page’s limitations:

- `src/qtaim_cps.c:180-237` samples the Hessian at 27 stencil points, uses a heuristic `1.25` factor, and sets `local_test_passed`; this is not an interval enclosure. `include/QTAIM.h:124-140` explicitly documents that the field and deprecated `certified` alias prove neither existence, uniqueness, nor completeness.
- `qtaim_refine_and_certify_cp` starts from one seed and applies Newton refinement before that sampled test (`src/qtaim_cps.c:573-609`; `include/QTAIM.h:616-623`).
- `qtaim_search_critical_points` is a sampled multistart search. Its report and header warn that points can be missed and that Euler sum 1 does not establish completeness. `qtaim_find_critical_points` returns the found points/counts and Euler value while dropping most search flags (`src/qtaim_cps.c:625-713`; `include/QTAIM.h:637-752`).
- The newly named `qtaim_search_critical_points_source` callback entry point uses the same sampled search with caller-supplied density, gradient, and Hessian (`src/qtaim_cps.c:444-563`; `include/QTAIM.h:683-714`).
- The WFN/WFX path does not change that limitation: the unified loader accepts classic `.wfn`, Wide-WFN, `.wfx`, and QTAIM-WFX 3.0 into `qtaim_wfn` handles (`include/QTAIM.h:374-400`), and the wavefunction search/refinement APIs consume those handles.

The article makes no claim that the current library implements the interval example or proves global completeness.

## Citation and markup audit

Bibliographic details and the linked publisher pages were checked. Krawczyk’s Springer summary describes interval Newton algorithms that enclose exact roots; Moore’s SIAM abstract states computationally verifiable existence conditions using Krawczyk’s interval Newton method. Rump is correctly tagged `[record]` because the Cambridge page offers an extract rather than a publisher abstract. Milnor and Bader are tagged `[record]`; Kato is also `[record]` because the Wiley page exposes metadata but no abstract. The article does not mark any of these texts `[read]`.

- [Krawczyk, *Computing* 4 (1969), 187–201](https://doi.org/10.1007/BF02234767)
- [Moore, *SIAM Journal on Numerical Analysis* 14(4) (1977), 611–615](https://epubs.siam.org/doi/10.1137/0714040)
- [Rump, *Acta Numerica* 19 (2010), 287–449](https://www.cambridge.org/core/journals/acta-numerica/article/abs/verification-methods-rigorous-results-using-floatingpoint-arithmetic/770FE58E5293985CCAB770AF09C4F3FF)
- [Bader, *Atoms in Molecules: A Quantum Theory* (1990)](https://academic.oup.com/book/53229)
- [Kato, *Communications on Pure and Applied Mathematics* 10(2) (1957), 151–177](https://onlinelibrary.wiley.com/doi/abs/10.1002/cpa.3160100201)
- [Milnor, *Morse Theory*, Annals of Mathematics Studies 51 (1963)](https://old.maa.org/press/maa-reviews/morse-theory)

The article fragment parses under the builder’s `<article-source>…</article-source>` XML wrapper. It has no `mathvariant="bold"`, exclamation marks, raw backticks, or SVG blocks, and the explanatory `[read]` token is confined to `<code>`.

## Realignment (2026-12-11)

- **Page:** `site/articles/qa-q048-certifying-critical-points.html`, sha256 `673f673647200e2a591e9ac93809ce6e7fcf0163d61972927cb4029ff037ed4c`. Before this realignment (commit 56981f8): `2b723bea72781a84c3a590f4432dfff812de5143edb0387657c86dd3c6061f5b`.
- **Verdict:** full review pending: Gemini, after 2026-12-12 20:48 CST. The verdict above holds for the text before the realignment only.
- **Class:** content and framing. The opening was rewritten and framing was added. The page therefore needs a full review and does not qualify for the quick diff check that is reserved for changes of names, terms, spellings or links only.
- **Reviewer:** none yet. The maintainer's decision of 2026-12-11: pages go to Gemini (through `agy`) once its quota returns, after 2026-12-12 20:48 CST, and code goes to Codex after 2026-12-16 10:35 PM CST. Codex, the reviewer first chosen for this page, is unavailable: every `codex exec` run (model gpt-6-astra, ultra reasoning effort) stopped at once with "You've hit your usage limit" and returned no finding. A review package (old page, new page, diff, sources and the review prompt) is prepared in the author's scratch folder so that the review can start at once.
- **What changed:** The lede opens with a neutral question (can a search for the critical points of a density prove that it found every one?). Section 1 names the field as the selector field that the calculation supplies (the electron density for a nonrelativistic state, J0 = psi^dagger psi in the rest frame of the nuclei for Dirac electrons, by the selector postulate), and says what a missed non-nuclear maximum means for the atoms. 'QTAIM' is replaced by 'the analysis' and by 'the Poincare-Hopf count' (linked to the glossary entry). The four kinds of critical point are named before their signatures. Title and footer read AIM.
- **Numbers:** compared token by token with commit 56981f8. Added: the superscript 0 of J0 (one token). Removed: none. No table, SVG, script or style block exists on the page. Everything else, including every value from a computation, is unchanged.
- **Data:** The numbers of the page (a rational example and counts) come from the page's own arithmetic; no data file is involved.
- **Checks made by the author, not an independent review:** the file parses with `xml.etree.ElementTree` inside the builder's wrapper, with no bold `mathvariant`, exclamation mark or backtick; the preview build reports 0 problems; spelling, the word "wall" and the use of "QTAIM" were scanned, and the page was compared with commit 56981f8 for words, digits or punctuation that a lost trailing space of an edit would have joined to the next word or to an inline tag (none found; the matches left are superscripts, file names and the adjacent footer spans that the baseline also has). Claims about the register, the Lean files and the notes were compared with lean/POSTULATES.md, lean/QtaimProofs/SelectorDetermination.lean, lean/QtaimProofs/Bridges.lean and HANDOFF.md Part 11: Selector postulate (E9) and the glossary anchor #poincare-hopf.
- **Not done:** no independent re-derivation of the mathematics, no independent check of the numbers or citations, and no independent check of the writing rules, for the realigned text. The unchanged text keeps the earlier verdict above.
- **Status:** left to the coordinator, who owns site.json. Until a full review passes with the data available, this realigned text has no independent verdict.
