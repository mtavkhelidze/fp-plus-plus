/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fixtures.h>
#include <fp/fp.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <string>
#include <string_view>
#include <type_traits>

using namespace fp;
using namespace fp::test;

TEST(Kernel_Ops_Lift, rejects_results_that_cannot_be_lifted) {
    auto address = lift<StructPointed>([](const int& n) { return &n; });
    static_assert(!std::is_invocable_v<decltype(address), int>);
}

TEST(Kernel_Ops_Lift, simple_lambda) {
    auto doubleFn = lift<StructPointed>([](int x) { return x * 2; });
    auto result = doubleFn(21);
    static_assert(std::is_same_v<decltype(result), StructPointed<int>>);
    EXPECT_EQ(extract(result), 42);
}

TEST(Kernel_Ops_Lift, identity) {
    auto idFn = lift<StructPointed>([](int x) { return x; });
    auto result = idFn(10);
    EXPECT_EQ(extract(result), 10);
}

TEST(Kernel_Ops_Lift, string_length) {
    auto lenFn = lift<StructPointed>([](const std::string_view& s) -> size_t {
        return s.length();
    });
    auto result = lenFn(String("hello"));
    EXPECT_EQ(extract(result), 5);
}

TEST(Kernel_Ops_Lift, type_change) {
    auto toStringFn =
      lift<StructPointed>([](int x) -> String { return std::to_string(x); });
    auto result = toStringFn(42);
    static_assert(std::is_same_v<decltype(result), StructPointed<String>>);
    EXPECT_EQ(extract(result), "42");
}

TEST(Kernel_Ops_Lift, cast_type_change) {
    auto toStringFn = lift<StructPointed>([](int /*x*/) -> const char* {
        return "const char*";
    });
    auto result = toStringFn(42);
    static_assert(std::is_same_v<decltype(result), StructPointed<String>>);
    EXPECT_EQ(extract(result), "const char*");
}

TEST(Kernel_Ops_Lift, unit_result) {
    auto toUnit = lift<StructPointed>([](int) -> Unit { return unit(); });
    auto result = toUnit(42);
    static_assert(std::is_same_v<decltype(result), StructPointed<Unit>>);
    EXPECT_EQ(extract(result), unit());
}

TEST(Kernel_Ops_Lift, lift_is_reusable) {
    auto doubleFn = lift<StructPointed>([](int x) -> int { return x * 2; });
    EXPECT_EQ(extract(doubleFn(1)), 2);
    EXPECT_EQ(extract(doubleFn(2)), 4);
    EXPECT_EQ(extract(doubleFn(21)), 42);
}

TEST(Kernel_Ops_Lift, function_pointer) {
    auto fn = lift<StructPointed>(static_cast<int (*)(int)>([](int x) -> int {
        return x + 1;
    }));
    auto result = fn(41);
    static_assert(std::is_same_v<decltype(result), StructPointed<int>>);
    EXPECT_EQ(extract(result), 42);
}
