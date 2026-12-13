# Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
# SPDX-License-Identifier: MIT

function(setup_vcpkg root)
    if(NOT EXISTS "${root}/bootstrap-vcpkg.sh")
        execute_process(
            COMMAND git submodule update --init --recursive -- vcpkg
            WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
            COMMAND_ERROR_IS_FATAL ANY
        )
    endif()

    if(NOT EXISTS "${root}/vcpkg")
        execute_process(
            COMMAND ./bootstrap-vcpkg.sh -disableMetrics
            WORKING_DIRECTORY "${root}"
            COMMAND_ERROR_IS_FATAL ANY
        )
    endif()
endfunction()

function(add_vcpkg_update_target)
    add_custom_target(
        vcpkg-update
        COMMAND git submodule update --remote --merge -- vcpkg
        COMMAND ./vcpkg/bootstrap-vcpkg.sh -disableMetrics
        COMMAND
            "${CMAKE_COMMAND}" -S "${PROJECT_SOURCE_DIR}" -B
            "${PROJECT_BINARY_DIR}"
        WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
        COMMENT
            "Updating vcpkg and reinstalling test dependencies from the manifest"
        USES_TERMINAL
        VERBATIM
    )
endfunction()
