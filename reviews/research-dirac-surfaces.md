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

**Full review: Wolfram AI, in the section "Full review (2026-12-11)" below.** The maintainer approved it on 2026-12-11 in place of the earlier plan to wait for Gemini; Codex ran out of quota on 2026-12-11 and returns at 2026-12-18 22:23; where a Codex review was run before that, it is recorded in a section of this record. The verdict and the status recorded above this section refer to the page before this realignment. The status is left for the coordinator to set at merge.

Changes: The opening is a neutral question; it states that the first-order Dirac action has density zero on every solution, that the selector postulate chooses the atoms, and that the component-gradient condition restates a boundary property of the selector's basins and does not determine the atoms without the ascent-basin rule and the hypotheses of the determination theorem. The summary box, the naming paragraph, the Reading box and section 8 use the standard surface names (J0 surface (A), scalar-density surface (S), Gordon surface (C), large-component surface (B), Pauli surface (C'), modulus surface (M)); the Pauli surface is defined by its field, as in the coordinator's table, and the page states that for its stationary solutions, on the region of the standing assumption of section 1, the Gordon polarization field is that field times a positive weight, so the Gordon surface (C) is the Pauli surface (C') with the same basins (the coordinator confirmed this; the row of the Gordon surface in section 8 and the Reading box say so); the table of section 8 lists the J0 surface first and the case of no surface last. A paragraph at the end of section 2 states that the matter action is stationary under every variation of the surface (derived) and that the corresponding statement for the full Dirac–Maxwell action, no stationary closed surface where its field term does not vanish at some point, is argued here and not proved; the sentence says that the field term does not vanish identically. The heading of section 4 no longer says where "the density psi^dagger psi comes from"; the heading of section 5 is a statement. British spellings corrected (polarization, normalized, generalized, characterization, behavior, center); link texts of two cited works no longer begin with "QTAIM". Unchanged by the realignment as first made: every number, equation, table and citation, and the registered figure, whose aria-label still reads "polarisation". The footer still says that the page awaits independent review. The edits that the reviews recorded below led to followed this realignment and are listed there with their dispositions; the comparison with the page at 56981f8 in the first bullet below is made on the final page.

- **Author's self-checks (not a review):** the page parses as XML; the preview build reports 0 problems; a word diff against the page at 56981f8; a scan for British spellings and forbidden strings. Comparison with the page at 56981f8: numeric tokens removed: none; numeric tokens added:   {'0': 1, '1': 3, '2': 1}; <svg> spans: identical (1); <script> spans: identical (0); <style> spans: identical (0); <code> spans: identical (3); <math> spans: 266 -> 264; removed 7, added 5; XML parse: ok; forbidden strings: none.
- **sha256 of the realigned page:** `3a1c9caf193545ebf186c4f4fe7df29ac36d7664b90bd51676e83eae793ec35c`.
- **Review package (page, diff, sources, prompt, runner), ready to run; session scratch, not durable:** `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/package/research-dirac-surfaces/`.
- **For site.json (the coordinator owns it):** Card: "No: the first-order Dirac action takes the value zero on every region. One ordering of a least-squares action, the component-gradient ordering, has ∇J⁰ · n = 0 as its stationarity condition under arbitrary real-amplitude traces in the stated model; the ordering is a choice, and the condition is a boundary property of the selector's basins, not a derivation of the atoms." Title unchanged.
- **Generator:** The earlier record says that the page is reproduced byte for byte by the research-code generator (rfwb, tools/research/dirac_second/page.py). The page now differs from that output; the next regeneration would undo these edits unless they are made there too.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

**Rounds: 3. Final verdict: PASS.** Round 3 reported no blocking finding. The page changed after this round, by the edits that followed the second read and the Codex review below; the final page has sha256 `3a1c9caf193545ebf186c4f4fe7df29ac36d7664b90bd51676e83eae793ec35c`. The status is left for the coordinator to set at merge.

The final round read the page with sha256 `fa442797c6c18a37307f844ece3d1618bb1335cc6f06d0b5aadb7092d00aac5d`: its text with the large SVG blocks replaced by markers (as `new-page.html`, sha256 `a8b3bd7541cb48005e97abbac8fb096ed106b4606fd49b4f56bfc3701a49f17e`), the word diff against the page at 56981f8, the site rules, the glossary, the register of postulates, the determination theorem, the standards table, the page's earlier review record and the text of the pages it links to. The review outputs are in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai-out/`. The final round used prompt version 2 (the first prompt plus item 7: what the package lacks is a limit of the review, listed under what could not be checked, and not a finding against the page; the linked pages are given with their MathML flattened to text). Round 1 was the trial run of the coordinator, round 2 ran under the first prompt and had one blocking finding (a misreading of two commit names), and round 3 ran under version 2 on the unchanged page. The pass of round 3 is weaker evidence than a pass under the first prompt would have been.

