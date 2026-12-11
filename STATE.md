# State

Live status: read it first, update it last, keep it under 100 lines; earlier handoffs in [HANDOFF.md](HANDOFF.md).

*Updated 2026-12-11.*

## Focus

1.11.0 (maintainer, 2026-12-11): numerics; selector theory with Lean proofs, surface law included; the DIRAC state
verifiers (rest of HANDOFF Part 1); the manual retold selector first; the whole site realigned; then version bump,
full suites, NUC and Mac, docs, tag and push on a go. To 1.12: QC programs after DIRAC, item 4 library code, the
indices, spinor and noise-atom ports, worktree patches, 𝒢_chem beyond the surface law.

## Open

0. **Close the cleanup.** Landed: the snapshot merge, the Wolfram patch, docs, three Wolfram faults fixed. Branch
   evaluation done: 11 branches with nothing to merge deleted, 18 worktrees removed (all in
   `~/src/.backup/QTAIM-refs-2026-12-11/unmerged-branches-2026-12-11.bundle` and `.../QTAIM-worktrees-2026-12-11/`).
   Merge order for the rest: dev-1.8.0-jets (exact-zero occupations; status -9 clash); qtaim (roadmap taken; its
   Python tool to be ported, no exception); dev-1.8.0-regions; dev-1.8.0-open (codes -10..-14; needs dev/toylc;
   publishing the dev/ sources is the maintainer's call); fix171-basin (regression test, ray port); fix171-wl (13
   bridge bindings); dev-1.8.0-lean, then 2.0's Aim* modules (re-ask approvals); extracts (worker allocation
   failures, toy sources, bg-* trio, CITATION.cff, dev/toyweb); after ports fix172-noise-atom and indices (real
   lambda, delta); later the spinor evaluators and two saved worktree patches. Then remove `build/merge-item0`.
   CITATION.cff in (`bbd173d`, name only). Push held until 1.11.0 is ready (maintainer).
1. **Optimize the tests** (in progress). Done (`9c83c50`..`3b491ed`): RelWithDebInfo, every processor, surgical
   splits (each also from the amalgamation), one serial check per kernel, a coverage build and change-based
   selection. GCC, all pass: 1359 s before, 1162 s now; the three largest (65%) wait on item 2. Next: profile the
   conventions test; a coverage map from the whole suite; review each test's purpose (removing one needs an OK).
   Compilers: Clang 23 1201 s, icx 1247 (needs `-fp-model=precise`); MSVC and MinGW pass; Mac GCC 15 passes, clang
   after `-ffp-contract=off`. Open: the new loop on Mac and icx; Accelerate.
3. **State identification for every QC program** (plan approved 2026-12-11). Programs, in order: DIRAC, OpenMolcas,
   Dalton, LSDalton, PySCF, CP2K, COLUMBUS, Elk, Psi4, ORCA, NWChem, GAMESS (US), Quantum ESPRESSO, ABINIT, CRYSTAL,
   ADF/AMS, Q-Chem, Molpro, ReSpect, ChronusQ (from the roadmap), BAGEL, FHI-aims, Octopus, GPAW, VASP (commercial
   licences to check); cross-checks critic2, Multiwfn, TOPOND, the Henkelman code; not AIMAll. Three named C checks
   and a 1-RDM accessor, each with a Wolfram version, bridge wrapper and agreement test; verifiers are Wolfram
   scripts that read the program's files and write receipts (libqtaim version, SHA-256). In: accessor, spinor 1-RDM
   and spectral checks (`29fad09`, `00eea47`), Wolfram half (`fcc4e80`), roadmap (`b758778`), findings 3 and 2
   (`8e3470d`, `60566ef`); finding 5 needs no change. Next: verifiers for COSCI, MP2, CCSDG on the archived cases
   (baseline `build/state-baseline-2026-12-11/SUMMARY.md`: 895 of 901 crossed controls rejected, the 6 degenerate H3
   ones not); the SCF check (typed KS-PBE logic); then the programs above.

## Queue (in order)

