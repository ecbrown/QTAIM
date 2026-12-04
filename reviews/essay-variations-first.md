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
