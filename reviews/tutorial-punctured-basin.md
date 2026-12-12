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

- **Changes:** Two sentences in section 1 say that the basin is the one that the selector fixes (the selector is the field whose gradient flow cuts space into basins, here the electron density), that the proof of the determination theorem assumes a continuously differentiable field, and that the cusp at a point nucleus lies outside it (glossary links).
- Three sentences no longer use "selector" for the zero-flux condition: the interatomic surface is a boundary of the basins that the selector, the electron density, fixes, so the density gradient has zero flux through it. The title suffix names AIM. The opening says that the contribution of the sphere to the surface integral approaches a finite energy after the nuclear self-field is subtracted (a clause added after the Codex review).
- **sha256:** before this realignment `9f353e539af053dd07a2599cfd7dcff68a92b572d7f02e7069a3348fb23ee4aa`; after `d14a0dc31c0f1234d60f71773686e5c9b7cd2bf41ebfc81cc970931cea20ab11`.
- Self-checks before submission: the preview build reports 0 problems; no pinned drawing was edited; American spelling (an en_US and en_GB dictionary comparison and a stem search); no "wall"; no quotation; no numeric token differs between the old and the new text.
- Full review: see the next section. The page's status is left for the merge.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Reviewer:** the Wolfram AI (`LLMSynthesize` with model gpt-5-mini through Wolfram AI Access), a model of a different family from the page's author. It reads the inlined text of the package (the new page, the diff, the old page, the earlier record, the register, the Lean statements, the glossary and a guard report of mechanical checks), and its output is not infallible: each finding was judged and is listed below with its disposition.
- **Rounds:** 2. **Final verdict:** PASS (no blocking finding). **sha256 of the page the final round read:** `d938f19a9da1b80aacdd081b42061e61ff654622c8980d4acd34afe30a229263`.
- **Findings and dispositions:**
  - Round 1, finding 1 (NOTE): the added sentence on the selector and the determination theorem is terse; it proposed tying the claim to the hypotheses of the theorem in a longer sentence. **Rejected.** The sentence names the one hypothesis that matters here (a continuously differentiable field, so the cusp is outside) and links the glossary entries that give the rest.
  - Round 1, finding 2 (NOTE): "the gradient has zero flux" should name the field. **Applied.** Now "the density gradient has zero flux through it".
  - Round 1, finding 3 (NOTE): the moving-basin sentence could cite the selector postulate and the hypotheses of the determination theorem. **Rejected.** The page treats the nonrelativistic density; the selector postulate concerns J0 for Dirac-Maxwell systems, and the sentence already says that a spacetime balance needs further calculations.
  - Round 1, finding 4 (NOTE): the Blanco and others reference is correct. **No change.** Confirmed against the earlier record.
  - Round 1, finding 5 (NOTE): nothing else differs from the old page. **No change.** Confirmed.
  - Round 2, finding 1 (NOTE): the title suffix names AIM, as the naming standard requires. **No change.** Confirmed.
  - Round 2, finding 2 (NOTE): the sentence defining the selector and excluding the point-nucleus cusp is accurate in strength and hypotheses; it offered a version naming the hypothesis "C1, Tame". **Rejected.** Tame is a Lean identifier; the page says "continuously differentiable", as the glossary does.
  - Round 2, finding 3 (NOTE): the sentence on the interatomic surface as a basin boundary agrees with the glossary. **No change.** Confirmed.
  - Round 2, finding 4 (NOTE): the reworded caption is geometrically correct. **No change.** Confirmed.
  - Round 2, finding 5 (NOTE): the moving-basin sentence is consistent with the naming standard and the glossary. **No change.** Confirmed.
  - Round 2, finding 6 (NOTE): the function name qtaim_eval_maxwell_fields_batch is a library identifier and keeps QTAIM. **No change.** Confirmed.
  - Round 2, finding 7 (NOTE): no numeric token differs. **No change.** Confirmed.
  - Round 2, finding 8 (NOTE): the one reference is the established IQA citation, verified in the earlier record. **No change.** Confirmed.
- After round 1 the author also added, unprompted, a definition of the selector at its first use on the page (the field whose gradient flow cuts space into basins, here the electron density); round 2 read the page with it.
- **What the reviewer could not check:** it cannot open links or run commands, so it did not follow links, build the page, open the drawings (elided in its package) or run the Lean proofs (it saw statement excerpts); it checks numbers only against the data in the package, which holds the page's own text and no archived calculations. The guard report supplied the mechanical checks (XML, build, links, spelling, joined words).

## Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items

- **Why:** the maintainer decided on 2026-12-11 that no review waits for another reviewer; the items below were flagged as carrying new or changed mathematics, a statement of the determination theorem, or a statement about a Lean result, and are read once more by the Wolfram AI (`LLMSynthesize` with model gpt-5-mini, through the review server).
- **How:** the page's full-review prompt, with a focus section that names the flagged items, and the Lean sources (`SelectorDetermination.lean`, `BasinIntFlow.lean`, `BasinsPartition.lean`) verbatim in the package, so that the reviewer checks the page against the Lean text itself and not against a summary.
- **Flagged items:**
  - Section 1: the two sentences that say the basin is the one that the selector fixes (the selector is the field whose gradient flow cuts space into basins, here the electron density) and that the proof of the determination theorem assumes a field with stated regularity, so that the cusp at a point nucleus lies outside it and the page takes the basin as given.
  - The sentences that say the interatomic surface is a boundary of the basins that the selector fixes, so that the density gradient has zero flux through it (section 1 and the caption of the first figure), and the sentence on a moving basin.
