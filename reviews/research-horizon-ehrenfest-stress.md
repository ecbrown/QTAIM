# Independent Review Record: `research-horizon-ehrenfest-stress`

- **Slug:** `research-horizon-ehrenfest-stress`
- **Source:** `site/articles/research-horizon-ehrenfest-stress.html`
- **Reviewer:** Independent read-only subagent `f2578b93-c74f-41e4-b6d2-9d7199852fe7` (`Triple-Stack and Jensen GTO Reviewer`)
- **Final Verdict:** `PASS` (two-pass audit; all Pass-1 findings remediated and verified in Pass 2)

## Scope Verified
1. **Physics, `{dyadic, G}` Algebra, & Numerical Ground-Truth (`H2O2`, `H2+`, `HeH+`):**
   - Verified Rank-Nullity obstruction ($\det\sigma(\mathbf{0}) = +9.828\times 10^{-3} \neq 0 \implies \ker\sigma = \{\mathbf{0}\}$ with eigenvalues $(-0.281493, -0.274561, +0.127165)\;\mathrm{a.u.}$) and Frobenius non-integrability ($\mathbf{v}_3\cdot(\nabla\times\mathbf{v}_3) = -3.888\times 10^{-3}\;\mathrm{bohr}^{-1} \neq 0$ vs $\hat{\mathbf{g}}\cdot(\nabla\times\hat{\mathbf{g}}) = -5.7\times 10^{-13}$) on chiral $C_2$ `RHF/6-31G*` $\mathrm{H}_2\mathrm{O}_2$.
   - Verified exact one-electron Ehrenfest identity $-\partial_j\sigma_{ij} = -\rho\partial_i V_{\mathrm{nuc}} = -\rho E_{\mathrm{nuc},i}$ ($q_e = -1$), Gauss's-law zero-charge trap $Q(\Omega^{\mathrm{ES}}) \equiv 0$, Singlet `FCI/cc-pVTZ` $\mathrm{HeH}^+$ ($R = 1.4632\;\mathrm{bohr}$) cuts ($z_{\mathrm{BCP}} = 1.272867$, $z_{\mathrm{ES}} = 0.765585$, $z_{\mathrm{Ehr}} = 0.832836\;\mathrm{bohr}$, $L = K - G = -0.23165\;\mathrm{Ha}$), and McWeeny 2-RDM cumulant decomposition $\mathbf{F}_{\mathrm{Ehr}} = -\rho\mathbf{E}_{\mathrm{tot}} + \mathbf{F}_{\mathrm{xc}}$.
2. **Pass-1 Remediations Applied & Confirmed in Pass 2:**
   - Added atomic-unit electron charge minus sign ($q_e = -1$) in $-\rho\mathbf{E}_{\mathrm{nuc}}$ (lines 55, 65) and $-\rho\mathbf{E}_{\mathrm{tot}} + \mathbf{F}_{\mathrm{xc}}$ (line 111), and clarified one-electron $\rho_2 \equiv 0$, $\mathbf{F}_c \equiv \mathbf{0}$, and self-exchange cancellation on $\mathrm{H}_2^+$/$\mathrm{HD}^+$.
   - Updated provenance tags (`Ayers 2000` and `Popelier 2001` set to `[record]`).
3. **MathML Core, SVG, & Site Guardrails:**
   - `118/118` `<math>` blocks, `1/1` `<svg>` diagram, and the full HTML fragment parse cleanly under `xml.etree.ElementTree`; `0` `mathvariant="bold"`, `0` `var(--` inside `<svg>`, `0` upstairs `BO`, `0` `!`, `0` raw backticks, `0` broken links, and `0` forbidden terms.

2026-12-04, typographic change only: the geometric algebra is now written 𝒢 (U+1D4A2) to distinguish it from the kinetic energy G; no mathematics, numbers, citations or verdicts changed.

2026-12-05, text corrected after this verdict (draft): the quantum stress as the matter part of a chosen momentum entry rather than the translation row (the row and its displacement-term identity stated for one non-relativistic particle), and the atom as a choice. The verdict above does not cover the corrected text, which awaits independent review; `review.status` was not changed.

2026-12-05, further correction (draft): the stress-traction obstruction is stated at the points tested (section 1, its table and the summary card): a zero-traction wall needs det σ = 0 on it, no surface orthogonal to the tensile eigenvector passes through the second point, and whether walls of zero traction exist elsewhere is not shown. Not independently reviewed; `review.status` was not changed.
