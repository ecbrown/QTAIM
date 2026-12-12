# Independent Review: `research-dmrg-qtaim` ("What is the connection of DMRG methods to atoms in molecules?")

- **Reviewer:** the Wolfram AI (gpt-5-mini through Wolfram AI Access: a full review, a second read of the numbers and citations and a follow-up read after the Codex review) and Codex (gpt-6-astra, ultra: a full review), models of different families from the page's author (Claude); not a human review. Gemini has not reviewed this version. This record was prepared by the agent that realigned the page.
- **Status:** passed on 2026-12-12 (the last section of this record; the status before it was in-review). Earlier reads: Wolfram AI full review (2026-12-11): 2 round(s), final verdict PASS. Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers: PASS. Full review (2026-12-11): Codex gpt-6-astra ultra: CHANGES REQUIRED (1 review); a second Codex review could not run (quota, until 2026-12-18 22:23 CST); follow-up read by the Wolfram AI after the Codex review: PASS. Maintainer, 2026-12-11: accepted recomputation. Finding 1 of the Codex review (the program omitted the fermionic permutation sign) is closed by the recomputation of 2026-12-12, section "Recomputation of 2026-12-12" below: the regional entropies of LiH and H8, the LiH curve of Figure 7, the black curves of Figure 9, the differences of section 9 and `data.json` were recomputed with the sign and replaced. The page stays in review: a read of the recomputed numbers by the Wolfram AI is recorded in the last section, and neither Codex nor Gemini has read them.
- **Date prepared:** 2026-12-11; recomputation of the regional entropies 2026-12-12 (Maintainer, 2026-12-11: accepted recomputation)
- **Page:** `site/articles/research-dmrg-qtaim.html`, sha256 `d25c650d5e38d556b5709b0e0de7e8f2e059774ca60924f172dc7bbc8a3db797` (the bytes to be reviewed; the page as committed after the recomputation of 2026-12-12. The sha256 of the page before it is `5032c54c6e72e4b530e97440aad89194d37b3811236c2994d0174c657a281c57`, which the follow-up read of the Wolfram AI read).
- **Starting version:** the snapshot page at commit `56981f8`, sha256 `1153eba3309250ef2f7cad3683c6fc6d71642c1aa33282561a074a9fae23ced8`.
- **Section:** the examples section ("Benchmarks and worked examples") (`site.json` section `climb`).

## What the realignment changed

- Section: the page is framed for the examples section ("Benchmarks and worked examples"); the eyebrow, the footer and the section link name it (`../ladder/`); the title suffix is AIM.
- Opening: the lede begins with a neutral question and then says how the page proceeds.
- Wording: atoms in molecules (AIM) for the method, QTAIM only for the library or Bader's theory by its published name; American English; names for postulates, theorems and requirements; no quotation marks; no surface or boundary called a wall.
- The lede is a neutral question followed by the roadmap only (two sentences that define DMRG and the analysis of atoms in molecules were deleted after the Codex review); QTAIM becomes atoms in molecules throughout (figure labels included); the summary gives the project's message: the calculation supplies the density matrices, the action supplies balance laws for every region and does not choose the regions, the selector postulate and the determination theorem fix the basins, and in this nonrelativistic setting they are Bader's atoms.
- Section 11 names the electron-sector density Γ_e as the electron number density J⁰ of the selector postulate taken in the rest frame of the nuclei and ℒ_chem as a research target.
- Titles in the references are unquoted; "Block" in a caption becomes "The block entropy"; "Can basins help DMRG" becomes "Basins as input to DMRG"; spelling is American.
- After the follow-up read: the provenance sentence of section 7 also says that the DMRG calculations conserve electron number and spin projection without spin adaptation (block2 with the spin-projection symmetry and total spin projection zero, as `chain.py` shows).

## Recomputation of 2026-12-12 (Maintainer, 2026-12-11: accepted recomputation)

Finding 1 of the Codex review (confirmed by the realigning agent) said that the program that computed the regional entropies S(A) of LiH and H8 omitted the fermionic permutation sign, so that those values, the LiH curve of Figure 7, the black curves of Figure 9 and the differences quoted from them could not stand. The maintainer accepted a recomputation on 2026-12-11. This section gives the cause, the change, the checks and every value that changed. The computations use the study's own program with PySCF 2.15.0 (the source tree at commit `2c17a48c1`, branch `qtaim`), NumPy 2.5.4, SciPy 1.18.1 and Python 3.14.10, the interpreter of the study's original environment. libqtaim is not used in them: the basin overlap matrices come from the study's own quadrature, as before.

### Cause and change

- `region_entropy(c, n, nelec, SA)` rotates the full-CI vector to the eigen-orbitals of SA, writes each eigen-orbital k as sqrt(s_k) (mode in A) + sqrt(1 - s_k) (mode in B), expands every determinant into terms that assign each occupied orbital to A or to B, and takes the singular values of the coefficient matrix of each sector (the numbers of alpha and of beta electrons in A). The operators of A must stand before those of B in every term. For one spin string the reordering has the sign (-1)^m, where m is the number of pairs (q assigned to B, p assigned to A) with orbital q below orbital p. The version of 2026-12-04 omitted it. The sign between the two spins is (-1)^((N_alpha - k_alpha) k_beta); it is the same for every entry of a sector and does not change its singular values.
- Each pair of occupations of A and B arises from exactly one determinant (their union), so the omitted sign changes the sign of single entries of the coefficient matrix. It leaves the sum of the squares of a sector unchanged, and with it the number distribution P(n), its entropy and the variance of N_A. It changes the singular values, so S(A) changes.
- The change is one factor in `table()` of `region_entropy()`, multiplied into `W[i,j]`: `SIGN=-1.0 if sum(bin(b&((1<<q)-1)).count('1') for q in range(n) if a>>q&1)&1 else 1.0`. The old function is kept as `common_original.py` for the comparisons.
- The old function is exact for one electron per spin (no pair exists) and for a 0/1 diagonal overlap, that is for orbital blocks of any index set: `eigh` puts the orbitals of weight 0 below those of weight 1, so m = k_A (N - k_A) is the same for every term of a sector. The orbital entropies, the mutual information, the cut entropies of orbital blocks and the LiH block entropy are therefore exact in both versions; the reruns below confirm it.
- `common.py` is not committed to QTAIM, and it is not among the page's committed assets: the committed asset of the page is `site/assets/research-dmrg-qtaim/data.json`. Python is not committed, so the corrected program stays with the study's untracked files. In the study's own directory `build/handoff/research-dmrg-qtaim/` (untracked) `common.py` is now the corrected function; the file of 2026-12-04 is kept there as `common_2026-12-04_without_sign.py`; `page.py`, which would rebuild the page and `data.json` from the saved JSON files with the old S_region values, stops at its first line (the unchanged file is `page_2026-12-04.py`); `SUPERSEDED-2026-12-12.txt` says so. The saved JSON files are not touched. The kept test, the reruns and their logs, and a copy of the corrected `common.py`, are in `build/handoff/research-dmrg-qtaim-2026-12-11/` (untracked; hashes below; the directory name carries the date on which the work began, the runs are dated 2026-12-12). The change edits no committed code. The committed files edited are the page, `data.json` (23 values) and this record.

### Test kept (`test_region_entropy.py`, output `test_region_entropy.log`)

