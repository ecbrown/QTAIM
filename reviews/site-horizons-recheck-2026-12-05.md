# Independent re-check: numbers and citations of the four horizon pages

Applied on 5 December 2026 on the maintainer's earlier go (publish the re-check's corrections after its verdict); the two Deep-Dive II notices were added in the same step. Scripts are not yet in a repository.

Date: 2026-12-05. Pages `research-lchem-subsystem-horizons` (hub), `research-horizon-ehrenfest-stress` (Deep-Dive I),
`research-horizon-noether-spacetime` (Deep-Dive III), `research-horizon-dirac-compton-surface` (Deep-Dive IV), as at
master `947195a`; they, their figures, cards, banner lists and records are unchanged up to master `ecdf295`. Research
code rfwb `572ec03`. The reviewer, an AI agent, wrote none of the pages or the changes of 5 December. Mathematics was
not re-reviewed beyond the statements named.

Numbers were traced to the research script outside the repositories (`interrogate_lchem_horizons.py`, sha256
`9915dd8d...3915`, and `lchem_horizon_interrogation_results.json`, `c8b767d6...50ab`, in an Antigravity scratch folder),
to one inline command in that session's log (step 6126: the singlet transition moments, the line collar and Li2), to the
driven study's `gates.json` (rfwb) and to the hdp-mass-ramp data. The script was read, not executed. The re-computation
is the reviewer's own code (list below).

## Verdicts

| Page | As published | With `hz_apply.py` applied |
| --- | --- | --- |
| Hub | CHANGES REQUIRED | PASS (numbers, citations), three attributions marked not yet verified |
| Deep-Dive I | CHANGES REQUIRED | PASS, three attributions marked |
| Deep-Dive III | CHANGES REQUIRED | PASS, three attributions marked |
| Deep-Dive IV | CHANGES REQUIRED | PASS, five attributions marked |

The PASS covers the target tree `~/.cache/qtaim-horizon-recheck/target/` (master `ecdf295` with the script applied,
`docs/` rebuilt, nothing committed), or a further merge of master that changes none of the four articles, their figures,
cards, banner lists or figure-manifest entries (record conflicts resolved by keeping both blocks). With
`--without-wording` the same holds for the numbers, citations and banner removals; that variant was applied and built
(0 problems) but is not the target tree.

## Findings beyond the audit of 4 December (ranked)

1. **Li2 (hub row 10) is wrong by a factor of about three.** The research slab was integrated only to 5 bohr from the
   axis (the HeH+ grid). Over the whole slab |z| < 1.1440 bohr: N = 0.7516, L = +0.00609 Ha (volume integral and
   -(1/2) times the plane flux agree to 1e-15). With the cut at 5 bohr the published 0.696 and 0.0177 come back.
2. **B2- (hub row 6) cannot stand.** The research UHF solution reproduces (E = -49.051858) and is internally unstable
   (stable solutions lie at -49.1106 and -49.1145 with S^2 about 2.1). At the quoted total-density "wall" z = 0.29086
   the curvatures are +0.020 (x), -0.050 (y), -0.017 (z): a (3,-1) point by signature, but the density is a maximum along
   the axis, so the zero-flux surface through it contains the axis instead of crossing between the atoms. The beta point
   0.18672 is the same kind (+0.001, -0.071, -0.011). The alpha point was "not found" because the search stopped at
   0.4 bohr; the alpha density has an axial minimum at -0.450, with all three curvatures positive there. The value
   1.2387e-3 itself reproduces. Withdrawn on the hub.
