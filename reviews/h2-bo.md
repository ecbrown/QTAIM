# Independent Review: `h2-bo` ("H₂ and HD within Born–Oppenheimer, in Full-CI Exponential-Type Orbitals")

- **Page:** `tools/research/web/h2-bo.html` (`slug: h2-bo`)
- **Computation & Scene:** `tools/research/h2_bo_eto.py` (`f13da47`), `tools/research/_bo_eto_iqa_fast.c`, `build/papers/h2-bo-eto-2026-12-02/scene-h2-bo.json`
- **Independent Audit:** Subagent `84f4dbb8-4b1a-4eb7-a540-2ee23886491b` line-by-line Full-CI physics, 2-RDM, C17 6D vs 3D Green's theorem, sinc-DVR, notation, XML, and UI audit (`7/7` gates passed, `agreement-h2-bo.json` passed)
- **Verdict:** **passed**

## 1. Physics, Full-CI Basis, 2-RDM Sharing, & Benchmark Audit

1. **Constant-Rank `361`-Configuration Singlet Full CI in Prolate-Spheroidal ETOs (`0` RHF, `0` GTOs):**
   - Verified inversion-adapted $^1\Sigma_g^+$ prolate-spheroidal ETO manifolds ($\sigma, \pi_\pm, \delta_\pm, \phi_\pm, \gamma_\pm$; `min_overlap_sv_ratio = 4.50e-11`, `0` dropped primitives) across `131` geometries $R \in [0.60, 7.00]\text{ bohr}$ at $\Delta R = 0.05\text{ bohr}$ spacing plus variational equilibrium $R_e = 1.401334\text{ bohr}$ ($E_{\mathrm{BO}}(R_e) = -1.17422092\text{ Ha}$) and bond-critical-point Laplacian sign crossing $R^* = 3.389252\text{ bohr}$ ($\nabla^2\rho_b = 0$).
   - Verified `G1_pachucki_2010_variational_fci_benchmark`: strictly variational above all 13 Pachucki (2010, `arXiv:1007.0322` Table IV) benchmarks ($\max_R |E_{\mathrm{BO}} - E_{\mathrm{Pachucki}}| = 3.43\times 10^{-4}\text{ Ha}$, $2.07\times 10^{-6}\text{ Ha}$ at $R = 6.00\text{ bohr}$).
   - Verified `G2_kato_nuclear_cusps_both_protons` and `G3_zero_flux_population_and_kinetic_hermiticity`: Kato spherical cusp slopes within $6.37\times 10^{-3}$ of $-2$ on both nuclei, raw $|N_A + N_B - 2| \le 4.70\times 10^{-10}$, and $|L(\Omega_A)| = |K - G| \le 4.71\times 10^{-10}\text{ Ha}$.
2. **Local 3D Punctured-Maxwell IQA, Bader Virial, & Independent C17 6D Bridge:**
   - Remediated Reviewer `84f4dbb8` Finding #1: replaced algebraic subtraction `W0_vec - s0_vec` with genuinely independent C17 `rfwb_toroidal_cross` + `rfwb_toroidal_self_paneled` 6D pair integrals (`G5_local_3d_iqa_and_greens_theorem_closure`), confirming $|V_{\mathrm{IQA}}(\Omega_A) - (V_{\mathrm{pair}}(\Omega_A) - \Delta V_{\mathrm{surf}}(\Omega_A))| \le 3.96\times 10^{-5}\text{ Ha}$ with $\Delta V_{\mathrm{surf}} = 0.0$ across all 131 geometries.
   - Verified `G4_bader_virial_theorem_and_lowdin_scaling`: $|(E_{\mathrm{vir}}^A + E_{\mathrm{vir}}^B) - E_{\mathrm{BO}}(R_e)| = 7.79\times 10^{-8}\text{ Ha}$ at $R_e$, $|(E_{\mathrm{vir}}^A - E_{\mathrm{IQA}}^A) - \tfrac{1}{2} R\,dE_{\mathrm{BO}}/dR| \le 2.10\times 10^{-5}\text{ Ha}$, and $|dE_{\mathrm{BO}}/dR_{\mathrm{vir}} - dE_{\mathrm{BO}}/dR_{\mathrm{fd}}| \le 2.65\times 10^{-7}\text{ Ha/bohr}$.
