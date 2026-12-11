# Independent review: `qa-q020-what-is-new`

- **Page:** `site/articles/qa-q020-what-is-new.html` (`slug: qa-q020-what-is-new`)
- **Reviewed HTML SHA-256:** `fd01c67db91a98d4b553e90f69d8de56b8a4e569fa8c08ac096f0651173fc90c`
- **Verdict:** **passed**, for the page’s scoped summary of existing literature, reviewed derivations, selected calculations, and open work.
- **Reviewer scope:** independent claim-level comparison against current local handoffs and existing review records. This page contains no new computed result; the underlying calculations and cited primary works were not re-reviewed in full here.

## Claim checks

1. **Established work and prior literature.** The opening identifies ordinary electronic-density zero-flux QTAIM as the starting point and presents open-system/RDM methods, the multicomponent mass-weighted field, and relativistic surface proposals as prior work. The linked `site/articles/lchem.html` bibliography records the relevant literature and its `[read]`, `[abstract]`, `[secondhand]`, or `[record]` status; `reviews/lchem.md` checks the cited scope. `MULTICOMPONENT_HANDOFF.md` defines `Γ_MC` from species one-particle marginals and lists Gharabaghi–Shahbazian and Goli–Shahbazian as sources. Q20 makes no claim that its literature survey is exhaustive and explicitly rejects a priority inference.

2. **Geometric-algebra status.** Q20 now calls `𝒢_chem` a *proposed algebraic encoding* and limits the exact-conversion claim to cases where both forms were derived on the same state and region. This matches `site/articles/research-spacetime-basin-balances.html`, which says the matched `𝒢_chem` description has not yet been evaluated on a common molecular basin, and `site/articles/research-lagrangian-ga44.html`, which distinguishes the implemented single-particle algebra from a regional chemical action or basin balance. The specific dyadic/GA zero-flux correspondence for the fixed-R isotope study is re-derived in `reviews/hdp-mass-ramp.md`. `SCIENCE_HANDOFF.md` and `AGENTS.md` likewise state that implementation parity checks conversion or consistency, not physical correctness.

3. **Stationary Dirac surface result.** The page gives the electron-sector field `Γ_e = J_e^0 = ψ†ψ`, distinguishes it from `Γ_MC`, and states the result only for a smooth eigenstate in a static scalar potential, the declared nuclear frame, a fixed regular wall, one component-gradient ordering of the least-squares action, and the reviewed real-amplitude variations. `site/articles/research-dirac-surfaces.html`, `reviews/research-dirac-surfaces.md`, and the “From the spatial selector to a spacetime calculation” section of `DIRAC_MAXWELL_ROADMAP.md` support this scope. The page correctly says the first-order action selects no wall by that variation and does not present the condition as a unique Dirac surface law. It does not call either density strictly positive, consistent with `MULTICOMPONENT_HANDOFF.md` and `AGENTS.md`.

4. **Selected calculation summaries.** The H₂⁺/HD⁺ three-body comparison is consistent with the passed `reviews/h2p-nonbo.md` and the multicomponent handoff: it compares the molecule-fixed electron marginal with a center-of-mass mass-weighted field for selected states, without claiming all RDM contractions or joint-density topology are validated. The HD⁺ claim is accurately limited to a fixed `R = 2` bohr conditional-electron-density study, not a vibrational average or `Γ_MC` result (`reviews/hdp-mass-ramp.md`, `site/articles/hdp-mass-ramp.html`). The spacetime sentence refers to prepared H₂⁺ examples and controls covered in `reviews/research-spacetime-cp-tests.md`; it does not claim a complete locator. That record applies to an earlier page hash and explicitly leaves later section 8 classifier wording outside its review. Q20 relies only on the reviewed molecular examples and repeats the limitation that they do not establish completeness for a general evolving molecule.

5. **Open chemical-Lagrangian target and priority.** The final section agrees with `DIRAC_MAXWELL_ROADMAP.md`’s unfinished common-state Dirac, Maxwell, and quantum-nuclear ledger and its open dyadic/`𝒢_chem` comparison. Its needs for species-resolved RDM contractions, common-frame `Γ_MC` jets, moving-basin fluxes, and independent molecular comparisons match `MULTICOMPONENT_HANDOFF.md`. The page distinguishes that target from completed components and states that no priority claim follows from project calculations.

## Markup and scope checks

- The article fragment parses with `xml.etree.ElementTree` when wrapped in a root element; IDs are unique.
- Zero `mathvariant="bold"`, `!`, or raw backticks. There are no SVG blocks.
- All five relative article links resolve to manifest entries whose current review status is `passed`.
- The reviewer made no article or manifest edits; this review record is the only file created by the reviewer.

This verdict is limited to Q20’s synthesis and the existing reviewed evidence cited above. It is not a fresh re-derivation of the linked pages, a primary-literature re-read, an exhaustive novelty search, or a priority determination.
