# Independent Review: `h2p-laser` ("A laser that chooses the atom")

- **Page:** `tools/research/web/h2p-localize.html` (`slug: h2p-laser`)
- **Computation & Scene:** `tools/research/localize_h2p.py`, `build/papers/localize-h2p-sto-2026-11-30/scene-localize.json`, `agreement-localize.json`
- **Reviewed `rfwb` Commit:** `698e6b2`
- **Verdict:** **passed**

## 1. Derivations & Numerical Checks

- Re-derived coupled two-state ($\sigma_g, \sigma_u$) nuclear wavepacket Schrödinger dynamics on $R \in [0.6, 30.0]\text{ bohr}$, Bader left-basin projector $\hat{N}_L$ with off-diagonal coherence kernel $-q^{\mathrm{tr}}(R)$, Pontryagin costate gradient $\delta P_L/\delta F_{\mathrm{IR}}(t) = 2\,\mathrm{Im}\langle\chi(t)|\partial\hat{H}/\partial F|\psi(t)\rangle$ (verified against central finite differences to 6 digits), fixed-fluence sphere projection with peak cap $|F_{\mathrm{IR}}| \le 0.05\text{ a.u.}$, and equal-fluence ablation proving steering acts through $-R\,q^{\mathrm{tr}}(R)$ rather than intra-atomic dipoles (`agreement-localize.json` `pass: true`, `0.0` bohr).

## 2. Findings & Remediation (`698e6b2`)

- Stripped duplicate `<meta>` tags in `h2p-localize.html`, replaced unverified placeholders with verified citations (`Kling et al., Science 312, 246, 2006 [abstract]`, `Kosloff et al., Chem. Phys. 139, 201, 1989 [record]`, `Rabitz et al., Science 288, 824, 2000 [record]`, `Serban, Werschnik & Gross, Phys. Rev. A 71, 053810, 2005 [read]`), cleaned `#footer` worker count text, and rebuilt `scene-localize.json` cleanly at `698e6b2` without `(the maintainer: a fluence sweep)` or `6e28657-dirty`.

## Realignment (2026-12-11)

The page was realigned to the four-step message of release 1.11.0. This round changed names, terms and spelling only: American spelling (centre, colour, labelled, neighbour, tunnelling), and "atoms in molecules" (AIM) for "QTAIM" where it named the method. No claim, number, equation, opening or framing changed.

- Edits: 18 entries in the page's `edits` list in `site.json` (0 earlier, 18 new), applied to `tools/research/web/h2p-localize.html` of the research code (rfwb 5b9c3c4; source sha256 `41064856b906691bdced069dc5407a6a00fa0c08787f96becedc03b317d0b819`).
- Edits-list sha256 (compact JSON, UTF-8): `4ffd23930fbe491a22c00dee120e2523413b87ba6afb680b1d8c64341ffedab3`.
- Self-checks (2026-12-11): the preview build from the research source reports 0 problems; the page ran in jsdom before and after without a script error; no number in the rendered text changed; the join check (word or punctuation run into a following word or tag) found 0 new joins.
- Text that the edits cannot reach: strings that the page loads at run time from its scene data file(s) and from the shared scripts (`rfwb-views.js`, `toy-views.js`). Where those strings carry British spelling or "QTAIM", they are reported to the coordinator; the page text itself has none.
- Review: quick diff check: fresh Claude Sonnet 5.5 agent, low effort, 2026-12-11, PASS. A first run of this check on an earlier edit list failed: it found the typo "centerd", two visible strings not yet changed, and a rewording of a heading beyond a term. The typo and the strings were fixed and the heading left as it was; the check then passed.
