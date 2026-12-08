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
