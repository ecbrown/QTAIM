# amalgamate_qtaim.cmake — Pure-CMake single-file qtaim.h + qtaim.c amalgamation generator
# Invoked at build time with -DSRC_DIR=... -DOUT_DIR=... -DMODULE_FILES="src/qtaim_linalg.c,..."
# Zero external scripting languages required (CONVENTIONS.md Section 1).

if(NOT DEFINED SRC_DIR OR NOT DEFINED OUT_DIR OR NOT DEFINED MODULE_FILES)
  message(FATAL_ERROR "amalgamate_qtaim.cmake requires -DSRC_DIR=..., -DOUT_DIR=..., and -DMODULE_FILES=...")
endif()

file(MAKE_DIRECTORY "${OUT_DIR}")

set(QTAIM_HEADER_PARTS
  "include/qtaim/export.h"
  "include/qtaim/types.h"
  "include/qtaim/ctx.h"
  "include/qtaim/wfn.h"
  "include/qtaim/ints.h"
  "include/qtaim/jet.h"
  "include/qtaim/topology.h"
  "include/qtaim/basin.h"
  "include/qtaim/aimh5.h"
  "include/qtaim/crystal.h"
  "include/qtaim/ga_lchem.h"
)

set(AMALG_H "/*\n")
string(APPEND AMALG_H " * qtaim.h — Single-File Public ISO C17 / C++17 Amalgamated Header (Generated Out-of-Source by CMake)\n")
string(APPEND AMALG_H " * Authoritative specification: CONVENTIONS.md (qtaim.conventions.v1 / QTAIM-WFX-3.0)\n")
string(APPEND AMALG_H " * SPDX-License-Identifier: MIT\n")
string(APPEND AMALG_H " */\n\n")
string(APPEND AMALG_H "#ifndef QTAIM_H\n")
string(APPEND AMALG_H "#define QTAIM_H\n\n")
string(APPEND AMALG_H "#include <stddef.h>\n")
string(APPEND AMALG_H "#include <stdint.h>\n\n")

foreach(HDR_REL IN LISTS QTAIM_HEADER_PARTS)
  file(READ "${SRC_DIR}/${HDR_REL}" HDR_TEXT)
  string(REGEX REPLACE "#[ \t]*include[ \t]*<stddef\\.h>[^\n]*\n" "" HDR_TEXT "${HDR_TEXT}")
  string(REGEX REPLACE "#[ \t]*include[ \t]*<stdint\\.h>[^\n]*\n" "" HDR_TEXT "${HDR_TEXT}")
  string(REGEX REPLACE "#[ \t]*include[ \t]*\"qtaim/[^\"]+\"[^\n]*\n" "" HDR_TEXT "${HDR_TEXT}")
  string(APPEND AMALG_H "/* ==================== BEGIN ${HDR_REL} ==================== */\n")
  string(APPEND AMALG_H "${HDR_TEXT}\n")
  string(APPEND AMALG_H "/* ==================== END ${HDR_REL} ==================== */\n\n")
endforeach()

string(APPEND AMALG_H "#endif /* QTAIM_H */\n")
file(WRITE "${OUT_DIR}/qtaim.h" "${AMALG_H}")

file(READ "${SRC_DIR}/src/qtaim_internal.h" INT_HDR)
string(REGEX REPLACE "#[ \t]*include[ \t]*\"[Qq][Tt][Aa][Ii][Mm]\\.h\"[^\n]*\n" "" INT_HDR "${INT_HDR}")
string(REGEX REPLACE "#[ \t]*include[ \t]*\"qtaim/[^\"]+\"[^\n]*\n" "" INT_HDR "${INT_HDR}")

file(READ "${SRC_DIR}/src/qtaim_4c_internal.h" C4_INT_HDR)
string(REGEX REPLACE "#[ \t]*include[ \t]*\"[Qq][Tt][Aa][Ii][Mm]\\.h\"[^\n]*\n" "" C4_INT_HDR "${C4_INT_HDR}")
string(REGEX REPLACE "#[ \t]*include[ \t]*\"qtaim/[^\"]+\"[^\n]*\n" "" C4_INT_HDR "${C4_INT_HDR}")
string(REGEX REPLACE "#[ \t]*include[ \t]*\"qtaim_internal\\.h\"[^\n]*\n" "" C4_INT_HDR "${C4_INT_HDR}")

