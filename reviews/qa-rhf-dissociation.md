# Independent Review: `qa-rhf-dissociation` ("Why does stretching a covalent bond require the correlated pair cumulant ρ_xc?")

- **Page:** `site/articles/qa-rhf-dissociation.html` (`slug: qa-rhf-dissociation`)
- **Reviewed `rfwb` Commit:** `e9c8528` (`spec/iqa-tutorial.md`)
- **Verdict:** **passed**

## 1. Derivations Re-derived Step by Step

1. **Pair Cumulant Decomposition & Hole Sum Rule:**
   - Verified $\rho_2(\mathbf{r}_1, \mathbf{r}_2) = \rho(\mathbf{r}_1)\rho(\mathbf{r}_2) + \rho_{\mathrm{xc}}(\mathbf{r}_1, \mathbf{r}_2)$, $V_{ee} = \frac{1}{2}\iint (\rho_2/r_{12})\,dV_1 dV_2$, and $\int \rho_{\mathrm{xc}}(\mathbf{r}_1, \mathbf{r}_2)\,dV_2 = -\rho(\mathbf{r}_1)$ from $\int\rho\,dV = N$ and $\iint\rho_2\,dV_1 dV_2 = N(N - 1)$. **Verdict: exact.**
2. **Stretched Singlet $\mathrm{H}_2$ ($R \to \infty$): RHF vs. Correlated Cumulant Modes:**
   - Verified singlet RHF ($N = 2$): $\rho_{\mathrm{xc}}^{\mathrm{RHF}} = -\frac{1}{2}\rho\otimes\rho \implies \rho_2^{\mathrm{RHF}} = +\frac{1}{2}\rho\otimes\rho$, H $1s$ self-Coulomb integral $\iint \rho_{1s}(1)\rho_{1s}(2)/r_{12}\,dV_1 dV_2 = \frac{5}{8}\text{ Ha} = 0.625\text{ Ha}$, spurious intra-atomic $V_{ee}^{AA,\mathrm{RHF}} = \frac{1}{4}\cdot\frac{5}{8} = \frac{5}{32}\text{ Ha} = +0.15625\text{ Ha}$, and $\delta^{\mathrm{RHF}}(A,B) = 1$.
   - Verified normalized correlated spatial state $\Psi_{\mathrm{spatial}} = c_g\sigma_g\sigma_g - c_u\sigma_u\sigma_u$ ($c_g, c_u \to 2^{-1/2}$, $c_g^2 + c_u^2 = 1$): $-\frac{1}{2}(\rho_A + \rho_B)^2 - \frac{1}{2}(\rho_A - \rho_B)^2 = -\rho_A\rho_A - \rho_B\rho_B$, restoring $V_{ee}^{AA} \to 0$, $E^A \to -0.5\text{ Ha}$, $V_{\mathrm{xc}}^{AB} \to 0$, and $\delta_{\mathrm{cum}}(A,B) \to 0$. **Verdict: exact.**

## 2. Numbers, Citations, & Markup Audit

- **Numbers Checked:** `5/8 Ha`, `5/32 = +0.15625 Ha`, `-0.5 Ha`, `-1/2`, `1` — all exact analytical constants.
- **Citations Checked Against `rfwb/spec/`:** Francisco, Martín Pendás & Blanco, *J. Chem. Phys.* **126**, 094102 (2007) `[abstract]`; Martín Pendás & Francisco, *J. Chem. Theory Comput.* **15**, 1079 (2019) `[abstract]`.
- **Findings & Resolution:** Removed redundant $2^{-1/2}$ factor in $\Psi_{\mathrm{spatial}} = c_g\sigma_g\sigma_g - c_u\sigma_u\sigma_u$; replaced `≈` with exact `=` for `5/32 Ha = +0.15625 Ha`; upgraded MathML bold vectors to Unicode Mathematical Bold (`48` `<math>` blocks strict XML valid).

## Realignment (2026-12-11)

Realigned to the 1.11.0 message: the calculation supplies the fields; the action gives balance laws for every region and does not choose the regions; the selector determines the atoms (the selector postulate); the atomic properties, closure and L(Ω) among them, are reported as computed.

