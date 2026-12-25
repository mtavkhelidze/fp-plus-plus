# Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
# SPDX-License-Identifier: MIT

function(enable_failure sources)
    foreach(src IN LISTS sources)
        file(RELATIVE_PATH case "${CMAKE_CURRENT_SOURCE_DIR}/failure" "${src}")
        add_test(
            NAME "failure/${case}"
            COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/failure/fail.sh" "${case}"
        )
        set_tests_properties("failure/${case}" PROPERTIES
            LABELS failure
            ENVIRONMENT "CXX=${CMAKE_CXX_COMPILER}"
        )
    endforeach()

    add_custom_target(
        failure
        COMMAND "${CMAKE_CTEST_COMMAND}" -L failure --output-on-failure --no-tests=error
        SOURCES ${sources}
        USES_TERMINAL
    )
endfunction(enable_failure)