Findings and dispositions:

- **Round 1: PASS.** This was the trial run of the coordinator on 2026-12-11T19:23:09, with the coordinator's own package and prompt, on the whole page with sha256 `26460ea7fb38a27f89227c75c4ed3cbcbda482aeb1c0c34f39fcaacb7f2eb1ad` (the page as committed after the statement that the Gordon surface is the Pauli surface); its output is in `build/review-packages/wlai/trial/research-dirac-surfaces.md`. The page changed after it (finding 3 below).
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

**Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items.** The maintainer decided on 2026-12-11 that no review waits for Gemini or Codex; this read replaces the recheck that the record had set for after 2026-12-12 20:48 CST. The read had the full scope of the original review and the original prompt (version 1, without the item that lists what the package lacks under "not checked"), with a block of flagged items that the reviewer was asked to judge first.

**Reads: 2. Final verdict: PASS.** The page changed after this read, by the edits that followed the Codex review below; the final page has sha256 `3a1c9caf193545ebf186c4f4fe7df29ac36d7664b90bd51676e83eae793ec35c`. The status is left for the coordinator to set at merge.

The final read had the page with sha256 `7c0bdbe505590c4fb63dbeeddceb8e1bcffbc86468527a64fe10838446d4986f` (as `new-page.html`, with the large SVG blocks replaced by markers, sha256 `ee37d506e90f0736041d11ae3787774482bfa29ab2f1d8291b5f62a9a9f2385a`) and the same package as the full review (the linked pages with their MathML as plain text). The output is in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai-out/`.

The flagged items were:
1. The statement that the Gordon surface (C) is the Pauli surface (C') with the same basins, for the stationary solutions of the page. The page says that, on the region of the standing assumption of section 1, the identity of section 1 gives the Gordon polarization field as the vector of the Pauli surface (one half of the gradient of |phi|^2 plus the spin term built on phi) times the positive weight M, and that a positive factor changes the speed along the flow lines and not the lines. It repeats the statement in section 5, in the row of the table of section 8 and in the Reading box. Check the algebra of the identity of section 1, the stated domain, and whether the conclusion (same zero-flux surface, same basins) follows and is stated with its limits.
2. The paragraph at the end of section 2. With the fields held at a solution and only the surface varied, the first variation of the regional action is the surface integral of the density times the normal displacement, and the density is zero; so the matter action is stationary under every variation of the surface, the J0 surface included, and selects none (tag: derived). The Maxwell field term of the full Dirac-Maxwell action does not vanish identically; a closed surface at some point of which it does not vanish is not stationary under such a variation; the page says this is argued only (tags: expected, not shown). Check the derivation, and whether the statement about the full action stays within the glossary and the register (no general impossibility theorem is claimed).
3. The first bullet of the summary: "for a stationary solution and the symmetric first-order density of section 1, its first-order real-amplitude row vanishes identically". For the symmetric first-order density the two terms of the amplitude row cancel, as the Noether page of the same series now states. Say whether the qualifier "for a stationary solution" is needed for the vanishing of the row, or only for the statement about the value of the action on a region.

The reviewer's judgment of the flagged items, in its words (shortened):
> 1. CORRECT — The algebra in section 1 (pointwise elimination) displays 𝐏 = M(½ ∂|φ|^2 + s) and the page states the domain restriction (E + 2 c^2 − V > 0) under which M > 0; a positive scalar multiple leaves zeros of the normal component unchanged, so the conclusion that the Gordon surface (C) equals the Pauli surface (C′) on that region and thus has the same basins follows and is stated with its limits.
> 2. CORRECT — The displayed first-variation formula in section 2 and the paragraph quoted follow: the first-order Dirac matter Lagrangian density is Re[ψ†(E − H)ψ], which vanishes pointwise on a solution, so the regional matter action does not change when the surface is moved; the page explicitly limits the non-matter claim about the Dirac–Maxwell action to an argument and does not assert a general impossibility theorem.
> 3. CORRECT — The qualifier "for a stationary solution" is needed: the identical vanishing of the first-order real-amplitude row is an on-shell statement (the density there is Re[ψ†(E − H)ψ] and vanishes when (E − H)ψ = 0); the page correctly keeps the on-shell qualifier for the vanishing result and uses it again when speaking of the value of the action on a region.

Findings and dispositions:

- **Read 1: PASS.** Flagged items 1 and 2 were judged CORRECT. Item 3 was judged CORRECT too, with the remark that the qualifier "for a stationary solution" is needed for the vanishing of the row. The author disagrees on that point: for the symmetric first-order density the two terms of the amplitude row cancel for any spinor, off shell (the row is (i/2) psibar gamma^mu (psi/2) + (psibar/2)(-(i/2) gamma^mu psi) = 0), and the qualifier is needed only for the second half of the sentence, the value of the action on a region. The sentence is true as written, because the qualifier only restricts it, and it is left unchanged; the question is left open for the maintainer.
  1. ADVISORY. Repeat in the conclusion sentence "so the Gordon surface (C) is the Pauli surface (C')" the hypothesis of the standing assumption and M > 0. *Disposition:* Rejected. The sentence before it in the same paragraph states the region of the standing assumption and the positive weight M; repeating them adds nothing.
  2. ADVISORY. After "argued here only, not proved" say that no general impossibility theorem for the full Dirac-Maxwell action is claimed. *Disposition:* Applied, in the words of the glossary: "; no general impossibility theorem for the full Dirac-Maxwell action is claimed".
- **Read 2: PASS.** The read was repeated once because the page had changed (the sentence on the full Dirac-Maxwell case). All three flagged items were judged CORRECT again, with the same remark on the qualifier of item 3, now argued from the density Re[psi^dagger (E - H) psi], which vanishes on a solution. The earlier record of the Noether page, which the Noether package contains, says that the amplitude row of the symmetrized first-order Dirac density vanishes identically, for any spinor, because (i/2) psibar gamma^mu (eps psi) - (i/2)(eps psibar) gamma^mu psi = 0; the author therefore keeps his reading and leaves the sentence unchanged, since the qualifier only restricts it.
  1. ADVISORY. Write the formula of the weight M and the standing assumption E + 2c^2 - V > 0 into the sentence that gives the Gordon field as the Pauli vector times the positive weight M. *Disposition:* Rejected. The sentence points to the identity of section 1, where M is defined; repeating the formula adds nothing and could differ from the definition in section 1 by a typing error.
  2. ADVISORY. Reorder the first bullet of the summary so that "vanishes identically" is tied to "on a stationary solution". *Disposition:* Rejected. The sentence is correct as the reviewer says, and the proposed order states the opposite of the author's reading of the algebra (see the note above).

What the reviewer could not check (its own list, shortened): it cannot open links or run commands, and it checks numbers only against the data in the package.
- All numerical entries in the many tables (sphere radii, second-variation numbers, numbers in the H₂⁺ tables, closed-shell values, the c → ∞ rows, the many decimal eigenvalues and small tolerances) could not be independently recomputed or cross-checked here because they require running the researc...
- The Lean-checked notes referred to ("this project’s polymomentum mapping note") are mentioned but the Lean or polymomentum files that implement those checks beyond SelectorDetermination.lean are not present for review here;
- External full texts cited only by abstract or DOI (Zapata-Escobar and Maldonado full texts; Dolbeault–Esteban–Séré full text) were not available here to confirm the page's secondary citations; the page marks them as expected/not read where appropriate.
- Any rendered figures that were originally SVGs have been masked; I could not render or inspect the full SVG images.

Run of the final read: Run 2026-12-11T22:03:05 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 76 s.

## Full review (2026-12-11): Codex gpt-6-astra ultra

**Rounds: 3. Final verdict: CHANGES REQUIRED.** The page changed after the last round, by the edits made in response to its findings; the final page has sha256 `3a1c9caf193545ebf186c4f4fe7df29ac36d7664b90bd51676e83eae793ec35c`. The edits made in response to round 3 were not read again by Codex. The one finding that was not applied (the second) concerns the placeholder element of the source page; the registered figure replaces it when the site is built. The status is left for the coordinator to set at merge.

The coordinator reported on 2026-12-11 that the Codex quota was exhausted (runs end with exit code 75; it returns at 2026-12-18 22:23), so the round that would have followed the third was not attempted. The edits made after round 3 were read by the Wolfram AI instead (model gpt-5.4); that read is the last section of this record.

The maintainer decided on 2026-12-11 that every page whose mathematics changed gets a Codex review. Codex (model gpt-6-astra, reasoning effort ultra, read-only sandbox) read a snapshot of the full package of the page (the page and the page before the realignment, the word diff, the glossary, the register, the determination theorem, the standards, the linked pages and the assets, if any), with the original full-review prompt of the realignment (the prompt of the Gemini review) and a block that asks for an independent re-derivation of the mathematics, of the numbers against the data and of the citations. The outputs, the prompts and the snapshots are in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/codex-out/`.

