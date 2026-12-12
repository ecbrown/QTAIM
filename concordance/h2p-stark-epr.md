# H₂⁺ in a static field: the Stark shift of the atoms' energies and the EPR constants

**Status (2026-12-11).** Parked here for the concordance, to come back to. The calculation was done in the research
code, on branch `work/h2p-spectroscopy` at commit 034bc5b. Its write-up is `tools/research/h2pd/METHODS.md`, section 9.
The records are in `tools/research/h2pd/data/`, with the reduction `REDUCED.txt` and the files `VIB.txt` and
`test_epr.out`. The reviews are in `tools/research/h2pd/reviews/`.
- **Wolfram AI review server:** two reads with gpt-5-mini and a third with gpt-5.4. All say it "holds with
  corrections", and the corrections are applied.
- **Codex:** the review that rebuilds the solver and reruns the tests did not finish; the quota ran out (until
  2026-12-18 22:23).
  - Before that it had built the solver and tools and reproduced `REDUCED.txt` and `VIB.txt` byte for byte. It reran
    eight records and four basin records exactly, and the EPR and quick tests passed.
  - Its notes pointed to errors that are now corrected. One correction was a new computation: the across-axis
    records repeated at a tighter eigensolver tolerance.
  - The full rerun waits for the reset.

This file is not part of a reviewed concordance document. Every number below is copied from METHODS.md section 9 at
034bc5b. That section names the record or the section of `REDUCED.txt` each number comes from, and cites the
literature values.

## 1. The question

Section 8.5 of Bader (1990) defines the energy of an atom in a field by the field-free virial, E(Ω) = −T(Ω) (8.249,
p. 415). It then states that the atoms' energies sum to ⟨Ĥ⟩ (8.250, p. 416), assuming that no external mechanical forces
act on the nuclei. For the hydrogen atom in a uniform field F the sum of −T shifts by +(27/4)F², against the exact
−(9/4)F² (`lchem-to-selector.md`, section 6). The experiment puts the same question to a molecule: H₂⁺ with clamped
nuclei at R = 2 bohr, for the Dirac electron (c = 137.035999084) and for its Pauli limit, with the field along the axis
and across it. The same solver gives the EPR constants of the same state, the g tensor and the proton hyperfine
couplings, so that the state is checked against published constants of high precision.

## 2. The atoms in the field

The atoms are the basins of the gradient of J⁰ = ψ†ψ in the rest frame of the nuclei. With the field along the axis,
the research integrator of libqtaim (dev/integrator at 63d806d) traces the zero-flux surface. The populations sum to 1
within 2.3e-10, the truncation at 10 bohr. With the field across the axis, the plane z = 0 is a zero-flux surface by
mirror symmetry: the normal derivative of J⁰ on it is 4.5e-15 of |∇J⁰|. The atoms are then the two half spaces.

Field along the axis, c = 1/α. Atom A is at z = −1, and the potential energy +Fz pushes the electron toward A. E(Ω)
direct is the partition of section 3, equal to E·N(Ω); −T(Ω) = −2c² ∫_Ω |χ|², with χ the small component.

| F | saddle z | N(A) | N(B) | E(A) direct | E(B) direct | −T(A) | −T(B) | Zeeman share of A |
|---|---|---|---|---|---|---|---|---|
| 0 | 0 | 0.5 | 0.5 | −0.551321 | −0.551321 | −0.301029 | −0.301029 | 0.5 |
| 0.0025 | +0.009154 | 0.509684 | 0.490316 | −0.562007 | −0.540650 | −0.306007 | −0.296049 | 0.511098 |
| 0.01 | +0.036601 | 0.538671 | 0.461329 | −0.594098 | −0.508797 | −0.320897 | −0.281121 | 0.544294 |
| 0.02 | +0.073103 | 0.576927 | 0.423073 | −0.636729 | −0.466928 | −0.340551 | −0.261343 | 0.587964 |

The saddle moves toward the atom that loses charge, by 3.66F. (N(A) − 1/2)/F is 3.874 at F = 0.0025 and 3.846 at
F = 0.02.

## 3. The Stark shift of the sum of −T(Ω)

**The kinetic energy.** For the Dirac electron the sum rule uses T_β = 2c²⟨χ|χ⟩. By the virial theorem of a
Dirac–Coulomb atom, E = ⟨(β − 1)c²⟩ = −T_β, and T_β tends to the nonrelativistic T as c → ∞. The choice of T_β is a
convention justified by these two facts. The kinetic energy that completes the Hamiltonian additively, T_D = E − ⟨V⟩,
differs from T_β at order c⁻²: by 7.4e-6 per atom at c = 1/α.

**The identity.** For two clamped nuclei in a uniform field, the Dirac virial theorem and the Hellmann–Feynman theorem
give

    E = −T_β + 2V_F − Σ_N R_N·∂E/∂R_N,    V_F = F·⟨r⟩ = F dE/dF.

