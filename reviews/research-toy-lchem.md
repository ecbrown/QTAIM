# Review: research-toy-lchem (a toy electron density with exact atomic surfaces)

**Public edition status, 2026-12-08.** The page is withheld pending independent checks of the
published maps and numerical outputs, or a revision limited to individually checked results.
The review below remains the record for the claims and tested quantities within its scope.

**Realignment (2026-12-11): full review pending: Gemini, after 2026-12-12 20:48 CST.** The page now runs the toy at commit
`ca9a063` of this repository, the toy's tip (its development commit `08fe79e`), and no longer commit `5004a72`, which the
verdict and the lists below cover. The module and the native values were rebuilt with `dev/toyweb/build.sh` (clang 23.1.5;
gcc 16.2.1, glibc 2.44), and are now:

- the module: 309684 bytes, sha256 `7417436779307efb7c060ef2b04ce4b5949e94a2af844c9289aa20c55327fd19`
  (before: 290487 bytes, sha256 `1dce7df84ada0dc4f4a7ab8a3e3cf96e2715b8ca4618a55450b2506afda04a9e`);
- the native values, `toylc-native.js`: sha256 `8253a66ecd949d55d2e43fd780e8596dd854778d95f7d7cddadc9465be4d907e`
  (before: `30fd900fbb54473cfa1c6cd6118e0b89f7ddd0b3ea98720a8b5c6e1cf5cbed6c`).

The toy differs between the two commits in nine source files (`toylc_build.c`, `toylc_quadnorm.c`, `toylc_eval.c`,
`toylc_drive.c`, `toylc_cps.c`, `toylc_nuclei.c`, `toylc_gsum.c`, `toylc.h`, `toylc_internal.h`), among them new calls of
`malloc`, and nine numbers of one native case differ in their last digits, by at most 3.65e-15 relative.
`dev/toyweb/check.sh` runs the page and its agreement check in headless Chrome; with
Google Chrome 159.0.8154.58 it gives 11365 values in 46 cases, 0 outside their guard.
The article names both commits and says that the difference awaits review. No claim of a `Reviewed` or
`Partly reviewed` line is changed; the last sentence of the one under "The model", which named the commit the page runs,
now names both. Until the full review, the verdict and the lists below describe the page as reviewed at `5004a72`.

**Verdict: passed** (2026-12-05), by an independent AI reviewer agent, for `dev-site-toy-page` `cff1f07` with the
changes of that review applied (reviews/site-toy-2026-12-05.md).

## Checked

- Mathematics re-derived: the model's J0 and current; the Gaussian pair's J0, its derivatives and the argument that
  every critical point lies on the axis; the Slater pair's zero-flux sheet and its critical points; the population
  integrals; the Slater J0 next to a point nucleus at finite c; the Gaussian pair in a field; the current of a common
  spinor in a magnetic field and the statements about the two magnetic settings; the transport formulas, continuity and
  the carried surface of the moving density; the quantum-nuclei widths and the mass-weighted field; what the sum over
  critical points above the floor means; the contact energy (epsilon is the 1s contact energy with moments aligned,
  minus that with spins aligned).
- Text computed by the page, read in a headless Chrome dump of the whole page against its prose.
- Numbers recomputed independently: the exact population and bond point at field 0.03; the carried surface's crossing,
  the nearest bond point and the largest relative normal gradient at t = 0.4; the contact energy against the hydrogen
  hyperfine splitting; the toy's magnetic current against the derived formula.
- Numbers reproduced from the toy's source (commit `5004a72`, not yet public; checksums as in PROVENANCE.txt): the
  page's module byte for byte and the native values. Against the page's earlier build from toy `b30cb62`, no recorded
  native value moved outside the six critical-point cases (the toy's later changes were not reviewed here).
- An automated run in headless Chrome moves every control, and the agreement check passes (11365 values in 46 cases).
- Statements about earlier reviews against their records. That those reviews were by AI reviewer agents, as the
  opening box now says, was stated to the reviewer by the coordinating session; the records do not say.
- Licences: the wasi-libc and compiler-rt licence files equal the installed packages byte for byte; musl's
  COPYRIGHT has the checksum NOTICE.txt states.
- Citations: both are tagged [record] or [secondhand]; the multicomponent reference agrees with the research code's
  source list. No full text was read.
- Mechanics: the page parses; no exclamation mark, bold variant or stray backtick; the figure recompiles from its
  `.tex` byte for byte.

## Not checked

The interface code line by line; the critical-point search as an algorithm; the basin maps and isosurfaces, and the
page's other computed figures, by an independent method; the CODATA constants against their publication (compared
from memory only); the timing tables; the toy's changes after `b30cb62` as code;
whether musl's COPYRIGHT is the copy carried by the linked wasi-libc (not verifiable without a download; the version
number the notice gave has been removed); Firefox, Safari, macOS, Windows, touch.
