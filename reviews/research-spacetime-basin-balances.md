# Review record: spacetime basin balances

Updated 8 December 2026. Page: `site/articles/research-spacetime-basin-balances.html`.

**Status: in review.** This record pins the current source and numerical artifacts. It is not an independent scientific review and does not authorize a status change. The page remains `in-review` in `site.json`.

## Source-author checks

- The article fragment parsed under `xml.etree.ElementTree` when wrapped in a root element. The source scan also found no raw exclamation mark, backtick outside `<code>`, `mathvariant="bold"`, or prohibited surface wording. These are author checks only; `build_site.py` was not run.
- The recorded RFwB Wolfram checks report `all_pass: true`, and the C17 free-Dirac oracle reports its local equation/continuity residuals and cap integrals. These are source-authored calculations, not independent verification.
- The QTAIM article source SHA-256 is `afd33f3331a510eec92a714062f35ac554130e35e3dadcd08de7d9f21caadba1`.

## Pinned RFwB artifacts

The numerical sources and outputs are in the RFwB worktree `~/src/rfwb-spacetime-basin-balance` (branch `work/spacetime-basin-balance`, based at `d2fd1bb`). The hashes below identify the current working-tree files; they are not a released or independently reviewed dataset.

| Path relative to RFwB checkout | SHA-256 |
|---|---|
| `tools/research/spacetime_basin_balance/check.wls` | `81f6ddc3f2d2c1777af9f4e8eab6b8f83cc825c7104236e62c540c6fb129901f` |
| `tools/research/spacetime_basin_balance/wall_enclosure.wls` | `08a82986032351d57887bfdb292a6ad194d9692ac7c8eae361395939c8d80e92` |
| `tools/research/spacetime_basin_balance/free_dirac_oracle.c` | `2ba2ddd955c7d01bfabe49854db068c9fda1928fbb8e84f647fcb945529e8472` |
| `build/spacetime_basin_balance/check.json` | `509866bfa2803185af67f3fd9fb1ee0d96edc8bad9d3ca7e32985abe63d0a1ac` |
| `build/wall_enclosure.log` | `2d5a94abb7ea96c5fde19678f0c9b6a7c1a825a79167bb4cebac234aac9e349b` |
| `tools/research/spacetime_basin_balance/build/free_dirac_oracle.log` | `6c1a65d9b481d6d8ef1a008a71f0f2514312798634775301dc40633ac9998398` |
| `tools/research/spacetime_basin_balance/h2plus_dirac_time.c` | `5b7d5ada43db8df536d5537143c2a92d4efb7286a864de80458f23b90032b974` |
| `build/spacetime_basin_balance/h2plus_dirac_tube_12.json` | `dd531f614534cc95c7b47582e1b8e889c97876f74fbedec9375245d4595e8d30` |
| `tools/research/spacetime_basin_balance/finite_nucleus_h2pd.c` | `606cdfe077f0fa37a4cb10586866726370212f963219abb0ea68490cb9a99442` |
| `tools/research/spacetime_basin_balance/finite_nucleus_benchmark.md` | `c5babe2efee76d4438619fc5011b2d1a5de76924c72f95a5560b85258566c318` |
| `build/finite_nucleus/finite_nucleus_lihe_h2pd.json` | `a16161f6459ff0b37c78f722f6892388a48e39d3ecfa00e88c999a35d6a38e98` |
| `build/finite_nucleus/finite_nucleus_lihe_h2pd_fine.json` | `a353cca4aa1328720b6e796751386575844d4b89026b043297b2408add74472a` |
| `tools/research/spacetime_basin_balance/README.md` | `dc7dc8928c78a60b82180d4e7296fb120ad162ffb8183874eded79e670cc56ea` |
| `build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/combined_relaxed_grounded_p26.json` | `6717a7faee60350b9828ba8480e83734b0285f8d65785fece5406ae6f85fa2ca` |
| `build/molecular-stress-ledger/cavity_grounded_nuclear_and_image/relaxation_k5/witt_grounded_audit.json` | `191567775a7230468ef75ff910e01391fbf116d5829b780c5edb5d8465e5791c` |

The [independently reviewed HD⁺ ground-state comparison](hdp-ground-state.md)
covers the stationary energy and pair moments. It does not review the
moving-basin claims here.

## Independent verification still required

