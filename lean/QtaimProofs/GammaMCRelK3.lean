/-
How the loose ends L1 to L5, the Pauli forms and the second-order representative meet the closure condition K3 for several
species (register for `Gamma_MC^rel`).

**The wording.** The maintainer's approved wording of K3 (2026-12-23, after the derivation review): a region is closed when the
first variation of its regional action, in the gradient representative `G_s = (ħ²/2m_s)(D ψ_s)† · D ψ_s` (componentwise) of the
reduction that K1 designates, with every species field normalised to its number density, under every local real rescaling of the
amplitudes of all species by one common function `ε`, `δψ_s = ε ψ_s`, has a boundary term that is identically zero; a basin is a
closed, open region with exactly one attractor of `Γ = Σ_s (m_e/m_s) ρ_s`; the phase channel is not asked to close, its boundary
term is the allowed current. There is no clause on surface functionals and no allowed current in the amplitude sentence. For a
state held in the Dirac picture the maintainer adopted option (ii): `ρ_s = ψ_s†ψ_s` is the closure field of the named slice
representative `L_J = Σ_s (L_{H,s} + ∇·Z_s)` (`GammaMCRelSliceRep`; confirmed with conditions in `gamma-mc-rel-rep-verify.md`),
a hypothesis of the rank of H5 and not a consequence of K1 to K3. The
register `POSTULATES.md` is not revised on this line, so everything here is pending against it; no theorem below depends on the
final wording, each states its own hypotheses. The same day it was decided that `J⁰ = ψ†ψ` stays the selector density and that
`ψ̄ψ` is recorded as the closure scalar of the second-order representative `L_2` only. The one-species statements are
`FirstPrinciples.scaling_channel`, `phase_channel` and `scaling_flux_vanishes_iff`; nothing there is changed, and the
multispecies versions are set beside them.

**What the formal development shows, in order.**

1. *The first-order Dirac form is vacuous* (`GammaMCRelDirac`). For every real function `f`, the density of `f ψ` is
   `f²` times that of `ψ`, the boundary current of `δψ = f ψ` is zero at every point, and the first variation is the
   equations contracted with the variation (`linearised_rescaling_eq_equations`). So every box is closed
   (`first_order_every_box_closed`) and K3 alone selects no surface from that action.
2. *The gradient representative* (`GammaMCRelSpecies`, `GammaMCRelClosure`, `GammaMCRelPauli`). The only term in the
   derivatives of a common real `ε` in the change of `G = (1/2m) Σ |π ψ|²` is `(1/2m) ε ∇ρ·n`
   (`ckineticG_rescale`, `im_zScalar`), with no vector potential and no spin in it. With the weights `1/m_t` the
   total boundary term of a box is `(1/(2 m_e))` times the face flux of `ε ∇Γ` (`totalKineticVariation_split`). **Closure is
   `∇Γ·n = 0` on the faces of the box** (`totalKineticVariation_closed_iff`; the direction `⇐` is `closedBox_of_zeroFlux`,
   `⇒` is the fundamental lemma on a face), and at a boundary point the integrand vanishes for every value of `ε` exactly when
   `∂ₙΓ = 0` (`common_rescaling_closes_iff`). The algebra of the weights holds for any real fields in place of `ρ_t`, the Dirac
   densities `J⁰_t` included (`gammaRel`); but the variational statement is for the Schroedinger gradient form: for Dirac
   species the boundary term depends on the representative: `L_2` acts on `ψ̄ψ` (item 5), the slice representative `L_J` on `J⁰` for stationary solutions (item 6).
3. *The Laplacian form* (`GammaMCRelKinetic`, `GammaMCRelClosure`). Its boundary term is `-(1/2m) ρ ∂_n ε`, with no
   `ε ∂_n ρ` term (`integral_laplacianVariation`), and strict closure is impossible for `ρ > 0`
   (`laplacian_form_not_closed`): its strict condition is `ρ = 0`, which a positive density never meets.
