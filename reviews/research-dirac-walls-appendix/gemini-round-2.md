**Verdict: FAIL**

I cannot run the Wolfram Language or C17 scripts (shell execution is prohibited for this review). I ran no commands, modified no files, delegated nothing, and read only files inside the current working directory.

---

- **GOAL:**
  - Verify by independent first-principles derivation whether each finding of [earlier-review.md] is now stated truthfully in [research-dirac-walls.html].
  - Execute a fresh adversarial review of all mathematics, numerical values, prior-work credits ([prior-qa-q021-boundary-laws.html], [prior-JET_MAPPING.md], [zapata-abstracts.txt]), and editorial rules across [research-dirac-walls.html].
  - Deliver a `PASS`/`FAIL` verdict, exact `old:` and `new:` HTML strings for every required change, and an explicit list of what was not or could not be checked.

- **ASSUMPTIONS:**
  - Hartree atomic units ($\hbar = m_e = |e| = 1$), energy $E = \mathcal{E} - c^2$ from rest energy, real scalar potential $V$, standing region hypothesis $E + 2c^2 - V > 0$ ([research-dirac-walls.html]), Dirac–Pauli matrices $\beta = \mathrm{diag}(I_2, -I_2)$, $\alpha_k = \begin{pmatrix}0 & \sigma_k \\ \sigma_k & 0\end{pmatrix}$, $\Sigma_k = \mathrm{diag}(\sigma_k, \sigma_k)$, $\bar{\psi} = \psi^\dagger\beta$, $\sigma^{0k} = i\alpha_k$ (unstated on the page; required for [research-dirac-walls.html]), and $\varepsilon_{123} = +1$.
  - Variations $\delta^k F = \left.\frac{d^k}{d\lambda^k}F(\lambda)\right|_{\lambda=0}$, outward unit normal $\mathbf{n}$ on $\partial\Omega$, and first-order outward normal wall speed $h_1$.
  - Tool constraint: `read_file` is the only file-reading tool available in this environment, requires an absolute path inside `/home/ecbrown/.cache/qtaim-180/agy-dirac2/in/`, and returns `path is a directory, not a file` on `checks` without enumerating directory entries.

- **PLAN:**
  1. Audit every finding from [earlier-review.md] against the revised [research-dirac-walls.html] by independent derivation (including the exact leading asymptotic radius of the inner $2p_{1/2}$ zero-flux sphere).
  2. Re-derive from scratch every Euler–Lagrange equation, divergence ordering, boundary term, Gordon identity, $c \to \infty$ limit, moving-wall second variation, signature claim, exact Dirac–Coulomb sphere radius, and axial symmetry asymptotics on the page.
  3. Re-compute closed-form numbers by hand to full printed precision and verify scaling laws and signs where `checks/` filenames cannot be listed.
  4. Check all citations, novelty boundaries, and editorial rules, then provide exact `old:`/`new:` replacements and list unchecked items.

