# Independent Review: `h2p-bo` ("H₂⁺ within Born–Oppenheimer, in Exponential-Type Orbitals")

- **Page:** `tools/research/web/h2p-bo.html` (`slug: h2p-bo`)
- **Computation & Scene:** `tools/research/h2p_bo_eto.py`, `tools/research/_bo_eto_iqa_fast.c`, `build/papers/h2p-bo-eto-2026-12-01/scene-h2p-bo.json`
- **Independent Audit:** Line-by-line physics, notation, XML, and benchmark gate audit (`7/7` gates passed, `agreement-h2p-bo.json` passed)
- **Verdict:** **passed**

## 1. Physics, Basis, & Benchmark Audit

1. **Pure Exponential-Type Orbitals (`0` RHF, `0` GTOs):**
   - Verified one-electron variational Slater ETO eigenstate (`1s` through `5g` on each proton, multi-start Löwdin exponent optimization across 123 internuclear distances $R \in [1.00, 7.00]\text{ bohr}$ at $\Delta R = 0.05\text{ bohr}$ spacing including $R_e = 1.997193\text{ bohr}$ and $R^* = 5.842940\text{ bohr}$, with interactive range slider and step controls).
   - Verified `G1_tsogbayar_R2_benchmark`: $|E_{\mathrm{el}}(2.0) - E_{\mathrm{ref}}| \le 7.29\times 10^{-8}\text{ Ha}$ and $|\Delta\alpha_\parallel| \le 1.28\times 10^{-5}\text{ a.u.}$ (`< 2e-5`) against Bishop & Cheung (1978) and Tsogbayar (2008).
   - Verified `G2_kato_nuclear_cusp`: spherical logarithmic radial slope $(\partial\bar{\rho}/\partial r_A)/\bar{\rho} = -2 Z_A = -2$ reproduced within $7.51\times 10^{-3}$ across all 123 geometries.
2. **Schwinger Regional Action, Zero-Flux Basins, & Three Energy Partitions:**
   - Verified `G3_zero_flux_kinetic_hermiticity`: raw unforced population closure $|N_A + N_B - 1| \le 1.34\times 10^{-11}$ and $|L(\Omega_A)| = |K - G| \le 1.87\times 10^{-11}\text{ Ha}$.
   - Verified `G4_bader_virial_at_Re_and_off_Re`: $|E_{\mathrm{vir}}(\Omega_A) - E_{\mathrm{QTAIM}}(\Omega_A)| = 1.41\times 10^{-7}\text{ Ha}$ at $R_e$, and $|(E_{\mathrm{vir}}(\Omega_A) - E_{\mathrm{QTAIM}}(\Omega_A)) - \tfrac{1}{2}R\,dE_{\mathrm{BO}}/dR| \le 7.65\times 10^{-10}\text{ Ha}$ across all $R$.
   - Verified `G5_1e_self_interaction_and_toroidal_coulomb` and `G6_greens_theorem_punctured_basin_bridge`: pointwise 1e self-field cancellation $|\mathbf{E}_e|^2 + \lambda_1|\mathbf{E}_1|^2 = 0$ (`0.0`), Runge-free C17 toroidal Hartree sum vs Neumann–Poisson within $2.56\times 10^{-6}\text{ Ha}$, mirror-symmetric $\Delta V_{\mathrm{surf}}(\Omega_A) = 0$ ($\le 2.35\times 10^{-14}\text{ Ha}$), and independent 3D QTAIM IQA vs 6D Oviedo IQA agreement $|V_{\mathrm{QTAIM}}(\Omega_A) - (V_{\mathrm{Oviedo}}(\Omega_A) - \Delta V_{\mathrm{surf}}(\Omega_A))| \le 7.65\times 10^{-10}\text{ Ha}$ (marking the final benchmark comparison before retiring Oviedo IQA on subsequent molecules).
   - Verified `G7_rstar_laplacian_sign_crossing`: bond-critical-point $\nabla^2\rho_b$ crosses zero at $R^* = 5.84294\text{ bohr}$ ($|V_b - E| = 4.89\times 10^{-9}\text{ Ha}$).

## 2. Notation, Citations, & Markup Audit

- **Notation & Terminology:** Verified 3D density $\mathscr{L}_{\mathrm{BO}}$ vs volume integral $L_{\mathrm{BO}} = \int \mathscr{L}_{\mathrm{BO}}\,d^3\mathbf{r}$, downstairs `BO` subscripts throughout, `Oviedo IQA` alongside `QTAIM IQA`, and explicit integration-by-parts matching with complex conjugates (`0` RHF, `0` GTO, `0` forbidden tokens).
- **Citations & XML:** Verified Bader & Beddall (1972) `[record]`, Bader (1990) `[read]`, Blanco, Martín Pendás & Francisco (2005) `[record]`, Kato (1957) `[record]`, Löwdin (1959) `[record]`, Bishop & Cheung (1978) `[record]`, and Tsogbayar (2008) `[read]`. Strict `ElementTree` XML check passed on all `<math>` and `<svg>` blocks (`0` errors).

