#!/usr/bin/env wolframscript
(* TestQTAIMStateChecks.wls - the native Wolfram state checks (QTAIM.wl) against libqtaim called through QTAIMC.wl.

   qtaimStateCheckRDM and qtaimStateCheckSpectral compute the reports of qtaim_state_check_rdm and
   qtaim_state_check_spectral from the definitions in include/QTAIM.h with whole-matrix operations; the C functions
   use loops and no complex type. The test compares the two on the inputs of tests/test_state_checks.c and on random
   complex Hermitian, generic, unitary and Kramers-pair data. Counts and 0/1 verdicts must agree exactly; the other
   fields to 1e-14 relative, with an absolute floor where the quantity is roundoff of a sum: 1e-14 for the traces and
   a quarter of the library's own roundoff bound (residual_bound) for the rebuild residuals, which the two stacks
   compute in different orders (Wolfram with matrix products, C with plain loops), and for the unperturbed random
   cases D is built by a third route, a sum of outer products. The largest difference per field is printed at the end.

   Invalid input must give a Failure on both sides. The wrapper passes to C everything that C can judge (a form, a
   tolerance, a support larger than n, null weights with a positive count, and NaN or Inf entries, which the wrapper
   writes as NaN and Inf bit patterns), and then the Failure must carry the C status code -1. Array sizes that C cannot
   see are refused by the wrapper before the call.

   Exact ties (a difference equal to the tolerance, an occupation equal to the bound) test the comparison operators;
   Wolfram's own LessEqual, Greater and Equal ignore the last bits of approximate numbers, so the native functions use
   Sign[a - b] for every verdict.

   The selected-state accessor is tested on four-component WFX fixtures against the matrix this script parses from
   the same text. *)

args = If[Length[$ScriptCommandLine] >= 2, Rest[$ScriptCommandLine],
  Replace[$CommandLine, {___, "-script", _, rest___} :> {rest}]];
srcDir = args[[1]];
libPath = args[[2]];

Get[FileNameJoin[{srcDir, "wolfram", "QTAIM.wl"}]];
Get[FileNameJoin[{srcDir, "wolfram", "QTAIMC.wl"}]];

