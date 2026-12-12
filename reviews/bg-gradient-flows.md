# Independent Review: `bg-gradient-flows` ("Gradient Flows: Bond Paths, Interatomic Surfaces and Basins")

- **Verdict:** **changes required** (R1 to R4; the model and all checked lithium-dimer numbers reproduce)
- **Reviewer:** an AI reviewer agent (Claude) that did not write the page. This is not a human peer review.
- **Date:** 2026-12-04
- **Page:** `site/articles/bg-gradient-flows.html` (untracked), sha256 `2d6c7f164542b19a228334e47959e1097596774c1ac186f16d6f4e2e08c61aaf`
- **Template (the Find strings are anchored to it):** `build/handoff/bg-math/bg-gradient-flows.tpl`, sha256 `2e381d16cf1929885c541adf1af2c7c6df7c24fd6e131de0983959013f2fcdbc`
- **Repository HEAD:** `657935b` at the start, `782f499` at the end (page hash unchanged); rfwb `6af3420`.
- **Method:** own re-derivation; own Li2 code (RHF with PySCF 2.15.1 for the orbitals, own density derivatives, axis scan with bisection, Newton iteration, adaptive Runge-Kutta from scipy for the surface and the two-side test); at most 4 threads. `p3.py` was read but not run; the 1116-seed meridian search was not repeated (its count 31 x 36 was checked).

## Required changes

Text is given against `build/handoff/bg-math/bg-gradient-flows.tpl`; regenerate with `render.py`.

### R1. "They too are attractors" is false for half of the far points

Each far pair is one maximum and one point of signature -1, as the sentence before says.

Find:
```text
there is also a pair of extrema far out on the axis
```
Replace:
```text
there is also a pair of critical points far out on the axis
```

Find:
```text
and they too are attractors away from any nucleus; nothing here suggests that the exact density has them.
```
Replace:
```text
and the extra attractors too lie away from any nucleus; nothing here suggests that the exact density has them.
```

Also in the table head, find `Further axial extrema beyond Li (z; ρ)` and replace with `Further axial critical points beyond Li (z; ρ)`.

### R2. Bond path and molecular graph differ from the cited source

Bader (1990), sections 2.4.2 and 7.4 (checked in a local text of the book): the line from a (3, -1) point to the two attractors is an atomic interaction line, called a bond path when the arrangement is a bound energy minimum; the molecular graph is the union of the closures of those lines. It does not collect all critical points: ring and cage points are not part of it.

Find:
```text
the unstable set of a (3, −1) point, its two uphill trajectories together with the point, when they end at two attractors; the point is then called a bond critical point.
```
Replace:
```text
the unstable set of a (3, −1) point, its two uphill trajectories together with the point, when they end at two different attractors; the point is then called a bond critical point. Bader reserves the name bond path for a molecule at an energy minimum in a bound state and calls the same line an atomic interaction line otherwise; this page uses the one name for both.
```

Find:
```text
<p><b>Molecular graph:</b> all attractors, critical points and bond paths.</p>
```
Replace:
```text
<p><b>Molecular graph:</b> the bond paths taken together, with the attractors at their ends.</p>
```

### R3. Section 4 needs more smoothness than the page assumes

Section 2 assumes two continuous derivatives. The remainders of order delta squared (gradient) and delta cubed need a third: f = -x^2/2 + |x|^(5/2) has two continuous derivatives and a gradient remainder of order |x|^(3/2).

Find:
```text
Put $\mathbf{r}=\mathbf{p}+\boldsymbol{\delta}$. Taylor's theorem gives
```
Replace:
```text
From here on let $f$ have continuous third derivatives near $\mathbf{p}$. Put $\mathbf{r}=\mathbf{p}+\boldsymbol{\delta}$. Taylor's theorem gives
```

### R4. The existence of a limit point is used but never given

The box "a bounded trajectory tends to exactly one critical point" needs at least one limit point, and step 6 needs it again on the shell.

