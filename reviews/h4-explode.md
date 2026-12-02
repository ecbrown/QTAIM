# Independent Review: `h4-explode` ("Real H₄³⁺ exploding: four-centre topology in space and spacetime")

- **Page:** `tools/research/web/h4-explode.html` (`slug: h4-explode`)
- **Scene & Data:** `build/papers/h4-3plus-2026-11-30/scene-tetra.json`, `scan.json`, `fine.json`, `boundaries.json`, `explode.json`, `timeline.json`, `spacetime.json`, `relativity.json`, `dirac.json`, `gaussian.json`, `gates.json`, `maps_static.json`, `maps_time.json`
- **Reviewed `rfwb` Commits:** Solver & dynamics `5041fbd` / `ec2309c`; scene & page after resolution of all blocking findings `3062a56` (`05121e0`)
- **Verdict:** **passed**

## 1. Derivations Re-derived Step by Step

1. **`T_d` Symmetry-Adapted Slater Solver & Capped-Becke Orbit Quadrature (`tetra1e.py`):**
   - Verified the 24 signed permutations of $T_d$, character orthogonality ($1.8 \times 10^{-14}$), orthonormal row-projector bases ($7 \times 10^{-15}$) for $A_1, A_2, E, T_1, T_2$, analytic Slater values/gradients/Hessians/exponent gradients (`1s`–`5f`, 46 functions per proton), united-atom perturbation expansion $(E + 8)/a^2 \to 64$, and large-$a$ polarization asymptote $-\tfrac{1}{2} - 3/a - \tfrac{27}{2a^4}$. **Verdict: exact.**
2. **1D Breathing Coulomb Explosion, Swept-Cusp Jump, & `4×4` Spacetime Critical Points (`tetra_explode.py`):**
   - Verified reduced breathing effective mass $M = \tfrac{3}{2} m_p$ ($\sum_{A=1}^4 \tfrac{1}{2} m_p |\dot{\mathbf{R}}_A|^2 = \tfrac{1}{2}(\tfrac{3}{2}m_p)\dot{a}^2$ since $|\mathbf{R}_A| = \frac{\sqrt{6}}{4}a$), split-operator propagation, analytic $\partial_t|\chi|^2$ and $\partial_t^2|\chi|^2$, two-sided Leibniz cusp jump $+4\psi_A s_{\mathrm{iso}}(da^*/dz)$ with exact one-sided vertex-ray branch evaluation (`rho_vertex_branches`), and `4×4` Lorentzian/spacetime Hessian block classification along moving critical-point worldlines. **Verdict: exact.**
3. **Poincaré–Hopf Topology Across `ℝ³`:**
   - Verified $n - b + r - c = 1$ across all 50 sizes up to $a = 25$ bohr (`a = 30` explicitly flagged `below_floor: true` where $\rho_c = 8.2 \times 10^{-16} < 10^{-14}$) and across all 58 unabsorbed explosion frames ($t = 0..285$ au), passing through the three $\chi = 1$ 3D topologies: $(1,0,0,0)$ central non-nuclear maximum ($a < a_1 = 1.062091$ bohr), $(5,4,0,0)$ star, and $(4,6,4,1)$ $T_d$ cage ($a > a_2 = 6.639350$ bohr where $E = V_{\mathrm{centre}}$). **Verdict: exact.**

## 2. Numbers Checked Against Data & Independent Reference

- **Static & Relativistic Benchmarks (`gaussian.json`, `dirac.json`, `gates.json`):**
  - Independent PySCF `aug-cc-pV5Z` calculations reproduced `gaussian.json` to $\le 8.4 \times 10^{-15}$ Ha at $a = 0.7, 2.0, 8.0$ bohr, with the $(5,3)$ Slater energy strictly lower ($-2.3398776$ vs $-2.3398446$ Ha at $a = 2$).
  - At $a = 2$ bohr, `DIRAC` `.ONESYS` 4-component shift $E_{\mathrm{DC}} - E_{\mathrm{NR}} = -6.8586 \times 10^{-6}$ Ha matches Slater Breit–Pauli ($E_{\mathrm{MV}} + E_{\mathrm{D}}$) cleanly.
- **Explosion & Spacetime Events (`explode.json`, `timeline.json`, `spacetime.json`):**
  - Initial packet at $a_0 = 0.7$ bohr: $\mathrm{KER} = 4.662322$ Ha (classical from rest: $4.609596$ Ha), relativistic KER shift $-6.624 \times 10^{-5}$ Ha, peak Massey parameter $\xi_{\max} = 0.0493$.
  - Two genuine bisected 3D topological transitions ($t \in [21.38794, 21.38916]$ au and $t \in [120.94238, 120.94360]$ au) and three physical `4×4` spacetime critical-point orbits ($t = 0$ centre $(4,-4)$, $t = 93.096$ au vertex $(4,-2)$ temporal bond point, and $t = 166.293$ au vertex $(4,-4)$ maximum).
  - `agreement-tetra.json` passes with `max_abs_difference_bohr = 0.0`, moved-frame motor invariance $\le 10^{-14}$ (centre collar caps kept inside sphere equator in `3062a56`), and all 50 real Lengyel centre collar polylines resolved.

## 3. Citations & Findings Resolution

- Verified `[secondhand]` and `[abstract]` source qualifications in `#prior` matching `spec/action-principle.md`.
- All seven Part-A blocking findings (`A1` JSON key bindings for `from_energy_conservation`, `classical_from_rest`, `DIRAC`, and Gates `b/f/g`, `A2` real isotropic Lengyel collar quadric sign and hemisphere cap motor invariance, `A3` `TAIL_RHO_FLOOR` basis-tail quarantine eliminating the spurious `t = 276`/`284` tail artifact, `A4` exact one-sided `rho_vertex_branches` eliminating grid-node `NaN`/wrong-branch jumps, `A5` relative `1e-8 * max_eig` eigenvalue classification and accurate 3-scenario $\chi = 1$ `ℝ³` topology statement, `A6` clean `3062a56` provenance with zero `-dirty` strings, and `A7` citation source tags) were verified resolved on `rfwb` `3062a56`.

- **Post-Remediation Audit (`rfwb 698e6b2`):** Updated `L241` to `L_{\mathrm{BO}} = \int [...] - V|\psi|^2 [...] - 6/a`, removed `!` in prose (`L248`), standardized `[read]`/`[secondhand]`/`[abstract]` tags in `#prior`, and updated `#links` to relative site slugs.
