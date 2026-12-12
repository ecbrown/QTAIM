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

## Full review (2026-12-12): Wolfram AI gpt-5.4

- **Reader and text:** Wolfram AI, gpt-5.4 (review server), 2026-12-12; readable text of the page as the browser shows it on load, sha256 `1b6c3917ded51112f26c85d1610c3d546ae6cb07d802277da0d7e1d927262620`. Research source sha256 `185722f488cce1bd5b426ac78084f951e6ad7689ff85a0502282833768ac524f`; edits list now 7 entries (was 6), sha256 (compact JSON, UTF-8) `44d3429359d505037533c3dfd2f60fd82e35440fc2ee7579967740ee59cdd36f`. The package held the page as a browser shows it on load (readable text, scripts run), the reduced scene, gate and agreement data, the rules (AGENTS.md "What QTAIM is", "Writing", "The site", the proof-status rule), the register of postulates; no earlier review.
- **Verdict as returned:** CHANGES REQUIRED (2 findings, both marked blocking). **Re-derived:** the stationary equation, rho'' = 4(V + Fx - E) rho at a critical point of a real nodeless ground state, the classical-forbidden condition for a minimum, the threshold V0* = pi^2/[2(L - w)^2], the first-order boundary shift and population derivative. **Numbers:** every number printed for the default state traced to the scene data (V0*, F*, dN_left/dF and its two terms, dx_b/dF, the check table, the charge-transfer split). **Citations:** "Bader (1990, 3.2.3 and 4.3.1) [read]" could not be checked. **Not checked:** figures, run-time behavior, Airy and spectral-element code, the cited literature.
- **Findings and dispositions:**
  1. [blocking] heading "Subsystems Born, and Removed by a Field" is clever. Rejected: "born" is the term the page uses for the appearance of a subsystem at a critical value.
  2. [blocking] heading "Dials | Born at V0*, Removed at F*" is clever. Rejected: the same term.
  3. Applied (the correction ruled at the site merge): "A minimum of rho" became "A nondegenerate minimum of rho (rho'' > 0)", the hypothesis under which it can sit only where V + Fx > E.
- **Focused read** (gpt-5.4, same day, on the changes and the rejections; readable text sha256 `c6941eeb830033c41d6a860d83d7a9c39a8f9df0fea6bd2a080b8b80bf68c7a2`): CHANGES REQUIRED as a line; item 1 correct; the two headings are repeated as findings marked non-blocking (proposed: "The barrier box: subsystems at V0* and F*", "Controls and plots for V0* and F*").
- **Status:** passed (the last read has no blocking finding; the two heading findings are non-blocking and left to the maintainer).
