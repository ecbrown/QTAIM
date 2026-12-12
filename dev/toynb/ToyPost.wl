(* ::Package:: *)
(*
 * ToyPost.wl -- source of a draft Wolfram Community post on the toy model. BuildToyPost.wls evaluates it into a
 * notebook. Plain Wolfram Language: nothing outside the notebook is needed. SPDX-License-Identifier: MIT
 *)

(* ::Title:: *)
(*A toy electron density with exact atomic surfaces, for testing QTAIM integration*)

(* ::Text:: *)
(*In the quantum theory of atoms in molecules (QTAIM) an atom is a region of space cut out of the electron density, and an atomic property is an integral over that region. A numerical method has to find the boundary of each region and then integrate over it, so it helps to have densities for which both are known exactly. This notebook builds such a density in plain Wolfram Language, from two functions on two centres, and uses it to examine critical points, zero-flux surfaces, atomic basins, a very small change of atomic properties with an exact answer, derivatives up to sixth order, and a few settings such as external fields. Results appear only in the outputs, and the text points to the cell that computes each of them. No packages or external files are needed.*)

(* ::Section:: *)
(*What this toy is, and what it is not*)

(* ::Item:: *)
(*It is a density written down in closed form, with settings (the weights of the two centres, external fields, a time-dependent deformation) that change it.*)

(* ::Item:: *)
(*It is not a solution of the Schrödinger or Dirac equation, for H2+ or for anything else. No energy is computed, and nothing below is a property of a real molecule.*)

(* ::Item:: *)
(*Its use is as a test: some of its atomic quantities have exact answers against which numerical methods can be measured.*)

(* ::Section:: *)
(*QTAIM in a few lines*)

(* ::Text:: *)
(*Take a density $Subscript[J, 0]$. Its critical points are where its gradient vanishes, and the signs of the three eigenvalues of the Hessian there classify them: a maximum, also called an attractor (all three negative), a bond critical point (two negative, one positive), a ring critical point (one negative, two positive) and a cage critical point (all positive). The basin of an attractor is the set of points whose path of steepest ascent ends at it. Neighbouring basins are separated by surfaces on which the gradient has no normal component, $CenterDot[n, \[Del] Subscript[J, 0]] == 0$ (zero-flux surfaces). In QTAIM an atom is the basin of a nucleus together with the nucleus, and an atomic property is an integral over it, for example the population $Subscript[N, A]$, the integral of $Subscript[J, 0]$ over basin A. The standard reference is R. F. W. Bader, Atoms in Molecules: A Quantum Theory (1990).*)

(* ::Section:: *)
(*Which parts are orthodox QTAIM, and which go beyond it*)

(* ::Text:: *)
(*The definitions used below are those of orthodox QTAIM (Bader 1990): the critical points of a density and their classification, the surfaces of zero flux of its gradient, the atomic basins they bound, and atomic populations and moments as integrals over the basins. They are applied unchanged, also when fields or motion are switched on.*)

(* ::Text:: *)
(*What goes beyond it:*)

(* ::Item:: *)
(*The density is written down, not computed from a wave equation, so its basins belong to a model function, not to atoms of a molecule.*)

