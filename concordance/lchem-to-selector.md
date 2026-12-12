# From ℒ_chem to the selector: the terms the variational derivation of the atom leaves out, put back, and the road to J⁰

One derivation, in the order the maintainer asked for. Section 3 writes ℒ_chem out. Section 4 shows which of its terms
the variational derivation of the atom (Bader, *Atoms in Molecules: A Quantum Theory*, Oxford, 1990, chapter 8) and the
field section of that chapter keep, prescribe or drop. Section 5 puts the terms back and varies the regional action over
an arbitrary region. Section 6 tests the energy partition of the field section on a constant that is known exactly.
Sections 7 and 8 go forward from the balance laws to the selector, the electron number density J⁰, and the limit
c → ∞. Section 9 reports what four primary sources show about the formalism that chapter 8 builds on. Section 10 lists
what stays open.

Status: an internal research document, not a passed site review. Equations were derived by hand and read against the
cited sources. Two exact checks in Wolfram Language 15 are committed beside this document (section 2.4). The review
status is in section 11. The companion document is `concordance/bader-1990-ch08.md` (the walk through chapter 8);
this one does not repeat it and cites it as "the chapter 8 document".

## 1. Summary

### 1.1 The chain, and the status of each link

Each link carries one status: **proved** (a Lean theorem, named, under the hypotheses of its statement), **argued**
(derived by hand, here or in HANDOFF Part 11 or in the consultation on the surface law, and not formalized), or
**open**. Section 2.2 defines the labels.

1. **ℒ_chem** is Dirac electrons minimally coupled to the potentials, the field's own term −F_μνF^μν/16π, and nuclei as
   particles with charge, mass and kinetic terms. The clamped nucleus, and with it the Born–Oppenheimer Lagrangian, are
   limits (section 3). *The forms are read in two textbooks in Lorentz–Heaviside units and converted to Gaussian
   units. The conversion is argued; the identities it uses are checked in exact arithmetic.*
2. **What the derivation leaves out** (section 4). The setting of chapter 8 keeps the electron's phase and kinetic terms
   in the nonrelativistic limit and the Coulomb interaction in eliminated form. It prescribes the potentials. It drops
   the field's own term, Maxwell's equations with the matter current as source, the nuclear kinetic terms and every
   explicit spin term. The field section keeps the external field in the Hamiltonian, the force and the virial, but defines
   the atomic energy by the total virial, which does not give the potential energy of the external field, and it carries no
   flux of the field. *Argued, from the printed equations. The works that section cites are unchecked.*
3. **Put back, the terms give balance laws for every region** (section 5.2): charge; momentum, with the quantum stress
   and the Maxwell stress; energy, with the Poynting flux; the virial. *Proved in Lean for solutions of the coupled
   equations on boxes at rest (hypotheses in section 5.2). For moving and curved regions, argued for Dirac–Maxwell; for the
   nonrelativistic Laplacian representative the moving-region variation is proved (section 5.4).*
4. **The regional action selects no region in the cases examined** (sections 5.3 and 5.4). Its first variation is the flux
   of the boundary current through the lateral boundary. The first-order Dirac density vanishes on shell; the field density
   (E² − B²)/8π does not. A surface is stationary under every displacement only if the complete on-shell density vanishes
   on it: for the field term alone, or where the nuclear terms vanish on the surface, only if E² = B² at each of its points.
   For the symmetric Maxwell stress alone the free-boundary condition has no solution where the field is not null. No
   general impossibility theorem for the full action is claimed. *The Dirac part is proved on boxes. The rest is argued.*
5. **A constant known exactly** (section 6). For hydrogen in a uniform field 𝓔 the atomic energy of the field section
   sums to −1/2 + (27/4)𝓔², and the energy is −1/2 − (9/4)𝓔² through second order. *Derived; checked in exact
   arithmetic.*
6. **The selector** (section 7). A first-order boundary rule that is covariant and built from one scalar field has the
   zero-flux condition of the gradient of that field as its flux condition wherever its scalar multiplier is nonzero, and a
   covariant scalar condition on the normal depends only on the field, the size of its gradient and the angle to the
   gradient (both proved). That only the right angle determines the atom is argued, under the restrictions of section 7.2.
   The current of a stationary state is divergence free, and a divergence-free tame flow has no basin of positive volume,
   so it cannot define atoms (proved). The scalar is the source of Gauss's law in the rest frame of the nuclei,
   J⁰ = ψ†ψ. That choice is the selector postulate: motivated, not derived. The determination theorem fixes the basins up
   to sets of zero volume (proved, under stated hypotheses).
7. **The limit c → ∞** (section 8). For states whose momenta stay bounded as c grows, J⁰ tends to the electron density ρ.
   That the basins tend to Bader's atoms needs more than convergence of the gradients and nondegenerate limiting critical
   points (section 8). *Expected under stronger hypotheses, not shown.*
8. **The sources** (section 9). In Schwinger's *The Theory of Quantized Fields II* the electromagnetic field has its
   own Lagrange term, and the stress tensor of the coupled system is derived from the action principle. Part *III*
   treats the Maxwell field with a prescribed current. Chapter 8 cites the first paper of the series, which is not
   local, and a book that is not local. Neither was checked.

## 2. Conventions, status labels and sources

### 2.1 Units and signature

- Gaussian units, with ħ and c written out unless "atomic units" is stated. Hartree atomic units are ħ = m_e = e = 1,
  c = 1/α (`CONVENTIONS.md`, section 3).
- Signature (+, −, −, −) and x⁰ = ct (register A1). ∂_μ = (c⁻¹∂_t, ∇). The potentials are A^μ = (φ, **A**) and
  A_μ = (φ, −**A**). F_μν = ∂_μA_ν − ∂_νA_μ, **E** = −∇φ − c⁻¹∂_t**A**, **B** = ∇×**A**.
- Dirac matrices: γ⁰ = β, γ^k = βα_k (Lean `Bridge.gammaOf`), {γ^μ, γ^ν} = 2η^{μν}, ψ̄ = ψ†γ⁰.
- The electron has charge q_e = −e. A nucleus of species s has charge Z_s e and mass M_s. The covariant derivative is
  D_μ = ∂_μ + i(q/ħc)A_μ.
- Calligraphic ℒ is a density; upright L is a regional integral of it (`CONVENTIONS.md`).

### 2.2 Status labels

- **proved**: a Lean theorem, named. The statement holds under the hypotheses written in its annotation block
  (`lean/annotations.txt`). Approval of a Lean statement belongs to the maintainer, and this document records none; where `lean/approvals.json`
  records an approval, section 7.4 cites that record.
- **argued**: derived by hand in this document, in HANDOFF Part 11, or in the consultation on the surface law
  (`build/review-packages/fable-rigidity/ANSWER.md`, a record that git ignores; cited as "the consultation"). Not
  formalized. The consultation's own tags are its [proved], [sketched] and [open]; its proofs are on paper or in a
  scratch Lean file outside the repository, so here they count as argued.
- **open**: not settled.
- **[read]**: checked on the page of the source. **[abstract]** and **[record]**: secondhand. **Unchecked**: not read.

### 2.3 Sources and page maps

| Source | Form | Page map |
|---|---|---|
| Bader (1990) | scan, 446 pages; its title page is dated 1994 and its imprint page is absent, so page checks refer to this scan | as in section 2.1 of the chapter 8 document; equations are cited "(8.xxx), p. N" |
| Greiner and Reinhardt, *Field Quantization* (Springer, 1996) | scan, no text layer | printed page = PDF page − 15 |
| Bogoliubov and Shirkov, *Introduction to the Theory of Quantized Fields*, 3rd ed. (Wiley, 1980) | scan, no text layer | printed page = PDF page − 17 |
| Schwinger, *The Theory of Quantized Fields II* | typescript, no date on the pages read | printed page = PDF page − 4 |
| Schwinger, *The Theory of Quantized Fields III* | typescript, no date on the pages read | printed page = PDF page − 2 |

The files are in `/home/ecbrown/src/rfwb/bibliography/` and were read only. For the two books the equations on Greiner and
Reinhardt pp. 42, 117, 118, 147, 148 and 151 and on Bogoliubov and Shirkov pp. 18, 48, 69 and 78 were read on the page image;
the other pages were read on OCR text of the scan, which I checked against the structure of each section. For the two
typescripts the text layer is poor, so every page cited was read on the page image.

### 2.4 Checks committed beside this document

Both scripts are Wolfram Language 15, exact, and print PASS or FAIL for each line. They run through
`build/review-packages/wlai/run_review_guarded.sh`, which seat-guards any script.

- `lchem-to-selector-hydrogen-stark.wls` (section 6): the Dalgarno–Lewis solution of hydrogen in a uniform field through
  second order, the polarizability, the virial relation, and the atomic energy of the field section.
- `lchem-to-selector-identities.wls` (sections 3 and 5): the Dirac matrices and the coupling term, the Lorentz–Heaviside
  field tensor and its symmetric stress, the electrostatic term in local and eliminated form, and the on-shell value of
  the nonrelativistic nuclear density.

## 3. ℒ_chem written out

### 3.1 Fields

- ψ, the electron field: a four-component Dirac spinor. It is treated as a c-number field here and in the Lean
  statements cited. For many electrons the density and current come from a one-particle density matrix with a stated
  positive-energy projector (register C2, E6), which is outside the proofs cited.
- χ_s, the field of nuclear species s: nonrelativistic, charge Z_s e, mass M_s, spin neglected, a finite charge profile
  w_s, fixed and normalized to 1 (register C4, C5); the density of its centers is n_s = |χ_s|². Spin and the nuclear magnetic and quadrupole moments add terms of the same kind (site page
  `lchem`).
- A_μ, the electromagnetic potential, a dynamical field.

### 3.2 The density

    ℒ_chem = ℒ_e + ℒ_n + ℒ_EM

    ℒ_e  = (iħc/2) [ ψ̄ γ^μ D_μ ψ − (D_μψ)‾ γ^μ ψ ] − m c² ψ̄ψ,       D_μ = ∂_μ + i (q_e/ħc) A_μ,   q_e = −e
    ℒ_n  = Σ_s { χ_s† (iħ ∂_t − Z_s e φ̄_s) χ_s − (ħ²/2M_s) | (∇ − i (Z_s e/ħc) Ā_s) χ_s |² }
    ℒ_EM = −(1/16π) F_μν F^μν = (E² − B²)/8π

Here φ̄_s = w_s ∗ φ and Ā_s = w_s ∗ **A** are the potentials averaged over the nuclear charge profile w_s (register C5). The time
derivative of χ_s in ℒ_n is symmetrized as the electron's is: χ_s†iħ∂_tχ_s stands for (iħ/2)(χ_s†∂_tχ_s − ∂_tχ_s†χ_s), which
differs from the one-sided form by the imaginary term (iħ/2)∂_t n_s and makes ℒ_n real. In three-vector form
the electron term is

    ℒ_e = ψ†(iħ∂_t + eφ)ψ − ψ†[ cα·π + β m c² ]ψ,       π = −iħ∇ + (e/c)A,

with the derivative symmetrized. In atomic units this is the electron part of the density written on the site page
`lchem`, whose rest-energy shift (β − 1)c² only moves the zero of energy. The one-sided form ψ̄(iħcγ^μD_μ − mc²)ψ differs
from ℒ_e by the divergence (iħc/2)∂_μ(ψ̄γ^μψ), which vanishes for a solution because the current is conserved. The
two forms have the same field equations and different regional values, so the choice is a representative (section 5.4).
*Argued; the matrix identities behind the three-vector form are checked in `lchem-to-selector-identities.wls`.*

