# Independent review: `research-dirac-transport` page (`page.py`, `svg_fig.py`, `html_helpers.py`)

**Current state: PASS (`265/265` Wolfram Language 15 checks across four suites: `49/49` `transport`, `51/51` `gauge`, `73/73` `tied_zero`, `92/92` `h2p_mag`; `8/8` C17 B-spline magnetic runs; `0` AST study literals; `5/5` uniform-column HTML tables; two-run SHA-256 idempotency `03486046831d9d12818ac461b3aacacfeeee199f751e90da9fc8dd684ce522b4`). All findings from Pass A and Pass B below are fixed and re-verified.**

Date: 2026-12-06. Reviewed: standalone article build (`page.py`, `svg_fig.py`, `html_helpers.py`, `out/site/articles/research-dirac-transport.html`) against `~/src/rfwb-dirac-transport/tools/research/dirac_transport/` on `work/dirac-transport` at signed commit `d2fd1bb` (`scripts_modified: false` across all four `.json` result files; `scripts modified: 0` in `h2p_mag_walls.provenance`).

## Verdicts

* **`run.sh` (`check_transport.wls`, `check_gauge.wls`, `check_tied_zero.wls`, `check_h2p_mag.wls`, `h2p_mag_walls.c`): PASS (`265/265`, `0` Wolfram kernel messages).** Includes exact $O(\lambda^2)$ curved-surface normal expansion and vorticity–curvature transport ($T_{\mathbf{F}} h_1, T_{\mathbf{F}} h_2$), tilted-field spiral saddle-focus characteristics on planar and curved hyperboloid sheets, 50-digit and 3D coupled B-spline gauge-origin invariance across Surface A, S, M, and C, and tied-surface second variations across all four Dirac action–surface pairings on normalized H $2p_{1/2}$.
* **`page.py` + `svg_fig.py` + `html_helpers.py` -> `out/site/articles/research-dirac-transport.html`: PASS after remediation.** All prose numbers, equation signs, Figure 1 SVG coordinates and ablations, five HTML tables, cross-links, and provenance tags match the verified JSON and `.provenance` files with zero typed-in study literals.

## Findings from Pass A (XML/MathML/SVG, data-cell, and guardrail audit) and Pass B (mathematical and protocol audit)

| # | pass | severity | finding | status in final build (`03486046`) |
|---|---|---|---|---|
| 1 | A, B | high | Table 3 (`h2p_mag_walls.json`) masked 11 non-symmetric, nonzero susceptibility cells (`H₂⁺, F_z=0.02 · A`; `(3, 2) c=c₀ · A, S, M`; `(30, 20) c=c₀ · A, S, M` first derivatives and `A, S, M, C` second derivatives) as `— (sym)` using a naive `abs(d) < 1e-7` floor | fixed in `page.py`: replaced `tiny_floor` with exact symmetry predicates (`H2p_sym_c137` mirror symmetry and `(3, 2) c=∞` `B_z -> -B_z` symmetry for A/S/M first derivatives); all 11 nonzero cells now print exact computed relative differences (`3.3e-6` to `1.3e-4`) |
| 2 | A, B | medium | Integrated actions in `In short` item 4 and Section 4 Level 1 used calligraphic `ℒ_2` and `ℒ_D` instead of upright `L_2` and `L_D` (while Table 4 and Level 2 used upright `L`) | fixed in `page.py`: standardized all integrated regional actions to upright `sub(UL, mn("2"))` and `sub(UL, mi("D"))` |
| 3 | B | high | `In short` item 2 and Section 2 stated that any nonzero normal vorticity `n . (curl F_0) != 0` produces complex-conjugate Jacobian eigenvalues, omitting the symmetric-part anisotropy dependence | fixed in `page.py`: stated exact 2x2 discriminant condition `\|n . (curl F_0)\| > \|lambda_1^s - lambda_2^s\|` (automatic at axisymmetric bond saddles where `lambda_1^s = lambda_2^s < 0` and satisfied in all tilted-field benchmarks here) |
| 4 | B | medium | Section 4 Level 1 grouped radial `L_2` layers on Surface S (`delta L_2 != 0` in `check_tied_zero.wls`) alongside angular layers tested under `delta S = 0` | fixed in `page.py`: explicitly distinguished unrestricted-first-variation radial `L_2` layers from `delta L_2 = 0` angular boundary layers |

