# Correctness first (maintainer, 2026-12-04): no new content is published until this is done

Why: pages that had passed review carried wrong claims (zero-ODE sweep; summit atomic populations; ray-integrator IQA
tail; first-crossing-only populations; stack overflow and large-T Boys error in the native integrals).

1. [x] Public notice on the ladder summit board; under-audit notices on 20 pages (site/audit-notices.json, f0d8363).
   Remove each notice item only when its correction has been independently reviewed.
2. [ ] (maintainer 2026-12-04: bump to 1.6.0 and merge once the repair reports) Merge fix2 (summit surface, all ray segments, IQA tail) only after all tests run to completion.
3. [ ] (branch finished 2026-12-04: 12/12 tests; fixes ERI stack overflow, Boys at T=62, open-shell caveman energies;
   still open: stack overflow in qtaim_wfn_create_raw_prims for occupied l>=7) Merge ints (integrals verified against libcint) the same way; find what used the faulty paths.
4. [~] Audit finished for 21 pages (reviews/audit-2026-12-04.md: 30 reproduced, 11 traced, 24 unsupported, 44 wrong,
   25 not checked rows); tier 3 remainder not reached. Original item: tier 1 pages that quote libqtaim numbers or name affected routines; tier 2 the
       libqtaim-era research pages (G_{4,4,0}, horizon deep dives, conventions, wfx-standard, lchem); tier 3 the rest.
       Every number recomputed or traced to a saved computation; wrong -> notice or correction; unverifiable -> say so.
5. [x] Provenance: scripts and data backed up outside the repository in ~/src/qtaim-provenance (done once); decide a
       tracked home (language rule: needs maintainer approval for Python in this repository).
6. [ ] All five host programs (HOST_SYNC_SPEC.md): sync 1.6.0 after merge, build, test, commit locally. CP2K: relink and regression tests with the fixed library; nothing pushed without a go.
7. [ ] Au4: only symmetry-verified wavefunctions are used.
8. [ ] Critical-point search misses a far non-nuclear attractor and three companions in LiH RHF/def2-TZVP (they cancel in
   Poincare-Hopf); reproduce, repair or state the search domain, and check every completeness claim.

Open-system draft reviewed: changes required E1-E9 (reviews/research-open-system-definitions.md), held.
9. [ ] Library "certified" flag is a sampled heuristic, not a proof (src/QTAIM.c Krawczyk test): reword claims; either a real
   interval certificate with a stated domain, or stop calling it certified.
10. [ ] delta_pair_out returns all zeros; lambda_loc just returns N; IQA with a full-CI 2-RDM sums to -7.796 Eh against
    -7.998 Eh for LiH (H2 off 5e-4); LiH population closure -0.0043/+0.0011 with grid (reported by the DMRG writer).

DMRG draft written, held, unreviewed.
11. [ ] Library repair-and-validation pass, approved 2026-12-04 (LIBRARY_VALIDATION_SPEC.md); after items 2 and 3.

Drafts in flight (open-system, DMRG, bonds, functional group, Woodward-Hoffmann) finish as drafts and wait.

## Found 2026-12-04: critical-point search misses points

`qtaim_find_critical_points` (1.5.0) returns 8/10/0/1 for tetrahedrane (RHF/def2-TZVP); an independent multistart finds
8/10/4/1, Poincare-Hopf sum 1. All four ring points are missed. Fixed on branch `cpfinder` (4dd4cf9, 4034add; 8/8 non-Wolfram ctests; independent review pending, unmerged). Still open: no completeness guarantee, box does not grow, qtaim_refine_and_certify_cp still scale dependent, no native Wolfram mirror of the search.

## Found 2026-12-04 (natural-orbital cross-checks)

- [x] Water RHF/6-31G(d): settled by a third integrator (-1.166213). libqtaim 1.6.0 is right; Multiwfn's value comes
  from its fixed 0.25 bohr boundary step. libqtaim 1.5.0 (public) has a smaller surface bias, 1.6e-4 e on O.
  build/handoff/water-0004/REPORT.md. Other published Multiwfn comparisons may carry the same step error.