- **RISKS:**
  - **Audit of [earlier-review.md] findings on the revised page (what is now true vs still defective):**
    1. *Held squared Dirac action paired with $\bar{\psi}$ ([research-dirac-walls.html]):* **Fixed and true.** On a held $\partial_n(\bar{\psi}\psi)=0$ wall, $\delta^2\int_\Omega\mathcal{L}_2\,dV = 2c^2\int_\Omega(\bar{\psi}\psi)|\nabla\eta|^2\,dV$, which is a minimum where $\bar{\psi}\psi > 0$, a maximum where $\bar{\psi}\psi < 0$, and a saddle where $\bar{\psi}\psi$ changes sign in $\Omega$. For hydrogen-like $2p_{1/2}$ ($0 < Z < c$), $(\bar{\psi}\psi)/\Gamma_e \to -\gamma = -\sqrt{1 - Z^2/c^2} < 0$ as $r \to 0$ while $\bar{\psi}\psi > 0$ near the $\partial_n(\bar{\psi}\psi)=0$ sphere, so it is indeed a saddle.
    2. *Sign of $E + 2c^2 - V$ ([research-dirac-walls.html], [line 101]):* **Fixed and true.** Section 1 imposes $E + 2c^2 - V > 0$ on the region considered (true whenever $V \le 0$ and $E > -2c^2$) and explicitly notes that $M$ and the elimination fail where the bracket vanishes and the sign statements of Sections 3, 8, and 9 fail where it is negative; Section 9 repeats the condition explicitly.
    3. *Translation derivatives at a point nucleus ([research-dirac-walls.html]):* **Fixed and true.** With $\psi_\lambda(\mathbf{r})=\psi(\mathbf{r}-\lambda\mathbf{a})$ and $\Omega_\lambda = \Omega + \lambda\mathbf{a}$, $\mathrm{L}(\lambda) = \int_\Omega \Gamma_e(\mathbf{u})[V(\mathbf{u}) - V(\mathbf{u}+\lambda\mathbf{a})]\,d^3u$. Near $V = -Z/r$, $\Gamma_e \sim C r^{2\gamma-2}$ ($\gamma = \sqrt{\kappa^2 - Z^2/c^2}$) and $|(\mathbf{a}\cdot\nabla)^n V| \sim r^{-1-n}$, so $\int r^{2\gamma-1-n}\,dr$ converges absolutely iff $n < 2\gamma$. For $s_{1/2}$ and $p_{1/2}$ ($|\kappa|=1, 0 < 2\gamma < 2$), at most $n=1$ converges (and only when $\gamma > 1/2$); by Newton's shell theorem on the spherically symmetric $|\kappa|=1$ density, $\mathrm{L}(\lambda) = -\frac{4\pi C_0 Z|\mathbf{a}|^{2\gamma}}{2\gamma(2\gamma+1)}|\lambda|^{2\gamma} + O(\lambda^2)$, so $\left.\frac{d^2\mathrm{L}}{d\lambda^2}\right|_0$ indeed diverges along any nonzero shift.
    4. *Dilation radial-vs-spinor proportionality ([research-dirac-walls.html]):* **Fixed and true.** Under $\psi_\lambda(\mathbf{r}) = e^{3\lambda/2}\psi(e^\lambda\mathbf{r}), \Omega_\lambda = e^{-\lambda}\Omega$ about $V = -Z/r$, $\mathrm{L}(\lambda) = (e^\lambda - 1)\int_\Omega [-E|\varphi|^2 - (E+2c^2)|\chi|^2]\,dV$. For $n_r = 0$ ($\kappa < 0$: $1s_{1/2}, 2p_{3/2}$), $f(r)/g(r) = -\frac{c\lambda_D}{\mathcal{E}+c^2} = -\sqrt{\frac{-E}{E+2c^2}}$ is constant and $\chi(\mathbf{r}) = -i\frac{f}{g}(\boldsymbol{\sigma}\cdot\hat{\mathbf{r}})\varphi(\mathbf{r})$; unitarity of $\boldsymbol{\sigma}\cdot\hat{\mathbf{r}}$ gives $|\chi|^2 = \frac{-E}{E+2c^2}|\varphi|^2$ pointwise while $\chi$ and $\varphi$ are not proportional.
    5. *Inner zero-flux sphere of $\Gamma_e$ in hydrogen $2p_{1/2}$ ([research-dirac-walls.html], [lines 63–64], [line 88]):* **Fixed and true.** For $Z=1$ $2p_{1/2}$ ($\kappa=+1$), setting $a_1 = 1$ gives $g(r) = r^{\gamma-1}e^{-\lambda_D r}(a_0 + r)$ and $f(r) = r^{\gamma-1}e^{-\lambda_D r}(b_0 + b_1 r)$ with $a_0 = \frac{3}{4c^2} + O(c^{-4})$, $b_0 = \frac{3}{2c} + O(c^{-3})$, $b_1 = -\frac{1}{4c} + O(c^{-3})$, and $2\gamma - 2 = -\frac{1}{c^2} + O(c^{-4})$. Expanding $e^{-2\lambda_D r}[(a_0+r)^2 + (b_0+b_1 r)^2]$ for $r = u/c^2$ yields $\frac{9}{4c^2} - \frac{3}{2c^2}r + r^2 + O(c^{-4})$ (the earlier review omitted the $-\frac{3}{2c^2}r$ term coming from $-r b_0^2 + 2a_0 r + 2b_0 b_1 r$). Differentiating $r^{-1/c^2}(\frac{9}{4c^2} - \frac{3}{2c^2}r + r^2)$ gives $-\frac{9}{4c^4 r} - \frac{3}{2c^2} + 2r = 0$, i.e. $8u^2 - 6u - 9 = (2u - 3)(4u + 3) = 0$, so $r_{\text{in}} = \frac{3}{2c^2} + O(c^{-4}) = 7.988 \times 10^{-5}$ bohr (a minimum shrinking to the nucleus as $c \to \infty$), and the page avoids printing the wrong formula while accurately distinguishing the inner and outer spheres.
    6. *Normalization notes, neutral-question lede, `JET_MAPPING` credits, Dolbeault–Esteban–Séré tag, and three-item `zapata-abstracts.txt` citation ([lines 1, 6–9, 13, 31, 35, 88, 101, 111]):* **Fixed and true.**
    7. *Items from [earlier-review.md] that remain unaddressed and still break claims/rules:* undefined $\sigma^{0k}$ in [line 22], unlabelled claim beyond abstracts in [line 47], unlabelled $c\to\infty$ wall limit and $\ln(f/R^m)$ sign domain in [lines 61–62], and overbroad `others: extremum` / `every state` / aligned-Pauli domain in [lines 95–96].

  - **New & remaining defects found in the fresh adversarial pass (`FAIL` triggers):**
    1. **False Section 1 heading (`1. Four actions with the same equations`, [line 18]):** The four actions in Section 1 do **not** have the same Euler–Lagrange equations. Least squares $|(H - E)\psi|^2$ (and $A_\alpha, A_g$) has the second-order equation $(H - E)^2\psi = 0$; at $V = 0, E = 0$, $\psi = (-z^2\xi, \frac{i}{c}z\xi)$ ($\xi \neq 0$) satisfies $(H - 0)^2\psi = 0$ everywhere while $(H - 0)\psi = (\xi, 0) \neq 0$. Squared Dirac $\mathcal{L}_2$ has $[-c^2\nabla^2 + c^4 - (E + c^2 - V)^2 - ic(\boldsymbol{\alpha}\cdot\nabla V)]\psi = 0$; at $V = 0$, every negative-energy eigenstate of total energy $-(E + c^2)$ solves $\mathcal{L}_2$'s equation at parameter $E$ while $(H - E)\psi = -2(E + c^2)\psi \neq 0$. What all four share is that they are **stationary on Dirac solutions**.
    2. **Unsigned / sign-ambiguous layer coordinate $t$ in Section 7 ([line 86]):** Defines $\chi = (t + mt^2/2)e^{-(mt)^4}$ with `t the distance from the wall`. Distance from $\partial\Omega$ is $|r - R| \ge 0$, which is not $C^1$ across the moving wall (making $\nabla\cdot(M|\varphi|^2\nabla\chi)$ on $\partial\Omega$ in [line 87] undefined) and has $\partial_n t = -1$ from inside $\Omega = \{r < R\}$. Inward signed distance $t = R - r$ likewise has $\partial_n t = -1$, reversing the sign of $\delta(-S_E) = \oint_{\partial\Omega}M|\varphi|^2\partial_n\chi\,dS$, $\delta A_g = -c^2\oint_{\partial\Omega}\Gamma_e\partial_n\chi\,dS$, $h_1$, and all eight `second variation` entries of [line 89]. Both [line 87] and [line 89] require $t$ to be the **signed outward distance** from the wall ($t = r - R$ on the spheres, $\nabla t = \mathbf{n}$ on $\partial\Omega$).
    3. **False statement that $\mathbf{P}$ has a saddle on the axis in the $\mathrm{H}_2^+$ $\pi$ state ($j_z = 3/2$) ([lines 78–80]):** Contrasts $\Gamma_e$ (`vanishes on the axis`) with $\mathbf{P}$ (`while P has a saddle on the axis`). For any cylindrically symmetric state with $j_z = 3/2$ at any $c \le \infty$, $J_z = L_z + \frac{1}{2}\Sigma_z = \frac{3}{2}$ forces $\psi = (R u_1 e^{i\phi}, R^2 u_2 e^{2i\phi}, i R w_1 e^{i\phi}, i R^2 w_2 e^{2i\phi})^T$, whence $\mathbf{P}_z(R,z) = -c R^2 u_1 w_1 + O(R^4) = O(R^2)$ and $\mathbf{P}_R(R,z) = -c R^3(u_1 w_2 + u_2 w_1) = O(R^3)$. Thus $\mathbf{P}$ **also vanishes identically along the entire axis $R = 0$** with $D\mathbf{P}|_{R=0} \equiv 0$; it is the **rescaled field $\mathbf{P}/R^2$** (defining the off-axis trajectories) that has the isolated hyperbolic saddle on the axis at $z = 0.570466$ ($c=\infty$) / $0.570467$ ($c=137.035999$).
    4. **Undefined $\sigma^{0k}$ (and $\bar{\psi}$ used before definition) in Section 1 ([lines 21–22]):** Under $\sigma^{\mu\nu} = -\frac{i}{2}[\gamma^\mu,\gamma^\nu]$ (Weinberg/Srednicki), $\frac{c}{2}\bar{\psi}\sigma^{0k}\psi = +c\,\mathrm{Im}(\varphi^\dagger\sigma_k\chi)$ has the opposite sign; $\bar{\psi} = \psi^\dagger\beta$ and $\sigma^{0k} = i\alpha_k$ must be stated where first used.
    5. **Domain of $\ln(f/R^m)$ for real $f < 0$ and axis vanishing of the aligned-Pauli multiplier ([line 62], [line 96]):** For real $f$ taking negative values (including Condon–Shortley $2p_{3/2}, m_j = 3/2$ where $Y_{1,1} < 0$ for $R > 0$, or $3p_{3/2}, m_j = 3/2$ beyond its radial node), $\ln(f/R^m)$ is not real-valued; $\ln(|f|/R^m)$ away from $f = 0$ and $R = 0$ (or $\frac{1}{4}R^{2m}\nabla((f/R^m)^2)$) is required, and in [line 96] the multiplier vanishes on $R = 0$ (and at $f = 0$ for the $\ln$ form).
    6. **Overbroad held-wall `others: extremum` in Section 8 ([line 95]):** Neither $S_E$ nor $A_\alpha$ is stationary over all spinor changes on $\mathbf{P}\cdot\mathbf{n} = 0$ ([line 46] Row 3 requires $\chi = 0$); unlike Row 3 (`minimum under those changes`), Row 2 omits `under their real-amplitude changes`.
    7. **Unlabelled statements & claim beyond seen abstracts ([line 47], [line 61], [line 96]):** [Line 47] asserts without an unverified tag or unread-original note that $\mathbf{s}$ `is of the kind` in Pilmé et al. (2014, search summary of abstract only) and Anderson & Ayers (2011/2018, abstracts only); [line 61] states $c\to\infty$ wall convergence of $\mathbf{P}$ without `<span class="tag">expected, not shown</span>`; [line 96] says $\Gamma_e$ goes to Schrödinger–Pauli's density `for every state` (false for negative-energy states and unlabelled as `(expected)` for positive-energy states).

