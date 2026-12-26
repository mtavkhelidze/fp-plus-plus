# Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
# SPDX-License-Identifier: MIT

function(enable_failure sources)
    add_custom_target(
        failure
        COMMAND "${CMAKE_COMMAND}" -E env "CXX=${CMAKE_CXX_COMPILER}"
                "${CMAKE_CURRENT_SOURCE_DIR}/failure/fail.sh"
        SOURCES ${sources}
        USES_TERMINAL
        VERBATIM
    )
endfunction(enable_failure)
