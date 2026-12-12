# Independent Review: `h2p-transition` ("The excitation, atom by atom")

- **Page:** `tools/research/web/h2p-transition.html` (`slug: h2p-transition`)
- **Computation & Scene:** `tools/research/transition_h2p.py`, `build/papers/transition-h2p-sto-2026-11-30/scene-transition.json`, `agreement-transition.json`
- **Reviewed `rfwb` Commit:** `698e6b2` (scene data `02ed6df`)
- **Verdict:** **passed**

## 1. Derivations & Numerical Checks

- Re-derived exact QTAIM partition of the $1s\sigma_g \to 2p\sigma_u$ transition dipole moment $\mu_{gu} = -\int z\,\psi_g\psi_u\,d^3\mathbf{r} = R\,q_{\mathrm{right}}^{\mathrm{tr}} + \mu_{\mathrm{left}}^{\mathrm{tr}} + \mu_{\mathrm{right}}^{\mathrm{tr}}$ in the union Slater basis across 19 internuclear distances $R \in [1.0, 12.0]\text{ bohr}$, verifying orthogonality $\int\psi_g\psi_u = 0$, midplane nodal $\rho_u = 0$ (antibonding excited state without a bond path), sign crossover of intra-atomic transition dipoles, Mulliken charge-resonance limit $q^{\mathrm{tr}} \to \tfrac{1}{2}$, and `agreement-transition.json` (`pass: true`, `0.0` bohr).

## 2. Findings & Remediation (`698e6b2`)

- Converted upstairs `BO` to downstairs `ℒ_BO` and updated `#prior` to cite `Bader, Bayles & Heard (J. Chem. Phys. 112, 10095, 2000 [abstract])`, `Vargas-Rodríguez et al. (J. Phys. Chem. A 130, 5367, 2026 [abstract])`, `Laidig & Bader (1990 [abstract])`, and `Mulliken (J. Chem. Phys. 7, 20, 1939 [record])`, with clean relative link `../h2p-omega/`.

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0. This round changed names, terms and spelling only: American spelling (centre, colour, labelled, neighbour, tunnelling), and "atoms in molecules" (AIM) for "QTAIM" where it named the method. No claim, number, equation, opening or framing changed.

- Edits: 4 entries in the page's `edits` list in `site.json` (0 earlier, 4 new), applied to `tools/research/web/h2p-transition.html` of the research code (rfwb 5b9c3c4; source sha256 `9fb8b01f0f4f43f6434f3ebf041748a406f7c1793a7c52bbc4e78f4a9cdf5b57`).
- Edits-list sha256 (compact JSON, UTF-8): `9d613955dde820d1703514bb26bd88f05d1da3c278a180fc19befbdddbf47b65`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: quick diff check: fresh Claude Sonnet 5.5 agent, low effort, 2026-12-11, PASS.
