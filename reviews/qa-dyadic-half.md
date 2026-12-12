# Independent review: `qa-dyadic-half` ("Where Does the Factor of One Half Come From When a Dyadic Becomes a Bivector?")

**Verdict: passed** (2026-12-04, after R1–R6). First round: changes required (section 1, kept as the record). Second round: applying the ten replacements of section 1 to `before-R.html` gives the current page exactly; the diff contains nothing else; the page parses as XML, has no `!` or backtick, and `page.py`, output redirected, reproduces it byte for byte. The table values are unchanged. `BUILD.txt` now records a build command (against the amalgamation); that command was not run in this review.

- **Page:** `site/articles/qa-dyadic-half.html`; generator `build/handoff/qa-half/page.py`; entry `build/handoff/entries/qa-dyadic-half.json` (`awaiting_review`).

## 1. Required replacements (in `page.py`, then rerun it in its own directory)

### R1. "bivector", "anticommutator" and 𝒢 are never defined

Old:
```
In the algebra we use three pairs of vectors, with lower and upper index. Products of vectors obey
```
New:
```
In the geometric algebra 𝒢 vectors can be multiplied, the product is associative, and the square of a vector is a number. The antisymmetric half (ab − ba)/2 of a product of two vectors, or a sum of such halves, is called a bivector; the anticommutator of a and b is ab + ba. We use three pairs of vectors, with lower and upper index. Their products obey
```

### R2. The unit vectors must also anticommute with one another

Old:
```
In the library the pairs are built from two kinds of unit vector, p with p² = +1 and m with m² = −1, as w = (p + m)/√2 for the lower index and (p − m)/√2 for the upper one; the first rule then follows from (p² − m²) = 2.
```
New:
```
In the library each pair is built from two unit vectors, p with p² = +1 and m with m² = −1, as w = (p + m)/√2 for the lower index and (p − m)/√2 for the upper one. The six unit vectors all anticommute with one another. The anticommutator of a matching pair is then p² − m² = 2, which is the first rule.
```

### R3. Section 5: the table also assumes the wedge

Old:
```
Suppose a matching pair anticommutes to 2κ and the commutator is written s(ab − ba). Repeating section 2 gives 2κsλ = 1.
```
New:
```
Keep the wedge as the antisymmetric half of the product, suppose a matching pair anticommutes to 2κ, and write the commutator as s(ab − ba). Repeating section 2 gives 2κsλ = 1.
```

### R4. "whatever λ is chosen" fails at λ = 0, and "diagonal matrices" is unclear

Old:
```
It is a pure number, 1/4 for λ = 1/2, and a number is never equal to B<sub>E</sub>, whatever λ is chosen. Likewise, for the first and second diagonal matrices, whose matrix product is zero, the product of the two bivectors is not zero: it is a product of four vectors.
```
New:
```
It is a pure number, 1/4 for λ = 1/2, and a number is never equal to B<sub>E</sub> for any λ other than zero. Likewise, take the two matrices with a single 1 in the first and in the second diagonal place. Their matrix product is zero, but the product of their bivectors is not: it is a product of four vectors.
```

### R5. P: `m` is already a unit vector, "each factor satisfies P² = P" is garbled, and the units are not shown to be nonzero

R5a. Old:
```
Let P be the product, over the three pairs, of w<sup>m</sup>w<sub>m</sub>/2. Each factor satisfies P² = P because (w<sup>m</sup>w<sub>m</sub>)² = 2w<sup>m</sup>w<sub>m</sub>, and the factors commute.
```
New:
```
Let P be the product, over the three pairs n, of the factors w<sup>n</sup>w<sub>n</sub>/2. Each factor equals its own square, because (w<sup>n</sup>w<sub>n</sub>)² = 2w<sup>n</sup>w<sub>n</sub>, and the factors commute, so P² = P.
```
R5b. Old:
```
These objects multiply exactly like matrix units. They are not bivectors,
```
New:
```
These objects multiply exactly like matrix units, the matrices with a single 1 and zeros elsewhere. None of them is zero: each factor of P is (1 + pm)/2 with the p and m of its pair, so the number part of P is 1/8, and w<sup>i</sup>e<sub>ij</sub>w<sub>j</sub> = 2P for every i and j. They are not bivectors,
```

### R6. Section 7 claims more was checked than `t.c` checks

