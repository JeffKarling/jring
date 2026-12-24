cmake_path(GET CMAKE_CURRENT_LIST_DIR FILENAME DIR_NAME)

add_library(${DIR_NAME} SHARED)
add_library(${PROJECT_NAME}::${DIR_NAME} ALIAS ${DIR_NAME})

include(${CMAKE_BINARY_DIR}/target_properties.cmake)
include(${CMAKE_BINARY_DIR}/target_compile_options.cmake)

target_compile_features(${DIR_NAME} PUBLIC cxx_std_20 PRIVATE cxx_std_23)

set_target_properties(
    ${DIR_NAME}
    PROPERTIES
        VERSION ${PROJECT_VERSION}
        SOVERSION ${PROJECT_VERSION_MAJOR}
        CXX_VISIBILITY_PRESET hidden
        VISIBILITY_INLINES_HIDDEN ON
)

target_sources(
    ${DIR_NAME}
    PRIVATE ${DIR_NAME}.cpp jring_sink.cpp jring_boundary.cpp
    PUBLIC
        FILE_SET HEADERS BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${DIR_NAME}/${DIR_NAME}.hpp
)

target_link_libraries(${DIR_NAME} PRIVATE PkgConfig::libsystemd)

include(CMakePackageConfigHelpers)

set(JRING_CMAKE_INSTALL_DIR "${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}")

configure_package_config_file(
    "${PROJECT_SOURCE_DIR}/cmake/jringConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/jringConfig.cmake"
    INSTALL_DESTINATION "${JRING_CMAKE_INSTALL_DIR}"
)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/jringConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

configure_file(
    "${PROJECT_SOURCE_DIR}/cmake/jring.pc.in"
    "${CMAKE_CURRENT_BINARY_DIR}/jring.pc.gen"
    @ONLY
)

file(
    GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/jring.pc"
    INPUT "${CMAKE_CURRENT_BINARY_DIR}/jring.pc.gen"
)

install(
    TARGETS ${DIR_NAME}
    EXPORT jringTargets
    LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
    FILE_SET HEADERS DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
)

install(
    EXPORT jringTargets
    FILE jringTargets.cmake
    NAMESPACE jring::
    DESTINATION "${JRING_CMAKE_INSTALL_DIR}"
)

install(
    FILES
        "${CMAKE_CURRENT_BINARY_DIR}/jringConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/jringConfigVersion.cmake"
    DESTINATION "${JRING_CMAKE_INSTALL_DIR}"
)

install(
    FILES "${CMAKE_CURRENT_BINARY_DIR}/jring.pc"
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/pkgconfig"
)

install(
    FILES "${CMAKE_CURRENT_SOURCE_DIR}/${DIR_NAME}.catalog"
    DESTINATION "${JRING_INSTALL_CATALOGDIR}"
)

if(BUILD_TESTING)
    add_subdirectory(${DIR_NAME}TEST)
    add_subdirectory(${DIR_NAME}BENCH)
endif()
