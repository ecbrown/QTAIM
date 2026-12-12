# Review 2026-12-04 (fourth round: Pontryagin, Bellman, field steering, new section 13): passed

**Verdict: passed** (2026-12-04 diff check, AI reviewer agent; R1 to R4 applied). The first reading of this round required those four edits; everything else in the changed material passed. This section supersedes the verdicts below for the current text.

- **Reviewer:** an AI reviewer agent (Claude) that did not write the revision. `site.json` was not changed.
- **Reviewed text (sha256):** HTML `33a601cadd67d5230d8ffeb17cea6a8b31b34cd7da691d97024ec23bbdfb1b2f`; `page.py` `80d5860db41cc50157126e5082f741d1eab6e9b77eab56d5037e897def9f60dd`.
- **Baseline:** `build/handoff/essay-var/published-ae8c276.html` (`72b28bd4...`, identical to commit `ae8c276` and to the text passed in round three). Changed material only.

## Diff check after R1-R4: passed

- Applying the four replacements below to `build/handoff/essay-var/before-R.html` (sha256 `33a601ca...`, the text reviewed) reproduces the current HTML exactly; there are no other changes. The optional sentence and symbol change were not made.
- `page.py`, run with writes captured, passes its assertions and reproduces the HTML, TikZ sources, `figures.json` and hand-off entry. Parse passes; no `!` or backtick; the figure check reports no problems.
- Current sha256: HTML `09e7794e2660782bd6ecbb77275381d4a7cc129cd588b8f390918d550ad4a779`; `page.py` `7e55010f2f192d63c8d33e45709644b5c500c10367faeeb23f9423f40baffc4a`.

## Edits required at first reading (now applied)