- [ ] From reading the source (not tested): basin integration seeds attractors only at nuclei, so a non-nuclear
  attractor gets no basin. Li2 needs a chargeless ghost centre as a workaround (then agrees with Multiwfn to 5e-4 e).

## Found 2026-12-04 (spacetime test cases; under review)

- [ ] `qtaim_spacetime_sylvester_4d`: rank depends on the time unit and on overall scale. At the default tolerance 14 of
  108 test matrices lose rank in x0 = ct and 4 in t; `qtaim_jacobi_sym` stops at an absolute 1e-15
  (src/QTAIM.c about line 1277), so rescaled copies of a rank-4 matrix report rank 3 or 0. Check other callers of
  `qtaim_jacobi_sym`.

## Found 2026-12-04 (Lean, dyadics versus G; under review)

- [ ] CONVENTIONS section 6 and the C header call the dyadic map bijective/isomorphic/lossless. That holds only onto the
  span of w_i wedge w^j, for linear structure and commutators. The C inverse accepts any multivector and silently drops
  other parts (w_i w_j is invisible to it). The geometric product is not the matrix product.
- [ ] w_i P w^j multiplies with a factor 2; w_i P w^j / 2 are exact matrix units.
- [ ] From reading the code: generator g4 is shared by a Witt pair (g4,g6,g7 set) and the conformal pair (g4,g5);
  an orthogonal change acts as R M R^T only if it rotates both halves of every Witt pair. Check the design.

## 2026-12-04: libqtaim 1.6.0 released (master 11083e4)

All 10 tests passed (1-3 in one run, 4-10 in a second build of the same library tree). Pushed; tag v1.6.0 is local.
Known open in 1.6.0: critical-point search misses points (fix on cpfinder), eigen-solver scale dependence (same
branch), slow basin integration and an ethane carbon that does not converge (branch angular), no localization or
delocalization indices (branch indices), non-nuclear attractors get no basin, integrals open items. Site pages whose
numbers came from older basin integration still need recomputation and review.

## Found 2026-12-04 (indices work)

- [ ] From reading the code, not tested: the .wfn/.wfx loader applies the -0.5 n_i n_j exchange cumulant to any file with
  more than one electron; wrong for open-shell and fractional occupations, and would affect IQA. Released in 1.6.0.
- [ ] Basin error estimates can be too small (LiH H atom: actual 8.9e-5 e against 6.4e-5 estimated); likely a missed
  region near the non-nuclear attractor behind Li. Rerun after the angular merge.

## Found 2026-12-04 (Lean certification stream; from reading src/QTAIM.c)

- [ ] `qtaim_refine_and_certify_cp`: the `certified` flag is a 27-point sample with a 1.25 factor, not an enclosure
  (Lean counterexample `sampled_jacobian_test_not_sufficient`, unreviewed); no directed rounding; `krawczyk_radius`
  set even when `certified` is 0, against the header comment; returns QTAIM_OK without Newton convergence.

## Found 2026-12-04 (spinor review, QTAIM-spinor/reviews/spinor-library-2026-12-04.md)

- [ ] RELEASED in 1.6.0: the scalar wavefunction loader accepts a four-component file and silently returns only the
  large component. Fix: refuse, or load correctly; ship in 1.6.1.
- [ ] Spinor branch not mergeable: basins succeed without meeting accuracy; stalled paths go to the nearest nucleus;
  aliased overlap matrices without warning; topology flags overclaim; X2C densities not picture-change corrected.
- [ ] RnF4/OgF4 charges provisional; central atoms unconverged; OgF2 needs a stability check; EF4 geometry imposed.

## 2026-12-04: ethane integration fixed on branch angular (f0a9f4e, unmerged, review started)

Cause: rays probed ownership every 0.3 bohr and lost thin segments; the fixed (cos theta, phi) cells cut across
square-root onsets along grazing curves. Fix: bisected owners, gap search, meridian-wise adaptive rule. Ethane C:
N = 5.8646445, L = 7e-7, 81233 rays; methyl charge +6e-7 e. Wolfram mirror owed.

## 2026-12-04 integration review (in progress)

- [ ] RELEASE BLOCKER candidate, also in 1.6.0: without IQA, two He atoms 34 bohr apart each integrate to N = 4.0000
  (4 electrons total) with QTAIM_OK, converged = 1: rays stop probing where rho < 1e-10 beyond 4 bohr and a ray still
  inside is integrated to infinity through the other fragment. reviews/angular-integration-2026-12-04.md.

