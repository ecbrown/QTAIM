# State

Live status: read it first, update it last, keep it under 100 lines; earlier handoffs in [HANDOFF.md](HANDOFF.md).

*Updated 2026-12-11.*

## Focus

1.11.0 (maintainer, 2026-12-11): numerics; selector theory with Lean proofs, surface law included; the DIRAC state
verifiers (rest of HANDOFF Part 1); the manual retold selector first; the whole site realigned; then version bump,
full suites, NUC and Mac, docs, tag and push on a go. To 1.12: QC programs after DIRAC, item 4 beyond the seeded
search, the indices, spinor and noise-atom ports, worktree patches, 𝒢_chem beyond the surface law, a Bader (1990)
concordance (chapter 8 under way).

## Open

0. **Close the cleanup.** Landed: snapshot merge, Wolfram patch, docs; 11 branches deleted, 18 worktrees removed
   (backups in `~/src/.backup/QTAIM-{refs,worktrees}-2026-12-11/`); roadmap; CITATION.cff (`bbd173d`). On
   `merge-item0` (`build/merge-item0`, not yet on dev): jets (public API approved 2026-12-11; manual, version notes,
   spelling next), toy, dev/toylc, dev/toyweb, dev/toynb (draft; the maintainer's own-check sentence pending). Next
   there: the regions fixes (R1-1, R1-3, R1-7; Gemini recheck), the fix171-basin ray port; toyweb follow-ups on their
   own branch. To 1.12 (maintainer): dev-1.8.0-open (Codex F1-F6), dev/integrator. Later: fix171-wl (13 bindings);
   dev-1.8.0-lean, then 2.0's Aim* modules (re-ask approvals); extracts; after ports fix172-noise-atom and indices;
   spinor evaluators; two saved patches. Push held until 1.11.0 is ready.
1. **Optimize the tests** (in progress). Done (`9c83c50`..`3b491ed`): RelWithDebInfo, every processor, surgical
   splits (each also from the amalgamation), one serial check per kernel, a coverage build, change-based selection;
   GCC 1359 s before, 1162 s now; the three largest (65%) wait on item 2. Next: profile the conventions test; a
   whole-suite coverage map; review each test's purpose (removal needs an OK). Clang 23 1201 s, icx 1247
   (`-fp-model=precise`); MSVC, MinGW pass; Mac GCC 15 passes, clang after `-ffp-contract=off`. Open: the new loop on
   Mac and icx; Accelerate.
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

2. **Basin integration.** The default path refuses where its flow and ray fallback disagree (`df3d9dc`; its Wolfram
   assertion fixed after). In: load balancing (`59ad3ba`), product cutoff (`fc28f7b`), kernel restructure (`109a80a`,
   bit for bit). Approved: screening at e^-60 with the Wolfram reference (A/B running); the fix171-basin ray port
   (merge agent). Next: `perf annotate` of both kernels; points in batches; primitives as structure of arrays. The
   lever is the surface bisection, 58% of the time (loosening needs an OK): surface-model brackets, bit-identical
   form first. Review findings 1, 4, 6. From item 4: the critical-point search grows without bound (max_cps caps only
   the output); axial noise points listed as rank 3 without the degenerate flag (uranyl); the default floor misses
   bond points below 1e-10; the bond-path tracer ends only at nuclei.
4. **Cholesky and basis reduction.** Experiment done (`build/item4-cartoon-2026-12-11/`): atom-centered expansions
   keep the robust topology at lmax 0 (13 of 14 systems), 13-48x cheaper (uranyl 984x); as seeds they cut exact
   evaluations 100-2000x. Fitted densities dropped. In 1.11.0 (maintainer): an opt-in cartoon-seeded critical-point
   search (exact Newton, persistence guarantee, danger zones, Poincare-Hopf fallback); agent building it.
5. **Selector theory.** `SelectorDetermination.lean` (standard axioms, Codex review applied) and register 1.4 are in;
   the selector postulate is E9 (unmerged register 2.0 uses E7, E8; its E1, E2, E6 differ). Surface law (target
   approved): part 1 in (`1261814`, covariance forces the gradient); next angle reduction and rigidity, no basin of
   positive volume for divergence-free flows (2.0's AimLiouvilleFlow), the Maxwell source forcing J0, no surface
   stationarity of the full action where E^2 > B^2, the overdetermined free boundary (HANDOFF Part 11); then the
   combined statement for approval and a Codex review. Also: merge dev-1.8.0-lean, close the 163 checker gaps, record
   the seven headlines; reconcile with register 2.0; 𝒢_chem formal.
6. **Realign the site, manuals and documents** (maintainer, carte blanche; the whole site in 1.11.0): one message,
   plain prose (AGENTS.md); one naming standard for the surface types (HANDOFF Part 11). Glossary passed and live
   (`5bf792d`). Ten agents realign the pages in worktrees (the restored critical-points essay, nine new ladder pages,
   new selector and action pages, a structure draft); site.json titles and cards are set at merge and shown to the
   maintainer before docs are rebuilt. Then the manual retold selector first, README, CONVENTIONS §6, the Lean
   headlines, the top-level plan files. Glossary terms to add from 2.0: Poynting flux, Fubini-Study metric, Berry
   curvature, worldsheet, shape operator, Dirac traction, cumulant modes, convective current, kinetic momentum.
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

- Background agents of this session: ten site agents, the merge agent, the toyweb follow-ups, the cartoon-seeded
  search, the chapter 8 rederivation; the screening A/B; the Wolfram calling test on a clean tree (`build/wlfix-wt`,
  `build/wlfix-b`; remove both after).

## Decisions (2026-12-11)

- Reviews: Codex is out for the account until 2026-12-16 22:35 CST (ten agents at once used it up); agy's Gemini
  resets 2026-12-12 20:48 CST. Maintainer's split: Gemini (agy, gemini-4-carbon-high) for pages, documents and the
  regions recheck from Saturday night; Codex for the other code from Wednesday night; a page changed only
  mechanically gets a fresh Sonnet low-effort quick check. At most two at a time. Packages are in the session
  scratchpad (tmpfs): copy them to `build/review-packages/` before a reboot.
- Tests are surgical: one feature or case each, built against libqtaim and the amalgamation.
- `TMPDIR` for ecbrown is `/run/media/ecbrown/ssd4t/ecbrown/tmp` (private, NOCOW).
