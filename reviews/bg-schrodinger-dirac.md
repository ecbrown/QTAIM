# Independent Review: `bg-schrodinger-dirac` ("Schrödinger and Dirac: What Changes in the Electron's Equation")

**Verdict: passed** (2026-12-04). No error found in the page's mathematics, computed numbers or quoted values. Optional wording edits are in section 4. One matter outside this page must be handled by the maintainer: sections 4 and 11 sit beside `commentary-cioslowski-dirac` (linked from section 11), whose published squared-Dirac identity has the opposite signs and is wrong (see `reviews/commentary-cioslowski-dirac.md`). This page's version is the correct one.

- **Page:** `site/articles/bg-schrodinger-dirac.html` (unpublished; entry `build/handoff/entries/bg-schrodinger-dirac.json`, not yet in `site.json`)
- **Generator and data:** `build/handoff/bg-schrodinger-dirac/`
- **`rfwb` commit at the preview build:** `6af3420`
- **Method:** own scripts (Wolfram 15 for the operator identities; own numpy code for energies, radial solutions and the Gordon decomposition). `compute.py` was read, not run.

## 1. Derivations

Re-derived: both Euler–Lagrange steps; the squared plane-wave relation; `(α·π)² = π² + Σ·B/c` and the squared Dirac equation with `V = −φ`; `g = 2`; both continuity equations; the Gordon steps; the small-component elimination, the `σ·p (ε−V) σ·p` identity, the renormalisation `φ = (1+p²/8c²)χ`, the Darwin and spin–orbit forms; the Dirac `1s` density, small weight, mean radius and flux power `r^(2γ−1)`; the surface terms for both variations; `ℒ_S = −∇²ρ/4` and `ℒ_D = 0` on shell; the one-sided minus symmetrised kinetic density; the leading-order limit `t_D − 2c²η†η → −Re[χ†∇²χ]/2`; the node condition count.

Numerical and symbolic checks:

| check | result |
|---|---|
| squared operator with generic `A(r)`, `φ(r)`, `ψ(r)` | holds only for `π² + Σ·B/c − (i/c)α·E` |
| exact Dirac `1s`, `Z = 79` | residual below 1e-200 with that sign; 1.38 with the other `α·E` sign |
| uniform `B`, charge −1 | the zero mode of `π² + Σ·B/c` is spin down, as `g = +2` requires |
| `σ·p (ε−V) σ·p` identity, `[p², V]` and the halving of the Darwin term, the four surface-term entries, one-sided minus symmetrised kinetic density, `t_D − 2c²η†η` limit (generic fields, symbolic) | all hold |
| Gordon decomposition, random `A`, `V`, `ψ`, `∇ψ`, with `∂tψ` from the Dirac equation (200 trials) | error 1.1e-15; opposite polarisation sign fails |

## 2. Numbers

| item | independent result | page |
|---|---|---|
| energy table, 16 rows | closed forms | all agree to printed digits |
| free-particle table, `2c²`, 1.0220 MeV, `g = 2.002323` | recomputed | agree |
| first-order `1s` corrections, `Z` = 1, 26, 79, 118 | analytic `−5Z⁴/8c²`, `Z⁴/2c²` | agree |
| first-order miss 0.056 (Fe), 978 (Og); ratio on doubling `c` | 0.05601, 978.09; 16.28 | agree |
| `γ`, `2γ−2`, small weight, radius ratios, `Z < 118.68`, `(Zα)²` | recomputed | agree |
| density ratios at `r` = 1e-4 and `1/Z` (`Z = 79`) | 6.215, 1.058 | 6.22, 1.06 |
| Gaussian nucleus, own RK4 on `(P, Q)` in `ln r` with two-sided matching (same method family as `compute.py`, separately written), two step counts | rms 1.027e-4, 1.158e-4; shifts 1.7900, 127.283; ρ(0) (at r = 1e-7) 9.192e5, 2.340e7 | agree |
| `n = 2` Dirac states solved with the same code, not from the closed-form radial functions; energies reproduce the closed form to 1e-12, which validates the solver | `2s` zeros and min/max ratios for all four `Z`; `2p₁/₂` small zero 0.06685 (`Z = 79`), no large zero | agree |
| quoted check errors (2.3e-16, 4.8e-2, 7.8e-16, 1.2e-16) | match `data.json` | agree |

