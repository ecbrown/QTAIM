(* ::Package:: *)
(*
 * QTAIMC.wl — Stack 3: Wolfram Language 15 ForeignFunctionLoad C17 Bridge
 *
 * Calls the compiled ISO C17 library libqtaim.{so,dylib,dll} directly through
 * the public include/QTAIM.h ABI using fixed-width CInt32 / CInt64 / CDouble
 * FFI descriptors (cross-platform across Windows x64, Linux, macOS, and BSD).
 * Zero Wolfram SDK headers exist inside QTAIM.c.
 *
 * SPDX-License-Identifier: MIT
 *)

BeginPackage["QTAIMC`"];

qtaimCLoadLibrary::usage = "qtaimCLoadLibrary[libPath] binds all public QTAIM.h C17 functions via ForeignFunctionLoad.";
qtaimCVersion::usage = "qtaimCVersion[] calls qtaim_version_{major,minor,patch} in libqtaim.";
qtaimCLinalgTier::usage = "qtaimCLinalgTier[] calls qtaim_linalg_tier in libqtaim.";
qtaimCShellNComp::usage = "qtaimCShellNComp[l, cart] calls qtaim_shell_ncomp in libqtaim.";
qtaimCKeithTypeToLXYZ::usage = "qtaimCKeithTypeToLXYZ[ptype] calls qtaim_keith_type_to_lxyz in libqtaim.";
qtaimCLXYZToKeithType::usage = "qtaimCLXYZToKeithType[{lx, ly, lz}] calls qtaim_lxyz_to_keith_type in libqtaim.";
qtaimCBoysBatch::usage = "qtaimCBoysBatch[mMax, tList] calls qtaim_boys_batch in libqtaim.";
qtaimCMDInt1e::usage = "qtaimCMDInt1e[spec] evaluates analytical McMurchie-Davidson S, T, and V_nuc matrices via libqtaim.";
qtaimCEvalDensityBatch::usage = "qtaimCEvalDensityBatch[spec, pts, derivOrder, needKin, backend, nThreads] evaluates rho, grad, hess, lap, G, K, and L via libqtaim.";
qtaimCSearchCriticalPoints::usage = "qtaimCSearchCriticalPoints[spec, rhoFloor, boxMargin, maxRounds, maxCPs, backend, nThreads] calls qtaim_search_critical_points_flat in libqtaim: a sampled critical-point search with its Poincare-Hopf sum as computed (no Wolfram-native mirror).";
qtaimCCertifyCriticalPoint::usage = "qtaimCCertifyCriticalPoint[spec, seedXYZ, halfWidth] calls qtaim_certify_cp_flat in libqtaim.";
qtaimCSymmetricInertia::usage = "qtaimCSymmetricInertia[a, err, tol] calls qtaim_symmetric_inertia in libqtaim.";
qtaimCSpacetimeSylvester4D::usage = "qtaimCSpacetimeSylvester4D[hess4x4, eigTol] calls qtaim_spacetime_sylvester_4d in libqtaim.";
qtaimCEvalMaxwellFieldsBatch::usage = "qtaimCEvalMaxwellFieldsBatch[spec, pts, puncturedAtomA, backend, nThreads] calls qtaim_eval_maxwell_fields_batch in libqtaim.";
qtaimCRayBasinIntegrals::usage = "qtaimCRayBasinIntegrals[spec, atom, dir, tolN, tolE, computeIQA] calls qtaim_ray_basin_integrals.";
qtaimCIntegrateAtomAdaptive::usage = "qtaimCIntegrateAtomAdaptive[spec, atom, nTheta, nPhi, tolN, tolE, maxRays, computeIQA, backend, nThreads] calls qtaim_integrate_atom_adaptive_flat.";
qtaimCIntegrateAttractorBasin::usage = "qtaimCIntegrateAttractorBasin[spec, attractorXYZ, target, nTheta, nPhi, tolN, maxRays, backend, nThreads] calls qtaim_integrate_attractor_basin_flat.";
qtaimCIntegrateDensityBasins::usage = "qtaimCIntegrateDensityBasins[spec, nTheta, nPhi, tolN, maxRays, maxBasins, backend, nThreads] calls qtaim_integrate_density_basins_flat: one basin per maximum listed by the sampled critical-point search, with no completeness guarantee (no Wolfram-native mirror).";
qtaimCIntegrateBasins::usage = "qtaimCIntegrateBasins[spec, nTheta, nPhi, nRad, computeIQA, backend, nThreads] calls qtaim_integrate_basins_flat in libqtaim.";
qtaimCIASGaussMaxwellZeroODE::usage = "qtaimCIASGaussMaxwellZeroODE[spec, atomCup, atomOther, rBallBohr, nCheb, mFourier, backend, nThreads] calls qtaim_ias_gauss_maxwell_zero_ode_flat in libqtaim.";
qtaimCIntegrateBasinsZeroODE::usage = "qtaimCIntegrateBasinsZeroODE[spec, nTheta, nPhi, nRad, computeIQA, backend, nThreads] calls qtaim_integrate_basins_zero_ode_flat in libqtaim; despite the name it uses steepest-ascent ray bisection and a steepest-ascent Becke-grid V_IQA and is not trajectory-free.";
qtaimCCrystalAudit::usage = "qtaimCCrystalAudit[kind, aBohr, nkMP] solves BCC Li or Rock-Salt LiH via libqtaim and returns zero-flux, torus topology, and Symmetry == C1 cell populations.";
qtaimCDyadicWittRoundTrip::usage = "qtaimCDyadicWittRoundTrip[mat3x3] embeds a 3x3 dyadic into G_{4,4,0} Witt bivectors and recovers it via libqtaim.";
qtaimCMaxwellFaradayStress44::usage = "qtaimCMaxwellFaradayStress44[eVec3, bVec3, cAU] calls qtaim_maxwell_faraday_stress44 in libqtaim.";
qtaimCCovariantDipole44::usage = "qtaimCCovariantDipole44[dRaw3, qNet, shiftY3] calls qtaim_covariant_dipole44 in libqtaim.";
qtaimCDiracPolarMTH::usage = "qtaimCDiracPolarMTH[spinorEven8] calls qtaim_dirac_polar_mth in libqtaim.";
qtaimCComptonErfCoulomb::usage = "qtaimCComptonErfCoulomb[r, lambdaC] calls qtaim_compton_erf_coulomb in libqtaim.";
qtaimCH2pLChemMaxDiag::usage = "qtaimCH2pLChemMaxDiag[paramsAssoc] calls qtaim_h2p_lchem_max_diag_flat in libqtaim.";
qtaimCH2pLChemMax::usage = "qtaimCH2pLChemMax[paramsAssoc] calls qtaim_h2p_lchem_max_flat in libqtaim.";

qtaimCWfnHandle::usage = "qtaimCWfnHandle[id] is a live libqtaim wavefunction handle made by qtaimCLoadWfn or qtaimCCreateWfn. Every qtaimC* call that takes a spec Association also takes a handle. Release it with qtaimCDestroyWfn.";
qtaimCLoadWfn::usage = "qtaimCLoadWfn[path] loads a classic .wfn, Wide-WFN or .wfx / QTAIM-WFX-3.0 file with qtaim_wfn_load_file and gives a handle, or Failure with the C status in \"Code\".";
qtaimCCreateWfn::usage = "qtaimCCreateWfn[spec] makes a persistent handle from a spec Association with qtaim_wfn_create_gto.";
qtaimCDestroyWfn::usage = "qtaimCDestroyWfn[handle] releases the handle; later use of it gives Failure.";
qtaimCWithWfn::usage = "qtaimCWithWfn[pathOrSpec, f] applies f to a handle and releases the handle afterwards, also on abort.";
qtaimCWfnInfo::usage = "qtaimCWfnInfo[source] gives atom, AO and electron counts, nuclear charges and coordinates, the pair-density (XC) tier and, for a loaded file, the format, orthonormality error and permutation repair flag.";
qtaimCXCInfo::usage = "qtaimCXCInfo[source] calls qtaim_wfn_xc_info.";
qtaimCSetRHFExchangeCumulant::usage = "qtaimCSetRHFExchangeCumulant[handle] calls qtaim_wfn_set_rhf_exchange_cumulant and gives its status.";
qtaimCSet1eExactCumulant::usage = "qtaimCSet1eExactCumulant[handle] calls qtaim_wfn_set_1e_exact_cumulant and gives its status.";
qtaimCSetCumulantModes::usage = "qtaimCSetCumulantModes[handle, {<|\"lambda\" -> l, \"aoMat\" -> m|>, ...}] calls qtaim_wfn_set_cumulant_modes and gives its status; {} asks for Hartree only.";
qtaimCSetActive2RDM::usage = "qtaimCSetActive2RDM[handle, <|\"nInact\", \"inactIdx\" (0-based, Automatic), \"nAct\", \"actIdx\", \"refMOs\" (None), \"rdm1\" (nAct x nAct), \"rdm2\" (nAct^4, chemist order)|>] calls qtaim_wfn_set_active_2rdm and gives its status.";
qtaimCSetXCMetadata::usage = "qtaimCSetXCMetadata[handle, tier, truncResidual, lambdaC] calls qtaim_wfn_set_xc_metadata and gives its status.";
qtaimCWriteWideWfn::usage = "qtaimCWriteWideWfn[source, path] calls qtaim_wfn_write_wide_wfn and gives its status.";
qtaimCWriteWFX3::usage = "qtaimCWriteWFX3[source, path] calls qtaim_wfn_write_wfx3 and gives its status.";
qtaimCTraceBondPath::usage = "qtaimCTraceBondPath[source, bcpXYZ, dirSign, stepBohr, maxSteps] calls qtaim_trace_bond_path.";
qtaimCIntegrateBasinsSym::usage = "qtaimCIntegrateBasinsSym[source, nTheta, nPhi, nRad, computeIQA, symMode, unfold, backend, nThreads] calls qtaim_integrate_basins_sym (symMode 1 maximal, 0 C1).";
qtaimCIntegrateBasinsTol::usage = "qtaimCIntegrateBasinsTol[source, nTheta, nPhi, tolN, tolL, computeIQA, backend, nThreads] calls qtaim_integrate_basins_tol and gives the atoms and their radial error reports.";

