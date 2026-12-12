# Independent Review: `h2p-ab` ("H₂⁺ and HD⁺ in a magnetic field and an Aharonov–Bohm flux")

- **Page:** `tools/research/web/h2p-ab.html` (`slug: h2p-ab`)
- **Computation & Scene:** `tools/research/ab_h2p.py`, `tools/research/_ab_h2p_fast.c`, `build/papers/ab-h2p-2026-12-01/scene-ab.json`, `gates.json`, `agreement-ab.json`
- **Reviewed `rfwb` Commits:** Solver & audit fixes `e4a65ad`, `698e6b2`
- **Verdict:** **passed**

## 1. Derivations & Numerical Gates Checked

- Re-derived minimal-coupling Pauli–Schrödinger Lagrangian $\mathcal{L}_{\mathrm{BO},\mathbf{B}}$ in Gaussian atomic units ($\pi = -i\nabla + \mathbf{A}/c$), exact London GIAO gauge-origin invariance, Identity (`I1`) $G[\mathbf{A}](\Omega) - K[\mathbf{A}](\Omega) = \tfrac{1}{4}\oint_{\partial\Omega}\nabla\rho\cdot\mathbf{n}\,dS$ (`Gate 1`, verified on both zero-flux basins and displaced non-zero-flux cuts $z < 0.70\text{ bohr}$), Bader–Keith basin + interatomic-surface current-flux magnetizability (`Gate 2`), and Byers–Yang $\Phi_0$-periodicity with topological bond-point splitting at half-flux $\Phi = \tfrac{1}{2}\Phi_0$ (`Gate 3`).
- Verified `Gate 0` 1s hydrogen London diamagnetism $c^2\chi_{1s} = -\tfrac{1}{2}$ against `PySCF libcint` and `agreement-ab.json` (`pass: true`, `0.0` bohr difference).

## 2. Findings & Remediation (`698e6b2`)

- Converted upstairs `\mathcal{L}^{\mathrm{BO},\mathbf{B}}`, `V^{\mathrm{BO}}`, and `ℒ_chem^BO` to downstairs `\mathcal{L}_{\mathrm{BO},\mathbf{B}}`, `V_{\mathrm{BO}}`, and `ℒ_BO`, and updated neighbour links to `../toy-ab-ring/`, `../h2p-field/`, `../h2p-tunnelling/`, and `../h2p-sta/`.

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0. This round changed names, terms and spelling only: American spelling (centre, colour, labelled, neighbour, tunnelling), and "atoms in molecules" (AIM) for "QTAIM" where it named the method. No claim, number, equation, opening or framing changed.

- Edits: 9 entries in the page's `edits` list in `site.json` (0 earlier, 9 new), applied to `tools/research/web/h2p-ab.html` of the research code (rfwb 5b9c3c4; source sha256 `ead51fb044ec40bb4d593e6c157c81e59537ec289fe5872517d2414e982412c7`).
- Edits-list sha256 (compact JSON, UTF-8): `244b23240ddbb95f6fc88962bad4975a0d09fc4ca8e5fa481b2044938586e33a`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: quick diff check: fresh Claude Sonnet 5.5 agent, low effort, 2026-12-11, PASS. A first run failed only on a spelling that comes from the scene data, which the check was told not to count; with that criterion stated the check passed.
