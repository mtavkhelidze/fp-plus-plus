# Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
# SPDX-License-Identifier: MIT

function(enable_format sources)
    add_custom_target(
        format
        COMMAND clang-format -i ${sources}
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMENT "Formatting C++ sources in fp/ and test/"
        VERBATIM
    )
endfunction(enable_format)
