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

**Full review: Wolfram AI, in the section "Full review (2026-12-11)" below.** The maintainer approved it on 2026-12-11 in place of the earlier plan to wait for Gemini; Codex is unavailable until 2026-12-16. The verdict and the status recorded above this section refer to the page before this realignment. The status is left for the coordinator to set at merge.

Changes: The opening is a neutral question; it states that the first-order Dirac action has density zero on every solution, that the selector postulate chooses the atoms, and that the component-gradient condition restates the selector as a variational condition without deriving it. The summary box, the naming paragraph, the Reading box and section 8 use the standard surface names (J0 surface (A), scalar-density surface (S), Gordon surface (C), large-component surface (B), Pauli surface (C'), modulus surface (M)); the Pauli surface is defined by its field, as in the coordinator's table, and the page states that for its stationary solutions, on the region of the standing assumption of section 1, the Gordon polarization field is that field times a positive weight, so the Gordon surface (C) is the Pauli surface (C') with the same basins (the coordinator confirmed this; the row of the Gordon surface in section 8 and the Reading box say so); the table of section 8 lists the J0 surface first and the case of no surface last. A paragraph at the end of section 2 states that the matter action is stationary under every variation of the surface (derived) and that the corresponding statement for the full Dirac–Maxwell action, no stationary closed surface where its field term does not vanish at some point, is argued here and not proved; the sentence says that the field term does not vanish identically. The heading of section 4 no longer says where "the density psi^dagger psi comes from"; the heading of section 5 is a statement. British spellings corrected (polarization, normalized, generalized, characterization, behavior, center); link texts of two cited works no longer begin with "QTAIM". Unchanged: every number, equation, table and citation, and the registered figure, whose aria-label still reads "polarisation". The footer still says that the page awaits independent review.

- **Author's self-checks (not a review):** the page parses as XML; the preview build reports 0 problems; a word diff against the page at 56981f8; a scan for British spellings and forbidden strings. Comparison with the page at 56981f8: numeric tokens removed: none; numeric tokens added:   {'0': 1, '1': 3, '2': 2}; <svg> spans: identical (1); <script> spans: identical (0); <style> spans: identical (0); <code> spans: identical (3); <math> spans: 266 -> 270; removed 1, added 5; XML parse: ok; forbidden strings: none.
- **sha256 of the realigned page:** `fa442797c6c18a37307f844ece3d1618bb1335cc6f06d0b5aadb7092d00aac5d`.
- **Review package (page, diff, sources, prompt, runner), ready to run; session scratch, not durable:** `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/package/research-dirac-surfaces/`.
- **For site.json (the coordinator owns it):** Card: "No: the first-order Dirac action takes the value zero on every region. One ordering of a least-squares action, the component-gradient ordering, has ∇J⁰ · n = 0 as its stationarity condition under arbitrary real-amplitude traces in the stated model; the ordering is a choice, so this restates the selector postulate and does not derive it." Title unchanged.
- **Generator:** The earlier record says that the page is reproduced byte for byte by the research-code generator (rfwb, tools/research/dirac_second/page.py). The page now differs from that output; the next regeneration would undo these edits unless they are made there too.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

**Rounds: 3. Final verdict: PASS.** Round 3 reported no blocking finding. The status is left for the coordinator to set at merge.

The final round read the page with sha256 `fa442797c6c18a37307f844ece3d1618bb1335cc6f06d0b5aadb7092d00aac5d`: its text with the large SVG blocks replaced by markers (as `new-page.html`, sha256 `a8b3bd7541cb48005e97abbac8fb096ed106b4606fd49b4f56bfc3701a49f17e`), the word diff against the page at 56981f8, the site rules, the glossary, the register of postulates, the determination theorem, the standards table, the page's earlier review record and the text of the pages it links to. The review outputs are in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai-out/`. The final round used prompt version 2 (the first prompt plus item 7: what the package lacks is a limit of the review, listed under what could not be checked, and not a finding against the page; the linked pages are given with their MathML flattened to text). Round 1 was the trial run of the coordinator, round 2 ran under the first prompt and had one blocking finding (a misreading of two commit names), and round 3 ran under version 2 on the unchanged page. The pass of round 3 is weaker evidence than a pass under the first prompt would have been.

Findings and dispositions:

- **Round 1: PASS.** This was the trial run of the coordinator on 2026-12-11T19:23:09, with the coordinator's own package and prompt, on the whole page with sha256 `26460ea7fb38a27f89227c75c4ed3cbcbda482aeb1c0c34f39fcaacb7f2eb1ad` (the page as committed after the statement that the Gordon surface is the Pauli surface); its output is in `/home/ecbrown/src/QTAIM/build/review-packages/wlai/trial/research-dirac-surfaces.md`. The page changed after it (finding 3 below).
  1. ADVISORY. Give a pointer to the archived outputs under assets/research/dirac_second/. *Disposition:* Rejected. The proposed text states that an archive exists at that path; no such archive is in the package or the repository. The page already names the research-code commit and the study path.
  2. ADVISORY. The polymomentum mapping note is cited but not linked; say where it is. *Disposition:* Rejected. The note is an internal research note, and a public page links to no private page; the review record is not served, so the page cannot point to it.
  3. ADVISORY. State the hypotheses of the first bullet (stationary solution, symmetric first-order density) where the claim is made. *Disposition:* Applied, in plain words: "for a stationary solution and the symmetric first-order density of section 1". The proposed "derived" tag was not added; the bullet carries no tags.
  4. ADVISORY. Follow each "expected, not shown" with the evidence the expectation rests on. *Disposition:* Rejected. The tag is defined on the page as "nothing shown"; the proposed parenthetical claims numerical support for general statements that section 5 supports only for the listed hydrogen cases.
  5. ADVISORY. Add the register code E9 after "selector postulate". *Disposition:* Rejected. The site rule is names, not codes; the glossary link in the opening carries the cross-reference.
- **Round 2: CHANGES REQUIRED.**
  1. BLOCKING. The page gives research code commit 15395ed, while the record gives 5b092c5 for the H2+ solver; the provenance is inconsistent. Replace 15395ed by 5b092c5. *Disposition:* Rejected. The two commits name two different things and the last paragraph of the page names both: "The H2+ interatomic surfaces are computed in C17 from the solver built from commit 5b092c5 of the research branch. Run with Wolfram 15.0.1, at most three threads; research code commit 15395ed, study tools/research/dirac_second." The first is the solver of section 6, the second the study code of the Wolfram runs. The replacement offered would give the Wolfram runs the wrong commit.
  2. ADVISORY. Point the printed outer-sphere radius 1.9998535527 bohr of hydrogen 2p1/2 to the provenance of section 12, or do not print it. *Disposition:* Rejected. The number is unchanged by the realignment and carries its source in the last paragraph; the raw outputs are not in the package, which is a limit of the review listed below. The replacement offered deletes a number.
  3. ADVISORY. Soften "0.287" for |curl P|/(Z|P|) at Z = 80 and the plane-wave statement, or point to data. *Disposition:* Rejected, for the same reasons. The earlier record already says that this number and the plane-wave statement were not rechecked by the independent review; the replacement offered deletes the number.
- **Round 3: PASS.**
  1. ADVISORY. Say that the polymomentum mapping note, cited as the place where the vanishing of the amplitude row is shown, is not included in the review package. *Disposition:* Rejected, as for the same pointer in the trial round (finding 2). The note is an internal research note, a public page links to no private page, and a statement about the review package does not belong on the page. The sentence is unchanged by the realignment; the missing note is listed below as a limit of the review.
  2. ADVISORY. Say that the check "on exact states to 1.2e-11 relative" was made by the research code and that the raw outputs are not in the review package. *Disposition:* Rejected. The number is unchanged by the realignment, the last paragraph of the page names the code and its commit, and the raw outputs are a limit of the review, listed below.
  3. ADVISORY. Add to "Run with Wolfram 15.0.1 ... research code commit 15395ed, study tools/research/dirac_second" that the outputs and the snapshot of the commit are not in the review package. *Disposition:* Rejected, for the same reason. The commit names are the provenance; the page does not claim that the outputs are served. The commit named here is the one of the study code, and the solver of section 6 has its own commit, named in the same paragraph (the round-2 finding that mixed them up did not recur).

What the reviewer could not check: it cannot open links or run commands, and it checks numbers only against the data in the package. Its own list for the final round:
- The project's polymomentum mapping note and any raw Lean/checked files that document the polymomentum mapping derivation (the page cites it repeatedly but the note is not included).
- Raw numerical outputs, quadrature logs, Wolfram Language notebooks and their run logs that underlie every numeric entry claimed as "checked" or "computed" (for example the per-state tolerances such as "1.2 × 10^−11" and "1.1 × 10^−11 relative").
- The C17 research solver outputs and run logs for every H₂⁺ number in section 6 (the C17 solver's committed results/*.json and the binary build outputs are not included).
- The detailed output files or archives named indirectly by record.md: the committed results/*.json files and the specific research run logs referenced in record.md (the record states checks passed by scripts but those scripts' outputs are not part of this package).
- The project's "polymomentum mapping note checks in Lean" other than SelectorDetermination.lean; the Lean file included (SelectorDetermination.lean) supports the determination theorem but not the polymomentum mapping note claims in the page.
- The "project’s internal polymomentum mapping note" and the "Polymomentum mapping note" that the text repeatedly cites as providing derivations and numeric checks.
- The raw Wolfram Language runs and notebooks that the page reports (the page names Wolfram 15.0.1 and Wolfram evaluations but does not include the notebooks or numeric logs).

The reviewer's own account of what it checked in the final round (reported as given; the author did not verify it):
- Mathematics: The principal analytic claims and displayed identities that are purely algebraic or well known (Gordon decomposition, first-order Dirac Lagrangian vanishing on shell, elimination of the small component by completing the square) are consistent with the included Lean file Select...
- Numbers: I could not re-run the computations; the package lacks the run outputs and solver commits for independent numeric verification (see NOT CHECKED).
- Citations and links: All internal anchors explicitly referenced on the page that I could check (for example ../glossary/#selector, ../qa-q021-boundary-laws/) exist in the supplied glossary-text.html and linked pages;
- Writing rules: The page follows the site's writing rules in the package: it opens with a neutral question; American English; uses "interatomic surface", "zero-flux surface" and "basin boundary" terminology; avoids forbidden words and "wall";
- Message fit: The page fits the site's mandated message: it treats the action as supplying balance laws but not choosing regions, states the selector postulate with J⁰ = ψ^† ψ in the nuclear rest frame, reports which actions and orderings give which surface conditions, and marks expectation...

Run of the final round: Run 2026-12-11T20:46:13 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 96 s.

**Gemini recheck: after 2026-12-12 20:48 CST.** The realignment added mathematics: the statement that the Gordon surface is the Pauli surface (the Gordon field is the Pauli field times a positive weight on the stationary solutions of the page), the paragraph on stationarity of the matter action under every variation of the surface, and the argued statement for the full Dirac–Maxwell action. One question for the recheck: the first bullet of the summary now reads "for a stationary solution and the symmetric first-order density of section 1" (a qualifier taken from a Wolfram AI trial); the amplitude row vanishes identically for the symmetric density, because its two terms cancel, as the Noether page now says, so the stationary-solution qualifier may belong only to the statement about the value of the action on a region.