4. *The Pauli form `|σ·π ψ|²`* (`GammaMCRelPauli`, `GammaMCRelPauliBoundary`). `Z_j = χ† σ_j φ` with `χ = σ·π φ` gives the
   boundary current of its first variation (`pauli_first_variation`). Its amplitude channel is `(ε/2m)(∇ρ + 2 W)` with the
   spin-current vector `W_k = - ε_{kjl} Re (φ† σ_l π_j φ)` (`im_zJet_W`, `pauli_amplitude_boundary`); **`W` is not the curl of the
   spin density**, and it is not divergence free (`pauliW_div_witness`, `witness_not_curl`). So the strict closure condition of
   this representative is `n·(∇ρ + 2 W) = 0`, not `n·∇ρ = 0`; `W` scales as `f²` with no derivative of `f`
   (`pauliW_rescale`), an identity that is not a reason to discard it. Its phase channel is the orbital current plus half the curl
   of the spin density (`re_zJet`, `pauli_phase_boundary_field`); the curl of any twice continuously differentiable field has zero
   divergence and zero flux through the faces of every box and every smooth image of a box (`boxFlux_curl_eq_zero`,
   `image_flux_curl_eq_zero`, `spinMagnetization_boxFlux_eq_zero`): this is the formal content of calling the spin-magnetization
   current allowed, in the phase channel.
5. *The second-order representative `L_2`* (`GammaMCRelSecondOrder`). Its first variation is `el2` plus the divergence of
   `B^μ = (1/2m) g_μ [η̄ D_μψ + (D_μψ)‾ η]` (`linearised2_eq`), independent of the mass term and of the multiplication
   term `P` (the Pauli coupling). For `η = ε ψ` the potential cancels and `B^μ = (ε/2m) g_μ ∂_μ(ψ̄ψ)`
   (`boundary2_amplitude`): for this representative the amplitude channel acts on `ψ̄ψ`, a scalar that is not a density
   (`barPsi_not_nonneg`); for `η = -i θ ψ` it is `θ` times the convection current (`boundary2_phase`). The selector is
   `J⁰ = ψ̄ψ + 2 ρ_S` with `ρ_S ≥ 0` (`j0_eq_barPsi_add`, `abs_barPsi_le_j0`), so on a surface where `Γ^rel` has zero normal
   derivative the `L_2` boundary term is `ε Σ_s m_s⁻¹ ∂_n ρ_{S,s}` (`residual_on_zero_flux`): the explicit small-component
   residual, reported and not rescaled. It is a property of `L_2`; other representatives have other closure fields.
6. *The slice representative `L_J = L_H + ∂_i Z^i`* (`GammaMCRelSliceRep`), a statement about this named representative and not a
   consequence of K1 to K3. With `R` the Dirac residual, `Z^i = -(ħ²/4m)(∂_i J⁰ + c⁻² ∂_t j^i) + (ħ/2mc) Im(ψ† α_i R)` for every spinor
   (`zRep_eq`), and `Z[f ψ] = f² Z[ψ]` with no derivative of `f` (`zRep_rescale`, `hasDerivAt_sliceZ_variation`), so the amplitude
   boundary current of `L_J` is `2 ε Z^i` (the first-order density `L_H` has none, item 1). On a solution it is
   `-(ħ²/2m) ε (∂_i J⁰ + c⁻² ∂_t j^i)` (`two_zRep_on_shell`) and for a stationary state `-(ħ²/2m) ε ∂_i J⁰`
   (`two_zRep_stationary`). Strict closure of a box with one common `ε` is `∇Γ^rel·n = 0` for `Γ^rel = Σ_s (m_e/m_s) J⁰_s`
   (`closure_iff_zeroFlux_J0`): `J⁰` is the closure field of `L_J`, with no residual; for an approximate state the term
   `(ħ/mc) ε Im(ψ† α_n R)` is the audit diagnostic (`two_zRep_audit`). Conditions: the field equation, a local scalar potential with
   `A` inside `π`, stationary states for the zero-flux form, strict closure only.

