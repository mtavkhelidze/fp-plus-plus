# Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
# SPDX-License-Identifier: MIT

add_vcpkg_update_target()

find_package(GTest CONFIG REQUIRED)
find_package(rapidcheck CONFIG REQUIRED)
target_compile_options(rapidcheck INTERFACE -Wno-deprecated-declarations)

set(TEST_SRC
    src/core/applicative.cpp
    src/core/functor.cpp
    src/core/monad.cpp
    src/data/either.cpp
    src/data/types.cpp
    src/internal/meta/applied.cpp
    src/internal/meta/array.cpp
    src/internal/meta/arrow.cpp
    src/internal/meta/cast.cpp
    src/internal/meta/is_volatile.cpp
    src/internal/meta/kleisli.cpp
    src/internal/meta/other_type.cpp
    src/internal/meta/rebind.cpp
    src/internal/meta/string.cpp
    src/internal/meta/value_type.cpp
    src/internal/storage/box_storage.cpp
    src/internal/storage/box.cpp
    src/internal/storage/stack_storage.cpp
    src/kernel/mixins/with_applicative.cpp
    src/kernel/mixins/with_functor.cpp
    src/kernel/mixins/with_monad.cpp
    src/kernel/mixins/with_pure.cpp
    src/kernel/ops/always.cpp
    src/kernel/ops/andThen.cpp
    src/kernel/ops/ap.cpp
    src/kernel/ops/as.cpp
    src/kernel/ops/compose.cpp
    src/kernel/ops/discard.cpp
    src/kernel/ops/flip.cpp
    src/kernel/ops/fmap.cpp
    src/kernel/ops/fproduct.cpp
    src/kernel/ops/flatMap.cpp
    src/kernel/ops/lift.cpp
    src/kernel/ops/map2.cpp
    src/kernel/ops/pipe.cpp
    src/kernel/ops/product.cpp
    src/kernel/ops/pure.cpp
    src/syntax/operators.cpp
    #    src/kernel/ops/fish.cpp
)
set(TEST_HEADERS)
# find_untracked_files("${TEST_SRC}" src "*.cpp")
# find_untracked_files("${TEST_HEADERS}" src "*.h")
function(add_test_binary target)
    add_executable(${target} ${ARGN})
    target_compile_definitions(${target} PRIVATE FP_PLUS_PLUS_TESTING)
    target_compile_options(
        ${target}
        PRIVATE -g -Wall -Werror -Wextra -Wpedantic
    )
    target_include_directories(
        ${target}
        PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
    target_link_libraries(
        ${target}
        PRIVATE ${PROJECT_NAME} GTest::gtest_main rapidcheck_gtest
    )
endfunction()

add_test_binary(${PROJECT_NAME}_test ${TEST_SRC} ${TEST_HEADERS})
add_test(NAME ${PROJECT_NAME} COMMAND ${PROJECT_NAME}_test)
add_test(
    NAME reject_volatile
    COMMAND sh "${CMAKE_CURRENT_SOURCE_DIR}/reject_volatile.sh" "${CMAKE_CXX_COMPILER}"
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
)

option(FP_ENABLE_ASAN "Run fp++ tests with AddressSanitizer" OFF)
if(FP_ENABLE_ASAN)
    set(asan_target ${PROJECT_NAME}_test)
else()
    set(asan_target ${PROJECT_NAME}_asan)
    add_test_binary(${asan_target} EXCLUDE_FROM_ALL ${TEST_SRC} ${TEST_HEADERS})
endif()
target_compile_options(
    ${asan_target}
    PRIVATE -fsanitize=address -fno-omit-frame-pointer
)
target_link_options(${asan_target} PRIVATE -fsanitize=address)
add_custom_target(asan COMMAND ${asan_target} USES_TERMINAL)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_test_binary(${PROJECT_NAME}_coverage EXCLUDE_FROM_ALL ${TEST_SRC} ${TEST_HEADERS})
    enable_coverage(${PROJECT_NAME}_coverage "${PROJECT_SOURCE_DIR}/fp")
endif()
