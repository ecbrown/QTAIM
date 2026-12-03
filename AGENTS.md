# AGENTS.md

These are the instructions for every coding agent working in this repository, in one file. Codex, Antigravity (`agy`),
opencode, pi and the GitHub Copilot CLI read it directly. Claude Code reads it through `CLAUDE.md`, because Claude Code
reads `AGENTS.md` itself only where there is no `CLAUDE.md`. Edit this file, never `CLAUDE.md`. Do not add
`AGENTS.override.md`: Codex and pi read that instead of this file.

## Picking up code work

For numerical correctness or performance work, start with the relevant section of
[PERFORMANCE_HANDOFF.md](PERFORMANCE_HANDOFF.md). Check Git status and changes to the cited files since the handoff's
recorded commit. Start with those files and their direct callers, then widen the search as the task requires.

## Picking up science work

For scientific claims or equation/code conformity, start with [SCIENCE_HANDOFF.md](SCIENCE_HANDOFF.md). Recheck its
source locations against the current tree. Treat C/Wolfram parity and closure imposed by code as implementation checks,
not independent scientific validation; use primary derivations and independent reference data before promoting claims
or passing site reviews.

For the first fixed-axis static electric-field rung, read [FIELD_RESPONSE_HANDOFF.md](FIELD_RESPONSE_HANDOFF.md). It
specifies the field-dressed QTAIM observables, state comparisons, spin/exchange scope, and the dyadic-to-`G` mapping.

For the fixed-R H₂⁺/HD⁺ finite-mass result, its limits, and the `ρ`-to-`Γ` implementation sequence, read
[MASS_RESPONSE_HANDOFF.md](MASS_RESPONSE_HANDOFF.md).

For the H₂⁺/HD⁺ summit, `E_QED_tot` currently contains only the fixed-nucleus electronic leading O(α³) Bethe-log radiative contact term.
Its piecewise-linear Bethe-log table is sourced over 0–7 bohr; QED-enabled calls above 7 bohr are rejected. Finite-mass
α³ recoil terms and higher radiative orders are omitted, so do not describe this output as complete radiative QED.

## What QTAIM is

- **A C library of orthodox QTAIM:** the quantum theory of atoms in molecules as Bader defined it (*Atoms in Molecules:
  A Quantum Theory*, 1990). It covers:
  - the critical points of the electron density, each certified;
  - the bond paths and the molecular graph;
  - the zero-flux interatomic surfaces and the atomic basins;
  - the atomic properties: populations, multipoles, volumes, the kinetic energies G and K, the atomic Lagrangian
    L(Ω), and the atomic energy by the virial theorem.
- **Linkable from everything (Triple-Stack reference):** one stable ISO C17 ABI (`include/QTAIM.h`, modular `src/*.c`, and amalgamated `build/amalgamation/{QTAIM.h,QTAIM.c}`), paired with the official Wolfram Language 15 native mathematical reference (`wolfram/QTAIM.wl`) and Wolfram Language 15 `ForeignFunctionLoad` C17 bridge (`wolfram/QTAIMC.wl`, evaluated out-of-source into `build/notebooks/QTAIM_TripleStack.nb`). Do not introduce other programming languages into library code, bindings, tests, or examples without explicit maintainer approval (`CONVENTIONS.md`). It is MIT-licensed, so any program, open or proprietary, can link `libqtaim`.
- **Only finished code:** a part comes here from the maintainer's research code once it is final, validated against
  Multiwfn and critic2, and reviewed. Experiments stay in the research code.
- **The site** (`docs/`, served by GitHub Pages) is the showcase. It has one page per step of the climb, built from
  `site.json` by `tools/build_site.py`.

## The C library: rules for code as it arrives

- **The language:** C17, with no VLAs (build with `-Werror=vla`), no `_Complex` (MSVC lacks it) and no `threads.h`
  (macOS lacks it).
- **Reentrant:** no mutable global or file-scope state. All state lives in an opaque context passed to each call.
- **Threads:** OpenMP over pure kernels. Reductions run in a fixed order, so serial and threaded builds agree bit for
  bit.
