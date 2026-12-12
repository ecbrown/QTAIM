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

- **Status:** full review done on 2026-12-11 by the Wolfram AI (section "Full review (2026-12-11)" below); Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items: PASS (section "Full review (2026-12-11)" below); Codex full review (2026-12-11): gpt-6-astra ultra, two rounds, the findings of both applied (section "Full review (2026-12-11): Codex gpt-6-astra ultra" below); a third Codex round was not run (quota); third read (2026-12-11): Wolfram AI, gpt-5.4, PASS (section "Third read (2026-12-11)" below). The realignment was made by Claude (Sonnet 5.5); the reviewer is an AI of a different family, not a human. The page status in `site.json` is left for the coordinator to set at the merge.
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

## Full review (2026-12-11): Codex gpt-6-astra ultra

- **Rounds:** 2. **Final verdict:** CHANGES REQUIRED. The final round read the page with sha256 `d6b72c18daee2ffd24aa563dda41cbf30185efbb21f1f1686ff7be285e5725c8`.
- **Page after the review:** sha256 `68d01faecf4ed45ffc1fe86a29f4d8a385396e4ab593846b0822b4ddb5bf4e02` (edits after the final round are listed below).
- **Reviewer:** Codex (model gpt-6-astra, reasoning effort ultra), run read-only through the maintainer's script `codex_submit.sh` on a scratch copy of the review package: the page, the page before the realignment, the changes, the record before the realignment, the sources, the register, the glossary and the author's computations. A model family different from the author's; not a human review. The prompt asked for an independent re-derivation of the mathematics (including, on the hub, the three corrected scorecard rows, the signed divergence theorem, the Frobenius remark and the stationarity paragraph; on the Ehrenfest page, the force identity with the factor 2), for the numbers against the data, and for the citations, with the verdict PASS or CHANGES REQUIRED and numbered findings. The reviewer could read the research tree and run read-only commands.
- **Could not check:** The data behind the withdrawn transport and HeH+ closure benchmarks; the raw outputs of the LiH high-angular-grid series; the full paper of Cioslowski and Stefanov (the characterization "variational prolate-spheroidal trial-surface approach" is unchecked); the deployed destinations of the ladder, research, spine and critical-point pages.
- **Round 1** (page sha256 `458f55e841239bac0d172f2ef2f4411f1a0acc606c00e19791fbe1ebae94c587`; verdict CHANGES REQUIRED):
  - A1 (F1: the peak, and the cusp-bearing densities): The theorem's smoothness hypotheses exclude cusps; Gaussian expansions are smooth but the remaining hypotheses are not verified. **Disposition:** Applied: the definition of a peak at positive density; the sentence on the unverified hypotheses (reworded in round 2, A1).
  - A2 (the opening question and the historical framing): The new question reinforces an unsupported account of prior limitations. **Disposition:** Applied: the question is "How are atomic response properties expressed through density changes and moving interatomic surfaces?"; the account of four pillars is replaced by a list of topics.
  - A3 ("recovers CSGT" and "defines the origin-independent relativistic counterpart"): The proposal status was to be retained. **Disposition:** Applied: the relativistic construction is a proposed route; the label "Proposed RMB/distributed-origin construction." (figure and text).
  - B1 (the transport equation is degenerate at the bond point): Not "non-singular"; the signs are right. **Disposition:** Applied: "a regular singular endpoint"; boundedness selects the solution.
  - B2 (assumptions of the construction): Topology-preserving deformation, convergent integrals, curvature convention. **Disposition:** Applied: the assumption sentence, u_3 = n_A(r_b), K = -grad_S n_A.
  - B3 (not every basin extends to infinity; the solid-angle formula needs a limit): Replace the universal basin claim. **Disposition:** Applied: "An atomic basin in an isolated molecule can extend to infinity."; the solid-angle assumption.
  - B4 (the Aharonov-Bohm item): The circulation identity gives no flux periodicity, saddle splitting or universal half-flux nodal destruction. **Disposition:** Applied: those claims are withdrawn; the item states what the circulation gives (see round 2, B2).
  - B5 (the figure arrow): The arrow labeled c -> infinity pointed toward Dirac theory. **Disposition:** Applied: the arrow now points from the Dirac theory to the nonrelativistic limit; the label "Negative-energy states give diamagnetism"; SVG, TikZ and the manifest updated and the figure rebuilt.
  - B6 (PySCF provenance): "Throughout, wavefunctions come from PySCF" contradicts the summit basis. **Disposition:** Applied (completed in round 2, A3).
  - B7 (author name): "I. Malkova Ondik" should be "I. Malkin Ondik". **Disposition:** Applied.
  - Numbers and citations: The tables of sections 5.1 to 5.3 and 5.5 match the archived bkz.json; the quotations of Bader and of Keith match their sources; all thirteen records match. **Disposition:** No change needed.
  - C1 to C3: The LiH high-angular-grid series lacks raw outputs; the withdrawn benchmarks lack inputs; the Cioslowski-Stefanov description; the next-page target has no built counterpart. **Disposition:** Listed under "Could not check".
