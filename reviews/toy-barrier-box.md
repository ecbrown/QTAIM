# Independent Review: `toy-barrier-box` ("The barrier box")

- **Page:** `tools/research/web/toy-barrier-box.html` (`slug: toy-barrier-box`)
- **Computation & Scene:** `tools/research/toys_1d.py`, `build/papers/toys-2026-11-30/scene-barrier-box.json`, `agreement-barrier-box.json`
- **Reviewed `rfwb` Commit:** `698e6b2` (scene data `ec305e3`)
- **Verdict:** **passed**

## 1. Derivations & Numerical Checks

- Verified exact piecewise matching & Airy eigenstates plus 70-node Chebyshev spectral-element linear response ($E_0$ agreement to $< 10^{-12}$, $dN_L/dF$, $dx_b/dF$, and $\alpha$ against Richardson finite fields to $10^{-10}$, pointwise $\rho'' = 4(V - E)\rho$ at every critical point), degenerate subsystem birth at $V_0^* = E_0$, and fold catastrophe annihilation at $F^*$, plus `agreement-barrier-box.json` (`pass: true`).

## 2. Findings & Remediation (`698e6b2`)

- Standardized `[read]` citation tag on Bader (1990, §3.2.3 & §4.3.1) and verified neutral question/edit substitutions in `site.json`.

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0. This round changed names, terms and spelling only: American spelling (centre, colour, labelled, neighbour, tunnelling), and "atoms in molecules" (AIM) for "QTAIM" where it named the method, and a plain-prose rewording of one heading or sentence. No claim, number, equation, opening or framing changed.

- Edits: 6 entries in the page's `edits` list in `site.json` (1 earlier, 5 new), applied to `tools/research/web/toy-barrier-box.html` of the research code (rfwb 5b9c3c4; source sha256 `185722f488cce1bd5b426ac78084f951e6ad7689ff85a0502282833768ac524f`).
- Edits-list sha256 (compact JSON, UTF-8): `ec4f1f5b3f696ce3e1f968220e1d3172d7fd738f8d8ad1c7eb35f414176a30e6`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: quick diff check: fresh Claude Sonnet 5.5 agent, low effort, 2026-12-11, PASS.
