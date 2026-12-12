# Review history: `research-lagrangian-ga44`

- **Page:** `site/articles/research-lagrangian-ga44.html` (`slug: research-lagrangian-ga44`, section: `research`)
- **Independent Reviewer:** `f2578b93-c74f-41e4-b6d2-9d7199852fe7` (`Triple-Stack and Jensen GTO Reviewer`)
- **Historical verdict:** **passed with limited scope** for the recorded API algebra checks at the then-current source snapshot.
- **Current review state:** **in review**. The historical pass does not cover the regional-action, basin-integration, or physical-horizon claims audited below.

## 1. Historical verification record (limited scope)
1. **Neutral Split Signature & Faraday Square:** Verified $\mathcal{G}_{4+M_F,4+M_F,0\mid M_B,M_B}\cong \mathcal{G}_{4,4,0}\otimes\mathcal{G}_{M_F,M_F,0}\otimes\mathcal{W}_{M_B,M_B}$, West-Coast $(+1,-1,-1,-1,\,+1,-1,\,+1,+1)$ basis ($\dim = 256$), $\frac{1}{8\pi}F^2 = \mathcal{L}_{\text{EM}} + \frac{1}{4\pi}I_4(\mathbf{E}\cdot\mathbf{B})$ (`c_au = 1`, $\mathbf{B}\equiv c\mathbf{B}_{\text{au}}$), and spatial traction $P_{\mathbb{R}^3}[-(1/8\pi)F\mathbf{n}_A F]$ (`1.74e-18` and `3.47e-18` residuals vs `libqtaim.so.1.3.0`).
2. **MTH bilinears, Witt map, and conformal dipole fixture:** The recorded $\beta=\pi/2$ input was a constructed spinor fixture with $\sigma=0$ and $\omega=\Gamma_e=1.5625$; it did not test for an atomic horizon. The same historical run recorded the Witt commutator residual (`4.44e-16`) and conformal dipole-shift residual (`3.12e-17`) on the stated fixtures.
3. **Page and plugin checks:** The historical record reports the listed citations and provenance tags, `site/article.css` checks, `14×24×28` `dlopen` plugin parity (`−0.48911904 Ha` in both outputs), and zero XML/guardrail errors at that source snapshot. These checks did not establish an action derivation or regional physical result.

2026-12-04, typographic change only: the geometric algebra is now written 𝒢 (U+1D4A2) to distinguish it from the kinetic energy G; no mathematics, numbers, citations or verdicts changed.

2026-12-05, text corrected after this verdict (reviewed the same day, below): the electron density Γ_e as non-negative (zero exactly where the spinor vanishes), and the Klein-horizon statement limited to points with ρ₀ > 0, without the claim that the zero-flux surface never degenerates. `review.status` was not changed.

2026-12-05, further correction (reviewed the same day, below): zero flux is stated as a chosen wall condition rather than generated or selected by the action or the geometric calculus identity (title, description, summary card, section 4 and figure 1). `review.status` was not changed.

2026-12-05, independent review (`reviews/site-suite-2026-12-05.md`): the review checked the non-negative-density statement, the restricted Klein-horizon statement, and zero flux as a chosen wall condition. Its limited pass did not review the numbers against data, citations, or the page's other statements.


## 2026-12-07 source audit (not an independent pass)

The neutral split signature is a representation choice, and the table of fixture checks is historical. The plugin loader records the resolved Compton length in wavefunction metadata, while basin, IQA, and Maxwell integrations do not consume it. Separate API calls evaluate isolated erf-Coulomb and scalar POVM-weight routines; the listed fixture checks finite-kernel limits and one complementary pair of scalar weights, not a basin-level weighted partition. No per-atom IQA energy-closure claim is made. The page remains in review.

The current `src/qtaim_ga44_plugin.c` implements multivector products, the encoded 3×3 Witt/dyadic map and inverse, local Maxwell outputs from supplied E and B, MTH bilinears for a supplied spinor, Compton-parameter resolution and storage, isolated erf-Coulomb and scalar POVM-weight routines, and sector-plugin loading. Its GA44 operations do not implement a regional chemical action, its variation, Maxwell basin surface integration, or a regional stress/virial/force/Hessian derivation. The general QTAIM core has separate basin-analysis functionality; that does not turn these GA44 maps into action variations. The `qtaim_sector_plugin` callbacks supply sector data and metadata; they do not perform the proposed Fock/Weyl vacuum contraction.

