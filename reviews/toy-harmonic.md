# Independent Review: `toy-harmonic` ("Harmonic and double well")

- **Page:** `tools/research/web/toy-harmonic.html` (`slug: toy-harmonic`)
- **Computation & Scene:** `tools/research/toys_1d.py`, `build/papers/toys-2026-11-30/scene-harmonic.json`, `agreement-harmonic.json`
- **Reviewed `rfwb` Commit:** `698e6b2` (scene data `ec305e3`)
- **Verdict:** **passed**

## 1. Derivations & Numerical Checks

- Verified exact parabolic-cylinder levels against 120-node Chebyshev spectral elements, exact single-well polarizability $\alpha(\omega) = 1/(\omega_0^2 - \omega^2)$ with rigid Kohn translation $\rho_1 = -\rho_0'/(\omega_0^2 - \omega^2)$ (pure intra-basin polarization, zero inter-basin charge transfer), double-well charge-resonance pole at the tunnelling splitting $\Delta$, boundary identity $\rho''(0) = 4(V(0) - E_0)\rho(0)$, and `agreement-harmonic.json` (`pass: true`).

## 2. Findings & Remediation (`698e6b2`)

- Added verified citations (`Laidig & Bader, J. Chem. Phys. 93, 7213, 1990 [abstract]`, `Keith in Matta & Boyd 2007, ch. 3 [read]`, `Kohn, Phys. Rev. 123, 1242, 1961 [record]`) and relative link `../h2p-omega/`.

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0. This round changed names, terms and spelling only: American spelling (centre, colour, labelled, neighbour, tunnelling), and "atoms in molecules" (AIM) for "QTAIM" where it named the method. No claim, number, equation, opening or framing changed.

- Edits: 4 entries in the page's `edits` list in `site.json` (0 earlier, 4 new), applied to `tools/research/web/toy-harmonic.html` of the research code (rfwb 5b9c3c4; source sha256 `e64b0cd61d40cb284f84c2553bfeb46e2268dceb781303b2beaab254be6f5914`).
- Edits-list sha256 (compact JSON, UTF-8): `c94ff73ee30f80db4a85699e5073769421577c2ccf1a87cdd8ae00226f45ca3e`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: quick diff check: fresh Claude Sonnet 5.5 agent, low effort, 2026-12-11, PASS.
