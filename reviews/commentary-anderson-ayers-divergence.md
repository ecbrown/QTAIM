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

**Full review: Wolfram AI, in the section "Full review (2026-12-11)" below.** The maintainer approved it on 2026-12-11 in place of the earlier plan to wait for Gemini; Codex ran out of quota on 2026-12-11 and returns at 2026-12-18 22:23; where a Codex review was run before that, it is recorded in a section of this record. The verdict and the status recorded above this section refer to the page before this realignment. The status is left for the coordinator to set at merge.

Changes: The opening is a neutral question followed by the message: the action gives balance laws for every region and does not choose the regions; the selector postulate chooses the atoms; the determination theorem fixes each basin up to a set of zero volume under its hypotheses. The title, description, section list and conclusion no longer present the four sections as "resolutions" of the ambiguity. The local condition grad(rho) . n = 0 is stated as a property of the boundaries of the basins of the gradient flow, which the selector postulate supplies, and no longer as a choice that defines the atom; the determination theorem is stated in the section on the least-flux form. Rhetorical questions and evaluative phrases ("rightly emphasized", "a genuine service", "the care it deserves", "cleanly") are removed. "cancelling" became "canceling" in the text, "QTAIM" became "AIM" in the footer and title, and the link to the Dirac page carries its new title. Unchanged by the realignment as first made: every equation (MathML), citation and the registered figure, whose aria-label still reads "cancelling". The edits that the reviews recorded below led to followed this realignment and are listed there with their dispositions; the comparison with the page at 56981f8 in the first bullet below is made on the final page.

One Codex round on this page ended at the usage limit before a verdict. Its log holds interim notes, not findings: the stress balance of section 1 assumes no vector potential; the population statement of section 4 for correlated states needs the many-electron state and not only the domain overlap matrices; the determination theorem needs its field and coverage hypotheses. The third note is met by the words "under its stated hypotheses" added to section 2, which follow the glossary; the first two were not applied, because no verdict came with them and the rule of the maintainer is that the text of a reviewer is applied only after its verdict; the full review below did not raise them, but the second read below, which was asked to judge them, found that both need a change and raised each as a blocking finding, and both were then applied (a real potential and no vector potential for the first; the populations depend on the state as well as on the domain overlap matrices for the second). One run through the Antigravity CLI with a Claude model had been started before the hold on reviews; it finished, and its output was set aside unread and unapplied. Neither is a review of this text.

- **Author's self-checks (not a review):** the page parses as XML; the preview build reports 0 problems; a word diff against the page at 56981f8; a scan for British spellings and forbidden strings. Comparison with the page at 56981f8: numeric tokens removed: {'3': 2, '0': 3, '2': 4, '1': 2, '4': 1}; numeric tokens added:   none; <svg> spans: identical (1); <script> spans: identical (0); <style> spans: identical (0); <code> spans: identical (3); <math> spans: 139 -> 132; removed 16, added 9; XML parse: ok; forbidden strings: none.
- **sha256 of the realigned page:** `ac995926a597bff3760a2924d3b709ffe6d30714e799ff3b87e5b12ed7641c83`.
- **Review package (page, diff, sources, prompt, runner), ready to run; session scratch, not durable:** `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/package/commentary-anderson-ayers-divergence/`.
- **For site.json (the coordinator owns it):** Title: "The Anderson–Ayers ∇·Q ambiguity and what it leaves open for atoms in molecules". Card: replace "the least-flux form 𝒥[S] = 0 of the chosen surface condition" by "the least-flux form 𝒥[S] = 0 of the local zero-flux condition, which the selector postulate supplies".

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

**Rounds: 2. Final verdict: PASS.** Round 2 reported no blocking finding. The page changed after this round, by the edits that followed the second read and the Codex review below; the final page has sha256 `ac995926a597bff3760a2924d3b709ffe6d30714e799ff3b87e5b12ed7641c83`. The status is left for the coordinator to set at merge.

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

**Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items.** The maintainer decided on 2026-12-11 that no review waits for Gemini or Codex; this read replaces the recheck that the record had set for after 2026-12-12 20:48 CST. The read had the full scope of the original review and the original prompt (version 1, without the item that lists what the package lacks under "not checked"), with a block of flagged items that the reviewer was asked to judge first.

**Reads: 2. Final verdict: PASS.** The page changed after this read, by the edits that followed the Codex review below; the final page has sha256 `ac995926a597bff3760a2924d3b709ffe6d30714e799ff3b87e5b12ed7641c83`. The status is left for the coordinator to set at merge.

The final read had the page with sha256 `b7740f7ebd021faac7963c60658c73598269e07df4c32be54c62e3cac03a00e1` (as `new-page.html`, with the large SVG blocks replaced by markers, sha256 `1fd92a501ed9046d120876648aed389486e0986f380378698536e0cb0c4f9c74`) and the same package as the full review (the linked pages with their MathML as plain text). The output is in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai-out/`.

The flagged items were:
1. The determination theorem stated under its hypotheses in the lede, in section 2 and in the conclusion. Compare each statement with the glossary entry and with SelectorDetermination.lean (its hypotheses and its conclusion, that each basin is fixed up to a set of zero volume) and say whether any statement goes beyond them.
2. The remark added to the paragraph on the least-flux form: for a regular surface and a continuous gradient of the density, the integral of a nonnegative continuous integrand vanishes only if the integrand vanishes at every point, so that the functional J[S] is zero exactly when the normal component of the gradient of the density vanishes at every point of S. Check it, and say whether "almost everywhere" would be needed instead.
3. An open note from an earlier review that ended without a verdict: the momentum balance law of section 1, d_t j_i + sum_k d_k Gamma_ik = - rho d_i V, is displayed for the Hamiltonian H = -(1/2) nabla^2 + V. Does it assume a real potential and no vector potential, so that the page must say so? Does the uniqueness statement for the stress tensor (locality, symmetry, gauge invariance, bilinear in Psi with two derivatives, no other field) depend on that assumption? If a change is needed, give the exact replacement text.
4. A second open note from the same earlier review: section 4 says that populations, moments, electron-number distributions, localization and delocalization indices and sector probabilities "depend solely on domain overlap matrices S_pq(Omega_A)". For a correlated many-electron state, do these quantities depend on the state as well as on the overlap matrices? If so, give the exact replacement text.

The reviewer's judgment of the flagged items, in its words (shortened):
> 1. Determination theorem statements — CORRECT. The lede, section 2 and the conclusion all say, verbatim, that "under its stated hypotheses the determination theorem fixes each basin up to a set of zero volume" or equivalent; that matches the glossary entry ("...coincides with the basin of a except on a set of zero volume") and the Lean file SelectorDetermination.lean (theorems mem_iff_mem_basin / ae_mem_iff_mem_basin / j0_atom_determined), whose conclusion is the same "almost everywhere" statement under the stated hypotheses.
> 2. Least-flux remark about vanishing integral — CORRECT. For a regular (2D) surface S and continuous ∇ρ the integrand (∇ρ·n)² is continuous and nonnegative on S; if its surface integral is zero then the integrand must vanish at every point of S (no "almost everywhere" needed).
> 3. Momentum balance law and stress-uniqueness context — CORRECT. The page now explicitly states the Hamiltonian as H = −(1/2)∇² + V "for a real potential V and no vector potential", and the uniqueness sentence for the stress tensor is given with "the momentum density fixed as the current 𝐣", matching the caution recorded in record.md and the assumptions used in the discussion; the uniqueness claim as worded depends on fixing those hypotheses.
> 4. Dependence of populations, moments, indices on overlap matrices — CORRECT. The page text reads that these quantities "depend only on the state and on the domain overlap matrices S_pq(Ω_A)", which acknowledges dependence on the many-electron state as well as on the overlap matrices and so does not assert an incorrect "solely on S_pq" claim.

Findings and dispositions:

- **Read 1: CHANGES REQUIRED.** Flagged items 1 and 2 (the statements of the determination theorem and the regularity remark) were judged CORRECT. Items 3 and 4, the two notes of the earlier Codex round that ended without a verdict, were judged NEEDS CHANGE, and the reviewer raised each as a blocking finding. The first two attempts of this read returned no text (service errors, internal server error and gateway time-out) and were submitted again on the same package.
  1. BLOCKING. The displayed momentum balance law of section 1 and the uniqueness claim for the stress tensor are written for H = -(1/2) nabla^2 + V and hold without a vector potential; the page must say so. *Disposition:* Applied, in shorter words than the reviewer's: "for a real potential V and no vector potential" now stands between the balance law and "where, with the momentum density fixed as the current j, the quantum stress tensor ... is unique ...", so that it covers both statements. The sentence the reviewer added at the end (that with a vector potential the current and the stress may differ, and that the spinor remark below shows such a freedom) was not used: the spinor freedom of the next sentence concerns the same Hamiltonian without a vector potential.
  2. BLOCKING. Section 4 says that populations, moments, electron-number distributions, localization and delocalization indices and sector probabilities "depend solely on domain overlap matrices"; for a correlated state they depend on the state too. *Disposition:* Applied: "depend only on the state and on the domain overlap matrices". The reviewer's longer wording, which names reduced density matrices, was not used; the shorter statement is exact and commits to no representation of the state.
  3. ADVISORY. Tie the spinor remark ("for a spinor the conserved current itself is not unique") back to the assumption of the first finding. *Disposition:* Not applied. After the first finding is applied the two sentences use the same Hamiltonian H = -(1/2) nabla^2 + V, and the spinor remark is a statement about that Hamiltonian; a cross-reference would add nothing.
- **Read 2: PASS.** The read was repeated once because the page had changed by the two applied findings. All four flagged items were judged CORRECT, the third and the fourth now with the added words ("for a real potential V and no vector potential"; "depend only on the state and on the domain overlap matrices").
  1. ADVISORY. Name the regularity hypotheses F1 and F4 of the register in the parenthesis of the remark on the vanishing of the integral. *Disposition:* Rejected. The site names things and does not use register codes in its text; and the hypotheses of the remark are the regularity of the surface and the continuity of the gradient, which the parenthesis states, not the hypotheses of the determination theorem.
  2. ADVISORY. Add "formed from the one-electron orbitals of that state" after the overlap matrices. *Disposition:* Not applied. The matrices are defined in the same line by the orbitals phi_p and phi_q, and the sentence is correct as the reviewer says.

What the reviewer could not check (its own list, shortened): it cannot open links or run commands, and it checks numbers only against the data in the package.
- I did not execute or re-run the Lean proofs. I read SelectorDetermination.lean and verified that its statements align with the page text, but I could not run Lean to check the formal machine proof or its dependencies (no Lean environment available here).
- I could not re-compute or independently verify numerical benchmark values reported on linked pages (for example Re ≈ 1.9972 bohr in linked/iqa-model.html, closure or per-atom numbers) because the numerical data and computational runs that produced them are not included in this review package.
- I could not check the contents of external cited primary literature beyond the provenance tags in the page; verification of assertions that rely on detailed proofs or numerical data in those external works would require consulting the cited publications themselves.

Run of the final read: Run 2026-12-11T22:17:32 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 77 s.

## Full review (2026-12-11): Codex gpt-6-astra ultra

**Rounds: 3. Final verdict: PASS.** The page changed after the last round, by the edits made in response to its findings; the final page has sha256 `ac995926a597bff3760a2924d3b709ffe6d30714e799ff3b87e5b12ed7641c83`. The status is left for the coordinator to set at merge.

The coordinator reported on 2026-12-11 that the Codex quota was exhausted (runs end with exit code 75; it returns at 2026-12-18 22:23), so the round that would have followed the third was not attempted. The edits made after round 3 were read by the Wolfram AI instead (model gpt-5.4); that read is the last section of this record.

The maintainer decided on 2026-12-11 that every page whose mathematics changed gets a Codex review. Codex (model gpt-6-astra, reasoning effort ultra, read-only sandbox) read a snapshot of the full package of the page (the page and the page before the realignment, the word diff, the glossary, the register, the determination theorem, the standards, the linked pages and the assets, if any), with the original full-review prompt of the realignment (the prompt of the Gemini review) and a block that asks for an independent re-derivation of the mathematics, of the numbers against the data and of the citations. The outputs, the prompts and the snapshots are in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/codex-out/`.

