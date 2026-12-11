file(READ "${HEADER}" _header)
set(_entries
  qtaim_ctx_create qtaim_ctx_destroy
  qtaim_wfn_load_file qtaim_wfn_destroy
  qtaim_search_critical_points qtaim_integrate_density_basins)
set(_excerpt "[source,c]\n----\n")
foreach(_entry IN LISTS _entries)
  string(REGEX MATCH "QTAIM_API[^\n]*${_entry}\\([^;]*\\);" _declaration "${_header}")
  if(_declaration STREQUAL "")
    message(FATAL_ERROR "The documented QTAIM declaration ${_entry} is absent from ${HEADER}")
  endif()
  string(APPEND _excerpt "${_declaration}\n\n")
endforeach()
string(APPEND _excerpt "----\n")
file(WRITE "${OUTPUT}" "${_excerpt}")
