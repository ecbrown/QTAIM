# Independent Review: `h2p-tunnelling` ("Tunnelling between atoms")

- **Page:** `tools/research/web/h2p-tunnel.html` (`slug: h2p-tunnelling`)
- **Computation & Scene:** `tools/research/tunnel_h2p.py`, `build/papers/tunnel-h2p-sto-2026-11-30/scene-tunnel.json`, `agreement-tunnel.json`
- **Reviewed `rfwb` Commit:** `698e6b2` (scene data `f56d108`)
- **Verdict:** **passed**

## 1. Derivations & Numerical Checks

- Re-derived two-state $\sigma_g/\sigma_u$ coherent superposition $\psi(t) = (\psi_g e^{-iE_g t} - \psi_u e^{-iE_u t})/\sqrt{2}$, left-basin population $N_L(t) = \tfrac{1}{2} + q^{\mathrm{tr}}\cos(\Delta E\,t)$, Green's-theorem midplane flux identity $q^{\mathrm{tr}}\Delta E = \tfrac{1}{2}\int_S \partial_z(\psi_g\psi_u)\,dS + \int_{\Omega_L}(\psi_g r_u - \psi_u r_g)$ (closing to $10^{-14}$), closed-form spheroidal classical turning surfaces $\mu^2 = \lambda^2 - (4/(R|E|))\lambda$ pinching off at $R^*$ ($\sigma_g$) and $R^*_u$ ($\sigma_u$), and `agreement-tunnel.json` (`pass: true`, `0.0` bohr).

## 2. Findings & Remediation (`698e6b2`)

- Fixed volume-integrated Lagrangian symbol `L = \int [...] d^3r` (replacing density symbol `\mathcal{L}`), converted upstairs `BO` to downstairs `ℒ_BO`, verified bibliographic citations (`Herring, Rev. Mod. Phys. 34, 631, 1962 [record]`, `Holstein, J. Phys. Chem. 56, 832, 1952 [record]`, `Tachibana, J. Chem. Phys. 115, 3497, 2001 [abstract]`, `Barth et al. 2009 [record]`, `Andrae et al. 2011 [abstract]`, `Bredtmann et al. 2015 [abstract]`, `Bader 1990 [read]`), and rewrote all neighbour links to relative slugs.

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0 (the calculation; the action and its balance laws; the selector and the atoms; the atomic properties). Content or framing changed: The section "Schwinger's variation over one atom" is now "The population balance of one atom": the action gives a population balance for any region, and the region is taken to be one atom. American spelling throughout (tunneling), AIM for QTAIM. After the first full review (below) one sentence of mathematics gained its hypotheses: the identity ∇²ρ = 4(V − E)ρ at a critical point now says "in a real stationary state" and "with ρ > 0" (at a node of ρ, ∇ψ is not zero and the identity does not hold).

- Edits: 29 entries in the page's `edits` list in `site.json` (2 earlier, 27 new), applied to `tools/research/web/h2p-tunnel.html` of the research code (rfwb 5b9c3c4; source sha256 `6faeebb81affc50f83cbf7946761f3cc4944f6ee0dca8346636dd267191fa7b1`).
- Edits-list sha256 (compact JSON, UTF-8): `e2a463090dea807c93a553fffb610ac9c32500742d1583fa0b20ccf28d6e9837`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins. The only digits added to the rendered text are the two zeros of "ρ > 0".
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: full review by the Wolfram AI (below). The page status is unchanged.

### Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

Rounds: 2. Final verdict: PASS (round 2), no blocking finding; DATA: all data available. The final round read `PAGE-new-built.html` (the page as built from the research source with the edits above), sha256 `ca5891c850c68853fed182445e1fc2882df8a0c4848de7638d1827a290981aa1`, and `PAGE-TEXT-new.txt` (its visible text after the scripts ran), sha256 `70659f1fc5685149deb03dce108bf7bb73863def1a7e432ae362812c12bb2391`. Round 1 read the page before the one edit made after review (page html sha256 996d88f339bfc467fcb69961f784be3b44d4d40189d8cefd6180870aa08f8b43, text sha256 f188611d80d0b3a825a2780a923ba215564fcc6f6ea06dd36425707d2366876b) and returned FAIL on one blocking finding. Round 2 read the edited page. Two submissions of round 2 returned a service error (HTTP 500) and are not counted; the third gave the review recorded here.

Findings and dispositions:
1. Round 1, blocking: the sentence "For one electron in a stationary state, ∇ψ = 0 wherever ∇ρ = 0, … So at every critical point of ρ: ∇²ρ = 4(V − E)ρ" has no hypothesis. The reviewer is right: the step from ∇ρ = 0 to ∇ψ = 0 needs a real state and ψ ≠ 0, and at a node of ρ (the midplane of the σu state) the identity fails. Applied, in the author's words and not in the reviewer's (which left the nodal case open): "For one electron in a real stationary state, ∇ψ = 0 wherever ∇ρ = 0 and ρ > 0, … So at every critical point of ρ with ρ > 0:". The sentence predates the realignment; the edit adds no number and no equation (the only digits added are the two zeros of "ρ > 0") and changes a mathematical statement, so the page is listed for the Gemini recheck. The two states on this page, σg and σu, are nondegenerate eigenstates of a real Hamiltonian and so are real.
2. Round 1, minor: the equation locator "Bader 1990, eq. 8.202"; the reviewer could not check it and proposed "section 8.3.2, eq. 8.202". Rejected: checked against the local copy of Bader 1990, equation (8.202), the population balance with its surface-velocity term, stands at the end of section 8.4.5 (p. 402), and the page cites it by number; section 8.3.2 would be wrong.
3. Round 1, minor: state the continuity equation before the balance law. Rejected: it would add an equation, and it would derive the balance from continuity where the new sentence, like the glossary entry on the principle of stationary action, has the action give the balance for any region.
4. Round 1, minor: the same missing hypothesis in the shorter clause. Resolved by the edit of the first finding.
5. Round 2, minor: the equation 8.202 could not be verified; add a bibliographic pointer or ISBN. Rejected: the equation was checked here (see above), and the realignment may not add a reference.
6. Round 2, minor: add full bibliographic lines with DOIs to the specialist references (Herring 1962; Holstein 1952; Tachibana 2001; Barth et al. 2009; Andrae et al. 2011; Bredtmann et al. 2015). Rejected: the references are the page's own, unchanged and reviewed earlier, and the realignment may not add or change a reference.

What the reviewer could not check: The bibliographic details of the cited works (volume, pages, DOIs), which the reviewer cannot look up; the running page, which it cannot execute (it relied on the data digest and the number map for the scene values: energies, transition charge, period, R*, the flux identity and the checks table); and the interactive plots. It confirmed the corrected identity, the population balance, the two-state formulas and the flux identity by derivation.

Gemini recheck: after 2026-12-12 20:48 CST. The edit stated the hypotheses of the critical-point identity (a real state, ρ > 0), and the page's population-balance sentence now says that the action gives the balance for any region. Please recheck the identity ∇²ρ = 4(V − E)ρ with its hypotheses, and that the midplane node of σu is not a counterexample.
