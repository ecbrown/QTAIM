#!/usr/bin/env wolframscript
(* lchem-to-selector-hydrogen-stark.wls - hydrogen in a uniform field: the virial partition of the atomic energy.
   Companion to concordance/lchem-to-selector.md, section 6. Wolfram Language 15, exact arithmetic.

   Setting (atomic units): H = p^2/2 - 1/r + eps z, the nucleus at the origin, eps the field. One atom, so the
   partition is the whole space. The ground state is expanded in eps with the Dalgarno-Lewis method: psi = F psi0,
   psi0 = exp(-r)/sqrt(Pi), E0 = -1/2, and (H0 - E0)(F psi0) = psi0 (-1/2 Lap F + dF/dr).

   First order:  -1/2 Lap F1 + dF1/dr = -z, with E1 = <z> = 0.
   Second order: -1/2 Lap F2 + dF2/dr = -z F1 + E2.
   The polynomial ansatz for F1 and F2 is solved here by matching coefficients; nothing is typed in.
   Coordinates: r, u = cos(theta). Axisymmetric Laplacian: (1/r^2) d_r(r^2 d_r f) + (1/r^2) d_u((1 - u^2) d_u f).
   A volume integral is 2 Pi Int r^2 dr Int du. |grad f|^2 = (d_r f)^2 + (1 - u^2)(d_u f)^2/r^2.

   Checks printed as PASS or FAIL:
    1. the first- and second-order equations hold in Cartesian coordinates for the solved F1 and F2;
    2. E2 = <psi0|z|psi1> = -9/4 from the first-order function alone, and alpha = 9/2 from E2 = -alpha/2 and from
       <z> = -alpha eps (Hellmann-Feynman: <z> = dE/deps);
    3. the virial relation 2T = <1/r> + eps <z> through eps^2;
    4. <H> = -1/2 - (9/4) eps^2 through eps^2, and T = 1/2 - (27/4) eps^2;
    5. the partition E(Omega) = T + V_C-virial + V_F-virial equals -T = -1/2 + (27/4) eps^2, which has the wrong sign
       and three times the size of the exact Stark shift -(9/4) eps^2;
    6. the difference <H> - (-T) is 2 eps <z> = -9 eps^2, twice the external potential energy eps <z>.

   Usage: run_review_guarded.sh concordance/lchem-to-selector-hydrogen-stark.wls
   Prints PASS or FAIL for each line and exits 0 only if every line passes. *)

ClearAll["Global`*"];

(* ---- unknown polynomial ansatz, solved by matching coefficients ---- *)
psi0[r_] := Exp[-r]/Sqrt[Pi];
lap[f_] := D[r^2 D[f, r], r]/r^2 + D[(1 - u^2) D[f, u], u]/r^2;
dl[F_] := -1/2 lap[F] + D[F, r];   (* (H0 - E0)(F psi0) = psi0 dl[F] *)

F1ansatz = Sum[a1[n] r^n, {n, 0, 4}] + Sum[b1[n] r^n, {n, 0, 4}] r^2 (3 u^2 - 1) + Sum[c1[n] r^n u, {n, 0, 4}];
res1 = Expand[r^2 (dl[F1ansatz] + r u)];
eq1 = DeleteCases[Flatten[CoefficientList[res1, {r, u}]], 0];
unk1 = Join[Table[a1[n], {n, 0, 4}], Table[b1[n], {n, 0, 4}], Table[c1[n], {n, 0, 4}]];
sol1 = Quiet[Solve[Thread[eq1 == 0], unk1], Solve::svars][[1]];
(* the constant of F1 is a normalization freedom; set it to zero *)
F1 = Simplify[F1ansatz /. sol1 /. a1[0] -> 0 /. {a1[_] -> 0, b1[_] -> 0, c1[_] -> 0}];

F2ansatz = Sum[a2[n] r^n, {n, 0, 6}] + Sum[b2[n] r^n, {n, 0, 6}] r^2 (3 u^2 - 1);
res2 = Expand[r^2 (dl[F2ansatz] + r u F1 - E2)];
eq2 = DeleteCases[Flatten[CoefficientList[res2, {r, u}]], 0];
unk2 = Join[Table[a2[n], {n, 0, 6}], Table[b2[n], {n, 0, 6}], {E2}];
sol2 = Quiet[Solve[Thread[eq2 == 0], unk2], Solve::svars][[1]];
E2val = E2 /. sol2;
F2 = Simplify[F2ansatz /. sol2 /. a2[0] -> 0 /. {a2[_] -> 0, b2[_] -> 0}];