The conventional Born–Oppenheimer identity in the article is stated separately from the GA44 API. It relates the integrated Lagrangian to density-gradient flux on a selected boundary. It does not make the zero-flux boundary an action-derived selector.

### Checks run for the current source snapshot

- `ctest --test-dir build -R '^stack2_wolfram_native$' --output-on-failure`: passed.
- `ctest --test-dir build -R '^stack1_c17_algorithms_and_crystals$' --output-on-failure`: failed later in the suite at `H2+ Zero-ODE IAS mirror=0 it=5 cos=2.58e-06 Q=0.500000 N=0.500000`. The executable's GA44 fixture block precedes this failure, but the full C test is not a pass.
- The Wolfram/C parity and closure checks remain implementation checks. No independent evidence in those tests validates the proposed regional action or basin-integrated Maxwell IQA.

## Realignment (2026-12-11)

- **Status:** full review done on 2026-12-11 by the Wolfram AI (section "Full review (2026-12-11)" below); Gemini recheck: not required (no mathematics added or changed). The realignment was made by Claude (Sonnet 5.5); the reviewer is an AI of a different family, not a human. The page status in `site.json` is left for the coordinator to set at the merge.
- **Page:** `site/articles/research-lagrangian-ga44.html`, sha256 `96e5a2f8df04dc41db4fe481646d75d5dc5bbb0380977c22d88cc799cb64e333`. Before the realignment (commit `56981f8`): `41e4fafa53d587f716f71f6f18780025069dcd438aa28b90839935e03c09cc7d`.
- **Class:** framing, because the opening is rewritten as one neutral question that places the page in the argument (the calculation supplies the fields; the action gives balance laws for every region; a selector, the selector postulate, chooses the atoms; the atomic properties follow). It is therefore not eligible for the quick diff check.
- **Changes:**
  - Opening: one neutral question (what the geometric-algebra operations of the library compute, and what they leave to the action and to the selector), then two sentences: the GA44 plugin acts on fields supplied by a calculation, derives no balance law for a region and chooses no region; in this project the regions come from a selector (the selector postulate). The scope sentences of the old opening follow, with `QTAIM regional laws` now `regional laws of atoms in molecules`.
  - Section 3: the `proposed relativistic basin selector` is now `the boundary of the J0 basins of the selector postulate, on which <n_A grad Gamma_e>_0 = 0` (zero flux alone does not determine an atom). The sentence that the plugin does not select or integrate that surface, and that no first-order action is shown to select it, is unchanged. In the figure the sentence `the zero-flux surface is an independent selector` is now `the surface comes from the selector, not from this API`.
  - Section 4: the boundary identity is described as holding after the interatomic surface has been selected, `here by the selector postulate for the electron density in its nonrelativistic form`; it is still not a regional action variation.
  - Terms: QTAIM became AIM or `of atoms in molecules` (title, heading, description, contents, section 4 heading and equation label, text, and the figure text `Regional QTAIM action` which is now `A regional action`). `QTAIM_HORIZON_AUTO` is a code identifier and stays.
  - References: quotation marks around eight article titles removed.
  - Two missing spaces before inline mathematics (introduced and corrected in the same session) are fixed.
- **Numbers:** One added index: the 0 of J0. (Method: the numeric tokens of the visible text, including formulas and figure text, of the base page and the new page were compared.)
- **Self-checks:** Preview build (`python3 tools/build_site.py --preview`) reports 0 problems; the source parses as XML (the build checks it and its list of forbidden terms). No raw backtick or mathvariant added, no exclamation mark added, every contents anchor resolves, and every link into the glossary (`#selector`, `#determination`) resolves. American spelling: none of the usual British forms left (`labelled`, `centre`, `towards`, `normalisation`). The visible text was read word by word against the base commit.
- **Independent review before the pause:** none was run for this page.
- **Pre-existing findings checked in a second round (2026-12-11), by computation where possible:** the computation is a Wolfram Language script with a small Clifford algebra in the library's basis (signature (+,-,-,-,+,-,+,+); Witt pairs w_i = (g_p + g_i)/sqrt(2), w^i = (g_p - g_i)/sqrt(2), from `src/qtaim_ga44_plugin.c`); the script and its output are kept by the author outside the repository.
  - **J0 wording (a request made on the review of the hub, applied here).** Finding: `the J0 surface of the selector postulate` reads as if zero flux alone defined the atom; the register and the determination theorem say that the atoms are the ascent basins of J0 and that pointwise zero flux does not determine them.
    - Check: read `lean/POSTULATES.md` (the selector postulate and its note on what the register shows not to determine an atom, including pointwise zero flux) and the statement of the determination theorem in `lean/QtaimProofs/SelectorDetermination.lean`.
    - Outcome: the wording had to change.
    - Change: section 3 says `the boundary of the J0 basins of the selector postulate, on which <n_A grad Gamma_e>_0 = 0`, as the hub does.
