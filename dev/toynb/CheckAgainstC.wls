#!/usr/bin/env wolframscript
(*
 * CheckAgainstC.wls -- the saved Community post against the C toy (dev/toylc) and its gate A reference. The post's
 * input cells are replayed to define its pure Wolfram Language implementation, which is then compared, point by point
 * and integral by integral, with the C code through the bridge toynb_bridge.c. Readers of the post do not need this.
 * Last, the gate A changes are integrated from the C toy's own densities with the post's quadratures. That is a check
 * with fixed quadratures made for these two surface shapes; it is not gate A, which asks it of the 1.8.0 integrator.
 *
 *   wolfram -noprompt -script CheckAgainstC.wls <notebook.nb> <libtoynb>
 *
 * SPDX-License-Identifier: MIT
 *)

SetSystemOptions["ParallelOptions" -> {"ParallelThreadNumber" -> 3, "MKLThreadNumber" -> 3}];
SetDirectory[$TemporaryDirectory];
chk`args = If[Length[$ScriptCommandLine] >= 2, Rest[$ScriptCommandLine],
   Replace[$CommandLine, {___, "-script", _, rest___} :> {rest}]];
chk`fail[msg_] := (WriteString["stderr", "FAIL: " <> msg <> "\n"]; Exit[1]);
If[Length[chk`args] =!= 2, chk`fail["usage: CheckAgainstC.wls <notebook .nb> <bridge library>"]];
{chk`nbPath, chk`libPath} = ExpandFileName /@ chk`args;
If[!FileExistsQ[chk`nbPath] || !FileExistsQ[chk`libPath], chk`fail["missing notebook or library"]];

