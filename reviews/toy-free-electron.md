# Independent Review: `toy-free-electron` ("The free electron")

- **Page:** `tools/research/web/toy-free-electron.html` (`slug: toy-free-electron`)
- **Computation & Scene:** `tools/research/toys_1d.py`, `build/papers/toys-2026-11-30/scene-free-electron.json`, `agreement-free-electron.json`
- **Reviewed `rfwb` Commit:** `698e6b2` (scene data `ec305e3`)
- **Verdict:** **passed**

## 1. Derivations & Numerical Checks

- Verified uniform plane-wave density ($G - K = 0$ pointwise, zero flux everywhere, no subsystem boundaries) and uniform-field Airy eigenstate $\mathrm{Ai}((2F)^{1/3}(x - E/F))$ whose critical points all lie in the classically allowed region $V - E < 0$ with $\rho'' = 4(V - E)\rho$ verified at all six maxima, plus `agreement-free-electron.json` (`pass: true`).

## 2. Findings & Remediation (`698e6b2`)

- Replaced unverified note with verified citation (`Becke & Edgecombe, J. Chem. Phys. 92, 5397, 1990 [record]`) and neutral opening substitution in `site.json`.

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0 (the calculation; the action and its balance laws; the selector and the atoms; the atomic properties). Content or framing changed: The sentence "Zero flux, the condition that defines Bader's atoms, picks out nothing here" now says that Bader's atoms are the basins of the density's gradient flow, that a uniform density has no gradient and so no basins and no atoms, and that zero flux picks out nothing.

- Edits: 2 entries in the page's `edits` list in `site.json` (0 earlier, 2 new), applied to `tools/research/web/toy-free-electron.html` of the research code (rfwb 5b9c3c4; source sha256 `ae6bc4c716bed9da5f08b860502a6213a3d048729844a24b3ea8e571d14be379`).
- Edits-list sha256 (compact JSON, UTF-8): `94d8b3afdb9744d7e9757cb297a71be0f236c371f8fa22452867684bcde8d6e0`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: full review pending: Gemini, after 2026-12-12 20:48 CST. No reviewer has seen this realignment; no reviewer findings exist yet. The page status is unchanged.
