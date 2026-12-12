# Independent Review: `essay-outside-lchem` ("What lies outside the chemical Lagrangian — and the path back")

- **Page:** `site/articles/essay-outside-lchem.html` (`slug: essay-outside-lchem`)
- **Reviewed `rfwb` Commit:** `e9c8528` (`spec/chemical-lagrangian.md`, `spec/marginalized-phenomena.md`, `spec/action-principle.md`)
- **Verdict:** **passed**

## 1. Physical Scope & Numerical Scales Audited

1. **Inside $\mathcal{L}_{\mathrm{chem}}$:**
   - Verified positive-energy no-pair projected Dirac electrons ($\Lambda_+\psi = \psi$), species quantum nuclei ($Z_s, M_s, I_s, n_s$, magnetic dipole $\boldsymbol{\mu}_s$ for $I_s \ge 1/2$, electric quadrupole $\mathbf{Q}_s$ for $I_s \ge 1$), and Maxwell field $(\mathbf{E}^2 - \mathbf{B}^2)/(8\pi)$ including $O(1/c^2)$ Breit and Pauli–Fierz cavity QED regimes. **Verdict: exact.**
2. **Phenomena Outside $\mathcal{L}_{\mathrm{chem}}$ & Numerical Constants:**
   - Verified CODATA 2018 scales: pair-creation threshold $2 m_e c^2 = 2/\alpha^2 = 37\,557.73\text{ Ha} \approx 3.76 \times 10^4\text{ Ha}$; Lamb shift $O((\alpha/\pi)(Z\alpha)^4 m_e c^2)$; nuclear excitation scale $\mathrm{keV}\text{–}\mathrm{MeV}$; parity-violation shifts $10^{-19}\text{–}10^{-14}\text{ Ha}$ via $\hat{H}_{\mathrm{PV}} \propto G_F Q_W \gamma^5 n_A(\mathbf{r})$; gravitational-to-Coulomb ratios $G m_p^2 / e^2 \approx 8.1 \times 10^{-37}$ and $G m_e m_p / e^2 \approx 4.4 \times 10^{-40}$. **Verdict: exact.**

## 2. Citations & Markup Audit

- **Citations Checked Against `rfwb/spec/`:** Dirac, *Proc. R. Soc. London A* **123**, 714 (1929) `[record]`; Dyall & Fægri (2007) `[read]`; Sucher, *Phys. Rev. A* **22**, 348 (1980) `[record]`; Visscher & Dyall, *At. Data Nucl. Data Tables* **67**, 207 (1997) `[record]`; Yerokhin & Shabaev, *J. Phys. Chem. Ref. Data* **44**, 033103 (2015) `[read]`; Quack, Seyfang & Wichmann, *Chem. Sci.* **13**, 10598 (2022) `[abstract]`.
- **Findings & Resolution:** Corrected $2 m_e c^2$ rounding (`3.75 × 10^4` $\to$ `3.76 × 10^4 Ha`); updated Lamb shift prefactor, Mössbauer hyperfine vs. isomer shift wording, parity-violation upper range, and CODATA gravitational ratios; corrected `Visscher & Dyall (1997)` tag to `[record]` and added `marginalized-phenomena.md` primary sources; framed `<h1>` and lede as neutral questions; upgraded MathML bold vectors to Unicode Mathematical Bold (`30` `<math>` blocks strict XML valid).

## Realignment (2026-12-11)

The 1.11.0 realignment tells every page of the site in the same four steps: the calculation supplies the fields; the action gives balance laws that hold for every region and does not choose the regions; the selector postulate (the electron number density J0 in the rest frame of the nuclei) fixes the atoms; the atomic properties, closure and L(Omega) among them, are reported as computed. This section records what changed on this page after the verdict above. That verdict applies to the earlier text.

