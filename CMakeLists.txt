cmake_minimum_required(VERSION 4.3)

project(
    jring
    VERSION 1.0.0
    SPDX_LICENSE "MIT-0"
    DESCRIPTION "Zero-allocation flight-recorder frontend logging library for systemd-journald"
    HOMEPAGE_URL "https://github.com/JeffKarling/jring"
    LANGUAGES CXX
)

if(NOT CMAKE_SYSTEM_NAME STREQUAL "Linux")
    message(FATAL_ERROR "jring only supports Linux. Detected platform: ${CMAKE_SYSTEM_NAME}")
endif()

option(ENABLE_WARNING_AS_ERROR "Treat compiler warnings as errors in debug and analysis builds" OFF)
option(ENABLE_IPO "Enable link time optimization for release builds" ON)
option(ENABLE_IWYU "Enable include-what-you-use static analysis" OFF)
option(ENABLE_CPPCHECK "Enable cppcheck static analysis" OFF)
option(BUILD_TESTING "Build unit tests and benchmarks" ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(
    CREATE_LINK
        "${CMAKE_BINARY_DIR}/compile_commands.json"
        "${CMAKE_SOURCE_DIR}/compile_commands.json"
    SYMBOLIC
    COPY_ON_ERROR
)

find_program(CCACHE_PROGRAM ccache)
if(CCACHE_PROGRAM)
    set(CMAKE_CXX_COMPILER_LAUNCHER "${CCACHE_PROGRAM}")
endif()

if(CMAKE_BUILD_TYPE MATCHES ".*Tidy.*")
    set(BUILD_TESTING OFF CACHE BOOL "Build unit tests and benchmarks" FORCE)
endif()

include(GNUInstallDirs)
set(JRING_INSTALL_CATALOGDIR
    "lib/systemd/catalog"
    CACHE STRING
    "Install directory for systemd journald message catalogs relative to CMAKE_INSTALL_PREFIX"
)

add_subdirectory(cmake)

if(BUILD_TESTING)
    enable_testing()
    set(CMAKE_GTEST_DISCOVER_TESTS_DISCOVERY_MODE PRE_TEST)
    include(GoogleTest)
endif()

add_subdirectory(targets)

include(cmake/packaging.cmake)
