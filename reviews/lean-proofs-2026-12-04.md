# Independent review: Lean proofs, checker, headline statements (2026-12-04)

**Verdicts.** Proofs of the ten modules reviewed: **passed** (kernel replay and axiom check). Checker `Check.lean` against `lean/STANDARD.md` 1.1: **changes required** (it can be defeated). Headlines: **11 passed, 4 changes required** (6, 11, 13, 15: wording only). Nothing under `lean/` was edited. The plain words of the supporting statements (`STATEMENTS.md`) were not reviewed.

**Scope.** A snapshot taken at about 11:08 of `Check.lean`, `report/Report.lean` and `AxiomsCheck`, `BoxFlux`, `BoxVariation`, `DiracCurrent`, `Dirac`, `DyadicClifford`, `Inertia`, `KineticIdentity`, `SquaredDiracFields`, `SquaredDirac`. At the end the ten modules and `Check.lean` were unchanged. `OpenRegion.lean` and `Selector*.lean`, written during the review, and `POSTULATES.md` were not reviewed. `report/Report.lean` and `annotations.txt` were edited at 11:13 (register entries, candidate headlines); section 2 refers to the snapshot, and the diff of `Report.lean` leaves the source scanner and the hashed text untouched. The candidates added then were not reviewed. All runs were in scratch copies with `LEAN_NUM_THREADS=2`, `nice -n 10`, against the prebuilt Mathlib. The scratch checker had the `lake exe cache get` step removed.

## 1. Build and kernel

- Check with `--verify` on the snapshot: passed; 176 declarations, 120 theorems, 0 approved; `ledger.json`, `LEDGER.md`, `STATEMENTS.md`, `HEADLINES.md` up to date. It builds on existing outputs and audits the axioms of every constant of ours.
- `leanchecker` (kernel replay), one module at a time: exit 0 for all ten. Given all ten in one call it exited with 139 (not investigated).
- Source search for `sorry`, `admit`, `axiom`, `native_decide`, `skipKernelTC`, `set_option`, `run_tac`, `run_cmd`, `unsafe`: no hits.

## 2. The checker

The first two attacks were placed in one file and checked in one run. The cause given for the second is from reading `stripComments`.

| attack in a scratch copy | result |
|---|---|
| `set_option debug.skipKernelTC true in theorem attack_false : False := by run_tac (← getMainGoal).assign (mkConst ``True.intro)`, with an annotation | **check passed**; `False` entered the ledger as a theorem with allowed axioms only. `leanchecker QtaimProofs.Attack` rejects it |
| `def attackQuote : Char := '"'` followed by `example : (2 : Nat) = 3 := by sorry` | **check passed**; only a build warning. The comment and string stripper reads the character literal as the start of a string, and `example`s are not constants, so the axiom audit does not see them |
| approval record for headline 1, then its `plain` text replaced by "REWORDED AFTER APPROVAL. QTAIM is proven for every molecule." | **check passed**; headline 1 printed as **approved** with the new words |
| definition `kineticG` rewritten (`^ 2` to `^ (1 + 1)`) under an approval | lapse works: `LAPSED` printed, state back to proposed. Exit status stays 0 ("check passed"), which the standard allows; `--verify` would fail on the stale files (by reading) |

Required:

1. Run `leanchecker` on every module from `Check.lean` (one call per module) and fail on a nonzero exit. Also fail on `debug.` options in sources and in `lakefile.toml`.
2. Fail on any "declaration uses `sorry`" build warning, and fix the scanner for character literals.
3. Include `plain`, `assumes` and `not` of a headline in the approval hash. The standard's text names only statement and definitions, but `HEADLINES.md` says the reader approves the words; amend both together.
4. Enforce the citation rule, or say that it is manual: `tools/` contains no reference to `ledger.json`, `citable`, `approvals.json`, `STATEMENTS.md` or `HEADLINES.md`, so the site build does not stop a page citing an unapproved or supporting statement as proved.

By reading, not run: a change of toolchain or Mathlib pin lapses only `approved` records, not `reviewed` ones; the hash omits upstream definitions and relies on the pins; the installed Mathlib is not compared with the manifest revision by the checker; `approvals.json` is protected only by Git.

Also: `QtaimProofs.lean` still imports only the four first modules and `AxiomsCheck`, so the README's `lake build` and grep recipe do not build or axiom-check `BoxVariation`, `DiracCurrent`, `DyadicClifford` or `SquaredDirac*`; `README.md` and `axioms.txt` (22 theorems) predate them. The `qa-lean` page's "for all 22 named theorems" becomes wrong if these files are published with it.

## 3. Headlines

"Passed" means the words claim no more than the statement and the listed definitions of ours are printed (here or at an earlier headline).

| # | theorem | verdict | note |
|---|---|---|---|
| 1 | `kineticK_sub_kineticG` | passed | signs and factors agree with `CONVENTIONS.md` |
| 2 | `type_invariant_under_congruence` | passed | the symmetry hypothesis on `PᵀHP` is redundant |
| 3 | `rank_eq_numPos_add_numNeg` | passed | |
| 4 | `integral_lap_eq_zero` | passed | box only, stated |
| 5 | `diracLagrangian_eq_zero_of_dirac` | passed | |
| 6 | `squared_dirac_equation` | **changes required** | the words leave H undefined and lean on the supporting `potential_side` for the form of the right side. Signs match `CONVENTIONS.md` (`π = −i∇ + A/c`, `V = −φ`). `StaticFields` is discharged from the operators, and `stdDiracMatrices` shows the matrix hypothesis is satisfiable |
| 7 | `dirac_current_conserved` | passed | |
| 8 | `first_variation_on_solution` | passed | factor and outward sign checked; `a ≤ b` could be added to "Assumes" |
| 9 | `bivector_commutator` | passed | |
| 10 | `bivector_comm_ι` | passed | |
| 11 | `recover_entry` | **changes required** | the sentence about the C routine is not part of the statement |
| 12 | `bivector_not_multiplicative` | passed | |
| 13 | `bivector_single_mul_single_eq_four` | **changes required** | the statement gives neither "E_ii E_jj = 0" nor that the wedge is nonzero |
| 14 | `recover_loses_ww` | passed | covers `w_i w_j`, as said |
| 15 | `wPw_mul` | **changes required** | the statement alone would hold with P = 0; idempotence, nonvanishing and the embedding are supporting statements |

