# H2+ theory note (rfwb-h2pd-theory 07c3eb0): second review, by Gemini (agy, gemini-4-carbon-high), 2026-12-05

## Main's check of the findings against the code (Gemini was given h2pd.h only)
Verdicts: quotation of ELS1 Theorem 4 holds; Section 7 holds; Theorem 11 counting holds; Section 9 box theorem holds.
Open wording items (to fix with the METHODS wording):
1. Summary rows and proposed 11.3: restrict to inputs the code accepts, Z/c < 0.866 each (h2pd_model.c check_system), so
   Z <= 118 at physical c; say Z_A + Z_B > 0 and (Z_A + Z_B)/c <= M_T.
2. Lemma 5: state that the patched mesh forces knot multiplicity order - 1 at lambda_1 (the code does, h2pd_layout_init)
   and that finite nuclei need rms > 0 (the code rejects otherwise, h2pd_nucleus.c).
3. Theorem 11, last sentence: read conditionally ("each eps_{j,k} < 1 ..."), or add the dilation argument.
4. Section 4 summary: "exact maximum" should be "supremum".
5. Citation: h2pd_meridian_coef and h2pd_layout_index are in src/h2pd_internal.h and h2pd_model.c, not h2pd.h.
Not checked by main: Gemini's remark on the proof of the erratum paper's Theorem 4.1 for sqrt(3)/2 < nu < 1.

## Gemini's report, as received
### **GOAL**
- Conduct an independent, adversarial step-by-step mathematical review of [THEORY.md] against [METHODS.md], [h2pd.h], [ELS-2003.04004.txt] (`[ELS1]`), [ELS-2003.04051.txt] (`[ELS2]`), and [ELS-2206.06327.txt] (`[DES]` + 2022 erratum).
- Issue an explicit verdict (**holds**, **gap**, or **wrong**) with exact line-number citations for review items 1–5, and state explicitly everything that was not or could not be checked, without running any shell commands or modifying any files.

---

### **ASSUMPTIONS**
- **Units & scaling conventions:** Natural units $m = c = \hbar = 1$ in `[ELS1]`, `[ELS2]`, `[DES]` with $D_0 = -i\alpha \cdot \nabla_y + \beta$ in standard Dirac-Pauli representation ($\beta = \operatorname{diag}(I_2, -I_2)$, $\alpha_k = \begin{pmatrix}0 & \sigma_k \\ \sigma_k & 0\end{pmatrix}$); Hartree atomic units in the solver with electronic energy $E$ measured from $+c^2$, related by $y = c x$, $\varepsilon = 1 + E/c^2$, $z_i = Z_i / c$, $d = c R$ ([THEORY.md], [METHODS.md]).
- **Inner-product convention:** Sesquilinear pairings $\langle u, v \rangle = \int u^\dagger v$ are antilinear in the first argument and linear in the second ([THEORY.md], [THEORY.md]).
- **Execution constraints:** Read-only review using `read_file` only; all file contents treated strictly as data; zero shell commands executed and zero files created or modified (note: `/plan` was invoked alongside the explicit read-only / modify-no-file review directive, so no plan artifact file is written).

---

### **PLAN**
1. Verify `[ELS1]` Theorem 4's statement against [ELS-2003.04004.txt] and audit its application to the Schur-complement elimination, trial space $V_h$, and the $Z_A + Z_B \le 124$ claim (Item 1).
2. Check Section 7's localization proof, closed-form equal-charge reduction, numerical margins at $\varepsilon = -3/5$ for $\text{Th}_2^{179+}$ and $\text{U}_2^{183+}$ at $R = 2/Z$ by hand, and Newton-theorem finite-nucleus monotonicity (Item 2).
3. Audit the $J_z$-sector decomposition and 3-step counting proof of Theorem 11 (Item 3).
4. Audit Section 9's bounded-box operator $A_\Omega$, distributional domain, Lax-Milgram self-adjointness, spectral equivalence, Proposition 15 field bounds, gauge-origin invariance, and solver-unit numbers (Item 4).
5. Sweep all `derived` and `published` statements in [THEORY.md] for unproved steps or unsupported attributions (Item 5), and list everything that could not be checked.

---

### **RISKS**
- **Borderline Coulomb singularity ($\sqrt{3}/2 \le z_i < 1$):** For $\kappa = 1$, the physical trial singularity $r_i^{\sqrt{1-z_i^2}-1}$ lies in $\mathcal{V}$ for all $z_i < 1$ but lies in $H^1(\mathbb{R}^3)$ **only** for $z_i < \sqrt{3}/2$; conflating the two creates a domain gap between $Z_i \le 118$ and $119 \le Z_i \le 124$ at $c \approx 137.036$.
- **$C^0$ patch interfaces & $H^{1/2}$ regularity:** Across a $C^0$ polar-patch boundary, $\nabla \phi$ has a jump discontinuity, so the pointwise optimal small component $\chi^* = -i\sigma \cdot \nabla\phi / w$ is in $L^2(w\,dy)$ but **not** in $H^{1/2}$; proofs must avoid assuming $\chi^* \in F^-$.
- **Unprovided `.c` sources:** Claims about spline knot multiplicities and nuclear factors in the solver implementation cannot be verified from [h2pd.h] alone.

