# Independent review: `research-oneelec-surfaces` capstone page (`check_scorecard.wls`, `scorecard_html.py`, `page.py`)

**Current state: PASS (`138/138` Wolfram Language 15 checks, `143/143` C17 validation gates, `0` AST study literals, `20/20` uniform-column HTML tables, two-run SHA-256 idempotency `c3fb3cc707f10063113ed69eb1856a5631676c9d404b29e7f5cdfe0c19a48497`). All findings from Pass A and Pass B below are fixed and re-verified.**

Date: 2026-12-06. Reviewed: standalone capstone page build (`check_scorecard.wls`, `scorecard_html.py`, `page.py`, `out/site/articles/research-oneelec-surfaces.html`) against read-only study results on `work/oneelec-walls` at `84fffc6` (`preregistration_commit = 459c9fd`, Surface M addendum `4e65231`, `h2pd` B-spline solver `d34f01b`).

## Verdicts

* **`check_scorecard.wls` and `results/scorecard.json`: PASS (`138/138`, `0` Wolfram messages).** Includes symbolic and 30-digit verification of Fierz completeness, Madelung-Takabayasi-Hestenes polar decomposition in $\mathcal{G}_{1,3,0}^+ \subset \mathcal{G}_{\mathrm{chem}} = \mathcal{G}_0 \boxplus \mathcal{G}_{\mathrm{AIM}}$, held-surface vs moving-surface second variations, off-axis 3D Kramers cancellation (`II.C3n`, $< 10^{-58}$), and 3D tilted-magnetic-field spiral saddle-focus breakdown of Surface C (`II.C6d`).
* **`scorecard_html.py` and `page.py` -> `out/site/articles/research-oneelec-surfaces.html`: PASS after remediation.** Every cell, exponent, ratio, nuclear charge, and threshold in the rendered article matches `results/scorecard.json`, `results/gates.log`, `tables.json`, `tables.txt`, and `predictions.txt` with zero typed-in study literals.

## Findings from Pass A (cell-by-cell data, XML/MathML, and AST audit) and Pass B (mathematical and protocol audit)