Find:
```text
A <b>limit point</b> $\mathbf{p}$ is a point it comes arbitrarily close to again and again as $s\to\infty$.
```
Replace:
```text
A <b>limit point</b> $\mathbf{p}$ is a point it comes arbitrarily close to again and again as $s\to\infty$. There is at least one, because infinitely many points in a bounded region of space accumulate somewhere (the Bolzano–Weierstrass theorem, used without proof).
```

## What was re-derived (correct, apart from the points above)

- The logistic-type example; f increases along gradient trajectories; no closed orbits; the shell and ball arguments of section 3; the exponential estimate near a nondegenerate maximum.
- Stable and unstable dimensions in the four-row table; openness of a basin; zero flux on a separatrix surface and the condition at infinity.
- Section 8: gradient, critical points, Hessian values -4, 6, -24, f(1) = -11/12, f(2) = 4/3, partial fractions 1/4, -1/3, 1/12, the first integral and the strip -1 < x < 1.
- Exercises 1 to 5: correct.

## Numbers

Reproduced: def2-TZVP midpoint density and eigenvalues, bond point z = 0.66430 with its values, lithium maximum; difference 0.000351; the surface heights at x = 0.5 to 5 (0.70873, 0.84281, 1.34520, 1.86499, 2.28123, 2.68075); at all six, the outer side ends at Li and the inner side at the midpoint; energies, midpoint eigenvalues and bond-point positions of all six bases; the far pairs in cc-pVTZ (18.43, 19.55) and cc-pVQZ (21.81, 23.07) with their densities and signs, transverse curvature included, and none up to 25 bohr in the other four; the column "change with coarser settings" (fixed-step Runge-Kutta at both settings, all six rows). The script hash recorded in `p3.json` matches `p3.py`.

## Figures, markup, house rules

- Whole page parses with `xml.etree.ElementTree`; no `!`, raw backtick, `mathvariant="bold"`, curly quotation or duplicate id; SVG colours are `#rrggbb` or `none`; the three inline SVGs equal the files in `site/figures/bg-gradient-flows/`. Neutral-question lede. No statement about the library; no population is claimed.
- Preview build in a scratch copy: 81 pages, 0 problems. At 1000 and 500 px: no page-level overflow; two tables scroll inside their wrappers at 500 px. The three figures are legible and their arrows point uphill.

## Citations

Cao, Gatti, MacDougall and Bader 141, 380 (1987) confirmed against Crossref; its title is "On the presence of non-nuclear attractors in the charge distributions of Li and Na clusters". Perko 3rd ed. (Springer, 2001) confirmed against Open Library. Bader chapters 2 and 3 confirmed against the book's table of contents.

**Open:** Gatti, Fantucci and Pacchioni 72, 433 (1987) matches the reference list in a local text of Bader's book; it was not found online.

## Recommended, not blocking

