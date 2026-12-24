include_guard(GLOBAL)

find_program(DOT_EXECUTABLE "dot")

if(DOT_EXECUTABLE)
    set(GRAPHVIZ_DOT_DIR "${CMAKE_BINARY_DIR}/graphviz")
    cmake_path(GET CMAKE_BINARY_DIR FILENAME JRING_PRESET_NAME)
    cmake_path(GET CMAKE_BINARY_DIR PARENT_PATH JRING_BUILD_ROOT)
    set(JRING_REPORT_DIR "${JRING_BUILD_ROOT}/reports/${JRING_PRESET_NAME}")

    add_custom_target(
        graphviz
        COMMAND ${CMAKE_COMMAND} -E make_directory "${GRAPHVIZ_DOT_DIR}"
        COMMAND ${CMAKE_COMMAND} -E make_directory "${JRING_REPORT_DIR}"
        COMMAND
            ${CMAKE_COMMAND} "--graphviz=${GRAPHVIZ_DOT_DIR}/project.dot" "${PROJECT_SOURCE_DIR}"
        COMMAND
            "${DOT_EXECUTABLE}" -Tsvg -o "${JRING_REPORT_DIR}/project.svg"
            "${GRAPHVIZ_DOT_DIR}/project.dot"
        COMMENT "Generating dependency graph in ${JRING_REPORT_DIR}/project.svg"
        WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
        VERBATIM
    )
    message(STATUS "[DIAGRAM] Graphviz dot utility found: ${DOT_EXECUTABLE}")
else()
    message(STATUS "[DIAGRAM] Graphviz dot utility NOT found. graphviz target is disabled.")
endif()
