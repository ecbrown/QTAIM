# Review history: `research-lagrangian-ga44`

- **Page:** `site/articles/research-lagrangian-ga44.html` (`slug: research-lagrangian-ga44`, section: `research`)
- **Independent Reviewer:** `f2578b93-c74f-41e4-b6d2-9d7199852fe7` (`Triple-Stack and Jensen GTO Reviewer`)
- **Historical verdict:** **passed with limited scope** for the recorded API algebra checks at the then-current source snapshot.
- **Current review state:** **in review**. The historical pass does not cover the regional-action, basin-integration, or physical-horizon claims audited below.

## 1. Historical verification record (limited scope)
1. **Neutral Split Signature & Faraday Square:** Verified $\mathcal{G}_{4+M_F,4+M_F,0\mid M_B,M_B}\cong \mathcal{G}_{4,4,0}\otimes\mathcal{G}_{M_F,M_F,0}\otimes\mathcal{W}_{M_B,M_B}$, West-Coast $(+1,-1,-1,-1,\,+1,-1,\,+1,+1)$ basis ($\dim = 256$), $\frac{1}{8\pi}F^2 = \mathcal{L}_{\text{EM}} + \frac{1}{4\pi}I_4(\mathbf{E}\cdot\mathbf{B})$ (`c_au = 1`, $\mathbf{B}\equiv c\mathbf{B}_{\text{au}}$), and spatial traction $P_{\mathbb{R}^3}[-(1/8\pi)F\mathbf{n}_A F]$ (`1.74e-18` and `3.47e-18` residuals vs `libqtaim.so.1.3.0`).
2. **MTH bilinears, Witt map, and conformal dipole fixture:** The recorded $\beta=\pi/2$ input was a constructed spinor fixture with $\sigma=0$ and $\omega=\Gamma_e=1.5625$; it did not test for an atomic horizon. The same historical run recorded the Witt commutator residual (`4.44e-16`) and conformal dipole-shift residual (`3.12e-17`) on the stated fixtures.
3. **Page and plugin checks:** The historical record reports the listed citations and provenance tags, `site/article.css` checks, `14×24×28` `dlopen` plugin parity (`−0.48911904 Ha` in both outputs), and zero XML/guardrail errors at that source snapshot. These checks did not establish an action derivation or regional physical result.

2026-12-04, typographic change only: the geometric algebra is now written 𝒢 (U+1D4A2) to distinguish it from the kinetic energy G; no mathematics, numbers, citations or verdicts changed.

2026-12-05, text corrected after this verdict (reviewed the same day, below): the electron density Γ_e as non-negative (zero exactly where the spinor vanishes), and the Klein-horizon statement limited to points with ρ₀ > 0, without the claim that the zero-flux surface never degenerates. `review.status` was not changed.

2026-12-05, further correction (reviewed the same day, below): zero flux is stated as a chosen wall condition rather than generated or selected by the action or the geometric calculus identity (title, description, summary card, section 4 and figure 1). `review.status` was not changed.

2026-12-05, independent review (`reviews/site-suite-2026-12-05.md`): the review checked the non-negative-density statement, the restricted Klein-horizon statement, and zero flux as a chosen wall condition. Its limited pass did not review the numbers against data, citations, or the page's other statements.


## 2026-12-07 source audit (not an independent pass)

The neutral split signature is a representation choice, and the table of fixture checks is historical. The plugin loader records the resolved Compton length in wavefunction metadata, while basin, IQA, and Maxwell integrations do not consume it. Separate API calls evaluate isolated erf-Coulomb and scalar POVM-weight routines; the listed fixture checks finite-kernel limits and one complementary pair of scalar weights, not a basin-level weighted partition. No per-atom IQA energy-closure claim is made. The page remains in review.

The current `src/qtaim_ga44_plugin.c` implements multivector products, the encoded 3×3 Witt/dyadic map and inverse, local Maxwell outputs from supplied E and B, MTH bilinears for a supplied spinor, Compton-parameter resolution and storage, isolated erf-Coulomb and scalar POVM-weight routines, and sector-plugin loading. Its GA44 operations do not implement a regional chemical action, its variation, Maxwell basin surface integration, or a regional stress/virial/force/Hessian derivation. The general QTAIM core has separate basin-analysis functionality; that does not turn these GA44 maps into action variations. The `qtaim_sector_plugin` callbacks supply sector data and metadata; they do not perform the proposed Fock/Weyl vacuum contraction.

The conventional Born–Oppenheimer identity in the article is stated separately from the GA44 API. It relates the integrated Lagrangian to density-gradient flux on a selected boundary. It does not make the zero-flux boundary an action-derived selector.

### Checks run for the current source snapshot

- `ctest --test-dir build -R '^stack2_wolfram_native$' --output-on-failure`: passed.
- `ctest --test-dir build -R '^stack1_c17_algorithms_and_crystals$' --output-on-failure`: failed later in the suite at `H2+ Zero-ODE IAS mirror=0 it=5 cos=2.58e-06 Q=0.500000 N=0.500000`. The executable's GA44 fixture block precedes this failure, but the full C test is not a pass.
- The Wolfram/C parity and closure checks remain implementation checks. No independent evidence in those tests validates the proposed regional action or basin-integrated Maxwell IQA.
