# Scientific review of the H₂⁺ and HD⁺ flagship pilot

Review date 2026-12-08. Scope is the frozen 1.9.0 projected pilot on the
bounded moving electron-marginal patch.

## Mathematics

The two-argument Dirac identity was independently re-derived with
\(q=(i\partial_t-H)\psi\) and \(q_w=(i\partial_t-H)w\).
Hermiticity of the multiplication terms and the first-order differential
kinetic term give the real polarized density and current and the source
\(\operatorname{Im}(w^\dagger q+\psi^\dagger q_w)\). For
\(w=-i\partial_z\psi\) the product rule gives
\([p_z,H]\psi=-i(\partial_z V)\psi\) and the force
\(-\rho\partial_z V\). The moving-domain integration supplies a signed
surface term \(-v_nf\) alongside the outward current. Replacing the
spectral action with the spatial Dirac operator changes the momentum
source by \(-\operatorname{Im}(w^\dagger D+\psi^\dagger p_zD)\), where
\(D=H_{\rm spatial}\psi-H_{\rm spectral}\psi\).

## Numerical record

The release archive preserves both seven-site, twelve-spinor, three-level
states and their link matrices, along with signed cap and face ledgers.
The charge raw balances are \(-7.81192\times10^{-5}\) and
\(-7.89218\times10^{-5}\) electrons on the eight-panel rule. With the
spectral equation source the two charge remainders are
\(-6.10\times10^{-10}\) and \(-5.74\times10^{-10}\) electron.
The spectral clamped energy source leaves \(-3.23\times10^{-11}\)
and \(-1.53\times10^{-11}\) hartree. The twelve-panel H₂⁺ axial
remainder with the spatial operator is \(-1.99\times10^{-10}\) atomic
units. For HD⁺ the sixteen-panel spatial correction is
\(-4.69846\times10^{-8}\) atomic units and the remaining axial
balance is \(+2.81\times10^{-10}\). The accumulated Cauchy–Schwarz
value is a quadrature-sampled bound.

From the archived ordinary top currents and top sweeps, the fractions
\(F_{\rm sweep}/(F_{\rm ordinary}+F_{\rm sweep})\) are 0.34640265
and 0.34752386. Subtracting the sweep from each full balance, with
the cap, current, and source integrals retained, gives charge
remainders of \(-0.00398019\) and \(-0.00395060\) electron.

The separate sparse Cayley replayer propagates both frozen projected
operators for 4,000 steps. It reproduces the archived complex coefficients
at 26 checkpoints per ion within \(1.60\times10^{-13}\) and reassembles
the archived regional ledgers from cap and face terms. Source hashes,
effective operators, and sampled quadrature reports are included in the
[release archive](../site/assets/flagship-h2p-hdp/aim-flagship-pilot-h2plus-hdplus.tar.gz).

## Prior art and claim boundary

The [MC-QTAIM reference](https://arxiv.org/pdf/2204.09604#page=18)
defines the inversely mass-scaled sum over the one-particle densities.
The [relativistic AIM reference](https://pubmed.ncbi.nlm.nih.gov/40626476/)
addresses relativistic basin definitions. This pilot compares driven
electron-marginal moving regions in a separate finite model. The measured
momentum is clamped canonical momentum and the reported transverse
Maxwell check is mode-specific. The claims are limited to the directed
nuclear coordinate, one retained mode, and short patch. Box occupation
is a finite-basis diagnostic. Asymptotic channels and the complete moving
action are assigned to flagship-followup.
