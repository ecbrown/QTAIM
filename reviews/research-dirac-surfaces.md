# Review record: "Does a Dirac action principle fix the zero-flux surface of an atom?" (research-dirac-surfaces)

Date: 5 December 2026. Page: site/articles/research-dirac-surfaces.html at the commit that carries this record; generator
rfwb tools/research/dirac_second/page.py (the page is reproduced byte for byte by it). Status set to passed on this record.

## Reviewers

- **Gemini** (model gemini-4-carbon-high, run through the Antigravity CLI in a read-only session, no shell): three
  independent review rounds of the page, each a full adversarial pass. Reports in reviews/research-dirac-walls-appendix/
  (gemini-round-1.md, gemini-round-2.md, gemini-round-3.md), unedited apart from link targets.
- **A Claude agent (Fable)** that did not write the page: adjudicated every claim of each Gemini round by its own
  derivation or a short numerical check, wrote the replacement text, and finally read the whole built page once more.
  Account: reviews/research-dirac-walls-appendix/adjudication-rounds-1-to-final.md (derivations, check script, strings).
- The page's author (Claude, main session) applied the strings and regenerated the page; the author is not a reviewer.

## What each round found

- **Round 1 (Gemini, FAIL).** Five claims of mathematics: the squared action on a held wall is a saddle when psibar psi
  changes sign (hydrogen 2p1/2); the sign statements need E + 2c^2 - V > 0; higher translation derivatives of L diverge
  at a point nucleus (converge absolutely only for n < 2 gamma); "small proportional to large" holds for the radial
  functions only; hydrogen 2p1/2 has a second, inner zero-flux sphere of Gamma_e. Adjudication: four confirmed, the fifth
  confirmed in substance but with the wrong radius in the review (exact root about 8.0e-5 bohr = 3/(2 c^2), not
  3/(2 sqrt(2) c^2)). Also: the printed variations are for unnormalised spinors (2p1/2 norm 5.33295293 at c = 137.036;
  16/3 is the limit c -> infinity); the page now states the norms and prints no renormalised numbers.
- **Round 2 (Gemini, FAIL).** All round-1 items found fixed; seven new points: the heading "same equations" is false (the
  four actions are stationary on Dirac solutions, two have further solutions); the layer coordinate must be the signed
  outward distance; P also vanishes on the axis in the pi state (the saddle is in P/rho^2); sigma^{0k} and psibar to be
  defined; the logarithm needs |f|; the held-wall row overbroad; unlabelled statements. Adjudication: five confirmed,
  two partly. Twelve strings applied.
- **Round 3 (Gemini, FAIL).** Three items not fully fixed and four new ones. Adjudication: the held-wall row and the
  wall-following case of the least-squares action confirmed as a real defect (it is never negative when the wall follows
  P of the trial spinor); the figure label, the unlabelled limit statement, the conventions of the moving-wall formula
  and the "literal wall term" wording confirmed; the claim that the logarithm domain includes the axis refuted (the
  identity holds on the axis by continuity). Eight strings applied.
- **Final read (Fable, SOUND).** Whole built page, section 8 cell by cell; three small corrections (the figure label
  compiled into the SVG, two printed bounds that were rounded below the values they bound), applied: the generator now
  rounds printed upper bounds up.

## Verdict

SOUND on mathematics and numbers, in the scope below. Gemini's third round still returned FAIL; its remaining items were
adjudicated as stated above and the confirmed ones are corrected. The maintainer's rule for this page (publish when the
adjudicator judges the page sound and the last review's remaining items are editorial) is met.

## Scope: what was checked

