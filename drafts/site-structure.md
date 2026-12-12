# Site structure for 1.11.0: a draft

*Draft of 2026-12-11 for item 6 of [STATE.md](../STATE.md). Written by the agent that wrote the selector and action pages. Updated the same day for the maintainer's decisions on the sections, the nine pages and the naming (parts 2, 5, 6 and 9). Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access, four rounds: CHANGES REQUIRED, no round passed; second read of the final text: PASS, no blocking finding; see part 11. Nothing here has been applied: `site.json`, `tools/`, `site/` and `docs/` are unchanged.*

This draft proposes the section order, the section and front-page texts, and a home for every page, so that the site tells the one message of `AGENTS.md` in the order the maintainer gave: the calculation gives the fields; the action gives balance laws for every region; the selector determines the atoms; AIM is what is computed on them; then spacetime. It was checked by building the preview from a candidate `site.json` in a scratch copy of the tree (12 sections, 109 pages, 0 problems). The candidate is not committed.

**Counts.** `site.json` at `dev-1.11.0` (`d21cc82`) registers 98 pages, not 99; every slug is unique. Nine articles in `site/articles` are unregistered and come in as the maintainer decided on 2026-12-11: five under the examples section `climb`, two in Reference (`bg-div-grad-curl`, `bg-eigenvalues-inertia`), one in Questions (`qa-lean`) and one in Essays (`essay-bader-woodward-hoffmann`). The two new pages bring the total to 109.

## 1. Where the texts live

| Text | Where | Notes |
|---|---|---|
| Front-page hero, the three spacetime cards, the water-graph copy, the "Explore the site" heading, the footer | `site/index.template.html` | Static HTML. |
| Heading of the start path, "From density to a regional action" | `tools/build_site.py`, `landing()` | Hard-coded. |
| Entries of the start path | `site.json` `start`, with each page's `label` and `card` | `landing()` reads `page["label"]` directly for each start entry it emits, so every page in `start` needs a `label` before it passes. A start entry is emitted only if the page is live and its review status is `passed`. |
| Section grid on the front page | `site.json` `navigation`, with each section's `nav` and `card` | Order of `navigation` is the order shown. |
| Section page | `site.json` `sections`: `eyebrow`, `title`, `lede`, `card`, `related`, `reading` groups (`id`, `title`, `text`, `pages`) | Plain text, HTML-escaped: no markup. A group may list any page; the page need not belong to the section. |
| Group headings "Articles", "More reviewed articles", "Related reading", "Working papers in review" | `tools/build_site.py`, `build_sections()` | Hard-coded. |
| Order of the text edition | `tools/build_text_site.py`, `_reading_paths()` | Today it puts the section id `research` first and orders its groups by the ids `critical-points`, `moving-basins`, `dirac-selector`, `chemical-lagrangian`; part 8, item 3 proposes to drop that rule, so that the text edition follows the section order. The "What's New" anchor is the first group of the section id `new`. |
| Library fragment | `site/library.fragment.html` | Included when the section id is `library`. |
| Redirect stubs and fallback links | `tools/build_site.py`, `main()`, `rebare()` and `check_rel_page()` | `main()` writes `commentary/` and `climb/` stubs when no section has that slug. An artifact link (`https://claude.ai/artifact/...`) to a page that is not live falls back to `../ladder/#in-review` (`rebare()`). A relative link `../slug/` to a page that is neither live nor a section is replaced by an "in review" span (`check_rel_page()`). |

## 2. Sections, in navigation order

Pages and sections both write `<slug>/index.html`, so a section slug must differ from every page slug. The new pages `selector` and `action-balance` rule out section slugs of those names; the proposal uses `atoms` and `action`. A script checked all 12 section slugs against all 109 page slugs.

**Decided by the maintainer, 2026-12-11.** All twelve sections are kept for 1.11, with no folding and no change of ids. "Quaestiones" becomes "Questions", in the title and in the navigation label.

The ids and slugs of the surviving sections are unchanged (`research`, `climb` with slug `ladder`, `zoo`, `library`, `background`, `questions`, `essays`, `new`), so the links `../research/`, `../ladder/`, `../library/` and `../questions/` keep working, and no change to `build_site.py` is needed for `sid == "library"` or `"climb"`.

| Order | id | slug | nav | title | Change |
|---|---|---|---|---|---|
| 1 | `calculation` | `calculation` | Calculation | The calculation | new |
| 2 | `action` | `action` | Action | The action and its balance laws | new |
| 3 | `atoms` | `atoms` | Selector and atoms | The selector and the atoms | new |
| 4 | `properties` | `properties` | Atomic properties | The atoms and their properties | new |
| 5 | `research` | `research` | Spacetime | Spacetime | text rewritten; is step 5 |
| 6 | `climb` | `ladder` | Examples | Worked examples and benchmarks | renamed; takes five of the nine pages |
| 7 | `zoo` | `zoo` | Zoo | Zoo | kept |
| 8 | `library` | `library` | Library | Library | kept |
| 9 | `background` | `background` | Reference | Reference | renamed Reference; takes the glossary and two of the nine pages |
| 10 | `questions` | `questions` | Questions | Questions | kept; "Quaestiones" becomes "Questions" (decided); takes `qa-lean` |
| 11 | `essays` | `essays` | Essays | Essays | kept; takes `essay-bader-woodward-hoffmann` |
| 12 | `new` | `new` | What’s New | What’s New in AIM | kept; rewrite at the release |

Retired: `introduction` ("Foundations": `bo-spine`, `lchem`) and `iqa` (`iqa-model`, `tutorial-punctured-basin`). Their pages move as the table in part 5 shows.

Five steps follow the argument; the others are not steps. The reasons for the homes of the pages are: a research or working page goes to the step its argument belongs to; the genre sections keep their genres (tutorials and the glossary in Reference, question-and-answer pages in Questions, essays in Essays, examples in Examples) and reading groups bring them into the steps where a reader needs them. The maintainer's placement of four of the nine unregistered articles follows the same rule.

## 3. Front page

Replace the static text of `site/index.template.html` as follows. The page opening is a neutral question; the lede states the message in four sentences.

**Hero.**

- eyebrow: Atoms in Molecules (unchanged)
- h1: What defines an atom in a molecule?
- lede: A calculation supplies the fields. The action gives balance laws that hold for every region. A selector field, the electron number density in the rest frame of the nuclei, determines the atoms as the basins of its gradient flow. Atomic properties are integrals over those atoms, and the same construction follows them into spacetime.

**Start path.** The heading proposed for the start path, set in `landing()` (part 8, item 2; today the code has "From density to a regional action"): "Start here". `start` in `site.json`, in the order of the argument, each with a `label` and a `card` (a page that is not yet passed is left out of the public build):

1. `bg-schrodinger-dirac`, label "Schrödinger and Dirac", card "The two equations that give the state, the density and current each supplies, and what changes for the atom." (needs a `label`)
2. `action-balance`, label "The action and its balance laws".
3. `selector`, label "The selector and the atoms".
4. `atlas-tetrahedrane`, label "An atlas of a molecular graph", card "The critical points, bond paths, interatomic surfaces and atomic properties of tetrahedrane, with a rotatable molecular graph." (needs a `label`)
5. `flagship-h2p-hdp`, label and card unchanged.

**Spacetime block** (step 5). Heading: "Atoms in spacetime". The first card keeps its text. The second and third cards read:

- Moving boundaries. What changes as a basin moves? The balance laws of the action hold for every region, so they hold for a region that moves. The current relative to the moving surface, with any volume source, gives the change of the basin population. The research program extends this accounting to Dirac matter, quantum nuclei and the electromagnetic field. Link: Read the moving-basin program (`research/#moving-basins`).
- The full action. What belongs in the regional action? The action fixes the fields and the balance laws, not the regions. The target is a balance in which Dirac matter, quantum nuclei and the electromagnetic field contribute on the same state and basin. Links: The action and its balance laws (`action-balance/`), Follow the terms (`lchem/`), Check what has been computed (`qa-coverage-lchem/`).

