# Review record: "Does the choice of a Dirac atom’s surface change the charges of heavy hydrides?" (`research-heavy-hydride-surfaces`)

- **Date:** 6 December 2026
- **Page:** `site/articles/research-heavy-hydride-surfaces.html` (`sha256: 686403c257a640d4036903ede3ce6bf18e967fe77ff5c32f7a3d34e31e28530e`)
- **Figure source:** `site/figures/research-heavy-hydride-surfaces/research-heavy-hydride-surfaces-cseries.tex` (`sha256: dcf914f90ac698ea83ed779fad34730cc0ff7eb7c3c050ecc1a6dd5f07534cc6`)
- **Generator:** `/home/ecbrown/.cache/qtaim-180/hydride-page/page.py` (byte-for-byte deterministic across repeated executions)
- **Status:** **passed**

---

## 1. Independent Review Protocol and Audit Passes

1. **Pre-Regeneration Source & Code Audit:**
   - Audited `page.py` line by line against the C17 evaluator and surface integrator (`src/tlh.h`, `src/eval.c`, `src/wfn.c`, `src/walls.c`, `src/libj0.c`), Wolfram Language 15 scripts (`make_tables.wls`, `make_lagrangians.wls`, `check_subshell.wls`, `check_walls.wls`), `CONVENTIONS.md`, and all raw JSON/log outputs under `data/`.
   - Verified completion of `pbh_min.libj0_J0.json`, canonical `"surface"` terminology (`Surface A / B / S / C′ / C_f / C`, `"interatomic surface"`, `"zero-flux surface"`, `"boundary surface"`, `"held surface"`, `"moving surface"`), and side-by-side Vector/Spinor and Geometric Algebra `𝒢_chem` equations (`𝒢_chem = 𝒢_0 ⊞ 𝒢_AIM = 𝒢_{4+M_F, 4+M_F, 0 | M_B, M_B} ≅ 𝒢_{4,4,0} ⊗̂ 𝒢_{M_F, M_F, 0} ⊗̂ W_{M_B, M_B}`).
2. **Independent Read-Only Mathematical & Data Audit (Passes 1 & 2):**
   - Independently verified all displayed and inline equations, explicit `𝒢_{1,3,0}` Hestenes even-spinor bilinear mappings (`J_0`, `ψ̄ψ`, Gordon `𝐏_i` with phase bivector `γ_2 γ_1`), `𝒢_{4,1,0}` ionic dipoles, closed-shell Hartree–Fock exchange reality in `𝐏_i`, central-field closed-subshell `s_r`, first-order perturbation ratio `2` for Surface S versus Surface B, and regional Laplacian `R1` identity.
   - Checked `page.py` AST literals, all quantitative table cells against `data/`, all 8 TikZ data coordinates + 4 reference coordinates, prose bounds/intervals (`ROUND_CEILING` / `ROUND_FLOOR`), preregistered predictions in `data/predictions.txt`, provenance in Table 11, `[record]` citations in `data/prior_work.txt`, and XML/MathML/SVG guardrails.
   - Remediated outward 5-decimal rounding on `0.00132 to 0.02821 e`, dynamic Table 11 C17 provenance cells (`— (plain log)` / `— (C17 JSON)`), `Q4` summary range (`1.89 × 10⁻⁶ to 3.88 × 10⁻⁶ E_h`), and tail-critical-point shift bound (`within 5.7 × 10⁻⁵ bohr`).
3. **Second Independent Read-Only Technical Audit (Pass 3, 6 December 2026):**
   - Independently re-audited `research-heavy-hydride-surfaces.html`, `page.py`, and `research-heavy-hydride-surfaces-cseries.tex` against `data/` and `tools/build_site.py`.
   - Confirmed zero equation/derivation errors and zero numerical mismatches across all table cells and TikZ coordinates, and identified four protocol/formatting items, all resolved in `page.py`:
     1. *Strict enforcement of `predictions.txt` `S4` single-ray charge exclusion*: Because `predictions.txt` specifies that any run where a nuclear ray crosses Surface S more than once fails `S4` (`"not a single surface"`) and uses no Surface S charge from that run, excluded Surface S charges on the `10` `S4`-failing runs (`lih_*`, `tlh_v3z`, `pbh_min`, `tlh_c2/c4/c8`) across Table 5, `In short`, Sections 3b, 4, 6, and 7; assessed `S1`, `S2`, and `S5` strictly on the `4` `S4`-valid runs (`auh_v2z`, `auh_v3z`, `tlh_v2z`, `tlhp_v2z` — all passing), marked `S3` unassessed in charge, and reported on-axis saddle shifts `z_S − z_A` separately where no surface charge is used.
     2. *Finite-grid qualification on `C3` nodal-surface scan*: Scoped the `C3` nodal-scan conclusion explicitly to sampled grid and axis points (`"within the resolution of the scan"`, matching `predictions.txt`) without overclaiming global analytic positivity from a finite mesh.
     3. *HTML subscript markup in `<span class="eq-label">` & body `𝒢` guard*: Replaced literal `𝒢_chem`, `𝒢_{1,3,0}`, and `𝒢_{4,1,0}` in the Geometric Algebra equation-box label with `𝒢<sub>chem</sub>`, `𝒢<sub>1,3,0</sub>`, and `𝒢<sub>4,1,0</sub>`, and tightened `page.py`'s guard to require `𝒢<sub>` on every `𝒢` outside `<math>` in `<main>`.
     4. *Publication markers & deterministic `site.json` status*: Updated the closed-shell exchange note, fourth-addendum outcome label, reviewed footer (`independently reviewed on 2026-12-06`), and `page.py`'s `site.json` writer so `"status": "passed"` is preserved deterministically whenever `reviews/research-heavy-hydride-surfaces.md` is present.