- **Round 2** (page sha256 `d6b72c18daee2ffd24aa563dda41cbf30185efbb21f1f1686ff7be285e5725c8`; verdict CHANGES REQUIRED):
  - F1(a), (b): CONFIRMED: the nonrelativistic density basins are Bader's atoms by definition; a cusp prevents the smooth gradient field the theorem requires; Gaussian smoothness alone does not establish the other hypotheses. **Disposition:** No change needed.
  - A1 (F1(c) NOT CONFIRMED: "The theorem therefore does not fix the basins up to measure zero"): Unverified hypotheses do not establish failure of the conclusion. **Disposition:** Applied: "This page has not verified the hypotheses needed to apply the determination theorem to these densities." This departs from the ruling of the coordinator, whose wording ("expected case, not a proved one") the reviewer also did not accept here.
  - A2 (the assumption on unbounded integrals): Convergence alone does not justify differentiation; an escaping bump has zero pointwise derivative and a nonzero derivative of the integral. **Disposition:** Applied: "the integrands and surface motion have sufficient uniform regularity and decay to differentiate the basin integrals and pass to the limit at infinity".
  - A3 (provenance of the summit rows): "on the same Gaussian wavefunctions" still includes the non-Gaussian summit calculations. **Disposition:** Applied: the phrase is deleted; the PySCF statement is restricted to the Gaussian-basis examples.
  - B1 ("in any finite basis": London and GIAO bases): Gauge-dependent basis functions can preserve origin invariance. **Disposition:** Applied: "can leave the total current dependent on the arbitrary global gauge origin R_G in an incomplete, field-independent basis"; the figure label is now "Fixed ordinary bases can retain origin errors" (SVG, TikZ, manifest).
  - B2 (the retained circulation formula): Its derivation needs a single-valued scalar wavefunction that is nonzero along the loop. **Disposition:** Applied: the sentence states that scope; m is the integer phase winding and Phi_0 = 2 pi c.
  - C1, C2: The Cioslowski-Stefanov description ("variational prolate-spheroidal trial-surface approach") could not be checked (abstract only); the deployed destinations. **Disposition:** Left for the maintainer: the description needs the full paper.
- **Left for the maintainer** (findings that need data, a recomputation, a figure change or a verified source, or that belong to another page):
  - The characterization of the Cioslowski-Stefanov method on the page (round 2, C1).
- The package folders of both rounds held diff files (diff-words.txt, diff.patch, text-diff.txt) built from the committed page at the time of packaging; in round 2 they did not show the edits made after round 1. The reviewer said so and compared the supplied old.html and new.html directly. The page it read in round 2 is the one named in the sha256 line of that round.
- Third round: not run. The coordinator reported on 2026-12-11 that the Codex quota was exhausted (runs exit with code 75; the next attempt is allowed from 2026-12-18 22:23). No third Codex round was started. Under the maintainer's decision that no review waits, the edits made after the second round were read by the Wolfram AI instead (section "Third read (2026-12-11)" below). Codex is not to be retried before the date named.

## Third read (2026-12-11): Wolfram AI, gpt-5.4, focused on the edits made after the second Codex round

