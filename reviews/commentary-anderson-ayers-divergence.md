# Independent Review: `commentary-anderson-ayers-divergence` ("The Anderson–Ayers ∇·Q ambiguity and four structural resolutions")

- **Page:** `site/articles/commentary-anderson-ayers-divergence.html` (`slug: commentary-anderson-ayers-divergence`)
- **Reviewed `rfwb` Specs:** `spec/novelty.md` (lines 102–126), `spec/chemical-lagrangian.md` §6, `spec/bohmian-madelung.md` §1.2, `spec/fock-functor.md` §3, `spec/signatures.md`
- **Verdict:** **passed**

## 1. Derivations & Literature Balance Re-derived Step by Step

1. **Introduction ($\nabla\cdot\mathbf{Q}$ on $\mathbb{R}^3$ vs. $\partial\Omega_A$):**
   - Verified step-by-step divergence integration ($\mathbf{u} = \mathbf{Q}, v = 1$) showing $\int_{\mathbb{R}^3}\nabla\cdot\mathbf{Q}\,dV = 0$ while $L_{\mathbf{Q}}(\Omega_A) = \oint_{\partial\Omega_A}[-\frac{1}{4}\nabla\rho + \mathbf{Q}]\cdot\mathbf{n}_A\,dS$, distinguishing the $\mathbf{Q} = c\,\nabla\rho$ subfamily (Cohen 1979; Bader 1990) from general $\mathbf{Q}$ (Anderson, Ayers & Rodríguez Hernández 2010; Anderson & Ayers 2018) and net vs. pointwise zero flux (Heidarzadeh & Shahbazian 2011; Shahbazian 2018). **Verdict: exact.**
2. **Resolutions 1 & 2 (Physical Admissibility Filter & Least-Flux Principle $\mathcal{J}[S] = 0$):**
   - Verified local bilinearity, $U(1)$ gauge invariance $\mathrm{Re}(\Psi^*\mathbf{D}\Psi) = \frac{1}{2}\nabla\rho$, Euclidean covariance, and Ehrenfest/Noether stress-tensor uniqueness up to $(\delta_{ik}\nabla^2 - \partial_i\partial_k)\rho$ (Nielsen & Martin 1985; Godfrey 1988; Rogers & Rappe 2002; Goli & Shahbazian 2013).
   - Verified quadratic boundary-flux functional $\mathcal{J}[S] = \int_S (\nabla\rho\cdot\mathbf{n})^2\,dS \ge 0$ attaining $\mathcal{J}[S] = 0$ uniquely along unions of $\nabla\rho$ trajectories pinned at $(3,-1)$ bond critical points. **Verdict: exact.**
3. **Resolutions 3 & 4 (Explicit Divergence Bridges $t_\alpha, u_\lambda$ & Fock Partial-Trace Invariance) and Non-Arbitrariness Conclusion:**
   - Verified $t_\alpha = G - \frac{\alpha}{4}\nabla\cdot(\nabla\rho)$ vs. $u_\lambda = \frac{1}{8\pi}|\mathbf{E}|^2 + \frac{\lambda}{4\pi}\nabla\cdot(\varphi\mathbf{E})$ ($\lambda = 1/2$ Oviedo IQA vs. $\lambda = 0$ QTAIM IQA).
   - Verified invariance of $N(\Omega_A)$, $P_n(\Omega_A)$, $S_{pq}(\Omega_A)$, and $\hat{\rho}_{\Omega_A} = \mathrm{Tr}_{\Omega_A^c}\hat{\rho}$ (Cancès et al. 2004; Francisco, Martín Pendás & Blanco 2007; Martín Pendás & Francisco 2019) under $t \mapsto t + \nabla\cdot\mathbf{Q}$, plus candid note on sharp-boundary $\mathrm{Var}\,\hat{L}(\Omega_A)$ double-layer divergence.
   - Verified explicit demonstration in header, central takeaway callout, Resolution 1, and Conclusion that enforcing universal physical admissibility ($U(1)$ gauge covariance, locality, Ehrenfest/Noether balance) and least-flux geometry $\mathcal{J}[S] = 0$ eliminates post-hoc $\nabla\cdot\mathbf{Q}$ freedom and confirms that Bader's atoms in molecules are physically determined, non-arbitrary open quantum subsystems. **Verdict: exact.**

