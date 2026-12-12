# Independent Review: `h2p-vibration` ("H₂⁺, HD⁺ and D₂⁺ vibrating")

- **Page:** `tools/research/web/h2p-vib.html` (`slug: h2p-vibration`)
- **Computation & Scene:** `tools/research/vib_h2p.py`, `build/papers/vib-h2p-sto-2026-11-30/scene-vib.json`, `agreement-vib.json`
- **Reviewed `rfwb` Commit:** `698e6b2` (scene data `e299d04`)
- **Verdict:** **passed**

## 1. Derivations & Numerical Checks

- Verified sinc discrete-variable representation (`DVR`) rovibrational eigenstates ($v = 0..10$, $J = 0, 10$) across $\mathrm{H_2^+}$, $\mathrm{HD^+}$, and $\mathrm{D_2^+}$ on the multi-start Slater potential curve $E(R)$, checking inner-wall grid convergence ($R_{\min} = 0.5\text{ bohr}$, cross-checked against exact Laguerre Morse levels on `toy-morse`), anharmonic zero-point width ratios $\Delta R(\mathrm{H_2^+})/\Delta R(\mathrm{D_2^+})$, rovibrationally averaged QTAIM bond properties $\langle\rho_b\rangle$, $\langle\nabla^2\rho_b\rangle$, $\langle dN/dF\rangle$, and `agreement-vib.json` (`pass: true`, `0.0` bohr).

## 2. Findings & Remediation (`698e6b2`)

- Updated `#prior` to cite `Gharabaghi & Shahbazian (J. Chem. Phys. 146, 154106, 2017 [abstract])` and `Goli & Shahbazian (2011–2013 [secondhand]; Shahbazian 2024 [read], 2026 [read])`, replaced external artifact URLs with `../toy-morse/` and `../h2p-nonbo/`, and stripped personal references cleanly.

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0. This round changed names, terms and spelling only: American spelling (centre, colour, labelled, neighbour, tunnelling), and "atoms in molecules" (AIM) for "QTAIM" where it named the method. No claim, number, equation, opening or framing changed.

- Edits: 4 entries in the page's `edits` list in `site.json` (1 earlier, 3 new), applied to `tools/research/web/h2p-vib.html` of the research code (rfwb 5b9c3c4; source sha256 `c9da0f7e7083e8c8c24fc54b33089fcaa0e3d234af7f9975a5332651a5f577c1`).
- Edits-list sha256 (compact JSON, UTF-8): `b207cb132a539f4a88be2745c2420633bf82171b2c6be801570b5bf93c232576`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: quick diff check: fresh Claude Sonnet 5.5 agent, low effort, 2026-12-11, PASS.
