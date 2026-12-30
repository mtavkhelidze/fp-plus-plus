/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fixtures.h>
#include <fp/fp.h>
#include <gtest/gtest.h>

#include <string>
#include <type_traits>

using namespace fp;
using namespace fp::test;

TEST(Kernel_Ops_FlatMap, passes_the_stored_string_to_the_binder) {
    auto text = pure<StructWithPure>("hello");
    auto size = [](const auto& s) { return pure<StructWithPure>(s.size()); };
    EXPECT_EQ(extract(flatMap(size)(text)), 5u);
}

TEST(Kernel_Ops_FlatMap, applies_kleisli_function) {
    auto value = pure<StructWithPure>(41);
    auto increment = [](int x) -> StructWithPure<int> {
        return pure<StructWithPure>(x + 1);
    };

    const auto result = flatMap(increment)(value);
    EXPECT_EQ(extract(result), 42);
}

TEST(Kernel_Ops_FlatMap, chains_computations_and_changes_value_type) {
    auto value = pure<StructWithPure>(41);
    auto increment = [](int x) -> StructWithPure<int> {
        return pure<StructWithPure>(x + 1);
    };
    auto to_string = [](int x) -> StructWithPure<String> {
        return pure<StructWithPure>(std::to_string(x));
    };

    auto result = flatMap(to_string)(flatMap(increment)(value));
    static_assert(std::is_same_v<decltype(result), StructWithPure<String>>);
    EXPECT_EQ(extract(result), "42");
}