## 2. Tone, Citations, & Markup Audit

- **Tone & Style:** Reserved, collegial, generous to colleagues (`0` exclamation marks, `0` first names in prose, plain `calculus`, downstairs `BO`).
- **Markup Audit:** Strict `ElementTree` XML validation passed on all `<math>` and `<svg>` blocks (`0` errors).

Two banner items added 5 December 2026 at the maintainer's request. Uniform amplitude variation changes the regional
Lagrangian by a multiple of ¼∮∇ρ·n dS and does not require that integral to vanish. The functional ∫(∇ρ·n)² dS is zero
exactly on surfaces with ∇ρ·n = 0, so its minimum restates the condition; and passing through a bond saddle does not
single out one surface: a mirror plane is tangent to ∇ρ at every point, and in water the molecular plane passes through
both bond saddles.

Reviewed independently on 2026-12-05 (reviews/site-banner6-2026-12-05.md): passed. The review covers the banner
item(s) of that date, not the page's other statements, numbers or citations.

2026-12-05, text corrected (reviewed the same day, below); this changes the page's headline conclusion. The lede, the takeaway, section 2 with
its figure, the conclusion and the summary card no longer say that symmetry and a least-flux functional fix Bader's atoms
uniquely or that atoms are physically determined: pointwise zero flux of ∇ρ on whole basins is stated as a chosen
condition, given which the density fixes the partition; J[S] = 0 restates it; passing through a bond saddle does not
single out a surface (the molecular plane of water); and uniform amplitude variation gives a boundary term in the net
flux, not the net condition. The Pontryagin uniqueness sentence is removed. Section 1 was not re-derived; at review, its uniqueness statements were restricted to one-component wave functions. The two banner items go. `review.status` was not changed.

2026-12-05, independent review (reviews/site-zeroflux-2026-12-05.md) of the corrected lede, takeaway, section 2 with its figure, conclusion and summary card, with that review's changes (section 1's uniqueness statements restricted to one-component wave functions and, on a further check after publication, to time-reversal-even vectors bilinear in Ψ and its first covariant derivatives alone, since a spinor has further gauge-invariant, time-reversal-even vectors and no symmetry forbids one that uses the external potential; the takeaway): passed, and the two banner items are removed. Not covered: sections 1, 3 and 4 otherwise, numbers and citations.

Banner item added 5 December 2026 at the maintainer's request, on section 1: for a spinor the statement that the
quantum stress is unique up to a multiple of (δ∇² − ∂∂)ρ needs the momentum density to be fixed. With H = −∇²/2 + V, j
+ c∇×(ψ†σψ) is conserved for every c and balances momentum with the stress plus c times the symmetrised curl of the
spin current, a symmetric term not of that form (checked exactly on polynomial spinors).

Reviewed independently on 2026-12-05 (reviews/site-banner9-2026-12-05.md): passed, the identities re-checked
exactly. The review covers this banner item, not the page's other statements, numbers or citations.

2026-12-05, text corrected (draft), section 1: the stress uniqueness is stated with the momentum density fixed as the
current j (the wording asked for in reviews/site-banner9-2026-12-05.md) and, beyond that wording, among stresses
bilinear in Ψ with two derivatives in all and no other field (checked exactly: of the real, rotation-covariant,
symmetric stresses of that kind on a two-component spinor, the identically divergence-free ones are the multiples of
(δ∇² − ∂∂)ρ). The freedom of a spinor's conserved current and the stress change it brings are given. The banner item
goes. The new text is not independently reviewed; `review.status` was not changed.

Reviewed independently on 2026-12-05 (reviews/site-zeroflux2-2026-12-05.md): passed with the changes named there. The
review covers the sentences this text round changed (the citations in them checked against the research code’s
records, not the primary texts), not the page’s other statements, numbers or citations.

## Realignment (2026-12-11)

**Full review: Wolfram AI, in the section "Full review (2026-12-11)" below.** The maintainer approved it on 2026-12-11 in place of the earlier plan to wait for Gemini; Codex is unavailable until 2026-12-16. The verdict and the status recorded above this section refer to the page before this realignment. The status is left for the coordinator to set at merge.

