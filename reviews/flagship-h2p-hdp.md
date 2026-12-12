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
- **New page:** `site/articles/flagship-h2p-hdp.html`, `sha256: 9ff8baee2321a73f05fdb5a2dba9e60f27bd6150fc6fb1d97dc61227b7f25945`.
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

---

## Full review (2026-12-11): Codex gpt-6-astra ultra

- **Rounds:** 1 of 2. Round 2 could not run: the Codex quota was exhausted (exit code 75, "try again at Dec 18th, 2026 10:23 PM"), and the maintainer's standing instruction is that no review waits. The follow-up read that takes its place (the Wolfram AI, focused on what changed since this reader) is recorded in the next section.
- **Verdict of round 1:** CHANGES REQUIRED, 6 findings (2 major, 4 minor).
- **Page read:** `site/articles/flagship-h2p-hdp.html`, `sha256: 9f81cba4843cd1475cfba4928795ea357f4bc3b5611a6a8fd45f0377209d7162`, the page of the previous commit.
- **Method:** `build/review-packages/codex_submit.sh` (model gpt-6-astra, reasoning effort ultra, read-only) on a scratch copy that held the page, its baseline from commit 56981f8 and the diff, the author's realignment section (without any later review section), the brief, the glossary, the writing rules, the register of postulates, the two linked pages, the archive tarball and the three notes on the archive. The reviewer extracted the archive and ran its checks.

| No. | Severity | Finding | Disposition |
|---|---|---|---|
| 1 | major | "The patch is the region that this selector gives" claims too much: the selector supplies the moving top; the floor and the cylinder are fixed boundaries chosen apart from it (the archived plotting source). | Applied. The paragraph now says that the zero-flux construction of the electron marginal supplies the moving top, that the fixed floor and cylinder complete the bounded integration patch, that the construction is stated in the directed frame of the model, and that the patch is not claimed to be an atom under the determination theorem. |
| 2 | major | The marginal density and the force density need explicit sums over the channels: the archive defines the marginal as a sum over nuclear sites and mode occupations, and the clamped potential is that of each site. (The wording predates the realignment.) | Applied, with one change of the letters. The page now writes Γ_e as the sum over sites i and occupation levels k of ψ_ik†ψ_ik (the archive's note writes the second index n; the page keeps k because n is the outward normal here, and says so). The identities of the section are stated channel by channel, the force density is the sum of −ψ_ik†ψ_ik ∂_z V_i with V_i the clamped nuclear potential of site i, and the source difference is summed over channels with D_ik per channel. The archive's note writes one V, which is the special case of a potential that does not depend on the site; the archive's replay script does not build the operators, so the page defines V_i and claims no more. |
| 3 | minor | The J⁰ added to the density paragraph adds the numeral 0 (123 numeric tokens before, 124 after). | Applied by the replacement of finding 2: the parenthesis now reads "the electron number density used by the selector postulate", with no numeral. The recorded check of the earlier round (123 each) did not count a numeral inside a symbol name; the check now counts it, and the final page again has 123 numeric tokens, as the baseline. |
| 4 | minor | "Zero-dimensional trace" and "two-dimensional curve" confuse the dimension of the object with that of the view. | Applied: the axial intersection is a point at each time (zero-dimensional); following it in time gives the trace; in a meridional plane the surface appears as a curve; rotating the curve about the axis gives the surface in three dimensions. |
| 5 | minor | The caption says "signed surface speed distinguished"; the archived figure marks the outward normal and the swept strip. | Applied: "with its outward normal and swept strip marked". Source: `figures/plot_moving_wall_views.py` of the archive (the labels 'Outward normal' and 'Swept strip'). |
| 6 | minor | The archived comparison figure carries the word "wall" in four display labels ("moving-wall interval", "Wall panels", "Wall radius", "Wall window"). | Not applied. The labels are in the archive's figure files (`isotope-comparison.png`, `.pdf`) and in its plotting source (`plot_isotope_comparison.py`, lines 148, 157, 186 and 265); regenerating them changes the frozen archive and the hashes in its manifest. Open: reported to the coordinator. |

- **What the reviewer checked:** the marginal by tracing over the channels; the moving-domain balance and the sign of the sweep; the polarized Dirac balance and the correction −Im[…] with its sign; the Cauchy–Schwarz estimate; the sweep fractions (0.34640265159604106 and 0.34752385752254616) and the omitted-sweep residuals; 26 table cells, four replay claims and 40 further numbers against the archive; the 73 cap, face and source balances at 10⁻¹³; an independent NumPy replay of both models (4,000 steps, 26 checkpoints, differences 9.23 × 10⁻¹⁴ and 8.50 × 10⁻¹⁴); the 52 hashes of the manifest. It found no unsupported number, no table permutation and no renamed lettered code.
- **What the reviewer could not check:** the two cited primary works (no full texts, no network); regeneration of the spinor fields and quadratures from their original code (the archive holds reports, not that code); the browser layout; the SciPy replayer (SciPy was not installed; the NumPy replay took its place).
- **Open after this round:** finding 6.

---

## Follow-up read (2026-12-11): Wolfram AI, gpt-5.4, in place of the second Codex round

- **Why:** the second Codex round could not run (the Codex quota was exhausted until 2026-12-18 22:23), and the maintainer's standing instruction is that no review waits. A Wolfram AI read, focused on what changed since the Codex reader, stands in its place. Codex round 1, above, stands as recorded.
- **Model:** gpt-5.4 through Wolfram AI Access (LLMSynthesize), by way of the review server (`build/review-packages/wlai/review_submit.sh`), as the coordinator specified; no read needed the fallback to gpt-5-mini.
- **Package:** the prompt (the reader checks each finding of the Codex report against its disposition and reads every changed passage as a new reader), the page as flattened text with the passages that changed since the Codex read (flattened text and HTML with MathML), the Codex report, the author's dispositions, this record up to the Wolfram full review, the author's brief, the glossary, the writing rules, the register of postulates, and the study sources that the changes depend on. The package carries no personal name, e-mail address or path under a home directory. The reader could not run code, compute hashes or open links.
- **Page read:** `sha256: 9ff8baee2321a73f05fdb5a2dba9e60f27bd6150fc6fb1d97dc61227b7f25945`, which is the committed page.
- **Verdict:** PASS, with no finding. It found each of the five applied dispositions right (the selector supplies the moving top and the fixed floor and cylinder complete the patch; the channel sums reduce to the archive's equations when the potential does not depend on the site, and claim no more about V_i than its definition; the dimension wording; the caption; no numeral inserted) and the reason for leaving finding 6 (the word "wall" in the archived figure labels, which would change the frozen archive) sound.
- **What the reader could not check:** live link resolution and the rendered figures; the page and manifest hashes and the replay; whether a numeral outside the changed passages differs from the baseline.
- **Open:** the labels of the archived comparison figure (Codex finding 6), for the coordinator.
