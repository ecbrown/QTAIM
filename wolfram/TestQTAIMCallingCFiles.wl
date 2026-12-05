(* Part of TestQTAIMCallingC.wls: the bridge calls on files and handles. Expects assertTrue, srcDir, specH2p, wfnH2p
   and a loaded library. *)
dataFile[name_] := FileNameJoin[{srcDir, "tests", "data", name}];

assertTrue[Module[{r = qtaimCLoadWfn[dataFile["no_such_file.wfn"]]}, FailureQ[r] && r["Code"] == -4],
  "load: a missing file is QTAIM_ERR_IO"];
badFile = CreateFile[];
WriteString[badFile, "not a wavefunction\n"]; Close[badFile];
assertTrue[Module[{r = qtaimCLoadWfn[badFile]}, FailureQ[r] && r["Code"] < 0], "load: garbage is refused"];
DeleteFile[badFile];

h2o = qtaimCLoadWfn[dataFile["h2o_rhf_631gs.wfn"]];
info = qtaimCWfnInfo[h2o];
assertTrue[info["nAtoms"] == 3 && Abs[info["nElectrons"] - 10] < 1.*^-6 && info["formatName"] === "WFNClassic" &&
  Sort[info["atomicZ"]] == {1., 1., 8.} && info["xcTierName"] === "HF_EXCHANGE",
  "load: H2O .wfn information " <> ToString[InputForm[KeyDrop[info, "atomXYZ"]]]];
tet = qtaimCWithWfn[dataFile["tetrahedrane_rhf_def2tzvp.wfx"], qtaimCWfnInfo];
assertTrue[tet["nAtoms"] == 8 && Abs[tet["nElectrons"] - 28] < 1.*^-6 && StringContainsQ[tet["formatName"], "WFX"],
  "load: tetrahedrane .wfx information " <> ToString[InputForm[KeyDrop[tet, "atomXYZ"]]]];

(* the two writers, read back: the same density, and coordinates bit for bit *)
specOff = <|specH2p, "atomXYZ" -> {{0.1, -Sqrt[2.0], Pi/7.}, {0.1, -Sqrt[2.0], Pi/7. + 2.0}}|>;
pts = {{0.23, -1.31, 0.64}, {-0.41, -1.19, 1.12}};
ref = qtaimCEvalDensityBatch[specOff, pts, 2, 1, 2, 2];
Do[
  file = CreateFile[];
  assertTrue[w[specOff, file] === 0, "write " <> ToString[w]];
  qtaimCWithWfn[file, Function[{h},
    With[{d = qtaimCEvalDensityBatch[h, pts, 2, 1, 2, 2], i = qtaimCWfnInfo[h]},
      assertTrue[Max[Abs[Flatten[Values /@ d] - Flatten[Values /@ ref]]] < 1.*^-13, "read back density " <> ToString[w]];
      assertTrue[Max[Abs[i["atomXYZ"] - N[specOff["atomXYZ"]]]] <= If[w === qtaimCWriteWideWfn, 0., 1.*^-14],
        "read back coordinates " <> ToString[w]]]]];
  DeleteFile[file],
  {w, {qtaimCWriteWideWfn, qtaimCWriteWFX3}}
];

qtaimCDestroyWfn[h2o];
assertTrue[FailureQ[qtaimCWfnInfo[h2o]] && FailureQ[qtaimCDestroyWfn[h2o]], "a destroyed handle gives Failure"];

