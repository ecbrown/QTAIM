**Verdict: FAIL**

I cannot run the Wolfram Language or C17 check scripts (shell execution is prohibited). I executed no commands, modified no files, delegated nothing, and read only files inside the current working directory.

---

- **GOAL:**
  - Verify by independent first-principles derivation whether each of the seven second-round defects in [earlier-review.md] is now stated truthfully in the built page [research-dirac-walls.html].
  - Conduct a fresh adversarial review of [research-dirac-walls.html]—including the newly rendered inline SVG figure, all variational and asymptotic mathematics, closed-form and tabulated numbers, prior-work credits ([prior-qa-q021-boundary-laws.html], [prior-JET_MAPPING.md], [zapata-abstracts.txt]), and editorial rules.
  - Report `PASS` or `FAIL` for each item with concrete derivations, separate mathematical/numerical defects from editorial points, provide exact `old:` and `new:` HTML strings for every required change, and list everything not or not able to be checked.

- **ASSUMPTIONS:**
  - Hartree atomic units ($\hbar = m_e = |e| = 1$), energy $E = \mathcal{E} - c^2$ measured from the rest energy, real scalar potential $V$, standing region hypothesis $E + 2c^2 - V > 0$ ([research-dirac-walls.html]), Dirac–Pauli matrices $\beta = \mathrm{diag}(I_2, -I_2)$, $\alpha_k = \begin{pmatrix}0 & \sigma_k \\ \sigma_k & 0\end{pmatrix}$, $\Sigma_k = \mathrm{diag}(\sigma_k, \sigma_k)$, $\bar{\psi} = \psi^\dagger\beta$, $\sigma^{0k} = i\alpha_k$ ([line 120]), and $\varepsilon_{123} = +1$.
  - Variational derivatives $\delta^k F = \left.\frac{d^k}{d\lambda^k}F(\lambda)\right|_{\lambda=0}$, outward unit normal $\mathbf{n}$ on $\partial\Omega$, and outward first-order normal wall speed $h_1$.
  - Tool constraint: `read_file` is the only file-reading tool available in this session; it requires paths inside `/home/ecbrown/.cache/qtaim-180/agy-dirac3/in/` and cannot enumerate directory entries inside `checks/` without shell commands.

- **PLAN:**
  1. Re-derive each of the seven defects from [earlier-review.md] and check whether the built page states each truthfully (`PASS`/`FAIL` per item).
  2. Perform a fresh adversarial pass across all sections, equations, tables, and the rendered SVG plot ([lines 178–577]), separating defects of mathematics or numbers from editorial points.
  3. Supply exact, non-overlapping `old:` and `new:` HTML strings from [research-dirac-walls.html] and enumerate all unchecked items.

