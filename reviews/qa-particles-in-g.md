# Independent Review: `qa-particles-in-g` ("How are quantum particles represented in G — and does QTAIM really only begin at H₂⁺?")

- **Page:** `site/articles/qa-particles-in-g.html` (`slug: qa-particles-in-g`, section: `questions`)
- **Independent Reviewer:** `4fd520b7-72fb-47ba-9d71-92fbe1cfa2dc` (`Editorial Articles Independent Reviewer`)
- **Verdict:** **in review** (the prior Pass 2 verdict predates the 2026-12-07 source correction; the revised claim set has not been independently revalidated)

## 1. Physics, Algebra, & Remediations Verified
1. **Eight-Rung Particle Ladder in $G$:** Verified CODATA masses, magnetic moments, spin-statistics $\mathbb{Z}_2$ grade parity ($e^-, p^+, n^0, t^+$ odd Witt fermions in $G_{M_F,M_F,0}$ vs $d^+$ even Weyl boson in $W_{M_B,M_B}$), traceless Grade-2 Witt nuclear electric quadrupole $B_{Q^{(d)}}\in G_{3,3,0}^+$ vs $B_{Q^{(t)}} = 0$, $\mu_{\text{red}}$ reduced-mass Kato cusps, and $\mathrm{H}_2^+$ origin-covariant dipoles $D_{A,B} = \mathbf{d}_{\text{raw}}(\Omega_{A,B}) + 0.5\,e_o$.
2. **4D Spacetime & Non-BO Technicalities:** Verified Lorentz-congruence invariance of $(4,\sigma)$ for Lorentz-scalar densities $\Phi(x)\in\{\rho_0(x)=|J(x)|,\; \Gamma_e(x)=u_{\text{CM}}\cdot J(x)\}$ (`u_CM = gamma_0` rest-frame slicing), Bär–Strohmaier (2001) single-slice support vs Hegerfeldt (1974) multi-slice tails at $\lambda_{C,e} = 1/c$, non-BO $\mathbf{P}_{\text{tot}}\wedge e_\infty$ center-of-mass translation factoring, and $F = c I_4 \mathbf{B}$.
3. **References, XML, & Site Guardrails:** Added `<section class="refs" id="refs">` with `[read]`/`[record]` provenance tags; all 209 `<math>` blocks and 13 internal links pass with `0` XML, W3C MathML Core, or guardrail errors.

2026-12-04, typographic change only: the geometric algebra is now written 𝒢 (U+1D4A2) to distinguish it from the kinetic energy G; no mathematics, numbers, citations or verdicts changed.


## 2026-12-07 audit correction (source correction; not a pass)

The article now labels the 4D critical-event, diamagnetic-ring, subnuclear-saddle, and automatic Compton-horizon material as uncomputed or proposed; the deuteron/triton saddle claim is withdrawn. This source correction does not independently validate the remaining theory; the page remains in review.

## Realignment (2026-12-11)

Realigned to the 1.11.0 message: the calculation supplies the fields; the action gives balance laws for every region and does not choose the regions; the selector determines the atoms (the selector postulate); the atomic properties, closure and L(Ω) among them, are reported as computed.

- **Page:** `site/articles/qa-particles-in-g.html`, sha256 `5159af2bf9d77e6c840acc8de6cc815ecaae199c492531d67761b2074cbb50ce`. Before realignment, at dev-1.11.0 `56981f8`: `c62ddcf86df0776fa7d4882e58797ab126729788cb27d65381a4f8508044caa3`.
- **Changed:** The opening question no longer asks whether QTAIM really only begins at H₂⁺; it asks at which system AIM begins. The lede says that the atoms are the basins of the gradient flow of the electron density, the nonrelativistic case of the selector. Section 2, Rung 6: the sentence that Schwinger's regional variation gives G = K = T globally without selecting a finite dividing surface is replaced by the statement that the net flux of ∇ρ through a distant sphere vanishes, so the surface term is zero and G = K = T, and that the gradient flow has one basin, so no finite interatomic surface exists. Headings of sections 2 and 3 are statements. Light up, Notice, exact same and genuine removed; the essay link names its subject; the footer label names the new subject of the zero-flux page; AIM for QTAIM.
- **Not changed:** The ladder table, every symbol, equation and number, and the references.
- **Author checks:** `python3 tools/build_site.py --preview` reports 0 problems; the source parses as XML. Against the base, the numeric tokens, the MathML blocks, and the `<svg>`, `<script>`, `<style>` and `<table>` blocks were compared: no number, equation or reference changed; two inline expressions added; one table header changed (QTAIM to AIM). No `wall`, exclamation mark, British spelling, rhetorical question other than the opening, or `QTAIM` for the method remains in the prose.
- **Independent review:** full review done by the Wolfram AI, see the entry below. The page is in review in site.json and stays there.
- **Status:** `review.status` in `site.json` is not changed by this entry.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 2. **Final verdict:** PASS, no blocking finding (round 2). **sha256 of the page the final round read:** `5159af2bf9d77e6c840acc8de6cc815ecaae199c492531d67761b2074cbb50ce`.
- **Reviewer's inputs:** Final round (round 2): the prompt; the page as readable text and as HTML; the page before realignment as readable text and as HTML; the diff, raw and readable; the record before and after the Realignment entry; and 11 shared files: AGENTS.md, the glossary (readable text), the surface naming, the HANDOFF Part 11 notes, the Lean files POSTULATES.md, STANDARD.md, SelectorDetermination.lean, and the readable text of the pages bg-punctured-greens, conventions, iqa-model, research-lagrangian-ga44. Earlier rounds read the same files. The outputs of every round are kept with the review package.
- **Round 1** (page sha256 `6ec6d4c2e219dc91e3fbab83873e7231028253f7eee297f512e8f30d7aa5a663`): PASS.
  1. The abbreviation MTH in the ladder table (Even MTH spinor) is not defined on the page. Minor. **Disposition:** Rejected: the abbreviation is the project's own and is not changed by the realignment; the proposed expansion is a guess and no expansion is given in the package. Left for the glossary, where every term outside McQuarrie and Bader belongs.
  2. The lede should write the selector postulate and the electron number density J0. Minor. **Disposition:** Rejected: it conflates the selector, which is the field, with the selector postulate, which fixes the field; the lede names the selector and the nonrelativistic case, and links to the glossary entry.
  3. The word later in The later 4D spacetime and non-Born–Oppenheimer sections is ambiguous. Minor. **Disposition:** Applied: the sentence now says the sections below.
