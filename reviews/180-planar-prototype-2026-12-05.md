# Independent review: planar integrator prototype, dev/hp/hp2d.c at 0a46166

Date: 2026-12-05. Reviewed: `dev/hp/hp2d.c` and the messages of commits 3d70c26 and 0a46166 (branch dev-1.8.0; the
file is unchanged at its tip b21d834).

## Verdict: CHANGES REQUIRED

The idea of method S holds up: traced once, held as a curve and split at the grazing angles, three toys reach the
rounding level in under a second once the ray crossings are found exactly. The prototype does not do that: it drops
crossings without saying so, its last surface-flux step never finishes, its comparison with "libqtaim 1.7" is not one,
and its balance check cannot see a wrong surface.

## Findings, ranked

| # | severity | finding |
|---|---|---|
| 1 | high | `ray_crossings` misses crossings near grazing in up to 24 % of ray searches; the 1e-13 headline error is set by this |
| 2 | high | at 1e-12 the line flux of v never finishes (killed after 600 s); the commit reports three of the four levels |
| 3 | high (false comparison) | method B is broken at its own tolerance and is not what libqtaim 1.7 does |
| 4 | medium | the divergence-theorem balance is blind to the surface: curve moved by 1e-3, balance stays -6e-12 |
| 5 | medium | decisions at rounding level: results and work differ between FMA and non-FMA builds |
| 6 | medium | no error estimate and no status; every cap and the depth limit are silent |
| 7 | low | the exact reference shares its quadrature with the methods; the file does not compile as strict C17 |

Paths below are under `/home/ecbrown/.cache/qtaim-180/review/item2/mine/`. `hp2d_probe.c` is a copy of the prototype with
counters, a switch for exact crossings (all roots of the quintic ray condition on each Hermite piece) and a switch
that moves the traced curve; `exact.c` computes the region integral and the flux of grad f in `__float128` with its own
quadrature.

### 1. Missed crossings

Away from a sign change at the ends, a piece near the ray is sampled at nine points; two crossings inside one eighth
are lost. Region integral, toy of the commit (error against my exact 5.55908669464663744644):

| requested | prototype | ray searches with wrong crossings | with exact roots | panels, prototype / exact |
|---|---:|---:|---:|---:|
| 1e-6 | +1.63e-8 | 6 of 406 | +1.61e-8 | 2334 / 2338 |
| 1e-8 | -1.11e-11 | 10 of 916 | -1.9e-11 | 5995 / 6002 |
| 1e-10 | -1.30e-12 | 619 of 3256 | +5.9e-14 | 28811 / 13768 |
| 1e-12 | +1.19e-13 | 1158 of 4846 | +1.8e-15 | 59216 / 26694 |

Two further toys (A = 0.9; k = 6), against my exact values: at 1e-8 on A = 0.9, 6.4e-11 against 1.3e-13; at 1e-10 and
1e-12 on both, 5e-14 to 1.1e-12 against 4e-15 or less. In the other 1e-6 and 1e-8 runs the two are alike, so the error
there has another source. The prototype's errors stayed inside the requested tolerance, but nothing in it knows how
large this error is, and the missed pairs cost up to twice the panels and up to 8 silent depth-limit exits. Reproduce:
`./hp2d_probe2 C 3` and `./hp2d_probe2 F 3`; the variants with `./hp2d_probe2 C|F level exact flux A k B`.

The tangency finder, which looks only at piece ends, lost no grazing point in these three toys (`./tang`: 10, 16 and 74
pieces with one, none with two), but nothing guarantees it.

### 2. The finest level does not finish

`./hp2d_gcc` (default flags, gcc 16.2.1) printed the 1e-12 region result and was killed by `timeout 600` inside the flux
step that follows. It is the flux of v: alone it does not finish in 30 s, while the flux of grad f at the same level
does (-0.123324948802608, 7e-16 from my value; `./which v`, `./which g`). Cause: `line_flux` gives each of 9051 pieces
tol / 9051 = 1.1e-16; the only other way out is `e <= 2e-16 * fabs(v)`, relative to the value, and this flux is zero by
definition. After 100 s: 1.15e8 exits at depth 30 and 2.4e6 by tolerance (`./hp2d_probe2 bal0 3 5.5590866946466374
-0.1233249488026087 0.6 2 0.15 100`). The message of 0a46166 quotes the flux of v at three levels and the balance "at
requested 1e-6 to 1e-10", and does not say that the fourth does not terminate. The plan's "under a second" holds for
the region integral only.

### 3. Method B

