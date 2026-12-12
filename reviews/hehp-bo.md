# Independent Review: `hehp-bo` ("HeH⁺ within Born–Oppenheimer, in Full-CI Exponential-Type Orbitals")

- **Page:** `tools/research/web/hehp-bo.html` (`slug: hehp-bo`)
- **Computation & Scene:** `tools/research/hehp_bo_eto.py`, `tools/research/_bo_eto_iqa_fast.c`, `build/papers/hehp-bo-eto-2026-12-01/scene-hehp-bo.json`
- **Independent Audit:** Line-by-line Full-CI physics, notation, XML, and benchmark gate audit (`6/6` gates passed, `agreement-hehp-bo.json` passed)
- **Verdict:** **passed**

## 1. Physics, Full-CI Basis, & Benchmark Audit

1. **Pure Singlet Full CI in Prolate-Spheroidal Exponential-Type Orbitals (`0` RHF, `0` GTOs):**
   - Verified two-electron `737`-configuration Singlet Full CI in prolate-spheroidal ETO manifolds ($\sigma, \pi_\pm, \delta_\pm, \phi_\pm$) with variational Löwdin scale optimization across 86 internuclear distances $R \in [0.80, 5.00]\text{ bohr}$ at $\Delta R = 0.05\text{ bohr}$ spacing (with interactive range slider and step controls), locating $R_e = 1.463354\text{ bohr}$ ($E_{\mathrm{BO}}(R_e) = -2.9782932\text{ Ha}$).
   - Verified `G1_pachucki_2012_fci_benchmark`: $\max_R |E_{\mathrm{BO}}(R) - E_{\mathrm{Pachucki}}(R)| = 4.68\times 10^{-4}\text{ Ha}$ against Pachucki (2012) and spectral two-electron repulsion closure $|V_{ee}^{\mathrm{spec}} - V_{ee}| \le 3.06\times 10^{-5}\text{ Ha}$.
   - Verified `G2_kato_nuclear_cusps_He_and_H`: Full-CI ETO natural orbitals reproduce Kato's nuclear cusp slopes $(\partial\bar{\rho}/\partial r_{\mathrm{He}})/\bar{\rho} = -4$ (within $0.080$) and $(\partial\bar{\rho}/\partial r_{\mathrm{H}})/\bar{\rho} = -2$ (within $0.051$ across the covalent window).
2. **Curved Zero-Flux Surface, Bader Virial, & Oviedo IQA vs QTAIM IQA Bridge:**
   - Verified `G3_zero_flux_and_population_closure`: raw unforced population closure $|N(\mathrm{He}) + N(\mathrm{H}) - 2| \le 1.51\times 10^{-8}$ and $|L(\Omega_A)| = |K - G| \le 1.62\times 10^{-6}\text{ Ha}$.
   - Verified `G4_bader_virial_sum_at_equilibrium`: $|(-T^{\mathrm{He}} - T^{\mathrm{H}}) - E_{\mathrm{BO}}(R_e)| = 6.12\times 10^{-8}\text{ Ha}$ at $R_e$, and virial theorem residual $|(E_{\mathrm{vir}}^{\mathrm{He}} + E_{\mathrm{vir}}^{\mathrm{H}} - E_{\mathrm{BO}}) - R\,dE_{\mathrm{BO}}/dR| \le 2.19\times 10^{-7}\text{ Ha}$ across $R$.
   - Verified `G5_greens_theorem_curved_ias_bridge`: broken inversion symmetry produces nonzero interatomic surface flux $\Delta V_{\mathrm{surf}}(\Omega_A) \neq 0$ ($\min |\Delta V_{\mathrm{surf}}| = 4.73\times 10^{-4}\text{ Ha}$ across all 82 bonded points), while independent 6D toroidal Oviedo IQA and 3D Neumann–Poisson QTAIM IQA satisfy $|V_{\mathrm{QTAIM}}(\Omega_{\mathrm{H}}) - (V_{\mathrm{Oviedo}}(\Omega_{\mathrm{H}}) - \Delta V_{\mathrm{surf}}(\Omega_{\mathrm{H}}))| \le 6.99\times 10^{-7}\text{ Ha}$ across all bonded points ($1.90\times 10^{-6}\text{ Ha}$ on $\mathrm{He}$ at $R_e$, $\le 2.74\times 10^{-5}\text{ Ha}$ across $R \in [1.2, 3.0]$, and $\le 3.88\times 10^{-5}\text{ Ha}$ across all 86 points, retiring Oviedo IQA after $\mathrm{H_2^+}$ and $\mathrm{HeH^+}$).
   - Verified `G6_poincare_hopf_mononuclear_and_heterolytic_regimes`: mononuclear $(1,0,0,0)$ topology across compressed $R = 0.80\text{–}0.95\text{ bohr}$ ($\Omega_{\mathrm{He}} = \mathbb{R}^3$, $\Omega_{\mathrm{H}} = \emptyset$) and bonded $(2,1,0,0)$ topology across $R = 1.00\text{–}5.00\text{ bohr}$ dissociating heterolytically to $\mathrm{He(1s^2) + H^+}$ ($N(\mathrm{H}) = 1.49\times 10^{-4}\,e$ at $R = 5.00\text{ bohr}$).