- Round 1 read the page with sha256 `7c0bdbe505590c4fb63dbeeddceb8e1bcffbc86468527a64fe10838446d4986f` (finished 2026-12-11 22:35; prompt sha256 `f95f687b39defba6d1bfdc78bd25fca2400f01540d3e3a79be38960e4373420e`).
- Round 2 read the page with sha256 `23d0f9af78a4781853328b061cac3ade6f268890b9b6abd126ba1451384728a8` (finished 2026-12-11 22:51; prompt sha256 `ff7645d46be14e8a49f0308d9334657d503e0bb6094de3ed5c6c33a8153839e7`).
- Round 3 read the page with sha256 `d72b65704edf4335ded687041313803e4d8145e9c8fee7a5b7e360f51ed59cf4` (finished 2026-12-11 23:04; prompt sha256 `dc7833609dd00e3997e6a0d6898d1953a7d26916f0e12902164581e9b60a3a99`).

**Open question put to Codex (round 1):** Codex answered that reading (b) is right: for the symmetric first-order density the boundary row of a real amplitude rescaling, (i/2)(psibar gamma^mu delta psi - delta psibar gamma^mu psi) with delta psi = eps psi and delta psibar = eps psibar, cancels for any spinor, without either field equation; the stationary solution is needed only for the density, and so for the regional action, to be zero. It added that the density of the symmetric form satisfies L[f psi] = f^2 L[psi] for any real function f, so on a stationary solution every rescaling, also on moving regions, keeps the density and the regional action at zero. For the non-symmetrized density psibar (i gamma.d - m) psi the row is i eps J^mu and does not vanish, and L[f psi] = f^2 L[psi] + i f (d_mu f) J^mu. The sentence of the page was true as written but its qualifier mixed two facts. The author applied the replacement.

