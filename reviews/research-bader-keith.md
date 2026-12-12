# Independent Review: `research-bader-keith` ("Analytical zero-flux surface transport, asymptotic outer-cone closure, and magnetic response: from CSGT to four-component Dirac–Maxwell Theory")

> **Current verdict (2026-12-04, after diff check): passed.** Section 5 is covered by the dated sections at the end; sections 1 to 4 rest on the older review below.

- **Page:** `site/articles/research-bader-keith.html` (`slug: research-bader-keith`, section: `research`)
- **Independent Reviewer:** `b7b2004c-3d8d-4fb9-bb48-9a33337ab7c3` (`Research Papers Independent Reviewer`)
- **Verdict:** **passed** (all reviewer findings remediated and verified)

## 1. Derivations, Benchmarks, & Remediations Verified
1. **Analytical Melnikov zero-flux surface transport (`(B1)`, `(T2)`, `(P1)`):** Verified $u_b = -\partial_3\rho^{(1)}(\mathbf{r}_b)/\lambda_3$, $\|\nabla\rho^{(0)}\|\,du/dl + H_{nn}(l)u(l) = -\partial_n\rho^{(1)}(l)$, initial slope $-\delta\mathbf{u}_3 - \mathbf{K}\delta\mathbf{r}_b^\parallel$, and $\mathrm{H_2^+}$ ($R = 2.00\text{ bohr}$) $|dN_A/dF_z| = 3.8729948\text{ a.u.}$.
2. **Asymptotic solid-angle outer-cone closure:** Verified $q(\Omega_A) = \frac{1}{4\pi}\sum_{B\ne A}\int_{S_{AB}}\mathbf{E}\cdot\mathbf{n}_A\,dS + Q_{\mathrm{mol}}(\omega_\infty^A/4\pi)$, $O(R_\infty^{-1})$ decay of outer-sphere $\mathbf{S}_{\mathrm{IQA}}/(8\pi)$, and equilibrium $\mathrm{HeH^+}$ ($R_e = 1.4634\text{ bohr}$) bridge closure $1.90\times 10^{-6}\text{ Ha}$.
3. **Minimal coupling `(I1)` & Aharonov–Bohm circulation:** Remediated sign of electron ($q = -1$, $\mathbf{D} = \nabla + (i/c)\mathbf{A}$) AB circulation to $\oint \mathbf{v}_{\mathrm{Bohm}}\cdot d\mathbf{l} = 2\pi(m + \Phi/\Phi_0)$ (`ab_ring.py`), distinguished probability current $\mathbf{j}$ from electric charge current $\mathbf{J}_{\mathrm{el}} = -\mathbf{j}$, and qualified off-axis 3D $\mathrm{H_2^+}$ saddle splitting vs nondegenerate two-path AB ring nodal destruction.
4. **CSGT to 4c Dirac $\Lambda_-$ diamagnetism & Citations:** Fixed SVG Pauli paramagnetic factor to `(1/c) A · p`, corrected Keith & Bader (1996) citation to *Can. J. Chem.* **74**, 185 (1996) `[abstract]`, and added Aucar et al. (1999) `[record]` and Komorovský et al. (2008) `[record]`. Strict `ElementTree` XML check passed (`0` errors).

---

## Re-review of new section 5, 2026-12-04

- **Reviewer:** an AI reviewer agent (Claude, Anthropic) that did not write the section. This is not a human review.
- **Verdict: changes required**, mechanical only (edits 1 to 3). No error was found in the numbers or equations of section 5 that were checked; after exactly these edits the page may be marked `passed`.
- **Scope:** the diff against `263d5ab` (section 5, its contents entry, the added "§6.4 (Table 6.1)" locator). Sections 1 to 4 were not re-reviewed; the earlier record above covers them and not section 5.
- **Reviewed text:** SHA-256 of the page `17199a83ddeac98b...`. Library `build/libqtaim.so.1.5.0` built 2026-12-04 04:00:58.
- **Own scripts:** `/tmp/claude-1000/s/316675546563/scratchpad/rev2/` (session scratchpad, not durable).

### Checks

