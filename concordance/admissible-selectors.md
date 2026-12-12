# Admissible selectors in the code: design (for the maintainer's decision)

*2026-12-12. Proposal, unreviewed. "Kosher" in the maintainer's request is read here as "admissible": a candidate field for the
selector of the atoms that passes the five marks of section 9 of the First Principles page. Data source:
`site/first-principles/selectors.json`, checked by `tools/build_first_principles.py` against the claims of the page.*

## Tiers (maintainer, 2026-12-12)

All five marks: **Green** (admissible). Four: **Yellow** (provisional: used only with the failed mark reported on every result). Three or fewer: **Red** (diagnostic, never an atom definition). A mark counts when it is shown to hold or does not apply to the field (maintainer, 2026-12-12); failed and open marks do not count. The registry stores `marks_met`, `tier` and `best_case_tier` and the builder recomputes them. Today: Green are `rho`, `rho_u`, `f_of_rho`; Yellow none; Red the rest, of which `rho_prop` and `gamma_MC` have best case Green and `rho_S` best case Yellow.

In the API (item 2 below) the tier is a field of the selector info and of every result: `QTAIM_TIER_GREEN`, `QTAIM_TIER_YELLOW`, `QTAIM_TIER_RED`. A Yellow call must be given the failed mark in the result; a Red call returns `role = diagnostic`.

## Today

The library has no selector abstraction. The nonrelativistic basin and topology APIs are the density $\rho$; the Dirac polar routine
returns the electron-sector density $\Gamma_e=J^0$ and its polar bilinears; the multicomponent field $\Gamma_{\mathrm{MC}}$ is a proposed
notation (CONVENTIONS.md section 6, item 6). `QTAIM.h` mentions a "horizon selector" only for the Compton scale
$\lambda_C$ (0 on $\mathcal{L}_{\mathrm{BO}}$, $1/c$ on $\mathcal{L}_{\mathrm{chem}}$). Which field an analysis used is implicit in which
function was called.

## Proposal

1. **A registry of candidates, with their marks.** Each entry: identifier, the field in words and in symbols, the slice it needs, the marks M1 to
   M5 (yes, no, not applicable, open), the tier (green, yellow, red), the best-case tier and the verdict and the claims of the page that justify it. The first
   version is `site/first-principles/selectors.json` (done, ten entries). The page's section 9 table and the registry must agree; the
   builder checks that an admissible entry has all five marks yes.
2. **A C query API, no change to existing calls.** `qtaim_selector_count`, `qtaim_selector_info(index, info*)` returning the
   fields above as static strings and small enums, and `qtaim_selector_admissible(id)`. Pure functions on static data (principle 3),
   generated from the JSON by a script so that there is one source. A test compares the generated table with the JSON and with the
   page's claims.
3. **Selector as an explicit argument of the basin and topology entry points.** New `_sel` variants taking a selector id and, where
   needed, the slice vector $u$; the existing functions stay and mean `rho` (nonrelativistic) or `rho_u` with the nuclear rest frame
   (Dirac). A call with a `diagnostic` selector returns its field and critical points but is labelled in the result
   (`role = diagnostic`) and refuses to report atomic populations as atoms; a call with an `open` selector is allowed only when the
   caller sets an explicit flag, and the result carries `open_competitor = 1`.
4. **Evaluators for the Dirac candidates.** From the existing spinor handle: $\rho_u$ for any unit timelike $u$ (the density of the
   slice), $\rho_S=\bar\psi\psi$, $\rho_P=\bar\psi i\gamma_5\psi$, hence $\rho_{\mathrm{prop}}=\sqrt{\rho_S^2+\rho_P^2}$, the Eckart
   velocity $v=J/(c\rho_{\mathrm{prop}})$ and the Lorentz factor $\Lambda=u\cdot v$ as per-point outputs (section 10.3 of the page). These make the open competitor comparable
   with $\rho_u$ on every DIRAC example: where does $\Lambda$ differ from 1, and do the basins differ.
5. **Reporting (principle 5).** Every result records the selector id, the slice, the marks and the verdict, beside the raw closure residuals that are
   already reported. A field that fails a mark is never forced to behave as an atom definition.
6. **Wolfram and the website.** The native Wolfram mirror gets the same registry as an association; the Zoo and the example pages read the
   selector and verdict from the result file.

## What needs the maintainer

- (Settled 2026-12-12: the tiers above, from the five marks; a mark that does not apply counts as met.)
- Whether `rho_prop` and `gamma_MC` are allowed in the API at all, flagged as open, or are kept as research code until an action is found for them.
- Whether the registry belongs in the ABI (a public header change, amalgamation and host forks follow) or first as a data file and a
  Python and Wolfram tool, with the C API after the 1.12.0 plan item 3 (surface brackets and the density-approximation interface), which touches the same entry points.
- The order against the other 1.12.0 items (HANDOFF Part 12).

## Done 2026-12-12 (maintainer: "yes to C", the public C API now)

- `tools/gen_selector_registry.py` writes `src/qtaim_selector.c` from `site/first-principles/selectors.json` (the tier of every entry is recomputed from its
  marks; `--check` compares the committed C file with the data).
- `include/QTAIM.h`: `qtaim_selector_info`, `QTAIM_MARK_*`, `QTAIM_TIER_*`, and four pure functions: `qtaim_selector_count`,
  `qtaim_selector_get`, `qtaim_selector_find`, `qtaim_selector_tier_of_marks`. The registry evaluates no field.
- `CMakeLists.txt`: the source in the library and the amalgamation; the tests `stack1_selector`, `stack1_selector_amalgamated` and
  `selector_registry_generated`. All three pass in a fresh out-of-source build (`build/selector-test`).

Not done: the `_sel` entry points that take a selector id and a slice, the evaluators for the Dirac candidates ($\rho_S$, $\rho_P$, $\rho_{\mathrm{prop}}$, the
Eckart velocity and the Lorentz factor $\Lambda=u\cdot v$), the result fields that record the tier, the Wolfram mirror of the registry and of the
`calling` tests, and the host forks. $\Gamma_{\mathrm{MC}}$ and $\rho_{\mathrm{prop}}$ are in the registry as Red (diagnostic) entries, as the maintainer's tier rule allows.
