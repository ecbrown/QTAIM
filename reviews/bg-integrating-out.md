# Independent Review: `bg-integrating-out` ("How is a variable removed by integration, and what survives?")

- **Reviewer:** an AI reviewer agent (Claude) that did not write the page. This is not a human peer review.
- **Date:** 2026-12-04
- **Page:** `site/articles/bg-integrating-out.html` (untracked at first review), sha256 at first review `f0c012e43e6a984db5bb99996eb9069ed1ffa62c20ab648fbf9efade30241353`
- **Repository HEAD:** `dc00ecd`; **rfwb commit consulted:** `6af3420`; **library:** `build/libqtaim.so.1.5.0`
- **Verdict:** **passed** (after the re-review of the edited page, sha256 `ecf94f7b190031d57136890b1e3cdee6e1a4f3df536ab60ce53f9d4c5a44f62a`; see the last section)

## Derivations re-derived

Square roots and fractions were checked on a re-rendering of the raw MathML that keeps `msqrt` and `mfrac`.

- Fubini triangle example (both orders 1/8); marginal of x+y (mean 7/12); the two distributions with equal marginals: correct.
- rho as N times a marginal; closed-shell and same-spin examples; pair density normalization N(N-1) and its sum rule: correct.
- Box pair: S_ab = 4/(3 pi), P2 = 1/4 - 16/(9 pi^2), P(neither) = P2, variance 2 P2: correct.
- Gaussian integrating-out and equality with stationary elimination of the exponent: correct.
- Elimination of phi: Poisson equation and value -(1/2) double integral: correct.
- L(Omega) = K - G = -(1/4) surface integral of grad rho . n = 0 on a zero-flux surface: correct as a sufficient condition. The sentence introducing it is not correct (required change 1).
- Exercises 1-4: correct.

## Numbers

- Recomputed independently: P2 = 0.069873, variance 0.13975; Gaussian marginal 1.3958305929; formaldehyde SCF energy -113.916561 (PySCF), marginal minimum on the C-O axis z = -0.48114, bond critical point z = -0.39716.
- Checked against `build/handoff/bg3/p1.json` (data check, not independent validation): critical-point counts 4/3/0/0, both marginal integrals, the whole N, G, L table, both sum-rule residuals, the density comparison 9.4e-15. The formaldehyde basin integrals were not recomputed independently.

## Citations

Bibliographic data checked against Crossref (title, volume, pages, year): McWeeny, Rev. Mod. Phys. 32, 335 (1960); Feynman, Phys. Rev. 80, 440 (1950). The contents of the cited works were not read, which the `[record]` tag reflects; attributions of content to them are not verified by this review. The Bader book was not checked against a primary copy.

rfwb `spec/` (commit `6af3420`): McWeeny appears as `[record]`; no Feynman 1950 entry was found by a search for the year or volume and page. The meaning of the `[record]` tag is inferred from site usage.

## Markup and guardrails

- The article fragment parses under `xml.etree.ElementTree` inside one wrapper element; each `<math>` and `<svg>` block also parses alone.
- No `!` in visible text, no raw backticks, no `mathvariant="bold"`, no scripts; SVG colours are `#rrggbb` or `none`.
- The opening is a neutral question; no chat or private links. Relative links point to existing or co-submitted slugs.
- Not done: no site build (it removes and rewrites `preview/`), and no visual rendering check of the figures.

## Required changes

1. **Section 8, zero flux is not singled out by L(Omega) = 0.** The companion variations page exhibits flat planes in LiH with zero net L and nonzero local flux. Replace
   "What singles out the zero-flux atom, [math: grad rho . n = 0] on its surface, is its energy bookkeeping."
   (the text before and after the inline math) with
   "The zero-flux atom, [same math] on its surface, has a property that an arbitrary region lacks: its two kinetic energies agree. (This is necessary for such an atom but does not by itself identify one: other special surfaces can have zero net flux by cancellation.)"

## Recommended, not required

- Section 1: "For a function continuous on a closed bounded region, or absolutely integrable" (continuity alone does not suffice on an unbounded domain).
- Section 8, density check: say the relative difference uses a floor of 1e-3 on the reference density.

