# Independent Review: `toy-morse` ("The Morse oscillator")

- **Page:** `tools/research/web/toy-morse.html` (`slug: toy-morse`)
- **Computation & Scene:** `tools/research/toys_1d.py`, `build/papers/toys-2026-11-30/scene-morse.json`, `agreement-morse.json`
- **Reviewed `rfwb` Commit:** `698e6b2` (scene data `ec305e3`)
- **Verdict:** **passed**

## 1. Derivations & Numerical Checks

- Verified closed-form associated-Laguerre Morse eigenvalues $E_v = -D_e + \omega_e(v + \tfrac{1}{2}) - \omega_e x_e(v + \tfrac{1}{2})^2$ and expectation values $\langle R\rangle_v$ across $\mathrm{H_2^+}$, $\mathrm{HD^+}$, and $\mathrm{D_2^+}$ against Colbert–Miller sinc `DVR` (`vib_h2p.dvr_states` on $R \in [0.5, 12.0]\text{ bohr}$, agreeing to $< 10^{-11}\text{ Ha}$), documenting the inner-wall truncation artifact when $R_{\min} = 0.9\text{ bohr}$, plus `agreement-morse.json` (`pass: true`).

## 2. Findings & Remediation (`698e6b2`)

- Replaced unverified placeholders with verified citations (`Morse, Phys. Rev. 34, 57, 1929 [record]`, `Colbert & Miller, J. Chem. Phys. 96, 1982, 1992 [record]`, `Gharabaghi & Shahbazian 2017 [abstract]`, `Goli & Shahbazian 2011–2013 [secondhand]`, `Shahbazian 2024 [read], 2026 [read]`) and relative link `../h2p-nonbo/`.

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0. This round changed names, terms and spelling only: American spelling (centre, colour, labelled, neighbour, tunnelling), and "atoms in molecules" (AIM) for "QTAIM" where it named the method. No claim, number, equation, opening or framing changed.

- Edits: 1 entry in the page's `edits` list in `site.json` (0 earlier, 1 new), applied to `tools/research/web/toy-morse.html` of the research code (rfwb 5b9c3c4; source sha256 `c336a0a17bc63472ca3e742f6ccc91f0f43f836a12bc924681a98a8dfd13f033`).
- Edits-list sha256 (compact JSON, UTF-8): `d9c64ca8cda3b63d87f334a02441d12b183ecf5fd577add68a2c493ccf63078e`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: quick diff check: fresh Claude Sonnet 5.5 agent, low effort, 2026-12-11, PASS.