- Re-derive the cap, side, relative-current, and source signs, including the observer/cap transformation caveat and the stress-energy channel conventions.
- Independently reproduce the exact free-Dirac density jets and verify the whole-box endpoint signs, positive radial curvature, unique branch, and speed bound with an independently checked enclosure method. The C17 quadrature and Wolfram interval output are author calculations.
- Recompute the molecular integrations and their truncation and quadrature errors independently. The H₂⁺ result is a bounded finite-basis segment; the LiHe local trace reuses the existing solver state and does not validate the full basin population.
- Check the cited page claims and the model limits against the source records. No self-consistent electron–field–nuclear calculation, whole-molecule convergence result, or complete ℒ<sub>chem</sub>/𝒢<sub>chem</sub> evaluation is established here.

Until those checks are completed and recorded by a reviewer who did not author the page, the page and this record remain in review.

## Realignment (2026-12-11)

**Codex review: round 2 passed the realigned text with sha256 `19d82d5840319d5e3014c28ea576c3edbfc3b84efbbc07bebbf8cfec0bb30b21`; one advisory of that round was applied afterwards.** The text of sha256 `48216e516de5a151fc02c7ddfc92b85dd690963be25addac7af88c71a65a3c69` differed from the reviewed text only by the reviewer's own advisory replacement of the abbreviation "BCP" by "tangent plane at the bond critical point". The status is left for the coordinator to set at merge; the page stays in review for the reason stated at the top of this record, and the numbers of section 3 could not be checked for lack of data.

Changes: the opening is a neutral question that states the balance law, the selector postulate and the glossary anchors; the scope note and section 1 say that the cap-to-cap law holds for every family of regions, that the selector postulate chooses the regions, and that the component-gradient stationarity result restates a boundary property of the selector's basins and does not determine the atoms (the wording of this sentence was corrected afterwards, see the section on the full review below); "BCP" is spelled out; "modelling" and the site name in the title follow the American and AIM conventions. No number was changed (the numerals of the base page are unchanged; the only numeral added is the index 0 of x0 = ct). Of the 53 MathML expressions of the base page, two were replaced and five added by the edits that the rounds of Codex led to.

