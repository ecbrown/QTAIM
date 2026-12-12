# Independent Review: `qa-zero-flux` ("Why does Bader's zero-flux condition define an open quantum atom?")

- **Page:** `site/articles/qa-zero-flux.html` (`slug: qa-zero-flux`)
- **Reviewed `rfwb` Commit:** `e9c8528` (`spec/chemical-lagrangian.md`, `spec/action-principle.md`, `spec/iqa-tutorial.md`)
- **Verdict:** **passed**

## 1. Derivations Re-derived Step by Step

1. **Symmetric Real Action & Two-Variable Leibniz Chain Rule:**
   - Verified point-by-point reality of $S[\Psi, \Psi^*]$ under $(\cdots)^*$ and verified $\frac{1}{2}(\partial_u + i\partial_v) = \partial_{\Psi^*}$ and $\frac{1}{2}(\partial_u - i\partial_v) = \partial_\Psi$ for $\Psi = u + i v$. **Verdict: exact.**
2. **Literal $\delta_{\Psi^*} S(\Omega_A)$ Variation & $N$-Electron Normalization:**
   - Verified time integration by parts ($+\frac{i}{2} + \frac{i}{2} = +i$) and spatial divergence theorem on $\mathbf{r}_1 \in \Omega_A$ ($k = 1$ boundary term $-\frac{N}{2}\oint_{\partial\Omega_A} dS \sum_{\sigma_1}\int dx_2\cdots dx_N\,(\delta\Psi^*)(\nabla_1\Psi\cdot\mathbf{n}_A)$, $k \ge 2$ vanishing at infinity).
   - Verified real scale variation $\delta\Psi^* = (\varepsilon/2)\Psi^*, \delta\Psi = (\varepsilon/2)\Psi$: imaginary currents $\pm i\mathbf{j}$ cancel via $\Psi^*\nabla_1\Psi + \Psi\nabla_1\Psi^* = \nabla_1(\Psi^*\Psi)$, yielding $\delta_{\mathrm{scale}} L(\Omega_A) = -\frac{\varepsilon}{4}\oint_{\partial\Omega_A}(\nabla\rho\cdot\mathbf{n}_A)\,dS = \varepsilon(K(\Omega_A) - G(\Omega_A))$ under $\int\rho\,dV = N$ (cross-checked analytically on a $1s$ H ball $B_R$: both sides equal $+2 R^2 e^{-2R}$).
   - Verified distinction between vanishing net flux ($\oint_{\partial\Omega_A}\nabla\rho\cdot\mathbf{n}_A\,dS = 0 \implies G = K$) and Bader's local topological condition ($\nabla\rho(\mathbf{r})\cdot\mathbf{n}_A = 0$ on every patch $dS$). **Verdict: exact.**

## 2. Numbers, Citations, & Markup Audit

- **Citations Checked Against `rfwb/spec/`:** Bader (1990) chs. 5 & 8 `[read]`; Bader, *Phys. Rev. B* **49**, 13348 (1994) `[abstract]`; Shahbazian, *Chem. Eur. J.* **24**, 5401 (2018) `[read]`.
- **Findings & Resolution:** Placed explicit $N$ prefactor on Step 1 & Step 2 regional integrals (`-N/2` on surface) to match $\int\rho\,dV = N$; distinguished net vs. local zero-flux in the lede and closing paragraph; updated `Phys. Rev. B 49, 13348 (1994)` tag to `[abstract]`; upgraded MathML bold vectors to Unicode Mathematical Bold (`101` `<math>` blocks strict XML valid).

Banner item added 5 December 2026 at the maintainer's request: section 4's statement that translations, dilations and
other Noether generators explain patchwise ∇ρ·n = 0 (citing the subsystem page) has not been shown; zero flux on every
patch is a condition that defines the atom.

2026-12-05, text corrected after the verdicts above (reviewed the same day, below), section 4: the title and the page description say that the
variation gives a surface term in the net flux of ∇ρ, with G = K where it vanishes; the passage that drew patchwise zero
flux from translations, dilations and other generators is replaced by the statement that zero flux on every patch is a
condition that defines the atom, with links to the boundary-law and subsystem pages. Nothing else on the page derives
the pointwise condition. `review.status` was not changed.

2026-12-05, independent review (reviews/site-suite-2026-12-05.md) of the corrected section 4, title and description: the surface term of the scaling variation is the net flux, L(Ω) = K(Ω) − G(Ω) on solutions, and zero flux on every patch is a condition that defines the atom. Passed; the banner item of 5 December is removed. Not covered: numbers, citations and the other sections.

2026-12-05, text corrected (draft), index card: it says that zero flux gives one value for G(Ω_A) and K(Ω_A) instead
of making the kinetic energy unambiguous (related wording named in reviews/site-banner9-2026-12-05.md). The page
itself is not changed here. Not independently reviewed; `review.status` was not changed.

2026-12-05, further change (draft), introduction: vanishing net flux makes G(Ω_A) = K(Ω_A), in place of making the
atom's kinetic energy well defined. Not independently reviewed; `review.status` was not changed.