**R1 (wrong statement, section 8).** Above the switching curve both roots v ± s can be positive (exercise 8's state x = 0, v = 1 gives 1 ± √½). The right root is chosen by the branch it lands on.
Replace `The positive root is t<sub>1</sub> = v + s, with s = √(x + v²/2).` with `The root that lands on the lower branch, where v − t<sub>1</sub> is negative, is t<sub>1</sub> = v + s, with s = √(x + v²/2).`

**R2 (unproved premise, section 8).** W is called the least time, but section 7 proves optimality only for the start at x = 1 (and its mirror).
Replace `The velocity there is −s, and the second arc takes a time s.` with `The velocity there is −s, and the second arc takes a time s. We take this one-switch path to be the fastest from every start above the curve; section 7 shows that only for the start at x = 1, and the general proof is not given here.`

**R3 (gap, section 7).** H = 0 and constant H are derived for a smooth unlimited control, then used for the bang-bang cart.
Replace `It is stated here, not proved;` with `The end conditions of step 4 go with it unchanged, including H = 0 for a free final time, and H still keeps one value when f and ℓ do not depend on t. All of this is stated here, not proved;`

**R4 (overstatement, section 7).** The maximum does not fix u where σ vanishes on an interval.
Replace `The control jumps between its limits: <b>bang-bang</b> control.` with `If σ is zero only at isolated moments, the control jumps between its limits: <b>bang-bang</b> control. Where σ stays zero for a while, this condition does not fix u.`

## Mathematics (re-derived by hand): correct apart from R1-R4

- Section 7: H = p f - l; variation and the three conditions; transversality; free final time, (p x' - H) dt - p x' dt = -H dt; Euler-Lagrange recovered; Legendre sign. Cart: p1' = 0, p2' = -p1, switching curve, times t = 1 and 2, p2 = c(t-1), p1 = -c, H(0) = c - 1 = 0. Optimality for x = 1: |v| <= min(t, tf - t), area tf^2/4 >= 1, so tf >= 2.
- Section 8: HJB; max_u H(x, -dW/dx, u) = -min_u [l + dW/dx f]; d(dW/dx)/dt = d2W/dxdt + d2W/dx2 f, giving p' = dl/dx - p df/dx. Cart: dW/dx = 1/s, dW/dv = 1 + v/s, equation satisfied; on the first arc from x = 1, s = 1. On the lower branch dW/dv tends to 0 from above and -1 + v/sqrt(v^2/2 - x) is unbounded below it. Hamilton-Jacobi: dS/dt + H = 0, and -W obeys it for the velocity problem (L convex in the velocity). 100^6 = 10^12.
- Section 11: the psi variation leaves -2Re<chi|dpsi> at tf plus 2Re of the integral of <dchi/dt + i H chi|dpsi>; hence i dchi/dt = H chi and chi(tf) = <goal|psi> goal. Field term -2Re<chi|i(-mu dE)psi> = -2 dE Im<chi|mu|psi>; stationary field and bounded-field sign follow.
- Section 13: model energy, symmetry argument, downhill behaviour; oscillator second variation (a^2 tf/4)(n^2 pi^2/tf^2 - 1).
- Exercise 6: u = p2 = a + bt, 1 - b tf^3/12 = 0, b = 12/tf^3, a = -6/tf^2. Exercise 7: W = x^2/2, u = -x, p' = x = -dH/dx. Exercise 8: 1 + sqrt(2), switch at 1 + sqrt(1/2) (uses the premise of R2).
- Reworded zero-flux caveat and exercise 5 cross-reference: correct.

## Generator and figure (author's checks and mechanical checks)

- `page.py`, with writes captured, passes its own numerical assertions and reproduces the HTML, TikZ sources, `figures.json` and hand-off entry. Its finite-difference test of W does not test the root wording of R1.
- Parse and MathML child counts pass; no `!`, backtick, `mathvariant="bold"`, claude.ai link, Au4 or DIRAC text. Figure hashes report no problems. The control figure was rendered and agrees with the text, including the mirror path.

## Self-containment, section 11, links

- New terms are defined where used; no result from an unpublished run is quoted.
- Section 11 contains no link and no H2+/HD+, surface, zero-flux or atom wording; it states that no result for a particular molecule is reported.
- `bo-spine`, `iqa-model` and `research-horizon-dirac-compton-surface` carry audit notices (`site/audit-notices.json`). The essay repeats none of the disputed statements (no cusp, Compton, positivity or population claim). Ruling: linking them as further reading and in the route table is acceptable, since each target shows its notice; "teal: no gap listed" refers to missing pages, not to correctness.
- The new background sources in `site/articles` (`bg-calc-*`, `bg-div-grad-curl`, `bg-eigenvalues-inertia`) are not in `site.json`, so the "still needed" cells are accurate for now.

## Dates and citations

No explicit "unverified" mark was found in the page, generator, hand-off files or backlog diff; every new `[record]` entry was searched except Bellman's book as a separate item.

- Bellman 1954, Bull. AMS 60, 503: [AMS](https://www.ams.org/bull/1954-60-06/S0002-9904-1954-09848-8/S0002-9904-1954-09848-8.pdf). Dynamic Programming (1957) and the phrase "curse of dimensionality": attributed in [Encyclopedia of Mathematics](https://encyclopediaofmath.org/wiki/Curse_of_dimension) and search results.
- Boltyanskii, Gamkrelidze, Pontryagin 1956, Dokl. 110, 7: search-result reference list. Book, Russian 1961, Interscience 1962: [review record](https://cambridge.org/core/services/aop-cambridge-core/content/view/038EC92B6B08D1869E942956BFA909B9/S0008439500032112a.pdf/the-mathematical-theory-of-optimal-processes-by-l-s-pontryagin-v-g-boltyanskii-r-v-gamkrelidze-and-e-f-mishchenko-authorized-translation-from-the-russian-translator-k-n-trirogoff-editor-l-w-neustadt-i.pdf).
- Crandall and Lions 1983, Trans. AMS 277, 1: [DOI](https://www.doi.org/10.1090/S0002-9947-1983-0690039-8).
- Peirce, Dahleh, Rabitz 1988, Phys. Rev. A 37, 4950: [APS](https://link.aps.org/doi/10.1103/PhysRevA.37.4950). Kosloff et al. 1989, Chem. Phys. 139, 201: [authors' copy](https://scholars.huji.ac.il/sites/default/files/ronniekosloff/files/chemphys139.pdf).
- Hamilton to Jacobi: [Nakane and Fraser](https://cfraser.artsci.utoronto.ca/HJ.pdf).
- These are record checks; the works were not read.

## Optional, non-blocking

- After "the choice of atomic surface is still a convention." in section 14: `Some of the linked pages also carry a dated audit notice listing statements not yet to be relied on.`
- The field symbol is U+1D4D4 (bold script E), beside bold n and j; a non-bold script E (U+2130) would sit better with the other symbols.

---

# Review 2026-12-04 (third round, tribute rewrite): passed

**Verdict: passed** (2026-12-04 diff check, AI reviewer agent; E1 to E3 applied, see below). The first reading of this round required those three edits; everything else passed. This section supersedes the older verdicts below, which apply to the previous text of the page.

- **Page:** "In Praise of the Calculus of Variations: One Move, Many Equations" (`site/articles/essay-variations-first.html`; generator `build/handoff/essay-var/page.py`).
- **Reviewer:** an AI reviewer agent (Claude) that did not write the rewrite. `site.json` was not changed.
- **Reviewed text (sha256):** HTML `5b52cfe928a4441ebe9afcc27c4404d820300fdf9c6bdbf2f5a717f56def7f3b`; `page.py` `58500ff0bbbb90639929cfaa2c24726712892e88221fa05b5ec3b8dc5bdcd3f6`.

## Diff check after E1-E3: passed

- Applying the three replacements below to `build/handoff/essay-var/before-E123.html` (sha256 `5b52cfe9...`, the text reviewed) reproduces the current HTML exactly; there are no other changes. The optional sentence was not added.
- `page.py`, run with writes captured, reproduces the HTML, TikZ sources, `figures.json` and hand-off entry. ElementTree parse passes; no `!` or backtick; the figure check reports no problems.
- Current sha256: HTML `72b28bd47ceafba37854935c19a844b62de882e080c0546082aa6234123d117d`; `page.py` `48a7d245eac5fa207720d6497c8f5ef87749540105373f8a32996f2bd92b691b`.

## Edits required at first reading (now applied)

Make all three in `page.py` as well as in the HTML.

**E1 (number, section 10).** The Hartree-Fock splitting is 2.3505e-4 hartree (first run and restart) and 2.3502e-4 (rerun), so "2.3" is truncated, not rounded. (2.33e-4 is the value in the multiconfigurational orbital set, but the sentence is about the Hartree-Fock run.)
Replace `was split by 2.3×10<sup>−4</sup> hartree` with `was split by 2.35×10<sup>−4</sup> hartree`.
The paragraph is carried over from `before-tribute.html`; in `page.py` add after the `au4=between(...)` line: `au4=au4.replace('2.3×10<sup>−4</sup>','2.35×10<sup>−4</sup>')`.

**E2 (claim, section 1).** The method does not supply the functional; the equations follow only once it is given.
Replace `Someone who can carry them out can rebuild much of physical theory instead of memorizing it.` with `Someone who can carry them out, and is given the right functional, can rebuild many central equations of physics instead of memorizing them.`

**E3 (wording and convention, section 9).** ℒ<sub>chem</sub> is a Lagrangian density (as in section 8 and on the `lchem` page); it is not itself the equations.
Replace `The chemical Lagrangian, written ℒ<sub>chem</sub>, stands for the equations that govern how chemistry works: electrons and nuclei with the electromagnetic field.` with `The chemical Lagrangian density, written ℒ<sub>chem</sub>, collects the terms for electrons, nuclei and the electromagnetic field, from which the equations of motion used in chemistry follow.`

## Mathematics (re-derived by hand): correct

- Key steps: F - y' dF/dy' = [(1+y'^2) - y'^2]/sqrt(2gy(1+y'^2)). Chute of length L = R sqrt(pi^2+4), acceleration g 2R/L, so t^2 = L^2/(gR). For psi*: dℒ/d(∂t psi*) = -(i/2) psi, dℒ/d(grad psi*) = -(1/2) grad psi, dℒ/dpsi* = (i/2) ∂t psi - V psi, giving i ∂t psi = (-(1/2) lap + V) psi. Phase: rho = (i/2) psi*(-i psi) + (-(i/2) psi)(i psi*) = psi* psi; j = (-(1/2) grad psi*)(-i psi) + (-(1/2) grad psi)(i psi*) = (psi* grad psi - psi grad psi*)/(2i). Exercise 4: Q = m x' t - m x = -m x(0).
- Section 3: first variation, integration by parts, localization argument, natural boundary condition.
- Section 4: straight line; the derivative identity and Beltrami; brachistochrone first integral; y(1+y'^2) = 2R; cycloid. For the end point at theta = pi, times are pi sqrt(R/g) and sqrt(pi^2+4) sqrt(R/g) = 3.7242 sqrt(R/g), ratio 1.1854; chute length 3.72R against 4R.
- Sections 5-6: action, Newton, pendulum; Noether identity and sign of Q; momentum, energy, angular momentum.
- Sections 7-8: first variation and surface term; free delta psi* gives n.grad psi = 0; field Euler-Lagrange equation gives the Schrodinger equation; the global phase gives rho and j = (psi* grad psi - psi grad psi*)/2i with the stated signs; the second-theorem remark.
- Section 12: all five exercises and answers.

## Numbers, generator and figures

- `page.py`, run with all writes captured, reproduces the HTML, the three TikZ sources it writes, `figures.json` and the hand-off entry exactly. Its numerical descent-time checks pass.
- `build_site.replace_figures` finds all four inline SVGs with matching hashes and current TikZ sources. The four committed SVGs were rendered and inspected: curves, labels and the ladder legend (no amber entry) agree with the text.

## Au4 paragraph

- Identical to the paragraph in `before-tribute.html`.
- Checked against `~/src/au4-scratch`: PBE (`dft/au4_x2c_au4.h5`) has 8 spacings below 1e-10 hartree among 24 valence levels, including the active pair. Average-of-configuration runs: final gradients 7.96e-8 (`x2c_serial`), 7.09e-8 (`x2c`), 7.32e-8 (`fix_scf`); no valence spacing below 1e-6. SA-GASSCF converged after 0 macro iterations. Geometry (six edges 2.7500 A), basis, `.X2C .NOAMFI`, 312 closed plus 4 electrons in 8 spinors match the inputs.
- **Newer run `fix_scf`** (overlap selection `.OVLSEL .NODYNSEL`, started from the PBE checkpoint): converged in 50 iterations to the same energy (-76115.896914468 hartree, within about 1e-9) with the same splitting; `queue3.log` records "SYMMETRY CHECK FAILED: CI not started". The paragraph remains accurate (apart from E1), including "not reproduced with another code" and leaving stability open. The cause of the symmetry loss (solution or implementation) is not established, and the paragraph does not claim one.
- Optional addition after "...without moving them. Both steps reported convergence.": `A later rerun from the same density-functional orbitals with overlap selection reached the same energy and the same splitting.`
- `IAS_CONTROL_HANDOFF.md` still lists that rerun as the next step; it should be updated by its owner.

## Dates, attributions, citations (web search)

- June 1696 challenge and May 1697 issue: [MacTutor](https://mathshistory.st-andrews.ac.uk/HistTopics/Brachistochrone/). It prints Leibniz's note, both Bernoullis and Newton; l'Hopital's solution was first published in 1988. The page's wording ("solutions ... followed; the May 1697 issue printed several of them") is consistent.
- Lagrange to Euler, 12 August 1755, at 19: search results citing MacTutor. Essai, Misc. Taurinensia 2 (1760-1761), usually dated 1762: [Wikisource](https://fr.wikisource.org/wiki/M%C3%A9moires_extraits_des_recueils_de_l%E2%80%99Acad%C3%A9mie_de_Turin%2FEssai_d%E2%80%99une_nouvelle_m%C3%A9thode_pour_d%C3%A9terminer_les_maxima_et_les_minima_des_formules_int%C3%A9grales_ind%C3%A9finies).
- Euler, Elementa (E296), Novi Comment. 10, 51-93, 1766: [Euler Archive](https://scholarlycommons.pacific.edu/euler-works/296).
- Hamilton 1834, 247 and 1835, 95: [TCD](https://www.maths.tcd.ie/pub/HistMath/People/Hamilton/Dynamics/) and search results. Noether 1918, 235: search results. Schrodinger, Ann. Phys. 79, 361: [Vienna bibliography](https://zbphysik.univie.ac.at/ausstellung/schroedinger/bibliographie/bibliographie.htm). Schwinger, Phys. Rev. 82, 914: reference list in [arXiv:1402.3762](https://arxiv.org/abs/1402.3762).
- Methodus (1744), Mechanique analitique (1788), Gelfand-Fomin and Bader are standard records; the last two were treated in the first round. These are record checks; the historical texts were not read.

## Links, markup, house rules

- All internal links point to pages with status `passed` and present in `docs/`; `../essays/` exists.
- ElementTree parse and MathML child counts pass; no `!`, backtick, `mathvariant="bold"` or claude.ai link; SVG colours are `#rrggbb` or `none`; upright L and script L used per convention.
- The lede opens with a neutral question; the praise that follows is declared as a tribute. The page states that stationarity is not minimality, that the cycloid's optimality needs more argument, and that the four-component surface is a convention.

## Optional, non-blocking

- Section 6, energy: `with T quadratic in the velocities` -> `with T homogeneous quadratic in the velocities and V independent of them`.
- Section 7 uses V for potential and volume element, and S for functional and surface element.

---

# Independent Review: `essay-variations-first` ("Is the calculus of variations of fields the first thing a student should get good at?")

- **Page:** `site/articles/essay-variations-first.html` (generator `build/handoff/essay-var/page.py`; entry `build/handoff/entries/essay-variations-first.json`)
- **Reviewer:** an AI reviewer agent (Claude) that did not write the page. 2026-12-04.
- **Repository state:** `dc00ecd` plus the uncommitted tree; `rfwb` `6af3420` (no `rfwb` source supports this essay).
- **Reviewed text (sha256):** HTML `85ad9dc64058a3aa42c0eadb404236c4e9c258f803edec8f904fe07f97a076ac`; `page.py` `a77b527e4a6c28832c6344f9f0121819df0d00ff11ad246cddf734372ab191df`.
- **Verdict:** **passed** (2026-12-04 diff check, AI reviewer agent; see section 7). Sections 1-6 record the first round, which required changes.

## 1. Mathematics (re-derived)

- The first variation in ψ*, the integration by parts, the ½ on the surface term, and the Schrödinger bulk equation: correct.
- Free δψ* on a fixed boundary gives n·∇ψ = 0, distinct from n·∇ρ = 0: correct.
- Exercise: the ψ variation gives ½∮δψ n·∇ψ* dS; with δψ = ψδλ, δψ* = ψ*δλ the sum is (δλ/2)∮n·∇ρ dS. Correct for **real** δλ, which the page should say (E4).
- Quartic figure: the polyline matches E = −θ²/2 + θ⁴/4 (210 px per unit θ, 330 px per unit E), minima at θ = ±1, ends at θ = ±1.6, y = 31.7. Labelled as an illustration.

## 2. Keyword-count table

Reproduced exactly on commit `1a5c065` (and on `dc00ecd` and the working `docs/`): **58** published pages; **46, 23, 15, 13, 8** with at least 3 matches, nav/script/style removed. The patterns are not in `page.py` (the five numbers are typed in there); I recovered them from the drafting session's log:

| row | pattern (case-insensitive unless noted) |
|---|---|
| vector | `∇\|Gauss\|Green[’']s\|Stokes\|divergence` |
| integrals | `∫\|<mo>∫</mo>` |
| linear algebra | `eigen\|matri\|orbital coefficient\|basis set\|diagonali` |
| variations (case-sensitive) | `Euler[–-]Lagrange\|stationary action\|action principle\|first variation\|variational principle\|δ<\|<mi>δ</mi><mi>[SΨψLℒ]` |
| dynamics | `Schr[oö]dinger\|time-dependent\|differential equation\|trajector` |

The labels are not all supported:
- "integrals over densities": any ∫ sign counts, whatever the integrand.
- "variations: action": the bare word "action" is not counted, while `δ<` counts every `<mi>δ</mi>`, including Dirac deltas and delocalization indices. Without `δ<` the count is **6**, below the dynamics row (8).
- "vector calculus ... gradient": the word "gradient" is not matched (only ∇), and "Gauss" also matches "Gaussian". Excluding "Gaussian" gives 42; also adding "gradient" gives 44. The conclusion that vector calculus leads holds.

## 3. Au₄ case study

Checked against `IAS_CONTROL_HANDOFF.md` ("Au4 SA-GASSCF X2C is NOT usable") and the DIRAC files in `~/src/au4-scratch`.
- PBE (`dft/au4_x2c_au4.h5`): valence doublets degenerate to below 1e-10 hartree, including the active pair. Confirmed.
- The average-of-configuration SCF read its start orbitals from the PBE checkpoint (`x2c_serial/au4_serial_scf.out`) and converged after 46 iterations (gradient 7.96e-8); the restart in `x2c/` reports 7.09e-8.
- `x2c/au4_cas44_x2c_au4.h5`, SCF eigenvalues: no near-exact valence doublet (smallest spacing 2.35e-4 hartree, which is the active pair); 2.33e-4 in the MCSCF set. Confirmed.
- SA-GASSCF: "converged after 0 macro iterations", ||g_orb|| = 7.097e-8. Confirmed.
- The caveat about stability for the state average is appropriately open. A rerun with overlap selection (`fix_scf/`) was in progress or unfinished at review time and was not used.
- `au4.xyz` gives six edges of 2.7500 Å.
- Suggested, non-blocking: `The error was found` → `The loss of symmetry was found`, since the page leaves stability open.
- The page gives no provenance for these numbers (E3). The computation itself has had no independent review beyond these file checks.

## 4. Section 6 (Calc I to Dirac-Maxwell QTAIM)

All eleven linked slugs are `passed` in `site.json` and present in `docs/`; `../essays/` exists. The three "(drafted)" pages exist as sources and entries and are not published (update the table if they are published with this essay). Legend colours agree with the rows. Link texts are abbreviations of the real titles. The closing paragraph states the four-component surface is a convention; no unimplemented horizon is claimed.

## 5. Citations, tags, markup

- Gelfand and Fomin (Prentice-Hall, 1963): an Open Library search returns Prentice-Hall 1963 records for this title. `[record]` is supported.
- Bader (Oxford, 1990): standard record, not looked up again.
- Neither reference is cited in the body; as general background this is non-blocking.
- ElementTree parse passes; meta self-closed; no `!`, backtick, or `mathvariant`; SVG colours are `#rrggbb`.
- One invalid MathML element (E1). Headings are title-cased by the build.

## 6. Required edits

**E1.** `<msub><mo>∮</mo><mo>∂</mo><mi>Ω</mi></msub>` → `<msub><mo>∮</mo><mrow><mo>∂</mo><mi>Ω</mi></mrow></msub>` (in `page.py`: `dOm='<mrow>'+o('∂')+i('Ω')+'</mrow>'`).

**E2.** Table row labels and the narrowed count:
- `vector calculus: gradient, divergence, Gauss, Green` → `vector calculus: ∇, divergence, Gauss (also matches Gaussian), Green’s, Stokes`
- `integrals over densities` → `integral signs`
- `linear algebra: matrices, eigenvalues, bases` → `linear algebra: eigen-, matrix, basis set, orbital coefficient, diagonalize`
- `calculus of variations: action, Euler–Lagrange` with `13` → `variations: Euler–Lagrange, action or variational principle, first variation, δS, δψ, δL` with `6`, and move it below the dynamics row.
- `differential equations and dynamics` → `dynamics: Schrödinger, time-dependent, differential equation, trajectory`
- After "at least three keyword matches for a skill." add: `The count is of the page sources at commit 1a5c065, with navigation, scripts and styles removed.`
- Keep the counting script in the repository (for example beside `page.py`) with the patterns above, `δ<` removed.

**E3.** After "Whether the symmetric solution is stable for that average of states is a separate question that this essay does not answer." add: `The numbers come from the output files of unpublished DIRAC runs on this project (regular tetrahedron, edge 2.75 Å, dyall.v2z basis, X2C without the AMFI correction, PBE and then average-of-configuration Hartree–Fock for four electrons in eight spinors); they have not been published or reproduced with another code.`
Also `with an orbital gradient of about 7×10<sup>−8</sup>` → `with a final orbital gradient of 7 to 8×10<sup>−8</sup>`, and `Every program reported success.` → `Both steps reported convergence.`

**E4.** `for a constant δλ.` → `for a real constant δλ.`; and `and Hartree–Fock, Kohn–Sham and multiconfigurational equations from restricted trial fields.` → `Hartree–Fock and multiconfigurational equations from restricted trial fields, and the Kohn–Sham equations from the orbital form of a density functional.`

## 7. Diff check 2026-12-04 (AI reviewer agent): passed

- E1-E4 and the suggested "The loss of symmetry was found" are applied. Running `page.py` with writes captured reproduces the HTML and the entry exactly.
- `count.py`, run on an export of commit `1a5c065`, gives 58 pages and 46, 23, 15, 8, 6, as in the table (it reads the built `docs/` pages).
- ElementTree parse and MathML child counts pass; no forbidden tokens.
- sha256: HTML `6f7f7c5e274ba9fc998047f513e618eca62b176f95f231492ef71247256df546`; `page.py` `79013b9494f72bd53f524df70bc2e9463c8aa5e8973c2e10283de12d66702745`; `count.py` `139e441d4d52e7be18c9c7da40cffc96f9faa273a687d944e7c7224d15ddb4b7`.
- If the three drafted background pages are published, section 6 of the essay needs updating and a further check.

Recheck 2026-12-04 (AI reviewer agent), section 6 route update only: **passed**; the three background pages are `passed` and built, links, table rows and ladder colours agree, `page.py` reproduces the HTML (sha256 `d7f7053a55fe3c07a8b6d5a1be39730ce705516ce2d7e9bc4266213ddbe0a1d0`; `page.py` `3a743cf5ed5d8093246eb228c3a40c628470d6aaf2f44b5dc00b8004fc9f6c4b`), XML and MathML checks pass; non-blocking: the amber legend entry now matches no step.

2026-12-05: references to the spine page follow its new title, "Bader's atoms and Schwinger's action principle".
Checked independently (reviews/site-retitle-2026-12-05.md).

## Realignment (2026-12-11)

The 1.11.0 realignment tells every page of the site in the same four steps: the calculation supplies the fields; the action gives balance laws that hold for every region and does not choose the regions; the selector postulate (the electron number density J0 in the rest frame of the nuclei) fixes the atoms; the atomic properties, closure and L(Omega) among them, are reported as computed. This section records what changed on this page after the verdict above. That verdict applies to the earlier text.

- **Changes:** Section 9: after "It is a condition on which regions are admitted as atoms", two sentences say that the variation produces the same surface-term expression for any fixed region and therefore does not, by itself, single out a region, and that in this project the regions are the basins of the gradient flow of a selector field, fixed up to a set of zero volume under the hypotheses in the glossary (the determination theorem).
- Section 12: the table row on Schwinger's principle now reads "balance laws for any region, and Bader's equations of an atom when the region is a zero-flux basin"; the closing paragraph says that the action does not choose the regions and that the choice is a separate postulate, the selector postulate.
- Section 14: the heading, the introductory sentences, the row for step 9 and the last paragraph no longer say that an atom is read out of the Lagrangian or that the surface is "still a convention"; they name the balance laws and the selector postulate.
- AIM replaces QTAIM for the method (title suffix, section 14, footer); Bader's quantum theory of atoms in molecules (QTAIM) keeps its published name in section 9; "practise" and "favour" are respelled; two question-form labels become statements.
- The staircase drawing in section 14 (figure essay-variations-first-2) is redrawn from its TikZ source with the label "9. Dirac-Maxwell AIM" in place of "9. Dirac-Maxwell QTAIM". Its accessible label, which the build takes from the figure manifest, reads "Steps from Calc I up to Dirac-Maxwell AIM"; round 2 of the full review found that it still named QTAIM. After round 3 the original drawing in the page source was corrected the same way, and the pins in the figure manifest follow. The built pages did not change when the original was corrected.
- **After the Codex review (the sections below):** section 9 says that the surface term of a piece of a molecule "need not vanish"; section 8 says that the slope of the value function "tends to minus infinity" on the other side of the switching curve and that the costate is "the negative gradient of the value function"; section 5 writes the speed of the bob with the absolute value of the angular velocity; section 7 says that the control switches when the switching function changes sign, which an isolated zero does not imply.
- **Maintainer, 2026-12-11: accepted the plainer title and headings.** The title of the page (the h1, the title element of the source and the title in site.json) is "The Calculus of Variations, from Euler–Lagrange to Open Atoms" (it was "In Praise of the Calculus of Variations: One Move, Many Equations"); the heading "1. One Move Worth Owning" is "1. The Variational Principle" and "12. What One Move Buys" is "12. What the Principle Gives". Nothing else of the essay changed, and the card in site.json is unchanged and still true. The findings of the Codex review on clever headings are answered for the title and these two headings; the other headings that it names ("3. The Move: Deriving the Euler–Lagrange Equation", "6. Noether: What a Symmetry Gives Back", and the subsections "Euler–Lagrange is inside" and "The price") and the promotional wording of the opening are as they were, because the instruction was to change no other text.
- **sha256:** before this realignment `2b96a640ac86be8116b29932dbaca07e8f6721087e633d008b0a88c053463646`; after `bb0ae8b134288e5fa6a1207df3d12867c29033216b8d87fef3fd74b984c7b3ef`.
- Self-checks before submission: the preview build reports 0 problems; the only edit inside a drawing pinned in the page source is the label named above; American spelling (an en_US and en_GB dictionary comparison and a stem search); no "wall"; no quotation; no numeric token differs between the old and the new text.
- Full review: see the next section. The page's status is left for the merge.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Reviewer:** the Wolfram AI (`LLMSynthesize` with model gpt-5-mini through Wolfram AI Access), a model of a different family from the page's author. It reads the inlined text of the package (the new page, the diff, the old page, the earlier record, the register, the Lean statements, the glossary and a guard report of mechanical checks), and its output is not infallible: each finding was judged and is listed below with its disposition.
- **Rounds:** 3. **Final verdict:** PASS (no blocking finding). **sha256 of the page the final round read:** `2680ed558f0b5734aae2a86e8090c60d6f47433daa84a52a5721087a6f7ef73c`.
- **sha256 of the page after the last edits:** `b6f926023961bd962b4cf75f575e4c8b2a917068f8a37f653dd1d9c975075970` (edits made after the final round are listed below).
- **Findings and dispositions:**
  - Round 1, finding 1 (NOTE): the staircase drawing in section 14 still carries the label "Dirac-Maxwell QTAIM"; it should read AIM. **Applied.** The drawing was redrawn from its TikZ source with the label "Dirac-Maxwell AIM" (the build swaps in the committed redrawing). Rounds 2 and 3 found that its accessible label still named QTAIM; see below.
  - Round 1, finding 2 (NOTE): "The variation above gives the same surface term for every region and does not choose one" could be misread as the same numerical value; it proposed "produces the same surface-term expression for any fixed region and therefore, by itself, does not single out which region should be taken as an atom". **Applied.** The sentence now says that the variation produces the same surface-term expression for any fixed region and therefore does not, by itself, single out a region.
  - Round 1, finding 3 (NOTE): the section 12 sentence (the action does not choose the regions; the choice is a separate postulate) is right; it proposed naming the postulate and pointing to the glossary entry on the determination theorem. **Applied in part.** The sentence now says "the choice is a separate postulate, the selector postulate, which for relativistic electrons takes ...". The glossary entry on the determination theorem is already linked in section 9, which is where the theorem is stated.
  - Round 1, finding 4 (NOTE): the reworded table row of section 12 (balance laws for any region; Bader's equations when the region is a zero-flux basin) is accurate. **No change.** Confirmed.
  - Round 1, finding 5 (NOTE): the callout that was a question now states a checklist; it conforms to the rule against rhetorical questions. **No change.** Confirmed.
  - Round 1, finding 6 (NOTE): the change of the title suffix and footer to AIM follows the naming standard. **No change.** Confirmed.
  - Round 1, finding 7 (NOTE): the references (Bernoulli, Euler, Lagrange, Hamilton, Noether, Schrodinger, Schwinger, Bellman, Pontryagin and others, Crandall and Lions, Gelfand and Fomin, Bader) are standard and correct at the usual level. **No change.** Confirmed; no reference was added or changed.
  - Round 1, finding 8 (NOTE): it re-derived the variation of section 9, the table row of section 12, the selector statement of section 14 and the bound of the cart example (tf at least 2). **No change.** Confirms the unchanged mathematics.
  - Round 1, finding 9 (NOTE): numeric tokens are identical. **No change.** Agrees with the mechanical comparison.
  - Round 2, finding 1 (BLOCKING): the aria-label of the staircase drawing still reads "Steps from Calc I up to Dirac-Maxwell QTAIM"; the accessible label is page text and must name AIM. **Applied.** Correct, and a gap in the author's own check, which had looked at the drawn text and not at its accessible label. The label in the figure manifest, from which the build takes the aria-label of the redrawn drawing, now reads "Steps from Calc I up to Dirac-Maxwell AIM", and the drawing was recompiled; the built page and the diagram line of the text edition show it. A scan of the built pages of all thirteen pages found no other QTAIM that names the method.
  - Round 2, finding 2 (NOTE): the added sentence of section 9 is a correct tightening; optionally cite the Lean file by name. **Rejected.** A file path is a code, and the glossary entry on the determination theorem is linked.
  - Round 2, finding 3 (NOTE): the section 12 sentence agrees with the register. **No change.** Confirmed.
  - Round 2, finding 4 (NOTE): the bound in step 6 of the cart example (the area under min(t, tf - t) is tf^2/4, so tf is at least 2) is correct, and the label is now a statement. **No change.** Confirmed.
  - Round 2, finding 5 (NOTE): the last paragraph of section 14 states correctly that the selector postulate is motivated by the Maxwell source and is not derived from the action. **No change.** Confirmed.
  - Round 2, finding 6 (NOTE): the section 9 sentence on Bader's quantum theory of atoms in molecules (QTAIM) uses the name for his published theory. **No change.** Confirmed; this use is allowed.
  - Round 2, finding 7 (NOTE): the references are standard and correctly cited. **No change.** Confirmed.
  - Round 2, finding 8 (NOTE): numeric tokens are identical; the examples (tf = 2, the factor 1.185, the threshold tf greater than pi) are unchanged. **No change.** Confirmed.
  - Round 3, finding 1 (NOTE): the aria-label of the drawing in the page source (shown in the package with the drawing elided) still reads QTAIM; it proposed AIM, and noted that the guard report shows the built label as AIM. **Applied.** The original drawing in the page source was corrected (its aria-label and its drawn label of step 9); it is pinned by hash in the figure manifest, whose pin was updated. The built pages are byte for byte the same before and after, since the build replaces the original by the committed redrawing.
  - Round 3, finding 2 (NOTE): the section 9 sentence should name the hypotheses of the determination theorem (regularity, decay, coverage, tameness) and cite the Lean file. **Rejected.** The sentence says "under the hypotheses stated in the glossary", which lists them, and a second list would fall behind the glossary; a file path is a code.
  - Round 3, finding 3 (NOTE): the section 12 sentence could point to "register item E9, in POSTULATES.md". **Rejected.** The project's rule is names, not codes, and the register is a file of the repository, not a page of the site.
  - Round 3, finding 4 (NOTE): older references are cited with the year and a short title; it suggested full volume and page ranges, with proposed pages for Hamilton's two essays. **Rejected.** The references are unchanged text, reviewed earlier. The proposed page ranges come with the reviewer's own medium confidence and were not checked, so none was added.
  - Round 3, finding 5 (NOTE): the answer to exercise 5 ("It vanishes when the flux of the gradient of rho through the boundary does") could say that n . grad rho = 0 on the boundary. **Rejected.** Unchanged text, correct as written.
- The reviewer could not see the drawings; it read their labels in the guard report. A scan of the built HTML and text editions of all thirteen pages of this realignment (item 11 of the guard report, added after round 2) found QTAIM only where it names Bader's published theory, the C library and its identifiers, the file standard QTAIM-WFX-3.0, the project itself (the description of the conventions page), and URL paths (the repository links, the site paths and the data host).
- **What the reviewer could not check:** it cannot open links or run commands, so it did not follow links, build the page, open the drawings (elided in its package) or run the Lean proofs (it saw statement excerpts); it checks numbers only against the data in the package, which holds the page's own text and no archived calculations. The guard report supplied the mechanical checks (XML, build, links, spelling, joined words).

## Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items

- **Why:** the maintainer decided on 2026-12-11 that no review waits for another reviewer; the items below were flagged as carrying new or changed mathematics, a statement of the determination theorem, or a statement about a Lean result, and are read once more by the Wolfram AI (`LLMSynthesize` with model gpt-5-mini, through the review server).
- **How:** the page's full-review prompt, with a focus section that names the flagged items, and the Lean sources (`SelectorDetermination.lean`, `BasinIntFlow.lean`, `BasinsPartition.lean`) verbatim in the package, so that the reviewer checks the page against the Lean text itself and not against a summary.
- **Flagged items:**
  - Section 9: the sentence that the variation produces the same surface-term expression for any fixed region and does not by itself single out a region, and that the regions are the basins of the gradient flow of a selector field, fixed up to a set of zero volume under the hypotheses of the glossary (the determination theorem).
  - Section 12 and section 14: the sentence that the action does not choose the regions and that the selector postulate is a separate postulate; the table row on balance laws for any region; the last paragraph of section 14 (the surface rests on the selector postulate, which is not derived from the action).
- **Reads:** 1. **Final verdict:** PASS (no blocking finding). **sha256 of the page the final read saw:** `b6f926023961bd962b4cf75f575e4c8b2a917068f8a37f653dd1d9c975075970`.
- **Findings and dispositions:**
  - Read 1, finding 1 (NOTE): the section 9 sentence is correct: the surface term of the first variation is the same expression, one half of the surface integral of the variation of the conjugate function times the normal derivative of the function, for any fixed region, and the determination statement matches the Lean theorems (ae_mem_iff_mem_basin, j0_atom_determined) and the glossary; it offered a longer wording that names the closure condition. **Rejected.** The page's sentence is the short form, and the glossary entry that it links gives the hypotheses; the longer wording would repeat the glossary and fall behind it.
  - Read 1, finding 2 (NOTE): the section 12 sentence agrees with the register and does not say that the action defines the atoms; it offered a version that writes J0 and refers to the postulates register. **Rejected.** The register is a file of the repository and not a page of the site, and the sentence already names the postulate and the field.
  - Read 1, finding 3 (NOTE): the table row and the section 14 sentence are consistent with the register and avoid implying that the action selects atoms; it offered a cross-reference to the postulates register. **Rejected.** As for finding 2.
  - Read 1, finding 4 (NOTE): the writing rules and the naming standard are met in the changed text. **No change.** Confirmed.
  - Read 1, finding 5 (NOTE): the displayed mathematics in the changed passages is correct (the surface term of section 9, the cart bound of section 7) and no numeric token changed. **No change.** Confirmed.
- The reviewer read the Lean files as text (the determination theorems, the Tame hypothesis class, the coverage result) next to the page; the package named them. It found no overstatement of the determination theorem on this page.
- The page was edited again in answer to the Codex review; see the next section.
- **What the reviewer could not check:** it cannot open links or run commands, so it did not build the page, follow links, open the drawings (elided in its package) or run the Lean proofs; it read the Lean files as text, and it checks numbers only against the data in the package.

## Full review (2026-12-11): Codex gpt-6-astra ultra

- **Reviewer:** Codex (model gpt-6-astra, reasoning effort ultra), run read-only in a scratch copy of the review package. It is a model of a different family from the page's author and from the earlier reviewer of the page. The prompt is the full-review prompt of the page with a section that asks for an independent re-derivation of the mathematics, a check of the proof-status wording against the Lean sources, and a check of every citation; the package holds the page, its diff, the register, the glossary and the Lean files `SelectorDetermination.lean`, `BasinIntFlow.lean`, `BasinsPartition.lean` verbatim.
- **Reads:** 2. **Final verdict:** read 1 CHANGES REQUIRED; read 2 CHANGES REQUIRED, with three findings of mathematics (applied after the read) and two findings of style (headings; promotional wording) that are referred to the coordinator. **sha256 of the page the final read saw:** `097cdc6498615e7e90c1cdc4179191eae5a5751cc6945e072456820080f9cbd0`.
- **sha256 of the page after the edits that followed the read:** `9252ee926fda75c3e38b85911c209e77d41f062cdbb1cf163eb5af6e13068edc` (the edits are listed below).
- **Findings and dispositions:**
  - Read 1, finding 1 (BLOCKING): section 9, "For a piece of a molecule it does not": the surface term can vanish for a piece of a molecule, for example on a zero-flux surface of a real state, where the normal derivative of the density is twice psi times the normal derivative of psi. **Applied.** Right. The sentence now reads "For a piece of a molecule it need not vanish."
  - Read 1, finding 2 (BLOCKING): headings such as "One Move Worth Owning" and "What One Move Buys" are metaphorical and conflict with the rule against clever headings; it proposed plain headings and a plain title. **Referred to the coordinator.** The headings carry the essay's thesis: section 1 defines "the move" (vary the unknown a little and keep the first order) and the title, in site.json, names it; the essay calls itself a tribute. The replacements proposed by the reviewer are given below, for the coordinator and the maintainer to decide: the title "The Calculus of Variations: Mechanics, Fields and Control"; "1. The First Variation"; "3. Deriving the Euler-Lagrange Equation"; "6. Noether's Theorem and Conservation Laws"; "12. Variational Problems and Their Equations"; and, for subsections, "Euler-Lagrange as a control problem" and "Computational cost".
  - Read 1, finding 3 (NOTE): section 8, "but grows without bound from the other side": the slope tends to minus infinity there. **Applied.** The sentence now says "tends to minus infinity from the other side".
  - Read 2, finding 1 (BLOCKING): section 8, the heading "The costate is the slope of the value" contradicts the convention derived below it, in which the costate is minus the gradient of the value function. **Applied after the read.** The heading now reads "The costate is the negative gradient of the value function".
  - Read 2, finding 2 (BLOCKING): section 5, "The bob moves with speed l times the angular velocity": a speed is nonnegative. **Applied after the read.** The speed is written with the absolute value of the angular velocity.
  - Read 2, finding 3 (BLOCKING): section 7, "If sigma is zero only at isolated moments, the control jumps between its limits": an isolated zero need not change the sign of sigma, as for (t - 1)^2. **Applied after the read.** The sentence now reads "If sigma vanishes only at isolated times, the control takes a limiting value almost everywhere and switches when sigma changes sign: bang-bang control."
  - Read 2, finding 4 (BLOCKING): the clever headings remain, with "Euler-Lagrange is inside" and "The price" besides those of read 1. **Referred to the coordinator.** As for read 1, finding 2.
  - Read 2, finding 5 (BLOCKING): the opening and section 1 are promotional ("one of the best answers there is", "the return is large"); it proposed a neutral opening paragraph, two plain sentences for section 1 and a plain description for the metadata. **Referred to the coordinator.** The opening and the tribute framing are the maintainer's voice (the page calls itself a tribute). The reviewer proposed, for the opening paragraph, "How does the calculus of variations lead to equations of motion, conservation laws and conditions for optimal control? This tutorial derives the Euler-Lagrange equation and applies it to mechanics, Noether's theorem, optimal control and one-electron fields."; for the first two sentences of the second paragraph of section 1, "The method gives the shape of the fastest slide, Newton's second law, conservation laws associated with symmetries, and the Schrodinger equation."; and for the metadata description, "A tutorial on the calculus of variations, from the brachistochrone to mechanics, Noether's theorem, optimal control and the Schrodinger field, with derivations and exercises." They can be taken over if the maintainer wishes.
- The reviewer re-derived, independently of the page: the first variation of section 9 (the bulk term and the surface term of one half of the integral of the variation of the conjugate function times the normal derivative of the function), with the observation that a vanishing normal derivative of the density does not make the normal derivative of the function vanish in general; the determination theorem in both directions from the Lean hypotheses (Tame, invariance, coverage) and the J0 coverage hypotheses; the value function W of section 8 on both sides of the switching curve; the cart bound, which gives t_f at least 2; Euler-Lagrange, Beltrami, the cycloid, Noether, Hamilton-Jacobi and the transversality signs; the quartic and the oscillator examples; and all eight exercise answers, with the descent-time ratio 1.185447... and 100^6 = 10^12.
- The reviewer found no incorrect bibliography entry among the eighteen, with high confidence on the supplied metadata (it notes omitted volumes and page ranges, which are incompleteness and not errors), and confirmed the date and age given for Lagrange's letter; all eighteen provenance tags are [record].
- After read 2 the three findings of mathematics were applied. No third Codex read was run: the findings that remained were the two of style, which are referred to the coordinator, and the Codex usage limit was reached later that evening (exit code 75, "try again at Dec 18th, 2026 10:23 PM"; Codex is not retried before 2026-12-18 22:23). The next section records a read by the Wolfram AI of the three edits that followed read 2.
- **What the reviewer could not check:** it cannot open links, so it checks citations from its own knowledge and says how sure it is; it ran no Lean checker and no build, so it read the Lean files as text; it checks numbers only against the data in the package.

## Read in place of the Codex round that could not run (2026-12-11): Wolfram AI, gpt-5.4, focused on the changes since the last reader

- **Why:** No third Codex read of this essay was run (see the Codex section above for the two that were), and the Codex usage limit was reached later (exit code 75, "try again at Dec 18th, 2026 10:23 PM"; Codex is not retried before 2026-12-18 22:23). The three edits that followed Codex read 2 were therefore read by the Wolfram AI, focused on what changed since that read.
- **Reviewer and model:** the Wolfram AI (`LLMSynthesize`, through the review server), model gpt-5.4. The model was gpt-5.4 (a stronger model than gpt-5-mini, chosen on 2026-12-11); the run needed no fallback to gpt-5-mini.
- **Package:** the page's final text (text view and markup with the drawings elided), the version that its last reader saw (the page as Codex read 2 saw it; sha256 `097cdc6498615e7e90c1cdc4179191eae5a5751cc6945e072456820080f9cbd0`), the differences, the register, the glossary and the Lean files `SelectorDetermination.lean`, `BasinIntFlow.lean`, `BasinsPartition.lean` verbatim. It holds no earlier review record, so that the read is independent, and no person's name, e-mail address or path under a home directory (checked by a search before the submission).
- **What changed since the last reader, as the reviewer was told:**
  - The speed of the pendulum bob is written l|phi dot| (it was l phi dot).
  - The sentence on a Hamiltonian that depends on the control only through a term sigma u, with |u| at most 1: if sigma vanishes only at isolated times, the control takes a limiting value almost everywhere and switches when sigma changes sign, which is bang-bang control.
  - The heading of the section on the costate says that the costate is the negative gradient of the value function (it said the slope of the value).
- **Reads:** 1. **Final verdict:** CHANGES REQUIRED as the reviewer labeled it, from one finding that I judged a preference of style and did not apply; the three edits themselves were confirmed correct. **sha256 of the page the final read saw:** `9252ee926fda75c3e38b85911c209e77d41f062cdbb1cf163eb5af6e13068edc`.
- **Findings and dispositions:**
  - Read 1, finding 1 (BLOCKING): the speed of the bob: the reviewer states that the magnitude l|phi dot| is physically and mathematically correct, but prefers the signed shorthand of the earlier text, because the Lagrangian below uses phi dot squared and the modulus adds a symbol that the paragraph does not use; it proposed "The bob moves with angular rate phi dot, so its speed has magnitude l|phi dot|, and it sits a height l cos phi below the pivot." **Not applied.** Not an error of mathematics, a number or a citation: the reviewer concedes that the modulus is correct, and its own wording also gives the speed as l|phi dot|. Codex read 2 found the signed form wrong for a speed, which is nonnegative, and that is why the modulus was added. The sentence is the maintainer's voice and both readings agree on the mathematics, so the page keeps the short form with the modulus; the reviewer's wording is an alternative if the maintainer prefers it.
  - Read 1, finding 2 (NOTE): the sentence that says what the costate means could name the sign, p = minus the partial derivative of W in x, which the reviewer confirms is the right sign. **No change.** The line above the sentence already says "with p = -dW/dx", so the sign stands in the section.
- The reviewer derived, from the conventions that the essay sets up (the cost J = Phi + the integral of l, H = p f - l, the equation dW/dt + min over u of [l + dW/dx f] = 0 and so dW/dt = max over u of H(x, -dW/dx, u, t)), that the costate is p = -dW/dx, that its equation is p dot = -dH/dx and that p at the final time is -dPhi/dx, so that the new heading is correct and the section agrees with it; and it found the bang-bang sentence correct (the maximum is at u = +1 for sigma > 0 and u = -1 for sigma < 0; at isolated zeros the control equals an endpoint almost everywhere and may switch where the sign changes; the sentence on a stretch where sigma stays zero still fits). It found the numeric tokens identical and no citation changed, and no sentence that says that the action defines the atoms or claims a general impossibility theorem.
- The essay's title and its other headings, which Codex read 2 flagged as metaphorical and which are referred to the coordinator, were not part of this read, and the Codex verdict CHANGES REQUIRED of that read stands on them.
- **What the reviewer could not check:** it cannot open links or run commands, so it did not build the page, follow links, open the drawings (elided in its package) or run the Lean proofs; it read the Lean files as text, and it checks numbers only against the data in the package.

## Focused read of the edits of 2026-12-11: Wolfram AI, gpt-5.4

- **Why:** On 2026-12-11 the maintainer accepted two edits before the merge: the integrated Lagrangian is set upright, as AGENTS.md has it (CONVENTIONS.md on the development branch now says "upright (roman)"), and the variations essay has a plainer title and plainer headings. One read of the Wolfram AI covered the edits of the three pages that they touch (iqa-model, conventions and essay-variations-first).
- **Reviewer and model:** the Wolfram AI (`LLMSynthesize`, through the review server), model gpt-5.4; the run needed no fallback to gpt-5-mini.
- **Package:** the markup differences of the three pages against the committed versions, the pages after the edit (iqa-model and conventions as markup with the drawings elided, the essay as text), the entry of the essay in site.json, the notation rule of AGENTS.md and of CONVENTIONS.md, the register and the glossary; no earlier review record and no person's name, e-mail address or path under a home directory (checked by a search before the submission).
- **The edit of this page, as the reviewer was told:**
  - The title of the page (h1, the source title element, which carries the site suffix, and site.json) is "The Calculus of Variations, from Euler–Lagrange to Open Atoms"; "1. One Move Worth Owning" is "1. The Variational Principle"; "12. What One Move Buys" is "12. What the Principle Gives"; nothing else changed; the card is unchanged.
- **Reads:** 1. **Final verdict:** PASS (no blocking finding). **sha256 of the page the read saw:** `bb0ae8b134288e5fa6a1207df3d12867c29033216b8d87fef3fd74b984c7b3ef`.
- **Findings and dispositions:**
  - Read 1, finding 1 (NOTE): after the change of the heading of section 1, the body still uses "the move" as a teaching phrase; the reviewer says that it is still true and not confusing, and lists it only as a note. **No change.** The reviewer proposes no replacement; the instruction was to change no other text.
  - Read 1, finding 2 (NOTE): in the text view the callout "What to bring, and what to expect" runs its label into its sentence; the reviewer takes it for an artifact of the text extraction and proposes a full stop and a space. **No change.** It is an artifact of my text view: the markup is the site's standard bold label followed by a span, which the style sheet separates, and the callout is not part of the edit.
- **What the reviewer checked and found correct:** that the title element reads "The Calculus of Variations, from Euler–Lagrange to Open Atoms · AIM" and the h1 and the title in the entry of site.json read without the suffix, that headings 1 and 12 read as stated and the numbering is unchanged, that the diff shows only these edits, that the card is still true, and that the new title and headings follow the writing rules (plain, American English, no rhetorical question, no clever heading, names rather than codes); it found no sentence made false by the change, and found that the body's use of "the move" is still true.
- **What the reviewer could not check:** it cannot open links or run commands, so it did not build the page, follow links or open the drawings (elided in its package); it could not open site.json itself and read the entry in the package instead; it checks hashes only against the file of the package.

Maintainer, 2026-12-12: accepted the plainer opening ("Which equations of physics and chemistry follow from making one
quantity stationary? ..."), the headings "3. Deriving the Euler–Lagrange Equation", "6. Noether’s Theorem: Symmetries
and Conservation Laws", "The Euler–Lagrange equation as a special case" and "The curse of dimensionality", and the
card "A tutorial: ...". These answer the Codex findings on headings and promotional wording; no other text changed.

## Full review (2026-12-12): Wolfram AI gpt-5.4

- **Reader:** an AI reviewer (gpt-5.4 through Wolfram AI Access, `LLMSynthesize`, run on the maintainer's review server), a different model family from the author's; not a human. Round 1 is a full read of the page as committed; round 2 is a focused read of the changes made after round 1.
- **Package of round 1:** the page as text, the five TikZ sources of the drawings, the rules (writing, site, notation, proof status), the list of the 67 statements that may be called proved in Lean, and the register of postulates. Package of round 2: the page as text, the changes, the notes on round 1, the title and card of the page as the site configuration has them (the first package lacked them), and numerical checks of the minimum-time cart.
- **Round 1** (page sha256 `1ab455dd6272c02d6b598dc6888907de72d673471e8de223809151895e55f4d3`; verdict CHANGES REQUIRED, 4 blocking and 2 minor findings). Re-derived and correct: sections 3 to 13 (the Euler-Lagrange derivation, the shortest path, the brachistochrone and its ratio 1.185, Newton's law and the pendulum, Noether's theorem, the Pontryagin conditions and the cart with its costate, the Bellman step, the Hamilton-Jacobi-Bellman equation and the costate as the negative gradient, the field variation, the phase current, the control of a wave function, the model energy and the oscillator action) and exercises 1 to 7.
  - Finding 1 (blocking): "If an end is left free ... ∂F/∂y′ = 0" holds for a free end value at a fixed end position. **Disposition:** real; applied. The sentence now says so and adds that an end that may also move brings further terms.
  - Finding 2 (blocking): the maximum condition changes variable from u to the velocity without saying so. **Disposition:** the earlier text had defined the velocity case (u = q̇, H = pu − L) and was correct; applied as a clarification: the sentence now states ∂²H/∂u² ≤ 0 and then ∂²L/∂q̇² ≥ 0 in the velocity case.
  - Finding 3 (blocking): the slope of the value function near the switching curve "names the wrong side". **Disposition:** the preparer's derivation and the reader's own limits give zero from the side x > v²/2 and minus infinity from the side x < v²/2 on the branch v < 0, which is what the old sentence said ("the other side"). The sentence was not wrong; it now names the side x < v²/2. The reader confirmed in round 2 that the old sentence was already correct.
  - Finding 4 (blocking): exercise 8 gives the wrong first arc. **Disposition:** the answer is right (the first arc lasts 1 + √½, the second √½, total 1 + √2); the alternative split 1 − √½, √½ sums to 1 and needs a negative second arc. The answer is unchanged; a clause now says where the first arc ends (the cart stops, turns back and reaches the lower branch of the switching curve with velocity −s). The finding was put to the reader as a step-by-step question; the reader ruled that the answer is right.
  - Finding 5 (minor): "The bob moves with speed l|φ̇|". **Disposition:** no change; the reader's finding and its round-2 ruling agree that it is correct as written.
  - Finding 6 (minor): the callout label runs into its sentence in the text view. **Disposition:** an artifact of the text view (the callout is a grid whose label and sentence are separate items); a space was added between them in the markup of both callouts, with no change on the page.
  - Earlier open points: the two plain-wording points were applied as the earlier reader proposed (section 1 now opens with "The method gives the shape of the fastest slide, Newton’s second law, conservation laws associated with symmetries, and the Schrödinger equation."; the description now reads "A tutorial on the calculus of variations, from the brachistochrone to mechanics, Noether’s theorem, optimal control and the Schrödinger field, with derivations and exercises."); the card was supplied to the reader.
- **Round 2** (page sha256 `571ee26f37419295d28c885744d70d0eea29d84c72a1be88c08d33a1811e1250`; verdict PASS, no finding). The reader re-derived the free-end condition, the maximum condition, both one-sided slopes, the two-arc solution of exercise 8 and the speed of the bob, and found the changed text correct. It ruled that findings 3 and 4 of round 1 were mistaken and that the page was right; it found the maintainer's edit of 2026-12-12 (the lede, the four headings and the card) consistent with the page and the rules. No finding was rejected on the preparer's judgment alone: findings 3 and 4 went to the reader as questions.
- **Preparer's own checks:** the free-end and maximum-condition statements were checked by hand. The three points about the minimum-time cart (the slope of the value function on both sides of the switching curve, exercise 8, and the value function against the Hamilton-Jacobi-Bellman equation) were also checked numerically (`DATA-cart-check.txt` of the round-2 package: both roots of the switching equation, the end state of each split, the one-sided slopes at eps down to 1e-8, and the Hamilton-Jacobi-Bellman residual at eight points, each below 2e-10 in absolute value with the formula of its own side).
- **Not checked by the reader:** the links (background, glossary and other pages), the drawings as drawings and the bibliographic data of the eighteen references (checked in earlier reads, above); none of them is central to the mathematics.
- **For the coordinator, not changed:** section 14 writes "(page currently in review)" after the title of another page, and its row 8 labels the Dirac page "The Dirac boundary problem", an old title of that page.
- **Confirmatory read c1** (page sha256 `571ee26f37419295d28c885744d70d0eea29d84c72a1be88c08d33a1811e1250`; verdict PASS, no finding). The text of the earlier reads showed script, fraktur and double-struck letters as plain letters, so the reader repeated the check of the changes with the faces visible and answered whether any two objects share a letter or one object changes face, and whether the notation rule holds: no clash and no break. The text had not changed since round 2.
- **Status:** passed. The text read in the confirmatory read is the committed text.
