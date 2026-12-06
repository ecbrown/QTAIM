# Independent check: the spine page retitle (dev-site-retitle 369e572, rfwb cf789ad)

Date: 2026-12-05. `369e572` (signed, on `947195a`) and rfwb `cf789ad` (signed, on `664abe9`). The reviewer wrote
neither.

## Verdict: PASS (publish with rfwb cf789ad)

- Every changed word is "from" becoming "and", in the title, headings, links and the front-page cards
  (`site.json`, `tools/build_site.py`, nine articles, the coverage page, `h2p-bo` and `hehp-bo`).
- My build with rfwb `cf789ad` gives 79 pages, 0 problems, and the committed `docs/` except the manifest's version
  string.
- No "from Schwinger" remains in any tracked file outside `reviews/` or in the built `docs/`, searched with HTML
  entities, tags, JavaScript escapes and line breaks normalised; none in the research pages of rfwb `cf789ad`.
- The coverage page is reproduced by the generator from its updated `data.json`. A rerun of `cov_data.py`, which
  starts from `orig/data.json`, would restore the old title and note. Add to `cov_data.py`, after `D` is loaded
  (checked: it gives the same `data.json`):

```
D = json.loads(json.dumps(D, ensure_ascii=False).replace("Atoms from Schwinger's Principle", "Atoms and Schwinger's Principle").replace("the zero-flux atom from Schwinger's action principle", "the zero-flux atom and Schwinger's action principle"))
```

## Record lines

For `reviews/bo-spine.md`:

> 2026-12-05: retitled "Bader's atoms and Schwinger's action principle" at the maintainer's request. Checked
> independently (reviews/site-retitle-2026-12-05.md): no reference to the old title remains.

For `reviews/bg-calculus-of-variations.md`, `commentary-cioslowski-dirac.md`, `essay-variations-first.md`,
`iqa-model.md`, `lchem.md`, `qa-coverage-lchem.md`, `research-bader-keith.md`, `research-lih-rocksalt.md`,
`h2p-bo.md`, `hehp-bo.md` (these two with "in the research source (rfwb cf789ad)") and `introduction.md` (for the
front page and introduction):

> 2026-12-05: references to the spine page follow its new title, "Bader's atoms and Schwinger's action principle".
> Checked independently (reviews/site-retitle-2026-12-05.md).

## Not part of the rename

rfwb `docs/concordance/Chapters/ch05/subsystem_variation.tex`, line 243, says chapter 8 "reaches the zero-flux
condition from Schwinger's action principle": research notes, not a title and not on the site; for the maintainer.

## Not checked

The pages' other text.