2. **Basin integration.** The default path refuses where its flow and ray fallback disagree (`df3d9dc`). Approved:
   port fix171-basin's ray rewrite; screening at e^-60 with the Wolfram reference (bit-for-bit check running). In:
   load balancing (`59ad3ba`), product cutoff (`fc28f7b`), the kernel restructure (`109a80a`, bit for bit). Next:
   screening at e^-60 with the Wolfram reference changed to match; a `perf annotate` of both kernels (exp, pow, the
   orbital contraction); points in batches so the contraction is a BLAS product; primitives as structure of arrays.
   The lever: the surface bisection, 58% of the time; loosening it needs an OK. The maintainer chose surface-model
   brackets (kind 5): first the bit-identical form (the cartoon predicts the bisection path, the full density checks
   that interval's ends, exact bisection resumes). Review findings 1, 4, 6.
4. **Cholesky** (maintainer, 2026-12-11). The question: what basis-set reduction conserves the information content of
   the topology of ρ or J0, with an Occam principle (see better starting values, below). Also: pivot the zero-ODE
   surface fit's Cholesky solve (or QR); `dpstrf` for density fitting. First experiment (maintainer: something for
   nothing, apples to apples): on the 13 test wavefunctions, fitted densities (pivoted Cholesky, nested ranks) and
   atom-centered expansions (kinds 2, 3: maintainer's choice); record the rank at which critical points and molecular
   graph match, the persistence margin (pairs above twice the sup error survive) and the cost per evaluation; drop it
   below a few-fold gain. The cartoon finds, seeds and brackets; reported numbers come from the full density.
5. **Selector theory.** `SelectorDetermination.lean` (standard axioms, Codex review applied) and register 1.4 are in;
   the selector postulate is E9 (unmerged register 2.0 uses E7, E8; its E1, E2, E6 differ). Surface law (target
   approved): part 1 in (`1261814`, covariance forces the gradient); next angle reduction and rigidity, no basin of
   positive volume for divergence-free flows (2.0's AimLiouvilleFlow), the Maxwell source forcing J0, no surface
   stationarity of the full action where E^2 > B^2, the overdetermined free boundary (HANDOFF Part 11); then the
   combined statement for approval and a Codex review. Also: merge dev-1.8.0-lean, close the 163 checker gaps, record
   the seven headlines; reconcile with register 2.0; 𝒢_chem formal.
6. **Realign the site, manuals and documents** (maintainer, carte blanche; the whole site in 1.11.0; one exemplary
   AIM exposition replicated): one message, plain prose (AGENTS.md). Glossary rules: every term in neither McQuarrie
   nor Bader; theirs as originally stated; our changes annotated with figures, molecular graphs and examples; a
   story. Draft `site/articles/glossary.html` (in review; 54 entries; six computed figures; the old page stays live
   until it passes). Snapshot page `bg-gradient-flows`, source of three figures, registered in review; nine other
   snapshot articles are unregistered (compare site/articles with site.json). Next: terms from the 2.0 glossary
   (Poynting flux, Fubini-Study metric, Berry curvature, worldsheet, shape operator, Dirac traction, cumulant modes,
   convective current, kinetic momentum), the full term audit, the reviews (Codex reviews the glossary, maintainer's
   choice); then the site, the manual, README, CONVENTIONS §6, the Lean headlines and the 30-odd top-level plan
   files.
- Where H₂⁺/HD⁺ stands on the ladder to full `L_chem`; docs, site and code in sync.
- Better starting values, never final numbers (maintainer): coarse sampling seeds the fine integration
  (`schemas/natural-geometry-v1.md`); later a library of transferable atoms (`manual/transferability.adoc`).
- Site caching: pages on GitHub Pages (10-minute cache); scene data from `ftp.ericcbrown.com` via Caddy (keep CORS).
- Harness readiness (maintainer): presets, sanitizers, clang-tidy, fuzzing, JUnit, timings; CI needs a go.
- Port the other Python tools in `tools/` (37 files, about 15,500 lines) to C or Wolfram Language.

## Checkouts and branches
- `~/src/QTAIM` is on `dev-1.11.0`, ahead of `origin/dev-1.11.0`. Pushing would publish notes not committed before;
  push nothing without the maintainer's go. Local `master` is at `52ab39c`; `origin/master` is v1.10.0 (`e7f7a18`).
- Saved work: `~/src/.backup/QTAIM-worktrees-2026-12-11/` and `~/src/.backup/QTAIM-main-checkout-2026-12-11/`.
- `build/qtaim-1100/` is the former `QTAIM-1100/build/`; `MOVED-FROM.txt` there maps old paths and six ended runs.
- `lean/.lake`, `lean/LEDGER.md` and `lean/ledger.json` show as untracked until the merge brings `lean/.gitignore`.
- Until reboot: profiling on (`perf_event_paranoid=1`, `ptrace_scope=0`); the NVIDIA driver is mismatched.

## Running processes

- Two background agents of this session (the Wolfram half of item 3; the branch evaluation); no other process.

## Decisions (2026-12-11)

- Tests are surgical: one feature or case each, built against libqtaim and the amalgamation.
- `TMPDIR` for ecbrown is `/run/media/ecbrown/ssd4t/ecbrown/tmp` (private, NOCOW).
