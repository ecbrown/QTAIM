# A draft Wolfram Community post on the 1.8.0 toy model (ToyPost.wl, pure Wolfram Language), built and evaluated into a
# notebook by BuildToyPost.wls, replayed by VerifyToyPost.wls, and compared with the C toy of dev/toylc and with its
# gate A reference by CheckAgainstC.wls through the bridge toynb_bridge.c. Readers of the post need none of this.
# Outside the library build; configure it alone, from the repository root:
#   cmake -S dev/toynb -B build/toynb -DTOYNB_OUT=/absolute/path/of/QTAIM_ToyLChem.nb
# (without TOYNB_OUT the notebook is build/toynb/QTAIM_ToyLChem.nb)
#   cmake --build build/toynb                        # the bridge library
#   cmake --build build/toynb --target toynb_post    # evaluate the post and save the notebook (one Wolfram kernel)
#   ctest --test-dir build/toynb --output-on-failure # replay the saved notebook, then check it against the C toy
# To limit the kernels: -DTOYNB_RUN_PREFIX="nice;-n;19;taskset;-c;10,12,14".
cmake_minimum_required(VERSION 3.20)
project(toynb C)
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "build type" FORCE)
endif()
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
  # as in dev/toylc: no contraction into fused operations
  add_compile_options(-Wall -Wextra -Wshadow -Werror=vla -ffp-contract=off)
endif()
find_library(TOYNB_LIBM m)

set(TOYLC ${CMAKE_CURRENT_SOURCE_DIR}/../toylc)
# the reference and the toy compiled apart, each with only its own include path, as in dev/toylc
add_library(toynb_ref OBJECT ${TOYLC}/ref/toylc_ref_gatea.c)
target_include_directories(toynb_ref PRIVATE ${TOYLC}/ref)
add_library(toynb_toy OBJECT ${TOYLC}/toylc_build.c ${TOYLC}/toylc_norm.c ${TOYLC}/toylc_quadnorm.c
            ${TOYLC}/toylc_eval.c ${TOYLC}/toylc_drive.c ${TOYLC}/toylc_cps.c ${TOYLC}/toylc_nuclei.c
            ${TOYLC}/toylc_gsum.c)
target_include_directories(toynb_toy PRIVATE ${TOYLC})
set_target_properties(toynb_ref toynb_toy PROPERTIES POSITION_INDEPENDENT_CODE ON)

add_library(toynb SHARED toynb_bridge.c $<TARGET_OBJECTS:toynb_toy> $<TARGET_OBJECTS:toynb_ref>)
target_include_directories(toynb PRIVATE ${TOYLC} ${TOYLC}/ref)
set_target_properties(toynb PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS OFF)
if(TOYNB_LIBM)
  target_link_libraries(toynb PRIVATE ${TOYNB_LIBM})
endif()

find_program(WOLFRAM_CLI NAMES wolfram WolframKernel PATHS /usr/local/bin /opt/Wolfram/WolframEngine/bin)
set(TOYNB_OUT "${CMAKE_CURRENT_BINARY_DIR}/QTAIM_ToyLChem.nb" CACHE FILEPATH "the evaluated notebook")
set(TOYNB_RUN_PREFIX "" CACHE STRING "a command put before the kernel, for example nice or taskset, as a list")
if(WOLFRAM_CLI)
  # the repository's guard: waits while four kernels run, retries a refused licence, never kills a kernel
  set(TOYNB_WOLFRAM ${TOYNB_RUN_PREFIX} ${CMAKE_CURRENT_SOURCE_DIR}/../../wolfram/run_seat_guarded_wolfram.sh ${WOLFRAM_CLI})
  add_custom_target(toynb_post
    COMMAND ${TOYNB_WOLFRAM} ${CMAKE_CURRENT_SOURCE_DIR}/BuildToyPost.wls ${CMAKE_CURRENT_SOURCE_DIR}/ToyPost.wl
            ${TOYNB_OUT}
    VERBATIM USES_TERMINAL)
  enable_testing()
  add_test(NAME toynb_post_replay COMMAND ${TOYNB_WOLFRAM} ${CMAKE_CURRENT_SOURCE_DIR}/VerifyToyPost.wls ${TOYNB_OUT})
  add_test(NAME toynb_post_against_c
           COMMAND ${TOYNB_WOLFRAM} ${CMAKE_CURRENT_SOURCE_DIR}/CheckAgainstC.wls ${TOYNB_OUT} $<TARGET_FILE:toynb>)
  set_tests_properties(toynb_post_replay toynb_post_against_c PROPERTIES TIMEOUT 3600 RESOURCE_LOCK toynb_wolfram)
endif()
