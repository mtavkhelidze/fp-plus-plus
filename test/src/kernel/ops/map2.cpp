/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <string>
#include <type_traits>

using namespace fp;

TEST(Kernel_Ops_Map2, combines_two_containers) {
    auto sub = [](int a) { return [a](int b) { return a - b; }; };
    auto subtract = map2(sub);
    auto from_fifty = subtract(pure<Id>(50));

    auto result = from_fifty(pure<Id>(8));
    static_assert(std::is_same_v<decltype(result), Id<int>>);
    EXPECT_EQ(extract(result), 42);
    EXPECT_EQ(extract(from_fifty(pure<Id>(10))), 40);
}

TEST(Kernel_Ops_Map2, zipWith_is_reusable) {
    auto add = [](int a) { return [a](int b) { return a + b; }; };
    auto add_values = zipWith(add);
    auto add_ten = add_values(pure<Id>(10));

    EXPECT_EQ(extract(add_ten(pure<Id>(1))), 11);
    EXPECT_EQ(extract(add_ten(pure<Id>(2))), 12);
}

TEST(Kernel_Ops_Map2, combines_different_types) {
    auto append_number = [](int a) -> auto {
        return [a](const String& b) -> auto { return b + std::to_string(a); };
    };
    auto append = map2(append_number);
    auto append_42 = append(pure<Id>(42));

    auto result = append_42(pure<Id>("hello"));
    static_assert(std::is_same_v<decltype(result), Id<String>>);
    ASSERT_EQ(extract(result), "hello42");
}
