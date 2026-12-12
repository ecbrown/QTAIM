# Independent Review: `h2p-driven` ("Driving the excitation in time, and flux through a moving surface")

- **Page:** `tools/research/web/h2p-driven.html` (`slug: h2p-driven`)
- **Scene & Data:** `build/papers/driven-h2p-sto-2026-12-01/scene-driven.json`, `h2p_driven.json`, `gates.json`, `agreement-driven.json`
- **Reviewed `rfwb` Commits:** Initial `6f66b8c`; post-review remediation `6370b29`; merged `dbbfec8`
- **Verdict:** **passed**

## 1. Derivations Re-derived Step by Step

1. **Full-Basis Slater TDSE & Exact Moving-Surface Reynolds Continuity (`driven_h2p.py`):**
   - Verified Crank–Nicolson dipole-gauge propagation $(S + \tfrac{i\Delta t}{2}H_{n+1/2})c_{n+1} = (S - \tfrac{i\Delta t}{2}H_{n+1/2})c_n$, Galilean translating-frame anchor ($\max|u_n(l) - v_0 n_z(l)| = 4.71 \times 10^{-10}$, $|F_{\mathrm{net}}| = 1.65 \times 10^{-12}$ au), and `(B1)+(T2)` meridian normal-velocity transport ODE along $\nabla\rho(\mathbf{r}, t)\cdot\mathbf{n}_A = 0$.
   - Verified pointwise continuity residual $\partial_t\rho + \nabla\cdot\mathbf{j} = -2\operatorname{Im}[\psi^*(H(t)\psi - i\partial_t\psi)]$ ($9.37 \times 10^{-17}$) and exact 3D Galerkin basin-complement closure $|(\dot{N}_L^{\mathrm{Reynolds}} - F_{\mathrm{net}}) - R_{\mathrm{cont},L}^{\mathrm{basis}}| = 6.79 \times 10^{-11}$ au (`Gate 2`), alongside instantaneous $L(\Omega_A, t) = K(\Omega_A, t) - G(\Omega_A, t) = [-4.12 \times 10^{-12},\, +4.06 \times 10^{-12}]$ Ha on moving basins vs $-0.02931$ Ha on the fixed midplane (`Gate 3`). **Verdict: exact.**
2. **Fading Canyon Radau Quadrature, Pure-$\sigma_u$ Limit, & Sub-Cycle Lopsided Topology:**
   - Verified logarithmic-radius $u = \ln s$ Radau meridian & $w(u)$ transport integration for faded near-inversion canyons ($|N_L + N_R - 1| \le 10^{-11}$ across strobes $0..12$), exact pure-$\sigma_u$ nodal limit (`strobe 13`, zero bond path and two unbonded $(3,-3)$ atoms), and unfabricated `null` basin reporting when large sub-cycle carrier swings at $R = 2.0$ bohr leave a single nuclear $(3,-3)$ attractor. **Verdict: exact.**
3. **Neutral Scene & Lengyel Agreement (`agreement-driven.json`):**
   - Verified `scene.py agree-driven`: `pass: true` across all 84 `(R, cycle)` / view combinations (`459,052` coordinates, `max_abs_difference_bohr = 0.0`, rigid-motor invariance $1.78 \times 10^{-15}$ bohr). **Verdict: exact.**

## 2. Numbers, Independent PySCF Cross-Check, & DOM Audit

- **`gates.json` (`passed: true`, `rfwb: 6370b29`, zero `-dirty`):**
  - Independent PySCF 2.15.0 `aug-cc-pVQZ` cross-check (`Gate 6`): $|\Delta\omega_{gu}| \le 3.40 \times 10^{-5}$ Ha, $|\Delta\mu_{gu}| \le 7.57 \times 10^{-4}$ au, two-state TDSE $|\Delta p_u(T_p)| \le 2.93 \times 10^{-14}$, full-basis $|\Delta p_u(T_p)| = 2.70 \times 10^{-3}$ ($R = 2.0$) and $6.34 \times 10^{-8}$ ($R = 6.0$).
  - Free-tunnelling moving-surface Reynolds closure (`Gate 5`): $6.32 \times 10^{-10}$ ($R = 2.0$) and $1.60 \times 10^{-10}$ ($R = 6.0$) vs frozen-surface errors $0.4134\,e$ and $0.0268\,e$.
- **Findings Resolution (`docs/status/reviews/driven-findings.md`) & Headless Node DOM Sweep:**
  - All 5 Part-A and 6 Part-B review items resolved; headless sweep across all 149 interactive DOM states (`R = 2.0, 6.0`, strobes `0..13`, driven `0..23`, tunnelling `0..35`, play/pause, 3D toggles) produced `0` exceptions, `0` `undefined`/`NaN`, `0` `-0.00`, `0` `DMN`, and `0` instances of the maintainer's first name.

- **Post-Remediation Audit (`rfwb 698e6b2`):** Converted upstairs `BO` to downstairs `ℒ_BO`, changed volume-integrated Lagrangian symbol `\mathcal{L} = \int` to `L = \int` (`L324`), and updated `#links` to relative site slugs.

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0. This round changed names, terms and spelling only: American spelling (centre, colour, labelled, neighbour, tunnelling), and "atoms in molecules" (AIM) for "QTAIM" where it named the method. No claim, number, equation, opening or framing changed.

- Edits: 15 entries in the page's `edits` list in `site.json` (8 earlier, 7 new), applied to `tools/research/web/h2p-driven.html` of the research code (rfwb 5b9c3c4; source sha256 `cac694ae0b08e484799c0a8c89d8fd4023edd11e6e2c4924040122b039a5412f`).
- Edits-list sha256 (compact JSON, UTF-8): `691e013449b30f07313de3ab8be05a4a471730ae9a18c59ce6507279d5e0f68a`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: quick diff check: fresh Claude Sonnet 5.5 agent, low effort, 2026-12-11, PASS.
