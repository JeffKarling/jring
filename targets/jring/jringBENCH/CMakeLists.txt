cmake_path(GET CMAKE_CURRENT_LIST_DIR FILENAME DIR_NAME)
string(REGEX REPLACE "BENCH$" "" COMPONENT_NAME ${DIR_NAME})

add_executable(${DIR_NAME} ${DIR_NAME}.cpp)

include(${CMAKE_BINARY_DIR}/target_properties.cmake)
include(${CMAKE_BINARY_DIR}/target_compile_options.cmake)

target_compile_options(
    ${DIR_NAME}
    PRIVATE
        $<$<CXX_COMPILER_ID:Clang>:-Wno-global-constructors
        -Wno-exit-time-destructors>
        # Fedora's system libbenchmark.so is built without _GLIBCXX_DEBUG.
        $<$<CONFIG:GNU_Debug_Deep>:-U_GLIBCXX_DEBUG
        -U_GLIBCXX_DEBUG_PEDANTIC>
)

target_link_libraries(${DIR_NAME} PRIVATE ${PROJECT_NAME}::${COMPONENT_NAME} benchmark::benchmark)

add_test(
    NAME ${DIR_NAME}_smoke
    COMMAND ${DIR_NAME} --benchmark_min_time=0.01s --benchmark_repetitions=1
)

add_custom_target(
    ${DIR_NAME}_run
    COMMAND $<TARGET_FILE:${DIR_NAME}>
    DEPENDS ${DIR_NAME}
    COMMENT "Running Google Benchmark suite ${DIR_NAME}"
    VERBATIM
)
