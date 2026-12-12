(* Spacetime critical points of a model density.  Two panels, 1 space dimension plus time.
   A: rho(x,t) = exp(-(x+a)^2/2) + B exp(-(x-a)^2/2), a(t) = a0 - c t, B < 1.
      Curves: points with d rho/dx = 0 at each t.  Maxima (blue) are attractors, the minimum (red) is the bond
      critical point.  At the fold the smaller attractor and the bond critical point annihilate: a point of the
      critical set where d rho/dx = d^2 rho/dx^2 = 0 (a catastrophe).
   B: rho(x,t) = A(t) exp(-x^2/2), A(t) = 1 + 0.4 sin(2 Pi t).  The four-gradient (d_x, d_t) vanishes only at
      x = 0 when A'(t) = 0: isolated events on the attractor worldline, alternately a spacetime maximum
      (A maximal) and a spacetime saddle (A minimal).
   Output: site/figures/std-model/spacetime-graph.svg and .png. *)
a0 = 2.4; c = 2.0; Bamp = 0.6;
aa[t_] := a0 - c t;
rho[x_, t_] := Exp[-(x + aa[t])^2/2] + Bamp Exp[-(x - aa[t])^2/2];
drx[x_, t_] = D[rho[x, t], x]; d2x[x_, t_] = D[rho[x, t], {x, 2}];
tmin = 0; tmax = 1.0;
pts = {};
Do[
  roots = DeleteDuplicates[Select[Table[x /. Quiet@Check[FindRoot[drx[x, t] == 0, {x, s}], {x -> 99}], {s, -4, 4, 0.25}], -5 < # < 5 && Abs[drx[#, t]] < 10^-9 &], Abs[#1 - #2] < 10^-4 &];
  Do[AppendTo[pts, {r, t, If[d2x[r, t] < 0, "max", "min"]}], {r, roots}],
  {t, tmin, tmax, 0.004}];
fold = Quiet@FindRoot[{drx[x, t] == 0, d2x[x, t] == 0}, {x, 0.8}, {t, 0.7}];
Print["fold (x,t) = ", {x, t} /. fold, "  a = ", aa[t /. fold]];
xf = x /. fold; tf = t /. fold;
panelA = Show[
  ArrayPlot[Table[rho[x, t], {t, tmin, tmax, (tmax - tmin)/120}, {x, -4, 4, 8/160}], DataRange -> {{-4, 4}, {tmin, tmax}},
    DataReversed -> True, ColorFunction -> (GrayLevel[1 - 0.55 #] &), Frame -> True, FrameLabel -> {"t", "x"},
    AspectRatio -> 1.05, PlotRangePadding -> None, ImageSize -> 330],
  Graphics[{
    {RGBColor[0.11, 0.3, 0.85], PointSize[0.006], Point[{#[[1]], #[[2]]} & /@ Select[pts, #[[3]] == "max" &]]},
    {RGBColor[0.86, 0.15, 0.15], PointSize[0.006], Point[{#[[1]], #[[2]]} & /@ Select[pts, #[[3]] == "min" &]]},
    {Black, EdgeForm[White], Polygon[{{xf - 0.14, tf}, {xf, tf + 0.035}, {xf + 0.14, tf}, {xf, tf - 0.035}}]},
    Text[Style["fold", 11], {xf - 0.25, tf + 0.06}, {1, 0}]}],
  PlotRange -> {{-4, 4}, {tmin, tmax}}];
Aamp[t_] := 1 + 0.4 Sin[2 Pi t];
rho2[x_, t_] := Aamp[t] Exp[-x^2/2];
tev = Table[{t0, If[Aamp''[t0] < 0, "max", "saddle"]}, {t0, {1/4, 3/4}}];
Print["B: events ", tev, "  (A'' <0 -> spacetime maximum, >0 -> spacetime saddle)"];
panelB = Show[
  ArrayPlot[Table[rho2[x, t], {t, 0, 1.5, 1.5/150}, {x, -3, 3, 6/160}], DataRange -> {{-3, 3}, {0, 1.5}}, DataReversed -> True,
    ColorFunction -> (GrayLevel[1 - 0.55 #] &), Frame -> True, FrameLabel -> {"t", "x"}, AspectRatio -> 1.05,
    PlotRangePadding -> None, ImageSize -> 330],
  Graphics[{{RGBColor[0.1, 0.3, 0.2], Thickness[0.004], Line[{{0, 0}, {0, 1.5}}]},
    Table[{If[Aamp''[t0] < 0, RGBColor[0.11, 0.3, 0.85], RGBColor[0.55, 0.2, 0.7]], EdgeForm[White],
      If[Aamp''[t0] < 0, Disk[{0, t0}, {0.12, 0.03}], Rectangle[{-0.12, t0 - 0.025}, {0.12, t0 + 0.025}]]}, {t0, {1/4, 3/4, 5/4}}]}],
  PlotRange -> {{-3, 3}, {0, 1.5}}];
(* t = 5/4 is a maximum of A again (Aamp'' < 0) *)
g = GraphicsRow[{panelA, panelB}, ImageSize -> 700, Spacings -> 20];
SetDirectory[DirectoryName[$InputFileName]];
dir = FileNameJoin[{ParentDirectory[ParentDirectory[Directory[]]], "site", "figures", "std-model"}];
Export[FileNameJoin[{dir, "spacetime-graph.svg"}], g];
Export[FileNameJoin[{dir, "spacetime-graph.png"}], g, ImageResolution -> 110];
Print["wrote ", dir];
