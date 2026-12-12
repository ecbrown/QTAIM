#!/usr/bin/env wolframscript
(* lchem-to-selector-identities.wls - exact identity checks behind sections 3 and 5 of concordance/lchem-to-selector.md.
   Wolfram Language 15, symbolic. Each line prints PASS or FAIL; the script exits 0 only if every line passes.

   1. The Dirac matrices in the standard representation satisfy {gamma^mu, gamma^nu} = 2 eta^{mu nu} with
      gamma^0 = beta, gamma^k = beta alpha_k, signature (+,-,-,-), and for real potentials
      psibar gamma^mu A_mu psi = psi^dagger (phi - alpha.A) psi, A_mu = (phi, -A).
   2. With the field tensor F^{mu nu} of Greiner and Reinhardt (1996), eq. (6.2), p. 142 (Lorentz-Heaviside units, c = 1):
      F_{ab} F^{ab} = -2 (E^2 - B^2)                                   (their eq. (6.8a));
      T^{mu nu} = (1/4) g^{mu nu} F_{ab} F^{ab} + F^{mu s} F_s^nu        (their eq. (6.40) without sources) has
      T^{00} = (E^2 + B^2)/2, T^{0k} = (E x B)_k, T^{ij} = -[E_i E_j + B_i B_j - (1/2) delta_ij (E^2 + B^2)],
      T^{mu nu} symmetric and traceless. So the spatial part of T^{mu nu} is minus the Maxwell stress.
   3. With laplacian(phi) = -4 pi rho:  |grad phi|^2/(8 pi) - rho phi = -(1/2) rho phi + div(phi grad phi)/(8 pi).
   4. For a complex field chi = u + i v, real vector potential A and covariant derivative D_k = d_k - i a A_k:
      Re(chi* D^2 chi) + |D chi|^2 = (1/2) laplacian(|chi|^2), so the on-shell value of the nonrelativistic
      Lagrangian density chi*(i hbar d_t - q phi) chi - (hbar^2/2M)|D chi|^2 is -(hbar^2/4M) laplacian(|chi|^2).

   Usage: run_review_guarded.sh concordance/lchem-to-selector-identities.wls *)

ClearAll["Global`*"];
say[s_String] := WriteString["stdout", s <> "\n"];
allPass = True;
report[label_String, ok_] := (If[ok =!= True, allPass = False]; say[If[ok === True, "PASS  ", "FAIL  "] <> label]);

(* ---- 1. Dirac matrices ---- *)
sig = {PauliMatrix[1], PauliMatrix[2], PauliMatrix[3]};
id2 = IdentityMatrix[2]; z2 = ConstantArray[0, {2, 2}];
blk[a_, b_, c_, d_] := ArrayFlatten[{{a, b}, {c, d}}];
alpha = Table[blk[z2, sig[[k]], sig[[k]], z2], {k, 3}];
beta = blk[id2, z2, z2, -id2];
gam = Prepend[Table[beta . alpha[[k]], {k, 3}], beta];            (* gamma^mu, mu = 0..3 *)
eta = DiagonalMatrix[{1, -1, -1, -1}];
clifford = And @@ Flatten[Table[
    gam[[m]] . gam[[n]] + gam[[n]] . gam[[m]] == 2 eta[[m, n]] IdentityMatrix[4], {m, 4}, {n, 4}]];
report["{gamma^mu, gamma^nu} = 2 eta^{mu nu} for gamma^0 = beta, gamma^k = beta alpha_k, signature (+,-,-,-)", clifford];

psi = Table[a[i] + I b[i], {i, 4}];                                   (* generic complex spinor *)
psibar = Conjugate[psi] . gam[[1]];
Avec = {A1, A2, A3};
Alow = {phi, -A1, -A2, -A3};                                          (* A_mu *)
lhs = Sum[psibar . gam[[m]] . psi Alow[[m]], {m, 4}];
rhs = Conjugate[psi] . (phi IdentityMatrix[4] - Sum[Avec[[k]] alpha[[k]], {k, 3}]) . psi;
report["psibar gamma^mu A_mu psi = psi^dagger (phi - alpha.A) psi for a generic spinor and real potentials",
  Simplify[Expand[ComplexExpand[lhs - rhs]]] === 0];

