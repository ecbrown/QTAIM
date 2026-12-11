# QTAIM handoff

This file brings the project's handoff notes together. Read the next section first. The ten parts after it keep their source text, with heading levels lowered by one and links between the former files pointed at the matching part. Each part names its source.

## Read this first

*State on 2026-12-11.*

### Releases and branches

- `v1.9.0` and `v1.10.0` are tagged. The 1.10.0 release head `e7f7a18` is on `origin/master`, `gitlab/master` and `gitea/master`, as recorded by this repository's remote-tracking refs.
- Work continues on branch `dev-1.11.0` (head `20c0302`, 2026-12-10). Thirteen of its commits are not on `origin/dev-1.11.0`.
- The local `master` of this checkout is at `52ab39c` (2026-12-06). Its working tree holds uncommitted work that is on no branch: most of the text below, `DIRAC_MAXWELL_ROADMAP.md`, `manual/transferability.adoc`, new Lean files under `lean/QtaimProofs/`, the `build/transferability-*` results and most of the planning files listed at the end of this section. Bringing it together with `dev-1.11.0` is a maintainer decision.

### Where to resume

[Part 1](#part-1-1110-campaign-checkpoint) is the latest checkpoint. It pauses the 1.11.0 DIRAC campaign. Follow its resume sequence. The first step validates seven finished AIM/HDF5 replays before any change to the coverage ledger. The campaign plan is `V111_PLAN.md` and the 1.10.0 release record is `RELEASE_1_10.md`. Both are on `dev-1.11.0`.

Branch `dev-1.11.0` holds newer copies of some merged material. Read them with `git show dev-1.11.0:<file>`.

- `PERFORMANCE_HANDOFF.md` adds a 1.10.0 molecular-density baseline log to [Part 2](#part-2-code-audit-and-performance).
- `MULTICOMPONENT_HANDOFF.md` adds sections on the evolving natural atom and natural interatomic surface to [Part 6](#part-6-multicomponent-qtaim-and-rdms).
- `FLAGSHIP_CUT.md` and `FLAGSHIP_VIEW_MAP.md` carry the published 1.9.0 text. The untracked copies in this checkout differ slightly. The `dev-1.11.0` copy of `FLAGSHIP_FOLLOWUP.md` adds sections on electronic states through relativistic dissociation and on synthetic geometry controls.

Six processes started on 2026-12-09 are suspended (state `T`). Five are OpenMolcas and Dalton replays that read inputs under `/home/ecbrown/src/QTAIM-1100/build/basin-trace-repair/recalibration-inputs`. The sixth is a `run_cage_basin.py` run in `/home/ecbrown/src/QTAIM-1100/build/basin-trace-repair/natural-pilot/flow-probe/settle`. Part 1 does not mention them.

The progress board shows `~/.local/state/qtaim-desk/progress.txt` and `questions.txt`, with details in `status.json`. They were last written on 2026-12-10 at 11:18.

The files merged here are saved as they were in `/home/ecbrown/src/.backup/QTAIM-handoffs-2026-12-11/`.

### Separate planning files

These stay in their own files. Titles are quoted from each file.

| File | Git | Title |
| --- | --- | --- |
| [DIRAC_MAXWELL_ROADMAP.md](DIRAC_MAXWELL_ROADMAP.md) | untracked | Dirac-Maxwell QTAIM across L_chem: roadmap |
| [FLAGSHIP_CUT.md](FLAGSHIP_CUT.md) | untracked | A moving AIM surface in H₂⁺ and HD⁺ |
| [FLAGSHIP_FOLLOWUP.md](FLAGSHIP_FOLLOWUP.md) | untracked | flagship-followup |
| [FLAGSHIP_VIEW_MAP.md](FLAGSHIP_VIEW_MAP.md) | untracked | Reading the flagship graphics |
| [AIM_GRAPHICS_MAP.md](AIM_GRAPHICS_MAP.md) | untracked | AIM graphics in the flagship |
| [V180_PLAN.md](V180_PLAN.md) | untracked | libqtaim 1.8.0: battle plan |
| [V180_BRIEF.md](V180_BRIEF.md) | untracked | 1.8.0 brief: the maintainer's messages, verbatim |
| [CAUSAL_QTAIM_BRIEF_AUDIT.md](CAUSAL_QTAIM_BRIEF_AUDIT.md) | untracked | Audit of the proposed causal-QTAIM research brief |
| [HOST_SYNC_SPEC.md](HOST_SYNC_SPEC.md) | untracked | Quantum chemistry programs and AIM |
| [SPACETIME_CP_SPEC.md](SPACETIME_CP_SPEC.md) | untracked | Spacetime critical-point locators: gas, solid, liquid |
| [CORRECTNESS_AUDIT.md](CORRECTNESS_AUDIT.md) | modified | Correctness first (maintainer, 2026-12-04): no new content is published until this is done |
| [SITE_BACKLOG.md](SITE_BACKLOG.md) | modified | Site and library backlog (maintainer request of 2026-12-04) |
| [INTEGRALS_SPEC.md](INTEGRALS_SPEC.md) | untracked | Native integrals engine: bringing it up to scratch (maintainer request, 2026-12-04) |
| [INTEGRALS_LOG.md](INTEGRALS_LOG.md) | modified | Native integrals engine: work log (branch `ints`, from master 1a5c065) |
| [LIBRARY_LIST.md](LIBRARY_LIST.md) | untracked | Library list (compiled 5 December 2026) |
| [LIBRARY_VALIDATION_SPEC.md](LIBRARY_VALIDATION_SPEC.md) | untracked | Library repair-and-validation pass (approved by the maintainer 2026-12-04; starts after fix2 and ints are merged) |
| [ONE_SWEEP_SPEC.md](ONE_SWEEP_SPEC.md) | untracked | One-sweep molecular integrator with groups (design note, maintainer idea 2026-12-04; build after the validation pass) |
| [AU4_FIELD_BENCHMARK.md](AU4_FIELD_BENCHMARK.md) | untracked | Au4 field-response benchmark (requested 2026-12-04) |
| [BADER_SYMBOL_COVERAGE.md](BADER_SYMBOL_COVERAGE.md) | untracked | Computational coverage of Bader’s List of Symbols |
| [BADER_VISUAL_COVERAGE.md](BADER_VISUAL_COVERAGE.md) | untracked | Visual coverage of Bader’s List of Symbols |

## Contents

| Part | Source | Status |
| --- | --- | --- |
| [1. 1.11.0 campaign checkpoint](#part-1-1110-campaign-checkpoint) | `CHECKPOINT_1_11_0.md` in `QTAIM-1100` | Latest resume point. The campaign paused on 2026-12-10. |
| [2. Code audit and performance](#part-2-code-audit-and-performance) | `PERFORMANCE_HANDOFF.md` | Audit at `e42b91d`, update 2026-12-03. A longer copy is on `dev-1.11.0`. |
| [3. Science and code conformity](#part-3-science-and-code-conformity) | `SCIENCE_HANDOFF.md` | Audit at `e42b91d`, update 2026-12-03. Later additions are on no branch. |
| [4. Field response](#part-4-field-response) | `FIELD_RESPONSE_HANDOFF.md` | Field rung and dissociation target. Additions are on no branch. |
| [5. H2+ and HD+ finite-mass response](#part-5-h2-and-hd-finite-mass-response) | `MASS_RESPONSE_HANDOFF.md` | Fixed-R study, review passed (2026-12-03). One addition is on no branch. |
| [6. Multicomponent QTAIM and RDMs](#part-6-multicomponent-qtaim-and-rdms) | `MULTICOMPONENT_HANDOFF.md` | Multicomponent field and RDM contract. Newer sections are on `dev-1.11.0`. |
| [7. H2+ dissociation control and the internuclear plane](#part-7-h2-dissociation-control-and-the-internuclear-plane) | `IAS_CONTROL_HANDOFF.md` | 2026-12-03 and 04, labelled not reviewed. On no branch. |
| [8. IAS optimal-control audit](#part-8-ias-optimal-control-audit) | `IAS_OPTIMAL_CONTROL_HANDOFF.md` | 2026-12-03, labelled unreviewed. On no branch. |
| [9. Open-atom Mori-Zwanzig](#part-9-open-atom-mori-zwanzig) | `OPEN_ATOM_MORI_ZWANZIG_HANDOFF.md` | Paused on 2026-12-03. On no branch. |
| [10. Architecture and earlier checkpoints](#part-10-architecture-and-earlier-checkpoints) | previous `HANDOFF.md` | v1.4.0 architecture and earlier checkpoints, marked historical. |

---

## Part 1: 1.11.0 campaign checkpoint

**AIM 1.11.0 campaign checkpoint**

*Copied on 2026-12-11 from `/home/ecbrown/src/QTAIM-1100/CHECKPOINT_1_11_0.md`, written on 2026-12-10 for branch `dev-1.11.0`, where it was untracked. Its relative paths and its "main checkout" refer to that worktree.*

Checkpoint created 2026-12-10. The user paused work because of the remaining
session limit and asked to resume later. This is a pause, not a completed 1.11.0
campaign. The user says Claude and/or Gemini will join next; provide them this
file and `V111_PLAN.md` as starting context.

### Release boundary

The user clarified that **1.10.0 is the natural-atom and IAS release**. Its
release notes describe the natural-flow/Biegler–König basin integrator, explicit
ray entry points, and reviewed IAS examples. Use `RELEASE_1_10.md` as the
release record. Do not frame 1.10.0 as only an integrator release.

### 1.11.0 objective

Rerun DIRAC tests and numbered examples; export WFX files for the actual native
solver states; analyze eligible WFX files with AIM; verify and archive results
in HDF5; repair campaign blockers. Preserve the selected root, symmetry,
density kind, Hamiltonian, geometry, native checkpoint and input/output
provenance. A WFX is only called the requested state when its density is
checked against that solver state.

### Workspace and source state

- Checkout: `/home/ecbrown/src/QTAIM-1100`, branch `dev-1.11.0`.
- HEAD at checkpoint: `20c0302` (`Verify selected DIRAC CCSDG Lambda density against its native matrix`).
- Uncommitted main-checkout changes: `CMakeLists.txt`, `wolfram/QTAIMC.wl`, new `wolfram/TestQTAIMDensityBasinsFlowSym.wls`, and `V111_PLAN.md`; the new `CHECKPOINT_1_11_0.md` is also untracked. Preserve them. The code changes are an additive Wolfram FFI wrapper and focused C1-versus-MAXIMAL test, copied from `/home/ecbrown/src/QTAIM-1100-wl-bk-sym-flow`; the focused test passed there. Native Wolfram integration remains ray cubature, so do not claim WL BK parity. No commit or push was made for this work.
- `V111_PLAN.md` is the broader scientific/campaign record. `HANDOFF.md`, `SCIENCE_HANDOFF.md`, and `PERFORMANCE_HANDOFF.md` retain project-wide context.

### Replay already in flight

At the pause, a seven-object configured WFX/AIM queue was already running. It
finished naturally while this checkpoint was being written. PID `1450061` and
child PID `1450866` have exited. All seven replay jobs returned 0. No separate
post-run validation was performed, so a zero process return is not yet an
accepted archive result.

- The last live-process sample showed queue PID `1450061` and child PID
  `1450866` processing the second methane WFX, hash
  `2e8d95a4baac8ed968921e1d0164d19e51b3eb312dac1e4dc3f8f3ddf283a035`.
- Queue input:
  `/home/ecbrown/src/QTAIM-1100/build/dirac-campaign-1.11/configured-ordinary-replay-batch-3/luna-handoff-ready`.
- AIM output:
  `/home/ecbrown/src/QTAIM-1100/build/dirac-campaign-1.11/configured/wfx-aim/b6084f6dce30a237f7270289ec81ec32681fa2140888d90409bfb6311a9a1a8c/objects/`.
- It used one replay at a time with 32 AIM workers and no OMP/BLAS caps. Its
  private temporary directory is
  `/home/ecbrown/src/QTAIM-1100/build/state-identity-tmp`.
- All seven objects have `result.json`, `aim.json`, and `aim.h5` in the output
  root. Completion order and hash-named directories were H projection
  `552cbbcb0151b326ec5e13cde649a8c1304f6bd564b3397c37c2cabf4e7dc77b`
  (0.4 s), C projection
  `2ba2be5204cf2b0ddb125ec9bbc52660eeafbb5cebadec5bc32ecb6954b019c0` (0.6 s),
  first methane
  `ba5079251dd598987ff0abcbcadbcf5e49fe706f689eeca7252f9984d323fa23` (56.6 s),
  second methane
  `2e8d95a4baac8ed968921e1d0164d19e51b3eb312dac1e4dc3f8f3ddf283a035`
  (207.1 s), and X2C H/O/O
  `3b73958c650f7d233f3127edfabedc099490baee3c5c0c430a0515a9a8634efc`,
  `5164e7102746280cf21a61086e6c24aba3097ede0c4b1db82286cd62574d1c62`, and
  `3599a5ec2c404facf5ce9bd93e03d8bc36ed448e9993d12e2876de0f76ab6df8`
  (0.3/0.4/0.4 s). The topology-flagged LL methane was excluded. Inspect the
  outputs and validate each HDF5 archive before updating any coverage ledger.

### Established evidence and open gates

- Fresh numbered cases 001, 004–007, and 012–015 have verified archives. Cases
  002–003 are artificial X₂ inputs whose topology remains unresolved; 008–010
  lack recoverable exact decks; 011 still needs its selected N₂ RELCCSD density.
- The selected 4C H₂O₂ CCSDG Lambda root-1 density was checked against its
  native matrix and archived. Its 32-worker BK integration passed raw closure
  at the recorded tolerance. This is the unrelaxed Lambda density, not an
  orbital-relaxed gradient density.
- Selected native COSCI archives include 41 C/N/F roots and six O₂ roots;
  three MP2 natural-orbital states are also matrix-verified and archived.
- The LL-RHF methane WFX `54ec8fbd…13ca81` is a valid local critical-point
  diagnostic, not a completed molecular graph or accepted basin result. Its
  search finds four nonnuclear attractors, and the current bond-path tracer
  fails to terminate eight BCP trace halves at an attractor. Do not promote its
  topology as complete.
- The M05 near-axial diagnostic is in
  `build/dirac-campaign-1.11/m05-ring-diagnostic/`. A high-precision local
  unfolding found nearly rank-deficient Hessians and does not resolve global
  topology or justify a stationary-ring claim.
- Additional isolated review work is preserved under build/staging paths. The
  PBE typed-archive implementation is in
  `/home/ecbrown/src/QTAIM-1.11-ks-pbe-v3-stage`; focused tests passed, while
  full numbered capture verification awaits fresh native-output provenance.
  The Be selected-state and numbered-026 PuO₂ run plans are explicitly
  nonexecuted. Do not treat staging plans as completed results.

### Resume sequence

1. The queue has exited. Validate all seven expected AIM/HDF5 results before
   changing the ledger. Do not rerun them unless validation identifies a
   specific missing or invalid artifact.
2. Review the uncommitted Wolfram wrapper diff and its provenance before any
   commit. Keep the native-WL parity statement precise.
3. Continue from `V111_PLAN.md`, keeping configured tests separate from
   numbered examples and preserving failed/unresolved evidence.
4. Use Claude/Gemini as independent reviewers when the user brings them in.
   Ask for claim-by-claim checks against the saved source, native solver state,
   WFX, and HDF5 artifacts.

No 1.11.0 changes were committed, tagged, pushed, or published at this pause.

---

## Part 2: Code audit and performance

**QTAIM code audit and performance handoff**

*Merged from `PERFORMANCE_HANDOFF.md` on 2026-12-11. This copy matches `master` at `52ab39c`. Branch `dev-1.11.0` adds a 1.10.0 molecular-density baseline log.*

### Summit OpenMP update (2026-12-03)

`qtaim_solve_prolate_channel` now precomputes basis values at the 48×48 quadrature nodes and uses OpenMP across
independent matrix rows. Each matrix element retains the same fixed quadrature summation order. The C suite compared
the complete H₂⁺ summit result at one and 22 OpenMP threads bit for bit. A temporary end-to-end driver measured the
QED-flagged H₂⁺ call at R = 2 bohr in the current CMake build, whose compiler flags contain no optimization option.
After one warm-up call per thread count, the median of three two-call samples was 350.954 ms/call at one thread and
150.346 ms/call at 22 threads (2.33×). The individual samples were 346.829, 350.954, 363.354 ms and 161.136, 150.346,
147.969 ms, respectively. Treat this as a local baseline only; measure channel assembly and repeat end-to-end timings
with an optimized Release build and matched outputs before making broader performance claims.

The audit findings below describe the C17 implementation at baseline commit `e42b91d` on `master`; they are a historical source and mathematical review, not a description of every current code path. The dated Summit OpenMP update above records the work since that baseline. Read [AGENTS.md](AGENTS.md), [CONVENTIONS.md](CONVENTIONS.md), and [HANDOFF.md](#part-10-architecture-and-earlier-checkpoints) before changing numerical or public API contracts. The audit ran no builds or tests, and suggested speedups remain unmeasured unless explicitly stated.

### Start here

1. Fix the Hermite workspace bounds and propagate worker and solver failures. Establish a small trusted reference set before tuning the affected paths.
2. Measure an optimized, out-of-source C build by phase. Keep the native and FFI Wolfram suite as a separate parity check.
3. Measure two local wins first. Skip unused derivative and field work, then share basin setup across representative atoms.
4. Address scaling by workload. Prioritize Hermite preparation and field contraction for imported wavefunctions. Prioritize bounded J/K construction for geometry SCF.

Preserve the public C ABI, C17 portability, and fixed summation order across serial and threaded execution. Use checked heap scratch or fixed bounded workspaces under the no-VLA rule. Keep raw per-atom results and closure residuals. [Project rules](AGENTS.md#the-c-library-rules-for-code-as-it-arrives) · [Numerical conventions](CONVENTIONS.md#2-the-seven-enshrined-architectural-principles)

### Correctness blockers

#### Integral workspace and Boys accuracy

The four-center ERI kernel passes the total angular momentum of a quartet into a Hermite recurrence sized for primitive pairs. Four supported `g` primitives already exceed its storage. The raw primitive constructor also accepts explicit exponents without checking them against the separate per-axis recurrence limits. Check dimensions and size products before writing outputs. Use reusable scratch sized for the actual recurrence order, or return the existing range error at the boundary of implemented support. Keep the small dense integral path for reference comparisons. [ERI call](src/qtaim_ints_md.c#L213) · [Hermite recurrence](src/QTAIM.c#L234) · [Raw exponent import](src/qtaim_wfx.c#L319)

The Boys kernel switches to the complete-gamma asymptote at `T >= 62`. The omitted incomplete-gamma tail gives about `1.83e-12` relative error at order 16 and `1.97e-8` at order 24 at the switch itself. Order 24 is reachable by supported `i`-shell quartets once their workspace is fixed. Choose the switch by order and error target, and compare across regime boundaries against an independent high-precision reference. [Boys kernel](src/qtaim_internal.h#L142) · [Reference](https://doi.org/10.1063/5.0062444)

#### Failure handling and SCF

Density, Maxwell, and basin ray workers can return early when scratch allocation fails while the public call reports success. A skipped ray can leave a zeroed partial contribution that is then reduced. Allocate checked scratch before dispatch or aggregate reliable worker status. Check size products too. The zero-ODE grid uses wide point counts but narrows indices in its neighbor search and stencil. [Density worker](src/QTAIM.c#L1208) · [Maxwell worker](src/QTAIM.c#L1746) · [Ray worker](src/QTAIM.c#L2183) · [Grid dimensions](src/qtaim_zero_ode.c#L977) · [Neighbor indices](src/qtaim_zero_ode.c#L1191)

Geometry SCF can return a wavefunction after skipping the iterative solve on allocation failure or exhausting its iteration budget. Several integral and eigensolver return values are also ignored. Propagate errors and require a density or appropriate orbital residual in addition to the energy delta. Verify the mixed closed/open-shell path independently. Its exchange energy uses `-<D,K[Do]>/4` for the additional spin term, where the common-orbital determinant contraction requires `-<Do,K[Do]>/4`, with `D = 2 Pc + Po` and `Do = Po`. [SCF workspace and loop](src/qtaim_wfx.c#L1279) · [Energy expression](src/qtaim_wfx.c#L1304) · [Open-shell reference](https://doi.org/10.1103/RevModPhys.32.179)

#### Consistent density and numerical status

The active 2-RDM setter updates the AO 1-RDM used for Maxwell fields, while density and kinetic jets retain the original orbital coefficients and occupations. Build both representations from the same validated 1-RDM and publish the replacement only after all required preparation succeeds. A cached natural orbital factorization can preserve the fast point evaluator. Validate against direct AO contraction with a non-diagonal 1-RDM. In the exact cumulant path, propagate allocation and eigensolver failures that would otherwise silently omit modes. [RDM setter](src/QTAIM.c#L811) · [Maxwell contraction](src/QTAIM.c#L528) · [Density jets](src/QTAIM.c#L1110) · [Active mode solve](src/QTAIM.c#L944)

Keep the accuracy status of topology and basin estimates visible. The critical point code samples 27 Hessians, which does not establish a whole-box interval bound, and the search (a sampled multistart, with no completeness guarantee) lists points with a false `certified` flag and counts them in its report. Ray search can treat an unresolved boundary as unbounded. Zero-ODE ownership also falls back to the nearest attractor. Report or count these cases separately when judging performance and agreement. [Critical point calculation](src/QTAIM.c#L1378) · [Search](src/qtaim_cps.c) · [Ray boundary](src/QTAIM.c#L2123) · [Zero-ODE fallback](src/qtaim_zero_ode.c#L1241)

### Performance work by workload

| Workload | Current cost | Candidate change |
| --- | --- | --- |
| Imported wavefunctions | Hermite preparation scans a growing center list twice. With mostly distinct products, comparison count can grow as `O(P^4)` in expanded primitive terms. Even the dummy SCF basis goes through full wavefunction construction. | Build a deterministic primitive-pair-to-center index and reuse basis-dependent preparation across density updates. Keep basis-only preparation separate from Maxwell preparation. Preserve or explicitly validate center grouping behavior. [Pair enumeration](src/QTAIM.c#L466) · [Repeated lookup](src/QTAIM.c#L541) · [SCF seed](src/qtaim_wfx.c#L1230) |
| Density jets and fields | The AO loop evaluates derivative work for outputs the caller did not request. The Maxwell kernel accumulates potential and all cumulant modes even for an electric-field-only request. Dense RHF mode matrices also scale as `O(n_occ^2 n_AO^2)` and are copied during installation. | Use requested-output kernels and reuse Gaussian work by center and exponent. Preserve each retained accumulation order. Keep the exact rank-one or rank-two RHF mode factors and contract them in bounded batches. [AO jets](src/QTAIM.c#L1039) · [Field loop](src/QTAIM.c#L1637) · [RHF modes](src/QTAIM.c#L762) |
| ERIs and geometry SCF | The dense ERI tensor costs `8 n_AO^4` bytes, or 0.8 GB at 100 AOs and 12.8 GB at 200 AOs. Each Fock build scans it serially. ERI generation already uses eightfold symmetry, but the triangular loop gives the first contiguous worker ranges more quartets. | Reuse shell-pair recurrence data and schedule by quartet count. Keep the full tensor API for small reference cases. Build J/K directly in fixed-order blocks for larger jobs. Compare with screening disabled before introducing bounded Schwarz screening. [ERI worker](src/qtaim_ints_md.c#L260) · [Fock build](src/qtaim_wfx.c#L1291) · [Direct SCF reference](https://doi.org/10.1002/jcc.540100111) |
| Molecular ray basins | Attractor and quadrature setup repeats for each representative atom. A ray can start up to 31 ownership traces, followed by density and optional field work at its radial nodes. | Share attractors, quadrature, and angular directions across a basin call. Schedule independent ray blocks by index and keep the existing ordered fold. Validate unresolved boundaries and geometry assumptions before changing the search. [Boundary search](src/QTAIM.c#L2123) · [Ray evaluation](src/QTAIM.c#L2183) · [Setup and fold](src/QTAIM.c#L2255) |
| Zero-ODE basins and IQA | Becke weights use a serial `O(P A^2)` loop for `P` points and `A` atoms, recomputing shared pair distances. Grid storage is about 125 bytes per point, plus about 40 bytes per point for IQA staging. The IAS solver recomputes unchanged normal equations after rejected damping trials. | Cache atom-pair distances and parallelize independent weights. Process the original grid with its owner array to remove per-atom rescans and coordinate and weight copies. Keep each atom's existing reduction order. Cache the IAS Gram matrix and right-hand side until the Jacobian changes. [Grid allocation](src/qtaim_zero_ode.c#L977) · [Weights](src/qtaim_zero_ode.c#L1048) · [IQA staging](src/qtaim_zero_ode.c#L1278) · [IAS iterations](src/qtaim_zero_ode.c#L488) |
| Crystals | Cell integration ignores `ctx` and traces rays serially. The density kernel truncates active images at 512. Setup also repeats phase-independent Gaussian integrals at each k point. | Size image storage from checked geometry or reject unsupported input explicitly. Verify translation and inversion invariance. Then schedule indexed rays in parallel and reuse real-space integrals across the k mesh. [Image limit](src/qtaim_sym_crystal.c#L1032) · [Cell integration](src/qtaim_sym_crystal.c#L1554) · [K-point setup](src/qtaim_sym_crystal.c#L746) |
| H₂⁺/HD⁺ summit | Each call assembles four 80×80 channels on 48² nodes, about 30 million point and matrix-entry updates before eigensolves and response. Basis values are now reused across matrix rows, with OpenMP across rows and a fixed per-element quadrature order. | Benchmark channel assembly and end-to-end calls with matching outputs. Then evaluate reuse of geometry data across the four channels and improve the eigensolve path. Keep the axial Stark energy correction and independent closure validation on the correctness track. [Assembly](src/qtaim_h2p_lchem.c#L208) · [Channel calls](src/qtaim_h2p_lchem.c#L393) · [Stark energy](src/qtaim_h2p_lchem.c#L845) |

### Benchmark and acceptance criteria

The saved local CTest run took about 26 minutes. The modular and amalgamated C suites took 214 and 216 seconds, respectively. The generated Ninja compile flags lacked optimization. These are historical suite timings, not current kernel measurements. If the ignored build tree is missing, create a fresh out-of-source Release baseline. [Recorded durations, if present](build/Testing/Temporary/LastTest.log) · [Generated flags, if present](build/build.ninja)

- Record compiler, optimization and floating-point flags, BLAS tier, thread count, input size, median wall time, and peak resident memory. Use the same optimized flags between revisions. Keep unchanged floating-point semantics during the first performance comparisons.
- Separate WFX load and Hermite setup, density and Maxwell throughput, ERI and Fock builds, basin ownership, and quadrature. For crystals separate cold setup from repeated evaluation. For the summit separate channel assembly and solve from fixed-geometry response sweeps. Record kernel calls and ownership fallbacks where they explain time or accuracy.
- Use a symmetric H₂⁺ case, curved H₂O basins, a larger asymmetric imported wavefunction, high angular momentum integral fixtures, and BCC Li and LiH models. Include an off-diagonal 1-RDM, grid refinement, and short and long batches. Exercise both internal and external linear algebra at sizes that actually reach each dispatch path.
- Compare time at matched accuracy. Check per-atom `N`, `G`, `K`, and raw `L`, field or flux identities, boundary residuals, and SCF or eigensolver residuals as applicable. Total closure can hide compensating atomic errors. Use independent references for numerical accuracy and C/WL comparison for stack parity.
- Check bitwise agreement across the execution backends for the same build and algorithm. If a deliberate optimization changes grouping, compare its numerical error with an independent reference and keep its new summation order fixed across workers. Use memory safety checks for the high angular momentum and resource failure cases before relying on their timings.

---

## Part 3: Science and code conformity

**QTAIM science and code conformity handoff**

*Merged from `SCIENCE_HANDOFF.md` on 2026-12-11. Its first four sections, from "Dirac, spacetime, and the chemical Lagrangian" through "Natural AIM basins and a shaped BK launch", were added in this checkout by 2026-12-10 and are on no branch.*

### Dirac, spacetime, and the chemical Lagrangian

Use the [Dirac–Maxwell roadmap](DIRAC_MAXWELL_ROADMAP.md) for the reviewed pointwise \(J^0\) surface
derivation, the moving-surface algorithm, and the evidence checklist. It records the RFwB
research worktree and distinguishes the proved identities and bounded research tests from the
remaining full molecular \(\mathcal L_{\rm chem}/\mathcal G_{\rm chem}\) calculation.

The [1.9.0 flagship cut](FLAGSHIP_CUT.md) freezes the paired Dirac-electron,
quantum-radial H₂⁺/HD⁺ replay. Its ship criteria cover the frozen model,
moving-region balances, report and independent replay. The remaining
full-action, continuum and atlas work is [flagship-followup](FLAGSHIP_FOLLOWUP.md).

### Mathematical exposition

Use Bader (1990), Chapter 8 as the model for the order of an argument. Define the functional,
domain, variation class and boundary conditions before varying it. Carry the bulk, surface and
time-endpoint terms until an explicit equation shows which term cancels or survives.
Show the intermediate algebra. For integration by parts, identify \(u\), \(dv\) or their
multidimensional counterparts, calculate the derivatives and display the boundary term. For a
completed square, show the cross term and the residual constant or operator and state any
positivity or invertibility assumption. Keep this mathematical work in the publication text.

Put optional help for the author in a separate, collapsible working note that can sit alongside the
draft. Use it for prompts, alternative approaches and editorial comments. Leave it out of the
publication source and generated site. See the [worked Dirac variation](DIRAC_MAXWELL_ROADMAP.md#variations-through-every-order).

### Transferability

**Working definition.** Register the same AIM subsystem across specified comparator
environments and follow its relaxed state and boundary. For the three-body ion, the
foundational object is a joint region in the nine particle-position coordinates, followed
over one common time. Derive its matter operators, side terms, caps, and couplings from
\(\mathcal L_{\rm chem}\) in a declared reduction and compare the same operators in
\(\mathcal G_{\rm chem}\). A specified regional observable or action response is transferable
to a stated tolerance when its registered change lies within that tolerance. Report the
change on the reference region and the contribution from the region swept by the surface.
Resolve the response by order along smooth branches. This definition compares the complete
action data at the requested level, including the field, source, and boundary conventions.
[Joint formulation](manual/transferability.adoc#sec-joint-transfer-foundation)

The locked first quantum system is field-free, nonrelativistic point-Coulomb H₂⁺/HD⁺,
with one electron and two quantum \(+1\) nuclei. Use the internal \(J=0,\ v=0\) ground
states, the quoted finite masses, and the same molecular midpoint registration. H₂⁺
uses exchange-even spatial states paired with the proton spin singlet. In HD⁺ the H
and D labels are distinguishable. The basis-refined energies are \(-0.59713906308066\)
and \(-0.59789796861036\) hartree. Independent product quadrature checks the unit joint
norm to \(1.2\times10^{-14}\) on the archived states. The refined states give sampled
electron–nucleus cusp-slope defects below \(10^{-9}\,\mathrm{bohr}^{-1}\). The local
joint saddles lie at \(R=1.936124\) and \(1.944226\) bohr, respectively, with five
Cartesian symmetry null directions and normal signs \((-,-,-,+)\). The HD⁺
mass-conormal surface tangent has \(\partial z/\partial R\simeq-9.57505\times10^{-5}\)
at that saddle. Use these local checks before continuing a global surface or a driven
history. [State verification](build/transferability-joint/state-verification.json)
· [Critical configurations](build/transferability-joint/critical-orbits.json)
· [Surface tangents](build/transferability-joint/joint-surface-tangents.json)

A first common-time check uses the field-free HT⁺ state with one percent population in
the first vibration and the rest in the ground vibration, with a declared coherent
phase. The local collinear saddle moves over one 18.44 fs period. Its separation ranges
from 1.91553 to 1.98573 bohr. The derivative from the joint Hessian continuation agrees
with centered re-solves to \(7.7\times10^{-9}\) bohr per radian of beat phase. Scope:
local time-dependent critical configurations. A moving joint dividing surface and a
regional action response require continuation and integration beyond this local track.
[HT⁺ time-dependent joint saddle](build/transferability-isotope-matrix/time_dependent_local_joint.json)

The first conditional spatial benchmark is the tagged H basin in H₂⁺ → HD⁺ at two bohr.
The tagged proton, charges
and separation stay fixed. Changing only the neighbor's nuclear mass changes the tagged
electron population by about \(-3.40872\times10^{-4}\,e\). Density response on the fixed
midplane region accounts for 43.6% and movement of the interatomic surface for 56.4%.
First order in the specified inverse-mass path accounts for 99.7%. Reproduce this observable
by conditioning the three-body state and retracing the spatial electron surface. A claim
of least relaxation requires a specified cost and a comparison of
admissible boundaries. [Definition and derivation](manual/transferability.adoc#sec-basin-response)
· [Isotope benchmark](#tagged-h-transferability-refinement)

Use [the transferability experiment](manual/transferability.adoc) for this topic. Progress reports
should identify the comparator set, the geometry and electron number held fixed, the observables
matched in the receiver, the support and strength of the compensating potential, and the energy
and changes elsewhere under that constraint. Keep equilibrium similarity and the cost of
preparing the receiving state as individually measured quantities.

The isotope study tests when transferability predicts a measurable response and how the
prediction depends on isotope, environment and observable. Hold the chemical sites and
comparison protocol fixed, then compare H, D and T. Use H→D first and treat D→T and H→T
as additional comparisons. The corresponding exchange free energies add along this
sequence when computed at the same temperature, standard state and equilibrium spin
convention. Closure tests consistency. The relevance test asks whether mapped basin
responses and local correction costs explain the size and direction of isotope preferences
across comparators, including ones excluded when choosing the observables or fitting the
correction. A small exchange free energy alone permits local redistribution and cancellation.

For a held-out ion test at two bohr, keep the left H and replace its neighbor by T. The
H₂⁺/HD⁺ expansion uses the right inverse-mass step \(t=1\) for H→D and predicts
\(\Delta N_{\mathrm H}=-4.52892\times10^{-4}\,e\) at first order for H→T
(\(t=1.33260\)). Through third order it predicts \(-4.54713\times10^{-4}\,e\).
The predictions were fixed before the direct HT⁺ solve and IAS retrace. The direct result
is \(-4.54840239\times10^{-4}\,e\), with a refined-basis spread of \(2.2\times10^{-11}\,e\).
The third-order error is \(1.27\times10^{-7}\,e\), 15.3 times smaller than the first-order
error. The rotating H/D/T holdouts each score two mixed pairs. Cubic response improves
all six predictions. The worst remaining error is \(2.27\times10^{-6}\,e\), with T
tagged and H held out. The fixed-R signed cycle HT−HD−DT is \(+2.22\times10^{-7}\,e\).
This resolves pair dependence beyond a common additive inverse-mass response.
[Direct matrix](build/transferability-isotope-matrix/matrix.json)
· [Rotating response scores](build/transferability-isotope-matrix/rotating-coupled-holdout.json)

The proposed minimal two-site test set uses H and D to calibrate, a third isotope to hold
out, and an empty option on each site. The factorial matrix has 16 ordered entries and
10 exchange orbits. Maintain one electron in the displayed matrix. The six fully occupied
orbits are molecular cations, the three singly occupied orbits are neutral atoms, and the
double-empty orbit is the free-electron threshold. For a fixed total charge of \(+1\),
read the neutral atomic edges with the companion bare nucleus included as a dissociation
channel. An isolated singly occupied \(+1\) cell has zero electrons. The vacancy fold changes
particle sector and uses exact hydrogenic energies, checked by independent radial
diagonalization. The free continuum is checked with a sequence of finite boxes.
[Matrix and vacancy derivation](manual/transferability.adoc#sec-isotope-matrix-holdout)
· [Vacancy checks](build/transferability-isotope-matrix/vacancy-holdout.json)

The two-orbital model uses exact atomic diagonal energies and one hopping fitted to
the retained mixed pair. It predicts the sign of all six held-out changes and differs
from the conditional Coulomb AIM populations by at most \(2.56\times10^{-6}\,e\).
The occupied-site changes are small because the isotope bias is small compared with
the fitted coupling. Removing the right orbital gives unit occupation at the left
site and tests a different, much larger change. [Held-out two-site model](build/transferability-isotope-matrix/two-site-model.json)

Then follow the same observables across separation for the mixed ions with the
homonuclear controls. Report where a declared tolerance is crossed, where the
linear-response error grows, and any topology change that affects the comparison.
Compare the separated-fragment populations independently of the IAS near dissociation.
[Mass-response coefficients](build/transferability-ion-exact/mass-series-N50.json)

The first test is a fixed-coordinate one-electron three-well chain. Select the donor central
AIM interval and compare it with nearby intervals of equal donor population. Change the two outer
wells together, then change just one. In both comparisons, a nearby cut beats the natural donor
cut on the population-only release cost. The differences are \(7.92\times10^{-5}\) and
\(6.74\times10^{-4}\) hartree on the 1601-node grid. The ranking persisted under both refinements.
The [tester](build/transferability-three-well/tester.py) and [numerical archive](build/transferability-three-well/results.json)
record the model, trial cuts, populations, constraint multipliers, variational energies, and
reflection checks. Run the script with a Python environment containing NumPy and SciPy.
The [exact lattice check](build/transferability-three-well/lattice-shim-spillover.json)
also shows that restoring the center population can leave different populations at the ends.

The two receivers can be tuned to equal ground-state energy with the donor and its cuts held fixed.
Tuning the symmetric wells to 1.8324 percent deeper matches the one-end 3 percent shift within
\(8.44\times10^{-13}\) hartree on the 1601-node grid. The one-sided receiver then has 0.01220 fewer
electrons in the central donor interval and a \(7.592\times10^{-4}\)-hartree larger constrained
release energy. The costs and rankings refer to the specified one-electron model and population
constraint.

The molecular comparators follow the central methylene in propane, pentane, heptane, and nonane.
The alkane sequence separates the first change of nearest neighbors from later changes at the chain
ends. An isoelectronic remote ether substitution tests a heterogeneous environment. In the
action-level extension compare complete release histories, including the work of the compensating
potential and energy flux across the moving interatomic surface. Equivalence of minimum
relaxation with the AIM boundary across these comparison classes is open.

For the later Au–Ag substitution test, set up the two reciprocal vacancy paths. On the
Au side compare the pure Au host, the same host with one Au vacancy, and that host with
Ag at the vacancy. On the Ag side compare the three reciprocal states. Use matched
periodic and electronic-state conventions and distinguish frozen-site electronic response
from relaxation of the neighbors. Compare Ag in pure Ag with Ag in Au, and Au in pure Au
with Au in Ag. The paired substitution reaction conserves both element counts and its
energy is the sum of the reciprocal substitution energies. Keep bulk reservoir terms in
each vacancy and insertion leg, and retain the site-resolved AIM response at each step.

Use [separated-atom limits and isotope cycles](manual/transferability.adoc#sec-transferability-cycles)
as a second experimental route. Record the charge and state of each asymptotic product, and
compare the local basin limits as well as the whole-molecule thermochemistry. Along the alkane
series, propane plus heptane to two pentanes and pentane plus nonane to two heptanes compare
successive chain increments. Check their energy differences before calling them isoenergetic.
An exchange between two tagged isotope sites is the difference between their isotope effects
on dissociation. Its standard Gibbs energy gives the equilibrium isotope preference, which
can be compared with the difference of mass integrals of tagged nuclear kinetic energy.

For this stage take H→D as the forward change at a tagged site. For transfer of deuterium
from environment \(B\) to \(A\), the reaction is \(A_H+B_D\to A_D+B_H\). Define
\(s_X=G^\circ(X_D)-G^\circ(X_H)\), so that \(\Delta G^\circ_{A\leftarrow B}=s_A-s_B\).
A negative value favors transfer to \(A\) in the standard-state comparison. The reverse
exchange has the opposite Gibbs energy and reciprocal equilibrium constant. Keep this signed
exchange quantity separate from the energy released when a local constraint is removed.

Use H₂ + D₂ ⇌ 2HD as the first neutral cycle. Table 3 of the
[adiabatic partition-function study](https://doi.org/10.1021/acs.jpca.1c06468) gives a forward
ground-state energy difference of \(+54.930431\ \mathrm{cm}^{-1}\) by subtraction of the three
published thresholds. The same study's tabulated internal partition functions, with
translational masses and the ground-state factor included, give \(K=3.2645\) and
\(\Delta G^\circ=-2.9511\ \mathrm{kJ\,mol^{-1}}\) at 300 K for the forward reaction.
These [reference-data calculations](build/transferability-hydrogen-cycle/published-adiabatic-equilibrium.json)
anchor the molecular benchmark. Compare the independently computed partition-function ratio
with the dissociation cycle and the
[hydrogen exchange data](https://nvlpubs.nist.gov/nistpubs/jres/041/5/v41.n05.a03.pdf#page=17)
with declared temperature, standard state, spin populations and site multiplicity. The
H₂⁺/HD⁺ comparison gives a separate ion test with charge-resolved dissociation channels and the
[fixed-R isotope baseline](#part-5-h2-and-hd-finite-mass-response). Compare each added term in the chemical
Lagrangian through both isotope legs and their difference, with a regional kinetic-energy
readout and the complement. Agreement of global differences and regional sums is a closure
check. Regional transferability is tested with the registered basin response and release cost.

For the isotope square, label the two nuclear sites. The horizontal leg substitutes D for H
at site 2 and the vertical leg substitutes at site 1. The opposite corners HH and DD are
the reactants. The other two corners HD and DH are the two labelings of the same product
species. The exchange compares the substitutions at site 2 with H or D already at site 1,
\(\Delta G^\circ_{\mathrm{ex}}=(G^\circ_{HD}-G^\circ_{HH})-(G^\circ_{DD}-G^\circ_{DH})\).
Dissociation connects each pair of corners to the common four separated atoms, \(2\mathrm H+2\mathrm D\).
Every additive isolated-atom contribution cancels in the double difference.
All four corners have the same point-charge, clamped-nuclei BO electronic curve and density
at matched geometry. A shared harmonic force constant \(k\) still gives isotope-dependent
zero-point energies \(\frac{\hbar}{2}\sqrt{k(1/m_1+1/m_2)}\). Concavity of the square root
makes two HD zero-point energies exceed the sum for HH and DD when the masses differ.
For the measured equilibrium constant, use the physical species' rovibrational sums and
nuclear-spin statistics, with a single consistent standard state. For two dissimilar chemical
environments, compare isotope substitutions within each environment before taking their
difference.

An all-particle explicitly correlated Gaussian (ECG) calculation is a route to the neutral
cycle without clamping either nucleus. Remove the center of mass, keep the two electrons and
both nuclei in the internal wavefunction, and change the nuclear masses across the isotope
square. Use each species' allowed spin and rotation sectors, and converge the double
difference of the three internal ground-state energies with consistent atomic thresholds.
The finite-temperature comparison additionally needs the populated rovibrational levels,
translational partition factors and nuclear-spin weights. To compare AIM regions, compute
the same body-fixed density for each isotope, separating the comparison at fixed internuclear
separation from the comparison after averaging over the nuclear state. Start from the
[three-particle HD⁺ perimetric and ECG cross-check](site/assets/hdp-ground-state/hdp-perimetric-ecg.json).
Published [all-particle ECG rotational calculations](https://doi.org/10.1103/PhysRevA.88.032513)
establish the diatomic method. The
[four-particle exponential calculations](https://doi.org/10.1039/D6CP01863G)
give independent isotopologue energies and leading relativistic and QED increments for
comparison. The neutral ECG transferability calculation remains a separate deliverable.

The [action existence proof](manual/transferability.adoc#sec-action-transfer-existence) gives
exact transferability for symmetry-related complete actions and a local bound under regular
symmetry breaking. The [coupled-perturbed derivation](manual/transferability.adoc#sec-coupled-perturbed-isotope)
solves the ground-state mass response on the orthogonal complement of the state, retains the
IAS displacement, and gives the mixed response of the stationary action. For an ECG basis
that includes [explicit coalescence factors](manual/transferability.adoc#sec-isotope-ecg-cusps),
differentiate the mass-dependent cusp coefficients and overlaps along the isotope path.

The [particle-count test](manual/transferability.adoc#sec-minimum-particle-counts) distinguishes
the first two-nucleus AIM graph from density topology and the first neutral isotope pair.
An exact two-particle hydrogen superposition has nonnuclear basins on an equal-time slice
and a nondegenerate critical event of its relative-coordinate density in space and time.
The three-particle H₂⁺/HD⁺ comparison already measures the change in the same tagged H basin
when its neighbor changes mass. The fourth particle opens the neutral, electron-pair rung.

### Natural AIM basins and a shaped BK launch

For a fixed scalar density, the basin of an attractor consists of the points whose
gradient-ascent paths converge to that attractor. A smooth stationary attractor belongs to
its basin by its constant path. At a nondegenerate three-dimensional bond critical point,
the local stable manifold of ascent is tangent to the two negative Hessian directions.
Following descent from nearby points on that manifold traces the surface outward. The two
unstable ascent branches form a bond path when they reach distinct attractors. Establishing
that adjacency is a separate global flow calculation. See [Bader's flow description](https://chemistry.mcmaster.ca/aim/aim_2.html).

[BasinBoundaryFlux.lean](lean/QtaimProofs/BasinBoundaryFlux.lean) proves that a tame
flow preserves the frontier of its basin. At any differentiable patch of the
frontier it gives pointwise \(\nabla J^0\cdot n=0\) for an electron-sector density.
It also gives a Morse \(J^0\) partition indexed by all peaks, including nonnuclear
maxima. [TwoCentreBoundary.lean](lean/QtaimProofs/TwoCentreBoundary.lean) identifies
both full attracting basins in the positive two-centre model as open half-spaces.
Their common frontier is exactly the stable set of the central saddle, and the
normal derivative of the model vanishes there. An actual wavefunction density
still requires a proof of the relevant topology and surface regularity.

A positive smooth radius \(R(\omega)\) about an attractor \(a\) defines a star-shaped core
with boundary \(X(\omega)=a+R(\omega)\omega\). Convexity is unnecessary. The core uses the
ordinary radial quadrature \(\int_0^{R(\omega)} h(a+r\omega)r^2\,dr\), so extra distance
in open directions can be integrated without following an ODE. The exterior calculation
uses the same reverse density-gradient paths as for a sphere. For a positively oriented
orthonormal tangent frame \(t_1,t_2\) of the unit sphere, let \(d_i=D_{t_i}R\). Then
\(D_{t_i}X=Rt_i+d_i\omega\) and
\[
(Rt_1+d_1\omega)\times(Rt_2+d_2\omega)
=R^2\omega-R(d_1t_1+d_2t_2).
\]
The launch weight per solid angle is \(v(X)\cdot(R^2\omega-R\nabla_{S^2}R)\), where
\(v=-\nabla\rho/(|\nabla\rho|+\epsilon\rho)\) is the reverse velocity used by BK.
It reduces to the existing spherical factor for constant \(R\). The launch condition
is strict inward ascent through the entire deformed surface. In particular, the test
uses the tilted normal, including the angular derivatives of \(R\).

In a smooth field, a compact core with only the intended stationary point inside and a
strictly inward ascent field on its boundary lies in the target basin. An ascent path
in the core stays there. Its density increases at rate \(|\nabla\rho|^2\), which has
finite time integral because density is bounded on the core. The gradient is uniformly
continuous along such a path, so its norm tends to zero. Every accumulation point is
therefore stationary, and uniqueness gives convergence. A point in the target basin
outside the core eventually enters by convergence, and the strict inward condition
gives exactly one crossing. These are continuum chart conditions. For a nucleus where
the smoothness assumption fails, the attraction proof requires a cusp-specific argument.

[BKNaturalFlow.lean](lean/QtaimProofs/BKNaturalFlow.lean) checks the constant-path inclusion,
the reverse-flow divergence used in BK, the sign of the launch weight, the deformed
launch determinant and the radial core determinant.
[BKChartCrossing.lean](lean/QtaimProofs/BKChartCrossing.lean) proves a unique crossing of
a continuous signed core level for an exterior basin trajectory, given that the attractor
lies inside and the trajectory stays strictly inside after it crosses.
[BKChartCrossingStrict.lean](lean/QtaimProofs/BKChartCrossingStrict.lean) derives
that last condition from the strict inward derivative on the boundary.
[BKCoreBasin.lean](lean/QtaimProofs/BKCoreBasin.lean) proves that an inward compact core
with a unique stationary point lies in that point's basin. Certifying these hypotheses
on real densities and validating the full numerical change of variables remain open.
The current BK sphere uses sampled launch checks.

One way to grow a shaped core is to lower the density level of the connected
high-density region surrounding the attractor. At a regular level its outward
normal is \(-\nabla\rho/|\nabla\rho|\), making the reverse flux strictly positive by
construction. Check that the surface still has one radius per ray, excludes other
stationary points, and retains a positive lower bound on the reverse normal speed.
A global density level can be conservative in some directions. A smooth multipole
radius can extend those directions further while satisfying the same full-surface
test. An ellipsoid is a simple first control. Implementation and timing remain open.
In a paired comparison, let the shaped core contain the certified spherical control.
Every outer trajectory then starts at or beyond its spherical crossing along the
same reverse flow. Compare wall time, density derivative evaluations and basin
properties at matched tolerances. A shorter traced segment may still need more
angular samples if the shaped coordinates vary rapidly.

### Quick-win status update (2026-12-03)

The summit radiative correction findings below describe the original audit snapshot, not the current implementation. The
Bethe-log table now uses the published Korobov–Hilico–Karr values at the retained nodes from 0 through 7 bohr, and
QED-enabled requests above that published range are rejected. The fixed-nucleus electronic $\mathcal{O}(\alpha^3)$
leading radiative contact coefficient is now $\frac{4\alpha^3}{3}(2\ln c-\beta_{nr}(R)+19/30)$; the duplicate $-1/5$ was removed.
The unsupported $\alpha^4$ term was removed from `E_QED_tot` rather than represented as a validated correction.
Reference-value checks and C/Wolfram parity checks cover multiple table nodes.

This is still a partial leading-order result: the finite-nuclear-mass $\mathcal{O}(\alpha^3 m_e/M)$ terms in the
published molecular-ion Hamiltonian and all higher radiative orders are omitted. Linear interpolation error is not
bounded by these knot checks. The finite variational basis also does not impose or certify the Kato cusp. Keep the
summit labeled as a model and do not claim complete molecular QED or cusp-exactness.

This is a static audit of the repository at `e42b91dc3d1b744b4cce1d45b1307de13cd7b49f`. It compares scientific statements in `AGENTS.md`, `CONVENTIONS.md`, `HANDOFF.md`, and the site articles with the C and Wolfram implementations. No builds, tests, external research-code runs, or numerical calculations were performed for this audit.

**Reading the findings:** “Direct mismatch” means the implemented formula or data visibly conflicts with its stated contract or a cited primary result. “Derived” means the counterexample follows algebraically from the code and stated model. “Needs reproduction” means a numerical result or provenance still requires an independent run. These findings are a triage record, not a replacement for the site's independent mathematics, data, and citation review.

### Summary

The orbital density derivatives in the ordinary real-orbital path are internally consistent: C and native Wolfram Language use the same expressions for density, gradient, Hessian, positive kinetic density `G`, Laplacian kinetic density `K`, and `K - G = -∇²ρ/4` (`src/QTAIM.c:1110–1147`, `wolfram/QTAIM.wl:492–529`). That is a useful base, but C/WL agreement only checks two implementations against each other; shared formulas can share the same error.

The larger scientific contracts are not supported by the audited implementation. In particular, critical-point “certification” is based on finite point samples; basin solvers return finite-grid or finite-radius estimates; symmetry checks density at two points before projecting other observables; restored EDF density has no corresponding physical kinetic model; localization/delocalization indices are not computed; and the relativistic horizon API mostly selects metadata and exposes isolated kernels. At the audit snapshot, the H₂⁺/HD⁺ summit also had an incorrect Bethe-log table and α³ coefficient, plus response and partition calculations whose closure is imposed algebraically.

Keep the ordinary QTAIM core and the research extensions clearly separated. Until the blockers below have independent reference tests, describe the affected features as approximations or experimental models, and do not use internal closure or C/WL parity as evidence of scientific correctness.

### Findings

#### 1. Critical-point certification and topology completeness

**Direct mismatch — “certified” is stronger than the algorithm proves.** `qtaim_refine_and_certify_cp` samples the Hessian on a 3×3×3 point stencil, takes the largest sampled norm, multiplies it by `1.25`, and uses that value in a Krawczyk-style radius test (`src/QTAIM.c:1378–1410`). A finite set of point samples is not an enclosure of the Hessian over the whole box, and the calculation has no outward-rounded interval arithmetic or established derivative bound. The native WL implementation repeats the same 27-point sampling and factor (`wolfram/QTAIM.wl:563–579`). This can be a useful local heuristic, but it does not certify a root in the interval-analysis sense. The search then accepts candidates without requiring `cand.certified`, merges points closer than `10⁻³` bohr, and starts only from nuclear centers, selected internuclear fractions, and one centroid (`src/QTAIM.c:1450–1516`). It therefore proves neither root uniqueness in each returned box nor exhaustive critical-point discovery.

**Derived — nuclear-only attractor assumptions miss admissible density topology.** A simple constructed positive GTO density, `ρ = |φ_s|² + |φ_px|²` with normalized `s` and `p_x` orbitals on one center, has a bond critical point at the nucleus and two off-nuclear density maxima at `x = ±1/(2√a)`. This is an admissible one-particle density fixture, not a claim about a ground-state atom. With one nucleus the search has one seed, while the basin-attractor routine returns the nuclear center directly (`src/QTAIM.c:1461–1471`, `src/QTAIM.c:1838–1845`). The code needs either supported non-nuclear attractor handling or an explicit unsupported-topology result.

**Recommendation:** rename the present result a *local heuristic certificate* until a box-wide interval enclosure and root-exclusion procedure exist. Return completeness/status separately from CP type. Add adversarial fixtures with closely spaced roots, degenerate roots, non-nuclear attractors, and roots away from the current seed set. Keep Morse-sum checks diagnostic; matching the expected Euler sum does not prove the individual points are complete or correctly located.

#### 2. Zero-ODE solvers are discrete or bounded estimates, not exact basin solutions

**Update (branch `zfix`):** the grid/DAG classifier described below failed per-atom convergence and was removed; `qtaim_integrate_basins_zero_ode` now returns the ray integrator's properties, with `V_IQA` from a Becke grid assigned point by point with steepest ascent. Open: the ray integrator's `V_IQA` leaves vacuum regions of polyatomics uncovered (H2O RHF/6-31G*: sum of `E_IQA` -74.81 to -74.87 against SCF -76.0091). The bounded-ball statements about the 2D IAS solver still apply.

**Direct mismatch — finite spherical closure omits the infinite tail.** The 2D IAS solver integrates the IAS patch and a spherical cap at a finite `r_ball`, then reports their flux sum as the basin charge (`src/qtaim_zero_ode.c:669–718`). This closes the boundary of `Ω_A ∩ B_R`; it does not include the positive density outside that finite sphere. The API accepts a finite radius and documents a bounded-ball computation (`include/QTAIM.h:475–505`). The statement that this cap “cancels all multipole tails identically” in `CONVENTIONS.md:193` is not established by the code: Gauss flux through this finite closed surface gives charge inside the truncated region. A Gaussian density already supplies a simple counterexample: a finite hemisphere excludes a strictly positive tail.

**Direct mismatch — the 3D method is a graph/grid classifier.** `qtaim_integrate_basins_zero_ode` evaluates a finite multi-center quadrature grid, sorts its vertices by density, assigns ownership through neighbor propagation, and finally assigns unresolved vertices to the nearest attractor (`src/qtaim_zero_ode.c:977–995`, `src/qtaim_zero_ode.c:1169–1249`). That is a discrete basin estimator; it is not an exact solution of the continuous Liouville PDE or proof that each vertex follows a steepest-ascent characteristic. The fallback means some points can be assigned without a resolved gradient path. The conventional ray path also returns the nearest nuclear attractor on stagnation or iteration exhaustion (`src/QTAIM.c:1989–2003`, `src/QTAIM.c:2105–2120`).

**Wording correction:** along the stated ascent flow `ṙ = ∇ρ`, `dρ/dt = |∇ρ|² ≥ 0`. A descending-`ρ` sweep can propagate ownership *backward from attractors*; describe that orientation explicitly rather than saying `ρ` decreases along ascent trajectories (`CONVENTIONS.md:192`, `src/qtaim_zero_ode.c:1169–1175`).

**Recommendation:** publish the domain/radius, grid resolution, boundary residual, number of unresolved/fallback assignments, and an outer-tail estimate. Call the DAG result a discrete estimator. Establish convergence against an independent ray or reference integration on asymmetric and curved basins, not just symmetric mirror cases.

#### 3. Symmetry projection is not validated for the observables it copies

**Direct mismatch — the symmetry detector samples only two density values.** `qtaim_check_mol_op` tests density invariance at two off-axis points (`src/qtaim_sym_crystal.c:60–81`), then the symmetry basin routine copies `G`, `K`, `V_IQA`, and other scalars from representative atoms (`src/qtaim_sym_crystal.c:232–260`). It does not verify invariance of the AO 1-RDM, the 2-RDM/cumulant modes, or kinetic density.

**Derived — identical density does not imply identical kinetic density.** In a Cartesian GTO basis `f_j = x^j exp(-a r²)`, the symmetric off-diagonal perturbation `δP₀₃ = δP₃₀ = ε`, `δP₁₂ = δP₂₁ = -ε` leaves point density unchanged because `f₀f₃ = f₁f₂`, while changing `G` by an odd function proportional to `-2ε x exp(-2a r²)`. For a positive 1-RDM with interior occupations, sufficiently small `ε` preserves positivity. Thus density invariance alone cannot justify projection of every kinetic or IQA scalar.

**Direct mismatch — `C1` is not a full no-shortcut reference.** `QTAIM_SYM_C1` bypasses atom-orbit reduction, but wavefunction construction still caches mirror planes (`src/QTAIM.c:598–604`), and the shared attractor and ray routines still mirror-project attractors and block paths across those planes (`src/QTAIM.c:1831–1845`, `src/QTAIM.c:1893–1910`, `src/QTAIM.c:1953–1968`). Therefore maximal-symmetry versus C1 comparisons do not independently test all mirror shortcuts.

**Recommendation:** validate the full transformed RDMs and the invariance of each projected observable, or restrict projection to quantities proven from density symmetry. Make C1 disable cached mirrors and attractor projection as well as atom-orbit reduction. Add the constructed 1-RDM fixture and a parity-broken density fixture.

#### 4. EDF restoration mixes a density correction with physical kinetic observables

**Direct mismatch.** EDF primitives are added to `ρ`, its derivatives, and Hessian, but contribute `G_EDF = 0` and `K_EDF = -∇²ρ_EDF/4` solely to preserve the Bader identity (`src/QTAIM.c:1151–1191`). The wavefunction electron count is computed from MO occupations before EDF terms are loaded, and `qtaim_wfn_set_edf_primitives` does not add the EDF integral to `nelec` (`src/qtaim_wfx.c:366–368`, `src/qtaim_wfx.c:816–838`, `src/qtaim_wfx.c:98–136`).

The EDF may restore core density for topology and electrostatics, but it does not provide core orbitals or a core 1-/2-RDM from which physical `G`, `K`, localization, and IQA can be derived. For example, a normalized Gaussian core density has a nonzero kinetic energy if represented by its square-root orbital, while the EDF path's integrated `K` from `-∇²ρ/4` is zero over all space. The identity still holds algebraically; that does not make the kinetic values physical.

**Recommendation:** distinguish “density restored” from “kinetic/core properties available.” Carry the core electron count and a consistent core model, or mark `G`, `K`, energy, and indices unavailable for EDF contributions. Test population closure against valence plus integrated core charge.

#### 5. Localization, delocalization, and IQA status values are not honest

**Direct mismatch — localization index is hard-coded.** Both basin implementations set `lambda_loc` to zero for a one-electron system and otherwise to the basin population; `qtaim_integrate_basins_sym` fills `delta_pair_out` with zeros (`src/QTAIM.c:2340–2343`, `src/qtaim_zero_ode.c:1314–1323`, `src/qtaim_sym_crystal.c:274–280`). These are not calculations from the 2-RDM. For one electron, `ρ₂ = 0` and `ρ_xc(r,r′) = -ρ(r)ρ(r′)`, so the standard indices are `λ_A = N_A²` and `δ_AB = 2 N_A N_B`. A symmetric two-basin one-electron fixture therefore has `λ_A = λ_B = 1/4` and `δ_AB = 1/2`, while the current output is zero. The stated index sum rule in `CONVENTIONS.md:80` is not enough to infer correct individual indices.

**Direct mismatch — unavailable energy is populated as if computed.** When `compute_iqa == 0`, the potential accumulator remains zero but the code still returns `E_IQA = G + V_IQA = G` (`src/QTAIM.c:2230–2236`, `src/QTAIM.c:2339–2343`; same pattern in `src/qtaim_zero_ode.c:1278–1322`). The result struct has no availability flag. Also, `dV_surf` is documented as a Maxwell surface flux but set to literal zero by both paths (`include/QTAIM.h:146–150`, `src/QTAIM.c:2340–2343`, `src/qtaim_zero_ode.c:1317–1322`), although the documented punctured-Green identity defines this term as an actual boundary integral (`site/articles/bg-punctured-greens.html:79–110`).

**Recommendation:** implement the RDM-based indices, or remove/mark these fields unavailable. Add an explicit availability/status field for IQA and surface terms; never encode “not requested” as a physical zero. Check `λ_A + ½Σ_B≠A δ_AB = N_A` using an independently computed 2-RDM reference.

#### 6. H₂⁺/HD⁺ summit science at the audit snapshot

The Bethe-log and duplicate-constant findings in this section were fixed by the 2026-12-03 update above. Remaining
limitations include the missing finite-mass α³ recoil terms, omitted higher radiative corrections, unbounded linear
interpolation error between published table nodes, and a finite basis with no cusp enforcement. The `α⁴` formula
discussed below has been removed from the returned QED total pending an independent derivation.

##### Bethe logarithm and radiative corrections

**Direct mismatch against primary data.** `qtaim_bethe_lnk0` labels its values as the Korobov H₂⁺ ground-state Bethe logarithm (`src/qtaim_h2p_lchem.c:112–129`), but at `R=0.50, 1.00, 1.40, 2.00 bohr` it returns `3.8421100, 3.3522750, 3.1494120, 3.0125646`. Korobov, Hilico, and Karr's nonrelativistic table gives `3.215803070, 3.062912414, 3.027454949, 3.012508830` at those separations ([supplemental Table I](https://theor.jinr.ru/~korobov/papers/rel_Bethe_log_Supplemental.pdf)). The errors are particularly large below equilibrium and cannot be covered by piecewise linear interpolation.

The leading `α³` coefficient also subtracts an extra `0.20`: the implementation uses `19/30 - 0.20` (`src/qtaim_h2p_lchem.c:791–799`), but the cited one-loop expression is `5/6 - 1/5 = 19/30` ([Korobov et al., Eq. 6](https://doi.org/10.1088/0953-4075/37/14/012)). The implemented `α⁴` coefficient does not match that paper's one-loop expression `4π(139/128 - ln 2/2) + 5π/48`; the paper separately lists a two-loop `α⁴` term and higher relativistic terms (same source, Eqs. 6–8). `src/qtaim_h2p_lchem.c:799` includes neither a documented derivation nor the separately listed two-loop term. The implemented and native WL coefficients match each other, but that parity does not resolve the mismatch (`wolfram/QTAIM.wl:2588–2596`).

**Recommendation:** replace the table from a named, unit-consistent source; implement interpolation with a declared error bound; derive every radiative coefficient with the correct perturbative order and state approximation; and add reference-value checks at multiple `R`, including the united-atom and dissociation limits. Do not label the sum “radiative QED” without listing omitted orders and terms.

##### Cusp and moving zero-flux surface

**Direct mismatch — cusp exactness is not enforced or checked.** The solver uses a finite 80-function Laguerre–Legendre prolate basis (`src/qtaim_h2p_lchem.c:20–24`, `src/qtaim_h2p_lchem.c:132–156`, `src/qtaim_h2p_lchem.c:208–254`) and diagonalizes a variational generalized eigenproblem (`src/qtaim_h2p_lchem.c:294–344`). There is no cusp constraint or residual check at either nucleus. Kato's condition applies to the spherical average of the exact Coulomb eigenfunction; a low energy error does not certify contact density or cusp satisfaction ([Kato, 1957](https://doi.org/10.1002/cpa.3160100201)). Call the basis cusp-capable only if the relevant derivative condition is imposed or independently measured.

**Derived — IAS displacement omits surface slope.** The code computes a pointwise displacement ratio `-ρ₁,η / ρ₀,ηη` (with coordinate factors) at each fixed `ξ` (`src/qtaim_h2p_lchem.c:565–596`). For an IAS represented as `η=h(ξ)`, the prolate metric gives the zero-flux condition `(1-η²)ρ_η - (ξ²-1)h′ρ_ξ = 0`. Linearizing around the symmetric surface `η=0` yields `ρ₁,η + hρ₀,ηη - (ξ²-1)h′ρ₀,ξ = 0`. The implemented local ratio omits the `h′ρ₀,ξ` term except at special points/cases, so it does not establish the zero-flux condition for the displaced full surface. The BCP displacement can still be a local approximation.

**Recommendation:** solve the coupled surface equation for `h(ξ)` and verify the residual along the whole surface; independently integrate populations without defining one as `1-N_other`.

##### Field response, corrections, and built-in closure

**Direct mismatch — transverse-field density is absent.** `F_x` produces `π_u` coefficients that enter only `sum_cpi2` and the overall normalization (`src/qtaim_h2p_lchem.c:534–539`). The BCP, density, contact, IAS, and population expressions later use only `σ_g` and `σ_u` channels (`src/qtaim_h2p_lchem.c:541–626`). The first-order `σ_g × π_u` density response is therefore absent from those outputs; second-order normalization alone is not a complete second-order state/density response. The all-flags HD⁺ test sets `F_x`, but checks only gross closure and a few nonzero outputs (`tests/test_qtaim_c.c:650–693`).

**Direct mismatch — some checks are true by construction.** `N1 = 1 - N2` (`src/qtaim_h2p_lchem.c:614–615`) and `E_IQA_atom2 = E_total_max - E_IQA_atom1` (`:810–814`) make the corresponding closure assertions in the test tautological (`tests/test_qtaim_c.c:677–681`). They do not validate the basin integration or atomic energy partition. The Breit–Pauli `p⁴` identity uses the field-free `E0_bo` and `Vne0_bo` while the expectation integrals can use the field-mixed state (`src/qtaim_h2p_lchem.c:635–697`); `p⁴ψ = 4(E−V)²ψ` requires the same eigenstate and Hamiltonian. Treat this correction as unverified for mixed states.

**Scope mismatch.** The non-BO shift uses a hard-coded `R`-dependent factor and a second-order `g/u` mixing model (`src/qtaim_h2p_lchem.c:518–532`), not a coupled electron–nuclear eigenproblem. The “cavity QED” block is a two-electronic-state by three-photon-state 6×6 truncation (`:757–788`) and silently leaves zero output if diagonalization fails (`:784–788`). `beta_zzz` is independent of `omega` (`:738–755`), so it is a static expression rather than a demonstrated frequency-dependent SHG response. These may be useful models, but their domains, convergence, and errors are not established by the single combined test at `R=2`.

**Recommendation:** describe this module as a fixed-`R`, finite-basis perturbative model until each term has provenance, validity bounds, and independent convergence tests. Add one-flag-at-a-time tests, state and eigenpair residuals, non-tautological atom integrations, `F_x` density/parity checks, `λ_cav→0` and electronic/photon basis convergence, and resonance/damping checks.

#### 7. The advertised relativistic horizon is not an integrated implementation

**Direct mismatch — AUTO chooses metadata, not the advertised physics path.** `qtaim_resolve_horizon_lambda_c` selects `0` or `1/c`, and `qtaim_wfn_from_sector_plugin` stores the choice as wavefunction metadata (`src/qtaim_ga44_plugin.c:415–428`, `:496–511`). The Erf Coulomb and curvature-weight routines are isolated public functions (`:431–474`); no core basin, IQA, or Maxwell integration consumes `horizon_lambda_c`. The ordinary field path remains Coulombic. Thus `CONVENTIONS.md:181`'s claim that AUTO activates a Compton skin and Erf-Maxwell on relativistic/non-BO plugins is not borne out by the reachable C data flow.

**Direct mismatch — the returned “osmotic density” is one current component.** `qtaim_dirac_polar_mth` assigns `gamma_osm_out = J^0` and returns `σ`, `ω`, and a rotor (`src/qtaim_ga44_plugin.c:352–412`). That is not the convention's mass-weighted electron+nuclear body-frame density for a general many-body non-BO state (`CONVENTIONS.md:197`). `J^0` can also vanish at nodes, so it is not strictly positive everywhere. When `hypot(σ,ω) ≤ 10⁻³⁰`, the routine fabricates the identity rotor and returns success (`:397–410`), despite the polar rotor being undefined there; a nonzero null even spinor can have nonzero current with `ψψ̃=0`.

**Derived — the curvature formula is not a probability for all API inputs.** For positive `lambda_c`, the public weight is `½ erfc(s/(√2 λ)) + λH exp[-s²/(2λ²)]/√(2π)` (`src/qtaim_ga44_plugin.c:463–474`). It has no `[0,1]` guard or restricted curvature domain; at `s=0`, choosing `λH=2` gives `1.298…`. It is therefore not, over the public input domain, a positive bounded POVM weight. The cited unique-continuation theorem only says that under its operator/subspace hypotheses a state cannot vanish on a nonempty open set ([Bär & Strohmaier](https://arxiv.org/abs/math-ph/0004002)); it does not establish a Compton collar norm, a `λ_C²` kinetic estimate, or positivity of this scalar curvature expansion.

**Recommendation:** either implement and verify the actual positive effect and its use in basin/field integrals, or label these functions as isolated approximations. Make nodes and undefined polar decomposition explicit errors/statuses. Separate theorem statements from model assumptions and derived scaling claims.

#### 8. Documentation, availability, and validation need a common scientific status

`CONVENTIONS.md` and `HANDOFF.md` describe the library as having certified critical points, exact mirror shortcuts, global zero-ODE topology, all-geometry IQA closure, cusp-exact H₂⁺ ETOs, full 15-rung non-BO/QED physics, and activated Compton POVMs. Several of those claims exceed what the corresponding code path establishes (findings above). Site articles then present several of the same claims as numerical conclusions. The tests mostly check C/WL parity or closures computed by construction; for example the summit has one combined pair of flag settings at one geometry (`tests/test_qtaim_c.c:641–693`). These are useful smoke/parity checks, not independent scientific validation.

The usual Born–Oppenheimer real-orbital density-jet identities are supported by direct algebra in both languages. The separate `E_virial = -G` value is explicitly an equilibrium regional estimate in the public struct (`include/QTAIM.h:143–148`); keep it distinct from independently integrated `E_IQA` and state the stationary-geometry/eigenstate assumptions whenever comparing it with total BO energy.

### Recommended next steps

1. **Complete the H₂⁺/HD⁺ radiative model.** Derive and independently validate the finite-mass α³ terms, higher-order terms, and interpolation error; retain the current output's partial fixed-nucleus scope until then.
2. **Fix scientific availability semantics.** Do not return `lambda_loc`, `delta_pair`, `dV_surf`, or `E_IQA` as physical values when they are placeholders or not requested. Add explicit status/availability before further consumers depend on them.
3. **Bound the claim of topology and basin accuracy.** Implement real interval certification and search completeness, or report heuristic candidates and discrete/bounded basin estimates with error/status data. Include non-nuclear-attractor and finite-tail cases.
4. **Make symmetry independently testable.** Verify the full input density matrices and each projected observable; make C1 remove every mirror shortcut; compare atom-resolved values, not only sums.
5. **Define EDF/core semantics.** Track restored core population and either supply a consistent kinetic/RDM model or mark affected observables unavailable.
6. **Narrow horizon and summit claims to the actual model.** Document which Hamiltonian, state, truncation, frequency, field order, and perturbative terms each flag implements. Keep experimental derivations out of “orthodox QTAIM” guarantees until independently reviewed.
7. **Add independent science tests before changing review status.** Use analytic fixtures (single Gaussian, one-electron two-basin density, symmetry-preserving density with asymmetric kinetic density), and independent references (critic2/Multiwfn for standard topology and basins; published H₂⁺ values for the summit). Check convergence and residuals, not just C/WL parity or imposed closure.

### Unresolved questions

- I did not inspect the external research-code tree referenced by `HANDOFF.md`; some coefficients may have derivations or validation there that are absent from this repository. Such provenance would not change the source-level formula mismatches above but could explain intent and define the valid scope.
- I did not execute any fixtures or independently recompute published summit values. The Bethe-log table and QED coefficient comparisons are direct source/formula comparisons; current output errors and downstream observable impact still need measured confirmation.
- The exact scientific meaning intended for `lambda_loc`, `dV_surf`, and the beyond-BO `E_IQA_atom*` outputs is not sufficiently defined in their public comments. The recommendations assume the conventions and field names currently present.

### Primary references

- K. Korobov, L. Hilico, and J.-Ph. Karr, *Calculation of the relativistic Bethe logarithm in the two-center problem*, supplemental nonrelativistic Bethe-log table: [PDF](https://theor.jinr.ru/~korobov/papers/rel_Bethe_log_Supplemental.pdf).
- V. I. Korobov and Z.-X. Zhong, *Bethe logarithm for the H₂⁺ and HD⁺ molecular ions*, finite-mass $\mathcal{O}(\alpha^3)$ Hamiltonian and rovibrational results: [PDF](https://theor.jinr.ru/~korobov/papers/Bethe_log_H2_HD_PRA12.pdf).
- V. I. Korobov et al., *Relativistic and QED corrections to the 2pσᵤ(v=1) state of H₂⁺*, leading α³ and α⁴ expressions: [DOI](https://doi.org/10.1088/0953-4075/37/14/012).
- K. Pachucki and J. Komasa, *Excitation energy of ⁹Be*, leading QED formula and α⁴ approximation: [DOI](https://doi.org/10.1103/PhysRevA.73.052502).
- T. Kato, *On the eigenfunctions of many-particle systems in quantum mechanics*, Coulomb cusp theorem: [DOI](https://doi.org/10.1002/cpa.3160100201).
- R. F. W. Bader et al., *Electron Delocalization and the Fermi Hole*, QTAIM electron localization/delocalization indices: [DOI](https://doi.org/10.1021/ja953563x).
- C. Bär and A. Strohmaier, *Semi-Bounded Restrictions of Dirac Type Operators and the Unique Continuation Property*: [arXiv](https://arxiv.org/abs/math-ph/0004002).

---

## Part 4: Field response

**Fixed-axis static-field QTAIM rung**

*Merged from `FIELD_RESPONSE_HANDOFF.md` on 2026-12-11. These sections were added in this checkout by 2026-12-10 and are on no branch: "State-space PMP gradient versus IAS representation", "Candidate fixed-R BO boundary identities and limits", "What an IAS adds, and what it cannot add" and "Publication-level target", with their subsections. Smaller edits elsewhere are also uncommitted.*

This is the agreed next waypoint after the zero-field finite-mass baseline. The first field comparison keeps the
molecular axis fixed in the body frame. A field-dressed rotational state in the laboratory frame is a separate later
problem because it also changes the molecular orientation distribution.

### Physical comparison

For a total charge distribution with dipole operator $\boldsymbol{\mu}=\sum_a q_a\mathbf{r}_a$, use the uniform-field
Hamiltonian

$$
H(\mathbf{F}) = H(\mathbf{0}) - \mathbf{F}\cdot\boldsymbol{\mu}.
$$

In atomic units, the electronic term for one electron is $+\mathbf{F}\cdot\mathbf{r}_e$; fixed nuclear charges add the
constant $-\sum_A Z_A\mathbf{F}\cdot\mathbf{R}_A$. Solve the field-dressed state for each nonzero field. Adding the
energy term to a field-free density does not calculate the Stark response.

Use the same isotope, nuclear masses, geometry, orientation, state/sector, and normalization at $\mathbf{F}$ and zero
field, and report $\Delta_{\mathbf{F}}X=X(\mathbf{F})-X(\mathbf{0})$. At minimum, $X$ includes the density, its critical
points and Hessian signatures, zero-flux IAS, basin populations and multipoles, kinetic densities $G$ and $K$, and
integrated $L(\Omega)$ when its numerical evaluation is validated. Also report energy and total dipole, but do not use
energy-only changes as evidence for a density response. For nonlinear response, include both $+\mathbf{F}$ and
$-\mathbf{F}$ and separate the odd/even parts.

For a moving basin $\Omega_A(\mathbf{F})$, use the exact population split

$$
\begin{aligned}
N_A(\mathbf{F})-N_A(\mathbf{0}) ={}&
\int_{\Omega_A(\mathbf{0})}[\rho_{\mathbf{F}}-\rho_{\mathbf{0}}]dV \\
&+\int_{\Omega_A(\mathbf{F})\setminus\Omega_A(\mathbf{0})}\rho_{\mathbf{F}}dV
-\int_{\Omega_A(\mathbf{0})\setminus\Omega_A(\mathbf{F})}\rho_{\mathbf{F}}dV.
\end{aligned}
$$

The first term is the density response on the reference basin; the last two are the moving-boundary contribution. The
IAS at each field must satisfy $\nabla\rho_{\mathbf{F}}\cdot\mathbf{n}_{\mathbf{F}}=0$. Report the raw population
closure and an independent zero-flux residual; do not impose closure.

### Orientation and expected symmetry controls

Let $\hat{\mathbf{R}}$ be the internuclear-axis unit vector. The dyadic presentation uses

$$
\mathbf{F}_{\parallel}=(\mathbf{F}\cdot\hat{\mathbf{R}})\hat{\mathbf{R}},\qquad
\mathbf{F}_{\perp}=\mathbf{F}-\mathbf{F}_{\parallel}.
$$

The equivalent geometric-algebra presentation uses the same vectors, with the scalar $\mathbf{F}\cdot\hat{\mathbf{R}}$
for the axial component and the bivector $\mathbf{F}\wedge\hat{\mathbf{R}}$ for the oriented transverse plane. Its
magnitude equals $|\mathbf{F}_{\perp}|$. These are two notations for one Hamiltonian and one computed state, not two
field terms to add together.

For fixed-nucleus H$_2^+$ aligned with $z$, zero-field exchange symmetry makes the two basin populations equal. A
longitudinal field breaks the $z\mapsto-z$ symmetry; a transverse field preserves reflection through the midplane, so
equal basin populations and a midplane IAS remain symmetry controls even though the density and BCP can polarize
transversely. These are symmetry predictions for this fixed-axis model; numerical results must still locate the BCP and
IAS from the field-dressed density. For finite-mass HD$^+$, the zero-field mass asymmetry can already make the basins
unequal; field effects are measured relative to that HD$^+$ baseline and may reinforce or oppose its asymmetry.

In strict clamped-nucleus $\mathcal{L}_{\mathrm{BO}}$, H$_2^+$ and HD$^+$ have the same electronic Hamiltonian at the
same fixed geometry and field: isotope masses do not enter that electronic solve. Any difference attributed to mass
requires an explicitly finite-mass or nuclear-motion model. In a quantum-nuclear calculation, state whether the
reported density is fixed-$R$ conditional, rovibrationally averaged in a molecule-fixed frame, or laboratory-frame.

### Classical nuclei, quantum nuclei, and spin statistics

| Model | H$_2^+$ | HD$^+$ |
|---|---|---|
| Fixed classical nuclei | No nuclear spin-statistics constraint is applied. The BO electronic field depends on charges and geometry, not isotope mass. | Same BO field at matched geometry; H/D labels do not change the clamped electronic Hamiltonian. |
| Quantum nuclei | The two protons are identical spin-$1/2$ fermions. Spatial exchange symmetry is coupled to nuclear spin and rotation; the electric interaction is spin-independent at this level and does not erase the sector label. | H and D are distinguishable, so there is no H\u2013D exchange restriction. Hyperfine spin labels matter only when spin-dependent interactions or resolved channels are included. |

The phrase “proton versus deuteron spin statistics” needs a system definition: comparing identical-proton and
identical-deuteron exchange statistics requires H$_2^+$ and D$_2^+$; HD$^+$ contains one of each and has no exchange
between them. Do not model an HD$^+$ spin channel as an identical-particle exchange sector. The H$_2^+$ coupling of
proton exchange, nuclear spin, and rotation is discussed by Schiller et al. [PRA 95, 043411 (2017)](https://doi.org/10.1103/PhysRevA.95.043411).

For HD$^+$, the permanent dipole of the isotopically asymmetric ion and its nonadiabatic origin are treated in the
primary literature, including [Bishop and Cheung, PRA 31, 22 (1985)](https://doi.org/10.1103/PhysRevA.31.22) and
[Bishop and Cheung, PRA 60, 3604 (1999)](https://doi.org/10.1103/PhysRevA.60.3604). Nonadiabatic electric
polarizabilities of hydrogen molecular ions have been calculated from the three-body Schr\u00f6dinger equation by
[Puchalski, Komasa, and Pachucki (2014)](https://arxiv.org/abs/1407.1973). These establish relevant response
observables, not the QTAIM basin/IAS response proposed here.

### Triple-stack implementation and publication gates

- C17 must evaluate the field-dressed density jets and recompute critical points, IAS, and basins. Keep the electric
  field as a Hamiltonian/state parameter; do not append it as a synthetic density component.
- Native Wolfram Language must implement the same fixed-axis equations and result schema. The WL+C bridge must call the
  same C state and expose the field vector, gauge/origin convention, and state protocol.
- Parallelize independent field strengths, signs, orientations, and spatial points with OpenMP. Keep reductions in a
  fixed order and avoid nested parallel pools.
- Compare longitudinal and transverse fields at matched magnitudes, include $+F/-F$, verify the zero-field limit, and
  report basis, field-step, and grid/surface convergence. A C/WL match is parity evidence, not an independent reference.
- Explain one result twice: dyadics make the Cartesian response tensor and component accounting direct; $G$ makes the
  rotation/reflection geometry explicit. Include the exact vector/dyadic-to-multivector map so readers can verify that
  the two views agree.

### Follow-on: connect H₂⁺ bond formation and dissociation to the IAS

Before optimizing a field, establish the one-coordinate H₂⁺ reference: scan the fixed-axis, field-free electronic
state over internuclear separation $R$, from the bonded region toward the $\mathrm{H}+\mathrm{H}^+$ threshold
$E_\infty=-1/2\ E_h$. At every $R$, record the energy and $-dE/dR$ alongside the density topology: all critical
points and their Hessian signatures, $\rho_{\mathrm{BCP}}$ and its Hessian eigenvalues, both basin populations, and
the IAS geometry. This lets the study test how the molecular graph and basin partition track energetic binding.
Do not assume the BCP disappears at a finite $R$: the symmetric finite-$R$ solution can approach a degenerate
zero-density limit as $R\to\infty$. Test the topology and the symmetry-adapted versus localized dissociation limits.

Evaluate the electronic stress traction on the IAS as a candidate mechanical diagnostic, not as a preselected
definition of an optimal field. With local IAS unit normal $\mathbf n$, report the traction
$\mathbf t=\boldsymbol\sigma\mathbf n$, its normal component $t_n=\mathbf n\cdot\boldsymbol\sigma\mathbf n$,
and its tangential component. Also report the integrated axial transmission
$F_{\mathrm{IAS},\parallel}=\int_{\mathrm{IAS}}\hat{\mathbf R}\cdot\mathbf t\,dS$ and the surface virial
$W_{\mathrm{IAS}}=\int_{\mathrm{IAS}}\mathbf r\cdot\mathbf t\,dS$. Compare these with the potential-curve force,
well depth, BCP measures, and basin response across $R$. A pointwise maximum of $t_n$ is not itself a dissociation
objective; stress-tensor surface terms enter subsystem force and virial balances, while the zero-flux IAS is defined
by $\nabla\rho\cdot\mathbf n=0$.

For a nonzero uniform dc field, treat the fixed-$R$ electronic state as a Stark resonance and track both its real
energy and ionization width, $\mathcal E_{\mathrm{res}}=E_{\mathrm{res}}-i\Gamma_{\mathrm{ion}}/2$. A finite-basis
real eigenvalue alone can hide field ionization. For QTAIM, use a real, positive localized resonance density and
document the inner-region normalization and absorber/box convergence; do not treat an arbitrary complex resonance
amplitude as a density field.

The selected first meaning of “optimal field” is a static barrier-suppression threshold, not pulse yield. For each
orientation, construct the total field-coupled nuclear curve from the resonance real part, internuclear repulsion, and
all nuclear field-coupling terms, with the origin and center-of-mass convention stated. Define the candidate threshold
as the smallest $|F|$ at which the molecular minimum is no longer separated from the selected dissociation channel by
a positive barrier. Track $\Gamma_{\mathrm{ion}}(R,F)$ over the same region and report the field/barrier/width curve;
do not name a single “optimal” value until an acceptable ionization width or lifetime has been specified. This is a
static threshold definition, not a finite-time dissociation yield. Pulse yield needs nuclear dynamics and a stated
pulse duration and target yield. Use a field scan or constrained scalar optimization for the static threshold;
Pontryagin's maximum principle belongs only after a time-dependent control problem has an explicit objective, state
equations, and field constraints.

The stress/force connection follows Bader's subsystem mechanics treatment
([J. Chem. Phys. 73, 2871 (1980)](https://doi.org/10.1063/1.440457)); integrated QTAIM surface properties have
been tested against bond energies by Platts
([Phys. Chem. Chem. Phys. 7, 3805 (2005)](https://doi.org/10.1039/B510993K)). Static-field H₂⁺ calculations
already treat the electronic levels as complex resonances and compute their ionization widths
([Tsogbayar and Horbatsch, J. Phys. B 46, 085004 (2013)](https://doi.org/10.1088/0953-4075/46/8/085004)).
These sources motivate observables and numerical treatment; they do not establish a universal stress-based
dissociation criterion.

### Demonstrate a topology–reaction link before using an optimizer

An optimizer cannot establish that a QTAIM observable predicts chemistry. For H₂⁺, define the outcome as the nuclear
probability flux through a stated large-$R$ surface into the $\mathrm{H}(1s)+\mathrm{H}^+$ channel by time $T$;
track electron ionization as a separate channel so ionization loss is not counted as dissociation. Along the same
calculations, record the conditional electronic QTAIM observables as functions of $R$ and time: the BCP and its
Hessian eigenvalues, $\rho_{\mathrm{BCP}}$, graph connectivity, basin charge transfer, and integrated IAS traction
and virial. Compare their ability to predict dissociation across field strength, orientation, and initial nuclear
state. A bond path alone is not a reaction rate or a complete definition of a chemical bond (Bader makes this
distinction explicitly in [J. Phys. Chem. A 113, 10391 (2009)](https://doi.org/10.1021/jp906341r)); in the symmetric
H₂⁺ dissociation limit, test whether its BCP becomes asymptotically degenerate rather than assuming a finite-$R$
topology change.

If nuclear motion is represented by a wavepacket $\chi(R,t)$, keep the conditional topology record
$T[\rho_e(\mathbf r\mid R,t)]$ distinct from topology of the nuclear-averaged density. A nuclear-weighted diagnostic
$\int |\chi(R,t)|^2 T[\rho_e(\cdot\mid R,t)]\,dR$ is also distinct from
$T[\int |\chi(R,t)|^2\rho_e(\cdot\mid R,t)\,dR]$; topology is nonlinear, so these operations need not agree.

The repository already has a distinct pulse-control result: `h2p-driven` checks moving-QTAIM-surface Reynolds
continuity, while `h2p-laser` / `research-moving-surface-control` use peak-capped, fixed-fluence Pontryagin controls
to steer electron localization through the transition-charge part of $\mu_{gu}(R)$. Their reviewed objectives are
electron localization and basin transfer, not maximum nuclear dissociation yield and not an IAS-stress criterion;
reuse their adjoint and moving-surface machinery rather than claiming that result answers the new objective.

For the new pulse question, the clean first objective is maximize an outgoing nuclear-channel probability
$P_{\mathrm{diss}}(T)$ for an explicitly prepared initial state, subject to separate constraints on electron ionization,
fluence, peak field, pulse duration, and bandwidth. Define dissociation by an asymptotic channel projection or
outgoing nuclear flux through $R_{\mathrm{out}}$ with recrossing handled; do not equate upper-surface population with
dissociation yield. Keep $P_{\mathrm{ion}}$ as a separate loss channel. “Unrestricted by an existing experiment” still
needs a bounded admissible field set: without amplitude, duration, and spectral/fluence limits, there is no unique
physical maximizer. The H₂⁺ two-surface nuclear-wavepacket model is the efficient first level; it cannot guarantee
nonionization unless ionization is included through additional channels or a separately validated width model.

Use PMP/adjoint propagation first for this open-loop waveform problem. It gives necessary conditions and a practical
gradient, not a guarantee of the global optimum; use multiple starts and report convergence across control
parameterizations. HJB would answer the stronger feedback question “what field is best from each state?”, but a value
function over the full electron–nuclear state is not a practical first computation; any reduced state needs its own
validation. Neither method proves a topology–reaction link.

For the first causal test, do not put an IAS reward into the optimizer. Optimize $P_{\mathrm{diss}}$ under the same
ionization/fluence/peak/bandwidth constraints, then record the moving-surface basin-transfer rate
$-\int_{S_{AB}(t)}(\mathbf j_e-\rho_e\mathbf u_S)\cdot\mathbf n_A\,dS$, the basin populations, BCP descriptors, and
IAS traction as outputs across optimized and matched control pulses. A basin-transfer flux is the more direct first
IAS quantity because the Reynolds identity connects it to $\dot N_A$; stress traction is a secondary mechanical
diagnostic and requires the full time-dependent force balance. Test predictive value across a pulse family before
adding an IAS term as a multiobjective target, which would otherwise make the claimed relation partly self-fulfilling.
Critical-point creation or loss can make topology observables nonsmooth, so gradient-based optimization must be
checked across those events or use smooth, validated descriptors there. A 1D collinear H₂⁺ calculation using
time-dependent surface flux separates dissociation and dissociative-ionization channels, but its soft-core model is
not the 3D Coulomb/QTAIM result required here ([Yue and Madsen, arXiv:1410.1916](https://arxiv.org/abs/1410.1916)).

### State-space PMP gradient versus IAS representation

The answer to “does the optimal field from the wavefunction equal the field from IAS properties?” is conditional.
For a fixed-$R$, field-free H₂⁺ two-state model, the *same* Pontryagin gradient can be rewritten as an integral on
the fixed internuclear plane, provided that the IAS integrand is the state–costate transition density and the
bulk transition-dipole/spectral-gap factor is retained. This is an exact boundary representation of the same
functional derivative, not an independent control law based on the ordinary QTAIM density or stress.

In atomic units, let $H=H_0+\epsilon(t)D$, with $D=-z$, and let the real normalized BO states be
$\psi_g,\psi_u$, with $\psi_g>0$ and $\partial_z\psi_u>0$ on $z=0$. Write
$\Psi=\chi_g\psi_g+\chi_u\psi_u$ and $\Lambda=\xi_g\psi_g+\xi_u\psi_u$, where $\Lambda$ is the PMP costate.
For the fluence-penalized terminal objective
$J=\Phi[\Psi(T)]-(\alpha/2)\int\epsilon(t)^2dt$, the open-loop gradient is

$$
\frac{\delta J}{\delta\epsilon(t)}=\frac{2}{\hbar}\,\operatorname{Im}\langle\Lambda(t)|D|\Psi(t)\rangle-\alpha\epsilon(t).
$$

The off-diagonal dipole matrix element gives
$\langle\Lambda|D|\Psi\rangle=\int dR\,D_{gu}(R)(\xi_g^*\chi_u+\xi_u^*\chi_g)$. Green's identity on
$z>0$ gives the Herring relation $\Delta E_{ug}s_{gu}=(1/2)\int_{z=0}\psi_g\partial_z\psi_u\,dS$. Therefore

$$
\langle\Lambda|D|\Psi\rangle=
\int dR\,\frac{D_{gu}(R)}{2s_{gu}(R)\Delta E_{ug}(R)}\int_{z=0}\partial_z(\Lambda^*\Psi)\,dS.
$$

Thus a wavefunction-and-costate implementation and this complete fixed-plane boundary implementation produce the
same PMP field (up to numerical error). The surface object is $\partial_z(\Lambda^*\Psi)$, a generally complex
transition density, and its multiplier $D_{gu}/(s_{gu}\Delta E_{ug})$ is bulk/spectral information. Replacing it
with $\rho=|\Psi|^2$, BCP descriptors, basin charge, or stress generally changes the control problem. An HJB policy
can depend on a reduced set of IAS observables only after that set is shown to be sufficient for the value gradient.

The identity is restricted to the fixed symmetry plane and field-free $g/u$ basis; a driven QTAIM surface moves and
need not be that plane. It also does not make a two-state field physically nonionizing: ionization is absent from
that truncated Hilbert space. Before using this in code, preserve the sign convention. With the Hamiltonian above,
$D_{gu}=\langle\psi_g|-z|\psi_u\rangle$, and $J_z$ positive from A ($z<0$) to B ($z>0$), direct differentiation
of $P_u=|c_u|^2$ gives

$$
\dot P_u=-\frac{2\epsilon D_{gu}}{\hbar}\operatorname{Im}(c_g^*c_u)
=-\frac{\epsilon D_{gu}}{s_{gu}\Delta E_{ug}}\int_{z=0}J_z\,dS.
$$

Any alternate plus sign must state the alternate definition of $D_{gu}$, the field coupling, or the surface normal.
This equation is a local population-transfer identity; it is not the global PMP gradient unless the chosen terminal
objective makes the PMP costate equal to the corresponding projector action.

This is a one-way reduction. For clamped nuclei, a specified $\Psi_{\mathrm{chem}}(t)$ fixes $\rho_e(\mathbf r,t)$;
when two nuclear attractors and a regular basin separatrix exist, the selected QTAIM IAS follows from that density
and the basin assignment. At a degenerate critical point or after an attractor changes, the two-basin IAS may be
ambiguous or absent. The reverse map is not unique: $\psi_g$ and $e^{ikz}\psi_g$ have the same instantaneous
density and IAS but different current and kinetic energy. No collection of ordinary IAS geometry, density, charge,
or stress descriptors reconstructs the full complex state or its correlations. For quantum nuclei, a surface from
$\rho_e(\mathbf r\mid R,t)$ at fixed $R$ is distinct from a surface from the nuclear-averaged $\rho_e(\mathbf r,t)$;
the density choice must be stated before claiming that $\Psi_{\mathrm{chem}}$ determines “the IAS.”

#### The same question at the full $L_{\mathrm{chem}}$ rung

For a transferability comparison, apply the same physical field history to the two
registered states. For a regional observable \(Q\), compare the field-induced changes
\([Q_B[F]-Q_B[0]]-[Q_A[F]-Q_A[0]]\) on their separately relaxed regions. At weak
drive the Fourier-resolved version is the difference between the two response functions.
Use a common physical frequency, polarization, envelope, frame and time caps. Treat any
physical radiation or exterior flux as part of the balance. In a charged ion, account
for center-of-mass acceleration before interpreting internal rearrangement.

Test gauge covariance at a fixed field history. For the same electric and magnetic fields,
compare the gauge-related states, mechanical currents, regional operators and caps. Repeat
that check separately from changes in frequency or field strength, which probe different
physical responses. For this isotope matrix, homonuclear ground-manifold rovibrational
electric-dipole selection rules give a control on the weak heteronuclear dipole response.
Use the selected \(J\) and parity sectors explicitly and include the swept-region term in
any susceptibility of a moving basin. [Molecular-ion selection rules](https://www.exphy.hhu.de/fileadmin/redaktion/Fakultaeten/Mathematisch-Naturwissenschaftliche_Fakultaet/Physik/AG_Schiller/documents/Schiller_Precision_spectroscopy_of_molecular_hydrogen_ions_-_an_introduction_2023.pdf#page=15)

For non-BO H$_2^+$, let $X=(\mathbf r_e,\mathbf R_1,\mathbf R_2,\text{spin})$ denote the complete matter
coordinates. A specified pure $\Psi_{\mathrm{chem}}(X,t)$ determines its electron 1-RDM and therefore its
diagonal electron density, but it does not select which real-space field defines the IAS. One may use the
nuclear-marginal electron density $\rho_e(\mathbf r,t)$, a molecule-fixed conditional density
$\rho_e(\mathbf r\mid\mathbf R,t)$, or a specified multicomponent field such as $\Gamma_{\mathrm{MC}}$;
these are different fields and can produce different basin partitions. The density, frame, conditioning, and
attractor labels are part of the IAS definition. For a regular density gradient flow with the chosen nuclear
attractors, the zero-flux separatrix is then determined by that field. At a critical-point degeneracy or topology
change, a two-basin IAS may cease to be regular or cease to exist. This is the QTAIM construction from the selected
density, not a surface defined directly by the full configuration-space wavefunction ([Bader, 2001](https://doi.org/10.1007/s002140000233)).

The reverse remains non-injective if “IAS data” means surface fields, local derivatives, stresses, currents, or
integrals, even when those are evaluated for every $L_{\mathrm{chem}}$ rung. They are boundary traces of reduced
fields and discard information about the state in the interiors of the basins and in the correlated nuclear
coordinates. For example, in a clamped-nuclei one-electron model, $\psi$ and $e^{if(\mathbf r)}\psi$ have the same
full position density and hence the same density-defined IAS, but generally different phase/current and kinetic
information. Taking $f$ smooth and zero in a neighborhood of the IAS also leaves any finite-order local boundary
jets unchanged at that instant. A time history under a specified Hamiltonian is a separate inverse-observability
problem; no general injectivity result for the IAS record is assumed here.

There is a precise stronger object that does encode a pure state: the full off-diagonal three-particle kernel
$\Gamma_{epp}^{(3)}(X;X',t)=\Psi_{\mathrm{chem}}(X,t)\Psi_{\mathrm{chem}}^*(X',t)$, including spin and all electron/proton
coordinates, determines the state up to its physically irrelevant global phase. Its diagonal
$\Gamma_{epp}^{(3)}(X;X,t)$ is only a joint position probability; its contractions and the one-body densities lose
correlation information. If the cavity photon is itself part of the quantum state, the matter-only three-particle
kernel is insufficient to recover matter–photon entanglement; the full matter-plus-photon density operator is
needed. This distinction follows the repository's RDM contract: the diagonal of the full three-particle density is
the joint probability, while lower RDMs are contractions ([`HANDOFF.md`](#part-10-architecture-and-earlier-checkpoints)).

Consequently, do not add “the IAS contribution of rung $k$” to the “IAS contribution of rung $k+1$” as if the
surface were a linear observable. Each rung changes the Hamiltonian/model and thus the solved state; form the chosen
density from that rung's full state, recompute its IAS, and report differences such as
$\Delta S_k=S[\rho_k]-S[\rho_{\mathrm{BO}}]$ with topology and convergence diagnostics. The current public
`qtaim_h2p_lchem_result` struct exposes selected energies, response properties, populations, and BCP descriptors,
not $\Psi_{\mathrm{chem}}(t)$, an RDM kernel, or an IAS mesh ([`include/QTAIM.h`](include/QTAIM.h#L804)). The current
non-BO handoff also states that general multicomponent $\Gamma$-basin topology is not yet implemented
([`HANDOFF.md`](#part-10-architecture-and-earlier-checkpoints)). Treat full-state time propagation,
particle-resolved RDM construction, and the declared density-to-IAS map as implementation requirements, not as
capabilities already supplied by the summit model.

### Candidate fixed-$R$ BO boundary identities and limits

There is a useful exact two-state identity to derive and review independently. Use the current body-frame convention
with nuclei at $z=0$ and $z=R$, so the symmetry plane is $z=R/2$. For real, normalized field-free BO eigenfunctions
$\psi_g$ (even) and $\psi_u$ (odd) at the same fixed $R$, choose phases so $\psi_g>0$ and
$\partial_z\psi_u>0$ on that plane, and define $s_{gu}=\int_{z>R/2}\psi_g\psi_u\,d^3r$. Green's identity over
$z>R/2$ gives

$$
\Delta E_{ug}(R)s_{gu}(R)=\frac{\hbar^2}{2m_e}\int_{z=R/2}\psi_g\,\partial_z\psi_u\,dS.
$$

Because $\sigma_{zz}^{(u)}=-\hbar^2|\partial_z\psi_u|^2/(2m_e)$ on the odd state's nodal plane, this can be
rewritten as a boundary integral involving $\sqrt{\rho_g[-\sigma_{zz}^{(u)}]}$. It is a spectral-gap identity
within this stationary, symmetric, clamped-geometry pair. The boundary integrand depends on both states and the
half-space transition overlap; it is not a ground-state-only topological law. Confirm the stress convention, normal
orientation, normalization, signs, and asymptotic limit in an independent derivation before using the formula in a
public page.

For the fixed-$R$ two-state superposition $\Psi=c_g(t)\psi_g+c_u(t)\psi_u$ driven by the electronic interaction
$+eF(t)z$, the plane current and upper-state population rate obey

$$
\mathcal J_S=\int_{z=R/2}J_z\,dS=\frac{2\Delta E_{ug}s_{gu}}{\hbar}\,\mathrm{Im}(c_g^*c_u),
\qquad
\dot P_u=-\frac{eFz_{gu}}{\Delta E_{ug}s_{gu}}\mathcal J_S,
$$

with the displayed signs for the stated phase and axis conventions. This makes a local feedback law worth testing in
the two-state toy model. It does not make that law globally optimal or nonionizing: a pulse objective, amplitude and
fluence bounds, omitted electronic channels, ionization, and nuclear propagation must be included for those claims.
At moving $R$, the state is a nuclear wavepacket on coupled surfaces, so the fixed-$R$ identities alone do not
specify an optimal pulse.

Keep four other claims out of a writeup until separately established: (1) the integrated IAS traction accounts for
100% of a force difference; (2) a detector's fragment asymmetry equals an instantaneous QTAIM basin population;
(3) the IAS becomes an impenetrable surface as fragments separate; and (4) a finite-field BCP/IAS annihilation occurs
at a universal localization threshold. QTAIM zero flux constrains $\nabla\rho\cdot\mathbf n$, not the probability
current; a moving basin has both current and boundary-sweep terms. A published H₂⁺ pump–probe experiment observes
CEP-dependent proton-emission asymmetry and infers electron localization with dynamical simulations, which is a
useful reaction observable but not a direct measurement of QTAIM basin charge ([Kling et al., Nat. Commun. 8,
15849 (2017)](https://doi.org/10.1038/ncomms15849)). Claims about stress-eigenvector “cardioids” or direct diffraction
readout of stress have no established evidence in the reviewed sources and should be omitted.

### HD⁺ tests whether the surface mechanics generalizes beyond a symmetry plane

The same QTAIM zero-flux condition applies to a curved IAS: use the pointwise normal $\mathbf n(\mathbf r)$ and
integrate $\boldsymbol\sigma(\mathbf r)\mathbf n(\mathbf r)$ over the actual surface. For a field-dressed BO state,
include the external-field volume force in the subsystem balance. For finite-mass HD⁺, the conditional electron
factor from the full electron–nuclear state generally obeys an equation containing an electron–nuclear coupling
operator generated by nuclear kinetic energy. Derive and include its source terms in the local stress/virial balance;
until then, report the electronic traction as a conditional diagnostic, not as the total interatomic force. This is
the exact-factorization structure used for coupled electron–nuclear dynamics (Abedi, Maitra, and Gross,
[Phys. Rev. Lett. 105, 123002 (2010)](https://doi.org/10.1103/PhysRevLett.105.123002)); the isotope dependence of
these couplings has been studied for hydrogen molecular ions ([Curchod et al., PCCP 19, 227 (2017)](https://doi.org/10.1039/C6CP08539C)).

Under cylindrical symmetry, an HD⁺ surface can be represented by its meridional profile and rotated about the
molecular axis, but an axis-only density cut cannot determine that profile. A transverse field can break axial
symmetry and require a full 3D IAS calculation.

For the two-center QTAIM comparison, define the density in a molecule-fixed frame, preferably as the fixed-$R$
conditional density $\rho_e(\mathbf r\mid\mathbf R)$ from the electron–nuclear state. A $J=0$ laboratory-frame
orientational average is rotationally invariant and no longer retains a distinguished internuclear axis for the same
two-center basin analysis. Also, the IAS's intersection with the internuclear axis determines only one point on the
surface: a shifted intersection does not by itself demonstrate curvature. Establish curvature by tracing the
zero-flux locus in the full meridional density $\rho_e(\varpi,z\mid R)$ and checking the residual away from the axis.

The comparison separates the sources of asymmetry: field-free clamped-nucleus H₂⁺ has a planar IAS by inversion
symmetry; finite-mass field-free HD⁺ has no exchange symmetry enforcing that plane, so its conditional IAS may be
displaced and curved; and a longitudinal field can produce an asymmetric IAS for H₂⁺ as well. Treat curvature as a
testable prediction, not an assumption: verify it from the full density, since the axial intercept alone cannot decide
it. Compare HD⁺ field response with its own zero-field baseline, and compare its mass-driven surface shape with the
field-driven H₂⁺ surface. The zero-flux equation itself does not change, but the surface geometry, local normals, and
mechanical integrals do. If the nuclear wavefunction is quantum mechanical, state whether the topology is for a
molecule-fixed fixed-$R$ conditional $\rho_{e\mid\mathbf R}$, a body-frame average, or a later all-particle
$\Gamma_{\mathrm{MC}}$; these densities do not define the same basins.

This follows Bader's geometry-independent subsystem mechanics ([J. Chem. Phys. 73, 2871 (1980)](https://doi.org/10.1063/1.440457)). For the control distinction, see the quantum-control PMP tutorial by Boscain, Sigalotti, and Sugny ([PRX Quantum 2, 030203 (2021)](https://doi.org/10.1103/PRXQuantum.2.030203)) and the quantum-feedback HJB derivation by Gough, Belavkin, and Smolyanov ([J. Opt. B 7, S237 (2005)](https://doi.org/10.1088/1464-4266/7/10/006)).

### What an IAS adds, and what it cannot add

The information-loss concern is correct. The map from a state to a chosen scalar density, then to its gradient-flow
topology and IAS, is many-to-one. An IAS is not a reconstruction of the state and is not an independent observable.
For example, at one instant let a normalized state be transformed as

$$\Psi'(X)=e^{if(X)}\Psi(X),$$

where $f$ is smooth and supported strictly inside one basin, away from the IAS. Then $|\Psi'|^2=|\Psi|^2$ everywhere:
the density topology, basin partition, IAS geometry, and every density-only quantity on that surface are identical.
Yet the local phase gradient changes the probability current and kinetic energy. This is a direct counterexample to
recovering full dynamics from the IAS. It need not be a stationary eigenstate of the original Hamiltonian; the point
is the non-injectivity of the instantaneous state-to-IAS map.

There is a restricted ground-state qualification: for a fixed nondegenerate electronic ground-state problem, the
full exact density determines the external potential up to a constant, and hence the ground state in principle
(Hohenberg and Kohn, [Phys. Rev. 136, B864 (1964)](https://doi.org/10.1103/PhysRev.136.B864)). That theorem concerns
the full density, not its IAS. For time-dependent systems, the Runge–Gross mapping uses the density history together
with a fixed initial state and regularity assumptions; an instantaneous density or IAS alone does not determine the
current or state (Runge and Gross, [Phys. Rev. Lett. 52, 997 (1984)](https://doi.org/10.1103/PhysRevLett.52.997)).

The IAS has a narrower, concrete value: it is the boundary of a density-defined open subsystem. Its geometry makes
basin populations, multipoles, volumes, kinetic-energy partitions, L(Ω), and virial energy partitions reproducible
and comparable. The zero-flux condition is $\nabla\rho\cdot\mathbf n=0$; it does not imply zero probability-current
flux. For a moving basin, population change includes both particle current relative to the surface and the sweep of
the moving boundary. A surface stress integral may expose where mechanical exchange is localized, but its usefulness
depends on the stress definition, a correct force balance, and numerical convergence.

For H₂⁺ dissociation, treat IAS quantities as derived diagnostics unless they pass an explicit test: derive a balance
law with a distinct boundary term, or demonstrate stable, out-of-sample predictive value for a specified dissociation
outcome relative to ordinary low-dimensional molecular descriptors and control parameters. This would provide a
useful reduction or spatial explanation, not information beyond the full state. The clamped symmetric H₂⁺ midplane is
fixed by symmetry, so its location alone cannot explain dissociation. Basin-resolved charge, current relative to the
moving boundary, stress traction, or topology changes could still provide a useful spatial account, but must be
computed and validated.
Do not say that a detector directly measures an IAS quantity; fragment counts are observables from which models may
infer localization, while QTAIM basins are computed from a chosen density. This framing follows the role of
zero-flux basins in QTAIM subsystem mechanics (Bader, [J. Chem. Phys. 73, 2871 (1980)](https://doi.org/10.1063/1.440457)).

#### Controlled two-electron test: neutral H₂ and HeH⁺ at singlet full CI

Use clamped-nuclei, nonrelativistic singlet full configuration interaction for both systems. Each has two electrons,
so this controls electron count and spin while contrasting inversion symmetry in H₂ with heteronuclear polarization
and a curved IAS in HeH⁺. Full CI is exact only within its selected one-electron basis; require basis convergence
for energies, densities, BCP/IAS geometry, basin integrals, and stress derivatives before calling the comparison
numerically converged.

The source tree already contains a pure-ETO H₂ FCI scan, 131 geometries over 0.60–7.00 bohr, and a HeH⁺ FCI scan,
86 geometries over 0.80–5.00 bohr:

- RFwB tools/research/h2_bo_eto.py: FCI correlation and basin pair probabilities through homolytic H₂ dissociation.
- RFwB tools/research/hehp_bo_eto.py: FCI charge-polarized HeH⁺, its curved IAS, and surface correction across the
  compressed-to-bonded region and toward He + H⁺.
- RFwB tools/research/iqa_lchem.py: a separate PySCF FCI route with static-field support and 1-/2-RDM outputs.

These implementations use different basis constructions and should not be treated as one controlled data set until
their basis errors are compared. The generated JSON/scene artifacts were not present in the current RFwB build tree
when this handoff was updated; regenerate or locate the committed-provenance outputs before quoting numerical values.

Treat H₂ as the symmetry control: inversion fixes the midplane IAS and equal basin populations, so surface position
cannot explain its FCI correlation-driven change from a bonded state to separated H atoms. Use the 2-RDM basin pair
probabilities and delocalization alongside surface and volume terms to ask what the IAS partition makes easier to
interpret. Treat HeH⁺ as the asymmetry case: compare the curved-surface population, normal traction, and exact
subsystem energy terms with the BO force $-dE/dR$, tracking any topology change rather than presuming one. In both
systems, the IAS must be recomputed from the FCI density at each geometry.

This is a stronger first check than using HeH²⁺ as a ground-state bond example. The HeH²⁺ $1s\sigma$ ground-state
curve is repulsive; its bound $2p\sigma$ vibrational state is excited and decays to the repulsive state (Ben-Itzhak
et al., [Phys. Rev. A 49, 1774 (1994)](https://doi.org/10.1103/PhysRevA.49.1774)). Keep HeH²⁺ for a later
excited-state/topology study with its lifetime and decay channel modeled explicitly.

The eventual reaction-level test should propagate a stated nuclear wavepacket on converged electronic BO surfaces,
with the field coupling and dissociation observable defined independently. Compare an IAS-based reduced account
(for example, basin charge transfer or integrated traction) against ordinary low-dimensional global descriptors.
Call the IAS useful if it provides a derived balance law or a robust compact predictor; do not describe it as
independent information beyond the full FCI state.

### Existing research prototypes and release gates

RFwB already has the relevant prototypes: `tools/research/rscan_h2p.py` scans the BO H₂⁺ density and basin properties
over $R$ and a small set of axial fields; `tools/research/ias_h2p.py` traces the curved meridional IAS and checks
its stress-traction force integral against the basin-volume Ehrenfest force; `tools/research/field_h2p.py` computes
the fixed-$R$ field response. Audit these results before writing a duplicate calculation. The archived
`build/papers/rscan-h2p-2026-11-30/h2p_rscan.json` has 54 records (18 $R$ values × 3 fields) and reaches only 10
bohr. A fresh Gaussian-basis run at RFwB commit `6af3420`, saved as
`build/papers/rscan-h2p-dissociation-audit-2026-12-03/h2p_rscan.json`, covers all 57 requested grid points (19 $R$
values from 1 to 12 bohr × 3 axial fields). It has complete basin-property payloads for 37 points; 14 report a
topology-coverage failure, and 6 stop during basin analysis/integration. Thus the missing grid endpoint is resolved,
but the dissociation scan is not yet topology-complete. A diagnostic recomputation of all 14 rejected points found
one or more extra axial $(3,-3)$ points outside the nuclear interval in every case, at $\rho=1.14\times10^{-10}$
to $1.67\times10^{-9}$ au, just above the configured $10^{-10}$ au topology floor. Each case still has a bond point
between the nuclei, with $\rho_{\mathrm{BCP}}$ from $2.02\times10^{-7}$ to $2.38\times10^{-2}$ au; the basin
preparation fails first on an adjacent nuclear/tail-attractor pair. This strongly implicates the known diffuse-Gaussian
tail extrema, rather than loss of the molecular bond point. Test basis/floor sensitivity while keeping the raw results.
Do not interpret these as physical topology changes, nor raise the floor without a reported charge-error bound.
As a basis-sensitivity check, the stored optimized Slater exponents from the earlier STO scan were evaluated with the
current axial-census code at these same 14 $(R,F)$ points. All 14 had exactly two nuclear attractors, no off-molecule
tail attractor, and an intervening BCP; the BCP locations/densities agree closely with the Gaussian results. The
archived full STO scan at RFwB commit `6c7dda9` contains all 57 rows, zero topology-coverage failures, and 50 full
basin-property payloads; its 7 remaining rows fail angular quadrature at larger $R$. This supports a Gaussian-tail
artifact diagnosis for the topology misses, while leaving high-$R$ basin integration unresolved.
The 6 remaining incomplete rows (R=7 bohr at F=0 and 0.001; R=8 bohr at F=0 and 0.001; R=10 and 12 bohr at
F=0) fail in `rfwb_integrate_volume_axial` with status 7, reported as iterative-solver/adaptive-integrator
nonconvergence. Keep the affected volume-derived properties missing until that integration is made reliable.

The finite-basis real-field eigenvectors from `field_h2p.py` are useful for weak-field density response, but they do
not provide Stark-resonance ionization widths. They cannot establish the selected static barrier-suppression threshold
by themselves. `ias_h2p.py` demonstrates the general curved-surface traction calculation at its sampled geometry;
the next review should extend the force/topology comparison across $R$, then to finite-mass HD⁺ and transverse-field
surfaces. Keep the research prototype separate from the production C17/WL/WL+C contract until it is independently
validated.

The production QTAIM package already has `qtaim_ias_gauss_maxwell_zero_ode` in C17, native-WL
`qtaimIASGaussMaxwellZeroODE`, and WL+C `qtaimCIASGaussMaxwellZeroODE` wrappers. They solve bounded 2D zero-flux
IAS patches and report area/zero-flux diagnostics. Reuse this surface representation; the missing production capability
for the proposed mechanics comparison is electronic quantum-stress traction and virial integrated over the actual
curved IAS, with its local normal and quadrature exposed consistently in all three stacks. The existing `G` stress
routine is Maxwell stress, not the electronic Bader stress, so keep those tensors separate.

### Publication-level target: a causal QTAIM account of full-`L_chem` dissociation

The central question is not whether finite nuclear mass changes a basin. Multi-component QTAIM already extends
real-space basin analysis to quantum nuclei, and published non-BO studies report isotope-dependent topological and
atomic-property changes. Nor is full three-particle H$_2^+$ laser dynamics alone new: a full-dimensional
three-particle time-dependent Schrödinger calculation with a time-dependent surface-flux method has been published.
The candidate contribution is the missing connection between a specified full electron–nuclear `L_chem` state,
time-dependent QTAIM subsystem balances, and charge-resolved dissociation outcomes. Treat this as a candidate gap,
not a novelty claim, until the literature review is complete. Relevant primary sources include Goli and Shahbazian's
[non-BO MC-QTAIM isotope study](https://doi.org/10.1016/j.comptc.2014.07.019), their [MC-QTAIM framework
preprint](https://arxiv.org/abs/2109.15008), and Zhu's [full-dimensional H$_2^+$ dissociative-ionization
calculation](https://doi.org/10.1103/PhysRevA.102.053109).

The working hypothesis is that, for a stated initial state and controlled mass/field changes, the time-integrated
electron transfer across a moving QTAIM IAS will provide a converged subsystem account of the asymptotic fragment
charge branch. It must be tested; neither a curved IAS nor a stress sign by itself establishes that claim. For the
electron marginal density $\rho_e(\mathbf r,t)$, define the time-dependent IAS from that density and its basin
assignment. Continuity gives the exact moving-boundary identity

$$
\frac{dN_A}{dt}=-\int_{\partial\Omega_A(t)}
\left(\mathbf j_e-\rho_e\mathbf v_S\right)\cdot\mathbf n_A\,dS,
$$

where $\mathbf n_A$ is outward from basin $A$ and $\mathbf v_S$ is the IAS velocity. This is an accounting law,
not a claim that the IAS physically causes dissociation. A causal interpretation needs controlled interventions in
the Hamiltonian (at minimum isotope mass and applied field), an independently computed asymptotic nuclear/fragment
channel probability, and a predictive relation that holds for withheld field and isotope cases. Track ionization as
a separate channel. A detector measures fragment outcomes, not an IAS; the QTAIM quantities are calculated from the
state selected by the model.

For the one-electron HD$^+$ test, calculate the asymptotic channel probabilities
$P_{\mathrm{H^0+D^+}}$, $P_{\mathrm{H^++D^0}}$, and $P_{\mathrm{ion}}$ by channel projection or converged outgoing
flux, independently of the QTAIM integration. In the nonionizing, well-separated limit, the nuclear-marginal
electron population of the H basin is expected to approach $P_{\mathrm{H^0+D^+}}$ (and that of D to approach
$P_{\mathrm{H^++D^0}}$), up to quantified residual overlap and any excited neutral channels. This gives a sharp
closure test: compare the independently obtained branch probability with the initial basin population plus the
time integral of the relative-current boundary term. For field-free H$_2^+$ from a symmetric initial state, equal
branching is a symmetry control; HD$^+$ and controlled fields supply the symmetry-breaking interventions. The
asymptotic mapping is a testable limit, not an assumption to impose at finite separation.

Because the project climbs cumulatively from $\mathcal L_{\mathrm{BO}}$ to $\mathcal L_{\mathrm{chem}}$, solve the state
and recompute its QTAIM partition at every rung; do not add surface changes as though topology were a linear operator.
For a chosen scalar or field-derived outcome $X$, report both successive-rung changes and non-additive contrasts.
For example,

$$
\Delta_{\mathrm{isotope}\times F}X=
[X(\mathrm{HD^+},F)-X(\mathrm{HD^+},0)]-
[X(\mathrm{H_2^+},F)-X(\mathrm{H_2^+},0)]
$$

tests whether the field response differs between the isotopologues. This contrast includes mass, exchange-symmetry,
and heteronuclear effects; it is not a pure mass effect. If separating those mechanisms is needed, add a clearly
labeled equal-charge, distinguishable-nucleus control and an exchange-symmetry control rather than attributing the
whole contrast to mass alone.

Use finite-mass H$_2^+$ and HD$^+$ as the primary dynamical pair. The neutral H$_2$/HeH$^+$ singlet FCI calculation
above remains a useful clamped-BO control: H$_2$ tests the symmetry-pinned planar IAS, while HeH$^+$ tests a polar
curved IAS. It cannot carry the full-`L_chem` headline. For the primary pair, specify whether the QTAIM field is the
nuclear-marginal electron density, a body-fixed conditional electron density at fixed nuclear configuration, or
the declared multicomponent $\Gamma_{\mathrm{MC}}$; compute and report these as distinct analyses if more than one is retained.
Do not infer a physical-space IAS directly from the diagonal of the full three-particle density without stating the
coordinate space, measure, metric, and basin rule.

“Full `L_chem`” must name the terms actually present in the propagated Hamiltonian and state. The current H$_2^+$
summit model is not that calculation: it is a fixed-nucleus finite variational model, and its reported radiative
contact term omits recoil and higher radiative orders. The current public interface also does not expose a
time-dependent full state, particle-resolved three-RDMs, or a moving IAS mesh. Build the claim rung by rung, state
which terms are active, and do not label a truncated model “full.” Any new C17 implementation must remain
thread-safe and reentrant: state is call/context-owned, there is no mutable global state, parallel OpenMP kernels do
independent work, and reductions preserve a fixed accumulation order. Mirror validated mathematics in native WL and
WL+C before presenting the capability as part of QTAIM.

**Research-code status, 2026-12-03:** the RFwB prototype `tools/research/driven_h2p.py` contains a finite-basis,
clamped-nuclei H$_2^+$ TDSE, complex state evolution, instantaneous QTAIM IAS/current/surface-velocity evaluation,
and continuity/Reynolds closure gates. The companion `tools/research/h2p_mori_kernel.py` now computes one exploratory
fixed-reference $R=2$ basin-population Mori kernel and reconstructs its equilibrium $q$ autocorrelation. Its
handoff is `/home/ecbrown/src/rfwb-open-atom-mori/docs/status/handoff-2026-12-03-open-atom-mori.md`. The
direct-spectral/Volterra reconstruction residual is $1.93\times10^{-5}$, but the surface-current versus $i[H,q]$
operator residual is still $0.170$ in the Kubo–Mori-weighted norm ($0.818$ unweighted; $8.5\times10^{-6}$ in the
g/u block). The lowest g/u pair contributes $93.35\%$ of q covariance but only $23.07\%$ of the commutator-force
norm squared. A 48-state spectral cutoff recovers $99.888\%$ of q covariance and gives a q-correlation RMS difference
of $8.63\times10^{-4}$, while its kernel remains $35.4\%$ RMS from the full 63-state kernel. This is a spectral
cutoff result in one basis, not basis convergence; it shows that q-correlation agreement alone does not establish
kernel convergence. These diagnostics do not establish a validated boundary-current interpretation.

The scalar kernel is for the equilibrium basin-population autocorrelation and does not by itself predict response to a
longitudinal electric field, which couples to the total dipole. A direct finite-basis $q$–dipole retarded
cross-susceptibility has been computed and checked against full retained-space CF4 propagation for two weak Gaussian
pulses. The relative RMS discrepancies are about $9.3\times10^{-7}$ at both tested field amplitudes, and the direct
response amplitude halves with the field. A joint Mori projection on $(q,\delta\mu_z)$ reconstructs its equilibrium
q–dipole response to $1.55\times10^{-5}$ relative RMS; the matrix correlation reconstruction error is
$1.48\times10^{-5}$ relative to the covariance norm. A 48-state cutoff retains $99.9835\%$ of the joint
covariance and gives a $6.72\times10^{-4}$ relative RMS difference in direct response, yet its kernel differs by
$49.4\%$ RMS from the 63-state kernel; the two-state joint covariance is rank-deficient. These same-basis active-space
checks do not establish basis convergence or validate the QTAIM boundary-current interpretation. Next resolve the
finite-basis current/commutator residual and its basis dependence, then broaden the vector-kernel cutoff study.
Derive the state-dependent moving-projector terms before adding nuclear dynamics. The production C17/WL/WL+C
capability remains a later, validated transfer.

For a publication-level result, require all of the following:

1. Independently derived moving-IAS kinematics and particle-current balance, including the surface-sweep term.
2. Converged three-body dynamics and QTAIM surface/basin integrals, with population and probability-current closure
   reported raw.
3. Separate asymptotic charge-resolved dissociation and ionization probabilities.
4. Isotope and field interventions, plus held-out cases showing whether the QTAIM boundary term adds predictive or
   mechanistic value beyond total energy, dipole, and nuclear-channel flux.
5. Term-by-term `L_chem` accounting with no topology or stress relation assumed in advance.

Use QTAIM as the atom partition in the central claim. Other descriptors may serve as prediction baselines; do not
make blanket negative claims about other partitioning methods without an explicit comparison and criterion.
After the mathematics and data pass independent review, prepare paired site explanations with a shared headline:
one in dyadic notation and one in $G_{4,4,0}$, including the explicit map between their objects. Keep the numerical
capability in the portable C17/native-WL/WL+C stack.

---

## Part 5: H2+ and HD+ finite-mass response

**H₂⁺ / HD⁺ finite-mass response handoff**

*Merged from `MASS_RESPONSE_HANDOFF.md` on 2026-12-11. The section "Tagged H transferability refinement" was added in this checkout and is on no branch.*

Date: 2026-12-03
Status: fixed-R electron-density study is computed; independent mathematics/data/citation review passed; production site build succeeded (56 pages, zero problems); the writeup and figure were verified live with HTTP 200 on both configured mirrors. The next science rung is the H₂⁺ dissociation baseline, followed by field-dressed states and multicomponent Γ/RDM implementation.

- Custom-domain mirror: https://ericcbrown.com/QTAIM/hdp-mass-ramp/
- GitHub Pages mirror: https://ecbrown.github.io/QTAIM/hdp-mass-ramp/

### Question and result

At the same clamped geometry, H₂⁺ and HD⁺ have the same electronic Coulomb operator because both nuclei have charge +1. At finite mass, the nuclear kinetic operator carries the isotope masses. The systems therefore acquire different non-BO states even though no new electron-interaction term has been appended to the clamped-nucleus electronic Hamiltonian.

The RFwB study at fixed internuclear separation R = 2 bohr conditions the J = 0 full three-body state on that R and normalizes the body-frame electron density over the electron coordinate. It scales each physical nuclear mass as M_A(λ) = M_A/λ, with λ = 0 the shared clamped BO reference and λ = 1 the CODATA 2018 H/D masses. H₂⁺ is the identical-proton inversion-symmetry control. H and D are distinguishable; for HD⁺, midpoint inversion swaps unequal masses and does not preserve the finite-mass kinetic operator. This is not a vibrationally averaged density or a laboratory-frame rotational average.

With H at z = −1 bohr and D at z = +1 bohr, the physical-mass endpoint gives:

- HD⁺: N_D − N_H = +6.814425650 × 10⁻⁴ e.
- BCP / IAS axis shift: z = −4.131127374 × 10⁻⁴ bohr, toward H and expanding the D side.
- Reference-plane density contribution: +2.969483375 × 10⁻⁴ e.
- Moving-IAS contribution: +3.846830172 × 10⁻⁴ e.
- Direct-minus-split residual: −1.888 × 10⁻⁷ e; raw population closure: −1.990 × 10⁻⁶ e.
- H₂⁺ stays symmetric to roundoff, with |N_right − N_left| ≤ 1.12 × 10⁻¹⁶ e and z_BCP = 0.

The separate fixed-R, frozen-orbital DBOC control changes energy but leaves ρ, populations, BCP, and IAS unchanged. Do not add the DBOC scalar a second time to the full three-body state.

### Tagged H transferability refinement

For H₂⁺ → HD⁺, retain the left H nucleus and replace only its neighbor. The fixed-R
tagged electron population changes from exactly one half by reflection symmetry to
0.49965912799 in the refined calculation. The new IAS trace reaches 20 bohr. The
direct left and right integrals close to about 5 × 10⁻¹⁶ e, and the signed swept
region agrees between cylindrical and prolate integration. The baseline results above
used an IAS held flat beyond transverse radius 3.6 bohr and a different quadrature.
These checks measure convergence of the conditional perimetric states. An interval
bound on the continuum eigenfunction remains open.

The [manual derivation](manual/transferability.adoc#sec-minimum-particle-counts) gives
the exact exchange symmetry and the first three Taylor contributions for the specified
inverse-mass path. The [local research archive](build/transferability-ion-exact/)
holds the state vectors, scripts, normalization and closure checks, surface samples,
and coupled-perturbed coefficients.

### Scope limits

- The plotted topology is for the fixed-R conditional electron density ρ_{e|R}. It is not the MC-QTAIM Γ field and it is not the full electron one-particle marginal.
- For HD⁺, the planned nonrelativistic multicomponent field is Γ_MC(r) = ρ_e^(1)(r) + (m_e/M_H)ρ_H^(1)(r) + (m_e/M_D)ρ_D^(1)(r), with all one-particle marginals in a common frame. For H₂⁺, both identical-proton marginals contribute, with nuclear-spin / exchange sectors explicit.
- The H₂⁺ electron–proton–proton 3-RDM Γ_epp^(3) and HD⁺ electron–hydrogen–deuteron 3-RDM Γ_eHD^(3) must support validated contractions and separate results for 3D Γ-basin topology and joint internal-coordinate 3-RDM topology.
- Raw volume-integrated L(Ω) is not interpreted. Electron–nuclear cusps prevent the current generic Hessian quadrature from agreeing with the independent IAS surface-flux residual. A cusp-aware integration is required before claiming an L_BO + L_mass result.
- The C17 summit API already accepts weak axial and transverse field parameters, but its perturbative model is not a replacement for a general field-dressed state solution. The chosen first field protocol is a fixed molecular body frame, comparing longitudinal and transverse fields with the same field-free state.

### Numerical audit and artifacts

The workflow uses 11 nonzero λ samples and compares the solver-selected basis with +4 radial and +2 angular functions at every sample for both isotopologues. The run uses 22 worker processes with BLAS/OpenMP at one thread per worker. The generated mass-ramp JSON carries source hashes; the small website assets include the cumulative plots, density map, IAS traces, basis-difference plot, and CSV tables.

Research source and generated full data are in the RFwB worktree `work/hdp-mass-ramp`:

- `tools/research/hdp_mass_ramp_r2.py`
- `docs/status/hdp-mass-ramp-r2-handoff.md`
- `build/papers/hdp-mass-ramp-r2/` (ignored generated output)

The QTAIM site draft is `site/articles/hdp-mass-ramp.html`; its review record is `reviews/hdp-mass-ramp.md`. It presents the same physical result once in Cartesian dyadic form and once in Geometric Algebra G. The article and its data figures publish through both configured QTAIM mirrors after the independent review gate passes.

### Next implementation sequence

1. Validate and publish the fixed-R ρ result while keeping the L(Ω) limitation visible.
2. Add a particle-resolved one-body density-jet contract and mass-weighted Γ construction to C17, native Wolfram Language, and the WL+C bridge.
3. Expose full H₂⁺ epp and HD⁺ eHD 3-RDM contractions, topology, exchange / spin-sector metadata, and independent normalization checks.
4. Build the fixed-axis longitudinal/transverse field-dressed states and recompute QTAIM critical points, basins, surfaces, populations, and L only after the L integrator is validated.

---

## Part 6: Multicomponent QTAIM and RDMs

**Multicomponent QTAIM and RDM implementation handoff**

*Merged from `MULTICOMPONENT_HANDOFF.md` on 2026-12-11, with small uncommitted edits. Branch `dev-1.11.0` adds sections on the evolving natural atom and natural interatomic surface that are not in this copy.*

This note defines the scientific and software boundary for adding quantum nuclei and particle-resolved reduced density matrices (RDMs) to QTAIM. Read it with `AGENTS.md`, `CONVENTIONS.md`, and `HANDOFF.md` before changing the public API, the native Wolfram reference, or the Wolfram-to-C bridge.

### Current status

- The production `qtaim_wfn` topology, critical-point, and basin routines operate on the electronic one-particle density. The C API has an electronic active-space 2-RDM path; it does not have proton/electron mixed RDMs, a three-particle RDM, or a general MC-QTAIM Gamma-basin pipeline.
- `qtaim_dirac_polar_mth` returns the electron-sector density `Gamma_e = J_e^0 = psi† psi >= 0`. It may vanish at nodes. It is not a mass-weighted electron-plus-nuclear density.
- The optional `qtaim_sector_plugin.eval_osmotic_ga44` callback is provider-defined and is not connected to QTAIM critical-point or basin analysis. Compton/Erf helpers and horizon metadata are likewise not an active basin path.
- The separate `rfwb` research solver stores the full three-body variational coefficients and exposes the midpoint electron marginal and a center-of-mass mass-weighted Gamma. Its current accelerated API returns Gamma component **values** for `order == -1`, and total Gamma jets for orders 0–2. It does not expose species-resolved derivative jets or pair-/three-body RDM factors for QTAIM.

### Keep these mathematical objects distinct

For a nonrelativistic multicomponent state in a common body-frame coordinate, define the species number-density marginals `rho_s^(1)(r)` and

```text
Gamma_MC(r) = sum_s (m_e / m_s) rho_s^(1)(r) >= 0.
```

This is the scalar field whose three-dimensional zero-flux basins define the MC-QTAIM partition. The mass factors are part of this field definition. `Gamma_MC` is nonnegative; it is not guaranteed strictly positive. The electron density `rho_e(r)` and `Gamma_MC(r)` are distinct fields at finite masses and must be labeled by state, frame, and normalization.

For the full non-Born–Oppenheimer three-particle states, distinguish the two RDM hierarchies:

- **H2+ (`e,p,p`):** `gamma_e^(1)` and `gamma_p^(1)` have traces 1 and 2; `Gamma_ep^(2)` is the electron–proton pair RDM and `Gamma_pp^(2)` the ordered proton-pair RDM; `Gamma_epp^(3)` is the full three-particle RDM. In ordered particle-counting normalization, their traces are 2, 2, and 2, respectively, for `Gamma_ep^(2)`, `Gamma_pp^(2)`, and `Gamma_epp^(3)`. The normalized joint probability `|Psi(r_e,r_p1,r_p2)|^2` instead integrates to 1. The proton coordinates obey the spatial exchange condition selected jointly with nuclear spin and rotation.
- **HD+ (`e,H,D`):** `gamma_e^(1)`, `gamma_H^(1)`, and `gamma_D^(1)` have trace 1; `Gamma_eH^(2)`, `Gamma_eD^(2)`, and `Gamma_HD^(2)` are pair RDMs; `Gamma_eHD^(3)` is the full mixed-species three-body RDM. Each mixed-species RDM has trace 1 in particle-counting normalization here. H and D are distinguishable; there is no H–D exchange constraint.
- **Neutral H2 isotopologues (`e,e,X,Y`; `X,Y` in H, D, T):** the Wave 4 series is H2, HD, D2, HT, DT, and T2, with two electrons and both nuclei quantum. Keep `Gamma_ee^(2)`, the electron–nucleus pair blocks (`Gamma_eH^(2)`, `Gamma_eD^(2)`, or `Gamma_eT^(2)`), and the nuclear pair block distinct. The all-particle species-resolved four-body RDM may be denoted `Gamma_eeXY^(4)`; it is not a conventional electronic 4-RDM, since there are only two electrons. The normalized joint probability `|Psi(r_e1,r_e2,R_X,R_Y)|^2` integrates to 1; its equal-time Cartesian domain has 12 spatial dimensions, and a common-time field has 13 dimensions. For H2, D2, and T2, nuclear exchange symmetry is coupled to nuclear spin and rotation; mixed-isotope pairs are distinguishable. The H–H channel has electron–proton and proton–proton RDMs, while the D/T channels retain their corresponding electron–deuteron/triton blocks.

For the three-particle ions, the normalized diagonal of the full 3-RDM is a probability on nine Cartesian particle-position coordinates at a chosen time. Evolution on a common foliation gives nine joint spatial coordinates and one shared time. Contracting a coordinate yields a pair RDM, and further contractions yield the species one-body marginals. `Gamma_MC` depends on the one-body marginals. The pair and three-body RDMs retain correlations.

State the RDM normalization convention in every API and data file. Under particle-counting normalization, one-body traces are `N_s`, same-species two-body traces are `N_s (N_s - 1)`, and mixed-species two-body traces are `N_s N_t`. A unit-normalized joint probability is a different but related convention. For H2+, the proton 1-RDM has trace 2 and an ordered proton–proton 2-RDM has trace 2; an unordered-pair probability can instead be normalized to 1. Never silently compare these conventions.

`Gamma_MC` depends on one-body marginals. Pair and three-body RDMs encode correlations that explain and enrich the result; they are not extra additive terms in `Gamma_MC`. Ordinary QTAIM topology is the topology of a three-dimensional one-body field. Topology of the full joint density is a separate configuration-space problem. For a three-particle scalar state, after center-of-mass and rotational reduction one can use the three interparticle distances as internal coordinates, together with the triangle domain, the correct internal-coordinate measure, boundary conditions, and an explicitly derived critical-point interpretation. H2+ additionally identifies configurations under proton exchange; HD+ does not identify H and D. A low-rank or natural-function “factor” decomposition of a 3-RDM must name its representation and is not a unique physical topology on its own.

The clamped mass-only HD+ model uses fixed nuclear parameters. The fixed-R transferability benchmark instead conditions a full quantum three-body state on the prescribed separation and analyzes its resulting three-dimensional electron density. The full joint calculation retains separation and both nuclear coordinates before any symmetry reduction. It defines its joint surface with an explicit metric, probability measure and exchange convention. Use the [joint transferability formulation](manual/transferability.adoc#sec-joint-transfer-foundation) for the action and moving-boundary comparisons.

For systems with identical particles, label species and exchange sectors explicitly. H2+ contains two identical fermionic protons; spatial exchange symmetry is coupled to nuclear spin and rotation. HD+ contains distinguishable H and D nuclei. In a spin-free, equal-mass Coulomb model, removing the proton-identical-particle label does not change the nodeless symmetric ground-state spatial solution. That is a useful null control. An exchange-odd state is a different state/sector and must include its spin and angular-momentum assumptions; it is not a density term added to the ground state.

### Implementation contract across the three stacks

1. **C17 public API:** add an explicit multicomponent state/field handle and a separate result type. Do not encode `Gamma_MC` as a fictitious electron `qtaim_wfn`, and do not reuse `qtaim_atom_result.N`, `q`, `G`, `K`, or `L` with electron meanings. Expose species labels, masses, particle counts, exchange/statistics metadata, coordinate frame, RDM order/normalization, and per-component values. Keep existing electron APIs stable.
2. **Topology and basin properties:** derive critical points and zero-flux surfaces from `Gamma_MC`; integrate each species' property density over those same basins. Report raw component and total populations, `L_s`, their raw sum, and an independently evaluated Gamma surface-flux residual. Never infer one basin population from closure. Implement a separate joint-configuration topology entry point for the full three-body density; it must report the coordinate chart, measure, exchange constraints, and domain boundaries.
3. **Native Wolfram Language:** implement both topology paths and the same result schema natively, with exact/arbitrary-precision evaluation where practical. Make RDM contractions, traces, permutation symmetry, and the `rho -> Gamma_MC` mass limit inspectable.
4. **WL+C bridge:** bind both topology paths through `ForeignFunctionLoad`; compare C/native-WL results on the same state, coordinate chart, and RDM convention. The bridge must not reinterpret C-only callbacks or hide the field source.
5. **Parallel execution:** parallelize independent point, tensor, and quadrature kernels with OpenMP. Keep component accumulation and reductions in a fixed documented order for serial/threaded reproducibility. Avoid nested parallel regions in the electronic/nuclear solver and QTAIM integrator.

### Validation gates before plots or publication

- RDM traces and all contraction identities hold at the stated normalization.
- Same-species permutation symmetry/antisymmetry and H2+ nuclear-spin/rotational exchange selection are enforced; HD+ uses distinguishable H and D labels.
- Joint-density critical points/topology are invariantly reported with their internal-coordinate chart, measure, exchange quotient, singular/collision boundaries, and convergence checks; do not present grid-cell extrema as certified critical points.
- Component density jets sum to the total Gamma jets in one frame and coordinate convention.
- `integral Gamma_MC = sum_s (m_e/m_s) N_s` and the raw basin-population closure are reported, not forced.
- Each component's basin `L_s` is compared against its own surface flux on the Gamma-defined boundary; the raw total is reported even when numerical cancellation remains.
- The infinite-nuclear-mass / clamped limit recovers the appropriately normalized electron-field analysis; equal-mass labeled and physical exchange-even ground states agree as a null control.
- Basis, quadrature, surface, and thread-count convergence are shown. C/WL parity is a cross-implementation check, not an independent science reference.
- A page review is not marked passed until an independent derivation, numerical provenance audit, and citation audit are recorded.

### Ordered result set

1. Use the fixed-R=2 bohr conditional HD+ finite-mass result as a spatial benchmark. Label the clamped control and the conditional electron density from the three-body state explicitly.
2. For full non-BO `J = 0, v = 0` H2+ and HD+, show the 3D topology of `Gamma_MC`, each particle-resolved one-body contribution, and pair-correlation maps derived by contracting the 3-RDM.
3. Also report the topology of `Gamma_epp^(3)` for H2+ and `Gamma_eHD^(3)` for HD+ in a declared internal-coordinate representation. These are distinct configuration-space results, not extra 3D QTAIM basins. Apply the H2+ proton-exchange condition and the distinguishable H/D coordinates in HD+.
4. Add the equal-mass labeled/exchange-even null control, then any exchange-odd sector only as a separately specified state with valid spin/rotational quantum numbers.
5. **Wave 4:** extend the same isotope-controlled strategy to neutral H2, HD, D2, HT, DT, and T2. Compute the species-resolved pair RDMs and contractions, then the full all-particle four-body joint density and its 12D equal-time topology (13D with one shared time), with a separate 3D marginal QTAIM analysis. Preserve isotope-specific masses, nuclear spin/statistics, and exchange conditions; report normalization and contraction residuals. This is not the conventional electronic 4-RDM. Keep the H4^3+ tetrahedral/Td project in Wave 5.

For a 3-RDM “factor” or low-rank component, report whether it is a contraction, a symmetry/permutation component, or a numerical decomposition (including its basis and normalization). Only the complete state-derived density and its well-defined marginals have a direct physical interpretation; an arbitrary decomposition factor's topology is representation-dependent.

Primary references for the definitions and exchange constraints:

- [Gharabaghi and Shahbazian, “Incorporating nuclear vibrational energies into the ‘atom in molecules’ analysis: An analytical study” (2016)](https://arxiv.org/pdf/1611.04608), especially the MC-QTAIM mass-weighted Gamma and species one-particle densities.
- [Goli and Shahbazian, “The Two-Component Quantum Theory of Atoms in Molecules (TC-QTAIM)” (2013)](https://arxiv.org/abs/1310.5086), on second-order RDMs and particle localization/delocalization.
- [Schiller et al., “Quantum state preparation of homonuclear molecular ions enabled via a cold buffer gas” (Phys. Rev. A 95, 043411 (2017))](https://doi.org/10.1103/PhysRevA.95.043411), on H2+ proton exchange, nuclear spin, and rotational sectors.

---

## Part 7: H2+ dissociation control and the internuclear plane

**H₂⁺ dissociation control and the internuclear plane: handoff**

*Merged from `IAS_CONTROL_HANDOFF.md` on 2026-12-11. The file was untracked and is on no branch. Its opening states its authorship and review status.*

Written by Claude (Claude Code) on 2026-12-03, for Codex or any other agent to resume. Repository `HEAD` was
`20ba34e`. `FIELD_RESPONSE_HANDOFF.md` already had uncommitted changes, which this session did not edit. It was
changed again by other work during this session (modified 13:27 on 2026-12-03) and now has its own sections on pulse
control and on the fixed-`R` boundary identities. Read its current text; where its plan and the next steps below differ,
settle that with the maintainer. Claude did not check its new citations or run results.
Nothing was committed or pushed. This session left this file untracked and added a two-line pointer to it in
`AGENTS.md` (not requested explicitly; revert it if the maintainer prefers).

Read this with [FIELD_RESPONSE_HANDOFF.md](#part-4-field-response), which sets the observables, the release gates and
the requirement to show a topology–reaction link before using an optimizer.

### The maintainer's questions

1. For clamped-nucleus BO H₂⁺, is the optimal non-ionizing pulse that promotes dissociation related to properties of
   the interatomic surface (IAS) as a function of `R`? Is there a topological manifestation, beyond the whole-system
   one, in a simple laboratory experiment? The maintainer pasted a Gemini answer claiming yes, for review.
2. Is there an ideal applied field (Pontryagin and/or HJB, not restricted by known experiments) that maximizes
   dissociation and is also tied to an IAS term?
3. Is the optimal dissociation control determined from the wavefunction the same as, or different from, one determined
   from IAS properties? The maintainer then asked for the numerical test of this to be set up and run.
4. For `ℒ_chem` and H₂⁺: does a time-dependent `Ψ_chem` uniquely determine the IAS? Does the IAS with all `ℒ_chem`
   terms uniquely determine `Ψ_chem`?
5. The same two questions with all particles quantum.

### Short answers given to the maintainer

- **Question 1:** much of the fixed-`R` algebra is right, but no distinctly topological laboratory effect is shown. In
  clamped symmetric H₂⁺ the field-free IAS is the mirror plane, so the results are symmetry-plane and half-space
  results. "Optimal pulse" is undefined without an objective, field constraints and nuclear dynamics.
- **Question 2:** conditionally yes. In the two-state model with moving nuclei the Pontryagin field has an exact
  mirror-plane integral of the state and costate together. It is not a law in `ρ` alone, and the plane is not the IAS of
  the driven density.

The full pasted Gemini answer is in `build/handoff/ias-control-2026-12-03/gemini-answer.md` (ignored by Git, local to
this machine). It is the text under review, not a source.

- **Question 4:** `Ψ_chem(t)` fixes the IAS where one exists (regime, density and frame specified), many-to-one. The
  converse fails at one instant even with all terms; from a time history it holds up to global phase in the fixed-`R`
  two-state model and is open in full space.

- **Question 5:** with `e, p, p` all quantum, `Ψ_chem` alone selects no IAS. A frame, an axis rule and a field must be
  added; with identical protons and an unoriented axis the one-body fields are always mirror-even. The converse is no,
  even for a full time history.

### The second handoff on the same questions

[IAS_OPTIMAL_CONTROL_HANDOFF.md](#part-8-ias-optimal-control-audit) appeared during this session. Claude did not write or
edit it. It records its author as Gemini, in an Antigravity CLI session whose model selector read "Claude Sonnet 5.5",
so do not count it as a review by a different model. Its blindness to this work was not established.

Compared by reading it, without running its script (which uses a different radial method, shooting):

- Its plane identity for the state–costate coherence is the same as the one below. Its `D = −z`, `ε` correspond to a
  different sign convention for the field.
- Its energies at `R = 8`, and its `T_g` at `R` = 3, 6 and 8, agree with this session's output to about four digits.
- Its loser-side threshold populations at `R` = 3, 6 and 8 (0.083, 0.011, 0.0018) agree with
  `(1 − asymmetry)/2` from this session's threshold (0.083, 0.0107, 0.0018).
- It states that a π pulse gives yield near 1; this file treats unit-yield degeneracy as not proven.
- It adds material not covered here: the `κ`-window analysis of the nuclear maximum, a charge-asymmetry objective
  written as time-integrated plane flux, and a field-amplitude scale estimate. Claude did not check those.

The maintainer may want the two files merged. Neither has been reviewed.

### Status of each kind of statement below

- **Computed:** exact prolate-spheroidal solution of clamped H₂⁺ (Legendre and Laguerre bases), at selected `R`.
- **Derived:** algebra from that model. Not independently re-derived and not reviewed.
- **Not computed (Questions 1–2):** nothing for HD⁺ at that stage. Two-state H₂⁺ and HD⁺ tests were run later; see below.
- **Unverified:** no primary source was read for it.

None of this meets the site's review gate. It is one agent's check with its own solver.

Validation of that solver, at `R` = 2, 3, 4.8, 6, 8, 10, 12 and 15 bohr unless stated: the Green identity reproduces
`ΔE` to the seven printed digits; the force balance matches the finite-difference force to better than `1e-9`
hartree/bohr; at `R` = 2, 4.8, 8 and 15 the relative nuclear-cusp residual is below `4e-9` and the threshold agrees
between basis sizes 28 and 40.

### Reproducing the numbers

The scripts are in `build/handoff/ias-control-2026-12-03/` (ignored by Git, so local to this machine):
`h2p_check.py`, `h2p_check2.py` and their `.out` files. They need Python with NumPy only (run with NumPy 2.5.4); each
output was regenerated from these copies. They are research checks in Python: moving them into tracked tests or
examples needs the maintainer's approval (`CONVENTIONS.md`).

- `h2p_check.py`: g and u states, midplane integrals, Green identity, proton force balance, asymptotic ratios,
  nuclear-maximum threshold, and some characteristic `R` values.
- `h2p_check2.py`: nuclear cusp residual, basis sizes 28 and 40, half-space asymmetry at threshold, H/D 1s gap.

### Setup and notation (atomic units)

Protons at `z = ∓R/2`; `S` is the plane `z = 0`; basin B is `z > 0`. `ψ_g` is 1σ_g, `ψ_u` is the first odd σ state
(1σ_u, also written 2pσ_u; Gemini wrote 2σ_u⁺), with `ψ_u > 0` for `z > 0`. `E_g`, `E_u` are electronic energies and
`ΔE = E_u − E_g`. `F(t)` is the applied field along `z`. `s_gu = ∫_B ψ_g ψ_u dV` (tends to 1/2). `z_gu = <ψ_g|z|ψ_u>` (tends to `R/2`). The electron's field
coupling is `+F(t) z`. `T_g`, `T_u` are the integrals of the electronic stress `σ_zz` over `S` (`𝒯` in the replies).
With the normal `n = +z`, `T` is `F_IAS,∥` of `FIELD_RESPONSE_HANDOFF.md`, and it is the electronic stress force on
basin B, whose outward normal is `−z`. Below, `τ` is the final time, and `Φ_B` is the force on proton B.

### Question 1: what holds

Computed or derived, for the field-free fixed-`R` states:

- On `S`: `σ_zz(g) = (1/4) ∂_z²ρ_g` and `σ_zz(u) = −(1/2)|∂_zψ_u|²`. The integrals satisfy `T_g > 0` and `T_u < 0` at
  every sampled `R`. A positive value at the BCP alone would not fix the sign of the integral.
- Force on proton B: `Φ_B = −T + 1/R² + 2 ∫_B ρ f_z dV`, with `f_z = −(z + R/2)/r_A³`. It agrees with `−d(E_state + 1/R)/dR`.
  The last two terms are called "the bracket" below.
- Green identity: `∫_S ψ_g ∂_zψ_u dS = 2 s_gu ΔE`. It is exact, but needs the volume integral `s_gu` and both states.
- Gemini's `ΔE = 11.84 eV` at `R = 2` is confirmed. The H and D reduced-mass 1s gap is 3.700 meV.

### Question 1: what is overstated or wrong

Each item names the Gemini claim being judged.

| R (bohr) | traction share of Φ_B(g) − Φ_B(u) | 2T_g/ΔE | ∫_S ρ_g dS/ΔE | T_g / [(2/e) R e^−R] |
|---|---|---|---|---|
| 2.0 | 70% | 0.061 | 0.737 | 0.066 |
| 3.0 | 78% | 0.240 | 0.914 | 0.229 |
| 4.8 | 82% | 0.491 | 1.208 | 0.465 |
| 8.0 | 87% | 0.751 | 1.313 | 0.754 |
| 15.0 | 93% | 0.872 | 1.159 | 0.888 |

- "100% of the force jump comes from the traction flip" and "purely ground-state IAS integrals" are large-`R` limits
  only. At `R = 2` the bracket carries 30% of `Φ_B(g) − Φ_B(u)`.
- Claim: the BCP and midplane IAS persist in symmetric single-photon dissociation. On the pure u state `S` is a nodal sheet (`ρ ∝ z²`) of degenerate critical points with no (3,−1) BCP, so
  the claim needs a g component.
- Claim: the optimal field is locked to the probability current through `z = 0`. Midplane flux of a two-state superposition is `2 s_gu ΔE Im(c_g* c_u)`, so this is
  the two-level dipole rate equation rewritten. It is taken on `z = 0`, which stops being the IAS of the
  driven density, and it controls u population at fixed `R`, not dissociation yield.
- Claim: left/right proton asymmetry is a subsystem, topological readout rather than a whole-system one. The half-space asymmetry `N_B − N_A = 4 s_gu Re(c_g* c_u)` tends to `<z>/(R/2)`, a whole-system dipole. At large
  separation any reasonable atomic partition gives the same fragment populations.
- Claim: the BCP and IAS vanish once `|c_minor/c_major|` falls below about `e^−R`. The nuclear maximum on the depleted proton is lost at a finite amplitude ratio, but not with `e^−R` scaling. Values
  are for real, same-sign amplitudes and localized states `(ψ_g ± ψ_u)/√2`. The ratio to `e^−R` depends partly on that
  definition of "localized"; the asymmetry does not.

| R (bohr) | threshold c_minor/c_major | ratio to e^−R | half-space asymmetry at threshold |
|---|---|---|---|
| 2.0 | 0.2836 | 2.1 | 0.715 |
| 4.8 | 0.0875 | 10.6 | 0.946 |
| 8.0 | 0.0107 | 31.9 | 0.9964 |
| 15.0 | 3.28e-5 | 107 | 0.999995 |

Unverified, or only roughly checked:

- Elliptical or bicircular pulses make next-generation (NG-)QTAIM stress-eigenvector trajectories, "cardioids", whose
  handedness reverses with carrier-envelope phase and which transfer recoil momentum: no source read.
- X-ray or electron diffraction can image the u-state midplane density trough on H₂⁺: feasibility and distinctness not examined.
- In HD⁺ the isotope shift curves the IAS and an "IAS relaxation time" steers slow fragments: no calculation supports the mechanism.
- The HD⁺ avoided crossing is at `R_c ≈ 12.5` bohr, and electron transfer freezes at `R_loc ≈ 8–15` bohr: proxies chosen here give 11.77 (clamped `ΔE` = 3.7 meV) and 7.05 (`ΔE` equals
  the recession speed at 1 eV kinetic energy release). The proxies are not Gemini's definitions and refute neither.

### Question 2: optimal control (derived, not computed)

Model: `Ψ = χ_g(R,t) ψ_g + χ_u(R,t) ψ_u`, `H = H0 + F(t) z`, with nuclear motion on both surfaces. Maximize
`J = <Ψ(τ)|P_D|Ψ(τ)> − (α/2) ∫ F² dt`, where `P_D` projects onto separated fragments. This two-state model has no
ionization channel, so it cannot enforce "non-ionizing". Clamped nuclei alone cannot dissociate.

- Some bound or cost on `F` is needed. The expectation that many unbounded fields approach unit yield, so that none is
  singled out, is not proven.
- PMP: `i ∂_t λ = H λ`, `λ(τ) = P_D Ψ(τ)`, and `F* = (2/α) Im<λ|z|Ψ>`. With `|F| ≤ F0` and no penalty,
  `F* = F0 sgn Im<λ|z|Ψ>`, apart from possible singular arcs.
- Plane form, from the Green identity and the parity of ψ_g and ψ_u:
  `F*(t) = (2/α) ∫dR [z_gu/(2 s_gu ΔE)] Im ∫_S ∂_z(λ*Ψ) dS`.
  The surface term is the normal gradient of the state–costate transition density. The weight is not a surface
  quantity. It is exact only inside the {g,u} manifold; no such form is expected outside it.
- Replacing `λ` by `P_u Ψ(t)` gives midplane-current local control: u population never decreases, but the field is not
  generally optimal. For a u-population objective it equals the PMP expression at `t = τ`.
- The zero-flux surface is a functional of `|Ψ|²`, while `F*` depends on `λ` relative to `Ψ`. When
  `Re(χ_g* χ_u) ≠ 0`, `∇ρ·n ≠ 0` on `z = 0` and the IAS leaves the plane.
- HJB gives the same field along an optimal trajectory, with `λ = ∂V/∂Ψ*`, as feedback on the full electron–nuclear
  state. IAS quantities alone are not a sufficient state; a reduced state would need validation.
- Starting in a pure g state, `F = 0` is stationary, so a numerical search needs a seed. By inversion symmetry `F` and
  `−F` give equal yield for a parity-definite initial state and a parity-even objective.
- IAS term in the objective: midplane `σ_zz` has no g–u cross term, so
  `T(t) = ∫dR [|χ_g|² T_g(R) + |χ_u|² T_u(R)]`. Rewarding `−∫₀^τ T dt` puts this operator into the costate equation as a
  source. That ties the field to IAS traction by construction. It is a different objective from yield, because it
  omits the bracket.

### Question 3: control from the wavefunction against control from IAS properties (derived)

Read "same" as: a law `F = K(IAS properties)` reproduces `F* = K(Ψ, t)` across initial states. For one known initial
state `F*(t)` is a function of time and the comparison is vacuous. Answer: different in general; the same only when the
IAS quantities, plus whatever is added to them, carry the whole state.

- Fixed `R`, density-type properties (`ρ`, zero-flux surface, `σ_ij`, `G`, `K`): they see the coherence only through
  `Re(c_g* c_u)`, so `Ψ` and `Ψ*` share them. The field depends on `Im(c_g* c_u)`; for a u-population objective near
  the final time the two need opposite fields.
- Fixed `R`, adding plane current: the asymmetry or plane density slope (`Re c_g* c_u`), `∫_S J_z dS`
  (`Im c_g* c_u`) and traction (`T = T_g + P_u (T_u − T_g)`) fix the state up to a global phase. A relabelling of the
  state, on the fixed plane, with no dissociation.
- Moving nuclei: multiplying `χ_g` and `χ_u` by `e^{ikR}` leaves every electronic plane quantity unchanged at every
  `R` but changes the nuclear momentum and the later yield. Electronic IAS properties alone cannot determine the
  optimal control in general. Adding nuclear density and flux at every `R` restores the state in polar form.
- Agreement requires that `Im<∂V/∂Ψ*|z|Ψ>` factor through the chosen properties and that they evolve in closed form.
- Open: whether an IAS law is nearly optimal for realistically prepared wavepackets. That is the numerical test.

### Question 4: `Ψ_chem` and the IAS (derived, not computed, not reviewed)

Definitions used. The regimes and surface rules are those of the research code's `spec/chemical-lagrangian.md`.
"IAS" is the separatrix between the two nuclear basins, not any zero-flux surface (any surface built from gradient
paths has zero flux). "IAS with all `ℒ_chem` terms" is that surface plus the value of each Lagrangian-density term on
it.

#### `Ψ_chem(t)` to IAS: single-valued where an IAS exists, and many-to-one

| Regime | Verdict |
|---|---|
| Clamped nuclei `ℒ_BO`, with or without given external fields | Yes: `Ψ(t)` fixes `ρ(·,t)`, and so the separatrix, instant by instant |
| Quantum nuclei | Only after choosing a body frame and a density (conditional `ρ_e` at fixed `R`, an average, or `Γ_MC`); these give different surfaces. A lab-frame `J = 0` state has no molecular structure. See Question 5 |
| Dirac (no-pair Dirac–Coulomb–Breit) | The spec says the action selects no surface; basins of `Γ_e = ψ†ψ` are a convention |
| Quantized field (Pauli–Fierz) | Subsystem principle not derived in the spec |

Existence is not guaranteed: a pure u state has a nodal sheet of degenerate critical points and no (3,−1) BCP, and a
sufficiently localized state has one nuclear attractor and no two-basin IAS. The surface can appear or vanish in time.

#### IAS with all `ℒ_chem` terms to `Ψ_chem`: no, except possibly from a time history

- **Geometry alone: no.** For example, every clamped H₂⁺ state with `z`-symmetric density and two basins has the
  midplane.
- **Basin integrals: no.** They are finitely many numbers, and `L(Ω) = 0` for every zero-flux basin.
- **One instant, all terms: no, even if known in all space.** For a real Hamiltonian, `ρ`, `|∇Ψ|²`, the potential term
  and the on-shell time term `Re(Ψ* HΨ)` are identical for `Ψ` and `Ψ*`, which generally differ and evolve
  differently. This covers `ℒ_BO` and the field-free multicomponent case. A second counterexample, not needing a real
  Hamiltonian for the spatial terms: multiply `Ψ` by `e^{iθ(r)}` with `θ` supported away from the surface; the surface
  and every spatial term on it are unchanged. On shell the total clamped density is `−¼∇²ρ`, which carries nothing
  beyond `ρ`.
- **Never recovered:** a constant global phase, since every term is U(1) invariant; for spin-independent `H`, a
  uniform spin rotation, since the terms sum over spin.
- **Time history, two-state manifold, fixed `R`:** on `z = 0`, `ρ` gives `|c_g|²` and the gradient term then gives
  `|c_u|²`. In the projected two-state dynamics with a known `F ≠ 0`, the time term on the plane is
  `ψ_g² [E_g |c_g|² + F z_gu Re(c_g* c_u)]`, giving the real coherence, and `d|c_g|²/dt` gives the imaginary one. So the
  history fixes the state up to global phase, wherever those coefficients are non-zero. At `F = 0` the fixed-plane
  values are constant and do not fix the relative phase; the oscillating position of the true moving IAS does, through
  `Re(c_g* c_u)`. In the unprojected TDSE `F z` vanishes on `z = 0`, so the fixed-plane time term loses that
  information: the model matters. The imaginary coherence is never a single-instant term of `ℒ_chem`; it enters
  through current, surface velocity or a time derivative (compare the Question 3 chart).
- **Time history, full space, one clamped electron with a general spinor: no** (correction made while answering
  Question 5). `c σ_g ↑ + d π_+1 ↓` and `c σ_g ↑ + d π_-1 ↓`, with their time factors, have identical spin-summed
  `ρ`, gradient, potential and time terms everywhere for all `t`. They are not related by a uniform spin rotation, and
  for small `d` the two-basin IAS exists.
- **Time history, full space, one spatial function (fixed product spin state): open.** Whether the terms on the moving IAS over a time interval,
  with `H` known, continue uniquely off the surface is a unique-continuation question. No theorem was checked here.
  Even if unique, stability of the reconstruction would be a separate matter.
- **Quantum nuclei:** see Question 5.

This agrees with the one-way reduction at the end of the demonstrate-a-link section of `FIELD_RESPONSE_HANDOFF.md`. Two
refinements: its `e^{ikz}` example changes the kinetic term, so it does not by itself cover "all terms" (`Ψ` against
`Ψ*` does); and its statement that no collection of descriptors reconstructs the state holds for one instant, while
the two-state history above is a counterexample inside that model.

### Question 5: all particles quantum (derived, not computed, not reviewed)

Nonrelativistic `e, p, p` (the spec's multicomponent reduction). The three-dimensional field is
`Γ_MC(r) = Σ_s (m_e/m_s) ρ_s(r) ≥ 0`, with zero-flux surfaces of `∇Γ_MC`. Topology of the joint density in
configuration space is a different object. Read with `MULTICOMPONENT_HANDOFF.md`. Photons (Pauli–Fierz) are not
included: the spec derives no subsystem principle for them.

#### `Ψ_chem(t)` to IAS: not from `Ψ_chem` alone

- In the laboratory frame, even after removing the centre of mass, an isolated `J = 0` state has spherical one-body
  densities and so no two-centre surface. With a centre-of-mass wavepacket, `Γ_MC` also depends on that packet.
- A molecular graph needs added conventions: origin (nuclear midpoint or total centre of mass), axis rule, and field
  (`Γ_MC`, or an electron marginal). Given these, `Ψ_chem(t)` fixes the field and any separatrix, many-to-one.
- With the axis along the instantaneous internuclear vector and the origin at the nuclear midpoint, the proton density
  is supported on the axis (a line measure), so `Γ_MC` is not a smooth three-dimensional field. With the origin at the
  total centre of mass, electron recoil gives it a transverse scale of order `r_⊥ m_e/(2 m_p + m_e)`. Whether `Γ_MC`
  has two nuclear attractors has to be computed; clamped cusps do not carry over.
- Identical protons: exchanging them reverses an internuclear axis and leaves the spin-summed `|Ψ|²` unchanged. Every
  one-body density in a frame with an unoriented axis is therefore even in `z`, at all times and in any applied field.
  Where two mirror-image attractors exist, the IAS is the midplane for every such state: the map is constant.
- Left/right localization survives only if the axis is oriented by something external, such as the laboratory field.
  The statement in `FIELD_RESPONSE_HANDOFF.md` that a longitudinal field makes the H₂⁺ IAS asymmetric is a fixed-axis
  statement in that sense.
- HD⁺: H and D give an intrinsic axis direction, so its surface need not be a plane.

#### IAS with all `ℒ_chem` terms to `Ψ_chem`: no

"Terms on the IAS" here means each configuration-space term reduced, species by species, to a field of that particle's
position in the chosen frame, by integrating over the other particles and summing spins.

- **Never recovered:** global phase; electron and nuclear spin orientation; the relative phase between para and ortho
  components, whose spin-summed cross term vanishes for spin-independent `H`; the centre-of-mass state, for internal
  reductions; and `M`. For `J ≥ 1`, integrating over orientation makes body-frame densities independent of `M`, and
  field-free states of different `M` are degenerate, so their whole time histories coincide.
- **One instant:** field-free `H` is real, and the reduced terms agree for `Ψ` and `Ψ*`.
- **Correlation:** one-body fields do not fix `Γ_ep^(2)`, `Γ_pp^(2)` or `Γ_epp^(3)`.
- **Time history beyond the exact degeneracies above, for example within fixed spin and `J = 0`:** open. As counting
  only, not proof: the internal `J = 0` state has three spatial variables and time; body-frame one-body fields have two
  and time, and surface data one and time.
- The clamped two-state "yes" of Question 4 does not carry over. `R`-resolved plane quantities are conditional,
  electron–proton pair objects; one-body fields give only their integrals over `R`. Whether histories of those
  integrals can be inverted is open.
- With hyperfine terms (nuclear moments are inside `ℒ_chem`) spin no longer decouples; the exact spin arguments above
  assume a spin-independent `H`.

Link to the numerical test: its `R`-integrated plane descriptors are such surface integrals in a frame whose axis is
fixed in the laboratory and oriented along the field.

### Test results: control from plane descriptors (computed 2026-12-03, one agent, not reviewed)

Files: `build/handoff/ias-control-2026-12-03/qc/` (ignored by Git). Aligned `J = 0` two-surface H₂⁺, 600 au, yield =
one minus the projection on bound vibrational states, objective `J = P − (α/2)∫F² dt`, no ionization channel. Surfaces
agree with the research code's Slater data to about `3e-7`; in `surfaces.py` the velocity check is coded with the wrong
sign (the identity is `<g|∂_z|u> = +ΔE z_gu`; magnitudes agree). Discrete adjoint gradients match finite differences
(the `Tdot` gain was checked separately). Grid `N = 384`, `dt = 0.6`; individual optima change by at most `5e-5` on a
fine grid. Laws are linear in descriptor deviations with free time-dependent gains, trained on 25 displaced and boosted
v=0 states, tested on 16 held-out ones and 6 of other kinds. Every law stopped at the 500-iteration cap: lower bounds.

Held-out mean `J`, with the fraction of the gap between one common pulse and each state's own optimum:

| information used | α = 10 | α = 20 |
|---|---|---|
| own optimum (full state) | 0.465 (1) | 0.225 (1) |
| common pulse (none) | 0.269 (0) | 0.049 (0) |
| plane asymmetry, flux, traction | 0.406 (0.70) | 0.161 (0.64) |
| plus nuclear part of d(traction)/dt | 0.410 (0.72) | 0.175 (0.71) |
| dipole, dipole rate, u population | 0.394 (0.64) | 0.171 (0.69) |
| plane flux only | 0.373 (0.54) | 0.120 (0.40) |
| asymmetry and traction | 0.346 (0.40) | 0.110 (0.34) |
| traction only | 0.300 (0.16) | 0.086 (0.21) |
| nuclear <R>, <p_R> | 0.362 (0.48) | 0.117 (0.38) |
| initial-state labels (linear, quadratic) | 0.407 (0.71) | 0.162 (0.64) |

- No advantage of plane descriptors over whole-system dipole descriptors is shown; they are nearly the same coherences
  with different `R` weights. These are fixed-plane quantities, not the moving zero-flux surface.
- The labels law knows the initial state and recovers about 0.7, so the remaining gap includes the law class.
- Initial states `k = ±5` have equal plane values at `t = 0`; swapping their optimal fields drops yield from
  0.78–0.84 to 0.06–0.21 at α = 10.
- With one v=0 state, yield rose from 0.94 (α = 3) to 0.999 (α = 0.03); peak fields 0.04–0.07 au.

### HeH²⁺, HeH⁺ and H₂ (computed, not reviewed)

- Clamped HeH²⁺, exact: the 1sσ ground state has one basin at sampled `R` = 0.5–8 bohr. The 2pσ state is separated by
  a nodal hyperboloid, with no (3,−1) point. In a separable eigenstate a separating surface is `η = const`.
- HeH⁺ singlet FCI, uncontracted aug-cc-pVQZ plus tight s (`two/`): H-basin population 0.0525, 0.0433, 0.0116 at
  `R` = 1.463, 2, 3; the research Slater FCI (`docs/hehp-bo`) gives 0.0505, 0.0443, 0.0119, and still has a BCP and an H
  basin at `R` = 5. Prefer the Slater data for the proton maximum. Delocalization index 0.100, 0.083, 0.023.
- H₂ index at 1.4 bohr: 0.8500 here, 0.8499 in `docs/h2-bo`. The first values from `two.py` integrated only the φ = 0
  half-plane and are wrong; `two2.py` corrects this (orthonormality residual up to `3e-4`).

### Claude's reading of the second research brief pasted from Gemini (not reviewed)

- Zero flux of `∇ρ` does not stop leakage from a region; current `j·n` carries probability across it.
- Disjointness and idempotency, used for microcausality and counting statistics, hold for any sharp cells.
- The bifurcation benchmark (`rfwb docs/concordance/Chapters/ch16.tex`) is Born–Oppenheimer STO-3G trajectories, 32
  held out. On a BO surface a delocalization index and its rate are functions of nuclear positions and velocities; the
  quoted baseline is one bond-length difference and its rate, not full phase space, so no electronic lead is shown.
  Rough standard errors of the AUCs 0.805 and 0.949 are 0.08 and 0.04. Source code outside the chapter was not located.

### Sharp basin boundary: spectrum of δ and the Compton scale (computed or derived, one agent, not reviewed)

Scripts: `sharp.py`, `two/spec.py`, `dirac_edge.py` in `build/handoff/ias-control-2026-12-03/`. Atomic units. `S` below
is the boundary; nothing here is specific to zero flux. Prior work has not been searched.

- `δ(A,B) = 2 Var(N_A) = (2/π) ∫₀^∞ Im χ_AA dω` for fixed basins at zero temperature.
- Schrödinger short time: `Var[N_A(t) − N_A(0)] ≈ √(t/π) ∮_S ρ dS` (one particle; checked on a 1D oscillator). The
  first moment of the fluctuation spectrum is infinite for a sharp boundary.
- H₂ singlet FCI, uncontracted aug-cc-pVTZ plus tight s, midplane: δ = 0.850 at 1.4 bohr; the lowest ¹Σu⁺ state carries
  13, 20, 34, 54, 60, 56, 45% at `R` = 1, 1.4, 2, 3, 4, 5, 6; 13–27% of δ lies outside the orbital basis. The
  quadruple-zeta convergence run was pending; HeH⁺ spectra in triple zeta are not converged.
- Free 1D Dirac motion normal to a sharp boundary, density `ρ_S` at rest: negative-energy weight of the step is
  `α/(2π)` per unit `ρ_S` (matches quadrature); short-time variance is `c t ρ_S` unprojected and `c t ρ_S/2` no-pair,
  going over to `√(t/π) ρ_S` for `t ≫ ħ/mc²`. The no-pair first moment still diverges, as `(c/2π) ρ_S ln Λ`.
- Hence, to leading order and for a density slowly varying on `λ_C`, `δ_no-pair ≈ δ − (α/π) ∮ρ dS`: about 0.0018 for H₂
  at 1.4 bohr (`∮ρ dS = 0.762`). A Gaussian smearing of width `λ_C` is a different regulator (about 0.0044). This is a
  one-particle statement, not a QED vacuum calculation.

### Four-component screen of the sharp-edge term (DIRAC fork, 2026-12-03, one agent, not reviewed)

Files: `build/handoff/ias-control-2026-12-03/dirac/` (inputs, outputs, `screen.py`; WFX files not copied). Closed-shell
Hartree–Fock, uncontracted `dyall.v3z`, Dirac–Coulomb against Lévy-Leblond (`.NONREL`) at one fixed `R` each. IAS and
basin quantities from the exported `.wfx`, large and small components. Total charge by quadrature within `1.1e-5` of
`N`; LiH quadrature refinement changes `δ` by `1e-7`; `dyall.v2z` to `v3z` changes `δ` and `∮ρ dS` by at most 1.4%.

| | R (bohr) | q(H) DC / NR | δ DC / NR | ∮ρ dS DC / NR | (α/π)∮ρ / δ (DC) |
|---|---|---|---|---|---|
| LiH | 3.0154 | −0.909 / −0.909 | 0.2027 / 0.2027 | 0.2382 / 0.2382 | 0.27% |
| AgH | 3.0576 | −0.306 / −0.373 | 1.082 / 1.048 | 0.727 / 0.721 | 0.16% |
| AuH | 2.8796 | −0.046 / −0.265 | 1.158 / 1.155 | 0.849 / 0.854 | 0.17% |

- The no-pair edge term `(α/π)∮ρ dS` does not grow relative to `δ` from LiH to AuH: both scale with the valence surface.
  This screen does not support a heavy-element route for that term in these hydrides.
- It uses the free-Dirac, slowly-varying-density formula of the section above; it was not checked against the
  negative-energy states of these runs. `δ` here is a single-determinant value.
- Relativity changes q(H) of AuH by 0.22 e at fixed `R`, far more than the edge term changes any quantity.
- Nonrelativistic AgH and AuH SCF stopped at 50 iterations with DIRAC's "acceptable" convergence. PySCF RHF with the
  same uncontracted basis and Gaussian nuclei gives −5198.183131411 and −17865.309936413, matching DIRAC to better
  than `1e-7` hartree (`nrchk.py`; point nuclei give 0.05 and 0.61 hartree lower).

### HD⁺ / H₂⁺ early-prediction test of the moving surface (computed 2026-12-03, one agent, not reviewed)

Files: `build/handoff/ias-control-2026-12-03/hdp/`; the rule in `RULE.txt` was written before the ensemble was run.

- Question: does the moving QTAIM surface, early in a driven dissociation, predict the final fragment electron asymmetry
  better than the fixed midplane?
- Model: aligned `J = 0`, two states, the mass-asymmetry coupling and adiabatic corrections from the research code's
  reviewed coupled channels (asymptote `−(1/4)(1/M_H − 1/M_D)`, half the 3.700 meV H/D gap), nuclear dipole about the
  centre of mass, absorber. Ground energies differ from the exact non-adiabatic H₂⁺ and HD⁺ values by `5e-7` and
  `3e-7` hartree. Halving `dt` changes outcomes by under `2e-4`.
- Density: conditional on `R`, axis oriented H to D. The surface table was built by steepest ascent. It changes by about
  `1e-3` under grid refinement, which is not its accuracy: against a gradient-line integrator it sits up to about 2% low
  at `R = 2` (less at larger `R`), and in cells with one nuclear maximum it can miss the exact value ±1. The
  gradient-line integrator fails for nodal and near-pure-u cells. A rerun with single-basin cells set to ±1
  (`table_ws2.json`, `fit3.log`) leaves the registered verdict unchanged.
- At fixed `R` every surface quantity in `{g,u}` is a function of the plane ones, so the test is whether one nonlinear
  compression predicts better than another.
- Ensemble: 1500 random two-pulse fields per isotope; kernel ridge on `(x, dx/dt)` plus pulse parameters; 1000 train,
  500 test. rms difference between surface and plane asymmetry 0.02–0.03 for `t` = 250–500 au.

Held-out `R²` at `t = 400` / `450` au:

| predictor (two scalars) | H₂⁺→H₂⁺ | HD⁺→HD⁺ | H₂⁺→HD⁺ | HD⁺→H₂⁺ |
|---|---|---|---|---|
| moving surface | 0.60 / 0.72 | 0.66 / 0.69 | 0.44 / 0.55 | 0.48 / 0.67 |
| plane z=0 | 0.78 / 0.84 | 0.74 / 0.84 | 0.56 / 0.78 | 0.66 / 0.81 |
| plane z=0.3 | 0.77 / 0.84 | 0.77 / 0.84 | 0.57 / 0.79 | 0.68 / 0.81 |
| dipole | 0.91 / 0.95 | 0.80 / 0.92 | 0.71 / 0.90 | 0.82 / 0.92 |

- **Verdict by the rule: not shown.** The surface is worse than the plane at 400–450 in all four settings. It is ahead by
  more than 0.05 only at `t = 350` for H₂⁺→HD⁺ (+0.16), not across the required times and settings.
- Exploratory: surface plus plane (four scalars) scores 0.99 / 0.95 / 0.90 / 0.94 at `t = 450`, but dipole plus plane
  does about as well at `t = 450` (0.97 / 0.94 / 0.91 / 0.93). At `t = 500` and 600, however, surface plus plane tops
  every plane-level set tried in all four settings (0.999 at 600, against at most 0.997 same-isotope and about 0.98 in
  transfer), and its margin over dipole plus plane at 500 has bootstrap intervals above zero. This is post hoc. It may
  be that surface minus plane isolates asymmetry still inside the exchange region; a plane split into inner and outer
  `R` is the control. The `t = 350` margins over dipole plus plane come from that fit failing, not from a surface gain.
- Control for the exploratory line (rerun): the plane asymmetry split into inner and outer parts at `R = 5` bohr, a
  plane-only set of four scalars with rates, scores 0.991 / 0.974 / 0.908 / 0.942 at `t = 450` and 0.998 / 0.993 /
  0.978 / 0.985 at `t = 500`, matching or beating surface plus plane. The surface was acting as an `R` window.
- Scope: a two-state model with these pulses. A surface effect needing more electronic states is untested.

### Transfer test: literature check (search agent, not read in full here)

Verdict reported: partly covered. Transfer of integrated QTAIM atomic multipoles to reconstruct molecular potentials is
established; no held-out potential-error test against a stated criterion was seen, and key full texts were inaccessible.
Read before any claim of novelty: Whitehead et al., J. Comput. Chem. 24, 512 (2003), doi 10.1002/jcc.10240 [abstract];
Breneman, doi 10.1007/978-1-4615-3700-7_21 [record]; Matta, doi 10.1021/jp012397e [record]; Popelier, Devereux and
Rafat, doi 10.1107/S0108767304016228 [abstract]. Woińska and Dominiak, doi 10.1021/jp204010v
[abstract]: reported as finding that Hirshfeld atoms transfer better than AIM atoms, with AIM improving at higher rank. The pilot
calculation was not run.

### QTAIM transfer pilot (computed 2026-12-03, one agent, not reviewed): NO-GO

Files: `build/handoff/ias-control-2026-12-03/xfer/`; `PROTOCOL.txt` was written before any potential error.
PBE0/def2-SVP; 17 training and 8 held-out straight-chain molecules; 33 atom types (element plus bonded tree to depth 2),
all covered. Basins by ray bisection (`aim.py`), checked on H₂CO against a Linux build of critic2 to under 0.001 e after
shortening the gradient-path step; Multiwfn's grid charges did not converge (0.035 e spread).

Held-out mean RMS potential error, 2.0 × Bondi shell, kcal/mol per unit charge (threshold 1.0):

| rank | truncation (own) | transfer | total (primary) | total, neutralised | multipoles fitted to potentials |
|---|---|---|---|---|---|
| 0 | 5.24 | 7.22 | 10.88 | 5.60 | 0.67 |
| 2 | 0.98 | 7.25 | 7.84 | 1.55 | 0.26 |
| 4 | 0.80 | 7.24 | 7.88 | 1.43 | not run |

- **Primary: 7.88, NO-GO.** Neutralised (secondary) 1.43, also above threshold.
- Integration loses charge: molecules' own net charge is −0.006 to +0.017 e (held-out). Removing it from every source
  molecule (`leakfix/`) gives rank-4 truncation 0.09, primary 7.34, neutralised 1.43: verdict unchanged.
- The failure is transfer. Transferred net charge is +0.02 to +0.22 e. Per-atom charge errors are only about 0.01 e rms.
- Diagnosis (post hoc): the depth-2 type of a middle CH₂ merges group charges of 0.002 (pentane), −0.009 (pentanol),
  0.056 (pentanal) and 0.071 (pentanamide). Alkane CH₂ groups are near neutral within their own molecules.
- The fitted control uses the same types; its rank-1 and rank-2 normal matrices are ill-conditioned (about 1e18, ridge
  applied). Rank 0, 33 well-conditioned charges, passes the threshold.
- Scope: this typing rule, one level of theory, one conformer family. Deeper typing or charge-neutral groups were not
  tested and would need a new protocol.

#### Exploratory follow-up: transfer charge as bond fluxes (after the verdict; not a pass)

`xfer/leakfix/flux.py`, `flux.log`. On the same eight, no longer blind, molecules with leak-corrected sources: the charge
on one side of each bond (acyclic molecules only) is averaged over a bond type that sees each end and its other
neighbours, then antisymmetrized, so total charge is conserved by construction. Higher moments as in the pilot.

- Mean total error, 2.0 shell: 0.73 (rank 4), 0.95 (rank 2), 5.4 (charges only); 1.54 at 1.4. Amides 1.16 and 1.27.
- It does not beat the fitted control (0.67 charges only, 0.26 rank 2). Per-atom charge error rose to 0.023.
- The bond type sees no farther than the atom type, so the gain comes from conservation. A bond with identical ends gets
  zero flux, which forces mid-chain CH₂ groups to be neutral relative to each other; the polar-family residual is
  consistent with that, so the cause stated above (type view) is incomplete.
- This is a bond-charge-increment scheme on Bader charges; such schemes are long used in force fields, and no search was
  made. Deeper bond types had no training coverage.

### libqtaim 1.5.0 basin integrators against a reference (2026-12-03, one agent)

`build/handoff/ias-control-2026-12-03/libt/`. H₂CO, PBE0/def2-TZVP `.wfn`; reference is critic2 bisection (120×180).

- `qtaim_integrate_basins`: max population error 0.0007 / 0.0001 / 0.0002 at grids (24,48,60) / (48,96,100) /
  (72,144,140); 12 / 47 / 111 s on 8 threads.
- `qtaim_integrate_basins_zero_ode`: errors 0.05–0.08 e that do not shrink with the grid, `|L(Ω)|` about 0.05; total
  population and dipole come out nearly exact while the partition is wrong. Needs the maintainer's attention.
- Butanol, def2-SVP: `qtaim_integrate_basins` summed population error −0.0049 at (24,48,60), +0.0015 at (36,72,80),
  grid-to-grid change up to 0.0044 e; 120 / 278 s.
- The atom result carries charge and dipole only, no higher multipoles. Molecular-graph algorithms were not benchmarked.

### SA-GASSCF nuclear gradients (started 2026-12-03)

Isolated tree `~/src/dirac-sagrad` (local branch `ecbrown-sagrad`, uncommitted); spec `SAGRAD_SPEC.md`, log
`SAGRAD_LOG.md`. A background agent was given stage 1 only (state-averaged energy gradient, 4c and Lévy-Leblond).
X2C and state-specific gradients are later stages. Au4 all-electron X2C runs are in the session scratchpad.

### Au4 relativistic QTAIM (started 2026-12-03)

Runs in the session scratchpad `au4/` (regular tetrahedron, edge 2.75 Å, `dyall.v2z`): X2C PBE (no AMFI,
fractional t2 occupation), then queued `queue.sh`: SA-GASSCF(4,4), 70 states, `.NOZVEC`, 2-RDM export, X2C then
4c Dirac–Coulomb. Library work in the isolated copy `~/src/QTAIM-au4` (branch `au4-spinor`), spec
`AU4_SPINOR_SPEC.md`, log `AU4_SPINOR_LOG.md`. In Td the Au–Au surfaces are mirror planes with 79 electrons per wedge.

### Note for `OPEN_ATOM_MORI_ZWANZIG_HANDOFF.md` (Claude, 2026-12-03; derived, not checked against that calculation)

For a sharp basin, the Kubo–Mori norm of the current is `(q̇, q̇)_β = β⁻¹<[q†,[H,q]]> = β⁻¹ ∫ρ_β |∇Θ|² d³r`,
which is infinite in a complete basis; at zero temperature it is the infinite first moment of the section above
(`sharp.py`). So `K(0) = (F,F)/(q,q)` should keep growing with basis completeness (roughly as the square root of the
energy cutoff for a free-particle edge), and the 35–49% kernel changes between state cutoffs and the large unweighted
current/commutator residual are what one would expect. Suggested test: track `K(0)` against the cutoff; compare a
basin smeared over a stated width `w`, for which it should converge as `∮ρ dS / w`.

### Xe / Rn / Og fluorides, four-component (computed 2026-12-03, one agent, not reviewed)

Files `build/handoff/ias-control-2026-12-03/ng4c/`. PBE, `dyall.v2z`, 4c Dirac–Coulomb, three-point symmetric
stretches, no dispersion, counterpoise or frequencies. QTAIM (independent Python evaluator, large + small components)
at the grid point nearest each EF2 minimum.

| | E-F min (A) EF2 / EF4 | reaction energy per bond, kcal/mol, EF2 / EF4 | q(E) EF2 | rho_b | lap rho_b | delta(F) | E HOMO (au) |
|---|---|---|---|---|---|---|---|
| Xe | 2.08 / 2.04 | -12.5 / -11.5 | +1.067 | 0.099 | +0.215 | 1.039 | -0.283 |
| Rn | 2.18 / 2.13 | -22.1 / -20.8 | +1.182 | 0.089 | +0.269 | 0.965 | -0.244 |
| Og | 2.28 / 2.23 | -42.8 / -42.6 | +1.376 | 0.078 | +0.331 | 0.837 | -0.196 |

X2C without two-electron spin-orbit gave Og energies within 2 kcal/mol and XeF2/OgF2 charges within 0.002 of these.
EF4 QTAIM in four components is pending the library integrator work. Small-gap flags appear at the longer bonds.

### Terminal methyls in all-anti n-alkanes (computed 2026-12-03, one agent, not reviewed)

Files `build/handoff/ias-control-2026-12-03/alkane/` (PROTOCOL.txt written first; me.py, an.py, an.log, hf.log).
C2-C12 idealised all-anti geometry with staggered methyls, PBE0/def2-SVP; HF/def2-TZVP check at C6, C8, C10. Ray
basins for the methyl atoms (first crossing only), Python evaluator, Kohn-Sham delta for PBE0.

| n | C...C (A) | delta(Me,Me) | -delta/2R, kcal/mol | Coulomb, ranks 0-4, kcal/mol |
|---|---|---|---|---|
| 4 | 3.89 | 2.3e-2 | -0.99 | +0.23 |
| 5 | 5.06 | 4.3e-3 | -0.14 | +0.099 |
| 6 | 6.38 | 1.1e-3 | -0.029 | +0.023 (HF +0.027) |
| 7 | 7.59 | 3.5e-4 | -0.0076 | +0.021 |
| 8 | 8.89 | 9.7e-5 | -0.0018 | +0.0054 (HF +0.0072) |
| 10 | 11.41 | 8.9e-6 | -0.00013 | +0.0027 (HF +0.0034) |
| 12 | 13.94 | 8.5e-7 | -0.00001 | +0.0019 |

delta falls by about 0.30 per CH2 from C7. Coulomb has an odd/even zig-zag and a 1/R group-charge term
(q = -0.0135 PBE0, -0.0167 HF). Methyl q, dipole, volume are fixed from C3 within about 0.001.
Noise: butane overlap sum rule 4.4e-4, net charge +0.003 e; 32x64 to 48x96 rays changes delta <0.05%, Coulomb 4e-4.

**Defect found in the transfer pilot:** `xfer/geom.py` starts some methyls eclipsed; the optimised alkane3-7
geometries keep them (one end always, both ends for even n). The pilot's NO-GO needs a rerun with staggered methyls
before it is relied on (other families share the builder; check them).

### Au4 SA-GASSCF X2C is NOT usable (checked 2026-12-04 06:25)

The X2C PBE solution is tetrahedral (density invariant under C3 and a diagonal mirror to 1e-10; 8 exact valence
doublets, active G3/2 pair exactly degenerate). The average-of-configuration HF restarted from it, which the
SA-GASSCF(4 e, 8 spinors, 70 states) reproduces without a single orbital step, has no exact valence doublet at all
and splits the G3/2 pair by 2.3e-4 Eh: it converged to a symmetry-broken solution. Do not use those states or levels.
Next: rerun the AOC SCF from the PBE orbitals with orbital (overlap) selection so symmetry is kept, verify the
doublets, then the CI; apply the same degeneracy test to the running 4c job before using it.

### Next steps

Nothing below is requested yet. None of the tests run here has shown predictive or measurable value for the zero-flux
surface in H₂⁺ or HD⁺.

1. Transfer test: the pilot above is NO-GO at depth-2 typing. Before any further run, obtain and read the four sources above. If a gap remains, fix an absolute potential-error criterion,
   multipole-rank convergence and a bond-increment baseline in writing before computing; check polyatomic basin
   integration (accuracy caveats in `SCIENCE_HANDOFF.md`) on one molecule first.
2. Any further H₂⁺/HD⁺ surface test needs more than two electronic states; do not build it without a request.
3. Merge this file with `IAS_OPTIMAL_CONTROL_HANDOFF.md` and reconcile with `CAUSAL_QTAIM_BRIEF_AUDIT.md` and the
   publication target in `FIELD_RESPONSE_HANDOFF.md`, which other sessions own.
4. Quadruple-zeta spectrum (finished): H₂ shares agree with triple zeta to about 0.01 for the first state; the weight
   outside the basis falls from 0.15 to 0.12 of δ at 1.4 bohr. HeH⁺ δ = 0.100 at 1.463 bohr.

---

## Part 8: IAS optimal-control audit

**H₂⁺ IAS / optimal-control handoff (audit of a Gemini answer, plus a Pontryagin/HJB analysis)**

*Merged from `IAS_OPTIMAL_CONTROL_HANDOFF.md` on 2026-12-11. The file was untracked and is on no branch. Part 7 discusses it. Its opening states its authorship and review status.*

Date: 2026-12-03
Repository state when written: HEAD `20ba34e` ("Clarify conditional stress balance for HD+"); `FIELD_RESPONSE_HANDOFF.md` was already modified and is not part of this work. Nothing in this handoff is committed.

Status: analytic derivations plus scratch numerical checks, including a first two-surface optimal-control comparison (Part 4), a uniqueness analysis with numerical checks (Part 5), and the same uniqueness questions repeated per quantum particle (Part 6, analytic only), added later the same day. **No code in the library, no site page and no review record was touched.** Everything below is unreviewed; treat it as a proposal to be checked, not as a result.

### Authorship and provenance (read first)

- The user labels the author of this handoff as **Gemini**, so that is how it is recorded here. The session ran in the Antigravity (`agy`) CLI; its model selector read "Claude Sonnet 5.5 (High)". Do not treat either label as an independent reviewer: this is one agent session.
- The text under audit is a separate answer the user obtained from Gemini (the "Gemini answer" below). It is reproduced only in summary. The user's original question was:
  > H₂⁺ in the clamped BO model has an IAS (the internuclear plane) with a stress tensor and integrated properties. For dissociation of the two nuclei, is the optimal non-ionizing pulse related to IAS properties as a function of the dissociation coordinate? Is there a topological manifestation, in addition to a whole-system one, in a simple laboratory experiment?
- The user then asked: is there an ideal (Pontryagin and/or HJB) field, not restricted by known experiments, that maximizes dissociation and is tied to an IAS term? Section 3 answers that.

### Assumptions and conventions

- Atomic units. Clamped nuclei at z = ∓R/2 (A at −R/2, B at +R/2). Electronic energy E excludes 1/R. IAS S_AB = {z = 0} for the g and u states. N_B = ∫_{z>0}ρ.
- ψ_g = 1σ_g (even, nodeless). ψ_u = 1σ_u (the Gemini answer calls it "2σ_u⁺"; it is the lowest ungerade state, odd, positive for z > 0 here).
- s_gu(R) ≡ ∫_{z>0} ψ_g ψ_u d³r. Herring identity: ΔE_ug = (ħ²/2m s_gu) ∬_{z=0} ψ_g ∂_zψ_u dS, i.e. ∬ψ_g∂_zψ_u dS = 2m s_gu ΔE/ħ².
- Stress tensor as in the Gemini answer: σ_ij = (ħ²/4m)[ψ*∂_i∂_jψ + ψ∂_i∂_jψ* − ∂_iψ*∂_jψ − ∂_iψ∂_jψ*]. Check the sign convention against `CONVENTIONS.md` before any reuse. With this convention, on z = 0: σ_zz^g = (ħ²/4m)∂_z²ρ_g and σ_zz^u = −G_u = −(ħ²/2m)(∂_zψ_u)².
- T_zz(R) ≡ ∬_{z=0} σ_zz dS.
- Control model: H = H₀ + ε(t)D̂ with D̂ = −z for the electron; a two-surface BO ansatz Ψ = χ_gψ_g + χ_uψ_u. The g–u derivative coupling ⟨ψ_g|∂_Rψ_u⟩ vanishes by parity in H₂⁺ (not in HD⁺).
- "Non-ionizing" means the electronic space is truncated to g and u. Vertical IP at R = 2 is about 30 eV against a 0.4351 E_h = 11.84 eV gap (from the exact run).

### Part 1: What was checked in the Gemini answer

#### 1.1 Verified correct

- σ_zz^g and σ_zz^u on z = 0 (re-derived by hand).
- The "IAS formula" for ΔE is Herring's 1962 surface formula. Numerically it reproduces the exact gap: R = 8, Herring 0.00396489 vs exact 0.00396437 (agreement to about 1e-4 or better at R = 3–8).
- ΔE_ug ≈ (4/e) R e^{−R} (R = 8: 0.003949 vs exact 0.003964).
- The two-state probability-flux identity ∬J_z dS = (2 s_gu ΔE/ħ) Im(c_g* c_u), giving dP_u/dt = (2 D_gu 𝓔/ħ) Im(c_g* c_u). This is the textbook form. The "IAS flux locking" is a rewrite of it.
- The local-control form (E ∝ Im(c_g* c_u)) is standard (Tannor/Kosloff local control).

#### 1.2 Wrong, overstated, or unsupported

- "ħω_opt ~ 2a₀ T_zz^g" and "~(ħ²/m a₀)∬ρ_g dS" hold only to leading order in R with O(1/R) corrections; the corrections are large in the bond-softening region. From the exact run:

| R | ΔE (exact) | s_gu | T^g | T^u | (2/e)Re^{−R} | ∬ρ_g dS |
|---|---|---|---|---|---|---|
| 3 | 0.209478 | 0.45126 | 0.0251286 | −0.094303 | 0.109894 | 0.191441 |
| 4 | 0.100534 | 0.46932 | 0.019394 | −0.0410795 | 0.0539036 | 0.109868 |
| 6 | 0.0213252 | 0.491088 | 0.00663034 | −0.00797613 | 0.0109426 | 0.0278606 |
| 8 | 0.00396437 | 0.498292 | 0.00148787 | −0.00151448 | 0.00197456 | 0.00520401 |

  Ratios: 2T^g/ΔE = 0.24, 0.39, 0.62, 0.75 at R = 3, 4, 6, 8; −T^u/(ΔE/2) = 0.90, 0.82, 0.75, 0.76; ∬ρ_g/ΔE = 0.91, 1.09, 1.31, 1.31. T^g = −T^u fails at moderate R (R = 4: 0.019 vs −0.041).
  I derived the exact form T^g = ∬(V−E)ρ dS + ½∬|∇_⊥ψ|² dS with V−E ≈ ½ − 3/R on the plane, which explains the slow convergence.
- "100 % of the force jump is IAS traction": at R = 8, (T^g − T^u)/(−ΔE′) ≈ 0.86 using ΔE′ = ΔE(1/R − 1) from the asymptotic form. This was not recomputed with a numerical derivative of the exact ΔE.
- ψ_g∂_zψ_u is a cross-state transition-flux density, not an IAS property of either state. The "purely ground-state IAS" form appears only after the leading-order replacement.
- For the u state, ρ_u = 0 on the whole midplane. There is no (3,−1) BCP and the "IAS" is a degenerate nodal plane.
- Every identity is a Green/Gauss rewrite of bulk ΔE and D_gu; the Gemini answer concedes this in its Section 3 opening, which undercuts its opening "yes".
- Unsupported (no computation or citation, contrary to the repo rule "numbers come only from computations"): R_loc ≈ 8–15 a₀ (a simple adiabaticity estimate gives about 7.5–9), the NG-QTAIM cardioid trajectories "reversing one-to-one with CEP", the XFEL midplane-trough signature (linear polarization along z forces σ_xz = σ_yz = 0), and basin-population-equals-detector-asymmetry. The clamped-BO model has no Ṙ and no KER, so the freeze-out argument leaves the model.

#### 1.3 The S_AB → ∅ catastrophe: mechanism real, threshold wrong (my derivation, unreviewed)

- On the axis, with κ ≡ (λ − R²E/2 − R)/R (λ the η-separation constant), nucleus A's slope toward B for a state c_gψ_g + c_uψ_u is −[c_g(1+κ_g)ψ_gA + c_u(1+κ_u)ψ_uA], where ψ_A = X(1)Y(−1).
- With t = c_u/c_g, A loses its local ρ-maximum for t > t₁ = t₀(1+κ_g)/(1+κ_u), t₀ = ψ_gA/|ψ_uA|, while ψ_A > 0 for t < t₀. The (3,−1) BCP merges into the nucleus at t₁. The window exists whenever κ_u > κ_g.
- Exact values: κ_g = −0.180657, −0.107727, −0.0396935, −0.0179903 and κ_u = 0.0654608, 0.00648516, −0.0160567, −0.0136616 at R = 3, 4, 6, 8; ψ_gA = 0.395268, 0.378288, 0.385426, 0.394747; ψ_uA = −0.455717, −0.436042, −0.410192, −0.40153.
- Basis-independent threshold, the loser-side population P_L = ½ − 2 s_gu t/(1+t²) evaluated at t₁ (hand-computed from the numbers above): P_L,crit ≈ 0.083, 0.046, 0.011, 0.0018 at R = 3, 4, 6, 8. It tracks about 0.65·R·e^{−R}. The Gemini answer's |c_L/c_R| ≲ e^{−R} implies P_L ~ e^{−2R}, about 10⁴ times too small at R = 8. Its threshold comes from LCAO, where the neighbor tail carries no Kato cusp.
- The window t₁ < t < t₀ is only about 0.4 % wide in t at R = 8.

### Part 2: Numerical method and its limits

- Script: `/home/ecbrown/.gemini/antigravity-cli/brain/0379f07f-e1e3-4b91-9c82-0173c97aa37f/scratch/h2plus_check.py` (Python; a throwaway outside the library, since the repo forbids extra languages in library code, bindings, tests and examples). Run it with the venv in the same `scratch/v`.
- Method: prolate-spheroidal separation. η-equation: −d/dη[(1−η²)Y′] + (R²E/2)η²Y = λY, solved in a Legendre basis (NL = 60). ξ-equation: d/dξ[(ξ²−1)X′] + [2Rξ + (R²E/2)ξ² − λ]X = 0, solved by DOP853 shooting (rtol 1e-12) with brentq on E. Norms by trapezoid on a 6000 × 801 grid; the tail is cut where |X| rises to 10× its running minimum.
- Exact electronic energies E_g, E_u: R = 3: −0.910896, −0.701418; R = 4: −0.796085, −0.695551; R = 6: −0.678636, −0.657311; R = 8: −0.62757, −0.623606. R = 2: E_g = −1.10263, E_u = −0.667534 (gap 0.4351).
- **Not done:** no independent check against published Bates–Ledsham–Stewart tables beyond the (4/e)Re^{−R} asymptote and the 11.84 eV gap; Y′(0) uses a central difference with h = 1e-6; the tail-cut heuristic needs a convergence test; the first runs produced garbage where the cut misfired, fixed by the running-minimum rule. Treat the numbers as about 4 digits until cross-checked.

### Part 3: Pontryagin / HJB analysis (analytic; first numerical test in Part 4)

#### 3.1 Problem definition

Without a penalty or bound, "maximize dissociation" is trivial: a π pulse puts v = 0 on 1σ_u, which is repulsive except for a very shallow well near R ≈ 12, so yield is about 1. A cost is required:

- (P2) minimum fluence: J = P_diss(T) − (α/2)∫ε²dt, or bounded |ε| ≤ ε_m.
- (P3) maximum charge-asymmetric dissociation: J = N_B(T) − N_A(T) = ⟨sgn z⟩.

#### 3.2 PMP stationarity

With iħΨ̇ = (H₀ + εD̂)Ψ, costate iħΛ̇ = (H₀ + εD̂)Λ and Λ(T) = ∂Φ/∂Ψ*:

- δJ/δε(t) = (2/ħ) Im⟨Λ|D̂|Ψ⟩ − αε.
- Penalized: ε* = (2/αħ) S(t), S(t) ≡ Im⟨Λ|D̂|Ψ⟩. Bounded: ε* = ε_m sgn S, with possible singular arcs S ≡ 0.
- Derivation of the sign: δΨ(T) = −(i/ħ)∫δε U(T,t)D̂Ψ dt, so δΦ = 2Re⟨Λ(T)|δΨ(T)⟩ = (2/ħ)∫δε Im⟨Λ|D̂|Ψ⟩ dt. The overall sign depends on the D̂ convention; re-derive before coding.

#### 3.3 Exact IAS representation (two-surface model; the claim to check hardest)

With Λ = ξ_gψ_g + ξ_uψ_u and Ψ = χ_gψ_g + χ_uψ_u (coefficients depend on R), ⟨Λ|D̂|Ψ⟩ = ∫dR D_gu(R) Σ_±(R), Σ_± = ξ_g*χ_u + ξ_u*χ_g.

On z = 0 (ψ_u = ∂_zψ_g = 0): ∂_z(Λ*Ψ) = Σ_± ψ_g∂_zψ_u. Using Herring:

  Σ_± = (ħ²/(2m s_gu ΔE)) ∬_{z=0} ∂_z(Λ*Ψ) dS,

so S(t) = Im ∫dR D_gu(R) (ħ²/(2m s_gu ΔE)) ∬_{S_AB} ∂_z(Λ*Ψ) dS. The weight D_gu/(s_gu ΔE) is bulk. The IAS carries only the coherence factor. The normal derivative of the mutual density ρ_ΛΨ = Λ*Ψ is the failure of the zero-flux condition for the state–costate transition density.

The probability flux uses the antisymmetric combination ξ_g*χ_u − ξ_u*χ_g (J_z = (ħ/2mi)(ξ_g*χ_u − ξ_u*χ_g)ψ_g∂_zψ_u), while S needs the symmetric one. They coincide only when Λ = P_uΨ (then ξ_g = 0 and both reduce to Im(χ_u*χ_g)).

#### 3.4 HJB and local control

- HJB feedback: ε = (2/αħ) Im⟨δV/δΨ*|D̂|Ψ⟩, with Λ = δV/δΨ*. PMP is its characteristic. HJB on the Hilbert space is infinite-dimensional; it has closed forms only on reduced models (bounded two-level, bang-bang as in Boscain–Mason; a mixed quantum–classical (R, P, Bloch) model is finite-dimensional but numerical).
- Local control (and the Gemini "E_opt ∝ IAS flux") is the myopic HJB truncation V ≈ terminal cost, Λ = P_uΨ. It is not the optimum: it neglects the future-cost part of V.
- The Hamiltonian-side nuclear-force costate involves ∂_RΔE = −(T_u − T_g) + bracket terms; the bracket is not negligible (about 14 % at R = 8).

#### 3.5 IAS-defined objective (P3)

- N_B(T) − N_A(T) = 4∫dR s_gu(R) Re(χ_g*χ_u)(T). Terminal costate Λ(T) = Θ̂Ψ with ξ_g = 2s_guχ_u, ξ_u = 2s_guχ_g.
- Fixed-plane continuity gives N_B(T) = ½ − ∫₀ᵀ Φ_IAS dt, so J is a time-integrated IAS flux and δJ/δε(t) = −∫_t^T δΦ_IAS(t′)/δε(t) dt′.
- s_gu is 0.451, 0.469, 0.491, 0.498 at R = 3, 4, 6, 8: the weight is nearly flat.
- Late-time localization needs ε ≳ ε_c(R) ≈ ΔE/R (two-level, assuming D_gu ≈ R/2, which was **not** verified here): about 3.6 × 10⁻³ a.u. at R = 6 and 5.0 × 10⁻⁴ a.u. at R = 8. The exchange splitting, an IAS-scale quantity, sets the field amplitude that re-opens the IAS "shutter". This is a scale estimate, not a solved optimum.

#### 3.6 Answer in one paragraph

A Pontryagin-optimal field exists and is explicit. It has an exact IAS representation (3.3), but that representation is dual to the bulk coherence and the bulk dipole, so it is not independently necessary for plain dissociation yield. The IAS enters the cost itself only for localization/asymmetry objectives (3.5). The Gemini "IAS-locked field" is the zeroth-order HJB truncation, not the optimum.

### Risks and open scientific issues

- 3.3 and 3.5 hold only on the fixed plane z = 0. A driven state has a moving zero-flux surface S_AB(t); the identities do not extend to it.
- g–u derivative coupling vanishes for H₂⁺ by parity, but diagonal BO/adiabatic corrections and rotation-induced Σ–Π coupling (transverse fields) are omitted.
- The two-surface truncation excludes πu, excited σ states and ionization. Strong fields beyond ε_c may violate "non-ionizing".
- The optimum depends on the cost and is not unique (landscape traps in the finite-dimensional reduced model are likely to be absent; not shown).
- The κ-window derivation and the P_L,crit values are mine and have no independent derivation or reference.

### Requested next steps for Codex

1. **Independent derivation checks (blind first if possible, with only the definitions above):**
   - the Σ_± identity (3.3) and the sign of ε*;
   - the κ-window condition (1.3) and the P_L formula; confirm with a direct critical-point search of ρ for ψ = c_gψ_g + c_uψ_u in 3D (axis plus off-axis), including the nucleus-versus-cusp competition.
2. **Cross-check the exact solver** against Bates–Ledsham–Stewart energies, and rerun the table in 1.2 with a convergence study (NL, ξ_max, grid). Replace the hand-computed (T^g − T^u)/(−ΔE′) with a numerical derivative of the exact ΔE.
3. **Two-surface control calculation** (a first pass is done, see Part 4; remaining: convergence, independent re-implementation, more starting guesses). Original spec: exact E_g, E_u, D_gu(R), s_gu(R); solve P2 and P3 by Krotov or GRAPE with BO nuclear wavepackets. Verify S(t) against the bulk ⟨Λ|D̂|Ψ⟩ to about 1e-4; compare ε*, local control and a chirped ω = ΔE(R(t)) field per unit fluence; test whether ε* tracks Φ_IAS or ∂_zρ_ΛΨ; test ε_c(R) scaling at R = 6–10 with the exact D_gu.
4. Only after the above pass: decide whether any of this belongs in the C17 + WL15 triple stack and the site. Library and tests stay C17/WL15; Python is scratch only.

### Constraints that apply (from `AGENTS.md`)

- Nothing outward without an explicit go: no push, tag, release or upload.
- Commits are signed with no AI attribution or co-author trailers.
- Numbers on site pages come only from computations with provenance. Nothing in the Gemini answer's lab-signature section (1.2) may be published.
- Notation: calligraphic ℒ for Lagrangian densities, upright L for integrated Lagrangians, `BO` downstairs. A fixed-R mass-only model has no nuclear RDM.
- The review gate applies before any page reaches `passed`.

### Part 4: Same or different? State-wavefunction optimum vs IAS-property fields (added 2026-12-03, afternoon)

Question asked: is the optimal dissociation control determined from the state wavefunction the same as the one determined from IAS properties?

#### 4.1 Analytic answer (three cases)

- (a) **Same field**, if the IAS data are the state–costate transition density: S(t) = Im∫dR D_gu (ħ²/2m s_gu ΔE)∬_{z=0}∂_z(Λ*Ψ)dS (Part 3.3). It needs Λ, a backward propagation of the full wavefunction, plus the bulk D_gu(R).
- (b) **Different (suboptimal) field**, if only IAS properties of Ψ(t) are used (flux Φ_IAS ∝ Im(χ_g*χ_u), traction): that is local control, the HJB truncation Λ = P_uΨ. By Herring, "IAS-flux locking" and the bulk-coherence local-control field are the same function pointwise in R.
- (c) **Frequency only**, if only static R-dependent IAS properties are used: ħω(R) = ΔE(R) = (ħ²/2m s_gu)∬ψ_g∂_zψ_u dS gives the chirp but not amplitude, phase or timing.

#### 4.2 Numerical test (scratch Python, outside the library; first pass)

Files in `/home/ecbrown/.gemini/antigravity-cli/brain/0379f07f-e1e3-4b91-9c82-0173c97aa37f/scratch/`: `surfaces.py` (exact surfaces; output `surfaces.npy`, `surf_out.txt`), `control.py` (propagation, GRAPE/PMP, local control, chirp; output `control_out.txt`, `control_results.json`, `eps_opt_lam*.npy`), `ias_check.py`, and `h2plus_check.py` (the exact solver they import). Run with the `v/` venv; set `OMP_NUM_THREADS=1` for `control.py`.

Model:
- Exact clamped-nucleus surfaces V_g, V_u (total, including 1/R), μ_gu = ⟨ψ_g|z|ψ_u⟩, s_gu, the plane integral F(R) = ∬ψ_g∂_zψ_u dS and ΔE, on 18 R points in 0.8–14 (cubic splines; beyond 14 the surfaces use −2.25/R⁴ shifted to match and μ = μ(14) + (R−14)/2). Surface check: V_g(2) = −0.602634, V_u(2) = −0.167534; ⟨ψ_g|ψ_g⟩ = 1.0000002; **max |F/(2 s_gu ΔE) − 1| = 7.1 × 10⁻⁴** over the grid (Herring identity, plane integral vs gap).
- μ_gu is below R/2 at large R: 6.9765 at R = 14, 3.9259 at R = 8 (about 2 % low at R = 8). The ε_c ≈ ΔE/R estimate in Part 3.5 used R/2.
- 1D nuclear grid R ∈ [0.8, 40], N = 1536, reduced mass 918.076, Strang split operator, Δt = 0.5, T = 800 a.u., piecewise-constant control per step, H = [[V_g, −εμ],[−εμ, V_u]] + T_R, bound |ε| ≤ 0.1 a.u. Initial state: the v = 0 level of V_g (E₀ = −0.597399, i.e. D₀ = 0.0974 E_h, ⟨R⟩ = 2.0633).
- Yield P = population at R > 10 at T. Fluence F = ∫ε²dt. Objective J = P − λF. Field-free yield 7 × 10⁻¹².
- PMP/GRAPE uses the exact discrete adjoint of the split-operator step (central differences for dP/dε), L-BFGS-B, 120 iterations, started from the best-J chirp pulse. Fields compared at the same λ:
  - **PMP optimum** (state + costate).
  - **Chirp, IAS-static**: Gaussian envelope (τ ∈ 5…120, A ∈ 0.002…0.08, t₀ = 150), instantaneous frequency ΔE(R_c(t)) along the classical trajectory on V_u.
  - **Local control, state-only coherence (= IAS flux)**: ε = −k∫μ Im(χ_u*χ_g)dR, clipped, seeded with ε = 10⁻³ for six steps; k ∈ {0.003…1}, clip ∈ {0.02, 0.05, 0.1}.

Results (J = P − λF):

| λ | J PMP | (F, P) PMP | J best chirp | J best local control |
|---|---|---|---|---|
| 0.1 | 0.9676 | (0.2815, 0.9957) | 0.8509 | 0.5421 |
| 0.3 | 0.9170 | (0.2335, 0.9870) | 0.7605 | 0.5068 |
| 1.0 | 0.7990 | (0.1492, 0.9483) | 0.5500 | 0.3881 |
| 3.0 | 0.5705 | (0.0921, 0.8467) | 0.3640 | 0.0488 |
| 10.0 | 0.1700 | (0.0344, 0.5135) | 0.0604 | −0.0000 |

For example at λ = 1 the PMP field gives P = 0.948 at F = 0.149, against P = 0.714 at F = 0.164 for the best chirp.

Implementation checks of the PMP/IAS representation (these validate the code and the Part 3.3 identity, not the physics):
- At the optimum, ε* = S/λ holds to 0.3–2.8 % on interior (non-bound) samples; no samples were at the bound. The unpenalized gradient/(2Δt) agrees with the costate S(t) to 0.3–0.4 %.
- S computed from the plane integral and Herring (S_IAS = −Im∫μ Σ_± F/(2 s_gu ΔE)dR) vs the bulk ⟨Λ|D̂|Ψ⟩: relative difference 2.0–2.6 × 10⁻⁵ at λ = 0.1, 1, 10 (R ≤ 14, log-interpolated F and ΔE). So the Part 3.3 representation is numerically exact to the Herring residual.
- The mutual-flux combination ∫μ Im(ξ_g*χ_u − ξ_u*χ_g) differs strongly from S: correlation with S is −0.02, −0.02, −0.22, −0.41 and −0.82 at λ = 0.1, 0.3, 1, 3, 10, and the relative L2 difference |S − S_flux|/|S| runs from 2.7 (λ = 10) up to 2 × 10³ (λ = 0.1). The IAS flux of the true costate is **not** the switching function; the density-gradient form ∂_z(Λ*Ψ) is.

**Correction after a solver fix (same day).** The first surface grid used a root-finder shooting range ξ_max = 12, which was too short at small R (see 5.3). Regenerating `surfaces.npy` with ξ_max = 40 changed V_u by 2.2 × 10⁻² at R = 0.8, 3.5 × 10⁻³ at R = 1.0, 1.2 × 10⁻⁵ at R = 1.5 and by ≤ 2 × 10⁻⁸ at R ≥ 2 (V_g by ≤ 6.5 × 10⁻⁵). The whole control comparison was rerun on the corrected surfaces (`control_out.txt`; the first run is kept as `control_out_xmax12.txt`, `surfaces_xmax12.npy`). The table above is from the first run; the rerun differs by at most 4 × 10⁻⁴ in J: J_PMP = 0.9675, 0.9170, 0.7991, 0.5705, 0.1700; best chirp 0.8509, 0.7605, 0.5501, 0.3640, 0.0604; best local control 0.5421, 0.5069, 0.3882, 0.0492, 0.0000 at λ = 0.1, 0.3, 1, 3, 10 (λ = 1: F = 0.1490, P = 0.9481). The PMP check |ε − S/λ|/|ε| in the rerun is 0.3–2.8 %, the S_IAS vs S_bulk difference is 2.0–2.6 × 10⁻⁵, and the correlations of S with S_flux are unchanged to 3 digits (−0.02, −0.02, −0.22, −0.41, −0.82). The conclusions in 4.3 stand.

#### 4.3 What this supports and what it does not

Supports (for this model, one run each):
- The exact state+costate IAS representation reproduces the PMP field (case a).
- The state-only IAS-flux field (local control, case b) and the static-chirp field (case c) are both clearly worse than the PMP optimum at every λ tested, and local control is worst. This is consistent with the Part 3 expectation that the IAS data of Ψ alone carry no future-cost information.

Does **not** show:
- That the PMP optimum is global: it was started from the best chirp, L-BFGS ran 120 iterations, and only one starting guess was used per λ.
- That the baselines are best-possible members of their families (coarse grids in τ, A, k, clip; fixed t₀ = 150; chirp from the classical trajectory only).
- Convergence in Δt (0.5), grid (1536 points to R = 40), surface interpolation (18 points; large-R spline behavior of V_g, V_u, μ, s_gu), the yield window (R_c = 10, T = 800), or the bound.
- Anything beyond the g–u two-surface truncation: no ionization, no πu, no rotation, no HD⁺ (where the g–u derivative coupling is nonzero).

#### 4.4 Handoff requests specific to Part 4

1. Independently re-implement the propagator and the discrete adjoint; check the gradient against finite differences of J for a handful of control samples.
2. Convergence study: Δt = 0.25, N = 3072 with R_max = 60, more R points (especially 8–14), T = 1200, R_c = 8 and 12, and several random and structured starting guesses per λ. Report whether the PMP optimum changes and whether any baseline improves.
3. Tune the local-control family (state-dependent gain, delayed seeding, Lyapunov variant) and the chirp family (t₀, pulse area and chirp rate) before concluding the ordering PMP > chirp > local control.
4. Cross-check the Part 3.3 identity and the S vs S_flux difference with an exact derivation, blind first. Include the sign of D̂ and the Σ_± versus mutual-flux distinction.
5. Decide whether this belongs in the C17 / WL15 stack. Nothing here is library-ready.

### Part 5: Does Ψ_chem determine the IAS, and do the IAS plus ℒ_chem determine Ψ_chem? (added 2026-12-03, late afternoon)

Scope: H₂⁺ in the clamped limit (one electron, parametric R), with remarks on the full ℒ_chem state. ℒ_chem is read as the repo's Dirac–Maxwell ledger (`reviews/lchem.md`). "IAS with all ℒ_chem terms" was analysed under three readings: (R1) the IAS plus integrated basin terms (N, L(Ω), K, G, V, multipoles); (R2) the IAS plus the local fields of all terms restricted to the surface (Cauchy-type data); (R3) the IAS plus ℒ_chem as the equations of motion (the Hamiltonian). "Unique" means up to global phase and gauge. All of this is analytic except the two checks in 5.3.

#### 5.1 Q1: does Ψ_chem(t) determine IAS(t)? Yes, as a map, with caveats

- IAS(t) = separatrix of ∇ρ(·,t) (or of Γ_MC at finite mass, or Γ_e = ψ†ψ in the relativistic electron sector). It is a functional of a one-body marginal of |Ψ_chem|², and is invariant under phase and gauge.
- The normal velocity u_n follows from differentiating ∇ρ·n = 0 in time with ∂_tρ = −∇·j. So Ψ(t) plus ℒ_chem fixes both IAS(t) and u_n(t).
- Caveats:
  1. Nodal or degenerate ρ. For 1σ_u, ρ_u = 0 on the whole midplane, so the surface is a non-isolated minimum set and is not determined by an isolated BCP.
  2. The surface depends on which field defines it. At finite mass, ρ_e and Γ_MC give different surfaces (see `MASS_RESPONSE_HANDOFF.md`).
  3. The Reynolds condition (j − ρu_S)·n = 0 alone does not select a surface, since every material surface satisfies it. The instantaneous ∇ρ·n = 0 condition is what defines it.

#### 5.2 Q2: do the IAS and ℒ_chem determine Ψ_chem? No in general; one exact positive case

| Data | Determines Ψ? |
|---|---|
| IAS geometry only | No |
| IAS + finite regional integrals (R1) | No |
| IAS + H, stationary nodeless one-electron (R3) | Yes (Neumann argument below) |
| IAS + local fields on S, known H (R2) | Yes up to global phase, in principle; ill-posed |
| IAS(t) + H, time-dependent | No (needs j) |
| Full Ψ_chem (finite-mass nuclei, spin, photons, many-body) | No |

- **(R1) No.** All σ_g and σ_u states, for every R and any parametric vibrational weighting, share the flat midplane z = 0. A finite list of regional integrals cannot fix an infinite-dimensional state. Time-reversal partners (Ψ and Ψ*; πu m = ±1) share ρ, IAS, σ, G and K; they differ only in current-odd terms, which matter only when A or B is present.
- **(R3) Yes for stationary, nodeless, one-electron states.** For real ψ > 0, ∇ρ·n = 0 implies ∂_nψ = 0 on S. Then ψ restricted to each basin is a positive Neumann eigenfunction of H on that basin, hence its lowest, and unique up to scale. Self-consistency requires the two basin Neumann ground energies to be equal, which is how the IAS fixes E.
  - Check: ψ_g restricted to z > 0 is the lowest Neumann state; ψ_u is the lowest Dirichlet state.
  - Ground states give ψ = √ρ already, so the IAS adds nothing there.
  - Excited g states are higher Neumann states of the same plane, so the plane alone does not name the state. The full critical-point graph is also needed.
- **(R2) Yes for one electron with known H, up to global phase, in principle.** The data ρ|_S, ∂_nρ|_S (= 0 on the IAS) and j|_S give Ψ|_S and ∂_nΨ|_S. Unique continuation then fixes Ψ off the surface. The problem is severely ill-posed (logarithmic stability) and the data must be compatible.
  - At nodes the phase is undefined, so second-order terms are needed; σ_zz = −G supplies |∂_nψ| on the u-state nodal plane.
  - Stationary case: expected from Jerison–Kenig for Coulomb potentials (1/r ∈ L^{3/2}_loc in 3D); this was recalled, not checked.
  - Time-dependent case: needs Cauchy data on S(t) over a time window. This is an expectation only; I did not verify the unique-continuation theorem for it.
- **Time-dependent, IAS plus H only: no.** ∂_nρ = 0 carries no phase information and Ψ is complex. This agrees with Part 4: the IAS data of Ψ alone cannot reproduce the PMP field without the costate.
- **Full Ψ_chem: no.** The IAS is a 2D slice of a one-body marginal and cannot fix a joint nuclear wavepacket, spin sector or photon state. At best multicomponent Runge–Gross-type results need all species densities plus an initial state. I did not construct an explicit HD⁺ counterexample.

#### 5.3 Numerical checks (scratch Python, outside the library)

Files in `/home/ecbrown/.gemini/antigravity-cli/brain/0379f07f-e1e3-4b91-9c82-0173c97aa37f/scratch/`: `neumann_check.py` and `tr_check.py` (run with the `v/` venv).

**Neumann/Dirichlet half-space test (independent of separation of variables).**
- Method: Rayleigh–Ritz on the half-space η ∈ [0,1], with basis e^{−αx}L_p(2αx)·P_q(2η−1), α = R/2, P = 26, Q = 12 (351 functions after orthogonalization), exact polynomial-times-exponential quadrature. The Neumann boundary condition is natural (not imposed); the Dirichlet case uses Q_q − Q_q(0).
- Results (electronic energies):

| R | E_Neumann (var.) − E_g (exact) | E_Dirichlet (var.) − E_u (exact) | max\|∂_ηψ\|/max\|ψ\| on plane |
|---|---|---|---|
| 2 | −5.6 × 10⁻¹² | −1.9 × 10⁻⁸ | 3.2 × 10⁻⁴ |
| 4 | +5.2 × 10⁻¹² | +3.8 × 10⁻¹² | 1.1 × 10⁻³ |
| 8 | +1.7 × 10⁻¹¹ | +1.7 × 10⁻¹¹ | 4.8 × 10⁻³ |

- The variational Neumann ground energy equals E_g (so ψ_g|z>0 is the lowest Neumann state) and the Dirichlet one equals E_u, both to about 1e-11 except one small outlier. The R = 2 Dirichlet value lies 1.9 × 10⁻⁸ below the "exact" E_u, which a variational bound cannot do; this points to the exact shooting solver at R = 2, not to the half-space test, and was not resolved.
- Natural-boundary residual on the plane ≤ 0.5 %, as a ratio of maxima (basis truncation).
- **R = 2 outlier resolved.** The 1.9 × 10⁻⁸ discrepancy was the exact solver's shooting range, not the half-space test. Re-solving E_u(R = 2) with ξ_max = 25, 30 (ODE rtol 1e-13, start offset 1e-8, Legendre basis 60 or 90, DOP853 or Radau) gives −0.6675343922 in every case, equal to the half-space variational value; E_g = −1.1026342145 in every case. With ξ_max = 12 the root was −0.6675343736. At smaller R the same truncation is far larger (E_u error 1.2 × 10⁻⁵ at R = 1.5, 3.5 × 10⁻³ at 1.0, 2.2 × 10⁻² at 0.8; E_g error 6.5 × 10⁻⁵ at 0.8). `h2plus_check.py` now uses ξ_max = 40 in the root finder; Part 2 numbers (R ≥ 3) are not affected at the digits quoted.

**Time-reversal-partner test (symbolic, field-free).**
- ψ = (x ± iy)(e^{−r_A} − e^{−r_B})e^{−(x²+y²)/3} at R = 2, evaluated at one point: ρ, σ_ij, G and K are identical for the two partners (differences exactly 0.0); j(+) = −j(−) exactly, e.g. j(+) = (0.01379, 0.02429, 0) and j(−) = (−0.01379, −0.02429, 0).
- Not tested: the A and B coupling terms, a finite-field state, or HD⁺.

**Plane-shift (Neumann-bracketing) test: done.** For a cut z = z₀, let Ω^± be z ≷ z₀ and E_N^± the lowest Neumann eigenvalue of H on Ω^±. Rayleigh–Ritz in prolate-spheroidal coordinates (Ω^± ⇔ η ≷ 2z₀/(Rξ); 25 × 15 basis; `plane_shift.py`). Bracketing says E_g ≥ min(E_N^+, E_N^-) for every cut, with equality iff ∂_nψ_g = 0 on the cut. Results:
- R = 4 (E_g = −0.7960848837): z₀ = ±0.06 gives min = −0.7985015693, E_g − min = +2.4 × 10⁻³; z₀ = ±0.5 gives +2.6 × 10⁻²; z₀ = ±1.5 gives +1.1 × 10⁻¹. At z₀ = 0, E_N^± = −0.7960848825 (E_g − min = −1.2 × 10⁻⁹, a variational excess), E_N^+ − E_N^- = 3 × 10⁻¹⁴.
- R = 8 (E_g = −0.6275703886): z₀ = ±0.12 gives +3.9 × 10⁻⁴; ±1.0 gives +6.9 × 10⁻³; ±3.0 gives +1.2 × 10⁻¹. At z₀ = 0, E_g − min = −1.7 × 10⁻¹¹ and E_N^+ − E_N^- = 1.7 × 10⁻¹⁴.
- The sign of E_N^+ − E_N^- flips only at z₀ = 0, and min(E_N^+, E_N^-) is largest there, equal to E_g.
- So the IAS is the cut that maximizes min(E_N^A, E_N^B), and the two basin energies are equal exactly there. This is the numerical form of "the IAS fixes E". Tested for the planar cuts z = z₀ only, not for curved cuts.

#### 5.4 Handoff requests specific to Part 5

1. Blind derivation checks: the Neumann argument (positivity, ground-state property, equal-energy self-consistency), and the unique-continuation claims for the stationary and the time-dependent Cauchy problem, stating the exact hypotheses.
2. (Done: plane-shift test, above.) Extend it to curved cuts: show that no curved cut gives a larger min(E_N^A, E_N^B) than the planar IAS.
3. (Done: the R = 2 E_u mismatch was the ξ_max = 12 truncation.) Rerun the Part 2 table (R = 3–8) with ξ_max = 40 as a convergence check.
4. Construct an explicit H₂⁺ / HD⁺ nonBO example of two distinct Ψ_chem with the same Γ(r,t) and IAS (or show none exists in a stated sector).
5. State which definition of IAS(t) (instantaneous gradient vs Reynolds material surface) the site and library will use, and keep the other out of any "uniqueness" statement.

### Part 6: The Part 5 questions repeated for every quantum particle of H₂⁺ (added 2026-12-03, evening; analytic only)

Question: for each quantum constituent of H₂⁺ in the full non-BO ℒ_chem description, (Q1) does the state determine that species' IAS, and (Q2) do the species' IAS plus ℒ_chem determine the state? Species: the electron (nonrelativistic Pauli and relativistic Dirac), the two protons (identical fermions, spatial exchange tied to nuclear spin and rotation), the nuclear spins, the photon/Maxwell field, and the joint three-body state. Notation as in `MULTICOMPONENT_HANDOFF.md`: ρ_s^(1) species marginals, Γ_MC = Σ_s (m_e/m_s)ρ_s^(1) ≥ 0, Γ_e = ψ†ψ. This part is analytic. **No new numerical check was run;** the only numerical support is Part 5 (electron, clamped limit) and the HD⁺ numbers already in `MASS_RESPONSE_HANDOFF.md`.

#### 6.0 A frame is required for any species IAS

H₂⁺ is translation- and rotation-invariant. For a total-momentum eigenstate, one-body marginals in the laboratory frame are uniform, and for J = 0 every body-fixed marginal averaged over orientation is isotropic about the center of mass. So a lab-frame "IAS" does not exist. All species IAS below mean body-fixed (internuclear-axis) conditional or marginal densities, as in `MASS_RESPONSE_HANDOFF.md`. The map from Ψ to these densities integrates out the orientation (and other coordinates), so it is many-to-one even before any IAS is taken.

#### 6.1 Per-species answers

| Species | Field defining its IAS | Q1: state → IAS | Q2: IAS + ℒ_chem → state |
|---|---|---|---|
| Electron (Pauli) | ρ_e(r) or conditional ρ_{e∣R}; Γ_MC at finite mass | Yes, as a functional of the body-frame marginal. In H₂⁺ the g state is exchange-symmetric, so the surface is the flat midplane at any mass (z_BCP = 0 to roundoff per `MASS_RESPONSE_HANDOFF.md`); it carries no mass information. | Clamped limit: yes for stationary nodeless states (Part 5, Neumann). Finite mass: not established; see below. |
| Electron (Dirac) | Γ_e = ψ†ψ (plus the Compton skin) | Yes. Nodes of Γ_e give degenerate surfaces. | The 16 bilinear covariants determine a Dirac spinor pointwise up to a phase (Crawford; Takabayasi–Hestenes). The IAS alone does not; the full local covariants do pointwise, but on S only they give the spinor on S, and continuation off S is the Part 5 (R2) problem. |
| Proton(s) | ρ_p^(1) (trace 2, identical, no A/B labels); for HD⁺, ρ_H and ρ_D separately | Yes in the body frame. In the BO-product limit the nuclear marginal is χ(R)²; v = 0 is one nodeless basin, so the IAS is empty. | No. The IAS (midplane between the proton peaks) leaves vibration, rotation and the nuclear-spin sector undetermined. In the exchange-odd sector ρ vanishes on the exchange surface, so the IAS is a degenerate nodal set (like 1σ_u). |
| Nuclear spin (I = ½ each) | None of its own: a scalar density is spin-blind. Spin/magnetization densities exist but define no IAS in the repo's scalar sense. | The IAS depends on spin only through the exchange symmetry of the spatial part (ortho/para, J parity). | No. The spin sector is not visible to the IAS beyond the nodal-plane effect above. |
| Photon / Maxwell field | None. Photons have no position-space probability density. | Not applicable. The longitudinal Coulomb field is fixed by the matter charge densities (Poisson), so it adds no independent data; the transverse radiation field affects the matter IAS only through dynamics (retardation, back-reaction, O(α)). | No. The transverse radiation-field state is independent of the matter IAS. The field enters the ℒ_chem terms on S through the Maxwell-stress flux. |
| Joint (e, p, p) state | Zero-flux hypersurface Σ of |Ψ|² in configuration space | Yes. | Stationary nodeless one-state case: yes, in configuration space (Neumann argument below). Time-dependent: needs Cauchy data on Σ(t). |

- **Why the electron Q2 result does not carry over to finite mass.** In the exact-factorization form Ψ = χ(R)Φ_R(r), Φ_R obeys an equation containing ∂_RΦ terms (non-adiabatic coupling), not a Schrödinger problem in r at fixed R. So the Part 5 Neumann argument is established only in the clamped limit. I did not derive a finite-mass Neumann statement for Φ_R.
- **Why the joint-space case works.** For a nodeless real stationary Ψ (lowest state in its symmetry sector), ∇_q|Ψ|²·n = 0 on Σ gives ∂_nΨ = 0 there, so Ψ restricted to each side is the lowest Neumann eigenfunction of the full H_chem (all species' kinetic terms) on that side, unique up to scale, and the two sides' energies are equal. Per-species 3D IAS data are not enough, because ∂_nρ_s = 0 for a marginal does not imply ∂_nΨ = 0 for the joint state (the marginal sums over the other coordinates). It carries over only when Σ is a cylinder over a 3D surface, as it is for the BO-product state where Σ ⊇ {z = 0} × R.
- **Identical protons.** Full antisymmetry (spatial ⊗ spin) selects the exchange-even spatial sector for nuclear-spin singlets (para, even J) and exchange-odd for triplets (ortho, odd J). In the exchange-odd sector ρ_joint = 0 on the exchange surface, so the nodeless-Neumann argument holds only within the fundamental domain with Dirichlet data on that surface.
- **Multicomponent Hohenberg–Kohn.** Species-density theorems need external potentials; a self-bound molecule has none. I did not verify any multicomponent theorem that fixes Ψ from species densities for Coulomb-bound systems in a body frame. Open.

#### 6.2 What is established and what is not

- Established (analytic): the frame requirement (6.0); electron IAS flatness for the H₂⁺ g state by exchange symmetry (cited from `MASS_RESPONSE_HANDOFF.md`, which reports it computed); the joint-space Neumann argument for a nodeless real stationary state; the cylinder condition.
- Established numerically (earlier, clamped limit only): Part 5.3 (Neumann/Dirichlet test, time-reversal partners) and the plane-shift test.
- Not established: any finite-mass electron Q2 statement; any species-resolved numerical test; the Dirac-sector claims beyond the cited bilinear-covariant theorem; the multicomponent uniqueness theorem; the photon-sector statements beyond standard facts.

#### 6.3 Handoff requests specific to Part 6

1. Blind derivation checks: the joint-space Neumann argument (positivity of the lowest state in the stated sector, cylinder condition, equal-energy self-consistency), and the claim that ∂_nρ_s = 0 for a marginal does not give ∂_nΨ = 0.
2. Compute the J = 0 non-BO H₂⁺ and HD⁺ states (the `rfwb` research solver stores the full three-body coefficients) and test the joint-space bracketing: for cuts z = z₀ applied at all R, check that min(E_N^+, E_N^-) is maximal at the zero-flux hypersurface of |Ψ|²; for HD⁺ the optimal cut is expected to shift with mass (compare with the −4.13 × 10⁻⁴ bohr BCP shift in `MASS_RESPONSE_HANDOFF.md`).
3. Compute and compare the species IAS for the same state: ρ_{e|R}, ρ_e, ρ_p (body frame), and Γ_MC. Report which differ and by how much.
4. Test the exact-factorization electronic equation for a real stationary H₂⁺ J = 0 state: determine whether Φ_R satisfies a Neumann relation on the midplane and what replaces the Schrödinger eigenproblem.
5. State explicitly in the site and library which frame (Eckart, internuclear axis, or the research code's midpoint-electron convention) every species IAS uses.

### Part 7: Is the IAS information-reducing with no value beyond QTAIM? (added 2026-12-03, evening; assessment plus one new check)

The maintainer's concern: the IAS is a many-to-one function of the state, so it may have no value beyond existing inside QTAIM. Assessment for H₂⁺ (one electron, clamped), from Parts 4–6 and one new numerical check.

#### 7.1 What supports the concern (all from this handoff)

- The IAS does not determine the state (Parts 5 and 6; example: Ψ and Ψe^{iκz} share ρ and the IAS at t = 0).
- The IAS representation of the optimal-control switching function (Part 3.3) is an exact rewrite of a bulk quantity via Herring, verified to 2 × 10⁻⁵; it adds no information. IAS-only fields (local control, static chirp) did worse than the PMP optimum at every penalty tested (Part 4).
- The Gemini answer's lab-signature claims were unsupported or quantitatively wrong (Part 1).
- For homonuclear H₂⁺ the IAS is the bisecting plane by symmetry, identical to a Voronoi cut. H₂⁺ therefore cannot show any advantage of the IAS over a trivial partition.

#### 7.2 What does have content (one electron, ground state, planar cuts only)

- **Variational characterization independent of QTAIM.** By Neumann bracketing, E_g ≥ min(E_N^A, E_N^B) for every cut, with equality only on the zero-flux plane (Part 5.3, R = 4 and 8). The IAS is the cut that maximizes the smaller basin Neumann ground energy, i.e. the optimal decoupling cut.
- **The cusp slope equals the integrated IAS traction.** Shape derivative (Hadamard) of the Neumann energy with ∂_nψ = 0 on the IAS gives dE_N^±/dz₀ = ∓ T_zz^g / N(Ω_B), with T_zz^g = ∬(V − E)ρ dS + ½∬|∇_⊥ψ|² dS (the Part 1.2 form) and N(Ω_B) = ½. So a cut misplaced by δ costs |δ|·T_zz^g/N(Ω_B) = 2|δ|T_zz^g in the Neumann lower bound. Numerical check (`slope_check.py`; (E_g − E_N^+)/z₀ and (E_N^- − E_g)/z₀ at z₀ = 0.005):
  - R = 4: 0.038914 and 0.038671 (mean 0.038793) vs 2T_zz^g = 0.038788.
  - R = 8: 0.002987 and 0.002964 (mean 0.002976) vs 2T_zz^g = 0.002976.
  - The two one-sided slopes converge to 2T_zz^g as z₀ → 0 (z₀ = 0.02, 0.01, 0.005).
  So the IAS normal stress has a definite meaning beyond QTAIM bookkeeping: the stiffness with which the optimal partition is selected.
- **Discrete classification.** The existence or loss of the IAS in a driven state is a sharp event with a computed threshold, P_L,crit ≈ 0.083, 0.046, 0.011, 0.0018 at R = 3, 4, 6, 8 (Part 1.3). This is a compressed order parameter, but the same threshold can be computed from Ψ directly.
- **Cheap, size-extensive partition for many-electron systems.** This is where the usual value claim lives. It cannot be tested on H₂⁺ and was not tested here.

#### 7.3 What would test the value claim

1. Use a case where the IAS differs from a trivial cut: a one-electron heteronuclear system (HeH²⁺ clamped, Z = 2 and 1). The IAS is curved there. Test whether it is the maximin cut among all cuts (not only planes), and whether the cusp-slope identity ∓T_zz/N generalizes to a curved surface (∬ over S of the normal stress).
2. For an N-electron system, test whether IAS-derived subsystem energies give a tighter bound or a more transferable quantity than Voronoi, Hirshfeld or fixed-plane partitions.
3. Define a sufficiency test: a task (a bound, a transferable property, a response) where an IAS-derived quantity predicts the answer with less information than Ψ, and compare against alternative partitions.

#### 7.4 Limits

Everything in 7.2 is one electron, the ground state, and planar cuts, with variational (not exact) half-space energies of about 1e-9 accuracy. The Hadamard formula is quoted from memory and is supported here only by the two numerical checks above. Nothing has been reviewed.

---

## Part 9: Open-atom Mori-Zwanzig

**Open-atom Mori–Zwanzig / QTAIM handoff**

*Merged from `OPEN_ATOM_MORI_ZWANZIG_HANDOFF.md` on 2026-12-11. The file was untracked and is on no branch.*

**Date:** 2026-12-03  
**Status:** research goal paused; no calculation is running.  
**Scope:** Direction 1, testing whether QTAIM-defined atomic observables support a useful open-system memory model. The Au₂₀/thiol/STM message was sent in the wrong window and is on hold; it is outside this handoff.

### Objective

Develop a defensible path from QTAIM's spatially defined open atoms to a reduced dynamical model under the full chemical Lagrangian. The first question is narrow: can a Mori projection built from an explicit basin observable and its conjugate response reconstruct a reference correlation or response, and does that reduction later predict a chemical outcome better than standard baselines?

Keep three claims separate:

1. **Formal identity:** Mori–Zwanzig gives an exact projected equation once the microscopic generator, state or ensemble, inner product, resolved observables, and projector are specified.
2. **QTAIM-specific calculation:** the basin makes the population/current observable spatially concrete. Its surface-current representation and finite-basis error must be validated independently.
3. **Chemical usefulness:** a memory model matters only if it predicts held-out response or fragmentation better than energy, dipole, and nuclear-flux baselines.

The exact identity and the continuity equation are not themselves new QTAIM causal laws. A moving IAS, a delocalization index, or an `A → B → A` interpretation does not automatically supply the memory kernel. FFLUX is not established as the Markovian limit of Mori dynamics; treat it as a separate static IQA force-field comparator. AOC remains a proposed transferable-subsystems engine whose atoms are QTAIM atoms.

### Current rung and numerical status

The exploratory research calculation is clamped-nuclei H₂⁺ at fixed `R = 2 bohr`, in a field-free, finite-basis canonical ensemble. The reference basin is the symmetry half-space and

```text
q = N_A − 1/2
```

The scalar Mori kernel reconstructs its same-basis equilibrium autocorrelation. A joint `(q, μ_z)` projection also reconstructs the direct finite-basis q–dipole response and passes a weak-field comparison against retained-space CF4 propagation. These are internal consistency checks, not basis convergence, independent wavefunction validation, or a chemical prediction.

Key diagnostics recorded in the current handoff and audit:

- Scalar direct-spectral/Volterra autocorrelation maximum residual: `1.933e−5`.
- Surface-current versus represented `i[H,q]` relative residual: `0.818` unweighted and `0.170` in the Kubo–Mori-weighted norm. This remains a material unresolved mismatch.
- The 48-state cutoff retains `99.888%` of scalar q covariance, yet its kernel differs from the 63-state result by `35.4%` RMS. Covariance or correlation agreement alone does not establish kernel convergence.
- Joint `(q, μ_z)` response reconstruction error: `1.55e−5` relative RMS; the direct response versus weak-field CF4 check is about `9.3e−7` relative RMS in the same finite model.
- The 48-state joint projection retains `99.9835%` of covariance and closely tracks the response, while its kernel differs by `49.4%` RMS from the 63-state kernel. The two-state joint covariance is rank-deficient.

All cutoffs above are active-state truncations inside one finite basis, not a basis-convergence sequence. A q-only projection also is not a field-response model: a longitudinal electric field couples to the total dipole, so the resolved observable set must include `μ_z` for that question.

### First work on resume

Resolve and characterize the current/commutator mismatch before adding moving basins or more degrees of freedom:

1. Verify operator sign, units, normalization, basin orientation, and the current convention at the matrix-element level.
2. Vary basis size/quality, electronic-state coverage, and surface quadrature independently. Do not describe an active-state cutoff as basis convergence.
3. Compare the independently integrated surface-current matrix with the projected commutator, including both raw and Kubo-weighted residuals. In a truncated basis, `Π[H, Θ]Π` need not equal `[ΠHΠ, ΠΘΠ]`; diagnose that projection defect rather than forcing equality.
4. Inspect which transitions dominate the residual and the scalar/vector kernels. Establish convergence of the kernel itself and of the target response, not just the q covariance.
5. Obtain independent mathematical and numerical review before interpreting the finite-basis surface current as a validated QTAIM memory channel.

Only after this fixed-reference rung is understood:

6. Derive moving-IAS kinematics, Reynolds transport, and time-dependent/nonlinear projector terms, including the surface-sweep term. Do not reuse the stationary equilibrium FDT unchanged for driven dynamics.
7. Add nuclear `R, P` variables and finite-mass H₂⁺/HD⁺ only after declaring whether the IAS comes from a conditional electronic density, a marginal density, or a multicomponent field. Compare QTAIM flux integrals with independently computed charge-resolved fragments, keeping ionization separate.
8. Test out-of-sample prediction against energy, dipole, and nuclear-flux baselines. Only a demonstrated predictive increment supports a chemical-impact claim.

### Implementation and performance boundary

The present Mori work is a Python research prototype in the separate RFwB worktree. It is not a QTAIM library capability. Do not port it into the library until the observable, equations, numerical convergence, and independent validation are settled.

Any capability that is promoted into QTAIM must follow the repository contract: portable C17, reentrant and thread-safe state, OpenMP over pure kernels, deterministic fixed-order reductions, and matching native Wolfram Language and WL+C behavior. Use the user's available cores for independent work when useful, while avoiding nested OpenMP/BLAS oversubscription; preserve serial/threaded numerical agreement. Keep exploratory implementations in the research worktree.

### Site and publication status

The research article `research-ga-graphics-reconstruction` has been narrowed to describe moving-basin MZ as a proposal and to remove the unsupported FFLUX-limit implication. Its manifest is `awaiting_review`; the edited source has not passed the independent mathematics, data, and citation review required by `AGENTS.md`. The existing `docs/` output is older than that source. Do not mark the article passed, rebuild for release, publish, push, or upload until the review and explicit authorization requirements are met.

The long-term goal is to implement justified QTAIM capabilities and publish reviewed explanations. The immediate status is paused; this handoff records what to resume and does not authorize outward publication.

### Primary working files

- Repository claim audit and derivations: [CAUSAL_QTAIM_BRIEF_AUDIT.md](CAUSAL_QTAIM_BRIEF_AUDIT.md), especially “What Direction 1 could credibly become” and “Required derivations before claiming a theorem.”
- Repository status summary: [HANDOFF.md](#part-10-architecture-and-earlier-checkpoints), current implementation update.
- Field and dissociation context: [FIELD_RESPONSE_HANDOFF.md](#part-4-field-response) and [IAS_CONTROL_HANDOFF.md](#part-7-h2-dissociation-control-and-the-internuclear-plane).
- Exploratory H₂⁺/HD⁺ finite-mass context for a later rung: [MASS_RESPONSE_HANDOFF.md](#part-5-h2-and-hd-finite-mass-response).
- Research implementation and run record: [`h2p_mori_kernel.py`](/home/ecbrown/src/rfwb-open-atom-mori/tools/research/h2p_mori_kernel.py) and [detailed calculation handoff](/home/ecbrown/src/rfwb-open-atom-mori/docs/status/handoff-2026-12-03-open-atom-mori.md).
- The research script currently pins BLAS/OpenMP to one thread for its recorded run. Revisit parallel execution only with a measured plan that avoids oversubscription and checks numerical agreement; no computation was launched while writing this handoff.
- Primary framework sources: Zwanzig, *J. Chem. Phys.* **33**, 1338 (1960), [doi:10.1063/1.1731409](https://doi.org/10.1063/1.1731409); Mori, *Prog. Theor. Phys.* **33**, 423 (1965), [doi:10.1143/PTP.33.423](https://doi.org/10.1143/PTP.33.423). See the audit for the QTAIM-specific assumptions and additional prior art.

### Worktree note

At handoff time, the repository already had modifications in `AGENTS.md`, `FIELD_RESPONSE_HANDOFF.md`, `HANDOFF.md`, `reviews/research-ga-graphics-reconstruction.md`, `site.json`, and `site/articles/research-ga-graphics-reconstruction.html`, plus untracked `CAUSAL_QTAIM_BRIEF_AUDIT.md`, `IAS_CONTROL_HANDOFF.md`, and `IAS_OPTIMAL_CONTROL_HANDOFF.md`. Those changes were present before this file was written; preserve them and inspect their diffs before editing or cleaning the tree.

---

## Part 10: Architecture and earlier checkpoints

**`QTAIM` Architecture, Zero-ODE Solvers, & Dirac–Maxwell Subsystem Horizon Handoff**

*Merged from the previous `HANDOFF.md` on 2026-12-11. `AGENTS.md` asks agents to read this part with `CONVENTIONS.md` before changing public structs, the `G_{4,4,0}` algebra or zero-flux horizon articles. Its own text marks the v1.4.0 and v1.5.0 sections as historical. The four Mori-Zwanzig bullets in its first section were added in this checkout.*

### Current implementation update (2026-12-03)

- The open-atom Direction 1 study now has a separate RFwB research worktree and an exploratory fixed-reference H₂⁺ Mori kernel at `R = 2 bohr`. The scalar kernel reconstructs the direct finite-basis equilibrium q autocorrelation to `1.93e-5`; the surface-current/`i[H,q]` mismatch is `0.170` in the Kubo–Mori-weighted norm (`0.818` unweighted), so the boundary-current interpretation is not yet converged. A spectral cutoff recovers `99.888%` of q covariance with 48 states but still has a `35.4%` scalar-kernel RMS difference from all 63 states. A joint (q, μ_z) vector Mori projection reconstructs the q–dipole response with `1.55e-5` relative RMS error; the direct response agrees with full retained-space CF4 propagation at about `9.3e-7` relative RMS for weak pulses in this same basis. These are consistency checks, not basis convergence or external validation. See [CAUSAL_QTAIM_BRIEF_AUDIT.md](CAUSAL_QTAIM_BRIEF_AUDIT.md), [FIELD_RESPONSE_HANDOFF.md](#part-4-field-response), and the detailed research handoff in `/home/ecbrown/src/rfwb-open-atom-mori/docs/status/handoff-2026-12-03-open-atom-mori.md`. No moving-IAS or C17/WL/WL+C capability or dissociation predictor exists.
- A joint active-state cutoff check finds that the 48-state projection preserves nearly all (q, μ_z) covariance and closely reproduces the direct response, while its memory kernel remains substantially different; the 2-state joint covariance is singular. This reinforces that a useful resolved state must converge the kernel itself. The article’s manifest remains `awaiting_review`; it has not been rebuilt or republished.
- The draft research article reflects the exploratory calculation and cites existing molecular-junction memory-kernel work. It has not been independently reviewed since these updates.
- For the FFLUX/AOC question, Mori–Zwanzig is a candidate exact framework for dynamics after choosing atom-level observables; it does not establish FFLUX as its Markovian limit. FFLUX currently learns QTAIM atomic energies and multipoles from geometry. AOC remains the planned transferable-subsystems engine, and its atoms remain Bader QTAIM atoms. See the RFwB `spec/open-atoms.md` §7.1 and the causal audit.
- The H₂⁺/HD⁺ summit is a finite variational model. `E_QED_tot` includes only the fixed-nucleus electronic leading
  O(α³) Bethe-log radiative contact term. The published table is interpolated on 0–7 bohr and QED requests above
  7 bohr are rejected; finite-mass recoil terms and higher radiative orders are omitted. See
  [SCIENCE_HANDOFF.md](#part-3-science-and-code-conformity) for the derivation, sources, and remaining limits.
- Channel assembly reuses basis values at quadrature nodes and uses OpenMP across independent matrix rows. Each matrix
  element keeps a fixed quadrature accumulation order. Serial and threaded H₂⁺ results compare bit for bit. See
  [PERFORMANCE_HANDOFF.md](#part-2-code-audit-and-performance); a preliminary local default-build sample measured 2.33× at 22
  threads, while an optimized Release-build benchmark remains to be done.
- `cmake --build build -j 22` succeeded. All eight CTests passed, including modular and amalgamated C, native Wolfram,
  C/Wolfram FFI parity, evaluated notebook replay, and examples. The site builder produced 55 pages in 8 sections with
  zero problems.
- The v1.4.0 architecture and v1.5.0 checkpoint below are historical notes. Recheck Git and hosted-site state before
  resuming work. The configured website mirror is `site.local.json`; `tools/upload.py --go` also publishes staged data,
  so use its `sync_tree` helper for a site-only mirror when data publication is not requested.

### 1. Repository & Triple-Stack ABI Status (`v1.4.0`)

- **Canonical Repository:** `/home/ecbrown/src/QTAIM` (`https://github.com/ecbrown/QTAIM.git`)
- **Live Site (`55` pages across `8` sections):** `https://ericcbrown.com/QTAIM/`
- **ABI Version:** `1.4.0` (`QTAIM_VERSION_MAJOR = 1`, `QTAIM_VERSION_MINOR = 4`, `QTAIM_VERSION_PATCH = 0` in `include/qtaim/qtaim.h`, `CONVENTIONS.md`, `wolfram/QTAIM.wl`, and amalgamated `dist/QTAIM.{h,c}`).
- **Triple-Stack Parity (`8/8` CTests Passing):**
  1. **Stack 1 — Pure ISO C17 (`libqtaim` + `dist/QTAIM.{h,c}`):** Zero `_Complex`, zero VLAs (`-Werror=vla`), bit-deterministic 4-backend linear algebra (`Internal` Double-Double `2xIEEE754`, `OpenBLAS`, `BLIS`, `MKL`), 256-blade West-Coast `G_{4,4,0}` multivector engine (`src/qtaim_ga44.c`), and the Zero-ODE variational IAS surface solver (`src/qtaim_zero_ode.c`).
  2. **Stack 2 — Native Wolfram Language 15 (`wolfram/QTAIM.wl`):** Pure WL15 implementation of all critical-point, 3D punctured-Maxwell `IQA`, `G_{4,4,0}`, and the Zero-ODE IAS algorithm (`qtaimIASGaussMaxwellZeroODE`). The multistart critical-point search (`src/qtaim_cps.c`) has no native mirror; Stack 3 calls it through `qtaimCSearchCriticalPoints`, and the basins of the searched maxima through `qtaimCIntegrateDensityBasins`. The basin ray and angular rules (`src/qtaim_basin.c`), including the basin of a given maximum (`qtaimIntegrateAttractorBasin`), are mirrored natively.
  3. **Stack 3 — WL15 Calling C17 FFI (`LibraryLink` / `ForeignFunctionLoad`) & Pre-Evaluated Out-of-Source Notebook:** `build/notebooks/QTAIM_TripleStack.nb` (never committed to git; built and replayed by CTest `stack3_evaluated_notebook_replay`).

---

### 2. Newly Promoted Zero-ODE Subsystem APIs (`v1.4.0`)

Alongside steepest-ascent ODE ray bisection (`qtaim_integrate_basins`), `v1.4.0` promoted one **zero-ODE** surface solver for the linear first-order Liouville PDE `<grad rho, grad Theta_A>_0 = 0`:

1. **2D Bounded-Ball Chebyshev–Fourier IAS Collocation + Gauss–Maxwell Surface Flux (`qtaim_ias_gauss_maxwell_zero_ode` / `qtaimIASGaussMaxwellZeroODE`):**
   - Solves `((grad rho . n_out) / (|grad rho| |n_out|)) * rho^0.15 = 0` on `S_{A|B} cap B_{R_ball}(R_A)` via damped analytical-Hessian Gauss–Newton collocation (`K_tau = 12` Chebyshev x `M_phi = 12` Fourier modes).
   - Short-circuits in `0` iterations on symmetric `Pin(4,4)` mirror pairs (`H2+` `Q(H) = +0.50000000000000 e^-`).
   - Closes `partial(Omega_A cap B_{R_ball})` with the exact spherical cap on `S_{R_ball}(R_A)` so all `1/r^(l+2)` multipole tails cancel analytically, yielding `Q(Omega_A) = (1/(4 pi)) oint E_tot . n_out dS` via analytical Boys–Hermite electric-field evaluation (`H2O` `Q(O) = -1.166288 e^-`, error `1.85e-4 e^-`, `0` ODEs, `0` 3D grid points).
2. **`qtaim_integrate_basins_zero_ode` / `qtaimIntegrateBasinsZeroODE` is no longer zero-ODE:**
   - The one-neighbour decreasing-density DAG released in `v1.4.0` did not converge per atom (H2O RHF/6-31G* `N(O)` = 9.17366 at `(22,40,56)`, 9.09832 at `(48,96,100)`; ray integrator 9.16592), although totals closed.
   - Both names now return the ray integrator's `N`, `G`, `K`, `L` and take only `V_IQA` from a Becke grid assigned point by point with steepest ascent. Per-atom `V_IQA` depends on the vacuum convention; the ray integrator's `V_IQA` leaves vacuum regions of polyatomics uncovered (open defect). Anything quoting the old DAG numbers, including the `qa-h2o-lcao-zero-ode` page, needs recomputation.

---

### 3. Multicomponent density, RDM, and horizon status

- **Nonrelativistic MC-QTAIM:** `Gamma_MC(r) = sum_s (m_e/m_s) rho_s^(1)(r)` combines species one-body number-density marginals in a common body-frame coordinate. It is nonnegative, not necessarily strictly positive. The current QTAIM topology/basin API still accepts electron `qtaim_wfn` objects; it does not implement general multicomponent Gamma basins.
- **Relativistic electron sector:** `Gamma_e = J_e^0 = psi_e^dagger psi_e >= 0` is the electron-sector density returned by `qtaim_dirac_polar_mth`. It is not the all-particle `Gamma_MC` and may vanish at nodes. The horizon selector stores metadata; the optional Compton/Erf kernels are not consumed by core basin/IQA routines.
- **RDM hierarchy:** use species- and order-labeled `gamma_s^(1)`, `Gamma_st^(2)`, `Gamma_epp^(3)` for full non-BO H2+, and `Gamma_eHD^(3)` for full non-BO HD+. Their diagonal is the joint coordinate probability; lower RDMs are contractions. For ordered particle-counting normalization, `Tr Gamma_epp^(3) = 2`, while the corresponding unit-normalized joint probability integrates to 1; `Tr Gamma_eHD^(3) = 1`. State which convention is used. `Gamma_MC` depends on the one-body marginals; pair and three-body RDMs retain correlations.
- **Two distinct topologies:** the first is ordinary 3D critical-point and zero-flux basin topology of `Gamma_MC`. The full three-body density has joint-coordinate topology; after center-of-mass and rotational reduction its scalar internal-coordinate representation uses the three interparticle distances, their triangle domain, and the correct internal-coordinate measure. H2+ also has proton-exchange symmetry; HD+ has no H-D exchange symmetry. Any numerical factorization of a 3-RDM must name its convention and is not itself a unique physical topology. A fixed-R mass-only model has no quantum nuclear coordinates, so its plot must not be labeled as a proton 3-RDM result.
- **H$_2^+$ and HD$^+$:** proton exchange statistics in H$_2^+$ couples spatial exchange symmetry to nuclear spin and rotational state. H and D in HD$^+$ are distinguishable. For a spin-free Coulomb Hamiltonian, an equal-mass labeled control has the same symmetric ground-state spatial density as the physical exchange-even state; compare exchange-odd sectors only as separately labeled states, not as an added density term.
- **Future `Gamma_{i,j}` / `Gamma_i^mu` notation:** the Schwinger–Noether flux-traction matrix and Compton horizon are research proposals, not implemented ABI or zero-flux contracts. Orbital/spinor RDM matrix elements remain `rho_pq` and are not spatial species marginals.

---

### 4. Six Newly Published Live Articles (`55/55` Site Build)

1. **Q&A Companion (`qa-h2o-lcao-zero-ode`):**
   - `https://ericcbrown.com/QTAIM/qa-h2o-lcao-zero-ode/` — *How do I locate the oxygen atom in H2O from a Gaussian LCAO-MO wavefunction in `{dyadic, G}`—and can I get its properties without tracing ODE paths?*
2. **Five-Paper Dirac–Maxwell Subsystem Horizon Suite (`group: "lchem_horizons"`):**
   - **Summary & Synthesis Hub (`research-lchem-subsystem-horizons`):** `https://ericcbrown.com/QTAIM/research-lchem-subsystem-horizons/`
   - **Deep-Dive I (`research-horizon-ehrenfest-stress`):** `https://ericcbrown.com/QTAIM/research-horizon-ehrenfest-stress/`
   - **Deep-Dive II (`research-horizon-elf-orbital-fock`):** `https://ericcbrown.com/QTAIM/research-horizon-elf-orbital-fock/`
   - **Deep-Dive III (`research-horizon-noether-spacetime`):** `https://ericcbrown.com/QTAIM/research-horizon-noether-spacetime/`
   - **Deep-Dive IV (`research-horizon-dirac-compton-surface`):** `https://ericcbrown.com/QTAIM/research-horizon-dirac-compton-surface/`

---

### 5. Five Synchronized Quantum Chemistry Host Forks (`libqtaim` `v1.4.0`, Branch `ecbrown`)

All five quantum chemistry host codes are synced to amalgamated `dist/QTAIM.{h,c}` `v1.4.0`, incrementally rebuilt locally, GPG-signed (`verified == true`), and pushed on branch `ecbrown`:

| Host Code | Local Path | Remote Fork(s) (`ecbrown` branch) | Verified Commit SHA | Built Target(s) |
| :--- | :--- | :--- | :---: | :--- |
| **PySCF** | `/home/ecbrown/src/pyscf` | `https://github.com/ecbrown/pyscf/tree/ecbrown` | `df054950be` | `pyscf/lib/libqtaim.so` |
| **CP2K** | `/home/ecbrown/src/cp2k` | `https://github.com/ecbrown/cp2k/tree/ecbrown` | `9ddb5fd762` | `bin/cp2k.psmp` |
| **OpenMolcas** | `/home/ecbrown/src/OpenMolcas` | `https://github.com/ecbrown/OpenMolcas/tree/ecbrown` (`100%` 7-bit ASCII + LGPL v2.1 header) | `9fa6c7cbf7` | `rasscf.exe`, `rassi.exe` |
| **Dalton** | `/home/ecbrown/src/dalton` | `https://github.com/ecbrown/dalton/tree/ecbrown` | `7609081232` | `dalton.x` |
| **DIRAC** | `/home/ecbrown/src/dirac` | `https://github.com/ecbrown/dirac/tree/ecbrown` & `https://gitlab.com/ecbrown/dirac/-/tree/ecbrown` (`28,881` commits; `:stieltjes` `.gitmodules` fixed & 9 deleted `>100 MiB` `.out` blobs stripped) | `6b68ebe284` | `dirac.x` |

---

### 6. Exact Verification & Reproduction Commands

```bash
# 1. Build out-of-source C17 + WL15 + evaluated .nb targets and run all 8 Triple-Stack CTests
cmake --build /home/ecbrown/src/QTAIM/build -j 22
OMP_NUM_THREADS=22 OMP_DYNAMIC=FALSE ctest --test-dir /home/ecbrown/src/QTAIM/build -j 1 --output-on-failure

# 2. Run standalone WL15 L_chem {dyadic, G} horizon interrogation verifier (respecting 4-seat cap)
/home/ecbrown/src/QTAIM/wolfram/run_seat_guarded_wolfram.sh \
  /usr/local/bin/wolfram \
  /home/ecbrown/src/QTAIM/wolfram/InterrogateHorizonsLChem.wls \
  /home/ecbrown/src/QTAIM

# 3. Rebuild all static site pages
python3 /home/ecbrown/src/QTAIM/tools/build_site.py --rfwb /home/ecbrown/src/rfwb
```

For a site-only local mirror, load `site_host.local_dir` from ignored `site.local.json` and call
`tools.upload.sync_tree("docs", site_host.local_dir)`. `tools/upload.py --go` also publishes staged data to the data
host; only run it when that separate upload is explicitly requested. Pushing `master` publishes the committed `docs/`
tree through GitHub Pages; both actions require the maintainer's explicit authorization.

---

### 7. Historical v1.5.0 checkpoint (2026-12-02)

An earlier session stopped with the v1.5.0 implementation, site review, push, and deployment still in progress. Its
“uncommitted” and “not done” statements are obsolete after the 2026-12-03 update above. The old private session handoff
is intentionally not required to resume this repository; use `SCIENCE_HANDOFF.md` and `PERFORMANCE_HANDOFF.md`.
