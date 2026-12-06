# Independent check: three spinor statements and their warnings (dev-site-banner9 cabd30a)

Date: 2026-12-05. `cabd30ac860e40f4bae444317473fc436ab9fd16` (signed), on master `43d518e`. The reviewer wrote none of
it. The claims were checked before reading the drafter's script.

## Verdict: PASS

## The three statements, re-derived (all three published statements need the warnings)

Exact check on a random cubic polynomial two-component spinor with a polynomial potential
(`~/.cache/qtaim-site-review/spinor/spinor.wls`):

| Statement | Finding |
| --- | --- |
| hub section 3: an added current of ψ alone, invariant under global phase and rotations, leaves n·∇ρ = 0 | true for one component only: K = λψ†σψ meets both assumptions and the amplitude row becomes −¼∇ρ + λψ†σψ, so n·(∇ρ − 4λψ†σψ) = 0. My horizon review passed this sentence and missed the spinor case |
| bo-spine equation box: "unique atomic kinetic energy" | G and K agree on a zero-flux region; ½\|σ·∇ψ\|² − ½\|∇ψ\|² = ½∇·s exactly, s_i = Σ ε_ijk Re(iψ†σ_k∂_jψ). Hydrogen 2p, m = 1, spin up: ∇ρ·n = 0 on the sphere r = 2 and the flux of s through it is −64π/(3e²) for ψ = (x + iy)e^(−r/2). For spin-restricted closed shells without spin-orbit coupling, and real collinear orbitals, s = 0 |
| Anderson-Ayers section 1: the stress is unique up to a multiple of (δ∇² − ∂∂)ρ | needs the momentum density fixed: j + c∇×(ψ†σψ) is conserved and balances momentum with the stress plus c(ε_iab∂_aJ_kb + ε_kab∂_aJ_ib), J_kb = Im(ψ†σ_b∂_kψ), which is symmetric and not of that form. With j fixed I find no further term (an argument: identically conserved symmetric stresses of this order are second curls of a derivative-free bilinear, only δρ) |

The three banner items and record paragraphs agree with this. Build of `cabd30a`: 78 pages, 0 problems; `docs/` changes
only the three pages and the manifest. The coverage page's audit marks will need regenerating.

## Record sentence (append after each new paragraph)

> Reviewed independently on 2026-12-05 (reviews/site-banner9-2026-12-05.md): passed, the identities re-checked
> exactly. The review covers this banner item, not the page's other statements, numbers or citations.

## For the text fixes (not part of this verdict)

- hub section 3: scope the two sentences to a one-component wave function and give the spinor term.
- bo-spine: "(unique atomic kinetic energy)" to, for example, "(one value for G and K)", with a note that for spinors
  other kinetic densities can differ by a flux that this condition does not remove.
- Anderson-Ayers: add "with the momentum density fixed as the current j".
- Related wording elsewhere: the bo-spine lede ("kinetic energy ... unambiguous"), the `qa-zero-flux` card
  ("T = G = K unambiguous") and `bg-schrodinger-dirac` section 11 ("one well-defined kinetic energy").

## Not checked

Many-electron spin states beyond the closed-shell and collinear cases named; the pages' other statements.
