# Scientific review of the H₂⁺ and HD⁺ flagship pilot

Review date 2026-12-08. Scope is the frozen 1.9.0 projected pilot on the
bounded moving electron-marginal patch.

## Mathematics

The two-argument Dirac identity was independently re-derived with
\(q=(i\partial_t-H)\psi\) and \(q_w=(i\partial_t-H)w\).
Hermiticity of the multiplication terms and the first-order differential
kinetic term give the real polarized density and current and the source
\(\operatorname{Im}(w^\dagger q+\psi^\dagger q_w)\). For
\(w=-i\partial_z\psi\) the product rule gives
\([p_z,H]\psi=-i(\partial_z V)\psi\) and the force
\(-\rho\partial_z V\). The moving-domain integration supplies a signed
surface term \(-v_nf\) alongside the outward current. Replacing the
spectral action with the spatial Dirac operator changes the momentum
source by \(-\operatorname{Im}(w^\dagger D+\psi^\dagger p_zD)\), where
\(D=H_{\rm spatial}\psi-H_{\rm spectral}\psi\).

## Numerical record

The release archive preserves both seven-site, twelve-spinor, three-level
states and their link matrices, along with signed cap and face ledgers.
The charge raw balances are \(-7.81192\times10^{-5}\) and
\(-7.89218\times10^{-5}\) electrons on the eight-panel rule. With the
spectral equation source the two charge remainders are
\(-6.10\times10^{-10}\) and \(-5.74\times10^{-10}\) electron.
The spectral clamped energy source leaves \(-3.23\times10^{-11}\)
and \(-1.53\times10^{-11}\) hartree. The twelve-panel H₂⁺ axial
remainder with the spatial operator is \(-1.99\times10^{-10}\) atomic
units. For HD⁺ the sixteen-panel spatial correction is
\(-4.69846\times10^{-8}\) atomic units and the remaining axial
balance is \(+2.81\times10^{-10}\). The accumulated Cauchy–Schwarz
value is a quadrature-sampled bound.

From the archived ordinary top currents and top sweeps, the fractions
\(F_{\rm sweep}/(F_{\rm ordinary}+F_{\rm sweep})\) are 0.34640265
and 0.34752386. Subtracting the sweep from each full balance, with
the cap, current, and source integrals retained, gives charge
remainders of \(-0.00398019\) and \(-0.00395060\) electron.

The separate sparse Cayley replayer propagates both frozen projected
operators for 4,000 steps. It reproduces the archived complex coefficients
at 26 checkpoints per ion within \(1.60\times10^{-13}\) and reassembles
the archived regional ledgers from cap and face terms. Source hashes,
effective operators, and sampled quadrature reports are included in the
[release archive](../site/assets/flagship-h2p-hdp/aim-flagship-pilot-h2plus-hdplus.tar.gz).

## Prior art and claim boundary

