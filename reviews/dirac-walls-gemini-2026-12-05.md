# Dirac walls page (dev-site-dirac2 781b74b): review by Gemini (agy, gemini-4-carbon-high), 2026-12-05

Verdict: FAIL. Five mathematical claims, normalisation and credit points are in the report below; they are being
adjudicated by a separate agent (adjudication in ~/.cache/qtaim-180/agy-dirac/adjudication.md) before any change.
The page is not published and its review.status is not passed.

## Gemini's report, as received
**Verdict: FAIL**

I cannot run the Wolfram or C17 scripts (shell execution is disabled for this review), and I modified no files and delegated nothing.

---

- **GOAL:**
  - Independently review [research-dirac-walls.html] before publication, actively attempting to break every mathematical, numerical, citation/novelty, and editorial claim.
  - Cross-check credit and novelty against [prior-qa-q021-boundary-laws.html], [prior-JET_MAPPING.md], and [zapata-abstracts.txt], and verify numbers by closed-form analytical evaluation where `checks/` files cannot be enumerated without shell/glob tools.
  - Deliver a `PASS`/`FAIL` verdict, exact `old:`/`new:` HTML replacements for every required change, and a complete list of what could not be checked.

- **ASSUMPTIONS:**
  - Hartree atomic units ($\hbar = m_e = |e| = 1$), energy $E = E_{\text{tot}} - c^2$ measured from rest energy, $H = -ic\boldsymbol{\alpha}\cdot\nabla + (\beta - 1)c^2 + V$, real scalar potential $V$ (no magnetic vector potential $\mathbf{A}$ unless stated), Dirac–Pauli representation $\beta = \mathrm{diag}(I_2, -I_2)$, $\alpha_k = \begin{pmatrix}0 & \sigma_k \\ \sigma_k & 0\end{pmatrix}$, $\Sigma_k = \mathrm{diag}(\sigma_k, \sigma_k)$, $\bar{\psi} = \psi^\dagger\beta$, $\gamma^0 = \beta$, $\gamma^k = \beta\alpha_k$, $\sigma^{0k} = \frac{i}{2}[\gamma^0, \gamma^k] = i\alpha_k$ (unstated on the page; required for Eq. (23)), and $\varepsilon_{123} = +1$.
  - Variations $\delta^k F = \left.\frac{d^k}{d\lambda^k}F(\lambda)\right|_{\lambda=0}$ along $\psi(\lambda) = \psi + \lambda\psi_1 + \frac{1}{2}\lambda^2\psi_2 + O(\lambda^3)$, outward unit normal $\mathbf{n}$ on $\partial\Omega$, and first-order outward normal wall speed $h_1$ at $\lambda = 0$.
  - Read-only review constraint: `read_file` in this CLI requires a path prefixed with the current working directory `/home/ecbrown/.cache/qtaim-180/agy-dirac/in/` and returns `path is a directory, not a file` on `checks` without listing directory entries; no directory-listing/glob tool exists in this toolset and shell commands are prohibited.

- **PLAN:**
  1. Re-derive from first principles every Dirac action density, total-derivative ordering, boundary identity, Gordon decomposition of $\mathbf{P}$, $c \to \infty$ limit, held-wall and moving-wall first/second variation, signature claim, and closed-form Dirac Coulomb radial root/extremum formula.
  2. Re-compute exact-state numbers in Sections 2, 5, 7, and scaling laws in Section 6 directly from exact Dirac Coulomb radial functions and LCAO asymptotics; flag normalization discrepancies and any numbers in `checks/` that could not be inspected directly.
  3. Audit all novelty/credit claims and literature statements against [prior-qa-q021-boundary-laws.html], [prior-JET_MAPPING.md], and [zapata-abstracts.txt].
  4. Audit editorial and structural rules (neutral-question lede, no quoting of people, no exclamation marks, all unverified claims labelled, no unrendered figure stubs) and specify exact `old:`/`new:` strings.

