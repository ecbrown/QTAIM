# Independent Review: `toy-free-electron` ("The free electron")

- **Page:** `tools/research/web/toy-free-electron.html` (`slug: toy-free-electron`)
- **Computation & Scene:** `tools/research/toys_1d.py`, `build/papers/toys-2026-11-30/scene-free-electron.json`, `agreement-free-electron.json`
- **Reviewed `rfwb` Commit:** `698e6b2` (scene data `ec305e3`)
- **Verdict:** **passed**

## 1. Derivations & Numerical Checks

- Verified uniform plane-wave density ($G - K = 0$ pointwise, zero flux everywhere, no subsystem boundaries) and uniform-field Airy eigenstate $\mathrm{Ai}((2F)^{1/3}(x - E/F))$ whose critical points all lie in the classically allowed region $V - E < 0$ with $\rho'' = 4(V - E)\rho$ verified at all six maxima, plus `agreement-free-electron.json` (`pass: true`).

## 2. Findings & Remediation (`698e6b2`)

- Replaced unverified note with verified citation (`Becke & Edgecombe, J. Chem. Phys. 92, 5397, 1990 [record]`) and neutral opening substitution in `site.json`.

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0 (the calculation; the action and its balance laws; the selector and the atoms; the atomic properties). Content or framing changed: The sentence "Zero flux, the condition that defines Bader's atoms, picks out nothing here" now says that Bader's atoms are the basins of the density's gradient flow, that a uniform density has no gradient and so no basins and no atoms, and that zero flux picks out nothing.

- Edits: 2 entries in the page's `edits` list in `site.json` (0 earlier, 2 new), applied to `tools/research/web/toy-free-electron.html` of the research code (rfwb 5b9c3c4; source sha256 `ae6bc4c716bed9da5f08b860502a6213a3d048729844a24b3ea8e571d14be379`).
- Edits-list sha256 (compact JSON, UTF-8): `94d8b3afdb9744d7e9757cb297a71be0f236c371f8fa22452867684bcde8d6e0`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: full review by the Wolfram AI (below). The page status is unchanged.

### Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

Rounds: 2. Final verdict: PASS, no blocking finding, "DATA: all data available". The final round read `PAGE-new-built.html` (the page as built from the research source with the edits above), sha256 `926bb74470e945ba77f9b5c617e6db66668ae3649738d76944213eafe258026c`, and `PAGE-TEXT-new.txt` (its visible text after the scripts ran), sha256 `c63b3fe6293cc3ff600530558fe04f898e764a2aae5e69eceee0fd0ee89efdfa`. The page was not edited between the rounds (the same two hashes in both). Round 2 repeated round 1 with the scene data inlined in full and a number map added: round 1 could not check one number (the largest finite-difference gap, 1.2e−8) from the abbreviated data digest. The realignment added no equation and changed no derivation, so no Gemini recheck is needed.

Findings and dispositions:
1. Round 1, minor: the identity ρ″ = 4(V − E)ρ at a critical point is stated without its hypothesis (a real state, ρ > 0). Correct as an observation; not applied. The sentence predates the realignment, the realignment may not change a claim, and for the state on the page, ψ = Ai(z), which is real, at the maxima, where ρ > 0, the identity holds. The same identity stands without its hypothesis in other toy pages (toy-barrier-box, toy-harmonic) and is reported to the coordinator. On h2p-tunnelling, where the sentence is general ("at every critical point of ρ") and the reviewer called it blocking, the hypothesis was added.
2. Round 1, minor: name "the electron density" and add "(Bader 1990)" to the new sentence. Rejected: the page's reference list has no entry for Bader 1990 and the realignment may not add a reference; "density" is the page's own term for ρ.
3. Round 2, minor: "Bader Lagrangian density" is not a glossary term. Rejected: the phrase is in text the realignment did not change.
4. Round 2, minor: "picks out nothing" is informal; proposed "the zero-flux condition therefore selects no basin". Rejected: the verb phrase is kept from the original sentence ("picks out nothing here") and the lede of the page says that no subsystem is "singled out"; the proposed wording would make the zero-flux condition the selector, which is what the page now avoids.
5. Round 2, minor: the SciPy version is not recorded. True (the scene provenance names the computing script and the research-code commit, and the page names SciPy, without a version). Not changed, because the version is not known to the page. Noted for the research code.
6. Round 2, minor: run-together words ("Wavethe", "densityWith"). Rejected: an artifact of flattening the text content of the page, which has no whitespace between elements; the built page has separate elements, and the join check found no new join.

What the reviewer could not check: Round 1: the largest-gap value, which the abbreviated digest could not give. Round 2 says it checked it but shows no computation, so it was recomputed here from the full scene: the largest |4(V − E)ρ − ρ″| over the six maxima is 1.197e−8, the six maxima all have V − E < 0, and the nodes and maxima printed on the page match the scene (the number map lists all six matches). Both rounds: the reviewer cannot run commands, so it did not execute the page; it checked the Becke and Edgecombe citation from its own knowledge, not from the source; round 2 also lists Bader 1990 among the citations it verified, but the page does not cite that book; and it could not check the SciPy version.
