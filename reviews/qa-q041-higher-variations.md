# Independent review: qa-q041-higher-variations

- **Page:** site/articles/qa-q041-higher-variations.html (slug: qa-q041-higher-variations)
- **Reviewed HTML SHA-256:** 1ac4690a7a628859826012f6ec5d06f714ff85ed938e0def2419281c1135cd4e
- **Verdict:** **passed**, within the explicitly stated fixed-region, real-amplitude scope and the two toy variational examples.
- **Reviewer scope:** independent algebraic re-derivation of the displayed identity and path derivatives, independent derivation of the specified two-orbital determinant energy, exact stationary-phase derivative check, and markup/link checks. The existing Dirac action-ordering premises were checked against the reviewed record reviews/research-dirac-surfaces.md and its held-surface derivation; this review does not reopen that study's unrelated calculations.

## Claim checks

1. **Fixed-region identity.** For the stated component-gradient ordering, a stationary Dirac eigenstate in a static scalar potential, and real w, the local product rule is
   \[
   a_g[w\psi]=c^2\Gamma_e|\nabla w|^2+c^2w\nabla w\cdot\nabla\Gamma_e+\frac{c^2}{2}w^2\nabla^2\Gamma_e.
   \]
   Integrating the last term by parts cancels the cross term and leaves
   \[
   \mathcal A_g[w\psi;\Omega]=c^2\int_\Omega\Gamma_e|\nabla w|^2\,dV+
   \frac{c^2}{2}\oint_{\partial\Omega}w^2\partial_n\Gamma_e\,dS.
   \]
   This matches the fixed-region component-gradient result in the reviewed Dirac study. The page correctly defines the density as \(\Gamma_e=J_e^0=\psi^\dagger\psi\ge0\), and limits the claim to this action ordering and variation.

2. **Straight and curved amplitude paths.** On the fixed region, \(w=1+\epsilon f\) gives first derivative \(c^2\oint f\,\partial_n\Gamma_e\,dS\); arbitrary smooth real boundary traces imply pointwise zero flux at a regular boundary. On that surface the exact difference is \(c^2\epsilon^2\int\Gamma_e|\nabla f|^2dV\), so the second derivative is twice that coefficient and all straight-path derivatives of order at least three vanish. The page correctly says the quadratic form is semidefinite. For \(w=1+\epsilon f+\epsilon^2g/2\), expansion gives the cubic coefficient \(c^2\int\Gamma_e\nabla f\cdot\nabla g\,dV\), the quartic coefficient \(c^2\int\Gamma_e|\nabla g|^2dV/4\), and third path derivative six times the cubic coefficient. This is path curvature through the Hessian, not a nonzero third functional derivative. The moving-surface discussion does not infer shape derivatives from the fixed-region identity.

3. **Cubic fold example.** For \(V=Fq\), \(F\ne0\), the stated phase has \(\partial_p\Phi=q-q_t+p^2/(2mF)\), \(\partial_p^2\Phi=p/(mF)\), and \(\partial_p^3\Phi=1/(mF)\). At \(q=q_t=E/F\), \(p=0\) is the degenerate stationary point with nonzero cubic derivative. The cubic Fourier phase reduces by rescaling to the Airy integral, as stated.

4. **Quartic H2 example.** I independently expanded the determinant with \(\phi_\alpha=g\cos\theta+u\sin\theta\) and \(\phi_\beta=g\cos\theta-u\sin\theta\), using normalized orthogonal gerade/ungerade canonical RHF orbitals. For opposite spins the energy is the sum of the two one-body expectations plus \((\phi_\alpha^2|\phi_\beta^2)\); parity removes the odd mixed Coulomb terms. With \(x=\sin^2\theta\), the linear coefficient is
   \[
   2[(h_{uu}-h_{gg})+J_{gu}-J_{gg}-2K_{gu}]
   =2[(\epsilon_u-\epsilon_g)-J_{gu}-K_{gu}]=2\Delta,
   \]
   using the closed-shell RHF Fock eigenvalues \(\epsilon_g=h_{gg}+J_{gg}\) and \(\epsilon_u=h_{uu}+2J_{gu}-K_{gu}\). The quadratic coefficient is \(J_{gg}+J_{uu}-2J_{gu}+4K_{gu}=(g^2-u^2|g^2-u^2)+4K_{gu}=D\). The Coulomb bilinear is nonnegative; its two contributions cannot both vanish for normalized orthogonal g and u, so D is strictly positive. Thus the stated polynomial is exact in this determinant family. At \(\Delta=0\), \(E-E_{\rm RHF}=D\sin^4\theta=D\theta^4+O(\theta^6)\); the energy is even under \(\theta\mapsto-\theta\). The page explicitly limits this result to the ansatz, rather than the exact molecular ground state.