The test compares both functions with an explicit Fock-space calculation written independently of both: modes ordered A-alpha, A-beta, B-alpha, B-beta; each orbital operator is sqrt(s) A-dagger + sqrt(1 - s) B-dagger; each determinant is expanded operator by operator with the Jordan-Wigner signs; the entropy is that of the squared singular values of the sector blocks of M[A occupations, B occupations].

1. PySCF's string convention: the explicit state of a random CI vector reproduces `make_rdm12` to 4.4e-16 for both operator orders (ascending and descending, which differ by a sign constant on a sector, so entropies do not depend on the choice).
2. PySCF's `transform_ci_for_orbital_rotation` equals the minors formula c'[J] = sum_I c[I] det U[I,J] to 1.1e-16 (n = 4, 5, 6).
3. Three orbitals, two electrons of one spin, S(A) = 1/2 times the unit matrix (every CI vector over the three strings is a determinant, and the closed form is 2 ln 2 = 1.3862943611). Weights (1, 1, 1)/sqrt(3), the case of the Codex review: old 1.4735023851, new 1.3862943611, explicit 1.3862943611. Weights (1, 2, 3)/sqrt(14): old 1.4280331090, new and explicit 1.3862943611. One string, and weights (1, 0, 1)/sqrt(2): all three agree (1.3862943611).
4. Fourteen random CI vectors with random non-diagonal S(A) (eigenvalues in (0.1, 0.9)), (n, N_alpha, N_beta) = (3,1,1), (4,1,1), (3,2,0), (4,2,1), (4,2,2), (5,2,1), (5,2,2), (5,3,2), (5,3,3), (6,3,3), (6,4,2), (6,4,3), (6,4,4), (8,4,4): the largest |new - explicit| is 2.7e-15; the largest |old - explicit| is 3.3e-2 (case (5,2,1)); the two cases with one electron per spin agree for both functions; the distributions of the electron number agree with the explicit ones to 3.3e-16 for both functions.
5. Orbital blocks: 16 cases (n = 5, electrons (2,2) and (3,2), blocks {0,1}, {1,3}, {0,2,4}, {2}, {1,2}, {0,3}, {3,4}, {1,2,4}): the largest |old - explicit| and |new - explicit| are both 8.9e-16.
6. Production size, the RHF determinant with the basin overlap matrices of the full-CI density, against the closed form -2 sum [nu ln nu + (1 - nu) ln(1 - nu)] over the occupied block of S(A): LiH, R = 3.015 bohr, region Li: closed form 0.4855127035, old +9.1e-5, new +1.0e-15; H8 at 3.6 bohr, first two basins: 0.5872526434, old +5.9e-4, new -3.7e-13; H8 at 1.8 bohr, first four basins: 1.1042577342, old +2.9e-3, new +1.5e-7, because one eigenvalue of S(A) is 1.0000000173 (quadrature error) and the function sets it to 1.

7. A third, independent explicit calculation, in the Wolfram Language (`explicit_entropy.wl`, output `explicit_entropy_wl.log`; the cases are exported by `export_cases.py` into `cases.json`): the three-orbital determinant with weights (1, 1, 1)/sqrt(3) and three random vectors, (n, N_alpha, N_beta) = (4,2,1), (4,2,2), (5,3,2), each in the eigenbasis of its S(A). The Wolfram Language result equals the Python explicit calculation to 8.9e-16 and the function with the sign to 4.4e-16, and differs from the function of 2026-12-04 by 8.7e-2, 2.7e-3, 3.6e-2 and 2.9e-2. The Wolfram Language program builds the Fock state with sparse associations and singular value lists of the sector matrices; it shares with the Python explicit calculation only the construction (the operator expansion with Jordan-Wigner signs), not the code.

### Regression gate (`gate_small.py`, `gate_small.log`)

The PySCF tree was merged with upstream on 2026-12-10, after the runs of 2026-12-04, and the environment of this recomputation is the original one (the `env` directory of the PySCF source tree). Before anything was replaced, H2 (eight distances) and LiH (2.0, 3.015, 6.0 and 11.0 bohr) were rerun with the old function and every saved field of `h2.json` and `lih.json` was compared. All fields agree to 1.6e-9 or better, with three exceptions that are not changes of the computation: the label `owner` of the H2 atoms at 1.0, 1.4 and 2.0 bohr (the two equivalent atoms exchange labels), the orbital entropies and the largest mutual information of the basin-localized orbitals of H2 at 10 bohr (4.5e-6 and 2.0e-6; the localization is nearly degenerate at long range, as the page says), and the closure error of the LiH overlap matrices (5.2e-8). The H8 rerun reproduces its saved fields to 2e-13 or better (next table).

### Quantities that do not change (rerun with the new function: `rerun_small.py`, `rerun_chain_par.py`; largest |new - saved|)

| quantity | largest difference |
|---|---|
| H2, eight distances: S(A) (the two functions give identical values), H[P(N_A)] | 5.6e-15, 2.8e-15 |
| H2: P(n), delta, block entropy of the basin-localized orbitals, orbital entropies of canonical and natural orbitals | 1.9e-14, 3.3e-15, 4.9e-15, 6.2e-15 |
| LiH, nine distances: block entropy of the basin-localized orbitals | 5.2e-10 |
| LiH: H[P(N_A)], P(n), delta, N(Li), E | 4.8e-10, 2.2e-10, 4.1e-10, 2.4e-10, 1.1e-14 |
| LiH: orbital entropies of natural and of basin-localized orbitals | 2.1e-10, 3.5e-9 |
| LiH: orbital entropies and largest mutual information of canonical orbitals | 3.3e-7, 6.5e-7 (full-CI vectors converged to 1e-12 in energy differ at that level between runs) |
| H8, both spacings: E, N, delta, closure error | 1.0e-14 or less |
| H8: H[P(N_A)] of the cuts, variance of N_A of the cuts | 1.0e-14, 1.6e-13 |
| H8: orbital entropies s_i in the five orbital sets | 4.7e-14 |
| H8: orbital mutual information I_ij in the five orbital sets | 7.1e-14 |
| H8: cut (bond) entropies of orbital blocks in the five orbital sets | 1.7e-13 |

The DMRG results of Figures 8 and 10 and the convergence tables come from block2 (not repeated) and from these exact orbital entropies; they do not call `region_entropy()` with a basin overlap and are unchanged.

### Values that changed (S(A) with the sign, same overlap matrices)

LiH, region Li basin (the first S(A) column is the saved value of 2026-12-04, equal to the rerun with the old function to 1e-9):

| R (bohr) | S(A) before | S(A) after | change | printed on the page |
|---|---|---|---|---|
| 2.0 | 0.628392 | 0.627966 | -4.3e-04 | 0.6284 → 0.6280 |
| 2.5 | 0.567258 | 0.567090 | -1.7e-04 | 0.5673 → 0.5671 |
| 3.015 | 0.544014 | 0.543907 | -1.1e-04 | 0.5440 → 0.5439 |
| 4.0 | 0.600492 | 0.600400 | -9.2e-05 | 0.6005 → 0.6004 |
| 5.0 | 0.852728 | 0.852635 | -9.3e-05 | 0.8527 → 0.8526 |
| 6.0 | 1.115460 | 1.115448 | -1.2e-05 | 1.1155 → 1.1154 |
| 7.0 | 0.994728 | 0.994728 | -7.1e-07 | 0.9947 → 0.9947 |
| 9.0 | 0.770580 | 0.770580 | -1.7e-07 | 0.7706 → 0.7706 |
| 11.0 | 0.710183 | 0.710183 | -5.7e-09 | 0.7102 → 0.7102 |