## Final verification checklist

1. `tools/research/dirac_transport/run.sh` on signed commit `d2fd1bb`: exit `0`; `transport` `49/49` (`worst rel 1.6678468823e-20`), `gauge` `51/51` (`worst rel 8.61498972739e-37`), `tied_zero` `73/73` (`worst rel 2.43890584486e-14`), `h2p_mag` `92/92` (`worst rel 0.000400793386101`); `scripts_modified: false` and `scripts modified: 0`; `0` Wolfram kernel messages across all four `.log` files.
2. Two consecutive runs of `python3 -W error page.py`: exit `0`, `0` warnings, identical `77,652`-character (`79,553`-byte UTF-8) output (`sha256=03486046831d9d12818ac461b3aacacfeeee199f751e90da9fc8dd684ce522b4`).
3. XML/MathML/SVG/editorial audit: `179` standalone-valid `<math>` blocks, `1` standalone-valid `#rrggbb`-only `<svg>` block (`0` `var(--...)`, `0` ASCII `_`/`^`, visually inspected at 200 DPI via `rsvg-convert` with zero overlapping labels), `5/5` uniform-column `<table>` elements, `0` bare `<mi>𝒢</mi>`, `0` upstairs `BO`, zero occurrences of the forbidden boundary noun in visible text, `100%` bidirectional author-year citations (`8` author-year entries), and `0` forbidden vocabulary tokens.


---

## Realignment (2026-12-11)

- **Scope:** the page is realigned to the 1.11.0 message. Every lettered surface type is named and listed best first. The four action–surface pairings are described as test cases that do not choose the atom: the action supplies balance laws for every region, and the selector postulate takes J⁰.
- **Classification:** content and framing (a definitions paragraph before the summary, a remark after the three-level hierarchy, and a sentence that the first three sections use no action).
- **Baseline:** `sha256: 909acedf1dcdaf281c6c6ba010fbfcf80107576ba6ddc7d9926a06bb6cd93a07` (the page at commit 56981f8).
- **New page:** `site/articles/research-dirac-transport.html`, `sha256: 29f1c77f15924525a6027e02af8f19fd8063c3d9c43ac72e4569e88394953ee1`.
- **Review:** the full reviews of this realignment are recorded in the sections "Full review (2026-12-11)" that follow it, when there are any. The status in `site.json` is for the coordinator to set at merge.
- **Author's checks (not independent):** the page parses under `xml.etree.ElementTree`; `python3 tools/build_site.py --preview` reports 0 problems; the numeric tokens of the visible text, with code-like names masked, are identical before and after (1116 each, once the check reads the numerals inside MathML as well; a second check on the text nodes with all tags removed gives the same result); the join check found 0 joins; every permuted table was compared with the old table by label and data (the multisets of label-and-data rows agree after renaming); no `Surface [A-Z]` (other than "Relativistic Surface Transport" and "Curved-Surface Normal Tilt"), `QTAIM` or "centre" remains. The page has no Pauli surface, so the coordinator's note on the Pauli and Gordon surfaces needs no change here.

### Codes and their names

| Old code | New name | What the old code denoted on this page | Symbol subscript kept |
|---|---|---|---|
| Surface A | the J⁰ surface | zero flux of ∇J⁰ (nuclear-frame number density) | A (r_A) |
| Surface M | the modulus surface | zero flux of ∇\|J\| (modulus of the number four-current) | M |
| Surface S | the scalar-density surface | zero flux of ∇(ψ̄ψ) | S (r_S) |
| Surface C | the Gordon surface | zero flux of the Gordon polarization P(A), a flow with curl | C (r_C) |