Replacement text for `annotations.txt` (then regenerate):

**6**
```
plain: For an electron (charge -1, atomic units) in static, infinitely differentiable potentials, with matrices obeying the Dirac multiplication table, c not zero, H = c alpha.pi + c^2 beta + V and V = -phi: an infinitely differentiable spinor psi with H psi = e psi satisfies (pi^2 + Sigma.B/c - (i/c) alpha.E) psi = (1/c^2) (e - V)((e - V) psi) - c^2 psi, where pi = -i grad + A/c, E = -grad phi and B = curl A.
not: Point nuclei, existence of eigenfunctions, time-dependent fields. That (e - V)^2 acts as multiplication by (e + phi(x))^2 (supporting potential_side), or that the standard matrices obey the table (supporting stdDiracMatrices).
```

**11**
```
plain: Starting from B M, one half of the anticommutator of w^i with the commutator [B M, w_k] is the number M_ik.
not: Recovery of anything about a general multivector. That the C routine qtaim_witt44_to_dyadic3x3, which evaluates this expression and keeps its scalar part, computes in this algebra is not proved.
```

**13**
```
plain: For two different modes i and j, (B E_ii)(B E_jj) corresponds, under the linear identification of the Clifford algebra with the exterior algebra, to one sixteenth of the wedge of the four vectors (e_i, e_i), (e_i, -e_i), (e_j, e_j), (e_j, -e_j).
assumes: Same setting, at least two modes.
not: That E_ii E_jj = 0 or that this product is not zero (both are the supporting statement bivector_single_mul_single_ne_zero); the grade decomposition of a general product.
```

**15**
```
plain: Let P be the product over all modes k of (w^k / 2) w_k. The elements w_i P w^j multiply as (w_i P w^j)(w_k P w^l) = 2 delta_jk w_i P w^l.
not: That P is idempotent or not zero (supporting vacuum_idem, vacuum_ne_zero); that w_i P w^j / 2 represent the matrix product faithfully (supporting embed_mul, embed_injective); that P is primitive; that the unit matrix goes to 1.
```

If the stronger sentences of 13 and 15 are wanted as headlines, state them as theorems (a conjunction) instead.

## 4. The factor 1/2, and `g_4`

- **Consistent.** In `src/qtaim_ga44_plugin.c`, `w_i = (g_p + g_m)/√2`, `w^i = (g_p − g_m)/√2` with `(m, p) = (1,4), (2,6), (3,7)` and squares −1, +1 give `{w_i, w^j} = 2δ`, `{w_i, w_j} = 0` (recomputed). With wedge `(ab − ba)/2`, `B = ½ΣM(w∧w)` and commutator `AB − BA` this gives `[B_A, B_B] = B_[A,B]` with no further factor, and the C and Wolfram recovery formulas return `M_ij` in the stored index order. `witt_pairs_isometry` matches these pairs.
- **Attribution.** `CONVENTIONS.md` section 6 states `B_M` and the commutator identity, not `w_i·w^j = δ_ij`; the normalisation is written in the C comment. The header of `DyadicClifford.lean` cites both. Add it to section 6.
- **Test gap.** The test near line 473 of `tests/test_qtaim_c.c` compares only recovered matrices. By headline 14 the recovery formula is blind to some bivectors. Comparing the full multivector `[B_A, B_B]` with the embedding of `[A, B]` would close this. Headline 9 proves that equality in exact algebra only. The C test was not run here.
- **`g_4` is shared: correct.** It is `p_1` of the first Witt pair and half of the conformal pair `(g_4, g_5)`: symmetric products `e_o·w_1 = 1/(2√2)`, `e_∞·w_1 = −1/√2`, zero with `w_2`, `w_3`. So the `G_{1,1,0}` and `G_{3,3,0}` listed in section 6 are not orthogonal, and `D_vir = g_4 g_5` does not commute with every `B_M` (by hand: `w_1 ∧ w^1 = g_1 g_4`, which anticommutes with `g_4 g_5`). `qtaim_covariant_dipole44` uses `g_1..g_5` without the Witt pairs and is not affected by this. At the time of the search I found no text for this finding in `lean/*.md`, `annotations.txt` or `DyadicClifford.lean`; record it in `CONVENTIONS.md` or `GAPS.md`.

## 5. Ledger and gaps (spot checks)

- Counts and generated text reproduce. No identical upstream statement is recorded. All five pages named exist. Of 12 randomly drawn Mathlib theorem dependencies, 10 names occur literally in the named module; the other two (`sub_zero`, `MonoidHomClass.toOneHomClass`) look like generated names and were not traced.
- `GAPS.md`: the Mathlib files for Sobolev, the Laplacian and the Spin group exist; `LinearPMap` occurs. At Physlib `5fc5dfb1`, `KatoRellich.lean` and `BoxChargeConservation.lean` (with `integral_div_box`) exist. The other "not found" entries were not all re-searched.
