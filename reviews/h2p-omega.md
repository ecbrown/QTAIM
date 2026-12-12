# Independent Review: `h2p-omega` ("H₂⁺ and HD⁺ at frequency ω")

- **Page:** `tools/research/web/h2p-omega.html` (`slug: h2p-omega`)
- **Computation & Scene:** `tools/research/omega_h2p.py`, `build/papers/omega-h2p-sto-2026-11-30/scene-omega.json`, `build/papers/omega-h2p-2026-11-30/scene-omega.json`
- **Reviewed `rfwb` Commit:** `698e6b2`
- **Verdict:** **passed**

## 1. Derivations & Numerical Gates Checked

- Re-derived linear frequency-dependent density response $\rho_1(\mathbf{r};\omega) = -2\psi_0\sum_{k\neq 0}\psi_k z_{k0}\Delta E_k/(\Delta E_k^2 - \omega^2)$, dynamic polarizability $\alpha(\omega)$ (verified two ways: sum over states vs $-\int z\,\rho_1\,d^3\mathbf{r}$ to machine precision), analytic moving-surface displacement $u_1(s;\omega)$, and quarter-cycle phase-shifted boundary current $dN_L/dt = -\omega F(dN_L/dF)\sin(\omega t)$ across 16 frequencies up to $0.98\,\Delta E_{gu}$.
- Verified $\omega = 0$ null control against `h2p-field` and `agreement-omega.json` (`32/32` combinations `0.0` bohr in both ETO and Gaussian bases).

## 2. Findings & Remediation (`698e6b2`)

- Converted upstairs `BO` to downstairs `ℒ_BO` in `h2p-omega.html` and `scene.py`, added full journal citations with `[read]`/`[abstract]` tags in `#prior` (`Laidig & Bader 1990`, `Bader et al. 1992`, `Ángyán et al. 1994`, `Hättig et al. 1996`, `Cioslowski & Stefanov 1996`, `Keith 2007`, `in het Panhuis et al. 2001`, `Bader 1989`), and regenerated the Gaussian scene cleanly at `698e6b2` with zero `-dirty` provenance.

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0 (the calculation; the action and its balance laws; the selector and the atoms; the atomic properties). Content or framing changed: The sentence on Bader's work in external fields no longer says that "the zero-flux condition defines atoms"; it says that atoms bounded by zero-flux surfaces of ρ obey the atomic action principle in external fields. "as a lesson" became "for comparison".

- Edits: 4 entries in the page's `edits` list in `site.json` (0 earlier, 4 new), applied to `tools/research/web/h2p-omega.html` of the research code (rfwb 5b9c3c4; source sha256 `e2f565ad393e4ff4ac472d6335ad62a14116dca5c0b34e5f372cb7d7773c0c15`).
- Edits-list sha256 (compact JSON, UTF-8): `e44bd8b6d2accf60090ef696448c1892bc0ceb5bbf0eab2510eacef917bcbc7e`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: full review pending: Gemini, after 2026-12-12 20:48 CST. No reviewer has seen this realignment; no reviewer findings exist yet. The page status is unchanged.