3. **HD+ (hub row 1, Deep-Dive IV) is a one-term estimate.** c_u = 6.887e-5 and N(D) = 0.500058 reproduce (6.883e-5;
   1sigma_u only, integrated across the midplane). The coupling -(1/2)(1/M_p - 1/M_d) grad_R.grad_r also has the nuclear
   wave-function term and the rotation of the orbital with the axis. A first-order calculation with all terms and the
   whole sigma_u resolvent gives N_D - N_H = 6.839e-4, bond-point shift -4.144e-4 bohr; the fixed-R finite-mass study
   has 6.814e-4 and -4.131e-4. The model charge density has axis zeros at -1.2726, -0.7345 (around D at z = -1) and
   0.5456, 1.4871 (around H): "z = +-0.5455" holds on one side only. "Destroying Morse (3,-3) topology" has no
   computation.
4. **HeH+ cuts.** The "electrostatic" L is a plane through the axial field zero, not a surface of E_tot. Plane:
   q = +0.60254, L = -0.21892 (agrees with the audit). The surface itself, traced here: Q(H) = +0.58375, L = -0.24793
   (volume and surface forms agree to 3e-13; the flux through a far cap returns Q to 1e-10). Ehrenfest: L was never
   computed; plane z = z_Ehr: L = -0.19467; the surface cannot be closed from that zero (the traced force line ends at a
   further zero of -div sigma at (2.362, -0.930)). Bader surface: N(H) = 0.065998, q = +0.93400, |L| = 2e-13. In
   cc-pVTZ the proton-side density maximum lies on the axis at z = 1.368, 0.095 bohr from the nucleus (no cusp), and the
   small N(H) depends on that. The zero of -div sigma is 0.8328; by the other route, the root of -rho E_tot + F_xc, it is
   0.8112, so only the first digit of z_Ehr is independent of the route.
5. **Transition moments** (singlet roots, quadrature split at the cut): q = 0.273039, length 0.511440 (origin at He,
   not stated on the page; 0.111930 about H), velocity 0.163776, difference 0.347664, surface term 0.345346, residual
   2.318e-3; whole molecule: 0.803405 against 0.802174.
6. **Compton collar.** Even as a line integral the values carried a quadrature error (split at the wall: 5.702e-7,
   1.461e-7, 3.675e-8), and the line chosen (0.25 bohr off the axis) sets them: -2.3e-4 on the axis, -9.9e-7 at
   0.5 bohr. Its unit is Ha/bohr^2. Removed. The page's collar norm O(sqrt(lambda_C)) is right: a one-dimensional
   free-particle test gives negative-energy weight |psi(x0)|^2 lambda_C/(2 pi).
7. **The smooth Compton skin is not Furry's.** The research record `spec/action-principle.md` (I4) shows that for a
   no-pair state (Lambda+ psi = psi) the projected indicator has the unsmoothed expectation, and calls a smoothing at the
   Compton length a modelling choice, not a consequence of Furry or Schwinger. The hub and Deep-Dive IV wrote "Furry's
   Compton POVM skin" with Furry 1951 and Foldy and Wouthuysen 1950 as sources. Now: the projection is theirs (both
   marked not yet verified), the skin is stated as this page's proposal, and the names in figure 1, a block heading, the
   suite list, the Deep-Dive IV description and card are changed.
