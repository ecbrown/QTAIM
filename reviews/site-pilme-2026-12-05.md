# Independent check: the Pilme citation fix (dev-site-pilme ea69abe)

Date: 2026-12-05. `ea69abe` (signed), on `a5c4e7e`. The reviewer wrote none of it.

## Verdict: PASS

- Authors of J. Chem. Theory Comput. 10, 4830 (2014), doi 10.1021/ct500762n, "QTAIM analysis in the context of
  quasirelativistic quantum calculations": J. Pilme, E. Renault, F. Bassal, M. Amaouch, G. Montavon, N. Galland, in
  that order (Crossref and Europe PMC records). No "Ayed" remains in `site/` or `docs/`.
- The claim attributed to it, against the public abstract (Europe PMC): the authors implement QTAIM in two-component
  relativistic calculations including spin-orbit coupling and apply it to astatine compounds. That supports its use as
  a practical convention. The abstract does not say how the surfaces or any spin-current boundary term are treated.
- My build gives the committed `docs/` except the manifest's version string; 80 pages, 0 problems.

## Record line (for reviews/commentary-cioslowski-dirac.md)

> 2026-12-05: authors of J. Chem. Theory Comput. 10, 4830 (2014) corrected. Checked independently
> (reviews/site-pilme-2026-12-05.md) against the Crossref and Europe PMC records and the public abstract, which says that
> QTAIM was implemented for two-component calculations with spin-orbit coupling, not how its surfaces or boundary terms
> are treated.

## Not blocking

The parenthesis after "antisymmetric spin-current boundary terms enter alongside ..." can be read as saying that Pilme
et al. apply those terms. Safer: "(with spin-orbit coupling, QTAIM atoms of the two-component density are used as a
practical convention by Pilme et al. 2014; the general Lagrangian framework is that of Anderson and Ayers 2018)".

## Not checked

The paper's text; the page's other statements and citations.
