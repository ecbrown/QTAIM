# Independent Review: `h2p-field` ("H₂⁺ and HD⁺ in a static electric field")

- **Page:** `tools/research/web/h2p-field.html` (`slug: h2p-field`)
- **Computation & Scene:** `tools/research/field_h2p.py`, `tools/research/bader_picture.py`, `build/papers/field-h2p-sto-2026-11-30/scene.json`, `build/papers/field-h2p-2026-11-30/scene.json`
- **Reviewed `rfwb` Commit:** `698e6b2`
- **Verdict:** **passed**

## 1. Derivations & Numerical Gates Checked

- Re-derived exact first-order zero-flux response laws (`spec/zero-flux-response.md`): bond-point shift $H_b\,\delta\mathbf{r}_b = -\nabla\rho^{(1)}(\mathbf{r}_b)$ (`B1`), bounded interatomic-surface transport ODE $du/dt = H_{nn}u + \partial_n\rho^{(1)}$ (`T1`), and population/polarizability partition $dN_A/dF = \int_{\Omega_A}\rho^{(1)} + \oint_{\partial\Omega_A}\rho_0 u\,dS$ (`P1`, `P2`).
- Verified quadratic $O(F^2)$ convergence of finite-field odd differences `(N(+F) - N(-F))/(2F)` toward analytic first-order response at $R = 2.0\text{ bohr}$, exact agreement with Tsogbayar (2008) / Bishop & Cheung (1978) $\alpha_\parallel = 5.0776490\text{ a.u.}$, and `agreement.json` (`184/184` combinations `0.0` bohr in both ETO and Gaussian bases).

## 2. Findings & Remediation (`698e6b2`)

- Converted all 14 upstairs `BO` occurrences (`ℒ_chem^BO`, `L^{\rm BO}`, `\mathcal{L}^{\rm BO}`) in `h2p-field.html` and `scene.py` `story` to downstairs `BO` (`ℒ_BO`, `L_{\mathrm{BO}}`, `\mathcal{L}_{\mathrm{BO}}`), and added `[read]`/`[abstract]` tags on Bader (1990, 1994).
- Regenerated `field-h2p-2026-11-30/h2p_field.json`, `h2p_classic.json`, and `scene.json` cleanly at `698e6b2` so zero `-dirty` provenance hashes remain in the Gaussian teaching toggle.

2026-12-05, text corrected (draft) in the research source (rfwb fa0640c, branch work/zero-flux-wording): on the
zero-flux atom the page says that the Lagrangian vanishes, so G(Ω) = K(Ω), in place of calling the kinetic energy well
defined. Not independently reviewed; `review.status` was not changed.

2026-12-05, further change (draft) in the research source (rfwb 664abe9, branch work/zero-flux-wording): the section
on the field says that zero flux on every patch is the condition that defines the atoms, now of ρ(F), and that the
atomic action principle then holds for atoms so defined, in place of saying that the principle still selects zero-flux
atoms. Not independently reviewed; `review.status` was not changed.

Reviewed independently on 2026-12-05 (reviews/site-zeroflux2-2026-12-05.md): passed with the changes named there. The
review covers the sentences this text round changed (the citations in them checked against the research code’s
records, not the primary texts), not the page’s other statements, numbers or citations.

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0 (the calculation; the action and its balance laws; the selector and the atoms; the atomic properties). Content or framing changed: The regime table no longer calls the atoms of the relativistic regime "a labelled convention until derived"; it names the selector postulate (J⁰ = ψ†ψ in the nuclear rest frame). The theory section now says that an atom is a basin of ρ (the nonrelativistic limit of the selector), that the action gives balance laws for every region with a surface term in each, that the kinetic surface term is proportional to the net flux and vanishes for an atom, that zero net flux alone does not fix the atoms, and that the atoms of the field regime are the basins of ρ(F). "Bader's atom condition" became "the zero-flux property of each atom".

- Edits: 22 entries in the page's `edits` list in `site.json` (0 earlier, 22 new), applied to `tools/research/web/h2p-field.html` of the research code (rfwb 5b9c3c4; source sha256 `0def0d0799414b53ab6addab384f4919716ae5aab9fb8b1758bb914ab0ecb3f7`).
- Edits-list sha256 (compact JSON, UTF-8): `f8b5f3967a367445f8914d6b947ebe6b54f0065ee33726b560f14dccc6119e25`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: full review pending: Gemini, after 2026-12-12 20:48 CST. No reviewer has seen this realignment; no reviewer findings exist yet. The page status is unchanged.