- Round 1 read the page with sha256 `b7740f7ebd021faac7963c60658c73598269e07df4c32be54c62e3cac03a00e1` (finished 2026-12-11 22:33; prompt sha256 `39894d560e2bbecdbc827df3084dbbc30d5a1feedec608ed6107c463d22a337a`).
- Round 2 read the page with sha256 `1986ed6f5bd7e841f252f2351a680af4c0c9fb981ac32f79d45ee8fa38e37713` (finished 2026-12-11 22:51; prompt sha256 `fc22ce06eb06805cd1ce09c048e0703f41d72226801e5bbf29cb20ae72dba1cd`).
- Round 3 read the page with sha256 `da85c77d5cfeb751328f55781e3b74dd12a0e7374d04ef16295f0f82610029bc` (finished 2026-12-11 23:02; prompt sha256 `5068c32c6d26a685969feb286662144cadc81e0ca3c60b19f44e31ec1807a903`).

Findings and dispositions:

- **Round 1: CHANGES REQUIRED.**
  1. BLOCKING. Decay at infinity does not make the whole-space integral of a divergence vanish (the field Q = r/(1+|r|^2)^(3/2) decays and has total flux 4 pi); the bulk equations are unchanged under compactly supported variations regardless. *Disposition:* Applied: the sentence of the opening and the label "assuming zero total outward flux at infinity".
  2. BLOCKING. Restrictions on the divergence family are presented as necessary consequences (four conditions; "in a local second-order theory"; "must be strictly gauge-invariant"; and a figure text). *Disposition:* Applied in the three places of the HTML: they are now assumptions of this classification. The figure text "breaks universality / gauge" is inside a registered figure and is left.
  3. BLOCKING. The multicomponent stress continuation assumes a common improvement coefficient for all species. *Disposition:* Applied, in the words of the reviewer.
  4. BLOCKING. Zero normal gradient does not make the local Laplacian term vanish; its regional integral vanishes. *Disposition:* Applied: the label of the underbrace and the label of the equation box.
  5. BLOCKING. The bare classical field expression is identified with the complete molecular IQA energy; the linked page includes nuclear self-field subtraction and exchange-correlation contributions. *Disposition:* Applied: the underbrace, the sentence that introduces the display (it now says what the displayed family assumes and what the molecular construction adds) and the parenthesis "(the classical Maxwell field-energy representative)".
  6. BLOCKING. The claimed selection of lambda = 0 as soon as external fields and radiation enter contradicts the linked IQA page, which says those extensions require separate derivations. *Disposition:* Applied, in the words of the reviewer, which agree with the text of the linked page.
  7. BLOCKING. A reduced-state von Neumann entropy is an entanglement entropy only for a pure global state. *Disposition:* Applied.
  8. BLOCKING. The divergence of kinetic fluctuations as the basis nears completeness is stated unconditionally. *Disposition:* Applied: the parenthesis now says that the existence and the limit depend on the operator domain, the boundary state and any regularization.
  9. ADVISORY. State the scope of the Fock factorization (the full nonrelativistic Hilbert space). *Disposition:* Applied: a paragraph after the heading of section 4.
  10. ADVISORY. The logarithmic-gradient velocity is undefined where the density vanishes. *Disposition:* Applied: "on whose positive-density patches the velocity defined here as".
  11. BLOCKING. A rhetorical question as a list heading and a figurative label remain. *Disposition:* Applied to the list heading and the label of the equation box. The accessibility text of the registered figure ("cancelling") is left with the figure.
  12. ADVISORY. The SVG uses CSS variables where the guardrail asks for hexadecimal colors; a palette is proposed. *Disposition:* Not applied. The figure is registered by hash, the palette proposed is not verified against the stylesheet, and the built page carries the registered figure.
