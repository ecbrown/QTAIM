# Independent review: “What Does a Zero-Flux Surface Say About Particle Transport?”

- **Verdict:** passed for the source snapshot below.
- **Reviewed source:** `site/articles/qa-q071-q088-moving-zero-flux.html`
- **SHA-256:** `731c689105cb2448fcb62d1087e7639f6bd513d1b3eff222f239c93f78a9bf46` (11,407 bytes)
- **Date:** 7 December 2026.
- **Scope:** independent derivation of the displayed hydrogenic example and moving-boundary balance; review of the stated spatial/transport distinctions, linked claims, source XML, MathML arities, and local links. No model output is introduced by this page.

## Independent checks

For the normalized hydrogenic state

\[
\psi_{2p,+1}=\frac{r e^{-r/2}\sin\theta}{8\sqrt{\pi}}e^{i\phi},
\]

direct integration gives unit norm. Its density is
\(\rho=r^2e^{-r}\sin^2\theta/(64\pi)\), and in atomic units its Schrödinger number current is
\(\mathbf j=\operatorname{Im}(\psi^*\nabla\psi)=\rho\,\mathbf e_\phi/(r\sin\theta)\). Thus every regular meridional half-plane has
\(\nabla\rho\cdot\mathbf e_\phi=0\), while its current with the stated orientation is

\[
\int_0^\infty\!dr\int_0^\pi\!d\theta\;r\,\mathbf j\cdot\mathbf e_\phi
=\frac{1}{64\pi}\left(\int_0^\infty r^2e^{-r}\,dr\right)
\left(\int_0^\pi\sin\theta\,d\theta\right)
=\frac{1}{16\pi}.
\]

The normalization, density, current orientation, half-plane area element and integrated flux are correct. The compensating currents on the two faces of a wedge are consistent with the stationary continuity equation. The Bohmian velocity is \(\mathbf j/\rho=\mathbf e_\phi/(r\sin\theta)\); away from the nodal axis its integral curves keep \(r,\theta\) fixed and cross a fixed meridional half-plane once per revolution. The stated many-electron marginal caveat is appropriate.

Applying Reynolds transport to \(\partial_t\rho+\nabla\cdot\mathbf j=0\) gives, with outward normal \(\mathbf n\) and boundary velocity \(\mathbf v_S\),
\[
\frac{d}{dt}\int_{\Omega(t)}\rho\,dV
=-\oint_{\partial\Omega(t)}(\mathbf j-\rho\mathbf v_S)\cdot\mathbf n\,dS.
\]
The sign convention and the interpretation as current relative to the boundary are correct. A density-gradient normal condition constrains the instantaneous spatial surface orientation; it does not make this relative current vanish or make a one-electron trajectory tangent to that surface. The distinctions between the spatial selector, spacetime critical points, and an event horizon are correctly stated.

The Dirac-action paragraph is consistent with the scope of the linked reviewed result: static scalar potential in the nuclear frame, its specified component-gradient action representative and variation class, and \(\Gamma_e=J_e^0=\psi^\dagger\psi\). It does not infer a current-flux condition. The spacetime-study link resolves, as does the `component-gradient` fragment in the Dirac-study link.

The fragment parses with `xml.etree.ElementTree`; the checked MathML operator arities are valid; no raw backticks, exclamation marks, `mathvariant="bold"`, or builder-forbidden wall terms occur. Both relative links resolve to existing article sources.

## Review-scope note

The linked `research-spacetime-cp-tests` review record scopes its passed verdict to HTML hash
`40a8757a4726d8761c1529ad029d655fb0c9aaaa6ddc11d93b19f242b009a869` and expressly excludes later section 8 wording and subsequent inertia implementation. This review relies only on its earlier reviewed molecular examples for the sentence pointing readers to that study; it does not extend or renew that study's review. No review status or manifest entry was changed here.

## Realignment (2026-12-11)

- **Page:** `site/articles/qa-q071-q088-moving-zero-flux.html`, sha256 `6bb711ca97fa6f914d62b73e9319fb94abd5b9ecf97c84f8cd2d3d7ad7f10335`. Before this realignment (commit 56981f8): `731c689105cb2448fcb62d1087e7639f6bd513d1b3eff222f239c93f78a9bf46`.
- **Verdict:** full review pending: Gemini, after 2026-12-12 20:48 CST. The verdict above holds for the text before the realignment only.
- **Class:** content and framing. The opening was rewritten and framing was added. The page therefore needs a full review and does not qualify for the quick diff check that is reserved for changes of names, terms, spellings or links only.
- **Reviewer:** none yet. The maintainer's decision of 2026-12-11: pages go to Gemini (through `agy`) once its quota returns, after 2026-12-12 20:48 CST, and code goes to Codex after 2026-12-16 10:35 PM CST. Codex, the reviewer first chosen for this page, is unavailable: every `codex exec` run (model gpt-6-astra, ultra reasoning effort) stopped at once with "You've hit your usage limit" and returned no finding. A review package (old page, new page, diff, sources and the review prompt) is prepared in the author's scratch folder so that the review can start at once.
- **What changed:** The lede opens with a neutral question (is the particle current tangent to a surface on which the density gradient is tangent?). 'QTAIM' is replaced by the theory of atoms in molecules or by 'interatomic surface'. Section 1 (retitled 'The Flux That Is Set to Zero') names the density as the selector field, the interatomic surface as the boundary between two basins, and says why the density-gradient flux vanishes on it. Section 3 says that the moving-boundary balance holds for every moving region, an atom or not, and does not choose the region. Section 4 no longer says that the action 'selects' the pointwise condition: it is the natural boundary condition of one action representative and variation class, every surface made of gradient lines of Gamma_e satisfies it, the first-order Dirac action selects no surface, and the atoms come from the selector postulate and the determination theorem (glossary link).
- **Numbers:** compared token by token with commit 56981f8. Added: the superscript 0 of J0 (one token). Removed: none. No table, SVG, script or style block exists on the page. Everything else, including every value from a computation, is unchanged.
- **Data:** The page is exact algebra for the hydrogenic 2p state; no data file is involved.
- **Checks made by the author, not an independent review:** the file parses with `xml.etree.ElementTree` inside the builder's wrapper, with no bold `mathvariant`, exclamation mark or backtick; the preview build reports 0 problems; spelling, the word "wall" and the use of "QTAIM" were scanned, and the page was compared with commit 56981f8 for words, digits or punctuation that a lost trailing space of an edit would have joined to the next word or to an inline tag (none found; the matches left are superscripts, file names and the adjacent footer spans that the baseline also has). Claims about the register, the Lean files and the notes were compared with lean/POSTULATES.md, lean/QtaimProofs/SelectorDetermination.lean, lean/QtaimProofs/Bridges.lean and HANDOFF.md Part 11: Selector postulate (E9), determination theorem (SelectorDetermination.lean), vanishing of the first-order Dirac density (Bridges.lean), glossary anchor #determination.
- **Not done:** no independent re-derivation of the mathematics, no independent check of the numbers or citations, and no independent check of the writing rules, for the realigned text. The unchanged text keeps the earlier verdict above.
- **Status:** left to the coordinator, who owns site.json. Until a full review passes with the data available, this realigned text has no independent verdict.