The coupling of the electron to the potential is the term eψ̄γ^μA_μψ = eψ†(φ − α·**A**)ψ inside ℒ_e. The coupling of the
nuclei is inside ℒ_n. There is no separate interaction term and no potential-energy operator: the Coulomb interaction of
electrons and nuclei is carried by ℒ_EM and the coupling (section 3.6).

The project's other forms. The site page `lchem` writes this density in the Coulomb gauge in atomic units, with the nuclei as
above. The research page `research-lagrangian-ga44` records the Faraday bivector square, F²/8π = (E² − B²)/8π + (1/4π)I₄(E·B),
whose scalar part is ℒ_EM and whose pseudoscalar part is a total divergence (HANDOFF Part 11), and a proposed many-body notation
ℒ_chem(x) = ⟨Ψ̃ 𝐋̂(x) Ψ Ω_vac⟩₀ that the library does not implement. The research page `research-lchem-subsystem-horizons` states the
candidate boundary conditions side by side in dyadic and geometric-algebra form (section 7.3 returns to its density Γ_chem).

### 3.3 The field equations

Varying ψ̄, χ_s* and A_ν gives

    Dirac:    (iħcγ^μD_μ − mc²) ψ = 0     ⇔     iħ∂_tψ = [ cα·π + βmc² − eφ ] ψ
    nuclei:   iħ∂_tχ_s = [ (−iħ∇ − (Z_s e/c)Ā_s)²/2M_s + Z_s e φ̄_s ] χ_s
    Maxwell:  ∂_μ F^{μν} = (4π/c) J^ν,      J^ν = −e c ψ̄γ^νψ + Σ_s Z_s e (c w_s∗n_s, w_s∗j_s),

with n_s = |χ_s|² and **j**_s = (ħ/M_s) Im[χ_s†(∇ − i(Z_s e/ħc)Ā_s)χ_s], smeared by the fixed profile w_s: the nuclear sources are
ρ_n = Σ_s Z_s e (w_s∗n_s) and **J**_n = Σ_s Z_s e (w_s∗**j**_s). In the rest frame of the nuclei the
ν = 0 component of the Maxwell equation is Gauss's law,

    ∇·E = 4π ρ_tot,       ρ_tot = −e ψ†ψ + Σ_s Z_s e (w_s∗n_s),

whose electron part is −e J⁰ with J⁰ = ψ̄γ⁰ψ = ψ†ψ. Section 7.3 uses this.

### 3.4 The primary forms [read]

Greiner and Reinhardt use rationalized Lorentz–Heaviside units with c = 1 ("in the Gaussian system additional factors of
4π would appear", p. 142). Bogoliubov and Shirkov also write −¼F² with ħ = c = 1.

| Item | Greiner and Reinhardt (1996) | Bogoliubov and Shirkov (1980) | Here |
|---|---|---|---|
| Dirac Lagrangian | (5.3), p. 117, and the symmetrized (5.28), p. 120: ℒ = ψ̄(iγ^μ∂_μ − m)ψ | (7.27), p. 69: ℒ = (i/2)(ψ̄γ^n∂_nψ − ∂_nψ̄γ^nψ) − mψ̄ψ | ℒ_e |
| Vanishes on shell | p. 118: ℒ = 0 for solutions; "what matters is not the numerical value of the action but rather its response to variations" | p. 69: "reduces to zero if the functions ψ and ψ̄ occurring in it satisfy the field equations" | Lean `Bridge.lagrangian_zero_of_diracAt` |
| Maxwell Lagrangian | (6.27), p. 146: ℒ = −¼F_μνF^{μν} − j_μA^μ; (6.8a), p. 142: F_μνF^{μν} = −2(E² − B²) | (5.13), p. 48: ℒ = −¼H_klH^{kl}, with the tensor H_kl of (5.1), p. 45 | ℒ_EM = −F²/16π |
| Minimal coupling | Exercise 6.2, (1) and (3), p. 151: ℒ = ψ̄(iγ^μ∂_μ − m)ψ − ¼F_μνF^{μν} − eψ̄γ^μψA_μ; D_μ = ∂_μ + ieA_μ | (8.11), p. 78: D_n = ∂_n − ieA_n; (8.15): ℒ_int = eψ̄γ^nψA_n; total Lagrangian (8.16), p. 79 | D_μ with q in place of e |
| Canonical tensor | (2.59), p. 43; Dirac (5.14), p. 119; coupled system, Exercise 6.2, (4) to (5c), p. 151 | (2.9) and (2.10), p. 19; Dirac (7.28), p. 70 | section 3.5 |
| Symmetrized (Belinfante) tensor | Example 2.1, pp. 47 to 49; field, (6.39) and (6.40), p. 147 | not given: p. 20 says that only integral quantities matter; p. 48 gives the tensor and the densities of the Lagrangian (5.12), not of the gauge-invariant (5.13), and leaves the difference aside | section 3.5 |
| Energy density, Poynting vector | (6.41) and (6.42), p. 148 | (5.14), p. 48: T⁰⁰ and T^{0α} of the Lagrangian (5.12), not the customary expressions in E and B; no Poynting vector in the pages read | section 3.5 |

The two books put the charge into the covariant derivative with opposite signs. This document follows Greiner and
Reinhardt, with the charge q of the field quantum in place of e.

Conversion to Gaussian units: multiply the potentials and fields by √(4π) and divide the charges, with the charge densities
and currents, by √(4π). The product qA is unchanged, so the minimal coupling is unchanged, and −¼F² becomes −F²/16π. The identity F_μνF^{μν} = −2(E² − B²) holds in
the Lorentz–Heaviside and in the Gaussian normalizations used here, so ℒ_EM = (E² − B²)/8π. Restoring ħ and c in the Dirac term gives ℒ_e of section 3.2. *Argued;
the identity is checked in `lchem-to-selector-identities.wls`.*

### 3.5 The energy–momentum tensor of the coupled system and the field's stress

Greiner and Reinhardt, Exercise 6.2, p. 151, give the canonical tensor of ℒ = ℒ_Dirac + ℒ_e.m. + ℒ_int as the sum of

    Θ_Dirac^{μν} = ψ̄ iγ^μ ∂^ν ψ − g^{μν} ψ̄(iγ^σ∂_σ − m)ψ                 (5a)
    Θ_e.m.^{μν}  = −F^{μσ} ∂^ν A_σ + g^{μν} ¼ F_στ F^{στ}                  (5b)
    Θ_int^{μν}   = g^{μν} e ψ̄γ^σψ A_σ                                      (5c)

The four-momentum P^ν = ∫d³x Θ^{0ν} is gauge invariant ((7) and (8), p. 151), and ∂_μΘ^{μν} = 0 for the sum ((10),
p. 152). "This also holds for the symmetrized energy-momentum tensor" (p. 152). The first member, (5a), is built from the
electron field alone. The second is built from the potential, and (5c) from both.

The symmetrized tensor is Belinfante's. Example 2.1, p. 47, adds ∂^αχ_αμν to the canonical tensor, with χ antisymmetric in
its first two indices; the totals P^ν are unchanged ((4), p. 47). For the field alone, (6.39), p. 147, adds ∂_σ(F^{μσ}A^ν) and
gives the gauge-invariant, symmetric

    T^{μν} = ¼ g^{μν} F_αβ F^{αβ} + F^{μσ} F_σ{}^ν       (source-free form of (6.40)),

with energy density T⁰⁰ = ½(E² + B²) and momentum density **p** = **E**×**B** ((6.41) and (6.42), p. 148, without the source
terms). The page calls the apparent violation of gauge invariance for a prescribed source "no reason for concern" because
the system is open, and says that "gauge invariance is restored if the source is included in the system" (p. 148). The
symmetrized matter tensor with covariant derivatives is not written in the pages read; the Lean namespace `DiracStress`
states it (`Π^sym` below).

The spatial part of this tensor is minus the Maxwell stress:

    T^{ij} = −[ E_iE_j + B_iB_j − ½δ_ij(E² + B²) ]       (Lorentz–Heaviside, c = 1).

*Derived here, and checked in exact arithmetic together with T⁰⁰, T^{0k}, symmetry and tracelessness
(`lchem-to-selector-identities.wls`).* In Gaussian units, with c restored, the quantities used below are

    u = (E² + B²)/8π,    S = (c/4π) E×B,    g = S/c² = E×B/4πc,
    T_ij = (1/4π) [ E_iE_j + B_iB_j − ½δ_ij(E² + B²) ],

which are Lean's `Maxwell.energy`, `Maxwell.poynting`, `Maxwell.momentum` and `Maxwell.stress`. T_ij is the Maxwell stress,
so that ∂_t g_i − ∂_j T_ij = −(ρ**E** + **J**×**B**/c)_i (`Maxwell.momentum_balance`) and ∂_t u + ∇·**S** = −**J**·**E**
(`Maxwell.poynting_theorem`).

Bogoliubov and Shirkov, p. 20, say that they are interested only in integral dynamic quantities such as P, and that the
local structure of the tensor, "not even unique" in their presentation, matters only in a theory that includes gravity.
On p. 48 they write the energy–momentum tensor and the densities (5.14) of the Lagrangian (5.12), which differs from the
gauge-invariant (5.13) by a gauge-fixing term that drops out, integrated over space-time, when the Lorentz condition holds. They
note that its local quantities do not agree with the usual gauge-invariant expressions, that the differences are divergences
which, with the field equations and the Lorentz condition, contribute nothing to the dynamic characteristics, and that "this
question falls outside the framework of this presentation". Section 9 returns to this.

### 3.6 Limits

**Clamped nuclei.** Let M_s → ∞ with the nuclear fields localized at fixed positions **R**_s. The terms ℒ_n are replaced
by a prescribed source,

    ℒ_ext = −ρ_n φ + (1/c) J_n·A,       ρ_n = Σ_s Z_s e w_s(r − R_s),   J_n = 0 for nuclei at rest.

This is the clamped model (register C6). It is not the term-by-term limit of ℒ_n as M_s → ∞: on shell ℒ_n tends to zero with
1/M_s (section 5.3), and ℒ_ext does not vanish.

**The Coulomb field eliminated.** In the Coulomb gauge ∇·**A** = 0 the scalar potential solves Poisson's equation with the
instantaneous charge density, and "this instantaneous Coulomb potential obviously no longer plays the role of a dynamical
degree of freedom of the theory" (Greiner and Reinhardt, p. 145, eq. (6.26)). The longitudinal part of the field energy
then gives the Coulomb interaction of the charges, ½∫∫ j₀j₀′/(4π|x − x′|) in Lorentz–Heaviside units (7.129a), p. 201.
So, for the c-number charge distribution of one electron field, the term −V̂Ψ*Ψ of chapter 8, (8.100), p. 376, is the field's
own term and the coupling with the longitudinal field eliminated. For many electrons the pair operator Σ_{i<j}e²/|r_i − r_j| of
(8.226), p. 410, needs a stated prescription (the pair density, with the self-interaction removed), which the c-number
elimination does not supply and this document does not state. The local form and the eliminated form of the electrostatic density differ by a divergence. With
∇²φ = −4πρ_c,

    (1/8π)|∇φ|² − ρ_c φ = −½ ρ_c φ + (1/8π) ∇·(φ∇φ),

so their integrals over a region differ by (1/8π)∮φ∇φ·**n** dS. *Derived here; checked in exact arithmetic.* The same
divergence freedom appears for the matter terms (sections 4 and 5.4), and the site's local three-dimensional
interacting-quantum-atoms energy keeps the local form.

**c → ∞, A → 0, φ slaved.** The result, for the c-number description, is ℒ_BO, the clamped-nucleus Lagrangian of the site pages and of `CONVENTIONS.md`
(principle 7, section 2).

## 4. What the derivation leaves out, term by term

The table lists the terms of ℒ_chem. For each it says whether chapter 8 keeps the term, prescribes it (the term enters
as a given function that is not varied), or drops it, in two places. The first column of verdicts is the setting in which
the atom is derived: the quantum action principle (8.77) to (8.98) and Hamilton's principle (8.43) to (8.54) as its model,
the density (8.99) and (8.100), p. 376, its field-dressed form (8.209) to (8.217), pp. 404 to 406, and the Hamiltonian
(8.226), p. 410. The second column is what section 8.5 does with the field in the force, the virial, the energy and the
response, (8.219) to (8.278), pp. 408 to 422.

| Term of ℒ_chem | Setting of the derivation | Field section 8.5 | Put back in |
|---|---|---|---|
| Electron phase term ψ†iħ∂_tψ | kept, as (iħ/2)(Ψ*Ψ̇ − Ψ̇*Ψ), (8.100), p. 376 | kept, (8.210), p. 404 | nothing to restore |
| Electron kinetic term cα·π, first order | replaced by its nonrelativistic limit, the second-order density −(ħ²/2m)Σ∇_iΨ*·∇_iΨ, (8.100); on shell it is the divergence −(ħ²/4m)Σ∇²(Ψ*Ψ), (8.104) and (8.105), p. 378: a representative | kept with π̂ = p̂ + (e/c)**A**, (8.208) and (8.227); the on-shell value (8.214), p. 405 | first-order Dirac density, which vanishes on shell (section 5.3) |
| Rest energy βmc², explicit spin couplings, and their reductions (spin Zeeman, spin–orbit, Darwin, mass–velocity) | dropped: no spin-dependent term in (8.100); Ψ keeps its spin coordinates, which are summed (p. 378) | dropped: none in (8.226), p. 410; the magnetic statement of p. 422 assumes a real zero-order state | the Dirac term (section 3.2) |
| Coupling of the electron current to A_μ | absent (no field) | prescribed: the terms in **A** and φ of (8.209), p. 404; **A** and φ are given functions, not varied | the coupling in ℒ_e, with A_μ dynamical (section 5.1) |
| Electron–electron interaction through the field | kept only as the instantaneous Coulomb potential in V̂, (8.100); transverse exchange (Gaunt, Breit) and retardation dropped | the same: Σ_{i<j}e²/\|r_i − r_j\| in (8.226) | the field term and the coupling (section 3.6) |
| Electron–nucleus interaction | in V̂ | in V̂ with fixed nuclear positions **X**_α, (8.226) | the coupling to the nuclear charge density (section 3.3) |
| Nuclear kinetic and phase terms ℒ_n | dropped: clamped nuclei | dropped. The nuclear repulsion and Σ_α Z_α eφ(**X**_α) stay as constants in (8.226); (8.250), p. 416, assumes "no external mechanical forces act on the nuclei" | ℒ_n (section 3.2) |
| Nuclear charge profile, spin, moments | dropped: point nuclei | dropped: point nuclei, (8.226) | the finite profile w_s of section 3.1 (register entry C5) |
| The field's own term −F²/16π | dropped: (8.100) has no field term; the Coulomb field appears only eliminated, inside V̂ | dropped: the action (8.210) has no field term; the potentials are not varied, but Ψ, Ψ* and the constrained boundary of the subsystem are, (8.218), p. 407 | ℒ_EM (section 5) |
| Maxwell's equations with the matter current as source; the field's momentum, energy, stress and Poynting flux | absent | absent from the force, the virial and the energy, (8.238) to (8.250): the forces are those on the electrons; no Maxwell stress crosses the atomic boundary and no field momentum or energy lies inside the atom | the balance laws of section 5.2 |
| Radiative terms, positive-energy projector | outside ℒ_chem as written (register D3, D4, C2) | the same | not put back; see section 10 |

### 4.1 Reading the table

1. What the derivation keeps is the matter part in its nonrelativistic limit, with the Coulomb field eliminated into a
   potential-energy operator. That is the setting in which the density of (8.100) is a divergence on shell. The
   first-order Dirac density is zero on shell, not a divergence, and the field's own term, which is absent here, is what
   remains on shell with the field dynamical (section 5.3).
2. Section 8.5 treats the external field as prescribed in the force and the virial, where the potentials enter the
   operators: (8.238) to (8.248). It does not give the energy of the external field: (8.249) takes the total virial, which includes the virial of
   the external force, for the potential energy, and (8.250) asserts that the atomic energies add to ⟨Ĥ⟩. Section 6 shows that the second fails on hydrogen.
3. The flux that section 8.5 keeps is the flux of the matter current: the current **J** and ρ**A** in (8.230), the stress σ and
   the terms in **A****J** + **J****A** and ρ**AA** in (8.239). These hold for every region, and the chapter 8 document
   (section 5.9) records the point that this flux is a balance law and does not select the boundary. The flux the section
   lacks is the field's own: the Maxwell stress and the Poynting flux through the atomic boundary.
4. The only stress tensor in the chapter is that of the Schrödinger field, (8.176), p. 396 (PDF 410). The text introduces it
   by saying that one may define "an energy-momentum tensor whose components summarize the principal properties of the
   field" and cites Morse and Feshbach (1953) and Landau and Lifshitz (1975). A text search of chapter 8 for Maxwell,
   Poynting and field energy finds nothing.

### 4.2 The works that section 8.5 cites

Section 8.5.4 states "The reader is referred to recent work (Laidig and Bader 1990; Keith and Bader 1993;
Bader and Keith 1993) for the application of these ideas" (p. 422, PDF 436). The references are J. Chem. Phys. 93, 7213
(1990), 99, 3669 (1993) and 99, 3683 (1993). None is local. The site page on H₂⁺ in a field (`h2p-ab`) records the second
from a bibliographic record as a mapping of induced current topologies, and the third from an abstract as a partition of
atomic magnetic susceptibilities into basin circulation and a position-weighted flux of current through the interatomic
surface. **Whether those papers carry the same partial inclusion, whether they use the energy partition (8.249), and
whether they include the field's own stress or Poynting flux are unchecked.** The maintainer's reading, that the field
section puts the omitted terms in only in part, is checked here against the book's own text and no further.

