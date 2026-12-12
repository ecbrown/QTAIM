# amalgamate_qtaim.cmake — Pure-CMake single-file QTAIM.h + QTAIM.c amalgamation generator
# Invoked at build time with -DSRC_DIR=... -DOUT_DIR=... -DMODULE_FILES="src/QTAIM.c;..."
# Zero external scripting languages required (CONVENTIONS.md Section 1).

if(NOT DEFINED SRC_DIR OR NOT DEFINED OUT_DIR OR NOT DEFINED MODULE_FILES)
  message(FATAL_ERROR "amalgamate_qtaim.cmake requires -DSRC_DIR=..., -DOUT_DIR=..., and -DMODULE_FILES=...")
endif()

file(MAKE_DIRECTORY "${OUT_DIR}")

file(READ "${SRC_DIR}/include/QTAIM.h" HDR_CONTENT)
file(WRITE "${OUT_DIR}/QTAIM.h" "${HDR_CONTENT}")

file(READ "${SRC_DIR}/src/qtaim_internal.h" INT_HDR)
string(REGEX REPLACE "#[ \t]*include[ \t]*\"QTAIM\\.h\"[^\n]*\n" "" INT_HDR "${INT_HDR}")

set(AMALG_C "/*\n")
string(APPEND AMALG_C " * QTAIM.c — Single-File ISO C17 Amalgamation (Generated Out-of-Source by CMake)\n")
string(APPEND AMALG_C " * Drop QTAIM.h and QTAIM.c into any C17/C++17/Fortran host quantum-chemistry build.\n")
string(APPEND AMALG_C " * Compile with -ffp-contract=off: a build that contracts across statements (gcc -std=gnu17 -march=native)\n")
string(APPEND AMALG_C " * can give values that depend on the derivative order asked for (CONVENTIONS.md Section 4.6). Under icx\n")
string(APPEND AMALG_C " * the file sets precise floating point itself.\n")
string(APPEND AMALG_C " * Authoritative specification: CONVENTIONS.md (qtaim.conventions.v1 / QTAIM-WFX-3.0)\n")
string(APPEND AMALG_C " * SPDX-License-Identifier: MIT\n")
string(APPEND AMALG_C " */\n\n")
string(APPEND AMALG_C "#if !defined(_WIN32) && !defined(_POSIX_C_SOURCE)\n")
string(APPEND AMALG_C "#  define _POSIX_C_SOURCE 200809L\n")
string(APPEND AMALG_C "#endif\n")
string(APPEND AMALG_C "#define QTAIM_AMALGAMATED_TU 1\n\n")
string(APPEND AMALG_C "#include \"QTAIM.h\"\n\n")
string(APPEND AMALG_C "${INT_HDR}\n\n")

string(REPLACE "," ";" MODULE_LIST "${MODULE_FILES}")
foreach(MOD_REL IN LISTS MODULE_LIST)
  file(READ "${SRC_DIR}/${MOD_REL}" MOD_TEXT)
  string(REGEX REPLACE "#[ \t]*include[ \t]*\"QTAIM\\.h\"[^\n]*\n" "" MOD_TEXT "${MOD_TEXT}")
  string(REGEX REPLACE "#[ \t]*include[ \t]*\"qtaim_internal\\.h\"[^\n]*\n" "" MOD_TEXT "${MOD_TEXT}")
  string(APPEND AMALG_C "/* ==================== BEGIN ${MOD_REL} ==================== */\n")
  string(APPEND AMALG_C "${MOD_TEXT}\n")
  string(APPEND AMALG_C "/* ==================== END ${MOD_REL} ==================== */\n\n")
endforeach()

file(WRITE "${OUT_DIR}/QTAIM.c" "${AMALG_C}")
