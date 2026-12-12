# 2026-12-04: correction checked

**Verdict: passed.** Replacements 1 to 3 below are applied to the page source. The diff against the previous copy contains only those changes (lines 144, 155, 157 and 169). The display equation now reads `π² + Σ·B/c − (i/c) α·E`, the coupling is named `(−i/c) α·E`, and the added sentence states the static-field condition and defines `E_rel`; all 116 `<math>` blocks parse. This resolves the finding below. Only the diff was checked; the rest of the page rests on the earlier review. The built `docs/` copy still needs a rebuild. Separate and older than this change: the `<meta name="description">` tag is not self-closed, so the whole page does not parse under `ElementTree` as `AGENTS.md` requires; ending that tag with ` />` fixes it.

# 2026-12-04: the squared-Dirac identity in section 2 is wrong (changes required)

**Verdict at the time of the finding: changes required (since resolved, see above).** This supersedes the "exact" verdict below for the Kramers–Feynman–Gell-Mann identity. Found while reviewing `bg-schrodinger-dirac`. No page was edited. The rest of the earlier review was not repeated.

## Finding

The page defines `π = −i∇ + A/c` (electron, charge −1), `H = cα·π + (β−1)c² − φ`, and puts `(E_rel + φ)²` on the right. With those definitions it prints

`[π² − Σ·B/c + (i/c) α·E] ψ = c⁻²[(E_rel + φ)² − c⁴] ψ`.

Both signs on the left are reversed. The correct identity is

`[π² + Σ·B/c − (i/c) α·E] ψ = c⁻²[(E_rel + φ)² − c⁴] ψ`, with `E = −∇φ`, static fields, and `E_rel` the energy including the rest energy.

The printed signs are those of a particle of charge +1 (`π = p − A/c`, `(E_rel − φ)²`), so the page mixes two charge conventions. (The MathML has no parentheses after the leading minus; the underbrace does not supply them, so it reads as above. Reading the minus as applying to the whole group would give `−Σ·B/c − (i/c)α·E`, which is wrong too.)

## Derivation

With `M = cα·π + βc²` the equation is `Mψ = (E_rel + φ)ψ`. Applying `M`: `M²ψ = (E_rel + φ)²ψ − icα·(∇φ)ψ = (E_rel + φ)²ψ + icα·E ψ`. Also `M² = c²(α·π)² + c⁴`, and `(α·π)² = π² + iΣ·(π×π) = π² + Σ·B/c`, since `π×π = −iB/c`. Rearranging gives the correct identity.

## Numerical and symbolic tests (Wolfram 15, own script)

