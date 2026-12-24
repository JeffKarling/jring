include_guard(GLOBAL)

find_package(PkgConfig GLOBAL REQUIRED)

pkg_check_modules(libsystemd GLOBAL REQUIRED IMPORTED_TARGET libsystemd)

if(BUILD_TESTING)
    pkg_check_modules(GTEST GLOBAL REQUIRED IMPORTED_TARGET gtest gtest_main)
    find_package(benchmark CONFIG GLOBAL REQUIRED)
endif()