- **RISKS:**
  - **Broken mathematical claims found (`FAIL` triggers):**
    1. **Squared Dirac action on a held wall (Section 8 table, line 96):** Claims `extremum; sign follows ψ̄ψ` under real amplitude changes $w = 1 + \lambda\eta$, where $\delta^2\int_\Omega\mathcal{L}_2\,dV = 2c^2\int_\Omega (\bar{\psi}\psi)|\nabla\eta|^2\,dV$. For every hydrogen-like $2p_{1/2}$ state around a point nucleus ($Z \ge 1$), $\bar{\psi}\psi/\Gamma_e \to -\gamma = -\sqrt{1 - Z^2/c^2} < 0$ as $r \to 0$ (cf. [prior-qa-q021-boundary-laws.html]) while $\bar{\psi}\psi > 0$ near $r \sim 1/Z$ inside the same $\partial_n(\bar{\psi}\psi)=0$ sphere $\Omega$. Supporting $\eta$ near the nucleus gives $\delta^2 < 0$ and supporting $\eta$ farther out inside $\Omega$ gives $\delta^2 > 0$: it is a **saddle**, not an extremum, whenever $\bar{\psi}\psi$ changes sign in $\Omega$.
    2. **Eliminated-action signature & pointwise elimination where $E + 2c^2 - V \le 0$ (Sections 3, 8, 9; lines 42, 47, 96, 102):** Under the page's global scope (`One electron in a potential V unless stated`, line 15), line 102 claims `2(E + 2c² − V)|η|² has one sign everywhere` (`derived`). In a general potential $V$—including the linear Stark potential $V = -Z_1/r_1 - Z_2/r_2 + Fz$ used in Section 6—$E + 2c^2 - V$ vanishes at the Klein threshold $V = E + 2c^2$ and changes sign beyond it. Both pointwise square-completion ($M = c^2/(E + 2c^2 - V)$) and positivity of $2(E+2c^2-V)|\eta|^2$ and $2\int_\Omega M|\varphi|^2|\nabla w|^2\,dV$ require $E + 2c^2 - V > 0$ on the region.
    3. **Higher translation derivatives at a point nucleus (Section 2, line 31):** Claims that for rigid translation of field and wall (`the wall of zero flux of Γ_e moves rigidly`), $\delta^n\mathrm{L} = -\int_\Omega \Gamma_e(\mathbf{a}\cdot\nabla)^n V\,dV$ (`derived`). An atomic zero-flux basin $\Omega$ encloses a point nucleus $V = -Z/r$, where for $|\kappa|=1$ states ($1s_{1/2}, 2s_{1/2}, 2p_{1/2}$) $\Gamma_e \sim C r^{2\gamma - 2}$ ($\gamma = \sqrt{1-Z^2/c^2} < 1$). Shifting $\psi$ and $\Omega$ against the clamped point nucleus yields $\mathrm{L}(\lambda) \sim -C'|\lambda|^{2\gamma}$ as $\lambda \to 0$: $\delta^n\mathrm{L}$ **diverges for all $n \ge 2$ at every $Z \ge 1$** (even $Z=1$), and for $n=1$ when $\gamma \le 1/2$. The formula requires $V \in C^n(\bar{\Omega})$ (e.g., finite nuclei or regions excluding point nuclei, as in the off-centre ball of line 32).
    4. **Dilation bullet: two-spinor vs radial function (Section 2, line 31):** Claims `1s, 2p_{3/2}, whose small component is proportional to the large` (`derived`). Line 20 defines $\varphi$ and $\chi$ as the large and small two-spinors; for $1s_{1/2}$ and $2p_{3/2}$ ($Z < c$), $\chi(\mathbf{r}) = -i\sqrt{\frac{-E}{2c^2+E}}(\boldsymbol{\sigma}\cdot\hat{\mathbf{r}})\varphi(\mathbf{r})$ has opposite spatial parity and rotated spin, so $\chi$ is **not** proportional to $\varphi$. Only the small **radial function** $f(r)$ is proportional to $g(r)$ (so $|\chi|$ is proportional to $|\varphi|$).
    5. **Missing inner zero-flux sphere of $\Gamma_e$ in hydrogen $2p_{1/2}$ (Sections 2 & 5; lines 35, 64):** Refers in the singular to `Hydrogen 2p_{1/2}, whose sphere of zero flux has radius 1.9998535527 bohr` and `that of Γ_e to 2`. Because $\Gamma_e(r) \sim B^2 r^{2\gamma-2} \to +\infty$ as $r \to 0^+$ at a point nucleus, hydrogen $2p_{1/2}$ has **two** zero-flux spheres of $\Gamma_e$ at every finite $c$: the outer maximum at $1.9998535527$ bohr ($\to 2$) and an inner minimum at $r \approx \frac{3}{2\sqrt{2}c^2} \approx 5.65\times 10^{-5}$ bohr ($\to 0$), which [prior-qa-q021-boundary-laws.html] explicitly noted.
  - **Unstated spinor normalization in numerical tables (Sections 2 & 7; lines 32, 35, 89–90):**
    - In Section 7 (lines 87–90), plugging a unit-normalized one-electron hydrogen $2p_{1/2}$ state ($\int_{\mathbb{R}^3}\Gamma_e\,dV = 1$, per line 15 `One electron in a potential V`) and the explicit layer $w = 1 + \lambda\chi$, $\chi = (t + mt^2/2)e^{-(mt)^4}$ ($t = r - R$) into the displayed formulas gives $\delta(-S_E) = +0.0669217$ at $R = 5.99989350$ and $\delta A_g = -1694.08$ at $R = 1.99985355$. Table 6 prints `0.35691576` and `−9035.1163`—and second variations scaled by the exact factor $\frac{16}{3}$—because the check script used an unnormalized spinor with $\int_{\mathbb{R}^3}\Gamma_e\,dV = \frac{16}{3}$. Similarly, in Section 2 Table (line 32), for unit-normalized hydrogen $2p_{3/2}$ ($Z=1$) and $|\mathbf{a}|=1$, $|\int_\Omega \Gamma_e \mathbf{a}\cdot\nabla V\,dV| \le \langle r^{-2}\rangle_{2p} = \frac{1}{12} = 0.08333 < 1.0664826$.
  - **Citation, novelty, editorial, and HTML defects (`FAIL` triggers):**
    - **Uncredited prior project work ([prior-JET_MAPPING.md]):** Never credited anywhere on the page, even though its §5 (lines C1–C5, C10, C12) already contains Lean-checked proofs of the first-order Dirac pairing current, the vanishing real-amplitude row, and the phase row, and already derived the $\beta$-weighted ($\gamma^0$) amplitude variation ("large and small parts scaled oppositely") selecting $\mathbf{n}\cdot(\nabla J^0 + 2\mathbf{s}) = 0$—which line 14 lists under **"What was found"**.
    - **Misstated and incomplete [zapata-abstracts.txt] citation (line 112) & unqualified `added here` (line 48):** Line 112 cites only one `(2026)` item and says it proposes a Lagrangian density *from the modified Dirac equation*, whereas [zapata-abstracts.txt] lists three items: *J. Chem. Phys.* **163**, 024310 (2025) (modified Dirac Lagrangian density with metric $\mathrm{diag}(1, T/2mc^2)$ defining relativistic basins and recovering QTAIM as $c\to\infty$), *J. Chem. Phys.* **164**, 024114 (2026) (modified-Dirac basins for HX and SnH$_4$, plus a new Lagrangian density **for the Dirac Hamiltonian** whose zero-flux condition recovers the nonrelativistic basin expression, potentially overlapping Sections 2–4), and *J. Comput. Chem.* **47**, e70538 (2026, title only).
    - **Claim beyond abstract (line 102 & line 48):** Line 102 claims `$S_E \ge 0$ for changes on all space, derived from the min-max characterisation of Dolbeault, Esteban and Séré (abstract read)`—you cannot verify functional-space domains or $Z < c$ hypotheses or derive an inequality from an unread paper's abstract alone; it must be marked `expected, not shown`. Line 48 asserts without an unverified label that $\mathbf{s}$ `is of the kind` in Pilmé et al. (2014, search summary of abstract only) and Anderson & Ayers (2011/2018, abstracts only).
    - **Non-neutral declarative lede and presuppositional title/heading (lines 1, 6–10):** Violates Rule 4 (`neutral-question lede`).
    - **Unrendered SVG stub (line 80):** `<svg>` contains only `<text ...>research-dirac-walls-pi</text>` while `<figcaption>` describes violet and teal curves, nuclei at $z=\pm 4$, and a dashed midplane.