## 2. Notation, Citations, & Markup Audit

- **Notation & Terminology:** Verified 3D density $\mathscr{L}_{\mathrm{BO}}$ vs volume integral $L_{\mathrm{BO}} = \int \mathscr{L}_{\mathrm{BO}}\,d^3\mathbf{r}$, downstairs `BO` subscripts throughout, `Oviedo IQA` alongside `QTAIM IQA`, and pure Full-CI ETO treatment (`0` RHF, `0` GTO, `0` forbidden tokens).
- **Citations & XML:** Verified Bader & Beddall (1972) `[record]`, Bader (1990) `[read]`, Blanco, Martín Pendás & Francisco (2005) `[record]`, Kato (1957) `[record]`, Löwdin (1959) `[record]`, and Pachucki (2012) `[read]`. Strict `ElementTree` XML check passed on all `<math>` and `<svg>` blocks (`0` errors).

Banner item added 5 December 2026 at the maintainer's request: the statement that Schwinger's regional generators,
with boundary deformations, single out the curved zero-flux surface has not been shown; zero flux on every patch is a
condition that defines the atom.

Reviewed independently on 2026-12-05 (reviews/site-banner8-2026-12-05.md): passed. The review covers the banner item
of that date, not the page's other statements, numbers or citations.

2026-12-05, text corrected (draft) in the research source (rfwb 3f61033, branch work/zero-flux-wording): the theory
section no longer says that the regional generators single out the curved zero-flux surface; pairing the conjugate
terms leaves a net flux, and zero flux on every patch is the condition that defines the atom, for which the principle
then holds. The banner item goes, and this change is to be published only together with that source. Not independently
reviewed; `review.status` was not changed.

2026-12-05, further change (draft) in the research source (rfwb fd8a707): the surface-term sentence is limited to a
uniform change of amplitude and a constant factor (the factor is stated on the spacetime-algebra page). Publish with
that source. Not independently reviewed.

Reviewed independently on 2026-12-05 (reviews/site-zeroflux2-2026-12-05.md): passed with the changes named there. The
review covers the sentences this text round changed (the citations in them checked against the research code’s
records, not the primary texts), not the page’s other statements, numbers or citations.

2026-12-05: references to the spine page follow its new title, "Bader's atoms and Schwinger's action principle", in the research source (rfwb cf789ad).
Checked independently (reviews/site-retitle-2026-12-05.md).

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0 (the calculation; the action and its balance laws; the selector and the atoms; the atomic properties). Content or framing changed: Section 1 no longer says that zero flux on every patch "is the condition that defines Bader's curved atomic surface" and that the regional generators "then apply to atoms so defined". It now says that zero flux holds on the boundary of every basin of ρ, that Bader's atom is such a basin and its curved atomic surface is that boundary (ρ the nonrelativistic limit of the selector J⁰ = ψ†ψ), that the generators give balance laws for every region and do not choose the regions, and that for an atom the net flux of ∇ρ vanishes. After the first full review (below) two wordings were corrected: "On that surface T = G = K" became "For such a basin, T = G = K", and "holds for the atom alone" became "holds for the atom as it does for the whole system"; after the second round "making AIM IQA our primary regional energy partition going forward" became "making AIM IQA the primary regional energy partition" (first person and "going forward" break the plain-prose rule; the sentence is the page's own), and the sentence "Bader's atom is such a basin, and its curved atomic surface is that boundary: ρ is …" was split in two.

- Edits: 32 entries in the page's `edits` list in `site.json` (0 earlier, 32 new), applied to `tools/research/web/hehp-bo.html` of the research code (rfwb 5b9c3c4; source sha256 `5170320b3c182ac6a50b2d37cd6cfbb1d24e724ff31bd3881ff1f49c4c78103c`).
- Edits-list sha256 (compact JSON, UTF-8): `a5a447bf68c82ee4411bc71c79aee050feb6be925f62f5f070da55e46d54d76d`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: full review by the Wolfram AI (below). The page status is unchanged.

### Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

