# Optional external integral provider backed by libcint (https://github.com/sunqm/libcint, Apache License 2.0).
# Off by default. It builds a separate shared library that callers load explicitly with qtaim_ints_provider_load;
# libqtaim itself never links libcint. libcint is taken, in this order, from
#   QTAIM_LIBCINT_LIBRARY + QTAIM_LIBCINT_INCLUDE_DIR   an installed or already built library
#   QTAIM_LIBCINT_SOURCE_DIR                            a local source tree (built out of source, not modified)
#   QTAIM_FETCH_LIBCINT=ON                              download of the pinned release below, checked by SHA-256
set(QTAIM_LIBCINT_LIBRARY "" CACHE FILEPATH "libcint library to link the provider against")
set(QTAIM_LIBCINT_INCLUDE_DIR "" CACHE PATH "directory containing cint.h")
set(QTAIM_LIBCINT_SOURCE_DIR "" CACHE PATH "libcint source tree to build")
option(QTAIM_FETCH_LIBCINT "Download the pinned libcint release (network access)" OFF)

set(QTAIM_LIBCINT_PIN_URL "https://github.com/sunqm/libcint/archive/refs/tags/v6.1.3.tar.gz")
set(QTAIM_LIBCINT_PIN_SHA256 "e4d977d4aeb4d5b87639ea57a2d2f1d5c1001f3f94e480b08c297a6cbc186f27")

include(CheckLibraryExists)
add_library(qtaim_provider_libcint MODULE "${CMAKE_CURRENT_SOURCE_DIR}/src/providers/qtaim_provider_libcint.c")

if(QTAIM_LIBCINT_LIBRARY AND QTAIM_LIBCINT_INCLUDE_DIR)
  set(_cint_lib "${QTAIM_LIBCINT_LIBRARY}")
  set(_cint_inc "${QTAIM_LIBCINT_INCLUDE_DIR}")
elseif(QTAIM_LIBCINT_SOURCE_DIR OR QTAIM_FETCH_LIBCINT)
  include(ExternalProject)
  if(QTAIM_LIBCINT_SOURCE_DIR)
    set(_cint_origin SOURCE_DIR "${QTAIM_LIBCINT_SOURCE_DIR}")
  else()
    set(_cint_origin URL "${QTAIM_LIBCINT_PIN_URL}" URL_HASH "SHA256=${QTAIM_LIBCINT_PIN_SHA256}")
  endif()
  set(_cint_bin "${CMAKE_CURRENT_BINARY_DIR}/libcint")
  set(_cint_lib "${_cint_bin}/${CMAKE_STATIC_LIBRARY_PREFIX}cint${CMAKE_STATIC_LIBRARY_SUFFIX}")
  set(_cint_inc "${_cint_bin}/include")
  ExternalProject_Add(qtaim_external_libcint
    ${_cint_origin}
    BINARY_DIR "${_cint_bin}"
    CMAKE_ARGS -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=OFF -DCMAKE_POSITION_INDEPENDENT_CODE=ON
               -DWITH_FORTRAN=OFF -DWITH_CINT2_INTERFACE=OFF -DENABLE_EXAMPLE=OFF -DENABLE_TEST=OFF
               -DCMAKE_C_COMPILER=${CMAKE_C_COMPILER}
    BUILD_BYPRODUCTS "${_cint_lib}"
    INSTALL_COMMAND ""
  )
  add_dependencies(qtaim_provider_libcint qtaim_external_libcint)
else()
  message(FATAL_ERROR "QTAIM_ENABLE_LIBCINT_PROVIDER needs QTAIM_LIBCINT_LIBRARY and QTAIM_LIBCINT_INCLUDE_DIR, "
                      "or QTAIM_LIBCINT_SOURCE_DIR, or QTAIM_FETCH_LIBCINT=ON")
endif()

target_include_directories(qtaim_provider_libcint PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_include_directories(qtaim_provider_libcint SYSTEM PRIVATE "${_cint_inc}")
target_compile_definitions(qtaim_provider_libcint PRIVATE QTAIM_BUILD_SHARED=1)
set_target_properties(qtaim_provider_libcint PROPERTIES C_VISIBILITY_PRESET hidden)
if(NOT MSVC)
  target_compile_options(qtaim_provider_libcint PRIVATE -Wall -Wextra -Werror=vla -Werror)
endif()
if(UNIX AND NOT APPLE)
  # an unresolved libcint symbol must fail the build, not the later load
  target_link_options(qtaim_provider_libcint PRIVATE "LINKER:--no-undefined")
endif()
target_link_libraries(qtaim_provider_libcint PRIVATE "${_cint_lib}")
if(UNIX)
  check_library_exists(quadmath sqrtq "" QTAIM_HAVE_LIBQUADMATH)
  if(QTAIM_HAVE_LIBQUADMATH)
    target_link_libraries(qtaim_provider_libcint PRIVATE quadmath)
  endif()
  target_link_libraries(qtaim_provider_libcint PRIVATE m)
endif()

add_executable(test_ints_provider_c "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_ints_provider.c")
target_link_libraries(test_ints_provider_c PRIVATE qtaim)
target_compile_definitions(test_ints_provider_c PRIVATE QTAIM_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
qtaim_apply_c_flags(test_ints_provider_c FALSE)
add_dependencies(test_ints_provider_c qtaim_provider_libcint)
add_test(NAME stack1_integrals_provider_libcint
         COMMAND test_ints_provider_c "$<TARGET_FILE:qtaim_provider_libcint>")
if(QTAIM_ENABLE_WOLFRAM AND WOLFRAM_CLI)
  add_test(
    NAME stack3_wolfram_integrals_provider_libcint
    COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/run_seat_guarded_wolfram.sh"
            "${WOLFRAM_CLI}"
            "${CMAKE_CURRENT_SOURCE_DIR}/wolfram/TestQTAIMInts.wls"
            "${CMAKE_CURRENT_SOURCE_DIR}"
            "$<TARGET_FILE:qtaim>"
            "$<TARGET_FILE:qtaim_provider_libcint>"
  )
  set_tests_properties(stack3_wolfram_integrals_provider_libcint
    PROPERTIES RESOURCE_GROUPS "wolfram_seats:1" RESOURCE_LOCK "wolfram_ffi")
endif()
