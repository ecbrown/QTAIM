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
- Review: full review by the Wolfram AI (below). The page status is unchanged.

### Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

Rounds: 1. Final verdict: PASS (round 1), no blocking finding; DATA: all data available. The final round read `PAGE-new-built.html` (the page as built from the research source with the edits above), sha256 `8190361ab90c1b77df485091766e98ce3a1fb27fbab80e0bbea31c3f6099df3a`, and `PAGE-TEXT-new.txt` (its visible text after the scripts ran), sha256 `c1ffec3828397b24afb5008332c04b221a9dd6a0eabd980f943368ee761de917`. The page was not edited after the review. The package inlined the page, the diffs, the data digest (the scene files are too large to inline), the number map, the glossary, the postulates and the project's derivation notes. The two numbers the earlier review left without a trace are checked here: "about 30 cm⁻¹" is the 1s binding-energy difference of D and H, ½(μD − μH) = 1.359755×10⁻⁴ hartree = 29.84 cm⁻¹ with the CODATA 2018 masses (the formula and masses the tunneling page displays); the reviewer could not check it from the scene data, and the page prints only "about 30 cm⁻¹".

Findings and dispositions:
1. Round 1, minor: the identity ℒBO = Eρ − ½|∇ψ|² − Vρ = −¼∇²ρ on shell needs a real or zero-current state. Rejected, because the identity needs neither: −½ψ*∇²ψ = (E − V)ρ is real for any stationary state, so ψ*∇²ψ = ½∇²ρ − |∇ψ|² and the sum is −¼∇²ρ for real and complex states alike (a plane wave e^{ikx} gives 0 = 0). The reviewer's intermediate step ψ*∇ψ = ½∇ρ is not needed. The text is unchanged. (The other identity on the page, "∇²ρ = 4(V − E)ρ at any critical point" for one electron in a stationary state, does need a real state and ρ > 0, and the page states it without them, as several other pages do. The reviewer did not raise it here. It is reported to the coordinator, who can choose one wording for all the pages; h2p-tunnelling, where the reviewer called the same statement blocking, now has the hypotheses.)
2. Round 1, minor: "The kinetic surface term is proportional to the net flux" is imprecise; the reviewer proposes "exactly −¼ times". Rejected: the coefficient of the surface term depends on the variation, and the page states the exact coefficient only for L(Ω) = −¼∮∇ρ·n dS, in atomic units for one electron. "Proportional" is correct for both.
3. Round 1, minor: the citation "Phys. Rev. B 49, 13348, 1994 [abstract]" cannot be verified from the package. No change; the reviewer itself would leave the page as it is.
4. Round 1, minor: make the chain basin → zero flux → L(Ω) = 0 → G(Ω) = K(Ω) explicit in one sentence. Rejected: the sentence states the chain in that order, and the identity L(Ω) = −¼ × (net flux) is displayed just before it.

What the reviewer could not check: The page's two scene files (too large to inline; the digest and the number map carry the values); the cited papers (Phys. Rev. B 49, 13348, 1994, and the others), which the reviewer cannot look up; and the running page. The reviewer re-derived the sign and the factor ¼ of L(Ω) = −¼∮∇ρ·n dS in atomic units, and matched the first-order numbers (dN/dF = 3.873 split into 2.023 + 1.850, the bond-point shift 3.653 per unit field, α∥ = 5.0776, |L(Ω)| ≤ 2.2×10⁻¹⁴, closure within 2.2×10⁻¹⁶) to the data.

Gemini recheck: after 2026-12-12 20:48 CST. The realignment changed mathematical statements in words and one relation: a regime-table cell now gives the zero-flux relation ∇J⁰·n = 0 with J⁰ = ψ†ψ in the nuclear rest frame (the selector postulate); the theory section says that an atom is a basin of ρ, that the kinetic surface term is proportional to the net flux and vanishes for an atom, and that zero net flux alone does not fix the atoms (the determination theorem; the periodic-model counterexample). No equation was added. Please recheck these statements.