## Markup and scope checks

- The article fragment parses as XML when wrapped in the build's article-source root.
- Zero exclamation marks, raw backticks, and mathvariant="bold"; no SVG blocks are present.
- Its local links resolve to research-dirac-surfaces and research-second-variation; both entries are currently marked passed in site.json.
- The page distinguishes the fixed-surface identity from moving-surface variations and from the fold and molecular examples. It makes no general higher-order Dirac response claim.

This verdict is for the recorded page hash and these scoped claims. It is not a fresh review of the linked studies, a general theorem for complex/spinor variations, a moving-boundary calculation, or a claim about the exact H2 ground state.

## Realignment (2026-12-11)

- **Page:** `site/articles/qa-q041-higher-variations.html`, sha256 `524e36f5129a201b21e6ada1b5b990f4bd0df0d219b8d23ce257ec998e4d5fbb`. Before this realignment (commit 56981f8): `1ac4690a7a628859826012f6ec5d06f714ff85ed938e0def2419281c1135cd4e`.
- **Verdict:** full review done by the Wolfram AI on 2026-12-11, final verdict PASS (see below); Gemini recheck: after 2026-12-12 20:48 CST. The verdict above holds for the text before the realignment only.
- **Class:** content and framing. The opening was rewritten and framing was added. The page therefore needs a full review and does not qualify for the quick diff check that is reserved for changes of names, terms, spellings or links only.
- **Reviewer:** the Wolfram AI (model gpt-5-mini through Wolfram AI Access, `LLMSynthesize`), approved by the maintainer on 2026-12-11 in place of the Codex review that the usage limit blocked (every `codex exec` run stopped at once with "You've hit your usage limit" until 2026-12-16). It is a different model family from the author and it is not infallible; each of its findings was judged, as listed below.
- **What changed:** Title (question number dropped; AIM), meta description and lede (neutral question; says what no variation of this kind decides). Section 1 says that the action used is not the first-order Dirac action. Section 2 says that zero flux is the natural boundary condition of the fixed-surface amplitude variation, that every surface made of gradient lines satisfies it, and that it does not single out a basin boundary. Section 4 gains two paragraphs: the change of the regional action under a normal displacement of the boundary (zero for every surface for the first-order matter action; not zero where E^2 > B^2 everywhere on a closed surface for the full action), the dependence on the representative, the selector postulate, the determination theorem, and the Lean status. Section 6 says that none of these variations chooses the atoms. The footer drops the question number.
- **Numbers:** compared token by token with commit 56981f8. Digit tokens added: 0 x1, 2 x6, 4 x3, 8 x1. Removed: 1 x2. The added tokens are the superscript 0 of J0, the exponents 2 of E^2 and B^2 (three formulas), the factor 8 of the field density (E^2 - B^2)/8 pi, and three 'section 4' cross references; the removed tokens are the digit of 'Q41' in the title and the footer. No table, SVG, script or style block exists on the page. Everything else, including every value from a computation, is unchanged.
- **Data:** No data file is involved; the identities are derived on the page.
- **Checks made by the author, not an independent review:** the file parses with `xml.etree.ElementTree` inside the builder's wrapper, with no bold `mathvariant`, exclamation mark or backtick; the preview build reports 0 problems; spelling, the word "wall" and the use of "QTAIM" were scanned, and the page was compared with commit 56981f8 for words, digits or punctuation that a lost trailing space of an edit would have joined to the next word or to an inline tag (none found; the matches left are superscripts and file names, and, where a footer still has two adjacent spans, the same spans as in the baseline). Claims about the register, the Lean files and the notes were compared with lean/POSTULATES.md, lean/QtaimProofs/SelectorDetermination.lean, lean/QtaimProofs/Bridges.lean and HANDOFF.md Part 11: Vanishing of the first-order Dirac density (Bridges.lean), representative dependence of the regional value (SelectorDetermination.lean), HANDOFF.md Part 11 ('Is the action stationary under variations of the J0 surface?'), selector postulate (E9), glossary anchor #determination.
- **Not done:** the reviewer cannot open links or run commands, and it checks numbers only against the data in the package; see the full review below for what that left unchecked.
- **Status:** left to the coordinator, who owns site.json. The final round of the Wolfram AI review passed with no blocking finding; the Gemini recheck of the added mathematics is still due. The numbers of the page are those of the earlier reviewed text; the realignment adds none.

### Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 2. **Final verdict:** PASS, no blocking finding.
- **What the final round read:** `new.html` (the page source; sha256 `af0d6bc039b9e044fe4615ef3afa452e3ca8cbe3b3399f2e940bb2c39499eaaf`) and `new.rendered.txt` (the text edition; sha256 `4dea47ee197754375254fe8857f16adb925ca2bb2ab665ada1196ae93081bc9d`), with the word diff against commit 56981f8.
- **Committed page:** sha256 `524e36f5129a201b21e6ada1b5b990f4bd0df0d219b8d23ce257ec998e4d5fbb`. One edit followed the final round: a space between the two footer spans (finding 1 of round 2), so the committed page differs from the text the final round read only by that space; the join check was run on it.
- **Round 1** (verdict PASS; two minor findings):
  1. Minor, section 4: the clause 'as over most of a molecule' is an empirical claim without a citation. Applied in a different form: the clause now reads 'which the project's notes expect over almost all of a molecule', which is what HANDOFF.md Part 11 says. The reviewer's replacement text was rejected: it adds 'Numerical examples show that ... is positive over large parts of typical molecular regions', which nothing in the package or the notes supports.
  2. Minor, section 4: the first-order formula for the change of the regional action is stated without its provenance. Replacement rejected, point applied: the integral of the action density over the displaced boundary is the standard formula for the change of an integral of a fixed density when its boundary moves, so the reviewer's wording ('derived in the project's notes, not yet proved in Lean') would be wrong for it. The page now says that it is the standard formula, and its closing sentence says that what is derived in the project's notes and not yet proved in Lean is the claim for the full action, that its regional action is not stationary where E^2 > B^2 on the surface.
- **Round 2** (verdict PASS; two minor findings):
  1. Minor, footer: the text edition reads 'Variational CalculusText CC BY 4.0.' because the two footer spans are adjacent. Applied: a space between the two spans. The same adjacency existed before the realignment ('Q41Text'); the footer of qa-crystal-surfaces, which had the same pattern, was fixed too.
  2. Minor, section 4: the anchor '#determination' of the glossary link cannot be confirmed from the rendered glossary, and '#determination-of-the-atoms' is proposed. Rejected: the glossary source has <dt id="determination">, so the page's anchor is right and the proposed one does not exist. The rendered text that the reviewer had does not show ids; a list of the glossary's anchor ids was added to the package for the later rounds and pages.
- **What the reviewer could not check:** It cannot open links or run commands, so it could not confirm the glossary anchor from the built site (the glossary source shows it) and did not run the build or the Lean proofs; it checked the Lean statements only as inlined text. It checks numbers only against the data in the package: this page has no computed data (its identities are derived on the page), and the realignment adds no number except formula constants and section cross references.
- **Gemini recheck:** after 2026-12-12 20:48 CST. The realignment added mathematics to this page (the first-order change of the regional action under a displacement of its boundary, its vanishing for the first-order matter action, and the statement for the full action where E^2 > B^2 on the surface); the recheck covers these.
