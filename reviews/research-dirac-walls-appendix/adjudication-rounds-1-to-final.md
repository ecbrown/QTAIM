# Adjudication of the Gemini review of research-dirac-walls.html

Date 2026-12-05. Page, review, prior files and checks read in `/home/ecbrown/.cache/qtaim-180/agy-dirac/`. Nothing edited
but this file. Numerical checks: plain Python (float64, closed-form Dirac-Coulomb radial functions copied from
`in/checks/tools/research/dirac_second/hydrogen.wl`, c = 137.035999084), script appended at the end, one core-pinned
run. No Wolfram run, no network, no git.

## Verdicts

| # | review claim | verdict |
|---|---|---|
| 1 | squared Dirac action on a held wall is a saddle where psibar psi changes sign (2p1/2) | CONFIRMED |
| 2 | eliminated-action elimination and positivity need E + 2c^2 - V > 0 | CONFIRMED (missing hypothesis; no number on the page is affected) |
| 3 | higher translation derivatives of L diverge at a point nucleus | CONFIRMED (sharper condition: n < 2 gamma) |
| 4 | small proportional to large holds for radial functions, not two-spinors | CONFIRMED (wording) |
| 5 | 2p1/2 hydrogen has a second, inner zero-flux sphere of Gamma_e near 3/(2 sqrt(2) c^2) | PARTLY: the sphere exists; the radius is wrong, it is 3/(2 c^2) to leading order |
| N | tables of sections 2 and 7 use a spinor with integral of Gamma_e = 16/3 | PARTLY: unnormalised, yes; 16/3 only for 2p1/2 and only as c -> infinity; the first table of section 2 uses other states |

The review's FAIL stands on claims 1, 3 and N (statements or numbers that are untrue or undefined as printed); 2, 4 and 5
are missing qualifications.

## 1. Squared Dirac action paired with psibar: CONFIRMED

For real w and a solution, L2(w psi) = w^2 L2(psi) + c^2 |grad w|^2 psibar psi + c^2 w grad w . grad(psibar psi), and
L2(psi) = (c^2/2) lap(psibar psi), so the region value is c^2 Int psibar psi |grad w|^2 + (c^2/2) Oint w^2 d_n(psibar psi):
the page's row. On the wall d_n(psibar psi) = 0 the form is c^2 Int psibar psi |grad w|^2, definite only if psibar psi
has one sign on the region. For kappa = +1 the leading powers at a point nucleus give f/g -> (1 + gamma) c/Z, hence
psibar psi / Gamma_e -> (1 - (1+gamma)/(1-gamma)) / (1 + (1+gamma)/(1-gamma)) = -gamma < 0.

Check (2p1/2, Z = 1): psibar psi / Gamma_e = -0.999973 at r = 1e-8 (-gamma = -0.9999734), -0.650 at r = 0.005, +0.543 at
r = 0.02; zero at r = 0.010886 bohr (about 3/(2c)); the sphere d_r(psibar psi) = 0 is at 1.999933 bohr and holds that
negative core. Z = 80: ratio at the nucleus -0.8119060, the prior page's -0.8119. So w supported inside 0.0109 bohr lowers
the value and w supported outside raises it: a saddle. "Extremum; sign follows psibar psi" is true only for one-signed
psibar psi. Replacement 1.

## 2. E + 2c^2 - V <= 0: CONFIRMED as a missing hypothesis

L_phi(phi, chi* + eta) = -s_E + (E + 2c^2 - V)|eta|^2 and M = c^2/(E + 2c^2 - V): where the bracket vanishes chi* and M
do not exist; where it is negative the identity still holds but both the |eta|^2 term and 2 Int M |phi|^2 |grad w|^2
change sign. "Has one sign
everywhere" (section 9) and "a minimum of S_E" (section 3) therefore need E + 2c^2 - V > 0 on the region. It holds for
every computed case: V <= 0 with E > -2c^2 for the hydrogen-like states; for the field cases |F z| is far below 2c^2 on
any finite box (the bracket would vanish only near z = 2c^2/F: about 10^6 bohr at F = 0.02 for physical c, and still 10^4 bohr in the c = 10 rows). One scope sentence in
section 1 plus the section 9 wording is enough; the review's four separate patches are not needed. Replacements 2 and 3.

## 3. Translation derivatives at a point nucleus: CONFIRMED

With psi_lambda(x) = psi(x - lambda a) on Omega + lambda a, (E - H) psi_lambda = (V(x - lambda a) - V(x)) psi_lambda, so
exactly L(lambda) = Int_Omega Gamma_e(y) [V(y) - V(y + lambda a)] dy. Differentiating under the integral gives the
page's formula only while Gamma_e (a.grad)^n V is integrable. At a point nucleus Gamma_e ~ r^(2 gamma - 2) and
(a.grad)^n (1/r) ~ r^(-n-1), so the integrand is ~ r^(2 gamma - n - 1) dr: absolutely convergent only for n < 2 gamma.
For |kappa| = 1 (gamma < 1) that is n = 1 at most, and only for gamma > 1/2 (Z < c sqrt(3)/2, about 118.7). Equivalently
L(lambda) = Z [Phi(-lambda a) - Phi(0)] with lap Phi = -4 pi Gamma_e, so L has a term proportional to
|lambda|^(2 gamma), whose second derivative diverges as |lambda|^(2 gamma - 2). The review's "all n >= 2 at every Z >= 1"
holds for s1/2 and p1/2 states; for 2p3/2 (gamma near 2) n = 2 and 3 survive, which the review's replacement text does
not allow for.

Check (1s, exact series for Phi): [L(l) + L(-l) - 2L(0)]/l^2 at Z = 80 grows from -1.37e4 (l = 1.3e-4) to -1.42e7
(l = 1.3e-12), local exponent -0.376188 = 2 gamma - 2; at Z = 1 it creeps from -4.1484 (l = 1e-2) to -4.1941 (l = 1e-10)
with local exponent -0.000053 = 2 gamma - 2. The divergence is real at Z = 1 but numerically invisible.

