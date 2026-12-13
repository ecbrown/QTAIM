cmake_minimum_required(VERSION 3.20)
project(QTAIM VERSION 1.12.1 LANGUAGES C)

# Strictly out-of-source build guard (CONVENTIONS.md Section 1: build products & .nb never in source)
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
  message(FATAL_ERROR "In-source builds are forbidden by CONVENTIONS.md. Use: cmake -B build -G Ninja")
endif()

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Build optimized with debug symbols unless a build type is given; use Debug only to debug.
# Multi-config generators (e.g. Visual Studio) choose per build.
get_property(QTAIM_MULTI_CONFIG GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if(NOT QTAIM_MULTI_CONFIG AND NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Build type: Debug, Release, RelWithDebInfo or MinSizeRel" FORCE)
  set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS Debug Release RelWithDebInfo MinSizeRel)
endif()

# Threaded tests use every processor (tests/qtaim_test_threads.h): overload is acceptable, idle cores are not.
include(ProcessorCount)
ProcessorCount(QTAIM_TEST_THREAD_COUNT)
if(NOT QTAIM_TEST_THREAD_COUNT OR QTAIM_TEST_THREAD_COUNT LESS 1)
  set(QTAIM_TEST_THREAD_COUNT 1)
endif()

option(QTAIM_ENABLE_OPENMP "Enable OpenMP parallel backend alongside native OS threads" ON)
option(QTAIM_USE_SYSTEM_BLAS "Tier 1: Use system BLAS and LAPACK when available" ON)
option(QTAIM_FETCH_LAPACK "Tier 2: Fetch Reference-LAPACK when system BLAS/LAPACK is absent" OFF)
option(QTAIM_ENABLE_WOLFRAM "Enable Wolfram Language 15 native, FFI, and out-of-source .nb targets" ON)
option(QTAIM_ENABLE_HDF5 "Enable aimh5 v1.0 HDF5 storage support when libhdf5 is available" ON)
option(QTAIM_ENABLE_COVERAGE "Instrument the library and the tests for Clang source-based coverage" OFF)

# Coverage: every target is instrumented, and each test writes its own profile (see the CTest labels at the end);
# tools/coverage_report.sh merges them into a report and into the lines each test runs.
if(QTAIM_ENABLE_COVERAGE)
  if(NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
    message(FATAL_ERROR "QTAIM_ENABLE_COVERAGE needs Clang's source-based coverage: configure with CC=clang")
  endif()
  add_compile_options(-fprofile-instr-generate -fcoverage-mapping)
  add_link_options(-fprofile-instr-generate)
endif()

find_package(Threads REQUIRED)
if(QTAIM_ENABLE_OPENMP)
  find_package(OpenMP)
endif()

# Three-Tier BLAS/LAPACK Resolution (CONVENTIONS.md Section 1.5)
set(QTAIM_LINALG_LIBS "")
set(QTAIM_LINALG_DEFS "")
if(QTAIM_USE_SYSTEM_BLAS)
  find_package(BLAS QUIET)
  find_package(LAPACK QUIET)
  if(BLAS_FOUND AND LAPACK_FOUND)
    list(APPEND QTAIM_LINALG_LIBS ${LAPACK_LIBRARIES} ${BLAS_LIBRARIES})
    list(APPEND QTAIM_LINALG_DEFS QTAIM_HAVE_SYSTEM_BLAS_LAPACK=1)
    message(STATUS "QTAIM Linear Algebra: Tier 1 (System BLAS/LAPACK)")
  endif()
endif()
if(NOT QTAIM_LINALG_DEFS AND QTAIM_FETCH_LAPACK)
  include(CheckLanguage)
  check_language(Fortran)
  if(CMAKE_Fortran_COMPILER)
    enable_language(Fortran)
    include(FetchContent)
    FetchContent_Declare(
      reflapack
      GIT_REPOSITORY https://github.com/Reference-LAPACK/lapack.git
      GIT_TAG v3.12.0
    )
    set(BUILD_TESTING OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(reflapack)
    list(APPEND QTAIM_LINALG_LIBS lapack blas)
    list(APPEND QTAIM_LINALG_DEFS QTAIM_HAVE_FETCH_LAPACK=1)
    message(STATUS "QTAIM Linear Algebra: Tier 2 (Fetched Reference-LAPACK)")
  endif()
endif()
if(NOT QTAIM_LINALG_DEFS)
  message(STATUS "QTAIM Linear Algebra: Tier 3 (Built-in pure-C17 mathlib)")
endif()

set(QTAIM_HDF5_LIBS "")
set(QTAIM_HDF5_INCS "")
set(QTAIM_HDF5_FOUND OFF)
if(QTAIM_ENABLE_HDF5)
  find_package(HDF5 QUIET COMPONENTS C)
  if(HDF5_FOUND)
    set(QTAIM_HDF5_FOUND ON)
    if(TARGET HDF5::HDF5)
      set(QTAIM_HDF5_LIBS HDF5::HDF5)
    else()
      set(QTAIM_HDF5_LIBS ${HDF5_C_LIBRARIES} ${HDF5_LIBRARIES})
      set(QTAIM_HDF5_INCS ${HDF5_INCLUDE_DIRS})
    endif()
    message(STATUS "QTAIM aimh5 Storage: enabled (HDF5 found)")
  else()
    message(STATUS "QTAIM aimh5 Storage: disabled (libhdf5 not found; .wfx / text fallback active)")
  endif()
else()
  message(STATUS "QTAIM aimh5 Storage: disabled via QTAIM_ENABLE_HDF5=OFF (.wfx / text fallback active)")
endif()

function(qtaim_apply_c_flags tgt use_ext_linalg)
  if(MSVC)
    target_compile_options(${tgt} PRIVATE /W4 /WX)
    # standard C file functions are used deliberately; MSVC's *_s variants are not portable C
    target_compile_definitions(${tgt} PRIVATE _CRT_SECURE_NO_WARNINGS)
  else()
    target_compile_options(${tgt} PRIVATE -Wall -Wextra -Wpedantic -Werror=vla -Werror)
    # no fused multiply-add contraction: on targets with FMA (arm64) it breaks exact symmetry cancellations
    # (tests/test_basin_flow_signed_permutations.c), so every platform rounds the same way
    target_compile_options(${tgt} PRIVATE -ffp-contract=off)
  endif()
  # icx defaults to a fast floating-point model that flushes subnormals to zero and reorders sums; the library needs
  # IEEE semantics (tests/test_inertia.c fails without them).
  if(CMAKE_C_COMPILER_ID STREQUAL "IntelLLVM")
    if(MSVC)
      target_compile_options(${tgt} PRIVATE /fp:precise)
    else()
      target_compile_options(${tgt} PRIVATE -fp-model=precise -ffp-contract=off)
    endif()
  endif()
  target_link_libraries(${tgt} PRIVATE Threads::Threads)
  if(UNIX)
    target_link_libraries(${tgt} PRIVATE m ${CMAKE_DL_LIBS})
  endif()
  if(QTAIM_ENABLE_OPENMP AND OpenMP_C_FOUND)
    target_link_libraries(${tgt} PRIVATE OpenMP::OpenMP_C)
  endif()
  if(use_ext_linalg AND QTAIM_LINALG_LIBS)
    target_compile_definitions(${tgt} PRIVATE ${QTAIM_LINALG_DEFS})
    target_link_libraries(${tgt} PRIVATE ${QTAIM_LINALG_LIBS})
  endif()
  if(QTAIM_HDF5_FOUND)
    target_compile_definitions(${tgt} PRIVATE QTAIM_HAVE_HDF5=1)
    if(QTAIM_HDF5_INCS)
      target_include_directories(${tgt} SYSTEM PRIVATE ${QTAIM_HDF5_INCS})
    endif()
    target_link_libraries(${tgt} PRIVATE ${QTAIM_HDF5_LIBS})
  endif()
endfunction()

set(QTAIM_MODULE_RELPATHS
  "src/qtaim_linalg.c"
  "src/qtaim_ctx.c"
  "src/qtaim_wfn_core.c"
  "src/qtaim_jet_maxwell.c"
  "src/qtaim_basin_ray.c"
  "src/qtaim_basin.c"
  "src/qtaim_basin_flow.c"
  "src/qtaim_ints_md.c"
  "src/qtaim_wfx_parse.c"
  "src/qtaim_wfx_4c.c"
  "src/qtaim_wfx_write.c"
  "src/qtaim_wfx_em_frames.c"
  "src/qtaim_aimh5_io.c"
  "src/qtaim_aimh5_wfx.c"
  "src/qtaim_aimh5_project.c"
  "src/qtaim_wfx_4c_engine.c"
  "src/qtaim_wfx_4c_iqa.c"
  "src/qtaim_mc.c"
  "src/qtaim_sym_crystal.c"
  "src/qtaim_ga44_plugin.c"
  "src/qtaim_zero_ode.c"
  "src/qtaim_h2p_lchem.c"
  "src/qtaim_cps.c"
  "src/qtaim_approx_density_build.c"
  "src/qtaim_approx_density_persistence.c"
  "src/qtaim_inertia.c"
  "src/qtaim_state_check.c"
  "src/qtaim_selector.c"
)

# 1. Shared library (linked by external QC codes AND loaded by WL15 ForeignFunctionLoad)
add_library(qtaim SHARED ${QTAIM_MODULE_RELPATHS})
target_include_directories(qtaim
  PUBLIC  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
          $<INSTALL_INTERFACE:include>
  PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src
)
target_compile_definitions(qtaim PRIVATE QTAIM_BUILD_SHARED=1)
set_target_properties(qtaim PROPERTIES
  VERSION ${PROJECT_VERSION}
  SOVERSION ${PROJECT_VERSION_MAJOR}
  POSITION_INDEPENDENT_CODE ON
)
qtaim_apply_c_flags(qtaim TRUE)

# 2. Static library
add_library(qtaim_static STATIC ${QTAIM_MODULE_RELPATHS})
target_include_directories(qtaim_static
  PUBLIC  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
          $<INSTALL_INTERFACE:include>
  PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src
)
set_target_properties(qtaim_static PROPERTIES OUTPUT_NAME qtaim_static POSITION_INDEPENDENT_CODE ON)
qtaim_apply_c_flags(qtaim_static TRUE)

# 3. Single-File Drop-In Amalgamation Target (build/amalgamation/{qtaim.h,qtaim.c})
set(QTAIM_AMALG_DIR "${CMAKE_CURRENT_BINARY_DIR}/amalgamation")
set(QTAIM_AMALG_H   "${QTAIM_AMALG_DIR}/qtaim.h")
set(QTAIM_AMALG_C   "${QTAIM_AMALG_DIR}/qtaim.c")
string(REPLACE ";" "," QTAIM_MODS_CSV "${QTAIM_MODULE_RELPATHS}")

file(GLOB QTAIM_PUBLIC_SUBHEADERS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/include/qtaim/*.h")

add_custom_command(
  OUTPUT "${QTAIM_AMALG_H}" "${QTAIM_AMALG_C}"
  COMMAND "${CMAKE_COMMAND}"
          "-DSRC_DIR=${CMAKE_CURRENT_SOURCE_DIR}"
          "-DOUT_DIR=${QTAIM_AMALG_DIR}"
          "-DMODULE_FILES=${QTAIM_MODS_CSV}"
          -P "${CMAKE_CURRENT_SOURCE_DIR}/tools/amalgamate_qtaim.cmake"
  DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/include/qtaim.h"
          ${QTAIM_PUBLIC_SUBHEADERS}
          "${CMAKE_CURRENT_SOURCE_DIR}/src/qtaim_internal.h"
          "${CMAKE_CURRENT_SOURCE_DIR}/src/qtaim_4c_internal.h"
          "${CMAKE_CURRENT_SOURCE_DIR}/src/qtaim_wfx_internal.h"
          "${CMAKE_CURRENT_SOURCE_DIR}/src/qtaim_aimh5_internal.h"
          "${CMAKE_CURRENT_SOURCE_DIR}/tools/amalgamate_qtaim.cmake"
          ${QTAIM_MODULE_RELPATHS}
  COMMENT "Generating single-file ISO C17 amalgamation ${QTAIM_AMALG_C}"
  VERBATIM
)
add_custom_target(qtaim_amalgamation ALL DEPENDS "${QTAIM_AMALG_H}" "${QTAIM_AMALG_C}")

# 4. Standalone C17 Example
add_executable(example_h2_iqa_c examples/example_h2_iqa.c)
target_link_libraries(example_h2_iqa_c PRIVATE qtaim)
qtaim_apply_c_flags(example_h2_iqa_c FALSE)

# 5. Triple-Stack CTest Suite (including forced Tier-3 internal mathlib + single-file amalgamation test!)
enable_testing()

add_executable(test_conventions_c tests/test_conventions.c)
target_link_libraries(test_conventions_c PRIVATE qtaim)
target_compile_definitions(test_conventions_c PRIVATE QTAIM_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
qtaim_apply_c_flags(test_conventions_c FALSE)
add_test(NAME stack1_conventions_and_determinism COMMAND test_conventions_c)

add_executable(test_loader_c tests/test_loader.c)
target_link_libraries(test_loader_c PRIVATE qtaim)
target_compile_definitions(test_loader_c PRIVATE
  QTAIM_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
  QTAIM_BINARY_DIR="${CMAKE_CURRENT_BINARY_DIR}")
qtaim_apply_c_flags(test_loader_c FALSE)
add_test(NAME stack1_c17_loader COMMAND test_loader_c)

add_library(qtaim_demo_plugin SHARED tests/demo_sector_plugin.c)
target_link_libraries(qtaim_demo_plugin PRIVATE qtaim)
target_compile_definitions(qtaim_demo_plugin PRIVATE QTAIM_BUILD_SHARED=1)
qtaim_apply_c_flags(qtaim_demo_plugin FALSE)

# One test per feature, each built twice: against libqtaim (with the system linear algebra when CMake finds it) and
# with the single-file amalgamation and its built-in mathlib, which is compiled once for all of them.
add_library(qtaim_amalg_internal OBJECT "${QTAIM_AMALG_C}")
target_include_directories(qtaim_amalg_internal PUBLIC "${QTAIM_AMALG_DIR}")
target_compile_definitions(qtaim_amalg_internal PUBLIC QTAIM_FORCE_INTERNAL_MATHLIB=1)
qtaim_apply_c_flags(qtaim_amalg_internal FALSE)

# qtaim_add_c_test_pair(<test name> <stem> [PLUGIN] [LOCK <resource>] [CASES <case>...]) builds tests/test_<stem>.c
# into test_<stem>_c and test_<stem>_amalg_internal_c, run as <test name> and <test name>_amalgamated. PLUGIN passes
# the demo plugin's path (the amalgamated build skips that check); LOCK names a resource both use, such as a scratch
# file. With CASES, each case is a test of its own, <test name>_<case>, that passes the case's name to the program.
function(qtaim_add_c_test_pair name stem)
  cmake_parse_arguments(PARSE_ARGV 2 ARG "PLUGIN" "LOCK" "CASES")
  add_executable(test_${stem}_c tests/test_${stem}.c)
  target_link_libraries(test_${stem}_c PRIVATE qtaim)
  add_executable(test_${stem}_amalg_internal_c tests/test_${stem}.c)
  target_link_libraries(test_${stem}_amalg_internal_c PRIVATE qtaim_amalg_internal)
  foreach(tgt test_${stem}_c test_${stem}_amalg_internal_c)
    target_compile_definitions(${tgt} PRIVATE
      QTAIM_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
      QTAIM_BINARY_DIR="${CMAKE_CURRENT_BINARY_DIR}")
    if(ARG_PLUGIN)
      add_dependencies(${tgt} qtaim_demo_plugin)
      target_compile_definitions(${tgt} PRIVATE QTAIM_DEMO_PLUGIN_PATH="$<TARGET_FILE:qtaim_demo_plugin>")
    endif()
    qtaim_apply_c_flags(${tgt} FALSE)
  endforeach()
  if(ARG_CASES)
    set(tests)
    foreach(c IN LISTS ARG_CASES)
      add_test(NAME ${name}_${c} COMMAND test_${stem}_c ${c})
      add_test(NAME ${name}_${c}_amalgamated COMMAND test_${stem}_amalg_internal_c ${c})
      list(APPEND tests ${name}_${c} ${name}_${c}_amalgamated)
    endforeach()
  else()
    add_test(NAME ${name} COMMAND test_${stem}_c)
    add_test(NAME ${name}_amalgamated COMMAND test_${stem}_amalg_internal_c)
    set(tests ${name} ${name}_amalgamated)
  endif()
  if(ARG_LOCK)
    set_tests_properties(${tests} PROPERTIES RESOURCE_LOCK ${ARG_LOCK})
  endif()
endfunction()

qtaim_add_c_test_pair(stack1_linalg linalg)
qtaim_add_c_test_pair(stack1_basis basis)
qtaim_add_c_test_pair(stack1_integrals_h2p integrals_h2p)
qtaim_add_c_test_pair(stack1_wfn_formats wfn_formats LOCK wfn_formats_scratch)
qtaim_add_c_test_pair(stack1_aimh5 aimh5 LOCK aimh5_scratch)
qtaim_add_c_test_pair(stack1_auto_scf auto_scf)
qtaim_add_c_test_pair(stack1_state_checks state_checks LOCK state_checks_scratch CASES accessor rdm spectral scf scf_gauge scf_ties scf_input)
qtaim_add_c_test_pair(stack1_selector selector)
add_test(NAME selector_registry_generated COMMAND python3 ${CMAKE_CURRENT_SOURCE_DIR}/tools/gen_selector_registry.py --check)
set_tests_properties(selector_registry_generated PROPERTIES LABELS quick)
qtaim_add_c_test_pair(stack1_crystals crystals)
qtaim_add_c_test_pair(stack1_mc_qtaim mc_qtaim)
qtaim_add_c_test_pair(stack1_ga44 ga44 PLUGIN)
qtaim_add_c_test_pair(stack1_h2p_lchem h2p_lchem)
qtaim_add_c_test_pair(stack1_lchem_kitchen_sink lchem_kitchen_sink LOCK lchem_kitchen_sink_scratch)
qtaim_add_c_test_pair(stack1_basins_h2p basins_h2p)
qtaim_add_c_test_pair(stack1_basins_h2o basins_h2o)
qtaim_add_c_test_pair(stack1_basins_lih basins_lih)
qtaim_add_c_test_pair(stack1_basins_ethane basins_ethane)
qtaim_add_c_test_pair(stack1_basins_li2 basins_li2)
qtaim_add_c_test_pair(stack1_basins_he basins_he)
qtaim_add_c_test_pair(stack1_zero_ode zero_ode)
qtaim_add_c_test_pair(stack1_zero_ode_h2co_critic2 zero_ode_h2co_critic2)

add_test(NAME stack1_c17_example COMMAND example_h2_iqa_c)

# 6. Wolfram Language 15 Native (Stack 2), WL Calling C (Stack 3), & Out-of-Source Evaluated .nb
if(QTAIM_ENABLE_WOLFRAM)
  find_program(WOLFRAM_CLI NAMES wolfram WolframKernel PATHS /usr/local/bin /opt/Wolfram/WolframEngine/bin)
  if(WOLFRAM_CLI)
    set(QTAIM_NB_OUT "${CMAKE_CURRENT_BINARY_DIR}/notebooks/QTAIM_TripleStack.nb")

    add_custom_command(
      OUTPUT "${QTAIM_NB_OUT}"
      COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/notebooks"
      COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/run_seat_guarded_wolfram.sh"
              "${WOLFRAM_CLI}"
              "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/BuildEvaluatedNotebook.wls"
              "${CMAKE_CURRENT_SOURCE_DIR}"
              "$<TARGET_FILE:qtaim>"
              "${QTAIM_NB_OUT}"
      DEPENDS qtaim
              "${CMAKE_CURRENT_SOURCE_DIR}/CONVENTIONS.md"
              "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/QTAIM.wl"
              "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/QTAIMC.wl"
              "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/BuildEvaluatedNotebook.wls"
      COMMENT "Building and evaluating out-of-source Wolfram Notebook ${QTAIM_NB_OUT}"
      VERBATIM
    )
    add_custom_target(qtaim_notebook ALL DEPENDS "${QTAIM_NB_OUT}")

    add_test(
      NAME stack2_wolfram_native
      COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/run_seat_guarded_wolfram.sh"
              "${WOLFRAM_CLI}"
              "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/TestQTAIMNative.wls"
              "${CMAKE_CURRENT_SOURCE_DIR}"
    )
    set_tests_properties(stack2_wolfram_native PROPERTIES TIMEOUT 5400 RESOURCE_GROUPS "wolfram_seats:1")

    add_test(
      NAME stack3_wolfram_calling_c
      COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/run_seat_guarded_wolfram.sh"
              "${WOLFRAM_CLI}"
              "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/TestQTAIMCallingC.wls"
              "${CMAKE_CURRENT_SOURCE_DIR}"
              "$<TARGET_FILE:qtaim>"
    )
    set_tests_properties(stack3_wolfram_calling_c PROPERTIES TIMEOUT 14400 RESOURCE_GROUPS "wolfram_seats:1" RESOURCE_LOCK "wolfram_ffi")

    add_test(
      NAME stack3_wolfram_bk_density_flow_symmetry
      COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/run_seat_guarded_wolfram.sh"
              "${WOLFRAM_CLI}"
              "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/TestQTAIMDensityBasinsFlowSym.wls"
              "${CMAKE_CURRENT_SOURCE_DIR}"
              "$<TARGET_FILE:qtaim>"
    )
    set_tests_properties(stack3_wolfram_bk_density_flow_symmetry PROPERTIES TIMEOUT 1800 RESOURCE_GROUPS "wolfram_seats:1" RESOURCE_LOCK "wolfram_ffi")

    add_test(
      NAME stack3_wolfram_state_checks
      COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/run_seat_guarded_wolfram.sh"
              "${WOLFRAM_CLI}"
              "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/TestQTAIMStateChecks.wls"
              "${CMAKE_CURRENT_SOURCE_DIR}"
              "$<TARGET_FILE:qtaim>"
    )
    set_tests_properties(stack3_wolfram_state_checks PROPERTIES TIMEOUT 1800 RESOURCE_GROUPS "wolfram_seats:1" RESOURCE_LOCK "wolfram_ffi")

    # The DIRAC state verifiers (wolfram/QTAIMDirac.wl), one test per route, each on fixtures that the script writes
    foreach(qtaim_dirac_case cosci mp2 ccsdg)
      add_test(
        NAME stack3_wolfram_dirac_state_${qtaim_dirac_case}
        COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/run_seat_guarded_wolfram.sh"
                "${WOLFRAM_CLI}"
                "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/TestQTAIMDiracState.wls"
                "${CMAKE_CURRENT_SOURCE_DIR}"
                "$<TARGET_FILE:qtaim>"
                "${qtaim_dirac_case}"
      )
      set_tests_properties(stack3_wolfram_dirac_state_${qtaim_dirac_case} PROPERTIES TIMEOUT 1800 RESOURCE_GROUPS "wolfram_seats:1" RESOURCE_LOCK "wolfram_ffi")
    endforeach()

    # The DIRAC SCF reference verifier (wolfram/QTAIMDiracSCF.wl), one test per feature, each on fixtures that the script writes
    foreach(qtaim_scf_case unfold typing receipt verify refusals wfxreader ckreader kspbe)
      add_test(
        NAME stack3_wolfram_dirac_scf_${qtaim_scf_case}
        COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/run_seat_guarded_wolfram.sh"
                "${WOLFRAM_CLI}"
                "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/TestQTAIMDiracSCF.wls"
                "${CMAKE_CURRENT_SOURCE_DIR}"
                "$<TARGET_FILE:qtaim>"
                "${qtaim_scf_case}"
      )
      set_tests_properties(stack3_wolfram_dirac_scf_${qtaim_scf_case} PROPERTIES TIMEOUT 1800 RESOURCE_GROUPS "wolfram_seats:1" RESOURCE_LOCK "wolfram_ffi")
    endforeach()

    add_test(
      NAME stack3_wolfram_multipole_approx_density
      COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/run_seat_guarded_wolfram.sh"
              "${WOLFRAM_CLI}"
              "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/TestQTAIMMultipoleApproxDensity.wls"
              "${CMAKE_CURRENT_SOURCE_DIR}"
              "$<TARGET_FILE:qtaim>"
    )
    set_tests_properties(stack3_wolfram_multipole_approx_density PROPERTIES TIMEOUT 1800 RESOURCE_GROUPS "wolfram_seats:1" RESOURCE_LOCK "wolfram_ffi")

    add_test(
      NAME stack3_wolfram_files_handles
      COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/run_seat_guarded_wolfram.sh"
              "${WOLFRAM_CLI}"
              "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/TestQTAIMCallingCFiles.wls"
              "${CMAKE_CURRENT_SOURCE_DIR}"
              "$<TARGET_FILE:qtaim>"
    )
    set_tests_properties(stack3_wolfram_files_handles PROPERTIES TIMEOUT 3600 RESOURCE_GROUPS "wolfram_seats:1" RESOURCE_LOCK "wolfram_ffi")

    add_test(
      NAME stack3_evaluated_notebook_replay
      COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/run_seat_guarded_wolfram.sh"
              "${WOLFRAM_CLI}"
              "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/VerifyEvaluatedNotebook.wls"
              "${CMAKE_CURRENT_SOURCE_DIR}"
              "$<TARGET_FILE:qtaim>"
              "${QTAIM_NB_OUT}"
    )
    set_tests_properties(stack3_evaluated_notebook_replay PROPERTIES TIMEOUT 5400 RESOURCE_GROUPS "wolfram_seats:1" RESOURCE_LOCK "wolfram_ffi")

    add_test(
      NAME stack3_wolfram_example
      COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/run_seat_guarded_wolfram.sh"
              "${WOLFRAM_CLI}"
              "${CMAKE_CURRENT_SOURCE_DIR}/examples/example_h2_triplestack.wls"
              "${CMAKE_CURRENT_SOURCE_DIR}"
              "$<TARGET_FILE:qtaim>"
    )
    set_tests_properties(stack3_wolfram_example PROPERTIES TIMEOUT 5400 RESOURCE_GROUPS "wolfram_seats:1" RESOURCE_LOCK "wolfram_ffi")
  endif()
endif()

# 7. Cross-Repo Amalgamation Synchronizer (DIRAC, Dalton, OpenMolcas, PySCF, CP2K)
set(QTAIM_HOST_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/..")
add_custom_target(sync_host_amalgamation
  COMMAND "${CMAKE_COMMAND}" -E make_directory "${QTAIM_HOST_ROOT}/dirac/src/qtaim"
  COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${QTAIM_AMALG_H}" "${QTAIM_HOST_ROOT}/dirac/src/qtaim/qtaim.h"
  COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${QTAIM_AMALG_C}" "${QTAIM_HOST_ROOT}/dirac/src/qtaim/qtaim.c"
  COMMAND "${CMAKE_COMMAND}" -E make_directory "${QTAIM_HOST_ROOT}/dalton/DALTON/aim"
  COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${QTAIM_AMALG_H}" "${QTAIM_HOST_ROOT}/dalton/DALTON/aim/qtaim.h"
  COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${QTAIM_AMALG_C}" "${QTAIM_HOST_ROOT}/dalton/DALTON/aim/qtaim.c"
  COMMAND "${CMAKE_COMMAND}" -E make_directory "${QTAIM_HOST_ROOT}/OpenMolcas/src/qtaim_util"
  COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${QTAIM_AMALG_H}" "${QTAIM_HOST_ROOT}/OpenMolcas/src/qtaim_util/qtaim.h"
  COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${QTAIM_AMALG_C}" "${QTAIM_HOST_ROOT}/OpenMolcas/src/qtaim_util/qtaim.c"
  COMMAND "${CMAKE_COMMAND}" -E make_directory "${QTAIM_HOST_ROOT}/pyscf/pyscf/lib/qtaim"
  COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${QTAIM_AMALG_H}" "${QTAIM_HOST_ROOT}/pyscf/pyscf/lib/qtaim/qtaim.h"
  COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${QTAIM_AMALG_C}" "${QTAIM_HOST_ROOT}/pyscf/pyscf/lib/qtaim/qtaim.c"
  COMMAND "${CMAKE_COMMAND}" -E make_directory "${QTAIM_HOST_ROOT}/cp2k/src/qtaim"
  COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${QTAIM_AMALG_H}" "${QTAIM_HOST_ROOT}/cp2k/src/qtaim/qtaim.h"
  COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${QTAIM_AMALG_C}" "${QTAIM_HOST_ROOT}/cp2k/src/qtaim/qtaim.c"
  DEPENDS qtaim_amalgamation
  COMMENT "Synchronizing amalgamated qtaim.h + qtaim.c into DIRAC, Dalton, OpenMolcas, PySCF, and CP2K"
  VERBATIM
)

# 8. Native integrals engine against stored libcint reference data
add_executable(test_ints_c tests/test_ints.c)
target_link_libraries(test_ints_c PRIVATE qtaim)
target_compile_definitions(test_ints_c PRIVATE QTAIM_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
qtaim_apply_c_flags(test_ints_c FALSE)
# Apple clang 21 segfaults in its loop vectorizer on this file at -O2 and -O3
if(CMAKE_C_COMPILER_ID STREQUAL "AppleClang")
  set_source_files_properties(tests/test_ints.c PROPERTIES COMPILE_OPTIONS "-fno-vectorize")
endif()
add_test(NAME stack1_integrals COMMAND test_ints_c)

if(QTAIM_ENABLE_WOLFRAM AND WOLFRAM_CLI)
  add_test(
    NAME stack3_wolfram_integrals
    COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/run_seat_guarded_wolfram.sh"
            "${WOLFRAM_CLI}"
            "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/TestQTAIMInts.wls"
            "${CMAKE_CURRENT_SOURCE_DIR}"
            "$<TARGET_FILE:qtaim>"
  )
  set_tests_properties(stack3_wolfram_integrals PROPERTIES RESOURCE_GROUPS "wolfram_seats:1" RESOURCE_LOCK "wolfram_ffi")
endif()

# 10. Critical-point search against independently computed point sets (C17 modules and the amalgamation)
add_executable(test_cps_c tests/test_cps.c)
target_link_libraries(test_cps_c PRIVATE qtaim)
target_compile_definitions(test_cps_c PRIVATE QTAIM_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
qtaim_apply_c_flags(test_cps_c FALSE)
add_test(NAME stack1_critical_points COMMAND test_cps_c)

add_executable(test_cps_amalg_internal_c tests/test_cps.c "${QTAIM_AMALG_C}")
target_include_directories(test_cps_amalg_internal_c PRIVATE "${QTAIM_AMALG_DIR}")
add_dependencies(test_cps_amalg_internal_c qtaim_amalgamation)
target_compile_definitions(test_cps_amalg_internal_c PRIVATE
  QTAIM_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}" QTAIM_FORCE_INTERNAL_MATHLIB=1)
qtaim_apply_c_flags(test_cps_amalg_internal_c FALSE)
add_test(NAME stack1_critical_points_amalgamated COMMAND test_cps_amalg_internal_c)

add_executable(test_inertia_c tests/test_inertia.c)
target_link_libraries(test_inertia_c PRIVATE qtaim)
target_compile_definitions(test_inertia_c PRIVATE QTAIM_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
qtaim_apply_c_flags(test_inertia_c FALSE)
if(UNIX)
  target_link_libraries(test_inertia_c PRIVATE m)
endif()
add_test(NAME stack1_symmetric_inertia COMMAND test_inertia_c)

# 11. Basins of the maxima listed by the critical-point search (C17 modules and the amalgamation), one test per case
qtaim_add_c_test_pair(stack1_density_basins density_basins CASES
  lih_grazing_ray li2 h2o pitchfork_0.0003 pitchfork_0.002 pitchfork_near tail_lif_631gd tail_lih_631gs tail_lih_def2tzvp
  separated_he2_8bohr separated_he2_34bohr separated_he3_far)

# 11b. The multipole approximate density and the critical-point search it seeds (C17 modules and the amalgamation), one test per
#      case: the multipole approximate density against analytic and numerical derivatives, and the seeded search against the exact search on
#      every wavefunction file of tests/data
qtaim_add_c_test_pair(stack1_multipole_approx_density multipole_approx_density CASES
  analytic derivatives ethane h2co h2o he2_8bohr he2_34bohr he2_34bohr_floor he3_far he3_far_floor li2 lif lih_631gs
  lih_def2tzvp tetrahedrane zone_toy_0.0003 zone_toy_0.002 lih_631gs_lmax2 lih_def2tzvp_lmax2 h2o_lmax3
  tetrahedrane_lmax1 he3_far_floor_lmax1 fallback_floor determinism args counts source failures invalid_source nodal box
  huge bragg local_flag hidden_bump pair_fallback tail persistence_superbasins superbasin_pair_op random)

add_executable(test_basin_flow_symmetry_c tests/test_basin_flow_symmetry.c)
target_link_libraries(test_basin_flow_symmetry_c PRIVATE qtaim)
qtaim_apply_c_flags(test_basin_flow_symmetry_c FALSE)
add_test(NAME stack1_basin_flow_symmetry COMMAND test_basin_flow_symmetry_c)

add_executable(test_signed_occupation_support_c tests/test_signed_occupation_support.c)
target_link_libraries(test_signed_occupation_support_c PRIVATE qtaim_static)
target_include_directories(test_signed_occupation_support_c PRIVATE src)
qtaim_apply_c_flags(test_signed_occupation_support_c FALSE)
add_test(NAME stack1_signed_occupation_support COMMAND test_signed_occupation_support_c)

add_executable(test_basin_flow_reflections_c tests/test_basin_flow_reflections.c)
target_link_libraries(test_basin_flow_reflections_c PRIVATE qtaim)
target_include_directories(test_basin_flow_reflections_c PRIVATE src)
target_compile_definitions(test_basin_flow_reflections_c PRIVATE QTAIM_BINARY_DIR="${CMAKE_CURRENT_BINARY_DIR}")
qtaim_apply_c_flags(test_basin_flow_reflections_c FALSE)
add_test(NAME stack1_basin_flow_reflections COMMAND test_basin_flow_reflections_c)

add_executable(test_basin_flow_signed_permutations_c tests/test_basin_flow_signed_permutations.c)
target_link_libraries(test_basin_flow_signed_permutations_c PRIVATE qtaim)
target_include_directories(test_basin_flow_signed_permutations_c PRIVATE src)
target_compile_definitions(test_basin_flow_signed_permutations_c PRIVATE QTAIM_BINARY_DIR="${CMAKE_CURRENT_BINARY_DIR}")
qtaim_apply_c_flags(test_basin_flow_signed_permutations_c FALSE)
add_test(NAME stack1_basin_flow_signed_permutations COMMAND test_basin_flow_signed_permutations_c)

# 12. Angular momentum bounds of the wavefunction constructors and pair-density setters
add_executable(test_angular_bounds_c tests/test_angular_bounds.c)
target_link_libraries(test_angular_bounds_c PRIVATE qtaim)
qtaim_apply_c_flags(test_angular_bounds_c FALSE)
add_test(NAME stack1_angular_bounds COMMAND test_angular_bounds_c)

add_executable(test_angular_bounds_amalg_internal_c tests/test_angular_bounds.c "${QTAIM_AMALG_C}")
target_include_directories(test_angular_bounds_amalg_internal_c PRIVATE "${QTAIM_AMALG_DIR}")
add_dependencies(test_angular_bounds_amalg_internal_c qtaim_amalgamation)
target_compile_definitions(test_angular_bounds_amalg_internal_c PRIVATE QTAIM_FORCE_INTERNAL_MATHLIB=1)
qtaim_apply_c_flags(test_angular_bounds_amalg_internal_c FALSE)
add_test(NAME stack1_angular_bounds_amalgamated COMMAND test_angular_bounds_amalg_internal_c)
# both write the same scratch file in the build directory
set_tests_properties(stack1_angular_bounds stack1_angular_bounds_amalgamated PROPERTIES RESOURCE_LOCK angular_bounds_wfx)

# 13. No symmetry shortcut in 1.7.1: cases that the two-point symmetry test of 1.6.0 and 1.7.0 got wrong
add_executable(test_symmetry_c tests/test_symmetry.c)
target_link_libraries(test_symmetry_c PRIVATE qtaim)
target_compile_definitions(test_symmetry_c PRIVATE QTAIM_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
qtaim_apply_c_flags(test_symmetry_c FALSE)
add_test(NAME stack1_symmetry_off COMMAND test_symmetry_c)

# 14. Hermitian and quaternion eigensolvers on matrices with repeated eigenvalues (three of them crystal overlap
#     matrices that the selection of 1.7.0 decomposed wrongly with QTAIM_OK)
add_executable(test_eigensolvers_c tests/test_eigensolvers.c)
target_link_libraries(test_eigensolvers_c PRIVATE qtaim)
qtaim_apply_c_flags(test_eigensolvers_c FALSE)
if(UNIX)
  target_link_libraries(test_eigensolvers_c PRIVATE m)
endif()
add_test(NAME stack1_eigensolvers COMMAND test_eigensolvers_c)

# 15. The toy density model (TOY_MODEL.md), a few-parameter test density with its scan program and the test beds of the
#     critical-point search and of the basin integrator. It is not part of libqtaim, its header or the amalgamation, and
#     the test links no library of the project, so it has no amalgamated twin. The test is registered here, not in toy/,
#     so that the label loop at the end sees it.
add_subdirectory(toy)
add_test(NAME stack1_toy_model COMMAND test_toy_c)

# 16. Basis-function jets to sixth order (qtaim_eval_ao_jet): against differences and a polynomial recursion
qtaim_add_c_test_pair(stack1_ao_jets ao_jets)

# 17. Judged density derivatives (qtaim_eval_density_jet): the batch's bits, the criterion of CONVENTIONS.md 4.6,
#     cancellation in the orbital coefficients, and derivatives that vanish
qtaim_add_c_test_pair(stack1_density_jet density_jet)

# 18. The judged density leaves out an orbital only when its occupation is exactly zero, as the batch does
qtaim_add_c_test_pair(stack1_density_jet_occupation density_jet_occupation)

# 19. The region report (qtaim_cp_regions, QTAIM_CPS_SEPARATE_REGIONS): the steps that keep a path and a capture ball on the
#     near side of a zero of the density (they call internal functions, so the test links the static library and has no
#     amalgamated twin), and the report at density scales down to 1e-300
add_executable(test_cps_guards_c tests/test_cps_guards.c)
target_link_libraries(test_cps_guards_c PRIVATE qtaim_static)
target_include_directories(test_cps_guards_c PRIVATE src)
qtaim_apply_c_flags(test_cps_guards_c FALSE)
add_test(NAME stack1_cps_guards COMMAND test_cps_guards_c)
qtaim_add_c_test_pair(stack1_cps_regions_scale cps_regions_scale)

# 20. The public header compiles as C++17. No C++ source is committed: the compiler reads the header, as it is and as the
#     amalgamation has it, as C++17 with warnings as errors. A GNU build needs g++ beside gcc; with no C++ front end the
#     tests are not registered.
set(QTAIM_HEADER_CXX_CMD "")
if(MSVC)
  set(QTAIM_HEADER_CXX_CMD "${CMAKE_C_COMPILER}" /nologo /TP /std:c++17 /W4 /WX /Zs)
  # cl finds the standard headers through the environment that MSBuild sets up for a build, which a test does not have.
  # Under a Visual Studio generator the test names the two directories the header needs: the include directory of the
  # compiler (stdint.h, vcruntime.h) and the Universal CRT of the Windows SDK in use (stddef.h, corecrt.h).
  if(CMAKE_C_COMPILER_ID STREQUAL "MSVC" AND CMAKE_GENERATOR MATCHES "^Visual Studio")
    get_filename_component(QTAIM_MSVC_ROOT "${CMAKE_C_COMPILER}" DIRECTORY)
    get_filename_component(QTAIM_MSVC_ROOT "${QTAIM_MSVC_ROOT}/../../.." ABSOLUTE)
    get_filename_component(QTAIM_KITS10
      "[HKEY_LOCAL_MACHINE\\SOFTWARE\\Microsoft\\Windows Kits\\Installed Roots;KitsRoot10]" ABSOLUTE)
    set(QTAIM_UCRT_INCLUDE "${QTAIM_KITS10}/Include/${CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION}/ucrt")
    if(EXISTS "${QTAIM_MSVC_ROOT}/include/stdint.h" AND EXISTS "${QTAIM_UCRT_INCLUDE}/stddef.h")
      list(APPEND QTAIM_HEADER_CXX_CMD "/I${QTAIM_MSVC_ROOT}/include" "/I${QTAIM_UCRT_INCLUDE}")
    else()
      message(WARNING "C++17 header tests: no MSVC or UCRT include directory found under ${QTAIM_MSVC_ROOT} "
        "and ${QTAIM_UCRT_INCLUDE}")
    endif()
  endif()
elseif(CMAKE_C_COMPILER_ID MATCHES "Clang|IntelLLVM")
  # a launcher such as "zig cc" is the compiler "zig" with the first argument "cc"
  separate_arguments(QTAIM_C_COMPILER_ARG1 UNIX_COMMAND "${CMAKE_C_COMPILER_ARG1}")
  set(QTAIM_HEADER_CXX_CMD "${CMAKE_C_COMPILER}" ${QTAIM_C_COMPILER_ARG1} -x c++ -std=c++17 -fsyntax-only -Wall -Wextra -Wpedantic -Werror)
  if(QTAIM_C_COMPILER_ARG1)
    # "zig cc" always compiles to an object (-fsyntax-only is rejected), so check by compiling to the null device
    list(REMOVE_ITEM QTAIM_HEADER_CXX_CMD -fsyntax-only)
    list(APPEND QTAIM_HEADER_CXX_CMD -c -o /dev/null)
  endif()
elseif(CMAKE_C_COMPILER_ID STREQUAL "GNU")
  get_filename_component(QTAIM_C_COMPILER_DIR "${CMAKE_C_COMPILER}" DIRECTORY)
  find_program(QTAIM_GXX NAMES g++ c++ HINTS "${QTAIM_C_COMPILER_DIR}")
  if(QTAIM_GXX)
    set(QTAIM_HEADER_CXX_CMD "${QTAIM_GXX}" -x c++ -std=c++17 -fsyntax-only -Wall -Wextra -Wpedantic -Werror)
  endif()
endif()
if(QTAIM_HEADER_CXX_CMD)
  if(MSVC)
    set(_qtaim_cxx_inc "/I${CMAKE_CURRENT_SOURCE_DIR}/include")
  else()
    set(_qtaim_cxx_inc "-I${CMAKE_CURRENT_SOURCE_DIR}/include")
  endif()
  add_test(NAME stack1_header_cxx17 COMMAND ${QTAIM_HEADER_CXX_CMD} "${_qtaim_cxx_inc}" "${CMAKE_CURRENT_SOURCE_DIR}/include/qtaim.h")
  add_test(NAME stack1_header_cxx17_amalgamated COMMAND ${QTAIM_HEADER_CXX_CMD} "${QTAIM_AMALG_H}")
else()
  message(STATUS "No C++ front end found: the C++17 header tests are not registered")
endif()

# 21. Basin integrals of the explicit ray entries against exact and independently computed references, and listed
#     points that are no maximum: models that reported converged while wrong. One test per case.
qtaim_add_c_test_pair(stack1_basin_exact basin_exact CASES
  no_maximum planar_pair_1 planar_pair_0.015625 planar_pair_8 planar_pitchfork_0.001
  unequal_pair_2 unequal_pair_0.12 unequal_pair_0.044 unequal_pair_0.012
  pitchfork_2.5e-4_x3.5_tilted pitchfork_3e-5 pitchfork_3e-6 pitchfork_3e-6_x10)

# 22. A worker of a batch evaluator that cannot allocate its scratch is reported (QTAIM_ERR_NOMEM), on every backend. The
#     test replaces the context's scratch allocator, an internal function, so it links the static library and has no
#     amalgamated twin.
add_executable(test_batch_alloc_c tests/test_batch_alloc.c)
target_link_libraries(test_batch_alloc_c PRIVATE qtaim_static)
target_include_directories(test_batch_alloc_c PRIVATE src)
qtaim_apply_c_flags(test_batch_alloc_c FALSE)
add_test(NAME stack1_batch_alloc COMMAND test_batch_alloc_c)

# 23. The workers of the OS-thread backend: a context starts them once and every loop reuses them; a loop nested in a
#     loop of the same context runs on the calling thread, and a loop from a second host thread on threads of its own.
#     The test calls the internal qtaim_parallel_for, so it links the static library and has no amalgamated twin.
add_executable(test_basin_flow_source_c tests/test_basin_flow_source.c)
target_link_libraries(test_basin_flow_source_c PRIVATE qtaim_static)
target_include_directories(test_basin_flow_source_c PRIVATE src)
target_compile_definitions(test_basin_flow_source_c PRIVATE QTAIM_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
qtaim_apply_c_flags(test_basin_flow_source_c FALSE)
add_test(NAME stack1_basin_flow_source COMMAND test_basin_flow_source_c)
set_tests_properties(stack1_basin_flow_source PROPERTIES LABELS "quick;stack1")

add_executable(test_basin_guide_c tests/test_basin_guide.c)
target_link_libraries(test_basin_guide_c PRIVATE qtaim_static)
target_include_directories(test_basin_guide_c PRIVATE src)
target_compile_definitions(test_basin_guide_c PRIVATE QTAIM_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
qtaim_apply_c_flags(test_basin_guide_c FALSE)
add_test(NAME stack1_basin_guide COMMAND test_basin_guide_c)
add_executable(test_pool_c tests/test_pool.c)
target_link_libraries(test_pool_c PRIVATE qtaim_static)
target_include_directories(test_pool_c PRIVATE src)
qtaim_apply_c_flags(test_pool_c FALSE)
add_test(NAME stack1_pool COMMAND test_pool_c)

# 9. Optional external integral provider (never linked into libqtaim; see cmake/qtaim_libcint_provider.cmake)
option(QTAIM_ENABLE_LIBCINT_PROVIDER "Build the libcint integral provider plugin" OFF)
if(QTAIM_ENABLE_LIBCINT_PROVIDER)
  include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/qtaim_libcint_provider.cmake")
endif()

option(QTAIM_ENABLE_MANUAL "Enable the AsciiDoc library manual targets" OFF)
if(QTAIM_ENABLE_MANUAL)
  include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/qtaim_manual.cmake")
endif()

# Every test executable gets the processor count for its threaded contexts (tests/qtaim_test_threads.h).
get_property(QTAIM_ALL_TARGETS DIRECTORY PROPERTY BUILDSYSTEM_TARGETS)
foreach(tgt IN LISTS QTAIM_ALL_TARGETS)
  if(tgt MATCHES "^test_")
    target_compile_definitions(${tgt} PRIVATE QTAIM_TEST_THREAD_COUNT=${QTAIM_TEST_THREAD_COUNT})
  endif()
endforeach()

# 10. CTest labels (keep last): every test gets exactly one of quick, slow, wolfram. Wolfram tests are those named
# stack2_* and stack3_*. The C tests that take more than 10 s on 32 threads are listed here, and get 3 hours unless
# they set a timeout; a test of the amalgamation follows its pair, and also gets the label amalgamated. Any other
# test is quick.
set(QTAIM_SLOW_TESTS stack1_basin_guide stack1_basins_h2o stack1_basins_lih stack1_basins_li2 stack1_zero_ode
    stack1_zero_ode_h2co_critic2 stack1_density_basins_li2 stack1_density_basins_h2o
    stack1_density_basins_pitchfork_0.0003 stack1_density_basins_pitchfork_0.002 stack1_density_basins_pitchfork_near
    stack1_density_basins_tail_lif_631gd
    stack1_density_basins_tail_lih_631gs stack1_density_basins_tail_lih_def2tzvp
    stack1_basin_exact_planar_pitchfork_0.001 stack1_basin_exact_pitchfork_2.5e-4_x3.5_tilted
    stack1_basin_exact_pitchfork_3e-5 stack1_basin_exact_pitchfork_3e-6 stack1_basin_exact_pitchfork_3e-6_x10)
get_property(QTAIM_ALL_TESTS DIRECTORY PROPERTY TESTS)
foreach(t IN LISTS QTAIM_ALL_TESTS)
  string(REGEX REPLACE "_amalgamated$" "" t_pair "${t}")
  if(t MATCHES "^stack[23]_")
    set_property(TEST ${t} APPEND PROPERTY LABELS wolfram)
  else()
    set_tests_properties(${t} PROPERTIES RUN_SERIAL TRUE)
    if(t_pair IN_LIST QTAIM_SLOW_TESTS)
      set_property(TEST ${t} APPEND PROPERTY LABELS slow)
      get_test_property(${t} TIMEOUT t_timeout)
      if(NOT t_timeout)
        set_tests_properties(${t} PROPERTIES TIMEOUT 10800)
      endif()
    else()
      set_property(TEST ${t} APPEND PROPERTY LABELS quick)
    endif()
  endif()
  if(t MATCHES "_amalgamated$")
    set_property(TEST ${t} APPEND PROPERTY LABELS amalgamated)
  endif()
  if(QTAIM_ENABLE_COVERAGE)
    set_property(TEST ${t} APPEND PROPERTY ENVIRONMENT "LLVM_PROFILE_FILE=${CMAKE_CURRENT_BINARY_DIR}/coverage/${t}.%p.profraw")
  endif()
endforeach()