With E(F) − E(0) = −α(R)F²/2, the Stark coefficient of the sum of −T is

    S_B = (3/2)α − (R/2) dα/dR,

against the exact S_E = −α/2. The first term is the field's virial. The second is the virial of the forces that hold
the nuclei, which the proviso of (8.250) excludes. For the hydrogen atom the second term is absent, and
S_B = (3/2)α = 27/4.

Stark coefficients in units of F². S_E comes from the energies and S_B from T_β. The prediction uses dα/dR from a
seven-point scan, R = 1.7 to 2.3, at sixth order.

| system | S_E, exact | S_B | (3/2)α − (R/2)α′ | direct partition |
|---|---|---|---|---|
| H atom, c = ∞ | −2.250000000 | +6.750000005 | 6.75 | −2.25 |
| H atom, Dirac | −2.249875748 | +6.749627243 | 6.749627 | −2.249876 |
| H₂⁺ along the axis, Dirac | −2.538843329 | +0.400463800 | 0.400463624 | −2.538843 |
| H₂⁺ along the axis, Pauli | −2.538824492 | +0.400592076 | 0.400591896 | −2.538824 |
| H₂⁺ across the axis, Dirac | −0.878794340 | +1.502625151 | 1.502625169 | −0.878794 |
| H₂⁺ across the axis, Pauli | −0.878824309 | +1.502688674 | 1.502689116 | −0.878824 |

The across-axis values of S_B come from records repeated at an eigensolver tolerance of 1e-12. At the first tolerance,
1e-9, they were 5.6e-6 off the prediction, because T_β is not variational. The energies did not change.

- **The result.**
  - The shift of the sum of the atoms' −T(Ω) has the wrong sign in both orientations, for the Dirac electron and for
    its Pauli limit.
  - Along the axis it is a small difference of two large terms: +7.616530, the field's virial, and −7.216066, the
    clamping term.
  - The measured S_B agrees with the identity to 2e-7 along the axis. Across it, the agreement is 2e-8 for the Dirac
    electron and 4e-7 for the Pauli limit. The field-free case of the identity, E = −T_β − R dE/dR, holds to 5e-9.
- **Relaxed nuclei.** At the equilibrium distance the clamping term would vanish. The sum of −T would then shift by
  (3/2)α∥F², with α∥ taken at that distance. R = 2 is not the equilibrium: dE_total/dR = +2.9e-4 there, and α∥ is
  smaller at the equilibrium. So +(3/2)α∥(R = 2)F² = +7.6165F² is not the prediction. This case was not computed.
- **The direct partition.**
  - Here E(Ω) = T_D(Ω) + V_ne(Ω) + F⟨z⟩(Ω), with T_D(Ω) the integral of (E − V)J⁰ over Ω.
  - For a one-electron eigenstate this equals E·N(Ω). Its sum is therefore E, and its Stark shift is the exact one by
    construction; that is not a finding.
  - Each atom's energy changes at first order in F, by E(0)(N(Ω) − 1/2). The whole change of atom A's energy at
    F = 0.0025 is −0.010686.
  - The changes of −T(Ω) for the two atoms at that field are −0.004977 and +0.004980, nearly opposite; their sum is
    about +2.5e-6.

## 4. The state against published constants

**Polarizabilities**, atomic units, R = 2:

| | α∥ | α⊥ |
|---|---|---|
| c = ∞, published: Tsogbayar, arXiv:0812.4595, Table 5 | 5.07764898353 | 1.75764861793 |
| c = ∞, second-order perturbation theory in the same discrete space | 5.07764898353348 | 1.75764861793082 |
| c = ∞, finite fields | 5.0776489836 | 1.7576486173 |
| Dirac, finite fields | 5.0776866584 | 1.7575886802 |
| Dirac minus Pauli | +3.7675e-5 | −5.9937e-5 |

Two checks corroborate the relativistic shift:
- **The Breit–Pauli functional** of the nonrelativistic density gives c²Δα∥ = +0.7074040. That is the c → ∞ limit of
  the Dirac values, +0.70741 extrapolated.
- **The vibrational average** of the shift of the scalar polarizability, for (v = 0, L = 0), is −1.5246e-4. Korobov's
  three-body calculation gives −1.52137e-4 (arXiv:physics/0009071, Table I and Eq. 13), a difference of 0.2 percent.
  With the three-body dipole factor 1.000545 the shift is −1.5254e-4, a difference of 0.27 percent. Most of the
  shift, −1.3133e-4, comes from the nuclei responding to the relativistic energy curve.

**The g tensor**, (1 − g/2) × 10⁶ at R = 2:

| | ∥ | ⊥ |
|---|---|---|
| first order, polar-patch mesh of order 14 | 19.770462552 | 21.060940367 |
| finite-field Zeeman splitting | 19.770462491 | 21.060940160 |
| Kullie, Nogueira and Karr, arXiv:2508.04242, Table II | 19.77046253106 | 21.06094035185 |

