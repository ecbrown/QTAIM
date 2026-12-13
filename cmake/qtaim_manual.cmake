find_program(QTAIM_ASCIIDOCTOR asciidoctor REQUIRED)
find_program(QTAIM_PANDOC pandoc REQUIRED)
find_program(QTAIM_PDFTOCAIRO pdftocairo REQUIRED)
find_program(QTAIM_CONTEXT context)
find_package(Python3 3.10 REQUIRED COMPONENTS Interpreter)

set(QTAIM_MANUAL_TEX_ENGINE AUTO CACHE STRING "Manual TeX engine (AUTO, lualatex, xelatex, or pdflatex)")
set_property(CACHE QTAIM_MANUAL_TEX_ENGINE PROPERTY STRINGS AUTO lualatex xelatex pdflatex)
if(QTAIM_MANUAL_TEX_ENGINE STREQUAL "AUTO")
  find_program(QTAIM_MANUAL_LATEX NAMES lualatex xelatex pdflatex REQUIRED)
elseif(QTAIM_MANUAL_TEX_ENGINE MATCHES "^(lua|xe|pdf)latex$")
  find_program(QTAIM_MANUAL_${QTAIM_MANUAL_TEX_ENGINE} "${QTAIM_MANUAL_TEX_ENGINE}" REQUIRED)
  set(QTAIM_MANUAL_LATEX "${QTAIM_MANUAL_${QTAIM_MANUAL_TEX_ENGINE}}")
else()
  message(FATAL_ERROR "QTAIM_MANUAL_TEX_ENGINE must be AUTO, lualatex, xelatex, or pdflatex")
endif()

set(_manual "${CMAKE_CURRENT_SOURCE_DIR}/manual")
set(_out "${CMAKE_CURRENT_BINARY_DIR}/manual")
set(_figures "${_out}/figures")
set(_font_setup "${_manual}/fonts.tex")
set(_engine_record "${_out}/tex-engine.txt")
set(_version_record "${_out}/version.txt")
file(MAKE_DIRECTORY "${_figures}")
file(GENERATE OUTPUT "${_engine_record}" CONTENT "${QTAIM_MANUAL_LATEX}\n")
file(GENERATE OUTPUT "${_version_record}" CONTENT "${PROJECT_VERSION}\n")

set(_tex_flags -halt-on-error -interaction=nonstopmode -file-line-error)
function(qtaim_manual_figure name)
  set(source "${_manual}/figures/${name}.tex")
  set(pdf "${_figures}/${name}.pdf")
  set(svg "${_figures}/${name}.svg")
  add_custom_command(
    OUTPUT "${pdf}"
    COMMAND "${QTAIM_MANUAL_LATEX}" ${_tex_flags} "-output-directory=${_figures}" "${source}"
    DEPENDS "${source}" "${_font_setup}" "${_engine_record}" "${QTAIM_MANUAL_LATEX}" ${ARGN}
    WORKING_DIRECTORY "${_manual}/figures"
    COMMENT "Typesetting TikZ figure ${name}"
    VERBATIM)
  add_custom_command(
    OUTPUT "${svg}"
    COMMAND "${QTAIM_PDFTOCAIRO}" -svg "${pdf}" "${svg}"
    DEPENDS "${pdf}" "${QTAIM_PDFTOCAIRO}"
    COMMENT "Converting TikZ figure ${name} to SVG"
    VERBATIM)
  set(_figure_pdfs ${_figure_pdfs} "${pdf}" PARENT_SCOPE)
  set(_figure_svgs ${_figure_svgs} "${svg}" PARENT_SCOPE)
endfunction()
qtaim_manual_figure(library-workflow)
qtaim_manual_figure(point-types)
qtaim_manual_figure(density-floor)
qtaim_manual_figure(basin-flow)
qtaim_manual_figure(projective-primitives)
qtaim_manual_figure(moving-surface)
qtaim_manual_figure(launch-radii)