- [ ] include/QTAIM.h still calls the model crystals "self-consistent" (found by the LiH review).

## 2026-12-04: possible fault on the published QTAIM-in-time essay (under check)

- [x] FIXED and republished 2026-12-04 (E16-E18 in reviews/essay-qtaim-in-time.md). Four of 96 stored inner-surface curves (frames 0, 47, 48, 95 of build/handoff/anim-h2p/frames3.pkl) zigzag across
  a nodal valley; the film and the population extremes may be affected. Found while computing surface areas; the
  area and spacetime-volume figures quoted in chat from ias4.py were wrong for the same reason.

## 2026-12-04: research-code X2C picture-change files refused by the 1.7.0 loader (corrected)

- [ ] Corrected by the loader re-review (R1): the two *_x2c_c1_pc.wfx files are not wrong. Their rows are not
  orthonormal, so occupations sum to 16 and 320 while the density integrates to the header count (LiH: 4.000000). The
  0b769af loader refuses them as parse errors; no wrong number is served. Suggested fix: for non-orthonormal rows check
  the header against Tr(DS), set the electron count from it, keep exchange unavailable.

## 2026-12-04: toy-model test bed findings against the 1.7.0 candidate (not yet independently reviewed)

- [ ] Integrator: a small non-nuclear basin just after a pitchfork is swallowed by the capture radius and reported
  converged (0.03387 against 0.01006 e; closure cannot see it). toy/repro/nna-capture-radius.toy.
- [ ] Integrator: nuclei within 0.3 bohr (muonic or exotic cases): ray origin on the wrong nucleus, closure errors up to
  0.89 e, converged.
- [ ] Integrator: L(basin) has no error control; estimates are not bounds.
- [ ] Critical-point search: six smooth bond points of density 1e-8 to 2e-5 missed in five random Gaussian models, four
  with success and no unfinished flag. Point-nucleus Slater cusps are never listed (flagged by the sum).
  Details: TOY_MODEL.md and toy/repro/ on branch toy.

## 2026-12-05, from the 1.7.1 review
- [ ] Model crystals: the lattice sums were cut by a 512-image cap and an index box [-5,5]^3; compressed cells (sums cut below a = 5.1855
  bohr BCC, 6.3509 rock salt; 1.7.1 refuses from 5.7283 and 7.1377) gave densities that were not symmetric and wrong electron counts with
  success, in C1 too (rock salt a = 3.5: 13.0 + 3.0 against 3.0 + 1.0), in 1.6.0 and 1.7.0 as well. 1.7.1: refused.
  A real fix (heap-sized lattice sets) is open.
- [ ] Model crystals: with both cuts lifted, BCC Li at a = 3.0 and 3.5 bohr holds 3.92 electrons per cell for 3 (both
  modes). Cause not established.
- [ ] qtaim_ias_gauss_maxwell_zero_ode: a pair with a density maximum between them has no single pair surface; 1.7.1
  (before the fix) returned a rounding-chosen result with success (Li2: 2.47 and 3.49). Fix in progress: refuse.
- [ ] Model crystals: accepted cells are cubic only to about 1e-10 in relative density (spikes at BCC a = 6.30, 6.35;
  rock salt up to 6e-11); cause not established. 1.7.1 claims only what is tested.
- [ ] From the 1.7.1 review, may follow the release: a full probe list leaves crossings at coarse midpoints (very long
  rays); the dip search is steered by rounding noise where ascents end on an unlisted maximum, so gcc and clang with
  fused multiply-add find different gaps (platform rounding to be guarded).
- [ ] (Shipping in 1.7.1, documented: maintainer "default", 2026-12-05.) New in 1.7.1, from the final review: when the 2048-place probe list of a ray fills (about a hundred owner changes
  along one ray), the single-ray call is off by 0.018 to 0.05 per steradian with success.
- [ ] Tests: test_qtaim_c and its amalgamated twin write the same files in one build directory; run side by side they
  could corrupt each other.