Reviewed independently on 2026-12-05 (reviews/site-zeroflux2-2026-12-05.md): passed with the changes named there. The
review covers the sentences this text round changed (the citations in them checked against the research code’s
records, not the primary texts), not the page’s other statements, numbers or citations.

## Realignment (2026-12-11)

Realigned to the 1.11.0 message: the calculation supplies the fields; the action gives balance laws for every region and does not choose the regions; the selector determines the atoms (the selector postulate); the atomic properties, closure and L(Ω) among them, are reported as computed.

- **Page:** `site/articles/qa-zero-flux.html`, sha256 `a8961c5a9a9cf2210a6cd2e9d2b8b5202f96c906c7b6851d8750121ed58e16e1`. Before realignment, at dev-1.11.0 `56981f8`: `06f32e871140a02d2f625599ef454c752ad24e90d3df1aae2ecdf30077c38f9c`.
- **Changed:** The opening question no longer presupposes that the zero-flux condition defines the atom; it asks what the action says about the boundary of an atom in a molecule. The lede is rewritten: the variation gives a surface term, the net flux of ∇ρ, for every region; the action supplies balance laws and does not choose the regions; the selector determines the atoms. Section 3 and the label of Step 2 say region where they said atomic basin or interatomic surface. Section 4's closing paragraph no longer says that zero flux on every patch defines the atom: the variation asks for the net flux only. New section 5, The action does not choose the region, and the callout Where the atoms come from state, in the words of the glossary entries Principle of stationary action, Selector, Determination of the atoms and Atom in a molecule, that zero net flux and the regional value do not single out an atom, that the first-order Dirac matter Lagrangian vanishes on its solutions, that the selector postulate takes J0 = ψ†ψ in the rest frame of the nuclei (ρ in the nonrelativistic limit), that the determination theorem fixes the basins up to a set of zero volume under stated hypotheses (a point nucleus lies outside them), and that L(Ω) is reported as computed. Held back: the statement that the full Dirac–Maxwell action leaves no closed surface around an atom stationary (HANDOFF Part 11, derived but not yet proved); the page says only that no general impossibility theorem is claimed. No page text says that Lean proves the determination theorem; the page says only that it holds under stated hypotheses. Wording: plug and chug, Watch what happens, Hirshfeld boundary and two rhetorical questions removed.
- **Not changed:** Every displayed equation and step of sections 1 to 4, and the references.
- **Author checks:** `python3 tools/build_site.py --preview` reports 0 problems; the source parses as XML. Against the base, the numeric tokens, the MathML blocks, and the `<svg>`, `<script>`, `<style>` and `<table>` blocks were compared: no number, equation or reference changed; the numeric tokens differ only by the section number 5, the pointer to section 4 and the zero in two new expressions; one inline expression removed, ten added. No `wall`, exclamation mark, British spelling, rhetorical question other than the opening, or `QTAIM` for the method remains in the prose.
- **Independent review:** full review done by the Wolfram AI, see the entry below
- **Status:** `review.status` in `site.json` is not changed by this entry.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 3. **Final verdict:** PASS, no blocking finding (round 3). **sha256 of the page the final round read:** `a8961c5a9a9cf2210a6cd2e9d2b8b5202f96c906c7b6851d8750121ed58e16e1`.
- **Reviewer's inputs:** Final round (round 3): the prompt; the page as readable text and as HTML; the page before realignment as readable text and as HTML; the diff, raw and readable; the record before and after the Realignment entry; and 18 shared files: AGENTS.md, the glossary (readable text), the surface naming, the HANDOFF Part 11 notes, the Lean files POSTULATES.md, STANDARD.md, SelectorDetermination.lean, approvals.json, and the readable text of the pages bg-punctured-greens, bo-spine, conventions, essay-simplest-first, iqa-model, qa-q021-boundary-laws, research-lagrangian-ga44, research-lchem-subsystem-horizons (with the review record of iqa-model), and the HTML of essay-simplest-first. Not given to the reviewer: lean/HEADLINES.md; the HTML of the glossary and of the pages bg-punctured-greens, bo-spine, conventions, iqa-model, qa-q021-boundary-laws, research-lagrangian-ga44, research-lchem-subsystem-horizons (the readable texts were given). Earlier rounds read the same files. The outputs of every round are kept with the review package.
- **Round 1** (page sha256 `c8ed85611bcf0e5dd6efd46886e76694adbcb63a095ed696e41a6595f673e185`): PASS.
  1. The sentence that the first-order Dirac matter Lagrangian vanishes on its solutions, so every surface leaves the regional action stationary, has no local hedge that its support in HANDOFF Part 11 is unreviewed (proposed: point to the notes and say if that result holds). Minor. **Disposition:** Rejected as worded: the vanishing follows by multiplying the Dirac equation by the conjugate spinor, and the page cites no private notes. Applied in part: the paragraph now says only that the regional action is zero for every region and does not change when the surface moves, which is the glossary's statement; the shape-derivative sentence that rested on the notes is removed.
  2. The citation Bader, Phys. Rev. B 49, 13348 (1994) [abstract] could not be verified by the reviewer. Minor. **Disposition:** No page change: the reviewer cannot open external records, the reference is not changed by the realignment, and it is listed below as not checked.
  3. The reference Sh. Shahbazian should read S. Shahbazian. Minor. **Disposition:** Rejected: the realignment changes no reference, the form is the page's own, and the reviewer gave no source for another form.
