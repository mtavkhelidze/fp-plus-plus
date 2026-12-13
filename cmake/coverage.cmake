# Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
# SPDX-License-Identifier: MIT

function(enable_coverage target source_dir)
    set(output "${PROJECT_BINARY_DIR}/coverage")
    set(profiles "${output}/profiles")
    set(data "${output}/coverage.profdata")
    set(instrument "-fprofile-instr-generate=${profiles}/%p.profraw")
    target_compile_options(${target} PRIVATE "${instrument}" -fcoverage-mapping)
    target_link_options(${target} PRIVATE "${instrument}")

    if(CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang")
        set(profdata xcrun llvm-profdata)
        set(cov xcrun llvm-cov)
    else()
        set(profdata llvm-profdata)
        set(cov llvm-cov)
    endif()

    set(report_args
        "$<TARGET_FILE:${target}>"
        "-instr-profile=${data}"
        "${source_dir}"
    )
    add_custom_target(
        coverage
        COMMAND "${CMAKE_COMMAND}" -E rm -rf "${output}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${profiles}"
        COMMAND
            "${CMAKE_COMMAND}" -E env "LLVM_PROFILE_FILE=${profiles}/%p.profraw"
            "$<TARGET_FILE:${target}>"
        COMMAND ${profdata} merge -sparse "${profiles}" -o "${data}"
        COMMAND ${cov} report ${report_args}
        COMMAND ${cov} show -format=html "-output-dir=${output}" ${report_args}
        COMMAND
            "${CMAKE_COMMAND}" -E echo "Coverage report: ${output}/index.html"
        DEPENDS ${target}
        WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
        USES_TERMINAL
        VERBATIM
    )
    set_property(DIRECTORY APPEND PROPERTY ADDITIONAL_CLEAN_FILES "${output}")
endfunction()
