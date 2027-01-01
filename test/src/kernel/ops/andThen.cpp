/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <type_traits>

using namespace fp;

TEST(Kernel_Ops_AndThen, returns_second) {
    auto keep_second = andThen(pure<Id>(12));
    auto result = keep_second(pure<Id>("hello"));
    static_assert(std::is_same_v<decltype(result), Id<String>>);
    EXPECT_EQ(extract(result), "hello");
}

TEST(Kernel_Ops_AndThen, is_reusable) {
    auto keep_second = andThen(pure<Id>(12));
    EXPECT_EQ(extract(keep_second(pure<Id>(1))), 1);
    EXPECT_EQ(extract(keep_second(pure<Id>(2))), 2);
}

TEST(Kernel_Ops_Before, returns_first) {
    auto keep_first = before(pure<Id>(12));
    auto result = keep_first(pure<Id>("hello"));
    static_assert(std::is_same_v<decltype(result), Id<int>>);
    EXPECT_EQ(extract(result), 12);
}

TEST(Kernel_Ops_Before, is_reusable) {
    auto keep_first = before(pure<Id>(12));
    EXPECT_EQ(extract(keep_first(pure<Id>(1))), 12);
    EXPECT_EQ(extract(keep_first(pure<Id>(2))), 12);
}
