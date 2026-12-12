# Independent Review: `qa-where-is-potential` ("Where do Coulomb attraction and repulsion live inside ℒ_chem?")

- **Page:** `site/articles/qa-where-is-potential.html` (`slug: qa-where-is-potential`)
- **Reviewed `rfwb` Commit:** `e9c8528` (`spec/chemical-lagrangian.md`, `spec/iqa-tutorial.md`)
- **Verdict:** **passed**

## 1. Derivations Re-derived Step by Step

1. **Electrostatic Functional $L_\varphi[\varphi; \Omega]$ & Completing the Square:**
   - Verified $L_\varphi[\varphi; \Omega] = \int_\Omega [\frac{1}{8\pi}|\nabla\varphi|^2 - \rho_c\varphi]\,dV$ in Hartree atomic units with Gaussian electromagnetic normalization ($\mathbf{E} = -\nabla\varphi$, electron charge $-1$, nuclear charge $+Z_A$).
   - Verified both the real one-variable parabola completion $\frac{1}{2}a x^2 - b x = \frac{1}{2}a(x - x_\star)^2 - \frac{1}{2}b x_\star$ ($a x_\star = b$) and the complex Hermitian mode completion $a z^* z - b^* z - z^* b = a(z^* - b^*/a)(z - b/a) - (b^* b)/a$ ($\partial/\partial z^*|_z = a z - b = 0$). **Verdict: exact.**
2. **Integration by Parts & Emergence of $-V_{\mathrm{BO}}$ in $L$ and $+V_{\mathrm{BO}}$ in $H$:**
   - Verified Poisson's equation $-\frac{1}{4\pi}\nabla^2\varphi_\star = \rho_c$, outer sphere scaling $O(R^{-1}) \to 0$ on $S_R$, cross-term cancellation $+\int\rho_c\delta\varphi\,dV - \int\rho_c\delta\varphi\,dV = 0$, and $(\frac{1}{2} - 1)\int\rho_c\varphi_\star\,dV = -\frac{1}{2}\iint (\rho_c(\mathbf{r}_1)\rho_c(\mathbf{r}_2)/r_{12})\,dV_1 dV_2$.
   - Verified microscopic $N$-electron density $\hat{\rho}_c(\mathbf{r}) = \sum_A Z_A\delta(\mathbf{r}-\mathbf{R}_A) - \sum_{i=1}^N \delta(\mathbf{r}-\mathbf{r}_i)$ and normal-ordering subtraction ($i = j$, $A = B$) yielding $-V_{\mathrm{BO}}$ in $L$ and $+V_{\mathrm{BO}}$ in $H$, plus boundary sign $-\frac{1}{8\pi}\oint_{\partial\Omega_A}\varphi_\star(\mathbf{E}_\star\cdot\mathbf{n}_A)\,dS$ inside a finite basin $\Omega_A$. **Verdict: exact.**

## 2. Numbers, Citations, & Markup Audit

- **Citations Checked Against `rfwb/spec/`:** Bader (1990) ch. 8 `[read]`; Bader, *Phys. Rev. B* **49**, 13348 (1994) `[abstract]`; Blanco, Martín Pendás & Francisco, *J. Chem. Theory Comput.* **1**, 1096 (2005) `[abstract]`.
- **Findings & Resolution:** Clarified microscopic $N$-electron $\hat{\rho}_e(\mathbf{r})$ vs. Hartree mean density so two-electron correlation enters $V_{\mathrm{BO}}$ without approximation; separated `[read]` and `[abstract]` tags on Bader (1990, 1994); upgraded all bold vectors to W3C MathML Core Unicode Mathematical Bold codepoints; verified `98` `<math>` blocks and `<main>` strict XML balance (`0` errors, `0` forbidden tokens).

## Realignment (2026-12-11)

Realigned to the 1.11.0 message: the calculation supplies the fields; the action gives balance laws for every region and does not choose the regions; the selector determines the atoms (the selector postulate); the atomic properties, closure and L(Ω) among them, are reported as computed.

