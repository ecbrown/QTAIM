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

- **Status:** full review done on 2026-12-11 by the Wolfram AI (section "Full review (2026-12-11)" below); Gemini recheck: after 2026-12-12 20:48 CST (the opening's claim about Bader's atoms was narrowed after the review). The realignment was made by Claude (Sonnet 5.5); the reviewer is an AI of a different family, not a human. The page status in `site.json` is left for the coordinator to set at the merge.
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

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 1. **Final verdict:** PASS. The final round read the page with sha256 `a4db5d086bf88dc0a8923597177930a477c957f41697fde0ad4ed087c6f3600b`.
- **Page after the review:** sha256 `93f2caaf0c5593e8d0378bbc8bec4b35c21a3809041c1829cb836d9db31ebb08` (edits after the final round are listed below).
- **Reviewer:** an AI reviewer (gpt-5-mini through Wolfram AI Access, `LLMSynthesize`, run with the maintainer's driver `pagereview.wl`), a different model family from the author's and independent of the author. Not a human review. The inlined package: the page as it stood, the page before the realignment, the changes, the record before the realignment, the register of postulates, the determination theorem, the passed glossary, the page-specific sources, and the author's prompt (the message and the writing rules).
- **Could not check:** It cannot open links or run commands. It checks numbers only against the data inlined in the package, so numbers without data in the package (for example values from the archived runs outside this repository) were not checked; it does not see the cited sources, so citations were checked only as far as the model knows them; it does not build the Lean files or the site.
- **Round 1** (page sha256 `a4db5d086bf88dc0a8923597177930a477c957f41697fde0ad4ed087c6f3600b`; verdict PASS):
  - Math check M1 to M13: all re-derived without error: the prolate-spheroidal coordinates and volume element, the Kato cusp slope, the regrouping that removes the 1/r_A^4 term, the azimuthal separation, the Legendre projection, the radial Green representation with its derivative (the boundary terms cancel), the substitution xi = 1 + y^2 and the far-field switch; the timing (0.183 s for 10,000 points and 71 modes) is not checkable here. **Disposition:** No change; no number was added or changed by the realignment.
  - A1 (non-blocking): say that the action supplies balance laws for every region while the selector postulate defines the atoms. **Disposition:** Rejected: the page concerns the solver for the potential and the field; the status of the action is stated once, on the hub page.
  - A2 (non-blocking): the figure text "near-boundary split" should read "near-interatomic-surface split". **Disposition:** Rejected: boundary is one of the three terms the site allows (interatomic surface, zero-flux surface, basin boundary); the figure text was already changed from the abbreviation.
  - A3 (non-blocking): add a sentence on the action to the opening. **Disposition:** Rejected: same reason as A1.
  - B1 to B4, C1 to C4: informational or not checkable here: the coordinate identities and the Green representation are correct as stated; the timings, the withdrawn HeH+ pair-repulsion comparison, the link targets and the bibliography cannot be checked from the package. **Disposition:** No change.
- **Narrowing of a claim's scope (the coordinator's ruling of 2026-12-11):** after the review, the clause of the opening that said the basins are Bader's zero-flux atoms for the clamped-nuclei densities of this page was replaced by this sentence: "The theorem's smoothness hypotheses exclude the cusps of point nuclei, which the exponential-type-orbital densities of this page approximate, so for the clamped point-nucleus densities of this page the identification with Bader's zero-flux atoms is the expected case, not a proved one." The identification was stated as a fact and is now stated as the expected case, not a proved one; the change adds no formula and no number. The reason is the register (F1: point nuclei give cusps that smooth-function theorems exclude) and the glossary entry on the determination of the atoms (the theorem is stated for a continuously differentiable, bounded, Lipschitz gradient field). The reviewer has not read the narrowed page.
- **Gemini recheck:** after 2026-12-12 20:48 CST (the opening's claim about the identification with Bader's atoms was narrowed after the review; check the new sentence against the register (F1) and the glossary entry on the determination of the atoms).