- **Changes:** One paragraph at the start of section 1 says that the action of the second of the four steps is built from the chemical Lagrangian density, that the calculation supplies the fields of its sectors, and that the selector postulate, not the action, fixes the atoms; the first use of "selector postulate" links to the glossary.
- Nothing else changed. The page had no QTAIM, British spelling or body question to correct.
- **sha256:** before this realignment `a66f6fb7c5c1b7d77131e210d13fe3f0ac7d9dc2394b3b3ff65d4474e083f74f`; after `2873eac0cac0dc46ae17c2a2d16fcf5181e1ca76ff4ab08c8ea4d82ed2a45b03`.
- Self-checks before submission: the preview build reports 0 problems; no pinned drawing was edited; American spelling (an en_US and en_GB dictionary comparison and a stem search); no "wall"; no quotation; no numeric token differs between the old and the new text.
- Full review: see the next section. The page's status is left for the merge.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Reviewer:** the Wolfram AI (`LLMSynthesize` with model gpt-5-mini through Wolfram AI Access), a model of a different family from the page's author. It reads the inlined text of the package (the new page, the diff, the old page, the earlier record, the register, the Lean statements, the glossary and a guard report of mechanical checks), and its output is not infallible: each finding was judged and is listed below with its disposition.
- **Rounds:** 2. **Final verdict:** PASS (no blocking finding). **sha256 of the page the final round read:** `2873eac0cac0dc46ae17c2a2d16fcf5181e1ca76ff4ab08c8ea4d82ed2a45b03`.
- **Findings and dispositions:**
  - Round 1, finding 1 (BLOCKING): "the chemical Lagrangian density is the action of the second step" equated the density with the action, against the site's notation (the density is calligraphic, the action is its integral). **Applied.** The sentence now reads "the action of the second step is built from the chemical Lagrangian density".
  - Round 1, finding 2 (NOTE): optional rewrite of the sentence on the calculation, the action and the selector postulate for parallel structure. **Rejected.** The sentence is already parallel; the proposal's added "Lagrangian density and its action" repeats the point of finding 1.
  - Round 1, finding 3 (NOTE): "the sectors below" could read "the sectors listed below". **Rejected.** A matter of taste; no gain in clarity.
  - Round 1, finding 4 (NOTE): the six references are unchanged and appear correct (high to moderate confidence). **No change.** No error found.
  - Round 1, finding 5 (NOTE): no numeric token differs. **No change.** Agrees with the mechanical comparison.
  - Round 1, finding 6 (NOTE): the paragraph fits the four-step message and does not say that the action defines the atoms. **No change.** Confirms the wording.
  - Round 2, finding 1 (NOTE): "the second step" relies on the reader knowing the four steps from the linked page; it offered a rewrite. **Rejected.** The sentence names the four steps and the page that tells them, and that page links here.
  - Round 2, finding 2 (NOTE): append "under the stated regularity and coverage hypotheses" to the statement that the selector postulate fixes the atoms. **Rejected.** The selector postulate says which partition is called the atoms; the hypotheses belong to the determination theorem, which the sentence does not invoke.
  - Round 2, finding 3 (NOTE): the references are appropriate as given. **No change.** Confirmed.
  - Round 2, finding 4 (NOTE): nothing else differs from the old page; no numeric token differs. **No change.** Confirmed.
- **What the reviewer could not check:** it cannot open links or run commands, so it did not follow links, build the page, open the drawings (elided in its package) or run the Lean proofs (it saw statement excerpts); it checks numbers only against the data in the package, which holds the page's own text and no archived calculations. The guard report supplied the mechanical checks (XML, build, links, spelling, joined words).

## Addendum (2026-12-12): sections 3 to 9, the Standard Model

Sections 3 to 9 were added to this page (the same atom-selecting principle applied to the Standard Model sectors). They were read by the Wolfram AI (gpt-5.4) in four rounds. Every round returned CHANGES REQUIRED. Real findings were applied each round: the gauge-singlet and population wording (global baryon and lepton number noted, electron population stated through the chemical effective theory), the definite-chirality hypothesis for the vanishing scalar and pseudoscalar densities, the written-out symmetrized first-order action, the bag-model qualification of confinement, the local-total-derivative wording of the topological term, softened additivity for the parity-violating energy, the Klein-Gordon stationary-state hypotheses, and the names-not-codes rule. One finding was answered and not applied (the reviewer's statement that the pseudoscalar density need not vanish for a chiral state; for gamma5 psi = s psi it does, and the page now gives the identity). The last round had wording findings only, all applied after it.

The reviewer therefore did not return a clean PASS. The maintainer decided on 2026-12-12 to publish the merged page. The new sections rest on a derivation supplied by an outside assistant (`concordance/lsm-regional-action.md`, unreviewed); the field-theory statements are argued and only the inner-product-space identities, the parity-violation boundary term and the chiral density result are checked in Lean. A reading by a human or a second independent reviewer is still wanted.