---

### **MINIMAL IMPLEMENTATION (`CODE CHANGES`)**

`None` (per constraint: modify no file and run no shell command). Below is the complete itemized mathematical review.

---

#### **Item 1: Quotation of `[ELS1]` Theorem 4 and application to large/small elimination & $Z_A + Z_B \le 124$**
* **Quotation of `[ELS1]` Theorem 4 ([THEORY.md]):** **holds**.
  * Checked against [ELS-2003.04004.txt] (and restatement in [ELS-2003.04051.txt]):
    * **Hypotheses:** $\mu \ge 0$ a finite non-zero ("non-trivial") Radon measure on $\mathbb{R}^3$ with $\mu(\{P\}) < 1$ for all $P \in \mathbb{R}^3$ — exact match ([THEORY.md], [ELS-2003.04004.txt]).
    * **Splitting & spaces:** Upper/lower two-spinor (Talman) splitting $F^+ = \{(\phi,0) \in F\}$, $F^- = \{(0,\chi) \in F\}$ for **any** vector space $C_c^\infty(\mathbb{R}^3, \mathbb{C}^4) \subseteq F \subseteq H^{1/2}(\mathbb{R}^3, \mathbb{C}^4)$, with no operator-core requirement — exact match ([THEORY.md], [ELS-2003.04004.txt]).
    * **Conclusions:** Independence of $F$, $\varepsilon_k \in [-1, 1)$, $\varepsilon_k \uparrow 1$, $(\varepsilon_k)_{k \ge k_0}$ exhausting all eigenvalues of the distinguished extension $A$ in $(-1, 1)$ with multiplicity where $k_0 = \min\{k : \varepsilon_k > -1\}$, and $\mu(\mathbb{R}^3) \le M_T = \frac{2}{\pi/2 + 2/\pi} = 0.90603670\dots \approx 0.906037$ implying $\varepsilon_1 \ge 0$ and no eigenvalue in $(-1, 0)$ — exact match ([THEORY.md], [ELS-2003.04004.txt]).
