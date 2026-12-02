# Independent Review: `h2p-laser` ("A laser that chooses the atom")

- **Page:** `tools/research/web/h2p-localize.html` (`slug: h2p-laser`)
- **Computation & Scene:** `tools/research/localize_h2p.py`, `build/papers/localize-h2p-sto-2026-11-30/scene-localize.json`, `agreement-localize.json`
- **Reviewed `rfwb` Commit:** `698e6b2`
- **Verdict:** **passed**

## 1. Derivations & Numerical Checks

- Re-derived coupled two-state ($\sigma_g, \sigma_u$) nuclear wavepacket Schrödinger dynamics on $R \in [0.6, 30.0]\text{ bohr}$, Bader left-basin projector $\hat{N}_L$ with off-diagonal coherence kernel $-q^{\mathrm{tr}}(R)$, Pontryagin costate gradient $\delta P_L/\delta F_{\mathrm{IR}}(t) = 2\,\mathrm{Im}\langle\chi(t)|\partial\hat{H}/\partial F|\psi(t)\rangle$ (verified against central finite differences to 6 digits), fixed-fluence sphere projection with peak cap $|F_{\mathrm{IR}}| \le 0.05\text{ a.u.}$, and equal-fluence ablation proving steering acts through $-R\,q^{\mathrm{tr}}(R)$ rather than intra-atomic dipoles (`agreement-localize.json` `pass: true`, `0.0` bohr).

## 2. Findings & Remediation (`698e6b2`)

- Stripped duplicate `<meta>` tags in `h2p-localize.html`, replaced unverified placeholders with verified citations (`Kling et al., Science 312, 246, 2006 [abstract]`, `Kosloff et al., Chem. Phys. 139, 201, 1989 [record]`, `Rabitz et al., Science 288, 824, 2000 [record]`, `Serban, Werschnik & Gross, Phys. Rev. A 71, 053810, 2005 [read]`), cleaned `#footer` worker count text, and rebuilt `scene-localize.json` cleanly at `698e6b2` without `(Eric: a fluence sweep)` or `6e28657-dirty`.
