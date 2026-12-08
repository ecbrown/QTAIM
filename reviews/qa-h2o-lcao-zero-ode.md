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
