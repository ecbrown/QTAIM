# Quantum Theory of Atoms in Molecules: Beyond the Born-Oppenheimer Approximation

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

The code is the best of what is developed in the research code, rfwb. A part comes here only once it is final,
validated against Multiwfn and critic2, and reviewed. The pages below are its showcase.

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

## The site

The site is the public home of a project that carries Bader's quantum theory of atoms in molecules (QTAIM) term by term through
the chemical Lagrangian: fields, light, nuclear motion, relativity and the quantized field. It starts with the
simplest molecules, where everything can be computed exactly.

The site is at **https://ecbrown.github.io/QTAIM/**, served by GitHub Pages from `master`'s `docs/` folder.

## How pages arrive

The pages are computed in a separate research code. A page comes here only when it is final and an independent
review has re-derived its mathematics, checked its numbers against its data, and checked its citations; the record
goes in `reviews/<page>.md`. `site.json` lists every page, its data files and its review status.

## Building

```
tools/build_site.py --rfwb ~/src/rfwb            # the published site: docs/ (reviewed pages only)
tools/build_site.py --rfwb ~/src/rfwb --preview  # every page, into preview/, for local viewing only
```

`site.local.json`, which is not tracked, holds one machine's values: the link ids the source pages use for each
other, and the folder the data host serves. Start from `site.local.example.json`.

The build wraps each page in a full HTML document, replaces its opening with a neutral question, points shared
scripts at `docs/assets/`, rewrites links between pages, checks each scene's agreement test, and records every file's
SHA-256 in `docs/manifest.json`. Pages with large data fetch it from `https://ftp.ericcbrown.com/pub/QTAIM/<page>/`;
the build stages those files in `upload/` and uploads nothing itself.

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

## Changes and known issues in 1.7.0

### Behaviour changes from 1.6.0

- `qtaim_integrate_basins`, `_sym`, `_flat`, `_tol`, `_zero_ode` and `_zero_ode_flat` return `QTAIM_ERR_CONVERGE`
  (-6), with every result written, when some basin is not converged. This includes ordinary lithium compounds in some
  bases (LiH and LiF in 6-31G*, LiH in def2-TZVP), whose density has a small maximum in the tail of the basis behind
  Li, and molecules with a non-nuclear attractor. `qtaim_integrate_density_basins` gives such a maximum its own basin.
  A caller that takes any non-zero status as no result must change (`examples/example_h2_iqa.c` ignores the status).
- `qtaim_integrate_atom_adaptive` and `qtaim_integrate_attractor_basin` return `QTAIM_OK` with
  `report.converged = 0`: read the report.
- IQA requests return the new `QTAIM_ERR_UNSUPPORTED` (-8) where the data do not determine the pair density
  (fractional occupations, open-shell `.wfn` files, spin-orbit files). Four-component files are refused with -8,
  incomplete or inconsistent files with -5. Programs with their own list of status values, among them the PySCF
  bridge, do not yet name -8.
- The critical-point search costs much more CPU time than in 1.6.0, one to two orders of magnitude in some systems
  (one review measured cubane 6-31G* at 17 s against 2.3 s, and Li8 PBE/6-31G* at 23 s against 0.09 s, where 1.6.0
  missed four points). Newton refinement now returns -6 when it does not converge.

### Fixed since 1.6.0

- Four-component files are no longer read as their large component.
- Open-shell interaction energies, from reloaded files and from `qtaim_wfn_from_caveman`, now use exchange per spin,
  or are refused.
- Basin populations of well-separated fragments are no longer counted twice.
- Truncated or incomplete `.wfx` and `.wfn` files are refused or withheld, and truncated `.wfn` files are no longer
  read out of bounds.
- The critical-point search finds points that 1.6.0 missed.
- `qtaim_wfn_create_raw_prims` no longer overflows the stack on high angular momentum: a primitive of an occupied
  orbital with lx + ly + lz above 6, any total above 8 and negative exponents are refused.

### Still open

- **`qtaim_crystal_from_caveman` ignores the atoms you give it:** with one atom it returns the built-in lithium model
  and otherwise the built-in lithium hydride model, using only the cell volume. Do not use it for any other crystal.
- **Localization and delocalization indices are not computed:** `lambda_loc` returns the atom's electron population
  (zero for a one-electron system) and `delta_pair_out` is returned as all zeros. Do not read either as a result.
- The critical-point search is sampled and carries no completeness guarantee.
- Basin error estimates are differences of successive rules, not bounds. `max_rays` does not limit the first mesh.
  L(Ω) and volumes have no angular estimate; a single ray near tangency can be wrong by up to 4e-4 electron per
  steradian; `converged` does not cover radial panels accepted at the bisection limit. See `include/QTAIM.h`.
- A self-consistent `.wfx` that stores a density as non-orthonormal rows is refused. In a `.wfn`, the mark of an
  unavailable pair density follows `END DATA` and is lost if the file is cut there.
- A `.wfx` or `.wfn` without the optional end markers that is cut exactly between blocks cannot be recognised.
- With a spin-free X2C file, `G` and `E_IQA` use non-relativistic operators.
- The Wolfram native reference has no critical-point search.

## Machine-checked proofs

Proofs in Lean are being added, separately from the C library, under [the proof standard](lean/STANDARD.md). No theorem
statement has been approved yet.

## Comments, questions and contributions

Please [open an issue or a pull request](https://github.com/ecbrown/QTAIM/issues) on GitHub.
