# Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
# SPDX-License-Identifier: MIT

function(enable_clang_tidy sources)
    add_custom_target(
        tidy
        COMMAND
            clang-tidy -p ${CMAKE_BINARY_DIR} -header-filter=.* ${sources}
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        DEPENDS fp++
        COMMENT "Running clang-tidy on fp/ and test/"
        VERBATIM
    )
endfunction(enable_clang_tidy)
