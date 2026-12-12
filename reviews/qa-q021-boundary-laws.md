# Independent review: `qa-q021-boundary-laws`

## Verdict: passed

Second round, 2026-12-04. R1 to R12 are applied. Reviewed page: `site/articles/qa-q021-boundary-laws.html`,
sha256 `e39d88fdfdb12e74cddfd18029e2f0bf279650b66b164e1d25143ca062186818`. The verdict holds for that file only. The page was not edited by the reviewer.

## Second round: what was checked

- **Diff** against the first-round page (`build/handoff/q021/reviewed.html`): every change in the text corresponds to
  R1 to R12 or follows from the new force and direction-fraction data. The new force rows, the two-resolution table,
  the attractor table and the direction fractions agree with `data/*.json`. `force.py` was read; it was not rerun.
- **Force regions** against the reviewer's own follower:

| | page (finer run, as printed) | reviewer |
|---|---|---|
| LiH N(Li), N(H), non-nuclear; L(Li), L(H), non-nuclear | 2.601, 1.387, 0.012; -0.118, 0.125, -0.007 | 2.6007 to 2.6008, 1.3871, 0.0121 to 0.0122; -0.1179, 0.1249, -0.0069 |
| HeH+ N(He), N(H), non-nuclear; L(He), L(H), non-nuclear | 1.682, 0.292, 0.026; 0.195, -0.139, -0.056 | 1.6818 to 1.6821, 0.2916 to 0.2918, 0.0263 to 0.0264; 0.1956, -0.139, -0.0566 |
| water N(O), N(H), non-nuclear; L(O), L(H), non-nuclear | 8.15, 0.75, 0.35; 0.64, -0.13, -0.39 | 8.149 to 8.150, 0.749 to 0.750, 0.350 to 0.353; 0.646, -0.127, -0.392 |

  Water L(O): the page's two runs (0.6451, 0.6444) straddle a rounding step and the reviewer's 0.646 would round to
  0.65. The page prints 0.64 and says the second decimal is uncertain by one; that is an accurate statement and is
  accepted. The last digit of the HeH+ L values (He, and the non-nuclear entry) carries the same +-1.
- **Attractors.** The four LiH entries not in the first-round list (cc-pVTZ ring 2.697, z = -8.372; cc-pVDZ ring 1.853,
  z = -6.941; cc-pVQZ ring 9.141, z = -0.684, and point z = 15.81) were refined independently (positions agree to the
  printed digits), have contracting eigenvalues, and all eight trial paths started 0.02 bohr away from each return to it
  (RK45). The same holds for the other five LiH entries. The result of each field evaluation there is at least 5e-4 of
  its largest terms, so these are not rounding artefacts. The HeH+ and water entries agree with the first-round list.
- **HeH+ direction fractions** 0.4313, 0.4194, 0.4134, 0.4104 and the extrapolation 0.4074 agree with the first-round
  values.
- **Spread between sharp rules** 0.91 and 1.97: agrees with the tables.
- **Figure** `q021-meridian`: regenerated; inspected. **House rules:** XML parse passes; no `!`, backticks, bold
  mathvariant, template marks or forbidden strings; SVG colours and labels in order; no duplicate ids.

Optional, none blocking: `compute.py` still contains a `force` part with the superseded follower (not called by
`BUILD.txt`; running it would overwrite the force rows, so it is better removed); "The next table lists them" could read
"lists those found"; the attractor and resolution tables write `cc-pvtz` where the prose writes cc-pVTZ.

## First round (verdict then: changes required)

The derivations are correct, the Dirac table and the weight-scheme, density-basin and net-flux numbers reproduce, and
nothing on the page says that Lorentz covariance picks a pointwise surface. The page cannot pass as it stands:
the water force-surface numbers are wrong, the force-surface remainder is misattributed, the HeH+ direction fractions
are not converged to the printed digits, one headline sentence about the weight schemes is false, and a few statements
need to be narrowed. Replacement text is in section 1.

- Page: `site/articles/qa-q021-boundary-laws.html` (generator `build/handoff/q021/{compute.py,figs.py,page.py,page.tpl}`).
  Not edited. The page, data and figures are not tracked by Git; reviewed as on disk 2026-12-04 12:49.
- Reviewer's own code: scratch, outside the repository (PySCF 2.15.0 wavefunctions; own integrators, grids, free atoms,
  radial Dirac formulas). No Gaussian, no Multiwfn.

## 1. Required changes, with replacement text

Edit `page.tpl` and rebuild. Where a number changes, it must come from a rerun of the generator, not be typed in; the
values quoted here are what the rerun should reproduce.

### R1. Force surfaces: cause of the unassigned electrons, and the water numbers

(a) The unassigned electrons are not a path-follower loss. The field `div Pi` computed from the cc-pVTZ wavefunction
has genuine attractors away from the nuclei (zeros of the field with all Jacobian eigenvalues negative, or two negative
and one azimuthal zero for a ring). The reviewer located them by Newton iteration and added them as destinations:

| molecule | attractors found away from nuclei (bohr; up to symmetry) | electrons in their basins | page "not assigned" | unresolved |
|---|---|---|---|---|
| LiH | axis z = -2.253; ring radius 1.296, z = -4.065 | 0.0122, 0.0121 (two resolutions) | 0.0122 | 0 |
| HeH+ | axis z = -3.435; axis z = 2.592; ring radius 2.319, z = 2.068 | 0.0263, 0.0264 | 0.0263 | 0 |
| H2O | (0,0,-2.96), (3.16,0,-0.23), (2.03,1.89,1.49), (2.21,0,1.66), (5.14,0,4.48) | 0.3503, 0.3516 | 0.3411 | 0 |

In LiH they depend strongly on the basis: cc-pVDZ gives an axis point at z = -3.13 and a ring of radius 1.64 at
z = -0.88; in cc-pVQZ the same search found only an axis point at z = -5.77.

(b) Water, force row. The reviewer's regions at two resolutions (rays 24x12 and 36x18):

