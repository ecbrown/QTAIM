# Independent Review Record: `qa-h2o-lcao-zero-ode`

> **Current verdict (2026-12-04, after diff check): passed**, on condition that edit 5 (`site.json` title, card, status) is applied as written at registration. Parts of the older PASS below remain withdrawn. See the dated sections at the end.

- **Slug:** `qa-h2o-lcao-zero-ode`
- **Source:** `site/articles/qa-h2o-lcao-zero-ode.html`
- **Reviewer:** Independent read-only subagent `f2578b93-c74f-41e4-b6d2-9d7199852fe7` (`Triple-Stack and Jensen GTO Reviewer`)
- **Final Verdict:** `PASS` (two-pass audit; all Pass-1 findings remediated and verified in Pass 2)

## Scope Verified
1. **Physics, `{dyadic, G}` Algebra, & Numerical Ground-Truth (`RHF/6-31G*` `H2O`, `LiH`, `H2+`):**
   - Verified `H2O` `RHF/6-31G*` (`cart = 0`) geometry ($r_{\mathrm{OH}} = 0.9572\;\text{\AA} = 1.808846\;\mathrm{bohr}$, $\theta_{\mathrm{HOH}} = 104.52^\circ$), $N_{\mathrm{AO}} = 18$, $E_{\mathrm{RHF}} = -76.00913238\;\mathrm{Ha}$, Mulliken $q_{\mathrm{Mull}}(\mathrm{O}) = -0.8975\,e^-$, Krawczyk critical-point counts $(3,2,0,0)$ ($\chi = 1$), $\rho(\mathbf{r}_b) = 0.356010\;\mathrm{a.u.}$, and inward proton $(3,-3)$ shift $0.0643\;\mathrm{bohr}$.
   - Verified West-Coast $\mathcal{G}_{4,4,0}$ conformal null point $P_A = e_o + \mathbf{R}_A - \frac{1}{2}|\mathbf{R}_A|^2 e_\infty$ ($P_A^2 = 0$), origin-covariant ion dipole $D_{\mathrm{O}} = \mathbf{d}_{\mathrm{raw}}(\Omega_{\mathrm{O}}) + Q(\Omega_{\mathrm{O}}) e_o$ ($\langle D_{\mathrm{O}}^2\rangle_0 = -0.052306$ invariant to $1.1\times 10^{-16}$ vs $59\times$ classical $|\mathbf{d}|^2$ drift under $\mathbf{Y}_0 = (0,-0.9,1.4)$), Grade-2 Witt quadrupole bijection, and regional Fock overlap $S_{ij}^{\mathrm{O}}$ eigenvalues ($\lambda(\mathrm{O}) = 8.500273$, $\delta(\mathrm{O},\mathrm{H}) = 0.666200$, McWeeny closure residual $9.2\times 10^{-9}$).
   - Verified `libqtaim` `v1.4.0` Zero-ODE solvers (`qtaim_ias_gauss_maxwell_zero_ode` and `qtaim_integrate_basins_zero_ode`): $\mathrm{H}_2^+$ exact mirror disk (`0` iters, $Q(\mathrm{H}) = +0.50000000000000\,e^-$), $\mathrm{LiH}$ Pathway II ($Q(\mathrm{Li}) = +0.9056340\,e^-$, error $8.2\times 10^{-5}\,e^-$) and Pathway III ($\Delta E_{\mathrm{IQA}} = +3.8\times 10^{-5}\;\mathrm{Ha}$), and $\mathrm{H}_2\mathrm{O}$ Pathway II ($Q(\mathrm{O}) = -1.166288\,e^-$, error $1.85\times 10^{-4}\,e^-$, $L_{\mathrm{2D}} = +7.70\times 10^{-5}$) and Pathway III ($22\times 40\times 56$, `24` kNN + `26` stencil, $Q(\mathrm{O}) = -1.17314\,e^-$, $\Delta N = +1.6\times 10^{-5}$, $\Delta E_{\mathrm{IQA}} = +1.2\times 10^{-4}\;\mathrm{Ha}$).
