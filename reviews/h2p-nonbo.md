# Independent Review: `h2p-nonbo` ("Quantum nuclei, without Born–Oppenheimer")

- **Page:** `tools/research/web/h2p-nonbo.html` (`slug: h2p-nonbo`)
- **Scene & Data:** `build/papers/nonbo-h2p-2026-12-01/scene-nonbo.json`, `nonbo_states.json`, `nonbo_gates.json`, `bh_electronic_grid.json`, `agreement-nonbo.json`
- **Reviewed `rfwb` Commits:** Solver & data `9e0d923`; post-review fixes `53de9b0`; merged scene `4571c1c`
- **Verdict:** **passed**

## 1. Derivations Re-derived Step by Step

1. **Exact Three-Body Perimetric Laguerre–Sturmian Solver (`nonbo3.py`, $J = 0, 1, 2$):**
   - Verified perimetric coordinates $(x, y, z) = (r_1 + r_2 - R,\, r_1 - r_2 + R,\, -r_1 + r_2 + R)$, inverse $(r_1, r_2, R) = \tfrac{1}{2}(x + y, x + z, y + z)$, Jacobian $\left|\frac{\partial(r_1,r_2,R)}{\partial(x,y,z)}\right| = \tfrac{1}{4}$, volume weight $2\pi^2 r_1 r_2 R$, weak-form kinetic bilinears, $\mathrm{SO}(3)$ Euler-angle moments (`1/3`, `1/5`, `1/15`), harmonic traceless Schwartz rotational-Coriolis channels ($J = 0, 1, 2$), and homonuclear exchange parity $P_{12} = (-1)^J$.
   - Independent 6D Gauss–Laguerre $\times$ Euler-angle quadrature + complex-step check for unequal masses $(M_1, M_2, m_3) = (1.7, 3.1, 1.1)$ agreed with `assemble_3body` across all diagonal and off-diagonal Coriolis blocks to $1.16 \times 10^{-14}$–$2.27 \times 10^{-13}$. **Verdict: exact.**
2. **Clamped Born–Oppenheimer + Analytic DBOC + Two-State ($1s\sigma_g \oplus 2p\sigma_u$) Born–Huang Coupled Channels:**
   - Re-derived Jacobi nuclear-midpoint coordinates, fixed-$\mathbf{r}_b$ frame connection, adiabatic mass-correction coefficient $C_{\mathrm{ad}}(R)$ ($C_{\mathrm{ad}}(2.0) = 0.47581796$, $C_{\mathrm{ad}}(14.0) = 0.49976389 \to \tfrac{1}{2}$), and continuum Hermiticity $Q_{ug}(R) - Q_{gu}(R) = W_z'(R) + 2W_z(R)/R$ ($5.11 \times 10^{-7}$ across $R \in [1.0, 11.92]$ bohr). **Verdict: exact.**
3. **Molecule-Fixed Densities ($\rho_3^{\mathrm{mid}}$ vs. Goli–Shahbazian $\Gamma$), Topology, & Lengyel Split:**
   - Verified body-frame normalizations (`2.0` in `internuclear_pdf`, `(2/\pi)\,\mathrm{pref}\,R^2` in `_eval_meridian_linear_map`), analytic 1st/2nd jets (`rho3_mid_jet` and `gamma_cm_jet` vs 4th-order FD to $\le 3.5 \times 10^{-9}$), $\mathrm{HD}^+$ unequal Bader atoms ($N(\mathrm{D}) - N(\mathrm{H}) = +8.2435 \times 10^{-4}\,e$, $z_b^* = -3.9530 \times 10^{-4}$ bohr toward $\mathrm{H}$), and `agreement-nonbo.json` (`pass: true`, `max_abs_difference_bohr = 0.0`, motor invariance $1.37 \times 10^{-14}$ bohr). **Verdict: exact.**

## 2. Numbers & Citations Checked Against Data & Published Oracles

- **`nonbo_gates.json` (`pass: true`, `rfwb: 53de9b0`, zero `-dirty`):**
  - Karr & Hilico (2006) $\mathrm{H_2^+, HD^+, D_2^+}$ ($J = 0..2$, $v = 0, 1$): max $|E - E_{\mathrm{ref}}| = 2.13 \times 10^{-10}\,E_{\mathrm{h}}$ ($v = 0$) and $9.91 \times 10^{-9}\,E_{\mathrm{h}}$ ($v = 1$).
  - Frolov (2018, 2020) tritium/hydrogenic ions & mass-ladder: max $|E - E_{\mathrm{ref}}| = 5.54 \times 10^{-11}\,E_{\mathrm{h}}$; properties within $1.87 \times 10^{-8}$ au.
  - Frolov & Wardlaw (2011) six muonic molecular ions ($pp\mu \dots tt\mu$): max $|E - E_{\mathrm{ref}}| = 1.75 \times 10^{-10}$ m.a.u.; properties within $2.77 \times 10^{-11}$ m.a.u.
  - All 40 virial-evaluated gate states satisfy $|\text{virial defect}| \le 3.94 \times 10^{-9} < 10^{-8}$.
- **Findings Resolution (`docs/status/reviews/nonbo-findings.md`):**
  - Verified all Part-A blocking findings (`A1` `res_fh` virial inclusion & $M = 50000$ $N = 68$ convergence, `A2` Tsogbayar 2009 sole-author citation, `Mu2+..MuT+` internal convergence ladder labelling, and `[read]`/`[abstract]`/`[record]` tags, and `A3` basin closure bounds, 3-curve fixed-midplane vs full Bader $\mathrm{HD}^+$ plot, and $\Gamma$ recoil-filament panel-quadrature `L(\Omega_A)` explanation) plus Part-B items (`B2`, `B4`) are resolved on `4571c1c`, with zero `undefined`/`NaN` in Node DOM checks.

- **Post-Remediation Audit (`rfwb 698e6b2`):** Moved `\tfrac{i}{2}(\Psi^*\dot\Psi - \Psi\dot\Psi^*)` outside `\sum_{a=1}^{3}` in `h2p-nonbo.html` (`L335`, matching `spec/chemical-lagrangian.md` §2.4) and updated `#links` to relative site slugs (`../lchem/`, `../h2p-vibration/`, `../h2p-bo/`, `../h2p-field/`).

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0. This round changed names, terms and spelling only: American spelling (centre, colour, labelled, neighbour, tunnelling), and "atoms in molecules" (AIM) for "QTAIM" where it named the method. No claim, number, equation, opening or framing changed.

- Edits: 5 entries in the page's `edits` list in `site.json` (0 earlier, 5 new), applied to `tools/research/web/h2p-nonbo.html` of the research code (rfwb 5b9c3c4; source sha256 `3649e478fcd6ef73fa1e7dddd457b555938e0f37d555f0245b7fa8a66856a1f6`).
- Edits-list sha256 (compact JSON, UTF-8): `1d413175eb08089f9353c96a65836be6e828cc6e332ba53b094d9c085ca7c44f`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: quick diff check: fresh Claude Sonnet 5.5 agent, low effort, 2026-12-11, PASS.