## 3. Literature and citations

- **Mercury, 105 K:** confirmed in the abstract as served by PubMed (PMID 23780699): the melting temperature of bulk mercury is lowered by 105 K. The author's search-summary caveat is resolved. `literature.json` may cite that record.
- **Powell 1968:** Crossref (`10.1021/ed045p558`) gives "Relativistic quantum chemistry: The electrons and the nodes", J. Chem. Educ. 45, 558. The page claims only what the title supports. Full text not read.
- **Gold, 3.5 and 1.9 eV:** confirmed in the Romaniello–de Boeij abstract as served by the ETSF publication record (`etsf.polytechnique.fr/bibcite/reference/422`).
- **Lead–acid, 2.13 V, 2.11 V, 1.7–1.8 V, mainly PbO₂:** confirmed in the arXiv:1008.4872 abstract.
- **Bibliography:** Crossref records matched for Schrödinger, Dirac, Pauli, Gordon, Lévy-Leblond, Foldy–Wouthuysen, Brown–Ravenhall, Sucher, Stanton–Havriliak, Kato, Visscher–Dyall, Powell, Pyykkö–Desclaux, Pyykkö, Romaniello–de Boeij (article 164303), Calvo et al. and Ahuja et al. (article 018301). Cioslowski–Karwowski stays `[secondhand]`; Bader 1990 not rechecked.

## 4. House rules, markup, links; optional edits

- XML parses; no `!`, backticks or `mathvariant="bold"`; links resolve; opening is a neutral question; `Γ_e`, `ℒ_BO` and `L(Ω)` follow the conventions; no "strictly positive".
- No claim listed in `site/audit-notices.json` is repeated.
- Scratch preview build with the entry added: 0 problems; no overflow at 1000 or 500 px. The three figures were rendered and inspected.
- Not required, offered as improvements:
  1. Section 12: replace `These three numbers are quoted from the cited work, not computed here.` with `The values in these three examples are quoted from the cited work, not computed here.`
  2. Section 7: replace `The bare many-electron Dirac–Coulomb operator has no normalisable bound eigenstates` with `The bare many-electron Dirac–Coulomb operator is not expected to have normalisable bound eigenstates` (the cited argument is not a general theorem).
- The quoted literature numbers enter `page.tpl` through `literature.json`; none is typed into the text. The 0.0001 bohr in the density caption is a chosen radius. The figures are generated TikZ SVGs inlined by `page.py`; `figures.json` has no entry for this page, which that route does not need.
- At publication: add the entry to `site.json` and set `review.status`. Correct the commentary page first or at the same time, since sections 4 and 11 sit beside it.

Banner item added 5 December 2026 at the maintainer's request: section 11's statement that Bader's atom comes from the
surface term of the variation, and the entry of the table in section 13 that gives the Schrödinger atomic surface as
coming from the action, have not been shown; zero flux on every patch is a condition that defines the atom.

Reviewed independently on 2026-12-05 (reviews/site-banner8-2026-12-05.md): passed. The review covers the banner item
of that date, not the page's other statements, numbers or citations.

2026-12-05, text corrected (draft): section 11 says that Bader's atom is defined by a condition on the surface term,
zero flux on every patch, and the table of section 13 calls it the defining condition rather than a result of the
action. The sentence on the derivation of the surface is unchanged. The banner item goes. Not independently reviewed;
`review.status` was not changed.

2026-12-05, further change (draft): the Schrödinger line under the heading on what zero flux means for each takes the
wording suggested in the independent check of 5 December (reviews/site-banner8-2026-12-05.md). Not independently
reviewed.

2026-12-05, further change (draft): section 11 now says, as the published warning of that day does, that for a uniform
change of amplitude the surface term is up to a constant factor the flux of ∇ρ. Not independently reviewed.

