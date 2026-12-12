# Independent Review: `toy-double-delta` ("The double delta")

- **Page:** `tools/research/web/toy-double-delta.html` (`slug: toy-double-delta`)
- **Computation & Scene:** `tools/research/toys_1d.py`, `build/papers/toys-2026-11-30/scene-double-delta.json`, `agreement-double-delta.json`
- **Reviewed `rfwb` Commit:** `698e6b2` (scene data `ec305e3`)
- **Verdict:** **passed**

## 1. Derivations & Numerical Checks

- Verified closed-form Lambert-$W$ / transcendental $\sigma_g$ and $\sigma_u$ eigenstates of the 1D two-centre Dirac-delta model, exact Kato cusp $(\rho' / \rho)_{\pm} = \mp 2Z$, orthogonality $\int\psi_g\psi_u\,dx = 0$, transition-moment partition $\mu_{gu} = R\,q^{\mathrm{tr}} + 2\mu_{\mathrm{intra}}^{\mathrm{tr}}$ across $R$ up to the continuum threshold $R = 1/Z$, and `agreement-double-delta.json` (`pass: true`).

## 2. Findings & Remediation (`698e6b2`)

- Added verified citations (`Frost, J. Chem. Phys. 25, 1150, 1956 [record]`, `Mulliken, J. Chem. Phys. 7, 20, 1939 [record]`, `Bader, Bayles & Heard, J. Chem. Phys. 112, 10095, 2000 [abstract]`) and relative link `../h2p-transition/`.

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0. This round changed names, terms and spelling only: American spelling (centre, colour, labelled, neighbour, tunnelling), and "atoms in molecules" (AIM) for "QTAIM" where it named the method. No claim, number, equation, opening or framing changed.

- Edits: 2 entries in the page's `edits` list in `site.json` (0 earlier, 2 new), applied to `tools/research/web/toy-double-delta.html` of the research code (rfwb 5b9c3c4; source sha256 `c342fdc6dde9ff2b00273380b37b130431da2c0e976c73833380d5fa02e12b1d`).
- Edits-list sha256 (compact JSON, UTF-8): `59caf5cc1535968c10fba58010b959575492f926c1c8ab2875ffadf53531b87e`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: quick diff check: fresh Claude Sonnet 5.5 agent, low effort, 2026-12-11, PASS.
