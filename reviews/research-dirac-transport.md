# Independent review: `research-dirac-transport` page (`page.py`, `svg_fig.py`, `html_helpers.py`)

**Current state: PASS (`265/265` Wolfram Language 15 checks across four suites: `49/49` `transport`, `51/51` `gauge`, `73/73` `tied_zero`, `92/92` `h2p_mag`; `8/8` C17 B-spline magnetic runs; `0` AST study literals; `5/5` uniform-column HTML tables; two-run SHA-256 idempotency `03486046831d9d12818ac461b3aacacfeeee199f751e90da9fc8dd684ce522b4`). All findings from Pass A and Pass B below are fixed and re-verified.**

Date: 2026-12-06. Reviewed: standalone article build (`page.py`, `svg_fig.py`, `html_helpers.py`, `out/site/articles/research-dirac-transport.html`) against `/home/ecbrown/src/rfwb-dirac-transport/tools/research/dirac_transport/` on `work/dirac-transport` at signed commit `d2fd1bb` (`scripts_modified: false` across all four `.json` result files; `scripts modified: 0` in `h2p_mag_walls.provenance`).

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