- **Round 2** (page sha256 `b888d28b7bc2ee901422e69cf7f7b9832cacdc19bb44e42ac6d2515c9a878791`): PASS.
  1. The Dirac matter Lagrangian sentence has no pointer to the formal statement regional_value_zero_of_vanishing. Minor. **Disposition:** Rejected as worded: a proof-assistant identifier is a code, and only approved headline statements may be cited as proved on the site (lean/STANDARD.md). Applied in part: a closing sentence of section 5 points to the glossary entries Principle of stationary action and Determination of the atoms.
  2. The added-constant sentence has no pointer to exists_const_regional_value. Minor. **Disposition:** Rejected as worded for the same reason; covered by the same glossary pointer.
  3. The sentence on the full Dirac–Maxwell action should say that its support in HANDOFF Part 11 is unreviewed. Minor. **Disposition:** Rejected: pages link to no private notes; the sentence already says the question is not settled here and that no general impossibility theorem is claimed.
- **Round 3** (page sha256 `a8961c5a9a9cf2210a6cd2e9d2b8b5202f96c906c7b6851d8750121ed58e16e1`): PASS.
  1. The callout label Where the atoms come from is informal; proposed The selector postulate and the origin of the atoms. Minor. **Disposition:** Rejected: the label is a plain statement of the content, not a clever heading.
  2. The lede should say Atoms are determined by the selector postulate: a scalar field of the state ... Minor. **Disposition:** Rejected: it conflates the selector, which is the field, with the selector postulate, which is the statement that fixes the field. The lede names the selector; the callout states the postulate.
- **Not checked by the reviewer:** The reviewer reads only the text inlined into its prompt. It cannot open links or run commands, so it did not run the Lean proofs, the C library or any script, and it did not open the cited publications; it checks numbers only against data in the package, and the package holds no wavefunction or run data. Citations were taken as the page states them.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items.** It is the recheck that had been put off to a later date; the maintainer decided that no review waits for another reviewer. The prompt is the page's full-review prompt reduced to the flagged items, with the proof-status rule added; the earlier record and its dispositions were not given to the reviewer.
  - **Flagged items:** (1) the lede (the action supplies balance laws for every region and does not choose the regions; the atoms come from the selector); (2) the closing paragraph of section 4 (the surface term is the net flux alone); (3) section 5, first paragraph (zero net flux does not single out an atom); (4) section 5, second paragraph (the added constant, its limits, and the other generators); (5) section 5, third paragraph (the first-order Dirac matter Lagrangian; the full Dirac–Maxwell action not settled); (6) the callout Where the atoms come from (the selector postulate, the determination theorem with its hypotheses, L(Ω_A) as computed).
  - **Read** (page sha256 `a8961c5a9a9cf2210a6cd2e9d2b8b5202f96c906c7b6851d8750121ed58e16e1`): PASS. Items: items 1 to 6 confirmed.
    Read: the prompt, the page as HTML and as readable text, the diff (readable), HANDOFF-part11.md; and 9 shared files (AGENTS.md, glossary.rendered.txt, lean/POSTULATES.md, lean/STANDARD.md, lean/SelectorDetermination.lean, lean/approvals.json, lean/headlines-19-64-plain-words.md, lean/headlines-19-64.json, surface-naming.txt).
    No findings.
  - **Final:** PASS on the page with sha256 `a8961c5a9a9cf2210a6cd2e9d2b8b5202f96c906c7b6851d8750121ed58e16e1`. The page was not changed by the second read.
  - **Proof status:** No sentence of the page says that a statement is proved in Lean (a search for proved, proof and Lean finds none). The Lean statements behind section 5 have since been approved or are being recorded. In the register of the main checkout (lean/approvals.json, read on 2026-12-11; this branch does not carry it yet) the determination theorem (j0_selector_atom_determined, ae_unique) and the added-constant statement (exists_const_regional_value) are approved headlines of 2026-12-11; the periodic-line examples, the vanishing of the first-order Dirac matter Lagrangian and the regional value of a vanishing density are among headlines 19 to 64, being recorded (build/research/headlines-19-64.json of the main checkout). The page still says only that the determination theorem holds under stated hypotheses and adds no Lean claim. The reason given in round 2 of the full review for not citing a Lean identifier on the page remains that a code does not stand alone; the other reason, that the statements were not approved, no longer holds.
  - **Not checked by the reviewer:** it cannot open links or run commands, so it did not run the Lean proofs or any script; the derivations were re-derived by reading only.
- **Status:** `review.status` in `site.json` is not changed by this entry.
