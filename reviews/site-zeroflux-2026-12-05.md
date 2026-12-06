# Independent review: zero-flux text fixes (dev-site-zeroflux 2bbcd51)

Date: 2026-12-05. `2bbcd5135e9d4f77b8a3f703facda9cbf1a15387` (signed), base `95d7f28`; trial merge with master
`cc3ed3b` and `dev-site-banner8` `62ea6ef`. Pages `commentary-anderson-ayers-divergence`,
`commentary-cioslowski-dirac`, `qa-h2o-lcao-zero-ode`. The reviewer wrote none of it.

## Verdicts

| Page | Verdict |
| --- | --- |
| `qa-h2o-lcao-zero-ode` (one banner item removed) | PASS |
| `commentary-cioslowski-dirac` (banner removed) | PASS |
| `commentary-anderson-ayers-divergence` (headline conclusion changed; banner removed) | CHANGES REQUIRED: findings 1, 2 |

With the strings below applied exactly, Anderson-Ayers passes on a re-diff.

## Findings

1. **Section 1's uniqueness claim is false for spinors, and the new conclusion rests on it.** "The unique real
   gauge-invariant vector linear in first covariant derivatives of (Ψ*, Ψ) that is time-reversal even is
   Re(Ψ*DΨ) = ½∇ρ" and "lock it to ∇ρ" (in "any physically admissible second-order quantum-electrodynamic
   Lagrangian"); section 2 and the conclusion take the vector along ∇ρ from there. Counterexample:
   s_i = Σ ε_ijk Re(iψ†σ_k D_j ψ) is real, gauge invariant, time-reversal even, a polar vector and linear in first
   covariant derivatives, and not parallel to ∇ρ (s + ½∇ρ = Re ψ†σ(σ·D)ψ). It is the spin term of the hub's second
   wall rule. Numerically (`~/.cache/qtaim-site-review/zf/spinvec.py`): cos(s, ∇ρ) from −0.88 to 0.89 at four points of
   a random Pauli spinor; gauge, time-reversal and rotation checks to 2e-15. For a one-component wave function the claim
   is right. Section 1 also announces five symmetries and lists four.
2. **"Central takeaway: with a chosen wall condition, the density fixes the atoms."** The wall condition alone does not:
   the page's own molecular plane of water satisfies it. Whole basins are needed, as the lede and conclusion say.

## Path to PASS (each old string occurs once; `zf-strings.json` in `~/.cache/qtaim-site-review/`)

1. old: `must obey five structural symmetries simultaneously:`
   - new: `must obey four structural conditions simultaneously:`
2. old: `The unique real gauge-invariant vector linear in first covariant derivatives of <math><mrow><mo stretchy="false">(</mo><msup><mi>Ψ</mi><mo lspace="0" rspace="0">*</mo></msup><mo>,</mo><mi>Ψ</mi><mo stretchy="false">)</mo></mrow></math> that is time-reversal even is`
   - new: `For a one-component wave function, the only real gauge-invariant vector linear in first covariant derivatives of <math><mrow><mo stretchy="false">(</mo><msup><mi>Ψ</mi><mo lspace="0" rspace="0">*</mo></msup><mo>,</mo><mi>Ψ</mi><mo stretchy="false">)</mo></mrow></math> that is time-reversal even is`
3. old: `while the imaginary time-reversal-odd counterpart is the conserved probability current <math><mi>𝐣</mi></math>.</li>`
   - new: `while the imaginary time-reversal-odd counterpart is the conserved probability current <math><mi>𝐣</mi></math>. A spinor has further ones, for example <math><mrow><msub><mi>s</mi><mi>i</mi></msub><mo>=</mo><msub><mo>∑</mo><mrow><mi>j</mi><mi>k</mi></mrow></msub><msub><mi>ε</mi><mrow><mi>i</mi><mi>j</mi><mi>k</mi></mrow></msub><mtext>Re</mtext><mo stretchy="false">(</mo><mi>i</mi><msup><mi>ψ</mi><mo lspace="0" rspace="0">†</mo></msup><msub><mi>σ</mi><mi>k</mi></msub><msub><mi>D</mi><mi>j</mi></msub><mi>ψ</mi><mo stretchy="false">)</mo></mrow></math>.</li>`