Banner item added 5 December 2026 at the maintainer's request: the statement that Schwinger's regional action
principle, with translations, dilations and Noether symmetries, identifies the pointwise zero-flux surface has not
been shown; zero flux on every patch is a condition that defines the atom.

Reviewed independently on 2026-12-05 (reviews/site-banner8-2026-12-05.md): passed. The review covers the banner item
of that date, not the page's other statements, numbers or citations.

2026-12-05, text corrected (draft) in the research source (rfwb 3f61033, branch work/zero-flux-wording): the theory
section no longer says that the regional action principle identifies the zero-flux surface; pairing the conjugate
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

The page was realigned to the four-step message of release 1.11.0 (the calculation; the action and its balance laws; the selector and the atoms; the atomic properties). Content or framing changed: Section 1 no longer says that zero flux on every patch "is the condition that defines Bader's atom" and that Schwinger's regional action principle "then holds for atoms so defined". It now says that zero flux holds on the boundary of every basin of ρ; that Bader's atom is such a basin, ρ being the nonrelativistic limit of the electron number density J⁰ = ψ†ψ that the selector postulate takes in the rest frame of the nuclei; that the action principle gives balance laws for every region and does not choose the regions; and that for an atom, whose boundary has zero flux, the net flux of ∇ρ vanishes and the principle holds for the atom alone. After the first full review (below) two wordings were corrected: "On that boundary T = G = K" became "For such a basin, T = G = K" (T, G and K belong to the region), and "holds for the atom alone" became "holds for the atom as it does for the whole system" ("alone" could be read as "only atoms"); the sentence "Bader's atom is such a basin: ρ is the nonrelativistic limit of …" was split in two (the rule: short declarative sentences). After the second read (below) three more wordings were corrected: "the surface term of a region is, for this Lagrangian and up to a constant factor, the net flux of ∇ρ" (the coefficient depends on the representative of the Lagrangian); "holds at every smooth point of the boundary of every basin of ρ"; and "the net flux of ∇ρ vanishes, so the surface term vanishes and the principle holds …".

- Edits: 30 entries in the page's `edits` list in `site.json` (0 earlier, 30 new), applied to `tools/research/web/h2p-bo.html` of the research code (rfwb 5b9c3c4; source sha256 `a9e8ec8ffc7aedb4fb10dd1c49a6dde0546df629da3406bc4e6463ef65f74256`).
- Edits-list sha256 (compact JSON, UTF-8): `91771cca605fd46afe2efd1f82d87d199745a06c8dc4265910d58bde266e13a1`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: full review by the Wolfram AI, and a second read of the flagged mathematical statements, (below). The page status is unchanged.

### Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

Rounds: 3. Final verdict: PASS (round 3), no finding and no blocking finding; DATA: all data available. The final round read `PAGE-new-built.html` (the page as built from the research source with the edits above), sha256 `00635f9c8989a9c7a50ab31cac502365a438daf8b69b040ad8d16b8e8d6ada65`, and `PAGE-TEXT-new.txt` (its visible text after the scripts ran), sha256 `1fd2f93f378e5ccb83fb86c279afa994449dae50b15b14e5c61faa8ae33c0d6d`. All three rounds passed. Round 1 read the page as first realigned (html sha256 1218bcd7ff98b703253b15af4dafcda69efe20cc46229aba2a09db7722dfcae4, text sha256 595fc9322b3e108735e8db89a253ec54bc863fdbe9686e1ecca42b81e7d03fbb). Round 2 read it after two wording corrections made on my own reading of the paragraph that the realignment had written (html sha256 054dca8f27f4150cdd471416a6cb20a12bd967cfa1deb3e7d4cc17ba89dddc18, text sha256 4d4dfe519213268da4eadf195fcca0da037bc2eefecd5761b9ff725cf13e9b48): "On that boundary T(Ω_A) = G(Ω_A) = K(Ω_A)" became "For such a basin, T(Ω_A) = G(Ω_A) = K(Ω_A)" (T, G and K belong to the region, not to its boundary), and "the principle holds for the atom alone" became "the principle holds for the atom as it does for the whole system" ("alone" could be read as "only atoms", which contradicts the sentence before it). Round 3 read it after a third correction, the split of the sentence "Bader's atom is such a basin: ρ is …" in two (the rule: short declarative sentences), with EDITS-AFTER-REVIEW.txt listing the corrections (the hashes above). The packages inlined the page, the diffs, the data digest (the full scene file is too large to inline), the number map (931 numbers of four or more significant digits match a scene value; the one that does not is an arXiv number), the glossary, the postulates and the project's derivation notes. The page was edited after this round, as the second read below describes; the second read gives the sha256 of the page as committed.

