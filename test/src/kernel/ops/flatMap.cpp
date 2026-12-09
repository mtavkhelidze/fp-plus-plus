/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>

#include <concepts>
#include <string>

using namespace fp;
using namespace fp::test;

TEST(Kernel_Ops_FlatMap, applies_kleisli_function) {
    auto value = pure<StructMonad>(41);
    auto increment = [](int x) -> StructMonad<int> {
        return pure<StructMonad>(x + 1);
    };

    const auto result = flatMap(increment)(value);
    EXPECT_EQ(extract(result), 42);
}

TEST(Kernel_Ops_FlatMap, chains_computations_and_changes_inner_type) {
    auto value = pure<StructMonad>(41);
    auto increment = [](int x) -> StructMonad<int> {
        return pure<StructMonad>(x + 1);
    };
    auto to_string = [](int x) -> StructMonad<String> {
        return pure<StructMonad>(std::to_string(x));
    };

    auto result = flatMap(to_string)(flatMap(increment)(value));
    static_assert(std::same_as<decltype(result), StructMonad<String>>);
    EXPECT_EQ(extract(result), "42");
}