2026-12-05, further change (draft), section 11: zero flux gives the basin one value for G and K, in place of one
well-defined kinetic energy (related wording named in reviews/site-banner9-2026-12-05.md). Not independently reviewed;
`review.status` was not changed.

2026-12-05, further change on the independent check of that day: the lede and the sentence on the derivation of the
surface no longer imply that the Schrödinger surface is derived.

Reviewed independently on 2026-12-05 (reviews/site-zeroflux2-2026-12-05.md): passed with the changes named there. The
review covers the sentences this text round changed (the citations in them checked against the research code’s
records, not the primary texts), not the page’s other statements, numbers or citations.

## Realignment (2026-12-11)

- **Status:** full review by the Wolfram AI done on 2026-12-11 (section "Full review (2026-12-11)" below); second read by the Wolfram AI on 2026-12-11, final verdict PASS (section "Full review (2026-12-11)", last entry); full review by Codex (gpt-6-astra, ultra) on 2026-12-11, final verdict CHANGES REQUIRED (section "Full review (2026-12-11): Codex gpt-6-astra ultra"); the changes after Codex run 2 read by the Wolfram AI (gpt-5.4) on 2026-12-11, final verdict PASS (section "Focused read of the changes after Codex run 2 (2026-12-11)").
- **Page after the realignment:** `site/articles/bg-schrodinger-dirac.html`, sha256 `c5cc770dee659a1007ccfe88869c54417a484c6ccfcaa88db739bb788af262a5`.
- **Class:** content and framing (lede; section 11 and its subsections; the last table row).
- **What changed:** Lede: the surface term of the action replaces "the surface term that Bader's zero-flux condition makes vanish", and one sentence is added (the Dirac equation gives the electron number density J0 = psi-dagger psi, the field the selector postulate takes to determine the atoms; its nonrelativistic limit is the electron density, whose basins are Bader's atoms). Section 11 retitled "Boundary Terms and the Atoms": the boundary part of the variation exists for every region; Bader asked for regions on which it vanishes; the Dirac amplitude term vanishes on every surface, so the action does not choose the regions; the subsection "What Zero Flux Means for Each" became "The Atoms in Each Case": for Schroedinger the atoms are the basins of rho (Bader's atoms); for the four-component density the selector postulate takes J0 in the rest frame of the nuclei, atoms are the basins of its gradient flow labeled by their maxima, the postulate is motivated by the role of J0 in Maxwell's source but is not derived from the first-order Lagrangian, the determination theorem fixes the basins up to measure zero under the hypotheses stated in the glossary, convergence of the basin partitions as c goes to infinity is not established, and other surfaces are named with the site's standard names (the modulus surface, the scalar-density surface, the large-component surface, the Gordon surface, the Pauli surface); the point-nucleus paragraph notes that a point nucleus is outside the hypotheses of the determination theorem; the chemical-Lagrangian paragraph says the full model is a research target and that for the Dirac Lagrangian the action fixes no surface and the selector must; the last row of the side-by-side table reads "atoms: basins of rho; basins of Gamma_e by the selector postulate". Section 12: heading without a question; "Color". American spelling throughout (realized, linearized, magnetization, normalized, regularized, normalizable, ionization, center, neighboring, symmetrized, and "polarization" inside the Gordon decomposition display, the only change inside a math block); the quotation marks around "electron and positron" removed. No equation or number changed. Title suffix, meta description and footer: AIM.
- **Self-checks:** The preview build reports 0 problems. A guard script compared the page with its earlier text: svg, script and style blocks and every math block are identical except as listed under What changed; no number was removed and none was added except the superscript 0 of J0; the page parses as XML; there is no exclamation mark, backtick, bold MathML attribute or quotation mark in the visible text; spelling is American; every ../slug/ link resolves to a page registered in site.json and every glossary anchor exists. These checks are the realigning agent's own and are not an independent review.
- **Codex findings received:** none.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 1. **Final verdict:** PASS (no blocking finding; no finding at all).
- **Page read by the final round:** `site/articles/bg-schrodinger-dirac.html`, sha256 `de38f21ac2ed80578ff96e694ca0ddbda0db67e9e1213e52cdca59f591ffd248`. The page changed after this round: the later entries of this record and the Codex section list the changes. The committed page has sha256 `c5cc770dee659a1007ccfe88869c54417a484c6ccfcaa88db739bb788af262a5`.
- **What the reviewer saw:** a text rendering of the page with the mathematics as LaTeX, the text diff against the earlier page, this record, the glossary with its anchor ids, a script-resolved list of the page's links, the register of postulates and the rules, the Lean statements where the page cites them, and slim computed data. It saw no HTML, figures or links.
- **What it could not check:** links (resolved by a script instead), figures, numbers that have no data in the package, books such as Bader (1990), and anything that needs running a command. It is a different model family from the other reviewers and is not infallible; every finding below was judged by the realigning agent.
- **Findings and dispositions:**
  - Round 1: No findings. The reviewer reported re-deriving sections 1 to 6 and 8 to 11 (the Dirac matrices and their anticommutation relations, both Lagrangian densities and the equations they give, the energy-momentum relation and its expansion, the squared Dirac equation and g = 2, the continuity equations and the Gordon decomposition, the elimination of the small component and the Pauli Hamiltonian, the density of the Dirac 1s state and its r^(2 gamma - 2) behavior, the nodes, and the surface terms with L = -(1/4) laplacian of rho for Schroedinger and zero for Dirac on shell), found the new statements about the selector, the determination theorem and the first-order Lagrangian consistent with the register and with SelectorDetermination.lean, and found every number consistent with the data. Nothing to apply. The reviewer could not run the scripts, open the figures or open the linked commentary page (the Dirac boundary problem).
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items.** It replaces the Gemini recheck that this record named before: the maintainer decided on 2026-12-11 that no review waits for Gemini or Codex. The read was submitted through the review server with the page's notes, the flagged items below, the page, the glossary, the register, the Lean files the page cites and the slim data; it is text only and cannot open links or figures.
  - **Runs:** 1. **Final verdict:** PASS (no finding at all).
  - **Page read by the final run:** `site/articles/bg-schrodinger-dirac.html`, sha256 `de38f21ac2ed80578ff96e694ca0ddbda0db67e9e1213e52cdca59f591ffd248`. The page changed after this run: the Codex section lists the changes. The committed page has sha256 `c5cc770dee659a1007ccfe88869c54417a484c6ccfcaa88db739bb788af262a5`.
  - **Flagged items:** four items: (1) the mathematics of section 11 (the boundary part of the variation for every region, the Schroedinger case on a basin boundary, and the Dirac case on shell, checked against Bridge.lagrangian_zero_of_diracAt in Bridges.lean); (2) "The Atoms in Each Case" against the register, the glossary and SelectorDetermination.lean; (3) the point-nucleus and chemical-Lagrangian paragraphs; (4) the last row of the side-by-side table and the sentence of the lede on J0.
  - **Findings and dispositions:**
    - Run 1: No findings. All four items were found correct. For item 1 the reviewer confirmed that the page is exactly as strong as the theorem in Bridges.lean (alpha_k and beta Hermitian, beta squared one, the Dirac equation at every point of the region, any measure), which the first full review could not see. It found no claim that the basin partitions converge as c goes to infinity and no overstatement of what the first-order Lagrangian derives. Nothing to apply.
  - **What it could not check:** the figures; the books (Bader 1990 and the cited articles); running code or the Lean proofs (it read the sources only); the full text of the linked commentary page.