Findings and dispositions:

- **Round 1: CHANGES REQUIRED.** Round 1 carried the open question on the amplitude row.
  1. BLOCKING. The condition "restates the selector as a variational condition and does not derive it" identifies a necessary boundary property with the full selector (two sentences). *Disposition:* Applied. Both sentences now say that the condition restates a boundary property of the selector's basins, that it does not determine the atoms without the ascent-basin rule and the hypotheses of the determination theorem, and the first links the determination theorem.
  2. BLOCKING. The outer sphere of hydrogen 2p1/2 is introduced as the default atomic surface although it is a degenerate shell of density maxima, not a boundary between ascent basins. *Disposition:* Applied. The sentence now says that the first-order motion follows from the constraint of zero normal gradient, that the spherical examples test this local condition, and that the outer density-extremum sphere is a degenerate shell of maxima and not a boundary separating ascent basins.
  3. BLOCKING. The dilation identity needs a pure one-center Coulomb potential and a norm-preserving dilation of field and region. *Disposition:* Applied, in the words of the reviewer.
  4. BLOCKING. The scientific figure is absent from the supplied page: the inline SVG contains only the text "research-dirac-surfaces-pi". *Disposition:* Not applied. The inline SVG is a placeholder by design: the figure is registered under that name in site/figures/figures.json, and the build replaces the element by the registered figure by the hash of the whole element; changing the element would unregister it. The review package holds the source page, not the built one.
  5. ADVISORY. The heading "1. Four actions stationary on Dirac solutions" overstates: regional actions keep boundary variations. *Disposition:* Applied: "1. Four action densities evaluated on Dirac solutions".
  6. ADVISORY. The spectral explanation of the indefiniteness of the first-order action is imprecise. *Disposition:* Applied: it has both signs for compactly supported trial spinors of sufficiently large wave number, which establishes indefiniteness for unrestricted four-component interior variations.
  7. ADVISORY. The phase condition constrains the normal current, not the whole current. *Disposition:* Applied: "zero normal current".
  8. ADVISORY. The modulus |J| should be named as the Minkowski modulus of the number four-current. *Disposition:* Applied.
  9. ADVISORY. The table of section 7 keeps the labels "P surface" and "Gamma_e surface" (four rows each). *Disposition:* Applied: "Gordon surface" and "J0 surface". Four new "0" tokens in the guard are the superscript of the J0 labels.
  10. ADVISORY. One body-text "QTAIM" (in the paraphrase of an abstract). *Disposition:* Applied: "recovers Bader's atoms in the nonrelativistic limit".
  11. ADVISORY. The spelling "towards". *Disposition:* Applied. The "polarisation" in the registered figure is left, with the figure.