- **Round 2: CHANGES REQUIRED.**
  1. BLOCKING. The shifts of the Lagrangian and of the kinetic density have the same sign; the Schroedinger Lagrangian contains minus the kinetic density, so they must have opposite signs. *Disposition:* Applied: G minus the divergence of Q.
  2. BLOCKING. The derivative restriction of round 1 (on the matter Lagrangian density) excludes the divergence family being kept; the classification restricts the boundary vector. *Disposition:* Applied: the boundary vector Q is assumed to be a universal real bilinear expression with one covariant derivative in each term. This replaces the wording that round 1 had asked for.
  3. BLOCKING. A fixed external potential generally breaks translation invariance; the balance law follows from the local translation identity with an external-force term. *Disposition:* Applied.
  4. BLOCKING. The diagram text "breaks universality / gauge" associates boundary tailoring with broken gauge invariance. *Disposition:* Not applied: the text is inside a registered figure; the surrounding text no longer says it.
  5. BLOCKING. Local electrostatic flux is confused with net flux: a nonzero local flux does not make the regional energies differ; the difference is the net surface flux. *Disposition:* Applied: the sentence now says that zero flux of the density does not require zero net electrostatic flux, and that the regional energies of the charge-potential and the classical Maxwell representatives differ by the surface integral, nonzero only when the net surface flux is. The example of HeH+ and its link to the HeH+ page went with the sentence it illustrated, because the page does not establish that the net flux is nonzero there; the IQA page stays linked in three other places.
  6. ADVISORY. "Together, these four symmetry conditions rule out every artificial Q" exceeds the classification. *Disposition:* Applied: "The conclusion is restricted to the stated class:".
  7. ADVISORY. The electrostatic potential needs its reference. *Disposition:* Applied: fixed to vanish at spatial infinity for the isolated source.
  8. ADVISORY. A reduced atomic state need not be mixed. *Disposition:* Applied: "reduced density operator".
  9. ADVISORY. The registered figure keeps "cancelling". *Disposition:* Not applied: inside a registered figure.