3. **2-RDM Pair Probabilities & Sinc-DVR Isotopologues (`H₂`, `HD`, `D₂`):**
   - Verified `G6_2rdm_pair_probabilities_and_homolytic_dissociation`: $|P_0 + P_1 + P_2 - 1| \le 6.01\times 10^{-13}$, $|\lambda(A) + \lambda(B) + \delta(A,B) - 2| \le 3.61\times 10^{-12}$, $\delta(A,B) = 0.84975$ at $R_e$, and smooth homolytic dissociation $P_1(7.00) = 0.99524 \to 1$, $\delta(7.00) = 0.00952 \to 0$.
   - Verified `G7_rovibrational_isotopologues_H2_HD_D2`: Colbert–Miller sinc-DVR gives $D_{0,\mathrm{BO}}(\mathrm{H_2}) = 36057.54\,\mathrm{cm}^{-1}$ vs Pachucki & Komasa (2009, `arXiv:0811.4355` Table II) $36112.59\,\mathrm{cm}^{-1}$ ($55.05\,\mathrm{cm}^{-1}$ variational offset), $D_{0,\mathrm{BO}}(\mathrm{HD}) = 36346.76\,\mathrm{cm}^{-1}$, and $D_{0,\mathrm{BO}}(\mathrm{D_2}) = 36690.84\,\mathrm{cm}^{-1}$.

## 2. Notation, Citations, Markup, & UI Remediations

- **Legendre Transform & Explicit Both-Conjugate Integration by Parts:** Remediated Reviewer Finding #2 in `h2-bo.html:109-145` by writing out $\Pi = \tfrac{i}{2}\Psi^*$, $\Pi^* = -\tfrac{i}{2}\Psi$, $H_{\mathrm{BO}} = \int d^3\mathbf{r}_1 d^3\mathbf{r}_2\,(\Pi\partial_t\Psi + \Pi^*\partial_t\Psi^*) - L_{\mathrm{BO}}$, $-\Psi^*\hat{V}_{\mathrm{BO}}\Psi$ inside $L_{\mathrm{BO}}$, and explicit $(u, dv, du, v)$ and $\nabla_k\cdot\mathbf{u}$ expressions for both $\delta\Psi^*$ and $\delta\Psi$.
- **Terminology, Citations, XML, & Isotopologue UI:** Verified `0` occurrences of `Oviedo`/`Pendás`/`Blanco`/`Proper IQA`/`QTAIM IQA` or banned tokens, downstairs `BO` throughout, `87/87` valid `<math>` XML blocks, aligned static default `rIdx = 17` (`R = 1.4013 bohr (R_e)`), dynamic `H`/`D` SVG nuclear relabelling in `#classic2d` and `#graph2d`, and clean `f13da47` provenance (`0` `-dirty`).

Banner item added 5 December 2026 at the maintainer's request: section 1's statement that the variation of Ψ* and Ψ
identifies the midplane zero-flux surface has not been shown; the midplane has zero flux by mirror symmetry, and zero
flux on every patch is a condition that defines the atom.

Reviewed independently on 2026-12-05 (reviews/site-banner8-2026-12-05.md): passed. The review covers the banner item
of that date, not the page's other statements, numbers or citations.

2026-12-05, text corrected (draft) in the research source (rfwb d80b14d, branch work/zero-flux-wording): section 1
says that the surface term of an amplitude variation is a net flux, that zero flux on every patch is the condition
that defines the atom, and that the midplane satisfies it by mirror symmetry. The banner item goes, and this change is
to be published only together with that source. Not independently reviewed; `review.status` was not changed.

2026-12-05, further change (draft) in the research source (rfwb fd8a707): the surface-term sentence is limited to a
uniform change of amplitude and a constant factor (the factor is stated on the spacetime-algebra page). Publish with
that source. Not independently reviewed.

Reviewed independently on 2026-12-05 (reviews/site-zeroflux2-2026-12-05.md): passed with the changes named there. The
review covers the sentences this text round changed (the citations in them checked against the research code’s
records, not the primary texts), not the page’s other statements, numbers or citations.

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0 (the calculation; the action and its balance laws; the selector and the atoms; the atomic properties). Content or framing changed: Section 1 no longer says that zero flux "is the condition that defines Bader's atom" and that Schwinger's principle "then holds for atoms so defined". It now says that zero flux holds on the boundary of every basin of ρ, that Bader's atom is such a basin (ρ the nonrelativistic limit of the selector J⁰ = ψ†ψ), that the midplane is the basin boundary by mirror symmetry, that the principle gives balance laws for every region and does not choose the regions, and that for an atom the net flux of ∇ρ vanishes. After the first full review (below) the long sentence on zero flux and the basin was split in two (twice: at the comma before "and Bader's atom", and into the two sentences on ρ), "and there T = G = K" became "so for each atom T = G = K", and "holds for the atom alone" became "holds for the atom as it does for the whole system". After the second read (below) three more wordings were corrected, as on h2p-bo: "for this Lagrangian and up to a constant factor"; "holds at every smooth point of the boundary of every basin of ρ"; and "the net flux of ∇ρ vanishes, so the surface term vanishes and the principle holds …".

