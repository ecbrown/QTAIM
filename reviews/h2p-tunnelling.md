# Independent Review: `h2p-tunnelling` ("Tunnelling between atoms")

- **Page:** `tools/research/web/h2p-tunnel.html` (`slug: h2p-tunnelling`)
- **Computation & Scene:** `tools/research/tunnel_h2p.py`, `build/papers/tunnel-h2p-sto-2026-11-30/scene-tunnel.json`, `agreement-tunnel.json`
- **Reviewed `rfwb` Commit:** `698e6b2` (scene data `f56d108`)
- **Verdict:** **passed**

## 1. Derivations & Numerical Checks

- Re-derived two-state $\sigma_g/\sigma_u$ coherent superposition $\psi(t) = (\psi_g e^{-iE_g t} - \psi_u e^{-iE_u t})/\sqrt{2}$, left-basin population $N_L(t) = \tfrac{1}{2} + q^{\mathrm{tr}}\cos(\Delta E\,t)$, Green's-theorem midplane flux identity $q^{\mathrm{tr}}\Delta E = \tfrac{1}{2}\int_S \partial_z(\psi_g\psi_u)\,dS + \int_{\Omega_L}(\psi_g r_u - \psi_u r_g)$ (closing to $10^{-14}$), closed-form spheroidal classical turning surfaces $\mu^2 = \lambda^2 - (4/(R|E|))\lambda$ pinching off at $R^*$ ($\sigma_g$) and $R^*_u$ ($\sigma_u$), and `agreement-tunnel.json` (`pass: true`, `0.0` bohr).

## 2. Findings & Remediation (`698e6b2`)

- Fixed volume-integrated Lagrangian symbol `L = \int [...] d^3r` (replacing density symbol `\mathcal{L}`), converted upstairs `BO` to downstairs `ℒ_BO`, verified bibliographic citations (`Herring, Rev. Mod. Phys. 34, 631, 1962 [record]`, `Holstein, J. Phys. Chem. 56, 832, 1952 [record]`, `Tachibana, J. Chem. Phys. 115, 3497, 2001 [abstract]`, `Barth et al. 2009 [record]`, `Andrae et al. 2011 [abstract]`, `Bredtmann et al. 2015 [abstract]`, `Bader 1990 [read]`), and rewrote all neighbour links to relative slugs.

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0 (the calculation; the action and its balance laws; the selector and the atoms; the atomic properties). Content or framing changed: The section "Schwinger's variation over one atom" is now "The population balance of one atom": the action gives a population balance for any region, and the region is taken to be one atom. American spelling throughout (tunneling), AIM for QTAIM.

- Edits: 28 entries in the page's `edits` list in `site.json` (2 earlier, 26 new), applied to `tools/research/web/h2p-tunnel.html` of the research code (rfwb 5b9c3c4; source sha256 `6faeebb81affc50f83cbf7946761f3cc4944f6ee0dca8346636dd267191fa7b1`).
- Edits-list sha256 (compact JSON, UTF-8): `3035640efdf6b96bbd926795709163a96b479aa074edc36b3e90a034f0fae467`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: full review pending: Gemini, after 2026-12-12 20:48 CST. No reviewer has seen this realignment; no reviewer findings exist yet. The page status is unchanged.