`t.c` tests only the mixed rule of section 1, the action and recovery only for A, and not the upper-vector action, P, the matrix units or the blind spot. Only the first five rows are differences.

R6a. Old:
```
The identities were evaluated with the C routines of libqtaim 1.5.0 for two arbitrary 3 × 3 matrices, in double precision. Each entry is the largest absolute difference over all coefficients.
```
New:
```
Part of this was evaluated with the C routines of libqtaim 1.5.0, in double precision: the first rule of section 1, the commutator of section 3 for two arbitrary 3 × 3 matrices A and C, the action and recovery of sections 2 and 4 for A, and the two products of section 6. The first five rows are largest absolute differences; the last four are sizes of coefficients. The other two rules, the action on upper vectors, P, the matrix units and the blind spot were not part of this run.
```
R6b. Old:
```
<tr><td>rules of section 1</td>
```
New:
```
<tr><td>first rule of section 1</td>
```

R4b, the matching table rows of section 7. Old:
```
<tr><td>product for the two diagonal matrices: largest four-vector coefficient</td>
```
New:
```
<tr><td>product of the two bivectors of section 6: largest coefficient of a product of four unit vectors</td>
```
R4c. Old:
```
<tr><td>the same product: every other coefficient</td>
```
New:
```
<tr><td>the same product: largest of all other coefficients</td>
```

## 2. Re-derivation

By hand: the wedge as `w_i w^j − δ_ij`; both actions (`[B_M, w_k] = 2λΣM_ik w_i`, upper vectors minus the transpose); the pair commutator; `[B_A, B_C] = B_K` with the trace term vanishing; the recovery; `2κsλ = 1` and all four table rows; `x² = 2x` and `B_E² = λ²`; `(B E_11)(B E_22) = λ² p_1 m_1 p_2 m_2`; `P² = P`, `w^j P = 0 = P w_j`, the matrix-unit law and `e_ij = w_i P w^j / 2`; `Σe_ii ≠ 1` (it annihilates P, since `w^i P = 0`); the blind spot.

Independently in a small Clifford product written for this review (six generators, random A and C): all rules, both actions, commutator, recovery, `P² = P`, number part of P = 0.125, `w^j P`, `P w_j`, all 81 unit products, `w^i e_ij w_j = 2P`, no unit zero, `Σe_ii ≠ 1`, `[w_1 w_2, w_k] = 0` with `w_1 w_2 ≠ 0`: residuals at most 9e-16.

## 3. C check, conventions, house rules

- `t.c` compiled against `include/` and `src/qtaim_ga44_plugin.c` (version 1.5.0, `src` and `include` unmodified) with unresolved symbols of other modules ignored: output identical to `data.json`, and the page's table matches it. `t.c` was not relinked against the built library. The generator directory records no build command; add one.
- "This project" row: pairs anticommuting to 2 and `qtaim_mv44_commutator = AB − BA` match the C source; `B_M` and `[B_A, B_B] = B_[A,B]` match `CONVENTIONS.md` section 6, which does not itself state the anticommutator (the C comment does).
- Lean: the page cites no Lean statement as proved and says the machine-checked versions are unapproved. Correct.
- The unpatched generator, output redirected, reproduces the page byte for byte, and the file parses as XML; neutral opening question; no quotation, `!`, backtick or `mathvariant`; both footer links point to existing articles.
- Optional: wrap the two tables in `<div class="tablewrap">` as other pages do.

## Realignment (2026-12-11)

Realigned to the 1.11.0 message: the calculation supplies the fields; the action gives balance laws for every region and does not choose the regions; the selector determines the atoms (the selector postulate); the atomic properties, closure and L(Ω) among them, are reported as computed.