## Full review (2026-12-11): Codex gpt-6-astra ultra

- **Reviewer and route:** Codex, model gpt-6-astra, reasoning effort ultra, run read-only on a scratch copy of the full package through the maintainers' submit script. The prompt is the page's full-review prompt: an independent re-derivation of the mathematics, the numbers against the data, the citations, the message and the writing rules. It told the reviewer to form its own findings before it read the earlier reviews (the Wolfram AI full review and second read recorded above) and to say whether it agrees with each rejected or partly applied finding.
- **Runs:** 2, and a third that did not start (usage limit). **Final verdict:** CHANGES REQUIRED (both blocking findings of run 2 and its three optional findings are applied; Codex was run twice; the third run, asked for afterwards, did not start because Codex reported its usage limit (see the last entry), so the changes made after run 2, including the new mathematics and the restored tags, have had no reader).
- **Page read by the final run:** `site/articles/bg-schrodinger-dirac.html`, sha256 `69c0e70a724f537832d73d31d0638ea645d437e094c0fae0555cfb72a4241f67`. The committed page differs from it in the changes made after run 2, listed below under "Changes to the page made because of this review". The committed page has sha256 `c5cc770dee659a1007ccfe88869c54417a484c6ccfcaa88db739bb788af262a5`.
- **What it reports having checked:** the field equations, the dispersion relation, the magnetic coupling, the continuity equations, the Gordon decomposition, the nonrelativistic expansion, the hydrogenic formulas, the boundary variations and the kinetic-density identities, all re-derived; the numerical tables recomputed independently, including the Gaussian-nucleus energies and densities, the radial nodes and the density minima, and the recorded operator diagnostics reproduced; plotted data and coordinates; the selector and on-shell claims against the glossary, the register and the Lean sources, with their hypotheses; the abstracts of the gold, mercury and battery examples; XML, characters, internal links and anchors.
- **What it could not check:** the Lean proofs were not compiled and their unavailable imports not audited; browser rendering and the unprovided linked articles were not checked; the library header is absent, so the speed-of-light input was verified against the supplied data and not against its header definition; the numerical agreement validates the stated models, not their experimental accuracy; the primary texts, especially Bader's book and the Cioslowski-Karwowski chapter, are unverified beyond bibliographic records and the explicitly secondhand attribution.
- **Findings and dispositions:**
  - Run 1, finding 1 (blocking): Section 11: "so the action fixes no surface and the selector must" overstates what the tested criteria show. Applied: the conclusions say that L = 0 on every region where the Dirac equation holds, that neither this regional-value condition nor the amplitude variation distinguishes atomic regions, and that no general impossibility theorem for the full Dirac-Maxwell action is established.
  - Run 1, finding 2 (blocking): Section 11: the amplitude statement is not restricted to the Schroedinger Lagrangian, "the regional action principle closes" is too strong, and "at every point" needs "wherever the boundary has a normal". Applied.
  - Run 1, finding 3 (blocking): Section 3: "eta is smaller by roughly Z alpha / 2 near a nucleus" is not a pointwise bound for general spinors; a p-1/2 state has a lower component that dominates near the nucleus. Applied: the estimate is stated for a weakly relativistic hydrogen-like ground state, with the caveat.
  - Run 1, finding 4 (blocking): Sections 0, 9, 11 and 13: gamma and the exponent apply to |kappa| = 1 states and to Z alpha below one. Applied.
  - Run 1, finding 5 (blocking): Section 7: the no-pair operator needs the restriction of the state space to the positive-energy projector. Applied.
  - Run 1, finding 6 (blocking): Section 7: "has no normalizable bound eigenstates" is an unrestricted theorem claim. Applied: the sentence describes continuum dissolution.
  - Run 1, finding 7 (blocking): Section 8: the last column holds signed relative percentages, not energy differences in hartree. Applied: the sentence and the column heading say so; every table value is retained.
  - Run 1, finding 8 (blocking): Sections 5 and 11: the plane-wave checks test finite-c identities, not the limit or stationary-state vanishing. Applied.
  - Run 1, finding 9 (blocking): Section 4: the heading "Spin: Put In by Hand, or Coming Out" is conversational. Applied: "Spin and the Magnetic Coupling".
  - Run 1, finding 10 (optional): Section 12: "These three numbers" (optional). Applied.
  - Run 2, finding 1 (blocking): Section 4: "the total is (L + 2S) dot B / (2c)" lacks the qualifications that it is the linear Zeeman interaction in a uniform field and that the kinetic energy also contains the diamagnetic term. Applied after run 2, in the reviewer's wording.
  - Run 2, finding 2 (blocking): Section 7: "Basis sets must tie the small component to the large one" overstates kinetic balance, which is a standard construction and not a universal requirement. Applied after run 2, in the reviewer's wording.
  - Run 2, finding 3 (optional): Section 6: the exact elimination needs a nonzero denominator and the expansion is for the electron branch and is not uniform near a point Coulomb nucleus. Applied after run 2.
  - Run 2, finding 4 (optional): Section 11: "This is the observation of Cioslowski and Karwowski" could be read as attributing the project's selector interpretation to them. Applied after run 2.
  - Run 2, finding 5 (optional): Section 13: the row "nodes of a real orbital" also governs the Dirac column. Applied after run 2: "orbital nodes", with surfaces for a real orbital, lines for a complex orbital, and generically no common zeros for the spinor.
  - Run 3 (not run): The third run was started for this page and ended at once with exit code 75: Codex reported its usage limit ("try again at Dec 18th, 2026 10:23 PM"). The package for the run is built and unchanged. Nothing was changed on the page because of it. The run can be repeated after the reset, one command for the page; until then the changes made after run 2 have had no reader.
