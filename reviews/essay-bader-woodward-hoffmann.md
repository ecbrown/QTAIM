# Independent Review: `essay-bader-woodward-hoffmann` ("Did Richard Bader’s 1962 symmetry rule anticipate the Woodward–Hoffmann rules?")

- **Reviewer:** none yet. This record was prepared by the AI agent (Claude) that realigned the page; preparing it is not a review.
- **Status:** in-review; full review pending: Gemini, after 2026-12-12 20:48 CST. Codex, the first choice, was unavailable: its usage limit ends 2026-12-16 22:35 CST.
- **Date prepared:** 2026-12-11
- **Page:** `site/articles/essay-bader-woodward-hoffmann.html`, sha256 `4cb38d74ed32c3dd243483fdcb95cd7f9003a8acc9579ca2ed304001e13335ed` (the bytes to be reviewed).
- **Starting version:** the snapshot page at commit `56981f8`, sha256 `e9077206cdbfff880ec96d1958f81f6647cf9aa65f984dd975b01826a5e0bf8c`.
- **Section:** the examples section ("Benchmarks and worked examples"; `site.json` section `climb`).

## What the realignment changed

- Section: the page moves to the examples section ("Benchmarks and worked examples"); eyebrow, footer and section links name it (`../ladder/`); the title suffix is AIM.
- Opening: the lede begins with a neutral question and then says how the page proceeds.
- Wording: atoms in molecules (AIM) for the method, QTAIM only for the library or Bader's theory by its published name; American English; names for postulates, theorems and requirements; no quotation marks; no surface or boundary called a wall.
- The answer-first lede ("In part. ...") is replaced by a neutral question; the 2.5-year lead moves to section 1 and the conclusion stays at the end of section 2.
- Section 1 gains a legend for the source tags ([read], [abstract], [record], [secondhand]); the public pointer to a build directory is replaced by "kept with the project's records".
- Headings 2 and 5 lose their rhetorical form ("Same rule, or a related one?", "smoke and mirrors").
- Section 7 is recast: the derivation and the computed case are at the level written ℒ_BO (nonrelativistic electrons, clamped nuclei); ℒ_chem is named as a research target; the selector field is ρ for nonrelativistic electrons and J⁰ in the rest frame of the nuclei in the relativistic case.
- Section 4 ends with the project's message: the calculation supplies ρ, the action supplies balance laws for every region and does not choose the regions, the selector postulate and the determination theorem fix the basins; no basins were computed.
- Inline figure text: "colour" corrected in the transition-density figure.

## Round 1 (Codex) and the findings applied

- **Reviewer:** Codex (model gpt-6-astra, reasoning effort ultra, web search on), 2026-12-11, on the page as first realigned (the reviewed bytes are given below).
- **Reviewed bytes:** sha256 `ceaf99795c30a7ec844c34f3f1f25a892996dbc268b8b3bd3e922da01a941a69`.
- **Verdict:** FAIL: 12 blocking and 8 minor findings. All numerical values and SVG data agreed with the supplied records; the blocking findings concerned interpretation. Applied in this version (a second Codex round did not run: the usage limit was reached):

- 1 (blocking). The dashed restricted Hartree–Fock curves are independently constrained results, not continuous fixed-occupation branches (the symmetry axes used to impose occupations change at the square). Applied.
- 2 (blocking). The transition-density figure shows one transition, not the density response: legends and a sentence now say so. Applied (SVG legends changed).
- 3 (blocking). "stays at least 2.13 eV above it" and "do not cross" refer to sampled geometries only. Applied.
- 4 (blocking). The month of Havinga and Schlatmann (1961) is not supported: "January 1961" becomes "1961" in the table and the timeline label. Applied.
- 5 (blocking). The first-order equation gives the energy derivative, not the force. Applied.
- 6 (blocking). Symmetry permits coupling but does not guarantee it; the easiest displacement needs complete curvatures in equally normalized coordinates (step 7 and the mixing figure). Applied.
- 7 (blocking). A transition density becomes an occupied-virtual product only for a single excitation in a common orthonormal orbital set. Applied.
- 8 (blocking). For degenerate pairs the script gives expectation values, not characters; the pair's sum is the character. Applied.
- 9 (blocking). The conical-intersection count needs states of one spin sector and independent gradients. Applied.
- 10 (blocking). Spin-orbit coupling couples states of different spin only where the total symmetry permits it. Applied.
- 11 (blocking). The five-condition count for Kramers pairs needs a time-reversal-invariant Hamiltonian with spin-orbit coupling and no further symmetry. Applied.
- 12 (blocking). The page omitted the action's balance laws and the determination theorem's role; section 4 now states them. Applied.
- 13 to 19 (minor). Assumptions and notation of the derivation; the frozen-density curvature need not be positive; "fields" for state data; finite-difference estimate of the curvature of the lowest singlet; Tanabe–Sugano and Orgel wording; Jahn–Teller scope; "can lower". Applied.
- 20 (minor). The file does not parse alone as XML because it is a fragment (title, meta and main side by side); the builder wraps it, as for every page. Not applied.

Not checked by that round: the section 7.3 account of Bader (1990) and the recollections of Bader's 2011 autobiography (the texts were not supplied; the [read] tags rest on the realigning agents' reading); full primary texts of several 1960 to 1979 papers (metadata and abstracts were verified); the FCI vectors and transition densities (PySCF was not available); the energies underlying the finite-difference curvature (not retained in h4.json); continuous state tracking along the cut.

## Numbers

No result is changed. The word "January" is removed; "1962", "1965" and the other dates are unchanged. Two numerals are added only as notation: "singlet 1" is repeated in a new sentence, and the subscript 0n labels the transition density. Notation (the superscript of J⁰, subscripts, section numbers) is not counted as a number.

## Open items

- The round-1 changes are not yet reviewed.
- The [read] tags on Bader (1990) section 7.3 and Bader's 2011 autobiography rest on a reading the reviewer cannot repeat unless the texts are supplied.
- The FCI numbers rest on PySCF 2.15.0 scripts and output kept outside the repository (`build/handoff/essay-bwh/`); the energies behind the curvature estimate are not in the saved output.

## Mechanical checks, on the committed bytes

- The page parses as XML inside the builder's `<article-source>` wrapper, and a preview build of the page reports no problem.
- 3 of 5 inline drawings differ from the snapshot's (labels, wording or spelling; the plotted data are unchanged).
- The numeric tokens of the visible text equal the snapshot's, except as listed under Numbers.
- No exclamation mark, backtick, `mathvariant="bold"`, comment, local path, quotation mark or `wall` in the page; American spelling checked by script.
- Space and join checks (a letter or punctuation mark touching an inline tag; punctuation running into the next word): no new join.

## Material prepared for the reviewer

The old page, the new page, their difference, the earlier records and outputs, the rules, the glossary, the prompt and the sources below, in one folder per page (kept by the realigning agent; the data are not in the repository).

- `build/handoff/essay-bwh/` (not tracked by Git): `h4.py`, `h4_ag.py`, `h4.json`, `page.py`.

## Not verified

Nothing in this record has been checked by an independent reviewer. The statements above about what was applied are the realigning agent's own, to be checked against the page and the diff.