## 5. Putting the terms back, and varying over an arbitrary region

### 5.1 The field equations

- **Dirac equation.** The Euler–Lagrange equations of ℒ_e are the Dirac equation and its adjoint
  (Greiner and Reinhardt, Exercise 6.2, (2a) and (2b), p. 151). Proved for the Dirac part: `Bridge.diracOp_of_diracAt` (the
  atomic-unit Dirac equation at a point gives the covariant equation with charge −1), and for the variational
  structure `Action.linearised_eq`, `Action.linearised_eq_divergence`, `Action.eq_zero_of_test_pairing` and
  `Action.diracAction_derivative_test` (on a box, the linearized Lagrangian is the two equations contracted with the
  variation plus the divergence of the boundary current; for a compactly supported test variation the boundary
  current drops out). The fixed-box statements that the action is exactly quadratic along an affine trial variation are in
  `DiracActionVariations.lean` (`Action.diracActionPath_expansion` and the following).
- **Maxwell's equations.** ∂_μF^{μν} = (4π/c)J^ν follows from varying A_ν (Greiner and Reinhardt, (2c), p. 151).
  *Argued.* In Lean the equations enter as hypotheses (`Maxwell.MaxwellAt`, Gaussian units), not as consequences of an
  action; the statements of `DiracStress` say so in their "not" lines. The matter side of the equation for the time
  component is proved (section 7.2, part 5): `SurfaceLaw.hasDerivAt_diracAction_timeComponent`.
- **Nuclei.** The Pauli–Schrödinger equation of section 3.3. Argued.
- **Current conservation.** For a Dirac solution the electron current is conserved, and Maxwell's equations imply
  conservation of the total source. Proved: `Maxwell.electron_source_continuity` (ρ = −ψ†ψ, J = −cψ†αψ), `Maxwell.source_continuity`,
  `DiracStress.external_source_continuity` (external data that violate continuity admit no solution of this regularity).

### 5.2 Balance laws hold for every region

