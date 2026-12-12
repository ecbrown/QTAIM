# Independent Review: `bg-calculus-of-variations` ("What makes an action stationary, and what happens at a boundary?")

- **Reviewer:** an AI reviewer agent (Claude) that did not write the page. This is not a human peer review.
- **Date:** 2026-12-04
- **Page:** `site/articles/bg-calculus-of-variations.html` (untracked at first review), sha256 at first review `d504a1c3cf30715093c43d202fcbe0829fd0f7e46499a1d6e5993490e6af34b1`
- **Repository HEAD:** `dc00ecd`; **rfwb commit consulted:** `6af3420`; **library:** `build/libqtaim.so.1.5.0`
- **Verdict:** **passed** (after the re-review of the edited page, sha256 `b455ae9d2c97ef616ea32f1e6302e1a016037fd3ec92e7af3319462e5cff7959`; see the last section)

## Derivations re-derived

1. **Sections 1-2:** first variation, parts, Euler-Lagrange, arc length, S* = cot(1)/2, S(eps) = S* + (pi^2-1) eps^2/4: correct. 0.321046 and 0.675830 reproduced.
2. **Section 3:** Schrodinger from the given density, both integrations by parts and signs: correct. The field Euler-Lagrange equation is stated, not derived.
3. **Section 4:** natural condition, u = x - x^2/2 with J = -1/6, u = x(1-x)/2 with J = -1/24, wall condition grad psi . n = 0: correct.
4. **Section 5 (re-derived independently):**
   - On a solution at fixed real E, L = -(1/4) lap rho: correct.
   - Function variation gives -(1/2) surface integral of (d psi* grad psi + d psi grad psi*) . n; wall motion adds the surface integral of L dh (transport theorem, which the page does not show).
   - Differentiating the constraint: surface integral of (lap rho) dh + surface integral of grad(d rho) . n = 0, so the wall term is +(1/4) surface integral of grad(d rho) . n: correct.
   - Sum: dL = -(1/4) surface integral of (d psi* grad psi - psi grad d psi*) . n + c.c.: correct.
   - With d psi = i eps A psi the c.c. group equals -(eps/2) surface integral of J_A . n: correct, including factor and sign. For a stationary state one also has surface integral of J_A . n = i <psi,[H,A] psi> over Omega.
   - Numerical tests (harmonic oscillator n = 1, region (-inf, b), wall tracked at rho' = 0, b = +1 and -1). Step 7, trial variation K x psi with K = 1 and 0.7+0.4i: finite difference of L agrees with the boundary formula to about 1e-10 (K = i and b = 0 vanish on both sides and test nothing). Step 8 with A = p (d psi = psi'): finite difference -0.415107, -(eps/2) J_A + c.c. gives -0.415107.
   - Zero flux enters as a **constraint** on admissible trial regions, not as a natural boundary condition. The page says this correctly. Only the integrated constraint is used; the page says this too.
5. **Exercises 1-4:** correct.

## Numbers (own PySCF RHF/def2-TZVP Cartesian and own quadratures; author's helpers not imported)

| Quantity | Page | Reviewer |
|---|---|---|
| bond critical point z | 1.3461 | 1.346076 |
| net / gross flux, plane through it | -0.043593 / 0.043594 | -0.0435933 / 0.0435944 |
| net-zero heights | -0.0006, 1.1002, 2.9379 | -0.00061, 1.10016, 2.93792 |
| gross flux there | 0.0391, 0.0560, 0.0275 | 0.0391, 0.0560, 0.0275 |
| N(Li), zero-flux basin | 2.10249 (libqtaim) | 2.102540 (own traced surface, spherical quadrature; converged to about 1e-6) |

The basin table matches `build/handoff/bg3/p3.json`, `p3a.json`, `p3r.json` (a data check, not independent validation). The independent N(Li) differs from libqtaim by 5.1e-5, the same on all four angular grids, of the order of the reported L(Li) = 3e-5. It implies N(H) = 1.89746 by the sum rule.

## Citations

