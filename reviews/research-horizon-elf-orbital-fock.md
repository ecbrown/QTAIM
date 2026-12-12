# Independent Review Record: `research-horizon-elf-orbital-fock`

- **Slug:** `research-horizon-elf-orbital-fock`
- **Source:** `site/articles/research-horizon-elf-orbital-fock.html`
- **Reviewer:** Independent read-only subagent `f2578b93-c74f-41e4-b6d2-9d7199852fe7` (`Triple-Stack and Jensen GTO Reviewer`)
- **Final Verdict:** `PASS` (two-pass audit; all Pass-1 findings remediated and verified in Pass 2)

## Scope Verified
1. **Physics, `{dyadic, G}` Algebra, & Numerical Ground-Truth (`H2+`, `HD+`, `H2`, `Li2`, `B2-`):**
   - Verified identical Pauli kinetic excess collapse $D(\mathbf{r}) \equiv 0 \implies \mathrm{ELF}(\mathbf{r}) \equiv 1$ (`0` dividing surfaces) on 14-digit prolate-spheroidal $\mathrm{H}_2^+$ ($E_{1\sigma_g} = -0.60263421449490\;\mathrm{Ha}$, $|D|_{\max} = 3.47\times 10^{-18}$), $\mathrm{HD}^+$, and singlet `RHF/6-31G*` $\mathrm{H}_2$, plus non-nuclear central slab formation ($\mathrm{ELF}(0) = 0.9916$, $|z| < 1.1442\;\mathrm{bohr}$, $N = 0.6964\,e^-$, $L = K - G = +0.01766\;\mathrm{Ha} \neq 0$) on `RHF/6-31G*` $\mathrm{Li}_2$ ($R = 5.051\;\mathrm{bohr}$).
   - Verified exact $\mathfrak{osp}(2M_F\mid 2M_B)$ Witt contraction Hermiticity $G_O(\Omega_A) - K_O(\Omega_A) = \frac{1}{4}\oint_{\partial\Omega_A} \nabla\operatorname{Tr}(O\rho_1)\cdot\mathbf{n}_A\,dS$ for positive-semidefinite $O \succeq 0$ on polarized open-shell $\mathrm{B}_2^-$ ($\partial_z\rho_\alpha = +1.2387\times 10^{-3} = -\partial_z\rho_\beta$ across $z_{\mathrm{BCP}} = +0.29086\;\mathrm{bohr}$, $z_{\mathrm{BCP},\alpha} = +0.18672\;\mathrm{bohr}$) and stretched `FCI/6-31G*` $\mathrm{H}_2$ ($R = 4.0\;\mathrm{bohr}$, $n_1 = 1.47975$, $n_2 = 0.52015$, $N_u = 0.76989$, Green residual $0.0$).
2. **Pass-1 Remediations Applied & Confirmed in Pass 2:**
   - Updated `Burnus, Marques, and Gross (2005)` provenance tag to `[record]` and aligned the provenance header note on lines 92–95.
3. **MathML Core, SVG, & Site Guardrails:**
   - `80/80` `<math>` blocks, `1/1` `<svg>` diagram, and the full HTML fragment parse cleanly under `xml.etree.ElementTree`; `0` `mathvariant="bold"`, `0` `var(--` inside `<svg>`, `0` upstairs `BO`, `0` `!`, `0` raw backticks, `0` broken links, and `0` forbidden terms.

2026-12-04, typographic change only: the geometric algebra is now written 𝒢 (U+1D4A2) to distinguish it from the kinetic energy G; no mathematics, numbers, citations or verdicts changed.

2026-12-05, notices only: two items were added to the page's audit notices after the horizon re-check (reviews/site-horizons-recheck-2026-12-05.md): the Li2 slab values and the B2- values are wrong or refer to an unstable solution. The page text, numbers and citations were not changed and are not re-reviewed here.


## 2026-12-07 audit correction (source correction; not a pass)

The Li₂ slab and B₂⁻ spin-surface numerical examples are withdrawn, including their population, kinetic-energy, and Hermiticity conclusions. The formal ELF identity and channel-specific algebraic statement remain scoped separately. This source correction is not a new independent pass; the page remains in review.

## Realignment (2026-12-11)

**Full review: Wolfram AI, in the section "Full review (2026-12-11)" below.** The maintainer approved it on 2026-12-11 in place of the earlier plan to wait for Gemini; Codex ran out of quota on 2026-12-11 and returns at 2026-12-18 22:23; where a Codex review was run before that, it is recorded in a section of this record. The verdict and the status recorded above this section refer to the page before this realignment. The status is left for the coordinator to set at merge.