**Water-graph block.** Eyebrow: Atoms from a selector. Heading: A molecular graph, built from the density. First paragraph: In a nonrelativistic calculation the electron density is the selector field. Its maxima are the attractors, its gradient paths run between its critical points, and the basins of the attractors are the atoms. Rotate the water graph, toggle its layers, or select a critical point to inspect its values. The second paragraph (the provenance of the scene) is unchanged.

**Section grid.** Heading: The sections in order. Add one paragraph above the grid: The first five sections follow the argument from the calculation to the atoms and their motion. The others hold worked examples, the DIRAC Zoo, the library, reference material, questions and essays. The grid itself is built from `navigation`, so the new order and the section cards of part 4 appear without further change.

The footer is unchanged.

## 4. Section texts

These replace the `sections` array of `site.json`. Every `related` entry is an id in the list. The text fields are plain text.

### 1. The calculation

| Field | Text |
|---|---|
| id, slug | `calculation`, `calculation` |
| nav | Calculation |
| eyebrow | Step 1 · The state and its fields |
| title | The calculation |
| lede | An analysis of atoms in molecules starts from a state that a quantum-chemistry program has computed. The program knows nothing about atoms. It supplies a wavefunction and the fields derived from it: the electron density, the density matrices and, for Dirac electrons, the electron number density J⁰. The pages here describe what the program provides and how the analysis makes sure that it uses the state the program reports. |
| card | The state a program computes, the fields derived from it, and the files that carry them to the analysis. |
| related | `action`, `atoms`, `zoo`, `library` |

Reading groups, in order. A page marked with an asterisk has another home section and is listed here as well.

1. **The equations and the fields** (`equations-and-fields`) Schrödinger’s and Dirac’s equations give the state. The electron density, the one-particle density matrix and the number density J⁰ are derived from it.
   - `bg-schrodinger-dirac` *
   - `bg-integrating-out` *
   - `bg-rdm-cumulant` *
2. **Which state is analyzed** (`which-state`) A single determinant and a correlated state give different densities and density matrices, and the analysis has to say which one it uses.
   - `qa-rhf-dissociation` *
3. **Basis sets** (`basis-sets`) The density is evaluated from the primitives of a finite basis. Exponential-type and Gaussian sets are compared for the atoms they produce.
   - `research-jensen-gto-vs-eto`
4. **What programs provide** (`program-output`) The DIRAC Zoo shows calculations from one program with their archived wavefunctions. The wavefunction standard lists the inputs the library reads.
   - `zoo/dirac` *
   - `wfx-standard` *

### 2. The action and its balance laws

| Field | Text |
|---|---|
| id, slug | `action`, `action` |
| nav | Action |
| eyebrow | Step 2 · Balance laws |
| title | The action and its balance laws |
| lede | The principle of stationary action gives the field equations and, through Noether’s theorem, balance laws for charge, momentum and energy that hold for every region of space. The laws count what crosses a boundary and do not say where the boundary lies. The pages here derive the laws, show what Bader took from the action and what it cannot supply, and collect the proofs that bear on it. |
| card | Balance laws for every region, the variation of an open region, and what the action leaves undecided. |
| related | `calculation`, `atoms`, `background`, `essays` |

Reading groups, in order. A page marked with an asterisk has another home section and is listed here as well.

1. **Balance laws for every region** (`balance-laws`) Each balance law holds at a point and, integrated, for any region with its surface terms. Start with the page on the action and its balance laws.
   - `action-balance`
   - `qa-virial` *
   - `research-ga-multivector-stress`
   - `research-horizon-ehrenfest-stress`
2. **Bader’s use of the action** (`bader-action`) Bader applied Schwinger’s principle to a region of space. These pages follow the variation of an open region step by step and show which of its steps are choices.
   - `bg-calculus-of-variations` *
   - `bo-spine`
   - `qa-zero-flux` *
   - `essay-variations-first` *
   - `essay-table-method` *
3. **What the action leaves open** (`what-the-action-leaves-open`) The first-order Dirac Lagrangian vanishes on solutions, a divergence can be added to any density without changing the equations, and in the models tried the second variation takes both signs. The first two facts leave the choice of region open.
   - `research-dirac-surfaces`
   - `commentary-cioslowski-dirac`
   - `commentary-anderson-ayers-divergence`
   - `research-second-variation`
   - `qa-q041-higher-variations` *
4. **The chemical Lagrangian** (`chemical-lagrangian`) ℒchem collects the terms of a chemical model. The research target is a balance of every term on a common state and basin.
   - `lchem`
   - `qa-where-is-potential` *
   - `qa-coverage-lchem` *
   - `essay-outside-lchem` *
   - `research-lagrangian-ga44`
   - `research-beyond-dyadics-ga44`

### 3. The selector and the atoms

| Field | Text |
|---|---|
| id, slug | `atoms`, `atoms` |
| nav | Selector and atoms |
| eyebrow | Step 3 · Which field cuts space |
| title | The selector and the atoms |
| lede | A selector is a field built from the state whose gradient flow cuts space into basins, and the atoms are those basins. For a Dirac–Maxwell system the selector postulate takes the electron number density in the rest frame of the nuclei. For the nonrelativistic electron density the rule gives Bader’s atoms. The pages here state the rule, set out what Lean checks about it, and compare the other candidate fields. |
| card | The rule that atoms are the basins of a selector field, the selector postulate, what Lean checks and what is not proved, and the candidate fields compared. |
| related | `action`, `properties`, `questions`, `background` |

Reading groups, in order. A page marked with an asterisk has another home section and is listed here as well.

1. **The rule and the postulate** (`rule`) Start with the page on the selector and the atoms. The page on gradient flows develops paths, attractors and basins from calculus.
   - `selector`
   - `bg-gradient-flows` *
2. **Candidate fields compared** (`candidates`) Other fields built from the Dirac spinor give other partitions. These pages compare them in calculations and ask which requirements each one meets.
   - `research-oneelec-surfaces`
   - `research-heavy-hydride-surfaces`
   - `qa-q021-boundary-laws` *
   - `research-open-system-definitions` *
   - `research-lchem-subsystem-horizons`
   - `research-horizon-dirac-compton-surface`
3. **What a proof can settle** (`proof`) Lean checks proofs of statements about the selector, and five of them are recorded as approved. This page sets out which kinds of claim a proof assistant can reach.
   - `qa-lean` *

### 4. The atoms and their properties

| Field | Text |
|---|---|
| id, slug | `properties`, `properties` |
| nav | Atomic properties |
| eyebrow | Step 4 · What is computed on the atoms |
| title | The atoms and their properties |
| lede | Once the basins are fixed, an atom’s share of a property is the integral of its density over the basin. The shares add up to the value for the molecule because the basins fill space without overlapping. The critical points of the selector field and the gradient paths between them form the molecular graph. The library reports how closely the shares add up, as computed. |
| card | The molecular graph, atomic populations, energies and moments, interacting quantum atoms, and how the numbers are checked. |
| related | `atoms`, `research`, `climb`, `library` |

Reading groups, in order. A page marked with an asterisk has another home section and is listed here as well.

1. **The molecular graph** (`graph`) Critical points and the gradient paths between them give the graph. The Poincaré–Hopf relation checks the inventory.
   - `bg-critical-points` *
   - `atlas-tetrahedrane`
   - `qa-q007-h2plus-bond-point` *
   - `qa-q048-certifying-critical-points` *
   - `research-certified-critical-points`
2. **Regional properties** (`regional-properties`) Read the boundary and equilibrium assumptions before applying kinetic or virial identities to an atomic basin.
   - `qa-virial` *
   - `tutorial-punctured-basin`
   - `iqa-model`
   - `bg-punctured-greens` *
3. **Properties in real systems** (`real-systems`) Atomic charges, group properties, localization and the effect of heat, computed for named molecules and crystals.
   - `qa-alkane-methyls` *
   - `qa-electron-localization-function` *
   - `qa-crystal-surfaces` *
   - `qa-heating-molecules` *
   - `qa-q044-three-basin-statistics` *
   - `research-horizon-elf-orbital-fock`