4. old: `in any physically admissible second-order quantum-electrodynamic Lagrangian, the kinetic boundary vector cannot point in an arbitrary direction, because gauge covariance and local symmetry lock it to <math><mrow><mo>∇</mo><mi>ρ</mi></mrow></math>.`
   - new: `for a one-component wave function, the kinetic boundary vector cannot point in an arbitrary direction, because gauge covariance and local symmetry lock it to <math><mrow><mo>∇</mo><mi>ρ</mi></mrow></math>; for spinors they leave more than one vector.`
5. old: `narrow the added vector to the <math><mrow><mo>∇</mo><mi>ρ</mi></mrow></math> direction.`
   - new: `narrow the added vector, for a one-component wave function, to the <math><mrow><mo>∇</mo><mi>ρ</mi></mrow></math> direction.`
6. old: `Central takeaway: with a chosen wall condition, the density fixes the atoms.`
   - new: `Central takeaway: with a chosen wall condition on whole basins, the density fixes the atoms.`

## Records

In each of the three records' 5 December drafts: replace "(draft)" by "(reviewed the same day, below)" and delete
"Not independently reviewed; " from the closing sentence; in the Anderson-Ayers draft replace "Section 1 is unchanged and
was not re-derived." by "Section 1 was not re-derived; at review, its uniqueness statements were restricted to
one-component wave functions." Then append:

- `commentary-anderson-ayers-divergence.md`: 2026-12-05, independent review (reviews/site-zeroflux-2026-12-05.md) of the corrected lede, takeaway, section 2 with its figure, conclusion and summary card, with that review's changes (section 1's uniqueness statements restricted to one-component wave functions, since a spinor has further gauge-invariant, time-reversal-even vectors; the takeaway): passed, and the two banner items are removed. Not covered: sections 1, 3 and 4 otherwise, numbers and citations.
- `commentary-cioslowski-dirac.md`: 2026-12-05, independent review (reviews/site-zeroflux-2026-12-05.md) of the corrected introduction, figure (recompiled from its source), caption and conclusion: passed, and the banner item is removed. Not covered: the other statements, numbers and citations.
- `qa-h2o-lcao-zero-ode.md`: 2026-12-05, independent review (reviews/site-zeroflux-2026-12-05.md) of the corrected oxygen paragraph of section 1, the opening of section 2 and the heading of the Liouville equation: passed, and the banner item on the action principle is removed. Not covered: the other statements, numbers and citations; the page's note that sections 1 to 3 were re-reviewed on 4 December predates these edits.

## Checked and found right

- Anderson-Ayers: the amplitude variation gives a boundary term in the net flux; J[S] = 0 exactly on surfaces made of
  gradient trajectories; a mirror plane is tangent to ∇ρ and water's molecular plane passes through both bond saddles;
  the saddle's stable manifold, made of the paths that end at it, as a chosen interatomic surface; given zero flux on
  whole basins the partition is the density's basins (a definition; the hypotheses of the hub's basin statement are not
  repeated); no remaining sentence says symmetry or least flux selects the wall.
- Cioslowski-Karwowski: the integral of K − G is a boundary term; the wall condition is stated as chosen; the false figure
  label is gone.
- Water: the oxygen paragraph, Γchem non-negative, the heading. No number changed.
- The two changed figures recompile byte for byte from their `.tex`; hashes match; rendered. Sources parse (the new
  Anderson-Ayers source also fixes an unclosed `<meta>`).

## Merging

Master `cc3ed3b` plus `62ea6ef` merges `2bbcd51` without conflicts (the suite is already in master). I built that tree
with the strings and records above (`~/.cache/qtaim-site-review/mczf/`).

## Not blocking

- Cioslowski-Karwowski conclusion: "chosen zero-flux walls again remove the regional boundary term" holds for the scalar
  two-component case; with spin-orbit terms the wall must have zero flux of the combined vector (the page's own bookkeeping
  bullet).
- Water page: "sections 1 to 3 were re-reviewed ... on 2026-12-04" now predates edits to sections 1 and 2.
- The inline SVG sources of the two commentary pages use `var(--...)` colours (older than this branch; the build puts the
  TikZ figures in their place).

