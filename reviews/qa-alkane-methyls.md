# Independent Review: `qa-alkane-methyls` ("How long must a straight-chain alkane be before its terminal methyl groups stop interacting appreciably, according to QTAIM?")

- **Page:** `site/articles/qa-alkane-methyls.html` (sha256 `09a72222ca24b867885d01a1717cce50d666962da8f322c7f54a06f5c648b18e`; not yet registered in `site.json`)
- **Data and scripts:** `build/handoff/ias-control-2026-12-03/alkane/` and `../xfer/` (git-ignored). sha256: `page.py` `c6df32e1…`, `an.py` `c1a84eae…`, `me.py` `49ff0123…`, `me_hf.py` `ea7d6b6e…`, `xfer/aim.py` `a0bc7105…`, `xfer/geom.py` `d37e6e34…`. Tree at `b269fde`; no `rfwb` commit applies.
- **Reviewer:** an AI reviewer agent that did not write the page. This is not a human review. Scripts and logs are in the session scratchpad `/tmp/claude-1000/s/316675546563/scratchpad/altreview/` (temporary).
- **Verdict:** **passed** (section 9), for the page with sha256 `495eaea08fdd6373c8f1caa62f6efc65f0892d60366bbb53c6ad0ea0c33a4327`. Sections 1–7 review the first version and section 8 the second; their verdicts are superseded.

## 1. Derivations re-derived

1. **Delocalization index.** With γ(1,2) = 2 Σ φ_i(1)φ_i(2), |γ|² integrated over A × B is 4 Σ_ij S_ij(A) S_ij(B). **Exact.**
2. **Exchange between groups.** For a closed-shell determinant ρ₂(1,2) = ρ(1)ρ(2) − ½|γ(1,2)|², normalised to N(N−1). The A–B cross terms of ½∬ρ₂/r₁₂ occur twice, giving −½∫_A∫_B |γ|²/r₁₂. **Exact** for the determinant. With Kohn–Sham orbitals it is the exact-exchange expression, not the PBE0 exchange-correlation energy between the groups.
3. **1/R replacement.** −δ/(2R) follows. The page's claim that it "improves as the groups separate" was not borne out over C4–C8 (section 3).
4. **Harmonics and dipole.** `aim.solid` returns Racah-normalised real harmonics without Condon–Shortley phase, ordered m = 0, cos 1, sin 1, ...; rank 1 is (z, x, y). The reordering in `an.py`, the sign of the total moments (nucleus minus electrons) and the shift q_a (R_a − R_C) are **correct**.
5. **Group–group Coulomb energy.** The formula (atom pairs, each atom truncated at rank L) is right. Its numerical representation in `an.py` is **not** (finding F1).

## 2. Numbers against the saved data

- `page.py`, run to a scratch path, reproduces the page byte for byte. R, δ, the exchange estimate, the group-charge column, charges, dipoles, the thresholds, the crossover, the ratios 0.28–0.32, the butane sum rule (4.4×10⁻⁴, +0.0030 e) and the 48×96 changes in δ and charge agree with the `.npz` files under my own loader.
- **Geometry** (all PBE0 and HF files): C–C 1.5300 Å, C–H 1.0900 Å, CCC 111.50°, CCCC 180.0°, methyl H–C–C–C 180°, ±60°, as stated. My own internal-coordinate builder gives the same interatomic distances to 10⁻⁸ bohr for C2, C4–C8, C12 and HF C6.
- **Coulomb columns do not reproduce.** See F1.

## 3. Independent recomputation

Own PySCF 2.15.0 SCF runs (no density fitting) on my own geometries. The `critic2` binary at `~/src/critic2/build` is a macOS arm64 executable, so I built critic2 from that source tree, out of tree.

**Own integrator** (adaptive Runge–Kutta ascent, randomly oriented rays), and a second version of it that finds **every** surface crossing along each ray.

**Ethane methyl charge (exactly 0 by symmetry):**

| route | methyl charge (e) |
|---|---|
| page | +0.0011 |
| page's integrator on my geometry, three orientations, 32×64 to 96×192 | +0.0002 to +0.0018 |
| critic2 (built from local source), Lebedev 590 / 2030 | +0.0016 / +0.0008 to +0.0009 |
| mine, all crossings, 32×64 and 48×96 | −0.0002 to 0.0000 |

In the ethane, C5 and C6 runs, about 60–500 rays per carbon leave the basin and re-enter it; the later segments hold 0.0010–0.0014 e per carbon. H basins show none.