Begin["`Private`"];

If[!AssociationQ[$ffi], $ffi = <||>];
If[!AssociationQ[$ffiSigs], $ffiSigs = <||>];

ptrDoubleType = "RawPointer"::["CDouble"];
ptrInt32Type  = "RawPointer"::["CInt"];

$ffiSigs = <|
  "verMaj"        -> {"qtaim_version_major", {} -> "CInt"},
  "verMin"        -> {"qtaim_version_minor", {} -> "CInt"},
  "verPat"        -> {"qtaim_version_patch", {} -> "CInt"},
  "linalgTier"    -> {"qtaim_linalg_tier", {} -> "CInt"},
  "ncomp"         -> {"qtaim_shell_ncomp", {"CInt", "CInt"} -> "CInt"},
  "keithToL"      -> {"qtaim_keith_type_to_lxyz", {"CInt", ptrInt32Type} -> "CInt"},
  "lToKeith"      -> {"qtaim_lxyz_to_keith_type", {"CInt", "CInt", "CInt"} -> "CInt"},
  "ctxCreate"     -> {"qtaim_ctx_create", {"CInt", "CInt"} -> "OpaqueRawPointer"},
  "ctxDestroy"    -> {"qtaim_ctx_destroy", {"OpaqueRawPointer"} -> "Void"},
  "boysBatch"     -> {"qtaim_boys_batch", {"CInt", "Integer64", ptrDoubleType, ptrDoubleType} -> "CInt"},
  "wfnLoadFile" -> {"qtaim_wfn_load_file", {"RawPointer"::["UnsignedInteger8"], ptrInt32Type, ptrDoubleType, ptrInt32Type, ptrInt32Type} -> "OpaqueRawPointer"},
  "wfnNAtoms"    -> {"qtaim_wfn_natoms", {"OpaqueRawPointer"} -> "CInt"},
  "wfnNElec"     -> {"qtaim_wfn_nelec", {"OpaqueRawPointer"} -> "CDouble"},
  "wfnXCInfo"    -> {"qtaim_wfn_xc_info", {"OpaqueRawPointer", ptrInt32Type, ptrDoubleType, ptrDoubleType} -> "CInt"},
  "wfnSetXCMeta" -> {"qtaim_wfn_set_xc_metadata", {"OpaqueRawPointer", "CInt", "CDouble", "CDouble"} -> "CInt"},
  "wfnSetRHF"    -> {"qtaim_wfn_set_rhf_exchange_cumulant", {"OpaqueRawPointer"} -> "CInt"},
  "wfnSet1e"     -> {"qtaim_wfn_set_1e_exact_cumulant", {"OpaqueRawPointer"} -> "CInt"},
  "wfnSetAct"    -> {"qtaim_wfn_set_active_2rdm", {"OpaqueRawPointer", "CInt", ptrInt32Type, "CInt", ptrInt32Type, "OpaqueRawPointer", ptrDoubleType, ptrDoubleType} -> "CInt"},
  "wfnSetActRef" -> {"qtaim_wfn_set_active_2rdm", {"OpaqueRawPointer", "CInt", ptrInt32Type, "CInt", ptrInt32Type, ptrDoubleType, ptrDoubleType, ptrDoubleType} -> "CInt"},
  "wfnWriteWide" -> {"qtaim_wfn_write_wide_wfn", {"OpaqueRawPointer", "RawPointer"::["UnsignedInteger8"]} -> "CInt"},
  "wfnWriteWFX3" -> {"qtaim_wfn_write_wfx3", {"OpaqueRawPointer", "RawPointer"::["UnsignedInteger8"]} -> "CInt"},
  "traceBondPath" -> {"qtaim_trace_bond_path", {"OpaqueRawPointer", ptrDoubleType, "CInt", "CDouble", "CInt", ptrDoubleType, ptrInt32Type} -> "CInt"},
  "basinsSym"    -> {"qtaim_integrate_basins_sym", {"OpaqueRawPointer", "OpaqueRawPointer", "CInt", "CInt", "CInt", "CInt", "CInt", "CInt",
      "RawPointer"::["Integer64"], ptrInt32Type, "OpaqueRawPointer", ptrDoubleType} -> "CInt"},
  "basinsTol"    -> {"qtaim_integrate_basins_tol", {"OpaqueRawPointer", "OpaqueRawPointer", "CInt", "CInt", "CDouble", "CDouble", "CInt",
      "RawPointer"::["Integer64"], "RawPointer"::["Integer64"]} -> "CInt"},
  "wfnCreate"     -> {"qtaim_wfn_create_gto", {
      "CInt", ptrDoubleType, ptrDoubleType,
      "CInt", ptrInt32Type, ptrInt32Type, ptrInt32Type,
      ptrDoubleType, ptrDoubleType,
      "CInt", "CInt",
      "CInt", ptrDoubleType, ptrDoubleType} -> "OpaqueRawPointer"},
  "wfnSetCumulant" -> {"qtaim_wfn_set_cumulant_modes", {"OpaqueRawPointer", "CInt", ptrDoubleType, ptrDoubleType} -> "CInt"},
  "wfnNAO"         -> {"qtaim_wfn_nao", {"OpaqueRawPointer"} -> "CInt"},
  "wfnDestroy"     -> {"qtaim_wfn_destroy", {"OpaqueRawPointer"} -> "Void"},
  "evalDensityBatch" -> {"qtaim_eval_density_batch", {
      "OpaqueRawPointer", "OpaqueRawPointer",
      "Integer64", ptrDoubleType, "CInt", "CInt",
      ptrDoubleType, ptrDoubleType, ptrDoubleType, ptrDoubleType, ptrDoubleType, ptrDoubleType} -> "CInt"},
  "certifyCPFlat" -> {"qtaim_certify_cp_flat", {"OpaqueRawPointer", ptrDoubleType, "CDouble", ptrDoubleType} -> "CInt"},
  "searchCPFlat"  -> {"qtaim_search_critical_points_flat", {
      "OpaqueRawPointer", "OpaqueRawPointer", "CDouble", "CDouble", "CInt", "CInt", ptrDoubleType, ptrDoubleType} -> "CInt"},
  "symInertia"    -> {"qtaim_symmetric_inertia", {"CInt", ptrDoubleType, ptrDoubleType, "CDouble", ptrInt32Type} -> "CInt"},
  "symInertiaNoErr" -> {"qtaim_symmetric_inertia", {"CInt", ptrDoubleType, "OpaqueRawPointer", "CDouble", ptrInt32Type} -> "CInt"},
  "sylvester4D"   -> {"qtaim_spacetime_sylvester_4d", {ptrDoubleType, "CDouble", ptrInt32Type} -> "CInt"},
  "evalMaxwellBatch" -> {"qtaim_eval_maxwell_fields_batch", {
      "OpaqueRawPointer", "OpaqueRawPointer",
      "Integer64", ptrDoubleType, "CInt",
      ptrDoubleType, ptrDoubleType, ptrDoubleType, ptrDoubleType, ptrDoubleType} -> "CInt"},
  "rayBasinIntegrals" -> {"qtaim_ray_basin_integrals", {
      "OpaqueRawPointer", "CInt", ptrDoubleType, "CDouble", "CDouble", "CInt", ptrDoubleType} -> "CInt"},
  "integrateAtomAdaptiveFlat" -> {"qtaim_integrate_atom_adaptive_flat", {
      "OpaqueRawPointer", "OpaqueRawPointer", "CInt", "CInt", "CInt", "CDouble", "CDouble", "Integer64", "CInt",
      ptrDoubleType, ptrDoubleType} -> "CInt"},
  "attractorBasinFlat" -> {"qtaim_integrate_attractor_basin_flat", {
      "OpaqueRawPointer", "OpaqueRawPointer", "CInt", ptrDoubleType, "CInt", "CInt", "CInt", "CDouble", "Integer64",
      ptrDoubleType, ptrDoubleType} -> "CInt"},
  "densityBasinsFlat" -> {"qtaim_integrate_density_basins_flat", {
      "OpaqueRawPointer", "OpaqueRawPointer", "CInt", "CInt", "CDouble", "Integer64", "CInt",
      ptrDoubleType, ptrDoubleType, ptrDoubleType, ptrDoubleType} -> "CInt"},
  "integrateBasinsFlat" -> {"qtaim_integrate_basins_flat", {
      "OpaqueRawPointer", "OpaqueRawPointer",
      "CInt", "CInt", "CInt", "CInt",
      ptrDoubleType, ptrDoubleType} -> "CInt"},
  "iasZeroODEFlat" -> {"qtaim_ias_gauss_maxwell_zero_ode_flat", {
      "OpaqueRawPointer", "OpaqueRawPointer",
      "CInt", "CInt", "CDouble", "CInt", "CInt",
      ptrDoubleType} -> "CInt"},
  "integrateBasinsZeroODEFlat" -> {"qtaim_integrate_basins_zero_ode_flat", {
      "OpaqueRawPointer", "OpaqueRawPointer",
      "CInt", "CInt", "CInt", "CInt",
      ptrDoubleType, ptrDoubleType} -> "CInt"},
  "mdInt1e"       -> {"qtaim_md_int1e", {"OpaqueRawPointer", ptrDoubleType, ptrDoubleType, ptrDoubleType} -> "CInt"},
  "crystBccLi"    -> {"qtaim_crystal_create_bcc_li", {"CDouble", "CInt"} -> "OpaqueRawPointer"},
  "crystRockLiH"  -> {"qtaim_crystal_create_rocksalt_lih", {"CDouble", "CInt"} -> "OpaqueRawPointer"},
  "crystDestroy"  -> {"qtaim_crystal_destroy", {"OpaqueRawPointer"} -> "Void"},
  "crystWSFlux"   -> {"qtaim_crystal_verify_ws_zero_flux", {"OpaqueRawPointer", "CInt", ptrDoubleType} -> "CInt"},
  "crystTorus"    -> {"qtaim_crystal_torus_topology", {"OpaqueRawPointer", ptrInt32Type, ptrInt32Type} -> "CInt"},
  "crystKInfo"    -> {"qtaim_crystal_kgrid_info", {"OpaqueRawPointer", ptrInt32Type, ptrInt32Type, ptrInt32Type, ptrDoubleType, ptrInt32Type} -> "CInt"},
  "crystIntCell"  -> {"qtaim_crystal_integrate_cell_flat", {"OpaqueRawPointer", "OpaqueRawPointer", "CInt", "CInt", "CInt", "CInt", ptrDoubleType, ptrDoubleType} -> "CInt"},
  "dyadicToWitt"  -> {"qtaim_dyadic3x3_to_witt44", {ptrDoubleType, ptrDoubleType} -> "CInt"},
  "wittToDyadic"  -> {"qtaim_witt44_to_dyadic3x3", {ptrDoubleType, ptrDoubleType, ptrDoubleType} -> "CInt"},
  "faradayStress" -> {"qtaim_maxwell_faraday_stress44", {ptrDoubleType, ptrDoubleType, "CDouble", ptrDoubleType, ptrDoubleType, ptrDoubleType, ptrDoubleType, ptrDoubleType} -> "CInt"},
  "covDipole44"   -> {"qtaim_covariant_dipole44", {ptrDoubleType, "CDouble", ptrDoubleType, ptrDoubleType, ptrDoubleType, ptrDoubleType} -> "CInt"},
  "diracPolar"    -> {"qtaim_dirac_polar_mth", {ptrDoubleType, ptrDoubleType, ptrDoubleType, ptrDoubleType, ptrDoubleType, ptrDoubleType, ptrDoubleType, ptrDoubleType} -> "CInt"},
  "comptonErf"    -> {"qtaim_compton_erf_coulomb", {"CDouble", "CDouble", ptrDoubleType, ptrDoubleType} -> "CInt"},
  "h2pLChemMaxFlat" -> {"qtaim_h2p_lchem_max_flat", {"CInt", "CInt", "CInt", ptrDoubleType, ptrDoubleType} -> "CInt"},
  "h2pLChemDiagFlat" -> {"qtaim_h2p_lchem_max_diag_flat", {"CInt", "CInt", "CInt", ptrDoubleType, ptrDoubleType} -> "CInt"}
