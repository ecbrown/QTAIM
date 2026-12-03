# Independent Review Record: `qa-h2o-lcao-zero-ode`

- **Slug:** `qa-h2o-lcao-zero-ode`
- **Source:** `site/articles/qa-h2o-lcao-zero-ode.html`
- **Reviewer:** Independent read-only subagent `f2578b93-c74f-41e4-b6d2-9d7199852fe7` (`Triple-Stack and Jensen GTO Reviewer`)
- **Final Verdict:** `PASS` (two-pass audit; all Pass-1 findings remediated and verified in Pass 2)

## Scope Verified
1. **Physics, `{dyadic, G}` Algebra, & Numerical Ground-Truth (`RHF/6-31G*` `H2O`, `LiH`, `H2+`):**
   - Verified `H2O` `RHF/6-31G*` (`cart = 0`) geometry ($r_{\mathrm{OH}} = 0.9572\;\text{\AA} = 1.808846\;\mathrm{bohr}$, $\theta_{\mathrm{HOH}} = 104.52^\circ$), $N_{\mathrm{AO}} = 18$, $E_{\mathrm{RHF}} = -76.00913238\;\mathrm{Ha}$, Mulliken $q_{\mathrm{Mull}}(\mathrm{O}) = -0.8975\,e^-$, Krawczyk critical-point counts $(3,2,0,0)$ ($\chi = 1$), $\rho(\mathbf{r}_b) = 0.356010\;\mathrm{a.u.}$, and inward proton $(3,-3)$ shift $0.0643\;\mathrm{bohr}$.
   - Verified West-Coast $\mathcal{G}_{4,4,0}$ conformal null point $P_A = e_o + \mathbf{R}_A - \frac{1}{2}|\mathbf{R}_A|^2 e_\infty$ ($P_A^2 = 0$), origin-covariant ion dipole $D_{\mathrm{O}} = \mathbf{d}_{\mathrm{raw}}(\Omega_{\mathrm{O}}) + Q(\Omega_{\mathrm{O}}) e_o$ ($\langle D_{\mathrm{O}}^2\rangle_0 = -0.052306$ invariant to $1.1\times 10^{-16}$ vs $59\times$ classical $|\mathbf{d}|^2$ drift under $\mathbf{Y}_0 = (0,-0.9,1.4)$), Grade-2 Witt quadrupole bijection, and regional Fock overlap $S_{ij}^{\mathrm{O}}$ eigenvalues ($\lambda(\mathrm{O}) = 8.500273$, $\delta(\mathrm{O},\mathrm{H}) = 0.666200$, McWeeny closure residual $9.2\times 10^{-9}$).
   - Verified `libqtaim` `v1.4.0` Zero-ODE solvers (`qtaim_ias_gauss_maxwell_zero_ode` and `qtaim_integrate_basins_zero_ode`): $\mathrm{H}_2^+$ exact mirror disk (`0` iters, $Q(\mathrm{H}) = +0.50000000000000\,e^-$), $\mathrm{LiH}$ Pathway II ($Q(\mathrm{Li}) = +0.9056340\,e^-$, error $8.2\times 10^{-5}\,e^-$) and Pathway III ($\Delta E_{\mathrm{IQA}} = +3.8\times 10^{-5}\;\mathrm{Ha}$), and $\mathrm{H}_2\mathrm{O}$ Pathway II ($Q(\mathrm{O}) = -1.166288\,e^-$, error $1.85\times 10^{-4}\,e^-$, $L_{\mathrm{2D}} = +7.70\times 10^{-5}$) and Pathway III ($22\times 40\times 56$, `24` kNN + `26` stencil, $Q(\mathrm{O}) = -1.17314\,e^-$, $\Delta N = +1.6\times 10^{-5}$, $\Delta E_{\mathrm{IQA}} = +1.2\times 10^{-4}\;\mathrm{Ha}$).
2. **Pass-1 Remediations Applied & Confirmed in Pass 2:**
   - Corrected West-Coast conformal null sign $-\frac{1}{2}|\mathbf{R}_A|^2 e_\infty$ on line 14.
   - Aligned Table 2 rounding to `1.85×10⁻⁴ e⁻` on line 253 and added explicit shift vector $\mathbf{Y}_0 = (0, -0.9, 1.4)$ on line 66 and explicit `<msubsup>` `[0, 2π] × [0, 1]` surface-parameter limits on lines 196–198.
   - Updated `<figure class="diagram-box">`, added explicit in-text author-year callouts for all bibliography entries, and set Becke (1988) provenance tag to `[record]`.
3. **MathML Core, SVG, & Site Guardrails:**
   - `243/243` `<math>` blocks and `1/1` `<svg>` block parse cleanly under `xml.etree.ElementTree`; `0` `mathvariant="bold"`, `0` `var(--` inside `<svg>`, `0` upstairs `BO`, `0` `!`, `0` raw backticks, `0` broken links, and `0` forbidden terms.