## Not checked

Anderson-Ayers section 1 beyond finding 1 (the stress-tensor uniqueness sentence among them), sections 3 and 4; numbers
and citations on all three pages.

## Follow-up after publication (3b823a7): two phrases claim too much

`3b823a7` applied this report as first written, before my last check. Strings 4 and 5 above still claim too much for a
one-component wave function: a vector that uses the external potential, such as ρ∇V (hub §3, "No external potential in
the added current", derived there), is real, gauge invariant (static gauge), time-reversal even and polar. The claim holds
for vectors bilinear in Ψ and its first covariant derivatives with no other field. The spinor formula that was inserted
also uses symbols the page does not introduce. Exact corrections (each old string occurs once on `00d138e`):

1. `site/articles/commentary-anderson-ayers-divergence.html`
   - old: `for a one-component wave function, the kinetic boundary vector cannot point in an arbitrary direction, because gauge covariance and local symmetry lock it to <math><mrow><mo>∇</mo><mi>ρ</mi></mrow></math>; for spinors they leave more than one vector.`
   - new: `for a one-component wave function, a time-reversal-even boundary vector bilinear in <math><mi>Ψ</mi></math> and its first covariant derivatives, with no other field, cannot point in an arbitrary direction, because gauge covariance and local symmetry lock it to <math><mrow><mo>∇</mo><mi>ρ</mi></mrow></math>; for spinors they leave more than one vector, and one that also uses the external potential, such as <math><mrow><mi>ρ</mi><mo>∇</mo><mi>V</mi></mrow></math>, is excluded only by assumption (<a href="../research-lchem-subsystem-horizons/">Summary Hub §3</a>).`
2. `site/articles/commentary-anderson-ayers-divergence.html`
   - old: `narrow the added vector, for a one-component wave function, to the <math><mrow><mo>∇</mo><mi>ρ</mi></mrow></math> direction.`
   - new: `narrow the added vector, for a one-component wave function and when it is time-reversal even and bilinear in that function and its first covariant derivatives alone, to the <math><mrow><mo>∇</mo><mi>ρ</mi></mrow></math> direction.`
3. `site/articles/commentary-anderson-ayers-divergence.html`
   - old: `<mi>ψ</mi><mo stretchy="false">)</mo></mrow></math>.</li>`
   - new: `<mi>ψ</mi><mo stretchy="false">)</mo></mrow></math>, with <math><mi>ψ</mi></math> a two-component spinor, <math><msub><mi>σ</mi><mi>k</mi></msub></math> the Pauli matrices and <math><msub><mi>D</mi><mi>j</mi></msub></math> the components of <math><mi>𝐃</mi></math>.</li>`
4. `reviews/commentary-anderson-ayers-divergence.md`
   - old: `(section 1's uniqueness statements restricted to one-component wave functions, since a spinor has further gauge-invariant, time-reversal-even vectors; the takeaway)`
   - new: `(section 1's uniqueness statements restricted to one-component wave functions and, on a further check after publication, to time-reversal-even vectors bilinear in Ψ and its first covariant derivatives alone, since a spinor has further gauge-invariant, time-reversal-even vectors and no symmetry forbids one that uses the external potential; the takeaway)`

Built on `00d138e` with these: 78 pages, 0 problems; `docs/` changes only that page and the manifest
(`~/.cache/qtaim-site-review/mczf2/`, the re-diff target). With them the Anderson-Ayers verdict is PASS; the PASS covers
a merge with any master that does not change that page, its figure, card or banner list.

## Further results of the last check

- Sweep of the three built pages, the figure labels, the other articles and `site.json`: no surviving instance of a
  removed claim.
- The title "four structural resolutions": not blocking; with the conclusion saying plainly what is chosen, it names the
  sections. "Four perspectives" would be more accurate in the text fixes.
- The Cioslowski-Karwowski figure: its wall line is broken around the new label, which reads cleanly.
- Spinor counterexample: "polar" was checked numerically under proper rotations; under inversion by inspection.
- The caption's "universality and gauge covariance rule out state-tailored Q(r)" holds: state tailoring is excluded by
  universality.
