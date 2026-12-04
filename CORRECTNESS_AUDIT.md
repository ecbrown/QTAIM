# Correctness first (maintainer, 2026-12-04): no new content is published until this is done

Why: pages that had passed review carried wrong claims (zero-ODE sweep; summit atomic populations; ray-integrator IQA
tail; first-crossing-only populations; stack overflow and large-T Boys error in the native integrals).

1. [x] Public notice on the ladder summit board.
2. [ ] Merge fix2 (summit surface, all ray segments, IQA tail) only after all tests run to completion.
3. [ ] Merge ints (integrals verified against libcint) the same way; find what used the faulty paths.
4. [ ] Audit published claims: tier 1 pages that quote libqtaim numbers or name affected routines; tier 2 the
       libqtaim-era research pages (G_{4,4,0}, horizon deep dives, conventions, wfx-standard, lchem); tier 3 the rest.
       Every number recomputed or traced to a saved computation; wrong -> notice or correction; unverifiable -> say so.
5. [ ] Provenance: scripts and data backed up outside the repository in ~/src/qtaim-provenance (done once); decide a
       tracked home (language rule: needs maintainer approval for Python in this repository).
6. [ ] CP2K: relink and regression tests with the fixed library; nothing pushed without a go.
7. [ ] Au4: only symmetry-verified wavefunctions are used.
Drafts in flight (open-system, DMRG, bonds, functional group, Woodward-Hoffmann) finish as drafts and wait.