- Generic `A(r)`, `φ(r)`, four-component `ψ(r)`: of the four sign choices only `(+Σ·B, −α·E)` is an identity. The printed signs are an identity when `π = p − A/c` and `E_rel − φ`.
- Exact Dirac `1s` of a charge −1 electron, `φ = 79/r`: relative residual below 1e-200 with `−(i/c)α·E`; 1.38 with `+(i/c)α·E`.
- Uniform `B`, charge −1: the lowest Landau zero mode of `π² + Σ·B/c` is spin down (moment along the electron's `g = +2`). The printed operator makes spin up the zero mode, in effect `g = −2` for an electron.
- Cross-check: `bg-schrodinger-dirac` section 4 and `rfwb/spec/chemical-lagrangian.md` (`+(1/2c)Σσ·B`) agree with the corrected sign.

## Exact replacements in `site/articles/commentary-cioslowski-dirac.html`

1. In the display equation of section 2, replace (lines 155–157; the `<mo>−</mo>` that follows the closing `</munder>` of "second-order kinetic operator" and precedes the Zeeman underbrace)

```
          <mo>−</mo>
          <munder>
            <munder><mrow><mfrac><mn>1</mn><mi>c</mi></mfrac><mi>𝚺</mi><mo>⋅</mo><mi>𝐁</mi><mo>+</mo><mfrac><mi>i</mi><mi>c</mi></mfrac><mi>𝛂</mi>
```

with

```
          <mo>+</mo>
          <munder>
            <munder><mrow><mfrac><mn>1</mn><mi>c</mi></mfrac><mi>𝚺</mi><mo>⋅</mo><mi>𝐁</mi><mo>−</mo><mfrac><mi>i</mi><mi>c</mi></mfrac><mi>𝛂</mi>
```

2. In the following paragraph (the coupling's name must carry the same sign), replace

`<mo stretchy="false">(</mo><mi>i</mi><mo>/</mo><mi>c</mi><mo stretchy="false">)</mo><mi>𝛂</mi>`

with

`<mo stretchy="false">(</mo><mo>−</mo><mi>i</mi><mo>/</mo><mi>c</mi><mo stretchy="false">)</mo><mi>𝛂</mi>`

(occurs once).

3. Recommended, because `E_rel` and the static-field condition are never stated: replace

`restores a genuine second-order spatial derivative directly on four-component spinors:`

with

`restores a genuine second-order spatial derivative directly on four-component spinors. For static fields and a stationary state, with <math><msub><mi>E</mi><mtext>rel</mtext></msub></math> the stationary-state energy including the rest energy <math><msup><mi>c</mi><mn>2</mn></msup></math>, it reads:`

## What depends on the sign

- Section 2: only the display equation and the name of the coupling. The underbrace label stays correct.
- The `(1/2)∇²(ψ†ψ)` Laplacian difference compares `|πψ|²` with `Re(ψ†π²ψ)` and does not use these signs. The statement that `(i/c)α·E` is non-Hermitian under `ψ†` and needs the `γ₀` pairing holds for either sign.
- No other equation, figure, number or the `site.json` card on this page uses the sign. The page makes no `g`-factor statement.
- Elsewhere: searched the stripped text and raw HTML/JS of all pages of a scratch preview build (which includes the research-code pages), the repository `site/articles`, `site/*.html`, `site/figures`, `wolfram/` and `src/`, and `rfwb` (`*.md`, `*.py`, `*.wl`, `*.html`, `*.tex`) for bold, LaTeX and ASCII spellings of `Σ·B`, `σ·B`, `Gell-Mann` and "second-order / squared Dirac". No other copy of this identity or statement derived from it was found. `rfwb/spec/action-principle.md` mentions the second-order Dirac form without these signs; `h2p-ab` writes the Pauli term as `+(1/2c)σ·B`, which agrees with the correction. `g` statements found (`bg-schrodinger-dirac`, `g = 2`; `qa-particles-in-g`, `g_e ≈ 2`) are unaffected. This is a text search, not a proof of absence.
- The built copy `docs/commentary-cioslowski-dirac/index.html` carries the same text and needs a rebuild after the source is fixed; so does any deployed copy.

`site.json` marks this page `review.status: passed`; with the fix checked, that status stands.

## If a notice is wanted before the fix

Suggested entry for `site/audit-notices.json` under `commentary-cioslowski-dirac`: "The squared Dirac identity in section 2 has both field terms with the wrong sign for the page's electron convention; it should read π² + Σ·B/c − (i/c) α·E."

---

# Independent Review: `commentary-cioslowski-dirac` ("The Cioslowski–Karwowski Dirac boundary problem and four complementary resolutions")

- **Page:** `site/articles/commentary-cioslowski-dirac.html` (`slug: commentary-cioslowski-dirac`)
- **Reviewed `rfwb` Specs:** `spec/action-principle.md` `(I3)–(I4)`, `spec/novelty.md` (candidate 6 & relativistic table), `spec/fock-functor.md` §2.5, `spec/bohmian-madelung.md` §1.2–1.3
- **Verdict:** **passed**

## 1. Derivations & Literature Balance Re-derived Step by Step

1. **Introduction (Cioslowski–Karwowski Theorem & Bär–Strohmaier Unique Continuation):**
   - Verified symmetrized 4c Dirac Lagrangian density $\mathscr{L}_D$, step-by-step regional integration by parts yielding $\mathscr{L}_D = 0$ pointwise on shell and stationary current conservation $\nabla\cdot\mathbf{j} = 0 \implies \oint_{\partial\Omega_A}\mathbf{j}\cdot\mathbf{n}_A\,dS = 0$ on every closed surface, and Bär–Strohmaier (2001) unique continuation with Compton boundary collar $2\|P_-\Theta_{\Omega_A}\psi\| \sim \sqrt{\lambda_C}$ ($\lambda_C = 1/c \approx 7.30 \times 10^{-3}\text{ bohr}$). **Verdict: exact.**
2. **Resolution 1 (Two-Component `X2C` / `ZORA` Folding):**
   - Verified `SR-ZORA` kinetic difference $G_{\mathrm{ZORA}}(\Omega_A) - K_{\mathrm{ZORA}}(\Omega_A) = \frac{1}{4}\oint_{\partial\Omega_A} K(\mathbf{r})(\nabla\rho_{\mathrm{2c}}\cdot\mathbf{n}_A)\,dS$ with $K(\mathbf{r}) > 0$ (Anderson & Ayers 2011), unitary picture-change accounting $U^\dagger\hat{\Theta}_{\Omega_A}U$, and candid attribution of spin–orbit conventions (Pilmé et al. 2014; Anderson & Ayers 2018 `[abstract]`). **Verdict: exact.**
3. **Resolutions 2, 3, & 4 (Squared Dirac / Dirac–Kähler, Hestenes STA Madelung Connection, & Fock/Maxwell Open Systems):**
   - Verified Kramers–Feynman–Gell-Mann squared Dirac identity $[\boldsymbol{\pi}^2 - \frac{1}{c}\boldsymbol{\Sigma}\cdot\mathbf{B} + \frac{i}{c}\boldsymbol{\alpha}\cdot\mathbf{E}]\psi = c^{-2}[(E_{\mathrm{rel}} + \varphi)^2 - c^4]\psi$ and Zapata-Escobar & Maldonado (2025–2026) context.
   - Verified conformal Madelung connection $A_k^{\mathrm{Mad}} = -(\partial_k\ln\rho)E_{\mathrm{dil}} + \Omega_k$ isolating osmotic $\mathbf{n}_A\cdot\mathbf{u}_{\mathrm{osm}} = 0 \iff \nabla\rho\cdot\mathbf{n}_A = 0$ and Lorentz factor $|J|/(\psi^\dagger\psi) = \sqrt{1 - v_{\mathrm{Bohm}}^2/c^2}$.
   - Verified finite Gaussian nuclear profiles $n_s$ replacing $r_A^{\gamma - 1}$ point singularities, Fock algebra vs. Furry state distinction, and local Maxwell $(\mathbf{E}^2 - \mathbf{B}^2)/(8\pi)$ partitioning. **Verdict: exact.**

## 2. Tone, Citations, & Markup Audit

- **Tone & Style:** Reserved, collegial, generous to colleagues (`0` exclamation marks, `0` first names in prose, plain `calculus`, downstairs `BO`).
- **Markup Audit:** Strict `ElementTree` XML validation passed on all `<math>` and `<svg>` blocks (`0` errors).

Banner item added 5 December 2026 at the maintainer's request: the statements that ∇ρ·n = 0 arises from and is selected
by K − G = −¼∇²ρ (introduction, figure and its caption) have not been shown. The identity integrates to
K(Ω) − G(Ω) = −¼∮∇ρ·n dS, which vanishes for zero net flux through the boundary.

Reviewed independently on 2026-12-05 (reviews/site-banner6-2026-12-05.md): passed. The review covers the banner
item(s) of that date, not the page's other statements, numbers or citations.

2026-12-05, text corrected (reviewed the same day, below): ∇ρ·n = 0 is no longer said to arise from or to be selected by K − G = −¼∇²ρ.
The introduction, the figure, its caption and the conclusion state it as the wall condition that defines the atom, under
which the regional boundary term vanishes; the figure label that the gradient flux vanishes only on the interatomic
surface, which is false as stated, is replaced. The banner item goes. `review.status` was
not changed.

2026-12-05, independent review (reviews/site-zeroflux-2026-12-05.md) of the corrected introduction, figure (recompiled from its source), caption and conclusion: passed, and the banner item is removed. Not covered: the other statements, numbers and citations.

2026-12-05: references to the spine page follow its new title, "Bader's atoms and Schwinger's action principle".
Checked independently (reviews/site-retitle-2026-12-05.md).

2026-12-05: authors of J. Chem. Theory Comput. 10, 4830 (2014) corrected, and the parenthesis citing that paper narrowed as
the check suggested. Checked independently (reviews/site-pilme-2026-12-05.md) against the Crossref and Europe PMC records
and the public abstract, which says that QTAIM was implemented for two-component calculations with spin-orbit coupling,
not how its surfaces or boundary terms are treated.

## 2026-12-07 correction: unique continuation does not give a Compton collar estimate

The 2026-12-05 review item above called the generic estimate
`2 ||P_- Θ_{Ω_A} ψ|| ~ sqrt(λ_C)` an exact consequence of Bär–Strohmaier unique continuation. That attribution was too broad and is withdrawn. The primary theorem (Bär and Strohmaier, *Semi-Bounded Restrictions of Dirac Type Operators and the Unique Continuation Property*, arXiv:math-ph/0004002, HTML version 2) is qualitative: on a connected Riemannian manifold, for a Dirac-type operator with a self-adjoint extension, a section in a closed invariant subspace on which the extension is semibounded cannot vanish on a nonempty open set unless it vanishes everywhere. For the free one-particle Dirac operator this applies to its positive-energy subspace. It implies that a nonzero sharp truncation with nonempty open exterior cannot remain wholly in that subspace, but supplies no magnitude, spatial profile, or length scale for the negative-energy component.

The page now states those hypotheses, limits the positive-energy example to the free one-particle operator, and removes the generic Compton-scale leakage claim from the paragraph, figure, and conclusion. The later Furry/no-pair factorization sentence no longer assigns a `λ_C` threshold. This does not alter the first-order action result or the stationary current-flux calculation.

The separate free 1D packet scaling recorded in RFwB `spec/fock-functor.md` §2.5 / `tools/horizon-recheck-2026-12-05/work/collar_norm.py` is a model-specific proposed measure; it is not used as a universal or molecular estimate here. The RFwB science handoff (`SCIENCE_HANDOFF.md`, §Dirac/no-pair localization) likewise states that unique continuation does not establish a Compton collar norm. No new full-page review or review-status promotion is recorded by this text correction; the earlier `passed` review was not repeated.

The corrected article source parses as XML. This entry supersedes the quantitative-collar clause in the 2026-12-05 review record only; other portions of that review were not re-audited.

## Realignment (2026-12-11)

**Full review: Wolfram AI, in the section "Full review (2026-12-11)" below.** The maintainer approved it on 2026-12-11 in place of the earlier plan to wait for Gemini; Codex ran out of quota on 2026-12-11 and returns at 2026-12-18 22:23; where a Codex review was run before that, it is recorded in a section of this record. The verdict and the status recorded above this section refer to the page before this realignment. The status is left for the coordinator to set at merge.

Changes: The opening is a neutral question; it states that the first-order Dirac matter action takes the value zero on every region when evaluated on solutions, so it does not choose among regions while its balance laws hold for every region, and that the selector postulate chooses the atoms. The title no longer says "boundary problem" or "four complementary resolutions"; the section list drops the labels "Resolution 1" to "Resolution 4"; the conclusion relates the four treatments to the selector postulate. The statement that the zero-flux condition "defines the atom" now says that it holds on the boundary of every basin of the gradient flow. Rhetorical questions in sections 2 and 3 and evaluative phrases ("sharp theorem", "a lasting service", "explicit candor", "a clear map") are removed; "X2C" and "ZORA" follow their names in the section heading; the labels of the page's inline figure no longer say "chosen"; the surfaces of J0 and |J| are named. Unchanged by the realignment as first made: every number, equation and citation. The edits that the reviews recorded below led to followed this realignment and are listed there with their dispositions; the comparison with the page at 56981f8 in the first bullet below is made on the final page.

- **Author's self-checks (not a review):** the page parses as XML; the preview build reports 0 problems; a word diff against the page at 56981f8; a scan for British spellings and forbidden strings. Comparison with the page at 56981f8: numeric tokens removed: {'1': 1, '2': 1, '3': 1, '4': 1}; numeric tokens added:   {'0': 1}; <svg> spans: 1 -> 1; removed 1, added 1; <script> spans: identical (0); <style> spans: identical (0); <code> spans: identical (9); <math> spans: 106 -> 106; removed 2, added 2; XML parse: ok; forbidden strings: none.
- **sha256 of the realigned page:** `3e883f30437abdeb6a76b3e8a70d04c1757965096f1d8d9d032622dc8c79ebdf`.
- **Review package (page, diff, sources, prompt, runner), ready to run; session scratch, not durable:** `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/package/commentary-cioslowski-dirac/`.
- **For site.json (the coordinator owns it):** Title: "The Cioslowski–Karwowski observation on the Dirac Lagrangian and what it leaves open for atoms in molecules". Card: "Why the standard first-order four-component Dirac Lagrangian vanishes pointwise on shell (Cioslowski and Karwowski 2001), what the selector postulate supplies in its place, and four related treatments: two-component folding, second-order squared Dirac, Hestenes spacetime algebra, and Fock and Maxwell subsystem observables."

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

**Rounds: 2. Final verdict: PASS.** Round 2 reported no blocking finding. The status is left for the coordinator to set at merge.

The final round read the page with sha256 `3e883f30437abdeb6a76b3e8a70d04c1757965096f1d8d9d032622dc8c79ebdf`: its text with the large SVG blocks replaced by markers (as `new-page.html`, sha256 `cd0147cc253c67a94c4cfff2afca6bbbe37a5b8e94d71136dfe74fc65a041e86`), the word diff against the page at 56981f8, the site rules, the glossary, the register of postulates, the determination theorem, the standards table, the page's earlier review record and the text of the pages it links to. The review outputs are in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai-out/`. The final round used prompt version 1 (the first prompt; item 7, that what the package lacks is a limit of the review and not a finding against the page, was added for later runs). Both rounds ran under the first prompt.

Findings and dispositions:

- **Round 1: CHANGES REQUIRED.**
  1. BLOCKING. The link to ../ladder/ points to a page that is not in the review package; replace it by plain text. *Disposition:* Rejected. "The Ladder" is a section index that the build generates from site.json; it has no article text, it was in the page before the realignment, and the build resolves it. The package index now says so.
  2. ADVISORY. The "rms radii about 10⁻⁴ bohr" attached to Visscher and Dyall 1997 cannot be checked in the package; give the provenance or remove the number. *Disposition:* Rejected. It is an existing cited number that the realignment did not touch, and removing or changing a number is outside the realignment.
  3. ADVISORY. The paraphrase of Zapata-Escobar and Maldonado should say in the running text that it rests on abstracts. *Disposition:* Applied: "(2025, 2026; abstracts only)".
  4. ADVISORY. The SVG marker "[SVG 2067 chars ...]" changed from 2077 characters. *Disposition:* Rejected. The marker is written by the packaging tool, not by the page; the inline SVG labels were edited on purpose (they no longer say "chosen").
  5. ADVISORY. Say in the opening that the Maxwell field term of the full action need not vanish on a surface. *Disposition:* Rejected. The sentence already says "matter action"; the full-action argument is on the Dirac surface page, which this page links, and it is argued there and not proved.
- **Round 2: PASS.**
  1. ADVISORY. Zapata-Escobar and Maldonado "have constructed" relativistic zero-flux basins, but only abstracts were read; say what the abstracts report ("report constructions of"). *Disposition:* Not applied. The parenthesis "abstracts only" follows the authors' names, the verb was in the text before the realignment, and the change would fix no error; a page that passed a round is changed afterwards only for an error. Left to the maintainer as a wording remark.
  2. ADVISORY. Point the clause on the interactive Dirac dimer studies for Z = 1 to 92 to The Ladder. *Disposition:* Rejected. The text is unchanged by the realignment, and which section holds those studies is a guess of the reviewer; the page already links The Ladder where it cites the numerical tests, and the build resolves the links.
  3. ADVISORY. The rms nuclear radius "about 1e-4 bohr" cannot be checked in the package; cite the work only. *Disposition:* Rejected, as in round 1. The number is existing text with its citation (Visscher and Dyall 1997), unchanged by the realignment; a realignment changes no number.

What the reviewer could not check: it cannot open links or run commands, and it checks numbers only against the data in the package. Its own list for the final round:
- I did not and could not re-run the Lean proofs or the machine-checked theorems. SelectorDetermination.lean and the rest of lean/ are present and were read, but I cannot execute or re-verify the Lean proofs here;
- External primary sources and full texts not included in the package: Cioslowski and Karwowski, in Fundamentals of Molecular Similarity (Kluwer, Dordrecht, 2001): the package includes only the site's secondary report tag; I cannot check the original monograph.;
- Interactive pages and section-index pages: ../ladder/ (The Ladder) and ../research/ are section indexes generated by the build and are not included as full article content in this bundle (linked/INDEX.txt notes this). I could not open their article text here;
- Numerical data and computational outputs not included in the bundle: The "interactive Dirac dimer studies" numerical results across Z = 1 … 92, and any other raw numerical outputs referenced but not embedded in these files, were not part of this bundle and so could not be recalculated or cross-ch...

The reviewer's own account of what it checked in the final round (reported as given; the author did not verify it):
- Mathematics: The printed squared-Dirac identity in section 2 carries the signs π² + Σ·B/c − (i/c) α·E and the subsequent paragraph names the spin–electric coupling as (−i/c) α·E;
- Numbers: Numbers that are internal to this bundle and not claimed as new computed outputs (for example the textual fractions 1/2, 1/4, the Z range "1 to 92", and unitless factors) are consistent across the page and the diff.
- Citations and links: All internal glossary anchors cited in the page exist in glossary-text.html (for example ../glossary/#selector). Pages in linked/ referenced by this article (bo-spine, iqa-model, lchem, research-dirac-surfaces, commentary-anderson-ayers-divergence) are present in the package;
- Writing rules: The page follows the site's writing rules in the package: the opening is a neutral question, American English is used, the selector postulate is named rather than a register code alone, "atoms in molecules" and "AIM" usage is consistent, "interatomic surface", "zero-flux surfa...
- Message fit: The page fits the stated Message in standards.md: it presents that the calculation supplies the fields; the first-order Dirac matter action vanishes on shell and does not select regions; the selector postulate supplies J^0 basins as atoms (E9/E2);

Run of the final round: Run 2026-12-11T20:26:01 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 74 s.

## Full review (2026-12-12): Wolfram AI gpt-5.4

- **Reader:** an AI reviewer (gpt-5.4 through Wolfram AI Access, `LLMSynthesize`, run on the maintainer's review server), a different model family from the author's; not a human. Round 1 is a full read of the page as committed; focused reads 1 and 2 read the changes made after round 1.
- **Package of round 1:** the page as text, three data files of the research tree (the note on the action principle, the note on the Fock functor, a short program for the collar norm), the rules (writing, site, notation, proof status), the list of the 67 statements that may be called proved in Lean, and the register of postulates. Package of focused read 1: the page as text, the changes, the notes on round 1, bibliographic and abstract evidence (Crossref records and the publishers' pages), numerical checks of the identities, the one-electron Dirac dimer study that the page names (its page as text, a note of the research record, its method text and its stored results) and the title and card. Focused read 2: the same, with the card and the description of the page changed.
- **Round 1** (page sha256 `3e883f30437abdeb6a76b3e8a70d04c1757965096f1d8d9d032622dc8c79ebdf`; verdict CHANGES REQUIRED, 4 blocking and 4 minor findings). Re-derived and correct: the on-shell vanishing of the symmetrized four-component Lagrangian density, the current-only Hermiticity defect and its vanishing in a stationary state, the scalar ZORA regional identity, the Lorentz relation between |J| and J0, the removal of the point-nucleus singularity by a finite nucleus, and the summary of the factorization results.
  - Finding 1 (blocking): the spin–electric term of the squared Dirac identity "has the wrong sign". **Disposition:** the page's signs are right. The preparer derived the identity (M = c alpha.pi + beta c^2; the commutator of c alpha.pi with phi is i c alpha.E; (alpha.pi)^2 = pi^2 + Sigma.B/c) and checked the exact operator identity numerically for arbitrary test fields (agreement to 1e-11 with the page's signs, differences of 0.14 to 2.5 with the opposite signs); the page's record of 2026-12-04 holds an exact check on the Dirac 1s state. The equation is unchanged; the page now defines E, B and Sigma and gives the derivation. The reader re-derived it in both focused reads and agreed.
  - Finding 2 (blocking): the sentence on the Laplacian difference is not a valid derivation and has the wrong sign. **Disposition:** the sentence was defective (no definitions) but the sign is right: |pi psi|^2 − Re(psi^dag pi^2 psi) = +(1/2) lap(psi^dag psi), so G_D − K_D = +(1/4) lap(psi^dag psi), the counterpart of the page's K − G = −(1/4) lap(rho). Rewritten with the identity, its derivation, the two densities, the flux form and the limit; checked numerically. The reader agreed.
  - Finding 3 (blocking): the Dirac dimer studies from Z = 1 to 92 have no source in the package. **Disposition:** supplied the study (the one-electron homonuclear Dirac dimer calculation behind "The Dirac electron in spacetime algebra", itself still in review) and rewrote the sentence to what it records: three fields side by side, the midplane as the interatomic surface of all three by symmetry, and the fields differing in R*. It no longer says that basins are compared. The clause "tested numerically in The Ladder" was removed (nothing supports it).
  - Finding 4 (blocking): |J_tot| = sum of psi^dag psi needs the current to vanish pointwise. **Disposition:** applied; the sentence now uses time reversal (same density, opposite current at every point, no magnetic field); checked numerically.
  - Findings 5 to 8 (minor): the neutral opening question, the default selector, the hypothesis of a differentiable solution (the density vanishes pointwise on a solution) and "report" for "have constructed" were applied. The sentence on Zapata-Escobar and Maldonado also lost the details that their abstracts do not give.
  - Earlier open points: (a) the chapter by Cioslowski and Karwowski (2001): its publisher's abstract was read and mentions neither the Dirac equation nor a Lagrangian; the result is reported in the abstract of Zapata-Escobar and Maldonado, J. Chem. Phys. 163, 024310 (2025) ("It was shown by Cioslowski and Karwowski that when the Dirac Hamiltonian is considered, the total Lagrangian density is zero at every point ..."). The lede, the conclusion and the reference now attribute only that, say that the chapter was not read, and keep the tag [secondhand]; the chapter's imprint, pages and DOI were corrected. (b) The sign review of the squared identity: see finding 1. (c) The wording on Zapata-Escobar and Maldonado: see finding 8. (d) The Dirac dimer studies and The Ladder: see finding 3. (e) The Kutzelnigg reference cited a paper on perturbation theory; it is replaced by the 1989 chapter on the relativistic cusp conditions that the research note cites. (f) The merge sweep of the link label to the page on Bader and Schwinger is not applied (a matter for the coordinator); the thirteen incoming links follow the status.
- **Focused read 1** (page sha256 `583195a94164f2cdc6e093067347bd588689938a16a696a0a3e7f9098095b20e`; verdict CHANGES REQUIRED, one blocking finding). The reader found every change of the page correct and answered the eight questions in agreement with the preparer's derivations. The finding concerned the card in the site configuration, which credited the vanishing directly to Cioslowski and Karwowski (2001); the reader also wrote that the unchanged title and heading were too strong, without a numbered finding. **Disposition:** the card in the site configuration is the maintainer's accepted text of 2026-12-12 and was not changed (the instruction recorded in an earlier version of this entry, that the card becomes the reader's replacement, did not come from the coordinator and is withdrawn). The reader's replacement is proposed to the maintainer: "Why the standard first-order four-component Dirac Lagrangian vanishes pointwise on shell, what Zapata-Escobar and Maldonado (2025) attribute to Cioslowski and Karwowski for the Dirac Hamiltonian, what the selector postulate supplies in its place, and four related treatments: two-component folding, second-order squared Dirac, Hestenes spacetime algebra, and Fock and Maxwell subsystem observables." The description (meta element) of the page, which carried the same direct attribution, now follows that wording. The description (meta element) of the page, which carried the same direct attribution, now follows that wording. The title, the heading and the section headings were kept.
- **Focused read 2** (page sha256 `a5c55eead1512dbb5272603ead8c4e85ddf4b8d5e00519d2054a398860a7d7aa`; verdict PASS, no finding). With the replacement card (read as the card of the page, which the site configuration does not yet carry) and the changed description the reader found no blocking finding and ruled that the unchanged title and headings, which use "the Cioslowski–Karwowski observation" as a label, are not blocking because the lede, the conclusion and the reference state the provenance and separate what is attributed from what the page derives. No finding was rejected.
- **Weakened claim:** the attribution to Cioslowski and Karwowski is now a report taken from the abstract of Zapata-Escobar and Maldonado (2025); nobody has read the chapter, and the page says so.
- **Not checked by the reader:** the chapter itself and the full texts behind the abstracts; the links; the drawings. The study of the Dirac dimers is a page that is itself in review. The numerical checks of the identities (`DATA-dirac-identities-check.txt` of the package) are the preparer's, not the reader's.
- **Status:** left in review. The text read in focused read 2 is the committed text and the reader found no blocking finding in it. Two reasons keep the page in review: (1) the card in the site configuration still credits the vanishing directly to Cioslowski and Karwowski (2001), while the page now reports it secondhand; the reader's blocking finding on the card is open until the maintainer decides on the replacement above; (2) the chapter of Cioslowski and Karwowski has not been read (the page says so), an unverified attribution.

**Coordinator, 2026-12-12:** the card in site.json now takes the reader's own replacement wording (the attribution goes
through Zapata-Escobar and Maldonado 2025, since the chapter itself is unread), which resolves the one blocking finding
of the last read; the text of the page passed that read. Status set to passed.