set(_api "${_out}/public-api.adoc")
set(_header "${CMAKE_CURRENT_BINARY_DIR}/amalgamation/qtaim.h")
set(_api_script "${CMAKE_CURRENT_LIST_DIR}/qtaim_manual_api.cmake")
add_custom_command(
  OUTPUT "${_api}"
  COMMAND "${CMAKE_COMMAND}" "-DHEADER=${_header}" "-DOUTPUT=${_api}" -P "${_api_script}"
  DEPENDS qtaim_amalgamation "${_header}" "${_api_script}"
  COMMENT "Extracting documented C ABI signatures"
  VERBATIM)

set(_docbook "${_out}/qtaim-manual.xml")
set(_example "${_manual}/examples/critical_points.c")
set(_example_jet "${_manual}/examples/density_jet.c")
set(_manual_sources "${_manual}/index.adoc" "${_manual}/proofs.adoc" "${_manual}/transferability.adoc" "${_manual}/first-principles.adoc")
add_custom_command(
  OUTPUT "${_docbook}"
  COMMAND "${QTAIM_ASCIIDOCTOR}" --backend docbook5 --failure-level WARN
          --attribute "qtaim-version=${PROJECT_VERSION}" --attribute "qtaim-api-reference=${_api}"
          --out-file "${_docbook}.unchecked" "${_manual}/index.adoc"
  COMMAND "${Python3_EXECUTABLE}" "${_manual}/check_equations.py" "${_docbook}.unchecked"
          ${_manual_sources}
  COMMAND "${CMAKE_COMMAND}" -E rename "${_docbook}.unchecked" "${_docbook}"
  DEPENDS ${_manual_sources} "${_example}" "${_example_jet}"
          "${_api}" "${_version_record}" "${QTAIM_ASCIIDOCTOR}"
          "${_manual}/check_equations.py" "${Python3_EXECUTABLE}"
  COMMENT "Converting the AsciiDoc manual to DocBook"
  VERBATIM)

set(_latex "${_out}/qtaim-manual.tex")
set(_pdf "${_out}/qtaim-manual.pdf")
set(_html "${_out}/index.html")
set(_css "${_manual}/manual.css")
set(_svg_filter "${_manual}/svg-figures.lua")
set(_pandoc_flags --from=docbook --standalone --toc --number-sections)

add_custom_command(
  OUTPUT "${_latex}"
  COMMAND "${QTAIM_PANDOC}" ${_pandoc_flags} --to=latex --top-level-division=chapter
          --variable=documentclass=report --variable=geometry:margin=25mm --variable=fontsize=11pt
          "--include-in-header=${_font_setup}" "--output=${_latex}" "${_docbook}"
  DEPENDS "${_docbook}" "${_font_setup}" "${QTAIM_PANDOC}"
  COMMENT "Generating the LaTeX edition"
  VERBATIM)
add_custom_command(
  OUTPUT "${_pdf}"
  COMMAND "${QTAIM_MANUAL_LATEX}" ${_tex_flags} qtaim-manual.tex
  COMMAND "${QTAIM_MANUAL_LATEX}" ${_tex_flags} qtaim-manual.tex
  DEPENDS "${_latex}" ${_figure_pdfs} "${_engine_record}" "${QTAIM_MANUAL_LATEX}"
  WORKING_DIRECTORY "${_out}"
  COMMENT "Building the PDF manual and resolving its cross-references"
  VERBATIM)

add_custom_command(
  OUTPUT "${_html}"
  COMMAND "${QTAIM_PANDOC}" ${_pandoc_flags} --to=html5 --mathml --embed-resources
          "--resource-path=${_out}" "--css=${_css}" "--lua-filter=${_svg_filter}"
          "--output=${_html}.unchecked" "${_docbook}"
  COMMAND "${Python3_EXECUTABLE}" "${_manual}/check_equations.py" --html "${_docbook}" "${_html}.unchecked"
  COMMAND "${CMAKE_COMMAND}" -E rename "${_html}.unchecked" "${_html}"
  DEPENDS "${_docbook}" ${_figure_svgs} "${_css}" "${_svg_filter}" "${QTAIM_PANDOC}"
          "${_manual}/check_equations.py" "${Python3_EXECUTABLE}"
  COMMENT "Building the standalone HTML edition with MathML and embedded vector figures"
  VERBATIM)