8. **Smaller ones.** Deep-Dive I Frobenius value -3.888e-3 should be -3.889e-3; z_ES is 0.765584 (linear interpolation
   gave 0.765585); g.curl g = -5.7e-13 is step-dependent round-off (1e-7 to 1e-11 here); the H2O2 geometry was stated
   nowhere, and with Cartesian d functions det = 9.65e-3 and the Frobenius value -5.99e-3. 6.79e-11 is the closure after
   adding the finite-basis residual 2.07e-6. 0.4134 e is the saved value (0.413373) over 8 to 92 percent of a half
   period, not a half period; exact H2+ states give 0.413280 (populations differ by 5e-5 from the study's basis).

## Number ledger

V verified (re-computed), T traced to saved data only, W wrong, N not reproducible or by construction.

| Page, place | Published | Status | Re-check |
| --- | --- | --- | --- |
| Hub s.2, row 7; DD I | H2O2 midpoint (-0.281493, -0.274561, 0.127165), det 9.828e-3 | V | same (spherical d) |
| Hub s.2, row 7, fig.; DD I table, fig. | v3.curl v3 = -3.89e-3 | V | -3.88870e-3, analytic and finite difference |
| DD I s.1 | -3.888e-3 | W | -3.889e-3 |
| Hub s.2; DD I s.1, fig. | g.curl g = -5.7e-13 | N | identically zero |
| Hub fig. | lambda_C = 0.00730 | V | |
| Hub s.3, row 1, fig.; DD IV | collar 5.7e-7 Ha, lambda^2 | W | finding 6 |
| DD IV table | lambda 7.2974, 3.6487, 1.8243e-3 | V | |
| DD IV table | 5.720e-7, 1.465e-7, 3.686e-8; ratios 3.90, 3.98 | W | line only; removed |
| Hub s.3; DD III | 0.4134 e | T; own value agrees to 0.413 only | 0.41328; finding 7 |
| DD III | 6.79e-11 | T | gates.json 6.7916e-11, with residual -2.066e-6 |
| Hub s.3; DD IV fig. | 3.66025 | W | 3.661901 (linear response; finite difference at 0.001: 3.661885; at 0.01: 3.660246) |
| Hub row 1 | H2+ L = 0 | V | symmetry |
| Hub row 1; DD IV | N(D) 0.500058, N(H) 0.499942, c_u 6.887e-5 | W | finding 3; 0.500340, 0.499658: basins of the conditional electron density at fixed R, not of Gamma_chem (`MASS_RESPONSE_HANDOFF.md`), and the pages now say so |
| DD IV fig. | Delta N = 1.16e-4 | W | 6.81e-4 |
| DD IV | Q(H) = Q(D) = 0.500000 | V | symmetry |
| DD IV | m_p 1836.1527, m_d 3670.4830; 1836x-3670x | V | CODATA 2018 as in the library |
| DD IV | sigma_D 0.07050, sigma_H 0.14092 | V | model widths 0.070496, 0.140922 |
| DD IV | zeros at z = +-0.5455 | W | finding 3 |
| DD IV table | 0.00365, 0.3856, 0.9773; 0.99997, 0.7411, 0.0229 | V | algebra and libqtaim 1.4.0 |
| DD IV table; hub rows 1, 11 | Gamma_e = 1.000000 | N | normalisation of a typed spinor |
| DD IV table; hub row 11 | 90 deg; 102.68 deg, 1.25, -0.219512 | V | typed spinors, not solutions |
| Hub s.3, DD IV | B and Coriolis shifts zero | N | literal 0.0 in the script; derived for a non-degenerate real ground state; "(all orders)" has no computation |
| DD IV fig. | 0.0 Ha global energy drift | N | not computed |
| Hub row 2; DD III | q^tr = 0 on a j01 surface | N | no surface computed |
| Hub row 2; DD III, fig. | 0.3427; 0.25992, 0.49469, 0.15202, 0.34266; 2.7e-3 | W | finding 5 |
| DD III, fig. | 0.34534 | W (5th digit) | 0.34535; the figure's 0.3453 stands |
| DD III | omega 0.967533, z_BCP 1.272867 | V | |
| Hub row 6 | B2- +-1.24e-3 | N | finding 2 |
| Hub row 6 | H2 G_Du = K_Du | N | holds for each half-space bounded by the midplane (symmetry); the script's check subtracts a quantity from itself |
| Hub row 8; DD I | z_Ehr 0.832836; 1.272867; shift -0.4400; "nearly half a bohr" | V | z_Ehr and the plane L belong to -div sigma of the basis function: -rho E_tot + F_xc differs by 3 % at z_ES and by orders of magnitude beside the proton (`heh_fxc.json`) |
| Hub row 8; DD I table, card | G != K for the Ehrenfest cut | N as published | plane: -0.1947 |
| DD I | z_ES 0.765585 | W (6th digit) | 0.765584 |
| DD I table, fig. | Bader Q(H) 0.9215 | W | 0.9340 |
| Hub row 9; DD I text, table, fig. | Q 0.5813, L -0.23165, -0.2316 | W | finding 4 |
| DD I | F_xc points from H toward He | V in direction | negative for 0.023 < z < 5 on the axis; its size is not monotonic |
| Hub row 10; suite list; DD IV | ELF = 1 on H2+, HD+, RHF H2 | N (typed 1.0) | derived for one real orbital: clamped nuclei only for HD+ |
| Hub row 10 | Li2 L = +0.0177 | W | finding 1 |
| Hub s.4 | "verified numerically by InterrogateHorizonsLChem.wls and libqtaim v1.5.0" | W | the file checks identities on a model density and typed-in values |
| Hub s.3 | collar norm O(sqrt(lambda_C)) | V | finding 6 |
| Hub rows 3-5 | SR-ZORA, F_xc monopoles, field energy | no number | derived statements, not computed |

## Citations

Read now, in the local copies: Bader 1990, section 6.1.2 (eqs. 6.11-6.16: translation generator, atomic force law;
supports Deep-Dive I), section 8.3.1 (eq. 8.100; Deep-Dive III), eq. 5.103 (the stationary, non-relativistic subsystem
hypervirial statement; the hub's 4D sentence needed that qualification), section 8.5.4 (basin and surface terms of a
response; it does not give the gradient-ray formula of Deep-Dive IV). Doran and Lasenby 2003, section 11.5 (gl(n) as
bivectors of G(n,n); hub, Deep-Dive I) and eqs. 5.4-5.5 (signature; Deep-Dive III).

Not read, per the research code's records: Baer and Strohmaier 2001 (recorded there as read on arXiv; the theorem
matches the sentence); Godfrey 1988, Bader 1980, Anderson and Ayers 2011 (abstracts); Nielsen and Martin 1985, McWeeny
1960, Hestenes, Foldy and Wouthuysen 1950, Furry 1951, Schwinger 1951, Keldysh 1965, Courant and Hilbert 1953,
Belinfante 1940 (bibliographic records).