**Pentane and hexane, all crossings** (32×64, 48×96, 64×128; both methyls, except that the C6 32×64 run finished only one; Coulomb for C6 from 48×96 and 64×128):

| | δ(A,B) | methyl charge (e) | classical Coulomb, rank 4 (kcal/mol) |
|---|---|---|---|
| C5 | 4.274–4.278×10⁻³ (page 4.3×10⁻³) | −0.0129 to −0.0141; 64×128: −0.0130, −0.0135 (page −0.0130) | 0.0975–0.0988 (page 0.099) |
| C6 | 1.127×10⁻³ (page 1.1×10⁻³) | −0.0131 to −0.0138; 64×128: −0.0132, −0.0135 (page −0.0131) | 0.0241 (page 0.023) |

My first-crossing runs at 64×128 and 96×192 give 0.102 for C5 and 0.026 for C6, with methyl charges −0.0111 to −0.0114. So the page's charges and Coulomb values for these chains are supported to about ±0.001 e and about 10%, partly by cancellation of the missed segments against angular error. C5 cannot be separated sharply from the 0.1 cutoff; the all-crossing runs fall below it.

**Direct Coulomb sum** (point–point 1/r over nuclei and weighted density points, no multipoles) against multipoles on the same surfaces: C4 0.2564 / 0.2537 and 0.2425 / 0.2401; C5 0.1118 / 0.1115 and 0.1021 / 0.1018; C6 0.0307 / 0.0306 and 0.0261 / 0.0261. This **validates the rank-4 atomic multipole representation** to about 1% or better, including C6. The coarser of each C4–C6 pair, and the C7, C8 and HF values below, are low-resolution surfaces: they test the method, not the table.

**Direct exchange integral** −½∬|γ|²/r₁₂ (20×40 rays, first crossing):

| chain | direct | −δ/2R, same points | ratio |
|---|---|---|---|
| C4 | −0.987 | −0.986 | 1.00 |
| C5 | −0.132 | −0.140 | 0.94 |
| C6 | −0.0275 | −0.0293 | 0.94 |
| C7 | −0.00717 | −0.00757 | 0.95 |
| C8 | −0.00172 | −0.00181 | 0.95 |
| C6 HF/def2-TZVP | −0.0181 | −0.0190 | 0.95 |

The estimate is good to about 6% here and **no exchange cutoff moves**. δ matches the page within 0.3% (HF C6: 7.31×10⁻⁴).

**Nonane, all crossings** (32×64, 48×96): δ = 2.920 and 2.919×10⁻⁵ (page 2.9×10⁻⁵); methyl charges −0.0134 to −0.0141; Coulomb 0.00800 and 0.00799 kcal/mol (page 0.0079). The C9 value, on which "below 0.01 from octane on" rests, holds.

**Volumes to ρ = 0.001 au.** Uniform cube grid, ethane (half the molecule by symmetry): 214.56–214.60 au; page 217.51. Multiwfn (`Multiwfn_noGUI`, mixed grids): ethane 214.57 (0.06 bohr spacing); at 0.10 bohr C2 214.69, C4 214.18/214.22, C6 214.20/214.14, C8 214.21/214.34. Page: about 217.5–217.7.

**Not independently recomputed:** charges and δ for C3 and C10–C12; all-crossing values for C4, C7, C8 and C10–C12; Coulomb values for C10–C12; HF charges, and converged HF Coulomb values. Multiwfn's basin charges (error several 10⁻³ e) were too coarse to test the methyl charge. The rank-4 corrections below come from the page's own saved moments.

## 4. Findings