(* shapes and refusals before and inside C *)
assertTrue[AllTrue[{<|specH2p, "noC" -> {{1.0}}|>, <|specH2p, "cart" -> 2|>, <|specH2p, "shells" -> {}|>,
    <|specH2p, "atomXYZ" -> {{0.0, 0.0, 0.0}}|>, <|specH2p, "atomXYZ" -> {{0.0, 0.0, 0.0}, {0.0, 0.0, 1.1*^6}}|>},
  FailureQ[qtaimCCreateWfn[#]] &], "bad specs and a coordinate beyond 1e6 bohr are refused"];
assertTrue[FailureQ[qtaimCEvalDensityBatch[specH2p, {{0.0, 0.0}}, 0, 0]], "points of the wrong shape are refused"];

(* pair density: H2 in the same two functions, closed shell *)
specH2 = <|specH2p, "noOcc" -> {2.0}|>;
h = qtaimCCreateWfn[specH2];
probe := qtaimCEvalMaxwellFieldsBatch[h, {{0.1, 0.2, 0.3}}, 0, 2, 2][[1]]["uIQA"];
assertTrue[qtaimCXCInfo[h]["xcTierName"] === "NONE", "a gto handle of two electrons carries no cumulant"];
uHartree = probe;
assertTrue[qtaimCSet1eExactCumulant[h] != 0, "the one-electron cumulant refuses two electrons"];
assertTrue[qtaimCSetRHFExchangeCumulant[h] === 0 && qtaimCXCInfo[h]["xcTierName"] === "HF_EXCHANGE", "RHF exchange"];
uRHF = probe;
assertTrue[Abs[uRHF - uHartree] > 1.*^-6, "exchange changes the IQA integrand"];
assertTrue[qtaimCSetCumulantModes[h, {}] === 0 && Abs[probe - uHartree] < 1.*^-14, "no modes is Hartree only"];
assertTrue[qtaimCSetCumulantModes[h, {<|"lambda" -> -2.0, "aoMat" -> cMO^2 {{1., 1.}, {1., 1.}}|>}] === 0 &&
  Abs[probe - uRHF] < 1.*^-13, "the same exchange as an explicit mode"];
assertTrue[qtaimCSetActive2RDM[h, <|"nAct" -> 1, "rdm1" -> {{2.0}}, "rdm2" -> {2.0}|>] === 0 &&
  qtaimCXCInfo[h]["xcTierName"] === "EXACT_2RDM" && Abs[probe - uRHF] < 1.*^-13, "a determinant given as an active 2-RDM"];
assertTrue[qtaimCSetActive2RDM[h, <|"nAct" -> 1, "refMOs" -> {{cMO, cMO}}, "rdm1" -> {{2.0}}, "rdm2" -> {2.0}|>] === 0 &&
  Abs[probe - uRHF] < 1.*^-13, "active 2-RDM with reference orbitals"];
assertTrue[FailureQ[qtaimCSetActive2RDM[h, <|"nAct" -> 1, "rdm1" -> {{2.0}}, "rdm2" -> {2.0, 0.0}|>]] &&
  FailureQ[qtaimCSetActive2RDM[h, <|"nAct" -> 1, "actIdx" -> {1}, "refMOs" -> {{cMO, cMO}}, "rdm1" -> {{2.0}},
    "rdm2" -> {2.0}|>]], "active 2-RDM sizes are checked"];
assertTrue[qtaimCSetActive2RDM[h, <|"nAct" -> 1, "rdm1" -> {{2.0}}, "rdm2" -> {1.5}|>] === -8 &&
  qtaimCXCInfo[h]["xcTierName"] === "EXACT_2RDM", "a bad trace is refused and leaves an exact 2-RDM in place"];
assertTrue[qtaimCSetXCMetadata[h, 5, 0.0, 0.0] === 0 && qtaimCXCInfo[h]["xcTierName"] === "UNAVAILABLE" &&
  qtaimCEvalMaxwellFieldsBatch[h, {{0.1, 0.2, 0.3}}, 0, 2, 2]["Code"] === -8 &&
  qtaimCIntegrateBasinsSym[h, 8, 8, 8, 1, 1, 1, 2, 4]["Code"] === -8, "an unavailable pair density withholds IQA"];
assertTrue[qtaimCSetRHFExchangeCumulant[h] === 0 && qtaimCXCInfo[h]["xcTierName"] === "HF_EXCHANGE", "a setter restores it"];
qtaimCDestroyWfn[h];

(* bond paths: H2+ from its bond point, C against native *)
bcp = qtaimCCertifyCriticalPoint[specH2p, {0.0, 0.0, 1.05}]["xyz"];
Do[
  pC = qtaimCTraceBondPath[specH2p, bcp, s, 0.02, 400];
  pW = qtaimTraceBondPath[wfnH2p, bcp, s, 0.02, 400];
  assertTrue[pC["terminusAtom0Based"] == If[s > 0, 1, 0] && pW["terminusAtom0Based"] == pC["terminusAtom0Based"] &&
    Length[pC["path"]] == Length[pW["path"]] && Max[Abs[pC["path"] - pW["path"]]] < 1.*^-10,
    "bond path C against native, direction " <> ToString[s]],
  {s, {1, -1}}
];
assertTrue[FailureQ[qtaimCTraceBondPath[specH2p, bcp, 1, 0.0, 400]] && FailureQ[qtaimCTraceBondPath[specH2p, bcp, 1, 0.02, 1]],
  "bond path argument refusals"];

(* symmetry-projected and tolerance basin calls *)
flat = qtaimCIntegrateBasins[specH2p, 10, 16, 20, 1, 2, 4];
sym = qtaimCIntegrateBasinsSym[specH2p, 10, 16, 20, 1, 1, 1, 2, 4];
keys = {"N", "q", "dipole", "volume", "G", "K", "L", "EVirial", "VIQA", "EIQA", "center", "nuclearCharge"};
assertTrue[sym["status"] == flat["status"] && sym["nUniqueComputed"] == 1 &&
  Lookup[sym["atoms"], keys] === Lookup[flat["atoms"], keys] &&
  sym["populationClosureResidual"] === flat["populationClosureResidual"] && sym["totalEIQA"] === flat["totalEIQA"],
  "the decoded struct of qtaim_integrate_basins_sym equals the flat call bit for bit"];
c1 = qtaimCIntegrateBasinsSym[specH2p, 10, 16, 20, 1, 0, 1, 2, 4];
assertTrue[c1["nUniqueComputed"] == 2 && Max[Abs[Lookup[c1["atoms"], "N"] - Lookup[sym["atoms"], "N"]]] < 1.*^-4 &&
  Max[Abs[Lookup[c1["atoms"], "dipole"] - Lookup[sym["atoms"], "dipole"]]] < 1.*^-3, "C1 against maximal symmetry"];
wedge = qtaimCIntegrateBasinsSym[specH2p, 10, 16, 20, 0, 1, 0, 2, 4];
assertTrue[wedge["atoms"][[2]]["N"] == 0. && wedge["atoms"][[1]]["N"] > 0.49, "without unfolding only representatives are filled"];
tolR = qtaimCIntegrateBasinsTol[specH2p, 10, 16, 5.*^-5, 1.*^-5, 0, 2, 4];
one = qtaimCIntegrateAtomAdaptive[specH2p, 0, 10, 16, 5.*^-5, 3.*^-3, 400000, 0, 2, 4];
assertTrue[tolR["status"] == 0 && Abs[tolR["atoms"][[1]]["N"] - one["N"]] === 0. &&
  tolR["errors"][[1]]["nPoints"] == one["report"]["nPoints"] &&
  tolR["errors"][[1]]["radialErrorN"] === one["report"]["radialErrorN"] &&
  tolR["errors"][[1]]["nUnconvergedPanels"] == one["report"]["nUnconvergedPanels"],
  "tolerance call equals the adaptive call atom by atom, report included"];
assertTrue[qtaimCIntegrateBasinsTol[specH2p, 10, 16, 0.0, 1.*^-5, 0, 2, 4]["Code"] === -1, "tolerance must be positive"];