- Equations: dipole partition into charge transfer plus atomic first moments; field derivative into charge-transfer and polarization parts; sign conventions (h + F z, positive dN of the atom at the origin); additivity identity holding for any partition; origin dependence of the charge-transfer part when charge is not conserved. Correct.
- Bader 1990 Table 6.1 (local OCR copy, printed p. 202): LiH, BH, FH rows match; bond lengths follow from mu(CT)/q; section 8.5.4 exists. `[read]` is supported.
- Keith 2007 chapter (local text of Matta and Boyd): Table 3.3 zz totals 128.214, 137.297, -9.083 (sign inferred from the sum, lost in text extraction), analytic 128.487; Table 3.5 zz and isotropic values, experimental -91.6, multiplicity sum -184.448; chapter starts p. 61; eqs. 22 and 28 located. `[read]` is supported.
- Recomputed from own PySCF wavefunctions with the library: HF, BH, LiH field-free rows (72 grid); HF and BH atomic polarizability; H2, H2+, HeH+ field-free and response rows (72 grid); molecular alpha by a five-point stencil (HF 5.7125, HeH+ 1.4677, H2+ 5.0793, H2 6.4455, BH 22.6299); LiH aug-cc-pVTZ own traced N(Li) = 2.087722, ray N = 2.087685 / 1.911906 at grid 96, own traced dN(Li)/dF = 1.325; N(H) = 1.908712 at (144,8,180).
- H2+ uncontracted aug-cc-pV5Z: dN/dF 3.8625, dz/dF 3.5851, alpha 5.0780.
- `qtaim_h2p_lchem_max`: whole mass ladder, hyperfine and quadrupole couplings, HD+ N_D - N_H = +0.0008498 and z = -0.0002921, axial-field rung 4.4565, 3.6619, alpha 5.0776/5.0777; comparison values +0.0006814, -0.0004131 match `MASS_RESPONSE_HANDOFF.md`. Source confirms the linearised d(rho)/d(eta) = 0 surface, N1 = 1 - N2, E2 = total - E1, empirical coefficients, and the QED scope wording.
- All rows of tables 5.1, 5.2, 5.3, 5.5 and the step-size check were compared with the author's `bkz.json` (rerun with the rebuilt library; the older `bk.json` is superseded) and agree. H2O and H2CO were checked against that file only, not recomputed.
- No magnetic-response routine appears in the public header, as section 5.7 states.
- No statement in section 5 relies on `qtaim_integrate_basins_zero_ode`.
- XML: all `math`, `svg` blocks parse; no `mathvariant="bold"`, `!` or raw backtick outside code.
- LiH large grids reproduced: N(H) = 1.911906, 1.908712, 1.909577, 1.910593 at 96, 144, 192, 288 polar angles (no monotone trend); N(Li) = 2.087683 to 2.087685.

### Required edits

1. Replace "This section was added after the review of this page and has not itself been independently reviewed." by "This section was reviewed by an AI reviewer agent on 2026-12-04."
2. Guardrail (pre-existing): close the description meta tag as `.../>`.
3. Guardrail (pre-existing, in the unchanged SVG; `#rrggbb` only): replace `var(--fg)` by `#18202a`, `var(--muted)` `#56626e`, `var(--rule)` `#d5dce3`, `var(--surface)` `#ffffff`, `var(--inset)` `#f7f9fb`, `var(--cm)` `#2459a6`, `var(--charge)` `#b8342a`, `var(--diff)` `#0d7a83` (light-theme values of `site/article.css`; give the figure an opaque background if it has none).

### Recommended, not required

- Section 5.3 step-size check: add BH. Its molecular alpha is 22.6406 at F = 0.002 and 22.6299 from a five-point stencil with step 0.0005.
- The earlier record's "strict ElementTree XML check passed" did not cover the unclosed meta tag.

## Diff check of the applied edits, 2026-12-04 (AI reviewer agent)

- Edits 1 to 3 are applied: review sentence replaced, description meta self-closed, SVG colours now hex; `math`, `svg` and meta blocks parse. SHA-256 of the page `533f5d218d4a10d3...`. No recomputation.
- **Verdict: passed.**

## Update of sections 5.4 and 5.6 for libqtaim 1.7.1, 2026-12-05: reviewed

Drafted by an AI agent (Claude, Anthropic). `review.status` was not changed. Reviewed the same day; see below.

- Changed: the version and review sentences of section 5; section 5.4 (caption, ray, traced-surface and summit rows,
  text below the table); section 5.6 (first paragraph, table, the two paragraphs below it); the third audit notice of
  this page in `site/audit-notices.json`.