The source of the local laws is Noether's theorem, and the step that makes them laws of every region is stated in both
textbooks. Greiner and Reinhardt, p. 42: "Since the range of integration Ω can be chosen arbitrarily, the integrand of
(2.48) itself has to vanish if the action integral is to be invariant" (the result is the continuity equation (2.52) for
the Noether current (2.53), p. 43). Bogoliubov and Shirkov, p. 18: "Since the region of integration is arbitrary, we obtain
the continuity equation" (2.7). Integrating a local law over a region and using the divergence theorem gives its region form;
the global integrals are conserved only when the surface terms at infinity vanish (Bogoliubov and Shirkov, p. 18, "if the
field is practically zero on the boundaries of the spatial volume").

The laws, with their Lean statements. Hypotheses of the Lean statements: one c-number Dirac field and the classical Maxwell
field with prescribed external charge and current; fields as smooth as each statement says; boxes at rest; no projector
(a departure from the default, register C2); no existence theorem; no atom. Boxes are regions, and this is the strongest
region form proved for the coupled equations.

| Law | Local form | Proved in Lean | Other regions |
|---|---|---|---|
| Charge | ∂_t n + ∇·**j** = 0, n = ψ†ψ, **j** = cψ†**α**ψ | `Maxwell.electron_source_continuity`, `Maxwell.source_continuity`; the content of a uniformly translating box changes at the flux of v n − **j**: `Open.dirac_charge_balance_translating_box` | argued: the transport theorem for smooth moving images of boxes is proved (`OpenAtom.total_derivative_at_time`; integrals on the box with the signed Jacobian as weight, section 5.4); its composition with the Dirac–Maxwell local laws is not written in Lean |
| Momentum, matter | ∂_t g_m,i + ∂_j Π_ij = f_i, f the force density of the potentials on the electron field | `DiracStress.matter_force_box`, `matter_static_traction`, `matter_force_box_symmetric`; the canonical and symmetrized momenta differ by half the face flux of the spin density: `DiracStress.box_momentum_difference` | argued |
| Momentum, field | ∂_t g_i − ∂_j T_ij = −f_i, f the force density on all sources | `Maxwell.momentum_balance`, `Maxwell.force_balance_box`, `Maxwell.static_force_box` | argued |
| Momentum, matter and field | ∂_t(g_m + g)_i + ∂_j(Π^sym − T)_ij = −f^ext_i | `DiracStress.total_momentum_symmetric`, `total_force_box`, `total_force_box_static_charge` (a prescribed static nuclear charge) | argued |
| Energy | ∂_t(u_m + u) + ∇·(**S**_m + **S**) = −**J**_ext·**E** | `DiracStress.total_energy_canonical`, `total_energy_symmetric`, `matter_energy_box`; `Maxwell.poynting_theorem`, `Maxwell.poynting_box` | argued |
| Virial | d/dt of ∫**x**·(total momentum) = ∫[−**x**·f^ext + u_m − m c²ψ†βψ + u] − ∮x_i(Π^sym − T)_ij n_j | `DiracStress.matter_virial_box`, `total_virial_box` | argued |
| Angular momentum | moment of the momentum law, with the orbital and spin fluxes | `DiracStress.matter_torque_box_canonical`, `matter_torque_box_symmetric`, `total_torque_box` | argued |

Here Π^sym is the symmetrized matter stress, T the Maxwell stress, and f^ext the Lorentz force density of the external
(clamped nuclear) charge. With free external sources the coupled equations restrict nothing
(`DiracStress.coupled_with_free_sources`, which is an existence statement and no balance law). In words, for a box at rest the momentum of matter and field together changes at minus the force
on the external charges minus the flux of Π^sym − T through the faces.

**Moving boundaries.** For a region Ω(t) whose boundary has normal velocity v_n each region form gains the convective flux of
the density, for example

    dN_Ω/dt = −∮ ( j·n − n v_n ) dS,
    dP_i(Ω)/dt = −∫_Ω f^ext_i dV − ∮ [ (Π^sym − T)_ij n_j − (g_m + g)_i v_n ] dS.

*Argued: the local laws are proved, and the transport theorem is proved for smooth images of boxes. The composition for
momentum and energy is not in Lean.*

**The traction on an interatomic surface.** The force that matter and field on one side of a surface exert on the other is
the flux of Π^sym − T through the surface. It has two parts: the quantum stress of the electron field and the Maxwell stress.
Bader's (8.175) and (8.241) carry the electrostatic force in the volume force density of (8.181) and (8.182) and keep only
the quantum stress on the surface. Both write the same momentum balance. Which part is a surface flux and which a volume
force is the choice of stress (the stress plug-in, register E5); the Lean statements above name the symmetrized tensor,
and `DiracStress.box_momentum_difference` shows that the canonical tensor assigns a different amount to a region, by a
surface term.

**What the field section carries and what it lacks.** The matter-momentum law with the potentials prescribed is the force
law (8.238) to (8.241). The laws that need the Maxwell stress and the Poynting flux, the third to the sixth row, are the
part the section lacks. With the field dynamical they carry the field's momentum and energy inside the atom and the field's
flux through its boundary.

### 5.3 The regional action under variations

For a region 𝒲 = Ω(t) × [t₁, t₂] the regional action is S[𝒲] = ∫_{t₁}^{t₂}dt ∫_{Ω(t)} ℒ_chem d³x, that is c⁻¹∫_𝒲 ℒ_chem d⁴x with x⁰ = ct. Three variations matter. The statuses in the
table are those of this document; the text follows.

| Variation | Result | Status |
|---|---|---|
| The fields, at a fixed region | end-point generators plus the flux of a boundary current through the lateral boundary. Dirac part: (iħc/2)(ψ̄γ^μη − η̄γ^μψ)n_μ. Field part: −(1/4π)F^{μν}δA_ν n_μ | Dirac part proved on boxes: `Action.regional_action_identity_box`. Field part argued |
| The region, at fixed fields on shell | ∮ ℒ_shell δn dS, the shape derivative. Matter: 0 for the first-order Dirac density. Field: (E² − B²)/8π | Dirac part proved: `Bridge.lagrangian_zero_of_diracAt`, `Action.regional_action_derivative_of_vanishing`. The rest argued |
| The region and the fields together | the natural boundary condition T^μ_ν n_μ = 0 | argued |

**Fields varied at a fixed region.** For ψ a solution and η a variation, the derivative of the regional Dirac action along
ψ + εη over a family of regions that is continuous in measure and has a box at ε = 0 is the flux of the boundary current
(iħc/2)(ψ̄γ^μη − η̄γ^μψ) through the faces: `Action.regional_action_identity_box`. For η = −iχ with χ = Gψ for a generator G (the phase
generator is G = 1), the boundary current is ½(ψ̄γ^μχ + χ̄γ^μψ) (`Action.boundaryCurrent_generator`, for any χ); that for a symmetry
generator the identity is the balance law of section 5.2 is argued, not proved. The nonrelativistic Laplacian representative has the same structure over moving and deforming regions
(section 5.4: `OpenAtom.hasDerivAt_actionK_on_solution`). Schwinger's principle has the same form: the action is stationary "with respect to variations of the dynamical
variables in the interior of the region defined by σ₁ and σ₂", and the surface terms give the generators there (Schwinger II,
p. 7). The field part of the boundary current is the flux of F^{μν}δA_ν. *Argued.*

**The region varied at fixed fields.** The first variation of ∫_𝒲 ℒ under a normal displacement δn of the lateral boundary,
with the fields held at their solution, is the integral over the boundary of the on-shell density times the displacement:

    δS = ∫ dt ∮ ℒ_shell δn dS.

*Argued for general smooth surfaces. For a star-shaped region the formula is the consultation's Proposition 8.1 (section 8),
proved on paper there and counted as argued here (section 2.2).* On shell:

- The first-order Dirac density is zero at every point where the Dirac equation holds, in the symmetrized and the
  one-sided forms: `Bridge.lagrangian_zero_of_diracAt` (for any measure), and Greiner and Reinhardt, p. 118, and Bogoliubov
  and Shirkov, p. 69, state it. The derivative of the regional action along ψ + εη contains no term from the motion of the
  region: `Action.regional_action_derivative_of_vanishing`. **Proved.** The matter action is stationary under every
  deformation of every region, so it selects none.
- The field density is ℒ_EM = (E² − B²)/8π, gauge invariant and a bulk density.
- The nuclear density. For dynamical nonrelativistic nuclei ℒ_n on shell is −(ħ²/4M_s)∇²n_s in the gradient form of the kinetic
  term, because Re[χ*D²χ] + |Dχ|² = ½∇²|χ|² for a real potential (checked in exact arithmetic; ℒ_n is real with the symmetrized time derivative of section 3.2); it is the same divergence as
  Bader's electron density (chapter 8 document, fact T1), and it vanishes for the Laplacian form. For nonrelativistic
  electrons with the same gradient form, the sum over all species is the flux of the mass-weighted density Γ_MC of the site
  page `lchem`; for the Dirac electron the electron term is zero. For clamped nuclei the nuclear part is
  −ρ_nφ + **J**_n·**A**/c, supported on the nuclear charge distributions, and it is zero on a surface that misses their support. *Argued.*

