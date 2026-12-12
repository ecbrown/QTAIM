# Independent Review: `tutorial-punctured-basin`

- **Page:** `site/articles/tutorial-punctured-basin.html`
- **Review basis:** Working-tree draft and assets reviewed 2026-12-07; repository HEAD at review was `52ab39c113cca1ba2b1654859e79723b22e416fc`. The page and its figure assets were not part of that commit.
- **Verdict:** **passed**

## 1. Derivations re-derived

### Punctured Green identity and nuclear sign

On a region that excludes point sources, set \(\mathbf E=-\nabla\phi\), \(\nabla\cdot\mathbf E=4\pi q\), and use

\[
\nabla\cdot(\phi\mathbf E)=-|\mathbf E|^2+4\pi q\phi.
\]

Integration gives

\[
\int_D\frac{|\mathbf E|^2}{8\pi}\,dV
=\frac12\int_Dq\phi\,dV-\frac1{8\pi}\oint_{\partial D}\phi\mathbf E\cdot\mathbf n\,dS.
\]

For the field ledger, applying this identity to the total field, the removed bare nuclear fields, and the real pair modes gives the displayed smooth-source and boundary terms with the signs shown. Near a nucleus C, bounded regular and mode fields leave at most an \(O(r_C^{-2})\) energy-density singularity after subtracting \(|\mathbf E_C|^2\); its absolute integral over the removed ball is \(O(\epsilon)\). Direct evaluation of the expanded expression is therefore well-conditioned in the limit, subject to the stated boundedness assumptions.

At an inner sphere, \(\mathbf n_{\rm inner}=-\hat{\mathbf r}_C\). In \(\mathbf S_F\), the \(\phi_C\mathbf E_C\) term cancels, and the only term with a nonzero limiting surface integral is \(\phi_{\rm reg}\mathbf E_C\). Thus

\[
-\frac1{8\pi}\oint_{\rm inner}\mathbf S_F\cdot\mathbf n_{\rm inner}\,dS
\longrightarrow +\frac12 Z_C\phi_{\rm reg}(\mathbf R_C).
\]

This sign is correct; the electronic part of \(\phi_{\rm reg}\) is negative.

For the ordered pair density, the integral \(N(N-1)\) and the factor \(1/2\) for Coulomb double counting are consistent. With a real symmetric mode factorization, integrating the second coordinate yields \(-\rho\phi_e+\sum_\nu\lambda_\nu g_\nu\phi_\nu\). The draft correctly leaves approximate mode accuracy conditional on the pair model. Its bridge now states \(V_{\rm field}=V_{\rm pot}-\Delta V_{\rm surf}\), with the outward basin-A normal in \(\Delta V_{\rm surf}\); shared interatomic contributions cancel because the same vector field is projected onto opposite normals.

## 2. Analytic checks

### Uniform negative cloud

For a unit point charge and a radius-one uniform cloud of total charge \(-1\), Gauss's law gives \(E_{\rm cloud}=-r\) inside and \(-1/r^2\) outside; matching the potential to zero at infinity gives \(\phi_{\rm cloud}=-(3-r^2)/2\) inside. Since \(E_{\rm tot}=1/r^2-r\) inside and is zero outside, the self-subtracted radial shell ledger is

\[
4\pi r^2u_F=-r+\frac{r^4}{2}\quad(\epsilon<r<1),\qquad
4\pi r^2u_F=-\frac1{2r^2}\quad(1<r<R).
\]

The direct finite-domain result is exactly

\[
U(\epsilon,R)=-\frac9{10}+\frac{\epsilon^2}{2}-\frac{\epsilon^5}{10}+\frac1{2R}.
\]

Re-evaluating the Green ledger gives the tabulated smooth-source volume
\(-3/20+3\epsilon^2/4-3\epsilon^3/4+3\epsilon^5/20\), inner sphere
\(-3/4-\epsilon^2/4+3\epsilon^3/4-\epsilon^5/4\), and outer sphere \(+1/(2R)\); their sum is the same expression. The limiting \(-9/10\) also equals the independently integrated cross term \(-3/2\) plus cloud self-energy \(+3/5\). This is a classical charge-cloud check, and the draft labels its retained cloud self-energy accordingly.

### Hydrogen 1s