- At its own first level the owner of a point is asked at tolerance 1e-9 with Heun steps and a cap of 20000 steps. Of
  360 points along rays from the sink, 322 come back -1 (all by the cap); in its own run, 41842 of 61474 calls after
  100 s. `ray_crossings_B` skips an unresolved sample (`ow >= 0`), so it is silently counted as no change. Reproduce:
  `./hp2d_probe2 own 0`; `./hp2d_probe2 B 0 5.5590866946466374 -0.1233249488026087 0.6 2 0.15 100`.
- libqtaim 1.7 asks owners with an adaptive Bogacki-Shampine pair with lateral error control and its own handling of
  stops (`qtaim_basin_owner`), scans 64 angles per meridian and places a change to 2e-4 rad. B uses Heun at a fixed
  local tolerance, 180 scans and 60 bisections per change (to rounding).

So "does not finish 1e-6 in 15 minutes" (3d70c26) and "today's per-point ascent did not finish 1e-6 in 15 minutes"
(V180_PLAN.md) say nothing about libqtaim. Remove them, or rebuild B on the library's ascent and measure again.

### 4. What the balance tests

Both sides, the integral of lap f over the region and the flux of grad f, use the same traced curve, so they agree for
any curve. With the curve moved by 1e-3 along x1 at 1e-8: region error +1.47e-3, error of both sides +4.0e-4, balance
-6.3e-12 (correct curve: -5.2e-12). `./hp2d_probe2 bal1e-3 1`. It is a good check that the two quadratures agree and no
check of the surface. The flux of v does react (3.9e-2); it, or a trace at a tighter tolerance, should carry that role.
Matching to 1.5e-8, -5.2e-12 and -1.6e-12 reproduces; against my exact flux -0.12332494880260870992 the line integral
is good to 4e-15 at 1e-10 and the volume integral carries the -1.6e-12.

### 5. Rounding-level decisions

Same source, region integral only. Integrand evaluations at 1e-10 / 1e-12: gcc -O2, gcc -O0 and clang -O2:
552090 / 1316130; gcc -O3 -march=native -ffp-contract=fast: 550785 / 1221330; clang with FMA: 551475 / 1315065. The
integrals differ by up to 6e-15. The radial tolerance is 1e-2 tol, 1e-14 at the finest level, and `adapt` then
accepts or splits on differences that are rounding. The plan's rule is "No decision at rounding level; results
identical for any thread count; platform differences are guarded".

By reading, not triggered: `line_flux` takes the orientation of the whole curve from the sign of one tangent component
at the saddle, d[1], which is rounding noise whenever the curve there runs along x1.

### 6. No estimate, no status

Nothing returns an error estimate or a failure: the printed "error" is the difference from the known value. Silent:
depth 30 in `adapt` (3 exits in the region integral at 1e-12, 8 on the k = 6 toy), 64 crossings, 1000 tangencies,
200000 trace steps, 254 angle breaks in B, unresolved owners.

### 7. Smaller points

- The exact reference uses the same `gk15`, `adapt` and `fval` as S and B ("every reference shares no code with what it
  checks"). My value confirms it: 5.55908669464663744644 against the printed 5.559086694646637.
- `gcc -std=c17` fails on `M_PI`.
- The attractor, the radius 60, the orientation and the toy are built into the "integrator"; as a prototype this is
  fine, but the header's "the integrator sees a flow, its critical set and an integrand" is not yet so.

## Claims that reproduce

Region errors +1.6e-8, -1.1e-11, -1.3e-12, +1.2e-13 with 17883 to 63440 flow evaluations, all in the trace; closure of
the reference; flux of v 1.38e-9, 5.6e-11, 2.1e-12; balances 1.5e-8, -5.2e-12, -1.6e-12; the region integrals of the
commit's toy take under 0.2 s each.

## Commands

    cd /home/ecbrown/.cache/qtaim-180/review/item2      # src/ is `git archive 0a46166 dev/hp`
    cd mine
    gcc -O2 ../src/dev/hp/hp2d.c -o hp2d_gcc -lm && timeout 600 ./hp2d_gcc
    gcc -O2 -std=gnu17 exact.c -o exact -lquadmath -lm && ./exact 16 [A k B]
    gcc -O2 hp2d_probe.c -o hp2d_probe2 -lm             # modes C, F, S, balX, own, B (see its main)

## Wanted before this becomes the technique

Crossings from the roots of the piece's quintic (or bounded subdivision), with a status when a pair cannot be decided;
tolerances with a floor tied to the integral of the absolute integrand; acceptance rules that do not turn on rounding;
an error estimate that includes the curve (two trace tolerances, or the Hermite defect at midpoints); a surface test
that is not an identity.

## Not checked

Flows other than this shear family; a saddle that has to be found; three dimensions; threads (there are none); MSVC,
Windows, macOS; the 15-minute figure itself (B was run for 100 s).