- **MINIMAL IMPLEMENTATION (`CODE CHANGES`):**
  Every required change in [research-dirac-walls.html] as exact `old:` and `new:` strings copied from the HTML:

  1. **Neutral-question title, heading, and lede (lines 1, 6–10; Rule 4):**
     ```text
     old:
     <title>The Dirac Atom’s Wall as a Choice · QTAIM</title>

     new:
     <title>Does a Dirac Action Principle Fix the Zero-Flux Wall of an Atom? · QTAIM</title>
     ```
     ```text
     old:
       <h1>What kind of choice is the zero-flux surface of a Dirac atom?</h1>
       <p class="lede">For one Dirac electron the first-order action of a solution vanishes on every region, and stays
       zero under every real change of the spinor’s amplitude, which therefore selects no wall. This page asks which actions, in which ordering and under which changes,
       do select one, which wall that is, whether the candidates meet Bader’s as the speed of light grows, and what the
       second variation says about them.</p>

     new:
       <h1>Does a Dirac action principle fix the zero-flux surface of an atom?</h1>
       <p class="lede">Which Dirac actions, in which divergence ordering and under which variations, select a boundary surface for an atom, which surface do they select, do those candidates meet Bader’s as the speed of light grows, and what does the second variation say about them?</p>
     ```

  2. **Credit prior project work (`JET_MAPPING.md` / Lean proofs) in `In short` and `Marks` (lines 14–15; Item 3):**
     ```text
     old:
     <li><b>The first-order Dirac action selects no wall by real amplitude</b>: its value on a region stays zero under every real amplitude change, at every order. The amplitude weighted by <math><mrow><mi>β</mi></mrow></math>, which scales the large and small parts oppositely, selects zero normal component of the Gordon polarisation field <math><mrow><mi>𝐏</mi></mrow></math>, the spin-corrected flow; free changes of all four components would require <math><mrow><mi>ψ</mi><mo>=</mo><mn>0</mn></mrow></math> on a held wall.</li>

     new:
     <li><b>The first-order Dirac action selects no wall by real amplitude</b>: as already established in this project’s polymomentum mapping note, its value on a region stays zero under every real amplitude change (at every order), while the amplitude weighted by <math><mrow><mi>β</mi></mrow></math>, which scales the large and small parts oppositely, selects zero normal component of the Gordon polarisation field <math><mrow><mi>𝐏</mi></mrow></math>, the spin-corrected flow; free changes of all four components would require <math><mrow><mi>ψ</mi><mo>=</mo><mn>0</mn></mrow></math> on a held wall.</li>
     ```
     ```text
     old:
     One electron in a potential <math><mrow><mi>V</mi></mrow></math> unless stated; nothing is a machine-checked proof; no novelty is claimed.

     new:
     One electron in a real scalar potential <math><mrow><mi>V</mi></mrow></math> unless stated; nothing new to this study is a machine-checked proof (earlier Lean proofs in the project’s polymomentum mapping note are credited in sections 2 and 11); no novelty is claimed.
     ```

  3. **State $\sigma^{0k} = i\alpha_k$ convention in Section 1 (line 22; Item 1):**
     ```text
     old:
     <p>The polarisation field is the Gordon bilinear, equal for <math><mrow><mi>χ</mi></mrow></math> from the lower equation to a weighted flux of <math><mrow><msup><mrow><mrow><mo>|</mo><mi>φ</mi><mo>|</mo></mrow></mrow><mrow><mn>2</mn></mrow></msup></mrow></math> plus a spin term:</p>

     new:
     <p>With <math><mrow><msup><mrow><mi>σ</mi></mrow><mrow><mrow><mn>0</mn><mi>k</mi></mrow></mrow></msup><mo>=</mo><mi>i</mi><msub><mrow><mi>α</mi></mrow><mrow><mi>k</mi></mrow></msub></mrow></math> and <math><mrow><mi>ψ̄</mi><mo>=</mo><msup><mrow><mi>ψ</mi></mrow><mrow><mo>†</mo></mrow></msup><mi>β</mi></mrow></math>, the polarisation field is the Gordon bilinear, equal for <math><mrow><mi>χ</mi></mrow></math> from the lower equation (where <math><mrow><mi>E</mi><mo>+</mo><mn>2</mn><msup><mrow><mi>c</mi></mrow><mrow><mn>2</mn></mrow></msup><mo>−</mo><mi>V</mi><mo>≠</mo><mn>0</mn></mrow></math>) to a weighted flux of <math><mrow><msup><mrow><mrow><mo>|</mo><mi>φ</mi><mo>|</mo></mrow></mrow><mrow><mn>2</mn></mrow></msup></mrow></math> plus a spin term:</p>
     ```

  4. **Credit `JET_MAPPING.md`, restrict translation derivatives away from point nuclei, and fix radial-function proportionality in Section 2 (line 31; Items 1 & 3):**
     ```text
     old:
     so on a held wall this class selects <math><mrow><mi>𝐏</mi><mo>⋅</mo><mi>n</mi><mo>=</mo><mn>0</mn></mrow></math> in the first-order action itself. <span class="tag">derived</span> (checked on exact states to 1.2 × 10<sup>−11</sup> relative)</li><li><b>Phase</b>, <math><mrow><mi>ψ</mi><msup><mrow><mi>e</mi></mrow><mrow><mrow><mi>i</mi><mi>λ</mi><mi>θ</mi></mrow></mrow></msup></math>: exactly <math><mrow><mi mathvariant="normal">L</mi><mrow><mo>(</mo><mi>λ</mi><mo>)</mo></mrow><mo>=</mo><mo>−</mo><mi>λ</mi><mrow><msub><mrow><mo>∫</mo></mrow><mrow><mi>Ω</mi></mrow></msub><mi>j</mi><mo>⋅</mo><mo>∇</mo><mi>θ</mi><mrow><mi>d</mi><mi>V</mi></mrow></mrow></mrow></math> with the number current <math><mrow><mi>j</mi><mo>=</mo><mi>c</mi><msup><mrow><mi>ψ</mi></mrow><mrow><mo>†</mo></mrow></msup><mi>α</mi><mi>ψ</mi></mrow></math>. Linear: the first variation is the current flux <math><mrow><mo>−</mo><mrow><msub><mrow><mo>∮</mo></mrow><mrow><mrow><mo>∂</mo><mi>Ω</mi></mrow></mrow></msub><mi>θ</mi><mi>j</mi><mo>⋅</mo><mi>n</mi><mrow><mi>d</mi><mi>S</mi></mrow></mrow></mrow></math> and all higher ones vanish. <span class="tag">derived</span></li><li><b>Translation</b> of field and wall together (the wall of zero flux of <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math> moves rigidly): <math><mrow><msup><mrow><mi>δ</mi></mrow><mrow><mi>n</mi></mrow></msup><mi mathvariant="normal">L</mi><mo>=</mo><mo>−</mo><mrow><msub><mrow><mo>∫</mo></mrow><mrow><mi>Ω</mi></mrow></msub><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub><msup><mrow><mrow><mo>(</mo><mi>a</mi><mo>⋅</mo><mo>∇</mo><mo>)</mo></mrow></mrow><mrow><mi>n</mi></mrow></msup><mi>V</mi><mrow><mi>d</mi><mi>V</mi></mrow></mrow></mrow></math>, the force theorem and its derivatives. <span class="tag">derived</span></li><li><b>Dilation</b> about a point nucleus: <math><mrow><mi mathvariant="normal">L</mi><mrow><mo>(</mo><mi>λ</mi><mo>)</mo></mrow><mo>=</mo><mrow><mo>(</mo><msup><mrow><mi>e</mi></mrow><mrow><mi>λ</mi></mrow></msup><mo>−</mo><mn>1</mn><mo>)</mo></mrow><mrow><msub><mrow><mo>∫</mo></mrow><mrow><mi>Ω</mi></mrow></msub><msup><mrow><mi>ψ</mi></mrow><mrow><mo>†</mo></mrow></msup><mrow><mo>(</mo><mrow><mo>(</mo><mi>β</mi><mo>−</mo><mn>1</mn><mo>)</mo></mrow><msup><mrow><mi>c</mi></mrow><mrow><mn>2</mn></mrow></msup><mo>−</mo><mi>E</mi><mo>)</mo></mrow><mi>ψ</mi><mrow><mi>d</mi><mi>V</mi></mrow></mrow></mrow></math>, so every order equals the first; it vanishes pointwise for states of lowest radial order (1s, 2p<sub>3/2</sub>), whose small component is proportional to the large. <span class="tag">derived</span></li>

     new:
     so on a held wall this class selects <math><mrow><mi>𝐏</mi><mo>⋅</mo><mi>n</mi><mo>=</mo><mn>0</mn></mrow></math> in the first-order action itself (already derived in the project’s polymomentum mapping note, alongside Lean proofs for the boundary current, real-amplitude row and phase row). <span class="tag">derived</span> (checked on exact states to 1.2 × 10<sup>−11</sup> relative)</li><li><b>Phase</b>, <math><mrow><mi>ψ</mi><msup><mrow><mi>e</mi></mrow><mrow><mrow><mi>i</mi><mi>λ</mi><mi>θ</mi></mrow></mrow></msup></math>: exactly <math><mrow><mi mathvariant="normal">L</mi><mrow><mo>(</mo><mi>λ</mi><mo>)</mo></mrow><mo>=</mo><mo>−</mo><mi>λ</mi><mrow><msub><mrow><mo>∫</mo></mrow><mrow><mi>Ω</mi></mrow></msub><mi>j</mi><mo>⋅</mo><mo>∇</mo><mi>θ</mi><mrow><mi>d</mi><mi>V</mi></mrow></mrow></mrow></math> with the number current <math><mrow><mi>j</mi><mo>=</mo><mi>c</mi><msup><mrow><mi>ψ</mi></mrow><mrow><mo>†</mo></mrow></msup><mi>α</mi><mi>ψ</mi></mrow></math>. Linear: the first variation is the current flux <math><mrow><mo>−</mo><mrow><msub><mrow><mo>∮</mo></mrow><mrow><mrow><mo>∂</mo><mi>Ω</mi></mrow></mrow></msub><mi>θ</mi><mi>j</mi><mo>⋅</mo><mi>n</mi><mrow><mi>d</mi><mi>S</mi></mrow></mrow></mrow></math> and all higher ones vanish. <span class="tag">derived</span></li><li><b>Translation</b> of field and wall together (where <math><mrow><mi>V</mi></mrow></math> is <math><mrow><msup><mrow><mi>C</mi></mrow><mrow><mi>n</mi></mrow></msup></mrow></math> on <math><mrow><mover accent="true"><mrow><mi>Ω</mi></mrow><mo>¯</mo></mover></mrow></math>, excluding point nuclei for <math><mrow><mi>n</mi><mo>≥</mo><mn>2</mn></mrow></math> and for <math><mrow><mi>n</mi><mo>=</mo><mn>1</mn></mrow></math> when <math><mrow><mi>γ</mi><mo>≤</mo><mn>1</mn><mo>/</mo><mn>2</mn></mrow></math>): <math><mrow><msup><mrow><mi>δ</mi></mrow><mrow><mi>n</mi></mrow></msup><mi mathvariant="normal">L</mi><mo>=</mo><mo>−</mo><mrow><msub><mrow><mo>∫</mo></mrow><mrow><mi>Ω</mi></mrow></msub><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub><msup><mrow><mrow><mo>(</mo><mi>a</mi><mo>⋅</mo><mo>∇</mo><mo>)</mo></mrow></mrow><mrow><mi>n</mi></mrow></msup><mi>V</mi><mrow><mi>d</mi><mi>V</mi></mrow></mrow></mrow></math>, the force theorem and its derivatives. <span class="tag">derived</span></li><li><b>Dilation</b> about a point nucleus (<math><mrow><mi>Z</mi><mo>&lt;</mo><mi>c</mi></mrow></math>): <math><mrow><mi mathvariant="normal">L</mi><mrow><mo>(</mo><mi>λ</mi><mo>)</mo></mrow><mo>=</mo><mrow><mo>(</mo><msup><mrow><mi>e</mi></mrow><mrow><mi>λ</mi></mrow></msup><mo>−</mo><mn>1</mn><mo>)</mo></mrow><mrow><msub><mrow><mo>∫</mo></mrow><mrow><mi>Ω</mi></mrow></msub><msup><mrow><mi>ψ</mi></mrow><mrow><mo>†</mo></mrow></msup><mrow><mo>(</mo><mrow><mo>(</mo><mi>β</mi><mo>−</mo><mn>1</mn><mo>)</mo></mrow><msup><mrow><mi>c</mi></mrow><mrow><mn>2</mn></mrow></msup><mo>−</mo><mi>E</mi><mo>)</mo></mrow><mi>ψ</mi><mrow><mi>d</mi><mi>V</mi></mrow></mrow></mrow></math>, so every order equals the first; it vanishes pointwise for states of lowest radial order (1s, 2p<sub>3/2</sub>), whose small radial function is proportional to the large one (so <math><mrow><mrow><mo>|</mo><mi>χ</mi><mo>|</mo></mrow></mrow></math> is proportional to <math><mrow><mrow><mo>|</mo><mi>φ</mi><mo>|</mo></mrow></mrow></math>). <span class="tag">derived</span></li>
     ```

  5. **Clarify unnormalized spinor / unspecified test-geometry conventions and outer $2p_{1/2}$ sphere in Section 2 (lines 32, 35; Items 1 & 2):**
     ```text
     old:
     <caption>The two second derivatives differ by the cross term −2∮(a·n) Γ<sub>e</sub> a·∇V, as the next formula requires</caption>

     new:
     <caption>Unnormalised check-script spinors on a fixed off-centre ball and shift vector a; the two second derivatives differ by the cross term −2∮(a·n) Γ<sub>e</sub> a·∇V, as the next formula requires</caption>
     ```
     ```text
     old:
     <p>With the default wall, <math><mrow><msub><mrow><mi>h</mi></mrow><mrow><mn>1</mn></mrow></msub></mrow></math> follows from zero flux of <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math>. Hydrogen 2p<sub>1/2</sub>, whose sphere of zero flux has radius 1.9998535527 bohr, with radial changes that act differently on <math><mrow><mi>φ</mi></mrow></math> and <math><mrow><mi>χ</mi></mrow></math>; the direct side integrates the action to the traced wall:</p>

     new:
     <p>With the default wall, <math><mrow><msub><mrow><mi>h</mi></mrow><mrow><mn>1</mn></mrow></msub></mrow></math> follows from zero flux of <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math>. Hydrogen 2p<sub>1/2</sub> (unnormalised check-script spinor), whose outer sphere of zero flux has radius 1.9998535527 bohr, with explicit check-script radial changes that act differently on <math><mrow><mi>φ</mi></mrow></math> and <math><mrow><mi>χ</mi></mrow></math>; the direct side integrates the action to the traced wall:</p>
     ```

  6. **State $E + 2c^2 - V \neq 0$ / $> 0$ in Section 3 (lines 42, 47; Item 1):**
     ```text
     old:
     Completing the square in <math><mrow><mi>χ</mi></mrow></math> is then pointwise on any region:</p>

     new:
     Completing the square in <math><mrow><mi>χ</mi></mrow></math> is then pointwise on any region where <math><mrow><mi>E</mi><mo>+</mo><mn>2</mn><msup><mrow><mi>c</mi></mrow><mrow><mn>2</mn></mrow></msup><mo>−</mo><mi>V</mi><mo>≠</mo><mn>0</mn></mrow></math>:</p>
     ```
     ```text
     old:
     <td><math><mrow><mn>2</mn><mrow><msub><mrow><mo>∫</mo></mrow><mrow><mi>Ω</mi></mrow></msub><mi>M</mi><msup><mrow><mrow><mo>|</mo><mi>φ</mi><mo>|</mo></mrow></mrow><mrow><mn>2</mn></mrow></msup><msup><mrow><mrow><mo>|</mo><mo>∇</mo><mi>w</mi><mo>|</mo></mrow></mrow><mrow><mn>2</mn></mrow></msup><mrow><mi>d</mi><mi>V</mi></mrow></mrow></mrow></math>, a minimum of <math><mrow><msub><mrow><mi>S</mi></mrow><mrow><mi>E</mi></mrow></msub></mrow></math></td>

     new:
     <td><math><mrow><mn>2</mn><mrow><msub><mrow><mo>∫</mo></mrow><mrow><mi>Ω</mi></mrow></msub><mi>M</mi><msup><mrow><mrow><mo>|</mo><mi>φ</mi><mo>|</mo></mrow></mrow><mrow><mn>2</mn></mrow></msup><msup><mrow><mrow><mo>|</mo><mo>∇</mo><mi>w</mi><mo>|</mo></mrow></mrow><mrow><mn>2</mn></mrow></msup><mrow><mi>d</mi><mi>V</mi></mrow></mrow></mrow></math>, a minimum of <math><mrow><msub><mrow><mi>S</mi></mrow><mrow><mi>E</mi></mrow></msub></mrow></math> where <math><mrow><mi>M</mi><mo>&gt;</mo><mn>0</mn></mrow></math></td>
     ```

  7. **Credit `JET_MAPPING.md`, qualify `"added here"` against unread Zapata-Escobar & Maldonado papers, and label unverified SO-ZORA comparison (line 48; Items 3 & 4):**
     ```text
     old:
     <p>The field and its spheres are on <a href="../qa-q021-boundary-laws/">the boundary-laws page</a> as the spin-corrected flow; added here is its place as a condition of the eliminated action and of one ordering of the least-squares action. Its spin term is of the kind that <a href="../commentary-cioslowski-dirac/">the Dirac boundary page</a> records for the zeroth-order regular approximation with spin–orbit coupling, where spin-current terms enter the boundary (Pilmé and others; Anderson and Ayers).</p>

     new:
     <p>The field and its spheres are on <a href="../qa-q021-boundary-laws/">the boundary-laws page</a> as the spin-corrected flow, and its place as the <math><mrow><mi>β</mi></mrow></math>-weighted row of the first-order action is in the project’s polymomentum mapping note; examined in addition on this page is its place as a condition of the eliminated action and of one ordering of the least-squares action (whether the unread 2025–2026 papers of Zapata-Escobar and Maldonado already cover related forms is open). Its spin term resembles the spin-current boundary terms reported on <a href="../commentary-cioslowski-dirac/">the Dirac boundary page</a> for the zeroth-order regular approximation with spin–orbit coupling (Pilmé and others; Anderson and Ayers; originals not read here) <span class="tag">expected, not shown</span>.</p>
     ```

  8. **Label $c \to \infty$ wall convergence on line 62, fix $\ln(|f|/R^m)$ domain on line 63, and specify outer sphere of $\Gamma_e$ on line 64 (lines 62–64; Items 1 & 4):**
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
     <math><mrow><mi>𝐏</mi><mo>=</mo><mfrac><mrow><mn>1</mn></mrow><mrow><mn>2</mn></mrow></mfrac><msup><mrow><mi>f</mi></mrow><mrow><mn>2</mn></mrow></msup><mo>∇</mo><mi>ln</mi><mrow><mo>(</mo><mrow><mo>|</mo><mi>f</mi><mo>|</mo></mrow><mo>/</mo><msup><mrow><mi>R</mi></mrow><mrow><mi>m</mi></mrow></msup><mo>)</mo></mrow></mrow></math> away from <math><mrow><mi>f</mi><mo>=</mo><mn>0</mn></mrow></math> and <math><mrow><mi>R</mi><mo>=</mo><mn>0</mn></mrow></math> in the limit (<math><mrow><mi>R</mi></mrow></math> the distance from the axis)
     ```
     ```text
     old:
     <p>Hydrogen 2p<sub>1/2</sub> (computed): the zero-flux sphere of <math><mrow><mi>𝐏</mi></mrow></math> goes to 6 bohr, that of <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math> to 2.

     new:
     <p>Hydrogen 2p<sub>1/2</sub> (computed): the zero-flux sphere of <math><mrow><mi>𝐏</mi></mrow></math> goes to 6 bohr, and the outer zero-flux sphere of <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math> goes to 2 (an inner sphere near <math><mrow><mn>3</mn><mo>/</mo><mrow><mo>(</mo><mn>2</mn><msqrt><mrow><mn>2</mn></mrow></msqrt><msup><mrow><mi>c</mi></mrow><mrow><mn>2</mn></mrow></msup><mo>)</mo></mrow></mrow></math> shrinks to the nucleus).
     ```

  9. **Remove unrendered placeholder SVG stub (or embed the actual plotted paths before publication) in Section 6 (line 80):**
     ```text
     old:
     <figure class="diagram-box"><svg viewBox="0 0 760 420" xmlns="http://www.w3.org/2000/svg" role="img" aria-label="Meridian half-plane of the H2+ pi state in a field: the density wall through its ring saddle and the polarisation wall through its axial saddle, between nuclei at z = -4 and 4"><text x="20" y="30" font-size="13" fill="#56626e">research-dirac-walls-pi</text></svg><figcaption>The π state of H₂⁺ at R = 8 in a field of 0.002, c = ∞: wall of zero flux of Γ<sub>e</sub> (violet, through its ring saddle) and of P (teal, through its axial saddle). Nuclei on the axis at z = ±4; the midplane dashed.</figcaption></figure>

     new:
     <!-- TODO before publication: replace placeholder research-dirac-walls-pi SVG with rendered meridian paths, or omit figure -->
     ```

  10. **State the check-script spinor normalization ($\int \Gamma_e\,dV = 16/3$, outward $t = r - R$) in Section 7 so Table 6 matches Eqs. (87)–(88) (line 89; Item 2):**
      ```text
      old:
      Exact hydrogen 2p<sub>1/2</sub> spheres (of <math><mrow><mi>𝐏</mi></mrow></math> at 5.99989 bohr, of <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math> at 1.99985), direct integrals to the traced wall:</p>

      new:
      Exact hydrogen 2p<sub>1/2</sub> outer spheres (of <math><mrow><mi>𝐏</mi></mrow></math> at 5.99989 bohr, of <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math> at 1.99985, evaluated with outward <math><mrow><mi>t</mi><mo>=</mo><mi>r</mi><mo>−</mo><mi>R</mi></mrow></math> on an unnormalised spinor of norm <math><mrow><mo>∫</mo><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub><mrow><mi>d</mi><mi>V</mi></mrow><mo>=</mo><mn>16</mn><mo>/</mo><mn>3</mn></mrow></math>; divide variations by <math><mrow><mn>16</mn><mo>/</mo><mn>3</mn></mrow></math> for unit norm), direct integrals to the traced wall:</p>
      ```

  11. **Fix held-wall signature of squared Dirac paired with $\bar{\psi}$ (saddle when $\bar{\psi}\psi$ changes sign, as in $2p_{1/2}$!), qualify $S_E$ extremum ($M > 0$), and mark `(expected)` in Section 8 (lines 96–97; Items 1 & 4):**
      ```text
      old:
      <td>first-order: saddle over all changes (not examined within the weighted class); others: extremum</td>

      new:
      <td>first-order: saddle over all changes (not examined within the weighted class); <math><mrow><msub><mrow><mi>A</mi></mrow><mrow><mi>α</mi></mrow></msub></mrow></math>: minimum under real amplitude; <math><mrow><msub><mrow><mi>S</mi></mrow><mrow><mi>E</mi></mrow></msub></mrow></math>: extremum under real amplitude where <math><mrow><mi>M</mi><mo>&gt;</mo><mn>0</mn></mrow></math></td>
      ```
      ```text
      old:
      <td>extremum; sign follows <math><mrow><mrow><mi>ψ̄</mi><mi>ψ</mi></mrow></mrow></math></td>

      new:
      <td>extremum where <math><mrow><mrow><mi>ψ̄</mi><mi>ψ</mi></mrow></mrow></math> has one sign; saddle where it changes sign in <math><mrow><mi>Ω</mi></mrow></math> (as in 2p<sub>1/2</sub>)</td>
      ```
      ```text
      old:
      <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math> has the merit that its density goes to Schrödinger–Pauli’s for every state;

      new:
      <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math> has the merit of going to Schrödinger–Pauli’s density as <math><mrow><mi>c</mi><mo>→</mo><mo>∞</mo></mrow></math> (expected);
      ```
      ```text
      old:
      for the aligned Pauli states it is a positive multiple of a gradient.

      new:
      for the aligned Pauli states, away from the axis, it is a positive multiple of a gradient.
      ```

  12. **Fix $2(E + 2c^2 - V)|\eta|^2$ sign domain and label Dolbeault–Esteban–Séré claim as `expected, not shown` rather than `derived` from an abstract in Section 9 (line 102; Items 1, 3, & 4):**
      ```text
      old:
      <li>Eliminated action: in the small component its Lagrangian second variation <math><mrow><mn>2</mn><mrow><mo>(</mo><mi>E</mi><mo>+</mo><mn>2</mn><msup><mrow><mi>c</mi></mrow><mrow><mn>2</mn></mrow></msup><mo>−</mo><mi>V</mi><mo>)</mo></mrow><msup><mrow><mrow><mo>|</mo><mi>η</mi><mo>|</mo></mrow></mrow><mrow><mn>2</mn></mrow></msup></mrow></math> has one sign everywhere <span class="tag">derived</span>; in the large component, at the ground-state energy of a one-centre Coulomb problem <math><mrow><msub><mrow><mi>S</mi></mrow><mrow><mi>E</mi></mrow></msub><mo>≥</mo><mn>0</mn></mrow></math> for changes on all space, derived from the min-max characterisation of Dolbeault, Esteban and Séré (abstract read); for two centres the identification is assumed, as the solver’s notes state.

      new:
      <li>Eliminated action: in the small component its Lagrangian second variation <math><mrow><mn>2</mn><mrow><mo>(</mo><mi>E</mi><mo>+</mo><mn>2</mn><msup><mrow><mi>c</mi></mrow><mrow><mn>2</mn></mrow></msup><mo>−</mo><mi>V</mi><mo>)</mo></mrow><msup><mrow><mrow><mo>|</mo><mi>η</mi><mo>|</mo></mrow></mrow><mrow><mn>2</mn></mrow></msup></mrow></math> has one sign on regions where <math><mrow><mi>E</mi><mo>+</mo><mn>2</mn><msup><mrow><mi>c</mi></mrow><mrow><mn>2</mn></mrow></msup><mo>−</mo><mi>V</mi><mo>&gt;</mo><mn>0</mn></mrow></math> <span class="tag">derived</span>; in the large component, at the ground-state energy of a one-centre Coulomb problem (<math><mrow><mi>Z</mi><mo>&lt;</mo><mi>c</mi></mrow></math>) <math><mrow><msub><mrow><mi>S</mi></mrow><mrow><mi>E</mi></mrow></msub><mo>≥</mo><mn>0</mn></mrow></math> on the admissible function space is expected from the min-max characterisation of Dolbeault, Esteban and Séré (abstract read; full text not read) <span class="tag">expected, not shown</span>; for two centres the identification is assumed, as the solver’s notes state.
      ```

  13. **Credit `prior-JET_MAPPING.md` and accurately reflect all three items of [zapata-abstracts.txt] in Section 11 (line 112; Item 3):**
      ```text
      old:
      <li>On this site <a href="../qa-q021-boundary-laws/">the boundary-laws page</a> has the spin-corrected flow, its identity with a current-like bilinear without derivatives, its properties as a candidate for the atom’s flow and its spheres for 2s<sub>1/2</sub> and 2p<sub>1/2</sub>.</li>

      new:
      <li>On this site <a href="../qa-q021-boundary-laws/">the boundary-laws page</a> has the spin-corrected flow, its identity with a current-like bilinear without derivatives, its properties as a candidate for the atom’s flow and its spheres for 2s<sub>1/2</sub> and 2p<sub>1/2</sub>. The project’s internal polymomentum mapping note (<code>JET_MAPPING.md</code>) and its Lean modules (<code>JetRows</code>, <code>DiracBoundary</code>) already prove the first-order Dirac boundary current, the vanishing real-amplitude row, the phase row, and the failure of the <math><mrow><msup><mrow><mi>ψ</mi></mrow><mrow><mo>†</mo></mrow></msup></mrow></math>-paired squared Dirac equation in an electric field, and derive the nuclear-frame <math><mrow><mi>β</mi></mrow></math>-weighted amplitude row giving <math><mrow><mo>∇</mo><msup><mrow><mi>J</mi></mrow><mrow><mn>0</mn></mrow></msup><mo>+</mo><mn>2</mn><mi>𝐬</mi></mrow></math>.</li>
      ```
      ```text
      old:
      <li>Zapata-Escobar and Maldonado, <a href="https://ri.conicet.gov.ar/items/04fc760a-8bb6-4363-891a-671f7f3eae61">Definitions of atoms in molecules with the modified Dirac equations</a> (2026): only a search excerpt of the repository abstract was seen; it proposes a Lagrangian density from the modified Dirac equation with a zero-flux condition, which may overlap section 3. The full text needs reading.</li>

      new:
      <li>Zapata-Escobar and Maldonado (public CONICET repository metadata; full texts restricted and not read): <i>J. Chem. Phys.</i> 163, 024310 (2025), whose abstract states that the total Lagrangian density of the modified Dirac Hamiltonian (metric diag(1, T/2mc<sup>2</sup>)) is nonzero, defines relativistic basins and recovers QTAIM in the nonrelativistic limit; <a href="https://ri.conicet.gov.ar/items/04fc760a-8bb6-4363-891a-671f7f3eae61"><i>J. Chem. Phys.</i> 164, 024114 (2026)</a>, whose abstract reports modified-Dirac basins and populations for HX (X = F, Cl, Br, I, At) and SnH<sub>4</sub> and proposes a new Lagrangian density for the Dirac Hamiltonian whose zero-flux condition recovers the nonrelativistic basin expression, which may overlap sections 2–4; and <i>J. Comput. Chem.</i> 47, e70538 (2026, title only seen), on relativistic effects on bond critical points and basin populations with the modified Dirac equation.</li>
      ```

- **VALIDATION:**
  1. **Mathematics re-derivations verified:**
     - **Gordon / polarisation identities (lines 23–24, 57):** With $\sigma^{0k} = i\alpha_k$, $\frac{c}{2}\bar{\psi}\sigma^{0k}\psi = \frac{ic}{2}\psi^\dagger\beta\alpha_k\psi = \frac{ic}{2}(2i\,\mathrm{Im}(\varphi^\dagger\sigma_k\chi)) = -c\,\mathrm{Im}(\varphi^\dagger\sigma_k\chi) = \mathbf{P}_k$. Substituting $\chi = -\frac{i}{c}M(\boldsymbol{\sigma}\cdot\nabla\varphi)$ with $\sigma_k\sigma_j = \delta_{kj} + i\varepsilon_{kjl}\sigma_l$ gives $\mathbf{P}_k = M(\frac{1}{2}\partial_k|\varphi|^2 + \mathbf{s}_k)$ with $\mathbf{s}_i = \varepsilon_{ijk}\,\mathrm{Re}(i\varphi^\dagger\sigma_k\partial_j\varphi)$. Multiplying $(H-E)\psi=0$ by $\psi^\dagger\alpha_i$ and taking $\mathrm{Im}$ yields $2c\mathbf{P}_i = c(\frac{1}{2}\partial_i\Gamma_e + \mathbf{s}_{4,i})$, i.e. $\mathbf{P} = \frac{1}{4}(\nabla\Gamma_e + 2\mathbf{s}_4) = \frac{1}{4}\nabla\Gamma_e - \frac{1}{2}\boldsymbol{\Omega}$. Verified.
     - **First-order action (Section 2, lines 30–37):** $\delta\mathrm{L} = -c\oint_{\partial\Omega}\mathrm{Im}(\psi^\dagger\boldsymbol{\alpha}\cdot\mathbf{n}\,\psi_1)\,dS$; $\mathcal{L}_D((1+\lambda w)\psi) = \mathrm{Re}[ic(1+\lambda w)\lambda(\nabla w)\cdot(\psi^\dagger\boldsymbol{\alpha}\psi)] \equiv 0$ pointwise for real $w$; for $\psi_1 = w\beta\psi$, $\delta\mathrm{L} = -2\oint_{\partial\Omega}w\mathbf{P}\cdot\mathbf{n}\,dS$; for $\psi e^{i\lambda\theta}$, $\mathrm{L}(\lambda) = -\lambda\int_\Omega\mathbf{j}\cdot\nabla\theta\,dV = -\lambda\oint_{\partial\Omega}\theta\mathbf{j}\cdot\mathbf{n}\,dS$; norm-preserving dilation $\psi_\lambda(\mathbf{r}) = e^{3\lambda/2}\psi(e^\lambda\mathbf{r}), \Omega_\lambda = e^{-\lambda}\Omega$ about $V=-Z/r$ gives $\mathrm{L}(\lambda) = (e^\lambda-1)\int_\Omega\psi^\dagger((\beta-1)c^2-E)\psi\,dV$, whose integrand vanishes for $n_r=0$ ($\frac{f^2}{g^2} = \frac{-E}{2c^2+E}$, $|\Omega_{-\kappa,m}|^2 = |\Omega_{\kappa,m}|^2$); moving-wall $\delta^2\mathrm{L}$ (line 34) and translation cross term $-2\oint(\mathbf{a}\cdot\mathbf{n})\Gamma_e(\mathbf{a}\cdot\nabla V)\,dS$ (line 32) verified where $V \in C^2(\bar{\Omega})$, **failing at a point nucleus for $n \ge 2$** (Change 4).
     - **Eliminated action (Section 3, lines 42–47):** $\nabla\cdot\mathbf{P} = \mathrm{Re}[ic\varphi^\dagger\boldsymbol{\sigma}\cdot\nabla\chi - ic\chi^\dagger\boldsymbol{\sigma}\cdot\nabla\varphi]$ cancels $\nabla\chi$ in $\mathcal{L}_\varphi = \mathcal{L}_D - \nabla\cdot\mathbf{P}$, giving $\mathcal{L}_\varphi(\varphi, \chi^* + \eta) = -s_E(\varphi) + (E+2c^2-V)|\eta|^2$ where $E+2c^2-V \neq 0$. All 6 rows of line 47 verified (including $S_E(f\varphi) = \int_\Omega M|\varphi|^2|\nabla f|^2\,dV + \oint_{\partial\Omega}f^2\mathbf{P}\cdot\mathbf{n}\,dS$, $\partial M/\partial V = M^2/c^2 \implies \delta_{\text{trans}}S_E = +\int_\Omega\Gamma_e\mathbf{a}\cdot\nabla V\,dV$, and $\partial S_E/\partial E = -\int_\Omega\Gamma_e\,dV$), subject to $M > 0$ for minimum (Change 6).
     - **Least-squares orderings & $\bar{\psi}$-paired squared Dirac (Section 4, lines 54–57):** Removing the mass cross-divergence $-2c^2\nabla\cdot\mathbf{P}$ gives $A_\alpha(w\psi) = c^2\int_\Omega\Gamma_e|\nabla w|^2\,dV + 2c^2\oint_{\partial\Omega}w^2\mathbf{P}\cdot\mathbf{n}\,dS$; removing $+c^2\nabla\cdot\mathbf{s}_4$ from $c^2|\boldsymbol{\alpha}\cdot\nabla\psi|^2$ gives $A_g(w\psi) = c^2\int_\Omega\Gamma_e|\nabla w|^2\,dV + \frac{c^2}{2}\oint_{\partial\Omega}w^2\partial_n\Gamma_e\,dS$ via $2\mathbf{P}-\mathbf{s}_4 = \frac{1}{2}\nabla\Gamma_e$. For $\mathcal{L}_2$ (line 56), $-i\beta\alpha_k$ is Hermitian so $\mathcal{L}_2 \in \mathbb{R}$, Dirac eigenstates satisfy $[-c^2\nabla^2 + c^4 - (E+c^2-V)^2 - ic(\boldsymbol{\alpha}\cdot\nabla V)]\psi = 0$, $\mathcal{L}_2|_{\text{sol}} = \frac{c^2}{2}\nabla^2(\bar{\psi}\psi)$, and line 55 Row 4 holds—which **breaks** Section 8's held-wall extremum claim whenever $\bar{\psi}\psi$ changes sign in $\Omega$ (Change 11).
     - **$c \to \infty$ limits & closed subshells (Section 5, lines 62–71):** $\mathbf{P} \to \frac{1}{4}\nabla|\varphi|^2 + \frac{1}{2}\mathbf{s}$; for $\varphi = f e^{im\phi}(1,0)$, $\mathbf{s} = -m f^2\nabla\ln R$, giving $\mathbf{P} = \frac{1}{2}f^2\nabla\ln(|f|/R^m) = \frac{1}{4}R^{2m}\nabla((f/R^m)^2)$. For $2p_{3/2}, m=3/2$, $P_r < 0$ at all $c$ and $P_r \to -\frac{1}{4}|\varphi|^2$. Closed $(\kappa, j)$ subshell: $\mathbf{s}_r = \frac{(2j+1)(1+\kappa)}{4\pi r}g^2$ verified.
     - **Wall-tied second variations (Section 7, line 88):** Using $\partial_{n_\lambda}(w_\lambda^2\Gamma_e)=0$ on $\partial\Omega_\lambda$ and $\mathbf{P}[w_\lambda\varphi]\cdot\mathbf{n}_\lambda = (w_\lambda^2\mathbf{P} + w_\lambda M|\varphi|^2\nabla w_\lambda)\cdot\mathbf{n}_\lambda = 0$ with $\chi|_{\partial\Omega_0}=0$ yields both equations of line 88 identically; bulk scales as $O(|m|^{-1})$ while wall term scales as $O(m)$.
  2. **Closed-form numerical verification (without running scripts):**
     - **Hydrogen $2p_{1/2}$ spheres (lines 35, 65, 89):** Exact root of $f(r)=0$ is $r_{\mathbf{P}} = (1+\gamma)(1+\sqrt{2+2\gamma})/Z = 6 - 2/c^2 - \frac{9}{16}c^{-4} + \dots$, giving `5.99989350` ($c=137.035999$), `5.99999800` ($c=1000$), `5.99999998` ($c=10000$). Exact outer root of $\Gamma_e'(r)=0$ is $2 - \frac{11}{4}c^{-2} + O(c^{-4})$, giving `1.99985355` (`1.9998535527` to 10 digits at $c=137.035999$), `1.99999725` ($c=1000$), `1.99999997` ($c=10000$). All match to every printed digit (missing only the inner sphere near $\frac{3}{2\sqrt{2}c^2}$; Change 8).
     - **Closed $2p$ subshell relative differences at $r = 2/Z$ (line 69):** Exact leading coefficient is $\left(\frac{43}{48} - \frac{1}{4}\ln 2 - \frac{1}{4}\gamma_E\right)(Z/c)^2 = 0.57824262\,(Z/c)^2$, giving `3.079 × 10^{−5}` ($Z=1, c=137.035999$), `5.782 × 10^{−9}` ($Z=1, c=10000$), and `3.701 × 10^{−5}` ($Z=80, c=10000$), with `0.1856` at $Z=80, c=137.035999$. Exact match.
     - **Closed $2s$ spheres at $c = 137.035999$ (line 71):** With $N = \sqrt{2+2\gamma}$, $r_{\text{in},\mathbf{P}} = \frac{N^2(N-1)}{2Z}$ gives `1.999946748` ($Z=1$) and `0.020466186` ($Z=80$); $r_{\text{out},\mathbf{P}} = r_{\text{out},\Gamma_e} = \frac{N(N+2)(N-1)}{2Z}$ (exact coincidence since $f = -\frac{M}{c}g'$ for $\kappa=-1$) gives `3.999906809` ($Z=1$) and `0.041968445` ($Z=80$); $r_{\text{in},\Gamma_e} = 2 - \frac{3}{4}c^{-2} + O(c^{-4}) = 1.999960061$ ($Z=1$), and $Z r$ values at $Z=80$ (`1.6373`, `1.7242`, `3.3575`) match [prior-qa-q021-boundary-laws.html].
     - **Section 6 $\mathrm{H}_2^+$ scaling & signs (lines 77, 81):** Verified $c^{-2}$ scaling of $\mathbf{P}$ bond shift ($\approx 0.0527/c^2$) and both population shifts ($\approx 0.0220/c^2$ and $0.00224/c^2$), and $c^{-4}$ scaling of axial $|\varphi|^2$ bond shift ($\approx -0.0107/c^4$), as well as signs and LCAO saddle geometry of the $j_z=3/2$ $\pi$ state at $R=8, F=0.002$.
     - **Section 7 normalization discrepancy (line 90):** Verified internal consistency of $h_1 = +12$ ($\mathbf{P}$ wall) and $h_1 = +4$ ($\Gamma_e$ wall) and linear-$m$ slopes, and identified the exact unstated norm factor $\int\Gamma_e\,dV = 16/3$ (Change 10).
  3. **What was not or could not be checked:**
     - **Script execution:** None of the Wolfram Language or C17 scripts could be executed (`run_command` prohibited).
     - **Files inside `checks/`:** In this CLI environment, `read_file` is the only file tool (no directory-listing or glob tool is available without shell commands) and returns `path is a directory, not a file` on `checks`; probes of ~90 candidate filenames did not match the exact filenames inside `checks/`. Consequently, the raw committed output files in `checks/` could not be read directly: specifically, the check pass counts (`36 of 36`, `41 of 41`, `31 of 31`, `13 of 13`, `29 of 29` on line 117), relative Quadrature residuals (`1.2 × 10^{−11}`, `1.0 × 10^{−11}`), the specific off-centre ball and packet numbers (lines 32, 36), the point value `0.287` of $|\nabla\times\mathbf{P}|/(Z|\mathbf{P}|)$ and three-plane-wave helicity check (line 97), and the C17 $\mathrm{H}_2^+$ solver digits beyond the scaling/sign/LCAO checks above (lines 76–81, commit `5b092c5`, research commit `15395ed`, `tools/research/dirac_second`) could not be cross-read against `checks/`.
     - **Out-of-directory site pages and repository notes referenced in the HTML (not followed per instructions):** `../commentary-anderson-ayers-divergence/` (line 20), `../commentary-cioslowski-dirac/` (lines 48, 49, 57, 107, 112), `../bg-schrodinger-dirac/` (line 112), the research solver's notes (line 102), and Lean/repo files referenced in [prior-JET_MAPPING.md] (`CONVENTIONS.md`, `lean/POSTULATES.md`, `QtaimProofs/JetRows.lean`, `CAUSAL_QTAIM_BRIEF_AUDIT.md`, `build/handoff/dirac-boundary/DERIVATION.md`, `site/articles/research-lchem-subsystem-horizons.html`, `site/articles/research-horizon-noether-spacetime.html`).
     - **External literature URLs and full texts:** Cioslowski & Karwowski; Anderson & Ayers (2011, 2018); Pilmé et al. (2014); Dolbeault, Esteban & Séré (`arXiv:2206.06327`); and the restricted full texts of Zapata-Escobar & Maldonado (2025, 2026a, 2026b), for which only [zapata-abstracts.txt] was read.

- **OPEN QUESTIONS:**
  - `None` (all mathematical, citation, and editorial requirements are unambiguous; if the committed scripts in `checks/` are later normalized to $\int_{\mathbb{R}^3}\Gamma_e\,dV = 1$ rather than documenting the $\frac{16}{3}$ norm in Change 10, Table 6's variation columns should be divided by $\frac{16}{3}$, and the actual rendered SVG for `research-dirac-walls-pi` should replace the stub in Change 9).