---

## 2. Five-Molecule `libqtaim` 3D `J_0` Cross-Check Summary (Gate V6, Tolerance `2 × 10⁻⁴ e`)

All five uncontracted `dyall.v2z` wavefunctions (`lih_v2z`, `auh_v2z`, `tlh_v2z`, `pbh_min`, `tlhp_v2z`) completed three-dimensional `libqtaim` `1.7.1` basin integration with `status = 0` on both atoms and `euler = 1`:

| Run | Molecule | Study `N_A(1)` | `libqtaim N(1)` | `N_lib(1) − N_A(1)` (`e`) | Study `N_A(2)` | `libqtaim N(2)` | `N_lib(2) − N_A(2)` (`e`) | `libqtaim ∑N − N` (`e`) |
| :--- | :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `lih_v2z` | LiH (`4 e`) | `2.0928190` | `2.0928184` | `−5.83 × 10⁻⁷` | `1.9071810` | `1.9071818` | `+8.32 × 10⁻⁷` | `+2.49 × 10⁻⁷` |
| `auh_v2z` | AuH (`80 e`) | `78.9275260` | `78.9275269` | `+8.46 × 10⁻⁷` | `1.0724740` | `1.0724731` | `−8.33 × 10⁻⁷` | `+1.27 × 10⁻⁸` |
| `tlh_v2z` | TlH (`82 e`) | `80.5165650` | `80.5165660` | `+9.72 × 10⁻⁷` | `1.4834351` | `1.4834347` | `−4.09 × 10⁻⁷` | `+7.04 × 10⁻⁷` |
| `pbh_min` | PbH (`83 e`, min) | `81.6345929` | `81.6345945` | `+1.59 × 10⁻⁶` | `1.3654071` | `1.3654057` | `−1.38 × 10⁻⁶` | `+2.04 × 10⁻⁷` |
| `tlhp_v2z` | TlH⁺ (`81 e`) | `80.0206914` | `80.0206921` | `+7.08 × 10⁻⁷` | `0.9793086` | `0.9793079` | `−7.51 × 10⁻⁷` | `−4.25 × 10⁻⁸` |

- Worst atom-by-atom difference across all 5 molecules: `+1.588 × 10⁻⁶ e` (`≤ 1.59 × 10⁻⁶ e`, more than two orders of magnitude inside the preregistered `2 × 10⁻⁴ e` V6 gate).
- Separately on `lih_v2z`, `lih_v2z.libj0_L.json` (`ρ_L` via public `libqtaim` C API) agrees with DIRAC `.QTAIM` to `8.9 × 10⁻¹⁵ e` and with Surface B `N_{L,B}` to `7.86 × 10⁻⁷ e`.

---

## 3. Scope: What Was Checked vs What Rests on Study Records

- **Checked directly and independently:**
  - Every displayed and inline mathematical identity in both classical Vector/Spinor and Geometric Algebra `𝒢_chem` (`𝒢_{1,3,0}`, `𝒢_{4,1,0}`, `𝒢_{M_F, M_F, 0}`) forms.
  - Complete AST audit of `page.py` confirming zero typed-in study numbers, thresholds, check counts, timestamps, or citation numbers, and two-run byte-for-byte SHA-256 idempotency.
  - All quantitative table cells, all `8` TikZ data coordinates and `4` reference coordinates, all prose upper bounds and outward-rounded intervals, strict `S4` single-ray charge exclusion on the `10` non-monotone Surface S runs, and all `6` `*.libj0_*.json` basin records.
  - Strict XML/MathML/SVG validity (`<msub>` = 2, `<msubsup>` = 3, `0` bare `<mi>𝒢</mi>`, `0` un-HTML-subscripted `𝒢` in `<main>`, `0` `\bwalls?\b` outside `<code>` filenames, `0` `[read]` tags on abstract-only records).
