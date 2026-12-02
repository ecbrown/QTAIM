# Independent Review: `h2p-tunnelling` ("Tunnelling between atoms")

- **Page:** `tools/research/web/h2p-tunnel.html` (`slug: h2p-tunnelling`)
- **Computation & Scene:** `tools/research/tunnel_h2p.py`, `build/papers/tunnel-h2p-sto-2026-11-30/scene-tunnel.json`, `agreement-tunnel.json`
- **Reviewed `rfwb` Commit:** `698e6b2` (scene data `f56d108`)
- **Verdict:** **passed**

## 1. Derivations & Numerical Checks

- Re-derived two-state $\sigma_g/\sigma_u$ coherent superposition $\psi(t) = (\psi_g e^{-iE_g t} - \psi_u e^{-iE_u t})/\sqrt{2}$, left-basin population $N_L(t) = \tfrac{1}{2} + q^{\mathrm{tr}}\cos(\Delta E\,t)$, Green's-theorem midplane flux identity $q^{\mathrm{tr}}\Delta E = \tfrac{1}{2}\int_S \partial_z(\psi_g\psi_u)\,dS + \int_{\Omega_L}(\psi_g r_u - \psi_u r_g)$ (closing to $10^{-14}$), closed-form spheroidal classical turning surfaces $\mu^2 = \lambda^2 - (4/(R|E|))\lambda$ pinching off at $R^*$ ($\sigma_g$) and $R^*_u$ ($\sigma_u$), and `agreement-tunnel.json` (`pass: true`, `0.0` bohr).

## 2. Findings & Remediation (`698e6b2`)

- Fixed volume-integrated Lagrangian symbol `L = \int [...] d^3r` (replacing density symbol `\mathcal{L}`), converted upstairs `BO` to downstairs `ℒ_BO`, verified bibliographic citations (`Herring, Rev. Mod. Phys. 34, 631, 1962 [record]`, `Holstein, J. Phys. Chem. 56, 832, 1952 [record]`, `Tachibana, J. Chem. Phys. 115, 3497, 2001 [abstract]`, `Barth et al. 2009 [record]`, `Andrae et al. 2011 [abstract]`, `Bredtmann et al. 2015 [abstract]`, `Bader 1990 [read]`), and rewrote all neighbour links to relative slugs.