| | N(O) | N(each H) | non-nuclear |
|---|---|---|---|
| page | 8.1497 | 0.7546 | 0.3411 |
| reviewer 24x12 | 8.1493 | 0.7502 | 0.3503 |
| reviewer 36x18 | 8.1500 | 0.7492 | 0.3516 |
| reviewer 28x14, finer step | 8.1497 | 0.7485 | 0.3533 |

Energies, reviewer 28x14: L(O) 0.646 (page 0.6458), L(each H) -0.127 (page -0.1329), non-nuclear -0.392 (page -0.3800).

Adjudication: on 2500 density-weighted sample points about one H, the page's `flow_labels` and the reviewer's follower
disagreed on 11. A step-controlled `solve_ivp` integration (RK45, relative tolerance 1e-6, short restarts) agreed with
the reviewer on all 11 and with the page on none: 10 end on an attractor away from the nuclei and 1 on O, where the
page's follower had assigned them elsewhere (mostly to H). The page's follower (midpoint rule, unit-field steps up to
0.25 bohr) can step across separatrices. LiH and HeH+ agree to about 0.001:
LiH N(Li) 2.6007, 2.6008 (page 2.6018), N(H) 1.3871 (1.3859), L(Li) -0.118, L(H) 0.125; HeH+ N(He) 1.6821, 1.6819
(1.6815), N(H) 0.2916, 0.2917 (0.2921).

Required: in `compute.py` add the located attractors as destinations (computed there, not typed), control the step
error of the follower, rerun the `force` part for all three molecules at two resolutions, and print the force rows with
no more digits than the two runs share (at present: water N(O) 8.15, N(H) 0.75, non-nuclear 0.35, L(O) 0.65, L(H) -0.13, non-nuclear L -0.39; LiH 2.601, 1.387,
0.012; HeH+ 1.682, 0.292, 0.026). Label the "other regions" entry `attractors away from nuclei` instead of
`not assigned`.

Replace the whole paragraph beginning "<b>The force surfaces</b> leave electrons" (including `forcecheck()`) with:

> `<p><b>The force surfaces</b> leave electrons that belong to no nucleus: ⟦f(unassigned('lih','force'), 3)⟧ in LiH, ⟦f(unassigned('h2o','force'), 2)⟧ in water and ⟦f(unassigned('hehp','force'), 3)⟧ in HeH<sup>+</sup>. They lie in the basins of attractors of the computed field away from the nuclei, points and, in the linear molecules, also rings, where the density is small. In a finite Gaussian basis ∇ · Π does not equal −ρ∇V<sub>pot</sub>, and these attractors depend on the basis: for LiH they sit in different places in cc-pVDZ, cc-pVTZ and cc-pVQZ. Sensitivity of this kind of force field to the Gaussian basis has been reported before (Martín Pendás and Hernández-Trujillo, 2012). The force numbers therefore describe the field of this basis and are not established as properties of the rule.</p>`