The page's table is unaffected: `check_first.wls` uses a ball of radius 0.8/Z centred at (1.1, -0.4, 0.6)/Z, which
excludes the nucleus. The general bullet is what needs the condition. Replacement 4 (keeps the page's parenthesis, which
the review's version dropped).

## 4. Dilation bullet, "small component proportional to the large": CONFIRMED (wording)

chi = i f(r) Omega_(-kappa,m) = -i f(r) (sigma . rhat) Omega_(kappa,m), so for n_r = 0, where f/g is constant,
chi = const (sigma . rhat) phi: not proportional as two-spinors. What the bullet needs is only
psi^dagger((beta - 1)c^2 - E)psi = -E|phi|^2 - (E + 2c^2)|chi|^2 = 0, that is |chi|^2/|phi|^2 = -E/(E + 2c^2), which
follows from f^2/g^2 = (1 - eps)/(1 + eps) and |Omega_(kappa,m)|^2 = |Omega_(-kappa,m)|^2.

Check: f/g constant in r to 16 digits for 1s and 2p3/2 (Z = 1); f^2/g^2 = 1.33131931e-5 and 3.32823181e-6, equal to
-E/(E + 2c^2). The mathematics of the bullet is right; the sentence is loose. Replacement 5. The review's added "(Z < c)"
is not needed.

## 5. Inner zero-flux sphere of Gamma_e in hydrogen 2p1/2: PARTLY

Existence: CONFIRMED. Gamma_e ~ r^(2 gamma - 2) diverges at the nucleus and rises again to its maximum near 2 bohr, so
there is a minimum between; the prior boundary-laws page says so ("a second sphere ... below the lower limit of this
range" at Z = 1, and Z r = 0.1453 at Z = 40).

Radius: REFUTED. The review kept only g^2 ~ r^2 and the singular power. To the same order one must keep the constant in
g and the slope of f^2: with N = sqrt(2 + 2 gamma) = 2 - 1/(4c^2) + ..., the unnormalised functions near the nucleus are
g^2 = (2/9)(r + 3/(4c^2))^2 and f^2 = (1/(2c^2))(1 - r/3), times r^(-1/c^2) e^(-r). Setting the logarithmic derivative
to zero with r = k/c^2 gives 8k^2 - 6k - 9 = 0, k = 3/2: r = 3/(2c^2) = 7.9877e-5 bohr, not 3/(2 sqrt(2) c^2) = 5.648e-5.

Check: exact root of d_r(g^2 + f^2) = 0 at 7.98827e-5 bohr, r c^2 = 1.5001 (c = 137.036; float64, so only about four digits);
Gamma_e'/Gamma_e is negative inside and positive outside (a minimum). Z = 40 reproduces the prior page's Z r = 0.1453 and
1.7467; Z = 80 has no sphere, as the prior page found. Outer sphere 1.99985355 as printed.

The page should say "outer" and mention the inner sphere, marked derived (it is not in the page's checks), without the
review's formula. If the leading order 3Z/(2c^2)
(Z = 1 derivation above; the Z-scaling is not derived here) is wanted on the page, add it to the check scripts first.
Replacements 6, 7, 8 (and "outer" in replacement 9).

## N. Normalisation: PARTLY

`hydrogen.wl` says "radial functions of the Dirac-Coulomb problem, unnormalised", and `check_rows.wls` (tied walls) and
`check_first.wls` use them directly. So the review is right that the printed variations are not per electron. But:

- 2p1/2, Z = 1 (section 7; second table of section 2): Int Gamma_e dV = 5.33295293 at c = 137.035999084, which is
  16/3 (1 - 7.13e-5); 16/3 is the c -> infinity value (g -> -sqrt(2) (r/3) e^(-r/2)), not "the exact factor". Per
  electron the first variations are 0.0669265 and -1694.205, not the review's 0.0669217 and -1694.08 (those are the
  printed values divided by 16/3). I reproduced the printed unnormalised values: r0^2 M g^2 = 0.35691576 at
  r0 = 5.99989350 and -c^2 r0^2 (g^2 + f^2) = -9035.1163 at r0 = 1.99985355.
- First table of section 2: other states, other norms: 2p3/2 (Z = 1) 767.969; the Z = 80 superposition
  (1, (3+2i)/5, (1-2i)/4) 1.37761e-4. The review's bound 1/12 is correct and the entry -1.0664826 is -0.0013887 per
  electron, inside it. The shift a = (2/7, -3/7, 6/7) is a unit vector.

Every entry is a correct value for the unnormalised state, every identity checked is homogeneous in the norm, and the
signs and the growth with m do not depend on it. The defect is that "one electron" numbers are printed without their
norm. Preferred remedy: normalise in the scripts and regenerate (a change of printed numbers, for the maintainer to
decide). Text-only remedy: replacements 9, 10, 11, which state the fact and type in no number.

## Credit points (views)

- Prior JET_MAPPING work: review right. Its C2 (amplitude row vanishes, proved) and C3 (beta-weighted row gives n.(grad J0 + 2s) = 0, derived) precede the first "What was found" item and section 11 omits the note.
  Credit once in section 11 and soften "added here"; the review's "at every order ... as already established" overstates C2 (first order), and a public page may name but not link an internal note.
- Zapata-Escobar and Maldonado: review right. Three items exist; abstract B's new density is for the Dirac Hamiltonian, not the modified one, and bears on sections 2 to 4.
  Its replacement is acceptable, except that attaching the page's existing link to item B is unverified.
- Dolbeault-Esteban-Sere: review right in substance; the sentence has no derived tag, only the words "derived from", resting on an abstract.
  Mark all-space S_E >= 0 as expected, not shown, until the full text and its hypotheses are read.
- Neutral-question title and lede: partly. The h1 is a question but presupposes "a choice", the title asserts it, and the lede opens with a finding; the prior reviewed page opens with questions only.
  The review's rewording meets the rule; whether the build's check would reject the present opening was not tested.
- Figure stub: not a text defect. `page.py` emits a named placeholder per figure, compiled later by `tools/build_figures.py research-dirac-walls-pi`.
  Render it and compare with the caption before the page passes; deleting the figure, as the review proposes, is the wrong remedy.

## Not settled

- The Wolfram checks were not rerun here (`rerun.log` in the same directory records 36/41/31/13/29 passes from an
  earlier run); H2+ numbers, section 6, were not rechecked.
- Whether arXiv 2206.06327 states the min-max result in the form the page uses (no network).
- Whether the page's link for Zapata-Escobar and Maldonado is item B.
- The Z-dependence of the inner-sphere radius beyond Z = 1 (numerics only: Z = 40 gives Z r = 0.1453).
- Float64 only: the inner root is good to about four digits at c = 137.036; the c = 1000 and 10000 roots (r c^2 = 1.5002, 1.54) are rounding noise and are not used.

## Replacement strings (11)

Each old string occurs exactly once in the page; the page with all eleven applied parses under
`xml.etree.ElementTree`; no exclamation mark, no bold mathvariant, no backtick in any new string. Replacement 9 carries
both the normalisation note and "outer". The page is generated by `page.py`: the same edits belong in the generator.

### 1. C1 squared Dirac, held wall (section 8 table)

old:
```text
<td>extremum; sign follows <math><mrow><mrow><mi>ψ̄</mi><mi>ψ</mi></mrow></mrow></math></td>
```
new:
```text
<td>minimum or maximum where <math><mrow><mrow><mi>ψ̄</mi><mi>ψ</mi></mrow></mrow></math> has one sign on the region; a saddle where it changes sign there, as in 2p<sub>1/2</sub> around a point nucleus</td>
```

### 2. C2 scope of the eliminated action (section 1)

old:
```text
<p>Hartree atomic units, energies <math><mrow><mi>E</mi></mrow></math> from the rest energy. 
```
new:
```text
<p>Hartree atomic units, energies <math><mrow><mi>E</mi></mrow></math> from the rest energy. Throughout, <math><mrow><mi>E</mi><mo>+</mo><mn>2</mn><msup><mrow><mi>c</mi></mrow><mrow><mn>2</mn></mrow></msup><mo>−</mo><mi>V</mi><mo>&gt;</mo><mn>0</mn></mrow></math> on the region considered, as holds wherever <math><mrow><mi>V</mi><mo>≤</mo><mn>0</mn></mrow></math> and <math><mrow><mi>E</mi><mo>&gt;</mo><mo>−</mo><mn>2</mn><msup><mrow><mi>c</mi></mrow><mrow><mn>2</mn></mrow></msup></mrow></math>; where that bracket vanishes the weight <math><mrow><mi>M</mi></mrow></math> and the elimination do not exist, and where it is negative the sign statements of sections 3, 8 and 9 do not hold. 
```

### 3. C2 sign statement (section 9)

old:
```text
has one sign everywhere <span class="tag">derived</span>
```
new:
```text
is positive wherever <math><mrow><mi>E</mi><mo>+</mo><mn>2</mn><msup><mrow><mi>c</mi></mrow><mrow><mn>2</mn></mrow></msup><mo>−</mo><mi>V</mi><mo>&gt;</mo><mn>0</mn></mrow></math>, the condition of section 1 <span class="tag">derived</span>
```

### 4. C3 translation derivatives (section 2)

old:
```text
, the force theorem and its derivatives. <span class="tag">derived</span></li>
```
new:
```text
, the force theorem and its derivatives, for a region whose closure holds no point nucleus, as in the table below. With a point nucleus inside, where <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math> behaves as <math><mrow><msup><mrow><mi>r</mi></mrow><mrow><mrow><mn>2</mn><mi>γ</mi><mo>−</mo><mn>2</mn></mrow></mrow></msup></mrow></math> with <math><mrow><mi>γ</mi><mo>=</mo><msqrt><mrow><msup><mrow><mi>κ</mi></mrow><mrow><mn>2</mn></mrow></msup><mo>−</mo><msup><mrow><mi>Z</mi></mrow><mrow><mn>2</mn></mrow></msup><mo>/</mo><msup><mrow><mi>c</mi></mrow><mrow><mn>2</mn></mrow></msup></mrow></msqrt></mrow></math>, the integral converges absolutely only for <math><mrow><mi>n</mi><mo>&lt;</mo><mn>2</mn><mi>γ</mi></mrow></math>: for s<sub>1/2</sub> and p<sub>1/2</sub> states at most the first order, and that only when <math><mrow><mi>γ</mi><mo>&gt;</mo><mn>1</mn><mo>/</mo><mn>2</mn></mrow></math>; the second derivative of <math><mrow><mi mathvariant="normal">L</mi></mrow></math> along the shift then diverges. <span class="tag">derived</span></li>
```

### 5. C4 dilation wording (section 2)

old:
```text
whose small component is proportional to the large. <span class="tag">derived</span>
```
new:
```text
whose small radial function is a constant multiple of the large one, so that <math><mrow><msup><mrow><mrow><mo>|</mo><mi>χ</mi><mo>|</mo></mrow></mrow><mrow><mn>2</mn></mrow></msup></mrow></math> is the constant multiple <math><mrow><mo>−</mo><mi>E</mi><mo>/</mo><mrow><mo>(</mo><mi>E</mi><mo>+</mo><mn>2</mn><msup><mrow><mi>c</mi></mrow><mrow><mn>2</mn></mrow></msup><mo>)</mo></mrow></mrow></math> of <math><mrow><msup><mrow><mrow><mo>|</mo><mi>φ</mi><mo>|</mo></mrow></mrow><mrow><mn>2</mn></mrow></msup></mrow></math>; the two-spinors themselves are not proportional. <span class="tag">derived</span>
```

### 6. C5 inner sphere (section 5 text)

old:
```text
the zero-flux sphere of <math><mrow><mi>𝐏</mi></mrow></math> goes to 6 bohr, that of <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math> to 2. 
```
new:
```text
the zero-flux sphere of <math><mrow><mi>𝐏</mi></mrow></math> goes to 6 bohr, the outer one of <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math> to 2. Around a point nucleus <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math> of this state grows without bound towards the nucleus, so it has a second, inner zero-flux sphere, a minimum <span class="tag">derived</span>, which the boundary-laws page notes; that sphere shrinks to the nucleus in the limit and is not tabulated here. 
```

### 7. C5 inner sphere (section 5 table head)

old:
```text
<th class="num">sphere of <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math></th>
```
new:
```text
<th class="num">outer sphere of <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math></th>
```

### 8. C5 inner sphere (section 2)

old:
```text
Hydrogen 2p<sub>1/2</sub>, whose sphere of zero flux has radius 1.9998535527 bohr
```
new:
```text
Hydrogen 2p<sub>1/2</sub>, whose outer sphere of zero flux has radius 1.9998535527 bohr
```

### 9. N section 7 (and C5: outer sphere)

old:
```text
</math> at 1.99985), direct integrals to the traced wall:</p>
```
new:
```text
</math> at 1.99985, its outer sphere), direct integrals to the traced wall. The closed-form radial functions of the checks are not normalised to one electron; every entry below is proportional to <math><mrow><mo>∫</mo><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub><mrow><mi>d</mi><mi>V</mi></mrow></mrow></math> of the state over all space:</p>
```

### 10. N section 2, first table

old:
```text
<caption>The two second derivatives differ by the cross term −2∮(a·n) Γ<sub>e</sub> a·∇V, as the next formula requires</caption>
```
new:
```text
<caption>Closed-form states of the checks, not normalised to one electron, on a ball that excludes the nucleus, with a unit shift a; each entry is proportional to the norm ∫Γ<sub>e</sub>dV of its state. The two second derivatives differ by the cross term −2∮(a·n) Γ<sub>e</sub> a·∇V, as the next formula requires</caption>
```

### 11. N section 2, second table

old:
```text
<caption>A wall with the same first order and an arbitrary second order gives the same values</caption>
```
new:
```text
<caption>A wall with the same first order and an arbitrary second order gives the same values; the state is not normalised to one electron (section 7), and each entry is proportional to its norm</caption>
```

## Check script (run as: taskset -c 18-31 nice -n 10 python3 -I chk.py)

```python
import math
from fractions import Fraction
c=137.035999084
def lev(n,k,Z,c):
    a=Z/c; gam=math.sqrt(k*k-a*a); nr=n-abs(k)
    eps=1/math.sqrt(1+(a/(nr+gam))**2)
    N=math.sqrt(n*n-2*nr*(abs(k)-gam)); lam=Z/N
    return gam,nr,eps,N,lam
def rad(n,k,Z,c):
    gam,nr,eps,N,lam=lev(n,k,Z,c)
    ome=(Z/c/(nr+gam))**2; ome=ome/(math.sqrt(1+ome)*(1+math.sqrt(1+ome)))   # 1-eps, stable
    def F1(r): return 1.0 if nr==0 else 1-2*lam*r/(2*gam+1)   # nr<=1
    F2=0.0 if nr==0 else 1.0
    gm1=-(Z/c)**2/(abs(k)+gam)+ (abs(k)-1)   # gam-1
    def g(r): return math.sqrt(1+eps)*r**gm1*math.exp(-lam*r)*((N-k)*F1(r)-nr*F2)
    def f(r): return -math.sqrt(ome)*r**gm1*math.exp(-lam*r)*((N-k)*F1(r)+nr*F2)
    return g,f,(gam,nr,eps,N,lam,ome)
def norm(n,k,Z,c):
    gam,nr,eps,N,lam=lev(n,k,Z,c); _,_,p=rad(n,k,Z,c); ome=p[5]
    # (g^2+f^2) r^2 = r^(2gam) e^(-2 lam r) [ (1+eps)(A0+A1 r)^2 + ome (B0+A1 r)^2 ]
    A1=0.0 if nr==0 else -(N-k)*2*lam/(2*gam+1)
    A0=(N-k)-nr; B0=(N-k)+nr
    co=[(1+eps)*A0*A0+ome*B0*B0, 2*A1*((1+eps)*A0+ome*B0), (1+eps+ome)*A1*A1]
    return sum(co[j]*math.gamma(2*gam+j+1)/(2*lam)**(2*gam+j+1) for j in range(3))
def bis(F,a,b):
    fa=F(a)
    for _ in range(200):
        m=0.5*(a+b); fm=F(m)
        if (fm>0)==(fa>0): a,fa=m,fm
        else: b=m
    return 0.5*(a+b)
def dlog(F,r,h=1e-6): return (math.log(F(r*(1+h)))-math.log(F(r*(1-h))))/(2*r*h)
print("== 2p1/2 Z=1")
g,f,p=rad(2,1,1,c); gam=p[0]
n=norm(2,1,1,c); print("norm int Gamma_e =",repr(n)," 16/3 =",16/3," rel diff",n/(16/3)-1)
G=lambda r:g(r)**2+f(r)**2
ro=bis(lambda r:dlog(G,r),1.5,2.5); print("outer Gamma_e sphere",ro)
ri=bis(lambda r:dlog(G,r),1e-6,1e-2); print("inner Gamma_e sphere",ri," r*c^2 =",ri*c*c," 3/(2 sqrt2 c^2)=",3/(2*math.sqrt(2)*c*c)," 3/(2c^2)=",1.5/c/c)
print("  Gamma_e'/Gamma_e sign at ri/2, 2ri:",dlog(G,ri/2),dlog(G,2*ri))
for cc in (1000.,10000.):
    g2,f2,_=rad(2,1,1,cc); G2=lambda r:g2(r)**2+f2(r)**2
    r2=bis(lambda r:dlog(G2,r),1e-12,1e-3); print("  c=",cc,"inner*c^2 =",r2*cc*cc)
for Z in (40,80):
    g2,f2,_=rad(2,1,Z,c); G2=lambda r:g2(r)**2+f2(r)**2
    import numpy as np
    rs=np.geomspace(1e-8,3/Z,4000); s=[dlog(G2,r) for r in rs]
    roots=[bis(lambda r:dlog(G2,r),rs[i],rs[i+1])*Z for i in range(len(rs)-1) if (s[i]>0)!=(s[i+1]>0)]
    print("  Z=",Z,"Gamma_e spheres Z r:",roots," 1.5 (Z/c)^2 =",1.5*(Z/c)**2)
rs_=bis(lambda r:g(r)**2-f(r)**2,1e-5,0.5); print("psibar psi = 0 at r =",rs_," 3/(2c) =",1.5/c)
S=lambda r:g(r)**2-f(r)**2
rsc=bis(lambda r:(S(r*(1+1e-6))-S(r*(1-1e-6))),1.5,2.5); print("d_r(psibar psi)=0 sphere at",rsc, " psibar psi there >0:",S(rsc)>0)
for r in (1e-8,1e-4,5e-3,0.02,1.0): print("   r=%g  psibar psi/Gamma_e = %.6f"%(r,S(r)/G(r)))
print(" -gamma =",-gam)
g8,f8,p8=rad(2,1,80,c); print("Z=80 2p1/2 ratio at r=1e-12:",(g8(1e-12)**2-f8(1e-12)**2)/(g8(1e-12)**2+f8(1e-12)**2)," -gamma=",-p8[0])
# reproduce page numbers (unnormalised)
E=c*c*(-p[5]); 
rP=bis(lambda r:(g(r*(1+1e-7))-g(r*(1-1e-7)))/(2e-7*r)+2*g(r)/r,5,7)
M=c*c/(E+2*c*c+1/rP)
print("P sphere",rP,"first var (unnormalised) r0^2 M g^2 =",rP**2*M*g(rP)**2," /norm =",rP**2*M*g(rP)**2/n, " page 0.35691576")
print("Gamma sphere first var -c^2 r0^2 n2 =",-c*c*ro**2*G(ro)," /norm =",-c*c*ro**2*G(ro)/n," page -9035.1163")
print("== other norms")
print("2p3/2 Z=1 norm",norm(2,-2,1,c)," -1.0664826/norm =",-1.0664826/norm(2,-2,1,c)," bound 1/12")
ns=norm(2,-1,80,c); npp=norm(2,1,80,c); w=(13/25+5/16)
print("Z=80: 2s norm",ns," 2p1/2 norm",npp," superposition norm",ns+w*npp)
# small radial functions proportional for nr=0
for (nn,k) in ((1,-1),(2,-2)):
    g0,f0,p0=rad(nn,k,1,c); E0=-c*c*p0[5]
    print("n,k",nn,k," f/g at r=.3,2:",f0(.3)/g0(.3),f0(2.)/g0(2.)," f^2/g^2 =",(f0(1.)/g0(1.))**2," -E/(2c^2+E) =",-E0/(2*c*c+E0))
print("== translation: second difference of L for 1s, L(lam)=Z[Phi(lam)-Phi(0)], Gamma=r^(2g-2)e^(-2Zr)")
for Z in (1,80):
    gam=math.sqrt(1-(Z/c)**2)
    def D(x):
        s=0.0
        for k in range(0,60):
            s+=(-2*Z)**k*x**(2*gam+k)/(math.factorial(k)*(2*gam+k)*(2*gam+k+1))
        return -4*math.pi*s
    print(" Z=",Z," 2gamma-2=",2*gam-2)
    prev=None
    for lam in (1e-2/Z,1e-4/Z,1e-6/Z,1e-8/Z,1e-10/Z):
        d2=2*Z*D(lam)/lam**2
        print("   lam=%.1e  [L(l)+L(-l)-2L(0)]/l^2 = %.8e"%(lam,d2), "" if prev is None else " local exponent %.6f"%(math.log(d2/prev)/math.log(lam/plam)))
        prev=d2; plam=lam
```


# Round 2

Date 2026-12-05. Corrected page `/home/ecbrown/.cache/qtaim-180/agy-dirac2/in/research-dirac-walls.html`, re-review
`/home/ecbrown/.cache/qtaim-180/agy-dirac2/report.md`. No new numerical run was needed: each item is settled by a short
derivation or by the page's own check files (read, not rerun). None of the seven changes a number on the page.

| # | defect | verdict |
|---|---|---|
| 1 | heading "Four actions with the same equations" | CONFIRMED |
| 2 | layer coordinate t must be signed, outward | CONFIRMED |
| 3 | "P has a saddle on the axis" in the j_z = 3/2 pi state | CONFIRMED (wording; positions and populations stand) |
| 4 | sigma^{0k} and psibar not defined at first use | CONFIRMED (editorial; the displayed chain already fixes the sign) |
| 5 | ln(f/R^m) needs |f|; multiplier vanishes on the axis | CONFIRMED (minor) |
| 6 | "others: extremum" overbroad | CONFIRMED (minor; both are minima under real amplitude) |
| 7 | unlabelled statements | PARTLY: (a) partly, (b) partly, (c) confirmed |

1. The symmetric and phi-sided densities differ by a divergence and, with chi eliminated under E + 2c^2 - V > 0, give the
   Dirac equations. The least-squares action gives (H - E)^2 psi = 0, which has more local solutions: V = 0, E = 0,
   xi = (1, 0), psi = (-z^2 xi, (i/c) z xi) has H psi = (xi, 0), not zero, and H(xi, 0) = 0 (checked by hand: upper
   -ic sigma_z (i/c) xi = xi; lower 2icz sigma_z xi - 2icz xi = 0). The squared equation at V = 0 is also solved by
   states of total energy -(E + c^2). The page's own text says only "stationary at every Dirac solution" and "Dirac
   solutions satisfy its equation"; the heading says more. The review's heading is adopted.
2. `check_rows.wls` builds the layer as chiL[r - r0, m], so t = r - r0, outward and signed; with the unsigned distance
   the layer is not differentiable at the wall, and with the inward one the first variations and h1 change sign.
3. With j_z = 3/2 the components carry e^{i phi} and e^{2i phi}, so psi = O(rho) at the axis and the bilinear P is
   O(rho^2): P vanishes on the whole axis, at every c. At c = infinity the page's own closed form (check
   "K = grad J0/4 - J0 rho^/(2 rho)", passed to 4.5e-12 in `results/h2p_walls.json`) is P = (rho^2/4) grad(J0/rho^2).
   The code agrees: `h2p_walls.c` finds the point as the "zero of K_z at small rho" (rho = 2e-3, not 0) and notes
   "J0 ~ rho^2". So the isolated saddle belongs to P/rho^2, whose lines of flow are those of P off the axis; the
   printed 0.570466 and 0.570467 are that point. The review's string uses R for the axis distance, which in section 6 is
   the bond length ("At R = 8"); mine uses rho.
4. `hydrogen.wl` has K = (c/2) psibar (i alpha_k) psi, so sigma^{0k} = i alpha_k; the opposite convention flips the sign.
   psibar is defined only in section 4. The review's string is adopted.
5. For phi = f e^{i m phi}(1, 0): s = -m f^2 grad ln R, so P = grad f^2/4 + s/2 = (R^{2m}/4) grad(f^2/R^{2m}), valid
   everywhere; the logarithmic form needs |f| and fails at f = 0 and R = 0. The multiplier R^{2m}/4 vanishes on the axis.
6. On the wall P.n = 0, S_E(w phi) = Int M |phi|^2 |grad w|^2 >= 0 (M > 0) and A_alpha(w psi) = c^2 Int Gamma_e
   |grad w|^2 >= 0, both zero at w = 1: minima, and only within real amplitude (free changes need chi = 0, section 3).
   "Minimum under those real-amplitude changes" is exact; the review's "extremum under ..." is weaker than the page
   already shows.
7. (a) Partly: the sentence attributes the record to another site page and section 11 states what was read, but the
   likeness is this page's judgement and carries no mark. (b) Partly: "only where" is a necessary condition that follows
   from the displayed limit; that the wall does converge there is hedged in sections 8 and 10 but not here. (c)
   Confirmed: "every state" includes negative-energy states, and the limit is marked expected in section 5.

Not settled in round 2: the commentary page cited in 7(a) is not in the directory, so whether it records the SO-ZORA
terms as the sentence says was not checked; the rendered figure is still absent.

## Round 2 replacement strings (12)

Each old string occurs exactly once in the corrected page; that page with all twelve applied parses under
`xml.etree.ElementTree`; no exclamation mark, no bold mathvariant, no backtick in any new string. The same edits belong
in `page.py`.

### R2-1. D1 heading

old:
```text
<h2>1. Four actions with the same equations</h2>
```
new:
```text
<h2>1. Four actions stationary on Dirac solutions</h2>
```

### R2-2. D2 layer coordinate

old:
```text
(<math><mrow><mi>t</mi></mrow></math> the distance from the wall, where <math><mrow><mi>χ</mi></mrow></math> vanishes),</p>
```
new:
```text
(<math><mrow><mi>t</mi></mrow></math> the signed distance from the wall, positive outward, where <math><mrow><mi>χ</mi></mrow></math> vanishes),</p>
```

### R2-3. D3 pi state, text

old:
```text
At R = 8 in a field of 0.002 a.u. the density has a ring of saddle points and vanishes on the axis, while <math><mrow><mi>𝐏</mi></mrow></math> has a saddle on the axis; the walls stay far apart at c = ∞ (computed):</p>
```
new:
```text
At R = 8 in a field of 0.002 a.u. the density has a ring of saddle points and vanishes on the axis. There <math><mrow><mi>𝐏</mi></mrow></math> vanishes too, as the square of the distance <math><mrow><mi>ρ</mi></mrow></math> from the axis; its lines of flow are those of <math><mrow><mi>𝐏</mi><mo>/</mo><msup><mrow><mi>ρ</mi></mrow><mrow><mn>2</mn></mrow></msup></mrow></math>, which has a saddle on the axis; the walls stay far apart at c = ∞ (computed):</p>
```

### R2-4. D3 pi state, caption

old:
```text
and of P (teal, through its axial saddle).
```
new:
```text
and of P (teal, through the axial saddle of P/ρ²).
```

### R2-5. D3 pi state, table head

old:
```text
<th class="num">axial saddle of <math><mrow><mi>𝐏</mi></mrow></math></th>
```
new:
```text
<th class="num">axial saddle of <math><mrow><mi>𝐏</mi><mo>/</mo><msup><mrow><mi>ρ</mi></mrow><mrow><mn>2</mn></mrow></msup></mrow></math></th>
```

### R2-6. D4 conventions

old:
```text
<p>The polarisation field is the Gordon bilinear, equal for <math><mrow><mi>χ</mi></mrow></math> from the lower equation
```
new:
```text
<p>With <math><mrow><mi>ψ̄</mi><mo>=</mo><msup><mrow><mi>ψ</mi></mrow><mrow><mo>†</mo></mrow></msup><mi>β</mi></mrow></math> and <math><mrow><msup><mrow><mi>σ</mi></mrow><mrow><mrow><mn>0</mn><mi>k</mi></mrow></mrow></msup><mo>=</mo><mi>i</mi><msub><mrow><mi>α</mi></mrow><mrow><mi>k</mi></mrow></msub></mrow></math>, the polarisation field is the Gordon bilinear, equal for <math><mrow><mi>χ</mi></mrow></math> from the lower equation
```

### R2-7. D5 logarithm

old:
```text
<math><mrow><mi>𝐏</mi><mo>=</mo><mfrac><mrow><mn>1</mn></mrow><mrow><mn>2</mn></mrow></mfrac><msup><mrow><mi>f</mi></mrow><mrow><mn>2</mn></mrow></msup><mo>∇</mo><mi>ln</mi><mrow><mo>(</mo><mi>f</mi><mo>/</mo><msup><mrow><mi>R</mi></mrow><mrow><mi>m</mi></mrow></msup><mo>)</mo></mrow></mrow></math> in the limit (
```
new:
```text
<math><mrow><mi>𝐏</mi><mo>=</mo><mfrac><mrow><mn>1</mn></mrow><mrow><mn>4</mn></mrow></mfrac><msup><mrow><mi>R</mi></mrow><mrow><mrow><mn>2</mn><mi>m</mi></mrow></mrow></msup><mo>∇</mo><mrow><mo>(</mo><msup><mrow><mi>f</mi></mrow><mrow><mn>2</mn></mrow></msup><mo>/</mo><msup><mrow><mi>R</mi></mrow><mrow><mrow><mn>2</mn><mi>m</mi></mrow></mrow></msup><mo>)</mo></mrow></mrow></math> in the limit, which away from the axis and from the zeros of <math><mrow><mi>f</mi></mrow></math> is <math><mrow><mfrac><mrow><mn>1</mn></mrow><mrow><mn>2</mn></mrow></mfrac><msup><mrow><mi>f</mi></mrow><mrow><mn>2</mn></mrow></msup><mo>∇</mo><mi>ln</mi><mrow><mo>(</mo><mrow><mo>|</mo><mi>f</mi><mo>|</mo></mrow><mo>/</mo><msup><mrow><mi>R</mi></mrow><mrow><mi>m</mi></mrow></msup><mo>)</mo></mrow></mrow></math> (
```

### R2-8. D5 multiplier on the axis

old:
```text
for the aligned Pauli states it is a positive multiple of a gradient.
```
new:
```text
for the aligned Pauli states it is, away from the axis, a positive multiple of a gradient.
```

### R2-9. D6 held-wall row

old:
```text
others: extremum</td>
```
new:
```text
others: minimum under those real-amplitude changes</td>
```

### R2-10. D7a SO-ZORA comparison

old:
```text
Its spin term is of the kind that <a href="../commentary-cioslowski-dirac/">the Dirac boundary page</a> records for the zeroth-order regular approximation with spin–orbit coupling, where spin-current terms enter the boundary (Pilmé and others; Anderson and Ayers).
```
new:
```text
Its spin term resembles the spin-current terms that <a href="../commentary-cioslowski-dirac/">the Dirac boundary page</a> records as entering the boundary for the zeroth-order regular approximation with spin–orbit coupling (Pilmé and others; Anderson and Ayers; originals not read here, see section 11) <span class="tag">expected, not shown</span>.
```

### R2-11. D7b limit of the P wall

old:
```text
so its wall becomes Bader’s only where <math><mrow><mi>𝐬</mi><mo>⋅</mo><mi>n</mi></mrow></math> goes to zero.
```
new:
```text
so its wall can become Bader’s only where <math><mrow><mi>𝐬</mi><mo>⋅</mo><mi>n</mi></mrow></math> goes to zero, and is expected to there <span class="tag">expected, not shown</span>.
```

### R2-12. D7c every state

old:
```text
has the merit that its density goes to Schrödinger–Pauli’s for every state;
```
new:
```text
has the merit that its density goes to Schrödinger–Pauli’s for every positive-energy state (expected);
```


# Round 3

Date 2026-12-05. Built page `/home/ecbrown/.cache/qtaim-180/agy-dirac3/in/research-dirac-walls.html`, review
`/home/ecbrown/.cache/qtaim-180/agy-dirac3/report.md`. Derivations only; no new numerical run. Verdicts are strict in
both directions: "wording" means the page was already true under its own definitions.

| item | verdict |
|---|---|
| A3 / M3: aria-label "its axial saddle" | CONFIRMED (leftover wording, same point as round 2; not a number) |
| A5 / M4b: "away from the axis" for P = (1/4) R^{2m} grad(f^2/R^{2m}) | REFUTED (stricter wording; the identity holds on the axis by continuity) |
| A6: "minimum" clashes with the sign of -S_E | PARTLY (true for S_E and A_alpha as sections 3 and 4 define them; the cell did not name the sign) |
| M1: "both signs" for a following wall is false for A_alpha | CONFIRMED (mathematics; my round-2 string left this cell untouched) |
| M2: "coupled in total angular momentum"; "walls stay apart" | PARTLY (imprecise for the molecule; the no-field case is already stated in section 6) |
| M4a: positive-energy scope in In short and section 5 | PARTLY (wording preference; one real inconsistency: In short states the density limit unhedged, section 5 marks it expected) |
| E1: figure unreadable in dark mode | CONFIRMED (editorial) |
| E2: psi_2 and h_1 conventions unstated in section 2 | CONFIRMED (editorial; psi_2 is nowhere defined) |
| E3a: row 4 "under those changes" | REFUTED (the row's third column already says real amplitude) |
| E3b: "A >= 0 with its literal wall term" | CONFIRMED (editorial; the literal form has no wall term, section 4) |

- M1. The mass-term cross term of |(H - E) psi~|^2 is -2c^2 div P(psi~) for every spinor, P(psi~) = -c Im(phi~^+ sigma
  chi~) (the page's `check_first.wls` asserts this off shell). So A_alpha(Omega, psi~) = Int |(H - E) psi~|^2 +
  2c^2 Oint P(psi~).n, which matches the page's row for psi~ = w psi since P(w psi) = w^2 P. If the wall follows
  P(psi~).n = 0 the wall term is zero for every lambda and A_alpha >= 0 = its value at the solution: never negative.
  Under real amplitude the wall does not even move. Section 7 tried only -S_E on the P wall and A_g on the Gamma_e wall,
  and In short says so correctly; only the table cell overreached. For the first-order action "both signs" stands for
  any wall rule (interior packets of section 2 do not touch the wall); for the eliminated action section 7 shows it.
- A6. S_E(w phi) = Int M |phi|^2 |grad w|^2 >= 0 on the wall P.n = 0: a minimum of S_E, as section 3 says in those
  words, hence a maximum of -S_E, the sign used in sections 1 and 7. The new string names both.
- M2. In H2+ the eigenstates carry j_z, not j; "coupled in total angular momentum" fits only the atom. The walls of the
  field-free pi state coincide on the midplane by reflection (section 6 says so); the sentence in section 5 and the
  In short item did not repeat the condition "in a field". Neither is a wrong number or formula.
- A5 / M4b. With s = -m f^2 grad ln R, P = grad f^2/4 - (m/2) f^2 Rhat/R = (R^{2m}/4) grad(f^2/R^{2m}) off the axis.
  A regular orbital has f = R^{|m|} u, so for m > 0 the right side is (R^{2m}/4) grad u^2, smooth on the axis; for m < 0
  it equals (R^{2|m|}/4) grad u^2 + |m| u^2 R^{2|m|-1} Rhat, with limit zero. The formula is the continuous extension
  everywhere; no change needed.
- M4a. Section 1 already restricts to E + 2c^2 - V > 0 and the page treats bound electron states; the review's
  negative-energy example is outside what any reader would take the sentence to cover. The two strings are offered as
  optional, for agreement with section 8.
- E1. The prior reviewed page's figures carry `background:#ffffff;border-radius:8px;` in their style; this figure does
  not, and its 55 text and axis fills are #18202a on a dark surface. `page.py` writes `"style": ""` into the figure
  manifest: set it there.
- E2. D(lambda) = Re psi_l^+(E - H)psi_l has D(0) = 0, D'(0) = Re psi^+(E - H)psi_1 and D''(0) = 2 Re psi_1^+(E - H)psi_1
  + Re psi^+(E - H)psi_2 with psi_2 the second derivative, so the displayed coefficient 1 on delta L[psi_2] needs the
  factor 1/2 in the expansion.

## Own reading of the whole page

After these strings I find no remaining defect of mathematics or numbers. Every displayed identity has now been
re-derived by two independent readers; the hydrogen numbers were reproduced here in round 1; the pi-state positions
(0.570466, 2.602007, 1.682123) agree with `results/h2p_walls.json`. Not independently recomputed by anyone in these
rounds: the other H2+ entries of section 6 (C17 solver) and the quadrature residuals, which rest on the committed check
outputs and the rerun log (36, 41, 31, 13, 29 passes). The section 8 table is the most compressed part of the page and
produced defects in all three rounds; with row 2 now naming each action it says nothing the sections do not show. Open
by declaration, not defects: the Dolbeault-Esteban-Sere step, the unread originals, tied families of vanishing first
variation.

## Round 3 replacement strings (9)

Each old string occurs exactly once in the built page; with all nine applied: main element parses (whole document: syntax error: line 1, column 0); no exclamation mark, no bold mathvariant, no backtick
in any new string. Strings 5 and 6 are optional. The same edits belong in `page.py` (string 7 in the figure manifest
style, string 4 in the figure label).

### R3-1. M1 and held-wall sign (section 8, row 2)

old:
```text
others: minimum under those real-amplitude changes</td><td>both signs</td>
```
new:
```text
<math><mrow><msub><mrow><mi>S</mi></mrow><mrow><mi>E</mi></mrow></msub></mrow></math> and <math><mrow><msub><mrow><mi>A</mi></mrow><mrow><mi>α</mi></mrow></msub></mrow></math>: minimum under those real-amplitude changes (with the Lagrangian sign, <math><mrow><mo>−</mo><msub><mrow><mi>S</mi></mrow><mrow><mi>E</mi></mrow></msub></mrow></math>: maximum)</td><td>first-order and eliminated: both signs; <math><mrow><msub><mrow><mi>A</mi></mrow><mrow><mi>α</mi></mrow></msub></mrow></math>: never negative when its wall follows the bilinear <math><mrow><mi>𝐏</mi></mrow></math> of the trial spinor, a case not among those of section 7</td>
```

### R3-2. M2 section 5

old:
```text
The walls stay apart for the limits of the Dirac eigenstates, which are coupled in total angular momentum at every finite <math><mrow><mi>c</mi></mrow></math>.
```
new:
```text
Where the walls are apart at finite <math><mrow><mi>c</mi></mrow></math> (hydrogen 2p; the π state in a field), they stay apart for the limits of the Dirac eigenstates, in which spin and orbital motion are coupled at every finite <math><mrow><mi>c</mi></mrow></math>: in total angular momentum in the atom, in its projection on the axis in the molecule.
```

### R3-3. M2 In short

old:
```text
for hydrogen 2p and for a π state of H₂⁺ the walls stay apart.
```
new:
```text
for hydrogen 2p and for a π state of H₂⁺ in a field the walls stay apart.
```

### R3-4. M3 aria-label

old:
```text
and the polarisation wall through its axial saddle,
```
new:
```text
and the polarisation wall through the axial saddle of P/ρ²,
```

### R3-5. M4 scope, In short (optional)

old:
```text
<li><b>As c grows</b> the densities <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math> and <math><mrow><msup><mrow><mrow><mo>|</mo><mi>φ</mi><mo>|</mo></mrow></mrow><mrow><mn>2</mn></mrow></msup></mrow></math> go to Schrödinger–Pauli’s, so their walls are expected to go to Bader’s,
```
new:
```text
<li><b>As c grows</b>, for positive-energy states, the densities <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math> and <math><mrow><msup><mrow><mrow><mo>|</mo><mi>φ</mi><mo>|</mo></mrow></mrow><mrow><mn>2</mn></mrow></msup></mrow></math> are expected to go to Schrödinger–Pauli’s and their walls to Bader’s,
```

### R3-6. M4 scope, section 5 (optional)

old:
```text
<p>As <math><mrow><mi>c</mi><mo>→</mo><mo>∞</mo></mrow></math>, <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math> and <math><mrow><msup><mrow><mrow><mo>|</mo><mi>φ</mi><mo>|</mo></mrow></mrow><mrow><mn>2</mn></mrow></msup></mrow></math> become
```
new:
```text
<p>As <math><mrow><mi>c</mi><mo>→</mo><mo>∞</mo></mrow></math>, for positive-energy states, <math><mrow><msub><mrow><mi>Γ</mi></mrow><mrow><mi>e</mi></mrow></msub></mrow></math> and <math><mrow><msup><mrow><mrow><mo>|</mo><mi>φ</mi><mo>|</mo></mrow></mrow><mrow><mn>2</mn></mrow></msup></mrow></math> become
```

### R3-7. E1 figure background (set the style in the figure manifest; this is the built form)

old:
```text
between nuclei at z = -4 and 4" style="width:100%;height:auto;display:block;">
```
new:
```text
between nuclei at z = -4 and 4" style="width:100%;height:auto;display:block;background:#ffffff;border-radius:8px;">
```

### R3-8. E2 conventions of the moving-wall formula

old:
```text
<p>Because the density vanishes on the whole region at <math><mrow><mi>λ</mi><mo>=</mo><mn>0</mn></mrow></math>, in the moving-wall formula
```
new:
```text
<p>Write <math><mrow><msub><mrow><mi>ψ</mi></mrow><mrow><mi>λ</mi></mrow></msub><mo>=</mo><mi>ψ</mi><mo>+</mo><mi>λ</mi><msub><mrow><mi>ψ</mi></mrow><mrow><mn>1</mn></mrow></msub><mo>+</mo><mfrac><mrow><mn>1</mn></mrow><mrow><mn>2</mn></mrow></mfrac><msup><mrow><mi>λ</mi></mrow><mrow><mn>2</mn></mrow></msup><msub><mrow><mi>ψ</mi></mrow><mrow><mn>2</mn></mrow></msub><mo>+</mo><mo>⋯</mo></mrow></math> and <math><mrow><msub><mrow><mi>h</mi></mrow><mrow><mn>1</mn></mrow></msub></mrow></math> for the first-order outward normal motion of the wall. Because the density vanishes on the whole region at <math><mrow><mi>λ</mi><mo>=</mo><mn>0</mn></mrow></math>, in the moving-wall formula
```

### R3-9. E3 literal form

old:
```text
</math> with its literal wall term. <span class="tag">derived</span>
```
new:
```text
</math> in its literal form, which has no wall term. <span class="tag">derived</span>
```


# Final read

Date 2026-12-05. Built page `/home/ecbrown/.cache/qtaim-180/agy-dirac4/research-dirac-walls.built.html`, read whole,
section 8 first and cell by cell.

## Verdict: SOUND, with three small labelling and rounding corrections below

No defect of mathematics remains that I can find. Section 8, every cell: row 1 (first-order, no wall; saddle; both
signs) follows from section 2; row 2 now names S_E, A_alpha and the sign of -S_E on the held wall, and on the following
wall separates first-order and eliminated (both signs, sections 2 and 7) from A_alpha (never negative, by
A_alpha = Int |(H - E) psi~|^2 + 2c^2 Oint P(psi~).n); row 3 (A_g: minimum under real amplitude, both signs in
section 7); row 4 (sign of psibar psi; saddle in 2p1/2). The limit column is marked expected throughout.

## Remaining defects (3 strings)

- F1, labelling. The figure's aria-label still reads "the polarisation wall through its axial saddle"; round-3 string 4
  did not reach the built page (the label comes from the figure manifest).
- F2, number. "within 4 x 10^-12 bohr": the generator rounds max(|zJ|, |zK|, |zL|) = 4.353e-12 to one figure, so the
  stated bound is below the value it bounds. Either round up in `page.py` or say "about".
- F3, number, same kind. "at worst 1.0 x 10^-11": the worst residual is 1.0303e-11. (The "to 1.2 x 10^-11" of section 2
  is 1.2028e-11 and is not phrased as a bound; left.)

## Numbers: what was checked and how

- All 96 distinct decimal numbers on the page were matched by script against `results/*.json` (committed outputs):
  82 directly at their printed precision; the 12 bond-point shifts and the 3.8e-8 order difference recomputed here as
  differences of the stored positions (the c = 137 row uses the second stored run, consistent in all its columns); 0.09
  is the prose rounding of 0.08978.
- The rerun directory's six result files are identical, value for value, to the committed ones (five Wolfram studies,
  36/41/31/13/29 passes, and `h2p_walls.json`, 12 runs), at a different research commit with the same solver commit
  and the same `h2p_walls.c` hash.
- Recomputed independently by me (plain Python, round 1): the hydrogen 2p1/2 spheres at c = 137.036, the two first
  variations of section 7, the norms, the psibar psi sign change, the inner sphere, f/g constancy, the translation
  divergence. Checked by arithmetic here: the c^-2 and c^-4 scalings of section 6 (products with c^2 or c^4 constant to
  2 per cent from c = 137 to 10), bulk + wall = formula in the second table of section 2, the closed-subshell formula
  against its p1/2 and p3/2 values.
- Figure: rendered and inspected. Nuclei at z = -4 and 4, dashed midplane, teal wall leaving the axis at about 0.57,
  violet wall meeting the axis at about 1.37 and passing through its marker at (1.68, 2.60): as the table and caption
  say.

## Resting only on the committed check outputs (not recomputed by me)

- Every H2+ number of section 6 (C17 solver): positions, shifts, populations, ring and saddle.
- The quadrature tables: both tables of section 2, the eight second variations of section 7 (I reproduced only the two
  first variations), the residuals 1.2e-11 and 1.0e-11, the closed-shell table and the 2s spheres of section 5, the c =
  1000 and 10000 rows of the 2p1/2 table, 0.287 and the plane-wave statement of section 8.
- The pass counts, which I read from the rerun log and the JSON, not from a run of my own.

Not checked at all: the literature (abstracts only, as the page says), the other site pages it links to, the
Dolbeault-Esteban-Sere step (marked expected), dark-mode legibility of the figure (left as editorial by the coordinator).

## Final-read replacement strings (3)

Each old string occurs exactly once in the built page; its main element parses with all three applied.

### F-1. F1 aria-label of the figure (round-3 string 4 is not in the built page)

old:
```text
and the polarisation wall through its axial saddle,
```
new:
```text
and the polarisation wall through the axial saddle of P/ρ²,
```

### F-2. F2 bound printed below its value (largest bond-point offset is 4.353e-12)

old:
```text
within 4 × 10<sup>−12</sup> bohr of it
```
new:
```text
within about 4 × 10<sup>−12</sup> bohr of it
```

### F-3. F3 bound printed below its value (worst residual is 1.0303e-11)

old:
```text
agree to at worst 1.0 × 10<sup>−11</sup> relative
```
new:
```text
agree to about 1.0 × 10<sup>−11</sup> relative at worst
```