4. **Computing the integrals** (`computing`) Quadrature and Poisson solvers for diatomic molecules, and a model density with exact atomic surfaces for testing integration.
   - `research-duffy-toroidal`
   - `research-neumann-poisson`
   - `research-toy-lchem` *

### 5. Spacetime

| Field | Text |
|---|---|
| id, slug | `research`, `research` |
| nav | Spacetime |
| eyebrow | Step 5 · Atoms that move |
| title | Spacetime |
| lede | The balance laws hold for every region, so they hold for a region that moves. When the state changes in time the interatomic surfaces move, and the population of an atom follows the current relative to its surface. Following a spatial critical point through time gives a curve. A spacetime critical point requires the density to be stationary in all four directions. The region swept out by a moving surface is a third object. |
| card | Moving basins, spacetime critical points, and the balance for an atom whose surface moves. |
| related | `action`, `properties`, `climb`, `new`, `essays` |

Reading groups, in order. A page marked with an asterisk has another home section and is listed here as well.

1. **Transport across a moving surface** (`moving-basins`) Follow the critical curves and bracket birth and death events separately from zeros of the time derivative. To account for population in a moving basin, integrate the physical current relative to the surface, j · n − uₙ q, with any volume source.
   - `qa-q071-q088-moving-zero-flux` *
   - `research-spacetime-basin-balances`
   - `research-dirac-transport`
   - `flagship-h2p-hdp`
   - `research-moving-surface-control`
   - `research-bader-keith`
2. **Critical points in four dimensions** (`critical-points`) A smooth scalar at a critical event has a 4 × 4 Hessian whose rank and inertia are invariant under smooth invertible coordinate changes. The molecular tests exhibit isolated rank-four points. Model densities realize all five full-rank signatures and illustrate higher-order degeneracies of the spatial Hessian.
   - `research-spacetime-cp-tests`
   - `research-toy-spacetime`
   - `essay-qtaim-in-time` *
   - `essay-critical-points-particles` *
3. **Toward the full chemical Lagrangian** (`chemical-lagrangian`) The research target is a term-by-term balance for Dirac matter, quantum nuclei, and the electromagnetic field on the same state and basin. A molecular comparison of integrated relative current with independently resolved outgoing fragment charges is an open test.
   - `lchem` *
   - `research-horizon-noether-spacetime`
4. **The open atom as a dynamical system** (`open-atom`) A proposed model of an atom coupled to its surroundings, with the moving-basin dynamics still open.
   - `research-ga-graphics-reconstruction`

### 6. Worked examples and benchmarks

| Field | Text |
|---|---|
| id, slug | `climb`, `ladder` |
| nav | Examples |
| eyebrow | Molecules, periodic cells and model densities |
| title | Worked examples and benchmarks |
| lede | Each example states which density and Hamiltonian it uses. The calculations run from fixed-nucleus molecules through finite nuclear mass and quantum nuclei to time-dependent models, and controls with known answers test the integration. Further examples apply the atoms to functional groups, the chemical bond, correlated wavefunctions, a heavy-metal solid and the comparison of definitions of an open subsystem. |
| card | Reproducible examples that compare topology, basin integrals, field response and the effects of quantum nuclei, with controls of known answer. |
| related | `atoms`, `properties`, `research`, `library`, `background` |

Reading groups, in order. A page marked with an asterisk has another home section and is listed here as well.

1. **Clamped-nucleus molecules** (`fixed-nuclei`) Small molecular references with different basis families and correlation treatments.
   - `h2p-bo`
   - `hehp-bo`
   - `h2-bo`
   - `h3p-bo`
2. **Periodic density** (`periodic-density`) A crystalline example on a periodic cell, with its own topological index check.
   - `research-lih-rocksalt`
3. **Finite mass and quantum nuclei** (`nuclear-motion`) A conditional fixed-distance electron density, a rovibrational average, and a three-body density answer different questions.
   - `hdp-ground-state`
   - `hdp-mass-ramp`
   - `h2p-vibration`
   - `h2p-nonbo`
4. **Field response and time dependence** (`response`) These calculations use stated external fields, prepared states, or effective models.
   - `h2p-field`
   - `h2p-ab`
   - `h2p-sta`
   - `h4-explode`
5. **Analytic and manufactured controls** (`controls`) Known answers can expose integration and classification failures independently of a molecular solver.
   - `research-toy-lchem`
   - `toy-barrier-box`
   - `toy-double-delta`
   - `toy-morse`
6. **Functional groups and the chemical bond** (`bonds-and-groups`) The atoms give a functional group a precise region, the union of its basins, and give the chemical bond a definite meaning through the bond path and the forces on the nuclei.
   - `qa-functional-group`
   - `qa-why-bonds-form`
7. **Correlated wavefunctions and a heavy solid** (`correlated-and-solid`) A tensor-network wavefunction and an all-electron calculation of a heavy metal are each carried to the atoms and their critical points.
   - `research-dmrg-qtaim`
   - `research-gold-solid`
8. **Definitions of an open subsystem compared** (`definitions-compared`) Candidate definitions are derived and computed side by side in lithium hydride, HeH⁺ and water, and one exploratory example is retained.
   - `research-open-system-definitions`
   - `research-lchem-ga44-showcase`

### 7. Zoo

| Field | Text |
|---|---|
| id, slug | `zoo`, `zoo` |
| nav | Zoo |
| eyebrow | Computational examples, one case at a time |
| title | Zoo |
| lede | Browse named program examples with their input provenance, exported wavefunctions, density topology, basin properties, and numerical status. |
| card | A reproducible case catalogue linking each calculation to its molecular graph and AIM analysis. |
| related | `calculation`, `climb`, `properties`, `library` |

Reading groups, in order. A page marked with an asterisk has another home section and is listed here as well.

1. **DIRAC examples** (`dirac-examples`) Cases follow the documented DIRAC tutorial and test inventory. Open a case to inspect its available wavefunction, critical points, basin values, and stored result files.
   - `zoo/dirac`

### 8. Library

| Field | Text |
|---|---|
| id, slug | `library`, `library` |
| nav | Library |
| eyebrow | C17 and Wolfram Language 15 |
| title | Library |
| lede | Use the C library, the native Wolfram Language implementation, or the Wolfram binding to the C ABI. The conventions and wavefunction format guide describe the supported inputs and operations. |
| card | Find the API, the three implementation paths, and the conventions for reproducing numerical results. |
| related | `calculation`, `climb`, `background` |

Reading groups, in order. A page marked with an asterisk has another home section and is listed here as well.

1. **Technical reference** (`technical-reference`)
   - `conventions`
   - `wfx-standard`
   - `qa-coverage-lchem` *

### 9. Reference

| Field | Text |
|---|---|
| id, slug | `background`, `background` |
| nav | Reference |
| eyebrow | Glossary, mathematics and conventions |
| title | Reference |
| lede | The glossary defines the terms of the site in the order of the argument. The mathematical pages develop the calculus, vector calculus, linear algebra, density matrices, gradient flows and variational methods that the argument uses, beginning with first-year calculus. The conventions and the wavefunction standard fix the contracts of the library. |
| card | The glossary, the mathematics behind the argument, and the conventions of the library. |
| related | `calculation`, `action`, `atoms`, `library` |

Reading groups, in order. A page marked with an asterisk has another home section and is listed here as well.

1. **Glossary** (`glossary`)
   - `glossary`
2. **First-year calculus for chemists** (`calculus`) Three parts that count one electron, then the derivative and the fundamental theorem.
   - `bg-calc-sums`
   - `bg-calc-derivatives`
   - `bg-calc-fundamental`
3. **Mathematical methods** (`methods`) The gradient flow, the critical points, the variational calculus, the integrals, and the vector calculus and linear algebra that the argument rests on.
   - `bg-gradient-flows`
   - `bg-critical-points`
   - `bg-calculus-of-variations`
   - `bg-integrating-out`
   - `bg-completing-square`
   - `bg-punctured-greens`
   - `bg-rdm-cumulant`
   - `bg-schrodinger-dirac`
   - `bg-div-grad-curl`
   - `bg-eigenvalues-inertia`
