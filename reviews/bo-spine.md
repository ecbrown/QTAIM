# Independent Review: `bo-spine` ("Bader's atoms from Schwinger's action principle")

- **Page:** `site/articles/bo-spine.html` (`slug: bo-spine`)
- **Reviewed `rfwb` Commit:** `d8ea5ba` (`spec/action-principle.md`, `spec/open-atoms.md`, `spec/approach.md`)
- **Independent Audit:** Read-only mathematical/XML reviewer (`0245aa57`), Codex (`gpt-6-luna`, `max`), and full line-by-line MathML/SVG/prose re-verification after split into `bo-spine` + `lchem` + `iqa-model`
- **Verdict:** **passed**

## 1. Derivations Re-derived Step by Step

1. **Opening & Chapter 1 (Atoms as Quantum Open Systems, Schwinger's Symmetric Action $S[\Psi,\Psi^*]$, $V_{\mathrm{BO}}$, & $\hat{H}_{\mathrm{BO}}$):**
   - Verified opening leads directly with Bader recognizing real, transferable atoms in molecules in the observable 3D density $\rho(\mathbf{r})$ and deriving their zero-flux boundaries and physical properties from Schwinger's action principle for quantum open systems (Srebrenik, Nguyen-Dang, and Tal).
   - Verified Hartree atomic units ($\hbar = m_e = e = 4\pi\varepsilon_0 = 1$), underbracketed $V_{\mathrm{BO}} = V_{ne} + V_{ee} + V_{nn}$ and $\hat{H}_{\mathrm{BO}} = \hat{T} + \hat{V}_{\mathrm{BO}}$, first-order-in-time canonical momenta $\Pi_\Psi = (i/2)\Psi^*$ and $\Pi_{\Psi^*} = -(i/2)\Psi$ cancelling time derivatives in $H = \int d\tau\,(\Pi_\Psi\partial_t\Psi + \Pi_{\Psi^*}\partial_t\Psi^*) - L_{\mathrm{BO}} = T + V$.
   - Verified real/imaginary decomposition $\Psi = A + iB$ (reserving $u, v$ strictly for integration by parts) and Leibniz two-variable chain rule $\delta F = F_A\delta A + F_B\delta B = (\partial F/\partial\Psi)\delta\Psi + (\partial F/\partial\Psi^*)\delta\Psi^*$ varying **both** $\Psi$ and $\Psi^*$. **Verdict: exact.**
2. **Chapter 2 (Schwinger's Regional Action $S(\Omega_A)$ & Step-by-Step Integration by Parts):**
   - Verified 1D time model $\int_{t_1}^{t_2} u\,dv = [uv]_{t_1}^{t_2} - \int_{t_1}^{t_2} v\,du$ and 3D spatial divergence model $\int_{\Omega_A} \mathbf{u}\cdot(\nabla_1 v)\,dV_1 = \oint_{\partial\Omega_A} v(\mathbf{u}\cdot\mathbf{n}_A)\,dS - \int_{\Omega_A} v(\nabla_1\cdot\mathbf{u})\,dV_1$ with explicit $(u, dv, du, v)$ and $(\mathbf{u}, \nabla_1 v, \nabla_1\cdot\mathbf{u}, v)$ matching on both $\delta\Psi^*$ and $\delta\Psi$.
   - Verified $(N, -N/2)$ regional prefactors in $\delta S(\Omega_A)$, paired time-endpoint cancellation under real rescaling $\delta\Psi^* = (\varepsilon/2)\Psi^*, \delta\Psi = (\varepsilon/2)\Psi$, imaginary current $\pm i\mathbf{j}_1$ cancellation across $\partial\Omega_A$, and $L(\Omega_A) \equiv K(\Omega_A) - G(\Omega_A) = -\frac{1}{4}\int_{\Omega_A}\nabla^2\rho\,dV = -\frac{1}{4}\oint_{\partial\Omega_A}(\nabla\rho\cdot\mathbf{n}_A)\,dS \implies T^A = G(\Omega_A) = K(\Omega_A)$ on $\nabla\rho\cdot\mathbf{n}_A = 0$. **Verdict: exact.**
3. **Chapter 3 (Ehrenfest/Noether/$\Gamma_{ij}$ Context & Light-Molecule Ladder):**
   - Verified natural-orbital $G(\Omega_A)$ and $K(\Omega_A)$ identities, contextual framing of pointwise $\nabla\rho\cdot\mathbf{n}_A = 0$ via Schwinger's generators (spatial translations / Ehrenfest momentum balance with stress-tensor traction $\sum_j \Gamma_{ij} n_{A,j}$, coordinate dilations, and Noether symmetries), and topological behavior along $\mathrm{H_2^+}/\mathrm{H_2} \to \mathrm{HeH^+} \to \mathrm{LiH}/\mathrm{Li_2} \to \text{organic molecules}$. **Verdict: exact.**
4. **Chapter 4 (Bader–Beddall Equilibrium Virial & Alternative Subsystem Transforms):**
   - Verified $2T(\Omega_A) + V_{\mathrm{vir}}(\Omega_A) = 0 \implies E_{\mathrm{vir}}(\Omega_A) = -T(\Omega_A)$, Slater's diatomic virial $2T + V = -R\,dE/dR$, and graded Fock factorization $\mathscr{F}(\Omega_A)\mathbin{\hat{\otimes}}\mathscr{F}(\Omega_A^c)$ leading to $\hat{\rho}_{\Omega_A} = \mathrm{Tr}_{\Omega_A^c}\hat{\rho}$, Nakajima–Zwanzig / Mori–Zwanzig and Tokuyama–Mori / Shibata–Takahashi–Hashitsume TCL projections, Okubo–Suzuki–Lee decouplings, multicomponent $\Gamma$, and picture-change transforms. **Verdict: exact.**

## 2. Citations & Markup Audit

- **Citations Checked:** Schwinger (1951) `[record]`; Srebrenik & Bader (1975) `[record]`; Bader, Nguyen-Dang & Tal (1981) `[record]`; Bader (1990, 1994) `[read]`/`[abstract]`; Bader & Beddall (1972) `[record]`; Slater (1933) `[record]`; Kato (1957) `[record]`; Martín Pendás & Francisco (2019) `[abstract]`; Tokuyama & Mori (1976) `[abstract]`; Shibata, Takahashi & Hashitsume (1977) `[record]`; Shahbazian (2018) `[read]`.
- **Markup & Style Audit:** Strict `ElementTree` XML check passed on all `<math>` and `<svg>` blocks (`0` errors); `0` scientist first names in prose; plain `calculus` throughout; friendly language (`eliminates`/`vanishes`).

Banner items added 5 December 2026 at the maintainer's request: the introduction's statements that an atom's boundary is
found directly from Schwinger's principle and that atoms in molecules are dictated by it, and section 3's statement that
translations, dilations and other Noether generators make following ∇ρ partition space canonically, have not been shown.
The identity of section 2 holds for any region; zero flux on every patch is a condition that defines the atom.

Reviewed independently on 2026-12-05 (reviews/site-banner7-2026-12-05.md): passed. The review covers the banner items
of that date, not the page's other statements, numbers or citations.

Banner item added 5 December 2026 at the maintainer's request, on the equation box of section 2: the kinetic energy is
unique only among densities such as G and K. For a spinor ½|σ·∇ψ|² − ½|∇ψ|² = ½∇·s with s the spin vector Σ ε_ijk
Re(iψ†σ_k∂_jψ) (checked exactly on polynomial spinors); for the hydrogen 2p state with m = 1 and spin up, ∇ρ·n = 0 on
the whole sphere of radius 2 while the flux of s through it is not zero.

Reviewed independently on 2026-12-05 (reviews/site-banner9-2026-12-05.md): passed, the identities re-checked
exactly. The review covers this banner item, not the page's other statements, numbers or citations.

2026-12-05, text corrected (draft): the introduction, the callout, the figure caption, section 3, the summary card and
the page description say that zero flux on every patch is the condition that defines the atom and that Schwinger's
principle then holds for atoms so defined. The statements that the boundary is found from or dictated by the principle,
and that further generators make following ∇ρ partition space canonically, are removed, with the pointer to an upcoming
article. The callout keeps its account of Bader's view and changes only the clause that these atoms are dictated by the
principle. Two
exclamation marks become full stops. The title is unchanged. The two banner items of this day go. Not independently
reviewed; `review.status` was not changed.

2026-12-05, further change (draft): section 3 names the amplitude rescaling, whose surface term is the net flux up to
a constant factor, and adds that even the pointwise rule yields atoms only when whole basins of attraction are chosen,
as the page on other boundary laws says. Not independently reviewed.

2026-12-05, text corrected (draft): the equation box says that G and K give one value, a note says that other kinetic
densities of a spinor need not (they differ by half the divergence of the spin vector, which vanishes for
spin-restricted closed shells without spin-orbit coupling and for real collinear orbitals), and the introduction says
the integrals agree rather than that the kinetic energy is unambiguous. The banner item goes. The new text is not
independently reviewed; `review.status` was not changed.

Reviewed independently on 2026-12-05 (reviews/site-zeroflux2-2026-12-05.md): passed with the changes named there. The
review covers the sentences this text round changed (the citations in them checked against the research code’s
records, not the primary texts), not the page’s other statements, numbers or citations.

2026-12-05: retitled "Bader's atoms and Schwinger's action principle" at the maintainer's request. Checked
independently (reviews/site-retitle-2026-12-05.md): no reference to the old title remains.

2026-12-06, H₂ 2D and 3D views reviewed and passed:
- **Scope:** Section 2's RHF/def2-TZVP (spherical, 12 basis functions; PySCF) H₂ example (`R = 1.3892 bohr`, `E = −1.132559 Ha`, `T = 1.128414 Ha`, `−V/T = 2.003673`), side-by-side 2D bond-axis plane (`bo-spine-h2-2d`) and 3D perspective (`bo-spine-h2-3d`) TikZ diagrams, interactive 3D molecular graph and midplane zero-flux disk (`site/assets/home-graphs/{h2.js,h2.svg}`), tutorial self-containedness across `site/articles/bo-spine.html`, `site/figures/figures.json`, and `h2.js`, and full-page citation/SVG audit.
- **Independent Numerical & Geometric Verification:** Independently parsed `h2.wfx` (`SHA-256: c1e53e472a79712f...`) from scratch and integrated primitives directly by axisymmetric Gauss–Legendre quadrature, reproducing the two `(3, −3)` maxima at `y = ±0.665263 bohr` (`ρ = 0.403448 bohr⁻³`, `∇²ρ = −23.2617 bohr⁻⁵`), the `(3, −1)` midpoint bond critical point (`ρ = 0.267456 bohr⁻³`, `∇²ρ = −1.140922 bohr⁻⁵`), the `ρ = 0.001 bohr⁻³` midplane disk radius `2.943970 bohr` (`area = 27.2281 bohr²`), and basin integrals `N(Ω_A) = N(Ω_B) = 1.000000`, `G(Ω_A) = K(Ω_A) = 0.564207 Ha`, `L(Ω_A) = 0` alongside unforced 3D `libqtaim` 1.7.1 adaptive values (`N = 0.99999997`, `L = 3.2 × 10⁻⁸ Ha`), outward normal `n_A` (`Ω_A → Ω_B`), right-angle markers, and 3D depth ordering.
- **Independent Multi-Pass Read-Only Audit (`codex exec`, `gpt-6-luna` `max`):** Pass 1 flagged (1) caption/label conflation of intra-basin steepest-ascent paths with paths on `S_AB`, (2) unintroduced tutorial terms/symbols (`(ω, σ)`, `BCP`, `RHF/def2-TZVP`, `PySCF`, `ε = 0.000`, `Poincaré–Hopf`, `ring/cage points`, `r_{0.001}`), (3) `var(--...)` CSS variables in the inline `bo-spine-0` source SVG, (4) missing author–year prose citations for 9 of 14 reference entries, and (5) `Shahbazian (2018)` citing `Chem. Eur. J. 24, 5401` instead of the locally read `Int. J. Quantum Chem. 118, e25637 (2018)` (`rfwb/bibliography/Shahbazian_2018_RevisitingTheFoundationsOfQTAIM_IJQC.pdf`). Subsequent read-only re-checks additionally verified `ε` vs `ε_0` / `r_0` / `ε_{ijk}` disambiguation, manifest/SVG `aria-label` and `h2.js` `summary` path descriptions, and `replace_figures` SHA-256 matching, concluding with `# Verdict: PASS` and zero remaining defects.
- **Verdict:** **passed** (2026-12-06).


## 2026-12-07 audit correction (source correction; not a pass)

Finite ETO expansions are now described as approximating, rather than exactly satisfying, the nuclear cusp; the asserted link between basis sensitivity in heavier molecules and Born–Oppenheimer accuracy is withdrawn. This note records a source correction only and does not extend the prior independent review. The page remains in review.


## 2026-12-07 audit correction

The current article now states that the finite ETO expansions in the cited examples approximate, rather than exactly impose, the nuclear cusp. This matches the exact Kato condition and the basis-dependent residual slopes reported in `reviews/h2p-bo.md` and `reviews/hehp-bo.md`. The proposed link between non-nuclear-attractor sensitivity and the accuracy of the Born–Oppenheimer approximation is removed because the cited examples do not establish that inference. I also limited the final paragraph: adding finite-mass, field, moving-surface, or relativistic terms does not guarantee that any specified discrepancy disappears. These edits correct the flagged claims without adding new numerical results; the page's prior mathematics, citations, and H₂ diagrams remain covered by the earlier full-page review above.


**2026-12-07 re-review verdict:** passed for the audit corrections above. The finite-basis cusp wording is now approximate, the unsupported BO-accuracy inference is gone, and beyond-BO terms are no longer said to resolve discrepancies automatically. The existing full-page review remains applicable to the unchanged derivations, citations, and H₂ diagrams.

## Realignment (2026-12-11)

The 1.11.0 realignment tells every page of the site in the same four steps: the calculation supplies the fields; the action gives balance laws that hold for every region and does not choose the regions; the selector postulate (the electron number density J0 in the rest frame of the nuclei) fixes the atoms; the atomic properties, closure and L(Omega) among them, are reported as computed. This section records what changed on this page after the verdict above. That verdict applies to the earlier text.

- **Changes:** The opening (meta description, eyebrow, lede) now begins with a neutral question and states the four steps; the list of chapters is "The four steps"; one sentence of the callout "Why we call them Bader's atoms" says that the boundaries are zero-flux surfaces and that the principle applies to any region.
- Section 1 begins with the calculation and the action built for it; section 2 begins by saying that the region is arbitrary and that nothing in the action selects it; section 3 is new and moves the critical-point paragraph, the drawings and the hydrogen-molecule example under two paragraphs that define the selector, state the selector postulate, the determination theorem with its hypotheses and the limit set by the nuclear cusp, and state Bader's atoms as the same rule applied to the nonrelativistic density (the large-c limit of the basins is not proved); section 4 begins with closure and L(Omega) reported as computed.
- The paragraph on net flux and pointwise zero flux says that the action does not ask for zero flux on every patch, that the regional value of the Lagrangian does not choose the region (a constant added on a fixed region), and that the symmetric first-order matter Lagrangian density vanishes on solutions; two rhetorical questions became statements; one sentence on approximate wavefunctions was added to the equilibrium virial paragraph.
- **sha256:** before this realignment `7c94b92511e00df4ce1d31ce6aa1f1e9751962428f836c0898b0585cc1d54470`; after `789bf1363f1128a2fd148d10c5ee19f9f33332e2c5d5572044f06549e1404c25`.
- Self-checks before submission: the preview build reports 0 problems; no pinned drawing was edited; American spelling (an en_US and en_GB dictionary comparison and a stem search); no "wall"; no quotation; the numeric tokens that differ are labels only (the superscript 0 of J0, the 2 of H2 and the "3" of "section 3" in new sentences, and a number in the replaced list of chapters).
- Full review: see the next section. The page's status is left for the merge.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Reviewer:** the Wolfram AI (`LLMSynthesize` with model gpt-5-mini through Wolfram AI Access), a model of a different family from the page's author. It reads the inlined text of the package (the new page, the diff, the old page, the earlier record, the register, the Lean statements, the glossary and a guard report of mechanical checks), and its output is not infallible: each finding was judged and is listed below with its disposition.
- **Rounds:** 2. **Final verdict:** PASS (no blocking finding). **sha256 of the page the final round read:** `789bf1363f1128a2fd148d10c5ee19f9f33332e2c5d5572044f06549e1404c25`.
- **Findings and dispositions:**
  - Round 1, finding 1 (NOTE): the differing numeric tokens (0, 0 followed by a comma, 2, 3) are labels, superscripts and section numbers, not values; it proposed an explanatory remark in the page metadata. **No change.** The mechanical comparison is recorded here and in the package; a remark in the page metadata would add nothing for readers.
  - Round 1, finding 2 (NOTE): the references are standard and correctly cited as far as it could tell from memory; it suggested adding DOIs. **Rejected.** The page's convention is a provenance tag on each reference; the reviewer could not check a DOI, and a DOI typed from memory would add unverified data.
  - Round 1, finding 3 (NOTE): the statements on the action, the selector postulate and the determination theorem agree with the register, the Lean statements and the glossary; it proposed an optional sentence naming the Lean module. **Rejected.** The glossary entries that the page links give the statement in full and name the module; repeating a repository path in the page adds nothing.
  - Round 1, finding 4 (NOTE): the writing rules hold: the only body question is the opening, headings are plain, spelling is American. **No change.** Agrees with the mechanical checks.
  - Round 2, finding 1 (NOTE): it re-derived the regional identity and the step from zero flux on every patch to L = 0 and T = G = K, and found the displayed equations unchanged. **No change.** Confirmed.
  - Round 2, finding 2 (NOTE): the selector postulate and the determination theorem are stated with the strength and the hypotheses of the register and the Lean statements, with the cusp of a point nucleus named as outside them. **No change.** Confirmed.
  - Round 2, finding 3 (NOTE): the sentence "the symmetric first-order matter Lagrangian density vanishes on solutions" is the intended reference to the density that the Lean development defines; it proposed "symmetrised first-order Dirac Lagrangian density" and "every region where the Dirac equation holds has regional Lagrangian value zero" for precision. **Rejected.** The page already says "on solutions", which is the region where the Dirac equation holds; "matter" separates the density from the Maxwell field term, which the next clause of the page takes up; and "symmetric" is the adjective that the page uses for the same density on the page From L_BO to L_chem. The qualifier was added after round 1, as on the page From L_BO to L_chem, where the reviewer asked for it in each of three rounds and the Lean source supports it (Dirac.lean, diracLagrangian; Bridges.lean, lagrangian_zero_of_diracAt).
  - Round 2, finding 4 (NOTE): the numeric tokens that differ (0, 0 followed by a comma, 2, 3) are labels, not values. **No change.** Agrees with the mechanical comparison, which is unchanged since round 1.
  - Round 2, finding 5 (NOTE): the callout label "Why we call them Bader's atoms:" is plain but could read "Why we use the name Bader's atoms:". **Rejected.** Unchanged text of the earlier page, which is not a question and not a clever heading.
- The reviewer re-derived the regional identity (the surface term is the net flux of the density gradient; zero net flux gives L = 0 and G = K) and the statement about the first-order Dirac matter Lagrangian, and confirmed that the displayed equations and drawings are unchanged.
- Between the two rounds one word was added to the page: the sentence of section 3 on the Dirac matter Lagrangian density now says "symmetric first-order". The Lean definition of that density reads "symmetrised first-order Dirac Lagrangian density" (Dirac.lean), and the lemma that it vanishes on solutions (Bridges.lean, lagrangian_zero_of_diracAt) says the same; the Lean statements file of round 1 had the shorthand "first-order". Round 2 read the page with the qualifier and a file quoting the Lean definition and lemma.
- **What the reviewer could not check:** it cannot open links or run commands, so it did not follow links, build the page, open the drawings (elided in its package) or run the Lean proofs (it saw statement excerpts); it checks numbers only against the data in the package, which holds the page's own text and no archived calculations. The guard report supplied the mechanical checks (XML, build, links, spelling, joined words).
- **Gemini recheck:** after 2026-12-12 20:48 CST (the realignment added or changed mathematics on this page).