- **F1 (numerical bug).** `an.sphere_charges` uses a sphere of radius 0.05 bohr. The fitted charges scale as Q/a⁴ and the pair sum loses precision at rank 4. An independent projection of the same saved moments onto regular harmonics (checked against random point charges), and the page's own routine with a = 0.2 or 0.5, agree with each other to about 10⁻⁵ kcal/mol and disagree with the page by up to 1.3×10⁻³ (n = 60 against 61 alone moves C5 from 0.0993 to 0.0977). Corrected: C5 0.098, C8 0.0057, C10 0.0026, C11 0.0042, C12 0.0017; HF C6 0.028, C8 0.0073, C10 0.0037. Thresholds and crossover are unchanged.
- **F2 (wrong numbers).** The whole volume column is high by about 3.5 au. `me.atom` sums radial weights of the nodes with ρ ≥ 0.001 (40 outer nodes). Rerunning the page's ethane integration with 40, 80, 160 and 320 outer nodes gives 217.51, 213.39, 214.12 and 214.15 au at an unchanged charge: the threshold sum depends on node placement and the printed value is not converged. The "within 0.18 au" claim has no support (the page's own 48×96 run moves C6 by 0.2 au). Ethane's methyl is slightly larger than the others, not smaller.
- **F3 (first crossing loses electrons).** Carbon basins are not star-shaped about the nucleus. This accounts for ethane's error of about +0.001 e, and probably for much of butane's +0.0030 e (I did not rerun C4 with all crossings). Ethane's row is wrong: charge is 0 by symmetry, and my all-crossing dipole is 0.2637–0.2640 au (page 0.2680). C5 and C6 dipoles (0.2546–0.2553) support the page's 0.2548.
- **F4 (understated uncertainty).** "Changes ... the methyl charge by at most 0.0002 e" compares two grids of one orientation. Rotating the rays moves C6 by 0.0004 e at 32×64 and my other runs span about 0.001 e; ethane's known error is 0.0011 e. The four-decimal charges and the 0.0012 e spread are at the noise level. The corrected 48×96 Coulomb change is 0.0006 kcal/mol (C6), not 0.0004; at C6 and 32×64, rotation alone gives 0.0233–0.0241, and 64×128 in my orientation gives 0.0249. The protocol's "difference between the two methyls" is zero by the symmetry of the angular grid and measures nothing.
- **F5 (false statement).** Section 5, "The ordering of the channels ... agree in kind": at C6, PBE0 has exchange (0.029) above Coulomb (0.023), HF the reverse (0.019, 0.028). The lede's "from heptane on" is therefore specific to PBE0.
- **F6 (unsupported statement).** "improves as the groups separate": see the ratio column above.
- **F7 (limitation needs more weight).** A reviewer's order-of-magnitude surrogate, −C₆/R⁶ with C₆(CH₄–CH₄) = 118 au (my TDHF/aug-cc-pVTZ), undamped, R = C…C, gives about 0.10 (C5), 0.024 (C6), 0.0085 (C7) and 0.0033 (C8) kcal/mol: comparable to the Coulomb term at C5–C8, comparable to the exchange estimate at C6 (0.029) and larger than it from C7. This is not a methyl–methyl dispersion energy, but the omission belongs in the lede, not only in section 6. Do not copy these numbers to the page without a computation of its own.
- **F8 (incomplete picture).** The compensating charge sits on the neighbouring CH2 (butane: each CH2 +0.0138 e in `c4_32_all.npz`; Bader 1990, Table 6.2), Butane's ethyl halves are neutral by symmetry, so that number alone says nothing about longer chains. Bader's Table 6.2 (HF/6-31G**) shows the adjacent CH2 compensating the methyl in pentane and hexane, with the central CH2 groups neutral. So each terminal ethyl unit is nearly neutral and the methyl–methyl q²/R term is not a net long-range interaction of the chain ends.

## 5. Citations

| reference | check | support and tag |
|---|---|---|
| Bader, *Atoms in Molecules* (OUP, 1990) | Crossref record; local PDF | `[record]` is conservative. §6.4 (pp. about 209–213, text read locally from OCR) states that the methyl bonded to methylene is constant across the n-alkanes within ±0.001 e, gains 0.0175 e relative to ethane's, and that the adjacent methylene supplies it. This supports section 4 and should be cited there as `[read]`. |
| Wiberg, Bader, Lau, *JACS* **109**, 1001 (1987) | Crossref: 109, 1001–1012; "...2. Additivity of group properties and the origin of strain energy" | Title supports "group additivity". `[record]` honest; full text not read. |
| Fradera, Austen, Bader, *J. Phys. Chem. A* **103**, 304 (1999) | Crossref: 103, 304–314, published in print 1999 (online December 1998); "The Lewis Model and Beyond" | Standard source for δ. `[record]` honest; full text not read. |
| Blanco, Martín Pendás, Francisco, *JCTC* **1**, 1096 (2005) | Crossref: 1, 1096–1109 | `[abstract]` matches the tag used in `rfwb/spec/`; I did not reread the abstract. No sentence on the page points to it. |

## 6. Markup

Parses under `xml.etree.ElementTree` inside a root element; no `!`, backticks, `mathvariant` or `[read]`. SVG colours are `#rrggbb` apart from `fill="none"`, which other pages also use. Cosmetic: the axis labels read `10^−1`.