- **Page:** `site/articles/qa-rhf-dissociation.html`, sha256 `3ff9cb49f422dac215f1510a3ccc81b29c351debf446d0f88755011faf5123e0`. Before realignment, at dev-1.11.0 `56981f8`: `ad2acfda2a386e1b1b0a6075dc3b6ed94911a43fbbb3eeb03de063265e0dcca6`.
- **Changed:** The opening question no longer presupposes that stretching a bond requires the cumulant; it asks what the correlated pair cumulant contributes to the atoms of a stretched covalent bond. The lede says that V_ee is divided among the atoms, the basins of the electron density, and section 2 says the 1s orbitals reside in those basins. Plug and chug, Now plug in, an exclamation mark and the meta description's plug-and-chug removed; AIM for QTAIM.
- **Not changed:** Every equation, number (5/8 Ha, 5/32 Ha = 0.15625 Ha, −0.5 Ha, 50% ionic contamination) and both references.
- **Author checks:** `python3 tools/build_site.py --preview` reports 0 problems; the source parses as XML. Against the base, the numeric tokens, the MathML blocks, and the `<svg>`, `<script>`, `<style>` and `<table>` blocks were compared: numeric tokens and all MathML blocks are identical. No `wall`, exclamation mark, British spelling, rhetorical question other than the opening, or `QTAIM` for the method remains in the prose.
- **Independent review:** full review done by the Wolfram AI, see the entry below
- **Status:** `review.status` in `site.json` is not changed by this entry.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 2. **Final verdict:** PASS, no blocking finding (round 2). **sha256 of the page the final round read:** `3ff9cb49f422dac215f1510a3ccc81b29c351debf446d0f88755011faf5123e0`.
- **Reviewer's inputs:** Final round (round 2): the prompt; the page as readable text and as HTML; the page before realignment as readable text and as HTML; the diff, raw and readable; the record before and after the Realignment entry; and 20 shared files: AGENTS.md, the glossary (readable text), the surface naming, the HANDOFF Part 11 notes, the Lean files POSTULATES.md, STANDARD.md, SelectorDetermination.lean, approvals.json, and the readable text of the pages bg-punctured-greens, bo-spine, conventions, essay-simplest-first, iqa-model, qa-q021-boundary-laws, research-lagrangian-ga44, research-lchem-subsystem-horizons (with the review record of iqa-model), and the HTML of bg-punctured-greens, essay-simplest-first, research-lagrangian-ga44. Not given to the reviewer: lean/HEADLINES.md; the HTML of the glossary and of the pages bo-spine, conventions, iqa-model, qa-q021-boundary-laws, research-lchem-subsystem-horizons (the readable texts were given). Earlier rounds read the same files. The outputs of every round are kept with the review package.
- **Round 1** (page sha256 `6a85ee5789910c7909fa448878542ceba4b935786c143e39eab8395208f330cd`): PASS.
  1. The notation c_g, c_u → 2^(−1/2) reads as a limit and should state equal coefficients c_g = c_u = 2^(−1/2). Minor. **Disposition:** Rejected: the arrow is the limit R → ∞ of the exact correlated state, whose coefficients are not equal at finite R. The equation is unchanged by the realignment, and the earlier review verified it.
  2. The lede phrase half an electron's worth of spurious self-repulsion is colloquial. Minor. **Disposition:** Applied in part: the phrase is removed and the lede now says a spurious self-repulsion on each separated atom. The proposed replacement, which states the quantity as the self-repulsion of half an electron, is not used: the quantity (5/32 hartree on each H atom) is derived in section 2.
- **Round 2** (page sha256 `3ff9cb49f422dac215f1510a3ccc81b29c351debf446d0f88755011faf5123e0`): PASS. No findings.
- **Not checked by the reviewer:** The reviewer reads only the text inlined into its prompt. It cannot open links or run commands, so it did not run the Lean proofs, the C library or any script, and it did not open the cited publications; it checks numbers only against data in the package, and the package holds no wavefunction or run data. Citations were taken as the page states them.
- **Gemini recheck:** not required, because the realignment added or changed no mathematics: it changed the wording of the opening question and the lede, named the atoms as the basins of the electron density, and removed a loose phrase; no equation or number was changed.
- **Status:** `review.status` in `site.json` is not changed by this entry.
