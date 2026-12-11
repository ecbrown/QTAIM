# Independent review: the gate A integrator, dev/integrator at 386e362 (toy pin adc80b4)

Date: 2026-12-05. Branch dev-1.8.0-int at 386e362, exported with `git archive`; its `dev/toylc` equals adc80b4. At most
two threads. The builder's own clang, FMA, -O0 and sanitizer comparisons were not read or relied on.

## Verdicts

* **Gate A demonstrations on the five presets: confirmed.** They meet the pass mark, true error and estimate, and a
  method of my own agrees.
* **The integrator's response estimates in general: CHANGES REQUIRED** (finding 1). Finding 1 does not block gate A's
  pass mark, because no gate state or demonstration is touched by it (displacements of at most 8.1e-7 bohr). It does
  block relying on those estimates for a state or dial that moves the surface by more than about 5e-4 bohr.
* The estimates are therefore not fitted to the presets in the full integrations, and are incomplete in the response.

## Findings, ranked

| # | severity | finding |
|---|---|---|
| 1 | high | swept and change estimates omit two fixed quadratures; wrong by up to 5e6 times with status ok once the surface moves by about 1e-3 bohr |
| 2 | medium | nothing carries or checks the symmetry of a perturbation; an axis-breaking one returns ok and non-conserving numbers |
| 3 | low | one decision at rounding level: for a molecule translated 100 bohr the fused build forms 8 surface panels, the default 9 |
| 4 | low | two small residues of the swept rounding estimate |

### 1. The response estimates miss two quadratures

* `exact_shift` (qti_response.c) forms `V(y) - V(x)` as the integral of the Jacobian along the normal with **2 Gauss
  points**. The fine and coarse solutions for eta both use it, so their difference cannot see its error.
* `seg_eval` integrates `f + df` across the swept strip with **3 Gauss points**, again for both.

Neither appears in `qti_error`. Judged against my quad method, status `ok` in every row:

| state | largest displacement, bohr | swept error / estimate | change error / estimate | change error / effect |
|---|---:|---:|---:|---:|
| gatea-gauss, dial x 1e4 | 2.7e-4 | 0.13 | 0.06 | 2.5e-16 |
| Gaussians near the bifurcation (2 alpha d^2 = 1.02) | 7.7e-4 | 7.0 | 6.9 | 6.3e-14 |
| Gaussians, tilted, weights 1 and 0.6 | 1.35e-3 | 15 | 1.9 | 7.8e-15 |
| the same, dial x 10 | 1.36e-2 | 1.6e5 | 1.8e4 | 6.9e-11 |
| **gatea-gauss, dial x 1e6** | 2.8e-2 | 5.1e6 | 1.3e6 | 5.3e-9 |
| **gatea-slater-curved, dial x 1e6** | 0.83 | 9.9e5 | 7.8e5 | 5.8e-9 |
| Slaters, weights 0.8 and 1.9, large dial | 2.45 | 5.0e6 | 4.1e6 | 3.8e-8 |

The factor 1e6 is one the demonstration (iii) itself runs (there as full integrations, which are right). In every case
I ran, the changed values are within 4e-8 of the effect: mostly the estimate is what is wrong; at 2.45 bohr the error
also exceeds what the response asks (1e-8 of its integrals of magnitudes; N and Q by 2 to 3.5 times), so ok is wrong
there too. The five gate states move by at most 8.1e-7 bohr, which is why they pass; nothing in the construction makes
the estimates hold. The reported displacement of the (3,-1) point (no estimate) is off by 9e-10 relative where it is
1.4e-2 bohr and by 9e-9 where it is 6.6e-2. The first-order result inherits the excess through its linearisation term
(ratio just above 1).

Cause confirmed in a copy (`patched/`): 8 points along the normal alone removes the excess up to 1.4e-2 bohr (what is
left near the bifurcation is finding 4); with 10 points across the strip as well it is gone at 0.83 and 2.45 bohr too
(ratios 0.02 to 0.13). The strip rule alone changes nothing at 1.4e-2. Required: estimate both rules (a second order,
or a pair, with the difference in `qti_error`) and refine or report unresolved; add a large-displacement case with a
reference to the tests.

    cd /home/ecbrown/.cache/qtaim-180/review/item6/mine && ./judge p:gatea-gauss 20 1000000

### 2. A perturbation that breaks the axis is accepted

`qti.h` says of the perturbed system that "the symmetry declaration of the problem must hold for it too". `qti_response`
takes no declaration for it, and `qti_dflow_meridian` does not call `tripwire`. `nonaxial.c`: base gatea-gauss-tilted,
perturbation = a designated electric field normal to the axis (`toylc_build_delta`). Result: `ok`, `dN_A = -1.328e-3`
and `dN_B = -1.328e-3` (they must cancel), estimate 5.4e-18; dJ0 changes sign round the axis. The gate driver is
protected, because its adapter declares the perturbed state too and clause (4) would refuse it; the integrator is not,
and the controls in `test_qti` cover selector states only.

Calling `tripwire` on the perturbation sample (`trip/`) refuses that case and leaves the five gate rows unchanged to the
printed digits, **but it is only a partial repair**: with the field turned into the sampled half-plane
(`nonaxial_es.c`) it returns ok again, `dN_A = dN_B = -1.252e-3`. Required: `qti_response` takes the perturbation's
declaration and refuses without it, as the problem does; the tripwire (better at a second azimuth too) behind it; and a
control in the tests.

### 3. A decision at rounding level