- Edits: 10 entries in the page's `edits` list in `site.json` (0 earlier, 10 new), applied to `tools/research/web/h2-bo.html` of the research code (rfwb 5b9c3c4; source sha256 `1e7efe08a726662e693621d6bb47a6d5a7c484987665ea61f692c0eb4a3419bb`).
- Edits-list sha256 (compact JSON, UTF-8): `270a51bfc4b8c1123a00ead42f957210bac316f649c6e290e40dd744cf736273`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: full review by the Wolfram AI, and a second read of the flagged mathematical statements, (below). The page status is unchanged.

### Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

Rounds: 3. Final verdict: PASS (round 3), no blocking finding; DATA: all data available. The final round read `PAGE-new-built.html` (the page as built from the research source with the edits above), sha256 `2b4ce4d9e6230af9f338beecec1a3201bb34a8e256c6f35162f329fdae917510`, and `PAGE-TEXT-new.txt` (its visible text after the scripts ran), sha256 `30344dad00d9e60091ea5a947b1720de7cd8370debfb77526a38e5ce44d7b645`. All three rounds passed. Round 1 read the page as first realigned (html sha256 8e42ab63b25b30933f68ba5c87b3ddace0cb10bec9cf92a771885f87aa8bee8a, text sha256 e612d31311c1945792ae02b8476c21dd60ee46c5e988fbe032dd748dcba51dc1). Round 2 read it after two edits (html sha256 a9f0da8837bb194504f2f4897146c2aaf671ee1044d6cb2a93b3e03cd7ef1c82, text sha256 5bc5996a1bc993b4b0e66b292e677244198ed77c3aa2384de91586bde428f537), and round 3 after two more, with EDITS-AFTER-REVIEW.txt listing the four edits made after round 1 (the hashes above). The package inlined the page, the diffs, the data digest (the full scene file is too large to inline), the number map (the numbers of four or more significant digits match a scene value, except a few arXiv numbers and two derived sums), the glossary, the postulates and the project's derivation notes. The page was edited after this round, as the second read below describes; the second read gives the sha256 of the page as committed.