2. **Pass-1 Remediations Applied & Confirmed in Pass 2:**
   - Corrected West-Coast conformal null sign $-\frac{1}{2}|\mathbf{R}_A|^2 e_\infty$ on line 14.
   - Aligned Table 2 rounding to `1.85×10⁻⁴ e⁻` on line 253 and added explicit shift vector $\mathbf{Y}_0 = (0, -0.9, 1.4)$ on line 66 and explicit `<msubsup>` `[0, 2π] × [0, 1]` surface-parameter limits on lines 196–198.
   - Updated `<figure class="diagram-box">`, added explicit in-text author-year callouts for all bibliography entries, and set Becke (1988) provenance tag to `[record]`.
3. **MathML Core, SVG, & Site Guardrails:**
   - `243/243` `<math>` blocks and `1/1` `<svg>` block parse cleanly under `xml.etree.ElementTree`; `0` `mathvariant="bold"`, `0` `var(--` inside `<svg>`, `0` upstairs `BO`, `0` `!`, `0` raw backticks, `0` broken links, and `0` forbidden terms.

---

## Re-review of the revised page, 2026-12-04

- **Reviewer:** an AI reviewer agent (Claude, Anthropic) that did not write the page. This is not a human review.
- **Verdict: changes required.** Do not set or keep `review.status: passed` until edits 1 to 6 are made.
- **Reviewed text:** working tree on top of `263d5ab`; SHA-256 of the page `fc874f2d5eb193ac...`, `mg3d.js` `d9feab076c2eb8a8...`, `mg-data.js` `d28aec29d43cdb75...`.
- **Library:** `build/libqtaim.so.1.5.0` (built 2026-12-04 04:00:58, no source in `src/` or `include/` newer).
- **Own scripts:** `/tmp/claude-1000/s/316675546563/scratchpad/rev2/` (session scratchpad, not durable). Own PySCF wavefunctions and own ctypes bindings.

### Withdrawn certifications of the earlier record

The text above, including its `PASS` verdict, certified an older page. These certifications are **withdrawn** and must not be cited:

- all of Pathway III: the one-neighbour decreasing-density sweep, `22 x 40 x 56` with 24 kNN + 26 stencil, `Q(O) = -1.17314`, `Delta N = +1.6e-5`, `Delta E_IQA = +1.2e-4 Ha`, and `LiH Delta E_IQA = +3.8e-5 Ha`. The sweep does not converge: rebuilt from `12826ff~1` it gives N(O) = 9.17314 on (22,40,56) and 9.09766 on (48,96,100) for this page's water;
- `H2+` `Q(H) = +0.50000000000000` (the ball value is 0.500146, 0.500033, 0.500006 at radii 4.5, 5.2, 6);
- `H2O` Pathway II `Q(O) = -1.166288`, error `1.85e-4`, `L_2D = +7.70e-5` (now -1.166256, 1.20e-4, +4.8e-5);
- `LiH` Pathway II `Q(Li) = +0.9056340`, error `8.2e-5`, as a converged whole-basin charge;
- `<D_O^2> = -0.052306`, the `59x` drift, `lambda(O) = 8.500273`, `delta(O,H) = 0.666200`, McWeeny residual `9.2e-9` as a test of the basin;
- the "zero-ODE" description of `qtaim_integrate_basins_zero_ode`, and the `v1.4.0` scope; the `243/243` math and `1/1` SVG counts.

### Independently reproduced (agree with the page)