- **Changes to the page made because of this review:** run 1: the scope of the Dirac statements, the size of the small component, the domain of gamma, the no-pair definition, the Brown-Ravenhall sentence, the table column, the descriptions of the two numerical checks and two headings and sentences; after run 2: the Zeeman qualifications, the kinetic-balance sentence, the domain of the expansion in section 6, the attribution in section 11 and the node row.

## Focused read of the changes after Codex run 2 (2026-12-11): Wolfram AI Access

- **Why:** the third Codex run could not start (Codex reported its usage limit; it resets on 2026-12-18 at 22:23). On the coordinator's instruction the changes made after Codex run 2 were read instead by the Wolfram AI, through the review server. The Wolfram AI is a different and weaker reader than Codex, and its verdict is not a Codex verdict; the Codex run can still be repeated after the reset.
- **What was read:** the changes made after Codex run 2, as a text diff against the page as that run read it, together with the whole page, this record, the glossary of the development branch, the register, the Lean files the page cites, the slim data and the short passages of Bader (1990) or the library constant where the changes cite them. Text only. The package of the second read was scanned before its submission and carried no name of the maintainer, no email address and no home-directory path; the package of the first read, made before that rule, was built by the same script from the same sources and was not scanned before its submission.
- **Reads:** read 1: model gpt-5-mini, verdict PASS (made before the coordinator moved the reviews to gpt-5.4); read 2: model gpt-5.4, verdict PASS.
- **Final verdict:** PASS (no finding in either read).
- **Page read by the final read:** `site/articles/bg-schrodinger-dirac.html`, sha256 `c5cc770dee659a1007ccfe88869c54417a484c6ccfcaa88db739bb788af262a5`.
- **Flagged changes:** five changes: (1) the uniform-field Zeeman statement of section 4; (2) the domain of the elimination and the expansion in section 6; (3) the kinetic-balance sentence of section 7; (4) the attribution in section 11 of the vanishing of the on-shell Dirac Lagrangian; (5) the row on orbital nodes in section 13.
- **Findings and dispositions:**
  - Read 1: No findings. All flagged changes were found correct. Nothing to apply.
  - Read 2: No findings. All flagged changes were found correct. Nothing to apply.
- **Changes to the page made because of these reads:** none: neither read asked for a change.
- **What it could not check:** the linked commentary page; figures; books and articles not in the package; running Lean or any command.

**Change after review (2026-12-12, maintainer: sections are numbered from 1):** the fourteen section headings are
renumbered from 0-13 to 1-14, and the one reference to "section 6" (the fine-structure terms, in the nonrelativistic
limit) now reads "section 7". No other text changed.