Findings and dispositions:
1. Round 1, minor: "For a uniform change of amplitude the surface term of a region is, up to a constant factor, the net flux of ∇ρ" leaves the factor and the hypothesis unstated. Rejected: the sentence is the page's own and unchanged; the replacement would add a constant (−ħ²/4m), which the realignment may not add.
2. Round 1, minor: the realigned sentence on zero flux and the basin is long. Applied: it was split in two, at the end of the definition of a basin (the rule: short declarative sentences).
3. Round 1, minor: "the principle holds for the atom alone" can be read as "only atoms". Applied: "the principle holds for the atom as it does for the whole system" (Bader's own statement that one variational principle serves for the whole system and for an atom).
4. Round 2, minor: "up to a constant factor", as in round 1. Rejected.
5. Round 2, minor: the sentence "Bader's atom is such a basin: ρ is the nonrelativistic limit of … J⁰ = ψ†ψ, which the selector postulate takes in the rest frame of the nuclei" bundles three ideas. Applied in part: it was split at the colon ("Bader's atom is such a basin. The field ρ is the nonrelativistic limit of …").
6. Round 2, minor: "the principle holds for the atom as it does for the whole system" could be read as singling out atoms. Rejected: the clause before it says that the principle gives balance laws for every region and does not choose them; the clause after the semicolon says what follows for an atom. The reviewer called the wording acceptable.
7. Round 2, minor: "and there T(Ω_A) = G(Ω_A) = K(Ω_A)" could be read as a general prescription and omits its condition. Applied: "Here the midplane z = R/2 is the basin boundary by mirror symmetry, so for each atom T(Ω_A) = G(Ω_A) = K(Ω_A)."
8. Round 2, minor: name the register entry (E9) beside the selector postulate, and cite the regularity hypotheses (F1–F6). Rejected: names, not codes; the register is a project file, not a page.
9. Round 2, minor: the typesetting of the displayed Lagrangian and Hamiltonian lacks spacing. Rejected: an artifact of flattening the display into text; the displays are the page's own and unchanged.
10. Round 2, minor: a local pointer to the provenance of the rovibrational numbers. Rejected: it would add a reference. The numbers match the scene data.
11. Round 3, minor: "up to a constant factor"; "net flux of ∇ρ vanishes" is ambiguous between a pointwise and an integral condition; name Schwinger's form of the action principle and its balance laws. Rejected: the first is unchanged text, the second is stated with its cause ("whose boundary has zero flux"), and the third would add an item list to a sentence that is complete.
12. Round 3, minor: "The field ρ is the nonrelativistic limit of the electron number density J⁰ = ψ†ψ, which the selector postulate takes in the rest frame of the nuclei" could be read as saying that the postulate takes ρ. Rejected: the clause follows J⁰ = ψ†ψ and attaches to it. If the maintainer wants it beyond doubt, the order can be reversed: "The selector postulate takes J⁰ = ψ†ψ in the rest frame of the nuclei; ρ is its nonrelativistic limit." (The same sentence stands in the two other Born–Oppenheimer pages.)
13. Round 3, minor: "revolved Bader density envelopes" in a figure caption should use the preferred surface terms. Rejected: the envelopes are surfaces of constant density, not an atomic boundary, and the caption is unchanged.

What the reviewer could not check: The full scene file (131 rows beyond the default row and the gates in the digest); the cited works (Bader and Beddall 1972, Bader 1990, Schwinger 1951, Kato 1957, Löwdin and Shull, Pachucki 2010 and Pachucki and Komasa 2009), which the reviewer cannot look up; and the running page. It re-derived the Lagrangian and Hamiltonian displays, the integrations by parts and the chain zero flux → L(Ω) = 0 → K = G = T, and matched E_BO, the cusp slopes, the bond-point position, E_IQA, the pair sharing values and D0 to the data.

### Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items

Flagged items: The paragraph that ends section 1 changed mathematical statements in words: zero flux holds on the boundary of every basin of ρ (it no longer says that zero flux defines Bader's atom); the midplane is the basin boundary by mirror symmetry, so for each atom T = G = K; the net flux of ∇ρ vanishes for an atom; and the principle gives balance laws for every region without choosing the regions. No equation was added. Please recheck these statements against the determination theorem.

Reads: 2. Final verdict: PASS (second run); the first run gave FAIL on two blocking findings. The final read inlined `PAGE-TEXT-new.txt`, the visible text of the page as committed, sha256 `75df4b1e3a08dd7acaf9d363d9ba89ab02830e09968c3cf33c3430a538e7d6cf` (the page as built, `PAGE-new-built.html`: sha256 `caaf1c0c5b44a6144a661ad0bbcd9c778208ae9670eb891578b6ffd4b69a89cb`). The first run read the page after one edit made on another page's first read (S0 reads "for this Lagrangian"; text sha256 5d929b386a9dc63252ac9538cf7e44e6259a97355d72a77eb377254c1d7a3a41). Two edits followed (below); the second run read the page as committed, with a note on the edits. Both runs inlined the page text, the changes, the glossary, the postulates, the Lean annotations, BasinBoundaryFlux.lean, and the pages of Bader 1990.

Findings and dispositions:
1. Run 1, blocking: S1, the zero flux on the boundary of every basin, omits the hypotheses of basin_boundary_gradient_flux_zero. Applied in part, as on h2p-bo: "holds at every smooth point of the boundary of every basin of ρ". Not applied: the tame-field hypothesis.
2. Run 1, blocking: the second clause of S4 ("the net flux of ∇ρ vanishes and the principle holds for the atom as it does for the whole system") is true for the Lagrangian of the page, not for every representative, and the page does not say so. Applied: "the net flux of ∇ρ vanishes, so the surface term vanishes and the principle holds for the atom as it does for the whole system", which refers back to the surface term of S0 ("for this Lagrangian").
3. Run 2, minor: S1 omits the tame-field hypothesis. Not applied (see above).
4. Run 2, minor: the vanishing of the surface term follows from the Born-Oppenheimer Lagrangian of the page; the sentence should name it. Not applied: S0 states "for this Lagrangian" two sentences earlier, and "the surface term" is the term of S0.

What the reviewer could not check: The Lean proofs (it used the statements and the annotations); the original printed pages of Bader 1990; and the numbers of the page, which this read did not concern.
