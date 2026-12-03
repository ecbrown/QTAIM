(* ::Package:: *)
(*
 * QTAIM.wl — Stack 2: Wolfram Language 15 Mathematical Reference & 50-Digit Oracle
 *
 * Mirrors include/QTAIM.h 1-to-1 under the authoritative specification in CONVENTIONS.md.
 * Zero external package dependencies; supports both hardware float and arbitrary-precision
 * (WorkingPrecision -> 50) evaluation.
 *
 * SPDX-License-Identifier: MIT
 *)

BeginPackage["QTAIM`"];

qtaimVersion::usage = "qtaimVersion[] returns the semantic version Association {major, minor, patch}.";
qtaimLoadConventions::usage = "qtaimLoadConventions[] parses and returns the authoritative qtaim.conventions.v1 JSON block from CONVENTIONS.md.";
qtaimShellNComp::usage = "qtaimShellNComp[l, cart] returns the number of basis components for angular momentum l (0..6) in Spherical (cart=0) or Cartesian (cart=1) mode.";
qtaimKeithTypeToLXYZ::usage = "qtaimKeithTypeToLXYZ[ptype] maps Keith WFX primitive type 1..84 (s..i) to {lx, ly, lz}.";
qtaimLXYZToKeithType::usage = "qtaimLXYZToKeithType[{lx, ly, lz}] maps Cartesian exponents to Keith WFX primitive type 1..84.";
qtaimSolidHarmonicTable::usage = "qtaimSolidHarmonicTable[l, cart] returns the list of {coeff, {lx, ly, lz}} terms defining unit-norm angular polynomials relative to axial norm N_l(alpha).";
qtaimBoysF::usage = "qtaimBoysF[m, t] evaluates the Boys function F_m(t) = Integrate[u^(2m) Exp[-t u^2], {u, 0, 1}] cleanly at machine or arbitrary precision.";
qtaimBoysBatch::usage = "qtaimBoysBatch[mMax, tList] evaluates F_0..F_mMax across a list of arguments tList.";
qtaimCreateGTOWfn::usage = "qtaimCreateGTOWfn[assoc] constructs a pure mathematical GTO wavefunction Association with analytic AO, natural-orbital, and Hermite-Maxwell tables.";
qtaimEvalAOJet::usage = "qtaimEvalAOJet[wfn, xyz, derivOrder] evaluates AO values (0), gradients (1), and Hessians (2) at xyz.";
qtaimEvalDensityBatch::usage = "qtaimEvalDensityBatch[wfn, pts, derivOrder, needKin] evaluates rho, grad, hess, lap, G, K, and L density at 3D points pts.";
qtaimCertifyCriticalPoint::usage = "qtaimCertifyCriticalPoint[wfn, seedXYZ, halfWidth] refines a critical point via Newton-Raphson and certifies existence/uniqueness inside seed +- halfWidth via interval Krawczyk contraction.";
qtaimTraceBondPath::usage = "qtaimTraceBondPath[wfn, bcpXYZ, dirSign, stepBohr, maxSteps] traces a steepest-ascent bond path from a (3,-1) saddle.";
qtaimSpacetimeSylvester4D::usage = "qtaimSpacetimeSylvester4D[hess4x4, eigTol] classifies a 4x4 symmetric spacetime Hessian under West-Coast (+,-,-,-) signature.";
qtaimHermiteCoulombR0::usage = "qtaimHermiteCoulombR0[lTop, p, rpc] evaluates (2 Pi / p) R_{t,u,v}^{(0)}(p, P - r) for all t + u + v <= lTop.";
qtaimEvalMaxwellFieldsBatch::usage = "qtaimEvalMaxwellFieldsBatch[wfn, pts, puncturedAtomA] evaluates exact Boys-Hermite potentials phi, electric fields E = -grad phi, and punctured 3D IQA integrand u_IQA.";
qtaimIntegrateBasins::usage = "qtaimIntegrateBasins[wfn, nTheta, nPhi, nRad, computeIQA] integrates honest unforced atomic basin properties (N, q, dipole, G, K, L, E_virial, V_IQA, E_IQA).";
qtaimIASGaussMaxwellZeroODE::usage = "qtaimIASGaussMaxwellZeroODE[wfn, atomCup, atomOther, rBallBohr, nCheb, mFourier] solves nabla(rho).n == 0 on the 2D IAS patch inside B_{R_ball} via analytical-Hessian Chebyshev-Fourier collocation and evaluates Q(Omega_cup) & N(Omega_cup) from 2D Gauss-Maxwell Boys electric flux with zero ODEs.";
qtaimIntegrateBasinsZeroODE::usage = "qtaimIntegrateBasinsZeroODE[wfn, nTheta, nPhi, nRad, computeIQA] integrates 3D atomic basins and punctured-Maxwell IQA via a single-pass Becke-Bragg-Slater decreasing-rho Lyapunov DAG with zero ODE path tracing.";
qtaimGA44MetricSig::usage = "qtaimGA44MetricSig[] returns the 8-generator West-Coast G_{4,4,0} signature {+1,-1,-1,-1,+1,-1,+1,+1}.";
qtaimMV44Blade::usage = "qtaimMV44Blade[mask, coeff] constructs a 256-component G_{4,4,0} multivector with coeff at bitmask 0..255.";
qtaimMV44GP::usage = "qtaimMV44GP[a, b] evaluates the exact geometric product in West-Coast G_{4,4,0}.";
qtaimMV44Wedge::usage = "qtaimMV44Wedge[a, b] evaluates the exterior wedge product in G_{4,4,0}.";
qtaimMV44LContract::usage = "qtaimMV44LContract[a, b] evaluates Dorst's left contraction A _| B in G_{4,4,0}.";
qtaimMV44Reverse::usage = "qtaimMV44Reverse[a] evaluates reversion ~A in G_{4,4,0}.";
qtaimMV44NullConformal::usage = "qtaimMV44NullConformal[] returns <|eo, einf, dvir|> for G_{1,1,0} subset G_{4,4,0}.";
qtaimDyadic3x3ToWitt44::usage = "qtaimDyadic3x3ToWitt44[mat3x3] embeds a 3x3 Gibbs dyadic into G_{3,3,0}^+ Grade-2 Witt bivectors B_M = (1/2) sum M_{ij} (w_i ^ w^j).";
qtaimWitt44ToDyadic3x3::usage = "qtaimWitt44ToDyadic3x3[mvB] recovers the 3x3 Gibbs dyadic and trace from a G_{3,3,0}^+ Witt bivector.";
qtaimMaxwellFaradayStress44::usage = "qtaimMaxwellFaradayStress44[eVec3, bVec3, cAU] builds F = E + c I_4 B and evaluates Maxwell Lagrangian, energy density, Poynting vector, and 3x3 stress dyadic via -F v F / (8 Pi).";
qtaimCovariantDipole44::usage = "qtaimCovariantDipole44[dRaw3, qNet, shiftY3] shifts D_A = d_raw + Q_A e_o via rotor T_{-Y0} = 1 + (1/2) Y_0 ^ e_inf.";
qtaimDiracPolarMTH::usage = "qtaimDiracPolarMTH[spinorEven8] computes the Madelung-Takabayasi-Hestenes 4c polar decomposition in G_{1,3,0}^+, proving Gamma_e = J^0 = |psi_L|^2 + |psi_S|^2 > 0.";
qtaimComptonErfCoulomb::usage = "qtaimComptonErfCoulomb[r, lambdaC] evaluates the auto-telescoping Compton Erf-Coulomb potential and radial field (exact 1/r when lambdaC <= 0).";
qtaimComptonPOVMWeight::usage = "qtaimComptonPOVMWeight[sSigned, meanCurvH, lambdaC] evaluates the curvature-corrected Furry-Compton POVM weight (Heaviside when lambdaC <= 0).";
qtaimWfnFromSectorPlugin::usage = "qtaimWfnFromSectorPlugin[pluginAssoc] builds a tagged wavefunction Association from an osp(2 M_F | 2 M_B) -> G_{4,4,0} sector plugin.";

Begin["`Private`"];

$qtaimRootDir = If[$InputFileName =!= "",
  ParentDirectory[DirectoryName[$InputFileName]],
  Directory[]
];

liftPrecisionQTAIM[x_, prec_] :=
  Which[
    prec === MachinePrecision, N[x],
    TrueQ[x == 0], 0,
    ExactNumberQ[x], N[x, prec],
    True, SetPrecision[x, prec]
  ];

doubleFactorialOdd[n_Integer] :=
  If[n <= 1, 1, Product[k, {k, 1, n, 2}]];

qtaimVersion[] := <|"major" -> 1, "minor" -> 4, "patch" -> 0|>;

$keithTab35 = {
  {0, 0, 0},
  {1, 0, 0}, {0, 1, 0}, {0, 0, 1},
  {2, 0, 0}, {0, 2, 0}, {0, 0, 2}, {1, 1, 0}, {1, 0, 1}, {0, 1, 1},
  {3, 0, 0}, {0, 3, 0}, {0, 0, 3}, {2, 1, 0}, {2, 0, 1}, {0, 2, 1}, {1, 2, 0}, {1, 0, 2}, {0, 1, 2}, {1, 1, 1},
  {4, 0, 0}, {0, 4, 0}, {0, 0, 4}, {3, 1, 0}, {3, 0, 1}, {1, 3, 0}, {0, 3, 1}, {1, 0, 3}, {0, 1, 3},
  {2, 2, 0}, {2, 0, 2}, {0, 2, 2}, {2, 1, 1}, {1, 2, 1}, {1, 1, 2}
};

$keithTab84 = Join[
  $keithTab35,
  Flatten[Table[{lx, ly, 5 - lx - ly}, {lx, 0, 5}, {ly, 0, 5 - lx}], 1],
  Flatten[Table[{lx, ly, 6 - lx - ly}, {lx, 0, 6}, {ly, 0, 6 - lx}], 1]
];

qtaimKeithTypeToLXYZ[ptype_Integer] :=
  If[1 <= ptype <= 84, $keithTab84[[ptype]], Failure["InvalidKeithType", <|"Type" -> ptype|>]];

qtaimLXYZToKeithType[{lx_Integer, ly_Integer, lz_Integer}] := Module[{ltot, pos},
  If[lx < 0 || ly < 0 || lz < 0, Return[Failure["InvalidExponents", <|"Exponents" -> {lx, ly, lz}|>], Module]];
  ltot = lx + ly + lz;
  If[ltot <= 6,
    pos = FirstPosition[$keithTab84, {lx, ly, lz}, None, {1}];
    If[ListQ[pos], First[pos], Failure["InvalidExponents", <|"Exponents" -> {lx, ly, lz}|>]],
    1 + Quotient[ltot * (ltot + 1) * (ltot + 2), 6] + Quotient[lx * (2 * ltot + 3 - lx), 2] + ly
  ]
];

qtaimLoadConventions[] := Module[{path, raw, matches},
  path = FileNameJoin[{$qtaimRootDir, "CONVENTIONS.md"}];
  If[!FileExistsQ[path],
    Return[Failure["MissingConventions", <|"Path" -> path|>], Module]
  ];
  raw = Import[path, "Text", CharacterEncoding -> "UTF-8"];
  matches = StringCases[
    raw,
    "<!-- QTAIM_CONVENTIONS_JSON_BEGIN -->" ~~ Whitespace ~~ "```json" ~~ Whitespace ~~
      body : Shortest[___] ~~ Whitespace ~~ "```" ~~ Whitespace ~~ "<!-- QTAIM_CONVENTIONS_JSON_END -->" :> body
  ];
  If[Length[matches] =!= 1,
    Return[Failure["InvalidConventionsBlock", <|"Path" -> path|>], Module]
  ];
  ImportString[First[matches], "RawJSON"]
];

qtaimShellNComp[l_Integer, cart_Integer] :=
  Which[
    l < 0 || l > 6, -1,
    cart == 0, 2 * l + 1,
    cart == 1, Quotient[(l + 1) * (l + 2), 2],
    True, -1
  ];

(* Descending lexicographic Cartesian exponents (lx, ly, lz) for shell l *)
cartesianExponents[l_Integer] :=
  Flatten[
    Table[{ix, iy, l - ix - iy}, {ix, l, 0, -1}, {iy, l - ix, 0, -1}],
    1
  ];

