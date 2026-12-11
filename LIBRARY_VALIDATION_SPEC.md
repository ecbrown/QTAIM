# Library repair-and-validation pass (approved by the maintainer 2026-12-04; starts after fix2 and ints are merged)

Goal: every public output of libqtaim is either validated against an independent route, repaired, or removed/labelled.
1. Inventory every public function and every field of every public result struct (C header, Wolfram bridge, native WL).
2. For each: an independent reference (analytic limit, PySCF/critic2/own quadrature, stored reference data); a test that
   checks the value itself per atom/pair, not only totals or closure; convergence with grid/tolerance; achieved error
   reported by the routine where possible.
3. Known defects to close: "certified" flag is a sampled heuristic (interval certificate with stated domain, or rename);
   critical-point search misses far-tail sets that cancel in Poincare-Hopf; delta_pair_out all zeros; lambda_loc returns
   N; correlated IQA closure (LiH full CI off 0.2 Eh); grid-independent basin bias about 5e-5 e; anything still open from
   fix2/ints and the audit (reviews/audit-2026-12-04.md).
4. A validation table (docs-quality markdown): output, reference, tolerance, status. Unvalidated outputs say so in the
   header comment.
5. Triple stack: C, Wolfram C bridge, native Wolfram agree, and parity is never reported as validation.
Gate: all tests run to completion; no output marked validated without the independent comparison in the repository.