Order on the page, best first, in the order of the one-electron surfaces page (criteria met, most first); on this page the first three are gradient selectors and the Gordon surface is not.

### Other changes

- The four action–surface pairings are listed best first by surface: A_g on the J⁰ surface, L_D on the J⁰ surface, L_2 on the scalar-density surface, −S_E on the Gordon surface (fixed and self-consistent E(λ)). The 20 rows of the verification table follow that order; the rows of the gauge-origin table and of the susceptibility table run J⁰, modulus, scalar-density, Gordon.
- The cell labels "A", "S", "M", "C" of the susceptibility table become the surface names.
- "the off-shell Gordon surface residual" becomes "the off-shell surface residual of the Gordon identity", so that "Gordon surface" keeps one meaning.
- "QTAIM" becomes "AIM" (title suffix, footer, the hierarchy and the stability sentences). "centre" becomes "center". "cleanly" is dropped.

### Added text, for the reviewer to check

1. A paragraph before the summary: the action supplies balance laws for every region and does not choose among the surfaces; the selector postulate takes J⁰; the four names; the best-first order; the first three sections concern the zero-flux surface of any selector flow and use no action, and the fourth section pairs actions with surfaces as test cases.
2. A paragraph after the three-level hierarchy: a pairing joins an action with the zero-flux surface that each trial state carries as its boundary; the four pairings are test cases, and the action does not choose the atom.
3. In section 4, the radii r_A, r_S and r_C are said to be those of the J⁰, scalar-density and Gordon surfaces. In section 2, "such as Surface C (P(A))" becomes "such as the Gordon polarization (P(A)), whose zero-flux surface is the Gordon surface".

### Open items

- `site.json` gives this page the title "How does a relativistic zero-flux surface move, twist, and respond to a magnetic field?", which already differed from the page's heading ("How do relativistic zero-flux surfaces transport under tilted magnetic fields and non-gradient spin selectors?"); its card speaks of "convective-current geometry", which the page does not treat. Proposals are in the author's report to the coordinator.
- The out-of-repository generator still emits the old codes; the committed HTML is now the source.


---

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 2.
- **Final verdict:** PASS in round 2 (no blocker and no major finding). Round 1 also returned PASS, with three minor findings (one applied, two rejected); round 2 read the page after the one edit and returned two minor findings, both rejected.
- **Page read by the final round:** `site/articles/research-dirac-transport.html`, `sha256: 058df758de8b292dfe5b3649c087a0113c6d9552eeec76d2cf2a5b84017c0367` (the hash that the driver printed for the inlined file). It is the page in the commit. Round 1 read `sha256: e96740506e2dd5d98b38117f4eb1e48024edbd768581186d0938843d5fb600fd`, the page before the edit.
- **Method:** the driver `build/review-packages/wlai/pagereview.wl` with model gpt-5-mini, through the review guard. The package was slimmed to the prompt, the page (HTML and a flattened text copy), the diff of the flattened texts before and after the realignment, this record, the author's brief, a flattened copy of the baseline Dirac surfaces page (cited for the action-surface pairings) and the scorecard of the one-electron page (the source of the order), and, as shared files, the glossary, the repository's writing rules and the register of postulates. Round 2 also had the findings of round 1 with their dispositions, and the diff between the two pages. The reviewer could not run code.