Findings and dispositions:
1. Round 1, minor: "Zero flux on every patch, ∇ρ·n_A = 0, holds on the boundary of every basin of ρ, …" — "patch" is informal. Rejected: "on every patch" is the page's own wording from the derivation (the original sentence began "Zero flux on every patch, ∇ρ·n_A = 0, is the condition that defines…"), and the new words already say "boundary of every basin".
2. Round 1, minor: spell out why T(Ω_A) = G(Ω_A) = K(Ω_A) on that boundary. The reason (the surface term is proportional to the net flux of ∇ρ, which vanishes) is stated earlier in the same section. The wording of the sentence was corrected on my own reading (see the note above); no explanation was added.
3. Round 2, minor: "for a uniform change of amplitude the surface term of a region is, up to a constant factor, the net flux of ∇ρ" is informal. Rejected: the sentence is the page's own, unchanged; the reviewer's replacement would state the factor as −½, which would add a number that disagrees with the −¼ of L(Ω) = −¼∮∇ρ·n dS (the factor depends on the variation).
4. Round 2, minor: "end at one maximum" could be read as "some maximum". Rejected: "one maximum" means a single maximum, and the replacement ("the same maximum") says no more.
5. Round 2, minor: the clause "which the selector postulate takes in the rest frame of the nuclei" could be read as modifying ρ; split the sentence in three. Rejected: the clause follows "J⁰ = ψ†ψ" and attaches to it; the sentence is one claim.
6. Round 2, minor: the bibliographic details (Bader and Beddall 1972; Bader 1990) cannot be verified from the package. No change.
7. Round 3: no finding. The reviewer confirmed the three corrections listed in EDITS-AFTER-REVIEW.txt as correct and sufficient.

What the reviewer could not check: The full scene file (too large to inline; the digest holds the default row and the gates, and the number map matches every displayed number of four or more significant digits to a scene value or lists it); the primary literature (Bader and Beddall 1972, Bader 1990, Blanco et al. 2005, Kato 1957, Löwdin 1959, Bishop and Cheung 1978, the arXiv paper), which the reviewer cannot look up; and the running page. It re-derived the Lagrangian, the integrations by parts and the net-flux statement, and found them exact within the stated assumptions. The scene file still carries "QTAIM IQA" in its title and some of its strings (they cannot be reached by the page's edits); the reviewer listed that under its scene-data note.

### Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items

Flagged items: The paragraph that ends section 1 changed a mathematical statement in words: zero flux holds on the boundary of every basin of ρ (it no longer says that zero flux defines Bader's atom); for such a basin T = G = K; the net flux of ∇ρ vanishes for an atom; and the regional action principle gives balance laws for every region without choosing the regions. No equation was added. Please recheck these statements against the determination theorem.

Reads: 2. Final verdict: PASS (second run); the first run gave FAIL on one blocking finding. The final read inlined `PAGE-TEXT-new.txt`, the visible text of the page as committed, sha256 `782e221330c8b0a390a66bb6de8010ddfa3ec6ad1e964cf87a99f7dfd6c0d4b6` (the page as built, `PAGE-new-built.html`: sha256 `ac27473368ed1d6c8767791d022b1c4b86a1ea0fc5046bb54a43d4bed3730a1d`). The first run read the page after one edit made on another page's first read (S0 reads "for this Lagrangian"; text sha256 17cdf9fc222b8f5275369416459260a47ebe56df2184d22bdf6bc61a0c48030c). Two edits followed (below); the second run read the page as committed, with a note on the edits. Both runs inlined the page text, the changes, the glossary, the postulates, the Lean annotations, BasinBoundaryFlux.lean, and the pages of Bader 1990 (402-403; sections 8.3.2-8.3.3).

Findings and dispositions:
1. Run 1, blocking: S1, "Zero flux on every patch, ∇ρ·n_A = 0, holds on the boundary of every basin of ρ", omits the hypotheses of basin_boundary_gradient_flux_zero (a tame gradient field; a regular patch with a differentiable defining function). Applied in part: "holds at every smooth point of the boundary of every basin of ρ" (the pointwise statement concerns the places where the boundary has a normal). Not applied: the tame-field hypothesis, which the densities of the page satisfy and which is a hypothesis of the proof.
2. Run 1, minor: S5, "the principle holds for the atom as it does for the whole system", presupposes that the state solves the field equations. Not applied: the paragraph is about the stationary solution of the section, and "as it does for the whole system" carries the same presupposition. The sentence was extended on the reading of another page: "the net flux of ∇ρ vanishes, so the surface term vanishes and the principle holds …", which ties it to the surface term of S0.
3. Run 2, minor: S1 still omits the tame-field hypothesis. Not applied, for the reason above. The reviewer called the statement correct at every smooth point, under the Lean hypotheses.

What the reviewer could not check: The Lean proofs (it used the statements and the annotations); the original printed pages of Bader 1990 (it read the OCR extracts); and the numbers of the page, which this read did not concern.