| # | pass | severity | finding | status in final build (`c3fb3cc707f1`) |
|---|---|---|---|---|
| 1 | A | critical | Malformed 5-cell `<tr>` in Section 5 Gate V5 (`page.py` stray comma split column 2 into two `<td>` cells) | fixed; uniform row-column check added across all 20 `<table>` elements in `validate_html_fragment` |
| 2 | A | critical | Section 4 Part 1 Stokes line integral wrote `K^{ijk} dl_k` instead of dualized `(1/2) eps_{jkm} K^{ijk} dl^m` for `K^{mu[nu lambda]}` antisymmetric in `[nu lambda]` | fixed in `scorecard_html.py` Section 4 Part 1 |
| 3 | A, B | critical | Mixed `c`-normalization between `|J|` (`bohr^-3` in `tables.txt`, Section 2, and `predictions.txt`) and `|J|/c` in Section 4, SVG legend, and Section 8 Table 18 | standardized on `J_cal^mu = J^mu / c = (J^0, j/c)` and `|J| = sqrt((J^0)^2 - |j|^2/c^2)` (`bohr^-3`) throughout; runtime guard rejects `|J|/c` |
| 4 | B | high | `PM3` raw C-scorer `PASS` succeeds non-vacuously on clause (a) (`2sigma_{1/2}` axial `|J| > 0` and `|z_M - z_A| = 4.72e-16` bohr) but only vacuously on clause (b) because `1pi_{3/2}` (`k = 1, 8`) and `1pi_{1/2}` (`k = 8`) lack ring saddles (`shift.ok = false`, placeholder `0.000e+00`) | kept unedited `6/14` raw verdict while reporting `5/14` non-vacuous passes alongside explicit `PM3` clause-(b) vacuity disclosure in `In short`, Section 8, and Section 9 |
| 5 | A, B | high | Table 2 listed bare scalar `(1/2)(J^0 + psibar psi)` for Surface B under `Q (or Q^mu)` instead of a 3-vector / projected 4-vector divergence vector | replaced in `scorecard_html.py` Table 2 with `-1/4 h^{mu nu} d_nu[(1 - xi)(u_{mol,alpha} J^alpha / c) + xi(psibar psi)]` at `xi = 1/2` |
| 6 | B | high | `PM1` prose explained the `O((Z/c)^4)` `Omega_P^2` sign flip of `Delta N(S -> M)` near `c_0` without stating the decisive preregistered threshold violation (`|Delta N(S -> M; c_0)| = 1.39e-6 e < 20 U = 7.22e-6 e` and `|Delta N(1)/Delta N(8)| = 0.844 < 32`) | both measured numbers and registered thresholds extracted dynamically from `tables.json` and `predictions.txt` and stated in Sections 6 and 9 |
| 7 | B | high | Uniqueness of Surface A needed consistent qualification in `In short`, Section 1, and Section 3 (1-RDM linearity excludes nonlinear Fierz invariants such as `sqrt(Omega_S^2 + Omega_P^2)` on mixed states; Surface A is unique among the six canonical selectors) | qualified explicitly in `In short`, Section 1, and Section 3 |
| 8 | A | high | Section 4 Part 1 wrote `M^{0i} = P_{pol}^i` with `+oint P_{pol} . n dS` under `e = -1`, flipping sign relative to `rho_charge = -J^0 = -div P_{pol}` | defined number-polarization vector `M^{0i} = Pi^i = -P_{pol}^i` (`e = -1`) so `N'(Omega) - N(Omega) = oint_{dOmega} Pi . n dS` holds with exact sign |
| 9 | A | high | Section 9 `P7` row paired raw summary `(0 interatomic saddles)` with prose saying a nuclear-halo saddle appears near `Z_B` without distinguishing mid-bond valence saddles from the core-boundary `d_z J^0 > 0` halo | clarified in Sections 7 and 9 that mid-bond valence density has zero interatomic saddles while `gamma_B < 1` `rho_S` creates a microscopic `d_z J^0 > 0` halo just outside `5 r_{rms,B}` |
| 10 | A, B | high | Study nuclear charges (`60`, `40`, `72`, `48`, `36`, `58`, `80`, `1, 40, 80`) appeared in `mn("...")` / string constants and `ALLOWED_AST_INTS` contained SVG pixel constants (`35..760`) | tightened `ALLOWED_AST_INTS` to `-16..24` only, restricted `mn("...")` string literals to `0..10` and `"0123"`, computed SVG layout from small integers, and extracted every nuclear charge and cutoff from JSON/text outputs |
| 11 | A | medium | `_fmt_verdict` in `scorecard_html.py` escaped `>` before replacing `->`, leaving `0 -&gt; 2` in Table 4 cell `(B, C3)`; `clean_surface_terms` in `page.py` turned hyphens in `core-excluded` and `united-atom` into Unicode minus `U+2212` | fixed replacement order in `_fmt_verdict`, restricted minus substitution in `clean_surface_terms` to `(?<![A-Za-z])-(?=\d)`, and added runtime guards |
| 12 | A, B | medium | Provenance tag `[secondhand]` on Cioslowski and Karwowski (2001), `proposed` tag on finite-`R` Stark ring tilt in `PM4`, endpoint saddle-loss phrasing in `P8`, `L_G[psi]` sign convention, `tilde{Sigma}^{mu nu}` dual convention (`eps^{0123} = +1`), and `R = 0.05556` bohr 5-decimal formatting in Table G2 | all applied and verified |
| 13 | A | low | `page.py` checked `<svg>` via `root_el.iter("svg")`, which skipped namespaced `{http://www.w3.org/2000/svg}svg`; SVG y-axis ticks and legend contained raw ASCII `^` and `_` | updated SVG guard to `[el for el in root_el.iter() if el.tag.endswith("svg")]` (`len >= 1`), converted SVG exponents/subscripts to Unicode / `<tspan>`, and cleaned all table captions |

## Final verification checklist