- **Round 2** (page sha256 `5159af2bf9d77e6c840acc8de6cc815ecaae199c492531d67761b2074cbb50ce`): PASS.
  1. The lede should write the selector postulate (repeat of round 1). Minor. **Disposition:** Rejected for the reason given in round 1.
  2. The table entry Kato cusp −2μ_red at r = 0 should be written as the differential relation. Minor. **Disposition:** Rejected: the entry is unchanged by the realignment and is the usual shorthand for the cusp condition.
  3. The statement λ_C,e = 1/c should name the units. Minor. **Disposition:** Rejected: unchanged by the realignment; the site works in atomic units throughout.
  4. The inertia (4, σ) = (4, n+ − n−) is nonstandard. Minor. **Disposition:** Rejected: unchanged by the realignment; (rank, signature) is the form of the critical-point labels, as in the glossary entry Critical point, rank and signature.
  5. The conformal dipole shift, the bond-critical-point Witt Hessian and the regular-field IQA term of the Rung 7 row are not defined on the page. Minor. **Disposition:** Rejected: the row is unchanged by the realignment; the Witt-dyadic map and the dipole shift are described on the page research-lagrangian-ga44, which this page links.
- **Not checked by the reviewer:** The reviewer reads only the text inlined into its prompt. It cannot open links or run commands, so it did not run the Lean proofs, the C library or any script, and it did not open the cited publications; it checks numbers only against data in the package, and the package holds no wavefunction or run data. Citations were taken as the page states them. The ladder table (masses, g-factors, magnetic moments and the statements about quadrupoles) was read, not recomputed.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items.** It is the recheck that had been put off to a later date; the maintainer decided that no review waits for another reviewer. The prompt is the page's full-review prompt reduced to the flagged items, with the proof-status rule added; the earlier record and its dispositions were not given to the reviewer.
  - **Flagged items:** (1) the lede (the atoms as basins of the gradient flow of the electron density, the nonrelativistic case of the selector); (2) section 2, Rung 6 (the net flux through a distant sphere vanishes; G = K = T; one basin, no finite interatomic surface); (3) section 2, Rung 7, and the first sentence of section 3 (the first interatomic surface at H₂⁺).
  - **Read** (page sha256 `5159af2bf9d77e6c840acc8de6cc815ecaae199c492531d67761b2074cbb50ce`): PASS. Items: items 1 to 3 confirmed.
    Read: the prompt, the page as HTML and as readable text, the diff (readable); and 9 shared files (AGENTS.md, glossary.rendered.txt, lean/POSTULATES.md, lean/STANDARD.md, lean/SelectorDetermination.lean, lean/approvals.json, lean/headlines-19-64-plain-words.md, lean/headlines-19-64.json, surface-naming.txt).
    No findings.
  - **Final:** PASS on the page with sha256 `5159af2bf9d77e6c840acc8de6cc815ecaae199c492531d67761b2074cbb50ce`. The page was not changed by the second read.
  - **Proof status:** No sentence of the page says that a statement is proved in Lean (a search for proved, proof and Lean finds none), and the flagged items make no Lean claim.
  - **Not checked by the reviewer:** it cannot open links or run commands, so it did not run the Lean proofs or any script; the derivations were re-derived by reading only.
- **Status:** `review.status` in `site.json` is not changed by this entry.
