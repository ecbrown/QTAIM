# Review: essay-table-method (does the table method help with the integrals of QTAIM?)

**Verdict: passed** (2026-12-05), by an independent AI reviewer agent, for `dev-site-essay-table` `bea5854` (research
code rfwb `4206db6`) with the changes of that review applied (reviews/site-essay-table-2026-12-05.md).

## Checked

- Re-derived by the reviewer: the table formula and telescoping identity; the order-m coefficients
  C_j = sum over n > j of (-1)^(n-1-j) p_n^(n-1-j), with C_j = p_(j+1) - C'_(j+1), giving the second-order boundary terms;
  the added total derivative; the two integrations by parts in space; the surface step, the curvature identity
  (the surface divergence of (n.w) n is (n.w) times that of n), the rim and edge terms; the isotropic case and Green's
  second identity; the two kinetic functionals; on a zero-flux-following region the equality of their first variations,
  which Bader's eqs. 5.93 and E5.10 obtain independently; the cusp and far-sphere arguments; the radial table,
  recursion, series and remainder; the hydrogen ball.
- Checked by the author's script `check_identities.wls`, rerun: 40 of 40 (the table to order 8, general first
  variations to order 4, the total derivative, the integrations in space, the surface formula on a ball and a half ball,
  the two functionals, hydrogen, the radial table, and the moving constraint on a plane curve by quadrature).
- Bader 1990 read against the research code's copy: pp. 28-31; pp. 147-148 with eqs. 5.45-5.53; pp. 154-164 with
  eqs. 5.93, E5.6 and E5.8-E5.10; p. 377 with eq. 8.102. Each supports the sentence citing it.
- Numbers: the arithmetic table reproduced by the author's generator byte for byte and recomputed with the reviewer's
  own high-precision reference from the program's binary64 values.
- Mechanics: the page parses; the two figures recompile byte for byte and were read; the build has no problems; the
  page was read as rendered by headless Chrome.

## Not checked

The surface divergence theorem (standard, stated as such); the bent-beam model's origin; Firefox, Safari, touch.