4. **Conventions and inputs** (`contracts`)
   - `conventions` *
   - `wfx-standard` *
   - `qa-coverage-lchem` *

### 10. Questions

| Field | Text |
|---|---|
| id, slug | `questions`, `questions` |
| nav | Questions |
| eyebrow | Questions from the formulation of the theory |
| title | Questions |
| lede | Questions that shaped the theory, recast as short derivations and tests. Follow the assumptions as closely as the answer. |
| card | Worked questions on what defines an atom, what crosses its boundary, and what the available data can establish. |
| related | `atoms`, `action`, `research`, `background` |

Reading groups, in order. A page marked with an asterisk has another home section and is listed here as well.

1. **The definition of an atom** (`defines-the-atom`) Compare candidate selectors, and ask what the surface condition does and does not fix.
   - `qa-q021-boundary-laws`
   - `qa-zero-flux`
   - `qa-crystal-surfaces`
   - `qa-lean`
2. **What the action gives** (`what-the-action-gives`) Where the potential energy lives in the Lagrangian, what the virial theorem needs, and what the second and higher variations decide.
   - `qa-where-is-potential`
   - `qa-virial`
   - `qa-q041-higher-variations`
   - `qa-dyadic-half`
3. **Boundaries and motion** (`crosses-and-moves`) Account for what crosses a moving surface, and ask what heat does to the atoms.
   - `qa-q071-q088-moving-zero-flux`
   - `qa-heating-molecules`
   - `qa-q007-h2plus-bond-point`
4. **What the evidence fixes** (`evidence`) Ask which correlations are determined, how to certify a search, and what the formulation adds.
   - `qa-q044-three-basin-statistics`
   - `qa-q048-certifying-critical-points`
   - `qa-q020-what-is-new`
   - `qa-rhf-dissociation`
   - `qa-coverage-lchem`
5. **Atoms in real molecules** (`atoms-in-molecules`) Computed examples that answer a chemist’s question.
   - `qa-alkane-methyls`
   - `qa-electron-localization-function`
   - `qa-h2o-lcao-zero-ode`
   - `qa-particles-in-g`

### 11. Essays

| Field | Text |
|---|---|
| id, slug | `essays`, `essays` |
| nav | Essays |
| eyebrow | Perspectives on density topology |
| title | Essays |
| lede | Worked arguments and perspectives on subsystem variational principles, time-dependent density, and model choice. |
| card | Additional perspectives on density topology and quantum subsystems. |
| related | `atoms`, `research`, `action` |

Reading groups: none; the section lists its pages as "Articles" (unchanged).

### 12. What’s New in AIM

| Field | Text |
|---|---|
| id, slug | `new`, `new` |
| nav | What’s New |
| eyebrow | AIM 1.10.0 |
| title | What’s New in AIM |
| lede | The 1.10.0 library makes Biegler–König natural-flow integration the default for molecular basins in C. The DIRAC Zoo shows reviewed molecular graphs and density contours. |
| card | Natural-flow basin integration, recorded convergence diagnostics, and rotatable molecular graphs in the DIRAC Zoo. |
| related | `research`, `climb`, `library` |

Reading groups: keep the present groups of `new` (they name 1.10.0 items) and rewrite them at the release; see the open decisions.

The `new` section needs the release notes, which are the maintainer's to write. The eyebrow and lede above are the present 1.10.0 text. After the move, the pages its groups list keep their places by reading group; five of them (`research-oneelec-surfaces`, `research-ga-multivector-stress`, `research-dirac-transport`, `research-heavy-hydride-surfaces`, `flagship-h2p-hdp`) no longer have `new` as their home.

## 5. Page table

One home section per page. Counts by home: `calculation` 1, `action` 11, `atoms` 5, `properties` 7, `research` 9, `climb` 32, `zoo` 1, `library` 2, `background` 14, `questions` 20, `essays` 7, `new` 0; total 109.

