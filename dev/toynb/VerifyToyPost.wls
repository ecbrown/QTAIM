#!/usr/bin/env wolframscript
(*
 * VerifyToyPost.wls -- reopens the saved post and replays it in a fresh kernel: every input cell is evaluated in order,
 * and every output the notebook holds is compared with the output computed now. A message, a missing or extra output,
 * or any difference fails.
 *
 *   wolfram -noprompt -script VerifyToyPost.wls <notebook.nb>
 *
 * SPDX-License-Identifier: MIT
 *)

Begin["ToyPostVerifier`"];

args = If[Length[$ScriptCommandLine] >= 2, Rest[$ScriptCommandLine],
   Replace[$CommandLine, {___, "-script", _, rest___} :> {rest}]];
SetSystemOptions["ParallelOptions" -> {"ParallelThreadNumber" -> 3, "MKLThreadNumber" -> 3}];
SetDirectory[$TemporaryDirectory];

fail[msg_] := (WriteString["stderr", "FAIL: " <> msg <> "\n"]; Exit[1]);
If[Length[args] =!= 1, fail["usage: VerifyToyPost.wls <notebook .nb>"]];
nbPath = ExpandFileName[args[[1]]];
If[!FileExistsQ[nbPath], fail["no notebook " <> nbPath]];

nb = Get[nbPath];
If[Head[nb] =!= Notebook, fail["not a notebook expression: " <> nbPath]];
If[!FreeQ[nb, ErrorBox] || !FreeQ[nb, Cell[_, "Message", ___]], fail["an error box or a message cell is saved"]];
text = Import[nbPath, "Text", CharacterEncoding -> "UTF-8"];
If[StringContainsQ[text, "/home/"] || StringContainsQ[text, "/Users/"], fail["a local path is saved in the notebook"]];

(* large arrays are saved as CompressedData: expand them on both sides before comparing *)
expand[boxes_] := boxes /. HoldPattern[CompressedData[s_String]] :> With[{v = Uncompress[s]}, v /; True];
(* as the builder does: plot annotation tags are numbered by the session *)
stable[boxes_] := boxes /. s_String /; StringContainsQ[s, "Tag$"] :>
     With[{r = StringReplace[s, RegularExpression["Tag\\$\\d+(#\\d+)?"] -> "Tag"]}, r /; True];

(* the inputs in order, each with the outputs saved beside it *)
collect[Cell[CellGroupData[cells_List, _], ___]] := Module[{first = First[cells]},
   If[MatchQ[first, Cell[_, "Input", ___]],
     Sow[{First[first], Cases[Rest[cells], Cell[BoxData[b_], "Output", ___] :> b]}];
     If[!AllTrue[Rest[cells], MatchQ[#, Cell[_, "Output", ___]] &], fail["unexpected cell in an input group"]],
     Scan[collect, cells]]];
collect[Cell[code_, "Input", ___]] := Sow[{code, {}}];
collect[Cell[_, "Output", ___]] := fail["an output without its input"];
collect[Cell[__]] := Null;
inputs = Reap[Scan[collect, First[nb]]][[2]];
If[inputs === {}, fail["no input cells"]];
inputs = First[inputs];

freshAll = {}; savedAll = {}; where = {};
Do[
  {code, saved} = inputs[[k]];
  If[!StringQ[code], fail["input " <> ToString[k] <> " is not stored as text"]];
  held = Block[{$Context = "Global`"}, ToExpression[code, InputForm, Hold]];
  If[held === $Failed, fail["input " <> ToString[k] <> " does not parse"]];
  fresh = {};
  Do[
    msgs = {};
    Internal`HandlerBlock[
      {"Message", Function[m, If[TrueQ[Last[m]], AppendTo[msgs, ToString[Extract[m, 1, HoldForm], InputForm]]]]},
      val = Block[{$Context = "Global`"}, ReleaseHold[Extract[held, i, Hold]]]];
    If[msgs =!= {}, fail["message while replaying input " <> ToString[k] <> ": " <> StringRiffle[msgs, "; "]]];
    If[val === $Failed || val === $Aborted || !FreeQ[val, _Failure | _Missing], fail["input " <> ToString[k] <> " failed"]];
    If[val =!= Null, AppendTo[fresh, stable[ToBoxes[val, StandardForm]]]],
    {i, Length[held]}];
  If[Length[fresh] =!= Length[saved],
    fail["input " <> ToString[k] <> ": " <> ToString[Length[saved]] <> " saved outputs, " <> ToString[Length[fresh]] <> " now"]];
  freshAll = Join[freshAll, fresh]; savedAll = Join[savedAll, saved];
  where = Join[where, Table[{k, i}, {i, Length[fresh]}]],
  {k, Length[inputs]}];

(* the replayed outputs go through the same export as the saved ones, then both are read back and compared *)
tmp = FileNameJoin[{$TemporaryDirectory, "toypost-replay-" <> ToString[$ProcessID] <> ".nb"}];
Export[tmp, Notebook[Cell[BoxData[#], "Output"] & /@ freshAll], "NB"];
again = Cases[First[Get[tmp]], Cell[BoxData[b_], "Output", ___] :> b];
DeleteFile[tmp];
If[Length[again] =!= Length[savedAll], fail["could not read back the replayed outputs"]];
Do[
  now = expand[again[[n]]]; was = expand[savedAll[[n]]];
  If[now =!= was,
    a = ToString[now, InputForm]; b = ToString[was, InputForm];
    p = LengthWhile[Transpose[PadRight[Characters /@ {a, b}, {2, Max[StringLength /@ {a, b}]}, " "]], SameQ @@ # &];
    fail["input " <> ToString[where[[n, 1]]] <> ", output " <> ToString[where[[n, 2]]] <> " differs from the saved one at character " <>
      ToString[p] <> ": now ..." <> StringTake[a, {Max[1, p - 80], UpTo[p + 80]}] <> "... saved ..." <>
      StringTake[b, {Max[1, p - 80], UpTo[p + 80]}] <> "..."]],
  {n, Length[savedAll]}];
nOutputs = Length[savedAll];

WriteString["stdout", "PASS: replayed " <> ToString[Length[inputs]] <> " input cells in a fresh kernel; " <>
   ToString[nOutputs] <> " saved outputs reproduced exactly; no messages\n"];
Exit[0];

End[];