- **Resting on pre-computed wavefunctions or outside scope:**
  - Four-component `DIRAC` wavefunctions (`DIRAC.wfx` files) and previously executed C17 `walls` / `cpnet` / Wolfram `results/*.json` runs were audited from their recorded outputs rather than recomputed from SCF/GASSCF scratch (except `pbh_min.libj0_J0.json`, integrated from `runs/pbh_min/DIRAC.wfx`).
  - Unexecuted optional/extended checks (`dyall.v3z` `libj0`, `c`-series, and `cpnet`; `TlH+` and `PbH` `dyall.v3z`; `P2` spin-free and optional `LDA` runs; post-edit reruns of `validation.json`; `c`-series and Surface S `R1` integrals) are disclosed explicitly in `Failed predictions and unfinished checks` and `What this does not show`.
  - Zapata-Escobar and Maldonado (`2025`, `2026`) are cited from public abstract records (`[record]`) only, as stated on the page.


---

## Realignment (2026-12-11)

- **Scope:** the page is realigned to the 1.11.0 message. Every surface type and every protocol identifier that collides with a register identifier (S1 to S5, C1 to C4, E1 to E3) is named; the surfaces are listed best first with the meaning of "best" stated; the statements that a surface comes from an action choice are corrected to say that the action supplies balance laws for every region, does not choose the atoms, and that the selector postulate takes J⁰.
- **Classification:** content and framing (the opening's list of fields changes order and wording; the first summary bullet is rewritten; the table of candidate surfaces is rebuilt; two sentences about the action are corrected; the paragraph on the steps between surfaces gains two sentences on the relation of the Pauli and Gordon surfaces; the footer wording is amended).
- **Baseline:** `sha256: 87bf852f409baeed23e923d285133f63a245cb1a5ee518c1dfed75587af599a8` (the page at commit 56981f8; the hash recorded in the header of this file is that of an earlier build of the page).
- **New page:** `site/articles/research-heavy-hydride-surfaces.html`, `sha256: 9ddada8ead0760486b374bdacbf5a37a19303cf4160f7413f0fe29cc7863745c`. The figure manifest entry `research-heavy-hydride-surfaces-cseries` in `site/figures/figures.json` carries the new SHA-256 of the page's placeholder `<svg>` element (`905e8cde65201111cd99f3c9a4f26e364b42722d5d45dfd712527073d647f621`) and the new label; the committed SVG's `aria-label` is the new label. The TikZ source is unchanged.
- **Review:** the full reviews of this realignment are recorded in the sections "Full review (2026-12-11)" that follow it, when there are any. The status in `site.json` is for the coordinator to set at merge.
- **Author's checks (not independent):** the page parses under `xml.etree.ElementTree`; `python3 tools/build_site.py --preview` reports 0 problems with the amended figure manifest; the numeric tokens of the visible text, with code-like names masked, show none removed or changed and added only numerals of the new text (the "(1)" of N_A(1) in a caption, the atom labels 1 and 2 of the sentence that explains them, "section 1", the exponents, the coefficient 2 and the "0" of the condition E + 2c² − V > 0 in the new sentences, and the date 2026-12-11 in the footer); the join check found 0 genuine joins (its one flag is the file name `predictions.txt`); every permuted or rebuilt table was compared cell by cell with the old table; no `Surface [A-Z]` (other than the title word) or "polarisation" remains; `.QTAIM` (the DIRAC keyword) is kept. A second comparison, on the text nodes with all tags removed (so that numerals inside MathML are included), gives the same result.

### Codes and their names

| Old code | New name | What the old code denoted | Symbol subscript kept |
|---|---|---|---|
| Surface A (project default) | the J⁰ surface | zero flux of ∇J⁰, J⁰ = ρ_L + ρ_S = Γ_e (the electron number density, the field of the selector postulate) | A |
| Surface S | the scalar-density surface | zero flux of ∇(ψ̄ψ), ψ̄ψ = ρ_L − ρ_S (the Lorentz-scalar candidate) | S |
| Surface B | the large-component surface | zero flux of ∇ρ_L | B |
| Surface C | the Gordon surface | zero flux of the Gordon polarization P, evaluated from the bilinear −c Im(φ†σχ) | C |
| Surface C′ (diagnostic) | the Pauli surface | zero flux of (½∇ρ_L + s)·n, the unweighted large-component eliminated flow | C′ |
| Surface Cf (diagnostic) | the derivative-form Gordon surface | zero flux of ¼(∇J⁰ + 2 s_full)·n | Cf |
| Surface X, Surface Y | surface X, surface Y | generic placeholders of the step Δ(X→Y) | X, Y |
| S1, S2, S3, S4, S5 | the shift-ratio prediction, the Gordon-distance prediction, the c-scaling prediction, the single-ray check, the closure prediction (all for the scalar-density surface) | preregistered items of the fifth addendum | code kept in parentheses |
| C1, C2, C3, C4 | the critical-point count, bond-point, nodal-scan and no-extra-points predictions | preregistered items of the sixth addendum | code kept in parentheses |
| E1, E2, E3 | the TlH spin-step expectation, the small-shift expectation, the Gordon-identity residual expectation | secondary expectations | code kept in parentheses |
| O1, O2, O3, O4 | the spin-step ratio, total-shift, derivative-form-agreement and closure predictions for PbH | first open-shell addendum | code kept in parentheses |
| T1, T2, T3 | the spin-step difference, the derivative-form caution, the closure prediction for TlH⁺ | second open-shell addendum | code kept in parentheses |
| Q1, Q2, Q3, Q4 | own-surface closure, sign, c-scaling and large-component flux on the J⁰ surface | fourth addendum | code kept in parentheses |
| P1, V6, V7, V8 | the scaled-c prediction, the library population gate, the derivative-identity gate, the bare-nucleus-shells gate | named where first listed in the table of predictions | code kept in parentheses |

The identifiers P2, P3 and V1 to V5 keep their descriptions in the page's table and text. A sentence in the "Marks" paragraph says that such identifiers are items of the study's `predictions.txt` and not entries of the register of postulates.

Order on the page, best first: the J⁰ surface, the scalar-density surface, the large-component surface, the Gordon surface, then the two diagnostics (the Pauli surface and the derivative-form Gordon surface). The table caption says that the J⁰ surface is the project default under the selector postulate, that the next three follow the order of the one-electron surfaces page (criteria met, most first), and that the diagnostics come last. The steps A→B→C′→C and Cf→C form a chain, not a list of alternatives, and keep their order (stated in the page).

### Other changes

- "Origin" column of the candidate table: "least-squares action ..." and similar become "the field of the selector postulate; the Dirac surfaces page relates it to ..."; the first summary bullet and the last section say that such a relation to an action does not choose atoms.
- "treating Surface C as an action selector on a held surface in a many-electron determinant remains a convention" becomes "the Gordon surface cannot be tied to that action for a many-electron determinant: it enters here as a candidate selector, a convention rather than a theorem".
- "QTAIM" becomes "AIM" (title suffix, "nonrelativistic AIM"); "polarisation", "towards", "artefact", "summarised", "diagonalised" take American spellings; "Crucially", "stand out", "plainly", "honest" are dropped.
- The electron number density is written J⁰ throughout (math and text), as in the glossary; it was J₀ on this page.
- The opening: "the probability density, the large-component density, the Lorentz-scalar density" becomes "the electron number density, the Lorentz-scalar density, the large-component density"; the page description follows.
- Footer: "independently reviewed on 2026-12-06" becomes "independently reviewed on 2026-12-06; realigned on 2026-12-11". The wording stays true whether or not the new review has passed; the review status is in this record. The coordinator may replace it with the date of the new review.
- The Pauli and Gordon surfaces (coordinator's note of 2026-12-11): the paragraph that defines the steps between surfaces now ends with two sentences. For one electron in a stationary state of one energy E in the potential V, the lower Dirac equation gives the Gordon polarization as the Pauli flow multiplied by the weight M(E, V) = c²/(E + 2c² − V), taken where E + 2c² − V > 0 so that the weight is positive; the weight changes the speed along the flow and not its paths, so the two surfaces coincide (the Dirac surfaces page, which derives the relation; the one-electron surfaces page, section 1; study `SPEC.md`, item P3). In a determinant the spinors have different energies, the weights M(E_n, V) differ from spinor to spinor, and the Gordon polarization is in general not a positive multiple of the Pauli flow: the two fields differ in direction, and the step C′ → C is the shift between their surfaces, together with the basis error. The relation therefore does not hold in this study, and the page's existing phrase "carrying orbital-energy weights and basis error" for that step is now explained. The page's existing sentences are unchanged: nonlocal exchange drops out of the imaginary part that defines P (a statement about the derivative form of P), and the weights M(E_n, V) "have no unique local form under Hartree–Fock exchange" (a statement about the eliminated action).

### Added text, for the reviewer to check

1. The first summary bullet (action and selector statements, the six surfaces and their order).
2. The "Marks" sentence on identifiers; the table caption on symbols and order; the sentence on the chain of steps.
3. The last sentence of the first bullet of "What this does not show": the action does not choose among the surfaces, and the selector postulate takes the J⁰ surface.
4. The two sentences on the Pauli and Gordon surfaces at the end of the paragraph on the steps between surfaces (see "Other changes"). Please check the weight M(E, V) against the Dirac surfaces page and the claim that the weights differ between spinors against the page's own statement that the eliminated action "weights each spinor by M(E_n, V)".

### Open items

- The out-of-repository generator still emits the old codes; the committed HTML is now the source.
- Gordon surface before Pauli surface here, Pauli before Gordon on the one-electron page: the one-electron scorecard ties them (for one electron of one energy they coincide) and keeps its own row order; here the Pauli surface is a diagnostic and comes last.
- `site.json` title and card are consistent with the realigned text.


---

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 3.
- **Final verdict:** PASS in round 3 (no blocker and no major finding). Rounds 1 and 2 also returned PASS, each with three minor findings; the findings that were accepted were applied before the next round.
- **Page read by the final round:** `site/articles/research-heavy-hydride-surfaces.html`, `sha256: 903007473d3cb3a2e8f745dfd84f1ab353bd7a55fa65923d9de729f3abdbd0d0` (the hash that the driver printed for the inlined file). It is the page in the commit. Round 1 read `sha256: 92906225a855bd80f2635856b87fa912491f756bc8b8d932307acfb663e93ebb` and round 2 read `sha256: 19fd42cd2877c81c2c0ec54b923ee5629ca5f08da4823524ace5640472e92a78`.
- **Method:** the driver `build/review-packages/wlai/pagereview.wl` with model gpt-5-mini, through the review guard (the review server for round 3, which needed three submissions because the service answered twice with an internal server error). The package was slimmed to the prompt, the page (HTML and a flattened text copy), the diff of the flattened texts before and after the realignment, this record, the author's brief, the study's predictions and prior-work notes, the specification of the one-electron study, lines of the baseline Dirac surfaces page on the weight M, the figure label with its manifest entry, and, as shared files, the glossary, the repository's writing rules and the register of postulates. Rounds 2 and 3 also had the findings of the earlier rounds with their dispositions, and the diff between the pages. The reviewer could not run code.

| Round | No. | Severity | Finding | Disposition |
|---|---|---|---|---|
| 1 | 1 | minor | The clause "and left molecular closed shells at finite c open published" in the first summary bullet is garbled; proposes "for molecular closed shells at finite c (published)". | Not applied as proposed. The clause is grammatical ("left ... open" means that the Dirac surfaces page left the case of molecular closed shells open), and the proposed text would say the opposite, that the page had related the surfaces for molecular closed shells. A clarity edit was applied: "left the case of molecular closed shells at finite c open". |
| 1 | 2 | minor | The sentences on the Pauli and Gordon surfaces should state their provenance (the lower Dirac equation) and cite the study specification. | Applied in part: "the lower Dirac equation gives the Gordon polarization as the Pauli flow multiplied by ...". The specification is not cited, because it is a study file and not a page of the site; the two pages cited carry the derivation. |
| 1 | 3 | minor | Cross-references and the two outside papers could not be checked from the inlined text. | No change; the item states a limit of the review. |
| 2 | 1 | minor | The sentence that defines the weight M omits the condition E + 2c² − V > 0 that makes M positive. | Applied: "... multiplied by the weight M(E, V) = c²/(E + 2c² − V), taken where E + 2c² − V > 0 so that the weight is positive." |
| 2 | 2 | minor | The letters A, B, C label surfaces and the numbers 1 and 2 label atoms; say so. | Applied: "The numbers 1 and 2 label the heavy atom and the hydrogen, as in N_A(1) and N_A(2)." |
| 2 | 3 | minor | "the Gordon surface cannot be tied to that action for a many-electron determinant" is stronger than needed; proposes "cannot in general be tied uniquely". | Applied in part: "cannot be tied uniquely to that action for a many-electron determinant" (the same sentence says that the weights have no unique local form under Hartree–Fock exchange). |
| 3 | 1 | minor | Begin the sentence on the relation with "Under the one-electron hypothesis," so that the scope is unmistakable. | Rejected: the sentence already opens with "For one electron in a stationary state of one energy E in the potential V,", which is the hypothesis. |
| 3 | 2 | minor | The notation of the electron number density is inconsistent: "J0" in plain text and "J^{0}" in MathML. | Rejected. The reviewer read the flattened text, which shows a superscript set in HTML (`J<sup>0</sup>`) as "J0" and a superscript set in MathML as "J^{0}". In the page both render as J with the superscript 0, throughout, as in the glossary. |
| 3 | 3 | minor | The flattened text shows "#2" before several section headings. | Rejected. "#2" is the marker that the author's flattening tool puts before every heading of level 2 (h2); it is not text of the page. |

- **What the reviewer could not check:** the runs (DIRAC, the library, the C17 and Wolfram analysis scripts, the gates), the build and the hashes of the committed figure, and the external papers and live pages. It found the renamed surfaces and identifiers consistent with the brief, no numeral changed, the qualifiers of the permuted tables with their cells, the added sentences on the Pauli and Gordon surfaces and the weight M consistent with the one-electron specification (P_bilin = M(½∇ρ_L + s)) and the Dirac surfaces excerpt (it re-derived the relation), and the message on the action and the selector as the brief requires.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items.** The maintainer decided that no review waits for Gemini or Codex, so the recheck of the new mathematics was made by the Wolfram AI, in the Gemini prompt's form: a prompt that lists the items, with the sources they need.
  - **Rounds:** 1 (three submissions; the service answered the first with a gateway time-out). **Verdict:** PASS (no blocker and no major finding; two minor findings, both rejected). **Page read:** `site/articles/research-heavy-hydride-surfaces.html`, `sha256: 903007473d3cb3a2e8f745dfd84f1ab353bd7a55fa65923d9de729f3abdbd0d0` (the hash that the driver printed for the inlined file); it is the page in the commit, so nothing was re-run.
  - **Items:** (1) the two sentences on the relation at the end of the paragraph that begins "Writing Δ(X→Y)": the lower Dirac equation gives P = M(E, V)(½∇ρ_L + s) for one electron in a stationary state, with the condition E + 2c² − V > 0; the Pauli and Gordon surfaces then coincide; in a determinant the weights M(E_n, V) differ between spinors, the two fields differ in direction, and the step C′ → C is the shift between their surfaces together with the basis error (re-derived); (2) the consistency of those sentences with the description of the steps in the same paragraph and with the page's sentences on nonlocal exchange and on the weights.
  - **Package:** the prompt with the items, the page and its flattened text, this record, the earlier rounds with their dispositions, the specification of the one-electron study, the baseline text of the Dirac surfaces page (for the derivation) and the study's predictions.

| No. | Severity | Finding | Disposition |
|---|---|---|---|
| 1 | minor | The clause "the weight changes the speed along the flow and not its paths, so the Pauli and Gordon surfaces coincide" omits that the weight must be strictly positive; proposes a longer sentence. | Rejected. The preceding clause already says "taken where E + 2c² − V > 0 so that the weight is positive"; the proposal repeats it. |
| 2 | minor | "(C′ → C; ½∇ρ_S + s[χ], carrying orbital-energy weights and basis error)" is ambiguous about which terms are weighted; proposes a longer parenthetical that names the small-component terms, the local weights M(E_n, V) and the finite-basis and omitted-integral errors. | Rejected. The parenthetical is the page's earlier, reviewed description of the step and the realignment did not change it; the sentences that now follow explain where the weights come from and the page says elsewhere what breaks the derivative form (the basis and the omitted integrals). The proposal asserts which individual terms are weighted, which the page does not derive. |

  - **What the reviewer could not check:** it could not run the study (DIRAC, the library, the analysis scripts), so it could not check the size of the basis contribution to the step or the behavior of M(E_n, V) in the molecular potentials. It found the two sentences on the relation correct (re-derived from the elimination of the small component), consistent with the specification and with the Dirac surfaces text, and not contradicting the page's sentences on nonlocal exchange and on the weights. It judged the author's earlier rejections that concern these items to be right.

---

## Full review (2026-12-11): Codex gpt-6-astra ultra

- **Rounds:** 1 of 2. Round 2 could not run: the Codex quota was exhausted (exit code 75, "try again at Dec 18th, 2026 10:23 PM"), and the maintainer's standing instruction is that no review waits. The follow-up read that takes its place (the Wolfram AI, focused on what changed since this reader) is recorded in the next section.
- **Verdict of round 1:** CHANGES REQUIRED, 7 findings (2 major, 5 minor).
- **Page read:** `site/articles/research-heavy-hydride-surfaces.html`, `sha256: 903007473d3cb3a2e8f745dfd84f1ab353bd7a55fa65923d9de729f3abdbd0d0`, the page of the previous commit.
- **Method:** `build/review-packages/codex_submit.sh` (model gpt-6-astra, reasoning effort ultra, read-only) on a scratch copy that held the page, its baseline and the diff, the author's realignment section (without any later review section), the brief, the glossary, the writing rules, the register of postulates, the study's data and results, the specification of the one-electron study, the committed figure with its source, and the baseline copies of the linked pages.

| No. | Severity | Finding | Disposition |
|---|---|---|---|
| 1 | major | The local-potential Pauli–Gordon relation is carried over to the Dirac–Fock determinants. With exchange the lower equation reads D_nχ_n = −icσ·∇φ_n − (Kψ_n)_S, so P_n = M_n(½∇\|φ_n\|² + s[φ_n]) + (c/D_n) Im[φ_n†σ(Kψ_n)_S]; the cancellation of exchange in the occupied sum concerns the full derivative Gordon identity, not this weighted term. Kramers partners also share an energy. | Applied in a modified form. The sentence now gives the relation for one electron in an exact stationary state of a local potential (E measured from the rest energy); says that for a determinant of eigenstates of a common local potential the weights M(E_n, V) differ and the summed polarization need not be parallel to the summed Pauli flow; says that the Dirac–Fock determinants of the page contain nonlocal exchange, which adds exchange terms to the lower equation, so the local-weight explanation does not carry over unchanged; and says that the step C′ → C compares the Pauli field with the Gordon bilinear and includes the small-component contribution and the derivative–bilinear discrepancy. The phrase "carrying orbital-energy weights and basis error" of the baseline is replaced in the same way. The author re-derived the exchange term. |
| 2 | major | The provenance cell "R1 surface quadrature, all six surfaces" claims the scalar-density surface, which `lagrangians.json` does not hold (only A, B, C, Cp, Cf). | Applied: "regional Laplacian quadrature (R1) on the J⁰, large-component, Gordon, Pauli and derivative-form Gordon surfaces". The word "six" was the author's error in the realignment. |
| 3 | minor | The multivector polarization formula P_i = (c/2) Σ w_n ⟨γ_i γ₀ ψ_n γ₂γ₁ ψ̃_n⟩₀ has the opposite sign under the first-column correspondence of the one-electron page. | Applied. The author checked it in exact rational arithmetic (60 random integer multivectors per correspondence): under γ_μ ↦ γ^μ the formula is −1 times the column polarization −c Im(φ†σχ); under γ_k ↦ −γ^k (that is, −βα_k) it is +1 times. The page now states the second correspondence for its multivector forms, says that the sign depends on it, and says that the one-electron page uses the other one. |
| 4 | minor | The charge Q is origin independent but the basis vector e_o is not (e_o ↦ e_o + a + ½a²e_∞), so Q e_o is not invariant. | Applied: "the origin-independent net charge Q(Ω₁), the coefficient of e_o". |
| 5 | minor | Only the last step of the TlH⁺ scan is below 1 × 10⁻⁴ Eₕ. | Applied: "last step". Source: `tlhp_scan.txt`, steps of 8.34 × 10⁻⁴, 4.16 × 10⁻⁴ and 6.18 × 10⁻⁵ Eₕ. |
| 6 | minor | The executed nodal scan (700 shells to 8 bohr, 96 polar angles) differs from the preregistered one (radial grid to 6 bohr, 181 polar angles); the page does not say so. | Applied, without the preregistered numbers: "The executed nodal scan used a different angular grid and radial extent from the preregistered scan; the reported pass applies to the executed grid." |
| 7 | minor | Protocol identifiers appear without a descriptive phrase before the code. | Applied: the 20 replacements of the report and the two grouped forms (V1–V4, V5–V7), the derivative-identity and bare-nucleus-shells forms; the two provenance cells that listed gates, predictions and expectations by code now name them. The identifier legend, the table headings and the rows headed by a described item keep the codes. |

- **What the reviewer checked:** the elimination of the small component and the nonlocal correction; the Hermitian-trace cancellation in the full Gordon identity; 2P = ½∇J⁰ + s_full and its large and small decomposition; the closed-subshell s_r; the factor of two of the first-order displacement; K − G = −∇²f/4; the multivector and column bilinears; all 11 tables between versions; 425 table entries and more than 40 prose quantities against the JSON; the eight data and four reference coordinates of the figure.
- **What the reviewer could not check:** nine link occurrences to three pages that were not in its package (the pages exist in the site); the cited journal records; reruns of the SCF calculations; the historical bytes of the figure's SVG beyond its two placeholders; the rendered spacing of the footer spans (no stylesheet).

---

## Follow-up read (2026-12-11): Wolfram AI, gpt-5.4, in place of the second Codex round

- **Why:** the second Codex round could not run (the Codex quota was exhausted until 2026-12-18 22:23), and the maintainer's standing instruction is that no review waits. A Wolfram AI read, focused on what changed since the Codex reader, stands in its place. Codex round 1, above, stands as recorded.
- **Model:** gpt-5.4 through Wolfram AI Access (LLMSynthesize), by way of the review server (`build/review-packages/wlai/review_submit.sh`), as the coordinator specified; no read needed the fallback to gpt-5-mini.
- **Package:** the prompt (the reader checks each finding of the Codex report against its disposition and reads every changed passage as a new reader), the page as flattened text with the passages that changed since the Codex read (flattened text and HTML with MathML), the Codex report, the author's dispositions, this record up to the Wolfram full review, the author's brief, the glossary, the writing rules, the register of postulates, and the study sources that the changes depend on. The package carries no personal name, e-mail address or path under a home directory. The reader could not run code, compute hashes or open links.
- **Page read:** `sha256: d92ef5f131a7ab5522e5e07284f0ad01c26e53d589dbda12cc5b41640fe8c83e`, the page before the relabeling of the conformal algebra (the next section).
- **Verdict:** PASS, with no finding. The reader re-derived the lower equation with exchange, D_nχ_n = −icσ·∇φ_n − (Kψ_n)_S, and the exchange term of P_n, and found that the new sentences no longer carry the local-weight relation over to the Dirac–Fock determinants; it checked the provenance cell against `lagrangians.json` (keys A, B, C, Cp, Cf only), the correspondence sentence and the sign against the exact check (library −1, the other correspondence +1, at 60 integer multivectors), the origin-independent charge, the scan (only the last step, 6.1847844 × 10⁻⁵ Eₕ, is below 1 × 10⁻⁴ Eₕ), the nodal-scan disclosure (the preregistered grid had a radial extent of 6 bohr and 181 polar angles, the executed one 8 bohr and 96) and each protocol-identifier phrase against the definitions in the predictions file. It found each of the seven dispositions right.
- **What the reader could not check:** the page hash and the figure-manifest hashes; live links; reruns of DIRAC, libqtaim and the C17 and Wolfram computations.

---

## Relabeling of the conformal multipole algebra (2026-12-11)

- **Decision:** the maintainer accepted relabeling the conformal multipole algebra as 𝒢_{1,4,0}. The page uses the West-Coast signature (+1, −1, −1, −1), in which the three spatial vectors square to −1; with e₊² = +1 and e₋² = −1 for the pair that forms the null vectors e_o and e_∞ (e_o·e_∞ = −1), the conformal algebra of the space is 𝒢_{1,4,0}, and it lies in 𝒢_{4,4,0}. The label 𝒢_{4,1,0} belongs to the Euclidean conformal algebra with spatial squares +1. `CONVENTIONS.md` states this (the origin-invariant conformal ion multipole bundle of its list of native observables).
- **Edit:** the four occurrences on the page were relabeled: the sentence that introduces the conformal algebra (with a clause that gives the signature: the three spatial vectors square to −1 as in the West-Coast signature, and the vectors e₊ and e₋ that form e_o and e_∞ square to +1 and −1), the displayed bundle D_k = d_raw(Ω_k) + Q(Ω_k)e_o ∈ 𝒢_{1,4,0}, the sentence on the shift of a candidate interatomic surface, and the label of the geometric-algebra column.
- **D²:** the page does not compute D² for this bundle. For D = d_raw + Q e_o with d_raw a spatial vector, d_raw·e_o = 0 and e_o² = 0, one has D² = d_raw² = −|d_raw|², the form that `CONVENTIONS.md` states.
- **Read:** a focused read by the Wolfram AI (gpt-5.4 through Wolfram AI Access, review server; no fallback) of the page with `sha256: 9ddada8ead0760486b374bdacbf5a37a19303cf4160f7413f0fe29cc7863745c`, which is the committed page. Verdict PASS, with no finding: all four occurrences read 𝒢_{1,4,0}, none of 𝒢_{4,1,0} remains, the diffs show only the relabeling and the added clause, the signature count (one positive and four negative squares) and the null pair (e_o = (e₋ − e₊)/2, e_∞ = e₋ + e₊ give e_o² = e_∞² = 0 and e_o·e_∞ = −1) agree with the conventions, D² = −|d_raw|², and ΔQ = −ΔN follows from the fixed nuclear charge Z_k.
- **Proof status:** the page does not mention Lean, so the rule of the maintainer on "proved in Lean" (only the 17 recorded statements; other statements are "checked by Lean") needs no change.