- **Page:** `site/articles/qa-dyadic-half.html`, sha256 `f343dee8768cca24c8e5a926799f4dbe2d293c2681b778ffd27e3b54e8f2edaa`. Before realignment, at dev-1.11.0 `56981f8`: `918e4a6eba399da40afddf59cc0a488a7200fff49339d411e559eaff6a14691f`.
- **Changed:** The lede's opening question (why a 3 × 3 matrix is carried into 𝒢chem with a factor of one half, and would another factor do) is now a statement; the opening question of the page (the heading) is unchanged. AIM for QTAIM in the title and footer. The closing sentence of section 7 says what exists in Lean (the module DyadicClifford; Lean checks the proofs; none of its statements is approved) in place of the sentence that machine-checked versions were being written.
- **Not changed:** Every equation, step, number and the table of numerical checks.
- **Author checks:** `python3 tools/build_site.py --preview` reports 0 problems; the source parses as XML. Against the base, the numeric tokens, the MathML blocks, and the `<svg>`, `<script>`, `<style>` and `<table>` blocks were compared: all MathML blocks and both tables are identical; the numeric tokens differ only by the section numbers 2, 3, 4 and 6 and the 2 of 'a field in which 2 is invertible' in the new closing sentence. No `wall`, exclamation mark, British spelling, rhetorical question other than the opening, or `QTAIM` for the method remains in the prose.
- **Independent review:** full review done by the Wolfram AI, see the entry below. A quick diff check by a fresh Claude Sonnet 5.5 agent (low effort, 2026-12-11) returned FAIL on one point: removing the lede's question counts as a change of the opening, so the page is treated as a framing change. No claim, number or equation changed.
- **Status:** `review.status` in `site.json` is not changed by this entry.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 1. **Final verdict:** PASS, no blocking finding (round 1). **sha256 of the page the final round read:** `b67f7346977cf0260270bc07bd95a4cd691993c52972f82308969096f418dfb0`.
- **Reviewer's inputs:** Final round (round 1): the prompt; the page as readable text and as HTML; the page before realignment as readable text and as HTML; the diff, raw and readable; the record before and after the Realignment entry; and 11 shared files: AGENTS.md, the glossary (readable text), the surface naming, the HANDOFF Part 11 notes, the Lean files POSTULATES.md, STANDARD.md, SelectorDetermination.lean, and the readable text of the pages bg-punctured-greens, conventions, iqa-model, research-lagrangian-ga44. The outputs of every round are kept with the review package.
- **Round 1** (page sha256 `b67f7346977cf0260270bc07bd95a4cd691993c52972f82308969096f418dfb0`): PASS.
  1. The first row of the table of section 7 (first rule of section 1) has no provenance pointer to the raw test output. Minor. **Disposition:** Rejected: the paragraph above the table states the provenance (the C routines of libqtaim 1.5.0 in double precision); the realignment changed no number; the data file named in the proposal does not exist.
  2. The commutator row of the table has no provenance pointer. Minor. **Disposition:** Rejected for the same reason.
  3. The rows of the table mix residuals and coefficient sizes without a type marker. Minor. **Disposition:** Rejected: the paragraph above the table says that the first five rows are largest absolute differences and the last four are sizes of coefficients.