Changes: The opening is a neutral question (whether the localization function, the localized orbital locator or the Laplacian-zero surfaces can replace the zero-flux surface as the boundary of an atom); the answer states that they are not the selector field, that a channel density taken as a candidate selector field for its own channel obeys the kinetic identity on its own zero-flux surfaces, and that neither replaces the atoms of the selector postulate. The title, h1, description and section 2 heading say "channel-specific zero-flux surfaces" where they said "Witt horizons" and "Exact Tier-II replacement". "Total blindness" and "cannot even tell" became plain statements; "RHF" is spelled out; the section 2 paragraph no longer "wants to partition" a channel but takes the channel density as a candidate selector field for that channel; the regions of section 2 are said not to be the atoms of the selector postulate. A caption explains the figure's labels Tier III and Tier II. The series label "Deep-Dive II" is now "Part II" (eyebrow and footer links), and the footer links follow the new titles. Unchanged by the realignment as first made: every number, equation and citation. The registered figure is unchanged, so its labels "Tier III", "Tier II", "Exact Witt Subspaces" and "QTAIM basin" remain. The edits that the reviews recorded below led to followed this realignment and are listed there with their dispositions; the comparison with the page at 56981f8 in the first bullet below is made on the final page.

- **Author's self-checks (not a review):** the page parses as XML; the preview build reports 0 problems; a word diff against the page at 56981f8; a scan for British spellings and forbidden strings. Comparison with the page at 56981f8: numeric tokens removed: {'0': 1, '2': 1, '4': 1}; numeric tokens added:   {'1': 2}; <svg> spans: identical (1); <script> spans: identical (0); <style> spans: identical (0); <code> spans: identical (8); <math> spans: identical (45); XML parse: ok; forbidden strings: none.
- **sha256 of the realigned page:** `f347a2224c02d04943fdfdbe14dbbc889f262c00a44a3f56f48fecefd9e87081`.
- **Review package (page, diff, sources, prompt, runner), ready to run; session scratch, not durable:** `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/package/research-horizon-elf-orbital-fock/`.
- **For site.json (the coordinator owns it):** Title: "Formal ELF identity and channel-specific zero-flux surfaces; Li₂ and B₂⁻ examples withdrawn". Card unchanged. The figure (site/figures/research-horizon-elf-orbital-fock) needs a new TikZ source with plain labels.

## Full review (2026-12-11): Wolfram AI, gpt-5-mini through Wolfram AI Access (LLMSynthesize)

**Rounds: 1. Final verdict: PASS.** Round 1 reported no blocking finding. The status is left for the coordinator to set at merge.

The final round read the page with sha256 `f347a2224c02d04943fdfdbe14dbbc889f262c00a44a3f56f48fecefd9e87081`: its text with the large SVG blocks replaced by markers (as `new-page.html`, sha256 `878308a6641482b105a6238274bbaec2b432d4fc11b433988a59be1e43e83651`), the word diff against the page at 56981f8, the site rules, the glossary, the register of postulates, the determination theorem, the standards table, the page's earlier review record and the text of the pages it links to. The review outputs are in session scratch, not durable: `/tmp/claude-1000/s/320624983926/scratchpad/a94f0d57bf5cb4bcf/wlai-out/`. The final round used prompt version 1 (the first prompt; item 7, that what the package lacks is a limit of the review and not a finding against the page, was added for later runs). The only round ran under the first prompt.

Findings and dispositions:

- **Round 1: PASS.**
  1. ADVISORY. The page names wolfram/InterrogateHorizonsLChem.wls as the symbolic check; the file is not in the review package, so say so on the page. *Disposition:* Rejected. The script is in the repository (wolfram/InterrogateHorizonsLChem.wls, 4475 bytes); the realignment did not touch the sentence; a public page does not mention a review package.
  2. ADVISORY. Mark the H2+ and HD+ numbers (|D|max = 3.47e-18 at R = 2.00 bohr) as "reported" because the raw data are not in the package. *Disposition:* Rejected. The numbers are unchanged by the realignment and carry their provenance on the page; the missing raw data is a limit of the review, listed below, not a fault of the page.
  3. ADVISORY. Same for the stretched H2 numbers (occupations, N_u, Hermiticity error), with a note that the raw outputs are not in the package. *Disposition:* Rejected, for the same reason. The realignment changed no number.

What the reviewer could not check: it cannot open links or run commands, and it checks numbers only against the data in the package. Its own list for the final round:
- The symbolic verification file wolfram/InterrogateHorizonsLChem.wls referred to on the page: not present in the inlined package, so I could not inspect or re-run that verification. The page's claim of "verified symbolically in wolfram/InterrogateHorizonsLChem.wls" therefore could not be checked.
- Numerical wavefunction and postprocessing data underlying the page's reported numerical values (examples on the page): Reason: the review package does not include the raw computation outputs (wavefunction files, numerical integration logs, or the Wolfram / script files needed to reproduce the qua...
- Any external code referenced but not included (for example the Wolfram script above) or any external archived computation (the record.md notes post-hoc rechecks and archived scripts outside this repository); those cannot be opened from this package.

