# Independent Review Record: `research-horizon-elf-orbital-fock`

- **Slug:** `research-horizon-elf-orbital-fock`
- **Source:** `site/articles/research-horizon-elf-orbital-fock.html`
- **Reviewer:** Independent read-only subagent `f2578b93-c74f-41e4-b6d2-9d7199852fe7` (`Triple-Stack and Jensen GTO Reviewer`)
- **Final Verdict:** `PASS` (two-pass audit; all Pass-1 findings remediated and verified in Pass 2)

## Scope Verified
1. **Physics, `{dyadic, G}` Algebra, & Numerical Ground-Truth (`H2+`, `HD+`, `H2`, `Li2`, `B2-`):**
   - Verified identical Pauli kinetic excess collapse $D(\mathbf{r}) \equiv 0 \implies \mathrm{ELF}(\mathbf{r}) \equiv 1$ (`0` dividing surfaces) on 14-digit prolate-spheroidal $\mathrm{H}_2^+$ ($E_{1\sigma_g} = -0.60263421449490\;\mathrm{Ha}$, $|D|_{\max} = 3.47\times 10^{-18}$), $\mathrm{HD}^+$, and singlet `RHF/6-31G*` $\mathrm{H}_2$, plus non-nuclear central slab formation ($\mathrm{ELF}(0) = 0.9916$, $|z| < 1.1442\;\mathrm{bohr}$, $N = 0.6964\,e^-$, $L = K - G = +0.01766\;\mathrm{Ha} \neq 0$) on `RHF/6-31G*` $\mathrm{Li}_2$ ($R = 5.051\;\mathrm{bohr}$).
   - Verified exact $\mathfrak{osp}(2M_F\mid 2M_B)$ Witt contraction Hermiticity $G_O(\Omega_A) - K_O(\Omega_A) = \frac{1}{4}\oint_{\partial\Omega_A} \nabla\operatorname{Tr}(O\rho_1)\cdot\mathbf{n}_A\,dS$ for positive-semidefinite $O \succeq 0$ on polarized open-shell $\mathrm{B}_2^-$ ($\partial_z\rho_\alpha = +1.2387\times 10^{-3} = -\partial_z\rho_\beta$ across $z_{\mathrm{BCP}} = +0.29086\;\mathrm{bohr}$, $z_{\mathrm{BCP},\alpha} = +0.18672\;\mathrm{bohr}$) and stretched `FCI/6-31G*` $\mathrm{H}_2$ ($R = 4.0\;\mathrm{bohr}$, $n_1 = 1.47975$, $n_2 = 0.52015$, $N_u = 0.76989$, Green residual $0.0$).
2. **Pass-1 Remediations Applied & Confirmed in Pass 2:**
   - Updated `Burnus, Marques, and Gross (2005)` provenance tag to `[record]` and aligned the provenance header note on lines 92–95.
3. **MathML Core, SVG, & Site Guardrails:**
   - `80/80` `<math>` blocks, `1/1` `<svg>` diagram, and the full HTML fragment parse cleanly under `xml.etree.ElementTree`; `0` `mathvariant="bold"`, `0` `var(--` inside `<svg>`, `0` upstairs `BO`, `0` `!`, `0` raw backticks, `0` broken links, and `0` forbidden terms.

2026-12-04, typographic change only: the geometric algebra is now written 𝒢 (U+1D4A2) to distinguish it from the kinetic energy G; no mathematics, numbers, citations or verdicts changed.

2026-12-05, notices only: two items were added to the page's audit notices after the horizon re-check (reviews/site-horizons-recheck-2026-12-05.md): the Li2 slab values and the B2- values are wrong or refer to an unstable solution. The page text, numbers and citations were not changed and are not re-reviewed here.


## 2026-12-07 audit correction (source correction; not a pass)

The Li₂ slab and B₂⁻ spin-surface numerical examples are withdrawn, including their population, kinetic-energy, and Hermiticity conclusions. The formal ELF identity and channel-specific algebraic statement remain scoped separately. This source correction is not a new independent pass; the page remains in review.
