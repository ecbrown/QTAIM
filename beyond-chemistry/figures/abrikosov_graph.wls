(* Abrikosov vortex lattice of an Abelian-Higgs condensate: the molecular graph of rho = |phi|^2.
   Lowest-Landau-level solution, magnetic length 1, one flux quantum per cell of area 2 Pi,
   triangular lattice.  rho has 2 maxima (attractors), 3 saddles (bond critical points) and
   1 minimum (a vortex core, where phi = 0) per cell: 2 - 3 + 1 = 0 on the torus.
   Output: site/figures/std-model/abrikosov-graph.svg (and .png for inspection). *)
k = Sqrt[Pi Sqrt[3]]; a = 2 Pi/k;
psi[x_, y_] := Sum[Exp[I Pi n^2/2] Exp[I k n x - (y - k n)^2/2], {n, -6, 6}];
rho[x_?NumericQ, y_?NumericQ] := Abs[psi[x, y]]^2;
nn = Range[-6, 6];
sre = Total[Table[Cos[Pi n^2/2 + k n x] Exp[-(y - k n)^2/2], {n, nn}]];
sim = Total[Table[Sin[Pi n^2/2 + k n x] Exp[-(y - k n)^2/2], {n, nn}]];
fexpr = sre^2 + sim^2;
f = Function[{x, y}, Evaluate[fexpr]];
fnum[x_?NumericQ, y_?NumericQ] := f[x, y];
g = {D[fexpr, x], D[fexpr, y]}; H = D[fexpr, {{x, y}, 2}];
gf = Function[{x, y}, Evaluate[g]]; Hf = Function[{x, y}, Evaluate[H]];
xmax = 2 a; ymax = 2 k;
seeds = Flatten[Table[{x, y}, {x, 0, xmax, a/12}, {y, 0, ymax, k/12}], 1];
crit = {};
Do[
  sol = Quiet@Check[FindRoot[{gf[x, y][[1]] == 0, gf[x, y][[2]] == 0}, {x, s[[1]]}, {y, s[[2]]}, MaxIterations -> 40], $Failed];
  If[sol =!= $Failed,
    p = {x, y} /. sol;
    If[Norm[gf @@ p] < 10^-8 && 0 <= p[[1]] < xmax && 0 <= p[[2]] < ymax &&
       Min[Norm[p - #] & /@ crit /. {} -> {1}] > 0.02 || crit === {}, AppendTo[crit, p]]],
  {s, seeds}];
crit = DeleteDuplicates[crit, Norm[#1 - #2] < 0.02 &];
cls[p_] := Module[{ev = Eigenvalues[Hf @@ p]}, Which[ev[[1]] < 0 && ev[[2]] < 0, "max", ev[[1]] > 0 && ev[[2]] > 0, "min", True, "saddle"]];
types = cls /@ crit;
Print["cell counts (2x2 cells): ", Counts[types], "  expected max 8, saddle 12, min 4"];
maxs = Pick[crit, types, "max"]; sads = Pick[crit, types, "saddle"]; mins = Pick[crit, types, "min"];
flow[p0_, sgn_] := Module[{sol, tmax, n},
  sol = NDSolveValue[{X'[t] == sgn gf[X[t], Y[t]][[1]]/Max[Norm[gf[X[t], Y[t]]], 10^-6],
     Y'[t] == sgn gf[X[t], Y[t]][[2]]/Max[Norm[gf[X[t], Y[t]]], 10^-6], X[0] == p0[[1]], Y[0] == p0[[2]],
     WhenEvent[t > 0.15 && Norm[gf[X[t], Y[t]]] < 0.03, "StopIntegration"]},
    {X, Y}, {t, 0, 3}, MaxSteps -> 4000];
  tmax = sol[[1]]["Domain"][[1, 2]];
  Table[{sol[[1]][u], sol[[2]][u]}, {u, 0, tmax, tmax/60}]];
bond = {}; ias = {};
Do[
  {ev, evec} = Eigensystem[Hf @@ s]; (* ev ascending: negative first *)
  up = evec[[2]]; down = evec[[1]];
  Do[AppendTo[bond, flow[s + 0.01 sg up, 1]], {sg, {1, -1}}];
  Do[AppendTo[ias, flow[s + 0.01 sg down, -1]], {sg, {1, -1}}],
  {s, sads}];
clip = Rectangle[{0, 0}, {xmax, ymax}];
g = Show[
  ArrayPlot[Table[fnum[x, y], {y, 0, ymax, ymax/140}, {x, 0, xmax, xmax/160}], DataRange -> {{0, xmax}, {0, ymax}}, DataReversed -> True,
    ColorFunction -> (GrayLevel[1 - 0.55 #] &), Frame -> False, PlotRangePadding -> None, AspectRatio -> Automatic, ImageSize -> 640],
  Graphics[{
    {RGBColor[0.55, 0.55, 0.6], Dashing[{0.012, 0.01}], Thickness[0.0035], Line /@ ias},
    {RGBColor[0.1, 0.3, 0.2], Thickness[0.006], Line /@ bond},
    {RGBColor[0.11, 0.3, 0.85], Disk[#, 0.1] & /@ maxs},
    {RGBColor[0.86, 0.15, 0.15], EdgeForm[White], Rectangle[# - 0.075, # + 0.075] & /@ sads},
    {RGBColor[0.1, 0.5, 0.2], EdgeForm[White], Polygon[{# + {0, 0.12}, # + {-0.11, -0.07}, # + {0.11, -0.07}}] & /@ mins}}],
  PlotRange -> {{0, xmax}, {0, ymax}}];
SetDirectory[DirectoryName[$InputFileName]];
dir = FileNameJoin[{ParentDirectory[ParentDirectory[Directory[]]], "site", "figures", "std-model"}];
If[!DirectoryQ[dir], CreateDirectory[dir]];
Export[FileNameJoin[{dir, "abrikosov-graph.svg"}], g];
Export[FileNameJoin[{dir, "abrikosov-graph.png"}], g, ImageResolution -> 100];
Print["wrote ", dir];
