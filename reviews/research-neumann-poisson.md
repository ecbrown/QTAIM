# Independent Review: `research-neumann-poisson` ("Fast 3D/2D prolate Neumann–Poisson fields: why they were developed, how they work, and what they accelerate")

- **Page:** `site/articles/research-neumann-poisson.html` (`slug: research-neumann-poisson`, section: `research`)
- **Code & Data Cross-Checked:** `tools/research/h2p_bo_eto.py` (`ProlateNeumannPoissonM0`), `tools/research/hehp_bo_eto.py` (`ProlateNeumannPoissonMultiM`), `tools/research/_bo_eto_iqa_fast.c` (`rfwb` commit `1b8b63b`), `build/papers/h2p-bo-eto-2026-12-01/gates.json`, and `build/papers/hehp-bo-eto-2026-12-01/gates.json`
- **Verdict:** **passed**

## 1. Mathematical & Numerical Re-derivation

1. **Two-Center Prolate-Spheroidal Jacobian & Cusp Regularization:**
   - Verified $\xi = (r_A + r_B)/R \in [1, \infty)$, $\eta = (r_A - r_B)/R \in [-1, 1]$ for foci at $\mathbf{R}_A = \mathbf{0}$ and $\mathbf{R}_B = R\hat{\mathbf{z}}$, with $r_A = (R/2)(\xi + \eta)$, $r_B = (R/2)(\xi - \eta)$, and $d^3\mathbf{r} = (R/2)^3 (\xi^2 - \eta^2)\,d\xi\,d\eta\,d\phi = (R/2)\,r_A r_B\,d\xi\,d\eta\,d\phi$, analytically smoothing both Kato nuclear cusps. **Verdict: exact.**
2. **Neumann Green's-Function Prefactor $c_{\ell m}$ & Analytical Electric-Field Derivative:**
   - Re-derived $\int_0^{2\pi} e^{i m \phi'} e^{i m (\phi - \phi')}\,d\phi' = 2\pi e^{i m \phi}$ multiplied by $(2/R) \cdot (R/2)^3 = (R/2)^2$, yielding $c_{\ell m} = (2\pi)(R^2/4)(2\ell + 1)[(\ell - m)!/(\ell + m)!]^2 = (\pi R^2 / 2)(2\ell + 1)[(\ell - m)!/(\ell + m)!]^2$ in unsigned Hobson conventions (`P_eta = (-1)^m lpmv`, `Q_xi = (-1)^m lqmn`), matching `hehp_bo_eto.py` lines 666–670 bit-for-bit.
   - Verified exact cancellation of Leibniz endpoint terms $+Q_\ell^m(\xi) P_\ell^m(\xi) h_{\ell m}(\xi) - P_\ell^m(\xi) Q_\ell^m(\xi) h_{\ell m}(\xi) = 0$ in $dV_{\ell m}/d\xi$, avoiding finite-difference differentiation noise. **Verdict: exact.**
3. **Focal Mapping, Vandermonde Sub-Panels, Multipole Guard, & Measured Benchmarks:**
   - Verified $\xi = 1 + y^2$ ($d\xi = 2y\,dy$) across the 7 panels (`[0, 0.12] .. [3.55, 6.20]`, $n_p = 18$, $n_\eta = 52 \implies 6,552$ meridian nodes, $\ell_{\max} = 38$, $m_{\max} = 6$), 12-point Gauss–Legendre intra-panel Vandermonde splitting, 1D barycentric Lagrange evaluation, and exterior multipole guard ($y > 6.20 \implies \xi > 39.44$, asymptotic series for $\xi > 500$).
   - Cross-checked every numerical figure in Table 1 against live benchmark outputs (`71` modes = `1` density + `70` Full-CI cumulant modes at $R_e = 1.463354\text{ bohr}$; `2.87 s` build + `0.183 s` 10k-point eval = `3.05 s` vs `330–1,292 s` 6D toroidal $\implies 110\times\text{–}420\times$ speedup; `~11 s` 9-point `patch-surf` tightening $R = 1.00$ bridge from $3.42\times 10^{-4}\text{ Ha}$ to $5.22\times 10^{-6}\text{ Ha}$; $\max |V_{ee}^{\mathrm{spec}} - V_{ee}| = 2.25\times 10^{-5}\text{ Ha}$; $\mathrm{H_2^+}$ bridge $7.66\times 10^{-10}\text{ Ha}$; $\mathrm{HeH^+}$ $R_e$ bridge $1.90\times 10^{-6}\text{ Ha}$ / $1.47\times 10^{-8}\text{ Ha}$ and covalent window $\le 6.11\times 10^{-6}\text{ Ha}$).

