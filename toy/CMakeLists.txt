# Toy model density (TOY_MODEL.md): a few-parameter model, not a molecular calculation, used to exercise topology
# searches and basin integrators. It is not part of libqtaim, its public header or the amalgamation.
set(QTOY_ROOT ${PROJECT_SOURCE_DIR})

add_library(qtaim_toy STATIC qtaim_toy.c qtaim_toy_presets.c)
target_include_directories(qtaim_toy PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
set_target_properties(qtaim_toy PROPERTIES POSITION_INDEPENDENT_CODE ON)
qtaim_apply_c_flags(qtaim_toy FALSE)

add_executable(toy_scan toy_scan.c)
target_link_libraries(toy_scan PRIVATE qtaim_toy)
qtaim_apply_c_flags(toy_scan FALSE)

add_executable(test_toy_c ${QTOY_ROOT}/tests/test_toy.c)
target_link_libraries(test_toy_c PRIVATE qtaim_toy)
qtaim_apply_c_flags(test_toy_c FALSE)
# registered as stack1_toy_model in the top-level CMakeLists.txt, so that the test gets its label

# test bed of the basin integrator: it uses the internal callback interface, so it links the static library
if(EXISTS "${QTOY_ROOT}/src/qtaim_basin.c")
  add_executable(toy_testbed toy_testbed.c)
  target_link_libraries(toy_testbed PRIVATE qtaim_toy qtaim_static)
  target_include_directories(toy_testbed PRIVATE ${QTOY_ROOT}/src)
  qtaim_apply_c_flags(toy_testbed FALSE)
  # test bed of the basin guide (1.12.0): a uranyl-shaped model density
  add_executable(toy_guide toy_guide.c)
  target_link_libraries(toy_guide PRIVATE qtaim_toy qtaim_static)
  target_include_directories(toy_guide PRIVATE ${QTOY_ROOT}/src)
  qtaim_apply_c_flags(toy_guide FALSE)
endif()
# test bed of the critical-point search through its density callback, where the library has it
if(EXISTS "${QTOY_ROOT}/src/qtaim_cps.c")
  add_executable(toy_cps toy_cps.c)
  target_link_libraries(toy_cps PRIVATE qtaim_toy qtaim_static)
  qtaim_apply_c_flags(toy_cps FALSE)
endif()