(* ---- 2. field tensor, stress, energy and Poynting ---- *)
E3 = {e1, e2, e3}; B3 = {b1, b2, b3};
Fup = {{0, -e1, -e2, -e3}, {e1, 0, -b3, b2}, {e2, b3, 0, -b1}, {e3, -b2, b1, 0}};   (* F^{mu nu} *)
ginv = eta;                                                            (* g^{mu nu} = g_{mu nu} for this signature *)
Fdn = eta . Fup . eta;                                                 (* F_{mu nu} *)
invF = Sum[Fdn[[p, q]] Fup[[p, q]], {p, 4}, {q, 4}];
report["F_{ab} F^{ab} = -2 (E^2 - B^2)  (Greiner and Reinhardt (6.8a))", Simplify[invF + 2 (E3 . E3 - B3 . B3)] === 0];
Tup = invF/4 ginv + Fup . Fdn . ginv;                                   (* T^{mu nu}; F^{mu s} F_s^nu = (Fup.Fdn.g^{-1})^{mu nu} *)
cross = Cross[E3, B3];
Tspatial = Table[-(E3[[i]] E3[[j]] + B3[[i]] B3[[j]]) + KroneckerDelta[i, j] (E3 . E3 + B3 . B3)/2, {i, 3}, {j, 3}];
report["T^{00} = (E^2 + B^2)/2", Simplify[Tup[[1, 1]] - (E3 . E3 + B3 . B3)/2] === 0];
report["T^{0k} = (E x B)_k, the Poynting vector as momentum density", Simplify[Tup[[1, 2 ;; 4]] - cross] === {0, 0, 0} && Simplify[Tup[[2 ;; 4, 1]] - cross] === {0, 0, 0}];
report["T^{ij} = -[E_i E_j + B_i B_j - (1/2) delta_ij (E^2 + B^2)], minus the Maxwell stress", Simplify[Tup[[2 ;; 4, 2 ;; 4]] - Tspatial] === {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}];
report["T^{mu nu} is symmetric and traceless", Simplify[Tup - Transpose[Tup]] === ConstantArray[0, {4, 4}] && Simplify[Sum[eta[[p, q]] Tup[[p, q]], {p, 4}, {q, 4}]] === 0];

(* ---- 3. the electrostatic term: local form against eliminated form ---- *)
ph[x_, y_, z_] := phiF[x, y, z];
lap3[f_] := D[f, {x, 2}] + D[f, {y, 2}] + D[f, {z, 2}];
grad2 = D[ph[x, y, z], x]^2 + D[ph[x, y, z], y]^2 + D[ph[x, y, z], z]^2;
rho = -lap3[ph[x, y, z]]/(4 Pi);
divPhiGrad = D[ph[x, y, z] D[ph[x, y, z], x], x] + D[ph[x, y, z] D[ph[x, y, z], y], y] + D[ph[x, y, z] D[ph[x, y, z], z], z];
report["|grad phi|^2/(8 pi) - rho phi = -(1/2) rho phi + div(phi grad phi)/(8 pi) when laplacian(phi) = -4 pi rho",
  Simplify[(grad2/(8 Pi) - rho ph[x, y, z]) - (-rho ph[x, y, z]/2 + divPhiGrad/(8 Pi))] === 0];

(* ---- 4. nonrelativistic nuclear field on shell ---- *)
chi = uF[x, y, z] + I vF[x, y, z];
Avec2 = {A1F[x, y, z], A2F[x, y, z], A3F[x, y, z]};
coords = {x, y, z};
Dk[f_, k_] := D[f, coords[[k]]] - I aa Avec2[[k]] f;
Dchi = Table[Dk[chi, k], {k, 3}];
D2chi = Sum[Dk[Dchi[[k]], k], {k, 3}];
chiAbs2 = uF[x, y, z]^2 + vF[x, y, z]^2;
lapAbs2 = D[chiAbs2, {x, 2}] + D[chiAbs2, {y, 2}] + D[chiAbs2, {z, 2}];
expr = Re[Conjugate[chi] D2chi] + Sum[Abs[Dchi[[k]]]^2, {k, 3}] - lapAbs2/2;
report["Re(chi* D^2 chi) + |D chi|^2 = (1/2) laplacian(|chi|^2) for real A (on-shell value of the nuclear density)",
  Simplify[Expand[ComplexExpand[expr]]] === 0];

say[If[allPass, "ALL PASS", "SOME FAIL"]];
Exit[If[allPass, 0, 1]];