The [MC-QTAIM reference](https://arxiv.org/pdf/2204.09604#page=18)
defines the inversely mass-scaled sum over the one-particle densities.
The [relativistic AIM reference](https://pubmed.ncbi.nlm.nih.gov/40626476/)
addresses relativistic basin definitions. This pilot compares driven
electron-marginal moving regions in a separate finite model. The measured
momentum is clamped canonical momentum and the reported transverse
Maxwell check is mode-specific. The claims are limited to the directed
nuclear coordinate, one retained mode, and short patch. Box occupation
is a finite-basis diagnostic. Asymptotic channels and the complete moving
action are assigned to flagship-followup.


---

## Realignment (2026-12-11)

- **Scope:** the page is realigned to the 1.11.0 message. It names the field of the partition (the relativistic electron marginal Γe = ψ†ψ, the electron number density J⁰ of the selector postulate, in the directed molecular frame of the model) and says that the ledger is a balance law for any region whose boundary moves regularly, so that the selector field and not the balance law gives the region. It does not claim that the moving patch is an atom in the sense of the determination theorem, because the nuclear separation is a quantum coordinate and the choice of frame for moving nuclei is not settled.
- **Classification:** content and framing (one added paragraph, two changed sentences, three changed section headings).
- **Baseline:** `sha256: 538c2516dbccc574e456445d0a62a8b02ed7b1ac29ce9fce178b46ab48a73572` (the page at commit 56981f8).
- **New page:** `site/articles/flagship-h2p-hdp.html`, `sha256: 9f81cba4843cd1475cfba4928795ea357f4bc3b5611a6a8fd45f0377209d7162`.
- **Review:** the full reviews of this realignment are recorded in the sections "Full review (2026-12-11)" that follow it, when there are any. The status in `site.json` is for the coordinator to set at merge.
- **Author's checks (not independent):** the page parses under `xml.etree.ElementTree`; `python3 tools/build_site.py --preview` reports 0 problems; the numeric tokens of the visible text are identical before and after (123 each); the join check found 0 joins. The page has no Pauli surface, so the coordinator's note on the Pauli and Gordon surfaces needs no change here. A second comparison, on the text nodes with all tags removed (so that numerals inside MathML are included), gives the same result.

### Codes and their names

The page uses no lettered surface or postulate code, so no code is renamed.

### Changes

- "At each time, the pilot selects the instantaneous top surface from the electron-marginal zero-flux condition" becomes "takes the instantaneous top surface from the zero-flux condition of the electron marginal, the selector field".
- "The spatial partition uses the relativistic electron marginal Γe = ψ†ψ" gains ", the electron number density J⁰ of the selector postulate, taken in the directed molecular frame of the model".
- A paragraph after the ledger: the ledger holds for any region whose boundary moves regularly, so it does not choose the region; the selector field does; the patch is the region this selector gives in the directed frame of the model, and the page does not claim that it is an atom in the sense of the determination theorem.
- Headings and the section list: "Two ions, one matched protocol" becomes "The two ions and the matched protocol"; "From an axial point to a moving region" becomes "The moving surface and its balance law"; "flagship-followup" becomes "Planned follow-up" (the anchors are unchanged).

### Open items

- `site.json` carries this page's card, which speaks of a "reproducibility-first paired pilot"; the phrase is a slogan under the writing rules. The author proposes a replacement in the report to the coordinator.


---

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 2.
- **Final verdict:** PASS in round 2 (no blocker and no major finding). Round 1 also returned PASS, with two minor findings, which were applied; round 2 read the page after those edits and returned three minor remarks that ask for no change.
- **Page read by the final round:** `site/articles/flagship-h2p-hdp.html`, `sha256: 9f81cba4843cd1475cfba4928795ea357f4bc3b5611a6a8fd45f0377209d7162` (the hash that the driver printed for the inlined file). It is the page in the commit. Round 1 read `sha256: ddcbb189aa71f768f59c84d35437bd08a92ee918552e7b0d03d5a9f18332a7ff`, the page before the two edits.
- **Method:** the driver `build/review-packages/wlai/pagereview.wl` with model gpt-5-mini, through the review guard. The package was slimmed to the prompt, the page (HTML and a flattened text copy), the diff of the flattened texts before and after the realignment, this record, the author's brief, the three notes on the archive, and, as shared files, the glossary, the repository's writing rules and the register of postulates. Round 2 also had the findings of round 1 with their dispositions, and the diff between the two pages. The reviewer could not run code.

| Round | No. | Severity | Finding | Disposition |
|---|---|---|---|---|
| 1 | 1 | minor | The meta description says "A reproducibility-first paired ... pilot"; "reproducibility-first" is a slogan (it was not in the diff: the phrase predates the realignment). | Applied: the meta description now begins "A paired H₂⁺/HD⁺ Dirac–radial pilot reports ...". The `site.json` card carries the same phrase; the proposal to drop it is in the author's report to the coordinator. |
| 1 | 2 | minor | "Γ_e = ψ†ψ, the electron number density J⁰ of the selector postulate, taken in ..." could be read as naming two fields. | Applied: "Γ_e = ψ†ψ (the electron number density J⁰ of the selector postulate), taken in the directed molecular frame of the model". |
| 2 | 1 | minor | Confirms that the sentence of round 1, finding 2, is clear as edited. | No change. |
| 2 | 2 | minor | Confirms that the added paragraph on the ledger and the selector matches the message and does not claim an atom in the sense of the determination theorem. | No change. |
| 2 | 3 | minor | Could not check that the link `../glossary/#determination` resolves to the intended section; suggests checking in a preview build. | Checked: the glossary has `id="determination"` (the section "Determination of the atoms"), and the preview build reports 0 problems. No change. |

- **What the reviewer could not check:** the replay of the archive, the hashes and the numerical provenance (it cannot run the replayer or compute hashes), the live link targets, and the author's build and lint scripts. It found the moving-domain ledger, the commutator and the momentum-source expressions consistent with the archive notes and with the earlier review record, no number changed, and the message on the action and the selector as the brief requires.
- **Gemini recheck:** not needed. No mathematics changed on this page; the added paragraph is a statement of scope.