- Library: tag `v1.7.1` (ba9399b), clean export, Release build.
- Inputs: the page's own wavefunctions, `build/handoff/pages-2026-12-04/w2/`, byte-identical copies (sha256 prefixes:
  `H2+_2_+0.0020` 41e783d99afde5ad, `H2+_2_-0.0020` 9ae3d61fc95ef743, `H2+5Z_2_+0.0020` ad4a8f7d7d97c3e0,
  `H2+5Z_2_-0.0020` 5a1ea099dab0123a).
- Ray rows: `qtaim_integrate_basins_sym` (every atom integrated), no IQA, grid (96, 8) with 180 radial points:
  |dN/dF| 3.744153 (aug-cc-pVQZ) and 3.862254 (uncontracted aug-cc-pV5Z) at F = 0.002; |dz/dF| 3.28477 and 3.58515. The
  (72, 8) grid gives 3.744152 on aug-cc-pVQZ. Polarizabilities are PySCF dipoles of the same files, not recomputed.
- Traced-surface rows: a port of the page's `ias.py` run on 1.7.1: 3.74402 and 3.86219, |dz/dF| 3.28477 and 3.58515,
  equal to the saved values.
- Summit: `qtaim_h2p_lchem_max_diag` at R = 2.00. Axial rung at F = 0.001, 0.002, 0.004: |dN/dF| 3.8741096, 3.8739763,
  3.8734433 (Richardson 3.874154 from either pair), |dz/dF| 3.6619048, 3.6619437, 3.6620991, alpha 5.0776490,
  N1 + N2 - 1 = -1.7e-13. Zero-field ladder without the diagonal-correction and three-body flags, moments, and atomic
  energies with the finite-size and radiative flags as printed in section 5.6 (E_IQA sum minus total 5.2e-13). With
  `MASS_DBOC` or `NUCLEI_3B` the total is NaN; HD+ with `NUCLEI_3B` returns NaN populations and bond point.
- Statements about the code were checked against `src/qtaim_h2p_lchem.c` and `include/QTAIM.h` at the tag and the
  message of commit 0f66d01. The scripts are kept outside the repository.
- Not recomputed: sections 1 to 4, 5.1 to 5.3, 5.5 and 5.7 (still libqtaim 1.5.0 where they say ours). Section 5.1's
  sentence on the ray rule describes 1.5.0.

2026-12-05, independent review of the update of sections 5.4 and 5.6 (reviews/site-171-summit-2026-12-05.md), with that review's changes (the ray rule of 5.1 stated as that of 1.5.0; the summit rows no longer called finite-mass): passed. Re-run on the 1.7.1 sources: both ray rows with their bond-point shifts and polarizabilities (from the library's own moments), the traced-surface rows with an independent trace and quadrature (3.744020 and 3.862181), the summit fields and extrapolation, the energy ladder, couplings, atomic energies and the cases returning NaN (the NaN cases also on 1.6.0). Not covered: sections 1 to 4, 5.1 to 5.3, 5.5 and 5.7, the quoted libqtaim 1.5.0 values, and citations.

2026-12-05: references to the spine page follow its new title, "Bader's atoms and Schwinger's action principle".
Checked independently (reviews/site-retitle-2026-12-05.md).


## 2026-12-07 audit correction (source correction; not a pass)

The unsupported H₂⁺ response and HeH⁺ closure outputs are withdrawn; the old-surface libqtaim 1.5.0 results are separated from the reviewed 1.7.1 rows; LiH incomplete topology, unconverged hydrogen moments, and HeH⁺ charge discrepancies are scoped. This source correction does not independently re-review sections 1–4 or the remaining citations; the page remains in review.

## Realignment (2026-12-11)