- **MINIMAL IMPLEMENTATION (`CODE CHANGES`):**
  Every required change in [research-dirac-walls.html] as exact `old:` and `new:` strings copied from the HTML:

  1. **Section 1 heading ([line 18]):**
     ```text
     old:
     <h2>1. Four actions with the same equations</h2>

     new:
     <h2>1. Four actions stationary on Dirac solutions</h2>
     ```

  2. **Define $\bar{\psi}$ and $\sigma^{0k}$ before Eq. (22) ([line 21]):**
     ```text
     old:
     <p>The polarisation field is the Gordon bilinear, equal for <math><mrow><mi>χ</mi></mrow></math> from the lower equation to a weighted flux of <math><mrow><msup><mrow><mrow><mo>|</mo><mi>φ</mi><mo>|</mo></mrow></mrow><mrow><mn>2</mn></mrow></msup></mrow></math> plus a spin term:</p>

     new:
     <p>With <math><mrow><mi>ψ̄</mi><mo>=</mo><msup><mrow><mi>ψ</mi></mrow><mrow><mo>†</mo></mrow></msup><mi>β</mi></mrow></math> and <math><mrow><msup><mrow><mi>σ</mi></mrow><mrow><mrow><mn>0</mn><mi>k</mi></mrow></mrow></msup><mo>=</mo><mi>i</mi><msub><mrow><mi>α</mi></mrow><mrow><mi>k</mi></mrow></msub></mrow></math>, the polarisation field is the Gordon bilinear, equal for <math><mrow><mi>χ</mi></mrow></math> from the lower equation to a weighted flux of <math><mrow><msup><mrow><mrow><mo>|</mo><mi>φ</mi><mo>|</mo></mrow></mrow><mrow><mn>2</mn></mrow></msup></mrow></math> plus a spin term:</p>
     ```

  3. **Qualify and label the SO-ZORA comparison to unread full texts ([line 47]):**
     ```text
     old:
     Its spin term is of the kind that <a href="../commentary-cioslowski-dirac/">the Dirac boundary page</a> records for the zeroth-order regular approximation with spin–orbit coupling, where spin-current terms enter the boundary (Pilmé and others; Anderson and Ayers).</p>

     new:
     Its spin term resembles the spin-current boundary terms reported on <a href="../commentary-cioslowski-dirac/">the Dirac boundary page</a> for the zeroth-order regular approximation with spin–orbit coupling (Pilmé and others; Anderson and Ayers; originals not read here) <span class="tag">expected, not shown</span>.</p>
     ```

  4. **Label $c \to \infty$ $\mathbf{P}$-wall convergence and fix the real-logarithm domain for aligned Pauli states ([lines 61–62]):**
     ```text
     old:
     The polarisation field becomes <math><mrow><mfrac><mrow><mn>1</mn></mrow><mrow><mn>4</mn></mrow></mfrac><mo>∇</mo><msup><mrow><mrow><mo>|</mo><mi>φ</mi><mo>|</mo></mrow></mrow><mrow><mn>2</mn></mrow></msup><mo>+</mo><mfrac><mrow><mn>1</mn></mrow><mrow><mn>2</mn></mrow></mfrac><mi>𝐬</mi></mrow></math>, so its wall becomes Bader’s only where <math><mrow><mi>𝐬</mi><mo>⋅</mo><mi>n</mi></mrow></math> goes to zero.</p>

     new:
     The polarisation field becomes <math><mrow><mfrac><mrow><mn>1</mn></mrow><mrow><mn>4</mn></mrow></mfrac><mo>∇</mo><msup><mrow><mrow><mo>|</mo><mi>φ</mi><mo>|</mo></mrow></mrow><mrow><mn>2</mn></mrow></msup><mo>+</mo><mfrac><mrow><mn>1</mn></mrow><mrow><mn>2</mn></mrow></mfrac><mi>𝐬</mi></mrow></math>, so its wall is expected to become Bader’s only where <math><mrow><mi>𝐬</mi><mo>⋅</mo><mi>n</mi></mrow></math> goes to zero <span class="tag">expected, not shown</span>.</p>
     ```
     ```text
     old:
     <math><mrow><mi>𝐏</mi><mo>=</mo><mfrac><mrow><mn>1</mn></mrow><mrow><mn>2</mn></mrow></mfrac><msup><mrow><mi>f</mi></mrow><mrow><mn>2</mn></mrow></msup><mo>∇</mo><mi>ln</mi><mrow><mo>(</mo><mi>f</mi><mo>/</mo><msup><mrow><mi>R</mi></mrow><mrow><mi>m</mi></mrow></msup><mo>)</mo></mrow></mrow></math> in the limit (<math><mrow><mi>R</mi></mrow></math> the distance from the axis)

     new:
     <math><mrow><mi>𝐏</mi><mo>=</mo><mfrac><mrow><mn>1</mn></mrow><mrow><mn>4</mn></mrow></mfrac><msup><mrow><mi>R</mi></mrow><mrow><mrow><mn>2</mn><mi>m</mi></mrow></mrow></msup><mo>∇</mo><mrow><mo>(</mo><msup><mrow><mi>f</mi></mrow><mrow><mn>2</mn></mrow></msup><mo>/</mo><msup><mrow><mi>R</mi></mrow><mrow><mrow><mn>2</mn><mi>m</mi></mrow></mrow></msup><mo>)</mo></mrow><mo>=</mo><mfrac><mrow><mn>1</mn></mrow><mrow><mn>2</mn></mrow></mfrac><msup><mrow><mi>f</mi></mrow><mrow><mn>2</mn></mrow></msup><mo>∇</mo><mi>ln</mi><mrow><mo>(</mo><mrow><mo>|</mo><mi>f</mi><mo>|</mo></mrow><mo>/</mo><msup><mrow><mi>R</mi></mrow><mrow><mi>m</mi></mrow></msup><mo>)</mo></mrow></mrow></math> away from <math><mrow><mi>f</mi><mo>=</mo><mn>0</mn></mrow></math> and <math><mrow><mi>R</mi><mo>=</mo><mn>0</mn></mrow></math> in the limit (<math><mrow><mi>R</mi></mrow></math> the distance from the axis)
     ```

  5. **State accurately that $\mathbf{P}$ also vanishes on the axis in the $j_z = 3/2$ $\pi$ state and $\mathbf{P}/R^2$ has the axial saddle ([lines 78–80]):**
     ```text
     old:
     At R = 8 in a field of 0.002 a.u. the density has a ring of saddle points and vanishes on the axis, while <math><mrow><mi>𝐏</mi></mrow></math> has a saddle on the axis; the walls stay far apart at c = ∞ (computed):</p>

     new:
     At R = 8 in a field of 0.002 a.u. both the density and <math><mrow><mi>𝐏</mi></mrow></math> vanish on the axis (<math><mrow><mi>R</mi><mo>=</mo><mn>0</mn></mrow></math>), the density has a ring of saddle points, and the rescaled flow <math><mrow><mi>𝐏</mi><mo>/</mo><msup><mrow><mi>R</mi></mrow><mrow><mn>2</mn></mrow></msup></mrow></math> has a saddle on the axis; the walls stay far apart at c = ∞ (computed):</p>
     ```
     ```text
     old:
     and of P (teal, through its axial saddle).

     new:
     and of P (teal, through the axial saddle of P/R²).
     ```
     ```text
     old:
     <th class="num">axial saddle of <math><mrow><mi>𝐏</mi></mrow></math></th>

     new:
     <th class="num">axial saddle of <math><mrow><mi>𝐏</mi><mo>/</mo><msup><mrow><mi>R</mi></mrow><mrow><mn>2</mn></mrow></msup></mrow></math></th>
     ```

  6. **Specify signed outward distance $t$ in Section 7 so $\chi$ is smooth across the wall and matches every sign in the table ([line 86]):**
     ```text
     old:
     (<math><mrow><mi>t</mi></mrow></math> the distance from the wall, where <math><mrow><mi>χ</mi></mrow></math> vanishes),</p>

     new:
     (<math><mrow><mi>t</mi></mrow></math> the signed outward distance from the wall, where <math><mrow><mi>χ</mi></mrow></math> vanishes),</p>
     ```

  7. **Fix held-wall extremum scope, positive-energy `(expected)` density limit, and off-axis aligned-Pauli domain in Section 8 ([lines 95–96]):**
     ```text
     old:
     <td>first-order: saddle over all changes (not examined within the weighted class); others: extremum</td>

     new:
     <td>first-order: saddle over all changes (not examined within the weighted class); others: extremum under those real-amplitude changes</td>
     ```
     ```text
     old:
     <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math> has the merit that its density goes to Schrödinger–Pauli’s for every state;

     new:
     <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math> has the merit that its density goes to Schrödinger–Pauli’s for every positive-energy state (expected);
     ```
     ```text
     old:
     for the aligned Pauli states it is a positive multiple of a gradient.</p></div>

     new:
     for the aligned Pauli states, away from the axis, it is a positive multiple of a gradient.</p></div>
     ```