The shape derivative of the complete on-shell density is the surface integral of that density times the displacement; the Dirac
part is zero, and the field term is (E² − B²)/8π. The nuclear terms, where they do not vanish on the surface, add to it. The field
term alone is nonzero for every
displacement of one sign that is supported where E² > B². A displacement that changes sign can leave it unchanged. Stationarity
needs the derivative to vanish for every displacement, and that requires E² = B² at every point of the surface where the
nuclear terms vanish (for a star-shaped surface, the consultation's Corollary of Proposition 8.1). So no such surface on which
E² > B² at some point is stationary. In a molecule without a strong magnetic field the set where E² = B² is expected to be
small, and no closed surface about a nucleus is expected to lie in it; this is not computed here. *Argued; not a Lean theorem.*

**The region and the fields varied together.** If the surface is an unknown, varied with the fields, the natural boundary
condition is the vanishing of the normal energy–momentum flux, T^μ_ν n_μ = 0. The tensor is the one whose Noether form appears
in the coordinate variation of the action (Greiner and Reinhardt, (2.48) to (2.53), pp. 42 and 43; Schwinger II, (20) to (22),
pp. 14 and 15). Two statements from the consultation, section 8, argued and not proved here:

- For the Maxwell field alone the stress tensor is invertible wherever the field is not null (Proposition 8.2: the
  eigenvalues of the stress are −u, −w and +w, with w² = [(E² − B²)² + 4(E·B)²]/(8π)², so the determinant is u w²). Hence
  the traction-free condition T·**n** = 0 has only the solution **n** = 0 there. It is impossible, not merely overdetermined.
- For the total Dirac–Maxwell stress only a necessary condition is shown: if τ**n** = 0 on a surface then det τ = 0 on it
  (Proposition 8.3). No pointwise obstruction is known, and "in general no closed surface satisfies it" is a genericity claim
  that is not proved. The consultation also notes that the natural boundary condition of the first-order Dirac action under
  free variation of ψ on the surface is ψ̄γ·**n** = 0, which forces ψ = 0 there (unreviewed).

Both statements concern the symmetric stress. The condition that follows from the coordinate variation involves the canonical
tensor, whose normal flux differs from that of the symmetric tensor by a Belinfante term, and independent variations of the fields
and of the shape on the boundary give conditions on the field momenta and on ℒ itself. That the free-boundary conditions of the
full action imply the symmetric condition is not shown: it depends on the admissible boundary variations, which would have to be
specified. The obstruction is therefore argued only for the symmetric stress.

### 5.4 What the action does and does not do

The action supplies the field equations, the generators, and through Noether's theorem the balance laws of section 5.2, for
every region (for the nonrelativistic Laplacian representative the moving-region form is proved:
`OpenAtom.hasDerivAt_actionK_on_solution`, the fifth result below). In the cases examined it supplies no condition on the region;
five results fix this in Lean for the matter representatives, and the argued shape derivative of section 5.3 adds the full action:

- On a fixed region of finite positive volume a constant added to the Lagrangian density sets the regional value to any given
  number. In positive dimension the constant is a divergence, and it changes no field variation on the fixed region. Variations
  that move the region change by the constant times the change of volume. `Determination.exists_const_regional_value`,
  with `Determination.hasDerivAt_add_const_iff`. The regional value is a property of the representative.
- A density that vanishes on a set gives regional value zero for every region inside it: `Determination.regional_value_zero_of_vanishing`.
  The first-order Dirac density vanishes (`Bridge.lagrangian_zero_of_diracAt`), so every region has the regional value zero.
- On a periodic line model, zero net flux holds for regions that contain no peak and zero flux at both ends holds for a region with a
  peak on its boundary: `Determination.netFlux_zero_not_unique`, `Determination.pointwise_flux_zero_boundary_peak`.
- For the stationary functional G(Ω) = ∫_Ω[½|∇ψ|² + (V − E)|ψ|²] of the gradient representative of the Schrödinger density (G is
  minus the stationary regional Lagrangian, and is not the kinetic energy density) the first variation over any family of
  regions is the current flux plus a quarter of the variation of the net flux, and the zero-flux requirement enters only through a
  constraint on the family: `OpenAtom.variation_eq_current_add_net_flux`, `OpenAtom.variation_is_current_iff` (chapter 8
  document, sections 5.2 and 5.3). For the time-dependent action the surface term has minus a quarter:
  `OpenAtom.surfTerm_eq_current_net_flux`.
- For the Laplacian representative of the Schrödinger density the time-dependent first variation is proved over any moving
  and deforming image of a box. On a solution it is the change of the content of the generator between the two times, minus the
  time integral of the flux of the generator current, minus the generator carried by the moving boundary. No term in the net
  flux of ∇ρ appears and no condition is placed on the family of regions, so the action gives the balance of the regional
  generator for every region and selects none. `OpenAtom.hasDerivAt_actionK_on_solution`, with `OpenAtom.lagK_eq_residuals`
  (ℒ_K = ½(uR_u + vR_v), zero where the Schrödinger equation holds) and `OpenAtom.actionK_displacement_stationary` (a
  displacement of the region alone has derivative zero). One particle, no vector potential. *Not shown:* the converse, many
  electrons, a vector potential, and basins that move with the state (module `OpenAtomLaplacian`). The integrals are written on
  the box with the signed Jacobian as weight; they equal integrals over the image set when the map is injective with a
  nonnegative Jacobian.

Schwinger's own formalism says that a divergence in the Lagrange function changes only the generators on the end surfaces:
"any part of δℒ(x), possessing the form of a divergence, contributes only to the generation of unitary transformations on σ₁
and σ₂" (Schwinger II, p. 6). That is a statement about the whole space between the two surfaces. When the principle is
applied to a region that has a lateral boundary, as chapter 8 does, the same divergence changes the regional value and the
boundary terms. Greiner and Reinhardt make the corresponding remark for the Dirac density (Exercise 5.1, p. 121: the two
forms of the density differ by a four-divergence and "only leads to a surface term in the action integral").

## 6. Hydrogen in a uniform field: the energy partition of section 8.5 fails on an exact constant

The test uses one atom, so that the partition is the whole space and every regional integral is an integral over ℝ³. All
surface terms at infinity vanish, and there is no magnetic field.

### 6.1 The setting

In atomic units Ĥ = p̂²/2 − 1/r + 𝓔z, with the nucleus at the origin. The Coulomb term is homogeneous of degree −1. The
potential energy of the field, V_F = 𝓔z, is homogeneous of degree +1. The state is the ground state of the perturbation
series in 𝓔. The series is asymptotic and the state is a resonance beyond all orders in 𝓔; the statements below are order
by order, through 𝓔².

### 6.2 The virial relation

For a stationary state ⟨[Ĥ, r̂·p̂]⟩ = 0. With [Ĥ, r̂·p̂] = −2iT̂ + i r̂·∇V̂ (atomic units) this gives 2⟨T⟩ = ⟨r·∇V⟩, and for
V = −1/r + 𝓔z

    2T = ⟨1/r⟩ + 𝓔⟨z⟩.

The two terms are the virials of the Coulomb force and of the force of the field: r·**F**_C = −1/r gives 𝒱_C = −⟨1/r⟩, equal
to the Coulomb potential energy V_C, and r·**F**_F = −𝓔z gives 𝒱_F = −𝓔⟨z⟩. The virial of the field force is minus its
potential energy, V_F = +𝓔⟨z⟩.

### 6.3 The polarizability and the energy through second order

Write ψ₀ = e^{−r}/√π, E₀ = −1/2, and ψ = ψ₀ + 𝓔ψ₁ + 𝓔²ψ₂ + …. The Dalgarno–Lewis form ψ_n = F_n ψ₀ turns the
perturbation equations into (H₀ − E₀)(Fψ₀) = ψ₀(−½∇²F + ∂_rF):

    −½∇²F₁ + ∂_rF₁ = −z                 (E₁ = ⟨z⟩₀ = 0)
    −½∇²F₂ + ∂_rF₂ = −zF₁ + E₂.

The first has the solution F₁ = −z(1 + r/2): a polynomial ansatz of degree four in r, with l = 0, 1 and 2 parts, fixes it up
to the normalization constant, which is set to zero. Then

    E₂ = ⟨ψ₀|z|ψ₁⟩ = −⟨z²(1 + r/2)⟩ = −(1 + 5/4) = −9/4,

with ⟨z²⟩ = ⟨r²⟩/3 = 1 and ⟨r z²⟩ = ⟨r³⟩/3 = 5/2 for the 1s state (⟨rⁿ⟩ = (n + 2)!/2^{n+1}). The induced displacement of the electron is
⟨z⟩ = 2𝓔⟨ψ₀|z|ψ₁⟩ = −(9/2)𝓔 (the dipole is p_z = −⟨z⟩), so with ⟨z⟩ = −α𝓔

    α = 9/2,        E = −1/2 − (α/2)𝓔² = −1/2 − (9/4)𝓔².

The two routes agree, as they must by the Hellmann–Feynman theorem, ⟨z⟩ = dE/d𝓔. The second-order function is
F₂ = r²[21 + 45u² + 6r²u² + r(2 + 30u²)]/48 with u = cos θ, fixed by the same kind of ansatz (degree six, constant term set
to zero); the solvability of the second-order equation is what gives E₂ = −9/4.

**The source.** No local text I could search states the value 9/2: Bader (1990) chapter 8, Helgaker, Jørgensen and Olsen
(2000), Dyall and Faegri (2007) and Matta and Boyd (2007) were searched on their text layers; Greiner and Reinhardt and
Bogoliubov and Shirkov have no text layer and were not searched for it. The value is textbook-standard; I give the derivation and claim no
citation tag.

### 6.4 The kinetic energy and the partition

From the virial relation and the energy, ⟨Ĥ⟩ = T − ⟨1/r⟩ + 𝓔⟨z⟩ = −T + 2𝓔⟨z⟩, so

    T = −⟨Ĥ⟩ + 2𝓔⟨z⟩ = 1/2 + (9/4)𝓔² − 9𝓔² = 1/2 − (27/4)𝓔².

The field section defines the energy of an atom as E(Ω) = T(Ω) + 𝒱(Ω) = −T(Ω), (8.249), p. 415, where 𝒱 is the total virial, here
𝒱_C + 𝒱_F, and asserts that the atomic energies add to ⟨Ĥ⟩, (8.250), p. 416, if no external mechanical forces act on the
nuclei. For this atom

    Σ_Ω E(Ω) = −T = −1/2 + (27/4)𝓔²,        exact: ⟨Ĥ⟩ = −1/2 − (9/4)𝓔².

The Stark term of the partition is +27/4 where the exact term is −9/4: the wrong sign and three times the size. The
proviso of (8.250) holds: the atom is neutral, and the net force on the proton vanishes.

### 6.5 Why

The virial replaces the potential energy of the field by its virial. For a potential of degree +1 they differ in sign. The
difference is

    ⟨Ĥ⟩ − (−T) = 2𝓔⟨z⟩ = −9𝓔²,

twice the external potential energy 𝓔⟨z⟩ = −(9/2)𝓔². Partitioning the actual potential energy gives T(Ω) + V_C(Ω) + V_F(Ω),
which sums to ⟨Ĥ⟩ by additivity. In ℒ_chem the interaction energy V_F of the electron with the applied field is the coupling
term of the energy balance, and the field's own energy would enter as well if the sources of the field were part of the
system (section 5.2). Here the field is applied from outside, so only V_F enters.

*Derived in exact arithmetic and checked line by line in `lchem-to-selector-hydrogen-stark.wls`, which solves the polynomial
ansatz for F₁ and F₂ by matching coefficients, verifies both equations in Cartesian coordinates at exact rational points (a spot check; the coefficient matching gives the
identities in general), divides expectation values by the norm of the perturbed state, and prints PASS for the
energy and the polarizability, the virial relation, T, the partition and its ratio −3 to the exact Stark term, and the
difference −9𝓔².* The statement is about hydrogen. It applies to (8.249) and (8.250) as printed and shows that they cannot
hold for an arbitrary degree of the external potential. The molecular case, H₂⁺ with the Dirac solver, is parked in
`concordance/h2p-stark-epr.md`, not reviewed; this document gives no numbers for it.

## 7. Forward to the selector

### 7.1 The gap

Section 5 gives the field equations and the balance laws for every region and no condition on the region. The proved
obstructions are in section 5.4. The atom needs more than the action: it needs a rule that fixes the regions, and for the cases
examined the rule must come from outside the action (a general impossibility theorem for the full action is not claimed). The structure approved for this is the layered design of `lean/POSTULATES.md`, section S:
layer 0 is a statement about an arbitrary region, with every surface term kept (section 5); layer 1 is a selector, a flow
built from the state whose basins are the atoms; layer 2 is an instance of a selector.

### 7.2 The surface law

The maintainer asked for a law saying what a boundary condition must be. The target statement: suppose an atomic boundary
condition is (a) local and first order, depending at each boundary point only on a scalar density f, its gradient and the
surface normal there, (b) covariant under rotations and reflections, and (c) determining, so that for every admissible
state the regions it bounds are fixed up to a set of zero volume. Then the condition is ∇f·**n** = 0. The target is
approved; its exact Lean wording goes to the maintainer before it is recorded. The parts, in order (HANDOFF Part 11, "The
surface law: statement and plan"):

| Part | Content | Status |
|---|---|---|
| 1. Covariance | a rule V(f, ∇f) covariant under every rotation and reflection is at each point a multiple of ∇f, with a factor that depends only on f and \|∇f\|, and a flux condition along it is the zero-flux condition of the gradient | proved: `SurfaceLaw.covariant_parallel`, `covariant_factor_radial`, `flux_iff_of_parallel` (a real inner product space; the points where the factor vanishes are not covered) |
| 2. Angle reduction | a covariant scalar condition on a unit normal depends only on f, \|∇f\| and the unoriented angle between **n** and ∇f, because two reflections carry any pair to any pair with the same lengths and inner product | proved: `SurfaceLaw.CovariantCondition.exists_factor_angle`, with `SurfaceLaw.exists_isometry_of_gram_eq`, `CovariantCondition.eq_of_gram_eq`, `CovariantCondition.exists_factor`, `covariantCondition_of_factor` (a real inner product space of any dimension; reflections are used, and with rotations alone the angle would be oriented and the statements fail in dimensions 1 and 2) |
| 3. Rigidity | for a condition that does not distinguish the two sides of a surface, with an angle continuous in f and \|∇f\|, every angle other than the right angle fails to determine the atom; "determining" has to be read as a uniqueness clause; the right angle determines on tame fields, by the determination theorem plus a bridge lemma (pointwise zero flux implies invariance) that the repository does not yet have | argued (HANDOFF Part 11, "Rigidity (part 3) answered", and the consultation, sections 0, 3 to 7); in Lean the two counterexamples, the bridge lemma and the combined statement are next |
| 4. Conserved currents | a divergence-free flow preserves volume and has no basin of positive volume; the current of a stationary Dirac state cannot define atoms | proved: `SurfaceLaw.volume_basin_eq_zero`, `volume_selector_basin_eq_zero`, `not_partition_of_divg_eq_zero`, `divg_current_eq_zero_of_stationary`, `not_partition_of_stationary_current` (tame fields, which exclude point nuclei and unbounded currents; positive dimension); and, in differential form, `jac_flow_eq_one` (module `SurfaceLawJacobian`: a divergence-free flow map that starts at the identity has Jacobian determinant one; the family of maps is a hypothesis) |
| 5. The Maxwell source | the field equation for the scalar potential has −J⁰ as the electron source; the principle names f = J⁰ | the matter side is proved: `SurfaceLaw.hasDerivAt_diracAction_timeComponent` (in a frame whose time index carries γ⁰, the variation of the first-order Dirac action with respect to the time component of the potential has the source −qψ†ψ), with `SurfaceLaw.diracCurrent_time_eq`; no action for the electromagnetic field is formalized, so Gauss's law is not derived; the choice of f is a postulate (section 7.3) |
| 6. The full action | a surface is stationary under every displacement only if E² = B² at each of its points; the free boundary | argued (section 5.3) |

Parts 1 and 2 explain the *form* of the zero-flux condition. They do not choose the field. The consultation, and now
HANDOFF Part 11, record two cautions about the statement itself: read literally ("the regions it bounds are fixed") clause (c) is false even for the right angle,
and on a compact C¹ surface that avoids the critical points of f no angle in (0, π/2], the right angle included, can hold at
every point. Zero-flux atoms need critical points, edges or unbounded boundaries; the bond critical points on an
interatomic surface are the first of these. The rigidity result of part 3 is stated for two-sided conditions with one continuously
varying angle, for a class of fields that contains the positive Gaussians, and for regions that contain the peak, have no other peak
in their closure and have a boundary of class C¹ off a set of zero area; its converse, that the right angle determines the atom,
rests on the coverage of the determination theorem. The unrestricted classification of local covariant conditions stays open.

### 7.3 Which scalar: the Maxwell source

In the rest frame of the nuclei Gauss's law, section 3.3, has the source ρ_tot = −e J⁰ + Σ_s Z_s e n_s, and the electron part is
the time component of the conserved number current ψ̄γ^μψ (`Maxwell.electron_source_continuity`). **The selector postulate
(register E9) takes that scalar as the one whose gradient flow defines the atoms**: the atoms of a Dirac–Maxwell system are
the ascent basins of the positive electron number density J⁰ = ψ†ψ on a named nuclear-rest-frame slice, labeled by its
maxima, nuclear or not. **This is a postulate. It is motivated by the role of J⁰ in the Maxwell source and is not derived
from the action or from the surface law.** In Lean the matter side of the motivation is proved: in a frame whose time index
carries γ⁰, ψ̄γ⁰ψ = ψ†ψ (`SurfaceLaw.diracCurrent_time_eq`), and the variation of the first-order Dirac action with respect
to the time component of the potential has the source −qψ†ψ (`SurfaceLaw.hasDerivAt_diracAction_timeComponent`). The action of
the electromagnetic field is not formalized, so Gauss's law is taken as stated (register D1, E6). What motivates the choice:

1. Of the candidate scalars, J⁰ is the one that is a source: it is the electron part of the charge density in Gauss's law.
   The scalar density ψ̄ψ is not a source; it changes sign, and in some states it makes a nucleus a minimum. The modulus of
   the current vanishes on null rings and sources nothing. The Gordon surface P·**n** is not the gradient of a density
   (HANDOFF Part 11, "Can the determination be unique?", an agent's derivation that is marked unreviewed).
2. J⁰ is positive, conserved, and unchanged by a gauge transformation (`Select.sqDensity_phase`, `Select.Selector.basin_gauge`).
3. It is the time component of a four-vector, so its gradient needs the spatial metric of a named frame. The frame is part of
   the postulate; its uniqueness, and the frame when the nuclei move, are open (section 10).

The project's notation keeps two fields apart: Γ_e = J_e⁰ = ψ_e†ψ_e ≥ 0, the relativistic electron-sector density that the
postulate uses, and Γ_MC = Σ_s (m_e/m_s)ρ_s^(1) ≥ 0, the nonrelativistic mass-weighted multicomponent field (`AGENTS.md`;
HANDOFF Part 6). Neither is strictly positive. For quantum nuclei the topology field has to be chosen (the conditional
electron density at fixed **R**, an average, or Γ_MC), and these give different surfaces (HANDOFF Part 6). The research page
`research-lchem-subsystem-horizons` proposes an osmotic density Γ_chem that adds the electron-sector density to mass-weighted
nuclear densities; it is a proposal and is not constructed. The postulate names the electron field and treats the nuclear
sources as separate.

### 7.4 The determination theorem

Given a selector field the region is determined. In Lean (module `SelectorDetermination`; register entries: tame fields (F1), coverage by basins (S3) and, for J⁰, the selector
default (E2) and its regularity (S2)):

- `Determination.mem_iff_mem_basin`: let the field be tame (once continuously differentiable, bounded and Lipschitz on all of
  space), let Ω be an open region that no solution of the gradient flow enters or leaves, a a point of Ω, and P a set of points
  such that every point of P in the closure of Ω equals a. Then a point whose trajectory tends to some point of P lies in Ω
  exactly when its trajectory tends to a.
- `Determination.ae_mem_iff_mem_basin`, `Determination.ae_unique`: with almost every point reaching some point of P, the region
  and the basin of a agree up to a set of zero volume, and two such regions agree with each other.
- `Determination.basin_meets_hypotheses`: the basin itself meets the hypotheses when the peaks are attracting, so the
  hypotheses are not vacuous.
- For J⁰: `Determination.j0_atom_determined` and `Determination.j0_selector_atom_determined`, for a state whose J⁰ is positive
  almost everywhere, vanishes at infinity and has countably many critical points at positive density, with a tame gradient
  field.
- Coverage, in separate regimes: `Basins.ae_basin_peak` (general peaks), `Basins.ae_basin_max_of_morse` (Morse maxima),
  `Basins.j0_partition` and `BasinInt.j0_allPeak_partition` (J⁰, with every peak, nuclear or not, as a label); with point
  singularities `Cusps.atom_partition`, which uses a weighted gradient field. The Laplacian theorem of section 7.5 needs
  integrability of the weighted gradient and of the Laplacian.
- Zero flux at a regular boundary point is a consequence, not a separate rule: `BasinInt.Invariant.fderiv_boundary_eq_zero`,
  `BasinInt.basin_boundary_gradient_flux_zero`, `BasinInt.j0_basin_boundary_flux_zero`.

These statements are **proved**. The four selector headlines are `Determination.ae_unique` (15),
`Determination.basin_meets_hypotheses` (16), `Determination.j0_selector_atom_determined` (17) and
`Determination.exists_const_regional_value` (18). `lean/approvals.json` records the maintainer's approval of 15, 17 and 18 on
2026-12-11 ("approve the four, surface law waits"); the commit that records them says that the approval of headline 16 "follows
its new hash", so `lean/approvals.json` has no entry for 16 yet. Standard 1.5 marks 46 more theorems that the site cites, several
of them named here, as headlines 19 to 64 in `lean/annotations.txt`; the message of that commit quotes the maintainer, "approve
all", and `lean/approvals.json` has no entry for those theorems at the commit merged here. `lean/HEADLINES.md` is generated and
still lists 18 headlines. This document records no approval of its own. The statements
do not say that any molecular
state meets the hypotheses: point nuclei give cusps (nonrelativistic) or singular spinors (Dirac) that a tame field excludes
(register F1), and finite nuclei are the default (C5). They do not say that a region bounded by a surface of zero flux is
invariant (the converse of `Invariant.fderiv_boundary_eq_zero`; the consultation, Proposition 6.1, proves it for regular open
regions on paper), they do not fix the frame, and they are for a time-independent field. The criteria shown not to determine the
atom are those of section 5.4; the full Dirac–Maxwell action has no general impossibility theorem for boundary selection.

### 7.5 What the atom then carries

With the basins of J⁰ as the regions, the balance laws of section 5.2 are statements about atoms.

- **Populations.** dN/dt = −∮(**j**·**n** − n v_n) dS (section 5.2), with v_n the normal velocity of the zero-flux surface of
  the selector at that time; for a surface F = 0 it is u_n = −∂_tF/|∇F| (HANDOFF Part 6, "The spacetime Jacobian and moving
  flux"). Proved for a translating box (`Open.dirac_charge_balance_translating_box`). For a rigidly translating basin only a transport
  identity for a fixed integrand is proved (`BasinInt.hasDerivAt_translating_basin`: a volume integral at one time, with no current
  or surface term); the surface form for a basin, and the balance for the basin of a general time-dependent state, are open.
- **Force and traction.** For a basin that contains external (nuclear) charge, the momentum of matter and field inside it
  changes at minus the force on that charge minus the flux of Π^sym − T through the boundary. The traction on an interatomic
  surface is the quantum stress plus the Maxwell stress. Proved on boxes; argued on a basin; the surface form on a curved
  basin is open (`lean/GAPS.md`).
- **Energy.** The energy of an atom is the matter energy plus the field energy (E² + B²)/8π inside it, with the Poynting flux
  through the boundary: argued, from the proved box laws. This is where the energy partition of section 8.5 is replaced
  (section 6).
- **The virial theorem and L(Ω).** In the nonrelativistic setting −2K(Ω) = V_b + V_s + V_p + (ħ²/4m)∫_Ω∇²ρ holds for every
  region, and the last term vanishes for a basin of ρ: the chapter 8 document, section 6.3. L(Ω) = 0 for a basin of ρ as a volume
  integral: `BasinInt.basin_integral_laplacian`, under its integrability hypotheses. For Dirac–Maxwell atoms the virial is the coupled
  virial of section 5.2 (`DiracStress.total_virial_box`, on boxes); no claim is made that the full regional action of a basin of J⁰
  vanishes, because the electromagnetic density remains.
- **Additivity.** Atomic properties add over a partition of space: `BasinInt.hasSum_basin_integral`, `Cusps.integral_eq_sum_atoms`.
- **The response to a field.** The atom is the basin of the selector of the field-dressed state, and the displacement of an
  interatomic surface is a property of that selector, not of the action: the chapter 8 document, section 6.5.

## 8. The limit c → ∞

Write ψ = (φ_L, η_S) in large and small components. For a state whose momenta stay bounded as c grows (the nonrelativistic
scaling; a free state with momentum of the order of mc has a ratio of small to large components that does not shrink),
η_S ≈ (σ·π/2mc)φ_L, so J⁰ = |φ_L|² + |σ·πφ_L|²/(4m²c²) + … and J⁰ tends to the density ρ = |φ_L|² of the nonrelativistic
state, normalized to the same number of electrons (the relative form |φ_L|²[1 + O(c⁻²)] fails at the nodes of φ_L). If ∇J⁰
converges to ∇ρ locally uniformly, zero flux passes to the limit at moving points. Convergence of the basins needs more:
convergence of the gradients does not control the Hessians, and a perturbation such as ρ_ε = e^{−r²}[1 + ε³cos(x/ε²)] has
gradients that converge uniformly to those of the Gaussian, whose maximum is nondegenerate, while extra maxima appear and the
central basin is a slab of width of the order of ε². The ascent basins of J⁰ should tend to those of ρ, which are Bader's atoms,
under stronger hypotheses (convergence of the Hessians, control of the global flow, a stated correspondence of attractors); that is
not shown.

What is proved (modules `SelectorJ0` and `Bridges`, register S5):

- `Select.LargeComponentLimit` states the hypotheses: at every point the large part and its first derivatives converge to those
  of a limit φ, the small part tends to zero and its first derivatives stay bounded. Under them `Select.grad_j0_tendsto`: ∇J⁰
  tends at every point to ∇(φ†φ).
- `Select.zero_flux_limit`: if ∇J⁰·n_c = 0 at a fixed point x for all large c and n_c tends to n, then ∇(φ†φ)·n = 0 at x.
- `Select.zero_flux_limit_moving`: the same with points x_c tending to x, assuming locally uniform convergence of ∇J⁰ to ∇(φ†φ).
- `Select.decayingState_limit` and `Select.decayingState_locally_uniform`: a family with small part of order 1/c meets the
  hypotheses. The family is not claimed to solve the Dirac equation.

What is **not** shown: that solutions of the Dirac equation meet the hypotheses of `Select.LargeComponentLimit`; any convergence of surfaces or basins; that
every zero-flux surface of ρ is a limit; the behavior at point nuclei. **The limit is expected, not shown.** Point nuclei give
cusps in the nonrelativistic density and singular spinors in the Dirac case (register F1), which the smooth-function theorems
exclude; this is one reason finite nuclei are the default (register C5, S6).

## 9. What the four primary sources show

### 9.1 Greiner and Reinhardt (1996) [read]

The pages and equations are in sections 3.4 and 3.5. Besides the Lagrangian and the tensors, the statements used here are:

- p. 42: the continuity equation holds because the range of integration can be chosen arbitrarily (section 5.2).
- p. 118: the Dirac Lagrange density vanishes on solutions and "what matters is not the numerical value of the action but rather
  its response to variations" (section 5.3).
- p. 145 and pp. 200 and 201: in the Coulomb gauge the scalar potential is the instantaneous Coulomb potential, not a dynamical
  degree of freedom, and the longitudinal part of the field energy is the Coulomb interaction of the charges (section 3.6).
- p. 147, eq. (6.34), and p. 148: with the source prescribed, ∂_μΘ^{μν} = (∂^νj_σ)A^σ, so energy and momentum are not conserved
  where the source depends on time or position ("this violation of energy and momentum conservation is just a consequence of the
  ansatz which treats j_μ(x, t) as a given function", p. 147), and "in a
  complete theory the current will be caused by other fields, which also have to be treated as dynamical variables". The same
  remark applies to the prescribed potentials of (8.209).
- p. 152, eq. (10): the total tensor of the coupled Dirac and Maxwell fields is conserved, canonical or symmetrized.

### 9.2 Bogoliubov and Shirkov (1980) [read]

- Lagrangians and minimal coupling: (5.13), p. 48; (7.27), p. 69; (8.11) to (8.17), pp. 78 and 79 (section 3.4). The total Lagrangian
  of spinor electrodynamics is the free electron and free field Lagrangians plus the interaction (8.16).
- Noether's theorem for an arbitrary region: (2.7), p. 18; the tensor (2.9) and the four-vector (2.10), p. 19; the ambiguity by an
  antisymmetric divergence, "this ambiguity does not, however, affect the value of the conserved integrals", p. 19. The
  integral invariants are unaffected; a regional integral is not.
- The local structure of the tensor is outside their framework: p. 20, and p. 48 on the divergence terms that separate the
  tensor of (5.12) from the usual gauge-invariant expressions (section 3.5). A text search of the OCR for Poynting,
  Belinfante and stress tensor finds nothing, which does not establish absence from the whole book. In the pages read B&S give no
  symmetrized tensor, no Maxwell stress and no Poynting vector; the energy–momentum density they give, (5.14), p. 48, is that of the
  Lagrangian (5.12), not the customary expression in E and B.
- For interacting quantized fields the dynamical variables are built from the generalized Hamiltonian, because "we do not have at
  our disposal exact solutions of the equations for the interacting fields, which make the total action of the system as a whole
  an extremum" (p. 417). This document works with c-number fields, as do the Lean statements cited.

### 9.3 Schwinger, *The Theory of Quantized Fields II* [read, on the page image]

The typescript opens: "We shall first present a revised account of the developments contained in the initial paper" (p. 1,
with the footnote "Part I, Phys. Rev. 82, 914 (1951)"). The questions and the answers:

**Is the quantum action principle applied to the electromagnetic field, with its own Lagrangian term? Yes.**

- p. 36: "The postulate of general gauge invariance motivates the introduction of the electromagnetic field."
- p. 37, eq. (43): "The addition of the electromagnetic field Lagrange function" is
  ℒ_emf = ½{j_μ, A_μ} − ¼{F_μν, ∂_μA_ν − ∂_νA_μ} + ¼F_μν² + J_μA_μ, with j_μ the current of the charged fields and J_μ an
  external current. The field's own part is the first-order form −¼{F_μν, ∂_μA_ν − ∂_νA_μ} + ¼F_μν², which becomes −¼F_μνF_μν once
  F_μν = ∂_μA_ν − ∂_νA_μ (eq. (46)) is used. (Reading of the page image: the charged-field current is a lowercase j and the external current a capital J, whose top stroke is
  the one of the capital J of the angular momentum tensor on p. 17.)
- p. 38: "One obtains the following field equations on varying F_μν and A_ν in the complete Lagrange function", (46) and (47):
  F_μν = ∂_μA_ν − ∂_νA_μ and ∂_νF_μν = j_μ + k_μ + J_μ.
- p. 40: "the electromagnetic field and charged fields are not kinematically independent. This is evidently an aspect of the gauge
  invariance that links the two types of fields."

**Is the stress tensor of the field, or of the coupled system, derived from the action principle? Yes.**

- p. 12: the coordinates are varied "throughout the interior of the region, but subject to the condition that the boundaries remain
  plane surfaces", (17).
- p. 14: "on applying the principle of stationary action to coordinate and field variations, separately", one obtains the field
  equations and the divergence of the stress tensor, with T_μν defined by (20) as the coefficient of the dilation tensor in
  δW₁₂ = ∫(dx)[δℒ + (∂_μδx_ν)T_μν]. The tensor (20) carries the canonical terms, spin terms and a divergence term.
- p. 17: for plane space-like surfaces the displacements are translations and rotations, and the associated operators are the
  energy-momentum vector P_ν = ∫dσ_μ T_μν and the angular momentum tensor.
- p. 39, eq. (49): "The tensor T_μν is now obtained as" T_μν = … + ½{F_μλ, F_νλ} − ½{j_μ, A_ν} − J_μA_ν, "where … stands for (20), but with
  ℒ the complete Lagrange function". Eq. (50): the divergence ∂_μT_μν = ½(χB∂_νξ + ∂_νξ Bχ) + A_μ∂_νJ_μ, which is nonzero only
  through the gradients of the prescribed sources.

So in this paper the field's own Lagrange term and the stress tensor of the coupled charged-field and electromagnetic system are part
of the formalism, derived from the action principle. The region is the four-volume between two plane space-like surfaces σ₁ and
σ₂ (pp. 4 to 7, 12). There is no lateral time-like boundary and no subsystem of space: an open region of the kind chapter 8 uses
is not part of this formalism, and the extension to it is chapter 8's (register B5).

### 9.4 Schwinger, *The Theory of Quantized Fields III* [read, on the page image for pp. 4, 10 to 12, 17 and 18; the rest on OCR text]

- p. 4: "We shall approach the general problem of coupled fields through the simpler situation presented by a single field which is
  externally perturbed. In this paper we illustrate the treatment of a Bose-Einstein system by discussing the Maxwell field with a
  prescribed electric current. A succeeding paper will be devoted to the Dirac field."
- p. 10: "We shall now discuss the Maxwell field under the influence of a prescribed current distribution J_μ(x)." The field
  equation is ∂_νF_μν = J_μ (p. 12).
- pp. 4 and 17: the energy-momentum vector P_μ generates the translation of the space-like surface (p. 4, in the display
  δ_ε(γ′σ₁|γ″σ₂) = i(γ′σ₁|P_μδε_μ|γ″σ₂), which has no number); eq. (1) gives the finite translation, (γ′σ₁|γ″σ₂) = δ(γ′, γ″)
  exp(iP′_μX_μ), and with it (ς′σ₁|ς″σ₂) = Σ_γ′ (ς′|γ′) exp(iP′_μX_μ)(γ′|ς″); its eigenvalues are found for the photon field,
  eq. (29); for a static current the energy of the field-current system comes from the vacuum amplitude (p. 18).

In the pages read, III does not write the stress tensor of the field or of a coupled system. It treats a dynamical electromagnetic
field driven by a prescribed current. Bader's (8.209) is a different external-source setting: the potentials, not the current, are
prescribed, and the matter state is dynamical.

### 9.5 What the sources show about the formalism chapter 8 builds on

1. **The field's own stress was part of Schwinger's formalism in II.** The Lagrange function of the electromagnetic field, the field
   equations from varying the potential, and the stress tensor of the coupled system, are all in II, pp. 36 to 40. Part III is the
   treatment of the electromagnetic field with a prescribed current, as a step to coupled fields.
2. **Chapter 8 applies the principle to a matter field with prescribed potentials.** Its regional action (8.110) and (8.111), pp. 379 to
   380, and (8.209) and (8.210), p. 404, contain the Schrödinger density only. Its only stress tensor is that of the Schrödinger field,
   (8.176), p. 396. The field term and the coupled stress displayed in Schwinger II are absent from these regional equations; whether they occur in
   Schwinger I, the paper Bader cites, is unchecked.
3. **Chapter 8 says that its development "follows closely that given by Schwinger (1951)"** (p. 369, PDF 381), and ends by quoting
   Schwinger (1951) on "a general theory of quantum field dynamics" (p. 424). The references are Schwinger, Phys. Rev. 82, 914
   (1951), and Yourgrau and Mandelstam (1968), cited on pp. 422 and 424 for the history of the action principle and for its
   derivation from Feynman's principle.
4. **Unchecked.** The first paper of the series, Phys. Rev. 82, 914 (1951), is not local. II describes itself as a revised account
   of the developments of I, so II does not by itself show what I contains: whether the electromagnetic Lagrange term and the
   stress tensor are in I is not established here. Yourgrau and Mandelstam (1968) is not local; what it says about the electromagnetic stress
   is unchecked. The published versions of II and III were not compared with the typescripts. The paper on the Dirac field
   that III promises ("A succeeding paper will be devoted to the Dirac field", p. 4) was not read; it is not among the files
   supplied.

## 10. What stays open

### 10.1 What the four sources changed

1. Section 3 now cites its forms to primary pages: the Dirac and Maxwell densities with minimal coupling, the canonical tensor of
   the coupled system (Greiner and Reinhardt, Exercise 6.2), the Belinfante construction (Example 2.1) and its result for the field,
   the energy density and the momentum density ((6.39) to (6.42)). The spatial Maxwell stress is derived here from (6.40), and the
   symmetrized matter tensor of the coupled system is not printed in the pages read. Bogoliubov and Shirkov give the densities, the
   canonical tensor and, on p. 48, the tensor of the Lagrangian (5.12), and none of the rest.
2. The statement that the Dirac density vanishes on shell, and that this has no consequence for the equations of motion, is now
   in two textbooks (Greiner and Reinhardt, p. 118; Bogoliubov and Shirkov, p. 69), beside the Lean theorem.
3. Schwinger's formalism in II contains the field's own term and the stress tensor of the coupled system. They are absent from
   the regional application in chapter 8 and from its field section. What I contains is unchecked.
4. Bogoliubov and Shirkov say that the local structure of the stress is outside their presentation and that only integral
   invariants matter (pp. 20 and 48). The local, regional stress is a plug-in (register E5), and the regional integrals of the
   canonical and symmetrized tensors differ by surface terms (`DiracStress.box_momentum_difference`; Bogoliubov and Shirkov, p. 19).

### 10.2 The list

1. **The works cited in section 8.5.** The 1990 paper was not read; for the two 1993 papers only an abstract and a bibliographic
   record are local. Whether they carry the partial inclusion, the energy partition, or a flux of the field itself is unchecked.
   The maintainer may supply them.
2. **Schwinger I and Yourgrau and Mandelstam (1968).** Neither is local. The maintainer may supply both.
3. **The surface law.** Parts 1, 2 and 4, and the matter side of part 5, are proved in Lean. Part 3 (rigidity) is argued, in HANDOFF
   Part 11 and the consultation; next in Lean are the two counterexamples, the bridge lemma (pointwise zero flux implies invariance,
   not yet in the repository) and the combined statement, for the maintainer's approval. The choice of f in part 5 is a postulate.
4. **The shape derivative and the free boundary in Lean.** The statements of section 5.3 about E² = B² on the surface (where the
   nuclear terms vanish), the invertibility of the symmetric Maxwell stress where the field is not null, and the necessary condition
   det τ = 0 are argued; that the free-boundary conditions of the full action imply the symmetric condition is not shown. The
   star-shaped formula (Proposition 8.1) is proved on paper in the consultation, and the identities of Proposition 8.2 are
   checked in its scratch Lean file, which is not in the repository and is not reviewed. For the total Dirac–Maxwell stress no
   pointwise obstruction is known.
5. **Moving and curved regions.** The Dirac–Maxwell balance laws are proved on boxes at rest; the moving-region forms are argued
   (the moving-region variation for the nonrelativistic Laplacian representative is proved, section 5.4); the surface forms on a
   curved basin are open (`lean/GAPS.md`).
6. **Time dependence.** The determination theorem is for a time-independent field. Applying it at each instant to a field that
   depends on time, and the motion of the zero-flux surface that results, are open (HANDOFF Part 11, item 5).
7. **The frame.** The nuclear rest frame is named in the selector postulate. Its uniqueness, and the frame when the nuclei move, are
   open. With dynamical nuclei the relevant fields include the mass-weighted density of the site page `lchem`, and the relation
   between that field and the electron selector J⁰ is open.
8. **The limit c → ∞** for basins, and the behavior at point nuclei (section 8).
9. **Many electrons, a projector, a quantized field, radiative terms.** The proofs cited are for a c-number Dirac field and a
   classical Maxwell field. Many-electron states need a stated projector (C2); a quantized field needs a stated cutoff (D3); the
   library's radiative term is one fixed-nucleus contact term (D4). Bogoliubov and Shirkov, p. 417, remark that the Noether route
   is not available for interacting quantized fields.
10. **The energy of an atom in a field.** Section 7.5 states the energy balance on boxes. An atomic energy computed from it, on the
    basins of the selector, is reported as computed and not forced to add to anything.
11. **H₂⁺.** The molecular case of the hydrogen check of section 6, H₂⁺ in a static field with the Dirac solver, is parked in
    `concordance/h2p-stark-epr.md`. It is not reviewed and is not part of this document, which gives no numbers for it.
12. **Approval.** The Lean statements named here are proved. Their approval as headline statements is the maintainer's to record;
    section 7.4 cites the record as it stands.

## 11. Independent review

The review checks every derivation in sections 3, 5, 6 and 8 by algebra, every attribution to a source against the author's
transcriptions of the pages read and the extracts of Bader, and every status label against the Lean annotations,
`lean/POSTULATES.md`, `lean/GAPS.md` and HANDOFF Part 11.

Review note: the Wolfram AI (gpt-5-mini through Wolfram AI Access, on the review server) reviewed this document in four
rounds, as text only. It saw the document, the author's transcriptions of the passages read in the four primary sources (not
the page images), the Bader extracts, sections 0 and 8 of the consultation, the two Wolfram Language scripts with their
output, the registers, HANDOFF Part 11, the annotation blocks of the cited Lean declarations and a few small Lean modules. It
ran neither Lean nor the scripts, and it could not check the transcriptions against the scans. Round 1 put 16 specific claims
to it: PASS, 16 of 16 correct, four non-blocking findings. In response the units conversion of section 3.4 and the caution
about Schwinger I in section 9.5 were reworded, and the summary now points to the hypotheses of section 5.2. The citation of
Schwinger II in section 5.3 was corrected to (20) to (22) on my own check. Round 2, on the revised text and with two further
claims on the time-dependent variation of the Laplacian representative (section 5.4): PASS, 18 of 18 correct, four
non-blocking findings. The first concerned the review prompt, the second and third asked for wording that round 1 had already
produced, and the fourth for a statement of approval status that section 2.2 already makes; none was applied. Between rounds
2 and 3 the branch was rebased on a dev-1.11.0 that holds the Lean statements of surface-law parts 2, 4 and the matter side
of 5 and the maintainer's approval of headlines 15, 17 and 18, and sections 1.1, 2.2, 5.1, 7.2 to 7.4 and 10.2 were updated.
Round 3, with two further claims on the surface-law table and the approval record: PASS, 20 of 20 correct, two non-blocking
findings, neither about this document. One notes that `lean/HEADLINES.md` still prints "proposed" for headlines 15 to 18
while `lean/approvals.json` records the approval of 15, 17 and 18 (a bookkeeping mismatch in the repository, reported to the
coordinator); the other concerns the printed sign in (8.265), which the chapter 8 document already reports. Round 4 was a
focused read of the sentences added since round 3 (section 5.4, fifth result; sections 7.2 to 7.4 and 10.2, after the merge
of the newer dev-1.11.0, with the new module `SurfaceLawJacobian` in the row for part 4) and of the attributions to the
primary sources against the author's transcriptions. It put nine claims: PASS, 9 of 9 correct, no finding. Section 2.3 says
which pages the author read on the page image and which on OCR text; the transcription check below is the second reading.

Transcription check (2026-12-11): Wolfram AI, gpt-5.4, page images. The model read 51 page images of the four sources and of
Bader (the pages whose transcription I hold; 60 were prepared), 118 items, each against my transcription of the page: 85
matched, 31 were reported as mismatches, 2 were not on the pages given. gpt-5-mini took the image but the service refused it
for the token rate limit that the other reviews on the server had used up, so gpt-5.4 read the pages. Twelve items that I had
altered on purpose (a sign, an equation number, a year, a word) served as controls: gpt-5.4 found 8 of the 11 valid ones,
gpt-5.2 found all 11 but also reported many of the other items, and gpt-4.1 found about 8 with many further reports. A match
from the model is therefore weak evidence, and a mismatch is a pointer. I opened the page images for the reports that claimed
a different symbol, sign, factor, index, number, word or equation number in something that the document states (28 pages in
all); the reports that only concerned typing or abbreviation (hats, tildes, arguments, indices written for one particle,
limits of integrals, a quotation that stops before the end of the sentence), or equations that the document does not use,
were not opened. Three reports were real and are corrected here: equation (5.3) of Greiner and Reinhardt is printed on p.
117, not on p. 118; on p. 4 of Schwinger III the number (1) belongs to the finite translation, and the infinitesimal relation
above it has no number; and p. 48 of Bogoliubov and Shirkov writes the energy-momentum tensor of the Lagrangian (5.12), not
of the gauge-invariant (5.13), and says that "this question falls outside the framework of this presentation". The other
reports were misreadings by the model of printed or handwritten symbols, which I settled on the page image (for example the
sign of the source term in (2c), p. 151, the indices of (46) and (47), p. 38, and the order of χ and ξ in (20), p. 14, all of
which the pages print as I transcribed them), or differences of typing. No verdict of this document changed. After the
corrections the changed items were read again (19 jobs, 60 items), with the same kind of remaining reports.

Codex review (2026-12-11): Codex (gpt-6-astra, reasoning effort ultra, read-only) read a scratch copy of the package: the
document and its companion, the scans and page images, my transcriptions and the transcription-check output, the Lean library
with its annotations and registers, HANDOFF Part 11, the consultation, and the Wolfram scripts with their output. It
re-derived the verdicts, checked the attributions against the pages and the Lean citations against the source. Verdict:
CHANGES REQUIRED, 28 blocking findings and 4 non-blocking. I checked each against its evidence, on the page image where it
concerned a page (Bogoliubov and Shirkov p. 48, Schwinger II pp. 17 and 37 to 39, Bader pp. 406 and 407 and the title page),
in the annotations and the Lean statements where it concerned a citation, and by my own derivation where it concerned the
mathematics, and I applied all of them, as the replacement text or in narrower words. What changed: the claims about the full
action are limited to the cases examined and carry the complete on-shell density, including the nuclear terms; the nuclear
Lagrangian has a symmetrized time derivative, and the charge profile is separated from the density of the nuclear centers;
the identification of the Coulomb term of chapter 8 is limited to the c-number elimination; the free-boundary obstruction is
stated for the symmetric stress only; the surface-law and limit statements carry their restrictions, and a perturbation
example shows that convergence of the gradients does not give convergence of the basins (checked only qualitatively); the
Lean citations for the translating basin, the momentum row, the Noether connection and the signed-Jacobian integrals are
narrowed; the virial bullet of section 7.5 is limited to the nonrelativistic setting; the units are restored (m c² in the
virial, ħc in the boundary current, the action as a time integral); Schwinger II writes j for the charged-field current and J
for the external one; the energy-momentum density (5.14) of Bogoliubov and Shirkov is acknowledged; (8.218) is on p. 407; and
the scan of Bader is the 1994 printing. Codex has not read the revised text: its quota is exhausted until
2026-12-18 22:23, so a second pass cannot run before then. The Wolfram AI read it (next paragraph).

Focused read of the revised text (2026-12-11): Wolfram AI, gpt-5.4, text only, the first reader of the text that the transcription check and the
Codex review changed. One request of 11 claims, with the changes since the second read shown word by word: the nuclear terms (the symmetrized time
derivative, the profile w_s and the density of the centers n_s, the on-shell value), the narrowed claims about the full action and the free boundary
(including the eigenvalues of the Maxwell stress in Gaussian units), the Lean citations that the Codex review corrected (the variations of the action,
the balance-law table, the five results of section 5.4, the basins and the surface law), the attributions after correction, the limit c → ∞ with its
example, the sign of the hydrogen displacement, and the other changes. It had this document, the changes, my transcription of the passages of the four
sources brought to the page images where the document was corrected (Greiner and Reinhardt p. 117, Bogoliubov and Shirkov p. 48, Schwinger II pp. 37 to
39, Schwinger III p. 4, Bader's title page and p. 407), the statements (up to `:=`, no proofs) of 49 Lean theorems, the annotations of the cited names,
`POSTULATES.md`, `GAPS.md`, HANDOFF Parts 11 and 6, the consultation, and the two Wolfram Language checks with their output. Result: 11 of 11 claims
correct, no finding, VERDICT: PASS. It did not notice a defect that I found while preparing the package and that a separate blind reading of the Lean
statement confirmed (the model, asked without the document's wording, said that `Action.boundaryCurrent_generator` covers a family of variations
η = −iχ and not only the phase generator): section 5.3 called η = −iχ "the phase generator", and now says that the statement holds for any χ, with the
phase generator as χ = ψ. I also found that the paragraph that narrows the free-boundary statements stood between the two statements it concerns, and
moved it after them. The blind rounds on the Lean statements and on the printed equations of Bader are described in the chapter 8 document, section 10.
The limits are those given there: the model's recall of subtle errors is weak, it compared the document with my transcriptions and not with the scans,
and it saw Lean statements and annotations, not the Lean sources. The two changes made after the read (the wording about η = −iχ and the move of the paragraph) are small and have not been
read by anyone but me.

Latest reviews (2026-12-11): Wolfram AI second read PASS; Codex CHANGES REQUIRED (32 findings), applied; Wolfram AI focused read of the revised text (gpt-5.4, text only) PASS, no finding; Codex has not read the revised text (quota until 2026-12-18 22:23).