## 7. Required edits

Regenerate through `page.py`; do not hand-edit numbers. Every number in the replacement sentences below that comes from this review must be regenerated by the author's own rerun before it goes on the page.

1. **`an.py`:** change `sphere_charges(Q,lmax,a=0.05,n=60)` to `a=0.2` (or use an analytic interaction tensor). Regenerate both tables, the Hartree–Fock table and the figure. Expected cells for the saved first-crossing moments (they will move if edit 3 is done; C6 then becomes about 0.024): main table C5 `+0.098`, C8 `+0.0057`, C10 `+0.0026`, C11 `+0.0042`, C12 `+0.0017`; rank table, rank 4, C5 `+0.098`, C8 `+0.0057`, C12 `+0.0017` (check the other rank-3 and rank-4 cells after rerun); HF `+0.028`, `+0.0073`, `+0.0037`.
2. **Volumes:** either delete the volume column, "and volume" in section 4 and section 1, and the clause "and its volume within ... au"; or recompute with the ρ = 0.001 radius located on each ray, including every inside segment, and verify ethane against about 214.6 au.
3. **First crossing:** preferably integrate every inside segment of each ray and regenerate all values. At minimum, recompute the ethane row, print the values as computed, note that the exact methyl charge is zero by symmetry so any residual is integration error, and state the defect in the Numerics bullet.
4. **Section 4 table and text:** print charges to three decimals. Replace "From propane to dodecane ... within 0.18 au." with: "From propane to dodecane the methyl charge and dipole do not change beyond the numerical uncertainty of these integrations, about 0.001 e in the charge." Keep a dipole spread only if recomputed after edit 3. Add "(Bader 1990, section 6.4)" after "Bader and co-workers".
5. **Numerics bullet:** replace its first two sentences with the recomputed grid changes plus: "A single surface crossing per ray misses parts of the carbon basins that a ray leaves and re-enters, about 0.001 e per carbon; ethane's methyl, neutral by symmetry, came out at +0.0011 e. Rotating the ray grid moves methyl charges by up to about 0.001 e and the Coulomb energy of hexane by several per cent." (Take every figure in these sentences from the author's own rerun; adjust if edit 3 removes the first defect.)
6. **Lede:** replace the last sentence with: "In PBE0 the classical Coulomb term exceeds the exchange estimate from heptane on (in Hartree–Fock it already does at hexane, the shortest chain computed with it), at a very small size. Dispersion was not computed and may be as large as either term, so these are not limits on the total interaction."
7. **Section 1:** replace "It is an approximation that improves as the groups separate." with "It is an approximation; the two-electron integral itself was not evaluated for this page." If the author evaluates it, report that instead.
8. **Section 5:** replace the last two sentences with: "Both channels have similar magnitudes in the two methods. Hartree–Fock gives less sharing and a somewhat larger methyl charge and Coulomb term, so at hexane the Coulomb term already exceeds the exchange estimate, the reverse of PBE0."
9. **Section 3:** replace the pentane sentence with: "Pentane (+0.098 kcal/mol) is within the numerical uncertainty of the looser Coulomb cutoff, so that boundary is not resolved sharply."
10. **Section 2:** replace "The molecule as a whole is neutral, with the compensating charge on the chain between them." with: "In Bader's Hartree–Fock analysis (Bader 1990, section 6.4) the compensating charge sits on the neighbouring CH<sub>2</sub> groups, so the two terminal ethyl units are nearly neutral and this term is not a net 1/R interaction between the chain ends." Alternatively, integrate the neighbouring CH<sub>2</sub> in a longer chain and report it.
11. **Limits:** change "The PBE0 values use Kohn–Sham orbitals." to "The PBE0 values apply the single-determinant δ and exchange expressions to Kohn–Sham orbitals; they are not the PBE0 exchange-correlation energy between the groups. The self-consistent fields used density fitting."
12. **References:** change the Bader entry to cite section 6.4 with `[read]`; either point to Blanco et al. from the exchange or Coulomb definition in section 1 or remove it.

Before publication the page also needs its `site.json` entry. Re-review is needed after regeneration, limited to the changed numbers and sentences.

## 8. Re-review of the regenerated page

Same AI reviewer agent; scope limited to the changed numbers and sentences.

- **Page:** sha256 `37f9962ff493e5855f71da8f61dfff9547a6380e27a1fed4006aca9402dde561`
- **Data and scripts** (`build/handoff/ias-control-2026-12-03/alkane/v2/`): `page.py` `472618a5…`, `an.py` `5a010ea8…`, `me2.py` `a3bc27cd…`, `me2_hf.py` `11a530f0…`. `diff me2.py me2_hf.py` shows only the basis (def2-TZVP), the method (density-fitted RHF) and the output tag, so the Hartree–Fock table uses the same integrator.

### 8.1 Checks

- `page.py`, run to a scratch path, reproduces the page byte for byte.
- `an.py` differs from the first version only in `a=0.2`. My own harmonic projection of the new moments reproduces every Coulomb cell in the main table, rank table and Hartree–Fock table at the printed precision. My own loader reproduces R, δ, the exchange estimate, group charges, methyl charges, dipoles and volumes.
- Thresholds, the PBE0 crossover (heptane), the Hartree–Fock reversal at hexane and the odd–even alternation from heptane on agree with the new data.
- 48×96 against 32×64 (C6, C8): δ at most 0.044%, Coulomb 0.0006 kcal/mol, charge 0.00004 e, as printed. The same comparison moves the dipole by 0.0007 au and the volume by 0.14 au, not stated on the page.
- Butane sum rule 5.0×10⁻⁴ and net charge −0.0012 e; hexane group charges as printed. The six hexane groups sum to −0.0021 e (sum rule 5.2×10⁻⁴), which the page does not say.
- `me2.atom` integrates every in-basin segment it detects on a 0.2 bohr radial ladder (coarser beyond 2.6 bohr), and locates ρ = 0.001 on each segment.
- Parses under `xml.etree.ElementTree`; no `!`, backticks or `mathvariant`; colours as before.

### 8.2 Spot checks with rotated grids

`me2.atom`, 32×64, my geometry randomly rotated, new SCF:

| run | methyl charge (e) | dipole (au) | volume (au) | δ | Coulomb, rank 4 |
|---|---|---|---|---|---|
| ethane, page | +0.0006 | 0.2672 | 214.40 | 1.325 | |
| ethane, rotation 1 | +0.0005 | 0.2646 | 214.30 | 1.325 | |
| ethane, rotation 2 | −0.0010 | 0.2627 | 215.06 | 1.327 | |
| hexane, page | −0.0138 | 0.2537 | 214.34 | 1.127×10⁻³ | 0.0229 |
| hexane, rotation 1 | −0.0134 | 0.2546 | 213.80 | 1.127×10⁻³ | 0.0234 |

This table uses the author's integrator, so it measures scatter and is not an independent check. Independent comparison with my all-crossing runs (section 3): C5 Coulomb 0.0975–0.0988 (page 0.097), charge −0.0129 to −0.0141 (page −0.0137); C6 0.0241 (page 0.023), −0.0131 to −0.0138 (page −0.0138); C9 0.0080 (page 0.0080), −0.0134 to −0.0141 (page −0.0142); δ agrees in all three.

Ethane's volume also agrees with my cube-grid 214.56–214.60 au within this scatter. The corrected volumes and the all-segment integration are confirmed. The charge and Coulomb statements are consistent. The dipole is uncertain by a few thousandths of an au and the volume by several tenths of an au or more.

### 8.3 Status of the first review's edits

Edits 1–4 and 6–12 are applied. Edit 5 is only partly done: it asked for the rotation figures to come from the author's own rerun, and the page quotes them from this review. F1, F2, F3, F5, F6 and F8 are resolved, and F7 is now stated in the lede without reviewer numbers. F4 is only partly resolved: the quoted rotation figures lack author data, and dipoles and volumes are printed beyond their accuracy. The Bader `[read]` tag is supported by the local text. The new sentence tying the group energies to Blanco et al. is acceptable for the definitions; the exchange column remains an estimate, as the page says.

### 8.4 Remaining edits (in `v2/page.py`, then regenerate)

No figure from this review is to be typed into the page.

1. After the line defining `dd`, `dv`, `dq`, add:
   `dm=max(abs(b['me'][0][1]-a['me'][0][1]) for a,b in G.values()); dvl=max(abs(b['me'][0][2]-a['me'][0][2]) for a,b in G.values())`
2. `mrows`: change `{P[n]['me'][0][1]:.4f}` to `{P[n]['me'][0][1]:.3f}` and `{P[n]['me'][0][2]:.2f}` to `{P[n]['me'][0][2]:.0f}`.
3. Numerics bullet: replace `the Coulomb energy by at most {dv:.4f} kcal/mol and the methyl charge by less than {max(dq,1e-4):.4f} e. Independent runs with rotated ray grids, recorded in the review, move methyl charges by up to about 0.001 e and the Coulomb energy of hexane by several per cent, so the Coulomb values of the longest chains are uncertain by a sizeable fraction.` with `the Coulomb energy by at most {dv:.4f} kcal/mol, the methyl charge by less than {max(dq,1e-4):.4f} e, its dipole by {dm:.4f} au and its volume by {dvl:.2f} au. Runs with rotated ray grids, examined in the review, change these quantities by as much as or more than this refinement does, so the Coulomb values of the longest chains are uncertain by a sizeable fraction.`
4. Section 4: replace `<p>From propane to dodecane the methyl charge and dipole do not change beyond the numerical uncertainty of these integrations, about 0.001 e in the charge. The volume lies between {min(vol):.2f} and {max(vol):.2f} au.` with `<p>From propane to dodecane the methyl charge and dipole do not change beyond the numerical uncertainty of these integrations under rotation of the ray grid (see the review). The computed volumes differ by at most {max(vol)-min(vol):.2f} au on this one ray grid, less than the {dvl:.2f} au by which refining the grid moves a volume for C<sub>6</sub> and C<sub>8</sub>.`
5. Section 2, last paragraph: replace ` e (Bader 1990, section 6.4, found the same pattern in Hartree–Fock).` with ` e, summing to {n_(f"{sum(grp):+.4f}")} e rather than zero through integration error (Bader 1990, section 6.4, found the same pattern in Hartree–Fock).`

An author who prefers to quote the size of the rotation scatter must instead save rotated ethane and hexane runs in `v2/` and have `page.py` compute the figures from them; those new `.npz` files then need the same loader check as the others.

If edits 1–5 are applied and nothing else changes, re-review is a diff check of `page.py` and the page, plus the two new computed differences (a trial application on a scratch copy of `page.py` ran and gave 0.0007 au and 0.14 au, with a 0.07 au volume spread). The `site.json` entry is still missing.

## 9. Final diff check

Page sha256 `495eaea08fdd6373c8f1caa62f6efc65f0892d60366bbb53c6ad0ea0c33a4327`; `v2/page.py` `f4c3fe86…`. Against `page.py.r2` and `page.r2.html`, the only changes are the five edits of section 8.4. `page.py`, run to a scratch path, reproduces the page byte for byte; the `.npz` files, `an.py` and `me2*.py` match the section 8 hashes. The computed values are 0.0007 au (dipole), 0.14 au and 0.07 au (volume) and −0.0021 e (hexane sum), as expected. The page parses as XML with no `!`, backticks or `mathvariant`. **Verdict: passed.** Registration in `site.json` is a separate step; the items listed under "Not independently recomputed" in section 3 remain so.

## Realignment (2026-12-11)

Realigned to the 1.11.0 message: the calculation supplies the fields; the action gives balance laws for every region and does not choose the regions; the selector determines the atoms (the selector postulate); the atomic properties, closure and L(Ω) among them, are reported as computed.

- **Page:** `site/articles/qa-alkane-methyls.html`, sha256 `522d63492f2b4ad9e52d16420b4ae834ee7ca6133a9e4cf26c7f8cc533b8db9c`. Before realignment, at dev-1.11.0 `56981f8`: `495eaea08fdd6373c8f1caa62f6efc65f0892d60366bbb53c6ad0ea0c33a4327`.
- **Changed:** QTAIM became AIM in the title, the opening question and the footer (the QTAIM C library keeps its name); idealised (twice), neighbouring and neighbour became idealized, neighboring and neighbor. Nothing else.
- **Not changed:** Every claim, number, table, figure and reference.
- **Author checks:** `python3 tools/build_site.py --preview` reports 0 problems; the source parses as XML. Against the base, the numeric tokens, the MathML blocks, and the `<svg>`, `<script>`, `<style>` and `<table>` blocks were compared: numeric tokens, both MathML blocks, the one `<svg>` block and all five tables are identical. No `wall`, exclamation mark, British spelling, rhetorical question other than the opening, or `QTAIM` for the method remains in the prose.
- **Independent review:** quick diff check: fresh Claude Sonnet 5.5 agent, low effort, 2026-12-11, PASS
- **Status:** `review.status` in `site.json` is not changed by this entry.