- Every displayed identity re-derived by two readers (Gemini and the adjudicator).
- All 96 distinct decimal numbers on the page matched by script against the committed results/*.json (82 directly at
  printed precision; the rest as differences recomputed from stored positions); the rerun of the five Wolfram studies and
  the C17 H2+ wall runs reproduces the committed files value for value (pass counts 36, 41, 31, 13, 29; 12 runs).
- Recomputed independently by the adjudicator in plain Python: the hydrogen 2p1/2 spheres at c = 137.036, the two first
  variations of section 7, the norms, the sign change of psibar psi, the inner sphere, the constancy of f/g, the
  translation divergence, the c^-2 and c^-4 scalings of section 6.
- The figure was rendered and read against the table and caption.

## Not checked, or resting only on the committed check outputs

Every H2+ number of section 6 (C17 solver); both tables of section 2 and the eight second variations of section 7 (only
the two first variations were reproduced); the closed-shell and 2s tables and the c = 1000 and 10000 rows of the 2p1/2
table; the number 0.287 and the plane-wave statement; the pass counts (read from the log and the JSON). The literature was
read as abstracts only, as the page says (Zapata-Escobar and Maldonado; Dolbeault, Esteban and Sere is marked expected;
the zeroth-order regular approximation comparison is marked expected, originals not read). Other site pages linked from
this one were not re-reviewed here. Dark-mode legibility of the figure was left as an editorial point. Whether the
spin-corrected wall partitions space is not established and the page says so.

## Realignment (2026-12-11)

**Full review pending: Gemini, after 2026-12-12 20:48 CST.** The maintainer chose Codex as the reviewer; Codex is unavailable until 2026-12-16, and the content and framing pages go to Gemini from Saturday night. No independent review has run on the realigned text, so the verdict and the status recorded above refer to the page before this realignment. The status is left for the coordinator to set at merge.

Changes: The opening is a neutral question; it states that the first-order Dirac action has density zero on every solution, that the selector postulate chooses the atoms, and that the component-gradient condition restates the selector as a variational condition without deriving it. The summary box, the naming paragraph, the Reading box and section 8 use the standard surface names (J0 surface (A), scalar-density surface (S), Gordon surface (C), large-component surface (B), Pauli surface (C'), modulus surface (M)); the Pauli surface is defined by its field, as in the coordinator's table, and the page states that for its stationary solutions, on the region of the standing assumption of section 1, the Gordon polarization field is that field times a positive weight, so the Gordon surface (C) is the Pauli surface (C') with the same basins (the coordinator confirmed this; the row of the Gordon surface in section 8 and the Reading box say so); the table of section 8 lists the J0 surface first and the case of no surface last. A paragraph at the end of section 2 states that the matter action is stationary under every variation of the surface (derived) and that the corresponding statement for the full Dirac–Maxwell action, no stationary closed surface where its field term does not vanish at some point, is argued here and not proved; the sentence says that the field term does not vanish identically. The heading of section 4 no longer says where "the density psi^dagger psi comes from"; the heading of section 5 is a statement. British spellings corrected (polarization, normalized, generalized, characterization, behavior, center); link texts of two cited works no longer begin with "QTAIM". Unchanged: every number, equation, table and citation, and the registered figure, whose aria-label still reads "polarisation". The footer still says that the page awaits independent review.

- **Author's self-checks (not a review):** the page parses as XML; the preview build reports 0 problems; a word diff against the page at 56981f8; a scan for British spellings and forbidden strings. Comparison with the page at 56981f8: numeric tokens removed: none; numeric tokens added:   {'0': 1, '2': 2, '1': 2}; <svg> spans: identical (1); <script> spans: identical (0); <style> spans: identical (0); <code> spans: identical (3); <math> spans: 266 -> 270; removed 1, added 5; XML parse: ok; forbidden strings: none.
- **sha256 of the realigned page:** `26460ea7fb38a27f89227c75c4ed3cbcbda482aeb1c0c34f39fcaacb7f2eb1ad`.
- **Review package (page, diff, sources, prompt, runner), ready to run; session scratch, not durable:** `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/package/research-dirac-surfaces/`.
- **For site.json (the coordinator owns it):** Card: "No: the first-order Dirac action takes the value zero on every region. One ordering of a least-squares action, the component-gradient ordering, has ∇J⁰ · n = 0 as its stationarity condition under arbitrary real-amplitude traces in the stated model; the ordering is a choice, so this restates the selector postulate and does not derive it." Title unchanged.
- **Generator:** The earlier record says that the page is reproduced byte for byte by the research-code generator (rfwb, tools/research/dirac_second/page.py). The page now differs from that output; the next regeneration would undo these edits unless they are made there too.
