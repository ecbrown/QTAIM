(* Numerical checks of the spinor, spacetime-algebra and Maxwell identities used on the Standard Model page.
   Dirac representation, signature (+,-,-,-).  Prints True/False and residuals.  Standalone. *)
SeedRandom[3];
sx = PauliMatrix[1]; sy = PauliMatrix[2]; sz = PauliMatrix[3]; I2 = IdentityMatrix[2]; Z2 = 0 I2; I4 = IdentityMatrix[4];
g0 = ArrayFlatten[{{I2, Z2}, {Z2, -I2}}];
gk = Table[ArrayFlatten[{{Z2, s}, {-s, Z2}}], {s, {sx, sy, sz}}];
g = Prepend[gk, g0]; eta = DiagonalMatrix[{1, -1, -1, -1}];
ps = g[[1]] . g[[2]] . g[[3]] . g[[4]];            (* the pseudoscalar i *)
g5 = I ps;
mk[a_, b_] := a . eta . b;
rc[n_] := RandomReal[{-1, 1}, n] + I RandomReal[{-1, 1}, n];
bil[p_, M_] := Conjugate[p] . g0 . M . p;
(* 1. Fierz identities for a generic spinor *)
psi = rc[4];
rS = Re[bil[psi, I4]]; rP = Re[I bil[psi, g5]];
J = Table[Re[bil[psi, g[[m]]]], {m, 4}]; J5 = Table[Re[bil[psi, g[[m]] . g5]], {m, 4}];
Print["Fierz J.J - (rS^2+rP^2) = ", mk[J, J] - (rS^2 + rP^2), "   J.J5 = ", mk[J, J5]];
(* 2. chiral eigenstates *)
Do[
  pr = (I4 + s g5)/2; pc = pr . psi;
  cJ = Table[Re[bil[pc, g[[m]]]], {m, 4}];
  Print["chirality ", s, ": |rhoS| = ", Abs[bil[pc, I4]], "  |rhoP| = ", Abs[bil[pc, g5]], "  J.J = ", mk[cJ, cJ], "  psi^dag psi = ", Conjugate[pc] . pc // Re],
  {s, {1, -1}}];
Print["g5 Hermitian: ", ConjugateTranspose[g5] == g5, "   g5 anticommutes with g0: ", Norm[g0 . g5 + g5 . g0, "Frobenius"] < 10^-12];
(* 3. spacetime algebra on the even subalgebra *)
bas = Join[{I4}, Flatten[Table[g[[a]] . g[[b]], {a, 4}, {b, a + 1, 4}], 1], {ps}];
sgn = {1, -1, -1, -1, -1, -1, -1, 1};
A = Transpose[Flatten /@ bas];
coef[M_] := PseudoInverse[A] . Flatten[M];
revm[M_] := Total[MapThread[#1 #2 #3 &, {sgn, coef[M], bas}]];
rnd[] := Total[RandomReal[{-1, 1}, 8] bas];
p = rnd[]; pt = revm[p]; Q = p . pt;
c0 = Tr[Q]/4; c5 = Tr[Q . Inverse[ps]]/4;
Print["psi psi~ is scalar+pseudoscalar: ", Norm[Q - c0 I4 - c5 ps, "Frobenius"] < 10^-10, "   psi~ psi = psi psi~: ", Norm[pt . p - Q, "Frobenius"] < 10^-10];
Jm = p . g0 . pt;
Print["J^2 = ", Tr[Jm . Jm]/4, "   rho^2 = c0^2 + c5^2 = ", c0^2 + c5^2 // Re];
s3 = g[[4]] . g[[1]]; chi = rnd[];
Do[
  pc = chi . (I4 + s s3);
  Print["psi sigma3 = ", s, " psi: ", Norm[pc . s3 - s pc, "Frobenius"] < 10^-10, "   psi psi~ = 0: ", Norm[pc . revm[pc], "Frobenius"] < 10^-10,
        "   J^2 = ", Abs[Tr[(pc . g0 . revm[pc]) . (pc . g0 . revm[pc])]/4]],
  {s, {1, -1}}];
(* 4. Maxwell field *)
Ev = RandomReal[{-1, 1}, 3]; Bv = RandomReal[{-1, 1}, 3];
sig = Table[gk[[k]] . g0, {k, 3}];
F = Total[Ev sig] + ps . Total[Bv sig];
F2 = F . F;
Print["F^2 scalar = ", Re[Tr[F2]/4], "  E^2-B^2 = ", Ev . Ev - Bv . Bv, "   F^2 pseudoscalar = ", Re[Tr[F2 . Inverse[ps]]/4], "  2 E.B = ", 2 Ev . Bv];
