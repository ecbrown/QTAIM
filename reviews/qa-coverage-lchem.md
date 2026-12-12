# Independent review: `qa-coverage-lchem`

**Verdict: passed** (2026-12-04, second pass), for `site/articles/qa-coverage-lchem.html` with sha256
`7969a8d17db93f5addcaab0bc6e965fbfc4382d867bc98fe7e910554fdb48f61`.

Second pass. R1–R20 are applied; the optional `qa-crystal-surfaces` link of R11 is not added, which is acceptable. The
text of the page was compared with the reviewed copy (`build/handoff/qa-coverage/reviewed.html`) and `data.json` with
`data.reviewed.json`. Besides R1–R20, "included" without limits was dropped from the list of status words (no row uses
it), the status chips no longer wrap, and `page.py` was restructured around a `release` block. A copy of `page.py`
with its two outputs redirected to the scratchpad reproduced the page and the entry exactly. The nine known issues
equal the README's at d7edbb1. The page parses as XML; it has no exclamation mark, backtick, bold mathvariant or the
words "proved" and "proven"; the `lean_names` exist in the ledger as proposed, and `approvals.json` is empty. At 1000
and 500 px (same stand-in wrapper) nothing overflows or clips; not every slice was reread by eye.

**Further README warnings.** None of the faults of section 4, if added to the README as worded there, would make a table
cell false. Section 6 would remain a correct list of what it quotes but no longer the whole README list, and its closing
sentence "The table adds further limits" would then name items the README also has. The page need not wait. Because
`page.py` reads the README at `HEAD` and asserts nine items, the next rebuild will stop until the count and that sentence
are updated; setting `"ref": "d7edbb1"` and saying "as the README listed them when this page was built" would avoid
that. A warning that reports a different behaviour from a cell would need a new check.

## First pass (page sha256 `cf61c586c60ae68678e60747fd1e0305fa2ef2e8c19ab1691f555dd50cfe9673`): changes required

The sections below, including their "old" and "new" text, refer to that first version.

Page reviewed: that version of `site/articles/qa-coverage-lchem.html`, unchanged while the first pass ran, with
`build/handoff/qa-coverage/{data.json,page.py}` and `build/handoff/entries/qa-coverage-lchem.json`. The reviewer did not
write the page and edited neither it, its data nor its generator; nothing was committed.

Blocking findings (since resolved):

1. **The interaction-energy cell reports a 1.5.0 result as a limit of 1.6.0.** The figures -7.796 against -7.998
   hartree (LiH) and 5e-4 (H2) were measured with `libqtaim.so.1.5.0` (`build/handoff/research-dmrg-qtaim/lib.py`
   loads it; `reviews/audit-2026-12-04.md` traces them to that run and did not rerun them). The release's
   `CORRECTNESS_AUDIT.md` carried them over. On 1.6.0 they do not recur (section 3c).
2. **The known issues are out of date.** `HEAD` moved during the review (37946db, 1edc684, then d7edbb1) and the README
   now lists nine items for 1.6.0; the page copies six. `page.py` will stop on `known_issue_count`.
3. **"Nothing was rebuilt or rerun"** was true of the page as written; running the release shows faults that several
   cells do not mention (section 4).
4. Several cells under- or overstate (section 2).

## 1. Method

- Release: `git archive v1.6.0` (commit 11083e4) into `/tmp/claude-1000/s/316675546563/scratchpad/rev/`, built out of
  source (gcc, CMake, Release, Wolfram off); `libqtaim.so.1.6.0` sha256
  `e3877398e9a089081823f0dfd0e98c11f7b8999dc431e75bede676f4adaac65f`. The extracted tree matched a second fresh export.
  No test suite was run. Programs and logs are in `.../rev/run/` (scratch, not durable).
- Full-CI densities: PySCF (`~/src/pyscf/env`), LiH 6-31G at 3.015 bohr and H2 cc-pVDZ at 1.4 bohr, natural-orbital
  `.wfn` plus `qtaim_wfn_set_active_2rdm`.
- Lean: `ledger.json`, `annotations.txt`, `HEADLINES.md`, module sources, `reviews/lean-proofs-2026-12-04.md` and
  `reviews/lean-headlines-2026-12-04.md` (written after the page). Lean was not built.
- Pages: `docs/` at `HEAD`, `site.json`, `site/audit-notices.json`. Page notes were spot-checked by text search, not
  by rereading every page.
- Render: Chromium at 1000 and 500 px, with the head and navigation of a published page as a stand-in for the site
  build. No element overflows and no table cell clips at either width; the table stacks at 500 px. Cosmetic: at 1000 px
  some "audit notice" chips break over two lines (`table.cov .tag { white-space: nowrap; }` would stop it).

## 2. Cells

Checked and found right: tag and commit; the density, derivative, loader and libcint statements; the critical-point
seeding; the critic2 test (formaldehyde, tolerance 3e-4) and the 3 millihartree water and LiH tests; dipole and 0.001
volume; `E_virial = -G`; the H2+/HD+ model limits (fields, NaN cases, 7 bohr, cavity); `.wfx` field values read and
unused; the model crystals; the audit-notice marks; the ladder correction notice and the later change of its routine
(0f66d01 is not contained in the notice commit c3628de and is contained in v1.6.0); only `lean/STANDARD.md` is tracked
under `lean/` at `HEAD`, at the tag and at the local `origin/master` ref (d7edbb1; not fetched anew); no Lean approval
record exists. Section 1's identity (the upright L as the integral of the script density) follows the repository's
notation rule; the Bader 1990 book citation is the project's standard one and was not rechecked against the text.
The page and the replacement strings below were checked for XML parsing (page), exclamation marks, backticks, bold
mathvariant and the words "proved" and "proven". The "None" Lean cells (Breit, projector, quantum nuclei, photons, weak interaction) hold: searches of
`annotations.txt` find those subjects only in "does not show" and departure clauses.

Replacement text follows. It carries no number from this review's scratch runs. Field names are those of `data.json`.

### R1. `page.py`, section 2, "Released library"

Old: `nothing was rebuilt or rerun for this page.`
New: `where an entry rests on running the library, the independent review of this page built the tagged release and ran
small programs, not its test suite.`

### R2. `page.py`, section 2, "Published pages" (the Ladder is not among the pages marked passed in `site.json`)

Old: `reviewed pages of this site.`
New: `reviewed pages of this site, and the Ladder overview, which carries a correction notice.`

### R3. `page.py`, "Lean" wording (the ledger records every statement as proposed, none reviewed or approved)

- `Statements bearing on many rows have been written, and all are under review: none has been approved, including`
  -> `Statements bearing on many rows have been written, and all are proposed: the maintainer has approved none, including`
