(* 3D view of the Abelian-Higgs vortex lattice: the critical points of the cross section become critical lines.
   Same model and critical-point search as abrikosov_graph.wls (kept in step by hand).  Writes site/assets/std-model/critical-lines-3d.png. *)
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

h = 3.2;
wall[line_, col_, op_] := {EdgeForm[None], col, Opacity[op],
   Table[Polygon[{{line[[i, 1]], line[[i, 2]], 0}, {line[[i + 1, 1]], line[[i + 1, 2]], 0},
       {line[[i + 1, 1]], line[[i + 1, 2]], h}, {line[[i, 1]], line[[i, 2]], h}}], {i, Length[line] - 1}]};
vline[p_, col_, r_] := {col, Tube[{{p[[1]], p[[2]], 0}, {p[[1]], p[[2]], h}}, r]};
dens = Rasterize[ArrayPlot[Table[f[x, y], {y, 0, ymax, ymax/140}, {x, 0, xmax, xmax/160}], DataReversed -> True,
    ColorFunction -> (GrayLevel[1 - 0.55 #] &), Frame -> False, PlotRangePadding -> None], RasterSize -> 700];
base = {Texture[dens], EdgeForm[None], Opacity[0.9], Polygon[{{0, 0, 0}, {xmax, 0, 0}, {xmax, ymax, 0}, {0, ymax, 0}},
    VertexTextureCoordinates -> {{0, 0}, {1, 0}, {1, 1}, {0, 1}}]};
scene = Join[{base},
  wall[#, GrayLevel[0.35], 0.13] & /@ ias,
  wall[#, RGBColor[0.1, 0.45, 0.25], 0.18] & /@ bond,
  vline[#, RGBColor[0.11, 0.3, 0.85], 0.055] & /@ maxs,
  vline[#, RGBColor[0.86, 0.15, 0.15], 0.045] & /@ sads,
  vline[#, RGBColor[0.1, 0.55, 0.2], 0.045] & /@ mins];
view[vp_] := Graphics3D[scene, ViewPoint -> vp, Boxed -> False, Axes -> False, Lighting -> "Neutral", ImageSize -> 520,
   PlotRange -> {{0, xmax}, {0, ymax}, {0, h}}, BoxRatios -> {xmax, ymax, 1.6 h}, SphericalRegion -> True];
g = GraphicsRow[{view[{1.6, -2.6, 1.3}], view[{-0.6, -3.0, 2.4}]}, ImageSize -> 1040, Spacings -> 10];
SetDirectory[DirectoryName[$InputFileName]];
dir = FileNameJoin[{ParentDirectory[ParentDirectory[Directory[]]], "site", "figures", "std-model"}];
Export[FileNameJoin[{ParentDirectory[dir], "..", "assets", "std-model", "critical-lines-3d.png"} // Identity], g, ImageResolution -> 110];
Print["wrote critical-lines-3d.png"];
