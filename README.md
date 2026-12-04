# Quantum Theory of Atoms in Molecules: Beyond the Born-Oppenheimer Approximation

**The orthodox Bader QTAIM, as a C library anyone can link.** Bader's quantum theory of atoms in molecules as
defined in his 1990 book:
- the critical points of the electron density (certified, not just found);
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
populations of formaldehyde against critic2, and none against Multiwfn. The pages below are its showcase.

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

## Known issues in 1.6.0

- Do not load a four-component (spinor) `.wfn` or `.wfx` file: it is accepted, and only the large component is returned,
  without an error.
- Interaction energies (IQA) of open-shell wavefunctions reloaded from a `.wfn` or `.wfx` file are wrong, because a
  closed-shell exchange formula is applied (reproduced: a helium triplet is off by 0.67 hartree, a lithium doublet by
  0.087 hartree).

- Interaction energies of open-shell wavefunctions built by the geometry-only constructor
  (`qtaim_wfn_from_caveman`) are also wrong: no exchange is applied (a helium triplet is off by 1.35 hartree).
- **Basin populations of well-separated fragments can be badly wrong without any error** (computed without IQA): two
  helium atoms 34 bohr apart each integrate to 4 electrons, 8 in place of 4 in all. In a 6-31G test it begins between
  10 and 12 bohr.

- **Truncated or incomplete `.wfx` files can load without an error** and give wrong results: a file cut off inside its
  state density matrices loads as a molecule with fewer electrons, and an empty, garbled or cut-off two-electron density
  block is accepted as exact (for HeH⁺ an empty block drops about 1 hartree of electron repulsion). Check the electron
  count of a loaded wavefunction against the file.
- **Loading a truncated `.wfn` file can read out of bounds:** a file cut off inside a centre or type-assignment line
  makes the loader read past the end of its buffer. Load only complete files.
- **`qtaim_crystal_from_caveman` ignores the atoms you give it:** with one atom it returns the built-in lithium model and
  otherwise the built-in lithium hydride model, using only the cell volume. Do not use it for any other crystal.
- **Localization and delocalization indices are not computed:** `lambda_loc` returns the atom's electron population (zero
  for a one-electron system) and `delta_pair_out` is returned as all zeros. Do not read either as a result.
- **`qtaim_wfn_create_raw_prims` overflows the stack** for an occupied primitive with angular momentum above 6. Do not
  pass it such input.
- **`qtaim_find_critical_points` can miss critical points,** including a maximum away from the nuclei, while
  n − b + r − c still equals 1. Do not treat the list as complete.
- **Interaction energies of a `.wfn` file with fractional occupations are wrong,** without an error, because a
  closed-shell determinant formula is applied. For a correlated wavefunction attach its pair density; otherwise do not
  use them.
- **Basin populations can miss the requested tolerance although the report says converged.** Check the sum of the
  populations and each atom's L, and tighten `tol_N`.
- **`dV_surf` is returned as zero** and is not a result.
- **`QTAIM_OK` from `qtaim_refine_and_certify_cp` does not mean it converged.** Check the gradient relative to the
  density.
- **`qtaim_spacetime_sylvester_4d` depends on the scale of its matrix.** Rescale it to entries of order one first.

Fixes are in progress.

## Machine-checked proofs

Proofs in Lean are being added, separately from the C library, under [the proof standard](lean/STANDARD.md). No theorem
statement has been approved yet.

## Comments, questions and contributions

Please [open an issue or a pull request](https://github.com/ecbrown/QTAIM/issues) on GitHub.
