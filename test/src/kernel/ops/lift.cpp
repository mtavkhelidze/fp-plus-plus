/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <string>
#include <string_view>
#include <type_traits>

using std::size_t;

using namespace fp;

TEST(Kernel_Ops_Lift, rejects_results_that_cannot_be_lifted) {
    auto address = lift<Id>([](const int& n) -> const int* { return &n; });
    static_assert(!std::is_invocable_v<decltype(address), int>);
}

TEST(Kernel_Ops_Lift, accepts_plain_inputs_and_wraps_each_result) {
    auto twice = [](int x) -> int { return x * 2; };
    auto double_raw = lift<Id>(twice);

    auto result = double_raw(21);
    static_assert(std::is_same_v<decltype(result), Id<int>>);
    EXPECT_EQ(extract(result), 42);
    EXPECT_EQ(extract(double_raw(2)), 4);
}

TEST(Kernel_Ops_Lift, identity) {
    auto wrap = lift<Id>(identity);
    EXPECT_EQ(extract(wrap(10)), extract(pure<Id>(10)));
}

TEST(Kernel_Ops_Lift, string_length) {
    auto length = [](std::string_view s) -> size_t { return s.length(); };
    auto measure = lift<Id>(length);
    auto result = measure(String("hello"));
    static_assert(std::is_same_v<decltype(result), Id<std::size_t>>);
    EXPECT_EQ(extract(result), 5U);
}

TEST(Kernel_Ops_Lift, type_change) {
    auto show = [](int x) -> String { return std::to_string(x); };
    auto show_raw = lift<Id>(show);
    auto result = show_raw(42);
    static_assert(std::is_same_v<decltype(result), Id<String>>);
    EXPECT_EQ(extract(result), "42");
}

TEST(Kernel_Ops_Lift, lifting_the_result_agrees_with_mapping_over_pure) {
    auto mk_label = [](int c) -> const char* {
        return c <= 0 ? "freezing" : "warm";
    };
    auto label_raw = lift<Id>(mk_label);
    auto apply_label = fmap(mk_label);

    auto result = label_raw(-3);
    static_assert(std::is_same_v<decltype(result), Id<String>>);
    EXPECT_EQ(extract(result), "freezing");
    EXPECT_EQ(extract(result), extract(pure<Id>(mk_label(-3))));
    EXPECT_EQ(extract(result), extract(apply_label(pure<Id>(-3))));
}

TEST(Kernel_Ops_Lift, unit_result) {
    auto toUnit = lift<Id>([](int) -> Unit { return unit(); });
    auto result = toUnit(42);
    static_assert(std::is_same_v<decltype(result), Id<Unit>>);
    EXPECT_EQ(extract(result), unit());
}

TEST(Kernel_Ops_Lift, function_pointer) {
    int (*inc)(int) = [](int x) -> int { return x + 1; };
    auto increment = lift<Id>(inc);
    auto result = increment(41);
    static_assert(std::is_same_v<decltype(result), Id<int>>);
    EXPECT_EQ(extract(result), 42);
}