(* ---- check 1: the equations hold in Cartesian coordinates ---- *)
cart = {r -> Sqrt[x^2 + y^2 + z^2], u -> z/Sqrt[x^2 + y^2 + z^2]};
psi0c = Exp[-Sqrt[x^2 + y^2 + z^2]]/Sqrt[Pi];
H0[f_] := -1/2 (D[f, {x, 2}] + D[f, {y, 2}] + D[f, {z, 2}]) - f/Sqrt[x^2 + y^2 + z^2];
psi1c = (F1 /. cart) psi0c;
psi2c = (F2 /. cart) psi0c;
pts = {{1/3, 2/5, -1/7}, {-3/4, 1/5, 2/3}, {2, -1/3, 1/2}};
at[expr_, p_] := Simplify[expr /. Thread[{x, y, z} -> p]];
eqA = Table[at[(H0[psi1c] + 1/2 psi1c + z psi0c), p], {p, pts}];
eqB = Table[at[(H0[psi2c] + 1/2 psi2c + z psi1c - E2val psi0c), p], {p, pts}];
ok1 = And @@ (# === 0 & /@ eqA) && And @@ (# === 0 & /@ eqB);

(* ---- expectation values through eps^2 ---- *)
psi[r_, u_] := psi0[r] (1 + eps F1 + eps^2 F2);
int3[f_] := 2 Pi Integrate[r^2 Integrate[Expand[f], {u, -1, 1}], {r, 0, Infinity}, Assumptions -> eps \[Element] Reals];
norm = int3[psi[r, u]^2];
grad2 = D[psi[r, u], r]^2 + (1 - u^2) D[psi[r, u], u]^2/r^2;
ser[expr_] := Simplify[Normal[Series[expr, {eps, 0, 2}]]];
Tval = ser[int3[grad2/2]/norm];
invr = ser[int3[psi[r, u]^2/r]/norm];
zval = ser[int3[psi[r, u]^2 r u]/norm];       (* <z> *)
Hval = ser[Tval - invr + eps zval];

E2direct = Simplify[int3[psi0[r]^2 r u F1]];          (* <psi0| z |psi1> with <psi0|psi0> = 1 *)
alphaFromE2 = -2 E2val;
alphaFromZ = Simplify[-Coefficient[zval, eps, 1]];
virialResidual = ser[2 Tval - invr - eps zval];
partition = ser[Tval - invr - eps zval];       (* T + virial of Coulomb force (= -<1/r>) + virial of field force (= -eps <z>) *)
stark = Coefficient[Hval, eps, 2];
starkPartition = Coefficient[partition, eps, 2];
diff = ser[Hval - partition];

zq[expr_] := Simplify[expr] === 0;
lines = {
  {"Dalgarno-Lewis equations of first and second order hold in Cartesian coordinates (3 exact points each)", ok1},
  {"second-order energy E2 = <psi0|z|psi1> = -9/4 from the first-order function alone: E2 = " <> ToString[E2direct, InputForm], zq[E2direct + 9/4] && zq[E2val - E2direct]},
  {"alpha = 9/2 from the second-order energy, E2 = -alpha/2: alpha = " <> ToString[alphaFromE2, InputForm], zq[alphaFromE2 - 9/2]},
  {"alpha = 9/2 from <z> = -alpha eps (Hellmann-Feynman, <z> = dE/deps): <z> = " <> ToString[zval, InputForm], zq[alphaFromZ - 9/2]},
  {"virial relation 2T = <1/r> + eps <z> through eps^2: residual = " <> ToString[virialResidual, InputForm], zq[virialResidual]},
  {"<H> = -1/2 - (9/4) eps^2 through eps^2: <H> = " <> ToString[Hval, InputForm], zq[Hval - (-1/2 - 9/4 eps^2)]},
  {"T = 1/2 - (27/4) eps^2 through eps^2: T = " <> ToString[Tval, InputForm], zq[Tval - (1/2 - 27/4 eps^2)]},
  {"partition sum T + V_C(virial) + V_F(virial) = -T = -1/2 + (27/4) eps^2: " <> ToString[partition, InputForm], zq[partition - (-1/2 + 27/4 eps^2)] && zq[partition + Tval]},
  {"partition Stark term +27/4 against exact -9/4: wrong sign, ratio " <> ToString[starkPartition/stark, InputForm], zq[starkPartition/stark + 3]},
  {"<H> - (-T) = 2 eps <z> = -9 eps^2: " <> ToString[diff, InputForm], zq[diff + 9 eps^2] && zq[diff - 2 eps zval]}
};
allPass = True;
say[s_String] := WriteString["stdout", s <> "\n"];
Do[
  say[If[l[[2]] === True, "PASS  ", (allPass = False; "FAIL  ")] <> l[[1]]],
  {l, lines}
];
say["F1 = " <> ToString[F1, InputForm]];
say["F2 = " <> ToString[F2, InputForm]];
say[If[allPass, "ALL PASS", "SOME FAIL"]];
Exit[If[allPass, 0, 1]];