- **Status:** full review done on 2026-12-11 by the Wolfram AI (section "Full review (2026-12-11)" below); Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items: PASS (section "Full review (2026-12-11)" below). The realignment was made by Claude (Sonnet 5.5); the reviewer is an AI of a different family, not a human. The page status in `site.json` is left for the coordinator to set at the merge.
- **Page:** `site/articles/research-bader-keith.html`, sha256 `8fdc5bd3c00f34982975d1ff38ca50cced190662b0383086faee8311b4ff7a5c`. Before the realignment (commit `56981f8`): `7eaebd9e2e4e90f7b6275116d0c6c8f9846b5a356976f2babdae7359027fa983`.
- **Class:** framing, because the opening is rewritten as one neutral question that places the page in the argument (the calculation supplies the fields; the action gives balance laws for every region; a selector, the selector postulate, chooses the atoms; the atomic properties follow). It is therefore not eligible for the quick diff check.
- **Changes:**
  - Opening: one neutral question (which parts of the response theory of atoms in molecules rest on finite-field differences, bounded-basin surface assumptions or nonrelativistic Pauli kinematics), then one sentence that places the page in the argument: the atoms are the basins of the density (the selector postulate in its nonrelativistic form), bounded by zero-flux interatomic surfaces that move when a perturbation changes the density; the atomic properties are integrals over the basins, with closure reported as computed. "Landmark" removed; "Here we revisit" became "This page revisits".
  - Spelling: `labelled` became `labeled`, `towards` became `toward`.
  - Terms: QTAIM became AIM in the title suffix and the footer (no other body occurrence).
  - Figure (compiled TikZ): the quotation marks around Diamagnetism became `Diamagnetic part`. The TikZ source, the inline SVG, the hash in `site/figures/figures.json` and the compiled SVG were changed together.
  - Reference: the chapter title (Keith 2007) is printed without quotation marks.
- **Numbers:** None added or changed (no difference in the numeric tokens of the visible text). (Method: the numeric tokens of the visible text, including formulas and figure text, of the base page and the new page were compared.)
- **Self-checks:** Preview build (`python3 tools/build_site.py --preview`) reports 0 problems; the source parses as XML (the build checks it and its list of forbidden terms). No raw backtick or mathvariant added, no exclamation mark added, every contents anchor resolves, and every link into the glossary (`#selector`, `#determination`) resolves. American spelling: none of the usual British forms left (`labelled`, `centre`, `towards`, `normalisation`). The visible text was read word by word against the base commit.
- **Independent review before the pause:** none was run for this page.
- **For the reviewer:**
  - The new sentence in the opening (selector postulate in its nonrelativistic form; zero-flux interatomic surfaces that move with the perturbation).
  - The page's earlier record (above) lists the withdrawn numbers and the data that were unavailable; that did not change.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 2. **Final verdict:** PASS. The final round read the page with sha256 `8176be466eac3c615dfd82eaab461e4aead5cbed58dd39128696cba12ed0e4f1`.
