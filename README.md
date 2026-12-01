# QTAIM

The public home of a project that carries Bader's quantum theory of atoms in molecules (QTAIM) term by term through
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

The build wraps each page in a full HTML document, replaces its opening with a neutral question, points shared
scripts at `docs/assets/`, rewrites links between pages, checks each scene's agreement test, and records every file's
SHA-256 in `docs/manifest.json`. Pages with large data fetch it from `https://ftp.ericcbrown.com/pub/QTAIM/<page>/`;
the build stages those files in `upload/` and uploads nothing itself.

## Licences

- Text and figures: [CC BY 4.0](LICENSE-CONTENT.md).
- Code: [MIT](LICENSE).
