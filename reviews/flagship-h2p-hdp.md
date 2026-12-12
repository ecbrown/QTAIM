# Scientific review of the H₂⁺ and HD⁺ flagship pilot

Review date 2026-12-08. Scope is the frozen 1.9.0 projected pilot on the
bounded moving electron-marginal patch.

## Mathematics

The two-argument Dirac identity was independently re-derived with
\(q=(i\partial_t-H)\psi\) and \(q_w=(i\partial_t-H)w\).
Hermiticity of the multiplication terms and the first-order differential
kinetic term give the real polarized density and current and the source
\(\operatorname{Im}(w^\dagger q+\psi^\dagger q_w)\). For
\(w=-i\partial_z\psi\) the product rule gives
\([p_z,H]\psi=-i(\partial_z V)\psi\) and the force
\(-\rho\partial_z V\). The moving-domain integration supplies a signed
surface term \(-v_nf\) alongside the outward current. Replacing the
spectral action with the spatial Dirac operator changes the momentum
source by \(-\operatorname{Im}(w^\dagger D+\psi^\dagger p_zD)\), where
\(D=H_{\rm spatial}\psi-H_{\rm spectral}\psi\).

## Numerical record

The release archive preserves both seven-site, twelve-spinor, three-level
states and their link matrices, along with signed cap and face ledgers.
The charge raw balances are \(-7.81192\times10^{-5}\) and
\(-7.89218\times10^{-5}\) electrons on the eight-panel rule. With the
spectral equation source the two charge remainders are
\(-6.10\times10^{-10}\) and \(-5.74\times10^{-10}\) electron.
The spectral clamped energy source leaves \(-3.23\times10^{-11}\)
and \(-1.53\times10^{-11}\) hartree. The twelve-panel H₂⁺ axial
remainder with the spatial operator is \(-1.99\times10^{-10}\) atomic
units. For HD⁺ the sixteen-panel spatial correction is
\(-4.69846\times10^{-8}\) atomic units and the remaining axial
balance is \(+2.81\times10^{-10}\). The accumulated Cauchy–Schwarz
value is a quadrature-sampled bound.

From the archived ordinary top currents and top sweeps, the fractions
\(F_{\rm sweep}/(F_{\rm ordinary}+F_{\rm sweep})\) are 0.34640265
and 0.34752386. Subtracting the sweep from each full balance, with
the cap, current, and source integrals retained, gives charge
remainders of \(-0.00398019\) and \(-0.00395060\) electron.

The separate sparse Cayley replayer propagates both frozen projected
operators for 4,000 steps. It reproduces the archived complex coefficients
at 26 checkpoints per ion within \(1.60\times10^{-13}\) and reassembles
the archived regional ledgers from cap and face terms. Source hashes,
effective operators, and sampled quadrature reports are included in the
[release archive](../site/assets/flagship-h2p-hdp/aim-flagship-pilot-h2plus-hdplus.tar.gz).

## Prior art and claim boundary

The [MC-QTAIM reference](https://arxiv.org/pdf/2204.09604#page=18)
defines the inversely mass-scaled sum over the one-particle densities.
The [relativistic AIM reference](https://pubmed.ncbi.nlm.nih.gov/40626476/)
addresses relativistic basin definitions. This pilot compares driven
electron-marginal moving regions in a separate finite model. The measured
momentum is clamped canonical momentum and the reported transverse
Maxwell check is mode-specific. The claims are limited to the directed
nuclear coordinate, one retained mode, and short patch. Box occupation
is a finite-basis diagnostic. Asymptotic channels and the complete moving
action are assigned to flagship-followup.


---

## Realignment (2026-12-11)

- **Scope:** the page is realigned to the 1.11.0 message. It names the field of the partition (the relativistic electron marginal Γe = ψ†ψ, the electron number density J⁰ of the selector postulate, in the directed molecular frame of the model) and says that the ledger is a balance law for any region whose boundary moves regularly, so that the selector field and not the balance law gives the region. It does not claim that the moving patch is an atom in the sense of the determination theorem, because the nuclear separation is a quantum coordinate and the choice of frame for moving nuclei is not settled.
- **Classification:** content and framing (one added paragraph, two changed sentences, three changed section headings).
- **Baseline:** `sha256: 538c2516dbccc574e456445d0a62a8b02ed7b1ac29ce9fce178b46ab48a73572` (the page at commit 56981f8).
- **New page:** `site/articles/flagship-h2p-hdp.html`, `sha256: ddcbb189aa71f768f59c84d35437bd08a92ee918552e7b0d03d5a9f18332a7ff`.
- **Review:** full review pending: Gemini, after 2026-12-12 20:48 CST. Reviewer: none yet (Codex is unavailable until 2026-12-16). The status in `site.json` is for the coordinator to set at merge.
- **Author's checks (not independent):** the page parses under `xml.etree.ElementTree`; `python3 tools/build_site.py --preview` reports 0 problems; the numeric tokens of the visible text are identical before and after (123 each); the join check found 0 joins. The page has no Pauli surface, so the coordinator's note on the Pauli and Gordon surfaces needs no change here.

### Codes and their names

The page uses no lettered surface or postulate code, so no code is renamed.

### Changes

- "At each time, the pilot selects the instantaneous top surface from the electron-marginal zero-flux condition" becomes "takes the instantaneous top surface from the zero-flux condition of the electron marginal, the selector field".
- "The spatial partition uses the relativistic electron marginal Γe = ψ†ψ" gains ", the electron number density J⁰ of the selector postulate, taken in the directed molecular frame of the model".
- A paragraph after the ledger: the ledger holds for any region whose boundary moves regularly, so it does not choose the region; the selector field does; the patch is the region this selector gives in the directed frame of the model, and the page does not claim that it is an atom in the sense of the determination theorem.
- Headings and the section list: "Two ions, one matched protocol" becomes "The two ions and the matched protocol"; "From an axial point to a moving region" becomes "The moving surface and its balance law"; "flagship-followup" becomes "Planned follow-up" (the anchors are unchanged).

### Open items

- `site.json` carries this page's card, which speaks of a "reproducibility-first paired pilot"; the phrase is a slogan under the writing rules. The author proposes a replacement in the report to the coordinator.
