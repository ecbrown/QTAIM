# AGENTS.md

These are the instructions for every coding agent working in this repository, in one file. Codex, Antigravity (`agy`),
opencode, pi and the GitHub Copilot CLI read it directly. Claude Code reads it through `CLAUDE.md`, because Claude Code
reads `AGENTS.md` itself only where there is no `CLAUDE.md`. Edit this file, never `CLAUDE.md`. Do not add
`AGENTS.override.md`: Codex and pi read that instead of this file.

## Operating rules for the 1.11.0 series

The 1.11.0 series reels in the exploratory work. Every agent follows these rules.

- **One checkout:** work in `~/src/QTAIM`, on branch `dev-1.11.0`.
- **At most two open items:** [STATE.md](STATE.md) lists them. Work only on an open item.
- **New ideas go to the queue:** add them to the queue in `STATE.md` instead of starting them. The maintainer picks the
  next item.
- **End every session by updating `STATE.md`:** what changed, what is next, and any process you left running, with its
  PID.
- **Use all processors:** overload is tolerable; underuse is not. Run basin integration in parallel on every core, and
  work through DIRAC tests one at a time so that each gets the whole machine. Every test and example runs on all
  processors: `QTAIM_TEST_THREAD_COUNT` (or `n_threads` 0) in C, `$ProcessorCount` in the Wolfram Language and in
  its calls into C. The only exception is a dedicated single-thread check on a small system, such as an atom or a
  diatomic.
  Test serially: one job at a time on each machine, and the tests of a suite one at a time (`ctest -j1`), so that each
  test has the whole machine and its time can be compared across compilers.

## Picking up work

Start with [STATE.md](STATE.md): it gives the focus, the open items and the queue. [HANDOFF.md](HANDOFF.md) collects the
earlier handoffs; the links below go to the relevant part.

## Picking up code work