These give g∥ = 1.99996045907 and g⊥ = 1.99995787812, with g_e = 2. The vibrational average for (v = 0, N = 0) of
Table IV of the same paper differs from it by 1.7e-4 relative; that paper's N is the L used here. The difference may
be due to the adiabatic correction, which the average omits; that is not established. The QED corrections are not in
the solver.

**Hyperfine couplings**, one proton, R = 2, point protons, MHz:

| | A∥ | A⊥ | A_iso | (A∥ − A⊥)/3 |
|---|---|---|---|---|
| Pauli | 1024.5851 | 891.8744 | 936.1113 | 44.2369 |
| Dirac, c = 1/α | 1024.6380 | 891.9248 | 936.1625 | 44.2377 |

Vibrational averages, for L = 1 on the Pauli curve:
- b_F = 922.825 MHz, with the anomalous-moment and recoil factors, against 922.992 MHz (Korobov, Koelemeij, Hilico and
  Karr, arXiv:1510.05206, Tables I and II): −1.8e-4.
- d₁, with the anomalous-moment factor (like for like), is 128.602 MHz, against 128.490 MHz (Haidar et al.,
  arXiv:2207.01535, Table IV, times 15): +0.11 MHz, or +9e-4. With the recoil factor as well, the difference is
  −0.10 MHz, or −8e-4.
- The relativistic increment of b_F is 0.05104 MHz, against the published 0.0513 MHz (the source is cited in METHODS.md
  section 9.4).

**Atomic shares.**
- At F = 0 each atom has exactly half of the population, of the spin density and of the Zeeman energy.
- At F = 0.01 along the axis, atom A has:
  - 0.538671 of the population;
  - the same share of the spin density, to 8 digits;
  - 0.544294 of the Zeeman energy, with B along the axis.
- The text of METHODS.md once gave 0.5441 for the Zeeman share. The basin records give 0.544294 at c = 1/α and
  0.544295 at c = 10⁴, so the table was right, and the text now says 0.5443.

## 5. Where it enters the concordance

- **`lchem-to-selector.md`, section 6:** the molecular case of the hydrogen check. With two clamped nuclei the identity
  gains the clamping term, and the sum fails in both orientations.
- **`bader-1990-ch08.md`, the entry on (8.249)–(8.250) in section 4.7, and section 5.8:** the second equality of
  (8.250) fails on a molecule, for the Dirac electron and its Pauli limit. The clamping term gives the proviso "no
  external mechanical forces act on the nuclei" its exact content.
- **`bader-1990-ch08.md`, section 8, the open item "the response of open-shell and spin–orbit states to a magnetic
  field":** the g tensor of the doublet, computed with the Dirac electron, matches the published value to 1e-9 of the
  shift. Section 8.5's magnetic partition, (8.271)–(8.278), was not applied to it.

## 6. To resume

1. Record the outcome of the Codex review here, and update any number it changed.
2. Settle where in the concordance the result goes (section 5 above). Write the text into the two documents, and have
   the added text reviewed independently.
3. Calculations not yet done:
   - relaxed nuclei, which needs α∥ at the equilibrium distance (R = 2 is not the equilibrium);
   - the rest of the Codex rebuild-and-rerun review, after 2026-12-18 22:23;
   - other internuclear distances: only R = 2 and the one-center limit were tested, and the clamping term has no
     universal sign;
   - a partition test for the EPR constants like the Stark one: the atoms' shares of the g shift and of the hyperfine
     coupling by a section 8.5 route, against the direct shares;
   - the remaining corrections:
     - the QED terms: the NRQED terms of Kullie, Nogueira and Karr, Eqs. 25 and 27–29;
     - the nonadiabatic and recoil terms;
     - the proton structure;
     - the hyperfine coefficients c_e, c_I and d₂.
4. The solver stays in the research code. Only finished, validated and reviewed code comes to the library (AGENTS.md).

## 7. Sources, as cited in METHODS.md section 9

The excerpts are in the research code's review package. They were not reread for this file.

- Tsogbayar, arXiv:0812.4595, Tables 4 and 5.
- Kullie, Nogueira and Karr, arXiv:2508.04242, Tables I, II and IV; Eqs. 25 and 27–29.
- Korobov, arXiv:physics/0009071, Table I and Eq. 13.
- Korobov, Koelemeij, Hilico and Karr, arXiv:1510.05206, Tables I and II.
- Haidar et al., arXiv:2207.01535, Table IV.
- Korobov, Hilico and Karr, arXiv:0811.0516, Table I.
- Nogueira, Korobov and Karr, arXiv:2204.05702, Table IV.
- Szmytkowski and Łukasik, arXiv:1602.00613, Eq. 3.42.
- Shabaev et al., arXiv:physics/9706031, Eq. 2.
- NIST, the CODATA 2022 values of the constants, read 2026-12-11.