- **Page:** `site/articles/qa-where-is-potential.html`, sha256 `471da3a4d03d075a3f6ed0213c9ef051f44db2a2bfc794508293ae8a6907295b`. Before realignment, at dev-1.11.0 `56981f8`: `17da229dbd53d940f354d3e55dca758774aae3eba7d2e8eea8da7096392bd95e`.
- **Changed:** Lede rewritten: the elimination of φ gives V_BO over all space and, over a region Ω_A, also a surface term; it holds for every region; the selector determines which regions are atoms. Section 4: an atom is the basin of a maximum of the electron density (the nonrelativistic case of the selector), the zero-flux condition concerns ∇ρ and not E, and the boundary term is generally nonzero across a polar bond (the earlier text said it is nonzero whenever the bond is polar, with an exclamation mark). Notice a crucial fact, Remember the sign rule, the closing question of section 1, plug wording and the heading Why QTAIM cares replaced by plain statements; meta description; AIM for QTAIM.
- **Not changed:** Every equation and step of sections 1 to 3, and the reference.
- **Author checks:** `python3 tools/build_site.py --preview` reports 0 problems; the source parses as XML. Against the base, the numeric tokens, the MathML blocks, and the `<svg>`, `<script>`, `<style>` and `<table>` blocks were compared: no number, equation or reference changed; the one added numeral is the 3 of 3D in a new label; one inline expression removed, four added. No `wall`, exclamation mark, British spelling, rhetorical question other than the opening, or `QTAIM` for the method remains in the prose.
- **Independent review:** full review done by the Wolfram AI, see the entry below
- **Status:** `review.status` in `site.json` is not changed by this entry.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 3. **Final verdict:** PASS, no blocking finding (round 3). **sha256 of the page the final round read:** `471da3a4d03d075a3f6ed0213c9ef051f44db2a2bfc794508293ae8a6907295b`.
- **Reviewer's inputs:** Final round (round 3): the prompt; the page as readable text and as HTML; the page before realignment as readable text and as HTML; the diff, raw and readable; the record before and after the Realignment entry; and 19 shared files: AGENTS.md, the glossary (readable text), the surface naming, the HANDOFF Part 11 notes, the Lean files POSTULATES.md, STANDARD.md, SelectorDetermination.lean, approvals.json, and the readable text of the pages bg-punctured-greens, bo-spine, conventions, essay-simplest-first, iqa-model, qa-q021-boundary-laws, research-lagrangian-ga44, research-lchem-subsystem-horizons (with the review record of iqa-model), and the HTML of bg-punctured-greens, essay-simplest-first. Not given to the reviewer: lean/HEADLINES.md; the HTML of the glossary and of the pages bo-spine, conventions, iqa-model, qa-q021-boundary-laws, research-lagrangian-ga44, research-lchem-subsystem-horizons (the readable texts were given). Earlier rounds read the same files. The outputs of every round are kept with the review package.
- **Round 1** (page sha256 `157ef3941efc15715ff219c1177a4196991c594f712f315c9310d87cb24b0baa`): PASS.
  1. The lede sentence The elimination holds for every region is ambiguous: over a finite region a surface term remains. Minor. **Disposition:** Applied: the sentence now reads that the elimination can be carried out over any region, and the next sentence says that the selector determines which regions are atoms.
  2. Section 3: Setting the variation δL_φ = 0 forces ∇(φ − φ⋆) = 0, so φ = φ⋆ is terse about the boundary condition that fixes the constant. Minor. **Disposition:** Rejected: the passage is unchanged by the realignment. The decay of the trial correction (δφ = O(R⁻¹)) is stated in the preceding step, and the first integral depends on ∇(φ − φ⋆) only, so a constant shift does not affect it.
  3. The paragraph of section 4 mixes the boundary-term calculus with the choice of atoms. Minor. **Disposition:** Applied in part: the callout now says that which regions are atoms is a separate choice, made by the selector postulate, before it says that the boundary of an atom is a zero-flux surface.
  4. The statement that φ has no time derivative anywhere in ℒchem should be tied to the Coulomb gauge and A = 0. Minor. **Disposition:** Rejected: φ is the time component A0 of the four-potential, and the field strength contains no time derivative of A0, so the statement holds in every gauge; the page states the gauge for the steps that need it.