- **Round 2: CHANGES REQUIRED.**
  1. BLOCKING. An indefinite second variation is called an unrestricted saddle (the "first-order" cell of the table of section 8 and the cell of the "no surface" row). *Disposition:* Applied, in the words of the reviewer: a saddle under compactly supported interior changes, not stationary under arbitrary boundary changes; unrestricted stationarity requires a zero boundary spinor.
  2. BLOCKING. The literature summary says that no amplitude variation selects a surface; the beta-weighted amplitude variation does. *Disposition:* Applied: "no unweighted real-amplitude variation".
  3. ADVISORY. The spin-cancellation sentence is ambiguous for a singly occupied complex orbital. *Disposition:* Applied.
  4. ADVISORY. The nonrelativistic-limit qualifications are insufficient (positive energy alone; nondegenerate critical points alone). *Disposition:* Applied to both statements; they stay marked as expected.
  5. ADVISORY. The surface definitions of the naming paragraph do not follow the order of the standards (J0, scalar-density, large-component, Gordon, Pauli). *Disposition:* Applied.
  6. ADVISORY. A property of a vector field (being a gradient or a multiple of one) is attributed to a surface. *Disposition:* Applied: "the Pauli field is not a multiple of a gradient either".
  7. ADVISORY. The accessible description of the registered figure says "polarisation surface through its axial saddle"; the saddle belongs to P over rho squared. *Disposition:* Not applied: the text is inside a registered figure.
- **Round 3: CHANGES REQUIRED.**
  1. BLOCKING. The regions of the pi state are called atoms ("the 0.09 electron that changes atoms") without a basin definition: the density is axisymmetric and vanishes on the axis, so its maxima are rings; the basin of one point of a ring is a meridian half-plane of zero volume, and grouping a ring into one region is a convention that the determination theorem does not supply. *Disposition:* Applied, in the words of the reviewer, with one change by the author: the 0.09 electron is the population difference between the lower regions bounded by the two surfaces; the density's off-axis maxima are rotationally degenerate; treating each attracting ring as one atom needs a convention beyond the selector postulate, and the determination theorem does not establish that grouping. The reviewer's replacement left out the clause "It is not a relativistic correction: it is the spin-orbit alignment of this one-electron state, present at c = infinity", which the page had before and which the reviewer did not criticize; the author kept the clause, in place of the reviewer's "and it persists at c = infinity for this state" (see the last section of this record).
  2. BLOCKING. The source page shows no plotted surfaces: its inline SVG holds only the placeholder text "research-dirac-surfaces-pi", and the accessible description says "polarisation" and puts the axial saddle on the field itself instead of on the divided field. *Disposition:* Not applied, as in round 1: the element is a placeholder by design. The figure is registered in site/figures/figures.json and the build replaces the element by the registered figure by the hash of the whole element; the review package holds the source page, not the built one. The description and its spelling belong to the registered figure.
  3. ADVISORY. The scaling statement names bond-point positions where the tabulated shifts relative to the density bond point are meant, and the finite-speed values support only approximate asymptotic scaling. *Disposition:* Applied, in the words of the reviewer: the shift of the Gordon bond point and both population differences are consistent with leading c^-2 behavior, the shift of the large-component bond point with c^-4 (computed), and at c = infinity the tabulated shifts and population differences are consistent with zero. The author checked the rows at c = 10, 30 and 137.035999 of the table: the ratios of the shifts and of the population differences between the rows follow these powers to within about three percent.
  4. ADVISORY. The sentence "This page has no Maxwell field" confuses the absence of the Maxwell field action with the absence of an electromagnetic field: the calculations include an external scalar potential and discuss applied electric fields. *Disposition:* Applied: "The calculations here include an external scalar potential but omit the Maxwell field action; the full-action case is argued here only, not proved".

