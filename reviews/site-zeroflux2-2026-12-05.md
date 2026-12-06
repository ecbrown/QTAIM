# Independent review: the zero-flux text round (dev-site-zeroflux2 d0c98b5, research source rfwb 664abe9)

Date: 2026-12-05. `d0c98b5` (signed) with rfwb `664abe9` (signed, on `6af3420`), merged into master `1bbe183`. The one
conflict, in `reviews/bg-calculus-of-variations.md` (the publication of the warning appended the published check where
the draft appends its note), is resolved by keeping both paragraphs, the published one first. `31bf12e` and `ca2038c`
are contained in it. The reviewer wrote none of it.

## Verdict: PASS, publishing only with the changes below, and only with rfwb 664abe9

## Required changes

1. `site/index.template.html` (1 occurrence)
```
old: Bader's zero-flux atoms as quantum open systems from Schwinger's action principle,
new: Bader's zero-flux atoms as quantum open systems for which Schwinger's action principle holds,
```
2. `site/index.template.html` (1 occurrence)
```
old: real, transferable zero-flux atoms as quantum open systems from Schwinger's action principle,
new: real, transferable zero-flux atoms as quantum open systems for which Schwinger's action principle holds,
```
3. `site.json` (1 occurrence)
```
old: Schwinger's action principle then holds for atoms so defined: first with calculus and diagrams, then with every electromagnetic, nuclear, and relativistic term organized and added stepwise to build Dirac–Maxwell QTAIM in ℒ_chem.
new: Schwinger's action principle then holds for atoms so defined. This section takes it first with calculus and diagrams, then organizes every electromagnetic, nuclear, and relativistic term, added stepwise, to build Dirac–Maxwell QTAIM in ℒ_chem.
```
4. `site.json` (1 occurrence)
```
old: and Schwinger's action principle then holds for atoms so defined, step by step to their atomic properties.
new: and Schwinger's action principle then holds for atoms so defined; their atomic properties follow step by step.
```
5. `site/articles/bg-schrodinger-dirac.html` (1 occurrence)
```
old: and the surface term from which QTAIM builds its atoms.
new: and the surface term that Bader’s zero-flux condition makes vanish.
```
6. `site/articles/bg-schrodinger-dirac.html` (1 occurrence)
```
old: The derivation of the surface is the step that does not carry over unchanged.
new: What zero flux of ρ does in the Schrödinger case does not carry over unchanged: for <math display="inline"><msub><mi>ℒ</mi><mi>D</mi></msub></math> the amplitude term vanishes on every surface.
```
7. `site/articles/lchem.html` (1 occurrence)
```
old: terms while retaining a second-order kinetic operator (in the scalar zero-order regular approximation, zero flux of the two-component density again cancels the regional boundary term; Anderson and Ayers 2011) and tracking picture-change transformations 
new: terms. The zero-order regular approximation keeps a second-order kinetic operator (in its scalar form, zero flux of the two-component density again cancels the regional boundary term; Anderson and Ayers 2011); Breit–Pauli, with its mass–velocity term in <math display="inline"><msup><mi>p</mi><mn>4</mn></msup></math>, and <code>X2C</code> do not. Atomic operators need the matching picture-change transformation 
```

8. `site/articles/qa-coverage-lchem.html`: replace by the regenerated page (`covpage-pub.html`), which differs only in
   audit marks: nine go, on the six pages whose banners go. The unchanged generator reproduces it from the final tree.

Reasons: 1-2, the front page's description and opening still said that zero-flux atoms come from Schwinger's principle,
the claim this round removes. 3, the second clause read as the principle holding "with" every added term. 4, a broken
sentence. 5-6, the Dirac page's lede and one sentence of section 11 still said that the Schrödinger surface is built
or derived from the surface term, which the removed banner had warned of. 7, the sentence this round edits said that the
Breit-Pauli, ZORA and X2C reductions retain a second-order kinetic operator: Breit-Pauli has the mass-velocity term
-p^4/8c^2, and the X2C kinetic operator is not a differential operator of second order. This is a correction of physics
beyond the zero-flux wording.

