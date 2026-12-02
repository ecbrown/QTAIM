# Independent Review: `toy-ab-ring` ("The Aharonov–Bohm flux ring & two-slit toy")

- **Page:** `tools/research/web/toy-ab-ring.html` (`slug: toy-ab-ring`)
- **Computation & Scene:** `tools/research/ab_h2p.py`, `build/papers/ab-h2p-2026-12-01/scene-ab-ring.json`, `agreement-ab-ring.json`
- **Reviewed `rfwb` Commits:** `e4a65ad`, `698e6b2`
- **Verdict:** **passed**

## 1. Derivations & Numerical Gates Checked

- Verified 161-mode Fourier spectral solver against 4-element periodic Chebyshev collocation across four ring regimes (`free`, `single_barrier`, `symmetric_double`, `two_slit`) and 41 flux points $\alpha = \Phi/\Phi_0 \in [-1, +1]$: exact free-ring parabolas $E_m(\alpha) = (m + \alpha)^2/(2a^2)$ and persistent current $J_m(\alpha) = (m + \alpha)/(2\pi a^2)$ to machine precision, Byers–Yang $\Phi_0$-periodicity, gauge-scramble invariance ($\chi(\varphi)/c = 0.73\sin\varphi$), Identity (`I1`) on both zero-flux subsystems and non-zero-flux arcs, canonical phase recovery $\oint(\mathbf{j}/\rho - \mathbf{A}/c)\cdot d\mathbf{l} = 2\pi m$, and `agreement-ab-ring.json` (`pass: true`, `0.0` bohr).

## 2. Findings & Remediation (`698e6b2`)

- Verified all citations (`Aharonov & Bohm 1959 [record]`, `Byers & Yang 1961 [record]`, `Philippidis, Bohm & Kaye 1982 [record]`, `Bader 1989 [abstract], 1990 [read]`, `Keith & Bader 1993 [abstract]`, `Bader & Keith 1993 [abstract]`, `Lazzeretti 2000 [record]`) and clean HTML fragment structure.