- **Reviewer:** Codex (model gpt-6-astra, reasoning effort ultra, read-only, given the page, the diff, AGENTS.md, the glossary, the register and the earlier record), not the author of the edits. Round 1: CHANGES REQUIRED, 2 blocking and 4 advisory findings, all applied: the boundaries of the basins (not the basins) trace the three-dimensional side in spacetime; the stress-energy substitution carries the factors of c that follow from x0 = ct (j^i = c T^{i nu}, s = c f^nu); the observer's four-velocity is dimensionless; "four-dimensional scalar" became "frame-dependent spacetime density"; a missing space; "QTAIM article" became "article". Round 2: PASS with one advisory (the abbreviation "BCP"), applied.
- **Not checked, for lack of data in this repository:** every number of section 3 (the free Dirac model, the prescribed Maxwell field, the H2+ patch and grounded cavity, HD+, the finite-nucleus LiHe patch) and the research-code artifacts pinned above. The pages linked from this one were not available to the reviewer.
- **sha256 of the page at the end of these two rounds:** `48216e516de5a151fc02c7ddfc92b85dd690963be25addac7af88c71a65a3c69`. The final page and its sha256 are given in the section on the full review below.
- **Quick diff check of the final diff (the reviewer's "BCP" advisory): fresh Claude Sonnet 5.5 agent, low effort, 2026-12-11, PASS.** It was given the text Codex passed (sha256 `19d82d5840319d5e3014c28ea576c3edbfc3b84efbbc07bebbf8cfec0bb30b21`) as the old page, the final page (sha256 `48216e516de5a151fc02c7ddfc92b85dd690963be25addac7af88c71a65a3c69`) as the new page, the word diff, the site rules, the glossary and the standards, and it confirmed that the one changed hunk spells out an abbreviation and changes no claim, number, equation, opening or framing, that names and spelling follow the standard, and that the build log ends with 0 problems and the page parses as XML. With it, the Codex pass carried over to the text of sha256 `48216e516de5a151fc02c7ddfc92b85dd690963be25addac7af88c71a65a3c69`. The page was edited again afterwards, in response to the full review recorded below, which also found the sentence "restates the selector as a variational condition" wrong; it was corrected. The status is left for the coordinator.
- **Codex outputs (session scratch, not durable):** `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/codex-findings/research-spacetime-basin-balances/`.
- **For site.json:** none; the title and the card agree with the page.

## Full review (2026-12-11): Codex gpt-6-astra ultra

**Rounds: 3. Final verdict: PASS.** The page changed after the last round, by the edits made in response to its findings; the final page has sha256 `0946567c61880b2bcb67a51a22a46c97e0c59f0402a79052f4b8e2417d693f80`. The status is left for the coordinator to set at merge.

The coordinator reported on 2026-12-11 that the Codex quota was exhausted (runs end with exit code 75; it returns at 2026-12-18 22:23), so the round that would have followed the third was not attempted. The edits made after round 3 were read by the Wolfram AI instead (model gpt-5.4); that read is the last section of this record.

The maintainer decided on 2026-12-11 that every page whose mathematics changed gets a Codex review. Codex (model gpt-6-astra, reasoning effort ultra, read-only sandbox) read a snapshot of the full package of the page (the page and the page before the realignment, the word diff, the glossary, the register, the determination theorem, the standards, the linked pages and the assets, if any), with the original full-review prompt of the realignment (the prompt of the Gemini review) and a block that asks for an independent re-derivation of the mathematics, of the numbers against the data and of the citations. The outputs, the prompts and the snapshots are in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/codex-out/`.

- Round 1 read the page with sha256 `3592076f77acd3284ce4da4f6a9c86574f3733cf53401c2453d744d15728497f` (finished 2026-12-11 22:51; prompt sha256 `06655368f7fff910ddcb331b11dc9e53992298516bd6715eb511d3884827e62f`).
- Round 2 read the page with sha256 `58e87dd660100bd03b0da37373aea23e476b7713c786f10d9b258d8aef32dfee` (finished 2026-12-11 22:54; prompt sha256 `5730a2107dec85a51d8f69f6191d69623a41b3914f9dc8a1f092a66072a35b68`).
- Round 3 read the page with sha256 `aa696ff02507cef43f3433fbb4367c79f2bccc49ceff1b52bb710fa85b75c6ba` (finished 2026-12-11 23:00; prompt sha256 `5fef66434ec496d7b3ae2f8ed20ef68c3c36a4fe4f89bc334b1fe3db47d96b23`).

Findings and dispositions:

- **Round 1: PASS.** The page was sent to Codex because it carried the same sentence that Codex found wrong on the Dirac surfaces page ("restates the selector as a variational condition"); the sentence was corrected first. This page had passed two Codex rounds of the earlier review.
  1. ADVISORY. State the hypotheses of the cited variational result (a smooth eigenstate of a static scalar-potential Dirac Hamiltonian in the nuclear rest frame; arbitrary boundary traces; a fixed regular surface). *Disposition:* Applied.
  2. ADVISORY. Spherical symmetry does not make the whole critical set one shell; say that the tracked positive-radius critical point becomes an entire shell. *Disposition:* Applied.
  3. ADVISORY. Define "caps" at first use. *Disposition:* Applied.
- **Round 2: PASS.**
  1. ADVISORY. "Extends the postulate to a moving state" leaves open whether the nuclei move; the frame prescription for moving nuclei is open. *Disposition:* Applied.
  2. ADVISORY. Explain the normalization of the spatial stress-energy channels (c times a momentum component) where the substitution is introduced. *Disposition:* Applied.
- **Round 3: PASS.**
  1. ADVISORY. The disclaimer of the numerical examples is too broad: the table includes the HD+ comparison with published explicitly correlated Gaussian calculations. *Disposition:* Applied, in the words of the reviewer.
  2. ADVISORY. The sentence on the "population, energy, and action ledgers" refers to an action current that the page does not define. *Disposition:* Applied, in the words of the reviewer.
  3. ADVISORY. The abbreviation "ECG" is not expanded. *Disposition:* Applied: "comparison of perimetric and explicitly correlated Gaussian calculations".

What the reviewer could not check in the last round (its own list, shortened):
- Free Dirac example: the two-mode construction, endpoint radii 3.9 and 4.4, time interval 0.4–2.2, speed bound 0.485, and equation/continuity residual below 7\times10^{-16}. The state and interval certificates are missing.
- H₂⁺ patch: the calculation at R=2 bohr and basis order 12, residual 5.1\times10^{-10}, and refinement difference 6.8\times10^{-10}.
- Grounded cavity: energy residual 6.04\times10^{-10} hartree and axial residual 1.26\times10^{-8} hartree in cP_z units.
- LiHe patch: use of charges 3 and 2, radii 2.4440 and 1.6755 fm, separation 1.2 bohr, transverse radius 0.30 bohr, displacement 0.0975 bohr, and residuals 1.09\times10^{-8} and 2.71\times10^{-9}. The nuclear-radius provenance, computed state, and trace outputs are missing.

What the reviewer reports as checked in the last round (reported as given; the author did not verify it):
- Mathematics: Independently re-derived Reynolds signs, graph normal speed, observer-density contraction, Dirac real-amplitude invariance, the restricted static boundary variation, stress-energy factors of c, and radial critical-shell degeneracy; no blocking error found.
- Numbers: All numerical table values match old-page.html; the printed LiHe residual ratio is approximately 4.02, consistent with “a factor of four.” Computational validation remains limited as listed above.
- Citations: Both glossary anchors exist, all seven linked articles are supplied, and their text supports the attributed claims and limitations.
- Writing rules: XML fragment parses; neutral opening, American spelling, surface terminology, and AIM usage comply. No prohibited exclamation marks, backticks, bold MathML attributes, quotations, or AI/reviewer names were found.
- Message fit: Balances apply to arbitrary regions; the selector supplies the nuclear-frame basins; zero flux is treated as their boundary property; research extensions remain open. No general impossibility theorem for the full Dirac–Maxwell action is asserted.

## Read of the changes since the last Codex round (2026-12-11): Wolfram AI, gpt-5.4 through Wolfram AI Access (LLMSynthesize)

**Reads: 1. Final verdict: PASS.** The final read had the page with sha256 `0946567c61880b2bcb67a51a22a46c97e0c59f0402a79052f4b8e2417d693f80` (the final page). The status is left for the coordinator to set at merge.

The Codex round that would have followed round 3 could not run: the coordinator reported on 2026-12-11 that the quota of Codex was exhausted (runs end with exit code 75; it returns at 2026-12-18 22:23); the author did not attempt a further Codex round. The maintainer's rule is that no review waits, and the coordinator directed that every Codex review still owed go to the Wolfram AI review server, focused on what changed since the last reader. This is that read. Codex reviews that had finished stand as recorded in the section above.

The package held the page as it was then (large SVG blocks replaced by markers), the word diff of the page as Codex read it in round 3 against that page, the site rules, the glossary, the register of postulates, the determination theorem, the standards table and the text of the pages that this page links to. It held no earlier record, no AGENTS.md, no file that names the maintainer, no e-mail address and no path under a home directory (a scan for the maintainer's name and user name, for e-mail addresses and for home and scratch paths found none; the page and the linked pages name the authors whom they cite, as a scientific text must; a user name in the repository links of one linked page was replaced in the copy). The prompt asked for a focused read: the flagged items below (the edits since round 3, each with the finding that led to it) first and in depth, then the rest of the page. The model was gpt-5.4 for every read (the first choice; no fallback was needed). The outputs and the packages are in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai-out/` and `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai3/research-spacetime-basin-balances/`.

- Read 1 had the page with sha256 `0946567c61880b2bcb67a51a22a46c97e0c59f0402a79052f4b8e2417d693f80` (finished 2026-12-11 23:26; model gpt-5.4; prompt sha256 `c2c2ce04c3e41f0910c9ac3ba1a04428b17484e76715f215c2c6b347d3856562`; the page file of the package, sha256 `0946567c61880b2bcb67a51a22a46c97e0c59f0402a79052f4b8e2417d693f80`).

Flagged items (the edits since round 3), with the reviewer's judgment of each in the final read:

1. The note "Research summary" under the "In short" box. Reason for the edit: The previous reader found that the earlier disclaimer ("Numerical examples are bounded research checks, not an external solver comparison or a completed molecular theory") was too broad: the table includes the HD+ comparison with published explicitly correlated Gaussian calculations. *Reviewer:* CORRECT. The new note matches the table and the linked HD<sup>+</sup> page: the table distinguishes “transport and surface examples” from the separate “Three-body HD<sup>+</sup>” ground-state benchmark, and the linked page supports only an energy-and-pair-moments comparison, not transport validation or a completed molecular theory.
2. Section 3 (What the current calculations establish), the table row "Three-body HD+". Reason for the edit: The previous reader found that "ECG" was not expanded. *Reviewer:* CORRECT. The linked HD<sup>+</sup> page states that a perimetric calculation is compared with a published explicitly correlated Gaussian calculation for the ground-state energy and for all three pairs’ first and second distance moments, which are six moments total.
3. Section 4 (The chemical target remains open), the paragraph on the next scientific target. Reason for the edit: The previous reader found that the earlier sentence ("Its population, energy, and action ledgers must keep their distinct densities and currents") referred to an action current that the page does not define. *Reviewer:* CORRECT. The new sentence is consistent with section 2, which defines balances in terms of densities, currents, and sources, and with the page’s repeated statement that the action does not choose regions; “regional action” evaluated from a stated Lagrangian representative matches the page’s terminology and avoids introducing an undefined action current.

Findings and dispositions:

- **Read 1: PASS.**
  1. ADVISORY. The one advisory item states that no number was added or changed, and proposes no change. *Disposition:* No action.

What the reviewer could not check in the final read (its own list, shortened): it cannot open links or run commands, and it checks numbers only against the data in the package.
- The numerical values in section 3 outside the HD<sup>+</sup> row, such as “<math><mi>r</mi><mo>=</mo><mn>3.9</mn></math>”, “<math><mn>5.1</mn><mo>×</mo><msup><mn>10</mn><mrow><mo>−</mo><mn>10</mn></mrow></msup></math>”, and “<math><mn>6.04</mn><mo>×</mo><msup><mn>10</mn><mrow><mo>−</mo><mn>10</mn...
- The note’s provenance claims about RFwB worktree files and build directories could not be checked because those files are explicitly “not bundled with this article.”
- External links and citations that require opening DOI, GitHub, NIST, arXiv, or other outside pages could not be checked because I cannot open links.
- Internal links to pages listed in linked/INDEX.txt but not in the package could not be checked if their target text is absent; in this review, all flagged-item-linked article pages needed for judgment were present.

The reviewer's own account of what it checked in the final read (reported as given; the author did not verify it):
- Mathematics: Checked the cap-to-cap balance-law wording against the glossary definition of the moving-boundary balance law and the page’s section 2 formulas; checked consistency of the action wording against the glossary, standards, postulates, and the linked Dirac-surface page.
- Numbers: Checked the flagged HD<sup>+</sup> row against the linked HD<sup>+</sup> benchmark: one ground-state energy and six first/second pair-distance moments are supported there; confirmed no number was added or changed in diff-since-reader.txt.
- Citations: Checked internal glossary anchors used by the page and flagged items, including "../glossary/#balance-law" and "../glossary/#selector", and checked that "../hdp-ground-state/" supports the flagged HD<sup>+</sup> claims.
- Writing rules: New sentences follow plain scientific prose, American English, avoid forbidden “wall,” do not say the action defines atoms, and fit the site terminology.
- Message fit: The edited text keeps the required message that the action and balance laws hold for every region, the selector postulate chooses atoms, and research proposals or partial checks remain marked as limited.

Run of the final read: Run 2026-12-11T23:26:32 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 21 s.

## Full review (2026-12-12): Wolfram AI gpt-5.4

- **Reader:** an AI reviewer (gpt-5.4 through Wolfram AI Access, `LLMSynthesize`, run on the maintainer's review server), a different model family from the author's; not a human. Round 1 is a full read of the page as committed. Rounds 2 and 3 are focused reads of the changes made after round 1.
- **Package of round 1:** the page as text, the research README, the free-Dirac check script and its output (`check.wls`, `check.json` and its repeat), the finite-nucleus benchmark notes, thirty-odd JSON outputs of the research worktree (one of them empty, a file of the worktree that the package builder copied; the page does not rest on it), the rules (writing, site, notation, proof status), the list of the 67 statements that may be called proved in Lean, and the register of postulates. **Package of rounds 2 and 3:** the page as text, the changes, the notes on round 1, and the files behind each number of section 3, all pinned by SHA-256 in this record on 2026-12-08 and equal to their pins except two: the enclosure script and log, the C17 oracle source and log, the H₂⁺ patch output and an excerpt of its driver, the grounded-cavity outputs at 13 and 26 radial panels and the Witt audit, the HD⁺ comparison, the LiHe outputs and notes, the README section of the H₂⁺ run, a table of the pinned hashes against the files, and a sampling check of the free Dirac example by the preparer.
- **Round 1** (page sha256 `0946567c61880b2bcb67a51a22a46c97e0c59f0402a79052f4b8e2417d693f80`; verdict CHANGES REQUIRED, 5 blocking and 1 minor finding). Re-derived and correct: the cap-to-cap transport identity, the normal speed of a graph, the stress-energy bookkeeping with x⁰ = ct, and the density measured by an observer. The five blocking findings say that the outputs behind the numbers of section 3 were not in the package. Dispositions:
  - Findings 1 to 4 (the enclosure claims 3.9, 4.4, 0.4 to 2.2 and 0.485; the C17 residual below 7e-16; the H₂⁺ patch residuals 5.1e-10 and 6.8e-10; the grounded-cavity residuals 6.04e-10 and 1.26e-8): **not applied**; the proposed replacements delete the numbers. The sources are in the pinned outputs and were supplied to the reader: `build/wall_enclosure.log`, `free_dirac_oracle.log`, `h2plus_dirac_tube_12.json` and `combined_relaxed_grounded_p26.json`. The empty file named in finding 3 is not a source of the page.
  - Finding 5 (the sentence that the research artifacts are not bundled): **applied in part**. The sentence stays true of the site. The paragraph now names, for each row of the table, its output file and the program that wrote it. No number changed.
  - Finding 6 (minor, slug "balances" against a singular): no change; the slug and heading agree.
- **Round 2** (first focused read; page sha256 `fe67a7a46a0b4a30575db9448660a3ba8cac885e70c7c78f95e2f19a307ec4dd`; verdict PASS, no finding). The package of this read lacked two files, the enclosure log and the C17 log, because the reader inlines only files with listed extensions and these end in `.log`; the reader said so, and judged 0.485 and 7e-16 from the notes. The read was therefore repeated.
- **Round 3** (second focused read; page sha256 `fe67a7a46a0b4a30575db9448660a3ba8cac885e70c7c78f95e2f19a307ec4dd`, the committed text; verdict PASS, no finding). Both logs were inlined (24 files). The reader quoted the speed bound 0.48499524... from the enclosure log and the residuals 6.66e-16 and 4.996e-16 from the C17 log; checked 5.1e-10 and 6.8e-10 and the sum of the terms of the residual, 6.04e-10 and 1.26e-8 and the finer order (26 panels against 13), R = 2 bohr, the six moments of the HD⁺ comparison, and every LiHe number against its file, with no disagreement; checked that the enclosure script does what the page says (exact rational endpoints, outward-rounded interval arithmetic, no floating-point values in the predicates); ruled that each rejection stands; and found the new paragraph and the changed tag acceptable. The edits of this review: the tag "Research summary · in review" now reads "Research summary", and the paragraph after the table lists the output files. No number changed.
- **Not checked by the reader:** the commands of the README and of the benchmark notes (they need execution); the claim that the files are in the research worktree beyond their names and pins; the sentence on the momentum balances on a moving population median, which has no number and whose output file is not in the package. **Independent recomputation:** the preparer re-sampled the free Dirac example from the physics of the state, without the research scripts (double precision, a sampling grid, not an enclosure): the selector is negative at r = 3.9 and positive at r = 4.4 on 3601 sampled times, ρ_rr is positive on a 101 × 181 grid of the box (smallest 2.957e-3), the root radius lies between 4.00416 and 4.29308, and the largest wall speed is 0.19948, all equal to the values of the C17 log. The molecular integrations (H₂⁺ patch, grounded cavity, LiHe patch) were compared with their outputs and the arithmetic of the residual was repeated; they were not recomputed independently of the research code.
- **For the maintainer:** (1) the head of this record lists, as required before a status change, an independent reproduction of the free-Dirac jets with a checked enclosure and an independent recomputation of the molecular integrations; the first is done here only as a sampling check, the second not at all, and the page itself states the models as bounded checks. (2) Two pinned files were edited after the pin of 2026-12-08: the driver `h2plus_dirac_time.c` and `README.md`; the output files that carry the numbers equal their pins. (3) The tag was changed by this review.
- **Confirmatory read c1** (page sha256 `fe67a7a46a0b4a30575db9448660a3ba8cac885e70c7c78f95e2f19a307ec4dd`; verdict PASS, no finding). The text of the earlier reads showed script, fraktur and double-struck letters as plain letters, so the reader repeated the check of the changes with the faces visible and answered whether any two objects share a letter or one object changes face, and whether the notation rule holds: no clash and no break. The text had not changed since round 3.
- **Status:** left in review. The text passes (round 3 and the confirmatory read) and every number of section 3 agrees with its pinned output, but (1) the independent recomputation that the head of this record lists (free-Dirac density jets with an independently checked enclosure; the molecular integrations and their quadrature errors) is still not done: the free-Dirac example has only a sampling check by the preparer, and the molecular integrations were compared with their outputs, not recomputed; (2) the sentence on momentum balances on a moving population median for HD+ has no source in the package. The page can pass when the maintainer accepts the comparison with the pinned outputs as the check, or when the recomputation is done.