Records: `tr_apply.py` appends to the fourteen records of the changed pages "Reviewed independently on 2026-12-05
(reviews/site-zeroflux2-2026-12-05.md): passed with the changes named there. The review covers the sentences this text
round changed (the citations in them checked against the research code's records, not the primary texts), not the
page's other statements, numbers or citations.", further-change notes to the records of the Dirac, chemical Lagrangian
and introduction pages, and a line to the coverage page's record.

Apply and re-diff: `tr_merge.sh <dir>` makes the merge, `tr_apply.py <dir> covpage-pub.html` applies everything
(all in `~/.cache/qtaim-site-review/`). My copy `trpub/` builds with `--rfwb ~/src/rfwb-zeroflux`: 79 pages, 0 problems.
`review.status` is unchanged on every page.

## Rulings on the drafter's points

- Anderson-Ayers clause "among stresses bilinear in Psi with two derivatives in all and no other field": keep, within its
  scope (one two-component particle, no vector potential). My own argument: an identically divergence-free symmetric
  stress of this order is a second curl of a derivative-free bilinear, which leaves only (delta lap - d d) rho. I also
  read and reran the drafter's `~/.cache/qtaim-site-horizons/uniq/stress.wls`: 52 forms span 11 stresses, and the
  identically divergence-free ones are that one. Dropping the clause would not be safe: (delta lap - d d) lap rho times a
  length squared is local, symmetric, gauge invariant and conserved.
- Calculus page, section 4: re-derived. psi* grad psi = grad rho / 2 + i j gives "implies" and "Otherwise it asks more";
  a surface made of paths of grad rho has grad rho . n = 0. With the wall free as well, the first variation of the
  integral of L has the wall terms -(delta psi* grad psi . n + c.c.)/2 + L delta h, delta psi and delta h independent, so
  grad psi . n = 0 and L = 0. Section 5 sentence and card: right.
- Dirac page, "The derivation of the surface ...": change it (string 6); the banner's removal depends on it.
- "Zero flux defines the atom" without "whole basins": no change required. It is Bader's defining boundary condition, the
  spine page states the whole-basin requirement where it argues the point, and no sentence offers zero flux as
  sufficient against it.
- Hub section 3, one-component scope and K = lambda psi^+ sigma psi: right (derived for the warning).
- Chemical Lagrangian page: for T = -div(K grad)/2 with K = 2c^2/(2c^2 - V) (scalar ZORA), the stationary equation gives
  L = -div(K grad rho)/4, so zero flux of rho cancels the regional term (derived). The species sum is -1/4 of the flux of
  grad Gamma_MC. The figure recompiles byte for byte and was read.
- Front-page and introduction strings in `build_site.py`: right.

## Other changes checked

Spine page (introduction, box, equation label, section 3, card), the spinor note (identity derived for the warning), the
divergence page's stress sentences (j + beta curl(psi^+ sigma psi) and the stress that balances it, derived), the
sentences in h2-bo, h2p-bo, h2p-field, h2p-sta and hehp-bo, the zero-flux and density-matrix pages. The five research
pages were rendered in headless Chrome from `trpub/docs` (other hosts blocked): the new sentences appear, no script error
and no missing file. The eight changed articles of this repository parse.

Citations inside changed sentences, against records only: h2p-field's Bader 1990 section 8.5, eqs. 8.214, 8.217 and
8.220 agree with `spec/action-principle.md` (I1); the scalar ZORA statement agrees with that file's [abstract] record of
Anderson and Ayers 2011.

Sweep for wording: raw text, scripts and attributes included, of every `tools/research/web/*.html` in rfwb-zeroflux, of
every HTML, JS and JSON file of the built `docs/`, of `site.json` and the front-page template, for lists of derivation
and kinetic-energy phrasings (`sweep.py`, `sweep2.py`). Apart from the strings above, page titles with the links to them, and the coverage page's note
(below), no hit derives the zero-flux surface from the principle in a published page. Ruled neither a change nor a banner (optional wording): the
front page's "then derives the molecule and its open quantum atoms"; `iqa-model`'s "fixes each atom's kinetic energy
T = G = K" (Schrödinger, the equality shown; "makes T = G = K" would match the other pages). `essay-variations-first`
before "Bader's condition is different" speaks of the natural condition on psi, and stays right. An unpublished research
page, `h2p-lchem-max.html`, says the regional variation "selects the strictly positive" density: mend before publishing.

## For the maintainer

- String 7 is a physics correction beyond the approved zero-flux wording.
- Page titles "Bader's atoms from Schwinger's action principle" (page, links, front-page card) and the coverage page's
  note on it, "the zero-flux atom from Schwinger's action principle" (dated with the list of pages, 4 December), remain.
- The second-variation draft `2b85612` still describes the calculus page's old section 4 sentence.

## Not checked

The changed pages' other statements, numbers and citations; primary texts of any citation; the research pages beyond the
changed sentences; browsers other than headless Chrome.