| Page | Status | Was | Home | Also featured in |
|---|---|---|---|---|
| `research-jensen-gto-vs-eto` | in-review | `research` | `calculation` |  |
| `action-balance` | new, in review | new page | `action` |  |
| `lchem` | passed | `introduction` | `action` | `research` |
| `bo-spine` | passed | `introduction` | `action` |  |
| `research-dirac-surfaces` | passed | `research` | `action` |  |
| `research-second-variation` | passed | `research` | `action` |  |
| `commentary-cioslowski-dirac` | passed | `research` | `action` |  |
| `commentary-anderson-ayers-divergence` | passed | `research` | `action` |  |
| `research-ga-multivector-stress` | passed | `new` | `action` |  |
| `research-lagrangian-ga44` | in-review | `research` | `action` |  |
| `research-beyond-dyadics-ga44` | in-review | `research` | `action` |  |
| `research-horizon-ehrenfest-stress` | in-review | `research` | `action` |  |
| `selector` | new, in review | new page | `atoms` |  |
| `research-oneelec-surfaces` | passed | `new` | `atoms` |  |
| `research-heavy-hydride-surfaces` | passed | `new` | `atoms` |  |
| `research-lchem-subsystem-horizons` | in-review | `research` | `atoms` |  |
| `research-horizon-dirac-compton-surface` | in-review | `research` | `atoms` |  |
| `iqa-model` | passed | `iqa` | `properties` |  |
| `tutorial-punctured-basin` | passed | `iqa` | `properties` |  |
| `atlas-tetrahedrane` | passed | `background` | `properties` |  |
| `research-certified-critical-points` | in-review | `research` | `properties` |  |
| `research-horizon-elf-orbital-fock` | in-review | `research` | `properties` |  |
| `research-duffy-toroidal` | passed | `research` | `properties` |  |
| `research-neumann-poisson` | in-review | `research` | `properties` |  |
| `research-spacetime-cp-tests` | passed | `research` | `research` |  |
| `research-toy-spacetime` | passed | `research` | `research` |  |
| `research-spacetime-basin-balances` | in-review | `research` | `research` |  |
| `research-moving-surface-control` | in-review | `research` | `research` |  |
| `research-bader-keith` | in-review | `research` | `research` |  |
| `research-dirac-transport` | passed | `new` | `research` |  |
| `flagship-h2p-hdp` | passed | `new` | `research` |  |
| `research-horizon-noether-spacetime` | in-review | `research` | `research` |  |
| `research-ga-graphics-reconstruction` | passed | `research` | `research` |  |
| `h2p-bo` | passed | `climb` | `climb` |  |
| `hehp-bo` | passed | `climb` | `climb` |  |
| `h2-bo` | passed | `climb` | `climb` |  |
| `h3p-bo` | passed | `climb` | `climb` |  |
| `h2p-r` | passed | `climb` | `climb` |  |
| `h2p-field` | passed | `climb` | `climb` |  |
| `h2p-omega` | passed | `climb` | `climb` |  |
| `h2p-ab` | passed | `climb` | `climb` |  |
| `h2p-transition` | passed | `climb` | `climb` |  |
| `h2p-tunnelling` | passed | `climb` | `climb` |  |
| `h2p-vibration` | passed | `climb` | `climb` |  |
| `h2p-nonbo` | passed | `climb` | `climb` |  |
| `hdp-ground-state` | passed | `climb` | `climb` |  |
| `hdp-mass-ramp` | passed | `climb` | `climb` |  |
| `h2p-driven` | passed | `climb` | `climb` |  |
| `h2p-laser` | passed | `climb` | `climb` |  |
| `h2p-sta` | passed | `climb` | `climb` |  |
| `h4-explode` | passed | `climb` | `climb` |  |
| `toy-barrier-box` | passed | `climb` | `climb` |  |
| `toy-harmonic` | passed | `climb` | `climb` |  |
| `toy-double-delta` | passed | `climb` | `climb` |  |
| `toy-morse` | passed | `climb` | `climb` |  |
| `toy-free-electron` | passed | `climb` | `climb` |  |
| `toy-ab-ring` | passed | `climb` | `climb` |  |
| `research-toy-lchem` | in-review | `research` | `climb` | `properties` |
| `research-lih-rocksalt` | passed | `research` | `climb` |  |
| `research-lchem-ga44-showcase` | in-review | `research` | `climb` |  |
| `qa-functional-group` | to register | unregistered | `climb` |  |
| `qa-why-bonds-form` | to register | unregistered | `climb` |  |
| `research-dmrg-qtaim` | to register | unregistered | `climb` |  |
| `research-gold-solid` | to register | unregistered | `climb` |  |
| `research-open-system-definitions` | to register | unregistered | `climb` | `atoms` |
| `zoo/dirac` | passed | `zoo` | `zoo` | `calculation` |
| `conventions` | passed | `library` | `library` | `background` |
| `wfx-standard` | passed | `library` | `library` | `calculation`, `background` |
| `glossary` | passed | `background` | `background` |  |
| `bg-gradient-flows` | in-review | `background` | `background` | `atoms` |
| `bg-rdm-cumulant` | passed | `background` | `background` | `calculation` |
| `bg-critical-points` | passed | `background` | `background` | `properties` |
| `bg-punctured-greens` | passed | `background` | `background` | `properties` |
| `bg-completing-square` | passed | `background` | `background` |  |
| `bg-integrating-out` | passed | `background` | `background` | `calculation` |
| `bg-calculus-of-variations` | passed | `background` | `background` | `action` |
| `bg-schrodinger-dirac` | passed | `background` | `background` | `calculation` |
| `bg-calc-sums` | passed | `background` | `background` |  |
| `bg-calc-derivatives` | passed | `background` | `background` |  |
| `bg-calc-fundamental` | passed | `background` | `background` |  |
| `bg-div-grad-curl` | to register | unregistered | `background` |  |
| `bg-eigenvalues-inertia` | to register | unregistered | `background` |  |
| `qa-where-is-potential` | passed | `questions` | `questions` | `action` |
| `qa-zero-flux` | passed | `questions` | `questions` | `action` |
| `qa-virial` | passed | `questions` | `questions` | `action`, `properties` |
| `qa-rhf-dissociation` | passed | `questions` | `questions` | `calculation` |
| `qa-particles-in-g` | in-review | `questions` | `questions` |  |
| `qa-h2o-lcao-zero-ode` | in-review | `questions` | `questions` |  |
| `qa-alkane-methyls` | passed | `questions` | `questions` | `properties` |
| `qa-electron-localization-function` | passed | `questions` | `questions` | `properties` |
| `qa-dyadic-half` | passed | `questions` | `questions` |  |
| `qa-q044-three-basin-statistics` | passed | `questions` | `questions` | `properties` |
| `qa-q048-certifying-critical-points` | passed | `questions` | `questions` | `properties` |
| `qa-q071-q088-moving-zero-flux` | passed | `questions` | `questions` | `research` |
| `qa-q020-what-is-new` | passed | `questions` | `questions` |  |
| `qa-q041-higher-variations` | passed | `questions` | `questions` | `action` |
| `qa-q007-h2plus-bond-point` | passed | `questions` | `questions` | `properties` |
| `qa-q021-boundary-laws` | passed | `questions` | `questions` | `atoms` |
| `qa-crystal-surfaces` | passed | `questions` | `questions` | `properties` |
| `qa-coverage-lchem` | passed | `questions` | `questions` | `action`, `library`, `background` |
| `qa-heating-molecules` | passed | `questions` | `questions` | `properties` |
| `qa-lean` | to register | unregistered | `questions` | `atoms` |
| `essay-simplest-first` | passed | `essays` | `essays` |  |
| `essay-outside-lchem` | passed | `essays` | `essays` | `action` |
| `essay-variations-first` | passed | `essays` | `essays` | `action` |
| `essay-qtaim-in-time` | passed | `essays` | `essays` | `research` |
| `essay-critical-points-particles` | passed | `essays` | `essays` | `research` |
| `essay-table-method` | passed | `essays` | `essays` | `action` |
| `essay-bader-woodward-hoffmann` | to register | unregistered | `essays` |  |

Pages that no reading group features appear in their home section as before: under "More reviewed articles" where the section has reading groups (`h2p-driven`, `h2p-laser`, `h2p-omega`, `h2p-r`, `h2p-transition`, `h2p-tunnelling`, `toy-ab-ring`, `toy-free-electron`, `toy-harmonic`), and under "Articles" where it has none (`essay-bader-woodward-hoffmann`, `essay-simplest-first`).

## 6. Entries to register

The two new pages and the nine unregistered articles, in the form of the existing entries, with the sections the maintainer decided on 2026-12-11 (two in `background`, one in `questions`, one in `essays`, five in `climb`). Status `in-review` until a review record says passed. Five of the nine have a record in `reviews/` (verdict "changes required": `bg-div-grad-curl`, `bg-eigenvalues-inertia`, `qa-lean`, `qa-why-bonds-form`, `research-open-system-definitions`); four have none (`essay-bader-woodward-hoffmann`, `qa-functional-group`, `research-dmrg-qtaim`, `research-gold-solid`).

