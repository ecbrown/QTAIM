# AIM 1.11.1

A point release of AIM 1.11.0. The library computes the same numbers as 1.11.0. The changes are a build fix, the
way the SCF checks read DIRAC input, and the website.

- **Windows builds.** The single-file amalgamation builds again with MSVC and clang-cl. `<windows.h>` defines `near`
  as an empty macro, and the amalgamation carries it into every module. The cartoon-seeded search used `near` as a
  variable name, and MSVC also rejected a local variable that shadowed another. Both are renamed. On Linux the object
  code of the two files is unchanged. The toy program and the tests build with MSVC and MinGW as well: the toy
  program shifts a 64-bit one where its result is 64-bit, a test prints sizes in a form that the MinGW runtime
  knows, and the C++17 check of the header sets up the compiler's environment under a Visual Studio generator.
- **Compiler launchers.** The C++17 check of the header now works when the C compiler is a launcher such as `zig cc`
  (the launcher's first argument was dropped, and `zig cc` rejects `-fsyntax-only`). The check compiles to the null
  device in that case. No library code changed.
- **Selector registry (additive).** The public header gains `qtaim_selector_info`, `QTAIM_MARK_*`, `QTAIM_TIER_*` and
  `qtaim_selector_count`, `_get`, `_find` and `_tier_of_marks`: a read-only table of the candidate selectors of the First
  Principles page with their marks and tiers, generated from `site/first-principles/selectors.json`. It changes no
  calculation. The release also carries the First Principles and Standard Model pages and the new Lean modules.
- **Test coverage of this release.** The full suites (221 tests) passed at commit `2cec420` on Linux with gcc and clang
  and on macOS with Apple clang (with and without OpenMP), LLVM 23 and gcc 15. At the release commit the quick suite
  (168 tests) passed on Linux with gcc, clang, icx and `zig cc`, and on macOS with Apple clang and `zig cc`. On
  Windows, MSVC and clang-cl build the library and the tests without errors, but the full suites were not finished
  for this release: the runs at `2cec420` stopped or were still running, with 34 (MSVC) and 46 (clang-cl) tests
  passed and no failure. MinGW, icx and `zig cc` were not run on Windows for this release.
- **DIRAC input.** DIRAC reads the first seven characters of a keyword, so `.OPEN SHEL` is its open-shell directive.
  The SCF reference check, its Wolfram Language version and the packer now read it the same way. The packer also
  reads the typed Kohn–Sham PBE references.
- **Website.** Thirty-four of the 54 pages that 1.11.0 left in review passed a new full review and are published
  again. Among them are the introduction, the glossary, and the pages on the selector and the action. Of 109 pages,
  89 are published and 20 stay in review. Sections are numbered from 1. The Dirac zoo draws water with the oxygen on
  top, and the gallery of molecular graphs draws its bond paths heavier.

# AIM 1.11.0

This release determines the atoms by a selector and checks the results the website relies on in Lean. The library,
the website and the documents now give one account. The calculation gives the fields. The action gives balance laws
for every region. The selector determines the atoms. AIM is computed on them.

## The selector and the proofs

- The atoms are the basins of the gradient of the electron number density J⁰ = ψ†ψ, taken in the rest frame of the
  nuclei (the selector postulate, register entry E9). The determination theorem states when an invariant region
  with one maximum agrees with that maximum's basin up to a set of zero volume.
- A formal surface law. Take a local, first-order boundary condition that determines the atoms on a class of fields
  containing the Gaussians. That condition is the zero-flux condition. A region that meets it agrees with the basin of
  its marked point up to a set of zero volume. The existence of atoms for general basins remains open.
- Sixty-seven headline statements are proved in Lean using only the three standard axioms, and the maintainer has
  approved them; `lean/HEADLINES.md` lists them. Each approval is recorded against a hash of the statement and its
  plain words. That hash now also covers the field order of every structure the statement uses.
- The register of postulates is at version 1.5. It adds the atomic potential energy and atomic energy (E7) and the
  conditional quantum metric with its Berry curvature (E8).

## Library

- Density jets to order 6 (`qtaim_eval_density_jet`; `qtaim_eval_ao_jet` now takes orders 0 to 6). The status
  `QTAIM_ERR_PRECISION` names an order that cannot be computed precisely.
- Separate regions of the critical-point search (`QTAIM_CPS_SEPARATE_REGIONS`, `qtaim_cp_regions`).
- An opt-in cartoon-seeded critical-point search (`qtaim_search_critical_points_cartoon`). Atom-centered expansions
  propose the seeds. Newton's method on the exact density refines every point. When a guarantee fails, the exact
  search takes over. On molecules it uses 1.03 to 1.75 times fewer density evaluations, and up to 58 times fewer for
  well-separated atoms at a low floor (`reviews/cartoon-seeded-search-2026-12-11.md`).
- The ray integrator carries ascents past nearly degenerate critical points, and it requires each listed attractor
  to be a maximum. As a result three outputs change slightly: the oxygen of water by 3.5e-8 in N; the tail basins of
  H2+ by 1e-16; and the central basin of a three-Gaussian model by 1.1e-5
  (`reviews/111-ray-port-wolfram-ai-2026-12-11.md`).
- State identification. C checks compare a program's one-particle density matrix with the archived WFX
  (`qtaim_state_check_rdm`, `qtaim_state_check_spectral`, `qtaim_state_check_scf`). Wolfram verifiers read DIRAC's
  COSCI, MP2 and CCSDG files, and they reproduce the verdicts of the earlier verifiers on all 102 archived cases. The SCF
  verifier reproduces all 8 archived SCF receipts. It types the calculation as SCF, AOC or KS-PBE, so one archived
  B3LYP case that the earlier verifier accepted is now reported as unsupported (`reviews/dirac-scf-verifier.md`).
- The batch evaluators and the zero-flux solver report allocation failures as `QTAIM_ERR_NOMEM`.
- The Wolfram bridge binds 13 more C functions, checks every context it creates, and uses all processors by default.

## The website

Every page was realigned to the account above and reviewed again. New pages treat the selector, and the action
with its balance laws, and the glossary was extended. A page calls a statement "proved in Lean" only when the
statement is an approved headline. The published site holds the pages whose review passed; the rest stay in review.

## Limits and development

- Some of this release's text has been read only by the Wolfram AI reviewer. Codex reads it again in 1.11.1, as do
  the Windows and macOS test runs.
- The natural-flow basin integrator does not converge on LiH. The default entry falls back to the ray cubature,
  which converges.
- Five items move to 1.11.1:
  - the test-suite review;
  - the remaining critical-point findings;
  - further geometric-algebra statements in Lean;
  - the manual retold selector first;
  - the reconciliation with register 2.0.

  The 1.12.0 plan is in Part 12 of `HANDOFF.md`.
