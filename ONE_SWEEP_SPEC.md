# One-sweep molecular integrator with groups (design note, maintainer idea 2026-12-04; build after the validation pass)

Request: any set of atom groups, from one atom to the whole molecule, plus any list of group pairs, plus a mask of
quantities. Groups may be a partition (functional groups) or overlapping selections.
- One-body, additive over atoms: N, charge, G, K, L, volume (state rho cut), atomic overlap matrices S^A; multipoles
  are additive only about a stated common origin (return about each group's chosen origin).
- Pair, between groups: delta(G1,G2) and number covariance from S^G and the 2-RDM; classical Coulomb; exchange and
  correlation (the expensive part: only for requested pairs); intragroup and intergroup energies.
- Work: only the requested atoms and their neighbouring surfaces need resolution; internal surfaces of a group need
  not be resolved for group one-body totals (report per atom only if asked).
- Checks, unforced: if the groups partition the molecule, sums against molecular N, kinetic energy, dipole, energy;
  group L against the flux through its outer surface only; S sum rule; a group result against the sum of its atoms.
- Reference: the adaptive ray integrator (1e-4 e); achieved errors reported per group and per pair.
- n-group number cumulants (n = 1..number of groups, requested tuples only): for a determinant from the generating
  function ln det(1 + sum_A (exp(t_A) - 1) S^A) per spin; correlated states need the n-RDM. Checks: cumulants summed
  over a full partition in any one index vanish for n >= 2; H3+ equilateral model value 4/27 for the three-center one.