- **Round 3: PASS.**
  1. ADVISORY. The diagram text "breaks universality / gauge" and the caption sentence "universality and gauge covariance rule out state-tailored Q" imply that a tailored boundary vector necessarily violates gauge invariance; its exclusion follows from the assumed universality. *Disposition:* Applied to the caption: "the stated universality assumption excludes state-tailored". The text inside the registered figure is not changed.
  2. ADVISORY. The mass-weighted density follows when the common coefficient multiplies each species' inverse-mass kinetic prefactor; equal coefficients on the density improvements would give the unweighted sum. *Disposition:* Applied, in the words of the reviewer.
  3. ADVISORY. The overlap matrices of the domains support electron-number moments, not spatial multipole moments. *Disposition:* Applied: "electron-number moments".
  4. ADVISORY. The accessible text of the registered figure keeps "cancelling". *Disposition:* Not applied: inside a registered figure.

What the reviewer could not check in the last round (its own list, shortened):
- Bibliographic numbers against independent sources: primary publications, abstracts and DOI records are absent. The following volume:page/article identifiers and years remain independently unchecked, although they match the original page:
- Cohen and Anderson references: 70:788 (1979); 80:4277 (1984); 114:8884 (2010); 39:1051 (2018).
- Bader and Cassam-Chenaï–Jayatilaka references: 73:2871 (1980); book publication year 1990 and chapters 5 and 8; 49:13348 (1994); 105:213 (2001); 105:276 (2001).
- Nasertayoob, Shahbazian and collaborators: 108:1477 (2008); 110:1188 (2010); 111:2788 (2011); 132:1365 (2013); 24:5401 (2018); 118:e25637 (2018).
- Stress references: 32:3780 (1985); 37:10176 (1988); 65:224117 (2002).
- Subsystem references: 111:373 (2004); 126:094102 (2007); 15:1079 (2019).
- Historical attribution of the individual claims and the asserted [read] provenance cannot be independently established from this package.
- The water example’s two bond saddles cannot be checked against a calculated density: its page and data are absent. The symmetry argument establishing zero normal density gradient on a reflection plane is valid.