- Cell prefix `<b>Statements under review.</b>` -> `<b>Statements proposed, none approved.</b>`
- Section 3, `a statement under review` -> `a proposed statement`
- Meta/card, `which Lean statements are under review` -> `which Lean statements are proposed`

### R4. Row `density`, `library`: append

`The in-memory constructor overflows the stack for an occupied function with angular momentum above 6 (known issues below).`

### R5. Row `cps`

`library`: replace `The search can miss points.` with
`The search can miss points, and does so on the release's own lithium hydride test wavefunction, where further critical
points lie on the axis beyond lithium although the count already reads 1. The routine that refines one point can report
success without having converged.`

`lean`: `The type of a critical point under changes of coordinates; the counting relation for smooth functions under
stated conditions, which exclude the cusps at point nuclei; conditional statements about bond paths along a line and
about critical points forced by symmetry; an interval test for model sums of Gaussians, which are not molecular
wavefunctions; an example showing that a test at sampled points does not show that a zero exists.`

Page note `atlas-tetrahedrane`: `an atlas of one molecular graph; it records that the finder of the earlier version
1.5.0 missed all four ring points`

`todo`: unchanged.

### R6. Row `basins`

`library`: after the critic2 sentence insert
`That is the only comparison with another QTAIM program in the release's tests; none compares with Multiwfn.`
After `(known issues below).` insert
`In a correlated lithium hydride calculation made in reviewing this page, one population missed the requested accuracy
while the routine reported convergence; a tighter tolerance removed the discrepancy.`

`lean` (the maps need not be one to one): `Flux and variation identities on boxes, also carried by smooth maps, which
give integrals over the image only if the map is one to one and keeps orientation; conditions under which the basins of
a smooth function cover almost all space, not shown to hold for any molecular density. No atomic basin of a molecule is
constructed.`

### R7. Row `kinetic`, `lean`

`K − G = −¼∇²ρ for real and for complex orbitals; a vanishing regional Lagrangian and a regional virial relation for
boxes carried by smooth maps with zero flux, which are integrals over the image only if the map is one to one and keeps
orientation. These exclude point nuclei; a separate identity treats the flux of the hydrogen 1s density on a box around
its nucleus.`

### R8. Row `iqa` (main overstatement)

`status`: `Partial`

`library`: `A potential energy and a total for each basin; no pairwise terms are returned, and the field for the flux
between atoms (dV_surf) is always zero. Tests on water and lithium hydride at the Hartree–Fock level compare the sum
over atoms with the self-consistent energy to 3 millihartree. A correlated pair density can be attached; no test in the
release compares the resulting atomic sum with a correlated total energy. The large mismatch listed in the release's
audit file was measured with version 1.5.0 and did not recur when version 1.6.0 was run in reviewing this page. A
natural-orbital .wfn file of a correlated wavefunction, loaded without its pair density, gives wrong interaction
energies without any error. Open-shell cases are wrong (known issues below).`

`todo`: `Pairwise terms. Corrected exchange for open shells and fractional occupations (planned for the next version).
Tests with correlated wavefunctions.`

If the maintainer wants no reliance on the review's runs, drop the sentence beginning "The large mismatch" and the old
audit figures with it; do not keep the figures without saying they are from 1.5.0.

`page.py`: the assertion on `-7.796` and `-7.998` is then unused.

### R9. Row `force`

`library`: `No routine returns an atomic force or a quantum stress tensor. The electric field of the molecule can be
evaluated, also with one nucleus left out, but no routine integrates it into a force.`

`lean` (understated; the Dirac balances are in no row but are mentioned in the projector row): `Local force and virial
identities for one particle with smooth functions; momentum and energy balances of classical electromagnetic fields on
boxes; force, momentum and spin balances for a single Dirac field with classical fields, without a projector or point
nuclei. No atomic force on an atom of a molecule.`

### R10. Row `indices`, `library`

`Not computed. The result fields exist: the localization field returns the atom's population (zero for a one-electron
system, where the exact value is the square of the population), and the array for shared pairs is filled with zeros. Do
not use either (known issues below).`

### R11. Row `solids`, `library`

Replace `The constructor that accepts any atoms and lattice returns one of these two models whatever the atoms are.` with
`The constructor that accepts any atoms and lattice returns one of these two models: the number of atoms chooses which,
and only the volume of the cell sets its size. Charges, positions and the shape of the lattice are ignored, and a slab
given with a zero third vector comes back as a three-dimensional crystal (known issues below).`

Optional: the page `qa-crystal-surfaces` was published (d7edbb1) during this review and was not reviewed here; consider
adding it to this row's `pages`.

### R12. Row `dirac`

`library`: replace `for which no test was found` with `for which no test with spinor rows was found`, and append
`The H₂⁺ and HD⁺ model adds the leading relativistic energy corrections (mass–velocity and Darwin), which are not a
Dirac calculation.`

`lean` (headline review, item 9: the statement behind "rule for choosing atoms" is a limit of a dot product):
`The first-order Lagrangian vanishes on solutions, so it singles out no region; current conservation; further
identities of the Dirac equation; conditions on a general rule for choosing atoms, and a statement that a pointwise
zero-flux condition passes to a limit of gradients, which involves no surface. Which surface bounds a Dirac atom is open
theory.`

### R13. Row `efield`, `library` (understated): insert after the first two sentences

`A wavefunction computed in a field by another program can be loaded and its density analysed, but no energy then
contains the field.`

### R14. Row `time`, `library`: after the 4 × 4 sentence insert

`That routine uses an absolute threshold and reports rank zero for a full-rank matrix with very small entries.`

### R15. Row `breit`, `lean`

`None. Several integral statements say that they do not cover Gaunt or Breit terms.`

### R16. Row `projector`, `library`

`No projector. The interface has flags by which an external plug-in can label its data relativistic, and a smooth
boundary weight that a header comment calls a Furry POVM skin; no routine applies a projector to a wavefunction.`

### R17. `known_issue_count` and section 6

`"known_issue_count": 9`. Replace the paragraph under the list with:
`The table adds further limits, among them: the critical-point search misses points; the field named certified on a
critical point is a sampled test; interaction energies of correlated natural-orbital files loaded without their pair
density are wrong; and the field for the flux between atoms is always zero. Fixes are in progress and are not released.`
Rebuild only after the README's wording is final. The page then repeats the three new items; no cell contradicts them.

### R18. `plans`, first item

`Repairs to the known issues, and a broader critical-point search.`

The order of the plans agrees with `DIRAC_MAXWELL_ROADMAP.md` (untracked).

### R19. Row `time`, `lean` (same caveat as R6 and R7)

`Transport and balance theorems for integrals written on boxes carried by moving smooth maps, which equal integrals over
the moving image only if the map is one to one with a non-negative Jacobian; charge balance of a Dirac field on a box;
and the time-dependent squared Dirac equation.`

### R20. `lean_names` additions for the new sentences (each name exists in `ledger.json`; all are proposed)

