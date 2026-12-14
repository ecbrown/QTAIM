# Quantum Theory of Atoms in Molecules: Beyond the Born-Oppenheimer Approximation

> **Open Research Workspace & Companion Computing Platform:** This repository is an open research area dedicated to new ideas, derivations, and theoretical exploration across the chemical Lagrangian ($\mathcal{L}_{\mathrm{chem}}$). Users seeking a polished, standalone C17 computing platform built on these ideas should visit **[https://github.com/ecbrown/aim](https://github.com/ecbrown/aim)** ([documentation and browser playground](https://ecbrown.github.io/aim/)).

**The orthodox Bader QTAIM, as a C library anyone can link.** Bader's quantum theory of atoms in molecules as
defined in his 1990 book:
- the critical points of the electron density (a sampled search with a local test of each point; no completeness proof);
- the bond paths and the molecular graph;
- the zero-flux interatomic surfaces and the atomic basins;
- the atomic properties: populations, multipoles, volumes, the kinetic energies G and K, the atomic Lagrangian L(Ω),
  and the atomic energy by the virial theorem.

It is built as an authoritative **Triple-Stack** library governed by [CONVENTIONS.md](CONVENTIONS.md):
1. **Portable ISO C17 (`include/QTAIM.h`, `src/*.c`, and drop-in amalgamated `QTAIM.c`/`QTAIM.h`):** reentrant, zero global state, zero VLAs, bit-deterministic OpenMP + native OS threads (`_WIN32`/`pthread`), 3-tier BLAS/LAPACK fallback (`System BLAS/LAPACK` → optional `Reference-LAPACK` → self-contained C17 mathlib), `QTAIM-WFX-3.0` / `.wfn` / `Wide-WFN` loaders, analytical McMurchie–Davidson integrals, and periodic crystal symmetry engines across gcc, clang, icx, and MSVC.
2. **Wolfram Language 15 Native (`wolfram/QTAIM.wl`):** pointer-free executable mathematical reference and 50-digit arbitrary-precision oracle.
3. **Wolfram Language 15 Calling C (`wolfram/QTAIMC.wl`):** zero-SDK-header `ForeignFunctionLoad` bindings against `libqtaim`, verified out-of-source in `build/notebooks/QTAIM_TripleStack.nb`.

It is MIT-licensed, so any quantum-chemistry code, open or proprietary, can link it directly.

The code is the best of what is developed in the research code, rfwb. A part is meant to come here only once it is
final, checked against independent programs and reviewed. In version 1.6.0 the tests contain one such comparison, basin
populations of formaldehyde against critic2, and none against Multiwfn; 1.7.0 adds none against either. The pages
below are its showcase.

## 1.12.0 relativistic IQA, field-dressed WFX, and MC-QTAIM

Four-component pair density and Coulomb, Gaunt, and Breit interacting
quantum atoms (IQA) join `libqtaim` alongside `QTAIM-WFX-3.0` static and
pulsed electromagnetic fields, linear frequency-response density matrices,
multi-frame `<Frame>` trajectories, multipole approximate density guides
with persistent `superbasin_maximum` pairing, and a multicomponent
non-Born–Oppenheimer (`MC-QTAIM`) prototype. See the
[1.12.0 release notes](RELEASE_1_12.md).

## 1.10.0 density and basin integration

Biegler–König natural-flow integration is the default for C molecular
basins. The release adds explicit flow and ray entry points, adaptive
beta-core quadrature, and a diagnostic flag when the default uses the
ray fallback. Earlier ray calculations also benefit from confirmed
crossing brackets and sparse spinor-density evaluation. The
[1.11 release notes](RELEASE_1_11.md) describe 1.11.0 and its point release 1.11.1: the API,
numerical limits, and the work continuing in 1.12; the
[1.10.0 release notes](RELEASE_1_10.md) remain for the earlier release.

## 1.9.0 flagship cut

The [H₂⁺ and HD⁺ series findings](FLAGSHIP_CUT.md) compare a moving AIM
surface for a Dirac electron, quantum radial nuclear motion, and one
reciprocal quantized transverse mode. Download the [frozen pilot and its
replay](https://ericcbrown.com/QTAIM/assets/flagship-h2p-hdp/aim-flagship-pilot-h2plus-hdplus.tar.gz)
for both trajectories and their signed regional balance reports.
[flagship-followup](FLAGSHIP_FOLLOWUP.md) carries the full moving action
and the independent asymptotic channel comparison.

## What is required, what is optional

Required to build and use `libqtaim`:
- a C17 compiler;
- the platform's threads (POSIX threads, or Windows threads);
- CMake 3.20 or later, to build it as set up here.

Optional:

| Part | Switch (default) | Without it |
|---|---|---|
| OpenMP backend | `QTAIM_ENABLE_OPENMP` (on, used if found) | the serial, native-thread and caller-supplied backends remain |
| System BLAS/LAPACK | `QTAIM_USE_SYSTEM_BLAS` (on, used if found) | the built-in C17 linear algebra is used |
| Fetched Reference-LAPACK (needs Fortran and network) | `QTAIM_FETCH_LAPACK` (off) | the same |
| libcint integral provider (below) | `QTAIM_ENABLE_LIBCINT_PROVIDER` (off) | the native integrals are used |
| Wolfram mirror and bridge (needs Wolfram Language 15) | `QTAIM_ENABLE_WOLFRAM` (on, used if found) | no Wolfram tests or notebook |
| Lean proofs, in `lean/` | not part of the CMake build | nothing in the library changes |
| Python site tools, in `tools/` | not part of the CMake build | nothing in the library changes |

To build with every optional part off, and run the quick tests:

```
cmake -C cmake/qtaim_c_only.cmake -S . -B build-c -DCMAKE_BUILD_TYPE=Release
cmake --build build-c --config Release --parallel
ctest --test-dir build-c -C Release -L quick --output-on-failure
```

Every test carries one CTest label: `quick`, `slow` (the long C tests) or `wolfram`. `quick` is a smoke set and does
not replace `slow` before a release. Use a fresh build directory with `-C`: it does not override options already cached.

## Library manual

The [AsciiDoc manual](manual/index.adoc) covers the C17 caller, state and field inputs, diagnostic results, and the
derivation and geometry behind its figures. The same source produces standalone HTML, LaTeX, and ConTeXt editions.

```sh
cmake -S . -B build-manual -DQTAIM_ENABLE_MANUAL=ON
cmake --build build-manual --target qtaim_manual_check --parallel
```

Read `build-manual/manual/index.html` or `build-manual/manual/qtaim-manual.pdf`. The build prefers LuaLaTeX with
STIX Two. Set `QTAIM_MANUAL_TEX_ENGINE` to `xelatex` or `pdflatex` to choose an explicit fallback. Use
`qtaim_manual_latex` or `qtaim_manual_context_source` for typesetting source and its vector assets. With ConTeXt
available, `qtaim_manual_context` builds the PDF with its native MetaPost plate. The manual lists the toolchain.

## Geometry Auto mode

For molecules, `qtaim_wfn_from_geometry` builds the library's compact spherical-harmonic Gaussian basis from atomic
numbers and coordinates, then runs its own RHF/ROHF SCF. The caller supplies charge and multiplicity; setting both to
zero requests a neutral system and a parity-based default multiplicity (singlet for an even electron count, doublet
for an odd one). This is a convenience Hartree–Fock path with a built-in basis recipe, not a search over basis sets or
a guarantee that the global electronic minimum was found. It returns `NULL` when the input is rejected or none of its
SCF attempts converges.

For crystals, `qtaim_crystal_model_from_geometry` is a built-in test-model constructor, not a calculation on the supplied
structure. It selects BCC Li for one atom and rock-salt LiH for two or more, derives the model's cubic lattice constant
from the supplied cell volume, and ignores the supplied elements, atomic coordinates and cell shape. Use those results
only as the named model densities; they do not describe arbitrary materials. The constructor returns `NULL` for a
zero-volume cell or a model cell too small for its lattice sums, and does not replace a refused cell with a default.
Known large-cell LiH population and crystal-topology limitations are listed below.

## The site

AIM follows Bader’s atomic basins from static density topology to moving regions in space and time.
The site presents the stationary Dirac boundary proof, controlled studies of spacetime critical points,
and molecular benchmarks with their assumptions and evidence. A common relativistic calculation with
quantum nuclei and electromagnetic fields remains a research target.

The site is at **https://ecbrown.github.io/QTAIM/**, served by GitHub Pages from `master`'s `docs/` folder.

## How pages arrive

The pages are computed in a separate research code. A page comes here only when it is final and an independent
review has re-derived its mathematics, checked its numbers against its data, and checked its citations; the record
goes in `reviews/<page>.md`. `site.json` lists every page, its data files and its review status.

## Building

```sh
python -m pip install -r requirements.txt
python tools/build_site.py
python tools/build_site.py --preview
```

The build uses Python 3.10 or later and the standard library. It produces the reviewed site in `docs/`
and a text edition in `docs/text/`. The local preview includes drafts in `preview/`. The reviewed
browser studies and scene data are included in the checkout as public snapshots.

For refreshing the original study snapshots, pass `--rfwb /path/to/research-checkout` and see
`tools/import_reviewed_site.py --help`. The Gemini and Gopher exports, local service setup, and
personal landing pages are described in [the protocol documentation](tools/protocols/README.md).

## Connecting quantum chemistry programs

The [integration roadmap](QC_INTEGRATION_ROADMAP.md) describes how to export a verified native state for
standalone AIM analysis or link libqtaim directly into a solver.

## Saving computed results

Use the [version 1 result schema](schemas/qtaim-result-v1.schema.json) to save a
computed result with its input hash, units, field, selector, and frame. JSON stores
scalar results and small arrays directly. An optional HDF5 sidecar stores larger
float64 arrays, with shape, order, units and checksums carried by the JSON manifest.
Keep a packed manifest and its sidecar together. WFN and WFX remain the wavefunction
formats.

~~~sh
python tools/qtaim_result_io.py validate result.json
python -m pip install -r requirements-hdf5.txt
python tools/qtaim_result_io.py pack result.json packed.json --hdf5 arrays.h5
python tools/qtaim_result_io.py unpack packed.json restored.json
~~~

[Natural atom and IAS charts](schemas/natural-geometry-v1.md) use the same
envelope. Keep positions, one shared time, connectivity, chart measures,
frame orientation, and sampled quantities together when saving a chart.

## Licences

- Text and figures: [CC BY 4.0](LICENSE-CONTENT.md).
- Code: [MIT](LICENSE).

### Optional third-party integral provider

`libqtaim` links no integral library. With `-DQTAIM_ENABLE_LIBCINT_PROVIDER=ON` (default off) a separate plugin is built
against [libcint](https://github.com/sunqm/libcint) (Apache License 2.0; not distributed here). A program uses it only
if it loads the plugin with `qtaim_ints_provider_load` and creates its handle with `qtaim_ints_create_with_provider`.
Anyone redistributing the plugin with libcint must meet libcint's licence terms. The library source is taken from an
installed library, a local tree, or, only with `-DQTAIM_FETCH_LIBCINT=ON`, the pinned release 6.1.3 checked by SHA-256
(`cmake/qtaim_libcint_provider.cmake`).

## Changes in 1.7.1

**Symmetry shortcuts are off in 1.7.1; the warning for 1.6.0 and 1.7.0 stands.** Those versions accepted a mirror plane,
inversion centre or twofold or threefold axis of the nuclei once the density agreed at two points near the centre of the
nuclei. Where the nuclei are more symmetric than the density (fields, core holes, charge-localised or broken-symmetry
states, unequal basis sets on equivalent atoms), `qtaim_integrate_basins`, `_sym`, `_flat` and `_zero_ode` could copy
one atom's results onto an inequivalent atom, and false mirror planes changed the basins of every basin call,
`QTAIM_SYM_C1` and the single-atom calls included, often with `QTAIM_OK`. Two protons 20 bohr apart with the electron on
the first gave one electron on each, with `QTAIM_OK` in 1.6.0, and in 1.7.0 once the second proton carries a trace of
the orbital (without it 1.7.0 returns -6). In 1.7.0, an unequally occupied pair facing a third atom also came out wrong
beyond the requested tolerance from `QTAIM_SYM_C1` and from the single-atom calls, reported converged. Do not rely on
basin results of 1.6.0 or 1.7.0 where the density may be less symmetric than the nuclei. Their built-in crystal models
also built the default cell (a = 6.597 or 7.716 bohr) in place of a ≤ 2 bohr (BCC Li) or a ≤ 3 bohr (rock-salt LiH),
and above that cut the lattice sums short up to a = 5.185449 and 6.350852 bohr, with `QTAIM_OK`. The effect grows with
compression: near those constants it is not visible (BCC a = 5.0: the density departs from cubic by 7e-11 relative), at
BCC a = 4.0 by 1e-5, and below that the numbers are wrong (BCC a = 3.5: the octants give 4.44 electrons per cell and
the full sphere 4.11, and the torus Euler characteristic is -24 instead of 0).

Until a symmetry can be proven for the whole wavefunction, 1.7.1 uses none:

- `QTAIM_SYM_MAXIMAL` integrates every atom, as `QTAIM_SYM_C1` does, with the same numbers; `n_unique_computed_out`
  is the number of atoms and `unfold_full_orbit` has no effect. Symmetric molecules therefore take longer than in
  1.7.0.
- No mirror plane is taken from a wavefunction: no ascent is confined to a plane, no attractor is symmetrised, and
  the critical-point search seeds no mirror images (planes given to `qtaim_search_critical_points_source` still only
  add seeds).
- `qtaim_ias_gauss_maxwell_zero_ode` never takes the mirror disk (`mirror_exact` is 0); symmetric diatomics are
  solved by collocation like any other pair. A pair whose bond path does not join its two atoms, such as Li₂ with
  its non-nuclear maximum midway, has no single surface between them and is refused with `QTAIM_ERR_UNSUPPORTED`
  (-8): the bond path of the saddle found must end at both atoms, and two minima of the density at the 25 sample
  points of the segment refuse such a pair before any saddle is chosen. Where the search for a bond saddle runs and
  finds none, as for the para carbons of benzene, the status is -6 instead (1.7.0 answered those from the ring point).
  1.7.0 gave Li₂ the mirror disk with `QTAIM_OK`.
- Crystals: `qtaim_crystal_integrate_cell_flat` uses the octant rule, and `qtaim_crystal_torus_topology` its cubic
  sites, only where the cubic group maps the lattice, the atoms and the set of k points (with its weights and band
  occupations) onto themselves. Otherwise the cell is integrated over
  the full sphere with `r_bcp_along_bond` NaN, and the topology call returns `QTAIM_ERR_UNSUPPORTED` (a rock-salt
  cell with an even number of k points per axis, or a metal whose band occupations at a k point and at its images
  differ by more than 1e-9, which an odd automatic grid does not rule out).
- The crystal constructors return NULL where the lattice sums of the model would be cut short (a lattice vector
  within 22 bohr outside the index box, or more than the 512 the density keeps at a point): BCC Li at a ≤ 5.728312
  bohr and rock-salt LiH at a ≤ 7.137742 bohr. That also refuses a band that 1.7.0 computed with complete sums,
  5.185450 < a ≤ 5.728312 (BCC) and 6.350853 < a ≤ 7.137742 (rock salt). They also refuse a constant that is not a
  positive finite number and put no default in place of a refused one; `qtaim_crystal_model_from_geometry` passes the
  constant from the cell volume as it is, so a cell too small for its model, or a lattice of zero volume (a slab or a
  wire), is refused too, where 1.7.0 built the default cell for volumes up to 4 bohr³ (one atom) or 6.75 bohr³.
- The native Wolfram mirror does the same, and the bridge reports a refused torus topology as `Indeterminate`.

Two faults that the mirror planes had hidden are fixed as well:

- **The basin of a density maximum that the attractor list lacks** (a non-nuclear maximum, or one in the tail of a
  Gaussian basis, of density 1e-8 or more) is shared among the listed attractors by distance: a point whose ascent ends
  there goes to the attractor nearest to that point, on every call path. 1.7.0 gave it to the attractor nearest to the
  maximum, which rounding decides when the maximum lies midway between two of them, as in Li₂; there the mirror plane of
  1.7.0 split it evenly. Li₂ (RHF/def2-TZVP) keeps the numbers of 1.7.0, N = 3.000000 per atom and status -6, in about
  the time per atom of 1.7.0. By itself the rule leaves LiH and LiF unchanged: their tail maxima lie behind Li.
- **Ray crossings are placed only between owners confirmed at the fine ascent tolerance.** The points along a ray are
  ascended with a lateral error of 1.2e-4 bohr per step, and 1.7.0 placed crossings between the owners of such points. A
  wrong owner moved a crossing: on one ray of ethane by 4.4e-4 bohr in 1.7.0, and by 2.2e-3 bohr without the mirror
  planes. The points on either side of every change of owner are now ascended again at 3e-7 bohr per step (unless the
  ray's list of points fills first: see Still open below), and bisection uses 3e-7 from the start. Results move by up to
  a few 1e-6 electron per atom (water: N(O) -5.9e-7, L(H) from 2.5e-7 to -5.4e-9 hartree; LiH and LiF up to 2.5e-6; Li₂
  with its midpoint maximum listed, at 48 by 48 directions, 5.3e-6 on the midpoint basin, and the sum of N minus 6 goes
  from 1.1e-7 to 2.8e-6), and integration takes about a quarter longer on water (19 to 28 per cent in repeated runs of
  `qtaim_integrate_basins` and `qtaim_integrate_atom_adaptive`).
- **What that fix does not catch:** only changes of owner that the points show are ascended again, so a wrong point
  that hides a change stays. Against a run with every point at the fine tolerance, the hydrogen of LiH
  (RHF/def2-TZVP) differs by 2e-6 electron (N = 1.897467494 against 1.897465480; L = -2.0e-6 against -1.5e-6
  hartree), LiH in 6-31G* by 4.1e-7 and the central maximum of a three-Gaussian model by 2.2e-7. Water and Li₂ do
  not differ and ethane differs by 6e-9. Every point at the fine tolerance would cost 30 to 65 per cent more time.

Also fixed:

- **`qtaim_hermitian_eig` and `qtaim_quat_eig` could return a wrong decomposition with `QTAIM_OK`** (also in 1.6.0).
  Both take the eigenvectors of a real symmetric embedding one column at a time and took every column whose residual,
  after projecting out the earlier picks, exceeded 1e-7. For a repeated or nearly repeated eigenvalue a column that the
  picks already spanned could pass on rounding errors alone; it was taken as a further eigenvector, and an eigenvalue
  was lost. In the crystal models this struck BCC Li at single k points (the overlap matrix, where traced). Of 2260
  accepted cells (341 lattice constants of both models from the refusal edge to 40 bohr, grids of 2 to 7 points per axis
  and, for 214 of them, the automatic grid), an eigenvalue was lost in 12 to 21 and some decomposition was off by more
  than 1e-9 in 58 to 70 (those included), depending on compiler and flags (gcc and clang, with and without fused
  multiply-add). BCC a = 5.74 bohr at nk 7 gave 3.337 electrons per cell instead of 2.997 (1.7.0, gcc). A column is now
  taken only if its residual is at least 1/√(n+1) (√(2/(3n+1)) for the quaternion solver), which by a count of the
  residuals still yields n eigenvectors; in the same cells no decomposition is now off by more than 5e-15. The default
  cells keep their numbers to rounding: against 1.7.0 the density of the default cells changes by less than 1e-14
  relative (rock salt, a = 7.716, not at all without fused multiply-add), and for BCC (a = 6.597) the reconstruction
  error of the decompositions falls from 2.0e-13 to 2.2e-15 (gcc, automatic grid).

With every atom integrated, tetrahedrane (RHF/def2-TZVP) now returns `QTAIM_OK` from `qtaim_integrate_basins`, where
1.7.0 returned -6.

Time of `qtaim_integrate_basins` (`QTAIM_SYM_MAXIMAL`; n_theta 12, n_phi 32, n_rad 16, no IQA, 8 threads, one run at
a time on one machine):

| Molecule | Atoms integrated, 1.7.0 → 1.7.1 | Time, 1.7.0 → 1.7.1 |
| :--- | :---: | :---: |
| Water, RHF/6-31G* | 2 → 3 | 17 s → 21 s |
| Li₂, RHF/def2-TZVP | 1 → 2 | 7 s → 15 s |
| H₂CO, PBE0/def2-TZVP | 3 → 4 | 75 s → 100 s |
| Ethane, PySCF (`tests/data/ethane_pyscf.wfx`) | 3 → 8 | 213 s → 569 s |
| Tetrahedrane, RHF/def2-TZVP | 2 → 8 | 922 s → 1364 s |
| Benzene, Auto mode (`qtaim_wfn_from_geometry`) RHF | 6 → 12 | 1024 s → 2531 s |

Still open in 1.7.1, besides the list for 1.7.0 below:

- **A ray that changes owner on the order of a hundred times** fills its list of 2048 points before the changes are
  ascended again, and its crossings stay between owners of the coarser points. Along a chain of 150 helium-like atoms
  (one s Gaussian of exponent 6 each) 1 bohr apart, `qtaim_ray_basin_integrals` from the first atom returns `QTAIM_OK`
  with N = 0.1343 per steradian along the axis, against 0.1519 at 0.01 rad from it (1.7.0: 0.1519 along the axis). The
  adaptive integrators count such a ray in `n_unconverged_panels` and report `converged` = 0. New in 1.7.1.
- **Rock-salt LiH above a = 22/√3 = 12.70 bohr:** the lattice sums keep the vectors within 22 bohr of the origin once
  the point is folded into the primitive cell, which drops hydrogen images that the density needs at the far corner of
  the cell, and basin populations are wrong with `QTAIM_OK` (a = 13, automatic grid: N(H) 1.23 with
  `QTAIM_SYM_MAXIMAL` and 1.91 with `QTAIM_SYM_C1`, against 1.998 with the sums taken to 36 bohr), as in 1.6.0 and
  1.7.0.
- **`qtaim_crystal_torus_topology` on large cells** returns `QTAIM_OK` with counts whose Euler characteristic
  n − b + r − c is not the 0 of a periodic density: BCC Li at every constant tried from 25.5 bohr (25.5 to 30, 40 and
  50 bohr: −24 to 26) and rock-salt LiH at 18 to 25, 30 and 40 bohr (−2 to 28), on the 3 × 3 × 3 and the automatic
  grids. 1.7.0 gives the same counts. With the sums taken to 36 bohr, rock salt at 18 to 25 bohr and BCC at 25.5 to 28
  bohr give 0, and BCC from 28.5 bohr does not.

No function, structure or status code changed.

## Changes and known issues in 1.7.0

### Behaviour changes from 1.6.0

- `qtaim_integrate_basins`, `_sym`, `_flat`, `_tol`, `_zero_ode` and `_zero_ode_flat` return `QTAIM_ERR_CONVERGE`
  (-6), with every result written, when some basin is not converged. This includes ordinary lithium compounds in some
  bases (LiH and LiF in 6-31G*, LiH in def2-TZVP), whose density has a small maximum in the tail of the basis behind
  Li, and molecules with a non-nuclear attractor. `qtaim_integrate_density_basins` gives such a maximum its own basin.
  A caller that takes any non-zero status as no result must change (`examples/example_h2_iqa.c` ignores the status).
- **The same -6 now comes from a listed centre without a density maximum whose neighbourhood ascends to another
  centre,** such as a counterpoise ghost atom, or a proton inside the density of a heavy neighbour.
  `qtaim_integrate_atom_adaptive` then reports `converged = 0` on every atom, also where its population is not
  affected, and for `qtaim_integrate_attractor_basin` a list with such a point does the same for every basin: one
  capture ball that cannot be verified clears `converged` for the whole call.
- `qtaim_integrate_atom_adaptive` and `qtaim_integrate_attractor_basin` return `QTAIM_OK` with
  `report.converged = 0`: read the report.
- **Atomic interaction energies from `qtaim_integrate_basins*` are less accurate than in 1.6.0 where 1.6.0 was right:**
  they are converged only to 3e-3 hartree per atom, whatever mesh is asked of these calls. For H₂⁺ the sum is 5e-4
  hartree from the exact value, against 9e-8 in 1.6.0. Ask `qtaim_integrate_atom_adaptive` for a tighter `tol_E`
  (3e-4 gives 6e-6 here). For molecules the default is no better: H₂O/6-31G* sums to 1.2e-3 hartree from the SCF
  energy.
- IQA requests return the new `QTAIM_ERR_UNSUPPORTED` (-8) where the data do not determine the pair density
  (fractional occupations, open-shell `.wfn` files, spin-orbit files). Four-component files are refused with -8,
  incomplete or inconsistent files with -5. Programs with their own list of status values, among them the PySCF
  bridge, do not yet name -8.
- The constructors refuse Gaussian exponents outside [1e-30, 1e30], non-finite numbers, nuclear coordinates beyond
  1e6 bohr and primitives above the angular momentum bounds stated in `include/QTAIM.h`. The Wolfram mirror and bridge
  do not apply the coordinate bound.
- The critical-point search costs much more CPU time than in 1.6.0, one to two orders of magnitude in some systems
  (one review measured cubane 6-31G* at 17 s against 2.3 s, and Li8 PBE/6-31G* at 23 s against 0.09 s, where 1.6.0
  missed four points). `qtaim_refine_and_certify_cp` returns -6 when Newton does not converge.

### Fixed since 1.6.0

- Four-component files are no longer read as their large component.
- Interaction energies of open-shell wavefunctions, from reloaded files and from `qtaim_wfn_from_geometry`, use
  exchange per spin or are refused; those of `.wfn` files with fractional occupations are refused.
- Basin populations of well-separated fragments are no longer counted twice.
- A small basin between saddles close to its maximum (a non-nuclear maximum just after it splits off) is much less
  often swallowed and reported converged: the capture balls are checked by sample ascents and, with the critical points
  at hand (`qtaim_integrate_density_basins`), kept below a tenth of the distance to the nearest saddle. The fault is
  reduced, not removed (see "Still open").
- Truncated or incomplete `.wfx` and `.wfn` files are refused or withheld, and truncated `.wfn` files are no longer
  read out of bounds.
- `qtaim_wfn_create_raw_prims` no longer goes out of bounds on high angular momentum or on invalid Gaussian
  exponents, and non-finite input is refused.
- `QTAIM_OK` from `qtaim_refine_and_certify_cp` now means that the iteration converged. The local test it reports is
  still a sample, not a proof.
- `qtaim_spacetime_sylvester_4d` no longer changes its rank with the scale or the time unit of the matrix; an
  eigenvalue it cannot tell from zero is reported (-6). Without error bounds that decision is a heuristic.
- The critical-point search finds points that 1.6.0 missed, among them maxima away from the nuclei. It is still not
  complete (below).
- The C library and its tests build on Windows with MSVC 19.50 (1.6.0 does not compile with it) and with MinGW
  gcc 15.2 (MSYS2 ucrt64): on commit ee3c990, whose library code this release has, both built without warnings and
  passed the quick C tests (9 of 9). The slow C tests and the Wolfram tests are not recorded on Windows for that
  commit.
- With Apple clang, a Release build no longer stops in `tests/test_ints.c`, and the Wolfram seat guard works with BSD
  `pgrep`.

### Still open

- **A symmetry check that samples only two points can give wrong atoms and report success** (found after the release;
  also in 1.6.0). The density is tested for symmetry at two points near the centre of the nuclei. For a symmetric
  nuclear frame with a less symmetric density, `qtaim_integrate_basins` and `_flat` can copy one atom onto another: two
  protons 20 bohr apart with the electron on the first get one electron each, with `QTAIM_OK` in 1.6.0 and in 1.7.0
  once the second proton carries a trace of the orbital (without it 1.7.0 returns -6). The same check also sets mirror
  planes that the basin calls use, so **`QTAIM_SYM_C1` and the single-atom calls do not fully avoid the fault**
  (correction of the workaround given earlier). There is no reliable workaround in 1.7.0 or 1.6.0 (1.7.1 turns the
  shortcuts off): do not rely on basin results when the density may be less symmetric than the nuclei (fields, core
  holes, broken-symmetry or charge-localised states).
- **`qtaim_crystal_model_from_geometry` returns a built-in test model:** with one atom it returns the BCC lithium model
  and otherwise the rock-salt lithium hydride model, using the atom count and cell volume while ignoring the supplied
  elements, coordinates and cell shape. Do not use its results for any other crystal or material claim.
- **Localization and delocalization indices are not computed:** `lambda_loc` returns the atom's electron population
  (zero for a one-electron system) and `delta_pair_out` is returned as all zeros. Do not read either as a result.
- **`dV_surf` is returned as zero** and is not a result.
- **The critical-point search is sampled and can miss points,** and n − b + r − c does not always show it.
- **Basin populations can miss the requested tolerance although the report says converged.** The error estimates are
  differences of successive rules, not bounds. Check the sum of the populations and each atom's L, and tighten
  `tol_N`. `max_rays` does not limit the first mesh; L(Ω) and volumes have no error control; a single ray near
  tangency can be wrong by up to 4e-4 electron per steradian; `converged` does not cover radial panels accepted at the
  bisection limit. See `include/QTAIM.h`.
- **A small basin of a non-nuclear maximum can still be too large and reported converged** (variants of a
  three-Gaussian model; the reference is an independent integration):
  - the capture check is sampled and can miss a saddle in `qtaim_integrate_atom_adaptive` (whose check the
    whole-molecule calls share) and `qtaim_integrate_attractor_basin`: saddles 0.036 bohr from the maximum, off every
    sample direction: 0.010067 against 0.009175 electron (estimate 5.6e-6); `qtaim_integrate_density_basins` gave
    0.009188;
  - very near a bifurcation, saddles 0.0036 bohr from the maximum: `qtaim_integrate_attractor_basin` gave 0.003389
    against 0.003178 (7 percent);
  - saddles 0.0011 bohr from the maximum: `qtaim_integrate_attractor_basin` and `qtaim_integrate_density_basins` gave
    0.002296 against 0.001005 (2.3 times), and about the same at ten times the length scale. The cause of the last two
    is not established.
- Found with model densities:
  - nuclei closer than 0.3 bohr (muonic or other exotic cases) give wrong basins reported as converged, with closure
    errors up to 0.89 electron;
  - the search missed smooth bond points of density 1e-8 to 2e-5 in several random Gaussian models, in some cases
    with success and no warning flag. Cusps of point-nucleus Slater densities are never listed (the sum flags it).
- A self-consistent `.wfx` that stores a density as non-orthonormal rows is refused. In a `.wfn`, the mark of an
  unavailable pair density follows `END DATA` and is lost if the file is cut there.
- A `.wfx` or `.wfn` without the optional end markers that is cut exactly between blocks cannot be recognised.
- With a spin-free X2C file, `G` and `E_IQA` use non-relativistic operators.
- The Wolfram native reference has no critical-point search.
- **macOS:** a library built with a libomp other than Wolfram's (MacPorts, for instance) aborts the Wolfram kernel
  (`OMP: Error #15`), also in 1.6.0. For use from Wolfram build with `-DQTAIM_ENABLE_OPENMP=OFF` or link to the libomp
  that Wolfram ships. A default Apple clang configuration does not find OpenMP and builds without it.

## Machine-checked proofs

Proofs in Lean are being added, separately from the C library, under [the proof standard](lean/STANDARD.md). No theorem
statement has been approved yet.

## Comments, questions and contributions

Please [open an issue or a pull request](https://github.com/ecbrown/QTAIM/issues) on GitHub.