file(READ "${SRC_DIR}/src/qtaim_wfx_internal.h" WFX_INT_HDR)
string(REGEX REPLACE "#[ \t]*include[ \t]*\"[Qq][Tt][Aa][Ii][Mm]\\.h\"[^\n]*\n" "" WFX_INT_HDR "${WFX_INT_HDR}")
string(REGEX REPLACE "#[ \t]*include[ \t]*\"qtaim/[^\"]+\"[^\n]*\n" "" WFX_INT_HDR "${WFX_INT_HDR}")
string(REGEX REPLACE "#[ \t]*include[ \t]*\"qtaim_internal\\.h\"[^\n]*\n" "" WFX_INT_HDR "${WFX_INT_HDR}")

file(READ "${SRC_DIR}/src/qtaim_aimh5_internal.h" AIMH5_INT_HDR)
string(REGEX REPLACE "#[ \t]*include[ \t]*\"[Qq][Tt][Aa][Ii][Mm]\\.h\"[^\n]*\n" "" AIMH5_INT_HDR "${AIMH5_INT_HDR}")
string(REGEX REPLACE "#[ \t]*include[ \t]*\"qtaim/[^\"]+\"[^\n]*\n" "" AIMH5_INT_HDR "${AIMH5_INT_HDR}")
string(REGEX REPLACE "#[ \t]*include[ \t]*\"qtaim_internal\\.h\"[^\n]*\n" "" AIMH5_INT_HDR "${AIMH5_INT_HDR}")

set(AMALG_C "/*\n")
string(APPEND AMALG_C " * qtaim.c — Single-File ISO C17 Amalgamation (Generated Out-of-Source by CMake)\n")
string(APPEND AMALG_C " * Drop qtaim.h and qtaim.c into any C17/C++17/Fortran host quantum-chemistry build.\n")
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
string(APPEND AMALG_C "#include \"qtaim.h\"\n\n")
string(APPEND AMALG_C "${INT_HDR}\n\n")
string(APPEND AMALG_C "${C4_INT_HDR}\n\n")
string(APPEND AMALG_C "${WFX_INT_HDR}\n\n")
string(APPEND AMALG_C "${AIMH5_INT_HDR}\n\n")

string(REPLACE "," ";" MODULE_LIST "${MODULE_FILES}")
foreach(MOD_REL IN LISTS MODULE_LIST)
  file(READ "${SRC_DIR}/${MOD_REL}" MOD_TEXT)
  string(REGEX REPLACE "#[ \t]*include[ \t]*\"[Qq][Tt][Aa][Ii][Mm]\\.h\"[^\n]*\n" "" MOD_TEXT "${MOD_TEXT}")
  string(REGEX REPLACE "#[ \t]*include[ \t]*\"qtaim/[^\"]+\"[^\n]*\n" "" MOD_TEXT "${MOD_TEXT}")
  string(REGEX REPLACE "#[ \t]*include[ \t]*\"qtaim_internal\\.h\"[^\n]*\n" "" MOD_TEXT "${MOD_TEXT}")
  string(REGEX REPLACE "#[ \t]*include[ \t]*\"qtaim_4c_internal\\.h\"[^\n]*\n" "" MOD_TEXT "${MOD_TEXT}")
  string(REGEX REPLACE "#[ \t]*include[ \t]*\"qtaim_wfx_internal\\.h\"[^\n]*\n" "" MOD_TEXT "${MOD_TEXT}")
  string(REGEX REPLACE "#[ \t]*include[ \t]*\"qtaim_aimh5_internal\\.h\"[^\n]*\n" "" MOD_TEXT "${MOD_TEXT}")
  string(APPEND AMALG_C "/* ==================== BEGIN ${MOD_REL} ==================== */\n")
  string(APPEND AMALG_C "${MOD_TEXT}\n")
  string(APPEND AMALG_C "/* ==================== END ${MOD_REL} ==================== */\n\n")
endforeach()

file(WRITE "${OUT_DIR}/qtaim.c" "${AMALG_C}")