- **For the reviewer:**
  - The title and card in `site.json` still say `Schwinger-Bader open atoms` and no longer match the page title (see the coordinator's list).

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

- **Rounds:** 1. **Final verdict:** PASS. The final round read the page with sha256 `96e5a2f8df04dc41db4fe481646d75d5dc5bbb0380977c22d88cc799cb64e333`.
- **Reviewer:** an AI reviewer (gpt-5-mini through Wolfram AI Access, `LLMSynthesize`, run with the maintainer's driver `pagereview.wl`), a different model family from the author's and independent of the author. Not a human review. The inlined package: the page as it stood, the page before the realignment, the changes, the record before the realignment, the register of postulates, the determination theorem, the passed glossary, the page-specific sources, and the author's prompt (the message and the writing rules).
- **Could not check:** It cannot open links or run commands. It checks numbers only against the data inlined in the package, so numbers without data in the package (for example values from the archived runs outside this repository) were not checked; it does not see the cited sources, so citations were checked only as far as the model knows them; it does not build the Lean files or the site.
- **Round 1** (page sha256 `96e5a2f8df04dc41db4fe481646d75d5dc5bbb0380977c22d88cc799cb64e333`; verdict PASS):
  - Math check M1 to M10: every changed passage and the principal formulas were re-derived with no error: the nonnegativity of the electron density and its zero set, the Faraday-bivector split, the Maxwell stress as a sandwich product, the energy density, the polar factorization, J^0 >= rho_0, the identity G - K = (1/4) Laplacian of rho with the atomic Lagrangian L, the Witt bivector encoding and the Coulomb kernel limit. **Disposition:** No change.
  - A1 (non-blocking): quotes "The proposed relativistic basin selector postulate, on which <n_A grad Gamma_e>_0 = 0, is independent of sigma" as imprecise and offers a rewording of the selector sentence. **Disposition:** Rejected: that text is not on the page. It is assembled from the mechanically generated list of changed passages in the prompt, which mixed the old words ("proposed relativistic basin") into the new sentence. The page reads "The boundary of the J^0 basins of the selector postulate, on which <n_A grad Gamma_e>_0 = 0, is independent of sigma", which is what the reviewer's own line M1 quotes; the proposed replacement says the same. The list was corrected for the later reviews (exact new sentences).
  - A2 (non-blocking): add a sentence stating that the displacement argument for the full Dirac-Maxwell action needs E^2 - B^2 > 0 on the surface and is not yet machine-checked. **Disposition:** Rejected: the page makes no statement about stationarity under displacements and no impossibility claim; it says only that no first-order action is shown to select the surface, and it states that the API chooses no matter action. The status and conditions of the displacement argument are given once, on the hub page (section 3).
  - B1 to B3: the Faraday-bivector relation, the boundary identity of atoms in molecules and the polar factorization are correct as stated (informational). **Disposition:** No change.
  - C1 to C3: could not be verified from the package: the historical fixture checks against libqtaim v1.3.0 (they need the compiled library and Wolfram Language), the Lean proofs (no Lean run), and external citation metadata. **Disposition:** Not applicable: the page states that the fixture rows are historical and not current-version results; the other two are limits of the reviewer.
- **Gemini recheck:** not required under the maintainer's rule of 2026-12-11 (Gemini rechecks only pages with new mathematics and new pages): the realignment changed wording, names and labels, and added or changed no mathematics. The coordinator may still send the page.