|>;

ffi[key_String] := Module[{spec},
  If[!KeyExistsQ[$ffi, key],
    spec = $ffiSigs[key];
    $ffi[key] = ForeignFunctionLoad[$ffiLibPath, spec[[1]], spec[[2]]];
  ];
  $ffi[key]
];

qtaimCLoadLibrary[libPath_String] := Module[{},
  If[!FileExistsQ[libPath],
    Return[Failure["MissingSharedLibrary", <|"Path" -> libPath|>], Module]
  ];
  If[!StringQ[$ffiLibPath] || $ffiLibPath =!= libPath,
    $ffi = <||>;
    $ffiLibPath = libPath;
  ];
  <|"status" -> "loaded", "path" -> libPath, "version" -> qtaimCVersion[], "linalgTier" -> qtaimCLinalgTier[]|>
];

allocDouble[list_List] := RawMemoryExport[N[Flatten[list]], "CDouble"];
allocInt32[list_List]  := RawMemoryExport[ Round[Flatten[list]], "CInt" ];
allocZeroDouble[n_Integer] := RawMemoryExport[ConstantArray[0.0, Max[1, n]], "CDouble"];
allocZeroInt32[n_Integer]  := RawMemoryExport[ConstantArray[0, Max[1, n]], "CInt"];

qtaimCVersion[] := <|
  "major" -> ffi["verMaj"][],
  "minor" -> ffi["verMin"][],
  "patch" -> ffi["verPat"][]
|>;

qtaimCLinalgTier[] := ffi["linalgTier"][];

qtaimCShellNComp[l_Integer, cart_Integer] := ffi["ncomp"][l, cart];

qtaimCKeithTypeToLXYZ[ptype_Integer] := Module[{pOut, rc},
  pOut = allocZeroInt32[3];
  rc = ffi["keithToL"][ptype, pOut];
  If[rc != 0, Return[Failure["CKeithError", <|"Code" -> rc|>], Module]];
  RawMemoryImport[pOut, {"List", 3}]
];

qtaimCLXYZToKeithType[{lx_Integer, ly_Integer, lz_Integer}] := ffi["lToKeith"][lx, ly, lz];

qtaimCBoysBatch[mMax_Integer, tList_List] := Module[{nPts, pT, pOut, rc, flat},
  nPts = Length[tList];
  pT = allocDouble[tList];
  pOut = allocZeroDouble[nPts * (mMax + 1)];
  rc = ffi["boysBatch"][mMax, nPts, pT, pOut];
  flat = RawMemoryImport[pOut, {"List", nPts * (mMax + 1)}];
  If[rc != 0, Return[Failure["CBoysError", <|"Code" -> rc|>], Module]];
  Partition[flat, mMax + 1]
];