What the reviewer could not check in the last round (its own list, shortened):
- Section 2: Both numerical tables and the stated 1.2\times10^{-11} check bound. The ball geometries, superposition coefficients, complete variation families and normalization conventions needed to reproduce them are absent.
- Section 3: The 1.1\times10^{-11} agreement bound; the underlying quadrature results and test inputs are absent.
- Section 6: All molecular positions, shifts, population differences and convergence/error bounds, including 5\times10^{-12} and 3.8\times10^{-8}. No solver, wavefunctions or result files were supplied. The field profile, computational domain, boundary conditions, population closure and regional Lagrangians are also unavailable.
- Section 7: Absolute first- and second-variation magnitudes and the claimed direct integrations. I independently reproduced all eight second-variation/first-variation ratios at the displayed precision.
- Section 8: The value 0.287 and the particular three-plane-wave calculation. The evaluation point, superposition coefficients and plane-wave inputs are absent.
- Section 12: The five check totals, software-version provenance and commit-to-result correspondence. No scripts, logs, repository history or assets/ directory were supplied.
- External link resolution, primary literature, abstracts and bibliographic details could not be independently verified offline. The linked site pages provide secondary support, not primary-source validation.
- The internal polymomentum mapping note and its Lean checks are absent. The supplied determination theorem was inspected, but its imported dependencies and build environment were not supplied.

What the reviewer reports as checked in the last round (reported as given; the author did not verify it):
- Mathematics: Independently re-derived the boundary variations, small-component elimination, Gordon identities, least-squares orderings, squared-Dirac pairing, moving-surface formulas and stated hydrogenic limits; the π-state atom interpretation requires correction.
- Numbers: All 127 numeric table cells and all 96 distinct decimal strings are unchanged from the old page; independently reproduced every numerical output in the section 5 tables and the section 7 variation ratios.
- Citations: Every internal target and both glossary anchors exist; the supplied linked texts support the referenced topics, subject to the primary-source limitations above.
- Writing rules: Neutral opening, body terminology and prohibited-text checks pass; the HTML fragment is XML-well-formed when wrapped in a root element; the figure and wording defects are identified above.
- Message fit: The action/selector distinction, necessary-only boundary condition and full-action qualification are appropriately stated; the π-state population interpretation exceeds the stated selector definition.

## Read of the changes since the last Codex round (2026-12-11): Wolfram AI, gpt-5.4 through Wolfram AI Access (LLMSynthesize)

**Reads: 1. Final verdict: PASS.** The final read had the page with sha256 `3a1c9caf193545ebf186c4f4fe7df29ac36d7664b90bd51676e83eae793ec35c` (the final page). The status is left for the coordinator to set at merge.

This verdict covers the edits made since round 3 and the rest of the page as the reader saw it. The reader was told not to raise again the findings of Codex that were left unapplied, and it did not. Codex's last verdict on this page was CHANGES REQUIRED; its blocking finding on the placeholder element of the source page was not applied (the registered figure replaces the element when the site is built) and stands as recorded in the section above.

The Codex round that would have followed round 3 could not run: the coordinator reported on 2026-12-11 that the quota of Codex was exhausted (runs end with exit code 75; it returns at 2026-12-18 22:23); the author did not attempt a further Codex round. The maintainer's rule is that no review waits, and the coordinator directed that every Codex review still owed go to the Wolfram AI review server, focused on what changed since the last reader. This is that read. Codex reviews that had finished stand as recorded in the section above.

