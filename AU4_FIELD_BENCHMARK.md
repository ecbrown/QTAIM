# Au4 field-response benchmark (requested 2026-12-04)

A test QTAIM can fail. Written before any field calculation.

Why not tetrahedral Au4 alone: a screen on 2026-12-04 (PBE, def2-SVP with ECP, scalar relativity) put a planar
rhombus (side 2.70, short diagonal 2.62 A) at -543.167236 Eh and a tetrahedron (edge 2.65 A, triplet) at -543.103892 Eh,
40 kcal/mol higher. Neither is optimized.

Systems: (A) planar rhombic Au4, optimized, closed shell - the physical case; (B) tetrahedral Au4 - symmetry torture test.
Fields: zero, +/- F and +/- 2F along three symmetry-distinct axes (F about 0.001 au; linearity checked, not assumed).
Levels: all-electron X2C and four-component DIRAC; PBE and PBE0; then a correlated check (state-averaged GASSCF with 5d
in the active or inactive space stated, or coupled cluster where the export exists).

Gates, in order; a failure stops the run and is reported:
1. Wavefunction: exact degeneracies/irreps of the point group present (value test, not convergence flags); energy
   stationary and, where possible, shown to be a minimum; restart from a different guess gives the same state.
2. Library: fix2 and ints merged, all tests pass; integrator validated on these densities against an independent route.
3. Topology: all critical points found by two independent searches over a stated domain, Poincare-Hopf, and no claim of
   completeness beyond that domain.
4. Atoms: N(Omega) converged to 1e-4 e; L(Omega) and sum N - N reported unforced.
5. Response: molecular polarizability from the field-dependent energy and from the dipole agree; its split into charge
   transfer plus atomic polarization sums to it, residual shown; X2C dipoles use picture-change-correct operators.
6. Relativity: the two- and four-component answers agree within the stated numerical error, or the difference is
   explained; four-component surfaces are labelled a convention.

Observables: charge flow between atoms, atomic polarizabilities, interatomic-surface motion, bond-point density,
delocalization indices (own overlap matrices until the library has them), critical points born or destroyed with F.
Outcome that would falsify the "atoms carry the response" reading: the atomic split does not converge, depends strongly
on level or relativistic treatment beyond its size, or cannot be transferred between inequivalent field directions.
Not included: Breit/Gaunt, QED, vibrational response, experiment comparison for (B).