For \(\rho=e^{-2r}/\pi\), the enclosed electron population is \(Q(r)=1-e^{-2r}(1+2r+2r^2)\), with \(Q'=4r^2e^{-2r}\). The mode choice \(g=\rho,\lambda=-1\) cancels the electron-field square. Since \(Q/r\) vanishes at both endpoints,

\[
-\int_0^\infty\frac{Q}{r^2}\,dr
=-\int_0^\infty\frac{Q'}r\,dr
=-4\int_0^\infty r e^{-2r}\,dr=-1\ \mathrm{Ha}.
\]

The Green volume term is \(-\tfrac12\int\rho(r)/r\,dV=-1/2\) Ha, and the inner term is \(\tfrac12\phi_e(0)=-1/2\) Ha because \(\phi_e(0)=-1\). The outer term tends to zero. The one-electron proof and its pair-mode and normal checks are consistent.

## 3. Figures, implementation boundary, and source provenance

- I visually inspected all six linked PNGs. The three geometry panels depict the puncture normal, opposite IAS normals, and distinct truncation cap; they are marked as schematics. The benchmark plots match the stated shell and cloud formulas and distinguish the raw radial-normal inner flux from the punctured-domain normal. Their source scripts are `site/assets/bg-punctured-greens/geometry/generate_geometry.R` and `site/assets/bg-punctured-greens/benchmarks/make_punctured_plots.R`. The latter contains closed-form versus quadrature checks with a stated `2e-10` threshold; I did not execute the plot generator during this review.
- `CONVENTIONS.md` §3 (lines 69–92) supplies the Gaussian atomic units, electron/mode potential signs, ordered-pair normalization, and the canonical `V_IQA = V_pot − ΔV_surf` convention. The equations above were independently re-derived rather than inferred from code closure.
- As an implementation check only, `src/QTAIM.c:1674–1684` evaluates the expanded local field expression; `src/QTAIM.c:2033–2041` samples it during basin ray integration; and `src/QTAIM.c:2129` initializes the reported `dV_surf` to zero. The article accurately calls for an independent interatomic surface calculation to measure that correction. These checks do not validate the mathematical derivation independently.
- The final paragraph is a scope statement, not a spacetime result. The current basin integration is static: it does not track moving zero-flux surfaces or compute their normal velocity and transport balance. The separate 4D Sylvester classifier in the public API classifies supplied matrices and does not perform that integration. The article now states that extending the static calculation would require independent current and boundary-velocity calculations.
- ACS's primary landing page verifies the title, authors, journal, volume/issue, pages 1096–1109 (2005), and DOI `10.1021/ct0501093` ([ACS article page](https://pubs.acs.org/doi/10.1021/ct0501093)). The landing page and abstract were accessible; the full text was pay-per-view. The draft's citation uses the verified full title. The citation supports the IQA background, not the independent punctured-boundary proof above.
- The article fragment parses under the site's `<article-source>…</article-source>` XML contract. I also checked the article-specific guardrails: no `mathvariant="bold"`, exclamation mark, raw backtick, or `[read]` tag is present.

## Realignment (2026-12-11)

The 1.11.0 realignment tells every page of the site in the same four steps: the calculation supplies the fields; the action gives balance laws that hold for every region and does not choose the regions; the selector postulate (the electron number density J0 in the rest frame of the nuclei) fixes the atoms; the atomic properties, closure and L(Omega) among them, are reported as computed. This section records what changed on this page after the verdict above. That verdict applies to the earlier text.

- **Changes:** One sentence in section 1 says that the basin is the one that the selector fixes, that the proof of the determination theorem assumes a continuously differentiable field, and that the cusp at a point nucleus lies outside it (glossary links).
- Three sentences no longer use "selector" for the zero-flux condition: the interatomic surface is a boundary of the basins that the selector, the electron density, fixes, so the gradient has zero flux through it. The title suffix names AIM.
- **sha256:** before this realignment `9f353e539af053dd07a2599cfd7dcff68a92b572d7f02e7069a3348fb23ee4aa`; after `567d594342817bd8d4157b7554010eb46993b4eb7512f36e327d26b253f823db`.
- Self-checks before submission: the preview build reports 0 problems; no pinned drawing was edited; American spelling (an en_US and en_GB dictionary comparison and a stem search); no "wall"; no quotation; no numeric token differs between the old and the new text.
- full review pending: Gemini, after 2026-12-12 20:48 CST, for sha256 `567d594342817bd8d4157b7554010eb46993b4eb7512f36e327d26b253f823db`. The review package is prepared (old and new page, diff, sources, prompt). The page's status is left for the merge.