## Read of the changes since the last Codex round (2026-12-11): Wolfram AI, gpt-5.4 through Wolfram AI Access (LLMSynthesize)

**Reads: 1. Final verdict: PASS.** The final read had the page with sha256 `ac995926a597bff3760a2924d3b709ffe6d30714e799ff3b87e5b12ed7641c83` (the final page). The status is left for the coordinator to set at merge.

This verdict covers the edits made since round 3 and the rest of the page as the reader saw it. The reader was told not to raise again the findings of Codex that were left unapplied (the text inside the registered figure), and it did not.

The Codex round that would have followed round 3 could not run: the coordinator reported on 2026-12-11 that the quota of Codex was exhausted (runs end with exit code 75; it returns at 2026-12-18 22:23); the author did not attempt a further Codex round. The maintainer's rule is that no review waits, and the coordinator directed that every Codex review still owed go to the Wolfram AI review server, focused on what changed since the last reader. This is that read. Codex reviews that had finished stand as recorded in the section above.

The package held the page as it was then (large SVG blocks replaced by markers), the word diff of the page as Codex read it in round 3 against that page, the site rules, the glossary, the register of postulates, the determination theorem, the standards table and the text of the pages that this page links to. It held no earlier record, no AGENTS.md, no file that names the maintainer, no e-mail address and no path under a home directory (a scan for the maintainer's name and user name, for e-mail addresses and for home and scratch paths found none; the page and the linked pages name the authors whom they cite, as a scientific text must). The prompt asked for a focused read: the flagged items below (the edits since round 3, each with the finding that led to it) first and in depth, then the rest of the page. The model was gpt-5.4 for every read (the first choice; no fallback was needed). The outputs and the packages are in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai-out/` and `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai3/commentary-anderson-ayers-divergence/`.

- Read 1 had the page with sha256 `ac995926a597bff3760a2924d3b709ffe6d30714e799ff3b87e5b12ed7641c83` (finished 2026-12-11 23:26; model gpt-5.4; prompt sha256 `8f6216f55ffa246b374674bccfbbd520f237614d8727a7e66ac32b7e4b43af23`; the page file of the package, sha256 `5a9e496590823743faaeddcbd01424788622b49227c759f4fc7f3482df8f940f`).

Flagged items (the edits since round 3), with the reviewer's judgment of each in the final read:

1. Section 2, the caption of the figure "Separating the three levels". Reason for the edit: The previous reader found that the earlier wording ("universality and gauge covariance rule out state-tailored Q") implies that a tailored boundary vector necessarily violates gauge invariance, whereas a vector constructed from the density can be gauge invariant; its exclusion follows from the assumed universality. *Reviewer:* CORRECT. Within section 1’s stated classification, state-tailored <math><mrow><mi>𝐐</mi><mo stretchy="false">(</mo><mi>𝐫</mi><mo stretchy="false">)</mo></mrow></math> is excluded by the universality assumption in item 1, not by gauge invariance alone; item 2 itself allows gauge-invariant vectors built from the state, especially for spinors.
2. Section 1, the item on Noether and Ehrenfest stress-tensor compatibility, the parenthesis on the trace. Reason for the edit: The previous reader found that the mass-weighted density follows when the common coefficient multiplies each species’ inverse-mass kinetic prefactor; equal coefficients multiplying the density improvements directly would give the unweighted sum of the species densities. *Reviewer:* CORRECT. Given the wording “a common dimensionless improvement coefficient multiplying each species’ inverse-mass kinetic prefactor,” the improvement term for each species carries the same coefficient on its kinetic prefactor and so the traced sum is proportional to the Laplacian of the mass-weighted multicomponent density <math><msub><mi>Γ</mi><mtext>MC</mtext></msub></math>, matching the glossary definition.
3. Section 4 (Fock-space and partial-trace observables), the list item on populations. Reason for the edit: The previous reader found that domain overlap matrices support electron-number moments, whereas spatial multipole moments need spatially weighted matrix elements. *Reviewer:* CORRECT. As written, the item is limited to “Populations, electron-number moments, and electron-number distributions,” and the cited dependence on “the domain overlap matrices” matches those quantities; the previous overbroad label about moments in general has been corrected.

Not changed, listed to the reviewer for information:
- The text inside the registered figure ("breaks universality / gauge", and "cancelling" in the accessible description) is not changed.

Findings and dispositions:

- **Read 1: PASS.**
  1. ADVISORY. In the sentence "The conclusion is restricted to the stated class ...", "gauge covariance" could read "gauge invariance", the term of the item that states the condition ("strictly gauge-invariant"). *Disposition:* Not applied. "Gauge covariance" is the term of the heading of section 1 and of the card, and the sentence refers to a construction with covariant derivatives; changing one sentence would leave the page inconsistent with its heading. Listed for the maintainer.

What the reviewer could not check in the final read (its own list, shortened): it cannot open links or run commands, and it checks numbers only against the data in the package.
- External primary literature and DOI/abstract records cited in the references could not be opened from the package, so bibliographic accuracy beyond internal consistency was not checked.
- The statement “Summary Hub section 3 (page currently in review)” points to material not included as an in-package linked page, so support for that cross-reference could not be checked.
- The statements about “the water page (page currently in review)” could not be checked against that page because it is not in the package.
- The note in the prompt about unchanged text inside the registered figure could not be verified against the SVG content, because the SVG is replaced by a marker and is not editable here.
- XML parsing and build-time checks cannot be run in this review environment; only manual inspection of the inlined text was possible.
- No numerical provenance data are provided for any computed values because this page adds or changes no numeric data; there were therefore no changed numbers to verify against source datasets.

The reviewer's own account of what it checked in the final read (reported as given; the author did not verify it):
- Mathematics: Re-derived the three flagged items against the page’s stated assumptions, the glossary definition of <math><msub><mi>Γ</mi><mtext>MC</mtext></msub></math>, and the logical distinction in SelectorDetermination between nondetermination by tested criteria and determination by the...
- Numbers: Confirmed from diff-since-reader.txt that the edits add or alter no numbers.
- Citations: Checked internal glossary anchors ../glossary/#selector and ../glossary/#determination; both exist in glossary-text.html. Checked the linked pages in linked/ as far as provided: commentary-cioslowski-dirac and iqa-model support the sentences that cite them.
- Writing rules: The changed text is in plain scientific prose, American English, uses the site’s AIM terminology, and does not state that the action defines the atoms.
- Message fit: The changed text fits the stated message: the action gives balance laws for every region, the tested criteria do not determine atoms, and the selector postulate chooses the basins.

Run of the final read: Run 2026-12-11T23:26:32 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 21 s.

## Cross-page sweep (2026-12-12), item 10: American spelling and the terms for the interatomic surface

- **Scan:** a morphological scan (rules for -ise, -yse, -our, -re, -lled and -lling, -wards, ae and oe, and a list of other British forms) of the visible text, the MathML text, the SVG text and the attributes (aria-label, alt, title, content) of all 87 pages in `site/articles`, of the figure sources (`site/figures/*/*.tex`, `figures.json`), of `site/shared/*.js`, of `site/text-diagrams.json` and of the templates, and of the final text of the 22 study pages built with `--rfwb` (their text is corrected by the `edits` lists of `site.json` and shows no British form). A search for the word "wall" in the same files found only identifiers and file names (`check_walls.log`, `*.walls.json`, `wall_s`), "wall-clock", the NIST file names `wall_2018.pdf` and `wall_2022.pdf`, and the walls of the box potentials in `toy-views.js`; the interatomic surface is called a surface, a zero-flux surface or a basin boundary throughout.
- **Changed here:** the aria-label of the pinned figure on this page read "cancelling" and now reads "canceling" ("a wavy net-zero-flux surface with canceling inward and outward patches"). Because the page's original SVG is pinned by its SHA-256 in `site/figures/figures.json`, the manifest entry (the hash of the edited SVG element, the original aria text and the label) and the aria-label of the committed replacement SVG changed with it; the TeX source and its hash are unchanged, and the replacement SVG differs from the committed one in that attribute only. The visible text of the page is unchanged.
- **Left as it is, for the owners or the maintainer:** (1) `research-toy-lchem` ("centre", "afterwards", and "two-centre" in the aria-label of its pinned figure) and the toy JavaScript: the toy follow-up branch (merge-item0) edits the same sentences; (2) `site/shared/rfwb-views.js`, `toy-views.js`, `scene-render.js`: comments and option names with "colour", "centre", "greyed", and the aria-label "coloured by basin" (`rfwb-views.js` line 141); the files are exact copies of the research code's assets (the provenance table of `site/shared/PROVENANCE.md` records their SHA-256), and the study pages call their option names, so the change belongs in the research code; (3) the strings of `site.json` that carry British forms (the card of the section Zoo: "catalogue"; the cards of `h2p-bo`, `hehp-bo`, `research-jensen-gto-vs-eto`, `h2p-nonbo`, `toy-harmonic`: "two-centre", "centre-of-mass", "tunnelling"; the title, card and question of `h2p-tunnelling`: "Tunnelling"; the labels of `h2p-sta` and `toy-double-delta`: "two-centre", "centres"), which are titles and cards for the maintainer's table; (4) the figure sources `site/figures/qa-heating-molecules/heat-lab.tex` and `site/figures/research-toy-spacetime/toy-umbilic.tex` ("centre"), which are not registered in the manifest and are not on any page; (5) the headings and the Zoo data that carry "catalogue" and "unlabelled" (`dirac-zoo.js`, the pinned data). "Afterwards", "onwards" and "backwards" (six places on five pages, and five more on `research-toy-lchem`) are accepted American forms and are not changed. The literal header keyword `CENTRE ASSIGNMENTS` of the AIMPAC format in `wfx-standard` is a file-format string and is not changed.
- **Review:** these edits are read by a focused pass (the section "Focused read of the sweep commits (2026-12-12)" below). The status in `site.json` is not changed.

## Focused read of the sweep commits (2026-12-12)

- **Reader:** Wolfram AI, gpt-5.4 through Wolfram AI Access (LLMSynthesize, review server, Wolfram Language 15.0.1), 2026-12-12; one package for each group of sweeps. Packages and reports: `build/review-packages/sweep-2026-12-12/` (git-ignored; folders `round1` to `round4`, `reports`). No package carried a personal name, an e-mail address, a home path, the approvals file or `STATE.md` (scan: 0 hits). Codex was not called (quota until 2026-12-18 22:23).
- **Scope:** the change of each sweep in its context (word-level difference of the page text), the passages of the whole site on the same subject (coverage lists), and the rule the change must meet. This is not a full read of the page: the earlier reads in this record stand for the text that these changes did not touch. A round counts as read only for the text of its package.
- **Commits read:** d80d4d4 (sweep 10).
- **Rounds and findings:**
  - Package P5 (sweeps 7, 9 and 10), round 1 (run 01:10): CHANGES REQUIRED for one remaining name hit in the privacy scan of sweep 9 (the host name of the site in one record), masked in 53b9c8d; round 2 (run 01:20): PASS. Sweep 10 (American spelling in two pinned figure labels): CONFIRMED in rounds 1 and 2. The page's figure hash, the manifest entries (`sha256`, `original_aria`, `label`) and the replacement SVG agree.
- **Final state:** no blocking finding is open on the text that these commits changed, apart from the follow-up wording after the proof-status read where it is named above, which was not read again. The status in `site.json` follows the table that the maintainer accepted (`reviews/site-merge-2026-12-12.md`).
- **sha256 of the page after the last commit read:** `137295750b3975537ca90cf62287f67cba6022f2d0a4919f1ead5be7b18d7390`.
- **sha256 of the prompt of each round:** P5: `280b371960b6f80738760729e000204fc265e849d158820279e382d217a4f6d1`, `a2d3c7ec907c81c8e61a688de943a59beacd5562ed8f0d669f18cbe8d4df4a55`.
- **Could not check:** The reader could not run code, open links or read files that the package did not inline. The reader could not run the scans or open the 35 changed records; it read the rules, the scan result and the before-and-after lines of the package.