The header says decisions are kept away from rounding. The likely place: a panel grows when its Chebyshev tail is below
`0.05 curve_tol size`, 1e-16 times size, and is accepted below 2e-15 size, while coordinates 100 bohr from the origin
round at 1e-14. For gatea-gauss-offset translated by (100, -50, 30) the perturbed surface has 9 panels in the default
build and 8 with fused operations (`judge`, `judge_fma`; both runs report unresolved). On the five gate states the two
builds do identical work (panels, flow evaluations, cells, rounds, points) and all 520 printed values agree within their
estimates; on 15 other states panels and cells are the same.

### 4. Small

With both repairs of finding 1, the swept error is still 1.04 times its estimate near the bifurcation (the rounding term
does not know that eta is ill conditioned there), and 47 times for tight Gaussians (alpha = 8), where the error is 2e-25 of the
effect (the change is covered). Neither matters at present sizes.

## The estimate leg of the pass mark away from the presets

On the presets (i) passes "estimate at most 1e-6 of the effect" with a factor 2 to spare (4.9e-7). Its estimate is the
rounding bound of two integrations, 16 eps int |f| each, and the true errors are 11 to 100 times below it. For a smaller
effect it fails this leg although the value meets it: Slaters with weights 5:1, effect 3.9e-9, (i) estimate 4.0e-6 of
the effect, true error 1.4e-7. The response (ii) meets both legs there by orders of magnitude. I count this as a limit
of differencing, not a fault; (i) should not be promised for effects below about 1e-8.

## What I checked and found right

* **Claims reproduced** (`qti_gatea --threads 2`): (i) 5.9e-9 / 4.9e-7, first order 2.3e-8 / 2.3e-8, swept
  1.1e-15 / 1.1e-14, seven factors 5.9e-9 / 4.9e-7, extrapolated 5.9e-10 / 5.5e-8 (worst true / worst estimate over the
  presets), all rows "met", 1 and 2 threads bitwise identical; `test_qti` 94 checks, none failed.
* **Independent judge.** `third6.c` (my quad-precision method of the gate A reference review: explicit Pauli matrices,
  own separatrix, tanh-sinh quadrature; extended here to unequal exponents and smoothed nuclei; nothing of the toy,
  reference or integrator) against the integrator on the five presets: absolute N, M, Q of both states, their
  differences, the fixed, swept, changed and linear parts all inside their estimates; the (3,-1) point and its
  displacement agree to 2.3e-16 or better. The (i) errors relative to the effect are those the driver prints.
* **Other states** (`judge`): tilted spin and large dial; c = 3, 5, 1.001 and infinity; near bifurcation; tight and
  diffuse; zeta R = 20; weights 5:1; **unequal exponents (Gaussian and Slater, outside the reference family; for the
  Gaussians the surface is not star shaped)**; smoothed nuclei; a molecule translated 100 bohr. Absolute values and differences
  of two full integrations were inside their estimates on every state that ran (the translated one after taking out the
  toy's normalisation error, below), and so was the changed value of the response wherever the displacement stayed
  below 5e-4 bohr.
  Refusals were honest: c = 1.0000001 (degenerate saddle), and smoothing 0.05 / 0.08, where `toylc_find_cps` misses a
  maximum and the Poincare-Hopf check refuses.
* **The driver's supplementary cases** (`--extra`): 16 of 16 meet the mark.
* **The symmetry declaration** (adapter): clauses (1) to (5) read; the basis re-derived (one spinor chi, real s-type
  functions: `|sigma . grad f chi|^2 = |grad f|^2 |chi|^2`, so J0 is axial for centres on the axis; the single spinor is
  held by the rebuild of clause 5); its negative controls in `test_qti` pass.
* **Silent caps:** by reading, each iteration, depth, cell, segment and panel limit ends in a status or in a
  conservative fallback (undecided roots take every angle). I found none that is silent.
* **Estimates of full integrations** under translation: N_A / (N_A + N_B) is invariant to 4e-15 out to 1000 bohr and
  the status turns to unresolved from 100 bohr.

## For the toy (not the integrator)

The closed-form normalisation loses digits for a molecule far from the origin: N_A + N_B - 1 = -3.0e-13 at 30 bohr,
-3.1e-12 at 100, 1.6e-10 at 1000 (fused build). At 30 bohr the integrator reports ok with an estimate of 6e-15; it cannot
see the normalisation. `toylc_find_cps` misses a maximum at a sharply smoothed nucleus (zeta 1.2, smoothing 0.05).

## Not checked

The builder's clang, -O0 and sanitizer runs, and no sanitizer run of my own on the integrator; four threads (I was
limited to two); MSVC and macOS; the audit ascent
beyond reading it; the refused topologies; anything of the toy after adc80b4.

## Reproducing

`/home/ecbrown/.cache/qtaim-180/review/item6/`: `src/` (export), `build/integrator`, `build/fma`
(`-DQTI_FP_CONTRACT=fast -DCMAKE_C_FLAGS=-march=native`), `patched/` and `trip/` (my copies), `mine/` (`judge.c`,
`third6.c`, `nonaxial.c`, `nonaxial_es.c`, `trans.c`; logs `case*.log`, `est*.log`, `pre_*.log`, `fma*.log`,
`trans*.log`, `nonaxial*.log`), `gatea_run.log`, `gatea_fma.log`, `gatea_extra.log`, `test_qti.log`.

    cd mine; S=../src/dev/integrator
    gcc -O2 -std=gnu17 -fcx-limited-range -I . -I $S -I $S/gatea -I ../src/dev/toylc judge.c third6.c $S/gatea/qti_toy.c \
        ../build/integrator/libqti.a ../build/integrator/libqti_toylc.a -fopenmp -lquadmath -lm -o judge
    ./judge                      # lists the states
    ./judge 11                   # one of them
    ./judge p:<preset> 20 <dial factor>
