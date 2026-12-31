/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <type_traits>

using namespace fp;

TEST(Kernel_Ops_AndThen, returns_second) {
    auto fa = pure<Id>(12);
    auto fb = pure<Id>(String("hello"));
    auto then = andThen(fa);
    auto result = then(fb);
    static_assert(std::is_same_v<decltype(result), Id<String>>);
    EXPECT_EQ(extract(result), "hello");
}

// reusability — same `then`, different fb
TEST(Kernel_Ops_AndThen, is_reusable) {
    auto fa = pure<Id>(12);
    auto then = andThen(fa);
    EXPECT_EQ(extract(then(pure<Id>(1))), 1);
    EXPECT_EQ(extract(then(pure<Id>(2))), 2);
}

TEST(Kernel_Ops_Before, returns_first) {
    auto fa = pure<Id>(12);
    auto fb = pure<Id>(String("hello"));
    auto result = before(fa)(fb);
    static_assert(std::is_same_v<decltype(result), Id<int>>);
    EXPECT_EQ(extract(result), 12);
}

TEST(Kernel_Ops_Before, is_reusable) {
    auto fa = pure<Id>(12);
    auto bef = before(fa);
    EXPECT_EQ(extract(bef(pure<Id>(1))), 12);
    EXPECT_EQ(extract(bef(pure<Id>(2))), 12);
}