| row | add |
|---|---|
| `cps` | `Topo.bondPath_on_line`, `Topo.critical_of_symmetric` (`Certify.sampled_jacobian_test_not_sufficient` is listed) |
| `kinetic` | `Core.hydrogen_box_gauss` |
| `force` | `DiracStress.total_force_box`, `DiracStress.momentum_balance_symmetric`, `DiracStress.spin_balance` |
| `dirac` | none (`Select.zero_flux_limit_moving` is listed) |

## 3. Questions resolved by running 1.6.0

**(a) Does `qtaim_crystal_from_caveman` ignore the atoms?** Yes. Li,H in the fcc cell, Z = 11,17 at other positions,
O,H,H, and simple-cubic and orthorhombic cells of equal volume all gave densities identical to 12 printed digits to
`qtaim_crystal_create_rocksalt_lih(7.716)`, with the same k-grid, gap and counts (2,12,12,2). One Au atom gave the bcc
Li model, (1,7,12,6). A slab with zero third vector gave the 3D rock-salt model. An fcc cell with a = 8.716 gave the
density of the built-in model at that a.

**(b) `lambda_loc` and `delta_pair_out`.** H2+: lambda 0, 0 (exact 0.25 each). H2 RHF: lambda 0.999999 each, equal to
N (the determinant's value is half that). Full-CI H2 and LiH: lambda equals N. `delta_pair_out`, prefilled with NaN,
came back all zeros. `dV_surf` was zero in every run, and the source assigns it 0.0.

**(c) Do full-CI interaction energies still fail to close?** No. Both close at tight tolerance.

| system | route | sum of E_IQA | full CI | difference (hartree) |
|---|---|---|---|---|
| H2 | `integrate_basins` 24×48×40 | -1.1633968 | -1.1633987 | +2.0e-6 |
| H2 | adaptive, tol_N 2e-5, tol_E 1e-4 | -1.1633987 | -1.1633987 | +7e-8 |
| LiH | `integrate_basins` 24×48×40 | -7.9965603 | -7.9982841 | +1.7e-3 |
| LiH | adaptive, tol_N 5e-5, tol_E 3e-3 | -7.996441 | -7.998284 | +1.8e-3 |
| LiH | adaptive, tol_N 2e-5, tol_E 1e-4 | -7.9982993 | -7.9982841 | -1.5e-5 (estimate 1.1e-4) |

The 1.5.0 run used a 48×96×100 grid and gave +0.202 (LiH) and +5.0e-4 (H2). At the default tolerances LiH closes only at
the millihartree level (within the per-atom `tol_E` of 3e-3). Hartree–Fock controls: H2 +1e-7, LiH -6.9e-5 (tight).

LiH population: at default `tol_N` = 5e-5 the sum of N is 3.999534 (-4.7e-4) with both atoms `converged = 1` and angular
estimates 2e-5 and 3e-5. With `tol_N` = 5e-6 (no IQA) N(H) rises from 1.872690 to 1.873159, L(H) falls from 5.4e-5 to
-1.0e-6, and the sum is 4.000005. The default result is therefore wrong by about 17 times its estimate. The cause was
not determined: an axial scan of this density (z from -25 to 10 bohr) found no maximum besides the two nuclear ones, and
sample gradient ascents from behind Li ended near a nucleus. The working-tree `CORRECTNESS_AUDIT.md` already records
basin error estimates that can be too small (LiH hydrogen).

**(d) "Validated against Multiwfn and critic2" (README and `AGENTS.md`).** The repository does not support this as a
statement about the released library.

- In the release's tests: one comparison, four formaldehyde populations against numbers typed into
  `tests/test_qtaim_c.c` as critic2's. No critic2 input, output or version is tracked with them. No Multiwfn comparison.
- No tracked test compares critical points, bond paths, G, K, L, dipoles, volumes, interaction energies, crystals or the
  H2+/HD+ model with either program.
- Page level: `atlas-tetrahedrane` quotes agreement of libqtaim **1.5.0** basin populations with stored critic2 values
  (8.3e-5), which its review says it did not repeat, and rejects the stored Multiwfn values as a yardstick.
  `research-lih-rocksalt` checks research code with critic2. `reviews/qa-alkane-methyls.md` runs both on a page's
  numbers.
- Untracked or unreleased: `reviews/angular-integration-2026-12-04.md` compares an unreleased branch with a patched
  Multiwfn; `build/handoff/water-0004/REPORT.md` reports that Multiwfn as run differs from libqtaim on water by about
  4e-3 e because of its step size.

The page itself does not repeat the claim. Suggested README wording: `A part is meant to come here only once it is
final, checked against independent programs and reviewed. In version 1.6.0 the tests contain one such comparison, basin
populations of formaldehyde against critic2; none against Multiwfn.`

## 4. Faults of 1.6.0 confirmed by running in this review

Already warned in the README (confirmed here):

- `qtaim_crystal_from_caveman` ignores the atoms. Optional addition: `The lattice's shape is ignored too, and a slab is
  returned as a three-dimensional crystal.`
- Indices are placeholders. Optional addition: `For one electron the exact localization index is not zero but the square
  of the population.`
- `qtaim_wfn_create_raw_prims`, occupied l above 6: AddressSanitizer reports a stack-buffer overflow for l = 7 and
  l = 8 (`qtaim_md_1d_gen`, `QTAIM.c:299`); l = 6 is clean. A release build returned success for l = 8.
- He...He at 34 bohr without IQA: N = 4.000001 each, success. With IQA: 2 each.
- Geometry-only He triplet: atomic sum minus SCF energy +1.349 hartree.

Not yet warned:

1. **Critical points are missed.** `tests/data/lih_rhf_631gs.wfn`: 3 returned, (2,1,0,0), sum 1, all `certified`. An
   axial scan finds four more zeros of the gradient: z = -8.185 (ring), -6.772 (bond), -4.752 (maximum), -3.805 (bond);
   sum still 1. Wording: **`qtaim_find_critical_points` can miss critical points**, including a maximum away from the
   nuclei, while n − b + r − c still equals 1. Do not treat the list as complete.
2. **Correlated natural-orbital files give wrong interaction energies silently.** Full-CI `.wfn` without an attached
   pair density: atomic sums off by +0.081 (H2) and +0.051 hartree (LiH), status OK. The cause, a closed-shell determinant
   formula applied to any file with more than one electron, is taken from `CORRECTNESS_AUDIT.md` and
   `reviews/loader-2026-12-04.md`, which read it in the source. Wording: **Interaction energies of
   a `.wfn` file with fractional occupations are wrong**, because a closed-shell determinant formula is applied. For a
   correlated wavefunction attach its pair density; otherwise do not use them.
3. **A converged basin report can be wrong** (section 3c, LiH population). Wording: **Basin populations can miss the
   requested tolerance although the report says converged.** Check the sum of the populations and each atom's L, and
   tighten `tol_N`.
4. **`dV_surf` is never computed** (always 0). Wording: **`dV_surf` is returned as zero and is not a result.**
5. **`qtaim_refine_and_certify_cp` returns `QTAIM_OK` without a critical point.** H2+, seed (3,3,3): rho 3.7e-9,
   |grad rho| 1.6e-8; seed (8,0,1): rho 3.0e-12, |grad rho| 1.6e-11; both OK, rank 3, `certified` 0. Wording:
   **`QTAIM_OK` from the refinement routine does not mean it converged.** Check the gradient relative to the density.
6. **`qtaim_spacetime_sylvester_4d` depends on scale.** With `eig_tol` = 0, a symmetric matrix with only H01 = s and
   H23 = 2s: rank 4 down to s = 1e-12, rank 0 at s = 1e-16 and below, status OK. A diagonally dominant test matrix kept
   rank 4 down to scale 1e-20. Wording: **Rescale the matrix to entries of order one before
   classifying it.**

Reported by other reviews and not rerun here: spinor files; truncated or incomplete files; open shells reloaded from
files; basins of unlisted or non-nuclear maxima.

## Edition for libqtaim 1.7.1, 2026-12-05: reviewed

Drafted by an AI agent (Claude, Anthropic). `review.status` in `site.json` was not changed. Reviewed the same day; see below. The card in `site.json` now names 1.7.1 and 5 December.

- Built with an adapted copy of `build/handoff/qa-coverage/page.py` and its `data.json` (the originals were not changed;
  the copies are kept outside the repository). With the 1.6.0 data the adapted generator reproduces the reviewed page
  except for the new dating sentences and column heading and two audit marks added by notices since (the zero-flux page
  and the Dirac boundary page).
- Dating: the library column, known issues and audit marks are as of 5 December; the list of pages, their notes and the
  Lean column are kept as written on 4 December, and the page says so. The Lean column was not re-derived from the Lean
  files, and the published pages since 4 December were not added.
- Library column checked against tag `v1.7.1` (ba9399b): `README.md`, `include/QTAIM.h`, `tests/test_qtaim_c.c`,
  `tests/test_loader.c`. Known issues: the open items of the README at the tag, copied (sub-lists run together, one
  ratio left out, and the symmetry fault that 1.7.1 removes omitted), and summaries of the further limits in the 1.7.1
  release notes on GitHub (read 5 December; four of them were added there that day).
- Runs: `tests/data/lih_rhf_631gs.wfn` gives critical points (2,1,0,0) with 1.6.0 and (3,3,1,0) with 1.7.1;
  `tests/data/he2_34bohr_631g.wfn` integrates to 4.000001 per atom with 1.6.0 and 2.000000 with 1.7.1. Full-CI LiH,
  6-31G at 3.015 bohr, natural orbitals written with PySCF (E = -7.9982841181): 1.7.1 refuses interaction energies
  (-8) without the pair density; with it, `qtaim_integrate_basins` 24 x 48 x 40 returns 0, sum E_IQA - E = -6.4e-4
  hartree and sum N - 4 = +1.0e-5; the single-atom call at tol_N 5e-6 converges with sum N - 4 = +8.4e-7. The 1.6.0
  figure quoted on the page (4.7e-4 short with convergence reported) is that of section 3c above, not rerun.
- Marks regenerated after rebasing onto master cc3ed3b: the L_chem step-by-step page now carries a mark, the
  zero-flux page no longer does.
- Marks regenerated again on master 1099399, after further notices on listed pages.

2026-12-05, independent review of the edition for libqtaim 1.7.1 (reviews/site-171-summit-2026-12-05.md): passed for the library column, its run statements and the known issues, with the page regenerated at publication for current audit marks. Re-run on builds of the two tags: the lithium hydride critical points, the helium pair and the full-CI lithium hydride sums. Known issues 1 to 15 match the README at the tag except one omitted ratio; 16 to 21 match the author's saved copy of the release notes (the live notes were not read). Not covered: the page list, its notes and the Lean column, kept as written on 4 December; the single-atom run of the record above and the adapted generator's reproduction of the 1.6.0 page.

2026-12-05: audit marks regenerated after the text round removed banners (reviews/site-zeroflux2-2026-12-05.md).

2026-12-05: references to the spine page follow its new title, "Bader's atoms and Schwinger's action principle".
Checked independently (reviews/site-retitle-2026-12-05.md).

## Realignment (2026-12-11)

- **Page:** `site/articles/qa-coverage-lchem.html`, sha256 `aa4ffb596972e8b545fb531886da1be9eb8f62bc07325cfe56a4d1ddf288f0d0`. Before this realignment (commit 56981f8): `1badd25aecda79570723e849f738bc7226c3c977b3bbc47f504ba0f1b7a751bc`.
- **Verdict:** full review done by the Wolfram AI on 2026-12-11, final verdict FAIL (see below); second read (see below): PASS; Codex full review (see below): CHANGES REQUIRED. The verdict above holds for the text before the realignment only (the first lines above name the page text that was reviewed, sha256 `7969a8d17db93f5addcaab0bc6e965fbfc4382d867bc98fe7e910554fdb48f61`; the page at 56981f8 had changed since, so the earlier verdict does not cover that hash exactly either).
- **Class:** content and framing. The opening was rewritten and framing was added. The page therefore needs a full review and does not qualify for the quick diff check that is reserved for changes of names, terms, spellings or links only.
- **Reviewer:** the Wolfram AI (model gpt-5-mini through Wolfram AI Access, `LLMSynthesize`), approved by the maintainer on 2026-12-11 in place of the Codex review that the usage limit blocked (every `codex exec` run stopped at once with "You've hit your usage limit" until 2026-12-16). It is a different model family from the author and it is not infallible; each of its findings was judged, as listed below.
- **What changed:** The lede opens with a neutral question (which terms of the chemical Lagrangian can the released library compute?). Section 1 starts from the calculation, defines an atom as a basin of the gradient flow, and names the selector postulate and the determination theorem (with a glossary link); a sentence points to the page on the second and higher variations for what a variation of the regional action decides. After round 4, in answer to the focused second read, section 1 also states the pair: the matter action is stationary for every surface (the approved headline statement `Action.regional_action_derivative_of_vanishing`, with the vanishing as a supporting statement), and the full action is not stationary where E^2 > B^2 everywhere on a closed surface (derived in the project's notes, not yet proved in Lean). Section 2 says that on 4 December the Lean files were not yet in the public repository (it said 'are not yet'), and gains a 'Later work' item saying that both were stated after the dates of this edition and that the tables do not include them. Section 3 is headed 'No Single Percentage' (it read 'Why There Is No Percentage') and names the frame for moving nuclei, in place of the boundary of a Dirac atom, as an open question. The row on basins is titled 'Atomic Basins, Interatomic Surfaces and Populations'. American spelling (recognizing, recognized, body-centered, analyzing, analyzed, summarize). The dated table cells are otherwise unchanged; 'QTAIM' remains only in library identifiers.
- **Numbers:** compared token by token with commit 56981f8. Digit tokens added: 0 x1, 1 x1, 2 x4, 8 x1. Removed: none. The added tokens are the superscript 0 of J0, one cross reference to section 1 and, in the Maxwell field density and the condition E^2 > B^2 that were added to section 1 after round 4, the exponents 2 (four tokens) and the factor 8 of 8 pi; none was removed. The page has no SVG block. Everything else, including every value from a computation, is unchanged.
- **Data:** The numbers are those of the dated edition of version 1.7.1; none changed.
- **Checks made by the author, not an independent review:** the file parses with `xml.etree.ElementTree` inside the builder's wrapper, with no bold `mathvariant`, exclamation mark or backtick; the preview build reports 0 problems; spelling, the word "wall" and the use of "QTAIM" were scanned, and the page was compared with commit 56981f8 for words, digits or punctuation that a lost trailing space of an edit would have joined to the next word or to an inline tag (none found; the matches left are superscripts and file names, and, where a footer still has two adjacent spans, the same spans as in the baseline). Claims about the register, the Lean files and the notes were compared with lean/POSTULATES.md, lean/QtaimProofs/SelectorDetermination.lean, lean/QtaimProofs/Bridges.lean and HANDOFF.md Part 11: Selector postulate (E9) and determination theorem (dates: the register entry and SelectorDetermination.lean were added on 2026-12-11, after the 4 and 5 December dates of this edition).
- **Not done:** the reviewer cannot open links or run commands, and it checks numbers only against the data in the package; see the full review below for what that left unchecked.
- **Status:** left to the coordinator, who owns site.json. The Wolfram AI review ended after four rounds with a FAIL: the blocking finding of round 4 (that the page state the pair of stationarity statements) had been rejected, as in round 1. The focused second read then decided that the pair must be stated; I added it to section 1, and the re-run read the changed page and passed with no findings (see below). The committed page is the page that the last second read took. The Codex full review (see below): CHANGES REQUIRED. The numbers of the page are those of the dated edition of version 1.7.1; the realignment adds none.

### Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 4. **Final verdict:** FAIL.
- **What the final round read:** `new.html` (the page source; sha256 `d03823e3a09bf18bea8776c40aa4cd4dedd66958c4e75f77b70b2a81ec18d23b`) and `new.rendered.txt` (the text edition; sha256 `533561a24eb6837bf821bfe95e1a6d71c60488ebd80552d9db600955f76f0ea5`), with the word diff against commit 56981f8.
- **Committed page:** sha256 `aa4ffb596972e8b545fb531886da1be9eb8f62bc07325cfe56a4d1ddf288f0d0`. After the final round the page was changed once: the pair of statements on the stationarity of the regional action was added to section 1 (second read, below). The rest of the page is the page the final round read. After that the page was changed again, in answer to the Codex review (below).
- **Wording about proof status (2026-12-11, before round 4):** under the rule that 'proved in Lean' is said only of the 18 headline statements (1 to 14 approved; 15, 17 and 18 recorded as approved; 16 approved by the maintainer, its record to follow), the pointer sentence of section 1 now says that the page on the second and higher variations sets out what a variation of the regional action does and does not decide 'and what Lean checks about it', where it said 'and which of those statements Lean proves'. The page has no other statement of proof status in Lean outside the dated Lean column. No claim, number or equation changed; the join check was run on the result. Round 4 read the reworded page.
- **Round 1** (verdict FAIL; one finding called blocking, three minor):
  1. Blocking, section 1: the page does not state that the regional action is stationary for every surface (first-order Dirac matter) and not stationary where the Maxwell density dominates (full Dirac-Maxwell), with the Lean reference and the proof status of each. Rejected as proposed, with a pointer applied. The page makes no statement about the stationarity of a regional action: its sentence says that a Lagrangian density supplies balance laws for every region and does not choose the atoms, which is the message and is true, so there is no statement to qualify. The reviewer's replacement would add mathematics to a table page, and it overstates the notes: it says that no closed surface of positive volume makes the full action stationary 'in typical molecular cases', whereas the notes derive only that the action is not stationary where E^2 > B^2 holds everywhere on the surface. The page now points to the page on the second and higher variations, which states the matter and full-action statements with their proof status.
  2. Minor, section 2, the Lean entry: the dated snapshot and the remark that the Lean files are not yet in the public repository could be misread as current. Rejected: the paragraph is unchanged from the baseline; it already says that the column was written on 4 December 2026 and has not been brought up to date, and the 'Later work' entry says that the tables do not include the selector postulate and the determination theorem. The reviewer's replacement says that each row identifies a Lean theorem by file and name, which is false of the table.
  3. Minor, section 1: the sentence on the determination theorem omits its hypotheses and the Lean reference. Applied in part: the sentence now links the glossary entry 'determination of the atoms', which states the hypotheses and the Lean file. The reviewer's list of hypotheses and its theorem path were not copied, and 'nonrelativistic limit' was not used: the message says that Bader's atoms are the nonrelativistic case.
  4. Minor, table row 'The Density and Its Derivatives', cell 'Not Done': the American spelling is correct; no change requested. Nothing applied; the optional added sentence 'These remain known issues in the release' would add a claim that the page does not make.
- **Round 2** (verdict FAIL; one finding called blocking, one minor):
  1. Blocking, heading of section 3: 'Why There Is No Percentage' is a rhetorical question. The heading is not a question (it has no interrogative form; 'why' introduces a noun clause), it is unchanged from the baseline, and headings of the same form on pages whose reviews passed were not flagged. Applied as a precaution: the heading now reads 'No Single Percentage'. Reported to the coordinator as a point for the maintainer: the heading of section 3 of the crystal page, of section 3 of the boundary-laws page and of section 4 of the certification page keep the form 'Why ...'.
  2. Minor, the Lean cell of the row 'Four-Component Dirac Electrons': the vanishing of the first-order Lagrangian is stated under 'Statements proposed, none approved' without the Lean theorem. Rejected: the cell is the dated record of the Lean column (4 December 2026) and is unchanged from the baseline. The reviewer's replacement would turn that record into a claim of present proof status and of statements 'under formalisation', which the page cannot support. The Lean statement behind the cell (lagrangian_zero_of_diracAt) is a supporting statement, and the proof standard that the page cites says that only approved headline statements may be cited on the site as proved.
- **Round 3** (verdict FAIL; one finding called blocking, four minor):
  1. Blocking, section 2, the Lean entry: the sentence 'Apart from that standard, the Lean files are not yet in the public repository' is no longer accurate, because the review package contains Lean files. Applied in a different form, after the round: the inference does not follow (the package is a private copy and says nothing about the public repository, which neither the reviewer nor the author could inspect), but the present tense was stale, because the column is dated 4 December 2026. The sentence now reads 'the Lean files were not yet in the public repository on that date'. The reviewer's replacement was not used: it says that the page names the Lean file and theorem for each item, which is false of the table.
  2. Minor, section 1, the determination theorem: say where it is proved. Rejected: the sentence makes no claim about proof status; it links the glossary entry, which states the hypotheses and names the Lean file. At the time of the round the statement (j0_atom_determined) was a candidate headline statement that was not among the 14 approved statements listed in lean/HEADLINES.md at commit 56981f8, and the proof standard that the page cites says that only approved headline statements may be cited on the site as proved. Since then the maintainer has approved headline statement Determination.j0_selector_atom_determined (the form for a region that contains a nucleus), and j0_atom_determined is a supporting statement.
  3. Minor, section 2: separate the date of the column from the later Lean content. Applied in part through finding 1; the entry 'Later work' already says that the tables do not include the later statements.
  4. Minor, section 1: state the proof status of the vanishing of the first-order Dirac density beside the sentence that the action does not choose the atoms. Rejected for the reason given for finding 1 of round 1: the page makes no statement about stationarity, and it now points to the page on the second and higher variations.
  5. Minor, section 2: add that external links could not be checked. Rejected: it is a remark on the review, not on the page.
- **Round 4** (verdict FAIL; one finding called blocking, two minor; the committed page is the page read):
  1. Blocking, section 1: the page does not state that the regional action of the first-order Dirac matter is stationary for every surface (with the Lean reference) and that the full Dirac-Maxwell action is not stationary where the Maxwell density dominates (with its proof status). Rejected, as in round 1: the page makes no statement about the stationarity of a regional action, and its sentence says only that the action does not choose the atoms and where the page on the second and higher variations sets out what a variation decides. The reviewer's replacement cannot be used as written: it says that the vanishing is 'proved in the project's Lean development', whereas `Bridge.lagrangian_zero_of_diracAt` is a supporting statement and the approved headline that covers stationarity is `Action.regional_action_derivative_of_vanishing`; and it says that 'no closed surface of positive volume is stationary in general', whereas the notes derive non-stationarity only where E^2 > B^2 holds everywhere on the surface. The finding was raised in rounds 1 and 4 and not in rounds 2 and 3; the review prompt asks the reviewer to check each such statement for its scope and proof status, which it has read as a requirement that every page make the statement. The Gemini note below gives the text to use if the pair is wanted on this page.
  2. Minor, section 2: the link to the proof standard on GitHub cannot be verified; point to the local path lean/STANDARD.md. Rejected: the link is unchanged from the baseline and goes to the project's own repository; that the reviewer cannot open links is a limit of the review, not a defect of the page.
  3. Minor, section 6: the provenance of the release notes of version 1.7.1 on GitHub cannot be checked from the package. Rejected for the same reason; the proposed replacement says that the review bundle includes a copy of the README, which is false.
- **What the reviewer could not check:** It cannot open links or run commands, and it checks numbers only against the data in the package. The numbers of this page are those of the dated edition of version 1.7.1 and come from the library tag and from research code outside the repository (the page says so), so it could confirm only that the realignment changed no number. It could not see the public repository, and in round 3 it inferred the public state of the Lean files from the contents of its own package, which does not follow. In round 4 it could not open the two GitHub links of the page (the proof standard and the release notes) and counted that against the page. It read the Lean statements as inlined text and did not run them.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items:** verdict PASS. Two reads. The first (second1) failed on the finding that remained after round 4 and decided that the pair must be stated on the page, with sentences that follow the rule on proof status; I applied it in compact form, and the re-run (second2) read the changed page and passed with no findings. This reverses my rejection of the same finding in rounds 1 and 4 of the first review.
  - **Flagged items (from the former Gemini recheck note):** The page ended the Wolfram AI review at round 4 with a FAIL on one finding that I rejected: the demand that this table page state the stationarity of the matter action and the non-stationarity of the full action, with their proof status (the same finding as in round 1; rounds 2 and 3 raised other items). The Gemini review should judge that disposition and the page as a whole. The committed page is the page that round 4 read. If the pair is wanted on this page, the statements to use are those of the page on the second and higher variations: where the first-order density vanishes on a compact set that contains the regions, the motion of a region contributes no term to the variation of the matter action (approved headline statement Action.regional_action_derivative_of_vanishing, with the vanishing, Bridge.lagrangian_zero_of_diracAt, as its step); for the full action the Maxwell field density (E^2 - B^2)/8 pi remains, and where E^2 > B^2 everywhere on a closed surface the regional action is not stationary, a claim derived in the project's notes and not yet proved in Lean.
  - **What the last read took:** `new.html` (the page source, figure blocks replaced by a placeholder where the page has figures; sha256 `bae285f9c3ceb14f98c5e5c84696cb88b79e140246587980891a82dd631b5211`) and `new.rendered.txt` (the text edition; sha256 `5ef52406f7fcee29eec323fd850a8a8bc87f46ecf93765d30253dfe68abc12fe`). The page the last read took was the committed page at that time; it was changed afterwards, in answer to the Codex review (below).
  - **Earlier read (second1; verdict FAIL):**
    1. Blocking, section 1: the page omits the pair of statements that the message requires: that the matter action of first-order Dirac matter is stationary for every region, and that the full Dirac-Maxwell regional action is not stationary where the Maxwell term dominates, each with its scope and proof status. Applied: sentences were inserted after 'It does not choose the atoms; the selector does.', in compact form that mirrors the wording that passed on the pages on the higher variations and on the moving zero-flux surface. The reviewer's replacement text was not copied: it says that the matter action is stationary 'under shape variations of any compact region' and that the vanishing is 'recorded in the project's Lean development'; the page says instead that, where the density vanishes on a compact set that contains the regions, the motion of a region contributes no term to the variation of the regional action (the approved headline statement Action.regional_action_derivative_of_vanishing, proved in Lean), and that Lean checks the proof of the vanishing (Bridge.lagrangian_zero_of_diracAt, a supporting statement, not an approved headline).
    2. Blocking, section 1: the same finding, made at the sentences on the selector postulate and the determination theorem, with the decision that the pair must be stated on this page and not merely referenced. Applied through finding 1.
    3. Minor, section 2, the Lean entry: no substantive error; the dated phrasing is accurate, and no change was proposed. Nothing applied.
  - **Findings of the last read (second2; verdict PASS):**
    None.
  - **What the reader could not check:** It did not access external links or run code, did not inspect the public repository or any execution log of Lean, and did not attempt a formal proof; it relied on the inlined excerpts and notes.

### Full review (2026-12-11): Codex gpt-6-astra ultra

- **Runs:** 2. **Final verdict:** CHANGES REQUIRED. All three findings of the second run were applied. The third Codex run could not start (usage limit); two focused Wolfram AI reads (gpt-5-mini, then gpt-5.4) of the corrections that followed the second run passed (see run 3).
- **What the last run read:** `page/new.html` (the page source; sha256 `0e1c50e74723d01de2d4cef9564e5f6628db74d8ff881e52576dd99a363d67d3`) with the word diff against commit 56981f8, the review record of the page with the outcomes of later reviews removed, the Lean tree, the notes (HANDOFF.md, STATE.md, AGENTS.md) and the pages linked from this page, as of dev-1.11.0. The committed page has sha256 `aa4ffb596972e8b545fb531886da1be9eb8f62bc07325cfe56a4d1ddf288f0d0`. The page was changed after the last run: the five corrections of the second run were applied (the three pieces, the three cells on one-to-one maps, the description of bond paths); they were not reviewed again.
- **Run 1 (first run)** (verdict CHANGES REQUIRED; 2 blocking, 4 minor):
  1. Blocking: Section 4, Solids (Lean column): the counting relation needs nondegenerate critical points and one representative per periodic cell. Applied.
  2. Blocking: Section 6, 'three pieces, so n - b + r - c is 3, which is right for them': three components do not establish Euler characteristic three. Applied: the count agrees with the number of pieces only if no piece has a handle or a cavity, which is not checked.
  3. Minor: Section 5, 'Gauge invariance of G and K': the kinetic densities of section 1 use ordinary derivatives and are not gauge invariant. Applied: 'the vector-potential-coupled forms of G and K'.
  4. Minor: Section 1, 'the matter action is stationary for every surface' must be restricted to changes of region with the fields fixed. Applied: the sentence is rewritten with the restriction, the hypotheses of the headline, and the remaining field-variation term; the full-action sentence gets its variation class and the grouping (E^2 - B^2)/(8 pi).
  5. Minor: Section 3, quotation marks around 'critical points' and 'quantized photons'. Applied.
  6. Minor: Section 6, about thirty library identifiers stand without a descriptive name before them. Rejected. The rule on names and codes concerns postulates, theorems and surface types (a register code such as E9 may follow a name in parentheses, never stand alone); the identifiers are the public names of the library functions, fields and status codes, which a page on what the library covers has to give exactly, and they are unchanged from the baseline. The proposed phrases are invented names for about thirty identifiers. Reported to the coordinator as a style question for the maintainer.
- **Run 2 (re-run after the changes)** (verdict CHANGES REQUIRED; 1 blocking, 2 minor):
  1. Blocking, section 6, my correction 'agrees with the number of pieces only if no piece has a handle or a cavity': false, because handles and cavities can cancel (a solid torus with an interior ball removed has Euler characteristic one). Applied: 'three pieces alone do not establish the expected Euler count, since handles and cavities can change it or cancel each other, and the topology is not checked here'.
  2. Minor, the Lean cells of sections 4 and 5, 'only if the map is one to one': the source theorems give sufficient hypotheses, not necessary ones. Applied to the three cells (basins, kinetic energies, time dependence).
  3. Minor, section 4, 'the paths of ascent that link nuclei': excludes non-nuclear attractors. Applied: 'from bond critical points to attractors, nuclear or non-nuclear'.
  4. The run confirmed that earlier changes 1, 3, 4 and 5 are correct, held that change 2 was incomplete (the first item above), and held the rejection of the identifiers justified in this technical context.
- **Run 3 (requested after the second run):** Codex round 3 not run (quota until 2026-12-18 22:23); focused Wolfram AI read instead. The four Codex attempts (q041, q021, q071, coverage) stopped at once with exit code 75 ("You've hit your usage limit ... try again at Dec 18th, 2026 10:23 PM"), and the coordinator's rule was to stop and record this. The focused read (2026-12-11, gpt-5-mini through Wolfram AI Access, by the review server) took the text that no reviewer had read, named as the flagged items in its prompt; it took `new.html` (the page source, figure blocks replaced by a placeholder; sha256 `aa4ffb596972e8b545fb531886da1be9eb8f62bc07325cfe56a4d1ddf288f0d0`) and `new.rendered.txt` (sha256 `87b1a0e96eb5f0682f6d039aaebedf5ac696e5b5bb81d930fdd037964caa747c`), the corrected notes and the concordance of dev-1.11.0. Verdict PASS. Findings: None. What it could not check: it did not follow external links, compile Lean beyond reading the excerpts, or run the library. It remarked that 'non-negative Jacobian' could be sharpened; the cells defer to the stated hypotheses of the Lean statements, and the second Codex run, which had the whole Lean tree, proposed this wording, so it was kept. A second focused read, with gpt-5.4 (2026-12-11, Wolfram AI Access, the review server; the package had no personal data) of the text as it then stood, including the corrections that followed the first read: verdict PASS, no findings. It re-derived that handles lower the Euler characteristic and cavities raise it, so three pieces alone do not fix it; that the cells give injectivity and a non-negative Jacobian as sufficient hypotheses; and that the bond-path description agrees with the glossary. It took `new.html` (sha256 `05e0b4cba0310a05ba565ad1dbdcccf3d480b63c4f01557c736e306702de848d`) and `new.rendered.txt` (sha256 `87b1a0e96eb5f0682f6d039aaebedf5ac696e5b5bb81d930fdd037964caa747c`). What it could not check: the unflagged parts of the page, Lean, the library.
- **What it re-derived (last run):** Twenty-one items: the critical-point and flux statements of section 1; the selector and the determination theorem; the regional action statements (fixed fields; the headline; the Maxwell argument); the kinetic-energy identities and L(Omega); the hydrogen 1s flux; the virial energy; the counting relations; the change of coordinates; the line-path and certificate statements (with the counterexample polynomial); additivity, pullbacks and the punctured box; the localization and delocalization indices; gauge invariance of the covariant kinetic densities; the force, Maxwell and Dirac balances; the orders in 1/c; 22/sqrt(3) = 12.70 and 2.3 times.
- **Numbers (last run):** 190 numerical tokens of the old page and 197 of the new, every old token retained in order; the seven additions are the zero of J0, four exponents, the denominator 8 and the section reference; 21 known issues = 15 + 6; 18 headline names and 46 further entries; 8 - 10 + 4 - 1 = 1 for the tetrahedrane census. The library populations, energies, tolerances and timings could not be reproduced (no C source or run outputs in the package).
- **Citations (last run):** The register, the standard, the headline list, the approvals and the relevant Lean declarations were checked; 44 internal links (34 distinct targets) and the glossary anchor resolve; 20 linked pages were available and support the descriptions for which they are cited, 14 targets were not in the package; the reference to Bader agrees with its record; the GitHub release and tag could not be verified.
- **What the reviewer could not check:** Lean compilation or replay; the C library, its runs and the research data; fourteen linked pages; external browsing and rendering.

## Cross-page sweep (2026-12-12), item 11: the proof-status rule (67 approved statements)

- **Changed in the page:** the rule is that "proved in Lean" is said only of the 67 statements recorded as approved in `lean/approvals.json`, and "Lean checks the proof" of every other Lean statement. The page names two Lean statements outside its dated Lean column; both are among the 67. The column (header "Lean, 4 December 2026") and its cells are a dated record and are not rewritten.
  1. Section 1: "Lean checks that the regional integral of the first-order Dirac density vanishes wherever the Dirac equation holds (`Bridge.lagrangian_zero_of_diracAt`, a supporting statement, not an approved headline)." now reads "It is proved in Lean that the regional integral of the first-order Dirac density vanishes wherever the Dirac equation holds (`Bridge.lagrangian_zero_of_diracAt`, an approved headline statement)." The statement is `QtaimProofs.Bridge.lagrangian_zero_of_diracAt` (headline 19), approved in `lean/approvals.json` on 2026-12-12 (the maintainer's "approve all" of 2026-12-11 and "approve the lean" of 2026-12-12). Its stated hypotheses ("wherever the Dirac equation holds") are unchanged.
  2. Section 2, the entry "Lean": after "it has not been brought up to date." the sentence "The column predates the approvals: as of 12 December 2026 `lean/approvals.json` records 67 approved statements." is added. It lists no statement and changes no cell; the column keeps its date, and the entries "Statements proposed, none approved" keep their words as the record of 4 December 2026. The sentence does not say that every entry is now wrong: the cell on dipoles, volumes and multipoles describes the additivity over atoms (`QtaimProofs.Select.Selector.additivity`), which is among the 67, whereas the cells on the Gaussian integrals and on the localization and delocalization indices describe statements of which none is among the 67 (the list has no name under `Integrals` or `Indices`).
- **Not changed:** (a) Section 1, "(the approved headline statement `Action.regional_action_derivative_of_vanishing`, proved in Lean)": `QtaimProofs.Action.regional_action_derivative_of_vanishing` is headline 2, approved 2026-12-05, and the sentence already follows the rule. (b) Section 1, "that claim is derived in the project's notes and is not yet proved in Lean" (the non-stationarity of the full Dirac–Maxwell regional action where the electric field is stronger than the magnetic field): no Lean statement exists for it, so the words stay. (c) Section 1, "and what Lean checks about it" (the pointer to the page on the second and higher variations): not a statement, and still true. (d) The Lean column of sections 4 and 5: 13 of its 18 cells read "Statements proposed, none approved." and describe statements (among them the real and complex kinetic identity, the vanishing of the first-order Lagrangian, current conservation and the box identities, several of which are among the 67), and the other 5 begin with "None". The column is the dated record of 4 December 2026 and is not rewritten, as the coordinator directed. (e) Section 2, "This column was written on 4 December 2026, when all of them were proposed and the maintainer had approved none, including the 15 marked as headline statements; it has not been brought up to date": left as it is; `lean/approvals.json` holds one approval dated 2026-12-04 (`Open.dirac_charge_balance_box`, "approve statement 8 now"), so "approved none" may describe the start of that day rather than its end; the new sentence says only that the column predates the approvals and gives their count, and does not repeat or correct the claim. (f) The lede and the dated line "the list of pages and the Lean column are as written on 4 December 2026", the "Later work" entry and the "Not Done" cells: not about the standing of a statement.
- **Numbers:** digit tokens added to the visible text: 12 and 2026 (the date of the new sentence) and 67 (the number of approved statements, from `lean/approvals.json`); none removed. The edited page parses as XML inside the builder's `<article-source>` wrapper, and the new words contain no quotation mark, exclamation mark, backtick or apostrophe.
- **Review:** these edits are read by a focused pass (the section "Focused read of the sweep commits (2026-12-12)" below). The status in `site.json` is not changed.

## Focused read of the sweep commits (2026-12-12)

- **Reader:** Wolfram AI, gpt-5.4 through Wolfram AI Access (LLMSynthesize, review server, Wolfram Language 15.0.1), 2026-12-12; one package for each group of sweeps. Packages and reports: `build/review-packages/sweep-2026-12-12/` (git-ignored; folders `round1` to `round4`, `reports`). No package carried a personal name, an e-mail address, a home path, the approvals file or `STATE.md` (scan: 0 hits). Codex was not called (quota until 2026-12-18 22:23).
- **Scope:** the change of each sweep in its context (word-level difference of the page text), the passages of the whole site on the same subject (coverage lists), and the rule the change must meet. This is not a full read of the page: the earlier reads in this record stand for the text that these changes did not touch. A round counts as read only for the text of its package.
- **Commits read:** 5005a99 (sweep 11: the proof-status rule).
- **Rounds and findings:**
  - **Package P6 (sweep 11: the proof-status rule of 1.11.0, 67 approved statements), one round (run 02:21): CHANGES REQUIRED, two blocking findings, both on the selector page, and four advisories.** The reader found every new "proved in Lean" on the changed pages to be a statement among the 67 (names only, from `lean/approvals.json`), every statement not among them left at "Lean checks the proof", no window of the whole site (audit of all pages) in which a statement among the 67 is still called supporting or not approved or one outside them is called proved, the counts and lists consistent (22 approved statements in the first table of the action page and in the selector page's list, 14 others on the selector page; 14 statements in the table of the Lean page), and no changed sentence stronger than the plain words, assumptions and limits of its statement. Advisory on this page: the dated sentence "the maintainer had approved none" is not supported by `lean/approvals.json`, which holds one approval dated 2026-12-04 (applied: "before the approvals recorded since in lean/approvals.json (67 approved statements as of 12 December 2026)").
- **Final state:** no blocking finding is open on the text that these commits changed, apart from the follow-up wording after the proof-status read where it is named above, which was not read again. The status in `site.json` follows the table that the maintainer accepted (`reviews/site-merge-2026-12-12.md`).
- **sha256 of the page after the last commit read:** `8c197836ea8606ba6240bdec14dc811d6bb54057e3599c09dd23f66682f85935`.
- **sha256 of the prompt of each round:** P6: `6440ba0ac4ba310e0a6b4ebc5cb57c34bc7534f6ca1bf7a0ede7ad1a454708a0`.
- **Could not check:** The reader could not run code, open links or read files that the package did not inline. The reader could not run Lean, the site builder or the audit scripts, and could not open files that the package did not inline (the page sources, `lean/approvals.json`, `lean/annotations.txt`, `lean/axioms.txt`); it recounted the selector table from the changes and the preparers' tables, not from the page.