H8 at 1.8 bohr, S(A) of the first k basins:

| k | before | after | change |
|---|---|---|---|
| 1 | 1.395429 | 1.395307 | -1.2e-04 |
| 2 | 1.089730 | 1.087467 | -2.3e-03 |
| 3 | 1.483020 | 1.482123 | -9.0e-04 |
| 4 | 1.175833 | 1.173516 | -2.3e-03 |
| 5 | 1.483020 | 1.482123 | -9.0e-04 |
| 6 | 1.089730 | 1.087467 | -2.3e-03 |
| 7 | 1.395429 | 1.395307 | -1.2e-04 |

H8 at 3.6 bohr:

| k | before | after | change |
|---|---|---|---|
| 1 | 0.986357 | 0.986357 | +3.7e-07 |
| 2 | 0.646205 | 0.646125 | -8.0e-05 |
| 3 | 1.011957 | 1.011938 | -1.9e-05 |
| 4 | 0.708812 | 0.708732 | -8.0e-05 |
| 5 | 1.011957 | 1.011938 | -1.9e-05 |
| 6 | 0.646205 | 0.646126 | -8.0e-05 |
| 7 | 0.986357 | 0.986357 | +3.6e-07 |

Section 9: the largest |S(A) - bond entropy of the basin-localized orbitals| over the cuts is 0.2047 before and 0.2024 after at 1.8 bohr, and 0.1066 before and after at 3.6 bohr; the page prints 0.20 and 0.11, before and after. The H2 values do not change (table above).

### Changes of the page and of the data file

- Section 6: the paragraph "Limitation of the computed regional entropies" is replaced by the paragraph "Check of the signs", which states the factor, the test and its results, and the size of the change. Its numbers are those of the section "Test kept" and of the tables above.
- Section 7: the provenance sentence says that the environment of the first calculations has block2 0.5.4 (file `block2-0.5.4.dist-info` of the environment, installed 2026-12-04 06:06; the DMRG runs, which are not repeated, wrote their results at 06:53 and 06:55), and gives the date, PySCF 2.15.0, NumPy 2.5.4, SciPy 1.18.1 and Python 3.14.10, and says that the rerun reproduced the energies, populations, delocalization indices and number distributions of the first calculations to 1e-9 or better (the largest differences of the rerun and of the gate are 4.8e-10 and 6.2e-10).
- Figure 7 (LiH panel) and Figure 9 (both panels): the S(A) series were regenerated with the plotting formulas of `page.py` (`plot()`, `poly()`), after the same code had reproduced the committed old series byte for byte (`update_dmrg_page.py` asserts that each old series occurs once). The coordinates move by at most 0.2 pixel.
- The S(A) cells of the LiH table: six rows change in the fourth decimal (table above); the other three print the same.
- The seven notes "affected by the limitation described in Section 6" or "to be recomputed" are removed: the captions of Figure 7, of the LiH table and of Figure 9, the last sentence of the LiH paragraph, the last sentence of section 9, the status row and the limitation list of section 12 (the status row now says that the regional entropies were recomputed with the permutation sign).
- `site/assets/research-dmrg-qtaim/data.json`: 23 values of `S_region` (nine LiH rows and seven cuts at each H8 spacing). No other value changes; re-dumping the old file with the same separators reproduces it byte for byte, so the diff contains only these values.

### Files (untracked, in `build/handoff/research-dmrg-qtaim-2026-12-11/`; sha256)

The directory name carries the date on which the work began (2026-12-11); the runs are dated 2026-12-12.

- `common.py` `336ae443878e6a32853dc46e726e7d417805c24646aea43b922c5f927abaca95` (corrected); `common_original.py` `53025192263b091d8c5327190dfd30c9a456bf9a3d7c32c0d6d2636fa9f36add` (the file of 2026-12-04, identical to `build/handoff/research-dmrg-qtaim/common.py`).
- `test_region_entropy.py` `27a4b528d16b31730f9047b0bf632d395155b2e8a8c9de59517976701a8e3784`, `test_region_entropy.log` `18ee7ca95a7bc794da3e56408e4e4ed4b894784279759caed705465c925814b1`.
- `gate_small.py` `0a173ffd6e046ab5337cac7c1ed37803ce51d7057c7b6bd57c5fda9f872ebca2`, `gate_small.log` `e62c44d495e830a28fefb32711e0b3e053122a2893ab18b54aeb5e2c689ca918`.
- `rerun_small.py` `fe19597e4d2aeea2a2896592b5f9048b6c9e0f117f4c60cbe16abfc2d5952100`, `rerun_small.log` `1b8adc4f19a22d5185ec3af46cd6991f5fdc1196b0260da77c5c34eb4c0641d9`, `h2_new.json` `72343da5b0bb6699aa298ba7fdc1f46c85972431aa89975cbc92dcd2c8377b96`, `lih_new.json` `dcc96f80411037f00856742b09406ce5dd396f9f46e402bbd7b6e3ce5e1cbf24`, `sign_effect_small.json` `e5f166d5143947fe6df2344af40aaa6816a60fb1ff6883fe0277de480ea1dbff`.
- `rerun_chain_par.py` `35e70a15f47b76355de07715cdff3e3629dc5cb7b99d0f1c934be27fa598114a`, `rerun_chain_par_1.8.log` `fbb75873d1deffe8ac094eef1801c29bee4818340cfe2b131c7cbe953811952f`, `rerun_chain_par_3.6.log` `c69a9764d840b7ec6d2e74d571866db156d65e8d02344d71899ffbdb66fb465d`, `chain_1.8_new.json` `b5e800ecec4e666fd81094eb663bb3a28ad7683d9ba081c450bb3dcd8434b408`, `chain_3.6_new.json` `8ff16f12c8554571f1ac084cb5ff62d7099027e4ff4b9100d2544bc31e3c2a30`.
- `update_dmrg_page.py` `a4a1fedf7e077c254beed3eadf6f00017fa09cf283989661321673cd9948610b`.
- `explicit_entropy.wl` `9677b9e143270b85987e2b292c05500136e908ad251162997010885613281744`, `explicit_entropy_wl.log` `331961c41aa08a53fb4ec619b5a1a4f7829ee55077e1340369adb428f2bbe82c`, `export_cases.py` `5287bd0660f686c9e4078b73391798655cca8e0b907cff6c23012ab683ea6b6a`, `cases.json` `92e5bd03c196c25a84eec4e763ee34440b721f30c3e6b49c223cbfb152e98691`.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 2. **Final verdict:** PASS (round 2).
- **Page read by the final round:** sha256 `477a132a26c27c7670615f8b9a7e5eb37392d507b78f0de6e910c1238ffffdf7`. The page was not changed after this round; its sha256 is the one this round read.
- **Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers:** PASS (1 read); page sha256 read `477a132a26c27c7670615f8b9a7e5eb37392d507b78f0de6e910c1238ffffdf7`. The findings and their dispositions are in the section below.
- **The reviewer could not check:** A rerun of the DMRG calculations (block2), PySCF or libqtaim; the citations marked [abstract] or [record] against their primary texts; the libqtaim runtime beyond the supplied logs.

### Round 1: FAIL (page sha256 `2f533b3fcef242e1685eeb8abb372a26adff2f7615e76e35fe76fe3261bbf51a`)