- **Reads:** 2. **Final verdict:** PASS (no blocking finding) in both reads. **sha256 of the page the final read saw:** `01f6b502562cff82d1c9f061fd3e06c41cccfcdcfe05c75327962996c3dad604`.
- **Findings and dispositions:**
  - Read 1, finding 1 (NOTE): "assumes a continuously differentiable field" is incomplete against the Lean hypothesis class, which is once continuously differentiable, bounded and Lipschitz (Tame in BasinIntFlow.lean); it proposed naming the class and the file. **Applied in part.** The sentence now reads "assumes a gradient field that is continuously differentiable, bounded and Lipschitz on all of space, so the cusp of the density at a point nucleus lies outside it", which is the wording of the glossary and of the page on Bader's atoms. The Lean name and the file name stay off the page (names, not codes).
  - Read 1, finding 2 (NOTE): "this page takes the basin as given" is terse; it proposed saying that the page excises small balls about the nuclei. **Rejected.** The next sentences of the paragraph say it (the basin is clipped at a large sphere and disjoint balls are removed about the nuclei).
  - Read 1, finding 3 (NOTE): the sentence that the interatomic surface is a boundary of the basins that the selector fixes, so that the gradient of the density has zero flux through it, is correct and agrees with the glossary; it offered a longer wording. **Rejected.** No gain in clarity.
  - Read 1, finding 4 (NOTE): the moving-basin sentence is consistent with the glossary; it proposed saying that the statement is instantaneous. **Rejected.** The sentence already says "at each instant", and its next clause says what a spacetime balance needs.
  - Read 1, finding 5 (NOTE): the title suffix names AIM, as the naming standard requires. **No change.** Confirmed.
  - Read 2, finding 1 (NOTE): "lies outside it" could be read as spatial; it proposed saying that the cusp violates the regularity so that the theorem excludes point nuclei, with the Lean name. **Rejected.** The sentence follows the glossary ("A point nucleus is therefore outside their hypotheses"), the Lean name would put a code on the page, and the sentences that follow say what the page does about the cusp.
  - Read 2, finding 2 (NOTE): the sentence on the interatomic surface is correct; it proposed adding the reason, that gradient paths are tangent to the surface and do not cross it. **Rejected.** Optional; the sentence is correct as written, and the glossary gives the reason.
  - Read 2, finding 3 (NOTE): nothing else differs from the old page, and no numeric token differs. **No change.** Confirmed.
- The first read returned a service error (HTTP 500) at its first submission and was submitted again unchanged. After the edit that followed the first read, the second read saw the page as edited.
- The page was edited again in answer to the Codex review; see the next section.
- **What the reviewer could not check:** it cannot open links or run commands, so it did not build the page, follow links, open the drawings (elided in its package) or run the Lean proofs; it read the Lean files as text, and it checks numbers only against the data in the package.

## Full review (2026-12-11): Codex gpt-6-astra ultra

- **Reviewer:** Codex (model gpt-6-astra, reasoning effort ultra), run read-only in a scratch copy of the review package. It is a model of a different family from the page's author and from the earlier reviewer of the page. The prompt is the full-review prompt of the page with a section that asks for an independent re-derivation of the mathematics, a check of the proof-status wording against the Lean sources, and a check of every citation; the package holds the page, its diff, the register, the glossary and the Lean files `SelectorDetermination.lean`, `BasinIntFlow.lean`, `BasinsPartition.lean` verbatim.
- **Reads:** 2. **Final verdict:** PASS in both reads (no blocking finding). **sha256 of the page the final read saw:** `d14a0dc31c0f1234d60f71773686e5c9b7cd2bf41ebfc81cc970931cea20ab11`.
- **Findings and dispositions:**
  - Read 1, finding 1 (NOTE): the opening says that the contribution of the sphere to the surface integral approaches a finite energy as the sphere shrinks, but the finite limit needs the subtraction of the nuclear self-field; without it the inner contribution contains Z^2/(2 epsilon). **Applied.** Right. The opening now reads "After the nuclear self-field is subtracted, the contribution of that sphere to the surface integral approaches a finite energy as the sphere shrinks."
  - Read 2, finding 1 (NOTE): the change summary of the prompt omits the edit of the opening. **No change.** A remark on the prompt and not on the page; the change description of this record now names the edit, and the prompt's change list was completed.
  - Read 2, finding 2 (NOTE): the sentence on a moving basin could begin "Over time intervals in which the basin boundary moves regularly", because a boundary velocity need not exist at an instant of topology change. **Rejected.** Optional, and the reviewer notes that the paragraph does not claim to treat such instants; the sentence follows the glossary.
- The reviewer re-derived, independently of the page: that the hydrogen density has direction-dependent limits of its gradient at the nucleus, so that its gradient cannot satisfy the regularity of the determination theorem, which supports the sentence on the cusp; that the gradient is tangent to a smooth basin boundary, so that the zero flux holds on the smooth pieces; the sign of the Reynolds-transport balance; the punctured Green identity, the sign of the inner-sphere term (one half of Z times the regular potential) and the decomposition of the pair energy into full intra-atomic and half interatomic parts; the analytic values of the charge-cloud example (including the coefficients of the table, by exact rational arithmetic) and of the hydrogen example. It read the Lean statements and proof bodies of the determination theorem and of the hypothesis class, and found the page's statement of the hypotheses correct.
- The reviewer confirmed the one citation (Blanco, Martin Pendas and Francisco, J. Chem. Theory Comput. 1, 1096-1109, 2005, with its DOI) with high confidence for every bibliographic field.
- **What the reviewer could not check:** it cannot open links, so it checks citations from its own knowledge and says how sure it is; it ran no Lean checker and no build, so it read the Lean files as text; it checks numbers only against the data in the package.