## 2. Citations & Markup Audit

- **Citations Checked:** Neumann (1848) `[record]`; Hobson (1931) `[record]`; Rüdenberg (1951) `[record]`; Kato (1957) `[record]`; Löwdin & Shull (1956) `[record]`; Berrut & Trefethen (2004) `[read]`; Blanco, Martín Pendás & Francisco (2005) `[record]`; Bader (1990) `[read]`; Pachucki (2012) `[read]`.
- **Markup & Hygiene Audit:** Strict `ElementTree` XML check passed on all `<math>` and `<svg>` blocks (`0` errors); `0` exclamation marks, `0` scientist first names in prose, downstairs `BO` subscripts, and `Oviedo IQA` / `QTAIM IQA` naming verified.


## 2026-12-07 audit correction (source correction; not a pass)

Finite ETO expansions are described as approximating the nuclear cusp; the HeH⁺ pair-repulsion difference is withdrawn pending reproducible recheck, and the diatomic examples are not used to claim that 6D pair integration can be retired for polyatomics. This source correction is not a new independent pass; the page remains in review.

## Realignment (2026-12-11)

- **Status:** full review pending: Gemini, after 2026-12-12 20:48 CST. The realignment was made by Claude (Sonnet 5.5) and has had no independent review. The page status in `site.json` is left for the coordinator to set at the merge.
- **Page:** `site/articles/research-neumann-poisson.html`, sha256 `e0d67cee86d481f716c238b1d8cd51a6b41b6fe76dd9b830895eac3c80ce9fb3`. Before the realignment (commit `56981f8`): `d5400c53efbd991fba54f8347ec99d0312a7b1e1ba256ae7ca51f4e1b7526473`.
- **Class:** framing, because the opening is rewritten as one neutral question that places the page in the argument (the calculation supplies the fields; the action gives balance laws for every region; a selector, the selector postulate, chooses the atoms; the atomic properties follow). It is therefore not eligible for the quick diff check.
- **Changes:**
  - Opening: one neutral question (which method gives the electrostatic potential and field of the density and of dozens of correlated exchange-correlation cumulant modes quickly enough for IQA in three dimensions), then one sentence: the atoms are the zero-flux basins of the density, IQA assigns an energy to each, and closure is reported as computed, not forced. `our` became `the` in the last sentence; the IQA link moved to its first mention.
  - Figure (compiled TikZ): the label `near-IAS split` became `near-boundary split`. The TikZ source, the inline SVG, the hash in `site/figures/figures.json` and the compiled SVG were changed together; the rendered label fits its panel.
  - Terms: QTAIM became AIM (title suffix and footer).
- **Numbers:** None added or changed. (Method: the numeric tokens of the visible text, including formulas and figure text, of the base page and the new page were compared.)
- **Self-checks:** Preview build (`python3 tools/build_site.py --preview`) reports 0 problems; the source parses as XML (the build checks it and its list of forbidden terms). No raw backtick or mathvariant added, no exclamation mark added, every contents anchor resolves, and every link into the glossary (`#selector`, `#determination`) resolves. American spelling: none of the usual British forms left (`labelled`, `centre`, `towards`, `normalisation`). The visible text was read word by word against the base commit.
- **Independent review before the pause:** none was run for this page.
- **For the reviewer:**
  - The sentence on closure: the page's own third card describes the unforced additivity check; the withdrawn row of the table is unchanged.
