# Independent review: the Wolfram Community draft notebook (dev-1.8.0-nb)

Date: 2026-12-05. First pass on `9e0f552` (signed), with the toy of `1f54a0e` (its `dev/toylc` is identical).
Addendum on `cdb0578` (the magnetic fix applied) plus the uncommitted line linking the toy page in the
`dev-1.8.0-nb` working tree. The reviewer wrote none of it.

## Verdict: PASS, with one sentence to add and one thing only the maintainer can write

1. `dev/toynb/ToyPost.wl`, text cell "What goes beyond it", second item (required):
```
old: restricted kinetic balance; Bader's book develops the theory for nonrelativistic densities.
new: restricted kinetic balance; Bader's book develops the theory for nonrelativistic densities, and for a four-component electron, bounding atoms by zero flux of the density is a convention, which the first-order Dirac Lagrangian does not derive.
```
   The section's purpose is to separate orthodox QTAIM from what goes beyond it, and this is the main theoretical step
   beyond. The site says the same (bg-schrodinger-dirac, section "What Zero Flux Means for Each").
2. Before posting, the maintainer replaces "[Author: add here what you checked yourself before posting.]". The
   Community guidelines (read 2026-12-05) ask for the tool, the sources and what was done to verify; the paragraph
   gives the first two and the machine checks. It may add that an AI reviewer agent reviewed the post.

The first pass's required magnetic-field spin conditions are in `cdb0578`, as given.

## The added link line

"An interactive web page on the same toy model is published at https://<site address>/QTAIM/research-toy-lchem/." (The host name of the site is written <site address> in this record; it is the address in `site.json`.)
PASS. It is accurate: the page runs the C toy of the same model, which the notebook's tests compare against. The
address was checked on this machine only: its web server (name resolved to 127.0.0.1) answers 200 with the bytes of
`docs/research-toy-lchem/index.html` on master `ecdf295`, and `site.local.json` gives `https://<site address>/QTAIM/`
as the site address. Not checked from outside.

Recommended, not required:

- Add after it: "It uses the CODATA 2018 speed of light, so its \[Epsilon] and exact changes differ from those here by
  about 1.4 parts in 10^9." The post takes c from Wolfram's database (137.0359991775901). Exact electron-number
  change of atom A: -2.2146639416e-8 here, -2.2146639447e-8 on the page; the ratio, 1 + 1.362e-9, is the squared
  ratio of the two c values (1.366e-9) less the small differences of the other constants.
- The line sits in the AI-assistance paragraph; a cell of its own (or a Hyperlink) would read better.
- For the maintainer: the toy page says "Its source is not yet public" (the C toy). This post publishes Wolfram source
  for the same model. Confirm that this is intended.

## The orthodoxy section ("Which parts are orthodox QTAIM, and which go beyond it")

- "The definitions ... are applied unchanged, also when fields or motion are switched on": supported by Bader 1990,
  pp. 402-405 (eq. 8.202 gives the rate of change of an atom's population with its moving surface; section 8.5, eqs.
  8.208-8.214: with fields the on-shell Lagrangian density is still a divergence of the density's gradient, through
  which the zero-flux condition enters).
- "What goes beyond it": the model density, the four-component construction and the point-nucleus singularity at
  finite c are right and are borne out by the notebook's cells; change 1 completes the second.

## Checked

- First pass: fresh build from `9e0f552` in my own export, identical to `build/notebooks/QTAIM_ToyLChem.nb` apart from
  cell identifiers; both ctest tests pass (replay in a fresh kernel; 80 comparisons with the C toy and its exact
  reference).
- Addendum: `cdb0578` plus the working-tree `ToyPost.wl` plus change 1 and the recommended sentence builds; both
  ctest tests pass; the saved notebook contains the link once and no account name.
- Outputs read against the text: constants, symmetry, critical points and Poincare-Hopf (the two long outputs, Out[7]
  and Out[23], read in full for the addendum), the symbolic identities, roots and residuals, traced paths, basins
  (11328 of 11328 beyond the margin in both states), exact integrals against quadrature, closure, the tiny change and
  its three methods, the coupling plot, derivatives against symbolic differentiation, electric, magnetic and moving
  settings, the value next to a point nucleus. No contradiction.
- Graphics exported and viewed. Four of eight exports came out on a dark background, where the hard-coded black
  points of Out[31] are barely visible; check the figure's look in the posted notebook.
- Mathematics: the closed forms and zero-flux arguments of both states, the plane integrals, the contact-energy formula
  and its sign, the electric-field equivalence, the transport formulas and the magnetic statements (the last two as in
  the toy page and second-variation reviews).
- Scope: apart from the orthodoxy section (ruled on above), the post shows what the published toy page shows. The
  magnetic example states that a zero-flux surface of the density is crossed by the current and draws no conclusion
  about which surface defines an atom. No unpublished research result; the C implementation is mentioned only as a
  check.
- Self-contained plain Wolfram Language; no local path or package; the one reference is Bader 1990.

## Re-diff target

`~/.cache/qtaim-site-review/nb/link/src/dev/toynb/ToyPost.wl` (`link_apply.py` applied to `cdb0578` with the
working-tree `ToyPost.wl`, copied to `link/ToyPost.main.wl`). For the required change alone, drop the second
substitution. Built notebooks get fresh cell identifiers: compare with `nbcmp.py a.nb b.nb` in the same directory.

## Not checked

How the notebook renders on Community; other Wolfram versions and platforms; the post's wording as a forum post; the
link from outside this machine.
