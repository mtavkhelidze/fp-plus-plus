# Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
# SPDX-License-Identifier: MIT

function(enable_cppcheck sources)
    find_program(CPPCHECK_EXECUTABLE NAMES cppcheck)
    if(CPPCHECK_EXECUTABLE)
        add_custom_target(
            cppcheck
            COMMAND
                "${CPPCHECK_EXECUTABLE}" --quiet --enable=warning --language=c++
                --std=c++${CMAKE_CXX_STANDARD}
                -D__FP_INTERNAL_INCLUDES=1
                "-I$<JOIN:$<TARGET_PROPERTY:${PROJECT_NAME}_test,INCLUDE_DIRECTORIES>,;-I>"
                "-D$<JOIN:$<TARGET_PROPERTY:${PROJECT_NAME}_test,COMPILE_DEFINITIONS>,;-D>"
                ${sources}
            WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
            COMMENT "Running Cppcheck on fp/ and test/"
            COMMAND_EXPAND_LISTS
            VERBATIM
        )
    else()
        message(
            STATUS
            "Cppcheck not found. Install Cppcheck and rerun CMake to enable the cppcheck target."
        )
    endif()
endfunction(enable_cppcheck)