(* Wavefunction sources. Every call takes either a spec Association (the one of QTAIM`qtaimCreateGTOWfn; a handle is
   made and released inside the call) or a persistent handle qtaimCWfnHandle[id] from qtaimCLoadWfn / qtaimCCreateWfn.
   C trusts the array sizes it is given, so the shapes are checked here. *)
If[!AssociationQ[$handles], $handles = <||>];
If[!IntegerQ[$handleCount], $handleCount = 0];

nullPtrQ[p_] := MatchQ[p, OpaqueRawPointer[0]];
realsQ[x_] := AllTrue[Flatten[{x}], NumericQ[#] && Element[N[#], Reals] &];
pointsQ[x_] := MatrixQ[x, NumericQ] && Dimensions[x][[2]] === 3 && realsQ[x];
vec3Q[x_] := VectorQ[x, NumericQ] && Length[x] === 3;

(* shape faults of a spec; {} if none. Values (finiteness, exponent range, 1*^6 bohr) are judged by C or below *)
specFault[spec_Association] := Module[{z, xyz, sh, cart, occ, c, nao, modes},
  If[!AllTrue[{"atomicZ", "atomXYZ", "shells", "noOcc", "noC"}, KeyExistsQ[spec, #] &], Return["MissingKey", Module]];
  {z, xyz, sh, occ, c} = Lookup[spec, {"atomicZ", "atomXYZ", "shells", "noOcc", "noC"}];
  cart = Lookup[spec, "cart", 0];
  Which[
    !(VectorQ[z] && Length[z] >= 1), "atomicZ",
    !(MatrixQ[xyz] && Dimensions[xyz] === {Length[z], 3}), "atomXYZ",
    !MemberQ[{0, 1}, cart], "cart",
    !(ListQ[sh] && Length[sh] >= 1 && AllTrue[sh, AssociationQ]), "shells",
    !AllTrue[sh, IntegerQ[#["atom"]] && 1 <= #["atom"] <= Length[z] &], "shellAtom",
    !AllTrue[sh, VectorQ[#["exponents"]] && Length[#["exponents"]] >= 1 && VectorQ[#["coeffs"]] &&
        Length[#["coeffs"]] === Length[#["exponents"]] &], "shellPrimitives",
    !(VectorQ[occ] && Length[occ] >= 1), "noOcc",
    True,
      nao = Total[Map[qtaimCShellNComp[#["l"], cart] &, sh]];
      modes = Lookup[spec, "cumulantModes", Automatic];
      Which[
        !(MatrixQ[c] && Dimensions[c] === {Length[occ], nao}), "noC",
        ListQ[modes] && !modesShapeQ[modes, nao], "cumulantModes",
        True, None]
  ]
];

modesShapeQ[modes_List, nao_] := AllTrue[modes, AssociationQ[#] && NumericQ[#["lambda"]] &&
    MatrixQ[#["aoMat"]] && Dimensions[#["aoMat"]] === {nao, nao} &];

specNumbersQ[spec_Association] := realsQ[{spec["atomicZ"], spec["atomXYZ"], spec["noOcc"], spec["noC"],
      Lookup[spec["shells"], "exponents"], Lookup[spec["shells"], "coeffs"]}] &&
  AllTrue[Flatten[Lookup[spec["shells"], "exponents"]], 1.*^-30 <= N[#] <= 1.*^30 &];

(* a new C handle from a spec, or Failure; the caller releases it *)
newCWfn[spec_Association] := Module[
  {atomicZ, atomXYZ, shells, cart, coeffsNorm, noOcc, noC, ls, fault, wfnPtr, modes, rc},
  ls = If[ListQ[Lookup[spec, "shells"]], Quiet[Lookup[spec["shells"], "l"]], {}];
  (* qtaim_wfn_create_gto returns no handle for angular momentum outside 0..6 *)
  If[!AllTrue[ls, IntegerQ[#] && 0 <= # <= 6 &],
    Return[Failure["UnsupportedAngularMomentum", <|"l" -> ls, "Maximum" -> 6|>], Module]];
  fault = specFault[spec];
  If[fault =!= None, Return[Failure["InvalidSpec", <|"Fault" -> fault|>], Module]];
  (* nor for an exponent outside [1*^-30, 1*^30] or any number that is not real and finite *)
  If[!specNumbersQ[spec], Return[Failure["InvalidNumber", <||>], Module]];
  atomicZ = N[spec["atomicZ"]];
  atomXYZ = N[spec["atomXYZ"]];
  shells = spec["shells"];
  cart = Lookup[spec, "cart", 0];
  coeffsNorm = Lookup[spec, "coeffsAreNorm", 1];
  noOcc = N[spec["noOcc"]];
  noC = N[spec["noC"]];
  wfnPtr = ffi["wfnCreate"][
    Length[atomicZ], allocDouble[atomicZ], allocDouble[atomXYZ],
    Length[shells], allocInt32[Map[#["atom"] - 1 &, shells]], allocInt32[Map[#["l"] &, shells]],
    allocInt32[Map[Length[#["exponents"]] &, shells]],
    allocDouble[Map[#["exponents"] &, shells]], allocDouble[Map[#["coeffs"] &, shells]],
    cart, coeffsNorm,
    Length[noOcc], allocDouble[noOcc], allocDouble[noC]
  ];
  (* C refuses here, among others, a coordinate beyond 1*^6 bohr *)
  If[nullPtrQ[wfnPtr], Return[Failure["CWfnCreateRefused", <||>], Module]];
  modes = Lookup[spec, "cumulantModes", Automatic];
  If[ListQ[modes] && Length[modes] > 0,
    rc = setModesPtr[wfnPtr, modes];
    If[rc != 0,
      ffi["wfnDestroy"][wfnPtr];
      Return[Failure["CCumulantError", <|"Code" -> rc|>], Module]]
  ];
  wfnPtr
];

setModesPtr[wfnPtr_, modes_List] := If[modes === {},
  ffi["wfnSetCumulant"][wfnPtr, 0, allocZeroDouble[1], allocZeroDouble[1]],
  ffi["wfnSetCumulant"][wfnPtr, Length[modes], allocDouble[Map[#["lambda"] &, modes]],
    allocDouble[Map[#["aoMat"] &, modes]]]
];

registerHandle[ptr_, extra_Association] := (
  $handleCount++;
  $handles[$handleCount] = Join[<|"ptr" -> ptr|>, extra];
  qtaimCWfnHandle[$handleCount]
);

withCWfn[qtaimCWfnHandle[id_], bodyFn_] := If[KeyExistsQ[$handles, id],
  bodyFn[$handles[id]["ptr"]],
  Failure["CWfnDestroyed", <|"Handle" -> id|>]
];

withCWfn[spec_Association, bodyFn_] := Module[{ptr = newCWfn[spec]},
  If[FailureQ[ptr], Return[ptr, Module]];
  WithCleanup[bodyFn[ptr], ffi["wfnDestroy"][ptr]]
];

qtaimCCreateWfn[spec_Association] := Module[{ptr = newCWfn[spec]},
  If[FailureQ[ptr], ptr, registerHandle[ptr, <||>]]
];

$formatNames = {"Unknown", "WFNClassic", "WideWFN", "WFX10", "PGAWFX20", "QTAIMWFX3"};

qtaimCLoadWfn[path_String] := Module[{pFmt, pErr, pPerm, pSt, ptr, st, fmt},
  pFmt = allocZeroInt32[1];
  pErr = allocZeroDouble[1];
  pPerm = allocZeroInt32[1];
  pSt = allocZeroInt32[1];
  ptr = ffi["wfnLoadFile"][RawMemoryExport[ExpandFileName[path]], pFmt, pErr, pPerm, pSt];
  st = First[RawMemoryImport[pSt, {"List", 1}]];
  If[nullPtrQ[ptr], Return[Failure["CWfnLoadError", <|"Code" -> st, "Path" -> path|>], Module]];
  fmt = First[RawMemoryImport[pFmt, {"List", 1}]];
  registerHandle[ptr, <|"load" -> <|"path" -> path, "format" -> fmt, "formatName" -> $formatNames[[fmt + 1]],
    "orthoError" -> First[RawMemoryImport[pErr, {"List", 1}]],
    "permRepaired" -> First[RawMemoryImport[pPerm, {"List", 1}]], "status" -> st|>|>]
];

qtaimCDestroyWfn[qtaimCWfnHandle[id_]] := If[KeyExistsQ[$handles, id],
  ffi["wfnDestroy"][$handles[id]["ptr"]];
  KeyDropFrom[$handles, id];
  Null,
  Failure["CWfnDestroyed", <|"Handle" -> id|>]
];

SetAttributes[qtaimCWithWfn, HoldRest];
qtaimCWithWfn[source_, f_] := Module[{h},
  h = Switch[source, _String, qtaimCLoadWfn[source], _Association, qtaimCCreateWfn[source], _, source];
  If[FailureQ[h], Return[h, Module]];
  WithCleanup[f[h], qtaimCDestroyWfn[h]]
];

xcTierNames = {"NONE", "EXACT_2RDM", "LOWRANK_MODES", "KS_DFT", "HF_EXCHANGE", "UNAVAILABLE"};

xcInfoPtr[ptr_] := Module[{pT = allocZeroInt32[1], pR = allocZeroDouble[1], pL = allocZeroDouble[1], rc, t},
  rc = ffi["wfnXCInfo"][ptr, pT, pR, pL];
  If[rc != 0, Return[Failure["CXCInfoError", <|"Code" -> rc|>], Module]];
  t = First[RawMemoryImport[pT, {"List", 1}]];
  <|"xcTier" -> t, "xcTierName" -> If[0 <= t <= 5, xcTierNames[[t + 1]], "?"],
    "truncResidual" -> First[RawMemoryImport[pR, {"List", 1}]], "lambdaC" -> First[RawMemoryImport[pL, {"List", 1}]]|>
];

qtaimCXCInfo[source_] := withCWfn[source, Function[{ptr}, xcInfoPtr[ptr]]];

(* a number as printf writes it, read as a machine number *)
cNumber[s_String] := Module[{p = StringSplit[s, "e"]},
  N[ToExpression[First[p] <> "`30"] 10^If[Length[p] == 2, ToExpression[StringDelete[p[[2]], "+"]], 0]]];

(* C has no accessor for the nuclei of a handle: they are read back from a Wide-WFN written to a temporary file, which
   holds coordinates with 17 digits and charges with 10 decimals *)
geometryPtr[ptr_] := Module[{file, rc, lines, rows},
  file = CreateFile[];
  rc = ffi["wfnWriteWide"][ptr, RawMemoryExport[file]];
  If[rc != 0, DeleteFile[file]; Return[Failure["CGeometryError", <|"Code" -> rc|>], Module]];
  lines = Take[StringSplit[ReadString[file], "\n"], 2 + ffi["wfnNAtoms"][ptr]];
  DeleteFile[file];
  rows = Map[StringSplit, Drop[lines, 2]];
  <|"atomicZ" -> Map[cNumber[#[[-1]]] &, rows],
    "atomXYZ" -> Map[Map[cNumber, #[[5 ;; 7]]] &, rows]|>
];

geometryFor[spec_Association, ptr_] := <|"atomicZ" -> N[spec["atomicZ"]], "atomXYZ" -> N[spec["atomXYZ"]]|>;
geometryFor[_qtaimCWfnHandle, ptr_] := geometryPtr[ptr];

qtaimCWfnInfo[source_] := withCWfn[
  source,
  Function[{ptr},
    Join[
      <|"nAtoms" -> ffi["wfnNAtoms"][ptr], "nAO" -> ffi["wfnNAO"][ptr], "nElectrons" -> ffi["wfnNElec"][ptr]|>,
      geometryPtr[ptr],
      xcInfoPtr[ptr],
      If[MatchQ[source, _qtaimCWfnHandle], Lookup[$handles[First[source]], "load", <||>], <||>]
    ]
  ]
];

(* the setters change a handle, so they take handles only *)
qtaimCSetRHFExchangeCumulant[h_qtaimCWfnHandle] := withCWfn[h, Function[{p}, ffi["wfnSetRHF"][p]]];
qtaimCSet1eExactCumulant[h_qtaimCWfnHandle] := withCWfn[h, Function[{p}, ffi["wfnSet1e"][p]]];
qtaimCSetXCMetadata[h_qtaimCWfnHandle, tier_Integer, resid_, lambdaC_] :=
  withCWfn[h, Function[{p}, ffi["wfnSetXCMeta"][p, tier, N[resid], N[lambdaC]]]];
qtaimCSetCumulantModes[h_qtaimCWfnHandle, modes_List] := withCWfn[h,
  Function[{p},
    If[!modesShapeQ[modes, ffi["wfnNAO"][p]], Failure["InvalidSpec", <|"Fault" -> "cumulantModes"|>],
      setModesPtr[p, modes]]]];

qtaimCSetActive2RDM[h_qtaimCWfnHandle, a_Association] := withCWfn[h,
  Function[{p},
    Module[{nao, nIn, nAct, inIdx, actIdx, ref, d1, d2, pIn, pAct, p1, p2},
      nao = ffi["wfnNAO"][p];
      nIn = Lookup[a, "nInact", 0];
      nAct = Lookup[a, "nAct", 0];
      If[!(IntegerQ[nIn] && IntegerQ[nAct]), Return[Failure["InvalidSpec", <|"Fault" -> "counts"|>], Module]];
      (* negative counts go to C, which refuses them *)
      inIdx = Replace[Lookup[a, "inactIdx", Automatic], Automatic :> Range[0, nIn - 1]];
      actIdx = Replace[Lookup[a, "actIdx", Automatic], Automatic :> Range[nIn, nIn + nAct - 1]];
      ref = Lookup[a, "refMOs", None];
      d1 = Flatten[{Lookup[a, "rdm1", {}]}];
      d2 = Flatten[{Lookup[a, "rdm2", {}]}];
      If[nIn >= 0 && nAct >= 0 && !(VectorQ[inIdx, IntegerQ] && Length[inIdx] === nIn && VectorQ[actIdx, IntegerQ] &&
            Length[actIdx] === nAct && Length[d1] === nAct^2 && Length[d2] === nAct^4),
        Return[Failure["InvalidSpec", <|"Fault" -> "sizes"|>], Module]];
      (* C cannot know the number of rows of the reference orbitals *)
      If[ref =!= None && !(MatrixQ[ref] && Dimensions[ref][[2]] === nao && AllTrue[Join[inIdx, actIdx], # < Length[ref] &]),
        Return[Failure["InvalidSpec", <|"Fault" -> "refMOs"|>], Module]];
      pIn = allocInt32Pad[inIdx];
      pAct = allocInt32Pad[actIdx];
      (* a non-finite value must reach C, which refuses it and withholds the pair density *)
      p1 = allocDoublePad[d1];
      p2 = allocDoublePad[d2];
      If[ref === None,
        ffi["wfnSetAct"][p, nIn, pIn, nAct, pAct, OpaqueRawPointer[0], p1, p2],
        ffi["wfnSetActRef"][p, nIn, pIn, nAct, pAct, allocDouble[ref], p1, p2]
      ]
    ]
  ]
];

allocInt32Pad[l_List] := If[l === {}, allocZeroInt32[1], allocInt32[l]];
allocDoublePad[l_List] := If[l === {}, allocZeroDouble[1], allocDouble[l]];

writeWfn[key_String, source_, path_String] :=
  withCWfn[source, Function[{p}, ffi[key][p, RawMemoryExport[ExpandFileName[path]]]]];
qtaimCWriteWideWfn[source_, path_String] := writeWfn["wfnWriteWide", source, path];
qtaimCWriteWFX3[source_, path_String] := writeWfn["wfnWriteWFX3", source, path];

qtaimCTraceBondPath[source_, bcpXYZ_?vec3Q, dirSign_Integer, stepBohr_: 0.02, maxSteps_Integer: 400] := withCWfn[
  source,
  Function[{ptr},
    Module[{pPath, pTerm, n},
      pPath = allocZeroDouble[3 * Max[2, maxSteps]];
      pTerm = allocZeroInt32[1];
      n = ffi["traceBondPath"][ptr, allocDouble[bcpXYZ], dirSign, N[stepBohr], maxSteps, pPath, pTerm];
      If[n < 0, Return[Failure["CBondPathError", <|"Code" -> n|>], Module]];
      <|"path" -> Partition[RawMemoryImport[pPath, {"List", 3 n}], 3],
        "terminusAtom0Based" -> First[RawMemoryImport[pTerm, {"List", 1}]]|>
    ]
  ]
];

(* qtaim_atom_result is read as 19 eight-byte slots: {atom_index and padding, nuclear_charge, center[3], N, q,
   dipole[3], volume, G, K, L, E_virial, V_IQA, E_IQA, dV_surf, lambda_loc}; there is no flat form of the calls that
   fill it. dV_surf and lambda_loc are not computed by libqtaim and are not returned here. *)
$atomSlots = 19;
bitsToReals[ints_List] := ImportByteArray[ExportByteArray[ints, "Integer64"], "Real64"];
atomStructC[slots_List, i_] := Module[{d = bitsToReals[Rest[slots]]},
  <|"atomIndex" -> i - 1, "nuclearCharge" -> d[[1]], "center" -> d[[2 ;; 4]], atomRowC[d[[5 ;; 16]]]|>
];

qtaimCIntegrateBasinsSym[source_, nTheta_Integer: 14, nPhi_Integer: 28, nRad_Integer: 32, computeIQA_Integer: 1,
  symMode_Integer: 1, unfold_Integer: 1, backend_Integer: 2, nThreads_Integer: 4] := withCWfn[
  source,
  Function[{wfnPtr},
    Module[{ctx, n, pAt, pU, pSum, rc, slots, s},
      n = ffi["wfnNAtoms"][wfnPtr];
      ctx = ffi["ctxCreate"][backend, nThreads];
      pAt = RawMemoryExport[ConstantArray[0, $atomSlots n], "Integer64"];
      pU = allocZeroInt32[1];
      pSum = allocZeroDouble[4];
      rc = ffi["basinsSym"][ctx, wfnPtr, nTheta, nPhi, nRad, computeIQA, symMode, unfold, pAt, pU, OpaqueRawPointer[0], pSum];
      slots = Partition[RawMemoryImport[pAt, {"List", $atomSlots n}], $atomSlots];
      s = RawMemoryImport[pSum, {"List", 4}];
      ffi["ctxDestroy"][ctx];
      If[! MemberQ[{0, -6}, rc], Return[Failure["CBasinSymError", <|"Code" -> rc|>], Module]];
      <|"status" -> rc,
        (* without unfolding the rows of the atoms obtained by symmetry stay zero *)
        "atoms" -> Table[atomStructC[slots[[a]], a], {a, n}],
        "nUniqueComputed" -> First[RawMemoryImport[pU, {"List", 1}]],
        "populationClosureResidual" -> s[[1]], "lagrangianSum" -> s[[2]], "totalEIQA" -> s[[3]], "maxAbsL" -> s[[4]]|>
    ]
  ]
];

qtaimCIntegrateBasinsTol[source_, nTheta_Integer: 14, nPhi_Integer: 28, tolN_: 5.*^-5, tolL_: 1.*^-5,
  computeIQA_Integer: 1, backend_Integer: 2, nThreads_Integer: 4] := withCWfn[
  source,
  Function[{wfnPtr},
    Module[{ctx, n, pAt, pErr, rc, slots, errs},
      n = ffi["wfnNAtoms"][wfnPtr];
      ctx = ffi["ctxCreate"][backend, nThreads];
      pAt = RawMemoryExport[ConstantArray[0, $atomSlots n], "Integer64"];
      (* qtaim_basin_error: {radial_error_N, radial_error_L, n_points, n_unconverged_panels and padding} *)
      pErr = RawMemoryExport[ConstantArray[0, 4 n], "Integer64"];
      rc = ffi["basinsTol"][ctx, wfnPtr, nTheta, nPhi, N[tolN], N[tolL], computeIQA, pAt, pErr];
      slots = Partition[RawMemoryImport[pAt, {"List", $atomSlots n}], $atomSlots];
      errs = Partition[RawMemoryImport[pErr, {"List", 4 n}], 4];
      ffi["ctxDestroy"][ctx];
      If[! MemberQ[{0, -6}, rc], Return[Failure["CBasinTolError", <|"Code" -> rc|>], Module]];
      <|"status" -> rc,
        "atoms" -> Table[atomStructC[slots[[a]], a], {a, n}],
        "errors" -> Table[With[{d = bitsToReals[errs[[a, 1 ;; 2]]]},
          <|"radialErrorN" -> d[[1]], "radialErrorL" -> d[[2]], "nPoints" -> errs[[a, 3]],
            "nUnconvergedPanels" -> BitAnd[errs[[a, 4]], 16^^FFFFFFFF]|>], {a, n}]|>
    ]
  ]
];

qtaimCEvalDensityBatch[
  spec : _Association | _qtaimCWfnHandle,
  pts_List,
  derivOrder_Integer: 0,
  needKin_Integer: 0,
  backend_Integer: 2,
  nThreads_Integer: 2
] := withCWfn[
  spec,
  Function[{wfnPtr},
    Module[{ctx, nPts, pPts, pRho, pGrad, pHess, pLap, pG, pK, rc, rhoL, gradL, hessL, lapL, gL, kL},
      ctx = ffi["ctxCreate"][backend, nThreads];
      If[!pointsQ[pts], ffi["ctxDestroy"][ctx]; Return[Failure["InvalidPoints", <||>], Module]];
      nPts = Length[pts];
      pPts  = allocDouble[pts];
      pRho  = allocZeroDouble[nPts];
      pGrad = allocZeroDouble[3 * nPts];
      pHess = allocZeroDouble[9 * nPts];
      pLap  = allocZeroDouble[nPts];
      pG    = allocZeroDouble[nPts];
      pK    = allocZeroDouble[nPts];
      rc = ffi["evalDensityBatch"][ctx, wfnPtr, nPts, pPts, derivOrder, needKin, pRho, pGrad, pHess, pLap, pG, pK];
      rhoL  = RawMemoryImport[pRho,  {"List", nPts}];
      gradL = Partition[RawMemoryImport[pGrad, {"List", 3 * nPts}], 3];
      hessL = Map[Function[{m}, Partition[m, 3]], Partition[RawMemoryImport[pHess, {"List", 9 * nPts}], 9]];
      lapL  = RawMemoryImport[pLap,  {"List", nPts}];
      gL    = RawMemoryImport[pG,    {"List", nPts}];
      kL    = RawMemoryImport[pK,    {"List", nPts}];
      ffi["ctxDestroy"][ctx];
      If[rc != 0, Return[Failure["CDensityError", <|"Code" -> rc|>], Module]];
      Table[
        <|
          "rho"  -> rhoL[[i]],
          "grad" -> gradL[[i]],
          "hess" -> hessL[[i]],
          "lap"  -> lapL[[i]],
          "G"    -> gL[[i]],
          "K"    -> kL[[i]],
          "L"    -> kL[[i]] - gL[[i]]
        |>,
        {i, 1, nPts}
      ]
    ]
  ]
];

qtaimCCertifyCriticalPoint[spec : _Association | _qtaimCWfnHandle, seedXYZ_List, halfWidth_: 1.*^-4] := withCWfn[
  spec,
  Function[{wfnPtr},
    Module[{pSeed, pBuf, rc, b},
      If[!(vec3Q[seedXYZ] && NumericQ[halfWidth]), Return[Failure["CCPError", <|"Code" -> -1|>], Module]];
      pSeed = allocDouble[seedXYZ];
      pBuf  = allocZeroDouble[14];
      rc = ffi["certifyCPFlat"][wfnPtr, pSeed, N[halfWidth], pBuf];
      b = RawMemoryImport[pBuf, {"List", 14}];
      (* -6: Newton did not converge; the outputs hold the last iterate *)
      If[! MemberQ[{0, -6}, rc], Return[Failure["CCPError", <|"Code" -> rc|>], Module]];
      <|
        "xyz"            -> b[[1 ;; 3]],
        "rho"            -> b[[4]],
        "gradNorm"       -> b[[5]],
        "hessEig"        -> b[[6 ;; 8]],
        "laplacian"      -> b[[9]],
        "krawczykRadius" -> b[[10]],
        "rank"           -> Round[b[[11]]],
        "signature"      -> Round[b[[12]]],
        "type"           -> Round[b[[13]]],
        "localTestPassed" -> Round[b[[14]]],
        "certified"      -> Round[b[[14]]], (* deprecated key *)
        "status"         -> rc
      |>
    ]
  ]
];

qtaimCSearchCriticalPoints[spec : _Association | _qtaimCWfnHandle, rhoFloor_: 0., boxMargin_: 0., maxRounds_Integer: 0,
  maxCPs_Integer: 256, backend_Integer: 2, nThreads_Integer: 3] := withCWfn[
  spec,
  Function[{wfnPtr},
    Module[{ctx, pCPs, pRep, rc, r, flat, cps},
      ctx = ffi["ctxCreate"][backend, nThreads];
      pCPs = allocZeroDouble[14 * maxCPs];
      pRep = allocZeroDouble[20];
      rc = ffi["searchCPFlat"][ctx, wfnPtr, N[rhoFloor], N[boxMargin], maxRounds, maxCPs, pCPs, pRep];
      r = RawMemoryImport[pRep, {"List", 20}];
      flat = RawMemoryImport[pCPs, {"List", 14 * maxCPs}];
      ffi["ctxDestroy"][ctx];
      (* -3 truncated and -6 Poincare-Hopf mismatch still fill the outputs *)
      If[! MemberQ[{0, -3, -6}, rc], Return[Failure["CCPSearchError", <|"Code" -> rc|>], Module]];
      cps = Map[
        Function[{b}, <|"xyz" -> b[[1 ;; 3]], "rho" -> b[[4]], "gradNorm" -> b[[5]], "hessEig" -> b[[6 ;; 8]],
          "laplacian" -> b[[9]], "krawczykRadius" -> b[[10]], "rank" -> Round[b[[11]]], "signature" -> Round[b[[12]]],
          "type" -> Round[b[[13]]], "localTestPassed" -> Round[b[[14]]], "certified" -> Round[b[[14]]]|>],
        Take[Partition[flat, 14], Round[r[[3]]]]
      ];
      <|"status" -> rc, "flags" -> Round[r[[1]]], "nFound" -> Round[r[[2]]], "counts" -> Round[r[[4 ;; 7]]],
        "poincareHopf" -> Round[r[[8]]], "nDegenerate" -> Round[r[[9]]], "rounds" -> Round[r[[11]]],
        "criticalPoints" -> cps|>
    ]
  ]
];

qtaimCSpacetimeSylvester4D[hess4x4_List, eigTol_: 1.*^-10] := Module[{pH, pOut, rc, out},
  pH = allocDouble[hess4x4];
  pOut = allocZeroInt32[2];
  rc = ffi["sylvester4D"][pH, N[eigTol], pOut];
  out = RawMemoryImport[pOut, {"List", 2}];
  (* -6: some eigenvalue is undetermined; the outputs hold the decided ones *)
  If[! MemberQ[{0, -6}, rc], Return[Failure["CSylvesterError", <|"Code" -> rc|>], Module]];
  <|"rank" -> out[[1]], "signature" -> out[[2]], "status" -> rc|>
];

qtaimCSymmetricInertia[a_List, err_: None, tol_: 0.] := Module[{pA, pE, pOut, rc, out},
  pA = allocDouble[a];
  pOut = allocZeroInt32[4];
  rc = If[err === None,
    ffi["symInertiaNoErr"][Length[a], pA, OpaqueRawPointer[0], N[tol], pOut],
    pE = allocDouble[err];
    ffi["symInertia"][Length[a], pA, pE, N[tol], pOut]];
  out = RawMemoryImport[pOut, {"List", 4}];
  If[! MemberQ[{0, -6}, rc], Return[Failure["CInertiaError", <|"Code" -> rc|>], Module]];
  <|"nPos" -> out[[1]], "nNeg" -> out[[2]], "nZero" -> out[[3]], "nUndetermined" -> out[[4]], "status" -> rc|>
];

qtaimCEvalMaxwellFieldsBatch[
  spec : _Association | _qtaimCWfnHandle,
  pts_List,
  puncturedAtomA_Integer: -1,
  backend_Integer: 2,
  nThreads_Integer: 2
] := withCWfn[
  spec,
  Function[{wfnPtr},
    Module[{ctx, nPts, pPts, pPT, pET, pPE, pEE, pU, rc, ptL, etL, peL, eeL, uL},
      ctx = ffi["ctxCreate"][backend, nThreads];
      If[!pointsQ[pts], ffi["ctxDestroy"][ctx]; Return[Failure["InvalidPoints", <||>], Module]];
      nPts = Length[pts];
      pPts = allocDouble[pts];
      pPT  = allocZeroDouble[nPts];
      pET  = allocZeroDouble[3 * nPts];
      pPE  = allocZeroDouble[nPts];
      pEE  = allocZeroDouble[3 * nPts];
      pU   = allocZeroDouble[nPts];
      rc = ffi["evalMaxwellBatch"][ctx, wfnPtr, nPts, pPts, puncturedAtomA, pPT, pET, pPE, pEE, pU];
      ptL = RawMemoryImport[pPT, {"List", nPts}];
      etL = Partition[RawMemoryImport[pET, {"List", 3 * nPts}], 3];
      peL = RawMemoryImport[pPE, {"List", nPts}];
      eeL = Partition[RawMemoryImport[pEE, {"List", 3 * nPts}], 3];
      uL  = RawMemoryImport[pU,  {"List", nPts}];
      ffi["ctxDestroy"][ctx];
      If[rc != 0, Return[Failure["CMaxwellError", <|"Code" -> rc|>], Module]];
      Table[
        <|
          "phiTot" -> ptL[[i]],
          "ETot"   -> etL[[i]],
          "phiE"   -> peL[[i]],
          "EE"     -> eeL[[i]],
          "uIQA"   -> uL[[i]]
        |>,
        {i, 1, nPts}
      ]
    ]
  ]
];

qtaimCRayBasinIntegrals[spec : _Association | _qtaimCWfnHandle, atom_Integer, dir_List, tolN_, tolE_, computeIQA_Integer] := withCWfn[
  spec,
  Function[{wfnPtr},
    Module[{pDir, pOut, rc},
      If[!vec3Q[dir], Return[Failure["CRayError", <|"Code" -> -1|>], Module]];
      pDir = allocDouble[N[dir]];
      pOut = allocZeroDouble[11];
      rc = ffi["rayBasinIntegrals"][wfnPtr, atom, pDir, N[tolN], N[tolE], computeIQA, pOut];
      If[rc != 0, Return[Failure["CRayError", <|"Code" -> rc|>], Module]];
      RawMemoryImport[pOut, {"List", 11}]
    ]
  ]
];

qtaimCIntegrateAtomAdaptive[spec : _Association | _qtaimCWfnHandle, atom_Integer, nTheta_Integer: 24, nPhi_Integer: 48,
  tolN_: 5.*^-5, tolE_: 3.*^-3, maxRays_Integer: 400000, computeIQA_Integer: 1, backend_Integer: 2,
  nThreads_Integer: 4] := withCWfn[
  spec,
  Function[{wfnPtr},
    Module[{ctx, pAt, pRep, rc, b, r},
      ctx = ffi["ctxCreate"][backend, nThreads];
      pAt = allocZeroDouble[14];
      pRep = allocZeroDouble[9];
      rc = ffi["integrateAtomAdaptiveFlat"][ctx, wfnPtr, atom, nTheta, nPhi, N[tolN], N[tolE], maxRays, computeIQA, pAt, pRep];
      b = RawMemoryImport[pAt, {"List", 14}];
      r = RawMemoryImport[pRep, {"List", 9}];
      ffi["ctxDestroy"][ctx];
      If[rc != 0, Return[Failure["CBasinError", <|"Code" -> rc|>], Module]];
      <|"atomIndex" -> atom, atomRowC[b], "report" -> basinReportC[r]|>
    ]
  ]
];

atomRowC[b_] := <|"N" -> b[[1]], "q" -> b[[2]], "dipole" -> b[[3 ;; 5]], "volume" -> b[[6]], "G" -> b[[7]],
  "K" -> b[[8]], "L" -> b[[9]], "EVirial" -> b[[10]], "VIQA" -> b[[11]], "EIQA" -> b[[12]]|>;

basinReportC[r_] := <|"radialErrorN" -> r[[1]], "radialErrorL" -> r[[2]], "radialErrorE" -> r[[3]],
  "angularErrorN" -> r[[4]], "angularErrorE" -> r[[5]], "nRays" -> Round[r[[6]]], "nPoints" -> Round[r[[7]]],
  "nUnconvergedPanels" -> Round[r[[8]]], "converged" -> Round[r[[9]]]|>;

qtaimCIntegrateAttractorBasin[spec : _Association | _qtaimCWfnHandle, attractors_List, target_Integer, nTheta_Integer: 24,
  nPhi_Integer: 48, tolN_: 5.*^-5, maxRays_Integer: 400000, backend_Integer: 2, nThreads_Integer: 4] := withCWfn[
  spec,
  Function[{wfnPtr},
    Module[{ctx, pX, pAt, pRep, rc, b, r},
      If[!pointsQ[attractors] && !(MatrixQ[attractors] && Dimensions[attractors][[2]] === 3),
        Return[Failure["CBasinError", <|"Code" -> -1|>], Module]];
      ctx = ffi["ctxCreate"][backend, nThreads];
      pX = allocDouble[attractors];
      pAt = allocZeroDouble[14];
      pRep = allocZeroDouble[9];
      rc = ffi["attractorBasinFlat"][ctx, wfnPtr, Length[attractors], pX, target, nTheta, nPhi, N[tolN], maxRays,
        pAt, pRep];
      b = RawMemoryImport[pAt, {"List", 14}];
      r = RawMemoryImport[pRep, {"List", 9}];
      ffi["ctxDestroy"][ctx];
      If[rc != 0, Return[Failure["CBasinError", <|"Code" -> rc|>], Module]];
      <|"atomIndex" -> target, atomRowC[b], "report" -> basinReportC[r]|>
    ]
  ]
];

qtaimCIntegrateDensityBasins[spec : _Association | _qtaimCWfnHandle, nTheta_Integer: 24, nPhi_Integer: 48, tolN_: 5.*^-5,
  maxRays_Integer: 400000, maxBasins_Integer: 64, backend_Integer: 2, nThreads_Integer: 4] := withCWfn[
  spec,
  Function[{wfnPtr},
    Module[{ctx, pAt, pCen, pRep, pSum, rc, rows, centers, reps, s, n},
      ctx = ffi["ctxCreate"][backend, nThreads];
      pAt = allocZeroDouble[14 * maxBasins];
      pCen = allocZeroDouble[3 * maxBasins];
      pRep = allocZeroDouble[9 * maxBasins];
      pSum = allocZeroDouble[14];
      rc = ffi["densityBasinsFlat"][ctx, wfnPtr, nTheta, nPhi, N[tolN], maxRays, maxBasins, pAt, pCen, pRep, pSum];
      rows = Partition[RawMemoryImport[pAt, {"List", 14 * maxBasins}], 14];
      centers = Partition[RawMemoryImport[pCen, {"List", 3 * maxBasins}], 3];
      reps = Partition[RawMemoryImport[pRep, {"List", 9 * maxBasins}], 9];
      s = RawMemoryImport[pSum, {"List", 14}];
      ffi["ctxDestroy"][ctx];
      (* -3 and -6 come with a summary; other codes carry no result *)
      If[! MemberQ[{0, -3, -6}, rc], Return[Failure["CDensityBasinsError", <|"Code" -> rc|>], Module]];
      n = Round[s[[5]]];
      <|"status" -> rc, "flags" -> Round[s[[1]]], "nAttractors" -> Round[s[[2]]], "nNuclear" -> Round[s[[3]]],
        "nNonNuclear" -> Round[s[[4]]], "sumN" -> s[[9]], "nElectrons" -> s[[10]], "closureResidual" -> s[[11]],
        "sumL" -> s[[12]], "maxAbsL" -> s[[13]], "searchFlags" -> Round[s[[14]]],
        "basins" -> Table[<|"atomIndex" -> i - 1, "center" -> centers[[i]], atomRowC[rows[[i]]],
          "report" -> basinReportC[reps[[i]]]|>, {i, n}]|>
    ]
  ]
];

qtaimCIntegrateBasins[
  spec : _Association | _qtaimCWfnHandle,
  nTheta_Integer: 14,
  nPhi_Integer: 28,
  nRad_Integer: 32,
  computeIQA_Integer: 1,
  backend_Integer: 2,
  nThreads_Integer: 4
] := withCWfn[
  spec,
  Function[{wfnPtr},
    Module[{ctx, nAtoms, pAtoms, pSum, rc, rows, sum4, atomicZ, atomXYZ, atomsOut, geom},
      geom = geometryFor[spec, wfnPtr];
      If[FailureQ[geom], Return[geom, Module]];
      ctx = ffi["ctxCreate"][backend, nThreads];
      atomicZ = geom["atomicZ"];
      atomXYZ = geom["atomXYZ"];
      nAtoms = Length[atomicZ];
      pAtoms = allocZeroDouble[14 * nAtoms];
      pSum   = allocZeroDouble[4];
      rc = ffi["integrateBasinsFlat"][ctx, wfnPtr, nTheta, nPhi, nRad, computeIQA, pAtoms, pSum];
      rows = Partition[RawMemoryImport[pAtoms, {"List", 14 * nAtoms}], 14];
      sum4 = RawMemoryImport[pSum, {"List", 4}];
      ffi["ctxDestroy"][ctx];
      (* -6: some basin is not converged; every result is present *)
      If[! MemberQ[{0, -6}, rc], Return[Failure["CBasinError", <|"Code" -> rc|>], Module]];
      atomsOut = Table[
        <|
          "atomIndex"     -> a - 1,
          "nuclearCharge" -> atomicZ[[a]],
          "center"        -> atomXYZ[[a]],
          "N"             -> rows[[a, 1]],
          "q"             -> rows[[a, 2]],
          "dipole"        -> rows[[a, 3 ;; 5]],
          "volume"        -> rows[[a, 6]],
          "G"             -> rows[[a, 7]],
          "K"             -> rows[[a, 8]],
          "L"             -> rows[[a, 9]],
          "EVirial"       -> rows[[a, 10]],
          "VIQA"          -> rows[[a, 11]],
          "EIQA"          -> rows[[a, 12]]
        |>,
        {a, 1, nAtoms}
      ];
      <|
        "status"                    -> rc,
        "atoms"                     -> atomsOut,
        "populationClosureResidual" -> sum4[[1]],
        "lagrangianSum"             -> sum4[[2]],
        "totalEIQA"                 -> sum4[[3]],
        "maxAbsL"                   -> sum4[[4]]
      |>
    ]
  ]
];

qtaimCIASGaussMaxwellZeroODE[
  spec : _Association | _qtaimCWfnHandle,
  atomCup_Integer,
  atomOther_Integer,
  rBallBohr_: 4.8,
  nCheb_Integer: 8,
  mFourier_Integer: 2,
  backend_Integer: 2,
  nThreads_Integer: 4
] := withCWfn[
  spec,
  Function[{wfnPtr},
    Module[{ctx, pOut, rc, b},
      ctx = ffi["ctxCreate"][backend, nThreads];
      pOut = allocZeroDouble[15];
      rc = ffi["iasZeroODEFlat"][ctx, wfnPtr, atomCup, atomOther, N[rBallBohr], nCheb, mFourier, pOut];
      b = RawMemoryImport[pOut, {"List", 15}];
      ffi["ctxDestroy"][ctx];
      If[rc != 0, Return[Failure["CIASZeroODEError", <|"Code" -> rc|>], Module]];
      <|
        "bcpXYZ"         -> b[[1 ;; 3]],
        "bcpRho"         -> b[[4]],
        "r0BCP"          -> b[[5]],
        "rBall"          -> b[[6]],
        "rmsZeroFluxCos" -> b[[7]],
        "fluxIAS"        -> b[[8]],
        "fluxCap"        -> b[[9]],
        "QNet"           -> b[[10]],
        "NElec"          -> b[[11]],
        "LDefect2D"      -> b[[12]],
        "iasArea"        -> b[[13]],
        "nIters"         -> Round[b[[14]]],
        "mirrorExact"    -> Round[b[[15]]]
      |>
    ]
  ]
];

qtaimCIntegrateBasinsZeroODE[
  spec : _Association | _qtaimCWfnHandle,
  nTheta_Integer: 14,
  nPhi_Integer: 28,
  nRad_Integer: 32,
  computeIQA_Integer: 1,
  backend_Integer: 2,
  nThreads_Integer: 4
] := withCWfn[
  spec,
  Function[{wfnPtr},
    Module[{ctx, nAtoms, pAtoms, pSum, rc, rows, sum4, atomicZ, atomXYZ, atomsOut, geom},
      geom = geometryFor[spec, wfnPtr];
      If[FailureQ[geom], Return[geom, Module]];
      ctx = ffi["ctxCreate"][backend, nThreads];
      atomicZ = geom["atomicZ"];
      atomXYZ = geom["atomXYZ"];
      nAtoms = Length[atomicZ];
      pAtoms = allocZeroDouble[14 * nAtoms];
      pSum   = allocZeroDouble[4];
      rc = ffi["integrateBasinsZeroODEFlat"][ctx, wfnPtr, nTheta, nPhi, nRad, computeIQA, pAtoms, pSum];
      rows = Partition[RawMemoryImport[pAtoms, {"List", 14 * nAtoms}], 14];
      sum4 = RawMemoryImport[pSum, {"List", 4}];
      ffi["ctxDestroy"][ctx];
      (* -6: some basin is not converged; every result is present *)
      If[! MemberQ[{0, -6}, rc], Return[Failure["CBasinZeroODEError", <|"Code" -> rc|>], Module]];
      atomsOut = Table[
        <|
          "atomIndex"     -> a - 1,
          "nuclearCharge" -> atomicZ[[a]],
          "center"        -> atomXYZ[[a]],
          "N"             -> rows[[a, 1]],
          "q"             -> rows[[a, 2]],
          "dipole"        -> rows[[a, 3 ;; 5]],
          "volume"        -> rows[[a, 6]],
          "G"             -> rows[[a, 7]],
          "K"             -> rows[[a, 8]],
          "L"             -> rows[[a, 9]],
          "EVirial"       -> rows[[a, 10]],
          "VIQA"          -> rows[[a, 11]],
          "EIQA"          -> rows[[a, 12]]
        |>,
        {a, 1, nAtoms}
      ];
      <|
        "status"                    -> rc,
        "atoms"                     -> atomsOut,
        "populationClosureResidual" -> sum4[[1]],
        "lagrangianSum"             -> sum4[[2]],
        "totalEIQA"                 -> sum4[[3]],
        "maxAbsL"                   -> sum4[[4]]
      |>
    ]
  ]
];

qtaimCMDInt1e[spec : _Association | _qtaimCWfnHandle] := withCWfn[
  spec,
  Function[{wfnPtr},
    Module[{nao, pS, pT, pV, rc},
      nao = ffi["wfnNAO"][wfnPtr];
      pS = allocZeroDouble[nao * nao];
      pT = allocZeroDouble[nao * nao];
      pV = allocZeroDouble[nao * nao];
      rc = ffi["mdInt1e"][wfnPtr, pS, pT, pV];
      If[rc != 0, Return[Failure["CMDInt1eError", <|"Code" -> rc|>], Module]];
      <|
        "S"    -> Partition[RawMemoryImport[pS, {"List", nao * nao}], nao],
        "T"    -> Partition[RawMemoryImport[pT, {"List", nao * nao}], nao],
        "Vnuc" -> Partition[RawMemoryImport[pV, {"List", nao * nao}], nao]
      |>
    ]
  ]
];

qtaimCCrystalAudit[kind_String, aBohr_: 6.597, nkMP_Integer: 0] := Module[
  {crPtr, nBasis, ctx, pFlux, pNBRC, pEuler, pDim, pNK3, pNKTot, pGap, pMet,
   pSym, pSumS, pC1, pSumC, flux, nbrc, euler, nk3, isMet, gap, symRows, c1Rows},
  crPtr = If[kind === "BCC_Li",
    nBasis = 1; ffi["crystBccLi"][N[aBohr], nkMP],
    nBasis = 2; ffi["crystRockLiH"][N[aBohr], nkMP]
  ];
  ctx = ffi["ctxCreate"][2, 4];
  pFlux  = allocZeroDouble[2];
  pNBRC  = allocZeroInt32[4];
  pEuler = allocZeroInt32[1];
  pDim   = allocZeroInt32[1];
  pNK3   = allocZeroInt32[3];
  pNKTot = allocZeroInt32[1];
  pGap   = allocZeroDouble[1];
  pMet   = allocZeroInt32[1];
  pSym   = allocZeroDouble[8 * nBasis];
  pSumS  = allocZeroDouble[3];
  pC1    = allocZeroDouble[8 * nBasis];
  pSumC  = allocZeroDouble[3];

  ffi["crystWSFlux"][crPtr, 4, pFlux];
  ffi["crystTorus"][crPtr, pNBRC, pEuler];
  ffi["crystKInfo"][crPtr, pDim, pNK3, pNKTot, pGap, pMet];
  ffi["crystIntCell"][ctx, crPtr, 12, 20, 20, 1, pSym, pSumS];
  ffi["crystIntCell"][ctx, crPtr, 12, 20, 20, 0, pC1,  pSumC];

  flux    = RawMemoryImport[pFlux,  {"List", 2}];
  nbrc    = RawMemoryImport[pNBRC,  {"List", 4}];
  euler   = First[RawMemoryImport[pEuler, {"List", 1}]];
  nk3     = RawMemoryImport[pNK3,   {"List", 3}];
  gap     = First[RawMemoryImport[pGap,   {"List", 1}]];
  isMet   = First[RawMemoryImport[pMet,   {"List", 1}]];
  symRows = Partition[RawMemoryImport[pSym, {"List", 8 * nBasis}], 8];
  c1Rows  = Partition[RawMemoryImport[pC1,  {"List", 8 * nBasis}], 8];

  ffi["ctxDestroy"][ctx];
  ffi["crystDestroy"][crPtr];
  <|
    "crystal"             -> kind,
    "aBohr"               -> N[aBohr],
    "autoKGrid"           -> nk3,
    "isMetallic"          -> isMet,
    "bandGapHa"           -> gap,
    "maxMirrorNormalFlux" -> Max[flux],
    "torusNBRC"           -> nbrc,
    "torusEulerChi"       -> euler,
    "N_SymMaximal"        -> symRows[[All, 2]],
    "N_ExplicitC1"        -> c1Rows[[All, 2]],
    "q_SymMaximal"        -> symRows[[All, 3]],
    "L_SymMaximal"        -> symRows[[All, 7]],
    "rBCP_Bohr"           -> symRows[[1, 8]],
    "SymVsC1_MaxPopDiff"  -> Max[Abs[symRows[[All, 2]] - c1Rows[[All, 2]]]]
  |>
];

qtaimCDyadicWittRoundTrip[mat3x3_List] := Module[{pM, pB, pOut, pTr},
  pM   = allocDouble[mat3x3];
  pB   = allocZeroDouble[256];
  pOut = allocZeroDouble[9];
  pTr  = allocZeroDouble[1];
  ffi["dyadicToWitt"][pM, pB];
  ffi["wittToDyadic"][pB, pOut, pTr];
  <|
    "wittMV" -> RawMemoryImport[pB, {"List", 256}],
    "dyadic" -> Partition[RawMemoryImport[pOut, {"List", 9}], 3],
    "trace"  -> First[RawMemoryImport[pTr, {"List", 1}]]
  |>
];

qtaimCMaxwellFaradayStress44[eVec3_List, bVec3_List, cAU_: 137.035999084] := Module[
  {pE, pB, pF, pL, pU, pS, pT},
  pE = allocDouble[eVec3];
  pB = allocDouble[bVec3];
  pF = allocZeroDouble[256];
  pL = allocZeroDouble[1];
  pU = allocZeroDouble[1];
  pS = allocZeroDouble[3];
  pT = allocZeroDouble[9];
  ffi["faradayStress"][pE, pB, N[cAU], pF, pL, pU, pS, pT];
  <|
    "faradayMV"    -> RawMemoryImport[pF, {"List", 256}],
    "lagrangianEM" -> First[RawMemoryImport[pL, {"List", 1}]],
    "energyDens"   -> First[RawMemoryImport[pU, {"List", 1}]],
    "poynting"     -> RawMemoryImport[pS, {"List", 3}],
    "stressDyadic" -> Partition[RawMemoryImport[pT, {"List", 9}], 3]
  |>
];

qtaimCCovariantDipole44[dRaw3_List, qNet_, shiftY3_List] := Module[{pD, pY, pD0, pD1, pSh},
  pD  = allocDouble[dRaw3];
  pY  = allocDouble[shiftY3];
  pD0 = allocZeroDouble[256];
  pD1 = allocZeroDouble[256];
  pSh = allocZeroDouble[3];
  ffi["covDipole44"][pD, N[qNet], pY, pD0, pD1, pSh];
  <|
    "dipoleOrigMV"    -> RawMemoryImport[pD0, {"List", 256}],
    "dipoleShiftedMV" -> RawMemoryImport[pD1, {"List", 256}],
    "dipoleShifted3"  -> RawMemoryImport[pSh, {"List", 3}]
  |>
];

qtaimCDiracPolarMTH[spinorEven8_List] := Module[{pSp, pG, pS, pO, pR0, pBe, pJ4, pR8},
  pSp = allocDouble[spinorEven8];
  pG  = allocZeroDouble[1];
  pS  = allocZeroDouble[1];
  pO  = allocZeroDouble[1];
  pR0 = allocZeroDouble[1];
  pBe = allocZeroDouble[1];
  pJ4 = allocZeroDouble[4];
  pR8 = allocZeroDouble[8];
  ffi["diracPolar"][pSp, pG, pS, pO, pR0, pBe, pJ4, pR8];
  <|
    "gammaOsmotic" -> First[RawMemoryImport[pG,  {"List", 1}]],
    "sigmaBar"     -> First[RawMemoryImport[pS,  {"List", 1}]],
    "omegaPS"      -> First[RawMemoryImport[pO,  {"List", 1}]],
    "rho0"         -> First[RawMemoryImport[pR0, {"List", 1}]],
    "betaYT"       -> First[RawMemoryImport[pBe, {"List", 1}]],
    "current4"     -> RawMemoryImport[pJ4, {"List", 4}],
    "rotorEven8"   -> RawMemoryImport[pR8, {"List", 8}]
  |>
];

qtaimCComptonErfCoulomb[r_, lambdaC_] := Module[{pPhi, pE},
  pPhi = allocZeroDouble[1];
  pE   = allocZeroDouble[1];
  ffi["comptonErf"][N[r], N[lambdaC], pPhi, pE];
  <|
    "phi"  -> First[RawMemoryImport[pPhi, {"List", 1}]],
    "eRad" -> First[RawMemoryImport[pE,   {"List", 1}]]
  |>
];

$h2pLChemResultKeys = {
  "EBO", "alphaPar", "alphaPerp", "EDBOC", "EnonBOShift",
  "NAtom1", "NAtom2", "zBCP", "rhoBCP", "lapBCP",
  "Efns", "EDiracShift", "ErecoilRel", "EQEDTot", "EcavityPF",
  "EtotalMax", "EIQA1", "EIQA2", "reAlphaW", "imAlphaW",
  "betaZZZ", "alphaPrimeXY", "deltaGParPPM", "deltaGPerpPPM",
  "bF1MHz", "bF2MHz", "NQCCDkHz", "gRot", "nPhoton", "gSuperNorm"
};

$h2pLChemDiagKeys = {
  "NResidual", "NErrorEstimate", "EelAtom1", "EelAtom2", "EelResidual", "EIQAResidual",
  "surfaceEtaEnd", "surfaceXiFrozen", "unsupportedFlags", "empiricalFlags"
};

qtaimCH2pLChemMax[] := qtaimCH2pLChemMax[<||>];

qtaimCH2pLChemMax[paramsAssoc_Association] :=
  h2pLChemCall["h2pLChemMaxFlat", $h2pLChemResultKeys, paramsAssoc];

qtaimCH2pLChemMaxDiag[paramsAssoc_Association] :=
  h2pLChemCall["h2pLChemDiagFlat", $h2pLChemDiagKeys, paramsAssoc];

h2pLChemCall[symbol_String, keys_List, paramsAssoc_Association] := Module[
  {isHD, fl, jRot, dials, pDials, pOut, rc, b},
  isHD  = Round[Lookup[paramsAssoc, "isHDPlus", 0]];
  fl    = BitAnd[Round[Lookup[paramsAssoc, "rungFlags", 32767]], 32767];
  jRot  = Round[Lookup[paramsAssoc, "JRot", 0]];
  dials = N[{
    Lookup[paramsAssoc, "RBohr", 2.0],
    Lookup[paramsAssoc, "FzAU", 0.0],
    Lookup[paramsAssoc, "FxAU", 0.0],
    Lookup[paramsAssoc, "BzAU", 0.0],
    Lookup[paramsAssoc, "omegaAU", 0.0],
    Lookup[paramsAssoc, "gammaDampAU", 0.01],
    Lookup[paramsAssoc, "lambdaCavAU", 0.0],
    Lookup[paramsAssoc, "omegaCavAU", 0.435],
    Lookup[paramsAssoc, "cAU", 137.035999084]
  }];
  pDials = allocDouble[dials];
  pOut   = allocZeroDouble[Length[keys]];
  rc     = ffi[symbol][isHD, fl, jRot, pDials, pOut];
  b      = RawMemoryImport[pOut, {"List", Length[keys]}];
  If[rc != 0, Return[Failure["CH2pLChemError", <|"Code" -> rc|>], Module]];
  AssociationThread[keys, Map[If[NumberQ[#], #, Indeterminate] &, b]]
];

End[];
EndPackage[];