```json
[
  {
    "slug": "selector",
    "section": "atoms",
    "origin": "qtaim",
    "title": "What decides where one atom in a molecule ends and the next begins?",
    "source": "site/articles/selector.html",
    "files": {},
    "card": "The rule that atoms are the basins of a selector field, the selector postulate, the candidate fields compared in dyadic and geometric-algebra form, what Lean checks about it and what is not proved, and Bader’s atoms as the nonrelativistic case.",
    "question": null,
    "edits": [],
    "extra_js": [],
    "review": {
      "status": "in-review",
      "record": "reviews/selector.md"
    },
    "label": "The selector and the atoms"
  },
  {
    "slug": "action-balance",
    "section": "action",
    "origin": "qtaim",
    "title": "What does the principle of stationary action give for a region of a molecule, and what does it leave open?",
    "source": "site/articles/action-balance.html",
    "files": {},
    "card": "Balance laws that hold for every region, Bader’s use of the action, two results checked in Lean, the argument about the stationarity of the regional action under a change of surface, and the free boundary.",
    "question": null,
    "edits": [],
    "extra_js": [],
    "review": {
      "status": "in-review",
      "record": "reviews/action-balance.md"
    },
    "label": "The action and its balance laws"
  },
  {
    "slug": "bg-div-grad-curl",
    "section": "background",
    "origin": "qtaim",
    "title": "Gradient, divergence, curl and the theorems of Gauss, Green and Stokes",
    "source": "site/articles/bg-div-grad-curl.html",
    "files": {},
    "card": "A tutorial from first-year calculus on the three derivatives of vector calculus and their integral theorems, with zero flux, open atoms and the regional virial theorem.",
    "question": null,
    "edits": [],
    "extra_js": [],
    "review": {
      "status": "in-review",
      "record": "reviews/bg-div-grad-curl.md"
    },
    "label": "Gradient, divergence and curl"
  },
  {
    "slug": "bg-eigenvalues-inertia",
    "section": "background",
    "origin": "qtaim",
    "title": "Eigenvalues, quadratic forms and Sylvester’s law of inertia",
    "source": "site/articles/bg-eigenvalues-inertia.html",
    "files": {},
    "card": "A tutorial on eigenvalues, symmetric matrices, quadratic forms and Sylvester’s law of inertia with proof, applied to the rank and signature of critical points of the electron density.",
    "question": null,
    "edits": [],
    "extra_js": [],
    "review": {
      "status": "in-review",
      "record": "reviews/bg-eigenvalues-inertia.md"
    },
    "label": "Eigenvalues and inertia"
  },
  {
    "slug": "essay-bader-woodward-hoffmann",
    "section": "essays",
    "origin": "qtaim",
    "title": "Did Richard Bader’s 1962 symmetry rule anticipate the Woodward–Hoffmann rules?",
    "source": "site/articles/essay-bader-woodward-hoffmann.html",
    "files": {},
    "card": "The dated record of Bader’s second-order symmetry rule for reaction coordinates, its derivation, and what orbital and state correlation diagrams can each claim.",
    "question": null,
    "edits": [],
    "extra_js": [],
    "review": {
      "status": "in-review",
      "record": "reviews/essay-bader-woodward-hoffmann.md"
    },
    "label": "Bader’s 1962 symmetry rule"
  },
  {
    "slug": "qa-functional-group",
    "section": "climb",
    "origin": "qtaim",
    "title": "What is a functional group, and why is it important to chemistry?",
    "source": "site/articles/qa-functional-group.html",
    "files": {},
    "card": "A functional group as a union of atoms: additivity, transferability and its limits, with computed methyl, methylene, hydroxyl and carbonyl charges, volumes, dipoles and energies and their molecular graphs.",
    "question": null,
    "edits": [],
    "extra_js": [],
    "review": {
      "status": "in-review",
      "record": "reviews/qa-functional-group.md"
    },
    "label": "Functional groups"
  },
  {
    "slug": "qa-lean",
    "section": "questions",
    "origin": "qtaim",
    "title": "Can everything here be proven with Lean?",
    "source": "site/articles/qa-lean.html",
    "files": {},
    "card": "What a proof assistant checks, which kinds of claim about atoms in molecules it can reach, a few statements that Lean accepts and that are proposed for approval, and what they leave open.",
    "question": null,
    "edits": [],
    "extra_js": [],
    "review": {
      "status": "in-review",
      "record": "reviews/qa-lean.md"
    },
    "label": "What Lean can prove"
  },
  {
    "slug": "qa-why-bonds-form",
    "section": "climb",
    "origin": "qtaim",
    "title": "Why do chemical bonds form?",
    "source": "site/articles/qa-why-bonds-form.html",
    "files": {},
    "card": "The Hellmann–Feynman force theorem, Slater’s virial theorem and Ruedenberg’s variational interference analysis, derived and computed for H₂⁺ and H₂ with molecular graphs, and what each one decides.",
    "question": null,
    "edits": [],
    "extra_js": [],
    "review": {
      "status": "in-review",
      "record": "reviews/qa-why-bonds-form.md"
    },
    "label": "Why bonds form"
  },
  {
    "slug": "research-dmrg-qtaim",
    "section": "climb",
    "origin": "qtaim",
    "title": "What is the connection of DMRG methods to atoms in molecules?",
    "source": "site/articles/research-dmrg-qtaim.html",
    "files": {},
    "card": "How density matrix renormalization group wavefunctions feed an analysis of atoms in molecules: reduced density matrices, atomic overlap matrices, orbital against spatial entanglement, and computed examples on H₂, LiH and H₈.",
    "question": null,
    "edits": [],
    "extra_js": [],
    "review": {
      "status": "in-review",
      "record": "reviews/research-dmrg-qtaim.md"
    },
    "label": "DMRG wavefunctions"
  },
  {
    "slug": "research-gold-solid",
    "section": "climb",
    "origin": "qtaim",
    "title": "What is the atoms-in-molecules topology of face-centered cubic gold?",
    "source": "site/articles/research-gold-solid.html",
    "files": {},
    "card": "All-electron FP-LAPW calculations of face-centered cubic gold with spin–orbit coupling: critical points of the electron density, the molecular graph, the atomic basin, convergence, and tests of the imported density.",
    "question": null,
    "edits": [],
    "extra_js": [],
    "review": {
      "status": "in-review",
      "record": "reviews/research-gold-solid.md"
    },
    "label": "Face-centered cubic gold"
  },
  {
    "slug": "research-open-system-definitions",
    "section": "climb",
    "origin": "qtaim",
    "title": "Which definitions of an open quantum subsystem suit the chemical Lagrangian ℒchem?",
    "source": "site/articles/research-open-system-definitions.html",
    "files": {},
    "card": "Eight requirements for an open subsystem, candidate definitions derived and judged one by one, and a computed comparison of density zero flux, electric-field zero flux and Hirshfeld weights in LiH, HeH⁺ and water.",
    "question": null,
    "edits": [],
    "extra_js": [],
    "review": {
      "status": "in-review",
      "record": "reviews/research-open-system-definitions.md"
    },
    "label": "Open-subsystem definitions"
  }
]
```

Spelling. The nine articles contain British spellings (for example `centred` six times in `research-gold-solid`, `neighbourhood` three times and `colour` in `qa-functional-group`, `localised` and `minimising` in `qa-why-bonds-form`, `analysed` in four pages). This is a finding about those pages, not a proposal of this draft. `AGENTS.md` requires American English, so the spellings are to be fixed before the pages are registered, and the finding has been passed to the agent that owns the nine pages. The titles above and the text of this draft are American, and no page is changed here.

## 7. Proposed titles and cards

For pages whose `title` or `card` in `site.json` no longer fits the message. Where a page text must change with the title, the page's owner does that; these are the `site.json` fields only.

| Page | Proposed title | Proposed card | Reason |
|---|---|---|---|
| `bo-spine` | What did Bader take from Schwinger's action principle, and what does it give an atom? | Follow the variation of the action over an open region and the regional identities it gives, with the zero-flux condition shown as a property of the basins. | Card says the page derives the partition; the selector rule gives the partition and the action gives the identities. |
| `qa-zero-flux` | What does Bader's zero-flux condition do for an open quantum atom? | See the surface term that the variation of the regional action leaves, why zero flux removes it, and why the action alone does not require it. | The title says the condition defines the atom; the action does not fix it. |
| `qa-q021-boundary-laws` | (unchanged) | Boundary rules for atoms arranged as selectors: what Schwinger's principle leaves open, a table of properties, computed regions for LiH, water and HeH⁺, exact Dirac states, and the strongest case for fuzzy weights. | "What Schwinger's principle selects" reverses the finding. |
| `research-dirac-surfaces` | (unchanged) | The first-order Dirac action selects no surface. One chosen least-squares form of the action gives ∇J⁰ · n = 0 on a fixed regular surface under real-amplitude variations, in the stated model. | The card reads as if the action fixes the surface. |
| `research-oneelec-surfaces` | Which selector field defines a relativistic atom in a one-electron heavy diatomic? | (unchanged) | Uses the page's own word, selector, and does not call the surface a definition. |
| `research-lchem-subsystem-horizons` | Which boundary laws can a Dirac–Maxwell quantum subsystem have across ℒchem? | (unchanged) | The present title ends "which choices lead to Schwinger–Bader osmotic zero flux?", a framing the message replaces. Working paper in review. |
| `qa-q044-three-basin-statistics` | Do one- and two-body data fix three-basin statistics? | (unchanged) | Names, not codes: drop the "Q44 ·" prefix. The slug stays. |
| `qa-q048-certifying-critical-points` | Can a critical-point search certify completeness? | (unchanged) | Drop the "Q48 ·" prefix. |
| `qa-q071-q088-moving-zero-flux` | Can current cross a moving interatomic surface? | (unchanged) | Drop the "Q71 and Q88 ·" prefix; use the site's boundary term. |
| `qa-q020-what-is-new` | What is new in the formulation? | (unchanged) | Drop the "Q20 ·" prefix. |
| `qa-q041-higher-variations` | What do the second and higher variations decide? | (unchanged) | Drop the "Q41 ·" prefix. |

## 8. Changes outside `site.json`