- **Page after the review:** sha256 `458f55e841239bac0d172f2ef2f4411f1a0acc606c00e19791fbe1ebae94c587` (edits after the final round, and after the second read, are listed below).
- **Reviewer:** an AI reviewer (gpt-5-mini through Wolfram AI Access, `LLMSynthesize`, run with the maintainer's driver `pagereview.wl`), a different model family from the author's and independent of the author. Not a human review. The inlined package: the page as it stood, the page before the realignment, the changes, the record before the realignment, the register of postulates, the determination theorem, the passed glossary, the page-specific sources, and the author's prompt (the message and the writing rules).
- **Could not check:** It cannot open links or run commands. It checks numbers only against the data inlined in the package, so numbers without data in the package (for example values from the archived runs outside this repository) were not checked; it does not see the cited sources, so citations were checked only as far as the model knows them; it does not build the Lean files or the site.
- **Round 1** (page sha256 `1aeaf0a43db42c7e775bcbd0ee95925f4b30ccf35c3e5e666613d34d6fdc140a`; verdict CHANGES REQUIRED (one BLOCKING group A finding, applied)):
  - Math check M1 to M12: the first-order bond-saddle shift, the surface transport equation, the frozen-basin and surface-shift terms of the population response, the Gauss-law form of the charge with the asymptotic cone fraction, the kinetic identity G - K = (1/4) times the Laplacian, the gauge-invariant current and the Dirac current were re-derived without error. **Disposition:** No change.
  - A1 (BLOCKING): the opening gives J^0 and the frame but not the determination theorem. **Disposition:** Applied: the opening says that the gradient-flow basins are fixed up to measure zero under the stated hypotheses (the determination theorem).
  - A2 (non-blocking): "The basins are bounded by zero-flux interatomic surfaces" is unconditional, although the page treats the open basins of the exterior and the asymptotic cone. **Disposition:** Applied: "separated by" replaces "bounded by".
  - A3 (non-blocking): write "Atoms in molecules (AIM) are the basins" instead of "The atoms are the basins". **Disposition:** Rejected: the preceding sentence of the opening already names the quantum theory of atoms in molecules.
  - B1, B2, C1 to C3: verified identities and the Gauss-law closure; the stationarity argument of the maintainer's note, the withdrawn closure value and the Lean statements cannot be checked here. **Disposition:** No change.
- **Round 2** (page sha256 `8176be466eac3c615dfd82eaab461e4aead5cbed58dd39128696cba12ed0e4f1`; verdict PASS):
  - Math check M1 to M10: all re-derived without error. **Disposition:** No change.
  - A1 (non-blocking): the opening sentence is dense; name the register entry of the postulate and drop the colon. **Disposition:** Rejected: the writing rules ask for names and not codes, and the reviewer finds the sentence scientifically correct.
  - B2, B3, C4 to C6: informational or not checkable here (the withdrawal notices, the library run of version 1.7.1 with its field derivative values, the Bethe-logarithm table and the Aharonov-Bohm statements). **Disposition:** No change.
- **Narrowing of a claim's scope (the coordinator's ruling of 2026-12-11):** after the review, the clause of the opening that said the basins are Bader's zero-flux atoms for the clamped-nuclei densities of this page was replaced by this sentence: "The theorem's smoothness hypotheses exclude the cusps of point nuclei, so for the clamped point-nucleus densities of this page the identification with Bader's zero-flux atoms is the expected case, not a proved one." The identification was stated as a fact and is now stated as the expected case, not a proved one; the change adds no formula and no number. The reason is the register (F1: point nuclei give cusps that smooth-function theorems exclude) and the glossary entry on the determination of the atoms (the theorem is stated for a continuously differentiable, bounded, Lipschitz gradient field). The reviewer has not read the narrowed page.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items.** Rounds: 2. Final verdict: PASS. Page sha256 read in the final round: `9d613be6c518e25b3a66c08c577621a028c67b92a0c0008714b85e3a150dd840`. Done under the maintainer's decision of 2026-12-11 that no review waits for Gemini or Codex; it replaces the planned Gemini recheck. The reviewer received the page text, the changes, the register, the Lean files, the glossary and the evidence files named in each item; it cannot run commands or open links.
  - Round 1 (page sha256 `f1a59eff33d0565bf8e3d1315f7ae6d9258743a3f0fb807a4bc98b331ea63571`; verdict CHANGES REQUIRED (one BLOCKING finding, applied)):
    - F1 (the narrowed sentence of the opening): NOT CONFIRMED. The first clause is supported (register F1, the glossary, SelectorDetermination.lean). The second is not: the wavefunctions of the page come from PySCF with Gaussian basis sets, which are smooth at the nuclei, so the cusps are not the reason for "expected, not proved".
    - A1 (BLOCKING, from F1): the sentence gives the cusps as the reason for every density of the page. **Disposition:** Applied: the sentence is split. The smoothness hypotheses exclude the cusps of point nuclei; the Gaussian wavefunctions of the page are smooth at the nuclei, but the theorem's other hypotheses (such as that gradient paths from almost every point end at a maximum) are not shown on the page for any density; so for the clamped-nuclei densities of the page the identification with Bader's zero-flux atoms is the expected case, not a proved one. The reviewer's longer replacement was not used.
    - B1, B2 (state the nuclear model and the basis; point out that the densities are smooth): the page says only that its wavefunctions come from PySCF. **Disposition:** Not applied; the new sentence says that the Gaussian wavefunctions are smooth at the nuclei.
    - C1: the inputs and run records are not in the package. **Disposition:** No change.
  - Round 2 (page sha256 `9d613be6c518e25b3a66c08c577621a028c67b92a0c0008714b85e3a150dd840`; verdict PASS):
    - F1 (the changed sentences): CONFIRMED. The first clause is supported by the register and the glossary; the second and third follow, since the package shows no per-density check of the other hypotheses.
    - A1 (non-blocking): "end at a maximum" is imprecise: the Lean file and the glossary label basins by peaks, and a peak need not be a maximum. **Disposition:** Applied after the round and not read again: "end at a peak (a critical point with no direction of positive curvature)".
    - B2 (the summit routine uses a non-Gaussian basis): the sentence on the Gaussian wavefunctions could be read as excluding it. **Disposition:** Not applied: the sentence speaks of the Gaussian wavefunctions only, and its conclusion covers every density ("for any density").
    - B3 (name the unverified hypotheses): informational. **Disposition:** Not applied ("such as").
    - C4: whether any computed density satisfies the hypotheses is not shown in the package. **Disposition:** No change.