For numerical correctness or performance work, start with the relevant section of
[HANDOFF.md, Part 2](HANDOFF.md#part-2-code-audit-and-performance). Check Git status and changes to the cited files
since the handoff's recorded commit. Start with those files and their direct callers, then widen the search as the task requires.

## Picking up science work

For scientific claims or equation/code conformity, start with
[HANDOFF.md, Part 3](HANDOFF.md#part-3-science-and-code-conformity). Recheck its source locations against the current
tree. Treat C/Wolfram parity and closure imposed by code as implementation checks,
not independent scientific validation; use primary derivations and independent reference data before promoting claims
or passing site reviews.

For the first fixed-axis static electric-field rung, read [HANDOFF.md, Part 4](HANDOFF.md#part-4-field-response). It
specifies the field-dressed QTAIM observables, state comparisons, spin/exchange scope, and the dyadic-to-`G` mapping.

For the fixed-R H₂⁺/HD⁺ finite-mass result, its limits, and the `ρ`-to-`Γ` implementation sequence, read
[HANDOFF.md, Part 5](HANDOFF.md#part-5-h2-and-hd-finite-mass-response).

For the H₂⁺/HD⁺ summit, `E_QED_tot` currently contains only the fixed-nucleus electronic leading O(α³) Bethe-log radiative contact term.
Its piecewise-linear Bethe-log table is sourced over 0–7 bohr; QED-enabled calls above 7 bohr are rejected. Finite-mass
α³ recoil terms and higher radiative orders are omitted, so do not describe this output as complete radiative QED.

For H₂⁺ dissociation control, claims linking an optimal field to the internuclear IAS, and the open next steps, read
[HANDOFF.md, Part 7](HANDOFF.md#part-7-h2-dissociation-control-and-the-internuclear-plane).

For the publication-level full-`L_chem` QTAIM dissociation target, prior-art boundary, and causal evidence bar, read
[HANDOFF.md, Part 4](HANDOFF.md#part-4-field-response).

For the claim-by-claim audit of the proposed causal-QTAIM/Mori–Zwanzig, microcausality, FCS, and stress-portal brief,
read [CAUSAL_QTAIM_BRIEF_AUDIT.md](CAUSAL_QTAIM_BRIEF_AUDIT.md). It is an internal research audit, not a passed site review.

For the current Direction 1 Mori–Zwanzig/QTAIM calculation state and ordered resume steps, read
[HANDOFF.md, Part 9](HANDOFF.md#part-9-open-atom-mori-zwanzig).

## What QTAIM is

- **A C library of orthodox QTAIM:** atoms in molecules as the regions a selector determines. The default selector is
  the electron number density J⁰ = ψ†ψ, whose charge sources Maxwell's equations, in the nuclear rest frame
  (the selector postulate in `lean/POSTULATES.md`). Its gradient flow cuts space into basins, unique up to measure zero under stated
  conditions (`lean/QtaimProofs/SelectorDetermination.lean`), and Bader's zero-flux atoms (*Atoms in Molecules: A
  Quantum Theory*, 1990) are this partition for the nonrelativistic density. The action supplies the balance laws for
  every region, not the regions. The library covers:
  - the critical points of the electron density, with sampled local tests and search diagnostics;
  - the bond paths and the molecular graph;
  - the zero-flux interatomic surfaces and the atomic basins;
  - the atomic properties: populations, multipoles, volumes, the kinetic energies G and K, the atomic Lagrangian
    L(Ω), and the atomic energy by the virial theorem.
- **Linkable from everything (Triple-Stack reference):** one stable ISO C17 ABI (`include/QTAIM.h`, modular `src/*.c`, and amalgamated `build/amalgamation/{QTAIM.h,QTAIM.c}`), paired with the official Wolfram Language 15 native mathematical reference (`wolfram/QTAIM.wl`) and Wolfram Language 15 `ForeignFunctionLoad` C17 bridge (`wolfram/QTAIMC.wl`, evaluated out-of-source into `build/notebooks/QTAIM_TripleStack.nb`). Do not introduce other programming languages into library code, bindings, tests, or examples without explicit maintainer approval (`CONVENTIONS.md`). It is MIT-licensed, so any program, open or proprietary, can link `libqtaim`.
- **Languages:** general-purpose code is committed only as ISO C17 and Wolfram Language 15. Python may be used while
  developing, but it is not committed: bring the most performant code forward and add no languages. The website's
  browser JavaScript and the build's shell scripts and CMake files are outside this rule. The Python tools now under `tools/` (site
  build, upload, packers, verifiers, reference generators) are ported to C or Wolfram Language over time; until then,
  change them only to keep them working. Lean proofs in `lean/` remain an approved exception (`CONVENTIONS.md`).
- **Only finished code:** a part comes here from the maintainer's research code once it is final, validated against
  Multiwfn and critic2, and reviewed. Experiments stay in the research code.
- **The site** (`docs/`, served by GitHub Pages) is the showcase. It has one page per step of the climb, built from
  `site.json` by `tools/build_site.py`.

## Writing

- **One message:** the calculation gives the fields; the action gives balance laws for every region; the selector
  determines the atoms (the selector postulate); AIM is what is computed on them. The site, the manual, the README and the other documents
  tell this story the same way.
- **Plain scientific prose:** easy to follow, never patronizing, never fashionable. Use short declarative sentences;
  define each term once and use it as defined; avoid slogans, marketing words, rhetorical questions and clever
  headings, and words such as "simply", "of course" and "as you can see". Give every equation and number its source.
- **Names, not codes:** refer to postulates, theorems and surface types by name (the selector postulate, the
  determination theorem, the zero-flux surface of the density); a code such as E9 may follow in parentheses, never
  stand alone. Lists of alternatives run best first, then in descending quality or capability.
- **Spelling:** American English.

## The C library: rules for code as it arrives

- **The language:** C17, with no VLAs (build with `-Werror=vla`), no `_Complex` (MSVC lacks it) and no `threads.h`
  (macOS lacks it).
- **Reentrant:** no mutable global or file-scope state. All state lives in an opaque context passed to each call.
- **Threads:** OpenMP over pure kernels. Reductions run in a fixed order, so serial and threaded builds agree bit for
  bit.
- **Portable:** gcc, clang, icx and MSVC/clang-cl, on Linux, macOS, the BSDs and Windows.
- **Warnings:** none, on GCC, Clang, icx, Apple clang, MSVC and MinGW, at the project's flags (`-Wall -Wextra
  -Wpedantic -Werror`; `/W4 /WX`). Fix the code; a suppression needs the narrowest scope and a comment saying why.
- **The public header is the contract:** it compiles as C17 and as C++17, and a breaking change bumps the major
  version.
- **Numerics:** analytic derivatives, with finite differences only as checks; adaptive integration before fixed grids.
- **Builds:** CMake defaults to `RelWithDebInfo` (optimized, with debug symbols). Configure `Debug` only to debug.
  On Linux, build with Clang (`-DCMAKE_C_COMPILER=clang`) for its speed; GCC and icx remain tested compilers.
- **Honest output:** report the sum of N(Ω) minus N, and each atom's L(Ω), as computed. Never force closure, smooth a
  result, or fill in a value.

## The library manual

- **Source:** `manual/index.adoc`, its included proof and C example, and the TikZ, PGFPlots and MetaPost sources.
  The HTML, LaTeX and ConTeXt editions share the same AsciiDoc text, and the generated API excerpts come from
  `include/QTAIM.h`.
- **Maintenance:** update the affected manual text, example and figure with any public contract, input-state,
  units, numerical diagnostics or archived result change described there. Identify the field, mathematical
  object, frame and projection for each new figure.
- **Check:** configure with `-DQTAIM_ENABLE_MANUAL=ON` and build `qtaim_manual_check`. Use the ConTeXt target
  when checking changes to the MetaPost plate or ConTeXt setup.

## The site

- **Building:** `python tools/build_site.py` builds reviewed `docs/` and its `text/` edition from local sources
  and the reviewed public study bundle. `--preview` builds available drafts into `preview/` (ignored).
  `--rfwb <research code>` refreshes study pages from their originating source. For that mode, see
  `site.local.example.json` for local settings and `tools/import_reviewed_site.py` for recording a new bundle.
- **The review gate:** a page's `review.status` becomes `passed` only after an independent re-derivation of its
  mathematics, of its numbers against the data, and of its citations. The record goes in `reviews/<slug>.md`, and the
  build refuses `passed` without it.
- **Openings** are neutral questions. Pages quote no one and link to no chat or private pages; the build checks both.
- **AIM terminology:** use *interatomic surface*, *zero-flux surface*, or *basin boundary* for the IAS and its motion.
- **Section numbers** start at 1, never 0, on every page that numbers its sections.
- **The design is settled:** keep the site's theme, layout and character. Make selective, targeted changes only.
- **Numbers** come only from computations, with their provenance; no value is typed in. Each page's scene has passed
  its agreement test in the research code.
- **Large data** is served from `data_host.base`. The build stages it in `upload/` (ignored). `tools/upload.py --go`
  copies it and checks every file over HTTPS, the cross-origin header included.

## Ground rules

- **Nothing outward without an explicit go:** do not push, tag, release or upload data, and do not create, rename or
  reconfigure anything on GitHub or on the data host, unless the maintainer asks for that action.
- **Commits** are signed and carry no AI attribution or co-author trailers.
- **Licences:** code is MIT (`LICENSE`); text and figures are CC BY 4.0 (`LICENSE-CONTENT.md`).
- **Processes:** kill only processes you started, by their PID; never by name or pattern.

## Conventions, `{dyadic, G}` horizon notation, and host forks (`v1.4.0`)

- **Canonical contracts:** read `CONVENTIONS.md` and Part 10 of `HANDOFF.md` before modifying public structs, `G_{4,4,0}` / `{dyadic, G}` algebra, or zero-flux horizon articles. Read Part 6 of `HANDOFF.md` before changing non-BO multicomponent fields or particle-resolved RDMs, and Part 5 before changing the H₂⁺/HD⁺ finite-mass response study.
- **Foundations:** the three axioms, the notation of the density and its gradient, the status vocabulary and the admissibility marks for selectors are fixed by the page `first-principles` (`site/first-principles/source.txt`; summary in `CONVENTIONS.md` section 6, item 8). Read its section 13 before changing it: edit the source, never the HTML; claim identifiers are permanent; a status rises only with checkable evidence; every change to an axiom is a revision-history row and needs the maintainer's approval. `tools/build_first_principles.py --check` must pass.
- **Notation & HTML/MathML/SVG guardrails:** use calligraphic `ℒ` for Lagrangian densities and upright `L` for integrated subsystem Lagrangians, strictly downstairs `BO` (`ℒ_BO`, `E_BO`), `Γ_MC(r) = Σ_s (m_e/m_s) ρ_s^(1)(r) ≥ 0` for the nonrelativistic mass-weighted multicomponent field, and `Γ_e(r) = J_e^0(r) = ψ†ψ ≥ 0` for the relativistic electron-sector density. Do not claim either field is strictly positive; do not identify `Γ_e` with the all-particle `Γ_MC`. Keep species- and order-labeled RDMs distinct (`γ_s^(1)`, `Γ_st^(2)`, `Γ_epp^(3)` for H₂⁺, `Γ_eHD^(3)` for HD⁺), and distinguish 3D one-particle-field topology from topology in joint configuration space. A fixed-R mass-only model has no quantum nuclear coordinates and therefore no nuclear RDM. `Γ_{i,j}(r)` / `Γ_i^μ(x)` denotes the proposed Schwinger–Noether polymomentum flux-traction matrix (`ν_{A,μ} = -η_{μν} N_A^ν = γ_S(-u_n/c, n_A)` under West-Coast `(+1,-1,-1,-1)`); it is not a claim that the current library implements that horizon. Every HTML article must parse cleanly under `xml.etree.ElementTree` (including `<meta>`, `<math>`, and `#rrggbb`-only `<svg>` blocks, with zero `mathvariant="bold"`, zero `!`, zero raw backticks outside `<code>`, and `[read]` used only for locally verified primary texts).
- **Quantum chemistry and analysis forks:** Start AIM integration work on `qtaim` in DIRAC, OpenMolcas, Dalton,
  PySCF, CP2K, critic2, Multiwfn, COLUMBUS, and Elk. Use `origin` for Git upstreams. Check for upstream updates
  and validate merges in an isolated worktree before publishing. Multiwfn follows the code-bearing
  `origin/source_dist` branch. For Elk, record the official SourceForge archive URL and checksum when importing
  a release into `upstream-release`, then merge that branch into `qtaim`. Push to the configured personal mirrors
  only when the maintainer asks.
  In OpenMolcas, keep the amalgamated QTAIM C and header files under `src/qtaim_util/` 7-bit ASCII and retain
  their 10-line LGPL v2.1 banner.

## Agent files

Each agent's file loading was checked on 2026-11-30, against Claude Code 2.1.333, Codex 0.172.0, Antigravity CLI
1.5.20, opencode 2.4.3, pi 1.7.0 and Copilot CLI 1.0.117:
- **opencode** skips a `CLAUDE.md` that sits beside an `AGENTS.md`.
- **pi** takes the first of `AGENTS.override.md`, `AGENTS.md` and `CLAUDE.md`.
- **Copilot** loads every one of them that exists, which is why there is no `GEMINI.md` here.

Recheck when an agent changes how it finds its instructions.