- **VALIDATION:**
  1. **Mathematics re-derivations verified:**
     - *Polarisation / Gordon identities ([lines 22–23], [line 56]):* Under $\bar{\psi} = \psi^\dagger\beta$ and $\sigma^{0k} = i\alpha_k$ (Change 2), $\frac{c}{2}\bar{\psi}\sigma^{0k}\psi = -c\,\mathrm{Im}(\varphi^\dagger\sigma_k\chi) = M(\frac{1}{2}\partial_k|\varphi|^2 + \mathbf{s}_k)$ for $\chi = -\frac{i}{c}M(\boldsymbol{\sigma}\cdot\nabla\varphi)$, and on any stationary Dirac solution $\mathrm{Im}[\psi^\dagger\alpha_i(H - E)\psi] = 0 \implies \mathbf{P} = \frac{1}{4}(\nabla\Gamma_e + 2\mathbf{s}_4) = \frac{1}{4}\nabla\Gamma_e - \frac{1}{2}\boldsymbol{\Omega}$ (remaining gauge invariant under $-i\nabla \to -i\nabla + \mathbf{A}$, [line 106]).
     - *First-order action ([lines 29–36]):* Verified $\delta\mathrm{L} = -c\oint_{\partial\Omega}\mathrm{Im}(\psi^\dagger\boldsymbol{\alpha}\cdot\mathbf{n}\,\psi_1)\,dS$, exact vanishing under $\psi_\lambda = (1+\lambda w)\psi$, $\beta$-weighted $\delta\mathrm{L} = -2\oint_{\partial\Omega}w\mathbf{P}\cdot\mathbf{n}\,dS$, phase linearity $\mathrm{L}(\lambda) = -\lambda\oint_{\partial\Omega}\theta\mathbf{j}\cdot\mathbf{n}\,dS$ (including at point nuclei for all $Z < c$), rigid translation with cross term $-2\oint(\mathbf{a}\cdot\mathbf{n})\Gamma_e(\mathbf{a}\cdot\nabla V)\,dS$ and point-nucleus divergence for $n \ge 2\gamma$, norm-preserving Coulomb dilation, moving-wall $\delta^2\mathrm{L}$ (independent of second-order wall motion $h_2$), and interior-packet saddle property.
     - *Eliminated & least-squares & $\bar{\psi}$-squared actions ([lines 41–56]):* Verified $\mathcal{L}_\varphi = \mathcal{L}_D - \nabla\cdot\mathbf{P} = -s_E(\varphi) + (E+2c^2-V)|\eta|^2$, all six rows of [line 46], $|(H-E)\psi|^2 = c^2\sum_j|\partial_j\psi|^2 + c^2\nabla\cdot\mathbf{s}_4 - 2c^2\nabla\cdot\mathbf{P} + \dots$ yielding $A_\alpha$ and $A_g$ in [line 54], and $\mathcal{L}_2|_{\text{sol}} = \frac{c^2}{2}\nabla^2(\bar{\psi}\psi)$.
     - *Wall-tied second variations ([lines 86–88]):* On the carried walls, $-S_E(\Omega_\lambda, w_\lambda\varphi) = \int_{\Omega_\lambda} w_\lambda\nabla\cdot(M|\varphi|^2\nabla w_\lambda)\,dV$ and $A_g(\Omega_\lambda, w_\lambda\psi) = -c^2\int_{\Omega_\lambda} w_\lambda\nabla\cdot(\Gamma_e\nabla w_\lambda)\,dV$, yielding both displayed equations of [line 87] and (with signed outward $t = r - R$, Change 6) $h_1 \approx +12$ ($\mathbf{P}$ wall) and $h_1 \approx +4$ ($\Gamma_e$ wall).
  2. **Closed-form numerical checks (by hand, without running scripts):**
     - *Hydrogen $2p_{1/2}$ spheres ([line 34], [line 64]):* $r_{\mathbf{P}} = (1+\gamma)(1+\sqrt{2+2\gamma})/Z = 6 - 2c^{-2} - \frac{13}{32}c^{-4} + \dots$ gives `5.99989350`, `5.99999800`, `5.99999998`; $r_{\text{out},\Gamma_e} = 2 - \frac{11}{4}c^{-2} - \frac{547}{512}c^{-4} + \dots$ gives `1.9998535527` (`1.99985355`), `1.99999725`, `1.99999997` (exact match to all 10 and 8 printed digits).
     - *Closed $2p$ relative differences at $r = 2/Z$ ([line 68]):* Leading coefficient $(\frac{43}{48} - \frac{1}{4}\gamma_E - \frac{1}{4}\ln 2)(Z/c)^2 = 0.57824262\,(Z/c)^2$ and finite-$\zeta$ evaluation at $Z=80$ reproduce `3.079 × 10^{−5}`, `5.782 × 10^{−9}`, `0.1856`, and `3.701 × 10^{−5}` to every printed digit.
     - *Closed $2s$ spheres at $c = 137.035999$ ([line 70]):* $r_{\text{in},\mathbf{P}} = \frac{N^2(N-1)}{2Z} = 2 - c^{-2} - \frac{5}{32}c^{-4} + \dots$ gives `1.999946748` ($Z=1$) and `0.020466186` ($Z=80$); $r_{\text{out}} = \frac{N(N+2)(N-1)}{2Z} = 4 - \frac{7}{4}c^{-2} - \frac{15}{64}c^{-4} + \dots$ gives `3.999906809` ($Z=1$) and `0.041968445` ($Z=80$); $r_{\text{in},\Gamma_e} = 2 - \frac{3}{4}c^{-2} + O(c^{-4})$ gives `1.999960061` ($Z=1$), and $80 \times 0.021552309 = 1.7242$ matches [prior-qa-q021-boundary-laws.html].
     - *Section 6 $\mathrm{H}_2^+$ & Section 7 wall-tied variations ([line 76], [line 80], [line 89]):* Verified all $c^{-2}$ and $c^{-4}$ ratios in [line 76], LCAO geometry/signs in [line 80], and all 24 entries of [line 89] (with norm $\int\Gamma_e\,dV = 16/3$ and signed outward $t = r - R$).
  3. **What was not or could not be checked:**
     - *Script execution:* None of the Wolfram Language or C17 check scripts could be run (`run_command` prohibited).
     - *Files inside `checks/`:* Because no directory-listing/glob tool is available without shell commands and candidate filename probes did not hit the exact names inside `checks/`, the raw committed scripts and output logs in `checks/` could not be read directly. In particular, the check pass counts (`36 of 36`, `41 of 41`, `31 of 31`, `13 of 13`, `29 of 29` on [line 116]), quadrature residuals (`1.2 × 10^{−11}`, `1.0 × 10^{−11}`, `4 × 10^{−12}`, `3.8 × 10^{−8}`), specific off-centre ball and packet parameters/values ([line 31], [line 35]), the evaluation point for `0.287` and three-plane-wave helicity check ([line 96]), provenance commit hashes (`5b092c5`, `15395ed`, `tools/research/dirac_second` on [line 117]), and raw C17 $\mathrm{H}_2^+$ digits beyond scaling/sign/LCAO consistency ([line 76], [line 80]) could not be cross-read against `checks/`.
     - *Unexpanded SVG slot ([line 79]):* `<svg ...><text ...>research-dirac-walls-pi</text></svg>` contains only its placeholder label in this source fragment; the rendered SVG curves described in `<figcaption>` are not in the working directory and must be verified after figure injection before publication.
     - *Paths outside the current working directory and external full texts (not followed per instructions):* `../commentary-anderson-ayers-divergence/`, `../commentary-cioslowski-dirac/`, `../bg-schrodinger-dirac/`, the research solver's notes ([line 101]), repository Lean/markdown paths named in [prior-JET_MAPPING.md], and the full texts of Cioslowski & Karwowski, Anderson & Ayers (2011, 2018), Pilmé et al. (2014), Zapata-Escobar & Maldonado (2025, 2026a, 2026b), and Dolbeault, Esteban & Séré (`arXiv:2206.06327`).

- **OPEN QUESTIONS:**
  - `None` (ensure the site build expands the `research-dirac-walls-pi` SVG placeholder on [line 79] into the actual meridian plot before publishing).