tempFiles = {};
cleanupTempFiles[] := (Scan[If[FileExistsQ[#], DeleteFile[#]] &, tempFiles]; tempFiles = {});

(* the message is built only when the check fails *)
SetAttributes[assertTrue, HoldRest];
assertTrue[cond_, msg_] := If[!TrueQ[cond],
  WriteString["stderr", "FAIL: " <> msg <> "\n"];
  cleanupTempFiles[];
  Exit[1]
];

loadInfo = qtaimCLoadLibrary[libPath];
assertTrue[AssociationQ[loadInfo] && loadInfo["status"] === "loaded", "ForeignFunctionLoad libqtaim"];

(* ------------------------------------------------------------------------------------------------------------ *)
(* Report fields, in the order of the C structs in include/QTAIM.h                                               *)
(* ------------------------------------------------------------------------------------------------------------ *)

rdmIntFields = {"n_spinors", "matches", "control_supplied", "control_rejected"};
rdmRealFields = {"max_abs_difference", "control_max_abs_difference", "wfx_hermiticity", "native_hermiticity",
  "wfx_trace_re", "wfx_trace_im", "native_trace_re", "native_trace_im"};
spectralIntFields = {"n_negative_occupations", "occupations_admissible", "within_bound", "n_negative_weights"};
spectralRealFields = {"occupation_min", "occupation_max", "negative_occupation_l1", "residual_max",
  "residual_frobenius", "residual_bound", "negative_weight_sum"};

(* sums of terms of either sign get an absolute floor of 1e-14; the rebuild residuals, which are roundoff of sums,
   one of a quarter of the C report's own bound 100 eps n max(1, max|D|) *)
absoluteFloor[f_, cc_] := Which[
  MemberQ[{"wfx_trace_re", "wfx_trace_im", "native_trace_re", "native_trace_im"}, f], 1.*^-14,
  MemberQ[{"residual_max", "residual_frobenius"}, f], cc["residual_bound"]/4,
  True, 0.];
relativeTolerance = 1.*^-14;

(* SameQ and Equal let approximate numbers differ in their last bits; x - y is exactly zero only for equal doubles *)
sameDouble[x_, y_] := Head[x] === Real && Head[y] === Real && x - y === 0.;

maxAbsDiff = <||>;
maxRelDiff = <||>;
nCompared = 0;
(* The relative difference of a residual is taken against the larger of its value and the unit roundoff scale
   n eps max(1, max|D|) = residual_bound/100: a residual of 1e-16 in one stack and 0 in the other is not a large
   relative difference but the roundoff of two routes. *)
trackField[f_, a_, b_, cc_] := Module[{d = Abs[a - b], scale},
  scale = If[MemberQ[{"residual_max", "residual_frobenius"}, f], cc["residual_bound"]/100., $MinMachineNumber];
  maxAbsDiff[f] = Max[Lookup[maxAbsDiff, f, 0.], d];
  maxRelDiff[f] = Max[Lookup[maxRelDiff, f, 0.], If[d == 0., 0., d/Max[Abs[b], scale]]]
];

(* Both reports: the same keys in the order of the C struct, equal integers, and real fields within the tolerance *)
agree[label_String, nat_, cc_, intFields_List, realFields_List] := (
  assertTrue[AssociationQ[nat] && AssociationQ[cc],
    label <> ": both sides must give a report: " <> ToString[InputForm[{nat, cc}]]];
  assertTrue[Keys[nat] === Join[intFields, realFields] && Keys[cc] === Keys[nat],
    label <> ": report keys in the order of the C struct: " <> ToString[InputForm[{Keys[nat], Keys[cc]}]]];
  Do[
    assertTrue[IntegerQ[nat[f]] && IntegerQ[cc[f]] && nat[f] === cc[f],
      label <> ": " <> f <> ", native " <> ToString[nat[f]] <> ", C " <> ToString[cc[f]]],
    {f, intFields}];
  Do[
    assertTrue[Head[nat[f]] === Real && Head[cc[f]] === Real,
      label <> ": " <> f <> " must be a real on both sides: " <> ToString[InputForm[{nat[f], cc[f]}]]];
    trackField[f, nat[f], cc[f], cc];
    assertTrue[Abs[nat[f] - cc[f]] <= absoluteFloor[f, cc] + relativeTolerance Abs[cc[f]],
      label <> ": " <> f <> ", native " <> ToString[InputForm[nat[f]]] <> ", C " <> ToString[InputForm[cc[f]]]],
    {f, realFields}];
  nCompared++;
);

rdmBoth[label_String, n_, wRe_, wIm_, form_, nRe_, nIm_, cRe_, cIm_, tol_] := Module[{nat, cc},
  nat = qtaimStateCheckRDM[n, wRe, wIm, form, nRe, nIm, cRe, cIm, tol];
  cc = qtaimCStateCheckRDM[n, wRe, wIm, form, nRe, nIm, cRe, cIm, tol];
  agree[label, nat, cc, rdmIntFields, rdmRealFields];
  cc
];

spectralBoth[label_String, n_, ns_, dRe_, dIm_, vRe_, vIm_, occ_, bound_, nW_, wts_] := Module[{nat, cc},
  nat = qtaimStateCheckSpectral[n, ns, dRe, dIm, vRe, vIm, occ, bound, nW, wts];
  cc = qtaimCStateCheckSpectral[n, ns, dRe, dIm, vRe, vIm, occ, bound, nW, wts];
  agree[label, nat, cc, spectralIntFields, spectralRealFields];
  (* the bound is 100 DBL_EPSILON n max(1, max|D|), written out here once more from the header *)
  assertTrue[Abs[cc["residual_bound"]/(100. $MachineEpsilon n Max[1., Max[Abs[dRe + I dIm]]]) - 1.] < 1.*^-13,
    label <> ": the residual bound is 100 eps n max(1, max|D|): " <> ToString[InputForm[cc]]];
  cc
];

(* ------------------------------------------------------------------------------------------------------------ *)
(* 1. The inputs of tests/test_state_checks.c, case rdm                                                          *)
(* ------------------------------------------------------------------------------------------------------------ *)

(* a 2 x 2 Hermitian matrix with an imaginary off-diagonal pair, a control that differs in one element, and the
   imaginary part of the transposed (not conjugated) matrix; flat row-major lists as in C *)
cWRe = {0.5, 0.3, 0.3, 0.5}; cWIm = {0., 0.2, -0.2, 0.};
cControlRe = {0.5, 0.3, 0.3, 0.5 + 1.*^-9}; cControlIm = {0., 0.2, -0.2, 0.};
cTransposedIm = {0., -0.2, 0.2, 0.};

r = rdmBoth["spinor form with a control", 2, cWRe, cWIm, 1, cWRe, cWIm, cControlRe, cControlIm, 1.*^-12];
assertTrue[r["matches"] == 1 && r["max_abs_difference"] == 0. && r["control_supplied"] == 1 &&
    r["control_rejected"] == 1 && Abs[r["control_max_abs_difference"] - 1.*^-9] < 1.*^-15,
  "spinor form: match, control rejected: " <> ToString[InputForm[r]]];
assertTrue[r["wfx_hermiticity"] == 0. && r["native_hermiticity"] == 0. && r["wfx_trace_re"] == 1. &&
    r["wfx_trace_im"] == 0. && r["native_trace_re"] == 1. && r["native_trace_im"] == 0., "spinor form: Hermitian, traces"];

r = rdmBoth["transposed source", 2, cWRe, cWIm, 1, cWRe, cTransposedIm, None, None, 1.*^-12];
assertTrue[r["matches"] == 0 && Abs[r["max_abs_difference"] - 0.4] < 1.*^-15 && r["control_supplied"] == 0 &&
    r["control_rejected"] == 0 && r["control_max_abs_difference"] == 0.,
  "a transposed source must fail: " <> ToString[InputForm[r]]];

(* Kramers-pair form: S(i, j), i = 2p + a and j = 2q + b (0-based), is P(p, q)/2 when a == b and zero otherwise *)
pairSpinorMatrix[pm_List] := With[{n = 2 Length[pm]},
  Table[If[Mod[i, 2] == Mod[j, 2], pm[[Quotient[i, 2] + 1, Quotient[j, 2] + 1]]/2, 0.], {i, 0, n - 1}, {j, 0, n - 1}]];
(* the same pair matrix placed in the alpha-beta blocks instead, as the C test does *)
wrongBlockMatrix[pm_List] := With[{n = 2 Length[pm]},
  Table[If[Mod[i, 2] != Mod[j, 2], pm[[Quotient[i, 2] + 1, Quotient[j, 2] + 1]]/2, 0.], {i, 0, n - 1}, {j, 0, n - 1}]];

cP = {{1.9, 0.1}, {0.1, 0.1}};
cControlP = {{1.8, 0.1}, {0.1, 0.2}};
cS = pairSpinorMatrix[cP];
zero4 = ConstantArray[0., {4, 4}];
r = rdmBoth["Kramers-pair form with a control", 4, cS, zero4, 2, cP, None, cControlP, None, 1.*^-15];
assertTrue[r["matches"] == 1 && r["max_abs_difference"] == 0. && r["control_rejected"] == 1 &&
    Abs[r["control_max_abs_difference"] - 0.05] < 1.*^-14,
  "Kramers-pair form: expansion matches, control rejected: " <> ToString[InputForm[r]]];
assertTrue[Abs[r["native_trace_re"] - 2.] < 1.*^-15 && Abs[r["wfx_trace_re"] - 2.] < 1.*^-15, "pair trace"];
r = rdmBoth["pair placed in the wrong block", 4, wrongBlockMatrix[cP], zero4, 2, cP, None, None, None, 1.*^-15];
assertTrue[r["matches"] == 0, "a pair matrix in the wrong block must fail: " <> ToString[InputForm[r]]];

(* a non-Hermitian WFX matrix: the report measures it and the comparison stays separate *)
cNonHermitianIm = {0., 0.2, 0.1, 0.};
r = rdmBoth["non-Hermitian WFX matrix", 2, cWRe, cNonHermitianIm, 1, cWRe, cNonHermitianIm, None, None, 1.*^-12];
assertTrue[r["matches"] == 1 && Abs[r["wfx_hermiticity"] - 0.3] < 1.*^-15 &&
    Abs[r["native_hermiticity"] - 0.3] < 1.*^-15, "Hermiticity of a non-Hermitian matrix: " <> ToString[InputForm[r]]];

(* Ties. The differences and the tolerances are exact binary fractions, so the comparisons carry no rounding:
   matches is max_abs_difference <= tolerance, and control_rejected is a control difference above the tolerance. *)
tieIdentity = {1., 0., 0., 1.}; tieMoved = {1., 0.25, 0., 1.}; tieZeros = {0., 0., 0., 0.};
Do[
  r = rdmBoth["tie, tolerance " <> ToString[InputForm[tie[[1]]]], 2, tieIdentity, tieZeros, 1, tieMoved, tieZeros,
    tieMoved, tieZeros, tie[[1]]];
  assertTrue[r["max_abs_difference"] == 0.25 && r["control_max_abs_difference"] == 0.25 &&
      r["matches"] == tie[[2]] && r["control_rejected"] == tie[[3]],
    "tie against a tolerance of " <> ToString[InputForm[tie[[1]]]] <> ": " <> ToString[InputForm[r]]],
  {tie, {{0.25, 1, 0}, {0.25 (1. - $MachineEpsilon/2), 0, 1}, {0.25 (1. + $MachineEpsilon), 1, 0}}}];

(* ------------------------------------------------------------------------------------------------------------ *)
(* 2. Invalid input on both sides. The wrapper passes everything that C can judge to C: the failure must carry   *)
(*    the C status code -1 (QTAIM_ERR_ARG). Indeterminate and Infinity entries reach C as NaN and Inf.            *)
(* ------------------------------------------------------------------------------------------------------------ *)

invalidRDM = {
  {"NaN in the WFX matrix", {2, {0.5, Indeterminate, 0.3, 0.5}, cWIm, 1, cWRe, cWIm, None, None, 1.*^-12}},
  {"Inf in the WFX matrix", {2, cWRe, {0., Infinity, -0.2, 0.}, 1, cWRe, cWIm, None, None, 1.*^-12}},
  {"-Inf in the source", {2, cWRe, cWIm, 1, {0.5, 0.3, 0.3, -Infinity}, None, None, None, 1.*^-12}},
  {"NaN in the control", {2, cWRe, cWIm, 1, cWRe, cWIm, {0.5, 0.3, Indeterminate, 0.5}, cWIm, 1.*^-12}},
  {"odd dimension in the Kramers-pair form", {3, ConstantArray[0., {3, 3}], ConstantArray[0., {3, 3}], 2, {{1.}},
    None, None, None, 1.*^-12}},
  {"imaginary part in the Kramers-pair form", {4, cS, zero4, 2, cP, cP, None, None, 1.*^-12}},
  {"control imaginary part in the Kramers-pair form", {4, cS, zero4, 2, cP, None, cControlP, cControlP, 1.*^-12}},
  {"unknown form 3", {2, cWRe, cWIm, 3, cWRe, cWIm, None, None, 1.*^-12}},
  {"unknown form 0", {2, cWRe, cWIm, 0, cWRe, cWIm, None, None, 1.*^-12}},
  {"zero tolerance", {2, cWRe, cWIm, 1, cWRe, cWIm, None, None, 0.}},
  {"negative tolerance", {2, cWRe, cWIm, 1, cWRe, cWIm, None, None, -1.*^-12}},
  {"control imaginary part without its real part", {2, cWRe, cWIm, 1, cWRe, cWIm, None, cControlIm, 1.*^-12}}
};
Do[
  nat = qtaimStateCheckRDM @@ case[[2]];
  cc = qtaimCStateCheckRDM @@ case[[2]];
  assertTrue[FailureQ[nat], "native, " <> case[[1]] <> ": must be a Failure, got " <> ToString[InputForm[nat]]];
  assertTrue[FailureQ[cc] && cc[[1]] === "CStateCheckRDMError" && cc[[2]]["Code"] === -1,
    "C, " <> case[[1]] <> ": must be refused by C with code -1, got " <> ToString[InputForm[cc]]],
  {case, invalidRDM}];

(* sizes that C cannot see: the wrapper refuses them before the call (a failure of the wrapper, not of C) *)
badShapeRDM = {
  {"an array one element short", {2, {0.5, 0.3, 0.3}, cWIm, 1, cWRe, cWIm, None, None, 1.*^-12}},
  {"a 3 x 2 matrix", {2, {{0.5, 0.3}, {0.3, 0.5}, {0., 0.}}, cWIm, 1, cWRe, cWIm, None, None, 1.*^-12}},
  {"a pair matrix of the wrong size", {4, cS, zero4, 2, Flatten[cP][[;; 3]], None, None, None, 1.*^-12}},
  {"a complex entry in a real array", {2, {0.5, 0.3, 0.3, 0.5 + 0.1 I}, cWIm, 1, cWRe, cWIm, None, None, 1.*^-12}},
  {"a symbolic entry", {2, {0.5, symbolicEntry, 0.3, 0.5}, cWIm, 1, cWRe, cWIm, None, None, 1.*^-12}},
  {"a missing source matrix", {2, cWRe, cWIm, 1, None, None, None, None, 1.*^-12}},
  {"no dimension", {0, cWRe, cWIm, 1, cWRe, cWIm, None, None, 1.*^-12}},
  {"a symbolic tolerance", {2, cWRe, cWIm, 1, cWRe, cWIm, None, None, symbolicTolerance}}
};
Do[
  nat = qtaimStateCheckRDM @@ case[[2]];
  cc = qtaimCStateCheckRDM @@ case[[2]];
  assertTrue[FailureQ[nat] && nat[[1]] === "InvalidStateCheckInput", "native, " <> case[[1]] <> ": " <> ToString[InputForm[nat]]];
  assertTrue[FailureQ[cc] && cc[[1]] === "InvalidCStateCheckInput", "wrapper, " <> case[[1]] <> ": " <> ToString[InputForm[cc]]],
  {case, badShapeRDM}];
assertTrue[FailureQ[qtaimStateCheckRDM[46341, cWRe, cWIm, 1, cWRe, cWIm, None, None, 1.*^-12]],
  "native: more than 46340 spinors"];

(* ------------------------------------------------------------------------------------------------------------ *)
(* 3. Random spinor 1-RDM checks                                                                                  *)
(* ------------------------------------------------------------------------------------------------------------ *)

SeedRandom[20261211];
gauss[r_, c_] := RandomVariate[NormalDistribution[], {r, c}];
complexMatrix[r_, c_] := gauss[r, c] + I gauss[r, c];
(* (A + A^H)/2 is Hermitian to the last bit; its off-diagonal imaginary parts are nonzero *)
hermitianMatrix[n_] := Module[{a = complexMatrix[n, n]}, (a + ConjugateTranspose[a])/2];
unitaryMatrix[n_] := ConjugateTranspose[First[QRDecomposition[complexMatrix[n, n]]]];
(* one element of a complex or real matrix moved by size, in a random direction in the complex plane *)
perturbed[m_, size_] := Module[{p = RandomInteger[{1, Length[m]}, 2], u = Exp[I RandomReal[{0, 2 Pi}]]},
  ReplacePart[m, p -> m[[Sequence @@ p]] + size u]];
perturbedReal[m_, size_] := Module[{p = RandomInteger[{1, Length[m]}, 2]},
  ReplacePart[m, p -> m[[Sequence @@ p]] + size]];
parts[m_] := {N[Re[m]], N[Im[m]]};
rebuild[v_, occ_] := Total[Table[occ[[k]] Outer[Times, v[[All, k]], Conjugate[v[[All, k]]]], {k, Length[occ]}]];

tol = 1.*^-12;
Do[
  Do[
    Module[{w, wRe, wIm, fl, big, tiny, big2, t, nRe, nIm, cRe, cIm, gw, gn, gc, m, pm, pmBig, s, zeros, label, r, sT},
      label = "n = " <> ToString[n] <> ", sample " <> ToString[sample];
      fl = If[OddQ[sample], Flatten, Identity];     (* both array forms: flat row-major and rank-2 *)
      w = hermitianMatrix[n];
      {wRe, wIm} = parts[w];
      (* the four combinations of (matches, control rejected): the source and the control each move or not *)
      big = perturbed[w, 1.*^-6]; big2 = perturbed[w, 1.*^-6]; tiny = perturbed[w, 1.*^-14];
      Do[
        {nRe, nIm} = parts[combo[[1]]]; {cRe, cIm} = parts[combo[[2]]];
        r = rdmBoth[label <> ", " <> combo[[3]], n, fl[wRe], fl[wIm], 1, fl[nRe], fl[nIm], fl[cRe], fl[cIm], tol];
        assertTrue[{r["matches"], r["control_rejected"]} === combo[[4]] && r["control_supplied"] == 1,
          label <> ", " <> combo[[3]] <> ": expected verdicts " <> ToString[combo[[4]]] <> ", got " <> ToString[InputForm[r]]],
        {combo, {{w, big, "source equal, control moved", {1, 1}}, {w, tiny, "source equal, control within tolerance", {1, 0}},
          {big, big2, "source moved, control moved", {0, 1}}, {big, tiny, "source moved, control within tolerance", {0, 0}}}}];
      (* the unperturbed Hermitian matrix is exactly Hermitian, with real trace *)
      r = rdmBoth[label <> ", unperturbed", n, fl[wRe], fl[wIm], 1, fl[wRe], fl[wIm], None, None, tol];
      assertTrue[r["matches"] == 1 && r["max_abs_difference"] == 0. && r["wfx_hermiticity"] == 0. &&
          r["native_hermiticity"] == 0. && r["wfx_trace_im"] == 0. && r["control_supplied"] == 0,
        label <> ": unperturbed: " <> ToString[InputForm[r]]];
      (* a source that is the transpose of W, not its conjugate transpose: it differs by 2 |Im W| *)
      t = Transpose[w];
      {nRe, nIm} = parts[t];
      r = rdmBoth[label <> ", transposed source", n, fl[wRe], fl[wIm], 1, fl[nRe], fl[nIm], None, None, tol];
      assertTrue[r["matches"] == 0 && Abs[r["max_abs_difference"] - 2 Max[Abs[wIm]]] < 1.*^-13,
        label <> ": a transposed source must fail by 2 max|Im W|: " <> ToString[InputForm[r]]];
      (* a real source (a null native_im): it differs from W by its imaginary part *)
      r = rdmBoth[label <> ", real source", n, fl[wRe], fl[wIm], 1, fl[wRe], None, None, None, tol];
      assertTrue[r["matches"] == 0 && Abs[r["max_abs_difference"] - Max[Abs[wIm]]] < 1.*^-13,
        label <> ": a real source differs by max|Im W|: " <> ToString[InputForm[r]]];
      (* a real control in the spinor form (control_re set, control_im null): it differs from W by its imaginary part *)
      r = rdmBoth[label <> ", real control", n, fl[wRe], fl[wIm], 1, fl[wRe], fl[wIm], fl[wRe], None, tol];
      assertTrue[r["matches"] == 1 && r["control_supplied"] == 1 && r["control_rejected"] == 1 &&
          Abs[r["control_max_abs_difference"] - Max[Abs[wIm]]] < 1.*^-13,
        label <> ": a real control differs by max|Im W|: " <> ToString[InputForm[r]]];
      (* generic matrices, none of them Hermitian: every numeric field is nonzero *)
      gw = complexMatrix[n, n]; gn = complexMatrix[n, n]; gc = complexMatrix[n, n];
      Do[
        r = rdmBoth[label <> ", generic, tolerance " <> ToString[gtol], n, fl[Re[gw]], fl[Im[gw]], 1, fl[Re[gn]],
          fl[Im[gn]], fl[Re[gc]], fl[Im[gc]], gtol];
        assertTrue[r["wfx_hermiticity"] > 0.01 && r["native_hermiticity"] > 0.01 && r["max_abs_difference"] > 0.01 &&
            r["control_max_abs_difference"] > 0.01 && r["wfx_trace_im"] != 0. && r["native_trace_im"] != 0. &&
            r["wfx_trace_re"] != 0. && r["native_trace_re"] != 0. &&
            r["matches"] == Boole[r["max_abs_difference"] <= gtol] &&
            r["control_rejected"] == Boole[r["control_max_abs_difference"] > gtol],
          label <> ": generic matrices: " <> ToString[InputForm[r]]],
        {gtol, {1.*^-12, 100.}}];
      assertTrue[r["matches"] == 1 && r["control_rejected"] == 0, label <> ": generic matrices, tolerance 100"];
      (* Kramers pairs: P real and not symmetric, so that P(p, q) against P(q, p) shows *)
      If[EvenQ[n],
        m = n/2;
        pm = gauss[m, m];
        pmBig = perturbedReal[pm, 1.*^-6];
        s = pairSpinorMatrix[pm];
        zeros = ConstantArray[0., {n, n}];
        r = rdmBoth[label <> ", pairs, control moved", n, fl[s], fl[zeros], 2, fl[pm], None, fl[pmBig], None, tol];
        assertTrue[r["matches"] == 1 && r["max_abs_difference"] == 0. && r["control_rejected"] == 1 &&
            Abs[r["control_max_abs_difference"] - 1.*^-6/2] < 1.*^-10 && Abs[r["native_trace_re"] - Tr[pm]] < 1.*^-13 &&
            Abs[r["native_hermiticity"] - Max[Abs[pm - Transpose[pm]]]/2] < 1.*^-13 &&
            Abs[r["wfx_hermiticity"] - Max[Abs[pm - Transpose[pm]]]/2] < 1.*^-13,
          label <> ": pair expansion: " <> ToString[InputForm[r]]];
        r = rdmBoth[label <> ", pairs, control within tolerance", n, fl[s], fl[zeros], 2, fl[pm], None,
          fl[perturbedReal[pm, 1.*^-14]], None, tol];
        assertTrue[r["matches"] == 1 && r["control_rejected"] == 0, label <> ": pair control within tolerance"];
        sT = pairSpinorMatrix[Transpose[pm]];
        r = rdmBoth[label <> ", pairs, P transposed", n, fl[sT], fl[zeros], 2, fl[pm], None, None, None, tol];
        assertTrue[r["matches"] == Boole[Max[Abs[pm - Transpose[pm]]] <= tol],
          label <> ": an index-order slip in P must fail unless P is symmetric: " <> ToString[InputForm[r]]];
        r = rdmBoth[label <> ", pairs, wrong block", n, fl[wrongBlockMatrix[pm]], fl[zeros], 2, fl[pm], None, None,
          None, tol];
        assertTrue[r["matches"] == 0, label <> ": the pair in the wrong block must fail"];
        (* a generic complex WFX matrix against pairs, every field nonzero *)
        r = rdmBoth[label <> ", pairs, generic", n, fl[Re[gw]], fl[Im[gw]], 2, fl[pm], None, fl[gauss[m, m]], None, 0.5];
        assertTrue[r["wfx_hermiticity"] > 0.01 && Abs[r["native_hermiticity"] - Max[Abs[pm - Transpose[pm]]]/2] < 1.*^-13 &&
            r["max_abs_difference"] > 0.1 && r["control_max_abs_difference"] > 0.1 && r["wfx_trace_im"] != 0.,
          label <> ": generic WFX matrix against pairs: " <> ToString[InputForm[r]]]
      ]
    ],
    {sample, 1, 3}],
  {n, 2, 12}];

(* ------------------------------------------------------------------------------------------------------------ *)
(* 4. The inputs of tests/test_state_checks.c, case spectral                                                     *)
(* ------------------------------------------------------------------------------------------------------------ *)

(* D = 1.5 v1 v1^H + 0.5 v2 v2^H with v1 = (1, i)/sqrt 2 and v2 = (1, -i)/sqrt 2, so D = [[1, -i/2], [i/2, 1]] *)
h = Sqrt[0.5];
cVRe = {h, h, 0., 0.}; cVIm = {0., 0., h, -h};
cDRe = {1., 0., 0., 1.}; cDIm = {0., -0.5, 0.5, 0.};
cOcc = {1.5, 0.5};
cWeights = {0.7, -0.2, 0.5, -0.05};

r = spectralBoth["spectral check", 2, 2, cDRe, cDIm, cVRe, cVIm, cOcc, 1.*^-12, 4, cWeights];
assertTrue[r["within_bound"] == 1 && r["residual_max"] <= 1.*^-15 && r["residual_frobenius"] <= 1.*^-15,
  "rebuild residual: " <> ToString[InputForm[r]]];
assertTrue[Abs[r["residual_bound"] - 100. $MachineEpsilon 2.] <= 1.*^-28, "bound " <> ToString[InputForm[r["residual_bound"]]]];
assertTrue[r["occupations_admissible"] == 1 && r["n_negative_occupations"] == 0 && r["occupation_min"] == 0.5 &&
    r["occupation_max"] == 1.5 && r["negative_occupation_l1"] == 0., "occupations: " <> ToString[InputForm[r]]];
assertTrue[r["n_negative_weights"] == 2 && Abs[r["negative_weight_sum"] + 0.25] < 1.*^-15,
  "negative weights: " <> ToString[InputForm[r]]];

(* a source matrix that the eigensystem does not rebuild *)
r = spectralBoth["perturbed source", 2, 2, {1., 1.*^-10, 1.*^-10, 1.}, cDIm, cVRe, cVIm, cOcc, 1.*^-12, 0, None];
assertTrue[r["within_bound"] == 0 && r["residual_max"] > 5.*^-11, "a perturbed source must fail: " <> ToString[InputForm[r]]];

(* a negative occupation beyond roundoff *)
r = spectralBoth["negative occupation", 2, 2, cDRe, cDIm, cVRe, cVIm, {2.1, -0.1}, 1.*^-12, 0, None];
assertTrue[r["occupations_admissible"] == 0 && r["n_negative_occupations"] == 1 && r["occupation_min"] == -0.1 &&
    r["negative_occupation_l1"] == 0.1, "negative occupation: " <> ToString[InputForm[r]]];

(* Ties of the occupation checks: with V = 1 the source is diag(occupations) and the rebuild is exact. One negative
   occupation of -0.5 sits on the bound 0.5 from both sides (the minimum and the sum); two of -0.25 sit on it with the
   sum alone. Zero occupations and zero weights are not negative. *)
eye2Re = {1., 0., 0., 1.}; zero2 = {0., 0., 0., 0.};
Do[
  r = spectralBoth["tie, occupations " <> ToString[InputForm[tie[[1]]]] <> ", bound " <> ToString[InputForm[tie[[2]]]], 2, 2,
    {tie[[1, 1]], 0., 0., tie[[1, 2]]}, zero2, eye2Re, zero2, tie[[1]], tie[[2]], 0, None];
  assertTrue[r["within_bound"] == 1 && r["occupations_admissible"] == tie[[3]],
    "tie of the occupations " <> ToString[InputForm[tie[[1]]]] <> ": " <> ToString[InputForm[r]]],
  {tie, {{{1., -0.5}, 0.5, 1}, {{1., -0.5}, 0.5 (1. - $MachineEpsilon/2), 0}, {{1., -0.5}, 0.5 (1. + $MachineEpsilon), 1}}}];
r = spectralBoth["tie, two occupations of -0.25", 2, 2, {-0.25, 0., 0., -0.25}, zero2, eye2Re, zero2, {-0.25, -0.25}, 0.5, 0, None];
assertTrue[r["occupations_admissible"] == 1 && r["n_negative_occupations"] == 2 && r["negative_occupation_l1"] == 0.5,
  "tie of the sum of two negative occupations: " <> ToString[InputForm[r]]];
r = spectralBoth["below the tie, two occupations of -0.25", 2, 2, {-0.25, 0., 0., -0.25}, zero2, eye2Re, zero2, {-0.25, -0.25},
  0.5 (1. - $MachineEpsilon/2), 0, None];
assertTrue[r["occupations_admissible"] == 0 && r["occupation_min"] == -0.25,
  "just below the tie, the sum of two negative occupations exceeds the bound: " <> ToString[InputForm[r]]];
r = spectralBoth["zero occupations and weights", 2, 2, {1., 0., 0., 0.}, zero2, eye2Re, zero2, {1., 0.}, 1.*^-12, 3, {0., -0.5, 0.}];
assertTrue[r["n_negative_occupations"] == 0 && r["occupations_admissible"] == 1 && r["n_negative_weights"] == 1 &&
    r["negative_weight_sum"] == -0.5, "zero is not negative: " <> ToString[InputForm[r]]];

invalidSpectral = {
  {"support larger than the dimension", {2, 3, cDRe, cDIm, ConstantArray[0., 6], ConstantArray[0., 6], {1., 1., 1.},
    1.*^-12, 0, None}},
  {"zero occupation bound", {2, 2, cDRe, cDIm, cVRe, cVIm, cOcc, 0., 0, None}},
  {"negative occupation bound", {2, 2, cDRe, cDIm, cVRe, cVIm, cOcc, -1.*^-12, 0, None}},
  {"weights missing", {2, 2, cDRe, cDIm, cVRe, cVIm, cOcc, 1.*^-12, 2, None}},
  {"negative number of weights", {2, 2, cDRe, cDIm, cVRe, cVIm, cOcc, 1.*^-12, -1, None}},
  {"NaN in D", {2, 2, {1., Indeterminate, 0., 1.}, cDIm, cVRe, cVIm, cOcc, 1.*^-12, 0, None}},
  {"Inf in V", {2, 2, cDRe, cDIm, cVRe, {0., 0., Infinity, -h}, cOcc, 1.*^-12, 0, None}},
  {"NaN in the occupations", {2, 2, cDRe, cDIm, cVRe, cVIm, {1.5, Indeterminate}, 1.*^-12, 0, None}},
  {"NaN in the weights", {2, 2, cDRe, cDIm, cVRe, cVIm, cOcc, 1.*^-12, 2, {0.5, Indeterminate}}}
};
Do[
  nat = qtaimStateCheckSpectral @@ case[[2]];
  cc = qtaimCStateCheckSpectral @@ case[[2]];
  assertTrue[FailureQ[nat], "native, " <> case[[1]] <> ": must be a Failure, got " <> ToString[InputForm[nat]]];
  assertTrue[FailureQ[cc] && cc[[1]] === "CStateCheckSpectralError" && cc[[2]]["Code"] === -1,
    "C, " <> case[[1]] <> ": must be refused by C with code -1, got " <> ToString[InputForm[cc]]],
  {case, invalidSpectral}];

badShapeSpectral = {
  {"V one element short", {2, 2, cDRe, cDIm, {h, h, 0.}, cVIm, cOcc, 1.*^-12, 0, None}},
  {"occupations of the wrong length", {2, 2, cDRe, cDIm, cVRe, cVIm, {1.5, 0.5, 0.1}, 1.*^-12, 0, None}},
  {"weights of the wrong length", {2, 2, cDRe, cDIm, cVRe, cVIm, cOcc, 1.*^-12, 3, {0.5, 0.2}}},
  {"a symbolic entry", {2, 2, cDRe, {0., symbolicEntry, 0.5, 0.}, cVRe, cVIm, cOcc, 1.*^-12, 0, None}},
  {"no support", {2, 0, cDRe, cDIm, cVRe, cVIm, cOcc, 1.*^-12, 0, None}}
};
Do[
  nat = qtaimStateCheckSpectral @@ case[[2]];
  cc = qtaimCStateCheckSpectral @@ case[[2]];
  assertTrue[FailureQ[nat] && nat[[1]] === "InvalidStateCheckInput", "native, " <> case[[1]] <> ": " <> ToString[InputForm[nat]]];
  assertTrue[FailureQ[cc] && cc[[1]] === "InvalidCStateCheckInput", "wrapper, " <> case[[1]] <> ": " <> ToString[InputForm[cc]]],
  {case, badShapeSpectral}];

(* ------------------------------------------------------------------------------------------------------------ *)
(* 5. Random unitary V with occupations, including n_support < n                                                  *)
(* ------------------------------------------------------------------------------------------------------------ *)

Do[
  Module[{u, supports},
    u = unitaryMatrix[n];
    assertTrue[Max[Abs[ConjugateTranspose[u] . u - IdentityMatrix[n]]] < 1.*^-13, "the random matrix is unitary, n = " <> ToString[n]];
    supports = DeleteDuplicates[{n, Max[1, n - 1], 1, RandomInteger[{1, n}]}];
    Do[
      Module[{v, occ, d, nW, wts, wArg, label, flat, fl, dRe, dIm, vRe, vIm, r, bigD, occNeg, dNeg},
        label = "n = " <> ToString[n] <> ", n_support = " <> ToString[ns];
        flat = OddQ[n + ns];
        fl = If[flat, Flatten, Identity];
        v = u[[All, 1 ;; ns]];
        occ = RandomReal[{0.05, 2.}, ns];
        (* D as a sum of outer products occ_k v_k v_k^H, a different route from the product V diag(occ) V^H that
           both checks form, so that the unperturbed residuals are the roundoff of two routes *)
        d = rebuild[v, occ];
        nW = RandomInteger[{0, 6}];
        wts = RandomReal[{-1, 1}, nW];
        wArg = If[nW == 0, If[OddQ[n], None, {}], wts];     (* no weights: a null pointer, or an empty list *)
        {vRe, vIm} = parts[v];
        {dRe, dIm} = parts[d];
        (* rebuilt exactly: within the bound, admissible *)
        r = spectralBoth[label <> ", unperturbed", n, ns, fl[dRe], fl[dIm], fl[vRe], fl[vIm], occ, 1.*^-12, nW, wArg];
        assertTrue[r["within_bound"] == 1 && r["occupations_admissible"] == 1 && r["n_negative_occupations"] == 0 &&
            r["n_negative_weights"] == Count[wts, _?Negative] && sameDouble[r["occupation_min"], Min[occ]] &&
            sameDouble[r["occupation_max"], Max[occ]] &&
            Abs[r["negative_weight_sum"] - Total[Select[wts, # < 0 &]]] < 1.*^-14,
          label <> ": unperturbed: " <> ToString[InputForm[r]]];
        (* one element of D moved by 1e-6: admissible but not within the bound *)
        bigD = perturbed[d, 1.*^-6];
        r = spectralBoth[label <> ", perturbed D", n, ns, fl[Re[bigD]], fl[Im[bigD]], fl[vRe], fl[vIm], occ, 1.*^-12, nW, wArg];
        assertTrue[r["within_bound"] == 0 && r["occupations_admissible"] == 1 && Abs[r["residual_max"] - 1.*^-6] < 1.*^-9 &&
            r["residual_frobenius"] >= r["residual_max"] - 1.*^-15,
          label <> ": a perturbed source must fail: " <> ToString[InputForm[r]]];
        (* the conjugation slip V occ V^T, and the transposed source: not rebuilt *)
        dNeg = v . DiagonalMatrix[occ] . Transpose[v];
        r = spectralBoth[label <> ", unconjugated V^T", n, ns, fl[Re[dNeg]], fl[Im[dNeg]], fl[vRe], fl[vIm], occ, 1.*^-12, nW, wArg];
        assertTrue[Max[Abs[dNeg - d]] > 1.*^-4 && r["within_bound"] == 0 && r["residual_max"] > 1.*^-4,
          label <> ": V occ V^T must not rebuild V occ V^H: " <> ToString[InputForm[r]]];
        r = spectralBoth[label <> ", transposed D", n, ns, fl[Re[Transpose[d]]], fl[Im[Transpose[d]]], fl[vRe], fl[vIm], occ,
          1.*^-12, nW, wArg];
        assertTrue[Max[Abs[Transpose[d] - d]] > 1.*^-4 && r["within_bound"] == 0 &&
            Abs[r["residual_max"] - Max[Abs[Transpose[d] - d]]] < 1.*^-13,
          label <> ": D^T must not be rebuilt: " <> ToString[InputForm[r]]];
        (* a negative occupation beyond the bound, with D rebuilt from it: within the bound, not admissible *)
        occNeg = ReplacePart[occ, RandomInteger[{1, ns}] -> -1.*^-9];
        dNeg = rebuild[v, occNeg];
        r = spectralBoth[label <> ", negative occupation", n, ns, fl[Re[dNeg]], fl[Im[dNeg]], fl[vRe], fl[vIm], occNeg,
          1.*^-12, nW, wArg];
        assertTrue[r["within_bound"] == 1 && r["occupations_admissible"] == 0 && r["n_negative_occupations"] == 1 &&
            sameDouble[r["occupation_min"], -1.*^-9] && sameDouble[r["negative_occupation_l1"], 1.*^-9],
          label <> ": a negative occupation: " <> ToString[InputForm[r]]];
        (* the same occupations with a bound of 1e-3: admissible, though one occupation is negative *)
        r = spectralBoth[label <> ", negative occupation, wide bound", n, ns, fl[Re[dNeg]], fl[Im[dNeg]], fl[vRe], fl[vIm],
          occNeg, 1.*^-3, nW, wArg];
        assertTrue[r["occupations_admissible"] == 1 && r["n_negative_occupations"] == 1, label <> ": wide bound"];
        (* negative occupations of -4e-13 against a bound of 1e-12: the minimum passes, the sum of two passes
           (8e-13), the sum of three does not (1.2e-12) *)
        Do[
          If[ns >= k,
            occNeg = occ; occNeg[[1 ;; k]] = -4.*^-13;
            dNeg = rebuild[v, occNeg];
            r = spectralBoth[label <> ", " <> ToString[k] <> " small negative occupations", n, ns, fl[Re[dNeg]], fl[Im[dNeg]],
              fl[vRe], fl[vIm], occNeg, 1.*^-12, nW, wArg];
            assertTrue[r["n_negative_occupations"] == k && sameDouble[r["occupation_min"], -4.*^-13] &&
                r["occupations_admissible"] == Boole[k <= 2] && Abs[r["negative_occupation_l1"] - k 4.*^-13] < 1.*^-23,
              label <> ": " <> ToString[k] <> " small negative occupations: " <> ToString[InputForm[r]]]],
          {k, {1, 2, 3}}];
        (* a source unrelated to V, not Hermitian: every numeric field is nonzero *)
        bigD = complexMatrix[n, n];
        r = spectralBoth[label <> ", generic D", n, ns, fl[Re[bigD]], fl[Im[bigD]], fl[vRe], fl[vIm], occ, 1.*^-12, nW, wArg];
        assertTrue[r["within_bound"] == 0 && r["residual_max"] > 0.1 && r["residual_frobenius"] >= r["residual_max"] - 1.*^-15,
          label <> ": generic D: " <> ToString[InputForm[r]]]
      ],
      {ns, supports}]
  ],
  {n, 2, 12}];

(* ------------------------------------------------------------------------------------------------------------ *)
(* 6. The selected-state accessor against the matrix this script parses from the same WFX text                    *)
(* ------------------------------------------------------------------------------------------------------------ *)

(* the fixture of tests/test_state_checks.c: two spinors, a complex Hermitian block *)
complexDFixture =
  "<Number of Nuclei>\n1\n</Number of Nuclei>\n" <>
  "<Number of Primitives>\n2\n</Number of Primitives>\n" <>
  "<Number of Electrons>\n1\n</Number of Electrons>\n" <>
  "<Nuclear Charges>\n1.0\n</Nuclear Charges>\n" <>
  "<Nuclear Cartesian Coordinates>\n0 0 0\n</Nuclear Cartesian Coordinates>\n" <>
  "<Primitive Centers>\n1 1\n</Primitive Centers>\n" <>
  "<Primitive Types>\n1 2\n</Primitive Types>\n" <>
  "<Primitive Exponents>\n1.0 1.0\n</Primitive Exponents>\n" <>
  "<Relativistic 4c and X2C Spinor Blocks>\n" <>
  "<Relativistic Hamiltonian>\n4C-DC 137.0\n</Relativistic Hamiltonian>\n" <>
  "<Small Component Primitive Count>\n1\n</Small Component Primitive Count>\n" <>
  "</Relativistic 4c and X2C Spinor Blocks>\n" <>
  "<Small Component Primitive Centers>\n1\n</Small Component Primitive Centers>\n" <>
  "<Small Component Primitive Types>\n1\n</Small Component Primitive Types>\n" <>
  "<Small Component Primitive Exponents>\n1.0\n</Small Component Primitive Exponents>\n" <>
  "<Kramers Spinor Count>\n2\n</Kramers Spinor Count>\n" <>
  "<Quaternion Kramers Spinor Basis>\n" <>
  "<Spinor Number>\n1\n</Spinor Number>\n" <>
  "<Large Spinor AlphaRe AlphaIm BetaRe BetaIm>\n1 0 0 0 0 0 0 0\n</Large Spinor AlphaRe AlphaIm BetaRe BetaIm>\n" <>
  "<Small Spinor AlphaRe AlphaIm BetaRe BetaIm>\n0 0 0 0\n</Small Spinor AlphaRe AlphaIm BetaRe BetaIm>\n" <>
  "<Spinor Number>\n2\n</Spinor Number>\n" <>
  "<Large Spinor AlphaRe AlphaIm BetaRe BetaIm>\n0 0 0 0 0 1 0 0\n</Large Spinor AlphaRe AlphaIm BetaRe BetaIm>\n" <>
  "<Small Spinor AlphaRe AlphaIm BetaRe BetaIm>\n0 0 0 0\n</Small Spinor AlphaRe AlphaIm BetaRe BetaIm>\n" <>
  "</Quaternion Kramers Spinor Basis>\n" <>
  "<Kramers State Specific Spinor 1-RDMs>\n" <>
  "<KRDM Block>\n1 STATE_TEST 2\n" <>
  "<Real Part>\n0.5 0.3 0.3 0.5\n</Real Part>\n" <>
  "<Imag Part>\n0 0.2 -0.2 0\n</Imag Part>\n" <>
  "</KRDM Block>\n</Kramers State Specific Spinor 1-RDMs>\n";

(* the same text for n spinors: each spinor block has one large primitive (8 numbers) and one small (4 numbers) *)
fixtureText[n_Integer, electrons_Integer, reTokens_List, imTokens_List] := StringJoin[
  "<Number of Nuclei>\n1\n</Number of Nuclei>\n",
  "<Number of Primitives>\n2\n</Number of Primitives>\n",
  "<Number of Electrons>\n" <> ToString[electrons] <> "\n</Number of Electrons>\n",
  "<Nuclear Charges>\n1.0\n</Nuclear Charges>\n",
  "<Nuclear Cartesian Coordinates>\n0 0 0\n</Nuclear Cartesian Coordinates>\n",
  "<Primitive Centers>\n1 1\n</Primitive Centers>\n",
  "<Primitive Types>\n1 2\n</Primitive Types>\n",
  "<Primitive Exponents>\n1.0 1.0\n</Primitive Exponents>\n",
  "<Relativistic 4c and X2C Spinor Blocks>\n",
  "<Relativistic Hamiltonian>\n4C-DC 137.0\n</Relativistic Hamiltonian>\n",
  "<Small Component Primitive Count>\n1\n</Small Component Primitive Count>\n",
  "</Relativistic 4c and X2C Spinor Blocks>\n",
  "<Small Component Primitive Centers>\n1\n</Small Component Primitive Centers>\n",
  "<Small Component Primitive Types>\n1\n</Small Component Primitive Types>\n",
  "<Small Component Primitive Exponents>\n1.0\n</Small Component Primitive Exponents>\n",
  "<Kramers Spinor Count>\n" <> ToString[n] <> "\n</Kramers Spinor Count>\n",
  "<Quaternion Kramers Spinor Basis>\n",
  Table[
    "<Spinor Number>\n" <> ToString[k] <> "\n</Spinor Number>\n" <>
    "<Large Spinor AlphaRe AlphaIm BetaRe BetaIm>\n" <> If[k == 2, "0 0 0 0 0 1 0 0", "1 0 0 0 0 0 0 0"] <>
    "\n</Large Spinor AlphaRe AlphaIm BetaRe BetaIm>\n" <>
    "<Small Spinor AlphaRe AlphaIm BetaRe BetaIm>\n0 0 0 0\n</Small Spinor AlphaRe AlphaIm BetaRe BetaIm>\n",
    {k, n}],
  "</Quaternion Kramers Spinor Basis>\n",
  "<Kramers State Specific Spinor 1-RDMs>\n",
  "<KRDM Block>\n1 STATE_TEST " <> ToString[n] <> "\n",
  "<Real Part>\n" <> StringRiffle[reTokens, " "] <> "\n</Real Part>\n",
  "<Imag Part>\n" <> StringRiffle[imTokens, " "] <> "\n</Imag Part>\n",
  "</KRDM Block>\n</Kramers State Specific Spinor 1-RDMs>\n"
];
assertTrue[fixtureText[2, 1, {"0.5", "0.3", "0.3", "0.5"}, {"0", "0.2", "-0.2", "0"}] === complexDFixture,
  "the fixture builder reproduces the fixture of the C test"];

(* the numbers of the Real Part or Imag Part of the selected block, parsed here and not by libqtaim *)
parseReals[s_String] := N[ToExpression[StringReplace[#, {"e" -> "*^", "E" -> "*^", "d" -> "*^", "D" -> "*^"}]]] & /@
  StringSplit[s];
parseKRDM[text_String, state_Integer, kind_String] := Module[{blocks, picked, header, n, part},
  blocks = StringCases[text, "<KRDM Block>" ~~ Shortest[body___] ~~ "</KRDM Block>" :> body];
  picked = Select[blocks,
    With[{hd = StringSplit[First[StringSplit[StringTrim[#], "\n"]]]}, Length[hd] == 3 && hd[[1]] == ToString[state] && hd[[2]] == kind] &];
  If[Length[picked] =!= 1, Return[$Failed, Module]];
  header = StringSplit[First[StringSplit[StringTrim[First[picked]], "\n"]]];
  n = ToExpression[header[[3]]];
  part[tag_] := parseReals[First[StringCases[First[picked], "<" <> tag <> ">" ~~ Shortest[b___] ~~ "</" <> tag <> ">" :> b]]];
  <|"n" -> n, "re" -> Partition[part["Real Part"], n], "im" -> Partition[part["Imag Part"], n]|>
];

wfxTempDir = Environment["TMPDIR"];
If[!StringQ[wfxTempDir] || !DirectoryQ[wfxTempDir], wfxTempDir = $TemporaryDirectory];
writeFixture[text_String] := Module[{path, stream},
  path = FileNameJoin[{wfxTempDir, "qtaim-state-checks-" <> CreateUUID[] <> ".wfx"}];
  AppendTo[tempFiles, path];
  stream = OpenWrite[path, CharacterEncoding -> "UTF-8"];
  WriteString[stream, text];
  Close[stream];
  path
];

(* A random Hermitian matrix of six decimals, with integer trace: the loader checks both. A decimal such as
   "0.123457" is read to the same double by the C library and by this script. *)
nFix = 6; electronsFix = 3;
micro[k_Integer] := If[k < 0, "-", ""] <> ToString[Quotient[Abs[k], 10^6]] <> "." <> IntegerString[Mod[Abs[k], 10^6], 10, 6];
Module[{diag, offRe, offIm, reK, imK},
  diag = RandomInteger[{100000, 900000}, nFix - 1];
  diag = Append[diag, electronsFix 10^6 - Total[diag]];
  offRe = RandomInteger[{-999999, 999999}, {nFix, nFix}];
  offIm = RandomInteger[{-999999, 999999}, {nFix, nFix}];
  reK = Table[Which[i == j, diag[[i]], i < j, offRe[[i, j]], True, offRe[[j, i]]], {i, nFix}, {j, nFix}];
  imK = Table[Which[i == j, 0, i < j, offIm[[i, j]], True, -offIm[[j, i]]], {i, nFix}, {j, nFix}];
  randomFixture = fixtureText[nFix, electronsFix, micro /@ Flatten[reK], micro /@ Flatten[imK]];
];

Do[
  Module[{path, text = fixture[[2]], parsed, got, n, r},
    path = writeFixture[text];
    parsed = parseKRDM[text, 1, "STATE_TEST"];
    assertTrue[AssociationQ[parsed], fixture[[1]] <> ": this script parses the fixture"];
    n = parsed["n"];
    got = qtaimCWFX4CDensityGetRDM[path, 1, "STATE_TEST"];
    assertTrue[AssociationQ[got] && got["status"] === 0 && got["wfxStateOrdinal"] === 1 &&
        got["densityKind"] === "STATE_TEST" && got["nSpinors"] === n && Dimensions[got["re"]] === {n, n} &&
        Dimensions[got["im"]] === {n, n},
      fixture[[1]] <> ": the accessor returns the selected state: " <> ToString[InputForm[got]]];
    (* the accessor copies the file's matrix in the file's order: element (i, j) of the file at row i, column j *)
    assertTrue[Max[Abs[got["re"] - parsed["re"]]] === 0. && Max[Abs[got["im"] - parsed["im"]]] === 0.,
      fixture[[1]] <> ": the accessor's matrix is the matrix parsed from the file"];
    assertTrue[Max[Abs[parsed["im"]]] > 0.1 && Abs[got["rdmTrace"] - Tr[parsed["re"]]] < 1.*^-12 &&
        got["electronCount"] == Round[Tr[parsed["re"]]],
      fixture[[1]] <> ": trace of the matrix, and imaginary parts that show a transposition"];
    (* the whole route, the accessor's matrix against the parsed one; the transposed (not conjugated) matrix is a
       control that must be rejected, and as a source it must fail *)
    r = rdmBoth[fixture[[1]] <> ", accessor against the parsed matrix", n, got["re"], got["im"], 1, parsed["re"],
      parsed["im"], Transpose[parsed["re"]], Transpose[parsed["im"]], 1.*^-12];
    assertTrue[r["matches"] == 1 && r["max_abs_difference"] == 0. && r["wfx_hermiticity"] == 0. &&
        r["control_rejected"] == 1,
      fixture[[1]] <> ": the accessor's matrix matches, the transposed control is rejected: " <> ToString[InputForm[r]]];
    r = rdmBoth[fixture[[1]] <> ", accessor against the transposed matrix", n, got["re"], got["im"], 1,
      Transpose[parsed["re"]], Transpose[parsed["im"]], None, None, 1.*^-12];
    assertTrue[r["matches"] == 0, fixture[[1]] <> ": a transposed source must fail: " <> ToString[InputForm[r]]];
    (* an absent state or kind: Failures from the shared loader *)
    assertTrue[FailureQ[qtaimCWFX4CDensityGetRDM[path, 2, "STATE_TEST"]] &&
        FailureQ[qtaimCWFX4CDensityGetRDM[path, 1, "OTHER_KIND"]], fixture[[1]] <> ": an absent state or kind"]
  ],
  {fixture, {{"fixture of the C test", complexDFixture}, {"random 6-spinor fixture", randomFixture}}}];
cleanupTempFiles[];

(* ------------------------------------------------------------------------------------------------------------ *)
(* Summary                                                                                                        *)
(* ------------------------------------------------------------------------------------------------------------ *)

sci[x_] := If[x == 0., "0", Module[{e = Floor[Log10[x]]}, ToString[NumberForm[x/10^e, {3, 2}]] <> "e" <> ToString[e]]];
WriteString["stdout", "Largest native-versus-C difference per field over ", ToString[nCompared], " compared reports (absolute, relative):\n"];
Do[
  WriteString["stdout", "  ", StringPadRight[f, 28], StringPadLeft[sci[Lookup[maxAbsDiff, f, 0.]], 10], "  ",
    StringPadLeft[sci[Lookup[maxRelDiff, f, 0.]], 10], "\n"],
  {f, Join[rdmRealFields, spectralRealFields]}];
WriteString["stdout", "PASS: native Wolfram state checks agree with libqtaim through the FFI (", ToString[nCompared], " reports; verdicts exact, numbers to 1e-14 relative plus the stated floors)\n"];
Exit[0];
