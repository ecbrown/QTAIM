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
