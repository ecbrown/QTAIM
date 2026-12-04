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
6. [ ] CP2K: relink and regression tests with the fixed library; nothing pushed without a go.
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