| Round | No. | Severity | Finding | Disposition |
|---|---|---|---|---|
| 1 | 1 | minor | The caption "... direct moved-surface quadrature vs TF surface transport ..." uses "TF" without introducing it; proposes "T_F (surface-transport operator) surface transport". | Rejected. The reviewer read the flattened text, which drops subscripts. The HTML has the symbol T with the subscript F in bold (`<i>T</i><sub><b>F</b></sub>`), the same symbol as the page's operator T_F (defined in the sections on surface transport and written there in MathML). It is a mathematical symbol, not a protocol code, and the caption already names it ("surface transport"). Round 2 did not raise it again. |
| 1 | 2 | minor | The sentence that defines the modulus, scalar-density and Gordon surfaces uses elliptical clauses ("the scalar-density surface that of ψ̄ψ"); proposes a parallel sentence. | Applied: "The modulus surface is the zero-flux surface of the invariant modulus \|J\| of the number four-current; the scalar-density surface is the zero-flux surface of ψ̄ψ; and the Gordon surface is the zero-flux surface of the Gordon polarization P(A), a flow with curl." |
| 1 | 3 | minor | The same "TF" shorthand in the table heading (a repeat of finding 1). | Rejected, for the reason given for finding 1. |
| 2 | 1 | minor | The flattened text of "In physical two-center B-spline eigenstates (R = bohr for H₂⁺ and (3, 2); R = bohr for (30, 20))" lacks the values of R, which the HTML has (2.0 and 0.20). | Rejected as a page finding; it is a fault of the author's flattening tool, which dropped numerals written as bare text inside MathML (here `<mo>=</mo>2.0`). The page has the values, in the old page and in the new page alike. The tool is corrected, and a second numeric comparison on the text nodes with all tags removed finds no numeral changed on any of the five pages. |
| 2 | 2 | minor | The same loss for "B_z = 0.08 a.u." in the flattened text. | Rejected, for the reason given for finding 1 of round 2. |

- **What the reviewer could not check:** the numerical reproducibility of the computed values and the hashes recorded for the study scripts (it cannot run the Wolfram Language or the B-spline code), the build tools, the live cross-links and the cited published works. It found the four renamed surfaces, the definitions, the order, the message on the action and the selector, the spelling and the subscripts consistent with the brief, the rows of the permuted tables under their new labels, and no change of a number.
- **Gemini recheck:** not needed. The changes are names, order, a definitions paragraph and a remark that the action pairings are test cases; no mathematics changed.

---

## Full review (2026-12-11): Codex gpt-6-astra ultra

- **Rounds:** 1 of 2. Round 2 could not run: the Codex quota was exhausted (exit code 75, "try again at Dec 18th, 2026 10:23 PM"), and the maintainer's standing instruction is that no review waits. The follow-up read that takes its place (the Wolfram AI, focused on what changed since this reader) is recorded in the next section.
- **Verdict of round 1:** CHANGES REQUIRED, 9 findings (5 major, 4 minor). Five of the nine concern statements that predate the realignment.
- **Page read:** `site/articles/research-dirac-transport.html`, `sha256: 058df758de8b292dfe5b3649c087a0113c6d9552eeec76d2cf2a5b84017c0367`, the page of the previous commit.
- **Method:** `build/review-packages/codex_submit.sh` (model gpt-6-astra, reasoning effort ultra, read-only) on a scratch copy that held the page, its baseline and the diff, the author's realignment section (without any later review section), the brief, the glossary, the writing rules, the register of postulates, the three linked pages, and the study's scripts and results.