* **Continuous Schur-complement elimination ([THEORY.md], [L135-L214], [L318-L330]):** **holds**.
  * The scaling dictionary ($S_E[\phi] = c^{-1} q_\varepsilon[\psi]$, $\|\phi\|^2 = c^{-3}\|\psi\|^2$), Lemma 1, Lemma 2, Lemma 4, continuity of $\nu_k(\varepsilon)$ on $(-1, \infty)$ (which follows by applying $|q_{\varepsilon'} - q_\varepsilon| \le C|\varepsilon' - \varepsilon|\|\phi\|_{\mathcal{V}}^2$ to the non-negative shifted quotient $q_\varepsilon[\phi]/\|\phi\|^2 + C_0 \ge c_0\|\phi\|_{\mathcal{V}}^2/\|\phi\|^2$), and Theorem 10 are rigorous. Notably, Lemma 1(a) ([THEORY.md]) completes the square in $L^2(w\,dy)$ using Kato's bound $H^{1/2} \hookrightarrow L^2(w\,dy)$ and density of $C_c^\infty$ in $L^2(w\,dy)$, cleanly avoiding the false assumption that $\chi^* = -i\sigma\cdot\nabla\phi/w$ lies in $H^{1/2}$.
* **Application to the solver's discrete space $V_h$ and the claim for $Z_A + Z_B \le 124$ with point or finite nuclei ([THEORY.md], [L185-L186], [L218-L243], [L252-L254], [L358-L379], [L507-L511]):** **gap** (4 missing conditions/proofs):
  1. **Point nuclei with $\sqrt{3}/2 \le Z_i/c < M_T$ ($119 \le Z_i \le 124$ at $c = 137.036$):** Summary row 1 ([THEORY.md]) claims the solver bounds/no-spurious-states hold for all $Z_A + Z_B \le 124$ without restricting individual point charges to $Z_i/c < \sqrt{3}/2$ (e.g. $Z_A = 120, Z_B = 4$ or $Z_A = 124, Z_B = 0$ has $Z_A + Z_B \le 124$ and $z_A \in [\sqrt{3}/2, M_T)$). However, Corollary 12 ([THEORY.md]) requires $V_h$ to satisfy Lemma 5 ([THEORY.md]), which proves $V_h \subset \mathcal{V}$ **only** for $z_i < \sqrt{3}/2$ via $V_h \subset H^1(\mathbb{R}^3)$. For $\sqrt{3}/2 \le z_i < 1$ and $\kappa = 1$, $e = \sqrt{1 - z_i^2} - 1 \le -1/2$, so $V_h \not\subset H^1(\mathbb{R}^3)$; although $V_h \subset \mathcal{V}$ still holds via [ELS-2003.04004.txt], [THEORY.md] does not prove $V_h \subset \mathcal{V}$ there (and whether the code rejects $z_i \ge \sqrt{3}/2$, stated on [THEORY.md] and [L508], cannot be verified from [h2pd.h]).
  2. **Missing non-zero charge condition $Z_A + Z_B > 0$ and speed-of-light condition on $c$:** `[ELS1]` Theorem 4 requires $\mu \ne 0$ ([THEORY.md]); if $Z_A = Z_B = 0$ (allowed by `either may be absent` on [THEORY.md] and `Z >= 0` on [h2pd.h]), $\varepsilon_k = 1$ for all $k$ and $D_0$ has no eigenvalues in $(-1, 1)$. Moreover, `c` is a free input in `h2pd_system` ([h2pd.h]); $Z_A + Z_B \le 124$ implies $(Z_A + Z_B)/c \le M_T$ only for $c \ge 124/M_T \approx 136.86$ (stated at $c = 137.036$ on [THEORY.md], omitted on [L16] and [L510] — e.g. at $c = 15, Z_A = Z_B = 10$, $z_i = 2/3 < \sqrt{3}/2$ and $Z_A + Z_B = 20 \le 124$, but $M = 4/3 > M_T$).
  3. **Patched-mesh $C^0$ continuity hypothesis in Lemma 5 ([THEORY.md]):** On the outer patch, the $u$-spline of index $o - 1 - j$ ($u = \xi - 1$) equals the Bernstein polynomial $B_{o-1-j}(u/h)$ for $u \in [0, h]$ with all other outer $u$-splines vanishing on $t = h$ **if and only if** the interior breakpoint $\lambda_1 = 1 + h$ ($u = h$) has knot multiplicity $o - 1$. For multiplicity $< o - 1$ (e.g. [h2pd.h]: `mult_lambda == NULL: 1 everywhere`), $N_{1,o}(u) \ne B_1(u/h)$ and $N_{o,o}(u) > 0$ on $(0, h)$, breaking $C^0$ continuity across $t = h$ unless the unprovided `.c` code forces multiplicity $o - 1$ at $\lambda_1$ when `n_t > 0`.
  4. **Finite-nucleus hypotheses in Lemma 5 ([THEORY.md], [L240]):** Writing `(finite nuclei: any)` omits $\text{rms}_i > 0$ (and $a_i > 0$ for Fermi) and $z_i \le 1$: per [h2pd.h] and [METHODS.md], $w_j$ still uses $g_i = \sqrt{\kappa^2 - z_i^2}$ with $r_i \mapsto \sqrt{r_i^2 + \text{rms}_i^2}$, which is non-real/`NaN` at $\kappa = 1$ if $z_i > 1$ and reverts to the point-nucleus singularity if $\text{rms}_i = 0$ (note: at $c = 137.036$ with $0 < Z_A + Z_B \le 124$ and $\text{rms}_i > 0$, $z_i \le 0.9049 < 1$, so $g_i$ is real).

---

#### **Item 2: Two-centre proposition and corollaries (Section 7, [THEORY.md])**
* **Verdict:** **holds** (modulo trivial implicit non-degeneracy hypotheses $d = |P_1 - P_2| > 0$ in Proposition 6 / Corollary 7 and positive nuclear size parameters $\text{rms}_i > 0$, $a_i > 0$ in Corollary 9; see Item 5 regarding row 2 of Section 0's table when $\sqrt{3}/2 \le z_i < 1$).
  1. **Smooth/Lipschitz partition & one-centre Dirac-Hardy argument (Lemma 3, [THEORY.md]; Proposition 6, [L258-L285]):** **holds**.
     * Lemma 3's spinor-harmonic radial proof is exact ($h = \operatorname{sign}(\kappa)z/(1+\gamma)$ gives $2h\kappa/r - h^2 W = (z/r)\frac{2|\kappa|-1+\gamma}{1+\gamma} - (1-\gamma) \ge z/r - 1 + \gamma$ for $|\kappa| \ge 1$).
     * In Proposition 6, $\eta(y) = (r_1 - r_2)/d$ is globally $2/d$-Lipschitz on $\mathbb{R}^3$ and is a $C^\infty$ submersion outside the $z$-axis (a Lebesgue-null set, since $|\nabla\eta|^2 = \frac{4(1-\eta^2)}{d^2(\xi^2-\eta^2)}$ vanishes only at $\eta = \pm 1$). Hence $J_1 = \cos\theta(\eta)$ and $J_2 = \sin\theta(\eta)$ lie in $W^{1,\infty}(\mathbb{R}^3)$, $J_i \phi \in H^1(\mathbb{R}^3, \mathbb{C}^2)$ for $\phi \in C_c^\infty$, $\nabla(J_i\phi) = 0$ a.e. where $J_i = 0$ (Stampacchia), and `(S3)` holding for a.e. $\eta \in (-1, 1)$ implies $B(\xi, \eta) \ge B(1, \eta) \ge 0$ a.e. on $\mathbb{R}^3$ because $w(\xi^2-\eta^2) = (1+\varepsilon)(\xi^2-\eta^2) + \frac{2}{d}[z_1(\xi-\eta) + z_2(\xi+\eta)]$ strictly increases with $\xi \ge 1$ for $\varepsilon > -1$ and $z_i > 0$. Lemma 1(c) + Lemma 2 then force $\varepsilon_1 \ge \varepsilon$.
  2. **Closed form for equal charges (Corollary 7, [THEORY.md]):** **holds**.
     * With $\theta(\eta) = \frac{\pi}{4}(1+2\eta)$ on $[-1/2, 1/2]$ ($0$ below, $\pi/2$ above): on $\{\cos\theta \ne 0\} = \{\eta < 1/2\}$, $r_2 = d(\xi-\eta)/2 > d/4 \implies z/r_2 < 4z/d \le \gamma - \varepsilon$ (`(S1)` and by symmetry `(S2)`).
     * For $|\eta| \le 1/2$, $\cos(2\theta) = \cos(\frac{\pi}{2} + \pi\eta) = -\sin(\pi\eta)$, so $G(\eta) = \frac{1 - \eta\sin(\pi\eta)}{1-\eta^2} \le 1$ since $\sin(\pi|\eta|) \ge 2|\eta| \ge |\eta|$; for $|\eta| > 1/2$, $G(\eta) = \frac{1}{1+|\eta|} < \frac{2}{3} < 1$.
     * On $|\eta| < 1/2$, $4\theta'^2 = \pi^2$ and $t \mapsto \frac{\pi^2 t}{d^2(1+\varepsilon)t + 4zd}$ ($t = 1-\eta^2 \in (0,1]$) is strictly increasing since $4zd > 0$, bounded above by its $\eta = 0$ value $\frac{\pi^2}{d^2(1+\varepsilon) + 4zd}$.
  3. **Margins at $\varepsilon = -3/5$ for $\text{Th}_2$ ($Z = 90$) and $\text{U}_2$ ($Z = 92$) at $R = 2/Z$ (Corollary 8, [THEORY.md]):** **holds** (every printed digit verified by hand; note $d = c R = 2/z \implies 2z/d = z^2$, $4z/d = 2z^2$, $4zd = 8$):
     * **$\text{Th}_2$ ($Z = 90$, $c = 137.035999084$ or $\dots 074$):** $z = 0.656761731$, $d = 3.045244424$, $\gamma = 0.754098156$; Condition 1: $4z/d = 0.862671943 \le \gamma - \varepsilon = 1.354098156$ (margin $+0.491426$); Condition 2: $\gamma - \varepsilon - 2z/d = 0.922762184 \ge \frac{\pi^2}{0.4 d^2 + 8} = 0.842878354$ (**positive margin $+0.07988383 \approx 0.079884$**, matching [L301] and [L531]).
     * **$\text{U}_2$ ($Z = 92$, $c = 137.035999074$):** $z = 0.671356436$, $d = 2.979043458$, $\gamma = 0.741134627$; Condition 1: $4z/d = 0.901438929 \le \gamma - \varepsilon = 1.341134627$ (margin $+0.439696$); Condition 2: $\gamma - \varepsilon - 2z/d = 0.890415162 \ge \frac{\pi^2}{0.4 d^2 + 8} = 0.854520081$ (**positive margin $+0.03589508 \approx 0.035895$**, matching [L302] and [L531]).
     * Hence $\varepsilon_1 \ge -3/5 > -1$, i.e. $E \ge -1.6 c^2$ and $k_0 = 1$. (The non-proof threshold roots on [L307-L308], $d \ge 2.896$ and $d \ge 2.913$, also check out: roots lie in $(2.895, 2.896)$ and $(2.912, 2.913)$.)
  4. **Finite-nucleus corollary (Corollary 9, [THEORY.md]):** **holds**.
     * For any non-negative spherically symmetric probability measure $n_i$ centered at $P_i$ (including Gaussian and Fermi models with infinite tails, provided $\text{rms}_i > 0$ and $a_i > 0$), Newton's shell theorem gives $(n_i * |\cdot|^{-1})(y) \le |y - P_i|^{-1}$ everywhere (also noted in [ELS-2003.04051.txt]). Because $F = H^{1/2}(\mathbb{R}^3, \mathbb{C}^4)$ in `[ELS1]` Theorem 4 is independent of $\mu$, $U_{\text{finite}} \le U_{\text{point}}$ pointwise implies $\langle \Psi, (D_0 - U_{\text{finite}})\Psi\rangle \ge \langle \Psi, (D_0 - U_{\text{point}})\Psi\rangle$ on $H^{1/2}$, hence $\varepsilon_1(\text{finite}) \ge \varepsilon_1(\text{point}) \ge -3/5$.

---

#### **Item 3: Theorem 11 — counting sector by sector ([THEORY.md])**
* **Verdict:**
  * **Main sector-counting theorem ([THEORY.md], proof [L340-L356]):** **holds** (assuming $\mu \ne 0$ from Section 3.4, and axial symmetry of finite nuclear densities $n_i$, which holds for the spherical Gaussian/Fermi models).
    * Uniqueness of the distinguished extension in $H^{1/2}$ (`[ELS1]` Theorem 1) proves $e^{-i\alpha J_z} A e^{i\alpha J_z} = A$, giving the orthogonal decomposition $A = \bigoplus_{j \in \mathbb{Z}+1/2} A_j$ and $H^{1/2} = \bigoplus_j^{\ell^2} H^{1/2}_j$, $\mathcal{V} = \bigoplus_j^{\ell^2} \mathcal{V}_j$.
    * For $\phi \in F^+_j$, $Q(\phi, \chi) = Q(\phi, P_j \chi) - \int w |(1 - P_j)\chi|^2$ proves Lemma 1(c) and Theorem 10(a),(b) sector by sector (and because $P_j(C_c^\infty) \subset C_c^\infty$ is dense in $\mathcal{V}_j$, $\varepsilon_{j,k}$ is independent of $C^\infty_{c,j} \subseteq F_j \subseteq H^{1/2}_j$).
    * All three counting steps are sound:
      * **Step 1 ($m_j \le n_j$, [L346-L351]):** Taking $e = \max_{1 \le i \le m_j} e_i < \varepsilon < 1$, for $y \in D(A) \subset H^{1/2}$ and $v \in H^{1/2}$, $\langle v, A y\rangle_{L^2}$ equals the $H^{1/2}$ form by density of $C_c^\infty$ in $H^{1/2}$ and Kato's inequality; $s_i = e - e_i \in [0, 1+e)$ gives $\|(A-e)y\|^2 = \sum s_i^2 |c_i|^2 \le (1+e)S$, so $\langle y+v, (D_0 - U - e)(y+v)\rangle \le -(S^{1/2} - (1+e)^{1/2}\|v\|)^2 \le 0$, hence $\varepsilon_{j,m_j} \le e < \varepsilon$.
      * **Step 2 ($\sum_j n_j \le N$, [L352-L354]):** Taking **finitely many** sectors keeps a uniform margin below $\varepsilon$ (while all other sectors have quotient $\le -1 < \varepsilon$), yielding $\varepsilon_K < \varepsilon$ and $K \le N$. In particular, at $\varepsilon = \varepsilon_1 \in (-1, 1)$ ($N = 0$), this proves $\varepsilon_{j,k} \ge \varepsilon_1 > -1$ for all $j, k$.
      * **Step 3 ($N = \sum_j m_j$, [L355-L356]):** Forces $m_j = n_j$ term by term.
  * **Concluding sentence ([THEORY.md], `So eps_{j,k} < 1 is the k-th eigenvalue of A_j...`):** **gap** if read as asserting $\varepsilon_{j,k} < 1$ unconditionally for every $k \ge 1$ in every sector $j$ (**holds** if read conditionally as "each $\varepsilon_{j,k}$ satisfying $\varepsilon_{j,k} < 1$ is the $k$-th eigenvalue of $A_j$ in $(-1,1)$").
    * `[ELS1]` Theorem 4(ii) only proved $\varepsilon_k < 1$ on all of $\mathbb{R}^3$ (using radial functions in $j = \pm 1/2$, [ELS-2003.04004.txt]). While $\varepsilon_{j,k} < 1$ does hold for all $j, k$ when $\mu \ne 0$ by applying the same dilation $U_R$ to compactly supported spinors in sector $j$, Theorem 11 omits that argument. (Note: Corollary 12 ([L360-L366]) is unaffected because $E_h \in (-2c^2, 0)$ already gives $\varepsilon_{j,n} \le 1 + E_h/c^2 < 1$.)

---

#### **Item 4: Section 9 — box theorem with static $E$ and $B$ fields and field conditions ([THEORY.md])**
* **Verdict:** **holds** for the operator $A_\Omega$, Lemma 13, Theorem 14, Proposition 15, gauge-origin invariance, and all solver-unit field bounds (with $\mu \ne 0$ inherited when invoking Section 3.4's $\varepsilon_1(\mu)$ in Proposition 15, and subject to Item 1's Lemma 5 gaps when applying Theorem 14(d) to the solver's basis $V_h$).
  1. **Form domain $\mathcal{V}_\Omega$ and Lemma 13 ([THEORY.md]):** Defining $\mathcal{V}_\Omega$ as the closure of $C_c^\infty(\Omega, \mathbb{C}^2)$ in $\mathcal{V}(\mathbb{R}^3)$ (rather than merely $\sigma\cdot\nabla\phi \in L^2(\Omega)$) avoids infinite-dimensional harmonic-spinor kernels on $\partial\Omega$, enforces $\phi|_{\partial\Omega} = 0$ in $H^{1/2}(\partial\Omega)$ (since $U$ is bounded near $\partial\Omega = \{\xi = \Xi\}$ and $\int_{\mathbb{R}^3}|\sigma\cdot\nabla u|^2 = \int_{\mathbb{R}^3}|\nabla u|^2$ for $u \in C_c^\infty(\Omega)$), and gives compact embedding $\mathcal{V}_\Omega \hookrightarrow H^{1/2}_0(\overline{\Omega}) \hookrightarrow L^2(\Omega)$. For $\varepsilon > e^* = -1 + \operatorname{ess\,sup}_\Omega(f - U)$, $w_\varepsilon \ge \varepsilon - e^* > 0$ is locally uniformly comparable to $1 + U$, and Lemma 13 holds.
  2. **Distributional domain & Theorem 14 ([THEORY.md]):** Because $U$ is the potential of the solver's two nuclei (`U as for the solver's two nuclei`, [L385]), $U \in L^2_{\text{loc}}(\Omega)$ ($r^{-1} \in L^2_{\text{loc}}(\mathbb{R}^3)$), so $U\chi \in L^1_{\text{loc}}(\Omega)$ for every $\chi \in L^2(\Omega)$ and $H\Psi$ is well-defined in $\mathcal{D}'(\Omega, \mathbb{C}^4)$ even for $a \in L^\infty(\Omega, \mathbb{R}^3)$. Under `(P)`, coercivity $q_{\varepsilon_0}[\phi] \ge c\|\phi\|_{\mathcal{V}}^2$ and Lax-Milgram on `(*)` ([L418]) yield surjectivity of $A_\Omega - \varepsilon_0$ onto $L^2(\Omega, \mathbb{C}^4)$, while $\langle \Psi_1, (A_\Omega - \varepsilon_0)\Psi_2\rangle = q_{\varepsilon_0}(\phi_1, \phi_2) - \int_\Omega G_1^\dagger G_2 / w$ is Hermitian (cross terms $\pm \int_\Omega (\sigma\cdot\pi\phi_1)^\dagger G_2 / w$ cancel), which implies density of $D_\Omega$ and self-adjointness of $A_\Omega$. Parts (b)–(d), including spectral multiplicity ($\dim\ker(A_\Omega - \varepsilon) = \dim\ker T_\varepsilon = \#\{k : \nu_k(\varepsilon) = 0\}$) and Fredholm index-0 resolvent solvability when $0 \notin \sigma(T_\varepsilon)$, all hold.
  3. **Proposition 15 and solver-unit bounds ([THEORY.md]):**
     * Cases (i) and (ii) hold immediately from $-1 + s \ge e^*$ and Theorem 10(a).
     * In Case (iii), setting $e_1 = (1+p)(1-t)-1$ gives $\frac{1-t}{1+e_1+U} = \frac{1}{1+p+U_t}$ ($U_t = U/(1-t)$) and $\frac{(1/t - 1)|a|^2}{1+e_1+U} \le \frac{((1-t)/t)b^2}{(1+p)(1-t)} = \frac{b^2}{t(1+p)}$; Theorem 10(a),(b) at $\varepsilon_1(\mu/(1-t)) \ge p > -1$ gives $\int_\Omega \frac{|\sigma\cdot\nabla\phi|^2}{1+p+U_t} \ge \int_\Omega (U_t + p - 1)|\phi|^2$, leaving $\int_\Omega [U_t - U + (1+p)t - \frac{b^2}{t(1+p)}]|\phi|^2 > 0$ since $U_t \ge U$ and $b < (1+p)t$, while $\varepsilon_0 = e_1 - s > -1 + s \iff 2s < (1+p)(1-t)$. When $p = 0$ and $M \le (1-t)M_T$, every atom of $\mu/(1-t)$ is $\le M/(1-t) \le M_T < 1$ automatically.
     * Gauge-origin shift ([L452-L454]): multiplication by $e^{i\chi}$ ($\chi$ linear) is an automorphism of $\mathcal{V}_\Omega$ preserving $e^*$, so `(P)` holds in the solver's gauge iff it holds in any shifted gauge $x_G$, after which Theorem 14(d) applies to the solver's (non-gauge-invariant) $V_h \subset \mathcal{V}_\Omega$.
     * Numerical bounds at $c = 137.036$ ($c^2 = 18778.865$, [L456-L458]):
       * Two protons, $t = 1/2$: $M = 0.0146 \le \frac{1}{2}M_T = 0.4530$; $c/2 = 68.518 > 68.5\text{ a.u.}$; $c^2/4 = 4694.72 > 4694\text{ hartree}$ — **holds**.
       * One nucleus $Z \le 92$, $t = 1/4$: $(1-t)M_T c = \frac{3}{4}(124.1596) = 93.12 \ge 92$; $c/4 = 34.259 > 34.2\text{ a.u.}$; $\frac{3}{8}c^2 = 7042.07 > 7040\text{ hartree}$ — **holds**.
       * $\text{H}_2^+$, $a = 0$ (ii): $2s < 1 + \varepsilon_1 \iff \max|F\cdot x| < c^2 + E_1/2 \approx 18778.3\text{ hartree}$ (at $R = 2$) — **holds**.

---

#### **Item 5: Audit of all `derived` statements not fully proved and any unsupported paper/file attributions**

1. **`derived` statements with missing proofs or unstated hypotheses (**gap**):**
   * **Section 0, rows 1–3 ([THEORY.md]) — solver bounds for $\sqrt{3}/2 \le z_i < 1$:** Row 1 (`Z_A + Z_B <= 124`, e.g. $Z_A = 120, Z_B = 4$), Row 2 (`more generally pairs meeting Proposition 6`, which allows $0 < z_i < 1$, e.g. $z_1 = 0.9, z_2 = 0.1, d = 100$), and Row 3 (`Proposition 15`, whose (iii) allows atoms of $\mu/(1-t)$ below $1$, hence $\sqrt{3}/2 \le z_i < 1-t$) all claim `upper bounds, counting and no spurious states` ([L14]). That requires $V_h \subset \mathcal{V}$ (or $\mathcal{V}_\Omega$), which Lemma 5 ([L218]) proves **only** for $z_i < \sqrt{3}/2$. Also, Row 1 ([L16]) and proposed `11.3` ([L510]) omit $Z_A + Z_B > 0$ ($\mu \ne 0$) and $c \approx 137.036$.
   * **Section 6, Lemma 5 ([THEORY.md]):** As detailed in Item 1, (a) `(finite nuclei: any)` on [L218] omits $\text{rms}_i > 0$ ($a_i > 0$) and $z_i \le 1$ required by $g_i = \sqrt{\kappa^2 - z_i^2}$ in [h2pd.h]; (b) $C^0$ matching across $t = h$ on [L234-L237] holds iff knot multiplicity at $\lambda_1 = 1 + h$ is $o - 1$ (unstated, and uncheckable without `.c` source).
   * **Section 8, Theorem 11 ([THEORY.md]):** As noted in Item 3, $\varepsilon_{j,k} < 1$ for every $k \ge 1$ in sector $j$ is not proved if [L338] is read unconditionally.
   * **Section 4, prose summary ([THEORY.md]):** Minor wording inaccuracy (**wrong** if taken literally for $F^- \subset H^{1/2}$, **holds** as supremum): `So S_E is the exact maximum of Talman's problem over the small component, in the spaces of 3.4.` In the spaces of 3.4 ($C_c^\infty \subseteq F \subseteq H^{1/2}$), $S_E[\phi]$ is the **supremum** over $\chi \in F^-$ (Lemma 1(a), [L145]); on the $C^0$ patched mesh, $\nabla\phi$ jumps across $t = h$, so $\chi^* = -i\sigma\cdot\nabla\phi/w \notin H^{1/2}$ and the supremum is not attained in $F^-$ (it is attained in $L^2(w\,dy)$).
2. **Paper and file attributions:**
   * **Misattribution to `h2pd.h` ([THEORY.md]):** **wrong** citation — [L224] cites ``(`h2pd.h`, `h2pd_meridian_coef`)`` (and [L234] cites `h2pd_layout_index`), but neither `h2pd_meridian_coef` nor `h2pd_layout_index` appears anywhere in [h2pd.h].
   * **`[DES]` Theorem 4.1 for $\sqrt{3}/2 < \nu < 1$ ([THEORY.md]; also [METHODS.md] and [h2pd.h]):** **gap** in `[DES]` itself — `[DES]` stated Theorem 4.1 for $\nu \in (0, 1)$ ([ELS-2206.06327.txt], [L670-L672]), but its 2000 proof used $F = C_0^\infty(\mathbb{R}^3, \mathbb{C}^4)$ as a core ([L584]). As `[DES]`'s 2022 erratum admits ([ELS-2206.06327.txt]), that proof is **incorrect** for $\sqrt{3}/2 < \nu < 1$, and the erratum does not re-prove Theorem 4.1 for $\sqrt{3}/2 < \nu < 1$ internally, instead deferring to external references `[2]` (Esteban-Lewin-Séré 2019) and `[8]` (Schimmer-Solovej-Tokus 2020). Note that [THEORY.md] correctly notes the core failure on [L127], proves Lemma 3 from scratch on [L172-L183], and relies on `[ELS1]` Theorem 4 rather than `[DES]` for all subsequent proofs; also, in both `[DES]` Theorem 4.1 ([ELS-2206.06327.txt]) and Theorem 4.3 ([L1035-L1039]), $\mu_k$ is set equal to the upper essential-spectrum edge ($1$ resp. $b$) whenever fewer than $k$ eigenvalues exist in the gap, which [THEORY.md] abbreviates slightly loosely as "are the eigenvalues".
   * **All other attributions to `[ELS1]`, `[ELS2]`, and `[DES]`** (Theorems 1–4, Lemma 5, Theorem 6 of `[ELS1]`; $\nu_0, \nu_1$, Theorem 1 (23), Remark 3 (26), Conjecture 1 of `[ELS2]`; the erratum's opposite-charge example in `[DES]`): **hold** — verified against [ELS-2003.04004.txt], [ELS-2003.04051.txt], and [ELS-2206.06327.txt] (including the typo catch on [THEORY.md] matching [ELS-2003.04004.txt], and the local irregular exponent $r^{-2g-3}$ on [THEORY.md]). (Bonus note on [h2pd.h]: its comment `across polar-patch boundaries only J0 itself is continuous` is contradicted by $J_0 = |\phi|^2 + |\chi^*|^2$ and [METHODS.md], since $\nabla\phi$ and hence $|\chi^*|^2$ jump across a $C^0$ patch interface.)

---

#### **Explicit Statement of What Was Not or Could Not Be Checked**
1. **Unprovided solver C implementation (`src/*.c`, `test/*`, `ref/*`):** Only the six files listed in the prompt were read. We could **not** check `h2pd_meridian_coef`, `h2pd_layout_index`, `src/h2pd_general.c`, or any `.c` file to verify whether the code (a) rejects $Z_i/c \ge \sqrt{3}/2$ and $Z_A + Z_B = 0$, (b) forces knot multiplicity $o - 1$ at $\lambda_1 = 1 + h$ when `n_t > 0`, (c) enforces $\text{rms}_i > 0$, $a_i > 0$, and $Z_i/c \le 1$ for finite nuclei, (d) assembles $S_E[\phi]$ without implementation bugs, or (e) produced the numerical runs reported in [THEORY.md] and [METHODS.md].
2. **External papers cited inside `[ELS1]`, `[ELS2]`, and `[DES]`:** We checked the statements and proofs present in the three `.txt` files, but could **not** check the external works they invoke without re-proving (e.g. Nenciu 1976/1977, Klaus 1980, Klaus-Wüst 1978/1979, Wüst 1977 / Kato 1983 / Arrizabalaga et al. 2013 for one-centre Birman-Schwinger norms, Tix 1998 for the constant in $M_T$, Esteban-Loss 2007/2008, Esteban-Lewin-Séré 2019 for intermediate min-max spaces, Dolbeault-Esteban-Séré 2006 for $k_0 > 1$, Schimmer-Solovej-Tokus 2020, Seo 2015, and Talman 1986), nor the benchmark physics PDFs listed in [METHODS.md].
3. **PDF sha256 digests and typography:** We read the `.txt` conversions and ran no shell commands, so PDF sha256 hashes ([THEORY.md]) could not be checked.
4. **Machine-precision / interval-arithmetic execution:** No code or CAS was run; all numerical checks were performed by hand to 6–10 significant digits.

---

### **VALIDATION**
- Read all 6 workspace files in full (`THEORY.md` lines 1–536, `METHODS.md` lines 1–388, `h2pd.h` lines 1–237, `ELS-2003.04004.txt` lines 1–2099, `ELS-2003.04051.txt` lines 1–2546, `ELS-2206.06327.txt` lines 1–1247) using `read_file` exclusively.
- Hand-verified: $M_T = \frac{2}{\pi/2 + 2/\pi} = 0.906036701$, $M_T c = 124.15964$ at $c = 137.035999084$; $\text{H}_2^+$ bound `[ELS2]` (26) $= 0.97723 \ge 0.977$; all 12 numerical entries and margins ($+0.079884$ for $\text{Th}_2$, $+0.035895$ for $\text{U}_2$) in Corollary 8; and all 3 field bounds in Section 9 at $c = 137.036$.
- Confirmed zero shell commands were run and zero files were created or modified.

---

### **OPEN QUESTIONS**
- `None` (review complete under the stated read-only constraints; if you later want edits proposed or applied to [THEORY.md] to close the Lemma 5 / $z_i \in [\sqrt{3}/2, 1)$ / $Z_A + Z_B > 0$ / knot-multiplicity gaps, please confirm).
