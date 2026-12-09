# Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
# SPDX-License-Identifier: MIT

cmake_minimum_required(VERSION 3.21)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
include(submodules)
include(vcpkg)
update_submodules()
vcpkg_enable()

project(fp++ VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
include(clang_tidy)
enable_clang_tidy()

message(STATUS "PROJECT_BINARY_DIR: ${PROJECT_BINARY_DIR}")

add_library(${PROJECT_NAME} INTERFACE)
target_include_directories(
    ${PROJECT_NAME}
    INTERFACE $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}>
    $<INSTALL_INTERFACE:include>
)
install(DIRECTORY ${CMAKE_SOURCE_DIR}/fp DESTINATION include)

file(
    GLOB_RECURSE FP_FORMAT_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/fp/*.h"
    "${CMAKE_SOURCE_DIR}/fp/*.hpp"
    "${CMAKE_SOURCE_DIR}/fp/*.cpp"
    "${CMAKE_SOURCE_DIR}/fp/*.cc"
    "${CMAKE_SOURCE_DIR}/test/*.h"
    "${CMAKE_SOURCE_DIR}/test/*.hpp"
    "${CMAKE_SOURCE_DIR}/test/*.cpp"
    "${CMAKE_SOURCE_DIR}/test/*.cc"
)
add_custom_target(
    format
    COMMAND clang-format -i ${FP_FORMAT_SOURCES}
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Formatting C++ sources in fp/ and test/"
    VERBATIM
)

enable_testing()
add_subdirectory(test)
