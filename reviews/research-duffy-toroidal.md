# Independent Review: `research-duffy-toroidal` ("Duffy-paneled elliptic toroidal quadrature and Runge-free product interpolation in C17")

- **Page:** `site/articles/research-duffy-toroidal.html` (`slug: research-duffy-toroidal`, section: `research`)
- **Independent Reviewer:** `b7b2004c-3d8d-4fb9-bb48-9a33337ab7c3` (`Research Papers Independent Reviewer`)
- **Verdict:** **passed** (all reviewer findings remediated and verified)

## 1. Derivations, Benchmarks, & Remediations Verified
1. **Toroidal Legendre & Subtracted Ring Kernels:** Distinguished batch toroidal Legendre $Q_{m-1/2}(\chi)$ forward/Miller backward recurrences in `_bo_eto_iqa_fast.c` from Lipschitz-subtracted 24-node Gauss–Legendre ring kernels in `rfwb_iqa.c`.
2. **Simplicial $\tau^3$ Duffy Operator & Product Upsampling:** Corrected simplicial Duffy Jacobian to $3L\tau^5$ (`_bo_eto_iqa_fast.c:625`), verified mode-independent $D_m$ contraction across $M = 71$ modes, stated $k_u, k_v \le 24$ for exact moment conservation on $3\times 12$ GL12 subgrids, and verified $4{,}700\times$ reduction ($1.20\times 10^{-2} \to 2.56\times 10^{-6}\text{ Ha}$) on compressed $R = 1.00\text{ bohr}$ $\mathrm{H_2^+}$.
3. **123-Point $\mathrm{H_2^+}$ & 86-Point $\mathrm{HeH^+}$ Closure:** Verified $\le 7.65\times 10^{-10}\text{ Ha}$ on $\mathrm{H_2^+}$ and $1.90\times 10^{-6}\text{ Ha}$ at $R_e$ ($\le 6.99\times 10^{-7}\text{ Ha}$ on $\Omega_{\mathrm{H}}$, $\le 2.74\times 10^{-5}\text{ Ha}$ across $R \in [1.20, 3.00]$, $\le 3.88\times 10^{-5}\text{ Ha}$ across all 86 geometries) on Full-CI $\mathrm{HeH^+}$ using $V_{\mathrm{pot}}(\Omega_A)$. Strict `ElementTree` XML check passed (`0` errors).

## 2026-12-07 audit correction

The section 4 summary was corrected after the site audit flagged a category error. The reported H₂⁺ and HeH⁺ quantities are Green's-theorem bridge residuals between the 3D basin and 6D pair-integral expressions; they are not total-energy errors. I checked the retained bridge values and the separate HeH⁺ energy discrepancy against the already reviewed study records `reviews/h2p-bo.md` and `reviews/hehp-bo.md` (without rerunning those calculations). The HeH⁺ record reports a maximum energy difference of $4.68\times10^{-4}\text{ Ha}$ from its cited reference data and a maximum bridge residual of $3.88\times10^{-5}\text{ Ha}$. The page now withdraws the claims of microhartree energy accuracy and general retirement of 6D integration for polyatomic systems. The narrowed diatomic comparison remains passed; the residuals are stated as consistency checks only.

## Realignment (2026-12-11)

- **Status:** full review pending: Gemini, after 2026-12-12 20:48 CST. The realignment was made by Claude (Sonnet 5.5) and has had no independent review. The page status in `site.json` is left for the coordinator to set at the merge.
- **Earlier status:** This page had status passed before the realignment (verdict at the top of this record). Whether the realigned wording keeps that status is for the full review; the coordinator sets the status at the merge.
- **Page:** `site/articles/research-duffy-toroidal.html`, sha256 `44be6d5abd612274d40ecd57a5f0b22380cc6983343ceb0555d8fcd1c072224d`. Before the realignment (commit `56981f8`): `79bf72a02d04498287e20b6385110b1a25108be13bbb603a24ae9d886151b04b`.
- **Class:** framing, because the opening is rewritten as one neutral question that places the page in the argument (the calculation supplies the fields; the action gives balance laws for every region; a selector, the selector postulate, chooses the atoms; the atomic properties follow). It is therefore not eligible for the quick diff check.
- **Changes:**
  - Opening: one neutral question (which quadrature evaluates the six-dimensional Coulomb and cumulant pair integrals of the IQA model accurately enough to check its local three-dimensional expression), then one sentence: the atoms are the zero-flux basins of the density, the atomic energies are integrals over them, and the page concerns the numerical integration. `Here we document` became `This page documents`.
  - Terms: QTAIM became AIM (title suffix and footer).
- **Numbers:** None added or changed. (Method: the numeric tokens of the visible text, including formulas and figure text, of the base page and the new page were compared.)
- **Self-checks:** Preview build (`python3 tools/build_site.py --preview`) reports 0 problems; the source parses as XML (the build checks it and its list of forbidden terms). No raw backtick or mathvariant added, no exclamation mark added, every contents anchor resolves, and every link into the glossary (`#selector`, `#determination`) resolves. American spelling: none of the usual British forms left (`labelled`, `centre`, `towards`, `normalisation`). The visible text was read word by word against the base commit.
- **Independent review before the pause:** none was run for this page.
- **For the reviewer:**
  - The new first sentence; the narrowed scope of section 4 (bridge residuals, not total-energy errors) is unchanged.
