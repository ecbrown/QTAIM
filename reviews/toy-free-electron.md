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

Rounds: 2. Final verdict: PASS, no blocking finding, "DATA: all data available". The final round read `PAGE-new-built.html` (the page as built from the research source with the edits above), sha256 `926bb74470e945ba77f9b5c617e6db66668ae3649738d76944213eafe258026c`, and `PAGE-TEXT-new.txt` (its visible text after the scripts ran), sha256 `c63b3fe6293cc3ff600530558fe04f898e764a2aae5e69eceee0fd0ee89efdfa`. The page was not edited between the rounds (the same two hashes in both). Round 2 repeated round 1 with the scene data inlined in full and a number map added: round 1 could not check one number (the largest finite-difference gap, 1.2e−8) from the abbreviated data digest. The realignment added no equation and changed no derivation, so no second read is needed.

Findings and dispositions:
1. Round 1, minor: the identity ρ″ = 4(V − E)ρ at a critical point is stated without its hypothesis (a real state, ρ > 0). Correct as an observation; not applied. The sentence predates the realignment, the realignment may not change a claim, and for the state on the page, ψ = Ai(z), which is real, at the maxima, where ρ > 0, the identity holds. The same identity stands without its hypothesis in other toy pages (toy-barrier-box, toy-harmonic) and is reported to the coordinator. On h2p-tunnelling, where the sentence is general ("at every critical point of ρ") and the reviewer called it blocking, the hypothesis was added.
2. Round 1, minor: name "the electron density" and add "(Bader 1990)" to the new sentence. Rejected: the page's reference list has no entry for Bader 1990 and the realignment may not add a reference; "density" is the page's own term for ρ.
3. Round 2, minor: "Bader Lagrangian density" is not a glossary term. Rejected: the phrase is in text the realignment did not change.
4. Round 2, minor: "picks out nothing" is informal; proposed "the zero-flux condition therefore selects no basin". Rejected: the verb phrase is kept from the original sentence ("picks out nothing here") and the lede of the page says that no subsystem is "singled out"; the proposed wording would make the zero-flux condition the selector, which is what the page now avoids.
5. Round 2, minor: the SciPy version is not recorded. True (the scene provenance names the computing script and the research-code commit, and the page names SciPy, without a version). Not changed, because the version is not known to the page. Noted for the research code.
6. Round 2, minor: run-together words ("Wavethe", "densityWith"). Rejected: an artifact of flattening the text content of the page, which has no whitespace between elements; the built page has separate elements, and the join check found no new join.

What the reviewer could not check: Round 1: the largest-gap value, which the abbreviated digest could not give. Round 2 says it checked it but shows no computation, so it was recomputed here from the full scene: the largest |4(V − E)ρ − ρ″| over the six maxima is 1.197e−8, the six maxima all have V − E < 0, and the nodes and maxima printed on the page match the scene (the number map lists all six matches). Both rounds: the reviewer cannot run commands, so it did not execute the page; it checked the Becke and Edgecombe citation from its own knowledge, not from the source; round 2 also lists Bader 1990 among the citations it verified, but the page does not cite that book; and it could not check the SciPy version.

## Full review (2026-12-12): Wolfram AI gpt-5.4

- **Reader and text:** Wolfram AI, gpt-5.4 (review server), 2026-12-12; readable text of the page as the browser shows it on load, sha256 `4dd586279d061c73b7c18175ea75ff46de98c62f6836c299b6f70540139127ad`. Research source sha256 `ae6bc4c716bed9da5f08b860502a6213a3d048729844a24b3ea8e571d14be379`; edits list now 3 entries (was 2), sha256 (compact JSON, UTF-8) `8cc648c623d7338c027bc052053d569e5099d6f1f8fcd988388fb18ca6b00858`. The package held the page as a browser shows it on load (readable text, scripts run), the reduced scene, gate and agreement data, the rules (AGENTS.md "What QTAIM is", "Writing", "The site", the proof-status rule), the register of postulates; no earlier review.
- **Verdict as returned:** CHANGES REQUIRED (2 findings, both marked blocking). **Re-derived:** the plane-wave Lagrangian and the equalities G = K = k^2 rho/2, the Airy problem and its turning point, rho'' = 4(V - E) rho + 2 psi'^2. **Numbers:** F, E, the nearest maximum, V - E, the first three nodes and the counts of maxima and nodes were in the package and agree; the check-table gap 1.2e-8 was not traceable in the reduced data (the earlier record: the author recomputed 1.197e-8 from the full scene), and no number of the page changed. **Citations:** "Bader 1990", the Becke-Edgecombe record and the source list could not be checked. **Not checked:** figures, run-time behavior, SciPy, the cited literature.
- **Findings and dispositions:**
  1. [blocking] "The one-dimensional identity at a critical point, rho'' = 4(V - E) rho" fails at nodes (rho'' = 2 psi'^2 there). Applied (the correction ruled at the site merge): "at a critical point where rho > 0 ... for a real stationary state".
  2. [blocking] heading "The Free Electron: No Structure, Until a Field Gives It Some" is clever. Rejected: it states the result of the page.
- **Focused read** (gpt-5.4, same day, on the changes and the rejections; readable text sha256 `5a07eb25806986716520140e4aaf7befc2dcdd3aa6ac3b5f508041b5bc10f950`): CHANGES REQUIRED as a line; item 1 correct; the heading is repeated as a finding marked non-blocking (proposed: "The Free Electron Reference").
- **Status:** passed (the last read has no blocking finding; the heading finding is non-blocking and left to the maintainer).
