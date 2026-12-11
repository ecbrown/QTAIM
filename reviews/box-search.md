# Review: certified box search (branch boxsearch, commits 2d6d54b, a879342, 06ef549; BOX_SEARCH.md)

## Verdict (2026-12-04): changes required. Do not bring it into libqtaim 1.7.1 as it stands.

Reviewer: an AI reviewer agent (Claude, Anthropic) that did not write the code. This is not a human review.
A false "COMPLETE" with a critical point above the floor missing was produced (B1), and with icx the enclosures
themselves are false (B2). No error was found in the numbers of BOX_SEARCH.md section 9; those tables were not rerun.

## Blocking

**B1. The exp enclosure is false for x in [-230.163, -230].** `toy/qtaim_box_iv.h`, `qbx_exp_point`: for x <= -230 the
upper bound is 1.1e-100, but e^-230 = 1.29499819e-100. Against `__float128`, 685 samples fell outside, relative excess
up to 0.15. `test_box.c` samples only down to -229.
Reproducer: two s Gaussians (alpha 0.5) at z = +-sqrt(2 * 230.05), linear weights 1e100, floor 0.97 times the density
at the midpoint, domain from `qbx_domain_for_floor`. Result: `complete = 1`, n b r c = 2 0 0 0, sum 2; the bond point
is set aside as "below floor". Same at 230.01 and 230.1 and with n_init 7 or 8. Control at 229.0: bond point certified.
The tail bound uses the same function. With ordinary weights and floors such as 1e-8 this band cannot matter in
practice, but the certificate is wrong. Fix: upper bound at least 1.2950e-100; test across [-231, -229].

**B2. icx builds certify with false enclosures, silently.** oneAPI 2026.0 defaults to `-fp-model=fast` and
flush-to-zero; `__FAST_MATH__` is not defined, so the guard passes, and the repository's CMake adds only
`-ffp-contract=off`. `test_box_c` built that way fails 2 of 71 (exp, cos/sin). Direct check, 300 000 samples each:
exp outside in 28 687 (relative 7e-15), cos outside in 289 192 (absolute 1.1e-11 against a margin of 1.4e-14). With
`-fp-model=precise` or `strict`: none. `h3-ring` toy4 at floor 1e-3 gave the same counts as gcc, so the failure does
not show in the output. Fix: set `-fp-model=precise` (or strict) and no-ftz for IntelLLVM, reject `_M_FP_FAST`, and add
a run-time self-check (rounding, subnormals, one reduction known to break under reassociation).

**B3. A reversed domain or window is reported COMPLETE.** `box_scan -f 1e-3 -t 5 1 toy4 h3-ring` prints "COMPLETE"
with 0 zeros; `qbx_search` with lo > hi on a two-Gaussian model returns `complete = 1`, 0 roots. A NaN floor is also
accepted (acts as 0). NaN or infinite bounds and scale 0 end incomplete. Fix: refuse non-finite or unordered options.

## Not blocking; resolve or state before it is a library completeness check

- `complete` does not depend on cusp classification. `qbx_cusp_class` stops at half width about 1.4e-7 and a failure
  only leaves the cusp unlisted. In near-regular nuclei (relative excess 2e-7 to 1e-8) the cusp was missing, but those
  runs were incomplete for other reasons; no false complete was obtained. Make it explicit: every cusped nucleus in the
  domain is classified or proved regular, else not complete.
- `qbx_track` analyses folds over the parameter range moved inward by the padding (`lo[p] = qbx_up(c - r)`). Where the
  segment growth fails, a sliver of a few ulps on a shared face is not analysed. From reading only; not demonstrated.
- `complete` speaks of the domain. The result does not record the tail bound, and changing `rho_floor` after
  `qbx_options_default` does not move the domain. A library call should return the bound and refuse the R^3 wording
  when it exceeds the floor.
- Rounding mode and host-set flush-to-zero are not checked at run time. Runs under upward and toward-zero rounding gave
  the same counts (not a proof).
- Library readiness: `abort()` on allocation failure, `FILE *` progress, int counters, no status vocabulary,
  dependence on `qtoy_sym_eig`, nothing in the public header or amalgamation.
- MSVC was not tried (here either). `/fp:strict` is set in CMake; the header guard would not catch `/fp:fast` in
  another build. `/W4 /WX` on `box_scan.c` and the test (`fopen`, `tmpfile`) is likely to need attention.

## Checked and held

- `test_box_c`: gcc 16.2.1 and clang 23.1.3 with `-march=native`: 71 checks, 0 failures.
- cos and sin: about 4e6 points including multiples of pi/2, and 200 000 intervals with interior extrema, against
  `__float128`: all enclosed. exp: all failures were in the band of B1.
- Jets against an independent `__float128` evaluation of the density (Richardson finite differences), 500 random models
  (Gaussians to l = 8, Slater kinds with and without smoothing, linear terms, static and time dependent), boxes from
  width 1e-15 to 1: 332 440 containment checks, none outside. Tail bound: 1e6 samples, no violation.
- 120 random Gaussian s/p models, floor 1e-4: all complete; 5 770 multistart Newton hits, none without a certified
  root; no duplicate roots.
- Two-Gaussian pitchfork: 3 points down to offset 1e-8, 1 point at -1e-8 and below, incomplete within 1e-10.
  Translation by 1e3, 1e6 and 1e12 complete with the same count; 1e9 incomplete.
- Read and found consistent: Krawczyk (point and parametric), the linear solve for dt/dp and d2t/dp2, fold logic,
  inertia by diagonal dominance, mean-value and Taylor forms, tail and hull arguments, cusp tests, root identity.

## Not done

ASan/UBSan, MSVC, macOS, BSD; independent brute force for 4D points and folds; rerun of the section 9 tables.
Scripts: `~/.cache/qtaim-boxrev/t/` (`fc.c` B1, `ic.c` B2, `dom.c` B3, `kern.c`, `bf.c`, `cusp.c`); not durable.