- **RISKS:**
  ### A. Independent Check of the Seven Second-Round Defects ([earlier-review.md])

  1. **Heading `same equations` ([line 117]) — `PASS`:**
     Now reads `1. Four Actions Stationary on Dirac Solutions` (with [line 152] and [line 155] matching). By direct variation, the interior Euler–Lagrange equations are $(H - E)\psi = 0$ for $\mathcal{L}_D$, $-\boldsymbol{\sigma}\cdot\nabla(M\boldsymbol{\sigma}\cdot\nabla\varphi) + (V - E)\varphi = 0$ for $-s_E$, $(H - E)^2\psi = 0$ for least squares, and $[-c^2\nabla^2 + c^4 - (E + c^2 - V)^2 - ic(\boldsymbol{\alpha}\cdot\nabla V)]\psi = 0$ for $\mathcal{L}_2$ (obtained by applying $(-ic\boldsymbol{\alpha}\cdot\nabla + \beta c^2 + \mathcal{E}_V)$ to $(-ic\boldsymbol{\alpha}\cdot\nabla + \beta c^2 - \mathcal{E}_V)\psi = 0$). Every Dirac solution satisfies all four, while the third and fourth admit non-Dirac solutions.
  2. **Signed layer coordinate $t$ ([line 584]) — `PASS`:**
     Now specifies `t the signed distance from the wall, positive outward, where χ vanishes`. With $t = r - R$ ($\chi(0)=0$, $\partial_n\chi|_{\partial\Omega} = +1$, $\partial_n^2\chi|_{\partial\Omega} = m$), $-S_E(\Omega_\lambda, w_\lambda\varphi) = \int_{\Omega_\lambda} w_\lambda\nabla\cdot(M|\varphi|^2\nabla w_\lambda)\,dV$ gives $\delta(-S_E) = +\oint_{\partial\Omega} M|\varphi|^2\,dS > 0$ (`0.35691576`), $h_1 \approx +12$ on the $2p_{1/2}$ $\mathbf{P}$ sphere, and $\delta^2(-S_E) > 0$ for $m > 0$ / $< 0$ for $m < 0$, while $A_g(\Omega_\lambda, w_\lambda\psi) = -c^2\int_{\Omega_\lambda} w_\lambda\nabla\cdot(\Gamma_e\nabla w_\lambda)\,dV$ gives $\delta A_g = -c^2\oint_{\partial\Omega}\Gamma_e\,dS < 0$ (`−9035.1163`), $h_1 \approx +4$ on the outer $\Gamma_e$ sphere, and opposite signs in $m$—matching every sign and magnitude in [line 587].
  3. **On-axis behaviour of $\mathbf{P}$ in the $\mathrm{H}_2^+$ $\pi$ state ($j_z = 3/2$) ([lines 177, 178, 577, 578]) — `FAIL` (prose, caption, and table fixed; newly rendered SVG `aria-label` still defective):**
     For $J_z = \frac{3}{2}$, $\psi = (\rho u_1 e^{i\phi}, \rho^2 u_2 e^{2i\phi}, i\rho w_1 e^{i\phi}, i\rho^2 w_2 e^{2i\phi})^T$, giving $P_z = -c\rho^2 u_1 w_1 + O(\rho^4) = O(\rho^2)$, $P_\rho = -c\rho^3(u_1 w_2 + u_2 w_1) = O(\rho^3)$, and $P_\phi = 0$ at all $c \le \infty$; at $c = \infty$, $\mathbf{P}/\rho^2 = \frac{1}{4}\nabla(u_1^2)$ has $\partial_z^2(u_1^2) > 0$ and $\partial_\rho^2(u_1^2) < 0$ at its inter-nuclear critical point, so $\mathbf{P}/\rho^2$ has an isolated hyperbolic saddle on the axis while $\mathbf{P}$ itself vanishes as $\rho^2$ along the whole axis. Lines [177], [577], and [578] now state this accurately, **but** the newly built `<svg>` on [line 178] still has `aria-label="... and the polarisation wall through its axial saddle, ..."` (see Defect M3 below).
  4. **$\sigma^{0k}$ and $\bar{\psi}$ ([line 120], [line 154]) — `PASS`:**
     [Line 120] now states $\bar{\psi} = \psi^\dagger\beta$ and $\sigma^{0k} = i\alpha_k$ immediately before Eq. (121), giving $\frac{c}{2}\bar{\psi}\sigma^{0k}\psi = \frac{ic}{2}(\varphi^\dagger\sigma_k\chi - \chi^\dagger\sigma_k\varphi) = -c\,\mathrm{Im}(\varphi^\dagger\sigma_k\chi)$.
  5. **Domain of the logarithm and aligned-Pauli multiplier ([line 161], [line 594]) — `FAIL` (sign/zeros of $f$ fixed, but $R = 0$ domain placement on [line 161] still includes $R = 0$ in $R^{2m}\nabla(f^2/R^{2m})$):**
     Using $|f|$ and restricting the logarithm away from $f = 0$ and $R = 0$ fixes $f < 0$, and [line 594] (`for the aligned Pauli states it is, away from the axis, a positive multiple of a gradient`) is now true even across nodal surfaces $f = 0$ because $\frac{1}{4}R^{2m} > 0$ for all $R > 0$. However, [line 161] writes `𝐏 = (1/4) R^{2m} ∇(f² / R^{2m}) in the limit, which away from the axis and from the zeros of f is ...`, implying the first formula holds on the axis $R = 0$, where $f^2/R^{2m}$ ($m > 0$) or $R^{2m}$ ($m < 0$) divides by zero (see Defect M4 below).
  6. **Held-wall row in Section 8 ([line 593]) — `FAIL`:**
     Adding `under those real-amplitude changes` fixed the variation-class scope from [earlier-review.md], **but** changing `extremum` to `minimum` introduced a sign clash with Section 1 ([line 119]) and Section 7 ([line 585]), where the action named `derivative on φ only, χ eliminated` has Lagrangian density $-s_E$ (a **maximum** on the held wall, whereas $+S_E$ and $A_\alpha$ have a **minimum**); and the adjacent moving-wall cell in the same row is mathematically false for $A_\alpha$ (see Defect M1 below).
  7. **Unlabelled statements ([lines 146, 160, 594]) — `PASS` on the three cited lines (see Defect M4 for the parallel positive-energy scope on [lines 112 and 160]):**
     [Line 146] adds `originals not read here` and `<span class="tag">expected, not shown</span>`; [line 160] tags $\mathbf{P}$-wall convergence `<span class="tag">expected, not shown</span>`; [line 594] restricts to `every positive-energy state (expected)`.

  ---

  ### B. Fresh Adversarial Pass — Defects of Mathematics or Numbers (`FAIL`)

  - **Defect M1 (`FAIL` — Mathematics, Section 8 Table, Row 2, Columns 4 & 5, [line 593]): False `both signs` claim for $A_\alpha$ on a carried $\mathbf{P}\cdot\mathbf{n} = 0$ wall, and held-wall sign clash between $-S_E$ and $+S_E$:**
    - *Reason (moving wall, Column 5):* Row 2 bundles three actions (`first-order Dirac; derivative on φ only, χ eliminated; or least squares minus its mass derivative`) and states `both signs` under `wall following the field`. By exact expansion of $|(-ic\boldsymbol{\alpha}\cdot\nabla + \beta c^2 - \mathcal{E}_V)\tilde{\psi}|^2$, the mass-term cross derivative is $-2c^2\nabla\cdot\mathbf{P}(\tilde{\psi})$ for *every* four-spinor $\tilde{\psi}$, where $\mathbf{P}_k(\tilde{\psi}) = \frac{c}{2}\bar{\tilde{\psi}}\sigma^{0k}\tilde{\psi} = -c\,\mathrm{Im}(\tilde{\varphi}^\dagger\sigma_k\tilde{\chi})$ is the bilinear defined in Section 1 ([line 121]). Removing that divergence gives, on any region $\Omega_\lambda$ and any trial spinor $\tilde{\psi}_\lambda$,
      $$A_\alpha(\Omega_\lambda, \tilde{\psi}_\lambda) = \int_{\Omega_\lambda}|(H - E)\tilde{\psi}_\lambda|^2\,dV + 2c^2\oint_{\partial\Omega_\lambda}\mathbf{P}(\tilde{\psi}_\lambda)\cdot\mathbf{n}_\lambda\,dS.$$
      When $\partial\Omega_\lambda$ follows the trial field via $\mathbf{P}(\tilde{\psi}_\lambda)\cdot\mathbf{n}_\lambda = 0$, the boundary integral vanishes identically for every $\lambda$, so $A_\alpha(\Omega_\lambda, \tilde{\psi}_\lambda) = \int_{\Omega_\lambda}|(H - E)\tilde{\psi}_\lambda|^2\,dV \ge 0 = A_\alpha(\Omega_0, \psi)$ is a **global minimum** ($\delta^2 A_\alpha \ge 0$, never negative—so `both signs` is false; under real-amplitude changes $\tilde{\psi}_\lambda = w_\lambda\psi$, $\mathbf{P}(w_\lambda\psi) = w_\lambda^2\mathbf{P}(\psi)$ does not even move the wall, giving $h_1 = 0$ and $\delta^2 A_\alpha = 2c^2\int_{\Omega_0}\Gamma_e|\nabla\chi|^2\,dV \ge 0$). Moreover, $A_\alpha$ with a moving wall was never examined in Section 7 (as [line 112] notes: `each action tried: first-order, eliminated, and component-gradient least squares`), nor was first-order Dirac examined within the $\beta$-weighted class $(1 + \lambda w\beta)\psi$ (where $\mathbf{P}((1+\lambda w\beta)\psi) = (1 - \lambda^2 w^2)\mathbf{P}(\psi)$ also has $h_1 = 0$).
    - *Reason (held wall, Column 4):* Column 2 names the eliminated action `derivative on φ only, χ eliminated`, whose density in Section 1 ([line 119]) is $-s_E$ (and whose functional in Section 7, [line 585], is $-S_E$), which has a **maximum** ($\delta^2(-S_E) = -2\int_\Omega M|\varphi|^2|\nabla w|^2\,dV \le 0$) on a held $\mathbf{P}\cdot\mathbf{n}=0$ wall, whereas $+S_E$ (Section 3) and $A_\alpha$ (Section 4) have a **minimum**.

  - **Defect M2 (`FAIL` — Mathematics/Physics, Section 5, [line 165]): False total-angular-momentum statement and overbroad midplane claim for $\mathrm{H}_2^+$ $\pi$ Dirac eigenstates:**
    - *Reason:* Tagged `<span class="tag">derived</span>`, [line 165] states of `these 2p and π levels`: `The walls stay apart for the limits of the Dirac eigenstates, which are coupled in total angular momentum at every finite c.` Two errors:
      1. In $\mathrm{H}_2^+$ (`π` level), the two-centre potential breaks spherical symmetry ($[H, \mathbf{J}^2] \neq 0$), so Dirac eigenstates are **not** eigenstates of total angular momentum $j$; spin–orbit coupling splits them by the axial projection $|j_z| = |m + s_z|$ ($3/2$ vs $1/2$).
      2. In homonuclear $\mathrm{H}_2^+$ *without* the symmetry-breaking electric field ($F = 0$), the $\pi$ Dirac eigenstates still have definite $j_z$ and $\mathbf{s} \neq \mathbf{0}$, yet reflection symmetry forces $\mathbf{s}\cdot\mathbf{n} = 0$ on $z = 0$ ($\mathbf{s} \parallel \hat{\boldsymbol{\rho}}$, $\mathbf{n} = \hat{\mathbf{z}}$), so **both walls coincide on the midplane** at every $c$ and at $c = \infty$—contradicting `The walls stay apart for the limits of the Dirac eigenstates` and contradicting [line 579] (`Without the field both walls are the midplane`). In a field, only the $|j_z| = 3/2$ $\pi$ branch was computed.

  - **Defect M3 (`FAIL` — Mathematics, Section 6 inline SVG `aria-label`, [line 178]): Leftover false `its axial saddle` attribution for the polarisation wall:**
    - *Reason:* All plotted coordinates in the newly rendered SVG match Section 6's table (`A` at $(-4,0)$, `B` at $(+4,0)$, dashed midplane at $z = 0$, violet circle at $(1.6820, 2.6020)$, violet axis intercept at $z = 1.3656$, teal square at $(0.5703, 0)$), and the legend (`zero flux of ψ†ψ`, `zero flux of P`) is accurate. However, `aria-label` on [line 178] still reads `and the polarisation wall through its axial saddle`: $\mathbf{P}$ vanishes as $\rho^2$ along the entire axis ($D\mathbf{P}|_{\rho=0} = 0$), and the smooth 2D wall has no saddle; the axial saddle belongs to $\mathbf{P}/\rho^2$.

  - **Defect M4 (`FAIL` — Mathematics & Unlabelled Scope, "In Short" [line 112] and Section 5 [lines 160–161]): Missing positive-energy restriction on $\Gamma_e, |\varphi|^2 \to \rho_{\text{SP}}$ and $R = 0$ singularity in $\frac{1}{4}R^{2m}\nabla(f^2/R^{2m})$:**
    - *Reason 1 ([lines 112, 160]):* Section 8 ([line 594]) was corrected to say `for every positive-energy state (expected)`, but [line 112] (`As c grows the densities Γ_e and |φ|² go to Schrödinger–Pauli’s, so their walls are expected to go to Bader’s`, also stating the unproved density convergence without `expected`) and [line 160] omit `for positive-energy states`. Even under Section 1's regional hypothesis $E + 2c^2 - V > 0$, on any bounded region where $V(\mathbf{r}) \le -V_0 < 0$ (e.g. a ball $\{r < R\}$ around $-Z/r$, where $V_0 = Z/R$), negative-energy states with $E \in (-2c^2 - V_0, -2c^2]$ satisfy $E + 2c^2 - V > 0$ on $\Omega$ while $|\varphi|^2 \to 0$ as $c \to \infty$.
    - *Reason 2 ([line 161]):* Placing `away from the axis` after `which` (`𝐏 = (1/4) R^{2m} ∇(f² / R^{2m}) in the limit, which away from the axis and from the zeros of f is ...`) asserts the first equality on the axis $R = 0$, where $f^2/R^{2m}$ ($m > 0$) or $R^{2m}$ ($m < 0$) divides by zero.

  ---

  ### C. Editorial Points (Separated from Mathematics/Numbers)

  - **Editorial E1 — Dark-mode illegibility of the rendered SVG figure ([line 178]):**
    The page supports dark mode (`--surface: #161d24` on `.diagram-box`, [lines 6, 20, 47]), but the inline `<svg>` on [line 178] has a transparent canvas while its tick numbers, axis labels, and nuclear markers are hardcoded `#18202a` ([lines 356–527], `1.04 : 1` contrast against `#161d24`) and only the legend box is `#ffffff` ([line 528]). Adding `background:#ffffff;border-radius:8px;` to `<svg ... style="...">` matches [prior-qa-q021-boundary-laws.html].
  - **Editorial E2 — Unstated $\frac{1}{2}\lambda^2\psi_2$ normalization and outward $h_1$ convention in Section 2 ([lines 131–132]):**
    In Eq. (132), the unit coefficient on $+\delta\mathrm{L}[\psi_2]$ alongside $2\int_\Omega\mathrm{Re}(\psi_1^\dagger(E-H)\psi_1)\,dV$ requires $\psi_k = \left.\partial_\lambda^k\psi_\lambda\right|_{\lambda=0}$ ($\psi_\lambda = \psi + \lambda\psi_1 + \frac{1}{2}\lambda^2\psi_2 + \cdots$, verified against rigid translation on a held ball) rather than the perturbation expansion $\psi + \lambda\psi_1 + \lambda^2\psi_2 + \cdots$ (which would need $+2\delta\mathrm{L}[\psi_2]$), and requires $h_1$ to be outward. Stating this on [line 131] avoids a factor-of-2 misreading.
  - **Editorial E3 — Held-wall variation scope in Section 8 Row 4 ([line 593]) and `literal wall term` wording in Section 9 ([line 599]):**
    In Section 8 Row 4, $\int_\Omega\mathcal{L}_2\,dV$ is only stationary on $\partial_n(\bar{\psi}\psi) = 0$ under real-amplitude changes (not arbitrary $\delta\psi$), so adding `under those changes` matches Rows 2–3; in Section 9 ([line 599]), `in its literal form` (matching [line 119]) is clearer than `with its literal wall term` since literal $A$ has no wall term ([line 152]).

