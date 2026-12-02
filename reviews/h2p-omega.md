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