Not read, bibliographic data matched to a web index only (searches, nothing downloaded): Weyl 1935, Smale 1961,
Frobenius 1877, De Donder 1935 (a 1937 review's listing), Takabayasi 1957 (one index gives pages 2-80).

Marked "not yet verified" on the pages (the library list sent to main, plus Furry 1951 and Foldy and Wouthuysen 1950,
which the first list did not include): Ayers 2000 (no local record; the indexed
abstract speaks of transferability and the Hirshfeld atom), Popelier 2001 (abstract: a fast algorithm for atomic
charges; charge as field flux through zero-flux surfaces of rho), Keith and Bader 1993 (abstract: magnetic response),
Cances et al. 2004 (secondhand: electron-number probabilities), Cioslowski and Karwowski 2001 (secondhand; text not
accessible), Moss 1993 (title from a web index: HD+ vibration-rotation levels), Goli and Shahbazian 2013 (secondhand),
Anderson and Ayers 2011 (abstract), Belinfante 1940 (bibliographic). On the records, Keith and Bader 1993, Popelier 2001
and Cances et al. 2004 are likely to prove misattributed; they were not removed, by the maintainer's instruction.
For the Keith and Bader 1993 slot, `novelty.md` row 1 names Keith 2007, section 3.6 (Matta and Boyd 2007, chapter 3,
local PDF) for surface response; its record says the surface terms there come from finite-field differences, so it
would support the basin-and-surface statement but not the gradient-ray formula. Offered, not applied.

All reference-list entries are cited in their page's text. The only `[read]` tags are Bader 1990 and Doran and Lasenby
2003; both are on disk.

## Changes

`python3 -I hz_apply.py <tree> [--without-wording]`: exact strings with asserted counts (list written to
`hz-strings.json`, 150 entries with the wording ones, each marked by kind); the four articles; four TikZ sources, their
rebuilt SVGs and both hashes in `figures.json`; the Deep-Dive I and IV cards in `site.json`; `audit-notices.json`
(resolved items removed; one item per page on the marked attributions, which also says that the corrected values come
from scripts not yet in a repository; the hub's virial note kept; so the coverage page's marks do not change); the record paragraphs of `records.json`; this report into `reviews/`. Before changing
anything the script compares every corrected value with its source (`work/*.json`, `mass_ramp.csv`, and the driven
study's `gates.json` while it exists).

Strings beyond numbers, citations and banner removals, left out by `--without-wording` (then strike the matching record
sentences too, which the script does):

- hub: "Masterpiece" removed from the description; "algebraically, several of them numerically" in the lede; ELF = 1 on
  clamped nuclei (suite list, row 10, figure 1 item 3); "for a non-degenerate real ground state" in section 3; figure 1
  item 4, "no net flux on closed surfaces" for "div j = 0 on every surface";
- Deep-Dive I: description and opening no longer claim H2+ benchmarks; section 2 heading;
- Deep-Dive III: section 2 heading, "proposed for";
- Deep-Dive IV: ELF = 1 on clamped nuclei in the closing section; the non-degenerate-ground-state clause of section 3.

Not strikeable without restoring a banner item, though they are rewordings: the suite-list lines on Deep-Dive I and III,
"Valid" to "Proposed", the survival sentence of hub section 3, the conditional statements on the chromophore and the
collar.

Corrected values that are not in any repository come from the reviewer's scripts; hdp-mass-ramp supplies HD+.
`AGENTS.md` asks for provenance: the scripts should be committed (for example in rfwb), which needs the maintainer.
Until then the records and the hashes below are their only trace.

## Mechanics

Target tree: clone of master `ecdf295` with the script applied; the script also applies on `850956a`. Build with rfwb `572ec03`:
81 pages, 0 problems; `docs/` differs from the build of `ecdf295` in the four pages, the research index and the
manifest. The four figures rebuild byte for byte from the unchanged sources; the changed ones were rendered and read.
The four articles parse as XML; no bold variant, no `!` or backtick in text.

## For the maintainer

1. **Deep-Dive II (`research-horizon-elf-orbital-fock`, not one of these pages) carries findings 1 and 2** in text and
   figure (also |z| = 1.1442, here 1.1440, and L = +0.01766). Its banner does not say so, and hub rows 6 and 10 link to
   it, so its banner items should be published in the same step. Proposed items: "The Li2 slab values are wrong: the
   integral was cut off 5 bohr from the axis; over the whole slab |z| < 1.144 bohr it holds 0.752 electrons with
   L = +0.0061 hartree." and "The B2- values refer to an internally unstable self-consistent solution; at the quoted
   points the densities are maxima along the axis, so the surfaces through them contain the axis and do not separate
   the two boron atoms." Nothing on that page was changed.
2. `research-moving-surface-control` owns 0.4134 and says "half-period"; the window is 8 to 92 percent, and exact states
   give 0.41328 (population at the start 0.039084 against the study's 0.039034).
3. Commit the re-check scripts or accept the records as their only provenance.
4. After the library visit: the nine marked attributions.
5. `review.status` was left `passed`. With these changes numbers and citations have been re-checked except the marked
   attributions; the mathematics of the four pages is reviewed only where the records of 5 December name it.

## Basis of "derived, not computed" on the locking statement

A time-odd perturbation (a static magnetic field, a rotation) of a real, non-degenerate state adds a purely imaginary
first-order term to the wave function, so the first-order change of the density 2 Re(psi0 psi1) vanishes. The research
script wrote 0.0 for these shifts; nothing was computed. For the H2+ midplane the shifts vanish to all orders by the
mirror-and-time-reversal symmetry, which does not extend to HD+; "(all orders)" in the figure was removed for that
reason.

## Decisions for main

- **0.4134 e:** keep the traced value 0.4134 (the moving-surface page's), or print 0.413, which both computations
  support. The target tree keeps 0.4134.
- Numbers change on all four pages; applying needs the maintainer's go.
- Publish the Deep-Dive II banner items (item 1 below) together with these changes.

## Other places with the old values

All other articles, `site.json`, the index template and the built `docs/` outside the four pages were searched for every
corrected or withdrawn value (as whole numbers in the text, and as substrings in the scene data). Only Deep-Dive II
carries them (0.0177, 0.01766, 0.696, 1.1442, 1.2387, 0.29086, 0.18672). `research-moving-surface-control` prints 0.4134
and 6.79e-11 (the saved values). Other hits are unrelated numbers: 0.2599 (a bond-point density in the tetrahedrane
page), 0.4134 (a helium fraction in `qa-q021-boundary-laws`), 0.696 (an eigenvalue in `essay-qtaim-in-time`), 0.0177
(a distance in `research-spacetime-cp-tests`); the scene files contain the digit strings by chance. No lambda_C^2
statement survives in the four articles (checked in the script as well as by search).

## Not checked

Mathematical statements not named above; the claims about Breit-Pauli fluxes, cumulant "nuclear attractors", ionic
crystals and the Sturm-Liouville and field-energy horizons beyond their stated identities; Windows, macOS, browsers
(figures were rendered with librsvg).

## Reproducers

In `~/.cache/qtaim-horizon-recheck/work/` (run with `python3 -I`, PySCF 2.15.0, two pinned threads). `heh_surf.py` is
superseded: its Bader integration assumed a monotone ray angle (use `heh_bader.py`), and its run was stopped in the
force trace; `heh_esurf.py` is its electric-field part. In `h2p_beat2.py` the start-time population is invalid (the ray
angle is not monotone there, and the two populations add to 1.0147 where mirror symmetry requires 1); its end-time value
with that symmetry gives 0.039084, as `h2p_beat.py` does.

| File | sha256 |
| --- | --- |
| `heh.py` | `49a6704b57bd3f28ba82210a26e6d20f7a48570e475f48d7acdc87453e6b4626` |
| `heh_bader.py` | `ab6c18cff6472757aebeeba3ce3730ec4b27aa46a0c1c4def90528b6eb644eba` |
| `heh_esurf.py` | `98b6bb27b39ef49309bf53bf78e558408956e543d02772a73b6d6807b069b35b` |
| `heh_surf.py` | `2370e5ad7545c9dac63749d12ecd0208c5661e08082b340f1a78b5a6560de1c5` |
| `heh_zehr2.py` | `bdf0f9ce73b775e72a77b9aefae9e859014fe85d24b02fe5e97ccc76b211ed65` |
| `heh_zehr2.json` | `1247955072ff3c3a079c675ba64d4567d2d3a96a6932f3c58269daa7f8866944` |
| `heh_cap.py` | `1d4f9e3d2b89ef1a874bcf71af364112dc224a91093b56e8bf73dd920c89955d` |
| `heh_fxc.py` | `27e626758ef3cb251e571e16240484c164a334017d3e87b0bc7bf02854127a18` |
| `heh_trans.py` | `8ac87e5b59734dad74603c6c35e4453ffc1c3969c34c11a7a8c9af2a1dd77396` |
| `h2plus.py` | `5cb2bfe5a6e5d97a5bddac815506adbd621111e62534a8a6ac6d87bc59dc8a43` |
| `h2p_checks.py` | `519b76364a46eed238fd9887a0a19c6d32b78bb53f5dfc3f1ad2e76ae2885fae` |
| `h2p_beat.py` | `21e72de176e8ba9c085be2a04562754c8a41169d0dbce9ead31de7c79c9d3fb1` |
| `h2p_beat2.py` | `5a12c1b179fa8048015967c4ffd96de51c53234d2f15fe654824aaaec439440b` |
| `hdp.py` | `072d03a7eb4ae4c8dda5de2d98ce317060f46ccef09ecf49613662a8c445dcd7` |
| `zeros_c.py` | `a03ff2ecdd89a38ae8811011d3323ad2b5855ced9d2f90721109f312264dde47` |
| `gradRgradr.py` | `bbfc351adf378cd4b8dbfda0c76eac934f1c734729054e4763c127b2b15f280b` |
| `mol_checks.py` | `2517950a4204da3fa5f44773aa7fb00a68fbfaeeb6a348e107506783628aa180` |
| `h2o2_vec.py` | `47920680bfbb889b0197adc790b4a9f882e55cf072d89d41ebde658ebd36ab58` |
| `b2.py` | `c68cf9ea36fd256fe72aa147eaf18eb952c7ec9bef67b183fe3a7b60e2c5b1e9` |
| `b2b.py` | `5986de42084d72762deb77f3c5197f6785eba45bbb260a1e023364e9b4b5d3bc` |
| `b2c.py` | `e49a0632022a17eb701cd20ba66626696d351b3ccec50359c2280f953d2400e8` |
| `onet.py` | `efc16d695212362ebd40a0e6912161ca04676af0fe1e0419ef287d89af9dfdc1` |
| `dirac.py` | `9334237d4c30d69298a421bc07a9e7f41d2d18420106951c50af230f09eca8ec` |
| `collar_norm.py` | `1b7be0f74162bab2e63d9acfac50602c8da8762d5cba02ecbe86860fb8827ada` |
| `heh_planes.json` | `3929185b339a8c3fe89b8f398c470aa0d0db94978ce2649870b95045304cc220` |
| `heh_bader.json` | `54eb359022305a167da97d32f3762d5507f95d82e9d38039f561a09ffe9e6375` |
| `heh_esurf.json` | `c67887b103e758d8ade4b0c21f7ccd6abc6d43fb8a57fe61832f01fc71fc25be` |
| `heh_cap.json` | `c7519fbb1c22d56dbdc35d13acd9950fd1a7b75f8c0ca1c2333850e58ae680ab` |
| `heh_fxc.json` | `baefd9d09a0f950ad8174fb578914c590ed120d4fd6635e3129033ea8a359537` |
| `heh_trans.json` | `33cf9ab9a51505bd2590b7e845342da4b799dac60756ff93b0025f2324f5d867` |
| `h2p_checks.json` | `d3ab17982b506084421273280100fa8066a1c12153a100373089686436530dda` |
| `h2p_beat.json` | `9709171880d020397ce1fa1cbdca87cd6b4cc4be99722c0ce5b8ed7839f79fa2` |
| `h2p_beat2.json` | `af734844f718fb044e827d042bc5aa3ca06fbf7a17cceaa89b67b766b955e7dc` |
| `hdp.json` | `abc47bd15bd2f85d1ce1a9f87ff3c35df4b3e97a68c27d5ab2a159f6ed964a92` |
| `mol_checks.json` | `4c0821a3d09ae1691850941d44dc05c25c985e315f5c73a2af973f62fc7a8c05` |
| `b2.json` | `dc7291ef77d41b01570d6301ba6af7cc340869ee242f7a21b8720f85ba17f6d8` |
| `dirac.json` | `9ab7a016d5ce78eff61ea82931d9d9e0b90f9001248938c5e0ce8982c1634d11` |

Beside that folder: `hz_apply.py` (`03edeba16e3311bc4c8c924ed7791cd49b1ddc9d35abc76632cf2fa42a4c1755`), `records.json`
(`22f467964f5258a946bfe1e21bd82369ab5e7a631756a8f740ab1cb20060f596`), `hz-strings.json`.