Not shown: that a curved boundary closes (boxes and images of boxes only; the converse of item 2 is for the faces of a box with
`a < b`); that any actual state has the regularity assumed; the regional integral of the second-order boundary currents; the Euler-Lagrange equation of `L_J`; that the
second-order action or the slice representative is the action to which the condition is applied (a hypothesis).
-/
import QtaimProofs.GammaMCRelDirac
import QtaimProofs.GammaMCRelSpecies
import QtaimProofs.GammaMCRelPauli
import QtaimProofs.GammaMCRelPauliBoundary
import QtaimProofs.GammaMCRelKinetic
import QtaimProofs.GammaMCRelSecondOrder
import QtaimProofs.GammaMCRelClosure
import QtaimProofs.GammaMCRelSliceRep

open Complex MeasureTheory Set
open QtaimProofs.Core QtaimProofs.Action

namespace QtaimProofs.GammaMCRel

section Pauli

variable {n : ℕ} {ι : Type*} [Fintype ι] {S : Type*} [Fintype S]

/-- **A box is closed under common real rescalings** for species with orbitals `ψ t a`, vector potentials `A t`, masses
`m t` and the field `Γ = Σ_t (m_e/m t) ρ_t`, in the component-summed Pauli reduction: for every `C¹` function `ε`, the
boundary term of the total first variation of the kinetic action, the face flux of `ε ∇Γ` (see
`totalKineticVariation_split`), is zero. -/
def ClosedBox (me : ℝ) (m : S → ℝ) (occ : S → ι → ℝ) (ψ : S → ι → Pt n → ℂ) (a b : Pt n) : Prop :=
  ∀ ε : Pt n → ℝ, ContDiff ℝ 1 ε →
    Open.boxFlux a b (fun k y => ε y * pd k (gammaField me m fun t => cdensity (occ t) (ψ t)) y) = 0

/-- **Zero flux of `∇Γ` on the faces closes the box.** -/
theorem closedBox_of_zeroFlux (me : ℝ) (m : S → ℝ) (occ : S → ι → ℝ) (ψ : S → ι → Pt n → ℂ) (a b : Pt n)
    (h : ZeroFluxOnFaces (gammaField me m fun t => cdensity (occ t) (ψ t)) a b) :
    ClosedBox me m occ ψ a b :=
  fun ε _ => boxFlux_eps_gamma_eq_zero me m _ ε a b h

/-- **A closed box has zero net flux of `∇Γ`** (take `ε = 1`). -/
theorem netFlux_zero_of_closedBox (me : ℝ) (m : S → ℝ) (occ : S → ι → ℝ) (ψ : S → ι → Pt n → ℂ) (a b : Pt n)
    (h : ClosedBox me m occ ψ a b) :
    Open.boxFlux a b (fun k y => pd k (gammaField me m fun t => cdensity (occ t) (ψ t)) y) = 0 := by
  have := h (fun _ => 1) contDiff_const
  simpa using this

end Pauli

section Dirac

variable {d s : Type*} [Fintype d] [Fintype s]

/-- **Every box is closed under real rescalings for the first-order Dirac form.** For every real function `f`, spinor
field `ψ` and box, the flux of the boundary current of `δψ = f ψ` through the faces is zero: the closure condition asks
nothing of the box. -/
theorem first_order_every_box_closed {n : ℕ} (γ0 : Matrix s s ℂ) (γ : Fin (n + 1) → Matrix s s ℂ)
    (ψ : (Fin (n + 1) → ℝ) → s → ℂ) (a b : Fin (n + 1) → ℝ) :
    ∀ f : (Fin (n + 1) → ℝ) → ℝ, flux a b (boundaryCurrent γ0 γ ψ (fun y => (f y : ℂ) • ψ y)) = 0 :=
  fun f => flux_boundaryCurrent_local_rescaling γ0 γ ψ f a b

end Dirac

end QtaimProofs.GammaMCRel