| No. | Severity | Finding | Disposition |
|---|---|---|---|
| 1 | major | Normal vorticity is not the Frobenius scalar, and a zero-flux sheet is tangent to the integral curves, not orthogonal to them. | Applied. Section 2 now says that normal vorticity controls the antisymmetric part of the tangential Jacobian, that P·(∇×P) ≠ 0 obstructs surfaces orthogonal to P wherever P is nonzero, that it does not obstruct zero-flux sheets (P·n = 0 makes P tangent to them, so its integral curves lie in them), and that such a sheet continues to exist order by order. Summary item 2 calls the Frobenius condition a separate test. The author re-derived the point with P = (−y, x, 0). |
| 2 | major | A nonzero curl does not by itself give complex eigenvalues; attraction needs a negative trace. | Applied. The eigenvalues are λ = (s₁+s₂)/2 ± ½√((s₁−s₂)² − w²) with w = n·(∇×F₀) (re-derived by the author); the lede, which stated the spirals as a consequence and closed with "complete the relativistic stability and response bridge", is now two neutral questions; summary item 2 gives the condition, says that the trace is negative in the benchmarks studied, and so the characteristics spiral toward the saddle-focus there. |
| 3 | major | The Landau paragraph attributes the bound 1.40 × 10⁻⁴⁰ to the Zeeman source alone; the check compares the whole divergence identity. | Applied. In `check_gauge.wls` the comparison is ∇²J⁰/2 − 2∇·P − ε Im(…) (the derivative cross term) against B·(ψ†Σψ) at 10⁻³⁰, and the reported bound is 1.40368743853928781179 × 10⁻⁴⁰. The page now says that the magnetic divergence identity, including both the cross term and the Zeeman source, holds to that bound. |
| 4 | major | The self-consistent eliminated family is not a straight four-spinor family. | Applied. In `check_tied_zero.wls` the large component is straight (φ_λ = w_λ φ₀) and χ_λ is eliminated again with E(λ), so ψ₂ ≠ 0 there. The page now says "straight families of the independent field (ψ₂ = 0 for the four-spinor actions; the large component is straight for the eliminated action)". |
| 5 | major | Several "relative differences" are scaled error bounds: `dtCompare` divides the bound by max(1, max\|formula\|). | Applied. The labels of the summary, of the transport table and of the verification table now read "scaled error bound"; the numbers are unchanged. A paragraph after the verification table defines the bound, says that the B-spline suite first divides both values by the magnitude of the direct result (with a floor; `check_h2p_mag.wls`), so that its entry is a relative difference, and that the susceptibility table reports \|transport − direct\|/\|direct\|. The author recomputed the susceptibility columns from `h2p_mag_walls.json` (for example (3,2), c = c₀, J⁰ surface: 3.40 × 10⁻⁶ and 5.71 × 10⁻⁵; Gordon surface of (30,20): 4.01 × 10⁻⁴, the figure of the verification table). |
| 6 | minor | Local uniqueness of the transport solution is presented as established stability. | Applied. The second-variation page marks the reading "proposed". Summary item 4 now says that the local response is determined by the transport equation with the invertible operator T_F and that reading this as boundary stability is put forward (tag "proposed"); Level 3 is renamed "Local surface response"; the caption of the hierarchy no longer says "stability". |
| 7 | minor | "Strictly quadratic" exceeds what the symmetry shows. | Applied: "have no linear magnetic population response". |
| 8 | minor | Undefined symbols: M, the large and small components, N_X, N_C and the Kramers signs. | Applied: M = c²/(E + 2c² − V) with E measured from the rest energy and V the scalar potential energy, ψ = (φ, χ)ᵀ, N_X as the population bounded by the surface X, N_C for the Gordon surface, and the signs in N_{X,(±)} as the Kramers partners. |
| 9 | minor | An opening parenthesis is not closed in section 2. | Applied. The baseline page had the same fault. |

- **What the reviewer checked:** the normal-graph expansion and the curvature and vorticity terms; the swept-observable formula; the diagonalization of the tangential Jacobian; the small-component Gordon formula, the gauge-origin phase, the off-shell Gordon identity and the magnetic divergence identity; the Landau benchmark; the tied-variation reductions; all 60 rows of the five tables; 320 numerical entries against the results and scripts (all match); the 179 MathML blocks and the SVG, which are unchanged; the four JSON provenance records and the C record; the 265 of 265 total.
- **What the reviewer could not check:** the link to the multivector page (not in its package; the page exists in the site); primary publications and bibliographic records; the git commit membership and clean tree of the archived runs.

---

## Follow-up read (2026-12-11): Wolfram AI, gpt-5.4, in place of the second Codex round