set(_context_src "${_out}/qtaim-manual-context.tex")
set(_context_setup "${_manual}/context-setup.tex")
set(_context_plate "${_manual}/context-projection.tex")
set(_context_math "${_manual}/context-math.lua")
add_custom_command(
  OUTPUT "${_context_src}"
  COMMAND "${QTAIM_PANDOC}" ${_pandoc_flags} --to=context --top-level-division=chapter
          "--lua-filter=${_context_math}"
          "--include-in-header=${_context_setup}" "--include-after-body=${_context_plate}"
          "--output=${_context_src}" "${_docbook}"
  DEPENDS "${_docbook}" "${_context_setup}" "${_context_plate}" "${_context_math}" "${QTAIM_PANDOC}"
  COMMENT "Generating the ConTeXt edition and its native MetaPost plate"
  VERBATIM)
add_custom_target(qtaim_manual_context_source DEPENDS "${_context_src}" ${_figure_pdfs})
if(QTAIM_CONTEXT)
  set(_context_pdf "${_out}/qtaim-manual-context.pdf")
  add_custom_command(
    OUTPUT "${_context_pdf}"
    COMMAND "${QTAIM_CONTEXT}" --batchmode --nonstopmode qtaim-manual-context.tex
    DEPENDS "${_context_src}" ${_figure_pdfs} "${QTAIM_CONTEXT}"
    WORKING_DIRECTORY "${_out}"
    COMMENT "Building the ConTeXt and MetaPost PDF"
    VERBATIM)
  add_custom_target(qtaim_manual_context DEPENDS "${_context_pdf}")
endif()

add_custom_target(qtaim_manual_html DEPENDS "${_html}")
add_custom_target(qtaim_manual_latex DEPENDS "${_latex}" ${_figure_pdfs})
add_custom_target(qtaim_manual_pdf DEPENDS "${_pdf}")
add_custom_target(qtaim_manual DEPENDS qtaim_manual_html qtaim_manual_pdf qtaim_manual_context_source)
if(TARGET qtaim_manual_context)
  add_dependencies(qtaim_manual qtaim_manual_context)
endif()

# The Makefile generator repeats shared custom-output rules in each consumer's
# build.make. Fan out only after common DocBook/API/figure outputs are complete,
# or a clean parallel aggregate build can run the same generator more than once.
add_custom_target(qtaim_manual_shared_inputs DEPENDS "${_docbook}" ${_figure_pdfs})
add_custom_target(qtaim_manual_html_figures DEPENDS ${_figure_svgs})
add_dependencies(qtaim_manual_html_figures qtaim_manual_shared_inputs)
add_dependencies(qtaim_manual_html qtaim_manual_html_figures)
add_dependencies(qtaim_manual_pdf qtaim_manual_shared_inputs)
add_dependencies(qtaim_manual_context_source qtaim_manual_shared_inputs)
if(TARGET qtaim_manual_context)
  add_dependencies(qtaim_manual_context qtaim_manual_context_source)
endif()

add_executable(qtaim_manual_example EXCLUDE_FROM_ALL "${_example}")
target_link_libraries(qtaim_manual_example PRIVATE qtaim)
qtaim_apply_c_flags(qtaim_manual_example FALSE)
add_executable(qtaim_manual_example_jet EXCLUDE_FROM_ALL "${_example_jet}")
target_link_libraries(qtaim_manual_example_jet PRIVATE qtaim)
qtaim_apply_c_flags(qtaim_manual_example_jet FALSE)
add_custom_target(qtaim_manual_check
  COMMAND "$<TARGET_FILE:qtaim_manual_example>"
  COMMAND "$<TARGET_FILE:qtaim_manual_example_jet>"
  DEPENDS qtaim_manual qtaim_manual_example qtaim_manual_example_jet
  COMMENT "Checking the C callers documented in the manual"
  VERBATIM)
