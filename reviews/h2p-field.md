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