- **Why:** the second Codex round could not run (the Codex quota was exhausted until 2026-12-18 22:23), and the maintainer's standing instruction is that no review waits. A Wolfram AI read, focused on what changed since the Codex reader, stands in its place. Codex round 1, above, stands as recorded.
- **Model:** gpt-5.4 through Wolfram AI Access (LLMSynthesize), by way of the review server (`build/review-packages/wlai/review_submit.sh`), as the coordinator specified; no read needed the fallback to gpt-5-mini.
- **Package:** the prompt (the reader checks each finding of the Codex report against its disposition and reads every changed passage as a new reader), the page as flattened text with the passages that changed since the Codex read (flattened text and HTML with MathML), the Codex report, the author's dispositions, this record up to the Wolfram full review, the author's brief, the glossary, the writing rules, the register of postulates, and the study sources that the changes depend on. The package carries no personal name, e-mail address or path under a home directory. The reader could not run code, compute hashes or open links.
- **Page read:** `sha256: 29f1c77f15924525a6027e02af8f19fd8063c3d9c43ac72e4569e88394953ee1`, which is the committed page.
- **Verdict:** PASS, with no finding. The reader re-derived the tangency of a zero-flux sheet and the example P = (−y, x, 0), the eigenvalues λ = (s₁+s₂)/2 ± ½√((s₁−s₂)² − w²), the comparison of the Landau check (the whole divergence identity, 1.4036874385392878 × 10⁻⁴⁰ in `gauge.json`), the straight large-component family of the eliminated action, the definition of the scaled error bound in `dtCompare`, the normalization of the B-spline suite and the susceptibility columns (against `h2p_mag_walls.json` and the author's recomputation), the status "proposed" of the stability reading on the second-variation page, and the definitions, and found each of the nine dispositions right.
- **What the reader could not check:** live links and anchors; the page hash and the git state; reruns of the Wolfram and C17 computations.

## Cross-page sweep (2026-12-12), item 3: the stability reading is proposed, not established

- **Rule applied:** the second-variation page derives that near a nondegenerate (3,-1) bond saddle the surface-transport operator T_F is invertible, so a smooth field family fixes the local displacement of the surface order by order (local uniqueness, derived, checked on two model states). Calling that continuation the stability of the surface is a reading that is proposed, not established. Every page that states the reading now says so in one form: "reading this local uniqueness as boundary stability is proposed, not established" (with the tag "proposed" where the page uses tags, and the link to the second-variation page where the sentence already pointed to it).
- **Pages changed:** `research-second-variation` (the callout bullet "Stable as a solution", the status cell of the table in section 7, the closing sentence of the decision), `research-dirac-transport` (the summary item 4 and the third level of the second-variation comparison; "is put forward" became "is proposed"), `research-ga-multivector-stress` (the third level of the second-variation comparison), `research-oneelec-surfaces` (the two sentences on the scorecard criterion C6 in sections 1 and 3). No number, equation or reference changed. The name of the criterion C6, "PDE solution stability", is the page's own label for a chosen criterion (the sentence that defines it is tagged "choice") and is not changed.
- **Pages read and unchanged:** `qa-q041-higher-variations` (it distinguishes fixed from moving surfaces and says the moving-surface second variation can have either sign; it states no stability reading), `research-dirac-surfaces` (second variations are indefinite; no stability reading), `essay-table-method` and `research-gold-solid` (the words "second variation" there mean a notation of the table method and a second-variational spin-orbit step, not this reading), `selector`, `action-balance`.
- **Left for the maintainer (strings in `site.json`, not edited):** the reading text of the section "What's New", item "stationary-surface" ("The second variation gives the stability test for that same class of variations"), and, for this page, the title ("a stable stationary choice"), the card ("the resulting stationarity and stability conditions") and the label ("What the second variation tests"). They use "stable" or "stability" without the qualification.
- **Review:** these edits are read by a focused pass (a section below, when it exists). The status in `site.json` is not changed.
