# Independent Review: `research-open-system-definitions`

- **Page:** `site/articles/research-open-system-definitions.html` (generator `build/handoff/open-system-2026-12-04/page.py`; entry `build/handoff/entries/research-open-system-definitions.json`)
- **Reviewer:** an AI reviewer agent (Claude) that did not write the page. 2026-12-04.
- **Repository state:** `dc00ecd` plus the uncommitted tree; `build/libqtaim.so.1.5.0`.
- **Verdict:** **changes required** (E1 to E5; E6 to E9 are smaller but also required). Apply in `page.py` and regenerate. The page was not edited.
- **Reviewer scripts:** `/tmp/claude-1000/s/316675546563/scratchpad/rev5/` (session scratch, not durable).

## 1. Derivations (re-derived)

| claim | result |
|---|---|
| On-shell L(Ω) = −¼∮∇ρ·n; population, momentum and regional virial balances; tr Π = G + K; K_α ambiguity | correct |
| Net zero flux does not select (half space); bare pointwise zero flux does not select (cut of a Σ-state basin) | correct. "A part be the whole basin" is the adopted rule, not a derived necessity (unions of basins also qualify) |
| Dirac symmetrized ℒ = Re[ψ†(i∂t − H)ψ] vanishes on shell | correct |
| No-pair edge term −2 Im⟨θψ\|QHψ⟩, sign included, for fixed P | correct. The verdict "D5 holds" is **weaker than stated** (E5) |
| E-field basins: bounded and neutral-molecule basins neutral; ions N = Z − Q f | correct for static fields and generic far fields. For an anion the region ascending to infinity is an extra, non-atomic part |
| Four-flux balance; material tube; non-selection in stationary current-free states; Frobenius condition | correct; the rest-frame tube is correctly labelled proposed |
| Σ_s L_s = −¼∮∇Γ_MC·n | correct. "Are the ones on which the total L vanishes" is **stronger than derived** (E6) |
| Clamped-limit scalings M^(−1/4), M^0 | correct (heuristic harmonic model) |
| L_w = ¼∫∇w·∇ρ; isometry ψ → (√w_A ψ); G gain ⅛Σ∫ρ\|∇w\|²/w (cross term cancels) | correct |
| var N, S, δ = 2 var N_A; Fock factorization | correct |
| Morse plus transversality gives D2 | sufficient (transversality is more than needed) |

## 2. Numbers recomputed (own code, PySCF only: densities, K, G and E from PySCF integrals; no libqtaim, no author modules)

| quantity | reviewer | page |
|---|---|---|
| Hirshfeld N, L: LiH, HeH⁺, H₂O (level-5 grid) | 2.5866/1.4134, ∓0.06763; 1.5975/0.4025, ±0.30329; 8.31894/0.84053, +0.74890/−0.37445 | agrees to all digits |
| Hirshfeld var N and S (all three); LiH G gain | 0.439/1.327; 0.321/1.004; 1.211/3.754, 0.654/2.237; 0.16261 | agrees |
| LiH half space | z* = 1.10025, N = 2.189685, ∫\|∂zρ\|/4 = 0.05597, volume L = 2.1×10⁻⁸ | agrees |
| ∇ρ zero flux: LiH (128 angles); HeH⁺ (96); H₂O (40×20) | 2.1022/1.8975; 1.93892/0.06107; 9.2357/0.3822; \|L\| ≤ 1.6×10⁻⁴ | agrees within grid spread |
| E zero flux: LiH (96) | N 2.9965/0.9988, L −0.2418/+0.2447 | agrees to about 3×10⁻³ |
| E zero flux: HeH⁺ (96) | 1.59348/0.40652, ±0.26069 | agrees |
| E zero flux: H₂O (48×24) | O 7.9977, +0.7835; H 0.9938, −0.3840; ΣN − N = −1.5×10⁻² | confirms the residual size |

**Water E residual.** The theorem on the page fixes the exact values: N = 8, 1, 1 and ΣL = 0. I reran one H basin with the author's routine and libqtaim at 64×32 angles and 40 radial samples: N(H) = **0.99838**, L(H) = **−0.38871** (page: 0.9948, −0.38514 at 48×24). The H population moves toward 1, so the residual is mainly quadrature resolution. Printing an unforced residual of 1e-2 is honest and acceptable **only if** the page says it exceeds the quoted coarse/fine changes and that water E values of L are good to about 10⁻² hartree. As written it is not acceptable: L is printed to five decimals, the residual (1.2×10⁻²) is about three times the grid changes (4×10⁻³) it is said to be "at the level of", and L(H) moved by 3.6×10⁻³ on one refinement. Preferred fix: rerun O and H at 64×32×40 or finer and regenerate the table, the "0.0052", the "0.244 to 0.782" range and the water E counting statistics.