- **MINIMAL IMPLEMENTATION (`CODE CHANGES`):**
  Exact non-overlapping `old:` and `new:` strings copied from [research-dirac-walls.html]:

  ### Required Changes — Mathematics & Scope (`FAIL` fixes)

  1. **Defect M1 — Section 8 Table, Row 2 ([line 593]):**
     ```text
     old:
     <td>first-order: saddle over all changes (not examined within the weighted class); others: minimum under those real-amplitude changes</td><td>both signs</td>

     new:
     <td>first-order: saddle over all changes (not examined within the weighted class); <math><mrow><msub><mrow><mi>S</mi></mrow><mrow><mi>E</mi></mrow></msub></mrow></math> and <math><mrow><msub><mrow><mi>A</mi></mrow><mrow><mi>α</mi></mrow></msub></mrow></math>: minimum under those real-amplitude changes (<math><mrow><mo>−</mo><msub><mrow><mi>S</mi></mrow><mrow><mi>E</mi></mrow></msub></mrow></math>: maximum)</td><td>eliminated: both signs; first-order: both signs over all changes (not examined within the weighted class); <math><mrow><msub><mrow><mi>A</mi></mrow><mrow><mi>α</mi></mrow></msub></mrow></math>: minimum (<math><mrow><mo>≥</mo><mn>0</mn></mrow></math>) with the bilinear <math><mrow><mi>𝐏</mi></mrow></math> (not examined in section 7)</td>
     ```

  2. **Defect M2 — Section 5 angular-momentum coupling and $\pi$ midplane scope ([line 165]):**
     ```text
     old:
     The walls stay apart for the limits of the Dirac eigenstates, which are coupled in total angular momentum at every finite <math><mrow><mi>c</mi></mrow></math>. <span class="tag">derived</span>

     new:
     The walls stay apart for the limits of those Dirac eigenstates (for the π state, in a symmetry-breaking field; <math><mrow><mrow><mo>|</mo><msub><mrow><mi>j</mi></mrow><mrow><mi>z</mi></mrow></msub><mo>|</mo></mrow><mo>=</mo><mn>3</mn><mo>/</mo><mn>2</mn></mrow></math> computed), which spin–orbit coupling splits by total angular momentum (2p) or its axial projection (π) at every finite <math><mrow><mi>c</mi></mrow></math>. <span class="tag">derived</span>
     ```

  3. **Defect M3 — Section 6 inline SVG `aria-label` ([line 178]):**
     ```text
     old:
     and the polarisation wall through its axial saddle,

     new:
     and the polarisation wall through the axial saddle of P/ρ²,
     ```

  4. **Defect M4 — Positive-energy scope on [lines 112 and 160] and off-axis domain on [line 161]:**
     ```text
     old:
     <li><b>As c grows</b> the densities <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math> and <math><mrow><msup><mrow><mrow><mo>|</mo><mi>φ</mi><mo>|</mo></mrow></mrow><mrow><mn>2</mn></mrow></msup></mrow></math> go to Schrödinger–Pauli’s, so their walls are expected to go to Bader’s,

     new:
     <li><b>As c grows</b>, for positive-energy states, the densities <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math> and <math><mrow><msup><mrow><mrow><mo>|</mo><mi>φ</mi><mo>|</mo></mrow></mrow><mrow><mn>2</mn></mrow></msup></mrow></math> are expected to go to Schrödinger–Pauli’s and their walls to Bader’s,
     ```
     ```text
     old:
     <p>As <math><mrow><mi>c</mi><mo>→</mo><mo>∞</mo></mrow></math>, <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math> and <math><mrow><msup><mrow><mrow><mo>|</mo><mi>φ</mi><mo>|</mo></mrow></mrow><mrow><mn>2</mn></mrow></msup></mrow></math> become Schrödinger–Pauli’s density and their walls become Bader’s where the critical points stay non-degenerate <span class="tag">expected, not shown</span>.

     new:
     <p>As <math><mrow><mi>c</mi><mo>→</mo><mo>∞</mo></mrow></math>, for positive-energy states, <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math> and <math><mrow><msup><mrow><mrow><mo>|</mo><mi>φ</mi><mo>|</mo></mrow></mrow><mrow><mn>2</mn></mrow></msup></mrow></math> become Schrödinger–Pauli’s density and their walls become Bader’s where the critical points stay non-degenerate <span class="tag">expected, not shown</span>.
     ```
     ```text
     old:
     For an aligned Pauli state <math><mrow><mi>φ</mi><mo>=</mo><mi>f</mi><msup><mrow><mi>e</mi></mrow><mrow><mrow><mi>i</mi><mi>m</mi><mi>ϕ</mi></mrow></mrow></msup><mrow><mo>(</mo><mn>1</mn><mo>,</mo><mn>0</mn><mo>)</mo></mrow></mrow></math> with real <math><mrow><mi>f</mi></mrow></math>, <math><mrow><mi>𝐏</mi><mo>=</mo><mfrac><mrow><mn>1</mn></mrow><mrow><mn>4</mn></mrow></mfrac><msup><mrow><mi>R</mi></mrow><mrow><mrow><mn>2</mn><mi>m</mi></mrow></mrow></msup><mo>∇</mo><mrow><mo>(</mo><msup><mrow><mi>f</mi></mrow><mrow><mn>2</mn></mrow></msup><mo>/</mo><msup><mrow><mi>R</mi></mrow><mrow><mrow><mn>2</mn><mi>m</mi></mrow></mrow></msup><mo>)</mo></mrow></mrow></math> in the limit, which away from the axis and from the zeros of <math><mrow><mi>f</mi></mrow></math> is <math><mrow><mfrac><mrow><mn>1</mn></mrow><mrow><mn>2</mn></mrow></mfrac><msup><mrow><mi>f</mi></mrow><mrow><mn>2</mn></mrow></msup><mo>∇</mo><mi>ln</mi><mrow><mo>(</mo><mrow><mo>|</mo><mi>f</mi><mo>|</mo></mrow><mo>/</mo><msup><mrow><mi>R</mi></mrow><mrow><mi>m</mi></mrow></msup><mo>)</mo></mrow></mrow></math>

     new:
     For an aligned Pauli state <math><mrow><mi>φ</mi><mo>=</mo><mi>f</mi><msup><mrow><mi>e</mi></mrow><mrow><mrow><mi>i</mi><mi>m</mi><mi>ϕ</mi></mrow></mrow></msup><mrow><mo>(</mo><mn>1</mn><mo>,</mo><mn>0</mn><mo>)</mo></mrow></mrow></math> with real <math><mrow><mi>f</mi></mrow></math>, away from the axis <math><mrow><mi>𝐏</mi><mo>=</mo><mfrac><mrow><mn>1</mn></mrow><mrow><mn>4</mn></mrow></mfrac><msup><mrow><mi>R</mi></mrow><mrow><mrow><mn>2</mn><mi>m</mi></mrow></mrow></msup><mo>∇</mo><mrow><mo>(</mo><msup><mrow><mi>f</mi></mrow><mrow><mn>2</mn></mrow></msup><mo>/</mo><msup><mrow><mi>R</mi></mrow><mrow><mrow><mn>2</mn><mi>m</mi></mrow></mrow></msup><mo>)</mo></mrow></mrow></math> in the limit, which away from the zeros of <math><mrow><mi>f</mi></mrow></math> is <math><mrow><mfrac><mrow><mn>1</mn></mrow><mrow><mn>2</mn></mrow></mfrac><msup><mrow><mi>f</mi></mrow><mrow><mn>2</mn></mrow></msup><mo>∇</mo><mi>ln</mi><mrow><mo>(</mo><mrow><mo>|</mo><mi>f</mi><mo>|</mo></mrow><mo>/</mo><msup><mrow><mi>R</mi></mrow><mrow><mi>m</mi></mrow></msup><mo>)</mo></mrow></mrow></math>
     ```

  ### Recommended Editorial Changes

  1. **Editorial E1 — Dark-mode SVG background ([line 178]):**
     ```text
     old:
     between nuclei at z = -4 and 4" style="width:100%;height:auto;display:block;">

     new:
     between nuclei at z = -4 and 4" style="width:100%;height:auto;display:block;background:#ffffff;border-radius:8px;">
     ```

  2. **Editorial E2 — Explicit $\psi_2$ and $h_1$ convention in Section 2 ([line 131]):**
     ```text
     old:
     <p>Because the density vanishes on the whole region at <math><mrow><mi>λ</mi><mo>=</mo><mn>0</mn></mrow></math>, in the moving-wall formula the wall enters the second derivative only through a cross term, whatever fixes it:</p>

     new:
     <p>With <math><mrow><msub><mrow><mi>ψ</mi></mrow><mrow><mi>λ</mi></mrow></msub><mo>=</mo><mi>ψ</mi><mo>+</mo><mi>λ</mi><msub><mrow><mi>ψ</mi></mrow><mrow><mn>1</mn></mrow></msub><mo>+</mo><mfrac><mrow><mn>1</mn></mrow><mrow><mn>2</mn></mrow></mfrac><msup><mrow><mi>λ</mi></mrow><mrow><mn>2</mn></mrow></msup><msub><mrow><mi>ψ</mi></mrow><mrow><mn>2</mn></mrow></msub><mo>+</mo><mo>⋯</mo></mrow></math> and first-order outward normal wall motion <math><mrow><msub><mrow><mi>h</mi></mrow><mrow><mn>1</mn></mrow></msub></mrow></math>, because the density vanishes on the whole region at <math><mrow><mi>λ</mi><mo>=</mo><mn>0</mn></mrow></math>, in the moving-wall formula the wall enters the second derivative only through a cross term, whatever fixes it:</p>
     ```

  3. **Editorial E3 — Held-wall variation scope in Section 8 Row 4 ([line 593]) and literal $A$ phrasing in Section 9 ([line 599]):**
     ```text
     old:
     <td>minimum or maximum where <math><mrow><mrow><mi>ψ̄</mi><mi>ψ</mi></mrow></mrow></math> has one sign on the region; a saddle where it changes sign there, as in 2p<sub>1/2</sub> around a point nucleus</td>

     new:
     <td>under those changes, minimum or maximum where <math><mrow><mrow><mi>ψ̄</mi><mi>ψ</mi></mrow></mrow></math> has one sign on the region; a saddle where it changes sign there, as in 2p<sub>1/2</sub> around a point nucleus</td>
     ```
     ```text
     old:
     <li>Least squares: <math><mrow><mi>A</mi><mo>≥</mo><mn>0</mn></mrow></math> with its literal wall term. <span class="tag">derived</span></li>

     new:
     <li>Least squares: <math><mrow><mi>A</mi><mo>≥</mo><mn>0</mn></mrow></math> in its literal form. <span class="tag">derived</span></li>
     ```