The package held the page as it was then (large SVG blocks replaced by markers), the word diff of the page as Codex read it in round 3 against that page, the site rules, the glossary, the register of postulates, the determination theorem, the standards table and the text of the pages that this page links to. It held no earlier record, no AGENTS.md, no file that names the maintainer, no e-mail address and no path under a home directory (a scan for the maintainer's name and user name, for e-mail addresses and for home and scratch paths found none; the page and the linked pages name the authors whom they cite, as a scientific text must). The prompt asked for a focused read: the flagged items below (the edits since round 3, each with the finding that led to it) first and in depth, then the rest of the page. The model was gpt-5.4 for every read (the first choice; no fallback was needed). The outputs and the packages are in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai-out/` and `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai3/research-dirac-surfaces/`.

- Read 1 had the page with sha256 `3a1c9caf193545ebf186c4f4fe7df29ac36d7664b90bd51676e83eae793ec35c` (finished 2026-12-11 23:26; model gpt-5.4; prompt sha256 `31ee636a2b88492bb38f37aab14237243ffa1da6bb2efa290a8ac52f4eda1d94`; the page file of the package, sha256 `cb12af6c9288ed4d0880de200493edf2564d8e2374c835b8a903351f02b24f67`).

Flagged items (the edits since round 3), with the reviewer's judgment of each in the final read:

1. Section 6, the sentences on the 0.09 electron after the table of the pi state (j_z = 3/2, R = 8, field 0.002, c = infinity). Reason for the edit: The previous reader found that the page called these regions atoms without a basin definition: the density is axisymmetric and vanishes on the axis, so its maxima are rings; gradient trajectories keep their azimuth, so the basin of one point of a ring lies in a meridian half-plane and has zero volume; grouping a ring into one region is a convention that the determination theorem does not supply. Its replacement for the sentence left out the clause "It is not a relativistic correction: it is the spin–orbit alignment of this one-electron state, present at c = ∞", which the page had before and which the reader did not criticize; the author kept that clause. *Reviewer:* CORRECT. The new selector sentence matches the register and the Lean theorem: E9 defines atoms as ascent basins of J0 labelled by maxima, and `j0_atom_determined`/`mem_iff_mem_basin` determine an open invariant region only when it contains one designated peak and no other peak in its closure.
2. Section 6, the paragraph after the first table (the finite-speed rows). Reason for the edit: The previous reader found that the earlier sentence named bond-point positions where the tabulated shifts relative to the density bond point are meant, and that the finite-speed values support only approximate asymptotic scaling. *Reviewer:* CORRECT. From the finite-speed rows, the Gordon shift and both population differences are numerically consistent with leading `c^-2`, while the `|φ|^2` bond-point shift is numerically consistent with leading `c^-4`; the `c = ∞` row is at the scale of tabulated numerical error and is consistent with zero.
3. Section 2, the last paragraph. Reason for the edit: The previous reader found that the earlier sentence "This page has no Maxwell field" confused the absence of the Maxwell field action with the absence of an electromagnetic field: the calculations include an external scalar potential and discuss applied electric fields. *Reviewer:* CORRECT. The page computes one-electron Dirac states in an external scalar potential and discusses applied static electric fields, but it does not compute a Maxwell field action term; the added sentence states that distinction accurately and stays within the site’s stated message that no general impossibility theorem for the full Dirac–Maxwell action is claimed.

Not changed, listed to the reviewer for information:
- The inline SVG of the source page holds only the placeholder text "research-dirac-surfaces-pi". The figure is registered under that name and replaces the element when the site is built; the package holds the source page. Its description (aria-label) and spelling belong to the registered figure.

Findings and dispositions:

- **Read 1: PASS.**
  No finding other than the judgment of the flagged items.

What the reviewer could not check in the final read (its own list, shortened): it cannot open links or run commands, and it checks numbers only against the data in the package.
- External links in section 11 and on linked pages (DOI, arXiv, publisher, NIST, repository links) could not be opened in this review environment.
- The “internal polymomentum mapping note” cited in sections 2 and 11 is not included in the package, so its specific derivations could not be checked from source text.
- The H₂⁺ numerical data are tabulated, but the underlying solver outputs and study files are not included, so the numbers could only be checked for internal consistency, not recomputed from raw data.
- The registered SVG figure content itself is not included beyond placeholder/description text; only the caption and the package note about registration could be checked.
- Full link coverage beyond the provided linked pages could not be checked for pages listed as generated section indexes in `linked/INDEX.txt`.

The reviewer's own account of what it checked in the final read (reported as given; the author did not verify it):
- Mathematics: checked the flagged logical claims against `POSTULATES.md`, `SelectorDetermination.lean`, and the page’s own derivations; the selector/determination wording is consistent with the stated hypotheses and conclusions.
- Numbers: checked that no numbers were added or changed in `diff-since-reader.txt`; checked the section 6 scaling claims from the table values, including `c^-2`, `c^-4`, and the `c = ∞` consistency-with-zero statement.
- Citations: checked internal glossary anchors `#selector` and `#determination`; checked the linked pages in the package as far as provided, and found no contradiction with the flagged changed text.
- Writing rules: the new sentences follow the site’s prose and terminology rules and do not introduce forbidden framing or claims.
- Message fit: the edits fit the site message that the action does not determine atoms, the selector postulate does, and no general impossibility theorem for the full Dirac–Maxwell action is claimed.

Run of the final read: Run 2026-12-11T23:26:32 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 21 s.

**Maintainer, 2026-12-11:** accepted the wording on ring-shaped maxima ("treating each attracting ring as one atom
requires a convention beyond the stated selector postulate"). The ring case stays open; the selector postulate labels
atoms by maxima, and the determination theorem assumes isolated critical points.

## Cross-page sweep (2026-12-12), item 4: the Pauli-Gordon relation holds for one energy and a local potential

- **The rule, as the heavy-hydride and one-electron pages state it:** for one spinor of one energy E, or a superposition of spinors of that energy, in a local scalar potential V, the lower Dirac equation gives P = M(½∇|φ|² + s[φ]) with M = c²/(E + 2c² − V), taken where E + 2c² − V > 0; a positive factor changes the speed along the flow and not its paths, so the Pauli and Gordon surfaces coincide. For the occupied spinors of a determinant the energies E_n differ in general, so the weights M(E_n, V) differ and the summed polarization need not be parallel to the summed Pauli flow. In a Dirac-Fock determinant the lower equation of spinor n is D_nχ_n = −icσ·∇φ_n − (Kψ_n)_S, with D_n = E_n + 2c² − V (V includes the direct Coulomb potential) and K the exchange operator, so P_n = M_n(½∇|φ_n|² + s[φ_n]) + (c/D_n) Im[φ_n†σ(Kψ_n)_S]. The author re-derived this on 2026-12-12: χ_n = D_n⁻¹[−icσ·∇φ_n − (Kψ_n)_S] gives P_n = −c Im(φ_n†σχ_n) = (c²/D_n) Re[φ_n†σ_kσ_j∂_jφ_n] + (c/D_n) Im[φ_n†σ_k(Kψ_n)_S], and σ_kσ_j = δ_kj + iε_kjl σ_l gives the first term as M_n(½∂_k|φ_n|² + s_k). The heavy-hydride record states the same term (its round of the weighted relation, finding 1), re-derived there by its reader. The bilinear P itself has no exchange term in the occupied sum, because Σ_n ψ_n†α_i(Kψ_n) is real (heavy-hydride page); the sentences below do not say otherwise.
- **Changed in `research-dirac-surfaces` (seven places):** section 1 says that a solution is one spinor with Hψ = Eψ, or a superposition of spinors of the one energy E, in the local scalar potential V (this settles what "the stationary solutions of this page" means: every state computed in sections 5 to 7 is one spinor or a set of spinors of one energy: the hydrogenic states, the degenerate 2s1/2 + 2p1/2 superposition, the three free plane waves of one energy, a closed subshell of fixed κ, and the one-electron H₂⁺ states of the solver); the paragraph on the names of the surfaces states the hypothesis and adds that the Gordon field is not a positive multiple of the Pauli field for the occupied spinors of a determinant (section 3); section 3 has a new paragraph after the table on the exchange term, with the lower equation and the corrected P_n displayed (derived), and the statement that the eliminated action then has no unique local weight; the parenthesis on several orbital energies in section 5 adds the exchange term; the row of the table of section 8 reads "the same as the Pauli surface (C′) for one spinor of one energy"; the reading in section 8 says "for these states of one energy" before the sentence on the Pauli field being a positive multiple. No number changed.
- **Changed in `research-dirac-transport` (three places):** the summary item 3 and the sentence in section 3 that gives the gauge-covariant polarization as M(½∇|φ|² + s_π[φ]) now say that ψ is one stationary spinor, of energy E.
- **Read and unchanged:** `research-heavy-hydride-surfaces` and `research-oneelec-surfaces` (corrected by their owners on 2026-12-11; the latter's two mentions of the multi-orbital weights already name the exchange); `selector` and the glossary (no statement of the relation).
- **Review:** these edits are read by a focused pass (a section below, when it exists). The status in `site.json` is not changed.

## Cross-page sweep (2026-12-12), item 10: American spelling and the terms for the interatomic surface

- **Scan and items left as they are:** see the entry of the same date in the record of `commentary-anderson-ayers-divergence`.
- **Changed here:** the aria-label of the pinned figure of section 6 read "polarisation" and now reads "polarization" ("the polarization surface through its axial saddle"). The manifest entry (the hash of the edited SVG element, the original aria text and the label) and the aria-label of the committed replacement SVG changed with it; the TeX source and its hash are unchanged. The visible text of the page is unchanged.
- **Review:** these edits are read by a focused pass (a section below, when it exists). The status in `site.json` is not changed.