- [ ] Public qtaim_hermitian_eig can return a wrong decomposition with success (a nearly dependent column passes a 1e-7
  residual; BCC Li a = 5.74, 7x7x7 k: 3.337 electrons for 3 on gcc and clang, right with gcc and FMA). Older than
  1.7.1; fix required for 1.7.1. qtaim_quat_eig selects the same way (not shown).
- [ ] Crystal constructors silently build the default cell for tiny lattice constants (BCC a <= 2, rock salt a <= 3,
  from_caveman tiny volumes; the Wolfram bridge labels them with the requested value). Fix required for 1.7.1.
- [ ] Rock-salt LiH above a = 22/sqrt(3) = 12.70 bohr: the 22-bohr lattice sums miss images the density needs; basin
  populations are wrong with QTAIM_OK (a = 13: N(H) 1.23 MAXIMAL, 1.91 C1, against 2.00), as in 1.6.0 and 1.7.0. The same
  radius causes the remaining spikes (6.7e-10 relative at 9.5 bohr; 4e-15 with 36 bohr). Listed in the 1.7.1 notes;
  fix candidate for 1.8.0 (second delta review).
- [ ] Crystal cell integral accepts a huge constant: at a = 1e308 QTAIM_OK with N = NaN (1.7.0 too).
- [ ] Crystal constructors turn nk_mp = 1 into 3 without saying so (older than 1.7.1; no statement contradicts it).
- [ ] CONVENTIONS.md section 3 gives B in hbar/(|e| a0^2) beside pi = -i grad + A/c, which differ by a factor c; the H2+
  code (0.125 B^2 <r_perp^2>) follows the stated unit. Principle 2 says derivative orders 0..3; the library computes 0..2.
  Older than 1.7.1: listed in the release notes, to fix in 1.8.0.
- [ ] tests/ has no direct finite-difference check of the density Hessian, and the K - G check holds by construction
  since lap = 4 (G - K) (reported by the 1.8.0 jets job; a text search found no such test).
- [ ] After 1.7.1 (reviewer, ba9399b): the new comment in src/qtaim_zero_ode.c claims slightly more than the code
  knows; the native Wolfram solver was not run on the ring cases; 1.7.1 commit-message wording ("every pair across a
  ring") can be read too widely.
- [x] Native Wolfram qtaimEvalAOJet/qtaimEvalDensityBatch (1.6.0 to 1.7.1) silently return order-2 results for orders
  >= 3: verified by running the released code; added to the 1.7.1 release notes 2026-12-05; refusal on dev-1.8.0-jets
  8933730 (under review).
- [ ] libqtaim 1.7.1 (and earlier, DIRAC case): V_IQA/E_IQA of a nucleus holding only SCF rounding noise depend on that
  noise: the noise maximum (5.8e-19 Dalton, 5.6e-32 DIRAC) becomes its attractor and its zero-flux surface moves with
  it (about 1e-3 and 2e-4 Eh); N, L(Omega), sum N - N unaffected. Dalton's 8 mHa change at 1.7.1 comes from 1.7.0's false
  mirror plane. Reproduced with the public API on exported wavefunctions (sync job). Maintainer: added to the 1.7.1
  release notes (done 2026-12-05); host tests compare stable quantities only; 1.8.0 flags such an atom conv = 0
  and the atoms sharing its surface (approved 2026-12-05; in work on fix172-noise-atom).
- [ ] Toy (1.8.0, unreleased), every setting on: far-tail critical points are real (toy job, __float128, 2026-12-05:
  nine points, (3,2,2,2), sum 1; the search misses 0.01-0.1 bohr tail features and silently refuses J0 <= 1e-30).
  Fix: 1e-10 floor with uncertified marks (not yet implemented or reviewed).
- [ ] libqtaim 1.7.x, H2+ aug-cc-pVQZ: orbital sign change ~6 bohr beyond each nucleus; two maxima (5.50e-10) listed
  beyond the zero-density surfaces, n-b+r-c = 3 (1.6.0: 1). Verified 2026-12-05 (1.6.0 and 1.7.1 libraries); added to
  the 1.7.1 release notes with the rho_floor = 1e-9 workaround (verified). Approved for 1.8.0: document the sum
  as that of the region rho >= rho_floor and add a region-reporting call (library job).
