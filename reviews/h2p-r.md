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

## Full review (2026-12-12): Wolfram AI gpt-5.4

- **Reader and text:** Wolfram AI, gpt-5.4 (review server), 2026-12-12; readable text of the page as the browser shows it on load, sha256 `f40b1e4ea62394f7f14be95e36eda1af683516e83f687bb694f557df73f5cacd`. Research source sha256 `deedaf57fefdfd45baf3736e21a2d3e7ebf020deab9f64334052187999b6acc8`; edits list now 5 entries (was 4), sha256 (compact JSON, UTF-8) `625a5e9bdfcbe2621b2bc3d0436c2cbaeedca16409ea7cd09cbae99ba4d8f287`. The package held the page as a browser shows it on load (readable text, scripts run), the reduced scene, gate and agreement data, the rules (AGENTS.md "What QTAIM is", "Writing", "The site", the proof-status rule), the register of postulates and the spec of the research code that the page cites (an excerpt); no earlier review.
- **Verdict as returned:** CHANGES REQUIRED (2 findings, both marked blocking). **Re-derived:** the identity for a one-electron stationary state and the symmetry statements. **Numbers:** R*, the range of R, the field values, the contour levels, N of the left atom at R = 1 and the uncovered-point counts were in the package and agree; the default-state bond-point values (V_b, rho_b, the Laplacian) were not, and the reader said so. They rest on the earlier record (agreement-r.json: pass, 0.0 bohr difference in both bases), and no number of the page changed. **Citations:** no bibliographic entries on the page; "Bader 1990, Table A2" could not be checked. **Not checked:** figures, run-time behavior, the script rstar_h2p.py.
- **Findings and dispositions:**
  1. [blocking] "For one electron grad^2(rho) = 4(V - E) rho at any critical point" lacks its hypotheses. Applied (the correction ruled at the site merge): "in a real stationary state ... at any critical point where rho > 0". The reader's remark that grad(rho) = 0 does not imply grad(psi) = 0 holds only at nodes, which the hypothesis excludes.
  2. [blocking] the opening question is rhetorical. Rejected: it is the neutral opening question.
- **Focused read** (gpt-5.4, same day, on the changes and the rejections; readable text sha256 `1d8b913094bb3d088e4b4d1b955f4d9a1b135e2af66d3c7fea694bec307c7c98`): PASS; item 1 correct, the rejection confirmed; one non-blocking remark that the bond-point numbers (V_b, rho_b, laplacian) are not in the reduced data and could not be traced.
- **Status:** passed.