(* ---- the post's definitions: its input cells, evaluated in order ---- *)
chk`inputs = Cases[Get[chk`nbPath], Cell[code_String, "Input", ___] :> code, Infinity];
Do[
  chk`held = Block[{$Context = "Global`"}, ToExpression[chk`code, InputForm, Hold]];
  chk`messages = {};
  Internal`HandlerBlock[
    {"Message", Function[m, If[TrueQ[Last[m]], AppendTo[chk`messages, ToString[Extract[m, 1, HoldForm], InputForm]]]]},
    Block[{$Context = "Global`"}, Do[ReleaseHold[Extract[chk`held, i, Hold]], {i, Length[chk`held]}]]];
  If[chk`messages =!= {}, chk`fail["message while replaying the post: " <> StringRiffle[chk`messages, "; "]]],
  {chk`code, chk`inputs}];
WriteString["stdout", "replayed " <> ToString[Length[chk`inputs]] <> " input cells of the post\n"];

(* a message anywhere in the checks fails the run *)
chk`messageCount = 0;
Internal`AddHandler["Message", Function[m, If[TrueQ[Last[m]], chk`messageCount++]]];
(* from here on, names are this script's own unless written Global's way: the post's symbols are read explicitly *)
$ContextPath = DeleteCases[$ContextPath, "Global`"];
Begin["chk`"];

(* ---- the bridge ---- *)
dp = "RawPointer"::["CDouble"]; ip = "RawPointer"::["CInt"]; bp = "RawPointer"::["UnsignedInteger8"];
load[name_, signature_] := ForeignFunctionLoad[libPath, name, signature];
cCount = load["tnb_param_count", {} -> "CInt"];
cField = load["tnb_field_info", {"CInt", bp, "CInt", ip} -> "CInt"];
cConstant = load["tnb_constant", {"CInt"} -> "CDouble"];
cPreset = load["tnb_preset", {"CInt", bp, "CInt", dp} -> "CInt"];
cNew = load["tnb_state_new", {dp, ip} -> "OpaqueRawPointer"];
cFree = load["tnb_state_free", {"OpaqueRawPointer"} -> "Void"];
cNorm = load["tnb_state_norm", {"OpaqueRawPointer", dp} -> "Void"];
cEval = load["tnb_eval", {"OpaqueRawPointer", "CDouble", "Integer64", dp, "CInt", dp} -> "CInt"];
cJet = load["tnb_jet", {"OpaqueRawPointer", dp, "CInt", dp} -> "CInt"];
cCps = load["tnb_find_cps", {"OpaqueRawPointer", "CInt", dp} -> "CInt"];
cRefAt = load["tnb_ref_at", {dp, dp} -> "CInt"];
cRefChange = load["tnb_ref_change", {dp, dp} -> "CInt"];

exportD[list_] := RawMemoryExport[N[Flatten[list]], "CDouble"];
importD[ptr_, n_] := RawMemoryImport[ptr, {"List", n}];
text[ptr_, n_] := FromCharacterCode[RawMemoryImport[ptr, {"List", n}]];
nParams = cCount[];
layout = Module[{name = RawMemoryAllocate["UnsignedInteger8", 64], oc = RawMemoryAllocate["CInt", 2], i = 0, n, a = <||>},
   While[(n = cField[i, name, 64, oc]) >= 0, a[text[name, n]] = RawMemoryImport[oc, {"List", 2}]; i++]; a];
vector[fields_] := Module[{v = ConstantArray[0., nParams]},
   KeyValueMap[Function[{key, value}, With[{f = layout[key]},
       If[Length[Flatten[{value}]] =!= f[[2]], fail["wrong length for " <> key]];
       v[[f[[1]] + 1 ;; f[[1]] + f[[2]]]] = N[Flatten[{value}]]]], fields];
   v];
field[v_, key_] := v[[layout[key][[1]] + 1 ;; Total[layout[key]]]];
(* a state of the post as the C toy's parameters *)
paramsOf[s_, drive_ : None] := Module[{x = N[Global`centres[s]], kind = If[s["kind"] === "Gaussian", 0, 1]},
   vector[Join[<|"c" -> If[s["c"] === Infinity, -1, s["c"]], "X" -> x, "wre" -> Re[s["weights"]], "wim" -> Im[s["weights"]],
      "radial" -> {kind, s["exponent"], 1, kind, s["exponent"], 1}, "chire" -> Re[s["spinor"]],
      "chiim" -> Im[s["spinor"]], "E" -> s["field"], "epolar" -> s["polarise"], "etransfer" -> s["transfer"],
      "b" -> s["b"], "borigin" -> s["origin"]|>,
     If[drive === None, <||>, <|"ndrive" -> 1, "drive" -> drive|>]]]];
newState[v_] := Module[{status = RawMemoryAllocate["CInt", 1], h},
   h = cNew[exportD[v], status];
   If[RawMemoryImport[status, {"List", 1}] =!= {0}, fail["the C toy refused a state: " <> ToString[RawMemoryImport[status, {"List", 1}]]]];
   h];
stateNorm[h_] := Module[{out = exportD[{0, 0}]}, cNorm[h, out]; importD[out, 2][[1]]];
(* records per point: J0, g, H, dJ0, dg, dH, j, dj, J0t, source *)
evaluate[h_, points_, order_, t_ : 0.] := Module[{n = Length[points], out, st},
   out = exportD[ConstantArray[0., 28 n]];
   st = cEval[h, t, n, exportD[points], order, out];
   If[st =!= 0, fail["the C toy's evaluation returned " <> ToString[st]]];
   Partition[importD[out, 28 n], 28]];
hessianOf[h6_] := {{h6[[1]], h6[[4]], h6[[5]]}, {h6[[4]], h6[[2]], h6[[6]]}, {h6[[5]], h6[[6]], h6[[3]]}};
criticalPointsOf[h_] := Module[{out = exportD[ConstantArray[0., 6*64]], n},
   n = cCps[h, 64, out];
   Take[Partition[importD[out, 6*64], 6], n]];

results = {};
check[name_, value_, limit_] := With[{ok = TrueQ[value <= limit]}, AppendTo[results, ok];
   WriteString["stdout", If[ok, "  ok    ", "  FAIL  "] <> name <> ": " <> ToString[CForm[N[value]]] <>
      " (limit " <> ToString[CForm[N[limit]]] <> ")\n"]];
info[line_] := WriteString["stdout", "  note  " <> line <> "\n"];
section[title_] := WriteString["stdout", title <> "\n"];

SeedRandom[20261205];
probePoints = RandomReal[{-2, 2}, {60, 3}];

(* ---- 1. values, derivatives, currents and normalisations of the post's states ---- *)
section["1. states of the post against the C toy at " <> ToString[Length[probePoints]] <> " points"];
pointwise[label_, s_, normalised_ : True] := Module[{h = newState[paramsOf[s]], c, n, m, wl, wg, wh, wj, J},
   c = evaluate[h, probePoints, 2];
   n = If[normalised, Global`normalisation[s], 1];
   J = Global`densityExpression[s]/n;
   wl = Global`atPoints[J][probePoints];
   wg = Global`atPoints[D[J, {Global`position}]][probePoints];
   wh = Global`atPoints[D[J, {Global`position, 2}]][probePoints];
   wj = Global`atPoints[Global`currentExpression[s]/n][probePoints];
   With[{scale = If[normalised, 1, stateNorm[h]]},
    If[normalised, check[label <> ": normalisation, relative", Abs[stateNorm[h]/n - 1], 1*^-13]];
    check[label <> ": J0, relative", Max[Abs[scale c[[All, 1]]/wl - 1]], 1*^-12];
    check[label <> ": gradient", Max[Table[Norm[scale c[[i, 2 ;; 4]] - wg[[i]]]/Norm[wg[[i]]], {i, Length[c]}]], 1*^-11];
    check[label <> ": Hessian", Max[Table[Max[Abs[scale hessianOf[c[[i, 5 ;; 10]]] - wh[[i]]]]/Max[Abs[wh[[i]]]], {i, Length[c]}]], 1*^-11];
    check[label <> ": current, relative to J0", Max[Table[Norm[scale c[[i, 21 ;; 23]] - wj[[i]]]/wl[[i]], {i, Length[c]}]], 1*^-12]];
   cFree[h]];
pointwise["Gaussian pair", Global`gaussPair];
pointwise["Slater pair", Global`slaterPair];
pointwise["Gaussian pair in a magnetic field", Global`inField];
pointwise["tilted electric field", Global`tilted];
pointwise["field along the axis (magnetic)", Global`axialField];
pointwise["field across the axis (magnetic)", Global`crossField];
pointwise["Slater pair at finite c (unnormalised)", Global`cuspedPair, False];

(* ---- 2. the moving density ---- *)
section["2. the moving density"];
driveVector = {1, 0, 0, 0, 1, 0, 0, 1, 2/5, 1, 0}; (* shift, centre, width, direction, amplitude, omega, phase *)
Module[{h = newState[paramsOf[Global`drivenPair, driveVector]], eJ = 0., ej = 0., et = 0., es = 0.},
  Do[Module[{c = evaluate[h, probePoints, 2, t], J, j, Jt},
     J = Global`atPoints[Global`drivenJ /. Global`time -> t][probePoints];
     j = Global`atPoints[Global`drivenj /. Global`time -> t][probePoints];
     Jt = Global`atPoints[D[Global`drivenJ, Global`time] /. Global`time -> t][probePoints];
     eJ = Max[eJ, Abs[c[[All, 1]]/J - 1]];
     ej = Max[ej, Table[Norm[c[[i, 21 ;; 23]] - j[[i]]]/J[[i]], {i, Length[c]}]];
     et = Max[et, Abs[c[[All, 27]] - Jt]/(Abs[Jt] + J)];
     es = Max[es, Abs[c[[All, 28]]]/J]], {t, {0., 0.4, 1.3, 2.9}}];
  check["J0(r, t), relative", eJ, 1*^-12];
  check["current, relative to J0", ej, 1*^-12];
  check["dJ0/dt", et, 1*^-11];
  check["the C toy's continuity source, relative to J0", es, 1*^-12];
  cFree[h]];

