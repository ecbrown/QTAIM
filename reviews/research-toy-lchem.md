# Review: research-toy-lchem (a toy electron density with exact atomic surfaces)

**Public edition status, 2026-12-08.** The page is withheld pending independent checks of the
published maps and numerical outputs, or a revision limited to individually checked results.
The review below remains the record for the claims and tested quantities within its scope.

**Realignment (2026-12-11, re-pinned 2026-12-12): full review pending: Gemini, after 2026-12-12 20:48 CST.** The page now
runs the toy at commit `ceb34c0` of this repository, and no longer commit `5004a72`, which the verdict and the lists below
cover. `ceb34c0` is `ca9a063`, the toy's tip of 2026-12-11 (its development commit `08fe79e`), with three changes that
Codex proposed in its review of 2026-12-11 (`reviews/toy-followups-codex-2026-12-11.md`) and that the maintainer decided on
2026-12-12 to apply: (1) `toylc_eval` and `toylc_eval_jet` return `TOYLC_EINVAL` for a result that is infinite, where they
returned `TOYLC_OK` with it, and only a NaN was an error; (2) `toylc_build` no longer refuses a finite parameter for its size
where the model does not use it (the strain tensor of a rotation, the direction of a strain, the smoothing length of a
Gaussian, `vp_smooth` where no vector potential acts); (3) the note on the stack in `TOY_LC.md`. The module and the native
values were rebuilt with `dev/toyweb/build.sh` (clang 23.1.5; gcc 16.2.1, glibc 2.44), and are now:

- the module: 310958 bytes, sha256 `f6686abe32fb1f83500420b0208693e31f86320ae6b0e265563625642764dd4a`
  (at `ca9a063`: 309684 bytes, sha256 `7417436779307efb7c060ef2b04ce4b5949e94a2af844c9289aa20c55327fd19`; at `5004a72`:
  290487 bytes, sha256 `1dce7df84ada0dc4f4a7ab8a3e3cf96e2715b8ca4618a55450b2506afda04a9e`);
- the native values, `toylc-native.js`: sha256 `279cc1bd8d2ae6d8b23d3db42ac97fe0d8d83a401b3aca8e1333f0c0f79a866d`
  (at `ca9a063`: `8253a66ecd949d55d2e43fd780e8596dd854778d95f7d7cddadc9465be4d907e`; at `5004a72`:
  `30fd900fbb54473cfa1c6cd6118e0b89f7ddd0b3ea98720a8b5c6e1cf5cbed6c`). The values are those of `ca9a063`: the file differs
  from the earlier one in the line that names the commit, and nowhere else.

The toy differs between `5004a72` and `ceb34c0` in the same nine source files as `ca9a063` did (`toylc_build.c`,
`toylc_quadnorm.c`, `toylc_eval.c`, `toylc_drive.c`, `toylc_cps.c`, `toylc_nuclei.c`, `toylc_gsum.c`, `toylc.h`,
`toylc_internal.h`), among them new calls of `malloc`, and nine numbers of one native case differ in their last digits, by at
most 3.65e-15 relative.
`dev/toyweb/check.sh` runs the page and its agreement check in headless Chrome; with
Google Chrome 159.0.8154.58 it gives 11365 values in 46 cases, 0 outside their guard. In `page-check.js`, the page's
own code, which was not reviewed line by line, the agreement check now makes its view of the stack anew in each case
(the toy allocates, so the memory can grow and detach an older view), and the provenance row says that the source was
made public.

The article changed in four places and nowhere else: (1) the note at the top, "A test page", which named the commit the
page runs, now says that the reviews covered the toy up to `5004a72`, that the page runs `ceb34c0`, names the nine
files and the new calls of `malloc`, and says that the difference awaits review; (2) the last sentence of the Partly
reviewed paragraph under "The model" says the same; (3) the last item of the list under "What this toy is, and what it
is not", which said that the source is not yet public, now says that it was made public on 2026-12-11, where it is, and
that the commit numbers other than `ceb34c0` belong to development history that is not yet public (the review line of
that section says that its text was reviewed on 2026-12-05, so that item is text that was not reviewed); (4) under "This browser
against a native build", the sentence on the source of the module says that it was made public and in which folders it
is (the review line there, about the check of 2026-12-05, describes the module of that date and is unchanged). No claim
of a `Reviewed` or `Partly reviewed` line is changed. On 2026-12-12, when the page was re-pinned to `ceb34c0`, the commit
number in (1), (2) and (3) was changed from `ca9a063` to `ceb34c0`, and nothing else in the article. Until the full review,
the verdict and the lists below describe the page as reviewed at `5004a72`.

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
