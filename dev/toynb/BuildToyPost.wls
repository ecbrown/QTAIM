#!/usr/bin/env wolframscript
(*
 * BuildToyPost.wls -- builds the draft Community post: reads the post source, evaluates every input cell in order in one
 * kernel, and saves the evaluated notebook. A message, a failed value or a local path in the saved file stops the build.
 *
 *   wolfram -noprompt -script BuildToyPost.wls ToyPost.wl <output.nb>
 *
 * The post source is a Wolfram package file with cell markers: (* ::Input:: *) is followed by code, every other style by
 * one comment holding the cell's text. In text, `name` is set as code and $expression$ as a formula.
 * SPDX-License-Identifier: MIT
 *)

Begin["ToyPostBuilder`"];

args = If[Length[$ScriptCommandLine] >= 2, Rest[$ScriptCommandLine],
   Replace[$CommandLine, {___, "-script", _, rest___} :> {rest}]];
SetSystemOptions["ParallelOptions" -> {"ParallelThreadNumber" -> 3, "MKLThreadNumber" -> 3}];

fail[msg_] := (WriteString["stderr", "FAIL: " <> msg <> "\n"]; Exit[1]);
If[Length[args] =!= 2, fail["usage: BuildToyPost.wls <post source> <output .nb>"]];
srcFile = ExpandFileName[args[[1]]];
nbOut = ExpandFileName[args[[2]]];
root = ExpandFileName[FileNameJoin[{DirectoryName[ExpandFileName[$InputFileName]], "..", ".."}]];
If[StringStartsQ[nbOut, root <> "/"] && !StringStartsQ[nbOut, FileNameJoin[{root, "build"}] <> "/"],
  fail["refusing to write the notebook inside the source tree: " <> nbOut]];

source = Import[srcFile, "Text", CharacterEncoding -> "UTF-8"];
pieces = StringCases[source,
   RegularExpression["(?ms)^\\(\\* ::([A-Za-z]+):: \\*\\)[ \\t]*\\n(.*?)(?=^\\(\\* ::[A-Za-z]+:: \\*\\)|\\z)"] :>
    {"$1", StringTrim["$2"]}];
If[pieces === {}, fail["no cells in " <> srcFile]];

(* text cells: one comment holding a paragraph *)
textOf[body_] := If[StringStartsQ[body, "(*"] && StringEndsQ[body, "*)"],
   StringReplace[StringTrim[StringTake[body, {3, -3}]], RegularExpression["\\s*\\n\\s*"] -> " "],
   fail["text cell is not a single comment: " <> StringTake[body, UpTo[60]]]];

(* a nabla or partial sign standing alone is written as a string in the source, and set without its quotes *)
operatorStrings = {"\"\[Del]\"", "\"\[PartialD]\""};
formulaBoxes[code_] := Module[{held},
   held = Block[{$Context = "Global`"}, ToExpression[code, InputForm, HoldForm]];
   If[held === $Failed, fail["formula does not parse: " <> code]];
   FormBox[ToBoxes[held, TraditionalForm] /. s_String /; MemberQ[operatorStrings, s] :> RuleCondition[StringTake[s, {2, -2}]],
    TraditionalForm]];

inline[text_] := Module[{parts},
   parts = StringSplit[text, {RegularExpression["`([^`]+)`"] :> codeSpan["$1"],
       RegularExpression["\\$([^$]+)\\$"] :> mathSpan["$1"]}];
   parts = parts /. {codeSpan[c_] :> StyleBox[c, FontFamily -> "Source Code Pro"],
       mathSpan[m_] :> Cell[BoxData[formulaBoxes[m]], "InlineFormula"]};
   If[parts === {text}, text, TextData[parts]]];

evaluate[held_, label_] :=Module[{msgs = {}, val},
   Internal`HandlerBlock[
     {"Message", Function[m, If[TrueQ[Last[m]], AppendTo[msgs, ToString[Extract[m, 1, HoldForm], InputForm]]]]},
     val = Block[{$Context = "Global`"}, ReleaseHold[held]]];
   If[msgs =!= {}, fail["message while evaluating input " <> label <> ": " <> StringRiffle[msgs, "; "]]];
   If[val === $Failed || val === $Aborted || !FreeQ[val, _Failure | _Missing],
     fail["input " <> label <> " evaluated to a failure: " <> ToString[Short[val, 3]]]];
   val];

(* plot annotation tags are numbered by the session: fix the number, so that a replay can reproduce the output *)
stable[boxes_] := boxes /. s_String /; StringContainsQ[s, "Tag$"] :>
     With[{r = StringReplace[s, RegularExpression["Tag\\$\\d+(#\\d+)?"] -> "Tag"]}, r /; True];

nInput = 0;
inputCell[code_] := Module[{held, outs = {}, val, n, inCell},
   If[StringContainsQ[code, RegularExpression["\\bPrint\\["]], fail["Print in an input cell: its output would be lost"]];
   n = ++nInput;
   held = Block[{$Context = "Global`"}, ToExpression[code, InputForm, Hold]];
   If[held === $Failed, fail["input " <> ToString[n] <> " does not parse"]];
   Do[
     val = evaluate[Extract[held, i, Hold], ToString[n]];
     If[val =!= Null,
       AppendTo[outs, Cell[BoxData[stable[ToBoxes[val, StandardForm]]], "Output", CellLabel -> "Out[" <> ToString[n] <> "]="]]],
     {i, Length[held]}];
   inCell = Cell[code, "Input", CellLabel -> "In[" <> ToString[n] <> "]:="];
   If[outs === {}, inCell, Cell[CellGroupData[Prepend[outs, inCell], Open]]]];

cellOf[{"Input", body_}] := inputCell[body];
cellOf[{"DisplayFormula", body_}] := Cell[BoxData[formulaBoxes[textOf[body]]], "DisplayFormula"];
cellOf[{style : ("Title" | "Subtitle" | "Section" | "Subsection" | "Text" | "Item"), body_}] :=
  Cell[inline[textOf[body]], style];
cellOf[{"Package", _}] := Nothing;  (* the package header of the source *)
cellOf[{style_, _}] := fail["unknown cell style " <> style];

cells = cellOf /@ pieces;
notebook = Notebook[cells, WindowSize -> {1000, 900}, StyleDefinitions -> "Default.nb"];
If[!DirectoryQ[DirectoryName[nbOut]], CreateDirectory[DirectoryName[nbOut], CreateIntermediateDirectories -> True]];
Export[nbOut, notebook, "NB"];
saved = Import[nbOut, "Text", CharacterEncoding -> "UTF-8"];
private = Select[{"/home/", "/Users/", "ecbrown", ".cache", "ToyPostBuilder`"}, StringContainsQ[saved, #] &];
If[private =!= {}, fail["the saved notebook contains " <> ToString[private]]];
WriteString["stdout", "WROTE " <> nbOut <> " (" <> ToString[nInput] <> " input cells, " <>
   ToString[FileByteCount[nbOut]] <> " bytes)\n"];
Exit[0];

End[];