(* ---- 3. derivatives to sixth order ---- *)
section["3. jets to sixth order against the C toy's jets"];
Do[Module[{s = pair[[2]], h, errors = ConstantArray[0., 7], n},
    h = newState[paramsOf[s]];
    n = N[Global`normalisation[s]];
    Do[Module[{out = exportD[ConstantArray[0., 84]], c, jet, offset = 0},
       If[cJet[h, exportD[N[p]], 6, out] =!= 0, fail["C jet failed"]];
       c = importD[out, 84];
       jet = Global`jetDensity[s, p, 6, n];
       Do[Module[{ms = Select[Global`derivativeList, Total[#] == order &], mine, theirs},
          mine = Global`jetDerivative[jet, 6, #] & /@ ms;
          theirs = c[[offset + 1 ;; offset + Length[ms]]];
          offset += Length[ms];
          errors[[order + 1]] = Max[errors[[order + 1]], Max[Abs[mine - theirs]]/Max[Abs[theirs]]]], {order, 0, 6}]],
     {p, Global`samplePoints}];
    check[pair[[1]] <> ": orders 0 to 6, worst", Max[errors], 1*^-12];
    cFree[h]], {pair, {{"Gaussian pair", Global`gaussPair}, {"Slater pair", Global`slaterPair},
     {"Gaussian pair in a magnetic field", Global`inField}}}];

(* ---- 4. critical points ---- *)
section["4. critical points against the C toy's search (numerical, not certified)"];
Do[Module[{s = case[[2]], mine = case[[3]], h, theirs, dist, types},
    h = newState[paramsOf[s]];
    theirs = criticalPointsOf[h];
    check[case[[1]] <> ": number of points differs by", Abs[Length[theirs] - Length[mine]], 0];
    dist = Table[Min[Norm[#[[1 ;; 3]] - p["point"]] & /@ theirs], {p, mine}];
    check[case[[1]] <> ": largest distance between matching points (bohr)", Max[dist], 1*^-10];
    cFree[h]], {case, {{"Gaussian pair", Global`gaussPair, Global`gaussPoints},
     {"Slater pair", Global`slaterPair, Global`slaterPoints}}}];

(* ---- 5. the gate A presets: the post's exact integrals against the C reference ---- *)
section["5. the toy's gate A presets: the post's exact integrals (50 digits) against the C reference (double)"];
presets = Module[{name = RawMemoryAllocate["UnsignedInteger8", 64], v, i = 0, st, a = <||>},
   While[i < 100,
    v = exportD[ConstantArray[0., nParams]];
    st = cPreset[i, name, 64, v];
    If[st === -1, Break[]];
    If[st === 0, a[RawMemoryImport[name, "String"]] = importD[v, nParams]];
    i++];
   a];
If[!AllTrue[{"gatea-gauss", "gatea-gauss-tilted", "gatea-slater", "gatea-gauss-offset", "gatea-slater-curved"},
    KeyExistsQ[presets, #] &], fail["the gate A presets were not found: " <> ToString[Keys[presets]]]];
exact[x_] := SetPrecision[x, Infinity];
(* the post's state for a preset, every double taken as the exact binary number it is *)
presetState[v_] := Module[{x = exact /@ field[v, "X"], rad = field[v, "radial"], w = field[v, "wre"], A, B, R},
   {A, B} = {x[[1 ;; 3]], x[[4 ;; 6]]};
   R = Sqrt[(B - A) . (B - A)];
   Global`state[If[rad[[1]] == 0, "Gaussian", "Slater"], exact /@ {w[[1]] rad[[3]], w[[2]] rad[[6]]},
    "exponent" -> exact[rad[[2]]], "separation" -> R, "axis" -> (B - A)/R, "middle" -> (A + B)/2,
    "c" -> If[field[v, "c"][[1]] < 0, Infinity, exact[field[v, "c"][[1]]]]]];
caseOf[v_, epsA_] := With[{x = field[v, "X"], rad = field[v, "radial"], w = field[v, "wre"]},
   {rad[[1]], rad[[2]], x[[1 ;; 6]], w[[1]] rad[[3]], w[[2]] rad[[6]], epsA, 0., field[v, "c"][[1]]}];
refAt[case_] := Module[{out = exportD[ConstantArray[0., 10]]}, If[cRefAt[exportD[case], out] =!= 0, fail["reference refused"]]; importD[out, 10]];
refChange[case_] := Module[{out = exportD[ConstantArray[0., 19]]}, If[cRefChange[exportD[case], out] =!= 0, fail["reference refused"]]; importD[out, 19]];
byAtom[six_] := Transpose[Partition[six, 2]];  (* {{N, M, Q} of A, {N, M, Q} of B} *)
cLightC = cConstant[0];
Module[{g = exact[cConstant[3]], mu = exact[cConstant[2]], mp = exact[cConstant[1]], c = exact[cLightC], eta = 8/3, eps},
  eps = -eta (g/2) mu/(4 mp c^2);
  check["epsilon from the C constants against the preset's, relative", Abs[eps/exact[field[presets["gatea-gauss"], "hfeps"][[1]]] - 1], 1*^-15];
  info["the post uses Wolfram's database constants: its epsilon differs from the C toy's by " <>
    ToString[CForm[N[Global`epsilon/eps - 1]]] <> " of itself"]];
Do[Module[{v = presets[name], s, eps, at, change, mine, surface, mineChange, d, rel, u, roots},
    s = presetState[v];
    eps = exact[field[v, "hfeps"][[1]]];
    If[field[v, "hfeps"][[2]] != 0, fail["a preset perturbs nucleus B"]];
    at = refAt[caseOf[v, 0.]];
    change = refChange[caseOf[v, field[v, "hfeps"][[1]]]];
    surface = Global`exactSurface[s];
    u = If[s["kind"] === "Gaussian", surface, surface s["separation"]/2];
    check[name <> ": surface on the axis (bohr)", Abs[N[u, 30] - exact[at[[1]]]], 1*^-14];
    If[s["kind"] === "Gaussian",
     roots = With[{g = Global`axisProfile[s], d2 = s["separation"]/2},
       Table[Module[{t}, t /. FindRoot[g'[t] == 0, {t, start}, WorkingPrecision -> 40]], {start, {-9 d2/10, 9 d2/10}}]];
     check[name <> ": maxima on the axis (bohr)", Max[Abs[N[roots, 30] - exact /@ at[[2 ;; 3]]]], 1*^-13]];
    mine = N[Global`exactBasins[s, surface], 40];
    check[name <> ": N, M, Q of both atoms, relative", Max[Abs[(mine - exact /@ byAtom[at[[5 ;; 10]]])/mine]], 1*^-14];
    mineChange = Global`exactChange[s, eps];
    d = mineChange["change"];
    rel[key_, six_] := Max[Abs[(mineChange[key] - Map[exact, byAtom[six], {2}])/d]];
    check[name <> ": change, relative to the change", rel["change", change[[2 ;; 7]]], 1*^-13];
    check[name <> ": fixed region, relative to the change", rel["fixed", change[[8 ;; 13]]], 1*^-13];
    check[name <> ": swept region, relative to the change", rel["swept", change[[14 ;; 19]]], 1*^-13]],
  {name, {"gatea-gauss", "gatea-gauss-tilted", "gatea-slater", "gatea-gauss-offset", "gatea-slater-curved"}}];

(* ---- 6. the toy's own densities integrated with the post's quadratures ---- *)
section["6. gate A changes from the C toy's own J0 and dJ0, post quadratures, surfaces from the toy's own bond point"];
section["   (a check of the toy with quadratures made for these surfaces; not gate A, which no integrator has run here)"];
Do[Module[{v = presets[name], v0, s, h, h0, J, dJ, bond, surface, surface0, ref, basin, d1, d2, worst3 = 0.,
     a, width, q0},
    v0 = v; v0[[layout["hfeps"][[1]] + 1 ;; Total[layout["hfeps"]]]] = {0., 0.};
    s = presetState[v];
    h = newState[v]; h0 = newState[v0];
    J[handle_][points_] := evaluate[handle, points, 0][[All, 1]];
    dJ[points_] := evaluate[h, points, 0][[All, 11]];
    bond[handle_] := Module[{p = SelectFirst[criticalPointsOf[handle], Round[#[[5]]] == -1 &][[1 ;; 3]]}, p];
    surface[handle_] := Module[{u = (bond[handle] - N[s["middle"]]) . N[s["axis"]]},
      If[s["kind"] === "Gaussian", u, 2 u/N[s["separation"]]]];
    basin[f_, atom_, surf_, order_] := If[s["kind"] === "Gaussian",
      Global`cylindrical[f, s, If[atom == 1, {-8., surf}, {surf, 8.}], order],
      Global`spheroidal[f, s, If[atom == 1, {-1., surf}, {surf, 1.}], order]];
    ref = byAtom[refChange[caseOf[v, field[v, "hfeps"][[1]]]][[2 ;; 7]]];
    surface0 = surface[h0];
    (* (i) the difference of two full integrations *)
    d1 = Table[basin[J[h], atom, surface[h], 24] - basin[J[h0], atom, surface0, 24], {atom, 2}];
    check[name <> " (i) difference of two integrals, N, M, Q of both atoms", Max[Abs[d1/ref - 1]], 1*^-6];
    (* (ii) the fixed region of dJ0 plus the region swept by the surface *)
    a = N[s["axis"]];
    width = If[s["kind"] === "Gaussian",
      (* first order, from the toy's own derivatives: -d_n dJ0 / H_nn at the bond point *)
      Module[{b = bond[h0], H0, g1}, H0 = hessianOf[evaluate[h0, {b}, 2][[1, 5 ;; 10]]];
       g1 = evaluate[h, {b}, 1][[1, 12 ;; 14]]; -(a . g1)/(a . H0 . a)],
      (* the sheet's displacement in eta is known exactly *)
      2 ArcTanh[field[v, "hfeps"][[1]]/(2 + field[v, "hfeps"][[1]])]/(field[v, "radial"][[2]] N[s["separation"]])];
    d2 = Table[basin[dJ, atom, surface0, 24] + If[atom == 1, 1, -1] If[s["kind"] === "Gaussian",
         Global`slab[J[h], s, surface0, width, 24], Global`slabSpheroidal[J[h], s, surface0, width, 24]], {atom, 2}];
    check[name <> " (ii) fixed region of dJ0 plus swept region", Max[Abs[d2/ref - 1]], 1*^-6];
    (* (iii) the coupling times powers of ten, by differences *)
    q0 = Table[basin[J[h0], atom, surface0, 24], {atom, 2}];
    Do[Module[{vk = v, hk, refk, dk},
       vk[[layout["hfeps"][[1]] + 1]] = field[v, "hfeps"][[1]] 10.^k;
       hk = newState[vk];
       refk = byAtom[refChange[caseOf[v, field[vk, "hfeps"][[1]]]][[2 ;; 7]]];
       dk = Table[basin[J[hk], atom, surface[hk], 24] - q0[[atom]], {atom, 2}];
       worst3 = Max[worst3, Abs[dk/refk - 1]];
       cFree[hk]], {k, 0, 5}];
    check[name <> " (iii) coupling times 1 to 1e5, worst of all six", worst3, 1*^-6];
    cFree[h]; cFree[h0]], {name, {"gatea-gauss-offset", "gatea-slater-curved"}}];

If[messageCount > 0, check["messages during the checks", messageCount, 0]];
failed = Count[results, False];
WriteString["stdout", If[failed == 0, "PASS", "FAIL"] <> ": " <> ToString[Length[results] - failed] <> " of " <>
   ToString[Length[results]] <> " comparisons within their limits\n"];
Exit[If[failed == 0, 0, 1]];

End[];