- **Round 2** (page sha256 `a23cabc6b3f4262c3990930c90f76f102186216c42b6c2839bbb40524fbd03b4`): FAIL.
  1. Blocking: the displayed equation Potential energy V_BO written out explicitly is truncated after the electron–nucleus sum. **Disposition:** Rejected: the page equation is complete. The truncation was in the readable text supplied with the package, whose converter cut the text at the less-than sign of the sum over i < j; the converter is fixed, and the page source supplied beside it holds the complete equation.
  2. The statement that φ has no time derivative should be tied to the Coulomb gauge (repeat of round 1). Minor. **Disposition:** Rejected for the reason given in round 1.
  3. The sentence The elimination can be carried out over any region is too terse about the surface term on a finite region. Minor. **Disposition:** Applied: the sentence now reads The surface term appears for any region, an atom or not.
  4. The reviewer could not verify the citation Phys. Rev. B 49, 13348 (1994). Minor. **Disposition:** No page change: the reference is not changed by the realignment, and the item is listed below as not checked.
- **Round 3** (page sha256 `471da3a4d03d075a3f6ed0213c9ef051f44db2a2bfc794508293ae8a6907295b`): PASS.
  1. The sentence The selector determines which regions are atoms lacks the measure-zero hedge of the determination theorem. Minor. **Disposition:** Rejected: the sentence states the role of the selector; the measure-zero statement belongs to the determination theorem, which this page does not use.
  2. The statement that φ has no time derivative should be tied to the Coulomb gauge (third time). Minor. **Disposition:** Rejected for the reason given in round 1.
  3. The Phys. Rev. B citation could not be verified by the reviewer. Minor. **Disposition:** No page change; listed as not checked.
- **Not checked by the reviewer:** The reviewer reads only the text inlined into its prompt. It cannot open links or run commands, so it did not run the Lean proofs, the C library or any script, and it did not open the cited publications; it checks numbers only against data in the package, and the package holds no wavefunction or run data. Citations were taken as the page states them.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items.** It is the recheck that had been put off to a later date; the maintainer decided that no review waits for another reviewer. The prompt is the page's full-review prompt reduced to the flagged items, with the proof-status rule added; the earlier record and its dispositions were not given to the reviewer.
  - **Flagged items:** (1) the lede (the surface term appears for any region; the selector determines which regions are atoms); (2) the paragraph An atom Ω_A in local 3D IQA in section 4 (the boundary term for any finite region; the selector postulate; the polar bond; V_IQA); (3) two reworded sentences of sections 1 and 3 (the potential φ has no time derivative; the next sections show that L_φ equals −V_BO).
  - **Read** (page sha256 `471da3a4d03d075a3f6ed0213c9ef051f44db2a2bfc794508293ae8a6907295b`): PASS. Items: items 1 to 3 confirmed.
    Read: the prompt, the page as HTML and as readable text, the diff (readable), iqa-model.rendered.txt; and 9 shared files (AGENTS.md, glossary.rendered.txt, lean/POSTULATES.md, lean/STANDARD.md, lean/SelectorDetermination.lean, lean/approvals.json, lean/headlines-19-64-plain-words.md, lean/headlines-19-64.json, surface-naming.txt).
    No findings.
  - **Final:** PASS on the page with sha256 `471da3a4d03d075a3f6ed0213c9ef051f44db2a2bfc794508293ae8a6907295b`. The page was not changed by the second read.
  - **Proof status:** No sentence of the page says that a statement is proved in Lean (a search for proved, proof and Lean finds none), and the flagged items make no Lean claim.
  - **Not checked by the reviewer:** it cannot open links or run commands, so it did not run the Lean proofs or any script; the derivations were re-derived by reading only.
- **Status:** `review.status` in `site.json` is not changed by this entry.