1. `nice -n 10 env OMP_NUM_THREADS=1 wolfram/run_seat_guarded_wolfram.sh /usr/local/bin/wolfram check_scorecard.wls`: exit `0`, `138 of 138 (ALL PASS)`, `0` messages.
2. `build/oneelec_walls/oneelec_gates` (captured in `results/gates.log`): exit `0`, `143 passed, 0 failed`.
3. `python3 -W error scorecard_html.py` and `python3 -W error scorecard_section.py`: exit `0`, `0` warnings.
4. Two consecutive runs of `python3 -W error page.py`: exit `0`, `0` warnings, identical `176,016`-character (`179,601`-byte UTF-8) output (`sha256=c3fb3cc707f10063113ed69eb1856a5631676c9d404b29e7f5cdfe0c19a48497`).
5. XML/MathML/SVG/editorial audit: `599` standalone-valid `<math>` blocks, `1` standalone-valid `#rrggbb`-only `<svg>` block (`0` `var(--...)`, `0` ASCII `_`/`^`), `20/20` uniform-column `<table>` elements, `0` bare `<mi>𝒢</mi>`, `0` upstairs `BO`, and `0` forbidden vocabulary tokens.


---

## Realignment (2026-12-11)

- **Scope:** the page is realigned to the 1.11.0 message. Every surface type and every selector requirement (S1 to S6) is named; the surfaces are listed best first with the meaning of "best" stated; the action–surface pairings are said not to choose the atom, and "selects Surface C" is corrected to "gives the Gordon surface". Where the page gives the Pauli and Gordon surfaces as separate rows or results, it now says whether they coincide there (coordinator's note of 2026-12-11).
- **Classification:** content and framing (a definitions paragraph and table, a paragraph on the Pauli and Gordon surfaces, a note under the scorecard, a remark after the three-level comparison; the opening loses "cleanly", "capstone" is dropped, and several statements are reworded).
- **Baseline:** `sha256: 10c3264ab69f434d6b5c93b01a7e64726a8a9a0d195911d5787cda55598ba8df` (the page at commit 56981f8).
- **New page:** `site/articles/research-oneelec-surfaces.html`, `sha256: af1a6318da080e69134026dfa6631839f7011bf430c327b193541f7bae53c763`.
- **Review:** full review pending: Gemini, after 2026-12-12 20:48 CST. Reviewer: none yet (Codex is unavailable until 2026-12-16). The status in `site.json` is for the coordinator to set at merge.
- **Author's checks (not independent):** the page parses under `xml.etree.ElementTree`; `python3 tools/build_site.py --preview` reports 0 problems; the numeric tokens of the visible text, with code-like names masked, show none removed or changed, and added only numerals of the new text (the conditions "= 0", the fractions ½ and ¼ and "2 s_full" of the definitions table; the section numbers 1, 2, 3, 5, 7 and 9; the exponents and the coefficient 2 of M = c²/(E + 2c² − V); the factor 2M; the orbital labels 1s₁/₂ and 2p₃/₂; "M > 0"); the join check found 0 genuine joins (its one flag is the file name `check_scorecard.wls`); every permuted table was compared cell by cell with the old table, so that qualifiers such as "(ring)" and "(axial)" stay with their cells; no `Surface [A-Z]` (other than the title word), `Selector S[1-6]`, `QTAIM`, "centre", "magnetisation" or "polarisation" remains.

### Codes and their names

| Old code | New name | What the old code denoted | Symbol subscript kept |
|---|---|---|---|
| Surface A | the J⁰ surface | zero flux of ∇(u_mol,μ J^μ/c), which is ∇J⁰ in the nuclear frame; also the hydrogenic zero-flux spheres of the radii tables (sections 2, 3 and 8) | A |
| Surface M | the modulus surface | zero flux of ∇\|J\|, the modulus of the number four-current | M |
| Surface S | the scalar-density surface | zero flux of ∇(ψ̄ψ) | S |
| Surface B | the large-component surface | zero flux of ∇ρ_L | B |
| Surface Cp | the Pauli surface | zero flux of V_Cp = ½∇ρ_L + s_π[φ], the unweighted Pauli flow | Cp |
| Surface C | the Gordon surface | zero flux of the Gordon polarization P. The scorecard of sections 2 and 3 evaluates it as the bilinear P_bilin (`check_scorecard.wls`, function `selectorJetAt`, field "C"); the two-center study of sections 5 to 9 evaluates it as ¼(∇J⁰ + 2 s_full) (study record `SPEC.md`, `predictions.txt`). The table says which is which. | C |
| Cb (undefined on the old page) | the bilinear Gordon surface | the zero flux of P_bilin = −c Im(φ†σχ), which equals M(x)V_Cp for a stationary state of one energy; a diagnostic of the two-center study (study record) | Cb |
| Selector S1 | the state-and-gauge requirement (S1) | register section S: the selector is built from the state and nuclear data and is gauge invariant | code kept in parentheses |
| Selector S2 | the regularity requirement (S2) | regularity and the singular set | code kept in parentheses |
| Selector S3 | the basin-cover requirement (S3) | basins cover space without overlap, up to measure zero | code kept in parentheses |
| Selector S4 | the frame requirement (S4) | behavior under a change of frame | code kept in parentheses |
| Selector S5 | the large-c-limit requirement (S5) | limit as c goes to infinity | code kept in parentheses |
| Selector S6 | the nuclei-and-nodes requirement (S6) | behavior at point and finite nuclei and at nodes | code kept in parentheses |
| "S3 open" (four cells) | "basin-cover requirement (S3) open" | | |
| P3, P4, P6, P9, P10; P1, P2, PM1 | named in the first summary bullet and at the head of section 6 (the one-electron equivalence of the Pauli, bilinear Gordon and Gordon surfaces, the factor-of-two ratio, the R-stretch decay, the quasi-nodal antibonding-state saddle, the large-R sphere radii; the speed-of-light scaling, axial-ratio and modulus-surface predictions) | | code kept |

The criteria C1 to C7 (named in the page's table and headings), the groups G1 to G4 (named by their section headings) and the remaining prediction and gate identifiers keep the descriptions they already had. A sentence in the definitions paragraph now says that the letters A and B name the two atoms in Z_A, Z_B, N_A, N_B and Ω_A and in the argument of N_X(A), and that the subscript or superscript in parentheses elsewhere (z_A, Zr_S, N_X(A), Φ_P^C) names a surface.

Order on the page, best first: the J⁰ surface, the modulus surface, the scalar-density surface, the large-component surface, the Pauli surface, the Gordon surface, then the bilinear Gordon surface (a diagnostic). "Best" means meeting more of the seven imperative criteria of the scorecard in section 2, with the reviewed scorecard's order kept for surfaces that tie. The scorecard has two ties: the modulus and scalar-density surfaces, and the Pauli and Gordon surfaces. The opening says so and points to the paragraph after the table and to the note under the scorecard for the second pair.

### The Pauli and Gordon surfaces (coordinator's note of 2026-12-11)

The relation P = M V_Cp with M = c²/(E + 2c² − V) > 0 is derived in section 1 of the old page (it states that the Pauli flow has identical zeros and streamlines to the Gordon flow "for a single electron"). The page now says where it holds and where it does not.

| Place on the page | Holds? | What the page now says |
|---|---|---|
| table of surfaces (Pauli, Gordon, bilinear Gordon) | for one electron in a stationary state of one energy in the potential V | the rows of the Gordon and bilinear Gordon surfaces say which evaluation each part of the page uses (bilinear in the scorecard, derivative form in the two-center study) and that the bilinear equals M V_Cp for a stationary state of one energy; new paragraph after the table: same surfaces, same basins; a positive factor changes the speed along the flow and not its paths; the derivative form equals the bilinear on an exact state, up to the discretization residual of the B-spline solution (study `SPEC.md`, item P3); a state that mixes energies (the 2p₃/₂ witness of C2), a sum of spinors that solves no single Dirac equation (the spinor family of the surface-transport table) and a many-electron determinant break the relation |
| section 1, sentence after the decomposition | one energy | "for a single electron" becomes "for one electron in a state of one energy", because the family of the surface-transport table below is a single spinor that is not a state of one energy in one potential, and does not satisfy the relation |
| divergence-addition map (Pauli and Gordon rows) | surfaces coincide, divergences differ | caption: Q_Gordon = 2M Q_Pauli (Q_Pauli = ½ V_Cp, Q_Gordon = P in the rest frame), so the zero-flux surfaces coincide for one energy and the divergences differ; 2M tends to 1 as c grows |
| scorecard (Pauli and Gordon rows) | pass and fail agree on all seven criteria | note under the table: C3 and C4 read only the direction and the zeros of the field, which M does not change; the notes differ in C1, C5 and C7 (the fields are constructed differently) and in the causes listed for C3 |
| C2 witnesses | degenerate state and plane waves: yes (one energy); with 2p₃/₂ added: no | text after the witnesses: the helicity invariant is unchanged by a positive factor (zero for both in the degenerate state, equal for both on the plane waves, where M is constant); the curl values of the degenerate state differ through the term ∇M × V of ∇×(MV) = M∇×V + ∇M×V; 2p₃/₂ has another energy, hence another weight, so the fields differ in direction and the two helicity values differ. Source of the numbers: `scorecard.json` (`C2_curl_helicity`), which gives identical curl and helicity values for the two surfaces on the plane waves, helicity 0 for both on the degenerate state, and 0.35539 against 0.35505 with 2p₃/₂ |
| radii tables of the 2p₁/₂ state | yes | caption: "which coincide for one energy (section 1)" |
| surface-transport table (Pauli and Gordon rows) | no | caption: the spinor family adds the 1s₁/₂ spinors of the two atoms (Z = 40 and Z = 30, `check_scorecard.wls`), each with its own potential and energy; the weights differ between the two parts and the sum solves no single Dirac equation, so the saddles differ; for an eigenstate of the two-center problem they would coincide |
| population tables of groups G1 to G4 | yes, to the discretization residual | the G1 table lists the step from the Pauli surface to the Gordon surface and its caption the step to the bilinear Gordon surface; the paragraph after the table of surfaces explains both (the second is zero to rounding, the exact identity; the first is the discretization residual of the derivative form); G3 and G4 give one Gordon column, on the strength of the preregistered check P3 (sections 7 and 9) |

### Other changes

- The rows of the divergence-addition map table follow that order; the columns of the 2p₁/₂ radii table swap the large-component column with the scalar-density/modulus column; the five surface columns of the G3 table run J⁰, modulus, scalar-density, large-component, Gordon; the G4 table lists |J| before ψ̄ψ and its surface columns J⁰, modulus, scalar-density, Gordon. Cell contents move with their headings; no data cell is edited.
- Table of the seven criteria: the column "postulate / role" becomes "selector requirement or role"; the caption says that S1 to S6 are the six statements a selector must make (register section S, boundary-laws page).
- "selects Surface C" becomes "gives the Gordon surface"; "cures" becomes "removes"; "cannot rescue" and "genuinely rescues" become "cannot repair" and "repairs"; "genuinely" becomes "non-vacuously" (the page's own term); "cleanly", "decisively", "capstone", "Notice", "discovery", "uncovered" and "uncover" are replaced by plain wording.
- "QTAIM" becomes "AIM" (title suffix, footer, five body uses). "centre", "magnetisation" and "polarisation" take American spellings. The figure legend and caption: "X→Y is the shift from surface X to surface Y, with the symbols of the table of surfaces".

### Added text, for the reviewer to check

1. The paragraph and table at the head of "In short" (the action and the selector; the best-first criterion; the symbols; the seven surfaces with their conditions and flows). The statement that the Gordon surface is evaluated as ¼(∇J⁰ + 2 s_full), and the definition of the bilinear Gordon surface, come from the study record, not from the old page.
2. The paragraph after the table of surfaces, the note under the scorecard and the sentences added to the captions and to the C2 paragraph (the table above). Please re-derive the identity P = M V_Cp, the invariance of |V·(∇×V)|/(Z|V|²) under V → M V for a positive function M, the curl identity, and the factor 2M, and check each statement of the table against `scorecard.json`, `check_scorecard.wls` and `SPEC.md`.
3. A paragraph after the three-level comparison: a pairing joins an action with the zero-flux surface that each trial state carries as its boundary; the comparisons concern the action only, which supplies balance laws for every region.
4. The names given to P3, P4, P6, P9, P10 in the first bullet and to P1, P2, PM1 at the head of section 6.

### Open items

- The out-of-repository generator (`/home/ecbrown/.cache/qtaim-180/oneelec-surfaces-page/page.py`) still emits the old codes; the committed HTML is now the source.
- The page keeps its opening question ("Which zero-flux surface defines a relativistic atom ...?"); the lede loses "cleanly". `site.json` title and card are consistent with the page.
- The scorecard's cell for the Gordon surface in C3 lists only the 2p₁/₂ nuclear repeller, whereas the Pauli cell also lists the 2s₁/₂ node; both rows give Fail, and the new note says that the causes listed differ. The cell text is unchanged because it comes from the study's checks.
