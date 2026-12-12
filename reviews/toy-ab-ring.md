# Independent Review: `toy-ab-ring` ("The Aharonov–Bohm flux ring & two-slit toy")

- **Page:** `tools/research/web/toy-ab-ring.html` (`slug: toy-ab-ring`)
- **Computation & Scene:** `tools/research/ab_h2p.py`, `build/papers/ab-h2p-2026-12-01/scene-ab-ring.json`, `agreement-ab-ring.json`
- **Reviewed `rfwb` Commits:** `e4a65ad`, `698e6b2`
- **Verdict:** **passed**

## 1. Derivations & Numerical Gates Checked

- Verified 161-mode Fourier spectral solver against 4-element periodic Chebyshev collocation across four ring regimes (`free`, `single_barrier`, `symmetric_double`, `two_slit`) and 41 flux points $\alpha = \Phi/\Phi_0 \in [-1, +1]$: exact free-ring parabolas $E_m(\alpha) = (m + \alpha)^2/(2a^2)$ and persistent current $J_m(\alpha) = (m + \alpha)/(2\pi a^2)$ to machine precision, Byers–Yang $\Phi_0$-periodicity, gauge-scramble invariance ($\chi(\varphi)/c = 0.73\sin\varphi$), Identity (`I1`) on both zero-flux subsystems and non-zero-flux arcs, canonical phase recovery $\oint(\mathbf{j}/\rho - \mathbf{A}/c)\cdot d\mathbf{l} = 2\pi m$, and `agreement-ab-ring.json` (`pass: true`, `0.0` bohr).

## 2. Findings & Remediation (`698e6b2`)

- Verified all citations (`Aharonov & Bohm 1959 [record]`, `Byers & Yang 1961 [record]`, `Philippidis, Bohm & Kaye 1982 [record]`, `Bader 1989 [abstract], 1990 [read]`, `Keith & Bader 1993 [abstract]`, `Bader & Keith 1993 [abstract]`, `Lazzeretti 2000 [record]`) and clean HTML fragment structure.

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0. This round changed names, terms and spelling only: American spelling (centre, colour, labelled, neighbour, tunnelling), and "atoms in molecules" (AIM) for "QTAIM" where it named the method. No claim, number, equation, opening or framing changed.

- Edits: 1 entry in the page's `edits` list in `site.json` (0 earlier, 1 new), applied to `tools/research/web/toy-ab-ring.html` of the research code (rfwb 5b9c3c4; source sha256 `1cd7404952eeba51f698a90bddea522e3f34acc17f1fae288ee411b72fc8b973`).
- Edits-list sha256 (compact JSON, UTF-8): `594bd4a28c6a4ddbdccfe8885c8d539be6e8a4f3c7f28405e97db0ea33d66815`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: quick diff check: fresh Claude Sonnet 5.5 agent, low effort, 2026-12-11, PASS.