## Re-review of the edits (2026-12-04, same AI reviewer agent)

Scope: only the differences between `build/handoff/bg3/bg-integrating-out.before.html` and the edited page (sha256 `ecf94f7b190031d57136890b1e3cdee6e1a4f3df536ab60ce53f9d4c5a44f62a`). The sections above describe the first-review text. The edited fragment parses under `xml.etree.ElementTree` in a wrapper, with no `mathvariant="bold"` and no backticks. Numbers were not recomputed; no computed value changed.

- Required change 1 is applied and correct: equality of the two kinetic energies is now stated as necessary, not as identifying the atom.
- Recommended changes applied and correct: the Fubini hypothesis, and the definition of the relative density difference (matches the author's script).

**Verdict: passed.**

## Realignment (2026-12-11)

- **Status:** full review by the Wolfram AI done on 2026-12-11 (section "Full review (2026-12-11)" below).
- **Page after the realignment:** `site/articles/bg-integrating-out.html`, sha256 `0d0a2e8a42921e58e8f4d29b285263fc4b41592502b670eaf3a78f046b44f01b`.
- **Class:** content and framing (title; lede; section 8 rewritten).
- **What changed:** Title: "the Zero-Flux Atom" became "the Atomic Population". Lede: two sentences added (a calculation supplies the electron density by integrating out variables; the population of an atom is the same integral restricted to the basin the selector field determines). Section 8 retitled "The population of an atom" and rewritten: the atom is the basin the selector field determines; a basin of rho has grad rho . n = 0 on its surface because gradient paths do not cross its boundary, and its two kinetic energies agree; a vanishing net flux is necessary for an atom but does not identify one, and the selector, not the flux, determines the atom; the action gives balance laws for every region and does not choose the region (the variational argument for the surface is no longer claimed); the closure is named and linked. No equation or number changed. Footer: AIM.
- **Self-checks:** The preview build reports 0 problems. A guard script compared the page with its earlier text: svg, script and style blocks and every math block are identical except as listed under What changed; no number was removed or added; the page parses as XML; there is no exclamation mark, backtick, bold MathML attribute or quotation mark in the visible text; spelling is American; every ../slug/ link resolves to a page registered in site.json and every glossary anchor exists. These checks are the realigning agent's own and are not an independent review.
- **Codex findings received:** none.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 1. **Final verdict:** PASS (no blocking finding; no finding at all).
- **Page read by the final round:** `site/articles/bg-integrating-out.html`, sha256 `0d0a2e8a42921e58e8f4d29b285263fc4b41592502b670eaf3a78f046b44f01b`.
- **What the reviewer saw:** a text rendering of the page with the mathematics as LaTeX, the text diff against the earlier page, this record, the glossary with its anchor ids, a script-resolved list of the page's links, the register of postulates and the rules, the Lean statements where the page cites them, and slim computed data. It saw no HTML, figures or links.
- **What it could not check:** links (resolved by a script instead), figures, numbers that have no data in the package, books such as Bader (1990), and anything that needs running a command. It is a different model family from the other reviewers and is not infallible; every finding below was judged by the realigning agent.
- **Findings and dispositions:**
  - Round 1: No findings. The reviewer reported re-deriving sections 1 to 7 (Fubini and the triangle example, marginals and the expectation identity, the electron density as a marginal with the closed-shell and same-spin examples, the pair density and its sum rule, Gaussian integrating-out, the effective potential, and the elimination of the potential in the electrostatic Lagrangian) and the equations of section 8 (the atomic population, and L(Omega) = K - G = -(1/4) integral of the Laplacian of rho = -(1/4) surface integral of grad rho . n), found the section 8 statements about the selector, the determination, the action and the atomic population consistent with the register and the glossary, and traced the numbers of sections 5 and 8 to the data. Nothing to apply. The reviewer could not check include/QTAIM.h (the library description), which was not in its package, and could not recompute the basin integrals. The realignment changed no equation or number on this page, so no Gemini recheck is requested.
