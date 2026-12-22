cmake_minimum_required(VERSION 3.23)

option(TINYMATH_BUILD_TESTS "Build tinymath tests" OFF)

project(tinymath_project)

add_subdirectory(tinymath)

if(TINYMATH_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