Changes: The opening is a neutral question followed by the message: the action gives balance laws for every region and does not choose the regions; the selector postulate chooses the atoms; the determination theorem fixes each basin up to a set of zero volume under its hypotheses. The title, description, section list and conclusion no longer present the four sections as "resolutions" of the ambiguity. The local condition grad(rho) . n = 0 is stated as a property of the boundaries of the basins of the gradient flow, which the selector postulate supplies, and no longer as a choice that defines the atom; the determination theorem is stated in the section on the least-flux form. Rhetorical questions and evaluative phrases ("rightly emphasized", "a genuine service", "the care it deserves", "cleanly") are removed. "cancelling" became "canceling" in the text, "QTAIM" became "AIM" in the footer and title, and the link to the Dirac page carries its new title. Unchanged: every equation (MathML), citation and the registered figure, whose aria-label still reads "cancelling".

One Codex round on this page ended at the usage limit before a verdict. Its log holds interim notes, not findings: the stress balance of section 1 assumes no vector potential; the population statement of section 4 for correlated states needs the many-electron state and not only the domain overlap matrices; the determination theorem needs its field and coverage hypotheses. The third note is met by the words "under its stated hypotheses" added to section 2, which follow the glossary; the first two were not applied, because no verdict came with them and the rule of the maintainer is that the text of a reviewer is applied only after its verdict; the Wolfram AI review below did not raise them either, so they remain open for the Gemini recheck (a one-phrase hypothesis for the first: a real potential and no vector potential; a one-phrase correction for the second: the populations depend on the state as well as on the domain overlap matrices). One run through the Antigravity CLI with a Claude model had been started before the hold on reviews; it finished, and its output was set aside unread and unapplied. Neither is a review of this text.

- **Author's self-checks (not a review):** the page parses as XML; the preview build reports 0 problems; a word diff against the page at 56981f8; a scan for British spellings and forbidden strings. Comparison with the page at 56981f8: numeric tokens removed: {'3': 1, '2': 1, '1': 1, '4': 1}; numeric tokens added:   none; <svg> spans: identical (1); <script> spans: identical (0); <style> spans: identical (0); <code> spans: identical (3); <math> spans: 139 -> 141; removed 0, added 2; XML parse: ok; forbidden strings: none.
- **sha256 of the realigned page:** `257941f2f959112c191a16d0ed4027249756c777efb975abf5e417e110d04fe6`.
- **Review package (page, diff, sources, prompt, runner), ready to run; session scratch, not durable:** `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/package/commentary-anderson-ayers-divergence/`.
- **For site.json (the coordinator owns it):** Title: "The Anderson–Ayers ∇·Q ambiguity and what it leaves open for atoms in molecules". Card: replace "the least-flux form 𝒥[S] = 0 of the chosen surface condition" by "the least-flux form 𝒥[S] = 0 of the local zero-flux condition, which the selector postulate supplies".

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

**Rounds: 2. Final verdict: PASS.** Round 2 reported no blocking finding. The status is left for the coordinator to set at merge.

The final round read the page with sha256 `257941f2f959112c191a16d0ed4027249756c777efb975abf5e417e110d04fe6`: its text with the large SVG blocks replaced by markers (as `new-page.html`, sha256 `d5191246ab9b520614f4a648d127b2d8d4a69f0bc205b6c225264bebcf91de35`), the word diff against the page at 56981f8, the site rules, the glossary, the register of postulates, the determination theorem, the standards table, the page's earlier review record and the text of the pages it links to. The review outputs are in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai-out/`. The final round used prompt version 1 (the first prompt; item 7, that what the package lacks is a limit of the review and not a finding against the page, was added for later runs). Both rounds ran under the first prompt.

Findings and dispositions:

- **Round 1: CHANGES REQUIRED.**
  1. BLOCKING. In the least-flux box, "𝒥[S] = 0 if and only if ∇ρ·n = 0 everywhere on S" should read "almost everywhere". *Disposition:* Rejected. For a regular surface and a continuous ∇ρ the integrand (∇ρ·n)² is continuous and nonnegative; a nonzero value at one point persists on an open patch of positive area, so a zero integral forces zero at every point. "Almost everywhere" would be weaker and not what the page needs. The remark that makes this explicit was added through finding 2.
  2. BLOCKING. "𝒥[S] attains 0 only on surfaces made of ∇ρ trajectories" needs the measure-zero qualification. *Disposition:* Modified. The regularity under which "everywhere" is exact was added in parentheses ("for a regular surface and a continuous ∇ρ, the integral of a nonnegative continuous integrand vanishes only if the integrand vanishes at every point"); "almost everywhere" was not adopted for the reason given under finding 1.
  3. ADVISORY. "Summary Hub §3" reads as an internal code. *Disposition:* Applied: "Summary Hub section 3".
  4. ADVISORY. The figure caption should say "almost everywhere" for ∇ρ·n = 0 on the stable manifold. *Disposition:* Rejected, for the reason given under finding 1 (the stable manifold of the saddle is made of gradient paths, so ∇ρ·n = 0 at each of its points).
  5. ADVISORY. Provenance tags of the references: the review must say which bibliographic numbers were checked from local files. *Disposition:* No page change. The realignment did not touch the references or their tags; the reviewer could not check bibliographic numbers against publisher records (see below).
- **Round 2: PASS.**
  1. ADVISORY. The link to ../hehp-bo/ (HeH+) is to a page that is not in the package; remove the link. *Disposition:* Rejected. hehp-bo is a study page of the site (site.json), the link is unchanged by the realignment and the build resolves it. Removing it would take the reader away from the example that the sentence cites.
  2. ADVISORY. Say that ../ladder/, ../research/ and the pages marked "(page currently in review)" are not part of the bundle. *Disposition:* Rejected. A public page does not mention a review bundle. The section indexes are generated by the build, and "(page currently in review)" already marks the pages that are not yet linked on the site.
  3. ADVISORY. The sentence "A physical theory fixes L once, for all molecules and states, so Q(r) cannot be tailored after the fact" is a physical-principle claim; point to the register or hedge it. *Disposition:* Rejected. The sentence restates the page's own argument of section 1, which says that the Lagrangian density is fixed once for all molecules, geometries and external fields before any state is solved and lists the four structural conditions; the register is not cited on public pages. The wording was shortened in the realignment (it replaced "does not permit tailoring ... a chosen boundary").

What the reviewer could not check: it cannot open links or run commands, and it checks numbers only against the data in the package. Its own list for the final round:
- The contents and supporting material of the linked page ../hehp-bo/ (HeH⁺) could not be checked because that page is not included in the supplied review bundle.
- The contents of the linked pages ../h2p-bo/, ../ladder/, ../research/, and the specific pages noted inline as "(page currently in review)" (for example the water page referenced in section 2) could not be checked because they are not part of the provided package.
- I did not (and cannot) fetch or verify external URLs or DOI records or the primary published texts beyond the inlined reference list and linked pages that are included in this bundle.

The reviewer's own account of what it checked in the final round (reported as given; the author did not verify it):
- Mathematics: re-derivations and assertions that are proved in the package (in particular the determination theorem and the examples showing that net flux and regional Lagrangian value do not determine an atom) match the inlined Lean development (SelectorDetermination.lean) and the page's m...
- Numbers: numeric factors and fractions shown on the page (for example 1/4, 1/2, 1/8π) match the page's diff and the in-package derivations and were not altered from the prior version in the diff;
- Citations and internal anchors: the in-page links to ../glossary/#selector and ../glossary/#determination resolve to anchors present in glossary-text.html;
- Writing rules: the page conforms to the site's writing rules in the package: neutral-question opening, American English spelling in the page text, no rhetorical questions beyond the allowed opening, no raw backticks in prose, and use of names (selector postulate, determination theorem, zero-...
- Message fit: the page aligns with the site message (the calculation supplies the fields; the action gives balance laws for every region and does not choose the regions; the selector postulate chooses the atoms; the determination theorem fixes basins up to measure zero).

Run of the final round: Run 2026-12-11T20:24:42 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 73 s.

**Gemini recheck: after 2026-12-12 20:48 CST.** The realignment added mathematical statements: the determination theorem under its stated hypotheses (in the lede, in section 2 and in the conclusion) and the regularity remark under which the least-flux functional vanishes only if the normal component of the density gradient vanishes at every point of the surface. The Wolfram AI could compare the first with the Lean file in the package but cannot run Lean. The earlier Codex round on this page ended at the usage limit without a verdict.