(If the generator does not also compute the cc-pVDZ and cc-pVQZ attractors, drop the clause "for LiH they sit in
different places in cc-pVDZ, cc-pVTZ and cc-pVQZ" and write "can be expected to depend on the basis".)

Section 6, S3 cell of `∇ · Π`: replace "open; computed remainder in section 7" with
"open; the computed fields have attractors away from nuclei (section 7)".

Figure caption, section 7: replace "the force field (including changes to no nucleus)" with
"the force field (including changes to an attractor away from the nuclei)". The legend and dots must be regenerated
from the corrected follower.

### R2. HeH+ direction fractions are not converged to four decimals

The reviewer traced the separatrix from the axial saddle (DOP853, relative tolerance 1e-8 and 1e-10, identical):

| radius (bohr) | 20 | 40 | 80 | 160 | 320 | 640 | limit (Richardson) |
|---|---|---|---|---|---|---|---|
| He fraction, reviewer | 0.43133 | 0.41939 | 0.41340 | 0.41040 | 0.40889 | 0.40814 | 0.40739 |
| page | 0.4312 | 0.4192 | 0.4132 | 0.4102 | | | 0.4072 |

The He charge from an independent volume integration inside the same separatrix is q(He) = 0.40739, equal to the limit
to 1e-5, as Gauss's law requires. The page's 2e-4 mismatch is the error of its path follower. Required: recompute
`solid_angle_fraction` with an error-controlled integrator; the sentence then reads (same template) 0.4194 / 0.5806 at
40 bohr; 0.4313, 0.4134, 0.4104 at 20, 80, 160; extrapolation 0.4074. Replace the end "to be compared with the He
charge." with "which agrees with the He charge, as Gauss's law requires."

### R3. Neutral molecules: the electrostatic regions have exact counts

By the page's own Step 2, in a neutral molecule every region of E, including any basin of infinity, is neutral; a basin
without a nucleus then holds no electrons. So LiH must give N = 3, 1, 0 and water 8, 1, 1, 0. The reviewer's separatrix
integration gives LiH N(H) = 0.99999, L(H) = 0.2363. The page's 2.9991, 0.9998, 0.0012 (and 8.0003, 0.9998, 0.0001) are
numerical residuals; the infinity share falls as 1/R (0.0391 at 30 bohr, 0.0012 at 1000), a thin tube about the axis
that has not yet turned back. Insert after Step 3, before "In LiH, paths stopped":

> `<p>For a neutral molecule the counts are therefore known beforehand: each atom's region holds as many electrons as its nuclear charge, and a basin of infinity, which contains no nucleus, holds none. The departures below measure the error of the path following and quadrature.</p>`

Then replace "The Li and H regions then have charges" with "The remaining errors in the charges of the Li and H regions are".

Energies of these rows: in LiH the exact limit is L(H) = 0.2363 (reviewer 0.23630) and L(Li) = -0.2363; the page's
-0.2358 and -0.0005 at infinity are the same residual. In water the reviewer (rays 24x12, paths stopped at 60 bohr)
finds N(O) 8.0005, N(each H) 0.9960, infinity 0.0075, L(O) 0.7645, L(H) -0.3781, L(infinity) -0.0083; shared between the
two H regions the infinity part gives N(H) 0.9997 and L(H) -0.382. Print the water electrostatic row to three decimals
(L(O) 0.765, L(H) -0.382); the 1e-4 to 3e-4 departures from 8 and 1 show that the fourth is not established.

### R4. "Each takes radii or reference atoms" is false for the unsized Becke cells

Unsized Becke cells (computed on this page) use only nuclear positions and a polynomial order.

- Section 1, replace "The schemes computed here are not simpler in the number of choices: each takes radii or reference
  atoms beyond the state." with
  "They are not free of choices: the schemes computed here take a polynomial order, radii or reference atoms that the state does not supply."
- Section 11, replace "Becke cells need a polynomial order and radii." with
  "Becke cells need a polynomial order and, in the size-adjusted form, radii."
- Section 11, last sentence, replace "weights are simpler to compute; the density basins ask for fewer inputs beyond the state; and only sharp surfaces with ∇ρ · n = 0 satisfy the pointwise condition." with
  "weights are simpler to compute; the density basins need no radii and no reference atoms, but do rest on the choices of section 4; and among the rules computed here only the density basins satisfy ∇ρ · n = 0 point by point."

### R5. Fairness to fuzzy weights: the spread needs its comparison

The page reports the spread of the four weight schemes (0.743 LiH, 1.784 water) against basis changes only. On the
same tables the sharp rules spread more: density, force, electrostatic and nearest-nucleus counts of the heavy atom
span about 0.91 (LiH) and 1.97 (water). Becke's cells were also devised for numerical integration, not as a charge
analysis. Without this the paragraph reads as a defect peculiar to weights. After "between the largest and smallest of
the four weight schemes." insert (with a helper computing the sharp-rule spread over `bader, force, esp, voronoi`):

> `Between the four sharp rules computed here (density, force, electrostatic field, nearest nucleus) it differs by ⟦f(sharpspread('lih'), 2)⟧ and ⟦f(sharpspread('h2o'), 2)⟧, so a wide spread between rules is not special to weights. Becke's cells were devised for numerical integration, and their counts are listed as those of one more weight, not as a recommended charge analysis.`

and replace "The choice of weight scheme matters far more than the basis here." with
"The choice of weight scheme matters far more than the choice between these two bases." (The two-basis comparison was
not computed for the force and electrostatic rules, so no such statement is made for them.)

The rest of section 9 states the case for weights fairly and without caricature. Optional addition to its list:
"<li><b>No outside data in some forms.</b> Iterated stockholder atoms take each reference from the atom's own spherical average (Lillestolen and Wheatley, 2008), and bond orders and related indices have been defined for overlapping atoms (Mayer and Salvador, 2004).</li>"

### R6. Section 3 table, two rows

- "a net condition, ∮ V · n dS = 0 or an extremum of a regional number": an extremum of a regional number under changes
  of shape gives one condition at each point of the surface, not one for the whole surface. Replace the first cell with
  "a net condition, such as ∮ V · n dS = 0" and keep the other cells.
- "surfaces exist only if N · (∇ × N) = 0": a single surface needs this only on itself. Replace with
  "N · (∇ × N) = 0 must hold on S; surfaces through every point exist only if it holds everywhere (N nonzero)".

### R7. Section 4, last paragraph: net condition, consistently

"the rule is then the zero net flux of the added term" contradicts Steps 1 to 3, where only the variation is
constrained, and should say that nothing pointwise follows. Replace the last sentence with:

> A surface condition can be had by adding a total divergence, which leaves the equation unchanged; what the principle then asks is that the variation of the net flux of the added term vanish, and the choice of divergence is the choice of condition. Pointwise zero flux of one particular current is again a further choice: for added currents with at most one derivative, Lorentz covariance restricts the on-shell divergence, and so the net flux, but not the normal component at each point.

### R8. Section 6, scalar density

- S4 cell: "covariant as a Lorentz scalar" can be read as covariance of the fixed-time surface. Replace with
  "ψ<sup>†</sup>βψ is a Lorentz scalar; the covariant form of the condition is n<sup>μ</sup>∂<sub>μ</sub>(ψ<sup>†</sup>βψ) = 0 on the world tube; covariance does not by itself select it".
- S5 cell: "∇ρ" is asserted here but "∇ρ expected; not established here" for J<sup>0</sup>; use the latter wording for both.

### R9. Section 10, Step 3: state the hypotheses used

Replace Step 3 up to "w is one constant." with:

> `<b>Step 3.</b> The integrand ∇w · ∇ρ is the rate of change of w along a gradient path of ρ. Suppose that w is differentiable and that finitely many basins of ρ have closures that cover space (S3 for ∇ρ, assumed). If the integrand vanishes everywhere, w is constant on each path and so, by continuity at the attractor, on each basin and its closure. Finitely many closed sets with constant values cover space, which is connected: w is one constant.`

(The derivation is otherwise correct. Continuity alone, without a derivative, is not enough to speak of ∇w.)

### R10. Section 8 table: one sphere lies below the scan range

At Z = 1 the 2p1/2 state also has a J<sup>0</sup> sphere, at Z r = 8e-5 (reviewer), below the lower limit 0.002; it is
the continuation of the Z = 40 sphere at 0.1453. As printed, the Z = 1 row suggests one sphere. Add after the table:
"At Z = 1 the J<sup>0</sup> rule has a second sphere in 2p<sub>1/2</sub> below the lower limit of this range." (or lower
the limit in `compute.py` and let the table show it).

### R11. Wording

Replace "For LiH the Becke family with its size parameter taken as a free number a changes sign ⟦...⟧ time(s) between a = −0.5 and 0.5."
with "For LiH, take the size parameter a of the Becke family as a free number. The L<sub>w</sub> of Li changes sign once between a = −0.5 and 0.5." (assert the count equals 1 in `page.py`).

### R12. References for statements already on the page

Add:

- J. Schwinger, Physical Review 82, 914 (1951). (Section 4.)
- R. F. Nalewajski and R. G. Parr, Proceedings of the National Academy of Sciences 97, 8879 (2000). (The variational origin in section 9 is theirs.)
- T. C. Lillestolen and R. J. Wheatley, Chemical Communications, 5909 (2008). (Self-consistent stockholder schemes, section 11.)
- I. Mayer and P. Salvador, Chemical Physics Letters 383, 368 (2004). ("Fuzzy atoms".)
- A. Martín Pendás and J. Hernández-Trujillo, Journal of Chemical Physics 137, 134101 (2012). (R1.)

(The point in R7 about the normal component follows at once from the existence of covariant, identically
divergence-free currents such as d_nu(psi-bar sigma^(mu nu) psi), which may be added without changing any net flux.)

## 2. Derivations re-derived

| item | verdict |
|---|---|
| Section 3: gradient and field-line surfaces; cones in a spherical density; H 2s spheres | correct (two table cells: R6) |
| Section 4: I_lambda; lambda = 0 is the first-derivative form (the two surface terms cancel); lambda = -1 vanishes on shell; Phi by Green's theorem, sign included; delta I = Phi + (1+lambda)/4 delta(net flux) | correct |
| Section 4: net condition only, value not fixed; no condition at lambda = -1; pointwise zero flux and basins are further choices | correct; matches E1. Extension of Schwinger's form to a region is labelled a postulate |
| Section 4: first-order Dirac Lagrangian vanishes on shell and selects no surface | correct (last sentence: R7) |
| Covariance | no sentence on the page says that covariance picks a pointwise surface; consistent with the erratum in `lean/POSTULATES.md` S and `dirac-boundary/DERIVATION.md` (see R7, R8) |
| Section 5: div Pi = (1/2) sum n (grad phi lap phi - phi grad lap phi); = -rho grad V for one exact stationary electron; tr Pi = G + K | correct |
| Section 6: J0 ~ r^(2 gamma - 2); flux of grad J0 diverges for gamma < 1/2; flux of Y vanishes as r^(2 gamma) | correct |
| Section 7: Gauss's law, charged and neutral far patches, U subharmonic away from nuclei | correct (consequence not drawn: R3) |
| Section 8: -2cY = grad rho + 2s, including reality of Y and the sign of s | correct |
| Section 9: stockholder weights from the convex information functional | correct |
| Section 9: psi*[H,F]psi = -div J_F; weighted form; delta I_(lambda,w) and Phi_w | correct |
| Section 10: K - G = -lap rho/4; L_w = (1/4) integral grad w . grad rho; sharp limit; weights sum to zero | correct |
| Section 10: no non-constant weight removes the ambiguity point by point | correct with the hypotheses of R9; the page rightly says it depends on the representative, so continuous weights are not shown inferior in any representation-free sense |

## 3. Numbers

All printed numbers match `build/handoff/q021/data/*.json` through the generator. Independent recomputation:

| quantity | reviewer's method | result | converged enough to print |
|---|---|---|---|
| Weights, LiH (Hirshfeld, Hirshfeld-I, Becke, sized), cc-pVTZ and cc-pVDZ, N and L | prolate spheroidal grid, two resolutions; own free atoms | agree to 1e-5 (N), 2e-5 (L); Hirshfeld-I populations away from the interpolation bounds | yes, 4 decimals |
| Weights, water, both bases | own atom-centred grid, two resolutions | N agree to 1e-5; L to about 1e-4 | yes (L: last digit +-1) |
| Nearest nucleus, LiH | same grid (discontinuous weight) | 2.3131, 2.3132 | yes |
| Net condition, LiH | own root finding | a = 0.108551, N 2.25367, absolute integrand 0.0941; plane z = 1.076755, N 2.17411, 0.0651; one sign change | yes |
| Density basins, LiH | separatrix traced from the bond point, volume quadrature | N(Li) 2.08983 (page 2.08982) | yes |
| Density basins, HeH+ and water | own follower and rays | 1.94726 / 0.05274; 9.2530 / 0.3735 | yes |
| Heavy-atom spread across weights | from the above | 0.743, 1.784 | yes; needs R5 |
| Electrostatic, LiH | separatrix through the axial saddles and the ring point | N(H) 0.99999, L(H) 0.23630 | as residuals only (R3) |
| Electrostatic, water | own follower, one fine and one coarse resolution | consistent with page within 3e-4 | 3 decimals (R3) |
| Electrostatic, HeH+ | separatrix, volume quadrature | N(He) 1.59261, N(H) 0.40739 | N yes (page 1.5926 / 0.4074); fractions no (R2) |
| Force surfaces | own follower with the attractors as destinations | section 1, R1 | water no (2 decimals at most); LiH, HeH+ to 3 decimals |
| Dirac table, Z = 1, 40, 80 | closed-form n = 2 radial functions, checked in the radial equations; own roots and counts | every entry reproduced; S(0)/J0(0) = -0.8119 | yes (R10) |
| H 2s off-centre spheres | own quadrature | R = 2.02089, 4.00519; max |grad rho . n| 8.65e-4, 1.000e-4 | yes |
| libqtaim comparison | JSON only (not rerun) | table matches `data/lib-*.json` | yes |

The claim that the force check "leaves 0.0122" is numerically right but its description (paths whose step shrank
away) names the symptom of converging to an attractor (R1).

## 4. The factor 32 pi (`NOTES.md` item 14)

Confirmed. `build/handoff/dirac-boundary/extra.py` uses rho = (2-r)^2 exp(-r), without 1/(32 pi). The true maxima on the
two spheres are 0.086915 and 0.010053 unnormalised, 8.646e-4 and 1.0000e-4 normalised, so the page's 8.6e-4 and 1.0e-4
are right. The figures 8.690e-2 in `extra.log` differ from 0.086915 only by sampling on 200 Gauss nodes. The values
quoted in `dirac-boundary/DERIVATION.md` section 2 (8.7e-2, 1.0e-2) should be corrected there or marked unnormalised.
That is an internal document and does not affect this page.

## 5. Citations (web search, abstracts and bibliographic records only; no full text read)

| reference | result |
|---|---|
| Bader 1990, Oxford University Press (Clarendon) | confirmed |
| Hirshfeld, Theor. Chim. Acta 44, 129 (1977) | confirmed |
| Becke, J. Chem. Phys. 88, 2547 (1988) | confirmed |
| Bultinck, Van Alsenoy, Ayers, Carbó-Dorca, J. Chem. Phys. 126, 144111 (2007) | confirmed |
| Additions of R12: Schwinger; Nalewajski and Parr; Lillestolen and Wheatley; Mayer and Salvador; Martín Pendás and Hernández-Trujillo (article number from one search listing; DOI 10.1063/1.4755326) | confirmed as records |

No `[read]` mark is used, correctly.

## 6. House rules

- XML parse of the page: passes. No `!`, no backticks, no `mathvariant="bold"`, no `claude.ai`, no raw `$` or template
  marks; SVG colours are `#rrggbb` or `none`; each figure has an `aria-label`; no duplicate or dangling ids.
- Self-contained: terms are defined on the page; no reference to private or internal documents.
- Tone: neutral; no quotation and no commentary on persons. The opening is a neutral question.

## 7. After the changes

Done; see the second round at the top. The sections below the verdict record the first round.

## Realignment (2026-12-11)

- **Page:** `site/articles/qa-q021-boundary-laws.html`, sha256 `4776a322dd8f581f9b8ba4078c162a67982337ee159318c69875c42dab8f9b01`. Before this realignment (commit 56981f8): `9654317604f3c06a98675cfa0fdb66095eee76208d59bc73728216dc8064778c`.
- **Verdict:** full review done by the Wolfram AI on 2026-12-11, final verdict PASS (see below); second read (see below): PASS; Codex full review (see below): PASS. The verdict above holds for the text before the realignment only (the first lines above name the page text that was reviewed, sha256 `e39d88fdfdb12e74cddfd18029e2f0bf279650b66b164e1d25143ca062186818`; the page at 56981f8 had changed since, so the earlier verdict does not cover that hash exactly either).
- **Class:** content and framing. The opening (already a neutral question) is unchanged, but claims and framing were added. The page therefore needs a full review and does not qualify for the quick diff check that is reserved for changes of names, terms, spellings or links only.
- **Reviewer:** the Wolfram AI (model gpt-5-mini through Wolfram AI Access, `LLMSynthesize`), approved by the maintainer on 2026-12-11 in place of the Codex review that the usage limit blocked (every `codex exec` run stopped at once with "You've hit your usage limit" until 2026-12-16). It is a different model family from the author and it is not infallible; each of its findings was judged, as listed below.
- **What changed:** A new first short answer states the rule used here. The three layers start from the calculation, say that the action does not choose the region, and give the selector postulate in place of 'a definition, not a law'. The six requirements of a selector are named (state and gauge, regularity and singular set, basins cover space, frame, limit of large c, nuclei and nodes), with S1 to S6 in parentheses in the first table only; the two property tables use the names, and step 3 of section 10 points to the table instead of 'S3'. Section 4 is retitled ('What Schwinger's Principle Gives for a Region'); its last bullet and closing paragraphs state that the first-order action is stationary under every variation of the surface, that the full action is not where E^2 > B^2 everywhere on a closed surface, which tested criteria do not determine an atom, what Lean proves and what it does not. The Instances table and the two property tables list J0 (the selector postulate) before the density, which is the nonrelativistic case. Section 11 has a heading that is not a question, and 'the three choices' becomes the selector postulate. American spelling (behavior, centered, favor, labeled, neighboring, quantized). Title reads AIM.
- **Numbers:** compared token by token with commit 56981f8. Digit tokens added: 0 x4, 2 x4, 4 x3, 6 x1, 7 x1, 8 x1. Removed: none. The added tokens are the superscript 0 of J0 (three tokens), the zero of the zero-flux condition in one bullet (one token), the exponents 2 of E^2 and B^2 (four tokens), the factor 8 of 8 pi, and cross references to sections 4 (three), 6 and 7; none was removed. SVG blocks (two figures) are identical to the baseline, and five tables changed in wording or order (headers, row order and the text of cells; no numerical value). Everything else, including every value from a computation, is unchanged.
- **Data:** The computed regions come from research code whose data are not in the repository; the check made here is that no number changed.
- **Checks made by the author, not an independent review:** the file parses with `xml.etree.ElementTree` inside the builder's wrapper, with no bold `mathvariant`, exclamation mark or backtick; the preview build reports 0 problems; spelling, the word "wall" and the use of "QTAIM" were scanned, and the page was compared with commit 56981f8 for words, digits or punctuation that a lost trailing space of an edit would have joined to the next word or to an inline tag (none found; the matches left are superscripts and file names, and, where a footer still has two adjacent spans, the same spans as in the baseline). Claims about the register, the Lean files and the notes were compared with lean/POSTULATES.md, lean/QtaimProofs/SelectorDetermination.lean, lean/QtaimProofs/Bridges.lean and HANDOFF.md Part 11: Selector postulate (E9), determination theorem, exists_const_regional_value, netFlux_zero_not_unique, pointwise_flux_zero_boundary_peak, regional_value_zero_of_vanishing (SelectorDetermination.lean), lagrangian_zero_of_diracAt (Bridges.lean), HANDOFF.md Part 11, and the six requirements of section S of lean/POSTULATES.md. The comparison corrected imprecisions before the commit: the regional-value result now carries its hypotheses, the net-flux example is stated for a periodic model, and the citation names Bridges.lean as well as SelectorDetermination.lean.
- **Not done:** the reviewer cannot open links or run commands, and it checks numbers only against the data in the package; see the full review below for what that left unchecked.
- **Status:** left to the coordinator, who owns site.json. The final round of the Wolfram AI review passed with no blocking finding; the focused second read of the flagged items passed (see below). The Codex full review (see below): PASS. The numbers of the page are those of the earlier reviewed text; the realignment adds none.

### Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 2. **Final verdict:** PASS, no blocking finding.
- **What the final round read:** `new.html` (the page source with its figure blocks replaced by a placeholder; sha256 `421f1e06287f579f47d10a9ffa3f97ae8c03d119f640b59ebfa911ba38faa541`; the omitted blocks are byte-identical to commit 56981f8) and `new.rendered.txt` (the text edition; sha256 `8523a084b5521a204f39280f4aa9eddbc4c83d577dd15b0414497cc1a24a9301`), with the word diff against commit 56981f8.
- **Committed page:** sha256 `4776a322dd8f581f9b8ba4078c162a67982337ee159318c69875c42dab8f9b01`. The final round read the page before the wording about proof status was changed (next entry); the rest of the page is the page the final round read. After that the page was changed again, in answer to the Codex review (below).
- **Wording about proof status (2026-12-11, after the final round):** under the rule that 'proved in Lean' is said only of the 18 headline statements (1 to 14 approved; 15, 17 and 18 recorded as approved; 16 approved by the maintainer, its record to follow), section 4 no longer says that 'these three statements are proved in Lean'. The first (a divergence sets the regional value of an integrable density to any number) is the approved headline statement `Determination.exists_const_regional_value`. That zero net flux does not select a region is the approved headline statement `OpenAtom.Line.net_flux_does_not_select`, for a free wave on a line; for the periodic model (`Determination.netFlux_zero_not_unique`, `Determination.pointwise_flux_zero_boundary_peak`) and for the value zero that the first-order Dirac density gives every region (`Determination.regional_value_zero_of_vanishing`, from `Bridge.lagrangian_zero_of_diracAt`) the page now says that Lean checks the proof, in supporting statements that are not approved headlines. No claim, number or equation changed; the join check was run on the result, and its only flags are the dotted Lean names. The second read (below) covers this wording.
- **Round 1** (verdict PASS; three minor findings):
  1. Minor, section 4: the clause 'which the project's notes expect over almost all of a molecule' is a physical expectation presented without a hypothesis; the replacement says that the regional action 'need not be stationary'. Rejected: the clause already marks the statement as the notes' expectation, which is the status HANDOFF.md Part 11 gives it, and the replacement weakens the condition wrongly: where the density is positive everywhere on a closed surface, the regional action is not stationary, not merely possibly so.
  2. Minor, section 1: the Short Answers sentence on the determination theorem does not point to its hypotheses (it says 'under stated hypotheses' but not where they are stated). Applied in a different form: the sentence now links the glossary entry 'determination of the atoms', which states the hypotheses. The reviewer's list (smoothness, positivity, decay, countability, tameness) was not used: it leaves out the region hypotheses of the register entry and would duplicate the glossary.
  3. Minor, section 4: the page cites 'lean/QtaimProofs/...' while the package holds the files without that directory. Rejected: the page cites the repository's real paths; the flattening was an artifact of the review package, and a path without 'lean/' would be wrong.
- **Round 2** (verdict PASS; no findings):
  1. No finding. The reviewer confirmed the glossary anchor against the anchor list, the link against the slug list, and the Lean statements against the inlined files.
- **What the reviewer could not check:** It cannot open links or run commands, and it checks numbers only against the data in the package. The computed regions, integrations and figures of this page come from research code and data outside the repository (the page says so), so it could confirm only that the realignment changed no number; it recomputed no value. It read the Lean statements as inlined text and did not run them.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on the flagged items:** verdict PASS. One read; nothing changed after it, so no re-run was needed.
  - **Flagged items (from the former Gemini recheck note):** The realignment added mathematics to this page (section 4: the stationarity of the regional action under variations of the surface for the first-order matter action and, where E^2 > B^2 on the surface, its failure for the full Dirac-Maxwell action; the three results on regional values and net flux); the recheck covers these, and the wording about proof status.
  - **What the last read took:** `new.html` (the page source, figure blocks replaced by a placeholder where the page has figures; sha256 `29a099dbdc7564e6e4b55ebd4ec8affcfc77971e6cfcb7aa5957d2727819986b`) and `new.rendered.txt` (the text edition; sha256 `704f49c97a8f11caae9a0b675a0cad64f097d7b494d5c0b02a49428c6a5c8c32`). The page the last read took was the committed page at that time; it was changed afterwards, in answer to the Codex review (below).
  - **Findings of the last read (second1; verdict PASS):**
    None.
  - **What the reader could not check:** It did not run Lean or any code and did not inspect notes or files outside the package. It did not recompute from first principles or from data the project's expectation that E^2 > B^2 holds over almost all of a molecule. It checked the argument for the shape derivative as the page states it (the sign follows from a positive integrand), and it checked that each Lean citation corresponds to a statement in the excerpts and whether that statement is one of the 18 approved headline statements.

### Full review (2026-12-11): Codex gpt-6-astra ultra

- **Runs:** 2. **Final verdict:** PASS. Four wording changes were made after the second run. The third Codex run could not start (usage limit); a focused Wolfram AI read (gpt-5-mini) of them passed with three minor findings, which were applied, and a second read (gpt-5.4) of the corrected text passed (see run 3).
- **What the last run read:** `page/new.html` (the page source; sha256 `267083c429819707fe44fa4cbaa143e6588110c716ad770287df3cd22bd88ee1`) with the word diff against commit 56981f8, the review record of the page with the outcomes of later reviews removed, the Lean tree, the notes (HANDOFF.md, STATE.md, AGENTS.md) and the pages linked from this page, as of dev-1.11.0. The committed page has sha256 `4776a322dd8f581f9b8ba4078c162a67982337ee159318c69875c42dab8f9b01`. The page was changed after the last run: four changes were made after the run: the cone example of section 3, the hypothesis of the shape derivative of the full action (on the surface and not on the volume, as in the corrected notes, HANDOFF Part 11, commit 98b0b3d), the cell on vanishing traction and the cell on closed surfaces of the stress row (both now say that the overdetermination is a genericity argument and not a proof, as the concordance does, section 5.3); the focused read of run 3 with gpt-5-mini read these and its three minor findings were applied after it; the read with gpt-5.4 read the corrected text.
- **Run 1 (first run)** (verdict CHANGES REQUIRED; 7 blocking, 3 minor):
  1. Blocking: Section 4, 'It is sufficient for the net condition and not necessary': pointwise zero flux on the initial surface gives a zero value of the net flux, not a zero variation (hydrogen 2s: the spheres of radius 2 and 4 have pointwise zero flux but their net flux changes to first order). Applied: requiring the zero flux throughout the admissible variations is sufficient for the net-flux variation to vanish, but not necessary.
  2. Blocking: Section 4, the sentence on Lorentz covariance omits the hypotheses of the approved headline and concludes more than the headline states (it says nothing about a surface or a flux). Applied in my own wording: the hypotheses are stated; the divergence is fixed only up to a constant multiple of the d'Alembertian of the scalar density; currents with equal divergence and different local components exist; the headline says nothing about a surface or a flux.
  3. Blocking: Section 4, 'stationary under every variation of the surface' and 'not stationary under normal displacements': no variation class and no proof status for the matter shape derivative. Applied. Matter: with the on-shell field fixed, zero value and zero first variation under changes of the region; follows from the approved no-displacement-term headline with the field variation set to zero. Full action: fixed fields, unconstrained smooth normal displacements of a regular closed surface, finite action; where E^2 > B^2 on the whole surface an outward displacement gives a positive first variation; sign-changing displacements can leave it at zero.
  4. Blocking: Section 1, 'a condition on a single number per region still leaves whole families of surfaces' is broader than the tested results (a scalar functional can identify one region). Applied: 'the net-flux conditions tested here leave families of regions'.
  5. Blocking: Sections 5 and 6, the expression for the momentum flux is not gauge invariant: it needs the real-orbital, zero-vector-potential scope. Applied: the scope is stated, a gauge-invariant extension is given, and the gauge cell now reads 'yes when written with covariant derivatives; the displayed zero-field expression uses third derivatives of the orbitals'.
  6. Blocking: Section 7, the comparison of the divergence of the momentum flux with the external force applies a one-electron identity to many-electron Hartree-Fock states. Applied: electron-electron forces also enter, and a finite Gaussian basis adds residuals.
  7. Blocking: Sections 6 and 7, unconditional claims about the nuclei (singular, diverges, maxima at nuclei). Applied to the three cells, in words (no new digit): smooth for finite Gaussian expansions; exact Coulomb states may have nuclear singularities; the magnitude grows as the inverse square of the distance for an exact one-electron Coulomb state with nonzero density at the nucleus, nodes can weaken or remove it; nuclear attraction depends on the state and its cusp behavior.
  8. Minor: Sections 6 and 8, the ratio of the scalar density to J0 'at the nucleus' is a limit of two diverging densities. Applied in the sentence and in the table cell.
  9. Minor: Sections 3 and 6, four table cells overstate (level sets, traction, weights, stress at repeated eigenvalues). Applied, with the replacement cells proposed.
  10. Minor: Section 7, L = K - G is equated with a regional integral. Applied: N(Omega) and L(Omega) are defined as integrals of the densities over the region.
- **Run 2 (re-run after the changes)** (verdict PASS; no finding):
  1. The run confirmed that the ten changes of the first run are correct and complete.
- **Run 3 (requested after the second run):** Codex round 3 not run (quota until 2026-12-18 22:23); focused Wolfram AI read instead. The four Codex attempts (q041, q021, q071, coverage) stopped at once with exit code 75 ("You've hit your usage limit ... try again at Dec 18th, 2026 10:23 PM"), and the coordinator's rule was to stop and record this. The focused read (2026-12-11, gpt-5-mini through Wolfram AI Access, by the review server) took the text that no reviewer had read, named as the flagged items in its prompt; it took `new.html` (the page source, figure blocks replaced by a placeholder; sha256 `ae6bbbb918c8c4db521d2bdf68bc3f981d0c6a2e7c1f74d8ed092edf6b36b421`) and `new.rendered.txt` (sha256 `465f714637415ba2aa7648732786a46487d33c6ef12eae6662e3099c8552cafc`), the corrected notes and the concordance of dev-1.11.0. Verdict PASS. Findings: 1. Minor, section 3: 'spherical density' is ambiguous; it should be spherically symmetric. Applied. 2. Minor, section 4: the displacement in the first-variation sentence should be called normal. Applied. 3. Minor, section 3, the traction cell: 'counting conditions suggests' should read 'suggest'. Applied. What it could not check: it did not run Lean or external code and did not recompute the numerical data. It re-derived the cone example and compared the traction and eigenvector rows with the notes and the concordance. The three corrections were made after the read and were not read. A second focused read, with gpt-5.4 (2026-12-11, Wolfram AI Access, the review server; the package had no personal data) of the text as it then stood, including the corrections that followed the first read: verdict PASS, no findings. It re-derived the cone claim for a spherically symmetric density, the shape-derivative statement with its hypothesis on the surface, the condition for vanishing traction and the genericity wording of the two cells. It took `new.html` (sha256 `1e3cb134d440d43d84a9898d29133cf588ff3bbb10444c4431d83899b958b0fa`) and `new.rendered.txt` (sha256 `0f89c7490b30a3d1aa60b945fb6dcce10e27d6f27e595b9e2e3586e12bd1e67b`). What it could not check: the unflagged parts of the page, Lean, the research-code data.
- **What it re-derived (last run):** About thirty items: additivity and the weights; the determination argument; field-line surfaces and the integrability condition; the hydrogen 2s spheres (radii 2 and 4, and the displaced spheres); the regional functional with the parameter lambda, steps 1 to 3 and the variation of the net flux; the shape derivative of the regional action; the constant that sets the regional value; the periodic model and the free wave; the vanishing of the first-order Dirac density; the momentum flux and its divergence; the two scalar densities; the flux of the gradient of J0 through a small sphere; Gauss's law and the basin counts; the Dirac radial equations and every radius and population of section 8; the Hirshfeld weights; the weighted balance laws; the weighted kinetic energy; the intermediate-value argument for the parameter families.
- **Numbers (last run):** The added digits are formula constants and section references (and the zero of the zero-flux condition in the corrected bullet); fifteen tables, five changed by wording or order; the radii and local flux maxima of the displaced hydrogen spheres, every radius and population of section 8, the spreads of the weights and the extrapolation 2(0.4104) - 0.4134 = 0.4074 recomputed; 22 closure rows, 12 basis-change rows and 5 library-comparison differences are compatible with rounding. The molecular populations, residuals, attractor positions and the plotted research data could not be regenerated.
- **Citations (last run):** The eight cited Lean declarations exist and were checked; the selector requirements match the register; nine bibliographic entries (Schwinger, Nalewajski and Parr, Lillestolen and Wheatley, Mayer and Salvador, Martin Pendas and Hernandez-Trujillo, Bader, Hirshfeld, Becke, Bultinck and coworkers) agree with the records; the eight article titles, page ranges and DOIs are not printed on the page and could not be certified.
- **What the reviewer could not check:** The research-code data of the molecular regions; a replay of Lean; the full proof of the basin-coverage theory and of the Lorentz matrix classification; external literature.

## Cross-page sweep (2026-12-12), item 11: the proof-status rule (67 approved statements)

- **The rule applied:** "proved in Lean" is used of exactly the 67 theorems recorded in `lean/approvals.json`, and "Lean checks the proof" of every other Lean statement. The eight Lean names this page cites were compared one by one with the 67; every one is among them, so the labels "approved headline statement", "that headline" and "supporting statements, not approved headlines" are gone and each statement is said to be proved in Lean. Where two labels stood side by side in one passage, both were removed.
- **Changed in the page** (section 4, "What Schwinger's Principle Gives for a Region"):
  - "this pure shape statement follows from the approved headline statement on the absence of a displacement term, with the field variation set to zero (Action.regional_action_derivative_of_vanishing, proved in Lean)" now reads "... follows from the theorem on the absence of a displacement term, ... (..., proved in Lean)" ("theorem" is the word the page q071 uses for the same statement; "the statement on" would have repeated "statement"). Among the 67. The hypotheses (continuously differentiable fields, continuous potentials, regions in a compact set that vary continuously in measure) are unchanged.
  - "(the approved headline statement Lorentz.covariant_divergence_and_free_component, proved in Lean). That headline says nothing about a surface or a flux" now reads "(Lorentz.covariant_divergence_and_free_component, proved in Lean). That statement says nothing about a surface or a flux". Among the 67; "That headline" lost its antecedent and became "That statement".
  - "The first of these three statements is an approved headline statement, proved in Lean (Determination.exists_const_regional_value)" now reads "... is proved in Lean (...)". Among the 67.
  - "That zero net flux does not select a region is an approved headline statement for a free wave on a line (OpenAtom.Line.net_flux_does_not_select)" now reads "... is proved in Lean for a free wave on a line (...)". Among the 67.
  - "for the periodic model Lean checks the proof (Determination.netFlux_zero_not_unique and Determination.pointwise_flux_zero_boundary_peak, supporting statements, not approved headlines)" now reads "for the periodic model, the net-flux equalities and the example of a boundary peak are proved in Lean (... and ...)". Both names are among the 67. The words name what the two statements prove (as the pages q020 and action-balance do), so that "proved in Lean" is not read as covering the elementary remark about the maximum, which is not part of the Lean statements.
  - "For the value zero that the first-order Dirac density gives every region, Lean checks the proof (Determination.regional_value_zero_of_vanishing, from Bridge.lagrangian_zero_of_diracAt, supporting statements, not approved headlines)" now reads "That the first-order Dirac density gives every region the value zero is proved in Lean (Determination.regional_value_zero_of_vanishing, from Bridge.lagrangian_zero_of_diracAt)". Both names are among the 67.
- **Not changed:** the paragraph on the full Dirac–Maxwell action, including the one-sign statement ("Where E² > B² on the surface itself, except on a set of zero area, ...") and "is derived in the project's notes and is not yet proved in Lean" (no Lean statement exists). The table of requirements of part 2 ("proved or assumed by name") is about a selector, not about Lean. No statement on this page stays at "Lean checks the proof", because none is outside the 67.
- **Review:** these edits are read by a focused pass (the section "Focused read of the sweep commits (2026-12-12)" below). The status in `site.json` is not changed.

## Focused read of the sweep commits (2026-12-12)

- **Reader:** Wolfram AI, gpt-5.4 through Wolfram AI Access (LLMSynthesize, review server, Wolfram Language 15.0.1), 2026-12-12; one package for each group of sweeps. Packages and reports: `build/review-packages/sweep-2026-12-12/` (git-ignored; folders `round1` to `round4`, `reports`). No package carried a personal name, an e-mail address, a home path, the approvals file or `STATE.md` (scan: 0 hits). Codex was not called (quota until 2026-12-18 22:23).
- **Scope:** the change of each sweep in its context (word-level difference of the page text), the passages of the whole site on the same subject (coverage lists), and the rule the change must meet. This is not a full read of the page: the earlier reads in this record stand for the text that these changes did not touch. A round counts as read only for the text of its package.
- **Commits read:** 5005a99 (sweep 11: the proof-status rule).
- **Rounds and findings:**
  - **Package P6 (sweep 11: the proof-status rule of 1.11.0, 67 approved statements), one round (run 02:21): CHANGES REQUIRED, two blocking findings, both on the selector page, and four advisories.** The reader found every new "proved in Lean" on the changed pages to be a statement among the 67 (names only, from `lean/approvals.json`), every statement not among them left at "Lean checks the proof", no window of the whole site (audit of all pages) in which a statement among the 67 is still called supporting or not approved or one outside them is called proved, the counts and lists consistent (22 approved statements in the first table of the action page and in the selector page's list, 14 others on the selector page; 14 statements in the table of the Lean page), and no changed sentence stronger than the plain words, assumptions and limits of its statement. No finding on this page.
- **Final state:** no blocking finding is open on the text that these commits changed, apart from the follow-up wording after the proof-status read where it is named above, which was not read again. The status in `site.json` follows the table that the maintainer accepted (`reviews/site-merge-2026-12-12.md`).
- **sha256 of the page after the last commit read:** `362b6ad349fcf9d8ee73cd6734bcade4240e9d9fa8f63bd1289f9f72a33db803`.
- **sha256 of the prompt of each round:** P6: `6440ba0ac4ba310e0a6b4ebc5cb57c34bc7534f6ca1bf7a0ede7ad1a454708a0`.
- **Could not check:** The reader could not run code, open links or read files that the package did not inline. The reader could not run Lean, the site builder or the audit scripts, and could not open files that the package did not inline (the page sources, `lean/approvals.json`, `lean/annotations.txt`, `lean/axioms.txt`); it recounted the selector table from the changes and the preparers' tables, not from the page.
