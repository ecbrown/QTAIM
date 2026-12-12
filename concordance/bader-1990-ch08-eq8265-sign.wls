#!/usr/bin/env wolframscript
(* bader-1990-ch08-eq8265-sign.wls - sign of the energy denominators in Bader (1990), eqns (8.265), (8.267) and (8.268), p. 420.
   Companion to concordance/bader-1990-ch08.md, section 4.7. Wolfram Language 15, exact arithmetic.

   Setting: one electron (charge -e) in a one-dimensional harmonic well, atomic units hbar = m = e = omega = 1,
   in a uniform field `field` along x. The interaction is H' = -mu*field with mu = -e x, that is H' = +e field x.
   The dipole transition moment is D0k = -e Int x rho0k dx with rho0k = psi0 psik, as in (8.266).

   The exact field-dressed state is the ground state of the displaced well, so
   rho(x; field) = rho0(x + e field/omega^2) and the exact first-order density is rho1 = e rho0'(x)/omega^2.
   Eq. (8.265) as printed gives rho1 = 2 Sum_k D0k rho0k/(E0 - Ek); the standard result has (Ek - E0).

   Usage: wolfram -noprompt -script concordance/bader-1990-ch08-eq8265-sign.wls
   Prints PASS and exits 0 when the printed form has the wrong sign and the corrected form is exact. *)

ClearAll["Global`*"];
omega = 1; e = 1;
psi[n_, x_] := (omega/Pi)^(1/4) HermiteH[n, Sqrt[omega] x] Exp[-omega x^2/2]/Sqrt[2^n n!];
En[n_] := omega (n + 1/2);

rhoField[x_, field_] := psi[0, x + e field/omega^2]^2;
rho1Exact[x_] := Simplify[D[rhoField[x, field], field] /. field -> 0];
alphaExact = Simplify[-e Integrate[x rho1Exact[x], {x, -Infinity, Infinity}]];

rho0k[k_, x_] := psi[0, x] psi[k, x];
D0k[k_] := -e Integrate[x rho0k[k, x], {x, -Infinity, Infinity}];
kmax = 4;
rho1Printed[x_] := 2 Sum[D0k[k] rho0k[k, x]/(En[0] - En[k]), {k, 1, kmax}];
rho1Corrected[x_] := 2 Sum[D0k[k] rho0k[k, x]/(En[k] - En[0]), {k, 1, kmax}];

alphaPrinted = Simplify[-e Integrate[x rho1Printed[x], {x, -Infinity, Infinity}]];
alphaCorrected = Simplify[-e Integrate[x rho1Corrected[x], {x, -Infinity, Infinity}]];

onlyK1 = And @@ (D0k[#] === 0 & /@ Range[2, kmax]);
correctedExact = Simplify[rho1Corrected[x] - rho1Exact[x]] === 0;
printedOpposite = Simplify[rho1Printed[x] + rho1Exact[x]] === 0;

show[label_String, value_] := Print[label <> ToString[value]];
show["alpha, exact finite-field derivative: ", alphaExact];
show["alpha from (8.265) as printed, E0 - Ek: ", alphaPrinted];
show["alpha from (8.265) with Ek - E0:        ", alphaCorrected];
show["only k = 1 contributes for the oscillator: ", onlyK1];
show["rho1 with (Ek - E0) equals the exact first-order density: ", correctedExact];
show["rho1 as printed equals minus the exact first-order density: ", printedOpposite];

ok = TrueQ[alphaExact == e^2/omega^2] && TrueQ[alphaPrinted == -alphaExact] && TrueQ[alphaCorrected == alphaExact] &&
   TrueQ[onlyK1] && TrueQ[correctedExact] && TrueQ[printedOpposite];
Print[If[ok, "PASS", "FAIL"]];
Exit[If[ok, 0, 1]];