The reviewer's own account of what it checked in the final round (reported as given; the author did not verify it):
- Mathematics: The core algebraic identities stated on the page were re-derived from the inlined text. In particular, for a real single-orbital density ρ = N|φ|^2 (N = 1 or 2, φ real) the calculation τ = (N/2)|∇φ|^2 and τ_W = |∇ρ|^2/(8ρ) give τ − τ_W ≡ 0, hence ELF ≡ 1;
- Numbers: Numbers appearing on the page are consistent with the project's record.md and with the diff; however the underlying computational data needed to independently reproduce those numeric values are not included in the review package (see B).
- Citations and links: Internal glossary anchor ../glossary/#selector exists in glossary-text.html and supports the page's statements about the selector postulate;
- Writing rules: The page's opening is a neutral question; American English spelling is used; the page avoids claiming that the action defines the atoms and instead refers to the selector postulate in accordance with the register and glossary.
- Message fit: The page adheres to the site's message: it treats ELF/LOL/Laplacian as orbital indicators only, asserts that the selector postulate (J^0 in the nuclear rest frame, ρ in the nonrelativistic limit) defines atoms, and reports that channel-specific zero-flux surfaces satisfy kinet...

Run of the final round: Run 2026-12-11T19:42:20 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 75 s.

## Cross-page sweep (2026-12-12), item 6: the Clifford cell of the Fock-subspace channel

- **Finding carried over:** the hub's second Codex round (`reviews/research-lchem-subsystem-horizons.md`, round 2, finding B1) showed that the cell of row 6 "ρ_O = ⟨Ψ̃ B_O Ψ⟩₀ with B_O = Σ O_pq f_p† f_q" does not depend on the occupations: by reversion the scalar part of Ψ̃ B Ψ vanishes for a bivector B, and the scalar-plus-bivector definition does not restore the dependence. The hub's cell was corrected on 2026-12-11. Section 2 of this page carried the same cell and the same zero-flux expression, and had not been corrected.
- **Changed in the page (section 2, the two-column display):** the second column now reads ρ_O(r) = φ†(r) A φ(r) with A = (γO + Oγ)/2, and the zero-flux condition ⟨n∇ρ_O⟩₀ = 0, as in row 6 of the hub; the implication G_O − K_O = ¼∇²ρ_O is unchanged. The column label "osp(2M_F | 2M_B) Witt Expectation" no longer describes the cell and is now "Scalar Part of the Normal Gradient". A short paragraph after the display defines φ(r) (the orbital vector) and O (a constant Hermitian matrix) and states that the scalar part ⟨n∇ρ_O⟩₀ is n·∇ρ_O. The first column, the lead-in (which already restricts O to an operator whose symmetrized product with γ is positive semidefinite), the figure and every number are unchanged.
- **Other pages:** no other page carries the expectation ⟨Ψ̃ B_O Ψ⟩₀ or the sum Σ O_pq f_p† f_q (searched in `site/articles`, `site/figures`, `site/shared` and `site.json`).
- **Review:** these edits are read by a focused pass (the section "Focused read of the sweep commits (2026-12-12)" below). The status in `site.json` is not changed.

## Focused read of the sweep commits (2026-12-12)

- **Reader:** Wolfram AI, gpt-5.4 through Wolfram AI Access (LLMSynthesize, review server, Wolfram Language 15.0.1), 2026-12-12; one package for each group of sweeps. Packages and reports: `build/review-packages/sweep-2026-12-12/` (git-ignored; folders `round1` to `round4`, `reports`). No package carried a personal name, an e-mail address, a home path, the approvals file or `STATE.md` (scan: 0 hits). Codex was not called (quota until 2026-12-18 22:23).
- **Scope:** the change of each sweep in its context (word-level difference of the page text), the passages of the whole site on the same subject (coverage lists), and the rule the change must meet. This is not a full read of the page: the earlier reads in this record stand for the text that these changes did not touch. A round counts as read only for the text of its package.
- **Commits read:** 58b6582 (sweep 6).
- **Rounds and findings:**
  - **Package P3 (sweep 6), rounds 1 and 2: CONFIRMED.** The Clifford cell of the Fock-subspace channel (ρ_O = φ†Aφ with A = (γO + Oγ)/2, and ⟨n∇ρ_O⟩₀ = 0) agrees with row 6 of the hub, and the column label and the defining paragraph are consistent with it. The page was not changed after round 2, so round 3 did not read it. The advisory on the symbolic check named in a sentence of this page (`wolfram/InterrogateHorizonsLChem.wls`) needed no change; the file exists in the repository and the reader could not open it.
- **Final state:** no blocking finding is open on the text that these commits changed, apart from the follow-up wording after the proof-status read where it is named above, which was not read again. The status in `site.json` follows the table that the maintainer accepted (`reviews/site-merge-2026-12-12.md`).
- **sha256 of the page after the last commit read:** `6625bf1e12f486a31a8cc1481c44a92f808fb15cb0ba15daa49ad7568a7e4b44`.
- **sha256 of the prompt of each round:** P3: `a6fe35e34836f7ca8e9c7399f7d3363962d487a59e711b051543c3facba8cc33`, `78810e7a5fb8875bec9096e1e9eb4b528c47e63a905b8d10d0426c26e13ad557`, `fa80373d1644bf7a29fc277dffcd789c001761bb54fa4b6fcc298a233f3cb7c0`.
- **Could not check:** The reader could not run code, open links or read files that the package did not inline. The reader could not open `wolfram/InterrogateHorizonsLChem.wls`, Lean files or other repository files that the package did not inline.
