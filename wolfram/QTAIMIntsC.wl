(* ::Package:: *)
(*
 * QTAIMIntsC.wl — Stack 3: ForeignFunctionLoad bridge for the integrals routines of include/QTAIM.h (section 4).
 * Every function takes the wavefunction specification of QTAIM`qtaimCreateGTOWfn and creates and releases the C
 * handles itself. Load a library first with qtaimCIntsLoad[libPath]. AO and shell indices are 1-based here.
 *
 * SPDX-License-Identifier: MIT
 *)

BeginPackage["QTAIMIntsC`"];

qtaimCIntsLoad::usage = "qtaimCIntsLoad[libPath] selects the libqtaim shared library.";
qtaimCIntsInt1e::usage = "qtaimCIntsInt1e[spec] calls qtaim_md_int1e.";
qtaimCIntsERIFull::usage = "qtaimCIntsERIFull[spec, nThreads] calls qtaim_md_int2e_full.";
qtaimCIntsShells::usage = "qtaimCIntsShells[spec] calls qtaim_ints_nao, qtaim_ints_nshells and qtaim_ints_shell.";
qtaimCIntsSchwarz::usage = "qtaimCIntsSchwarz[spec] calls qtaim_ints_schwarz.";
qtaimCIntsERIShells::usage = "qtaimCIntsERIShells[spec, {a, b, c, d}] calls qtaim_ints_eri_shells.";
qtaimCIntsERIDense::usage = "qtaimCIntsERIDense[spec, tau, nThreads] calls qtaim_ints_eri_dense.";
qtaimCIntsJK::usage = "qtaimCIntsJK[spec, dms, tau, nThreads] calls qtaim_ints_jk.";
qtaimCInts2C::usage = "qtaimCInts2C[auxSpec] calls qtaim_ints_2c.";
qtaimCInts3C::usage = "qtaimCInts3C[spec, auxSpec, nThreads] calls qtaim_ints_3c.";
qtaimCIntsDensityFit::usage = "qtaimCIntsDensityFit[spec, auxSpec, lindep, dms, nThreads] calls qtaim_df_create, qtaim_df_residual and qtaim_df_jk.";
qtaimCIntsBoys::usage = "qtaimCIntsBoys[spec, mMax, t] calls qtaim_ints_boys.";
qtaimCIntsProvider::usage = "qtaimCIntsProvider[spec, providerLibrary] loads an external provider and gives <|\"name\", \"S\", \"T\", \"Vnuc\", \"eri\"|> computed by it.";
qtaimCIntsFromGeometry::usage = "qtaimCIntsFromGeometry[atomicZ, atomXYZ] runs the geometry-only HF SCF in neutral lowest-spin Auto mode and returns its energy. qtaimCIntsFromGeometry[atomicZ, atomXYZ, netCharge, multiplicity] selects them explicitly.";
qtaimCIntsCaveman::usage = "Compatibility alias for qtaimCIntsFromGeometry; older libraries fall back to qtaim_wfn_from_caveman.";

Begin["`Private`"];

pd = "RawPointer"::["CDouble"];
pi = "RawPointer"::["CInt"];
op = "OpaqueRawPointer";
pc = "RawPointer"::["UnsignedInteger8"];

(* NUL-terminated UTF-8 *)
cstring[s_String] := RawMemoryExport[Join[ToCharacterCode[s, "UTF-8"], {0}], "UnsignedInteger8"];

signatures = <|
  "wfnCreate" -> {"qtaim_wfn_create_gto", {"CInt", pd, pd, "CInt", pi, pi, pi, pd, pd, "CInt", "CInt", "CInt", pd, pd} -> op},
  "wfnNAO" -> {"qtaim_wfn_nao", {op} -> "CInt"},
  "wfnDestroy" -> {"qtaim_wfn_destroy", {op} -> "Void"},
  "ctxCreate" -> {"qtaim_ctx_create", {"CInt", "CInt"} -> op},
  "ctxDestroy" -> {"qtaim_ctx_destroy", {op} -> "Void"},
  "int1e" -> {"qtaim_md_int1e", {op, pd, pd, pd} -> "CInt"},
  "int2e" -> {"qtaim_md_int2e_full", {op, op, pd} -> "CInt"},
  "create" -> {"qtaim_ints_create", {op} -> op},
  "destroy" -> {"qtaim_ints_destroy", {op} -> "Void"},
  "nao" -> {"qtaim_ints_nao", {op} -> "CInt"},
  "nsh" -> {"qtaim_ints_nshells", {op} -> "CInt"},
  "shell" -> {"qtaim_ints_shell", {op, "CInt", pi, pi, pi, pi} -> "CInt"},
  "schwarz" -> {"qtaim_ints_schwarz", {op, pd} -> "CInt"},
  "eriShells" -> {"qtaim_ints_eri_shells", {op, "CInt", "CInt", "CInt", "CInt", pd} -> "CInt"},
  "eriDense" -> {"qtaim_ints_eri_dense", {op, op, "CDouble", pd, pd} -> "CInt"},
  "jk" -> {"qtaim_ints_jk", {op, op, "CInt", pd, "CDouble", pd, pd, pd} -> "CInt"},
  "i2c" -> {"qtaim_ints_2c", {op, pd} -> "CInt"},
  "i3c" -> {"qtaim_ints_3c", {op, op, op, pd} -> "CInt"},
  "dfCreate" -> {"qtaim_df_create", {op, op, op, "CDouble", pd} -> op},
  "dfDestroy" -> {"qtaim_df_destroy", {op} -> "Void"},
  "dfResidual" -> {"qtaim_df_residual", {op, pd} -> "CInt"},
  "dfJK" -> {"qtaim_df_jk", {op, op, "CInt", pd, pd, pd} -> "CInt"},
  "boys" -> {"qtaim_ints_boys", {op, "CInt", "CDouble", pd} -> "CInt"},
  "provLoad" -> {"qtaim_ints_provider_load", {pc, pc, op, pi} -> op},
  "provUnload" -> {"qtaim_ints_provider_unload", {op} -> "Void"},
  "provCreate" -> {"qtaim_ints_create_with_provider", {op, op, pi} -> op},
  "provName" -> {"qtaim_ints_provider_name", {op} -> pc},
  "handle1e" -> {"qtaim_ints_int1e", {op, pd, pd, pd} -> "CInt"},
  "geometry" -> {"qtaim_wfn_from_geometry", {op, "CInt", pd, pd, "CInt", "CInt", pd} -> op}
|>;

loadFunction[key_] := Module[{loaded, signature = signatures[key][[2]]},
  loaded = Quiet@Check[ForeignFunctionLoad[lib, signatures[key][[1]], signature], $Failed];
  If[key === "geometry" && (loaded === $Failed || FailureQ[loaded]),
    loaded = Quiet@Check[ForeignFunctionLoad[lib, "qtaim_wfn_from_caveman", signature], $Failed]];
  loaded
];

qtaimCIntsLoad[path_String] := (lib = path; ClearAll[f]; f[key_] := f[key] = loadFunction[key]; path);

doubles[list_] := RawMemoryExport[N[Flatten[{list}]], "CDouble"];
ints[list_] := RawMemoryExport[Round[Flatten[{list}]], "CInt"];
zeros[n_] := doubles[ConstantArray[0., Max[1, n]]];
read[ptr_, n_] := RawMemoryImport[ptr, {"List", n}];
check[rc_] := If[rc =!= 0, Throw[Failure["QTAIMIntsC", <|"Code" -> rc|>], "qtaimCInts"]];

withWfn[spec_Association, body_] := Module[{sh = spec["shells"], w, res},
  w = f["wfnCreate"][
    Length[spec["atomicZ"]], doubles[spec["atomicZ"]], doubles[spec["atomXYZ"]],
    Length[sh], ints[Map[#["atom"] - 1 &, sh]], ints[Map[#["l"] &, sh]], ints[Map[Length[#["exponents"]] &, sh]],
    doubles[Map[#["exponents"] &, sh]], doubles[Map[#["coeffs"] &, sh]],
    Lookup[spec, "cart", 0], Lookup[spec, "coeffsAreNorm", 1],
    Length[spec["noOcc"]], doubles[spec["noOcc"]], doubles[spec["noC"]]];
  res = body[w];
  f["wfnDestroy"][w];
  res
];

withInts[spec_, body_] := withWfn[spec, Function[{w}, Module[{h = f["create"][w], res},
  res = body[h, f["nao"][h]];
  f["destroy"][h];
  res]]];

(* backend 2 = QTAIM_EXEC_OPENMP *)
withCtx[nThreads_, body_] := Module[{c = f["ctxCreate"][2, nThreads], res},
  res = body[c];
  f["ctxDestroy"][c];
  res
];

(* qtaim_ints_stats: three int64, one double and char[40], read through the bytes of nine doubles *)
statsOf[ptr_] := Module[{d = read[ptr, 4], i},
  i = ImportByteArray[ExportByteArray[d[[1 ;; 3]], "Real64"], "Integer64"];
  <|"nQuartets" -> i[[1]], "nScreened" -> i[[2]], "nPrimScreened" -> i[[3]], "screenedBound" -> d[[4]],
    "provider" -> FromCharacterCode[TakeWhile[Normal[ExportByteArray[read[ptr, 9][[5 ;;]], "Real64"]], # != 0 &]]|>
];

square[x_, n_] := Partition[x, n];

qtaimCIntsInt1e[spec_] := Catch[withWfn[spec, Function[{w}, Module[{n = f["wfnNAO"][w], s, t, v},
  {s, t, v} = Table[zeros[n^2], 3];
  check[f["int1e"][w, s, t, v]];
  <|"S" -> square[read[s, n^2], n], "T" -> square[read[t, n^2], n], "Vnuc" -> square[read[v, n^2], n]|>]]], "qtaimCInts"];

qtaimCIntsERIFull[spec_, nThreads_ : 2] := Catch[withWfn[spec, Function[{w}, withCtx[nThreads, Function[{c},
  Module[{n = f["wfnNAO"][w], e},
    e = zeros[n^4];
    check[f["int2e"][c, w, e]];
    ArrayReshape[read[e, n^4], {n, n, n, n}]]]]]], "qtaimCInts"];

shellInfo[h_, s_] := Module[{l = ints[0], nf = ints[0], np = ints[0], ao},
  check[f["shell"][h, s, l, nf, np, ints[ConstantArray[0, 64]] // (ao = #) &]];
  <|"l" -> read[l, 1][[1]], "nfunc" -> read[nf, 1][[1]], "nprim" -> read[np, 1][[1]],
    "ao" -> read[ao, read[nf, 1][[1]]] + 1|>
];

qtaimCIntsShells[spec_] := Catch[withInts[spec, Function[{h, n},
  <|"nao" -> n, "shells" -> Table[shellInfo[h, s], {s, 0, f["nsh"][h] - 1}]|>]], "qtaimCInts"];

qtaimCIntsSchwarz[spec_] := Catch[withInts[spec, Function[{h, n}, Module[{ns = f["nsh"][h], q},
  q = zeros[ns^2];
  check[f["schwarz"][h, q]];
  square[read[q, ns^2], ns]]]], "qtaimCInts"];

qtaimCIntsERIShells[spec_, quartet : {_, _, _, _}] := Catch[withInts[spec, Function[{h, n},
  Module[{dims = Map[shellInfo[h, # - 1]["nfunc"] &, quartet], e},
    e = zeros[Times @@ dims];
    check[f["eriShells"][h, quartet[[1]] - 1, quartet[[2]] - 1, quartet[[3]] - 1, quartet[[4]] - 1, e]];
    ArrayReshape[read[e, Times @@ dims], dims]]]], "qtaimCInts"];

qtaimCIntsERIDense[spec_, tau_, nThreads_ : 2] := Catch[withInts[spec, Function[{h, n}, withCtx[nThreads, Function[{c},
  Module[{e = zeros[n^4], st = zeros[9]},
    check[f["eriDense"][c, h, N[tau], e, st]];
    <|"eri" -> ArrayReshape[read[e, n^4], {n, n, n, n}], "stats" -> statsOf[st]|>]]]]], "qtaimCInts"];

qtaimCIntsJK[spec_, dms_List, tau_, nThreads_ : 2] := Catch[withInts[spec, Function[{h, n}, withCtx[nThreads, Function[{c},
  Module[{m = Length[dms], j, k, st = zeros[9]},
    j = zeros[m n^2]; k = zeros[m n^2];
    check[f["jk"][c, h, m, doubles[dms], N[tau], j, k, st]];
    <|"J" -> ArrayReshape[read[j, m n^2], {m, n, n}], "K" -> ArrayReshape[read[k, m n^2], {m, n, n}],
      "stats" -> statsOf[st]|>]]]]], "qtaimCInts"];

qtaimCInts2C[aux_] := Catch[withInts[aux, Function[{h, n}, Module[{v = zeros[n^2]},
  check[f["i2c"][h, v]];
  square[read[v, n^2], n]]]], "qtaimCInts"];

qtaimCInts3C[spec_, aux_, nThreads_ : 2] := Catch[withInts[spec, Function[{h, n}, withInts[aux, Function[{a, na},
  withCtx[nThreads, Function[{c}, Module[{t = zeros[n^2 na]},
    check[f["i3c"][c, h, a, t]];
    ArrayReshape[read[t, n^2 na], {n, n, na}]]]]]]]], "qtaimCInts"];

qtaimCIntsDensityFit[spec_, aux_, lindep_, dms_List, nThreads_ : 2] := Catch[
  withInts[spec, Function[{h, n}, withInts[aux, Function[{a, na}, withCtx[nThreads, Function[{c},
    Module[{rep = zeros[5], df, res = zeros[n^2], m = Length[dms], j, k, d, i, out},
      df = f["dfCreate"][c, h, a, N[lindep], rep];
      d = read[rep, 5];
      (* qtaim_df_report: two int32 and four doubles; a failed creation leaves n_aux = 0 *)
      i = ImportByteArray[ExportByteArray[d[[1 ;; 1]], "Real64"], "Integer32"];
      If[i[[1]] =!= na, Throw[Failure["QTAIMIntsC", <|"Code" -> "df"|>], "qtaimCInts"]];
      check[f["dfResidual"][df, res]];
      j = zeros[m n^2]; k = zeros[m n^2];
      check[f["dfJK"][c, df, m, doubles[dms], j, k]];
      out = <|"nAux" -> i[[1]], "nFit" -> i[[2]], "smallestPivot" -> d[[2]], "largestDroppedPivot" -> d[[3]],
        "maxResidual" -> d[[4]], "minResidual" -> d[[5]], "residual" -> square[read[res, n^2], n],
        "J" -> ArrayReshape[read[j, m n^2], {m, n, n}], "K" -> ArrayReshape[read[k, m n^2], {m, n, n}]|>;
      f["dfDestroy"][df];
      out]]]]]]], "qtaimCInts"];

qtaimCIntsBoys[spec_, mMax_Integer, t_] := Catch[withInts[spec, Function[{h, n}, Module[{o = zeros[mMax + 1]},
  check[f["boys"][h, mMax, N[t], o]];
  read[o, mMax + 1]]]], "qtaimCInts"];

(* the provider table (7 pointer-sized members) is kept in opaque storage of 16 doubles *)
qtaimCIntsProvider[spec_, path_String, symbol_ : "qtaim_ints_provider_init"] := Catch[
  Module[{table = zeros[16], status = ints[0], dso, tablePtr, out},
    dso = f["provLoad"][cstring[path], cstring[symbol], table, status];
    check[read[status, 1][[1]]];
    out = withWfn[spec, Function[{w}, Module[{h, n, s, t, v, e, res},
      h = f["provCreate"][w, table, status];
      check[read[status, 1][[1]]];
      n = f["nao"][h];
      {s, t, v} = Table[zeros[n^2], 3];
      e = zeros[n^4];
      check[f["handle1e"][h, s, t, v]];
      withCtx[2, Function[{c}, check[f["eriDense"][c, h, 0., e, zeros[9]]]]];
      res = <|"name" -> RawMemoryImport[f["provName"][h], "String"], "S" -> square[read[s, n^2], n], "T" -> square[read[t, n^2], n],
        "Vnuc" -> square[read[v, n^2], n], "eri" -> ArrayReshape[read[e, n^4], {n, n, n, n}]|>;
      f["destroy"][h];
      res]]];
    f["provUnload"][dso];
    out], "qtaimCInts"];

qtaimCIntsFromGeometry[z_List, xyz_List] := qtaimCIntsFromGeometry[z, xyz, 0, 0];

qtaimCIntsFromGeometry[z_List, xyz_List, charge_Integer, mult_Integer] := withCtx[2, Function[{c},
  Module[{e = zeros[1], w},
    e = doubles[1.*^300];
    w = f["geometry"][c, Length[z], doubles[z], doubles[xyz], charge, mult, e];
    If[read[e, 1][[1]] > 1.*^299, Failure["QTAIMIntsC", <|"Code" -> "scf"|>],
      f["wfnDestroy"][w]; read[e, 1][[1]]]]]];

qtaimCIntsCaveman[z_List, xyz_List] := qtaimCIntsFromGeometry[z, xyz];
qtaimCIntsCaveman[z_List, xyz_List, charge_Integer, mult_Integer] :=
  qtaimCIntsFromGeometry[z, xyz, charge, mult];

End[];
EndPackage[];