- Section 6: `An attractor of this flow is a maximum $\mathbf{p}$.` to `The attractors considered here are the nondegenerate maxima $\mathbf{p}$ of $f$.`
- Atom: `an attractor at a nucleus together with its basin.` to `an attractor at a nucleus (in an approximate density, possibly just beside it) together with its basin.` In the cyclopropane density of the previous page the hydrogen maxima are 0.033 bohr from the protons.
- At a point nucleus the trajectory reaches the tip at a finite s, not as s tends to infinity; "stable set" should be read to include that.
- Section 9: `in which each wave function is a sum of fixed Gaussian functions` to `in which the density is built from one-electron wave functions, each a sum of fixed Gaussian functions` (this page's prerequisites do not introduce wave functions).
- Further reading: `Non-nuclear attractors in small lithium clusters` to `Non-nuclear attractors in small lithium and sodium clusters`.
- Provenance points into `build/`, which git ignores.
- This page depends on `bg-div-grad-curl` and `bg-eigenvalues-inertia` going live.

## Realignment (2026-12-11)

- **Status:** full review by the Wolfram AI done on 2026-12-11 (section "Full review (2026-12-11)" below); second read by the Wolfram AI on 2026-12-11, final verdict PASS (section "Full review (2026-12-11)", last entry); full review by Codex (gpt-6-astra, ultra) on 2026-12-11, final verdict PASS (section "Full review (2026-12-11): Codex gpt-6-astra ultra").
- **Page after the realignment:** `site/articles/bg-gradient-flows.html`, sha256 `17c3a9b305e884f9ba4bbfc62443d06dfc0e75d6e249f1d9819c15ac81f4aeb4`.
- **Class:** content and framing. The page is also the source of three figures that the glossary reuses; a full review that passes with all its data available would let the glossary's links to it go live.
- **What changed:** Lede: the neutral opening question is kept; added that the pieces are the basins of the function's gradient flow, that in the analysis of atoms in molecules (AIM) the function is a selector field whose basins are the atoms, and a pointer to the glossary. Applies the earlier review's required changes: R4 (section 3: the existence of a limit point, by Bolzano-Weierstrass), R3 (section 4: continuous third derivatives), R2 (section 7: a bond path needs two different attractors, and Bader's name atomic interaction line; the molecular graph is the bond paths with the attractors at their ends) and R1 (section 9: critical points rather than extrema; the extra attractors lie away from any nucleus), and the recommended changes it adopted (attractors are the nondegenerate maxima; the tip of a point nucleus is reached at a finite parameter; the density is built from one-electron wave functions; lithium and sodium clusters). Section 6: basin boundaries named, separatrix kept as the dynamical-systems name, and the zero-flux condition stated as a property of the basins. Section 7 retitled "The Selector Field and the Atoms": the selector postulate (J0 in the rest frame of the nuclei) with the electron density as its nonrelativistic limit; definitions of basin, bond path, interatomic surface (also zero-flux surface, basin boundary), molecular graph and atom; a note "In this project" that states the determination theorem in the glossary's words and the point-nucleus limit. The basis-set table rows now run from the lowest energy to the highest, with the published basis names (no value moved between rows). Further reading: the calculus-of-variations link now says the action gives balance laws for every region and the selector field chooses the regions. American spelling (neighbors, forever, around, idealized, colored, center), including the aria-labels of two figures (in the page and in site/figures/bg-gradient-flows/flow-axis.svg and flow-li2.svg; no other change inside a figure). Title suffix and footer: AIM.
- **Self-checks:** The preview build reports 0 problems. A guard script compared the page with its earlier text: svg, script and style blocks and every math block are identical except as listed under What changed; no number was removed and none was added except the superscript 0 of J0; the page parses as XML; there is no exclamation mark, backtick, bold MathML attribute or quotation mark in the visible text; spelling is American; every ../slug/ link resolves to a page registered in site.json and every glossary anchor exists; the two prerequisite links ../bg-div-grad-curl/ and ../bg-eigenvalues-inertia/ point to pages that are not registered in site.json (unchanged from before the realignment). These checks are the realigning agent's own and are not an independent review.
- **Codex findings received before it became unavailable (one round, on the realigned text of that moment; Codex, model gpt-6-astra, reasoning effort ultra, 2026-12-11):** verdict CHANGES REQUIRED with two blocking findings, both applied. (1) Section 7 said that the basin of a non-nuclear attractor "contains no nucleus", which overstates what follows from the definition; applied: the sentence now says it only of the midpoint attractor of the example below and adds that in a smooth approximate density a maximum can lie slightly beside a nucleus that its basin contains. (2) The aria-label of the axis figure kept the British "centre"; applied in the page and in site/figures/bg-gradient-flows/flow-axis.svg. The same review found R1 to R4 correctly resolved, the determination statement consistent with the Lean theorem and the structure Tame, and every table value consistent with p3.json; it ran no fresh calculation (PySCF and SciPy were unavailable to it). The text after applying the two findings has not been re-reviewed.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 2. **Final verdict:** PASS (no blocking finding remains; the round 2 brief gave the round 1 disposition and asked the reviewer not to repeat that finding unless the new clause was wrong).
- **Page read by the final round:** `site/articles/bg-gradient-flows.html`, sha256 `3715a0faabe75475a33eb14663492ff9f797a9b09509197d288f8cebef5b5247`. The page changed after this round: the later entries of this record and the Codex section list the changes. The committed page has sha256 `17c3a9b305e884f9ba4bbfc62443d06dfc0e75d6e249f1d9819c15ac81f4aeb4`.
- **What the reviewer saw:** a text rendering of the page with the mathematics as LaTeX, the text diff against the earlier page, this record, the glossary with its anchor ids, a script-resolved list of the page's links, the register of postulates and the rules, the Lean statements where the page cites them, and slim computed data. It saw no HTML, figures or links.
- **What it could not check:** links (resolved by a script instead), figures, numbers that have no data in the package, books such as Bader (1990), and anything that needs running a command. It is a different model family from the other reviewers and is not infallible; every finding below was judged by the realigning agent.
- **Findings and dispositions:**
  - Round 1, finding 1 (blocking): Section 7, the note "In this project": "end at a maximum" is said to be stronger than the Lean theorem, which uses peaks (proposed replacement: "end at a peak (a critical point at positive density with no direction of positive curvature)"). Rejected as an error. The determination theorem (ae_mem_iff_mem_basin) holds for any set P of points that the trajectories reach, and the page states the instance in which P is the set of maxima: the hypothesis is stronger, so the statement is weaker and still true. The proposed replacement would also bring "positive density" into a statement about a general function. A clarifying clause was added instead ("and the statement above is the case in which the peaks are the maxima"); round 2 found it correct and found no contradiction.
  - Round 2: No findings. The reviewer reported re-deriving sections 1 to 9, the Bolzano-Weierstrass sentence (R4), the third-derivative hypothesis (R3), the definitions of section 7 (R2) and the reordered basis-set table against the slim data (R1), and the two Codex corrections of the earlier round. The round 2 brief gave the round 1 disposition, asked the reviewer not to repeat that finding unless the new clause was wrong, and asked it to re-derive sections 1 to 6 and 8 and to recheck the four earlier corrections (R1 to R4). Nothing to apply. Data in the package were the slim form of p3.json (without the trajectory, contour and axis-profile arrays), so the figures' data were not checked.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items.** It replaces the Gemini recheck that this record named before: the maintainer decided on 2026-12-11 that no review waits for Gemini or Codex. The read was submitted through the review server with the page's notes, the flagged items below, the page, the glossary, the register, the Lean files the page cites and the slim data; it is text only and cannot open links or figures.
  - **Runs:** 1. **Final verdict:** PASS (no finding at all).
  - **Page read by the final run:** `site/articles/bg-gradient-flows.html`, sha256 `3715a0faabe75475a33eb14663492ff9f797a9b09509197d288f8cebef5b5247`. The page changed after this run: the Codex section lists the changes. The committed page has sha256 `17c3a9b305e884f9ba4bbfc62443d06dfc0e75d6e249f1d9819c15ac81f4aeb4`.
  - **Flagged items:** six items: (1) the note "In this project" of section 7 (the determination theorem in the glossary's words, the clause on peaks and maxima, the point-nucleus limit) against SelectorDetermination.lean, BasinIntFlow.lean (the structure Tame) and the glossary; (2) the definitions of section 7 and the sentence on non-nuclear attractors; (3) the limit-point sentence of section 3 (Bolzano-Weierstrass) and the continuous third derivatives of section 4; (4) the zero-flux condition and the naming of basin boundaries in section 6; (5) every row of the reordered basis-set table against DATA-p3.json; (6) whether the page as it stands passes a full review with the material available (the glossary's links wait for the answer).
  - **Findings and dispositions:**
    - Run 1: No findings. All six items were found correct. The reviewer matched the determination statement and the clause on peaks to ae_mem_iff_mem_basin, j0_atom_determined and the structure Tame; found the definitions, the Bolzano-Weierstrass sentence and the third-derivative hypothesis correct; found every row of the reordered table (six basis sets) in agreement with the data, with no value moved between rows; and answered item 6 that the page as it stands passes with the material in the package. The first submission ended with a service error (HTTP 504, no text) and was run again unchanged. Nothing to apply.
  - **What it could not check:** the figures and their aria-label changes (it cannot open them); a recomputation of the numbers (it cannot run p3.py or PySCF) and the trajectory, contour and axis-profile arrays, which were not in the slim data; the books (Bader, Perko); the two prerequisite pages that are not registered in site.json.

## Full review (2026-12-11): Codex gpt-6-astra ultra

- **Reviewer and route:** Codex, model gpt-6-astra, reasoning effort ultra, run read-only on a scratch copy of the full package through the maintainers' submit script. The prompt is the page's full-review prompt: an independent re-derivation of the mathematics, the numbers against the data, the citations, the message and the writing rules. It told the reviewer to form its own findings before it read the earlier reviews (the Wolfram AI full review and second read recorded above) and to say whether it agrees with each rejected or partly applied finding.
- **Runs:** 2. **Final verdict:** PASS (run 1 passed with four optional findings, all applied; run 2 passed with no finding. The reviewer says the page passes a full review with the supplied data package, within the limits below, which is what the glossary's links to this page waited for).
- **Page read by the final run:** `site/articles/bg-gradient-flows.html`, sha256 `17c3a9b305e884f9ba4bbfc62443d06dfc0e75d6e249f1d9819c15ac81f4aeb4`.
- **What it reports having checked:** the trajectory solution, the convergence argument, the Taylor estimates, the stable and unstable dimensions, the zero-flux identity, the polynomial example and the exercises, all re-derived; the determination statement against the Lean statements (the structure Tame), the register and the glossary; every displayed molecular table value traced to p3.json and rounded correctly; the density and surface differences, the classifications, the search-grid count and the basis ordering; the hash of the generating script against its provenance; the three figure sources reproduced from the supplied data in memory; XML, internal links, glossary anchors, protected blocks and numeric tokens.
- **What it could not check:** the electronic-structure calculations and the trajectory integrations were not rerun (PySCF and SciPy were unavailable to it); the archive keeps no brackets or residual histories for the remote critical points, so independent error bounds for those coordinates are unverified; the Lean proofs were not compiled; the exact Bader passages, browser rendering, the public availability of the handoff archive and the two unregistered prerequisite pages were not checked.
- **Findings and dispositions:**
  - Run 1, finding 1 (optional): Section 7: the clause "the statement above is the case in which the peaks are the maxima" is correct and the rejection of the Wolfram AI's proposal to say "peak" was justified, because ae_mem_iff_mem_basin takes an arbitrary set of limiting points; for greater precision the sentence on peaks could say that the general theorem permits any set of limiting points, that the statement above uses the maxima and assumes that almost every trajectory ends there, and that the theorem for J0 uses peaks, which need not be maxima. Applied in the reviewer's wording.
  - Run 1, finding 2 (optional): Section 5: "these sets are smooth surfaces or curves" omits the points and open regions that the following table includes, and "smooth" leaves the differentiability class informal (proposed: differentiable manifolds that are points, curves, surfaces or open regions by dimension). Applied in the reviewer's wording.
  - Run 1, finding 3 (optional): Section 9, the interatomic-surface table: the surface heights are interpolated at the tabulated distances, but the side tests use the nearest stored integration points (proposed caption: with side tests at the nearest integration points to the tabulated distances). Applied in the reviewer's wording. No value changed.
  - Run 1, finding 4 (optional): Section 9: "at densities no larger than 7.3 x 10^-12" quotes a rounded largest archived value as if it were an exact ceiling (proposed: "about"). Applied. The number is unchanged.
  - Run 1, finding 5 (optional): The earlier required changes R1 to R4, both Codex corrections of the earlier round and the adopted recommendations were found correctly resolved; the reference into an ignored build folder remains an optional public-access concern, not an untraceable number. Nothing to apply.
  - Run 2: No findings. The reviewer confirmed that the four changes are correct, that the earlier dispositions are justified, and that no blocking finding remains. Nothing to apply.
- **Changes to the page made because of this review:** the four precisions of run 1; run 2 read the page as committed.