Rounds: 3. Final verdict: PASS (round 3), no blocking finding; DATA: all data available. The final round read `PAGE-new-built.html` (the page as built from the research source with the edits above), sha256 `7b8778a6ca8ab995f73791dd9bacdb7e7fa6fd38cdfd8e4666c80a1a1b917bf1`, and `PAGE-TEXT-new.txt` (its visible text after the scripts ran), sha256 `3ef81169af90c7b0d1dc647b91693c2feb6668f0206addbf34c6ae27c880d8d9`. All three rounds passed. Round 1 read the page as first realigned (html sha256 54b4b8a0b6a3a9274e1a17073c045c9c30070f05132c0b5958e7b77643e72e5a, text sha256 2dbec9eaa5725cec465a7e63568fae1709235e50731acc682f3ebd5f6e8464d5). Round 2 read it after two wording corrections (html sha256 c289551975ccbed2149748c0e390be89afde2a9a354705e42ad9e0c2d0935469, text sha256 b751c80833466379482e821cd2ad7767795f8ca35eb48aa9feb707ea703ff3b6), and round 3 after two more (the hashes above). A run of round 3 on an intermediate text (html sha256 34b2135d000a6aa3b3fe9d6e8bcf677576685a739c62f797fbb99afa5e40615a) was stopped before its result was read, because a further edit (the split of a sentence) was decided first; round 3 was run again on the final text, with EDITS-AFTER-REVIEW.txt listing the four corrections made after round 1. The package inlined the page, the diffs, the data digest (the full scene file is too large to inline), the number map, the glossary, the postulates and the project's derivation notes.

Findings and dispositions:
1. Round 1, minor: "the two conjugate halves of the regional variation pair so that opposite currents cancel, and for a uniform change of amplitude the surface term of a region is, up to a constant factor, the net flux of ∇ρ" omits its hypotheses. Rejected: the sentence is the page's own and unchanged; the realignment may not rewrite a derivation.
2. Round 1, minor: "On that surface T(Ω_A) = G(Ω_A) = K(Ω_A)" lacks the restriction to stationary nonrelativistic states and a regular boundary. Applied in part: the wording was corrected on my own reading to "For such a basin, T(Ω_A) = G(Ω_A) = K(Ω_A)" (T, G and K belong to the region, not to its surface). The restrictions were not added: the page is nonrelativistic and stationary throughout.
3. Round 1, minor: the displayed ΔV_surf formula gives no assumptions or derivation pointer. Rejected: the formula is the page's own and unchanged.
4. Round 1, minor: "the net flux of ∇ρ vanishes" should be tied to the regularity of the basin boundary, so that it is not read as the action enforcing it. Rejected: the sentence already gives the cause ("for an atom, whose boundary has zero flux"). Its last clause was reworded (see round 2).
5. Round 1, minor (scene data): the scene file's title, story and caveat strings still say "QTAIM IQA", "V_QTAIM" and "E_QTAIM". They are loaded at run time and the page's edits cannot reach them. Reported to the coordinator (also in round 3).
6. Round 2, minor: "improves upon" in "showing why local 3D AIM IQA improves upon Oviedo IQA's symmetric 1/2 pair split" is judgmental. Rejected: it is the page's scientific claim, unchanged; the neutral wording proposed would change the claim.
7. Round 2, minor: "making AIM IQA our primary regional energy partition going forward" uses the first person and "going forward". Applied: the sentence now reads "making AIM IQA the primary regional energy partition while Oviedo IQA supplies complementary intra- and inter-basin pair insight". The sentence is the page's own; the correction follows the plain-prose rule.
8. Round 2, minor: the ΔV_surf formula, as in round 1. Rejected.
9. Round 3, minor: the first sentence of section 1 after the Lagrangian ("Diagonalizing γ1 … into complex ETO natural orbitals ψ_{m,n} ∝ e^{imφ}, the two conjugate halves of the regional variation pair so that opposite currents cancel, and …") has a dangling participle and is hard to parse. Not applied: the round limit is reached, and the sentence is the page's own and unchanged by the realignment. Reported to the coordinator for the next content review of the page.
10. Round 3, minor (scene data): two scene strings still say "QTAIM IQA". As in round 1.

What the reviewer could not check: The full scene file (too large to inline; the digest holds the default row and the gates, and the number map matches the displayed numbers); the cited works (Bader and Beddall 1972, Bader 1990, Blanco et al. 2005, Kato 1957, Löwdin 1959, Pachucki 2012), which the reviewer cannot look up; the running page; and the sign and factor 1/(8π) of the ΔV_surf boundary term, which it judged consistent with Gaussian-unit field energy but did not rederive step by step (the bridge residuals 1.90e−6 and 1.47e−8 hartree in the scene support the implementation). It matched E_BO, the cusp slopes, the atomic energies, ΔV_surf and the residuals to the data.

Gemini recheck: after 2026-12-12 20:48 CST. The paragraph that ends section 1 changed mathematical statements in words: zero flux holds on the boundary of every basin of ρ and the curved atomic surface is that boundary (it no longer says that zero flux defines it); for such a basin T = G = K; the net flux of ∇ρ vanishes for an atom; and the regional generators give balance laws for every region without choosing the regions. No equation was added. Please recheck these statements against the determination theorem.