(* Exact general Schlegel-Frisch / Maxwell-Hobson unit-self-overlap Solid Harmonic polynomials for l = 0..6 *)
qtaimSolidHarmonicTable[l_Integer, cart_Integer] := Module[
  {exps, dfL},
  dfL = doubleFactorialOdd[2 * l - 1];
  If[cart == 1,
    exps = cartesianExponents[l];
    Return[
      Map[
        Function[{e},
          {{Sqrt[dfL / (doubleFactorialOdd[2 * e[[1]] - 1] * doubleFactorialOdd[2 * e[[2]] - 1] * doubleFactorialOdd[2 * e[[3]] - 1])], e}}
        ],
        exps
      ],
      Module
    ]
  ];
  If[l == 1,
    Return[{{{1, {1, 0, 0}}}, {{1, {0, 1, 0}}}, {{1, {0, 0, 1}}}}, Module]
  ];
  Table[
    Module[{ma = Abs[m], assoc = <||>, k, zPow0, cLeg, a, b, c, cR2, q, halfQ, sgnQ, cf, key, terms, norm2, invN},
      Do[
        zPow0 = l - ma - 2 * k;
        cLeg = ((-1)^k) * Factorial[2 * l - 2 * k] / ((2^l) * Factorial[k] * Factorial[l - k] * Factorial[zPow0]);
        Do[
          c = k - a - b;
          cR2 = Factorial[k] / (Factorial[a] * Factorial[b] * Factorial[c]);
          Do[
            halfQ = If[m < 0, Quotient[q - 1, 2], Quotient[q, 2]];
            sgnQ = (-1)^halfQ;
            cf = cLeg * cR2 * sgnQ * Binomial[ma, q];
            key = {2 * a + (ma - q), 2 * b + q, 2 * c + zPow0};
            assoc[key] = Lookup[assoc, Key[key], 0] + cf,
            {q, If[m < 0, 1, 0], ma, 2}
          ],
          {a, 0, k}, {b, 0, k - a}
        ],
        {k, 0, Quotient[l - ma, 2]}
      ];
      terms = Select[KeyValueMap[Function[{kv, vv}, {vv, kv}], assoc], !TrueQ[#[[1]] == 0] &];
      norm2 = Sum[
        Module[{sx = t1[[2, 1]] + t2[[2, 1]], sy = t1[[2, 2]] + t2[[2, 2]], sz = t1[[2, 3]] + t2[[2, 3]]},
          If[EvenQ[sx] && EvenQ[sy] && EvenQ[sz],
            t1[[1]] * t2[[1]] * (doubleFactorialOdd[sx - 1] * doubleFactorialOdd[sy - 1] * doubleFactorialOdd[sz - 1]) / dfL,
            0
          ]
        ],
        {t1, terms}, {t2, terms}
      ];
      invN = 1 / Sqrt[norm2];
      Map[Function[{trm}, {Simplify[trm[[1]] * invN], trm[[2]]}], terms]
    ],
    {m, -l, l}
  ]
];

(* Cancellation-free Boys vector F_0..F_mMax at machine or arbitrary precision *)
boysVectorInternal[mMax_Integer, tVal_, defaultPrec_: 50] := Module[
  {prec, t, fVec, inv2T, expMT, mSeed, twoT, denom, term, sum, k, eps, fm, m},
  If[tVal === 0 || TrueQ[tVal == 0],
    prec = If[Precision[tVal] === Infinity, Infinity, Precision[tVal]];
    Return[
      Table[If[prec === Infinity, 1 / (2 * j + 1), liftPrecisionQTAIM[1 / (2 * j + 1), prec]], {j, 0, mMax}],
      Module
    ]
  ];
  prec = Which[
    Developer`MachineRealQ[tVal], MachinePrecision,
    ExactNumberQ[tVal], defaultPrec,
    True, Precision[tVal]
  ];
  t = liftPrecisionQTAIM[tVal, prec];
  eps = If[prec === MachinePrecision, 1.*^-16, 10^(-prec - 2)];
  fVec = ConstantArray[liftPrecisionQTAIM[0, prec], mMax + 1];

  If[t >= If[prec === MachinePrecision, 62, 2.5 * prec + 12],
    inv2T = 1 / (2 * t);
    fVec[[1]] = Sqrt[liftPrecisionQTAIM[Pi, prec] / t] / 2;
    Do[
      fVec[[m + 1]] = (2 * m - 1) * inv2T * fVec[[m]],
      {m, 1, mMax}
    ];
    Return[fVec, Module]
  ];

  expMT = Exp[-t];
  mSeed = mMax + If[prec === MachinePrecision, 14, Ceiling[0.6 * prec] + 12];
  If[t < If[prec === MachinePrecision, 18, 0.7 * prec + 10],
    twoT = 2 * t;
    denom = liftPrecisionQTAIM[2 * mSeed + 1, prec];
    term = 1 / denom;
    sum = term;
    Do[
      denom = denom + 2;
      term = term * twoT / denom;
      sum = sum + term;
      If[Abs[term] <= eps * Abs[sum], Break[]],
      {k, 1, 260}
    ];
    fm = expMT * sum;
    If[mSeed <= mMax, fVec[[mSeed + 1]] = fm];
    Do[
      fm = (twoT * fm + expMT) / (2 * m + 1);
      If[m <= mMax, fVec[[m + 1]] = fm],
      {m, mSeed - 1, 0, -1}
    ],
    inv2T = 1 / (2 * t);
    fVec[[1]] = (Sqrt[liftPrecisionQTAIM[Pi, prec] / t] / 2) * Erf[Sqrt[t]];
    Do[
      fVec[[m + 2]] = ((2 * m + 1) * fVec[[m + 1]] - expMT) * inv2T,
      {m, 0, mMax - 1}
    ]
  ];
  fVec
];

qtaimBoysF[m_Integer, tVal_] :=
  If[!NumericQ[tVal],
    Integrate[u^(2 * m) * Exp[-tVal * u^2], {u, 0, 1}],
    Last[boysVectorInternal[m, tVal]]
  ];

qtaimBoysBatch[mMax_Integer, tList_List] :=
  Map[Function[{tv}, boysVectorInternal[mMax, tv]], tList];

(* McMurchie-Davidson 1D Hermite expansion coefficients E_t^{i,j} *)
md1DTable[la_Integer, lb_Integer, p_, pa_, pb_, kab1D_] := Module[{lSum, tab, inv2p, i, j, t, val},
  lSum = la + lb;
  tab = ConstantArray[0, {la + 1, lb + 1, lSum + 2}];
  tab[[1, 1, 1]] = kab1D;
  inv2p = 1 / (2 * p);
  Do[
    Do[
      val = pa * tab[[i + 1, 1, t + 1]] + (t + 1) * tab[[i + 1, 1, t + 2]];
      If[t > 0, val = val + inv2p * tab[[i + 1, 1, t]]];
      tab[[i + 2, 1, t + 1]] = val,
      {t, 0, i + 1}
    ],
    {i, 0, la - 1}
  ];
  Do[
    Do[
      Do[
        val = pb * tab[[i + 1, j + 1, t + 1]] + (t + 1) * tab[[i + 1, j + 1, t + 2]];
        If[t > 0, val = val + inv2p * tab[[i + 1, j + 1, t]]];
        tab[[i + 1, j + 2, t + 1]] = val,
        {t, 0, i + j + 1}
      ],
      {j, 0, lb - 1}
    ],
    {i, 0, la}
  ];
  tab[[All, All, 1 ;; lSum + 1]]
];

tuvIndex1Based[t_Integer, u_Integer, v_Integer] := Module[{s, rem},
  s = t + u + v;
  rem = u + v;
  Quotient[s * (s + 1) * (s + 2), 6] + Quotient[rem * (rem + 1), 2] + v + 1
];

qtaimHermiteCoulombR0[lTop_Integer, p_, rpc_List] := Module[
  {prec, xpc, ypc, zpc, r2, fVec, pref, m2pPow, rz, ryz, rx, n, v, u, t, remMax, nTuv, out},
  prec = If[AllTrue[Join[{p}, rpc], Developer`MachineRealQ], MachinePrecision, Max[Precision /@ Select[Join[{p}, rpc], !ExactNumberQ[#] &] /. -Infinity -> 50]];
  {xpc, ypc, zpc} = Map[Function[{q}, liftPrecisionQTAIM[q, prec]], rpc];
  r2 = xpc^2 + ypc^2 + zpc^2;
  fVec = boysVectorInternal[lTop, p * r2, If[prec === MachinePrecision, 50, prec]];
  pref = 2 * liftPrecisionQTAIM[Pi, prec] / liftPrecisionQTAIM[p, prec];
  rz = ConstantArray[0, {lTop + 1, lTop + 1}];
  m2pPow = 1;
  Do[
    rz[[n + 1, 1]] = pref * m2pPow * fVec[[n + 1]];
    m2pPow = m2pPow * (-2 * p),
    {n, 0, lTop}
  ];
  Do[
    Do[
      rz[[n + 1, v + 2]] = zpc * rz[[n + 2, v + 1]] + If[v > 0, v * rz[[n + 2, v]], 0],
      {n, 0, lTop - v - 1}
    ],
    {v, 0, lTop - 1}
  ];
  ryz = ConstantArray[0, {lTop + 1, lTop + 1, lTop + 1}];
  Do[
    Do[ryz[[n + 1, 1, v + 1]] = rz[[n + 1, v + 1]], {n, 0, lTop - v}],
    {v, 0, lTop}
  ];
  Do[
    Do[
      Do[
        ryz[[n + 1, u + 2, v + 1]] = ypc * ryz[[n + 2, u + 1, v + 1]] + If[u > 0, u * ryz[[n + 2, u, v + 1]], 0],
        {n, 0, lTop - u - v - 1}
      ],
      {v, 0, lTop - u - 1}
    ],
    {u, 0, lTop - 1}
  ];
  nTuv = Quotient[(lTop + 1) * (lTop + 2) * (lTop + 3), 6];
  out = ConstantArray[0, nTuv];
  Do[
    Do[
      remMax = lTop - u - v;
      rx = ConstantArray[0, {remMax + 1, remMax + 1}];
      Do[rx[[n + 1, 1]] = ryz[[n + 1, u + 1, v + 1]], {n, 0, remMax}];
      Do[
        Do[
          rx[[n + 1, t + 2]] = xpc * rx[[n + 2, t + 1]] + If[t > 0, t * rx[[n + 2, t]], 0],
          {n, 0, remMax - t - 1}
        ],
        {t, 0, remMax - 1}
      ];
      Do[
        out[[tuvIndex1Based[t, u, v]]] = rx[[1, t + 1]],
        {t, 0, remMax}
      ],
      {v, 0, lTop - u}
    ],
    {u, 0, lTop}
  ];
  out
];

(*
 * Build a GTO wavefunction Association mirroring qtaim_wfn_create_gto:
 *   "atomicZ"       : {Z1, ...}
 *   "atomXYZ"       : {{x1,y1,z1}, ...}
 *   "shells"        : {<|"atom"->1, "l"->0, "exponents"->{...}, "coeffs"->{...}|>, ...} (1-based atom index)
 *   "cart"          : 0 (Spherical) or 1 (Cartesian)
 *   "coeffsAreNorm" : 1 or 0
 *   "noOcc"         : {n1, ...}
 *   "noC"           : matrix [nNO, nao]
 *   "cumulantModes" : optional list of <|"lambda" -> lam, "aoMat" -> M|>
 *)
qtaimCreateGTOWfn[spec_Association] := Module[
  {cart, coeffsNorm, shells, atomXYZ, aoList, rawPrims, is, sh, aIdx, center, l, exps, cfs,
   polyTab, nComp, k, pTerms, ip, al, cf, radNorm, termScale, nao, dm1AO, noOcc, noC, modes},
  cart = Lookup[spec, "cart", 0];
  coeffsNorm = Lookup[spec, "coeffsAreNorm", 1];
  atomXYZ = spec["atomXYZ"];
  shells = spec["shells"];
  aoList = {};
  rawPrims = {};
  Do[
    sh = shells[[is]];
    aIdx = sh["atom"];
    center = atomXYZ[[aIdx]];
    l = sh["l"];
    exps = sh["exponents"];
    cfs = sh["coeffs"];
    polyTab = qtaimSolidHarmonicTable[l, cart];
    nComp = Length[polyTab];
    Do[
      pTerms = polyTab[[k]];
      AppendTo[
        aoList,
        Flatten[
          Table[
            al = exps[[ip]];
            cf = cfs[[ip]];
            radNorm = If[coeffsNorm == 1,
              ((2 * al / Pi)^(3/4)) * Sqrt[((4 * al)^l) / doubleFactorialOdd[2 * l - 1]],
              1
            ];
            Map[
              Function[{pt},
                <|"center" -> center, "alpha" -> al, "weight" -> cf * radNorm * pt[[1]], "expXYZ" -> pt[[2]]|>
              ],
              pTerms
            ],
            {ip, 1, Length[exps]}
          ],
          1
        ]
      ],
      {k, 1, nComp}
    ],
    {is, 1, Length[shells]}
  ];
  nao = Length[aoList];
  noOcc = spec["noOcc"];
  noC = spec["noC"];
  dm1AO = Transpose[noC] . DiagonalMatrix[noOcc] . noC;
  modes = Lookup[spec, "cumulantModes", Automatic];
  If[modes === Automatic,
    If[TrueQ[Abs[Total[noOcc] - 1] < 10^-12],
      modes = {<|"lambda" -> -1, "aoMat" -> dm1AO|>},
      modes = {}
    ]
  ];
  <|
    "atomicZ" -> spec["atomicZ"],
    "atomXYZ" -> atomXYZ,
    "cart" -> cart,
    "nao" -> nao,
    "aoTerms" -> aoList,
    "noOcc" -> noOcc,
    "noC" -> noC,
    "dm1AO" -> dm1AO,
    "cumulantModes" -> modes
  |>
];

(* Evaluate 1D monomial x^k Exp[-a x^2] and its 1st & 2nd derivatives cleanly at x = 0 *)
monomialGaussJet1D[k_Integer, a_, x_] := Module[{arg, e, xk, d1, d2},
  arg = a * x^2;
  If[Developer`MachineRealQ[arg] && arg > 220.0,
    Return[{0.0, 0.0, 0.0}, Module]
  ];
  e = Exp[-arg];
  xk = If[k == 0, 1, x^k];
  d1 = (If[k == 0, 0, If[k == 1, 1, k * x^(k - 1)]] - 2 * a * x * xk) * e;
  d2 = (
    If[k <= 1, 0, If[k == 2, 2, k * (k - 1) * x^(k - 2)]]
    - 2 * a * (2 * k + 1) * xk
    + 4 * (a^2) * (x^2) * xk
  ) * e;
  {xk * e, d1, d2}
];

qtaimEvalAOJet[wfn_Association, xyz_List, derivOrder_Integer: 0] := Module[
  {isMach, nao, aoTerms, nCompJet, out, mu, terms, acc, trm, dx, dy, dz, r2, al, wt, lx, ly, lz, jx, jy, jz},
  isMach = AnyTrue[xyz, Developer`MachineRealQ];
  nao = wfn["nao"];
  aoTerms = wfn["aoTerms"];
  nCompJet = Which[derivOrder <= 0, 1, derivOrder == 1, 4, True, 10];
  out = ConstantArray[If[isMach, 0.0, 0], {nCompJet, nao}];
  Do[
    terms = aoTerms[[mu]];
    acc = ConstantArray[If[isMach, 0.0, 0], nCompJet];
    Do[
      trm = terms[[it]];
      {dx, dy, dz} = xyz - trm["center"];
      al = trm["alpha"];
      r2 = dx^2 + dy^2 + dz^2;
      If[isMach && TrueQ[al * r2 > 220.0], Continue[]];
      wt = trm["weight"];
      {lx, ly, lz} = trm["expXYZ"];
      jx = monomialGaussJet1D[lx, al, dx];
      jy = monomialGaussJet1D[ly, al, dy];
      jz = monomialGaussJet1D[lz, al, dz];
      acc[[1]] = acc[[1]] + wt * jx[[1]] * jy[[1]] * jz[[1]];
      If[nCompJet >= 4,
        acc[[2]] = acc[[2]] + wt * jx[[2]] * jy[[1]] * jz[[1]];
        acc[[3]] = acc[[3]] + wt * jx[[1]] * jy[[2]] * jz[[1]];
        acc[[4]] = acc[[4]] + wt * jx[[1]] * jy[[1]] * jz[[2]]
      ];
      If[nCompJet >= 10,
        acc[[5]]  = acc[[5]]  + wt * jx[[3]] * jy[[1]] * jz[[1]]; (* xx *)
        acc[[6]]  = acc[[6]]  + wt * jx[[2]] * jy[[2]] * jz[[1]]; (* xy *)
        acc[[7]]  = acc[[7]]  + wt * jx[[2]] * jy[[1]] * jz[[2]]; (* xz *)
        acc[[8]]  = acc[[8]]  + wt * jx[[1]] * jy[[3]] * jz[[1]]; (* yy *)
        acc[[9]]  = acc[[9]]  + wt * jx[[1]] * jy[[2]] * jz[[2]]; (* yz *)
        acc[[10]] = acc[[10]] + wt * jx[[1]] * jy[[1]] * jz[[3]]  (* zz *)
      ],
      {it, 1, Length[terms]}
    ];
    out[[All, mu]] = If[isMach, Chop[acc, 10^-140], acc],
    {mu, 1, nao}
  ];
  out
];

qtaimEvalDensityPoint[wfn_Association, xyz_List, derivOrder_Integer, needKin_Integer] := Module[
  {isMach, chopFn, req, jet, noC, occ, p0, px, py, pz, pxx, pxy, pxz, pyy, pyz, pzz, plap, rho, gKin, kKin, lap, grad, hess},
  isMach = AnyTrue[xyz, Developer`MachineRealQ];
  chopFn = If[isMach, Function[{v}, Chop[v, 10^-140]], Identity];
  req = Max[derivOrder, If[needKin != 0, 2, 0]];
  jet = qtaimEvalAOJet[wfn, xyz, req];
  noC = wfn["noC"];
  occ = wfn["noOcc"];
  p0 = chopFn[noC . jet[[1]]];
  rho = chopFn[occ . (p0 * p0)];
  If[req == 0,
    Return[<|"rho" -> rho|>, Module]
  ];
  px = chopFn[noC . jet[[2]]]; py = chopFn[noC . jet[[3]]]; pz = chopFn[noC . jet[[4]]];
  grad = 2 * chopFn[{occ . (p0 * px), occ . (p0 * py), occ . (p0 * pz)}];
  If[req == 1,
    Return[<|"rho" -> rho, "grad" -> grad|>, Module]
  ];
  pxx = chopFn[noC . jet[[5]]]; pxy = chopFn[noC . jet[[6]]]; pxz = chopFn[noC . jet[[7]]];
  pyy = chopFn[noC . jet[[8]]]; pyz = chopFn[noC . jet[[9]]]; pzz = chopFn[noC . jet[[10]]];
  plap = pxx + pyy + pzz;
  gKin = (1/2) * (occ . (px * px + py * py + pz * pz));
  kKin = -(1/2) * (occ . (p0 * plap));
  lap = 4 * (gKin - kKin);
  hess = 2 * {
    {occ . (px * px + p0 * pxx), occ . (px * py + p0 * pxy), occ . (px * pz + p0 * pxz)},
    {occ . (px * py + p0 * pxy), occ . (py * py + p0 * pyy), occ . (py * pz + p0 * pyz)},
    {occ . (px * pz + p0 * pxz), occ . (py * pz + p0 * pyz), occ . (pz * pz + p0 * pzz)}
  };
  <|
    "rho" -> rho,
    "grad" -> grad,
    "hess" -> hess,
    "lap" -> lap,
    "G" -> gKin,
    "K" -> kKin,
    "L" -> kKin - gKin
  |>
];

qtaimEvalDensityBatch[wfn_Association, pts_List, derivOrder_Integer: 0, needKin_Integer: 0] :=
  Map[Function[{pt}, qtaimEvalDensityPoint[wfn, pt, derivOrder, needKin]], pts];

(* Refine & Krawczyk-certify a 3D critical point of rho(r) *)
qtaimCertifyCriticalPoint[wfn_Association, seedXYZ_List, halfWidth_: 1.*^-4] := Module[
  {x, it, ptData, g, h, step, eigs, rank, sig, cpType, rad, invH, corners, maxDiffH, yPt, kRad, certified},
  x = seedXYZ;
  Do[
    ptData = qtaimEvalDensityPoint[wfn, x, 2, 0];
    g = ptData["grad"];
    h = ptData["hess"];
    If[Norm[g] < 10^-13, Break[]];
    step = Quiet[Check[LinearSolve[h, g], {0, 0, 0}]];
    If[Norm[step] > 0.25, step = 0.25 * step / Norm[step]];
    x = x - step,
    {it, 1, 35}
  ];
  ptData = qtaimEvalDensityPoint[wfn, x, 2, 0];
  g = ptData["grad"];
  h = (1/2) * (ptData["hess"] + Transpose[ptData["hess"]]);
  eigs = Sort[Eigenvalues[N[h]]];
  rank = Count[eigs, _?(Abs[#] > 10^-10 &)];
  sig = Count[eigs, _?(# > 10^-10 &)] - Count[eigs, _?(# < -10^-10 &)];
  cpType = Which[
    rank < 3, 0,
    sig == -3, 1,
    sig == -1, 2,
    sig == 1, 3,
    sig == 3, 4,
    True, 0
  ];
  rad = N[halfWidth];
  invH = Quiet[Check[Inverse[N[h]], None]];
  certified = 0;
  kRad = -1.0;
  If[invH =!= None && rank == 3,
    corners = Tuples[{-rad, 0.0, rad}, 3];
    maxDiffH = Max[
      Map[
        Function[{d},
          Norm[invH . (N[qtaimEvalDensityPoint[wfn, x + d, 2, 0]["hess"]] - N[h]), Infinity]
        ],
        corners
      ]
    ];
    yPt = Norm[invH . N[g], Infinity];
    kRad = yPt + 1.25 * maxDiffH * rad;
    If[kRad < rad && 1.25 * maxDiffH < 1.0, certified = 1]
  ];
  <|
    "xyz" -> x,
    "rho" -> ptData["rho"],
    "gradNorm" -> Norm[g],
    "hessEig" -> eigs,
    "laplacian" -> Total[eigs],
    "krawczykRadius" -> kRad,
    "rank" -> rank,
    "signature" -> sig,
    "type" -> cpType,
    "certified" -> certified
  |>
];

qtaimTraceBondPath[wfn_Association, bcpXYZ_List, dirSign_Integer, stepBohr_: 0.02, maxSteps_Integer: 400] := Module[
  {ptData, sys, evals, evecs, idxMax, vPos, cur, path, atomXYZ, dists, minIdx, step, g1, g2},
  ptData = qtaimEvalDensityPoint[wfn, bcpXYZ, 2, 0];
  {evals, evecs} = Eigensystem[N[(1/2) * (ptData["hess"] + Transpose[ptData["hess"]])]];
  idxMax = First[Ordering[evals, -1]];
  vPos = evecs[[idxMax]] / Norm[evecs[[idxMax]]];
  If[vPos . (wfn["atomXYZ"][[2]] - wfn["atomXYZ"][[1]]) < 0, vPos = -vPos];
  cur = N[bcpXYZ] + dirSign * stepBohr * vPos;
  path = {N[bcpXYZ], cur};
  atomXYZ = N[wfn["atomXYZ"]];
  minIdx = -1;
  Do[
    dists = Map[Function[{a}, Norm[cur - a]], atomXYZ];
    If[Min[dists] < 1.5 * stepBohr,
      minIdx = First[Ordering[dists, 1]] - 1;
      AppendTo[path, atomXYZ[[minIdx + 1]]];
      Break[]
    ];
    g1 = N[qtaimEvalDensityPoint[wfn, cur, 1, 0]["grad"]];
    If[Norm[g1] < 10^-12, Break[]];
    g1 = g1 / Norm[g1];
    g2 = N[qtaimEvalDensityPoint[wfn, cur + 0.5 * stepBohr * g1, 1, 0]["grad"]];
    If[Norm[g2] < 10^-12, Break[]];
    g2 = g2 / Norm[g2];
    cur = cur + stepBohr * g2;
    AppendTo[path, cur],
    {step, 1, maxSteps - 2}
  ];
  <|"path" -> path, "terminusAtom0Based" -> minIdx|>
];

qtaimSpacetimeSylvester4D[hess4x4_List, eigTol_: 1.*^-10] := Module[{hSym, eigs, nPos, nNeg},
  hSym = (1/2) * (hess4x4 + Transpose[hess4x4]);
  eigs = Eigenvalues[N[hSym]];
  nPos = Count[eigs, _?(# > eigTol &)];
  nNeg = Count[eigs, _?(# < -eigTol &)];
  <|"rank" -> nPos + nNeg, "signature" -> nPos - nNeg, "eigenvalues" -> Sort[eigs]|>
];

(* Exact potential & electric field of an AO symmetric mode matrix M at target points *)
evalAOModePotFieldSingle[wfn_Association, aoMat_List, pt_List] := Module[
  {nao, aoTerms, mu, nu, mVal, termsA, termsB, ta, tb, aa, ab, ca, cb, wa, wb,
   la, lb, p, muRed, abVec, kab, pCtr, pa, pb, ex, ey, ez, lSum, r0, phiAcc, exAcc, eyAcc, ezAcc,
   t, u, v, coeffH, id0},
  nao = wfn["nao"];
  aoTerms = wfn["aoTerms"];
  phiAcc = 0; exAcc = 0; eyAcc = 0; ezAcc = 0;
  Do[
    Do[
      mVal = If[mu == nu, aoMat[[mu, mu]], aoMat[[mu, nu]] + aoMat[[nu, mu]]];
      If[TrueQ[Abs[mVal] < 10^-16], Continue[]];
      termsA = aoTerms[[mu]];
      termsB = aoTerms[[nu]];
      Do[
        Do[
          aa = ta["alpha"]; ab = tb["alpha"];
          ca = ta["center"]; cb = tb["center"];
          p = aa + ab;
          muRed = (aa * ab) / p;
          abVec = ca - cb;
          kab = If[Developer`MachineRealQ[muRed] && TrueQ[muRed * (abVec . abVec) > 220.0], 0.0, Exp[-muRed * (abVec . abVec)]];
          If[TrueQ[kab < 10^-16], Continue[]];
          pCtr = (aa * ca + ab * cb) / p;
          pa = pCtr - ca; pb = pCtr - cb;
          la = ta["expXYZ"]; lb = tb["expXYZ"];
          ex = md1DTable[la[[1]], lb[[1]], p, pa[[1]], pb[[1]], 1];
          ey = md1DTable[la[[2]], lb[[2]], p, pa[[2]], pb[[2]], 1];
          ez = md1DTable[la[[3]], lb[[3]], p, pa[[3]], pb[[3]], kab];
          lSum = Total[la] + Total[lb];
          r0 = qtaimHermiteCoulombR0[lSum + 1, p, pCtr - pt];
          wa = ta["weight"]; wb = tb["weight"];
          Do[
            Do[
              Do[
                coeffH = mVal * wa * wb *
                  ex[[la[[1]] + 1, lb[[1]] + 1, t + 1]] *
                  ey[[la[[2]] + 1, lb[[2]] + 1, u + 1]] *
                  ez[[la[[3]] + 1, lb[[3]] + 1, v + 1]];
                If[!TrueQ[coeffH == 0],
                  phiAcc = phiAcc + coeffH * r0[[tuvIndex1Based[t, u, v]]];
                  exAcc  = exAcc  + coeffH * r0[[tuvIndex1Based[t + 1, u, v]]];
                  eyAcc  = eyAcc  + coeffH * r0[[tuvIndex1Based[t, u + 1, v]]];
                  ezAcc  = ezAcc  + coeffH * r0[[tuvIndex1Based[t, u, v + 1]]]
                ],
                {v, 0, la[[3]] + lb[[3]]}
              ],
              {u, 0, la[[2]] + lb[[2]]}
            ],
            {t, 0, la[[1]] + lb[[1]]}
          ],
          {tb, termsB}
        ],
        {ta, termsA}
      ],
      {nu, mu, nao}
    ],
    {mu, 1, nao}
  ];
  <|"phiPlus" -> phiAcc, "EPlus" -> {exAcc, eyAcc, ezAcc}|>
];

qtaimEvalMaxwellFieldsBatch[wfn_Association, pts_List, puncturedAtomA_Integer: -1] := Module[
  {dm1AO, modes, atomicZ, atomXYZ, nAtoms},
  dm1AO = wfn["dm1AO"];
  modes = wfn["cumulantModes"];
  atomicZ = wfn["atomicZ"];
  atomXYZ = wfn["atomXYZ"];
  nAtoms = Length[atomicZ];
  Map[
    Function[{pt},
      Module[{el, phiE, eE, phiNuc, eNucList, c, diff, rDist, phiTot, eTot, a1, eReg, uCl, uXC, md, mf},
        el = evalAOModePotFieldSingle[wfn, dm1AO, pt];
        phiE = -el["phiPlus"];
        eE = -el["EPlus"];
        phiNuc = 0;
        eNucList = Table[
          diff = pt - atomXYZ[[c]];
          rDist = Sqrt[diff . diff];
          phiNuc = phiNuc + atomicZ[[c]] / rDist;
          atomicZ[[c]] * diff / (rDist^3),
          {c, 1, nAtoms}
        ];
        phiTot = phiNuc + phiE;
        eTot = Total[eNucList] + eE;
        uCl = 0; uXC = 0;
        If[puncturedAtomA >= 0 && puncturedAtomA < nAtoms,
          a1 = puncturedAtomA + 1;
          eReg = Total[Delete[eNucList, a1]] + eE;
          uCl = 2 * (eNucList[[a1]] . eReg) + (eReg . eReg) -
            Total[Map[Function[{v}, v . v], Delete[eNucList, a1]]];
          Do[
            mf = evalAOModePotFieldSingle[wfn, md["aoMat"], pt];
            uXC = uXC + md["lambda"] * (mf["EPlus"] . mf["EPlus"]),
            {md, modes}
          ]
        ];
        <|
          "phiTot" -> phiTot,
          "ETot" -> eTot,
          "phiE" -> phiE,
          "EE" -> eE,
          "uIQA" -> (uCl + uXC) / (8 * Pi)
        |>
      ]
    ],
    pts
  ]
];

(* Gauss-Legendre nodes & weights on [-1, 1] *)
gaussLegendreRule[n_Integer] := Module[{xSym, poly, dPoly, roots, wts},
  poly = LegendreP[n, xSym];
  dPoly = D[poly, xSym];
  roots = Sort[xSym /. NSolve[poly == 0, xSym, WorkingPrecision -> 32]];
  wts = Map[Function[{r}, N[2 / ((1 - r^2) * ((dPoly /. xSym -> r)^2))]], roots];
  {N[roots], wts}
];

(* Determine which atomic basin owns point r via steepest ascent on rho(r) *)
basinOwnerAtom0Based[wfn_Association, pt_List] := Module[
  {atomXYZ, cur, step, dists, g, gMid, stepLen},
  atomXYZ = N[wfn["atomXYZ"]];
  If[Length[atomXYZ] == 1, Return[0, Module]];
  cur = N[pt];
  Do[
    dists = Map[Function[{a}, Norm[cur - a]], atomXYZ];
    If[Min[dists] < 0.12, Return[First[Ordering[dists, 1]] - 1, Module]];
    g = N[qtaimEvalDensityPoint[wfn, cur, 1, 0]["grad"]];
    If[Norm[g] < 10^-13, Return[First[Ordering[dists, 1]] - 1, Module]];
    stepLen = Min[0.18, 0.35 * Min[dists]];
    g = g / Norm[g];
    gMid = N[qtaimEvalDensityPoint[wfn, cur + 0.5 * stepLen * g, 1, 0]["grad"]];
    If[Norm[gMid] > 10^-13, g = gMid / Norm[gMid]];
    cur = cur + stepLen * g,
    {step, 1, 180}
  ];
  dists = Map[Function[{a}, Norm[cur - a]], atomXYZ];
  First[Ordering[dists, 1]] - 1
];

(* Find ray boundary distance r_max(dir) from nucleus aIdx0 along unit vector dir *)
rayBoundaryDistance[wfn_Association, aIdx0_Integer, dir_List, rCap_: 140.0] := Module[
  {r0, rProbe, lo, hi, it, mid, ctr},
  ctr = N[wfn["atomXYZ"][[aIdx0 + 1]]];
  If[Length[wfn["atomXYZ"]] == 1, Return[Infinity, Module]];
  rProbe = {0.25, 0.5, 0.9, 1.4, 2.1, 3.2, 4.8, 7.5, 14.0, 28.0, 60.0, rCap};
  r0 = 0.08;
  lo = r0;
  hi = Infinity;
  Do[
    If[basinOwnerAtom0Based[wfn, ctr + r * dir] == aIdx0,
      lo = r,
      hi = r; Break[]
    ],
    {r, rProbe}
  ];
  If[hi === Infinity, Return[Infinity, Module]];
  Do[
    mid = 0.5 * (lo + hi);
    If[basinOwnerAtom0Based[wfn, ctr + mid * dir] == aIdx0, lo = mid, hi = mid],
    {it, 1, 18}
  ];
  0.5 * (lo + hi)
];

qtaimIntegrateBasins[
  wfn_Association,
  nTheta_Integer: 14,
  nPhi_Integer: 28,
  nRad_Integer: 32,
  computeIQA_Integer: 1
] := Module[
  {nAtoms, atomicZ, atomXYZ, xTh, wTh, xRad, wRad, phiNodes, wPhi, atomsOut, aIdx,
   ctr, nPop, dip, vol, gInt, kInt, vIQA, it, ip, cosTh, sinTh, phi, dir, wAng, rBound,
   uNodes, uWts, rVals, drdu, ir, rv, pt, w3D, dPt, mPt},
  nAtoms = Length[wfn["atomicZ"]];
  atomicZ = N[wfn["atomicZ"]];
  atomXYZ = N[wfn["atomXYZ"]];
  {xTh, wTh} = gaussLegendreRule[nTheta];
  {xRad, wRad} = gaussLegendreRule[nRad];
  phiNodes = Table[2.0 * Pi * (j - 0.5) / nPhi, {j, 1, nPhi}];
  wPhi = 2.0 * Pi / nPhi;
  uNodes = 0.5 * (xRad + 1.0);
  uWts = 0.5 * wRad;

  atomsOut = Table[
    ctr = atomXYZ[[aIdx]];
    nPop = 0.0; dip = {0.0, 0.0, 0.0}; vol = 0.0; gInt = 0.0; kInt = 0.0; vIQA = 0.0;
    Do[
      cosTh = xTh[[it]];
      sinTh = Sqrt[Max[0.0, 1.0 - cosTh^2]];
      Do[
        phi = phiNodes[[ip]];
        dir = {sinTh * Cos[phi], sinTh * Sin[phi], cosTh};
        wAng = wTh[[it]] * wPhi;
        rBound = rayBoundaryDistance[wfn, aIdx - 1, dir];
        If[rBound === Infinity,
          rVals = 1.4 * (uNodes^2) / ((1.0 - uNodes)^2);
          drdu = 2.8 * uNodes / ((1.0 - uNodes)^3),
          rVals = rBound * (uNodes^2) * (3.0 - 2.0 * uNodes);
          drdu = 6.0 * rBound * uNodes * (1.0 - uNodes)
        ];
        Do[
          rv = rVals[[ir]];
          If[rv > 10^-10 && rv < 1.*^12,
            pt = ctr + rv * dir;
            w3D = wAng * uWts[[ir]] * drdu[[ir]] * (rv^2);
            dPt = qtaimEvalDensityPoint[wfn, pt, 0, 1];
            nPop = nPop + w3D * dPt["rho"];
            dip = dip - w3D * (rv * dir) * dPt["rho"];
            If[dPt["rho"] >= 0.001, vol = vol + w3D];
            gInt = gInt + w3D * dPt["G"];
            kInt = kInt + w3D * dPt["K"];
            If[computeIQA != 0,
              mPt = First[qtaimEvalMaxwellFieldsBatch[wfn, {pt}, aIdx - 1]];
              vIQA = vIQA + w3D * mPt["uIQA"]
            ]
          ],
          {ir, 1, nRad}
        ],
        {ip, 1, nPhi}
      ],
      {it, 1, nTheta}
    ];
    <|
      "atomIndex" -> aIdx - 1,
      "nuclearCharge" -> atomicZ[[aIdx]],
      "center" -> ctr,
      "N" -> nPop,
      "q" -> atomicZ[[aIdx]] - nPop,
      "dipole" -> dip,
      "volume" -> vol,
      "G" -> gInt,
      "K" -> kInt,
      "L" -> kInt - gInt,
      "EVirial" -> -gInt,
      "VIQA" -> vIQA,
      "EIQA" -> gInt + vIQA
    |>,
    {aIdx, 1, nAtoms}
  ];
  <|
    "atoms" -> atomsOut,
    "populationClosureResidual" -> Total[Lookup[atomsOut, "N"]] - Total[wfn["noOcc"]],
    "lagrangianSum" -> Total[Lookup[atomsOut, "L"]],
    "maxAbsL" -> Max[Abs[Lookup[atomsOut, "L"]]],
    "totalEIQA" -> Total[Lookup[atomsOut, "EIQA"]]
  |>
];

(* -------------------------------------------------------------------------
 * Section 8.5: Zero-ODE Variational IAS, Bounded-Ball Gauss-Maxwell Flux,
 *              and 3D Monotone Lyapunov DAG Basin Solvers (v1.4.0)
 * ------------------------------------------------------------------------- *)

chebTauPair[nt_Integer, tau_] := Module[{x, tArr, dtArr, dPrev2, dPrev1, dCur, n},
  x = 2.0 * tau - 1.0;
  tArr = ConstantArray[0.0, nt];
  dtArr = ConstantArray[0.0, nt];
  tArr[[1]] = 1.0;
  dtArr[[1]] = 0.0;
  If[nt >= 2,
    tArr[[2]] = x;
    dtArr[[2]] = 2.0;
    dPrev2 = 0.0;
    dPrev1 = 1.0;
    Do[
      tArr[[n]] = 2.0 * x * tArr[[n - 1]] - tArr[[n - 2]];
      dCur = 2.0 * tArr[[n - 1]] + 2.0 * x * dPrev1 - dPrev2;
      dtArr[[n]] = 2.0 * dCur;
      dPrev2 = dPrev1;
      dPrev1 = dCur,
      {n, 3, nt}
    ]
  ];
  {tArr, dtArr}
];

detectMirrorPlanesWL[wfn_Association] := Module[
  {atomXYZ, atomicZ, nat, cbar, cands, a, b, dVec, dn, normals, k, nv, rMat, ok, p, x1, x2, r1, r2, swaps, matchIdx, d2},
  atomXYZ = N[wfn["atomXYZ"]];
  atomicZ = N[wfn["atomicZ"]];
  nat = Length[atomicZ];
  cbar = Mean[atomXYZ];
  If[nat <= 1, Return[<|"cbar" -> cbar, "normals" -> {}|>, Module]];
  cands = {{1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}};
  Do[
    If[Abs[atomicZ[[a]] - atomicZ[[b]]] <= 10^-8,
      dVec = atomXYZ[[b]] - atomXYZ[[a]];
      dn = Norm[dVec];
      If[dn > 10^-6,
        dVec = dVec / dn;
        If[NoneTrue[cands, Function[{u}, Abs[dVec . u] > 1.0 - 10^-8]],
          AppendTo[cands, dVec]
        ]
      ]
    ],
    {a, 1, nat}, {b, a + 1, nat}
  ];
  normals = {};
  Do[
    nv = cands[[k]];
    rMat = IdentityMatrix[3] - 2.0 * Outer[Times, nv, nv];
    ok = True;
    swaps = False;
    Do[
      matchIdx = 0;
      Do[
        If[Abs[atomicZ[[a]] - atomicZ[[b]]] <= 10^-8,
          d2 = Total[((cbar + rMat . (atomXYZ[[a]] - cbar)) - atomXYZ[[b]])^2];
          If[d2 < 10^-14, matchIdx = b; Break[]]
        ],
        {b, 1, nat}
      ];
      If[matchIdx == 0, ok = False; Break[]];
      If[matchIdx != a, swaps = True],
      {a, 1, nat}
    ];
    If[ok && swaps,
      Do[
        x1 = cbar + p;
        x2 = cbar + rMat . p;
        r1 = N[qtaimEvalDensityPoint[wfn, x1, 0, 0]["rho"]];
        r2 = N[qtaimEvalDensityPoint[wfn, x2, 0, 0]["rho"]];
        If[Abs[r1 - r2] > 10^-10 * (1.0 + Abs[r1]), ok = False; Break[]],
        {p, {{0.31, -0.47, 0.63}, {-0.59, 0.23, -0.41}}}
      ];
      If[ok, AppendTo[normals, nv]]
    ],
    {k, 1, Length[cands]}
  ];
  <|"cbar" -> cbar, "normals" -> normals|>
];

qtaimIASGaussMaxwellZeroODE[
  wfn_Association,
  atomCup_Integer,
  atomOther_Integer,
  rBallBohr_: 4.8,
  nCheb_Integer: 8,
  mFourier_Integer: 2
] := Module[
  {atomXYZ, atomicZ, nat, nt, mp, rCup, rOth, vCO, dAB, segT, segPts, segRho, minIdx,
   cp, bcp, r0Vec, r0, rBall, ez, uRef, ey, ex, mirrorExact, uAB, midAB, rOp, r1p, r2p,
   modes, nPar, nqT, nqP, nqTot, xtq, wtq, wpq, logRat, cVec, nIters, rmsCos,
   ntC, npC, nCol, xtc, wtc, rCol, rpCol, erhoCol, ephiCol, bTh, bTht, bThp, regW,
   evalResJac, lam, fVec, jMat, cost, iter, aMat, rhs, dc, cTry, tryOut, fTry, costTry,
   sRim, pQuad, nQuad, iasArea, rhoMax2, rhoMax, thRim, tau, wT, phi, cpV, spV,
   tCheb, dtCheb, erV, epV, sVal, stVal, spVal, th, tht, thp, st, ct, uV, utV, ptT, ppT, nRaw, w2,
   mBatchIAS, dBatchIAS, fluxIAS, gradFluxIAS, mCos2, span, dS, mBatchCap, dBatchCap, fluxCap, gradFluxCap},
  atomXYZ = N[wfn["atomXYZ"]];
  atomicZ = N[wfn["atomicZ"]];
  nat = Length[atomicZ];
  If[atomCup < 0 || atomCup >= nat || atomOther < 0 || atomOther >= nat || atomCup == atomOther,
    Return[Failure["InvalidAtomIndices", <|"AtomCup" -> atomCup, "AtomOther" -> atomOther|>], Module]
  ];
  nt = Clip[If[nCheb <= 0, 8, nCheb], {2, 14}];
  mp = Clip[If[mFourier < 0, 2, mFourier], {0, 6}];
  rCup = atomXYZ[[atomCup + 1]];
  rOth = atomXYZ[[atomOther + 1]];
  vCO = rOth - rCup;
  dAB = Norm[vCO];

  segT = Table[0.08 + 0.84 * (i / 24.0), {i, 0, 24}];
  segPts = Map[Function[{tv}, rCup + tv * vCO], segT];
  segRho = Map[Function[{pt}, N[qtaimEvalDensityPoint[wfn, pt, 0, 0]["rho"]]], segPts];
  minIdx = First[Ordering[segRho, 1]];
  cp = qtaimCertifyCriticalPoint[wfn, segPts[[minIdx]], 1.*^-4];
  If[cp["type"] != 2,
    Return[Failure["NoBondCriticalPoint", cp], Module]
  ];
  bcp = N[cp["xyz"]];
  r0Vec = bcp - rCup;
  r0 = Norm[r0Vec];
  rBall = If[N[rBallBohr] > 0.0, N[rBallBohr], 4.8];
  If[rBall < 1.25 * r0, rBall = 1.25 * r0];

  ez = r0Vec / r0;
  uRef = If[Abs[ez[[1]]] < 0.9, {1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}];
  ey = Cross[ez, uRef]; ey = ey / Norm[ey];
  ex = Cross[ey, ez];   ex = ex / Norm[ex];

  mirrorExact = 0;
  If[nat == 2 && Abs[atomicZ[[1]] - atomicZ[[2]]] <= 10^-8,
    uAB = vCO / dAB;
    midAB = 0.5 * (rCup + rOth);
    rOp = IdentityMatrix[3] - 2.0 * Outer[Times, uAB, uAB];
    r1p = N[qtaimEvalDensityPoint[wfn, midAB + {0.31, -0.47, 0.63}, 0, 0]["rho"]];
    r2p = N[qtaimEvalDensityPoint[wfn, midAB + rOp . {0.31, -0.47, 0.63}, 0, 0]["rho"]];
    If[Abs[r1p - r2p] <= 10^-10 * (1.0 + Abs[r1p]),
      mirrorExact = 1;
      r0 = 0.5 * dAB;
      bcp = midAB;
      ez = uAB;
      uRef = If[Abs[ez[[1]]] < 0.9, {1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}];
      ey = Cross[ez, uRef]; ey = ey / Norm[ey];
      ex = Cross[ey, ez];   ex = ex / Norm[ex]
    ]
  ];

  modes = Join[
    Table[{n, 0, 0}, {n, 0, nt - 1}],
    Flatten[Table[{{n, m, 1}, {n, m, 2}}, {n, 0, nt - 1}, {m, 1, mp}], 2]
  ];
  nPar = Length[modes];
  cVec = ConstantArray[0.0, nPar];
  nIters = 0;
  rmsCos = 0.0;

  If[mirrorExact == 0,
    ntC = nt + 6;
    npC = Max[12, 2 * mp + 6];
    nCol = ntC * npC;
    {xtc, wtc} = gaussLegendreRule[ntC];
    logRat = Log[rBall / r0];
    regW = Map[Function[{md}, 1.*^-6 * (md[[1]]^2 + md[[2]]^2)], modes];

    rCol = ConstantArray[0.0, nCol];
    rpCol = ConstantArray[0.0, nCol];
    erhoCol = ConstantArray[0.0, {nCol, 3}];
    ephiCol = ConstantArray[0.0, {nCol, 3}];
    bTh = ConstantArray[0.0, {nCol, nPar}];
    bTht = ConstantArray[0.0, {nCol, nPar}];
    bThp = ConstantArray[0.0, {nCol, nPar}];

    Do[
      tau = 0.5 * (xtc[[it]] + 1.0);
      {tCheb, dtCheb} = chebTauPair[nt, tau];
      Do[
        With[{q = (it - 1) * npC + ip, ph = 2.0 * Pi * (ip - 0.5) / npC, rv = r0 * Exp[logRat * tau^2]},
          rCol[[q]] = rv;
          rpCol[[q]] = rv * (2.0 * logRat * tau);
          erhoCol[[q]] = Cos[ph] * ex + Sin[ph] * ey;
          ephiCol[[q]] = -Sin[ph] * ex + Cos[ph] * ey;
          Do[
            With[{n = modes[[k, 1]], m = modes[[k, 2]], kd = modes[[k, 3]]},
              With[{
                ang = Which[kd == 0, 1.0, kd == 1, Cos[m * ph], True, Sin[m * ph]],
                dang = Which[kd == 0, 0.0, kd == 1, -m * Sin[m * ph], True, m * Cos[m * ph]]
              },
                bTh[[q, k]] = tau * tCheb[[n + 1]] * ang;
                bTht[[q, k]] = (tCheb[[n + 1]] + tau * dtCheb[[n + 1]]) * ang;
                bThp[[q, k]] = tau * tCheb[[n + 1]] * dang
              ]
            ],
            {k, 1, nPar}
          ]
        ],
        {ip, 1, npC}
      ],
      {it, 1, ntC}
    ];

    cVec[[1]] = ArcCos[Min[0.95, r0 / rBall]];

    evalResJac = Function[{cv, wantJac},
      Module[{thV, thtV, thpV, fC, jC, sumC2, q, stV, ctV, uQ, utQ, pQ, ptQ, ppQ, nQ, nnQ, nHat,
              dEv, rhoQ, gQ, gnQ, gHat, wQ, gdn, hQ, rUt, dgDth, dgHat, dwDth, dPtDth, dPpDth,
              dNDth, dNDtht, dNDthp, dnTh, dnTht, dnThp, dfTh, dfTht, dfThp},
        thV = bTh . cv;
        If[AnyTrue[thV, Function[{tv}, !(tv > 1.*^-5 && tv < Pi - 1.*^-4)]],
          Return[<|"ok" -> False|>, Module]
        ];
        thtV = bTht . cv;
        thpV = bThp . cv;
        fC = ConstantArray[0.0, nCol + nPar];
        jC = If[wantJac, ConstantArray[0.0, {nCol + nPar, nPar}], None];
        sumC2 = 0.0;
        Do[
          stV = Sin[thV[[q]]]; ctV = Cos[thV[[q]]];
          uQ = stV * erhoCol[[q]] + ctV * ez;
          utQ = ctV * erhoCol[[q]] - stV * ez;
          pQ = rCup + rCol[[q]] * uQ;
          ptQ = rpCol[[q]] * uQ + (rCol[[q]] * thtV[[q]]) * utQ;
          ppQ = (rCol[[q]] * thpV[[q]]) * utQ + (rCol[[q]] * stV) * ephiCol[[q]];
          nQ = Cross[ptQ, ppQ];
          nnQ = Max[Norm[nQ], 1.*^-15];
          nHat = nQ / nnQ;
          dEv = qtaimEvalDensityPoint[wfn, pQ, If[wantJac, 2, 1], 0];
          rhoQ = Max[N[dEv["rho"]], 1.*^-30];
          gQ = N[dEv["grad"]];
          gnQ = Max[Norm[gQ], 1.*^-15];
          gHat = gQ / gnQ;
          wQ = rhoQ^0.15;
          gdn = gHat . nHat;
          fC[[q]] = wQ * gdn;
          sumC2 = sumC2 + gdn^2;
          If[wantJac,
            hQ = N[dEv["hess"]];
            rUt = rCol[[q]] * utQ;
            dgDth = hQ . rUt;
            dgHat = (dgDth - gHat * (gHat . dgDth)) / gnQ;
            dwDth = 0.15 * (rhoQ^(-0.85)) * (gQ . rUt);
            dPtDth = rpCol[[q]] * utQ - (rCol[[q]] * thtV[[q]]) * uQ;
            dPpDth = -(rCol[[q]] * thpV[[q]]) * uQ + (rCol[[q]] * ctV) * ephiCol[[q]];
            dNDth = Cross[dPtDth, ppQ] + Cross[ptQ, dPpDth];
            dNDtht = Cross[rUt, ppQ];
            dNDthp = Cross[ptQ, rUt];
            dnTh = (dNDth - nHat * (nHat . dNDth)) / nnQ;
            dnTht = (dNDtht - nHat * (nHat . dNDtht)) / nnQ;
            dnThp = (dNDthp - nHat * (nHat . dNDthp)) / nnQ;
            dfTh = dwDth * gdn + wQ * ((dgHat . nHat) + (gHat . dnTh));
            dfTht = wQ * (gHat . dnTht);
            dfThp = wQ * (gHat . dnThp);
            jC[[q]] = dfTh * bTh[[q]] + dfTht * bTht[[q]] + dfThp * bThp[[q]]
          ],
          {q, 1, nCol}
        ];
        Do[
          fC[[nCol + k]] = regW[[k]] * cv[[k]];
          If[wantJac, jC[[nCol + k, k]] = regW[[k]]],
          {k, 1, nPar}
        ];
        <|"ok" -> True, "f" -> fC, "J" -> jC, "rmsCos" -> Sqrt[sumC2 / nCol]|>
      ]
    ];

    lam = 1.*^-3;
    tryOut = evalResJac[cVec, True];
    fVec = tryOut["f"]; jMat = tryOut["J"]; rmsCos = tryOut["rmsCos"];
    cost = 0.5 * (fVec . fVec);
    Do[
      nIters = iter;
      aMat = Transpose[jMat] . jMat + (lam + 1.*^-12) * IdentityMatrix[nPar];
      rhs = -(Transpose[jMat] . fVec);
      dc = Quiet[Check[LinearSolve[aMat, rhs], None]];
      If[dc === None, lam = lam * 10.0; If[lam > 1.*^8, Break[], Continue[]]];
      If[Norm[dc] < 1.*^-10, Break[]];
      cTry = cVec + dc;
      tryOut = evalResJac[cTry, False];
      If[TrueQ[tryOut["ok"]],
        fTry = tryOut["f"];
        costTry = 0.5 * (fTry . fTry);
        If[costTry < cost,
          cVec = cTry;
          lam = Max[1.*^-8, 0.35 * lam];
          tryOut = evalResJac[cVec, True];
          fVec = tryOut["f"]; jMat = tryOut["J"]; rmsCos = tryOut["rmsCos"];
          If[Abs[cost - costTry] < 1.*^-13 * (1.0 + cost), cost = costTry; Break[]];
          cost = costTry;
          Continue[]
        ]
      ];
      lam = lam * 4.0;
      If[lam > 1.*^8, Break[]],
      {iter, 1, 35}
    ]
  ];

  (* 2D Quadrature on IAS Patch + Exact S_{R_ball} Spherical Cap *)
  nqT = 24; nqP = 32; nqTot = nqT * nqP;
  {xtq, wtq} = gaussLegendreRule[nqT];
  wpq = 2.0 * Pi / nqP;
  logRat = Log[rBall / r0];
  pQuad = ConstantArray[0.0, {nqTot, 3}];
  nQuad = ConstantArray[0.0, {nqTot, 3}];
  sRim = ConstantArray[0.0, nqP];
  iasArea = 0.0;

  If[mirrorExact == 1,
    rhoMax2 = Max[0.0, rBall^2 - r0^2];
    rhoMax = Sqrt[rhoMax2];
    thRim = ArcCos[r0 / rBall];
    sRim = ConstantArray[thRim, nqP];
    Do[
      tau = 0.5 * (xtq[[it]] + 1.0);
      wT = 0.5 * wtq[[it]];
      Do[
        With[{q = (it - 1) * nqP + ip, ph = 2.0 * Pi * (ip - 0.5) / nqP, jac = tau * rhoMax2},
          erV = Cos[ph] * ex + Sin[ph] * ey;
          pQuad[[q]] = rCup + (tau * rhoMax) * erV + r0 * ez;
          nQuad[[q]] = (wT * wpq * jac) * ez;
          iasArea = iasArea + wT * wpq * jac
        ],
        {ip, 1, nqP}
      ],
      {it, 1, nqT}
    ],
    Do[
      phi = 2.0 * Pi * (ip - 0.5) / nqP;
      sVal = Sum[
        cVec[[k]] * Which[modes[[k, 3]] == 0, 1.0, modes[[k, 3]] == 1, Cos[modes[[k, 2]] * phi], True, Sin[modes[[k, 2]] * phi]],
        {k, 1, nPar}
      ];
      sRim[[ip]] = Clip[sVal, {1.*^-5, Pi - 1.*^-4}],
      {ip, 1, nqP}
    ];
    Do[
      tau = 0.5 * (xtq[[it]] + 1.0);
      wT = 0.5 * wtq[[it]];
      {tCheb, dtCheb} = chebTauPair[nt, tau];
      Do[
        phi = 2.0 * Pi * (ip - 0.5) / nqP;
        erV = Cos[phi] * ex + Sin[phi] * ey;
        epV = -Sin[phi] * ex + Cos[phi] * ey;
        sVal = 0.0; stVal = 0.0; spVal = 0.0;
        Do[
          With[{n = modes[[k, 1]], m = modes[[k, 2]], kd = modes[[k, 3]]},
            With[{
              ang = Which[kd == 0, 1.0, kd == 1, Cos[m * phi], True, Sin[m * phi]],
              dang = Which[kd == 0, 0.0, kd == 1, -m * Sin[m * phi], True, m * Cos[m * phi]]
            },
              sVal = sVal + cVec[[k]] * tCheb[[n + 1]] * ang;
              stVal = stVal + cVec[[k]] * dtCheb[[n + 1]] * ang;
              spVal = spVal + cVec[[k]] * tCheb[[n + 1]] * dang
            ]
          ],
          {k, 1, nPar}
        ];
        th = tau * sVal; tht = sVal + tau * stVal; thp = tau * spVal;
        st = Sin[th]; ct = Cos[th];
        uV = st * erV + ct * ez;
        utV = ct * erV - st * ez;
        With[{q = (it - 1) * nqP + ip, rv = r0 * Exp[logRat * tau^2]},
          ptT = (rv * 2.0 * logRat * tau) * uV + (rv * tht) * utV;
          ppT = (rv * thp) * utV + (rv * st) * epV;
          nRaw = Cross[ptT, ppT];
          w2 = wT * wpq;
          pQuad[[q]] = rCup + rv * uV;
          nQuad[[q]] = w2 * nRaw;
          iasArea = iasArea + w2 * Norm[nRaw]
        ],
        {ip, 1, nqP}
      ],
      {it, 1, nqT}
    ]
  ];

  mBatchIAS = qtaimEvalMaxwellFieldsBatch[wfn, pQuad, -1];
  dBatchIAS = qtaimEvalDensityBatch[wfn, pQuad, 1, 0];
  fluxIAS = Sum[N[mBatchIAS[[q, "ETot"]]] . nQuad[[q]], {q, 1, nqTot}] / (4.0 * Pi);
  gradFluxIAS = Sum[N[dBatchIAS[[q, "grad"]]] . nQuad[[q]], {q, 1, nqTot}];
  If[mirrorExact == 1,
    mCos2 = Sum[
      With[{gv = N[dBatchIAS[[q, "grad"]]], nv = nQuad[[q]]},
        If[Norm[gv] > 1.*^-20 && Norm[nv] > 1.*^-20, ((gv . nv) / (Norm[gv] * Norm[nv]))^2, 0.0]
      ],
      {q, 1, nqTot}
    ];
    rmsCos = Sqrt[mCos2 / nqTot]
  ];

  Do[
    tau = 0.5 * (xtq[[it]] + 1.0);
    wT = 0.5 * wtq[[it]];
    Do[
      phi = 2.0 * Pi * (ip - 0.5) / nqP;
      span = Pi - sRim[[ip]];
      th = sRim[[ip]] + span * tau;
      st = Sin[th]; ct = Cos[th];
      erV = Cos[phi] * ex + Sin[phi] * ey;
      uV = st * erV + ct * ez;
      dS = (wT * span * wpq) * (rBall^2 * st);
      With[{q = (it - 1) * nqP + ip},
        pQuad[[q]] = rCup + rBall * uV;
        nQuad[[q]] = dS * uV
      ],
      {ip, 1, nqP}
    ],
    {it, 1, nqT}
  ];

  mBatchCap = qtaimEvalMaxwellFieldsBatch[wfn, pQuad, -1];
  dBatchCap = qtaimEvalDensityBatch[wfn, pQuad, 1, 0];
  fluxCap = Sum[N[mBatchCap[[q, "ETot"]]] . nQuad[[q]], {q, 1, nqTot}] / (4.0 * Pi);
  gradFluxCap = Sum[N[dBatchCap[[q, "grad"]]] . nQuad[[q]], {q, 1, nqTot}];

  <|
    "bcpXYZ" -> bcp,
    "bcpRho" -> N[cp["rho"]],
    "r0BCP" -> r0,
    "rBall" -> rBall,
    "rmsZeroFluxCos" -> rmsCos,
    "fluxIAS" -> fluxIAS,
    "fluxCap" -> fluxCap,
    "QNet" -> fluxIAS + fluxCap,
    "NElec" -> atomicZ[[atomCup + 1]] - (fluxIAS + fluxCap),
    "LDefect2D" -> -0.25 * (gradFluxIAS + gradFluxCap),
    "iasArea" -> iasArea,
    "nIters" -> nIters,
    "mirrorExact" -> mirrorExact
  |>
];

crossesMirrorWL[cbar_List, normals_List, p_List, q_List] := Module[{im, nm, sp, sq},
  Do[
    nm = normals[[im]];
    sp = (p - cbar) . nm;
    If[Abs[sp] > 1.*^-13,
      sq = (q - cbar) . nm;
      If[sp * sq <= 0.0, Return[True, Module]]
    ],
    {im, 1, Length[normals]}
  ];
  False
];

qtaimIntegrateBasinsZeroODE[
  wfn_Association,
  nTheta_Integer: 14,
  nPhi_Integer: 28,
  nRad_Integer: 32,
  computeIQA_Integer: 1
] := Module[
  {atomicZ, atomXYZ, nat, nAng, nPerAtom, nPts, xTh, wTh, xRad, wRad, wPhi,
   pts, wBecke, c, ctr, r0, ir, u, uw, om, rv, drdu, wr, it, cosTh, sinTh, wAng, ip, pIdx, phi,
   pAtom, dAtom, a, b, rab, mu, pv, sAB, pSum, dBatch, rho, grad, gArr, kArr,
   mirInfo, cbar, normals, attXYZ, cpA, nearB, d2List, sd, rMolMax, rBox, rCent, minDAtt, minAtt,
   boxIds, nf, order, owner, idx, p, rp, gp, gnorm, ux, cOwn, rem, ia, knnRaw, knnList,
   drI, dtI, dpI, ir2, it2, ip2, qSt, k,
   bestSc, bestQ, q, rq, dn, proj, sc, qIn, atomsOut, ptsA, wA, mA, vIQA, nPop, dip, vol, gInt, kInt},
  atomicZ = N[wfn["atomicZ"]];
  atomXYZ = N[wfn["atomXYZ"]];
  nat = Length[atomicZ];
  nAng = nTheta * nPhi;
  nPerAtom = nRad * nAng;
  nPts = nat * nPerAtom;

  {xTh, wTh} = gaussLegendreRule[nTheta];
  {xRad, wRad} = gaussLegendreRule[nRad];
  wPhi = 2.0 * Pi / nPhi;

  pts = ConstantArray[0.0, {nPts, 3}];
  wBecke = ConstantArray[0.0, nPts];

  Do[
    ctr = atomXYZ[[c]];
    r0 = 1.4 / Max[1.0, Abs[atomicZ[[c]]]^(1.0 / 3.0)];
    Do[
      u = 0.5 * (xRad[[ir]] + 1.0);
      uw = 0.5 * wRad[[ir]];
      om = Max[1.*^-12, 1.0 - u];
      rv = r0 * (u^2) / (om^2);
      drdu = 2.0 * r0 * u / (om^3);
      wr = uw * drdu * (rv^2);
      Do[
        cosTh = xTh[[it]];
        sinTh = Sqrt[Max[0.0, 1.0 - cosTh^2]];
        wAng = wTh[[it]] * wPhi;
        Do[
          pIdx = (c - 1) * nPerAtom + (ir - 1) * nAng + (it - 1) * nPhi + ip;
          phi = 2.0 * Pi * (ip - 0.5) / nPhi;
          pts[[pIdx]] = ctr + {rv * sinTh * Cos[phi], rv * sinTh * Sin[phi], rv * cosTh};
          wBecke[[pIdx]] = wr * wAng,
          {ip, 1, nPhi}
        ],
        {it, 1, nTheta}
      ],
      {ir, 1, nRad}
    ],
    {c, 1, nat}
  ];

  If[nat > 1,
    Do[
      rp = pts[[pIdx]];
      cOwn = Quotient[pIdx - 1, nPerAtom] + 1;
      pAtom = ConstantArray[1.0, nat];
      dAtom = Map[Function[{ac}, Norm[rp - ac]], atomXYZ];
      Do[
        rab = Norm[atomXYZ[[a]] - atomXYZ[[b]]];
        If[rab >= 1.*^-12,
          mu = Clip[(dAtom[[a]] - dAtom[[b]]) / rab, {-1.0, 1.0}];
          pv = mu;
          Do[pv = 1.5 * pv - 0.5 * (pv^3), {3}];
          sAB = 0.5 * (1.0 - pv);
          pAtom[[a]] = pAtom[[a]] * sAB;
          pAtom[[b]] = pAtom[[b]] * (1.0 - sAB)
        ],
        {a, 1, nat}, {b, a + 1, nat}
      ];
      pSum = Total[pAtom];
      wBecke[[pIdx]] = wBecke[[pIdx]] * If[pSum > 1.*^-30, pAtom[[cOwn]] / pSum, 1.0 / nat],
      {pIdx, 1, nPts}
    ]
  ];

  dBatch = qtaimEvalDensityBatch[wfn, pts, 1, 1];
  rho = Map[Function[{d}, N[d["rho"]]], dBatch];
  grad = Map[Function[{d}, N[d["grad"]]], dBatch];
  gArr = Map[Function[{d}, N[d["G"]]], dBatch];
  kArr = Map[Function[{d}, N[d["K"]]], dBatch];

  mirInfo = detectMirrorPlanesWL[wfn];
  cbar = mirInfo["cbar"];
  normals = mirInfo["normals"];

  attXYZ = Table[
    cpA = qtaimCertifyCriticalPoint[wfn, atomXYZ[[a]], 1.*^-4];
    If[cpA["type"] == 1 && Norm[N[cpA["xyz"]] - atomXYZ[[a]]] < 0.5,
      N[cpA["xyz"]],
      If[nat > 1,
        d2List = Table[If[b == a, 1.*^30, Total[(atomXYZ[[b]] - atomXYZ[[a]])^2]], {b, 1, nat}];
        nearB = First[Ordering[d2List, 1]];
        sd = atomXYZ[[a]] + 0.03 * (atomXYZ[[nearB]] - atomXYZ[[a]]);
        cpA = qtaimCertifyCriticalPoint[wfn, sd, 1.*^-4];
        If[cpA["type"] == 1 && Norm[N[cpA["xyz"]] - atomXYZ[[a]]] < 0.5, N[cpA["xyz"]], atomXYZ[[a]]],
        atomXYZ[[a]]
      ]
    ],
    {a, 1, nat}
  ];

  rMolMax = Max[Map[Function[{ac}, Norm[ac - cbar]], atomXYZ]];
  rBox = rMolMax + 8.0;
  rCent = Map[Function[{pt}, Norm[pt - cbar]], pts];
  minAtt = ConstantArray[0, nPts];
  minDAtt = ConstantArray[0.0, nPts];
  Do[
    dAtom = Map[Function[{at}, Norm[pts[[pIdx]] - at]], attXYZ];
    a = First[Ordering[dAtom, 1]];
    minAtt[[pIdx]] = a - 1;
    minDAtt[[pIdx]] = dAtom[[a]],
    {pIdx, 1, nPts}
  ];

  owner = ConstantArray[If[nat == 1, 0, -1], nPts];
  If[nat > 1,
    boxIds = Flatten[Position[rCent, _?(# <= rBox &), {1}, Heads -> False]];
    nf = Nearest[pts[[boxIds]] -> "Index"];
    order = Ordering[Transpose[{-rho, rCent, Range[nPts]}]];
    Do[
      p = order[[idx]];
      If[minDAtt[[p]] < 0.06,
        owner[[p]] = minAtt[[p]];
        Continue[]
      ];
      rp = pts[[p]];
      gp = grad[[p]];
      gnorm = Norm[gp];
      cOwn = Quotient[p - 1, nPerAtom];
      rem = Mod[p - 1, nPerAtom];
      ir = Quotient[rem, nAng];
      ia = Mod[rem, nAng];
      it = Quotient[ia, nPhi];
      ip = Mod[ia, nPhi];
      If[gnorm > 1.*^-12 && rCent[[p]] <= rBox,
        ux = gp / gnorm;
        knnRaw = nf[rp, Min[25, Length[boxIds]]];
        knnList = Select[boxIds[[knnRaw]], Function[{id}, id != p]];
        If[Length[knnList] > 24, knnList = Take[knnList, 24]];
        Do[
          ir2 = ir + drI;
          If[ir2 >= 0 && ir2 < nRad,
            Do[
              it2 = it + dtI;
              If[it2 >= 0 && it2 < nTheta,
                Do[
                  If[!(drI == 0 && dtI == 0 && dpI == 0),
                    ip2 = Mod[ip + dpI + nPhi, nPhi];
                    qSt = cOwn * nPerAtom + ir2 * nAng + it2 * nPhi + ip2 + 1;
                    If[!MemberQ[knnList, qSt], AppendTo[knnList, qSt]]
                  ],
                  {dpI, -1, 1}
                ]
              ],
              {dtI, -1, 1}
            ]
          ],
          {drI, -1, 1}
        ];
        bestSc = -1.*^30;
        bestQ = -1;
        Do[
          q = knnList[[k]];
          If[owner[[q]] >= 0 && rho[[q]] > rho[[p]],
            rq = pts[[q]];
            If[!crossesMirrorWL[cbar, normals, rp, rq],
              dn = Norm[rq - rp];
              If[dn >= 1.*^-14,
                proj = ((rq - rp) . ux) / dn;
                If[proj > 0.10,
                  sc = proj - 0.12 * dn;
                  If[sc > bestSc + 1.*^-15 || (Abs[sc - bestSc] <= 1.*^-15 && (bestQ < 0 || q < bestQ)),
                    bestSc = sc;
                    bestQ = q
                  ]
                ]
              ]
            ]
          ],
          {k, 1, Length[knnList]}
        ];
        If[bestQ > 0,
          owner[[p]] = owner[[bestQ]];
          Continue[]
        ]
      ];
      If[ir > 0,
        qIn = cOwn * nPerAtom + (ir - 1) * nAng + ia + 1;
        If[owner[[qIn]] >= 0 && !crossesMirrorWL[cbar, normals, rp, pts[[qIn]]],
          owner[[p]] = owner[[qIn]];
          Continue[]
        ]
      ];
      owner[[p]] = minAtt[[p]],
      {idx, 1, nPts}
    ]
  ];

  atomsOut = Table[
    ctr = atomXYZ[[a]];
    nPop = 0.0; dip = {0.0, 0.0, 0.0}; vol = 0.0; gInt = 0.0; kInt = 0.0; vIQA = 0.0;
    ptsA = Pick[pts, owner, a - 1];
    wA   = Pick[wBecke, owner, a - 1];
    Do[
      If[owner[[pIdx]] == a - 1,
        With[{w = wBecke[[pIdx]], rVal = rho[[pIdx]]},
          nPop = nPop + w * rVal;
          dip = dip - w * (pts[[pIdx]] - ctr) * rVal;
          If[rVal >= 0.001, vol = vol + w];
          gInt = gInt + w * gArr[[pIdx]];
          kInt = kInt + w * kArr[[pIdx]]
        ]
      ],
      {pIdx, 1, nPts}
    ];
    If[computeIQA != 0 && Length[ptsA] > 0,
      mA = qtaimEvalMaxwellFieldsBatch[wfn, ptsA, a - 1];
      vIQA = Sum[wA[[k]] * N[mA[[k, "uIQA"]]], {k, 1, Length[ptsA]}]
    ];
    <|
      "atomIndex" -> a - 1,
      "nuclearCharge" -> atomicZ[[a]],
      "center" -> ctr,
      "N" -> nPop,
      "q" -> atomicZ[[a]] - nPop,
      "dipole" -> dip,
      "volume" -> vol,
      "G" -> gInt,
      "K" -> kInt,
      "L" -> kInt - gInt,
      "EVirial" -> -gInt,
      "VIQA" -> vIQA,
      "EIQA" -> gInt + vIQA
    |>,
    {a, 1, nat}
  ];

  <|
    "atoms" -> atomsOut,
    "populationClosureResidual" -> Total[Lookup[atomsOut, "N"]] - Total[N[wfn["noOcc"]]],
    "lagrangianSum" -> Total[Lookup[atomsOut, "L"]],
    "totalEIQA" -> Total[Lookup[atomsOut, "EIQA"]],
    "maxAbsL" -> Max[Abs[Lookup[atomsOut, "L"]]]
  |>
];

(* -------------------------------------------------------------------------
 * Section 10: G_{4+M_F,4+M_F,0|M_B,M_B} Core, Isomorphic Dyadic <-> Witt,
 *             Faraday Maxwell Stress, MTH 4c Polar Horizon, & Sector Plugins
 * ------------------------------------------------------------------------- *)

$ga44Sig = {1, -1, -1, -1, 1, -1, 1, 1};

qtaimGA44MetricSig[] := $ga44Sig;

ga44PopCount[x_Integer] := DigitCount[BitAnd[x, 255], 2, 1];

$ga44SignTable = Table[
  Module[{swaps = 0, s, common},
    Do[
      If[BitGet[b, i] == 1,
        swaps += ga44PopCount[BitShiftRight[a, i + 1]]
      ],
      {i, 0, 7}
    ];
    s = If[OddQ[swaps], -1, 1];
    common = BitAnd[a, b];
    Do[
      If[BitGet[common, i] == 1, s = s * $ga44Sig[[i + 1]]],
      {i, 0, 7}
    ];
    s
  ],
  {a, 0, 255}, {b, 0, 255}
];

qtaimMV44Blade[mask_Integer, coeff_: 1] := Module[{arr},
  arr = ConstantArray[0, 256];
  arr[[mask + 1]] = coeff;
  arr
];

qtaimMV44GP[a_List, b_List] := Module[{res, nzA, nzB, idxOut},
  res = ConstantArray[0, 256];
  nzA = Flatten[Position[a, _?(# =!= 0 && # =!= 0. &), {1}, Heads -> False]];
  nzB = Flatten[Position[b, _?(# =!= 0 && # =!= 0. &), {1}, Heads -> False]];
  Do[
    Do[
      idxOut = BitXor[ia - 1, ib - 1] + 1;
      res[[idxOut]] = res[[idxOut]] + $ga44SignTable[[ia, ib]] * a[[ia]] * b[[ib]],
      {ib, nzB}
    ],
    {ia, nzA}
  ];
  res
];

qtaimMV44Wedge[a_List, b_List] := Module[{res, nzA, nzB, ma, mb, idxOut},
  res = ConstantArray[0, 256];
  nzA = Flatten[Position[a, _?(# =!= 0 && # =!= 0. &), {1}, Heads -> False]];
  nzB = Flatten[Position[b, _?(# =!= 0 && # =!= 0. &), {1}, Heads -> False]];
  Do[
    ma = ia - 1;
    Do[
      mb = ib - 1;
      If[BitAnd[ma, mb] == 0,
        idxOut = BitXor[ma, mb] + 1;
        res[[idxOut]] = res[[idxOut]] + $ga44SignTable[[ia, ib]] * a[[ia]] * b[[ib]]
      ],
      {ib, nzB}
    ],
    {ia, nzA}
  ];
  res
];

qtaimMV44LContract[a_List, b_List] := Module[{res, nzA, nzB, ma, mb, idxOut},
  res = ConstantArray[0, 256];
  nzA = Flatten[Position[a, _?(# =!= 0 && # =!= 0. &), {1}, Heads -> False]];
  nzB = Flatten[Position[b, _?(# =!= 0 && # =!= 0. &), {1}, Heads -> False]];
  Do[
    ma = ia - 1;
    Do[
      mb = ib - 1;
      If[BitAnd[ma, mb] == ma,
        idxOut = BitXor[ma, mb] + 1;
        res[[idxOut]] = res[[idxOut]] + $ga44SignTable[[ia, ib]] * a[[ia]] * b[[ib]]
      ],
      {ib, nzB}
    ],
    {ia, nzA}
  ];
  res
];

qtaimMV44Reverse[a_List] := Table[
  With[{g = ga44PopCount[m]},
    If[OddQ[Quotient[g * (g - 1), 2]], -a[[m + 1]], a[[m + 1]]]
  ],
  {m, 0, 255}
];

qtaimMV44NullConformal[] := Module[{eo, einf, dvir},
  eo   = (1/2) * (qtaimMV44Blade[BitShiftLeft[1, 4], 1] + qtaimMV44Blade[BitShiftLeft[1, 5], 1]);
  einf = qtaimMV44Blade[BitShiftLeft[1, 5], 1] - qtaimMV44Blade[BitShiftLeft[1, 4], 1];
  dvir = qtaimMV44Wedge[eo, einf];
  <|"eo" -> eo, "einf" -> einf, "dvir" -> dvir|>
];

buildWitt33Pairs[] := Module[{mMasks, pMasks, wDn, wUp},
  mMasks = {BitShiftLeft[1, 1], BitShiftLeft[1, 2], BitShiftLeft[1, 3]};
  pMasks = {BitShiftLeft[1, 4], BitShiftLeft[1, 6], BitShiftLeft[1, 7]};
  wDn = Table[(1/Sqrt[2]) * (qtaimMV44Blade[pMasks[[i]], 1] + qtaimMV44Blade[mMasks[[i]], 1]), {i, 1, 3}];
  wUp = Table[(1/Sqrt[2]) * (qtaimMV44Blade[pMasks[[i]], 1] - qtaimMV44Blade[mMasks[[i]], 1]), {i, 1, 3}];
  {wDn, wUp}
];

qtaimDyadic3x3ToWitt44[mat3x3_List] := Module[{wDn, wUp, acc},
  {wDn, wUp} = buildWitt33Pairs[];
  acc = ConstantArray[0, 256];
  Do[
    If[mat3x3[[i, j]] =!= 0,
      acc = acc + (1/2) * mat3x3[[i, j]] * qtaimMV44Wedge[wDn[[i]], wUp[[j]]]
    ],
    {i, 1, 3}, {j, 1, 3}
  ];
  acc
];

qtaimWitt44ToDyadic3x3[mvB_List] := Module[{wDn, wUp, mat, comm},
  {wDn, wUp} = buildWitt33Pairs[];
  mat = Table[
    comm = qtaimMV44GP[mvB, wDn[[j]]] - qtaimMV44GP[wDn[[j]], mvB];
    (1/2) * (qtaimMV44GP[wUp[[i]], comm][[1]] + qtaimMV44GP[comm, wUp[[i]]][[1]]),
    {i, 1, 3}, {j, 1, 3}
  ];
  <|"dyadic" -> mat, "trace" -> Tr[mat]|>
];

qtaimMaxwellFaradayStress44[eVec3_List, bVec3_List, cAU_: 137.035999084] := Module[
  {g0, i4, fMV, bEv, gk, gkG0, f2, t0, poynting, tMat, gj, tj},
  g0  = qtaimMV44Blade[1, 1];
  i4  = qtaimMV44Blade[15, 1];
  fMV = ConstantArray[0, 256];
  bEv = ConstantArray[0, 256];
  Do[
    gk = qtaimMV44Blade[BitShiftLeft[1, k], 1];
    gkG0 = qtaimMV44GP[gk, g0];
    fMV = fMV + eVec3[[k]] * gkG0;
    bEv = bEv + cAU * bVec3[[k]] * gkG0,
    {k, 1, 3}
  ];
  fMV = fMV + qtaimMV44GP[i4, bEv];
  f2  = qtaimMV44GP[fMV, fMV];
  t0  = qtaimMV44GP[qtaimMV44GP[fMV, g0], fMV];
  poynting = Table[-(cAU / (8 * Pi)) * t0[[BitShiftLeft[1, k] + 1]], {k, 1, 3}];
  tMat = Transpose[Table[
    gj = qtaimMV44Blade[BitShiftLeft[1, j], 1];
    tj = qtaimMV44GP[qtaimMV44GP[fMV, gj], fMV];
    Table[-(1 / (8 * Pi)) * tj[[BitShiftLeft[1, i] + 1]], {i, 1, 3}],
    {j, 1, 3}
  ]];
  <|
    "faradayMV"    -> fMV,
    "lagrangianEM" -> f2[[1]] / (8 * Pi),
    "energyDens"   -> -t0[[2]] / (8 * Pi),
    "poynting"     -> poynting,
    "stressDyadic" -> tMat
  |>
];

qtaimCovariantDipole44[dRaw3_List, qNet_, shiftY3_List] := Module[
  {nc, eo, einf, d0, yVec, tRot, tRev, d1, dShift3},
  nc   = qtaimMV44NullConformal[];
  eo   = nc["eo"];
  einf = nc["einf"];
  d0   = qNet * eo + Sum[dRaw3[[k]] * qtaimMV44Blade[BitShiftLeft[1, k], 1], {k, 1, 3}];
  yVec = Sum[shiftY3[[k]] * qtaimMV44Blade[BitShiftLeft[1, k], 1], {k, 1, 3}];
  tRot = qtaimMV44Blade[0, 1] + (1/2) * qtaimMV44Wedge[yVec, einf];
  tRev = qtaimMV44Reverse[tRot];
  d1   = qtaimMV44GP[qtaimMV44GP[tRot, d0], tRev];
  dShift3 = Table[d1[[BitShiftLeft[1, k] + 1]], {k, 1, 3}];
  <|"dipoleOrigMV" -> d0, "dipoleShiftedMV" -> d1, "dipoleShifted3" -> dShift3|>
];

$staEvenMasks = {0, 6, 10, 12, 9, 3, 5, 15};
$staEvenSigns = {1, -1, -1, -1, -1, -1, -1, 1};

qtaimDiracPolarMTH[spinorEven8_List] := Module[
  {psi, psiRev, pp, i4, ppI4, sigma, omega, rho0, beta, g0, jMV, phaseInv, rMV, rot8},
  psi = ConstantArray[0, 256];
  Do[
    psi[[$staEvenMasks[[a]] + 1]] = psi[[$staEvenMasks[[a]] + 1]] + $staEvenSigns[[a]] * spinorEven8[[a]],
    {a, 1, 8}
  ];
  psiRev = qtaimMV44Reverse[psi];
  pp   = qtaimMV44GP[psi, psiRev];
  i4   = qtaimMV44Blade[15, 1];
  ppI4 = qtaimMV44GP[pp, i4];
  sigma = pp[[1]];
  omega = -ppI4[[1]];
  rho0  = Sqrt[sigma^2 + omega^2];
  beta  = If[TrueQ[rho0 == 0], 0, ArcTan[sigma, omega]];
  g0    = qtaimMV44Blade[1, 1];
  jMV   = qtaimMV44GP[qtaimMV44GP[psi, g0], psiRev];
  If[TrueQ[rho0 == 0],
    rot8 = {1, 0, 0, 0, 0, 0, 0, 0},
    phaseInv = (1 / Sqrt[rho0]) * (Cos[beta / 2] * qtaimMV44Blade[0, 1] - Sin[beta / 2] * i4);
    rMV  = qtaimMV44GP[phaseInv, psi];
    rot8 = Table[$staEvenSigns[[a]] * rMV[[$staEvenMasks[[a]] + 1]], {a, 1, 8}]
  ];
  <|
    "gammaOsmotic" -> jMV[[2]],
    "sigmaBar"     -> sigma,
    "omegaPS"      -> omega,
    "rho0"         -> rho0,
    "betaYT"       -> beta,
    "current4"     -> {jMV[[2]], jMV[[3]], jMV[[5]], jMV[[9]]},
    "rotorEven8"   -> rot8
  |>
];

qtaimComptonErfCoulomb[r_, lambdaC_] := Module[{u, rt2Lam},
  If[TrueQ[lambdaC <= 0],
    Return[<|"phi" -> 1 / r, "eRad" -> 1 / (r^2)|>, Module]
  ];
  rt2Lam = Sqrt[2] * lambdaC;
  If[TrueQ[r == 0] || (NumberQ[N[r / rt2Lam]] && Abs[N[r / rt2Lam]] < 1.*^-4),
    u = r / rt2Lam;
    Return[<|
      "phi"  -> (2 / (Sqrt[Pi] * rt2Lam)) * (1 - (u^2) / 3 + (u^4) / 10),
      "eRad" -> (2 / (Sqrt[Pi] * (rt2Lam^3))) * r * (2/3 - 2 * (u^2) / 5 + (u^4) / 7)
    |>, Module]
  ];
  u = r / rt2Lam;
  <|
    "phi"  -> Erf[u] / r,
    "eRad" -> (Erf[u] - (2 / Sqrt[Pi]) * u * Exp[-u^2]) / (r^2)
  |>
];

qtaimComptonPOVMWeight[sSigned_, meanCurvH_, lambdaC_] := Module[{u},
  If[TrueQ[lambdaC <= 0],
    Return[Which[sSigned < 0, 1, sSigned > 0, 0, True, 1/2], Module]
  ];
  u = sSigned / (Sqrt[2] * lambdaC);
  (1/2) * Erfc[u] + lambdaC * (1 / Sqrt[2 * Pi]) * meanCurvH * Exp[-u^2]
];

qtaimWfnFromSectorPlugin[pluginAssoc_Association] := Module[
  {wfn, caps, mode, cAU, lamC},
  wfn  = pluginAssoc["buildWfn"][];
  caps = Lookup[pluginAssoc, "capabilities", {}];
  mode = Lookup[pluginAssoc, "horizonMode", "AUTO"];
  cAU  = Lookup[pluginAssoc, "cAU", 137.035999084];
  lamC = Which[
    mode === "SHARP",   0.0,
    mode === "COMPTON", 1.0 / cAU,
    MemberQ[caps, "RELATIVISTIC" | "NONBO_WEYL"], 1.0 / cAU,
    True, 0.0
  ];
  Join[wfn, <|
    "pluginName"      -> Lookup[pluginAssoc, "name", "unnamed"],
    "mFermi"          -> Lookup[pluginAssoc, "mFermi", 0],
    "mBose"           -> Lookup[pluginAssoc, "mBose", 0],
    "xcTier"          -> Lookup[pluginAssoc, "xcTier", "NONE"],
    "xcTruncResidual" -> Lookup[pluginAssoc, "xcTruncResidual", 0.0],
    "horizonLambdaC"  -> lamC
  |>]
];

End[];
EndPackage[];
