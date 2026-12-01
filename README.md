# Quantum Theory of Atoms in Molecules: Beyond the Born-Oppenheimer Approximation

**The orthodox Bader QTAIM, as a C library anyone can link.** Bader's quantum theory of atoms in molecules as
defined in his 1990 book:
- the critical points of the electron density (certified, not just found);
- the bond paths and the molecular graph;
- the zero-flux interatomic surfaces and the atomic basins;
- the atomic properties: populations, multipoles, volumes, the kinetic energies G and K, the atomic Lagrangian L(Ω),
  and the atomic energy by the virial theorem.

It is written in C17 behind one stable C ABI: reentrant, with no global state, and portable across gcc, clang, icx and
MSVC. Bindings make it linkable from Python, Julia, R, Fortran, C++, the Wolfram Language and Rust. It is MIT-licensed,
so any code, open or proprietary, can link it.

The code is the best of what is developed in the research code, rfwb. A part comes here only once it is final,
validated against Multiwfn and critic2, and reviewed. The pages below are its showcase.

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