- **Portable:** gcc, clang, icx and MSVC/clang-cl, on Linux, macOS, the BSDs and Windows.
- **The public header is the contract:** it compiles as C17 and as C++17, and a breaking change bumps the major
  version.
- **Numerics:** analytic derivatives, with finite differences only as checks; adaptive integration before fixed grids.
- **Honest output:** report the sum of N(Ω) minus N, and each atom's L(Ω), as computed. Never force closure, smooth a
  result, or fill in a value.

## The site

- **Building:** `tools/build_site.py --rfwb <research code>` builds `docs/` from the reviewed pages. `--preview` builds
  every page into `preview/` (ignored). `site.local.json` (ignored; start from `site.local.example.json`) holds one
  machine's values.
- **The review gate:** a page's `review.status` becomes `passed` only after an independent re-derivation of its
  mathematics, of its numbers against the data, and of its citations. The record goes in `reviews/<slug>.md`, and the
  build refuses `passed` without it.
- **Openings** are neutral questions. Pages quote no one and link to no chat or private pages; the build checks both.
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

- **Canonical contracts:** read `CONVENTIONS.md` and `HANDOFF.md` before modifying public structs, `G_{4,4,0}` / `{dyadic, G}` algebra, or zero-flux horizon articles. Read `MULTICOMPONENT_HANDOFF.md` before changing non-BO multicomponent fields or particle-resolved RDMs, and `MASS_RESPONSE_HANDOFF.md` before changing the H₂⁺/HD⁺ finite-mass response study.
- **Notation & HTML/MathML/SVG guardrails:** use calligraphic `ℒ` for Lagrangian densities and upright `L` for integrated subsystem Lagrangians, strictly downstairs `BO` (`ℒ_BO`, `E_BO`), `Γ_MC(r) = Σ_s (m_e/m_s) ρ_s^(1)(r) ≥ 0` for the nonrelativistic mass-weighted multicomponent field, and `Γ_e(r) = J_e^0(r) = ψ†ψ ≥ 0` for the relativistic electron-sector density. Do not claim either field is strictly positive; do not identify `Γ_e` with the all-particle `Γ_MC`. Keep species- and order-labeled RDMs distinct (`γ_s^(1)`, `Γ_st^(2)`, `Γ_epp^(3)` for H₂⁺, `Γ_eHD^(3)` for HD⁺), and distinguish 3D one-particle-field topology from topology in joint configuration space. A fixed-R mass-only model has no quantum nuclear coordinates and therefore no nuclear RDM. `Γ_{i,j}(r)` / `Γ_i^μ(x)` denotes the proposed Schwinger–Noether polymomentum flux-traction matrix (`ν_{A,μ} = -η_{μν} N_A^ν = γ_S(-u_n/c, n_A)` under West-Coast `(+1,-1,-1,-1)`); it is not a claim that the current library implements that horizon. Every HTML article must parse cleanly under `xml.etree.ElementTree` (including `<meta>`, `<math>`, and `#rrggbb`-only `<svg>` blocks, with zero `mathvariant="bold"`, zero `!`, zero raw backticks outside `<code>`, and `[read]` used only for locally verified primary texts).
- **External quantum chemistry forks (`pyscf`, `cp2k`, `OpenMolcas`, `dalton`, `dirac`):** `origin` points to upstream while `github` (`https://github.com/ecbrown/<repo>.git`) and `gitlab` (`git@gitlab.com:ecbrown/dirac.git`) hold branch `ecbrown`. Never push to any remote unless explicitly asked; on `OpenMolcas`, keep `src/qtaim_util/QTAIM.{h,c}` 100% 7-bit ASCII with its 10-line LGPL v2.1 banner.

## Agent files

Each agent's file loading was checked on 2026-11-30, against Claude Code 2.1.333, Codex 0.172.0, Antigravity CLI
1.5.20, opencode 2.4.3, pi 1.7.0 and Copilot CLI 1.0.117:
- **opencode** skips a `CLAUDE.md` that sits beside an `AGENTS.md`.
- **pi** takes the first of `AGENTS.override.md`, `AGENTS.md` and `CLAUDE.md`.
- **Copilot** loads every one of them that exists, which is why there is no `GEMINI.md` here.

Recheck when an agent changes how it finds its instructions.