- **VALIDATION:**
  1. **Mathematics re-derived and verified (`PASS`):**
     - *Gordon & elimination identities ([lines 121–122, 140–145, 152–155]):* $\mathbf{P}_k = \frac{c}{2}\bar{\psi}\sigma^{0k}\psi = -c\,\mathrm{Im}(\varphi^\dagger\sigma_k\chi) = M(\frac{1}{2}\partial_k|\varphi|^2 + \mathbf{s}_k)$ for $\chi^* = -\frac{i}{c}M\boldsymbol{\sigma}\cdot\nabla\varphi$; $\mathcal{L}_\varphi(\varphi,\chi^*+\eta) = -s_E(\varphi) + (E+2c^2-V)|\eta|^2$ pointwise for all $(\varphi,\eta)$; on solutions $s_E(\varphi) = \nabla\cdot\mathbf{P}$, $\frac{1}{2}\nabla\Gamma_e = \boldsymbol{\Omega} + 2\mathbf{P}$ ($\boldsymbol{\Omega} = -\mathbf{s}_4$), $\mathcal{L}_2|_{\text{sol}} = \frac{c^2}{2}\nabla^2(\bar{\psi}\psi)$, $|(H-E)\tilde{\psi}|^2 = c^2\sum_j|\partial_j\tilde{\psi}|^2 - c^2\nabla\cdot\boldsymbol{\Omega}(\tilde{\psi}) - 2c^2\nabla\cdot\mathbf{P}(\tilde{\psi}) + \cdots$, and all rows of Section 2, Section 3 ([line 145], including $\partial_E S_E = -\int_\Omega\Gamma_e\,dV$ and rigid-translation $\delta S_E = \int_\Omega\Gamma_e\mathbf{a}\cdot\nabla V\,dV$), and Section 4 ([line 153]).
     - *Exact central-field identities ([lines 161–169]):* Closed-subshell $s_r = \frac{(2j+1)(1+\kappa)g^2}{4\pi r}$; $P_r = c g(r)f(r)|\Omega_{\kappa m}|^2$ on all Dirac eigenstates (so $2p_{3/2}$ has $\mathbf{P} = -\frac{Z}{\gamma_2+2}|\varphi|^2\hat{\mathbf{r}} < 0$ everywhere off-axis at every $c$, hence no concentric or off-centre sphere at any $c$, and tends to $-\frac{1}{4}|\varphi|^2$ on $\Gamma_e$'s sphere $r = 2\gamma_2 - 2 \to 2$ bohr); for $s_{1/2}$ ($\kappa=-1$), $g'(r) = \frac{E+2c^2-V}{c}f(r)$ so $f(r_0)=0 \implies g'(r_0)=0 \implies \Gamma_e'(r_0)=0$ identically at the outer $2s$ sphere; Kramers superpositions within $2p_{1/2}$, $2p_{3/2}$, or $\pi_{3/2}$ preserve $\mathbf{s} \neq \mathbf{0}$.
     - *$\mathrm{H}_2^+$ $c$-scaling ([line 176]):* Proved analytically why the $|\varphi|^2$ bond-point shift from $\Gamma_e$ scales as $c^{-4}$ ($\nabla\varphi_0(\mathbf{r}_b) = \mathbf{0} \implies \nabla(|\chi|^2)(\mathbf{r}_b) = O(c^{-4})$), while off-axis $|\chi|^2 \approx \frac{1}{4c^2}|\nabla_\parallel\varphi_0|^2 \neq 0$ makes the $|\varphi|^2$ population difference scale as $c^{-2}$ and the relativistic $m = +1\downarrow$ spin–orbit component $u_2 = O(c^{-2})$ gives $s_z(0,z_b) = 2u_1 u_2 = O(c^{-2})$, making the $\mathbf{P}$ bond-point shift scale as $c^{-2}$.
  2. **Closed-form & SVG numbers verified by hand (`PASS`):**
     - $2p_{1/2}$ ($Z=1$): $r_{\mathbf{P}} = (1+\gamma)(1+\sqrt{2+2\gamma}) = 6 - 2\zeta^2 - \frac{13}{32}\zeta^4 - \cdots \implies$ `5.99989350`, `5.99999800`, `5.99999998`; $r_{\text{out},\Gamma_e} = 2 - \frac{11}{4}\zeta^2 - \frac{137}{64}\zeta^4 - \cdots \implies$ `1.9998535527` ([line 133]), `1.99985355`, `1.99999725`, `1.99999997` ([line 163]).
     - Closed $2p$ relative difference at $r = 2/Z$ ([line 167]): exact leading coefficient $(\frac{43}{48} - \frac{1}{4}\gamma_E - \frac{1}{4}\ln 2)\zeta^2 = 0.57824262\,\zeta^2$ and finite-$\zeta$ evaluation at $Z=80$ reproduce `3.079 × 10^{−5}`, `5.782 × 10^{−9}`, `0.1856`, and `3.701 × 10^{−5}`.
     - Closed $2s$ spheres at $c = 137.035999$ ([line 169]): exact match to all 8 entries (`1.999946748`, `1.999960061`, `3.999906809`, `0.020466186`, `0.021552309`, `0.041968445`) and to $Z r$ in [prior-qa-q021-boundary-laws.html].
     - Rendered SVG ([lines 178–576]): equal 1:1 scale (`28.1755` plot units/bohr), `z ∈ [-5, 8]`, `ρ ∈ [0, 10]`, unclipped curves, perpendicular axis intercepts, and exact marker alignment with [line 578].
  3. **Citations, novelty, and editorial rules (`PASS` except Defect M4 scope):**
     - Neutral-question `<h1>` and lede ([lines 105–108]), zero quotations of people, zero exclamation marks, explicit `no novelty is claimed` ([line 113]), full credit to [prior-qa-q021-boundary-laws.html] and [prior-JET_MAPPING.md] (matching `proved` vs `derived` statuses), and no claim beyond [zapata-abstracts.txt].
  4. **What was not or could not be checked:**
     - *Script execution:* None of the Wolfram Language or C17 scripts could be executed (`run_command` prohibited).
     - *Files inside `checks/`:* Without shell or directory-listing tools, the exact filenames inside `checks/` could not be enumerated or read. Consequently, the check pass counts (`36 of 36`, `41 of 41`, `31 of 31`, `13 of 13`, `29 of 29` on [line 614]), quadrature/FD/spline residuals (`1.2 × 10^{−11}`, `1.0 × 10^{−11}`, `4 × 10^{−12}`, `1.6 × 10^{−12}`..`−1.1 × 10^{−13}`, `3.8 × 10^{−8}`), off-centre ball and packet parameters/digits ([lines 130, 134]), exact quadrature digits in [line 587] beyond analytic 3–4-figure verification, the evaluation point for `0.287` and three-plane-wave helicity check ([line 594]), C17 $\mathrm{H}_2^+$ digits beyond $c^{-2}$/$c^{-4}$ scaling and SVG consistency ([lines 175, 578]), and provenance commit hashes (`5b092c5`, `15395ed`, `tools/research/dirac_second` on [line 615]) could not be cross-read against raw `checks/` files.
     - *External paths and unread full texts (not followed per instructions):* `../assets/fonts/fonts.css`, `../commentary-anderson-ayers-divergence/`, `../commentary-cioslowski-dirac/`, `../qa-q021-boundary-laws/` (beyond the local copy [prior-qa-q021-boundary-laws.html]), `../bg-schrodinger-dirac/`, site navigation links, the research solver's notes ([line 599]), Lean/markdown paths cited inside [prior-JET_MAPPING.md], and the full texts of Cioslowski & Karwowski, Anderson & Ayers (2011, 2018), Pilmé et al. (2014), Zapata-Escobar & Maldonado (2025, 2026a, 2026b), and Dolbeault, Esteban & Séré (`arXiv:2206.06327`).

- **OPEN QUESTIONS:**
  - `None`.
