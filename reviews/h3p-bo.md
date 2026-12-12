# Independent Review: `h3p-bo` ("H₃⁺ within Born–Oppenheimer, in Explicitly Correlated Gaussians")

- **Page:** `tools/research/web/h3p-ecg.html` (`slug: h3p-bo`)
- **Computation & Scene:** `tools/research/ecg_h3p.py`, `tools/research/_ecg_h3p_fast.c`, `build/papers/h3p-ecg-2026-12-01/scene-h3p.json`, `gates.json`, `agreement-h3p.json`
- **Reviewed `rfwb` Commit:** `698e6b2` (data `ba40377`, gates `69e4f16`, scene `698e6b2`)
- **Verdict:** **passed**

## 1. Derivations, Topology, & Benchmarks Checked

1. **Symmetry-Projected Explicitly Correlated Gaussians (`D₃h` & `C₂v`):**
   - Verified 30-orbit `S₃`-barycentric floating ECG singlet wavefunction (`144` `D₃h` / `90` `C₂v` functions) across `D₃h` breathing ($R \in [1.20, 3.00]\text{ bohr}$) and `C₂v` opening ($\theta \in [60^\circ, 180^\circ]$ at $R_{\mathrm{leg}} = 1.65$ and $2.50\text{ bohr}$).
   - Gate 2 verified at $R = 1.65\text{ bohr}$: $E_{\mathrm{ECG}} = -1.343828\text{ Ha}$ within $+0.008\text{ mHa}$ of Cencek et al. (1998, $-1.3438356\text{ Ha}$, $99.46\%$ correlation energy recovered), variationally below `PySCF FCI / aug-cc-pVQZ`.
   - Gate 1 verified pointwise regional kinetic identity $|\tfrac{1}{4}\nabla^2\rho - (G - K)| \le 10^{-14}$ and analytic C17 derivatives vs central finite differences.
2. **Polyatomic Catastrophes (`R_umb` & `θ_cat`), 2c/3c Delocalization, & Local 3D IQA:**
   - Verified Thom symmetric `D₃h` elliptic umbilic $R_{\mathrm{umb}}$ (`(4,3,0,0)` central NNA $\to$ `(3,3,1,0)` ring graph, $0.35$–$0.56\text{ bohr}$ correlation shift vs RHF) and `C₂v` cubic fold scaling $|\Delta\rho|/(|\lambda_\parallel|d^2/6) \to 1$ (`Gate 5`).
   - Verified `2c` and `3c` cumulant delocalization indices $\delta(A,B)$ and $\Delta_3(1,2,3) = 6\kappa_3$ and natural-orbital domain overlaps.
   - Verified local 3D punctured-Maxwell `IQA` energies $E_{\mathrm{IQA}}^A$, raw closure $\sum_A E_{\mathrm{IQA}}^A - E_{\mathrm{ECG}}$, and Gauss–Green agreement between 3D volume $\Delta V_{\mathrm{surf}}^{\mathrm{vol}}$ and 2D ODE interatomic-surface flux $\Delta V_{\mathrm{surf}}^{\mathrm{IAS}}$ (`Gate 4`), plus `agreement-h3p.json` (`78/78` combinations `0.0` bohr).

## 2. Findings & Remediation (`698e6b2`)

- Stripped full `<!doctype html><html><head>...<body>` wrapper so `h3p-ecg.html` splits cleanly as a fragment.
- Removed all `Oviedo` / `Pendás IQA` / `Proper IQA` / `QTAIM IQA` comparison labels from both `h3p-ecg.html` and `scene-h3p.json`, presenting local 3D punctured-Maxwell energy simply as **`IQA`** ($E_{\mathrm{IQA}}^A$).
- Converted upstairs `BO` to downstairs `ℒ_BO`, removed prose `!`, fixed Popelier citation to *Theor. Chem. Acc.* **105**, 393 (2001) `[abstract]`, and updated neighbour links to `../h2p-bo/`, `../hehp-bo/`, and `../h4-explode/`.

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0. This round changed names, terms and spelling only: American spelling (centre, colour, labelled, neighbour, tunnelling), and "atoms in molecules" (AIM) for "QTAIM" where it named the method. No claim, number, equation, opening or framing changed.

- Edits: 19 entries in the page's `edits` list in `site.json` (2 earlier, 17 new), applied to `tools/research/web/h3p-ecg.html` of the research code (rfwb 5b9c3c4; source sha256 `901ef492a399d3fb38cd5a6c90e37ef7905f12bbf93f9f13a6f1f9457c56041c`).
- Edits-list sha256 (compact JSON, UTF-8): `2bfcfb346cb72e93895fdfc00ffb43e8dedbdd3c6c29d542c098c15225f79417`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: quick diff check: fresh Claude Sonnet 5.5 agent, low effort, 2026-12-11, PASS.