- RHF/6-31G* water: E = -76.00913238 Ha, 18 spherical AOs; critical-point table (positions, density, eigenvalues, radii, counts (3,2,0,0), sum 1); proton-to-maximum shift 0.0643 bohr.
- Ray table at (48,96) and (72,144): N, closure, L, dipole 0.225168, G = 75.2704.
- Surface solver on water at balls 4.5, 4.8, 6, 8 and orders (8,2), (12,2), (14,3): all charges, both fluxes, L_2D, 7 iterations at radius 4.8.
- Own zero-flux quadrature from oxygen (own RK ascent, library densities, PySCF orbitals): N = 9.166218; Q_ij = diag(-1.02642, +1.02472, +0.00171); overlap eigenvalues 0.999999, 0.996100, 0.992129, 0.825345, 0.769536; lambda = 8.49983; delta(O,H) = 0.66639.
- `<D_O^2>` = -0.050701 = -d_z^2, shift change 1.1e-15 and drift 89.8x for an origin shift Y0 (library `G_{4,4,0}` call, author's script rerun).
- Mirror planes: 300 of 300 own random points in y = 0 (inside rho = 0.001) ascend to oxygen; 128 sampled sheet points from `mg-data.js`, displaced 0.03 bohr, ascend to O on one side and the expected H on the other; sheets stay at |y| >= 0.73; contour levels as captioned. A mirror plane is tangent to grad rho; the molecular-graph claims are correct.
- H2+ surface solver (mirror disk) and the "0.5 plus density outside the ball" identity (own quadrature, differences 2e-9 or less).
- LiH 6-31G*: all surface-solver values and the ray values at 48 and 96 polar angles (144 gives q(H) = -0.904925).
- Potential energy: ray option sum -74.8256 Ha; Becke-grid path sum -76.009144 Ha at (48,96,100), per-atom values still moving (O -68.909 to -69.027 from the coarser grid).
- Source reading: `qtaim_ias_gauss_maxwell_zero_ode` traces no paths; `qtaim_integrate_basins_zero_ode` calls the ray integrator and assigns Becke points by steepest ascent. The page's trajectory-free statements are correct.
- XML: all `math` and `svg` blocks parse; no `mathvariant="bold"`, no `!` or raw backtick outside code or script; new SVG colours are hex; local article links resolve to slugs. Bader 1990 and the other bibliography tags are unchanged from the earlier review and were not rechecked.

### Required edits

1. **A numerical claim is wrong.** Table row "LiH, same wavefunction: surface solver from the hydrogen side". The outside-ball corrected values are not -0.904626, -0.904625, -0.904624, -0.904530, and there is no 1e-3 disagreement. Own quadrature (outside-ball density = all density outside the ball minus the part in the lithium basin, boundary found by ascent on rays from Li; two resolutions agree to 1e-5 at radii 4.5 to 6) gives **-0.905623, -0.905615, -0.905616** at radii 4.5, 4.8, 6 and -0.905348 at 8, against own zero-flux q(Li) = 0.90562 and the lithium-side values. The likely cause is the author's interpolated surface `zs(r)`, which stops where the traced surface is no longer monotone in the cylindrical radius and is then held constant. Regenerate, and replace the comparison cell by: "mostly truncation by the ball: subtracting a quadrature of the hydrogen-side density outside it gives &#x2212;0.905623, &#x2212;0.905615, &#x2212;0.905616 at radii 4.5, 4.8 and 6 (&#x2212;0.905348 at 8, where the collocation has not converged), consistent with the lithium side". Check any other number produced by the same `zsurf` routine.
2. **Unconverged rows are presented as results.** LiH, orders (12,2): from the lithium side radius 6 stops at the 35-iteration cap with RMS zero-flux cosine 5.7e-2, radius 8 at the cap with 0.30; from the hydrogen side radius 8 stops at the cap with 0.14. (Radii 4.5 and 4.8: 2e-4 and 9e-4 from Li.) Add to the lithium-side comparison cell: "RMS zero-flux cosine 2e&#x2212;4, 9e&#x2212;4, 6e&#x2212;2 and 0.3; the last two stop at the iteration limit of 35 and are not converged". Add to the hydrogen-side cell: "the radius-8 solve is likewise unconverged (RMS cosine 0.14)". For water the RMS cosines are 2e-3 to 1.4e-2; quote them in the water row.
3. Section 2, manifold paragraph (pre-existing, missed earlier). Under dr/ds = grad rho a basin is the set flowing **into** its maximum. Change the three `<msup><mi>W</mi><mi>u</mi></msup>` for Omega_O, Omega_H1, Omega_H2 to `<mi>s</mi>`, and "open three-dimensional unstable manifolds" to "open three-dimensional stable manifolds". The sheets `W^s(r_b)` are already right.
4. Replace "This section and the revision of sections 1 to 3 were made after the review of this page and have not themselves been independently reviewed." by "This section and the revision of sections 1 to 3 were re-reviewed by an AI reviewer agent on 2026-12-04." (after edits 1 to 3).
5. `site.json`, this slug: the title and card are stale and contradict the page. Set `title` to the page's `h1` wording ("... and which of its QTAIM properties can be computed without ODE path tracing?") and replace the card's "and QTAIM's three zero-ODE solvers: ... 3D monotone Lyapunov DAG sweeps" by "and what is trajectory-free in libqtaim: mirror planes and a bounded-ball interatomic-surface patch with Gauss–Maxwell flux; general basin properties are not." Set `review.status` away from `passed` until the edits are in.
6. Guardrail: close the description meta tag as `.../>` (as written it does not parse under ElementTree).

### Follow-up outside this page

`site/articles/conventions.html` (line 156, unchanged from HEAD), which this page links as Conventions §6.5, still advertises "Zero-ODE variational IAS &amp; Lyapunov DAG subsystem solvers" with a "Becke–Bragg–Slater upwind DAG sweep". It contradicts `CONVENTIONS.md` and this page and should be revised and re-reviewed.

## Diff check of the applied edits, 2026-12-04 (AI reviewer agent)

- Edits 1 to 4 and 6 are applied (replacement text and RMS values as given); `math`, `svg` and description meta blocks parse. SHA-256 of the page `8ae3dd514e76a233...`. No recomputation.
- Edit 5 (`site.json`) is not yet applied; the coordinator states it will be applied at registration.
- `site/articles/conventions.html`: only the changed list item (line 156) was checked. It no longer calls the compatibility entry zero-ODE or a DAG and agrees with `CONVENTIONS.md`. This is not a review of the rest of that page. Not blocking: its link label still reads "Zero-ODE Solvers", and its description meta tag is not self-closed.
- **Verdict: passed**, subject to edit 5.

2026-12-04, typographic change only: the geometric algebra is now written 𝒢 (U+1D4A2) to distinguish it from the kinetic energy G; no mathematics, numbers, citations or verdicts changed.

---

## Edit for libqtaim 1.7.1, 2026-12-05 (reviewed)

The surface-solver text and table caption now say that the exact mirror disk and the recorded mirror planes belong to libqtaim 1.5.0 and are off since 1.7.1; the site.json card no longer names mirror planes. No number on the page changed. This edit was reviewed independently on 2026-12-05 against the 1.7.1 sources and a build of the library (reviews/site-171-2026-12-05.md) and passed with that review's changes. The review covers the edited statements, not the page's numbers or citations.

Banner item added 5 December 2026 at the maintainer's request: the statement that Schwinger's regional action principle
selects an oxygen subsystem bounded by zero-flux walls, and the heading of section 2 that calls the Liouville equation a
Schwinger boundary-variation equivalence, have not been shown. The equation ⟨∇ρ ∇Θ⟩₀ = 0 with ∇Θ = −n δ is the zero-flux
condition itself.

Reviewed independently on 2026-12-05 (reviews/site-banner6-2026-12-05.md): passed. The review covers the banner
item(s) of that date, not the page's other statements, numbers or citations.

2026-12-05, text corrected (reviewed the same day, below): section 1 no longer says that the regional action principle selects the oxygen
subsystem; its walls satisfy ∇ρ·n = 0, stated as a condition that defines the atom, under which L(Ω) = K(Ω) − G(Ω)
vanishes. The heading of the Liouville equation in section 2 drops the Schwinger equivalence, and the opening of that
section calls the Γchem scalar non-negative. The banner item on the action principle goes. No number changed. `review.status` was not changed.

2026-12-05, independent review (reviews/site-zeroflux-2026-12-05.md) of the corrected oxygen paragraph of section 1, the opening of section 2 and the heading of the Liouville equation: passed, and the banner item on the action principle is removed. Not covered: the other statements, numbers and citations; the page's note that sections 1 to 3 were re-reviewed on 4 December predates these edits.


## 2026-12-07 audit correction (source correction; not a pass)

The O population 9.166376 is explicitly labeled raw ray-integrator output and discrepant, with no claim that it is a converged estimate; the sampled critical-point flag is scoped as non-rigorous, and atomic energies remain marked unconverged. This source correction is not a new independent pass; the page remains in review.

## Realignment (2026-12-11)

Realigned to the 1.11.0 message: the calculation supplies the fields; the action gives balance laws for every region and does not choose the regions; the selector determines the atoms (the selector postulate); the atomic properties, closure and L(Ω) among them, are reported as computed.

- **Page:** `site/articles/qa-h2o-lcao-zero-ode.html`, sha256 `dc4a73c62fcf60d57e651419207091019f504e401766cd0e89c019ddccfb8e2e`. Before realignment, at dev-1.11.0 `56981f8`: `80e89834690a15bb56c4691c4b8e683c5417e4cf08790aa11b24c2bd86c54cb6`.
- **Changed:** The opening question says determine where it said define, and AIM for QTAIM. The lede states three things the page takes up and says that the Oxygen atom is the basin of the oxygen maximum of the electron density, the nonrelativistic case of the selector. The paragraph on the Oxygen atom no longer says that the zero-flux condition defines the atom: the interatomic surfaces are zero-flux surfaces because gradient paths do not cross them, the action principle of Schwinger and Bader gives the balance for every region, and the selector determines the atoms. Section 2 is retitled What determines the atomic partition of H₂O; its first paragraph names the selector postulate and the determination theorem and replaces the wording about a body-frame osmotic scalar, a term that is not in the glossary. A rhetorical question, the Principle 1 and Principle 2 labels, the link text Conventions §6.5 and Schwinger–Bader subsystem are replaced; British spellings (Grey, discretisation, neighbour) are American.
- **Not changed:** Every number, table, figure and equation; the registered figure and the scripts are byte-identical.
- **Author checks:** `python3 tools/build_site.py --preview` reports 0 problems; the source parses as XML. Against the base, the numeric tokens, the MathML blocks, and the `<svg>`, `<script>`, `<style>` and `<table>` blocks were compared: no number, equation or reference changed; the numeric tokens differ only by the two removed Principle numbers; two inline expressions removed, four added; the 3 `<svg>` blocks, 2 `<script>` blocks and 4 `<table>` blocks are identical. No `wall`, exclamation mark, British spelling, rhetorical question other than the opening, or `QTAIM` for the method remains in the prose.
- **Independent review:** full review done by the Wolfram AI, see the entry below. The page is in review in site.json and stays there.
- **Status:** `review.status` in `site.json` is not changed by this entry.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 3. **Final verdict:** PASS, no blocking finding (round 3). **sha256 of the page the final round read:** `793165ada84d63da15707327a5005c3b4d63e8d2d48992c3351c1351a5171113`.
- **Reviewer's inputs:** Final round (round 3): the prompt; the page as readable text only; the page before realignment as readable text only; the diff, raw and readable; the record before and after the Realignment entry; and 11 shared files: AGENTS.md, the glossary (readable text), the surface naming, the HANDOFF Part 11 notes, the Lean files POSTULATES.md, STANDARD.md, SelectorDetermination.lean, and the readable text of the pages bg-punctured-greens, conventions, iqa-model, research-lagrangian-ga44. Not given to the reviewer: the HTML of the page and of the page before realignment (MathML source, figures and link targets), which exceeds the driver's limit of 200,000 bytes per file, so the reviewer saw the readable text only. Earlier rounds differ: round 1 had the full shared set (17 files) and the TeX source of a figure (sources/qa-h2o-lcao-zero-ode-2.tex). The other earlier rounds read the same files as the final round. The outputs of every round are kept with the review package.
- **Round 1** (page sha256 `0cd1545a3c95588fe27a8975dd782bbf145e5d141ca5db173b2375050609f33a`): PASS.
  1. The words strict global Lyapunov scalar overstate what is shown (a global Lyapunov function needs further hypotheses). Minor. **Disposition:** Rejected: the sentence is unchanged by the realignment; ρ increases strictly along every non-constant gradient path (dρ/ds = |∇ρ|² > 0 away from critical points), which is what the term means for a gradient flow, and the page states that condition.
  2. The sentence on the interatomic surfaces bundles three claims and could be read as saying that the action selects the atoms. Minor. **Disposition:** Applied: the sentence is split. The surfaces are zero-flux surfaces because gradient paths do not cross them; the regional Lagrangian therefore vanishes; the action principle supplies the balance laws for every region, does not pick the regions, and the selector determines the atoms.
  3. The long sentence on the Gauss–Maxwell surface-flux result mixes the analytic statement with the numerical results and should be split. Minor. **Disposition:** Rejected: the sentence and its numbers are unchanged by the realignment, which may not move or change a number.
  4. The lede sentence The Oxygen atom is the basin of the oxygen maximum of the electron density, the nonrelativistic case of the selector should carry the determination-theorem hedge. Minor. **Disposition:** Rejected: the lede names the atom; the hedge (fixed up to a set of zero volume under stated hypotheses, a point nucleus outside them) is stated where the theorem is used, in section 2.
- **Round 2** (page sha256 `d6b366707228c5065bf8fe43a8b5455651de7481add66152572c8ca3e0dba34c`): FAIL.
  1. Blocking: the wavefunction file and the libqtaim run logs behind the numerical tables are not in the package, so the numbers cannot be reproduced. **Disposition:** Accepted as a limit of the review, not as a defect of the page: no number of the page was changed by the realignment. It is listed under what the reviewer could not check, and the page stays in review.
  2. The sign convention of the normal n_A in the distributional identity ∇Θ_A = −n_A δ is not stated. Minor. **Disposition:** Applied: the text now says that n_A is the unit outward normal of the boundary of the basin.
  3. The words strict global Lyapunov scalar are confusing (repeat of round 1). Minor. **Disposition:** Rejected for the reason given in round 1.
  4. The statement that the regional Lagrangian vanishes should name its hypotheses (nonrelativistic Born–Oppenheimer setting, regular boundary with pointwise zero flux). Minor. **Disposition:** Rejected: the model is stated in the same section (the nonrelativistic RHF/6-31G* wavefunction), the zero-flux condition is stated in the preceding sentence, and the link to the regional variation gives the derivation.
  5. References marked [abstract] should carry a DOI or a local copy so that the reviewer can check them. Minor. **Disposition:** No page change: it concerns what the reviewer can open, not the page, and the references are not changed by the realignment.
- **Round 3** (page sha256 `793165ada84d63da15707327a5005c3b4d63e8d2d48992c3351c1351a5171113`): PASS.
  1. The Liouville equation is written with the grade-0 part; the classical form ∇ρ · ∇Θ_A = 0 should be shown beside it. Minor. **Disposition:** Rejected: the page sets the dyadic and the geometric-algebra forms side by side by design, and the realignment does not touch its equations.
  2. The notation dot(r)(s) is nonstandard, and the Lyapunov statement needs its hypotheses (third time). Minor. **Disposition:** Rejected: the page has the dot accent on r (the readable text spells it dot(r)); for the Lyapunov wording see round 1.
  3. The factor 1/(4π) of the surface-flux formula should be tied to Gaussian units. Minor. **Disposition:** Rejected: the sentence below the formula states Gauss's law with its 4π, and the page works in atomic units with Gaussian field factors.
  4. The orientation of n_A in the distributional identity should be stated beside the display. Minor. **Disposition:** Rejected: n_A is defined as the unit outward normal in the item that introduces the display (the change applied after round 2).
  5. The AO density matrix P_μν should be written out for the closed shell. Minor. **Disposition:** Rejected: the page gives ρ = 2 Σ |ψ_i|² and the expansion of ψ_i in section 1; the realignment adds no equation.
  6. The raw ray-integrator numbers need a provenance with file names and a command line. Minor. **Disposition:** Rejected: the numbers are unchanged by the realignment; the page states that they come from libqtaim 1.5.0 on its RHF/6-31G* wavefunction, and the run data are not in the package.
  7. The parenthetical (see the regional variation) should carry a link. Minor. **Disposition:** Rejected: the page has the link; the readable text supplied to the reviewer does not show link targets.
- **Not checked by the reviewer:** The reviewer reads only the text inlined into its prompt. It cannot open links or run commands, so it did not run the Lean proofs, the C library or any script, and it did not open the cited publications; it checks numbers only against data in the package, and the package holds no wavefunction or run data. Citations were taken as the page states them. The page's numbers come from libqtaim 1.5.0 runs on an RHF/6-31G* wavefunction of water; the wavefunction and the run logs are not in the package, so the reviewer could check only the arithmetic that the page's own numbers allow (for example the closure of the localization and delocalization indices). A full review with all data available is therefore not possible here, and the page stays in review in site.json. The HTML of the page was not given, so link targets, MathML markup and the figures were not checked.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items.** It is the recheck that had been put off to a later date; the maintainer decided that no review waits for another reviewer. The prompt is the page's full-review prompt reduced to the flagged items, with the proof-status rule added; the earlier record and its dispositions were not given to the reviewer.
  - **Flagged items:** (1) the lede (the Oxygen atom as the basin of the oxygen maximum of the electron density); (2) the paragraph that begins In AIM the Oxygen atom, in section 1 (zero-flux surfaces; L(Ω_O) vanishes; the action does not pick the regions); (3) the opening paragraph of section 2 (the selector postulate; the determination theorem and its hypotheses; the point nucleus); (4) the Liouville indicator item of section 2 and the paragraph after it (n_A; the Liouville PDE; the Lyapunov scalar; the algebraic zero-flux condition); (5) the last paragraph of section 3 (Oxygen as the open real-space subsystem Ω_O).
  - **First read** (page sha256 `793165ada84d63da15707327a5005c3b4d63e8d2d48992c3351c1351a5171113`): FAIL. Items: items 1, 2, 4 and 5 confirmed with changes; item 3 confirmed.
    Read: the prompt, the page as readable text, and HTML excerpts of the flagged sections (flagged-sections.html), the diff (readable); and 9 shared files (AGENTS.md, glossary.rendered.txt, lean/POSTULATES.md, lean/STANDARD.md, lean/SelectorDetermination.lean, lean/approvals.json, lean/headlines-19-64-plain-words.md, lean/headlines-19-64.json, surface-naming.txt). The reviewer read the readable text and the HTML excerpts of the flagged sections, not the whole page as HTML.
    1. Minor, item 1: the lede says the nonrelativistic case of the selector; proposed: the nonrelativistic limit of the project's selector postulate. **Disposition:** Rejected: it mixes up the selector, which is the field, with the selector postulate, which is the statement that fixes the field. The lede says that the electron density is the nonrelativistic case of the selector field, as the glossary does.
    2. Blocking, item 2: the regional Lagrangian therefore vanishes without the regularity that the divergence theorem needs. **Disposition:** Applied in part: the sentence now says that it vanishes when the boundary is piecewise smooth. The proposed formula for the regional Lagrangian is not added, because the realignment may not add an equation.
    3. Item 3: no finding. **Disposition:** None needed.
    4. Blocking, item 4: the identities for the indicator Θ_A hold in the sense of distributions and need a regular boundary. **Disposition:** Applied: the item now says that the boundary is taken to be piecewise smooth and that derivatives of Θ_A are understood in the sense of distributions. The proposed rewriting of the displayed equations is not used, because the realignment may not change an equation.
    5. Minor, item 5: the last paragraph should refer to the selector postulate. **Disposition:** Rejected for the reason given for finding 1; section 2 states the identification with the selector postulate.
  - **Re-run 1** (page sha256 `dc4a73c62fcf60d57e651419207091019f504e401766cd0e89c019ddccfb8e2e`): PASS. Items: items 1, 3 and 5 confirmed; items 2, 4, 6 and 7 confirmed with changes (items 6 and 7 are the two sentences changed after the first read).
    Read: the prompt, the page as readable text, and HTML excerpts of the flagged sections (flagged-sections.html), the diff (readable); and 9 shared files (AGENTS.md, glossary.rendered.txt, lean/POSTULATES.md, lean/STANDARD.md, lean/SelectorDetermination.lean, lean/approvals.json, lean/headlines-19-64-plain-words.md, lean/headlines-19-64.json, surface-naming.txt). The reviewer read the readable text and the HTML excerpts of the flagged sections, not the whole page as HTML.
    1. Minor, items 2 and 6 (two findings): the vanishing of the regional Lagrangian should name the project's regularity and tameness hypotheses so that the divergence theorem applies. **Disposition:** Rejected: the page states the condition that the argument needs, a piecewise smooth boundary; the density of a Gaussian-basis wavefunction is smooth; and the hypotheses on the gradient field are those of the determination theorem, stated by reference to the glossary entry Determination of the atoms, to which the opening paragraph of section 2 links. A reference to hypotheses that the page does not define would not help the reader.
    2. Minor, item 4: the distributional formulation should be connected to the project's regularity hypotheses and the equivalence with the zero-flux condition should be restated. **Disposition:** Rejected: the equivalence is the displayed statement of the same item, and the realignment may not add to it.
    3. Minor, item 4: the words strict global Lyapunov scalar should carry the regularity hypotheses of the gradient flow (repeat of findings of rounds 1 to 3 of the full review). **Disposition:** Rejected for the reason given in round 1 of the full review: ρ increases strictly along every non-constant gradient path (dρ/ds = |∇ρ|² > 0 away from critical points), which the page states.
  - **Final:** PASS on the page with sha256 `dc4a73c62fcf60d57e651419207091019f504e401766cd0e89c019ddccfb8e2e`. The page was changed once, after the first read, and the changed page was read again. The page stays in review in site.json, because the wavefunction and the run logs behind its numbers are still not in any package.
  - **Proof status:** No sentence of the page says that a statement is proved in Lean (the only hit of a search for proved, proof and Lean is the sentence that the certified flag is a sampled test and not a proof of completeness), and the flagged items make no Lean claim.
  - **Not checked by the reviewer:** it cannot open links or run commands, so it did not run the Lean proofs or any script; the derivations were re-derived by reading only. The reviewer did not see the whole page as HTML (the page is over 200,000 bytes): link targets and MathML outside the four excerpts were not checked.
- **Status:** `review.status` in `site.json` is not changed by this entry.