1. `site/index.template.html`: the text of part 3.
2. `tools/build_site.py`, `landing()`: the start heading.
3. `tools/build_text_site.py`, `_reading_paths()`: drop the rule that puts `research` first and the priority of its group ids, so that the text edition follows the section order; keep the `whats-new` anchor on the section id `new`.
4. Retired sections (proposed; neither stub exists today). Add redirect stubs in `main()` for `introduction/` (to `calculation/`) and `iqa/` (to `properties/`), on the model of the stubs for `commentary/` and `climb/` that `main()` writes now. Eleven local articles link `../introduction/`; a link to a section that no longer exists is turned into an "in review" span by `check_rel_page()`. Retarget them: `bg-punctured-greens`, `bg-rdm-cumulant`, `bo-spine`, `essay-outside-lchem`, `qa-alkane-methyls`, `qa-functional-group`, `qa-rhf-dissociation`, `qa-virial`, `qa-where-is-potential`, `qa-why-bonds-form`, `qa-zero-flux`. No article links `../iqa/`. The 22 pages carried verbatim from `site/reviewed-web.zip` get their navigation replaced at build time and have no section links in their bodies (checked by script), so they need no change.
5. `site.json`: `navigation`, `start`, `sections`, the `section` field of 27 pages (the table of part 5 shows each change), the eleven entries of part 6, and the `label` of `bg-schrodinger-dirac` and `atlas-tetrahedrane`.
6. The manual, README and `CONVENTIONS.md` §6 name the old sections in places; the realignment of those documents is separate.

## 9. Decisions

**Decided by the maintainer, 2026-12-11.**

1. All twelve sections stay for 1.11: no folding of the Zoo or the Library, no change of ids. The navigation has 12 entries and wraps to two lines.
2. The nine unregistered articles: `bg-div-grad-curl` and `bg-eigenvalues-inertia` go to Reference (`background`), `qa-lean` to Questions and `essay-bader-woodward-hoffmann` to Essays. The other five (`qa-functional-group`, `qa-why-bonds-form`, `research-dmrg-qtaim`, `research-gold-solid`, `research-open-system-definitions`) stay in Examples (`climb`).
3. "Quaestiones" becomes "Questions", in the title and in the navigation label.

**Still open.**

1. **Home of a page.** The draft keeps genre sections and moves only research pages by topic; the maintainer's placement of four of the nine follows the same rule. The alternative is to move every page to the step it serves; reading groups already give that order.
2. **Start path.** `action-balance` and `selector` are in review, so the public front page shows three of the five entries until they pass.
3. **What's New.** It needs the 1.11.0 notes.

## 10. Checks run

- Every one of the 109 slugs has exactly one home; every `related`, `reading` page, `navigation` and `start` entry exists; no section slug equals a page slug.
- A scratch copy of the tree with the candidate `site.json` builds with `python3 tools/build_site.py --preview`: 12 sections, 109 pages, 0 problems. The baseline build of `dev-1.11.0` gives 10 sections, 98 pages, 0 problems.
- Not checked: the text edition ordering (it follows the code of item 3 of part 8), and the public build, in which only passed pages appear.

## 11. Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access

- **Reviewer and tool:** the Wolfram AI: `LLMSynthesize` through Wolfram AI Access with model gpt-5-mini, under Wolfram Language
  15.0.1 (for Linux x86 (64-bit), July 2, 2026), run by `build/review-packages/wlai/pagereview.wl` under the seat guard (round 1)
  and through the review server of the same directory (rounds 2 to 4). It reads the inlined text of one package and nothing
  else: it cannot run commands, open links or build the site.
- **What it was given:** the prompt; the draft (this file as it stood); the author's checks (part 10); the candidate
  `site.json` in compact form (navigation, start, the sections with their reading groups, one line per page); the index of
  the present titles and cards; the lists of the files of `site/articles` and `reviews/`; the two build outputs; the
  functions of `tools/build_site.py` and `tools/build_text_site.py` that parts 1 and 8 name; the two templates; `AGENTS.md`; and
  `STATE.md`. Round 4 also had the text of the two new pages and the first 2400 characters of each of the nine unregistered
  articles, and its prompt carried notes from the author: the items of part 8 are proposals for the maintainer and not claims
  about the code; the start heading is proposed; which eight sections survive; the eyebrow "AIM 1.10.0" is present text; the
  British spellings of the nine articles are a finding about those pages, passed to the agent that owns them. The maintainer's
  name, user name, e-mail address, host names and home directories were replaced by generic words in every file sent. In
  rounds 1 to 3 it did not have the bodies of the articles, so it could not compare a proposed title or card with its page, or
  count spellings.
- **Rounds:** 4. In round 1 the first attempt failed, and the driver fell back to a reduced package (prompt, draft and checks
  only): round 1 is therefore not a full review, and its output lists the files of the full package although the reviewer
  received three. The first attempt of round 2 failed with a rate-limit error (HTTP 429) and returned no text; it was submitted
  again to the review server. Rounds 2, 3 and 4 read the full package. After round 2 the draft was clarified; after round 3 the
  sentence on the start path was clarified; before round 4 the spelling paragraph was changed (finding R2-F4 is passed on).
  Round 4 is the last: the coordinator asked for it and for a stop if it did not pass.
- **Final verdict:** round 4, CHANGES REQUIRED, with one blocking finding (R4-F1) that the author judged wrong and checked by
  script. No round passed. A second read of the final text, at the coordinator's request after the maintainer decided that no review
  waits for Gemini or Codex, passed with no blocking finding (below). The maintainer decides the structure and sees it before
  `docs/` is rebuilt.

SHA-256 of the files the reviewer read:

| Round | Route | Run (elapsed) | Draft as read | Checks as read | Prompt as read |
|---|---|---|---|---|---|
| 1 | seat-guarded `pagereview.wl`; reduced package after a failed first attempt | 2026-12-11T20:30:44 (143 s) | `6fa7f3f3ddfd224b3296ad7547cc1d44f03c701f9042a654debd9a6617fda2ab` | `3413ff07b20ed1187cbf43ae972afb7e7fdf21254fb074f98cca71073d5d8520` | `ace8c294281cea94c891f75d22bedea12e74a25a0db05577f2c7012a10cf7018` |
| 2 | review server; full package | 2026-12-11T20:52:25 (76 s) | `6fa7f3f3ddfd224b3296ad7547cc1d44f03c701f9042a654debd9a6617fda2ab` | `3413ff07b20ed1187cbf43ae972afb7e7fdf21254fb074f98cca71073d5d8520` | `c5448e4050ae2f53b35bf56f4f634304eda5910a6217c131fa4762fb2c9ea830` |
| 3 | review server; full package | 2026-12-11T20:59:01 (85 s) | `6afc39402d3cb73cc42cda742e858f97cb4fca1a5692eeacca39370a86eba7d7` | `3413ff07b20ed1187cbf43ae972afb7e7fdf21254fb074f98cca71073d5d8520` | `0854cf5b5e199000cb3201ed883bbd0b97e77a8dbefff82d8e2f975fd1fd0d58` |
| 4 | review server; full package, with the author's notes in the prompt | 2026-12-11T21:15:53 (89 s) | `f4dbc00930a4be0868e457e4a34c9f5f42adbae0a84b6994ccd3f93da685cbee` | `3413ff07b20ed1187cbf43ae972afb7e7fdf21254fb074f98cca71073d5d8520` | `cd194a54a79b27670a8a35570b103e157966b1fff2ac63d069c6b9fd1d361aa8` |

The draft as read in rounds 1 and 2 is the committed draft of the commit `334bee5`. The draft as read in round 3 is the generated
draft after the clarifications that followed round 2, with the header sentence "Full review pending: Gemini". The draft as read
in round 4 is the generated draft without this part and without any review sentence in the header. The file of this part has a
later SHA-256 again.