**LiH ∇ρ: a missed non-nuclear attractor.** Along the axis beyond Li the RHF/def2-TZVP density has a true three-dimensional (3,−3) critical point, not only an axial maximum: z = −5.7556 bohr, ρ = 9.29×10⁻⁷, Hessian eigenvalues (−2.1×10⁻⁶, −3.6×10⁻⁷, −3.6×10⁻⁷). Also present: (3,−1) at z = −4.665, (3,+1) at −9.698 and (3,+3) at −8.152. These four cancel in the Poincaré–Hopf sum, and `qtaim_find_critical_points` returns only two attractors and one bond point (a library item for the maintainer). The extra basin holds about 1.7×10⁻⁵ electron (reviewer's ascent classification on a level-4 grid), far less than the 2.3×10⁻⁴ residual of the "this study" row. So the page's statement that the unassigned charge "stays in ΣN − N" must not suggest that it explains that residual, and the LiH molecular graph is incomplete.

## 3. Citations

- **Pendás and Hernández-Trujillo** (J. Chem. Phys. **137**, 134101 (2012); Crossref record, a search summary, and the qtcovi page): the abstract obtains the field as minus the divergence of the kinetic stress tensor and says the resulting topology is highly sensitive to the Gaussian basis set at long range, with spurious critical points even for large sets. The page's "computational choices" is looser than the source (E3).
- Nasertayoob and Shahbazian, doi:10.1002/qua.21864: Int. J. Quantum Chem. **109**, 726 (2009), online 2008 (Crossref).
- Mata, Molins, Espinosa: J. Phys. Chem. A **111**, 9859 (2007) (Crossref; title supports the sentence; abstract not seen by me).
- Confirmed: Goli and Shahbazian TCA 132, 1410 (arXiv; it concerns localization/delocalization) and 131, 1208 (search summary); Shahbazian e25637 (arXiv); Keith, Bader, Aray 57, 183 (search record and abstract summary); Cassam-Chenaï and Jayatilaka 105, 213 (Crossref); Bader TCA 105, 276 (cited reference in Crossref data).
- Not rechecked here: Bader 1990 and 1994, Anderson et al., Hirshfeld, Becke, Pendás and Francisco, Zanardi et al., Witten.

## 4. Guardrails and consistency

Parses under `xml.etree.ElementTree`; no `!` in text; no raw backticks; no `mathvariant="bold"`; SVG colours are `#rrggbb` or `none`; script G is U+1D4A2; ℒ and L, Γ_MC and Γ_e used per `AGENTS.md`. No contradiction found with the hub pages sampled (Gauss charge trap on E·n = 0, HeH⁺ field zero near 0.765 bohr); the page states weaker verdicts than the Dirac/Compton hub's closing claim and says that some verdicts are narrower. Figures were not rendered in a browser. The E-saddle distances and the E partition counting statistics were not independently recomputed.

## 5. Required edits (old text → new text; `page.py`)

- **E1 (water residual), Section 10.** Replace "they are resolution-limited at the level of the grid changes just quoted, and the cause has not been isolated." with "it is about three times the grid changes just quoted. The exact values are known here (N = 8, 1, 1 and ΣL = 0), so the residual is numerical error: water E-basin populations and L values are resolved only to about 10⁻² (a reviewer's 64×32 run for one H gave N = 0.9984 and L = −0.3887 hartree)." Preferably rerun finer and regenerate as in Section 2 above. In Section 5 replace "comparable with the change between grids reported in Section 10" with "which is the numerical error of the water integration (Section 10), since the exact value is Z<sub>A</sub>".
- **E2 (LiH attractor), Section 10.** Replace the sentence beginning "In LiH the ∇ρ cases examined lie in the far tail beyond Li" through "their charge stays in ΣN − N." with "In LiH the ∇ρ cases examined lie in the far tail beyond Li, where this Gaussian-basis density has a non-nuclear attractor (a (3,−3) point at 5.756 bohr beyond Li, ρ = 9.3×10<sup>−7</sup>) with its own very small basin (about 2×10<sup>−5</sup> electron in a reviewer's estimate). That basin is not listed in the table, its charge does not account for most of ΣN − N, and it and its companion critical points are missing from the library's critical-point list and from the LiH graph drawn here." Compute and print the value from a script so no number is typed in.
- **E3 (Pendás), Section 4.** "note that the topology obtained when the field is computed from the stress divergence can be strongly sensitive to computational choices" → "report that the topology of the field computed as minus the divergence of the kinetic stress tensor is highly sensitive to the Gaussian basis set at long range, with spurious critical points even for large sets".
- **E4 (LiH sphere), Section 5.** "so the H basin does not reach it and is neutral by the theorem; the flux through the Li part gives N(Li) = 3.0000." → "that arc lies on the H side and was not classified; no classified point of the sphere belongs to H. Both basins are neutral by the theorem whether or not they reach the sphere. The flux through the Li part, nearly the whole sphere, gives 3.0000, which mainly checks the neutrality of the molecule and is not an independent check of the Li basin."
- **E5 (gauge), Section 3.** "D2 and D5 hold; D3 holds with an extra source" → "D2 holds; D5 holds when P is built gauge-covariantly (P → UPU<sup>†</sup>), which a fixed free-particle projector is not; D3 holds with an extra source". Table, four-component row, D5: "yes" → "if P is covariant".
- **E6, Section 7.** "So the zero-flux surfaces of Γ_MC are the ones on which the total multicomponent L vanishes for one common region." → "So on a zero-flux surface of Γ_MC the total multicomponent L vanishes for one common region; as in Section 1, this condition alone does not select it, and the basin rule is added." (keep the existing MathML for Γ_MC).
- **E7, E anions.** Table, E zero flux row, D2: "yes" → "yes (anion: extra region)".
- **E8, references.** "Int. J. Quantum Chem. (2008), doi:10.1002/qua.21864" → "Int. J. Quantum Chem. 109, 726 (2009), doi:10.1002/qua.21864"; "J. Chem. Phys. (2012), doi:10.1063/1.4755326" → "J. Chem. Phys. 137, 134101 (2012), doi:10.1063/1.4755326"; "J. Phys. Chem. A (2007), doi:10.1021/jp074032l" → "J. Phys. Chem. A 111, 9859 (2007), doi:10.1021/jp074032l".
- **E9, wording.** Section 3: "on a solution the bracket is zero, so it vanishes on shell, so a condition" → "on a solution the bracket is zero, so ℒ vanishes on shell and a condition". Lede: "tests each candidate against that list by derivation" → "judges each candidate against that list, by derivation where one is given".

After E1 to E9 are applied and regenerated, a second pass on the changed text and numbers is needed before `review.status` becomes `passed`.