Bibliographic data checked against Crossref (title, volume, pages, year): Schwinger, Phys. Rev. 82, 914 (1951); Bader, Phys. Rev. B 49, 13348 (1994). The contents of the cited works were not read, which the `[record]` tag reflects; attributions of content to them are not verified by this review. The Bader book was not checked against a primary copy.

rfwb `spec/` (commit `6af3420`): Bader 1994 appears in `action-principle.md` as `[abstract]`; that file supports Bader 1990 chapter 8, and I found no support there for the attribution to chapter 5. It lists a different Schwinger 1951 paper (Phys. Rev. 82, 664), not 82, 914. The meaning of the `[record]` tag (bibliographic record only) is inferred from site usage.

The only long numeric literals typed in the page template are the input geometry; the computed values are placeholders (apart from the table cells in required change 5).

## Markup and guardrails

- The article fragment parses under `xml.etree.ElementTree` inside one wrapper element; each `<math>` and `<svg>` block also parses alone.
- No `!` in visible text, no raw backticks, no `mathvariant="bold"`, no scripts; SVG colours are `#rrggbb` or `none`.
- The opening is a neutral question; no chat or private links. Relative links point to existing or co-submitted slugs.
- Not done: no site build (it removes and rewrites `preview/`), and no visual rendering check of the figures.

## Required changes

0. **Section 6, grid agreement is not accuracy** (see the 5.1e-5 difference above, in the fifth decimal that the page displays). After "N(Li) agrees on all four grids to five decimals." insert: "Agreement between angular grids measures consistency, not accuracy: L(Li) stays near 3 &#215; 10<sup>&#8722;5</sup> on every grid, a residual that angular refinement does not remove." (literal characters for the two entities). This reports a possible grid-independent bias in the library's basin integral for the maintainer to examine; its cause was not diagnosed.

1. **Prerequisites (absent).** After the `<p class="lede">...</p>` line, inside `<header class="art-head">`, add:
   `<p><b>Prerequisites.</b> Partial derivatives and the chain rule, integration by parts, multiple integrals, Gauss's theorem, complex numbers, and the stationary Schr&#246;dinger equation. Section 5 also uses Hermitian operators.</p>`
   (use the literal character for the o-umlaut, since the page must parse as XML).
2. **Stationary is not minimum (only in a figure caption) and symmetry (absent).** At the end of section 2, after the figure, add:
   `<p>A stationary solution need not be a minimum: it can be a maximum or a saddle. Nor need it have the symmetry of the problem: a symmetric functional can have solutions that break the symmetry, in sets that the symmetry operations map into one another, and a solution found inside a symmetric trial family may have lower neighbours outside it. The Euler&#8211;Lagrange equation alone decides none of this.</p>` (literal en dash).