The reviewer re-derived the Schmidt decomposition and the entropy bound, the density with G and K and the relation K - G = -1/4 laplacian of rho, the regional Lagrangian, the delocalization sum rule, the mode splitting and the single-determinant entropy bound, and found them correct. It did not find the data file that the page names, so it checked none of the numbers; the blocking finding rests on a mistake about the package, and the round is repeated with the file at the path the page names.

- 1 [blocking] "The numbers behind the figures and tables are in ../assets/research-dmrg-qtaim/data.json." The file is not in the package, so no number on the page can be traced. Disposition: Rejected. The file was in the package, as data/data.json (it is in the reviewer's own list of inlined files, with sha256 408d6848...), and the prompt said so. The path differs from the page's link, and the reviewer did not match the two. Round 2 places the file at data/assets/research-dmrg-qtaim/data.json and says in the prompt that this is the file the page names. This round checked no number of the page, so it does not count toward a passing verdict.
- 2 [minor] The letter s names the orbital entropies s_i and s_ij and also the eigenvalues s_k of S(A) (and the probability s). Disposition: Applied. The eigenvalues of S(A), the mode weights and the probability in the inequality are now written with the Greek letter nu. The reviewer proposed lambda, which the page already uses for the localization index. Now s names only the orbital entropies. The change is in five equations, one sentence and the five labels of the splitting figure.
- 3 [minor] The sentence "Its square puts tr[D S(A) S(A)] where the count above has tr[D S(A)]" is misleading, because the expectation of the square of the compressed operator contains two-particle terms. Disposition: Applied in part. The sentence now reads "Its square has the self term tr[D S(A) S(A)] where the count above has tr[D S(A)]". It then says which term differs: the pair term has the same form in both, and only the self term changes (the product of two compressed one-body operators gives S(A) twice). The reviewer's reading, that the sentence equates the expectation of the square with tr[D S(A) S(A)], is not what it said, and the reviewer's rewrite is not used.
- 4 [minor] The caption "Library angular grids: (θ, φ) as listed." refers to grids that the page does not list. Disposition: Applied. The grids are listed in the column headings of the table. The caption now says that they are given there.
- 5 [minor] The tag statement in the references (abstract and record tags, no primary text read in full) means that the package cannot confirm that each citation supports the sentence that cites it; the reviewer proposed a vaguer wording. Disposition: Rejected. The tag statement is the page's own statement of provenance, as the project requires, and the proposed wording would hide which citations rest on abstracts. Checking the citations against their sources is the task of the Gemini recheck.

### Round 2: PASS (page sha256 `477a132a26c27c7670615f8b9a7e5eb37392d507b78f0de6e910c1238ffffdf7`)

The reviewer traced the numbers of the small-molecule tables, the H8 tables and the convergence numbers to data.json and the JSON and log files of the package, re-derived the Schmidt decomposition, the density and kinetic densities, the regional Lagrangian, the delocalization index, the mode splitting with the weights nu_k and the single-determinant entropy bound, and found no blocking problem; two minor findings repeated points of round 1.

- 1 [minor] The paragraph of section 5 on the square of the compressed operator is still ambiguous; the reviewer proposed a longer replacement that names the compressed operator O_A. Disposition: Rejected. The sentences are correct and say what differs: the square has the self term tr[D S(A) S(A)] where the exact count has tr[D S(A)], and the page uses the second. The proposed text would call the compressed-operator count "the second form above", which is the form that the page does not use, so it would reverse the page's meaning; it also adds a new operator symbol for one use.
- 2 [minor] The tag statement in the references should be replaced by a longer statement about the degree of checking. Disposition: Rejected. The statement on the page is the page's own provenance statement: it says what each tag means and that no primary text was read in full. The replacement says the same in more words. Checking the citations is the task of the Gemini recheck.

## Second read (2026-12-11): Wolfram AI, gpt-5-mini, focused on citations and numbers

- **Why:** the second read of these pages was planned for Gemini, after 2026-12-12 20:48 CST. On 2026-12-11 the maintainer decided that no review waits for Gemini or Codex, so the Wolfram AI made it. It was asked to check only the numbers and the citations, with the data files, the excerpts of the local primary texts that the author read, the text of the drawings and the record inlined.
- **Reads:** 1. **Final verdict:** PASS (read 1).
- **Page read by the final read:** sha256 `477a132a26c27c7670615f8b9a7e5eb37392d507b78f0de6e910c1238ffffdf7`. The page was not changed after this read.
- **Status:** (Superseded by the recomputation of 2026-12-12, section below: finding 1 is closed.) the page stays in review for its numbers whatever the verdict: finding 1 of the Codex review is confirmed: the program that computed the regional entropies S(A) of LiH and H8 omitted the fermionic permutation signs, so those values, the black curves of Figure 9 and the differences quoted from them need recomputation, which changes numbers.
- **The reviewer could not check:** The references against their primary texts and abstracts (the page tags them [abstract] or [record]); a rerun of block2, PySCF or libqtaim; behavior of the library beyond the supplied files.

### Read 1: PASS (page sha256 `477a132a26c27c7670615f8b9a7e5eb37392d507b78f0de6e910c1238ffffdf7`)

The reviewer traced every number of the tables, captions and figure labels (the library against own integration for LiH and H2, the H8 basin tables, the H2 and LiH dissociation tables, the bond-dimension convergence tables, the figure numbers) to data.json, lib_small.json and cps.json and found them consistent and correctly rounded; three minor findings concerned the statement on the library, the tag statement and the missing titles in some references.

- 1 [minor] "libqtaim 1.5.0 does not export these matrices" cannot be verified beyond the supplied files; the reviewer proposed "libqtaim 1.5.0 (as used here) does not export these matrices". Disposition: Rejected. The sentence is about the release, and it is accurate: for this read I searched the public header of release 1.5.0 (commit 6db4612), and the word overlap occurs there only in a comment on the primitive overlap that checks the orthonormality of the orbitals; no function returns atomic overlap matrices. The proposed parenthetical would say the same in more words.
- 2 [minor] The tag statement in the references should be followed by a sentence saying that claims that rely on the full text are supported only by a [read] tag with an excerpt. Disposition: Rejected. The statement is the page's own statement of provenance, and it already says that no primary text was read in full; the added sentence repeats it.
- 3 [minor] Some reference entries give no title (for example Barcza and others, Phys. Rev. A 83, 012508). Disposition: Rejected. Every entry gives its authors and its journal, volume, page and year, or its arXiv identifier, which identify the paper; the page names the papers it uses in its text. Adding titles to a reference list is outside a realignment.

## Full review (2026-12-11): Codex gpt-6-astra ultra

- **Why:** the maintainer asked on 2026-12-11 for a full Codex review of every new or changed page. Codex (gpt-6-astra, reasoning effort ultra, sandbox read-only) was given a scratch copy of the review package: the old and the new page, the difference, the record, the rules, the glossary, the earlier reviews, the data, the excerpts of the local primary texts and the text of the drawings. It could compute from the files and, as far as it could, look citations up.
- **Reviews:** 1. **Final verdict:** CHANGES REQUIRED (review 1).
- **Page read by the final review:** sha256 `477a132a26c27c7670615f8b9a7e5eb37392d507b78f0de6e910c1238ffffdf7`. The findings were applied or answered as listed, so the committed page differs from the bytes this review read. A second Codex review could not run (see below); the follow-up read by the Wolfram AI read the committed bytes.
- **Second review:** A second Codex review could not run: Codex's quota ended on 2026-12-11, and its runs answer that it is available again on 2026-12-18 at 22:23 CST. The maintainer's rule is that no review waits for Codex, so the Wolfram AI made the follow-up read below in its place. Codex has not read the changed page, and no retry was made before that date.
- **Status:** (Superseded by the recomputation of 2026-12-12, section below: finding 1 is closed.) the page stays in review for its numbers whatever the verdict: finding 1 of the Codex review is confirmed: the program that computed the regional entropies S(A) of LiH and H8 omitted the fermionic permutation signs, so those values, the black curves of Figure 9 and the differences quoted from them need recomputation, which changes numbers.
- **The reviewer could not check:** Corrected LiH and H8 spatial entropies (the CI vectors and the basin overlap matrices are absent); independent reruns of PySCF, block2 and libqtaim, and the final MPS files; the release-specific claim that libqtaim 1.5.0 exports no overlap matrices (the supplied header is 1.11.0); the published destinations and the data URL; the full primary texts; the previous review process.

### Review 1: CHANGES REQUIRED (page sha256 `477a132a26c27c7670615f8b9a7e5eb37392d507b78f0de6e910c1238ffffdf7`)

The spatial-entropy implementation omits fermionic permutation signs, so the LiH and H8 regional entropies cannot pass review. The tables and plotted values accurately reproduce the supplied JSON, but several mathematical statements and interpretations also need correction.

- 1 [blocking] Section 6: 'That gives the exact von Neumann entropy S(A) of the region'; region_entropy() in common.py builds positive splitting weights and omits the permutation signs of the regrouping. On a determinant of two same-spin electrons in three orbitals it returns 1.4735 where the explicit determinant formula gives 1.3863. The LiH and H8 values of S(A), Figure 7 (LiH), Figure 9 (black curves) and the differences 0.20 and 0.11 depend on it. Disposition: applied in part. I reproduced the defect on the supplied function and found that one sign factor, (-1) to the number of pairs of occupied orbitals with the B-mode before the A-mode, reproduces the explicit Fock-space entropy to ten digits on seven test cases (random states, one to two electrons per spin); with one electron per spin the supplied function is already exact, so H2 and the number distributions are not affected. The page now describes the construction with the sign, states the limitation in section 6 and marks every affected value; it prints those values as computed, because replacement values need the CI vectors and the basin overlaps and a rerun of the study (a change of numbers for the maintainer). The page stays in review.
- 2 [blocking] Section 12: 'H8 at M = 64 and above is close to the exact bond dimension for localized orbitals'; numerical accuracy is not an exact Schmidt rank, and the larger M still distinguish the orbital choices. Disposition: applied. Now: already close to full-CI accuracy for the chain-ordered basin-localized and Löwdin orbitals, while the other orbital choices remain distinguishable (checked in chain_1.8.json and chain_3.6.json: at M = 64 the two chain-ordered errors are about 1e-7 and 4e-9 hartree, the canonical ones 7e-4 and 2e-2).
- 3 [blocking] Figure 1: 'every basin quantity then contracts an RDM with them'; the overlap matrices give populations and count moments only. Disposition: applied. The caption now says what the overlap matrices give and that kinetic and Coulomb energies need further basin integrals and regional entropies further information.
- 4 [blocking] Section 5: 'The two agree only if the orbitals are confined to A or its complement'; equality for every state needs S(A) to be a projector, which is weaker than a confined basis. Disposition: applied. Now: the two agree for every state precisely when S(A) is a projector, that is when the orbital space has a basis confined to A or to its complement; for a particular state when the two traces are equal.
- 5 [blocking] Section 5: the substitution of the internuclear distance is called the leading estimate without an asymptotic argument. Disposition: applied. Now: approximating the Coulomb kernel by the inverse internuclear separation gives the expression; this approximation has no error estimate here.
- 6 [blocking] Figure 8: errors near 1e-5 'reflect the sweep convergence thresholds'; the runs do not establish the cause. Disposition: applied. Now: not resolved by these runs.
- 7 [blocking] Section 11: 'The entropy of a sharp region in a quantum field theory is not finite' is too general. Disposition: applied. Now: sharp spatial cuts generally produce ultraviolet-divergent entanglement entropy in an unregulated relativistic continuum field theory, and the finite-orbital calculation does not include that vacuum contribution.
- 8 [minor] Section 2: 'a small S_k does not guarantee a small truncation error' is ambiguous. Disposition: applied. Now: the entropy alone does not determine the discarded weight at a chosen bond dimension; the Schmidt spectrum is also needed.
- 9 [minor] Section 12 and section 6: the computed H2 limit does not show that no function of delta gives S(A). Disposition: applied. The status cell now says 'follows from the independent configuration contribution' and section 6 gives the argument with a product spin state and a singlet.
- 10 [minor] Section 5: N_A changes meaning between the operator and its expectation value in the self term and the localization identities. Disposition: applied. The expectation value is written in the three displays and the label says 'for distinct, disjoint basins'.
- 11 [minor] Section 6: sign conventions of the mutual information also differ between authors. Disposition: applied. Reworded as suggested.
- 12 [minor] Section 5: 'the cumulant part of it' is ambiguous. Disposition: applied. Now the exchange-correlation density.
- 13 [minor] Figure 10: 'Line width is proportional to I'; the drawing uses an affine width. Disposition: applied. Now 'increases linearly with I'.
- 14 [minor] Section 1: the project message is incomplete. Disposition: applied. The full message replaces the sentence.
- 15 [minor] Lede: two definitions exceed the roadmap-only text after the opening question. Disposition: applied. Both sentences are deleted.
- 16 [minor] Section 7: program versions and states are missing. Disposition: applied in part. The page now says that the full-CI calculations target singlet states (common.py uses the singlet solver), that the DMRG calculations conserve electron number and spin projection without spin adaptation (added after the follow-up read; chain.py uses the spin-projection symmetry with total spin projection zero), and that the versions of PySCF and block2 were not recorded. The versions cannot be recovered from the records.
- 17 [minor] Sections 3 and 11: three MathML instances of the integrated Lagrangian are italic. Disposition: applied. All three are upright.

## Follow-up read after the Codex review (2026-12-11): Wolfram AI, gpt-5.4, focused on what changed since Codex read the page

- **Why:** A second Codex review could not run: Codex's quota ended on 2026-12-11, and its runs answer that it is available again on 2026-12-18 at 22:23 CST. The maintainer's rule is that no review waits for Codex, so the Wolfram AI made the follow-up read below in its place. Codex has not read the changed page, and no retry was made before that date. The Wolfram AI was given the text of the page now, the difference from the version that Codex read, the text of Codex's review, this record, the rules and the data of the earlier second read, and was asked to check that each Codex finding was resolved correctly and to review the changed text as new text. It reads inlined text only and runs nothing. The model is gpt-5.4, as the coordinator directed on 2026-12-11; a first submission to gpt-5-mini was superseded when that instruction arrived and is not recorded. The package held no personal name, e-mail address or path under the home directory (placeholders replace them in the scripts and logs).
- **Reads:** 3. **Final verdict:** PASS (read 3).
- **Page read by the final read:** sha256 `5032c54c6e72e4b530e97440aad89194d37b3811236c2994d0174c657a281c57`. No edit of the page followed this read.
- **Status:** (Superseded by the recomputation of 2026-12-12, section below: finding 1 is closed.) the page stays in review for its numbers whatever the verdict: finding 1 of the Codex review is confirmed: the program that computed the regional entropies S(A) of LiH and H8 omitted the fermionic permutation signs, so those values, the black curves of Figure 9 and the differences quoted from them need recomputation, which changes numbers.
- **The reviewer could not check:** The corrected LiH and H8 regional entropies, the LiH curve of Figure 7, the black curves of Figure 9 and the quoted differences after recomputation (the CI vectors and code are not inlined); external citation support; the statement that libqtaim 1.5.0 exports no overlap matrices.

### Read 1: FAIL (page sha256 `c091b4aeb8f628022e8acaa66bc67c8cee0016fae07cf29a1d8798002a5e3ebc`)

Reviewer's summary: most Codex findings were resolved correctly and the new caveats about the invalid LiH and H8 regional entropies are present and accurately framed as open; one blocking mechanics violation was reported, which the reviewer retracts in its own text ('this is not a valid mechanics finding. Fix: none'). The reviewer judged all seventeen Codex findings resolved, and re-derived the count identities, the sum rule, the entropy decomposition and the determinant bound.

- 1 [blocking] '<mi mathvariant="normal">L</mi>' is called forbidden by RULES.md, and in the same sentence the reviewer concludes that it is not a valid mechanics finding (fix: none). Disposition: not applied. Reviewer error. The repository forbids the attribute value bold only; the upright integrated Lagrangian L is required by the notation rule of RULES.md and Codex asked for it (finding 17 of its review); the other pages of the site use mathvariant normal for upright letters, and mtext is not a substitute for an identifier. The reviewer retracts the finding in the same sentence.
- 2 [blocking] The same attribute is raised again for the three places where the page now uses an upright L; the reviewer adds that it cannot raise it as a violation (fix: none). Disposition: not applied. Reviewer error. The repository forbids the attribute value bold only; the upright integrated Lagrangian L is required by the notation rule of RULES.md and Codex asked for it (finding 17 of its review); the other pages of the site use mathvariant normal for upright letters, and mtext is not a substitute for an identifier. The reviewer retracts the finding in the same sentence.

### Read 2: PASS (page sha256 `c091b4aeb8f628022e8acaa66bc67c8cee0016fae07cf29a1d8798002a5e3ebc`)

Reviewer's summary (the prompt now said that mathvariant normal is correct): the changed passages were checked against the Codex findings, the record, the diff and the data; the blocking Codex findings are resolved, and the open issue about the LiH and H8 regional entropies is accurately flagged on the page instead of being asserted as settled. The reviewer judged all seventeen Codex findings resolved, re-derived the count identities, the sum rule, the projector statement and the constant-kernel wording, and spot-checked the H8 graph, the populations, the H2 and LiH tables and the M = 16 tables against cps.json and data.json.

- 1 [minor] The provenance sentence of section 7 does not say that the DMRG calculations conserve electron number and spin projection without spin adaptation, although Codex asked for it and Figure 8 says 'no spin adaptation'. Disposition: applied. The sentence was added (the calculations use the spin-projection symmetry of block2 with total spin projection zero and no spin adaptation, as chain.py shows); no number changed.

### Read 3: PASS (page sha256 `5032c54c6e72e4b530e97440aad89194d37b3811236c2994d0174c657a281c57`)

Reviewer's summary: every changed passage was checked against the Codex findings, the dispositions in the record and the inlined data; the Codex findings are resolved on the page or rejected for sound reasons, and the open problem with the LiH and H8 regional entropies is disclosed correctly instead of asserted away. The reviewer judged all seventeen Codex findings resolved.

- 1 [minor] The provenance sentence says that the PySCF and block2 versions 'were not recorded'; the reviewer finds this slightly less explicit than Codex's 'are unavailable in the supplied calculation records'. Disposition: not applied. 'Were not recorded' is accurate and plain, and the record explains that the versions cannot be recovered; no change is needed.

## Read of the recomputed numbers (2026-12-12): Wolfram AI, gpt-5.4

- **Why:** The maintainer accepted the recomputation of the regional entropies on 2026-12-11 (section "Recomputation of 2026-12-12"). No review had read the recomputed numbers: Codex is unavailable until 2026-12-18 22:23 CST and Gemini has not read this version. The Wolfram AI (gpt-5.4 through the review server; no fall back to gpt-5-mini was needed) was given the page text, the difference from the page before this work, this record, the rules, the Codex review, and the recomputation's scripts, logs and JSON files, and was asked to check every changed number against them, the cause and the method, and that no text still calls a number invalid. It reads inlined text only and runs nothing.
- **Reads:** 4. **Final verdict:** PASS (read 4).
- **Page read by the final read:** sha256 `d25c650d5e38d556b5709b0e0de7e8f2e059774ca60924f172dc7bbc8a3db797`. No edit of the page followed this read; the sha256 is that of the committed bytes.
- **Status:** (Superseded by the full review of 2026-12-12, last section: the page passed.) the page stays in review (Codex and Gemini have not read the recomputed numbers, and the references carry [abstract] and [record] tags only).
- **The reviewer could not check:** A rerun of PySCF, SciPy, NumPy or block2, or of the scripts; the original files chain_1.8.json, chain_3.6.json, h2.json and lih.json (their values are copied into the logs and the change list); the page-linked data.json on a live site; the drawings beyond the quoted snippets of svg-changes.txt.

### Read 1: PASS (page sha256 `ae9daec9578340c1cb187497634abce3f98fc3482f10bd195e96d9160a514e29`)

Reviewer's summary: the recomputed LiH and H8 regional entropies, the new section 6 test numbers, the updated provenance sentence and the removal of the stale notes are consistent with the supplied data and with the record. The reviewer checked the six changed LiH cells and the three unchanged ones, the two drawings, every number of the new paragraph of section 6 (1.4735 and 1.3863, the fourteen vectors, 3x10^-15, 3x10^-2, 10^-15, 4x10^-13, 1x10^-7, 2x10^-8, 9x10^-5, 6x10^-4, 3x10^-3, 4x10^-4, 2x10^-3, 8x10^-5), the sign formula against the code, the claims about the unaffected quantities, the section 7 numbers, the removal of the seven notes, the differences 0.20 and 0.11, and the cause (parity of the reordering; sector-constant for blocks and for one electron per spin).

- 1 [minor] "The regional entropies of LiH and H8 were recomputed on 2026-12-11 with PySCF 2.15.0, NumPy 2.5.4 and SciPy 1.18.1": the page gives no Python version, while the record gives 3.14.10. Disposition: Applied. The page now reads "PySCF 2.15.0, NumPy 2.5.4, SciPy 1.18.1 and Python 3.14.10", and the record lists 3.14.10 under Numbers. The page was read again (read 2).

### Read 2: PASS (page sha256 `dae8219d4dcac60c436d5ade840a5b8d89abaf0e39c1b47911a2edc5b2302baa`)

Reviewer's summary: the changed LiH and H8 regional-entropy numbers trace to the supplied outputs, the old -> new values agree with the JSON and logs, the page carries no stale note, and the new section 6 explanation agrees with the corrected code and the test log. The reviewer found no blocking problem.

- 1 [minor] "The regional entropies of LiH and H8 were recomputed on 2026-12-11 with PySCF 2.15.0, NumPy 2.5.4, SciPy 1.18.1 and Python 3.14.10": correct, but the version can be verified only from the record and the page, not from an environment. Fix: no change. Disposition: No change needed; the reviewer proposes none. The versions are those of the study's original environment, as printed by the interpreter that ran the scripts (`env/bin/python` of the PySCF source tree: Python 3.14.10, NumPy 2.5.4, SciPy 1.18.1, PySCF 2.15.0).

### Read 3: PASS (page sha256 `e61f318913a302258464d02720263182df0d4a9ef046e37bc9e047a6714f08a4`)

Reviewer's summary (read of the page after the date of the recomputation in section 7 was corrected to 2026-12-12, the day on which the runs were made): the changed numbers are consistent with the recomputation files and the record, the sign explanation of section 6 matches the code difference and the test log, the changed LiH and H8 values match the new JSON and the rounding, and the stale notes were removed as recorded.

- 1 [minor] "The versions of PySCF and block2 were not recorded for the first calculations.": accurate, but block2 still has no version on the page; the reviewer proposes to add "and cannot now be recovered". Disposition: Applied differently. The statement that the version cannot be recovered would be wrong for block2: the environment in which the DMRG runs were made has block2 0.5.4 (`block2-0.5.4.dist-info`, installed 2026-12-04 06:06, before the runs that wrote chain_1.8.json and chain_3.6.json at 06:53 and 06:55). The page now says that the environment of the first calculations has block2 0.5.4, installed before them; PySCF is not recoverable (its source tree was merged with upstream on 2026-12-10), and the page says the version of PySCF was not recorded. The page was read again (read 4).

### Read 4: PASS (page sha256 `d25c650d5e38d556b5709b0e0de7e8f2e059774ca60924f172dc7bbc8a3db797`)

Reviewer's summary: the changed numbers agree with the inlined recomputation outputs, the changed values of the data file, the patch and the record; the recomputed LiH and H8 regional entropies, the new numerical claims of section 6, the updated provenance sentence of section 7 and the removal of the stale caveats are consistent with the sources and with the Numbers section of the record. The package now held the Wolfram Language check (explicit_entropy.wl and its output).

- 1 [minor] "The versions of PySCF and block2 were not recorded for the first calculations; the environment in which they ran has block2 0.5.4, installed before them.": the reviewer could not inspect the environment, only the record that states this; the page agrees with the record. Fix: no change. Disposition: No change needed. The record gives the evidence (the file block2-0.5.4.dist-info of the environment, installed 2026-12-04 06:06, and the times of the DMRG results, 06:53 and 06:55).

## Spelling pass (2026-12-11, after the full review)

Spelling only, and no change. The page, its figure sources and its assets were scanned by script for British forms by pattern, not by word list: -ise, -isation, -isable and -isably, -yse, -our, -re, doubled l as in the past tense of label and model, -wards, ae and oe, and a list of other British words; the British and American aspell dictionaries were compared as well. The snapshot of this page had 5 distinct British forms, all converted by the realignment; the scan of the text of the committed page finds none (every hit is an American word such as the plural of coefficient). No quotation or title of a cited work was touched.

## Numbers

Changed by the recomputation of 2026-12-12 (old -> new, as printed). LiH S(A): 0.6284 -> 0.6280 (2.0 bohr), 0.5673 -> 0.5671 (2.5), 0.5440 -> 0.5439 (3.015), 0.6005 -> 0.6004 (4.0), 0.8527 -> 0.8526 (5.0), 1.1155 -> 1.1154 (6.0); the rows at 7.0, 9.0 and 11.0 bohr print the same. The LiH curve of Figure 7 and the black curves of Figure 9 move by at most 0.2 pixel. In `data.json`, 23 values of `S_region` (tables above). The differences quoted in section 9, 0.20 and 0.11, are recomputed (0.2024 and 0.1066) and print the same.

Added: section 6, the paragraph "Check of the signs": 1.4735 and 1.3863 (the three-orbital determinant, old and new), fourteen (random vectors), 3x10^-15 and 3x10^-2 (agreement of the new function and deviation of the old one on them), 10^-15, 4x10^-13 and 1x10^-7 (the new function against the determinant formula, LiH and H8 at 3.6 and at 1.8 bohr), 2x10^-8 (the eigenvalue outside [0, 1]), 9x10^-5, 6x10^-4 and 3x10^-3 (the deviations of the old function there), 4x10^-4, 2x10^-3 and 8x10^-5 (the largest changes of S(A) of LiH and of H8 at 1.8 and 3.6 bohr); section 7: 0.5.4 (block2), the date 2026-12-12, 2.15.0, 2.5.4, 1.18.1 and 3.14.10 (versions) and 10^-9 (agreement of the rerun with the first calculations). The spacings 1.8 and 3.6 bohr, already on the page, are named again in the new paragraph. Removed: the cross references "Section 6" of the seven notes (the earlier record counted them as added). Every value is in the section "Recomputation of 2026-12-12" and its files. Notation (the superscript of J^0, subscripts, section numbers) is not counted as a number.

## Open items

- No earlier review record existed for this page.
- The references carry [abstract] and [record] tags only; the page says no primary text was read in full.
- The computed H₂, LiH and H₈ numbers rest on scripts and output in `build/handoff/research-dmrg-qtaim/` (untracked) and on `site/assets/research-dmrg-qtaim/data.json`; the DMRG scratch files are not supplied. The regional entropies of LiH and H8 rest on `build/handoff/research-dmrg-qtaim-2026-12-11/` (untracked) and on `data.json`.
- The page says libqtaim 1.5.0 does not export the basin overlap matrices; that statement is about the 1.5.0 release and was not rechecked against the current library.
- CLOSED by the recomputation of 2026-12-12 (section above). Codex review, finding 1 (confirmed by the realigning agent): `region_entropy()` in `common.py` (`build/handoff/research-dmrg-qtaim/`, untracked) multiplies each term by positive weights and omits the sign of the permutation that puts the A operators before the B operators. On a determinant of two same-spin electrons in three orbitals with S(A) = I/2 it returns 1.4735, the explicit determinant formula 1.3863. Seven test cases against an explicit Fock-space calculation (random states with (n, Nα, Nβ) = (3,1,1), (4,1,1), (5,1,1), (3,2,0), (4,2,1), (4,2,2), (5,2,1)) show errors up to about 0.04 nats whenever a spin has two or more electrons and none for one electron per spin. One factor in `table()`, W[i,j] multiplied by (−1) to the power Σ over the A orbitals q of the number of B orbitals below q, reproduces the explicit result to ten digits on all seven. The affected values are the LiH S(A) column (8 distances), the LiH curve of Figure 7, the black curves of Figure 9 (2 spacings) and the differences 0.20 and 0.11 in section 9; they are printed as computed and flagged on the page. Recomputation needs PySCF, the full-CI vectors and the basin overlap matrices and is a change of numbers, so it is left to the maintainer.
- The Wolfram AI full review and second read of this page passed it before the recomputation: neither found the defect, and Codex found it by running the function. Treat their verdicts on the regional entropies as superseded.
- Scope of the defect, checked by the realigning agent (`check_region_entropy4.py`) and confirmed by the rerun of 2026-12-11 (section above): `region_entropy()` is exact when it is called with a 0/1 diagonal overlap, that is for orbital blocks. It diagonalizes the overlap with `eigh` and rotates the CI vector to the eigenvectors, so the orbitals with eigenvalue 1 (the block) end up last in the order and the sign of the regrouping is the same for every term of a sector. Against an explicit Fock-space entropy the supplied function agrees to 9e-16 on sixteen cases (prefix, interior, every-other and non-adjacent blocks, single orbitals and pairs, for (2, 2) and (3, 2) electrons in five orbitals). The single-orbital and pair entropies, the mutual information of Figure 10, the Fiedler orders, the cut entropies of Figure 9 and the LiH block entropy are therefore not affected; the calls that are affected are those with a basin overlap, whose eigenvalues lie between 0 and 1: the LiH S(A) and the H8 black curve of Figure 9. The invalid S(A) values are also in `site/assets/research-dmrg-qtaim/data.json`, which the page links.

- The DMRG calculations (block2) were not repeated: they do not use `region_entropy()`, and their results are those of `chain_1.8.json` and `chain_3.6.json` of the original directory.
- Neither Codex (quota until 2026-12-18) nor Gemini has read the recomputed numbers.

## Mechanical checks, on the committed bytes

- Recomputation of 2026-12-12, preview build with the three recomputed pages registered temporarily in `site.json` (restored afterwards, not committed): `python3 tools/build_site.py --preview --rfwb <research code>` reports 101 pages built, 0 problems; the page parses as XML under the build wrapper, and has no exclamation mark, backtick, `mathvariant="bold"`, comment, local path, quotation mark or `wall`, and no British spelling candidate (the checks of the earlier phase, rerun on the committed bytes).
- The page parses as XML inside the builder's `<article-source>` wrapper, and a preview build of the page reports no problem.
- 5 of 12 inline drawings differ from the snapshot's: three in labels, wording or spelling, and two (Figures 7 and 9) in the plotted S(A) series of the recomputation.
- The numeric tokens of the visible text equal the snapshot's, except as listed under Numbers.
- No exclamation mark, backtick, `mathvariant="bold"`, comment, local path, quotation mark or `wall` in the page; American spelling checked by script.
- Space and join checks (a letter or punctuation mark touching an inline tag; punctuation running into the next word): no new join.

## Material prepared for the reviewer

The old page, the new page, their difference, the earlier records and outputs, the rules, the glossary, the prompt and the sources below, in one folder per page (kept by the realigning agent; the data are not in the repository).

- `site/assets/research-dmrg-qtaim/data.json` (in the repository); `build/handoff/research-dmrg-qtaim/` (not tracked by Git, without the `tmp_*` scratch folders): scripts, `chain_*.json`, `h2.json`, `lih.json`, `cps.json`, logs and the wavefunction files.
- Round 1 of the Wolfram AI review did not match the page's link `../assets/research-dmrg-qtaim/data.json` with the package's `data/data.json` and checked no number; round 2 carried the file at `data/assets/research-dmrg-qtaim/data.json`, and the scripts and logs as `.txt` copies (the review driver reads no `.py` or `.log` files).

- The recomputation of 2026-12-12: `build/handoff/research-dmrg-qtaim-2026-12-11/` (untracked; the files and hashes are listed in the section "Recomputation of 2026-12-12").
- The packages and the raw outputs of the reads of 2026-12-12 (`pN/review.md`, `pN.run.log`; the page text, the difference, the record as read, the data files and the prompt of each read) and the tools that built them are in `build/handoff/recompute-2026-12-12-reviews/research-dmrg-qtaim/` and `.../tools/` (untracked).

## Not verified

The Wolfram AI reviewer worked from the inlined text only (no web, no programs, no Lean, no PySCF), so statements about files not inlined, sources that were not supplied and the citation details that it could not confirm remain unverified, in the full review and in the second read. Codex read the package with its tools and could compute from the files; what it could not check is listed in its section. Gemini has not reviewed this version. The statements above about what was applied are the realigning agent's own, to be checked against the page and the diff.

## Full review (2026-12-12): Wolfram AI gpt-5.4

- **Reader:** an AI reviewer (gpt-5.4 through Wolfram AI Access, `LLMSynthesize`, run on the maintainer's review server), a different model family from the author's; not a human. Round 1 is a full read of the page as committed; round 2 is a focused read of the changes made after round 1.
- **Package of round 1:** the page as text, the data of the recomputation of 2026-12-12 (the data file of the page, the two chain results, the sign-effect record, the scripts and logs of the recomputation and of the independent explicit check, as text), the rules (writing, site, notation, proof status), the list of the 67 statements that may be called proved in Lean, and the register of postulates. Package of round 2: the page as text, the changes, the notes on round 1 (each finding with its disposition, and three questions), and the same rules and register.
- **Round 1** (page sha256 `d25c650d5e38d556b5709b0e0de7e8f2e059774ca60924f172dc7bbc8a3db797`; verdict CHANGES REQUIRED, 2 blocking and 2 minor findings). Re-derived and correct, by the reader: the matrix product state and Schmidt bound, the density and kinetic fields and the identity K - G = -(1/4) laplacian rho with the regional Lagrangian, the atomic overlap matrices and their sum rule, the second moment, delocalization and localization indices and their sum rule, the mode splitting, the number and configuration parts of the regional entropy, the determinant formulas and the inequality S(A) >= 4 ln 2 var N_A, and the explanation of the sign defect (supported by the difference of the two functions and by the independent explicit Fock-space check). Every number of the page that it could check was found equal to the data (its list shows no mismatch).
  - Finding 1 (blocking): the sentence that the action supplies balance laws for every region is unconditional, while the register treats the regional form of Schwinger's principle as a choice. **Disposition:** applied; the sentence now begins "Under the regional form of Schwinger's action principle, which the register of postulates adopts as a choice".
  - Finding 2 (blocking): the selector postulate and the determination theorem were stated more strongly than the register supports. **Disposition:** applied; the Maxwell source is said to motivate the choice and not to derive it, and the theorem fixes the basins "up to sets of zero volume" under its stated hypotheses.
  - Finding 3 (minor): the singlet character of the DMRG states is not established by the package. **Disposition:** no change; the replacement text proposed equals the sentence, which claims a singlet target for full CI only. The reader ruled in round 2 that the rejection is right.
  - Finding 4 (minor): the caption of Figure 1 said "converged 1-RDM", while Section 9 holds the full-CI basins fixed. **Disposition:** applied; "the 1-RDM that defines the surfaces".
- **Round 2** (page sha256 `35f88ba2975fc1e2c87e47c7a2a54dea3c9ddb3a5c48f58e0e22f140377a6fda`; verdict PASS, no finding). The reader found both changes correct and the lede no stronger than the register (entries on the regional action principle and on the selector) supports; it ruled that the determination wording is within what the register states, and that the page nowhere claims singlet DMRG states. No finding was rejected by the preparer without a ruling of the reader.
- **Open points of the earlier records:** the sign defect is closed by the recomputation (the reader found the package consistent with it). The recomputed values rest on scripts and output kept outside the repository: the package holds the scripts and logs as text; the originals and their hashes are listed in the section of this record that describes the recomputation. The statement that libqtaim 1.5.0 does not export the basin overlap matrices was checked by the preparer against the public header of the 1.5.0 commit and against the current header: neither declares a basin overlap matrix.
- **Checks by the preparer, outside the reader:** the table cells, the largest cut entropies, the differences 0.20 and 0.11, and the reproduction of the first calculations to 1e-9 or better were compared with the data by script (all agree); the bibliographic data of the twelve references (titles, authors, journals, volumes, pages, arXiv numbers) were checked against arXiv abstract pages and Crossref records and agree with the page; the tags remain the preparer's statement of what was read.
- **Not checked:** block2, PySCF and libqtaim runs (not repeated); the drawings as drawings; the primary texts of the references (the tags state that only abstracts or records were seen); the link to the register in the glossary (the reader could not open links).
- **Status:** passed. The text read in round 2 is the committed text.