(* ::Item:: *)
(*The density is built from a four-component form whose small component follows from the large one by restricted kinetic balance; Bader's book develops the theory for nonrelativistic densities, and for a four-component electron, bounding atoms by zero flux of the density is a convention, which the first-order Dirac Lagrangian does not derive.*)

(* ::Item:: *)
(*With Slater functions and a finite speed of light the density has no single value at a point nucleus (shown towards the end), so the nuclear maximum of the nonrelativistic picture needs care there.*)

(* ::Section:: *)
(*The model*)

(* ::Text:: *)
(*Hartree atomic units are used, and the electron has charge -1. Two centres, A and B, carry one radial function each, with weights $Subscript[w, A]$ and $Subscript[w, B]$ and a common two-component spinor $\[Chi]$. The large component of the wave function is*)

(* ::DisplayFormula:: *)
(*Subscript[\[Psi], L] == (Subscript[w, A] Subscript[f, A] + Subscript[w, B] Subscript[f, B]) \[Chi]*)

(* ::Text:: *)
(*with Gaussian functions $E^(-\[Alpha] Abs[r - Subscript[R, X]]^2)$ or Slater functions $E^(-\[Zeta] Abs[r - Subscript[R, X]])$ at the centre X. The small component is generated from the large one by restricted kinetic balance, with $\[Pi] == -I "\[Del]" + a$, where a is the vector potential divided by the speed of light c (zero unless a magnetic field is switched on):*)

(* ::DisplayFormula:: *)
(*Subscript[\[Psi], S] == CenterDot[\[Sigma], \[Pi]] Subscript[\[Psi], L]/(2 c)*)

(* ::Text:: *)
(*The density studied here is*)

(* ::DisplayFormula:: *)
(*Subscript[J, 0] == (Abs[Subscript[\[Psi], L]]^2 + Abs[Subscript[\[Psi], S]]^2)/\[ScriptCapitalN]*)

(* ::Text:: *)
(*where the normalisation $\[ScriptCapitalN]$ makes it integrate to one. The number current, used in a later section, is*)

(* ::DisplayFormula:: *)
(*j == Re[SuperDagger[Subscript[\[Psi], L]] \[Sigma] CenterDot[\[Sigma], \[Pi]] Subscript[\[Psi], L]]/\[ScriptCapitalN]*)

(* ::Text:: *)
(*Physical constants come from Wolfram's built-in database, shown with the precision it gives them. The computations take their nearest double-precision numbers as exact.*)

(* ::Input:: *)
constant[quantity_] := QuantityMagnitude[UnitConvert[quantity, "PureUnities"], "PureUnities"];
database = {1/constant[Quantity["FineStructureConstant"]], Abs[constant[Quantity["ElectronGFactor"]]],
   constant[Quantity["ProtonMass"]/Quantity["ElectronMass"]],
   constant[Quantity["ProtonMagneticMoment"]/Quantity["NuclearMagneton"]]};
{cLight, gElectron, protonMass, protonMoment} = SetPrecision[N[database], Infinity];
Grid[Transpose[{{"speed of light c", "electron |g|", "proton mass / electron mass", "proton moment, nuclear magnetons"},
   database}], Frame -> All, Alignment -> Left]

(* ::Text:: *)
(*A state is a set of settings. The next cell writes the four components exactly as defined above, with Pauli matrices and symbolic differentiation. All symbols are real, so complex conjugation just replaces i by -i.*)

(* ::Input:: *)
position = {x, y, z};
state[kind_, weights_, settings___] := Association["kind" -> kind, "exponent" -> 1, "separation" -> 2,
   "axis" -> {0, 0, 1}, "middle" -> {0, 0, 0}, "weights" -> weights, "spinor" -> {1, 0}, "c" -> cLight,
   "field" -> {0, 0, 0}, "polarise" -> 0, "transfer" -> 0, "b" -> {0, 0, 0}, "origin" -> {0, 0, 0}, settings];
centres[s_] := Table[s["middle"] + side s["separation"]/2 s["axis"], {side, {-1, 1}}];
vectorPotential[s_, r_] := Cross[s["b"], r - s["origin"]]/2;
radialFunction[s_, centre_] := With[{d2 = (position - centre) . (position - centre)},
   If[s["kind"] === "Gaussian", Exp[-s["exponent"] d2], Exp[-s["exponent"] Sqrt[d2]]]];
(* each centre's function, with the factors of a static electric field and the London phase of a magnetic field *)
centreTerm[s_, w_, centre_] := w radialFunction[s, centre] *
   Exp[-s["polarise"] s["field"] . (position - centre) - s["transfer"] s["field"] . (centre - s["middle"])] *
   Exp[-I vectorPotential[s, centre] . position];
largeComponent[s_] := Total[MapThread[centreTerm[s, #1, #2] &, {s["weights"], centres[s]}]] s["spinor"];
sigmaPi[s_, psi_] := Sum[PauliMatrix[i] . (-I D[psi, position[[i]]] + vectorPotential[s, position][[i]] psi), {i, 3}];
components[s_] := With[{large = largeComponent[s]},
   Join[large, If[s["c"] === Infinity, {0, 0}, sigmaPi[s, large]/(2 s["c"])]]];
conjugate[expression_] := expression /. Complex[re_, im_] :> Complex[re, -im];
densityExpression[s_] := With[{psi = components[s]}, conjugate[psi] . psi];
currentExpression[s_] := With[{large = largeComponent[s]}, With[{small = sigmaPi[s, large]},
    Table[(conjugate[large] . PauliMatrix[i] . small + conjugate[small] . PauliMatrix[i] . large)/2, {i, 3}]]];

(* ::Text:: *)
(*The next cell turns expressions into fast numerical functions of lists of points. It also normalises: Gaussian states by Gauss-Hermite quadrature, point-nucleus Slater states without fields and with c = ∞ by the closed-form overlap of two 1s functions. The Gauss rules are built from the eigenvalues of their Jacobi matrices.*)

(* ::Input:: *)
atPoints[expression_] := With[{shape = If[ListQ[expression], Dimensions[expression], {}],
    f = Function @@ {position, N[Flatten[{expression}]]}},
   Function[points, With[{n = Length[points]},
     ArrayReshape[Transpose[Re[If[ListQ[#], #, ConstantArray[#, n]] & /@ (f @@ Transpose[points])]],
      Prepend[shape, n]]]]];
(* nodes: eigenvalues of the Jacobi matrix; weights: the Christoffel numbers, accurate also where they are tiny *)
gaussRule[family_, n_] := gaussRule[family, n] = Module[{b, nodes, p, previous, next, sum},
    b = If[family === "Legendre", Table[k/Sqrt[4. k^2 - 1], {k, n - 1}], Sqrt[Range[n - 1]/2.]];
    nodes = Sort[Eigenvalues[Normal[SparseArray[{Band[{1, 2}] -> b, Band[{2, 1}] -> b}, {n, n}]]]];
    p = ConstantArray[1/Sqrt[If[family === "Legendre", 2., Sqrt[N[Pi]]]], n];
    previous = 0 p; sum = p^2;
    Do[next = (nodes p - If[k > 1, b[[k - 1]], 0] previous)/b[[k]]; previous = p; p = next; sum += p^2, {k, n - 1}];
    {nodes, 1/sum}];
spaceIntegral[expression_, s_] := Module[{t, w, nodes, scale = N[1/Sqrt[2 s["exponent"]]]},
   {t, w} = gaussRule["Hermite", 40];
   nodes = Tuples[t, 3];
   scale^3 Total[Flatten[Outer[Times, w, w, w]] Exp[Total[nodes^2, {2}]] *
      atPoints[expression][(N[s["middle"]] + scale #) & /@ nodes], Method -> "CompensatedSummation"]];
overlap1s[s_] := With[{q = s["exponent"] s["separation"]}, Exp[-q] (1 + q + q^2/3)];
slaterNorm[s_] := With[{wa = s["weights"][[1]], wb = s["weights"][[2]]},
   Pi/s["exponent"]^3 (wa^2 + wb^2 + 2 wa wb overlap1s[s])];
normalisation[s_] := If[s["kind"] === "Gaussian", spaceIntegral[densityExpression[s], s], slaterNorm[s]];
model[s_] := Module[{n = normalisation[s], J, g},
   J = densityExpression[s]/n;
   g = D[J, {position}];
   <|"state" -> s, "N" -> n, "J" -> atPoints[J], "gradient" -> atPoints[g],
    "hessian" -> atPoints[D[g, {position}]]|>];

(* ::Section:: *)
(*Two test states*)

(* ::Text:: *)
(*Two states are used from here on: a Gaussian pair with unequal weights and a finite speed of light (four components), and a Slater pair with unequal weights, point nuclei and c = ∞, the nonrelativistic limit. Their axis is deliberately tilted against the coordinate axes.*)

(* ::Input:: *)
tilt = {"axis" -> {1, 2, 2}/3, "middle" -> {1/10, -1/5, 3/10}};
gaussPair = state["Gaussian", {1, 3/5}, Sequence @@ tilt];
slaterPair = state["Slater", {1, 3/5}, Sequence @@ tilt, "c" -> Infinity];
gauss = model[gaussPair];
slater = model[slaterPair];
{"normalisation, Gaussian pair" -> gauss["N"], "normalisation, Slater pair" -> N[slater["N"]]}

(* ::Text:: *)
(*Both states are symmetric about their axis, so coordinates u (along the axis, from the middle) and v (away from it) describe them. The next cell defines these coordinates and the composite Gauss quadratures used later, then checks the symmetry at points turned about the axis, and the Slater normalisation by quadrature in prolate spheroidal coordinates.*)

(* ::Input:: *)
frame[s_] := With[{a = s["axis"]},
   With[{p = If[a === {0, 0, 1}, {1, 0, 0}, Normalize[Cross[a, {0, 0, 1}]]]}, {a, p, Cross[a, p]}]];
meridianPoints[s_, uv_] := With[{f = N[frame[s]]}, (N[s["middle"]] + #[[1]] f[[1]] + #[[2]] f[[2]]) & /@ uv];
turned[s_, u_, v_, phi_] := With[{f = N[frame[s]]},
   N[s["middle"]] + u f[[1]] + v (Cos[phi] f[[2]] + Sin[phi] f[[3]])];
panels[edges_, order_] := Module[{t, w, pairs = Partition[edges, 2, 1]},
   {t, w} = gaussRule["Legendre", order];
   {Flatten[Table[(p[[1]] + p[[2]])/2 + (p[[2]] - p[[1]])/2 t, {p, pairs}]],
    Flatten[Table[(p[[2]] - p[[1]])/2 w, {p, pairs}]]}];
(* the integrals of f, f u and f v^2 from weighted samples *)
moments[weights_, values_, uv_] := Total[weights values #, Method -> "CompensatedSummation"] & /@
   {1, uv[[All, 1]], uv[[All, 2]]^2};
(* between two planes u = const, for an f symmetric about the axis *)
cylindrical[f_, s_, {uLow_, uHigh_}, order_] := Module[{u, wu, v, wv, uv},
   {u, wu} = panels[Subdivide[uLow, uHigh, 10], order];
   {v, wv} = panels[Subdivide[0., 8., 8], order];
   uv = Tuples[{u, v}];
   moments[2 Pi uv[[All, 2]] Flatten[Outer[Times, wu, wv]], f[meridianPoints[s, uv]], uv]];
(* over a range of eta = (rA - rB)/R, in prolate spheroidal coordinates about the two nuclei *)
radialEdges = {0, 0.5, 1.5, 3, 6, 10, 15, 21, 28};  (* for xi - 1 *)
spheroidal[f_, s_, {etaLow_, etaHigh_}, order_] := Module[{t, wt, e, we, xi, eta, uv, d = N[s["separation"]/2]},
   {t, wt} = panels[radialEdges, order];
   {e, we} = panels[Subdivide[etaLow, etaHigh, 2], order];
   {xi, eta} = Transpose[Tuples[{1 + t, e}]];
   uv = Transpose[{d xi eta, d Sqrt[(xi^2 - 1) (1 - eta^2)]}];
   moments[2 Pi d^3 (xi^2 - eta^2) Flatten[Outer[Times, wt, we]], f[meridianPoints[s, uv]], uv]];
symmetryError[m_] := Max[Table[
    With[{values = m["J"][Table[turned[m["state"], u, v, phi], {phi, 0., 6., 1.}]]},
     (Max[values] - Min[values])/Mean[values]], {u, {-1.3, 0.2, 0.9}}, {v, {0.3, 1.1}}]];
Grid[{{"Gaussian pair: largest relative variation around the axis", symmetryError[gauss]},
  {"Slater pair: largest relative variation around the axis", symmetryError[slater]},
  {"Slater pair: integral of J0 minus 1", spheroidal[slater["J"], slaterPair, {-1., 1.}, 24][[1]] - 1}},
 Frame -> All, Alignment -> Left]

(* ::Text:: *)
(*A first look at the two densities in a plane through the axis: filled contours of the logarithm of J0 and the paths of its gradient.*)

(* ::Input:: *)
colorA = RGBColor[0.17, 0.42, 0.69];
colorB = RGBColor[0.93, 0.51, 0.12];
colorSurface = RGBColor[0.55, 0.05, 0.45];
warm = ColorData["SunsetColors"][0.12 + 0.66 #] &;
uRange = Range[-2.975, 2.975, 0.05];
vRange = Range[-2.375, 2.375, 0.05];
meridianGrid = Flatten[Table[{u, v}, {v, vRange}, {u, uRange}], 1];
dataRange = {MinMax[uRange], MinMax[vRange]};
onGrid[values_] := ArrayReshape[values, {Length[vRange], Length[uRange]}];
(* a coarser grid for the contour maps *)
mapU = Range[-2.96, 2.96, 0.08];
mapV = Range[-2.36, 2.36, 0.08];
mapGrid = Flatten[Table[{u, v}, {v, mapV}, {u, mapU}], 1];
nuclei[s_] := {PointSize[0.025], Black, Point[{{-s["separation"]/2, 0}, {s["separation"]/2, 0}}]};
(* J: the values on mapGrid *)
densityMap[J_] := ListContourPlot[ArrayReshape[Log10[J], {Length[mapV], Length[mapU]}],
   DataRange -> {MinMax[mapU], MinMax[mapV]}, Contours -> Range[-6, -0.25, 0.25],
   ContourStyle -> Directive[GrayLevel[0.15], Opacity[0.3]], ColorFunction -> warm, PlotRange -> All,
   AspectRatio -> Automatic, FrameLabel -> {"u (bohr)", "v (bohr)"}];
streamGrid = Flatten[Table[{u, v}, {v, -2.35, 2.35, 0.1}, {u, -2.95, 2.95, 0.1}], 1];
gradientPicture[m_, title_] := Module[{s = m["state"], g},
   g = m["gradient"][meridianPoints[s, streamGrid]] . Transpose[N[frame[s][[1 ;; 2]]]];  (* along u and v *)
   Show[densityMap[m["J"][meridianPoints[s, mapGrid]]],
    ListStreamPlot[Transpose[{streamGrid, g}], StreamStyle -> Directive[White, Opacity[0.9]],
     StreamColorFunction -> None, StreamPoints -> Fine],
    Graphics[nuclei[s]], PlotLabel -> title, ImageSize -> 460]];
GraphicsRow[{gradientPicture[gauss, "Gaussian pair: log10 J0"], gradientPicture[slater, "Slater pair: log10 J0"]},
 ImageSize -> 960]

(* ::Section:: *)
(*Critical points*)

(* ::Text:: *)
(*Newton's method on the equation gradient = 0 finds stationary points from seeds at the nuclei and the middle. At a point nucleus the Slater density has a cusp, where the gradient is not defined; the cusp is a maximum if J0 falls in every direction from it, which the cell checks in a set of directions on a small sphere around each nucleus.*)

(* ::Input:: *)
newton[m_, start_] := NestWhile[
   Function[p, p - LinearSolve[m["hessian"][{p}][[1]], m["gradient"][{p}][[1]]]],
   N[start], Norm[#2 - #1] > 10.^-13 &, 2, 60];
(* {u, v} of a point *)
axialCoordinates[s_, p_] := With[{r = p - N[s["middle"]], a = N[s["axis"]]}, {r . a, Norm[r - (r . a) a]}];
criticalPoint[m_, p_] := With[{h = m["hessian"][{p}][[1]]},
   With[{values = Sort[Eigenvalues[(h + Transpose[h])/2]]},
    <|"type" -> Switch[Total[Sign[values]], -3, "maximum", -1, "bond point", 1, "ring point", 3, "cage point"],
     "point" -> p, "eigenvalues" -> values|>]];
cuspPoint[m_, centre_] := With[{X = N[centre],
    directions = N[Normalize /@ DeleteCases[Tuples[{-1, 0, 1}, 3], {0, 0, 0}]]},
   With[{change = m["J"][(X + 10^-4 #) & /@ directions] - m["J"][{X}][[1]]},
    <|"type" -> If[Max[change] < 0, "maximum (cusp)", "not a maximum"], "point" -> X, "eigenvalues" -> "none"|>]];
gaussPoints = criticalPoint[gauss, newton[gauss, #]] & /@ Append[centres[gaussPair], gaussPair["middle"]];
slaterPoints = Append[cuspPoint[slater, #] & /@ centres[slaterPair],
   criticalPoint[slater, newton[slater, slaterPair["middle"]]]];
criticalTable[m_, list_] := Grid[Prepend[
    Table[With[{c = axialCoordinates[m["state"], p["point"]]},
      {p["type"], NumberForm[c[[1]], 12], ScientificForm[c[[2]], 2], NumberForm[m["J"][{p["point"]}][[1]], 8],
       If[ListQ[p["eigenvalues"]], NumberForm[p["eigenvalues"], 4], p["eigenvalues"]]}], {p, list}],
    {"type", "u", "v (distance from the axis)", "J0", "Hessian eigenvalues"}], Frame -> All, Alignment -> Left];
Column[{"Gaussian pair", criticalTable[gauss, gaussPoints], "Slater pair", criticalTable[slater, slaterPoints]},
 Spacings -> 1]

(* ::Text:: *)
(*For a density that falls to zero far away, the numbers of maxima n, bond points b, ring points r and cage points c satisfy the Poincaré-Hopf relation $n - b + r - c == 1$:*)

(* ::Input:: *)
poincareHopf[list_] := Module[{n, b, r, c, types = #["type"] & /@ list},
   n = Count[types, "maximum" | "maximum (cusp)"];
   {b, r, c} = Count[types, #] & /@ {"bond point", "ring point", "cage point"};
   {"n, b, r, c" -> {n, b, r, c}, "n - b + r - c" -> n - b + r - c}];
{"Gaussian pair" -> poincareHopf[gaussPoints], "Slater pair" -> poincareHopf[slaterPoints]}

(* ::Section:: *)
(*The interatomic surface is known exactly*)

(* ::Subsection:: *)
(*Gaussian pair*)

(* ::Text:: *)
(*Write $d == R/2$, $\[Kappa] == 1/(4 c^2)$ and $g[u] == Subscript[w, A] E^(-\[Alpha] (u + d)^2) + Subscript[w, B] E^(-\[Alpha] (u - d)^2)$. The next cell derives from the four-component definition a closed form of $\[ScriptCapitalN] Subscript[J, 0]$ and of its derivatives along and away from the axis (here the axis is z, and v² = x² + y²). All three differences simplify to zero.*)

(* ::Input:: *)
Module[{al, d, kap, wa, wb, g, psi, comps, full, closed, v2},
 g = Function[t, wa Exp[-al (t + d)^2] + wb Exp[-al (t - d)^2]];
 psi = (wa Exp[-al (x^2 + y^2 + (z + d)^2)] + wb Exp[-al (x^2 + y^2 + (z - d)^2)]) {1, 0};
 comps = Join[psi, Sqrt[kap] sigmaPi[state["Gaussian", {wa, wb}], psi]];  (* psiS = sigma.p psiL/(2 c) *)
 full = conjugate[comps] . comps;
 v2 = x^2 + y^2;
 closed = Exp[-2 al v2] (g[z]^2 (1 + 4 kap al^2 v2) + kap g'[z]^2);
 Simplify[{full - closed,
   D[closed, z] - 2 Exp[-2 al v2] g'[z] (g[z] (1 + 4 kap al^2 v2) + kap g''[z]),
   x D[closed, x] + y D[closed, y] +
    4 al v2 Exp[-2 al v2] (g[z]^2 (1 - 2 kap al + 4 kap al^2 v2) + kap g'[z]^2)}]]

(* ::Text:: *)
(*The derivative along u carries the factor $Derivative[1][g][u]$: on a plane where it vanishes, the gradient has no component across the plane, whatever v. The derivative away from the axis is negative when $c^2 > \[Alpha]/2$, which holds here, since the bracket is then positive. So every critical point lies on the axis, and ascent within such a plane runs straight to the axis. Every root of $Derivative[1][g][u]$ gives a zero-flux plane; the one through the bond point, the middle root, is the surface between the atoms, while the planes through the two maxima lie inside the basins. The next cell confirms the condition on c, finds the roots at high precision, counts the sign changes, and compares the roots with the Newton points above.*)

(* ::Input:: *)
axisProfile[s_] := Function[t, s["weights"][[1]] Exp[-s["exponent"] (t + s["separation"]/2)^2] +
    s["weights"][[2]] Exp[-s["exponent"] (t - s["separation"]/2)^2]];
axisRoots = With[{g = axisProfile[gaussPair]},
   Table[Module[{t}, t /. FindRoot[g'[t] == 0, {t, start}, WorkingPrecision -> 40]], {start, {-9/10, 1/4, 9/10}}]];
newtonCoordinates = Sort[axialCoordinates[gaussPair, #["point"]][[1]] & /@ gaussPoints];
Grid[{{"c^2 > alpha/2 holds", cLight^2 > gaussPair["exponent"]/2},
  {"roots of g' (maximum, bond point, maximum)", Column[N[axisRoots, 25]]},
  {"sign changes of g' for -5 < u < 5",
   Count[Differences[Sign[N[axisProfile[gaussPair]'[#]] & /@ Range[-5, 5, 1/100]]], Except[0]]},
  {"largest difference from the Newton points", Max[Abs[newtonCoordinates - N[axisRoots]]]}},
 Frame -> All, Alignment -> Left]

(* ::Text:: *)
(*On that plane the full three-dimensional gradient indeed has no normal component:*)

(* ::Input:: *)
planeResidual[m_, s_, u_] := Module[{points, g},
   points = Flatten[Table[turned[s, N[u], v, phi], {v, {0.2, 0.7, 1.3, 2.1, 3.}}, {phi, 0.4, 6., 1.1}], 1];
   g = m["gradient"][points];
   Max[Abs[g . N[s["axis"]]]/(Norm /@ g)]];
"largest |n.grad J0| / |grad J0| on the plane" -> planeResidual[gauss, gaussPair, axisRoots[[2]]]

(* ::Subsection:: *)
(*Slater pair*)

(* ::Text:: *)
(*For point-nucleus Slater functions and c = ∞, J0 is $Abs[Subscript[\[Psi], L]]^2/\[ScriptCapitalN]$. On the sheet $Subscript[r, A] - Subscript[r, B] == Log[Subscript[w, A]/Subscript[w, B]]/\[Zeta]$, where $Subscript[r, X]$ is the distance from nucleus X, the two terms of $Subscript[\[Psi], L]$ are equal, so the gradient points along $-(Subscript[n, A] + Subscript[n, B])$, where $Subscript[n, X]$ is the unit vector pointing away from nucleus X. That is perpendicular to the normal of the sheet, $Subscript[n, A] - Subscript[n, B]$: the sheet, one half of a hyperboloid of two sheets, is a zero-flux surface. Elsewhere the gradient is a positive combination of $-Subscript[n, A]$ and $-Subscript[n, B]$, which can vanish only between the nuclei where the two terms are equal: apart from the two cusps, the bond point is the only critical point. The cell checks the zero flux with the three-dimensional gradient.*)

(* ::Input:: *)
etaSurface[s_] := Log[s["weights"][[1]]/s["weights"][[2]]]/(s["exponent"] s["separation"]);  (* (rA - rB)/R *)
sheetPoint[s_, xi_, phi_] := With[{d = N[s["separation"]/2], eta = N[etaSurface[s]]},
   turned[s, d xi eta, d Sqrt[(xi^2 - 1) (1 - eta^2)], phi]];
sheetResidual[m_] := Module[{s = m["state"], points, g, c, normals},
   points = Flatten[Table[sheetPoint[s, xi, phi], {xi, {1.02, 1.3, 2., 3.5, 7.}}, {phi, 0.4, 6., 1.1}], 1];
   g = m["gradient"][points];
   c = N[centres[s]];
   normals = Table[Normalize[Normalize[p - c[[1]]] - Normalize[p - c[[2]]]], {p, points}];
   Max[Abs[Total[g normals, {2}]]/(Norm /@ g)]];
"largest |n.grad J0| / |grad J0| on the sheet" -> sheetResidual[slater]

(* ::Text:: *)
(*A path started next to the bond point and followed downhill along the surface should stay on the surface. The next cell integrates such paths with a fixed-step Runge-Kutta rule, to both sides, and reports their largest distance from the exact surface.*)

(* ::Input:: *)
(* signed distance from the exact surface, negative on the side of A *)
surfaceDistance[s_, p_] := If[s["kind"] === "Gaussian",
   axialCoordinates[s, p][[1]] - N[axisRoots[[2]]],
   With[{c = N[centres[s]]},
    ((Norm[p - c[[1]]] - Norm[p - c[[2]]])/s["separation"] - N[etaSurface[s]]) s["separation"]/
     Norm[Normalize[p - c[[1]]] - Normalize[p - c[[2]]]]]];
downhill[m_, start_, step_, count_] := Module[{f},
   f[p_] := With[{g = m["gradient"][{p}][[1]]}, -g/Norm[g]];
   NestList[Function[p, Module[{k1, k2, k3, k4},
      k1 = f[p]; k2 = f[p + step/2 k1]; k3 = f[p + step/2 k2]; k4 = f[p + step k3];
      p + step/6 (k1 + 2 k2 + 2 k3 + k4)]], start, count]];
bondPoint[list_] := SelectFirst[list, #["type"] === "bond point" &]["point"];
tracedPaths[m_, list_] := Table[
   downhill[m, bondPoint[list] + side 10.^-6 N[frame[m["state"]][[2]]], 0.01, 300], {side, {-1, 1}}];
largestDistance[m_, list_] := Max[Abs[surfaceDistance[m["state"], #]] & /@ Flatten[tracedPaths[m, list], 1]];
Grid[{{"Gaussian pair: largest distance of the paths from the plane (bohr)", largestDistance[gauss, gaussPoints]},
  {"Slater pair: largest distance of the paths from the sheet (bohr)", largestDistance[slater, slaterPoints]}},
 Frame -> All, Alignment -> Left]

(* ::Section:: *)
(*Basins, straight from the definition*)

(* ::Text:: *)
(*Now every point of a grid in the plane through the axis follows steepest ascent until it comes close to a maximum. The result is compared with the side of the exact surface on which the point started, leaving out points closer to the surface than a small margin set in the code. The exact surface is drawn on top.*)

(* ::Input:: *)
unitRows[g_] := g/Sqrt[Total[g^2, {2}]];
(* midpoint steps of fixed length; a point stops, and takes the maximum's number, once it is close to a maximum *)
ascend[m_, starts_, attractors_] := Module[{p = starts, label = ConstantArray[0, Length[starts]],
    active = Range[Length[starts]], step = 0.02, capture = 0.08, count = 0, middle, near},
   While[active =!= {} && count++ < 1000,
    middle = p[[active]] + step/2 unitRows[m["gradient"][p[[active]]]];
    p[[active]] += step unitRows[m["gradient"][middle]];
    Do[near = Pick[active,
       UnitStep[capture^2 - Total[Transpose[Transpose[p[[active]]] - attractors[[k]]]^2, {2}]], 1];
     label[[near]] = k, {k, Length[attractors]}];
    active = Pick[active, label[[active]], 0]];
   label];
surfaceCurve[s_] := If[s["kind"] === "Gaussian",
   Table[{N[axisRoots[[2]]], v}, {v, -2.4, 2.4, 0.05}],
   With[{k = N[s["separation"] etaSurface[s]], d = N[s["separation"]/2]},
    Table[{k/2 Sqrt[1 + v^2/(d^2 - k^2/4)], v}, {v, -2.4, 2.4, 0.05}]]];
labelColor = Which[# < 0.5, Gray, # < 1.5, Lighter[colorA, 0.35], True, Lighter[colorB, 0.35]] &;
basinStudy[m_, list_, title_] := Module[{s = m["state"], points, attractors, labels, distance, far, exact},
   points = meridianPoints[s, meridianGrid];
   attractors = Select[list, StringStartsQ[#["type"], "maximum"] &][[All, "point"]];
   attractors = SortBy[attractors, axialCoordinates[s, #][[1]] &];  (* A, then B *)
   labels = ascend[m, points, attractors];
   distance = surfaceDistance[s, #] & /@ points;
   far = Flatten[Position[UnitStep[Abs[distance] - 0.05], 1]];
   exact = If[# < 0, 1, 2] & /@ distance;
   {Show[ListDensityPlot[onGrid[labels], DataRange -> dataRange, InterpolationOrder -> 0, PlotRange -> All,
      ColorFunction -> labelColor, ColorFunctionScaling -> False, AspectRatio -> Automatic,
      FrameLabel -> {"u (bohr)", "v (bohr)"}],
     Graphics[{colorSurface, Thick, Line[surfaceCurve[s]], nuclei[s]}], PlotLabel -> title, ImageSize -> 460],
    {title, Length[points], Length[far], Count[labels[[far]] - exact[[far]], 0], Count[labels, 0]}}];
gaussBasins = basinStudy[gauss, gaussPoints, "Gaussian pair"];
slaterBasins = basinStudy[slater, slaterPoints, "Slater pair"];
Column[{GraphicsRow[{gaussBasins[[1]], slaterBasins[[1]]}, ImageSize -> 960],
  Grid[{{"state", "grid points", "farther than the margin", "of those, ascent agrees with the exact side",
     "points that reached no maximum"}, gaussBasins[[2]], slaterBasins[[2]]}, Frame -> All]}]

(* ::Text:: *)
(*In three dimensions, for the Slater pair: two isosurfaces of J0, coloured by basin and cut in half, with the exact interatomic surface between them.*)

(* ::Input:: *)
Module[{s = slaterPair, us, vs, ws, values, sheet, k, d, half},
 us = Range[-3.025, 3., 0.11]; vs = Range[-2.225, 2.2, 0.11]; ws = vs;
 values = ArrayReshape[
   slater["J"][meridianPoints[s, Flatten[Table[{u, Sqrt[v^2 + w^2]}, {w, ws}, {v, vs}, {u, us}], 2]]],
   {Length[ws], Length[vs], Length[us]}];
 k = N[s["separation"] etaSurface[s]]; d = N[s["separation"]/2];
 sheet[rho_] := k/2 Sqrt[1 + rho^2/(d^2 - k^2/4)];
 half[iso_, side_, color_, opacity_] := ListContourPlot3D[values,
   DataRange -> {MinMax[us], MinMax[vs], MinMax[ws]}, Contours -> {iso}, Mesh -> None,
   ContourStyle -> Directive[color, Opacity[opacity], Specularity[White, 30]],
   RegionFunction -> Function[{u, v, w}, w <= 0 && side (u - sheet[Sqrt[v^2 + w^2]]) > 0]];
 Show[half[0.02, -1, colorA, 0.35], half[0.02, 1, colorB, 0.35], half[0.065, -1, colorA, 1],
  half[0.065, 1, colorB, 1],
  ParametricPlot3D[{sheet[rho], rho Cos[phi], rho Sin[phi]}, {rho, 0, 2.1}, {phi, 0, 2 Pi},
   Mesh -> {6, 12}, MeshStyle -> Directive[White, Opacity[0.6]],
   PlotStyle -> Directive[colorSurface, Opacity[0.4]]],
  Graphics3D[{Black, Sphere[{-d, 0, 0}, 0.07], Sphere[{d, 0, 0}, 0.07]}],
  PlotRange -> {MinMax[us], {-2.2, 2.2}, {-2.2, 2.1}}, BoxRatios -> Automatic, Boxed -> False, Axes -> False,
  ViewPoint -> {-0.45, -2.1, 1.9}, ViewVertical -> {0, 0, 1}, ImageSize -> 640]]

(* ::Section:: *)
(*Atomic populations and moments, exactly*)

(* ::Text:: *)
(*For each atom X three integrals over its basin are computed: the population $Subscript[N, X]$, the integral of $Subscript[J, 0]$; the axial moment $Subscript[M, X]$, the integral of $Subscript[J, 0] u$; and the radial second moment $Subscript[Q, X]$, the integral of $Subscript[J, 0] v^2$.*)

(* ::Subsection:: *)
(*Gaussian pair*)

(* ::Text:: *)
(*On a plane u = const, integrating over the whole plane leaves Gaussians in u. The next cell derives these plane integrals symbolically from the closed form above (both differences are zero). The cell after it integrates powers of t times a Gaussian from minus infinity to a point w, which gives error functions.*)

(* ::Input:: *)
Module[{al, kap, gg, gp, v},
 Simplify[{
   Integrate[2 Pi v Exp[-2 al v^2] (gg^2 (1 + 4 kap al^2 v^2) + kap gp^2), {v, 0, Infinity},
     Assumptions -> al > 0] - Pi/(2 al) (gg^2 (1 + 2 kap al) + kap gp^2),
   Integrate[2 Pi v^3 Exp[-2 al v^2] (gg^2 (1 + 4 kap al^2 v^2) + kap gp^2), {v, 0, Infinity},
     Assumptions -> al > 0] - Pi/(4 al^2) (gg^2 (1 + 4 kap al) + kap gp^2)}]]

(* ::Input:: *)
halfMoment[alpha_, w_] = Table[Integrate[t^n Exp[-2 alpha t^2], {t, -Infinity, w},
    Assumptions -> alpha > 0 && Element[w, Reals]], {n, 0, 3}];
fullMoment[alpha_] := {Sqrt[Pi/(2 alpha)], 0, Sqrt[Pi/(2 alpha)]/(4 alpha), 0};
halfMoment[\[Alpha], w]

(* ::Text:: *)
(*Putting the pieces together gives the exact basin integrals for a surface plane at any u. Atom B is evaluated on its own, as atom A of the pair with the two nuclei exchanged (which reverses u), and nothing is obtained by subtracting from the total; so the closure of the two atoms is a check.*)

(* ::Input:: *)
(* {N, M, Q}, not yet normalised, of the region whose moments of Exp[-2 alpha (u - m)^2] are moment[m] *)
gaussianIntegrals[s_, moment_] := Module[{d = s["separation"]/2, alpha = s["exponent"],
    kap = If[s["c"] === Infinity, 0, 1/(4 s["c"]^2)], wa, wb, plane, integral, n, m, q, u},
   {wa, wb} = s["weights"];
   (* a plane integral as a sum of P(u) Exp[-2 alpha (u - m)^2], listed as {m, P} *)
   plane[prefactor_, shift_] := {{-d, prefactor wa^2 (shift + 4 kap alpha^2 (u + d)^2)},
     {d, prefactor wb^2 (shift + 4 kap alpha^2 (u - d)^2)},
     {0, prefactor 2 wa wb Exp[-2 alpha d^2] (shift + 4 kap alpha^2 (u^2 - d^2))}};
   n = plane[Pi/(2 alpha), 1 + 2 kap alpha];
   m = {#[[1]], u #[[2]]} & /@ n;
   q = plane[Pi/(4 alpha^2), 1 + 4 kap alpha];
   integral[terms_] := Total[Function[term, Module[{t, c},
        c = CoefficientList[term[[2]] /. u -> t + term[[1]], t];
        c . Take[moment[term[[1]]], Length[c]]]] /@ terms];
   integral /@ {n, m, q}];
mirrored[s_] := Append[s, "weights" -> Reverse[s["weights"]]];  (* A and B exchanged: u becomes -u *)
(* {{N, M, Q} of A, {N, M, Q} of B} for the surface plane at uSurface *)
exactGaussian[s_, uSurface_] := With[{alpha = s["exponent"]},
   {gaussianIntegrals[s, halfMoment[alpha, uSurface - #] &],
     {1, -1, 1} gaussianIntegrals[mirrored[s], halfMoment[alpha, -uSurface - #] &]}/
    gaussianIntegrals[s, fullMoment[alpha] &][[1]]];

(* ::Subsection:: *)
(*Slater pair*)

(* ::Text:: *)
(*In prolate spheroidal coordinates $\[Xi] == (Subscript[r, A] + Subscript[r, B])/R$ and $\[Eta] == (Subscript[r, A] - Subscript[r, B])/R$ the basin of A is simply $\[Eta] < Log[Subscript[w, A]/Subscript[w, B]]/(\[Zeta] R)$. The integrals over $\[Xi]$ are incomplete gamma functions and those over $\[Eta]$ elementary. The cell defines them, and checks the primitive of $\[Eta]^n E^(k \[Eta])$ used.*)

(* ::Input:: *)
primitive[n_, k_, eta_] := If[k === 0, eta^(n + 1)/(n + 1),
   Exp[k eta] Sum[(-1)^j n!/(n - j)! If[j < n, eta^(n - j), 1]/k^(j + 1), {j, 0, n}]];
(* {N, M, Q}, not yet normalised, of the region from < eta < to *)
slaterIntegrals[s_, from_, to_] := Module[{d = s["separation"]/2, q = s["exponent"] s["separation"], wa, wb, X,
    polys, eta},
   {wa, wb} = s["weights"];
   X[m_] := Gamma[m + 1, q]/q^(m + 1);  (* the integral of xi^m Exp[-q xi] from 1 to infinity *)
   polys = 2 Pi d^3 {X[2] - eta^2 X[0], d eta (X[3] - eta^2 X[1]),
      d^2 (1 - eta^2) (X[4] - (1 + eta^2) X[2] + eta^2 X[0])};
   Table[With[{c = CoefficientList[poly, eta]},
      Total[Function[{weight, k},
          weight Sum[c[[n + 1]] (primitive[n, k, to] - primitive[n, k, from]), {n, 0, Length[c] - 1}]] @@@
        {{wa^2, -q}, {2 wa wb, 0}, {wb^2, q}}]], {poly, polys}]];
exactSlater[s_, etaS_] := {slaterIntegrals[s, -1, etaS], {1, -1, 1} slaterIntegrals[mirrored[s], -1, -etaS]}/
    slaterIntegrals[s, -1, 1][[1]];
Module[{n, k, eta}, Simplify[Table[D[primitive[n, k, eta], eta] - eta^n Exp[k eta], {n, 0, 4}]]]

(* ::Subsection:: *)
(*Exact values, checked by quadrature*)

(* ::Text:: *)
(*The exact surface of a Gaussian pair is the root of the logarithm of the equation $Derivative[1][g][u] == 0$, that is of $Log[Subscript[w, A]/Subscript[w, B]] + 2 ArcTanh[u/d] - 4 \[Alpha] d u == 0$; this form is solved for the perturbed pairs below too. That of a Slater pair is the sheet above. As an independent check of the integrals, the cell also computes them by composite Gauss quadrature of the full four-component J0 in machine precision, with the surface through the bond point found numerically above.*)

(* ::Input:: *)
exactSurface[s_] := If[s["kind"] === "Gaussian",
   With[{d = s["separation"]/2, alpha = s["exponent"], wa = s["weights"][[1]], wb = s["weights"][[2]]},
    Module[{t}, t /. FindRoot[Log[wa/wb] + 2 ArcTanh[t/d] - 4 alpha d t == 0, {t, 0}, WorkingPrecision -> 60]]],
   etaSurface[s]];
exactBasins[s_, surface_] := If[s["kind"] === "Gaussian", exactGaussian[s, surface], exactSlater[s, surface]];
exactValues[s_, digits_] := N[exactBasins[s, exactSurface[s]], digits];
(* the surface through the numerical bond point: u for the plane, eta for the sheet *)
numericSurface[m_, point_] := With[{u = axialCoordinates[m["state"], point][[1]]},
   If[m["state"]["kind"] === "Gaussian", u, 2 u/m["state"]["separation"]]];
quadratureBasins[m_, surface_, order_] := With[{s = m["state"]},
   If[s["kind"] === "Gaussian",
    {cylindrical[m["J"], s, {-8., surface}, order], cylindrical[m["J"], s, {surface, 8.}, order]},
    {spheroidal[m["J"], s, {-1., surface}, order], spheroidal[m["J"], s, {surface, 1.}, order]}]];
comparison[title_, m_, list_] := Module[{exact = exactValues[m["state"], 40], numeric},
   numeric = quadratureBasins[m, numericSurface[m, bondPoint[list]], 24];
   Grid[Prepend[Flatten[Table[{{"A", "B"}[[atom]], {"N", "M", "Q"}[[k]], NumberForm[exact[[atom, k]], 18],
        ScientificForm[numeric[[atom, k]] - N[exact[[atom, k]]], 3]}, {atom, 2}, {k, 3}], 1],
     {"atom", title, "exact", "quadrature minus exact"}], Frame -> All, Alignment -> Left]];
closure[s_] := Total[exactValues[s, 40][[All, 1]]] - 1;
Column[{Row[{"Gaussian pair: surface from the logarithmic equation minus the middle root of g': ",
    ScientificForm[exactSurface[gaussPair] - axisRoots[[2]], 2]}],
  comparison["Gaussian pair", gauss, gaussPoints], comparison["Slater pair", slater, slaterPoints],
  Row[{"exact N_A + N_B - 1: ", ScientificForm[closure[gaussPair], 2], " and ", ScientificForm[closure[slaterPair], 2]}]},
 Spacings -> 1]

(* ::Section:: *)
(*A tiny change with an exact answer*)

(* ::Text:: *)
(*The test perturbation multiplies the weight of nucleus A's function by $1 + \[Epsilon]$. The size of $\[Epsilon]$ is borrowed from the Fermi contact interaction: it is the size of the contact energy, in hartree, of the hydrogen 1s state with the electron and proton moments aligned and the proton fixed, $(8 \[Pi]/3) Abs[Subscript[\[Mu], e]] Abs[Subscript[\[Mu], p]] Abs[\[Psi][0]]^2/c^2$, with $Abs[Subscript[\[Mu], e]] == g/4$ and $Abs[Subscript[\[Mu], p]] == \[Mu]/(2 M)$ in atomic units (g the electron's g factor, μ the proton moment in nuclear magnetons, M the proton mass in electron masses) and $Abs[\[Psi][0]]^2 == 1/\[Pi]$. The cell defines $\[Epsilon]$ as minus that size and prints it; the exact values below are for this number. Putting it on a weight is a modelling choice, not a derived response of any molecule; the aim is a change of realistic smallness whose answer is known exactly. A demanding target for an integration method is to give such changes to a part in a million of their own size, with an error estimate that covers the true error.*)

(* ::Input:: *)
epsilon = -(8 Pi/3) (gElectron/4) (protonMoment/(2 protonMass)) (1/Pi)/cLight^2;
"epsilon" -> N[epsilon, 20]

(* ::Text:: *)
(*Since the exact integrals can be evaluated with any number of digits, the change itself is exact. It splits into the change inside the unperturbed basin (fixed region) and the contribution of the region swept by the moving surface (swept region). Atom B is evaluated on its own, so the sum of the changes of the two populations is a check.*)

(* ::Input:: *)
perturbed[s_, e_] := Append[s, "weights" -> s["weights"] {1 + e, 1}];
exactChange[s_, e_] := Module[{s1 = perturbed[s, e], u0, u1, v0, v1, vf},
   u0 = exactSurface[s]; u1 = exactSurface[s1];
   {v0, v1, vf} = N[{exactBasins[s, u0], exactBasins[s1, u1], exactBasins[s1, u0]}, 50];
   <|"change" -> v1 - v0, "fixed" -> vf - v0, "swept" -> v1 - vf|>];
changeGauss = exactChange[gaussPair, epsilon];
changeSlater = exactChange[slaterPair, epsilon];
changeTable[title_, c_] := Grid[Prepend[Flatten[Table[{{"A", "B"}[[atom]], {"N", "M", "Q"}[[k]],
       ScientificForm[c["change"][[atom, k]], 16], ScientificForm[c["fixed"][[atom, k]], 10],
       ScientificForm[c["swept"][[atom, k]], 10]}, {atom, 2}, {k, 3}], 1],
    {"atom", title, "exact change", "fixed region", "swept region"}], Frame -> All, Alignment -> Left];
populationSum[c_] := ScientificForm[c["change"][[1, 1]] + c["change"][[2, 1]], 3];
Column[{changeTable["Gaussian pair", changeGauss], changeTable["Slater pair", changeSlater],
  Row[{"change of N_A plus change of N_B: ", populationSum[changeGauss], " and ", populationSum[changeSlater]}]},
 Spacings -> 1]

(* ::Subsection:: *)
(*What double precision gets*)

(* ::Text:: *)
(*A numerical method has to obtain a change many orders of magnitude smaller than the populations themselves. Three ways are compared. Method 1 computes the two states in full and subtracts. Method 2 integrates the change of the density, formed without subtracting two densities, over the unperturbed basin, and adds the swept slab with the surface moved by its first-order displacement. Method 3 moves the surface to second order. Each error is relative to the size of the exact change. Beside it stands the usual error estimate, the difference between two quadrature orders: compare the two columns.*)

(* ::Input:: *)
(* J0(perturbed) - J0, without subtracting the two densities: only the cross terms and the square of the change *)
deltaExpression[s_, e_] := Module[{psi = components[s], psiA, dnj, n, dn},
   psiA = components[Append[s, "weights" -> {s["weights"][[1]], 0}]];
   dnj = e (conjugate[psi] . psiA + conjugate[psiA] . psi) + e^2 conjugate[psiA] . psiA;  (* change of N J0 *)
   n = normalisation[s];
   dn = If[s["kind"] === "Gaussian", spaceIntegral[dnj, s],
     Pi/s["exponent"]^3 (s["weights"][[1]]^2 (2 e + e^2) + 2 s["weights"][[1]] s["weights"][[2]] e overlap1s[s])];
   (dnj n - dn densityExpression[s])/(n (n + dn))];
deltaModel[s_, e_] := With[{dJ = deltaExpression[s, e]},
   <|"J" -> atPoints[dJ], "gradient" -> atPoints[D[dJ, {position}]],
    "hessian" -> atPoints[D[dJ, {position, 2}]]|>];
thirdAlongAxis[m_, u_] := Module[{s = m["state"], t, line},
   line = densityExpression[s] /. Thread[position -> s["middle"] + t s["axis"]];
   Re[N[D[line, {t, 3}] /. t -> u]]/m["N"]];
(* the displacement of a surface plane, from d J0/du = 0, to first and to second order *)
planeShift[m_, delta_, bond_] := Module[{a = N[m["state"]["axis"]], h2, h3, d1, d2, first},
   h2 = a . m["hessian"][{bond}][[1]] . a;
   h3 = thirdAlongAxis[m, axialCoordinates[m["state"], bond][[1]]];
   d1 = a . delta["gradient"][{bond}][[1]];
   d2 = a . delta["hessian"][{bond}][[1]] . a;
   first = -d1/h2;
   {first, first - (d2 first + h3 first^2/2)/h2}];
slab[f_, s_, u0_, width_, order_] := Module[{t, wt, v, wv, uv},
   {t, wt} = panels[{0., 1.}, order];
   {v, wv} = panels[Subdivide[0., 8., 8], order];
   uv = Tuples[{u0 + width t, v}];
   moments[2 Pi uv[[All, 2]] width Flatten[Outer[Times, wt, wv]], f[meridianPoints[s, uv]], uv]];
methodTable[rows_, exact_] := Grid[Prepend[Flatten[Table[
      {row[[1]], {"N_A", "M_A", "Q_A"}[[k]], ScientificForm[Abs[row[[2]][[k]]/N[exact[[k]]] - 1], 2],
       ScientificForm[Abs[(row[[2]][[k]] - row[[3]][[k]])/N[exact[[k]]]], 2]}, {row, rows}, {k, 3}], 1],
    {"method", "quantity", "error of the change", "estimate from two orders"}], Frame -> All, Alignment -> Left];
gaussShifted = model[perturbed[gaussPair, N[epsilon]]];
gaussDelta = deltaModel[gaussPair, N[epsilon]];
u0 = axialCoordinates[gaussPair, bondPoint[gaussPoints]][[1]];
u1 = axialCoordinates[gaussPair, newton[gaussShifted, gaussPair["middle"]]][[1]];
{shift1, shift2} = planeShift[gauss, gaussDelta, bondPoint[gaussPoints]];
method1[order_] := cylindrical[gaussShifted["J"], gaussPair, {-8., u1}, order] -
   cylindrical[gauss["J"], gaussPair, {-8., u0}, order];
method23[order_, width_] := cylindrical[gaussDelta["J"], gaussPair, {-8., u0}, order] +
   slab[gaussShifted["J"], gaussPair, u0, width, order];
methodTable[{{"1: difference of two integrals", method1[24], method1[20]},
   {"2: change of density, first-order shift", method23[24, shift1], method23[20, shift1]},
   {"3: change of density, second-order shift", method23[24, shift2], method23[20, shift2]}},
  changeGauss["change"][[1]]]

(* ::Text:: *)
(*For the Slater pair the displacement of the surface in $\[Eta]$ is $Log[1 + \[Epsilon]]/(\[Zeta] R)$ exactly, so methods 1 and 3 are enough:*)

(* ::Input:: *)
slabSpheroidal[f_, s_, eta0_, width_, order_] := Module[{t, wt, e, we, xi, eta, uv, d = N[s["separation"]/2]},
   {t, wt} = panels[radialEdges, order];
   {e, we} = panels[{0., 1.}, order];
   {xi, eta} = Transpose[Tuples[{1 + t, eta0 + width e}]];
   uv = Transpose[{d xi eta, d Sqrt[(xi^2 - 1) (1 - eta^2)]}];
   moments[2 Pi d^3 (xi^2 - eta^2) width Flatten[Outer[Times, wt, we]], f[meridianPoints[s, uv]], uv]];
slaterShifted = model[perturbed[slaterPair, N[epsilon]]];
slaterDelta = deltaModel[slaterPair, N[epsilon]];
eta0 = numericSurface[slater, bondPoint[slaterPoints]];
eta1 = numericSurface[slaterShifted, newton[slaterShifted, slaterPair["middle"]]];
etaShift = 2 ArcTanh[N[epsilon]/(2 + N[epsilon])]/N[slaterPair["exponent"] slaterPair["separation"]];  (* Log[1 + e] *)
slater1[order_] := spheroidal[slaterShifted["J"], slaterPair, {-1., eta1}, order] -
   spheroidal[slater["J"], slaterPair, {-1., eta0}, order];
slater3[order_] := spheroidal[slaterDelta["J"], slaterPair, {-1., eta0}, order] +
   slabSpheroidal[slaterShifted["J"], slaterPair, eta0, etaShift, order];
methodTable[{{"1: difference of two integrals", slater1[24], slater1[20]},
   {"3: change of density, exact shift", slater3[24], slater3[20]}}, changeSlater["change"][[1]]]

(* ::Text:: *)
(*A last property of the setup: when the coupling is multiplied by powers of ten, the exact change divided by the coupling approaches its first-order value linearly.*)

(* ::Input:: *)
firstOrder = With[{h = 10^-18},
   (exactValues[perturbed[gaussPair, h], 60] - exactValues[perturbed[gaussPair, -h], 60])/(2 h)];
departures = Table[
   Abs[exactChange[gaussPair, 10^k epsilon]["change"][[1]]/(10^k epsilon firstOrder[[1]]) - 1], {k, 0, 5}];
ListLogLogPlot[Table[Transpose[{10^Range[0, 5], N[departures[[All, i]]]}], {i, 3}], Joined -> True,
 PlotMarkers -> Automatic, PlotLegends -> {"N_A", "M_A", "Q_A"}, Frame -> True,
 FrameLabel -> {"factor on \[Epsilon]", "|change / (factor times first-order change) - 1|"}, ImageSize -> 480]

(* ::Section:: *)
(*Derivatives to sixth order*)

(* ::Text:: *)
(*Integration methods need derivatives of J0: the gradient for paths and surfaces, third derivatives for the curvature of surfaces, higher ones for higher-order surface elements. One way to obtain them exactly, up to rounding, is Taylor arithmetic: every quantity carries the coefficients of its truncated Taylor series in x, y and z, and each operation combines them. Products use an explicit table of coefficient pairs:*)

(* ::Input:: *)
monomials[order_] := Flatten[Table[{i, j, t - i - j}, {t, 0, order}, {i, t, 0, -1}, {j, t - i, 0, -1}], 2];
jetData[order_] := jetData[order] = Module[{m = monomials[order], index, pairs},
    index = AssociationThread[m, Range[Length[m]]];
    pairs = Flatten[Table[If[Total[p + q] <= order, {index[p + q], index[p], index[q]}, Nothing],
       {p, m}, {q, m}], 1];
    <|"index" -> index, "left" -> pairs[[All, 2]], "right" -> pairs[[All, 3]],
     "sum" -> SparseArray[Thread[Transpose[{pairs[[All, 1]], Range[Length[pairs]]}] -> 1.],
       {Length[m], Length[pairs]}]|>];
jetTimes[o_][a_, b_] := With[{d = jetData[o]}, d["sum"] . (a[[d["left"]]] b[[d["right"]]])];
jetConstant[o_][v_] := Module[{a = ConstantArray[0. + 0. I, Length[monomials[o]]]}, a[[1]] = v; a];
jetVariable[o_][v_, i_] := Module[{a = jetConstant[o][v]}, a[[jetData[o]["index"][UnitVector[3, i]]]] = 1.; a];
(* f(a), from the Taylor coefficients of f at the value of a, by Horner's rule *)
jetCompose[o_][a_, coefficients_] := Module[{h = a, result},
   h[[1]] = 0.; result = jetConstant[o][Last[coefficients]];
   Do[result = jetTimes[o][result, h]; result[[1]] += coefficients[[k]], {k, Length[coefficients] - 1, 1, -1}];
   result];
jetExp[o_][a_] := jetCompose[o][a, Exp[a[[1]]]/Factorial[Range[0, o]]];
jetSqrt[o_][a_] := jetCompose[o][a, Sqrt[a[[1]]] Binomial[1/2, Range[0, o]]/a[[1]]^Range[0, o]];
jetD[o_][a_, i_] := With[{index = jetData[o]["index"]},
   Table[If[Total[m] < o, (m[[i]] + 1) a[[index[m + UnitVector[3, i]]]], 0. + 0. I], {m, monomials[o]}]];

(* ::Text:: *)
(*J0 then follows from its definition. The large component is built one order higher, because the small component takes its derivative:*)

(* ::Input:: *)
jetDensity[s_, point_, order_, n_] := Module[{o = order + 1, r, large, aJet, small},
   r = Table[jetVariable[o][N[point[[i]]], i], {i, 3}];
   large = Total[MapThread[Function[{w, centre}, Module[{dr, d2, exponent},
        dr = Table[r[[i]] - jetConstant[o][N[centre[[i]]]], {i, 3}];
        d2 = Sum[jetTimes[o][dr[[i]], dr[[i]]], {i, 3}];
        exponent = If[s["kind"] === "Gaussian", -N[s["exponent"]] d2, -N[s["exponent"]] jetSqrt[o][d2]] +
          Sum[-N[s["polarise"] s["field"][[i]]] dr[[i]] - I N[vectorPotential[s, centre][[i]]] r[[i]], {i, 3}] +
          jetConstant[o][-N[s["transfer"] s["field"] . (centre - s["middle"])]];
        N[w] jetExp[o][exponent]]], {s["weights"], centres[s]}]];
   large = Table[N[s["spinor"][[k]]] large, {k, 2}];
   aJet = With[{b = N[s["b"]], q = Table[r[[i]] - jetConstant[o][N[s["origin"][[i]]]], {i, 3}]},
     {b[[2]] q[[3]] - b[[3]] q[[2]], b[[3]] q[[1]] - b[[1]] q[[3]], b[[1]] q[[2]] - b[[2]] q[[1]]}/2];
   small = If[s["c"] === Infinity, {},
     Sum[PauliMatrix[i] . Table[-I jetD[o][large[[k]], i] + jetTimes[o][aJet[[i]], large[[k]]], {k, 2}],
       {i, 3}]/N[2 s["c"]]];
   Re[Sum[jetTimes[o][Conjugate[c], c], {c, Join[large, small]}]]/n];
(* the derivative d^i/dx^i d^j/dy^j d^k/dz^k from a jet of the given order *)
jetDerivative[jet_, order_, {i_, j_, k_}] := i! j! k! jet[[jetData[order + 1]["index"][{i, j, k}]]];

(* ::Text:: *)
(*The jets are compared with Wolfram's own symbolic differentiation of J0, evaluated with 30 digits, at three points away from the nuclei, for the two test states and for a Gaussian pair in a magnetic field (whose components are complex). For each order the largest difference is divided by the largest derivative of that order, and the worst of the three points is shown.*)

(* ::Input:: *)
derivativeList = monomials[6];
(* for each order, the symbolic derivatives are formed from those of the order below, evaluated, and compared *)
derivativeErrors[s_, points_] := Module[{n = normalisation[s], jets, lower, current = <||>, expression, indices,
    exact, mine},
   jets = jetDensity[s, #, 6, N[n]] & /@ points;
   Table[
    lower = current; current = <||>;
    indices = Select[derivativeList, Total[#] == order &];
    exact = Table[
      expression = If[order == 0, densityExpression[s]/SetPrecision[n, Infinity],
        With[{k = First[FirstPosition[m, _?Positive]]}, D[lower[m - UnitVector[3, k]], position[[k]]]]];
      If[order < 6, current[m] = expression];
      Table[Re[N[expression /. Thread[position -> p], 30]], {p, points}], {m, indices}];
    mine = Table[jetDerivative[jet, 6, m], {m, indices}, {jet, jets}];
    N[Max[Table[Max[Abs[mine[[All, i]] - exact[[All, i]]]]/Max[Abs[exact[[All, i]]]], {i, Length[points]}]]],
    {order, 0, 6}]];
samplePoints = {{41/100, 33/100, -52/100}, {112/100, -21/100, 74/100}, {-63/100, 87/100, 18/100}};
inField = state["Gaussian", {1, 3/5}, Sequence @@ tilt, "b" -> {3/10, -1/5, 1/2}];
errorColumns = derivativeErrors[#, samplePoints] & /@ {gaussPair, slaterPair, inField};
Grid[Prepend[Table[Prepend[ScientificForm[#, 2] & /@ errorColumns[[All, order + 1]], order], {order, 0, 6}],
  {"order", "Gaussian pair", "Slater pair", "Gaussian pair in a magnetic field"}], Frame -> All]

(* ::Input:: *)
ListLogPlot[Map[Transpose[{Range[0, 6], Clip[#, {10^-18, 1}]}] &, errorColumns], Joined -> True,
 PlotMarkers -> Automatic, PlotLegends -> {"Gaussian pair", "Slater pair", "in a magnetic field"}, Frame -> True,
 FrameLabel -> {"order of derivative", "relative difference, jets against symbolic"}, ImageSize -> 480]

(* ::Section:: *)
(*Switching settings on*)

(* ::Subsection:: *)
(*A static electric field*)

(* ::Text:: *)
(*A field F is modelled by multiplying each function by $E^(-p CenterDot[F, r - Subscript[R, X]] - q CenterDot[F, Subscript[R, X] - m])$, where m is the middle of the pair: the first factor polarises each function, the second moves weight between the centres. The numbers p and q are free coefficients, not computed polarisabilities. For Gaussians the first factor is a rigid shift of both functions together with a constant, so the result is again a Gaussian pair, shifted and reweighted, whose surface is again a plane known exactly. The cell checks the completed square, the equivalence of the two densities, and the zero flux on the shifted plane for a tilted field.*)

(* ::Input:: *)
withField[field_] := Join[gaussPair, <|"field" -> field, "polarise" -> 1, "transfer" -> 1/2|>];
equivalentPair[s_] := Join[s, <|
    "weights" -> MapThread[#1 Exp[-s["transfer"] s["field"] . (#2 - s["middle"])] &, {s["weights"], centres[s]}],
    "middle" -> s["middle"] - s["polarise"] s["field"]/(2 s["exponent"]), "field" -> {0, 0, 0}|>];
tilted = withField[{2/100, -1/100, 3/100}];
tiltedModel = model[tilted];
Module[{al, p, F, X, r = position, points},
  F = Array[f, 3]; X = Array[x0, 3];
  points = Flatten[Table[turned[gaussPair, u, v, 1.], {u, -1.5, 1.5, 0.5}, {v, 0.2, 2., 0.6}], 1];
  {"completed square" -> Expand[(-al (r - X) . (r - X) - p F . (r - X)) -
      (-al (r - X + p F/(2 al)) . (r - X + p F/(2 al)) + p^2 F . F/(4 al))],
   "largest relative difference of the two densities" ->
    Max[Abs[tiltedModel["J"][points]/model[equivalentPair[tilted]]["J"][points] - 1]],
   "tilted field: largest |n.grad J0| / |grad J0| on the shifted plane" ->
    planeResidual[tiltedModel, equivalentPair[tilted], exactSurface[equivalentPair[tilted]]]}]

(* ::Text:: *)
(*So the population of atom A in a field along the axis is known exactly. The curve is the exact result; the dots are quadratures of the field-dressed density itself, each with the surface through its own bond point.*)

(* ::Input:: *)
alongAxis[strength_] := withField[strength gaussPair["axis"]];
exactPopulation[strength_] := exactValues[equivalentPair[alongAxis[strength]], 20][[1, 1]];
quadraturePopulation[strength_] := Module[{m = model[alongAxis[strength]], s, offset, u},
   s = equivalentPair[alongAxis[strength]];
   offset = N[(s["middle"] - gaussPair["middle"]) . gaussPair["axis"]];  (* the shift of the middle *)
   u = axialCoordinates[s, newton[m, s["middle"]]][[1]];
   cylindrical[m["J"], gaussPair, {-8., offset + u}, 20][[1]]];
dots = Table[{F, quadraturePopulation[F]}, {F, {-8/100, -4/100, 4/100, 8/100}}];
Column[{Show[ListLinePlot[Table[{F, exactPopulation[F]}, {F, -1/10, 1/10, 1/100}], PlotStyle -> colorA],
   ListPlot[dots, PlotStyle -> Directive[Black, PointSize[0.018]]],
   Frame -> True, FrameLabel -> {"field along the axis (atomic units)", "population of atom A"}, ImageSize -> 480],
  Row[{"largest difference between a dot and the exact value: ",
    ScientificForm[Max[Abs[#2 - N[exactPopulation[#1]]] & @@@ dots], 2]}]}]

(* ::Subsection:: *)
(*A static magnetic field and the current*)

(* ::Text:: *)
(*A field b enters through the vector potential $a == Cross[b, r - O]/2$ in $\[Pi]$ and a London phase $E^(-I CenterDot[a[Subscript[R, X]], r])$ on each function, with gauge origin O. The current is then not zero. For a pair of equal weights with the field and the spin along its axis, the current circulates around the axis. With a field across the axis and the spin along that field it passes straight through the midplane: there the current has no component within the plane, while the gradient of J0 has none across it, so this zero-flux surface of the density is crossed by the current. The cell computes these statements, and how far each current is from being divergence-free: the toy is not an eigenstate of any Hamiltonian, so its current need not be.*)

(* ::Input:: *)
axialField = state["Gaussian", {1, 1}, "b" -> {0, 0, 3/10}];
crossField = state["Gaussian", {1, 1}, "b" -> {3/10, 0, 0}, "spinor" -> {1, 1}/Sqrt[2]];
currentModel[s_] := Module[{j = currentExpression[s]/normalisation[s]},
   <|"current" -> atPoints[j], "divergence" -> atPoints[Sum[D[j[[i]], position[[i]]], {i, 3}]],
    "jacobian" -> atPoints[D[j, {position}]]|>];
{axialCurrent, crossCurrent} = currentModel /@ {axialField, crossField};
{axialModel, crossModel} = model /@ {axialField, crossField};
probe = N[Tuples[{-1.1, -0.3, 0.4, 1.2}, 3]];
divergenceRatio[c_] := Max[Abs[c["divergence"][probe]]]/Max[Abs[c["jacobian"][probe]]];
midplane = Flatten[Table[{x1, y1, 0.}, {x1, -1.45, 1.45, 0.3}, {y1, -1.45, 1.45, 0.3}], 1];  (* misses the bond point *)
aroundAxis = With[{j = axialCurrent["current"][probe]},
   Max[Abs[Table[{probe[[i, {1, 2}]] . j[[i, {1, 2}]]/Norm[probe[[i, {1, 2}]]], j[[i, 3]]}, {i, Length[probe]}]]]/
    Max[Norm /@ j]];
With[{g = crossModel["gradient"][midplane], j = crossCurrent["current"][midplane]},
 Grid[{{"field along the axis: largest part of j away from or along the axis / largest |j|", aroundAxis},
   {"field along the axis: max |div j| / max |dj|", divergenceRatio[axialCurrent]},
   {"field across the axis: max |div j| / max |dj|", divergenceRatio[crossCurrent]},
   {"field across the axis, midplane: largest |n.grad J0| / |grad J0|", Max[Abs[g[[All, 3]]]/(Norm /@ g)]},
   {"field across the axis, midplane: largest |j| across the plane", Max[Abs[j[[All, 3]]]]},
   {"field across the axis, midplane: largest |j| within the plane", Max[Norm /@ j[[All, {1, 2}]]]}},
  Frame -> All, Alignment -> Left]]

(* ::Input:: *)
(* log10 J0 in a plane, with the streamlines of two components of j; point[h, k] is the point at coordinates h, k *)
planeMap[m_, current_, hs_, ks_, point_, components_, labels_, title_] := Module[{grid, points},
   grid = Flatten[Table[{h, k}, {k, ks}, {h, hs}], 1];
   points = point @@@ grid;
   Show[ListDensityPlot[ArrayReshape[Log10[m["J"][points]], {Length[ks], Length[hs]}],
     DataRange -> {MinMax[hs], MinMax[ks]}, ColorFunction -> warm, PlotRange -> All, AspectRatio -> Automatic,
     FrameLabel -> labels],
    ListStreamPlot[Transpose[{grid, current["current"][points][[All, components]]}],
     StreamStyle -> White, StreamColorFunction -> None], PlotLabel -> title, ImageSize -> 440]];
GraphicsRow[{
  planeMap[axialModel, axialCurrent, Range[-2., 2., 0.1], Range[-2., 2., 0.1], {#1, #2, 0.} &, {1, 2},
   {"x (bohr)", "y (bohr)"}, "field along the axis: j in the midplane"],
  Show[planeMap[crossModel, crossCurrent, Range[-2.5, 2.5, 0.1], Range[-2., 2., 0.1], {0., #2, #1} &, {3, 2},
    {"z (bohr)", "y (bohr)"}, "field across the axis: j in a plane through the axis"],
   Graphics[{Dashed, Thick, colorSurface, Line[{{0, -2}, {0, 2}}]}]]}, ImageSize -> 960]

(* ::Subsection:: *)
(*A density that moves*)

(* ::Text:: *)
(*A time-dependent setting moves the static density by a deformation $X == r - h Cos[t] n E^(-Abs[r]^2)$, with amplitude h and n the axis: $Subscript[J, 0][r, t] == Subscript[J, 0][X] Det[\[Del] X]$ and $j == adj[\[Del] X] (j[X] - Subscript[J, 0][X] Subscript["\[PartialD]", t] X)$. Then $Subscript["\[PartialD]", t] Subscript[J, 0] + CenterDot["\[Del]", j]$ equals $Det[\[Del] X]$ times the divergence of the static current at X, which vanishes for this state. Nothing here solves a time-dependent wave equation: the density is carried along. The cell checks the static current, the continuity equation and the total charge.*)

(* ::Input:: *)
drivenPair = state["Gaussian", {1, 3/5}];
{staticJ, staticj} = With[{n = normalisation[drivenPair]},
   {densityExpression[drivenPair]/n, currentExpression[drivenPair]/n}];
moved = position - 2/5 Cos[time] drivenPair["axis"] Exp[-position . position];
gradX = D[moved, {position}];
adjugate = Table[(-1)^(i + k) Det[Drop[gradX, {k}, {i}]], {i, 3}, {k, 3}];
drivenJ = (staticJ /. Thread[position -> moved]) Det[gradX];
drivenj = adjugate . ((staticj /. Thread[position -> moved]) - (staticJ /. Thread[position -> moved]) D[moved, time]);
continuity[t_] := Module[{dt, dj},
   dt = atPoints[D[drivenJ, time] /. time -> t][probe];
   dj = atPoints[Sum[D[drivenj[[i]], position[[i]]], {i, 3}] /. time -> t][probe];
   Max[Abs[dt + dj]]/Max[Abs[dt]]];
charge[t_] := cylindrical[atPoints[drivenJ /. time -> t], drivenPair, {-8., 8.}, 20][[1]];
times = {0.4, 1.3, 2.9};
Grid[{{"static current: max |div j| / max |dj|", divergenceRatio[currentModel[drivenPair]]},
  {"continuity at three times: max |dJ0/dt + div j| / max |dJ0/dt|", Max[continuity /@ times]},
  {"integral of J0 minus 1 at three times", Max[Abs[charge[#] - 1] & /@ times]}}, Frame -> All, Alignment -> Left]

(* ::Text:: *)
(*Snapshots of the moving density over half a period:*)

(* ::Input:: *)
snapshot[t_, label_] := Show[densityMap[atPoints[drivenJ /. time -> t][meridianPoints[drivenPair, mapGrid]]],
   Graphics[nuclei[drivenPair]], PlotLabel -> label, ImageSize -> 330];
GraphicsGrid[{{snapshot[0, "t = 0"], snapshot[Pi/3, "t = \[Pi]/3"]},
  {snapshot[2 Pi/3, "t = 2\[Pi]/3"], snapshot[Pi, "t = \[Pi]"]}}, ImageSize -> 760]

(* ::Section:: *)
(*What the checks show*)

(* ::Item:: *)
(*Both test states have two maxima and one bond point, their interatomic surfaces are known in closed form, and basins found by steepest ascent agree with them at every grid point beyond the margin (sections Critical points and Basins).*)

(* ::Item:: *)
(*A change of the atomic properties many orders of magnitude smaller than the properties is obtained to rounding accuracy by integrating the change of the density and moving the surface to second order. Subtracting two complete integrations is limited by rounding, which the difference of two quadrature orders need not reveal (section A tiny change).*)

(* ::Item:: *)
(*Taylor arithmetic gives the derivatives of the density up to sixth order in agreement with symbolic differentiation to rounding (section Derivatives).*)

(* ::Section:: *)
(*What is exact, what is numerical, and what is missing*)

(* ::Item:: *)
(*Exact: the definitions; the interatomic surfaces and basin integrals of the Gaussian and Slater pairs, including the Gaussian pair in an electric field; the changes caused by the test perturbation.*)

(* ::Item:: *)
(*Numerical: the critical points (found by Newton's method from chosen seeds; for the two test states the arguments above show there are no others, and for other states no completeness is claimed), the basin maps and the quadratures.*)

(* ::Item:: *)
(*Missing: any solution of a wave equation, energies, real field or hyperfine responses, and motion of the nuclei.*)

(* ::Item:: *)
(*With Slater functions and a finite speed of light, J0 has no single value at a point nucleus: because of the small component, the limit depends on the side from which the nucleus is approached. The cell below shows it, and this is why the Slater pair above uses c = ∞.*)

(* ::Input:: *)
cuspedPair = state["Slater", {1, 3/5}];  (* finite c *)
nearA[direction_] := N[densityExpression[cuspedPair] /.
    Thread[position -> centres[cuspedPair][[1]] + 10^-12 direction], 30];
{"J0 near nucleus A: beyond it / towards B, minus 1" -> N[nearA[{0, 0, -1}]/nearA[{0, 0, 1}] - 1, 8],
 "J0 near nucleus A: to the side / towards B, minus 1" -> N[nearA[{1, 0, 0}]/nearA[{0, 0, 1}] - 1, 8]}

(* ::Section:: *)
(*AI assistance*)

(* ::Text:: *)
(*This draft (text, Wolfram Language code and figures) was prepared with Claude, an AI assistant made by Anthropic, working from the author's description of the toy model and of the tests. Sources: the QTAIM definitions follow Bader's book (below); physical constants are those of Wolfram's built-in database. Verification: every input cell was evaluated and the saved notebook was replayed in a fresh kernel; the checks described above are computed in their cells; and the densities, currents, derivatives, critical points and exact basin integrals were compared with a separately written C implementation of the same model, which is not part of this post. Its source is in the folder `dev/toylc` of the libqtaim repository, which is linked from https://ericcbrown.com/QTAIM/. An interactive web page on the same toy model is published at https://ericcbrown.com/QTAIM/research-toy-lchem/. It uses the CODATA 2018 speed of light, so its \[Epsilon] and exact changes differ from those here by about 1.4 parts in 10^9. I checked all assumptions, proofs, results, text, and values.*)

(* ::Input:: *)
"evaluated with Wolfram Language " <> $Version

(* ::Section:: *)
(*Reference*)

(* ::Item:: *)
(*R. F. W. Bader, Atoms in Molecules: A Quantum Theory, Oxford University Press, 1990.*)