3. **Section 5, step 4: `eps` is used twice.** Step 4 writes the trial function as psi + eps d psi, and step 8 sets d psi = i eps A psi, which gives eps squared. In step 4 replace psi + eps d psi, Omega(eps) (both places, including the integral's subscript) and rho_eps with psi_lambda (first order psi + lambda times the lambda-derivative), Omega(lambda), rho_lambda, and add: "Here &#948; denotes the derivative with respect to &#955; at &#955; = 0, so &#948;&#961; = &#968;*&#948;&#968; + &#968;&#948;&#968;*; E is held fixed." In step 8 eps then remains the small parameter inside d psi.
4. **Section 5, step 3: skipped step.** The moving-wall term is asserted. Append to step 3: "The second integral is the first-order change of the region: in one dimension d/d&#955; of the integral of f from a to b(&#955;) is the integral of &#8706;f/&#8706;&#955; plus f(b) b&#8242;(&#955;); in three dimensions the end value becomes f times the outward displacement, summed over the wall."
5. **Section 6 table, "As computed".** The two cells "0 on the exact surface" were not computed. Replace each with "not computed" and add after the table caption or below the table: "On an exact zero-flux surface the wall integrand vanishes by definition."

## Recommended, not required

- Section 1: one sentence on why the bracket must vanish (if it were positive near a point, choose eta as a positive bump there).
- Section 3: write out the one-line analogue of the section 1 collection for the field equation.

## Re-review of the edits (2026-12-04, same AI reviewer agent)

Scope: only the differences between `build/handoff/bg3/bg-calculus-of-variations.before.html` and the edited page (sha256 `b455ae9d2c97ef616ea32f1e6302e1a016037fd3ec92e7af3319462e5cff7959`). The sections above describe the first-review text. The edited fragment parses under `xml.etree.ElementTree` in a wrapper, with no `mathvariant="bold"` and no backticks. Numbers were not recomputed; no computed value changed.

- Required changes 0 to 5 are applied and correct: grid consistency versus accuracy; prerequisites; minimum and symmetry paragraph; psi_lambda with delta, delta rho and fixed E defined (eps now appears only as the small parameter in step 8); one-dimensional transport formula and its three-dimensional reading; the two table cells now "not computed", with the by-definition sentence below.
- Recommended changes applied and correct: the bump argument for the fundamental lemma, and the displayed field variation (time end term, wall flux term, Euler-Lagrange volume term, signs as in Gauss's theorem).
- **Bader 1990, chapter 5:** left as it was. Acceptable with the `[record]` tag, read (from site usage) as a bibliographic record whose content was not consulted. It is a pointer for further reading and no equation or number on the page rests on it alone. The chapter 5 attribution remains unverified (rfwb `spec/` support was found for chapter 8 only); check it against the book before the tag is ever raised to `[read]`.

**Verdict: passed.**

Banner item added 5 December 2026 at the maintainer's request, on section 4: with ρ = ψ*ψ and j = Im(ψ*∇ψ) one has
ψ*∇ψ = ½∇ρ + i j, so ∇ψ·n = 0 implies ∇ρ·n = 0 and j·n = 0, and where ψ ≠ 0 the two together imply it. A ψ that is
real up to a factor independent of position has j = 0, so on a wall where it is not zero the natural condition is zero
flux of ρ. A node or a current through the wall breaks the equivalence: ψ = z e^(−r/2) has ∂_zρ = 0 and ∂_zψ ≠ 0 on
the plane z = 0, and ψ = (x + iy)e^(−r/2) has ∂_yρ = 0 and ∂_yψ = i e^(−r/2) ≠ 0 on the plane y = 0.

Reviewed independently on 2026-12-05 (reviews/site-banner10-2026-12-05.md): passed, the mathematics re-derived. The
review covers this banner item, not the page's other statements, numbers or citations.

2026-12-05, text corrected (draft), section 4: in place of saying that the natural condition ∇ψ·n = 0 is not the
zero-flux condition of an atom, the page states, from ψ*∇ψ = ½∇ρ + i j, that it implies ∇ρ·n = 0 and j·n = 0; that for
a ψ real up to a factor independent of position it is the zero-flux condition on a wall where ψ ≠ 0; that it is a
condition on a region given in advance, met by every surface made of paths of ∇ρ for such a ψ; and that a wall of free
position asks also for ℒ = 0. The banner item goes. Section 5 now says that zero flux is not a natural boundary
condition of its own variation, in which the wall moves with the trial function, and the index card says that zero
flux defines Bader's atom, in place of the variation of an open region leading to it. Not independently reviewed;
`review.status` was not changed.

Reviewed independently on 2026-12-05 (reviews/site-zeroflux2-2026-12-05.md): passed with the changes named there. The
review covers the sentences this text round changed (the citations in them checked against the research code’s
records, not the primary texts), not the page’s other statements, numbers or citations.

2026-12-05: references to the spine page follow its new title, "Bader's atoms and Schwinger's action principle".
Checked independently (reviews/site-retitle-2026-12-05.md).

## Realignment (2026-12-11)

- **Status:** full review by the Wolfram AI done on 2026-12-11 (section "Full review (2026-12-11)" below); second read by the Wolfram AI on 2026-12-11, final verdict PASS (section "Full review (2026-12-11)", last entry); full review by Codex (gpt-6-astra, ultra) on 2026-12-11, final verdict PASS (section "Full review (2026-12-11): Codex gpt-6-astra ultra").
- **Page after the realignment:** `site/articles/bg-calculus-of-variations.html`, sha256 `641b65b8c88276a9ee088a0cab0188e1519dc5c6c63ba21841f8b6c02f797c3d`.
- **Class:** content and framing (title, description, lede, section 5, section 6).
- **What changed:** Title and description: the zero-flux atom replaced by the open region; the description says the action gives balance laws for every region and does not choose the region. Lede: the terms left at the boundary of a region are fluxes of generator currents through it (the first wording said conserved currents; corrected after the realigning agent's own check, because the boxed result of section 5 is the flux of the generator current, which is conserved only when the generator commutes with the Hamiltonian); they give balance laws for every region and do not say which regions to take; in AIM the regions are the atoms and a selector field determines them. Section 5: heading without "Bader's atom"; Schwinger (1951) cited; "A sufficient condition for the constraint is the local one, which Bader adopts for an atom"; "restricts the surfaces to those made of gradient paths"; a new note "In this project" (a constant added to the Lagrangian density leaves the Euler-Lagrange equation unchanged and changes the regional value L(Omega) by the constant times the volume, so a suitable constant sets it to any number, on a fixed region of finite positive volume with an integrable density; a constant is a divergence in positive dimension; the argument does not cover basins of infinite volume or variations that move the region; the first-order Dirac matter Lagrangian vanishes on its solutions, so every region gives zero; the selector postulate and the determination theorem under the hypotheses stated in the glossary; no general impossibility theorem for the full Dirac-Maxwell action is claimed). Section 6: the row labels "zero-flux Li atom" became "Li atom (basin of rho)", the table caption names the basins of rho, and the last list item says the selector, not the net flux, determines the atom. American spelling (neighbors). No equation, table value or number changed. Title suffix and footer: AIM.
- **Self-checks:** The preview build reports 0 problems. A guard script compared the page with its earlier text: svg, script and style blocks and every math block are identical except as listed under What changed; no number was removed and none was added except the superscript 0 of J0, the section reference 3 and the year 1951 of a cited work; the page parses as XML; there is no exclamation mark, backtick, bold MathML attribute or quotation mark in the visible text; spelling is American; every ../slug/ link resolves to a page registered in site.json and every glossary anchor exists. These checks are the realigning agent's own and are not an independent review.
- **Codex findings received:** none.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 1. **Final verdict:** PASS (no blocking finding; no finding at all).
- **Page read by the final round:** `site/articles/bg-calculus-of-variations.html`, sha256 `b24b97c28c4156ebe7e710364b17a3ff7ad30cafc5853be82415844b8d571571`. The committed page differs from it in the sentence on the Dirac Lagrangian, changed after the second read (next entries), and in the changes made after the Codex review of the same date (see the Codex section of this record). The committed page has sha256 `641b65b8c88276a9ee088a0cab0188e1519dc5c6c63ba21841f8b6c02f797c3d`.
- **What the reviewer saw:** a text rendering of the page with the mathematics as LaTeX, the text diff against the earlier page, this record, the glossary with its anchor ids, a script-resolved list of the page's links, the register of postulates and the rules, the Lean statements where the page cites them, and slim computed data. It saw no HTML, figures or links.
- **What it could not check:** links (resolved by a script instead), figures, numbers that have no data in the package, books such as Bader (1990), and anything that needs running a command. It is a different model family from the other reviewers and is not infallible; every finding below was judged by the realigning agent.
- **Findings and dispositions:**
  - Round 1: No findings. The reviewer reported re-deriving sections 1 to 6 (the first variation, the action example, the field Euler-Lagrange equation, Schroedinger's equation from the Lagrangian density, the natural boundary condition, the on-shell identity and the boxed variation of a constrained open region, the regional surface formula and the LiH tables) and checking the note "In this project" against the Lean statements (exists_const_regional_value, divg_linearField, regional_value_zero_of_vanishing, j0_atom_determined) and the register. Nothing to apply. It did not inspect Bridge.lagrangian_zero_of_diracAt, which is cited but was not in the package, and it saw no figures.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items.** It replaces the Gemini recheck that this record named before: the maintainer decided on 2026-12-11 that no review waits for Gemini or Codex. The read was submitted through the review server with the page's notes, the flagged items below, the page, the glossary, the register, the Lean files the page cites and the slim data; it is text only and cannot open links or figures.
  - **Runs:** 2. **Final verdict:** PASS (run 1 returned CHANGES REQUIRED with one blocking finding, applied in part; run 2 passed with one optional finding, rejected).
  - **Page read by the final run:** `site/articles/bg-calculus-of-variations.html`, sha256 `e1f280027a2d5a1da3b31db1e94525d99bbcbfec765cf39030661329f6e08a3d`. The committed page differs from it in the changes made after the Codex review of the same date (see the Codex section of this record). The committed page has sha256 `641b65b8c88276a9ee088a0cab0188e1519dc5c6c63ba21841f8b6c02f797c3d`.
  - **Flagged items:** five items: (1) the first part of the note "In this project" of section 5 (a constant added to the Lagrangian density, the regional value, the exclusions); (2) the sentence on the first-order Dirac matter Lagrangian, against Bridge.lagrangian_zero_of_diracAt in Bridges.lean; (3) the selector postulate and the determination theorem as stated in the note, and the closing sentence on impossibility; (4) the lede and section 5 (generator currents, the local condition, the surfaces of gradient paths, Schwinger 1951); (5) the labels and tables of section 6 against DATA-p3.json, DATA-p3a.json and DATA-p3r.json.
  - **Findings and dispositions:**
    - Run 1, finding 1 (blocking): The sentence "The first-order Dirac matter Lagrangian vanishes on its solutions, so every region gives zero." omits the hypotheses of Bridge.lagrangian_zero_of_diracAt (Hermitian alpha_k and beta, beta squared one, the symmetrized first-order density, psi differentiable and the Dirac equation at each point), so it reads as unconditional. Items 1 and 3 to 5 were found correct. The first submission ended with a service error (HTTP 500, no text) and was run again unchanged. Applied in part. The page now says that the first-order Dirac matter Lagrangian, in its symmetrized form, vanishes at every point where the Dirac equation holds, so every region on which it holds gives zero. That is the docstring of the theorem. The Hermiticity of alpha_k and beta and beta squared equal to one are the defining properties of the Dirac matrices and were not restated; the proposed replacement text was not used.
    - Run 2, finding 1 (optional): The revised sentence could add that the spinor is differentiable, because the Lean theorem names that hypothesis. Items 1 to 5 were found correct and the run ended with PASS. Rejected. In the article's classical setting, regularity is implicit in the pointwise differential equation. In Lean, the differentiability hypothesis is bound to the name _hψ, with a leading underscore, and it appears in the theorem statement but is unused in its proof; the vanishing follows algebraically from the pointwise equation and the matrix conditions, and Lean's totalized derivatives mean that the formal equation alone does not establish differentiability. The sentence is already exactly as strong as the theorem. (The rationale is the one that the Codex review of the same date gave.)
  - **Changes to the page made because of this read:** the sentence on the Dirac Lagrangian, after run 1; run 2 read the page as committed.
  - **What it could not check:** the figures; the books (Bader 1990, Schwinger 1951); running the Lean proofs (it read the sources only); links beyond the resolved list.

## Full review (2026-12-11): Codex gpt-6-astra ultra

- **Reviewer and route:** Codex, model gpt-6-astra, reasoning effort ultra, run read-only on a scratch copy of the full package through the maintainers' submit script. The prompt is the page's full-review prompt: an independent re-derivation of the mathematics, the numbers against the data, the citations, the message and the writing rules. It told the reviewer to form its own findings before it read the earlier reviews (the Wolfram AI full review and second read recorded above) and to say whether it agrees with each rejected or partly applied finding.
- **Runs:** 2. **Final verdict:** PASS (run 1 returned CHANGES REQUIRED with two blocking findings, applied; run 2 passed with three optional findings, applied afterwards in the reviewer's wording and not read again).
- **Page read by the final run:** `site/articles/bg-calculus-of-variations.html`, sha256 `bec5667f891d477cc44f3276e71c20321c0397c95b26451618b4c94fddbb79d7`. The committed page differs from it in the changes made after run 2, listed below under "Changes to the page made because of this review". The committed page has sha256 `641b65b8c88276a9ee088a0cab0188e1519dc5c6c63ba21841f8b6c02f797c3d`.
- **What it reports having checked:** the first variations, the Euler-Lagrange equations, the oscillator action, the Schroedinger equation, the natural boundary conditions, the moving-region variation, the sign and factor of the generator current and every exercise answer, all re-derived; the selector and Dirac statements against the glossary, the register and the Lean sources; the printed results against the archived data or an analytic recomputation (the population closure and the available kinetic-energy identities agree); the oscillator plots, the displacement geometry and the available LiH plot samples; XML, character guards, internal links, glossary anchors and the preservation of existing equations and numbers; the bibliographic metadata of Schwinger (1951) and Bader (1994, 1990).
- **What it could not check:** the LiH electronic structure, the basin integrals, the density contours, the complete interatomic-surface trace and the full planar-flux series were not regenerated (their provenance and arithmetic were checked, not their independent physical accuracy); the Lean proofs were not executed; the site was not built; browser rendering and the complete primary texts were not checked.
- **Findings and dispositions:**
  - Run 1, finding 1 (blocking): Section 5, the label "delta h n: the surface moves" of the diagram is a mathematical error: the arrow joins corresponding points of the two parameterized curves and is not perpendicular to the original boundary, so it cannot represent delta h times the normal. Applied. The label is now "surface displacement" in the TikZ source, the shipped SVG, the page's inline original and the figure registry (the hashes of the entry), and the caption says that the arrow need not be normal and that delta h is its outward normal component. The drawing is unchanged: a rendered comparison of the old and new SVG differs only in the box of the label.
  - Run 1, finding 2 (blocking): Section 7, exercise 3: the answer fixes the left endpoint silently; without that assumption the boundary term also contains -u'(0) eta(0). Applied: the exercise now says that the left endpoint value is fixed and the right endpoint value free.
  - Run 1, finding 3 (optional): Lede: "The terms left at the boundary of a region are fluxes of generator currents through it" compresses the general boundary terms and the particular generator-current form that section 5 derives under its constraint. Applied: the lede now says that the first variation leaves terms at the boundary of a region, which give balance laws for every region.
  - Run 1, finding 4 (optional): The card text in site.json ("Bader's atom, which zero flux of the density gradient defines") keeps the earlier shorthand. Not a change to the page: the card is in site.json, which this work does not edit. The replacement proposed to the coordinator no longer makes that claim.
  - Run 1, finding 5 (optional): Findings 5 and 6 agreed with the dispositions of the Wolfram AI second read (the sentence on the Dirac Lagrangian is as strong as the theorem; the proposed addition of differentiability is rightly rejected for the article) and gave a more precise rationale for the record. The rationale is adopted in the second-read entry of this record.
  - Run 2: Findings 1 to 3 of run 1 are resolved: the displacement arrow is oblique to the normal, so "surface displacement" and the caption describe it correctly; exercise 3 is complete; the lede no longer identifies the boundary terms with the particular form of section 5. Nothing to apply.
  - Run 2, finding 2 (optional): Section 3, "over all space with psi decaying": decay of psi alone does not specify the boundary product; compact support makes the step explicit. Applied after run 2, in the reviewer's wording ("with spatially compactly supported variations").
  - Run 2, finding 3 (optional): Section 6: the net-flux residuals were evaluated at full-precision roots while the plane heights are rounded, and the spread of the hydrogen population is an observed sensitivity to the angular grids, not a bound on the quadrature error. Applied after run 2, in the reviewer's wording: a sentence on the rounding of the plane heights, and "That spread measures the observed sensitivity of the hydrogen population to these angular grids; it does not bound the quadrature error".
  - Run 2, finding 4 (optional): The card text of the registration (as in run 1, finding 4) remains an optional improvement. As for run 1, finding 4.
  - Run 2, finding 5 (optional): Run 2 agreed with the dispositions of the Wolfram AI second read and of run 1 (findings 5 and 6), and with keeping the chapter attribution of Bader (1990) under [record]. Nothing to apply.
- **Changes to the page made because of this review:** run 1: the diagram label (TikZ source, shipped SVG, inline original, figure registry and caption), the left endpoint of exercise 3 and the lede; after run 2: the compact-support wording of section 3 and the two clarifications of section 6.

## Full review (2026-12-12): Wolfram AI gpt-5.4

- **Reader and text:** Wolfram AI, gpt-5.4 (review server), 2026-12-12; readable text sha256 `06d9a8cca7019e3605d1044a61a3d81d486c5bd7f6e82c49c6959ed2829c7792`; page source sha256 `641b65b8c88276a9ee088a0cab0188e1519dc5c6c63ba21841f8b6c02f797c3d`. The package held the page text, DATA-p3.json, DATA-p3a.json, DATA-p3r.json, the glossary, the rules and the register (no source or Lean files); no earlier review. This is the first read of the page as committed, including the three edits made after Codex run 2 (compact support in section 3, the sentence on the rounded plane heights, and the sentence that the spread does not bound the quadrature error).
- **Verdict as returned:** CHANGES REQUIRED (2 findings, both marked blocking). **Re-derived:** the first variation, the one-dimensional Euler-Lagrange equation, the arc-length and oscillator examples, the field variation, Schroedinger's equation from the density, the natural boundary condition, the on-shell identity, the constrained-region variation to the boundary-current form, the exercise answers. **Numbers:** the figure captions and both tables of section 6 agree with the three data files at the printed rounding (its report); not traceable: the RHF/def2-TZVP and libqtaim provenance statements. **Citations:** Schwinger (1951) is consistent with the glossary; Bader (1990, 1994) are [record] and could not be checked. **Not checked:** links, figures, the primary sources, any Lean status (the page has no Lean claim in the changed text).
- **Findings and dispositions:** 1. [blocking] "Step 4 uses only the integrated statement (flux form)" while step 4 states the volume form and steps 5 and 6 differentiate it. Applied, text only: "Step 4 uses only the integrated statement, imposed on each trial region: by Gauss's theorem, the volume condition stated in that step is the flux condition [same equation]"; the equation is unchanged and no digit was added (the old sentence was not wrong, the two forms being equal by Gauss's theorem, but it did not say "for each trial region"). | 2. [blocking] the selector sentence omits the regularity and gradient-flow hypotheses. Rejected: the sentence reads "under the hypotheses stated in the glossary" and "its gradient flow"; the glossary entry on determination states the field and region hypotheses and the register E9 lists more, so the proposed enumeration is shorter than the page's reference.
- **Numbers (agent's check, scripted):** of the 20 distinct numeric tokens with two or more decimals, 19 trace to the three data files at the printed rounding, as do all 18 values in scientific notation. The exception: z = 3.015 bohr in the caption of the first figure of section 6 is the input geometry of the computing script (Li at 0, H at 3.015, unit Bohr), not a value in the data files; the reader's statement that it agrees with a value 3.015417387... in the data is not supported by any file (no such value occurs). The page value stands. For the maintainer: the data file carries no geometry; add it to the provenance (no page change).
- **Focused read** (gpt-5.4, readable text sha256 `aa25b0b67b43577a47e4c7716b2a65872210d04d01e117543ed8da789937a000`; page source sha256 `cce13aa0f57d995b589dd973c8c67ff94617c93c8d0d1d8d9f3ec26917d1298d`): PASS, no finding. Item 1 found correct (the new sentence matches the volume constraint of step 4 for each trial region and its flux form); the rejection confirmed (its line "R1: does not hold" says that the finding does not hold: the sentence already conditions the claim on the full hypotheses of the glossary).
- **Status:** passed (the last read of the current text has no blocking finding). Open, not blocking: Bader (1990) chapters and Bader (1994) stay [record]; the card text in site.json (coordinator-owned; Codex optional finding 4 of 2026-12-11) is unchanged.