| # | Round | Severity (reviewer) | Finding (the reviewer's words, shortened) | Disposition | Reason |
|---|---|---|---|---|---|
| R1-F1 | 1 | Blocking | The eyebrow "AIM 1.10.0" uses the bare abbreviation | Rejected | It is the present text of the existing "What's New" section, which the draft says is to be rewritten at the release; the site's own title for that section uses "AIM". |
| R1-F2 | 1 | Non-blocking | Duplicate "the" in the title "Gradient, divergence, curl and the theorems of Gauss, Green and Stokes" | Rejected | The word occurs once. |
| R1-F3 | 1 | Non-blocking | The parenthesis after "surviving sections" lists only some sections | Rejected | It lists all eight: the sections that remain of the ten of `site.json` (`introduction` and `iqa` retire). |
| R2-F1 | 2 | Blocking | The row on the fallback link conflates two mechanisms | Applied | The row now names `rebare()` (artifact links fall back to `../ladder/#in-review`) and `check_rel_page()` (a relative link to a page that is neither live nor a section becomes an "in review" span). Part 8, item 4 had already described `check_rel_page()` correctly, so the proposal does not change. |
| R2-F2 | 2 | Blocking | The text edition orders `research` groups by the code's priority, which contradicts the order listed in part 5 | Rejected | Part 8, item 3 proposes dropping that rule so that the text edition follows the section order; the row now says so. |
| R2-F3 | 2 | Blocking | The draft claims that `main()` already writes stubs for `introduction/` and `iqa/` | Rejected | Part 8, item 4 says "Add redirect stubs": a proposal. `main()` writes the stubs for `commentary/` and `climb/` (lines 1201 to 1215 of `build_site.py`). The text now says "proposed; neither stub exists today". |
| R2-F4 | 2 | Blocking | The British spellings of nine articles breach the writing rules and the draft postpones a sweep | Passed on | The draft's own text is American. The finding concerns pages outside this draft. The coordinator decided that it is not a decision for the maintainer: `AGENTS.md` requires American English, and the agent that owns the nine pages is to fix the spellings before the pages are registered. The finding has been passed to that agent. The paragraph of part 6 now says so; the earlier sentence that the standing note asks for the maintainer's word is gone. |
| R2-F5 | 2 | Non-blocking | `landing()` also requires the page to be in the `live` set | Rejected | "Only passed pages appear" says what matters in the public build. |
| R3-F1 | 3 | Blocking | Part 3 says the heading in `landing()` is "Start here", but the code has "From density to a regional action" | Rejected, text clarified | "Start here" is the proposed heading (part 8, item 2); the table of part 1 gives the present one. The sentence now says "proposed ... today the code has ...". |
| R3-F2 | 3 | Non-blocking | The ids-and-slugs parenthesis is ambiguous | Rejected | It names each surviving section and gives the slug where it differs (`climb` with slug `ladder`). The reviewer's quotation also omits `new`. |
| R3-F3 | 3 | Non-blocking | The card of the selector page promises a comparison the reviewer cannot confirm in the page | Rejected | A limit of the package, which lacked the page. Part 4 of the selector page is "The selector in dyadic and geometric-algebra form", and the card was written to say so. Round 4 had the page and raised nothing. |
| R3-F4 | 3 | Non-blocking | The card of the action page says "two results checked in Lean", which the reviewer cannot confirm | Rejected | A limit of the package. The page's part 3 is "Two Results About the Value of the Action on a Region" and says "Two statements, both checked in Lean". Round 4 had the page and raised nothing. |
| R3-F5 | 3 | Non-blocking | The counts of British spellings cannot be confirmed | Rejected | They are the author's counts. The author counted again by script after the round: `centred` six times in `research-gold-solid` (and once each in two other articles); `neighbourhood` three times and `colour` once in `qa-functional-group`; `localised` twice and `minimising` once in `qa-why-bonds-form`; `analysed` once in each of four articles. They agree with the draft. |
| R4-F1 | 4 | Blocking | "`landing()` reads `page["label"]` directly, so every page in `start` needs a `label`": the build would fail for the start entries that lack a label | Rejected | The sentence is accurate and the candidate supplies the labels. The author checked the candidate by script: all five entries of `start` have a label, and the two that have none in the present `site.json` (`bg-schrodinger-dirac`, `atlas-tetrahedrane`) get one in the candidate, which part 8, item 5 lists; the preview build from the candidate ran `landing()` and gave 0 problems. |
| R4-F2 | 4 | Non-blocking | Say precisely where in `site/index.template.html` the hero and the lede are replaced | Rejected | Part 1 says the front-page text is the static text of that template and part 8, item 1 names it; the draft gives the new text. The reviewer found no error. |
| R4-F3 | 4 | Non-blocking | The spelling paragraph is a finding, not a proposal; the openings of the nine articles show British forms (`recognisably` in `qa-functional-group`) | Noted, no change | The reviewer agrees with the draft's treatment. The form `recognisably` is not in the draft's list of examples, which says "for example"; the agent that fixes the pages should scan every article. |

**What it could not check:** the whole text of each of the nine articles (round 4 had their openings only), so the fit of each
proposed title and card to its page is checked only against the opening; the full `site.json` (it read the compact form); and the
build itself (it read the code of the functions the draft names and the two build outputs). The author's own check of the page
table, the sections and every reference by script (part 10) was not repeated by the reviewer, and the reviewer found no
counterexample to it; it says in round 4 that the 109 slugs having exactly one home is not verified without running a script.


### Second read (2026-12-11): Wolfram AI, gpt-5-mini

One round on the final text of this draft, through the review server (run 2026-12-11T22:14:59, 87 s), with the full package of
16 files, all inlined: the prompt, this file as it stood (draft as read: SHA-256
`7506c45c65a4edb8adc3129371bad0219b8c60763b05346ba5fe36c30e8d373e`; prompt as read
`aa47f159cdf20c73487cdfbe63072c2a38f32d1b2bab657268c739750246f3c7`), the candidate `site.json` in compact form, the index of
the present titles and cards, the lists of `site/articles` and `reviews/`, the two build outputs (the candidate built again with
the final pages: 12 sections, 109 pages, 0 problems), the functions of the two build scripts that parts 1 and 8 name, the two
templates, `AGENTS.md`, `STATE.md`, the text of the two new pages (as they were after the proof-status changes of 2026-12-11)
and the openings of the nine unregistered articles. The prompt told it to write its own findings first and to read parts 10
and 11 afterward, and not to repeat a finding that part 11 shows as rejected unless it showed why the reason was wrong.
Personal identifiers were replaced by generic words in every file sent.

**Verdict:** PASS, with no blocking finding and two non-blocking findings. It found no disagreement with the dispositions of
part 11 and judged the rejection of R4-F1 correct.

| # | Severity (reviewer) | Finding (the reviewer's words, shortened) | Disposition | Reason |
|---|---|---|---|---|
| S-F1 | Non-blocking | "Only passed pages appear" leaves out that `landing()` also requires the page to be in the `live` set | Applied | The finding repeats R2-F5, which was rejected on the ground that the sentence says what matters in the public build. The code is `if slug in live and page["review"]["status"] == "passed"`, and the sentence is a statement about the code, so it should give both conditions. The earlier rejection is withdrawn. The row of part 1 now says that a start entry is emitted only if the page is live and its status is `passed`, in the author's words. |
| S-F2 | Non-blocking | "`landing()` reads `page["label"]` directly, so every page in `start` needs a `label`" should say that the access happens only for an entry that is emitted | Applied | The row now says "for each start entry it emits" and "before it passes". The check of R4-F1 (all five entries of `start` have a label in the candidate) stands. |

Since round 4 the action page said "both proved in Lean" where R3-F4 quotes "both checked in Lean" (the standing of its Lean
statements changed on 2026-12-11). Under the rule of 1.11.0 (only the 17 statements recorded in `lean/approvals.json` are called proved
in Lean) the page says "Two statements that Lean checks"; the card proposed in part 6 keeps "checked in Lean", which remains true.

**What it could not check:** it did not run the build or the scripts of part 10; it saw the nine unregistered articles only
through their first 2400 characters, so the fit of each proposed title and card is checked against the opening only, and the
spellings of the full files are not verified; it could not verify the commit id `d21cc82` or the repository state beyond the
inlined files. The final draft differs from the draft as read in the row of part 1 named above, in the card of the action page in part 6 (the
phrase "stationary under every surface or none" became "the stationarity of the regional action under a change of surface"), in four
strings that describe what is proved (the lede and the card of the section `atoms` in part 1, the card of the selector page in part 6, and the
opening of the page `proof`, which now say what Lean checks), in the header sentence and in this subsection.
