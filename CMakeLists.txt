# Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.

cmake_minimum_required(VERSION 3.24)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

include(clang-tidy)
include(coverage)
include(cppcheck)
include(failure)
include(format)
include(vcpkg)

option(FP_BUILD_TESTING "Build the fp++ tests" ON)
if(DEFINED VCPKG_MANIFEST_MODE AND NOT VCPKG_MANIFEST_MODE AND FP_BUILD_TESTING)
    message(
        FATAL_ERROR
        "This build uses classic vcpkg. Configure in a fresh build directory."
    )
endif()
if(FP_BUILD_TESTING)
    setup_vcpkg("${CMAKE_CURRENT_SOURCE_DIR}/vcpkg")
    set(VCPKG_MANIFEST_DIR "${CMAKE_CURRENT_SOURCE_DIR}/test")
    set(CMAKE_TOOLCHAIN_FILE
        "${CMAKE_CURRENT_SOURCE_DIR}/vcpkg/scripts/buildsystems/vcpkg.cmake"
    )
endif()

project(fp++ VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

message(STATUS "PROJECT_BINARY_DIR: ${PROJECT_BINARY_DIR}")

add_library(${PROJECT_NAME} INTERFACE)
target_include_directories(
    ${PROJECT_NAME}
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:include>
)
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/fp DESTINATION include)
install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE" DESTINATION include/fp)

file(
    GLOB_RECURSE FP_CXX_SOURCES
    CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/fp/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/fp/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/fp/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/fp/*.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/test/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/test/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/test/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/test/*.cc"
)

enable_format("${FP_CXX_SOURCES}")

# Intentionally invalid sources belong only to the compile-failure suite.
file(
    GLOB_RECURSE FAILURE_SRC
    CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/test/failure/*.cpp"
)
list(REMOVE_ITEM FP_CXX_SOURCES ${FAILURE_SRC})
enable_clang_tidy("${FP_CXX_SOURCES}")

if(FP_BUILD_TESTING)
    enable_testing()
    add_subdirectory(test)
    enable_cppcheck("${FP_CXX_SOURCES}")
endif()