- **Not checked by the reviewer:** The reviewer reads only the text inlined into its prompt. It cannot open links or run commands, so it did not run the Lean proofs, the C library or any script, and it did not open the cited publications; it checks numbers only against data in the package, and the package holds no wavefunction or run data. Citations were taken as the page states them. The numerical table of section 7 comes from libqtaim 1.5.0 runs whose output is not in the package; the reviewer re-derived the algebra and checked the table for internal consistency only.
- **Second read:** not required, because the realignment added or changed no mathematics: the second question of the lede became a statement and the abbreviation changed; no claim, equation or number was changed.
- **Proof status (2026-12-11, updated):** the page now says that the Lean module DyadicClifford states the identities of sections 2, 3 and 4 and the three results of section 6 (the square and product of bivectors, the matrix units with their factor one half, and the blind spot of the recovery) as exact algebra over any field in which 2 is invertible, and that Lean checks the proofs; it says that none of these statements has been approved under the project's proof standard, so none is cited as proof. This replaces the sentence that the machine-checked versions were being written, which was out of date. The module is in the Lean library (imported by QtaimProofs.lean and listed in AxiomsCheck.lean; its 58 theorems that the axiom list records depend only on propext, Classical.choice and Quot.sound; the file holds no sorry), and none of its statements is among the 17 approved statements (lean/approvals.json of the main checkout, read on 2026-12-11), so 'Lean checks the proofs' is the wording that the rule of 1.11.0 allows, and no sentence of the page says 'proved in Lean'. The sentence was matched against the module's declarations: bivector_comm_w and bivector_comm_wUp (section 2), bivector_commutator (section 3), recover_entry (section 4), bivector_single_mul_self, bivector_not_multiplicative and bivector_single_mul_single_ne_zero (the square and product of section 6), unit_mul_unit and embed_mul (the matrix units, whose unit i j is w_i P f_j with f_j = (1/2) w^j, the page's e_ij), and recover_loses_ww (the blind spot).
- **Status:** `review.status` in `site.json` is not changed by this entry.

## Focused read (2026-12-11): Codex round 3 not run (quota until 2026-12-18 22:23); focused Wolfram AI read instead

- **Reader:** Wolfram AI, gpt-5.4 through Wolfram AI Access (LLMSynthesize), by the review server; no run fell back to gpt-5-mini. Run 2026-12-11T23:35:54 (elapsed 26 s). **Verdict as returned:** FAIL (2 minor findings, none blocking). **sha256 of the page read:** `c8b429add3086163c0f146d8160ec32b2f9cc38aa084c8220bc0f840ebdc3c29`.
- **What was read:** the prompt (the message the page must fit, the writing rules, the proof-status rule of 2026-12-11 for release 1.11.0, seven reference points on the determination theorem, the selector field, attribution, fluxes, the action and the regions, closure and wording, and the flagged items below); the page as readable text; the readable-text diff since the page before the realignment of this release (commit 56981f8); and eight shared files with no personal name, e-mail address or path (conventions excerpts, the glossary as text, the surface naming, POSTULATES.md, SelectorDetermination.lean, STANDARD.md, the list of the 17 approved statements by name and date, and the statements of the dyadic Lean module). Every file was inlined; the header of the output lists none as left out. The review record, the earlier findings and their dispositions were not given.
- **What was asked (flagged items):** the closing sentence of section 7, which replaced 'Machine-checked versions in Lean are being written ...' with what exists: the Lean module DyadicClifford, its statements against the identities of sections 2, 3, 4 and 6, and the proof-status rule; the page as a whole for any statement that the action or the construction defines atoms, any attribution, any use of 'QTAIM' for the method, and the opening.
- **Confirmed by the reader:** The reader found the sentence mostly supported by the module's declarations and compliant with the proof-status rule; points R1 to R7 match (the page has no sentence on them).
- **Findings and dispositions:**
  1. [minor] 'the matrix units' is stronger than the module for the construction of section 6: the module states the law up to a factor 2 for w_i P w^j, and exact matrix units for w_i P f_j. **Disposition:** Applied in part: the module's unit i j is w_i P f_j with f_j = (1/2) w^j, which is the page's e_ij = (1/2) w_i P w^j, so the claim stands; the sentence now says 'the matrix units with their factor one half', so that the match with the module and with the factor 2 of the declarations wPw_mul and vacuum_matrix_units is explicit.
  2. [minor] The first sentence of the lede is declarative; the site rule asks for a neutral question as the opening. **Disposition:** Rejected: the opening question of the page is its heading ('Where Does the Factor of One Half Come From When a Dyadic Becomes a Bivector?'); the lede summarizes.
- **Second read** (run 2026-12-11T23:38:49, elapsed 11 s; same inputs, with the diff since the version just read; page sha256 `f343dee8768cca24c8e5a926799f4dbe2d293c2681b778ffd27e3b54e8f2edaa`): PASS, no findings. The reader re-derived the factor-of-one-half point from the module's definitions (unit i j is w_i P f_j with f_j normalized so that f_j w_k + w_k f_j is the Kronecker delta, and w^j = 2 f_j) and confirmed the added words. No further round was run.
- **Not checked by the reviewer:** the reviewer cannot open links or run commands, so it did not run Lean or any script and did not open the cited publications; credits and reference lines were judged from the page text, the shared files and its own knowledge. It had the declarations of the Lean module, not the proofs; it did not run Lean.
- **Author checks after the read:** `python3 tools/build_site.py --preview` 0 problems; the readable-text diff of the edits is the sentence of section 7 (two changes) and the clause above; no number, displayed equation, table, figure or reference changed (the only numeric tokens added are the section numbers 2, 3, 4 and 6 and the 2 of 'a field in which 2 is invertible' in the new sentence). The sentence says 'Lean checks the proofs' and that none of the statements is approved, which the rule of 2026-12-11 asks for the Dyadic statements (none is among the 17 approved).
- **Status:** `review.status` in `site.json` is not changed by this entry.
