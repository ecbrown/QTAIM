# Independent Review: `h2p-r` ("H₂⁺ across R: Exponential-Type vs Gaussian Orbitals")

- **Page:** `tools/research/web/h2p-rscan.html` (`slug: h2p-r`)
- **Computation & Scene:** `tools/research/rscan_h2p.py`, `build/papers/rscan-h2p-sto-2026-11-30/scene-r.json`, `build/papers/rscan-h2p-2026-11-30/scene-r.json`
- **Reviewed `rfwb` Commit:** `698e6b2` (scene data `a00334d`)
- **Verdict:** **passed**

## 1. Derivations, Basis Comparison, & Numbers Checked

- Verified exact one-electron variational solutions across internuclear distance $R \in [1.0, 12.0]\text{ bohr}$ in both optimized Slater Exponential-Type Orbitals (`-2` Kato nuclear cusp at each proton) and `aug-cc-pV5Z` Gaussian orbitals (cuspless inward `(3,-3)` attractor offset and Gaussian far-tail behaviour), with and without weak axial electric fields.
- Verified bond-critical-point Laplacian sign crossing $\nabla^2\rho_b = 4(V_b - E)\rho_b = 0$ at $R^* \approx 5.8429\text{ bohr}$, atomic population/dipole closures, and `agreement-r.json` (`pass: true`, `0.0` bohr difference in both bases).

## 2. Findings & Remediation (`698e6b2`)

- Converted upstairs `ℒ_chem^BO` eyebrow notation to downstairs `ℒ_BO` and clarified the page title/card so it serves explicitly as the Exponential-Type vs Gaussian basis comparison across $R$ alongside the 123-point ETO IQA benchmark (`h2p-bo`).

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0. This round changed names, terms and spelling only: American spelling (centre, colour, labelled, neighbour, tunnelling), and "atoms in molecules" (AIM) for "QTAIM" where it named the method, and a plain-prose rewording of one heading or sentence. No claim, number, equation, opening or framing changed.

- Edits: 4 entries in the page's `edits` list in `site.json` (0 earlier, 4 new), applied to `tools/research/web/h2p-rscan.html` of the research code (rfwb 5b9c3c4; source sha256 `deedaf57fefdfd45baf3736e21a2d3e7ebf020deab9f64334052187999b6acc8`).
- Edits-list sha256 (compact JSON, UTF-8): `e4d008753e58642f2fd29b23b87c2411d05b92a3343645e6c6eb00289535fc63`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: quick diff check: fresh Claude Sonnet 5.5 agent, low effort, 2026-12-11, PASS. The checker noted the rewording of one heading ("the lesson of the two bases" to "what the two bases show") for the maintainer's attention.
