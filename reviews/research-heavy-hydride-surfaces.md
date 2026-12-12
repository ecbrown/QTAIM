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
- **New page:** `site/articles/research-heavy-hydride-surfaces.html`, `sha256: 51d5ddf14aa017f533cc976293b82905a2a9cb9e4b1ce121fca5a1d618b4f133`. The figure manifest entry `research-heavy-hydride-surfaces-cseries` in `site/figures/figures.json` carries the new SHA-256 of the page's placeholder `<svg>` element (`905e8cde65201111cd99f3c9a4f26e364b42722d5d45dfd712527073d647f621`) and the new label; the committed SVG's `aria-label` is the new label. The TikZ source is unchanged.
- **Review:** full review pending: Gemini, after 2026-12-12 20:48 CST. Reviewer: none yet (Codex is unavailable until 2026-12-16). The status in `site.json` is for the coordinator to set at merge.
- **Author's checks (not independent):** the page parses under `xml.etree.ElementTree`; `python3 tools/build_site.py --preview` reports 0 problems with the amended figure manifest; the numeric tokens of the visible text, with code-like names masked, show none removed or changed and added only numerals of the new text (the "(1)" of N_A(1) in a caption, "section 1" and the exponents and coefficient 2 of M = c²/(E + 2c² − V) in the new sentences, and the date 2026-12-11 in the footer); the join check found 0 genuine joins (its one flag is the file name `predictions.txt`); every permuted or rebuilt table was compared cell by cell with the old table; no `Surface [A-Z]` (other than the title word) or "polarisation" remains; `.QTAIM` (the DIRAC keyword) is kept.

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
- The Pauli and Gordon surfaces (coordinator's note of 2026-12-11): the paragraph that defines the steps between surfaces now ends with two sentences. For one electron of one energy the Gordon polarization is the Pauli flow multiplied by the positive weight M(E, V) = c²/(E + 2c² − V), which changes the speed along the flow and not its paths, so the two surfaces coincide (the Dirac surfaces page, which derives the relation; the one-electron surfaces page, section 1; study `SPEC.md`, item P3). In a determinant the spinors have different energies, the weights M(E_n, V) differ from spinor to spinor, and the Gordon polarization is in general not a positive multiple of the Pauli flow: the two fields differ in direction, and the step C′ → C is the shift between their surfaces, together with the basis error. The relation therefore does not hold in this study, and the page's existing phrase "carrying orbital-energy weights and basis error" for that step is now explained. The page's existing sentences are unchanged: nonlocal exchange drops out of the imaginary part that defines P (a statement about the derivative form of P), and the weights M(E_n, V) "have no unique local form under Hartree–Fock exchange" (a statement about the eliminated action).

### Added text, for the reviewer to check

1. The first summary bullet (action and selector statements, the six surfaces and their order).
2. The "Marks" sentence on identifiers; the table caption on symbols and order; the sentence on the chain of steps.
3. The last sentence of the first bullet of "What this does not show": the action does not choose among the surfaces, and the selector postulate takes the J⁰ surface.
4. The two sentences on the Pauli and Gordon surfaces at the end of the paragraph on the steps between surfaces (see "Other changes"). Please check the weight M(E, V) against the Dirac surfaces page and the claim that the weights differ between spinors against the page's own statement that the eliminated action "weights each spinor by M(E_n, V)".

### Open items

- The out-of-repository generator (`/home/ecbrown/.cache/qtaim-180/hydride-page/page.py`) still emits the old codes; the committed HTML is now the source.
- Gordon surface before Pauli surface here, Pauli before Gordon on the one-electron page: the one-electron scorecard ties them (for one electron of one energy they coincide) and keeps its own row order; here the Pauli surface is a diagnostic and comes last.
- `site.json` title and card are consistent with the realigned text.
