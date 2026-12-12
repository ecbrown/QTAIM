# The 1.8.0 H2+ L_chem toy: a test density for the new integrator. Outside the library build; configure it alone:
#   cmake -S dev/toylc -B build/toylc && cmake --build build/toylc -j 4 && ctest --test-dir build/toylc
cmake_minimum_required(VERSION 3.16)
project(toylc C)
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "build type" FORCE)
endif()
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
  # no contraction into fused operations: results do not depend on the compiler's choice of them
  add_compile_options(-Wall -Wextra -Wshadow -Werror=vla -ffp-contract=off)
endif()
find_library(TOYLC_LIBM m)

add_library(toylc STATIC toylc_build.c toylc_norm.c toylc_quadnorm.c toylc_eval.c toylc_drive.c toylc_cps.c
            toylc_nuclei.c toylc_gsum.c)
target_include_directories(toylc PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
# the exact references: separate library, no include path to the toy
add_library(toylc_ref STATIC ref/toylc_ref_gatea.c)
target_include_directories(toylc_ref PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/ref)
if(TOYLC_LIBM)
  target_link_libraries(toylc PUBLIC ${TOYLC_LIBM})
  target_link_libraries(toylc_ref PUBLIC ${TOYLC_LIBM})
endif()

add_executable(toylc_gatea tool/toylc_gatea.c)
target_link_libraries(toylc_gatea PRIVATE toylc toylc_ref)

enable_testing()
foreach(name core gatea efield jets delta bfield drive nuclei dials gsum guards)
  add_executable(test_${name} test/test_${name}.c)
  target_link_libraries(test_${name} PRIVATE toylc toylc_ref)
  add_test(NAME toylc_${name} COMMAND test_${name})
endforeach()
add_executable(test_toylc_far test/test_toylc_far.c)
target_link_libraries(test_toylc_far PRIVATE toylc toylc_ref)
add_test(NAME toylc_far COMMAND test_toylc_far)
