# Independent Review: `h2p-omega` ("H₂⁺ and HD⁺ at frequency ω")

- **Page:** `tools/research/web/h2p-omega.html` (`slug: h2p-omega`)
- **Computation & Scene:** `tools/research/omega_h2p.py`, `build/papers/omega-h2p-sto-2026-11-30/scene-omega.json`, `build/papers/omega-h2p-2026-11-30/scene-omega.json`
- **Reviewed `rfwb` Commit:** `698e6b2`
- **Verdict:** **passed**

## 1. Derivations & Numerical Gates Checked

- Re-derived linear frequency-dependent density response $\rho_1(\mathbf{r};\omega) = -2\psi_0\sum_{k\neq 0}\psi_k z_{k0}\Delta E_k/(\Delta E_k^2 - \omega^2)$, dynamic polarizability $\alpha(\omega)$ (verified two ways: sum over states vs $-\int z\,\rho_1\,d^3\mathbf{r}$ to machine precision), analytic moving-surface displacement $u_1(s;\omega)$, and quarter-cycle phase-shifted boundary current $dN_L/dt = -\omega F(dN_L/dF)\sin(\omega t)$ across 16 frequencies up to $0.98\,\Delta E_{gu}$.
- Verified $\omega = 0$ null control against `h2p-field` and `agreement-omega.json` (`32/32` combinations `0.0` bohr in both ETO and Gaussian bases).

## 2. Findings & Remediation (`698e6b2`)

- Converted upstairs `BO` to downstairs `ℒ_BO` in `h2p-omega.html` and `scene.py`, added full journal citations with `[read]`/`[abstract]` tags in `#prior` (`Laidig & Bader 1990`, `Bader et al. 1992`, `Ángyán et al. 1994`, `Hättig et al. 1996`, `Cioslowski & Stefanov 1996`, `Keith 2007`, `in het Panhuis et al. 2001`, `Bader 1989`), and regenerated the Gaussian scene cleanly at `698e6b2` with zero `-dirty` provenance.

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0 (the calculation; the action and its balance laws; the selector and the atoms; the atomic properties). Content or framing changed: The sentence on Bader's work in external fields no longer says that "the zero-flux condition defines atoms"; it says that atoms bounded by zero-flux surfaces of ρ obey the atomic action principle in external fields. "as a lesson" became "for comparison".

- Edits: 4 entries in the page's `edits` list in `site.json` (0 earlier, 4 new), applied to `tools/research/web/h2p-omega.html` of the research code (rfwb 5b9c3c4; source sha256 `e2f565ad393e4ff4ac472d6335ad62a14116dca5c0b34e5f372cb7d7773c0c15`).
- Edits-list sha256 (compact JSON, UTF-8): `e44bd8b6d2accf60090ef696448c1892bc0ceb5bbf0eab2510eacef917bcbc7e`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: full review by the Wolfram AI (below). The page status is unchanged.

### Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

Rounds: 2. Final verdict: PASS (round 2), no blocking finding; DATA line: the second scene file was not inlined. The final round read `PAGE-new-built.html` (the page as built from the research source with the edits above), sha256 `2e41f0cb21e4031fc9eb7285387b58a5b7271c25ceddc4eba08167c156ebc05a`, and `PAGE-TEXT-new.txt` (its visible text after the scripts ran), sha256 `a11ddcab5df4e116e81e40e0c84502284be03dc7578e5e864f61ec4247a8bb00`. The page was not edited between the rounds (the same two hashes in both). Round 1 returned FAIL on three blocking findings, none about the realignment; the prompt of round 2 added the facts about the site build that answer them (an excerpt of the build, and the status of equation tags). One further submission of round 2 fell back to the service's reduced package (page, diff, prompt, record) after a service error; it is not counted, and its three minor findings (a hedge on the Bader sentence, unverifiable citations, the surname "in het Panhuis") were not repeated by the full run. The final round inlined the page, the diffs, the data digest, the number map, the glossary, the postulates and the default scene (STO basis); the Gaussian-basis scene file was left out to stay within the service's size limit. The realignment added no equation and changed no derivation, so no Gemini recheck is needed.

Findings and dispositions:
1. Round 1, blocking: the page opens with a declarative sentence ("Light whose wavelength is far larger than the ion drives its electron…"), not a neutral question. Rejected: the opening question of a page is the question field of site.json, which the build substitutes for an opening quotation in the page source (tools/build_site.py, lines 683–690); this page has no such quotation, so that sentence is its ordinary lede, unchanged by the realignment.
2. Round 1, blocking: "(B1), (T1), (P1) and (P2) are the first-order laws of spec/zero-flux-response.md" uses bare codes. Rejected: they are equation tags of the research specification the page cites, not postulate, theorem or surface-type codes; the page lists them once and then uses each after the name of its law ("The bond point (B1)", "the transport equation (T1)", "a basin term (P1) plus a surface term (P2)"), and the sentence is unchanged by the realignment. The proposed replacement would drop (B1) and (T1). Reported to the coordinator as an observation, with the same legend in h2p-field.
3. Round 1, blocking: the invitation "Comments, questions or contributions? Please open an issue or a pull request on GitHub." is a rhetorical question. Rejected for the page: tools/build_site.py appends it to every page (lines 1321–1324). Reported to the coordinator as a site-wide string.
4. Round 1, minor: the reviewer could not verify the citation "Bader (J. Chem. Phys. 91, 6989, 1989 [abstract]; 1990, §8.5 [read])". Checked here against the local copy of Bader 1990: the introduction to section 8.5 (p. 403) says that the atomic statement of the principle of stationary action obtains in the presence of an electromagnetic field, so that atoms continue to exist in applied electric and magnetic fields. The new sentence says the same. The 1989 paper is not in the local bibliography and the page marks it [abstract]. Not changed.
5. Round 1, minor: run-together fragments in the text ("ωchemical-lagrangian.md", "fieldLagrangian"). Rejected: an artifact of flattening the text content of the page, as the reviewer itself said.
6. Round 1, minor: "every amplitude diverges" at the first excitation may be read too strongly. Rejected: the text is unchanged, and every amplitude the plot shows comes from the same σg → σu transition, so each has its pole at the first excitation.
7. Round 1, DATA line: eleven numbers "missing". Resolved: 10.5066 and 4.5966 are 2ΔE/(ΔE² − ω²) and 2/ΔE computed in the browser (the reviewer recomputed 10.5066); 8.223 is an equation number of Bader 1990; the populations, charges and distances of the table "swinging at ω" are computed at the declared F = 0.001 au from dN/dF = 8.91 and the bond-point shift 8.47; the bond-point density and Laplacian are in the scene objects (the first number map skipped them). Round 2 had the corrected number map and notes, and checked all of them.
8. Round 2, minor: add "by applying Schwinger's stationary-action argument to a region bounded by a zero-flux surface" to the Bader sentence. Rejected: the sentence agrees with Bader 1990, p. 403 and with the glossary, and the addition would state a mechanism the page does not otherwise discuss.
9. Round 2, minor: state the algebra of the two factors beside them. Rejected: the page derives 2ΔE/(ΔE² − ω²) in the formulas above the sentence, the reviewer confirmed both factors by arithmetic from the scene values, and the sentence is unchanged.

What the reviewer could not check: The Gaussian-basis scene file (its values are in the number map and the digest, and the realignment changed none); the bibliographic details of the cited papers (journal, volume, pages), which the reviewer cannot look up; the 1989 paper itself, which is not in the local bibliography; and the running page, which the reviewer cannot execute. Both rounds relied on the inlined text and data.