- **Rounds:** 2. **Final verdict:** PASS. The final round read the page with sha256 `68d01faecf4ed45ffc1fe86a29f4d8a385396e4ab593846b0822b4ddb5bf4e02`.
- **Why:** the third Codex round could not run: the coordinator reported on 2026-12-11 that the quota was exhausted (see the Codex section above). Under the maintainer's decision that no review waits, the edits made after the second Codex round were read by the Wolfram AI instead.
- **Reviewer:** gpt-5.4 through Wolfram AI Access (`LLMSynthesize`), run on the review server (`review_submit.sh`) as the coordinator instructed on 2026-12-11; no run failed and the fallback to gpt-5-mini was not needed. A first submission with gpt-5-mini was stopped by the author before it finished, when the instruction on the model arrived; none of its output was read or used. An AI reviewer of a different family from the author's; not a human review.
- **Package:** the page as plain text, the changes since the page was last read in full (the page as the second Codex round read it), the register of postulates, the determination theorem, the passed glossary, the Lean files named in the edits, and the evidence of the edits (the author's computations, excerpts of the research code, archived JSON outputs). The prompt listed each edit and asked for CONFIRMED, NOT CONFIRMED or CANNOT CHECK with a derivation or the evidence. No file of a package carries a person's name, an email address or a path under the home directory (checked by a script before each submission).
- **Could not check:** links and commands; data and source files that were not in the package (named per edit below).
- **Round 1, first pass** (page sha256 `ac8b28093d1d74a3376b5a60f118c1e60300e3bfc89508cf214cae8e76374bb5`; verdict PASS):
  - E1 to E4: CONFIRMED: the sentence on the unverified hypotheses; the assumption of uniform regularity and decay; the circulation of the Bohm velocity for a single-valued scalar wavefunction (Phi_0 = 2 pi c); the sentence on the gauge origin and the figure label.
  - E5 (the provenance paragraph): CANNOT CHECK: no run records were in the package. **Disposition:** Listed under "Could not check".
  - B1 ("The Gaussian wavefunctions of this page are smooth at the nuclei"): Too broad: section 5.6 uses a non-Gaussian basis. **Disposition:** Applied: "The Gaussian-basis wavefunctions of this page ...".
  - B2 ("no direction of positive curvature"): Informal; suggested "a Hessian with no positive eigenvalue". **Disposition:** No change: the wording follows the glossary entry for a peak.
- **Round 2, second pass (the pages that changed after the first pass, with the evidence added)** (page sha256 `68d01faecf4ed45ffc1fe86a29f4d8a385396e4ab593846b0822b4ddb5bf4e02`; verdict PASS):
  - E1 to E6: CONFIRMED, including the new wording of the Gaussian-basis sentence.
  - B1 (the review dates in the provenance paragraph): No review record was in the package. **Disposition:** No change: informational.

## Full review (2026-12-12): Wolfram AI gpt-5.4

- **Reader:** an AI reviewer (gpt-5.4 through Wolfram AI Access, `LLMSynthesize`, run on the maintainer's review server), a different model family from the author's; not a human. Round 1 is a full read of the page as committed; round 2 is a focused read of the changes made after round 1.
- **Package of round 1:** the page as text; the TikZ source of its drawing; the linked page on the punctured Green's theorem; the library source of the summit routine; OCR text of chapter 8 (electromagnetic response) of Bader (1990); the rules (writing, site, notation, proof status); the list of the 67 statements that may be called proved in Lean; the register of postulates. Package of round 2: the page as text, the changes, the notes on round 1 (with the abstract of the 1996 paper and the re-run record of section 5.6), the library source and the chapter 8 OCR text.
- **Round 1** (page sha256 `68d01faecf4ed45ffc1fe86a29f4d8a385396e4ab593846b0822b4ddb5bf4e02`; verdict CHANGES REQUIRED, 2 blocking and 1 minor finding). Re-derived and correct: the first-order boundary-variation formula, the bond-point anchor, the normal transport equation, the dimensional remark on the heuristic ratio, the Gauss-law closure with the solid-angle term, the minimal-coupling identity and the gauge invariance of the zero-flux condition, the Aharonov-Bohm circulation, the operator-level statements on the four-component current; the arithmetic of the tables of section 5 (every row consistent except the sentence of finding 2). Not re-derived: the initial slope, because the page gave no conventions or derivation for it.
  - Finding 1 (blocking): the initial slope of the surface displacement at the bond point is stated without derivation and with conventions not fixed. **Disposition:** applied; the formula is unchanged. The page now defines the displacement of the bond critical point, its tangential part, the perturbed principal axis (tangent change, since the axis stays a unit vector), and derives the slope by equating two expressions of the normal of the perturbed surface at the displaced bond critical point (the normal of the stable manifold of the displaced saddle; the unperturbed normal at the point below it, turned by minus the surface gradient of the displacement).
  - Finding 2 (blocking): "With the finite-size and radiative rungs each atom of H2+ has -0.3013162966 hartree, and the two sum to the total within 6 x 10^-13" disagrees with the radiative row of the table; the reader proposed a different per-atom value. **Disposition:** applied in part; no number was changed and the proposed value was not adopted. The sentence was ambiguous: the per-atom value is that of a request with the finite-size and radiative terms and without the Breit-Pauli term (the atomic energies are NaN when the mass-velocity term is requested, library source lines 1099 to 1103), while the table is a cumulative ladder with the Breit-Pauli row before the radiative row. The request is inferred from the source and from the arithmetic of the printed rows, not from a run: the re-run record does not state which terms were requested. The sentence now says so and relates the total of that request to the table rows. The reader recomputed it: the finite-size row plus the difference of the radiative and Breit-Pauli rows is -0.6026325931, and twice the per-atom value is -0.6026325932, which agree to the printed precision.
  - Finding 3 (minor): the description of Cioslowski and Stefanov (1996) as a "variational prolate-spheroidal trial-surface approach" rests on an abstract. **Disposition:** applied, and the description is replaced. The abstract (Crossref record of J. Chem. Phys. 105, 8741) describes a theory of the response of the atomic zero-flux surfaces to external perturbations, with analytical derivatives of atomic properties implemented and tested against numerical differentiation; it does not mention trial surfaces. The page now says only that, says that the full text has not been read and that the relation to its transport equation is not established, and ties "surface terms were extracted by numerical differences" to the practice that Keith (2007) describes. The reference entry now has the title and the DOI (tag [abstract]). This corrects an attribution and adds a prior-art pointer; no derivation of the page changed.
- **Round 2** (page sha256 `15f464e129bf16cd4393b86e0e3af2dd3c92c04f8c0e1104abd21bad76c3fcd6`; verdict PASS, no finding). The reader re-derived the slope from the definitions on the page, recomputed the arithmetic of section 5.6 and found the NaN rule in the source as described, found the new description of the 1996 paper no stronger than its abstract, and confirmed the locators of Bader (1990) in the OCR text: section 8.5.4 (equations 8.259 to 8.261: basin and surface terms of an atomic property), section 8.5 (equations 8.205 to 8.220: gauge transformation, the Lagrangian with the fields, its reduction to a Laplacian, the atomic Lagrangian as a flux of the density gradient, the current with the vector potential), and equation 8.278 together with the text after it (the first-order density vanishes in a magnetic field). One locator was made more exact for this reason ("eq. 8.278 and the text after it"). No finding was rejected.
- **Open points of the earlier reads:** (1) the 1996 description: settled as above. (2) No run records for the provenance paragraph of section 5 (summit and Gaussian-basis examples): not settled, not a finding; no number was changed, and the numbers whose runs were not saved stay withdrawn on the page. The bound of 6 x 10^-13 of section 5.6 rests on the repository's review record of 2026-12-05 (an independent re-run on libqtaim 1.7.1: each atom -0.3013162966, sum minus total 5.2e-13), which the reader could not check from the package. (3) The raw outputs of the LiH series of angular grids: not settled; the repository's review records list the reproduced values (N(H) = 1.911906, 1.908712, 1.909577, 1.910593 at 96, 144, 192 and 288 polar angles, N(Li) 2.087683 to 2.087685), which are consistent with the page's statement (the 96-angle value is the upper end of its range). (4) The audit correction of 2026-12-07: the full read of round 1 covered sections 1 to 5 and the references (recalled), and round 2 the changes.
- **Not checked by the reader:** the raw run outputs of section 5 and of the summit routine; the references other than Bader (1990) (recalled or abstract only). Check by the preparer, outside the reader: the published rows of Table 6.1 (LiH, BH, FH) agree with the OCR text of the chapter 6 slice of Bader (1990); the bibliographic data and abstract of Cioslowski and Stefanov (1996) are those of the Crossref record.
- **Status:** passed. The text read in round 2 is the text of the file.
