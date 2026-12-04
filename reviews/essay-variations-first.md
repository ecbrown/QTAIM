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
- Checked against `/home/ecbrown/src/au4-scratch`: PBE (`dft/au4_x2c_au4.h5`) has 8 spacings below 1e-10 hartree among 24 valence levels, including the active pair. Average-of-configuration runs: final gradients 7.96e-8 (`x2c_serial`), 7.09e-8 (`x2c`), 7.32e-8 (`fix_scf`); no valence spacing below 1e-6. SA-GASSCF converged after 0 macro iterations. Geometry (six edges 2.7500 A), basis, `.X2C .NOAMFI`, 312 closed plus 4 electrons in 8 spinors match the inputs.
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

Checked against `IAS_CONTROL_HANDOFF.md` ("Au4 SA-GASSCF X2C is NOT usable") and the DIRAC files in `/home/ecbrown/src/au4-scratch`.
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
